// ==WindhawkMod==
// @id              cursor-scheme-extension
// @name            Cursor Scheme Extension
// @description     Extends the Windows cursor scheme with missing pointers, action indicators and transparency settings
// @description:ru-RU Расширяет схему курсоров Windows, добавляя недостающие указатели, индикаторы действий и настройки прозрачности
// @description:es-ES Amplía el esquema de punteros de Windows con los punteros que faltan, indicadores de acción y ajustes de transparencia
// @description:de-DE Ergänzt das Windows-Mauszeigerschema um fehlende Zeiger, Aktionsanzeigen und Transparenzeinstellungen
// @description:pt-BR Amplia o esquema de ponteiros do Windows com os ponteiros que faltam, indicadores de ação e configurações de transparência
// @description:zh-CN 为 Windows 鼠标指针方案补充缺失的指针，并添加操作指示器和透明度设置
// @version         1.6.6
// @author          CTravkin
// @github          https://github.com/CTravkin
// @homepage        https://ctravkin.ru
// @license         MIT
// @include         *
// @architecture    x86
// @architecture    x86-64
// @compilerOptions -lgdi32 -ladvapi32
// ==/WindhawkMod==
// Build: 62

// ==WindhawkModReadme==
/*
# Cursor Scheme Extension

**English** · [Русский](https://github.com/CTravkin/DSN_Windhawk_Mods/blob/main/Cursor_Scheme_Extension/README.ru.md)

Cursor Scheme Extension replaces built-in application pointers with pointers from the selected Windows scheme. This includes middle-button autoscroll, the pointing hand, resizing, and text and table selection.

The mod uses the scheme already selected in Windows and picks up changes to it automatically. Transformed pointers are created and cached in memory.

## Features

![Nine pointers before and after applying Windows Aero, W11 Concept and Vision, including Unavailable, Copy and Link](https://raw.githubusercontent.com/CTravkin/DSN_Windhawk_Mods/933aca6353ba7f6b55752a0a5b2551fcec910326/Cursor_Scheme_Extension/Assets/Previews/Comparison.png)

Cursor artwork: Windows and Office by Microsoft, [W11 Concept](https://www.deviantart.com/jepricreations/art/Windows-11-Cursors-Concept-HD-v2-890672103) by jepriCreations, [Vision](https://www.deviantart.com/idarques/art/Vision-Cursor-911891424) by IDarques.

| Setting | Controls |
| --- | --- |
| Hand | Pointing hand over buttons, links, and other interactive elements |
| Resize | Resizing panels, rows, columns, and objects |
| Move | Dragging cells, ranges, and objects |
| Autoscroll activation | The pointer after a wheel-click, before choosing a scroll direction |
| Autoscroll arrows | All eight scrolling directions |
| Selection arrows | Selecting rows, columns, or an entire table |
| Cell selection | The cross over cells and when selecting ranges |
| Margin selection | Selecting text from the left page margin |
| Vertical text input | The horizontal mouse pointer in areas with vertical text |
| Unavailable | The scheme’s Unavailable pointer over a location that rejects a drop |

At the start of autoscroll, the pointer indicates vertical, horizontal, or both axes. Direction arrows use **Alternate select** (`Up`) from the Windows scheme, rotated to match the scrolling direction. Selection arrows use the same role. Transforms account for the pointer hotspot, and animated pointers retain their frame order and timing.

### Additional features

- **Action indicators** add a right arrow for moving, a plus for copying, or a diagonal arrow for linking to the scheme’s normal pointer during standard OLE drag and drop. Each action can be disabled separately. Thanks to [alkali210](https://github.com/alkali210) for the idea of replacing legacy OLE pointers!
- **Indicator colors** follow the pointer’s accent, main color and outline by default. Each color field accepts `auto`, `cursor` (main color), `cursorAccent` (pointer accent), `outline` (pointer outline), `accent` (Windows accent), `highlight` (Windows selection color) or `#RRGGBB`. A low-contrast standalone outline is adjusted even for custom colors. An explicit frame color on a square or circle is preserved.
- **Smoothing** softens the edges of autoscroll and selection pointers.
- **Transparency** adjusts the visibility of recognized pointers, including the mod’s replacements, during active use and while idle.
- **System cursor repair** restores the active scheme’s Location Select and Person Select pointers throughout the session when Windows falls back to Aero.

The interface is available in English, Russian, Spanish, German, Brazilian Portuguese, and Simplified Chinese.

### Limitations

- Action indicators use a static frame of the normal pointer. Applications that draw their own drag feedback keep it. Inverted pointers keep their XOR behavior with hard edges on the indicator.
- System cursor repair uses files on local fixed drives. If Explorer exits before it can restore a repaired pointer, the pointer can stay in place until Windows reloads the scheme.
- Replacement applies to recognized pointers displayed through Windows cursor APIs. The application controls whether autoscroll is available, its speed, and its direction.
- Excel and Firefox draw their stationary autoscroll markers separately. These markers keep their original appearance.
- Monochrome cursors that invert the background are drawn without smoothing. They keep their original appearance below 50% transparency and are hidden at 50% or above.
- Each mod load creates at most 128 replacement instances per process. Returning to a previously used scheme or smoothing setting reuses matching instances. When the limit is reached, cursors that need a new replacement are shown in their original form.
- Each mod load can create up to 256 transparency variants per process, with a total budget of 4.2 million pixels. Existing variants remain usable. If a needed variant cannot be created, the cursor is shown without added transparency.
- After disabling, the application restores its pointer at its next cursor update, usually the next mouse move. Replacement cursor handles remain allocated until the process exits so that pointers still used by Windows stay valid.

## Platforms

Requires Windows 11. Runtime checks cover x86 and x64 processes on Windows 11 x64 with Windhawk 1.7.3. ARM64 has been compiled without a runtime check. Microsoft 365 and Qt WebEngine have not been verified.

### Compatibility

Some of this mod's features may overlap with the following mods:

- [Chromium Cursor Remap](https://windhawk.net/mods/chromium-cursor-remap) — additional cursor replacement in Chromium and Electron.
- [Cursor Override](https://windhawk.net/mods/cursor-override) — additional cursor replacement using `.cur` and `.ani` files.
- [Cursor Idle Fade](https://windhawk.net/mods/cursor-idle-fade) — fades standard Windows cursors after a pause by updating them system-wide.
- [Cursor auto-hide on idle](https://windhawk.net/mods/cursor-auto-hide) — hides standard Windows cursors after a pause and restores them on movement or click.

When multiple mods replace the same cursors in one application, the final appearance can depend on the order of the replacements. When using a mod that also changes cursor visibility, turn off **Transparency** in Cursor Scheme Extension.

## Usage

Select a pointer scheme in Windows, then open the mod's **Settings**. **Applications and processes** selects the application families, and **Pointer types** selects the shapes to replace. Both must be enabled for a replacement to apply.

| Family | Coverage |
| --- | --- |
| Windows | Native Windows pointers, standard controls, and Windows Forms |
| Office | Desktop Word, Excel, PowerPoint, and classic Outlook |
| Chromium | Chrome, Edge, Electron, and compatible embedded browsers |
| Gecko | Firefox and compatible apps: cell selection, resizing, and vertical text |
| Qt | Panel splitters in applications with a Qt interface |

Under **Application exclusions**, below the family switches, add one executable name or full path per row. A name matches any installation of that executable; a full path matches one location.

**Smoothing** has separate switches for **Autoscroll activation**, **Autoscroll arrows**, and **Selection arrows**. Autoscroll smoothing covers all eight directions.

**Transparency** sets how visible recognized system and application pointers are during mouse activity and after a pause. Use the same value for constant transparency. Mouse movement, clicks, and scrolling return the pointer to the active level. **Pointer categories** and **Application exclusions** apply to both levels. The feature is off by default. It requires the mod in the pointer's owning process and access to its window message queue.

## Links

- [Cursor Scheme Extension on GitHub](https://github.com/CTravkin/DSN_Windhawk_Mods/tree/main/Cursor_Scheme_Extension)
- [DSN Windhawk Mods](https://github.com/CTravkin/DSN_Windhawk_Mods/blob/main/README.md)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- targets:
    - windows: true
      $name: "Windows"
      $name:ru-RU: "Windows"
      $name:es-ES: "Windows"
      $name:de-DE: "Windows"
      $name:pt-BR: "Windows"
      $name:zh-CN: "Windows"
      $description: "System pointers in Windows and standard interface controls"
      $description:ru-RU: "Системные указатели Windows и стандартных элементов интерфейса"
      $description:es-ES: "Punteros del sistema en Windows y en los controles de interfaz estándar"
      $description:de-DE: "Systemzeiger von Windows und Standard-Bedienelementen"
      $description:pt-BR: "Ponteiros do sistema no Windows e nos controles de interface padrão"
      $description:zh-CN: "Windows 及标准界面控件中的系统指针"
    - office: false
      $name: "Office"
      $name:ru-RU: "Office"
      $name:es-ES: "Office"
      $name:de-DE: "Office"
      $name:pt-BR: "Office"
      $name:zh-CN: "Office"
      $description: "Desktop Word, Excel, PowerPoint, and classic Outlook"
      $description:ru-RU: "Настольные Word, Excel, PowerPoint и классический Outlook"
      $description:es-ES: "Versiones de escritorio de Word, Excel, PowerPoint y Outlook clásico"
      $description:de-DE: "Desktopversionen von Word, Excel, PowerPoint und das klassische Outlook"
      $description:pt-BR: "Versões para desktop do Word, Excel, PowerPoint e Outlook clássico"
      $description:zh-CN: "桌面版 Word、Excel、PowerPoint 和经典 Outlook"
    - chromium: true
      $name: "Chromium"
      $name:ru-RU: "Chromium"
      $name:es-ES: "Chromium"
      $name:de-DE: "Chromium"
      $name:pt-BR: "Chromium"
      $name:zh-CN: "Chromium"
      $description: "Chrome, Edge, Electron apps, and embedded Chromium browsers"
      $description:ru-RU: "Chrome, Edge, приложения на Electron и встроенные браузеры на Chromium"
      $description:es-ES: "Chrome, Edge, aplicaciones Electron y navegadores Chromium integrados"
      $description:de-DE: "Chrome, Edge, Electron-Apps und eingebettete Chromium-Browser"
      $description:pt-BR: "Chrome, Edge, aplicativos Electron e navegadores Chromium incorporados"
      $description:zh-CN: "Chrome、Edge、Electron 应用和嵌入式 Chromium 浏览器"
    - gecko: false
      $name: "Gecko"
      $name:ru-RU: "Gecko"
      $name:es-ES: "Gecko"
      $name:de-DE: "Gecko"
      $name:pt-BR: "Gecko"
      $name:zh-CN: "Gecko"
      $description: "Firefox and other applications based on Gecko"
      $description:ru-RU: "Firefox и другие приложения на движке Gecko"
      $description:es-ES: "Firefox y otras aplicaciones basadas en Gecko"
      $description:de-DE: "Firefox und andere Anwendungen auf Gecko-Basis"
      $description:pt-BR: "Firefox e outros aplicativos baseados no Gecko"
      $description:zh-CN: "Firefox 和其他基于 Gecko 的应用"
    - qt: true
      $name: "Qt"
      $name:ru-RU: "Qt"
      $name:es-ES: "Qt"
      $name:de-DE: "Qt"
      $name:pt-BR: "Qt"
      $name:zh-CN: "Qt"
      $description: "Applications with a Qt interface, such as VLC and VirtualBox"
      $description:ru-RU: "Приложения с интерфейсом на Qt, например VLC и VirtualBox"
      $description:es-ES: "Aplicaciones con interfaz Qt, como VLC y VirtualBox"
      $description:de-DE: "Anwendungen mit Qt-Oberfläche, etwa VLC und VirtualBox"
      $description:pt-BR: "Aplicativos com interface Qt, como VLC e VirtualBox"
      $description:zh-CN: "使用 Qt 界面的应用，例如 VLC 和 VirtualBox"
    - excludedApplications: [""]
      $name: "Application exclusions"
      $name:ru-RU: "Исключение приложений"
      $name:es-ES: "Exclusiones de aplicaciones"
      $name:de-DE: "Anwendungsausnahmen"
      $name:pt-BR: "Exclusões de aplicativos"
      $name:zh-CN: "应用排除列表"
      $description: "Executable name or full path, one per line"
      $description:ru-RU: "Имя файла запуска или полный путь, по одному на строку"
      $description:es-ES: "Nombre del ejecutable o ruta completa, uno por línea"
      $description:de-DE: "Name der ausführbaren Datei oder vollständiger Pfad, ein Eintrag pro Zeile"
      $description:pt-BR: "Nome do executável ou caminho completo, um por linha"
      $description:zh-CN: "每行填写一个可执行文件名或完整路径"
  $name: "Applications and processes"
  $name:ru-RU: "Приложения и процессы"
  $name:es-ES: "Aplicaciones y procesos"
  $name:de-DE: "Anwendungen und Prozesse"
  $name:pt-BR: "Aplicativos e processos"
  $name:zh-CN: "应用和进程"
- cursors:
    - link: true
      $name: "Hand"
      $name:ru-RU: "Рука"
      $name:es-ES: "Mano"
      $name:de-DE: "Hand"
      $name:pt-BR: "Mão"
      $name:zh-CN: "手形"
      $description: "Pointing hand over buttons, links, and other interactive elements"
      $description:ru-RU: "Указательный палец над кнопками, ссылками и другими активными элементами"
      $description:es-ES: "Mano sobre botones, enlaces y otros elementos interactivos"
      $description:de-DE: "Handzeiger über Schaltflächen, Links und anderen interaktiven Elementen"
      $description:pt-BR: "Mão sobre botões, links e outros elementos interativos"
      $description:zh-CN: "按钮、链接和其他交互元素上的手形指针"
    - resize: true
      $name: "Resize"
      $name:ru-RU: "Изменение размеров"
      $name:es-ES: "Cambiar tamaño"
      $name:de-DE: "Größe ändern"
      $name:pt-BR: "Redimensionar"
      $name:zh-CN: "调整大小"
      $description: "Resize panels, rows, columns, and objects"
      $description:ru-RU: "Изменение размеров панелей, строк, столбцов и объектов"
      $description:es-ES: "Cambiar el tamaño de paneles, filas, columnas y objetos"
      $description:de-DE: "Größe von Bereichen, Zeilen, Spalten und Objekten ändern"
      $description:pt-BR: "Redimensionamento de painéis, linhas, colunas e objetos"
      $description:zh-CN: "调整面板、行、列和对象的大小"
    - move: true
      $name: "Move"
      $name:ru-RU: "Перемещение"
      $name:es-ES: "Mover"
      $name:de-DE: "Verschieben"
      $name:pt-BR: "Mover"
      $name:zh-CN: "移动"
      $description: "Pointer for dragging cells, ranges, and objects"
      $description:ru-RU: "Указатель при перетаскивании ячеек, диапазонов и объектов"
      $description:es-ES: "Puntero para arrastrar celdas, rangos y objetos"
      $description:de-DE: "Zeiger beim Ziehen von Zellen, Bereichen und Objekten"
      $description:pt-BR: "Ponteiro ao arrastar células, intervalos e objetos"
      $description:zh-CN: "拖动单元格、区域和对象时的指针"
    - autoscrollOrigin: true
      $name: "Autoscroll activation"
      $name:ru-RU: "Включение автопрокрутки"
      $name:es-ES: "Inicio del desplazamiento automático"
      $name:de-DE: "Start des automatischen Scrollens"
      $name:pt-BR: "Início da rolagem automática"
      $name:zh-CN: "启动自动滚动"
      $description: "Pointer after pressing the mouse wheel, before choosing a scroll direction"
      $description:ru-RU: "Указатель после нажатия на колесико, до выбора направления прокрутки"
      $description:es-ES: "Puntero al pulsar la rueda del mouse, antes de elegir la dirección de desplazamiento"
      $description:de-DE: "Zeiger nach dem Drücken des Mausrads, vor der Wahl der Scrollrichtung"
      $description:pt-BR: "Ponteiro após pressionar a roda do mouse, antes de escolher a direção da rolagem"
      $description:zh-CN: "按下鼠标滚轮后、选择滚动方向前的指针"
    - autoscrollArrows: true
      $name: "Autoscroll arrows"
      $name:ru-RU: "Стрелки автопрокрутки"
      $name:es-ES: "Flechas de desplazamiento automático"
      $name:de-DE: "Pfeile für automatisches Scrollen"
      $name:pt-BR: "Setas de rolagem automática"
      $name:zh-CN: "自动滚动箭头"
      $description: "Arrows showing the autoscroll direction as the mouse moves away from the starting point"
      $description:ru-RU: "Стрелки направления автопрокрутки при отведении мыши"
      $description:es-ES: "Flechas que indican la dirección del desplazamiento automático al alejar el mouse del punto inicial"
      $description:de-DE: "Pfeile für die automatische Scrollrichtung beim Bewegen der Maus vom Startpunkt weg"
      $description:pt-BR: "Setas que indicam a direção da rolagem automática ao afastar o mouse do ponto inicial"
      $description:zh-CN: "鼠标移离起点时指示自动滚动方向的箭头"
    - selectionArrows: true
      $name: "Selection arrows"
      $name:ru-RU: "Стрелки выделения"
      $name:es-ES: "Flechas de selección"
      $name:de-DE: "Auswahlpfeile"
      $name:pt-BR: "Setas de seleção"
      $name:zh-CN: "选择箭头"
      $description: "Arrows for selecting rows, columns, or the entire table"
      $description:ru-RU: "Стрелки для выделения строк, столбцов или всей таблицы"
      $description:es-ES: "Flechas para seleccionar filas, columnas o toda la tabla"
      $description:de-DE: "Pfeile zur Auswahl von Zeilen, Spalten oder der gesamten Tabelle"
      $description:pt-BR: "Setas para selecionar linhas, colunas ou a tabela inteira"
      $description:zh-CN: "用于选择行、列或整个表格的箭头"
    - cell: false
      $name: "Cell selection"
      $name:ru-RU: "Выбор ячейки"
      $name:es-ES: "Selección de celdas"
      $name:de-DE: "Zellauswahl"
      $name:pt-BR: "Seleção de células"
      $name:zh-CN: "单元格选择"
      $description: "Cross-shaped pointer over cells and when selecting ranges"
      $description:ru-RU: "Крестик при наведении на ячейки и выделении диапазонов"
      $description:es-ES: "Puntero en forma de cruz sobre las celdas y al seleccionar rangos"
      $description:de-DE: "Kreuzzeiger über Zellen und beim Auswählen von Bereichen"
      $description:pt-BR: "Ponteiro em forma de cruz sobre células e ao selecionar intervalos"
      $description:zh-CN: "悬停在单元格上或选择区域时的十字指针"
    - marginSelection: true
      $name: "Margin selection"
      $name:ru-RU: "Выделение снаружи"
      $name:es-ES: "Selección desde el margen"
      $name:de-DE: "Auswahl vom Seitenrand"
      $name:pt-BR: "Seleção pela margem"
      $name:zh-CN: "从页边距选择"
      $description: "Arrow for selecting text from the left page margin"
      $description:ru-RU: "Стрелка для выделения текста при наведении на левое поле страницы"
      $description:es-ES: "Flecha para seleccionar texto desde el margen izquierdo de la página"
      $description:de-DE: "Pfeil zur Textauswahl vom linken Seitenrand"
      $description:pt-BR: "Seta para selecionar texto pela margem esquerda da página"
      $description:zh-CN: "从页面左侧边距选择文本时的箭头"
    - verticalText: true
      $name: "Vertical text input"
      $name:ru-RU: "Вертикальный ввод"
      $name:es-ES: "Entrada de texto vertical"
      $name:de-DE: "Vertikale Texteingabe"
      $name:pt-BR: "Entrada de texto vertical"
      $name:zh-CN: "竖排文本输入"
      $description: "Horizontal mouse pointer in areas with vertical text"
      $description:ru-RU: "Горизонтальный курсор мыши в областях с вертикальным текстом"
      $description:es-ES: "Puntero horizontal del mouse en áreas con texto vertical"
      $description:de-DE: "Waagerechter Mauszeiger in Bereichen mit vertikalem Text"
      $description:pt-BR: "Ponteiro horizontal do mouse em áreas com texto vertical"
      $description:zh-CN: "竖排文本区域中的水平鼠标指针"
    - unavailable: true
      $name: "Unavailable"
      $name:ru-RU: "Недоступно"
      $name:es-ES: "No disponible"
      $name:de-DE: "Nicht verfügbar"
      $name:pt-BR: "Indisponível"
      $name:zh-CN: "不可用"
      $description: "Pointer when dragging an object to a location where it cannot be dropped"
      $description:ru-RU: "Указатель при перетаскивании объекта в место, недоступное для размещения"
      $description:es-ES: "Puntero al arrastrar un objeto a un lugar donde no se puede soltar"
      $description:de-DE: "Zeiger beim Ziehen eines Objekts an eine Stelle, an der es nicht abgelegt werden kann"
      $description:pt-BR: "Ponteiro ao arrastar um objeto para um local onde não é possível soltá-lo"
      $description:zh-CN: "将对象拖到无法放置的位置时显示的指针"
  $name: "Pointer types"
  $name:ru-RU: "Виды курсоров"
  $name:es-ES: "Tipos de puntero"
  $name:de-DE: "Zeigertypen"
  $name:pt-BR: "Tipos de ponteiro"
  $name:zh-CN: "指针类型"
  $description: "Replace selected pointer types with pointers from the current Windows scheme"
  $description:ru-RU: "Подмена выбранных видов курсоров на курсоры текущей схемы Windows"
  $description:es-ES: "Sustituir los tipos de puntero seleccionados por los del esquema actual de Windows"
  $description:de-DE: "Ausgewählte Zeigertypen durch Zeiger des aktuellen Windows-Schemas ersetzen"
  $description:pt-BR: "Substituição dos tipos de ponteiro selecionados pelos do esquema atual do Windows"
  $description:zh-CN: "将选定类型的指针替换为当前 Windows 方案中的指针"
- indicators:
    - move: true
      $name: "Move"
      $name:ru-RU: "Перемещение"
      $name:es-ES: "Mover"
      $name:de-DE: "Verschieben"
      $name:pt-BR: "Mover"
      $name:zh-CN: "移动"
      $description: "Arrow when changing the position of an object"
      $description:ru-RU: "Стрелка при изменении положения объекта"
      $description:es-ES: "Flecha al cambiar la posición de un objeto"
      $description:de-DE: "Pfeil beim Verschieben eines Objekts"
      $description:pt-BR: "Seta ao mudar a posição de um objeto"
      $description:zh-CN: "移动对象时显示的箭头"
    - copy: true
      $name: "Copy"
      $name:ru-RU: "Копирование"
      $name:es-ES: "Copiar"
      $name:de-DE: "Kopieren"
      $name:pt-BR: "Copiar"
      $name:zh-CN: "复制"
      $description: "Plus sign when dragging creates a copy of an object"
      $description:ru-RU: "Плюс, если при перетаскивании создается копия объекта"
      $description:es-ES: "Signo más cuando se crea una copia al arrastrar un objeto"
      $description:de-DE: "Pluszeichen, wenn beim Ziehen eine Kopie des Objekts erstellt wird"
      $description:pt-BR: "Sinal de mais quando o objeto é copiado ao arrastá-lo"
      $description:zh-CN: "拖动对象以创建副本时显示的加号"
    - link: true
      $name: "Create link"
      $name:ru-RU: "Создание ссылки"
      $name:es-ES: "Crear vínculo"
      $name:de-DE: "Verknüpfung erstellen"
      $name:pt-BR: "Criar vínculo"
      $name:zh-CN: "创建链接"
      $description: "Diagonal arrow when dragging creates a link to an object"
      $description:ru-RU: "Диагональная стрелка, если при перетаскивании создается ссылка на объект"
      $description:es-ES: "Flecha diagonal cuando se crea un vínculo al arrastrar un objeto"
      $description:de-DE: "Diagonaler Pfeil, wenn beim Ziehen eine Verknüpfung zum Objekt erstellt wird"
      $description:pt-BR: "Seta diagonal quando um vínculo para o objeto é criado ao arrastá-lo"
      $description:zh-CN: "拖动对象以创建链接时显示的斜箭头"
    - parameters:
        - shape: none
          $name: "Background shape"
          $name:ru-RU: "Форма подложки"
          $name:es-ES: "Forma del fondo"
          $name:de-DE: "Hintergrundform"
          $name:pt-BR: "Forma do fundo"
          $name:zh-CN: "底板形状"
          $description: "Shape of the background behind the icon"
          $description:ru-RU: "Форма подложки, на которой отображается иконка"
          $description:es-ES: "Forma del fondo sobre el que se muestra el icono"
          $description:de-DE: "Form des Hintergrunds, auf dem das Symbol erscheint"
          $description:pt-BR: "Forma do fundo em que o ícone aparece"
          $description:zh-CN: "图标所在底板的形状"
          $options:
          - none: "No background"
          - square: "Square"
          - circle: "Circle"
          $options:ru-RU:
          - none: "Без подложки"
          - square: "Квадрат"
          - circle: "Круг"
          $options:es-ES:
          - none: "Sin fondo"
          - square: "Cuadrado"
          - circle: "Círculo"
          $options:de-DE:
          - none: "Ohne Hintergrund"
          - square: "Quadrat"
          - circle: "Kreis"
          $options:pt-BR:
          - none: "Sem fundo"
          - square: "Quadrado"
          - circle: "Círculo"
          $options:zh-CN:
          - none: "无底板"
          - square: "方形"
          - circle: "圆形"
        - color:
            - icon: auto
              $name: "Icon"
              $name:ru-RU: "Иконка"
              $name:es-ES: "Icono"
              $name:de-DE: "Symbol"
              $name:pt-BR: "Ícone"
              $name:zh-CN: "图标"
              $description: |-
                auto — Pointer accent color
                Fallbacks are tried in order, from the Working in Background accent to the Windows accent and then the Windows selection color
              $description:ru-RU: |-
                auto — акцентный цвет курсора
                Далее проверяются акцент указателя «Фоновый режим», акцент Windows и цвет выделения Windows
              $description:es-ES: |-
                auto — Color de énfasis del puntero
                Después se prueban en orden el énfasis de «Trabajo en segundo plano», el énfasis de Windows y el color de selección de Windows
              $description:de-DE: |-
                auto — Akzentfarbe des Zeigers
                Danach folgen die Akzentfarbe des Zeigers „Hintergrundaktivität“, die Windows-Akzentfarbe und die Windows-Auswahlfarbe
              $description:pt-BR: |-
                auto — Cor de destaque do ponteiro
                Em seguida, são testadas as cores de destaque de “Trabalho em segundo plano” e do Windows e a cor de seleção do Windows
              $description:zh-CN: |-
                auto — 指针强调色
                若无法识别，则依次尝试“后台运行”指针的强调色、Windows 主题色和 Windows 选中项颜色
            - background: auto
              $name: "Background"
              $name:ru-RU: "Подложка"
              $name:es-ES: "Fondo"
              $name:de-DE: "Hintergrund"
              $name:pt-BR: "Fundo"
              $name:zh-CN: "底板"
              $description: |-
                auto — Pointer main color
                White is the fallback, and any background color is adjusted if contrast with the icon is low
              $description:ru-RU: |-
                auto — основной цвет курсора
                Если цвет не найден, используется белый, при низком контрасте с иконкой — белый или темный
              $description:es-ES: |-
                auto — Color principal del puntero
                Si no se detecta, se usa el blanco y, si hay poco contraste con el icono, se ajusta el color de fondo
              $description:de-DE: |-
                auto — Hauptfarbe des Zeigers
                Ersatzfarbe ist Weiß, bei geringem Kontrast zum Symbol wird die Hintergrundfarbe angepasst
              $description:pt-BR: |-
                auto — Cor principal do ponteiro
                Se a cor não for detectada, usa-se o branco e, se houver pouco contraste com o ícone, a cor de fundo é ajustada
              $description:zh-CN: |-
                auto — 指针主色
                无法识别时使用白色，底板与图标对比度不足时会自动调整底板颜色
            - outline: auto
              $name: "Outline"
              $name:ru-RU: "Контур"
              $name:es-ES: "Contorno"
              $name:de-DE: "Kontur"
              $name:pt-BR: "Contorno"
              $name:zh-CN: "轮廓"
              $description: |-
                auto — Pointer outline color
                Low contrast is corrected only in auto mode with a background and in all modes without one
              $description:ru-RU: |-
                auto — цвет контура курсора
                С подложкой контраст корректируется только в режиме auto, без нее — всегда
              $description:es-ES: |-
                auto — Color del contorno del puntero
                Con fondo, el contraste bajo solo se corrige en modo auto y, sin fondo, en todos los modos
              $description:de-DE: |-
                auto — Konturfarbe des Zeigers
                Bei geringem Kontrast wird die Farbe mit Hintergrund nur im Modus auto angepasst, ohne Hintergrund in allen Modi
              $description:pt-BR: |-
                auto — Cor do contorno do ponteiro
                Com fundo, o baixo contraste só é corrigido no modo auto e, sem fundo, em todos os modos
              $description:zh-CN: |-
                auto — 指针轮廓色
                对比度不足时，有底板仅调整 auto 模式的轮廓色，无底板则调整所有模式的轮廓色
          $name: "Color"
          $name:ru-RU: "Цвет"
          $name:es-ES: "Color"
          $name:de-DE: "Farbe"
          $name:pt-BR: "Cor"
          $name:zh-CN: "颜色"
          $description: |-
            cursor — Pointer main color
            cursorAccent — Pointer accent color
            outline — Pointer outline color
            accent — Windows accent color
            highlight — Windows selection color
            #RRGGBB — Custom color
          $description:ru-RU: |-
            cursor — основной цвет курсора
            cursorAccent — акцентный цвет курсора
            outline — цвет контура курсора
            accent — акцентный цвет Windows
            highlight — цвет выделения Windows
            #RRGGBB — собственный цвет
          $description:es-ES: |-
            cursor — Color principal del puntero
            cursorAccent — Color de énfasis del puntero
            outline — Color del contorno del puntero
            accent — Color de énfasis de Windows
            highlight — Color de selección de Windows
            #RRGGBB — Color personalizado
          $description:de-DE: |-
            cursor — Hauptfarbe des Zeigers
            cursorAccent — Akzentfarbe des Zeigers
            outline — Konturfarbe des Zeigers
            accent — Windows-Akzentfarbe
            highlight — Windows-Auswahlfarbe
            #RRGGBB — Eigene Farbe
          $description:pt-BR: |-
            cursor — Cor principal do ponteiro
            cursorAccent — Cor de destaque do ponteiro
            outline — Cor do contorno do ponteiro
            accent — Cor de destaque do Windows
            highlight — Cor de seleção do Windows
            #RRGGBB — Cor personalizada
          $description:zh-CN: |-
            cursor — 指针主色
            cursorAccent — 指针强调色
            outline — 指针轮廓色
            accent — Windows 主题色
            highlight — Windows 选中项颜色
            #RRGGBB — 自定义颜色
      $name: "Parameters"
      $name:ru-RU: "Параметры"
      $name:es-ES: "Parámetros"
      $name:de-DE: "Parameter"
      $name:pt-BR: "Parâmetros"
      $name:zh-CN: "参数"
      $description: "Appearance settings shared by all indicators"
      $description:ru-RU: "Общие настройки внешнего вида индикаторов"
      $description:es-ES: "Ajustes de apariencia comunes a todos los indicadores"
      $description:de-DE: "Gemeinsame Darstellung aller Anzeigen"
      $description:pt-BR: "Ajustes de aparência comuns a todos os indicadores"
      $description:zh-CN: "所有指示器共用的外观设置"
  $name: "Action indicators"
  $name:ru-RU: "Индикаторы действий"
  $name:es-ES: "Indicadores de acción"
  $name:de-DE: "Aktionsanzeigen"
  $name:pt-BR: "Indicadores de ação"
  $name:zh-CN: "操作指示器"
  $description: "Icons next to the current scheme’s normal pointer that show the action being performed"
  $description:ru-RU: "Значки рядом со стандартным указателем текущей схемы, показывающие выполняемое действие"
  $description:es-ES: "Iconos junto al puntero normal del esquema actual que indican la acción en curso"
  $description:de-DE: "Symbole neben dem Standardzeiger des aktuellen Schemas, die die ausgeführte Aktion anzeigen"
  $description:pt-BR: "Ícones ao lado do ponteiro padrão do esquema atual que indicam a ação em andamento"
  $description:zh-CN: "在当前方案的常规指针旁显示表示当前操作的图标"
- smoothing:
    - autoscrollOrigin: true
      $name: "Autoscroll activation"
      $name:ru-RU: "Включение автопрокрутки"
      $name:es-ES: "Inicio del desplazamiento automático"
      $name:de-DE: "Start des automatischen Scrollens"
      $name:pt-BR: "Início da rolagem automática"
      $name:zh-CN: "启动自动滚动"
    - autoscrollArrows: true
      $name: "Autoscroll arrows"
      $name:ru-RU: "Стрелки автопрокрутки"
      $name:es-ES: "Flechas de desplazamiento automático"
      $name:de-DE: "Pfeile für automatisches Scrollen"
      $name:pt-BR: "Setas de rolagem automática"
      $name:zh-CN: "自动滚动箭头"
    - selectionArrows: true
      $name: "Selection arrows"
      $name:ru-RU: "Стрелки выделения"
      $name:es-ES: "Flechas de selección"
      $name:de-DE: "Auswahlpfeile"
      $name:pt-BR: "Setas de seleção"
      $name:zh-CN: "选择箭头"
  $name: "Smoothing"
  $name:ru-RU: "Сглаживание"
  $name:es-ES: "Suavizado"
  $name:de-DE: "Kantenglättung"
  $name:pt-BR: "Suavização"
  $name:zh-CN: "抗锯齿"
  $description: "Smooth the edges of replacement pointers"
  $description:ru-RU: "Сглаживание границ заменяемых курсоров"
  $description:es-ES: "Suavizado de los bordes de los punteros de sustitución"
  $description:de-DE: "Glättet die Ränder der ersetzten Mauszeiger"
  $description:pt-BR: "Suavização das bordas dos ponteiros substitutos"
  $description:zh-CN: "平滑替换后指针的边缘"
- transparencyEnabled: false
  $name: "Transparency"
  $name:ru-RU: "Прозрачность"
  $name:es-ES: "Transparencia"
  $name:de-DE: "Transparenz"
  $name:pt-BR: "Transparência"
  $name:zh-CN: "透明度"
  $description: "At 0% the pointer is fully visible, at 100% it is hidden"
  $description:ru-RU: "При 0% указатель полностью виден, при 100% скрыт"
  $description:es-ES: "Con 0 % el puntero es totalmente visible, con 100 % queda oculto"
  $description:de-DE: "Bei 0 % ist der Zeiger vollständig sichtbar, bei 100 % ist er ausgeblendet"
  $description:pt-BR: "Com 0%, o ponteiro fica totalmente visível, com 100%, fica oculto"
  $description:zh-CN: "0% 时指针完全可见，100% 时隐藏"
- transparency:
  - activePercent: 0
    $name: "While active (%)"
    $name:ru-RU: "При активности (%)"
    $name:es-ES: "Durante la actividad (%)"
    $name:de-DE: "Bei Aktivität (%)"
    $name:pt-BR: "Durante a atividade (%)"
    $name:zh-CN: "活动时 (%)"
    $description: "Cursor transparency during mouse movement, clicks, and scrolling (100% hides the cursor)"
    $description:ru-RU: "Прозрачность курсора при движении мыши, кликах и прокрутке (при 100% курсор скрыт)"
    $description:es-ES: "Transparencia del puntero al mover el ratón, hacer clic o desplazarse (al 100 % queda oculto)"
    $description:de-DE: "Zeigertransparenz bei Mausbewegung, Klicks und Scrollen (bei 100 % ist der Zeiger ausgeblendet)"
    $description:pt-BR: "Transparência do ponteiro ao mover o mouse, clicar ou rolar (com 100%, o ponteiro fica oculto)"
    $description:zh-CN: "移动、点击或滚动鼠标时的指针透明度（100% 时隐藏指针）"
  - idlePercent: 90
    $name: "While idle (%)"
    $name:ru-RU: "При бездействии (%)"
    $name:es-ES: "En inactividad (%)"
    $name:de-DE: "Bei Inaktivität (%)"
    $name:pt-BR: "Em inatividade (%)"
    $name:zh-CN: "空闲时 (%)"
    $description: "The transparency the cursor transitions to after the idle delay"
    $description:ru-RU: "Прозрачность, к которой курсор переходит после паузы"
    $description:es-ES: "Transparencia a la que pasa el puntero tras el tiempo de inactividad"
    $description:de-DE: "Transparenz, die der Zeiger nach der Wartezeit bei Inaktivität annimmt"
    $description:pt-BR: "Nível de transparência para o qual o ponteiro muda após o tempo de inatividade"
    $description:zh-CN: "空闲延迟结束后指针过渡到的透明度"
  - idleDelaySeconds: 15
    $name: "Delay (s)"
    $name:ru-RU: "Задержка (с)"
    $name:es-ES: "Retraso (s)"
    $name:de-DE: "Verzögerung (s)"
    $name:pt-BR: "Atraso (s)"
    $name:zh-CN: "延迟 (秒)"
    $description: "Time without mouse movement, clicks, or scrolling before the idle state begins"
    $description:ru-RU: "Время без движения мыши, кликов и прокрутки до начала бездействия"
    $description:es-ES: "Tiempo sin mover el ratón, hacer clic ni desplazarse antes de entrar en inactividad"
    $description:de-DE: "Zeit ohne Mausbewegung, Klicks und Scrollen bis zum Beginn der Inaktivität"
    $description:pt-BR: "Tempo sem mover o mouse, clicar ou rolar até entrar em inatividade"
    $description:zh-CN: "进入空闲状态前鼠标没有移动、点击或滚动的时间"
  - idleTransitionMs: 1000
    $name: "Transition duration (ms)"
    $name:ru-RU: "Длительность перехода (мс)"
    $name:es-ES: "Duración de la transición (ms)"
    $name:de-DE: "Übergangsdauer (ms)"
    $name:pt-BR: "Duração da transição (ms)"
    $name:zh-CN: "过渡时长 (毫秒)"
    $description: "Time to change transparency after entering the idle state, 0 for an instant transition"
    $description:ru-RU: "Время изменения прозрачности после перехода к бездействию, 0 — мгновенно"
    $description:es-ES: "Tiempo para cambiar la transparencia tras entrar en inactividad, 0 para un cambio instantáneo"
    $description:de-DE: "Zeit für die Änderung der Transparenz nach Beginn der Inaktivität, 0 für einen sofortigen Wechsel"
    $description:pt-BR: "Tempo para alterar a transparência após entrar em inatividade, 0 para uma transição imediata"
    $description:zh-CN: "进入空闲状态后改变透明度所需的时间，0 表示立即切换"
  - restoreDurationMs: 200
    $name: "Restore duration (ms)"
    $name:ru-RU: "Длительность восстановления (мс)"
    $name:es-ES: "Duración al restaurar (ms)"
    $name:de-DE: "Dauer der Wiederherstellung (ms)"
    $name:pt-BR: "Duração da restauração (ms)"
    $name:zh-CN: "恢复时长 (毫秒)"
    $description: "Time to return to the “While active” value, 0 for instant restoration"
    $description:ru-RU: "Время возврата к значению «При активности», 0 — мгновенно"
    $description:es-ES: "Tiempo para volver al valor «Durante la actividad», 0 para un retorno instantáneo"
    $description:de-DE: "Zeit bis zur Rückkehr zum Wert „Bei Aktivität“, 0 für eine sofortige Wiederherstellung"
    $description:pt-BR: "Tempo para voltar ao valor “Durante a atividade”, 0 para restauração imediata"
    $description:zh-CN: "恢复到“活动时”数值所需的时间，0 表示立即恢复"
  - pointerTypes:
    - normal: true
      $name: "Normal pointer"
      $name:ru-RU: "Обычный указатель"
      $name:es-ES: "Puntero normal"
      $name:de-DE: "Normaler Zeiger"
      $name:pt-BR: "Ponteiro normal"
      $name:zh-CN: "普通指针"
      $description: "Default arrow pointer"
      $description:ru-RU: "Основное состояние указателя-стрелки"
      $description:es-ES: "Puntero de flecha en su estado normal"
      $description:de-DE: "Standardzustand des Pfeilzeigers"
      $description:pt-BR: "Estado padrão do ponteiro em forma de seta"
      $description:zh-CN: "默认箭头指针"
    - inputAndSelection: true
      $name: "Input and selection"
      $name:ru-RU: "Ввод и выделение"
      $name:es-ES: "Entrada y selección"
      $name:de-DE: "Eingabe und Auswahl"
      $name:pt-BR: "Entrada e seleção"
      $name:zh-CN: "输入与选择"
      $description: "Text and pen pointers, and pointers for selecting text, cells, tables, and areas"
      $description:ru-RU: "Текстовые указатели, перо и указатели выделения текста, ячеек, таблиц и областей"
      $description:es-ES: "Punteros de texto y lápiz, y para seleccionar texto, celdas, tablas y áreas"
      $description:de-DE: "Text- und Stiftzeiger sowie Zeiger zum Auswählen von Text, Zellen, Tabellen und Bereichen"
      $description:pt-BR: "Ponteiros de texto e caneta e de seleção de texto, células, tabelas e áreas"
      $description:zh-CN: "文本和笔指针，以及用于选择文本、单元格、表格和区域的指针"
    - linksAndButtons: true
      $name: "Links and buttons"
      $name:ru-RU: "Ссылки и кнопки"
      $name:es-ES: "Enlaces y botones"
      $name:de-DE: "Links und Schaltflächen"
      $name:pt-BR: "Links e botões"
      $name:zh-CN: "链接与按钮"
      $description: "Pointing hand over links and buttons, and pointers for help, map locations, or contacts"
      $description:ru-RU: "Рука над ссылками и кнопками, указатели для вызова справки, выбора точки на карте или контакта"
      $description:es-ES: "Mano sobre enlaces y botones, y punteros de ayuda, de ubicaciones en el mapa o de contactos"
      $description:de-DE: "Hand über Links und Schaltflächen sowie Zeiger für Hilfe, Kartenorte oder Kontakte"
      $description:pt-BR: "Mão sobre links e botões e ponteiros de ajuda, pontos no mapa ou contatos"
      $description:zh-CN: "链接和按钮上的手形指针，以及帮助、地图位置或联系人指针"
    - moveAndResize: false
      $name: "Move and resize"
      $name:ru-RU: "Перемещение и изменение размеров"
      $name:es-ES: "Mover y cambiar tamaño"
      $name:de-DE: "Verschieben und Größe ändern"
      $name:pt-BR: "Mover e redimensionar"
      $name:zh-CN: "移动与调整大小"
      $description: "Pointers for moving windows, dragging objects and resizing in any direction"
      $description:ru-RU: "Указатели перемещения окон, перетаскивания объектов и изменения размеров во всех направлениях"
      $description:es-ES: "Punteros para mover ventanas, arrastrar objetos y cambiar el tamaño en cualquier dirección"
      $description:de-DE: "Zeiger zum Verschieben von Fenstern, Ziehen von Objekten und Ändern der Größe in alle Richtungen"
      $description:pt-BR: "Ponteiros para mover janelas, arrastar objetos e redimensionar em qualquer direção"
      $description:zh-CN: "用于移动窗口、拖放对象和向各个方向调整大小的指针"
    - autoscroll: false
      $name: "Autoscroll"
      $name:ru-RU: "Автопрокрутка"
      $name:es-ES: "Desplazamiento automático"
      $name:de-DE: "Automatisches Scrollen"
      $name:pt-BR: "Rolagem automática"
      $name:zh-CN: "自动滚动"
      $description: "Autoscroll activation pointers and arrows for all eight directions"
      $description:ru-RU: "Указатели включения автопрокрутки по вертикали, горизонтали или обеим осям и стрелки всех восьми направлений"
      $description:es-ES: "Punteros para activar el desplazamiento automático y flechas para las ocho direcciones"
      $description:de-DE: "Zeiger zum Aktivieren des automatischen Scrollens und Pfeile für alle acht Richtungen"
      $description:pt-BR: "Ponteiros de ativação da rolagem automática e setas nas oito direções"
      $description:zh-CN: "自动滚动启动指针和八个方向的箭头"
    - busyAndUnavailable: true
      $name: "Busy and unavailable"
      $name:ru-RU: "Ожидание и недоступность"
      $name:es-ES: "Espera y no disponible"
      $name:de-DE: "Warten und nicht verfügbar"
      $name:pt-BR: "Espera e indisponibilidade"
      $name:zh-CN: "等待与不可用"
      $description: "Busy, working in background, unavailable, and the legacy arrow with a compact disc"
      $description:ru-RU: "Указатели «Занят», «Фоновый режим» и «Недоступно», а также стрелка со значком компакт-диска"
      $description:es-ES: "Punteros «Espera», «Trabajo en segundo plano» y «No disponible», y la flecha antigua con un disco"
      $description:de-DE: "Die Zeiger „Warten“, „Hintergrundaktivität“ und „Nicht verfügbar“ sowie der alte Pfeil mit CD"
      $description:pt-BR: "Ponteiros “Ocupado”, “Trabalho em segundo plano” e “Indisponível”, além da seta antiga com um CD"
      $description:zh-CN: "“忙碌”、“后台运行”和“不可用”指针，以及带光盘图标的旧式箭头"
    $name: "Pointer categories"
    $name:ru-RU: "Типы указателей"
    $name:es-ES: "Tipos de puntero"
    $name:de-DE: "Zeigertypen"
    $name:pt-BR: "Tipos de ponteiro"
    $name:zh-CN: "指针类型"
  $name: " "
- extras:
  - fixLocationAndPerson: true
    $name: "Fix Location Select and Person Select pointers"
    $name:ru-RU: "Исправление указателей «Выбор расположения» и «Выбор человека»"
    $name:es-ES: "Corregir los punteros «Seleccionar ubicación» y «Seleccionar persona»"
    $name:de-DE: "Zeiger „Standortauswahl“ und „Personenauswahl“ korrigieren"
    $name:pt-BR: "Corrigir os ponteiros “Seleção de Localização” e “Seleção de Pessoa”"
    $name:zh-CN: "修复“位置选择”和“个人选择”指针"
    $description: "Uses the files from the active pointer scheme when Windows substitutes the default Aero pointers"
    $description:ru-RU: "Применение файлов активной схемы указателей, если Windows подставляет вместо них стандартные (Aero)"
    $description:es-ES: "Usa los archivos del esquema de punteros activo cuando Windows los sustituye por los punteros predeterminados de Aero"
    $description:de-DE: "Verwendet die Dateien des aktiven Zeigerschemas, wenn Windows stattdessen die Aero-Standardzeiger verwendet"
    $description:pt-BR: "Usa os arquivos do esquema de ponteiros ativo quando o Windows os substitui pelos ponteiros padrão do Aero"
    $description:zh-CN: "当 Windows 改用默认的 Aero 指针时，应用当前指针方案的文件"
  $name: "Extras"
  $name:ru-RU: "Дополнительно"
  $name:es-ES: "Opciones adicionales"
  $name:de-DE: "Zusätzliches"
  $name:pt-BR: "Opções adicionais"
  $name:zh-CN: "其他"
  $description: "These options work independently of other settings"
  $description:ru-RU: "Параметры работают независимо от других настроек"
  $description:es-ES: "Estas opciones funcionan de forma independiente de los demás ajustes"
  $description:de-DE: "Diese Optionen wirken unabhängig von den anderen Einstellungen"
  $description:pt-BR: "Estas opções funcionam independentemente das outras configurações"
  $description:zh-CN: "这些选项独立于其他设置"
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <cstring>
#include <mutex>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

enum class Role : size_t {
    Vertical, Horizontal, Move, Up, Arrow, Link, Cross, Text, ResizeNwse, ResizeNesw,
    Unavailable, Indicator, Count,
};

enum class CursorType {
    AutoscrollOrigin,
    AutoscrollArrows,
    Link,
    Resize,
    MarginSelection,
    SelectionArrows,
    Cell,
    VerticalText,
    Move,
    Unavailable,
    DragMove,
    DragCopy,
    DragLink,
};

constexpr uint32_t TypeBit(CursorType type) {
    return uint32_t{1} << static_cast<unsigned>(type);
}

struct CursorMapping {
    WORD systemId;  // Zero for selection arrow shapes without a system ID.
    Role role;
    CursorType type;
    unsigned eighthTurns = 0;
    bool mirror = false;
};

constexpr WORD kFirstAutoscrollId = 32652;
constexpr WORD kLastAutoscrollId = 32662;
constexpr WORD kArrowId = 32512;
constexpr WORD kTextId = 32513;
constexpr WORD kCrossId = 32515;
constexpr WORD kNwseResizeId = 32642;
constexpr WORD kNeswResizeId = 32643;
constexpr WORD kHorizontalResizeId = 32644;
constexpr WORD kVerticalResizeId = 32645;
constexpr WORD kMoveId = 32646;
constexpr WORD kLinkId = 32649;
constexpr int kShapeSize = 32;
constexpr unsigned kTransparencySteps = 255;
constexpr unsigned kResetTransparencyStep = kTransparencySteps + 1;
constexpr DWORD kTransparencyMessageMaxAgeMs = 250;
constexpr unsigned kMaxTransparencyVariants = 256;
constexpr size_t kMaxTransparencyPixels = 4 * 1024 * 1024;
constexpr ULONGLONG kCursorSourceProbeIntervalMs = 1000;
constexpr size_t kRecentTransparencySources = 8;
constexpr DWORD kTransparencyFrameMs = 10;
constexpr DWORD kTransparencySyncMs = 125;

constexpr unsigned TransparencyStepForPercent(unsigned percent) {
    return kTransparencySteps - ((100 - percent) * kTransparencySteps + 50) / 100;
}

enum class PointerGroup {
    Normal, InputAndSelection, LinksAndButtons, MoveAndResize, Autoscroll,
    BusyAndUnavailable, Unknown,
};

constexpr PointerGroup PointerGroupForSystemId(WORD id) {
    switch (id) {
    case kArrowId:
        return PointerGroup::Normal;
    case kTextId: case kCrossId: case 32516: case 32631:
        return PointerGroup::InputAndSelection;
    case kLinkId: case 32651: case 32671: case 32672:
        return PointerGroup::LinksAndButtons;
    case kNwseResizeId: case kNeswResizeId: case kHorizontalResizeId:
    case kVerticalResizeId: case kMoveId:
        return PointerGroup::MoveAndResize;
    case 32514: case 32648: case 32650: case 32663:
        return PointerGroup::BusyAndUnavailable;
    default:
        return id >= kFirstAutoscrollId && id <= kLastAutoscrollId
            ? PointerGroup::Autoscroll : PointerGroup::Unknown;
    }
}

constexpr PointerGroup PointerGroupForType(CursorType type) {
    switch (type) {
    case CursorType::Unavailable:
        return PointerGroup::BusyAndUnavailable;
    case CursorType::DragMove: case CursorType::DragCopy: case CursorType::DragLink:
        return PointerGroup::MoveAndResize;
    case CursorType::AutoscrollOrigin: case CursorType::AutoscrollArrows:
        return PointerGroup::Autoscroll;
    case CursorType::Link:
        return PointerGroup::LinksAndButtons;
    case CursorType::Resize: case CursorType::Move:
        return PointerGroup::MoveAndResize;
    default:
        return PointerGroup::InputAndSelection;
    }
}

constexpr unsigned GroupBit(PointerGroup group) {
    return group == PointerGroup::Unknown ? 0 : 1u << static_cast<unsigned>(group);
}

struct PointerTransparencySettings {
    bool enabled = false;
    unsigned activePercent = 0;
    unsigned idlePercent = 0;
    unsigned groups = 0;
    ULONGLONG idleDelayMs = 1000;
    ULONGLONG idleTransitionMs = 0;
    ULONGLONG restoreMs = 0;

    bool HasEffect() const {
        return enabled && groups && (activePercent || idlePercent);
    }
};

class TransparencyRamp {
public:
    void SnapTo(unsigned step, ULONGLONG now) {
        current_ = from_ = target_ = step;
        start_ = now;
        duration_ = 0;
    }

    void SetTarget(unsigned step, ULONGLONG duration, ULONGLONG now) {
        if (step != target_) {
            start_ = now;
            from_ = current_;
            target_ = step;
            duration_ = duration;
        }
    }

    unsigned ValueAt(ULONGLONG now) {
        const auto elapsed = now - start_;
        if (elapsed >= duration_) {
            current_ = target_;
        } else {
            const double progress = static_cast<double>(elapsed) / static_cast<double>(duration_);
            const double weight = progress * progress * (3 - 2 * progress);
            current_ = static_cast<unsigned>(std::lround(
                std::lerp(static_cast<double>(from_), static_cast<double>(target_), weight)));
        }
        return current_;
    }

    bool InProgress(ULONGLONG now) const {
        return now - start_ < duration_ && from_ != target_;
    }

private:
    unsigned current_ = 0;
    unsigned from_ = 0;
    unsigned target_ = 0;
    ULONGLONG start_ = 0;
    ULONGLONG duration_ = 0;
};

unsigned PointerTransparencyStep(TransparencyRamp& ramp, const PointerTransparencySettings& settings,
                                 bool idle, ULONGLONG now) {
    const auto active = TransparencyStepForPercent(settings.activePercent);
    const auto inactive = TransparencyStepForPercent(settings.idlePercent);
    if (active == inactive) {
        ramp.SnapTo(active, now);
        return active;
    }
    const auto [low, high] = std::minmax(active, inactive);
    const auto current = ramp.ValueAt(now);
    if (current < low || current > high) {
        ramp.SnapTo(std::clamp(current, low, high), now);
    }
    ramp.SetTarget(idle ? inactive : active,
                   idle ? settings.idleTransitionMs : settings.restoreMs, now);
    const auto requested = ramp.ValueAt(now);
    if (requested == active || requested == inactive) {
        return requested;
    }
    // Limit cached images per transition while keeping native alpha precision
    // for small changes.
    constexpr unsigned maxIntervals = 32;
    const unsigned interval = (high - low + maxIntervals - 1) / maxIntervals;
    return low + ((requested - low) / interval) * interval;
}

constexpr std::array kMappings = {
    CursorMapping{32652, Role::Vertical, CursorType::AutoscrollOrigin},
    CursorMapping{32653, Role::Horizontal, CursorType::AutoscrollOrigin},
    CursorMapping{32654, Role::Move, CursorType::AutoscrollOrigin},
    CursorMapping{32655, Role::Up, CursorType::AutoscrollArrows},
    CursorMapping{32656, Role::Up, CursorType::AutoscrollArrows, 4},
    CursorMapping{32657, Role::Up, CursorType::AutoscrollArrows, 6},
    CursorMapping{32658, Role::Up, CursorType::AutoscrollArrows, 2},
    CursorMapping{32659, Role::Up, CursorType::AutoscrollArrows, 7},
    CursorMapping{32660, Role::Up, CursorType::AutoscrollArrows, 1},
    CursorMapping{32661, Role::Up, CursorType::AutoscrollArrows, 5},
    CursorMapping{32662, Role::Up, CursorType::AutoscrollArrows, 3},
    CursorMapping{kArrowId, Role::Arrow, CursorType::MarginSelection, 0, true},
    CursorMapping{kLinkId, Role::Link, CursorType::Link},
    CursorMapping{kHorizontalResizeId, Role::Horizontal, CursorType::Resize},
    CursorMapping{kVerticalResizeId, Role::Vertical, CursorType::Resize},
    CursorMapping{kNwseResizeId, Role::ResizeNwse, CursorType::Resize},
    CursorMapping{kNeswResizeId, Role::ResizeNesw, CursorType::Resize},
    CursorMapping{kMoveId, Role::Move, CursorType::Move},
    CursorMapping{0, Role::Up, CursorType::SelectionArrows, 4},
    CursorMapping{0, Role::Up, CursorType::SelectionArrows, 2},
    CursorMapping{0, Role::Up, CursorType::SelectionArrows, 6},
    CursorMapping{0, Role::Up, CursorType::SelectionArrows, 3},
    CursorMapping{0, Role::Up, CursorType::SelectionArrows, 5},
    CursorMapping{kCrossId, Role::Cross, CursorType::Cell},
    CursorMapping{kTextId, Role::Text, CursorType::VerticalText, 2},
    CursorMapping{0, Role::Unavailable, CursorType::Unavailable},
    CursorMapping{0, Role::Indicator, CursorType::DragMove},
    CursorMapping{0, Role::Indicator, CursorType::DragCopy},
    CursorMapping{0, Role::Indicator, CursorType::DragLink},
};

struct ResourceMapping {
    WORD id;
    WORD systemId;
};

constexpr std::array kCommonControlsResources = {
    ResourceMapping{109, 32652}, ResourceMapping{110, 32653},
    ResourceMapping{111, 32654}, ResourceMapping{112, 32655},
    ResourceMapping{113, 32656}, ResourceMapping{114, 32658},
    ResourceMapping{115, 32657}, ResourceMapping{116, 32660},
    ResourceMapping{117, 32659}, ResourceMapping{118, 32662},
    ResourceMapping{119, 32661},
};

struct CursorFingerprint {
    uint64_t pixels;
    WORD systemId;
    int hotX = kShapeSize / 2;
    int hotY = kShapeSize / 2;
};

// Chromium variants package the same Windows cursor images under different IDs.
// Keep the color plane as well as the mask to distinguish the three idle states.
constexpr std::array kChromiumCursors = {
    CursorFingerprint{0x357a05e1db72cda9, 32658},  // East
    CursorFingerprint{0x1c43369d8a027071, 32654},  // Both axes
    CursorFingerprint{0xfb403a4219749d01, 32653},  // Horizontal
    CursorFingerprint{0xd2923fde86022921, 32652},  // Vertical
    CursorFingerprint{0x4ca73a7cfff22179, 32655},  // North
    CursorFingerprint{0x7f5820a966f2b7d0, 32660},  // Northeast
    CursorFingerprint{0x44ab733a9503e37e, 32659},  // Northwest
    CursorFingerprint{0x01610cf653deb089, 32656},  // South
    CursorFingerprint{0xf438f4b2379ecc48, 32662},  // Southeast
    CursorFingerprint{0x10ea8f9d7a1c0876, 32661},  // Southwest
    CursorFingerprint{0x7ce71739ad53d0d5, 32657},  // West
    CursorFingerprint{0x702794672c4a6ec5, kHorizontalResizeId, 10, 8},
    CursorFingerprint{0x19747d1629ec5525, kVerticalResizeId, 9, 10},
    CursorFingerprint{0x5d9bc833e83e07c8, kCrossId, 7, 7},
    CursorFingerprint{0xae4a396c7f94f919, kTextId, 9, 3},
};

constexpr std::array kGeckoResources = {
    ResourceMapping{4103, kCrossId}, ResourceMapping{4108, kHorizontalResizeId},
    ResourceMapping{4109, kVerticalResizeId}, ResourceMapping{4110, kTextId},
};

constexpr std::array kWinFormsCursors = {
    CursorFingerprint{0x3d2b81e973cf56e9, 32658, 10, 14},
    CursorFingerprint{0xd93d0fd3350a3d65, kVerticalResizeId, 15, 15},
    CursorFingerprint{0x71eb275f9ab04048, 32660, 12, 18},
    CursorFingerprint{0xaf7c0cde3dde97f9, 32654, 16, 15},
    CursorFingerprint{0x7d323e4f02f00091, 32653, 16, 15},
    CursorFingerprint{0x13f5d35db6fc2c31, 32652, 16, 15},
    CursorFingerprint{0xadbd3ff7cbab4a91, 32655, 15, 20},
    CursorFingerprint{0x0f8885c50070a3a2, 32659, 20, 18},
    CursorFingerprint{0x32816356d17c25b8, 32662, 12, 11},
    CursorFingerprint{0xa968ca07a7fce9e9, 32656, 16, 8},
    CursorFingerprint{0x6d15dc3f672c03c8, 32661, 19, 10},
    CursorFingerprint{0x0c50ddb1fa40c055, kHorizontalResizeId, 15, 15},
    CursorFingerprint{0x46ea5b501abd3e51, 32657, 21, 14},
};

// Some Office sizing handles share an outline, with the direction in the XOR plane.
constexpr std::array kOfficeResizeCursors = {
    CursorFingerprint{0x2689c39224fa1451, kNeswResizeId, 10, 10},
    CursorFingerprint{0xb2b90ccbfdaee413, kNeswResizeId, 9, 9},
    CursorFingerprint{0xe80141f08ed56999, kNwseResizeId, 9, 9},
    CursorFingerprint{0x15fc4d693e6441d7, kNwseResizeId, 9, 9},
};

const std::array kRoleIds = {
    IDC_SIZENS, IDC_SIZEWE, IDC_SIZEALL, IDC_UPARROW, IDC_ARROW, IDC_HAND, IDC_CROSS, IDC_IBEAM,
    IDC_SIZENWSE, IDC_SIZENESW, IDC_NO, IDC_ARROW,
};
constexpr size_t kRoleCount = static_cast<size_t>(Role::Count);
constexpr size_t kUnknownSlot = kMappings.size();
constexpr int kMaxSourceSize = 512;

consteval size_t OleTypeSlot(CursorType type) {
    size_t slot = kUnknownSlot;
    for (size_t i = 0; i < kMappings.size(); ++i) {
        if (kMappings[i].type != type) continue;
        if (slot != kUnknownSlot) return kUnknownSlot;
        slot = i;
    }
    return slot;
}

constexpr std::array kOleSlots = {
    OleTypeSlot(CursorType::Unavailable),
    OleTypeSlot(CursorType::DragMove),
    OleTypeSlot(CursorType::DragCopy),
    OleTypeSlot(CursorType::DragLink),
};
static_assert(std::find(kOleSlots.begin(), kOleSlots.end(), kUnknownSlot) == kOleSlots.end(),
              "Each OLE pointer type must have exactly one mapping");

constexpr size_t OleSlot(WORD id) {
    // OLE shares one no-drop pointer and repeats move, copy and link for scrolling.
    if (id == 1) return kOleSlots[0];
    return id >= 2 && id <= 7 ? kOleSlots[1 + (id - 2) % 3] : kUnknownSlot;
}

constexpr size_t SystemSlot(WORD id) {
    if (!id) {
        return kUnknownSlot;
    }
    for (size_t i = 0; i < kMappings.size(); ++i) {
        if (kMappings[i].systemId == id) {
            return i;
        }
    }
    return kUnknownSlot;
}

constexpr size_t SelectionSlot(unsigned eighthTurns) {
    for (size_t i = 0; i < kMappings.size(); ++i) {
        const auto& mapping = kMappings[i];
        if (mapping.type == CursorType::SelectionArrows && mapping.eighthTurns == eighthTurns) {
            return i;
        }
    }
    return kUnknownSlot;
}

struct CursorImage {
    int width = 0;
    int height = 0;
    int hotX = 0;
    int hotY = 0;
    // A monochrome cursor keeps the XOR plane below its AND plane.
    std::vector<uint32_t> mask;
    std::vector<uint32_t> color;
    std::vector<uint32_t> smoothPixels;
    bool colorHasAlpha = false;

    bool operator==(const CursorImage&) const = default;
};

struct CursorFrame {
    CursorImage image;
    DWORD duration;

    bool operator==(const CursorFrame&) const = default;
};

const std::vector<uint32_t>& TransparencyPixels(const CursorImage& image) {
    return image.colorHasAlpha ? image.color : image.smoothPixels;
}

CursorImage MakeTransparentImage(const CursorImage& original, unsigned step) {
    const auto& source = TransparencyPixels(original);
    if (source.empty() && step < TransparencyStepForPercent(50)) {
        return original;
    }
    CursorImage image;
    image.width = original.width;
    image.height = original.height;
    image.hotX = original.hotX;
    image.hotY = original.hotY;
    const size_t pixels = size_t(image.width) * image.height;
    image.mask.assign(pixels, 0x00FFFFFF);
    const auto opacity = kTransparencySteps - step;
    if (!opacity || source.empty()) {
        // AND = 1 and XOR = 0 leaves the background unchanged.
        image.mask.resize(pixels * 2);
        return image;
    }
    image.color.resize(pixels);
    for (size_t i = 0; i < pixels; ++i) {
        const uint32_t pixel = source[i];
        const uint32_t alpha = ((pixel >> 24) * opacity + kTransparencySteps / 2) / kTransparencySteps;
        if (alpha) {
            // Native cursor bitmaps take straight BGRA. Win32 applies alpha when drawing.
            image.color[i] = (pixel & 0x00FFFFFF) | (alpha << 24);
            image.mask[i] = 0;
            image.colorHasAlpha = true;
        }
    }
    return image;
}

enum class IndicatorShape { None, Square, Circle };
struct IndicatorStyle {
    IndicatorShape shape = IndicatorShape::None;
    uint32_t icon = 0, background = 0, border = 0;
    bool operator==(const IndicatorStyle&) const = default;
};

struct CursorSource {
    std::vector<CursorFrame> frames;
    HCURSOR firstAnimationFrame = nullptr;
    IndicatorStyle indicator;

    bool operator==(const CursorSource&) const = default;
};

struct IconBitmaps : ICONINFO {
    IconBitmaps() : ICONINFO{} {}
    ~IconBitmaps() {
        if (hbmMask) {
            DeleteObject(hbmMask);
        }
        if (hbmColor) {
            DeleteObject(hbmColor);
        }
    }
};

struct MemoryDc {
    HDC value = CreateCompatibleDC(nullptr);

    ~MemoryDc() {
        if (value) {
            DeleteDC(value);
        }
    }
};

struct Replacement {
    HCURSOR cursor = nullptr;
    bool smooth = false;
    uint64_t generation = 0;
};

struct CursorInstance {
    HCURSOR cursor;
    HCURSOR original;
    uint64_t generation;
    size_t slot;
    bool smooth;
    std::shared_ptr<const CursorSource> source;
};

struct TransparencyVariant {
    HCURSOR cursor;
    HCURSOR original;
    std::shared_ptr<const CursorSource> source;
    unsigned step;
};

struct TransparencySourceCacheEntry {
    HCURSOR cursor = nullptr;
    std::shared_ptr<const CursorSource> source;
    uint32_t schemeRevision = 0;
    ULONGLONG nextProbe = 0;
    uint64_t lastUsed = 0;
};

struct HostWindow {
    HWND root = nullptr;
    DWORD processId = 0;
    std::wstring path;
};

struct CursorShape {
    int width = 0;
    int height = 0;
    std::array<uint32_t, kShapeSize> rows{};

    bool operator==(const CursorShape&) const = default;
};

// Cropped silhouettes of shared Office pointers, independent of resource IDs.
constexpr std::array kOfficeShapes = {
    std::pair{SystemSlot(kArrowId), CursorShape{12, 20, {
        0x0c00, 0x0e00, 0x0f00, 0x0f80, 0x0fc0, 0x0fe0, 0x0ff0, 0x0ff8,
        0x0ffc, 0x0ffe, 0x0fff, 0x0ff0, 0x0ff0, 0x0e78, 0x0c78, 0x083c,
        0x003c, 0x001e, 0x001e, 0x000c,
    }}},
    std::pair{SystemSlot(kLinkId), CursorShape{17, 22, {
        0x0060, 0x00f0, 0x00f0, 0x00f0, 0x00f0, 0x03f0, 0x1ff0, 0x7ff0,
        0xfff0, 0x1fff7, 0x1ffff, 0x1ffff, 0x1fffe, 0x1fffc, 0x1fffc, 0x1fff8,
        0xfff8, 0xfff0, 0xfff0, 0x7fe0, 0x7fe0, 0x7fe0,
    }}},
    std::pair{SelectionSlot(4), CursorShape{9, 12, {
        0x7c, 0x7c, 0x7c, 0x7c, 0x7c, 0x7c, 0x1ff, 0x1ff,
        0xfe, 0x7c, 0x38, 0x10,
    }}},
    std::pair{SelectionSlot(2), CursorShape{12, 9, {
        0xc0, 0x1c0, 0x3ff, 0x7ff, 0xfff, 0x7ff, 0x3ff, 0x1c0, 0xc0,
    }}},
    std::pair{SelectionSlot(6), CursorShape{12, 9, {
        0x30, 0x38, 0xffc, 0xffe, 0xfff, 0xffe, 0xffc, 0x38, 0x30,
    }}},
    std::pair{SelectionSlot(3), CursorShape{13, 13, {
        0x8, 0x1c, 0x3e, 0x7f, 0xfe, 0x19fc, 0x1ff8, 0x1ff0,
        0x1fe0, 0x1fc0, 0x1fc0, 0x1fe0, 0x1fe0,
    }}},
    std::pair{SelectionSlot(5), CursorShape{10, 10, {
        0x80, 0x1c0, 0x3e0, 0x1f3, 0xff, 0x7f, 0x3f, 0x3f, 0x7f, 0x7f,
    }}},
    std::pair{SystemSlot(kCrossId), CursorShape{15, 15, {
        0x3f0, 0x7f0, 0x7f0, 0x7f0, 0x3fff, 0x7fff, 0x7fff, 0x7fff,
        0x7fff, 0x7fff, 0x7ffe, 0x7f0, 0x7f0, 0x7f0, 0x7e0,
    }}},
    std::pair{SystemSlot(kMoveId), CursorShape{17, 15, {
        0x100, 0x380, 0x7c0, 0xfe0, 0x27c8, 0x739c, 0xfffe, 0x1ffff,
        0xfffe, 0x739c, 0x27c8, 0xfe0, 0x7c0, 0x380, 0x100,
    }}},
    std::pair{SystemSlot(kMoveId), CursorShape{18, 18, {
        0x300, 0x780, 0xfc0, 0x1fe0, 0x1fe0, 0x6798, 0xe79c, 0x1fffe,
        0x3ffff, 0x3ffff, 0x1fffe, 0xe79c, 0x6798, 0x1fe0, 0x1fe0, 0xfc0,
        0x780, 0x300,
    }}},
    std::pair{SystemSlot(kMoveId), CursorShape{19, 19, {
        0x200, 0x700, 0xf80, 0x1fc0, 0x1fc0, 0x700, 0xc718, 0x1c71c,
        0x3fafe, 0x7ffff, 0x3fafe, 0x1c71c, 0xc718, 0x700, 0x1fc0, 0x1fc0,
        0xf80, 0x700, 0x200,
    }}},
    std::pair{SystemSlot(kMoveId), CursorShape{20, 28, {
        0x200, 0x700, 0xf80, 0x1fc0, 0x1fc0, 0x700, 0xc718, 0x1c71c,
        0x3f8fe, 0x7faff, 0x3fefe, 0x1ce1c, 0xde18, 0x3e00, 0x7fc0, 0xffc0,
        0x1ff80, 0x3ff00, 0x7fe00, 0xffe00, 0xfe00, 0x1ee00, 0x1e600, 0x3c200,
        0x3c000, 0x78000, 0x78000, 0x70000,
    }}},
    std::pair{SystemSlot(kNwseResizeId), CursorShape{13, 13, {
        0x7f, 0x7f, 0x3f, 0x1f, 0x3f, 0x77, 0x18e3, 0x1dc0,
        0x1f80, 0x1f00, 0x1f80, 0x1fc0, 0x1fc0,
    }}},
    std::pair{SystemSlot(kNeswResizeId), CursorShape{13, 13, {
        0x1fc0, 0x1fc0, 0x1f80, 0x1f00, 0x1f80, 0x1dc0, 0x18e3, 0x77,
        0x3f, 0x1f, 0x3f, 0x7f, 0x7f,
    }}},
    std::pair{SystemSlot(kHorizontalResizeId), CursorShape{17, 15, {
        0x6c0, 0x6c0, 0x6c0, 0x6c0, 0x36d8, 0x76dc, 0xfefe, 0x1feff,
        0xfefe, 0x76dc, 0x36d8, 0x6c0, 0x6c0, 0x6c0, 0x6c0,
    }}},
    std::pair{SystemSlot(kVerticalResizeId), CursorShape{15, 17, {
        0x80, 0x1c0, 0x3e0, 0x7f0, 0x7f0, 0x1c0, 0x7fff, 0x7fff,
        0x0, 0x7fff, 0x7fff, 0x1c0, 0x7f0, 0x7f0, 0x3e0, 0x1c0, 0x80,
    }}},
    // Worksheet headers have variants with different separator thicknesses.
    std::pair{SystemSlot(kHorizontalResizeId), CursorShape{18, 18, {
        0x780, 0x780, 0x780, 0x780, 0x780, 0x6798, 0xe79c, 0x1fffe,
        0x3ffff, 0x3ffff, 0x1fffe, 0xe79c, 0x6798, 0x780, 0x780, 0x780,
        0x780, 0x780,
    }}},
    std::pair{SystemSlot(kVerticalResizeId), CursorShape{18, 18, {
        0x300, 0x780, 0xfc0, 0x1fe0, 0x1fe0, 0x780, 0x780, 0x3ffff,
        0x3ffff, 0x3ffff, 0x3ffff, 0x780, 0x780, 0x1fe0, 0x1fe0, 0xfc0,
        0x780, 0x300,
    }}},
    std::pair{SystemSlot(kHorizontalResizeId), CursorShape{18, 18, {
        0xfc0, 0xfc0, 0xfc0, 0xfc0, 0xfc0, 0x6fd8, 0xefdc, 0x1fffe,
        0x3ffff, 0x3ffff, 0x1fffe, 0xefdc, 0x6fd8, 0xfc0, 0xfc0, 0xfc0,
        0xfc0, 0xfc0,
    }}},
    std::pair{SystemSlot(kVerticalResizeId), CursorShape{18, 18, {
        0x300, 0x780, 0xfc0, 0x1fe0, 0x1fe0, 0x780, 0x3ffff, 0x3ffff,
        0x3ffff, 0x3ffff, 0x3ffff, 0x3ffff, 0x780, 0x1fe0, 0x1fe0, 0xfc0,
        0x780, 0x300,
    }}},
};

enum class Target { Windows, Chromium, Gecko, Qt, Office };

struct CursorMatch {
    size_t slot = kUnknownSlot;
    Target target = Target::Windows;
};

std::array<CursorShape, kLastAutoscrollId - kFirstAutoscrollId + 1> g_referenceShapes;
std::array<std::optional<Replacement>, kMappings.size()> g_replacements;
std::array<std::shared_ptr<const CursorSource>, kRoleCount> g_sources;
std::array<bool, kRoleCount> g_needsRefresh;
std::array<ULONGLONG, kRoleCount> g_nextSourceProbe;
std::vector<HCURSOR> g_retired;
std::vector<CursorInstance> g_instances;
std::mutex g_mutex;
std::once_flag g_referenceShapesInit;
std::atomic<bool> g_hasInstances;
std::atomic<bool> g_hasTransparencyVariants;
std::vector<TransparencyVariant> g_transparencyVariants;
size_t g_transparencyPixels;
std::array<TransparencySourceCacheEntry, kRecentTransparencySources> g_transparencySources;
uint64_t g_transparencySourceUseCount;
std::atomic<uint32_t> g_schemeRevision;
PointerTransparencySettings g_pointerTransparency;
uint64_t g_transparencySettingsRevision;
std::atomic<unsigned> g_activeTransparencyStep;
std::atomic<unsigned> g_transparencyGroups;
thread_local struct {
    std::optional<unsigned> step;
    DWORD timestamp = 0;
} g_pointerTransparencyRequest;
UINT g_transparencyMessage;
std::atomic<HWND> g_transparencyWindow;
std::condition_variable g_transparencyRestored;
std::mutex g_observerSettingsMutex;
PointerTransparencySettings g_observerSettings;
std::mutex g_observerMutex;
HANDLE g_observerStop;
HANDLE g_observerWake;
HANDLE g_observerThread;
decltype(&DispatchMessageW) g_dispatchMessageWOriginal;
decltype(&DispatchMessageA) g_dispatchMessageAOriginal;
decltype(&DefWindowProcW) g_defWindowProcWOriginal;
decltype(&DefWindowProcA) g_defWindowProcAOriginal;
std::atomic<uint32_t> g_enabledTargets;
std::atomic<uint32_t> g_enabledTypes;
std::atomic<bool> g_isOffice;
std::atomic<bool> g_processExcluded;
std::atomic<bool> g_hasExclusions;
std::vector<std::wstring> g_excludedApplications;
HostWindow g_hostWindow;
uint32_t g_smoothingTypes;
bool g_stopping;
bool g_watchStarted;
unsigned g_activeCalls;
uint64_t g_nextGeneration;
HKEY g_cursorsKey;
HANDLE g_changeEvent;
decltype(&SetCursor) g_setCursorOriginal;
decltype(&GetCursor) g_getCursorOriginal;
template <size_t N>
size_t ResourceSlot(WORD id, const std::array<ResourceMapping, N>& resources) {
    for (const auto& resource : resources) {
        if (resource.id == id) {
            return SystemSlot(resource.systemId);
        }
    }
    return kUnknownSlot;
}

bool HasModuleName(std::wstring_view path, std::wstring_view module) {
    const auto slash = path.find_last_of(L"\\/");
    if (slash != path.npos) {
        path.remove_prefix(slash + 1);
    }
    return path.size() == module.size() &&
           CompareStringOrdinal(path.data(), static_cast<int>(path.size()),
                                module.data(), static_cast<int>(module.size()),
                                TRUE) == CSTR_EQUAL;
}

bool IsChromiumChildProcess() {
    std::wstring_view commandLine(GetCommandLineW());
    if (!commandLine.contains(L"--type=")) {
        return false;
    }
    // Parse argument boundaries instead of matching switches inside quoted paths
    // or document names. Keep Windows' quote/backslash rules without shell32.
    std::wstring argument;
    const auto nextArgument = [&]() {
        const auto first = commandLine.find_first_not_of(L" \t");
        if (first == std::wstring_view::npos) return false;
        commandLine.remove_prefix(first);
        argument.clear();
        bool quoted = false;
        size_t i = 0;
        while (i < commandLine.size() && (quoted || (commandLine[i] != L' ' && commandLine[i] != L'\t'))) {
            size_t slashes = 0;
            while (i < commandLine.size() && commandLine[i] == L'\\') {
                ++slashes;
                ++i;
            }
            if (i < commandLine.size() && commandLine[i] == L'"') {
                argument.append(slashes / 2, L'\\');
                if (slashes % 2) {
                    argument += L'"';
                } else if (quoted && i + 1 < commandLine.size() && commandLine[i + 1] == L'"') {
                    argument += L'"';
                    ++i;
                } else {
                    quoted = !quoted;
                }
                ++i;
            } else {
                argument.append(slashes, L'\\');
                if (i == commandLine.size() || (!quoted && (commandLine[i] == L' ' || commandLine[i] == L'\t'))) break;
                argument += commandLine[i++];
            }
        }
        commandLine.remove_prefix(i);
        return true;
    };
    nextArgument();  // Executable name is not a switch.
    bool type = false;
    bool chromiumHandle = false;
    while (nextArgument()) {
        type |= argument == L"--type=renderer" || argument == L"--type=gpu-process" ||
                argument == L"--type=utility";
        chromiumHandle |= argument.starts_with(L"--field-trial-handle=") ||
                          argument.starts_with(L"--mojo-platform-channel-handle=");
    }
    return type && chromiumHandle;
}

bool ObserveOffice() {
    if (g_isOffice.load(std::memory_order_relaxed)) {
        return true;
    }
    thread_local ULONGLONG nextProbe;
    const auto now = GetTickCount64();
    if (now < nextProbe) {
        return false;
    }
    nextProbe = now + 250;
    // The common Office runtime can be loaded after the mod starts.
    if (GetModuleHandleW(L"mso20win32client.dll")) {
        g_isOffice.store(true, std::memory_order_relaxed);
        return true;
    }
    return false;
}

BITMAPINFO ColorBitmapInfo(int width, int height) {
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    return info;
}

bool ReadBitmap(HDC dc,
                HBITMAP bitmap,
                int width,
                int height,
                std::vector<uint32_t>& pixels) {
    pixels.resize(size_t(width) * height);
    auto info = ColorBitmapInfo(width, height);
    return GetDIBits(dc, bitmap, 0, height, pixels.data(), &info,
                     DIB_RGB_COLORS) == height;
}

std::vector<uint32_t> DrawAlphaCursor(HCURSOR cursor, HDC dc, int width, int height) {
    auto info = ColorBitmapInfo(width, height);
    void* pixels = nullptr;
    IconBitmaps bitmap;
    bitmap.hbmColor = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &pixels, nullptr, 0);
    if (!bitmap.hbmColor || !pixels) {
        return {};
    }

    const size_t count = size_t(width) * height;
    std::vector<uint32_t> result(count);
    HGDIOBJ previous = SelectObject(dc, bitmap.hbmColor);
    if (!previous || previous == HGDI_ERROR) {
        return {};
    }
    std::memset(pixels, 0, count * sizeof(uint32_t));
    const bool drawn = DrawIconEx(dc, 0, 0, cursor, width, height, 0,
                                 nullptr, DI_NORMAL | DI_NOMIRROR);
    GdiFlush();
    SelectObject(dc, previous);
    if (!drawn) {
        return {};
    }
    // Drawing into a transparent surface gives premultiplied BGRA.
    std::memcpy(result.data(), pixels, count * sizeof(uint32_t));
    return result;
}

std::vector<uint32_t> MaskToAlphaPixels(const CursorImage& image) {
    const size_t count = size_t(image.width) * image.height;
    std::vector<uint32_t> result(count);
    for (size_t i = 0; i < count; ++i) {
        const uint32_t xorPixel = (image.color.empty() ? image.mask[count + i]
                                                      : image.color[i]) & 0x00FFFFFF;
        if (image.mask[i] & 0x00FFFFFF) {
            if (xorPixel) {
                // An inverted background cannot be represented with alpha blending.
                return {};
            }
        } else {
            result[i] = 0xFF000000 | xorPixel;
        }
    }
    return result;
}

std::optional<CursorImage> ReadCursorBitmaps(HCURSOR cursor, const ICONINFO& info,
                                            bool prepareSmoothing, int maxSize) {
    if (info.fIcon || !info.hbmMask) {
        return std::nullopt;
    }

    BITMAP mask{};
    if (!GetObjectW(info.hbmMask, sizeof(mask), &mask)) {
        return std::nullopt;
    }

    CursorImage image;
    image.width = mask.bmWidth;
    image.height = info.hbmColor ? mask.bmHeight : mask.bmHeight / 2;
    if (image.width < 1 || image.width > maxSize || image.height < 1 ||
        image.height > maxSize || info.xHotspot >= DWORD(image.width) ||
        info.yHotspot >= DWORD(image.height) ||
        (!info.hbmColor && mask.bmHeight != 2 * image.height)) {
        return std::nullopt;
    }

    image.hotX = static_cast<int>(info.xHotspot);
    image.hotY = static_cast<int>(info.yHotspot);
    MemoryDc dc;
    if (!dc.value || !ReadBitmap(dc.value, info.hbmMask, image.width,
                                 mask.bmHeight, image.mask)) {
        return std::nullopt;
    }

    if (info.hbmColor) {
        BITMAP color{};
        if (!GetObjectW(info.hbmColor, sizeof(color), &color) ||
            color.bmWidth != image.width || color.bmHeight != image.height ||
            !ReadBitmap(dc.value, info.hbmColor, image.width, image.height,
                        image.color)) {
            return std::nullopt;
        }
        image.colorHasAlpha = std::any_of(image.color.begin(), image.color.end(),
                                         [](uint32_t pixel) { return pixel >> 24; });
    }

    if (prepareSmoothing) {
        image.smoothPixels = image.colorHasAlpha ? DrawAlphaCursor(cursor, dc.value, image.width, image.height)
                                               : MaskToAlphaPixels(image);
    }
    return image;
}

std::optional<CursorImage> ReadCursor(HCURSOR cursor, bool prepareSmoothing,
                                     int maxSize = kMaxSourceSize) {
    IconBitmaps info;
    if (!cursor || !GetIconInfo(cursor, &info)) {
        return std::nullopt;
    }
    return ReadCursorBitmaps(cursor, info, prepareSmoothing, maxSize);
}

CursorShape MakeShape(const CursorImage& image) {
    const size_t plane = size_t(image.width) * image.height;
    const bool hasAlpha = std::any_of(image.color.begin(), image.color.end(),
                                     [](uint32_t pixel) { return pixel >> 24; });
    const auto visible = [&](int x, int y) {
        const size_t i = size_t(y) * image.width + x;
        const uint32_t pixel = image.color.empty() ? image.mask[plane + i]
                                                  : image.color[i];
        if (hasAlpha) {
            return (pixel >> 24) >= 128;
        }
        return !(image.mask[i] & 0x00FFFFFF) || (pixel & 0x00FFFFFF) != 0;
    };

    int left = image.width, right = -1;
    int top = image.height, bottom = -1;
    for (int y = 0; y < image.height; ++y) {
        for (int x = 0; x < image.width; ++x) {
            if (visible(x, y)) {
                left = (std::min)(left, x);
                right = (std::max)(right, x);
                top = (std::min)(top, y);
                bottom = (std::max)(bottom, y);
            }
        }
    }
    if (right < 0 || right - left >= kShapeSize || bottom - top >= kShapeSize) {
        return {};
    }

    // Office editions can pad the same figure differently or move its hotspot.
    CursorShape shape{right - left + 1, bottom - top + 1};
    for (int y = top; y <= bottom; ++y) {
        for (int x = left; x <= right; ++x) {
            if (visible(x, y)) {
                shape.rows[y - top] |= uint32_t{1} << (x - left);
            }
        }
    }
    return shape;
}

std::optional<CursorImage> LoadResourceImage(HMODULE module, PCWSTR name) {
    const auto cursor = static_cast<HCURSOR>(LoadImageW(module, name, IMAGE_CURSOR,
                                                       kShapeSize, kShapeSize, 0));
    if (!cursor) {
        return std::nullopt;
    }

    std::optional<CursorImage> image;
    try {
        image = ReadCursor(cursor, false, kShapeSize);
    } catch (...) {
        DestroyCursor(cursor);
        throw;
    }
    DestroyCursor(cursor);
    return image;
}

CursorShape LoadResourceShape(HMODULE module, PCWSTR name) {
    const auto image = LoadResourceImage(module, name);
    return image ? MakeShape(*image) : CursorShape{};
}

size_t FindOfficeSlot(const CursorShape& shape) {
    if (!shape.width) {
        return kUnknownSlot;
    }
    for (const auto& [slot, reference] : kOfficeShapes) {
        if (reference == shape) {
            return slot;
        }
    }
    std::call_once(g_referenceShapesInit, [] {
        for (WORD id = kFirstAutoscrollId; id <= kLastAutoscrollId; ++id) {
            g_referenceShapes[id - kFirstAutoscrollId] =
                LoadResourceShape(nullptr, MAKEINTRESOURCEW(id));
        }
    });

    for (size_t i = 0; i < g_referenceShapes.size(); ++i) {
        if (g_referenceShapes[i] == shape) {
            return SystemSlot(static_cast<WORD>(kFirstAutoscrollId + i));
        }
    }
    return kUnknownSlot;
}

template <size_t N>
size_t FindFingerprintSlot(const CursorImage& image,
                           const std::array<CursorFingerprint, N>& fingerprints) {
    if (image.width != kShapeSize || image.height != kShapeSize) {
        return kUnknownSlot;
    }
    const auto matchesHotspot = [&](const CursorFingerprint& known) {
        return known.hotX == image.hotX && known.hotY == image.hotY;
    };
    if (std::none_of(fingerprints.begin(), fingerprints.end(), matchesHotspot)) {
        return kUnknownSlot;
    }
    uint64_t hash = 0xcbf29ce484222325;
    for (const auto* plane : {&image.mask, &image.color}) {
        for (uint32_t pixel : *plane) {
            hash = (hash ^ pixel) * 0x100000001b3;
        }
    }
    for (const auto& known : fingerprints) {
        if (known.pixels == hash && matchesHotspot(known)) {
            return SystemSlot(known.systemId);
        }
    }
    return kUnknownSlot;
}

size_t FindQtSplitterSlot(const CursorImage& image) {
    struct Splitter {
        int size;
        int hotX;
        int hotY;
        uint64_t mask;
        WORD systemId;
    };
    // Qt creates these handles from PNGs, so GetIconInfoEx has no resource ID.
    constexpr std::array splitters = {
        Splitter{32, 11, 11, 0xce3de8a32fb52cae, kVerticalResizeId},
        Splitter{48, 16, 17, 0xb08f48e137820f25, kVerticalResizeId},
        Splitter{64, 22, 22, 0x43f54dc870c43aa9, kVerticalResizeId},
        Splitter{32, 11, 11, 0x5ca6f5b51c206092, kHorizontalResizeId},
        Splitter{48, 16, 17, 0xf0c2ba92e0955965, kHorizontalResizeId},
        Splitter{64, 22, 22, 0x55eb77441590bd35, kHorizontalResizeId},
    };
    if (image.color.empty() || image.width != image.height) {
        return kUnknownSlot;
    }
    uint64_t mask = 0xcbf29ce484222325;
    for (uint32_t pixel : image.color) {
        mask = (mask ^ ((pixel >> 24) >= 128)) * 0x100000001b3;
    }
    for (const auto& splitter : splitters) {
        if (splitter.size == image.width && splitter.hotX == image.hotX &&
            splitter.hotY == image.hotY && splitter.mask == mask) {
            return SystemSlot(splitter.systemId);
        }
    }
    return kUnknownSlot;
}

BOOL CALLBACK FindChromiumPanningResource(HMODULE module, LPCWSTR, LPWSTR name, LONG_PTR data) {
    auto& found = *reinterpret_cast<bool*>(data);
    try {
        const auto image = LoadResourceImage(module, name);
        if (image) {
            const auto slot = FindFingerprintSlot(*image, kChromiumCursors);
            if (slot != kUnknownSlot && kMappings[slot].systemId >= kFirstAutoscrollId) {
                found = true;
                return FALSE;
            }
        }
        return TRUE;
    } catch (...) {
        return FALSE;
    }
}

bool HasChromiumPanningResources(PCWSTR name) {
    // IdentifyCursor already caches recognition; no heap-owned TLS may outlive
    // this DLL on a host UI thread.
    bool matches = false;
    HMODULE module = nullptr;
    if (*name && GetModuleHandleExW(0, name, &module)) {
        EnumResourceNamesW(module, MAKEINTRESOURCEW(12), FindChromiumPanningResource,
                           reinterpret_cast<LONG_PTR>(&matches));
        FreeLibrary(module);
    }
    return matches;
}

CursorMatch ReadResourceSlot(HCURSOR cursor, bool office) {
    ICONINFOEXW info{sizeof(info)};
    if (!GetIconInfoExW(cursor, &info)) {
        return {};
    }
    IconBitmaps bitmaps;
    bitmaps.fIcon = info.fIcon;
    bitmaps.xHotspot = info.xHotspot;
    bitmaps.yHotspot = info.yHotspot;
    bitmaps.hbmMask = info.hbmMask;
    bitmaps.hbmColor = info.hbmColor;

    if (info.fIcon) {
        return {};
    }
    if (HasModuleName(info.szModName, L"USER32") ||
        HasModuleName(info.szModName, L"user32.dll")) {
        // Native move and resize handles already use the active Windows scheme.
        return info.wResID >= kFirstAutoscrollId && info.wResID <= kLastAutoscrollId
            ? CursorMatch{SystemSlot(info.wResID), office ? Target::Office : Target::Windows}
            : CursorMatch{};
    }
    if (HasModuleName(info.szModName, L"ole32.dll")) {
        return {OleSlot(info.wResID), office ? Target::Office : Target::Windows};
    }
    if (HasModuleName(info.szModName, L"comctl32.dll")) {
        return {ResourceSlot(info.wResID, kCommonControlsResources),
                office ? Target::Office : Target::Windows};
    }
    const bool named = *info.szModName;
    const bool gecko = HasModuleName(info.szModName, L"xul.dll");
    const size_t geckoSlot = gecko ? ResourceSlot(info.wResID, kGeckoResources) : kUnknownSlot;
    if (gecko && geckoSlot == kUnknownSlot) {
        return {};
    }
    const bool qtCandidate = !named && bitmaps.hbmColor &&
        (info.xHotspot == 11 || info.xHotspot == 16 || info.xHotspot == 22);
    const bool winForms = !named &&
        (GetModuleHandleW(L"clr.dll") || GetModuleHandleW(L"coreclr.dll"));
    if (!named && !office && !qtCandidate && !winForms) {
        return {};
    }

    const auto findSlot = [&](const CursorImage& image) -> CursorMatch {
        const auto chromiumSlot = named ? FindFingerprintSlot(image, kChromiumCursors)
                                        : kUnknownSlot;
        if (gecko) {
            return {chromiumSlot == geckoSlot ? geckoSlot : kUnknownSlot, Target::Gecko};
        }
        if (qtCandidate) {
            const auto qtSlot = FindQtSplitterSlot(image);
            if (qtSlot != kUnknownSlot) {
                return {qtSlot, Target::Qt};
            }
        }
        if (winForms) {
            const auto formsSlot = FindFingerprintSlot(image, kWinFormsCursors);
            if (formsSlot != kUnknownSlot) {
                return {formsSlot, Target::Windows};
            }
        }
        if (chromiumSlot != kUnknownSlot &&
            (!office || HasChromiumPanningResources(info.szModName))) {
            return {chromiumSlot, Target::Chromium};
        }
        if (office) {
            const auto slot = FindFingerprintSlot(image, kOfficeResizeCursors);
            return {slot != kUnknownSlot ? slot : FindOfficeSlot(MakeShape(image)), Target::Office};
        }
        return {};
    };
    const auto image = ReadCursorBitmaps(cursor, bitmaps, false, kShapeSize * 2);
    if (image) {
        const auto match = findSlot(*image);
        if (match.slot != kUnknownSlot ||
            (!office && image->width == kShapeSize && image->height == kShapeSize)) {
            return match;
        }
    }

    // A DPI-specific copy can differ from the original resource's 32px raster.
    PCWSTR name = info.wResID ? MAKEINTRESOURCEW(info.wResID) : info.szResName;
    HMODULE module = nullptr;
    if (!named || (!info.wResID && !*name) ||
        !GetModuleHandleExW(0, info.szModName, &module)) {
        return {};
    }

    std::optional<CursorImage> resource;
    try {
        resource = LoadResourceImage(module, name);
    } catch (...) {
        FreeLibrary(module);
        throw;
    }
    FreeLibrary(module);
    return resource ? findSlot(*resource) : CursorMatch{};
}

CursorMatch IdentifyCursor(HCURSOR cursor) {
    if (!cursor) {
        return {};
    }

    struct Lookup {
        HCURSOR cursor = nullptr;
        CursorMatch match;
        bool office = false;
    };
    // Bounded per GUI thread. Normal mouse movement usually hits the same slot.
    thread_local std::array<Lookup, 32> entries;
    const uintptr_t key = reinterpret_cast<uintptr_t>(cursor);
    auto& entry = entries[(key ^ (key >> 16)) % entries.size()];
    const bool office = ObserveOffice();
    if (entry.cursor != cursor || entry.office != office) {
        entry = {cursor, ReadResourceSlot(cursor, office), office};
    }
    return entry.match;
}

uint32_t SampleSmooth(const CursorImage& source, double centerX, double centerY,
                      double cosine, double sine) {
    // The outer taps reach adjacent pixels at exact right angles as well.
    constexpr std::array offsets = {-0.5625, -0.1875, 0.1875, 0.5625};
    constexpr std::array weights = {2u, 6u, 6u, 2u};
    constexpr unsigned totalWeight = 16 * 16;
    std::array<unsigned, 4> channels{};
    for (size_t j = 0; j < offsets.size(); ++j) {
        const double y = offsets[j];
        for (size_t k = 0; k < offsets.size(); ++k) {
            const double x = offsets[k];
            const int sx = static_cast<int>(std::lround(centerX + x * cosine + y * sine));
            const int sy = static_cast<int>(std::lround(centerY - x * sine + y * cosine));
            if (sx < 0 || sx >= source.width || sy < 0 || sy >= source.height) {
                continue;
            }
            const uint32_t pixel = source.smoothPixels[size_t(sy) * source.width + sx];
            const unsigned weight = weights[j] * weights[k];
            for (unsigned i = 0; i < channels.size(); ++i) {
                channels[i] += weight * ((pixel >> (8 * i)) & 0xFF);
            }
        }
    }

    uint32_t result = 0;
    for (unsigned i = 0; i < channels.size(); ++i) {
        result |= ((channels[i] + totalWeight / 2) / totalWeight) << (8 * i);
    }
    return result;
}

struct RotationGeometry {
    double cosine, sine;
    int hotX, hotY, width, height;
};

RotationGeometry GetRotationGeometry(const CursorImage& source, unsigned eighthTurns, bool smooth) {
    const double angle = eighthTurns * (3.14159265358979323846 / 4.0);
    // Round the exact right angles so trigonometric error cannot add a row.
    const double cosine = eighthTurns % 2 ? std::cos(angle) : std::round(std::cos(angle));
    const double sine = eighthTurns % 2 ? std::sin(angle) : std::round(std::sin(angle));

    double minX = 0, maxX = 0, minY = 0, maxY = 0;
    for (int x : {-source.hotX, source.width - 1 - source.hotX}) {
        for (int y : {-source.hotY, source.height - 1 - source.hotY}) {
            const double rx = x * cosine - y * sine;
            const double ry = x * sine + y * cosine;
            minX = (std::min)(minX, rx);
            maxX = (std::max)(maxX, rx);
            minY = (std::min)(minY, ry);
            maxY = (std::max)(maxY, ry);
        }
    }

    const int margin = smooth ? 1 : 0;
    const int hotX = margin - static_cast<int>(std::floor(minX));
    const int hotY = margin - static_cast<int>(std::floor(minY));
    return {cosine, sine, hotX, hotY,
            hotX + static_cast<int>(std::ceil(maxX)) + 1 + margin,
            hotY + static_cast<int>(std::ceil(maxY)) + 1 + margin};
}

CursorImage Rotate(const CursorImage& source, unsigned eighthTurns, bool smooth) {
    const bool monochrome = source.color.empty() && !smooth;
    const auto [cosine, sine, hotX, hotY, width, height] =
        GetRotationGeometry(source, eighthTurns, smooth);
    CursorImage result;
    result.hotX = hotX;
    result.hotY = hotY;
    result.width = width;
    result.height = height;
    const size_t plane = size_t(result.width) * result.height;
    const size_t sourcePlane = size_t(source.width) * source.height;
    result.mask.assign(plane, 0x00FFFFFF);
    if (monochrome) {
        result.mask.resize(plane * 2);
    } else {
        result.color.resize(plane);
    }

    for (int y = 0; y < result.height; ++y) {
        for (int x = 0; x < result.width; ++x) {
            const int dx = x - result.hotX;
            const int dy = y - result.hotY;
            const size_t to = size_t(y) * result.width + x;
            if (smooth) {
                const uint32_t pixel = SampleSmooth(source,
                    dx * cosine + dy * sine + source.hotX,
                    -dx * sine + dy * cosine + source.hotY, cosine, sine);
                result.color[to] = pixel;
                if (pixel >> 24) {
                    result.mask[to] = 0;
                }
                continue;
            }

            const int sx = static_cast<int>(std::lround(dx * cosine + dy * sine)) +
                           source.hotX;
            const int sy = static_cast<int>(std::lround(-dx * sine + dy * cosine)) +
                           source.hotY;
            if (sx < 0 || sx >= source.width || sy < 0 || sy >= source.height) {
                continue;
            }

            const size_t from = size_t(sy) * source.width + sx;
            result.mask[to] = source.mask[from];
            if (monochrome) {
                result.mask[plane + to] = source.mask[sourcePlane + from];
            } else {
                result.color[to] = source.color[from];
            }
        }
    }

    return result;
}

CursorImage Mirror(CursorImage image) {
    image.hotX = image.width - 1 - image.hotX;
    for (auto* plane : {&image.mask, &image.color}) {
        for (size_t row = 0; row < plane->size(); row += image.width) {
            std::reverse(plane->data() + row, plane->data() + row + image.width);
        }
    }
    return image;
}

HCURSOR MakeCursor(const CursorImage& image) {
    const int maskHeight = image.color.empty() ? image.height * 2 : image.height;
    // CreateBitmap takes scan lines aligned to a WORD for a monochrome DDB.
    const size_t stride = (size_t(image.width) + 15) / 16 * 2;
    std::vector<BYTE> maskBits(stride * maskHeight);
    for (int y = 0; y < maskHeight; ++y) {
        for (int x = 0; x < image.width; ++x) {
            if (image.mask[size_t(y) * image.width + x] & 0x00FFFFFF) {
                maskBits[size_t(y) * stride + x / 8] |= BYTE(0x80 >> (x % 8));
            }
        }
    }

    IconBitmaps info;
    info.xHotspot = image.hotX;
    info.yHotspot = image.hotY;
    info.hbmMask = CreateBitmap(image.width, maskHeight, 1, 1, maskBits.data());
    if (!info.hbmMask) {
        return nullptr;
    }

    if (!image.color.empty()) {
        auto dib = ColorBitmapInfo(image.width, image.height);
        void* pixels = nullptr;
        info.hbmColor = CreateDIBSection(nullptr, &dib, DIB_RGB_COLORS, &pixels,
                                         nullptr, 0);
        if (!info.hbmColor || !pixels) {
            return nullptr;
        }
        std::memcpy(pixels, image.color.data(), image.color.size() * sizeof(uint32_t));
    }

    return CreateIconIndirect(&info);
}

// User32 exposes the source step count, frame handles, and durations in jiffies.
// Resolve it dynamically so static cursors keep working if the export is absent.
using GetCursorFrameInfoFn = HCURSOR(WINAPI*)(HCURSOR, DWORD, DWORD, DWORD*, DWORD*);

GetCursorFrameInfoFn CursorFrameInfo() {
    static const auto frameInfo = reinterpret_cast<GetCursorFrameInfoFn>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetCursorFrameInfo"));
    return frameInfo;
}

CursorImage TransformCursor(const CursorImage& image, const CursorMapping& mapping,
                            bool smooth) {
    smooth = smooth && !image.smoothPixels.empty();
    if (mapping.mirror) {
        return Mirror(image);
    }
    return mapping.eighthTurns || smooth ? Rotate(image, mapping.eighthTurns, smooth) : image;
}

class RiffBuffer {
public:
    void WriteWord(WORD value) {
        bytes.push_back(static_cast<BYTE>(value));
        bytes.push_back(static_cast<BYTE>(value >> 8));
    }

    void WriteDword(DWORD value) {
        WriteWord(LOWORD(value));
        WriteWord(HIWORD(value));
    }

    size_t BeginChunk(const char (&id)[5]) {
        bytes.insert(bytes.end(), id, id + 4);
        const size_t sizeField = bytes.size();
        WriteDword(0);
        return sizeField;
    }

    void EndChunk(size_t sizeField) {
        const size_t size = bytes.size() - sizeField - sizeof(DWORD);
        for (size_t i = 0; i < sizeof(DWORD); ++i) {
            bytes[sizeField + i] = static_cast<BYTE>(size >> (8 * i));
        }
        if (size % 2) {
            bytes.push_back(0);
        }
    }

#ifdef CSE_TEST_RIFF_ALLOCATOR
    std::vector<BYTE, CSE_TEST_RIFF_ALLOCATOR> bytes;
#else
    std::vector<BYTE> bytes;
#endif
};

size_t MaskStride(int width) {
    return (size_t(width) + 31) / 32 * 4;
}

size_t FrameBitmapBytes(int width, int height) {
    return (size_t(width) * sizeof(DWORD) + MaskStride(width)) * height;
}

void AppendCursorFrame(RiffBuffer& riff, const CursorImage& image) {
    const auto chunk = riff.BeginChunk("icon");
    const size_t area = size_t(image.width) * image.height;
    const size_t maskStride = MaskStride(image.width);
    const size_t bitmapSize = FrameBitmapBytes(image.width, image.height);

    // A complete single-image CUR file inside the ANI frame chunk.
    riff.WriteWord(0);
    riff.WriteWord(2);
    riff.WriteWord(1);
    riff.bytes.push_back(static_cast<BYTE>(image.width));
    riff.bytes.push_back(static_cast<BYTE>(image.height));
    riff.WriteWord(0);
    riff.WriteWord(static_cast<WORD>(image.hotX));
    riff.WriteWord(static_cast<WORD>(image.hotY));
    riff.WriteDword(static_cast<DWORD>(sizeof(BITMAPINFOHEADER) + bitmapSize));
    riff.WriteDword(22);
    riff.WriteDword(sizeof(BITMAPINFOHEADER));
    riff.WriteDword(image.width);
    riff.WriteDword(image.height * 2);
    riff.WriteWord(1);
    riff.WriteWord(32);
    for (DWORD value : {DWORD{BI_RGB}, static_cast<DWORD>(bitmapSize), 0ul, 0ul, 0ul, 0ul}) {
        riff.WriteDword(value);
    }

    for (int y = image.height - 1; y >= 0; --y) {
        for (int x = 0; x < image.width; ++x) {
            const size_t i = size_t(y) * image.width + x;
            riff.WriteDword(image.color.empty() ? image.mask[area + i] & 0x00FFFFFF
                                               : image.color[i]);
        }
    }
    for (int y = image.height - 1; y >= 0; --y) {
        const size_t start = riff.bytes.size();
        riff.bytes.resize(start + maskStride);
        for (int x = 0; x < image.width; ++x) {
            if (image.mask[size_t(y) * image.width + x] & 0x00FFFFFF) {
                riff.bytes[start + x / 8] |= BYTE(0x80 >> (x % 8));
            }
        }
    }
    riff.EndChunk(chunk);
}

constexpr DWORD kMaxAnimationSteps = 256;

size_t AnimationBytes(const CursorSource& source, unsigned eighthTurns, bool smooth) {
    // RIFF/ACON, anih, rate header and LIST/fram. All chunk payloads are even.
    size_t bytes = 12 + 44 + 8 + 12;
    // With at most 256 frames of 256 x 256, the sum also fits on x86.
    if (source.frames.size() > kMaxAnimationSteps) return 0;
    for (const auto& frame : source.frames) {
        const auto& image = frame.image;
        int width = image.width, height = image.height;
        const bool filtered = smooth && !image.smoothPixels.empty();
        if (eighthTurns || filtered) {
            const auto geometry = GetRotationGeometry(image, eighthTurns, filtered);
            width = geometry.width;
            height = geometry.height;
        }
        if (width <= 0 || height <= 0 || width > 256 || height > 256) return 0;
        // One rate, icon chunk header, CUR directory and image header.
        bytes += sizeof(DWORD) + 8 + 22 + sizeof(BITMAPINFOHEADER) +
                 FrameBitmapBytes(width, height);
    }
    return bytes;
}

template <typename Transform>
HCURSOR MakeCursorSequence(const CursorSource& source, Transform transform,
                           unsigned eighthTurns = 0, bool smooth = false) {
    if (source.frames.empty()) {
        return nullptr;
    }
    if (source.frames.size() == 1) {
        return MakeCursor(transform(source.frames.front().image));
    }
    // RIFF ACON holds one transformed CUR per source step and the original rates.
    const size_t bytes = AnimationBytes(source, eighthTurns, smooth);
    if (!bytes) return nullptr;
    RiffBuffer riff;
    riff.bytes.reserve(bytes);
    const auto container = riff.BeginChunk("RIFF");
    riff.bytes.insert(riff.bytes.end(), {'A', 'C', 'O', 'N'});
    const auto header = riff.BeginChunk("anih");
    const auto count = static_cast<DWORD>(source.frames.size());
    for (DWORD value : {36ul, count, count, 0ul, 0ul, 0ul, 0ul,
                        source.frames.front().duration, 1ul}) {
        riff.WriteDword(value);
    }
    riff.EndChunk(header);
    const auto rates = riff.BeginChunk("rate");
    for (const auto& frame : source.frames) {
        riff.WriteDword(frame.duration);
    }
    riff.EndChunk(rates);
    const auto frames = riff.BeginChunk("LIST");
    riff.bytes.insert(riff.bytes.end(), {'f', 'r', 'a', 'm'});
    for (const auto& frame : source.frames) {
        const auto image = transform(frame.image);
        if (image.width > 256 || image.height > 256) {
            return nullptr;
        }
        AppendCursorFrame(riff, image);
    }
    riff.EndChunk(frames);
    riff.EndChunk(container);
    return CreateIconFromResourceEx(riff.bytes.data(), static_cast<DWORD>(riff.bytes.size()),
                                    FALSE, 0x00030000, 0, 0, 0);
}

enum class ColorMode { Auto, Cursor, CursorAccent, Outline, Accent, Highlight, Custom };
struct IndicatorColor {
    ColorMode mode = ColorMode::Auto;
    uint32_t rgb = 0;
};
struct IndicatorSettings {
    IndicatorShape shape = IndicatorShape::None;
    IndicatorColor icon, background, outline;
};
IndicatorSettings g_indicators;

IndicatorColor ParseIndicatorColor(std::wstring_view text) {
    const auto start = text.find_first_not_of(L" \t\r\n");
    if (start == text.npos) return {};
    text = text.substr(start, text.find_last_not_of(L" \t\r\n") - start + 1);
    if (text.size() == 6 && !_wcsnicmp(text.data(), L"cursor", 6)) return {ColorMode::Cursor};
    if (text.size() == 12 && !_wcsnicmp(text.data(), L"cursorAccent", 12)) return {ColorMode::CursorAccent};
    if (text.size() == 6 && !_wcsnicmp(text.data(), L"accent", 6)) return {ColorMode::Accent};
    if (text.size() == 7 && !_wcsnicmp(text.data(), L"outline", 7)) return {ColorMode::Outline};
    if (text.size() == 9 && !_wcsnicmp(text.data(), L"highlight", 9)) return {ColorMode::Highlight};
    if (text.front() == L'#') text.remove_prefix(1);
    if (text.size() != 6) return {};
    uint32_t rgb = 0;
    for (auto c : text) {
        rgb <<= 4;
        if (c >= L'0' && c <= L'9') rgb |= c - L'0';
        else if (c >= L'a' && c <= L'f') rgb |= c - L'a' + 10;
        else if (c >= L'A' && c <= L'F') rgb |= c - L'A' + 10;
        else return {};
    }
    return {ColorMode::Custom, rgb};
}

IndicatorSettings ReadIndicatorSettings() {
    auto shape = WindhawkUtils::StringSetting::make(L"indicators.parameters.shape");
    auto icon = WindhawkUtils::StringSetting::make(L"indicators.parameters.color.icon");
    auto background = WindhawkUtils::StringSetting::make(L"indicators.parameters.color.background");
    auto outline = WindhawkUtils::StringSetting::make(L"indicators.parameters.color.outline");
    const std::wstring_view value(shape.get());
    return {value == L"square" ? IndicatorShape::Square :
            value == L"circle" ? IndicatorShape::Circle : IndicatorShape::None,
            ParseIndicatorColor(icon.get()), ParseIndicatorColor(background.get()),
            ParseIndicatorColor(outline.get())};
}

double IndicatorLight(uint32_t rgb) {
    auto channel = [](uint32_t value) {
        const double x = (value & 255) / 255.0;
        return x <= .04045 ? x / 12.92 : std::pow((x + .055) / 1.055, 2.4);
    };
    return .2126 * channel(rgb >> 16) + .7152 * channel(rgb >> 8) + .0722 * channel(rgb);
}

double IndicatorContrast(uint32_t a, uint32_t b) {
    const double x = IndicatorLight(a) + .05, y = IndicatorLight(b) + .05;
    return std::max(x, y) / std::min(x, y);
}

uint32_t ContrastPaper(uint32_t icon) {
    return IndicatorContrast(icon, 0xFFFFFF) >= IndicatorContrast(icon, 0x181818)
        ? 0xFFFFFF : 0x181818;
}

// Ignore translucent shadows and edges. Give flat areas more weight than the outline.
std::optional<uint32_t> PointerColor(const CursorImage& image, bool accent) {
    struct Bin { unsigned weight, r, g, b; };
    std::array<Bin, 512> bins{};
    const int w = image.width;
    for (int y = 1; y < image.height - 1; ++y) {
        for (int x = 1; x < w - 1; ++x) {
            const int i = y * w + x;
            const auto c = image.color[i];
            if ((c >> 24) < 205) continue;
            const int r = c >> 16 & 255, g = c >> 8 & 255, b = c & 255;
            if (accent && std::max({r,g,b}) - std::min({r,g,b}) < 44) continue;
            unsigned same = 0, opaque = 0;
            for (int dy = -1; dy <= 1; ++dy) {
                for (int dx = -1; dx <= 1; ++dx) {
                    const auto v = image.color[i + dy*w + dx];
                    if ((v >> 24) < 190) continue;
                    ++opaque;
                    if (std::abs(int(v >> 16 & 255) - r) <= 24 &&
                        std::abs(int(v >> 8 & 255) - g) <= 24 &&
                        std::abs(int(v & 255) - b) <= 24) ++same;
                }
            }
            if (same < (accent ? 3u : 5u) || (!accent && opaque < 8)) continue;
            const unsigned weight = accent ? same : (same - 4) * (same - 4);
            auto& bin = bins[(r >> 5) * 64 + (g >> 5) * 8 + (b >> 5)];
            bin.weight += weight;
            bin.r += weight*r;
            bin.g += weight*g;
            bin.b += weight*b;
        }
    }
    Bin best{}, second{};
    for (auto bin : bins) {
        if (bin.weight > best.weight) { second = best; best = bin; }
        else if (bin.weight > second.weight) second = bin;
    }
    if (best.weight < 18 || (accent && second.weight > .84 * best.weight)) return std::nullopt;
    auto average = [&](unsigned total) { return (total + best.weight/2) / best.weight; };
    return (average(best.r) << 16) | (average(best.g) << 8) | average(best.b);
}

// Sample only the visible silhouette. Strongly translucent pixels are usually
// shadows, and edges close to the body color are often just antialiasing.
std::optional<uint32_t> PointerOutline(const CursorImage& image, uint32_t body) {
    if (!image.colorHasAlpha) return std::nullopt;
    struct Bin { unsigned count, r, g, b; };
    std::array<Bin, 512> bins{};
    const int w = image.width, h = image.height;
    const auto& pixels = image.color;
    const auto opaque = [&](int i) { return (pixels[i] >> 24) >= 192; };
    const double light = IndicatorLight(body) + .05;
    unsigned edges = 0;
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            const int i = y*w + x;
            if (!opaque(i)) continue;
            if (x && y && x+1 < w && y+1 < h && opaque(i-1) && opaque(i+1) &&
                opaque(i-w) && opaque(i+w)) continue;
            ++edges;
            const auto pixel = pixels[i];
            const double sample = IndicatorLight(pixel) + .05;
            if (std::max(light, sample) < 1.6 * std::min(light, sample)) continue;
            const auto r = pixel >> 16 & 255, g = pixel >> 8 & 255, b = pixel & 255;
            auto& bin = bins[(r >> 5)*64 + (g >> 5)*8 + (b >> 5)];
            ++bin.count;
            bin.r += r;
            bin.g += g;
            bin.b += b;
        }
    }
    Bin best{};
    unsigned second = 0;
    for (const auto& bin : bins) {
        if (bin.count > best.count) {
            second = best.count;
            best = bin;
        } else {
            second = std::max(second, bin.count);
        }
    }
    // Reject weak and ambiguous samples, including multicolored outlines.
    if (best.count < 6 || best.count*100 < edges*28 || second*100 >= best.count*85)
        return std::nullopt;
    const auto mean = [&](unsigned sum) { return (sum + best.count/2) / best.count; };
    return (mean(best.r) << 16) | (mean(best.g) << 8) | mean(best.b);
}

uint32_t WindowsAccent(uint32_t fallback) {
    BYTE palette[64]{};
    DWORD bytes = sizeof(palette);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Accent",
                     L"AccentPalette", RRF_RT_REG_BINARY, nullptr, palette, &bytes) != ERROR_SUCCESS ||
        bytes < 16) return fallback;
    return (palette[12] << 16) | (palette[13] << 8) | palette[14];
}

std::optional<uint32_t> WorkingAccent() {
    const auto cursor = LoadCursorW(nullptr, IDC_APPSTARTING);
    if (!cursor) return std::nullopt;
    const auto image = ReadCursor(cursor, false);
    if (!image || !image->colorHasAlpha) return std::nullopt;
    // Small spinners are mostly antialiased. Average the most colorful samples,
    // rejecting multicolor spinners instead of choosing a different hue at each DPI.
    auto chroma = [](int r, int g, int b) {
        return std::max({r,g,b}) - std::min({r,g,b});
    };
    auto strength = [&](uint32_t p) {
        return (p >> 24) < 150 ? 0 : chroma(p >> 16 & 255, p >> 8 & 255, p & 255);
    };
    int peak = 0;
    for (auto p : image->color) peak = std::max(peak, strength(p));
    if (peak < 44) return std::nullopt;
    unsigned r = 0, g = 0, b = 0, count = 0;
    unsigned allR = 0, allG = 0, allB = 0, totalStrength = 0;
    for (auto p : image->color) {
        const unsigned value = strength(p);
        if (value*2 < unsigned(peak)) continue;
        allR += p >> 16 & 255;
        allG += p >> 8 & 255;
        allB += p & 255;
        totalStrength += value;
        if (value*5 < unsigned(peak)*4) continue;
        r += p >> 16 & 255;
        g += p >> 8 & 255;
        b += p & 255;
        ++count;
    }
    if (count < 4 || chroma(allR, allG, allB) < .7 * totalStrength ||
        chroma(r/count, g/count, b/count)*10 < peak*7) return std::nullopt;
    return (r/count << 16) | (g/count << 8) | (b/count);
}

IndicatorStyle ResolveIndicator(const CursorImage& image, const IndicatorSettings& settings) {
    const bool backed = settings.shape != IndicatorShape::None;
    const bool needOutline = settings.outline.mode == ColorMode::Auto ||
        settings.outline.mode == ColorMode::Outline || settings.icon.mode == ColorMode::Outline ||
        (backed && settings.background.mode == ColorMode::Outline);
    const bool needBody = settings.icon.mode == ColorMode::Cursor ||
        settings.outline.mode == ColorMode::Cursor ||
        (backed && (settings.background.mode == ColorMode::Auto ||
                    settings.background.mode == ColorMode::Cursor));
    std::optional<uint32_t> body, outline, accent, pointerAccent;
    if (needOutline || needBody) {
        body = PointerColor(image, false);
        if (needOutline && body) outline = PointerOutline(image, *body);
    }
    const auto selected = GetSysColor(COLOR_HIGHLIGHT);
    const uint32_t highlight = RGB(GetBValue(selected), GetGValue(selected), GetRValue(selected));
    const auto windowsAccent = [&] {
        if (!accent) accent = WindowsAccent(highlight);
        return *accent;
    };
    // Share the same sampled colors and fallback chain across all three fields.
    const auto cursorAccent = [&] {
        if (!pointerAccent) pointerAccent = PointerColor(image, true);
        if (!pointerAccent) pointerAccent = WorkingAccent();
        if (!pointerAccent) pointerAccent = windowsAccent();
        return *pointerAccent;
    };
    const auto explicitColor = [&](IndicatorColor color) -> std::optional<uint32_t> {
        switch (color.mode) {
        case ColorMode::Custom: return color.rgb;
        case ColorMode::Highlight: return highlight;
        case ColorMode::Accent: return windowsAccent();
        case ColorMode::Cursor: return body.value_or(0xFFFFFF);
        case ColorMode::CursorAccent: return cursorAccent();
        case ColorMode::Outline: return outline;
        default: return std::nullopt;
        }
    };

    // An unavailable outline preset falls back to the default for that field.
    const auto icon = explicitColor(settings.icon);
    IndicatorStyle style{settings.shape, icon ? *icon : cursorAccent()};
    if (backed) {
        const auto requested = explicitColor(settings.background).value_or(body.value_or(0xFFFFFF));
        style.background = IndicatorContrast(style.icon, requested) < 3
            ? ContrastPaper(style.icon) : requested;
    }

    // A standalone outline touches the glyph. A frame touches the final fill,
    // where an explicit choice is preserved even when both colors coincide.
    const auto adjacent = backed ? style.background : style.icon;
    const auto border = settings.outline.mode == ColorMode::Auto
        ? outline : explicitColor(settings.outline);
    const bool protect = !backed || settings.outline.mode == ColorMode::Auto;
    style.border = !border || (protect && IndicatorContrast(*border, adjacent) < 3)
        ? ContrastPaper(adjacent) : *border;
    return style;
}

// All three actions share one footprint so toggling Ctrl or Shift never moves the badge.
constexpr double kIndicatorCorner = 4.;
struct IndicatorBox { int x, y, size, shiftUp; };

IndicatorBox LocateIndicator(const CursorImage& image) {
    const int w = image.width, h = image.height, n = std::min(w, h);
    if (n < 16) return {};
    int size = int(std::lround(n * .5));
    // Keep straight stems aligned with the pixel grid, including 150% scaling.
    if ((size ^ int(std::lround(n / 16.))) & 1) ++size;

    // Work toward the side opposite the hotspot, including left-handed arrows.
    const bool mirror = image.hotX * 2 >= w;
    const int hotX = mirror ? w-1-image.hotX : image.hotX;
    int left = w, right = 0, top = h, bottom = 0, empty = h;
    std::vector<int> edge(h);
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            const int i = y*w + (mirror ? w-1-x : x);
            const unsigned alpha = image.colorHasAlpha ? image.color[i] >> 24 :
                (!(image.mask[i] & 0xFFFFFF) || (image.color[i] & 0xFFFFFF) ? 255 : 0);
            if (!alpha) continue;
            empty = std::min(empty, y);
            if (alpha < 96) continue;
            edge[y] = x+1;
            left = std::min(left, x);
            right = std::max(right, x+1);
            top = std::min(top, y);
            bottom = y+1;
        }
    }
    if (!right) return {};

    // Reuse transparent top rows only when the badge fits beside the arrow.
    // This keeps oversized pointers from switching corners as the size changes.
    const int extra = right+size <= w ? std::min(empty, image.hotY) : 0;
    const double gap = 1.5 * n / 32.;
    const double radius = size * kIndicatorCorner / 16.;
    const double outer = radius + gap;
    const double diagonal = (left + right - top - bottom) * .5;
    IndicatorBox best{};
    double cost = 1e30;
    for (int y = 0; y <= h-size+extra; ++y) {
        // The rounded square bounds all shapes. Expand its radius by the
        // target gap and solve for the nearest clear X at this height.
        double limit = 0;
        for (int j = top; j < bottom; ++j) {
            if (!edge[j]) continue;
            const double v = std::max(0., std::max(y-j-1, j-y-size) + radius);
            if (v < outer)
                limit = std::max(limit, edge[j]-radius + std::sqrt(outer*outer-v*v));
        }
        const double desired = y + diagonal;
        int x = std::min(w-size, int(std::lround(std::max(limit, desired))));
        if (hotX >= x && hotX < x+size && image.hotY >= y && image.hotY < y+size) {
            if (hotX+size >= w) continue;
            x = hotX+1;
        }
        const double overlap = std::max(0., limit-x-gap);
        const double score = std::abs(limit-desired) + (w+h)*overlap;
        if (score < cost) {
            const int shift = std::max(0, y+size-h);
            best = {mirror ? w-size-x : x, y-shift, size, shift};
            cost = score;
        }
    }
    return best;
}

double RoundBox(double x, double y, double w, double h, double radius) {
    const double u = std::abs(x)-w+radius, v = std::abs(y)-h+radius;
    if (u <= 0 || v <= 0) return std::max(u,v)-radius;
    return std::sqrt(u*u+v*v)-radius;
}

double IndicatorGlyph(CursorType action, double x, double y, double stroke, bool circle) {
    const auto line = [](double x, double y, double start, double end) {
        const double p = std::clamp((x-y)*.5, start, end);
        x -= p;
        y += p;
        return std::sqrt(x*x+y*y);
    };
    const double radius = std::min(.8, stroke);
    if (action == CursorType::DragCopy) {
        return RoundBox(std::max(std::abs(x),std::abs(y)),
                        std::min(std::abs(x),std::abs(y)), 5, stroke, radius);
    }
    if (action == CursorType::DragLink) {
        return std::min({line(x,y,circle ? -3.18 : -3.58,3)-stroke,
                         RoundBox(x-.5,y+3,3.5,stroke,radius),
                         RoundBox(x-3,y+.5,stroke,3.5,radius)});
    }
    return std::min(RoundBox(x+.48,y,4.52,stroke,radius),
                    line(x,std::abs(y)-3.74,.06,3.74)-stroke);
}

std::optional<CursorImage> DrawIndicator(const CursorImage& base, CursorType action,
                                         const IndicatorStyle& style) {
    const auto box = LocateIndicator(base);
    if (!box.size) return std::nullopt;
    auto result = base;
    if (box.shiftUp) {
        // Move only empty rows below the arrow. Keep every pixel relative to the click.
        const int offset = box.shiftUp * base.width;
        std::rotate(result.color.begin(), result.color.begin()+offset, result.color.end());
        std::rotate(result.mask.begin(), result.mask.begin()+offset, result.mask.end());
        result.hotY -= box.shiftUp;
    }
    const bool circle = style.shape == IndicatorShape::Circle;
    const double scale = 16. / box.size;
    const double stroke = std::round(box.size / 8.) * .5 * scale;
    // Integrate coverage in straight BGRA. Only the badge is rasterized.
    constexpr int samples = 4, total = samples*samples;
    for (int v = 0; v < box.size; ++v) {
        for (int u = 0; u < box.size; ++u) {
            unsigned r = 0, g = 0, b = 0, coverage = 0;
            for (int j = 0; j < samples; ++j) {
                for (int i = 0; i < samples; ++i) {
                    const double x = (u+(i+.5)/samples)*scale-8;
                    const double y = (v+(j+.5)/samples)*scale-8;
                    const double d = IndicatorGlyph(action,x,y,stroke,circle);
                    uint32_t color = style.icon;
                    if (d > 0) {
                        if (style.shape == IndicatorShape::None) {
                            if (d > .8) continue;
                            color = style.border;
                        } else {
                            const double edge = circle ? std::sqrt(x*x+y*y)-8
                                                       : RoundBox(x,y,8,8,kIndicatorCorner);
                            if (edge > 0) continue;
                            color = edge <= -.75 ? style.background : style.border;
                        }
                    }
                    r += (color >> 16) & 255;
                    g += (color >> 8) & 255;
                    b += color & 255;
                    ++coverage;
                }
            }
            if (!coverage) continue;
            const auto index = (box.y+v)*base.width + box.x+u;
            const auto old = result.color[index];
            if (!base.colorHasAlpha) {
                // Preserve AND/XOR inversion outside the badge. Partial opacity
                // cannot be mixed with XOR in a native Win32 cursor.
                if (coverage*2 < total) continue;
                result.color[index] = (r/coverage << 16) | (g/coverage << 8) | (b/coverage);
                result.mask[index] = 0;
                continue;
            }
            const auto remaining = (total-coverage)*(old >> 24);
            const auto alpha = coverage*255 + remaining;
            const auto channel = [&](unsigned value, int shift) {
                return ((value*255 + remaining*((old >> shift)&255) + alpha/2) / alpha) << shift;
            };
            result.color[index] = ((alpha+total/2)/total << 24) |
                                  channel(r,16) | channel(g,8) | channel(b,0);
            result.mask[index] = 0;
        }
    }
    return result;
}

HCURSOR MakeReplacement(const CursorSource& source, const CursorMapping& mapping, bool smooth) {
    if (mapping.role == Role::Indicator) {
        if (source.frames.empty()) return nullptr;
        auto image = DrawIndicator(source.frames.front().image, mapping.type, source.indicator);
        return image ? MakeCursor(*image) : nullptr;
    }
    return MakeCursorSequence(source, [&](const CursorImage& image) {
        return TransformCursor(image, mapping, smooth);
    }, mapping.mirror ? 0 : mapping.eighthTurns, smooth && !mapping.mirror);
}

bool WatchCursorSettings() {
    return RegNotifyChangeKeyValue(g_cursorsKey, FALSE,
                                   REG_NOTIFY_CHANGE_LAST_SET |
                                       REG_NOTIFY_THREAD_AGNOSTIC,
                                   g_changeEvent, TRUE) == ERROR_SUCCESS;
}

void CloseSettingsWatch() {
    if (g_cursorsKey) {
        RegCloseKey(g_cursorsKey);
        g_cursorsKey = nullptr;
    }
    if (g_changeEvent) {
        CloseHandle(g_changeEvent);
        g_changeEvent = nullptr;
    }
}

void CheckCursorSettings() {
    if (!g_watchStarted) {
        g_watchStarted = true;
        if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Control Panel\\Cursors", 0,
                           KEY_NOTIFY, &g_cursorsKey) == ERROR_SUCCESS) {
            g_changeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
            if (!g_changeEvent || !WatchCursorSettings()) {
                CloseSettingsWatch();
            }
        }
    }

    if (g_changeEvent && WaitForSingleObject(g_changeEvent, 0) == WAIT_OBJECT_0) {
        g_needsRefresh.fill(true);
        ++g_schemeRevision;
        if (!WatchCursorSettings()) {
            CloseSettingsWatch();
        }
    }
}

CursorSource ReadCursorSource(HCURSOR cursor, bool prepareSmoothing, HCURSOR firstFrame,
                              DWORD steps, GetCursorFrameInfoFn frameInfo) {
    CursorSource source;
    if (firstFrame && steps > 1) {
        constexpr size_t maxPixels = 512 * 1024;
        size_t pixels = 0;
        source.firstAnimationFrame = firstFrame;
        for (DWORD step = 0; step < steps && steps <= kMaxAnimationSteps; ++step) {
            DWORD stepCount = 0;
            DWORD rate = 0;
            const HCURSOR frame = frameInfo(cursor, 0, step, &rate, &stepCount);
            auto image = ReadCursor(frame, prepareSmoothing, 256);
            if (!image || stepCount != steps) {
                break;
            }
            pixels += size_t(image->width) * image->height;
            if (pixels > maxPixels) {
                break;
            }
            source.frames.push_back({std::move(*image), rate});
        }
        if (source.frames.size() != steps) {
            source.frames.clear();
        }
    } else if (auto image = ReadCursor(cursor, prepareSmoothing)) {
        source.frames.push_back({std::move(*image), 0});
    }
    return source;
}

bool RefreshSource(Role role) {
    const size_t index = static_cast<size_t>(role);
    const bool prepareSmoothing = std::any_of(
        kMappings.begin(), kMappings.end(), [role](const CursorMapping& mapping) {
            return mapping.role == role && (g_smoothingTypes & TypeBit(mapping.type));
        });
    const HCURSOR cursor = LoadCursorW(nullptr, kRoleIds[index]);
    if (!cursor) {
        g_needsRefresh[index] = true;
        return false;
    }
    const auto frameInfo = CursorFrameInfo();
    DWORD steps = 1;
    DWORD duration = 0;
    HCURSOR firstFrame = frameInfo ? frameInfo(cursor, 0, 0, &duration, &steps) : cursor;
    const bool animated = role != Role::Indicator && firstFrame && steps > 1;
    auto& previous = g_sources[index];
    if (!g_needsRefresh[index] && animated && previous &&
        previous->firstAnimationFrame == firstFrame) {
        g_nextSourceProbe[index] = GetTickCount64() + kCursorSourceProbeIntervalMs;
        return true;
    }
    CursorSource source;
    if (role == Role::Indicator) {
        // Use only the first arrow frame. Never flatten an XOR cursor into opaque pixels.
        auto image = ReadCursor(firstFrame ? firstFrame : cursor, false);
        if (!image) return false;
        if (!image->colorHasAlpha) {
            auto pixels = MaskToAlphaPixels(*image);
            if (!pixels.empty()) {
                image->color = std::move(pixels);
                image->colorHasAlpha = true;
            } else if (image->color.empty()) {
                image->color.assign(image->mask.begin() + image->mask.size()/2, image->mask.end());
                for (auto& pixel : image->color) pixel &= 0xFFFFFF;
            }
            image->mask.resize(image->color.size());
        }
        source.indicator = ResolveIndicator(*image, g_indicators);
        source.frames.push_back({std::move(*image), 0});
    } else {
        source = ReadCursorSource(cursor, prepareSmoothing, firstFrame, steps, frameInfo);
    }

    if (!previous || source != *previous) {
        for (size_t i = 0; i < kMappings.size(); ++i) {
            auto& entry = g_replacements[i];
            if (kMappings[i].role == role && entry) {
                if (entry->cursor) {
                    g_retired.push_back(entry->cursor);
                }
                entry.reset();
            }
        }
        previous = std::make_shared<const CursorSource>(std::move(source));
    }

    g_needsRefresh[index] = false;
    // Registry notifications refresh immediately. A bounded fallback also sees
    // SetSystemCursor changes and works when the registry watch is unavailable.
    g_nextSourceProbe[index] = GetTickCount64() + kCursorSourceProbeIntervalMs;
    return true;
}

BOOL CALLBACK FindThreadWindow(HWND window, LPARAM data) {
    *reinterpret_cast<HWND*>(data) = window;
    return FALSE;
}

struct ChildWindowSearch {
    DWORD threadId;
    HWND window = nullptr;
};

BOOL CALLBACK FindOwnedChild(HWND window, LPARAM data) {
    auto& search = *reinterpret_cast<ChildWindowSearch*>(data);
    if (GetWindowThreadProcessId(window, nullptr) == search.threadId) {
        search.window = window;
        return FALSE;
    }
    return TRUE;
}

BOOL CALLBACK FindChildInHost(HWND host, LPARAM data) {
    EnumChildWindows(host, FindOwnedChild, data);
    return !reinterpret_cast<ChildWindowSearch*>(data)->window;
}

HWND CursorWindowAtPointer() {
    POINT point{};
    return GetCursorPos(&point) ? WindowFromPoint(point) : nullptr;
}

HWND FindCursorWindow(DWORD threadId, HWND atPointer, HWND previous, bool enumerate) {
    // A window can set its cursor under the mouse without gaining focus.
    GUITHREADINFO info{sizeof(info)};
    GetGUIThreadInfo(threadId, &info);
    for (HWND window : {info.hwndCapture, atPointer, previous, info.hwndFocus, info.hwndActive}) {
        if (window && GetWindowThreadProcessId(window, nullptr) == threadId) {
            return window;
        }
    }
    if (!enumerate) {
        return nullptr;
    }
    HWND window = nullptr;
    EnumThreadWindows(threadId, FindThreadWindow, reinterpret_cast<LPARAM>(&window));
    if (window) {
        return window;
    }
    // An embedded engine might only own a child of another process's window.
    ChildWindowSearch search{threadId};
    EnumWindows(FindChildInHost, reinterpret_cast<LPARAM>(&search));
    return search.window;
}

void FreeRetired() {
    if (g_activeCalls || g_retired.empty()) {
        return;
    }

    // These are unpublished templates. Published instances survive the session.
    std::erase_if(g_retired, [](HCURSOR cursor) {
        return DestroyCursor(cursor) != FALSE;
    });
}

constexpr uint32_t TargetBit(Target target) {
    return uint32_t{1} << static_cast<unsigned>(target);
}

std::wstring ProcessImagePath(HANDLE process) {
    std::wstring path(MAX_PATH, L'\0');
    for (;;) {
        DWORD length = static_cast<DWORD>(path.size());
        if (QueryFullProcessImageNameW(process, 0, path.data(), &length)) {
            path.resize(length);
            return path;
        }
        if (GetLastError() != ERROR_INSUFFICIENT_BUFFER || path.size() >= 32768) {
            return {};
        }
        path.resize((std::min)(path.size() * 2, size_t{32768}));
    }
}

bool IsExcluded(std::wstring_view path, const std::vector<std::wstring>& exclusions) {
    if (path.empty()) {
        return false;
    }
    for (const auto& entry : exclusions) {
        if (entry.find_first_of(L"\\:") == std::wstring::npos) {
            if (HasModuleName(path, entry)) {
                return true;
            }
        } else if (path.size() == entry.size() &&
                   CompareStringOrdinal(path.data(), static_cast<int>(path.size()),
                                        entry.data(), static_cast<int>(entry.size()),
                                        TRUE) == CSTR_EQUAL) {
            return true;
        }
    }
    return false;
}

std::vector<std::wstring> ReadExcludedApplications() {
    std::vector<std::wstring> entries;
    // The settings API exposes indexed values without an array length.
    for (int i = 0, empty = 0; empty < 32; ++i) {
        auto value = WindhawkUtils::StringSetting::make(L"targets.excludedApplications[%d]", i);
        const std::wstring_view text(value.get());
        const auto first = text.find_first_not_of(L" \t\r\n");
        if (first == std::wstring_view::npos) {
            ++empty;
            continue;
        }
        empty = 0;
        auto& entry = entries.emplace_back(text.substr(
            first, text.find_last_not_of(L" \t\r\n") - first + 1));
        std::replace(entry.begin(), entry.end(), L'/', L'\\');
    }
    return entries;
}

bool IsExcludedHostWindow(HWND window) {
    const HWND root = window ? GetAncestor(window, GA_ROOT) : nullptr;
    DWORD processId = 0;
    if (!root || !GetWindowThreadProcessId(root, &processId) ||
        processId == GetCurrentProcessId()) {
        return false;
    }

    // The caller holds g_mutex; this cache is cleared during unload.
    auto& host = g_hostWindow;
    if (host.root != root || host.processId != processId) {
        host = {root, processId, {}};
        if (HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId)) {
            try {
                host.path = ProcessImagePath(process);
            } catch (...) {
                CloseHandle(process);
                throw;
            }
            CloseHandle(process);
        }
    }
    return IsExcluded(host.path, g_excludedApplications);
}

bool ReplacementEnabled(CursorMatch match) {
    return match.slot != kUnknownSlot && !g_processExcluded.load(std::memory_order_acquire) &&
           (g_enabledTargets.load(std::memory_order_acquire) & TargetBit(match.target)) &&
           (g_enabledTypes.load(std::memory_order_acquire) & TypeBit(kMappings[match.slot].type));
}

const TransparencyVariant* FindTransparencyVariant(HCURSOR cursor) {
    const auto found = std::find_if(g_transparencyVariants.begin(), g_transparencyVariants.end(),
        [cursor](const auto& variant) { return variant.cursor == cursor; });
    return found == g_transparencyVariants.end() ? nullptr : &*found;
}

HCURSOR LogicalCursor(HCURSOR cursor) {
    if (const auto* variant = FindTransparencyVariant(cursor)) {
        cursor = variant->original;
    }
    for (const auto& instance : g_instances) {
        if (instance.cursor == cursor) {
            return instance.original;
        }
    }
    return cursor;
}

PointerGroup ReadSystemPointerGroup(HCURSOR cursor) {
    ICONINFOEXW info{sizeof(info)};
    if (!GetIconInfoExW(cursor, &info)) {
        return PointerGroup::Unknown;
    }
    IconBitmaps bitmaps;
    bitmaps.hbmMask = info.hbmMask;
    bitmaps.hbmColor = info.hbmColor;
    if (!info.fIcon && (HasModuleName(info.szModName, L"USER32") ||
                        HasModuleName(info.szModName, L"user32.dll"))) {
        return PointerGroupForSystemId(info.wResID);
    }
    // Custom schemes can load a system role from a cursor file.
    constexpr WORD systemIds[] = {kArrowId, kTextId, kCrossId, 32514, 32516, 32631,
        kNwseResizeId, kNeswResizeId, kHorizontalResizeId, kVerticalResizeId, kMoveId,
        32648, kLinkId, 32650, 32651, 32663, 32671, 32672};
    for (const auto id : systemIds) {
        if (cursor == LoadCursorW(nullptr, MAKEINTRESOURCEW(id))) {
            return PointerGroupForSystemId(id);
        }
    }
    return PointerGroup::Unknown;
}

struct SystemPointerGroupCacheEntry {
    HCURSOR cursor = nullptr;
    PointerGroup group = PointerGroup::Unknown;
    uint32_t schemeRevision = 0;
    ULONGLONG nextProbe = 0;
};

thread_local std::array<SystemPointerGroupCacheEntry, kRecentTransparencySources> g_systemPointerGroups;

SystemPointerGroupCacheEntry* FindSystemPointerGroup(HCURSOR cursor) {
    const auto found = std::find_if(g_systemPointerGroups.begin(), g_systemPointerGroups.end(),
        [cursor](const auto& entry) { return entry.cursor == cursor; });
    return found == g_systemPointerGroups.end() ? nullptr : &*found;
}

std::optional<PointerGroup> KnownPointerGroup(HCURSOR cursor, CursorMatch match) {
    if (match.slot != kUnknownSlot) {
        return PointerGroupForType(kMappings[match.slot].type);
    }
    if (const auto* entry = cursor ? FindSystemPointerGroup(cursor) : nullptr;
        entry && entry->schemeRevision == g_schemeRevision.load(std::memory_order_relaxed) &&
        GetTickCount64() < entry->nextProbe) {
        return entry->group;
    }
    return std::nullopt;
}

PointerGroup PointerGroupForCursor(HCURSOR cursor, CursorMatch match) {
    if (const auto group = KnownPointerGroup(cursor, match)) {
        return *group;
    }
    if (!cursor) {
        return PointerGroup::Unknown;
    }
    auto* entry = FindSystemPointerGroup(cursor);
    if (!entry) {
        entry = &*std::min_element(g_systemPointerGroups.begin(), g_systemPointerGroups.end(),
            [](const auto& a, const auto& b) { return a.nextProbe < b.nextProbe; });
    }
    const auto schemeRevision = g_schemeRevision.load(std::memory_order_relaxed);
    const auto group = ReadSystemPointerGroup(cursor);
    *entry = {cursor, group, schemeRevision, GetTickCount64() + kCursorSourceProbeIntervalMs};
    return group;
}

PointerGroup IdentifyPointerGroup(HCURSOR cursor) {
    {
        std::lock_guard lock(g_mutex);
        for (const auto& instance : g_instances) {
            if (instance.cursor == cursor) {
                return PointerGroupForType(kMappings[instance.slot].type);
            }
        }
    }
    return PointerGroupForCursor(cursor, IdentifyCursor(cursor));
}

// The transparency source cache is read and written under g_mutex.
TransparencySourceCacheEntry* FindTransparencySource(HCURSOR cursor) {
    const auto found = std::find_if(g_transparencySources.begin(), g_transparencySources.end(),
        [cursor](const auto& entry) { return entry.cursor == cursor; });
    return found == g_transparencySources.end() ? nullptr : &*found;
}

bool TransparencySourceIsCurrent(const TransparencySourceCacheEntry& entry, ULONGLONG now) {
    return entry.schemeRevision == g_schemeRevision.load(std::memory_order_relaxed) && now < entry.nextProbe;
}

const std::shared_ptr<const CursorSource>& RefreshTransparencySource(HCURSOR original) {
    const auto now = GetTickCount64();
    auto* entry = FindTransparencySource(original);
    if (entry && TransparencySourceIsCurrent(*entry, now)) {
        entry->lastUsed = ++g_transparencySourceUseCount;
        return entry->source;
    }
    if (!entry) {
        entry = &*std::min_element(g_transparencySources.begin(), g_transparencySources.end(),
            [](const auto& a, const auto& b) { return a.lastUsed < b.lastUsed; });
    }
    const auto schemeRevision = g_schemeRevision.load(std::memory_order_relaxed);
    const auto frameInfo = CursorFrameInfo();
    DWORD steps = 1;
    DWORD rate = 0;
    const HCURSOR first = frameInfo ? frameInfo(original, 0, 0, &rate, &steps) : original;
    auto image = ReadCursorSource(original, false, first, steps, frameInfo);
    for (auto& frame : image.frames) {
        // Mask-derived pixels have binary alpha, so the same pixels also work for smoothing.
        if (!frame.image.colorHasAlpha) {
            frame.image.smoothPixels = MaskToAlphaPixels(frame.image);
        }
    }
    // System cursor artwork can change without a new handle or registry event.
    std::shared_ptr<const CursorSource> source;
    if (!image.frames.empty()) {
        const auto* previous = entry->cursor == original ? entry->source.get() : nullptr;
        if (previous && previous->frames == image.frames) {
            source = entry->source;
        } else {
            std::array<const CursorSource*, kMaxTransparencyVariants> compared;
            auto end = compared.begin();
            for (const auto& variant : g_transparencyVariants) {
                if (variant.original != original || variant.source.get() == previous ||
                    std::find(compared.begin(), end, variant.source.get()) != end) {
                    continue;
                }
                *end++ = variant.source.get();
                if (variant.source->frames == image.frames) {
                    source = variant.source;
                    break;
                }
            }
            if (!source) {
                source = std::make_shared<const CursorSource>(std::move(image));
            }
        }
    }
    *entry = {original, std::move(source), schemeRevision, now + kCursorSourceProbeIntervalMs,
              ++g_transparencySourceUseCount};
    return entry->source;
}

HCURSOR TransparentCursorFor(HCURSOR original, unsigned step) {
    const auto source = RefreshTransparencySource(original);
    if (!source) {
        return original;
    }
    const auto& frames = source->frames;
    const bool usesInversion = std::all_of(frames.begin(), frames.end(),
        [](const auto& frame) { return TransparencyPixels(frame.image).empty(); });
    if (usesInversion) {
        if (step < TransparencyStepForPercent(50)) {
            return original;
        }
        step = kTransparencySteps;
    }
    for (const auto& variant : g_transparencyVariants) {
        if (variant.original == original && variant.source == source && variant.step == step) {
            return variant.cursor;
        }
    }
    // Published handles can still be selected in an attached input queue.
    // Keep them valid, and cap the number created per process.
    size_t pixels = 0;
    for (const auto& frame : frames) {
        pixels += size_t(frame.image.width) * frame.image.height;
    }
    if (g_transparencyVariants.size() >= kMaxTransparencyVariants ||
        pixels > kMaxTransparencyPixels - g_transparencyPixels) {
        return original;
    }
    const HCURSOR cursor = MakeCursorSequence(*source, [step](const CursorImage& image) {
        return MakeTransparentImage(image, step);
    });
    if (!cursor) {
        return original;
    }
    try {
        g_transparencyVariants.push_back({cursor, original, source, step});
    } catch (...) {
        DestroyCursor(cursor);
        throw;
    }
    g_transparencyPixels += pixels;
    g_hasTransparencyVariants.store(true);
    return cursor;
}

HWND PointerOwnerWindow(const POINT* position = nullptr) {
    GUITHREADINFO foreground{sizeof(foreground)};
    if (GetGUIThreadInfo(0, &foreground) && foreground.hwndCapture) {
        return foreground.hwndCapture;
    }
    return position ? WindowFromPoint(*position) : CursorWindowAtPointer();
}

HWND PointerOwnerOnCurrentThread() {
    // WindowFromPoint can synchronously call a window on this thread.
    thread_local bool lookingUp;
    if (lookingUp) {
        return nullptr;
    }
    lookingUp = true;
    const auto window = PointerOwnerWindow();
    lookingUp = false;
    return GetWindowThreadProcessId(window, nullptr) == GetCurrentThreadId() ? window : nullptr;
}

bool TransparencyMessageIsCurrent(DWORD timestamp) {
    return DWORD(GetTickCount() - timestamp) <= kTransparencyMessageMaxAgeMs;
}

std::optional<unsigned> ObservedPointerTransparencyStep() {
    const auto& request = g_pointerTransparencyRequest;
    return request.step && TransparencyMessageIsCurrent(request.timestamp)
        ? request.step : std::nullopt;
}

// Called with g_mutex held.
HCURSOR SelectTransparencyVariant(HCURSOR original, unsigned step, PointerGroup group, HWND window) {
    if (!step || !window || g_stopping || !g_pointerTransparency.HasEffect() || g_processExcluded.load() ||
        !(g_pointerTransparency.groups & GroupBit(group)) ||
        (g_hasExclusions.load() && IsExcludedHostWindow(window))) {
        return original;
    }
    CheckCursorSettings();
    return TransparentCursorFor(original, step);
}

void DisplayPointerTransparency(HWND window, HCURSOR current, HCURSOR original, HCURSOR display) {
    // SetCursor can synchronously call out to application code.
    if (display != current) {
        g_setCursorOriginal(display);
    }
    const auto selected = g_getCursorOriginal();
    {
        std::lock_guard lock(g_mutex);
        if (display != original && selected == display) {
            if (!g_stopping && g_pointerTransparency.HasEffect() && !g_processExcluded.load()) {
                g_transparencyWindow.store(window);
                return;
            }
        } else {
            if (g_transparencyWindow.compare_exchange_strong(window, nullptr)) {
                g_transparencyRestored.notify_all();
            }
            return;
        }
    }
    // Settings or unload can race a native SetCursor callback.
    g_setCursorOriginal(original);
}

void RefreshDisplayedPointerTransparency(HWND window, unsigned step, bool repeatedLevel = false) {
    struct AppliedTransparency {
        HWND owner;
        HCURSOR display;
        HCURSOR original;
        const CursorSource* source;
        unsigned step;
        uint64_t settingsRevision;
    };
    thread_local AppliedTransparency applied{};
    const HCURSOR current = g_getCursorOriginal();
    HCURSOR original = current;
    {
        std::lock_guard lock(g_mutex);
        if (repeatedLevel && step && applied.owner == window && current == applied.display &&
            applied.step == step && applied.settingsRevision == g_transparencySettingsRevision &&
            !g_stopping && !g_hasExclusions.load() && g_transparencyWindow.load() == window) {
            CheckCursorSettings();
            const auto* entry = FindTransparencySource(applied.original);
            if (entry && applied.source == entry->source.get() &&
                TransparencySourceIsCurrent(*entry, GetTickCount64())) {
                return;
            }
        }
        if (const auto* variant = FindTransparencyVariant(current)) {
            original = variant->original;
        }
    }
    if (step) {
        CURSORINFO visible{sizeof(visible)};
        if (!original || !GetCursorInfo(&visible) || !(visible.flags & CURSOR_SHOWING) ||
            visible.hCursor != current) {
            return;
        }
    }

    thread_local HCURSOR classified;
    thread_local PointerGroup group = PointerGroup::Unknown;
    if (step && original != classified) {
        group = IdentifyPointerGroup(original);
        classified = original;
    }
    HCURSOR display;
    {
        std::lock_guard lock(g_mutex);
        display = SelectTransparencyVariant(original, step, group, window);
        const auto* entry = display != original ? FindTransparencySource(original) : nullptr;
        applied = entry
            ? AppliedTransparency{window, display, original, entry->source.get(),
                                  step, g_transparencySettingsRevision}
            : AppliedTransparency{};
    }
    DisplayPointerTransparency(window, current, original, display);
}

void ApplyPointerTransparency(HWND window, unsigned step) {
    if (GetWindowThreadProcessId(window, nullptr) != GetCurrentThreadId()) {
        return;
    }
    if (step == kResetTransparencyStep) {
        g_pointerTransparencyRequest = {};
        RefreshDisplayedPointerTransparency(window, 0);
    } else if (const HWND owner = PointerOwnerOnCurrentThread()) {
        const bool repeatedLevel = ObservedPointerTransparencyStep() == step;
        g_pointerTransparencyRequest = {step, GetTickCount()};
        RefreshDisplayedPointerTransparency(owner, step, repeatedLevel);
    }
}

HCURSOR DefaultCursorForHit(HWND owner, int hit) {
    if (hit == HTCLIENT) {
        // A class without a cursor leaves the current cursor to the application.
        return reinterpret_cast<HCURSOR>(GetClassLongPtrW(owner, GCLP_HCURSOR));
    }
    WORD cursorId;
    switch (hit) {
    case HTLEFT: case HTRIGHT:
        cursorId = kHorizontalResizeId;
        break;
    case HTTOP: case HTBOTTOM:
        cursorId = kVerticalResizeId;
        break;
    case HTTOPLEFT: case HTBOTTOMRIGHT:
        cursorId = kNwseResizeId;
        break;
    case HTTOPRIGHT: case HTBOTTOMLEFT:
        cursorId = kNeswResizeId;
        break;
    default:
        cursorId = kArrowId;
        break;
    }
    return LoadCursorW(nullptr, MAKEINTRESOURCEW(cursorId));
}

bool SelectTransparentDefaultCursor(HWND window, HWND owner, WPARAM wParam, LPARAM lParam, unsigned step) {
    const int hit = static_cast<short>(LOWORD(lParam));
    const WORD mouseMessage = HIWORD(lParam);
    if ((hit < HTCLIENT || hit > HTHELP) ||
        (mouseMessage != WM_MOUSEMOVE && mouseMessage != WM_NCMOUSEMOVE)) {
        return false;
    }
    const DWORD thread = GetCurrentThreadId();
    if (GetWindowThreadProcessId(window, nullptr) != thread) {
        return false;
    }
    const bool sizingBorder = hit >= HTSIZEFIRST && hit <= HTSIZELAST;
    const HWND parent = !sizingBorder && (GetWindowLongPtrW(window, GWL_STYLE) & WS_CHILD)
        ? GetParent(window) : nullptr;
    if (parent && GetWindowThreadProcessId(parent, nullptr) != thread) {
        return false;
    }
    // The cursor owner in WM_SETCURSOR stays the same when the message reaches a parent.
    const HCURSOR original = DefaultCursorForHit(owner, hit);
    if (!original) {
        return false;
    }
    const auto group = IdentifyPointerGroup(original);
    HCURSOR display;
    {
        std::lock_guard lock(g_mutex);
        display = SelectTransparencyVariant(original, step, group, owner);
    }
    if (display == original) {
        return false;
    }
    // Windows handles sizing borders directly and otherwise offers the message
    // to the parent before setting the default cursor.
    if (!parent || !SendMessageW(parent, WM_SETCURSOR, wParam, lParam)) {
        DisplayPointerTransparency(owner, g_getCursorOriginal(), original, display);
    }
    return true;
}

LRESULT DefaultWindowProcForPointer(decltype(&DefWindowProcW) original, HWND window,
                                    UINT message, WPARAM wParam, LPARAM lParam) {
    thread_local bool refreshing;
    if (message != WM_SETCURSOR || refreshing || !g_transparencyGroups.load() || g_processExcluded.load()) {
        return original(window, message, wParam, lParam);
    }
    const auto step = ObservedPointerTransparencyStep().value_or(g_activeTransparencyStep.load());
    const auto owner = reinterpret_cast<HWND>(wParam);
    if (!step || GetWindowThreadProcessId(owner, nullptr) != GetCurrentThreadId()) {
        return original(window, message, wParam, lParam);
    }
    try {
        if (SelectTransparentDefaultCursor(window, owner, wParam, lParam, step)) {
            return TRUE;
        }
    } catch (...) {
        // Preserve native cursor handling when the variant cannot be prepared.
    }
    const auto result = original(window, message, wParam, lParam);
    refreshing = true;
    try {
        RefreshDisplayedPointerTransparency(owner, step);
    } catch (...) {
    }
    refreshing = false;
    return result;
}

LRESULT WINAPI DefWindowProcWHook(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    return DefaultWindowProcForPointer(g_defWindowProcWOriginal, window, message, wParam, lParam);
}

LRESULT WINAPI DefWindowProcAHook(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    return DefaultWindowProcForPointer(g_defWindowProcAOriginal, window, message, wParam, lParam);
}

bool HandlePointerTransparencyMessage(const MSG* message) {
    if (!message || !g_transparencyMessage || message->message != g_transparencyMessage) {
        return false;
    }
    if (!g_transparencyGroups.load() && !g_transparencyWindow.load()) {
        g_pointerTransparencyRequest = {};
        return true;
    }
    const auto step = message->wParam;
    if (step == kResetTransparencyStep ||
        (step <= kTransparencySteps && TransparencyMessageIsCurrent(DWORD(message->lParam)))) {
        try {
            ApplyPointerTransparency(message->hwnd, static_cast<unsigned>(step));
        } catch (...) {
            ApplyPointerTransparency(message->hwnd, kResetTransparencyStep);
        }
    }
    return true;
}

LRESULT WINAPI DispatchMessageWHook(const MSG* message) {
    return HandlePointerTransparencyMessage(message) ? 0 : g_dispatchMessageWOriginal(message);
}

LRESULT WINAPI DispatchMessageAHook(const MSG* message) {
    return HandlePointerTransparencyMessage(message) ? 0 : g_dispatchMessageAOriginal(message);
}

HCURSOR InstanceFor(Replacement& image, HCURSOR original,
                    const CursorSource& source, const CursorMapping& mapping) {
    for (const auto& instance : g_instances) {
        if (instance.generation == image.generation && instance.original == original) {
            return instance.cursor;
        }
    }
    const size_t slot = static_cast<size_t>(&mapping - kMappings.data());
    for (auto& instance : g_instances) {
        if (instance.original == original && instance.slot == slot &&
            instance.smooth == image.smooth && instance.source->indicator == source.indicator &&
            instance.source->frames == source.frames) {
            // Reuse a previous appearance without invalidating any handle that
            // an attached or inherited input queue may still be displaying.
            instance.generation = image.generation;
            return instance.cursor;
        }
    }
    // Keep a pathological application from accumulating unlimited native handles.
    constexpr size_t maxInstances = 128;
    if (g_instances.size() >= maxInstances) {
        return nullptr;
    }
    // CopyImage flattens ANI, so animations must be instantiated from their frames.
    const bool animated = source.frames.size() > 1;
    const HCURSOR cursor = animated ? MakeReplacement(source, mapping, image.smooth)
        : static_cast<HCURSOR>(CopyImage(image.cursor, IMAGE_CURSOR, 0, 0, 0));
    if (cursor) {
        try {
            g_instances.push_back({cursor, original, image.generation, slot, image.smooth,
                                   g_sources[static_cast<size_t>(mapping.role)]});
        } catch (...) {
            DestroyCursor(cursor);
            throw;
        }
    }
    return cursor;
}

class ActiveCursorCall {
public:
    // Called while g_mutex is held, before publishing a handle to Win32.
    ActiveCursorCall() {
        ++g_activeCalls;
    }

    ~ActiveCursorCall() {
        std::lock_guard lock(g_mutex);
        --g_activeCalls;
        FreeRetired();
        g_hasInstances.store(!g_instances.empty());
    }
};

HCURSOR WINAPI GetCursorHook() {
    if (!g_hasInstances.load() && !g_hasTransparencyVariants.load()) {
        return g_getCursorOriginal();
    }
    std::lock_guard lock(g_mutex);
    return LogicalCursor(g_getCursorOriginal());
}

HCURSOR SetCursorForMatch(HCURSOR cursor, CursorMatch match) {
    try {
        const bool enabled = ReplacementEnabled(match);
        const auto observedStep = ObservedPointerTransparencyStep();
        const auto groups = g_transparencyGroups.load();
        const bool hasTransparency = cursor && g_transparencyMessage && groups && !g_processExcluded.load() &&
            observedStep.value_or(g_activeTransparencyStep.load()) != 0;
        const auto knownGroup = hasTransparency ? KnownPointerGroup(cursor, match) : std::nullopt;
        const bool checkTransparency = hasTransparency && (!knownGroup || (groups & GroupBit(*knownGroup)));
        if (!enabled && !checkTransparency && !g_hasInstances.load() && !g_hasTransparencyVariants.load()) {
            return g_setCursorOriginal(cursor);
        }

        // Only embedded Chromium exclusions need a host window. Keep User32
        // queries outside the shared-state lock: they can synchronously reenter.
        HWND hostWindow = nullptr;
        bool hostReady = true;
        thread_local HWND previousWindow;
        thread_local bool findingHostWindow;
        thread_local ULONGLONG nextWindowProbe;
        const bool checkHost = enabled && match.target == Target::Chromium && g_hasExclusions.load();
        if (checkHost && findingHostWindow) {
            // A nested callback must not bypass an exclusion being resolved by
            // the outer query. Still translate its returned previous handle.
            hostReady = false;
        } else if (checkHost) {
            findingHostWindow = true;
            HWND atPointer = GetCapture();
            if (!atPointer) {
                atPointer = CursorWindowAtPointer();
            }
            const auto now = GetTickCount64();
            const bool enumerate = now >= nextWindowProbe;
            hostWindow = FindCursorWindow(GetCurrentThreadId(), atPointer, previousWindow, enumerate);
            if (!hostWindow && enumerate) {
                nextWindowProbe = now + 250;
            }
            previousWindow = hostWindow;
            findingHostWindow = false;
        }
        const auto pointerOwner = checkTransparency && hostReady ? PointerOwnerOnCurrentThread() : nullptr;
        const auto pointerGroup = pointerOwner
            ? (knownGroup ? *knownGroup : PointerGroupForCursor(cursor, match)) : PointerGroup::Unknown;

        std::unique_lock lock(g_mutex);
        HCURSOR display = cursor;
        if (!g_stopping && ReplacementEnabled(match) && hostReady) {
            const bool excludedHost = hostWindow && match.target == Target::Chromium &&
                !g_excludedApplications.empty() && IsExcludedHostWindow(hostWindow);
            if (!excludedHost) {
                const auto& mapping = kMappings[match.slot];
                const size_t role = static_cast<size_t>(mapping.role);
                CheckCursorSettings();
                if ((!g_needsRefresh[role] && g_sources[role] &&
                     GetTickCount64() < g_nextSourceProbe[role]) ||
                    RefreshSource(mapping.role)) {
                    const auto& source = *g_sources[role];
                    const bool smooth = (g_smoothingTypes & TypeBit(mapping.type)) != 0;
                    auto& image = g_replacements[match.slot];
                    if (image && image->smooth != smooth) {
                        if (image->cursor) {
                            g_retired.push_back(image->cursor);
                        }
                        image.reset();
                    }
                    if (!image) {
                        image = Replacement{MakeReplacement(source, mapping, smooth),
                                            smooth, ++g_nextGeneration};
                    }
                    if (image->cursor) {
                        if (HCURSOR instance = InstanceFor(*image, cursor, source, mapping)) {
                            display = instance;
                            g_hasInstances.store(true);
                        }
                    }
                }
            }
        }

        const auto base = display;
        display = SelectTransparencyVariant(base, observedStep.value_or(g_activeTransparencyStep.load()),
                                            pointerGroup, pointerOwner);
        ActiveCursorCall active;
        lock.unlock();
        // SetCursor emits synchronous WinEvents. No shared-state lock may span it.
        const HCURSOR previous = g_setCursorOriginal(display);
        lock.lock();
        const HCURSOR logicalPrevious = LogicalCursor(previous);
        if (display != base && g_getCursorOriginal() == display) {
            if (!g_stopping && g_pointerTransparency.HasEffect() && !g_processExcluded.load()) {
                g_transparencyWindow.store(pointerOwner);
            } else {
                lock.unlock();
                g_setCursorOriginal(base);
                return logicalPrevious;
            }
        }
        lock.unlock();
        return logicalPrevious;
    } catch (...) {
        return g_setCursorOriginal(cursor);
    }
}

HCURSOR WINAPI SetCursorHook(HCURSOR cursor) {
    try {
        // Also accept handles obtained through a visual snapshot API.
        if (g_hasInstances.load() || g_hasTransparencyVariants.load()) {
            std::lock_guard lock(g_mutex);
            cursor = LogicalCursor(cursor);
        }
        const bool hasReplacements = g_enabledTargets.load(std::memory_order_acquire) &&
                                     g_enabledTypes.load(std::memory_order_acquire);
        const bool shouldIdentify = !g_processExcluded.load(std::memory_order_acquire) &&
            (hasReplacements || (g_transparencyMessage && g_transparencyGroups.load() &&
             ObservedPointerTransparencyStep().value_or(g_activeTransparencyStep.load())));
        const auto match = shouldIdentify ? IdentifyCursor(cursor) : CursorMatch{};
        return SetCursorForMatch(cursor, match);
    } catch (...) {
        return g_setCursorOriginal(cursor);
    }
}

PointerTransparencySettings ReadPointerTransparencySettings() {
    constexpr std::array switches = {
        std::pair{PointerGroup::Normal, L"transparency.pointerTypes.normal"},
        std::pair{PointerGroup::InputAndSelection, L"transparency.pointerTypes.inputAndSelection"},
        std::pair{PointerGroup::LinksAndButtons, L"transparency.pointerTypes.linksAndButtons"},
        std::pair{PointerGroup::MoveAndResize, L"transparency.pointerTypes.moveAndResize"},
        std::pair{PointerGroup::Autoscroll, L"transparency.pointerTypes.autoscroll"},
        std::pair{PointerGroup::BusyAndUnavailable, L"transparency.pointerTypes.busyAndUnavailable"},
    };
    PointerTransparencySettings settings;
    settings.enabled = Wh_GetIntSetting(L"transparencyEnabled") != 0;
    settings.activePercent = static_cast<unsigned>(std::clamp(Wh_GetIntSetting(L"transparency.activePercent"), 0, 100));
    settings.idlePercent = static_cast<unsigned>(std::clamp(Wh_GetIntSetting(L"transparency.idlePercent"), 0, 100));
    settings.idleDelayMs = 1000ULL * (std::max)(1, Wh_GetIntSetting(L"transparency.idleDelaySeconds"));
    settings.idleTransitionMs = (std::max)(0, Wh_GetIntSetting(L"transparency.idleTransitionMs"));
    settings.restoreMs = (std::max)(0, Wh_GetIntSetting(L"transparency.restoreDurationMs"));
    for (const auto& [group, name] : switches) {
        if (Wh_GetIntSetting(name)) {
            settings.groups |= GroupBit(group);
        }
    }
    return settings;
}

PointerTransparencySettings CurrentPointerTransparencySettings() {
    std::lock_guard lock(g_observerSettingsMutex);
    return g_observerSettings;
}

void PublishObserverSettings(const PointerTransparencySettings& settings) {
    // The mouse-hook thread only contends with snapshot publication, never cursor rendering.
    std::lock_guard lock(g_observerSettingsMutex);
    g_observerSettings = settings;
}

// The shell process owns one mouse observer for the session. The callback
// runs on the observer thread and does not alter the input event.
thread_local ULONGLONG g_observedMouseActivity;

ULONGLONG TransparencyTimeMs() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count();
}

LRESULT CALLBACK ObserveMouseActivity(int code, WPARAM event, LPARAM data) {
    if (code == HC_ACTION) {
        g_observedMouseActivity = TransparencyTimeMs();
    }
    return CallNextHookEx(nullptr, code, event, data);
}

bool PostTransparency(HWND window, unsigned step) {
    return window && g_transparencyMessage &&
           PostMessageW(window, g_transparencyMessage, step, static_cast<LPARAM>(GetTickCount()));
}

struct TransparencyDelivery {
    HWND window = nullptr;
    unsigned step = 0;
    ULONGLONG time = 0;

    bool NeedsFrame(HWND target, unsigned level, ULONGLONG now) const {
        return window != target || step != level || now - time >= kTransparencySyncMs;
    }
};

bool WaitForTransparencyUpdate(const HANDLE* signals, DWORD count, DWORD wait) {
    const auto nextInputUpdate = TransparencyTimeMs() + (std::min)(wait, kTransparencyFrameMs);
    for (;;) {
        const auto result = MsgWaitForMultipleObjectsEx(count, signals, wait, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (result == WAIT_OBJECT_0 || result == WAIT_FAILED) {
            return false;
        }
        // Keep pumping low-level mouse callbacks without doing an owner lookup for each one.
        MSG message;
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            DispatchMessageW(&message);
        }
        if (result != WAIT_OBJECT_0 + count) {
            return true;
        }
        const auto now = TransparencyTimeMs();
        if (now >= nextInputUpdate) {
            return true;
        }
        wait = static_cast<DWORD>(nextInputUpdate - now);
    }
}

constexpr wchar_t kSystemSelectorSetting[] = L"extras.fixLocationAndPerson";
constexpr DWORD kSystemSelectorPollMs = 2000;
constexpr ULONGLONG kSystemSelectorRetryMs = 30'000;

struct SystemSelector {
    UINT id;
    PCWSTR value;
    PCWSTR stockFile;
    std::optional<CursorImage> stock;
    std::vector<CursorFrame> applied;
    std::wstring appliedPath;
    std::wstring lastAttemptPath;
    ULONGLONG nextAttempt = 0;
    ULONGLONG nextStockAttempt = 0;
    int stockWidth = 0;
    int stockHeight = 0;
};

struct LoadedSelectorCursor {
    HCURSOR value;

    ~LoadedSelectorCursor() {
        if (value) {
            DestroyCursor(value);
        }
    }

    bool Apply(UINT id) {
        if (!SetSystemCursor(value, id)) {
            Wh_Log(L"Could not set system cursor %u: %lu", id, GetLastError());
            return false;
        }
        value = nullptr;
        return true;
    }
};

HANDLE g_systemSelectorStop;
HANDLE g_systemSelectorThread;

std::wstring SystemSelectorPath(PCWSTR value) {
    // Get the expanded file name from the active scheme, not the saved presets.
    std::wstring path(512, L'\0');
    for (;;) {
        DWORD bytes = static_cast<DWORD>(path.size() * sizeof(wchar_t));
        const LSTATUS result = RegGetValueW(HKEY_CURRENT_USER, L"Control Panel\\Cursors", value,
                                            RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ,
                                            nullptr, path.data(), &bytes);
        if (result == ERROR_SUCCESS && bytes >= sizeof(wchar_t)) {
            path.resize(bytes / sizeof(wchar_t) - 1);
            return path;
        }
        if (result != ERROR_MORE_DATA || bytes <= path.size() * sizeof(wchar_t) ||
            bytes > 32768 * sizeof(wchar_t)) {
            return {};
        }
        path.resize(bytes / sizeof(wchar_t));
    }
}

HCURSOR LoadSystemSelectorFile(const std::wstring& path, int width, int height) {
    // Keep ordinary network-share paths out of the shell worker.
    if (path.size() < 3 || path[1] != L':' || path[2] != L'\\' ||
        GetDriveTypeW(path.substr(0, 3).c_str()) != DRIVE_FIXED) {
        return nullptr;
    }
    return static_cast<HCURSOR>(LoadImageW(nullptr, path.c_str(), IMAGE_CURSOR,
                                          width, height, LR_LOADFROMFILE));
}

std::vector<CursorFrame> SystemSelectorFrames(HCURSOR cursor) {
    const auto frameInfo = CursorFrameInfo();
    if (!cursor || !frameInfo) {
        return {};
    }
    DWORD steps = 0;
    DWORD rate = 0;
    const auto first = frameInfo(cursor, 0, 0, &rate, &steps);
    if (!first || !steps) {
        return {};
    }
    return ReadCursorSource(cursor, false, first, steps, frameInfo).frames;
}

bool IsStockSystemSelector(const std::vector<CursorFrame>& frames, const CursorImage& stock) {
    return frames.size() == 1 && frames.front().image == stock;
}

void RepairSystemSelector(SystemSelector& selector, const std::wstring& stockDirectory,
                          bool restoring) {
    auto path = restoring ? std::wstring{} : SystemSelectorPath(selector.value);
    const auto stockPath = stockDirectory + selector.stockFile;
    const bool usesStockPath = !path.empty() &&
        CompareStringOrdinal(path.c_str(), -1, stockPath.c_str(), -1, TRUE) == CSTR_EQUAL;
    if (selector.applied.empty() && (path.empty() || usesStockPath)) {
        return;
    }

    const auto system = LoadCursorW(nullptr, MAKEINTRESOURCEW(selector.id));
    const auto image = ReadCursor(system, false, 256);
    if (!image) {
        return;
    }
    const int width = image->width;
    const int height = image->height;
    if (width != selector.stockWidth || height != selector.stockHeight) {
        selector.stock.reset();
        selector.stockWidth = width;
        selector.stockHeight = height;
        selector.nextAttempt = 0;
        selector.nextStockAttempt = 0;
    }
    const auto now = GetTickCount64();
    if (!selector.stock && now >= selector.nextStockAttempt) {
        selector.nextStockAttempt = now + kSystemSelectorRetryMs;
        const LoadedSelectorCursor stock{LoadSystemSelectorFile(stockPath, width, height)};
        selector.stock = ReadCursor(stock.value, false, 256);
    }
    if (!selector.stock) {
        return;
    }

    const bool isStock = *image == *selector.stock &&
                         IsStockSystemSelector(SystemSelectorFrames(system), *selector.stock);
    if (!isStock) {
        if (selector.applied.empty() || path == selector.appliedPath) {
            return;
        }
        if (SystemSelectorFrames(system) != selector.applied) {
            selector.applied.clear();
            return;
        }
    }

    if (path.empty() || (isStock && usesStockPath)) {
        if (!isStock) {
            LoadedSelectorCursor stock{LoadSystemSelectorFile(stockPath, width, height)};
            if (!stock.value ||
                SystemSelectorFrames(LoadCursorW(nullptr, MAKEINTRESOURCEW(selector.id))) != selector.applied ||
                !stock.Apply(selector.id)) {
                return;
            }
        }
        selector.applied.clear();
        selector.lastAttemptPath.clear();
        return;
    }

    if (path == selector.lastAttemptPath && now < selector.nextAttempt) {
        return;
    }
    selector.lastAttemptPath = path;
    // Back off for unreadable files and stock cursors already supplied by the scheme.
    selector.nextAttempt = now + kSystemSelectorRetryMs;
    LoadedSelectorCursor desired{LoadSystemSelectorFile(path, width, height)};
    if (!desired.value) {
        return;
    }
    auto frames = SystemSelectorFrames(desired.value);
    if (frames.empty() || (isStock && IsStockSystemSelector(frames, *selector.stock))) {
        return;
    }
    // A scheme or a competing cursor can change while the file is being loaded.
    if (SystemSelectorPath(selector.value) != path) {
        selector.nextAttempt = 0;
        return;
    }
    const auto current = SystemSelectorFrames(LoadCursorW(nullptr, MAKEINTRESOURCEW(selector.id)));
    const bool canWrite = isStock ? IsStockSystemSelector(current, *selector.stock)
                                  : current == selector.applied;
    if (!canWrite) {
        selector.nextAttempt = 0;
        return;
    }
    if (!desired.Apply(selector.id)) {
        return;
    }
    selector.applied = std::move(frames);
    selector.appliedPath = std::move(path);
    selector.nextAttempt = 0;
}

bool WaitForLocalShell(HANDLE stop, DWORD pollMs = 100) {
    DWORD shellPid = 0;
    while (!GetWindowThreadProcessId(GetShellWindow(), &shellPid)) {
        if (WaitForSingleObject(stop, pollMs) != WAIT_TIMEOUT) {
            return false;
        }
    }
    return shellPid == GetCurrentProcessId();
}

DWORD WINAPI RunSystemSelectorRepair(void*) {
    if (!WaitForLocalShell(g_systemSelectorStop, kSystemSelectorPollMs)) {
        return 0;
    }
    wchar_t windowsDir[MAX_PATH];
    const UINT length = GetWindowsDirectoryW(windowsDir, ARRAYSIZE(windowsDir));
    if (!length || length >= ARRAYSIZE(windowsDir)) {
        return 0;
    }
    std::array selectors = {
        SystemSelector{.id = 32671, .value = L"Pin", .stockFile = L"aero_pin.cur"},
        SystemSelector{.id = 32672, .value = L"Person", .stockFile = L"aero_person.cur"},
    };
    std::wstring stockDirectory;
    try {
        stockDirectory = std::wstring(windowsDir, length) + L"\\Cursors\\";
        // SPI_SETCURSORS can reset a cursor without a broadcast or a registry write.
        while (WaitForSingleObject(g_systemSelectorStop, 0) == WAIT_TIMEOUT) {
            for (auto& selector : selectors) {
                RepairSystemSelector(selector, stockDirectory, false);
            }
            if (WaitForSingleObject(g_systemSelectorStop, kSystemSelectorPollMs) != WAIT_TIMEOUT) {
                break;
            }
        }
    } catch (...) {
        Wh_Log(L"System cursor repair worker failed");
    }
    for (auto& selector : selectors) {
        if (selector.applied.empty()) {
            continue;
        }
        try {
            RepairSystemSelector(selector, stockDirectory, true);
        } catch (...) {
            Wh_Log(L"Could not restore system cursor %u", selector.id);
        }
    }
    return 0;
}

void UpdateSystemSelectorRepair(bool unloading = false) {
    if (!HasModuleName(ProcessImagePath(GetCurrentProcess()), L"explorer.exe")) {
        return;
    }
    std::lock_guard lock(g_observerMutex);
    const bool enabled = !unloading && Wh_GetIntSetting(kSystemSelectorSetting);
    if (enabled) {
        std::lock_guard stateLock(g_mutex);
        if (g_stopping ||
            (g_systemSelectorThread && WaitForSingleObject(g_systemSelectorThread, 0) == WAIT_TIMEOUT)) {
            return;
        }
    }
    if (g_systemSelectorThread) {
        SetEvent(g_systemSelectorStop);
        WaitForSingleObject(g_systemSelectorThread, INFINITE);
        CloseHandle(g_systemSelectorThread);
        CloseHandle(g_systemSelectorStop);
        g_systemSelectorThread = g_systemSelectorStop = nullptr;
    }
    if (!enabled) {
        return;
    }
    g_systemSelectorStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (g_systemSelectorStop) {
        g_systemSelectorThread =
            CreateThread(nullptr, 0, RunSystemSelectorRepair, nullptr, 0, nullptr);
        if (!g_systemSelectorThread) {
            CloseHandle(g_systemSelectorStop);
            g_systemSelectorStop = nullptr;
        }
    }
}

DWORD WINAPI RunPointerTransparencyObserver(void*) {
    if (!WaitForLocalShell(g_observerStop)) {
        return 0;
    }
    MSG message;
    PeekMessageW(&message, nullptr, 0, 0, PM_NOREMOVE);
    HMODULE module = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                            GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<PCWSTR>(&ObserveMouseActivity), &module)) {
        return 0;
    }
    HHOOK mouseHook = nullptr;
    const HANDLE frameTimer = CreateWaitableTimerExW(nullptr, nullptr,
        CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_MODIFY_STATE | SYNCHRONIZE);
    bool frameTimerRunning = false;
    g_observedMouseActivity = TransparencyTimeMs();
    TransparencyRamp ramp;
    HWND window = nullptr;
    ULONGLONG nextOwnerCheck = 0;
    unsigned lastPostedStep = 0;
    TransparencyDelivery lastAttempt;
    bool havePoint = false;
    POINT previousPoint{};
    const HANDLE signals[] = {g_observerStop, g_observerWake, frameTimer};
    for (;;) {
        const auto settings = CurrentPointerTransparencySettings();
        if (!settings.HasEffect()) {
            break;
        }
        const auto now = TransparencyTimeMs();
        const bool hasTransition = settings.activePercent != settings.idlePercent;
        if (hasTransition && !mouseHook) {
            mouseHook = SetWindowsHookExW(WH_MOUSE_LL, ObserveMouseActivity, module, 0);
            if (!mouseHook) {
                break;
            }
            g_observedMouseActivity = now;
        } else if (!hasTransition && mouseHook) {
            UnhookWindowsHookEx(mouseHook);
            mouseHook = nullptr;
        }
        const auto sinceMouse = [now] {
            return now >= g_observedMouseActivity ? now - g_observedMouseActivity : 0;
        };
        // A fully visible active cursor needs no owner lookup for each input wake.
        // Keep periodic checks for windows that appear beneath a stationary pointer.
        if (settings.activePercent || lastPostedStep || ramp.InProgress(now) ||
            (hasTransition && sinceMouse() >= settings.idleDelayMs) || now >= nextOwnerCheck) {
            POINT point{};
            const bool positioned = GetCursorPos(&point);
            if (positioned && hasTransition) {
                if (havePoint && (point.x != previousPoint.x || point.y != previousPoint.y)) {
                    g_observedMouseActivity = now;
                }
                previousPoint = point;
                havePoint = true;
            }
            const HWND owner = PointerOwnerWindow(positioned ? &point : nullptr);
            if (GetWindowThreadProcessId(owner, nullptr) != GetWindowThreadProcessId(window, nullptr)) {
                PostTransparency(window, kResetTransparencyStep);
                ramp.SnapTo(TransparencyStepForPercent(settings.activePercent), now);
                lastPostedStep = 0;
                g_observedMouseActivity = now;
            }
            window = owner;
            nextOwnerCheck = now + kTransparencySyncMs;
        }

        const auto elapsed = sinceMouse();
        const bool idle = window && hasTransition && elapsed >= settings.idleDelayMs;
        const auto step = PointerTransparencyStep(ramp, settings, idle, now);
        const bool animating = ramp.InProgress(now);
        if (window && (step || lastPostedStep || settings.activePercent) &&
            lastAttempt.NeedsFrame(window, step, now)) {
            // Throttle failed attempts too. Keep restoration pending until a zero level is posted.
            lastAttempt = {window, step, now};
            if (!IsHungAppWindow(window) && PostTransparency(window, step)) {
                lastPostedStep = step;
            }
        }

        if (frameTimer && animating && !frameTimerRunning) {
            LARGE_INTEGER firstFrame{};
            firstFrame.QuadPart = -static_cast<LONGLONG>(kTransparencyFrameMs) * 10'000;
            frameTimerRunning = SetWaitableTimer(
                frameTimer, &firstFrame, kTransparencyFrameMs, nullptr, nullptr, FALSE);
        } else if (!animating && frameTimerRunning) {
            CancelWaitableTimer(frameTimer);
            frameTimerRunning = false;
        }
        DWORD wait = frameTimerRunning ? INFINITE : (animating ? kTransparencyFrameMs : kTransparencySyncMs);
        if (hasTransition && !idle && elapsed < settings.idleDelayMs) {
            wait = static_cast<DWORD>((std::min)(ULONGLONG(wait), settings.idleDelayMs - elapsed));
        }
        if (now < nextOwnerCheck) {
            wait = static_cast<DWORD>((std::min)(ULONGLONG(wait), nextOwnerCheck - now));
        }
        if (!WaitForTransparencyUpdate(signals, frameTimerRunning ? 3 : 2, wait)) {
            break;
        }
    }
    PostTransparency(window, kResetTransparencyStep);
    if (frameTimer) {
        CloseHandle(frameTimer);
    }
    if (mouseHook) {
        UnhookWindowsHookEx(mouseHook);
    }
    return 0;
}

void StopPointerTransparencyObserver() {
    if (g_observerThread) {
        SetEvent(g_observerStop);
        WaitForSingleObject(g_observerThread, INFINITE);
        CloseHandle(g_observerThread);
        CloseHandle(g_observerStop);
        CloseHandle(g_observerWake);
        g_observerThread = g_observerStop = g_observerWake = nullptr;
    }
}

void UpdatePointerTransparencyObserver() {
    if (!g_transparencyMessage || !HasModuleName(ProcessImagePath(GetCurrentProcess()), L"explorer.exe")) {
        return;
    }
    std::lock_guard lock(g_observerMutex);
    if (!CurrentPointerTransparencySettings().HasEffect()) {
        StopPointerTransparencyObserver();
        return;
    }
    if (g_observerThread && WaitForSingleObject(g_observerThread, 0) == WAIT_TIMEOUT) {
        SetEvent(g_observerWake);
        return;
    }
    StopPointerTransparencyObserver();
    g_observerStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_observerWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (g_observerStop && g_observerWake) {
        g_observerThread = CreateThread(nullptr, 0, RunPointerTransparencyObserver, nullptr, 0, nullptr);
    }
    if (!g_observerThread) {
        if (g_observerStop) CloseHandle(g_observerStop);
        if (g_observerWake) CloseHandle(g_observerWake);
        g_observerStop = g_observerWake = nullptr;
    }
}

void ResetPointerTransparency() {
    const HWND window = g_transparencyWindow.load();
    if (window && GetWindowThreadProcessId(window, nullptr) == GetCurrentThreadId()) {
        ApplyPointerTransparency(window, kResetTransparencyStep);
    } else if (PostTransparency(window, kResetTransparencyStep)) {
        std::unique_lock lock(g_mutex);
        g_transparencyRestored.wait_for(lock, std::chrono::milliseconds(125), [window] {
            return g_transparencyWindow.load() != window;
        });
    }
}

void UpdateSettings() {
    constexpr std::array smoothingSettings = {
        std::pair{CursorType::AutoscrollOrigin, L"smoothing.autoscrollOrigin"},
        std::pair{CursorType::AutoscrollArrows, L"smoothing.autoscrollArrows"},
        std::pair{CursorType::SelectionArrows, L"smoothing.selectionArrows"},
    };
    uint32_t smoothingTypes = 0;
    for (const auto& [type, name] : smoothingSettings) {
        if (Wh_GetIntSetting(name)) {
            smoothingTypes |= TypeBit(type);
        }
    }
    constexpr std::array targetSettings = {
        std::pair{Target::Windows, L"targets.windows"},
        std::pair{Target::Chromium, L"targets.chromium"},
        std::pair{Target::Gecko, L"targets.gecko"},
        std::pair{Target::Qt, L"targets.qt"},
        std::pair{Target::Office, L"targets.office"},
    };
    constexpr std::array cursorSettings = {
        std::pair{CursorType::AutoscrollOrigin, L"cursors.autoscrollOrigin"},
        std::pair{CursorType::AutoscrollArrows, L"cursors.autoscrollArrows"},
        std::pair{CursorType::Link, L"cursors.link"},
        std::pair{CursorType::Move, L"cursors.move"},
        std::pair{CursorType::Resize, L"cursors.resize"},
        std::pair{CursorType::MarginSelection, L"cursors.marginSelection"},
        std::pair{CursorType::SelectionArrows, L"cursors.selectionArrows"},
        std::pair{CursorType::Cell, L"cursors.cell"},
        std::pair{CursorType::VerticalText, L"cursors.verticalText"},
        std::pair{CursorType::Unavailable, L"cursors.unavailable"},
        std::pair{CursorType::DragMove, L"indicators.move"},
        std::pair{CursorType::DragCopy, L"indicators.copy"},
        std::pair{CursorType::DragLink, L"indicators.link"},
    };
    uint32_t enabledTypes = 0;
    for (const auto& [type, name] : cursorSettings) {
        if (Wh_GetIntSetting(name)) {
            enabledTypes |= TypeBit(type);
        }
    }
    smoothingTypes &= enabledTypes;
    uint32_t enabledTargets = 0;
    for (const auto& [target, name] : targetSettings) {
        if (Wh_GetIntSetting(name)) {
            enabledTargets |= TargetBit(target);
        }
    }
    auto exclusions = ReadExcludedApplications();
    const bool processExcluded = !exclusions.empty() &&
        IsExcluded(ProcessImagePath(GetCurrentProcess()), exclusions);
    const auto pointerTransparency = ReadPointerTransparencySettings();
    const auto indicators = ReadIndicatorSettings();
    std::lock_guard lock(g_mutex);
    g_indicators = indicators;
    g_needsRefresh[static_cast<size_t>(Role::Indicator)] = true;
    const uint32_t changedSmoothing = g_smoothingTypes ^ smoothingTypes;
    if (changedSmoothing) {
        for (const auto& mapping : kMappings) {
            if (changedSmoothing & TypeBit(mapping.type)) {
                g_needsRefresh[static_cast<size_t>(mapping.role)] = true;
            }
        }
        g_smoothingTypes = smoothingTypes;
    }
    g_excludedApplications = std::move(exclusions);
    g_hasExclusions.store(!g_excludedApplications.empty());
    g_processExcluded.store(processExcluded, std::memory_order_release);
    g_enabledTargets.store(enabledTargets, std::memory_order_release);
    g_enabledTypes.store(enabledTypes, std::memory_order_release);
    g_pointerTransparency = pointerTransparency;
    ++g_transparencySettingsRevision;
    g_activeTransparencyStep.store(pointerTransparency.HasEffect()
        ? TransparencyStepForPercent(pointerTransparency.activePercent) : 0);
    g_transparencyGroups.store(pointerTransparency.HasEffect() ? pointerTransparency.groups : 0);
    PublishObserverSettings(g_stopping ? PointerTransparencySettings{} : pointerTransparency);
}

}  // namespace

BOOL Wh_ModInit() {
    if (IsChromiumChildProcess()) {
        return FALSE;
    }
    g_needsRefresh.fill(true);
    UpdateSettings();

    if (!WindhawkUtils::SetFunctionHook(GetCursor, GetCursorHook, &g_getCursorOriginal) ||
        !WindhawkUtils::SetFunctionHook(SetCursor, SetCursorHook, &g_setCursorOriginal)) {
        CloseSettingsWatch();
        return FALSE;
    }
    const UINT transparencyMessage = RegisterWindowMessageW(L"Windhawk.CursorSchemeExtension.PointerTransparency.v2");
    if (transparencyMessage &&
        WindhawkUtils::SetFunctionHook(DispatchMessageW, DispatchMessageWHook, &g_dispatchMessageWOriginal) &&
        WindhawkUtils::SetFunctionHook(DispatchMessageA, DispatchMessageAHook, &g_dispatchMessageAOriginal)) {
        g_transparencyMessage = transparencyMessage;
        WindhawkUtils::SetFunctionHook(DefWindowProcW, DefWindowProcWHook, &g_defWindowProcWOriginal);
        WindhawkUtils::SetFunctionHook(DefWindowProcA, DefWindowProcAHook, &g_defWindowProcAOriginal);
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    UpdatePointerTransparencyObserver();
    UpdateSystemSelectorRepair();
}

void Wh_ModSettingsChanged() {
    UpdateSettings();
    UpdatePointerTransparencyObserver();
    UpdateSystemSelectorRepair();
    if (!CurrentPointerTransparencySettings().HasEffect() || g_processExcluded.load()) {
        ResetPointerTransparency();
    }
}

void Wh_ModBeforeUninit() {
    {
        std::lock_guard lock(g_mutex);
        g_stopping = true;
        g_transparencyGroups.store(0);
        PublishObserverSettings({});
    }
    {
        std::lock_guard lock(g_observerMutex);
        StopPointerTransparencyObserver();
    }
    UpdateSystemSelectorRepair(true);
    ResetPointerTransparency();
}

void Wh_ModUninit() {
    std::lock_guard lock(g_mutex);
    CloseSettingsWatch();
    // Templates were never handed to Win32.
    for (auto& image : g_replacements) {
        if (image && image->cursor) {
            DestroyCursor(image->cursor);
        }
        image.reset();
    }
    for (HCURSOR cursor : g_retired) {
        DestroyCursor(cursor);
    }
    g_retired.clear();
    for (auto& source : g_sources) {
        source.reset();
    }
    // Published native handles can belong to any attached or inherited input
    // queue. They contain no mod callbacks and remain valid until process exit.
    // Windhawk can unload this DLL normally; the next native SetCursor restores
    // the application's pointer without running code from an unloaded image.
    g_instances.clear();
    g_hasInstances.store(false);
    g_transparencyVariants.clear();
    g_transparencyPixels = 0;
    g_hasTransparencyVariants.store(false);
    g_transparencySources.fill({});
    g_hostWindow = {};
}
