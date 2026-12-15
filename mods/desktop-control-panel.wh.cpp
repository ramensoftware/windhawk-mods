// ==WindhawkMod==
// @id              desktop-control-panel
// @name            Desktop Control Center
// @name:es-ES      Panel de control del escritorio
// @description     Movable desktop panel for drives, audio, network and system monitoring
// @description:es-ES Discos, audio, papelera, red y rendimiento en un panel movible
// @author          Seryoi
// @github          https://github.com/Seryoi
// @version         0.47
// @include         windhawk.exe
// @compilerOptions -DWIN32_LEAN_AND_MEAN -lole32 -luuid -lshell32 -lcomctl32 -lgdi32 -lpdh -lpsapi -loleaut32 -lwbemuuid -lwinmm -liphlpapi -lruntimeobject -lpowrprof
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Desktop Control Center / Panel de control del escritorio

A movable, collapsible panel for drives, audio, media, the Recycle Bin, network traffic and system performance. In **Settings → Panel language**, choose **English**, **Español**, or the Windows language. Save the settings. On Windhawk 1.x, turn the mod off and back on to apply a language change.

## Display modes / Modos de visualización

Choose Full, Compact or Minimal under Appearance. Each section can inherit or override the panel mode. The existing ⋯ header menu also changes the panel or section mode. Compact and Minimal use a shorter layout at the original text size. Full restores the original controls. Stereo Mix / What U Hear remains visible in all three modes; Minimal hides per-app controls and Windows shortcuts. Minimal Recycle Bin shows status only. All original skins and color settings remain selectable.

Elige Completo, Compacto o Minimalista en Apariencia. Cada sección puede heredar o usar un modo propio. El menú ⋯ de la cabecera cambia la vista sin abrir los ajustes. El modo completo recupera todos los controles. La mezcla estéreo / Lo que se oye permanece visible en los tres modos; en minimalista se ocultan el mezclador por aplicación y los otros accesos de Windows. La papelera minimalista muestra solo su estado.

## 0.46: automatic mixer height / Altura automática del mezclador

Full and compact audio reserve at least four session rows and grow automatically for more sessions. There is no internal mixer scrollbar; the side panel itself can still scroll if the monitor is too short. The app volume, media player and waveform follow the mixer without overlap. Unused lower backdrop and empty vertical stretching are removed. Minimal audio retains its previous simplified view.

Audio completo y compacto reservan al menos cuatro filas y crecen automáticamente al aparecer más sesiones. El mezclador no tiene desplazamiento interno; el panel lateral conserva su desplazamiento general si no cabe en pantalla. El volumen de aplicación, el reproductor y la onda se recolocan sin solaparse. Se elimina el fondo inferior sobrante y el estiramiento vertical vacío. Audio minimalista conserva su vista simplificada.

## 0.45: side layout / Vista lateral

Choose a full-height left or right side in Position and dimensions or the header menu. The panel stacks the original skin cards in a single column; use the rail or mouse wheel to scroll when necessary. The Windows work area excludes the taskbar. Switch back to a normal position to move or resize freely. Stereo Mix remains available in all modes if the driver exposes an active capture endpoint.

Elige lateral izquierdo o derecho en Posición y dimensiones o en el menú de cabecera. Las tarjetas del skin se apilan en una columna; usa la barra lateral o la rueda cuando no quepan. Se respeta la barra de tareas. Para mover o redimensionar libremente, vuelve a una posición normal. Mezcla estéreo depende de que el controlador ofrezca una entrada de captura activa.

## Micro view / Vista Micro (0.47)

Select Micro in Appearance or the header menu. With all four primary sections in Micro, the panel uses a narrow 300–336-logical-pixel column depending on the skin (plus margins and scrolling rail if needed). Per-section overrides remain available; larger primary sections restore the regular layout. Micro retains drive names and occupancy, CPU/RAM/GPU loads and available temperatures, output selection, master volume, Stereo Mix and media controls. It omits per-app mixing, secondary sensors and shortcut buttons; long media titles are shortened to fit. Each skin keeps its own header, shape, miniature meters and section ordering. The waveform is compact when enabled. The drive list displays up to four rows with scrolling for additional drives. Network and Recycle Bin are summaries. Side anchors keep full-height docking.

Selecciona Micro en Apariencia o en el menú de cabecera. Con las cuatro secciones principales en Micro, el panel forma una columna de 300–336 píxeles lógicos según el skin, más márgenes y, si hace falta, barra de desplazamiento. Si eliges una sección principal más grande, se recupera la distribución normal. Conserva los controles esenciales y la mezcla estéreo; oculta detalles secundarios. Los demás modos y la tipografía permanecen sin cambios.

## Screenshot

![Desktop Control Center showing hardware monitoring, drives and audio controls](https://i.imgur.com/yZEJB5f.png)

## Sensor setup

The basic panel works with Windows. For extra readings such as CPU and motherboard temperatures, fan speeds and voltages, configure one of the following sources under **Settings → Temperatures → Source**.

- **HWiNFO:** Start in **Sensors-only** mode, enable **Shared Memory Support** in the sensor settings, and leave the program running. Select **Detect HWiNFO automatically** in Windhawk. Shared-memory availability and limits depend on your version and license.
- **LibreHardwareMonitor:** Enable **Options → Log Sensors** and leave it running. Select **LibreHardwareMonitor and Windows sensors** in Windhawk. If the CSV files are not found automatically, enter the folder containing them in **LibreHardwareMonitor log folder**. Leave the motherboard sensor at **0** for detection by name. Use a manual channel only if you have identified that sensor on your board.
- **Windows and NVIDIA driver only:** Provides the CPU clock reported by Windows and available drive and NVIDIA readings. Missing readings are shown with a dash. Sensor support depends on your hardware and drivers.

## Version 0.40

- Device-pixel configurable fonts, grayscale antialiasing, and contrast effects in all skins.
- Audio lower area can show a WASAPI loopback waveform, Windows shortcuts, or nothing. If capture is unavailable, the visualizer shows peak history. No audio is saved or transmitted.
- Free color palette and individual color pickers in compatible Windhawk 2.0 builds; Windhawk 1.x retains hex text fields.
- Resize limits prioritize readability; media title has two lines, with ellipsis for long titles.

## 0.44: grouped settings and skin-aware reduced views

Typography and palettes have their own groups. Manual typography applies with the Custom preset. Font size is constrained by the text rectangle. True translucent backing uses the section backdrop in transparent or partially transparent mode; local backing is used on opaque surfaces. ClearType is requested only on opaque surfaces and may fall back to grayscale. Color and legibility settings moved to new paths and may need to be reselected after upgrade.

## Configuración en español

En 0.44, Tipografía y legibilidad y Colores y paletas son grupos propios. El perfil Personalizado permite cambiar todos los controles manuales. Los modos reducidos mantienen la estética de cada skin mediante tarjetas, barras segmentadas o continuas y contornos propios. Los ajustes de color y legibilidad trasladados pueden requerir volver a seleccionarse tras actualizar.

En Colores y paletas, elige Paleta de color libre y después el color personalizado. En Audio, Zona inferior de audio permite elegir el visualizador, los accesos de Windows o una zona oculta. El visualizador captura en memoria la salida de audio mediante WASAPI, sin guardar ni enviar audio. Si no está disponible, muestra el historial de nivel. En modo transparente el fondo de contraste utiliza la capa de fondo de las secciones; el contorno y la sombra se dibujan en el texto.

En **Ajustes → Idioma del panel**, elige **Español**, **English** o el idioma de Windows. Guarda los ajustes. En Windhawk 1.x, desactiva y activa el mod para aplicar un cambio de idioma.

El panel básico funciona con Windows. Para ampliar las lecturas con temperaturas de CPU y placa, RPM o voltajes, elige una fuente en **Ajustes → Temperaturas → Fuente**.

- **HWiNFO:** Inícialo en modo **Sensors-only**, activa **Shared Memory Support** en los ajustes de sensores y déjalo abierto. En Windhawk selecciona **Detectar HWiNFO automáticamente**. La disponibilidad y los límites de la memoria compartida dependen de la versión y la licencia.
- **LibreHardwareMonitor:** Activa **Options → Log Sensors** y deja el programa abierto. En Windhawk selecciona **LibreHardwareMonitor y sensores de Windows (sin HWiNFO)**. Si el panel no localiza los CSV, indica la carpeta que los contiene en **Carpeta del registro de LibreHardwareMonitor**. Deja el sensor de placa en **0** para detectarlo por nombre. Introduce un canal manual únicamente si has identificado ese sensor en tu placa.
- **Solo Windows y controlador NVIDIA:** Muestra la frecuencia de CPU reportada por Windows y las lecturas disponibles de discos y NVIDIA. El panel indica con un guion las lecturas que el hardware o el controlador no proporciona.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Language: automatic
  $name: Panel language / Idioma del panel
  $options:
    - automatic: Windows language / Idioma de Windows
    - es: Español
    - en: English
- Appearance:
  - Density: full
    $name: Display density
    $name:es-ES: Modo de visualización
    $options:
      - full: Full
      - compact: Compact
      - minimal: Minimal
      - micro: Micro (smallest)
    $options:es-ES:
      - full: Completo
      - compact: Compacto
      - minimal: Minimalista
      - micro: Micro (mínimo espacio)
  - Skin: custom
    $name: Panel skin
    $name:es-ES: Skin de toda la interfaz
    $description: Change surfaces, controls, gauges and colors. Section palettes can override the accent.
    $description:es-ES: Cambia las superficies, controles, manómetros y colores. Las paletas por sección pueden cambiar el acento de cada skin.
    $options:
      - custom: Custom
      - neon: Scarlet File
      - orbital: Orbital Center
      - terminal: Linear Dock
      - reactor: Engine Room
      - core: Golden Core
      - patrol: Optical Patrol
      - glass: Urban Glass
      - mesh: Modular Mesh
      - pulse: Night Signal
    $options:es-ES:
      - custom: Personalizada
      - neon: Expediente Escarlata
      - orbital: Centro Orbital
      - terminal: Dock Lineal
      - reactor: Sala de Máquinas
      - core: Núcleo Áureo
      - patrol: Patrulla Óptica
      - glass: Cristal Urbano
      - mesh: Malla Modular
      - pulse: Señal Nocturna
  - TextOnly: false
    $name: Transparent mode
    $name:es-ES: Modo transparente
    $description: Hide decorative backgrounds while keeping gauges, figures, temperatures and processes visible.
    $description:es-ES: Elimina las superficies decorativas y conserva manómetros, cifras, temperaturas y procesos.
  - TransparentOutline: false
    $name: Outline in transparent mode
    $name:es-ES: Contorno en modo transparente
    $description: Draw an outline around each expanded section.
    $description:es-ES: Dibuja una línea del color de cada sección abierta sin añadir fondo.
  - Opacity: 100
    $name: Background opacity (%)
    $name:es-ES: Opacidad del fondo (%)
    $description: From 0 (transparent) to 100 (opaque). Text, controls and indicators keep their opacity.
    $description:es-ES: De 0 (transparente) a 100 (opaco). El texto, los controles y los indicadores conservan su opacidad.
  $name: Design and appearance
  $name:es-ES: Diseño y apariencia
- Typography:
  - Profile: custom
    $name: Typography preset
    $name:es-ES: Perfil de legibilidad
    $description: Custom enables all manual controls below. Other presets override them.
    $description:es-ES: Personalizado aplica los ajustes manuales inferiores. Los perfiles los sustituyen.
    $options:
      - custom: Custom
      - original: Original
      - crisp: High clarity
      - contrast: High contrast
      - future: Futuristic
      - transparent: Transparent desktop
    $options:es-ES:
      - custom: Personalizado
      - original: Original
      - crisp: Alta nitidez
      - contrast: Alto contraste
      - future: Futurista
      - transparent: Escritorio transparente
  - Font: segoe
    $name: Font family
    $name:es-ES: Tipo de letra
    $options:
      - segoe: Segoe UI
      - arial: Arial
      - tahoma: Tahoma
      - verdana: Verdana
      - bahnschrift: Bahnschrift
      - consolas: Consolas
      - calibri: Calibri
  - Weight: normal
    $name: Font weight
    $name:es-ES: Grosor de letra
    $options:
      - light: Light
      - normal: Normal
      - medium: Medium
      - semibold: Semibold
      - bold: Bold
    $options:es-ES:
      - light: Fino
      - normal: Normal
      - medium: Medio
      - semibold: Seminegrita
      - bold: Negrita
  - Size: 100
    $name: Text size (%)
    $name:es-ES: Tamaño del texto (%)
    $description: 80 to 150; limited by the available height to prevent clipping.
    $description:es-ES: De 80 a 150; limitado por la altura disponible para evitar recortes.
  - Smoothing: grayscale
    $name: Font smoothing
    $name:es-ES: Suavizado
    $options:
      - none: None
      - grayscale: Grayscale antialiasing
      - cleartype: ClearType (opaque surfaces only)
    $options:es-ES:
      - none: Sin suavizado
      - grayscale: Antialias en escala de grises
      - cleartype: ClearType (solo superficies opacas)
  - TextLegibility: outline
    $name: Text legibility
    $name:es-ES: Legibilidad del texto
    $description: Applies to text in all skins and display modes.
    $description:es-ES: Se aplica al texto en todos los skins y modos de visualización.
    $options:
      - clean: Clean text
      - outline: Fine outline
      - shadow: Shadow
      - backing: Contrast backing
    $options:es-ES:
      - clean: Texto limpio
      - outline: Contorno fino
      - shadow: Sombra
      - backing: Fondo de contraste
  - OutlineWidth: 1
    $name: Outline thickness (pixels at 96 DPI)
    $name:es-ES: Grosor del contorno (píxeles a 96 DPI)
    $description: 1 to 3; only for Outline.
    $description:es-ES: De 1 a 3; solo para Contorno.
  - ShadowStrength: 75
    $name: Shadow intensity (%)
    $name:es-ES: Intensidad de sombra (%)
    $description: 0 to 100; only for Shadow.
    $description:es-ES: De 0 a 100; solo para Sombra.
  - AutoContrast: true
    $name: Automatic text contrast
    $name:es-ES: Contraste automático del texto
  - LegibilityOpacity: 65
    $name: Legibility backing opacity (%)
    $name:es-ES: Opacidad del fondo de legibilidad (%)
    $description: Local backing on solid surfaces; section backing on a transparent desktop.
    $description:es-ES: Fondo local en superficies sólidas; fondo de sección sobre escritorio transparente.
  $name: Typography and legibility
  $name:es-ES: Tipografía y legibilidad
- Colors:
  - Palette: custom
    $name: Panel palette
    $name:es-ES: Paleta de toda la interfaz
    $options:
      - custom: Use custom colors
      - free: Free color palette
      - cyan: Electric cyan
      - violet: Violet
      - lime: Lime
      - amber: Amber
      - rose: Neon pink
      - ice: Ice white
      - red: Signal red
      - coral: Coral
      - orange: Orange
      - gold: Gold
      - yellow: Lemon yellow
      - mint: Mint
      - emerald: Emerald
      - green: Electric green
      - jade: Jade
      - teal: Turquoise
      - aqua: Aquamarine
      - sky: Sky blue
      - blue: Electric blue
      - royal: Royal blue
      - indigo: Indigo
      - lavender: Lavender
      - purple: Purple
      - magenta: Magenta
      - fuchsia: Fuchsia
      - salmon: Salmon
      - peach: Peach
      - cream: Cream
      - silver: Silver
      - white: Pure white
    $options:es-ES:
      - custom: Usar colores personalizados
      - free: Paleta de color libre
      - cyan: Cian eléctrico
      - violet: Violeta
      - lime: Lima
      - amber: Ámbar
      - rose: Rosa neón
      - ice: Blanco hielo
      - red: Rojo señal
      - coral: Coral
      - orange: Naranja
      - gold: Oro
      - yellow: Amarillo limón
      - mint: Menta
      - emerald: Esmeralda
      - green: Verde eléctrico
      - jade: Jade
      - teal: Turquesa
      - aqua: Aguamarina
      - sky: Azul cielo
      - blue: Azul eléctrico
      - royal: Azul real
      - indigo: Índigo
      - lavender: Lavanda
      - purple: Púrpura
      - magenta: Magenta
      - fuchsia: Fucsia
      - salmon: Salmón
      - peach: Melocotón
      - cream: Crema
      - silver: Plata
      - white: Blanco puro
  - CustomPalette: '#00E5FF'
    #! $format: colorRgb
    $name: Custom palette color
    $name:es-ES: Color de la paleta personalizada
    $description: Used when Free color palette is selected above.
    $description:es-ES: Se usa al elegir Paleta de color libre en el desplegable anterior.
  - OverrideSkinColors: false
    $name: Apply custom text and background to all skins
    $name:es-ES: Aplicar texto y fondo personalizados a todos los skins
  - Background: '#060D18'
    #! $format: colorRgb
    $name: Background color
    $name:es-ES: Color del fondo
  - Accent: '#00E5FF'
    #! $format: colorRgb
    $name: Global and CPU accent
    $name:es-ES: Acento general y CPU
  - Text: '#E6FAFF'
    #! $format: colorRgb
    $name: Primary text
    $name:es-ES: Texto principal
  - Secondary: '#9BBACA'
    #! $format: colorRgb
    $name: Secondary text
    $name:es-ES: Texto secundario
  - RamAccent: '#C77DFF'
    #! $format: colorRgb
    $name: RAM accent
    $name:es-ES: Acento de RAM
  - GpuAccent: '#B9F65F'
    #! $format: colorRgb
    $name: GPU accent
    $name:es-ES: Acento de GPU
  $name: Custom colors and palettes
  $name:es-ES: Colores y paletas
- SectionColors:
  - DrivesPalette: inherit
    $name: Drives - palette
    $name:es-ES: Discos - paleta
    $options:
      - inherit: Use panel palette
      - free: Free color palette
      - cyan: Electric cyan
      - violet: Violet
      - lime: Lime
      - amber: Amber
      - rose: Neon pink
      - ice: Ice white
      - red: Signal red
      - coral: Coral
      - orange: Orange
      - gold: Gold
      - yellow: Lemon yellow
      - mint: Mint
      - emerald: Emerald
      - green: Electric green
      - jade: Jade
      - teal: Turquoise
      - aqua: Aquamarine
      - sky: Sky blue
      - blue: Electric blue
      - royal: Royal blue
      - indigo: Indigo
      - lavender: Lavender
      - purple: Purple
      - magenta: Magenta
      - fuchsia: Fuchsia
      - salmon: Salmon
      - peach: Peach
      - cream: Cream
      - silver: Silver
      - white: Pure white
    $options:es-ES:
      - inherit: Heredar de la interfaz
      - free: Paleta de color libre
      - cyan: Cian eléctrico
      - violet: Violeta
      - lime: Lima
      - amber: Ámbar
      - rose: Rosa neón
      - ice: Blanco hielo
      - red: Rojo señal
      - coral: Coral
      - orange: Naranja
      - gold: Oro
      - yellow: Amarillo limón
      - mint: Menta
      - emerald: Esmeralda
      - green: Verde eléctrico
      - jade: Jade
      - teal: Turquesa
      - aqua: Aguamarina
      - sky: Azul cielo
      - blue: Azul eléctrico
      - royal: Azul real
      - indigo: Índigo
      - lavender: Lavanda
      - purple: Púrpura
      - magenta: Magenta
      - fuchsia: Fucsia
      - salmon: Salmón
      - peach: Melocotón
      - cream: Crema
      - silver: Plata
      - white: Blanco puro
  - DrivesCustomPalette: '#00E5FF'
    #! $format: colorRgb
    $name: Drives - free color
    $name:es-ES: Discos - color libre
  - AudioPalette: inherit
    $name: Audio - palette
    $name:es-ES: Audio - paleta
    $options:
      - inherit: Use panel palette
      - free: Free color palette
      - cyan: Electric cyan
      - violet: Violet
      - lime: Lime
      - amber: Amber
      - rose: Neon pink
      - ice: Ice white
      - red: Signal red
      - coral: Coral
      - orange: Orange
      - gold: Gold
      - yellow: Lemon yellow
      - mint: Mint
      - emerald: Emerald
      - green: Electric green
      - jade: Jade
      - teal: Turquoise
      - aqua: Aquamarine
      - sky: Sky blue
      - blue: Electric blue
      - royal: Royal blue
      - indigo: Indigo
      - lavender: Lavender
      - purple: Purple
      - magenta: Magenta
      - fuchsia: Fuchsia
      - salmon: Salmon
      - peach: Peach
      - cream: Cream
      - silver: Silver
      - white: Pure white
    $options:es-ES:
      - inherit: Heredar de la interfaz
      - free: Paleta de color libre
      - cyan: Cian eléctrico
      - violet: Violeta
      - lime: Lima
      - amber: Ámbar
      - rose: Rosa neón
      - ice: Blanco hielo
      - red: Rojo señal
      - coral: Coral
      - orange: Naranja
      - gold: Oro
      - yellow: Amarillo limón
      - mint: Menta
      - emerald: Esmeralda
      - green: Verde eléctrico
      - jade: Jade
      - teal: Turquesa
      - aqua: Aguamarina
      - sky: Azul cielo
      - blue: Azul eléctrico
      - royal: Azul real
      - indigo: Índigo
      - lavender: Lavanda
      - purple: Púrpura
      - magenta: Magenta
      - fuchsia: Fucsia
      - salmon: Salmón
      - peach: Melocotón
      - cream: Crema
      - silver: Plata
      - white: Blanco puro
  - AudioCustomPalette: '#00E5FF'
    #! $format: colorRgb
    $name: Audio - free color
    $name:es-ES: Audio - color libre
  - PerformancePalette: inherit
    $name: Performance - palette
    $name:es-ES: Rendimiento - paleta
    $options:
      - inherit: Use panel palette
      - free: Free color palette
      - cyan: Electric cyan
      - violet: Violet
      - lime: Lime
      - amber: Amber
      - rose: Neon pink
      - ice: Ice white
      - red: Signal red
      - coral: Coral
      - orange: Orange
      - gold: Gold
      - yellow: Lemon yellow
      - mint: Mint
      - emerald: Emerald
      - green: Electric green
      - jade: Jade
      - teal: Turquoise
      - aqua: Aquamarine
      - sky: Sky blue
      - blue: Electric blue
      - royal: Royal blue
      - indigo: Indigo
      - lavender: Lavender
      - purple: Purple
      - magenta: Magenta
      - fuchsia: Fuchsia
      - salmon: Salmon
      - peach: Peach
      - cream: Cream
      - silver: Silver
      - white: Pure white
    $options:es-ES:
      - inherit: Heredar de la interfaz
      - free: Paleta de color libre
      - cyan: Cian eléctrico
      - violet: Violeta
      - lime: Lima
      - amber: Ámbar
      - rose: Rosa neón
      - ice: Blanco hielo
      - red: Rojo señal
      - coral: Coral
      - orange: Naranja
      - gold: Oro
      - yellow: Amarillo limón
      - mint: Menta
      - emerald: Esmeralda
      - green: Verde eléctrico
      - jade: Jade
      - teal: Turquesa
      - aqua: Aguamarina
      - sky: Azul cielo
      - blue: Azul eléctrico
      - royal: Azul real
      - indigo: Índigo
      - lavender: Lavanda
      - purple: Púrpura
      - magenta: Magenta
      - fuchsia: Fucsia
      - salmon: Salmón
      - peach: Melocotón
      - cream: Crema
      - silver: Plata
      - white: Blanco puro
  - PerformanceCustomPalette: '#00E5FF'
    #! $format: colorRgb
    $name: Performance - free color
    $name:es-ES: Rendimiento - color libre
  - NetworkPalette: inherit
    $name: Network - palette
    $name:es-ES: Red - paleta
    $options:
      - inherit: Use panel palette
      - free: Free color palette
      - cyan: Electric cyan
      - violet: Violet
      - lime: Lime
      - amber: Amber
      - rose: Neon pink
      - ice: Ice white
      - red: Signal red
      - coral: Coral
      - orange: Orange
      - gold: Gold
      - yellow: Lemon yellow
      - mint: Mint
      - emerald: Emerald
      - green: Electric green
      - jade: Jade
      - teal: Turquoise
      - aqua: Aquamarine
      - sky: Sky blue
      - blue: Electric blue
      - royal: Royal blue
      - indigo: Indigo
      - lavender: Lavender
      - purple: Purple
      - magenta: Magenta
      - fuchsia: Fuchsia
      - salmon: Salmon
      - peach: Peach
      - cream: Cream
      - silver: Silver
      - white: Pure white
    $options:es-ES:
      - inherit: Heredar de la interfaz
      - free: Paleta de color libre
      - cyan: Cian eléctrico
      - violet: Violeta
      - lime: Lima
      - amber: Ámbar
      - rose: Rosa neón
      - ice: Blanco hielo
      - red: Rojo señal
      - coral: Coral
      - orange: Naranja
      - gold: Oro
      - yellow: Amarillo limón
      - mint: Menta
      - emerald: Esmeralda
      - green: Verde eléctrico
      - jade: Jade
      - teal: Turquesa
      - aqua: Aguamarina
      - sky: Azul cielo
      - blue: Azul eléctrico
      - royal: Azul real
      - indigo: Índigo
      - lavender: Lavanda
      - purple: Púrpura
      - magenta: Magenta
      - fuchsia: Fucsia
      - salmon: Salmón
      - peach: Melocotón
      - cream: Crema
      - silver: Plata
      - white: Blanco puro
  - NetworkCustomPalette: '#00E5FF'
    #! $format: colorRgb
    $name: Network - free color
    $name:es-ES: Red - color libre
  - RecycleBinPalette: inherit
    $name: RecycleBin - palette
    $name:es-ES: Papelera - paleta
    $options:
      - inherit: Use panel palette
      - free: Free color palette
      - cyan: Electric cyan
      - violet: Violet
      - lime: Lime
      - amber: Amber
      - rose: Neon pink
      - ice: Ice white
      - red: Signal red
      - coral: Coral
      - orange: Orange
      - gold: Gold
      - yellow: Lemon yellow
      - mint: Mint
      - emerald: Emerald
      - green: Electric green
      - jade: Jade
      - teal: Turquoise
      - aqua: Aquamarine
      - sky: Sky blue
      - blue: Electric blue
      - royal: Royal blue
      - indigo: Indigo
      - lavender: Lavender
      - purple: Purple
      - magenta: Magenta
      - fuchsia: Fuchsia
      - salmon: Salmon
      - peach: Peach
      - cream: Cream
      - silver: Silver
      - white: Pure white
    $options:es-ES:
      - inherit: Heredar de la interfaz
      - free: Paleta de color libre
      - cyan: Cian eléctrico
      - violet: Violeta
      - lime: Lima
      - amber: Ámbar
      - rose: Rosa neón
      - ice: Blanco hielo
      - red: Rojo señal
      - coral: Coral
      - orange: Naranja
      - gold: Oro
      - yellow: Amarillo limón
      - mint: Menta
      - emerald: Esmeralda
      - green: Verde eléctrico
      - jade: Jade
      - teal: Turquesa
      - aqua: Aguamarina
      - sky: Azul cielo
      - blue: Azul eléctrico
      - royal: Azul real
      - indigo: Índigo
      - lavender: Lavanda
      - purple: Púrpura
      - magenta: Magenta
      - fuchsia: Fucsia
      - salmon: Salmón
      - peach: Melocotón
      - cream: Crema
      - silver: Plata
      - white: Blanco puro
  - RecycleBinCustomPalette: '#00E5FF'
    #! $format: colorRgb
    $name: RecycleBin - free color
    $name:es-ES: Papelera - color libre
  $name: Individual section colors
  $name:es-ES: Colores por sección
- Layout:
  - Draggable: true
    $name: Allow dragging
    $name:es-ES: Permitir arrastrar
    $description: Drag the panel using the dots in any section header.
    $description:es-ES: Arrastra el panel desde los puntos de cualquiera de sus cabeceras.
  - Resizable: true
    $name: Allow resizing
    $name:es-ES: Permitir redimensionar
    $description: Drag the lower-right handle. The panel remembers its size.
    $description:es-ES: Arrastra el tirador de la esquina inferior derecha. El panel guarda el tamaño.
  - StartupAnimation: true
    $name: Startup animation
    $name:es-ES: Animación al iniciar
    $description: Show Loading at the center of the saved display before moving to the panel position.
    $description:es-ES: Muestra Cargando en el centro del monitor guardado y se desplaza hasta la ubicación del panel.
  - Position: '1'
    $name: Panel position
    $name:es-ES: Posición del panel
    $options:
      - '0': Top left
      - '1': Top right
      - '2': Bottom left
      - '3': Bottom right
      - '4': Center
      - '5': Remember dragged position
      - '6': Full-height left side
      - '7': Full-height right side
    $options:es-ES:
      - '0': Arriba a la izquierda
      - '1': Arriba a la derecha
      - '2': Abajo a la izquierda
      - '3': Abajo a la derecha
      - '4': Centro
      - '5': Recordar posición arrastrada
      - '6': Lateral izquierdo completo
      - '7': Lateral derecho completo
  $name: Position and dimensions
  $name:es-ES: Posición y dimensiones
- Drives:
  - Density: inherit
    $name: Display density
    $name:es-ES: Modo de visualización
    $options:
      - inherit: Use panel mode
      - full: Full
      - compact: Compact
      - minimal: Minimal
      - micro: Micro (smallest)
    $options:es-ES:
      - inherit: Heredar del panel
      - full: Completo
      - compact: Compacto
      - minimal: Minimalista
      - micro: Micro (mínimo espacio)
  - HoverMotion: true
    $name: Animate drives on hover
    $name:es-ES: Desplazar el disco al pasar el ratón
  $name: Drives
  $name:es-ES: Discos
- Audio:
  - Density: inherit
    $name: Display density
    $name:es-ES: Modo de visualización
    $options:
      - inherit: Use panel mode
      - full: Full
      - compact: Compact
      - minimal: Minimal
      - micro: Micro (smallest)
    $options:es-ES:
      - inherit: Heredar del panel
      - full: Completo
      - compact: Compacto
      - minimal: Minimalista
      - micro: Micro (mínimo espacio)
  - MediaControls: true
    $name: Show media controls
    $name:es-ES: Mostrar controles multimedia
    $description: Show the active media session and playback controls below the mixer.
    $description:es-ES: Muestra la pista y los controles de la sesión multimedia activa debajo del mezclador.
  - BottomView: waveform
    $name: Lower audio area
    $name:es-ES: Zona inferior de audio
    $options:
      - waveform: Music visualizer
      - shortcuts: Windows audio shortcuts
      - hidden: Hidden
    $options:es-ES:
      - waveform: Visualizador de música
      - shortcuts: Accesos de audio de Windows
      - hidden: Oculta
  - Wave: true
    $name: Show and animate the audio waveform
    $name:es-ES: Mostrar y animar la onda de audio
  $name: Audio and multimedia
  $name:es-ES: Audio y multimedia
- Performance:
  - Density: inherit
    $name: Display density
    $name:es-ES: Modo de visualización
    $options:
      - inherit: Use panel mode
      - full: Full
      - compact: Compact
      - minimal: Minimal
      - micro: Micro (smallest)
    $options:es-ES:
      - inherit: Heredar del panel
      - full: Completo
      - compact: Compacto
      - minimal: Minimalista
      - micro: Micro (mínimo espacio)
  - Smooth: true
    $name: Animate gauges
    $name:es-ES: Animar el desplazamiento de los manómetros
  - ShowProcesses: true
    $name: Show process list
    $name:es-ES: Mostrar la lista de procesos
  $name: Performance
  $name:es-ES: Rendimiento
- Network:
  - Density: inherit
    $name: Display density
    $name:es-ES: Modo de visualización
    $options:
      - inherit: Use panel mode
      - full: Full
      - compact: Compact
      - minimal: Minimal
      - micro: Micro (smallest)
    $options:es-ES:
      - inherit: Heredar del panel
      - full: Completo
      - compact: Compacto
      - minimal: Minimalista
      - micro: Micro (mínimo espacio)
  - View: integrated
    $name: Network view
    $name:es-ES: Vista de Red
    $description: The integrated indicator shows traffic in the monitor header. Click it to see the history.
    $description:es-ES: El indicador integrado muestra el tráfico en la cabecera del monitor. Púlsalo para ver el historial.
    $options:
      - integrated: Integrated indicator
      - card: Separate card
      - hidden: Hidden
    $options:es-ES:
      - integrated: Indicador integrado
      - card: Tarjeta independiente
      - hidden: Oculto
  $name: Network
  $name:es-ES: Red
- RecycleBin:
  - Density: inherit
    $name: Display density
    $name:es-ES: Modo de visualización
    $options:
      - inherit: Use panel mode
      - full: Full
      - compact: Compact
      - minimal: Minimal
      - micro: Micro (smallest)
    $options:es-ES:
      - inherit: Heredar del panel
      - full: Completo
      - compact: Compacto
      - minimal: Minimalista
      - micro: Micro (mínimo espacio)
  - Flash: true
    $name: Flash when emptying the Recycle Bin
    $name:es-ES: Destello al vaciar la papelera
  $name: Recycle Bin
  $name:es-ES: Papelera
- Temperatures:
  - Provider: automatic
    $name: Source
    $name:es-ES: Fuente
    $description: In LibreHardwareMonitor, enable Options → Log Sensors to write local CSV files.
    $description:es-ES: Para LibreHardwareMonitor .NET 10 activa Options → Log Sensors y usa su registro local.
    $options:
      - automatic: Detect HWiNFO automatically
      - alternative: LibreHardwareMonitor and Windows sensors
      - native: Windows and NVIDIA driver only
      - off: Hide temperatures
    $options:es-ES:
      - automatic: Detectar HWiNFO automáticamente
      - alternative: LibreHardwareMonitor y sensores de Windows (sin HWiNFO)
      - native: Solo Windows y controlador NVIDIA
      - off: Ocultar temperaturas
  - LibreLogFolder: ''
    $name: LibreHardwareMonitor log folder
    $name:es-ES: Carpeta del registro de LibreHardwareMonitor
    $description: Folder containing the CSV files. Leave it empty for automatic detection.
    $description:es-ES: Carpeta que contiene LibreHardwareMonitor.exe y los CSV. Déjala vacía para detección automática.
  - LibreBoardSensor: 0
    $name: LibreHardwareMonitor motherboard sensor
    $name:es-ES: Sensor de placa en LibreHardwareMonitor
    $description: Use 0 for detection by name. Enter a channel number only if you have identified the motherboard sensor on your NCT6798D.
    $description:es-ES: 0 detecta el sensor por nombre. Si aparece como Temperature #2 en el NCT6798D, escribe 2 para usar ese canal.
  $name: Advanced - sensors
  $name:es-ES: Avanzado - sensores
- Sounds:
  - Startup: true
    $name: Startup sound
    $name:es-ES: Sonido al iniciar
  - OpenDrive: true
    $name: Sound when opening a drive
    $name:es-ES: Sonido al abrir un disco
  - EmptyBin: true
    $name: Sound when emptying the Recycle Bin
    $name:es-ES: Sonido al vaciar la Papelera
  $name: Advanced - sounds
  $name:es-ES: Avanzado - sonidos
*/
// ==/WindhawkModSettings==

#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <iphlpapi.h>
#include <netlistmgr.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Media.Control.h>
#include <mmsystem.h>
#include <commctrl.h>
#include <shellapi.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <audiopolicy.h>
#include <audioclient.h>
#include <mmreg.h>
#include <functiondiscoverykeys_devpkey.h>
#include <pdh.h>
#include <powrprof.h>
#include <pdhmsg.h>
#include <algorithm>
#include <string>
#include <vector>
#include <atomic>
#include <cmath>
#include <cwctype>
#include <map>
#include <array>
#include <sstream>
#include <locale>
#include <cstring>
#include <ctime>
#include <mutex>
#include <optional>
#include <winioctl.h>
#include <wbemidl.h>
#include <tlhelp32.h>
#include <psapi.h>

struct SessionMeter : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetPeakValue(float*) = 0;
};
constexpr GUID sessionMeterId{0xc02216f6,
                              0x8c67,
                              0x4b5b,
                              {0x9d, 0x00, 0xd7, 0x35, 0x8c, 0x0d, 0xf0, 0x0e}};
struct AudioPolicy : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetMixFormat(PCWSTR, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDeviceFormat(PCWSTR, INT, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE ResetDeviceFormat(PCWSTR) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDeviceFormat(PCWSTR, INT, INT) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProcessingPeriod(PCWSTR,
                                                          INT,
                                                          INT64*,
                                                          INT64*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetProcessingPeriod(PCWSTR, INT64*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetShareMode(PCWSTR, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetShareMode(PCWSTR, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyValue(PCWSTR,
                                                       const PROPERTYKEY&,
                                                       PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetPropertyValue(PCWSTR,
                                                       const PROPERTYKEY&,
                                                       PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDefaultEndpoint(PCWSTR, ERole) = 0;
};
constexpr GUID policyClass{0x870af99c,
                           0x171d,
                           0x4f9e,
                           {0xaf, 0x0d, 0xe6, 0x3d, 0xf4, 0x0c, 0x2b, 0xc9}};
constexpr GUID policyInterface{
    0xf8679f50,
    0x850a,
    0x41cf,
    {0x9c, 0x72, 0x43, 0x0f, 0x29, 0x02, 0x90, 0xc8}};
constexpr PROPERTYKEY formFactor{
    {0x1da5d803,
     0xd492,
     0x4edd,
     {0x8c, 0x23, 0xe0, 0xc0, 0xff, 0xee, 0x7f, 0x0e}},
    0};
bool panelEnglish = false;

bool ReadPanelLanguage() {
    PCWSTR setting = Wh_GetStringSetting(L"Language");
    const std::wstring_view preference = setting ? setting : L"";
    const bool english =
        preference == L"en" ||
        (preference != L"es" &&
         PRIMARYLANGID(GetUserDefaultUILanguage()) != LANG_SPANISH);
    if (setting)
        Wh_FreeStringSetting(setting);
    return english;
}

const wchar_t* UiText(const wchar_t* spanish, const wchar_t* english) {
    return panelEnglish ? english : spanish;
}

constexpr wchar_t windowClass[] = L"Windhawk.DesktopControlPanel";
COLORREF background = RGB(6, 13, 24);
COLORREF textColor = RGB(230, 250, 255);
COLORREF accent = RGB(0, 229, 255);
COLORREF secondary = RGB(155, 186, 202);
constexpr UINT updateColors = WM_APP + 1;
int gaugeValues[]{-1, -1, -1};
double gaugeMotion[]{-1, -1, -1};
COLORREF ramAccent = RGB(199, 125, 255), gpuAccent = RGB(185, 246, 95);
bool motion = true, waveMuted = true;
SessionMeter* waveMeter{};
std::wstring waveEndpoint;
float wave[32]{};
ULONGLONG binFlashUntil{};
HFONT gaugeFont{}, symbolFont{};
constexpr int performanceWidth = 516;
constexpr int audioWidth = 380;
constexpr int panelGap = 8;
constexpr RECT gaugeArea{0, 39, performanceWidth, 216};
constexpr wchar_t hostClass[] = L"Windhawk.DesktopControlPanel.Frame";
HWND panelHost{}, panelBackdrop{};
constexpr wchar_t backdropClass[] = L"Windhawk.DesktopControlPanel.Backdrop";
constexpr COLORREF transparentPixel = RGB(255, 0, 255);
HBRUSH solidBrush{};
int backdropOpacity = 100;
bool driveMotion = true, showWave = true, showProcesses = true,
     binAnimation = true;
bool textOnly = false, transparentOutline = false;
enum class TextLegibility { clean, outline, shadow, backing };
TextLegibility textLegibility = TextLegibility::outline;
int legibilityOpacity = 65;
std::wstring typographyFace = L"Segoe UI";
int typographyWeight = FW_NORMAL, typographySize = 100, outlineWidth = 1, shadowStrength = 75;
int typographyQuality = ANTIALIASED_QUALITY;
bool autoTextContrast = true;
std::wstring TypographySetting(const wchar_t* key) {
    const auto value = Wh_GetStringSetting(key);
    std::wstring result = value ? value : L"";
    if (value) Wh_FreeStringSetting(value);
    return result;
}
void ReadTypography() {
    const auto face = TypographySetting(L"Typography.Font");
    typographyFace = face == L"arial" ? L"Arial" : face == L"tahoma" ? L"Tahoma" :
        face == L"verdana" ? L"Verdana" : face == L"bahnschrift" ? L"Bahnschrift" :
        face == L"consolas" ? L"Consolas" : face == L"calibri" ? L"Calibri" : L"Segoe UI";
    const auto weight = TypographySetting(L"Typography.Weight");
    typographyWeight = weight == L"light" ? FW_LIGHT : weight == L"medium" ? FW_MEDIUM :
        weight == L"semibold" ? FW_SEMIBOLD : weight == L"bold" ? FW_BOLD : FW_NORMAL;
    typographySize = std::clamp(Wh_GetIntSetting(L"Typography.Size"), 80, 150);
    const auto smoothing = TypographySetting(L"Typography.Smoothing");
    typographyQuality = smoothing == L"none" ? NONANTIALIASED_QUALITY :
        smoothing == L"cleartype" ? CLEARTYPE_QUALITY : ANTIALIASED_QUALITY;
    const auto effect = TypographySetting(L"Typography.TextLegibility");
    textLegibility = effect == L"clean" ? TextLegibility::clean : effect == L"shadow" ? TextLegibility::shadow :
        effect == L"backing" ? TextLegibility::backing : TextLegibility::outline;
    outlineWidth = std::clamp(Wh_GetIntSetting(L"Typography.OutlineWidth"), 1, 3);
    shadowStrength = std::clamp(Wh_GetIntSetting(L"Typography.ShadowStrength"), 0, 100);
    legibilityOpacity = std::clamp(Wh_GetIntSetting(L"Typography.LegibilityOpacity"), 0, 100);
    autoTextContrast = Wh_GetIntSetting(L"Typography.AutoContrast") != 0;
    const auto profile = TypographySetting(L"Typography.Profile");
    if (profile == L"original" || profile == L"crisp" || profile == L"contrast" ||
        profile == L"future" || profile == L"transparent") {
        typographyFace = profile == L"future" ? L"Bahnschrift" : L"Segoe UI";
        typographyWeight = profile == L"contrast" ? FW_SEMIBOLD : FW_NORMAL;
        typographySize = profile == L"original" ? 100 : 110;
        typographyQuality = ANTIALIASED_QUALITY;
        autoTextContrast = true;
        outlineWidth = profile == L"contrast" ? 2 : 1;
        shadowStrength = 80;
        legibilityOpacity = profile == L"contrast" ? 85 : 65;
        textLegibility = profile == L"original" || profile == L"crisp" ? TextLegibility::clean :
            profile == L"transparent" ? TextLegibility::backing : TextLegibility::outline;
    }
}
enum class AudioBottom { waveform, shortcuts, hidden };
AudioBottom audioBottom = AudioBottom::waveform;
IAudioClient* loopClient{};
IAudioCaptureClient* loopCapture{};
WAVEFORMATEX* loopFormat{};
std::array<float, 96> pcmLow{}, pcmHigh{};
bool pcmReady = false;
ULONGLONG nextLoopRetry = 0;
void StopLoopback();
void EnsureLoopback();
void ClearPixelFonts();
enum class Skin {
    custom,
    neon,
    orbital,
    terminal,
    reactor,
    core,
    patrol,
    glass,
    mesh,
    pulse
};
constexpr size_t historySamples = 30;
std::array<std::array<int, historySamples>, 3> loadHistory{};
size_t historyCount = 0;
bool dashboardProcesses = false;
Skin skin = Skin::custom;
bool resizable = true;
int extraWidth = 0, extraHeight = 0;
int widthScale = 100, heightScale = 100;
int panelDpi = 96;
bool movingPanel = false;
HFONT controlFont{};
constexpr UINT refreshPanelDpi = WM_APP + 40;

void MapPanelDrawing(HDC dc, const RECT& physical, int width, int height) {
    SetMapMode(dc, MM_ANISOTROPIC);
    SetWindowExtEx(dc, width, height, nullptr);
    SetViewportExtEx(dc, physical.right - physical.left,
                     physical.bottom - physical.top, nullptr);
    SetViewportOrgEx(dc, physical.left, physical.top, nullptr);
}
enum class ResizeAxis { both, width, height };
ResizeAxis resizeAxis = ResizeAxis::both;
constexpr int minWidthAdjustment = -138, minHeightAdjustment = -110;
int ScaleX(int value) {
    return MulDiv(value, widthScale * panelDpi, 9600);
}
int ScaleY(int value) {
    return MulDiv(value, heightScale * panelDpi, 9600);
}
int LogicalX(int value) {
    return MulDiv(value, 9600, widthScale * panelDpi);
}
int LogicalY(int value) {
    return MulDiv(value, 9600, heightScale * panelDpi);
}
RECT PixelRect(RECT rect) {
    return {ScaleX(rect.left), ScaleY(rect.top), ScaleX(rect.right),
            ScaleY(rect.bottom)};
}
void InvalidateCard(HWND window, const RECT& logical) {
    const auto pixel = PixelRect(logical);
    InvalidateRect(window, &pixel, FALSE);
}
int minimumPanelWidth = 0, minimumPanelHeight = 0;
bool sizingPanel = false;
POINT resizeOrigin{};
int resizeOriginalWidth{}, resizeOriginalHeight{};
COLORREF sectionColors[5]{};
HFONT overlayFont{}, overlayGaugeFont{}, captionFont{};
void UpdateBackdrop();
bool draggable = true;
int panelAnchor = 1, configuredAnchor = -1;
int sideScroll = 0, sideScrollMax = 0, sideViewport = 0, sideContent = 0;
constexpr int sideRailWidth = 22;
bool SideLayout() { return panelAnchor == 6 || panelAnchor == 7; }
bool playStartupAnimation = true, deferPanelShow = false;
bool startupSound = true, driveSound = true, binSound = true;
HWND startupWindow{};
constexpr wchar_t startupClass[] = L"Windhawk.DesktopControlPanel.Startup";
ULONGLONG animationStart{};
RECT startupArea{};
int startupPhase = 0;
void ApplyLayout();
RECT waveArea{12, 432, 368, 523};
RECT binStatusArea{12, 48, 368, 83};

struct Card {
    const wchar_t* name;
    const wchar_t* key;
    HWND window{}, list{}, label{}, slider{}, mute{}, sessions{},
        sessionSlider{}, sessionMute{};
    bool folded{}, onTop{};
    int height;
};
Card cards[] = {{.name = L"Discos", .key = L"Disks", .height = 359},
                {.name = L"Audio", .key = L"Audio", .height = 523},
                {.name = L"Papelera", .key = L"Bin", .height = 152},
                {.name = L"Rendimiento", .key = L"Performance", .height = 345},
                {.name = L"Red", .key = L"Network", .height = 151}};
constexpr int driveWidth = performanceWidth;

constexpr int driveRowHeight = 75;
// Display density changes layout, never the font size.
enum class Density { inherit = -1, full = 0, compact = 1, minimal = 2, micro = 3 };
Density panelDensity = Density::full;
std::array<Density, 5> cardDensity{Density::inherit, Density::inherit,
    Density::inherit, Density::inherit, Density::inherit};
Density ReadDensity(const wchar_t* key, bool allowInherit) {
    const auto v = Wh_GetStringSetting(key);
    const std::wstring name = v ? v : L"";
    if (v) Wh_FreeStringSetting(v);
    if (name == L"full") return Density::full;
    if (name == L"compact") return Density::compact;
    if (name == L"minimal") return Density::minimal;
    if (name == L"micro") return Density::micro;
    return allowInherit ? Density::inherit : Density::full;
}
void ReadDensities() {
    // Keep menu selections across reloads; a changed settings value wins.
    const wchar_t* keys[]{L"Appearance.Density", L"Drives.Density", L"Audio.Density",
        L"RecycleBin.Density", L"Performance.Density", L"Network.Density"};
    const wchar_t* saved[]{L"DensityPanel", L"DensityDrives", L"DensityAudio",
        L"DensityBin", L"DensityPerformance", L"DensityNetwork"};
    for (int i = 0; i < 6; ++i) {
        const auto configured = ReadDensity(keys[i], i != 0);
        const auto settingKey = std::wstring(saved[i]) + L"Setting";
        const int previous = Wh_GetIntValue(settingKey.c_str(), -99);
        int effective = static_cast<int>(configured);
        if (previous == effective)
            effective = std::clamp(Wh_GetIntValue(saved[i], effective), i ? -1 : 0, 3);
        else {
            Wh_SetIntValue(settingKey.c_str(), effective);
            Wh_SetIntValue(saved[i], effective);
        }
        if (i == 0) panelDensity = static_cast<Density>(effective);
        else cardDensity[i - 1] = static_cast<Density>(effective);
    }
}
Density Mode(const Card& card) {
    const auto d = cardDensity[&card - cards];
    return d == Density::inherit ? panelDensity : d;
}
bool MicroLayout() {
    // Use the narrow stack only when the four primary sections are Micro.
    // A user-selected larger section retains its original layout and controls.
    for (int i = 0; i < 4; ++i)
        if (Mode(cards[i]) != Density::micro) return false;
    return true;
}
int MicroCardWidth() {
    // Dense technical skins need less padding; curved skins retain breathing room.
    switch (skin) {
        case Skin::custom:   return 300;
        case Skin::neon:     return 312;
        case Skin::orbital:  return 336;
        case Skin::terminal: return 300;
        case Skin::reactor:  return 320;
        case Skin::core:     return 320;
        case Skin::patrol:   return 320;
        case Skin::glass:    return 336;
        case Skin::mesh:     return 308;
        case Skin::pulse:    return 312;
    }
    return 320;
}
bool ScrollableLayout() { return SideLayout() || MicroLayout(); }
bool HasMixer(Density d) { return d == Density::full || d == Density::compact; }
int ReducedRadius() {
    switch (skin) {
        case Skin::terminal: return 1;
        case Skin::mesh: return 3;
        case Skin::neon: return 4;
        case Skin::patrol: return 5;
        case Skin::orbital: return 18;
        case Skin::glass: return 16;
        case Skin::reactor: return 6;
        case Skin::core: return 12;
        case Skin::pulse: return 10;
        default: return 8;
    }
}
int DriveRowHeight() {
    const auto d = Mode(cards[0]);
    return d == Density::full ? driveRowHeight : d == Density::compact ? 48 : d == Density::micro ? 25 : 30;
}

int hoveredDrive = -1;
struct DriveRow {
    std::wstring path;
    std::wstring title;
    std::wstring usage;
    double fraction = -1;
    bool operator==(const DriveRow&) const = default;
};
std::vector<DriveRow> drives;
struct Output {
    std::wstring id, name;
    bool operator==(const Output&) const = default;
};
std::vector<Output> outputs;
struct Session {
    std::wstring name, id;
    DWORD pid;
    bool playing;
};
std::vector<Session> sessions;
constexpr int mixerRowHeight = 27;
constexpr int minimumMixerRows = 4;
int MixerRows(size_t count) {
    return std::max(minimumMixerRows, static_cast<int>(count));
}
int MixerRows() { return MixerRows(sessions.size()); }
int MixerRowPixels() {
    // Round down per row so the scaled list always fits all rows.
    return std::max(1, mixerRowHeight * heightScale * panelDpi / 9600);
}
RECT mixerFrameArea{};
IMMDeviceEnumerator* audio{};
constexpr UINT mediaUpdated = WM_APP + 2;
constexpr int mediaTitleId = 61, previousMediaId = 62, playMediaId = 63,
              nextMediaId = 64;
enum class MediaCommand { previous, toggle, next };
struct MediaState {
    std::wstring title;
    bool available = false, playing = false, previous = false, toggle = false,
         next = false, nativeKeys = false;
    bool operator==(const MediaState&) const = default;
};
std::atomic<bool> mediaVisible{false};
bool mediaEnabled = true;
std::mutex mediaMutex;
MediaState mediaState;
std::vector<MediaCommand> mediaCommands;
HANDLE mediaStop{}, mediaWake{}, mediaThread{};
INetworkListManager* networkManager{};
enum class NetworkView { integrated, card, hidden };
NetworkView networkView = NetworkView::integrated;
bool NetworkAsCard() {
    return networkView == NetworkView::card ||
        (networkView == NetworkView::integrated && (SideLayout() || MicroLayout()));
}
constexpr wchar_t networkDetailsClass[] =
    L"Windhawk.DesktopControlPanel.NetworkDetails";
HWND networkDetails{};
bool networkDetailsRegistered = false;
constexpr size_t networkHistorySize = 24;
std::array<std::pair<ULONGLONG, ULONGLONG>, networkHistorySize>
    networkHistory{};
size_t networkHistoryCount = 0;
void UpdateNetworkIndicator();
void ToggleNetworkDetails(HWND source);
enum class NetworkStatus { unknown, offline, local, internet };
struct NetworkReading {
    std::wstring adapter;
    NetworkStatus state = NetworkStatus::unknown;
    std::optional<ULONGLONG> rx, tx;
    bool operator==(const NetworkReading&) const = default;
};
NetworkReading networkReading;
NET_IFINDEX sampledAdapter{};
ULONGLONG sampledIn{}, sampledOut{}, networkTick{};
HFONT font{};
HBRUSH brush{};
HANDLE thread{};
HANDLE temperatureStop{};
HANDLE temperatureThread{};
enum class TemperatureProvider { automatic, alternative, native, off };
std::atomic<int> libreBoardSensor{0};
std::atomic<TemperatureProvider> temperatureProvider{
    TemperatureProvider::automatic};
struct SensorValue {
    std::wstring name;
    double value{};
    bool operator==(const SensorValue&) const = default;
};
struct Temperatures {
    std::vector<SensorValue> frequency, fans, voltage;
    bool hwinfoDetected = false;
    std::optional<int> cpu, ram, gpu, motherboard;
    std::map<wchar_t, int> disks;
};
std::mutex temperatureMutex;
std::wstring libreLogFolder;
Temperatures measuredTemperatures;
Temperatures temperatures;
std::wstring stereoMixId;
struct ProcessSample {
    std::wstring name;
    double cpu{};
    ULONGLONG ram{};
    double gpu{};
};
std::map<DWORD, std::pair<ULONGLONG, ULONGLONG>> previousProcesses;
std::vector<std::pair<std::wstring, std::wstring>> processRows[3];
DWORD threadId{};
std::atomic<bool> stopping{};
bool allFolded{}, restoring{};
ULONGLONG prevIdle{}, prevTotal{};
PDH_HQUERY gpuQuery{};
PDH_HCOUNTER gpuCounter{};

int Load(const Card& card, const wchar_t* field, int fallback) {
    return Wh_GetIntValue((std::wstring(card.key) + field).c_str(), fallback);
}
void Save(const Card& card, const wchar_t* field, int value) {
    Wh_SetIntValue((std::wstring(card.key) + field).c_str(), value);
}
bool Open(HWND owner, const wchar_t* target) {
    if (reinterpret_cast<INT_PTR>(ShellExecuteW(owner, L"open", target, nullptr,
                                                nullptr, SW_SHOWNORMAL)) > 32)
        return true;
    MessageBoxW(
        owner,
        UiText(L"Windows no pudo abrir este destino.",
               L"Windows could not open this location."),
        UiText(L"Panel de control del escritorio", L"Desktop Control Center"),
        MB_OK | MB_ICONWARNING);
    return false;
}

bool PlayEvent(const wchar_t* event) {
    return PlaySoundW(event, nullptr,
                      SND_ALIAS | SND_ASYNC | SND_NODEFAULT | SND_NOSTOP |
                          SND_SYSTEM) != FALSE;
}

void OpenDrive(HWND owner, const wchar_t* path) {
    if (Open(owner, path) && driveSound)
        PlayEvent(L"SystemAsterisk");
}

COLORREF ReadColor(const wchar_t* name, COLORREF fallback) {
    const auto setting = Wh_GetStringSetting(name);
    std::wstring data = setting ? setting : L"";
    if (setting)
        Wh_FreeStringSetting(setting);
    if (data.size() != 7 || data.front() != L'#')
        return fallback;
    unsigned color = 0;
    for (size_t i = 1; i < data.size(); i++) {
        const auto digit = std::towupper(data[i]);
        if (digit >= L'0' && digit <= L'9')
            color = (color << 4) + (digit - L'0');
        else if (digit >= L'A' && digit <= L'F')
            color = (color << 4) + (digit - L'A' + 10);
        else
            return fallback;
    }
    const auto parsed =
        RGB((color >> 16) & 255, (color >> 8) & 255, color & 255);
    return parsed == transparentPixel ? RGB(254, 0, 255) : parsed;
}
COLORREF Tint(COLORREF base, COLORREF overlay, int percent) {
    auto mix = [percent](int a, int b) {
        return (a * (100 - percent) + b * percent) / 100;
    };
    return RGB(mix(GetRValue(base), GetRValue(overlay)),
               mix(GetGValue(base), GetGValue(overlay)),
               mix(GetBValue(base), GetBValue(overlay)));
}
COLORREF PaletteAccent(const wchar_t* key, COLORREF fallback) {
    const auto value = Wh_GetStringSetting(key);
    std::wstring name = value ? value : L"";
    if (value)
        Wh_FreeStringSetting(value);
    if (name == L"free")
        {
        std::wstring colorKey = key;
        const auto dot = colorKey.rfind(L'.');
        if (dot != std::wstring::npos)
            colorKey.replace(colorKey.size() - 7, 7, L"CustomPalette");
        return ReadColor(colorKey.c_str(), fallback);
    }
    if (name == L"cyan")
        return RGB(0, 229, 255);
    if (name == L"violet")
        return RGB(199, 125, 255);
    if (name == L"lime")
        return RGB(185, 246, 95);
    if (name == L"amber")
        return RGB(255, 195, 86);
    if (name == L"rose")
        return RGB(255, 100, 173);
    if (name == L"ice")
        return RGB(226, 246, 255);
    if (name == L"red") return RGB(255, 83, 102);
    if (name == L"coral") return RGB(255, 130, 115);
    if (name == L"orange") return RGB(255, 154, 69);
    if (name == L"gold") return RGB(255, 209, 102);
    if (name == L"yellow") return RGB(247, 236, 101);
    if (name == L"mint") return RGB(114, 230, 181);
    if (name == L"emerald") return RGB(56, 217, 150);
    if (name == L"green") return RGB(102, 244, 122);
    if (name == L"jade") return RGB(86, 201, 164);
    if (name == L"teal") return RGB(70, 224, 210);
    if (name == L"aqua") return RGB(158, 245, 226);
    if (name == L"sky") return RGB(128, 216, 255);
    if (name == L"blue") return RGB(110, 168, 255);
    if (name == L"royal") return RGB(129, 148, 255);
    if (name == L"indigo") return RGB(162, 160, 255);
    if (name == L"lavender") return RGB(209, 185, 255);
    if (name == L"purple") return RGB(178, 138, 250);
    if (name == L"magenta") return RGB(241, 107, 223);
    if (name == L"fuchsia") return RGB(255, 120, 200);
    if (name == L"salmon") return RGB(255, 166, 160);
    if (name == L"peach") return RGB(255, 208, 172);
    if (name == L"cream") return RGB(245, 231, 198);
    if (name == L"silver") return RGB(193, 206, 220);
    if (name == L"white") return RGB(255, 255, 255);
    return fallback;
}
Skin ReadSkin() {
    const auto value = Wh_GetStringSetting(L"Appearance.Skin");
    const std::wstring name = value ? value : L"";
    if (value)
        Wh_FreeStringSetting(value);
    if (name == L"neon")
        return Skin::neon;
    if (name == L"orbital")
        return Skin::orbital;
    if (name == L"terminal")
        return Skin::terminal;
    if (name == L"reactor")
        return Skin::reactor;
    if (name == L"core")
        return Skin::core;
    if (name == L"patrol")
        return Skin::patrol;
    if (name == L"glass")
        return Skin::glass;
    if (name == L"mesh")
        return Skin::mesh;
    if (name == L"pulse")
        return Skin::pulse;
    return Skin::custom;
}

void ApplySkinColors() {
    switch (skin) {
        case Skin::neon:
            background = RGB(25, 7, 13);
            accent = RGB(255, 64, 88);
            textColor = RGB(255, 242, 246);
            secondary = RGB(224, 175, 182);
            ramAccent = RGB(255, 121, 129);
            gpuAccent = RGB(255, 198, 147);
            break;
        case Skin::orbital:
            background = RGB(7, 20, 34);
            accent = RGB(125, 215, 255);
            textColor = RGB(235, 249, 255);
            secondary = RGB(167, 203, 225);
            ramAccent = RGB(144, 173, 244);
            gpuAccent = RGB(184, 245, 233);
            break;
        case Skin::terminal:
            background = RGB(12, 21, 29);
            accent = RGB(151, 227, 217);
            textColor = RGB(237, 249, 250);
            secondary = RGB(169, 201, 207);
            ramAccent = RGB(168, 195, 245);
            gpuAccent = RGB(194, 229, 169);
            break;
        case Skin::reactor:
            background = RGB(33, 16, 6);
            accent = RGB(255, 183, 58);
            textColor = RGB(255, 244, 218);
            secondary = RGB(229, 192, 137);
            ramAccent = RGB(255, 121, 73);
            gpuAccent = RGB(249, 231, 124);
            break;
        case Skin::core:
            background = RGB(17, 11, 18);
            accent = RGB(255, 191, 82);
            textColor = RGB(255, 247, 226);
            secondary = RGB(230, 189, 151);
            ramAccent = RGB(255, 99, 110);
            gpuAccent = RGB(121, 225, 249);
            break;
        case Skin::patrol:
            background = RGB(6, 17, 25);
            accent = RGB(78, 215, 255);
            textColor = RGB(229, 246, 255);
            secondary = RGB(144, 178, 204);
            ramAccent = RGB(103, 173, 255);
            gpuAccent = RGB(255, 112, 110);
            break;
        case Skin::glass:
            background = RGB(23, 31, 45);
            accent = RGB(141, 205, 252);
            textColor = RGB(244, 248, 255);
            secondary = RGB(187, 203, 225);
            ramAccent = RGB(199, 180, 251);
            gpuAccent = RGB(159, 222, 215);
            break;
        case Skin::mesh:
            background = RGB(12, 21, 17);
            accent = RGB(181, 240, 117);
            textColor = RGB(238, 250, 231);
            secondary = RGB(174, 199, 164);
            ramAccent = RGB(137, 214, 129);
            gpuAccent = RGB(248, 225, 132);
            break;
        case Skin::pulse:
            background = RGB(13, 10, 31);
            accent = RGB(207, 122, 255);
            textColor = RGB(243, 237, 255);
            secondary = RGB(185, 166, 224);
            ramAccent = RGB(246, 108, 170);
            gpuAccent = RGB(99, 215, 255);
            break;
        case Skin::custom:
            break;
    }
}
void UpdateColors() {
    ReadDensities();
    const auto previousSkin = skin;
    skin = ReadSkin();
    if (skin != previousSkin) {
        dashboardProcesses = false;
        historyCount = 0;
    }
    background = ReadColor(L"Colors.Background", RGB(6, 13, 24));
    textColor = ReadColor(L"Colors.Text", RGB(230, 250, 255));
    secondary = ReadColor(L"Colors.Secondary", RGB(155, 186, 202));
    accent = ReadColor(L"Colors.Accent", RGB(0, 229, 255));
    ramAccent = ReadColor(L"Colors.RamAccent", RGB(199, 125, 255));
    gpuAccent = ReadColor(L"Colors.GpuAccent", RGB(185, 246, 95));
    if (skin != Skin::custom)
        ApplySkinColors();
    if (skin != Skin::custom && Wh_GetIntSetting(L"Colors.OverrideSkinColors")) {
        background = ReadColor(L"Colors.Background", background);
        textColor = ReadColor(L"Colors.Text", textColor);
        secondary = ReadColor(L"Colors.Secondary", secondary);
        ramAccent = ReadColor(L"Colors.RamAccent", ramAccent);
        gpuAccent = ReadColor(L"Colors.GpuAccent", gpuAccent);
    }
    const auto skinAccent = accent;
    accent = PaletteAccent(L"Colors.Palette", accent);
    if (accent != skinAccent && !Wh_GetIntSetting(L"Colors.OverrideSkinColors")) {
        ramAccent = Tint(accent, RGB(242, 245, 255), 25);
        gpuAccent = Tint(accent, RGB(7, 18, 31), 18);
    }
    sectionColors[0] = PaletteAccent(L"SectionColors.DrivesPalette", accent);
    sectionColors[1] = PaletteAccent(L"SectionColors.AudioPalette", accent);
    sectionColors[2] = PaletteAccent(L"SectionColors.RecycleBinPalette", accent);
    sectionColors[3] = PaletteAccent(L"SectionColors.PerformancePalette", accent);
    sectionColors[4] = PaletteAccent(L"SectionColors.NetworkPalette", accent);
    textOnly = Wh_GetIntSetting(L"Appearance.TextOnly") != 0;
    ReadTypography();
    ClearPixelFonts();
    transparentOutline =
        Wh_GetIntSetting(L"Appearance.TransparentOutline") != 0;
    libreBoardSensor = Wh_GetIntSetting(L"Temperatures.LibreBoardSensor");
    const auto folderSetting =
        Wh_GetStringSetting(L"Temperatures.LibreLogFolder");
    {
        std::lock_guard lock(temperatureMutex);
        libreLogFolder = folderSetting ? folderSetting : L"";
    }
    if (folderSetting)
        Wh_FreeStringSetting(folderSetting);
    const auto sourceSetting = Wh_GetStringSetting(L"Temperatures.Provider");
    const std::wstring source = sourceSetting ? sourceSetting : L"";
    if (sourceSetting)
        Wh_FreeStringSetting(sourceSetting);
    temperatureProvider = source == L"off"      ? TemperatureProvider::off
                          : source == L"native" ? TemperatureProvider::native
                          : source == L"alternative"
                              ? TemperatureProvider::alternative
                              : TemperatureProvider::automatic;
    motion = Wh_GetIntSetting(L"Performance.Smooth") != 0;
    showProcesses = Wh_GetIntSetting(L"Performance.ShowProcesses") != 0;
    draggable = Wh_GetIntSetting(L"Layout.Draggable") != 0;
    resizable = Wh_GetIntSetting(L"Layout.Resizable") != 0;
    driveMotion = Wh_GetIntSetting(L"Drives.HoverMotion") != 0;
    showWave = Wh_GetIntSetting(L"Audio.Wave") != 0;
    mediaEnabled = Wh_GetIntSetting(L"Audio.MediaControls") != 0;
    const auto bottomSetting = Wh_GetStringSetting(L"Audio.BottomView");
    const std::wstring bottom = bottomSetting ? bottomSetting : L"";
    if (bottomSetting)
        Wh_FreeStringSetting(bottomSetting);
    audioBottom = bottom == L"shortcuts" ? AudioBottom::shortcuts
                : bottom == L"hidden" ? AudioBottom::hidden
                                        : AudioBottom::waveform;
    if (!showWave || audioBottom != AudioBottom::waveform)
        StopLoopback();
    const auto view = Wh_GetStringSetting(L"Network.View");
    std::wstring networkMode = view ? view : L"";
    if (view)
        Wh_FreeStringSetting(view);
    networkView = networkMode == L"card"     ? NetworkView::card
                  : networkMode == L"hidden" ? NetworkView::hidden
                                             : NetworkView::integrated;
    if (networkView != NetworkView::integrated && networkDetails)
        ShowWindow(networkDetails, SW_HIDE);
    binAnimation = Wh_GetIntSetting(L"RecycleBin.Flash") != 0;
    backdropOpacity =
        std::clamp(Wh_GetIntSetting(L"Appearance.Opacity"), 0, 100);
    const auto position = Wh_GetStringSetting(L"Layout.Position");
    const int selected = position && position[0] >= L'0' &&
                                 position[0] <= L'7' && position[1] == 0
                             ? position[0] - L'0'
                             : 1;
    if (configuredAnchor < 0) {
        const int previousSetting =
            Wh_GetIntValue(L"PanelConfiguredAnchor", -1);
        const int lastPosition = Wh_GetIntValue(L"PanelAnchor", -1);
        if (previousSetting == selected && lastPosition >= 0 &&
            lastPosition <= 7)
            panelAnchor = lastPosition;
        else if (selected < 6 && previousSetting == -1 &&
                 Wh_GetIntValue(L"PanelX", INT_MIN) != INT_MIN &&
                 Wh_GetIntValue(L"PanelY", INT_MIN) != INT_MIN)
            panelAnchor = 5;
        else
            panelAnchor = selected;
    } else if (configuredAnchor != selected) {
        sideScroll = 0;
        panelAnchor = selected;
        Wh_SetIntValue(L"PanelAnchor", panelAnchor);
        Wh_SetIntValue(L"PanelConfiguredAnchor", selected);
    }
    configuredAnchor = selected;
    playStartupAnimation = Wh_GetIntSetting(L"Layout.StartupAnimation") != 0;
    startupSound = Wh_GetIntSetting(L"Sounds.Startup") != 0;
    driveSound = Wh_GetIntSetting(L"Sounds.OpenDrive") != 0;
    binSound = Wh_GetIntSetting(L"Sounds.EmptyBin") != 0;
    if (position)
        Wh_FreeStringSetting(position);
    if (brush)
        DeleteObject(brush);
    if (solidBrush)
        DeleteObject(solidBrush);
    brush = CreateSolidBrush(transparentPixel);
    solidBrush = CreateSolidBrush(background);
    if (panelHost)
        ApplyLayout();
    for (auto& card : cards)
        if (card.window)
            RedrawWindow(card.window, nullptr, nullptr,
                         RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
}

HWND Control(Card& card,
             const wchar_t* cls,
             const wchar_t* label,
             DWORD style,
             int x,
             int y,
             int w,
             int h,
             int id) {
    if (wcscmp(cls, L"BUTTON") == 0)
        style |= BS_OWNERDRAW;
    if (wcscmp(cls, L"STATIC") == 0)
        style |= SS_OWNERDRAW;
    HWND handle = CreateWindowExW(
        0, cls, label, WS_CHILD | WS_VISIBLE | style, x, y, w, h, card.window,
        reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
        GetModuleHandleW(nullptr), nullptr);
    SendMessageW(handle, WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
    return handle;
}
bool UpdateLabel(HWND window, const wchar_t* text) {
    if (!window)
        return false;
    const auto length = GetWindowTextLengthW(window);
    if (static_cast<size_t>(length) == wcslen(text)) {
        std::wstring current(static_cast<size_t>(length) + 1, L'\0');
        GetWindowTextW(window, current.data(), length + 1);
        if (wcscmp(current.c_str(), text) == 0)
            return false;
    }
    return SetWindowTextW(window, text) != FALSE;
}

void UpdateSlider(HWND slider, int percent) {
    if (slider && GetCapture() != slider &&
        SendMessageW(slider, TBM_GETPOS, 0, 0) != percent)
        SendMessageW(slider, TBM_SETPOS, TRUE, percent);
}
void SetList(HWND list, const std::vector<std::wstring>& rows) {
    const bool wasVisible = (GetWindowLongPtrW(list, GWL_STYLE) & WS_VISIBLE) != 0;
    LRESULT selected = SendMessageW(list, LB_GETCURSEL, 0, 0);
    SendMessageW(list, WM_SETREDRAW, FALSE, 0);
    SendMessageW(list, LB_RESETCONTENT, 0, 0);
    for (const auto& row : rows)
        SendMessageW(list, LB_ADDSTRING, 0,
                     reinterpret_cast<LPARAM>(row.c_str()));
    if (selected >= 0 && static_cast<size_t>(selected) < rows.size())
        SendMessageW(list, LB_SETCURSEL, selected, 0);
    SendMessageW(list, WM_SETREDRAW, TRUE, 0);
    // WM_SETREDRAW can restore WS_VISIBLE even for a hidden control.
    if (!wasVisible) ShowWindow(list, SW_HIDE);
    InvalidateRect(list, nullptr, TRUE);
}
std::wstring Size(ULONGLONG bytes) {
    wchar_t result[48];
    if (bytes < 1024ULL * 1024)
        swprintf_s(result, L"%.0f KB", bytes / 1024.0);
    else if (bytes < 1024ULL * 1024 * 1024)
        swprintf_s(result, L"%.1f MB", bytes / 1048576.0);
    else
        swprintf_s(result, L"%.1f GB", bytes / 1073741824.0);
    return result;
}
std::wstring TemperatureText(std::optional<int> value) {
    return value ? std::to_wstring(*value) + L" °C" : L"— °C";
}

std::optional<int> QueryDiskTemperature(HANDLE handle) {
    alignas(STORAGE_TEMPERATURE_DATA_DESCRIPTOR) BYTE buffer[4096]{};
    STORAGE_PROPERTY_QUERY query{};
    query.PropertyId = StorageDeviceTemperatureProperty;
    query.QueryType = PropertyStandardQuery;
    DWORD bytes{};
    const auto ok =
        DeviceIoControl(handle, IOCTL_STORAGE_QUERY_PROPERTY, &query,
                        sizeof(query), buffer, sizeof(buffer), &bytes, nullptr);
    constexpr size_t offset =
        offsetof(STORAGE_TEMPERATURE_DATA_DESCRIPTOR, TemperatureInfo);
    if (!ok || bytes < offset)
        return {};
    const auto data =
        reinterpret_cast<const STORAGE_TEMPERATURE_DATA_DESCRIPTOR*>(buffer);
    const auto count = std::min<size_t>(
        data->InfoCount, (bytes - offset) / sizeof(STORAGE_TEMPERATURE_INFO));
    std::optional<int> hottest;
    for (size_t i = 0; i < count; i++) {
        const int value = data->TemperatureInfo[i].Temperature;
        if (value >= -40 && value <= 150 && (!hottest || value > *hottest))
            hottest = value;
    }
    return hottest;
}

struct DiskReading {
    std::string group;
    int degrees;
    int priority;
};

std::string Canonical(std::string value) {
    std::string out;
    for (unsigned char c : value) {
        if (c >= 'A' && c <= 'Z')
            c = static_cast<unsigned char>(c - 'A' + 'a');
        if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'))
            out += static_cast<char>(c);
    }
    return out;
}

std::string DescriptorText(const BYTE* buffer, DWORD bytes, DWORD offset) {
    if (offset == 0 || offset >= bytes)
        return {};
    auto begin = reinterpret_cast<const char*>(buffer + offset);
    auto end = static_cast<const char*>(std::memchr(begin, 0, bytes - offset));
    return end ? std::string(begin, end) : std::string{};
}

std::optional<int> MatchDisk(HANDLE disk,
                             const std::vector<DiskReading>& readings) {
    alignas(STORAGE_DEVICE_DESCRIPTOR) BYTE buffer[4096]{};
    STORAGE_PROPERTY_QUERY query{};
    query.PropertyId = StorageDeviceProperty;
    query.QueryType = PropertyStandardQuery;
    DWORD bytes{};
    if (!DeviceIoControl(disk, IOCTL_STORAGE_QUERY_PROPERTY, &query,
                         sizeof(query), buffer, sizeof(buffer), &bytes,
                         nullptr) ||
        bytes < sizeof(STORAGE_DEVICE_DESCRIPTOR))
        return {};
    auto descriptor =
        reinterpret_cast<const STORAGE_DEVICE_DESCRIPTOR*>(buffer);
    auto serial = Canonical(
        DescriptorText(buffer, bytes, descriptor->SerialNumberOffset));
    auto model =
        Canonical(DescriptorText(buffer, bytes, descriptor->ProductIdOffset));
    if (serial.size() >= 4) {
        for (const auto& reading : readings) {
            const auto open = reading.group.rfind('(');
            const auto close = reading.group.rfind(')');
            if (open != std::string::npos && close != std::string::npos &&
                close > open &&
                Canonical(reading.group.substr(open + 1, close - open - 1)) ==
                    serial)
                return reading.degrees;
        }
    }
    // A name alone cannot distinguish multiple drives of the same model.
    if (model.size() < 6)
        return {};
    std::optional<int> result;
    for (const auto& reading : readings) {
        const auto group =
            Canonical(reading.group.substr(0, reading.group.rfind('(')));
        if (group.find(model) == std::string::npos)
            continue;
        if (result)
            return {};
        result = reading.degrees;
    }
    return result;
}

std::optional<int> DiskTemperature(wchar_t letter,
                                   const std::vector<DiskReading>& readings,
                                   const std::map<DWORD, int>& libreDisks) {
    wchar_t volume[] = L"\\\\.\\C:";
    volume[4] = letter;
    constexpr DWORD sharing =
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE;
    HANDLE handle =
        CreateFileW(volume, 0, sharing, nullptr, OPEN_EXISTING, 0, nullptr);
    if (handle == INVALID_HANDLE_VALUE)
        return {};
    std::optional<int> result;
    if (readings.empty() && libreDisks.empty())
        result = QueryDiskTemperature(handle);
    if (!result) {
        alignas(VOLUME_DISK_EXTENTS) BYTE buffer[4096]{};
        DWORD bytes{};
        const BOOL ok = DeviceIoControl(
            handle, IOCTL_VOLUME_GET_VOLUME_DISK_EXTENTS, nullptr, 0, buffer,
            sizeof(buffer), &bytes, nullptr);
        constexpr size_t offset = offsetof(VOLUME_DISK_EXTENTS, Extents);
        if (ok && bytes >= offset) {
            const auto extents =
                reinterpret_cast<const VOLUME_DISK_EXTENTS*>(buffer);
            const auto count =
                std::min<size_t>(extents->NumberOfDiskExtents,
                                 (bytes - offset) / sizeof(DISK_EXTENT));
            std::vector<DWORD> seen;
            for (size_t i = 0; i < count; i++) {
                const auto disk = extents->Extents[i].DiskNumber;
                if (std::find(seen.begin(), seen.end(), disk) != seen.end())
                    continue;
                seen.push_back(disk);
                const auto logged = libreDisks.find(disk);
                if (logged != libreDisks.end()) {
                    if (!result || logged->second > *result)
                        result = logged->second;
                    continue;
                }
                const auto path =
                    L"\\\\.\\PhysicalDrive" + std::to_wstring(disk);
                HANDLE physical = CreateFileW(path.c_str(), 0, sharing, nullptr,
                                              OPEN_EXISTING, 0, nullptr);
                if (physical == INVALID_HANDLE_VALUE)
                    continue;
                auto value = MatchDisk(physical, readings);
                if (!value)
                    value = QueryDiskTemperature(physical);
                CloseHandle(physical);
                if (value && (!result || *value > *result))
                    result = value;
            }
        }
        if (!result)
            result = MatchDisk(handle, readings);
    }
    if (!result)
        result = QueryDiskTemperature(handle);
    CloseHandle(handle);
    return result;
}

#pragma pack(push, 1)
struct HwinfoHeader {
    char signature[4];
    DWORD version, revision;
    std::int64_t polled;
    DWORD sensorOffset, sensorStride, sensorCount;
    DWORD readingOffset, readingStride, readingCount;
};
#pragma pack(pop)
static_assert(sizeof(HwinfoHeader) == 44);

template <class T>
T CopyField(const BYTE* bytes) {
    T value{};
    std::memcpy(&value, bytes, sizeof(T));
    return value;
}

std::string SharedText(const BYTE* bytes, size_t length) {
    auto start = reinterpret_cast<const char*>(bytes);
    auto end = static_cast<const char*>(std::memchr(start, 0, length));
    return std::string(start, end ? end : start + length);
}

void StoreSensor(std::vector<SensorValue>& values,
                 const wchar_t* name,
                 double value,
                 bool preferMax = false) {
    auto existing =
        std::find_if(values.begin(), values.end(),
                     [&](const SensorValue& row) { return row.name == name; });
    if (existing == values.end())
        values.push_back({name, value});
    else if (preferMax)
        existing->value = std::max(existing->value, value);
}

void ReadDashboardSensor(Temperatures& next,
                         DWORD type,
                         const std::string& group,
                         const std::string& name,
                         double value) {
    if (!std::isfinite(value))
        return;
    if (type == 6 && value >= 0 && value <= 50000) {
        if (group.starts_with("CPU [")) {
            if (name == "averageeffectiveclock")
                StoreSensor(next.frequency,
                            UiText(L"CPU efectiva", L"Effective CPU clock"),
                            value);
            if (name == "busclock" || name == "bclk")
                StoreSensor(next.frequency, UiText(L"Bus CPU", L"CPU bus"),
                            value);
            if (name.starts_with("core") &&
                (name.ends_with("clock") || name.starts_with("coreclocks")))
                StoreSensor(next.frequency,
                            UiText(L"Núcleo más rápido", L"Fastest core"),
                            value, true);
        }
        if (group.starts_with("GPU [")) {
            if (name == "gpuclock")
                StoreSensor(next.frequency, L"GPU", value, true);
            if (name == "gpumemoryclock")
                StoreSensor(next.frequency,
                            UiText(L"Memoria GPU", L"GPU memory"), value, true);
        }
        if (name == "memoryclock" || name == "dramclock")
            StoreSensor(next.frequency, UiText(L"Memoria RAM", L"RAM clock"),
                        value);
    }
    if (type == 3 && value >= 0 && value <= 50000) {
        if (name == "cpu" || name == "cpufan")
            StoreSensor(next.fans, L"CPU", value, true);
        if (name == "cpuopt")
            StoreSensor(next.fans, UiText(L"CPU auxiliar", L"Auxiliary CPU"),
                        value, true);
        if (name == "chassis1" || name == "chassisfan1" ||
            name == "chassis1fan")
            StoreSensor(next.fans, UiText(L"Chasis 1", L"Chassis 1"), value,
                        true);
        if (name == "chassis2" || name == "chassisfan2" ||
            name == "chassis2fan")
            StoreSensor(next.fans, UiText(L"Chasis 2", L"Chassis 2"), value,
                        true);
        if (name == "chassis3" || name == "chassisfan3" ||
            name == "chassis3fan")
            StoreSensor(next.fans, UiText(L"Chasis 3", L"Chassis 3"), value,
                        true);
        if (group.starts_with("GPU [") && name.starts_with("gpufan"))
            StoreSensor(next.fans, L"GPU", value, true);
        if (name == "pumpspeed" || name == "pump" || name == "aiopump")
            StoreSensor(next.fans, UiText(L"Bomba", L"Pump"), value, true);
    }
    if (type == 2 && value >= 0 && value <= 25) {
        if (name == "vcore" || name == "cpucorevoltage")
            StoreSensor(next.voltage, L"CPU Vcore", value);
        if (name == "12v")
            StoreSensor(next.voltage, UiText(L"Línea +12 V", L"+12 V rail"),
                        value);
        if (name == "5v")
            StoreSensor(next.voltage, UiText(L"Línea +5 V", L"+5 V rail"),
                        value);
        if (name == "33v" || name == "3vcc")
            StoreSensor(next.voltage, UiText(L"Línea +3,3 V", L"+3.3 V rail"),
                        value);
        if (name == "gpucorevoltage" || name == "gpuvoltage")
            StoreSensor(next.voltage, UiText(L"Núcleo GPU", L"GPU core"),
                        value);
    }
}
std::vector<DiskReading> ReadHwinfo(Temperatures& next) {
    HANDLE lock = OpenMutexW(SYNCHRONIZE | MUTEX_MODIFY_STATE, FALSE,
                             L"Global\\HWiNFO_SM2_MUTEX");
    const auto wait = lock ? WaitForSingleObject(lock, 100) : WAIT_FAILED;
    const bool owns = wait == WAIT_OBJECT_0 || wait == WAIT_ABANDONED;
    std::vector<DiskReading> disks;
    HANDLE mapping = nullptr;
    if (!lock || owns)
        mapping =
            OpenFileMappingW(FILE_MAP_READ, FALSE, L"Global\\HWiNFO_SENS_SM2");
    const auto headerView =
        mapping ? static_cast<const BYTE*>(MapViewOfFile(
                      mapping, FILE_MAP_READ, 0, 0, sizeof(HwinfoHeader)))
                : nullptr;
    if (headerView) {
        const auto header = CopyField<HwinfoHeader>(headerView);
        UnmapViewOfFile(headerView);
        const auto sensorEnd =
            static_cast<size_t>(header.sensorOffset) +
            static_cast<size_t>(header.sensorCount) * header.sensorStride;
        const auto readingEnd =
            static_cast<size_t>(header.readingOffset) +
            static_cast<size_t>(header.readingCount) * header.readingStride;
        const auto extent = std::max(sensorEnd, readingEnd);
        const auto now = std::time(nullptr);
        if (std::memcmp(header.signature, "HWiS", 4) == 0 &&
            header.version >= 1 && header.version <= 2 &&
            header.sensorOffset >= sizeof(header) &&
            header.readingOffset >= sizeof(header) &&
            header.sensorStride >= 264 && header.sensorStride <= 4096 &&
            header.readingStride >= 316 && header.readingStride <= 4096 &&
            header.sensorCount <= 4096 && header.readingCount <= 32768 &&
            extent <= 32 * 1024 * 1024 && header.polled >= now - 90 &&
            header.polled <= now + 10) {
            auto view = static_cast<const BYTE*>(
                MapViewOfFile(mapping, FILE_MAP_READ, 0, 0, extent));
            if (view) {
                auto verified = CopyField<HwinfoHeader>(view);
                if (std::memcmp(&verified, &header, sizeof(header)) == 0) {
                    next.hwinfoDetected = true;
                    std::optional<int> cpuFallback;
                    for (DWORD i = 0; i < header.readingCount; i++) {
                        const auto row =
                            view + header.readingOffset +
                            static_cast<size_t>(i) * header.readingStride;
                        const auto type = CopyField<DWORD>(row);
                        if (type != 1 && type != 2 && type != 3 && type != 6)
                            continue;
                        const DWORD index = CopyField<DWORD>(row + 4);
                        const double degrees = CopyField<double>(row + 284);
                        if (index >= header.sensorCount ||
                            !std::isfinite(degrees))
                            continue;
                        auto group = SharedText(view + header.sensorOffset +
                                                    static_cast<size_t>(index) *
                                                        header.sensorStride +
                                                    8,
                                                128);
                        auto label = Canonical(SharedText(row + 12, 128));
                        if (type != 1) {
                            ReadDashboardSensor(next, type, group, label,
                                                degrees);
                            continue;
                        }
                        if (degrees < -40 || degrees > 150)
                            continue;
                        const int temperature =
                            static_cast<int>(std::lround(degrees));
                        auto maxValue =
                            [temperature](std::optional<int>& value) {
                                if (!value || temperature > *value)
                                    value = temperature;
                            };
                        if (group.starts_with("CPU [")) {
                            if (label == "cputctltdie" || label == "cpupackage")
                                maxValue(next.cpu);
                            else if (label.find("tdie") != label.npos ||
                                     label == "coremax")
                                maxValue(cpuFallback);
                        }
                        if (group.starts_with("GPU [") &&
                            label == "gputemperature")
                            maxValue(next.gpu);
                        if (label == "motherboard" || label == "mainboard")
                            maxValue(next.motherboard);
                        if (group.find("DIMM") != group.npos ||
                            label.starts_with("dimm"))
                            maxValue(next.ram);
                        if (group.starts_with("S.M.A.R.T.:")) {
                            const int priority =
                                label == "drivetemperature"          ? 3
                                : label == "driveairflowtemperature" ? 2
                                                                     : 1;
                            auto match =
                                std::find_if(disks.begin(), disks.end(),
                                             [&](const DiskReading& d) {
                                                 return d.group == group;
                                             });
                            if (match == disks.end())
                                disks.push_back({group, temperature, priority});
                            else if (priority > match->priority)
                                *match = {group, temperature, priority};
                        }
                    }
                    if (!next.cpu)
                        next.cpu = cpuFallback;
                }
                UnmapViewOfFile(view);
            }
        }
    }
    if (mapping)
        CloseHandle(mapping);
    if (owns)
        ReleaseMutex(lock);
    if (lock)
        CloseHandle(lock);
    return disks;
}

struct WindowsCpuClock {
    PDH_HQUERY query{};
    PDH_HCOUNTER counter{};

    WindowsCpuClock() {
        if (PdhOpenQueryW(nullptr, 0, &query) == ERROR_SUCCESS)
            PdhAddEnglishCounterW(
                query, LR"(\Processor Information(_Total)\Processor Frequency)",
                0, &counter);
    }
    ~WindowsCpuClock() {
        if (query)
            PdhCloseQuery(query);
    }

    std::optional<double> Read() {
        PDH_FMT_COUNTERVALUE value{};
        if (counter && PdhCollectQueryData(query) == ERROR_SUCCESS &&
            PdhGetFormattedCounterValue(counter, PDH_FMT_DOUBLE, nullptr,
                                        &value) == ERROR_SUCCESS &&
            (value.CStatus == PDH_CSTATUS_VALID_DATA ||
             value.CStatus == PDH_CSTATUS_NEW_DATA) &&
            value.doubleValue > 0)
            return value.doubleValue;

        SYSTEM_INFO system{};
        GetSystemInfo(&system);
        // Layout returned by CallNtPowerInformation for ProcessorInformation.
        struct ProcessorPowerInformation {
            ULONG Number, MaxMhz, CurrentMhz, MhzLimit, MaxIdleState,
                CurrentIdleState;
        };
        std::vector<ProcessorPowerInformation> processors(
            system.dwNumberOfProcessors);
        if (CallNtPowerInformation(
                ProcessorInformation, nullptr, 0, processors.data(),
                static_cast<ULONG>(processors.size() *
                                   sizeof(processors[0]))) != 0)
            return {};
        double total = 0;
        unsigned count = 0;
        for (const auto& processor : processors) {
            if (processor.CurrentMhz) {
                total += processor.CurrentMhz;
                ++count;
            }
        }
        if (count)
            return total / count;
        return {};
    }
};

#ifndef _WIN64
std::optional<int> ReadNativeNvidiaTemperature() {
    wchar_t windows[MAX_PATH];
    const UINT length = GetWindowsDirectoryW(windows, ARRAYSIZE(windows));
    if (!length || length >= ARRAYSIZE(windows))
        return {};
    const auto executable = std::wstring(windows, length) +
                            L"\\Sysnative\\nvidia-smi.exe";
    auto command = L"\"" + executable +
                   L"\" -i 0 --query-gpu=temperature.gpu --format=csv,noheader,nounits";

    SECURITY_ATTRIBUTES security{sizeof(security), nullptr, TRUE};
    HANDLE readPipe{}, writePipe{};
    if (!CreatePipe(&readPipe, &writePipe, &security, 4096))
        return {};
    if (!SetHandleInformation(readPipe, HANDLE_FLAG_INHERIT, 0)) {
        CloseHandle(writePipe);
        CloseHandle(readPipe);
        return {};
    }

    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    startup.dwFlags = STARTF_USESTDHANDLES;
    startup.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    startup.hStdOutput = writePipe;
    startup.hStdError = writePipe;
    PROCESS_INFORMATION process{};
    const BOOL created = CreateProcessW(
        executable.c_str(), command.data(), nullptr, nullptr, TRUE,
        CREATE_NO_WINDOW, nullptr, nullptr, &startup, &process);
    CloseHandle(writePipe);

    std::optional<int> result;
    if (created) {
        const HANDLE waits[]{temperatureStop, process.hProcess};
        if (WaitForMultipleObjects(ARRAYSIZE(waits), waits, FALSE, 1500) ==
            WAIT_OBJECT_0 + 1) {
            DWORD exitCode{}, bytes{};
            char output[128]{};
            if (GetExitCodeProcess(process.hProcess, &exitCode) &&
                exitCode == 0 &&
                ReadFile(readPipe, output, sizeof(output) - 1, &bytes, nullptr)) {
                std::istringstream input(std::string(output, bytes));
                input.imbue(std::locale::classic());
                double temperature{};
                if (input >> temperature && std::isfinite(temperature) &&
                    temperature >= 0 && temperature <= 150)
                    result = static_cast<int>(std::lround(temperature));
            }
        } else {
            TerminateProcess(process.hProcess, 1);
        }
        CloseHandle(process.hThread);
        CloseHandle(process.hProcess);
    }
    CloseHandle(readPipe);
    return result;
}
#endif
void ReadNvidiaTelemetry(Temperatures& next, bool readTemperature) {
    auto module =
        LoadLibraryExW(L"nvml.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module)
        return;
    using Init = int (*)();
    using Count = int (*)(unsigned*);
    using Device = int (*)(unsigned, void**);
    using ReadValue = int (*)(void*, unsigned, unsigned*);
    auto init = reinterpret_cast<Init>(GetProcAddress(module, "nvmlInit_v2"));
    auto shutdown =
        reinterpret_cast<Init>(GetProcAddress(module, "nvmlShutdown"));
    auto count = reinterpret_cast<Count>(
        GetProcAddress(module, "nvmlDeviceGetCount_v2"));
    auto device = reinterpret_cast<Device>(
        GetProcAddress(module, "nvmlDeviceGetHandleByIndex_v2"));
    auto temperature = reinterpret_cast<ReadValue>(
        GetProcAddress(module, "nvmlDeviceGetTemperature"));
    auto clock = reinterpret_cast<ReadValue>(
        GetProcAddress(module, "nvmlDeviceGetClockInfo"));
    if (init && shutdown && count && device && init() == 0) {
        constexpr unsigned graphicsClock = 0, memoryClock = 2,
                           gpuTemperature = 0;
        unsigned number{};
        const bool needTemperature = readTemperature && !next.gpu;
        if (count(&number) == 0) {
            for (unsigned i = 0; i < number; i++) {
                void* adapter{};
                unsigned value{};
                if (device(i, &adapter) != 0)
                    continue;
                if (needTemperature && temperature &&
                    temperature(adapter, gpuTemperature, &value) == 0 &&
                    value <= 150 &&
                    (!next.gpu || value > static_cast<unsigned>(*next.gpu)))
                    next.gpu = static_cast<int>(value);
                // Keep both clocks on the same adapter.
                if (i == 0 && clock) {
                    if (clock(adapter, graphicsClock, &value) == 0 && value)
                        StoreSensor(next.frequency, L"GPU", value);
                    if (clock(adapter, memoryClock, &value) == 0 && value)
                        StoreSensor(next.frequency,
                                    UiText(L"Memoria GPU", L"GPU memory"),
                                    value);
                }
            }
        }
        shutdown();
    }
    FreeLibrary(module);
}

std::wstring SensorString(IWbemClassObject* row, const wchar_t* name) {
    VARIANT value{};
    std::wstring result;
    if (SUCCEEDED(row->Get(name, 0, &value, nullptr, nullptr)) &&
        value.vt == VT_BSTR && value.bstrVal)
        result = value.bstrVal;
    VariantClear(&value);
    return result;
}

void ReadLibreTemperatures(IWbemLocator* locator, Temperatures& next) {
    if (!locator)
        return;
    BSTR path = SysAllocString(L"ROOT\\LibreHardwareMonitor");
    IWbemServices* services{};
    const auto connected = locator->ConnectServer(
        path, nullptr, nullptr, nullptr, WBEM_FLAG_CONNECT_USE_MAX_WAIT,
        nullptr, nullptr, &services);
    SysFreeString(path);
    if (FAILED(connected))
        return;
    auto secured =
        CoSetProxyBlanket(services, RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE,
                          nullptr, RPC_C_AUTHN_LEVEL_CALL,
                          RPC_C_IMP_LEVEL_IMPERSONATE, nullptr, EOAC_NONE);
    BSTR wql = SysAllocString(L"WQL");
    BSTR query = SysAllocString(
        L"SELECT Identifier, Name, Value FROM Sensor WHERE "
        L"SensorType='Temperature'");
    IEnumWbemClassObject* rows{};
    if (SUCCEEDED(secured))
        services->ExecQuery(
            wql, query, WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY,
            nullptr, &rows);
    SysFreeString(query);
    SysFreeString(wql);
    std::optional<int> cpuFallback;
    const bool needCpu = !next.cpu, needRam = !next.ram, needGpu = !next.gpu,
               needBoard = !next.motherboard;
    if (rows) {
        for (int i = 0;
             i < 512 && WaitForSingleObject(temperatureStop, 0) == WAIT_TIMEOUT;
             i++) {
            IWbemClassObject* row{};
            ULONG fetched{};
            if (FAILED(rows->Next(400, 1, &row, &fetched)) || !fetched)
                break;
            auto id = SensorString(row, L"Identifier");
            auto name = SensorString(row, L"Name");
            for (auto& c : id)
                c = static_cast<wchar_t>(std::towlower(c));
            for (auto& c : name)
                c = static_cast<wchar_t>(std::towlower(c));
            VARIANT value{}, number{};
            if (SUCCEEDED(row->Get(L"Value", 0, &value, nullptr, nullptr)) &&
                value.vt != VT_NULL && value.vt != VT_EMPTY &&
                SUCCEEDED(VariantChangeType(&number, &value, 0, VT_R8)) &&
                number.dblVal >= -40 && number.dblVal <= 150) {
                const int degrees =
                    static_cast<int>(std::lround(number.dblVal));
                auto keepMax = [degrees](std::optional<int>& target) {
                    if (!target || degrees > *target)
                        target = degrees;
                };
                const bool boardSource = id.starts_with(L"/lpc/") ||
                                         id.starts_with(L"/motherboard/") ||
                                         id.starts_with(L"/asus/");
                if (needBoard && boardSource &&
                    (name == L"motherboard" || name == L"mainboard" ||
                     name == L"system"))
                    keepMax(next.motherboard);
                if (needCpu && (id.starts_with(L"/intelcpu/") ||
                                id.starts_with(L"/amdcpu/"))) {
                    if (name.find(L"package") != name.npos ||
                        name.find(L"tctl") != name.npos)
                        keepMax(next.cpu);
                    else
                        keepMax(cpuFallback);
                }
                if (needGpu &&
                    (id.starts_with(L"/nvidiagpu/") ||
                     id.starts_with(L"/gpu-nvidia/") ||
                     id.starts_with(L"/amdgpu/") ||
                     id.starts_with(L"/intelgpu/")) &&
                    name == L"gpu core")
                    keepMax(next.gpu);
                if (needRam && (id.starts_with(L"/memory/dimm/") ||
                                name.starts_with(L"dimm #")))
                    keepMax(next.ram);
            }
            VariantClear(&number);
            VariantClear(&value);
            row->Release();
        }
        rows->Release();
    }
    if (!next.cpu)
        next.cpu = cpuFallback;
    services->Release();
}

std::wstring FindLibreLogFolder() {
    {
        std::lock_guard lock(temperatureMutex);
        if (!libreLogFolder.empty())
            return libreLogFolder;
    }
    HANDLE processes = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (processes == INVALID_HANDLE_VALUE)
        return {};
    std::wstring folder;
    PROCESSENTRY32W entry{sizeof(entry)};
    for (BOOL ok = Process32FirstW(processes, &entry); ok;
         ok = Process32NextW(processes, &entry)) {
        if (_wcsicmp(entry.szExeFile, L"LibreHardwareMonitor.exe") != 0)
            continue;
        HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE,
                                     entry.th32ProcessID);
        if (!process)
            continue;
        std::wstring path(32768, L'\0');
        DWORD size = static_cast<DWORD>(path.size());
        if (QueryFullProcessImageNameW(process, 0, path.data(), &size)) {
            path.resize(size);
            const auto slash = path.find_last_of(L"\\/");
            if (slash != std::wstring::npos)
                folder = path.substr(0, slash);
        }
        CloseHandle(process);
        if (!folder.empty())
            break;
    }
    CloseHandle(processes);
    return folder;
}

std::wstring LatestLibreLog(const std::wstring& directory) {
    if (directory.empty())
        return {};
    const auto folder = directory.back() == L'\\' || directory.back() == L'/'
                            ? directory
                            : directory + L"\\";
    WIN32_FIND_DATAW entry{};
    HANDLE search = FindFirstFileW(
        (folder + L"LibreHardwareMonitorLog-*.csv").c_str(), &entry);
    if (search == INVALID_HANDLE_VALUE)
        return {};
    std::wstring result;
    FILETIME last{};
    FILETIME now{};
    GetSystemTimeAsFileTime(&now);
    auto ticks = [](FILETIME value) {
        return (static_cast<ULONGLONG>(value.dwHighDateTime) << 32) |
               value.dwLowDateTime;
    };
    do {
        if (entry.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
            continue;
        const auto timestamp = ticks(entry.ftLastWriteTime);
        const auto clock = ticks(now);
        if (timestamp + 300ULL * 10000000 < clock ||
            timestamp > clock + 10ULL * 10000000)
            continue;
        if (result.empty() ||
            CompareFileTime(&entry.ftLastWriteTime, &last) > 0) {
            last = entry.ftLastWriteTime;
            result = folder + entry.cFileName;
        }
    } while (FindNextFileW(search, &entry));
    FindClose(search);
    return result;
}

std::vector<std::string> CsvFields(std::string_view row) {
    std::vector<std::string> fields;
    std::string field;
    bool quoted = false;
    for (size_t i = 0; i < row.size(); i++) {
        const auto c = row[i];
        if (c == '"') {
            if (quoted && i + 1 < row.size() && row[i + 1] == '"') {
                field += '"';
                i++;
            } else
                quoted = !quoted;
        } else if (c == ',' && !quoted) {
            fields.push_back(std::move(field));
            field.clear();
        } else if (c != '\r')
            field += c;
    }
    if (quoted)
        return {};
    fields.push_back(std::move(field));
    return fields;
}

bool ParseLibreLogRows(std::string_view first,
                       std::string_view second,
                       std::string_view sample,
                       Temperatures& next,
                       std::map<DWORD, int>& disks) {
    const auto ids = CsvFields(first);
    const auto names = CsvFields(second);
    const auto values = CsvFields(sample);
    if (ids.size() < 2 || ids.size() != names.size() ||
        ids.size() != values.size() || names[0] != "Time")
        return false;
    std::optional<int> cpuFallback, cpuPackage, selectedBoard;
    const auto channel = libreBoardSensor.load();
    const auto channelName = "temperature" + std::to_string(channel);
    for (size_t i = 1; i < ids.size(); i++) {
        const auto& id = ids[i];
        const auto name = Canonical(names[i]);
        if (values[i].empty())
            continue;
        std::istringstream input(values[i]);
        input.imbue(std::locale::classic());
        double value{};
        if (!(input >> value) ||
            input.peek() != std::char_traits<char>::eof() ||
            !std::isfinite(value))
            continue;
        const auto keep = [](std::optional<int>& target, int degrees) {
            if (!target || degrees > *target)
                target = degrees;
        };
        const bool cpu =
            id.starts_with("/intelcpu/") || id.starts_with("/amdcpu/");
        const bool gpu = id.starts_with("/nvidiagpu/") ||
                         id.starts_with("/gpu-nvidia/") ||
                         id.starts_with("/amdgpu/") ||
                         id.starts_with("/intelgpu/");
        const bool board = id.starts_with("/lpc/") ||
                           id.starts_with("/motherboard/") ||
                           id.starts_with("/asus/");
        if (id.find("/temperature/") != std::string::npos) {
            if (value < -40 || value > 150)
                continue;
            const int degrees = static_cast<int>(std::lround(value));
            if (cpu) {
                if (name.find("package") != name.npos ||
                    name.find("tctl") != name.npos)
                    keep(cpuPackage, degrees);
                else
                    keep(cpuFallback, degrees);
            }
            if (gpu && name == "gpucore")
                keep(next.gpu, degrees);
            if (channel > 0 && id.starts_with("/lpc/nct6798d/") &&
                name == channelName)
                keep(selectedBoard, degrees);
            if (board && (name == "motherboard" || name == "mainboard" ||
                          name == "system"))
                keep(next.motherboard, degrees);
            if (id.starts_with("/memory/dimm/") || name.starts_with("dimm"))
                keep(next.ram, degrees);
            const bool storage =
                id.starts_with("/nvme/") || id.starts_with("/hdd/") ||
                id.starts_with("/ssd/") || id.starts_with("/ata/") ||
                id.starts_with("/raid/") || id.starts_with("/scsi/");
            if (storage &&
                (name == "temperature" || name == "compositetemperature")) {
                const auto start = id.find('/', 1) + 1;
                const auto end = id.find('/', start);
                if (end != std::string::npos && end > start) {
                    DWORD physical = 0;
                    bool digits = true;
                    for (size_t j = start; j < end; j++) {
                        if (id[j] < '0' || id[j] > '9' || physical > 6553) {
                            digits = false;
                            break;
                        }
                        physical = physical * 10 + (id[j] - '0');
                    }
                    if (digits) {
                        auto [entry, inserted] =
                            disks.try_emplace(physical, degrees);
                        if (!inserted)
                            entry->second = std::max(entry->second, degrees);
                    }
                }
            }
        } else if (id.find("/clock/") != std::string::npos) {
            if (cpu && name == "coresaverageeffective")
                StoreSensor(next.frequency,
                            UiText(L"CPU efectiva", L"Effective CPU clock"),
                            value);
            else if (cpu && name == "coresaverage")
                StoreSensor(next.frequency,
                            UiText(L"CPU media", L"Average CPU clock"), value);
            else if (cpu && name == "busspeed")
                StoreSensor(next.frequency, UiText(L"Bus CPU", L"CPU bus"),
                            value);
            else if (cpu && name == "memory")
                StoreSensor(next.frequency,
                            UiText(L"Memoria RAM", L"RAM clock"), value);
            else if (gpu && name == "gpucore")
                StoreSensor(next.frequency, L"GPU", value);
            else if (gpu && name == "gpumemory")
                StoreSensor(next.frequency,
                            UiText(L"Memoria GPU", L"GPU memory"), value);
            else
                ReadDashboardSensor(next, 6,
                                    cpu   ? "CPU ["
                                    : gpu ? "GPU ["
                                          : "",
                                    name, value);
        } else if (id.find("/fan/") != std::string::npos) {
            if (board && name.starts_with("fan") && value > 0) {
                const auto label =
                    L"Fan " + std::wstring(name.begin() + 3, name.end());
                StoreSensor(next.fans, label.c_str(), value);
            } else
                ReadDashboardSensor(next, 3, gpu ? "GPU [" : "", name, value);
        } else if (id.find("/voltage/") != std::string::npos) {
            if (cpu && name == "coresvi2tfn")
                StoreSensor(next.voltage, L"CPU SVI2 TFN", value);
            else
                ReadDashboardSensor(next, 2, gpu ? "GPU [" : "", name, value);
        }
    }
    if (selectedBoard)
        next.motherboard = selectedBoard;
    if (!next.cpu)
        next.cpu = cpuPackage ? cpuPackage : cpuFallback;
    return true;
}

void ReadLibreLog(Temperatures& next, std::map<DWORD, int>& disks) {
    const auto path = LatestLibreLog(FindLibreLogFolder());
    if (path.empty())
        return;
    HANDLE file =
        CreateFileW(path.c_str(), GENERIC_READ,
                    FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                    nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return;
    LARGE_INTEGER size{};
    if (!GetFileSizeEx(file, &size) || size.QuadPart <= 0) {
        CloseHandle(file);
        return;
    }
    const DWORD chunk =
        static_cast<DWORD>(std::min<LONGLONG>(size.QuadPart, 131072));
    auto read = [&](LONGLONG offset) {
        LARGE_INTEGER start{};
        start.QuadPart = offset;
        std::string bytes(chunk, '\0');
        DWORD count{};
        if (!SetFilePointerEx(file, start, nullptr, FILE_BEGIN) ||
            !ReadFile(file, bytes.data(), chunk, &count, nullptr))
            return std::string{};
        bytes.resize(count);
        return bytes;
    };
    const auto head = read(0);
    const auto tail = read(size.QuadPart - chunk);
    CloseHandle(file);
    const auto first = head.find('\n');
    if (first == std::string::npos)
        return;
    const auto second = head.find('\n', first + 1);
    const auto last = tail.rfind('\n');
    if (second == std::string::npos || last == std::string::npos || last == 0)
        return;
    const auto prior = tail.rfind('\n', last - 1);
    if (prior == std::string::npos ||
        (size.QuadPart == chunk && prior <= first))
        return;
    ParseLibreLogRows(
        std::string_view(head).substr(0, first),
        std::string_view(head).substr(first + 1, second - first - 1),
        std::string_view(tail).substr(prior + 1, last - prior - 1), next,
        disks);
}
DWORD WINAPI MeasureTemperatures(void*) {
    const bool com = SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED));
    IWbemLocator* locator{};
    if (com)
        CoCreateInstance(CLSID_WbemLocator, nullptr, CLSCTX_INPROC_SERVER,
                         IID_IWbemLocator, reinterpret_cast<void**>(&locator));
    WindowsCpuClock cpuClock;
#ifndef _WIN64
    std::optional<int> cachedGpuTemperature;
    ULONGLONG nextGpuProbe = 0;
#endif
    do {
        Temperatures next;
        const auto provider = temperatureProvider.load();
        if (provider != TemperatureProvider::off) {
            const auto diskReadings = provider == TemperatureProvider::automatic
                                          ? ReadHwinfo(next)
                                          : std::vector<DiskReading>{};
            std::map<DWORD, int> libreDisks;
            if (provider == TemperatureProvider::alternative)
                ReadLibreLog(next, libreDisks);
            const DWORD drivesMask = GetLogicalDrives();
            for (int i = 0; i < 26 && WaitForSingleObject(temperatureStop, 0) ==
                                          WAIT_TIMEOUT;
                 i++) {
                if (!(drivesMask & (1UL << i)))
                    continue;
                const auto letter = static_cast<wchar_t>(L'A' + i);
                wchar_t root[]{letter, L':', L'\\', 0};
                if (GetDriveTypeW(root) != DRIVE_FIXED)
                    continue;
                if (auto value =
                        DiskTemperature(letter, diskReadings, libreDisks))
                    next.disks.emplace(letter, *value);
            }
            if (provider != TemperatureProvider::native &&
                (!next.cpu || !next.ram || !next.gpu || !next.motherboard))
                ReadLibreTemperatures(locator, next);
        }
        const bool hasCpuClock = std::any_of(
            next.frequency.begin(), next.frequency.end(),
            [](const SensorValue& row) {
                return row.name ==
                           UiText(L"CPU efectiva", L"Effective CPU clock") ||
                       row.name ==
                           UiText(L"Núcleo más rápido", L"Fastest core");
            });
        if (!hasCpuClock) {
            if (auto mhz = cpuClock.Read())
                next.frequency.insert(next.frequency.begin(),
                                      {L"CPU (Windows)", *mhz});
        }
        ReadNvidiaTelemetry(next, provider != TemperatureProvider::off);
#ifndef _WIN64
        if (provider != TemperatureProvider::off && !next.gpu) {
            if (GetTickCount64() >= nextGpuProbe) {
                cachedGpuTemperature = ReadNativeNvidiaTemperature();
                nextGpuProbe = GetTickCount64() +
                               (cachedGpuTemperature ? 60000 : 300000);
            }
            next.gpu = cachedGpuTemperature;
        }
#endif
        std::lock_guard lock(temperatureMutex);
        if (temperatureProvider.load() == provider)
            measuredTemperatures = std::move(next);
    } while (WaitForSingleObject(temperatureStop, 5000) == WAIT_TIMEOUT);
    if (locator)
        locator->Release();
    if (com)
        CoUninitialize();
    return 0;
}
void InvalidateDriveRow(HWND list, int index) {
    if (index < 0)
        return;
    RECT bounds{};
    if (SendMessageW(list, LB_GETITEMRECT, index,
                     reinterpret_cast<LPARAM>(&bounds)) != LB_ERR)
        InvalidateRect(list, &bounds, FALSE);
}
void RefreshDrives(Card& card) {
    const DWORD mask = GetLogicalDrives();
    std::vector<DriveRow> next;
    for (int i = 0; i < 26; i++) {
        if (!(mask & (1UL << i)))
            continue;
        wchar_t root[]{static_cast<wchar_t>(L'A' + i), L':', L'\\', 0};
        const auto type = GetDriveTypeW(root);
        if (type != DRIVE_FIXED && type != DRIVE_REMOVABLE &&
            type != DRIVE_REMOTE && type != DRIVE_CDROM)
            continue;

        DriveRow row{
            root, std::wstring(root, 2),
            UiText(L"Capacidad no disponible", L"Capacity unavailable")};
        if (type == DRIVE_FIXED || type == DRIVE_REMOVABLE) {
            wchar_t name[MAX_PATH]{};
            if (GetVolumeInformationW(root, name, ARRAYSIZE(name), nullptr,
                                      nullptr, nullptr, nullptr, 0) &&
                name[0])
                row.title += L"  " + std::wstring(name);
            ULARGE_INTEGER total{}, free{};
            if (GetDiskFreeSpaceExW(root, nullptr, &total, &free) &&
                total.QuadPart) {
                const auto occupied =
                    total.QuadPart - std::min(total.QuadPart, free.QuadPart);
                row.fraction =
                    std::round(100.0 * occupied / total.QuadPart) / 100.0;
                row.usage = Size(occupied) + UiText(L" de ", L" of ") + Size(total.QuadPart);
            }
        }
        if (type == DRIVE_FIXED &&
            temperatureProvider.load() != TemperatureProvider::off) {
            const auto reading = temperatures.disks.find(root[0]);
            row.usage +=
                L"   ·   " + TemperatureText(reading == temperatures.disks.end()
                                                 ? std::optional<int>{}
                                                 : reading->second);
        }
        next.push_back(std::move(row));
    }
    const bool sameItems =
        drives.size() == next.size() &&
        std::equal(drives.begin(), drives.end(), next.begin(),
                   [](const DriveRow& old, const DriveRow& fresh) {
                       return old.path == fresh.path &&
                              old.title == fresh.title;
                   });
    if (sameItems) {
        for (size_t i = 0; i < next.size(); i++) {
            if (drives[i] == next[i])
                continue;
            drives[i] = std::move(next[i]);
            InvalidateDriveRow(card.list, static_cast<int>(i));
        }
        return;
    }
    const auto previousCount = drives.size();
    hoveredDrive = -1;
    const auto oldTop = SendMessageW(card.list, LB_GETTOPINDEX, 0, 0);
    drives = std::move(next);
    std::vector<std::wstring> labels;
    for (const auto& row : drives)
        labels.push_back(row.title);
    SetList(card.list, labels);
    if (oldTop > 0 && !drives.empty())
        SendMessageW(card.list, LB_SETTOPINDEX,
                     std::min<size_t>(oldTop, drives.size() - 1), 0);
    if (Mode(card) == Density::micro && previousCount != drives.size() && panelHost)
        ApplyLayout();
}

std::array<POINT, 8> Chamfer(const RECT& bounds, int cut) {
    return {{{bounds.left + cut, bounds.top},
             {bounds.right - cut, bounds.top},
             {bounds.right, bounds.top + cut},
             {bounds.right, bounds.bottom - cut},
             {bounds.right - cut, bounds.bottom},
             {bounds.left + cut, bounds.bottom},
             {bounds.left, bounds.bottom - cut},
             {bounds.left, bounds.top + cut}}};
}

int SkinCut(const RECT& rect, int radius) {
    const long room =
        std::min(rect.right - rect.left, rect.bottom - rect.top) / 3;
    return static_cast<int>(
        std::clamp<long>(skin == Skin::reactor ? radius / 2 : radius / 3, 0,
                         std::max(0L, room)));
}

void PaintShape(HDC dc, const RECT& bounds, int radius) {
    if ((skin == Skin::terminal || skin == Skin::mesh) && radius >= 10) {
        Rectangle(dc, bounds.left, bounds.top, bounds.right, bounds.bottom);
    } else if ((skin == Skin::reactor || skin == Skin::neon ||
                skin == Skin::patrol || skin == Skin::core) &&
               radius >= 10) {
        const auto points = Chamfer(bounds, SkinCut(bounds, radius));
        Polygon(dc, points.data(), static_cast<int>(points.size()));
    } else {
        const int round = skin == Skin::glass     ? radius + 14
                          : skin == Skin::orbital ? radius + 8
                                                  : radius;
        RoundRect(dc, bounds.left, bounds.top, bounds.right, bounds.bottom,
                  round, round);
    }
}

HRGN SkinRegion(const RECT& rect, int radius) {
    if (skin == Skin::terminal || skin == Skin::mesh)
        return CreateRectRgn(rect.left, rect.top, rect.right, rect.bottom);
    if (skin == Skin::reactor || skin == Skin::neon || skin == Skin::patrol ||
        skin == Skin::core) {
        const auto points = Chamfer(rect, SkinCut(rect, radius));
        return CreatePolygonRgn(points.data(), static_cast<int>(points.size()),
                                WINDING);
    }
    const int round = skin == Skin::glass     ? radius + 14
                      : skin == Skin::orbital ? radius + 8
                                              : radius;
    return CreateRoundRectRgn(rect.left, rect.top, rect.right, rect.bottom,
                              round, round);
}
void FillRounded(HDC dc, const RECT& rect, int radius, COLORREF color) {
    auto fill = CreateSolidBrush(color);
    if (!fill)
        return;
    auto oldBrush = SelectObject(dc, fill);
    auto oldPen = SelectObject(dc, GetStockObject(NULL_PEN));
    PaintShape(dc, rect, radius);
    SelectObject(dc, oldPen);
    SelectObject(dc, oldBrush);
    DeleteObject(fill);
}

// Draw text at device-pixel resolution instead of stretching the glyphs with
// the anisotropic map used for card geometry. A small solid backing is needed
// on a color-key window: antialiased pixels blended with magenta are visible.
struct PixelFontEntry { HFONT source; int height; int quality; HFONT handle; };
std::vector<PixelFontEntry> pixelFonts;
void ClearPixelFonts() {
    for (const auto& entry : pixelFonts)
        DeleteObject(entry.handle);
    pixelFonts.clear();
}
HFONT PixelFont(HFONT source, int height, int quality) {
    for (const auto& entry : pixelFonts)
        if (entry.source == source && entry.height == height && entry.quality == quality)
            return entry.handle;
    LOGFONTW spec{};
    if (!source || !GetObjectW(source, sizeof(spec), &spec))
        return nullptr;
    spec.lfHeight = -height;
    spec.lfWidth = 0;
    spec.lfQuality = static_cast<BYTE>(quality);
    if (source != symbolFont) {
        const bool heading = spec.lfWeight >= FW_SEMIBOLD;
        spec.lfWeight = std::min<int>(FW_BOLD, typographyWeight + (heading ? 200 : 0));
        lstrcpynW(spec.lfFaceName, typographyFace.c_str(), LF_FACESIZE);
    }
    auto result = CreateFontIndirectW(&spec);
    if (result) {
        if (pixelFonts.size() >= 96)
            ClearPixelFonts();
        pixelFonts.push_back({source, height, quality, result});
    }
    return result;
}
double RelativeLuminance(COLORREF color) {
    auto channel = [](int v) {
        const double x = v / 255.0;
        return x <= 0.04045 ? x / 12.92 : std::pow((x + 0.055) / 1.055, 2.4);
    };
    return 0.2126 * channel(GetRValue(color)) +
           0.7152 * channel(GetGValue(color)) +
           0.0722 * channel(GetBValue(color));
}
COLORREF ReadableColor(COLORREF desired, COLORREF surface) {
    const double a = RelativeLuminance(desired), b = RelativeLuminance(surface);
    if ((std::max(a, b) + 0.05) / (std::min(a, b) + 0.05) >= 4.5)
        return desired;
    return (1.05 / (b + 0.05) >= (b + 0.05) / 0.05)
               ? RGB(255, 255, 255) : RGB(0, 0, 0);
}
// Render an antialiased coverage mask on black, then composite it without
// ever mixing glyph edges with the magenta transparency key. A color-key
// window cannot display fractional alpha on a completely unknown desktop.
// For such pixels use a coverage threshold (or an optional fine outline).
struct TextDib {
    HDC dc{};
    HBITMAP bitmap{};
    HGDIOBJ previous{};
    DWORD* bits{};
    TextDib(HDC target, int width, int height) {
        BITMAPINFO info{};
        info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        info.bmiHeader.biWidth = width;
        info.bmiHeader.biHeight = -height;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        info.bmiHeader.biCompression = BI_RGB;
        dc = CreateCompatibleDC(target);
        if (dc) {
            void* pixels = nullptr;
            bitmap = CreateDIBSection(target, &info, DIB_RGB_COLORS,
                                      &pixels, nullptr, 0);
            if (bitmap) {
                previous = SelectObject(dc, bitmap);
                if (previous && previous != HGDI_ERROR)
                    bits = static_cast<DWORD*>(pixels);
            }
        }
    }
    ~TextDib() {
        if (previous && previous != HGDI_ERROR) SelectObject(dc, previous);
        if (bitmap) DeleteObject(bitmap);
        if (dc) DeleteDC(dc);
    }
    TextDib(const TextDib&) = delete;
    TextDib& operator=(const TextDib&) = delete;
};
DWORD TextPixel(COLORREF color) {
    // BI_RGB DIB memory: B, G, R, unused (little endian).
    DWORD p = (DWORD(GetRValue(color)) << 16) |
              (DWORD(GetGValue(color)) << 8) | DWORD(GetBValue(color));
    return p == 0x00FF00FFu ? 0x00FE00FFu : p;
}
COLORREF TextColorFromPixel(DWORD p) {
    return RGB((p >> 16) & 255, (p >> 8) & 255, p & 255);
}
void PaintText(HDC dc, const wchar_t* text, int length, RECT* area, UINT style) {
    if (!text || !area || !*text || length == 0 ||
        area->right <= area->left || area->bottom <= area->top)
        return;
    POINT points[]{{area->left, area->top}, {area->right, area->bottom}};
    if (!LPtoDP(dc, points, 2)) return;
    RECT pixels{points[0].x, points[0].y, points[1].x, points[1].y};
    const int w = pixels.right - pixels.left, h = pixels.bottom - pixels.top;
    if (w <= 2 || h <= 2 || w > 8192 || h > 4096) return;
    auto source = reinterpret_cast<HFONT>(GetCurrentObject(dc, OBJ_FONT));
    LOGFONTW spec{};
    if (!source || !GetObjectW(source, sizeof(spec), &spec)) return;
    const int base = std::abs(spec.lfHeight);
    const double sx = double(w) / (area->right - area->left);
    const double sy = double(h) / (area->bottom - area->top);
    const int targetHeight = static_cast<int>(std::lround(base * std::min(sx, sy) * (source == symbolFont ? 1.0 : typographySize / 100.0)));
    const int minHeight = std::max(1, MulDiv(12, panelDpi, 96));
    int fontHeight = std::max(1, std::min(h - 2, std::max(minHeight, targetHeight)));
    const int saved = SaveDC(dc);
    if (!saved) return;
    SetMapMode(dc, MM_TEXT);
    SetWindowOrgEx(dc, 0, 0, nullptr);
    SetViewportOrgEx(dc, 0, 0, nullptr);
    IntersectClipRect(dc, pixels.left, pixels.top, pixels.right, pixels.bottom);
    const COLORREF desired = GetTextColor(dc);
    TextDib mask(dc, w, h), dest(dc, w, h);
    if (!mask.bits || !dest.bits ||
        !BitBlt(dest.dc, 0, 0, w, h, dc, pixels.left, pixels.top, SRCCOPY)) {
        // Do not fall back to color-key-contaminated antialiasing.
        LOGFONTW fallback = spec;
        fallback.lfHeight = -fontHeight;
        fallback.lfWidth = 0;
        fallback.lfQuality = NONANTIALIASED_QUALITY;
        if (source != symbolFont) {
            fallback.lfWeight = std::min<int>(FW_BOLD, typographyWeight + (spec.lfWeight >= FW_SEMIBOLD ? 200 : 0));
            lstrcpynW(fallback.lfFaceName, typographyFace.c_str(), LF_FACESIZE);
        }
        if (auto f = CreateFontIndirectW(&fallback)) {
            auto old = SelectObject(dc, f);
            SetBkMode(dc, TRANSPARENT);
            DrawTextW(dc, text, length, &pixels, style | DT_NOPREFIX);
            SelectObject(dc, old);
            DeleteObject(f);
        }
        RestoreDC(dc, saved);
        return;
    }
    const bool clearType = typographyQuality == CLEARTYPE_QUALITY && !textOnly && backdropOpacity == 100;
    const int quality = typographyQuality == CLEARTYPE_QUALITY && !clearType ? ANTIALIASED_QUALITY : typographyQuality;
    const auto oldFont = SelectObject(mask.dc, source);
    const bool single = (style & DT_SINGLELINE) != 0;
    // Fit the actual line metrics, not just the nominal character height.
    // The media label reserves room for two lines.
    const int availableLine = single ? h : std::max(1, h / 2);
    while (fontHeight > 1) {
        if (auto f = PixelFont(source, fontHeight, quality)) SelectObject(mask.dc, f);
        TEXTMETRICW metrics{};
        if (!GetTextMetricsW(mask.dc, &metrics) || metrics.tmHeight <= availableLine)
            break;
        SelectObject(mask.dc, source);
        --fontHeight;
    }
    if (auto f = PixelFont(source, fontHeight, quality)) SelectObject(mask.dc, f);
    PatBlt(mask.dc, 0, 0, w, h, BLACKNESS);
    SetBkMode(mask.dc, TRANSPARENT);
    SetTextColor(mask.dc, RGB(255, 255, 255));
    RECT local{0, 0, w, h};
    DrawTextW(mask.dc, text, length, &local, style | DT_NOPREFIX);
    SelectObject(mask.dc, oldFont);
    GdiFlush();
    constexpr DWORD key = 0x00FF00FFu;
    const bool outline = textLegibility == TextLegibility::outline;
    const bool shadow = textLegibility == TextLegibility::shadow && shadowStrength > 0;
    const bool backing = textLegibility == TextLegibility::backing && legibilityOpacity > 0;
    const bool knownBackground = !textOnly && backdropOpacity == 100;
    const bool opaqueBacking = knownBackground || (textOnly && backing && legibilityOpacity == 100);
    const COLORREF estimated = textOnly ? RGB(15, 19, 27) : background;
    const DWORD sample = dest.bits[(h / 2) * w + w / 2] & 0x00FFFFFFu;
    const COLORREF surface = sample == key ? estimated : TextColorFromPixel(sample);
    const COLORREF patchColor = textOnly ? RGB(15, 19, 27) :
        RelativeLuminance(surface) < 0.06 ? RGB(44, 51, 63) : RGB(15, 19, 27);
    const COLORREF contrastSurface = backing ? Tint(surface,patchColor,legibilityOpacity) : surface;
    const COLORREF color = autoTextContrast ? ReadableColor(desired, contrastSurface) : desired;
    const DWORD foreground = TextPixel(color);
    const DWORD edge = TextPixel(RelativeLuminance(color) > 0.4 ?
        (knownBackground && RelativeLuminance(surface) < 0.06 ? RGB(76, 91, 109) : RGB(8, 10, 14)) : RGB(245, 248, 252));
    const int radius = std::clamp(MulDiv(outlineWidth, panelDpi, 96), 1, 8);
    const int shiftShadow = std::max(1, MulDiv(2, panelDpi, 96));
    auto coverage = [&](int x, int y) -> unsigned {
        if (x < 0 || x >= w || y < 0 || y >= h) return 0;
        const DWORD p = mask.bits[y * w + x];
        return std::max({p & 255u, (p >> 8) & 255u, (p >> 16) & 255u});
    };
    auto blend = [&](DWORD fg, DWORD bg, unsigned a) -> DWORD {
        DWORD result = 0;
        for (unsigned shift : {0u, 8u, 16u}) {
            const unsigned f = (fg >> shift) & 255u, b = (bg >> shift) & 255u;
            result |= ((f * a + b * (255u - a) + 127u) / 255u) << shift;
        }
        return result == key ? 0x00FE00FFu : result;
    };
    // Tight backing around the actual glyphs, rather than a full text control.
    int bx0 = w, by0 = h, bx1 = 0, by1 = 0;
    for (int y = 0; y < h; ++y) for (int x = 0; x < w; ++x) if (coverage(x,y)) {
        bx0 = std::min(bx0,x); by0 = std::min(by0,y);
        bx1 = std::max(bx1,x+1); by1 = std::max(by1,y+1);
    }
    if (bx1 <= bx0 || by1 <= by0) { RestoreDC(dc,saved); return; }
    const int padding = std::max({4,radius,shiftShadow});
    const int x0=std::max(0,bx0-padding), x1=std::min(w,bx1+padding);
    const int y0=std::max(0,by0-padding), y1=std::min(h,by1+padding);
    bx0 -= 4; by0 -= 2; bx1 += 4; by1 += 2;
    // Separable maximum filter for outline: O(radius) instead of O(radius^2).
    std::vector<unsigned char> dilated;
    if (outline) {
        std::vector<unsigned char> horizontal(static_cast<size_t>(w)*h,0);
        dilated.resize(static_cast<size_t>(w)*h,0);
        for (int y=y0; y<y1; ++y) for (int x=x0; x<x1; ++x) {
            unsigned v=0;
            for (int dx=-radius; dx<=radius && v<255; ++dx) v=std::max(v,coverage(x+dx,y));
            horizontal[y*w+x]=static_cast<unsigned char>(v);
        }
        for (int y=y0; y<y1; ++y) for (int x=x0; x<x1; ++x) {
            unsigned v=0;
            for (int dy=-radius; dy<=radius && v<255; ++dy)
                if (y+dy>=y0 && y+dy<y1) v=std::max(v,static_cast<unsigned>(horizontal[(y+dy)*w+x]));
            dilated[y*w+x]=static_cast<unsigned char>(v);
        }
    }
    for (int y = y0; y < y1; ++y) for (int x = x0; x < x1; ++x) {
        const int i = y*w+x;
        const unsigned a = coverage(x,y);
        DWORD dst = dest.bits[i] & 0x00FFFFFFu;
        const bool local = backing && !textOnly && x >= bx0 && x < bx1 && y >= by0 && y < by1;
        if (local && (dst != key || knownBackground))
            dst = blend(TextPixel(patchColor), dst == key ? TextPixel(estimated) : dst, legibilityOpacity*255u/100u);
        unsigned effect = 0;
        if (outline && a < 255) effect = dilated[i];
        else if (shadow) effect = coverage(x-shiftShadow,y-shiftShadow)*shadowStrength/100u;
        if (dst == key && opaqueBacking && (a || effect)) dst = TextPixel(estimated);
        if (dst == key) {
            if (effect >= 48) dst = edge;
            if (a >= 112) dst = foreground;
            dest.bits[i] = dst;
            continue;
        }
        if (effect) dst = blend(edge,dst,effect);
        if (a && clearType) {
            DWORD result = 0, maskPixel = mask.bits[i];
            for (unsigned shift : {0u,8u,16u}) {
                const unsigned alpha=(maskPixel>>shift)&255u;
                const unsigned f=(foreground>>shift)&255u, b=(dst>>shift)&255u;
                result |= ((f*alpha+b*(255u-alpha)+127u)/255u)<<shift;
            }
            dst = result == key ? 0x00FE00FFu : result;
        } else if (a) dst = blend(foreground,dst,a);
        dest.bits[i] = dst;
    }
    BitBlt(dc, pixels.left, pixels.top, w, h, dest.dc, 0, 0, SRCCOPY);
    RestoreDC(dc, saved);
}

COLORREF CardAccent(HWND window) {
    for (size_t i = 0; i < ARRAYSIZE(cards); i++)
        if (cards[i].window == window)
            return sectionColors[i];
    return accent;
}

void DrawOverlayCaption(HDC dc, const wchar_t* text, RECT area,
                        UINT style, COLORREF color, bool heading = false) {
    const auto previous = SelectObject(dc, heading && captionFont ? captionFont : font);
    const auto oldColor = SetTextColor(dc, color);
    PaintText(dc, text, -1, &area, style);
    SetTextColor(dc, oldColor);
    SelectObject(dc, previous);
}
// A common information hierarchy, but each skin retains its visual language.
void ReducedMeter(HDC dc, RECT r, int percent, COLORREF color) {
    if (r.right <= r.left || r.bottom <= r.top || percent < 0) return;
    percent = std::clamp(percent, 0, 100);
    const int w = r.right-r.left, h = r.bottom-r.top;
    const auto muted = Tint(background, color, 28);
    if (skin == Skin::terminal || skin == Skin::reactor || skin == Skin::mesh || skin == Skin::patrol) {
        const int count = skin == Skin::terminal ? 14 : skin == Skin::reactor ? 9 : skin == Skin::mesh ? 18 : 12;
        for (int j=0; j<count; ++j) {
            const int l=r.left+w*j/count, rr=r.left+w*(j+1)/count-2;
            if (rr>l) FillRounded(dc,{l,r.top,rr,r.bottom},skin==Skin::reactor?3:1,
                percent*count >= (j+1)*100 ? color : muted);
        }
    } else if (skin == Skin::orbital || skin == Skin::glass || skin == Skin::core) {
        FillRounded(dc,r,h,muted);
        const int end=r.left+w*percent/100;
        if (end>r.left) FillRounded(dc,{r.left,r.top,end,r.bottom},h,color);
        if (skin == Skin::core && end>r.left+4) FillRounded(dc,{end-4,r.top,end,r.bottom},2,RGB(255,244,208));
    } else {
        FillRounded(dc,r,skin==Skin::neon?1:3,muted);
        const int end=r.left+w*percent/100;
        if (end>r.left) FillRounded(dc,{r.left,r.top,end,r.bottom},skin==Skin::pulse?5:1,color);
        if (skin==Skin::pulse && end>r.left+3) FillRounded(dc,{end-3,r.top,end,r.bottom},2,RGB(245,232,255));
    }
}
void DrawLabel(const DRAWITEMSTRUCT& item) {
    FillRect(item.hDC, &item.rcItem, brush);
    const int length = GetWindowTextLengthW(item.hwndItem);
    std::wstring label(static_cast<size_t>(length) + 1, L'\0');
    GetWindowTextW(item.hwndItem, label.data(), length + 1);
    auto area = item.rcItem;
    InflateRect(&area, -2, 0);
    const bool media = item.CtlID == mediaTitleId;
    const bool wrap = media && Mode(cards[1]) != Density::micro;
    DrawOverlayCaption(item.hDC, label.c_str(), area,
        wrap ? DT_WORDBREAK | DT_END_ELLIPSIS | DT_NOPREFIX
              : DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX,
        media ? RGB(245, 248, 252) :
            (item.CtlID == 21 || item.CtlID == 35 ? textColor : CardAccent(GetParent(item.hwndItem))),
        item.CtlID == 1 || item.CtlID == 23);
}

bool RenderAlternateDrive(HDC dc,
                          const RECT& rect,
                          const DriveRow& row,
                          bool active,
                          COLORREF color) {
    if (skin == Skin::custom || skin == Skin::orbital || skin == Skin::glass)
        return false;
    const int left = rect.left + 12, right = rect.right - 13, top = rect.top;
    if (right - left < 150)
        return false;
    auto oldFont = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    const auto value =
        row.fraction < 0
            ? std::wstring(L"—")
            : std::to_wstring(static_cast<int>(row.fraction * 100 + 0.5)) +
                  L" %";
    const auto letter = row.path.substr(0, 2);
    std::wstring name = row.title.size() > 4 ? row.title.substr(4)
                                             : UiText(L"Unidad", L"Drive");
    if (skin == Skin::terminal || skin == Skin::mesh) {
        FillRounded(dc, {left, top + 12, left + 46, top + 56}, 22,
                    Tint(background, color, 25));
        RECT badge{left, top + 12, left + 46, top + 56};
        SetTextColor(dc, color);
        PaintText(dc, letter.c_str(), -1, &badge,
                  DT_CENTER | DT_SINGLELINE | DT_VCENTER);
        RECT title{left + 60, top + 12, right - 62, top + 32};
        SetTextColor(dc, textColor);
        PaintText(dc, name.c_str(), -1, &title,
                  DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        RECT usage{left + 60, top + 36, right - 63, top + 58};
        SetTextColor(dc, secondary);
        PaintText(dc, row.usage.c_str(), -1, &usage,
                  DT_SINGLELINE | DT_END_ELLIPSIS);
        RECT action{right - 65, top + 13, right, top + 34};
        SetTextColor(dc, color);
        PaintText(dc, active ? UiText(L"Abrir ↗", L"Open ↗") : value.c_str(),
                  -1, &action, DT_RIGHT | DT_SINGLELINE);
        FillRounded(dc, {left + 60, top + 64, right, top + 65}, 1,
                    Tint(background, color, 36));
    } else {
        const bool lab = skin == Skin::neon || skin == Skin::patrol;
        const int metricX = right - (lab ? 94 : 157);
        const int labelRight = metricX - 12;
        if (!textOnly)
            FillRounded(dc, {left, top + 4, right, top + 67}, lab ? 12 : 19,
                        Tint(background, color, active ? 19 : 8));
        FillRounded(dc, {left, top + 6, left + 3, top + 65}, 3, color);
        RECT title{left + 14, top + 10, labelRight, top + 31};
        SetTextColor(dc, textColor);
        PaintText(dc, row.title.c_str(), -1, &title,
                  DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        RECT info{left + 14, top + 37, labelRight, top + 61};
        SetTextColor(dc, secondary);
        PaintText(dc, row.usage.c_str(), -1, &info,
                  DT_SINGLELINE | DT_END_ELLIPSIS);
        RECT amount{metricX, top + 9, right - 10, top + 31};
        SetTextColor(dc, color);
        PaintText(dc, active ? UiText(L"Abrir ↗", L"Open ↗") : value.c_str(),
                  -1, &amount, DT_RIGHT | DT_SINGLELINE);
        if (row.fraction >= 0) {
            if (lab) {
                const int bottom = top + 61;
                const int filled = static_cast<int>(24 * row.fraction + 0.5);
                FillRounded(dc, {right - 28, top + 37, right - 13, bottom}, 3,
                            Tint(background, color, 26));
                if (filled)
                    FillRounded(
                        dc, {right - 28, bottom - filled, right - 13, bottom},
                        3, color);
            } else {
                constexpr int blocks = 12;
                const int lit = static_cast<int>(row.fraction * blocks + 0.5);
                for (int i = 0; i < blocks; i++) {
                    const int x = metricX + 7 + i * 11;
                    const int height = 7 + i;
                    FillRounded(dc, {x, top + 58 - height, x + 8, top + 58}, 2,
                                i < lit ? color : Tint(background, color, 27));
                }
            }
        }
    }
    SelectObject(dc, oldFont);
    return true;
}
void RenderDrive(const DRAWITEMSTRUCT& item) {
    const auto accent = sectionColors[0];
    auto dc = item.hDC;
    const auto rect = item.rcItem;
    FillRect(dc, &rect, brush);
    if (item.itemID >= drives.size())
        return;
    const auto& row = drives[item.itemID];
    const bool pointed = static_cast<int>(item.itemID) == hoveredDrive;
    const bool focused = (item.itemState & ODS_FOCUS) != 0;
    const auto density = Mode(cards[0]);
    if (density != Density::full) {
        const int left = rect.left + 8, right = rect.right - 8;
        if (right - left < 120) return;
        const bool detail = density == Density::compact;
        if (!textOnly)
            FillRounded(dc, {rect.left + 2, rect.top + 1, rect.right - 2, rect.bottom - 2},
                        ReducedRadius(), Tint(background, accent, pointed || focused ? 23 : 10));
        const auto value = row.fraction < 0 ? std::wstring(L"—") :
            std::to_wstring(static_cast<int>(row.fraction * 100 + 0.5)) + L" %";
        std::wstring compactTitle = row.title;
        if (density == Density::micro && !row.path.empty() && temperatureProvider.load() != TemperatureProvider::off) {
            const auto temp = temperatures.disks.find(row.path[0]);
            if (temp != temperatures.disks.end()) {
                compactTitle = row.path.substr(0, 2) + L" · " + std::to_wstring(temp->second) + L"° " +
                    (row.title.size() > 2 ? row.title.substr(2) : L"");
            }
        }
        DrawOverlayCaption(dc, compactTitle.c_str(), {left, rect.top + 2, right - 72,
            rect.top + (detail ? 23 : density == Density::micro ? 24 : 28)}, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS, textColor);
        DrawOverlayCaption(dc, value.c_str(), {right - 70, rect.top + 2, right,
            rect.top + (detail ? 23 : density == Density::micro ? 24 : 28)}, DT_SINGLELINE | DT_VCENTER | DT_RIGHT, accent);
        if (density == Density::micro && skin != Skin::custom && row.fraction >= 0) {
            // A slim occupancy cue, outside the label and without a taller row.
            const int bottom = rect.bottom - 3;
            const int top = rect.top + 3;
            const int filled = static_cast<int>((bottom-top) * std::clamp(row.fraction,0.0,1.0));
            if (!textOnly) FillRounded(dc,{rect.left+3,top,rect.left+5,bottom},1,Tint(background,accent,28));
            if (filled > 0) FillRounded(dc,{rect.left+3,bottom-filled,rect.left+5,bottom},1,accent);
        }
        if (detail) {
            const bool meter = skin != Skin::custom && right-left > 330 && row.fraction >= 0;
            DrawOverlayCaption(dc, row.usage.c_str(), {left, rect.top + 24, meter ? right-100 : right-3,
                rect.top + 45}, DT_SINGLELINE | DT_END_ELLIPSIS, textColor);
            if (meter) ReducedMeter(dc,{right-94,rect.top+30,right-3,rect.top+39},
                static_cast<int>(row.fraction*100+0.5),accent);
        }
        return;
    }
    if (RenderAlternateDrive(dc, rect, row, pointed || focused, accent))
        return;
    const int left = rect.left + 21;
    const int right = rect.right - 23;
    if (right - left < 150)
        return;

    if (!textOnly)
        FillRounded(
            dc, {rect.left + 6, rect.top + 7, rect.right - 4, rect.bottom - 4},
            28, Tint(background, RGB(0, 0, 0), 45));
    const int lift = pointed && driveMotion ? -2 : 0;
    if (!textOnly)
        FillRounded(dc,
                    {rect.left + 3, rect.top + 3 + lift, rect.right - 7,
                     rect.bottom - 8 + lift},
                    28,
                    pointed || focused ? Tint(background, accent, 23)
                                       : Tint(background, accent, 12));

    auto oldFont = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, textColor);
    auto name = row.title;
    for (auto& c : name)
        c = static_cast<wchar_t>(std::towlower(c));
    const wchar_t* icon = L"▣";
    if (name.find(L"juego") != name.npos || name.find(L"game") != name.npos)
        icon = L"";
    else if (name.find(L"herramient") != name.npos ||
             name.find(L"tools") != name.npos)
        icon = L"";
    else if (name.find(L"dato") != name.npos || name.find(L"data") != name.npos)
        icon = L"";
    RECT symbol{left, rect.top + 9 + lift, left + 22, rect.top + 31 + lift};
    SelectObject(dc, symbolFont);
    SetTextColor(dc, accent);
    PaintText(dc, icon, -1, &symbol, DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
    SelectObject(dc, font);
    SetTextColor(dc, textColor);
    RECT title{left + 26, rect.top + 11 + lift, right - 77,
               rect.top + 31 + lift};
    PaintText(dc, row.title.c_str(), -1, &title,
              DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    if (pointed || focused) {
        RECT open{right - 74, rect.top + 11, right, rect.top + 31};
        SetTextColor(dc, accent);
        PaintText(dc, UiText(L"Abrir ↗", L"Open ↗"), -1, &open,
                  DT_SINGLELINE | DT_RIGHT);
    }
    if (row.fraction >= 0) {
        FillRounded(dc, {left, rect.top + 34, right, rect.top + 39}, 5,
                    Tint(background, textColor, 27));
        const int usedWidth = static_cast<int>((right - left) * row.fraction);
        if (usedWidth > 0)
            FillRounded(dc,
                        {left, rect.top + 34, left + usedWidth, rect.top + 39},
                        5, accent);
        const auto percent =
            std::to_wstring(static_cast<int>(row.fraction * 100 + 0.5)) + L" %";
        RECT value{right - 62, rect.top + 44, right, rect.top + 65};
        SetTextColor(dc, accent);
        PaintText(dc, percent.c_str(), -1, &value, DT_SINGLELINE | DT_RIGHT);
    }
    SetTextColor(dc, secondary);
    RECT details{left, rect.top + 44, right - 63, rect.top + 65};
    PaintText(dc, row.usage.c_str(), -1, &details,
              DT_SINGLELINE | DT_END_ELLIPSIS);
    SelectObject(dc, oldFont);
}

void DrawDrive(const DRAWITEMSTRUCT& item) {
    const auto rect = item.rcItem;
    const int width = rect.right - rect.left, height = rect.bottom - rect.top;
    if (width <= 0 || height <= 0)
        return;
    auto buffer = CreateCompatibleDC(item.hDC);
    auto bitmap =
        buffer ? CreateCompatibleBitmap(item.hDC, width, height) : nullptr;
    if (!bitmap) {
        if (buffer)
            DeleteDC(buffer);
        RenderDrive(item);
        return;
    }
    auto oldBitmap = SelectObject(buffer, bitmap);
    auto buffered = item;
    buffered.hDC = buffer;
    buffered.rcItem = {0, 0, width, height};
    RenderDrive(buffered);
    BitBlt(item.hDC, rect.left, rect.top, width, height, buffer, 0, 0, SRCCOPY);
    SelectObject(buffer, oldBitmap);
    DeleteObject(bitmap);
    DeleteDC(buffer);
}
void DrawButton(const DRAWITEMSTRUCT& item) {
    const auto accent = CardAccent(GetParent(item.hwndItem));
    FillRect(item.hDC, &item.rcItem, brush);
    RECT bounds = item.rcItem;
    InflateRect(&bounds, -1, -1);
    const bool disabled = (item.itemState & ODS_DISABLED) != 0;
    const bool selected =
        (item.itemState & ODS_SELECTED) != 0 ||
        (item.CtlID == 50 && resizeAxis == ResizeAxis::width) ||
        (item.CtlID == 51 && resizeAxis == ResizeAxis::height);
    const bool focused = (item.itemState & ODS_FOCUS) != 0;
    if (!textOnly) {
        const auto parent = GetParent(item.hwndItem);
        int radius = 12;
        for (const auto& card : cards)
            if (card.window == parent && Mode(card) != Density::full) { radius = ReducedRadius(); break; }
        FillRounded(item.hDC, bounds, radius,
                    Tint(background, accent,
                         disabled   ? 7
                         : selected ? 32
                         : focused  ? 25
                                    : 15));
    } else if (!disabled && (selected || focused)) {
        auto pen = CreatePen(PS_SOLID, 1, accent);
        auto oldPen = SelectObject(item.hDC, pen);
        auto oldBrush = SelectObject(item.hDC, GetStockObject(NULL_BRUSH));
        RoundRect(item.hDC, bounds.left, bounds.top, bounds.right,
                  bounds.bottom, 12, 12);
        SelectObject(item.hDC, oldBrush);
        SelectObject(item.hDC, oldPen);
        DeleteObject(pen);
    }
    wchar_t label[128]{};
    GetWindowTextW(item.hwndItem, label, ARRAYSIZE(label));
    auto oldFont = SelectObject(item.hDC, font);
    SetBkMode(item.hDC, TRANSPARENT);
    SetTextColor(item.hDC, disabled ? secondary : textColor);
    PaintText(
        item.hDC, label, -1, &bounds,
        DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    SelectObject(item.hDC, oldFont);
}

void DrawAudioRow(const DRAWITEMSTRUCT& item) {
    const auto accent = sectionColors[1];
    auto dc = item.hDC;
    const bool popup = item.CtlID == 20 && !(item.itemState & ODS_COMBOBOXEDIT);
    FillRect(dc, &item.rcItem, popup ? solidBrush : brush);
    if (item.itemID == static_cast<UINT>(-1))
        return;
    auto bounds = item.rcItem;
    InflateRect(&bounds, -2, -2);
    const bool selected = (item.itemState & ODS_SELECTED) != 0;
    if (!textOnly || popup)
        FillRounded(dc, bounds, 12,
                    Tint(background, accent, selected ? 24 : 11));
    wchar_t* label = nullptr;
    auto combo = item.CtlID == 20;
    auto length = SendMessageW(
        item.hwndItem, combo ? CB_GETLBTEXTLEN : LB_GETTEXTLEN, item.itemID, 0);
    if (length < 0)
        return;
    std::wstring value(static_cast<size_t>(length) + 1, L'\0');
    label = value.data();
    SendMessageW(item.hwndItem, combo ? CB_GETLBTEXT : LB_GETTEXT, item.itemID,
                 reinterpret_cast<LPARAM>(label));
    if (combo && (item.itemState & ODS_COMBOBOXEDIT))
        bounds.right -= 3;
    bounds.left += 8;
    bounds.right -= 8;
    auto oldFont = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, RGB(245, 248, 252));
    PaintText(dc, label, -1, &bounds,
              DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX);
    SelectObject(dc, oldFont);
}

void DrawCompactItem(const DRAWITEMSTRUCT& item,
                     void (*draw)(const DRAWITEMSTRUCT&)) {
    const int width = item.rcItem.right - item.rcItem.left,
              height = item.rcItem.bottom - item.rcItem.top;
    if (width <= 0 || height <= 0)
        return;
    if (widthScale == 100 && heightScale == 100 && panelDpi == 96) {
        draw(item);
        return;
    }
    const int logicalWidth = LogicalX(width), logicalHeight = LogicalY(height);
    if (logicalWidth <= 0 || logicalHeight <= 0)
        return;
    const int saved = SaveDC(item.hDC);
    if (!saved) {
        draw(item);
        return;
    }
    MapPanelDrawing(item.hDC, item.rcItem, logicalWidth, logicalHeight);
    auto model = item;
    model.rcItem = {0, 0, logicalWidth, logicalHeight};
    draw(model);
    RestoreDC(item.hDC, saved);
}
void DrawSectionOutline(HDC dc, const RECT& bounds, COLORREF color) {
    auto oldBrush = SelectObject(dc, GetStockObject(NULL_BRUSH));
    auto shadow = CreatePen(PS_SOLID, 3, RGB(14, 17, 25));
    auto line = CreatePen(PS_SOLID, 1, color);
    auto oldPen = SelectObject(dc, shadow);
    PaintShape(dc, {3, 3, bounds.right - 3, bounds.bottom - 3}, 24);
    SelectObject(dc, line);
    PaintShape(dc, {3, 3, bounds.right - 3, bounds.bottom - 3}, 24);
    SelectObject(dc, oldPen);
    SelectObject(dc, oldBrush);
    DeleteObject(line);
    DeleteObject(shadow);
}

void DrawSkinHeader(HDC dc, const RECT& bounds, COLORREF color) {
    if (skin == Skin::custom || textOnly)
        return;
    auto pen = CreatePen(PS_SOLID, 1, Tint(background, color, 57));
    auto previous = SelectObject(dc, pen);
    if (skin == Skin::terminal || skin == Skin::patrol || skin == Skin::mesh) {
        MoveToEx(dc, 12, 36, nullptr);
        LineTo(dc, bounds.right - 12, 36);
        for (int x = 12; x < 68; x += 8) {
            MoveToEx(dc, x, 33, nullptr);
            LineTo(dc, x, 36);
        }
    } else if (skin == Skin::orbital || skin == Skin::glass) {
        MoveToEx(dc, 18, 36, nullptr);
        LineTo(dc, bounds.right - 18, 36);
        FillRounded(dc, {12, 33, 18, 39}, 6, color);
        FillRounded(dc, {bounds.right - 18, 33, bounds.right - 12, 39}, 6,
                    color);
    } else {
        POINT trace[]{{12, 36}, {143, 36}, {154, 29}, {174, 29}};
        Polyline(dc, trace, ARRAYSIZE(trace));
        if (skin == Skin::reactor) {
            for (int i = 0; i < 4; i++) {
                MoveToEx(dc, 14 + i * 8, 28, nullptr);
                LineTo(dc, 18 + i * 8, 24);
            }
        }
    }
    SelectObject(dc, previous);
    DeleteObject(pen);
}
bool PaintTouches(const PAINTSTRUCT& paint, const RECT& area) {
    RECT intersection{};
    return IntersectRect(&intersection, &paint.rcPaint, &area) != FALSE;
}
void DrawBarGauge(HDC dc,
                  int centerX,
                  int centerY,
                  const wchar_t* label,
                  int value,
                  double shown,
                  COLORREF color) {
    const int left = centerX - 72, right = centerX + 72, top = centerY - 58,
              bottom = centerY + 67;
    const bool vertical = skin == Skin::neon;
    if (!textOnly)
        FillRounded(dc, {left, top, right, bottom}, vertical ? 12 : 24,
                    Tint(background, color, 10));
    auto previous = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, secondary);
    RECT name{left + 6, vertical ? bottom - 25 : top + 8, right - 6,
              vertical ? bottom - 4 : top + 30};
    PaintText(dc, label, -1, &name,
              DT_CENTER | DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
    SelectObject(dc, gaugeFont ? gaugeFont : font);
    SetTextColor(dc, textColor);
    const std::wstring digits =
        value < 0 ? L"—" : std::to_wstring(value) + L" %";
    RECT amount{left + 5, vertical ? top + 39 : top + 37,
                vertical ? right - 31 : right - 5, top + 76};
    PaintText(dc, digits.c_str(), -1, &amount,
              DT_CENTER | DT_SINGLELINE | DT_VCENTER);
    SelectObject(dc, previous);
    const double level = std::clamp(shown, 0.0, 100.0) / 100.0;
    const auto track = Tint(background, color, 31);
    if (vertical) {
        const int x = right - 29;
        constexpr int blocks = 9;
        for (int i = 0; i < blocks; i++) {
            const int y = bottom - 30 - i * 9;
            const double fill = std::clamp(level * blocks - i, 0.0, 1.0);
            FillRounded(dc, {x, y - 6, x + 16, y}, 2, track);
            const int height = static_cast<int>(fill * 6 + 0.5);
            if (height > 0)
                FillRounded(dc, {x, y - height, x + 16, y}, 2, color);
        }
    } else {
        const int start = left + 14, end = right - 14, y = top + 92;
        FillRounded(dc, {start, y, end, y + 6}, 6, track);
        const int width = static_cast<int>(std::lround((end - start) * level));
        if (width > 0)
            FillRounded(dc, {start, y, start + width, y + 6}, 6, color);
    }
}
void DrawGauge(HDC dc,
               int centerX,
               int centerY,
               const wchar_t* label,
               int value,
               double shown,
               COLORREF color) {
    if (skin == Skin::neon || skin == Skin::terminal) {
        DrawBarGauge(dc, centerX, centerY, label, value, shown, color);
        return;
    }
    constexpr int radius = 53;
    const int segments = skin == Skin::terminal  ? 12
                         : skin == Skin::reactor ? 16
                                                 : 24;
    constexpr double pi = 3.14159265358979323846;
    if (!textOnly)
        FillRounded(dc,
                    {centerX - 77, centerY - 65, centerX + 77, centerY + 79},
                    24, Tint(background, color, 10));
    auto point = [&](double index) {
        const double start = skin == Skin::orbital    ? 112.0
                             : skin == Skin::terminal ? 180.0
                                                      : 140.0;
        const double sweep = skin == Skin::orbital    ? 316.0
                             : skin == Skin::terminal ? 180.0
                                                      : 260.0;
        const double angle = (start + sweep * index / segments) * pi / 180.0;
        return POINT{
            centerX + static_cast<int>(std::lround(radius * std::cos(angle))),
            centerY + static_cast<int>(std::lround(radius * std::sin(angle)))};
    };
    auto track = CreatePen(PS_SOLID, textOnly ? 2 : 4,
                           textOnly ? Tint(RGB(48, 57, 72), color, 30)
                                    : Tint(background, color, 23));
    auto active = CreatePen(PS_SOLID,
                            skin == Skin::reactor ? 7
                            : textOnly            ? 4
                                                  : 5,
                            color);
    auto previous = SelectObject(dc, track);
    const double progress = std::clamp(shown, 0.0, 100.0) * segments / 100.0;
    for (int i = 0; i < segments; i++) {
        const double gap = skin == Skin::orbital    ? 0.02
                           : skin == Skin::terminal ? 0.26
                                                    : 0.12;
        POINT path[]{point(i + gap), point(i + 0.5), point(i + 1 - gap)};
        SelectObject(dc, track);
        Polyline(dc, path, 3);
        if (progress > i + gap) {
            const auto end = std::min(i + 1 - gap, progress);
            POINT lit[]{point(i + gap), point((i + gap + end) / 2), point(end)};
            SelectObject(dc, active);
            Polyline(dc, lit, 3);
        }
    }
    SelectObject(dc, previous);
    DeleteObject(active);
    DeleteObject(track);
    auto oldFont = SelectObject(dc, gaugeFont ? gaugeFont : font);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, textColor);
    std::wstring number = value < 0 ? L"—" : std::to_wstring(value) + L" %";
    RECT digits{centerX - 42, centerY - 18, centerX + 42, centerY + 17};
    PaintText(dc, number.c_str(), -1, &digits,
              DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SelectObject(dc, font);
    SetTextColor(dc, color);
    RECT title{centerX - 70, centerY + 51, centerX + 70, centerY + 74};
    PaintText(dc, label, -1, &title, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SelectObject(dc, oldFont);
}

void StopLoopback() {
    if (loopClient) loopClient->Stop();
    if (loopCapture) loopCapture->Release();
    if (loopClient) loopClient->Release();
    if (loopFormat) CoTaskMemFree(loopFormat);
    loopCapture = nullptr;
    loopClient = nullptr;
    loopFormat = nullptr;
    pcmReady = false;
    pcmLow.fill(0);
    pcmHigh.fill(0);
}
void EnsureLoopback() {
    if (loopClient || !audio || waveEndpoint.empty() || !showWave ||
        audioBottom != AudioBottom::waveform || allFolded || cards[1].folded ||
        GetTickCount64() < nextLoopRetry)
        return;
    nextLoopRetry = GetTickCount64() + 3000;
    IMMDevice* device{};
    if (FAILED(audio->GetDevice(waveEndpoint.c_str(), &device))) return;
    const auto hr = device->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr,
                                    reinterpret_cast<void**>(&loopClient));
    device->Release();
    if (FAILED(hr) || !loopClient || FAILED(loopClient->GetMixFormat(&loopFormat)) ||
        !loopFormat || FAILED(loopClient->Initialize(AUDCLNT_SHAREMODE_SHARED,
            AUDCLNT_STREAMFLAGS_LOOPBACK, 1000000, 0, loopFormat, nullptr)) ||
        FAILED(loopClient->GetService(__uuidof(IAudioCaptureClient),
                                     reinterpret_cast<void**>(&loopCapture))) ||
        FAILED(loopClient->Start())) {
        StopLoopback();
    }
}
float DecodePcm(const BYTE* sample, unsigned format, unsigned bits) {
    if (format == WAVE_FORMAT_IEEE_FLOAT && bits == 32) {
        float value{}; std::memcpy(&value, sample, sizeof(value));
        return std::isfinite(value) ? std::clamp(value, -1.0f, 1.0f) : 0.0f;
    }
    if (format != WAVE_FORMAT_PCM) return 0;
    if (bits == 8) return (static_cast<int>(sample[0]) - 128) / 128.0f;
    if (bits == 16) {
        short value{}; std::memcpy(&value, sample, sizeof(value));
        return value / 32768.0f;
    }
    if (bits == 24) {
        int value = sample[0] | (sample[1] << 8) | (sample[2] << 16);
        if (value & 0x800000) value -= 0x1000000;
        return value / 8388608.0f;
    }
    if (bits == 32) {
        int value{}; std::memcpy(&value, sample, sizeof(value));
        return static_cast<float>(value / 2147483648.0);
    }
    return 0;
}
bool ReadLoopback() {
    EnsureLoopback();
    if (!loopCapture || !loopFormat) return false;
    unsigned format = loopFormat->wFormatTag;
    if (format == WAVE_FORMAT_EXTENSIBLE && loopFormat->cbSize >= 22)
        format = reinterpret_cast<const WAVEFORMATEXTENSIBLE*>(loopFormat)->SubFormat.Data1;
    const unsigned bits = loopFormat->wBitsPerSample;
    const unsigned bytes = bits / 8, channels = loopFormat->nChannels;
    const unsigned stride = loopFormat->nBlockAlign;
    if (!channels || !bytes || stride < channels * bytes ||
        !((format == WAVE_FORMAT_IEEE_FLOAT && bits == 32) ||
          (format == WAVE_FORMAT_PCM && (bits == 8 || bits == 16 || bits == 24 || bits == 32)))) {
        StopLoopback(); return false;
    }
    bool received = false;
    for (int packet = 0; packet < 32; ++packet) {
        UINT32 pending{};
        if (FAILED(loopCapture->GetNextPacketSize(&pending))) {
            StopLoopback(); return false;
        }
        if (!pending) break;
        BYTE* data{}; UINT32 frames{}; DWORD flags{};
        if (FAILED(loopCapture->GetBuffer(&data, &frames, &flags, nullptr, nullptr))) {
            StopLoopback(); return false;
        }
        if (frames) {
            received = true;
            pcmLow.fill(0); pcmHigh.fill(0);
            if (data && !(flags & AUDCLNT_BUFFERFLAGS_SILENT) && !waveMuted) {
                for (UINT32 i = 0; i < frames; ++i) {
                    const size_t bin = static_cast<size_t>(i) * pcmLow.size() / frames;
                    for (unsigned c = 0; c < channels; ++c) {
                        const float v = DecodePcm(data + static_cast<size_t>(i) * stride + c * bytes, format, bits);
                        pcmLow[bin] = std::min(pcmLow[bin], v);
                        pcmHigh[bin] = std::max(pcmHigh[bin], v);
                    }
                }
            }
        }
        if (FAILED(loopCapture->ReleaseBuffer(frames))) {
            StopLoopback(); return false;
        }
    }
    if (!received) { pcmLow.fill(0); pcmHigh.fill(0); }
    pcmReady = true;
    return true;
}
void DrawAudioWave(HDC dc) {
    const auto color = sectionColors[1];
    const bool micro = Mode(cards[1]) == Density::micro;
    if (waveArea.bottom - waveArea.top < (micro ? 30 : 40)) return;
    if (!textOnly)
        FillRounded(dc, waveArea, Mode(cards[1]) == Density::full ? 15 : ReducedRadius(), Tint(background, color, 8));
    auto previous = SelectObject(dc, font);
    SetTextColor(dc, color);
    RECT title{waveArea.left + 6, waveArea.top + 4,
               micro ? waveArea.left + 70 : waveArea.right - 8, waveArea.top + 26};
    PaintText(dc, micro ? (pcmReady ? UiText(L"Onda", L"Wave") : UiText(L"Nivel", L"Level")) :
                  (pcmReady ? UiText(L"Onda de audio · salida activa", L"Audio waveform · active output")
                          : UiText(L"Nivel de audio · salida activa", L"Audio level · active output")),
              -1, &title, DT_SINGLELINE | DT_END_ELLIPSIS);
    SelectObject(dc, previous);
    const int left = waveArea.left + (micro ? 74 : 10), right = waveArea.right - 10;
    const int top = waveArea.top + (micro ? 5 : 30), bottom = waveArea.bottom - (micro ? 5 : 8);
    if (right <= left || bottom <= top) return;
    const int mid = (top + bottom) / 2, amplitude = std::max(1, (bottom - top) / 2 - 2);
    auto grid = CreatePen(PS_SOLID, 1, textOnly ? RGB(100, 110, 120) : Tint(background, color, 30));
    auto signal = CreatePen(PS_SOLID, 2, color);
    auto old = SelectObject(dc, grid);
    MoveToEx(dc, left, mid, nullptr); LineTo(dc, right, mid);
    SelectObject(dc, signal);
    if (!waveMuted && pcmReady) {
        for (size_t i = 0; i < pcmLow.size(); ++i) {
            const int x = left + static_cast<int>((right - left) * i / (pcmLow.size() - 1));
            const int y1 = mid - static_cast<int>(std::lround(pcmHigh[i] * amplitude));
            const int y2 = mid - static_cast<int>(std::lround(pcmLow[i] * amplitude));
            MoveToEx(dc, x, y1, nullptr); LineTo(dc, x, y2 + 1);
        }
    } else if (!waveMuted) {
        // Fallback when the endpoint doesn't allow loopback: real peak history,
        // not fabricated PCM samples. Label explicitly describes the fallback.
        for (size_t i = 0; i < ARRAYSIZE(wave); ++i) {
            const int x = left + static_cast<int>((right - left) * i / (ARRAYSIZE(wave) - 1));
            const int level = static_cast<int>(std::sqrt(std::clamp(wave[i], 0.0f, 1.0f)) * amplitude);
            MoveToEx(dc, x, mid - level, nullptr); LineTo(dc, x, mid + level + 1);
        }
    }
    SelectObject(dc, old); DeleteObject(signal); DeleteObject(grid);
}

void AnimatePanel() {
    if (allFolded)
        return;
    if (skin == Skin::custom && cards[3].window && !cards[3].folded) {
        bool redraw = false;
        for (int i = 0; i < 3; i++) {
            const auto value = gaugeValues[i];
            if (gaugeMotion[i] == value)
                continue;
            const auto delta = value - gaugeMotion[i];
            if (!motion || value < 0 || gaugeMotion[i] < 0 ||
                std::abs(delta) < 0.6)
                gaugeMotion[i] = value;
            else
                gaugeMotion[i] += delta * 0.12;
            redraw = true;
        }
        if (redraw)
            InvalidateCard(cards[3].window, gaugeArea);
    }
    if (cards[1].window && !cards[1].folded && showWave &&
        audioBottom == AudioBottom::waveform) {
        const bool wasPcm = pcmReady;
        const auto previousLow = pcmLow, previousHigh = pcmHigh;
        const bool hadPeak = std::any_of(std::begin(wave), std::end(wave),
                                        [](float v) { return v > 0.001f; });
        const bool pcm = ReadLoopback();
        float peak = 0;
        if (!pcm && waveMeter && !waveMuted)
            waveMeter->GetPeakValue(&peak);
        std::move(wave + 1, wave + ARRAYSIZE(wave), wave);
        wave[ARRAYSIZE(wave) - 1] = peak;
        if (pcm != wasPcm || pcmLow != previousLow || pcmHigh != previousHigh ||
            (!pcm && (hadPeak || peak > 0.001f)))
            InvalidateCard(cards[1].window, waveArea);
    }

    if (binFlashUntil && GetTickCount64() >= binFlashUntil) {
        binFlashUntil = 0;
        if (cards[2].window)
            InvalidateCard(cards[2].window, binStatusArea);
    }
}
int DriveAtPoint(HWND list, LPARAM point) {
    auto hit = SendMessageW(list, LB_ITEMFROMPOINT, 0, point);
    if (HIWORD(hit) || LOWORD(hit) >= drives.size())
        return -1;
    RECT rect{};
    const int index = LOWORD(hit);
    if (SendMessageW(list, LB_GETITEMRECT, index,
                     reinterpret_cast<LPARAM>(&rect)) == LB_ERR)
        return -1;
    const POINT mouse{static_cast<short>(LOWORD(point)),
                      static_cast<short>(HIWORD(point))};
    const RECT body{rect.left + ScaleX(3), rect.top + ScaleY(3),
                    rect.right - ScaleX(7), rect.bottom - ScaleY(8)};
    return PtInRect(&body, mouse) ? index : -1;
}

LRESULT CALLBACK DriveListProc(HWND list,
                               UINT message,
                               WPARAM wp,
                               LPARAM lp,
                               UINT_PTR id,
                               DWORD_PTR) {
    if (message == WM_ERASEBKGND) {
        RECT blank{};
        GetClientRect(list, &blank);
        RECT last{};
        if (!drives.empty() &&
            SendMessageW(list, LB_GETITEMRECT, drives.size() - 1,
                         reinterpret_cast<LPARAM>(&last)) != LB_ERR)
            blank.top = std::clamp(last.bottom, blank.top, blank.bottom);
        if (blank.top < blank.bottom)
            FillRect(reinterpret_cast<HDC>(wp), &blank, brush);
        return 1;
    }
    if (message == WM_MOUSEMOVE) {
        TRACKMOUSEEVENT tracking{sizeof(tracking), TME_LEAVE, list, 0};
        TrackMouseEvent(&tracking);
        const int index = DriveAtPoint(list, lp);
        if (hoveredDrive != index) {
            const int previous = hoveredDrive;
            hoveredDrive = index;
            InvalidateDriveRow(list, previous);
            InvalidateDriveRow(list, index);
        }
    }
    if (message == WM_MOUSELEAVE) {
        const int previous = hoveredDrive;
        hoveredDrive = -1;
        InvalidateDriveRow(list, previous);
    }
    if (message == WM_LBUTTONUP) {
        const int index = DriveAtPoint(list, lp);
        auto result = DefSubclassProc(list, message, wp, lp);
        if (index >= 0)
            OpenDrive(GetParent(list), drives[index].path.c_str());
        return result;
    }
    if (message == WM_KEYDOWN && wp == VK_RETURN) {
        const auto index = SendMessageW(list, LB_GETCURSEL, 0, 0);
        if (index >= 0 && static_cast<size_t>(index) < drives.size())
            OpenDrive(GetParent(list), drives[index].path.c_str());
        return 0;
    }
    if (message == WM_NCDESTROY)
        RemoveWindowSubclass(list, DriveListProc, id);
    return DefSubclassProc(list, message, wp, lp);
}
bool IsDisplayAudio(IPropertyStore* properties, const std::wstring& name) {
    PROPVARIANT value{};
    bool display = SUCCEEDED(properties->GetValue(formFactor, &value)) &&
                   value.vt == VT_UI4 &&
                   value.ulVal == DigitalAudioDisplayDevice;
    PropVariantClear(&value);
    std::wstring upper = name;
    CharUpperBuffW(upper.data(), static_cast<DWORD>(upper.size()));
    return display || upper.find(L"HDMI") != upper.npos ||
           upper.find(L"DISPLAYPORT") != upper.npos;
}
std::wstring EndpointId(IMMDevice* device) {
    LPWSTR raw{};
    if (!device || FAILED(device->GetId(&raw)))
        return {};
    std::wstring id = raw;
    CoTaskMemFree(raw);
    return id;
}
template <class T>
T* AudioInterface(const std::wstring& id) {
    IMMDevice* device{};
    if (!audio || id.empty() || FAILED(audio->GetDevice(id.c_str(), &device)))
        return nullptr;
    T* result{};
    device->Activate(__uuidof(T), CLSCTX_ALL, nullptr,
                     reinterpret_cast<void**>(&result));
    device->Release();
    return result;
}
std::wstring ActiveOutput() {
    IMMDevice* device{};
    if (!audio ||
        FAILED(audio->GetDefaultAudioEndpoint(eRender, eMultimedia, &device)))
        return {};
    auto id = EndpointId(device);
    device->Release();
    return id;
}
std::wstring ProcessName(DWORD pid) {
    if (!pid)
        return UiText(L"Sonidos del sistema", L"System sounds");
    wchar_t path[1024];
    DWORD length = ARRAYSIZE(path);
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (process) {
        BOOL ok = QueryFullProcessImageNameW(process, 0, path, &length);
        CloseHandle(process);
        if (ok) {
            std::wstring full(path, length);
            auto slash = full.find_last_of(L'\\');
            return full.substr(slash == full.npos ? 0 : slash + 1);
        }
    }
    return UiText(L"Proceso ", L"Process ") + std::to_wstring(pid);
}
template <class F>
void EachSession(const std::wstring& id, F callback) {
    auto manager = AudioInterface<IAudioSessionManager2>(id);
    if (!manager)
        return;
    IAudioSessionEnumerator* all{};
    if (SUCCEEDED(manager->GetSessionEnumerator(&all))) {
        int count{};
        all->GetCount(&count);
        for (int i = 0; i < count; i++) {
            IAudioSessionControl* session{};
            if (FAILED(all->GetSession(i, &session)))
                continue;
            IAudioSessionControl2* info{};
            if (SUCCEEDED(
                    session->QueryInterface(__uuidof(IAudioSessionControl2),
                                            reinterpret_cast<void**>(&info)))) {
                LPWSTR instance{};
                if (SUCCEEDED(info->GetSessionInstanceIdentifier(&instance)) &&
                    instance) {
                    callback(info, std::wstring(instance));
                    CoTaskMemFree(instance);
                }
                info->Release();
            }
            session->Release();
        }
        all->Release();
    }
    manager->Release();
}
std::wstring SelectedOutput(Card& card) {
    auto index = SendMessageW(card.list, CB_GETCURSEL, 0, 0);
    return index >= 0 && static_cast<size_t>(index) < outputs.size()
               ? outputs[index].id
               : L"";
}
void RefreshMixer(Card& card, const std::wstring& id) {
    std::wstring selected;
    LRESULT index = SendMessageW(card.sessions, LB_GETCURSEL, 0, 0);
    if (index >= 0 && static_cast<size_t>(index) < sessions.size())
        selected = sessions[index].id;
    std::vector<Session> next;
    std::vector<std::wstring> rows;
    EachSession(id, [&](IAudioSessionControl2* info, const std::wstring& sid) {
        AudioSessionState state{};
        if (FAILED(info->GetState(&state)) || state == AudioSessionStateExpired)
            return;
        DWORD pid{};
        info->GetProcessId(&pid);
        auto name = ProcessName(pid);
        float peak{};
        SessionMeter* meter{};
        if (SUCCEEDED(info->QueryInterface(sessionMeterId,
                                           reinterpret_cast<void**>(&meter)))) {
            meter->GetPeakValue(&peak);
            meter->Release();
        }
        next.push_back({name, sid, pid, peak > 0.001f});
        rows.push_back((peak > 0.001f ? L"●  " : L"○  ") + name);
        if (sid == selected && GetCapture() != card.sessionSlider) {
            ISimpleAudioVolume* volume{};
            if (SUCCEEDED(
                    info->QueryInterface(__uuidof(ISimpleAudioVolume),
                                         reinterpret_cast<void**>(&volume)))) {
                float level{};
                BOOL mute{};
                volume->GetMasterVolume(&level);
                volume->GetMute(&mute);
                UpdateSlider(card.sessionSlider,
                             static_cast<int>(level * 100 + 0.5f));
                UpdateLabel(card.sessionMute,
                            mute ? UiText(L"Activar app", L"Unmute app")
                                 : UiText(L"Silenciar app", L"Mute app"));
                volume->Release();
            }
        }
    });
    static std::vector<std::wstring> lastRows;
    static std::wstring lastDevice;
    if (rows != lastRows || id != lastDevice) {
        SetList(card.sessions, rows);
        SendMessageW(card.sessions, LB_SETCURSEL, -1, 0);
        for (size_t i = 0; i < next.size(); i++)
            if (next[i].id == selected)
                SendMessageW(card.sessions, LB_SETCURSEL, i, 0);
        lastRows = std::move(rows);
        lastDevice = id;
    }
    const int oldRows = MixerRows();
    sessions = std::move(next);
    if (MixerRows() != oldRows && HasMixer(Mode(card)) &&
        !card.folded && !allFolded && panelHost)
        ApplyLayout();
    SendMessageW(card.sessions, LB_SETTOPINDEX, 0, 0);
    bool hasSession = SendMessageW(card.sessions, LB_GETCURSEL, 0, 0) >= 0;
    EnableWindow(card.sessionSlider, hasSession);
    EnableWindow(card.sessionMute, hasSession);
}
void RefreshStereoMix(Card& card) {
    stereoMixId.clear();
    IMMDeviceCollection* devices{};
    if (audio && SUCCEEDED(audio->EnumAudioEndpoints(
                     eCapture, DEVICE_STATE_ACTIVE, &devices))) {
        UINT count{};
        devices->GetCount(&count);
        for (UINT i = 0; i < count && stereoMixId.empty(); i++) {
            IMMDevice* device{};
            if (FAILED(devices->Item(i, &device)))
                continue;
            IPropertyStore* properties{};
            if (SUCCEEDED(device->OpenPropertyStore(STGM_READ, &properties))) {
                PROPVARIANT value{};
                if (SUCCEEDED(properties->GetValue(PKEY_Device_FriendlyName,
                                                   &value)) &&
                    value.vt == VT_LPWSTR) {
                    std::wstring name = value.pwszVal;
                    for (auto& c : name)
                        c = static_cast<wchar_t>(std::towlower(c));
                    if (name.find(L"mezcla estéreo") != name.npos ||
                        name.find(L"stereo mix") != name.npos ||
                        name.find(L"what u hear") != name.npos ||
                        name.find(L"what you hear") != name.npos ||
                        name.find(L"lo que se oye") != name.npos ||
                        name.find(L"lo que escuchas") != name.npos)
                        stereoMixId = EndpointId(device);
                }
                PropVariantClear(&value);
                properties->Release();
            }
            device->Release();
        }
        devices->Release();
    }
    IMMDevice* capture{};
    bool selected = false;
    if (audio && SUCCEEDED(audio->GetDefaultAudioEndpoint(eCapture, eMultimedia,
                                                          &capture))) {
        selected = !stereoMixId.empty() && EndpointId(capture) == stereoMixId;
        capture->Release();
    }
    HWND button = GetDlgItem(card.window, 29);
    if (Mode(card) != Density::micro)
        UpdateLabel(button, selected ? UiText(L"Mezcla estéreo · entrada activa",
                                          L"Stereo Mix · active input")
                        : stereoMixId.empty()
                            ? UiText(L"Mezcla estéreo · entrada no habilitada",
                                     L"Stereo Mix · input disabled")
                            : UiText(L"Usar Mezcla estéreo como entrada",
                                     L"Use Stereo Mix as input"));
    if (Mode(card) == Density::micro)
        UpdateLabel(button, selected ? UiText(L"Activa", L"Active") :
            stereoMixId.empty() ? UiText(L"No disp.", L"Unavailable") : UiText(L"Activar", L"Enable"));
    EnableWindow(button, !stereoMixId.empty() && !selected);
    HWND slider = GetDlgItem(card.window, 34);
    HWND label = GetDlgItem(card.window, 35);
    auto mix = AudioInterface<IAudioEndpointVolume>(stereoMixId);
    float level{};
    const bool available =
        mix && SUCCEEDED(mix->GetMasterVolumeLevelScalar(&level));
    EnableWindow(slider, available);
    if (available) {
        const int percent = static_cast<int>(level * 100 + 0.5f);
        UpdateSlider(slider, percent);
        UpdateLabel(label, (UiText(L"Lo que se oye  ·  ", L"What U Hear  ·  ") +
                            std::to_wstring(percent) + L" %")
                               .c_str());
    } else {
        UpdateSlider(slider, 0);
        UpdateLabel(label, UiText(L"Lo que se oye  ·  no disponible",
                                  L"What U Hear  ·  unavailable"));
    }
    if (mix)
        mix->Release();
}

void SelectStereoMix(Card& card) {
    RefreshStereoMix(card);
    if (stereoMixId.empty())
        return;
    AudioPolicy* policy{};
    auto result =
        CoCreateInstance(policyClass, nullptr, CLSCTX_ALL, policyInterface,
                         reinterpret_cast<void**>(&policy));
    if (SUCCEEDED(result)) {
        result = policy->SetDefaultEndpoint(stereoMixId.c_str(), eMultimedia);
        if (SUCCEEDED(result))
            policy->SetDefaultEndpoint(stereoMixId.c_str(), eConsole);
        policy->Release();
    }
    if (FAILED(result))
        MessageBoxW(card.window,
                    UiText(L"No se pudo seleccionar la entrada de grabación.",
                           L"Could not select the recording input."),
                    L"Audio", MB_OK | MB_ICONWARNING);
    RefreshStereoMix(card);
}
void SetWaveEndpoint(const std::wstring& id, bool muted) {
    const bool outputChanged = waveEndpoint != id;
    const bool muteChanged = waveMuted != muted;
    if (outputChanged) {
        StopLoopback();
        nextLoopRetry = 0;
        if (waveMeter)
            waveMeter->Release();
        waveMeter = nullptr;
        waveEndpoint = id;
        if (audio && !id.empty()) {
            IMMDevice* device{};
            if (SUCCEEDED(audio->GetDevice(id.c_str(), &device))) {
                device->Activate(sessionMeterId, CLSCTX_ALL, nullptr,
                                 reinterpret_cast<void**>(&waveMeter));
                device->Release();
            }
        }
        std::fill(std::begin(wave), std::end(wave), 0);
    }
    if (muted)
        std::fill(std::begin(wave), std::end(wave), 0);
    waveMuted = muted;
    EnsureLoopback();
    if (cards[1].window && (outputChanged || muteChanged))
        InvalidateCard(cards[1].window, waveArea);
}
bool MediaReady(const winrt::Windows::Foundation::IAsyncInfo& operation) {
    using Status = winrt::Windows::Foundation::AsyncStatus;
    for (int attempt = 0; attempt < 28; attempt++) {
        const auto status = operation.Status();
        if (status != Status::Started)
            return status == Status::Completed;
        if (WaitForSingleObject(mediaStop, 30) != WAIT_TIMEOUT)
            break;
    }
    operation.Cancel();
    return false;
}

DWORD WINAPI RunMedia(void*) {
    using namespace winrt::Windows::Media::Control;
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
    } catch (...) {
        return 0;
    }
    {
        GlobalSystemMediaTransportControlsSessionManager manager{nullptr};
        const HANDLE events[]{mediaStop, mediaWake};
        ULONGLONG retryAfter = 0;
        while (WaitForSingleObject(mediaStop, 0) == WAIT_TIMEOUT) {
            if (mediaVisible.load()) {
                MediaState fresh;
                std::vector<MediaCommand> pending;
                {
                    std::lock_guard lock(mediaMutex);
                    pending.swap(mediaCommands);
                }
                try {
                    if (!manager && GetTickCount64() < retryAfter)
                        fresh.nativeKeys = true;
                    else if (!manager) {
                        const auto request =
                            GlobalSystemMediaTransportControlsSessionManager::
                                RequestAsync();
                        if (MediaReady(request))
                            manager = request.GetResults();
                        else {
                            fresh.nativeKeys = true;
                            retryAfter = GetTickCount64() + 10000;
                        }
                    }
                    const auto session =
                        manager ? manager.GetCurrentSession()
                                : GlobalSystemMediaTransportControlsSession{
                                      nullptr};
                    if (session) {
                        for (auto command : pending) {
                            if (WaitForSingleObject(mediaStop, 0) !=
                                    WAIT_TIMEOUT ||
                                !mediaVisible.load())
                                break;
                            if (command == MediaCommand::previous) {
                                const auto action =
                                    session.TrySkipPreviousAsync();
                                MediaReady(action);
                            } else if (command == MediaCommand::next) {
                                const auto action = session.TrySkipNextAsync();
                                MediaReady(action);
                            } else {
                                const auto info = session.GetPlaybackInfo();
                                const auto controls = info.Controls();
                                const bool playing =
                                    info.PlaybackStatus() ==
                                    GlobalSystemMediaTransportControlsSessionPlaybackStatus::
                                        Playing;
                                if (controls.IsPlayPauseToggleEnabled()) {
                                    const auto action =
                                        session.TryTogglePlayPauseAsync();
                                    MediaReady(action);
                                } else if (playing &&
                                           controls.IsPauseEnabled()) {
                                    const auto action = session.TryPauseAsync();
                                    MediaReady(action);
                                } else if (!playing &&
                                           controls.IsPlayEnabled()) {
                                    const auto action = session.TryPlayAsync();
                                    MediaReady(action);
                                }
                            }
                        }
                        fresh.available = true;
                        const auto info = session.GetPlaybackInfo();
                        fresh.playing =
                            info.PlaybackStatus() ==
                            GlobalSystemMediaTransportControlsSessionPlaybackStatus::
                                Playing;
                        const auto controls = info.Controls();
                        fresh.previous = controls.IsPreviousEnabled();
                        fresh.next = controls.IsNextEnabled();
                        fresh.toggle =
                            controls.IsPlayPauseToggleEnabled() ||
                            (fresh.playing ? controls.IsPauseEnabled()
                                           : controls.IsPlayEnabled());
                        const auto props = session.TryGetMediaPropertiesAsync();
                        if (MediaReady(props)) {
                            const auto media = props.GetResults();
                            fresh.title = media.Title().c_str();
                            const std::wstring artist = media.Artist().c_str();
                            if (!artist.empty())
                                fresh.title += fresh.title.empty()
                                                   ? artist
                                                   : L" · " + artist;
                        }
                        if (fresh.title.empty())
                            fresh.title = UiText(L"Sesión multimedia activa",
                                                 L"Active media session");
                    }
                } catch (const winrt::hresult_error&) {
                    manager = nullptr;
                    fresh = {};
                    fresh.nativeKeys = true;
                    retryAfter = GetTickCount64() + 10000;
                }
                bool changed = false;
                {
                    std::lock_guard lock(mediaMutex);
                    if (fresh != mediaState) {
                        mediaState = std::move(fresh);
                        changed = true;
                    }
                }
                if (changed)
                    PostThreadMessageW(threadId, mediaUpdated, 0, 0);
            }
            if (WaitForMultipleObjects(ARRAYSIZE(events), events, FALSE,
                                       mediaVisible.load() ? 850 : INFINITE) ==
                WAIT_OBJECT_0)
                break;
        }
    }
    winrt::uninit_apartment();
    return 0;
}

void UpdateMediaControls() {
    const auto window = cards[1].window;
    if (!window)
        return;
    MediaState current;
    {
        std::lock_guard lock(mediaMutex);
        current = mediaState;
    }
    if (!mediaThread)
        current = {};
    const auto title =
        current.available
            ? UiText(L"Reproducción · ", L"Now playing · ") + current.title
            : std::wstring(
                  current.nativeKeys
                      ? UiText(L"Controles multimedia de Windows",
                               L"Windows media controls")
                      : UiText(L"Sin reproducción activa", L"Nothing playing"));
    UpdateLabel(GetDlgItem(window, mediaTitleId),
        Mode(cards[1]) == Density::micro && current.available ? current.title.c_str() : title.c_str());
    UpdateLabel(GetDlgItem(window, playMediaId),
                current.nativeKeys
                    ? UiText(L"Play / Pausa", L"Play / Pause")
                : current.playing ? UiText(L"Pausar", L"Pause")
                                  : UiText(L"Reproducir", L"Play"));
    EnableWindow(GetDlgItem(window, previousMediaId),
                 current.nativeKeys || (current.available && current.previous));
    EnableWindow(GetDlgItem(window, playMediaId),
                 current.nativeKeys || (current.available && current.toggle));
    EnableWindow(GetDlgItem(window, nextMediaId),
                 current.nativeKeys || (current.available && current.next));
}

void QueueMediaCommand(MediaCommand command) {
    if (!mediaVisible.load() || !mediaThread || !mediaWake)
        return;
    bool useNativeKeys = false;
    {
        std::lock_guard lock(mediaMutex);
        useNativeKeys = mediaState.nativeKeys;
        if (!useNativeKeys) {
            if (mediaCommands.size() >= 8)
                return;
            mediaCommands.push_back(command);
        }
    }
    if (!useNativeKeys) {
        SetEvent(mediaWake);
        return;
    }
    const WORD key = command == MediaCommand::previous ? VK_MEDIA_PREV_TRACK
                     : command == MediaCommand::next   ? VK_MEDIA_NEXT_TRACK
                                                       : VK_MEDIA_PLAY_PAUSE;
    INPUT input[2]{};
    for (auto& action : input) {
        action.type = INPUT_KEYBOARD;
        action.ki.wVk = key;
        action.ki.dwFlags = KEYEVENTF_EXTENDEDKEY;
    }
    input[1].ki.dwFlags |= KEYEVENTF_KEYUP;
    SendInput(ARRAYSIZE(input), input, sizeof(INPUT));
}

void RefreshAudio(Card& card) {
    if (!audio)
        return;
    IMMDeviceCollection* devices{};
    if (FAILED(
            audio->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, &devices)))
        return;
    UINT count{};
    devices->GetCount(&count);
    std::vector<Output> next;
    const auto active = ActiveOutput();
    for (UINT i = 0; i < count; i++) {
        IMMDevice* device{};
        if (FAILED(devices->Item(i, &device)))
            continue;
        IPropertyStore* properties{};
        if (SUCCEEDED(device->OpenPropertyStore(STGM_READ, &properties))) {
            PROPVARIANT value{};
            std::wstring name =
                UiText(L"Dispositivo de audio", L"Audio device");
            if (SUCCEEDED(
                    properties->GetValue(PKEY_Device_FriendlyName, &value)) &&
                value.vt == VT_LPWSTR)
                name = value.pwszVal;
            auto id = EndpointId(device);
            if (!id.empty() && !IsDisplayAudio(properties, name)) {
                while (!name.empty() && std::iswspace(name.back()))
                    name.pop_back();
                auto duplicate = std::find_if(
                    next.begin(), next.end(), [&](const Output& output) {
                        return CompareStringOrdinal(output.name.c_str(), -1,
                                                    name.c_str(), -1,
                                                    TRUE) == CSTR_EQUAL;
                    });
                if (duplicate == next.end())
                    next.push_back({id, name});
                else if (id == active)
                    duplicate->id = id;
            }
            PropVariantClear(&value);
            properties->Release();
        }
        device->Release();
    }
    devices->Release();
    if (next != outputs && !SendMessageW(card.list, CB_GETDROPPEDSTATE, 0, 0)) {
        SendMessageW(card.list, CB_RESETCONTENT, 0, 0);
        for (const auto& output : next)
            SendMessageW(card.list, CB_ADDSTRING, 0,
                         reinterpret_cast<LPARAM>(output.name.c_str()));
        outputs = std::move(next);
    }
    int index = -1;
    for (size_t i = 0; i < outputs.size(); i++)
        if (outputs[i].id == active)
            index = static_cast<int>(i);
    if (!SendMessageW(card.list, CB_GETDROPPEDSTATE, 0, 0))
        SendMessageW(card.list, CB_SETCURSEL, index, 0);
    EnableWindow(card.slider, index >= 0);
    EnableWindow(card.mute, index >= 0);
    auto volume =
        index >= 0 ? AudioInterface<IAudioEndpointVolume>(active) : nullptr;
    if (volume) {
        float level{};
        BOOL mute{};
        volume->GetMasterVolumeLevelScalar(&level);
        volume->GetMute(&mute);
        SetWaveEndpoint(active, mute);
        auto percent = static_cast<int>(level * 100 + 0.5f);
        UpdateSlider(card.slider, percent);
        UpdateLabel(card.label,
                    (UiText(L"Volumen de salida  ·  ", L"Output volume  ·  ") +
                     std::to_wstring(percent) + L" %")
                        .c_str());
        UpdateLabel(card.mute, mute ? (Mode(card) == Density::micro ? UiText(L"Activar", L"Unmute") : UiText(L"Activar sonido", L"Unmute"))
                                    : UiText(L"Silenciar", L"Mute"));
        volume->Release();
    } else {
        SetWaveEndpoint(L"", true);
        UpdateLabel(card.label,
                    active.empty()
                        ? UiText(L"No hay salida activa", L"No active output")
                        : UiText(L"La salida activa está filtrada",
                                 L"The active output is hidden by the filter"));
    }
    RefreshMixer(card, index >= 0 ? active : L"");
    RefreshStereoMix(card);
}
void SwitchOutput(Card& card) {
    auto id = SelectedOutput(card);
    if (id.empty() || id == ActiveOutput())
        return;
    AudioPolicy* policy{};
    GUID cls = policyClass;
    HRESULT result = CoCreateInstance(cls, nullptr, CLSCTX_ALL, policyInterface,
                                      reinterpret_cast<void**>(&policy));
    if (SUCCEEDED(result)) {
        result = policy->SetDefaultEndpoint(id.c_str(), eMultimedia);
        if (SUCCEEDED(result))
            policy->SetDefaultEndpoint(id.c_str(), eConsole);
        policy->Release();
    }
    if (FAILED(result))
        MessageBoxW(card.window,
                    UiText(L"No se pudo cambiar la salida predeterminada.",
                           L"Could not change the default output."),
                    L"Audio", MB_OK | MB_ICONWARNING);
    RefreshAudio(card);
}
void ChangeVolume(Card& card, bool mute) {
    const auto id = SelectedOutput(card);
    if (id != ActiveOutput())
        return;
    auto volume = AudioInterface<IAudioEndpointVolume>(id);
    if (!volume)
        return;
    if (mute) {
        BOOL value{};
        if (SUCCEEDED(volume->GetMute(&value)))
            volume->SetMute(!value, nullptr);
    } else
        volume->SetMasterVolumeLevelScalar(
            SendMessageW(card.slider, TBM_GETPOS, 0, 0) / 100.0f, nullptr);
    volume->Release();
}
void ChangeSession(Card& card, bool mute) {
    auto index = SendMessageW(card.sessions, LB_GETCURSEL, 0, 0);
    if (index < 0 || static_cast<size_t>(index) >= sessions.size())
        return;
    const auto sid = sessions[index].id;
    EachSession(SelectedOutput(card), [&](IAudioSessionControl2* info,
                                          const std::wstring& id) {
        if (sid != id)
            return;
        ISimpleAudioVolume* volume{};
        if (FAILED(info->QueryInterface(__uuidof(ISimpleAudioVolume),
                                        reinterpret_cast<void**>(&volume))))
            return;
        if (mute) {
            BOOL value{};
            if (SUCCEEDED(volume->GetMute(&value)))
                volume->SetMute(!value, nullptr);
        } else
            volume->SetMasterVolume(
                SendMessageW(card.sessionSlider, TBM_GETPOS, 0, 0) / 100.0f,
                nullptr);
        volume->Release();
    });
}
void RefreshBin(Card& card) {
    SHQUERYRBINFO info{sizeof(info)};
    if (FAILED(SHQueryRecycleBinW(nullptr, &info))) {
        if (UpdateLabel(card.label, UiText(L"Papelera no disponible",
                                           L"Recycle Bin unavailable")))
            InvalidateCard(card.window, binStatusArea);
        EnableWindow(GetDlgItem(card.window, 32), FALSE);
        return;
    }
    if (UpdateLabel(card.label, (std::to_wstring(info.i64NumItems) +
                                 UiText(L" elementos   ·   ", L" items   ·   ") + Size(info.i64Size))
                                    .c_str()))
        InvalidateCard(card.window, binStatusArea);
    EnableWindow(GetDlgItem(card.window, 32), info.i64NumItems > 0);
}

ULONGLONG Ticks(FILETIME t) {
    return (static_cast<ULONGLONG>(t.dwHighDateTime) << 32) | t.dwLowDateTime;
}
bool RefreshProcesses(ULONGLONG interval, const std::map<DWORD, double>& gpu) {
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE)
        return false;
    std::vector<ProcessSample> samples;
    std::map<DWORD, std::pair<ULONGLONG, ULONGLONG>> current;
    PROCESSENTRY32W entry{sizeof(entry)};
    for (BOOL ok = Process32FirstW(snapshot, &entry); ok;
         ok = Process32NextW(snapshot, &entry)) {
        const DWORD pid = entry.th32ProcessID;
        if (!pid)
            continue;
        ProcessSample row{entry.szExeFile};
        HANDLE process =
            OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
        if (process) {
            FILETIME creation{}, exit{}, kernel{}, user{};
            if (GetProcessTimes(process, &creation, &exit, &kernel, &user)) {
                const auto started = Ticks(creation);
                const auto ticks = Ticks(kernel) + Ticks(user);
                auto old = previousProcesses.find(pid);
                if (interval && old != previousProcesses.end() &&
                    old->second.first == started && ticks >= old->second.second)
                    row.cpu = 100.0 * (ticks - old->second.second) / interval;
                current[pid] = {started, ticks};
            }
            PROCESS_MEMORY_COUNTERS memory{sizeof(memory)};
            if (GetProcessMemoryInfo(process, &memory, sizeof(memory)))
                row.ram = memory.WorkingSetSize;
            CloseHandle(process);
        }
        auto activity = gpu.find(pid);
        if (activity != gpu.end())
            row.gpu = activity->second;
        samples.push_back(std::move(row));
    }
    CloseHandle(snapshot);
    previousProcesses = std::move(current);
    bool changed = false;
    for (int metric = 0; metric < 3; metric++) {
        auto value = [metric](const ProcessSample& row) {
            if (metric == 0)
                return row.cpu;
            if (metric == 1)
                return static_cast<double>(row.ram);
            return row.gpu;
        };
        std::sort(samples.begin(), samples.end(),
                  [&](const ProcessSample& a, const ProcessSample& b) {
                      if (value(a) != value(b))
                          return value(a) > value(b);
                      return a.name < b.name;
                  });
        std::vector<std::pair<std::wstring, std::wstring>> rows;
        for (const auto& row : samples) {
            if (rows.size() == 4 || value(row) <= 0)
                break;
            wchar_t percent[24]{};
            swprintf_s(percent, L"%.1f %%", value(row));
            rows.emplace_back(
                row.name, metric == 1 ? Size(row.ram) : std::wstring(percent));
        }
        if (rows != processRows[metric]) {
            processRows[metric] = std::move(rows);
            changed = true;
        }
    }
    return changed;
}

void DrawProcesses(HDC dc) {
    const auto accent = sectionColors[3];
    if (!textOnly && skin != Skin::terminal && skin != Skin::neon)
        FillRounded(dc, {14, 198, performanceWidth - 14, 333}, 22,
                    Tint(background, accent, 10));
    auto oldFont = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    const wchar_t* labels[]{L"CPU", UiText(L"Memoria", L"Memory"), L"GPU"};
    for (int col = 0; col < 3; col++) {
        const int left = 20 + col * 165;
        if (!textOnly && skin == Skin::neon)
            FillRounded(dc, {left - 5, 199, left + 152, 332}, 12,
                        Tint(background, accent, 12));
        if (skin == Skin::terminal)
            FillRounded(dc, {left, 227, left + 150, 228}, 1,
                        Tint(background, accent, 32));
        RECT title{left, 207, left + 152, 228};
        SetTextColor(dc, accent);
        PaintText(dc, labels[col], -1, &title, DT_SINGLELINE);
        const auto& rows = processRows[col];
        if (rows.empty()) {
            RECT area{left, 235, left + 152, 256};
            SetTextColor(dc, secondary);
            PaintText(dc, UiText(L"Sin muestras", L"No samples"), -1, &area,
                      DT_SINGLELINE);
        }
        for (size_t line = 0; line < rows.size(); line++) {
            const int top = 232 + 22 * static_cast<int>(line);
            RECT name{left, top, left + 92, top + 21};
            RECT amount{left + 95, top, left + 151, top + 21};
            SetTextColor(dc, textColor);
            PaintText(dc, rows[line].first.c_str(), -1, &name,
                      DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
            SetTextColor(dc, secondary);
            PaintText(dc, rows[line].second.c_str(), -1, &amount,
                      DT_SINGLELINE | DT_RIGHT);
        }
    }
    SelectObject(dc, oldFont);
}
void DrawDataLine(HDC dc,
                  int x,
                  int y,
                  int width,
                  const wchar_t* name,
                  const std::wstring& value,
                  double fraction,
                  COLORREF color,
                  bool bars) {
    const int valueWidth = std::min(106, width / 2);
    RECT label{x, y, x + width - valueWidth - 3, y + 21};
    RECT number{x + width - valueWidth, y, x + width, y + 21};
    SetTextColor(dc, secondary);
    PaintText(dc, name, -1, &label,
              DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    SetTextColor(dc, textColor);
    PaintText(dc, value.c_str(), -1, &number, DT_SINGLELINE | DT_RIGHT);
    if (!bars || fraction < 0)
        return;
    const int length = static_cast<int>(std::clamp(fraction, 0.0, 1.0) * width);
    FillRounded(dc, {x, y + 21, x + width, y + 23}, 1,
                Tint(background, color, 25));
    if (length <= 0)
        return;
    if (skin == Skin::neon) {
        for (int p = 0; p < length; p++) {
            const int mix = p * 100 / std::max(length, 1);
            SetPixelV(dc, x + p, y + 21, Tint(RGB(103, 91, 255), color, mix));
            SetPixelV(dc, x + p, y + 22, Tint(RGB(103, 91, 255), color, mix));
        }
    } else if (skin == Skin::reactor) {
        for (int p = 0; p < length; p += 7)
            FillRounded(dc,
                        {x + p, y + 20, x + std::min(length, p + 5), y + 23}, 1,
                        color);
    } else
        FillRounded(dc, {x, y + 21, x + length, y + 23}, 1, color);
}

std::wstring SensorNumber(double value, const wchar_t* unit, int decimals) {
    wchar_t result[44]{};
    swprintf_s(result, L"%.*f %s", decimals, value, unit);
    return result;
}

bool ReadNetworkInterface(MIB_IF_ROW2& row, NetworkStatus state) {
    sockaddr_in v4{};
    v4.sin_family = AF_INET;
    v4.sin_addr.S_un.S_un_b = {1, 1, 1, 1};
    sockaddr_in6 v6{};
    v6.sin6_family = AF_INET6;
    const unsigned char destination[]{
        0x26, 0x06, 0x47, 0x00, 0x47, 0x00, 0, 0, 0, 0, 0, 0, 0, 0, 0x11, 0x11};
    std::memcpy(&v6.sin6_addr, destination, sizeof(destination));
    auto route = [&](sockaddr* address) {
        NET_IFINDEX index{};
        if (GetBestInterfaceEx(address, &index) != NO_ERROR)
            return false;
        row = {};
        row.InterfaceIndex = index;
        return GetIfEntry2(&row) == NO_ERROR &&
               row.OperStatus == IfOperStatusUp &&
               row.Type != IF_TYPE_SOFTWARE_LOOPBACK;
    };
    if (route(reinterpret_cast<sockaddr*>(&v4)) ||
        route(reinterpret_cast<sockaddr*>(&v6)))
        return true;
    if (state != NetworkStatus::local)
        return false;
    MIB_IF_TABLE2* table{};
    if (GetIfTable2(&table) != NO_ERROR)
        return false;
    bool found = false;
    for (ULONG i = 0; i < table->NumEntries; i++) {
        const auto& candidate = table->Table[i];
        if (candidate.OperStatus != IfOperStatusUp ||
            (candidate.Type != IF_TYPE_ETHERNET_CSMACD &&
             candidate.Type != IF_TYPE_IEEE80211))
            continue;
        if (!found || candidate.ReceiveLinkSpeed > row.ReceiveLinkSpeed) {
            row = candidate;
            found = true;
        }
    }
    FreeMibTable(table);
    return found;
}

void RefreshNetwork(Card& card) {
    static NET_IFINDEX lastAdapter{};
    NetworkReading next;
    NLM_CONNECTIVITY flags{};
    if (networkManager && SUCCEEDED(networkManager->GetConnectivity(&flags))) {
        if (flags &
            (NLM_CONNECTIVITY_IPV4_INTERNET | NLM_CONNECTIVITY_IPV6_INTERNET))
            next.state = NetworkStatus::internet;
        else
            next.state = flags ? NetworkStatus::local : NetworkStatus::offline;
    }
    MIB_IF_ROW2 row{};
    if (ReadNetworkInterface(row, next.state)) {
        const auto now = GetTickCount64();
        next.adapter = row.Alias[0] ? row.Alias : row.Description;
        if (sampledAdapter == row.InterfaceIndex && now > networkTick &&
            now - networkTick <= 6000 && row.InOctets >= sampledIn &&
            row.OutOctets >= sampledOut) {
            const auto time = static_cast<double>(now - networkTick) / 1000.0;
            next.rx =
                static_cast<ULONGLONG>((row.InOctets - sampledIn) * 8.0 / time);
            next.tx = static_cast<ULONGLONG>((row.OutOctets - sampledOut) *
                                             8.0 / time);
        }
        sampledAdapter = row.InterfaceIndex;
        sampledIn = row.InOctets;
        sampledOut = row.OutOctets;
        networkTick = now;
    } else {
        sampledAdapter = 0;
        networkTick = 0;
    }
    if (sampledAdapter != lastAdapter) {
        lastAdapter = sampledAdapter;
        networkHistoryCount = 0;
    }
    if (next.rx && next.tx) {
        std::move(networkHistory.begin() + 1, networkHistory.end(),
                  networkHistory.begin());
        networkHistory.back() = {*next.rx, *next.tx};
        networkHistoryCount =
            std::min(networkHistorySize, networkHistoryCount + 1);
    }
    if (networkDetails && IsWindowVisible(networkDetails))
        InvalidateRect(networkDetails, nullptr, FALSE);
    if (next != networkReading) {
        networkReading = std::move(next);
        if (NetworkAsCard() && card.window)
            InvalidateRect(card.window, nullptr, FALSE);
        if (networkView == NetworkView::integrated)
            UpdateNetworkIndicator();
    }
}

std::wstring NetworkRate(const std::optional<ULONGLONG>& speed) {
    if (!speed)
        return L"—";
    if (*speed < 1000)
        return SensorNumber(static_cast<double>(*speed), L"bit/s", 0);
    if (*speed < 1000000)
        return SensorNumber(*speed / 1000.0, L"kbit/s", 1);
    if (*speed < 1000000000)
        return SensorNumber(*speed / 1000000.0, L"Mbit/s", 1);
    return SensorNumber(*speed / 1000000000.0, L"Gbit/s", 2);
}

const wchar_t* NetworkStateLabel() {
    switch (networkReading.state) {
        case NetworkStatus::internet:
            return UiText(L"Internet conectado", L"Internet connected");
        case NetworkStatus::local:
            return UiText(L"Red local sin Internet", L"Local network only");
        case NetworkStatus::offline:
            return UiText(L"Sin conexión", L"Offline");
        default:
            return UiText(L"Estado no disponible", L"Status unavailable");
    }
}

std::wstring ShortNetworkRate(const std::optional<ULONGLONG>& speed) {
    if (!speed)
        return L"—";
    if (*speed < 1000)
        return SensorNumber(static_cast<double>(*speed), L"b/s", 0);
    if (*speed < 1000000)
        return SensorNumber(*speed / 1000.0, L"k", 0);
    if (*speed < 1000000000)
        return SensorNumber(*speed / 1000000.0, L"M", 1);
    return SensorNumber(*speed / 1000000000.0, L"G", 1);
}

void UpdateNetworkIndicator() {
    if (!cards[3].window)
        return;
    if (auto indicator = GetDlgItem(cards[3].window, 60)) {
        const auto label = std::wstring(NetworkStateLabel()) + L" · ↓ " +
                           NetworkRate(networkReading.rx) + L" · ↑ " +
                           NetworkRate(networkReading.tx);
        if (!UpdateLabel(indicator, label.c_str()))
            InvalidateRect(indicator, nullptr, FALSE);
    }
}

void DrawNetworkIndicator(const DRAWITEMSTRUCT& item) {
    const auto area = item.rcItem;
    const auto dc = item.hDC;
    FillRect(dc, &area, brush);
    const auto accent = sectionColors[4];
    const COLORREF state =
        networkReading.state == NetworkStatus::internet  ? RGB(139, 233, 163)
        : networkReading.state == NetworkStatus::local   ? RGB(255, 195, 108)
        : networkReading.state == NetworkStatus::offline ? RGB(255, 141, 151)
                                                         : secondary;
    if (!textOnly && skin != Skin::terminal && skin != Skin::mesh)
        FillRounded(
            dc, {area.left + 1, area.top + 1, area.right - 1, area.bottom - 1},
            14, Tint(background, accent, 16));
    else if (!textOnly || transparentOutline)
        FillRounded(
            dc,
            {area.left + 1, area.bottom - 2, area.right - 1, area.bottom - 1},
            1, Tint(background, accent, 56));
    const int center = (area.top + area.bottom) / 2;
    FillRounded(dc, {area.left + 8, center - 4, area.left + 16, center + 4}, 8,
                state);
    const int width = area.right - area.left;
    const auto rates = L"↓ " + ShortNetworkRate(networkReading.rx) + L"   ↑ " +
                       ShortNetworkRate(networkReading.tx);
    const auto label = width >= 305
                           ? std::wstring(NetworkStateLabel()) + L"    " + rates
                           : rates;
    RECT text{area.left + 23, area.top, area.right - 5, area.bottom};
    DrawOverlayCaption(dc, label.c_str(), text,
                       DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS, accent);
}
void DrawNetwork(HDC dc, const RECT& bounds) {
    const COLORREF color = sectionColors[4];
    const COLORREF statusColor =
        networkReading.state == NetworkStatus::internet  ? RGB(139, 233, 163)
        : networkReading.state == NetworkStatus::local   ? RGB(255, 195, 108)
        : networkReading.state == NetworkStatus::offline ? RGB(255, 141, 151)
                                                         : secondary;
    const wchar_t* status =
        networkReading.state == NetworkStatus::internet
            ? UiText(L"Internet conectado", L"Internet connected")
        : networkReading.state == NetworkStatus::local
            ? UiText(L"Red local · sin Internet",
                     L"Local network · no Internet")
        : networkReading.state == NetworkStatus::offline
            ? UiText(L"Sin conexión", L"Offline")
            : UiText(L"Estado no disponible", L"Status unavailable");
    const std::wstring adapter =
        networkReading.adapter.empty()
            ? UiText(L"Sin adaptador activo", L"No active adapter")
            : networkReading.adapter;
    const int right = bounds.right - 14, width = right - 14;
    if (!textOnly && skin != Skin::terminal)
        FillRounded(dc, {12, 43, right, 139}, 18, Tint(background, color, 10));
    auto previous = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    RECT indicator{25, 49, right - 13, 70};
    DrawOverlayCaption(dc, status, indicator, DT_SINGLELINE | DT_END_ELLIPSIS,
                       statusColor);
    RECT device{25, 73, right - 13, 94};
    DrawOverlayCaption(dc, adapter.c_str(), device,
                       DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX,
                       secondary);
    const int half = width / 2;
    const int first = 24, second = first + half;
    if (skin == Skin::terminal || skin == Skin::mesh) {
        SetTextColor(dc, secondary);
        RECT horizontal{first, 107, right - 7, 134};
        const auto combined = L"↓ " + NetworkRate(networkReading.rx) +
                              L"     ↑ " + NetworkRate(networkReading.tx);
        DrawOverlayCaption(dc, combined.c_str(), horizontal,
                           DT_SINGLELINE | DT_END_ELLIPSIS, color);
    } else {
        const int rightLimit = std::min(second - 4, right);
        RECT down{first, 107, rightLimit, 133}, up{second, 107, right - 8, 133};
        const auto download = L"↓ " + NetworkRate(networkReading.rx);
        const auto upload = L"↑ " + NetworkRate(networkReading.tx);
        DrawOverlayCaption(dc, download.c_str(), down,
                           DT_SINGLELINE | DT_END_ELLIPSIS, color);
        DrawOverlayCaption(dc, upload.c_str(), up,
                           DT_SINGLELINE | DT_END_ELLIPSIS,
                           skin == Skin::custom ? secondary : ramAccent);
        if (skin == Skin::patrol || skin == Skin::reactor ||
            skin == Skin::pulse)
            FillRounded(dc, {second - 9, 105, second - 8, 131}, 1,
                        Tint(background, color, 47));
    }
    SelectObject(dc, previous);
}
void DrawNetworkHistory(HDC dc, const RECT& bounds) {
    const auto color = sectionColors[4];
    const auto secondaryGraph = ramAccent;
    const RECT graph{21, 184, bounds.right - 22, bounds.bottom - 31};
    if (graph.right <= graph.left || graph.bottom <= graph.top)
        return;
    FillRounded(
        dc, {graph.left - 5, graph.top - 7, graph.right + 6, graph.bottom + 7},
        14, Tint(background, color, 12));
    auto previous = SelectObject(dc, font);
    RECT title{22, 150, bounds.right - 20, 174};
    DrawOverlayCaption(dc,
                       UiText(L"Historial reciente · ↓ bajada  ↑ subida",
                              L"Recent history · ↓ download  ↑ upload"),
                       title, DT_SINGLELINE | DT_VCENTER, secondary);
    if (networkHistoryCount < 2) {
        RECT empty = graph;
        DrawOverlayCaption(
            dc, UiText(L"Esperando muestras…", L"Waiting for samples…"), empty,
            DT_CENTER | DT_SINGLELINE | DT_VCENTER, secondary);
        SelectObject(dc, previous);
        return;
    }
    ULONGLONG peak = 1;
    const size_t first = networkHistorySize - networkHistoryCount;
    for (size_t i = first; i < networkHistorySize; i++) {
        const auto [rx, tx] = networkHistory[i];
        peak = std::max({peak, rx, tx});
    }
    for (int series = 0; series < 2; series++) {
        auto pen = CreatePen(PS_SOLID, 2, series == 0 ? color : secondaryGraph);
        auto old = SelectObject(dc, pen);
        for (size_t i = first; i < networkHistorySize; i++) {
            const auto& sample = networkHistory[i];
            const auto rate = series == 0 ? sample.first : sample.second;
            const int x =
                graph.left + static_cast<int>((graph.right - graph.left) * i /
                                              (networkHistorySize - 1));
            const int y = graph.bottom -
                          static_cast<int>((graph.bottom - graph.top) *
                                           (static_cast<double>(rate) / peak));
            if (i == first)
                MoveToEx(dc, x, y, nullptr);
            else
                LineTo(dc, x, y);
        }
        SelectObject(dc, old);
        DeleteObject(pen);
    }
    SelectObject(dc, previous);
}

LRESULT CALLBACK NetworkDetailsProc(HWND hwnd,
                                    UINT message,
                                    WPARAM wp,
                                    LPARAM lp) {
    if (message == WM_ERASEBKGND)
        return 1;
    if (message == WM_ACTIVATE && LOWORD(wp) == WA_INACTIVE) {
        ShowWindow(hwnd, SW_HIDE);
        return 0;
    }
    if (message == WM_CLOSE || (message == WM_KEYDOWN && wp == VK_ESCAPE)) {
        ShowWindow(hwnd, SW_HIDE);
        return 0;
    }
    if (message == WM_LBUTTONUP) {
        ShowWindow(hwnd, SW_HIDE);
        return 0;
    }
    if (message == WM_PAINT) {
        PAINTSTRUCT paint{};
        const auto target = BeginPaint(hwnd, &paint);
        RECT physical{};
        GetClientRect(hwnd, &physical);
        const RECT bounds{0, 0, 400, 300};
        auto buffer = CreateCompatibleDC(target);
        auto bitmap =
            buffer ? CreateCompatibleBitmap(target, physical.right, physical.bottom)
                   : nullptr;
        auto oldBitmap = bitmap ? SelectObject(buffer, bitmap) : nullptr;
        auto dc = bitmap ? buffer : target;
        const int saved = SaveDC(dc);
        if (saved)
            MapPanelDrawing(dc, physical, bounds.right, bounds.bottom);
        FillRect(dc, &bounds, solidBrush);
        auto oldFont = SelectObject(dc, gaugeFont ? gaugeFont : font);
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, textColor);
        RECT heading{22, 9, bounds.right - 24, 39};
        PaintText(dc, UiText(L"Red", L"Network"), -1, &heading,
                  DT_SINGLELINE | DT_VCENTER);
        SelectObject(dc, oldFont);
        DrawNetwork(dc, bounds);
        DrawNetworkHistory(dc, bounds);
        if (saved)
            RestoreDC(dc, saved);
        if (bitmap) {
            BitBlt(target, 0, 0, physical.right, physical.bottom, buffer, 0, 0,
                   SRCCOPY);
            SelectObject(buffer, oldBitmap);
            DeleteObject(bitmap);
        }
        if (buffer)
            DeleteDC(buffer);
        EndPaint(hwnd, &paint);
        return 0;
    }
    return DefWindowProcW(hwnd, message, wp, lp);
}

void ToggleNetworkDetails(HWND source) {
    if (!networkDetailsRegistered || !source)
        return;
    if (networkDetails && IsWindowVisible(networkDetails)) {
        ShowWindow(networkDetails, SW_HIDE);
        return;
    }
    RECT button{};
    if (!GetWindowRect(source, &button))
        return;
    MONITORINFO info{sizeof(info)};
    if (!GetMonitorInfoW(MonitorFromWindow(source, MONITOR_DEFAULTTONEAREST),
                         &info))
        return;
    const auto work = info.rcWork;
    const int width = std::min(MulDiv(400, panelDpi, 96), static_cast<int>(work.right - work.left));
    const int height = std::min(MulDiv(300, panelDpi, 96), static_cast<int>(work.bottom - work.top));
    const int x =
        std::clamp(static_cast<int>(button.left), static_cast<int>(work.left),
                   static_cast<int>(work.right) - width);
    int y = static_cast<int>(button.bottom) + 6;
    if (y + height > work.bottom)
        y = static_cast<int>(button.top) - height - 6;
    y = std::clamp(y, static_cast<int>(work.top),
                   static_cast<int>(work.bottom) - height);
    if (!networkDetails) {
        auto module = reinterpret_cast<HINSTANCE>(
            GetWindowLongPtrW(panelHost, GWLP_HINSTANCE));
        networkDetails = CreateWindowExW(
            WS_EX_TOOLWINDOW, networkDetailsClass,
            UiText(L"Detalle de red", L"Network details"), WS_POPUP, x, y,
            width, height, panelHost, nullptr, module, nullptr);
    }
    if (!networkDetails)
        return;
    auto region = SkinRegion({0, 0, width + 1, height + 1}, 24);
    if (region && !SetWindowRgn(networkDetails, region, TRUE))
        DeleteObject(region);
    SetWindowPos(networkDetails, HWND_TOP, x, y, width, height, SWP_SHOWWINDOW);
    SetForegroundWindow(networkDetails);
    InvalidateRect(networkDetails, nullptr, FALSE);
}
void DrawSensorGroup(HDC dc, const RECT& bounds, int group) {
    const wchar_t* names[]{
        UiText(L"Frecuencia", L"Frequency"),
        UiText(L"Temperatura", L"Temperature"), UiText(L"Uso", L"Usage"),
        UiText(L"Ventilación", L"Fans"), UiText(L"Voltaje", L"Voltage")};
    const auto color = sectionColors[3];
    const int pad = skin == Skin::orbital ? 12 : 8;
    const bool bars = skin != Skin::terminal && (group < 3);
    if (!textOnly &&
        (skin == Skin::orbital || skin == Skin::glass || skin == Skin::pulse))
        FillRounded(dc, bounds, skin == Skin::glass ? 30 : 21,
                    Tint(background, color, 10));
    if (!textOnly &&
        (skin == Skin::reactor || skin == Skin::patrol || skin == Skin::mesh))
        FillRounded(dc, bounds, 13, Tint(background, color, 8));
    auto previous = SelectObject(dc, gaugeFont ? gaugeFont : font);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, skin == Skin::reactor ? color : textColor);
    RECT title{bounds.left + pad, bounds.top + 4, bounds.right - pad,
               bounds.top + 32};
    PaintText(dc, names[group], -1, &title, DT_SINGLELINE | DT_END_ELLIPSIS);
    SelectObject(dc, font);
    int line = 0;
    const int width = bounds.right - bounds.left - 2 * pad;
    auto row = [&](const wchar_t* label, const std::wstring& value,
                   double fraction = -1.0) {
        const int y = bounds.top + 39 + line * (group == 1 ? 23 : 25);
        if (y + 24 > bounds.bottom)
            return;
        const int rowWidth =
            group == 3 && line < static_cast<int>(temperatures.fans.size())
                ? std::min(width, 170)
                : width;
        DrawDataLine(dc, bounds.left + pad, y, rowWidth, label, value, fraction,
                     color, bars);
        line++;
    };
    if (group == 1) {
        const int disabled =
            temperatureProvider.load() == TemperatureProvider::off;
        if (!disabled) {
            row(L"CPU", TemperatureText(temperatures.cpu),
                temperatures.cpu ? *temperatures.cpu / 100.0 : -1);
            row(UiText(L"Placa", L"Motherboard"),
                TemperatureText(temperatures.motherboard),
                temperatures.motherboard ? *temperatures.motherboard / 100.0
                                         : -1);
            row(L"GPU", TemperatureText(temperatures.gpu),
                temperatures.gpu ? *temperatures.gpu / 100.0 : -1);
            row(L"RAM", TemperatureText(temperatures.ram),
                temperatures.ram ? *temperatures.ram / 100.0 : -1);
            for (const auto& disk : temperatures.disks) {
                const std::wstring label =
                    std::wstring(UiText(L"Disco ", L"Drive ")) + disk.first +
                    L":";
                row(label.c_str(), TemperatureText(disk.second),
                    disk.second / 100.0);
            }
        }
    } else if (group == 2) {
        const wchar_t* resources[]{L"CPU", L"GPU", L"RAM"};
        const int indices[]{0, 2, 1};
        for (int i = 0; i < 3; i++) {
            const int percent = gaugeValues[indices[i]];
            row(resources[i],
                percent < 0 ? L"—" : std::to_wstring(percent) + L" %",
                percent < 0 ? -1 : percent / 100.0);
        }
        for (const auto& disk : drives) {
            if (disk.fraction < 0)
                continue;
            const auto label =
                UiText(L"Disco ", L"Drive ") + disk.path.substr(0, 2);
            row(label.c_str(),
                std::to_wstring(
                    static_cast<int>(std::lround(disk.fraction * 100))) +
                    L" %",
                disk.fraction);
        }
    } else {
        const auto& values = group == 0   ? temperatures.frequency
                             : group == 3 ? temperatures.fans
                                          : temperatures.voltage;
        const wchar_t* unit = group == 0 ? L"MHz" : group == 3 ? L"RPM" : L"V";
        for (const auto& entry : values)
            row(entry.name.c_str(),
                SensorNumber(entry.value, unit, group == 4 ? 3 : 0),
                group == 0 ? entry.value / 6000.0 : -1);
    }
    if (line == 0)
        row(UiText(L"Sin lectura disponible", L"No reading available"), L"—");
    SelectObject(dc, previous);
}

void DrawRingCore(HDC dc, const RECT& bounds) {
    SetBkMode(dc, TRANSPARENT);
    const int centerX = (bounds.left + bounds.right) / 2;
    const int centerY = bounds.top + 123;
    const COLORREF colors[]{sectionColors[3], ramAccent, gpuAccent};
    constexpr wchar_t names[][4]{L"CPU", L"RAM", L"GPU"};
    constexpr double pi = 3.14159265358979323846;
    for (int metric = 0; metric < 3; metric++) {
        const int radius = 92 - 18 * metric;
        auto pen = CreatePen(PS_SOLID, 6, Tint(background, colors[metric], 27));
        auto active = CreatePen(PS_SOLID, 7, colors[metric]);
        auto previous = SelectObject(dc, pen);
        const int value = gaugeValues[metric];
        for (int tick = 0; tick < 36; tick++) {
            POINT points[3]{};
            for (int i = 0; i < 3; i++) {
                const auto angle =
                    (135.0 + 270.0 * (tick + 0.12 + 0.38 * i) / 36) * pi /
                    180.0;
                points[i] = {centerX + static_cast<long>(std::lround(
                                           radius * std::cos(angle))),
                             centerY + static_cast<long>(std::lround(
                                           radius * std::sin(angle)))};
            }
            SelectObject(dc, tick * 100 < value * 36 ? active : pen);
            Polyline(dc, points, 3);
        }
        SelectObject(dc, previous);
        DeleteObject(active);
        DeleteObject(pen);
        RECT legend{bounds.left + 10, centerY + 104 + 23 * metric,
                    bounds.right - 10, centerY + 126 + 23 * metric};
        const auto text = std::wstring(names[metric]) + L"  " +
                          (value < 0 ? L"—" : std::to_wstring(value) + L" %");
        SetTextColor(dc, colors[metric]);
        PaintText(dc, text.c_str(), -1, &legend, DT_SINGLELINE | DT_CENTER);
    }
}

void DrawScanLoad(HDC dc, const RECT& bounds) {
    SetBkMode(dc, TRANSPARENT);
    const auto width = bounds.right - bounds.left;
    if (!textOnly)
        FillRounded(dc, bounds, 20, Tint(background, sectionColors[3], 12));
    auto previous = SelectObject(dc, font);
    const wchar_t* labels[]{L"CPU", L"RAM", L"GPU"};
    const COLORREF colors[]{sectionColors[3], ramAccent, gpuAccent};
    for (int i = 0; i < 3; i++) {
        const int left = bounds.left + 10 + static_cast<int>(width * i / 3);
        RECT title{left, bounds.top + 6, left + 90, bounds.top + 27};
        SetTextColor(dc, textColor);
        PaintText(dc, labels[i], -1, &title, DT_SINGLELINE);
        const int value = gaugeValues[i];
        const auto number = value < 0 ? L"—" : std::to_wstring(value) + L" %";
        RECT reading{left, bounds.top + 29, left + 94, bounds.top + 52};
        SetTextColor(dc, colors[i]);
        PaintText(dc, number.c_str(), -1, &reading, DT_SINGLELINE);
        const int available = static_cast<int>(width / 3) - 27;
        for (int x = 0; x < available; x += 7)
            FillRounded(
                dc,
                {left + x, bounds.top + 55, left + x + 4, bounds.bottom - 8}, 2,
                x * 100 < value * available ? colors[i]
                                            : Tint(background, colors[i], 28));
    }
    SelectObject(dc, previous);
}

void DrawLoadHistory(HDC dc, const RECT& bounds) {
    if (!textOnly)
        FillRounded(dc, bounds, 24, Tint(background, sectionColors[3], 10));
    auto previous = SelectObject(dc, font);
    const COLORREF colors[]{sectionColors[3], ramAccent, gpuAccent};
    const wchar_t* labels[]{L"CPU", L"RAM", L"GPU"};
    const int chartLeft = bounds.left + 16, chartRight = bounds.right - 18,
              chartTop = bounds.top + 37, chartBottom = bounds.bottom - 14;
    if (chartRight <= chartLeft || chartBottom <= chartTop) {
        SelectObject(dc, previous);
        return;
    }
    SetBkMode(dc, TRANSPARENT);
    for (int metric = 0; metric < 3; metric++) {
        RECT legend{chartLeft + metric * 98, bounds.top + 8,
                    chartLeft + 96 + metric * 98, bounds.top + 30};
        const auto label = std::wstring(labels[metric]) + L" " +
                           (gaugeValues[metric] < 0
                                ? L"—"
                                : std::to_wstring(gaugeValues[metric]) + L" %");
        SetTextColor(dc, colors[metric]);
        PaintText(dc, label.c_str(), -1, &legend, DT_SINGLELINE);
        auto pen = CreatePen(PS_SOLID, metric == 0 ? 3 : 2, colors[metric]);
        auto oldPen = SelectObject(dc, pen);
        bool hasPrevious = false;
        for (size_t i = historySamples - historyCount; i < historySamples;
             i++) {
            const int sample = loadHistory[metric][i];
            if (sample < 0) {
                hasPrevious = false;
                continue;
            }
            const int x =
                chartLeft + static_cast<int>((chartRight - chartLeft) * i /
                                             (historySamples - 1));
            const int y = chartBottom - (chartBottom - chartTop) * sample / 100;
            if (hasPrevious)
                LineTo(dc, x, y);
            else
                MoveToEx(dc, x, y, nullptr);
            hasPrevious = true;
        }
        SelectObject(dc, oldPen);
        DeleteObject(pen);
    }
    SelectObject(dc, previous);
}

void DrawNewDashboard(HDC dc, const RECT& bounds) {
    const int left = 14, right = bounds.right - 14, top = 48,
              width = right - left, gap = 10;
    auto group = [&](int id, int x, int y, int w, int h) {
        DrawSensorGroup(dc, {x, y, x + w, y + h}, id);
    };
    if (skin == Skin::core) {
        const int sidebar = width * 29 / 100;
        auto old = SelectObject(dc, font);
        DrawRingCore(dc, {left + sidebar, top, right - sidebar, top + 335});
        SelectObject(dc, old);
        group(0, left, top, sidebar - gap, 156);
        group(4, left, top + 170, sidebar - gap, 160);
        group(1, right - sidebar + gap, top, sidebar - gap, 156);
        group(3, right - sidebar + gap, top + 170, sidebar - gap, 160);
    } else if (skin == Skin::patrol) {
        DrawScanLoad(dc, {left, top, right, top + 75});
        const int col = (width - gap) / 2;
        group(1, left, top + 84, col, 140);
        group(3, left + col + gap, top + 84, col, 140);
        group(0, left, top + 231, col, 140);
        group(4, left + col + gap, top + 231, col, 140);
    } else if (skin == Skin::glass) {
        const int col = (width - gap) / 2;
        const int third = (width - 2 * gap) / 3;
        group(2, left, top, col, 151);
        group(1, left + col + gap, top, col, 151);
        group(0, left, top + 162, third, 142);
        group(3, left + third + gap, top + 162, third, 142);
        group(4, left + 2 * (third + gap), top + 162, third, 142);
    } else if (skin == Skin::mesh) {
        const int side = (width - gap) / 2;
        group(0, left, top, side, 133);
        group(1, left + side + gap, top, side, 133);
        DrawScanLoad(dc, {left, top + 141, right, top + 216});
        group(3, left, top + 224, side, 138);
        group(4, left + side + gap, top + 224, side, 138);
    } else {
        const int side = width / 4;
        DrawLoadHistory(dc, {left, top, right - side - gap, top + 155});
        group(1, right - side, top, side, 155);
        const int col = (width - 2 * gap) / 3;
        group(4, left, top + 168, col, 148);
        group(0, left + col + gap, top + 168, col, 148);
        group(3, left + 2 * (col + gap), top + 168, col, 148);
    }
}
void DrawDashboard(HDC dc, const RECT& bounds) {
    if (SideLayout() && !(dashboardProcesses && showProcesses)) {
        const int left = 12, right = bounds.right - 12, gap = 10;
        const int col = (right-left-gap)/2;
        int order[]{2,1,0,3,4};
        if (skin == Skin::neon) { order[0]=0; order[1]=1; order[2]=2; }
        if (skin == Skin::reactor || skin == Skin::mesh) { order[0]=3; order[1]=4; order[2]=2; order[3]=0; order[4]=1; }
        if (skin == Skin::glass || skin == Skin::patrol) { order[0]=1; order[1]=2; }
        for (int i=0;i<5;++i) {
            const int x=left+(i%2)*(col+gap), y=49+(i/2)*216;
            DrawSensorGroup(dc,{x,y,i==4?right:x+col,y+206},order[i]);
        }
        return;
    }
    const int margin = 14, gap = 12, width = bounds.right - 2 * margin;
    if (dashboardProcesses && showProcesses) {
        auto oldFont = SelectObject(dc, gaugeFont ? gaugeFont : font);
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, sectionColors[3]);
        RECT title{24, 55, bounds.right - 24, 85};
        PaintText(dc, UiText(L"Procesos por uso", L"Top processes"), -1, &title,
                  DT_SINGLELINE);
        SelectObject(dc, oldFont);
        POINT previous{};
        OffsetWindowOrgEx(
            dc,
            -std::max(0, static_cast<int>(bounds.right - performanceWidth) / 2),
            SideLayout() ? 93 : 105, &previous);
        DrawProcesses(dc);
        SetWindowOrgEx(dc, previous.x, previous.y, nullptr);
        return;
    }
    if (skin >= Skin::core) {
        DrawNewDashboard(dc, bounds);
        return;
    }
    if (skin == Skin::neon) {
        const int col = (width - gap) / 2;
        DrawSensorGroup(dc, {margin, 50, margin + col, 204}, 0);
        DrawSensorGroup(
            dc, {margin + col + gap, 50, bounds.right - margin, 204}, 1);
        const int shortCol = (width - 2 * gap) / 3;
        for (int i = 0; i < 3; i++) {
            const int x = margin + (shortCol + gap) * i;
            DrawSensorGroup(dc, {x, 204, x + shortCol, 385}, i + 2);
        }
    } else if (skin == Skin::orbital) {
        const int main = width * 33 / 100, side = (width - main - 2 * gap) / 2;
        DrawSensorGroup(dc, {margin, 49, margin + main, 385}, 2);
        for (int i = 0; i < 4; i++) {
            const int x = margin + main + gap + (i % 2) * (side + gap);
            const int y = i < 2 ? 49 : 215;
            constexpr int group[]{1, 0, 3, 4};
            DrawSensorGroup(dc, {x, y, x + side, y + 160}, group[i]);
        }
    } else if (skin == Skin::terminal) {
        const int col = (width - 4 * gap) / 5;
        constexpr int order[]{2, 1, 0, 3, 4};
        for (int i = 0; i < 5; i++) {
            const int x = margin + (col + gap) * i;
            DrawSensorGroup(dc, {x, 53, x + col, 282}, order[i]);
        }
    } else {
        const int col = (width - 2 * gap) / 3;
        constexpr int order[]{3, 4, 1};
        for (int i = 0; i < 3; i++) {
            const int x = margin + (col + gap) * i;
            DrawSensorGroup(dc, {x, 48, x + col, 207}, order[i]);
        }
        DrawSensorGroup(dc, {margin, 218, margin + col + col / 2, 385}, 2);
        DrawSensorGroup(
            dc, {margin + col + col / 2 + gap, 218, bounds.right - margin, 385},
            0);
    }
}
void RefreshPerformance(Card& card) {
    FILETIME idle{}, kernel{}, user{};
    int cpu = -1;
    ULONGLONG interval = 0;
    if (GetSystemTimes(&idle, &kernel, &user)) {
        auto total = Ticks(kernel) + Ticks(user), nowIdle = Ticks(idle);
        if (prevTotal && total > prevTotal) {
            interval = total - prevTotal;
            cpu = std::clamp(
                static_cast<int>(
                    100 * (1.0 - static_cast<double>(nowIdle - prevIdle) /
                                     (total - prevTotal))),
                0, 100);
        }
        prevIdle = nowIdle;
        prevTotal = total;
    }
    MEMORYSTATUSEX mem{sizeof(mem)};
    int ram =
        GlobalMemoryStatusEx(&mem) ? static_cast<int>(mem.dwMemoryLoad) : -1;
    double gpu = -1;
    std::map<DWORD, double> gpuByProcess;
    if (gpuCounter && PdhCollectQueryData(gpuQuery) == ERROR_SUCCESS) {
        DWORD size{}, count{};
        if (PdhGetFormattedCounterArrayW(gpuCounter, PDH_FMT_DOUBLE, &size,
                                         &count, nullptr) == static_cast<PDH_STATUS>(PDH_MORE_DATA) &&
            size) {
            std::vector<BYTE> buffer(size);
            auto items =
                reinterpret_cast<PDH_FMT_COUNTERVALUE_ITEM_W*>(buffer.data());
            if (PdhGetFormattedCounterArrayW(gpuCounter, PDH_FMT_DOUBLE, &size,
                                             &count, items) == ERROR_SUCCESS) {
                std::map<std::wstring, double> engines;
                for (DWORD i = 0; i < count; i++) {
                    if (items[i].FmtValue.CStatus != PDH_CSTATUS_VALID_DATA &&
                        items[i].FmtValue.CStatus != PDH_CSTATUS_NEW_DATA)
                        continue;
                    std::wstring key = items[i].szName;
                    const auto engine = key.find(L"luid_");
                    if (key.starts_with(L"pid_")) {
                        wchar_t* end = nullptr;
                        const auto pid =
                            std::wcstoul(key.c_str() + 4, &end, 10);
                        if (end != key.c_str() + 4 && *end == L'_') {
                            auto& load = gpuByProcess[static_cast<DWORD>(pid)];
                            load =
                                std::max(load, items[i].FmtValue.doubleValue);
                        }
                    }
                    if (engine != key.npos)
                        key.erase(0, engine);
                    const auto suffix = key.find(L'#');
                    if (suffix != key.npos)
                        key.resize(suffix);
                    engines[key] += items[i].FmtValue.doubleValue;
                }
                for (const auto& entry : engines)
                    gpu = std::max(gpu, entry.second);
            }
        }
    }
    const int next[]{
        cpu, ram,
        gpu < 0 ? -1 : static_cast<int>(std::clamp(gpu, 0.0, 100.0) + 0.5)};
    if (skin == Skin::pulse) {
        for (int i = 0; i < 3; i++) {
            auto& series = loadHistory[i];
            std::move(series.begin() + 1, series.end(), series.begin());
            series.back() = next[i];
        }
        historyCount = std::min(historySamples, historyCount + 1);
    }
    static std::array<std::optional<int>, 4> lastTemperatures{};
    static bool lastHwinfo = false;
    const std::array currentTemperatures{temperatures.cpu, temperatures.ram,
                                         temperatures.gpu,
                                         temperatures.motherboard};
    const bool samplesChanged = !std::equal(std::begin(next), std::end(next),
                                            std::begin(gaugeValues)) ||
                                currentTemperatures != lastTemperatures;
    if (samplesChanged) {
        std::copy(std::begin(next), std::end(next), std::begin(gaugeValues));
        lastTemperatures = currentTemperatures;
        InvalidateCard(card.window, gaugeArea);
    }
    if (lastHwinfo != temperatures.hwinfoDetected) {
        lastHwinfo = temperatures.hwinfoDetected;
        const RECT header{234, 4, 419, 35};
        InvalidateCard(card.window, header);
    }
    if (Mode(card) != Density::full) {
        if (samplesChanged) InvalidateRect(card.window, nullptr, FALSE);
        return;
    }
    const bool processesChanged =
        showProcesses && RefreshProcesses(interval, gpuByProcess);
    if (skin == Skin::custom) {
        if (processesChanged) {
            const int offset =
                temperatureProvider.load() == TemperatureProvider::off ? 0 : 22;
            const RECT area{0, 196 + offset, performanceWidth, 345 + offset};
            InvalidateCard(card.window, area);
        }
    } else {
        static Temperatures previous;
        static std::vector<std::pair<std::wstring, double>> previousDriveLoads;
        std::vector<std::pair<std::wstring, double>> driveLoads;
        for (const auto& disk : drives)
            driveLoads.emplace_back(disk.path, disk.fraction);
        const bool sensorsChanged =
            previous.frequency != temperatures.frequency ||
            previous.fans != temperatures.fans ||
            previous.voltage != temperatures.voltage ||
            previous.disks != temperatures.disks ||
            driveLoads != previousDriveLoads;
        previous = temperatures;
        previousDriveLoads = std::move(driveLoads);
        if (dashboardProcesses
                ? !processesChanged
                : !samplesChanged && !sensorsChanged && skin != Skin::pulse)
            return;
        RECT area{};
        GetClientRect(card.window, &area);
        area.top = 39;
        InvalidateCard(card.window, area);
    }
}

struct AudioGeometry {
    int mixerTop{}, mixerHeight{}, appSliderTop{}, titleTop{}, buttonsTop{},
        bottomTop{}, height{};
    bool mixer{}, shortcuts{}, waveform{};
};
AudioGeometry AudioLayout(Density d) {
    AudioGeometry g{};
    const bool full = d == Density::full;
    if (d == Density::micro) {
        g.titleTop = 170;
        g.buttonsTop = 196;
        g.bottomTop = mediaEnabled ? 226 : 170;
        g.waveform = showWave && audioBottom == AudioBottom::waveform;
        g.height = g.bottomTop + (g.waveform ? 38 : 0) + 4;
        return g;
    }
    g.mixer = HasMixer(d);
    g.mixerTop = full ? 267 : 254;
    g.mixerHeight = g.mixer ? MixerRows() * mixerRowHeight + 4 : 0;
    g.appSliderTop = g.mixerTop + g.mixerHeight + 6;
    // Mixer controls stay adjacent to their rows, then the media player.
    g.titleTop = g.mixer ? g.appSliderTop + (full ? 34 : 29) + 6 : 227;
    g.buttonsTop = g.titleTop + 43;
    g.bottomTop = mediaEnabled ? g.buttonsTop + (full ? 30 : 29) + 6 : g.titleTop;
    g.shortcuts = g.mixer && audioBottom == AudioBottom::shortcuts;
    g.waveform = showWave && audioBottom == AudioBottom::waveform;
    // One source of truth for the last visible control and the card bottom.
    const int tail = g.waveform ? (full ? 100 : g.mixer ? 72 : 56)
                  : g.shortcuts ? (full ? 72 : 64) : 0;
    g.height = g.bottomTop + tail + (tail ? 8 : 2);
    return g;
}
int CardHeight(const Card& card) {
    if (card.folded)
        return 39;
    const auto density = Mode(card);
    if (&card == &cards[1]) return AudioLayout(density).height;
    if (density == Density::micro) {
        if (&card == &cards[0]) return 50 + DriveRowHeight() * static_cast<int>(std::clamp<size_t>(drives.size(), 1, 4));
        if (&card == &cards[2]) return 66;
        if (&card == &cards[3]) return temperatureProvider.load() == TemperatureProvider::off ? 69 : 91;
        if (&card == &cards[4]) return 68;
    }
    if (density != Density::full) {
        if (&card == &cards[0]) return 50 + DriveRowHeight() * 4;
        if (&card == &cards[2]) return density == Density::compact ? 120 : 84;
        if (&card == &cards[3]) return density == Density::compact ? 164 : 116;
        if (&card == &cards[4]) return density == Density::compact ? 116 : 92;
    }
    if (&card != &cards[3])
        return card.height;
    if (SideLayout() && skin != Skin::custom)
        return dashboardProcesses && showProcesses ? 260 : 704;
    if (skin == Skin::terminal)
        return 291;
    if (skin == Skin::glass)
        return 365;
    if (skin == Skin::patrol || skin == Skin::mesh)
        return 425;
    if (skin == Skin::pulse)
        return 379;
    if (skin != Skin::custom)
        return 396;
    return (showProcesses ? card.height : 196) +
           (temperatureProvider.load() != TemperatureProvider::off ? 22 : 0);
}

struct MonitorSearch {
    const wchar_t* name;
    HMONITOR result{};
};

BOOL CALLBACK MatchPanelMonitor(HMONITOR screen, HDC, LPRECT, LPARAM data) {
    auto& search = *reinterpret_cast<MonitorSearch*>(data);
    MONITORINFOEXW info{};
    info.cbSize = sizeof(info);
    if (GetMonitorInfoW(screen, &info) &&
        wcscmp(info.szDevice, search.name) == 0) {
        search.result = screen;
        return FALSE;
    }
    return TRUE;
}

HMONITOR SavedPanelMonitor() {
    wchar_t device[CCHDEVICENAME]{};
    Wh_GetStringValue(L"PanelMonitor", device, ARRAYSIZE(device));
    if (device[0]) {
        MonitorSearch search{device};
        EnumDisplayMonitors(nullptr, nullptr, MatchPanelMonitor,
                            reinterpret_cast<LPARAM>(&search));
        return search.result;
    }
    const int x = Wh_GetIntValue(L"PanelX", INT_MIN),
              y = Wh_GetIntValue(L"PanelY", INT_MIN);
    if (x != INT_MIN && y != INT_MIN)
        return MonitorFromPoint({x, y}, MONITOR_DEFAULTTONULL);
    return nullptr;
}

void RememberPanelPlacement() {
    RECT rect{};
    if (!GetWindowRect(panelHost, &rect))
        return;
    MONITORINFOEXW monitor{};
    monitor.cbSize = sizeof(monitor);
    const auto screen = MonitorFromWindow(panelHost, MONITOR_DEFAULTTONEAREST);
    if (!screen || !GetMonitorInfoW(screen, &monitor))
        return;
    Wh_SetStringValue(L"PanelMonitor", monitor.szDevice);
    Wh_SetIntValue(L"PanelX", rect.left);
    Wh_SetIntValue(L"PanelY", rect.top);
    Wh_SetIntValue(L"PanelOffsetX", rect.left - monitor.rcWork.left);
    Wh_SetIntValue(L"PanelOffsetY", rect.top - monitor.rcWork.top);
    Wh_SetIntValue(L"PanelAnchor", panelAnchor);
    Wh_SetIntValue(L"PanelConfiguredAnchor", configuredAnchor);
}

HMONITOR PanelScreen() {
    const auto saved = SavedPanelMonitor();
    auto screen = saved;
    if (!screen) {
        POINT reference{};
        RECT rect{};
        if (GetWindowRect(panelHost, &rect) && rect.right > rect.left)
            reference = {rect.left, rect.top};
        else {
            if (!GetCursorPos(&reference))
                reference = {0, 0};
        }
        screen = MonitorFromPoint(reference, MONITOR_DEFAULTTONEAREST);
    }
    return screen;
}
void PositionPanel(int width, int height, int anchor) {
    const auto saved = SavedPanelMonitor();
    const auto screen = PanelScreen();
    MONITORINFO monitor{sizeof(monitor)};
    if (!GetMonitorInfoW(screen, &monitor)) return;
    const auto area = monitor.rcWork;
    const int right = std::max(static_cast<int>(area.left),
                               static_cast<int>(area.right) - width);
    const int bottom = std::max(static_cast<int>(area.top),
                                static_cast<int>(area.bottom) - height);
    int x = anchor == 4  ? (area.left + right) / 2
            : anchor % 2 ? right - 12
                         : area.left + 12;
    int y = anchor == 4   ? (area.top + bottom) / 2
            : anchor >= 2 ? bottom - 12
                          : area.top + 12;
    if (anchor == 6 || anchor == 7) {
        x = anchor == 6 ? area.left : right;
        y = area.top;
    }
    if (anchor == 5) {
        const int offsetX = Wh_GetIntValue(L"PanelOffsetX", INT_MIN);
        const int offsetY = Wh_GetIntValue(L"PanelOffsetY", INT_MIN);
        if (saved && offsetX != INT_MIN && offsetY != INT_MIN) {
            x = area.left + offsetX;
            y = area.top + offsetY;
        } else if (saved) {
            x = Wh_GetIntValue(L"PanelX", right - 12);
            y = Wh_GetIntValue(L"PanelY", area.top + 12);
        } else {
            x = right - 12;
            y = area.top + 12;
        }
    }
    const bool top = Wh_GetIntValue(L"PanelTop", 0) != 0;
    SetWindowPos(panelHost, top ? HWND_TOPMOST : HWND_NOTOPMOST,
                 std::clamp(x, static_cast<int>(area.left), right),
                 std::clamp(y, static_cast<int>(area.top), bottom), width,
                 height, SWP_NOACTIVATE);
}

void ApplyLayout() {
    if (!panelHost)
        return;
    const bool dashboard = skin != Skin::custom;
    const bool monitorBelow =
        skin == Skin::reactor || skin == Skin::mesh || skin == Skin::pulse;
    const bool binFirst =
        skin == Skin::terminal || skin == Skin::glass || skin == Skin::pulse;
    const bool reverse = skin == Skin::patrol || skin == Skin::glass;
    const int leftHeight = CardHeight(cards[0]) + panelGap +
                           CardHeight(dashboard ? cards[2] : cards[3]);
    const int rightHeight =
        dashboard ? CardHeight(cards[1])
                  : CardHeight(cards[1]) + panelGap + CardHeight(cards[2]);
    const bool networkLeft = leftHeight <= rightHeight;
    const bool side = SideLayout();
    const bool micro = MicroLayout();
    const bool networkCard = NetworkAsCard();
    const int networkHeight = networkCard ? CardHeight(cards[4]) + panelGap : 0;
    const int utilities =
        std::max(leftHeight + (networkLeft ? networkHeight : 0),
                 rightHeight + (networkLeft ? 0 : networkHeight));
    minimumPanelWidth = driveWidth + audioWidth + 3 * panelGap;
    minimumPanelHeight = utilities + 2 * panelGap +
                         (dashboard ? CardHeight(cards[3]) + panelGap : 0);
    widthScale = std::clamp(MulDiv(minimumPanelWidth + std::min(0, extraWidth),
                                   100, minimumPanelWidth),
                            85, 100);
    heightScale =
        std::clamp(MulDiv(minimumPanelHeight + std::min(0, extraHeight), 100,
                          minimumPanelHeight),
                   85, 100);
    bool reduced = false;
    for (const auto& card : cards)
        reduced = reduced || (Mode(card) != Density::full && (&card != &cards[4] || networkCard));
    // Do not shrink glyphs or restore empty vertical stretch in a reduced layout.
    if (reduced) { widthScale = 100; heightScale = 100; }
    const int stretchWidth = std::max(0, extraWidth);
    const int leftWidth = driveWidth + stretchWidth * 3 / 5;
    const int rightWidth = audioWidth + stretchWidth - stretchWidth * 3 / 5;
    const int fullWidth = leftWidth + rightWidth + panelGap;
    int width =
        allFolded ? driveWidth + 2 * panelGap : fullWidth + 2 * panelGap;
    int height =
        allFolded ? 39 + 2 * panelGap : minimumPanelHeight;
    const int utilityTop = dashboard && !monitorBelow
                               ? CardHeight(cards[3]) + 2 * panelGap
                               : panelGap;
    const int leftX = reverse ? rightWidth + 2 * panelGap : panelGap;
    const int audioX = reverse ? panelGap : leftWidth + 2 * panelGap;
    int xs[]{allFolded ? panelGap : leftX, audioX,
                   dashboard ? leftX : audioX, panelGap,
                   networkLeft ? leftX : audioX};
    int ys[]{
        allFolded
            ? panelGap
            : utilityTop + (binFirst ? CardHeight(cards[2]) + panelGap : 0),
        utilityTop,
        dashboard ? (binFirst ? utilityTop
                              : utilityTop + CardHeight(cards[0]) + panelGap)
                  : utilityTop + CardHeight(cards[1]) + panelGap,
        dashboard
            ? (monitorBelow ? utilityTop + utilities + panelGap
                            : panelGap)
            : utilityTop + CardHeight(cards[0]) + panelGap,
        utilityTop + (networkLeft ? leftHeight : rightHeight) + panelGap};
    int sideCardWidth = micro ? (networkCard && Mode(cards[4]) == Density::full ? audioWidth : MicroCardWidth()) : driveWidth;
    if (side || micro) {
        widthScale = heightScale = 100;
        MONITORINFO info{sizeof(info)};
        const bool hasArea = GetMonitorInfoW(PanelScreen(), &info) != FALSE;
        const int workHeight = hasArea ? LogicalY(info.rcWork.bottom - info.rcWork.top) : 900;
        // Keep the side dock full-height; a floating Micro stack fits its contents.
        width = sideCardWidth + 2*panelGap;
        std::array<int,5> order{0,1,3,2,4};
        if (skin == Skin::neon || skin == Skin::orbital || skin == Skin::core) order = {3,0,1,2,4};
        if (skin == Skin::terminal || skin == Skin::glass) order = {0,2,1,3,4};
        if (skin == Skin::reactor || skin == Skin::mesh || skin == Skin::pulse) order = {0,1,2,3,4};
        if (skin == Skin::patrol) order = {1,3,0,2,4};
        int y = panelGap;
        for (int i : order) {
            xs[i] = panelGap;
            ys[i] = y;
            if (i != 4 || networkCard) y += CardHeight(cards[i]) + panelGap;
        }
        height = allFolded ? 39 + 2*panelGap :
            side ? std::max(1, workHeight) : std::min(y, std::max(1, workHeight));
        sideContent = allFolded ? height : y;
        sideViewport = height;
        sideScrollMax = std::max(0, sideContent - sideViewport);
        if (!allFolded && (side || sideScrollMax > 0)) width += sideRailWidth;
        minimumPanelWidth = width;
        minimumPanelHeight = height;
        sideScroll = std::clamp(sideScroll, 0, sideScrollMax);
        for (int& yPos : ys) yPos -= sideScroll;
        if (allFolded) ys[0] = panelGap;
    } else {
        sideScroll = sideScrollMax = sideViewport = sideContent = 0;
    }
    for (size_t i = 0; i < ARRAYSIZE(cards); i++) {
        auto& card = cards[i];
        if (!card.window)
            continue;
        const bool visible = (!allFolded || i == 0) && (i != 4 || networkCard);
        const int cardWidth = (side || micro) ? sideCardWidth : allFolded ? driveWidth
                              : i == 4  ? (networkLeft ? leftWidth : rightWidth)
                              : dashboard
                                  ? (i == 3   ? fullWidth
                                     : i == 1 ? rightWidth
                                              : leftWidth)
                                  : (i == 0 || i == 3 ? leftWidth : rightWidth);
        const int cardHeight = allFolded ? 39 : CardHeight(card);
        SetWindowPos(card.window, nullptr, ScaleX(xs[i]), ScaleY(ys[i]),
                     ScaleX(cardWidth), ScaleY(cardHeight),
                     SWP_NOZORDER | SWP_NOACTIVATE |
                         (visible ? SWP_SHOWWINDOW : SWP_HIDEWINDOW));
        auto resize = [&](int id, int x, int y, int width, int height) {
            if (auto control = GetDlgItem(card.window, id))
                SetWindowPos(control, nullptr, ScaleX(x), ScaleY(y),
                             std::max(1, ScaleX(width)),
                             std::max(1, ScaleY(height)),
                             SWP_NOZORDER | SWP_NOACTIVATE);
        };
        resize(1, 12, 10, micro && i == 0 ? 125 : 170, 22);
        resize(2, i == 0 ? cardWidth - (micro ? 150 : 186) : cardWidth - 92, 5, 30, 27);
        resize(4, cardWidth - 56, 5, 44, 27);
        if (i == 0) {
            resize(3, cardWidth - (micro ? 116 : 152), 5, micro ? 56 : 92, 27);
            for (int j = 0; j < 3; j++) {
                resize(50 + j, cardWidth - 280 + j * 30, 5, 27, 27);
                ShowWindow(
                    GetDlgItem(card.window, 50 + j),
                    !side && !micro && !allFolded && resizable ? SW_SHOWNOACTIVATE : SW_HIDE);
            }
            resize(10, 12, 43, cardWidth - 24, std::max(1, cardHeight - 50));
            if (card.list)
                SendMessageW(card.list, LB_SETITEMHEIGHT, 0,
                             std::max(1, ScaleY(DriveRowHeight())));
        }
        if (i == 1) {
            const auto density = Mode(card);
            const bool full = density == Density::full;
            const bool expanded = !card.folded && !allFolded;
            const auto g = AudioLayout(density);
            const int grow = cardWidth - audioWidth;
            const int content = cardWidth - 24;
            auto display = [&](int id, bool show) {
                if (auto h = GetDlgItem(card.window, id))
                    ShowWindow(h, show && expanded ? SW_SHOWNOACTIVATE : SW_HIDE);
            };
            if (density == Density::micro) {
                const int muteWidth = 94;
                const int sliderWidth = content - muteWidth - 5;
                const int buttonX = 12 + sliderWidth + 5;
                resize(20, 12, 41, content, 230);
                resize(21, 12, 70, content, 22);
                resize(26, 12, 92, sliderWidth, 25);
                resize(22, buttonX, 92, muteWidth, 25);
                resize(35, 12, 118, content, 22);
                resize(34, 12, 140, sliderWidth, 26);
                resize(29, buttonX, 140, muteWidth, 26);
            } else {
            resize(20, 12, full ? 46 : 44, content, 230);
            resize(21, 12, full ? 79 : 76, content, full ? 25 : 24);
            resize(26, 12, full ? 108 : 102, 235 + grow, full ? 34 : 32);
            resize(22, 252 + grow, full ? 110 : 103, 116, 29);
            resize(35, 12, full ? 143 : 137, content, 22);
            resize(34, 12, full ? 166 : 160, content, 26);
            resize(29, 12, full ? 198 : 189, content, full ? 32 : 31);
            }
            for (int id : {20,21,26,22,35,34,29}) display(id, true);
            for (int id : {23,27,28,24}) display(id, g.mixer);
            mixerFrameArea = {};
            if (g.mixer) {
                resize(23, 12, full ? 240 : 228, content, 22);
                resize(27, 12, g.mixerTop, content, g.mixerHeight);
                resize(28, 12, g.appSliderTop, 235 + grow, full ? 34 : 29);
                resize(24, 252 + grow, g.appSliderTop + (full ? 2 : 0), 116, 29);
                if (expanded) mixerFrameArea = {8, g.mixerTop - 3, cardWidth - 8,
                                               g.mixerTop + g.mixerHeight + 3};
            }
            const int third = (content - 10) / 3;
            const int buttonHeight = full ? 30 : density == Density::micro ? 26 : 29;
            resize(mediaTitleId, 12, g.titleTop, content, density == Density::micro ? 24 : 41);
            resize(previousMediaId, 12, g.buttonsTop, third, buttonHeight);
            resize(playMediaId, 17 + third, g.buttonsTop, third, buttonHeight);
            resize(nextMediaId, 22 + third * 2, g.buttonsTop,
                   content - 10 - third * 2, buttonHeight);
            const bool showMedia = expanded && mediaEnabled;
            for (int id = mediaTitleId; id <= nextMediaId; ++id) display(id, showMedia);
            const bool changed = mediaVisible.exchange(showMedia) != showMedia;
            if (changed && mediaWake) SetEvent(mediaWake);
            if (!showMedia) { std::lock_guard lock(mediaMutex); mediaCommands.clear(); }
            if (showMedia) UpdateMediaControls();
            waveArea = expanded && g.waveform
                ? RECT{12, g.bottomTop, cardWidth - 12, g.height - (density == Density::micro ? 4 : 8)} : RECT{};
            resize(25, 12, g.bottomTop, content, full ? 32 : 30);
            resize(33, 12, g.bottomTop + (full ? 37 : 34), content, full ? 35 : 30);
            for (int id : {25,33}) display(id, g.shortcuts);
            if (!expanded || !g.waveform) StopLoopback();
            if (card.list) {
                SendMessageW(card.list, CB_SETITEMHEIGHT, 0, std::max(1, ScaleY(27)));
                SendMessageW(card.list, CB_SETITEMHEIGHT, static_cast<WPARAM>(-1),
                             std::max(1, ScaleY(27)));
            }
            if (card.sessions) {
                SendMessageW(card.sessions, LB_SETITEMHEIGHT, 0, MixerRowPixels());
                SendMessageW(card.sessions, LB_SETTOPINDEX, 0, 0);
            }
        }
        if (i == 2) {
            const int half = (cardWidth - 34) / 2;
            const auto d = Mode(card);
            binStatusArea = {12, d == Density::full ? 48 : d == Density::micro ? 39 : 42, cardWidth - 12,
                d == Density::full ? 83 : d == Density::micro ? 63 : 76};
            resize(31, 12, d == Density::full ? 92 : 80, half, d == Density::full ? 35 : 30);
            resize(32, 22 + half, d == Density::full ? 92 : 80, half, d == Density::full ? 35 : 30);
            for (int id : {31, 32}) ShowWindow(GetDlgItem(card.window, id),
                HasMixer(d) && !card.folded && !allFolded ? SW_SHOWNOACTIVATE : SW_HIDE);
        }
        if (i == 3) {
            auto indicator = GetDlgItem(card.window, 60);
            const int indicatorRight =
                dashboard && showProcesses && !card.folded && Mode(card) == Density::full ? cardWidth - 250
                                                           : cardWidth - 101;
            resize(60, 234, 5, std::max(1, indicatorRight - 234), 27);
            ShowWindow(indicator,
                       networkView == NetworkView::integrated && !side && !micro && !allFolded
                           ? SW_SHOWNOACTIVATE
                           : SW_HIDE);
            UpdateNetworkIndicator();
            auto tab = GetDlgItem(card.window, 41);
            ShowWindow(tab,
                       dashboard && showProcesses && !card.folded && !allFolded && Mode(card) == Density::full
                           ? SW_SHOWNOACTIVATE
                           : SW_HIDE);
            resize(41, cardWidth - 242, 5, 142, 27);
            SetWindowTextW(tab,
                           dashboardProcesses
                               ? UiText(L"Ver sensores", L"Show sensors")
                               : UiText(L"Ver procesos", L"Show processes"));
            SetWindowTextW(
                GetDlgItem(card.window, 1),
                dashboard && !micro ? UiText(L"Monitor del sistema", L"System monitor")
                          : UiText(L"Rendimiento", L"Performance"));
        }
        SetWindowTextW(GetDlgItem(card.window, 2), card.folded ? L"+" : L"−");
        if (i == 0) {
            ShowWindow(GetDlgItem(card.window, 2),
                       allFolded ? SW_HIDE : SW_SHOWNOACTIVATE);
            SetWindowTextW(GetDlgItem(card.window, 3),
                           micro ? (allFolded ? UiText(L"+ Todo", L"+ All") : UiText(L"− Todo", L"− All")) :
                           allFolded ? UiText(L"Desplegar", L"Expand")
                                     : UiText(L"Plegar todo", L"Collapse all"));
        }
        InvalidateRect(card.window, nullptr, FALSE);
    }
    if (movingPanel && !side) {
        SetWindowPos(panelHost, nullptr, 0, 0, ScaleX(width), ScaleY(height),
                     SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    } else {
        PositionPanel(ScaleX(width), ScaleY(height), panelAnchor);
    }
    auto region = SkinRegion({0, 0, ScaleX(width) + 1, ScaleY(height) + 1}, 26);
    if (region && !SetWindowRgn(panelHost, region, TRUE))
        DeleteObject(region);
    if (!deferPanelShow)
        ShowWindow(panelHost, SW_SHOWNOACTIVATE);
    UpdateBackdrop();
    InvalidateRect(panelHost, nullptr, TRUE);
}

void Place(Card&, int corner) {
    panelAnchor = corner;
    sideScroll = 0;
    ApplyLayout();
    RememberPanelPlacement();
}

LRESULT CALLBACK BackdropProc(HWND hwnd, UINT message, WPARAM wp, LPARAM lp) {
    if (message == WM_NCHITTEST)
        return HTTRANSPARENT;
    if (message == WM_ERASEBKGND)
        return 1;
    if (message == WM_PAINT) {
        PAINTSTRUCT paint{};
        const auto dc = BeginPaint(hwnd, &paint);
        RECT bounds{};
        GetClientRect(hwnd, &bounds);
        if ((textOnly || backdropOpacity < 100) && textLegibility == TextLegibility::backing && legibilityOpacity > 0) {
            if (auto backing = CreateSolidBrush(RGB(15, 19, 27))) {
                FillRect(dc, &bounds, backing);
                DeleteObject(backing);
            }
        } else if (solidBrush) {
            FillRect(dc, &bounds, solidBrush);
        }
        EndPaint(hwnd, &paint);
        return 0;
    }
    return DefWindowProcW(hwnd, message, wp, lp);
}

void UpdateBackdrop() {
    if (!panelHost || !panelBackdrop)
        return;
    const int opacity = textOnly
        ? (textLegibility == TextLegibility::backing ? legibilityOpacity : 0)
        : (textLegibility == TextLegibility::backing && backdropOpacity < 100
            ? std::max(backdropOpacity,legibilityOpacity) : backdropOpacity);
    if (allFolded || !IsWindowVisible(panelHost) || opacity == 0) {
        ShowWindow(panelBackdrop, SW_HIDE);
        return;
    }
    RECT rect{};
    GetWindowRect(panelHost, &rect);
    const int width = rect.right - rect.left, height = rect.bottom - rect.top;
    if (width <= 0 || height <= 0)
        return;
    auto visibleRegion = CreateRectRgn(0, 0, 0, 0);
    if (!visibleRegion)
        return;
    for (const auto& card : cards) {
        if (!card.window || card.folded || !IsWindowVisible(card.window))
            continue;
        RECT bounds{};
        GetWindowRect(card.window, &bounds);
        OffsetRect(&bounds, -rect.left, -rect.top);
        InflateRect(&bounds, 3, 3);
        auto section = SkinRegion(bounds, 24);
        if (section) {
            CombineRgn(visibleRegion, visibleRegion, section, RGN_OR);
            DeleteObject(section);
        }
    }
    // Only the actual cards are shaded. In side mode the host can remain
    // full-height for scrolling without painting the unused lower area.
    auto clip = CreateRectRgn(0,0,width,height);
    if (clip) { CombineRgn(visibleRegion,visibleRegion,clip,RGN_AND); DeleteObject(clip); }
    RECT backdropBounds{};
    if (GetRgnBox(visibleRegion, &backdropBounds) == NULLREGION) {
        DeleteObject(visibleRegion);
        ShowWindow(panelBackdrop, SW_HIDE);
        return;
    }
    SetWindowPos(panelBackdrop, panelHost, rect.left, rect.top, width, height,
                 SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW);
    if (!SetWindowRgn(panelBackdrop, visibleRegion, TRUE))
        DeleteObject(visibleRegion);
    SetLayeredWindowAttributes(
        panelBackdrop, 0, static_cast<BYTE>((opacity * 255 + 50) / 100),
        LWA_ALPHA);
    InvalidateRect(panelBackdrop, nullptr, FALSE);
}

void RefreshPanelControlFont() {
    LOGFONTW spec{};
    if (!GetObjectW(font, sizeof(spec), &spec))
        return;
    spec.lfHeight = MulDiv(spec.lfHeight, panelDpi, 96);
    auto updated = CreateFontIndirectW(&spec);
    if (!updated)
        return;
    if (auto combo = cards[1].list)
        SendMessageW(combo, WM_SETFONT, reinterpret_cast<WPARAM>(updated),
                     TRUE);
    if (controlFont)
        DeleteObject(controlFont);
    controlFont = updated;
}

void ScrollSide(int delta) {
    if (!ScrollableLayout() || allFolded) return;
    const int next = std::clamp(sideScroll + delta, 0, sideScrollMax);
    if (next != sideScroll) { sideScroll = next; ApplyLayout(); }
}
LRESULT CALLBACK PanelHostProc(HWND hwnd, UINT message, WPARAM wp, LPARAM lp) {
    if ((message == WM_DISPLAYCHANGE || message == WM_SETTINGCHANGE) && ScrollableLayout()) {
        if (panelHost) PostMessageW(hwnd, refreshPanelDpi, 0, 0);
    }
    if (message == WM_MOUSEWHEEL && ScrollableLayout()) {
        ScrollSide(-MulDiv(static_cast<short>(HIWORD(wp)),96,WHEEL_DELTA));
        return 0;
    }
    if (message == WM_LBUTTONDOWN && ScrollableLayout() && sideScrollMax > 0) {
        RECT r{}; GetClientRect(hwnd,&r);
        const int x=static_cast<short>(LOWORD(lp)), y=static_cast<short>(HIWORD(lp));
        if (x >= r.right-ScaleX(sideRailWidth+panelGap) && sideScrollMax>0) {
            const int span=std::max(1,static_cast<int>(r.bottom)-ScaleY(2*panelGap));
            const int target=MulDiv(std::clamp(y-ScaleY(panelGap),0,span),sideScrollMax,span);
            ScrollSide(target-sideScroll);
            return 0;
        }
        if (SideLayout()) return 0;
    }
    if (message == WM_DPICHANGED) {
        panelDpi = LOWORD(wp);
        const auto& area = *reinterpret_cast<const RECT*>(lp);
        SetWindowPos(hwnd, nullptr, area.left, area.top, area.right - area.left,
                     area.bottom - area.top, SWP_NOZORDER | SWP_NOACTIVATE);
        PostMessageW(hwnd, refreshPanelDpi, 0, 0);
        return 0;
    }
    if (message == refreshPanelDpi) {
        RefreshPanelControlFont();
        ApplyLayout();
        RedrawWindow(hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN);
        return 0;
    }
    if (message == WM_PAINT) {
        PAINTSTRUCT paint{};
        const auto dc = BeginPaint(hwnd, &paint);
        RECT bounds{};
        GetClientRect(hwnd, &bounds);
        if (ScrollableLayout() && !allFolded && sideScrollMax > 0) {
            const int x = bounds.right-ScaleX(15), y0=ScaleY(panelGap), y1=bounds.bottom-ScaleY(panelGap);
            if (y1>y0) {
                const COLORREF rail=Tint(background,accent,45);
                FillRounded(dc,{x,y0,x+ScaleX(8),y1},ScaleX(ReducedRadius()),rail);
                if (sideScrollMax>0 && sideContent>0) {
                    const int span=y1-y0;
                    const int thumb=std::min(span,std::max(ScaleY(30),MulDiv(span,sideViewport,sideContent)));
                    const int y=y0+MulDiv(span-thumb,sideScroll,sideScrollMax);
                    FillRounded(dc,{x-ScaleX(2),y,x+ScaleX(10),y+thumb},ScaleX(ReducedRadius()),accent);
                }
            }
        }
        if (resizable && !allFolded && !SideLayout() && !MicroLayout()) {
            const RECT grip{bounds.right - 20, bounds.bottom - 19,
                            bounds.right - 2, bounds.bottom - 2};
            FillRounded(dc, grip, 6, Tint(background, accent, 20));
            auto pen = CreatePen(PS_SOLID, 1, accent);
            const auto old = SelectObject(dc, pen);
            for (int offset = 4; offset <= 10; offset += 3) {
                MoveToEx(dc, grip.right - offset, grip.bottom - 2, nullptr);
                LineTo(dc, grip.right - 2, grip.bottom - offset);
            }
            SelectObject(dc, old);
            DeleteObject(pen);
        }
        EndPaint(hwnd, &paint);
        return 0;
    }
    if (message == WM_NCHITTEST && resizable && !allFolded && !SideLayout() && !MicroLayout()) {
        POINT point{static_cast<short>(LOWORD(lp)),
                    static_cast<short>(HIWORD(lp))};
        ScreenToClient(hwnd, &point);
        RECT bounds{};
        GetClientRect(hwnd, &bounds);
        if (point.x >= bounds.right - 20 && point.y >= bounds.bottom - 19)
            return HTBOTTOMRIGHT;
    }
    if (message == WM_NCLBUTTONDOWN && wp == HTBOTTOMRIGHT && resizable &&
        !allFolded && !SideLayout() && !MicroLayout()) {
        GetCursorPos(&resizeOrigin);
        resizeOriginalWidth = extraWidth;
        resizeOriginalHeight = extraHeight;
        panelAnchor = 5;
        RememberPanelPlacement();
        sizingPanel = true;
        SetCapture(hwnd);
        return 0;
    }
    if (message == WM_MOUSEMOVE && sizingPanel) {
        POINT point{};
        GetCursorPos(&point);
        const int width =
            resizeAxis == ResizeAxis::height
                ? resizeOriginalWidth
                : std::clamp(resizeOriginalWidth +
                                 static_cast<int>(point.x - resizeOrigin.x),
                             minWidthAdjustment, 480);
        const int height =
            resizeAxis == ResizeAxis::width
                ? resizeOriginalHeight
                : std::clamp(resizeOriginalHeight +
                                 static_cast<int>(point.y - resizeOrigin.y),
                             minHeightAdjustment, 0);
        if (width != extraWidth || height != extraHeight) {
            extraWidth = width;
            extraHeight = height;
            ApplyLayout();
        }
        return 0;
    }
    if ((message == WM_LBUTTONUP || message == WM_CAPTURECHANGED) &&
        sizingPanel) {
        sizingPanel = false;
        Wh_SetIntValue(L"PanelExtraWidth", extraWidth);
        Wh_SetIntValue(L"PanelExtraHeight", extraHeight);
        RememberPanelPlacement();
        if (GetCapture() == hwnd)
            ReleaseCapture();
        return 0;
    }
    if (message == WM_ERASEBKGND) {
        RECT bounds{};
        GetClientRect(hwnd, &bounds);
        if (brush)
            FillRect(reinterpret_cast<HDC>(wp), &bounds, brush);
        return 1;
    }
    if (message == WM_WINDOWPOSCHANGED && panelHost == hwnd)
        UpdateBackdrop();
    if (message == WM_LBUTTONDOWN && draggable && !SideLayout()) {
        ReleaseCapture();
        SendMessageW(hwnd, WM_NCLBUTTONDOWN, HTCAPTION, 0);
        return 0;
    }
    if (message == WM_ENTERSIZEMOVE)
        movingPanel = true;
    if (message == WM_EXITSIZEMOVE && draggable) {
        movingPanel = false;
        panelAnchor = 5;
        RememberPanelPlacement();
        return 0;
    }
    return DefWindowProcW(hwnd, message, wp, lp);
}
void SetResizeControl(int id) {
    if (id == 50)
        resizeAxis = resizeAxis == ResizeAxis::width ? ResizeAxis::both
                                                     : ResizeAxis::width;
    if (id == 51)
        resizeAxis = resizeAxis == ResizeAxis::height ? ResizeAxis::both
                                                      : ResizeAxis::height;
    if (id == 52) {
        resizeAxis = ResizeAxis::both;
        extraWidth = extraHeight = 0;
        Wh_SetIntValue(L"PanelExtraWidth", 0);
        Wh_SetIntValue(L"PanelExtraHeight", 0);
        ApplyLayout();
        RememberPanelPlacement();
    }
    if (cards[0].window) {
        for (int item = 50; item <= 52; item++)
            if (auto button = GetDlgItem(cards[0].window, item))
                InvalidateRect(button, nullptr, FALSE);
    }
}
void Menu(Card& card) {
    POINT cursor{};
    GetCursorPos(&cursor);
    HMENU menu = CreatePopupMenu();
    const wchar_t* corners[]{UiText(L"Arriba izquierda", L"Top left"),
                             UiText(L"Arriba derecha", L"Top right"),
                             UiText(L"Abajo izquierda", L"Bottom left"),
                             UiText(L"Abajo derecha", L"Bottom right")};
    for (int i = 0; i < 4; i++)
        AppendMenuW(menu, MF_STRING, 100 + i, corners[i]);
    AppendMenuW(menu, MF_STRING, 105,
                UiText(L"Centro de esta pantalla", L"Center on this display"));
    AppendMenuW(menu, MF_STRING | (panelAnchor==6 ? MF_CHECKED : 0), 109,
                UiText(L"Lateral izquierdo completo", L"Full-height left side"));
    AppendMenuW(menu, MF_STRING | (panelAnchor==7 ? MF_CHECKED : 0), 110,
                UiText(L"Lateral derecho completo", L"Full-height right side"));
    if (resizable && !SideLayout() && !MicroLayout()) {
        AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(
            menu,
            MF_STRING | (resizeAxis == ResizeAxis::width ? MF_CHECKED : 0), 106,
            UiText(L"Redimensionar solo a lo ancho", L"Resize width only"));
        AppendMenuW(
            menu,
            MF_STRING | (resizeAxis == ResizeAxis::height ? MF_CHECKED : 0),
            107,
            UiText(L"Redimensionar solo a lo alto", L"Resize height only"));
        AppendMenuW(menu, MF_STRING, 108,
                    UiText(L"Restaurar tamaño por defecto", L"Reset size"));
    }
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu,
                MF_STRING | (Wh_GetIntValue(L"PanelTop", 0) ? MF_CHECKED : 0),
                104, UiText(L"Siempre visible", L"Always on top"));
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    const wchar_t* modes[]{UiText(L"Completo", L"Full"), UiText(L"Compacto", L"Compact"), UiText(L"Minimalista", L"Minimal"), UiText(L"Micro", L"Micro")};
    auto globalMenu = CreatePopupMenu();
    auto sectionMenu = CreatePopupMenu();
    const auto index = static_cast<int>(&card - cards);
    if (globalMenu) {
        for (int i = 0; i < 4; ++i)
            AppendMenuW(globalMenu, MF_STRING | (static_cast<int>(panelDensity) == i ? MF_CHECKED : 0), 120+i, modes[i]);
        AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(globalMenu), UiText(L"Vista general", L"Panel view"));
    }
    if (sectionMenu) {
        AppendMenuW(sectionMenu, MF_STRING | (cardDensity[index] == Density::inherit ? MF_CHECKED : 0), 130, UiText(L"Heredar del panel", L"Use panel mode"));
        for (int i = 0; i < 4; ++i)
            AppendMenuW(sectionMenu, MF_STRING | (static_cast<int>(cardDensity[index]) == i ? MF_CHECKED : 0), 131+i, modes[i]);
        AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(sectionMenu), UiText(L"Vista de esta sección", L"Section view"));
    }
    auto command = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                  cursor.x, cursor.y, 0, card.window, nullptr);
    DestroyMenu(menu);
    if (command >= 120 && command <= 123) {
        panelDensity = static_cast<Density>(command - 120);
        Wh_SetIntValue(L"DensityPanel", static_cast<int>(panelDensity));
        ApplyLayout();
        RedrawWindow(panelHost, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
    }
    if (command >= 130 && command <= 134) {
        const wchar_t* keys[]{L"DensityDrives", L"DensityAudio", L"DensityBin", L"DensityPerformance", L"DensityNetwork"};
        cardDensity[index] = static_cast<Density>(static_cast<int>(command) - 131);
        Wh_SetIntValue(keys[index], static_cast<int>(cardDensity[index]));
        ApplyLayout();
        RedrawWindow(panelHost, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
    }
    if (command >= 100 && command <= 103)
        Place(card, command - 100);
    if (command == 105)
        Place(card, 4);
    if (command == 109 || command == 110)
        Place(card, command == 109 ? 6 : 7);
    if (command >= 106 && command <= 108)
        SetResizeControl(command - 56);
    if (command == 104) {
        Wh_SetIntValue(L"PanelTop", !Wh_GetIntValue(L"PanelTop", 0));
        ApplyLayout();
    }
}
void ReducedSignature(HDC dc, int x, int y, int width, COLORREF color) {
    if (width < 18 || skin == Skin::custom) return;
    switch (skin) {
        case Skin::neon: FillRounded(dc,{x,y,x+width,y+2},1,color); break;
        case Skin::orbital: FillRounded(dc,{x,y,x+6,y+6},6,color); FillRounded(dc,{x+width-6,y,x+width,y+6},6,color); break;
        case Skin::terminal: for(int i=0;i<5;++i) FillRounded(dc,{x+i*4,y,x+i*4+2,y+5},1,color); break;
        case Skin::reactor: for(int i=0;i<3;++i) FillRounded(dc,{x+i*7,y+i%2*2,x+i*7+5,y+5},1,color); break;
        case Skin::core: FillRounded(dc,{x+width/2-9,y,x+width/2+9,y+3},3,color); break;
        case Skin::patrol: FillRounded(dc,{x,y,x+3,y+6},1,color); FillRounded(dc,{x+width-3,y,x+width,y+6},1,color); break;
        case Skin::glass: FillRounded(dc,{x+width/4,y,x+width*3/4,y+2},2,Tint(color,RGB(255,255,255),35)); break;
        case Skin::mesh: for(int i=0;i<4;++i) FillRounded(dc,{x+i*6,y,x+i*6+4,y+4},1,color); break;
        case Skin::pulse: FillRounded(dc,{x,y+3,x+width,y+5},2,Tint(background,color,55)); FillRounded(dc,{x+width/2-3,y,x+width/2+3,y+6},4,color); break;
        default: break;
    }
}
void DrawDensityPerformance(HDC dc, const RECT& bounds, Density d) {
    const wchar_t* labels[]{L"CPU", L"RAM", L"GPU"};
    const COLORREF colors[]{sectionColors[3], ramAccent, gpuAccent};
    const std::optional<int> temps[]{temperatures.cpu, temperatures.ram, temperatures.gpu};
    const bool sensors = temperatureProvider.load() != TemperatureProvider::off;
    const int width = bounds.right - 24;
    if (d == Density::micro) {
        for (int i = 0; i < 3; ++i) {
            const int x = 12 + width*i/3, right = 12 + width*(i+1)/3 - 3;
            const auto reading = std::wstring(labels[i]) + L" " +
                (gaugeValues[i] < 0 ? std::wstring(L"—") : std::to_wstring(gaugeValues[i]) + L"%");
            const bool technical = skin == Skin::terminal || skin == Skin::reactor ||
                                   skin == Skin::patrol || skin == Skin::mesh;
            const int meterY = sensors ? 87 : 65;
            if (!textOnly) {
                if (skin != Skin::custom && skin != Skin::terminal)
                    FillRounded(dc, {x,40,right,meterY+3}, ReducedRadius(), Tint(background,colors[i],12));
                // Each skin uses its own miniature bar or segmented meter.
                if (skin == Skin::neon)
                    FillRounded(dc, {x,42,x+2,meterY-1}, 1, colors[i]);
            }
            const UINT alignment = technical ? DT_LEFT : DT_CENTER;
            const int pad = technical || skin == Skin::neon ? 5 : 2;
            DrawOverlayCaption(dc, reading.c_str(), {x+pad,41,right-2,64}, DT_SINGLELINE|alignment|DT_VCENTER|DT_END_ELLIPSIS,colors[i]);
            if (sensors) DrawOverlayCaption(dc, TemperatureText(temps[i]).c_str(), {x+pad,64,right-2,86}, DT_SINGLELINE|alignment|DT_VCENTER|DT_END_ELLIPSIS,textColor);
            ReducedMeter(dc, {x+5,meterY,right-5,meterY+3}, gaugeValues[i], colors[i]);
        }
        return;
    }
    const bool tiles = skin == Skin::neon || skin == Skin::orbital || skin == Skin::core || skin == Skin::glass || skin == Skin::pulse;
    for (int i = 0; i < 3; ++i) {
        const auto value = gaugeValues[i] < 0 ? std::wstring(L"—") : std::to_wstring(gaugeValues[i]) + L" %";
        const std::wstring title = std::wstring(labels[i]) + (sensors ? L" · " + TemperatureText(temps[i]) : L"");
        if (d == Density::compact && tiles) {
            const int x=12+width*i/3, right=12+width*(i+1)/3-5;
            if (!textOnly) FillRounded(dc,{x,42,right,132},ReducedRadius(),Tint(background,colors[i],12));
            DrawOverlayCaption(dc, title.c_str(), {x+4,45,right-4,69}, DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS,textColor);
            DrawOverlayCaption(dc, value.c_str(), {x+4,72,right-4,100}, DT_SINGLELINE|DT_CENTER|DT_VCENTER,colors[i],true);
            ReducedMeter(dc,{x+10,107,right-10,119},gaugeValues[i],colors[i]);
        } else if (d == Density::compact) {
            const int y = 42 + i * 31;
            DrawOverlayCaption(dc, title.c_str(), {12, y, 158, y+26}, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS, textColor);
            DrawOverlayCaption(dc, value.c_str(), {bounds.right-80, y, bounds.right-12, y+26}, DT_SINGLELINE | DT_RIGHT | DT_VCENTER, textColor);
            const int left = 164, right = bounds.right-88;
            if (right > left && gaugeValues[i] >= 0) {
                ReducedMeter(dc,{left,y+8,right,y+19},gaugeValues[i],colors[i]);
            }
        } else {
            const int x = 12 + width*i/3, right = 12 + width*(i+1)/3 - 4;
            if (skin != Skin::custom) {
                if (!textOnly && tiles) FillRounded(dc,{x,40,right,88},ReducedRadius(),Tint(background,colors[i],10));
                if (!tiles) FillRounded(dc,{x+1,45,x+4,85},2,colors[i]);
                ReducedSignature(dc,x+8,39,right-x-16,colors[i]);
            }
            const UINT alignment = tiles || skin==Skin::custom ? DT_CENTER : DT_LEFT;
            DrawOverlayCaption(dc, title.c_str(), {x+7,46,right-3,66}, DT_SINGLELINE | alignment | DT_VCENTER | DT_END_ELLIPSIS, textColor);
            DrawOverlayCaption(dc, value.c_str(), {x+7,66,right-3,88}, DT_SINGLELINE | alignment | DT_VCENTER, colors[i], true);
        }
    }
    if (sensors) {
        const int y = d == Density::compact ? 138 : 89;
        const auto board = UiText(L"Placa · ", L"Motherboard · ") + TemperatureText(temperatures.motherboard);
        DrawOverlayCaption(dc, board.c_str(), {12,y,bounds.right-12,y+22}, DT_SINGLELINE | DT_CENTER | DT_VCENTER, textColor);
    }
}
void DrawDensityNetwork(HDC dc, const RECT& bounds, Density d) {
    if (d == Density::micro) {
        const auto rates = L"↓ " + NetworkRate(networkReading.rx) + L"    ↑ " + NetworkRate(networkReading.tx);
        DrawOverlayCaption(dc, rates.c_str(), {12,40,bounds.right-12,65}, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS, sectionColors[4]);
        return;
    }
    DrawOverlayCaption(dc, NetworkStateLabel(), {12,42,bounds.right-12,63}, DT_SINGLELINE | DT_END_ELLIPSIS, textColor);
    const int y = d == Density::compact ? 88 : 65;
    if (d == Density::compact)
        DrawOverlayCaption(dc, networkReading.adapter.c_str(), {12,65,bounds.right-12,86}, DT_SINGLELINE | DT_END_ELLIPSIS, textColor);
    const auto rates = L"↓ " + NetworkRate(networkReading.rx) + L"     ↑ " + NetworkRate(networkReading.tx);
    DrawOverlayCaption(dc, rates.c_str(), {12,y,bounds.right-12,y+23}, DT_SINGLELINE | DT_END_ELLIPSIS, sectionColors[4]);
}
LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wp, LPARAM lp) {
    if (message == WM_NCCREATE)
        SetWindowLongPtrW(
            hwnd, GWLP_USERDATA,
            reinterpret_cast<LONG_PTR>(
                reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams));
    auto card = reinterpret_cast<Card*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (!card)
        return DefWindowProcW(hwnd, message, wp, lp);
    switch (message) {
        case WM_PAINT: {
            PAINTSTRUCT paint{};
            auto target = BeginPaint(hwnd, &paint);
            RECT physical{};
            GetClientRect(hwnd, &physical);
            const bool compact = widthScale != 100 || heightScale != 100 || panelDpi != 96;
            RECT bounds{0, 0, LogicalX(physical.right),
                        LogicalY(physical.bottom)};
            auto buffer = CreateCompatibleDC(target);
            auto bitmap = buffer ? CreateCompatibleBitmap(target, physical.right,
                                                          physical.bottom)
                                 : nullptr;
            auto oldBitmap = bitmap ? SelectObject(buffer, bitmap) : nullptr;
            auto dc = bitmap ? buffer : target;
            const int savedDc = compact ? SaveDC(dc) : 0;
            if (savedDc && bounds.right > 0 && bounds.bottom > 0)
                MapPanelDrawing(dc, physical, bounds.right, bounds.bottom);
            PAINTSTRUCT logical = paint;
            if (compact) {
                logical.rcPaint = {LogicalX(paint.rcPaint.left),
                                   LogicalY(paint.rcPaint.top),
                                   LogicalX(paint.rcPaint.right) + 1,
                                   LogicalY(paint.rcPaint.bottom) + 1};
            }
            FillRect(dc, &bounds, brush);
            if (textOnly && transparentOutline && !card->folded && !allFolded)
                DrawSectionOutline(dc, bounds, CardAccent(hwnd));
            const RECT chrome{0, 0, bounds.right, 39};
            if (PaintTouches(logical, chrome))
                DrawSkinHeader(dc, bounds, CardAccent(hwnd));
            const RECT grip{183, 8, 232, 31};
            if (draggable && !SideLayout() && !MicroLayout() && PaintTouches(logical, grip)) {
                if (!textOnly)
                    FillRounded(dc, grip, 12, Tint(background, accent, 16));
                for (int i = 0; i < 3; i++)
                    FillRounded(dc, {198 + i * 8, 18, 202 + i * 8, 22}, 4,
                                secondary);
            }
            if (card == &cards[3] && !card->folded && !allFolded && Mode(*card) != Density::full)
                DrawDensityPerformance(dc, bounds, Mode(*card));
            if (card == &cards[3] && !card->folded && !allFolded &&
                Mode(*card) == Density::full && skin != Skin::custom) {
                const RECT dataArea{0, 39, bounds.right, bounds.bottom};
                if (PaintTouches(logical, dataArea))
                    DrawDashboard(dc, bounds);
                const RECT statusArea{235, 5, 419, 34};
                if (!SideLayout() && networkView != NetworkView::integrated &&
                    temperatureProvider.load() ==
                        TemperatureProvider::automatic &&
                    PaintTouches(logical, statusArea)) {
                    DrawOverlayCaption(
                        dc,
                        temperatures.hwinfoDetected
                            ? UiText(L"HWiNFO activo", L"HWiNFO active")
                            : UiText(L"HWiNFO no detectado",
                                     L"HWiNFO not detected"),
                        statusArea, DT_SINGLELINE | DT_VCENTER | DT_RIGHT,
                        secondary);
                }
            }
            if (card == &cards[3] && !card->folded && !allFolded &&
                Mode(*card) == Density::full && skin == Skin::custom) {
                const wchar_t* names[]{L"CPU", L"RAM", L"GPU"};
                std::wstring titles[]{names[0], names[1], names[2]};
                const auto provider = temperatureProvider.load();
                if (provider != TemperatureProvider::off) {
                    titles[0] += L" · " + TemperatureText(temperatures.cpu);
                    titles[1] += L" · " + TemperatureText(temperatures.ram);
                    titles[2] += L" · " + TemperatureText(temperatures.gpu);
                }
                const RECT statusArea{234, 4, 419, 35};
                if (!SideLayout() && networkView != NetworkView::integrated &&
                    provider == TemperatureProvider::automatic &&
                    PaintTouches(logical, statusArea)) {
                    DrawOverlayCaption(
                        dc,
                        temperatures.hwinfoDetected
                            ? UiText(L"HWiNFO activo", L"HWiNFO active")
                            : UiText(L"HWiNFO no detectado",
                                     L"HWiNFO not detected"),
                        statusArea, DT_SINGLELINE | DT_VCENTER | DT_RIGHT,
                        secondary);
                }
                const COLORREF colors[]{sectionColors[3], ramAccent, gpuAccent};
                if (PaintTouches(logical, gaugeArea)) {
                    for (int i = 0; i < 3; i++)
                        DrawGauge(dc, 86 + 172 * i, 108, titles[i].c_str(),
                                  gaugeValues[i],
                                  motion ? gaugeMotion[i] : gaugeValues[i],
                                  colors[i]);
                }
                const bool showBoard = provider != TemperatureProvider::off;
                if (showBoard) {
                    RECT boardArea{15, 191, bounds.right - 15, 211};
                    if (PaintTouches(logical, boardArea)) {
                        const auto detail =
                            UiText(L"Placa · ", L"Motherboard · ") +
                            TemperatureText(temperatures.motherboard);
                        DrawOverlayCaption(
                            dc, detail.c_str(), boardArea,
                            DT_CENTER | DT_SINGLELINE | DT_VCENTER, secondary);
                    }
                }
                const int offset = showBoard ? 22 : 0;
                const RECT processArea{0, 196 + offset, performanceWidth,
                                       345 + offset};
                if (showProcesses && PaintTouches(logical, processArea)) {
                    POINT previous{};
                    OffsetWindowOrgEx(dc, 0, -offset, &previous);
                    DrawProcesses(dc);
                    SetWindowOrgEx(dc, previous.x, previous.y, nullptr);
                }
            }
            if (card == &cards[1] && !card->folded && !allFolded &&
                HasMixer(Mode(*card)) && PaintTouches(logical, mixerFrameArea)) {
                auto pen = CreatePen(PS_SOLID, 1, textOnly ? sectionColors[1] :
                                    Tint(background, sectionColors[1], 65));
                if (pen) {
                    const auto oldPen = SelectObject(dc, pen);
                    const auto oldBrush = SelectObject(dc, GetStockObject(NULL_BRUSH));
                    PaintShape(dc, mixerFrameArea, 12);
                    SelectObject(dc, oldBrush);
                    SelectObject(dc, oldPen);
                    DeleteObject(pen);
                }
            }
            if (card == &cards[1] && !card->folded && !allFolded && showWave &&
                audioBottom == AudioBottom::waveform &&
                PaintTouches(logical, waveArea))
                DrawAudioWave(dc);
            if (card == &cards[4] && !card->folded && !allFolded &&
                NetworkAsCard()) {
                const RECT networkArea{0, 39, bounds.right, bounds.bottom};
                if (PaintTouches(logical, networkArea)) {
                    if (Mode(*card) == Density::full) DrawNetwork(dc, bounds);
                    else DrawDensityNetwork(dc, bounds, Mode(*card));
                }
            }
            if (card == &cards[2] && !card->folded && !allFolded &&
                PaintTouches(logical, binStatusArea)) {
                const bool flash =
                    binFlashUntil && GetTickCount64() < binFlashUntil;
                if (!textOnly)
                    FillRounded(
                        dc, binStatusArea, 14,
                        Tint(background, sectionColors[2], flash ? 30 : 10));
                auto oldFont = SelectObject(dc, font);
                SetBkMode(dc, TRANSPARENT);
                SetTextColor(dc, flash ? accent : textColor);
                wchar_t message[128]{};
                GetWindowTextW(card->label, message, ARRAYSIZE(message));
                RECT label{23, binStatusArea.top, binStatusArea.right - 11, binStatusArea.bottom};
                PaintText(dc,
                          flash ? UiText(L"✓  Papelera vacía",
                                         L"✓  Recycle Bin empty")
                                : message,
                          -1, &label, DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
                SelectObject(dc, oldFont);
            }
            if (savedDc)
                RestoreDC(dc, savedDc);
            if (bitmap) {
                const auto& r = paint.rcPaint;
                BitBlt(target, r.left, r.top, r.right - r.left,
                       r.bottom - r.top, buffer, r.left, r.top, SRCCOPY);
                SelectObject(buffer, oldBitmap);
                DeleteObject(bitmap);
            }
            if (buffer)
                DeleteDC(buffer);
            EndPaint(hwnd, &paint);
            return 0;
        }
        case WM_MEASUREITEM:
            if (wp == 20 || wp == 27) {
                reinterpret_cast<MEASUREITEMSTRUCT*>(lp)->itemHeight = 27;
                return TRUE;
            }
            if (wp == 10) {
                reinterpret_cast<MEASUREITEMSTRUCT*>(lp)->itemHeight =
                    DriveRowHeight();
                return TRUE;
            }
            break;
        case WM_DRAWITEM: {
            const auto& item = *reinterpret_cast<DRAWITEMSTRUCT*>(lp);
            if (item.CtlID == 60) {
                DrawCompactItem(item, DrawNetworkIndicator);
                return TRUE;
            }
            if (item.CtlType == ODT_BUTTON) {
                DrawCompactItem(item, DrawButton);
                return TRUE;
            }
            if (item.CtlType == ODT_STATIC) {
                DrawCompactItem(item, DrawLabel);
                return TRUE;
            }
            if (wp == 20 || wp == 27) {
                DrawCompactItem(item, DrawAudioRow);
                return TRUE;
            }
            if (wp == 10) {
                if (widthScale == 100 && heightScale == 100 && panelDpi == 96)
                    DrawDrive(item);
                else
                    DrawCompactItem(item, RenderDrive);
                return TRUE;
            }
            break;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_NOTIFY: {
            auto header = reinterpret_cast<NMHDR*>(lp);
            if ((header->hwndFrom == card->slider ||
                 header->hwndFrom == card->sessionSlider ||
                 header->hwndFrom == GetDlgItem(hwnd, 34)) &&
                header->code == NM_CUSTOMDRAW) {
                auto draw = reinterpret_cast<NMCUSTOMDRAW*>(lp);
                if (draw->dwDrawStage == CDDS_PREPAINT) {
                    RECT area{};
                    GetClientRect(header->hwndFrom, &area);
                    FillRect(draw->hdc, &area, brush);
                    int left = area.left + 9, right = area.right - 9,
                        mid = (area.top + area.bottom) / 2;
                    auto pos = SendMessageW(header->hwndFrom, TBM_GETPOS, 0, 0);
                    const int thumb =
                        left + (right - left) * static_cast<int>(pos) / 100;
                    FillRounded(draw->hdc, {left, mid - 3, right, mid + 3}, 6,
                                Tint(background, textColor, 25));
                    FillRounded(draw->hdc, {left, mid - 3, thumb, mid + 3}, 6,
                                accent);
                    FillRounded(
                        draw->hdc, {thumb - 6, mid - 6, thumb + 6, mid + 6}, 12,
                        IsWindowEnabled(header->hwndFrom) ? accent : secondary);
                    return CDRF_SKIPDEFAULT;
                }
            }
            break;
        }
        case WM_CTLCOLORSTATIC:
        case WM_CTLCOLORLISTBOX: {
            auto dc = reinterpret_cast<HDC>(wp);
            SetTextColor(dc, message == WM_CTLCOLORSTATIC ? accent : textColor);
            const bool popup = message == WM_CTLCOLORLISTBOX &&
                               card == &cards[1] &&
                               reinterpret_cast<HWND>(lp) != card->sessions;
            SetBkMode(dc, TRANSPARENT);
            SetBkColor(dc, popup ? background : transparentPixel);
            return reinterpret_cast<LRESULT>(popup ? solidBrush : brush);
        }
        case WM_MOUSEWHEEL:
            if (ScrollableLayout()) { ScrollSide(-MulDiv(static_cast<short>(HIWORD(wp)),96,WHEEL_DELTA)); return 0; }
            break;
        case WM_LBUTTONDOWN:
            if (draggable && !SideLayout() && HIWORD(lp) < ScaleY(39)) {
                ReleaseCapture();
                SendMessageW(panelHost, WM_NCLBUTTONDOWN, HTCAPTION, 0);
            }
            return 0;
        case WM_COMMAND: {
            int id = LOWORD(wp), notification = HIWORD(wp);
            if (id == 2 && !allFolded) {
                card->folded = !card->folded;
                Save(*card, L"Fold", card->folded);
                ApplyLayout();
            }
            if (id == 3) {
                allFolded = !allFolded;
                Wh_SetIntValue(L"GlobalFold", allFolded);
                ApplyLayout();
            }
            if (id == 4)
                Menu(*card);
            if (id >= 50 && id <= 52 && resizable)
                SetResizeControl(id);
            if (id == 20 && notification == CBN_SELENDOK)
                SwitchOutput(*card);
            if (id == 22)
                ChangeVolume(*card, true);
            if (id == 24)
                ChangeSession(*card, true);
            if (id == previousMediaId)
                QueueMediaCommand(MediaCommand::previous);
            if (id == playMediaId)
                QueueMediaCommand(MediaCommand::toggle);
            if (id == nextMediaId)
                QueueMediaCommand(MediaCommand::next);
            if (id == 25)
                Open(hwnd, L"ms-settings:apps-volume");
            if (id == 29)
                SelectStereoMix(*card);
            if (id == 33) {
                auto result =
                    ShellExecuteW(hwnd, L"open", L"control.exe",
                                  L"mmsys.cpl,,1", nullptr, SW_SHOWNORMAL);
                if (reinterpret_cast<INT_PTR>(result) <= 32)
                    MessageBoxW(
                        hwnd,
                        UiText(L"No se pudo abrir la pestaña Grabación de "
                               L"Windows.",
                               L"Could not open the Windows Recording tab."),
                        L"Audio", MB_OK | MB_ICONWARNING);
            }
            if (id == 60 && networkView == NetworkView::integrated)
                ToggleNetworkDetails(GetDlgItem(hwnd, 60));
            if (id == 41 && skin != Skin::custom) {
                dashboardProcesses = !dashboardProcesses;
                if (SideLayout()) ApplyLayout();
                SetWindowTextW(
                    GetDlgItem(hwnd, 41),
                    dashboardProcesses
                        ? UiText(L"Ver sensores", L"Show sensors")
                        : UiText(L"Ver procesos", L"Show processes"));
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            if (id == 31)
                Open(hwnd, L"shell:RecycleBinFolder");
            if (id == 32 &&
                MessageBoxW(hwnd,
                            UiText(L"¿Vaciar la papelera de todas las "
                                   L"unidades? Esta acción es permanente.",
                                   L"Empty the Recycle Bin on all drives? This "
                                   L"action is permanent."),
                            UiText(L"Vaciar papelera", L"Empty Recycle Bin"),
                            MB_YESNO | MB_DEFBUTTON2 | MB_ICONWARNING) ==
                    IDYES) {
                if (FAILED(SHEmptyRecycleBinW(
                        hwnd, nullptr,
                        SHERB_NOCONFIRMATION | (binSound ? 0 : SHERB_NOSOUND))))
                    MessageBoxW(
                        hwnd,
                        UiText(L"No se pudo vaciar la papelera por completo.",
                               L"Could not completely empty the Recycle Bin."),
                        UiText(L"Papelera", L"Recycle Bin"),
                        MB_OK | MB_ICONWARNING);
                else if (binAnimation) {
                    binFlashUntil = GetTickCount64() + 1700;
                    InvalidateCard(hwnd, binStatusArea);
                }
                RefreshBin(*card);
            }
            return 0;
        }
        case WM_HSCROLL: {
            const auto slider = GetDlgItem(hwnd, 34);
            if (slider && reinterpret_cast<HWND>(lp) == slider &&
                IsWindowEnabled(slider)) {
                if (auto mix =
                        AudioInterface<IAudioEndpointVolume>(stereoMixId)) {
                    mix->SetMasterVolumeLevelScalar(
                        SendMessageW(slider, TBM_GETPOS, 0, 0) / 100.0f,
                        nullptr);
                    mix->Release();
                }
            }
            if (card->slider && reinterpret_cast<HWND>(lp) == card->slider)
                ChangeVolume(*card, false);
            if (card->sessionSlider &&
                reinterpret_cast<HWND>(lp) == card->sessionSlider)
                ChangeSession(*card, false);
            return 0;
        }
        case WM_CLOSE:
            return 0;
    }
    return DefWindowProcW(hwnd, message, wp, lp);
}

LRESULT CALLBACK MixerListProc(HWND list, UINT message, WPARAM wp, LPARAM lp,
                                UINT_PTR id, DWORD_PTR) {
    if (message == WM_MOUSEWHEEL) {
        if (ScrollableLayout() && panelHost)
            SendMessageW(panelHost, message, wp, lp);
        return 0;
    }
    if (message == WM_VSCROLL) return 0;
    if (message == WM_NCDESTROY)
        RemoveWindowSubclass(list, MixerListProc, id);
    return DefSubclassProc(list, message, wp, lp);
}

void BuildCard(Card& card, int index, HINSTANCE module) {
    const int width = index == 0 || index == 3 ? driveWidth : audioWidth;
    card.folded = Load(card, L"Fold", 0);
    card.window = CreateWindowExW(
        0, windowClass, card.name, WS_CHILD | WS_CLIPCHILDREN, 0, 0, width,
        card.height, panelHost, nullptr, module, &card);
    if (!card.window)
        return;
    Control(card, L"STATIC", card.name, 0, 12, 10, 170, 22, 1);
    Control(card, L"BUTTON", L"−", 0, index == 0 ? width - 186 : width - 92, 5,
            30, 27, 2);
    if (index == 0)
        Control(card, L"BUTTON", UiText(L"Plegar todo", L"Collapse all"), 0,
                width - 152, 5, 92, 27, 3);
    Control(card, L"BUTTON", L"⋯", 0, width - 56, 5, 44, 27, 4);
    if (index == 0) {
        Control(card, L"BUTTON", L"↔", WS_TABSTOP, width - 280, 5, 27, 27, 50);
        Control(card, L"BUTTON", L"↕", WS_TABSTOP, width - 250, 5, 27, 27, 51);
        Control(card, L"BUTTON", L"↺", WS_TABSTOP, width - 220, 5, 27, 27, 52);
        card.list = Control(card, L"LISTBOX", L"",
                            LBS_NOTIFY | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS |
                                LBS_NOINTEGRALHEIGHT | WS_VSCROLL,
                            12, 43, width - 24, card.height - 50, 10);
        if (card.list)
            SetWindowSubclass(card.list, DriveListProc, 1, 0);
    }
    if (index == 1) {
        card.list = Control(
            card, L"COMBOBOX", L"",
            CBS_DROPDOWNLIST | CBS_OWNERDRAWFIXED | CBS_HASSTRINGS | WS_VSCROLL,
            12, 46, 356, 230, 20);
        card.label = Control(card, L"STATIC", L"", 0, 12, 82, 226, 25, 21);
        card.slider = Control(card, TRACKBAR_CLASSW, L"", TBS_NOTICKS, 12, 108,
                              235, 34, 26);
        card.mute = Control(card, L"BUTTON", UiText(L"Silenciar", L"Mute"), 0,
                            252, 110, 116, 29, 22);
        Control(card, L"STATIC", L"Lo que se oye", 0, 12, 143, 356, 22, 35);
        auto mix = Control(card, TRACKBAR_CLASSW, L"", TBS_NOTICKS | WS_TABSTOP,
                           12, 166, 356, 26, 34);
        SendMessageW(mix, TBM_SETRANGE, FALSE, MAKELPARAM(0, 100));
        Control(
            card, L"STATIC",
            UiText(L"Mezclador de la salida activa", L"Active output mixer"), 0,
            12, 202, 356, 22, 23);
        card.sessions =
            Control(card, L"LISTBOX", L"",
                    LBS_NOTIFY | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS |
                        LBS_NOINTEGRALHEIGHT,
                    12, 229, 356, minimumMixerRows * mixerRowHeight + 4, 27);
        if (card.sessions)
            SetWindowSubclass(card.sessions, MixerListProc, 1, 0);
        Control(card, L"STATIC",
                UiText(L"Sin reproducción activa", L"Nothing playing"), 0, 12,
                307, 356, 41, mediaTitleId);
        Control(card, L"BUTTON", UiText(L"Anterior", L"Previous"),
                WS_TABSTOP | WS_DISABLED, 12, 350, 115, 30, previousMediaId);
        Control(card, L"BUTTON", UiText(L"Reproducir", L"Play"),
                WS_TABSTOP | WS_DISABLED, 132, 350, 115, 30, playMediaId);
        Control(card, L"BUTTON", UiText(L"Siguiente", L"Next"),
                WS_TABSTOP | WS_DISABLED, 252, 350, 116, 30, nextMediaId);
        card.sessionSlider = Control(card, TRACKBAR_CLASSW, L"", TBS_NOTICKS,
                                     12, 343, 235, 34, 28);
        card.sessionMute =
            Control(card, L"BUTTON", UiText(L"Silenciar app", L"Mute app"), 0,
                    252, 345, 116, 29, 24);
        Control(card, L"BUTTON",
                UiText(L"Enrutamiento por aplicación en Windows",
                       L"Windows per-app audio routing"),
                0, 12, 383, 356, 31, 25);
        Control(card, L"BUTTON", UiText(L"Mezcla estéreo", L"Stereo Mix"), 0,
                12, 422, 356, 35, 29);
        Control(card, L"BUTTON",
                UiText(L"Configurar reproducción de la mezcla ↗",
                       L"Set up Stereo Mix playback ↗"),
                0, 12, 465, 356, 35, 33);
        SendMessageW(card.slider, TBM_SETRANGE, FALSE, MAKELPARAM(0, 100));
        SendMessageW(card.sessionSlider, TBM_SETRANGE, FALSE,
                     MAKELPARAM(0, 100));
    }
    if (index == 3) {
        Control(card, L"BUTTON", UiText(L"Ver procesos", L"Show processes"),
                WS_TABSTOP, 250, 5, 142, 27, 41);
        Control(card, L"BUTTON", UiText(L"Red", L"Network"), WS_TABSTOP, 234, 5,
                166, 27, 60);
    }
    if (index == 2) {
        card.label = Control(card, L"STATIC", L"", 0, 12, 53, 356, 25, 30);
        ShowWindow(card.label, SW_HIDE);
        Control(card, L"BUTTON", UiText(L"Abrir papelera", L"Open Recycle Bin"),
                0, 12, 92, 173, 35, 31);
        Control(card, L"BUTTON",
                UiText(L"Vaciar papelera", L"Empty Recycle Bin"), 0, 195, 92,
                173, 35, 32);
    }
}

void Refresh() {
    if (allFolded)
        return;
    if (networkView != NetworkView::hidden)
        RefreshNetwork(cards[4]);
    {
        std::lock_guard lock(temperatureMutex);
        temperatures = measuredTemperatures;
    }
    for (size_t i = 0; i < ARRAYSIZE(cards); i++) {
        auto& card = cards[i];
        if (!card.window || card.folded)
            continue;
        switch (i) {
            case 0:
                RefreshDrives(card);
                break;
            case 1:
                RefreshAudio(card);
                break;
            case 2:
                RefreshBin(card);
                break;
            case 3:
                RefreshPerformance(card);
                break;
        }
    }
}

LRESULT CALLBACK StartupProc(HWND hwnd, UINT message, WPARAM wp, LPARAM lp) {
    if (message == WM_NCHITTEST)
        return HTTRANSPARENT;
    if (message == WM_ERASEBKGND)
        return 1;
    if (message == WM_PAINT) {
        PAINTSTRUCT paint{};
        const auto target = BeginPaint(hwnd, &paint);
        RECT rect{};
        GetClientRect(hwnd, &rect);
        auto buffer = CreateCompatibleDC(target);
        auto bitmap =
            buffer ? CreateCompatibleBitmap(target, rect.right, rect.bottom)
                   : nullptr;
        auto oldBitmap = bitmap ? SelectObject(buffer, bitmap) : nullptr;
        auto dc = bitmap ? buffer : target;
        FillRect(dc, &rect, solidBrush);
        auto border = CreateSolidBrush(accent);
        FrameRect(dc, &rect, border);
        DeleteObject(border);
        if (rect.right >= 94 && rect.bottom >= 94) {
            SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc, textColor);
            auto oldFont = SelectObject(dc, font);
            RECT label{0, rect.bottom / 2 - 14, rect.right,
                       rect.bottom / 2 + 12};
            PaintText(dc, UiText(L"Cargando…", L"Loading…"), -1, &label,
                      DT_CENTER | DT_SINGLELINE | DT_VCENTER);
            const int trackWidth =
                std::max(0, static_cast<int>(rect.right) - 38);
            const int x = (rect.right - trackWidth) / 2;
            const int y = rect.bottom / 2 + 19;
            FillRounded(dc, {x, y, x + trackWidth, y + 3}, 3,
                        Tint(background, accent, 28));
            const int width = std::max(
                1, trackWidth * std::clamp(startupPhase, 0, 100) / 100);
            FillRounded(dc, {x, y, x + width, y + 3}, 3, accent);
            SelectObject(dc, oldFont);
        }
        if (bitmap) {
            BitBlt(target, 0, 0, rect.right, rect.bottom, buffer, 0, 0,
                   SRCCOPY);
            SelectObject(buffer, oldBitmap);
            DeleteObject(bitmap);
        }
        if (buffer)
            DeleteDC(buffer);
        EndPaint(hwnd, &paint);
        return 0;
    }
    return DefWindowProcW(hwnd, message, wp, lp);
}

void FinishStartup() {
    deferPanelShow = false;
    if (startupWindow) {
        DestroyWindow(startupWindow);
        startupWindow = nullptr;
    }
    if (panelHost) {
        ShowWindow(panelHost, SW_SHOWNOACTIVATE);
        UpdateBackdrop();
    }
}

void AnimateStartup() {
    if (!startupWindow)
        return;
    const auto elapsed = GetTickCount64() - animationStart;
    constexpr double intro = 220, hold = 230, travel = 440;
    if (elapsed >= intro + hold + travel) {
        FinishStartup();
        return;
    }
    RECT destination{};
    GetWindowRect(panelHost, &destination);
    const auto centerX = (startupArea.left + startupArea.right) / 2.0;
    const auto centerY = (startupArea.top + startupArea.bottom) / 2.0;
    const double opening = std::clamp(elapsed / intro, 0.0, 1.0);
    const double move = std::clamp((elapsed - intro - hold) / travel, 0.0, 1.0);
    const double openingEase = 1 - std::pow(1 - opening, 3);
    const double moveEase = move * move * (3 - 2 * move);
    const int size = static_cast<int>(24 + openingEase * 126 - moveEase * 100);
    const auto targetX =
        destination.left +
        std::min<long>(70, (destination.right - destination.left) / 2);
    const auto targetY =
        destination.top +
        std::min<long>(25, (destination.bottom - destination.top) / 2);
    const int x =
        static_cast<int>(centerX + (targetX - centerX) * moveEase - size / 2.0);
    const int y =
        static_cast<int>(centerY + (targetY - centerY) * moveEase - size / 2.0);
    startupPhase =
        static_cast<int>(std::min(100.0, elapsed * 100.0 / (intro + hold)));
    SetWindowPos(startupWindow, HWND_TOPMOST, x, y, size, size,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    SetLayeredWindowAttributes(
        startupWindow, 0, static_cast<BYTE>(255 - moveEase * 185), LWA_ALPHA);
    InvalidateRect(startupWindow, nullptr, FALSE);
}

bool BeginStartup(HINSTANCE module) {
    MONITORINFO info{sizeof(info)};
    if (!GetMonitorInfoW(MonitorFromWindow(panelHost, MONITOR_DEFAULTTONEAREST),
                         &info))
        return false;
    startupArea = info.rcWork;
    startupWindow = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        startupClass, L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, module,
        nullptr);
    if (!startupWindow)
        return false;
    animationStart = GetTickCount64();
    AnimateStartup();
    return true;
}
DWORD WINAPI Run(void*) {
    const auto user32 = GetModuleHandleW(L"user32.dll");
    using SetThreadDpiContext = DPI_AWARENESS_CONTEXT(WINAPI*)(
        DPI_AWARENESS_CONTEXT);
    const auto setThreadDpiContext = reinterpret_cast<SetThreadDpiContext>(
        GetProcAddress(user32, "SetThreadDpiAwarenessContext"));
    if (setThreadDpiContext)
        setThreadDpiContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    using WindowDpi = UINT(WINAPI*)(HWND);
    const auto windowDpi = reinterpret_cast<WindowDpi>(
        GetProcAddress(user32, "GetDpiForWindow"));
    const auto shcore = LoadLibraryExW(L"shcore.dll", nullptr,
                                       LOAD_LIBRARY_SEARCH_SYSTEM32);
    using MonitorScale = HRESULT(WINAPI*)(HMONITOR, DEVICE_SCALE_FACTOR*);
    const auto monitorScale = shcore ? reinterpret_cast<MonitorScale>(
        GetProcAddress(shcore, "GetScaleFactorForMonitor")) : nullptr;
    const auto readPanelDpi = [&]() {
        DEVICE_SCALE_FACTOR scale{};
        if (monitorScale &&
            SUCCEEDED(monitorScale(
                MonitorFromWindow(panelHost, MONITOR_DEFAULTTONEAREST),
                &scale)) &&
            static_cast<int>(scale) >= 100) {
            return MulDiv(static_cast<int>(scale), 96, 100);
        }
        return windowDpi ? std::max(96, static_cast<int>(windowDpi(panelHost)))
                         : 96;
    };
    cards[0].name = UiText(L"Discos", L"Drives");
    cards[2].name = UiText(L"Papelera", L"Recycle Bin");
    cards[3].name = UiText(L"Rendimiento", L"Performance");
    cards[4].name = UiText(L"Red", L"Network");
    MSG message{};
    PeekMessageW(&message, nullptr, 0, 0, PM_NOREMOVE);
    const bool com =
        SUCCEEDED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED));
    if (com)
        CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                         __uuidof(IMMDeviceEnumerator),
                         reinterpret_cast<void**>(&audio));
    if (com)
        CoCreateInstance(CLSID_NetworkListManager, nullptr, CLSCTX_ALL,
                         IID_INetworkListManager,
                         reinterpret_cast<void**>(&networkManager));
    INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_BAR_CLASSES};
    InitCommonControlsEx(&controls);
    font = CreateFontW(-18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                       DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY, 0,
                       L"Segoe UI");
    gaugeFont = CreateFontW(-27, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                            DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY, 0,
                            L"Segoe UI");
    symbolFont = CreateFontW(-17, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                             DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY, 0,
                             L"Segoe MDL2 Assets");
    overlayFont = CreateFontW(-18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                              DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY, 0,
                              L"Segoe UI");
    overlayGaugeFont = CreateFontW(-27, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE,
                                   FALSE, DEFAULT_CHARSET, 0, 0,
                                   ANTIALIASED_QUALITY, 0, L"Segoe UI");
    captionFont = CreateFontW(-18, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                              DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY, 0,
                              L"Segoe UI");
    UpdateColors();
    temperatureStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (temperatureStop)
        temperatureThread =
            CreateThread(nullptr, 0, MeasureTemperatures, nullptr, 0, nullptr);
    HINSTANCE module{};
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&WindowProc), &module);
    WNDCLASSW cls{};
    cls.hInstance = module;
    cls.lpfnWndProc = WindowProc;
    cls.lpszClassName = windowClass;
    cls.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    WNDCLASSW frame = cls;
    frame.lpfnWndProc = PanelHostProc;
    frame.lpszClassName = hostClass;
    const bool hostRegistered = RegisterClassW(&frame) != 0;
    const bool cardsRegistered = hostRegistered && RegisterClassW(&cls) != 0;
    WNDCLASSW backdrop = frame;
    backdrop.lpfnWndProc = BackdropProc;
    backdrop.lpszClassName = backdropClass;
    const bool backdropRegistered =
        cardsRegistered && RegisterClassW(&backdrop) != 0;
    WNDCLASSW loading = frame;
    loading.lpfnWndProc = StartupProc;
    loading.lpszClassName = startupClass;
    const bool startupRegistered =
        cardsRegistered && RegisterClassW(&loading) != 0;
    WNDCLASSW networkFrame = frame;
    networkFrame.lpfnWndProc = NetworkDetailsProc;
    networkFrame.lpszClassName = networkDetailsClass;
    networkDetailsRegistered =
        cardsRegistered && RegisterClassW(&networkFrame) != 0;
    POINT pointer{};
    GetCursorPos(&pointer);
    if (cardsRegistered)
        panelHost =
            CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW, hostClass,
                            UiText(L"Panel de control del escritorio",
                                   L"Desktop Control Center"),
                            WS_POPUP | WS_CLIPCHILDREN, pointer.x, pointer.y, 0,
                            0, nullptr, nullptr, module, nullptr);
    if (panelHost) {
        if (backdropRegistered)
            panelBackdrop = CreateWindowExW(
                WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE |
                    WS_EX_TOOLWINDOW,
                backdropClass, L"", WS_POPUP, pointer.x, pointer.y, 0, 0,
                nullptr, nullptr, module, nullptr);
        if (panelBackdrop)
            SetLayeredWindowAttributes(panelBackdrop, 0, 0, LWA_ALPHA);
        SetLayeredWindowAttributes(panelHost, transparentPixel, 255,
                                   LWA_COLORKEY);
        for (int i = 0; i < static_cast<int>(ARRAYSIZE(cards)); i++)
            BuildCard(cards[i], i, module);
        panelDpi = readPanelDpi();
        RefreshPanelControlFont();
        allFolded = Wh_GetIntValue(L"GlobalFold", 0);
        extraWidth = std::clamp(Wh_GetIntValue(L"PanelExtraWidth", 0),
                                minWidthAdjustment, 480);
        extraHeight = std::clamp(Wh_GetIntValue(L"PanelExtraHeight", 0),
                                 minHeightAdjustment, 0);
        mediaStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        mediaWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        if (mediaStop && mediaWake)
            mediaThread =
                CreateThread(nullptr, 0, RunMedia, nullptr, 0, nullptr);
        deferPanelShow = playStartupAnimation && startupRegistered;
        ApplyLayout();
        wchar_t storedMonitor[CCHDEVICENAME]{};
        Wh_GetStringValue(L"PanelMonitor", storedMonitor,
                          ARRAYSIZE(storedMonitor));
        if (!storedMonitor[0])
            RememberPanelPlacement();
        UINT_PTR startupTimer = 0;
        if (PdhOpenQueryW(nullptr, 0, &gpuQuery) == ERROR_SUCCESS)
            PdhAddEnglishCounterW(gpuQuery,
                                  L"\\GPU Engine(*)\\Utilization Percentage", 0,
                                  &gpuCounter);
        UINT_PTR timer = SetTimer(nullptr, 0, 900, nullptr);
        UINT_PTR animateTimer = SetTimer(nullptr, 0, 33, nullptr);
        Refresh();
        if (startupSound && !PlayEvent(L"SystemStart"))
            PlayEvent(L"SystemDefault");
        if (deferPanelShow) {
            if (BeginStartup(module))
                startupTimer = SetTimer(nullptr, 0, 16, nullptr);
            if (!startupTimer)
                FinishStartup();
        }
        while (!stopping && GetMessageW(&message, nullptr, 0, 0) > 0) {
            if (message.message == WM_TIMER && !message.hwnd &&
                message.wParam == timer) {
                const int dpi = readPanelDpi();
                if (dpi != panelDpi) {
                    panelDpi = dpi;
                    SendMessageW(panelHost, refreshPanelDpi, 0, 0);
                }
                Refresh();
            } else if (message.message == WM_TIMER && !message.hwnd &&
                     message.wParam == animateTimer)
                AnimatePanel();
            else if (message.message == WM_TIMER && !message.hwnd &&
                     startupTimer && message.wParam == startupTimer) {
                AnimateStartup();
                if (!startupWindow) {
                    KillTimer(nullptr, startupTimer);
                    startupTimer = 0;
                }
            } else if (message.message == updateColors && !message.hwnd)
                UpdateColors();
            else if (message.message == mediaUpdated && !message.hwnd)
                UpdateMediaControls();
            else {
                TranslateMessage(&message);
                DispatchMessageW(&message);
            }
        }
        if (mediaStop)
            SetEvent(mediaStop);
        if (mediaThread) {
            WaitForSingleObject(mediaThread, INFINITE);
            CloseHandle(mediaThread);
            mediaThread = nullptr;
        }
        if (mediaStop)
            CloseHandle(mediaStop);
        if (mediaWake)
            CloseHandle(mediaWake);
        mediaStop = mediaWake = nullptr;
        if (startupTimer)
            KillTimer(nullptr, startupTimer);
        if (startupWindow)
            DestroyWindow(startupWindow);
        startupWindow = nullptr;
        if (timer)
            KillTimer(nullptr, timer);
        if (animateTimer)
            KillTimer(nullptr, animateTimer);
        if (gpuQuery)
            PdhCloseQuery(gpuQuery);
        for (auto& card : cards)
            if (card.window)
                DestroyWindow(card.window);
        if (panelBackdrop)
            DestroyWindow(panelBackdrop);
        panelBackdrop = nullptr;
        if (networkDetails)
            DestroyWindow(networkDetails);
        networkDetails = nullptr;
        DestroyWindow(panelHost);
        panelHost = nullptr;
    }
    if (networkDetailsRegistered)
        UnregisterClassW(networkDetailsClass, module);
    if (startupRegistered)
        UnregisterClassW(startupClass, module);
    if (backdropRegistered)
        UnregisterClassW(backdropClass, module);
    if (cardsRegistered)
        UnregisterClassW(windowClass, module);
    if (hostRegistered)
        UnregisterClassW(hostClass, module);
    if (temperatureStop)
        SetEvent(temperatureStop);
    if (temperatureThread) {
        WaitForSingleObject(temperatureThread, INFINITE);
        CloseHandle(temperatureThread);
        temperatureThread = nullptr;
    }
    if (temperatureStop) {
        CloseHandle(temperatureStop);
        temperatureStop = nullptr;
    }
    StopLoopback();
    ClearPixelFonts();
    if (waveMeter)
        waveMeter->Release();
    if (networkManager)
        networkManager->Release();
    if (audio)
        audio->Release();
    if (controlFont)
        DeleteObject(controlFont);
    if (captionFont)
        DeleteObject(captionFont);
    if (overlayFont)
        DeleteObject(overlayFont);
    if (overlayGaugeFont)
        DeleteObject(overlayGaugeFont);
    if (gaugeFont)
        DeleteObject(gaugeFont);
    if (symbolFont)
        DeleteObject(symbolFont);
    if (font)
        DeleteObject(font);
    if (solidBrush)
        DeleteObject(solidBrush);
    if (brush)
        DeleteObject(brush);
    if (shcore)
        FreeLibrary(shcore);
    if (com)
        CoUninitialize();
    return 0;
}
BOOL WhTool_ModInit() {
    panelEnglish = ReadPanelLanguage();
    stopping = false;
    thread = CreateThread(nullptr, 0, Run, nullptr, 0, &threadId);
    return thread != nullptr;
}

#if __has_include(<windhawk_tool_mod.h>)
void WhTool_ModSettingsChanged(BOOL* reload) {
    *reload = ReadPanelLanguage() != panelEnglish;
    if (!*reload)
        PostThreadMessageW(threadId, updateColors, 0, 0);
}
#else
void WhTool_ModSettingsChanged() {
    PostThreadMessageW(threadId, updateColors, 0, 0);
}
#endif

void WhTool_ModUninit() {
    stopping = true;
    PostThreadMessageW(threadId, WM_QUIT, 0, 0);
    if (thread) {
        WaitForSingleObject(thread, INFINITE);
        CloseHandle(thread);
    }
}

#if __has_include(<windhawk_tool_mod.h>)
#include <windhawk_tool_mod.h>
#else
////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The mod will load and run in a dedicated windhawk.exe process.
//
// Paste the code below as part of the mod code, and use these callbacks:
// * WhTool_ModInit
// * WhTool_ModSettingsChanged
// * WhTool_ModUninit
//
// Currently, other callbacks are not supported.

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLine(), &argc);
    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return FALSE;
    }

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isExcluded = true;
            break;
        }
    }

    for (int i = 1; i < argc - 1; i++) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            isToolModProcess = true;
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) {
                isCurrentToolModProcess = true;
            }
            break;
        }
    }

    LocalFree(argv);

    if (isExcluded) {
        return FALSE;
    }

    if (isCurrentToolModProcess) {
        g_toolModProcessMutex =
            CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex) {
            Wh_Log(L"CreateMutex failed");
            ExitProcess(1);
        }

        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            Wh_Log(L"Tool mod already running (%s)", WH_MOD_ID);
            ExitProcess(1);
        }

        if (!WhTool_ModInit()) {
            ExitProcess(1);
        }

        IMAGE_DOS_HEADER* dosHeader =
            (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
        IMAGE_NT_HEADERS* ntHeaders =
            (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);

        DWORD entryPointRVA = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint = (BYTE*)dosHeader + entryPointRVA;

        Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);
        return TRUE;
    }

    if (isToolModProcess) {
        return FALSE;
    }

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_isToolModProcessLauncher) {
        return;
    }

    WCHAR currentProcessPath[MAX_PATH];
    switch (GetModuleFileName(nullptr, currentProcessPath,
                              ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }

    WCHAR
    commandLine[MAX_PATH + 2 +
                (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath,
               WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandle(L"kernel32.dll");
        if (!kernelModule) {
            Wh_Log(L"No kernelbase.dll/kernel32.dll");
            return;
        }
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
        LPSECURITY_ATTRIBUTES lpProcessAttributes,
        LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles,
        DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
        LPSTARTUPINFOW lpStartupInfo,
        LPPROCESS_INFORMATION lpProcessInformation,
        PHANDLE hRestrictedUserToken);
    CreateProcessInternalW_t pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule,
                                                 "CreateProcessInternalW");
    if (!pCreateProcessInternalW) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFO si{
        .cb = sizeof(STARTUPINFO),
        .dwFlags = STARTF_FORCEOFFFEEDBACK,
    };
    PROCESS_INFORMATION pi;
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine,
                                 nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                 nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}
#endif
