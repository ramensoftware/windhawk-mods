// ==WindhawkMod==
// @id              cursor-scheme-extension
// @name            Cursor Scheme Extension
// @description     Extends the Windows cursor scheme to more system and app pointers, adds action indicators and lets you adjust smoothing and transparency
// @description:ru-RU Дополняет схему Windows системными указателями и указателями приложений, добавляет индикаторы действий и позволяет настроить сглаживание и прозрачность
// @description:es-ES Amplía el esquema de cursores de Windows a más punteros del sistema y de las aplicaciones, añade indicadores de acción y permite ajustar el suavizado y la transparencia
// @description:de-DE Erweitert das Windows-Zeigerschema um weitere System- und Anwendungszeiger, ergänzt Aktionssymbole und ermöglicht die Anpassung von Kantenglättung und Transparenz
// @description:pt-BR Estende o esquema de cursores do Windows a mais ponteiros do sistema e dos aplicativos, adiciona indicadores de ação e permite ajustar a suavização e a transparência
// @description:zh-CN 将 Windows 指针方案应用于更多系统和应用程序指针，添加操作指示器，并支持调整平滑度和透明度
// @version         2.0.2
// @author          CTravkin
// @github          https://github.com/CTravkin
// @homepage        https://ctravkin.ru
// @donateUrl       https://hipolink.net/ctravkin
// @license         MIT
// @include         *
// @architecture    x86
// @architecture    x86-64
// @compilerOptions -lgdi32 -ladvapi32
// ==/WindhawkMod==
// Build: 106

// ==WindhawkModReadme==
/*
# Cursor Scheme Extension

**English** · [Русский](https://github.com/CTravkin/DSN_Windhawk_Mods/blob/54643ae2951a3c61d5214d6f82bfd921ba6e2f2d/Cursor_Scheme_Extension/README.ru.md) · [GitHub](https://github.com/CTravkin/DSN_Windhawk_Mods/blob/54643ae2951a3c61d5214d6f82bfd921ba6e2f2d/Cursor_Scheme_Extension/README.md)

Cursor Scheme Extension applies the style of your Windows cursor scheme to system and application pointers the scheme doesn’t cover. The mod replaces legacy pointers with action indicators next to the cursor. You can also adjust pointer smoothing and transparency.

![32 actions with the mod off and with Aero and Poise, including hovering over a link, resizing a pane, dragging and autoscrolling](https://raw.githubusercontent.com/CTravkin/DSN_Windhawk_Mods/54643ae2951a3c61d5214d6f82bfd921ba6e2f2d/Cursor_Scheme_Extension/Assets/Previews/Comparison.png)

**Default** shows Microsoft’s original pointers with the mod off. Action indicators appear without a background in the **Aero** column and on a circular background in the **[Poise](https://github.com/CTravkin/Poise_Cursor)** column. Both examples use automatic colors and include all the illustrated replacements.

## Features

| Task | What changes |
| --- | --- |
| Navigate | The scheme supplies the arrow, pointing hand, help and unavailable pointers. |
| Move and resize | The scheme applies when moving objects, cells, ranges and guides, resizing objects and dragging pane, row and column dividers. |
| Drag and drop | A right arrow means move, a plus means copy and a diagonal arrow means create a link. If the application doesn’t specify an action, the mod shows the move indicator. |
| Autoscroll | After a middle click, the pointer shows the available axes. Moving away from the starting point shows one of eight direction arrows. |
| Write and select | The mod adapts the pen, crosshairs and upright or slanted cursors for horizontal and vertical text. It also replaces the mirrored margin arrow and the arrows for selecting rows, columns and tables. |
| Use Windows controls | A small icon marks the context menu or a disc. The pointing hand can show a question mark or a prohibition sign. |
| Adjust visibility | Set separate transparency levels for active use and idle time. Choose which pointer categories fade and how quickly they reappear. |

Under **Extras**, the mod can restore the scheme’s **Location Select** and **Person Select** pointers across the session if Windows substitutes Aero.

The mod rotates the scheme’s **Alternate Select** (`Up`) pointer for scrolling and selection arrows. It preserves the pointer hotspot and animation timing. Drag indicators stay in place relative to the click point when the action or animation frame changes. Thanks to [alkali210](https://github.com/alkali210) for the idea of replacing legacy OLE drag pointers.

## System requirements

Windows 11 and [Windhawk](https://windhawk.net/). Microsoft 365 and Qt WebEngine remain unverified. The interface is available in English, Russian, Spanish, German, Brazilian Portuguese and Simplified Chinese.

### Compatibility

| Pointer source | Examples |
| --- | --- |
| Windows | System pointers, standard controls and Windows Forms |
| Office | Desktop Word, Excel, PowerPoint, classic Outlook and Visio |
| Chromium | Chrome, Edge, Electron apps and embedded browsers |
| Gecko | Firefox and other Gecko applications |
| Qt | Pane dividers in applications such as VLC and VirtualBox |
| VCL | VCL and compatible controls in applications such as Total Commander and FL Studio |
| Other sources | Recognized pointers outside these groups |

Drag indicators cover OLE, common controls, Chromium, Gecko, MSHTML, EdgeHTML, VCL and selected Office pointers. In Chromium and Gecko, the mod replaces the closed hand during a drag with the move indicator. The open hand stays unchanged.

If [Chromium Cursor Remap](https://windhawk.net/mods/chromium-cursor-remap) or [Cursor Override](https://windhawk.net/mods/cursor-override) replaces the same pointer, the result can depend on which mod acts last. Turn off **Transparency** when using [Cursor Idle Fade](https://windhawk.net/mods/cursor-idle-fade) or [Cursor auto-hide on idle](https://windhawk.net/mods/cursor-auto-hide).

### Limitations

- The mod recognizes pointers displayed through Windows cursor APIs. Applications control scrolling behavior and keep their own drag graphics and crop handles. Some applications, including Firefox and Excel, draw stationary autoscroll markers separately.
- Monochrome pointers that invert the background keep sharp edges, including on indicators. They stay visible below 50% transparency and disappear at 50% or higher. Changing transparency can restart an animation.
- Repairing Location Select and Person Select requires files on a local fixed drive. If Explorer exits before restoring a pointer, the repair can persist until Windows reloads the scheme.
- If the mod reaches a per-process limit, it shows the original pointer when it cannot create a replacement and skips added transparency when it cannot create a variant. Disabling the mod restores the application’s pointer on its next cursor update, usually when the mouse moves.

**Per-process limits and cursor lifetime**

Each load of the mod allows up to 128 replacements and 256 transparency variants per process. Each pool has a separate limit of 4,194,304 pixels. They share 512 animation frames beyond the first frame of each pointer.

The mod reuses matching replacements when you return to a scheme or smoothing setting. As the cache fills, wide transitions use fewer intermediate levels for new pointers. The mod never rounds the active or idle level to an intermediate step. Existing variants remain usable. Handles already handed to Windows remain valid until the process exits.

## Usage

### Setup

Choose a [pointer scheme in Windows](https://support.microsoft.com/en-us/windows/hardware/input-devices/change-mouse-settings) and open the mod’s **Settings** in Windhawk. Pointers update automatically when you switch schemes. **Applications and processes** selects the sources. One application can use several sources. **Pointer types** and **Action indicators** control individual replacements.

> **Important.** Enable both the source and the corresponding pointer type or action. **Office** and **Gecko** are off by default.

- Turn off an action to restore its original pointer. The **Special pointers** option uses the scheme’s move and resize arrows without extra markings. It is off by default.
- **Smoothing** has separate switches for autoscroll activation, all eight autoscroll arrows and selection arrows.
- Use **Application exclusions** to disable replacements and transparency, including over excluded windows. Enter one executable name or full path per row. A name covers all installations, a path covers one location. Source switches alone affect only replacements.

**Selection, page margins and action indicators in Office**

- To replace the Excel crosshair, enable **Office** and **Pointer types → Input and selection → Cell selection**. Cell selection is off by default.
- **Page margins** works independently of resizing and selection in Word and Excel. Inward arrows hide margins and outward arrows show them.
- **Drag sheets** covers moving and copying sheets in Excel. One diamond means a single sheet, two mean a group and a plus marks a copy.
- Indicators show object rotation and anchors. Format Painter adds a brush to the arrow, text cursor or crosshair. With cell selection off, it uses Excel’s own crosshair when available.

### Action indicators

Under **Parameters**, enable **Background** to add an opaque circle. It is off by default. The mod checks every frame and expands the canvas when needed.

**Icon**, **Background** and **Outline** accept `auto`, `cursor` (main color), `cursorAccent` (pointer accent), `outline` (pointer edge), `accent` (Windows accent), `highlight` (selection color) or `#RRGGBB`. Empty and invalid entries use `auto`.

**How automatic colors and contrast work**

The icon uses the pointer accent, then the Working in Background accent, Windows accent or selection color, in that order. The background uses the main pointer color or white. The `cursorAccent` and `cursor` presets follow those same rules. If the edge color is unavailable, `outline` falls back to the field’s default.

Below 3∶1 contrast with the icon, the background changes automatically. A circle keeps an explicit border color. An automatic border contrasts with the final background. Without a circle, the outline must contrast with the icon even when set explicitly. If the edge color is missing or needs correction, the mod picks whichever of `#FFFFFF` and `#181818` gives more contrast. Saved settings stay unchanged.

### Transparency

Enable **Transparency** to adjust recognized system and application pointers, including replacements. It is off by default. The mod must run in the process that owns the pointer and have access to its window message queue.

- **While active** and **While idle** range from 0% (fully visible) to 100% (hidden). Set both to the same value for constant transparency.
- **Delay** and **Transition duration** control fading after a pause. Moving the mouse, clicking or scrolling returns the pointer to the active level over the **Restore duration**.
- Select the groups for both levels under **Pointer categories**. **Move and resize** and **Autoscroll** are off by default. The former also covers dragging, copying and creating links.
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
      $description: "Windows system pointers and standard application controls"
      $description:ru-RU: "Системные указатели Windows и стандартных компонентов приложений"
      $description:es-ES: "Punteros de Windows y de controles estándar"
      $description:de-DE: "Systemzeiger von Windows und Standardkomponenten"
      $description:pt-BR: "Ponteiros do Windows e de controles padrão"
      $description:zh-CN: "Windows 系统和标准应用控件的指针"
    - office: false
      $name: "Office"
      $name:ru-RU: "Office"
      $name:es-ES: "Office"
      $name:de-DE: "Office"
      $name:pt-BR: "Office"
      $name:zh-CN: "Office"
      $description: "Desktop Word, Excel, PowerPoint, classic Outlook and Visio, including system autoscroll and dragging"
      $description:ru-RU: "Указатели настольных Word, Excel, PowerPoint, Outlook и Visio, включая системную автопрокрутку и перетаскивание"
      $description:es-ES: "Word, Excel, PowerPoint, Outlook clásico y Visio de escritorio, incluidos el desplazamiento automático y el arrastre del sistema"
      $description:de-DE: "Word, Excel, PowerPoint, klassisches Outlook und Visio auf dem Desktop, einschließlich automatischem Bildlauf und Ziehen im System"
      $description:pt-BR: "Word, Excel, PowerPoint, Outlook clássico e Visio para desktop, incluindo rolagem automática e arraste do sistema"
      $description:zh-CN: "桌面版 Word、Excel、PowerPoint、经典 Outlook 和 Visio 的指针，包括系统自动滚动和拖动"
    - chromium: true
      $name: "Chromium"
      $name:ru-RU: "Chromium"
      $name:es-ES: "Chromium"
      $name:de-DE: "Chromium"
      $name:pt-BR: "Chromium"
      $name:zh-CN: "Chromium"
      $description: "Chromium pointers in Chrome, Edge, Electron apps and embedded browsers"
      $description:ru-RU: "Указатели Chromium в Chrome, Edge, приложениях на Electron и встроенных браузерах"
      $description:es-ES: "Punteros de Chromium en Chrome, Edge, Electron y navegadores integrados"
      $description:de-DE: "Chromium-Zeiger in Chrome, Edge, Electron-Apps und eingebetteten Browsern"
      $description:pt-BR: "Ponteiros do Chromium no Chrome, Edge, Electron e navegadores incorporados"
      $description:zh-CN: "Chrome、Edge、Electron 应用和嵌入式浏览器中的 Chromium 指针"
    - gecko: false
      $name: "Gecko"
      $name:ru-RU: "Gecko"
      $name:es-ES: "Gecko"
      $name:de-DE: "Gecko"
      $name:pt-BR: "Gecko"
      $name:zh-CN: "Gecko"
      $description: "Gecko pointers in Firefox and other Gecko apps"
      $description:ru-RU: "Указатели Gecko в Firefox и других приложениях на этом движке"
      $description:es-ES: "Punteros de Gecko en Firefox y otras aplicaciones Gecko"
      $description:de-DE: "Gecko-Zeiger in Firefox und weiteren Gecko-Anwendungen"
      $description:pt-BR: "Ponteiros do Gecko no Firefox e em outros aplicativos Gecko"
      $description:zh-CN: "Firefox 和其他 Gecko 应用中的 Gecko 指针"
    - qt: true
      $name: "Qt"
      $name:ru-RU: "Qt"
      $name:es-ES: "Qt"
      $name:de-DE: "Qt"
      $name:pt-BR: "Qt"
      $name:zh-CN: "Qt"
      $description: "Qt component pointers in apps such as VLC and VirtualBox"
      $description:ru-RU: "Указатели компонентов Qt в таких приложениях, как VLC и VirtualBox"
      $description:es-ES: "Punteros de componentes Qt en aplicaciones como VLC y VirtualBox"
      $description:de-DE: "Zeiger von Qt-Komponenten in Anwendungen wie VLC und VirtualBox"
      $description:pt-BR: "Ponteiros de componentes Qt em aplicativos como VLC e VirtualBox"
      $description:zh-CN: "VLC 和 VirtualBox 等应用中的 Qt 组件指针"
    - vcl: true
      $name: "VCL"
      $name:ru-RU: "VCL"
      $name:es-ES: "VCL"
      $name:de-DE: "VCL"
      $name:pt-BR: "VCL"
      $name:zh-CN: "VCL"
      $description: "VCL and compatible pointers in apps such as Total Commander and FL Studio"
      $description:ru-RU: "Указатели VCL и совместимых компонентов в Total Commander, FL Studio и других приложениях"
      $description:es-ES: "Punteros de VCL y componentes compatibles en aplicaciones como Total Commander y FL Studio"
      $description:de-DE: "Zeiger von VCL und kompatiblen Komponenten in Anwendungen wie Total Commander und FL Studio"
      $description:pt-BR: "Ponteiros da VCL e de componentes compatíveis em aplicativos como Total Commander e FL Studio"
      $description:zh-CN: "Total Commander 和 FL Studio 等应用中的 VCL 及兼容组件指针"
    - other: true
      $name: "Other sources"
      $name:ru-RU: "Другие источники"
      $name:es-ES: "Otras fuentes"
      $name:de-DE: "Andere Quellen"
      $name:pt-BR: "Outras fontes"
      $name:zh-CN: "其他来源"
      $description: "Pointers outside the listed sources"
      $description:ru-RU: "Указатели, которые не относятся ни к одному из перечисленных источников"
      $description:es-ES: "Punteros ajenos a las fuentes anteriores"
      $description:de-DE: "Zeiger aus anderen als den aufgeführten Quellen"
      $description:pt-BR: "Ponteiros de fontes fora da lista"
      $description:zh-CN: "不属于上述来源的指针"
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
  $description: "The switches select pointer sources for replacements. One app can use several sources"
  $description:ru-RU: "Переключатели определяют источники указателей для подмен, в работе одного приложения могут использоваться курсоры из разных источников"
  $description:es-ES: "Los interruptores seleccionan las fuentes para las sustituciones. Una aplicación puede usar varias"
  $description:de-DE: "Die Schalter wählen Zeigerquellen für den Ersatz aus. Eine App kann mehrere Quellen verwenden"
  $description:pt-BR: "Os controles selecionam as fontes para substituição. Um aplicativo pode usar várias fontes"
  $description:zh-CN: "开关用于选择替换的指针来源，一个应用可使用多个来源"
- cursors:
    - arrow: true
      $name: "Normal select"
      $name:ru-RU: "Обычная стрелка"
      $name:es-ES: "Selección normal"
      $name:de-DE: "Normale Auswahl"
      $name:pt-BR: "Seleção normal"
      $name:zh-CN: "正常选择"
      $description: "Default arrow used in applications"
      $description:ru-RU: "Основной вид указателя при его замене в приложениях"
      $description:es-ES: "Flecha predeterminada en las aplicaciones"
      $description:de-DE: "Standardpfeil in Anwendungen"
      $description:pt-BR: "Seta padrão nos aplicativos"
      $description:zh-CN: "应用程序中的默认箭头"
    - link: true
      $name: "Hand"
      $name:ru-RU: "Рука"
      $name:es-ES: "Mano"
      $name:de-DE: "Hand"
      $name:pt-BR: "Mão"
      $name:zh-CN: "手形"
      $description: "Pointing finger over links, buttons and other interactive elements"
      $description:ru-RU: "Указательный палец над ссылками, кнопками и другими активными элементами"
      $description:es-ES: "Dedo sobre vínculos, botones y otros elementos interactivos"
      $description:de-DE: "Zeigefinger über Links, Schaltflächen und anderen aktiven Elementen"
      $description:pt-BR: "Dedo sobre links, botões e outros elementos interativos"
      $description:zh-CN: "悬停在链接、按钮等可操作元素上时显示手形"
    - help: true
      $name: "Help select"
      $name:ru-RU: "Справка"
      $name:es-ES: "Selección de Ayuda"
      $name:de-DE: "Hilfeauswahl"
      $name:pt-BR: "Seleção da Ajuda"
      $name:zh-CN: "帮助选择"
      $description: "Arrow with a question mark"
      $description:ru-RU: "Стрелка с вопросительным знаком"
      $description:es-ES: "Flecha con un signo de interrogación"
      $description:de-DE: "Pfeil mit Fragezeichen"
      $description:pt-BR: "Seta com um ponto de interrogação"
      $description:zh-CN: "带问号的箭头"
    - unavailable: true
      $name: "Unavailable"
      $name:ru-RU: "Недоступно"
      $name:es-ES: "No disponible"
      $name:de-DE: "Nicht verfügbar"
      $name:pt-BR: "Não disponível"
      $name:zh-CN: "不可用"
      $description: "Slashed circle when an action is not allowed"
      $description:ru-RU: "Перечеркнутый круг, если действие запрещено"
      $description:es-ES: "Círculo tachado cuando una acción no está permitida"
      $description:de-DE: "Durchgestrichener Kreis bei unzulässigen Aktionen"
      $description:pt-BR: "Círculo riscado quando a ação não é permitida"
      $description:zh-CN: "操作被禁止时显示禁止符号"
    - input:
        - text: true
          $name: "Text select"
          $name:ru-RU: "Текстовый ввод"
          $name:es-ES: "Selección de texto"
          $name:de-DE: "Textauswahl"
          $name:pt-BR: "Seleção de texto"
          $name:zh-CN: "文本选择"
          $description: "Upright and slanted pointers for horizontal and vertical text"
          $description:ru-RU: "Обычные и наклонные указатели для горизонтального и вертикального текста"
          $description:es-ES: "Punteros rectos e inclinados para texto horizontal y vertical"
          $description:de-DE: "Gerade und geneigte Zeiger für horizontalen und vertikalen Text"
          $description:pt-BR: "Ponteiros retos e inclinados para texto horizontal e vertical"
          $description:zh-CN: "水平和垂直文本的直立与倾斜指针"
        - pen: true
          $name: "Handwriting"
          $name:ru-RU: "Рукописный ввод"
          $name:es-ES: "Escritura a mano"
          $name:de-DE: "Handschrift"
          $name:pt-BR: "Manuscrito"
          $name:zh-CN: "手写"
          $description: "Pencil for handwriting and drawing"
          $description:ru-RU: "Карандаш для рукописного ввода и рисования"
          $description:es-ES: "Lápiz para escribir a mano y dibujar"
          $description:de-DE: "Stift für Handschrift und Zeichnen"
          $description:pt-BR: "Lápis para escrever à mão e desenhar"
          $description:zh-CN: "用于手写和绘图的铅笔"
        - precision: true
          $name: "Precision select"
          $name:ru-RU: "Графическое выделение"
          $name:es-ES: "Selección de precisión"
          $name:de-DE: "Präzisionsauswahl"
          $name:pt-BR: "Seleção de precisão"
          $name:zh-CN: "精确选择"
          $description: "Crosshair for drawing and selecting an area"
          $description:ru-RU: "Перекрестие при рисовании и выборе области"
          $description:es-ES: "Cruz para dibujar y seleccionar un área"
          $description:de-DE: "Fadenkreuz zum Zeichnen und Auswählen eines Bereichs"
          $description:pt-BR: "Mira para desenhar e selecionar uma área"
          $description:zh-CN: "用于绘图和区域选择的十字线"
        - marginSelection: true
          $name: "Margin selection"
          $name:ru-RU: "Выделение с поля"
          $name:es-ES: "Selección desde el margen"
          $name:de-DE: "Randauswahl"
          $name:pt-BR: "Seleção pela margem"
          $name:zh-CN: "页边距选择"
          $description: "Mirrored arrow for selecting text from the left margin"
          $description:ru-RU: "Зеркальная стрелка для выделения текста с левого поля страницы"
          $description:es-ES: "Flecha invertida para seleccionar texto desde el margen izquierdo"
          $description:de-DE: "Gespiegelter Pfeil zur Textauswahl am linken Seitenrand"
          $description:pt-BR: "Seta espelhada para selecionar texto pela margem esquerda"
          $description:zh-CN: "在左页边距选择文本时显示镜像箭头"
        - selectionArrows: true
          $name: "Selection arrows"
          $name:ru-RU: "Стрелки выделения"
          $name:es-ES: "Flechas de selección"
          $name:de-DE: "Auswahlpfeile"
          $name:pt-BR: "Setas de seleção"
          $name:zh-CN: "选择箭头"
          $description: "Arrows for selecting rows, columns or an entire table"
          $description:ru-RU: "Стрелки для выделения строк, столбцов или всей таблицы"
          $description:es-ES: "Flechas para seleccionar filas, columnas o toda la tabla"
          $description:de-DE: "Pfeile zur Auswahl von Zeilen, Spalten oder der gesamten Tabelle"
          $description:pt-BR: "Setas para selecionar linhas, colunas ou toda a tabela"
          $description:zh-CN: "选择行、列或整个表格的箭头"
        - cell: false
          $name: "Cell selection"
          $name:ru-RU: "Выбор ячейки"
          $name:es-ES: "Selección de celdas"
          $name:de-DE: "Zellenauswahl"
          $name:pt-BR: "Seleção de células"
          $name:zh-CN: "单元格选择"
          $description: "Cross for selecting cells and ranges"
          $description:ru-RU: "Крест при выборе ячеек и диапазонов"
          $description:es-ES: "Cruz para seleccionar celdas y rangos"
          $description:de-DE: "Kreuz zur Auswahl von Zellen und Bereichen"
          $description:pt-BR: "Cruz para selecionar células e intervalos"
          $description:zh-CN: "选择单元格和区域的十字指针"
      $name: "Input and selection"
      $name:ru-RU: "Ввод и выделение"
      $name:es-ES: "Entrada y selección"
      $name:de-DE: "Eingabe und Auswahl"
      $name:pt-BR: "Entrada e seleção"
      $name:zh-CN: "输入和选择"
      $description: "Pointers for typing, drawing and selection"
      $description:ru-RU: "Указатели для ввода текста, рисования и выделения"
      $description:es-ES: "Punteros de escritura, dibujo y selección"
      $description:de-DE: "Zeiger für Eingabe, Zeichnen und Auswahl"
      $description:pt-BR: "Ponteiros para digitar, desenhar e selecionar"
      $description:zh-CN: "用于输入、绘图和选择的指针"
    - movement:
        - move: true
          $name: "Move"
          $name:ru-RU: "Перемещение"
          $name:es-ES: "Mover"
          $name:de-DE: "Verschieben"
          $name:pt-BR: "Mover"
          $name:zh-CN: "移动"
          $description: "Four-way arrow for dragging cells, ranges and objects"
          $description:ru-RU: "Четырехсторонняя стрелка при перетаскивании ячеек, диапазонов и объектов"
          $description:es-ES: "Flecha de cuatro puntas para arrastrar celdas, rangos y objetos"
          $description:de-DE: "Vierfachpfeil zum Ziehen von Zellen, Bereichen und Objekten"
          $description:pt-BR: "Seta de quatro pontas ao arrastar células, intervalos e objetos"
          $description:zh-CN: "拖动单元格、区域和对象时显示四向箭头"
        - resize: true
          $name: "Resize"
          $name:ru-RU: "Изменение размеров"
          $name:es-ES: "Cambiar tamaño"
          $name:de-DE: "Größe ändern"
          $name:pt-BR: "Redimensionar"
          $name:zh-CN: "调整大小"
          $description: "Two-way arrows for resizing objects and moving guides"
          $description:ru-RU: "Двунаправленные стрелки при изменении размеров объектов и перемещении направляющих"
          $description:es-ES: "Flechas dobles para cambiar el tamaño de objetos y mover guías"
          $description:de-DE: "Doppelpfeile zum Ändern der Objektgröße und Verschieben von Hilfslinien"
          $description:pt-BR: "Setas duplas para redimensionar objetos e mover guias"
          $description:zh-CN: "调整对象大小和移动参考线时显示双向箭头"
        - splitters: true
          $name: "Splitters"
          $name:ru-RU: "Разделители"
          $name:es-ES: "Separadores"
          $name:de-DE: "Trennlinien"
          $name:pt-BR: "Divisores"
          $name:zh-CN: "分隔条"
          $description: "Resize panes, rows and columns"
          $description:ru-RU: "Изменение размеров панелей, строк и столбцов"
          $description:es-ES: "Cambiar el tamaño de paneles, filas y columnas"
          $description:de-DE: "Größe von Bereichen, Zeilen und Spalten ändern"
          $description:pt-BR: "Redimensionamento de painéis, linhas e colunas"
          $description:zh-CN: "调整窗格、行和列的大小"
        - pages: true
          $name: "Page margins"
          $name:ru-RU: "Поля страниц"
          $name:es-ES: "Márgenes de página"
          $name:de-DE: "Seitenränder"
          $name:pt-BR: "Margens da página"
          $name:zh-CN: "页边距"
          $description: "Arrows point inward to hide margins and outward to show them"
          $description:ru-RU: "Стрелки внутрь для скрытия полей и наружу для их отображения"
          $description:es-ES: "Flechas hacia dentro para ocultar márgenes y hacia fuera para mostrarlos"
          $description:de-DE: "Pfeile nach innen zum Ausblenden und nach außen zum Einblenden der Ränder"
          $description:pt-BR: "Setas para dentro para ocultar as margens e para fora para exibi-las"
          $description:zh-CN: "向内箭头隐藏页边距，向外箭头显示页边距"
        - special: false
          $name: "Special pointers"
          $name:ru-RU: "Специальные указатели"
          $name:es-ES: "Punteros especiales"
          $name:de-DE: "Spezielle Zeiger"
          $name:pt-BR: "Ponteiros especiais"
          $name:zh-CN: "特殊指针"
          $description: "Application-specific arrows without extra marks"
          $description:ru-RU: "Отображение специфичных стрелок приложений без дополнительных меток"
          $description:es-ES: "Flechas específicas de la aplicación sin marcas adicionales"
          $description:de-DE: "Anwendungsspezifische Pfeile ohne zusätzliche Markierungen"
          $description:pt-BR: "Setas específicas de aplicativos sem marcas adicionais"
          $description:zh-CN: "显示应用专用箭头，不带附加标记"
      $name: "Move and resize"
      $name:ru-RU: "Перемещение и изменение размеров"
      $name:es-ES: "Mover y cambiar tamaño"
      $name:de-DE: "Verschieben und Größenänderung"
      $name:pt-BR: "Mover e redimensionar"
      $name:zh-CN: "移动和调整大小"
      $description: "Arrows for objects and layout elements"
      $description:ru-RU: "Стрелки для работы с объектами и элементами разметки"
      $description:es-ES: "Flechas para objetos y elementos de diseño"
      $description:de-DE: "Pfeile für Objekte und Layoutelemente"
      $description:pt-BR: "Setas para objetos e elementos de layout"
      $description:zh-CN: "用于对象和布局元素的箭头"
    - scroll:
        - origin: true
          $name: "Origin"
          $name:ru-RU: "Начальная точка"
          $name:es-ES: "Punto de inicio"
          $name:de-DE: "Ausgangspunkt"
          $name:pt-BR: "Ponto inicial"
          $name:zh-CN: "起点"
          $description: "Pointer before a scrolling direction is selected"
          $description:ru-RU: "Указатель до выбора направления прокрутки"
          $description:es-ES: "Puntero antes de elegir la dirección de desplazamiento"
          $description:de-DE: "Zeiger vor Auswahl der Bildlaufrichtung"
          $description:pt-BR: "Ponteiro antes de escolher a direção de rolagem"
          $description:zh-CN: "选择滚动方向之前的指针"
        - direction: true
          $name: "Direction"
          $name:ru-RU: "Направление"
          $name:es-ES: "Dirección"
          $name:de-DE: "Richtung"
          $name:pt-BR: "Direção"
          $name:zh-CN: "方向"
          $description: "Arrow as the mouse moves away from the origin"
          $description:ru-RU: "Стрелка при отведении мыши от начальной точки"
          $description:es-ES: "Flecha al alejar el mouse del punto de inicio"
          $description:de-DE: "Pfeil beim Bewegen der Maus vom Ausgangspunkt weg"
          $description:pt-BR: "Seta ao afastar o mouse do ponto inicial"
          $description:zh-CN: "鼠标离开起点时显示箭头"
      $name: "Autoscroll"
      $name:ru-RU: "Автопрокрутка"
      $name:es-ES: "Desplazamiento automático"
      $name:de-DE: "Automatischer Bildlauf"
      $name:pt-BR: "Rolagem automática"
      $name:zh-CN: "自动滚动"
      $description: "Pointers after pressing the mouse wheel"
      $description:ru-RU: "Указатели после нажатия на колесико мыши"
      $description:es-ES: "Punteros tras pulsar la rueda del mouse"
      $description:de-DE: "Zeiger nach dem Drücken des Mausrads"
      $description:pt-BR: "Ponteiros após pressionar a roda do mouse"
      $description:zh-CN: "按下鼠标滚轮后显示的指针"
  $name: "Pointer types"
  $name:ru-RU: "Виды указателей"
  $name:es-ES: "Tipos de puntero"
  $name:de-DE: "Zeigertypen"
  $name:pt-BR: "Tipos de ponteiro"
  $name:zh-CN: "指针类型"
  $description: "Replace application and system pointers using the current Windows scheme"
  $description:ru-RU: "Подмена указателей в приложениях и системе на основе текущей схемы Windows"
  $description:es-ES: "Sustituir los punteros de aplicaciones y del sistema con el esquema actual de Windows"
  $description:de-DE: "Anwendungs- und Systemzeiger durch das aktuelle Windows-Schema ersetzen"
  $description:pt-BR: "Substituir ponteiros de aplicativos e do sistema pelo esquema atual do Windows"
  $description:zh-CN: "根据当前 Windows 方案替换应用和系统指针"
- indicators:
    - move: true
      $name: "Move"
      $name:ru-RU: "Перемещение"
      $name:es-ES: "Mover"
      $name:de-DE: "Verschieben"
      $name:pt-BR: "Mover"
      $name:zh-CN: "移动"
      $description: "Arrow for moving or dragging without a specified operation"
      $description:ru-RU: "Стрелка при перемещении и перетаскивании без указания операции"
      $description:es-ES: "Flecha al mover o arrastrar sin una operación especificada"
      $description:de-DE: "Pfeil beim Verschieben oder Ziehen ohne festgelegte Aktion"
      $description:pt-BR: "Seta ao mover ou arrastar sem operação definida"
      $description:zh-CN: "移动或未指定操作的拖动箭头"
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
    - sheets: true
      $name: "Drag sheets"
      $name:ru-RU: "Перетаскивание листов"
      $name:es-ES: "Arrastrar hojas"
      $name:de-DE: "Blätter ziehen"
      $name:pt-BR: "Arrastar planilhas"
      $name:zh-CN: "拖动工作表"
      $description: "One diamond for a sheet, two for a group, with a plus sign when copying"
      $description:ru-RU: "Один ромб для отдельного листа, два для группы, при копировании добавляется плюс"
      $description:es-ES: "Un rombo para una hoja, dos para un grupo y un signo más al copiar"
      $description:de-DE: "Eine Raute für ein Blatt, zwei für eine Gruppe, beim Kopieren mit Pluszeichen"
      $description:pt-BR: "Um losango para uma planilha, dois para um grupo e um sinal de mais ao copiar"
      $description:zh-CN: "单个工作表显示一个菱形，工作表组显示两个，复制时加上加号"
    - rotate: true
      $name: "Rotation"
      $name:ru-RU: "Поворот"
      $name:es-ES: "Giro"
      $name:de-DE: "Drehung"
      $name:pt-BR: "Rotação"
      $name:zh-CN: "旋转"
      $description: "Circular arrow on hover and a double arrow while rotating"
      $description:ru-RU: "Круговая стрелка при наведении и двойная при повороте"
      $description:es-ES: "Flecha circular al señalar y doble al girar"
      $description:de-DE: "Kreispfeil beim Zeigen und Doppelpfeil beim Drehen"
      $description:pt-BR: "Seta circular ao apontar e dupla ao girar"
      $description:zh-CN: "悬停时显示环形箭头，旋转时显示双箭头"
    - formatPainter: true
      $name: "Format Painter"
      $name:ru-RU: "Формат по образцу"
      $name:es-ES: "Copiar formato"
      $name:de-DE: "Format übertragen"
      $name:pt-BR: "Pincel de Formatação"
      $name:zh-CN: "格式刷"
      $description: "Brush when copying formatting between text, cells or objects"
      $description:ru-RU: "Кисть при переносе форматирования текста, ячеек и объектов"
      $description:es-ES: "Pincel al copiar el formato de texto, celdas y objetos"
      $description:de-DE: "Pinsel beim Übertragen der Formatierung von Text, Zellen und Objekten"
      $description:pt-BR: "Pincel ao copiar a formatação de texto, células e objetos"
      $description:zh-CN: "复制文本、单元格或对象格式时显示画笔"
    - contextMenu: true
      $name: "Context menu"
      $name:ru-RU: "Контекстное меню"
      $name:es-ES: "Menú contextual"
      $name:de-DE: "Kontextmenü"
      $name:pt-BR: "Menu de contexto"
      $name:zh-CN: "上下文菜单"
      $description: "Three bars when an application requests a context menu pointer"
      $description:ru-RU: "Три полосы при вызове указателя контекстного меню приложением"
      $description:es-ES: "Tres barras cuando una aplicación solicita el puntero de menú contextual"
      $description:de-DE: "Drei Balken beim Kontextmenüzeiger einer Anwendung"
      $description:pt-BR: "Três barras quando o aplicativo solicita o ponteiro de menu de contexto"
      $description:zh-CN: "应用请求上下文菜单指针时显示三条横线"
    - handHelp: true
      $name: "Help"
      $name:ru-RU: "Справка"
      $name:es-ES: "Ayuda"
      $name:de-DE: "Hilfe"
      $name:pt-BR: "Ajuda"
      $name:zh-CN: "帮助"
      $description: "Question mark beside the hand pointer"
      $description:ru-RU: "Вопросительный знак рядом с указателем в виде руки"
      $description:es-ES: "Signo de interrogación junto al puntero de mano"
      $description:de-DE: "Fragezeichen neben dem Handzeiger"
      $description:pt-BR: "Ponto de interrogação ao lado do ponteiro de mão"
      $description:zh-CN: "手形指针旁显示问号"
    - handBlocked: true
      $name: "Action unavailable"
      $name:ru-RU: "Действие запрещено"
      $name:es-ES: "Acción no permitida"
      $name:de-DE: "Aktion nicht zulässig"
      $name:pt-BR: "Ação não permitida"
      $name:zh-CN: "禁止操作"
      $description: "Prohibition symbol beside the hand pointer"
      $description:ru-RU: "Знак запрета рядом с указателем в виде руки"
      $description:es-ES: "Símbolo de prohibición junto al puntero de mano"
      $description:de-DE: "Verbotszeichen neben dem Handzeiger"
      $description:pt-BR: "Símbolo de proibição ao lado do ponteiro de mão"
      $description:zh-CN: "手形指针旁显示禁止符号"
    - anchor: true
      $name: "Object anchor"
      $name:ru-RU: "Привязка объекта"
      $name:es-ES: "Ancla de objeto"
      $name:de-DE: "Objektanker"
      $name:pt-BR: "Âncora de objeto"
      $name:zh-CN: "对象锚点"
      $description: "Anchor when moving an object anchor to another paragraph"
      $description:ru-RU: "Якорь при переносе привязки объекта к другому абзацу"
      $description:es-ES: "Ancla al vincular un objeto a otro párrafo"
      $description:de-DE: "Anker beim Verschieben einer Objektverankerung in einen anderen Absatz"
      $description:pt-BR: "Âncora ao mover o vínculo de um objeto para outro parágrafo"
      $description:zh-CN: "将对象锚点移到其他段落时显示锚点"
    - disc: true
      $name: "Compact disc"
      $name:ru-RU: "Компакт-диск"
      $name:es-ES: "Disco compacto"
      $name:de-DE: "CD"
      $name:pt-BR: "Disco compacto"
      $name:zh-CN: "光盘"
      $description: "Disc when accessing optical media"
      $description:ru-RU: "Круглый диск при обращении к носителю"
      $description:es-ES: "Disco al acceder a un medio óptico"
      $description:de-DE: "Scheibe beim Zugriff auf optische Medien"
      $description:pt-BR: "Disco ao acessar uma mídia óptica"
      $description:zh-CN: "访问光学介质时显示圆盘"
    - parameters:
        - backplate: false
          $name: "Background"
          $name:ru-RU: "Подложка"
          $name:es-ES: "Fondo"
          $name:de-DE: "Hintergrund"
          $name:pt-BR: "Fundo"
          $name:zh-CN: "底板"
          $description: "Show the indicator on an opaque circle"
          $description:ru-RU: "Индикатор располагается на непрозрачной круглой подложке"
          $description:es-ES: "El indicador aparece sobre un círculo opaco"
          $description:de-DE: "Der Indikator erscheint auf einem undurchsichtigen Kreis"
          $description:pt-BR: "O indicador aparece sobre um círculo opaco"
          $description:zh-CN: "在不透明的圆形底板上显示指示符"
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
  $description: "Show action icons beside or in place of the current scheme’s pointer"
  $description:ru-RU: "Отрисовка значков действий рядом с указателем текущей схемы или вместо него"
  $description:es-ES: "Iconos de acción junto al puntero del esquema actual o en su lugar"
  $description:de-DE: "Aktionssymbole neben oder anstelle des Zeigers im aktuellen Schema"
  $description:pt-BR: "Ícones de ação ao lado do ponteiro do esquema atual ou no lugar dele"
  $description:zh-CN: "在当前方案的指针旁显示操作图标，或用图标替代指针"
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
  $description: "At 0% the pointer is fully visible, at 100% it is hidden. Excluded applications are unaffected"
  $description:ru-RU: "При 0% указатель полностью виден, при 100% скрыт. Настройки не применяются к исключенным приложениям"
  $description:es-ES: "Al 0 % el puntero es visible y al 100 % se oculta. No se aplica a aplicaciones excluidas"
  $description:de-DE: "Bei 0 % ist der Zeiger sichtbar, bei 100 % ausgeblendet. Ausgeschlossene Apps bleiben unverändert"
  $description:pt-BR: "Com 0% o ponteiro fica visível e com 100% fica oculto. Não se aplica a aplicativos excluídos"
  $description:zh-CN: "0% 时指针完全可见，100% 时隐藏。排除的应用不受影响"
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
#include <psapi.h>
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
#include <type_traits>
#include <vector>

namespace {

enum class Role : size_t {
    Vertical, Horizontal, Move, Up, Arrow, Link, Cross, Text, ResizeNwse, ResizeNesw,
    Unavailable, Help, Pen, SlantedText, Pages,
    Indicator, WordCopy, TextBrush, CellBrush, HelpHand, BlockedHand, RotateHover, RotateActive,
    Count,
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
    Rotate, Brush, Menu, HandHelp, HandBlocked, Anchor, Disc,
    Sheet, SheetGroup, SheetCopy, SheetGroupCopy,
    Arrow, Help, Pen, Precision, Splitters, Pages, Special,
};
static_assert(unsigned(CursorType::Special) < 32);

constexpr bool SheetAction(CursorType type) {
    return type >= CursorType::Sheet && type <= CursorType::SheetGroupCopy;
}

constexpr uint32_t TypeBit(CursorType type) {
    // Four identities share a single preference, never a single cache slot.
    if (SheetAction(type)) type = CursorType::Sheet;
    return uint32_t{1} << static_cast<unsigned>(type);
}

struct CursorMapping {
    WORD systemId;  // Zero for selection arrow shapes without a system ID.
    Role role;
    CursorType type;
    unsigned eighthTurns = 0;
    bool mirror = false;
    // Optional clean resource from the same module as the incoming cursor.
    WORD cleanId = 0;
    CursorType baseType = CursorType::Move;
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
constexpr unsigned kRampIntervals = 32;
constexpr unsigned kResetTransparencyStep = kTransparencySteps + 1;
constexpr DWORD kTransparencyMessageMaxAgeMs = 250;
constexpr unsigned kMaxTransparencyVariants = 256;
constexpr size_t kMaxTransparencyPixels = 4 * 1024 * 1024;
constexpr size_t kMaxReplacementPixels = 4 * 1024 * 1024;
constexpr size_t kMaxInputAnimationPixels = 512 * 1024;
// Four 129-step animations already cost 520 USER and 1548 GDI objects.
// Reserve one frame per static handle and bound additional frames separately.
constexpr size_t kMaxExtraFrames = 512;
size_t g_extraFrames;
size_t g_replacementPixels;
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
    case CursorType::Unavailable: case CursorType::HandBlocked: case CursorType::Disc:
        return PointerGroup::BusyAndUnavailable;
    case CursorType::Arrow: return PointerGroup::Normal;
    case CursorType::Help: return PointerGroup::LinksAndButtons;
    case CursorType::Splitters: case CursorType::Pages: case CursorType::Special:
    case CursorType::Sheet: case CursorType::SheetGroup:
    case CursorType::SheetCopy: case CursorType::SheetGroupCopy:
    case CursorType::Rotate: case CursorType::Anchor:
        return PointerGroup::MoveAndResize;
    case CursorType::Menu: case CursorType::HandHelp:
        return PointerGroup::LinksAndButtons;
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
    const unsigned interval = (high - low + kRampIntervals - 1) / kRampIntervals;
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
    CursorMapping{0, Role::Arrow, CursorType::Arrow},
    CursorMapping{0, Role::Help, CursorType::Help},
    CursorMapping{0, Role::Pen, CursorType::Pen},
    CursorMapping{0, Role::Cross, CursorType::Precision},
    CursorMapping{0, Role::Text, CursorType::VerticalText},
    CursorMapping{0, Role::SlantedText, CursorType::VerticalText},
    CursorMapping{0, Role::SlantedText, CursorType::VerticalText, 2},
    CursorMapping{0, Role::Up, CursorType::SelectionArrows},
    CursorMapping{0, Role::Up, CursorType::SelectionArrows, 1},
    CursorMapping{0, Role::Horizontal, CursorType::Splitters},
    CursorMapping{0, Role::Vertical, CursorType::Splitters},
    CursorMapping{0, Role::Horizontal, CursorType::Special},
    CursorMapping{0, Role::Vertical, CursorType::Special},
    CursorMapping{0, Role::Move, CursorType::Special},
    // Page axes are clockwise from horizontal. The opposite half-turn
    // changes the pair from inward to outward.
    CursorMapping{0, Role::Pages, CursorType::Pages, 0},
    CursorMapping{0, Role::Pages, CursorType::Pages, 1},
    CursorMapping{0, Role::Pages, CursorType::Pages, 2},
    CursorMapping{0, Role::Pages, CursorType::Pages, 3},
    CursorMapping{0, Role::Pages, CursorType::Pages, 4},
    CursorMapping{0, Role::Pages, CursorType::Pages, 5},
    CursorMapping{0, Role::Pages, CursorType::Pages, 6},
    CursorMapping{0, Role::Pages, CursorType::Pages, 7},
    CursorMapping{0, Role::Indicator, CursorType::DragMove},
    CursorMapping{0, Role::Indicator, CursorType::DragCopy},
    CursorMapping{0, Role::Indicator, CursorType::DragLink},
    CursorMapping{0, Role::Indicator, CursorType::Sheet},
    CursorMapping{0, Role::Indicator, CursorType::SheetGroup},
    CursorMapping{0, Role::Indicator, CursorType::SheetCopy},
    CursorMapping{0, Role::Indicator, CursorType::SheetGroupCopy},
    CursorMapping{0, Role::Indicator, CursorType::Rotate},
    CursorMapping{0, Role::Indicator, CursorType::Brush},
    CursorMapping{0, Role::Indicator, CursorType::Anchor},
    CursorMapping{0, Role::Indicator, CursorType::Disc},
    CursorMapping{0, Role::Indicator, CursorType::Menu},
    CursorMapping{0, Role::TextBrush, CursorType::Brush},
    CursorMapping{0, Role::CellBrush, CursorType::Brush, 0, false, 257, CursorType::Cell},
    CursorMapping{0, Role::HelpHand, CursorType::HandHelp},
    CursorMapping{0, Role::BlockedHand, CursorType::HandBlocked},
    CursorMapping{0, Role::RotateHover, CursorType::Rotate},
    CursorMapping{0, Role::RotateActive, CursorType::Rotate},
    CursorMapping{0, Role::WordCopy, CursorType::DragCopy, 0, false, 1340, CursorType::Move},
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
    IDC_SIZENWSE, IDC_SIZENESW, IDC_NO, IDC_HELP, MAKEINTRESOURCEW(32631), IDC_IBEAM, IDC_UPARROW,
    IDC_ARROW, IDC_SIZEALL,
    IDC_IBEAM, IDC_CROSS, IDC_HAND, IDC_HAND, IDC_ARROW, IDC_ARROW,
};
static_assert(kRoleIds.size() == size_t(Role::Count));

constexpr bool IsComposite(Role role) {
    return role >= Role::Indicator && role < Role::Count;
}

constexpr bool IsStandaloneRotation(Role role) {
    return role == Role::RotateHover || role == Role::RotateActive;
}
constexpr size_t kRoleCount = static_cast<size_t>(Role::Count);
constexpr size_t kUnknownSlot = kMappings.size();
constexpr int kMaxSourceSize = 512;

consteval size_t OleTypeSlot(CursorType type) {
    size_t slot = kUnknownSlot;
    for (size_t i = 0; i < kMappings.size(); ++i) {
        if (kMappings[i].type != type || kMappings[i].cleanId) continue;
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

constexpr size_t MappingSlot(Role role, CursorType type, unsigned turns = 0, bool mirror = false) {
    for (size_t i = 0; i < kMappings.size(); ++i) {
        const auto& entry = kMappings[i];
        if (entry.role == role && entry.type == type &&
            entry.eighthTurns == turns && entry.mirror == mirror) return i;
    }
    return kUnknownSlot;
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

constexpr size_t SplitterSlot(WORD axis) {
    return MappingSlot(axis == kVerticalResizeId ? Role::Vertical : Role::Horizontal, CursorType::Splitters);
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
    HCURSOR nativeFrame = nullptr;  // Borrowed identity for periodic probes only.

    // Different native handles can share the same rendered appearance.
    bool operator==(const CursorFrame& other) const {
        return duration == other.duration && image == other.image;
    }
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

enum class IndicatorShape { None, Circle };
struct IndicatorStyle {
    IndicatorShape shape = IndicatorShape::None;
    uint32_t icon = 0, background = 0, border = 0;
    bool operator==(const IndicatorStyle&) const = default;
};

struct CursorSource {
    std::vector<CursorFrame> frames;
    IndicatorStyle indicator;

    bool operator==(const CursorSource& other) const {
        return indicator == other.indicator && std::equal(
            frames.begin(), frames.end(), other.frames.begin(), other.frames.end(),
            [](const CursorFrame& a, const CursorFrame& b) {
                return a.nativeFrame == b.nativeFrame && a == b;
            });
    }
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
    size_t pixels = 0;
};

struct CursorInstance {
    HCURSOR cursor;
    HCURSOR original;
    uint64_t generation;
    size_t slot;
    bool smooth;
    std::shared_ptr<const CursorSource> source;
    ULONGLONG cleanUntil = 0;
};

struct TransparencyVariant {
    HCURSOR cursor;
    HCURSOR original;
    std::shared_ptr<const CursorSource> source;
    unsigned step;
    uint8_t stride;
    bool firstForSource;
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
    ULONGLONG retryAfter = 0;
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
    std::pair{SplitterSlot(kHorizontalResizeId), CursorShape{17, 15, {
        0x6c0, 0x6c0, 0x6c0, 0x6c0, 0x36d8, 0x76dc, 0xfefe, 0x1feff,
        0xfefe, 0x76dc, 0x36d8, 0x6c0, 0x6c0, 0x6c0, 0x6c0,
    }}},
    std::pair{SplitterSlot(kVerticalResizeId), CursorShape{15, 17, {
        0x80, 0x1c0, 0x3e0, 0x7f0, 0x7f0, 0x1c0, 0x7fff, 0x7fff,
        0x0, 0x7fff, 0x7fff, 0x1c0, 0x7f0, 0x7f0, 0x3e0, 0x1c0, 0x80,
    }}},
    // Worksheet headers have variants with different separator thicknesses.
    std::pair{SplitterSlot(kHorizontalResizeId), CursorShape{18, 18, {
        0x780, 0x780, 0x780, 0x780, 0x780, 0x6798, 0xe79c, 0x1fffe,
        0x3ffff, 0x3ffff, 0x1fffe, 0xe79c, 0x6798, 0x780, 0x780, 0x780,
        0x780, 0x780,
    }}},
    std::pair{SplitterSlot(kVerticalResizeId), CursorShape{18, 18, {
        0x300, 0x780, 0xfc0, 0x1fe0, 0x1fe0, 0x780, 0x780, 0x3ffff,
        0x3ffff, 0x3ffff, 0x3ffff, 0x780, 0x780, 0x1fe0, 0x1fe0, 0xfc0,
        0x780, 0x300,
    }}},
    std::pair{SplitterSlot(kHorizontalResizeId), CursorShape{18, 18, {
        0xfc0, 0xfc0, 0xfc0, 0xfc0, 0xfc0, 0x6fd8, 0xefdc, 0x1fffe,
        0x3ffff, 0x3ffff, 0x1fffe, 0xefdc, 0x6fd8, 0xfc0, 0xfc0, 0xfc0,
        0xfc0, 0xfc0,
    }}},
    std::pair{SplitterSlot(kVerticalResizeId), CursorShape{18, 18, {
        0x300, 0x780, 0xfc0, 0x1fe0, 0x1fe0, 0x780, 0x3ffff, 0x3ffff,
        0x3ffff, 0x3ffff, 0x3ffff, 0x3ffff, 0x780, 0x1fe0, 0x1fe0, 0xfc0,
        0x780, 0x300,
    }}},
};

enum class Target { Windows, Chromium, Gecko, Qt, Office, Vcl, Other };

enum class Gesture { None, Drag };

// Keep the original handle (including unnamed cursors) and resource ID even
// when no automatic slot exists. Named resources are addressable via the
// original handle without retaining an unloaded module or heap-owned TLS.
struct CursorMatch {
    size_t slot = kUnknownSlot;
    Target target = Target::Other;
    Gesture gesture = Gesture::None;
    HCURSOR original = nullptr;
    WORD resourceId = 0;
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

// Walk only bounded UTF-16 blocks in the module's own RT_VERSION. A module
// may be loaded as data or renamed on disk. Never reopen a path for metadata.
struct VersionBlock {
    std::wstring_view key, text, children;

    static VersionBlock Next(std::wstring_view& rest) {
        const auto data = std::exchange(rest, {});
        if (data.size() < 4) return {};
        const size_t bytes = data[0];
        if (bytes < 8 || bytes % 2 || bytes / 2 > data.size()) return {};
        const auto block = data.substr(0, bytes / 2);
        const auto end = block.find(L'\0', 3);
        if (end == block.npos) return {};
        const auto align = [](size_t n) { return (n + 1) & ~size_t(1); };
        const size_t offset = align(end + 1);
        const size_t units = block[2] == 1 ? block[1] : (size_t(block[1]) + 1) / 2;
        if (units && offset + units > block.size()) return {};
        VersionBlock result{block.substr(3, end - 3)};
        if (block[2] == 1 && units && !block[offset + units - 1])
            result.text = block.substr(offset, units - 1);
        if (align(offset + units) < block.size()) result.children = block.substr(align(offset + units));
        if (align(block.size()) < data.size()) rest = data.substr(align(block.size()));
        return result;
    }
};

struct ModuleIdentity {
    std::wstring_view original, product, company;

    bool Office() const {
        return company.starts_with(L"Microsoft") &&
            (product.starts_with(L"Microsoft Office") || product == L"Microsoft Outlook" ||
             product == L"Microsoft OneNote" || product == L"Office Controls" ||
             product.starts_with(L"Microsoft 365") || product == L"Visual Basic Environment" ||
             product == L"Microsoft Visual Basic for Applications" || product == L"Microsoft® Forms");
    }

    bool Gecko() const {
        // Independent of the installed filename and individual cursor IDs.
        return company.starts_with(L"Mozilla") &&
            (HasModuleName(original, L"xul.dll") || product == L"Firefox" || product == L"Thunderbird");
    }
};

ModuleIdentity ReadIdentity(HMODULE module) {
    if (!module) return {};
    auto resource = FindResourceW(module, MAKEINTRESOURCEW(1), RT_VERSION);
    if (!resource) return {};
    const auto length = SizeofResource(module, resource);
    auto data = static_cast<PCWSTR>(LockResource(LoadResource(module, resource)));
    if (!data || length < 8 || reinterpret_cast<uintptr_t>(data) % alignof(wchar_t)) return {};
    std::wstring_view view(data, length / sizeof(wchar_t));
    auto root = VersionBlock::Next(view);
    if (root.key != L"VS_VERSION_INFO") return {};
    while (!root.children.empty()) {
        auto group = VersionBlock::Next(root.children);
        if (group.key != L"StringFileInfo") continue;
        while (!group.children.empty()) {
            auto table = VersionBlock::Next(group.children);
            ModuleIdentity result;
            while (!table.children.empty()) {
                const auto field = VersionBlock::Next(table.children);
                if (field.text.find(L'\0') != field.text.npos) continue;
                if (field.key == L"OriginalFilename") result.original = field.text;
                if (field.key == L"ProductName") result.product = field.text;
                if (field.key == L"CompanyName") result.company = field.text;
            }
            if (!result.product.empty() || !result.original.empty()) return result;
        }
    }
    return {};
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
    static const bool officeHost = ReadIdentity(GetModuleHandleW(nullptr)).Office();
    if (officeHost || GetModuleHandleW(L"mso20win32client.dll") || GetModuleHandleW(L"mso.dll")) {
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

uint64_t CursorPixels(const CursorImage& image) {
    uint64_t hash = 0xcbf29ce484222325;
    for (const auto* plane : {&image.mask, &image.color}) {
        for (uint32_t pixel : *plane) {
            hash = (hash ^ pixel) * 0x100000001b3;
        }
    }
    return hash;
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
    const auto hash = CursorPixels(image);
    for (const auto& known : fingerprints) {
        if (known.pixels == hash && matchesHotspot(known)) {
            if (known.systemId == kHorizontalResizeId || known.systemId == kVerticalResizeId)
                return SplitterSlot(known.systemId);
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
            return SplitterSlot(splitter.systemId);
        }
    }
    return kUnknownSlot;
}

bool OfficeResourceModule(PCWSTR path) {
    constexpr PCWSTR names[] = {
        L"EXCEL.EXE", L"excelcnv.exe", L"GRAPH.EXE", L"WWLIB.DLL", L"VISLIB.DLL", L"OART.DLL",
        L"PPINTL.DLL", L"MSACCESS.EXE", L"MSQRY32.EXE", L"MSORES.DLL", L"OUTLLIBR.COMMON.DLL",
        L"WINPROJ.EXE", L"ONINTL.DLL", L"VBE7.DLL", L"VBEUIRES.DLL", L"VVIEWER.DLL",
        L"VVIEWRES.DLL", L"CMAX20.DLL", L"IETAG.DLL", L"MERES.DLL", L"MSCOMCTL.OCX",
        L"MSO99LRES.DLL", L"ORGCHART.EXE", L"SGRES.DLL", L"STSLIST.DLL", L"mso20win32client.dll",
        L"accwiz.dll", L"fm20enu.dll", L"mapir.dll",
    };
    for (auto name : names) if (HasModuleName(path, name)) return true;
    return false;
}

bool OfficeShapeCandidate(PCWSTR path, WORD id) {
    if (OfficeResourceModule(path)) return true;
    if (HasModuleName(path, L"GrooveIntlResource.dll")) return id == 1 || id == 20;
    if (HasModuleName(path, L"riched20.dll")) {
        return id == 107 || id == 108 || (id >= 112 && id <= 122);
    }
    if (HasModuleName(path, L"mfc140.dll") || HasModuleName(path, L"mfc140u.dll")) {
        return id == 16919 || id == 30983 || id == 30984 || id == 30987 ||
               (id >= 30998 && id <= 31008);
    }
    return false;
}

size_t OfficeDragSlot(PCWSTR module, WORD id) {
    if (id == 1360 && HasModuleName(module, L"wwlib.dll"))
        return MappingSlot(Role::WordCopy, CursorType::DragCopy);
    if ((id == 1020 && HasModuleName(module, L"wwlib.dll")) ||
        (id == 269 && HasModuleName(module, L"excel.exe")) ||
        (id == 264 && HasModuleName(module, L"graph.exe")) ||
        (id == 10001 && HasModuleName(module, L"vislib.dll")) ||
        (id == 2025 && HasModuleName(module, L"oart.dll"))) return OleSlot(3);
    return kUnknownSlot;
}

// These rasters also occur in Office. Check engine provenance separately.
size_t WebDragSlot(const CursorImage& image) {
    if (image.width != 32 || image.height != 32 || image.hotX != 7 || image.hotY != 4)
        return kUnknownSlot;
    const auto hash = CursorPixels(image);
    if (hash == 0x374a7669e46be5b1) return OleSlot(3);
    if (hash == 0xe10e1764c91e4385) return OleSlot(4);
    return kUnknownSlot;
}

// Browser grab and grabbing are a pair. Only the latter represents an
// ongoing drag. Use the complete 32px resource and hotspot, never its ID.
enum class WebHand { None, Grab, Grabbing, GeckoGrab, GeckoGrabbing };

WebHand BrowserHand(const CursorImage& image) {
    if (image.width != 32 || image.height != 32 || image.hotX != image.hotY) return WebHand::None;
    if (image.hotX == 13) {
        const auto pixels = CursorPixels(image);
        if (pixels == 0x3d163551137159e7) return WebHand::Grab;
        if (pixels == 0x83eef4e7b6af943a) return WebHand::Grabbing;
    } else if (image.hotX == 15) {
        const auto pixels = CursorPixels(image);
        if (pixels == 0xa1c08baf25b1f7fb) return WebHand::GeckoGrab;
        if (pixels == 0x2cda4f5c102a2c12) return WebHand::GeckoGrabbing;
    }
    return WebHand::None;
}

// Several Office programs contain a byte-identical browser cursor. Check
// independent roles in this resource pack. For Chromium in an Office host
// keep the stronger requirement of two panning directions.
struct WebFamily {
    unsigned directions = 0;
    bool action = false;
    bool office = false;
    unsigned hands = 0;
    bool complete = true;

    Target Engine() const {
        if ((hands & 12) == 12 && !(hands & 3) && !directions) return Target::Gecko;
        if (!(hands & 12) && ((directions & (directions - 1)) ||
            (!office && ((directions && action) || ((hands & 3) == 3 && action)))))
            return Target::Chromium;
        return Target::Other;
    }
};

BOOL CALLBACK FindWebResource(HMODULE module, LPCWSTR, LPWSTR name, LONG_PTR data) {
    auto& family = *reinterpret_cast<WebFamily*>(data);
    try {
        if (const auto image = LoadResourceImage(module, name)) {
            const auto hand = BrowserHand(*image);
            if (hand != WebHand::None) {
                family.hands |= 1u << (unsigned(hand) - 1);
            } else {
                const auto slot = FindFingerprintSlot(*image, kChromiumCursors);
                if (slot != kUnknownSlot) {
                    const auto id = kMappings[slot].systemId;
                    if (id >= kFirstAutoscrollId && id <= kLastAutoscrollId)
                        family.directions |= 1u << (id - kFirstAutoscrollId);
                    else family.action = true;
                } else if (WebDragSlot(*image) != kUnknownSlot) {
                    family.action = true;
                }
            }
        } else {
            family.complete = false;
        }
        return TRUE;
    } catch (...) {
        family = {};
        return FALSE;
    }
}

// Keep only the evidence from one complete scan per thread. Neither an
// HMODULE nor a path identifies the same resources after a reload. Check
// both the group directories and the actual cursor data on every lookup.
struct WebResources {
    uint64_t hash = 0xcbf29ce484222325;
    unsigned count = 0;
    size_t bytes = 0;

    bool operator==(const WebResources&) const = default;

    void Add(uint64_t value) {
        hash = (hash ^ value) * 0x100000001b3;
    }

    static BOOL CALLBACK Visit(HMODULE module, LPCWSTR type, LPWSTR name, LONG_PTR data) {
        auto& key = *reinterpret_cast<WebResources*>(data);
        const auto resource = FindResourceW(module, name, type);
        const DWORD size = resource ? SizeofResource(module, resource) : 0;
        // Large or incomplete packs use the ordinary decoding path.
        if (!size || ++key.count > 256 || size > 512 * 1024 - key.bytes) return FALSE;
        const auto* p = static_cast<const BYTE*>(LockResource(LoadResource(module, resource)));
        if (!p) return FALSE;
        key.bytes += size;
        key.Add(reinterpret_cast<uintptr_t>(type));
        if (IS_INTRESOURCE(name)) {
            key.Add(reinterpret_cast<uintptr_t>(name));
        } else {
            key.Add(0x10000);
            for (auto c : std::wstring_view(name)) key.Add(c);
        }
        key.Add(size);
        for (DWORD i = 0; i < size; ++i) key.Add(p[i]);
        return TRUE;
    }

    bool Read(HMODULE module) {
        return EnumResourceNamesW(module, RT_GROUP_CURSOR, Visit, reinterpret_cast<LONG_PTR>(this)) &&
               EnumResourceNamesW(module, RT_CURSOR, Visit, reinterpret_cast<LONG_PTR>(this));
    }
};

Target WebEngine(HMODULE module, bool office) {
    if (!module) return Target::Other;
    struct LastScan {
        WebResources resources;
        WebFamily family;
    };
    thread_local LastScan last;
    WebResources resources;
    const bool reusable = resources.Read(module);
    if (reusable && resources == last.resources) {
        auto family = last.family;
        family.office = office;  // Host policy is independent of the artwork.
        return family.Engine();
    }
    WebFamily family{0, false, office};
    if (!EnumResourceNamesW(module, RT_GROUP_CURSOR, FindWebResource,
                            reinterpret_cast<LONG_PTR>(&family))) return Target::Other;
    if (reusable && family.complete) last = {resources, family};
    return family.Engine();
}

// Within the approved four-resource sheet set, distinguish the two
// silhouettes by area and move/copy by the added plus, regardless of order.
bool AddedPlus(const CursorImage& base, const CursorImage& marked) {
    if (base.width != marked.width || base.height != marked.height ||
        base.hotX != marked.hotX || base.hotY != marked.hotY ||
        !base.color.empty() || !marked.color.empty()) return false;
    const size_t plane = size_t(base.width) * base.height;
    if (base.mask.size() != 2 * plane || marked.mask.size() != 2 * plane) return false;
    int left = base.width, top = base.height, right = -1, bottom = -1;
    size_t count = 0;
    for (size_t i = 0; i < plane; ++i) {
        if (base.mask[i] != marked.mask[i]) return false;
        if (base.mask[plane+i] == marked.mask[plane+i]) continue;
        if (base.mask[i] || !base.mask[plane+i] || marked.mask[plane+i]) return false;
        const int x = int(i % base.width), y = int(i / base.width);
        left = (std::min)(left, x);
        right = (std::max)(right, x);
        top = (std::min)(top, y);
        bottom = (std::max)(bottom, y);
        ++count;
    }
    if (right - left < 2 || right - left != bottom - top || (right - left) % 2 ||
        count != size_t(2 * (right - left) + 1)) return false;
    const int midX = (left + right) / 2, midY = (top + bottom) / 2;
    for (int i = 0; i <= right - left; ++i) {
        for (auto pixel : {midY * base.width + left + i, (top + i) * base.width + midX})
            if (base.mask[plane + pixel] == marked.mask[plane + pixel]) return false;
    }
    return true;
}

std::optional<WORD> MatchSheet(const std::array<CursorImage, 4>& sheet, WORD id) {
    if (id < 272 || id > 275) return {};
    std::array<int, 4> area{};
    std::array<bool, 4> copy{};
    for (unsigned i = 0; i < sheet.size(); ++i) {
        unsigned pairs = 0;
        for (unsigned j = 0; j < sheet.size(); ++j) {
            if (i == j) continue;
            if (AddedPlus(sheet[j], sheet[i])) {
                copy[i] = true;
                ++pairs;
            } else if (AddedPlus(sheet[i], sheet[j])) ++pairs;
        }
        if (pairs != 1) return {};
        const auto& mask = sheet[i].mask;
        area[i] = int(std::count(mask.begin(), mask.begin() + mask.size() / 2, 0u));
    }
    const auto [small, large] = std::minmax_element(area.begin(), area.end());
    if (*small == *large) return {};
    const auto i = id - 272;
    return WORD(272 + (area[i] == *large) + 2 * copy[i]);
}

std::optional<WORD> SheetRole(HMODULE module, WORD id) {
    std::array<CursorImage, 4> sheet;
    for (unsigned i = 0; i < sheet.size(); ++i) {
        auto image = LoadResourceImage(module, MAKEINTRESOURCEW(272 + i));
        if (!image) return {};
        sheet[i] = std::move(*image);
    }
    return MatchSheet(sheet, id);
}

PCWSTR ComponentName(PCWSTR path, const ModuleIdentity& identity) {
    if (identity.Office() && !identity.original.empty()) {
        if (HasModuleName(identity.original, L"outllibr.dll")) return L"outllibr.common.dll";
        if (identity.product == L"Microsoft® Forms" && HasModuleName(path, L"fm20enu.dll"))
            return path;
        // The converter shares Excel's original filename, but not its roles.
        if (HasModuleName(path, L"excelcnv.exe") && HasModuleName(identity.original, L"excel.exe"))
            return path;
        return identity.original.data();
    }
    return path;
}

// Windows can report a resource mapping as U+0001 followed by its
// tagged module handle. Never infer the originating DLL from the ID alone.
DWORD MappedResourcePath(std::wstring_view name, wchar_t (&path)[1024]) {
    // WOW64 also returns a 16-digit string. Reject addresses that would
    // truncate in this process instead of aliasing an unrelated mapping.
    if ((name.size() != 17 && name.size() != 1+2*sizeof(uintptr_t)) || name.front() != 1)
        return 0;
    uint64_t handle = 0;
    for (auto c : name.substr(1)) {
        handle <<= 4;
        if (c >= L'0' && c <= L'9') handle |= c-L'0';
        else if (c >= L'a' && c <= L'f') handle |= c-L'a'+10;
        else if (c >= L'A' && c <= L'F') handle |= c-L'A'+10;
        else return 0;
    }
    if (!(handle & 3) || handle > UINTPTR_MAX) return 0;
    auto address = reinterpret_cast<void*>(uintptr_t(handle) & ~uintptr_t{3});
    MEMORY_BASIC_INFORMATION region{};
    if (!address || !VirtualQuery(address, &region, sizeof(region)) ||
        region.AllocationBase != address || (region.Type != MEM_IMAGE && region.Type != MEM_MAPPED))
        return 0;
    const auto length = K32GetMappedFileNameW(GetCurrentProcess(), address, path, ARRAYSIZE(path));
    return length < ARRAYSIZE(path) ? length : 0;
}

// Hold a reference for the whole lookup, including DPI retries and clean bases.
// GetIconInfoExW can return a tagged datafile or a truncated module path.
class CursorResource {
    HMODULE module_ = nullptr;
    std::wstring path_;

    bool ResolvePrefix(std::wstring_view prefix) {
        std::vector<HMODULE> modules(128);
        DWORD bytes = 0;
        for (;;) {
            if (!K32EnumProcessModules(GetCurrentProcess(), modules.data(),
                                       DWORD(modules.size() * sizeof(HMODULE)), &bytes)) return false;
            if (bytes <= modules.size() * sizeof(HMODULE)) break;
            if (bytes / sizeof(HMODULE) > 65536) return false;
            modules.resize(bytes / sizeof(HMODULE));
        }
        std::wstring path(32768, L'\0');
        for (size_t i = 0; i < bytes / sizeof(HMODULE); ++i) {
            auto candidate = modules[i];
            DWORD n = GetModuleFileNameW(candidate, path.data(), DWORD(path.size()));
            if (n < prefix.size() || n >= path.size() ||
                CompareStringOrdinal(prefix.data(), int(prefix.size()), path.data(),
                                     int(prefix.size()), TRUE) != CSTR_EQUAL) continue;
            if (module_) return false;  // An identical prefix is ambiguous even for a valid ID.
            path_.assign(path, 0, n);
            if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
                                    reinterpret_cast<PCWSTR>(candidate), &module_)) return false;
            n = GetModuleFileNameW(module_, path.data(), DWORD(path.size()));
            if (module_ != candidate || n != path_.size() ||
                path_ != std::wstring_view(path.data(), n)) return false;
        }
        return module_ != nullptr;
    }

    bool Reopen(std::wstring_view tag) {
        wchar_t path[1024];
        const auto length = MappedResourcePath(tag, path);
        const std::wstring_view device(path, length);
        if (!device.starts_with(L"\\Device\\HarddiskVolume")) return false;
        path_ = L"\\\\?\\GLOBALROOT";
        path_.append(device);
        module_ = LoadLibraryExW(path_.c_str(), nullptr,
                                 LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE | LOAD_LIBRARY_AS_IMAGE_RESOURCE);
        if (!module_) return false;
        // Check the original mapping again after the open. Never dereference a
        // datafile handle supplied by a cursor that may outlive the mapping.
        wchar_t current[1024];
        const auto n = MappedResourcePath(tag, current);
        return device == std::wstring_view(current, n);
    }

public:
    CursorResource() = default;
    CursorResource(const CursorResource&) = delete;
    CursorResource& operator=(const CursorResource&) = delete;
    ~CursorResource() { if (module_) FreeLibrary(module_); }

    HMODULE module() const { return module_; }
    PCWSTR name(const ICONINFOEXW& info) const {
        return path_.empty() ? info.szModName : path_.c_str();
    }

    bool Resolve(const ICONINFOEXW& info, HCURSOR input) {
        const std::wstring_view raw(info.szModName);
        if (raw.empty()) return true;
        if (raw.front() == 1) {
            if (!Reopen(raw)) return false;
        } else if (raw.size() == ARRAYSIZE(info.szModName) / sizeof(wchar_t) - 1 ||
                   raw.size() == ARRAYSIZE(info.szModName) - 1) {
            // Some Windows builds report only the first 129 wide characters.
            if (!ResolvePrefix(raw)) return false;
        } else {
            return GetModuleHandleExW(0, info.szModName, &module_) != FALSE;
        }

        // The reported path may be stale or may now identify a different
        // mapping. Require the original resource, pixels and hotspot to agree.
        auto image = ReadCursor(input, false);
        if (!image || (!info.wResID && !*info.szResName)) return false;
        PCWSTR key = info.wResID ? MAKEINTRESOURCEW(info.wResID) : info.szResName;
        auto copy = static_cast<HCURSOR>(LoadImageW(module_, key, IMAGE_CURSOR,
                                                     image->width, image->height, 0));
        if (!copy) return false;
        struct Release { HCURSOR h; ~Release() { DestroyCursor(h); } } release{copy};
        return ReadCursor(copy, false) == image;
    }
};

// The built-in VCL cursors are stored as ordinals, not as the Delphi
// identifiers crDrag etc. Only interpret that layout in a confirmed family.
enum class VclOrdinal : WORD {
    HandPoint = 32761, SqlWait, MultiDrag, VSplit, HSplit, Drag, NoDrop
};

// Origin axes followed by compass directions in Windows panning order.
constexpr std::wstring_view kVclDirections[] = {
    L"NS", L"EW", L"ALL", L"N", L"S", L"W", L"E", L"NW", L"NE", L"SW", L"SE"
};
static_assert(ARRAYSIZE(kVclDirections) == kLastAutoscrollId - kFirstAutoscrollId + 1);

CursorMatch VclRole(WORD id, std::wstring_view name) {
    constexpr CursorMatch drag{kUnknownSlot, Target::Vcl, Gesture::Drag};
    constexpr CursorMatch horizontal{SplitterSlot(kHorizontalResizeId), Target::Vcl};
    constexpr CursorMatch vertical{SplitterSlot(kVerticalResizeId), Target::Vcl};
    constexpr CursorMatch forbidden{OleSlot(1), Target::Vcl};
    constexpr CursorMatch link{SystemSlot(kLinkId), Target::Vcl};
    if (id) {
        switch (VclOrdinal(id)) {
        case VclOrdinal::HandPoint: return link;
        case VclOrdinal::SqlWait: return {kUnknownSlot, Target::Vcl};
        case VclOrdinal::MultiDrag: case VclOrdinal::Drag: return drag;
        case VclOrdinal::VSplit: return vertical;
        case VclOrdinal::HSplit: return horizontal;
        case VclOrdinal::NoDrop: return forbidden;
        default: return {};
        }
    }

    // Ignore a component namespace, never a partial word. Resource names
    // are case insensitive. A changed theme doesn't change the action.
    const auto separator = name.find_last_of(L"_.");
    if (separator != name.npos) name.remove_prefix(separator + 1);
    wchar_t token[24];
    if (name.empty() || name.size() > ARRAYSIZE(token)) return {};
    for (size_t i = 0; i < name.size(); ++i) {
        auto c = name[i];
        token[i] = c >= L'a' && c <= L'z' ? c - L'a' + L'A' : c;
    }
    name = {token, name.size()};
    if (name.starts_with(L"CR")) name.remove_prefix(2);
    if (name == L"HSPLIT" || name == L"HEADERSPLIT") return horizontal;
    if (name == L"VSPLIT" || name == L"VERTSPLIT") return vertical;
    if (name == L"HANDPOINT") return link;
    if (name == L"SQLWAIT") return {kUnknownSlot, Target::Vcl};
    if (name == L"NODROP" || name == L"DRAGNO") return forbidden;
    if (name == L"DRAG" || name == L"MULTIDRAG") return drag;
    if (name == L"DRAGMOVE") return {OleSlot(2), Target::Vcl};
    if (name == L"DRAGCOPY") return {OleSlot(3), Target::Vcl};
    if (name == L"DRAGLINK") return {OleSlot(4), Target::Vcl};
    if (!name.starts_with(L"MOVE")) return {};
    name.remove_prefix(4);
    for (WORD i = 0; i < ARRAYSIZE(kVclDirections); ++i) {
        if (name == kVclDirections[i]) return {SystemSlot(kFirstAutoscrollId + i), Target::Vcl};
    }
    return {};
}

// Delphi and compatible form streams start with TPF0. Check resources of
// the cursor's own module, not frameworks loaded elsewhere in the process.
BOOL CALLBACK FindFormStream(HMODULE module, PCWSTR type, PWSTR name, LONG_PTR data) {
    auto res = FindResourceW(module, name, type);
    if (!res || SizeofResource(module, res) < 4) return TRUE;
    auto bytes = static_cast<const char*>(LockResource(LoadResource(module, res)));
    if (!bytes || std::string_view(bytes, 4) != "TPF0") return TRUE;
    *reinterpret_cast<bool*>(data) = true;
    return FALSE;
}

// MOVEALL alone can mean moving objects. Require both axes and the four
// cardinal directions in the same namespace before treating it as panning.
bool HasPanningFamily(HMODULE module, std::wstring_view name, WORD systemId) {
    const auto suffix = kVclDirections[systemId - kFirstAutoscrollId];
    if (name.size() < suffix.size()) return false;
    const auto stem = name.substr(0, name.size() - suffix.size());
    wchar_t sibling[MAX_PATH];
    if (stem.size() + 3 >= ARRAYSIZE(sibling)) return false;
    stem.copy(sibling, stem.size());
    for (std::wstring_view direction : {L"NS", L"EW", L"ALL", L"N", L"S", L"W", L"E"}) {
        direction.copy(sibling + stem.size(), direction.size());
        sibling[stem.size() + direction.size()] = 0;
        if (!FindResourceW(module, sibling, RT_GROUP_CURSOR)) return false;
    }
    return true;
}

bool HasVclResources(HMODULE module, WORD id, PCWSTR name, size_t slot) {
    if (!FindResourceW(module, id ? MAKEINTRESOURCEW(id) : name, RT_GROUP_CURSOR)) return false;
    if (id) {
        // The hand pointer is absent in older versions. A single matching
        // ordinal in an otherwise unrelated cursor collection is insufficient.
        for (WORD key = WORD(VclOrdinal::SqlWait); key <= WORD(VclOrdinal::NoDrop); ++key) {
            if (!FindResourceW(module, MAKEINTRESOURCEW(key), RT_GROUP_CURSOR)) return false;
        }
    } else if (slot < kMappings.size()) {
        const auto systemId = kMappings[slot].systemId;
        if (systemId >= kFirstAutoscrollId && systemId <= kLastAutoscrollId &&
            !HasPanningFamily(module, name, systemId)) return false;
    }
    if (auto marker = FindResourceW(module, L"DVCLAL", RT_RCDATA);
        marker && SizeofResource(module, marker) == 16) return true;
    bool found = false;
    EnumResourceNamesExW(module, RT_RCDATA, FindFormStream, reinterpret_cast<LONG_PTR>(&found),
                         RESOURCE_ENUM_LN, 0);
    return found;
}

CursorMatch VclResource(const ICONINFOEXW& info, HMODULE module) {
    if (!module) return {};
    const auto role = VclRole(info.wResID, info.szResName);
    if (role.target != Target::Vcl) return {};
    return HasVclResources(module, info.wResID, info.szResName, role.slot) ? role : CursorMatch{};
}

bool IsNamedNoDrop(const ICONINFOEXW& info, bool office, PCWSTR owner) {
    return office && !info.wResID && !_wcsicmp(info.szResName, L"IDC_NODROP") &&
           HasModuleName(owner, L"mscomctl.ocx");
}

// Exact module/resource pairs only. Office numbers recur in unrelated files.
CursorMatch ActionResource(PCWSTR module, WORD id, bool office) {
    if (id == 9817 && (HasModuleName(module, L"mshtml.dll") || HasModuleName(module, L"edgehtml.dll")))
        return {MappingSlot(Role::Indicator, CursorType::Menu), Target::Windows};
    if (id == 1002 && HasModuleName(module, L"shell32.dll"))
        return {MappingSlot(Role::HelpHand, CursorType::HandHelp), Target::Windows};
    if (id == 103 && HasModuleName(module, L"explorerframe.dll"))
        return {MappingSlot(Role::BlockedHand, CursorType::HandBlocked), Target::Windows};
    if (id == 32663 && (HasModuleName(module, L"user32.dll") || HasModuleName(module, L"USER32")))
        return {MappingSlot(Role::Indicator, CursorType::Disc), Target::Windows};
    if (!office) return {};
    if (HasModuleName(module, L"wwlib.dll")) {
        switch (id) {
        case 1225: return {MappingSlot(Role::Indicator, CursorType::Brush), Target::Office};
        case 1200: return {MappingSlot(Role::TextBrush, CursorType::Brush), Target::Office};
        case 1424: return {MappingSlot(Role::Indicator, CursorType::Rotate), Target::Office};
        case 1330: return {MappingSlot(Role::Indicator, CursorType::Anchor), Target::Office};
        }
    }
    if (id == 3868 && HasModuleName(module, L"ppintl.dll"))
        return {MappingSlot(Role::Indicator, CursorType::Brush), Target::Office};
    if (id >= 272 && id <= 275 && HasModuleName(module, L"excel.exe")) {
        constexpr CursorType sheets[] = {CursorType::Sheet, CursorType::SheetGroup,
                                        CursorType::SheetCopy, CursorType::SheetGroupCopy};
        return {MappingSlot(Role::Indicator, sheets[id-272]), Target::Office};
    }
    if (id == 290 && HasModuleName(module, L"excel.exe"))
        return {MappingSlot(Role::CellBrush, CursorType::Brush), Target::Office};
    if (HasModuleName(module, L"oart.dll")) {
        switch (id) {
        case 2031: return {MappingSlot(Role::Indicator, CursorType::Rotate), Target::Office};
        case 2032: return {MappingSlot(Role::RotateHover, CursorType::Rotate), Target::Office};
        case 2030: return {MappingSlot(Role::RotateActive, CursorType::Rotate), Target::Office};
        }
    }
    return {};
}

// Scope application resource IDs to their owner. Some numbers recur in
// completely different tools or identify a different pointer in a sibling DLL.
CursorMatch PointerResource(PCWSTR module, WORD id, bool office) {
    if (!id || !*module) return {};
    const auto common = office ? Target::Office : Target::Windows;
    if (HasModuleName(module, L"comctl32.dll")) {
        switch (id) {
        case 106: case 107: return {SplitterSlot(kHorizontalResizeId), Target::Windows};
        case 108: return {SystemSlot(kLinkId), Target::Windows};
        case 135: return {SplitterSlot(kVerticalResizeId), Target::Windows};
        }
    }
    if (HasModuleName(module, L"explorerframe.dll")) {
        switch (id) {
        case 512: return {SplitterSlot(kHorizontalResizeId), Target::Windows};
        }
    }
    if (HasModuleName(module, L"uiribbonres.dll")) {
        switch (id) {
        case 1005: return {SplitterSlot(kHorizontalResizeId), Target::Windows};
        case 1006: return {SplitterSlot(kVerticalResizeId), Target::Windows};
        }
    }
    if (HasModuleName(module, L"imjptip.dll")) {
        switch (id) {
        case 1: return {SystemSlot(kTextId), Target::Windows};
        case 2: return {SplitterSlot(kHorizontalResizeId), Target::Windows};
        case 3: return {SplitterSlot(kVerticalResizeId), Target::Windows};
        case 4: return {MappingSlot(Role::Horizontal, CursorType::Special), Target::Windows};
        case 5: return {MappingSlot(Role::Vertical, CursorType::Special), Target::Windows};
        }
    }
    if (HasModuleName(module, L"mshtml.dll") ||
        HasModuleName(module, L"edgehtml.dll") ||
        HasModuleName(module, L"webruntimemanager.dll")) {
        switch (id) {
        case 2025: return {SystemSlot(32654), Target::Windows};
        case 9801: return {SystemSlot(kLinkId), Target::Windows};
        case 9803: return {SystemSlot(kTextId), Target::Windows};
        case 9804: return {SplitterSlot(kVerticalResizeId), Target::Windows};
        case 9805: return {SplitterSlot(kHorizontalResizeId), Target::Windows};
        case 9806: return {SystemSlot(32656), Target::Windows};
        case 9807: return {SystemSlot(32655), Target::Windows};
        case 9808: return {SystemSlot(32658), Target::Windows};
        case 9809: return {SystemSlot(32657), Target::Windows};
        case 9810: return {SystemSlot(32662), Target::Windows};
        case 9811: return {SystemSlot(32661), Target::Windows};
        case 9812: return {SystemSlot(32660), Target::Windows};
        case 9813: return {SystemSlot(32659), Target::Windows};
        case 9814: return {SystemSlot(32653), Target::Windows};
        case 9815: return {SystemSlot(32652), Target::Windows};
        case 9816: return {SystemSlot(32654), Target::Windows};
        case 9818: return {SystemSlot(kCrossId), Target::Windows};
        }
    }
    if (HasModuleName(module, L"mshtml.dll")) {
        switch (id) {
        case 2008: return {SystemSlot(kArrowId), Target::Windows};
        }
    }
    if (HasModuleName(module, L"riched20.dll")) {
        switch (id) {
        case 105: return {SystemSlot(kLinkId), Target::Windows};
        case 111: return {OleSlot(1), Target::Windows};
        }
    }
    if (HasModuleName(module, L"riched20.dll") ||
        HasModuleName(module, L"msftedit.dll") ||
        HasModuleName(module, L"winuiedit.dll")) {
        switch (id) {
        case 106: return {MappingSlot(Role::SlantedText, CursorType::VerticalText), common};
        case 107: return {SystemSlot(kArrowId), common};
        case 108: return {SystemSlot(kMoveId), common};
        case 112: return {SystemSlot(32653), common};
        case 113: return {SystemSlot(32652), common};
        case 114: return {SystemSlot(32654), common};
        case 115: return {SystemSlot(32658), common};
        case 116: return {SystemSlot(32660), common};
        case 117: return {SystemSlot(32655), common};
        case 118: return {SystemSlot(32659), common};
        case 119: return {SystemSlot(32662), common};
        case 120: return {SystemSlot(32656), common};
        case 121: return {SystemSlot(32661), common};
        case 122: return {SystemSlot(32657), common};
        case 129: return {SystemSlot(kTextId), common};
        case 130: return {MappingSlot(Role::SlantedText, CursorType::VerticalText, 2), common};
        case 131: return {SplitterSlot(kHorizontalResizeId), common};
        case 132: return {SplitterSlot(kVerticalResizeId), common};
        }
    }
    if (id == 16919 || (id >= 30977 && id <= 31008)) {
        constexpr PCWSTR modules[] = {
            L"mfc40.dll", L"mfc40u.dll", L"mfc42.dll", L"mfc42u.dll",
            L"mfc100.dll", L"mfc100u.dll", L"mfc110.dll", L"mfc110u.dll",
            L"mfc120.dll", L"mfc120u.dll", L"mfc140.dll", L"mfc140u.dll",
        };
        for (auto candidate : modules) {
            if (!HasModuleName(module,candidate)) continue;
            switch (id) {
            case 30977: return {MappingSlot(Role::Help, CursorType::Help), common};
            case 30979: case 30987: return {SystemSlot(kMoveId), common};
            case 30980: return {SplitterSlot(kHorizontalResizeId), common};
            case 30981: return {SplitterSlot(kVerticalResizeId), common};
            case 30982: return {OleSlot(1), common};
            case 30983: return {SystemSlot(kNwseResizeId), common};
            case 30984: return {SystemSlot(kNeswResizeId), common};
            case 30985: return {SystemSlot(kVerticalResizeId), common};
            case 30986: return {SystemSlot(kHorizontalResizeId), common};
            case 16919: return {SystemSlot(kLinkId), common};
            case 30998: return {SystemSlot(32659), common};
            case 30999: return {SystemSlot(32655), common};
            case 31000: return {SystemSlot(32660), common};
            case 31001: return {SystemSlot(32657), common};
            case 31002: return {SystemSlot(32654), common};
            case 31003: return {SystemSlot(32658), common};
            case 31004: return {SystemSlot(32661), common};
            case 31005: return {SystemSlot(32656), common};
            case 31006: return {SystemSlot(32662), common};
            case 31007: return {SystemSlot(32653), common};
            case 31008: return {SystemSlot(32652), common};
            }
        }
    }
    if (HasModuleName(module, L"cryptui.dll")) {
        switch (id) {
        case 104: case 4113: return {SystemSlot(kLinkId), Target::Windows};
        }
    }
    if (HasModuleName(module, L"hhctrl.ocx")) {
        switch (id) {
        case 105: return {SystemSlot(kLinkId), Target::Windows};
        }
    }
    if (HasModuleName(module, L"ieframe.dll")) {
        switch (id) {
        case 642: return {OleSlot(1), Target::Windows};
        }
    }
    if (HasModuleName(module, L"regedit.exe")) {
        switch (id) {
        case 100: return {SplitterSlot(kHorizontalResizeId), Target::Windows};
        }
    }
    if (HasModuleName(module, L"mmc.exe")) {
        switch (id) {
        case 186: return {SystemSlot(kLinkId), Target::Windows};
        }
    }
    if (HasModuleName(module, L"mscorsecR.dll")) {
        switch (id) {
        case 166: return {SystemSlot(kLinkId), Target::Windows};
        }
    }
    if (HasModuleName(module, L"wmploc.dll")) {
        switch (id) {
        case 400: return {SystemSlot(kLinkId), Target::Windows};
        }
    }
    if (HasModuleName(module, L"sysmon.ocx")) {
        switch (id) {
        case 1000: return {SystemSlot(kVerticalResizeId), Target::Windows};
        case 1001: return {SystemSlot(kHorizontalResizeId), Target::Windows};
        case 1002: return {SystemSlot(kNwseResizeId), Target::Windows};
        case 1003: return {SystemSlot(kNeswResizeId), Target::Windows};
        case 1004: return {SystemSlot(kMoveId), Target::Windows};
        }
    }
    if (HasModuleName(module, L"itunesresources.dll")) {
        switch (id) {
        case 1026: return {SplitterSlot(kVerticalResizeId), Target::Other};
        case 1029: return {SplitterSlot(kHorizontalResizeId), Target::Other};
        case 1034: return {SystemSlot(kLinkId), Target::Other};
        }
    }
    if (HasModuleName(module, L"msvbvm60.dll")) {
        switch (id) {
        case 1101: return {OleSlot(1), Target::Other};
        }
    }
    if (!office) return {};
    if (HasModuleName(module, L"excel.exe")) {
        switch (id) {
        case 259: return {MappingSlot(Role::Help, CursorType::Help), Target::Office};
        case 265: return {MappingSlot(Role::Cross, CursorType::Precision), Target::Office};
        case 271: return {OleSlot(1), Target::Office};
        case 276: return {SplitterSlot(kVerticalResizeId), Target::Office};
        case 277: return {SplitterSlot(kHorizontalResizeId), Target::Office};
        case 282: return {SystemSlot(kHorizontalResizeId), Target::Office};
        case 283: return {SystemSlot(kVerticalResizeId), Target::Office};
        case 289: case 338: return {MappingSlot(Role::Pen, CursorType::Pen), Target::Office};
        case 305: return {MappingSlot(Role::Arrow, CursorType::Arrow), Target::Office};
        case 328: return {SystemSlot(kTextId), Target::Office};
        case 344: return {MappingSlot(Role::Pages, CursorType::Pages, 0), Target::Office};
        case 345: return {MappingSlot(Role::Pages, CursorType::Pages, 2), Target::Office};
        case 346: return {MappingSlot(Role::Pages, CursorType::Pages, 3), Target::Office};
        case 347: return {MappingSlot(Role::Pages, CursorType::Pages, 4), Target::Office};
        case 348: return {MappingSlot(Role::Pages, CursorType::Pages, 6), Target::Office};
        case 349: return {MappingSlot(Role::Pages, CursorType::Pages, 7), Target::Office};
        case 350: return {MappingSlot(Role::Pages, CursorType::Pages, 1), Target::Office};
        case 351: return {MappingSlot(Role::Pages, CursorType::Pages, 5), Target::Office};
        }
    }
    if (HasModuleName(module, L"wwlib.dll")) {
        switch (id) {
        case 1080: case 1090: return {MappingSlot(Role::SlantedText, CursorType::VerticalText), Target::Office};
        case 1280: case 1447: return {MappingSlot(Role::Pen, CursorType::Pen), Target::Office};
        case 1370: return {SystemSlot(kTextId), Target::Office};
        case 1423: return {MappingSlot(Role::Arrow, CursorType::Arrow), Target::Office};
        case 1460: return {SelectionSlot(1), Target::Office};
        case 1461: return {MappingSlot(Role::Pages, CursorType::Pages, 6), Target::Office};
        case 1462: return {MappingSlot(Role::Pages, CursorType::Pages, 2), Target::Office};
        }
    }
    if (HasModuleName(module, L"oart.dll")) {
        switch (id) {
        case 2014: return {MappingSlot(Role::Arrow, CursorType::Arrow), Target::Office};
        case 2026: return {OleSlot(1), Target::Office};
        case 2033: return {MappingSlot(Role::Pen, CursorType::Pen), Target::Office};
        case 2038: return {SystemSlot(kTextId), Target::Office};
        case 2057: return {SelectionSlot(0), Target::Office};
        case 2060: case 2067: return {SelectionSlot(1), Target::Office};
        }
    }
    if (HasModuleName(module, L"graph.exe")) {
        switch (id) {
        case 259: return {MappingSlot(Role::Help, CursorType::Help), Target::Office};
        case 261: return {MappingSlot(Role::Cross, CursorType::Precision), Target::Office};
        case 267: return {SystemSlot(kHorizontalResizeId), Target::Office};
        case 268: return {SystemSlot(kVerticalResizeId), Target::Office};
        case 270: return {MappingSlot(Role::Pen, CursorType::Pen), Target::Office};
        case 272: return {MappingSlot(Role::Arrow, CursorType::Arrow), Target::Office};
        case 276: return {SystemSlot(kMoveId), Target::Office};
        }
    }
    if (HasModuleName(module, L"vislib.dll")) {
        switch (id) {
        case 10000: case 10041: return {MappingSlot(Role::Cross, CursorType::Precision), Target::Office};
        case 10002: return {SystemSlot(kMoveId), Target::Office};
        case 10003: return {SystemSlot(kVerticalResizeId), Target::Office};
        case 10004: return {SystemSlot(kHorizontalResizeId), Target::Office};
        case 10005: return {SystemSlot(kNeswResizeId), Target::Office};
        case 10006: return {SystemSlot(kNwseResizeId), Target::Office};
        case 10007: return {MappingSlot(Role::Arrow, CursorType::Arrow), Target::Office};
        case 10008: return {MappingSlot(Role::Pen, CursorType::Pen), Target::Office};
        case 10030: case 10066: return {OleSlot(1), Target::Office};
        case 10036: return {MappingSlot(Role::Horizontal, CursorType::Special), Target::Office};
        case 10042: return {MappingSlot(Role::Help, CursorType::Help), Target::Office};
        case 10047: case 10077: case 10078: return {SplitterSlot(kHorizontalResizeId), Target::Office};
        case 10048: case 10079: return {SplitterSlot(kVerticalResizeId), Target::Office};
        case 10062: return {SystemSlot(kTextId), Target::Office};
        }
    }
    if (HasModuleName(module, L"ppintl.dll")) {
        switch (id) {
        case 3840: return {MappingSlot(Role::Cross, CursorType::Precision), Target::Office};
        case 3850: return {SystemSlot(kMoveId), Target::Office};
        case 3853: return {SystemSlot(kHorizontalResizeId), Target::Office};
        case 3854: return {SystemSlot(kVerticalResizeId), Target::Office};
        case 3855: return {MappingSlot(Role::Arrow, CursorType::Arrow), Target::Office};
        case 3857: return {MappingSlot(Role::Pen, CursorType::Pen), Target::Office};
        case 3865: return {OleSlot(1), Target::Office};
        case 3875: return {SystemSlot(kTextId), Target::Office};
        case 3881: return {SystemSlot(kLinkId), Target::Office};
        case 3899: return {SystemSlot(kHorizontalResizeId), Target::Office};
        }
    }
    if (HasModuleName(module, L"msaccess.exe")) {
        switch (id) {
        case 262: return {MappingSlot(Role::Help, CursorType::Help), Target::Office};
        case 264: return {MappingSlot(Role::Cross, CursorType::Precision), Target::Office};
        case 265: return {MappingSlot(Role::Move, CursorType::Special), Target::Office};
        case 267: return {SplitterSlot(kVerticalResizeId), Target::Office};
        case 268: return {OleSlot(1), Target::Office};
        case 271: return {MappingSlot(Role::Arrow, CursorType::Arrow), Target::Office};
        case 274: return {SystemSlot(kLinkId), Target::Office};
        case 299: return {SystemSlot(kVerticalResizeId), Target::Office};
        case 300: return {SystemSlot(kHorizontalResizeId), Target::Office};
        case 309: return {SystemSlot(kTextId), Target::Office};
        }
    }
    if (HasModuleName(module, L"winproj.exe")) {
        switch (id) {
        case 1: case 3: return {SplitterSlot(kHorizontalResizeId), Target::Office};
        case 2: case 4: return {SplitterSlot(kVerticalResizeId), Target::Office};
        case 1026: return {MappingSlot(Role::Horizontal, CursorType::Special), Target::Office};
        case 1030: case 1045: return {OleSlot(1), Target::Office};
        case 1033: case 1043: return {SystemSlot(kMoveId), Target::Office};
        case 1034: return {SystemSlot(kHorizontalResizeId), Target::Office};
        case 1035: return {SystemSlot(kVerticalResizeId), Target::Office};
        case 1044: return {MappingSlot(Role::Vertical, CursorType::Special), Target::Office};
        case 32000: return {MappingSlot(Role::Help, CursorType::Help), Target::Office};
        case 32007: return {MappingSlot(Role::Cross, CursorType::Precision), Target::Office};
        }
    }
    if (HasModuleName(module, L"onintl.dll")) {
        switch (id) {
        case 1002: return {SystemSlot(32654), Target::Office};
        case 1005: return {MappingSlot(Role::SlantedText, CursorType::VerticalText), Target::Office};
        case 1017: return {MappingSlot(Role::Text, CursorType::VerticalText), Target::Office};
        case 1023: return {SystemSlot(32660), Target::Office};
        case 1024: return {SystemSlot(32659), Target::Office};
        case 1025: return {SystemSlot(32662), Target::Office};
        case 1026: return {SystemSlot(32661), Target::Office};
        }
    }
    if (HasModuleName(module, L"outllibr.common.dll")) {
        switch (id) {
        case 7000: case 7061: return {OleSlot(1), Target::Office};
        case 7043: return {SystemSlot(kMoveId), Target::Office};
        case 7044: return {SystemSlot(kVerticalResizeId), Target::Office};
        case 7049: return {SystemSlot(kHorizontalResizeId), Target::Office};
        case 7098: return {SystemSlot(32652), Target::Office};
        case 7099: return {SystemSlot(32653), Target::Office};
        case 7100: return {SystemSlot(32654), Target::Office};
        }
    }
    if (HasModuleName(module, L"cmax20.dll")) {
        switch (id) {
        case 30000: return {SplitterSlot(kHorizontalResizeId), Target::Office};
        case 30001: return {SplitterSlot(kVerticalResizeId), Target::Office};
        case 30002: return {SystemSlot(kMoveId), Target::Office};
        }
    }
    if (HasModuleName(module, L"accwiz.dll")) {
        switch (id) {
        case 22: return {OleSlot(1), Target::Office};
        }
    }
    if (HasModuleName(module, L"fm20enu.dll")) {
        switch (id) {
        case 2000: return {SplitterSlot(kHorizontalResizeId), Target::Office};
        case 2001: return {SplitterSlot(kVerticalResizeId), Target::Office};
        }
    }
    if (HasModuleName(module, L"mapir.dll")) {
        switch (id) {
        case 29854: return {SplitterSlot(kHorizontalResizeId), Target::Office};
        }
    }
    if (HasModuleName(module, L"meres.dll")) {
        switch (id) {
        case 5265: case 18707: return {SplitterSlot(kHorizontalResizeId), Target::Office};
        case 8224: return {OleSlot(1), Target::Office};
        }
    }
    if (HasModuleName(module, L"msqry32.exe")) {
        switch (id) {
        case 268: return {OleSlot(1), Target::Office};
        case 271: return {MappingSlot(Role::Arrow, CursorType::Arrow), Target::Office};
        }
    }
    if (HasModuleName(module, L"orgchart.exe")) {
        switch (id) {
        case 1010: return {SystemSlot(kMoveId), Target::Office};
        }
    }
    if (HasModuleName(module, L"stslist.dll")) {
        switch (id) {
        case 266: return {OleSlot(1), Target::Office};
        }
    }
    if (HasModuleName(module, L"vbe7.dll")) {
        switch (id) {
        case 6: return {SystemSlot(kLinkId), Target::Office};
        }
    }
    return {};
}

CursorMatch ClassifyCursor(HCURSOR cursor, bool office, WORD& resourceId, bool forRules) {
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
    CursorResource resourceOwner;
    if (!resourceOwner.Resolve(info, cursor)) return {};
    const auto identity = ReadIdentity(resourceOwner.module());
    const auto owner = ComponentName(resourceOwner.name(info), identity);
    // Exact component roles have their own evidence even when common Office
    // libraries have not loaded. This does not change the host's OLE context.
    const bool ownOffice = identity.Office();
    const bool component = OfficeResourceModule(owner) || HasModuleName(owner, L"GrooveIntlResource.dll");
    const bool officeRules = ownOffice || (office && !component);
    resourceId = info.wResID;
    if (ownOffice && resourceId == 21 && HasModuleName(owner, L"GrooveIntlResource.dll"))
        return {kUnknownSlot, Target::Office};
    if (ownOffice && resourceId >= 272 && resourceId <= 275 && HasModuleName(owner, L"excel.exe")) {
        const auto role = SheetRole(resourceOwner.module(), resourceId);
        return role ? ActionResource(owner, *role, true) : CursorMatch{kUnknownSlot, Target::Office};
    }
    if (IsNamedNoDrop(info, officeRules, owner)) return {OleSlot(1), Target::Office};
    const auto action = ActionResource(owner, resourceId, officeRules);
    if (action.slot != kUnknownSlot) return action;
    const auto pointer = PointerResource(owner,resourceId,officeRules);
    if (pointer.slot != kUnknownSlot) return pointer;
    // A scheme file can erase the USER32 name. Compare only the system handle.
    if (!resourceId && cursor == LoadCursorW(nullptr, MAKEINTRESOURCEW(32663)))
        return {MappingSlot(Role::Indicator, CursorType::Disc), Target::Windows};
    if (HasModuleName(owner, L"USER32") ||
        HasModuleName(owner, L"user32.dll")) {
        // Native move and resize handles already use the active Windows scheme.
        return info.wResID >= kFirstAutoscrollId && info.wResID <= kLastAutoscrollId
            ? CursorMatch{SystemSlot(info.wResID), office ? Target::Office : Target::Windows}
            : CursorMatch{kUnknownSlot, Target::Windows};
    }
    if (HasModuleName(owner, L"ole32.dll")) {
        return {OleSlot(info.wResID), office ? Target::Office : Target::Windows};
    }
    if (HasModuleName(owner, L"comctl32.dll")) {
        if (info.wResID == 104 || info.wResID == 105) {
            return {OleSlot(info.wResID == 104 ? 3 : 2), Target::Windows};
        }
        return {ResourceSlot(info.wResID, kCommonControlsResources),
                office ? Target::Office : Target::Windows};
    }
    if (HasModuleName(owner, L"mshtml.dll") || HasModuleName(owner, L"edgehtml.dll")) {
        return {info.wResID == 9819 ? OleSlot(3) : info.wResID == 9820 ? OleSlot(4) : kUnknownSlot,
                Target::Windows};
    }
    if (officeRules) {
        const auto drag = OfficeDragSlot(owner, info.wResID);
        if (drag != kUnknownSlot) return {drag, Target::Office};
    }
    const auto vcl = VclResource(info, resourceOwner.module());
    if (vcl.target == Target::Vcl) return vcl;
    const bool named = *owner;
    std::optional<Target> browser;
    if (identity.Gecko()) browser = Target::Gecko;
    const auto engine = [&] {
        if (!browser) browser = WebEngine(resourceOwner.module(), office);
        return *browser;
    };
    const auto fallback = [&]() -> CursorMatch {
        if (ownOffice) return {kUnknownSlot, Target::Office};
        // Only explicit rules can use the source of an otherwise unmatched
        // cursor. Keep evidence already obtained for a web candidate.
        if (forRules && named && !browser && !HasVclResources(resourceOwner.module(),
                WORD(VclOrdinal::SqlWait), L"", kUnknownSlot)) {
            engine();
        }
        return {kUnknownSlot, browser.value_or(Target::Other)};
    };
    const bool qtCandidate = !named && bitmaps.hbmColor &&
        (info.xHotspot == 11 || info.xHotspot == 16 || info.xHotspot == 22);
    const bool winForms = !named &&
        (GetModuleHandleW(L"clr.dll") || GetModuleHandleW(L"coreclr.dll"));
    if (!named && !office && !qtCandidate && !winForms) {
        return {};
    }

    const auto findSlot = [&](const CursorImage& image) -> CursorMatch {
        if (named && !ownOffice) {
            const auto drag = WebDragSlot(image);
            const auto role = drag != kUnknownSlot ? drag : FindFingerprintSlot(image, kChromiumCursors);
            const auto hand = BrowserHand(image);
            if (role != kUnknownSlot || hand != WebHand::None) {
                const auto target = engine();
                if (target == Target::Gecko || target == Target::Chromium) {
                    if ((target == Target::Gecko && hand == WebHand::GeckoGrabbing) ||
                        (target == Target::Chromium && hand == WebHand::Grabbing))
                        return {kUnknownSlot, target, Gesture::Drag};
                    return {role, target};
                }
            }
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
        if (officeRules && OfficeShapeCandidate(owner, info.wResID)) {
            const auto slot = FindFingerprintSlot(image, kOfficeResizeCursors);
            const auto found = slot != kUnknownSlot ? slot : FindOfficeSlot(MakeShape(image));
            if (found != kUnknownSlot) return {found, Target::Office};
        }
        return fallback();
    };
    const auto image = ReadCursorBitmaps(cursor, bitmaps, false, kShapeSize * 2);
    if (image) {
        const auto match = findSlot(*image);
        if (match.slot != kUnknownSlot || match.gesture == Gesture::Drag ||
            (!office && image->width == kShapeSize && image->height == kShapeSize)) {
            return match;
        }
    }

    // A DPI-specific copy can differ from the original resource's 32px raster.
    PCWSTR name = info.wResID ? MAKEINTRESOURCEW(info.wResID) : info.szResName;
    if (!resourceOwner.module() || (!info.wResID && !*name)) return fallback();
    const auto resource = LoadResourceImage(resourceOwner.module(), name);
    return resource ? findSlot(*resource) : fallback();
}

CursorMatch ReadResourceSlot(HCURSOR cursor, bool office, bool forRules = false) {
    WORD id = 0;
    auto match = ClassifyCursor(cursor, office, id, forRules);
    match.original = cursor;
    match.resourceId = id;
    return match;
}

CursorMatch IdentifyCursor(HCURSOR cursor, bool forRules = false) {
    if (!cursor) {
        return {};
    }

    struct Lookup {
        CursorMatch match;
        bool office = false;
        bool forRules = false;
        ULONGLONG nextProbe = 0;
    };
    // A short MRU list keeps the same 32 slots and has no collision cases.
    // CursorMatch already carries its input handle. Hits do not renew the
    // deadline, so a recycled value cannot stay classified indefinitely.
    thread_local std::array<Lookup, 32> entries;
    const bool office = ObserveOffice();
    const auto now = GetTickCount64();
    auto entry = entries.begin();
    for (; entry != entries.end() && entry->match.original; ++entry) {
        if (entry->match.original == cursor) break;
    }
    if (entry == entries.end() || entry->match.original != cursor ||
        entry->office != office || (forRules && !entry->forRules) || now >= entry->nextProbe) {
        const auto match = ReadResourceSlot(cursor, office, forRules);
        if (entry == entries.end()) --entry;
        *entry = {match, office, forRules, now + kCursorSourceProbeIntervalMs};
    }
    if (entry != entries.begin()) {
        const auto newest = *entry;
        std::move_backward(entries.begin(), entry, entry + 1);
        entries.front() = newest;
    }
    return entries.front().match;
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
    auto icon = WindhawkUtils::StringSetting::make(L"indicators.parameters.color.icon");
    auto background = WindhawkUtils::StringSetting::make(L"indicators.parameters.color.background");
    auto outline = WindhawkUtils::StringSetting::make(L"indicators.parameters.color.outline");
    return {Wh_GetIntSetting(L"indicators.parameters.backplate")
                ? IndicatorShape::Circle : IndicatorShape::None,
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
    if (!image.colorHasAlpha) return std::nullopt;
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

double RoundBox(double x, double y, double w, double h, double radius) {
    const double u = std::abs(x)-w+radius, v = std::abs(y)-h+radius;
    if (u <= 0 || v <= 0) return std::max(u,v)-radius;
    return std::sqrt(u*u+v*v)-radius;
}

double Segment(double x, double y, double a, double b, double c, double d) {
    const double u = c-a, v = d-b;
    x -= a;
    y -= b;
    const double t = std::clamp((x*u+y*v)/(u*u+v*v), 0., 1.);
    return std::hypot(x-t*u, y-t*v);
}

struct RotationGlyph {
    static constexpr double tipX = 4.75, tipY = -1, center = (tipX-tipY)*.5;
    const double radius = center*std::sqrt(2.);
    double endX = 0, endY = 0;

    static double Head(double x, double y) {
        const double u = tipX-x, v = tipY-y;
        const double a = std::max(u,v);
        return std::hypot(std::min(u,v), a < 0 ? a : std::max(0., a-2.5));
    }

    explicit RotationGlyph(double stroke) {
        // Find the circular endpoint with a 1.6-unit gap to the arrowhead.
        double lo = 0, hi = 1.5707963267948966;
        for (int i = 0; i < 40; ++i) {
            const double angle = (lo+hi)*.5;
            endX = radius*std::cos(angle);
            endY = radius*std::sin(angle);
            if (Head(endX,endY)-2*stroke < 1.6) lo = angle;
            else hi = angle;
        }
    }

    double Distance(double x, double y, bool active) const {
        auto tip = [](double u, double v) {
            return std::min(Head(u,v), Segment(u,v,center,-center,tipX,tipY));
        };
        double d = tip(x,y);
        if (active) d = std::min(d, tip(-x,-y));
        if (active && x < 0) { x = -x; y = -y; }
        const bool gap = x >= 0 && x+y > 0 && y*endX < x*endY;
        return std::min(d, gap ? std::min(std::hypot(x-endX,y-endY), std::hypot(x-center,y+center))
                               : std::abs(std::hypot(x,y)-radius));
    }
};

double HelpGlyph(double x, double y, double s) {
    constexpr double q = .7071067811865475, r = 2.5;
    const double end = 5-1.2-2*s;
    // At intermediate scales rounding can consume the whole straight stem.
    // Shorten the fillet just enough to retain the 1.2-unit gap above the dot.
    const double fillet = std::clamp(end/(1/q-1)-r, 0., 1.);
    const double start = std::min(end, (r+fillet)*(1/q-1));
    double d = std::min(std::hypot(x,y-5), std::hypot(x,y-std::clamp(y,start,end)));
    const double b = y+r;
    if (b <= 0 || (x >= 0 && b <= x)) {
        d = std::min(d, std::abs(std::hypot(x,b)-r));
    } else {
        d = std::min(d, std::hypot(x+r,b));
    }
    d = std::min(d, Segment(x,y,r*q,r*q-r,fillet*(1-q),start-fillet*q));
    if (x <= fillet && y <= start && x-fillet <= y-start)
        d = std::min(d, std::abs(std::hypot(x-fillet,y-start)-fillet));
    return d-s;
}

double SheetGlyph(double x, double y, double stroke, bool group, bool copy) {
    constexpr double slope = 5./6.5;
    x = std::abs(x);
    auto diamond = [x](double y) {
        y = std::abs(y);
        const double d = Segment(x,y,0,5,6.5,0);
        return y+slope*x > 5 ? d : -d;
    };
    const double front = group ? y+2 : y;
    double d = diamond(front);
    if (group) {
        const double gap = 1.65-(slope*x+front-5)/std::sqrt(1+slope*slope);
        d = std::min(d, std::max(diamond(y-2),gap));
    }
    if (!copy) return d;
    const double a = std::abs(front);
    return std::max(d, -RoundBox(std::max(x,a),std::min(x,a),3,stroke,stroke));
}

// Signed distances in the 16-unit glyph grid. End caps are half the actual
// rounded stroke width. Neither the grid nor the stroke depends on the plate.
double IndicatorGlyph(CursorType action, double x, double y, double stroke) {
    const double a = std::abs(x), b = std::abs(y);
    switch (action) {
    case CursorType::Sheet: case CursorType::SheetGroup:
    case CursorType::SheetCopy: case CursorType::SheetGroupCopy:
        return SheetGlyph(x,y,stroke,action == CursorType::SheetGroup || action == CursorType::SheetGroupCopy,
                          action == CursorType::SheetCopy || action == CursorType::SheetGroupCopy);
    case CursorType::Brush: {
        const double u = std::abs(x+y)*.7071067811865475, v = (y-x)*.7071067811865475;
        const double bar = -.25-stroke, bristles = v-.95-1.5*stroke;
        return std::min({Segment(u,v,0,-5.5+stroke,0,bar)-stroke,
                         RoundBox(u,v-bar,3,stroke,v < bar ? stroke : 0),
                         RoundBox(u,bristles,3,1.5*stroke,bristles > 0 ? stroke : 0)});
    }
    case CursorType::Menu: return RoundBox(x,std::min(b,std::abs(b-2*stroke-1.2)),4,stroke,stroke);
    case CursorType::HandHelp: return HelpGlyph(x,y,stroke);
    case CursorType::HandBlocked:
        return std::min(std::abs(std::hypot(x,y)-5), Segment(x,y,-3.54,-3.54,3.54,3.54))-1;
    case CursorType::Disc: return std::abs(std::hypot(x,y)-3.5)-2;
    case CursorType::Anchor:
        return std::min({std::abs(std::hypot(x,y+3)-(1+stroke))-stroke,
                         RoundBox(x,y-1.5,stroke,3.5,0), Segment(a,y,0,5,4,2)-stroke});
    default: break;
    }
    const double corner = std::min(.8, stroke);
    if (action == CursorType::DragCopy) {
        return RoundBox(std::max(std::abs(x),std::abs(y)),
                        std::min(std::abs(x),std::abs(y)), 5, stroke, stroke);
    }
    if (action == CursorType::DragLink) {
        return std::min({Segment(x,y,3,-3,-3.18,3.18)-stroke,
                         RoundBox(x-.5,y+3,3.5,stroke,x<.5 ? stroke : corner),
                         RoundBox(x-3,y+.5,stroke,3.5,y>-.5 ? stroke : corner)});
    }
    return std::min(RoundBox(x+.48,y,4.52,stroke,x<0 ? stroke : corner),
                    Segment(x,std::abs(y),3.74,0,.06,3.68)-stroke);
}

struct Badge {
    int size;
    std::vector<uint32_t> pixels;
};

Badge RasterBadge(int grid, CursorType action, const IndicatorStyle& style,
                  Role role = Role::Indicator) {
    const bool plate = style.shape == IndicatorShape::Circle;
    // Keep the glyph on the same pixel grid in both modes. The 27-unit
    // circle at grid 24 has two half-covered edges on a 28-pixel canvas.
    const int size = grid + (plate ? 2*int(std::ceil(grid/16.)) : 0);
    Badge badge{size, std::vector<uint32_t>(size*size)};
    const double scale = 16. / grid;
    const double stroke = std::round(grid / 8.) * .5 * scale;
    std::optional<RotationGlyph> rotation;
    if (action == CursorType::Rotate) rotation.emplace(stroke);
    constexpr int samples = 4, total = samples*samples;
    for (int v = 0; v < size; ++v) {
        for (int u = 0; u < size; ++u) {
            unsigned r = 0, g = 0, b = 0, coverage = 0;
            for (int j = 0; j < samples; ++j) {
                for (int i = 0; i < samples; ++i) {
                    const double x = (u+(i+.5)/samples-size*.5)*scale;
                    const double y = (v+(j+.5)/samples-size*.5)*scale;
                    const double d = rotation
                        ? rotation->Distance(x,y,role == Role::RotateActive)-stroke
                        : IndicatorGlyph(action,x,y,stroke);
                    uint32_t color = style.icon;
                    if (d > 0) {
                        if (!plate) {
                            // Leave the optical disc's 3-unit aperture open.
                            if (d > .8 || (action == CursorType::Disc && std::hypot(x,y) < 1.5))
                                continue;
                            color = style.border;
                        } else {
                            const double edge = std::hypot(x,y)-9;
                            if (edge > 0) continue;
                            color = edge <= -.5 ? style.background : style.border;
                        }
                    }
                    r += (color >> 16) & 255;
                    g += (color >> 8) & 255;
                    b += color & 255;
                    ++coverage;
                }
            }
            if (coverage) {
                badge.pixels[v*size+u] = ((coverage*255+total/2)/total << 24) |
                    (r/coverage << 16) | (g/coverage << 8) | (b/coverage);
            }
        }
    }
    return badge;
}

enum class BaseLayout { Arrow, Hand, Centered };

BaseLayout LayoutFor(Role role) {
    if (role == Role::Indicator) return BaseLayout::Arrow;
    if (role == Role::HelpHand || role == Role::BlockedHand) return BaseLayout::Hand;
    return BaseLayout::Centered;
}
struct Span {
    int left = 10000, right = -10000;
    void include(int x) {
        left = std::min(left, x);
        right = std::max(right, x);
    }
};
struct Footprint {
    explicit Footprint(int size = 0) : rows(size), painted(size) {}
    std::vector<Span> rows, painted;
    Span x, y;  // All painted samples, including the soft edges below alpha 96.
};

void AddContour(Footprint& footprint, const Badge& badge) {
    for (int y = 0; y < badge.size; ++y) {
        for (int x = 0; x < badge.size; ++x) {
            const auto alpha = badge.pixels[y*badge.size+x] >> 24;
            if (alpha >= 96) footprint.rows[y].include(x);
            if (alpha) {
                footprint.painted[y].include(x);
                footprint.x.include(x);
                footprint.y.include(y);
            }
        }
    }
}

// Accessed under the replacement lock. Cache only row extents, independent
// of theme colors, modifiers, the active source and its transparency.
const Footprint& DragContour(int grid) {
    static std::array<Footprint, kMaxSourceSize/2+1> contours;
    auto& rows = contours[grid];
    if (rows.rows.empty()) {
        Footprint combined(grid);
        for (auto type : {CursorType::DragCopy, CursorType::DragMove, CursorType::DragLink})
            AddContour(combined, RasterBadge(grid, type, {}));
        rows = std::move(combined);
    }
    return rows;
}

struct BadgePosition { int x, y; }; // top left relative to the click
std::optional<BadgePosition> LocateIndicator(const CursorSource& source, BaseLayout layout,
                                             const Footprint& contour, double scale) {
    constexpr int origin = kMaxSourceSize;
    std::array<Span, 2*origin> rows;
    Span horizontal, vertical;
    for (const auto& frame : source.frames) {
        const auto& im = frame.image;
        if (im.width > origin || im.height > origin ||
            unsigned(im.hotX) >= unsigned(im.width) || unsigned(im.hotY) >= unsigned(im.height) ||
            im.color.size() != size_t(im.width)*im.height || im.mask.size() < im.color.size())
            return std::nullopt;
        for (int y = 0; y < im.height; ++y) {
            for (int x = 0; x < im.width; ++x) {
                const int i = y*im.width+x;
                if (im.colorHasAlpha ? im.color[i] >> 24 < 96 :
                    (im.mask[i] & 0xffffff) && !(im.color[i] & 0xffffff)) continue;
                horizontal.include(x-im.hotX);
                vertical.include(y-im.hotY);
                rows[origin+y-im.hotY].include(x-im.hotX);
            }
        }
    }
    if (vertical.left > vertical.right) return std::nullopt;
    const bool mirror = layout != BaseLayout::Centered && horizontal.left+horizontal.right < 0;
    const int size = int(contour.rows.size());
    const double cx = (horizontal.left+horizontal.right)*.5*(mirror ? -1 : 1);
    const double cy = (vertical.left+vertical.right)*.5;
    const double half = (size-1)*.5;
    const double gap = 1.5*scale;
    const int radius = int(std::ceil(3*scale));
    // Rightmost allowed obstacle in each row, dilated by the Euclidean gap.
    // The hand protects the fingertip; only the palm may overlap the badge.
    std::vector<int> edge(2*(origin+radius+size), -10000);
    const int offset = int(edge.size()/2);
    for (int row = vertical.left; row <= vertical.right; ++row) {
        const auto& span = rows[origin+row];
        if (span.left > span.right || (layout == BaseLayout::Hand && row > cy)) continue;
        const int right = mirror ? -span.left : span.right;
        for (int dy = 0; dy <= int(std::ceil(gap)); ++dy) {
            const double y = std::max(0, dy-1);
            const int x = right+1+int(std::ceil(std::sqrt(gap*gap-y*y)));
            for (int sign : {-1,1}) {
                auto& limit = edge[offset+row+sign*dy];
                limit = std::max(limit, x);
            }
        }
    }
    // Intersect the usable canvas in hotspot coordinates across all frames.
    int minX = -origin, maxX = origin, minY = -origin, maxY = origin;
    for (const auto& frame : source.frames) {
        const auto& im = frame.image;
        minX = std::max(minX, -im.hotX-contour.x.left);
        maxX = std::min(maxX, im.width-1-im.hotX-contour.x.right);
        minY = std::max(minY, -im.hotY-contour.y.left);
        maxY = std::min(maxY, im.height-1-im.hotY-contour.y.right);
    }
    if (mirror) {
        std::swap(minX, maxX);
        minX = 1-size-minX;
        maxX = 1-size-maxX;
    }
    BadgePosition best{};
    double score = 1e12;
    const int end = std::max(vertical.right+int(std::ceil(gap)), radius)+1;
    const int start = int(std::ceil(cy-half));
    for (int y = std::min(start, minY); y <= end; ++y) {
        const double dy = y+half-cy;
        int x = int(std::ceil(cx-half));
        if (layout == BaseLayout::Hand)
            x = std::max(x, int(std::round(std::max(horizontal.right,-horizontal.left)-half)));
        for (int i = 0; i < size; ++i) {
            // Protect the click even from a faint antialiased fringe.
            const auto& ink = contour.painted[i];
            if (std::abs(y+i) <= radius && ink.left <= ink.right) {
                const int first = mirror ? size-1-ink.right : ink.left;
                const int safe = 1+int(std::sqrt(radius*radius-(y+i)*(y+i)));
                x = std::max(x, safe-first);
            }
            if (contour.rows[i].left > contour.rows[i].right) continue;
            const int first = mirror ? size-1-contour.rows[i].right : contour.rows[i].left;
            x = std::max(x, edge[offset+y+i]-first);
        }
        const bool fits = y >= minY && y <= maxY && std::max(x,minX) <= maxX;
        // Use the upper side only if the lower side would need extra space.
        if (y < start && !fits) continue;
        const int preferred = int(std::round(cx+dy-half));
        x = fits ? std::clamp(preferred, std::max(x,minX), maxX) : std::max(x,preferred);
        const double dx = x+half-cx;
        const double cost = (!fits ? 1e9 : y < start ? 1e8 : 0) + dx*dx + dy*dy + 2*(dx-dy)*(dx-dy);
        if (cost < score) {
            best = {mirror ? 1-size-x : x, y};
            score = cost;
        }
    }
    return best;
}

void PaintBadge(CursorImage& out, const Badge& badge, BadgePosition pos) {
    for (int y = 0; y < badge.size; ++y) {
        for (int x = 0; x < badge.size; ++x) {
            const auto pixel = badge.pixels[y*badge.size+x];
            const auto a = pixel >> 24;
            if (!a) continue;
            const int i = (pos.y+out.hotY+y)*out.width+pos.x+out.hotX+x;
            if (!out.colorHasAlpha) {
                if (a < 128) continue;
                out.color[i] = pixel & 0xffffff;
            } else {
                const auto old = out.color[i];
                const auto remaining = (255-a)*(old >> 24);
                const auto alpha = a*255 + remaining;
                const auto channel = [&](int shift) {
                    return ((a*255*((pixel >> shift)&255) + remaining*((old >> shift)&255)
                             + alpha/2) / alpha) << shift;
                };
                out.color[i] = ((alpha+127)/255 << 24) | channel(16) | channel(8) | channel(0);
            }
            out.mask[i] = 0;
        }
    }
}

CursorSource ComposeIndicator(const CursorSource& source, CursorType action, BaseLayout layout) {
    if (source.frames.empty()) return {};
    const auto& first = source.frames.front().image;
    const int grid = (std::min(first.width, first.height)+1)/2;
    if (grid < 8 || grid > kMaxSourceSize/2) return {};
    const auto badge = RasterBadge(grid, action, source.indicator);
    const bool shared = layout == BaseLayout::Arrow && source.indicator.shape == IndicatorShape::None &&
        (action == CursorType::DragCopy || action == CursorType::DragMove || action == CursorType::DragLink);
    Footprint rows(badge.size);
    // Ctrl only cuts a plus out of the front sheet. Measure the solid
    // silhouette in both modes, including the antialiased outer border.
    if (action == CursorType::SheetCopy || action == CursorType::SheetGroupCopy) {
        AddContour(rows, RasterBadge(grid, action == CursorType::SheetCopy ? CursorType::Sheet
                                       : CursorType::SheetGroup, source.indicator));
    } else if (!shared) {
        AddContour(rows, badge);
    }
    const auto& bounds = shared ? DragContour(grid) : rows;
    const auto pos = LocateIndicator(source, layout, bounds, grid/16.);
    if (!pos) return {};

    // Pad only where needed. The click and each frame's artwork move together.
    CursorSource result;
    size_t pixels = 0;
    for (const auto& frame : source.frames) {
        const auto& base = frame.image;
        const int dx = std::max(0, -base.hotX-pos->x-bounds.x.left);
        const int dy = std::max(0, -base.hotY-pos->y-bounds.y.left);
        CursorImage out;
        out.width = dx+std::max(base.width, base.hotX+pos->x+bounds.x.right+1);
        out.height = dy+std::max(base.height, base.hotY+pos->y+bounds.y.right+1);
        const int limit = source.frames.size() > 1 ? 256 : kMaxSourceSize;
        pixels += size_t(out.width)*out.height;
        if (out.width > limit || out.height > limit || pixels > kMaxReplacementPixels) return {};
        out.hotX = base.hotX+dx;
        out.hotY = base.hotY+dy;
        out.colorHasAlpha = base.colorHasAlpha;
        out.mask.assign(out.width*out.height, 0xffffff);
        out.color.resize(out.mask.size());
        for (int y = 0; y < base.height; ++y) {
            const int at = (y+dy)*out.width+dx;
            std::copy_n(base.color.begin()+y*base.width, base.width, out.color.begin()+at);
            std::copy_n(base.mask.begin()+y*base.width, base.width, out.mask.begin()+at);
        }
        PaintBadge(out, badge, *pos);
        result.frames.push_back({std::move(out), frame.duration});
    }
    return result;
}

// Keep the insertion point fixed while shearing the I-beam by one pixel
// per five rows. Move complete rows, including both planes of XOR cursors.
CursorImage SlantText(const CursorImage& image, unsigned turns) {
    auto offset = [&](int y) { return int(std::round((image.hotY-y)*.2)); };
    const int left = -offset(image.height-1);
    CursorImage out{image.width+left+offset(0),image.height,image.hotX+left,image.hotY};
    const int plane = out.width*out.height;
    const bool mono = image.color.empty();
    out.mask.assign(plane,0xffffff);
    if (mono) out.mask.resize(plane*2);
    else out.color.resize(plane);
    out.colorHasAlpha = image.colorHasAlpha;
    for (int y = 0; y < image.height; ++y) {
        const int src = y*image.width, dst = y*out.width+left+offset(y);
        std::copy_n(image.mask.begin()+src,image.width,out.mask.begin()+dst);
        if (mono)
            std::copy_n(image.mask.begin()+src+image.width*image.height,image.width,out.mask.begin()+dst+plane);
        else
            std::copy_n(image.color.begin()+src,image.width,out.color.begin()+dst);
    }
    return turns ? Rotate(out,turns,false) : std::move(out);
}

CursorImage PageArrows(const CursorImage& src, unsigned direction) {
    const int n = std::min(src.width,src.height);
    if (n < 16) return {};
    const bool invert = src.smoothPixels.empty();
    const bool mono = src.color.empty();
    const int plane = src.width*src.height;
    Span xs, ys;
    for (int i = 0; i < plane; ++i) {
        if (invert ? (src.mask[i] & 0xffffff) && !((mono ? src.mask[plane+i] : src.color[i]) & 0xffffff)
                   : (src.smoothPixels[i] >> 24) < 96) continue;
        xs.include(i%src.width);
        ys.include(i/src.width);
    }
    if (xs.left > xs.right) return {};
    const double cx = (xs.left+xs.right)*.5, cy = (ys.left+ys.right)*.5;
    const double scale = n/32., height = ys.right-ys.left+1, width = xs.right-xs.left+1;
    const double angle = (direction%4)*.7853981633974483;
    const double dx = std::cos(angle), dy = std::sin(angle);
    const double gap = 4*scale;
    // D: retain short arrows, reduce long ones to 12 units. Also fit wide
    // custom schemes on the diagonal instead of clipping their shoulders.
    const double extent = std::max(std::abs(dx),std::abs(dy));
    const double across = std::min(std::abs(dx),std::abs(dy));
    const double room = n*.5-std::max(1.,scale)-gap*.5*extent;
    const double fit = std::min(room/(extent*height+across*width*.5),
        (room+gap*.5*(extent-across))/(across*height+extent*width*.5));
    const double factor = std::min(fit, height <= 13*scale ? 1. : 12*scale/height);
    const double length = height*factor;
    const double d = (length+gap)*.5;
    const bool exact = direction%2 == 0 && factor == 1.;
    CursorImage out{n,n,n/2,n/2};
    out.colorHasAlpha = !invert;
    out.color.resize(n*n);
    out.mask.assign(n*n,0xffffff);
    for (int i = 0; i < n*n; ++i) {
        const double x = i%n+.5-n*.5, y = i/n+.5-n*.5;
        const double u = x*dx+y*dy, v = -x*dy+y*dx;
        const double sign = (u < 0 ? -1. : 1.)*(direction >= 4 ? -1. : 1.);
        const double sx = cx-sign*v/factor;
        const double sy = cy+sign*(u-(u < 0 ? -d : d))/factor;
        if (std::abs(u) > length+gap*.5+scale || std::abs(u) < gap*.5-.5) continue;
        if (exact || invert) {
            const int ix = int(std::floor(sx+.5+sign*.00001)), iy = int(std::floor(sy+.50001));
            if (ix < 0 || iy < 0 || ix >= src.width || iy >= src.height) continue;
            const int j = iy*src.width+ix;
            if (invert) {
                out.mask[i] = src.mask[j];
                out.color[i] = (mono ? src.mask[plane+j] : src.color[j]) & 0xffffff;
                continue;
            }
            out.color[i] = src.smoothPixels[j];
        } else {
            out.color[i] = SampleSmooth(src,sx,sy,-sign*dy/factor,sign*dx/factor);
        }
        if (out.color[i] >> 24) out.mask[i] = 0;
    }
    return out;
}

HCURSOR MakeReplacement(const CursorSource& source, const CursorMapping& mapping, bool smooth) {
    if (mapping.role == Role::SlantedText || mapping.role == Role::Pages) {
        CursorSource result;
        size_t pixels = 0;
        for (const auto& frame : source.frames) {
            const auto& im = frame.image;
            if (unsigned(im.hotX) >= unsigned(im.width) || unsigned(im.hotY) >= unsigned(im.height))
                return nullptr;
            auto out = mapping.role == Role::Pages ? PageArrows(im,mapping.eighthTurns)
                                                   : SlantText(im,mapping.eighthTurns);
            const int limit = source.frames.size() == 1 ? kMaxSourceSize : 256;
            pixels += size_t(out.width)*out.height;
            if (out.width <= 0 || out.height <= 0 || out.width > limit || out.height > limit ||
                pixels > kMaxReplacementPixels) return nullptr;
            result.frames.push_back({std::move(out),frame.duration});
        }
        return MakeCursorSequence(result, [](const CursorImage& im) -> const CursorImage& { return im; });
    }
    if (IsStandaloneRotation(mapping.role)) {
        if (source.frames.empty()) return nullptr;
        const auto& arrow = source.frames.front().image;
        const int grid = int(std::round(.75*std::min(arrow.width,arrow.height)));
        if (grid < 12) return nullptr;
        auto badge = RasterBadge(grid, mapping.type, source.indicator, mapping.role);
        CursorImage out{badge.size, badge.size, badge.size/2, badge.size/2};
        out.color = std::move(badge.pixels);
        out.colorHasAlpha = true;
        out.mask.reserve(out.color.size());
        for (auto pixel : out.color) out.mask.push_back(pixel >> 24 ? 0 : 0xffffff);
        return MakeCursor(out);
    }
    if (IsComposite(mapping.role)) {
        auto rendered = ComposeIndicator(source, mapping.type, LayoutFor(mapping.role));
        return MakeCursorSequence(rendered, [](const CursorImage& image) -> const CursorImage& {
            return image;
        });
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
                              DWORD steps, GetCursorFrameInfoFn frameInfo,
                              size_t maxPixels = kMaxInputAnimationPixels) {
    CursorSource source;
    if (firstFrame && steps > 1) {
        size_t pixels = 0;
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
            source.frames.push_back({std::move(*image), rate, frame});
        }
        if (source.frames.size() != steps) {
            source.frames.clear();
        }
    } else if (auto image = ReadCursor(cursor, prepareSmoothing)) {
        source.frames.push_back({std::move(*image), 0});
    }
    return source;
}

std::optional<CursorImage> CleanResource(HCURSOR input, PCWSTR expectedModule, WORD id) {
    ICONINFOEXW info{sizeof(info)};
    if (!input || !GetIconInfoExW(input, &info)) return std::nullopt;
    IconBitmaps bits;
    bits.hbmMask = info.hbmMask;
    bits.hbmColor = info.hbmColor;
    BITMAP mask{};
    CursorResource owner;
    if (!owner.Resolve(info, input)) return std::nullopt;
    const auto identity = ReadIdentity(owner.module());
    if (!identity.Office() || !HasModuleName(ComponentName(owner.name(info), identity), expectedModule) ||
        !GetObjectW(bits.hbmMask, sizeof(mask), &mask)) return std::nullopt;
    const int width = mask.bmWidth, height = mask.bmHeight / (bits.hbmColor ? 1 : 2);
    if (width <= 0 || height <= 0 || width > kMaxSourceSize || height > kMaxSourceSize) return std::nullopt;
    if (!owner.module()) return std::nullopt;
    const auto cursor = static_cast<HCURSOR>(LoadImageW(owner.module(), MAKEINTRESOURCEW(id),
                                                       IMAGE_CURSOR, width, height, 0));
    if (!cursor) return std::nullopt;
    struct Release { HCURSOR h; ~Release() { DestroyCursor(h); } } release{cursor};
    return ReadCursor(cursor, false);
}

std::array<HCURSOR, kRoleCount> g_compositeInputs{};

void PrepareIndicatorBase(CursorImage& image) {
    if (image.colorHasAlpha) return;
    auto pixels = MaskToAlphaPixels(image);
    if (!pixels.empty()) {
        image.color = std::move(pixels);
        image.colorHasAlpha = true;
    } else if (image.color.empty()) {
        image.color.assign(image.mask.begin() + image.mask.size()/2, image.mask.end());
        for (auto& pixel : image.color) pixel &= 0xFFFFFF;
    }
    image.mask.resize(image.color.size());
}

IndicatorStyle IndicatorForRole(Role role, const CursorImage& base) {
    if (role == Role::WordCopy || role == Role::CellBrush || role == Role::TextBrush) {
        // The palette donor is independent of the base and its animation budget.
        const auto arrow = LoadCursorW(nullptr, IDC_ARROW);
        const auto frameInfo = CursorFrameInfo();
        DWORD rate = 0, count = 0;
        auto first = arrow && frameInfo ? frameInfo(arrow, 0, 0, &rate, &count) : nullptr;
        auto sample = ReadCursor(first ? first : arrow, false);
        if (sample) PrepareIndicatorBase(*sample);
        return ResolveIndicator(sample ? *sample : base, g_indicators);
    }
    auto colors = g_indicators;
    if (role == Role::BlockedHand && colors.icon.mode == ColorMode::Auto)
        colors.icon = {ColorMode::Custom, 0xdf0000};
    return ResolveIndicator(base, colors);
}

bool SameIndicatorAnimation(HCURSOR cursor, GetCursorFrameInfoFn frameInfo,
                            const CursorSource& previous) {
    // Step zero was already checked. Compare the remaining sequence without
    // reading bitmaps, including repeated frames with different durations.
    for (DWORD step = 1; step < previous.frames.size(); ++step) {
        DWORD rate = 0, count = 0;
        const auto frame = frameInfo(cursor, 0, step, &rate, &count);
        const auto& cached = previous.frames[step];
        if (!frame || count != previous.frames.size() ||
            frame != cached.nativeFrame || rate != cached.duration) return false;
    }
    return true;
}

bool RefreshSource(Role role, HCURSOR input = nullptr) {
    const size_t index = static_cast<size_t>(role);
    if (g_needsRefresh[index] && (role == Role::WordCopy || role == Role::CellBrush)) {
        // A settings or scheme change invalidates all DPI variants, including
        // those which are not currently the last source of their role.
        for (auto& instance : g_instances)
            if (kMappings[instance.slot].role == role) instance.cleanUntil = 0;
    }
    const bool prepareSmoothing = role == Role::Pages || std::any_of(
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
    const bool composite = IsComposite(role);
    auto& previous = g_sources[index];
    // Reuse only scheme animations. An application-supplied base can change
    // independently, as can the palette donor and system colors.
    if (!g_needsRefresh[index] && !input && !g_compositeInputs[index] &&
        firstFrame && steps > 1 && previous && previous->frames.size() == steps &&
        previous->frames.front().nativeFrame == firstFrame &&
        previous->frames.front().duration == duration &&
        (!composite || (SameIndicatorAnimation(cursor, frameInfo, *previous) &&
                        previous->indicator == IndicatorForRole(role, previous->frames.front().image)))) {
        g_nextSourceProbe[index] = GetTickCount64() + kCursorSourceProbeIntervalMs;
        return true;
    }
    CursorSource source;
    if (composite) {
        if (IsStandaloneRotation(role)) {
            auto arrow = ReadCursor(firstFrame ? firstFrame : cursor, false);
            if (!arrow) return false;
            source.frames.push_back({std::move(*arrow), 0});
        } else if (role == Role::WordCopy || role == Role::CellBrush) {
            const auto& mapping = kMappings[MappingSlot(role,
                role == Role::WordCopy ? CursorType::DragCopy : CursorType::Brush)];
            if (!(g_enabledTypes.load() & TypeBit(mapping.baseType))) {
                auto module = role == Role::WordCopy ? L"wwlib.dll" : L"excel.exe";
                if (auto clean = CleanResource(input, module, mapping.cleanId))
                    source.frames.push_back({std::move(*clean), 0});
            }
        }
        if (source.frames.empty())
            source = ReadCursorSource(cursor, false, firstFrame, steps, frameInfo);
        if (source.frames.empty()) return false;
        for (auto& frame : source.frames) PrepareIndicatorBase(frame.image);
        source.indicator = IndicatorForRole(role, source.frames.front().image);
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

    g_compositeInputs[index] = input;
    g_needsRefresh[index] = false;
    // Registry notifications refresh immediately. A bounded fallback also sees
    // SetSystemCursor changes and works when the registry watch is unavailable.
    g_nextSourceProbe[index] = GetTickCount64() + kCursorSourceProbeIntervalMs;
    return true;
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

HWND CursorWindowAtPointer() {
    POINT point{};
    return GetCursorPos(&point) ? WindowFromPoint(point) : nullptr;
}

HWND FindCursorWindow(DWORD threadId, HWND atPointer) {
    if (!atPointer || GetWindowThreadProcessId(atPointer, nullptr) == threadId) {
        return atPointer;
    }
    // Only the current host can establish an exclusion. A single GUI thread
    // may have embedded children in several unrelated top-level windows.
    const HWND root = GetAncestor(atPointer, GA_ROOT);
    if (!root) return nullptr;
    thread_local HWND previousChild;
    thread_local HWND previousRoot;
    if (previousRoot == root && previousChild &&
        GetWindowThreadProcessId(previousChild, nullptr) == threadId &&
        GetAncestor(previousChild, GA_ROOT) == root) {
        return previousChild;
    }
    thread_local ULONGLONG retryAfter;
    const auto now = GetTickCount64();
    if (previousRoot == root && now < retryAfter) return nullptr;
    ChildWindowSearch search{threadId};
    EnumChildWindows(root, FindOwnedChild, reinterpret_cast<LPARAM>(&search));
    previousRoot = root;
    previousChild = search.window;
    retryAfter = search.window ? 0 : now + 250;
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
    const auto now = GetTickCount64();
    if (host.root != root || host.processId != processId ||
        (host.path.empty() && now >= host.retryAfter)) {
        host = {root, processId, {}, now + 500};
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

// Callers may supply a resolved rule without changing the recognized input.
// The current release has no user-defined rules.
size_t SelectSlot(CursorMatch match, bool excludedHost, size_t assigned = kUnknownSlot) {
    if (excludedHost || g_processExcluded.load(std::memory_order_acquire) ||
        !(g_enabledTargets.load(std::memory_order_acquire) & TargetBit(match.target))) {
        return kUnknownSlot;
    }
    if (assigned < kMappings.size()) return assigned;
    const auto automatic = match.slot == kUnknownSlot && match.gesture == Gesture::Drag
        ? OleSlot(2) : match.slot;
    return automatic < kMappings.size() &&
        (g_enabledTypes.load(std::memory_order_acquire) & TypeBit(kMappings[automatic].type))
        ? automatic : kUnknownSlot;
}

bool ReplacementEnabled(CursorMatch match, size_t assigned = kUnknownSlot) {
    return SelectSlot(match, false, assigned) != kUnknownSlot;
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
    CursorResource owner;
    if (!info.fIcon && owner.Resolve(info, cursor) &&
        (HasModuleName(owner.name(info), L"USER32") ||
         HasModuleName(owner.name(info), L"user32.dll"))) {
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
    if (match.gesture == Gesture::Drag && match.slot == kUnknownSlot) return PointerGroup::MoveAndResize;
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
        cursor = LogicalCursor(cursor);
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

// A sample can only reject a candidate. Exact frame equality (including
// hotspots, both planes and ANI timing) remains mandatory before sharing.
bool SameTransparencyFrames(const CursorSource& a, const CursorSource& b) {
    if (a.frames.size() != b.frames.size()) return false;
    if (a.frames.empty()) return true;
    const auto& x = a.frames.back().image;
    const auto& y = b.frames.back().image;
    const auto similar = [](const auto& p, const auto& q) {
        return p.size() == q.size() &&
               (p.empty() || (p.front() == q.front() && p.back() == q.back() &&
                              p[p.size() / 2] == q[q.size() / 2]));
    };
    return x.width == y.width && x.height == y.height && x.hotX == y.hotX && x.hotY == y.hotY &&
           similar(x.color, y.color) && similar(x.mask, y.mask) && a.frames == b.frames;
}

std::shared_ptr<const CursorSource> RefreshTransparencySource(HCURSOR original) {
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
    if (first && steps > 1 && steps - 1 > kMaxExtraFrames - g_extraFrames &&
        std::none_of(g_transparencyVariants.begin(), g_transparencyVariants.end(),
                     [original](const auto& variant) { return variant.original == original; })) {
        // No published variant can be reused, and this animation cannot fit.
        return {};
    }
    // Published composites can have a larger canvas than the input ANI.
    const bool owned = std::any_of(g_instances.begin(), g_instances.end(),
        [original](const auto& item) { return item.cursor == original; });
    auto image = ReadCursorSource(original, false, first, steps, frameInfo,
                                  owned ? kMaxTransparencyPixels : kMaxInputAnimationPixels);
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
        if (previous && SameTransparencyFrames(*previous, image)) {
            source = entry->source;
        } else {
            // One representative per published source, with no quadratic
            // duplicate search and no additional owning index.
            for (const auto& variant : g_transparencyVariants) {
                if (variant.firstForSource && variant.source.get() != previous &&
                    SameTransparencyFrames(*variant.source, image)) {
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

// A published HCURSOR must map back to exactly one original, even when
// multiple applications' cursors have identical pixels. Spend fewer native
// handles on intermediate levels as the per-process budgets fill. Keep a
// stable grid for each published input so reversing a ramp retraces it.
uint8_t NewRampStride(bool animated) {
    const auto used = (std::max)({4 * g_transparencyVariants.size() / kMaxTransparencyVariants,
                                   4 * g_transparencyPixels / kMaxTransparencyPixels,
                                   animated ? 4 * g_extraFrames / kMaxExtraFrames : size_t(0)});
    return uint8_t(1 + (std::min)(used, size_t(3)));
}

unsigned BudgetedStep(unsigned step, unsigned stride, const PointerTransparencySettings& settings) {
    if (stride <= 1) return step;
    const auto active = TransparencyStepForPercent(settings.activePercent);
    const auto idle = TransparencyStepForPercent(settings.idlePercent);
    const auto [low, high] = std::minmax(active, idle);
    if (step <= low || step >= high || high - low <= kRampIntervals) return step;
    const auto unit = (high - low + kRampIntervals - 1) / kRampIntervals;
    if ((step - low) % unit) return step;
    const auto index = (step - low) / unit;
    const auto last = (high - low - 1) / unit;
    const auto nearest = 1 + ((index - 1 + stride / 2) / stride) * stride;
    return low + (std::min)(nearest, last) * unit;
}

HCURSOR TransparentCursorFor(HCURSOR original, unsigned step, bool ramp = false) {
    // A new handle cannot acquire a variant after saturation. Avoid even
    // reading its bitmaps. Existing originals may still have reusable levels.
    if ((g_transparencyVariants.size() >= kMaxTransparencyVariants ||
         g_transparencyPixels >= kMaxTransparencyPixels) &&
        std::none_of(g_transparencyVariants.begin(), g_transparencyVariants.end(),
                     [original](const auto& variant) { return variant.original == original; }))
        return original;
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
    bool firstForSource = true;
    auto stride = NewRampStride(frames.size() > 1);
    const auto active = TransparencyStepForPercent(g_pointerTransparency.activePercent);
    const auto idle = TransparencyStepForPercent(g_pointerTransparency.idlePercent);
    const bool intermediate = ramp && !usesInversion &&
        step > (std::min)(active, idle) && step < (std::max)(active, idle);
    bool needActive = intermediate && active;
    bool needIdle = intermediate && idle;
    HCURSOR exact = nullptr;
    bool foundGrid = false;
    const auto requested = step;
    if (ramp && !usesInversion) step = BudgetedStep(requested, stride, g_pointerTransparency);
    for (const auto& variant : g_transparencyVariants) {
        if (variant.source != source) continue;
        firstForSource = false;
        if (variant.original != original) continue;
        if (!foundGrid) {
            foundGrid = true;
            stride = variant.stride;
            if (ramp && !usesInversion)
                step = BudgetedStep(requested, stride, g_pointerTransparency);
        }
        if (variant.step == step) return variant.cursor;
        if (variant.step == requested) exact = variant.cursor;
        if (variant.step == active) needActive = false;
        if (variant.step == idle) needIdle = false;
    }
    // Published handles can still be selected in an attached input queue.
    // Keep them valid, and cap the number created per process.
    size_t pixels = 0;
    for (const auto& frame : frames) {
        pixels += size_t(frame.image.width) * frame.image.height;
    }
    // Leave space for this pointer's missing endpoints before spending the
    // last handles, pixels or ANI frames on intermediate levels. An old exact
    // level may still exist after a settings change moved the grid.
    const size_t slots = 1 + needActive + needIdle;
    if (frames.empty() || frames.size() - 1 > (kMaxExtraFrames - g_extraFrames) / slots ||
        slots > kMaxTransparencyVariants - g_transparencyVariants.size() ||
        pixels > (kMaxTransparencyPixels - g_transparencyPixels) / slots) {
        return exact ? exact : original;
    }
    const HCURSOR cursor = MakeCursorSequence(*source, [step](const CursorImage& image) {
        return MakeTransparentImage(image, step);
    });
    if (!cursor) {
        return exact ? exact : original;
    }
    try {
        g_transparencyVariants.push_back({cursor, original, source, step, stride, firstForSource});
    } catch (...) {
        DestroyCursor(cursor);
        throw;
    }
    g_transparencyPixels += pixels;
    g_extraFrames += frames.size() - 1;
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
HCURSOR SelectTransparencyVariant(HCURSOR original, unsigned step, PointerGroup group, HWND window,
                                  bool hostChecked = false) {
    if (!step || !window || g_stopping || !g_pointerTransparency.HasEffect() || g_processExcluded.load() ||
        !(g_pointerTransparency.groups & GroupBit(group)) ||
        (!hostChecked && g_hasExclusions.load() && IsExcludedHostWindow(window))) {
        return original;
    }
    CheckCursorSettings();
    return TransparentCursorFor(original, step, true);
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
        const bool excluded = g_processExcluded.load() ||
            (g_hasExclusions.load() && IsExcludedHostWindow(window));
        if (excluded) original = LogicalCursor(original);
        display = excluded ? original : SelectTransparencyVariant(original, step, group, window, true);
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

// Inspect the rendered dimensions, including rotation and expanded canvases.
// Only invoked for a new native instance, never for a cached cursor.
size_t OutputPixels(HCURSOR cursor, size_t count) {
    auto frameInfo = count > 1 ? CursorFrameInfo() : nullptr;
    if (!count || (count > 1 && !frameInfo)) return 0;
    size_t total = 0;
    for (DWORD i = 0; i < count; ++i) {
        DWORD steps = 1, rate = 0;
        HCURSOR frame = frameInfo ? frameInfo(cursor, 0, i, &rate, &steps) : cursor;
        IconBitmaps bits;
        BITMAP mask{};
        if (!frame || steps != count || !GetIconInfo(frame, &bits) ||
            !GetObjectW(bits.hbmMask, sizeof(mask), &mask) || mask.bmWidth <= 0 || mask.bmHeight <= 0) return 0;
        total += size_t(mask.bmWidth) * (mask.bmHeight / (bits.hbmColor ? 1 : 2));
        if (total > kMaxReplacementPixels) return 0;
    }
    return total;
}

HCURSOR InstanceFor(Replacement& image, HCURSOR original,
                    const CursorSource& source, const CursorMapping& mapping) {
    const size_t role = static_cast<size_t>(mapping.role);
    const auto cleanUntil = mapping.cleanId && g_compositeInputs[role] == original
        ? g_nextSourceProbe[role] : 0;
    for (auto& instance : g_instances) {
        if (instance.generation == image.generation && instance.original == original) {
            instance.cleanUntil = cleanUntil;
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
            instance.cleanUntil = cleanUntil;
            return instance.cursor;
        }
    }
    // Keep a pathological application from accumulating unlimited native handles.
    constexpr size_t maxInstances = 128;
    const auto count = source.frames.size();
    if (g_instances.size() >= maxInstances || !count ||
        count - 1 > kMaxExtraFrames - g_extraFrames) return nullptr;
    if (g_replacementPixels == kMaxReplacementPixels ||
        image.pixels > kMaxReplacementPixels - g_replacementPixels) return nullptr;
    // Grow the bounded registry before allocating a native template. Moving a
    // CursorInstance into reserved storage cannot allocate or throw.
    static_assert(std::is_nothrow_move_constructible_v<CursorInstance>);
    if (g_instances.empty()) g_instances.reserve(maxInstances);
    // Never retain an extra native ANI template. CopyImage would flatten it.
    HCURSOR cursor = nullptr;
    if (count > 1) {
        cursor = MakeReplacement(source, mapping, image.smooth);
    } else {
        // Defer static templates until after cache lookup and admission. Keep
        // only templates which have yielded a published instance.
        if (!image.cursor) {
            image.cursor = MakeReplacement(source, mapping, image.smooth);
            if (!image.cursor) return nullptr;
            image.pixels = OutputPixels(image.cursor, 1);
            if (!image.pixels || image.pixels > kMaxReplacementPixels - g_replacementPixels) {
                DestroyCursor(image.cursor);
                image.cursor = nullptr;
                return nullptr;
            }
        }
        cursor = static_cast<HCURSOR>(CopyImage(image.cursor, IMAGE_CURSOR, 0, 0, 0));
        if (!cursor) {
            DestroyCursor(image.cursor);
            image.cursor = nullptr;
            return nullptr;
        }
    }
    if (cursor) {
        try {
            if (!image.pixels) image.pixels = OutputPixels(cursor, count);
            if (!image.pixels || image.pixels > kMaxReplacementPixels - g_replacementPixels) {
                DestroyCursor(cursor);
                return nullptr;
            }
            g_instances.push_back({cursor, original, image.generation, slot, image.smooth,
                                   g_sources[role], cleanUntil});
            g_replacementPixels += image.pixels;
            g_extraFrames += count - 1;
        } catch (...) {
            DestroyCursor(cursor);
            throw;
        }
    }
    return cursor;
}

HCURSOR RecentComposite(HCURSOR input, size_t slot, bool smooth, ULONGLONG now) {
    for (const auto& instance : g_instances)
        if (instance.original == input && instance.slot == slot &&
            instance.smooth == smooth && now < instance.cleanUntil) return instance.cursor;
    return nullptr;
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

HCURSOR SetCursorForMatch(HCURSOR cursor, CursorMatch match, size_t assigned = kUnknownSlot) {
    try {
        const bool enabled = ReplacementEnabled(match, assigned);
        const auto observedStep = ObservedPointerTransparencyStep();
        const auto groups = g_transparencyGroups.load();
        const bool hasTransparency = cursor && g_transparencyMessage && groups && !g_processExcluded.load() &&
            observedStep.value_or(g_activeTransparencyStep.load()) != 0;
        const auto knownGroup = hasTransparency ? KnownPointerGroup(cursor, match) : std::nullopt;
        const bool checkTransparency = hasTransparency && (!knownGroup || (groups & GroupBit(*knownGroup)));
        if (!enabled && !checkTransparency && !g_hasInstances.load() && !g_hasTransparencyVariants.load()) {
            return g_setCursorOriginal(cursor);
        }

        // Resolve the owner once for both effects. Keep User32
        // queries outside the shared-state lock: they can synchronously reenter.
        HWND hostWindow = nullptr;
        bool hostReady = true;
        HWND pointerOwner = nullptr;
        thread_local bool findingHostWindow;
        const bool checkHost = (enabled || checkTransparency) && g_hasExclusions.load();
        if (checkHost && findingHostWindow) {
            // A nested callback must not bypass an exclusion being resolved by
            // the outer query. Still translate its returned previous handle.
            hostReady = false;
        } else if (checkHost) {
            findingHostWindow = true;
            HWND atPointer = GetCapture();
            if (!atPointer) {
                atPointer = PointerOwnerWindow();
            }
            hostWindow = FindCursorWindow(GetCurrentThreadId(), atPointer);
            if (checkTransparency && hostWindow == atPointer) pointerOwner = hostWindow;
            findingHostWindow = false;
        }
        if (checkTransparency && !checkHost) pointerOwner = PointerOwnerOnCurrentThread();
        const auto pointerGroup = pointerOwner
            ? (knownGroup ? *knownGroup : PointerGroupForCursor(cursor, match)) : PointerGroup::Unknown;

        std::unique_lock lock(g_mutex);
        HCURSOR display = cursor;
        // The first exclusion can arrive between the fast check and this
        // lock. Skip both effects for this event if we skipped the lookup.
        // A lookup that ran but found no window still permits substitution.
        const bool excludedHost = !g_excludedApplications.empty() &&
                                  (!checkHost || IsExcludedHostWindow(hostWindow));
        const auto slot = SelectSlot(match, excludedHost, assigned);
        if (!g_stopping && hostReady && slot != kUnknownSlot) {
            const auto& mapping = kMappings[slot];
            const size_t role = static_cast<size_t>(mapping.role);
            CheckCursorSettings();
            const bool applicationBase = mapping.cleanId && !(g_enabledTypes.load() & TypeBit(mapping.baseType));
            const auto input = applicationBase ? cursor : nullptr;
            const bool smooth = (g_smoothingTypes & TypeBit(mapping.type)) != 0;
            const auto now = GetTickCount64();
            // Use a published instance only for its own original and appearance.
            // Alternating inputs must not postpone each other's source probes.
            const auto recent = input && !g_needsRefresh[role]
                ? RecentComposite(input, slot, smooth, now) : nullptr;
            if (recent) {
                display = recent;
            } else if ((!g_needsRefresh[role] && g_sources[role] && g_compositeInputs[role] == input &&
                        now < g_nextSourceProbe[role]) ||
                       RefreshSource(mapping.role, input)) {
                const auto& source = *g_sources[role];
                auto& image = g_replacements[slot];
                if (image && image->smooth != smooth) {
                    if (image->cursor) {
                        g_retired.push_back(image->cursor);
                    }
                    image.reset();
                }
                if (!image) {
                    image = Replacement{nullptr, smooth, ++g_nextGeneration};
                }
                if (HCURSOR instance = InstanceFor(*image, cursor, source, mapping)) {
                    display = instance;
                    g_hasInstances.store(true);
                }
            }
        }

        const auto base = display;
        display = SelectTransparencyVariant(base, observedStep.value_or(g_activeTransparencyStep.load()),
                                            pointerGroup, excludedHost ? nullptr : pointerOwner, checkHost);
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

using RuleLookup = size_t (*)(const CursorMatch&);
HCURSOR SetCursorWithRules(HCURSOR cursor, RuleLookup lookup) {
    try {
        // Also accept handles obtained through a visual snapshot API.
        if (g_hasInstances.load() || g_hasTransparencyVariants.load()) {
            std::lock_guard lock(g_mutex);
            cursor = LogicalCursor(cursor);
        }
        const bool hasReplacements = g_enabledTargets.load(std::memory_order_acquire) &&
                                     (lookup || g_enabledTypes.load(std::memory_order_acquire));
        const bool shouldIdentify = cursor && !g_processExcluded.load(std::memory_order_acquire) &&
            (hasReplacements || (g_transparencyMessage && g_transparencyGroups.load() &&
             ObservedPointerTransparencyStep().value_or(g_activeTransparencyStep.load())));
        const bool useRules = lookup && hasReplacements;
        const auto match = shouldIdentify ? IdentifyCursor(cursor, useRules) : CursorMatch{};
        const auto assigned = useRules && shouldIdentify &&
            (g_enabledTargets.load() & TargetBit(match.target)) ? lookup(match) : kUnknownSlot;
        return SetCursorForMatch(cursor, match, assigned);
    } catch (...) {
        return g_setCursorOriginal(cursor);
    }
}

HCURSOR WINAPI SetCursorHook(HCURSOR cursor) {
    return SetCursorWithRules(cursor, nullptr);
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
        std::pair{Target::Vcl, L"targets.vcl"},
        std::pair{Target::Other, L"targets.other"},
        std::pair{Target::Office, L"targets.office"},
    };
    constexpr std::array cursorSettings = {
        std::pair{CursorType::AutoscrollOrigin, L"cursors.scroll.origin"},
        std::pair{CursorType::AutoscrollArrows, L"cursors.scroll.direction"},
        std::pair{CursorType::Move, L"cursors.movement.move"},
        std::pair{CursorType::Resize, L"cursors.movement.resize"},
        std::pair{CursorType::MarginSelection, L"cursors.input.marginSelection"},
        std::pair{CursorType::SelectionArrows, L"cursors.input.selectionArrows"},
        std::pair{CursorType::Cell, L"cursors.input.cell"},
        std::pair{CursorType::VerticalText, L"cursors.input.text"},
        std::pair{CursorType::Arrow, L"cursors.arrow"},
        std::pair{CursorType::Help, L"cursors.help"},
        std::pair{CursorType::Pen, L"cursors.input.pen"},
        std::pair{CursorType::Precision, L"cursors.input.precision"},
        std::pair{CursorType::Splitters, L"cursors.movement.splitters"},
        std::pair{CursorType::Pages, L"cursors.movement.pages"},
        std::pair{CursorType::Special, L"cursors.movement.special"},
        std::pair{CursorType::Link, L"cursors.link"},
        std::pair{CursorType::Unavailable, L"cursors.unavailable"},
        std::pair{CursorType::DragMove, L"indicators.move"},
        std::pair{CursorType::DragCopy, L"indicators.copy"},
        std::pair{CursorType::DragLink, L"indicators.link"},
        std::pair{CursorType::Sheet, L"indicators.sheets"},
        std::pair{CursorType::Rotate, L"indicators.rotate"},
        std::pair{CursorType::Brush, L"indicators.formatPainter"},
        std::pair{CursorType::Menu, L"indicators.contextMenu"},
        std::pair{CursorType::HandHelp, L"indicators.handHelp"},
        std::pair{CursorType::HandBlocked, L"indicators.handBlocked"},
        std::pair{CursorType::Anchor, L"indicators.anchor"},
        std::pair{CursorType::Disc, L"indicators.disc"},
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
    std::fill(g_needsRefresh.begin()+size_t(Role::Indicator), g_needsRefresh.end(), true);
    const uint32_t changedSmoothing = g_smoothingTypes ^ smoothingTypes;
    if (changedSmoothing) {
        for (const auto& mapping : kMappings) {
            if (changedSmoothing & TypeBit(mapping.type)) {
                g_needsRefresh[static_cast<size_t>(mapping.role)] = true;
            }
        }
        g_smoothingTypes = smoothingTypes;
    }
    g_hostWindow = {};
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
    g_compositeInputs.fill(nullptr);
    g_instances.clear();
    g_extraFrames = g_replacementPixels = 0;
    g_hasInstances.store(false);
    g_transparencyVariants.clear();
    g_transparencyPixels = 0;
    g_hasTransparencyVariants.store(false);
    g_transparencySources.fill({});
    g_hostWindow = {};
}
