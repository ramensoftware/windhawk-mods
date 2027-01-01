// ==WindhawkMod==
// @id              panel-islands
// @name            Panel Islands
// @description Rounded native taskbar islands with adaptive colors and customizable appearance
// @description:de Abgerundete Taskleisten-Inseln mit adaptiven Farben und anpassbarem Design
// @description:es Islas redondeadas en la barra de tareas con colores adaptativos y apariencia configurable
// @description:fr Îlots arrondis de la barre des tâches aux couleurs adaptatives et à l’apparence personnalisable
// @description:pt-BR Ilhas arredondadas da barra de tarefas com cores adaptativas e aparência personalizável
// @description:ru Скруглённые островки стандартной панели задач с адаптивными цветами и настройками оформления
// @description:ja 色の自動調整と外観設定に対応した角丸タスクバーアイランド
// @description:ko 둥근 작업 표시줄 아일랜드와 자동 색상 조정 및 모양 설정
// @description:zh-CN 圆角任务栏岛，支持自适应配色和外观设置
// @description:zh-TW 圓角工作列島，支援自適應配色與外觀設定
// @version         0.2.7
// @author          Krucheld
// @github          https://github.com/Krucheld
// @homepage        https://github.com/Krucheld/Panel-Islands
// @include         explorer.exe
// @license         GPL-3.0
// @architecture    amd64
// @compilerOptions -lcomctl32 -lgdi32 -ldwmapi -lole32 -loleaut32 -lruntimeobject -lshlwapi -lshell32 -lpropsys -luuid
// ==/WindhawkMod==

// Panel Islands by Krucheld. AI-assisted development: Astra (OpenAI).
// Independent GPL-3.0 fork; no official affiliation. Original styling engine copyright m417z and contributors.
// Source: Windows 11 Taskbar Styler 1.11.2, official Windhawk collection,
// https://github.com/ramensoftware/windhawk-mods/blob/main/mods/windows-11-taskbar-styler.wh.cpp
// Verified installed source SHA256 E14AD0B91556C327DFAFDD893AE1C869274AA97D8D6F7D7D7E8C4DBA076D1240.
// Native DockLike theme from Windows 11 taskbar styling guide; copyright its contributors.
// Palette math adapted from Deen-0x, Top Taskbar Bleed 1.3.0,
// https://github.com/ramensoftware/windhawk-mods/blob/main/mods/top-taskbar-bleed.wh.cpp
// Upstream SHA256 B697EE8F36A02CE74E2BCBD73317F7974A332C0DCD5821CF04EACD94B592F97F.
// All local changes remain GPL-3.0.

// ==WindhawkModReadme==
/*
# Panel Islands

Native rounded islands for the Windows 11 taskbar, by **Krucheld**.  
[Project source, documentation and issue tracker](https://github.com/Krucheld/Panel-Islands)

## English

Panel Islands gives the existing app group and system tray separate rounded backgrounds. Native Start, Search, app buttons, badges, tray and clock remain in place. It also supports separate native groups when visible and an optional extension toward an identified BatteryHub widget. The island material follows the native light or dark taskbar theme without recoloring icons.

On the desktop, gaps are transparent by default; an optional gray backing is available. With a visible maximized app, the material between islands approximates colors from that window's lower background, ignoring a thin status-bar accent. An overlapping smaller window does not clear the background, and opening Start or Search keeps the current palette. Colors are cached for the same live window; fresh colors are sampled after a brief stabilization, with a 45-second default refresh.

### Screenshots

Actual native taskbar in a clean Windows 11 24H2 Sandbox (stock light theme and icons), version 0.2.6; the visual styling is unchanged in 0.2.7.

**Desktop – transparent gaps**

![Desktop taskbar islands](https://raw.githubusercontent.com/Krucheld/Panel-Islands/main/docs/screenshots/desktop.png)

**Dark maximized application**

![Dark application adaptive background](https://raw.githubusercontent.com/Krucheld/Panel-Islands/main/docs/screenshots/dark-application.png)

**Light maximized application**

![Light application adaptive background](https://raw.githubusercontent.com/Krucheld/Panel-Islands/main/docs/screenshots/light-application.png)

### Settings and compatibility

- Adaptive gradient, 30–120-second refresh, gradient and island opacity, and corner roundness.
- Transparent or gray desktop gaps, optional separated native groups, and optional tray extension toward a recognized nearby BatteryHub widget (0 disables it).
- Experimental app-icon hover scaling (off by default); turn it off if the native animations or other tweaks conflict.

Intended for bottom-horizontal Windows 11 x64 taskbars. Disable Windows 11 Taskbar Styler before enabling Panel Islands, because both use XAML diagnostics. Avoid other mods that continuously change the same taskbar styling. If you already installed the local source version of Panel Islands, disable it before enabling this catalog ID; never run two copies together. No forced Explorer restart. Unsupported native hosts, ambiguous fullscreen/auto-hide states or conflicting layouts may conservatively omit decoration. ARM64 and every monitor arrangement have not been verified.

**Related mods:** Windows 11 Taskbar Styler is a general XAML styling engine (DockLike supplies the underlying visual idea), and Floating Taskbar offers a configurable floating bar. Top Taskbar Bleed follows title-bar color. Dynamic Taskbar Transparency switches materials for shell states. Panel Islands focuses on a coordinated native app/tray island layout plus a separate, window-identity-aware background sampled from the lower client area.

### Privacy

Only sparse local RGB points are sampled in a bounded lower area of the visible maximized window. Other overlapping windows are excluded when detectable; known protected/ambiguous surfaces are skipped. Bounded per-live-window color caches exist in RAM only. No screenshots, application content, window titles or raw color history are stored, and the mod makes no network requests. Windows does not expose every form of content protection. This is a color approximation, not a blurred copy of app content.

## Русский

Panel Islands оформляет штатную панель задач Windows 11 отдельными закруглёнными островками приложений и системного трея. «Пуск», поиск, реальные значки, уведомления, индикаторы, часы и взаимодействие остаются штатными. При наличии места оформление применяется и к отдельным штатным группам; можно расширить островок трея к опознанному виджету BatteryHub. Материал соответствует светлой или тёмной теме панели без перекрашивания значков.

На рабочем столе промежутки прозрачны по умолчанию; при желании включается серый фон. Если видно развёрнутое приложение, фон между островками приближается к цвету его нижней области, а не узкой акцентной полосы. Маленькое окно поверх не отключает фон, «Пуск» и поиск сохраняют текущую палитру. Для того же окна цвет берётся из кэша; новый цвет определяется после короткой стабилизации, интервал обновления по умолчанию 45 секунд.

### Настройки и совместимость

- Адаптивный градиент, интервал обновления 30–120 секунд, непрозрачность фона и островков, скругление углов.
- Прозрачный или серый фон рабочего стола, отдельные видимые штатные группы, расширение трея к опознанному BatteryHub (0 отключает функцию).
- Экспериментальное увеличение значков приложений при наведении выключено по умолчанию. При конфликте со штатной анимацией или другим твиком отключите его.

Мод рассчитан на горизонтальную панель внизу Windows 11 x64. Перед включением отключите Windows 11 Taskbar Styler: оба используют диагностику XAML. Не используйте конкурирующие моды одного оформления. Если установлена локальная версия Panel Islands, отключите её перед включением версии с новым ID; не запускайте две копии одновременно. Мод не требует принудительного перезапуска Проводника. При неподдерживаемой геометрии или неоднозначном полноэкранном режиме часть оформления может безопасно пропускаться. ARM64 и все варианты мониторов не проверены.

**Похожие моды:** Windows 11 Taskbar Styler предназначен для произвольных стилей XAML (DockLike послужил основой оформления), Floating Taskbar — для настраиваемой плавающей панели. Top Taskbar Bleed ориентируется на цвет заголовка окна, Dynamic Taskbar Transparency меняет материалы для состояний оболочки. Panel Islands связывает раздельные штатные островки приложений и трея с динамическим фоном по нижней области конкретного окна.

### Конфиденциальность

Считываются лишь отдельные RGB-точки в ограниченной нижней области видимого развёрнутого окна. Определяемые перекрытия и известная защита содержимого исключаются из считывания. Ограниченный кэш цветов конкретных окон существует только в оперативной памяти. Мод не сохраняет снимки экрана, содержимое приложений, заголовки окон или историю цветов, не отправляет данные по сети. Windows не раскрывает все виды защиты контента. Это приближение цвета, а не размытая копия окна.

## Credits / Авторы

- **Krucheld** — primary author and maintainer / главный автор и сопровождающий.
- **Astra (OpenAI)** — AI-assisted development / помощь в разработке.
- The native styling engine is derived from [Windows 11 Taskbar Styler 1.11.2](https://windhawk.net/mods/windows-11-taskbar-styler) by m417z and contributors, including the DockLike theme.
- Palette math is adapted from [Top Taskbar Bleed 1.3.0](https://windhawk.net/mods/top-taskbar-bleed) by Deen-0x.

GPL-3.0. Original source notices and credits are retained. Independent project; no affiliation with or endorsement by Windhawk, Microsoft or OpenAI.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- AdaptiveGradient: true
  $name: "Adaptive gradient"
  $name:de: "Adaptiver Farbverlauf"
  $name:es: "Degradado adaptativo"
  $name:fr: "Dégradé adaptatif"
  $name:pt-BR: "Gradiente adaptativo"
  $name:ru: "Адаптивный градиент"
  $name:ja: "自動調整グラデーション"
  $name:ko: "적응형 그라데이션"
  $name:zh-CN: "自适应渐变"
  $name:zh-TW: "自適應漸層"
  $description: "Match the background to the lower edge of a maximized app."
  $description:de: "Passt den Hintergrund an die untere Kante maximierter Apps an."
  $description:es: "Adapta el fondo al borde inferior de una aplicación maximizada."
  $description:fr: "Adapte le fond au bord inférieur d’une application agrandie."
  $description:pt-BR: "Adapta o fundo à borda inferior de um aplicativo maximizado."
  $description:ru: "Подстраивает фон под цвет нижнего края развёрнутого приложения."
  $description:ja: "最大化されたアプリの下端の色に背景を合わせます。"
  $description:ko: "최대화된 앱의 하단 색상에 배경을 맞춥니다."
  $description:zh-CN: "根据最大化应用窗口的底部颜色调整背景。"
  $description:zh-TW: "根據最大化應用程式視窗的底部顏色調整背景。"
- DesktopAppearance: "transparent"
  $name: "Desktop taskbar background"
  $name:de: "Taskleistenhintergrund auf dem Desktop"
  $name:es: "Fondo de la barra de tareas en el escritorio"
  $name:fr: "Fond de la barre des tâches sur le bureau"
  $name:pt-BR: "Fundo da barra de tarefas na área de trabalho"
  $name:ru: "Фон панели на рабочем столе"
  $name:ja: "デスクトップのタスクバー背景"
  $name:ko: "바탕 화면의 작업 표시줄 배경"
  $name:zh-CN: "桌面任务栏背景"
  $name:zh-TW: "桌面工作列背景"
  $description: "Appearance between islands when no maximized app is visible."
  $description:de: "Darstellung der Lücken ohne sichtbare maximierte App."
  $description:es: "Apariencia entre islas cuando no hay aplicaciones maximizadas visibles."
  $description:fr: "Apparence entre les îlots lorsqu’aucune application agrandie n’est visible."
  $description:pt-BR: "Aparência entre ilhas quando nenhum aplicativo maximizado está visível."
  $description:ru: "Оформление пространства между островками, когда нет видимого развёрнутого приложения."
  $description:ja: "最大化されたアプリが見えていないときのアイランド間の背景です。"
  $description:ko: "최대화된 앱이 보이지 않을 때 아일랜드 사이의 배경입니다."
  $description:zh-CN: "没有可见的最大化应用时，设置岛屿之间的背景。"
  $description:zh-TW: "沒有可見的最大化應用程式時，設定島嶼之間的背景。"
  $options:
    - transparent: "Transparent"
    - gray: "Gray"
  $options:de:
    - transparent: "Transparent"
    - gray: "Grau"
  $options:es:
    - transparent: "Transparente"
    - gray: "Gris"
  $options:fr:
    - transparent: "Transparent"
    - gray: "Gris"
  $options:pt-BR:
    - transparent: "Transparente"
    - gray: "Cinza"
  $options:ru:
    - transparent: "Прозрачный"
    - gray: "Серый"
  $options:ja:
    - transparent: "透明"
    - gray: "グレー"
  $options:ko:
    - transparent: "투명"
    - gray: "회색"
  $options:zh-CN:
    - transparent: "透明"
    - gray: "灰色"
  $options:zh-TW:
    - transparent: "透明"
    - gray: "灰色"
- DesktopOpacity: 55
  $name: "Desktop gray background opacity (%)"
  $name:de: "Deckkraft des grauen Desktophintergrunds (%)"
  $name:es: "Opacidad del fondo gris del escritorio (%)"
  $name:fr: "Opacité du fond gris du bureau (%)"
  $name:pt-BR: "Opacidade do fundo cinza na área de trabalho (%)"
  $name:ru: "Непрозрачность серого фона на рабочем столе (%)"
  $name:ja: "デスクトップのグレー背景の不透明度 (%)"
  $name:ko: "바탕 화면 회색 배경 불투명도 (%)"
  $name:zh-CN: "桌面灰色背景不透明度 (%)"
  $name:zh-TW: "桌面灰色背景不透明度 (%)"
  $description: "Applies only to the gray desktop background. Range: 20–80."
  $description:de: "Gilt nur für den grauen Desktophintergrund. Bereich: 20–80."
  $description:es: "Solo se aplica al fondo gris del escritorio. Rango: 20–80."
  $description:fr: "S’applique uniquement au fond gris du bureau. Plage : 20–80."
  $description:pt-BR: "Aplica-se apenas ao fundo cinza na área de trabalho. Intervalo: 20–80."
  $description:ru: "Только для серого фона на рабочем столе. Диапазон: 20–80."
  $description:ja: "グレーのデスクトップ背景にのみ適用されます。範囲は 20～80 です。"
  $description:ko: "바탕 화면의 회색 배경에만 적용됩니다. 범위는 20~80입니다."
  $description:zh-CN: "仅适用于桌面灰色背景。范围为 20–80。"
  $description:zh-TW: "僅適用於桌面灰色背景。範圍為 20–80。"
- GradientOpacity: 95
  $name: "Gradient opacity (%)"
  $name:de: "Deckkraft des Farbverlaufs (%)"
  $name:es: "Opacidad del degradado (%)"
  $name:fr: "Opacité du dégradé (%)"
  $name:pt-BR: "Opacidade do gradiente (%)"
  $name:ru: "Непрозрачность градиента (%)"
  $name:ja: "グラデーションの不透明度 (%)"
  $name:ko: "그라데이션 불투명도 (%)"
  $name:zh-CN: "渐变不透明度 (%)"
  $name:zh-TW: "漸層不透明度 (%)"
  $description: "Background opacity when a maximized app is visible. Range: 70–100."
  $description:de: "Deckkraft des Hintergrunds bei sichtbarer maximierter App. Bereich: 70–100."
  $description:es: "Opacidad del fondo cuando hay una aplicación maximizada visible. Rango: 70–100."
  $description:fr: "Opacité du fond lorsqu’une application agrandie est visible. Plage : 70–100."
  $description:pt-BR: "Opacidade do fundo quando há um aplicativo maximizado visível. Intervalo: 70–100."
  $description:ru: "Непрозрачность фона, когда видно развёрнутое приложение. Диапазон: 70–100."
  $description:ja: "最大化されたアプリが見えているときの背景の不透明度。範囲は 70～100 です。"
  $description:ko: "최대화된 앱이 보일 때의 배경 불투명도입니다. 범위는 70~100입니다."
  $description:zh-CN: "最大化应用可见时的背景不透明度。范围为 70–100。"
  $description:zh-TW: "最大化應用程式可見時的背景不透明度。範圍為 70–100。"
- IslandOpacity: 68
  $name: "Island opacity (%)"
  $name:de: "Deckkraft der Inseln (%)"
  $name:es: "Opacidad de las islas (%)"
  $name:fr: "Opacité des îlots (%)"
  $name:pt-BR: "Opacidade das ilhas (%)"
  $name:ru: "Непрозрачность островков (%)"
  $name:ja: "アイランドの不透明度 (%)"
  $name:ko: "아일랜드 불투명도 (%)"
  $name:zh-CN: "岛屿不透明度 (%)"
  $name:zh-TW: "島嶼不透明度 (%)"
  $description: "Higher values make islands less transparent. Range: 35–90."
  $description:de: "Höhere Werte verringern die Transparenz. Bereich: 35–90."
  $description:es: "Los valores más altos reducen la transparencia. Rango: 35–90."
  $description:fr: "Une valeur plus élevée réduit la transparence. Plage : 35–90."
  $description:pt-BR: "Valores maiores reduzem a transparência. Intervalo: 35–90."
  $description:ru: "Чем выше значение, тем менее прозрачны островки. Диапазон: 35–90."
  $description:ja: "値が大きいほど透明度が低くなります。範囲は 35～90 です。"
  $description:ko: "값이 높을수록 투명도가 낮아집니다. 범위는 35~90입니다."
  $description:zh-CN: "数值越大，岛屿透明度越低。范围为 35–90。"
  $description:zh-TW: "數值越大，島嶼透明度越低。範圍為 35–90。"
- CornerRoundness: 90
  $name: "Corner roundness (%)"
  $name:de: "Eckenrundung (%)"
  $name:es: "Redondez de las esquinas (%)"
  $name:fr: "Arrondi des coins (%)"
  $name:pt-BR: "Arredondamento dos cantos (%)"
  $name:ru: "Скругление углов (%)"
  $name:ja: "角の丸み (%)"
  $name:ko: "모서리 둥글기 (%)"
  $name:zh-CN: "圆角程度 (%)"
  $name:zh-TW: "圓角程度 (%)"
  $description: "Higher values make the island corners more rounded. Range: 25–100."
  $description:de: "Höhere Werte runden die Ecken stärker ab. Bereich: 25–100."
  $description:es: "Los valores más altos redondean más las esquinas. Rango: 25–100."
  $description:fr: "Une valeur plus élevée arrondit davantage les coins. Plage : 25–100."
  $description:pt-BR: "Valores maiores deixam os cantos mais arredondados. Intervalo: 25–100."
  $description:ru: "Чем выше значение, тем сильнее скруглены углы островков. Диапазон: 25–100."
  $description:ja: "値を大きくするほどアイランドの角が丸くなります。範囲は 25～100 です。"
  $description:ko: "값이 높을수록 아일랜드 모서리가 더 둥글어집니다. 범위는 25~100입니다."
  $description:zh-CN: "数值越大，岛屿的圆角越明显。范围为 25–100。"
  $description:zh-TW: "數值越大，島嶼的圓角越明顯。範圍為 25–100。"
- RefreshInterval: 45
  $name: "Color refresh interval (seconds)"
  $name:de: "Farbaktualisierungsintervall (Sekunden)"
  $name:es: "Intervalo de actualización del color (segundos)"
  $name:fr: "Intervalle d’actualisation de la couleur (secondes)"
  $name:pt-BR: "Intervalo de atualização da cor (segundos)"
  $name:ru: "Интервал обновления цвета (секунды)"
  $name:ja: "色の更新間隔（秒）"
  $name:ko: "색상 갱신 간격(초)"
  $name:zh-CN: "颜色刷新间隔（秒）"
  $name:zh-TW: "色彩更新間隔（秒）"
  $description: "Refresh the cached color of the same app at this interval. Range: 30–120."
  $description:de: "Aktualisiert die gespeicherte Farbe derselben App in diesem Intervall. Bereich: 30–120."
  $description:es: "Actualiza el color guardado de la misma aplicación a este intervalo. Rango: 30–120."
  $description:fr: "Actualise la couleur mémorisée de la même application à cet intervalle. Plage : 30–120."
  $description:pt-BR: "Atualiza a cor armazenada do mesmo aplicativo neste intervalo. Intervalo: 30–120."
  $description:ru: "Обновляет сохранённый цвет текущего приложения через заданный интервал. Диапазон: 30–120."
  $description:ja: "同じアプリの保存済みの色を指定間隔で更新します。範囲は 30～120 です。"
  $description:ko: "같은 앱의 저장된 색상을 지정한 간격으로 갱신합니다. 범위는 30~120입니다."
  $description:zh-CN: "按指定间隔刷新同一应用的缓存颜色。范围为 30–120。"
  $description:zh-TW: "按指定間隔更新同一應用程式的快取色彩。範圍為 30–120。"
- ShowOptionalLeftIslands: true
  $name: "Style optional left-side islands"
  $name:de: "Optionale Inseln auf der linken Seite gestalten"
  $name:es: "Aplicar estilo a las islas opcionales de la izquierda"
  $name:fr: "Personnaliser les îlots facultatifs à gauche"
  $name:pt-BR: "Estilizar ilhas opcionais à esquerda"
  $name:ru: "Оформлять дополнительные островки слева"
  $name:ja: "左側の追加アイランドを装飾"
  $name:ko: "왼쪽 선택적 아일랜드 꾸미기"
  $name:zh-CN: "美化左侧可选岛屿"
  $name:zh-TW: "美化左側選用島嶼"
  $description: "Create islands around visible native groups, such as weather, when present."
  $description:de: "Gestaltet sichtbare native Gruppen wie das Wetter, sofern vorhanden."
  $description:es: "Crea islas alrededor de los grupos nativos visibles, como el tiempo, si están presentes."
  $description:fr: "Crée des îlots autour des groupes natifs visibles, comme la météo, s’ils sont présents."
  $description:pt-BR: "Cria ilhas ao redor dos grupos nativos visíveis, como o clima, se estiverem presentes."
  $description:ru: "Создаёт островки вокруг видимых стандартных элементов, например погоды, если они есть."
  $description:ja: "天気などの標準グループが表示されている場合、その周囲にアイランドを作ります。"
  $description:ko: "날씨 등 표시된 기본 그룹이 있으면 해당 그룹을 아일랜드로 만듭니다."
  $description:zh-CN: "为已显示的系统原生组件（如天气）创建独立岛屿。"
  $description:zh-TW: "為已顯示的系統原生元件（如天氣）建立獨立島嶼。"
- TrayExtraDip: 200
  $name: "Maximum automatic battery-widget extension (logical px)"
  $name:de: "Maximale automatische Erweiterung für Akku-Widgets (logische Pixel)"
  $name:es: "Ampliación automática máxima para el widget de batería (píxeles lógicos)"
  $name:fr: "Extension automatique maximale pour le widget de batterie (pixels logiques)"
  $name:pt-BR: "Extensão automática máxima para o widget de bateria (pixels lógicos)"
  $name:ru: "Максимальное расширение для виджета батареи (логические пиксели)"
  $name:ja: "バッテリーウィジェット用の最大自動拡張幅（論理ピクセル）"
  $name:ko: "배터리 위젯 최대 자동 확장(논리 픽셀)"
  $name:zh-CN: "电池小组件最大自动扩展（逻辑像素）"
  $name:zh-TW: "電池小工具最大自動延伸（邏輯像素）"
  $description: "Limit extra tray space for a detected external battery widget. 0 disables extension. Range: 0–200."
  $description:de: "Begrenzt den zusätzlichen Platz für erkannte externe Akku-Widgets. 0 deaktiviert die Erweiterung. Bereich: 0–200."
  $description:es: "Limita el espacio adicional para un widget de batería externo detectado. 0 desactiva la ampliación. Rango: 0–200."
  $description:fr: "Limite l’espace supplémentaire réservé à un widget de batterie externe détecté. 0 désactive l’extension. Plage : 0–200."
  $description:pt-BR: "Limita o espaço extra para um widget externo de bateria detectado. 0 desativa a extensão. Intervalo: 0–200."
  $description:ru: "Ограничивает дополнительное место в трее для обнаруженного внешнего виджета батареи. 0 отключает расширение. Диапазон: 0–200."
  $description:ja: "検出された外部バッテリーウィジェット用の余白の上限です。0 で拡張を無効にします。範囲は 0～200 です。"
  $description:ko: "감지된 외부 배터리 위젯의 추가 공간을 제한합니다. 0이면 확장을 끕니다. 범위는 0~200입니다."
  $description:zh-CN: "限制为检测到的外部电池小组件预留的额外空间。设为 0 可关闭扩展。范围为 0–200。"
  $description:zh-TW: "限制為偵測到的外部電池小工具預留的額外空間。設為 0 可關閉延伸。範圍為 0–200。"
- HoverScale: false
  $name: "Enlarge app icons on hover (experimental)"
  $name:de: "App-Symbole beim Darüberfahren vergrößern (experimentell)"
  $name:es: "Ampliar iconos de aplicaciones al pasar el puntero (experimental)"
  $name:fr: "Agrandir les icônes d’applications au survol (expérimental)"
  $name:pt-BR: "Ampliar ícones de aplicativos ao passar o mouse (experimental)"
  $name:ru: "Увеличивать значки приложений при наведении (экспериментально)"
  $name:ja: "ホバー時にアプリのアイコンを拡大（試験機能）"
  $name:ko: "마우스를 올리면 앱 아이콘 확대(실험적 기능)"
  $name:zh-CN: "悬停时放大应用图标（实验功能）"
  $name:zh-TW: "滑鼠停留時放大應用程式圖示（實驗功能）"
  $description: "Optional. Enlarges only app icons by 8% on hover. Off by default. Disable if other icon effects are installed or icons appear clipped."
  $description:de: "Optional. Vergrößert beim Darüberfahren nur App-Symbole um 8 %. Standardmäßig deaktiviert. Deaktivieren, wenn andere Symboleffekte installiert sind oder Symbole abgeschnitten werden."
  $description:es: "Opcional. Amplía solo los iconos de aplicaciones un 8 % al pasar el puntero. Desactivado de forma predeterminada. Desactívalo si tienes otros efectos de iconos instalados o si se recortan los iconos."
  $description:fr: "Facultatif. Agrandit uniquement les icônes d’applications de 8 % au survol. Désactivé par défaut. Désactivez cette option si d’autres effets d’icônes sont installés ou si des icônes sont rognées."
  $description:pt-BR: "Opcional. Amplia apenas os ícones de aplicativos em 8% ao passar o mouse. Desativado por padrão. Desative se outros efeitos de ícones estiverem instalados ou se os ícones aparecerem cortados."
  $description:ru: "Необязательно. При наведении увеличивает только значки приложений на 8%. По умолчанию отключено. Отключите, если установлены другие эффекты для значков или значки обрезаются."
  $description:ja: "オプション機能です。ホバー時にアプリのアイコンだけを 8% 拡大します。既定では無効です。他のアイコン効果が導入されている場合やアイコンが切れて見える場合は無効にしてください。"
  $description:ko: "선택 기능입니다. 마우스를 올리면 앱 아이콘만 8% 확대합니다. 기본적으로 꺼져 있습니다. 다른 아이콘 효과가 설치되어 있거나 아이콘이 잘려 보이면 이 기능을 끄세요."
  $description:zh-CN: "可选功能。悬停时仅将应用图标放大 8%。默认关闭。如果安装了其他图标效果或图标显示不完整，请关闭此功能。"
  $description:zh-TW: "選用功能。滑鼠停留時僅將應用程式圖示放大 8%。預設關閉。若已安裝其他圖示效果，或圖示顯示不完整，請關閉此功能。"
*/
// ==/WindhawkModSettings==

#include <commctrl.h>
#include <xamlom.h>

#include <atomic>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.UI.Xaml.h>

struct ThemeTargetStyles {
    PCWSTR target;
    std::vector<PCWSTR> styles;
};

struct Theme {
    std::vector<ThemeTargetStyles> targetStyles;
    std::vector<PCWSTR> styleConstants;
    std::vector<PCWSTR> themeResourceVariables;
};

// clang-format off

// The themes below are generated automatically from the theme YAML files in
// the styling guide and should not be edited manually. Submit changes as pull
// requests to the styling guide:
// https://github.com/ramensoftware/windows-11-taskbar-styling-guide

const Theme g_themePanelIslands = {{
    ThemeTargetStyles{L"Taskbar.TaskbarFrame > Grid#RootGrid@DockingStates", {
        L"Tag=horizontal",
        L"Tag@DockedLeft=vertical",
        L"Tag@DockedRight=vertical",
        L"Tag=>taskbarDock"}},
    ThemeTargetStyles{L"Taskbar.TaskbarFrame", {
        L"Width={{taskbarDock==`vertical`?skip():`Auto`}}",
        L"HorizontalAlignment={{taskbarDock==`vertical`?skip():$TrayInFrame?`Left`:DockNativeAlignment==`Left`?`Left`:`Center`}}",
        L"Margin={{taskbarDock==`vertical`?skip():$TrayInFrame?0:DockNativeAlignment==`Left`?0:$DockReserve}},0,{{$TrayInFrame?0:$DockReserve}},0",
        L"MinWidth={{$TrayInFrame?(DockNativeAlignment==`Left`?0:$DockOffset+DockRepeaterWidth-TrayInFrameWidth+6):skip()}}",
        L"ActualWidth=>DockFrameWidth"}},
    ThemeTargetStyles{L":root > ScrollViewer > ScrollContentPresenter > Border", {
        L"ActualWidth=>DockContainerWidth"}},
    ThemeTargetStyles{L"Taskbar.AugmentedEntryPointButton#AugmentedEntryPointButton", {
        L"Margin={{DockNativeAlignment==`Left`?-DockWidgetsWidth:skip()}},{{$TrayInFrame?$DockTopGap:0}},0,{{$TrayInFrame?$DockBottomGap:0}}",
        L"RenderTransform:=<TranslateTransform X=\"{{DockNativeAlignment==`Left`?DockContainerWidth-DockFrameWidth:skip()}}\" />"}},
    ThemeTargetStyles{L"Taskbar.AugmentedEntryPointButton#AugmentedEntryPointButton > Taskbar.TaskListButtonPanel#ExperienceToggleButtonRootPanel", {
        L"ActualWidth=>DockWidgetsWidth",
        L"Margin={{DockNativeAlignment==`Left`?`0,4,0,4`:0}}",
        L"Padding={{DockNativeAlignment==`Left`?`6,0,2,0`:skip()}}"}},
    ThemeTargetStyles{L"Taskbar.ExperienceToggleButton#LaunchListButton[AutomationProperties.AutomationId=StartButton] > Taskbar.TaskListButtonPanel#ExperienceToggleButtonRootPanel", {
        L"Width=>DockStartWidth",
        L"Tag={{taskbarDock==`vertical`?`Center`:DockStartWidth==``?`Center`:DockStartInnerWidth==``?`Center`:DockStartInnerWidth<=0?`Center`:DockStartWidth-DockStartInnerWidth>8?`Left`:`Center`}}",
        L"Tag=>DockNativeAlignment"}},
    ThemeTargetStyles{L"Taskbar.ExperienceToggleButton#LaunchListButton[AutomationProperties.AutomationId=StartButton] > Taskbar.TaskListButtonPanel#ExperienceToggleButtonRootPanel > Grid > Border#BackgroundElement, Taskbar.ExperienceToggleButton#LaunchListButton[AutomationProperties.AutomationId=StartButton] > Taskbar.TaskListButtonPanel#ExperienceToggleButtonRootPanel > Border#BackgroundElement", {
        L"ActualWidth=>DockStartInnerWidth"}},
    ThemeTargetStyles{L"Taskbar.TaskbarFrame > Grid#RootGrid", {
        L"Padding={{$TrayInFrame?0:`6,0,6,0`}}",
        L"Margin={{$TrayInFrame?0:`0,$DockTopGap,0,$DockBottomGap`}}"}},
    ThemeTargetStyles{L"Taskbar.TaskbarFrame > Grid#RootGrid > Microsoft.UI.Xaml.Controls.ItemsRepeater#TaskbarFrameRepeater", {
        L"Margin={{$TrayInFrame?0:skip()}},0,0,0",
        L"HorizontalAlignment={{$TrayInFrame?`Left`:skip()}}",
        L"ActualWidth=>DockRepeaterWidth"}},
    ThemeTargetStyles{L"Microsoft.UI.Xaml.Controls.ItemsRepeater#TaskbarFrameRepeater > Taskbar.ExperienceToggleButton, Microsoft.UI.Xaml.Controls.ItemsRepeater#TaskbarFrameRepeater > Taskbar.TaskListButton, Microsoft.UI.Xaml.Controls.ItemsRepeater#TaskbarFrameRepeater > Taskbar.OverflowToggleButton", {
        L"Margin={{$TrayInFrame?6+$DockOffset:skip()}},$DockTopGap,{{$TrayInFrame?-(6+$DockOffset):skip()}},$DockBottomGap"}},
    ThemeTargetStyles{L"Taskbar.TaskbarFrame > Grid#RootGrid > Taskbar.TaskbarBackground > Grid", {
        L"Background:=$DockBackground",
        L"Margin={{$TrayInFrame?$DockOffset:-6}},{{$TrayInFrame?$DockTopGap:0}},{{$TrayInFrame?max(TrayInFrameWidth-6-$DockOffset,0):-6}},{{$TrayInFrame?$DockBottomGap:0}}",
        L"ActualWidth=>PIAppsWidth",
        L"ActualHeight=>PIAppsHeight",
        L"CornerRadius={{$PISharedRadius}}",
        L"BorderThickness=1",
        L"BackgroundSizing=InnerBorderEdge",
        L"BorderBrush:=<SolidColorBrush Color=\"#507A787D\"/>"}},
    ThemeTargetStyles{L"Taskbar.TaskbarFrame > Grid#RootGrid > Taskbar.TaskbarBackground > Grid > Rectangle#BackgroundFill", {
        L"Visibility=Collapsed"}},
    ThemeTargetStyles{L"Rectangle#BackgroundStroke", {
        L"Visibility=Collapsed"}},
    ThemeTargetStyles{L"Taskbar.TaskbarExtensionElement > ContentPresenter > SystemTray.SystemTrayFrame", {
        L"ActualWidth=>TrayInFrameWidth",
        L"Margin={{taskbarDock==`vertical`?skip():6+$TrayGap}},0,{{taskbarDock==`vertical`?skip():-$TrayGap}},0"}},
    ThemeTargetStyles{L"Taskbar.TaskbarExtensionElement", {
        L"Margin={{$TrayInFrame?6+$DockOffset:skip()}},0,{{$TrayInFrame?-(6+$DockOffset):skip()}},0"}},
    ThemeTargetStyles{L"StackPanel#SystemTrayFrameGrid, Grid#SystemTrayFrameGrid", {
        L"Background:=$DockBackground",
        L"ActualWidth=>PITrayWidth",
        L"ActualHeight=>PITrayHeight",
        L"Margin={{7-(PITrayExtra==``?0:PITrayExtra)}},$DockTopGap,7,$DockBottomGap",
        L"Padding={{PITrayExtra==``?0:PITrayExtra}},{{3-$DockTopGap}},0,{{3-$DockBottomGap}}",
        L"CornerRadius={{$PISharedRadius}}",
        L"BorderThickness=1",
        L"BorderBrush:=<SolidColorBrush Color=\"#507A787D\"/>",
        L"BackgroundSizing=InnerBorderEdge"}},
    ThemeTargetStyles{L"Border[Tag=PanelIslandsOptionalBackplate]", {
        L"Background:=$DockBackground",
        L"BorderBrush:=<SolidColorBrush Color=\"#507A787D\"/>",
        L"BorderThickness=1",
        L"BackgroundSizing=InnerBorderEdge"}},
    ThemeTargetStyles{L"SystemTray.ChevronIconView", {
        L"Padding=0"}},
    ThemeTargetStyles{L"SystemTray.NotifyIconView#NotifyItemIcon", {
        L"Padding=0"}},
    ThemeTargetStyles{L"SystemTray.OmniButton", {
        L"Padding=0"}},
    ThemeTargetStyles{L"SystemTray.CopilotIcon", {
        L"Padding=0"}},
    ThemeTargetStyles{L"SystemTray.OmniButton#NotificationCenterButton > Grid > ContentPresenter > ItemsPresenter > StackPanel > ContentPresenter > SystemTray.IconView#SystemTrayIcon > Grid", {
        L"Padding=4,0,4,0"}},
    ThemeTargetStyles{L"SystemTray.IconView#SystemTrayIcon > Grid#ContainerGrid > ContentPresenter#ContentPresenter > Grid#ContentGrid > SystemTray.TextIconContent > Grid#ContainerGrid", {
        L"Padding=0"}},
    ThemeTargetStyles{L"SystemTray.StackListView#IconStack > ItemsPresenter > StackPanel > ContentPresenter > SystemTray.IconView#SystemTrayIcon", {
        L"Padding=0"}},
    ThemeTargetStyles{L"SystemTray.Stack#ShowDesktopStack", {
        L"Margin=0,-4,-12,-4"}},
    ThemeTargetStyles{L"Taskbar.Gripper#GripperControl", {
        L"Width=Auto",
        L"MinWidth=24"}},
}, {
    L"DockTopGap=1",
    L"PISharedRadius=(max(1,min(40,min((PIAppsHeight==``?44:PIAppsHeight)*0.45,min((PITrayHeight==``?44:PITrayHeight)*0.45,min((PIAppsWidth==``?80:PIAppsWidth)/2,(PITrayWidth==``?80:PITrayWidth)/2))))))",
    L"DockBottomGap=2",
    L"DockReserve=(DockContainerWidth==``?200:min(250,DockContainerWidth/5))",
    L"DockBackground=<WindhawkBlur BlurAmount=\"14\" TintColor=\"#FF28282C\" TintOpacity=\"0.68\" TintLuminosityOpacity=\"0.65\" FallbackColor=\"#FF29292D\"/>",
    L"TrayInFrame=(TrayInFrameWidth==``?0:taskbarDock!=`vertical`)",
    L"DockOffset=(DockNativeAlignment==`Left`?0:max(min((DockContainerWidth-DockRepeaterWidth-6+TrayInFrameWidth)/2,DockContainerWidth-DockRepeaterWidth-6),0))",
    L"TrayGap=max(DockNativeAlignment==`Left`?DockContainerWidth-DockRepeaterWidth-6:(DockContainerWidth-DockRepeaterWidth-6-TrayInFrameWidth)/2,0)",
}};

// clang-format on

std::atomic<bool> g_initialized;
thread_local bool g_initializedForThread;

HANDLE g_restartExplorerPromptThread;
std::atomic<HWND> g_restartExplorerPromptWindow;

void PromptToRestartExplorer(HRESULT statusCode) {
    Wh_Log(
        L"Panel Islands: XAML diagnostics require Explorer restart (%08X); no restart attempted",
        statusCode);
}

// An InstanceHandle is the address of an interface on the element, so it names
// an element only for as long as that element lives: an element allocated over
// a destroyed one is reported under the same handle. Everything the mod records
// is therefore keyed by an id minted per reported element, which is never
// reused, rather than by the handle itself.
enum class ElementId : uint64_t { None = 0, PanelIslandsComputed = UINT64_MAX };

ElementId GetOrCreateElementId(
    InstanceHandle handle,
    winrt::Windows::Foundation::IInspectable const& element);
ElementId FindElementId(InstanceHandle handle);
void ForgetElementId(InstanceHandle handle);

void ApplyCustomizations(ElementId elementId,
                         winrt::Windows::UI::Xaml::FrameworkElement element,
                         PCWSTR fallbackClassName);
void CleanupCustomizations(ElementId elementId);
void PanelIslandsObserve(ElementId id,
                         const winrt::Windows::UI::Xaml::FrameworkElement& e);
void PanelIslandsForget(ElementId id);
void PanelIslandsStop();
void QueueDiagnosticsRelease(InstanceHandle handle);

void HandleClickThroughIslandRoot(
    winrt::Windows::Foundation::IInspectable const& inspectable);

HMODULE GetCurrentModuleHandle() {
    HMODULE module;
    if (!GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           L"", &module)) {
        return nullptr;
    }

    return module;
}

// The XAML composition diagnostics rebuild a process-wide visual tree walker
// without any locking whenever a DirectComposition visual is added, so any UI
// thread which adds one corrupts the heap while another thread is in the same
// code. Only element mutations are needed here, and those are reported by an
// unrelated code path, so the composition diagnostics are kept from being
// created at all: XamlDiagnostics::CreateCompVisualDiag skips them when the
// HKLM\Software\Microsoft\XAML\Debug\DisableCompositionDiag value is 1.
// Windows.UI.Xaml.dll reads and caches the value once, from within
// AdviseVisualTreeChange, so answering that single read is enough.
thread_local bool g_reportCompositionDiagAsDisabled;

////////////////////////////////////////////////////////////////////////////////
// clang-format off

#pragma region winrt_hpp

#include <Unknwn.h>
#include <weakreference.h>
#include <winrt/base.h>

// forward declare namespaces we alias
namespace winrt {
    namespace Windows {
        namespace Foundation {}
        namespace UI::Xaml {}
    }
}

// alias some long namespaces for convenience
namespace wf = winrt::Windows::Foundation;
namespace wux = winrt::Windows::UI::Xaml;

// A weak reference for the object, or an empty one when the object is null or
// doesn't support weak references: cppwinrt's make_weak dereferences a null
// pointer for an object without that support instead of reporting it. Throws,
// as make_weak does, when the object supports weak references but one can't be
// made.
winrt::weak_ref<wf::IInspectable> TryMakeWeak(wf::IInspectable const& object)
{
    if (!object.try_as<::IWeakReferenceSource>())
    {
        return nullptr;
    }

    return winrt::make_weak(object);
}

#pragma endregion  // winrt_hpp

#pragma region visualtreewatcher_hpp

#include <winrt/Windows.UI.Xaml.h>

// XamlDiagnostics implements this interface too, and xamlom.h does not declare
// it. UnregisterInstance closes the runtime object cached for a handle, the
// only reference the diagnostics keep to an element once it was reported.
static constexpr GUID IID_IXamlDiagnosticsTestHooks =
    {0x735941a2, 0x3ee3, 0x495a, {0x8d, 0xa9, 0x97, 0x26, 0x27, 0x00, 0x30, 0x75}};

struct IXamlDiagnosticsTestHooks : IUnknown
{
    virtual HRESULT STDMETHODCALLTYPE UnregisterInstance(InstanceHandle handle) = 0;
    virtual HRESULT STDMETHODCALLTYPE TryGetDispatcherQueueForObject(InstanceHandle handle, void** dispatcherQueue) = 0;
};

// The handle a mutation callback would report for an element, for elements
// which were reached some other way, e.g. by walking the visual tree. Derived
// the way the diagnostics derive it, by querying IInspectable and taking the
// pointer, and not through GetHandleFromIInspectable: that one creates the
// runtime object when none is cached, so asking it about an element whose
// reference was released would take a new reference and pin it again.
InstanceHandle HandleFromInspectable(wf::IInspectable const& instance)
{
    winrt::com_ptr<::IInspectable> inspectable;
    winrt::check_hresult(reinterpret_cast<::IUnknown*>(winrt::get_abi(instance))->QueryInterface(winrt::guid_of<wf::IInspectable>(), inspectable.put_void()));
    return reinterpret_cast<InstanceHandle>(inspectable.get());
}

class VisualTreeWatcher : public winrt::implements<VisualTreeWatcher, IVisualTreeServiceCallback2, winrt::non_agile>
{
public:
    VisualTreeWatcher(winrt::com_ptr<IUnknown> site);

    VisualTreeWatcher(const VisualTreeWatcher&) = delete;
    VisualTreeWatcher& operator=(const VisualTreeWatcher&) = delete;

    VisualTreeWatcher(VisualTreeWatcher&&) = delete;
    VisualTreeWatcher& operator=(VisualTreeWatcher&&) = delete;

    ~VisualTreeWatcher();

    bool StartWorker(decltype(&CreateThread) createThread=&CreateThread) noexcept;
    void RequestStop() noexcept;
    bool JoinStoppedWorker() noexcept;
    bool IsStopping() const noexcept { return m_stopping.load(std::memory_order_acquire); }
    bool CallbacksDrained() const noexcept { return m_callbacks.load(std::memory_order_acquire)==0 && !m_threadRecordFailed.load(std::memory_order_acquire); }

    void ReleaseDiagnosticsReference(InstanceHandle handle);

    bool TakeDiagnosticsReference(wf::IInspectable const& element);

    std::vector<DWORD> GetCallbackThreadIds();

private:
    HRESULT STDMETHODCALLTYPE OnVisualTreeChange(ParentChildRelation relation, VisualElement element, VisualMutationType mutationType) override;
    HRESULT STDMETHODCALLTYPE OnElementStateChanged(InstanceHandle element, VisualElementState elementState, LPCWSTR context) noexcept override;

    void RecordCallbackThread();
    static DWORD WINAPI WorkerEntry(LPVOID parameter) noexcept;
    void WorkerMain() noexcept;
    struct CallbackScope {
        VisualTreeWatcher& watcher;
        explicit CallbackScope(VisualTreeWatcher& watcher) noexcept;
        ~CallbackScope();
    };
    // A single worker owns both registration calls. No shutdown thread can
    // unadvise a registration which is still being created.
    enum class WorkerOutcome : unsigned { Pending, Clean, Unsafe };
    HANDLE m_stopEvent{};
    HANDLE m_workerThread{};
    DWORD m_workerThreadId{};
    std::atomic<bool> m_stopping{false};
    std::atomic<WorkerOutcome> m_outcome{WorkerOutcome::Clean};
    std::atomic<unsigned> m_callbacks{0};
    std::atomic<bool> m_threadRecordFailed{false};

    wf::IInspectable FromHandle(InstanceHandle handle)
    {
        wf::IInspectable obj;
        winrt::check_hresult(m_XamlDiagnostics->GetIInspectableFromHandle(handle, reinterpret_cast<::IInspectable**>(winrt::put_abi(obj))));
        return obj;
    }

    winrt::com_ptr<IXamlDiagnostics> m_XamlDiagnostics = nullptr;
    winrt::com_ptr<IXamlDiagnosticsTestHooks> m_XamlDiagnosticsTestHooks = nullptr;

    winrt::slim_mutex m_callbackThreadIdsLock;
    std::vector<DWORD> m_callbackThreadIds;
};

#pragma endregion  // visualtreewatcher_hpp

#pragma region visualtreewatcher_cpp

// Never wait for an advising worker from a native XAML callback/UI thread:
// AdviseVisualTreeChange may synchronously need that very thread.
thread_local unsigned g_panelIslandsWatcherCallbackDepth=0;
thread_local bool g_panelIslandsWasNativeUiThread=false;
thread_local unsigned g_panelIslandsNativeUiOperationDepth=0;
struct PanelIslandsNativeUiOperation {
    PanelIslandsNativeUiOperation() noexcept {++g_panelIslandsNativeUiOperationDepth;}
    ~PanelIslandsNativeUiOperation(){--g_panelIslandsNativeUiOperationDepth;}
};
constexpr DWORD kPanelIslandsWatcherJoinMs=1000;

VisualTreeWatcher::CallbackScope::CallbackScope(VisualTreeWatcher& w) noexcept : watcher(w) {
    watcher.m_callbacks.fetch_add(1,std::memory_order_acq_rel);
    ++g_panelIslandsWatcherCallbackDepth;
}
VisualTreeWatcher::CallbackScope::~CallbackScope() {
    --g_panelIslandsWatcherCallbackDepth;
    watcher.m_callbacks.fetch_sub(1,std::memory_order_acq_rel);
}
VisualTreeWatcher::VisualTreeWatcher(winrt::com_ptr<IUnknown> site) :
    m_XamlDiagnostics(site.as<IXamlDiagnostics>())
{
    Wh_Log(L"Constructing VisualTreeWatcher");
    HRESULT hr=m_XamlDiagnostics->QueryInterface(IID_IXamlDiagnosticsTestHooks,m_XamlDiagnosticsTestHooks.put_void());
    if(FAILED(hr))Wh_Log(L"IXamlDiagnosticsTestHooks unavailable: %08X",hr);
    // No thread can see this until the completed object has been published.
    m_stopEvent=CreateEventW(nullptr,TRUE,FALSE,nullptr);
}
VisualTreeWatcher::~VisualTreeWatcher(){
    Wh_Log(L"Destructing VisualTreeWatcher");
    if(m_workerThread)CloseHandle(m_workerThread);
    if(m_stopEvent)CloseHandle(m_stopEvent);
}
bool VisualTreeWatcher::StartWorker(decltype(&CreateThread) createThread) noexcept {
    // Called once while the publication gate is held. All COM/XAML calls
    // occur later on the worker, never under that gate.
    if(!createThread||!m_stopEvent||m_workerThread||IsStopping())return false;
    m_outcome.store(WorkerOutcome::Pending,std::memory_order_release);
    AddRef(); // BEFORE CreateThread, even if it exits before CreateThread returns.
    m_workerThread=createThread(nullptr,0,&VisualTreeWatcher::WorkerEntry,this,0,&m_workerThreadId);
    if(!m_workerThread){
        m_outcome.store(WorkerOutcome::Clean,std::memory_order_release);
        Release();
        Wh_Log(L"Panel Islands: watcher worker creation failed");
        return false;
    }
    return true;
}
DWORD WINAPI VisualTreeWatcher::WorkerEntry(LPVOID parameter) noexcept {
    auto* watcher=static_cast<VisualTreeWatcher*>(parameter);
    watcher->WorkerMain();
    watcher->Release();
    return 0;
}
void VisualTreeWatcher::WorkerMain() noexcept {
    winrt::com_ptr<IVisualTreeService3> service;
    bool attempted=false;
    bool clean=true;
    HRESULT adviseResult=S_OK;
    try{
        if(!IsStopping()){
            service=m_XamlDiagnostics.as<IVisualTreeService3>();
            // Stop can race this check, but unadvise is serialized AFTER the
            // advise attempt on the same worker, never before it.
            if(!IsStopping()){
                struct DiagFlag {
                    bool old = g_reportCompositionDiagAsDisabled;
                    DiagFlag() {
                        g_reportCompositionDiagAsDisabled = true;
                    }
                    ~DiagFlag() {
                        g_reportCompositionDiagAsDisabled = old;
                    }
                };
                attempted=true;
                {DiagFlag flag;adviseResult=service->AdviseVisualTreeChange(this);}
                if(SUCCEEDED(adviseResult)){
                    if(WaitForSingleObject(m_stopEvent,INFINITE)!=WAIT_OBJECT_0)clean=false;
                }else Wh_Log(L"Panel Islands: watcher advise failed %08X",adviseResult);
            }
        }
    }catch(...){adviseResult=winrt::to_hresult();Wh_Log(L"Panel Islands: watcher advise threw %08X",adviseResult);}
    if(FAILED(adviseResult))RequestStop();
    if(attempted){
        // A failing Advise may have partially registered. Attempt cleanup
        // conservatively; an unconfirmed unadvise is never treated as safe.
        try{
            HRESULT hr=service->UnadviseVisualTreeChange(this);
            if(FAILED(hr)){clean=false;Wh_Log(L"Panel Islands: watcher unadvise failed %08X",hr);}
        }catch(...){clean=false;Wh_Log(L"Panel Islands: watcher unadvise threw %08X",winrt::to_hresult());}
    }
    // Keep the service and worker reference alive until no registration
    // calls can still be executing. The OS thread handle, not an early flag,
    // is the join barrier (WorkerEntry still executes after this store).
    m_outcome.store(clean?WorkerOutcome::Clean:WorkerOutcome::Unsafe,std::memory_order_release);
}
void VisualTreeWatcher::RequestStop() noexcept {
    m_stopping.store(true,std::memory_order_release);
    if(m_stopEvent)SetEvent(m_stopEvent);
}
bool VisualTreeWatcher::JoinStoppedWorker() noexcept {
    RequestStop();
    if(!m_workerThread)return m_outcome.load(std::memory_order_acquire)==WorkerOutcome::Clean;
    const bool cannotBlock=g_panelIslandsWasNativeUiThread||g_initializedForThread||g_panelIslandsWatcherCallbackDepth||GetCurrentThreadId()==m_workerThreadId;
    const DWORD wait=WaitForSingleObject(m_workerThread,cannotBlock?0:kPanelIslandsWatcherJoinMs);
    return wait==WAIT_OBJECT_0&&m_outcome.load(std::memory_order_acquire)==WorkerOutcome::Clean;
}

void VisualTreeWatcher::ReleaseDiagnosticsReference(InstanceHandle handle)
{
    if (!m_XamlDiagnosticsTestHooks) {
        return;
    }

    HRESULT hr = m_XamlDiagnosticsTestHooks->UnregisterInstance(handle);
    if (FAILED(hr)) {
        Wh_Log(L"UnregisterInstance failed with error %08X", hr);
    }
}

// GetHandleFromIInspectable creates the runtime object of an element which has
// none cached, and that object holds the element until its removal is reported.
bool VisualTreeWatcher::TakeDiagnosticsReference(wf::IInspectable const& element)
{
    InstanceHandle handle;
    HRESULT hr = m_XamlDiagnostics->GetHandleFromIInspectable(reinterpret_cast<::IInspectable*>(winrt::get_abi(element)), &handle);
    if (FAILED(hr)) {
        Wh_Log(L"GetHandleFromIInspectable failed with error %08X", hr);
        return false;
    }

    return true;
}

std::vector<DWORD> VisualTreeWatcher::GetCallbackThreadIds()
{
    winrt::slim_lock_guard lock(m_callbackThreadIdsLock);
    return m_callbackThreadIds;
}

void VisualTreeWatcher::RecordCallbackThread()
{
    DWORD threadId = GetCurrentThreadId();

    winrt::slim_lock_guard lock(m_callbackThreadIdsLock);
    if (std::find(m_callbackThreadIds.begin(), m_callbackThreadIds.end(), threadId) == m_callbackThreadIds.end()) {
        m_callbackThreadIds.push_back(threadId);
    }
}

HRESULT VisualTreeWatcher::OnVisualTreeChange(ParentChildRelation relation, VisualElement element, VisualMutationType mutationType) try
{
    CallbackScope scope(*this);
    try{RecordCallbackThread();}catch(...){m_threadRecordFailed.store(true,std::memory_order_release);return S_OK;}
    // No stale registration can style or enqueue handles into a replacement
    // generation after its stop gate has closed.
    if(IsStopping()||!g_initialized.load(std::memory_order_acquire))return S_OK;

    Wh_Log(L"========================================");

    switch (mutationType)
    {
    case Add:
        Wh_Log(L"Mutation type: Add %llu", element.Handle);
        break;

    case Remove:
        Wh_Log(L"Mutation type: Remove %llu", element.Handle);
        break;

    default:
        Wh_Log(L"Mutation type: %d %llu", static_cast<int>(mutationType), element.Handle);
        break;
    }

    Wh_Log(L"Element type: %s", element.Type);

    if (!g_initializedForThread)
    {
        Wh_Log(L"Not initialized for thread %u", GetCurrentThreadId());
        return S_OK;
    }

    // Caught here rather than by the handler below, so that the bookkeeping
    // which hands the element's reference back still runs when the styling work
    // throws. Otherwise a single failed element would be held for good.
    try
    {
        if (mutationType == Add)
        {
            const auto inspectable = FromHandle(element.Handle);
            auto elementId = GetOrCreateElementId(element.Handle, inspectable);
            auto frameworkElement = inspectable.try_as<wux::FrameworkElement>();
            if (frameworkElement)
            {
                Wh_Log(L"FrameworkElement name: %s", frameworkElement.Name().c_str());
                if (elementId == ElementId::None)
                {
                    Wh_Log(L"Skipping element which can't be given an id");
                }
                else
                {
                    if(!IsStopping()&&g_initialized.load(std::memory_order_acquire)){
                        PanelIslandsObserve(elementId, frameworkElement);
                        ApplyCustomizations(elementId, frameworkElement, element.Type);
                    }
                }
            }
            else
            {
                Wh_Log(L"Skipping non-FrameworkElement");
                HandleClickThroughIslandRoot(inspectable);
            }
        }
        else if (mutationType == Remove)
        {
            auto removedId = FindElementId(element.Handle);
            PanelIslandsForget(removedId);
            CleanupCustomizations(removedId);
        }
    }
    catch (...)
    {
        Wh_Log(L"Error %08X", winrt::to_hresult());
    }

    if(IsStopping()||!g_initialized.load(std::memory_order_acquire))return S_OK;
    if (mutationType == Add)
    {
        QueueDiagnosticsRelease(element.Handle);
        QueueDiagnosticsRelease(relation.Parent);
    }
    else if (mutationType == Remove)
    {
        // Queued rather than released outright: this report arrives from inside
        // the Leave walk which is still visiting the subtree being removed.
        QueueDiagnosticsRelease(element.Handle);
        ForgetElementId(element.Handle);
    }

    return S_OK;
}
catch (...)
{
    HRESULT hr = winrt::to_hresult();
    Wh_Log(L"Error %08X", hr);

    // Returning an error prevents (some?) further messages, always return
    // success.
    // return hr;
    return S_OK;
}

HRESULT VisualTreeWatcher::OnElementStateChanged(InstanceHandle, VisualElementState, LPCWSTR) noexcept
{
    CallbackScope scope(*this);
    try{RecordCallbackThread();}catch(...){m_threadRecordFailed.store(true,std::memory_order_release);}
    return S_OK;
}

#pragma endregion  // visualtreewatcher_cpp

#pragma region tap_hpp

#include <ocidl.h>

// Read by the UI threads while the thread which injects or uninitializes the TAP
// replaces it.
[[clang::no_destroy]] winrt::com_ptr<VisualTreeWatcher> g_visualTreeWatcher;
SRWLOCK g_visualTreeWatcherLock = SRWLOCK_INIT;
// All flags below are guarded by g_visualTreeWatcherLock. The gate closes
// before detaching a watcher. Quarantine is permanent for this Explorer DLL
// generation: never publish another TAP into an unconfirmed old registration.
bool g_tapRetiring=false;
bool g_tapQuarantined=false;
bool g_tapInjectionInFlight=false;
uint64_t g_activeTapToken=0;
uint64_t g_nextTapToken=1;
std::atomic<bool> g_nativeInitializationAllowed{false};
[[clang::no_destroy]] std::vector<DWORD> g_nativeInitializedThreads;
thread_local bool g_nativeThreadTracked=false;
void PanelIslandsDisableObserversAfterQuarantine() noexcept;
void CloseNativeInitializationGate() noexcept {
    AcquireSRWLockExclusive(&g_visualTreeWatcherLock);
    g_nativeInitializationAllowed.store(false,std::memory_order_release);
    ReleaseSRWLockExclusive(&g_visualTreeWatcherLock);
}
bool CanResumeNativeInitialization() noexcept {
    AcquireSRWLockShared(&g_visualTreeWatcherLock);
    const bool safe=!g_tapQuarantined&&!g_tapRetiring&&!g_tapInjectionInFlight&&!g_visualTreeWatcher&&g_nativeInitializedThreads.empty();
    ReleaseSRWLockShared(&g_visualTreeWatcherLock);
    return safe;
}
bool OpenNativeInitializationGate() noexcept {
    AcquireSRWLockExclusive(&g_visualTreeWatcherLock);
    const bool safe=!g_tapQuarantined&&!g_tapRetiring&&!g_tapInjectionInFlight&&!g_visualTreeWatcher&&g_nativeInitializedThreads.empty();
    if(safe)g_nativeInitializationAllowed.store(true,std::memory_order_release);
    ReleaseSRWLockExclusive(&g_visualTreeWatcherLock);
    return safe;
}
bool TrackNativeUiThread() noexcept {
    AcquireSRWLockExclusive(&g_visualTreeWatcherLock);
    bool allowed=g_nativeInitializationAllowed.load(std::memory_order_acquire)&&!g_tapQuarantined;
    if(allowed&&!g_nativeThreadTracked){
        try{g_nativeInitializedThreads.push_back(GetCurrentThreadId());g_nativeThreadTracked=true;}
        catch(...){allowed=false;}
    }
    ReleaseSRWLockExclusive(&g_visualTreeWatcherLock);
    return allowed;
}
void UntrackNativeUiThread() noexcept {
    if(!g_nativeThreadTracked)return;
    AcquireSRWLockExclusive(&g_visualTreeWatcherLock);
    const DWORD id=GetCurrentThreadId();
    for(auto i=g_nativeInitializedThreads.begin();i!=g_nativeInitializedThreads.end();++i){
        if(*i==id){g_nativeInitializedThreads.erase(i);break;}
    }
    g_nativeThreadTracked=false;
    ReleaseSRWLockExclusive(&g_visualTreeWatcherLock);
}
std::vector<DWORD> SnapshotNativeUiThreads(){
    AcquireSRWLockShared(&g_visualTreeWatcherLock);
    std::vector<DWORD> threads;
    try{threads=g_nativeInitializedThreads;}catch(...){ReleaseSRWLockShared(&g_visualTreeWatcherLock);throw;}
    ReleaseSRWLockShared(&g_visualTreeWatcherLock);
    return threads;
}
void ReleaseUnadvisedVisualTreeWatcher(winrt::com_ptr<VisualTreeWatcher> watcher);
void PinWatcherModule() noexcept {
    HMODULE module=nullptr;
    const auto address=reinterpret_cast<LPCWSTR>(&PinWatcherModule);
    if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,address,&module)){
        // Fallback retains an ordinary module reference for process lifetime.
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,address,&module))
            Wh_Log(L"Panel Islands: failed to retain watcher module during abnormal teardown");
    }
}
void QuarantineWatcher(winrt::com_ptr<VisualTreeWatcher> watcher=nullptr) noexcept {
    AcquireSRWLockExclusive(&g_visualTreeWatcherLock);
    g_tapQuarantined=true;g_initialized.store(false,std::memory_order_release);
    g_nativeInitializationAllowed.store(false,std::memory_order_release);
    ReleaseSRWLockExclusive(&g_visualTreeWatcherLock);
    PanelIslandsDisableObserversAfterQuarantine();
    // Native XAML may still hold a raw callback pointer. Keep both the code
    // and object alive when unadvising / callback drainage is unconfirmed.
    PinWatcherModule();
    if(watcher){watcher->RequestStop();watcher->AddRef();}
    Wh_Log(L"Panel Islands: watcher retirement unconfirmed; disabled until a clean Explorer reload");
}

// {C85D8CC7-5463-40E8-A432-F5916B6427E5}
static constexpr CLSID CLSID_WindhawkTAP = { 0xc85d8cc7, 0x5463, 0x40e8, { 0xa4, 0x32, 0xf5, 0x91, 0x6b, 0x64, 0x27, 0xe5 } };

class WindhawkTAP : public winrt::implements<WindhawkTAP, IObjectWithSite, winrt::non_agile>
{
public:
    HRESULT STDMETHODCALLTYPE SetSite(IUnknown *pUnkSite) override;
    HRESULT STDMETHODCALLTYPE GetSite(REFIID riid, void **ppvSite) noexcept override;

private:
    winrt::com_ptr<IUnknown> site;
    uint64_t installedToken{};
    std::atomic<bool> balancedTapReference{false};
};

#pragma endregion  // tap_hpp

#pragma region tap_cpp

winrt::com_ptr<VisualTreeWatcher> GetVisualTreeWatcher()
{
    AcquireSRWLockShared(&g_visualTreeWatcherLock);
    auto watcher = g_visualTreeWatcher;
    ReleaseSRWLockShared(&g_visualTreeWatcherLock);
    if(watcher&&watcher->IsStopping())return nullptr;
    return watcher;
}

// Detach only the watcher belonging to this TAP, or the active watcher for
// explicit mod shutdown. A stale SetSite(nullptr) cannot stop a newer one.
winrt::com_ptr<VisualTreeWatcher> DetachVisualTreeWatcher(uint64_t token,bool shutdown){
    winrt::com_ptr<VisualTreeWatcher> watcher;
    bool pendingInjection=false;
    AcquireSRWLockExclusive(&g_visualTreeWatcherLock);
    if(shutdown|| (token&&token==g_activeTapToken)){
        g_nativeInitializationAllowed.store(false,std::memory_order_release);
        bool wasInitialized=g_initialized.exchange(false,std::memory_order_acq_rel);
        pendingInjection=g_tapInjectionInFlight||(!g_visualTreeWatcher&&(g_tapRetiring||wasInitialized));
        std::swap(watcher,g_visualTreeWatcher);
        if(watcher){watcher->RequestStop();g_tapRetiring=true;}
        g_activeTapToken=0;
    }
    ReleaseSRWLockExclusive(&g_visualTreeWatcherLock);
    if(pendingInjection)QuarantineWatcher();
    return watcher;
}
HRESULT WindhawkTAP::SetSite(IUnknown *pUnkSite) try {
    if(!pUnkSite){
        auto previous=DetachVisualTreeWatcher(installedToken,false);
        installedToken=0;site=nullptr;
        if(previous)ReleaseUnadvisedVisualTreeWatcher(std::move(previous));
        return S_OK;
    }
    // Do not replace the site of this already installed TAP. The original
    // module reference was already balanced for its first installation.
    if(installedToken)return site.get()==pUnkSite?S_OK:E_UNEXPECTED;
    // Fully construct before publication. A new or duplicated SetSite cannot
    // replace an active watcher or race a retiring generation.
    site.copy_from(pUnkSite);
    auto candidate=winrt::make_self<VisualTreeWatcher>(site);
    bool started=false,late=false;
    AcquireSRWLockExclusive(&g_visualTreeWatcherLock);
    if(g_nativeInitializationAllowed.load(std::memory_order_acquire)&&g_initialized.load(std::memory_order_acquire)&&!g_tapRetiring&&!g_tapQuarantined&&!g_visualTreeWatcher){
        g_visualTreeWatcher=candidate;
        uint64_t token=g_nextTapToken++;
        if(!token)token=g_nextTapToken++;
        g_activeTapToken=token;
        started=candidate->StartWorker();
        if(started)installedToken=token;
        else{g_visualTreeWatcher=nullptr;g_activeTapToken=0;}
    }else late=!g_initialized.load(std::memory_order_acquire);
    ReleaseSRWLockExclusive(&g_visualTreeWatcherLock);
    if(late)QuarantineWatcher();
    // Balance the known InitializeXamlDiagnosticsEx reference once per TAP.
    // Unknown late/duplicate/rejected SetSite calls retain rather than guess
    // at ownership. A late case is quarantined/pinned before balancing.
    if(started&&!balancedTapReference.exchange(true,std::memory_order_acq_rel))
        FreeLibrary(GetCurrentModuleHandle());
    if(!started){site=nullptr;return HRESULT_FROM_WIN32(ERROR_BUSY);}
    return S_OK;
}
catch (...){HRESULT hr=winrt::to_hresult();Wh_Log(L"Error %08X",hr);return hr;}

HRESULT WindhawkTAP::GetSite(REFIID riid, void **ppvSite) noexcept
{
    return site.as(riid, ppvSite);
}

#pragma endregion  // tap_cpp

#pragma region simplefactory_hpp

#include <Unknwn.h>

template<class T>
struct SimpleFactory : winrt::implements<SimpleFactory<T>, IClassFactory, winrt::non_agile>
{
    HRESULT STDMETHODCALLTYPE CreateInstance(IUnknown* pUnkOuter, REFIID riid, void** ppvObject) override try
    {
        if (!pUnkOuter)
        {
            *ppvObject = nullptr;
            return winrt::make<T>().as(riid, ppvObject);
        }
        else
        {
            return CLASS_E_NOAGGREGATION;
        }
    }
    catch (...)
    {
        HRESULT hr = winrt::to_hresult();
        Wh_Log(L"Error %08X", hr);
        return hr;
    }

    HRESULT STDMETHODCALLTYPE LockServer(BOOL) noexcept override
    {
        return S_OK;
    }
};

#pragma endregion  // simplefactory_hpp

#pragma region module_cpp

#include <combaseapi.h>

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdll-attribute-on-redeclaration"

__declspec(dllexport)
_Use_decl_annotations_ STDAPI DllGetClassObject(REFCLSID rclsid, REFIID riid, LPVOID* ppv) try
{
    if (rclsid == CLSID_WindhawkTAP)
    {
        *ppv = nullptr;
        return winrt::make<SimpleFactory<WindhawkTAP>>().as(riid, ppv);
    }
    else
    {
        return CLASS_E_CLASSNOTAVAILABLE;
    }
}
catch (...)
{
    HRESULT hr = winrt::to_hresult();
    Wh_Log(L"Error %08X", hr);
    return hr;
}

__declspec(dllexport)
_Use_decl_annotations_ STDAPI DllCanUnloadNow()
{
    if (winrt::get_module_lock())
    {
        return S_FALSE;
    }
    else
    {
        return S_OK;
    }
}

#pragma clang diagnostic pop

#pragma endregion  // module_cpp

#pragma region api_cpp

thread_local bool g_inInjectWindhawkTAP = false;

using PFN_INITIALIZE_XAML_DIAGNOSTICS_EX = decltype(&InitializeXamlDiagnosticsEx);

HRESULT InjectWindhawkTAP() noexcept
{
    HMODULE module = GetCurrentModuleHandle();
    if (!module)
    {
        return HRESULT_FROM_WIN32(GetLastError());
    }

    WCHAR location[MAX_PATH];
    switch (GetModuleFileName(module, location, ARRAYSIZE(location)))
    {
    case 0:
    case ARRAYSIZE(location):
        return HRESULT_FROM_WIN32(GetLastError());
    }

    const HMODULE wux(LoadLibraryEx(L"Windows.UI.Xaml.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32));
    if (!wux) [[unlikely]]
    {
        return HRESULT_FROM_WIN32(GetLastError());
    }

    const auto ixde = reinterpret_cast<PFN_INITIALIZE_XAML_DIAGNOSTICS_EX>(GetProcAddress(wux, "InitializeXamlDiagnosticsEx"));
    if (!ixde) [[unlikely]]
    {
        return HRESULT_FROM_WIN32(GetLastError());
    }

    // I didn't find a better way than trying many connections until one works.
    // Reference:
    // https://github.com/microsoft/microsoft-ui-xaml/blob/d74a0332cf0d5e58f12eddce1070fa7a79b4c2db/src/dxaml/xcp/dxaml/lib/DXamlCore.cpp#L2782
    g_inInjectWindhawkTAP = true;

    HRESULT hr;
    for (int i = 0; i < 10000; i++)
    {
        WCHAR connectionName[256];
        wsprintf(connectionName, L"VisualDiagConnection%d", i + 1);

        hr = ixde(connectionName, GetCurrentProcessId(), L"", location, CLSID_WindhawkTAP, nullptr);
        if (hr != HRESULT_FROM_WIN32(ERROR_NOT_FOUND))
        {
            break;
        }
    }

    g_inInjectWindhawkTAP = false;

    return hr;
}

#pragma endregion  // api_cpp

// clang-format on
////////////////////////////////////////////////////////////////////////////////

#include <windhawk_utils.h>

#include <algorithm>
#include <array>
#include <dwmapi.h>
#include <cwctype>
#include <propsys.h>
#include <propkey.h>
#include <shobjidl.h>
#include <shellapi.h>
#include <charconv>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <deque>
#include <functional>
#include <thread>
#include <limits>
#include <list>
#include <memory>
#include <mutex>
#include <optional>
#include <random>
#include <sstream>
#include <string>
#include <string_view>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <variant>
#include <vector>

using namespace std::string_view_literals;

#include <initguid.h>

#include <commctrl.h>
#include <d2d1_1.h>
#include <roapi.h>
#include <windows.graphics.effects.h>
#include <windows.ui.xaml.hosting.desktopwindowxamlsource.h>
#include <winstring.h>

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.Effects.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.System.Power.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Data.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.h>

#define WH_WINRT_WINUI2
#include <winrt/Microsoft.UI.Xaml.Controls.h>

using namespace winrt::Windows::UI::Xaml;

namespace muxc = winrt::Microsoft::UI::Xaml::Controls;
namespace wge = winrt::Windows::Graphics::Effects;
namespace wuc = winrt::Windows::UI::Composition;
namespace wuxh = wux::Hosting;
namespace awge = ABI::Windows::Graphics::Effects;

enum class XamlDiagnosticsHandling {
    kAlert,
    kBlock,
    kAllow,
};

struct {
    bool clickThroughTaskbar;
    XamlDiagnosticsHandling xamlDiagnosticsHandling;
} g_settings;

// https://stackoverflow.com/a/51274008
template <auto fn>
struct deleter_from_fn {
    template <typename T>
    constexpr void operator()(T* arg) const {
        fn(arg);
    }
};
using string_setting_unique_ptr =
    std::unique_ptr<const WCHAR[], deleter_from_fn<Wh_FreeStringSetting>>;

using PropertyKeyValue =
    std::pair<DependencyProperty, winrt::Windows::Foundation::IInspectable>;

using PropertyValuesUnresolved =
    std::vector<std::pair<std::wstring, std::wstring>>;
using PropertyValues = std::vector<PropertyKeyValue>;
// Nullopt once resolving has failed, which no element matches.
using PropertyValuesMaybeUnresolved =
    std::variant<PropertyValuesUnresolved, std::optional<PropertyValues>>;

struct ElementMatcher {
    enum class Kind {
        Element,   // Normal element matcher.
        Wildcard,  // '*': matches zero or more intermediate ancestors.
        Root,      // ':root': asserts the next element has no parent.
    };
    Kind kind = Kind::Element;
    std::wstring type;
    std::wstring name;
    std::optional<std::wstring> visualStateGroupName;
    int oneBasedIndex = 0;
    PropertyValuesMaybeUnresolved propertyValues;
};

// A `Property[@VisualState][:]=value` rule that sets a control property.
// `value` may contain `{{...}}` placeholders, in which case `isDynamic()`
// returns true and the rule is re-resolved on every apply.
struct ValueRule {
    std::wstring propertyName;
    std::wstring visualState;
    std::wstring value;
    bool isXamlValue = false;

    bool isDynamic() const { return value.find(L"{{") != std::wstring::npos; }
};

// A `Property=>VarName` rule that observes a control property and writes its
// current value into the named mod-global style variable.
struct CaptureRule {
    std::wstring propertyName;
    std::wstring varName;
};

// Parsed-but-not-yet-resolved rules for one target. Captures and value-rules
// are intentionally split: they live in different fields of `ResolvedRules`
// post-resolution, and the parser already validates that captures cannot carry
// `:=` or `@VisualState`.
struct UnresolvedRules {
    std::vector<ValueRule> valueRules;
    std::vector<CaptureRule> captureRules;
};

struct XamlBlurBrushParams {
    float blurAmount;
    winrt::Windows::UI::Color tint;
    std::optional<uint8_t> tintOpacity;
    std::wstring tintThemeResourceKey;  // Empty if not from ThemeResource
    std::optional<float> tintLuminosityOpacity;
    std::optional<float> tintSaturation;
    std::optional<float> noiseOpacity;
    std::optional<float> noiseDensity;
    std::optional<winrt::Windows::UI::Color> fallbackColor;
    std::wstring fallbackThemeResourceKey;  // Empty if not from ThemeResource
};

// Holds the raw rule body for a style whose value depends on `{{...}}`
// substitutions. Re-resolved on every apply and on every variable change.
// `propertyName` is kept alongside the value because Windows.UI.Xaml's
// DependencyProperty does not expose its name, and the re-resolution path needs
// to feed the name back to the XAML parser.
struct DynamicStyleTemplate {
    std::wstring propertyName;
    std::wstring rawValue;
    bool isXamlValue = false;
};

// Tagged value for one (property, visualState) cell of PropertyOverrides.
// Possible states:
// - IInspectable        : fully resolved WinRT value (literal or static XAML).
//                         Apply directly via SetValue.
// - XamlBlurBrushParams : parsed `<WindhawkBlur .../>` parameters. The brush
//                         instance is constructed at apply time (needs the live
//                         UIElement).
// - DynamicStyleTemplate: rule body contains `{{...}}` substitutions.
//                         Re-resolved on every apply and on every variable
//                         change. This arm appears only inside
//                         PropertyOverrides cells; it is never stored in
//                         ElementPropertyCustomizationState::customValue (see
//                         notes there).
using PropertyOverrideValue =
    std::variant<winrt::Windows::Foundation::IInspectable,
                 XamlBlurBrushParams,
                 DynamicStyleTemplate>;

// Property -> visual state -> value.
using PropertyOverrides =
    std::unordered_map<DependencyProperty,
                       std::unordered_map<std::wstring, PropertyOverrideValue>>;

// Resolved counterpart to CaptureRule: the property name string has been turned
// into an actual DependencyProperty by the XAML parser, so the apply path can
// call RegisterPropertyChangedCallback / GetValue directly without re-resolving
// on every use.
struct CaptureSpec {
    DependencyProperty property{nullptr};
    std::wstring varName;
};

// Property -> visual state -> setter XAML.
using PropertyOverrideSetters =
    std::unordered_map<DependencyProperty,
                       std::unordered_map<std::wstring, std::wstring>>;

struct ResolvedRules {
    PropertyOverrides propertyOverrides;
    // Setters of the values in propertyOverrides that are objects, other than
    // ones from resources. Each element gets its own instance parsed from them:
    // an element or a geometry can't be shared, and a template animating a
    // shared object, e.g. a brush's color, would change it for every element.
    PropertyOverrideSetters elementInstanceSetters;
    std::vector<CaptureSpec> captures;
    // Whether this target consumes style variables. Lets ApplyCustomizations
    // skip the visual-tree bookkeeping that only variable users need.
    bool hasDynamicValues = false;
};

using PropertyOverridesMaybeUnresolved =
    std::variant<UnresolvedRules, ResolvedRules>;

// A `{{Var}}` reference resolved for one consuming property. The owner lets a
// value change on some other capture of the same name be skipped.
struct StyleVariableDependency {
    std::wstring name;
    ElementId owner = ElementId::None;  // None when the variable was undefined
};

// Interned node of an element's visual-tree spine. Nodes are shared by every
// tracked element under the same ancestor, so the pool holds one node per
// distinct ancestor rather than a full path per element. Once a node exists its
// `parent` and `depth` are final; an element that is later reparented keeps the
// spine it was first seen with, and only the nodes of a spine interned before
// its root object was attached (see GetOrCreateElementTreeNode) are ever
// replaced.
struct ElementTreeNode {
    // A node can outlive the object it describes -- descendant nodes and
    // not-yet-cleaned-up ElementCustomizationState entries keep it alive -- so
    // this is what proves a pool hit isn't a recycled address.
    winrt::weak_ref<DependencyObject> ref;
    std::shared_ptr<ElementTreeNode> parent;
    uint32_t depth = 0;
    // The depth-0 node this spine hangs from, `this` for a root itself. The
    // parent chain keeps it alive, so a raw pointer is enough.
    ElementTreeNode* root = nullptr;
};

// Keyed by the object's IUnknown pointer: COM only guarantees a stable pointer
// for that interface, and the same element is reached both as a
// FrameworkElement and as a VisualTreeHelper::GetParent result.
thread_local std::unordered_map<void*, std::weak_ptr<ElementTreeNode>>
    g_elementTreeNodes;

// Expired pool entries are reaped once the map grows past this, which is then
// set to twice the surviving size, making the sweep amortized O(1).
thread_local size_t g_elementTreeNodesReapThreshold = 64;

void* ElementIdentityKey(DependencyObject const& object) {
    return winrt::get_abi(object.as<winrt::Windows::Foundation::IUnknown>());
}

// A depth-0 node is a placeholder root until proven otherwise: if its object
// has since gained a parent, the spine was interned before that object was
// attached and stops short of the real root. Asked of any node on the spine,
// not just of the root itself, so that a descendant interned through a
// placeholder root is repaired too.
bool IsStaleSpine(ElementTreeNode const& node) {
    auto object = node.root->ref.get();
    return object && Media::VisualTreeHelper::GetParent(object);
}

// Fetch (or build) the spine node for `object`. Uses
// VisualTreeHelper::GetParent rather than Parent(), same reason as in
// FindElementPropertyOverrides. Returns nullptr if a node can't be built,
// leaving callers with no proximity information rather than a wrong answer.
std::shared_ptr<ElementTreeNode> GetOrCreateElementTreeNode(
    DependencyObject object) {
    if (!object) {
        return nullptr;
    }

    std::shared_ptr<ElementTreeNode> node;

    // Ancestors still lacking a node, innermost first. The walk stops at the
    // first ancestor that is already interned, so a new sibling of an
    // already-seen element costs one GetParent call.
    std::vector<DependencyObject> missing;

    try {
        for (auto iter = object; iter;
             iter = Media::VisualTreeHelper::GetParent(iter)) {
            auto key = ElementIdentityKey(iter);

            if (auto it = g_elementTreeNodes.find(key);
                it != g_elementTreeNodes.end()) {
                auto existing = it->second.lock();
                // A weak_ref never resolves to an object other than its own, so
                // a live ref proves this address hasn't been recycled since.
                if (!existing || !existing->ref.get()) {
                    Wh_Log(L"Replacing stale tree node for a reused address");
                    g_elementTreeNodes.erase(it);
                } else if (!IsStaleSpine(*existing)) {
                    node = std::move(existing);
                    break;
                } else {
                    // Drop the node and keep walking: the ancestors above it
                    // are stale for the same reason, up to the placeholder
                    // root, above which the real spine gets built. A stale
                    // shared_ptr already cached elsewhere (see
                    // EnsureElementTreeNode) is refreshed the same way on its
                    // own next use, so no element is stuck unrankable.
                    Wh_Log(L"Rebuilding tree node interned before attachment");
                    g_elementTreeNodes.erase(it);
                }
            }

            missing.push_back(iter);
        }

        for (auto it = missing.rbegin(); it != missing.rend(); ++it) {
            auto fresh = std::make_shared<ElementTreeNode>();
            fresh->ref = *it;
            fresh->depth = node ? node->depth + 1 : 0;
            fresh->root = node ? node->root : fresh.get();
            fresh->parent = std::move(node);
            g_elementTreeNodes[ElementIdentityKey(*it)] = fresh;
            node = std::move(fresh);
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        return nullptr;
    }

    return node;
}

void ReapElementTreeNodesIfNeeded() {
    if (g_elementTreeNodes.size() < g_elementTreeNodesReapThreshold) {
        return;
    }

    std::erase_if(g_elementTreeNodes,
                  [](const auto& item) { return item.second.expired(); });
    g_elementTreeNodesReapThreshold =
        std::max<size_t>(64, g_elementTreeNodes.size() * 2);
}

// Depth of the lowest common ancestor of two spine nodes, or -1 when they have
// none (separate visual trees, or a node that couldn't be built). A node counts
// as its own ancestor, so an element on the other's parent chain scores its own
// depth -- the deepest score that element can reach.
int ElementTreeLcaDepth(ElementTreeNode const* a, ElementTreeNode const* b) {
    if (!a || !b) {
        return -1;
    }

    while (a->depth > b->depth) {
        a = a->parent.get();
    }
    while (b->depth > a->depth) {
        b = b->parent.get();
    }

    while (a != b) {
        a = a->parent.get();
        b = b->parent.get();
        if (!a || !b) {
            return -1;
        }
    }

    return static_cast<int>(a->depth);
}

struct ElementCustomizationRules {
    ElementMatcher elementMatcher;
    std::vector<ElementMatcher> parentElementMatchers;
    PropertyOverridesMaybeUnresolved propertyOverrides;
};

thread_local std::vector<ElementCustomizationRules>
    g_elementsCustomizationRules;

// A property's pre-style value, and how it was set when that was through a
// binding, which writing the value back would replace for good.
struct OriginalValue {
    winrt::Windows::Foundation::IInspectable value;
    Data::BindingBase binding{nullptr};
    // A TemplateBinding, which reads back as nothing and can't be set again.
    bool templateBound = false;
};

struct ElementPropertyCustomizationState {
    std::optional<OriginalValue> originalValue;
    // The most recently applied value, re-pushed by the per-DP property-
    // changed callback when something external (animation, system Setter)
    // overrides it. Although PropertyOverrideValue's variant declares a
    // DynamicStyleTemplate arm, customValue here is always either IInspectable
    // or XamlBlurBrushParams in practice -- dynamic styles get resolved into
    // one of those before being stored, and the source template lives
    // separately in `dynamicTemplate` below.
    std::optional<PropertyOverrideValue> customValue;
    // The value SetOrClearValue wrote for customValue, or XAML's animation copy
    // of it, which is what a write by something else is told apart from.
    winrt::Windows::Foundation::IInspectable lastAppliedValue{nullptr};
    int64_t propertyChangedToken = 0;
    // Source template for dynamic styles whose value contains `{{...}}`
    // substitutions; re-evaluated whenever a referenced variable changes, with
    // the resolved result written back into `customValue`. Empty for static
    // styles.
    std::optional<DynamicStyleTemplate> dynamicTemplate;
    // Style variables this property's value depends on, each with the capture
    // that supplied it. Populated alongside `dynamicTemplate`; empty for static
    // styles.
    std::vector<StyleVariableDependency> variableDependencies;
    // Makes this property re-resolve on any change to any of its variables:
    // expansion aborts at the first failure, so the names past that point have
    // no recorded owner and a targeted propagation would never reach them.
    bool lastResolveFailed = false;
};

struct CapturePropertyCustomizationState {
    std::wstring varName;
    int64_t propertyChangedToken = 0;
};

struct ElementCustomizationStateForVisualStateGroup {
    std::unordered_map<DependencyProperty, ElementPropertyCustomizationState>
        propertyCustomizationStates;
    winrt::event_token visualStateGroupCurrentStateChangedToken;
};

struct StyleVariableState;

struct ElementCustomizationState {
    // Held for as long as the state is, as is each visual state group below:
    // what is registered on them can only be unregistered through them.
    FrameworkElement element{nullptr};

    // The registry of the XamlRoot the element was matched in, which it can
    // leave before its state is cleaned up.
    std::shared_ptr<StyleVariableState> styleVariableState;

    // Scores how close each capture of a style variable is to this element.
    // Only built for elements that capture or consume a variable.
    std::shared_ptr<ElementTreeNode> treeNode;

    // Capture state lives at the element level: capture rules (`Prop=>Var`) are
    // intentionally not visual-state-aware (the parser rejects `@VisualState`
    // on them), and a single element observed by multiple targets with
    // different VSGs should still only register one
    // RegisterPropertyChangedCallback per DP and one SizeChanged subscription.
    std::unordered_map<DependencyProperty, CapturePropertyCustomizationState>
        captureCustomizationStates;

    // ActualWidth/ActualHeight (and other layout-driven DPs) do not fire
    // RegisterPropertyChangedCallback on UWP, so any element with capture rules
    // also subscribes to `FrameworkElement.SizeChanged` to pick up size
    // changes.
    winrt::event_token captureSizeChangedToken;

    // The group is null for rules without one. The callbacks registered for a
    // group find its state gone if they outlive it, and keep it alive while
    // they run, since applying a value can tear it down.
    std::list<std::pair<
        VisualStateGroup,
        std::shared_ptr<ElementCustomizationStateForVisualStateGroup>>>
        perVisualStateGroup;
};

thread_local std::unordered_map<ElementId, ElementCustomizationState>
    g_elementsCustomizationState;

// Empties a thread local container and frees its storage, which clear() keeps.
// A thread local isn't destroyed when the module is unloaded while its thread
// lives on, so what it still holds then is leaked.
template <typename T>
void ResetThreadLocal(T& container) {
    container = T{};
}

// A handle is an address, so a destroyed element can be replaced by one
// reporting the same handle, and an entry made for that predecessor must not
// name the new one. An entry holds its element until the diagnostics are made
// to release it, which never happens while the mod has state which needs it
// held, and only a weak reference after that. The weak reference isn't relied
// on any sooner: a XAML one stops resolving once the element's reference count
// drops to zero, even if the element survives that, as reported elements were
// seen to do.
struct ElementIdEntry {
    ElementId id = ElementId::None;
    wf::IInspectable element{nullptr};
    winrt::weak_ref<wf::IInspectable> weakElement;
};

thread_local std::unordered_map<InstanceHandle, ElementIdEntry> g_elementIds;
thread_local uint64_t g_lastElementId;

bool ElementIdEntryNames(ElementIdEntry const& entry,
                         wf::IInspectable const& element) {
    return entry.element ? entry.element == element
                         : entry.weakElement.get() == element;
}

ElementId GetOrCreateElementId(InstanceHandle handle,
                               wf::IInspectable const& element) {
    if (!handle || !element) {
        return ElementId::None;
    }

    auto& entry = g_elementIds[handle];
    if (entry.id == ElementId::None || !ElementIdEntryNames(entry, element)) {
        // A predecessor the diagnostics released reported no removal.
        if (entry.id != ElementId::None) {
            CleanupCustomizations(entry.id);
        }

        entry.id = static_cast<ElementId>(++g_lastElementId);

        winrt::weak_ref<wf::IInspectable> weakElement;
        try {
            weakElement = TryMakeWeak(element);
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }

        entry.weakElement = std::move(weakElement);
    }

    entry.element = element;
    return entry.id;
}

// By handle alone, for the element which is being reported as removed: it is
// the element the entry was made for, and a stale entry names something already
// destroyed, whose state is due for teardown either way.
ElementId FindElementId(InstanceHandle handle) {
    auto it = g_elementIds.find(handle);
    return it != g_elementIds.end() ? it->second.id : ElementId::None;
}

void ForgetElementId(InstanceHandle handle) {
    g_elementIds.erase(handle);
}

// For an element the diagnostics were just made to release. The entry stays,
// weakly, for as long as the element lives on.
void ReleaseElementIdEntry(InstanceHandle handle) {
    auto it = g_elementIds.find(handle);
    if (it == g_elementIds.end()) {
        return;
    }

    it->second.element = nullptr;
    if (!it->second.weakElement.get()) {
        ElementId elementId = it->second.id;
        g_elementIds.erase(it);
        CleanupCustomizations(elementId);
    }
}

// For an element about to get state that holds it. No removal is reported for
// an element the diagnostics were made to release, so that state would hold it
// for good, and the diagnostics are made to hold it again.
void EnsureElementHeld(wf::IInspectable const& element) {
    InstanceHandle handle;
    try {
        handle = HandleFromInspectable(element);
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        return;
    }

    auto it = g_elementIds.find(handle);
    if (it == g_elementIds.end() || it->second.element ||
        !ElementIdEntryNames(it->second, element)) {
        return;
    }

    auto visualTreeWatcher = GetVisualTreeWatcher();
    if (!visualTreeWatcher ||
        !visualTreeWatcher->TakeDiagnosticsReference(element)) {
        return;
    }

    Wh_Log(L"Holding released element %llu",
           static_cast<uint64_t>(it->second.id));
    it->second.element = element;
}

// Dead entries are reaped once the map grows past this, which is then set to
// twice the surviving size, making the sweep amortized O(1).
thread_local size_t g_elementIdsReapThreshold = 64;

// An element whose diagnostics reference was handed back is destroyed without a
// removal being reported for it, so what the mod keys by that element has to be
// found rather than told. A released entry whose weak reference no longer
// resolves names such an element, and is torn down the way its removal would
// have.
void ReapDeadElementIdsIfNeeded() {
    if (g_elementIds.size() < g_elementIdsReapThreshold) {
        return;
    }

    // Collected before anything is torn down: CleanupCustomizations runs XAML
    // work which can re-enter ApplyCustomizations and rehash the map.
    std::vector<std::pair<InstanceHandle, ElementId>> dead;
    for (const auto& [handle, entry] : g_elementIds) {
        if (!entry.element && !entry.weakElement.get()) {
            dead.push_back({handle, entry.id});
        }
    }

    if (!dead.empty()) {
        Wh_Log(L"Reaping %zu of %zu element ids", dead.size(),
               g_elementIds.size());
    }

    for (const auto& [handle, elementId] : dead) {
        CleanupCustomizations(elementId);
        g_elementIds.erase(handle);
    }

    g_elementIdsReapThreshold = std::max<size_t>(64, g_elementIds.size() * 2);
}

// The element's spine node. An element can be matched before its subtree is
// attached, in which case the eager build in ApplyCustomizations interns a
// spine that stops at a placeholder root; re-checked on every use so it's
// rebuilt once the subtree is actually in the tree.
ElementTreeNode* EnsureElementTreeNode(
    ElementCustomizationState& elementCustomizationState) {
    if (!elementCustomizationState.treeNode ||
        IsStaleSpine(*elementCustomizationState.treeNode)) {
        elementCustomizationState.treeNode =
            GetOrCreateElementTreeNode(elementCustomizationState.element);
    }

    return elementCustomizationState.treeNode.get();
}

// Mod-global style variable registry. Populated by `Property=>VarName` capture
// rules and consumed by `{{VarName}}` substitutions in other styles. Every
// capturing element gets its own entry, so a name stays defined until its last
// capture goes away, and a consumer reading the name resolves to whichever
// capture is closest to it in the visual tree.
struct StyleVariableValue {
    std::wstring stringForm;        // invariant-formatted text representation
    std::optional<double> numeric;  // only present when source was numeric
    // True for primitive captures whose `stringForm` is meaningful to insert
    // verbatim into a XAML attribute (numeric, boolean, string). False for
    // opaque types -- their stringForm is the captured class name, kept only
    // for diagnostics; bare-identifier substitution skips such variables.
    bool substitutable = false;
};

// One element's capture of a variable. FindElementPropertyOverrides dedupes
// captures by name, so (name, elementId) identifies an entry.
struct StyleVariableCapture {
    ElementId elementId;
    StyleVariableValue value;
};

struct StyleVariableConsumer {
    ElementId elementId;
    DependencyProperty property{nullptr};
    // Each consumer remembers its own fallbackClassName so that propagation can
    // re-resolve dynamic styles using the consumer's match-site context, not
    // the (potentially different) capturer's.
    std::wstring fallbackClassName;
};

// Per-XamlRoot scope for the style variable registry. Multiple taskbars on one
// UI thread each have their own XamlRoot; keying by XamlRoot prevents
// `Property=>Var` captures on one taskbar from being substituted into
// `{{Var}}` on another. An entry is kept for as long as the state of an element
// matched in it, and the callbacks registered on such an element find it gone
// if they outlive it. std::list keeps a walk over the entries valid when a
// re-entrant lookup adds one.
struct StyleVariableState : std::enable_shared_from_this<StyleVariableState> {
    // Weak: the last reference to a XamlRoot can shut down the XAML core, which
    // mustn't happen from TLS destructors, under the loader lock.
    winrt::weak_ref<XamlRoot> xamlRoot;
    std::unordered_map<std::wstring, std::vector<StyleVariableCapture>>
        variables;
    std::unordered_map<std::wstring, std::vector<StyleVariableConsumer>>
        consumers;
    // How many entries the two maps above hold for each element. They're keyed
    // by variable name, so without this, asking whether an element appears in
    // either of them means walking every name.
    std::unordered_map<ElementId, size_t> elementRefs;
    // Elements whose captures are out of `variables` while they sit in a
    // recycled repeater item. See RefreshRecycledItemCaptures.
    std::unordered_set<ElementId> withdrawnCaptureOwners;
};

void AddStyleVariableElementRef(StyleVariableState* state,
                                ElementId elementId) {
    state->elementRefs[elementId]++;
}

void ReleaseStyleVariableElementRefs(StyleVariableState* state,
                                     ElementId elementId,
                                     size_t count) {
    if (!count) {
        return;
    }

    auto it = state->elementRefs.find(elementId);
    if (it == state->elementRefs.end()) {
        return;
    }

    if (it->second > count) {
        it->second -= count;
    } else {
        state->elementRefs.erase(it);
    }
}

thread_local std::list<std::shared_ptr<StyleVariableState>>
    g_styleVariableState;

// Non-zero while a frame is holding a StyleVariableState*. Suppresses reaping,
// which would otherwise free the entry out from under that frame: applying or
// restoring a style runs arbitrary XAML work that can re-enter and reap.
thread_local int g_styleVariableStatePinDepth;

struct StyleVariableStatePin {
    StyleVariableStatePin() { g_styleVariableStatePinDepth++; }
    ~StyleVariableStatePin() { g_styleVariableStatePinDepth--; }
    StyleVariableStatePin(const StyleVariableStatePin&) = delete;
    StyleVariableStatePin& operator=(const StyleVariableStatePin&) = delete;
};

// Non-zero while PropagateStyleVariableChange is running, so nested calls queue
// instead of recursing. Separate from the pin above: a propagation started from
// a pinned but non-propagating frame must run, not queue with nobody to drain
// it.
thread_local int g_styleVariablePropagationDepth;

struct PendingStyleVariablePropagation {
    StyleVariableState* state;
    std::wstring varName;
    std::optional<ElementId> changedOwner;

    bool operator==(const PendingStyleVariablePropagation&) const = default;
};

// Propagations queued while another one is running, drained by the outermost
// PropagateStyleVariableChange frame. Not kept per-StyleVariableState: a nested
// propagation can target a different XamlRoot than the outer frame's, and that
// queue still has to be drained.
thread_local std::vector<PendingStyleVariablePropagation>
    g_pendingStyleVariablePropagations;

// Drops the entries nothing but the list refers to.
void ReapStyleVariableStates() {
    if (g_styleVariableStatePinDepth == 0) {
        g_styleVariableState.remove_if(
            [](std::shared_ptr<StyleVariableState> const& entry) {
                return entry.use_count() == 1;
            });
    }
}

// Look up (or create) the entry for a XamlRoot.
StyleVariableState* GetStyleVariableState(XamlRoot const& xamlRoot) {
    if (!xamlRoot) {
        return nullptr;
    }
    for (auto& entry : g_styleVariableState) {
        if (entry->xamlRoot.get() == xamlRoot) {
            return entry.get();
        }
    }
    auto& fresh = g_styleVariableState.emplace_back(
        std::make_shared<StyleVariableState>());
    fresh->xamlRoot = xamlRoot;
    return fresh.get();
}

// Convenience for entry points that have a FrameworkElement. Returns nullptr
// if the element is detached (no XamlRoot yet).
StyleVariableState* GetStyleVariableState(FrameworkElement const& element) {
    if (!element) {
        return nullptr;
    }
    XamlRoot xamlRoot{nullptr};
    try {
        xamlRoot = element.XamlRoot();
    } catch (...) {
        // Defensive: detached elements may throw on XamlRoot().
    }
    return GetStyleVariableState(xamlRoot);
}

thread_local bool g_elementPropertyModifying;

thread_local std::list<
    std::pair<winrt::weak_ref<DependencyObject>,
              winrt::Windows::Foundation::IAsyncOperation<bool>>>
    g_delayedBackgroundFillSet;

enum class ResourceVariableTheme {
    None,
    Dark,
    Light,
};

enum class ResourceVariableType {
    String,
    Xaml,
    ThemeResourceReference,
};

struct ResourceVariableEntry {
    std::wstring key;
    std::wstring value;
    ResourceVariableTheme theme;
    ResourceVariableType type;
};

thread_local std::vector<ResourceVariableEntry> g_resourceVariables;

// Track original resource values for restoration (per-thread since
// Application::Current().Resources() is per-thread).
thread_local std::unordered_map<std::wstring,
                                winrt::Windows::Foundation::IInspectable>
    g_originalResourceValues;

// Track our merged theme dictionary for cleanup (per-thread).
thread_local ResourceDictionary g_resourceVariablesThemeDict{nullptr};
thread_local bool g_resourceVariablesThemeDictMerged;

// The application resources that the resource variables were merged into
// (per-thread).
thread_local ResourceDictionary g_resourceVariablesTargetResources{nullptr};

// For listening to theme color changes (per-thread).
thread_local winrt::Windows::UI::ViewManagement::UISettings g_uiSettings{
    nullptr};
thread_local winrt::event_token g_colorValuesChangedToken;

// Per-XamlRoot state for the click-through taskbar option. Each taskbar
// (primary and per secondary monitor) has its own XamlRoot on the shared UI
// thread, and is clipped independently via SetWindowRgn. Identity is tracked
// via weak_ref so a destroyed XamlRoot's slot cannot be confused with a new one
// at the same address. std::list is used so the ClickThroughTaskbarState*
// returned by GetClickThroughState stays valid even if a reentrant XAML call
// adds or reaps entries while the pointer is in use.
struct ClickThroughTaskbarState {
    winrt::weak_ref<XamlRoot> xamlRoot;
    // The XAML island's native window, from IDesktopWindowXamlSourceNative. Its
    // GA_ROOT ancestor is the top-level taskbar window the region is applied
    // to.
    HWND islandHwnd = nullptr;
    winrt::weak_ref<FrameworkElement> taskbarFrame;
    winrt::weak_ref<FrameworkElement> systemTrayFrame;
    FrameworkElement::LayoutUpdated_revoker layoutUpdatedRevoker;
    // Quantized signature of the last applied region, to skip redundant work on
    // the frequent LayoutUpdated event.
    std::vector<long long> lastRegionSignature;
};

thread_local std::list<ClickThroughTaskbarState> g_clickThroughTaskbarState;

// Bounding box of the window region last applied, per top-level taskbar
// window. Tells whether the current region is still ours: Explorer can clear or
// replace it with no XAML layout change, e.g. on an auto-hide toggle, which the
// signature can't see. Keyed by window, which outlives the XamlRoot when the
// island is rebuilt.
thread_local std::unordered_map<HWND, RECT> g_clickThroughAppliedRgnBoxes;

// Look up (or create) the entry for a live XamlRoot. Reaps any entries whose
// XamlRoot has been destroyed before searching, so a recycled address cannot
// collide with a stale entry.
ClickThroughTaskbarState* GetClickThroughState(XamlRoot const& xamlRoot) {
    if (!xamlRoot) {
        return nullptr;
    }
    g_clickThroughTaskbarState.remove_if(
        [](ClickThroughTaskbarState const& entry) {
            return !entry.xamlRoot.get();
        });
    for (auto& entry : g_clickThroughTaskbarState) {
        if (entry.xamlRoot.get() == xamlRoot) {
            return &entry;
        }
    }
    auto& fresh = g_clickThroughTaskbarState.emplace_back();
    fresh.xamlRoot = xamlRoot;
    return &fresh;
}

// Tracks XAML island roots (DesktopWindowXamlSource) seen for click-through, so
// the island's native window can be matched to a taskbar's XamlRoot. Needed
// because a freshly created island (e.g. a secondary taskbar attached after the
// mod loaded) reports its root before the content/XamlRoot is ready, so the
// association has to be resolved lazily once the frames lay out.
struct ClickThroughIslandRoot {
    winrt::weak_ref<wuxh::DesktopWindowXamlSource> source;
    HWND islandHwnd = nullptr;
};

thread_local std::list<ClickThroughIslandRoot> g_clickThroughIslandRoots;

// Top-level taskbar windows subclassed for click-through, tracked so each is
// subclassed once and released on cleanup. The subclass reapplies the clip
// region as soon as the window moves or is shown (e.g. an auto-hidden taskbar
// sliding into view), since Explorer resets the region across auto-hide state
// changes and the XAML LayoutUpdated event can lag well behind that.
thread_local std::unordered_set<HWND> g_clickThroughSubclassedWindows;

thread_local bool g_applyingClickThroughRegion = false;

// Find the island native window whose root content shares the given XamlRoot.
// Reaps entries whose source has been destroyed. Returns nullptr if not found
// yet (the island's content may not be attached at the time of the call).
HWND ResolveClickThroughIslandHwnd(XamlRoot const& xamlRoot) {
    g_clickThroughIslandRoots.remove_if(
        [](ClickThroughIslandRoot const& entry) {
            return !entry.source.get();
        });
    for (auto& entry : g_clickThroughIslandRoots) {
        auto source = entry.source.get();
        if (!source) {
            continue;
        }
        auto content = source.Content();
        if (!content) {
            continue;
        }
        XamlRoot contentXamlRoot = nullptr;
        try {
            contentXamlRoot = content.XamlRoot();
        } catch (...) {
        }
        if (contentXamlRoot && contentXamlRoot == xamlRoot) {
            return entry.islandHwnd;
        }
    }
    return nullptr;
}

// `bound` is set when the value is read through a binding or a TemplateBinding,
// or is an explicit null.
winrt::Windows::Foundation::IInspectable ReadLocalValueWithWorkaround(
    DependencyObject elementDo,
    DependencyProperty property,
    bool* bound = nullptr) {
    if (bound) {
        *bound = false;
    }

    auto value = elementDo.ReadLocalValue(property);
    if (!value || value.try_as<Data::BindingExpressionBase>()) {
        // A TemplateBinding reads as null, or for some properties such as
        // CornerRadius as a BindingExpressionBase, and a Binding reads as a
        // BindingExpression. None of these writes back the bound value, which
        // is the base value. An explicit null has a null base value.
        Wh_Log(L"ReadLocalValue returned %s, using GetAnimationBaseValue",
               value ? winrt::get_class_name(value).c_str() : L"null");
        value = elementDo.GetAnimationBaseValue(property);
        if (bound) {
            *bound = true;
        }
    } else if (value == DependencyProperty::UnsetValue()) {
        // A Grid's definitions, and transitions which markup lists without
        // naming the collection type, are in a collection which isn't a local
        // value, and clearing the property would leave the element without
        // them.
        auto effectiveValue = elementDo.GetValue(property);
        if (effectiveValue.try_as<Controls::ColumnDefinitionCollection>() ||
            effectiveValue.try_as<Controls::RowDefinitionCollection>() ||
            effectiveValue.try_as<Media::Animation::TransitionCollection>()) {
            Wh_Log(L"ReadLocalValue returned unset, using GetValue for %s",
                   winrt::get_class_name(effectiveValue).c_str());
            value = std::move(effectiveValue);
        }
    }

    Wh_Log(L"Read property value %s",
           value ? (value == DependencyProperty::UnsetValue()
                        ? L"(unset)"
                        : winrt::get_class_name(value).c_str())
                 : L"(null)");

    return value;
}

OriginalValue ReadOriginalValue(DependencyObject elementDo,
                                DependencyProperty property) {
    bool bound = false;
    OriginalValue original{
        ReadLocalValueWithWorkaround(elementDo, property, &bound)};
    if (!bound) {
        return original;
    }

    auto element = elementDo.try_as<FrameworkElement>();
    if (auto expression =
            element ? element.GetBindingExpression(property) : nullptr) {
        original.binding = expression.ParentBinding();
    } else {
        // A null is taken to be an explicit one, which a binding mustn't
        // replace.
        original.templateBound = original.value != nullptr;
    }

    return original;
}

// The name each property was given in the rules. XAML doesn't expose a
// DependencyProperty's name. Keyed by pointer, since a property lives for as
// long as XAML does.
std::unordered_map<void*, std::wstring> g_propertyNames;
SRWLOCK g_propertyNamesLock = SRWLOCK_INIT;

void RecordPropertyName(DependencyProperty const& property,
                        std::wstring_view name) {
    // Only names a binding path takes as they are, which an attached
    // property's isn't.
    if (name.empty() || name.find_first_of(L".:(") != name.npos) {
        return;
    }

    AcquireSRWLockExclusive(&g_propertyNamesLock);
    g_propertyNames.try_emplace(winrt::get_abi(property), name);
    ReleaseSRWLockExclusive(&g_propertyNamesLock);
}

std::wstring GetPropertyName(DependencyProperty const& property) {
    std::wstring name;
    AcquireSRWLockShared(&g_propertyNamesLock);
    if (auto it = g_propertyNames.find(winrt::get_abi(property));
        it != g_propertyNames.end()) {
        name = it->second;
    }
    ReleaseSRWLockShared(&g_propertyNamesLock);
    return name;
}

////////////////////////////////////////////////////////////////////////////////
// Noise generation
//
// Generates a tileable noise BMP in memory. Density controls the brightness
// distribution curve via a power function (lower density = sparser bright
// pixels). Opacity is handled downstream by the composition effect graph.

// The last stream generated, cached to avoid regenerating when density hasn't
// changed. The cached stream is never read directly; callers get independent
// clones via CloneStream() so they don't share a seek cursor.
thread_local float g_noiseStreamDensity =
    std::numeric_limits<float>::quiet_NaN();
thread_local winrt::Windows::Storage::Streams::InMemoryRandomAccessStream
    g_noiseStream{nullptr};

winrt::Windows::Storage::Streams::IRandomAccessStream CreateNoiseStream(
    float density) {
    if (density == g_noiseStreamDensity && g_noiseStream) {
        return g_noiseStream.CloneStream();
    }

    // Use 256x256 to minimize visible tiling seams.
    constexpr int kSize = 256;
    constexpr DWORD kBpp = 32;
    constexpr DWORD rowSize = kSize * (kBpp / 8);
    constexpr DWORD dataSize = rowSize * kSize;

    BITMAPFILEHEADER fileHeader{
        .bfType = 0x4D42,  // "BM"
        .bfSize =
            sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + dataSize,
        .bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER),
    };

    BITMAPINFOHEADER infoHeader{
        .biSize = sizeof(BITMAPINFOHEADER),
        .biWidth = kSize,
        .biHeight = kSize,
        .biPlanes = 1,
        .biBitCount = kBpp,
        .biSizeImage = dataSize,
    };

    std::vector<uint8_t> pixels(dataSize);

    // Precompute the density power curve as a lookup table so that
    // std::pow is called 256 times instead of once per pixel (65536).
    float safeDensity = std::clamp(density, 0.001f, 1.0f);
    float exponent = 1.0f / safeDensity;

    uint8_t lut[256];
    for (int i = 0; i < 256; i++) {
        lut[i] = static_cast<uint8_t>(std::pow(i / 255.0f, exponent) * 255.0f);
    }

    std::mt19937 rng(0);
    std::uniform_int_distribution<int> dist(0, 255);

    for (size_t i = 0; i < pixels.size(); i += 4) {
        uint8_t gray = lut[dist(rng)];

        // Fully opaque; opacity is applied downstream by ColorMatrixEffect.
        pixels[i] = gray;
        pixels[i + 1] = gray;
        pixels[i + 2] = gray;
        pixels[i + 3] = 255;
    }

    winrt::Windows::Storage::Streams::InMemoryRandomAccessStream stream;
    winrt::Windows::Storage::Streams::DataWriter writer(stream);
    writer.WriteBytes(winrt::array_view<const uint8_t>(
        reinterpret_cast<const uint8_t*>(&fileHeader), sizeof(fileHeader)));
    writer.WriteBytes(winrt::array_view<const uint8_t>(
        reinterpret_cast<const uint8_t*>(&infoHeader), sizeof(infoHeader)));
    writer.WriteBytes(pixels);
    writer.StoreAsync().get();
    writer.DetachStream();

    g_noiseStream = std::move(stream);
    g_noiseStreamDensity = density;

    return g_noiseStream.CloneStream();
}

// Blur background implementation, copied from TranslucentTB.
////////////////////////////////////////////////////////////////////////////////
// clang-format off
template <> inline constexpr winrt::guid winrt::impl::guid_v<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>{
    winrt::impl::guid_v<winrt::Windows::Foundation::IPropertyValue>
};

typedef enum MY_D2D1_GAUSSIANBLUR_OPTIMIZATION
{
    MY_D2D1_GAUSSIANBLUR_OPTIMIZATION_SPEED = 0,
    MY_D2D1_GAUSSIANBLUR_OPTIMIZATION_BALANCED = 1,
    MY_D2D1_GAUSSIANBLUR_OPTIMIZATION_QUALITY = 2,
    MY_D2D1_GAUSSIANBLUR_OPTIMIZATION_FORCE_DWORD = 0xffffffff

} MY_D2D1_GAUSSIANBLUR_OPTIMIZATION;

////////////////////////////////////////////////////////////////////////////////
// XamlBlurBrush.h
class XamlBlurBrush : public Media::XamlCompositionBrushBaseT<XamlBlurBrush>
{
public:
    XamlBlurBrush(UIElement element,
                  float blurAmount,
                  winrt::Windows::UI::Color tint,
                  std::optional<uint8_t> tintOpacity,
                  winrt::hstring tintThemeResourceKey,
                  std::optional<float> tintLuminosityOpacity,
                  std::optional<float> tintSaturation,
                  std::optional<float> noiseOpacity,
                  std::optional<float> noiseDensity,
                  std::optional<winrt::Windows::UI::Color> fallbackColor,
                  winrt::hstring fallbackThemeResourceKey);
    ~XamlBlurBrush();

    void OnConnected();
    void OnDisconnected();

private:
    void RefreshThemeTint();
    void RefreshFallbackColor();
    bool ShouldUseFallback() const;
    void RefreshBrush();
    wuc::CompositionBrush CreateEffectBrush();
    wuc::CompositionBrush CreateFallbackBrush();

    wuc::Compositor m_compositor;
    float m_blurAmount;
    winrt::Windows::UI::Color m_tint;
    std::optional<uint8_t> m_tintOpacity;
    winrt::hstring m_tintThemeResourceKey;
    std::optional<float> m_tintLuminosityOpacity;
    std::optional<float> m_tintSaturation;
    std::optional<float> m_noiseOpacity;
    std::optional<float> m_noiseDensity;
    std::optional<winrt::Windows::UI::Color> m_fallbackColor;
    winrt::hstring m_fallbackThemeResourceKey;
    Media::SolidColorBrush m_proxyBrush{nullptr};
    Media::SolidColorBrush m_fallbackProxyBrush{nullptr};
    winrt::weak_ref<FrameworkElement> m_weakProxyElement;
    winrt::hstring m_proxyKey;
    winrt::hstring m_fallbackProxyKey;
    winrt::Windows::UI::ViewManagement::UISettings m_uiSettings{nullptr};
    winrt::event_token m_advancedEffectsEnabledChangedToken{};
    winrt::event_token m_energySaverStatusChangedToken{};
    winrt::Windows::System::DispatcherQueue m_dispatcher{nullptr};
    HKEY m_powerKey{nullptr};
    HANDLE m_regNotifyEvent{nullptr};
    HANDLE m_regWaitHandle{nullptr};

    static void CALLBACK OnEnergySaverRegistryChanged(PVOID context,
                                                      BOOLEAN timerOrWaitFired);
};

////////////////////////////////////////////////////////////////////////////////
// windows.graphics.effects.interop.h
#ifndef BUILD_WINDOWS
namespace ABI {
#endif
namespace Windows {
namespace Graphics {
namespace Effects {

typedef interface IGraphicsEffectSource                         IGraphicsEffectSource;
typedef interface IGraphicsEffectD2D1Interop                    IGraphicsEffectD2D1Interop;


typedef enum GRAPHICS_EFFECT_PROPERTY_MAPPING
{
    GRAPHICS_EFFECT_PROPERTY_MAPPING_UNKNOWN,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORX,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORY,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORZ,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORW,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_RECT_TO_VECTOR4,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_RADIANS_TO_DEGREES,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_COLORMATRIX_ALPHA_MODE,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_COLOR_TO_VECTOR3,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_COLOR_TO_VECTOR4
} GRAPHICS_EFFECT_PROPERTY_MAPPING;

//+-----------------------------------------------------------------------------
//
//  Interface:
//      IGraphicsEffectD2D1Interop
//
//  Synopsis:
//      An interface providing a Interop counterpart to IGraphicsEffect
//      and allowing for metadata queries.
//
//------------------------------------------------------------------------------

#undef INTERFACE
#define INTERFACE IGraphicsEffectD2D1Interop
DECLARE_INTERFACE_IID_(IGraphicsEffectD2D1Interop, IUnknown, "2FC57384-A068-44D7-A331-30982FCF7177")
{
    STDMETHOD(GetEffectId)(
        _Out_ GUID * id
        ) PURE;

    STDMETHOD(GetNamedPropertyMapping)(
        LPCWSTR name,
        _Out_ UINT * index,
        _Out_ GRAPHICS_EFFECT_PROPERTY_MAPPING * mapping
        ) PURE;

    STDMETHOD(GetPropertyCount)(
        _Out_ UINT * count
        ) PURE;

    STDMETHOD(GetProperty)(
        UINT index,
        _Outptr_ winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue> ** value
        ) PURE;

    STDMETHOD(GetSource)(
        UINT index,
        _Outptr_ IGraphicsEffectSource ** source
        ) PURE;

    STDMETHOD(GetSourceCount)(
        _Out_ UINT * count
        ) PURE;
};


} // namespace Effects
} // namespace Graphics
} // namespace Windows
#ifndef BUILD_WINDOWS
} // namespace ABI
#endif

template <> inline constexpr winrt::guid winrt::impl::guid_v<ABI::Windows::Graphics::Effects::IGraphicsEffectD2D1Interop>{
    0x2FC57384, 0xA068, 0x44D7, { 0xA3, 0x31, 0x30, 0x98, 0x2F, 0xCF, 0x71, 0x77 }
};


////////////////////////////////////////////////////////////////////////////////
// CompositeEffect.h
struct CompositeEffect : winrt::implements<CompositeEffect, wge::IGraphicsEffect, wge::IGraphicsEffectSource, awge::IGraphicsEffectD2D1Interop>
{
public:
    // IGraphicsEffectD2D1Interop
    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override;
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override;
    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override;
    HRESULT STDMETHODCALLTYPE GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override;

    // IGraphicsEffect
    winrt::hstring Name();
    void Name(winrt::hstring name);

    std::vector<wge::IGraphicsEffectSource> Sources;
    D2D1_COMPOSITE_MODE Mode = D2D1_COMPOSITE_MODE_SOURCE_OVER;
private:
    winrt::hstring m_name = L"CompositeEffect";
};

////////////////////////////////////////////////////////////////////////////////
// CompositeEffect.cpp
HRESULT CompositeEffect::GetEffectId(GUID* id) noexcept
{
    if (id == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *id = CLSID_D2D1Composite;
    return S_OK;
}

HRESULT CompositeEffect::GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept
{
    if (index == nullptr || mapping == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    const std::wstring_view nameView(name);
    if (nameView == L"Mode")
    {
        *index = D2D1_COMPOSITE_PROP_MODE;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }

    return E_INVALIDARG;
}

HRESULT CompositeEffect::GetPropertyCount(UINT* count) noexcept
{
    if (count == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *count = 1;
    return S_OK;
}

HRESULT CompositeEffect::GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept try
{
    if (value == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    switch (index)
    {
        case D2D1_COMPOSITE_PROP_MODE:
            *value = wf::PropertyValue::CreateUInt32((UINT32)Mode).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        default:
            return E_BOUNDS;
    }

    return S_OK;
}
catch (...)
{
    return winrt::to_hresult();
}

HRESULT CompositeEffect::GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept try
{
    if (source == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    winrt::copy_to_abi(Sources.at(index), *reinterpret_cast<void**>(source));
    return S_OK;
}
catch (...)
{
    return winrt::to_hresult();
}

HRESULT CompositeEffect::GetSourceCount(UINT* count) noexcept
{
    if (count == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *count = static_cast<UINT>(Sources.size());
    return S_OK;
}

winrt::hstring CompositeEffect::Name()
{
    return m_name;
}

void CompositeEffect::Name(winrt::hstring name)
{
    m_name = name;
}

////////////////////////////////////////////////////////////////////////////////
// FloodEffect.h
struct FloodEffect : winrt::implements<FloodEffect, wge::IGraphicsEffect, wge::IGraphicsEffectSource, awge::IGraphicsEffectD2D1Interop>
{
public:
    // IGraphicsEffectD2D1Interop
    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override;
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override;
    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override;
    HRESULT STDMETHODCALLTYPE GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override;

    // IGraphicsEffect
    winrt::hstring Name();
    void Name(winrt::hstring name);

    winrt::Windows::UI::Color Color{};
private:
    winrt::hstring m_name = L"FloodEffect";
};

////////////////////////////////////////////////////////////////////////////////
// FloodEffect.cpp
HRESULT FloodEffect::GetEffectId(GUID* id) noexcept
{
    if (id == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *id = CLSID_D2D1Flood;
    return S_OK;
}

HRESULT FloodEffect::GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept
{
    if (index == nullptr || mapping == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    const std::wstring_view nameView(name);
    if (nameView == L"Color")
    {
        *index = D2D1_FLOOD_PROP_COLOR;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }

    return E_INVALIDARG;
}

HRESULT FloodEffect::GetPropertyCount(UINT* count) noexcept
{
    if (count == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *count = 1;
    return S_OK;
}

HRESULT FloodEffect::GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept try
{
    if (value == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    switch (index)
    {
        case D2D1_FLOOD_PROP_COLOR:
            *value = wf::PropertyValue::CreateSingleArray({
                Color.R / 255.0f,
                Color.G / 255.0f,
                Color.B / 255.0f,
                Color.A / 255.0f,
            }).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        default:
            return E_BOUNDS;
    }

    return S_OK;
}
catch (...)
{
    return winrt::to_hresult();
}

HRESULT FloodEffect::GetSource(UINT, awge::IGraphicsEffectSource** source) noexcept
{
    if (source == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    return E_BOUNDS;
}

HRESULT FloodEffect::GetSourceCount(UINT* count) noexcept
{
    if (count == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *count = 0;
    return S_OK;
}

winrt::hstring FloodEffect::Name()
{
    return m_name;
}

void FloodEffect::Name(winrt::hstring name)
{
    m_name = name;
}

////////////////////////////////////////////////////////////////////////////////
// BorderEffect.h
struct BorderEffect : winrt::implements<BorderEffect, wge::IGraphicsEffect, wge::IGraphicsEffectSource, awge::IGraphicsEffectD2D1Interop>
{
public:
    // IGraphicsEffectD2D1Interop
    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override;
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override;
    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override;
    HRESULT STDMETHODCALLTYPE GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override;

    // IGraphicsEffect
    winrt::hstring Name();
    void Name(winrt::hstring name);

    wge::IGraphicsEffectSource Source{nullptr};
    D2D1_BORDER_EDGE_MODE ExtendX = D2D1_BORDER_EDGE_MODE_WRAP;
    D2D1_BORDER_EDGE_MODE ExtendY = D2D1_BORDER_EDGE_MODE_WRAP;
private:
    winrt::hstring m_name = L"BorderEffect";
};

////////////////////////////////////////////////////////////////////////////////
// BorderEffect.cpp
HRESULT BorderEffect::GetEffectId(GUID* id) noexcept
{
    if (!id)
    {
        return E_INVALIDARG;
    }

    *id = CLSID_D2D1Border;
    return S_OK;
}

HRESULT BorderEffect::GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept
{
    if (!index || !mapping)
    {
        return E_INVALIDARG;
    }

    const std::wstring_view nameView(name);
    if (nameView == L"ExtendX")
    {
        *index = D2D1_BORDER_PROP_EDGE_MODE_X;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }

    if (nameView == L"ExtendY")
    {
        *index = D2D1_BORDER_PROP_EDGE_MODE_Y;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }

    return E_INVALIDARG;
}

HRESULT BorderEffect::GetPropertyCount(UINT* count) noexcept
{
    if (!count)
    {
        return E_INVALIDARG;
    }

    *count = 2;
    return S_OK;
}

HRESULT BorderEffect::GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept try
{
    if (!value)
    {
        return E_INVALIDARG;
    }

    switch (index)
    {
        case D2D1_BORDER_PROP_EDGE_MODE_X:
            *value = wf::PropertyValue::CreateUInt32((UINT32)ExtendX).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        case D2D1_BORDER_PROP_EDGE_MODE_Y:
            *value = wf::PropertyValue::CreateUInt32((UINT32)ExtendY).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        default:
            return E_BOUNDS;
    }

    return S_OK;
}
catch (...)
{
    return winrt::to_hresult();
}

HRESULT BorderEffect::GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept
{
    if (!source)
    {
        return E_INVALIDARG;
    }

    if (index == 0 && Source)
    {
        winrt::copy_to_abi(Source, *reinterpret_cast<void**>(source));
        return S_OK;
    }

    return E_BOUNDS;
}

HRESULT BorderEffect::GetSourceCount(UINT* count) noexcept
{
    if (!count)
    {
        return E_INVALIDARG;
    }

    *count = 1;
    return S_OK;
}

winrt::hstring BorderEffect::Name()
{
    return m_name;
}

void BorderEffect::Name(winrt::hstring name)
{
    m_name = name;
}

////////////////////////////////////////////////////////////////////////////////
// GaussianBlurEffect.h
struct GaussianBlurEffect : winrt::implements<GaussianBlurEffect, wge::IGraphicsEffect, wge::IGraphicsEffectSource, awge::IGraphicsEffectD2D1Interop>
{
public:
    // IGraphicsEffectD2D1Interop
    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override;
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override;
    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override;
    HRESULT STDMETHODCALLTYPE GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override;

    // IGraphicsEffect
    winrt::hstring Name();
    void Name(winrt::hstring name);

    wge::IGraphicsEffectSource Source;

    float BlurAmount = 3.0f;
    MY_D2D1_GAUSSIANBLUR_OPTIMIZATION Optimization = MY_D2D1_GAUSSIANBLUR_OPTIMIZATION_BALANCED;
    D2D1_BORDER_MODE BorderMode = D2D1_BORDER_MODE_SOFT;
private:
    winrt::hstring m_name = L"GaussianBlurEffect";
};

////////////////////////////////////////////////////////////////////////////////
// GaussianBlurEffect.cpp
HRESULT GaussianBlurEffect::GetEffectId(GUID* id) noexcept
{
    if (id == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *id = CLSID_D2D1GaussianBlur;
    return S_OK;
}

HRESULT GaussianBlurEffect::GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept
{
    if (index == nullptr || mapping == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    const std::wstring_view nameView(name);
    if (nameView == L"BlurAmount")
    {
        *index = D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }
    else if (nameView == L"Optimization")
    {
        *index = D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }
    else if (nameView == L"BorderMode")
    {
        *index = D2D1_GAUSSIANBLUR_PROP_BORDER_MODE;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }

    return E_INVALIDARG;
}

HRESULT GaussianBlurEffect::GetPropertyCount(UINT* count) noexcept
{
    if (count == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *count = 3;
    return S_OK;
}

HRESULT GaussianBlurEffect::GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept try
{
    if (value == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    switch (index)
    {
        case D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION:
            *value = wf::PropertyValue::CreateSingle(BlurAmount).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        case D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION:
            *value = wf::PropertyValue::CreateUInt32((UINT32)Optimization).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        case D2D1_GAUSSIANBLUR_PROP_BORDER_MODE:
            *value = wf::PropertyValue::CreateUInt32((UINT32)BorderMode).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        default:
            return E_BOUNDS;
    }

    return S_OK;
}
catch (...)
{
    return winrt::to_hresult();
}

HRESULT GaussianBlurEffect::GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept
{
    if (source == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    if (index == 0)
    {
        winrt::copy_to_abi(Source, *reinterpret_cast<void**>(source));
        return S_OK;
    }
    else
    {
        return E_BOUNDS;
    }
}

HRESULT GaussianBlurEffect::GetSourceCount(UINT* count) noexcept
{
    if (count == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *count = 1;
    return S_OK;
}

winrt::hstring GaussianBlurEffect::Name()
{
    return m_name;
}

void GaussianBlurEffect::Name(winrt::hstring name)
{
    m_name = name;
}

////////////////////////////////////////////////////////////////////////////////
// ColorMatrixEffect.h
struct ColorMatrixEffect : winrt::implements<ColorMatrixEffect, wge::IGraphicsEffect, wge::IGraphicsEffectSource, awge::IGraphicsEffectD2D1Interop>
{
public:
    // IGraphicsEffectD2D1Interop
    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override;
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override;
    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override;
    HRESULT STDMETHODCALLTYPE GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override;

    // IGraphicsEffect
    winrt::hstring Name();
    void Name(winrt::hstring name);

    wge::IGraphicsEffectSource Source{nullptr};

    // D2D1_MATRIX_5X4_F: 5 rows x 4 columns (20 floats), initialized to identity.
    float Matrix[20] = {
        1, 0, 0, 0,
        0, 1, 0, 0,
        0, 0, 1, 0,
        0, 0, 0, 1,
        0, 0, 0, 0,
    };

    uint32_t AlphaMode = D2D1_COLORMATRIX_ALPHA_MODE_PREMULTIPLIED;
    bool ClampOutput = false;
private:
    winrt::hstring m_name = L"ColorMatrixEffect";
};

////////////////////////////////////////////////////////////////////////////////
// ColorMatrixEffect.cpp
HRESULT ColorMatrixEffect::GetEffectId(GUID* id) noexcept
{
    if (!id)
    {
        return E_INVALIDARG;
    }

    *id = CLSID_D2D1ColorMatrix;
    return S_OK;
}

HRESULT ColorMatrixEffect::GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept
{
    if (!index || !mapping)
    {
        return E_INVALIDARG;
    }

    const std::wstring_view nameView(name);
    if (nameView == L"ColorMatrix")
    {
        *index = D2D1_COLORMATRIX_PROP_COLOR_MATRIX;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }

    if (nameView == L"AlphaMode")
    {
        *index = D2D1_COLORMATRIX_PROP_ALPHA_MODE;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }

    if (nameView == L"ClampOutput")
    {
        *index = D2D1_COLORMATRIX_PROP_CLAMP_OUTPUT;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }

    return E_INVALIDARG;
}

HRESULT ColorMatrixEffect::GetPropertyCount(UINT* count) noexcept
{
    if (!count)
    {
        return E_INVALIDARG;
    }

    *count = 3;
    return S_OK;
}

HRESULT ColorMatrixEffect::GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept try
{
    if (!value)
    {
        return E_INVALIDARG;
    }

    switch (index)
    {
        case D2D1_COLORMATRIX_PROP_COLOR_MATRIX:
            *value = wf::PropertyValue::CreateSingleArray(
                winrt::array_view<const float>(Matrix, Matrix + 20)
            ).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        case D2D1_COLORMATRIX_PROP_ALPHA_MODE:
            *value = wf::PropertyValue::CreateUInt32(AlphaMode).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        case D2D1_COLORMATRIX_PROP_CLAMP_OUTPUT:
            *value = wf::PropertyValue::CreateBoolean(ClampOutput).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        default:
            return E_BOUNDS;
    }

    return S_OK;
}
catch (...)
{
    return winrt::to_hresult();
}

HRESULT ColorMatrixEffect::GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept
{
    if (!source)
    {
        return E_INVALIDARG;
    }

    if (index == 0 && Source)
    {
        winrt::copy_to_abi(Source, *reinterpret_cast<void**>(source));
        return S_OK;
    }

    return E_BOUNDS;
}

HRESULT ColorMatrixEffect::GetSourceCount(UINT* count) noexcept
{
    if (!count)
    {
        return E_INVALIDARG;
    }

    *count = 1;
    return S_OK;
}

winrt::hstring ColorMatrixEffect::Name()
{
    return m_name;
}

void ColorMatrixEffect::Name(winrt::hstring name)
{
    m_name = name;
}

////////////////////////////////////////////////////////////////////////////////
// XamlBlurBrush.cpp
XamlBlurBrush::XamlBlurBrush(UIElement element,
                             float blurAmount,
                             winrt::Windows::UI::Color tint,
                             std::optional<uint8_t> tintOpacity,
                             winrt::hstring tintThemeResourceKey,
                             std::optional<float> tintLuminosityOpacity,
                             std::optional<float> tintSaturation,
                             std::optional<float> noiseOpacity,
                             std::optional<float> noiseDensity,
                             std::optional<winrt::Windows::UI::Color> fallbackColor,
                             winrt::hstring fallbackThemeResourceKey) :
    m_compositor(wuxh::ElementCompositionPreview::GetElementVisual(element)
                     .Compositor()),
    m_blurAmount(blurAmount),
    m_tint(tint),
    m_tintOpacity(tintOpacity),
    m_tintThemeResourceKey(std::move(tintThemeResourceKey)),
    m_tintLuminosityOpacity(tintLuminosityOpacity),
    m_tintSaturation(tintSaturation),
    m_noiseOpacity(noiseOpacity),
    m_noiseDensity(noiseDensity),
    m_fallbackColor(fallbackColor),
    m_fallbackThemeResourceKey(std::move(fallbackThemeResourceKey))
{
    auto fe = element.try_as<FrameworkElement>();

    auto createProxy = [&](winrt::hstring const& themeResourceKey)
        -> Media::SolidColorBrush
    {
        if (!fe)
        {
            return nullptr;
        }
        std::wstring xaml =
            L"<SolidColorBrush"
            L" xmlns=\"http://schemas.microsoft.com/winfx/2006/xaml/"
            L"presentation\""
            L" Color=\"{ThemeResource " +
            std::wstring(themeResourceKey) + L"}\"/>";
        try
        {
            return Markup::XamlReader::Load(winrt::hstring(xaml))
                .try_as<Media::SolidColorBrush>();
        }
        catch (winrt::hresult_error const& ex)
        {
            Wh_Log(L"Failed to create proxy brush: %08X", ex.code());
            return nullptr;
        }
    };

    static std::atomic<uint64_t> s_proxyCounter{0};

    if (!m_tintThemeResourceKey.empty())
    {
        if (auto proxyBrush = createProxy(m_tintThemeResourceKey))
        {
            auto proxyKey = winrt::hstring(
                L"__WhBlurProxy_" +
                std::to_wstring(++s_proxyCounter));
            fe.Resources().Insert(
                winrt::box_value(proxyKey), proxyBrush);
            m_proxyBrush = proxyBrush;
            m_weakProxyElement = winrt::make_weak(fe);
            m_proxyKey = proxyKey;
            Wh_Log(L"Tint proxy brush for %s inserted with key %s",
                   m_tintThemeResourceKey.c_str(),
                   proxyKey.c_str());
        }

        if (m_proxyBrush)
        {
            m_proxyBrush.RegisterPropertyChangedCallback(
                Media::SolidColorBrush::ColorProperty(),
                [weakThis = get_weak()](auto&&, auto&&)
                {
                    if (auto self = weakThis.get())
                    {
                        Wh_Log(L"Tint theme color changed");
                        self->RefreshBrush();
                    }
                });
        }
    }

    if (!m_fallbackThemeResourceKey.empty())
    {
        if (auto proxyBrush = createProxy(m_fallbackThemeResourceKey))
        {
            auto proxyKey = winrt::hstring(
                L"__WhBlurFallbackProxy_" +
                std::to_wstring(++s_proxyCounter));
            fe.Resources().Insert(
                winrt::box_value(proxyKey), proxyBrush);
            m_fallbackProxyBrush = proxyBrush;
            if (!m_weakProxyElement.get())
            {
                m_weakProxyElement = winrt::make_weak(fe);
            }
            m_fallbackProxyKey = proxyKey;
            Wh_Log(L"Fallback proxy brush for %s inserted with key %s",
                   m_fallbackThemeResourceKey.c_str(),
                   proxyKey.c_str());
        }

        if (m_fallbackProxyBrush)
        {
            m_fallbackProxyBrush.RegisterPropertyChangedCallback(
                Media::SolidColorBrush::ColorProperty(),
                [weakThis = get_weak()](auto&&, auto&&)
                {
                    if (auto self = weakThis.get())
                    {
                        Wh_Log(L"Fallback theme color changed");
                        self->RefreshBrush();
                    }
                });
        }
    }

    if (m_fallbackColor || !m_fallbackThemeResourceKey.empty())
    {
        m_dispatcher =
            winrt::Windows::System::DispatcherQueue::GetForCurrentThread();

        try
        {
            m_uiSettings = winrt::Windows::UI::ViewManagement::UISettings();
            auto dispatcher = m_dispatcher;
            m_advancedEffectsEnabledChangedToken =
                m_uiSettings.AdvancedEffectsEnabledChanged(
                    [weakThis = get_weak(), dispatcher](auto&&, auto&&)
                    {
                        dispatcher.TryEnqueue([weakThis]
                        {
                            if (auto self = weakThis.get())
                            {
                                Wh_Log(L"AdvancedEffectsEnabled changed");
                                self->RefreshBrush();
                            }
                        });
                    });
            m_energySaverStatusChangedToken =
                winrt::Windows::System::Power::PowerManager::
                    EnergySaverStatusChanged(
                        [weakThis = get_weak(), dispatcher](auto&&, auto&&)
                        {
                            dispatcher.TryEnqueue([weakThis]
                            {
                                if (auto self = weakThis.get())
                                {
                                    Wh_Log(L"EnergySaverStatus changed");
                                    self->RefreshBrush();
                                }
                            });
                        });
        }
        catch (winrt::hresult_error const& ex)
        {
            Wh_Log(L"Failed to register fallback state listeners: %08X",
                   ex.code());
        }

        // Watch HKLM\SYSTEM\CurrentControlSet\Control\Power for changes to
        // EnergySaverState. On Windows 11 24H2+ neither the WinRT
        // PowerManager.EnergySaverStatus property nor the Win32
        // GetSystemPowerStatus.SystemStatusFlag flag reliably reflects the
        // "Always use energy saver" setting; the registry value is the only
        // signal that updates in that case. The wait callback re-arms the
        // notification and posts a brush refresh on the UI thread.
        LONG regStatus = RegOpenKeyExW(
            HKEY_LOCAL_MACHINE,
            L"SYSTEM\\CurrentControlSet\\Control\\Power", 0, KEY_NOTIFY,
            &m_powerKey);
        if (regStatus == ERROR_SUCCESS)
        {
            m_regNotifyEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
            if (m_regNotifyEvent)
            {
                regStatus = RegNotifyChangeKeyValue(m_powerKey, FALSE,
                                                   REG_NOTIFY_CHANGE_LAST_SET,
                                                   m_regNotifyEvent, TRUE);
                if (regStatus == ERROR_SUCCESS)
                {
                    if (!RegisterWaitForSingleObject(
                            &m_regWaitHandle, m_regNotifyEvent,
                            OnEnergySaverRegistryChanged, this, INFINITE,
                            WT_EXECUTEINWAITTHREAD))
                    {
                        Wh_Log(L"RegisterWaitForSingleObject failed: %lu",
                               GetLastError());
                        m_regWaitHandle = nullptr;
                    }
                }
                else
                {
                    Wh_Log(L"RegNotifyChangeKeyValue failed: %ld", regStatus);
                    CloseHandle(m_regNotifyEvent);
                    m_regNotifyEvent = nullptr;
                    RegCloseKey(m_powerKey);
                    m_powerKey = nullptr;
                }
            }
            else
            {
                Wh_Log(L"CreateEvent failed: %lu", GetLastError());
                RegCloseKey(m_powerKey);
                m_powerKey = nullptr;
            }
        }
        else
        {
            Wh_Log(L"RegOpenKeyEx for Power key failed: %ld", regStatus);
        }
    }
}

void CALLBACK XamlBlurBrush::OnEnergySaverRegistryChanged(PVOID context,
                                                          BOOLEAN)
{
    auto* self = static_cast<XamlBlurBrush*>(context);

    // Re-arm before dispatching so a rapid second change isn't dropped.
    if (self->m_powerKey && self->m_regNotifyEvent)
    {
        RegNotifyChangeKeyValue(self->m_powerKey, FALSE,
                                REG_NOTIFY_CHANGE_LAST_SET,
                                self->m_regNotifyEvent, TRUE);
    }

    if (self->m_dispatcher)
    {
        auto weakThis = self->get_weak();
        self->m_dispatcher.TryEnqueue([weakThis]
        {
            if (auto strongThis = weakThis.get())
            {
                Wh_Log(L"Power registry key changed, refreshing brush");
                strongThis->RefreshBrush();
            }
        });
    }
}

XamlBlurBrush::~XamlBlurBrush()
{
    // Tear down the registry watch first so no more callbacks can fire while
    // we close the underlying handles.
    if (m_regWaitHandle)
    {
        UnregisterWaitEx(m_regWaitHandle, INVALID_HANDLE_VALUE);
        m_regWaitHandle = nullptr;
    }
    if (m_regNotifyEvent)
    {
        CloseHandle(m_regNotifyEvent);
        m_regNotifyEvent = nullptr;
    }
    if (m_powerKey)
    {
        RegCloseKey(m_powerKey);
        m_powerKey = nullptr;
    }

    if (m_uiSettings && m_advancedEffectsEnabledChangedToken.value)
    {
        try
        {
            m_uiSettings.AdvancedEffectsEnabledChanged(
                m_advancedEffectsEnabledChangedToken);
        }
        catch (...)
        {
            Wh_Log(L"Error %08X", winrt::to_hresult());
        }
    }

    if (m_energySaverStatusChangedToken.value)
    {
        try
        {
            winrt::Windows::System::Power::PowerManager::
                EnergySaverStatusChanged(m_energySaverStatusChangedToken);
        }
        catch (...)
        {
            Wh_Log(L"Error %08X", winrt::to_hresult());
        }
    }

    if (auto element = m_weakProxyElement.get())
    {
        try
        {
            if (!m_proxyKey.empty())
            {
                element.Resources().Remove(winrt::box_value(m_proxyKey));
            }
            if (!m_fallbackProxyKey.empty())
            {
                element.Resources().Remove(
                    winrt::box_value(m_fallbackProxyKey));
            }
        }
        catch (...)
        {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"Error %08X", hr);
        }
    }
}

void XamlBlurBrush::OnConnected()
{
    if (!CompositionBrush())
    {
        RefreshThemeTint();
        RefreshFallbackColor();

        CompositionBrush(ShouldUseFallback() ? CreateFallbackBrush()
                                             : CreateEffectBrush());
    }
}

wuc::CompositionBrush XamlBlurBrush::CreateFallbackBrush()
{
    return m_compositor.CreateColorBrush(m_fallbackColor.value_or(m_tint));
}

wuc::CompositionBrush XamlBlurBrush::CreateEffectBrush()
{
    auto backdropBrush = m_compositor.CreateBackdropBrush();

    // Rec. 709 luma coefficients, used for saturation and luminosity.
    constexpr float kLumaR = 0.2126f;
    constexpr float kLumaG = 0.7152f;
    constexpr float kLumaB = 0.0722f;

    // 1. Blur
    auto blurEffect = winrt::make_self<GaussianBlurEffect>();
    blurEffect->Source = wuc::CompositionEffectSourceParameter(L"backdrop");
    blurEffect->BlurAmount = m_blurAmount;
    blurEffect->Name(L"BlurEffect");

    wge::IGraphicsEffectSource topOfStack = *blurEffect;

    // 2. Saturation (optional)
    if (m_tintSaturation && *m_tintSaturation != 1.0f)
    {
        float s = std::max(*m_tintSaturation, 0.0f);
        float invS = 1.0f - s;

        auto satMatrix = winrt::make_self<ColorMatrixEffect>();
        satMatrix->Source = topOfStack;

        // Standard saturation matrix: lerp between luminance and identity.
        auto& m = satMatrix->Matrix;
        m[0]  = invS * kLumaR + s; m[1]  = invS * kLumaR;     m[2]  = invS * kLumaR;     m[3]  = 0.0f;
        m[4]  = invS * kLumaG;     m[5]  = invS * kLumaG + s; m[6]  = invS * kLumaG;     m[7]  = 0.0f;
        m[8]  = invS * kLumaB;     m[9]  = invS * kLumaB;     m[10] = invS * kLumaB + s; m[11] = 0.0f;
        m[12] = 0.0f;              m[13] = 0.0f;              m[14] = 0.0f;              m[15] = 1.0f;

        satMatrix->Name(L"SaturationEffect");
        topOfStack = *satMatrix;
    }

    // 3. Luminosity (optional) - shifts pixel luminance towards the tint's
    // luminance, blended by the opacity factor.
    if (m_tintLuminosityOpacity && *m_tintLuminosityOpacity > 0.0f)
    {
        float op = std::clamp(*m_tintLuminosityOpacity, 0.0f, 1.0f);

        float tintLum = (m_tint.R / 255.0f) * kLumaR +
                        (m_tint.G / 255.0f) * kLumaG +
                        (m_tint.B / 255.0f) * kLumaB;

        auto lumMatrix = winrt::make_self<ColorMatrixEffect>();
        lumMatrix->Source = topOfStack;

        auto& m = lumMatrix->Matrix;
        m[0]  = 1.0f - (kLumaR * op); m[1]  = -(kLumaR * op);       m[2]  = -(kLumaR * op);       m[3]  = 0.0f;
        m[4]  = -(kLumaG * op);       m[5]  = 1.0f - (kLumaG * op); m[6]  = -(kLumaG * op);       m[7]  = 0.0f;
        m[8]  = -(kLumaB * op);       m[9]  = -(kLumaB * op);       m[10] = 1.0f - (kLumaB * op); m[11] = 0.0f;
        m[12] = 0.0f;                 m[13] = 0.0f;                 m[14] = 0.0f;                 m[15] = 1.0f;
        m[16] = tintLum * op;         m[17] = tintLum * op;         m[18] = tintLum * op;         m[19] = 0.0f;

        lumMatrix->Name(L"LuminosityBlend");
        topOfStack = *lumMatrix;
    }

    // 4. Noise overlay (optional) - procedural tiled noise with adjustable
    // density and opacity.
    wuc::CompositionSurfaceBrush noiseBrush{nullptr};
    if (m_noiseOpacity && *m_noiseOpacity > 0.0f)
    {
        float density = m_noiseDensity.value_or(1.0f);

        auto stream = CreateNoiseStream(density);
        auto surface =
            Media::LoadedImageSurface::StartLoadFromStream(stream);
        noiseBrush = m_compositor.CreateSurfaceBrush(surface);
        noiseBrush.Stretch(wuc::CompositionStretch::None);

        // Tile via border effect (wrap mode).
        auto borderEffect = winrt::make_self<BorderEffect>();
        borderEffect->Source =
            wuc::CompositionEffectSourceParameter(L"NoiseSource");

        // Scale all channels by opacity for premultiplied blending.
        float nOp = std::clamp(*m_noiseOpacity, 0.0f, 1.0f);

        auto opacityEffect = winrt::make_self<ColorMatrixEffect>();
        opacityEffect->Source = *borderEffect;
        // Matrix: Scale all channels by opacity (for premultiplied blending).
        opacityEffect->Matrix[0] = nOp;
        opacityEffect->Matrix[5] = nOp;
        opacityEffect->Matrix[10] = nOp;
        opacityEffect->Matrix[15] = nOp;
        opacityEffect->Name(L"NoiseOpacityEffect");

        // Composite noise over the current stack.
        auto noiseComposite = winrt::make_self<CompositeEffect>();
        noiseComposite->Mode = D2D1_COMPOSITE_MODE_SOURCE_OVER;
        noiseComposite->Sources.push_back(topOfStack);
        noiseComposite->Sources.push_back(*opacityEffect);
        noiseComposite->Name(L"NoiseComposite");
        topOfStack = *noiseComposite;
    }

    // 5. Tint (flood color composited over the stack).
    auto floodEffect = winrt::make_self<FloodEffect>();
    floodEffect->Color = m_tint;
    floodEffect->Name(L"FloodEffect");

    auto compositeEffect = winrt::make_self<CompositeEffect>();
    compositeEffect->Mode = D2D1_COMPOSITE_MODE_SOURCE_OVER;
    compositeEffect->Sources.push_back(topOfStack);
    compositeEffect->Sources.push_back(*floodEffect);

    auto factory = m_compositor.CreateEffectFactory(*compositeEffect);
    auto brush = factory.CreateBrush();

    brush.SetSourceParameter(L"backdrop", backdropBrush);

    // Bind the noise brush if we created one.
    if (noiseBrush)
    {
        brush.SetSourceParameter(L"NoiseSource", noiseBrush);
    }

    return brush;
}

void XamlBlurBrush::OnDisconnected()
{
    if (const auto brush = CompositionBrush())
    {
        brush.Close();
        CompositionBrush(nullptr);
    }
}

void XamlBlurBrush::RefreshThemeTint()
{
    if (!m_proxyBrush)
    {
        return;
    }

    m_tint = m_proxyBrush.Color();
    if (m_tintOpacity)
    {
        m_tint.A = *m_tintOpacity;
    }
}

void XamlBlurBrush::RefreshFallbackColor()
{
    if (!m_fallbackProxyBrush)
    {
        return;
    }

    m_fallbackColor = m_fallbackProxyBrush.Color();
}

bool XamlBlurBrush::ShouldUseFallback() const
{
    if (!m_fallbackColor && m_fallbackThemeResourceKey.empty())
    {
        return false;
    }

    // The HKLM\SYSTEM\CurrentControlSet\Control\Power\EnergySaverState value
    // is the only signal that consistently reflects "Always use energy saver"
    // on Windows 11 24H2+; the WinRT and Win32 power-status APIs can stay
    // stuck in the off state on those builds. 1 = enabled, 2 = disabled.
    bool energySaverActive = false;
    HKEY key{};
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE,
                      L"SYSTEM\\CurrentControlSet\\Control\\Power", 0,
                      KEY_QUERY_VALUE, &key) == ERROR_SUCCESS)
    {
        DWORD value = 0;
        DWORD type = 0;
        DWORD size = sizeof(value);
        if (RegQueryValueExW(key, L"EnergySaverState", nullptr, &type,
                             reinterpret_cast<LPBYTE>(&value),
                             &size) == ERROR_SUCCESS &&
            type == REG_DWORD)
        {
            energySaverActive = (value == 1);
        }
        RegCloseKey(key);
    }

    // Backup for older Windows where the registry value above isn't populated.
    if (!energySaverActive)
    {
        SYSTEM_POWER_STATUS powerStatus{};
        if (GetSystemPowerStatus(&powerStatus) &&
            powerStatus.SystemStatusFlag != 0)
        {
            energySaverActive = true;
        }
    }

    bool advancedEffectsOff = false;
    if (m_uiSettings)
    {
        try
        {
            advancedEffectsOff = !m_uiSettings.AdvancedEffectsEnabled();
        }
        catch (...)
        {
            Wh_Log(L"AdvancedEffectsEnabled query failed: %08X",
                   winrt::to_hresult());
        }
    }

    return energySaverActive || advancedEffectsOff;
}

void XamlBlurBrush::RefreshBrush()
{
    if (const auto brush = CompositionBrush())
    {
        brush.Close();
        CompositionBrush(nullptr);
        OnConnected();
    }
}

// clang-format on
////////////////////////////////////////////////////////////////////////////////

// Returns the value written, UnsetValue for a clear, so that callers can
// record what they applied. Reading it back is not an option: while a visual
// state has a setter on the property, ReadLocalValue keeps reporting the value
// from before that state rather than the one written.
winrt::Windows::Foundation::IInspectable SetOrClearValue(
    DependencyObject elementDo,
    DependencyProperty property,
    const PropertyOverrideValue& overrideValue,
    bool initialApply = false,
    bool styleValue = true) {
    if (styleValue && (property == Controls::Image::SourceProperty() ||
                       property == Media::ImageBrush::ImageSourceProperty())) {
        return nullptr;
    }
    winrt::Windows::Foundation::IInspectable value;
    if (auto* inspectable =
            std::get_if<winrt::Windows::Foundation::IInspectable>(
                &overrideValue)) {
        value = *inspectable;
    } else if (auto* blurBrushParams =
                   std::get_if<XamlBlurBrushParams>(&overrideValue)) {
        if (auto uiElement = elementDo.try_as<UIElement>()) {
            value = winrt::make<XamlBlurBrush>(
                uiElement, blurBrushParams->blurAmount, blurBrushParams->tint,
                blurBrushParams->tintOpacity,
                winrt::hstring(blurBrushParams->tintThemeResourceKey),
                blurBrushParams->tintLuminosityOpacity,
                blurBrushParams->tintSaturation, blurBrushParams->noiseOpacity,
                blurBrushParams->noiseDensity, blurBrushParams->fallbackColor,
                winrt::hstring(blurBrushParams->fallbackThemeResourceKey));
        } else {
            Wh_Log(L"Can't get UIElement for blur brush");
            return nullptr;
        }
    } else {
        Wh_Log(L"Unsupported override value");
        return nullptr;
    }

    // If customized before
    // `winrt::Taskbar::implementation::TaskbarBackground::OnApplyTemplate` is
    // executed, it can lead to a crash, or the customization may be overridden.
    // See:
    // https://github.com/ramensoftware/windows-11-taskbar-styling-guide/issues/4
    if (winrt::get_class_name(elementDo) ==
            L"Windows.UI.Xaml.Shapes.Rectangle" &&
        elementDo.as<FrameworkElement>().Name() == L"BackgroundFill" &&
        property == Shapes::Shape::FillProperty()) {
        auto it = std::find_if(g_delayedBackgroundFillSet.begin(),
                               g_delayedBackgroundFillSet.end(),
                               [&elementDo](const auto& it) {
                                   if (auto elementDoIter = it.first.get()) {
                                       return elementDoIter == elementDo;
                                   }
                                   return false;
                               });

        if (value != DependencyProperty::UnsetValue() && initialApply &&
            it == g_delayedBackgroundFillSet.end()) {
            Wh_Log(L"Delaying SetValue for BackgroundFill");
            auto asyncOp = elementDo.Dispatcher().TryRunAsync(
                winrt::Windows::UI::Core::CoreDispatcherPriority::High,
                [elementDo, property, value]() {
                    Wh_Log(L"Running delayed SetValue for BackgroundFill");
                    g_elementPropertyModifying = true;
                    try {
                        elementDo.SetValue(property, value);
                    } catch (winrt::hresult_error const& ex) {
                        Wh_Log(L"Error %08X: %s", ex.code(),
                               ex.message().c_str());
                    }
                    g_elementPropertyModifying = false;
                    std::erase_if(g_delayedBackgroundFillSet,
                                  [&elementDo](const auto& it) {
                                      if (auto elementDoIter = it.first.get()) {
                                          return elementDoIter == elementDo;
                                      }
                                      return false;
                                  });
                });
            g_delayedBackgroundFillSet.emplace_back(elementDo,
                                                    std::move(asyncOp));
            return value;
        } else if (it != g_delayedBackgroundFillSet.end()) {
            Wh_Log(L"Canceling delayed SetValue for BackgroundFill");
            it->second.Cancel();
            g_delayedBackgroundFillSet.erase(it);
        }
    }

    if (value == DependencyProperty::UnsetValue()) {
        Wh_Log(L"Clearing property value");
        try {
            elementDo.ClearValue(property);
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }
        return value;
    }

    Wh_Log(L"Setting property value %s",
           value ? winrt::get_class_name(value).c_str() : L"(null)");

    // This might fail. See `ReadLocalValueWithWorkaround` for an example (which
    // we now handle but there might be other cases).
    try {
        // `setter.Value()` returns font weight as an int. Using it with
        // `SetValue` results in the following error: 0x80004002 (No such
        // interface supported). Box it as `Windows.UI.Text.FontWeight` as a
        // workaround.
        if (property == Controls::TextBlock::FontWeightProperty() ||
            property == Controls::Control::FontWeightProperty() ||
            property == Controls::RichTextBlock::FontWeightProperty() ||
            property == Controls::FontIcon::FontWeightProperty() ||
            property == Controls::FontIconSource::FontWeightProperty() ||
            property == Controls::ContentPresenter::FontWeightProperty()) {
            auto valueInt = value.try_as<int>();
            if (valueInt && *valueInt >= std::numeric_limits<uint16_t>::min() &&
                *valueInt <= std::numeric_limits<uint16_t>::max()) {
                value = winrt::box_value(winrt::Windows::UI::Text::FontWeight{
                    static_cast<uint16_t>(*valueInt)});
            }
        }

        // A Grid treats row and column definitions as its own only while it's
        // their parent, which setting a collection parsed from a style doesn't
        // make it: ActualWidth/ActualHeight read 0, and changing a definition
        // doesn't update the layout. SetValue does take over a collection which
        // another Grid created, so the value is copied into a scratch Grid's
        // collection, kept alive through the SetValue call below.
        // A collection being restored is the Grid's own and goes back as is.
        Controls::Grid definitionsCloneOwner{nullptr};
        if (styleValue) {
            if (auto sourceColumns =
                    value.try_as<Controls::ColumnDefinitionCollection>()) {
                definitionsCloneOwner = Controls::Grid{};
                auto clonedColumns = definitionsCloneOwner.ColumnDefinitions();
                for (auto const& column : sourceColumns) {
                    Controls::ColumnDefinition clonedColumn;
                    clonedColumn.Width(column.Width());
                    clonedColumn.MinWidth(column.MinWidth());
                    clonedColumn.MaxWidth(column.MaxWidth());
                    clonedColumns.Append(clonedColumn);
                }
                value = clonedColumns;
            } else if (auto sourceRows =
                           value.try_as<Controls::RowDefinitionCollection>()) {
                definitionsCloneOwner = Controls::Grid{};
                auto clonedRows = definitionsCloneOwner.RowDefinitions();
                for (auto const& row : sourceRows) {
                    Controls::RowDefinition clonedRow;
                    clonedRow.Height(row.Height());
                    clonedRow.MinHeight(row.MinHeight());
                    clonedRow.MaxHeight(row.MaxHeight());
                    clonedRows.Append(clonedRow);
                }
                value = clonedRows;
            }
        }

        elementDo.SetValue(property, value);
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }

    return value;
}

// https://stackoverflow.com/a/5665377
std::wstring EscapeXmlAttribute(std::wstring_view data) {
    std::wstring buffer;
    buffer.reserve(data.size());
    for (const auto c : data) {
        switch (c) {
            case '&':
                buffer.append(L"&amp;");
                break;
            case '\"':
                buffer.append(L"&quot;");
                break;
            // case '\'':
            //     buffer.append(L"&apos;");
            //     break;
            case '<':
                buffer.append(L"&lt;");
                break;
            case '>':
                buffer.append(L"&gt;");
                break;
            default:
                buffer.push_back(c);
                break;
        }
    }

    return buffer;
}

// https://stackoverflow.com/a/54364173
std::wstring_view TrimStringView(std::wstring_view s) {
    s.remove_prefix(std::min(s.find_first_not_of(L" \t\r\v\n"), s.size()));
    s.remove_suffix(
        std::min(s.size() - s.find_last_not_of(L" \t\r\v\n") - 1, s.size()));
    return s;
}

// https://stackoverflow.com/a/46931770
std::vector<std::wstring_view> SplitStringView(std::wstring_view s,
                                               std::wstring_view delimiter) {
    size_t pos_start = 0, pos_end, delim_len = delimiter.length();
    std::wstring_view token;
    std::vector<std::wstring_view> res;

    while ((pos_end = s.find(delimiter, pos_start)) !=
           std::wstring_view::npos) {
        token = s.substr(pos_start, pos_end - pos_start);
        pos_start = pos_end + delim_len;
        res.push_back(token);
    }

    res.push_back(s.substr(pos_start));
    return res;
}

// Locale-independent std::stof. Skips leading whitespace and a plus sign, and
// ignores trailing characters. Throws if there's no number to parse.
float ParseFloatInvariant(std::wstring_view sv) {
    sv = TrimStringView(sv);
    if (sv.starts_with(L'+')) {
        sv.remove_prefix(1);
    }

    std::string narrow;
    narrow.reserve(sv.size());
    for (auto c : sv) {
        if (c > 127) {
            break;
        }
        narrow.push_back(static_cast<char>(c));
    }

    float result = 0;
    auto [ptr, ec] =
        std::from_chars(narrow.data(), narrow.data() + narrow.size(), result);
    if (ec != std::errc{}) {
        throw std::runtime_error("Invalid float value");
    }
    return result;
}

std::optional<PropertyOverrideValue> ParseNonXamlPropertyOverrideValue(
    std::wstring_view stringValue) {
    // Example:
    // <WindhawkBlur BlurAmount="10" TintColor="#FFFF0000"/>

    auto substr = TrimStringView(stringValue);

    constexpr auto kWindhawkBlurPrefix = L"<WindhawkBlur "sv;
    if (!substr.starts_with(kWindhawkBlurPrefix)) {
        return std::nullopt;
    }
    Wh_Log(L"%.*s", static_cast<int>(substr.length()), substr.data());
    substr = substr.substr(std::size(kWindhawkBlurPrefix));

    constexpr auto kWindhawkBlurSuffix = L"/>"sv;
    if (!substr.ends_with(kWindhawkBlurSuffix)) {
        throw std::runtime_error("WindhawkBlur: Bad suffix");
    }
    substr = substr.substr(0, substr.size() - std::size(kWindhawkBlurSuffix));

    bool pendingTintColorThemeResource = false;
    bool pendingFallbackColorThemeResource = false;
    std::wstring tintThemeResourceKey;
    std::wstring fallbackThemeResourceKey;
    winrt::Windows::UI::Color tint{};
    std::optional<winrt::Windows::UI::Color> fallbackColor;
    float tintOpacity = std::numeric_limits<float>::quiet_NaN();
    float tintLuminosityOpacity = std::numeric_limits<float>::quiet_NaN();
    float tintSaturation = std::numeric_limits<float>::quiet_NaN();
    float noiseOpacity = std::numeric_limits<float>::quiet_NaN();
    float noiseDensity = std::numeric_limits<float>::quiet_NaN();
    float blurAmount = 0;

    constexpr auto kTintColorThemeResourcePrefix =
        L"TintColor=\"{ThemeResource"sv;
    constexpr auto kTintColorThemeResourceSuffix = L"}\""sv;
    constexpr auto kTintColorPrefix = L"TintColor=\"#"sv;
    constexpr auto kTintOpacityPrefix = L"TintOpacity=\""sv;
    constexpr auto kTintLuminosityOpacityPrefix = L"TintLuminosityOpacity=\""sv;
    constexpr auto kTintSaturationPrefix = L"TintSaturation=\""sv;
    constexpr auto kNoiseOpacityPrefix = L"NoiseOpacity=\""sv;
    constexpr auto kNoiseDensityPrefix = L"NoiseDensity=\""sv;
    constexpr auto kBlurAmountPrefix = L"BlurAmount=\""sv;
    constexpr auto kFallbackColorThemeResourcePrefix =
        L"FallbackColor=\"{ThemeResource"sv;
    constexpr auto kFallbackColorThemeResourceSuffix = L"}\""sv;
    constexpr auto kFallbackColorPrefix = L"FallbackColor=\"#"sv;
    for (const auto prop : SplitStringView(substr, L" ")) {
        const auto propSubstr = TrimStringView(prop);
        if (propSubstr.empty()) {
            continue;
        }

        Wh_Log(L"  %.*s", static_cast<int>(propSubstr.length()),
               propSubstr.data());

        if (pendingTintColorThemeResource) {
            if (!propSubstr.ends_with(kTintColorThemeResourceSuffix)) {
                throw std::runtime_error(
                    "WindhawkBlur: Invalid TintColor theme resource syntax");
            }

            pendingTintColorThemeResource = false;

            tintThemeResourceKey = propSubstr.substr(
                0,
                propSubstr.size() - std::size(kTintColorThemeResourceSuffix));

            continue;
        }

        if (pendingFallbackColorThemeResource) {
            if (!propSubstr.ends_with(kFallbackColorThemeResourceSuffix)) {
                throw std::runtime_error(
                    "WindhawkBlur: Invalid FallbackColor theme resource "
                    "syntax");
            }

            pendingFallbackColorThemeResource = false;

            fallbackThemeResourceKey = propSubstr.substr(
                0, propSubstr.size() -
                       std::size(kFallbackColorThemeResourceSuffix));

            continue;
        }

        if (propSubstr == kTintColorThemeResourcePrefix) {
            pendingTintColorThemeResource = true;
            continue;
        }

        if (propSubstr == kFallbackColorThemeResourcePrefix) {
            pendingFallbackColorThemeResource = true;
            continue;
        }

        if (propSubstr.starts_with(kTintColorPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = propSubstr.substr(
                std::size(kTintColorPrefix),
                propSubstr.size() - std::size(kTintColorPrefix) - 1);

            bool hasAlpha;
            switch (valStr.size()) {
                case 6:
                    hasAlpha = false;
                    break;
                case 8:
                    hasAlpha = true;
                    break;
                default:
                    throw std::runtime_error(
                        "WindhawkBlur: Unsupported TintColor value");
            }

            auto valNum = std::stoul(std::wstring(valStr), nullptr, 16);
            uint8_t a = hasAlpha ? HIBYTE(HIWORD(valNum)) : 255;
            uint8_t r = LOBYTE(HIWORD(valNum));
            uint8_t g = HIBYTE(LOWORD(valNum));
            uint8_t b = LOBYTE(LOWORD(valNum));
            tint = {a, r, g, b};
            continue;
        }

        if (propSubstr.starts_with(kFallbackColorPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = propSubstr.substr(
                std::size(kFallbackColorPrefix),
                propSubstr.size() - std::size(kFallbackColorPrefix) - 1);

            bool hasAlpha;
            switch (valStr.size()) {
                case 6:
                    hasAlpha = false;
                    break;
                case 8:
                    hasAlpha = true;
                    break;
                default:
                    throw std::runtime_error(
                        "WindhawkBlur: Unsupported FallbackColor value");
            }

            auto valNum = std::stoul(std::wstring(valStr), nullptr, 16);
            uint8_t a = hasAlpha ? HIBYTE(HIWORD(valNum)) : 255;
            uint8_t r = LOBYTE(HIWORD(valNum));
            uint8_t g = HIBYTE(LOWORD(valNum));
            uint8_t b = LOBYTE(LOWORD(valNum));
            fallbackColor = winrt::Windows::UI::Color{a, r, g, b};
            continue;
        }

        if (propSubstr.starts_with(kTintOpacityPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = propSubstr.substr(
                std::size(kTintOpacityPrefix),
                propSubstr.size() - std::size(kTintOpacityPrefix) - 1);
            tintOpacity = ParseFloatInvariant(valStr);
            continue;
        }

        if (propSubstr.starts_with(kTintLuminosityOpacityPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = propSubstr.substr(
                std::size(kTintLuminosityOpacityPrefix),
                propSubstr.size() - std::size(kTintLuminosityOpacityPrefix) -
                    1);
            tintLuminosityOpacity = ParseFloatInvariant(valStr);
            continue;
        }

        if (propSubstr.starts_with(kTintSaturationPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = propSubstr.substr(
                std::size(kTintSaturationPrefix),
                propSubstr.size() - std::size(kTintSaturationPrefix) - 1);
            tintSaturation = ParseFloatInvariant(valStr);
            continue;
        }

        if (propSubstr.starts_with(kNoiseOpacityPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = propSubstr.substr(
                std::size(kNoiseOpacityPrefix),
                propSubstr.size() - std::size(kNoiseOpacityPrefix) - 1);
            noiseOpacity = ParseFloatInvariant(valStr);
            continue;
        }

        if (propSubstr.starts_with(kNoiseDensityPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = propSubstr.substr(
                std::size(kNoiseDensityPrefix),
                propSubstr.size() - std::size(kNoiseDensityPrefix) - 1);
            noiseDensity = ParseFloatInvariant(valStr);
            continue;
        }

        if (propSubstr.starts_with(kBlurAmountPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = propSubstr.substr(
                std::size(kBlurAmountPrefix),
                propSubstr.size() - std::size(kBlurAmountPrefix) - 1);
            blurAmount = ParseFloatInvariant(valStr);
            continue;
        }

        throw std::runtime_error("WindhawkBlur: Bad property");
    }

    if (pendingTintColorThemeResource) {
        throw std::runtime_error(
            "WindhawkBlur: Unterminated TintColor theme resource");
    }

    if (pendingFallbackColorThemeResource) {
        throw std::runtime_error(
            "WindhawkBlur: Unterminated FallbackColor theme resource");
    }

    if (!std::isnan(tintOpacity)) {
        if (tintOpacity < 0.0f) {
            tintOpacity = 0.0f;
        } else if (tintOpacity > 1.0f) {
            tintOpacity = 1.0f;
        }

        tint.A = static_cast<uint8_t>(tintOpacity * 255.0f);
    }

    return XamlBlurBrushParams{
        .blurAmount = blurAmount,
        .tint = tint,
        .tintOpacity =
            !std::isnan(tintOpacity) ? std::optional(tint.A) : std::nullopt,
        .tintThemeResourceKey = std::move(tintThemeResourceKey),
        .tintLuminosityOpacity = !std::isnan(tintLuminosityOpacity)
                                     ? std::optional(tintLuminosityOpacity)
                                     : std::nullopt,
        .tintSaturation = !std::isnan(tintSaturation)
                              ? std::optional(tintSaturation)
                              : std::nullopt,
        .noiseOpacity = !std::isnan(noiseOpacity) ? std::optional(noiseOpacity)
                                                  : std::nullopt,
        .noiseDensity = !std::isnan(noiseDensity) ? std::optional(noiseDensity)
                                                  : std::nullopt,
        .fallbackColor = fallbackColor,
        .fallbackThemeResourceKey = std::move(fallbackThemeResourceKey),
    };
}

// Panel Islands has a fixed style vocabulary. Reject unexpected markup before
// XamlReader sees it (including URI/image sources, resource dictionaries,
// XML entities, custom namespaces and markup extensions other than x:Null).
// The XML namespace declarations below are schema identifiers, never fetched.
bool IsPanelIslandsLocalSetterXaml(std::wstring_view input) {
    auto space = [](wchar_t c) {
        return c == L' ' || c == L'\t' || c == L'\r' || c == L'\n';
    };
    auto alpha = [](wchar_t c) {
        return (c >= L'A' && c <= L'Z') || (c >= L'a' && c <= L'z');
    };
    auto nameChar = [&](wchar_t c) {
        return alpha(c) || (c >= L'0' && c <= L'9') || c == L'.';
    };
    auto safeValue = [&](std::wstring_view v) {
        if (v == L"{x:Null}")
            return true;
        return std::all_of(v.begin(), v.end(), [&](wchar_t c) {
            return nameChar(c) || space(c) || c == L'#' || c == L',' ||
                   c == L'-' || c == L'+';
        });
    };
    constexpr std::wstring_view properties[] = {
        L"Tag",
        L"ActualWidth",
        L"ActualHeight",
        L"Width",
        L"Height",
        L"MinWidth",
        L"MaxWidth",
        L"Margin",
        L"Padding",
        L"HorizontalAlignment",
        L"VerticalAlignment",
        L"RenderTransform",
        L"RenderTransformOrigin",
        L"Background",
        L"CornerRadius",
        L"BorderThickness",
        L"BorderBrush",
        L"BackgroundSizing",
        L"Visibility",
        L"AutomationProperties.AutomationId"};
    auto safeProperty = [&](std::wstring_view v) {
        return std::find(std::begin(properties), std::end(properties), v) !=
               std::end(properties);
    };
    size_t i = 0;
    auto skipSpace = [&] {
        while (i < input.size() && space(input[i]))
            ++i;
    };
    auto takeName = [&]() {
        size_t j = i;
        while (i < input.size() && nameChar(input[i]))
            ++i;
        return input.substr(j, i - j);
    };
    std::vector<std::wstring_view> stack;
    while (true) {
        skipSpace();
        if (i == input.size())
            return stack.empty();
        if (input[i++] != L'<')
            return false;
        const bool close = i < input.size() && input[i] == L'/';
        if (close)
            ++i;
        auto tag = takeName();
        bool setter = tag == L"Setter", body = tag == L"Setter.Value";
        bool solid = tag == L"SolidColorBrush",
             translate = tag == L"TranslateTransform",
             scale = tag == L"ScaleTransform";
        if (!(setter || body || solid || translate || scale))
            return false;
        if (close) {
            skipSpace();
            if (i >= input.size() || input[i++] != L'>' || stack.empty() ||
                stack.back() != tag)
                return false;
            stack.pop_back();
            continue;
        }
        // Exactly one setter/value/object shape, no arbitrary nested markup.
        if (setter ? !stack.empty()
            : body ? (stack.size() != 1 || stack.back() != L"Setter")
                   : (stack.size() != 2 || stack.back() != L"Setter.Value"))
            return false;
        bool haveProperty = false, haveValue = false, selfClose = false;
        std::vector<std::wstring_view> attrs;
        for (;;) {
            skipSpace();
            if (i >= input.size())
                return false;
            if (input[i] == L'>') {
                ++i;
                break;
            }
            if (input[i] == L'/') {
                ++i;
                if (i >= input.size() || input[i++] != L'>')
                    return false;
                selfClose = true;
                break;
            }
            auto attr = takeName();
            if (attr.empty() ||
                std::find(attrs.begin(), attrs.end(), attr) != attrs.end())
                return false;
            attrs.push_back(attr);
            skipSpace();
            if (i >= input.size() || input[i++] != L'=')
                return false;
            skipSpace();
            if (i >= input.size() || (input[i] != L'"' && input[i] != L'\''))
                return false;
            wchar_t quote = input[i++];
            size_t j = i;
            while (i < input.size() && input[i] != quote)
                ++i;
            if (i == input.size())
                return false;
            auto value = input.substr(j, i - j);
            ++i;
            if (!safeValue(value))
                return false;
            if (setter && attr == L"Property") {
                if (!safeProperty(value))
                    return false;
                haveProperty = true;
            } else if (setter && attr == L"Value") {
                haveValue = true;
            } else if (solid && attr == L"Color") {
                if (value.empty() || value.front() != L'#')
                    return false;
            } else if (translate && (attr == L"X" || attr == L"Y")) {
            } else if (scale && (attr == L"ScaleX" || attr == L"ScaleY")) {
            } else
                return false;
        }
        if (setter && (!haveProperty || (selfClose != haveValue)))
            return false;
        if (body && selfClose)
            return false;
        if ((solid || translate || scale) && !selfClose)
            return false;
        if (!selfClose)
            stack.push_back(tag);
    }
}

Style GetStyleFromXamlSetters(const std::wstring_view type,
                              const std::wstring_view xamlStyleSetters) {
    if (!IsPanelIslandsLocalSetterXaml(xamlStyleSetters)) {
        throw winrt::hresult_invalid_argument(
            L"Panel Islands: unsupported style markup");
    }
    std::wstring xaml =
        LR"(<ResourceDictionary
    xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
    xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
    xmlns:d="http://schemas.microsoft.com/expression/blend/2008"
    xmlns:mc="http://schemas.openxmlformats.org/markup-compatibility/2006"
    xmlns:muxc="using:Microsoft.UI.Xaml.Controls")";

    if (auto pos = type.rfind('.'); pos != type.npos) {
        auto typeNamespace = std::wstring_view(type).substr(0, pos);
        auto typeName = std::wstring_view(type).substr(pos + 1);

        xaml += L"\n    xmlns:windhawkstyler=\"using:";
        xaml += EscapeXmlAttribute(typeNamespace);
        xaml +=
            L"\">\n"
            L"    <Style TargetType=\"windhawkstyler:";
        xaml += EscapeXmlAttribute(typeName);
        xaml += L"\">\n";
    } else {
        xaml +=
            L">\n"
            L"    <Style TargetType=\"";
        xaml += EscapeXmlAttribute(type);
        xaml += L"\">\n";
    }

    xaml += xamlStyleSetters;

    xaml +=
        L"    </Style>\n"
        L"</ResourceDictionary>";

    Wh_Log(L"======================================== XAML:");
    std::wstringstream ss(xaml);
    std::wstring line;
    while (std::getline(ss, line, L'\n')) {
        Wh_Log(L"%s", line.c_str());
    }
    Wh_Log(L"========================================");

    auto resourceDictionary =
        Markup::XamlReader::Load(xaml).as<ResourceDictionary>();

    auto [styleKey, styleInspectable] = resourceDictionary.First().Current();
    return styleInspectable.as<Style>();
}

Style GetStyleFromXamlSettersWithFallbackType(
    const std::wstring_view type,
    const std::wstring_view fallbackType,
    const std::wstring_view xamlStyleSetters) {
    try {
        return GetStyleFromXamlSetters(type, xamlStyleSetters);
    } catch (winrt::hresult_error const& ex) {
        constexpr HRESULT kStowedException = 0x802B000A;
        if (ex.code() != kStowedException || fallbackType.empty() ||
            fallbackType == type) {
            throw;
        }

        // For some types such as JumpViewUI.JumpListListViewItem, the following
        // error is returned:
        //
        // Error 802B000A: Failed to create a 'System.Type' from the text
        // 'windhawkstyler:JumpListListViewItem'. [Line: 8 Position: 12]
        //
        // Retry with a fallback type, which will allow to at least use the
        // basic properties.
        Wh_Log(L"Retrying with fallback type type due to error %08X: %s",
               ex.code(), ex.message().c_str());
        return GetStyleFromXamlSetters(fallbackType, xamlStyleSetters);
    }
}

// Picks the setters of `style`, parsed from `xaml`, whose value is an object
// that parsing creates anew. An object from resources, which parsing again
// gives back unchanged, is shared anyway, and styles and templates are sealed
// once in use. A later setter for the same property and visual state replaces
// an earlier one.
PropertyOverrideSetters GetElementInstanceSetters(
    std::wstring_view type,
    std::wstring_view fallbackType,
    std::wstring const& xaml,
    Style const& style,
    std::vector<ValueRule> const& valueRules,
    std::vector<std::wstring> const& valueRuleSetterXamls) {
    PropertyOverrideSetters result;

    auto isObject = [](winrt::Windows::Foundation::IInspectable const& value) {
        return value.try_as<DependencyObject>() && !value.try_as<Style>() &&
               !value.try_as<FrameworkTemplate>();
    };

    try {
        bool hasObjectValues = false;
        for (size_t i = 0; i < valueRules.size() && !hasObjectValues; i++) {
            hasObjectValues =
                isObject(style.Setters().GetAt(i).as<Setter>().Value());
        }

        if (!hasObjectValues) {
            return result;
        }

        auto styleAgain =
            GetStyleFromXamlSettersWithFallbackType(type, fallbackType, xaml);

        for (size_t i = 0; i < valueRules.size(); i++) {
            const auto setter = style.Setters().GetAt(i).as<Setter>();
            const auto value = setter.Value();
            const auto& visualState = valueRules[i].visualState;
            auto& setters = result[setter.Property()];
            if (isObject(value) &&
                styleAgain.Setters().GetAt(i).as<Setter>().Value() != value) {
                setters[visualState] = valueRuleSetterXamls[i];
            } else {
                setters.erase(visualState);
            }
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        result.clear();
    }

    std::erase_if(result, [](const auto& item) { return item.second.empty(); });

    return result;
}

const ResolvedRules& GetResolvedPropertyOverrides(
    const std::wstring_view type,
    const std::wstring_view fallbackType,
    PropertyOverridesMaybeUnresolved* propertyOverridesMaybeUnresolved) {
    if (const auto* resolved =
            std::get_if<ResolvedRules>(propertyOverridesMaybeUnresolved)) {
        return *resolved;
    }

    ResolvedRules resolved;

    try {
        const auto& unresolved =
            std::get<UnresolvedRules>(*propertyOverridesMaybeUnresolved);
        const auto& valueRules = unresolved.valueRules;
        const auto& captureRules = unresolved.captureRules;

        if (!valueRules.empty() || !captureRules.empty()) {
            // Build a single XAML <Style> with one <Setter> per rule. Setters
            // for value rules come first, followed by one per capture rule.
            // Dynamic / capture rules emit a placeholder `{x:Null}` value -- we
            // only need the resolved DependencyProperty from those setters; the
            // value is computed elsewhere (per apply for dynamic, never for
            // captures).
            std::wstring xaml;

            std::vector<std::optional<PropertyOverrideValue>>
                propertyOverrideValues;
            propertyOverrideValues.reserve(valueRules.size());

            std::vector<std::wstring> valueRuleSetterXamls;
            valueRuleSetterXamls.reserve(valueRules.size());

            for (const auto& rule : valueRules) {
                const bool isDynamic = rule.isDynamic();
                const size_t setterStart = xaml.size();

                propertyOverrideValues.push_back(
                    !isDynamic && rule.isXamlValue
                        ? ParseNonXamlPropertyOverrideValue(rule.value)
                        : std::nullopt);

                xaml += L"        <Setter Property=\"";
                xaml += EscapeXmlAttribute(rule.propertyName);
                xaml += L"\"";
                if (isDynamic || propertyOverrideValues.back() ||
                    (rule.isXamlValue && rule.value.empty())) {
                    xaml += L" Value=\"{x:Null}\" />\n";
                } else if (!rule.isXamlValue) {
                    xaml += L" Value=\"";
                    xaml += EscapeXmlAttribute(rule.value);
                    xaml += L"\" />\n";
                } else {
                    xaml +=
                        L">\n"
                        L"            <Setter.Value>\n";
                    xaml += rule.value;
                    xaml +=
                        L"\n"
                        L"            </Setter.Value>\n"
                        L"        </Setter>\n";
                }

                valueRuleSetterXamls.push_back(xaml.substr(setterStart));
            }

            for (const auto& rule : captureRules) {
                xaml += L"        <Setter Property=\"";
                xaml += EscapeXmlAttribute(rule.propertyName);
                xaml += L"\" Value=\"{x:Null}\" />\n";
            }

            auto style = GetStyleFromXamlSettersWithFallbackType(
                type, fallbackType, xaml);

            uint32_t setterIndex = 0;
            for (size_t i = 0; i < valueRules.size(); i++, setterIndex++) {
                const auto& rule = valueRules[i];
                const auto setter =
                    style.Setters().GetAt(setterIndex).as<Setter>();
                auto property = setter.Property();
                RecordPropertyName(property, rule.propertyName);
                if (rule.isDynamic()) {
                    resolved.propertyOverrides[property][rule.visualState] =
                        DynamicStyleTemplate{rule.propertyName, rule.value,
                                             rule.isXamlValue};
                    resolved.hasDynamicValues = true;
                } else {
                    resolved.propertyOverrides[property][rule.visualState] =
                        propertyOverrideValues[i].value_or(
                            rule.isXamlValue && rule.value.empty()
                                ? DependencyProperty::UnsetValue()
                                : setter.Value());
                }
            }

            for (const auto& rule : captureRules) {
                const auto setter =
                    style.Setters().GetAt(setterIndex++).as<Setter>();
                resolved.captures.push_back({setter.Property(), rule.varName});
            }

            resolved.elementInstanceSetters =
                GetElementInstanceSetters(type, fallbackType, xaml, style,
                                          valueRules, valueRuleSetterXamls);
        }

        Wh_Log(L"%.*s: %zu override styles, %zu captures",
               static_cast<int>(type.length()), type.data(),
               resolved.propertyOverrides.size(), resolved.captures.size());
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    } catch (std::exception const& ex) {
        Wh_Log(L"Error: %S", ex.what());
    }

    *propertyOverridesMaybeUnresolved = std::move(resolved);
    return std::get<ResolvedRules>(*propertyOverridesMaybeUnresolved);
}

// Resolve a single style rule's expanded textual value into a usable
// PropertyOverrideValue. Built for re-resolving dynamic `{{...}}` styles on
// every variable change; falls back to the same XAML-Setter parse trick used by
// the bulk resolver above. propertyName is the property whose XAML name should
// appear on the synthetic Setter (already known at apply time).
std::optional<PropertyOverrideValue> ResolveExpandedSinglePropertyValue(
    std::wstring_view type,
    std::wstring_view fallbackType,
    std::wstring_view propertyName,
    std::wstring_view expandedValue,
    bool isXamlValue) {
    if (isXamlValue) {
        if (auto blur = ParseNonXamlPropertyOverrideValue(expandedValue)) {
            return *blur;
        }

        if (TrimStringView(expandedValue).empty()) {
            return PropertyOverrideValue{DependencyProperty::UnsetValue()};
        }
    }

    std::wstring xaml = L"        <Setter Property=\"";
    xaml += EscapeXmlAttribute(propertyName);
    xaml += L"\"";
    if (!isXamlValue) {
        xaml += L" Value=\"";
        xaml += EscapeXmlAttribute(expandedValue);
        xaml += L"\" />\n";
    } else {
        xaml +=
            L">\n"
            L"            <Setter.Value>\n";
        xaml += expandedValue;
        xaml +=
            L"\n"
            L"            </Setter.Value>\n"
            L"        </Setter>\n";
    }

    try {
        auto style =
            GetStyleFromXamlSettersWithFallbackType(type, fallbackType, xaml);
        const auto setter = style.Setters().GetAt(0).as<Setter>();
        return PropertyOverrideValue{setter.Value()};
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    } catch (std::exception const& ex) {
        Wh_Log(L"Error: %S", ex.what());
    }

    return std::nullopt;
}

const std::optional<PropertyValues>& GetResolvedPropertyValues(
    const std::wstring_view type,
    const std::wstring_view fallbackType,
    PropertyValuesMaybeUnresolved* propertyValuesMaybeUnresolved) {
    if (const auto* resolved = std::get_if<std::optional<PropertyValues>>(
            propertyValuesMaybeUnresolved)) {
        return *resolved;
    }

    std::optional<PropertyValues> propertyValues{std::in_place};

    try {
        const auto& propertyValuesStr =
            std::get<PropertyValuesUnresolved>(*propertyValuesMaybeUnresolved);
        if (!propertyValuesStr.empty()) {
            std::wstring xaml;

            for (const auto& [property, value] : propertyValuesStr) {
                xaml += L"        <Setter Property=\"";
                xaml += EscapeXmlAttribute(property);
                xaml += L"\" Value=\"";
                xaml += EscapeXmlAttribute(value);
                xaml += L"\" />\n";
            }

            auto style = GetStyleFromXamlSettersWithFallbackType(
                type, fallbackType, xaml);

            for (size_t i = 0; i < propertyValuesStr.size(); i++) {
                const auto setter = style.Setters().GetAt(i).as<Setter>();
                propertyValues->push_back({
                    setter.Property(),
                    setter.Value(),
                });
            }
        }

        Wh_Log(L"%.*s: %zu matcher styles", static_cast<int>(type.length()),
               type.data(), propertyValues->size());
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        propertyValues.reset();
    } catch (std::exception const& ex) {
        Wh_Log(L"Error: %S", ex.what());
        propertyValues.reset();
    }

    *propertyValuesMaybeUnresolved = std::move(propertyValues);
    return std::get<std::optional<PropertyValues>>(
        *propertyValuesMaybeUnresolved);
}

// https://stackoverflow.com/a/12835139
VisualStateGroup GetVisualStateGroup(FrameworkElement element,
                                     std::wstring_view visualStateGroupName) {
    // The TaskListButtonPanel child element of the search box (with "Icon and
    // label" configuration) returns a list of size 1, but accessing the first
    // item leads to a null dereference crash. Skip this element.
    if (winrt::get_class_name(element) == L"Taskbar.TaskListButtonPanel") {
        auto parent = Media::VisualTreeHelper::GetParent(element)
                          .try_as<FrameworkElement>();
        if (parent && winrt::get_class_name(parent) ==
                          L"Taskbar.SearchBoxLaunchListButton") {
            return nullptr;
        }
    }

    // Same as above for an updated element layout (around Jun 2025).
    if (winrt::get_class_name(element) ==
        L"SearchUx.SearchUI.SearchButtonRootGrid") {
        auto parent = Media::VisualTreeHelper::GetParent(element)
                          .try_as<FrameworkElement>();
        if (parent && winrt::get_class_name(parent) ==
                          L"SearchUx.SearchUI.SearchPillButton") {
            return nullptr;
        }
    }

    auto list = VisualStateManager::GetVisualStateGroups(element);

    for (const auto& v : list) {
        if (v.Name() == visualStateGroupName) {
            return v;
        }
    }

    return nullptr;
}

// Locale-independent double formatter. Uses `std::to_chars` shortest round-trip
// representation so XAML always sees `.` as the decimal separator. Non-finite
// values use the spellings the XAML double converter accepts (case-sensitive;
// it rejects "-NaN").
std::wstring FormatDoubleInvariant(double d) {
    if (std::isnan(d)) {
        return L"NaN";
    }
    if (std::isinf(d)) {
        return d < 0 ? L"-Infinity" : L"Infinity";
    }
    char buf[64];
    auto [end, ec] = std::to_chars(buf, buf + std::size(buf), d);
    if (ec != std::errc{}) {
        return L"0";
    }
    return std::wstring(buf, end);
}

// Locale-independent double parser. Accepts an optional leading sign followed
// by a decimal fraction or exponent. Returns std::nullopt on partial / bad
// input.
std::optional<double> ParseDoubleInvariant(std::wstring_view sv) {
    std::string narrow;
    narrow.reserve(sv.size());
    for (auto c : sv) {
        if (c > 127) {
            return std::nullopt;
        }
        narrow.push_back(static_cast<char>(c));
    }
    double result = 0;
    auto* first = narrow.data();
    auto* last = first + narrow.size();
    auto [ptr, ec] = std::from_chars(first, last, result);
    if (ec != std::errc{} || ptr != last) {
        return std::nullopt;
    }
    return result;
}

using UnboxedPropertyValue = std::variant<std::wstring,
                                          bool,
                                          char16_t,
                                          uint8_t,
                                          int16_t,
                                          uint16_t,
                                          int32_t,
                                          uint32_t,
                                          int64_t,
                                          uint64_t,
                                          float,
                                          double>;

// Unwraps a boxed primitive into a typed primitive variant. Dispatches on
// IPropertyValue::Type(). Returns std::nullopt for non-primitive (opaque)
// values such as brushes or thicknesses.
std::optional<UnboxedPropertyValue> TryUnboxPropertyValue(
    winrt::Windows::Foundation::IInspectable const& value) {
    using winrt::Windows::Foundation::IPropertyValue;
    using winrt::Windows::Foundation::PropertyType;

    auto pv = value.try_as<IPropertyValue>();
    if (!pv) {
        return std::nullopt;
    }

    switch (pv.Type()) {
        case PropertyType::String:
            return UnboxedPropertyValue{std::wstring(pv.GetString())};
        case PropertyType::Boolean:
            return UnboxedPropertyValue{pv.GetBoolean()};
        case PropertyType::Char16:
            return UnboxedPropertyValue{pv.GetChar16()};
        case PropertyType::Double:
            return UnboxedPropertyValue{pv.GetDouble()};
        case PropertyType::Single:
            return UnboxedPropertyValue{pv.GetSingle()};
        case PropertyType::UInt8:
            return UnboxedPropertyValue{pv.GetUInt8()};
        case PropertyType::Int16:
            return UnboxedPropertyValue{pv.GetInt16()};
        case PropertyType::UInt16:
            return UnboxedPropertyValue{pv.GetUInt16()};
        case PropertyType::Int32:
            return UnboxedPropertyValue{pv.GetInt32()};
        case PropertyType::UInt32:
            return UnboxedPropertyValue{pv.GetUInt32()};
        case PropertyType::Int64:
            return UnboxedPropertyValue{pv.GetInt64()};
        case PropertyType::UInt64:
            return UnboxedPropertyValue{pv.GetUInt64()};
        case PropertyType::OtherType: {
            // Common for enums.
            if (auto intVal = value.try_as<int32_t>()) {
                return UnboxedPropertyValue{*intVal};
            }
            return std::nullopt;
        }
        default: {
            return std::nullopt;
        }
    }
}

// Invariant-formatted text form, suitable for XAML attribute use or diagnostic
// logs.
std::wstring FormatUnboxedPropertyValue(UnboxedPropertyValue const& v) {
    return std::visit(
        [](auto const& x) -> std::wstring {
            using T = std::decay_t<decltype(x)>;
            if constexpr (std::is_same_v<T, std::wstring>) {
                return x;
            } else if constexpr (std::is_same_v<T, bool>) {
                return x ? L"True" : L"False";
            } else if constexpr (std::is_same_v<T, char16_t>) {
                // Single-character text form so substitution emits the
                // character itself.
                return std::wstring(1, static_cast<wchar_t>(x));
            } else if constexpr (std::is_floating_point_v<T>) {
                return FormatDoubleInvariant(static_cast<double>(x));
            } else {
                return std::to_wstring(x);
            }
        },
        v);
}

// Numeric-as-double form, or std::nullopt if the value isn't numeric (i.e.
// holds a string).
std::optional<double> UnboxedPropertyValueAsNumeric(
    UnboxedPropertyValue const& v) {
    return std::visit(
        [](auto const& x) -> std::optional<double> {
            using T = std::decay_t<decltype(x)>;
            if constexpr (std::is_same_v<T, std::wstring>) {
                return std::nullopt;
            } else {
                return static_cast<double>(x);
            }
        },
        v);
}

bool TestElementMatcher(FrameworkElement element,
                        ElementMatcher& matcher,
                        VisualStateGroup* visualStateGroup,
                        PCWSTR fallbackClassName) {
    if (!matcher.type.empty() &&
        matcher.type != winrt::get_class_name(element) &&
        (!fallbackClassName || matcher.type != fallbackClassName)) {
        return false;
    }

    if (!matcher.name.empty() && matcher.name != element.Name()) {
        return false;
    }

    if (matcher.oneBasedIndex) {
        auto parent = Media::VisualTreeHelper::GetParent(element);
        if (!parent) {
            return false;
        }

        int index = matcher.oneBasedIndex - 1;
        if (index < 0 ||
            index >= Media::VisualTreeHelper::GetChildrenCount(parent) ||
            Media::VisualTreeHelper::GetChild(parent, index) != element) {
            return false;
        }
    }

    auto elementDo = element.as<DependencyObject>();

    const auto& propertyValues = GetResolvedPropertyValues(
        matcher.type,
        fallbackClassName ? fallbackClassName
                          : winrt::name_of<FrameworkElement>(),
        &matcher.propertyValues);
    if (!propertyValues) {
        return false;
    }

    for (const auto& propertyValue : *propertyValues) {
        const auto value =
            ReadLocalValueWithWorkaround(elementDo, propertyValue.first);
        if (!value) {
            Wh_Log(L"Null property value");
            return false;
        } else if (value == DependencyProperty::UnsetValue()) {
            return false;
        }

        auto expectedUnboxed = TryUnboxPropertyValue(propertyValue.second);
        auto valueUnboxed = TryUnboxPropertyValue(value);
        if (!expectedUnboxed || !valueUnboxed) {
            Wh_Log(L"Unsupported property class: %s",
                   winrt::get_class_name(value).c_str());
            return false;
        }

        if (*expectedUnboxed != *valueUnboxed) {
            return false;
        }
    }

    if (matcher.visualStateGroupName && visualStateGroup) {
        *visualStateGroup =
            GetVisualStateGroup(element, *matcher.visualStateGroupName);
    }

    return true;
}

// Aggregated resolved rules for an element. Value-rules are still bucketed by
// visual-state-group (each target's rules live under that target's @VSGName);
// captures are intentionally NOT per-VSG -- they are wired up once at element
// level (see SetUpCapturesForElement).
struct ElementResolvedRules {
    std::unordered_map<VisualStateGroup, PropertyOverrides> overridesPerVSG;
    std::vector<CaptureSpec> captures;
    bool hasDynamicValues = false;
};

ElementResolvedRules FindElementPropertyOverrides(FrameworkElement element,
                                                  PCWSTR fallbackClassName) {
    ElementResolvedRules result;
    std::unordered_set<DependencyProperty> propertiesAdded;
    std::unordered_set<std::wstring> capturesAdded;

    for (auto it = g_elementsCustomizationRules.rbegin();
         it != g_elementsCustomizationRules.rend(); ++it) {
        auto& override = *it;

        VisualStateGroup visualStateGroup = nullptr;

        if (!TestElementMatcher(element, override.elementMatcher,
                                &visualStateGroup, fallbackClassName)) {
            continue;
        }

        // Using iter.Parent() was sometimes returning null, so use
        // VisualTreeHelper::GetParent below instead.
        //
        // Recursive lambda so that '*' can backtrack: when a candidate match
        // for the wildcard's next matcher leads to a failure further up the
        // chain, retry with a farther ancestor.
        auto& parentMatchers = override.parentElementMatchers;
        auto matchParents = [&](auto& self, FrameworkElement iter,
                                size_t mi) -> bool {
            if (mi >= parentMatchers.size()) {
                return true;
            }

            auto& matcher = parentMatchers[mi];

            if (matcher.kind == ElementMatcher::Kind::Root) {
                if (Media::VisualTreeHelper::GetParent(iter)) {
                    return false;
                }

                return self(self, iter, mi + 1);
            }

            if (matcher.kind == ElementMatcher::Kind::Wildcard) {
                // '*' is always followed by an Element matcher (validated at
                // parse time). Walk up parents and try recursing for each
                // ancestor that matches the next matcher.
                auto& nextMatcher = parentMatchers[mi + 1];
                auto cur = iter;
                while (true) {
                    auto parent = Media::VisualTreeHelper::GetParent(cur)
                                      .try_as<FrameworkElement>();
                    if (!parent) {
                        return false;
                    }

                    cur = parent;
                    if (TestElementMatcher(cur, nextMatcher, &visualStateGroup,
                                           nullptr) &&
                        self(self, cur, mi + 2)) {
                        return true;
                    }
                }
            }

            auto parent = Media::VisualTreeHelper::GetParent(iter)
                              .try_as<FrameworkElement>();
            if (!parent) {
                return false;
            }

            if (!TestElementMatcher(parent, matcher, &visualStateGroup,
                                    nullptr)) {
                return false;
            }

            return self(self, parent, mi + 1);
        };

        if (!matchParents(matchParents, element, 0)) {
            continue;
        }

        std::wstring_view fallbackType =
            fallbackClassName ? fallbackClassName
                              : winrt::name_of<FrameworkElement>();
        const auto& resolvedRules = GetResolvedPropertyOverrides(
            override.elementMatcher.type, fallbackType,
            &override.propertyOverrides);

        result.hasDynamicValues |= resolvedRules.hasDynamicValues;

        auto& propertyOverridesForVSG =
            result.overridesPerVSG[visualStateGroup];
        std::wstring elementInstanceXaml;
        std::vector<std::pair<DependencyProperty, std::wstring>>
            elementInstanceCells;
        for (const auto& [property, valuesPerVisualState] :
             resolvedRules.propertyOverrides) {
            bool propertyInserted = propertiesAdded.insert(property).second;
            if (!propertyInserted) {
                continue;
            }

            auto& propertyOverrides = propertyOverridesForVSG[property];
            for (const auto& [visualState, value] : valuesPerVisualState) {
                propertyOverrides.insert({visualState, value});
            }

            if (auto it = resolvedRules.elementInstanceSetters.find(property);
                it != resolvedRules.elementInstanceSetters.end()) {
                for (const auto& [visualState, setterXaml] : it->second) {
                    elementInstanceXaml += setterXaml;
                    elementInstanceCells.push_back({property, visualState});
                }
            }
        }

        // On failure, the element keeps the values shared with other elements.
        if (!elementInstanceCells.empty()) {
            try {
                auto style = GetStyleFromXamlSettersWithFallbackType(
                    override.elementMatcher.type, fallbackType,
                    elementInstanceXaml);
                for (size_t i = 0; i < elementInstanceCells.size(); i++) {
                    const auto& [property, visualState] =
                        elementInstanceCells[i];
                    propertyOverridesForVSG[property][visualState] =
                        style.Setters().GetAt(i).as<Setter>().Value();
                }
            } catch (winrt::hresult_error const& ex) {
                Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
            }
        }

        for (const auto& capture : resolvedRules.captures) {
            if (!capturesAdded.insert(capture.varName).second) {
                continue;
            }

            result.captures.push_back(capture);
        }
    }

    std::erase_if(result.overridesPerVSG,
                  [](const auto& item) { return item.second.empty(); });

    return result;
}

struct StyleVariableResolution {
    // Points into state->variables; only valid until that map is next touched,
    // so read it out before doing anything that could apply a style.
    const StyleVariableValue* value = nullptr;
    ElementId owner = ElementId::None;
};

// How well a capture serves a consumer, as a sort key -- smaller is better.
// Captures are ranked by, in order:
//
//  1. Deepest common ancestor with the consumer.
//  2. Shallowest capture element. On a tie the capture that lies on the
//     consumer's own parent chain *is* the common ancestor, so this is what
//     makes a capture on an ancestor beat one on a cousin below it.
//  3. Registration order, applied by the callers below keeping the last of
//     equal keys. Only a last resort, but latest-wins is the useful direction:
//     a host that rebuilds a subtree often leaves the previous copy in the tree
//     beside the new one, and a consumer above both ties on the keys above.
//     The newer capture is the live one.
//
// The closest capture wins even when its value is opaque, in which case the
// consuming style is skipped rather than falling through to a farther capture
// that happens to be usable.
std::pair<int, int> StyleVariableCaptureRank(
    ElementTreeNode const* consumerNode,
    ElementTreeNode const* captureNode) {
    int lcaDepth = ElementTreeLcaDepth(consumerNode, captureNode);
    int captureDepth = captureNode ? static_cast<int>(captureNode->depth)
                                   : std::numeric_limits<int>::max();
    return {-lcaDepth, captureDepth};
}

// Pick the capture of `varName` that `consumerNode` should read.
StyleVariableResolution FindWinningCapture(
    StyleVariableState* state,
    const std::wstring& varName,
    ElementTreeNode const* consumerNode) {
    StyleVariableResolution result;

    auto it = state->variables.find(varName);
    if (it == state->variables.end() || it->second.empty()) {
        return result;
    }

    const auto& captures = it->second;
    if (captures.size() == 1) {
        // The common case by far: nothing to rank, and the owner's spine node
        // never has to be resolved.
        return {&captures.front().value, captures.front().elementId};
    }

    std::pair<int, int> bestRank;
    for (const auto& capture : captures) {
        ElementTreeNode const* captureNode = nullptr;
        if (auto elementIt =
                g_elementsCustomizationState.find(capture.elementId);
            elementIt != g_elementsCustomizationState.end()) {
            captureNode = EnsureElementTreeNode(elementIt->second);
        }

        auto rank = StyleVariableCaptureRank(consumerNode, captureNode);
        if (!result.value || rank <= bestRank) {
            bestRank = rank;
            result = {&capture.value, capture.elementId};
        }
    }

    return result;
}

// A capture reduced to what ranking needs. The node is held by strong ref so a
// snapshot stays usable even after re-entrant work tears the owning element
// down.
struct StyleVariableCandidate {
    ElementId owner = ElementId::None;
    std::shared_ptr<ElementTreeNode> node;
};

// Resolve every capture's spine node once. A pass that ranks one variable
// against many consumers would otherwise repeat the same lookups per consumer,
// and only the ranking actually varies between them.
std::vector<StyleVariableCandidate> SnapshotStyleVariableCaptures(
    const std::vector<StyleVariableCapture>& captures) {
    std::vector<StyleVariableCandidate> candidates;
    candidates.reserve(captures.size());

    for (const auto& capture : captures) {
        StyleVariableCandidate candidate;
        candidate.owner = capture.elementId;
        if (auto elementIt =
                g_elementsCustomizationState.find(capture.elementId);
            elementIt != g_elementsCustomizationState.end()) {
            auto& elementCustomizationState = elementIt->second;
            EnsureElementTreeNode(elementCustomizationState);
            candidate.node = elementCustomizationState.treeNode;
        }

        candidates.push_back(std::move(candidate));
    }

    return candidates;
}

// The owner FindWinningCapture would pick, ranked from a snapshot. A snapshot
// taken before a re-entrant capture change can go stale, which at worst skips a
// consumer that needed redoing -- the change that invalidated it queues its own
// propagation, and that pass re-snapshots and picks the consumer up.
ElementId PickWinningCaptureOwner(
    const std::vector<StyleVariableCandidate>& candidates,
    ElementTreeNode const* consumerNode) {
    ElementId owner = ElementId::None;
    bool haveBest = false;
    std::pair<int, int> bestRank;

    for (const auto& candidate : candidates) {
        auto rank =
            StyleVariableCaptureRank(consumerNode, candidate.node.get());
        if (!haveBest || rank <= bestRank) {
            haveBest = true;
            bestRank = rank;
            owner = candidate.owner;
        }
    }

    return owner;
}

// What a `{{...}}` expansion needs. `consumerNode` is the consuming element's
// position in the tree, used to pick the closest capture of each name.
struct StyleVariableLookupContext {
    StyleVariableState* state;
    ElementTreeNode const* consumerNode;
    std::vector<StyleVariableDependency>* outDeps;
};

bool IsValidStyleVariableIdentifier(std::wstring_view sv) {
    if (sv.empty()) {
        return false;
    }
    auto isStart = [](wchar_t c) {
        return (c >= L'A' && c <= L'Z') || (c >= L'a' && c <= L'z') ||
               c == L'_';
    };
    auto isCont = [&](wchar_t c) {
        return isStart(c) || (c >= L'0' && c <= L'9');
    };
    if (!isStart(sv[0])) {
        return false;
    }
    for (size_t i = 1; i < sv.size(); i++) {
        if (!isCont(sv[i])) {
            return false;
        }
    }
    return true;
}

// Value produced while evaluating a `{{ ... }}` expression: either a number or
// a string. Number literals and numeric variables produce numbers; backtick-
// delimited string literals and string-typed variables produce strings.
struct StyleExpressionValue {
    // Engaged => numeric value; otherwise `text` holds the string value.
    std::optional<double> number;
    std::wstring text;

    static StyleExpressionValue Number(double d) { return {d, std::wstring()}; }
    static StyleExpressionValue String(std::wstring s) {
        return {std::nullopt, std::move(s)};
    }

    bool IsNumber() const { return number.has_value(); }
};

// Thrown by a live skip() call to unwind the evaluator. Not a std::exception,
// so a generic failure handler on the way up does not mistake it for an error.
struct StyleVariableSkipRequested {};

// Recursive-descent evaluator for `{{ ... }}` expressions. Operands: number
// literals, backtick-delimited string literals, style variable references, and
// parenthesized subexpressions. Operators: binary + - * /, unary - / +, the
// comparisons < <= == >= > !=, the conditional operator cond ? a : b, the
// two-arg functions min(a, b) and max(a, b), and skip(), which throws
// StyleVariableSkipRequested so the consuming style is left unapplied.
// Standard math precedence.
// Arithmetic, relational, unary-sign, and min/max operators require numeric
// operands; == and != compare two numbers or two strings; the conditional
// selects one of its (possibly string) branches. Evaluate() formats the result
// to text.
//
// Variable references pushed into outDeps so the dependent style can be
// re-evaluated when those variables change.
class StyleVariableExpressionEvaluator {
   public:
    StyleVariableExpressionEvaluator(std::wstring_view text,
                                     const StyleVariableLookupContext* context)
        : m_text(text), m_context(context) {}

    // Returns the text form of the result: numeric results are formatted with
    // FormatDoubleInvariant, string results are returned verbatim. Throws
    // std::runtime_error on parse / evaluation failure (including when a value
    // is used where the grammar requires a number).
    std::wstring Evaluate() {
        m_pos = 0;
        SkipWhitespace();
        StyleExpressionValue v = ParseExpression();
        SkipWhitespace();
        if (m_pos != m_text.size()) {
            throw std::runtime_error(
                "Unexpected trailing characters in style variable expression");
        }
        if (v.IsNumber()) {
            return FormatDoubleInvariant(*v.number);
        }
        return v.text;
    }

   private:
    void SkipWhitespace() {
        while (m_pos < m_text.size() &&
               (m_text[m_pos] == L' ' || m_text[m_pos] == L'\t' ||
                m_text[m_pos] == L'\r' || m_text[m_pos] == L'\n')) {
            m_pos++;
        }
    }

    bool ConsumeChar(wchar_t c) {
        SkipWhitespace();
        if (m_pos < m_text.size() && m_text[m_pos] == c) {
            m_pos++;
            return true;
        }
        return false;
    }

    // Tries to consume the multi-char operator `op` at the current position
    // (after skipping leading whitespace). The operator must match exactly with
    // no embedded whitespace; advances past it and returns true on success.
    bool ConsumeOperator(std::wstring_view op) {
        SkipWhitespace();
        if (m_text.size() - m_pos >= op.size() &&
            m_text.compare(m_pos, op.size(), op) == 0) {
            m_pos += op.size();
            return true;
        }
        return false;
    }

    // Unwraps a numeric operand. In a dead ternary branch (m_live == false) the
    // value is discarded, so a string operand is tolerated (reported as 0)
    // rather than aborting the whole expression.
    double RequireNumber(const StyleExpressionValue& v) {
        if (v.IsNumber()) {
            return *v.number;
        }
        if (m_live) {
            throw std::runtime_error(
                "Non-numeric value used where a number is required in style "
                "variable expression");
        }
        return 0.0;
    }

    // Equality test for == / !=. Two numbers compare numerically, two strings
    // compare by content. A number/string mismatch is always unequal rather
    // than an error, so `{{var == `` ? default : var}}` can supply a fallback
    // for an undefined variable (which reads as the empty string) without
    // failing when the variable is instead a captured number.
    bool ValuesEqual(const StyleExpressionValue& a,
                     const StyleExpressionValue& b) {
        if (a.IsNumber() && b.IsNumber()) {
            return *a.number == *b.number;
        }
        if (!a.IsNumber() && !b.IsNumber()) {
            return a.text == b.text;
        }
        return false;
    }

    StyleExpressionValue ParseExpression() { return ParseTernary(); }

    // Conditional operator `cond ? thenVal : elseVal`, right-associative.
    // Short-circuit: only the taken branch is evaluated. The untaken branch is
    // still parsed (to advance the position and enforce syntax) with m_live
    // cleared, which suppresses value-level errors (division by zero, a
    // non-numeric / undefined variable, an unknown function), skip(), and
    // dependency capture for that branch.
    StyleExpressionValue ParseTernary() {
        StyleExpressionValue cond = ParseEquality();
        if (!ConsumeChar(L'?')) {
            return cond;
        }
        bool condTrue = RequireNumber(cond) != 0.0;
        bool prevLive = m_live;

        m_live = prevLive && condTrue;
        StyleExpressionValue thenVal = ParseExpression();
        m_live = prevLive;

        if (!ConsumeChar(L':')) {
            throw std::runtime_error(
                "Missing ':' for '?' in style variable expression");
        }

        m_live = prevLive && !condTrue;
        StyleExpressionValue elseVal = ParseTernary();
        m_live = prevLive;

        return condTrue ? thenVal : elseVal;
    }

    StyleExpressionValue ParseEquality() {
        StyleExpressionValue v = ParseRelational();
        while (true) {
            if (ConsumeOperator(L"==")) {
                v = StyleExpressionValue::Number(
                    ValuesEqual(v, ParseRelational()) ? 1.0 : 0.0);
            } else if (ConsumeOperator(L"!=")) {
                v = StyleExpressionValue::Number(
                    ValuesEqual(v, ParseRelational()) ? 0.0 : 1.0);
            } else {
                break;
            }
        }
        return v;
    }

    StyleExpressionValue ParseRelational() {
        StyleExpressionValue v = ParseAdditive();
        while (true) {
            // Match the two-char operators before their single-char prefixes.
            if (ConsumeOperator(L"<=")) {
                double lhs = RequireNumber(v);
                v = StyleExpressionValue::Number(
                    lhs <= RequireNumber(ParseAdditive()) ? 1.0 : 0.0);
            } else if (ConsumeOperator(L">=")) {
                double lhs = RequireNumber(v);
                v = StyleExpressionValue::Number(
                    lhs >= RequireNumber(ParseAdditive()) ? 1.0 : 0.0);
            } else if (ConsumeOperator(L"<")) {
                double lhs = RequireNumber(v);
                v = StyleExpressionValue::Number(
                    lhs < RequireNumber(ParseAdditive()) ? 1.0 : 0.0);
            } else if (ConsumeOperator(L">")) {
                double lhs = RequireNumber(v);
                v = StyleExpressionValue::Number(
                    lhs > RequireNumber(ParseAdditive()) ? 1.0 : 0.0);
            } else {
                break;
            }
        }
        return v;
    }

    StyleExpressionValue ParseAdditive() {
        StyleExpressionValue v = ParseTerm();
        while (true) {
            SkipWhitespace();
            if (ConsumeChar(L'+')) {
                double lhs = RequireNumber(v);
                v = StyleExpressionValue::Number(lhs +
                                                 RequireNumber(ParseTerm()));
            } else if (ConsumeChar(L'-')) {
                double lhs = RequireNumber(v);
                v = StyleExpressionValue::Number(lhs -
                                                 RequireNumber(ParseTerm()));
            } else {
                break;
            }
        }
        return v;
    }

    StyleExpressionValue ParseTerm() {
        StyleExpressionValue v = ParseFactor();
        while (true) {
            SkipWhitespace();
            if (ConsumeChar(L'*')) {
                double lhs = RequireNumber(v);
                v = StyleExpressionValue::Number(lhs *
                                                 RequireNumber(ParseFactor()));
            } else if (ConsumeChar(L'/')) {
                double lhs = RequireNumber(v);
                double rhs = RequireNumber(ParseFactor());
                if (rhs == 0.0) {
                    if (m_live) {
                        throw std::runtime_error(
                            "Division by zero in style variable expression");
                    }
                    // Dead ternary branch: the result is discarded, so skip the
                    // divide instead of throwing or producing inf/nan.
                    v = StyleExpressionValue::Number(lhs);
                } else {
                    v = StyleExpressionValue::Number(lhs / rhs);
                }
            } else {
                break;
            }
        }
        return v;
    }

    StyleExpressionValue ParseFactor() {
        SkipWhitespace();
        if (ConsumeChar(L'+')) {
            return StyleExpressionValue::Number(RequireNumber(ParseFactor()));
        }
        if (ConsumeChar(L'-')) {
            return StyleExpressionValue::Number(-RequireNumber(ParseFactor()));
        }
        return ParsePrimary();
    }

    StyleExpressionValue ParsePrimary() {
        SkipWhitespace();
        if (m_pos >= m_text.size()) {
            throw std::runtime_error(
                "Unexpected end of style variable expression");
        }

        wchar_t c = m_text[m_pos];
        if (c == L'(') {
            m_pos++;
            StyleExpressionValue v = ParseExpression();
            SkipWhitespace();
            if (!ConsumeChar(L')')) {
                throw std::runtime_error(
                    "Missing ')' in style variable expression");
            }
            return v;
        }

        if (c == L'`') {
            return ParseStringLiteral();
        }

        if ((c >= L'0' && c <= L'9') || c == L'.') {
            return StyleExpressionValue::Number(ParseNumberLiteral());
        }

        if ((c >= L'A' && c <= L'Z') || (c >= L'a' && c <= L'z') || c == L'_') {
            return ParseIdentifierOrCall();
        }

        throw std::runtime_error(
            "Unexpected character in style variable expression");
    }

    // Backtick-delimited string literal. A doubled backtick encodes one literal
    // backtick character; every other character is taken verbatim. Backtick is
    // used (rather than a quote) so that literals don't clash with the string
    // quoting of YAML settings or with the double quotes of XAML attributes,
    // inside which these expressions often appear. The literal must be closed
    // before the end of the expression.
    StyleExpressionValue ParseStringLiteral() {
        m_pos++;  // Skip the opening backtick.
        std::wstring out;
        while (m_pos < m_text.size()) {
            wchar_t c = m_text[m_pos];
            if (c == L'`') {
                if (m_pos + 1 < m_text.size() && m_text[m_pos + 1] == L'`') {
                    out.push_back(L'`');
                    m_pos += 2;
                    continue;
                }
                m_pos++;
                return StyleExpressionValue::String(std::move(out));
            }
            out.push_back(c);
            m_pos++;
        }
        throw std::runtime_error(
            "Unterminated string literal in style variable expression");
    }

    double ParseNumberLiteral() {
        size_t start = m_pos;
        bool sawDigit = false;
        bool sawDot = false;
        while (m_pos < m_text.size()) {
            wchar_t c = m_text[m_pos];
            if (c >= L'0' && c <= L'9') {
                sawDigit = true;
                m_pos++;
            } else if (c == L'.' && !sawDot) {
                sawDot = true;
                m_pos++;
            } else {
                break;
            }
        }
        if (m_pos < m_text.size() &&
            (m_text[m_pos] == L'e' || m_text[m_pos] == L'E')) {
            m_pos++;
            if (m_pos < m_text.size() &&
                (m_text[m_pos] == L'+' || m_text[m_pos] == L'-')) {
                m_pos++;
            }
            while (m_pos < m_text.size() && m_text[m_pos] >= L'0' &&
                   m_text[m_pos] <= L'9') {
                m_pos++;
            }
        }
        if (!sawDigit) {
            throw std::runtime_error(
                "Bad number literal in style variable expression");
        }
        auto parsed = ParseDoubleInvariant(m_text.substr(start, m_pos - start));
        if (!parsed) {
            throw std::runtime_error(
                "Bad number literal in style variable expression");
        }
        return *parsed;
    }

    StyleExpressionValue ParseIdentifierOrCall() {
        size_t start = m_pos;
        while (m_pos < m_text.size()) {
            wchar_t c = m_text[m_pos];
            if ((c >= L'A' && c <= L'Z') || (c >= L'a' && c <= L'z') ||
                (c >= L'0' && c <= L'9') || c == L'_') {
                m_pos++;
            } else {
                break;
            }
        }
        std::wstring_view ident = m_text.substr(start, m_pos - start);
        SkipWhitespace();
        if (m_pos < m_text.size() && m_text[m_pos] == L'(') {
            m_pos++;
            if (ident == L"skip") {
                if (!ConsumeChar(L')')) {
                    throw std::runtime_error(
                        "skip() takes no arguments in style variable "
                        "expression");
                }
                if (m_live) {
                    throw StyleVariableSkipRequested{};
                }
                // Dead ternary branch: value discarded.
                return StyleExpressionValue::Number(0.0);
            }
            double a = RequireNumber(ParseExpression());
            if (!ConsumeChar(L',')) {
                throw std::runtime_error(
                    "Expected ',' in min/max style variable call");
            }
            double b = RequireNumber(ParseExpression());
            if (!ConsumeChar(L')')) {
                throw std::runtime_error(
                    "Missing ')' after min/max style variable call");
            }
            if (ident == L"min") {
                return StyleExpressionValue::Number((a < b) ? a : b);
            }
            if (ident == L"max") {
                return StyleExpressionValue::Number((a > b) ? a : b);
            }
            if (m_live) {
                throw std::runtime_error(
                    "Unknown function in style variable expression");
            }
            // Dead ternary branch: value discarded, don't fail on the name.
            return StyleExpressionValue::Number(0.0);
        }
        return LookupVariable(std::wstring(ident));
    }

    StyleExpressionValue LookupVariable(const std::wstring& name) {
        // In a dead ternary branch (m_live == false) the value is discarded, so
        // skip the lookup along with dependency capture and the value-level
        // errors below; the branch must not abort the whole expression, and
        // every operator tolerates a string operand while not live.
        if (!m_live) {
            return StyleExpressionValue::String(L"");
        }

        auto resolution =
            FindWinningCapture(m_context->state, name, m_context->consumerNode);

        if (m_context->outDeps) {
            m_context->outDeps->push_back({name, resolution.owner});
        }
        if (!resolution.value) {
            Wh_Log(L"Style variable '%s' not defined; treating as empty string",
                   name.c_str());
            // Undefined reads as the empty string sentinel, so `{{var == `` ?
            // default : var}}` can detect the undefined state and substitute a
            // fallback. Arithmetic on an undefined variable then fails
            // RequireNumber and skips the style, rather than silently using 0.
            return StyleExpressionValue::String(L"");
        }
        if (resolution.value->numeric) {
            return StyleExpressionValue::Number(*resolution.value->numeric);
        }
        // Non-numeric primitive (e.g. a captured string property): usable as a
        // string operand.
        if (resolution.value->substitutable) {
            return StyleExpressionValue::String(resolution.value->stringForm);
        }
        // Opaque capture (brush, thickness, etc.): no value form usable in an
        // expression.
        throw std::runtime_error(
            "Style variable used in expression is not a primitive value");
    }

    std::wstring_view m_text;
    const StyleVariableLookupContext* m_context;
    size_t m_pos = 0;
    // When false, we're parsing (but discarding) the untaken branch of a
    // ternary; value-level errors and dependency capture are suppressed.
    bool m_live = true;
};

// Evaluate a single expression body (the text between `{{` and `}}`). If the
// body is a bare identifier, returns the variable's `stringForm` directly --
// but only when the captured value is a primitive type flagged `substitutable`
// (numeric, boolean, or string). Missing variables and opaque-type captures
// both cause this function to return std::nullopt, at which point
// ExpandStyleVariables aborts the whole expansion and the consuming style is
// skipped. This matches the arithmetic path's behaviour of failing closed
// rather than substituting a value that won't parse. A live skip() call unwinds
// through here as StyleVariableSkipRequested.
std::optional<std::wstring> EvaluateStyleVariableExpression(
    std::wstring_view exprText,
    const StyleVariableLookupContext* context) {
    auto trimmed = TrimStringView(exprText);
    if (trimmed.empty()) {
        Wh_Log(L"Empty style variable expression");
        return std::nullopt;
    }

    if (IsValidStyleVariableIdentifier(trimmed)) {
        std::wstring name(trimmed);
        auto resolution =
            FindWinningCapture(context->state, name, context->consumerNode);
        if (context->outDeps) {
            context->outDeps->push_back({name, resolution.owner});
        }
        if (!resolution.value) {
            Wh_Log(L"Style variable '%s' not yet defined; skipping style",
                   name.c_str());
            return std::nullopt;
        }
        if (!resolution.value->substitutable) {
            Wh_Log(
                L"Style variable '%s' is not substitutable (captured type "
                L"'%s'); skipping style",
                name.c_str(), resolution.value->stringForm.c_str());
            return std::nullopt;
        }
        return resolution.value->stringForm;
    }

    try {
        StyleVariableExpressionEvaluator eval(trimmed, context);
        return eval.Evaluate();
    } catch (StyleVariableSkipRequested const&) {
        Wh_Log(L"skip() reached in '%.*s'; leaving style unapplied",
               static_cast<int>(trimmed.size()), trimmed.data());
        throw;
    } catch (std::exception const& ex) {
        Wh_Log(L"Style variable expression failed: %S (in '%.*s')", ex.what(),
               static_cast<int>(trimmed.size()), trimmed.data());
        return std::nullopt;
    }
}

// Walks the input text, repeatedly expanding the innermost `{{ ... }}`
// substitution. Returns std::nullopt on parse failure (and logs a warning); a
// StyleVariableSkipRequested from an expression propagates out.
//
// Inner-matching rule: the first `}}` is paired with the *rightmost* `{{` that
// precedes it. So `{{{x}}}` -> `{` + value-of-x + `}` (literal outer braces).
//
// Substituted text is treated as literal (no further `{{...}}` expansion of the
// substituted output) to keep behavior predictable.
std::optional<std::wstring> ExpandStyleVariables(
    std::wstring_view input,
    const StyleVariableLookupContext* context) {
    std::wstring result(input);
    size_t scanFrom = 0;

    while (true) {
        size_t closePos = std::wstring::npos;
        for (size_t i = scanFrom; i + 1 < result.size(); i++) {
            if (result[i] == L'}' && result[i + 1] == L'}') {
                closePos = i;
                break;
            }
        }
        if (closePos == std::wstring::npos) {
            break;
        }

        // Find rightmost `{{` strictly before closePos. Search from closePos -
        // 1 downward; the pair occupies indices (j-1, j).
        size_t openPos = std::wstring::npos;
        if (closePos >= 2) {
            for (size_t j = closePos - 1; j >= 1; j--) {
                if (result[j - 1] == L'{' && result[j] == L'{') {
                    openPos = j - 1;
                    break;
                }
                if (j == 1) {
                    break;
                }
            }
        }

        if (openPos == std::wstring::npos) {
            Wh_Log(L"Unmatched '}}' in style value at offset %zu", closePos);
            return std::nullopt;
        }

        std::wstring_view exprText(result.data() + openPos + 2,
                                   closePos - openPos - 2);
        auto expanded = EvaluateStyleVariableExpression(exprText, context);
        if (!expanded) {
            return std::nullopt;
        }

        size_t spanLen = closePos + 2 - openPos;
        result.replace(openPos, spanLen, *expanded);
        scanFrom = openPos + expanded->size();
    }

    return result;
}

// Read a property's current effective value and convert it to a
// StyleVariableValue suitable for `{{Var}}` substitution. Numeric primitives
// produce both string + numeric forms and are flagged substitutable; boolean
// and string primitives are flagged substitutable but have no numeric form.
// Opaque types (brushes, thicknesses, etc.) record only the captured class name
// as a diagnostic and are NOT flagged substitutable -- the bare- identifier
// substitution path skips them rather than emitting a class name into the XAML
// output.
StyleVariableValue ReadCapturedStyleVariableValue(FrameworkElement element,
                                                  DependencyProperty property) {
    StyleVariableValue out;

    auto elementDo = element.as<DependencyObject>();
    winrt::Windows::Foundation::IInspectable value{nullptr};
    // Get effective value so layout-driven properties like ActualWidth (which
    // never have a local value) still capture.
    try {
        value = elementDo.GetValue(property);
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }
    if (!value || value == DependencyProperty::UnsetValue()) {
        out.stringForm = L"";
        return out;
    }

    try {
        if (auto unboxed = TryUnboxPropertyValue(value)) {
            out.stringForm = FormatUnboxedPropertyValue(*unboxed);
            out.numeric = UnboxedPropertyValueAsNumeric(*unboxed);
            out.substitutable = true;
            return out;
        }

        // Opaque value (brush, thickness, etc.). Stored as a diagnostic only;
        // not flagged substitutable, so bare `{{Var}}` skips the consuming
        // style with a clear log message rather than emitting `className` into
        // the XAML.
        out.stringForm = std::wstring(winrt::get_class_name(value));
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        out.stringForm = L"";
    }
    return out;
}

// Remove this (elementId, property) entry from the consumer lists of every
// variable named in oldDeps, then add it for every variable named in newDeps.
// `fallbackClassName` is stored on each newly-added consumer entry so the
// per-consumer context is preserved across propagations; it is irrelevant when
// newDeps is empty (pure-removal calls from the cleanup paths).
void UpdateStyleVariableConsumers(
    StyleVariableState* state,
    ElementId elementId,
    DependencyProperty property,
    PCWSTR fallbackClassName,
    const std::vector<StyleVariableDependency>& oldDeps,
    const std::vector<StyleVariableDependency>& newDeps) {
    if (!state) {
        // Without a registry there is nothing to clean up, and nowhere to
        // route propagations for new registrations (newDeps).
        return;
    }

    for (const auto& dep : oldDeps) {
        auto it = state->consumers.find(dep.name);
        if (it == state->consumers.end()) {
            continue;
        }
        auto& consumers = it->second;
        ReleaseStyleVariableElementRefs(
            state, elementId,
            std::erase_if(consumers, [&](const StyleVariableConsumer& c) {
                return c.elementId == elementId && c.property == property;
            }));
        if (consumers.empty()) {
            state->consumers.erase(it);
        }
    }

    std::wstring fallbackClassNameStr =
        fallbackClassName ? fallbackClassName : L"";
    for (const auto& dep : newDeps) {
        auto& consumers = state->consumers[dep.name];
        bool already = std::any_of(consumers.begin(), consumers.end(),
                                   [&](const StyleVariableConsumer& c) {
                                       return c.elementId == elementId &&
                                              c.property == property;
                                   });
        if (!already) {
            consumers.push_back({elementId, property, fallbackClassNameStr});
            AddStyleVariableElementRef(state, elementId);
        }
    }
}

// Value comparison of `a` and `b` as boxes of the first struct type in
// T, Ts... that `a` is a box of; nullopt when it is none of them.
template <typename T, typename... Ts>
std::optional<bool> SameBoxedStruct(
    winrt::Windows::Foundation::IInspectable const& a,
    winrt::Windows::Foundation::IInspectable const& b) {
    if (auto ra = a.try_as<winrt::Windows::Foundation::IReference<T>>()) {
        auto rb = b.try_as<winrt::Windows::Foundation::IReference<T>>();
        return rb && ra.Value() == rb.Value();
    }
    if constexpr (sizeof...(Ts) > 0) {
        return SameBoxedStruct<Ts...>(a, b);
    } else {
        return std::nullopt;
    }
}

// Whether two values read from a property are the same local value. XAML boxes
// value types anew on every read, so those compare by value: primitives and
// enums through TryUnboxPropertyValue, then the struct types styles commonly
// set. Any other boxed value type is taken as unchanged if
// `unknownBoxedValuesSame` is set: adopting a value that may be the mod's own
// would leave it in place on cleanup, the worse mistake. Reference types,
// UnsetValue included, compare by identity.
bool SameLocalValue(winrt::Windows::Foundation::IInspectable const& a,
                    winrt::Windows::Foundation::IInspectable const& b,
                    bool unknownBoxedValuesSame = true) {
    if (a == b) {
        return true;
    }
    if (!a || !b) {
        return false;
    }

    auto ua = TryUnboxPropertyValue(a);
    auto ub = TryUnboxPropertyValue(b);
    if (ua || ub) {
        return ua && ub &&
               std::visit(
                   [](auto const& x, auto const& y) -> bool {
                       using X = std::decay_t<decltype(x)>;
                       if constexpr (!std::is_same_v<
                                         X, std::decay_t<decltype(y)>>) {
                           return false;
                       } else if constexpr (std::is_floating_point_v<X>) {
                           return x == y || (std::isnan(x) && std::isnan(y));
                       } else {
                           return x == y;
                       }
                   },
                   *ua, *ub);
    }

    if (auto same = SameBoxedStruct<
            Thickness, CornerRadius, GridLength,
            winrt::Windows::Foundation::Point, winrt::Windows::Foundation::Size,
            winrt::Windows::Foundation::Rect, winrt::Windows::UI::Color,
            winrt::Windows::UI::Text::FontWeight>(a, b)) {
        return *same;
    }

    auto isBoxedValue = [](winrt::Windows::Foundation::IInspectable const& v) {
        return v.try_as<winrt::Windows::Foundation::IPropertyValue>() !=
                   nullptr ||
               std::wstring_view(winrt::get_class_name(v))
                   .starts_with(L"Windows.Foundation.IReference`1<");
    };
    return unknownBoxedValuesSame && isBoxedValue(a) && isBoxedValue(b);
}

// Whether templates are known to bind the property, by name, with a
// TemplateBinding to a property of another name, such as a ScrollBar's
// Visibility to ComputedVerticalScrollBarVisibility. Tallied from the control
// templates of the Windows SDK's generic.xaml and of WinUI.
bool IsTemplateBoundToOtherName(FrameworkElement const& element,
                                std::wstring_view name) {
    // Bound to a property of another name in about a quarter of the templates
    // or more.
    static constexpr std::wstring_view kOftenOtherName[] = {
        L"AllowDrop",
        L"CanDragItems",
        L"CanReorderItems",
        L"Child",
        L"Command",
        L"CommandParameter",
        L"Components",
        L"Content",
        L"ContentMargin",
        L"ContentTemplate",
        L"DataContext",
        L"Fill",
        L"Glyph",
        L"HorizontalAlignment",
        L"IsEnabled",
        L"ItemContainerStyle",
        L"ItemContainerStyleSelector",
        L"ItemTemplate",
        L"ItemTemplateSelector",
        L"ItemsSource",
        L"Margin",
        L"Maximum",
        L"MaximumRowsOrColumns",
        L"Opacity",
        L"RequestedTheme",
        L"Shape",
        L"Source",
        L"Stroke",
        L"StrokeThickness",
        L"Style",
        L"Text",
        L"To",
        L"Value",
        L"VerticalAlignment",
        L"ViewportSize",
        L"Visibility",
    };
    if (std::ranges::find(kOftenOtherName, name) != std::end(kOftenOtherName)) {
        return true;
    }

    // Bound to a property of another name only in the templates of these
    // controls, by property.
    static constexpr std::pair<std::wstring_view, std::wstring_view>
        kOtherNameByControl[] = {
            {L"Background", L"CalendarView"},
            {L"Background", L"SplitView"},
            {L"ContentTemplateSelector", L"Expander"},
            {L"FontSize", L"TreeViewItem"},
            {L"Foreground", L"CalendarView"},
            {L"Foreground", L"TreeViewItem"},
            {L"Height", L"Button"},
            {L"Height", L"ProgressBar"},
            {L"Width", L"Button"},
            {L"Width", L"NavigationView"},
            {L"Width", L"TextBox"},
        };
    if (std::ranges::find(
            kOtherNameByControl, name,
            &std::pair<std::wstring_view, std::wstring_view>::first) ==
        std::end(kOtherNameByControl)) {
        return false;
    }

    // The templated parent is taken to be the nearest Control ancestor.
    for (auto parent = Media::VisualTreeHelper::GetParent(element); parent;
         parent = Media::VisualTreeHelper::GetParent(parent)) {
        if (!parent.try_as<Controls::Control>()) {
            continue;
        }

        auto fullClassName = winrt::get_class_name(parent);
        std::wstring_view className = fullClassName;
        className = className.substr(className.rfind(L'.') + 1);
        return std::ranges::find(
                   kOtherNameByControl,
                   std::pair<std::wstring_view, std::wstring_view>{
                       name, className}) != std::end(kOtherNameByControl);
    }

    return false;
}

// A TemplateBinding can't be set again, so a binding to the templated parent's
// property of the same name stands in for one. It's kept only if it gives back
// the value the property had, which also rules out most bindings to a property
// of another name that IsTemplateBoundToOtherName doesn't know of.
bool BindToTemplatedParent(
    FrameworkElement const& element,
    DependencyProperty const& property,
    winrt::Windows::Foundation::IInspectable const& value) {
    auto name = GetPropertyName(property);
    if (name.empty() || IsTemplateBoundToOtherName(element, name)) {
        return false;
    }

    try {
        Data::RelativeSource relativeSource;
        relativeSource.Mode(Data::RelativeSourceMode::TemplatedParent);
        Data::Binding binding;
        binding.RelativeSource(relativeSource);
        binding.Path(PropertyPath(name));
        element.SetBinding(property, binding);
        if (SameLocalValue(element.GetAnimationBaseValue(property), value,
                           /*unknownBoxedValuesSame=*/false)) {
            Wh_Log(L"Bound %s to the templated parent", name.c_str());
            return true;
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }

    Wh_Log(L"Binding %s to the templated parent didn't give back its value",
           name.c_str());
    return false;
}

// Puts back the value the property had before the style.
void RestoreOriginalValue(DependencyObject elementDo,
                          DependencyProperty property,
                          OriginalValue const& originalValue) {
    auto element = elementDo.try_as<FrameworkElement>();
    if (element && originalValue.binding) {
        try {
            element.SetBinding(property, originalValue.binding);
            return;
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }
    }

    if (element && originalValue.templateBound &&
        BindToTemplatedParent(element, property, originalValue.value)) {
        return;
    }

    SetOrClearValue(elementDo, property, originalValue.value,
                    /*initialApply=*/false, /*styleValue=*/false);
}

// Before animating a property of a brush or a transform, such as Fill.Color in
// ProgressBar's paused state, XAML replaces the value with a copy of it, unless
// the value is such a copy itself. Whether `value` is one shows in whether a
// storyboard that targets it through a holder replaces the holder's value.
bool IsXamlAnimationCopy(
    winrt::Windows::Foundation::IInspectable const& value) {
    DependencyObject holder{nullptr};
    DependencyProperty property{nullptr};
    PCWSTR path = nullptr;
    if (value.try_as<Media::SolidColorBrush>() ||
        value.try_as<Media::LinearGradientBrush>()) {
        holder = Controls::Border();
        property = Controls::Border::BackgroundProperty();
        path = L"(Border.Background).(Brush.Opacity)";
    } else if (value.try_as<Media::Transform>()) {
        // A path which doesn't resolve is an error, so it names a property of
        // the transform's own type.
        holder = Media::SolidColorBrush();
        property = Media::Brush::TransformProperty();
        if (value.try_as<Media::TranslateTransform>()) {
            path = L"(Brush.Transform).(TranslateTransform.X)";
        } else if (value.try_as<Media::ScaleTransform>()) {
            path = L"(Brush.Transform).(ScaleTransform.ScaleX)";
        } else if (value.try_as<Media::RotateTransform>()) {
            path = L"(Brush.Transform).(RotateTransform.Angle)";
        } else if (value.try_as<Media::SkewTransform>()) {
            path = L"(Brush.Transform).(SkewTransform.AngleX)";
        } else if (value.try_as<Media::CompositeTransform>()) {
            path = L"(Brush.Transform).(CompositeTransform.Rotation)";
        } else if (value.try_as<Media::MatrixTransform>()) {
            path = L"(Brush.Transform).(MatrixTransform.Matrix)";
        } else if (value.try_as<Media::TransformGroup>()) {
            path = L"(Brush.Transform).(TransformGroup.Children)";
        }
    }

    if (!path) {
        return false;
    }

    try {
        holder.SetValue(property, value);
        // Without key frames, beginning the storyboard only resolves the path.
        Media::Animation::ObjectAnimationUsingKeyFrames animation;
        Media::Animation::Storyboard::SetTarget(animation, holder);
        Media::Animation::Storyboard::SetTargetProperty(animation, path);
        Media::Animation::Storyboard storyboard;
        storyboard.Children().Append(animation);
        storyboard.Begin();
        storyboard.Stop();
        return holder.ReadLocalValue(property) == value;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        return false;
    }
}

// Whether `value` is XAML's animation copy of `applied`. XAML copies only the
// property's current value, so a copy of the same type is taken to be one of
// `applied`.
bool IsAnimationCopy(winrt::Windows::Foundation::IInspectable const& value,
                     winrt::Windows::Foundation::IInspectable const& applied) {
    return value && applied && value != applied &&
           winrt::get_class_name(value) == winrt::get_class_name(applied) &&
           IsXamlAnimationCopy(value);
}

// XAML's animation copy of a XamlCompositionBrushBase is an instance of that
// base class itself, which nothing else creates. It lacks the original's
// composition brush, so it renders nothing.
bool IsCompositionBrushCopy(
    winrt::Windows::Foundation::IInspectable const& value) {
    return value && std::wstring_view(winrt::get_class_name(value)) ==
                        winrt::name_of<Media::XamlCompositionBrushBase>();
}

// Let XAML's animation copy of the applied value stand in for it. Applying the
// value again would make the running animation change it in place, for every
// element that shares it. A composition brush's copy renders nothing, so it
// isn't taken.
bool TakeAnimationCopyAsApplied(
    FrameworkElement element,
    DependencyProperty property,
    ElementPropertyCustomizationState* propertyCustomizationState) {
    auto localValue = element.ReadLocalValue(property);
    if (!IsAnimationCopy(localValue,
                         propertyCustomizationState->lastAppliedValue)) {
        return false;
    }

    Wh_Log(L"Taking animation copy of the applied value");
    propertyCustomizationState->lastAppliedValue = localValue;
    return true;
}

// Record a write by something other than the mod as the property's pre-style
// value. A local value still equal to the one the mod applied means nothing
// external happened (animating the property changes only the effective value),
// and adopting the mod's own brush would make it survive cleanup and crash when
// the DLL is unloaded. XAML's animation copy of the applied value is also ours.
void AdoptExternalValueAsOriginal(
    FrameworkElement element,
    DependencyProperty property,
    ElementPropertyCustomizationState* propertyCustomizationState) {
    if (!propertyCustomizationState->customValue) {
        return;
    }
    auto original = ReadOriginalValue(element, property);
    auto const& localValue = original.value;
    if (!SameLocalValue(localValue,
                        propertyCustomizationState->lastAppliedValue) &&
        !IsCompositionBrushCopy(localValue) &&
        !IsAnimationCopy(localValue,
                         propertyCustomizationState->lastAppliedValue)) {
        propertyCustomizationState->originalValue = std::move(original);
    }
}

// Put the property back to its pre-style value and forget what was applied.
// Leaves the dynamic template alone, so a later variable change can apply the
// style again.
void UnapplyStyleValue(
    FrameworkElement element,
    DependencyProperty property,
    ElementPropertyCustomizationState* propertyCustomizationState) {
    AdoptExternalValueAsOriginal(element, property, propertyCustomizationState);
    if (propertyCustomizationState->originalValue) {
        bool wasModifying = g_elementPropertyModifying;
        g_elementPropertyModifying = true;
        RestoreOriginalValue(element, property,
                             *propertyCustomizationState->originalValue);
        g_elementPropertyModifying = wasModifying;
        propertyCustomizationState->originalValue.reset();
    }
    propertyCustomizationState->lastAppliedValue = nullptr;
    propertyCustomizationState->customValue.reset();
}

// Re-evaluate the dynamic template stored on `propertyCustomizationState` and
// return the resolved IInspectable / XamlBlurBrushParams ready to be applied.
// Updates the (elementId, property) -> state->consumers registry to match the
// freshly computed dependency set so future variable changes route to this
// property. The dependency registry is committed *before* the final XAML
// resolution attempt: ExpandStyleVariables records every variable name it scans
// into newDeps even on partial parse failure, which lets a future change to any
// of those variables re-enter this function and retry. The trade-off is that on
// resolution failure the caller's last-good `customValue` is preserved (we
// return std::nullopt and the caller leaves the property as-is); this
// self-heals on the next variable change.
//
// `fallbackClassName` is the consumer-element's own fallback class name (the
// one that was used when matching the consumer's target rule), which is
// generally NOT the same as the capturer's. It is what
// ResolveExpandedSinglePropertyValue feeds to the synthetic <Style> used to
// re-parse the rule body, and it is also stored on each new
// StyleVariableConsumer entry so subsequent propagations route through this
// same context.
//
// `elementCustomizationState` is the consumer's own entry when the caller
// already has it, saving the lookup needed to rank captures by proximity; pass
// nullptr to have it looked up from `elementId`.
//
// Returns std::nullopt if the state has no template, expansion failed, or XAML
// resolution failed. A skip() in the rule body also yields std::nullopt, after
// putting the property back to its original value.
std::optional<PropertyOverrideValue> ResolveDynamicStyleValue(
    StyleVariableState* state,
    ElementId elementId,
    FrameworkElement element,
    DependencyProperty property,
    PCWSTR fallbackClassName,
    ElementPropertyCustomizationState* propertyCustomizationState,
    ElementCustomizationState* elementCustomizationState) {
    if (!propertyCustomizationState->dynamicTemplate) {
        return std::nullopt;
    }

    const auto& tmpl = *propertyCustomizationState->dynamicTemplate;

    if (!elementCustomizationState) {
        if (auto it = g_elementsCustomizationState.find(elementId);
            it != g_elementsCustomizationState.end()) {
            elementCustomizationState = &it->second;
        }
    }

    ElementTreeNode const* consumerNode =
        elementCustomizationState
            ? EnsureElementTreeNode(*elementCustomizationState)
            : nullptr;

    std::vector<StyleVariableDependency> newDeps;
    StyleVariableLookupContext context{state, consumerNode, &newDeps};
    std::optional<std::wstring> expanded;
    bool skipped = false;
    try {
        expanded = ExpandStyleVariables(tmpl.rawValue, &context);
    } catch (StyleVariableSkipRequested const&) {
        skipped = true;
    }

    UpdateStyleVariableConsumers(
        state, elementId, property, fallbackClassName,
        propertyCustomizationState->variableDependencies, newDeps);
    propertyCustomizationState->variableDependencies = std::move(newDeps);

    if (skipped) {
        // Every variable that decides whether skip() is reached was read
        // before it, so targeted propagation still reaches this property.
        propertyCustomizationState->lastResolveFailed = false;
        UnapplyStyleValue(element, property, propertyCustomizationState);
        return std::nullopt;
    }

    if (!expanded) {
        propertyCustomizationState->lastResolveFailed = true;
        return std::nullopt;
    }

    auto typeName = winrt::get_class_name(element);
    auto resolved = ResolveExpandedSinglePropertyValue(
        std::wstring_view(typeName),
        fallbackClassName ? std::wstring_view(fallbackClassName)
                          : winrt::name_of<FrameworkElement>(),
        tmpl.propertyName, *expanded, tmpl.isXamlValue);
    if (!resolved) {
        Wh_Log(
            L"Dynamic style resolution failed for '%s' on %s; keeping "
            L"previously applied value",
            tmpl.propertyName.c_str(), typeName.c_str());
    }
    propertyCustomizationState->lastResolveFailed = !resolved;
    return resolved;
}

// Whether a change to `varName` can alter this property's resolved value.
// `changedOwner` is set when one capture's value changed: only consumers that
// read from that capture are affected. It is empty when the set of captures
// changed instead, in which case `winningOwner` is the capture the consumer
// would read now, and only a consumer whose recorded owner differs needs
// redoing.
bool StyleVariableChangeAffectsConsumer(
    const ElementPropertyCustomizationState& propertyCustomizationState,
    const std::wstring& varName,
    std::optional<ElementId> changedOwner,
    ElementId winningOwner) {
    if (propertyCustomizationState.lastResolveFailed) {
        return true;
    }

    for (const auto& dep : propertyCustomizationState.variableDependencies) {
        if (dep.name != varName) {
            continue;
        }

        return changedOwner ? dep.owner == *changedOwner
                            : dep.owner != winningOwner;
    }

    return false;
}

// Re-evaluate the dependent styles a change to `varName` can actually reach.
// Each consumer carries its own fallbackClassName (recorded when the consumer
// was registered), so propagation uses the consumer's own match-site context to
// re-parse the rule body, even when the capturer was matched against a
// different type/fallback class.
void PropagateStyleVariableChangeCore(StyleVariableState* state,
                                      const std::wstring& varName,
                                      std::optional<ElementId> changedOwner) {
    auto consumersIt = state->consumers.find(varName);
    if (consumersIt == state->consumers.end()) {
        return;
    }

    // Only the ranking varies per consumer, so the captures' spine nodes are
    // resolved once for the whole pass. Needed only when the set of captures
    // changed; a value change routes by the recorded owner instead.
    std::vector<StyleVariableCandidate> candidates;
    if (!changedOwner) {
        if (auto varIt = state->variables.find(varName);
            varIt != state->variables.end()) {
            candidates = SnapshotStyleVariableCaptures(varIt->second);
        }
    }

    auto consumersCopy = consumersIt->second;
    for (const auto& consumer : consumersCopy) {
        auto stateIt = g_elementsCustomizationState.find(consumer.elementId);
        if (stateIt == g_elementsCustomizationState.end()) {
            continue;
        }
        // A reference rather than the iterator: applying a style below can
        // realize children, which re-enters ApplyCustomizations and may rehash
        // g_elementsCustomizationState. Rehashing invalidates iterators but not
        // references to the mapped values. A re-entrant cleanup or re-apply of
        // this same elementId would invalidate both the reference and the loop
        // below, but the re-entrancy is for the newly realized children.
        auto& elementState = stateIt->second;

        auto element = elementState.element;

        // A handful of pointer comparisons against the snapshot above, far
        // cheaper than the re-parse it avoids.
        ElementId winningOwner =
            changedOwner ? ElementId::None
                         : PickWinningCaptureOwner(
                               candidates, EnsureElementTreeNode(elementState));

        PCWSTR consumerFallbackClassName =
            consumer.fallbackClassName.empty()
                ? nullptr
                : consumer.fallbackClassName.c_str();

        for (auto& [vsg, vsgState] : elementState.perVisualStateGroup) {
            auto propIt =
                vsgState->propertyCustomizationStates.find(consumer.property);
            if (propIt == vsgState->propertyCustomizationStates.end()) {
                continue;
            }
            auto& propState = propIt->second;
            if (!propState.dynamicTemplate) {
                continue;
            }

            if (!StyleVariableChangeAffectsConsumer(
                    propState, varName, changedOwner, winningOwner)) {
                continue;
            }

            auto resolved = ResolveDynamicStyleValue(
                state, consumer.elementId, element, consumer.property,
                consumerFallbackClassName, &propState, &elementState);
            if (!resolved) {
                continue;
            }
            AdoptExternalValueAsOriginal(element, consumer.property,
                                         &propState);
            if (!propState.originalValue) {
                propState.originalValue =
                    ReadOriginalValue(element, consumer.property);
            }
            propState.customValue = *resolved;

            bool wasModifying = g_elementPropertyModifying;
            g_elementPropertyModifying = true;
            propState.lastAppliedValue =
                SetOrClearValue(element, consumer.property, *resolved);
            g_elementPropertyModifying = wasModifying;
        }
    }
}

// Notify the styles that depend on `varName`. `changedOwner` names the capture
// whose value changed, or is empty when captures were added or removed.
//
// Applying a style can realize children (running ApplyCustomizations, which
// adds captures) or write a captured property (running a capture callback,
// which g_elementPropertyModifying deliberately does not suppress), so this
// re-enters. Nested calls queue instead of running, and the outermost frame
// drains the queue, which also coalesces a burst into one pass.
void PropagateStyleVariableChange(StyleVariableState* state,
                                  const std::wstring& varName,
                                  std::optional<ElementId> changedOwner) {
    PendingStyleVariablePropagation propagation{state, varName, changedOwner};

    if (g_styleVariablePropagationDepth > 0) {
        auto& pending = g_pendingStyleVariablePropagations;
        if (std::find(pending.begin(), pending.end(), propagation) ==
            pending.end()) {
            pending.push_back(std::move(propagation));
        }
        return;
    }

    StyleVariableStatePin statePin;

    struct DepthScope {
        DepthScope() { g_styleVariablePropagationDepth++; }
        ~DepthScope() { g_styleVariablePropagationDepth--; }
    } depthScope;

    PropagateStyleVariableChangeCore(state, varName, changedOwner);

    // A style that writes a property some rule captures keeps refilling the
    // queue. The unchanged-value fast path settles most such loops within a
    // round or two; a value that oscillates never settles, so give up loudly
    // instead of hanging the UI thread.
    constexpr int kMaxDrainRounds = 32;

    for (int round = 0; !g_pendingStyleVariablePropagations.empty(); round++) {
        if (round >= kMaxDrainRounds) {
            Wh_Log(
                L"Style variables did not settle after %d rounds; dropping %zu "
                L"queued update(s)",
                kMaxDrainRounds, g_pendingStyleVariablePropagations.size());
            g_pendingStyleVariablePropagations.clear();
            break;
        }

        auto pending = std::move(g_pendingStyleVariablePropagations);
        g_pendingStyleVariablePropagations.clear();
        for (const auto& pendingPropagation : pending) {
            PropagateStyleVariableChangeCore(pendingPropagation.state,
                                             pendingPropagation.varName,
                                             pendingPropagation.changedOwner);
        }
    }
}

// std::optional<double>'s operator== follows IEEE (NaN != NaN), which would
// report a NaN capture such as Height=Auto as changed on every re-read.
bool SameNumericValue(const std::optional<double>& a,
                      const std::optional<double>& b) {
    if (a.has_value() != b.has_value()) {
        return false;
    }
    return !a || *a == *b || (std::isnan(*a) && std::isnan(*b));
}

// Store a capture's freshly read value and notify dependents if it changed.
// The comparison is against this capture's own previous value: comparing
// against whichever capture currently wins would silently drop a second
// capturer's change whenever it happened to match. Used by every path that
// publishes a captured value -- the per-property capture callback and the
// SizeChanged catch-all -- so the no-op fast path applies uniformly.
void SetStyleVariableIfChangedAndPropagate(StyleVariableState* state,
                                           const std::wstring& varName,
                                           ElementId owner,
                                           StyleVariableValue value) {
    auto varIt = state->variables.find(varName);
    if (varIt == state->variables.end()) {
        return;
    }

    auto& captures = varIt->second;
    auto it = std::find_if(captures.begin(), captures.end(),
                           [owner](const StyleVariableCapture& capture) {
                               return capture.elementId == owner;
                           });
    if (it == captures.end()) {
        // The capture was torn down between the notification and here.
        return;
    }

    if (it->value.stringForm == value.stringForm &&
        SameNumericValue(it->value.numeric, value.numeric) &&
        it->value.substitutable == value.substitutable) {
        Wh_Log(L"Style variable '%s' unchanged at '%s'", varName.c_str(),
               value.stringForm.c_str());
        return;
    }

    Wh_Log(L"Style variable '%s' changed: '%s' -> '%s'", varName.c_str(),
           it->value.stringForm.c_str(), value.stringForm.c_str());
    it->value = std::move(value);
    PropagateStyleVariableChange(state, varName, owner);
}

// True for layout-driven DPs whose updates do not fire
// RegisterPropertyChangedCallback on UWP, so capture rules on those DPs need
// `FrameworkElement.SizeChanged` as their notification source instead.
bool IsLayoutDrivenSizeProperty(DependencyProperty property) {
    return property == FrameworkElement::ActualWidthProperty() ||
           property == FrameworkElement::ActualHeightProperty();
}

// Wire up `Property=>VarName` capture rules for an element. Called once per
// matched element (captures are not visual-state-aware). Seeds the variables
// from the current property values, registers per-DP property-changed
// callbacks, and -- because UWP's ActualWidth/ActualHeight don't fire those
// callbacks on layout -- subscribes to FrameworkElement.SizeChanged as a
// catch-all that re-reads every active capture on resize.
//
// Seeding writes the captured values into state->variables in a single batch
// (to avoid intermediate inconsistent states for consumers that depend on
// multiple variables from this element) and only then propagates. Every seeded
// name propagates, even one whose value matches an existing capture's: adding a
// capture changes which captures a consumer chooses between, so the consumers
// have to be re-scored regardless of the value. The function does not need the
// capturer's fallbackClassName: each StyleVariableConsumer entry already
// carries its own consumer-side fallback, so propagation routes through the
// right context per consumer.
void SetUpCapturesForElement(StyleVariableState* state,
                             ElementId elementId,
                             FrameworkElement element,
                             const std::vector<CaptureSpec>& captures,
                             ElementCustomizationState* elementState) {
    if (captures.empty()) {
        return;
    }

    auto elementDo = element.as<DependencyObject>();

    std::weak_ptr<StyleVariableState> weakState = state->weak_from_this();

    // Names seeded below, propagated once the whole batch is in place.
    std::vector<std::wstring> seededVarNames;
    seededVarNames.reserve(captures.size());

    // Captures whose source DP is layout-driven (ActualWidth/ActualHeight) need
    // a SizeChanged subscription as their notification source. Collect them so
    // we only subscribe once and only when needed.
    std::vector<std::pair<DependencyProperty, std::wstring>>
        sizeChangedCaptures;

    for (const auto& capture : captures) {
        const auto [it, inserted] =
            elementState->captureCustomizationStates.insert(
                {capture.property, {}});
        if (!inserted) {
            // Same DP captured twice on this element (different rules with the
            // same property); keep the first and warn so the dropped second is
            // not a silent footgun for users who later try to reference the
            // dropped variable in a `{{...}}` substitution.
            Wh_Log(
                L"Capture for property already registered on %s; "
                L"dropping duplicate variable '%s' (kept: '%s')",
                winrt::get_class_name(element).c_str(), capture.varName.c_str(),
                it->second.varName.c_str());
            continue;
        }
        auto& captureState = it->second;
        captureState.varName = capture.varName;

        auto value = ReadCapturedStyleVariableValue(element, capture.property);

        // No entry for this element can exist yet: the insert above rejects a
        // second capture of the same DP, and FindElementPropertyOverrides
        // rejects a second capture of the same name.
        auto& capturesForVar = state->variables[capture.varName];
        Wh_Log(
            L"Seeding capture variable '%s' from %s with value '%s' "
            L"(%zu other capture(s))",
            capture.varName.c_str(), winrt::get_class_name(element).c_str(),
            value.stringForm.c_str(), capturesForVar.size());
        capturesForVar.push_back({elementId, std::move(value)});
        AddStyleVariableElementRef(state, elementId);

        seededVarNames.push_back(capture.varName);

        if (IsLayoutDrivenSizeProperty(capture.property)) {
            sizeChangedCaptures.push_back({capture.property, capture.varName});
            // No property-changed callback: the DP doesn't fire one for layout
            // updates anyway, and SizeChanged below covers it.
            continue;
        }

        std::wstring varName = capture.varName;
        captureState.propertyChangedToken =
            elementDo.RegisterPropertyChangedCallback(
                capture.property,
                [weakState, varName, elementId](DependencyObject sender,
                                                DependencyProperty property) {
                    auto state = weakState.lock();
                    if (!state) {
                        return;
                    }
                    auto element = sender.try_as<FrameworkElement>();
                    if (!element) {
                        return;
                    }
                    auto value =
                        ReadCapturedStyleVariableValue(element, property);
                    SetStyleVariableIfChangedAndPropagate(
                        state.get(), varName, elementId, std::move(value));
                });
    }

    if (!sizeChangedCaptures.empty()) {
        elementState->captureSizeChangedToken = element.SizeChanged(
            [weakState, elementId,
             sizeChangedCaptures = std::move(sizeChangedCaptures)](
                winrt::Windows::Foundation::IInspectable const& sender,
                SizeChangedEventArgs const& e) {
                auto state = weakState.lock();
                if (!state) {
                    return;
                }
                auto element = sender.try_as<FrameworkElement>();
                if (!element) {
                    return;
                }
                Wh_Log(L"SizeChanged on %s: %.3fx%.3f",
                       winrt::get_class_name(element).c_str(),
                       e.NewSize().Width, e.NewSize().Height);
                for (const auto& [property, varName] : sizeChangedCaptures) {
                    auto value =
                        ReadCapturedStyleVariableValue(element, property);
                    SetStyleVariableIfChangedAndPropagate(
                        state.get(), varName, elementId, std::move(value));
                }
            });
    }

    // The new captures may be closer to consumers registered before this
    // element was matched than whatever they were reading.
    for (const auto& varName : seededVarNames) {
        PropagateStyleVariableChange(state, varName, std::nullopt);
    }
}

// Tear down capture subscriptions for an element. Called from
// CleanupCustomizations and UninitializeSettingsAndTap before the
// ElementCustomizationState entry is erased.
void RestoreCapturesForElement(FrameworkElement element,
                               const ElementCustomizationState& elementState) {
    for (const auto& [property, captureState] :
         elementState.captureCustomizationStates) {
        if (!captureState.propertyChangedToken) {
            continue;
        }
        try {
            element.UnregisterPropertyChangedCallback(
                property, captureState.propertyChangedToken);
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }
    }

    if (elementState.captureSizeChangedToken) {
        try {
            element.SizeChanged(elementState.captureSizeChangedToken);
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }
    }
}

// Take an element's captures out of the registry, returning the names they were
// under. Other elements may still capture the same names, so a name only
// becomes undefined once its last capture is gone.
std::vector<std::wstring> WithdrawCapturesForElement(
    StyleVariableState* state,
    ElementId elementId,
    const ElementCustomizationState& elementState) {
    std::vector<std::wstring> varNames;

    for (const auto& [property, captureState] :
         elementState.captureCustomizationStates) {
        if (captureState.varName.empty()) {
            continue;
        }

        auto varIt = state->variables.find(captureState.varName);
        if (varIt == state->variables.end()) {
            continue;
        }

        size_t removed = std::erase_if(
            varIt->second, [elementId](const StyleVariableCapture& capture) {
                return capture.elementId == elementId;
            });
        if (!removed) {
            continue;
        }

        ReleaseStyleVariableElementRefs(state, elementId, removed);

        varNames.push_back(captureState.varName);
        if (varIt->second.empty()) {
            state->variables.erase(varIt);
        }
    }

    return varNames;
}

// Put back the captures WithdrawCapturesForElement took out, returning the
// names they're under. Values are read afresh: the capture callbacks drop
// changes for a capture that isn't in the registry.
std::vector<std::wstring> RepublishCapturesForElement(
    StyleVariableState* state,
    ElementId elementId,
    FrameworkElement element,
    const ElementCustomizationState& elementState) {
    std::vector<std::wstring> varNames;

    for (const auto& [property, captureState] :
         elementState.captureCustomizationStates) {
        if (captureState.varName.empty()) {
            continue;
        }

        auto& captures = state->variables[captureState.varName];
        if (std::any_of(captures.begin(), captures.end(),
                        [elementId](const StyleVariableCapture& capture) {
                            return capture.elementId == elementId;
                        })) {
            continue;
        }

        captures.push_back(
            {elementId, ReadCapturedStyleVariableValue(element, property)});
        AddStyleVariableElementRef(state, elementId);

        varNames.push_back(captureState.varName);
    }

    return varNames;
}

void ApplyCustomizationsForVisualStateGroup(
    StyleVariableState* state,
    ElementId elementId,
    FrameworkElement element,
    VisualStateGroup visualStateGroup,
    PCWSTR fallbackClassName,
    PropertyOverrides propertyOverrides,
    std::shared_ptr<ElementCustomizationStateForVisualStateGroup>
        elementCustomizationStateForVisualStateGroup) {
    auto elementDo = element.as<DependencyObject>();

    VisualState currentVisualState(
        visualStateGroup ? visualStateGroup.CurrentState() : nullptr);

    std::wstring currentVisualStateName(
        currentVisualState ? currentVisualState.Name() : L"");

    for (const auto& [property, valuesPerVisualState] : propertyOverrides) {
        const auto [propertyCustomizationStatesIt, inserted] =
            elementCustomizationStateForVisualStateGroup
                ->propertyCustomizationStates.insert({property, {}});
        if (!inserted) {
            continue;
        }

        auto& propertyCustomizationState =
            propertyCustomizationStatesIt->second;

        auto it = valuesPerVisualState.find(currentVisualStateName);
        if (it == valuesPerVisualState.end() &&
            !currentVisualStateName.empty()) {
            it = valuesPerVisualState.find(L"");
        }

        if (it != valuesPerVisualState.end()) {
            std::optional<PropertyOverrideValue> resolved;
            if (auto* tmpl = std::get_if<DynamicStyleTemplate>(&it->second)) {
                propertyCustomizationState.dynamicTemplate = *tmpl;
                resolved = ResolveDynamicStyleValue(
                    state, elementId, element, property, fallbackClassName,
                    &propertyCustomizationState,
                    /*elementCustomizationState=*/nullptr);
            } else {
                resolved = it->second;
            }

            if (resolved) {
                propertyCustomizationState.originalValue =
                    ReadOriginalValue(element, property);
                propertyCustomizationState.customValue = *resolved;
                propertyCustomizationState.lastAppliedValue = SetOrClearValue(
                    element, property, *resolved, /*initialApply=*/true);
            }
        }

        // Shares ownership of the group, which keeps its entries for as long
        // as it lives.
        std::weak_ptr<ElementPropertyCustomizationState>
            weakPropertyCustomizationState =
                std::shared_ptr<ElementPropertyCustomizationState>(
                    elementCustomizationStateForVisualStateGroup,
                    &propertyCustomizationState);

        propertyCustomizationState.propertyChangedToken =
            elementDo.RegisterPropertyChangedCallback(
                property,
                [weakPropertyCustomizationState](DependencyObject sender,
                                                 DependencyProperty property) {
                    if (g_elementPropertyModifying) {
                        return;
                    }

                    auto propertyCustomizationState =
                        weakPropertyCustomizationState.lock();
                    if (!propertyCustomizationState) {
                        return;
                    }

                    auto element = sender.try_as<FrameworkElement>();
                    if (!element) {
                        return;
                    }

                    if (!propertyCustomizationState->customValue) {
                        return;
                    }

                    if (TakeAnimationCopyAsApplied(
                            element, property,
                            propertyCustomizationState.get())) {
                        return;
                    }

                    AdoptExternalValueAsOriginal(
                        element, property, propertyCustomizationState.get());

                    Wh_Log(L"Re-applying style for %s",
                           winrt::get_class_name(element).c_str());

                    g_elementPropertyModifying = true;
                    propertyCustomizationState->lastAppliedValue =
                        SetOrClearValue(
                            element, property,
                            *propertyCustomizationState->customValue);
                    g_elementPropertyModifying = false;
                });
    }

    if (visualStateGroup) {
        std::wstring fallbackClassNameStr =
            fallbackClassName ? fallbackClassName : L"";
        std::weak_ptr<StyleVariableState> weakState = state->weak_from_this();
        std::weak_ptr<ElementCustomizationStateForVisualStateGroup>
            weakElementCustomizationStateForVisualStateGroup =
                elementCustomizationStateForVisualStateGroup;
        elementCustomizationStateForVisualStateGroup
            ->visualStateGroupCurrentStateChangedToken =
            visualStateGroup.CurrentStateChanged(
                [weakState, propertyOverrides, elementId, fallbackClassNameStr,
                 weakElementCustomizationStateForVisualStateGroup](
                    winrt::Windows::Foundation::IInspectable const& sender,
                    VisualStateChangedEventArgs const& e) {
                    auto state = weakState.lock();
                    auto elementCustomizationStateForVisualStateGroup =
                        weakElementCustomizationStateForVisualStateGroup.lock();
                    if (!state ||
                        !elementCustomizationStateForVisualStateGroup) {
                        return;
                    }

                    auto elementStateIt =
                        g_elementsCustomizationState.find(elementId);
                    if (elementStateIt == g_elementsCustomizationState.end()) {
                        return;
                    }

                    auto element = elementStateIt->second.element;

                    Wh_Log(L"Re-applying all styles for %s",
                           winrt::get_class_name(element).c_str());

                    g_elementPropertyModifying = true;

                    auto& propertyCustomizationStates =
                        elementCustomizationStateForVisualStateGroup
                            ->propertyCustomizationStates;

                    PCWSTR fallbackClassNamePtr =
                        fallbackClassNameStr.empty()
                            ? nullptr
                            : fallbackClassNameStr.c_str();

                    for (const auto& [property, valuesPerVisualState] :
                         propertyOverrides) {
                        auto& propertyCustomizationState =
                            propertyCustomizationStates.at(property);

                        auto newState = e.NewState();
                        auto newStateName =
                            std::wstring{newState ? newState.Name() : L""};
                        auto it = valuesPerVisualState.find(newStateName);
                        if (it == valuesPerVisualState.end()) {
                            it = valuesPerVisualState.find(L"");
                            if (it != valuesPerVisualState.end()) {
                                auto oldState = e.OldState();
                                auto oldStateName = std::wstring{
                                    oldState ? oldState.Name() : L""};
                                if (!valuesPerVisualState.contains(
                                        oldStateName)) {
                                    continue;
                                }
                            }
                        }

                        if (it != valuesPerVisualState.end()) {
                            std::optional<PropertyOverrideValue> resolved;
                            if (auto* tmpl = std::get_if<DynamicStyleTemplate>(
                                    &it->second)) {
                                propertyCustomizationState.dynamicTemplate =
                                    *tmpl;
                                resolved = ResolveDynamicStyleValue(
                                    state.get(), elementId, element, property,
                                    fallbackClassNamePtr,
                                    &propertyCustomizationState,
                                    /*elementCustomizationState=*/nullptr);
                            } else {
                                // Transitioning from dynamic to static for this
                                // visual state: clear template metadata and
                                // unregister consumer entries.
                                if (propertyCustomizationState
                                        .dynamicTemplate) {
                                    UpdateStyleVariableConsumers(
                                        state.get(), elementId, property,
                                        /*fallbackClassName=*/nullptr,
                                        propertyCustomizationState
                                            .variableDependencies,
                                        {});
                                    propertyCustomizationState
                                        .variableDependencies.clear();
                                    propertyCustomizationState.dynamicTemplate
                                        .reset();
                                }

                                resolved = it->second;
                            }

                            if (resolved) {
                                AdoptExternalValueAsOriginal(
                                    element, property,
                                    &propertyCustomizationState);
                                if (!propertyCustomizationState.originalValue) {
                                    propertyCustomizationState.originalValue =
                                        ReadOriginalValue(element, property);
                                }

                                propertyCustomizationState.customValue =
                                    *resolved;
                                propertyCustomizationState.lastAppliedValue =
                                    SetOrClearValue(element, property,
                                                    *resolved);
                            }
                        } else {
                            if (propertyCustomizationState.dynamicTemplate) {
                                UpdateStyleVariableConsumers(
                                    state.get(), elementId, property,
                                    /*fallbackClassName=*/nullptr,
                                    propertyCustomizationState
                                        .variableDependencies,
                                    {});
                                propertyCustomizationState.variableDependencies
                                    .clear();
                                propertyCustomizationState.dynamicTemplate
                                    .reset();
                            }
                            UnapplyStyleValue(element, property,
                                              &propertyCustomizationState);
                        }
                    }

                    g_elementPropertyModifying = false;
                });
    }
}

void RestoreCustomizationsForVisualStateGroup(
    StyleVariableState* state,
    ElementId elementId,
    FrameworkElement element,
    VisualStateGroup visualStateGroup,
    const ElementCustomizationStateForVisualStateGroup&
        elementCustomizationStateForVisualStateGroup) {
    // Before the properties are restored, so that a visual state change which
    // restoring one causes can't apply the style again.
    if (visualStateGroup && elementCustomizationStateForVisualStateGroup
                                .visualStateGroupCurrentStateChangedToken) {
        try {
            visualStateGroup.CurrentStateChanged(
                elementCustomizationStateForVisualStateGroup
                    .visualStateGroupCurrentStateChangedToken);
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }
    }

    for (const auto& [property, propState] :
         elementCustomizationStateForVisualStateGroup
             .propertyCustomizationStates) {
        try {
            element.UnregisterPropertyChangedCallback(
                property, propState.propertyChangedToken);
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }

        if (!propState.variableDependencies.empty()) {
            UpdateStyleVariableConsumers(state, elementId, property,
                                         /*fallbackClassName=*/nullptr,
                                         propState.variableDependencies, {});
        }

        if (propState.originalValue) {
            RestoreOriginalValue(element, property, *propState.originalValue);
        }
    }
}

// Quantize a size to the nearest 0.5px so signatures and comparisons aren't
// thrown off by sub-pixel jitter.
long long QuantizeLayoutSize(double value) {
    if (value < 0 || std::isnan(value)) {
        return 0;
    }
    return static_cast<long long>(value * 2 + 0.5);
}

bool IsTaskbarTopLevelWindow(HWND hWnd) {
    WCHAR className[32];
    if (!GetClassName(hWnd, className, ARRAYSIZE(className))) {
        return false;
    }

    return _wcsicmp(className, L"Shell_TrayWnd") == 0 ||
           _wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0;
}

// The repeater item that holds the system tray. On some builds, the tray is an
// item of a repeater inside the taskbar frame. Null when the tray isn't inside
// the frame.
FrameworkElement SystemTrayItemInTaskbarFrame(
    FrameworkElement const& systemTrayFrame,
    FrameworkElement const& taskbarFrame) {
    try {
        FrameworkElement item{nullptr};
        DependencyObject child = systemTrayFrame;
        while (true) {
            auto parent = Media::VisualTreeHelper::GetParent(child);
            if (!parent) {
                return nullptr;
            }

            if (!item && parent.try_as<muxc::ItemsRepeater>()) {
                item = child.try_as<FrameworkElement>();
            }

            if (parent == taskbarFrame) {
                return item;
            }

            child = std::move(parent);
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        return nullptr;
    }
}

// The element that draws the background of the taskbar frame: the content of
// the root grid's BackgroundControl, which a style can move or resize apart
// from the frame.
FrameworkElement FindTaskbarFrameBackground(
    FrameworkElement const& taskbarFrame) {
    try {
        int count = Media::VisualTreeHelper::GetChildrenCount(taskbarFrame);
        for (int i = 0; i < count; i++) {
            auto rootGrid = Media::VisualTreeHelper::GetChild(taskbarFrame, i);
            int rootGridCount =
                Media::VisualTreeHelper::GetChildrenCount(rootGrid);
            for (int j = 0; j < rootGridCount; j++) {
                auto child = Media::VisualTreeHelper::GetChild(rootGrid, j)
                                 .try_as<FrameworkElement>();
                if (!child ||
                    winrt::get_class_name(child) !=
                        L"Taskbar.TaskbarBackground" ||
                    child.Name() != L"BackgroundControl") {
                    continue;
                }

                if (Media::VisualTreeHelper::GetChildrenCount(child) > 0) {
                    if (auto content =
                            Media::VisualTreeHelper::GetChild(child, 0)
                                .try_as<FrameworkElement>()) {
                        return content;
                    }
                }

                return child;
            }
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }

    return nullptr;
}

// Click-through taskbar: clip the top-level taskbar window to the TaskbarFrame
// and SystemTrayFrame rects so the empty areas become both invisible and
// click-through. When the tray is an item inside the frame, the frame's
// background and items take the place of the frame's rect, see below.
void UpdateClickThroughRegion(ClickThroughTaskbarState& state) {
    auto taskbarFrame = state.taskbarFrame.get();
    if (!taskbarFrame) {
        Wh_Log(L"No live TaskbarFrame");
        return;
    }

    XamlRoot xamlRoot = nullptr;
    try {
        xamlRoot = taskbarFrame.XamlRoot();
    } catch (...) {
        Wh_Log(L"Error %08X: %s", winrt::to_hresult(),
               winrt::to_message().c_str());
    }
    if (!xamlRoot) {
        Wh_Log(L"No XamlRoot for TaskbarFrame");
        return;
    }

    // Resolve the island native window lazily. A freshly created island reports
    // its root before its content/XamlRoot is ready, so the association can't
    // be made at island-add time; by the time the frames lay out it can.
    if (!state.islandHwnd) {
        state.islandHwnd = ResolveClickThroughIslandHwnd(xamlRoot);
    }
    if (!state.islandHwnd) {
        Wh_Log(L"Island window not resolved yet");
        return;
    }

    // XamlRoot.RasterizationScale reports a scale factor snapped to one of the
    // standard values, so with a custom display scaling level (e.g. 110%) it
    // doesn't match the DIP-to-pixel ratio the island is laid out with, and the
    // region comes out too small. The island window's DPI gives the actual
    // ratio; RasterizationScale is only a fallback.
    double rasterizationScale = xamlRoot.RasterizationScale();
    UINT islandDpi = GetDpiForWindow(state.islandHwnd);
    double scale = islandDpi ? islandDpi / 96.0 : rasterizationScale;
    if (scale <= 0) {
        Wh_Log(L"Invalid scale %f", scale);
        return;
    }

    auto content = xamlRoot.Content();
    if (!content) {
        Wh_Log(L"No XamlRoot content");
        return;
    }

    HWND topLevelWnd = GetAncestor(state.islandHwnd, GA_ROOT);
    if (!topLevelWnd || !IsTaskbarTopLevelWindow(topLevelWnd)) {
        Wh_Log(L"Island %08X is not under a taskbar window",
               (DWORD)(ULONG_PTR)state.islandHwnd);
        return;
    }

    // Bounds of a frame relative to the island root, in DIPs.
    auto frameRect = [&content](FrameworkElement const& frame)
        -> std::optional<winrt::Windows::Foundation::Rect> {
        if (!frame) {
            return std::nullopt;
        }
        auto rect = frame.TransformToVisual(content).TransformBounds(
            {0, 0, static_cast<float>(frame.ActualWidth()),
             static_cast<float>(frame.ActualHeight())});
        if (rect.Width <= 0 || rect.Height <= 0) {
            return std::nullopt;
        }
        return rect;
    };

    auto taskbarFrameRect = frameRect(taskbarFrame);
    if (!taskbarFrameRect) {
        // Without the taskbar frame there's nothing meaningful to keep, and an
        // empty region would hide the whole taskbar. Retry on the next pass.
        Wh_Log(L"TaskbarFrame not laid out yet");
        return;
    }

    auto systemTrayFrame = state.systemTrayFrame.get();
    auto systemTrayFrameRect = frameRect(systemTrayFrame);

    // With the tray inside the frame, the frame stays at the left edge and a
    // style moves a dock by its background and items, so those make up the
    // region. The tray item is left out, since the tray can be moved away from
    // it, and the tray's own rect is added below.
    std::vector<winrt::Windows::Foundation::Rect> contentRects;
    FrameworkElement systemTrayItem{nullptr};
    if (systemTrayFrame) {
        systemTrayItem =
            SystemTrayItemInTaskbarFrame(systemTrayFrame, taskbarFrame);
    }
    if (systemTrayItem) {
        try {
            if (auto rect =
                    frameRect(FindTaskbarFrameBackground(taskbarFrame))) {
                contentRects.push_back(*rect);
            }

            auto repeater = Media::VisualTreeHelper::GetParent(systemTrayItem);
            int count = Media::VisualTreeHelper::GetChildrenCount(repeater);
            for (int i = 0; i < count; i++) {
                auto item = Media::VisualTreeHelper::GetChild(repeater, i)
                                .try_as<FrameworkElement>();
                if (!item || item == systemTrayItem ||
                    item.Visibility() != Visibility::Visible) {
                    continue;
                }

                if (auto rect = frameRect(item)) {
                    contentRects.push_back(*rect);
                }
            }
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
            contentRects.clear();
        }
    }

    // LayoutUpdated is frequent; only re-apply when the result actually
    // changes.
    auto appendRect =
        [](std::vector<long long>& sig,
           std::optional<winrt::Windows::Foundation::Rect> const& rect) {
            if (rect) {
                sig.push_back(QuantizeLayoutSize(rect->X));
                sig.push_back(QuantizeLayoutSize(rect->Y));
                sig.push_back(QuantizeLayoutSize(rect->Width));
                sig.push_back(QuantizeLayoutSize(rect->Height));
            } else {
                sig.push_back(-1);
            }
        };

    std::vector<long long> signature;
    signature.push_back(reinterpret_cast<long long>(topLevelWnd));
    signature.push_back(QuantizeLayoutSize(scale * 100));
    appendRect(signature, taskbarFrameRect);
    appendRect(signature, systemTrayFrameRect);
    for (auto const& rect : contentRects) {
        appendRect(signature, rect);
    }

    RECT tlRect;
    if (!GetWindowRect(topLevelWnd, &tlRect)) {
        Wh_Log(L"GetWindowRect failed for %08X", (DWORD)(ULONG_PTR)topLevelWnd);
        return;
    }

    int tlWidth = tlRect.right - tlRect.left;
    int tlHeight = tlRect.bottom - tlRect.top;

    RECT currentRgnBox;
    bool hasRgn = GetWindowRgnBox(topLevelWnd, &currentRgnBox) != ERROR;
    auto appliedRgnBoxIt = g_clickThroughAppliedRgnBoxes.find(topLevelWnd);
    bool rgnIsOurs = hasRgn &&
                     appliedRgnBoxIt != g_clickThroughAppliedRgnBoxes.end() &&
                     EqualRect(&currentRgnBox, &appliedRgnBoxIt->second);

    // Explorer clips the taskbar window through the very same window region:
    // TaskbarController::UpdateHostWindowClip narrows it to the collapsed
    // extent while the tablet taskbar is folded, and that narrowed window is
    // what keeps the fold from being expanded by a pointer anywhere along the
    // taskbar. Our region can't stand in for it, since the frames stay laid out
    // at the expanded size (the fold is a composition transform), so replacing
    // it would widen the hover area rather than narrow it. Only take the window
    // over when nothing else is clipping it: no region, or the full-window one
    // Explorer sets when it isn't narrowing anything.
    if (hasRgn && !rgnIsOurs) {
        RECT fullRgnBox = {0, 0, tlWidth, tlHeight};
        if (!EqualRect(&currentRgnBox, &fullRgnBox)) {
            Wh_Log(L"Leaving the region of %08X to its owner",
                   (DWORD)(ULONG_PTR)topLevelWnd);
            return;
        }
    }

    // Skip the redundant SetWindowRgn (and the redraw it forces) only when the
    // desired region is unchanged AND the window still carries the region we
    // applied. Toggling auto-hide makes Explorer reset the taskbar window
    // region without any XAML layout change, so a matching signature alone
    // doesn't prove our region is still in effect.
    if (signature == state.lastRegionSignature && rgnIsOurs) {
        return;
    }

    // Convert DIP rects to physical pixels in top-level window coordinates. The
    // island client origin and the window rect are both physical/screen pixels,
    // so multiplying DIPs by the rasterization scale keeps everything
    // DPI-consistent.
    POINT islandOrigin = {0, 0};
    ClientToScreen(state.islandHwnd, &islandOrigin);

    auto toWindowRect =
        [&](winrt::Windows::Foundation::Rect const& dip) -> RECT {
        int left = (islandOrigin.x - tlRect.left) + std::lround(dip.X * scale);
        int top = (islandOrigin.y - tlRect.top) + std::lround(dip.Y * scale);
        int right = left + std::lround(dip.Width * scale);
        int bottom = top + std::lround(dip.Height * scale);
        return RECT{std::clamp(left, 0, tlWidth), std::clamp(top, 0, tlHeight),
                    std::clamp(right, 0, tlWidth),
                    std::clamp(bottom, 0, tlHeight)};
    };

    HRGN rgn = CreateRectRgn(0, 0, 0, 0);
    if (!rgn) {
        Wh_Log(L"CreateRectRgn failed");
        return;
    }

    auto addRect = [&](winrt::Windows::Foundation::Rect const& dip) {
        RECT rect = toWindowRect(dip);
        if (HRGN rectRgn =
                CreateRectRgn(rect.left, rect.top, rect.right, rect.bottom)) {
            CombineRgn(rgn, rgn, rectRgn, RGN_OR);
            DeleteObject(rectRgn);
        }
    };

    if (contentRects.empty()) {
        addRect(*taskbarFrameRect);
    }
    for (auto const& rect : contentRects) {
        addRect(rect);
    }
    if (systemTrayFrameRect) {
        addRect(*systemTrayFrameRect);
    }

    RECT rgnBox;
    if (GetRgnBox(rgn, &rgnBox) == NULLREGION) {
        // An empty region would hide the whole taskbar. Retry on the next pass.
        Wh_Log(L"Empty click-through region");
        DeleteObject(rgn);
        return;
    }

    Wh_Log(L"Applying region to %08X, dpi=%u, rasterization scale=%f",
           (DWORD)(ULONG_PTR)topLevelWnd, islandDpi, rasterizationScale);

    // SetWindowRgn takes ownership of the region on success. Record what was
    // applied only then, so a failed apply is retried on the next pass. The
    // call sends WM_WINDOWPOSCHANGED synchronously; the guard stops the
    // subclass from reentering and reapplying mid-call.
    g_applyingClickThroughRegion = true;
    BOOL applied = SetWindowRgn(topLevelWnd, rgn, TRUE);
    g_applyingClickThroughRegion = false;
    if (applied) {
        state.lastRegionSignature = std::move(signature);
        g_clickThroughAppliedRgnBoxes[topLevelWnd] = rgnBox;
    } else {
        Wh_Log(L"SetWindowRgn failed for %08X", (DWORD)(ULONG_PTR)topLevelWnd);
        DeleteObject(rgn);
    }
}

// Reapply the click-through clip for the taskbar window rooted at topLevelWnd.
// UpdateClickThroughRegion is a no-op when the clip is already correct, so this
// is cheap to call on every window move.
void ReapplyClickThroughForTopLevel(HWND topLevelWnd) {
    for (auto& entry : g_clickThroughTaskbarState) {
        if (entry.islandHwnd &&
            GetAncestor(entry.islandHwnd, GA_ROOT) == topLevelWnd) {
            UpdateClickThroughRegion(entry);
        }
    }
}

LRESULT CALLBACK ClickThroughTaskbarSubclassProc(HWND hWnd,
                                                 UINT uMsg,
                                                 WPARAM wParam,
                                                 LPARAM lParam,
                                                 DWORD_PTR) {
    switch (uMsg) {
        case WM_WINDOWPOSCHANGED: {
            // The taskbar moved or was shown - e.g. an auto-hidden taskbar
            // sliding into view, or auto-hide being toggled. Explorer resets
            // the window region across these transitions, so reapply the clip
            // now rather than waiting for the next XAML layout pass. Ignore the
            // notification our own SetWindowRgn raises, to avoid reentering the
            // region update.
            LRESULT result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            if (!g_applyingClickThroughRegion) {
                ReapplyClickThroughForTopLevel(hWnd);
            }
            return result;
        }

        case WM_NCDESTROY:
            g_clickThroughSubclassedWindows.erase(hWnd);
            g_clickThroughAppliedRgnBoxes.erase(hWnd);
            break;
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

// Subclass the taskbar's top-level window so the clip is reapplied as soon as
// the window moves or is shown (e.g. an auto-hidden taskbar sliding into view),
// which Explorer accompanies by resetting the window region. Idempotent; the
// top-level window is resolved from the island once it is known.
void EnsureClickThroughSubclass(ClickThroughTaskbarState& state) {
    if (!state.islandHwnd) {
        return;
    }

    HWND topLevelWnd = GetAncestor(state.islandHwnd, GA_ROOT);
    if (!topLevelWnd || !IsTaskbarTopLevelWindow(topLevelWnd)) {
        return;
    }

    if (g_clickThroughSubclassedWindows.contains(topLevelWnd)) {
        return;
    }

    if (WindhawkUtils::SetWindowSubclassFromAnyThread(
            topLevelWnd, ClickThroughTaskbarSubclassProc, 0)) {
        g_clickThroughSubclassedWindows.insert(topLevelWnd);
    }
}

void HandleClickThroughElement(FrameworkElement element) {
    auto className = winrt::get_class_name(element);

    bool isTaskbarFrame = className == L"Taskbar.TaskbarFrame";
    bool isSystemTrayFrame = className == L"SystemTray.SystemTrayFrame";
    if (!isTaskbarFrame && !isSystemTrayFrame) {
        return;
    }

    XamlRoot xamlRoot = nullptr;
    try {
        xamlRoot = element.XamlRoot();
    } catch (...) {
        Wh_Log(L"Error %08X: %s", winrt::to_hresult(),
               winrt::to_message().c_str());
    }
    if (!xamlRoot) {
        Wh_Log(L"No XamlRoot for %s", className.c_str());
        return;
    }

    auto* state = GetClickThroughState(xamlRoot);
    if (!state) {
        Wh_Log(L"No state for %s", className.c_str());
        return;
    }

    if (isTaskbarFrame) {
        state->taskbarFrame = element;
    } else {
        state->systemTrayFrame = element;
    }

    // Hook LayoutUpdated once per XamlRoot, on the taskbar frame (always
    // present; its layout passes also cover system tray changes in the same
    // tree).
    if (isTaskbarFrame && !state->layoutUpdatedRevoker) {
        auto weakXamlRoot = winrt::make_weak(xamlRoot);
        state->layoutUpdatedRevoker = element.LayoutUpdated(
            winrt::auto_revoke,
            [weakXamlRoot](winrt::Windows::Foundation::IInspectable const&,
                           winrt::Windows::Foundation::IInspectable const&) {
                auto strongXamlRoot = weakXamlRoot.get();
                if (!strongXamlRoot) {
                    return;
                }
                if (auto* state = GetClickThroughState(strongXamlRoot)) {
                    UpdateClickThroughRegion(*state);
                    EnsureClickThroughSubclass(*state);
                }
            });
    }

    UpdateClickThroughRegion(*state);
    EnsureClickThroughSubclass(*state);
}

// The XAML island root reports as a DesktopWindowXamlSource (not a
// FrameworkElement), so it bypasses ApplyCustomizations. Track it here so its
// native window can be matched to a taskbar's XamlRoot once the frames lay out
// (see ResolveClickThroughIslandHwnd). Resolving the HWND from the root is how
// UWPSpy handles system XAML islands.
void HandleClickThroughIslandRoot(
    winrt::Windows::Foundation::IInspectable const& inspectable) {
    if (!g_settings.clickThroughTaskbar) {
        return;
    }

    auto source = inspectable.try_as<wuxh::DesktopWindowXamlSource>();
    if (!source) {
        return;
    }

    HWND islandHwnd = nullptr;
    if (auto native = inspectable.try_as<IDesktopWindowXamlSourceNative>()) {
        native->get_WindowHandle(&islandHwnd);
    }
    if (!islandHwnd) {
        Wh_Log(L"Failed to get window handle for island root");
        return;
    }

    // Reap dead entries and replace any with this same window, then track the
    // island.
    g_clickThroughIslandRoots.remove_if(
        [&](ClickThroughIslandRoot const& entry) {
            return !entry.source.get() || entry.islandHwnd == islandHwnd;
        });
    try {
        auto weakSource = winrt::make_weak(source);
        auto& entry = g_clickThroughIslandRoots.emplace_back();
        entry.source = std::move(weakSource);
        entry.islandHwnd = islandHwnd;
    } catch (...) {
        Wh_Log(L"Error %08X: %s", winrt::to_hresult(),
               winrt::to_message().c_str());
    }
}

// Remove the click-through regions applied by the mod from the taskbar windows
// on the current thread, restoring the normal rectangular windows. A region
// other than the one recorded as applied is Explorer's own clip (see
// UpdateClickThroughRegion) and is left in place.
void ClearClickThroughRegions() {
    for (const auto& [topLevelWnd, appliedRgnBox] :
         g_clickThroughAppliedRgnBoxes) {
        // Stale if the window was destroyed with no subclass attached to drop
        // the record; the handle may have been reused since.
        if (!IsTaskbarTopLevelWindow(topLevelWnd)) {
            continue;
        }

        RECT currentRgnBox;
        if (GetWindowRgnBox(topLevelWnd, &currentRgnBox) == ERROR ||
            !EqualRect(&currentRgnBox, &appliedRgnBox)) {
            continue;
        }

        SetWindowRgn(topLevelWnd, nullptr, TRUE);
    }
    ResetThreadLocal(g_clickThroughAppliedRgnBoxes);
}

// Explorer never erases the taskbar window: Shell_TrayWnd,
// Shell_SecondaryTrayWnd and their legacy children all use a NULL class brush,
// and nothing paints into them, so whatever DWM leaves in the window's
// redirection surface stays there for the window's lifetime. The surface is
// normally all zeros, which composites as fully transparent, but a
// reallocation - a mode or display change, a fullscreen transition - can leave
// opaque white in it. An opaque taskbar background hides that, a see-through
// style doesn't, and it shows as white boxes behind the taskbar.
//
// Filling the window black puts the surface back to zeros: GDI leaves the
// alpha channel at zero, so the fill composites as transparent rather than as
// an opaque black bar. Invalidating instead does nothing, since the NULL brush
// means the erase draws nothing over the leftovers. The DC must come from
// GetDCEx without DCX_CLIPCHILDREN, or the fill is clipped away entirely - the
// XAML island covers the whole window, and the leftovers sit underneath it.
void ResetTaskbarWindowSurface(HWND hWnd) {
    RECT rect;
    if (!GetWindowRect(hWnd, &rect)) {
        return;
    }

    HDC hdc = GetDCEx(hWnd, nullptr, DCX_WINDOW | DCX_CACHE);
    if (!hdc) {
        Wh_Log(L"GetDCEx failed for %08X", (DWORD)(ULONG_PTR)hWnd);
        return;
    }

    RECT fillRect = {0, 0, rect.right - rect.left, rect.bottom - rect.top};
    FillRect(hdc, &fillRect, (HBRUSH)GetStockObject(BLACK_BRUSH));

    ReleaseDC(hWnd, hdc);
}

thread_local std::unordered_set<HWND> g_taskbarSurfaceSubclassedWindows;

// A reallocation invalidates the window, so the fill rides the paint which
// follows it. The fill can't be left to that paint: every DC it hands out is
// clipped to what the child windows leave uncovered, and the XAML island
// leaves nothing.
LRESULT CALLBACK TaskbarSurfaceSubclassProc(HWND hWnd,
                                            UINT uMsg,
                                            WPARAM wParam,
                                            LPARAM lParam,
                                            DWORD_PTR) {
    switch (uMsg) {
        case WM_PAINT:
            ResetTaskbarWindowSurface(hWnd);
            break;

        case WM_NCDESTROY:
            g_taskbarSurfaceSubclassedWindows.erase(hWnd);
            break;
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

// Idempotent, so a window reached both by creation and by the sweep below is
// only subclassed once.
void EnsureTaskbarSurfaceSubclass(HWND hWnd) {
    if (g_taskbarSurfaceSubclassedWindows.contains(hWnd)) {
        return;
    }

    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(
            hWnd, TaskbarSurfaceSubclassProc, 0)) {
        return;
    }

    g_taskbarSurfaceSubclassedWindows.insert(hWnd);

    // Leftovers already in the surface don't invalidate the window, so no
    // paint would come to fill on.
    ResetTaskbarWindowSurface(hWnd);
}

// Covers the taskbars which already exist when the mod is enabled. Later ones
// are subclassed as they are created.
void EnsureTaskbarSurfaceSubclasses() {
    EnumThreadWindows(
        GetCurrentThreadId(),
        [](HWND hWnd, LPARAM) -> BOOL {
            if (IsTaskbarTopLevelWindow(hWnd)) {
                EnsureTaskbarSurfaceSubclass(hWnd);
            }

            return TRUE;
        },
        0);
}

// Item elements sitting in a recycle pool, consumed by the matching
// ElementPrepared. A freshly created element is prepared without ever having
// been in one, and its Add mutation already applied the styles, so re-matching
// it would restore and re-push every value for nothing.
thread_local std::unordered_set<ElementId> g_recycledElements;

// The item each element was last matched against, which lets a reuse for that
// same item be left alone. A layout can realize elements during measure only to
// ask for their size and recycle them again during arrange, so an element is
// cleared and handed straight back for the same item on every layout pass.
// Re-matching there sets dependency properties from inside the pass, which
// dirties layout and schedules another one, and layout never settles: XAML
// gives up after enough passes and fails the process with a layout cycle.
//
// A boxed value is recorded by value, since a source can box it anew on every
// read. Anything else is recorded by a weak reference, so that a destroyed item
// can't be mistaken for a successor at the same address, which would leave an
// element wearing the styles matched for its predecessor.
using RepeaterItem =
    std::variant<winrt::weak_ref<wf::IInspectable>, UnboxedPropertyValue>;

thread_local std::unordered_map<ElementId, RepeaterItem> g_elementMatchedItems;

struct VirtualizingRepeaterState {
    muxc::ItemsRepeater::ElementClearing_revoker elementClearingRevoker;
    muxc::ItemsRepeater::ElementPrepared_revoker elementPreparedRevoker;
};

thread_local std::unordered_map<ElementId, VirtualizingRepeaterState>
    g_virtualizingRepeaters;

// The id of an element which was reached some other way, e.g. by walking the
// visual tree. None for an element the mutation callbacks never reported, which
// leaves callers to skip it rather than key it by something made up.
ElementId ElementIdFromElement(FrameworkElement const& element) {
    if (!element) {
        return ElementId::None;
    }

    try {
        auto it = g_elementIds.find(HandleFromInspectable(element));
        if (it == g_elementIds.end() ||
            !ElementIdEntryNames(it->second, element)) {
            return ElementId::None;
        }

        return it->second.id;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        return ElementId::None;
    }
}

// Tear down and re-match every element of a subtree. The whole subtree is
// revisited rather than only its root, since a rule can match a descendant
// through a condition on an ancestor, and descendants of a reused element get
// no mutation of their own.
void ReapplyCustomizationsForSubtree(FrameworkElement element) {
    // Caught per element, both because these run from a layout pass the caller
    // can't fail, and so that one element's failure doesn't skip the rest of
    // the subtree.
    try {
        if (auto elementId = ElementIdFromElement(element);
            elementId != ElementId::None) {
            CleanupCustomizations(elementId);
            auto className = winrt::get_class_name(element);
            ApplyCustomizations(elementId, element, className.c_str());
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }

    // Snapshotted because applying a style runs arbitrary XAML work which can
    // change the children collection mid-walk.
    std::vector<FrameworkElement> children;
    try {
        int count = Media::VisualTreeHelper::GetChildrenCount(element);
        for (int i = 0; i < count; i++) {
            if (auto child = Media::VisualTreeHelper::GetChild(element, i)
                                 .try_as<FrameworkElement>()) {
                children.push_back(std::move(child));
            }
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        return;
    }

    for (const auto& child : children) {
        ReapplyCustomizationsForSubtree(child);
    }
}

// The item a repeater realized an element for, nullopt when there is no such
// item or it is neither a boxed value nor supports a weak reference.
std::optional<RepeaterItem> RepeaterItemAt(muxc::ItemsRepeater const& repeater,
                                           int index) {
    try {
        auto itemsSourceView = repeater.ItemsSourceView();
        if (!itemsSourceView || index < 0 || index >= itemsSourceView.Count()) {
            return std::nullopt;
        }

        auto item = itemsSourceView.GetAt(index);
        if (auto value = TryUnboxPropertyValue(item)) {
            return RepeaterItem{std::move(*value)};
        }

        if (auto weakItem = TryMakeWeak(item)) {
            return RepeaterItem{std::move(weakItem)};
        }

        return std::nullopt;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        return std::nullopt;
    }
}

// Never true for a destroyed item.
bool SameRepeaterItem(RepeaterItem const& a, RepeaterItem const& b) {
    using WeakItem = winrt::weak_ref<wf::IInspectable>;
    if (auto* weakA = std::get_if<WeakItem>(&a)) {
        auto* weakB = std::get_if<WeakItem>(&b);
        auto strongA = weakA->get();
        return weakB && strongA && strongA == weakB->get();
    }

    auto* valueB = std::get_if<UnboxedPropertyValue>(&b);
    return valueB && std::get<UnboxedPropertyValue>(a) == *valueB;
}

// Whether the element is in an item element a repeater holds without having it
// realized, i.e. one sitting in its recycle pool.
bool IsInRecycledRepeaterItem(FrameworkElement element) {
    try {
        DependencyObject child = element;
        while (child) {
            auto parent = Media::VisualTreeHelper::GetParent(child);
            if (auto repeater = parent.try_as<muxc::ItemsRepeater>()) {
                if (repeater.GetElementIndex(child.as<UIElement>()) < 0) {
                    return true;
                }
            }

            child = std::move(parent);
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }

    return false;
}

thread_local bool g_recycledItemCapturesRefreshQueued;
thread_local winrt::Windows::System::DispatcherQueueTimer
    g_recycledItemCapturesRefreshTimer{nullptr};
thread_local winrt::Windows::System::DispatcherQueueTimer::Tick_revoker
    g_recycledItemCapturesRefreshTimerTickRevoker;

// The captures of an element in a recycled repeater item are withdrawn, as if
// the item was removed: the recycle pool keeps the item in the tree, out of
// sight, and its captures would keep publishing the values they last saw. This
// runs once layout is done rather than on each clear and prepare, since a
// layout can clear an element and hand it straight back within a pass, and
// flipping the captures there would restyle their consumers on every pass.
void RefreshRecycledItemCaptures() {
    g_recycledItemCapturesRefreshQueued = false;

    // Propagating runs arbitrary XAML work, which can re-enter and reap.
    StyleVariableStatePin statePin;

    for (const auto& entry : g_styleVariableState) {
        auto& state = *entry;
        std::vector<ElementId> owners(state.withdrawnCaptureOwners.begin(),
                                      state.withdrawnCaptureOwners.end());
        for (const auto& [varName, captures] : state.variables) {
            for (const auto& capture : captures) {
                owners.push_back(capture.elementId);
            }
        }

        std::sort(owners.begin(), owners.end());
        owners.erase(std::unique(owners.begin(), owners.end()), owners.end());

        std::vector<std::wstring> changedVarNames;
        for (ElementId owner : owners) {
            auto it = g_elementsCustomizationState.find(owner);
            if (it == g_elementsCustomizationState.end()) {
                continue;
            }

            auto& elementState = it->second;
            auto element = elementState.element;

            bool withdrawn = state.withdrawnCaptureOwners.contains(owner);
            if (IsInRecycledRepeaterItem(element) == withdrawn) {
                continue;
            }

            std::vector<std::wstring> varNames;
            if (withdrawn) {
                Wh_Log(L"Republishing captures of %llu",
                       static_cast<uint64_t>(owner));
                varNames = RepublishCapturesForElement(&state, owner, element,
                                                       elementState);
                state.withdrawnCaptureOwners.erase(owner);
            } else {
                Wh_Log(L"Withdrawing captures of %llu",
                       static_cast<uint64_t>(owner));
                varNames =
                    WithdrawCapturesForElement(&state, owner, elementState);
                state.withdrawnCaptureOwners.insert(owner);
            }

            changedVarNames.insert(changedVarNames.end(), varNames.begin(),
                                   varNames.end());
        }

        std::sort(changedVarNames.begin(), changedVarNames.end());
        changedVarNames.erase(
            std::unique(changedVarNames.begin(), changedVarNames.end()),
            changedVarNames.end());

        for (const auto& varName : changedVarNames) {
            PropagateStyleVariableChange(&state, varName, std::nullopt);
        }
    }
}

// Armed from inside a layout pass, and the timer carries the refresh out of it.
void QueueRecycledItemCapturesRefresh() {
    if (g_recycledItemCapturesRefreshQueued) {
        return;
    }

    if (std::none_of(g_styleVariableState.begin(), g_styleVariableState.end(),
                     [](const std::shared_ptr<StyleVariableState>& state) {
                         return !state->variables.empty() ||
                                !state->withdrawnCaptureOwners.empty();
                     })) {
        return;
    }

    try {
        if (!g_recycledItemCapturesRefreshTimer) {
            auto dispatcherQueue =
                winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
            if (!dispatcherQueue) {
                Wh_Log(L"No dispatcher queue, recycled item captures stay");
                return;
            }

            g_recycledItemCapturesRefreshTimer = dispatcherQueue.CreateTimer();
            g_recycledItemCapturesRefreshTimer.IsRepeating(false);
            g_recycledItemCapturesRefreshTimer.Interval(
                std::chrono::milliseconds{1});
            g_recycledItemCapturesRefreshTimerTickRevoker =
                g_recycledItemCapturesRefreshTimer.Tick(
                    winrt::auto_revoke,
                    [](winrt::Windows::System::DispatcherQueueTimer const&,
                       winrt::Windows::Foundation::IInspectable const&) {
                        RefreshRecycledItemCaptures();
                    });
        }

        g_recycledItemCapturesRefreshTimer.Start();
        g_recycledItemCapturesRefreshQueued = true;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }
}

void StopRecycledItemCapturesRefresh() {
    if (g_recycledItemCapturesRefreshTimer) {
        try {
            g_recycledItemCapturesRefreshTimer.Stop();
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }
    }

    g_recycledItemCapturesRefreshTimerTickRevoker.revoke();
    g_recycledItemCapturesRefreshTimer = nullptr;
    g_recycledItemCapturesRefreshQueued = false;
}

// A virtualizing container recycles its item elements instead of destroying
// them: the recycle pool keeps the element parented, out of sight, so XAML
// diagnostics reports no Remove/Add mutation and the styles matched for the
// previous item would stay on the element once it's reused for another one.
// Treat a cleared element as removed and a prepared one as newly added.
void HandleVirtualizingRepeater(ElementId elementId, FrameworkElement element) {
    auto repeater = element.try_as<muxc::ItemsRepeater>();
    if (!repeater || g_virtualizingRepeaters.contains(elementId)) {
        return;
    }

    Wh_Log(L"Tracking recycling of %s", winrt::get_class_name(element).c_str());

    auto& state = g_virtualizingRepeaters[elementId];

    state.elementClearingRevoker = repeater.ElementClearing(
        winrt::auto_revoke,
        [](muxc::ItemsRepeater const&,
           muxc::ItemsRepeaterElementClearingEventArgs const& args) {
            // Ahead of the early returns: the item's descendants can hold
            // captures even when the item itself has no id.
            QueueRecycledItemCapturesRefresh();

            auto element = args.Element().try_as<FrameworkElement>();
            if (!element) {
                return;
            }

            auto elementId = ElementIdFromElement(element);
            if (elementId == ElementId::None) {
                return;
            }

            Wh_Log(L"Element cleared: %llu", static_cast<uint64_t>(elementId));

            // Nothing is restored here. Whether the styles still apply depends
            // on the item the element is handed back for, which only the
            // matching ElementPrepared knows, and until then they sit on an
            // element the recycle pool keeps out of sight.
            g_recycledElements.insert(elementId);
        });

    state.elementPreparedRevoker = repeater.ElementPrepared(
        winrt::auto_revoke,
        [](muxc::ItemsRepeater const& sender,
           muxc::ItemsRepeaterElementPreparedEventArgs const& args) {
            QueueRecycledItemCapturesRefresh();

            auto element = args.Element().try_as<FrameworkElement>();
            if (!element) {
                return;
            }

            auto elementId = ElementIdFromElement(element);
            if (elementId == ElementId::None) {
                return;
            }

            auto item = RepeaterItemAt(sender, args.Index());

            // Held across the walk below, so that an item which no weak
            // reference can get back, such as one a source wraps anew on every
            // read, is never recorded: such an entry could match nothing.
            wf::IInspectable strongItem;
            if (item) {
                if (auto* weakItem =
                        std::get_if<winrt::weak_ref<wf::IInspectable>>(
                            &*item)) {
                    strongItem = weakItem->get();
                    if (!strongItem) {
                        item.reset();
                    }
                }
            }

            if (!g_recycledElements.erase(elementId)) {
                // Freshly created, so the styles its Add mutation applied are
                // the ones for this item, and only the item is recorded.
                if (item) {
                    g_elementMatchedItems[elementId] = std::move(*item);
                }
                return;
            }

            if (item) {
                auto it = g_elementMatchedItems.find(elementId);
                if (it != g_elementMatchedItems.end() &&
                    SameRepeaterItem(it->second, *item)) {
                    Wh_Log(L"Element reused for the same item: %llu",
                           static_cast<uint64_t>(elementId));
                    return;
                }
            }

            Wh_Log(L"Element reused: %llu", static_cast<uint64_t>(elementId));

            ReapplyCustomizationsForSubtree(element);

            // After the walk, which erases the entry as part of the teardown.
            if (item) {
                g_elementMatchedItems[elementId] = std::move(*item);
            }
        });
}

// An element can be in a recycle pool with no clear ever seen for it, as when
// the diagnostics attach to a live tree, and its next prepare is a reuse all
// the same. A freshly created element isn't taken for one: a repeater gives it
// its index ahead of adding it.
void MarkIfInRecyclePool(ElementId elementId, FrameworkElement element) {
    try {
        auto repeater = Media::VisualTreeHelper::GetParent(element)
                            .try_as<muxc::ItemsRepeater>();
        if (repeater && repeater.GetElementIndex(element) < 0) {
            g_recycledElements.insert(elementId);
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }
}

void MergeResourceVariables();
void EnsureResourceVariablesMerged();

// BEGIN PANEL ISLANDS LOCAL ADAPTIVE IMPLEMENTATION.
// Only the color math is derived from Top Taskbar Bleed (Deen-0x, GPL-3.0).
// Host discovery, lifetime and integration use this module's single Styler XAML
// observer. No additional taskbar private-ABI calls, hooks or external overlay.
namespace PanelIslandsAdaptive {
namespace controls = winrt::Windows::UI::Xaml::Controls;
namespace media = winrt::Windows::UI::Xaml::Media;
namespace ui = winrt::Windows::UI;
using winrt::Windows::Foundation::IInspectable;
using winrt::Windows::Foundation::Point;

// Panel Islands 0.2.1: window-targeted lower-edge palette, bounded session
// cache, and coalesced WinEvent updates. No new cross-process injection.
struct Rgb {
    int r{}, g{}, b{};
    bool operator==(const Rgb&) const = default;
};
using Palette = std::array<Rgb, 4>;
constexpr Palette kNeutral = {
    {{30, 30, 34}, {32, 32, 36}, {33, 33, 37}, {30, 30, 34}}};
constexpr ULONGLONG kTransitionMs = 120;
struct Options {
    bool adaptive = true, desktopGray = false, optionalLeft = true,
         hover = false;
    int desktopOpacity = 55, gradientOpacity = 95, islandOpacity = 68,
        roundness = 90, refreshSeconds = 45, extensionCap = 200;
    bool HasSurface() const { return adaptive || desktopGray; }
};
Options NormalizeOptions(Options o) {
    o.desktopOpacity = std::clamp(o.desktopOpacity, 20, 80);
    o.gradientOpacity = std::clamp(o.gradientOpacity, 70, 100);
    o.islandOpacity = std::clamp(o.islandOpacity, 35, 90);
    o.roundness = std::clamp(o.roundness, 25, 100);
    o.refreshSeconds = std::clamp(o.refreshSeconds, 30, 120);
    o.extensionCap = std::clamp(o.extensionCap, 0, 200);
    return o;
}
std::mutex optionsMutex;
Options loadedOptions;
std::atomic<ULONGLONG> paletteRefreshMs{45000};
Options CurrentOptions() {
    std::lock_guard lock(optionsMutex);
    return loadedOptions;
}
ULONGLONG RefreshMs() {
    return paletteRefreshMs.load(std::memory_order_relaxed);
}
void ApplyOptions(Options options) {
    options = NormalizeOptions(options);
    std::lock_guard lock(optionsMutex);
    loadedOptions = options;
    paletteRefreshMs.store(
        static_cast<ULONGLONG>(options.refreshSeconds) * 1000,
        std::memory_order_relaxed);
}
void ReadOptions() {
    Options o;
    o.adaptive = Wh_GetIntSetting(L"AdaptiveGradient") != 0;
    string_setting_unique_ptr desktop(
        Wh_GetStringSetting(L"DesktopAppearance"));
    o.desktopGray = desktop && std::wstring_view(desktop.get()) == L"gray";
    auto number = [](PCWSTR key, int fallback) {
        int v = Wh_GetIntSetting(key);
        return v ? v : fallback;
    };
    o.desktopOpacity = number(L"DesktopOpacity", 55);
    o.gradientOpacity = number(L"GradientOpacity", 95);
    o.islandOpacity = number(L"IslandOpacity", 68);
    o.roundness = number(L"CornerRoundness", 90);
    o.refreshSeconds = number(L"RefreshInterval", 45);
    o.optionalLeft = Wh_GetIntSetting(L"ShowOptionalLeftIslands") != 0;
    o.extensionCap = Wh_GetIntSetting(L"TrayExtraDip");
    o.hover = Wh_GetIntSetting(L"HoverScale") != 0;
    ApplyOptions(o);
}
constexpr Palette kDesktopGray = {
    {{55, 55, 61}, {55, 55, 61}, {55, 55, 61}, {55, 55, 61}}};
constexpr ULONGLONG kEventDelayMs = 80, kHealthMs = 10000,
                    kTransitionStepMs = 60;
constexpr size_t kCacheLimit = 64;

// Favor the dominant local color cluster (flat app surface versus tiny text,
// controls or the cursor), then retain near-black/mid-tone app colors and
// gently dim very bright surfaces rather than turning every app graphite.
Rgb MedianAndTone(const std::array<Rgb, 9>& values, size_t n) {
    if (!n)
        return kNeutral[0];
    n = std::min<size_t>(n, values.size());
    size_t best = 0, bestCount = 0;
    auto dist = [](Rgb a, Rgb b) {
        return std::max(
            {std::abs(a.r - b.r), std::abs(a.g - b.g), std::abs(a.b - b.b)});
    };
    for (size_t i = 0; i < n; i++) {
        size_t support = 0;
        for (size_t j = 0; j < n; j++)
            if (dist(values[i], values[j]) <= 16)
                ++support;
        if (support > bestCount) {
            best = i;
            bestCount = support;
        }
    }
    const bool clustered = bestCount >= 3 && bestCount * 2 >= n;
    auto med = [&](auto channel) {
        std::array<int, 9> a{};
        size_t count = 0;
        for (size_t i = 0; i < n; i++)
            if (!clustered || dist(values[best], values[i]) <= 16)
                a[count++] = channel(values[i]);
        std::sort(a.begin(), a.begin() + count);
        return a[count / 2];
    };
    const double r = med([](Rgb c) { return c.r; }),
                 g = med([](Rgb c) { return c.g; }),
                 b = med([](Rgb c) { return c.b; });
    const double y = .2126 * r + .7152 * g + .0722 * b;
    const double l =
        std::clamp(y <= 80 ? 3. + .92 * y : 76.6 + .55 * (y - 80.), 10., 170.);
    const double sat = y > 130 ? .52 : .78;
    auto ch = [&](double v) {
        return (int)std::round(std::clamp(l + (v - y) * sat, 9., 190.));
    };
    return {ch(r), ch(g), ch(b)};
}
Palette Blend(const Palette& a, const Palette& b, double t) {
    t = std::clamp(t, 0., 1.);
    t = t * t * (3 - 2 * t);
    Palette out{};
    auto ch = [&](int x, int y) { return (int)std::round(x + (y - x) * t); };
    for (size_t i = 0; i < 4; i++)
        out[i] = {ch(a[i].r, b[i].r), ch(a[i].g, b[i].g), ch(a[i].b, b[i].b)};
    return out;
}
int Delta(const Palette& a, const Palette& b) {
    int d = 0;
    for (size_t i = 0; i < 4; i++)
        d = std::max({d, std::abs(a[i].r - b[i].r), std::abs(a[i].g - b[i].g),
                      std::abs(a[i].b - b[i].b)});
    return d;
}

bool FrameBounds(HWND hwnd, RECT& rect) {
    return SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS,
                                           &rect, sizeof(rect))) ||
           GetWindowRect(hwnd, &rect);
}
bool TaskbarClass(HWND hwnd) {
    WCHAR name[64]{};
    return GetClassNameW(hwnd, name, ARRAYSIZE(name)) &&
           (wcscmp(name, L"Shell_TrayWnd") == 0 ||
            wcscmp(name, L"Shell_SecondaryTrayWnd") == 0);
}
// Responsive native-island geometry. Pure DIP math is independent of monitor
// DPI and of the adaptive RGB setting; no native button is moved by this code.
struct IslandRect {
    double l{}, t{}, r{}, b{};
    double Width() const { return r - l; }
    double Height() const { return b - t; }
    bool Valid() const {
        return std::isfinite(l) && std::isfinite(t) && std::isfinite(r) &&
               std::isfinite(b) && Width() > 2 && Height() > 2;
    }
};
bool NearRect(const IslandRect& a, const IslandRect& b, double delta = .75) {
    return std::max({std::abs(a.l - b.l), std::abs(a.t - b.t),
                     std::abs(a.r - b.r), std::abs(a.b - b.b)}) <= delta;
}
bool OverlapsWithGap(const IslandRect& a, const IslandRect& b, double gap = 4) {
    return a.l < b.r + gap && a.r > b.l - gap && a.t < b.b && a.b > b.t;
}
double SharedIslandRadius(const IslandRect& center,
                          const IslandRect& tray,
                          int roundness = 90) {
    const double ch = center.Valid() ? center.Height() : 44,
                 th = tray.Valid() ? tray.Height() : 44;
    const double cw = center.Valid() ? center.Width() : 80,
                 tw = tray.Valid() ? tray.Width() : 80;
    const double factor = std::clamp(roundness, 25, 100) / 200.;
    return std::max(
        1., std::min({40., ch * factor, th * factor, cw / 2., tw / 2.}));
}
int DesiredTrayExtra(const IslandRect& center,
                     const IslandRect& tray,
                     double appliedExtra,
                     const IslandRect& widget,
                     int cap,
                     double rootWidth) {
    if (!center.Valid() || !tray.Valid() || !widget.Valid() ||
        !std::isfinite(appliedExtra) || cap <= 0)
        return 0;
    // Existing margin/padding compensation keeps the native first glyph
    // unchanged. Remove the actually-applied extension from the measured
    // backing position before measuring the next extension (no feedback).
    const double baseLeft = tray.l + std::clamp(appliedExtra, 0., 200.);
    if (widget.l < 0 || widget.r > rootWidth + 2 || widget.r < baseLeft - 32 ||
        widget.r > baseLeft + 12 || widget.l >= baseLeft - 4)
        return 0;
    if (widget.Height() < tray.Height() * .5 ||
        widget.Height() > tray.Height() * 1.5)
        return 0;
    const int needed = (int)std::ceil(baseLeft - widget.l + 4.);
    const int available = (int)std::floor(baseLeft - center.r - 8.);
    // Never pretend to cover a widget partially or swallow the app island.
    if (needed <= 0 || needed > std::clamp(cap, 0, 200) || needed > available)
        return 0;
    return needed;
}
struct OptionalBounds {
    IslandRect rect;
    bool nativeAugmented = false;
};
std::vector<IslandRect> SeparateOptionalGroups(
    std::vector<OptionalBounds> candidates,
    const IslandRect& center,
    const IslandRect& tray,
    double rootWidth,
    double rootHeight) {
    std::vector<IslandRect> out;
    if (!center.Valid() || rootWidth < 200 || rootHeight < 12)
        return out;
    for (auto& candidate : candidates) {
        auto r = candidate.rect;
        if (!r.Valid() || r.Width() < 8 || r.Height() < 8 || r.l < -1 ||
            r.r > rootWidth + 1 || r.t < -1 || r.b > rootHeight + 1)
            continue;
        // Only actual independently positioned native widgets/experience
        // groups qualify. A generic native button within the app strip, tray,
        // or another island never gets decorative backing.
        if (OverlapsWithGap(r, center) ||
            (tray.Valid() && OverlapsWithGap(r, tray)))
            continue;
        if (!candidate.nativeAugmented && r.r > center.l - 4.)
            continue;
        IslandRect expanded{std::max(2., r.l - 3.),
                            std::max(1., std::min(r.t, center.t)),
                            std::min(rootWidth - 2., r.r + 3.),
                            std::min(rootHeight - 2., std::max(r.b, center.b))};
        if (!expanded.Valid() || OverlapsWithGap(expanded, center, 2.) ||
            (tray.Valid() && OverlapsWithGap(expanded, tray, 2.))) {
            expanded = {std::max(1., r.l), std::max(1., r.t),
                        std::min(rootWidth - 1., r.r),
                        std::min(rootHeight - 1., r.b)};
            if (!expanded.Valid() || OverlapsWithGap(expanded, center, 1.) ||
                (tray.Valid() && OverlapsWithGap(expanded, tray, 1.)))
                continue;
        }
        out.push_back(expanded);
    }
    std::sort(out.begin(), out.end(), [](auto a, auto b) { return a.l < b.l; });
    std::vector<IslandRect> merged;
    for (auto r : out) {
        if (!merged.empty() && r.l <= merged.back().r + 4.) {
            auto combined = IslandRect{
                std::min(merged.back().l, r.l), std::min(merged.back().t, r.t),
                std::max(merged.back().r, r.r), std::max(merged.back().b, r.b)};
            if (!OverlapsWithGap(combined, center, 1.) &&
                (!tray.Valid() || !OverlapsWithGap(combined, tray, 1.)))
                merged.back() = combined;
            else if (!OverlapsWithGap(r, merged.back(), 0.))
                merged.push_back(r);
        } else
            merged.push_back(r);
    }
    return merged;
}
// DIP-aware geometry reads only. Never leave the XAML UI thread in another
// awareness context; no XAML calls are made inside this scoped Win32 helper.
struct PhysicalDpiScope {
    DPI_AWARENESS_CONTEXT previous{};
    PhysicalDpiScope() {
        previous = SetThreadDpiAwarenessContext(
            DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    }
    ~PhysicalDpiScope() {
        if (previous)
            SetThreadDpiAwarenessContext(previous);
    }
    PhysicalDpiScope(const PhysicalDpiScope&) = delete;
    PhysicalDpiScope& operator=(const PhysicalDpiScope&) = delete;
};
bool PhysicalRect(HWND h, RECT& rect) {
    PhysicalDpiScope scope;
    return GetWindowRect(h, &rect) != 0;
}
bool PhysicalMonitorInfo(HMONITOR monitor, MONITORINFO& info) {
    PhysicalDpiScope scope;
    return GetMonitorInfoW(monitor, &info) != 0;
}
bool ExactBatteryClass(HWND h) {
    WCHAR name[96]{};
    return GetClassNameW(h, name, ARRAYSIZE(name)) &&
           !wcscmp(name, L"WirelessBatteryWidget");
}
bool KnownBatteryProcess(HWND h) {
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    if (!pid)
        return false;
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process)
        return false;
    WCHAR path[1024]{};
    DWORD n = ARRAYSIZE(path);
    bool ok = QueryFullProcessImageNameW(process, 0, path, &n) != 0;
    CloseHandle(process);
    const WCHAR* name = wcsrchr(path, L'\\');
    name = name ? name + 1 : path;
    const bool match = ok && !_wcsicmp(name, L"BatteryHub.exe");
    SecureZeroMemory(path, sizeof(path));
    return match;
}
struct WidgetGeometry {
    HWND hwnd{};
    IslandRect rect;
};
std::optional<WidgetGeometry> FindBatteryWidget(HWND bar,
                                                double scale,
                                                double rootWidth,
                                                double rootHeight) {
    if (!bar || scale <= 0 || !TaskbarClass(bar))
        return std::nullopt;
    PhysicalDpiScope scope;
    RECT barRect{};
    if (!GetWindowRect(bar, &barRect) || barRect.right - barRect.left < 200 ||
        barRect.bottom - barRect.top < 12)
        return std::nullopt;
    struct Search {
        HWND bar;
        RECT barRect;
        double scale, width, height;
        std::vector<WidgetGeometry> matches;
    };
    Search ctx{bar, barRect, scale, rootWidth, rootHeight, {}};
    auto inspect = [](HWND h, LPARAM param) -> BOOL {
        auto& c = *reinterpret_cast<Search*>(param);
        if (!ExactBatteryClass(h) || !IsWindowVisible(h) ||
            !KnownBatteryProcess(h))
            return TRUE;
        // BatteryHub embeds the real control as a native descendant of
        // Shell_TrayWnd. Other or unrelated windows are not guessed.
        if (!IsChild(c.bar, h))
            return TRUE;
        RECT r{};
        if (!GetWindowRect(h, &r))
            return TRUE;
        IslandRect dip{(r.left - c.barRect.left) / c.scale,
                       (r.top - c.barRect.top) / c.scale,
                       (r.right - c.barRect.left) / c.scale,
                       (r.bottom - c.barRect.top) / c.scale};
        if (!dip.Valid() || dip.Width() < 20 || dip.Width() > 220 ||
            dip.Height() < c.height * .5 || dip.Height() > c.height * 1.2 ||
            dip.l < 0 || dip.r > c.width + 2 || dip.t < -2 ||
            dip.b > c.height + 2)
            return TRUE;
        c.matches.push_back({h, dip});
        return TRUE;
    };
    EnumChildWindows(bar, inspect, reinterpret_cast<LPARAM>(&ctx));
    if (ctx.matches.size() != 1)
        return std::nullopt;
    return ctx.matches.front();
}

bool VisibleTopLevel(HWND h) {
    if (!h || !IsWindow(h) || !IsWindowVisible(h) || IsIconic(h) ||
        GetAncestor(h, GA_ROOT) != h)
        return false;
    DWORD cloaked = 0;
    return !(SUCCEEDED(DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloaked,
                                             sizeof(cloaked))) &&
             cloaked);
}
// Only an executable basename is used to recognize a known shell host. No
// titles, accessibility text, images, or process command lines are read.
bool ShellProcess(HWND hwnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    HANDLE handle = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!handle)
        return false;
    WCHAR path[1024]{};
    DWORD size = ARRAYSIZE(path);
    BOOL ok = QueryFullProcessImageNameW(handle, 0, path, &size);
    CloseHandle(handle);
    if (!ok)
        return false;
    const WCHAR* base = wcsrchr(path, L'\\');
    base = base ? base + 1 : path;
    bool shell = !_wcsicmp(base, L"StartMenuExperienceHost.exe") ||
                 !_wcsicmp(base, L"SearchHost.exe") ||
                 !_wcsicmp(base, L"SearchApp.exe") ||
                 !_wcsicmp(base, L"ShellExperienceHost.exe") ||
                 !_wcsicmp(base, L"ShellHost.exe") ||
                 !_wcsicmp(base, L"TextInputHost.exe");
    SecureZeroMemory(path, sizeof(path));
    return shell;
}
bool ShellPopup(HWND hwnd) {
    WCHAR c[128]{};
    if (!GetClassNameW(hwnd, c, ARRAYSIZE(c)))
        return true;
    static constexpr PCWSTR popups[] = {
        L"Shell_TrayWnd",
        L"Shell_SecondaryTrayWnd",
        L"ForegroundStaging",
        L"TaskListThumbnailWnd",
        L"TopLevelWindowForOverflowXamlIsland",
        L"Shell_LightDismissOverlay",
        L"Shell_InputSwitchTopLevelWindow",
        L"Xaml_WindowedPopupClass",
        L"Windows.Internal.Shell.TabProxyWindow",
        L"Shell_SystemDialog",
        L"XamlExplorerHostIslandWindow",
        L"MultitaskingViewFrame",
        L"ApplicationManagerDesktopShellWindow"};
    for (auto cls : popups)
        if (!wcscmp(c, cls))
            return true;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    return (pid == GetCurrentProcessId() && wcscmp(c, L"CabinetWClass") &&
            wcscmp(c, L"ExploreWClass")) ||
           ShellProcess(hwnd);
}
// Desktop describes focus, not the visibility of applications on every monitor.
bool DesktopShell(HWND h) {
    if (!h)
        return false;
    const HWND shell = GetShellWindow();
    if (shell && h == shell)
        return true;
    DWORD shellPid = 0, pid = 0;
    if (!shell)
        return false;
    GetWindowThreadProcessId(shell, &shellPid);
    GetWindowThreadProcessId(h, &pid);
    WCHAR cls[64]{};
    return shellPid && pid == shellPid &&
           GetClassNameW(h, cls, ARRAYSIZE(cls)) &&
           (!wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW"));
}
enum class ForegroundKind { Desktop, Popup, Other, Maximized, Fullscreen };
// The taskbar itself can receive focus after the last maximized window is
// minimized. This is not an open Start/Search or other popup: the visible
// application set must be reevaluated, including on other monitors.
bool TaskbarOrStagingClass(PCWSTR cls) {
    return cls && (!wcscmp(cls, L"Shell_TrayWnd") ||
                   !wcscmp(cls, L"Shell_SecondaryTrayWnd") ||
                   !wcscmp(cls, L"ForegroundStaging"));
}
ForegroundKind ClassifyShellFocus(bool valid,
                                  bool desktop,
                                  bool taskbarOrStaging,
                                  bool popup) {
    if (desktop)
        return ForegroundKind::Desktop;
    if (!valid || taskbarOrStaging)
        return ForegroundKind::Other;
    return popup ? ForegroundKind::Popup : ForegroundKind::Other;
}
struct Foreground {
    HWND hwnd{};
    HMONITOR monitor{};
    ForegroundKind kind = ForegroundKind::Popup;
};
enum class Coverage { Other, WorkArea, Fullscreen };
Coverage CoverageFromRects(const RECT& r, const MONITORINFO& mi, bool zoomed) {
    // When auto-hide reserves only 0..8 physical pixels, a monitor-filling
    // maximized window cannot reliably be distinguished from fullscreen.
    // Suppress our backing and RGB reads on that monitor rather than guessing.
    const bool monitorFilled = r.left <= mi.rcMonitor.left + 2 &&
                               r.top <= mi.rcMonitor.top + 2 &&
                               r.right >= mi.rcMonitor.right - 2 &&
                               r.bottom >= mi.rcMonitor.bottom - 2;
    const LONG reserve =
        std::max<LONG>(0, mi.rcMonitor.bottom - mi.rcWork.bottom);
    if (monitorFilled && (reserve <= 8 || r.bottom > mi.rcWork.bottom + 8))
        return Coverage::Fullscreen;
    const bool work =
        r.left <= mi.rcWork.left + 8 && r.top <= mi.rcWork.top + 8 &&
        r.right >= mi.rcWork.right - 8 && r.bottom >= mi.rcWork.bottom - 8;
    return (zoomed || work) ? Coverage::WorkArea : Coverage::Other;
}
Coverage ClassifyCoverage(HWND h, HMONITOR monitor) {
    PhysicalDpiScope dpiScope;
    MONITORINFO mi{sizeof(mi)};
    RECT r{};
    if (!monitor || !VisibleTopLevel(h) || !GetMonitorInfoW(monitor, &mi) ||
        !FrameBounds(h, r))
        return Coverage::Other;
    return CoverageFromRects(r, mi, IsZoomed(h));
}
Foreground ReadForeground() {
    PhysicalDpiScope dpiScope;
    Foreground f{};
    f.hwnd = GetAncestor(GetForegroundWindow(), GA_ROOT);
    WCHAR c[128]{};
    const bool valid = f.hwnd && VisibleTopLevel(f.hwnd) &&
                       GetClassNameW(f.hwnd, c, ARRAYSIZE(c));
    const bool desktop = f.hwnd && DesktopShell(f.hwnd);
    const bool taskbarOrStaging = valid && TaskbarOrStagingClass(c);
    const bool popup =
        valid && !desktop && !taskbarOrStaging && ShellPopup(f.hwnd);
    f.kind = ClassifyShellFocus(valid, desktop, taskbarOrStaging, popup);
    if (!valid || desktop || taskbarOrStaging || popup)
        return f;
    f.monitor = MonitorFromWindow(f.hwnd, MONITOR_DEFAULTTONULL);
    switch (ClassifyCoverage(f.hwnd, f.monitor)) {
        case Coverage::WorkArea:
            f.kind = ForegroundKind::Maximized;
            break;
        case Coverage::Fullscreen:
            f.kind = ForegroundKind::Fullscreen;
            break;
        default:
            break;
    }
    return f;
}
struct Candidate {
    HWND hwnd{};
    DWORD pid{};
    HMONITOR monitor{};
    bool foreground = false;
};
enum class GapMode { Freeze, Adaptive, Desktop, Suppressed, Neutral };
GapMode MonitorGapMode(ForegroundKind focus,
                       bool hasMaximized,
                       bool fullscreenOrAmbiguous,
                       bool adaptive,
                       bool selectionAmbiguous = false) {
    if (focus == ForegroundKind::Popup)
        return GapMode::Freeze;
    if (fullscreenOrAmbiguous)
        return GapMode::Suppressed;
    if (selectionAmbiguous)
        return adaptive ? GapMode::Neutral : GapMode::Suppressed;
    if (hasMaximized)
        return adaptive ? GapMode::Adaptive : GapMode::Suppressed;
    return GapMode::Desktop;
}
// Bounded native top-level Z order; no SendMessage, window text, UI contents,
// activation, or rearrangement. A small front window is simply skipped.
std::vector<HWND> ZOrderedWindows() {
    std::vector<HWND> out;
    out.reserve(128);
    std::unordered_set<HWND> seen;
    for (HWND h = GetTopWindow(nullptr);
         h && out.size() < 2048 && seen.insert(h).second;
         h = GetWindow(h, GW_HWNDNEXT))
        out.push_back(h);
    return out;
}
// Pure selection rule is shared by fixture and live path. A full-screen
// surface above a maximized application suppresses the custom backing.
struct CandidateInfo {
    Candidate c;
    Coverage coverage = Coverage::Other;
    bool eligible = false;
};
std::unordered_map<HMONITOR, Candidate> SelectTopMaximized(
    const std::vector<CandidateInfo>& ordered,
    const std::unordered_set<HMONITOR>& monitors,
    std::unordered_set<HMONITOR>* blocked = nullptr) {
    std::unordered_map<HMONITOR, Candidate> result;
    std::unordered_set<HMONITOR> decided, foregroundMonitors;
    for (const auto& info : ordered)
        if (info.eligible && info.c.foreground &&
            info.coverage != Coverage::Other &&
            monitors.contains(info.c.monitor))
            foregroundMonitors.insert(info.c.monitor);
    for (const auto& info : ordered) {
        if (!info.eligible || !monitors.contains(info.c.monitor) ||
            decided.contains(info.c.monitor) ||
            info.coverage == Coverage::Other)
            continue;
        // The real focused maximized window wins over other work-area
        // windows during Z-order transitions. A fullscreen surface above
        // it still suppresses the backing; other monitors remain independent.
        if (info.coverage == Coverage::WorkArea && !info.c.foreground &&
            foregroundMonitors.contains(info.c.monitor))
            continue;
        decided.insert(info.c.monitor);
        if (info.coverage == Coverage::WorkArea)
            result.emplace(info.c.monitor, info.c);
        else if (blocked)
            blocked->insert(info.c.monitor);
    }
    return result;
}
// A missing/raced foreground must not fall through to another window's
// cached color on the same monitor. Other monitors remain independent.
void RejectAmbiguousMonitor(std::unordered_map<HMONITOR, Candidate>& result,
                            HMONITOR mon,
                            const std::unordered_set<HMONITOR>& monitors,
                            std::unordered_set<HMONITOR>* ambiguous) {
    if (!mon || !monitors.contains(mon))
        return;
    result.erase(mon);
    if (ambiguous)
        ambiguous->insert(mon);
}
std::unordered_map<HMONITOR, Candidate> SelectValidatedMaximized(
    const Foreground& f,
    const std::vector<CandidateInfo>& ordered,
    const std::unordered_set<HMONITOR>& monitors,
    std::unordered_set<HMONITOR>* blocked = nullptr,
    std::unordered_set<HMONITOR>* ambiguous = nullptr) {
    auto result = SelectTopMaximized(ordered, monitors, blocked);
    if ((f.kind == ForegroundKind::Maximized ||
         f.kind == ForegroundKind::Fullscreen) &&
        monitors.contains(f.monitor)) {
        bool found = false;
        for (const auto& info : ordered)
            if (info.eligible && info.c.foreground && info.c.hwnd == f.hwnd &&
                info.c.monitor == f.monitor &&
                info.coverage != Coverage::Other) {
                found = true;
                break;
            }
        if (!found) {
            RejectAmbiguousMonitor(result, f.monitor, monitors, ambiguous);
            if (f.kind == ForegroundKind::Fullscreen && blocked)
                blocked->insert(f.monitor);
        }
    }
    return result;
}
std::unordered_map<HMONITOR, Candidate> FindMaximized(
    const Foreground& f,
    const std::unordered_set<HMONITOR>& monitors,
    const std::atomic<bool>* cancel = nullptr,
    std::unordered_set<HMONITOR>* blocked = nullptr,
    std::unordered_set<HMONITOR>* ambiguous = nullptr,
    bool* raced = nullptr) {
    if (blocked)
        blocked->clear();
    if (ambiguous)
        ambiguous->clear();
    if (raced)
        *raced = false;
    if (f.kind == ForegroundKind::Popup)
        return {};
    std::vector<CandidateInfo> list;
    list.reserve(16);
    for (HWND h : ZOrderedWindows()) {
        if (cancel && cancel->load(std::memory_order_relaxed))
            return {};
        const auto mon = MonitorFromWindow(h, MONITOR_DEFAULTTONULL);
        if (!monitors.contains(mon) || !VisibleTopLevel(h) || DesktopShell(h))
            continue;
        const auto ex = GetWindowLongPtrW(h, GWL_EXSTYLE);
        if (ex & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE))
            continue;
        auto cov = ClassifyCoverage(h, mon);
        if (cov == Coverage::Other || ShellPopup(h))
            continue;
        DWORD pid = 0;
        GetWindowThreadProcessId(h, &pid);
        if (!pid)
            continue;
        list.push_back({{h, pid, mon,
                         h == f.hwnd && (f.kind == ForegroundKind::Maximized ||
                                         f.kind == ForegroundKind::Fullscreen)},
                        cov,
                        true});
    }
    auto result =
        SelectValidatedMaximized(f, list, monitors, blocked, ambiguous);
    const HWND after = GetAncestor(GetForegroundWindow(), GA_ROOT);
    if (after != f.hwnd) {
        if (raced)
            *raced = true;
        RejectAmbiguousMonitor(result, f.monitor, monitors, ambiguous);
        if (after && !DesktopShell(after))
            RejectAmbiguousMonitor(
                result, MonitorFromWindow(after, MONITOR_DEFAULTTONULL),
                monitors, ambiguous);
    }
    return result;
}
// A palette belongs to one live top-level window lifetime, not a process
// family or generic executable. Different windows in the same process may
// show entirely different applications or themes. Never read app titles,
// process paths or AppUserModelIDs for the palette cache.
uint64_t ProcessBirth(DWORD pid) {
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process)
        return 0;
    FILETIME create{}, exit{}, kernel{}, user{};
    const bool ok =
        GetProcessTimes(process, &create, &exit, &kernel, &user) != 0;
    CloseHandle(process);
    return ok ? ((uint64_t(create.dwHighDateTime) << 32) | create.dwLowDateTime)
              : 0;
}
class WindowIdentityBook {
    struct Record {
        DWORD pid{};
        uint64_t birth{}, key{};
        ULONGLONG usedAt{};
    };
    std::mutex mutex_;
    std::unordered_map<HWND, Record> records_;
    uint64_t nextKey_ = 1;

   public:
    uint64_t Resolve(HWND hwnd, DWORD pid, uint64_t birth, ULONGLONG now) {
        if (!hwnd || !pid || !birth)
            return 0;
        std::lock_guard lock(mutex_);
        auto it = records_.find(hwnd);
        if (it != records_.end()) {
            if (it->second.pid == pid && it->second.birth == birth) {
                it->second.usedAt = now;
                return it->second.key;
            }
            records_.erase(it);
        }
        if (!nextKey_)
            return 0;  // fail closed on theoretical sequence exhaustion
        if (records_.size() >= 128) {
            auto oldest =
                std::min_element(records_.begin(), records_.end(),
                                 [](const auto& a, const auto& b) {
                                     return a.second.usedAt < b.second.usedAt;
                                 });
            if (oldest != records_.end())
                records_.erase(oldest);
        }
        const uint64_t key = nextKey_++;
        records_.emplace(hwnd, Record{pid, birth, key, now});
        return key;
    }
    bool Matches(HWND hwnd, DWORD pid, uint64_t birth, uint64_t key) {
        std::lock_guard lock(mutex_);
        auto it = records_.find(hwnd);
        return key && it != records_.end() && it->second.pid == pid &&
               it->second.birth == birth && it->second.key == key;
    }
    uint64_t Retire(HWND hwnd) {
        std::lock_guard lock(mutex_);
        auto it = records_.find(hwnd);
        if (it == records_.end())
            return 0;
        auto key = it->second.key;
        records_.erase(it);
        return key;
    }
    size_t Size() {
        std::lock_guard lock(mutex_);
        return records_.size();
    }
    void Clear() {
        std::lock_guard lock(mutex_);
        records_.clear();
    }
};
WindowIdentityBook windowIdentities;
uint64_t WindowPaletteKey(HWND hwnd, DWORD pid, ULONGLONG now) {
    return windowIdentities.Resolve(hwnd, pid, ProcessBirth(pid), now);
}

// A foreground/visibility generation invalidates a read even when the
// same HWND regains focus before the UI's coalesced timer fires (A->B->A).
// The gate serializes generation changes and completion publication.
constexpr ULONGLONG kColorSettleMs = 180;
std::mutex colorSelectionGate;
std::atomic<uint64_t> colorSelectionEpoch{1};
ULONGLONG colorSelectionAt = 0;  // guarded by colorSelectionGate
struct ColorSelectionStamp {
    uint64_t epoch;
    ULONGLONG notBefore;
};
struct SelectionRetryBudget {
    uint64_t epoch{};
    unsigned attempts{};
    bool Request(uint64_t current, bool ambiguous) {
        if (epoch != current) {
            epoch = current;
            attempts = 0;
        }
        if (!ambiguous) {
            attempts = 0;
            return false;
        }
        if (attempts >= 3)
            return false;
        ++attempts;
        return true;
    }
};
bool ColorEpochMatches(uint64_t expected) {
    return !expected ||
           colorSelectionEpoch.load(std::memory_order_acquire) == expected;
}
void NoteColorSelectionEvent(ULONGLONG now) {
    std::lock_guard lock(colorSelectionGate);
    colorSelectionAt = now;
    colorSelectionEpoch.fetch_add(1, std::memory_order_acq_rel);
}
ColorSelectionStamp ReadColorSelectionStamp(ULONGLONG now) {
    std::lock_guard lock(colorSelectionGate);
    return {colorSelectionEpoch.load(std::memory_order_acquire),
            std::max(now, colorSelectionAt + kColorSettleMs)};
}

// Constrain all points to the target's actual lower client background, not
// the monitor or unrelated windows. Rectangles of windows above it make
// occlusion conservative even if WindowFromPoint ignores a click-through
// overlay. Nothing above the selected app is sampled.
bool ClientBounds(HWND target, RECT& bounds) {
    RECT local{};
    if (!GetClientRect(target, &local))
        return false;
    POINT tl{local.left, local.top}, br{local.right, local.bottom};
    if (!ClientToScreen(target, &tl) || !ClientToScreen(target, &br))
        return false;
    bounds = {tl.x, tl.y, br.x, br.y};
    return bounds.right > bounds.left && bounds.bottom > bounds.top;
}
bool BottomTaskbar(HWND taskbar, const MONITORINFO& mi) {
    RECT r{};
    return PhysicalRect(taskbar, r) &&
           std::abs(r.bottom - mi.rcMonitor.bottom) <= 3 &&
           r.top > (mi.rcMonitor.top + mi.rcMonitor.bottom) / 2 &&
           (r.right - r.left) > (r.bottom - r.top);
}
// Limit to the lower client region: at most 96 logical pixels or 1/8 of
// the actual visible client height. If it is too shallow to distinguish a
// normal 22-DIP status bar from background, safely leave the cached palette.
LONG LowerRegionDepth(LONG visibleHeight, UINT dpi) {
    const LONG minDepth = MulDiv(64, dpi ? dpi : 96, 96),
               maxDepth = MulDiv(96, dpi ? dpi : 96, 96);
    const LONG depth = std::min(maxDepth, visibleHeight / 8);
    return depth >= minDepth ? depth : 0;
}
bool LowerBand(HWND target, HWND taskbar, const MONITORINFO& mi, RECT& band) {
    RECT client{}, frame{}, tb{}, intersect{};
    if (!ClientBounds(target, client) || !FrameBounds(target, frame) ||
        !GetWindowRect(taskbar, &tb))
        return false;
    if (!BottomTaskbar(taskbar, mi))
        return false;
    if (!IntersectRect(&intersect, &client, &frame) ||
        !IntersectRect(&band, &intersect, &mi.rcWork))
        return false;
    band.bottom = std::min(band.bottom, tb.top);
    const UINT dpi = GetDpiForWindow(target);
    const LONG depth = LowerRegionDepth(band.bottom - band.top, dpi);
    if (!depth || band.right - band.left < 400 ||
        band.bottom - band.top < depth + 3)
        return false;
    band.top = band.bottom - depth;
    return true;
}
bool OccludingRects(HWND target,
                    const RECT& band,
                    std::vector<RECT>& occluders) {
    for (HWND h : ZOrderedWindows()) {
        if (h == target)
            return true;
        if (!VisibleTopLevel(h))
            continue;
        RECT r{}, intersection{};
        if (FrameBounds(h, r) && IntersectRect(&intersection, &r, &band)) {
            occluders.push_back(intersection);
            if (occluders.size() >= 128)
                return false;
        }
    }
    return false;
}
bool CompletePalette(std::array<std::array<Rgb, 9>, 4>& points,
                     const std::array<size_t, 4>& counts,
                     Palette& out,
                     size_t minPoints = 4,
                     size_t minGroups = 2) {
    std::array<bool, 4> valid{};
    size_t groups = 0;
    for (size_t i = 0; i < 4; i++)
        if (counts[i] >= minPoints) {
            out[i] = MedianAndTone(points[i], counts[i]);
            valid[i] = true;
            ++groups;
        }
    if (groups < minGroups)
        return false;
    for (int i = 0; i < 4; i++)
        if (!valid[i]) {
            int left = i - 1, right = i + 1;
            while (left >= 0 && !valid[left])
                --left;
            while (right < 4 && !valid[right])
                ++right;
            if (left < 0)
                out[i] = out[right];
            else if (right == 4)
                out[i] = out[left];
            else {
                const auto a = out[left], b = out[right];
                double t = double(i - left) / double(right - left);
                auto mix = [&](int x, int y) {
                    return (int)std::round(x + (y - x) * t);
                };
                out[i] = {mix(a.r, b.r), mix(a.g, b.g), mix(a.b, b.b)};
            }
        }
    return true;
}
// Microsoft GetWindowDisplayAffinity may fail for ordinary non-layered windows.
// Never read a known protected window or a layered window with indeterminate
// protection, and do not attempt an alternate capture API. Undisclosed DRM
// cannot be identified reliably; wholly black/masked samples are rejected.
bool ColorAffinityDecision(bool queried,
                           DWORD affinity,
                           bool composing,
                           bool styleKnown,
                           bool layered) {
    if (queried)
        return affinity == WDA_NONE && composing;
    return composing && styleKnown && !layered;
}
bool ColorReadAllowed(HWND target) {
    DWORD affinity = WDA_NONE;
    const bool queried = GetWindowDisplayAffinity(target, &affinity) != FALSE;
    if (queried && affinity != WDA_NONE)
        return false;
    BOOL composing = FALSE;
    const bool dwm =
        SUCCEEDED(DwmIsCompositionEnabled(&composing)) && composing;
    if (!dwm)
        return false;
    SetLastError(ERROR_SUCCESS);
    const LONG_PTR ex = GetWindowLongPtrW(target, GWL_EXSTYLE);
    const bool known = ex != 0 || GetLastError() == ERROR_SUCCESS;
    return ColorAffinityDecision(queried, affinity, dwm, known,
                                 (ex & WS_EX_LAYERED) != 0);
}
bool HasNonBlackSamples(const std::array<std::array<Rgb, 9>, 4>& points,
                        const std::array<size_t, 4>& counts) {
    for (size_t i = 0; i < 4; i++)
        for (size_t j = 0; j < std::min(counts[i], points[i].size()); j++) {
            const auto c = points[i][j];
            if (c.r || c.g || c.b)
                return true;
        }
    return false;
}
// Four horizontal anchors and three named sparse rows; keep missing points
// missing, not compacted. Two body rows are always separated substantially
// above the very bottom (where editor status bars, progress stripes and
// saturated buttons live). The optional near-edge row can corroborate a
// mixed region, but never act as the sole background evidence.
using LowerRegionSamples = std::array<std::array<std::optional<Rgb>, 4>, 3>;
constexpr std::array<int, 4> kLowerAnchors = {14, 38, 62, 86};
constexpr std::array<int, 3> kLowerOffsets = {
    82, 42, 13};  // percent of band depth above bottom
constexpr std::array<int, 3> kLowerWeights = {
    4, 3, 1};  // near edge cannot outvote both body rows
constexpr int kBodyTolerance = 24;
int RawColorDistance(Rgb a, Rgb b) {
    return std::max(
        {std::abs(a.r - b.r), std::abs(a.g - b.g), std::abs(a.b - b.b)});
}
Rgb PairMidpoint(Rgb a, Rgb b) {
    return {(a.r + b.r) / 2, (a.g + b.g) / 2, (a.b + b.b) / 2};
}
bool BodyRowsAgree(const LowerRegionSamples& samples) {
    size_t paired = 0;
    for (size_t c = 0; c < 4; c++)
        if (samples[0][c] && samples[1][c]) {
            ++paired;
            if (RawColorDistance(*samples[0][c], *samples[1][c]) >
                kBodyTolerance)
                return false;
        }
    return paired >= 3;
}
struct RawWeightedColor {
    Rgb color;
    int weight;
    size_t row, col;
};
// Robust actual-sample medoid. No channel-wise mixing of unrelated hues;
// equal support prefers the farther body row by insertion order.
Rgb WeightedMedoid(const std::array<RawWeightedColor, 12>& values, size_t n) {
    size_t best = 0;
    int bestSupport = -1, bestCost = INT_MAX;
    for (size_t i = 0; i < n; i++) {
        int support = 0, cost = 0;
        for (size_t j = 0; j < n; j++) {
            int d = RawColorDistance(values[i].color, values[j].color);
            if (d <= kBodyTolerance)
                support += values[j].weight;
            cost += d * values[j].weight;
        }
        if (support > bestSupport ||
            (support == bestSupport && cost < bestCost)) {
            best = i;
            bestSupport = support;
            bestCost = cost;
        }
    }
    return values[best].color;
}
bool BuildLowerRegionPalette(const LowerRegionSamples& samples, Palette& out) {
    std::array<RawWeightedColor, 12> pool{};
    size_t size = 0, bodyCount = 0, bodyColumns = 0, upper = 0, middle = 0;
    bool nonBlackBody = false;
    int totalWeight = 0;
    for (size_t c = 0; c < 4; c++)
        if (samples[0][c] || samples[1][c])
            ++bodyColumns;
    for (size_t row = 0; row < 3; row++)
        for (size_t col = 0; col < 4; col++)
            if (samples[row][col]) {
                const auto value = *samples[row][col];
                if (row < 2) {
                    ++bodyCount;
                    row == 0 ? ++upper : ++middle;
                    nonBlackBody |= value.r || value.g || value.b;
                }
                pool[size++] = {value, kLowerWeights[row], row, col};
                totalWeight += kLowerWeights[row];
            }
    // Never infer a palette only from a small visible status strip / protected
    // solid-black body. Partial occlusion must leave genuine separated body
    // evidence on at least two columns and both rows.
    if (!nonBlackBody || bodyCount < 4 || bodyColumns < 2 || !upper || !middle)
        return false;
    const Rgb global = WeightedMedoid(pool, size);
    int support = 0;
    unsigned mask = 0, bodyRows = 0;
    for (size_t i = 0; i < size; i++)
        if (RawColorDistance(pool[i].color, global) <= kBodyTolerance) {
            support += pool[i].weight;
            if (pool[i].row < 2) {
                mask |= 1u << pool[i].col;
                bodyRows |= 1u << pool[i].row;
            }
        }
    const bool dominant =
        2 * support >= totalWeight && (mask & (mask - 1)) && bodyRows;
    std::array<Rgb, 4> raw{};
    std::array<bool, 4> valid{};
    size_t validCount = 0;
    for (size_t col = 0; col < 4; col++) {
        const auto& upperValue = samples[0][col];
        const auto& middleValue = samples[1][col];
        if (!upperValue && !middleValue)
            continue;  // near-edge alone never contributes
        if (upperValue && middleValue &&
            RawColorDistance(*upperValue, *middleValue) <= kBodyTolerance) {
            // Trust a stable column even for a genuinely horizontal gradient.
            raw[col] = PairMidpoint(*upperValue, *middleValue);
        } else {
            std::array<RawWeightedColor, 12> local{};
            size_t n = 0;
            if (dominant) {
                for (size_t row = 0; row < 2; row++)
                    if (samples[row][col] &&
                        RawColorDistance(*samples[row][col], global) <=
                            kBodyTolerance)
                        local[n++] = {*samples[row][col], kLowerWeights[row],
                                      row, col};
                if (n && samples[2][col] &&
                    RawColorDistance(*samples[2][col], global) <=
                        kBodyTolerance)
                    local[n++] = {*samples[2][col], kLowerWeights[2], 2, col};
                if (!n) {
                    raw[col] = global;
                    valid[col] = true;
                    ++validCount;
                    continue;
                }
            } else {
                for (size_t row = 0; row < 3; row++)
                    if (samples[row][col])
                        local[n++] = {*samples[row][col], kLowerWeights[row],
                                      row, col};
            }
            raw[col] = WeightedMedoid(local, n);
        }
        valid[col] = true;
        ++validCount;
    }
    if (validCount < 2)
        return false;
    // Interpolate only from known body-supported columns, never a pixel of the
    // occluding window or a row that wasn't read. Tone exactly once afterwards.
    for (int col = 0; col < 4; col++)
        if (!valid[col]) {
            int left = col - 1, right = col + 1;
            while (left >= 0 && !valid[left])
                --left;
            while (right < 4 && !valid[right])
                ++right;
            if (left < 0)
                raw[col] = raw[right];
            else if (right == 4)
                raw[col] = raw[left];
            else {
                const auto a = raw[left], b = raw[right];
                double t = double(col - left) / double(right - left);
                auto mix = [&](int x, int y) {
                    return (int)std::round(x + (y - x) * t);
                };
                raw[col] = {mix(a.r, b.r), mix(a.g, b.g), mix(a.b, b.b)};
            }
        }
    for (size_t c = 0; c < 4; c++) {
        std::array<Rgb, 9> one{};
        one[0] = raw[c];
        out[c] = MedianAndTone(one, 1);
    }
    return true;
}
bool Sample(HWND target,
            HWND taskbar,
            const MONITORINFO& mi,
            Palette& out,
            const std::atomic<bool>* cancel = nullptr,
            size_t* readCount = nullptr,
            uint64_t selectionEpoch = 0) {
    PhysicalDpiScope dpiScope;
    auto cancelled = [&] {
        return (cancel && cancel->load(std::memory_order_relaxed)) ||
               !ColorEpochMatches(selectionEpoch);
    };
    RECT band{};
    if (cancelled() || !VisibleTopLevel(target) || !ColorReadAllowed(target) ||
        !LowerBand(target, taskbar, mi, band))
        return false;
    std::vector<RECT> obscured;
    if (!OccludingRects(target, band, obscured))
        return false;
    HWND foregroundBefore = GetAncestor(GetForegroundWindow(), GA_ROOT);
    HDC dc = GetDC(nullptr);
    if (!dc)
        return false;
    LowerRegionSamples samples{};
    const LONG w = band.right - band.left, h = band.bottom - band.top;
    bool protectionChanged = false;
    auto point = [&](size_t row, size_t col) {
        if (cancelled() || protectionChanged)
            return;
        POINT pt{band.left + w * kLowerAnchors[col] / 100,
                 band.bottom - h * kLowerOffsets[row] / 100};
        if (std::any_of(obscured.begin(), obscured.end(),
                        [&](const RECT& r) { return PtInRect(&r, pt) != 0; }))
            return;
        if (GetAncestor(WindowFromPoint(pt), GA_ROOT) != target || cancelled())
            return;
        if (!ColorReadAllowed(target)) {
            protectionChanged = true;
            return;
        }
        if (readCount)
            ++*readCount;
        const COLORREF v = GetPixel(dc, pt.x, pt.y);
        if (v == CLR_INVALID || cancelled() ||
            GetAncestor(WindowFromPoint(pt), GA_ROOT) != target)
            return;
        samples[row][col] = Rgb{GetRValue(v), GetGValue(v), GetBValue(v)};
    };
    for (size_t row = 0; row < 2; row++)
        for (size_t col = 0; col < 4; col++)
            point(row, col);
    if (!BodyRowsAgree(samples))
        for (size_t col = 0; col < 4; col++)
            point(2, col);
    ReleaseDC(nullptr, dc);
    if (cancelled() || protectionChanged ||
        foregroundBefore != GetAncestor(GetForegroundWindow(), GA_ROOT) ||
        !VisibleTopLevel(target) || !ColorReadAllowed(target))
        return false;
    return BuildLowerRegionPalette(samples, out);
}

struct CacheEntry {
    Palette palette = kNeutral;
    bool hasColor = false, lastAttemptForeground = false, pending = false;
    ULONGLONG sampledAt{}, attemptedAt{}, nextAllowed{}, usedAt{};
    unsigned staleCount{};
    uint64_t token{};
};
class PaletteBook {
    std::mutex mutex_;
    std::unordered_map<uint64_t, CacheEntry> entries_;
    uint64_t nextToken_ = 1;

   public:
    std::optional<CacheEntry> Lookup(uint64_t key, ULONGLONG now) {
        std::lock_guard lock(mutex_);
        auto it = entries_.find(key);
        if (it == entries_.end())
            return std::nullopt;
        it->second.usedAt = now;
        return it->second;
    }
    uint64_t ClaimAttempt(uint64_t key, ULONGLONG now, bool foreground) {
        std::lock_guard lock(mutex_);
        auto it = entries_.find(key);
        if (it != entries_.end()) {
            const auto& e = it->second;
            const bool foregroundRetry =
                foreground && !e.hasColor && !e.lastAttemptForeground;
            if (e.pending || (now < e.nextAllowed && !foregroundRetry))
                return 0;
        } else {
            if (entries_.size() >= kCacheLimit) {
                auto oldest = entries_.end();
                for (auto i = entries_.begin(); i != entries_.end(); ++i)
                    if (!i->second.pending &&
                        (oldest == entries_.end() ||
                         i->second.usedAt < oldest->second.usedAt))
                        oldest = i;
                if (oldest == entries_.end())
                    return 0;
                entries_.erase(oldest);
            }
            it = entries_.try_emplace(key).first;
        }
        auto& e = it->second;
        e.attemptedAt = now;
        e.nextAllowed = now + RefreshMs();
        e.usedAt = now;
        e.lastAttemptForeground = foreground;
        e.pending = true;
        e.token = nextToken_++;
        if (!e.token)
            e.token = nextToken_++;
        return e.token;
    }
    void Complete(uint64_t key,
                  uint64_t token,
                  std::optional<Palette> p,
                  ULONGLONG now) {
        std::lock_guard lock(mutex_);
        auto it = entries_.find(key);
        if (it == entries_.end() || !it->second.pending ||
            it->second.token != token)
            return;
        auto& e = it->second;
        e.pending = false;
        e.usedAt = now;
        e.staleCount = 0;
        if (p) {
            e.palette = *p;
            e.hasColor = true;
            e.sampledAt = now;
            e.nextAllowed = now + RefreshMs();
        }
    }
    void DeferStale(uint64_t key, uint64_t token, ULONGLONG now) {
        std::lock_guard lock(mutex_);
        auto it = entries_.find(key);
        if (it == entries_.end() || !it->second.pending ||
            it->second.token != token)
            return;
        auto& e = it->second;
        e.pending = false;
        e.usedAt = now;
        e.staleCount = std::min(3u, e.staleCount + 1);
        const ULONGLONG backoff[] = {1000, 5000, RefreshMs()};
        e.nextAllowed = now + backoff[e.staleCount - 1];
    }
    void CancelClaim(uint64_t key, uint64_t token) {
        std::lock_guard lock(mutex_);
        auto it = entries_.find(key);
        if (it == entries_.end() || !it->second.pending ||
            it->second.token != token)
            return;
        if (!it->second.hasColor) {
            entries_.erase(it);
            return;
        }
        it->second.pending = false;
        it->second.attemptedAt = it->second.sampledAt;
        it->second.nextAllowed = it->second.sampledAt + RefreshMs();
        it->second.lastAttemptForeground = false;
    }
    // Synchronous test/fixture helper. The live worker always supplies its
    // generation token to Complete, not this convenience overload.
    void Store(uint64_t key, Palette p, ULONGLONG now) {
        std::lock_guard lock(mutex_);
        auto it = entries_.find(key);
        if (it == entries_.end())
            return;
        it->second.pending = false;
        it->second.palette = p;
        it->second.hasColor = true;
        it->second.sampledAt = now;
        it->second.usedAt = now;
    }
    void Forget(uint64_t key) {
        if (!key)
            return;
        std::lock_guard lock(mutex_);
        entries_.erase(key);
    }
    size_t Size() {
        std::lock_guard lock(mutex_);
        return entries_.size();
    }
    void Clear() {
        std::lock_guard lock(mutex_);
        entries_.clear();
    }
};
PaletteBook appPalettes;
struct MonitorPalette {
    HWND activeWindow{};
    DWORD pid{};
    uint64_t key{}, pendingToken{};
    bool active = false, foreground = false, haveColor = false,
         lastAttemptForeground = false, frozen = false, pending = false,
         gray = false;
    ULONGLONG nextAttempt{}, transitionAt{};
    Palette shown = kNeutral, source = kNeutral, dest = kNeutral;
    uint64_t sampleAttempts{}, cacheHits{}, paletteChanges{};
};
enum class SampleDisposition { Ready, Failed, Pending };
template <class Sampler>
SampleDisposition InvokeSampler(Sampler&& sample,
                                Palette& next,
                                uint64_t token) {
    if constexpr (std::is_invocable_r_v<SampleDisposition, Sampler, Palette&,
                                        uint64_t>)
        return sample(next, token);
    else
        return sample(next) ? SampleDisposition::Ready
                            : SampleDisposition::Failed;
}
void ChangePalette(MonitorPalette& p,
                   const Palette& next,
                   ULONGLONG now,
                   bool immediate) {
    if (Delta(p.dest, next) <= 3 && !immediate)
        return;
    if (immediate || !p.active || next == p.shown) {
        if (p.shown != next)
            ++p.paletteChanges;
        p.shown = p.dest = next;
        p.transitionAt = 0;
    } else {
        p.source = p.shown;
        p.dest = next;
        p.transitionAt = now ? now : 1;
        auto early = Blend(p.source, p.dest, .5);
        if (early != p.shown) {
            p.shown = early;
            ++p.paletteChanges;
        }
        p.source = p.shown;
    }
}
void AdvancePalette(MonitorPalette& p, ULONGLONG now) {
    if (!p.transitionAt)
        return;
    const double t =
        std::min(1., double(now - p.transitionAt) / double(kTransitionMs));
    const auto next = Blend(p.source, p.dest, t);
    if (next != p.shown) {
        p.shown = next;
        ++p.paletteChanges;
    }
    if (t >= 1.)
        p.transitionAt = 0;
}
void FreezePalette(MonitorPalette& p) {
    p.transitionAt = 0;
    p.dest = p.shown;
    p.frozen = true;
}
void ClearPalette(MonitorPalette& p) {
    p.active = false;
    p.gray = false;
    p.activeWindow = nullptr;
    p.pid = 0;
    p.key = 0;
    p.foreground = false;
    p.haveColor = false;
    p.lastAttemptForeground = false;
    p.nextAttempt = 0;
    p.transitionAt = 0;
    p.frozen = false;
    p.pending = false;
    p.pendingToken = 0;
}
void NeutralPalette(MonitorPalette& p,
                    ULONGLONG now,
                    HWND hwnd = nullptr,
                    DWORD pid = 0) {
    ClearPalette(p);
    p.activeWindow = hwnd;
    p.pid = pid;
    ChangePalette(p, kNeutral, now, true);
    p.active = true;
}
void DesktopPalette(MonitorPalette& p, bool gray) {
    if (!gray) {
        ClearPalette(p);
        return;
    }
    if (p.active && p.gray) {
        p.frozen = false;
        return;
    }
    ClearPalette(p);
    p.gray = true;
    p.active = true;
    p.shown = p.dest = p.source = kDesktopGray;
}
// The live path requests a background sample; pure tests may return Ready
// synchronously. In either case cache hits apply immediately without waiting
// until a timer. The token prevents stale completions from repainting.
template <class Sampler>
void ResolvePalette(MonitorPalette& p,
                    const Candidate& c,
                    uint64_t key,
                    ULONGLONG now,
                    PaletteBook& book,
                    Sampler&& sample) {
    if (!c.hwnd) {
        ClearPalette(p);
        return;
    }
    if (!key) {
        // Unverifiable identity: retain the native maximized backing, but
        // never show another window's color or read its pixels.
        NeutralPalette(p, now, c.hwnd, c.pid);
        return;
    }
    if (p.gray)
        ClearPalette(p);
    bool changed =
        !p.active || p.activeWindow != c.hwnd || p.pid != c.pid || p.key != key;
    bool retryCancelled = false;
    const bool becameForeground = !p.foreground && c.foreground;
    if (changed) {
        p.activeWindow = c.hwnd;
        p.pid = c.pid;
        p.key = key;
        p.transitionAt = 0;
        p.pending = false;
        p.pendingToken = 0;
        if (auto cached = book.Lookup(key, now)) {
            p.haveColor = cached->hasColor;
            p.lastAttemptForeground = cached->lastAttemptForeground;
            p.pending = cached->pending;
            p.pendingToken = cached->token;
            if (cached->hasColor) {
                ++p.cacheHits;
                ChangePalette(p, cached->palette, now, true);
            } else
                ChangePalette(p, kNeutral, now, true);
            p.nextAttempt = cached->nextAllowed;
        } else {
            p.haveColor = false;
            p.lastAttemptForeground = false;
            p.nextAttempt = now;
            ChangePalette(p, kNeutral, now, true);
        }
    }
    // On a completion, the UI has re-enumerated the chosen maximized target
    // and checked its identity before entering here. Pending results are never
    // read from an unrelated app. A stale token is treated as another claim.
    if (p.pending && !changed) {
        if (auto entry = book.Lookup(key, now)) {
            p.pending = entry->pending;
            p.pendingToken = entry->token;
            p.lastAttemptForeground = entry->lastAttemptForeground;
            p.nextAttempt = entry->nextAllowed;
            if (!p.pending && entry->hasColor) {
                ChangePalette(p, entry->palette, now, !p.haveColor);
                p.haveColor = true;
            }
        } else {
            p.pending = false;
            p.pendingToken = 0;
            p.lastAttemptForeground = false;
            p.nextAttempt = now;
            // Canceled unsampled claim is erased. An unchanged underlying
            // window can try again; real failures retain the normal backoff.
            retryCancelled = true;
        }
    }
    if (p.frozen && !changed) {
        if (auto cached = book.Lookup(key, now); cached && cached->hasColor) {
            ChangePalette(p, cached->palette, now, true);
            p.haveColor = true;
        }
    }
    p.frozen = false;
    p.foreground = c.foreground;
    if (becameForeground && !p.haveColor && !p.lastAttemptForeground &&
        !p.pending)
        p.nextAttempt = now;
    if (!p.pending && now >= p.nextAttempt &&
        (c.foreground || (!p.haveColor && (changed || retryCancelled)))) {
        if (auto token = book.ClaimAttempt(key, now, c.foreground)) {
            Palette next{};
            ++p.sampleAttempts;
            p.lastAttemptForeground = c.foreground;
            const auto result = InvokeSampler(sample, next, token);
            if (result == SampleDisposition::Ready) {
                book.Complete(key, token, next, now);
                ChangePalette(p, next, now, !p.active || !p.haveColor);
                p.haveColor = true;
                p.nextAttempt = now + RefreshMs();
            } else if (result == SampleDisposition::Pending) {
                p.pending = true;
                p.pendingToken = token;
                p.nextAttempt = now + RefreshMs();
                if (!p.haveColor)
                    ChangePalette(p, kNeutral, now, true);
            } else {
                book.Complete(key, token, std::nullopt, now);
                if (!p.haveColor)
                    ChangePalette(p, kNeutral, now, true);
                p.nextAttempt = now + RefreshMs();
            }
        } else if (auto cached = book.Lookup(key, now)) {
            if (cached->hasColor && !p.haveColor) {
                ++p.cacheHits;
                ChangePalette(p, cached->palette, now, true);
                p.haveColor = true;
            }
            p.pending = cached->pending;
            p.pendingToken = cached->token;
            p.lastAttemptForeground = cached->lastAttemptForeground;
            p.nextAttempt = cached->nextAllowed;
        } else
            p.nextAttempt = now + RefreshMs();
    } else if (changed && !p.haveColor) {
        ChangePalette(p, kNeutral, now, true);
    }
    p.active = true;
    AdvancePalette(p, now);
}

// A single bounded worker performs only sparse RGB reads. It never touches
// WinRT/XAML, sends window messages, controls focus, reads titles or opens a
// screenshot. UI threads only submit/cancel jobs and consult the palette book.
struct SampleJob {
    HWND bar{}, target{};
    HMONITOR monitor{};
    DWORD pid{};
    uint64_t processBirth{}, key{}, token{}, selectionEpoch{};
    ULONGLONG notBefore{};
    bool allowUnderlying = false;
    std::atomic<bool> cancelled{false};
};
enum class JobOutcome { Ready, Failed, Stale };
struct JobResult {
    JobOutcome outcome = JobOutcome::Failed;
    Palette palette = kNeutral;
};
bool CurrentJobTarget(const SampleJob& job) {
    if (job.cancelled.load(std::memory_order_relaxed) ||
        !ColorEpochMatches(job.selectionEpoch))
        return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(job.target, &pid);
    // Process creation time avoids a reused PID/HWND. No COM calls to the
    // shell or app UI from the worker, including during mod deactivation.
    if (pid != job.pid || ProcessBirth(pid) != job.processBirth ||
        !job.processBirth ||
        !windowIdentities.Matches(job.target, pid, job.processBirth, job.key) ||
        !VisibleTopLevel(job.target) ||
        MonitorFromWindow(job.target, MONITOR_DEFAULTTONULL) != job.monitor)
        return false;
    const auto f = ReadForeground();
    if (f.kind == ForegroundKind::Popup)
        return false;
    auto selected = FindMaximized(f, {job.monitor}, &job.cancelled);
    auto i = selected.find(job.monitor);
    return i != selected.end() && i->second.hwnd == job.target &&
           i->second.pid == job.pid &&
           (job.allowUnderlying || i->second.foreground) &&
           !job.cancelled.load(std::memory_order_relaxed) &&
           ColorEpochMatches(job.selectionEpoch);
}
JobResult CalculateJob(const SampleJob& job) {
    PhysicalDpiScope dpiScope;
    if (!CurrentJobTarget(job))
        return {JobOutcome::Stale, kNeutral};
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(job.monitor, &mi))
        return {};
    Palette result{};
    const bool ok = Sample(job.target, job.bar, mi, result, &job.cancelled,
                           nullptr, job.selectionEpoch);
    if (!CurrentJobTarget(job))
        return {JobOutcome::Stale, kNeutral};
    return {ok ? JobOutcome::Ready : JobOutcome::Failed,
            ok ? result : kNeutral};
}
class SamplingWorker {
    using JobPtr = std::shared_ptr<SampleJob>;
    PaletteBook& book_;
    std::function<JobResult(const SampleJob&)> calculate_;
    std::mutex mutex_;
    std::condition_variable condition_;
    std::deque<JobPtr> queue_;
    std::unordered_map<HWND, JobPtr> latest_;
    bool stopping_ = false;
    std::thread thread_;
    bool Latest(const JobPtr& job) {
        std::lock_guard lock(mutex_);
        auto i = latest_.find(job->bar);
        return !stopping_ && i != latest_.end() && i->second == job &&
               !job->cancelled.load(std::memory_order_relaxed);
    }
    void CancelBook(const JobPtr& job) {
        if (job)
            book_.CancelClaim(job->key, job->token);
    }
    void Run() {
        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
        for (;;) {
            JobPtr job;
            {
                std::unique_lock lock(mutex_);
                condition_.wait(lock,
                                [&] { return stopping_ || !queue_.empty(); });
                if (stopping_)
                    break;
                job = queue_.front();
                queue_.pop_front();
            }
            JobResult result{JobOutcome::Stale, kNeutral};
            // A short one-shot settling wait avoids reading the old DWM
            // frame immediately after foreground changes. It is cancellable
            // and only the worker waits, never the Explorer UI.
            const auto now = GetTickCount64();
            if (job->notBefore > now &&
                ColorEpochMatches(job->selectionEpoch)) {
                std::unique_lock lock(mutex_);
                condition_.wait_for(
                    lock,
                    std::chrono::milliseconds(std::min<ULONGLONG>(
                        kColorSettleMs, job->notBefore - now)),
                    [&] {
                        return stopping_ ||
                               job->cancelled.load(std::memory_order_relaxed) ||
                               !ColorEpochMatches(job->selectionEpoch);
                    });
            }
            if (Latest(job) && ColorEpochMatches(job->selectionEpoch))
                try {
                    result = calculate_(*job);
                } catch (...) {
                    result.outcome = JobOutcome::Failed;
                }
            {
                // Selection changes and result publication are serialized:
                // an A->B->A switch still rejects the earlier generation.
                std::lock_guard generationLock(colorSelectionGate);
                std::lock_guard workerLock(mutex_);
                auto current = latest_.find(job->bar);
                const bool latest =
                    !stopping_ && current != latest_.end() &&
                    current->second == job &&
                    !job->cancelled.load(std::memory_order_relaxed);
                if (latest && ColorEpochMatches(job->selectionEpoch)) {
                    if (result.outcome == JobOutcome::Ready)
                        book_.Complete(job->key, job->token, result.palette,
                                       GetTickCount64());
                    else if (result.outcome == JobOutcome::Stale)
                        book_.DeferStale(job->key, job->token,
                                         GetTickCount64());
                    else
                        book_.Complete(job->key, job->token, std::nullopt,
                                       GetTickCount64());
                } else
                    CancelBook(
                        job);  // no stale backoff for a user focus switch
            }
            {
                std::lock_guard lock(mutex_);
                auto i = latest_.find(job->bar);
                if (i != latest_.end() && i->second == job)
                    latest_.erase(i);
            }
        }
    }

   public:
    explicit SamplingWorker(
        PaletteBook& book,
        std::function<JobResult(const SampleJob&)> fn = CalculateJob)
        : book_(book), calculate_(std::move(fn)), thread_([this] { Run(); }) {}
    SamplingWorker(const SamplingWorker&) = delete;
    SamplingWorker& operator=(const SamplingWorker&) = delete;
    ~SamplingWorker() { Shutdown(); }
    bool Submit(JobPtr job) {
        JobPtr previous;
        try {
            std::lock_guard lock(mutex_);
            if (stopping_)
                return false;
            auto it = latest_.find(job->bar);
            if (it != latest_.end()) {
                previous = it->second;
                previous->cancelled.store(true, std::memory_order_relaxed);
                queue_.erase(
                    std::remove(queue_.begin(), queue_.end(), previous),
                    queue_.end());
                latest_.erase(it);
            }
            if (queue_.size() >= 8) {
                // The old claim must still be retired outside the mutex.
                job->cancelled.store(true, std::memory_order_relaxed);
            } else {
                latest_[job->bar] = job;
                queue_.push_back(job);
                condition_.notify_all();
            }
        } catch (...) {
            job->cancelled.store(true, std::memory_order_relaxed);
        }
        CancelBook(previous);
        return !job->cancelled.load(std::memory_order_relaxed);
    }
    void Cancel(HWND bar) {
        JobPtr old;
        {
            std::lock_guard lock(mutex_);
            auto it = latest_.find(bar);
            if (it == latest_.end())
                return;
            old = it->second;
            old->cancelled.store(true, std::memory_order_relaxed);
            queue_.erase(std::remove(queue_.begin(), queue_.end(), old),
                         queue_.end());
            latest_.erase(it);
        }
        CancelBook(old);
        condition_.notify_all();
    }
    void Shutdown() {
        // Swap existing ownership rather than allocating a vector while
        // the DLL is being disabled.
        decltype(latest_) canceled;
        {
            std::lock_guard lock(mutex_);
            if (!stopping_) {
                stopping_ = true;
                for (auto& [bar, job] : latest_)
                    job->cancelled.store(true, std::memory_order_relaxed);
                canceled.swap(latest_);
                queue_.clear();
            }
        }
        for (auto& [bar, job] : canceled)
            CancelBook(job);
        condition_.notify_all();
        if (thread_.joinable())
            thread_.join();
    }
};
// Raw pointer intentionally: explicit normal mod unload stops and joins the
// worker; process teardown itself must not join a thread under loader lock.
std::mutex workerMutex;
SamplingWorker* sampleWorker = nullptr;
std::atomic<bool> workerClosing{false};
bool SubmitSample(const Candidate& c,
                  HWND bar,
                  uint64_t key,
                  uint64_t token) try {
    if (workerClosing.load(std::memory_order_acquire))
        return false;
    const uint64_t birth = ProcessBirth(c.pid);
    if (!birth || !windowIdentities.Matches(c.hwnd, c.pid, birth, key))
        return false;
    const auto stamp = ReadColorSelectionStamp(GetTickCount64());
    auto job = std::make_shared<SampleJob>();
    job->bar = bar;
    job->target = c.hwnd;
    job->monitor = c.monitor;
    job->pid = c.pid;
    job->processBirth = birth;
    job->key = key;
    job->token = token;
    job->allowUnderlying = !c.foreground;
    job->selectionEpoch = stamp.epoch;
    job->notBefore = stamp.notBefore;
    std::lock_guard lock(workerMutex);
    if (workerClosing.load(std::memory_order_acquire))
        return false;
    if (!sampleWorker)
        sampleWorker = new SamplingWorker(appPalettes);
    return sampleWorker->Submit(std::move(job));
} catch (...) {
    return false;
}
void CancelSample(HWND bar) {
    std::lock_guard lock(workerMutex);
    if (sampleWorker)
        sampleWorker->Cancel(bar);
}
void StopAllSamples() {
    workerClosing.store(true, std::memory_order_release);
    SamplingWorker* old = nullptr;
    {
        std::lock_guard lock(workerMutex);
        std::swap(old, sampleWorker);
    }
    delete old;
}

using FrameRef = winrt::weak_ref<wux::FrameworkElement>;
bool SystemPrefersLightTaskbar() {
    DWORD value = 0, size = sizeof(value);
    return RegGetValueW(
               HKEY_CURRENT_USER,
               L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
               L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &value,
               &size) == ERROR_SUCCESS &&
           value != 0;
}
bool NativeTaskbarLight(const wux::FrameworkElement& frame) {
    try {
        if (frame) {
            const auto theme = frame.ActualTheme();
            if (theme == wux::ElementTheme::Light)
                return true;
            if (theme == wux::ElementTheme::Dark)
                return false;
        }
    } catch (...) {
    }
    return SystemPrefersLightTaskbar();
}
struct Surface {
    FrameRef frame;
    wux::FrameworkElement::ActualThemeChanged_revoker nativeThemeChanged;
    uint64_t frameId = 0;
    bool retired = false;
    winrt::weak_ref<controls::Grid> grid;
    controls::Border panel{nullptr};
    winrt::weak_ref<controls::Border> backgroundHost;
    IInspectable originalBackgroundLocal{nullptr};
    media::LinearGradientBrush brush{nullptr};
    std::array<media::GradientStop, 6> stops{nullptr, nullptr, nullptr,
                                             nullptr, nullptr, nullptr};
    HWND taskbar{};
    bool ownsBackground = false, reportedMissing = false,
         backgroundYielded = false;
    bool lastShown = false;
    Palette lastColors = kNeutral;
    double lastOpacity = -1.;
};
enum class LayoutKind { None, Center, Tray, OptionalAugmented, OptionalNative };
struct LayoutPart {
    uint64_t id{};
    LayoutKind kind = LayoutKind::None;
    FrameRef element;
    bool retired = false, hasLast = false;
    IslandRect last{};
    ULONGLONG lastProbe{};
    wux::FrameworkElement::LayoutUpdated_revoker changed;
};
struct OptionalPlate {
    controls::Border border{nullptr};
    IslandRect last{};
    double radius = -1;
};
struct ResponsiveRoot {
    winrt::weak_ref<wux::XamlRoot> root;
    winrt::weak_ref<controls::Grid> grid;
    controls::Canvas canvas{nullptr};
    std::vector<OptionalPlate> plates;
    wux::XamlRoot::Changed_revoker rootChanged;
    HWND widget{};
    int lastExtra = 0;
    bool scanned = false;
};

struct State {
    std::vector<std::shared_ptr<Surface>> surfaces;
    std::vector<std::shared_ptr<LayoutPart>> parts;
    std::vector<std::shared_ptr<ResponsiveRoot>> layouts;
    std::unordered_map<HWND, MonitorPalette> palettes;
    std::unordered_map<HMONITOR, Candidate> choices;
    std::unordered_set<HMONITOR> fullscreenBlocked, selectionAmbiguous;
    SelectionRetryBudget selectionRetries;
    Options options = CurrentOptions();
    Foreground foreground{};
    wux::DispatcherTimer timer{nullptr};
    wux::DispatcherTimer::Tick_revoker tickRevoker;
    std::vector<HWINEVENTHOOK> hooks;
    ULONGLONG timerDue{}, nextHealth{}, nextLayoutHealth{};
    bool layoutDirty = true, registered = false;
    bool stopping = false, busy = false, dirty = true, timerArmed = false;
};
// Explicit UI-thread cleanup, not TLS destruction under the loader lock.
thread_local State* state = nullptr;
std::atomic<bool> moduleEnabled{true};
std::atomic<unsigned> activeStates{0};

bool FullWidth(const wux::FrameworkElement& e, const wux::XamlRoot& root) {
    if (!e || !root || e.XamlRoot() != root)
        return false;
    auto s = root.Size();
    return s.Width >= 200 && s.Height > 0 && e.ActualWidth() >= s.Width * .95 &&
           e.ActualWidth() <= s.Width * 1.06 &&
           e.ActualHeight() >= s.Height * .60 &&
           e.ActualHeight() <= s.Height * 1.30;
}
bool BarUsesUiThread(HWND bar, DWORD uiThread) {
    if (GetWindowThreadProcessId(bar, nullptr) == uiThread)
        return true;
    struct Ctx {
        DWORD tid;
        bool matched = false;
    };
    Ctx ctx{uiThread, false};
    EnumChildWindows(
        bar,
        [](HWND h, LPARAM param) -> BOOL {
            auto& c = *reinterpret_cast<Ctx*>(param);
            WCHAR name[128]{};
            if (GetWindowThreadProcessId(h, nullptr) == c.tid &&
                GetClassNameW(h, name, ARRAYSIZE(name)) &&
                (wcsstr(name, L"DesktopWindowContentBridge") ||
                 wcsstr(name, L"DesktopChildSiteBridge") ||
                 wcsstr(name, L"DesktopWindowXamlSource"))) {
                c.matched = true;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&ctx));
    return ctx.matched;
}
HWND MatchTaskbar(const wux::XamlRoot& root) {
    auto size = root.Size();
    double scale = root.RasterizationScale();
    struct Match {
        double width, height, scale;
        HWND bar{}, threadBar{};
        int count = 0, threadCount = 0;
        DWORD uiThread = GetCurrentThreadId();
    };
    Match m{size.Width * scale, size.Height * scale, scale};
    EnumWindows(
        [](HWND h, LPARAM l) -> BOOL {
            auto& m = *reinterpret_cast<Match*>(l);
            if (!TaskbarClass(h))
                return TRUE;
            RECT r{};
            if (!PhysicalRect(h, r))
                return TRUE;
            if (std::abs((r.right - r.left) - m.width) > 8 ||
                std::abs((r.bottom - r.top) - m.height) > 8)
                return TRUE;
            UINT dpi = GetDpiForWindow(h);
            if (dpi && std::abs(dpi / 96. - m.scale) > .08)
                return TRUE;
            m.bar = h;
            ++m.count;
            if (BarUsesUiThread(h, m.uiThread)) {
                m.threadBar = h;
                ++m.threadCount;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&m));
    // Exact geometry wins. Identical monitor geometries are only matched if
    // a single candidate actually owns this XAML UI thread; never guess.
    if (m.count == 1)
        return m.bar;
    return m.threadCount == 1 ? m.threadBar : nullptr;
}
bool TransparentHost(const controls::Border& host) {
    auto b = host.Background();
    if (!b || b.Opacity() <= .005)
        return true;
    if (auto solid = b.try_as<media::SolidColorBrush>())
        return solid.Color().A == 0;
    return false;
}
std::optional<IInspectable> RestorableTransparentHost(
    const controls::Border& host) {
    try {
        if (!host || !TransparentHost(host))
            return std::nullopt;
        const auto prop = controls::Border::BackgroundProperty();
        if (host.GetBindingExpression(prop))
            return std::nullopt;
        const auto local = host.ReadLocalValue(prop);
        // TemplateBinding may read as an ambiguous null or BindingExpressionBase;
        // never overwrite it. Only UnsetValue (ClearValue on restore) or a real
        // direct local brush is restorable by documented dependency properties.
        if (!local || local.try_as<wux::Data::BindingExpressionBase>())
            return std::nullopt;
        if (local != wux::DependencyProperty::UnsetValue() &&
            !local.try_as<media::Brush>())
            return std::nullopt;
        return local;
    } catch (...) {
        return std::nullopt;
    }
}
void CreateBrush(Surface& s) {
    if (s.brush)
        return;
    s.brush = media::LinearGradientBrush();
    s.brush.StartPoint(Point{0, 0});
    s.brush.EndPoint(Point{1, 0});
    constexpr float offsets[] = {0.f, .14f, .38f, .62f, .86f, 1.f};
    for (size_t i = 0; i < 6; i++) {
        s.stops[i] = media::GradientStop();
        s.stops[i].Offset(offsets[i]);
        s.stops[i].Color(ui::Color{255, 30, 30, 34});
        s.brush.GradientStops().Append(s.stops[i]);
    }
    s.brush.Opacity(.95);
}
void Paint(Surface& s, const Palette& c) {
    CreateBrush(s);
    constexpr size_t ix[] = {0, 0, 1, 2, 3, 3};
    for (size_t i = 0; i < 6; i++) {
        auto rgb = c[ix[i]];
        s.stops[i].Color(
            ui::Color{255, (uint8_t)rgb.r, (uint8_t)rgb.g, (uint8_t)rgb.b});
    }
    s.lastColors = c;
}
void RestoreHost(Surface& s) {
    if (!s.ownsBackground)
        return;
    s.ownsBackground = false;
    try {
        if (auto host = s.backgroundHost.get()) {
            // Never overwrite a replacement made by Windows/another mod.
            if (host.Background() == s.brush) {
                auto prop = controls::Border::BackgroundProperty();
                if (s.originalBackgroundLocal ==
                    wux::DependencyProperty::UnsetValue())
                    host.ClearValue(prop);
                else
                    host.SetValue(prop, s.originalBackgroundLocal);
            }
        }
    } catch (...) {
        Wh_Log(L"Panel Islands: background restore failed");
    }
    s.originalBackgroundLocal = nullptr;
}
void ReleaseSurface(Surface& s) {
    RestoreHost(s);
    if (s.panel) {
        try {
            // The visual Parent property may temporarily be null in a detached
            // or retemplating XAML subtree. The recorded owner is sufficient
            // to remove our exact child by identity even in that state.
            bool removed = false;
            if (auto owner = s.grid.get()) {
                uint32_t index = 0;
                if (owner.Children().IndexOf(s.panel, index)) {
                    owner.Children().RemoveAt(index);
                    removed = true;
                }
            }
            if (!removed)
                if (auto parent = s.panel.Parent().try_as<controls::Grid>()) {
                    uint32_t index = 0;
                    if (parent.Children().IndexOf(s.panel, index))
                        parent.Children().RemoveAt(index);
                }
        } catch (...) {
            Wh_Log(L"Panel Islands: own panel removal failed");
        }
    }
    s.panel = nullptr;
    s.grid = nullptr;
    s.backgroundHost = nullptr;
    s.brush = nullptr;
    for (auto& stop : s.stops)
        stop = nullptr;
    s.taskbar = nullptr;
    s.lastShown = false;
    s.lastOpacity = -1.;
    s.backgroundYielded = false;
}
bool AttachSurface(Surface& s,
                   const wux::FrameworkElement& frame,
                   const wux::XamlRoot& root,
                   HWND bar) {
    // Prefer a noninteractive, owned Border behind the native children. No
    // HWND overlay or Z-order tricks. A known full-width DockLike container
    // Border is a fallback only if its original background is transparent.
    controls::Grid foundGrid{nullptr};
    controls::Border foundBorder{nullptr};
    auto cur = media::VisualTreeHelper::GetParent(frame);
    for (int hop = 0; cur && hop < 16; hop++) {
        if (auto grid = cur.try_as<controls::Grid>();
            grid && FullWidth(grid, root)) {
            foundGrid = grid;
            break;
        }
        if (auto b = cur.try_as<controls::Border>();
            b && FullWidth(b, root) && RestorableTransparentHost(b)) {
            auto parent = media::VisualTreeHelper::GetParent(b);
            auto grand =
                parent ? media::VisualTreeHelper::GetParent(parent) : nullptr;
            if (parent && grand &&
                parent.try_as<controls::ScrollContentPresenter>() &&
                grand.try_as<controls::ScrollViewer>())
                foundBorder = b;
        }
        cur = media::VisualTreeHelper::GetParent(cur);
    }
    if (!foundGrid && !foundBorder) {
        if (!s.reportedMissing) {
            Wh_Log(
                L"Panel Islands: no validated full-width root host; adaptive background left unchanged");
            s.reportedMissing = true;
        }
        return false;
    }
    CreateBrush(s);
    if (foundGrid) {
        controls::Border p;
        p.Name(L"PanelIslandsAdaptiveBehindNative");
        p.IsHitTestVisible(false);
        p.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
        p.VerticalAlignment(wux::VerticalAlignment::Stretch);
        p.Background(s.brush);
        p.Opacity(0.);
        controls::Grid::SetColumnSpan(
            p, (int32_t)std::max(1u, foundGrid.ColumnDefinitions().Size()));
        controls::Grid::SetRowSpan(
            p, (int32_t)std::max(1u, foundGrid.RowDefinitions().Size()));
        s.panel = p;
        s.grid = winrt::make_weak(foundGrid);
        foundGrid.Children().InsertAt(0, p);
        Wh_Log(
            L"Panel Islands: noninteractive native XAML gradient host ready");
    } else {
        s.backgroundHost = winrt::make_weak(foundBorder);
        Wh_Log(
            L"Panel Islands: validated native transparent container background ready");
    }
    s.taskbar = bar;
    s.reportedMissing = false;
    return true;
}
void ShowSurface(Surface& s,
                 const MonitorPalette& p,
                 const Options& options = Options{}) {
    const double opacity =
        (p.gray ? options.desktopOpacity : options.gradientOpacity) / 100.;
    if (p.active && s.brush && std::abs(s.lastOpacity - opacity) > .001) {
        s.brush.Opacity(opacity);
        s.lastOpacity = opacity;
    }
    if (s.panel) {
        if (p.active && (s.lastColors != p.shown || !s.lastShown))
            Paint(s, p.shown);
        if (s.lastShown != p.active)
            s.panel.Opacity(p.active ? 1. : 0.);
        s.lastShown = p.active;
        return;
    }
    auto host = s.backgroundHost.get();
    if (!host || s.backgroundYielded)
        return;
    if (!p.active) {
        RestoreHost(s);
        s.lastShown = false;
        return;
    }
    if (s.ownsBackground && host.Background() != s.brush) {
        // The native host changed its own property; yield rather than fight it.
        s.ownsBackground = false;
        s.originalBackgroundLocal = nullptr;
        s.lastShown = false;
        s.backgroundYielded = true;
        return;
    }
    if (!s.ownsBackground) {
        auto original = RestorableTransparentHost(host);
        if (!original) {
            s.backgroundYielded = true;
            return;
        }
        s.originalBackgroundLocal = *original;
        Paint(s, p.shown);
        host.Background(s.brush);
        s.ownsBackground = true;
    } else if (s.lastColors != p.shown)
        Paint(s, p.shown);
    s.lastShown = true;
}
void MarkDirty(State& st, ULONGLONG delay = kEventDelayMs);
void MarkLayoutDirty(State& st);

std::optional<IslandRect> ElementBounds(const wux::FrameworkElement& element,
                                        const wux::XamlRoot& root) {
    try {
        if (!element || !root || element.XamlRoot() != root || !root.Content())
            return std::nullopt;
        auto cur = element.as<wux::DependencyObject>();
        bool attached = false;
        for (int hop = 0; cur && hop < 24; hop++) {
            if (auto ui = cur.try_as<wux::UIElement>();
                ui && (ui.Visibility() != wux::Visibility::Visible ||
                       ui.Opacity() < .01))
                return std::nullopt;
            if (cur == root.Content()) {
                attached = true;
                break;
            }
            cur = media::VisualTreeHelper::GetParent(cur);
        }
        if (!attached)
            return std::nullopt;
        const auto w = element.ActualWidth(), h = element.ActualHeight();
        if (w <= 2 || h <= 2)
            return std::nullopt;
        auto b = element.TransformToVisual(root.Content())
                     .TransformBounds(winrt::Windows::Foundation::Rect{
                         0, 0, (float)w, (float)h});
        IslandRect r{b.X, b.Y, b.X + b.Width, b.Y + b.Height};
        if (!r.Valid())
            return std::nullopt;
        return r;
    } catch (...) {
        return std::nullopt;
    }
}
bool HasNativeContent(const wux::FrameworkElement& element,
                      const wux::XamlRoot& root) {
    try {
        int count = media::VisualTreeHelper::GetChildrenCount(element);
        for (int i = 0; i < std::min(count, 32); i++) {
            auto child = media::VisualTreeHelper::GetChild(element, i)
                             .try_as<wux::FrameworkElement>();
            if (child && ElementBounds(child, root))
                return true;
        }
    } catch (...) {
    }
    return false;
}
LayoutKind ClassifyLayoutPart(const wux::FrameworkElement& element) {
    try {
        auto type = winrt::get_class_name(element);
        auto parent = media::VisualTreeHelper::GetParent(element);
        if (element.Name() == L"SystemTrayFrameGrid" &&
            (element.try_as<controls::Grid>() ||
             element.try_as<controls::StackPanel>()))
            return LayoutKind::Tray;
        if (element.try_as<controls::Grid>() && parent &&
            winrt::get_class_name(parent) == L"Taskbar.TaskbarBackground")
            return LayoutKind::Center;
        if (type == L"Taskbar.TaskListButtonPanel" &&
            element.Name() == L"ExperienceToggleButtonRootPanel" && parent) {
            auto pt = winrt::get_class_name(parent);
            if (pt == L"Taskbar.AugmentedEntryPointButton")
                return LayoutKind::OptionalAugmented;
            if (pt == L"Taskbar.ExperienceToggleButton") {
                // Never decorate normal Start/Search/TaskView/pinned app
                // controls inside the existing app ItemsRepeater.
                auto ancestor = parent;
                for (int hop = 0; ancestor && hop < 12; hop++) {
                    if (auto fe = ancestor.try_as<wux::FrameworkElement>();
                        fe && fe.Name() == L"TaskbarFrameRepeater")
                        return LayoutKind::None;
                    ancestor = media::VisualTreeHelper::GetParent(ancestor);
                }
                return LayoutKind::OptionalNative;
            }
        }
    } catch (...) {
    }
    return LayoutKind::None;
}
void ObserveLayoutPart(State& st,
                       uint64_t id,
                       const wux::FrameworkElement& element,
                       LayoutKind kind) {
    if (kind == LayoutKind::None || st.stopping)
        return;
    for (auto& p : st.parts)
        if (!p->retired && p->element.get() == element) {
            if (id)
                p->id = id;
            return;
        }
    auto part = std::make_shared<LayoutPart>();
    part->id = id;
    part->kind = kind;
    part->element = winrt::make_weak(element);
    std::weak_ptr<LayoutPart> weak = part;
    part->changed = element.LayoutUpdated(
        winrt::auto_revoke, [weak](auto const&, auto const&) {
            if (!moduleEnabled.load(std::memory_order_acquire) || !state ||
                state->stopping)
                return;
            auto p = weak.lock();
            if (!p || p->retired)
                return;
            const auto now = GetTickCount64();
            if (p->lastProbe && now - p->lastProbe < 100)
                return;
            p->lastProbe = now;
            try {
                auto e = p->element.get();
                auto r = e ? ElementBounds(e, e.XamlRoot()) : std::nullopt;
                if (r && (!p->hasLast || !NearRect(*r, p->last))) {
                    p->last = *r;
                    p->hasLast = true;
                    MarkLayoutDirty(*state);
                } else if (!r && p->hasLast) {
                    p->hasLast = false;
                    MarkLayoutDirty(*state);
                }
            } catch (...) {
            }
        });
    st.parts.push_back(std::move(part));
    MarkLayoutDirty(st);
}
void ScanRootParts(State& st, const wux::XamlRoot& root) {
    // First attach only: bounded traversal of this native XAML root. New
    // elements are subsequently observed through normal diagnostics events.
    if (!root || !root.Content())
        return;
    std::vector<wux::DependencyObject> pending;
    pending.push_back(root.Content());
    for (size_t i = 0; i < pending.size() && i < 512; i++) {
        auto cur = pending[i];
        if (auto fe = cur.try_as<wux::FrameworkElement>()) {
            auto kind = ClassifyLayoutPart(fe);
            if (kind != LayoutKind::None)
                ObserveLayoutPart(st, 0, fe, kind);
        }
        int n = media::VisualTreeHelper::GetChildrenCount(cur);
        for (int j = 0; j < n && pending.size() < 512; j++)
            pending.push_back(media::VisualTreeHelper::GetChild(cur, j));
    }
}
bool PublishRootNumber(const wux::XamlRoot& root,
                       const std::wstring& name,
                       double number) {
    // Only our reserved root-scope style variable is published. No native
    // Tag, dependency property or subtree is written to carry this value.
    if (!moduleEnabled.load(std::memory_order_acquire) || !root ||
        !std::isfinite(number))
        return false;
    StyleVariableStatePin pin;
    auto* entry = GetStyleVariableState(root);
    if (!entry)
        return false;
    auto hold = entry->shared_from_this();
    auto& captures = entry->variables[name];
    constexpr ElementId owner = ElementId::PanelIslandsComputed;
    StyleVariableValue value{FormatDoubleInvariant(number), number, true};
    if (captures.empty()) {
        captures.push_back({owner, std::move(value)});
        PropagateStyleVariableChange(entry, name, std::nullopt);
        return true;
    }
    if (captures.size() != 1 || captures.front().elementId != owner)
        return false;
    if (captures.front().value.numeric &&
        std::abs(*captures.front().value.numeric - number) < .1)
        return true;
    SetStyleVariableIfChangedAndPropagate(entry, name, owner, std::move(value));
    return true;
}
void ReleaseOptionalCanvas(ResponsiveRoot& layout) {
    if (layout.canvas)
        try {
            auto owner = layout.grid.get();
            uint32_t index = 0;
            if (owner && owner.Children().IndexOf(layout.canvas, index))
                owner.Children().RemoveAt(index);
            else if (auto p = layout.canvas.Parent().try_as<controls::Grid>();
                     p && p.Children().IndexOf(layout.canvas, index))
                p.Children().RemoveAt(index);
        } catch (...) {
        }
    layout.plates.clear();
    layout.canvas = nullptr;
    layout.grid = nullptr;
}
controls::Grid FindLayoutHost(const wux::FrameworkElement& frame,
                              const wux::XamlRoot& root) {
    if (!frame || !root)
        return nullptr;
    auto cur = media::VisualTreeHelper::GetParent(frame);
    for (int hop = 0; cur && hop < 16; hop++) {
        if (auto grid = cur.try_as<controls::Grid>();
            grid && FullWidth(grid, root)) {
            auto bounds = ElementBounds(grid, root);
            auto size = root.Size();
            if (bounds && std::abs(bounds->l) < 1 && std::abs(bounds->t) < 1 &&
                std::abs(bounds->Width() - size.Width) < 1 &&
                std::abs(bounds->Height() - size.Height) < 1)
                return grid;
        }
        cur = media::VisualTreeHelper::GetParent(cur);
    }
    return nullptr;
}
bool EnsureOptionalCanvas(ResponsiveRoot& layout,
                          const wux::FrameworkElement& frame,
                          const wux::XamlRoot& root) {
    auto grid = FindLayoutHost(frame, root);
    if (!grid)
        return false;
    uint32_t index = 0;
    if (layout.canvas && layout.grid.get() == grid &&
        grid.Children().IndexOf(layout.canvas, index))
        return true;
    ReleaseOptionalCanvas(layout);
    controls::Canvas canvas;
    canvas.IsHitTestVisible(false);
    canvas.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
    canvas.VerticalAlignment(wux::VerticalAlignment::Stretch);
    controls::Grid::SetColumnSpan(
        canvas, (int32_t)std::max(1u, grid.ColumnDefinitions().Size()));
    controls::Grid::SetRowSpan(
        canvas, (int32_t)std::max(1u, grid.RowDefinitions().Size()));
    // Behind all native content; if our gradient exists it remains the
    // bottom layer. Canvas children never feed into the native measure.
    uint32_t position = 0;
    if (grid.Children().Size()) {
        if (auto fe = grid.Children().GetAt(0).try_as<wux::FrameworkElement>();
            fe && fe.Name() == L"PanelIslandsAdaptiveBehindNative")
            position = 1;
    }
    layout.canvas = canvas;
    layout.grid = winrt::make_weak(grid);
    grid.Children().InsertAt(position, canvas);
    return true;
}
void UpdateOptionalCanvas(ResponsiveRoot& layout,
                          const wux::FrameworkElement& frame,
                          const wux::XamlRoot& root,
                          const std::vector<IslandRect>& groups,
                          double radius) {
    if (groups.empty()) {
        ReleaseOptionalCanvas(layout);
        return;
    }
    if (!EnsureOptionalCanvas(layout, frame, root)) {
        ReleaseOptionalCanvas(layout);
        return;
    }
    while (layout.plates.size() > groups.size()) {
        auto& plate = layout.plates.back();
        uint32_t idx = 0;
        if (layout.canvas.Children().IndexOf(plate.border, idx))
            layout.canvas.Children().RemoveAt(idx);
        layout.plates.pop_back();
    }
    while (layout.plates.size() < groups.size()) {
        OptionalPlate plate;
        plate.border = controls::Border();
        // Tag belongs to our own decorative element; the native weather or
        // other eligible button is never tagged or recolored.
        plate.border.Tag(
            winrt::box_value(winrt::hstring(L"PanelIslandsOptionalBackplate")));
        plate.border.IsHitTestVisible(false);
        plate.border.BorderThickness(wux::Thickness{1, 1, 1, 1});
        plate.border.BorderBrush(
            media::SolidColorBrush(ui::Color{80, 122, 120, 125}));
        // The theme rule replaces this safe fallback with the same native
        // WindhawkBlur material as the other islands.
        const bool light = NativeTaskbarLight(frame);
        const auto alpha = static_cast<uint8_t>(
            (CurrentOptions().islandOpacity * 255 + 50) / 100);
        plate.border.Background(
            media::SolidColorBrush(light ? ui::Color{alpha, 194, 196, 201}
                                         : ui::Color{alpha, 41, 41, 45}));
        plate.border.BackgroundSizing(
            controls::BackgroundSizing::InnerBorderEdge);
        layout.plates.push_back(std::move(plate));
        layout.canvas.Children().Append(layout.plates.back().border);
    }
    for (size_t i = 0; i < groups.size(); i++) {
        auto& plate = layout.plates[i];
        auto r = groups[i];
        const double corner =
            std::min({radius, r.Width() / 2., r.Height() / 2.});
        if (!plate.last.Valid() || !NearRect(plate.last, r, .25)) {
            controls::Canvas::SetLeft(plate.border, r.l);
            controls::Canvas::SetTop(plate.border, r.t);
            plate.border.Width(r.Width());
            plate.border.Height(r.Height());
            plate.last = r;
        }
        if (std::abs(plate.radius - corner) > .25) {
            plate.border.CornerRadius(
                wux::CornerRadius{corner, corner, corner, corner});
            plate.radius = corner;
        }
    }
}
double AppliedTrayPadding(const wux::FrameworkElement& tray) {
    if (auto grid = tray.try_as<controls::Grid>())
        return grid.Padding().Left;
    if (auto panel = tray.try_as<controls::StackPanel>())
        return panel.Padding().Left;
    return 0.;
}
void UpdateResponsiveLayout(State& st) {
    if (!moduleEnabled.load(std::memory_order_acquire) || st.stopping)
        return;
    std::vector<std::pair<wux::XamlRoot, wux::FrameworkElement>> roots;
    for (auto& surf : st.surfaces) {
        if (surf->retired)
            continue;
        auto frame = surf->frame.get();
        auto root = frame ? frame.XamlRoot() : nullptr;
        if (root &&
            std::none_of(roots.begin(), roots.end(),
                         [&](const auto& item) { return item.first == root; }))
            roots.emplace_back(root, frame);
    }
    for (auto it = st.layouts.begin(); it != st.layouts.end();) {
        auto root = (*it)->root.get();
        if (!root ||
            std::none_of(roots.begin(), roots.end(), [&](const auto& item) {
                return item.first == root;
            })) {
            (*it)->rootChanged.revoke();
            ReleaseOptionalCanvas(**it);
            if (root)
                PublishRootNumber(root, L"PITrayExtra", 0);
            it = st.layouts.erase(it);
        } else
            ++it;
    }
    for (const auto& [root, frame] : roots) {
        std::shared_ptr<ResponsiveRoot> layout;
        for (auto& candidate : st.layouts)
            if (candidate->root.get() == root) {
                layout = candidate;
                break;
            }
        if (!layout) {
            layout = std::make_shared<ResponsiveRoot>();
            layout->root = winrt::make_weak(root);
            layout->rootChanged =
                root.Changed(winrt::auto_revoke, [](auto const&, auto const&) {
                    if (moduleEnabled.load(std::memory_order_acquire) &&
                        state && !state->stopping) {
                        MarkLayoutDirty(*state);
                        if (state->options.HasSurface())
                            MarkDirty(*state);
                    }
                });
            st.layouts.push_back(layout);
        }
        if (!layout->scanned) {
            layout->scanned = true;
            ScanRootParts(st, root);
        }
        IslandRect center{}, tray{};
        wux::FrameworkElement trayElement{nullptr};
        std::vector<OptionalBounds> optional;
        for (auto& part : st.parts) {
            if (part->retired)
                continue;
            auto element = part->element.get();
            if (!element || element.XamlRoot() != root)
                continue;
            auto bound = ElementBounds(element, root);
            if (!bound)
                continue;
            if (part->kind == LayoutKind::Center &&
                (!center.Valid() || bound->Width() > center.Width()))
                center = *bound;
            if (part->kind == LayoutKind::Tray &&
                (!tray.Valid() || bound->Width() > tray.Width())) {
                tray = *bound;
                trayElement = element;
            }
            if ((part->kind == LayoutKind::OptionalAugmented ||
                 part->kind == LayoutKind::OptionalNative) &&
                HasNativeContent(element, root))
                optional.push_back(
                    {*bound, part->kind == LayoutKind::OptionalAugmented});
        }
        auto bar = MatchTaskbar(root);
        MONITORINFO mi{sizeof(mi)};
        auto mon =
            bar ? MonitorFromWindow(bar, MONITOR_DEFAULTTONULL) : nullptr;
        const auto size = root.Size();
        int extra = 0;
        layout->widget = nullptr;
        const bool supported = bar && mon && PhysicalMonitorInfo(mon, mi) &&
                               BottomTaskbar(bar, mi);
        if (supported && trayElement && center.Valid() &&
            st.options.extensionCap > 0) {
            if (auto widget = FindBatteryWidget(bar, root.RasterizationScale(),
                                                size.Width, size.Height)) {
                layout->widget = widget->hwnd;
                extra = DesiredTrayExtra(
                    center, tray, AppliedTrayPadding(trayElement), widget->rect,
                    st.options.extensionCap, size.Width);
                // Quantize in DIP; a one-DIP drift caused by fractional scale
                // must not create a perpetual measure/reapply loop.
                if (extra > 0 && layout->lastExtra > 0 &&
                    std::abs(extra - layout->lastExtra) <= 1 &&
                    extra > layout->lastExtra)
                    extra = layout->lastExtra;
            }
        }
        PublishRootNumber(root, L"PITrayExtra", extra);
        layout->lastExtra = extra;
        // Read the native theme, never set RequestedTheme or foreground.
        PublishRootNumber(root, L"PILightTheme",
                          NativeTaskbarLight(frame) ? 1 : 0);
        auto separate =
            supported && st.options.optionalLeft
                ? SeparateOptionalGroups(std::move(optional), center, tray,
                                         size.Width, size.Height)
                : std::vector<IslandRect>{};
        UpdateOptionalCanvas(
            *layout, frame, root, separate,
            SharedIslandRadius(center, tray, st.options.roundness));
    }
    for (auto it = st.parts.begin(); it != st.parts.end();) {
        if ((*it)->retired || !(*it)->element.get()) {
            (*it)->changed.revoke();
            it = st.parts.erase(it);
        } else
            ++it;
    }
}
void StopResponsiveLayout(State& st) {
    for (auto& part : st.parts)
        try {
            part->changed.revoke();
        } catch (...) {
        }
    st.parts.clear();
    for (auto& layout : st.layouts) {
        try {
            layout->rootChanged.revoke();
        } catch (...) {
        }
        ReleaseOptionalCanvas(*layout);
    }
    st.layouts.clear();
    // The upstream XAML engine restores its own native property values.
    // Never publish new computed variables during native uninitialization.
}

void Stop();
void Tick();
bool IsTracked(const State& st, HWND h) {
    return std::any_of(st.choices.begin(), st.choices.end(),
                       [&](const auto& item) { return item.second.hwnd == h; });
}
// Coalesced one-shot dispatcher scheduling. A flood of window events cannot
// postpone an already-earlier wake or force repeated color sampling.
ULONGLONG RequestedDeadline(bool armed,
                            ULONGLONG existing,
                            ULONGLONG now,
                            ULONGLONG delay) {
    const ULONGLONG due = now + std::max<ULONGLONG>(20, delay);
    return armed ? std::min(existing, due) : due;
}
void Arm(State& st, ULONGLONG delay) {
    if (st.stopping || !st.timer || st.busy)
        return;
    const ULONGLONG now = GetTickCount64();
    const auto due = RequestedDeadline(st.timerArmed, st.timerDue, now, delay);
    if (st.timerArmed && due == st.timerDue)
        return;
    st.timer.Stop();
    st.timerDue = due;
    st.timerArmed = true;
    st.timer.Interval(std::chrono::milliseconds(
        std::max<ULONGLONG>(20, due > now ? due - now : 20)));
    st.timer.Start();
}
void MarkDirty(State& st, ULONGLONG delay) {
    if (st.stopping || !st.options.HasSurface())
        return;
    st.dirty = true;
    if (!st.busy)
        Arm(st, delay);
}
void MarkLayoutDirty(State& st) {
    if (st.stopping)
        return;
    st.layoutDirty = true;
    if (!st.busy)
        Arm(st, 120);
}
bool TrackedWidget(const State& st, HWND hwnd) {
    return std::any_of(
        st.layouts.begin(), st.layouts.end(),
        [&](const auto& layout) { return layout->widget == hwnd; });
}
bool PossiblyMaximized(HWND h) {
    if (IsZoomed(h))
        return true;
    HMONITOR monitor = MonitorFromWindow(h, MONITOR_DEFAULTTONULL);
    MONITORINFO mi{sizeof(mi)};
    RECT r{};
    return monitor && GetMonitorInfoW(monitor, &mi) && GetWindowRect(h, &r) &&
           CoverageFromRects(r, mi, false) != Coverage::Other;
}
void CALLBACK WindowEvent(HWINEVENTHOOK,
                          DWORD event,
                          HWND hwnd,
                          LONG idObject,
                          LONG idChild,
                          DWORD,
                          DWORD) noexcept {
    try {
        auto* st = state;
        if (!st || st->stopping)
            return;
        if (!moduleEnabled.load(std::memory_order_acquire)) {
            Stop();
            return;
        }
        if (event == EVENT_SYSTEM_FOREGROUND ||
            event == EVENT_SYSTEM_DESKTOPSWITCH ||
            event == EVENT_SYSTEM_MINIMIZESTART ||
            event == EVENT_SYSTEM_MINIMIZEEND ||
            event == EVENT_SYSTEM_MOVESIZEEND) {
            if (st->options.HasSurface())
                NoteColorSelectionEvent(GetTickCount64());
            MarkDirty(*st, 20);
            return;
        }
        if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF || !hwnd)
            return;
        const bool tracked = IsTracked(*st, hwnd);
        if (event == EVENT_OBJECT_DESTROY) {
            const auto key = windowIdentities.Retire(hwnd);
            if (key) {
                appPalettes.Forget(key);
                NoteColorSelectionEvent(GetTickCount64());
            }
            if (tracked)
                MarkDirty(*st, 20);
            if (TrackedWidget(*st, hwnd))
                MarkLayoutDirty(*st);
            return;
        }
        if (TaskbarClass(hwnd)) {
            MarkLayoutDirty(*st);
            if (st->options.HasSurface() &&
                event == EVENT_OBJECT_LOCATIONCHANGE)
                MarkDirty(*st);
            return;
        }
        if (TrackedWidget(*st, hwnd) || ExactBatteryClass(hwnd)) {
            MarkLayoutDirty(*st);
            return;
        }
        if (GetAncestor(hwnd, GA_ROOT) != hwnd)
            return;
        if (st->options.HasSurface()) {
            const bool maximized = PossiblyMaximized(hwnd);
            if (tracked || maximized) {
                if (event == EVENT_OBJECT_SHOW || event == EVENT_OBJECT_HIDE ||
                    ((event == EVENT_OBJECT_LOCATIONCHANGE ||
                      event == EVENT_OBJECT_STATECHANGE) &&
                     tracked != maximized))
                    NoteColorSelectionEvent(GetTickCount64());
                MarkDirty(*st, (event == EVENT_OBJECT_SHOW ||
                                event == EVENT_OBJECT_HIDE)
                                   ? 20
                                   : kEventDelayMs);
            }
        }
    } catch (...) {
    }
}
void RegisterWindowEvents(State& st) {
    // Reserve before registering the first OS event, so a failed allocation
    // cannot leave an unrecorded hook which would outlive the mod.
    st.hooks.reserve(8);
    auto add = [&](DWORD from, DWORD to) {
        auto hook = SetWinEventHook(from, to, nullptr, WindowEvent, 0, 0,
                                    WINEVENT_OUTOFCONTEXT);
        if (hook)
            st.hooks.push_back(hook);
    };
    add(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND);
    add(EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND);
    add(EVENT_SYSTEM_MOVESIZEEND, EVENT_SYSTEM_MOVESIZEEND);
    add(EVENT_SYSTEM_DESKTOPSWITCH, EVENT_SYSTEM_DESKTOPSWITCH);
    add(EVENT_OBJECT_SHOW, EVENT_OBJECT_HIDE);
    add(EVENT_OBJECT_DESTROY, EVENT_OBJECT_DESTROY);
    add(EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE);
    add(EVENT_OBJECT_STATECHANGE, EVENT_OBJECT_STATECHANGE);
    // Out-of-context events are delivered on the registering XAML UI thread.
    // A low-frequency health wake remains if some events are unavailable.
    if (st.hooks.empty())
        Wh_Log(
            L"Panel Islands: event listener unavailable; health checks enabled");
}
bool ValidSurface(Surface& s, const wux::XamlRoot& root, HWND bar) {
    auto grid = s.grid.get();
    auto host = s.backgroundHost.get();
    uint32_t ownIndex = 0;
    return s.taskbar == bar &&
           ((s.panel && grid && grid.Children().IndexOf(s.panel, ownIndex) &&
             FullWidth(grid, root)) ||
            (host && FullWidth(host, root)));
}
bool RefreshDue(const State& st, ULONGLONG now) {
    if (st.foreground.kind == ForegroundKind::Popup)
        return false;
    for (const auto& [bar, p] : st.palettes)
        if (p.active && p.foreground && !p.pending && p.nextAttempt <= now)
            return true;
    return false;
}
bool ResultReady(const MonitorPalette& p, ULONGLONG now) {
    if (!p.pending)
        return false;
    auto entry = appPalettes.Lookup(p.key, now);
    return !entry || !entry->pending || entry->token != p.pendingToken;
}
bool PendingChanged(const State& st, ULONGLONG now) {
    if (st.foreground.kind == ForegroundKind::Popup)
        return false;
    for (const auto& [bar, p] : st.palettes)
        if (ResultReady(p, now))
            return true;
    return false;
}
ULONGLONG NextDelay(const State& st, ULONGLONG now, bool missing) {
    if (st.dirty && st.options.HasSurface())
        return kEventDelayMs;
    if (st.layoutDirty)
        return 120;
    ULONGLONG due = st.nextLayoutHealth ? st.nextLayoutHealth : now + kHealthMs;
    if (st.options.HasSurface())
        due = std::min(due, st.nextHealth ? st.nextHealth : now + kHealthMs);
    if (missing && st.options.HasSurface())
        due = std::min(due, now + 2000);
    if (st.options.HasSurface() && st.foreground.kind != ForegroundKind::Popup)
        for (const auto& [bar, p] : st.palettes) {
            if (p.transitionAt)
                due = std::min(due, now + kTransitionStepMs);
            if (p.pending)
                due = std::min(due, now + 40);
            else if (p.active && p.foreground && p.nextAttempt)
                due = std::min(due, p.nextAttempt);
        }
    return due > now ? due - now : 20;
}
void Tick() {
    auto* st = state;
    if (!st || st->busy)
        return;
    if (st->stopping || !moduleEnabled.load(std::memory_order_acquire)) {
        Stop();
        return;
    }
    st->busy = true;
    bool missing = false;
    try {
        // DispatcherTimer is repeating by default; stop at each callback to
        // make only explicitly requested, coalesced wakes execute.
        if (st->timer)
            st->timer.Stop();
        st->timerArmed = false;
        ULONGLONG now = GetTickCount64();
        const bool scan = st->options.HasSurface() &&
                          (st->dirty || now >= st->nextHealth ||
                           RefreshDue(*st, now) || PendingChanged(*st, now));
        const bool layoutUpdate =
            st->layoutDirty || now >= st->nextLayoutHealth || scan;
        st->dirty = false;
        st->layoutDirty = false;
        if (scan)
            st->nextHealth = now + kHealthMs;
        if (layoutUpdate)
            st->nextLayoutHealth = now + kHealthMs;
        auto surfaces = st->surfaces;
        std::unordered_set<HMONITOR> monitors;
        std::unordered_set<HWND> bars;
        struct ActiveSurface {
            std::shared_ptr<Surface> s;
            HWND bar;
            HMONITOR monitor;
        };
        std::vector<ActiveSurface> ready;
        if (st->options.HasSurface())
            for (auto& s : surfaces) {
                if (st->stopping ||
                    !moduleEnabled.load(std::memory_order_acquire))
                    break;
                try {
                    if (s->retired) {
                        ReleaseSurface(*s);
                        continue;
                    }
                    auto frame = s->frame.get();
                    auto root = frame ? frame.XamlRoot() : nullptr;
                    if (!frame || !root) {
                        ReleaseSurface(*s);
                        missing |= bool(frame);
                        continue;
                    }
                    // Transition-only wakes never repeat taskbar window enumeration.
                    HWND bar =
                        scan || !s->taskbar ? MatchTaskbar(root) : s->taskbar;
                    if (!bar || !IsWindow(bar)) {
                        ReleaseSurface(*s);
                        missing = true;
                        continue;
                    }
                    auto mon = MonitorFromWindow(bar, MONITOR_DEFAULTTONULL);
                    MONITORINFO mi{sizeof(mi)};
                    if (!mon || !PhysicalMonitorInfo(mon, mi) ||
                        !BottomTaskbar(bar, mi)) {
                        ReleaseSurface(*s);
                        continue;
                    }
                    if (!ValidSurface(*s, root, bar)) {
                        ReleaseSurface(*s);
                        if (!AttachSurface(*s, frame, root, bar)) {
                            missing = true;
                            continue;
                        }
                    }
                    monitors.insert(mon);
                    bars.insert(bar);
                    ready.push_back({s, bar, mon});
                } catch (...) {
                    ReleaseSurface(*s);
                    missing = true;
                }
            }
        if (scan && !st->stopping &&
            moduleEnabled.load(std::memory_order_acquire)) {
            st->foreground = ReadForeground();
            if (st->foreground.kind != ForegroundKind::Popup) {
                bool raced = false;
                st->choices = FindMaximized(st->foreground, monitors, nullptr,
                                            &st->fullscreenBlocked,
                                            &st->selectionAmbiguous, &raced);
                // Briefly recheck an absent/raced active window without
                // repeatedly scanning a persistently ambiguous target.
                const auto epoch =
                    colorSelectionEpoch.load(std::memory_order_acquire);
                if (st->selectionRetries.Request(
                        epoch, raced || !st->selectionAmbiguous.empty()))
                    st->dirty = true;
                if (raced) {
                    const auto current = ReadForeground();
                    if (current.kind == ForegroundKind::Popup)
                        st->foreground = current;
                }
            }
        }
        std::unordered_set<HWND> updated;
        for (const auto& item : ready) {
            if (st->stopping || !moduleEnabled.load(std::memory_order_acquire))
                break;
            auto& p = st->palettes[item.bar];
            if (updated.insert(item.bar).second) {
                const auto target = st->choices.find(item.monitor);
                const auto mode = MonitorGapMode(
                    st->foreground.kind, target != st->choices.end(),
                    st->fullscreenBlocked.contains(item.monitor),
                    st->options.adaptive,
                    st->selectionAmbiguous.contains(item.monitor));
                if (mode == GapMode::Freeze) {
                    if (p.pending)
                        CancelSample(item.bar);
                    FreezePalette(p);
                } else if (mode == GapMode::Adaptive) {
                    if (!scan && p.pending) {
                        // A completed result cannot repaint until this monitor's target is revalidated.
                        if (ResultReady(p, now))
                            st->dirty = true;
                        AdvancePalette(p, now);
                    } else {
                        const Candidate c = target->second;
                        const bool sameWindow =
                            p.activeWindow == c.hwnd && p.pid == c.pid && p.key;
                        const auto key =
                            (sameWindow && !scan)
                                ? p.key
                                : WindowPaletteKey(c.hwnd, c.pid, now);
                        if (!sameWindow || p.key != key ||
                            (p.pending && p.foreground && !c.foreground))
                            CancelSample(item.bar);
                        ResolvePalette(
                            p, c, key, now, appPalettes,
                            [&](Palette&, uint64_t token) {
                                return SubmitSample(c, item.bar, key, token)
                                           ? SampleDisposition::Pending
                                           : SampleDisposition::Failed;
                            });
                    }
                } else {
                    if (p.pending)
                        CancelSample(item.bar);
                    if (mode == GapMode::Neutral)
                        NeutralPalette(p, now);
                    else
                        DesktopPalette(p, mode == GapMode::Desktop &&
                                              st->options.desktopGray);
                }
            }
            try {
                ShowSurface(*item.s, p, st->options);
            } catch (...) {
                ReleaseSurface(*item.s);
                missing = true;
            }
        }
        if (layoutUpdate && !st->stopping &&
            moduleEnabled.load(std::memory_order_acquire))
            UpdateResponsiveLayout(*st);
        st->surfaces.erase(
            std::remove_if(
                st->surfaces.begin(), st->surfaces.end(),
                [](const auto& s) { return s->retired || !s->frame.get(); }),
            st->surfaces.end());
        for (auto i = st->palettes.begin(); i != st->palettes.end();) {
            if (!IsWindow(i->first)) {
                CancelSample(i->first);
                i = st->palettes.erase(i);
            } else {
                // A native XAML host that went away must not keep a pending
                // sampling job alive; retain only its old palette until it
                // attaches again.
                if (scan && !bars.contains(i->first)) {
                    if (i->second.pending)
                        CancelSample(i->first);
                    i->second.pending = false;
                    i->second.pendingToken = 0;
                    i->second.foreground = false;
                    i->second.lastAttemptForeground = false;
                    i->second.nextAttempt = now;
                }
                ++i;
            }
        }
        // Re-attachment after display changes gets a modest retry, not a
        // permanent fast timer. If a popup freezes, unchanged colors aren't
        // written and no pixel scan occurs.
        if (missing)
            st->nextHealth = std::min(st->nextHealth, now + 2000);
    } catch (...) {
        st->nextHealth = GetTickCount64() + 2000;
        st->nextLayoutHealth = GetTickCount64() + 2000;
        st->dirty = false;
        st->layoutDirty = false;
    }
    st->busy = false;
    if (st->stopping || !moduleEnabled.load(std::memory_order_acquire) ||
        st->surfaces.empty()) {
        Stop();
        return;
    }
    try {
        Arm(*st, NextDelay(*st, GetTickCount64(), missing));
    } catch (...) {
    }
}
void Observe(uint64_t id, const wux::FrameworkElement& element) {
    if (!moduleEnabled.load(std::memory_order_acquire))
        return;
    const bool frame =
        winrt::get_class_name(element) == L"Taskbar.TaskbarFrame";
    auto kind = frame ? LayoutKind::None : ClassifyLayoutPart(element);
    if (!frame && kind == LayoutKind::None)
        return;
    try {
        if (!state) {
            state = new State;
            state->registered = true;
            activeStates.fetch_add(1, std::memory_order_relaxed);
            state->options = CurrentOptions();
        }
        if (state->stopping)
            return;
        if (frame) {
            for (auto& s : state->surfaces)
                if (!s->retired && s->frameId == id)
                    return;
            auto s = std::make_shared<Surface>();
            s->frame = winrt::make_weak(element);
            s->frameId = id;
            try {
                s->nativeThemeChanged = element.ActualThemeChanged(
                    winrt::auto_revoke, [](auto const&, auto const&) {
                        if (moduleEnabled.load(std::memory_order_acquire) &&
                            state && !state->stopping)
                            MarkLayoutDirty(*state);
                    });
            } catch (
                ...) { /* Layout health checks still observe the actual theme. */
            }
            state->surfaces.push_back(std::move(s));
        } else
            ObserveLayoutPart(*state, id, element, kind);
        if (!state->timer) {
            state->timer = wux::DispatcherTimer();
            state->tickRevoker = state->timer.Tick(
                winrt::auto_revoke, [](auto const&, auto const&) { Tick(); });
            RegisterWindowEvents(*state);
        }
        MarkLayoutDirty(*state);
        if (frame && state->options.HasSurface())
            MarkDirty(*state);
    } catch (...) {
        Wh_Log(L"Panel Islands: native observation skipped");
    }
}
void Forget(uint64_t id) {
    if (!state || !id || state->stopping)
        return;
    // Retire only elements owned/observed by this module; unrelated XAML
    // mutations never trigger foreground work or our geometry timer.
    bool frame = false, layout = false;
    for (auto& s : state->surfaces)
        if (s->frameId == id) {
            s->retired = true;
            frame = true;
        }
    for (auto& p : state->parts)
        if (p->id == id) {
            p->retired = true;
            layout = true;
        }
    try {
        if (frame)
            MarkDirty(*state);
        if (frame || layout)
            MarkLayoutDirty(*state);
    } catch (...) {
    }
}
void Stop() {
    auto* st = state;
    if (!st)
        return;
    st->stopping = true;
    for (auto hook : st->hooks)
        UnhookWinEvent(hook);
    st->hooks.clear();
    try {
        if (st->timer)
            st->timer.Stop();
    } catch (...) {
    }
    try {
        st->tickRevoker.revoke();
    } catch (...) {
    }
    // A nested cleanup message can arrive while native XAML is processing
    // a Tick. Stop events/timer immediately but defer destruction to its tail.
    if (st->busy)
        return;
    for (const auto& [bar, p] : st->palettes)
        CancelSample(bar);
    StopResponsiveLayout(*st);
    for (auto& s : st->surfaces)
        ReleaseSurface(*s);
    st->surfaces.clear();
    st->palettes.clear();
    st->choices.clear();
    st->timer = nullptr;
    bool registered = st->registered;
    state = nullptr;
    delete st;
    if (registered)
        activeStates.fetch_sub(1, std::memory_order_release);
}
void EnsureSafeUnload() {
    if (!activeStates.load(std::memory_order_acquire))
        return;
    // Exceptional fail-closed only: if upstream teardown couldn't reach a
    // live owner UI thread, don't permit its queued callbacks to execute
    // unmapped code. Disabled callbacks can only stop/remove owned elements.
    // Normal unloading never retains the module. A pinned old DLL remains
    // inert until Explorer naturally exits; never restart it ourselves.
    HMODULE retained = nullptr;
    if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_PIN,
                           reinterpret_cast<PCWSTR>(&EnsureSafeUnload),
                           &retained))
        Wh_Log(
            L"Panel Islands: unacknowledged owner UI thread; disabled module retained until Explorer exits");
    else
        Wh_Log(L"Panel Islands: unavailable UI cleanup acknowledgement");
}
}  // namespace PanelIslandsAdaptive
void PanelIslandsObserve(ElementId id,
                         const winrt::Windows::UI::Xaml::FrameworkElement& e) {
    PanelIslandsAdaptive::Observe(static_cast<uint64_t>(id), e);
}
void PanelIslandsForget(ElementId id) {
    PanelIslandsAdaptive::Forget(static_cast<uint64_t>(id));
}
void PanelIslandsStop() {
    PanelIslandsAdaptive::Stop();
}
void PanelIslandsClearCache() {
    PanelIslandsAdaptive::appPalettes.Clear();
    PanelIslandsAdaptive::windowIdentities.Clear();
}
void PanelIslandsDisableObserversAfterQuarantine() noexcept {
    // Quarantine can be reached from a native XAML callback. Close the two
    // admission flags immediately, but do not join a worker from that thread.
    PanelIslandsAdaptive::moduleEnabled.store(false, std::memory_order_release);
    PanelIslandsAdaptive::workerClosing.store(true, std::memory_order_release);
}
void PanelIslandsStopWorker() {
    PanelIslandsAdaptive::moduleEnabled.store(false, std::memory_order_release);
    PanelIslandsAdaptive::StopAllSamples();
}
void PanelIslandsAllowSamples() {
    PanelIslandsAdaptive::moduleEnabled.store(true, std::memory_order_release);
    PanelIslandsAdaptive::workerClosing.store(false, std::memory_order_release);
}
bool PanelIslandsResumeAfterSettings() {
    // The old UI-thread generation must be completely retired before new
    // observers or RGB jobs can start. Fail closed on exceptional teardown.
    if (PanelIslandsAdaptive::activeStates.load(std::memory_order_acquire)) {
        Wh_Log(
            L"Panel Islands: prior native layout observer has not retired; adaptive/optional observers remain disabled until a clean reload");
        return false;
    }
    PanelIslandsAllowSamples();
    return true;
}
void PanelIslandsEnsureSafeUnload() {
    PanelIslandsAdaptive::EnsureSafeUnload();
}
// END PANEL ISLANDS LOCAL ADAPTIVE IMPLEMENTATION.

void ApplyCustomizations(ElementId elementId,
                         FrameworkElement element,
                         PCWSTR fallbackClassName) {
    // The app's resources can be reset during initialization, even after the
    // first element is added, so the resource variables are merged on the
    // first element add and verified on subsequent ones.
    if (!g_resourceVariablesThemeDict) {
        MergeResourceVariables();
    } else if (!g_resourceVariables.empty()) {
        EnsureResourceVariablesMerged();
    }

    // Handle click-through before the no-customizations early return below,
    // since it must run for the taskbar elements even with no styles
    // configured.
    if (g_settings.clickThroughTaskbar) {
        HandleClickThroughElement(element);
    }

    // Before the early return below: a repeater rarely has styles of its own,
    // but its item elements do, and one that matches nothing for its current
    // item can match for the next.
    HandleVirtualizingRepeater(elementId, element);
    MarkIfInRecyclePool(elementId, element);

    // Everything below holds `state` across calls that run arbitrary XAML work
    // and can re-enter, so keep the entry from being reaped underneath it.
    StyleVariableStatePin statePin;

    auto* state = GetStyleVariableState(element);
    if (!state) {
        Wh_Log(L"No XamlRoot for %s, skipping",
               winrt::get_class_name(element).c_str());
        return;
    }

    auto resolved = FindElementPropertyOverrides(element, fallbackClassName);
    if (resolved.overridesPerVSG.empty() && resolved.captures.empty()) {
        return;
    }

    Wh_Log(L"Applying styles to %s", winrt::get_class_name(element).c_str());

    EnsureElementHeld(element);

    auto& elementCustomizationState = g_elementsCustomizationState[elementId];

    for (const auto& [visualStateGroup, stateIter] :
         elementCustomizationState.perVisualStateGroup) {
        RestoreCustomizationsForVisualStateGroup(state, elementId, element,
                                                 visualStateGroup, *stateIter);
    }

    elementCustomizationState.element = element;
    elementCustomizationState.styleVariableState = state->shared_from_this();
    elementCustomizationState.perVisualStateGroup.clear();

    // Elements that neither capture nor consume a variable pay nothing. The
    // rest get their spine now that the element has been matched; if it isn't
    // attached yet the spine stops at a placeholder root, which
    // EnsureElementTreeNode rebuilds on first use once the element is actually
    // in the tree. Cleared unconditionally so a re-apply that drops all
    // variable use cannot leave a stale node behind.
    elementCustomizationState.treeNode = nullptr;
    if (!resolved.captures.empty() || resolved.hasDynamicValues) {
        elementCustomizationState.treeNode =
            GetOrCreateElementTreeNode(element);
    }

    // Wire up captures first so any variables they define are visible to
    // dynamic value-rules applied below. Note: SetUpCapturesForElement does not
    // need this element's fallbackClassName -- propagation routes through each
    // consumer's own stored fallback.
    SetUpCapturesForElement(state, elementId, element, resolved.captures,
                            &elementCustomizationState);

    // The element may be in an item already sitting in a recycle pool, which
    // no clear will be reported for.
    if (!resolved.captures.empty()) {
        QueueRecycledItemCapturesRefresh();
    }

    for (auto& [visualStateGroup, overridesForVisualStateGroup] :
         resolved.overridesPerVSG) {
        auto elementCustomizationStateForVisualStateGroup =
            std::make_shared<ElementCustomizationStateForVisualStateGroup>();
        elementCustomizationState.perVisualStateGroup.push_back(
            {visualStateGroup, elementCustomizationStateForVisualStateGroup});

        ApplyCustomizationsForVisualStateGroup(
            state, elementId, element, visualStateGroup, fallbackClassName,
            std::move(overridesForVisualStateGroup),
            elementCustomizationStateForVisualStateGroup);
    }
}

// The diagnostics create a runtime object which holds every element they
// report, and drop it only once the element is reported as removed. Removals
// are reported for elements taken out of their parent, which is how a taskbar
// button or a recycled list item is released, but a tree which is discarded
// whole, Task View for example, is never taken apart that way: dropping its
// root would destroy it. Holding every element is what stops that destruction,
// so nothing is ever removed and nothing is ever reported. Elements which don't
// need to be held are handed back from here so the teardown can happen.
//
// Reporting an element recreates the runtime object of its parent, which is why
// each report queues the parent as well, and why the queue is drained only once
// the burst of reports has stopped: releasing mid-burst would just be undone by
// the next child of whatever was released.
thread_local std::vector<InstanceHandle> g_pendingDiagnosticsRelease;
thread_local ULONGLONG g_lastDiagnosticsReleaseQueueTick;
thread_local bool g_diagnosticsReleaseDrainQueued;
thread_local winrt::Windows::System::DispatcherQueueTimer
    g_diagnosticsReleaseDrainTimer{nullptr};
thread_local winrt::Windows::System::DispatcherQueueTimer::Tick_revoker
    g_diagnosticsReleaseDrainTimerTickRevoker;

// Long enough to sit out a tree being built.
constexpr ULONGLONG kDiagnosticsReleaseDelay = 200;

// Releasing an element the mod holds state for would strand that state, since
// no removal is reported for a handle whose runtime object is gone. Such an
// element stays held, and its own removal releases it.
//
// Which leaves a styled element of a tree discarded whole held for good, and
// with it everything below it, since a parent holds its children. Rules that
// match the taskbar match almost nothing of such a tree, so what this retains
// is small, but a rule written against a bare type would retain much more.
//
// Virtualization bookkeeping doesn't count, being weak and torn down once the
// element is gone. A repeater has to be let go of in any case: it holds its
// items source, and the taskbar only rebuilds a group's thumbnails, the one way
// tab changes reach them, once nothing holds the previous list.
bool ElementHasState(ElementId elementId) {
    if (elementId == ElementId::None) {
        return false;
    }

    if (g_elementsCustomizationState.contains(elementId)) {
        return true;
    }

    for (const auto& state : g_styleVariableState) {
        if (state->elementRefs.contains(elementId)) {
            return true;
        }
    }

    for (const auto& propagation : g_pendingStyleVariablePropagations) {
        if (propagation.changedOwner == elementId) {
            return true;
        }
    }

    return false;
}

void FlushDiagnosticsReleases() {
    auto pending = std::move(g_pendingDiagnosticsRelease);
    g_pendingDiagnosticsRelease.clear();

    auto visualTreeWatcher = GetVisualTreeWatcher();
    if (!visualTreeWatcher) {
        return;
    }

    // A handle is queued once per report naming it, so a parent appears once
    // per child, and each repeat would pay for another ElementHasState scan.
    std::sort(pending.begin(), pending.end());
    pending.erase(std::unique(pending.begin(), pending.end()), pending.end());

    for (InstanceHandle handle : pending) {
        if (ElementHasState(FindElementId(handle))) {
            continue;
        }

        // The diagnostics' reference first, so that an element left with no
        // other is destroyed by dropping the entry's, and is seen to be gone.
        visualTreeWatcher->ReleaseDiagnosticsReference(handle);
        ReleaseElementIdEntry(handle);
    }

    // Here rather than anywhere else on the report path: the releases above are
    // what let elements be destroyed unreported, and this runs from the
    // dispatcher, so the teardown of what they were keyed by is outside the
    // walk the reports came from.
    ReapDeadElementIdsIfNeeded();

    // After the teardown above, which can leave entries unreferenced.
    ReapStyleVariableStates();
}

void DrainDiagnosticsReleases();

// Reports arrive from inside XAML's own Enter and Leave walks, and a release
// there re-enters the diagnostics while the tree is being mutated: dropping the
// last reference to an element the walk is still visiting destroys it mid-walk.
// The drain is therefore armed on the thread's dispatcher, which runs it once
// the walk has finished.
//
// It waits on a one-shot timer, which the thread teardown can stop, rather than
// on a dispatcher item, which it cannot: the module is freed once the mod is
// uninitialized, and an item still on the dispatcher would call into it.
void ArmDiagnosticsReleaseDrain(ULONGLONG delay) {
    try {
        if (!g_diagnosticsReleaseDrainTimer) {
            auto dispatcherQueue =
                winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
            if (!dispatcherQueue) {
                // Releasing from here is the one thing that isn't safe, so the
                // elements stay held instead.
                Wh_Log(L"No dispatcher queue, elements will be held");
                return;
            }

            g_diagnosticsReleaseDrainTimer = dispatcherQueue.CreateTimer();
            g_diagnosticsReleaseDrainTimer.IsRepeating(false);
            g_diagnosticsReleaseDrainTimerTickRevoker =
                g_diagnosticsReleaseDrainTimer.Tick(
                    winrt::auto_revoke,
                    [](winrt::Windows::System::DispatcherQueueTimer const&,
                       winrt::Windows::Foundation::IInspectable const&) {
                        DrainDiagnosticsReleases();
                    });
        }

        g_diagnosticsReleaseDrainTimer.Interval(
            std::chrono::milliseconds{delay});
        g_diagnosticsReleaseDrainTimer.Start();
        g_diagnosticsReleaseDrainQueued = true;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }
}

void DrainDiagnosticsReleases() {
    g_diagnosticsReleaseDrainQueued = false;

    ULONGLONG elapsed = GetTickCount64() - g_lastDiagnosticsReleaseQueueTick;
    if (elapsed < kDiagnosticsReleaseDelay) {
        ArmDiagnosticsReleaseDrain(kDiagnosticsReleaseDelay - elapsed);
        return;
    }

    FlushDiagnosticsReleases();
}

void QueueDiagnosticsRelease(InstanceHandle handle) {
    if (!handle) {
        return;
    }

    g_pendingDiagnosticsRelease.push_back(handle);
    g_lastDiagnosticsReleaseQueueTick = GetTickCount64();

    if (!g_diagnosticsReleaseDrainQueued) {
        ArmDiagnosticsReleaseDrain(kDiagnosticsReleaseDelay);
    }
}

void StopDiagnosticsReleases() {
    ResetThreadLocal(g_pendingDiagnosticsRelease);

    if (g_diagnosticsReleaseDrainTimer) {
        try {
            g_diagnosticsReleaseDrainTimer.Stop();
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }
    }

    g_diagnosticsReleaseDrainTimerTickRevoker.revoke();
    g_diagnosticsReleaseDrainTimer = nullptr;
    g_diagnosticsReleaseDrainQueued = false;
}

void CleanupCustomizations(ElementId elementId) {
    // Unconditional: a repeater, or an item element which matched no rule, has
    // no customization state but can still have virtualization bookkeeping.
    g_virtualizingRepeaters.erase(elementId);
    g_recycledElements.erase(elementId);
    g_elementMatchedItems.erase(elementId);

    auto it = g_elementsCustomizationState.find(elementId);
    if (it == g_elementsCustomizationState.end()) {
        return;
    }

    // A reference rather than the iterator: restoring a style below runs
    // arbitrary XAML work that can re-enter ApplyCustomizations and rehash
    // g_elementsCustomizationState, which invalidates iterators but not
    // references to the mapped values. A re-entrant cleanup or re-apply of this
    // same elementId would invalidate both the reference and the loop below,
    // but the re-entrancy is for other elements, not the one being torn down
    // here.
    auto& elementCustomizationState = it->second;

    // Likewise keeps `state` from being reaped once the erase below lets go of
    // it.
    StyleVariableStatePin statePin;

    auto element = elementCustomizationState.element;
    auto* state = elementCustomizationState.styleVariableState.get();

    RestoreCapturesForElement(element, elementCustomizationState);

    // After RestoreCapturesForElement so the just-unregistered capture
    // callbacks can't re-seed a variable mid-teardown.
    auto removedVarNames =
        WithdrawCapturesForElement(state, elementId, elementCustomizationState);
    state->withdrawnCaptureOwners.erase(elementId);

    for (const auto& [visualStateGroup, stateIter] :
         elementCustomizationState.perVisualStateGroup) {
        RestoreCustomizationsForVisualStateGroup(state, elementId, element,
                                                 visualStateGroup, *stateIter);
    }

    // By elementId, not by `it`: a re-entrant apply above may have rehashed the
    // map since the lookup.
    g_elementsCustomizationState.erase(elementId);

    ReapElementTreeNodesIfNeeded();

    // Deferred until this element is out of g_elementsCustomizationState, both
    // so it can't be scored as a winning capture while being torn down and so
    // the loops above don't walk state that re-entrant style applies could
    // invalidate. Every removal propagates, not just the one that left a name
    // undefined: dropping one of several captures still changes which one wins
    // for the consumers that were closest to it.
    for (const auto& varName : removedVarNames) {
        PropagateStyleVariableChange(state, varName, std::nullopt);
    }
}

using StyleConstant = std::pair<std::wstring, std::wstring>;
using StyleConstants = std::vector<StyleConstant>;

std::wstring ApplyStyleConstants(std::wstring_view style,
                                 const StyleConstants& styleConstants) {
    std::wstring result;

    size_t lastPos = 0;
    size_t findPos;

    while ((findPos = style.find('$', lastPos)) != style.npos) {
        result.append(style, lastPos, findPos - lastPos);

        const StyleConstant* constant = nullptr;
        for (const auto& s : styleConstants) {
            if (s.first == style.substr(findPos + 1, s.first.size())) {
                constant = &s;
                break;
            }
        }

        if (constant) {
            result += constant->second;
            lastPos = findPos + 1 + constant->first.size();
        } else {
            result += '$';
            lastPos = findPos + 1;
        }
    }

    // Care for the rest after last occurrence.
    result += style.substr(lastPos);

    return result;
}

std::optional<StyleConstant> ParseStyleConstant(
    std::wstring_view constant,
    const StyleConstants& styleConstants) {
    // Skip if commented.
    if (constant.starts_with(L"//")) {
        return std::nullopt;
    }

    auto eqPos = constant.find(L'=');
    if (eqPos == constant.npos) {
        Wh_Log(L"Skipping entry with no '=': %.*s",
               static_cast<int>(constant.length()), constant.data());
        return std::nullopt;
    }

    auto key = TrimStringView(constant.substr(0, eqPos));
    auto valueRaw = TrimStringView(constant.substr(eqPos + 1));
    auto value = ApplyStyleConstants(valueRaw, styleConstants);

    return StyleConstant{std::wstring(key), std::move(value)};
}

StyleConstants LoadStyleConstants(
    const std::vector<PCWSTR>& themeStyleConstants) {
    StyleConstants result;

    auto addToResult = [&result](StyleConstant sc) {
        // Keep sorted by name length to replace long names first. Reverse the
        // order to allow overriding definitions with the same name.
        auto insertIndex = std::lower_bound(
            result.begin(), result.end(), sc,
            [](const StyleConstant& a, const StyleConstant& b) {
                return a.first.size() > b.first.size();
            });

        result.insert(insertIndex, std::move(sc));
    };

    for (const auto themeStyleConstant : themeStyleConstants) {
        if (auto parsed = ParseStyleConstant(themeStyleConstant, result)) {
            addToResult(std::move(*parsed));
        }
    }

    // Panel Islands uses only its compiled-in style constants.

    return result;
}

ElementMatcher ElementMatcherFromString(std::wstring_view str) {
    ElementMatcher result;
    PropertyValuesUnresolved propertyValuesUnresolved;

    auto trimmed = TrimStringView(str);
    if (trimmed == L"*") {
        result.kind = ElementMatcher::Kind::Wildcard;
        return result;
    }
    if (trimmed == L":root") {
        result.kind = ElementMatcher::Kind::Root;
        return result;
    }

    auto i = str.find_first_of(L"#@[");
    result.type = TrimStringView(str.substr(0, i));
    if (result.type.empty()) {
        throw std::runtime_error("Bad target syntax, empty type");
    }

    while (i != str.npos) {
        auto iNext = str.find_first_of(L"#@[", i + 1);
        auto nextPart =
            str.substr(i + 1, iNext == str.npos ? str.npos : iNext - (i + 1));

        switch (str[i]) {
            case L'#':
                if (!result.name.empty()) {
                    throw std::runtime_error(
                        "Bad target syntax, more than one name");
                }

                result.name = TrimStringView(nextPart);
                if (result.name.empty()) {
                    throw std::runtime_error("Bad target syntax, empty name");
                }
                break;

            case L'@':
                if (result.visualStateGroupName) {
                    throw std::runtime_error(
                        "Bad target syntax, more than one visual state group");
                }

                result.visualStateGroupName = TrimStringView(nextPart);
                break;

            case L'[': {
                auto rule = TrimStringView(nextPart);
                if (rule.length() == 0 || rule.back() != L']') {
                    throw std::runtime_error("Bad target syntax, missing ']'");
                }

                rule = TrimStringView(rule.substr(0, rule.length() - 1));
                if (rule.length() == 0) {
                    throw std::runtime_error(
                        "Bad target syntax, empty property");
                }

                if (rule.find_first_not_of(L"0123456789") == rule.npos) {
                    result.oneBasedIndex = std::stoi(std::wstring(rule));
                    break;
                }

                auto ruleEqPos = rule.find(L'=');
                if (ruleEqPos == rule.npos) {
                    throw std::runtime_error(
                        "Bad target syntax, missing '=' in property");
                }

                auto ruleKey = TrimStringView(rule.substr(0, ruleEqPos));
                auto ruleVal = TrimStringView(rule.substr(ruleEqPos + 1));

                if (ruleKey.length() == 0) {
                    throw std::runtime_error(
                        "Bad target syntax, empty property name");
                }

                propertyValuesUnresolved.push_back(
                    {std::wstring(ruleKey), std::wstring(ruleVal)});
                break;
            }

            default:
                throw std::runtime_error("Bad target syntax");
        }

        i = iNext;
    }

    result.propertyValues = std::move(propertyValuesUnresolved);

    return result;
}

// Parses a single `controlStyles[*].styles[*]` entry into either a ValueRule
// (`Property[@VisualState][:]=value`) or a CaptureRule (`Property=>VarName`).
// Throws std::runtime_error on malformed input or disallowed combinations such
// as `:=>` or `@VisualState=>`.
std::variant<ValueRule, CaptureRule> ParseRule(std::wstring_view str) {
    auto eqPos = str.find(L'=');
    if (eqPos == str.npos) {
        throw std::runtime_error("Bad style syntax, '=' is missing");
    }

    auto name = str.substr(0, eqPos);
    auto value = str.substr(eqPos + 1);

    if (!value.empty() && value.front() == L'>') {
        // Capture rule: `Property=>VarName`. The right-hand side (after the
        // leading `>` marker) is the name of a mod-global style variable into
        // which the property's current value is captured.
        value = value.substr(1);

        if (!name.empty() && name.back() == L':') {
            throw std::runtime_error(
                "Bad style syntax, ':=>' is not valid (':=' XAML value "
                "cannot be combined with '=>' capture)");
        }

        if (name.find(L'@') != name.npos) {
            throw std::runtime_error(
                "Bad style syntax, '@VisualState' not allowed on a capture "
                "rule");
        }

        auto trimmedPropertyName = TrimStringView(name);
        if (trimmedPropertyName.empty()) {
            throw std::runtime_error("Bad style syntax, empty name");
        }

        auto trimmedVarName = TrimStringView(value);
        if (trimmedVarName.empty()) {
            throw std::runtime_error(
                "Bad style syntax, empty capture variable name");
        }
        if (!IsValidStyleVariableIdentifier(trimmedVarName)) {
            throw std::runtime_error(
                "Bad style syntax, invalid capture variable name");
        }

        return CaptureRule{std::wstring(trimmedPropertyName),
                           std::wstring(trimmedVarName)};
    }

    ValueRule result;
    result.value = TrimStringView(value);

    if (!name.empty() && name.back() == L':') {
        result.isXamlValue = true;
        name = name.substr(0, name.size() - 1);
    }

    auto atPos = name.find(L'@');
    if (atPos != name.npos) {
        result.visualState = TrimStringView(name.substr(atPos + 1));
        name = name.substr(0, atPos);
    }

    result.propertyName = TrimStringView(name);
    if (result.propertyName.empty()) {
        throw std::runtime_error("Bad style syntax, empty name");
    }

    return result;
}

std::wstring AdjustTypeName(std::wstring_view type) {
    if (type.find_first_of(L".:") == type.npos) {
        if (type == L"Rectangle") {
            return L"Windows.UI.Xaml.Shapes.Rectangle";
        }

        return L"Windows.UI.Xaml.Controls." + std::wstring{type};
    }

    static const std::vector<std::pair<std::wstring_view, std::wstring_view>>
        adjustments = {
            {L"taskbar:", L"Taskbar."},
            {L"systemtray:", L"SystemTray."},
            {L"udk:", L"WindowsUdk.UI.Shell."},
            {L"muxc:", L"Microsoft.UI.Xaml.Controls."},
        };

    for (const auto& adjustment : adjustments) {
        if (type.starts_with(adjustment.first)) {
            auto result = std::wstring{adjustment.second};
            result += type.substr(adjustment.first.size());
            return result;
        }
    }

    return std::wstring{type};
}

// Splits a target string on the commas which separate targets, ignoring commas
// which are part of a `[Property=Value]` clause.
std::vector<std::wstring_view> SplitTargetString(std::wstring_view target) {
    std::vector<std::wstring_view> result;

    size_t partBegin = 0;
    bool inProperty = false;
    for (size_t i = 0; i < target.size(); i++) {
        switch (target[i]) {
            case L'[':
                inProperty = true;
                break;

            case L']':
                inProperty = false;
                break;

            case L',':
                if (!inProperty) {
                    result.push_back(target.substr(partBegin, i - partBegin));
                    partBegin = i + 1;
                }
                break;
        }
    }

    result.push_back(target.substr(partBegin));

    return result;
}

void AddElementCustomizationRulesForSingleTarget(
    std::wstring_view target,
    const std::vector<std::wstring>& styles) {
    ElementCustomizationRules elementCustomizationRules;

    auto targetParts = SplitStringView(target, L" > ");

    bool first = true;
    bool hasVisualStateGroup = false;
    for (auto i = targetParts.rbegin(); i != targetParts.rend(); ++i) {
        const auto& targetPart = *i;
        const bool isLeftmost = (i + 1 == targetParts.rend());

        auto matcher = ElementMatcherFromString(targetPart);

        const auto& prevParents =
            elementCustomizationRules.parentElementMatchers;
        const bool prevIsWildcard =
            !prevParents.empty() &&
            prevParents.back().kind == ElementMatcher::Kind::Wildcard;

        switch (matcher.kind) {
            case ElementMatcher::Kind::Element:
                matcher.type = AdjustTypeName(matcher.type);
                break;

            case ElementMatcher::Kind::Wildcard:
                if (first) {
                    throw std::runtime_error(
                        "Bad target syntax, '*' can't be the matched element");
                }
                if (isLeftmost) {
                    throw std::runtime_error(
                        "Bad target syntax, '*' can't be the leftmost target "
                        "part");
                }
                if (prevIsWildcard) {
                    throw std::runtime_error(
                        "Bad target syntax, '*' can't be adjacent to another "
                        "'*'");
                }
                break;

            case ElementMatcher::Kind::Root:
                if (first) {
                    throw std::runtime_error(
                        "Bad target syntax, ':root' can't be the matched "
                        "element");
                }
                if (!isLeftmost) {
                    throw std::runtime_error(
                        "Bad target syntax, ':root' must be the leftmost "
                        "target part");
                }
                if (prevIsWildcard) {
                    throw std::runtime_error(
                        "Bad target syntax, ':root' must be followed by a "
                        "non-wildcard target part");
                }
                break;
        }

        if (matcher.visualStateGroupName) {
            if (hasVisualStateGroup) {
                throw std::runtime_error(
                    "Element type can't have more than one visual state group");
            }

            hasVisualStateGroup = true;
        }

        if (first) {
            UnresolvedRules unresolvedRules;
            for (const auto& style : styles) {
                auto parsed = ParseRule(style);
                if (auto* valueRule = std::get_if<ValueRule>(&parsed)) {
                    unresolvedRules.valueRules.push_back(std::move(*valueRule));
                } else {
                    unresolvedRules.captureRules.push_back(
                        std::move(std::get<CaptureRule>(parsed)));
                }
            }

            elementCustomizationRules.elementMatcher = std::move(matcher);
            elementCustomizationRules.propertyOverrides =
                std::move(unresolvedRules);
        } else {
            elementCustomizationRules.parentElementMatchers.push_back(
                std::move(matcher));
        }

        first = false;
    }

    g_elementsCustomizationRules.push_back(
        std::move(elementCustomizationRules));
}

void AddElementCustomizationRules(std::wstring_view target,
                                  const std::vector<std::wstring>& styles) {
    auto targets = SplitTargetString(target);

    for (const auto& singleTarget : targets) {
        try {
            AddElementCustomizationRulesForSingleTarget(singleTarget, styles);
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X for target %.*s", ex.code(),
                   static_cast<int>(singleTarget.length()),
                   singleTarget.data());
        } catch (std::exception const& ex) {
            Wh_Log(L"Error for target %.*s: %S",
                   static_cast<int>(singleTarget.length()), singleTarget.data(),
                   ex.what());
        }
    }
}

std::optional<ResourceVariableEntry> ParseResourceVariable(
    std::wstring_view entry,
    const StyleConstants& styleConstants) {
    // Skip if commented.
    if (entry.starts_with(L"//")) {
        return std::nullopt;
    }

    // Find the first '=' to split key and value.
    auto eqPos = entry.find(L'=');
    if (eqPos == entry.npos) {
        Wh_Log(L"Skipping entry with no '=': %.*s",
               static_cast<int>(entry.length()), entry.data());
        return std::nullopt;
    }

    auto keyPart = TrimStringView(entry.substr(0, eqPos));
    auto valueRaw = TrimStringView(entry.substr(eqPos + 1));
    auto value = ApplyStyleConstants(valueRaw, styleConstants);

    constexpr std::wstring_view kThemeResourcePrefix = L"{ThemeResource ";

    ResourceVariableType type = ResourceVariableType::String;
    if (keyPart.size() > 0 && keyPart.back() == L':') {
        type = ResourceVariableType::Xaml;
        keyPart = keyPart.substr(0, keyPart.size() - 1);
        keyPart = TrimStringView(keyPart);
    } else if (value.starts_with(kThemeResourcePrefix) &&
               value.ends_with(L"}")) {
        type = ResourceVariableType::ThemeResourceReference;
        value = TrimStringView(
            value.substr(kThemeResourcePrefix.size(),
                         value.size() - kThemeResourcePrefix.size() - 1));
    }

    ResourceVariableTheme theme = ResourceVariableTheme::None;
    std::wstring key;

    // Check for @theme suffix in key part.
    auto atPos = keyPart.find(L'@');
    if (atPos != keyPart.npos) {
        key = TrimStringView(keyPart.substr(0, atPos));
        auto themePart = TrimStringView(keyPart.substr(atPos + 1));
        if (themePart == L"Dark") {
            theme = ResourceVariableTheme::Dark;
        } else if (themePart == L"Light") {
            theme = ResourceVariableTheme::Light;
        } else {
            Wh_Log(L"Unknown theme '%.*s', expected 'Dark' or 'Light'",
                   static_cast<int>(themePart.size()), themePart.data());
            return std::nullopt;
        }
    } else {
        key = std::wstring(keyPart);
    }

    return ResourceVariableEntry{std::move(key), std::move(value), theme, type};
}

winrt::Windows::Foundation::IInspectable ParseXamlValue(
    std::wstring_view xamlValue) {
    std::wstring xaml;
    xaml += L"        <Setter Property=\"Tag\">\n";
    xaml += L"            <Setter.Value>\n";
    xaml += xamlValue;
    xaml += L"\n";
    xaml += L"            </Setter.Value>\n";
    xaml += L"        </Setter>\n";

    auto style = GetStyleFromXamlSetters(L"FrameworkElement", xaml);
    return style.Setters().GetAt(0).as<Setter>().Value();
}

bool ProcessResourceVariable(ResourceDictionary resources,
                             ResourceDictionary darkDict,
                             ResourceDictionary lightDict,
                             const ResourceVariableEntry& entry) {
    auto boxedKey = winrt::box_value(entry.key);

    if (entry.theme != ResourceVariableTheme::None) {
        ResourceDictionary& targetDict =
            entry.theme == ResourceVariableTheme::Dark ? darkDict : lightDict;

        if (targetDict.HasKey(boxedKey)) {
            Wh_Log(
                L"Resource variable key '%s' already exists in theme '%s', "
                L"skipping",
                entry.key.c_str(),
                entry.theme == ResourceVariableTheme::Dark ? L"Dark"
                                                           : L"Light");
            return false;
        }

        winrt::Windows::Foundation::IInspectable value;
        switch (entry.type) {
            case ResourceVariableType::String:
                value = winrt::box_value(entry.value);
                break;
            case ResourceVariableType::Xaml:
                value =
                    entry.value.empty() ? nullptr : ParseXamlValue(entry.value);
                break;
            case ResourceVariableType::ThemeResourceReference:
                value = resources.Lookup(winrt::box_value(entry.value));
                break;
        }

        targetDict.Insert(boxedKey, value);

        return true;
    }

    // key= - convert using existing resource type.
    auto existingResource = resources.TryLookup(boxedKey);
    if (!existingResource) {
        Wh_Log(L"Resource variable key '%s' not found, skipping",
               entry.key.c_str());
        return false;
    }

    auto [it, inserted] =
        g_originalResourceValues.try_emplace(entry.key, existingResource);
    if (!inserted) {
        Wh_Log(L"Resource variable key '%s' already modified, skipping",
               entry.key.c_str());
        return false;
    }

    winrt::Windows::Foundation::IInspectable value;
    switch (entry.type) {
        case ResourceVariableType::String: {
            auto resourceClassName = winrt::get_class_name(existingResource);

            // Unwrap IReference<T> to get inner type name.
            if (resourceClassName.starts_with(
                    L"Windows.Foundation.IReference`1<") &&
                resourceClassName.ends_with(L'>')) {
                size_t prefixSize =
                    sizeof("Windows.Foundation.IReference`1<") - 1;
                resourceClassName =
                    winrt::hstring(resourceClassName.data() + prefixSize,
                                   resourceClassName.size() - prefixSize - 1);
            }

            value = Markup::XamlBindingHelper::ConvertValue(
                Interop::TypeName{resourceClassName},
                winrt::box_value(entry.value));
            break;
        }

        case ResourceVariableType::Xaml:
            value = entry.value.empty() ? nullptr : ParseXamlValue(entry.value);
            break;

        case ResourceVariableType::ThemeResourceReference:
            value = resources.Lookup(winrt::box_value(entry.value));
            break;
    }

    resources.Insert(boxedKey, value);

    return true;
}

void RefreshThemeResourceEntries() {
    if (g_resourceVariables.empty()) {
        return;
    }

    Wh_Log(L"Refreshing theme resource entries");

    auto resources = Application::Current().Resources();

    auto darkDict = g_resourceVariablesThemeDict.ThemeDictionaries()
                        .TryLookup(winrt::box_value(L"Dark"))
                        .try_as<ResourceDictionary>();
    auto lightDict = g_resourceVariablesThemeDict.ThemeDictionaries()
                         .TryLookup(winrt::box_value(L"Light"))
                         .try_as<ResourceDictionary>();

    for (const auto& entry : g_resourceVariables) {
        if (entry.type != ResourceVariableType::ThemeResourceReference) {
            continue;
        }

        try {
            auto boxedKey = winrt::box_value(entry.key);
            auto value = resources.Lookup(winrt::box_value(entry.value));

            if (entry.theme == ResourceVariableTheme::Dark && darkDict) {
                darkDict.Insert(boxedKey, value);
            } else if (entry.theme == ResourceVariableTheme::Light &&
                       lightDict) {
                lightDict.Insert(boxedKey, value);
            } else {
                resources.Insert(boxedKey, value);
            }
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error refreshing '%s': %08X", entry.key.c_str(),
                   ex.code());
        }
    }
}

std::vector<ResourceVariableEntry> ProcessResourceVariablesFromSettings(
    const StyleConstants& styleConstants,
    const std::vector<PCWSTR>& themeResourceVariables) {
    std::vector<ResourceVariableEntry> resourceVariables;

    for (const auto& themeResourceVariable : themeResourceVariables) {
        Wh_Log(L"Processing theme resource variable %s", themeResourceVariable);

        auto parsed =
            ParseResourceVariable(themeResourceVariable, styleConstants);
        if (parsed) {
            resourceVariables.push_back(std::move(*parsed));
        }
    }

    // No externally supplied resource dictionaries or XAML.

    return resourceVariables;
}

void MergeResourceVariables() {
    auto resources = Application::Current().Resources();

    // Create theme dictionaries for @Dark/@Light resources.
    g_resourceVariablesThemeDict = ResourceDictionary();
    ResourceDictionary darkDict;
    ResourceDictionary lightDict;
    bool hasThemeResources = false;
    bool hasThemeResourceReferences = false;

    for (auto it = g_resourceVariables.rbegin();
         it != g_resourceVariables.rend(); ++it) {
        Wh_Log(L"Processing resource variable %s", it->key.c_str());

        try {
            if (ProcessResourceVariable(resources, darkDict, lightDict, *it)) {
                if (it->theme != ResourceVariableTheme::None) {
                    hasThemeResources = true;
                }

                if (it->type == ResourceVariableType::ThemeResourceReference) {
                    hasThemeResourceReferences = true;
                }
            }
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        } catch (std::exception const& ex) {
            Wh_Log(L"Error: %S", ex.what());
        }
    }

    if (hasThemeResources) {
        g_resourceVariablesThemeDict.ThemeDictionaries().Insert(
            winrt::box_value(L"Dark"), darkDict);
        g_resourceVariablesThemeDict.ThemeDictionaries().Insert(
            winrt::box_value(L"Light"), lightDict);

        resources.MergedDictionaries().Append(g_resourceVariablesThemeDict);
    }

    g_resourceVariablesThemeDictMerged = hasThemeResources;
    g_resourceVariablesTargetResources = resources;

    // Register for color changes to refresh theme resource references.
    if (hasThemeResourceReferences && !g_colorValuesChangedToken) {
        g_uiSettings = winrt::Windows::UI::ViewManagement::UISettings();
        auto dispatcherQueue =
            winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
        g_colorValuesChangedToken =
            g_uiSettings.ColorValuesChanged([dispatcherQueue](auto&&, auto&&) {
                dispatcherQueue.TryEnqueue(RefreshThemeResourceEntries);
            });
    }
}

void EnsureResourceVariablesMerged() {
    try {
        auto resources = Application::Current().Resources();
        if (resources != g_resourceVariablesTargetResources) {
            Wh_Log(
                L"Application resources were replaced, merging resource "
                L"variables again");
            // The original values belong to the replaced resources.
            g_originalResourceValues.clear();
            MergeResourceVariables();
            return;
        }

        if (g_resourceVariablesThemeDictMerged) {
            auto merged = resources.MergedDictionaries();
            uint32_t index;
            if (!merged.IndexOf(g_resourceVariablesThemeDict, index)) {
                Wh_Log(
                    L"Resource variables dictionary was removed, merging "
                    L"it again");
                merged.Append(g_resourceVariablesThemeDict);
            }
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }
}

std::optional<bool> IsOsFeatureEnabled(UINT32 featureId) {
    enum FEATURE_ENABLED_STATE {
        FEATURE_ENABLED_STATE_DEFAULT = 0,
        FEATURE_ENABLED_STATE_DISABLED = 1,
        FEATURE_ENABLED_STATE_ENABLED = 2,
    };

#pragma pack(push, 1)
    struct RTL_FEATURE_CONFIGURATION {
        unsigned int featureId;
        unsigned __int32 group : 4;
        FEATURE_ENABLED_STATE enabledState : 2;
        unsigned __int32 enabledStateOptions : 1;
        unsigned __int32 unused1 : 1;
        unsigned __int32 variant : 6;
        unsigned __int32 variantPayloadKind : 2;
        unsigned __int32 unused2 : 16;
        unsigned int payload;
    };
#pragma pack(pop)

    using RtlQueryFeatureConfiguration_t =
        int(NTAPI*)(UINT32, int, INT64*, RTL_FEATURE_CONFIGURATION*);
    static RtlQueryFeatureConfiguration_t pRtlQueryFeatureConfiguration = []() {
        HMODULE hNtDll = GetModuleHandle(L"ntdll.dll");
        return hNtDll ? (RtlQueryFeatureConfiguration_t)GetProcAddress(
                            hNtDll, "RtlQueryFeatureConfiguration")
                      : nullptr;
    }();

    if (!pRtlQueryFeatureConfiguration) {
        Wh_Log(L"RtlQueryFeatureConfiguration not found");
        return std::nullopt;
    }

    RTL_FEATURE_CONFIGURATION feature = {0};
    INT64 changeStamp = 0;
    HRESULT hr =
        pRtlQueryFeatureConfiguration(featureId, 1, &changeStamp, &feature);
    if (SUCCEEDED(hr)) {
        Wh_Log(L"RtlQueryFeatureConfiguration result for %u: %d", featureId,
               feature.enabledState);

        switch (feature.enabledState) {
            case FEATURE_ENABLED_STATE_DISABLED:
                return false;
            case FEATURE_ENABLED_STATE_ENABLED:
                return true;
            case FEATURE_ENABLED_STATE_DEFAULT:
                return std::nullopt;
        }
    } else {
        Wh_Log(L"RtlQueryFeatureConfiguration error for %u: %08X", featureId,
               hr);
    }

    return std::nullopt;
}

StyleConstants PanelIslandsStyleConstants(
    const PanelIslandsAdaptive::Options& o) {
    auto constants = LoadStyleConstants(g_themePanelIslands.styleConstants);
    const auto opacity = FormatDoubleInvariant(o.islandOpacity / 100.);
    const auto darkLuminosity = FormatDoubleInvariant(
        std::clamp(o.islandOpacity / 100. - .03, .30, .90));
    // Native light-theme black glyphs require a brighter neutral island;
    // dark-theme material remains identical to the previous intended look.
    const auto lightLuminosity = FormatDoubleInvariant(
        std::clamp(o.islandOpacity / 100. - .03, .60, .90));
    const bool defaultLight = PanelIslandsAdaptive::SystemPrefersLightTaskbar();
    auto colorChoice = [&](std::wstring_view light, std::wstring_view dark) {
        const std::wstring l(light), d(dark);
        return L"{{PILightTheme==``?`" +
               std::wstring(defaultLight ? light : dark) +
               L"`:PILightTheme==1?`" + l + L"`:`" + d + L"`}}";
    };
    const auto tint = colorChoice(L"#FFB8BBC2", L"#FF28282C");
    const auto fallback = colorChoice(L"#FFC2C4C9", L"#FF29292D");
    const auto luminosity = colorChoice(lightLuminosity, darkLuminosity);
    const auto radiusFactor = FormatDoubleInvariant(o.roundness / 200.);
    for (auto& [name, value] : constants) {
        if (name == L"DockBackground")
            value = L"<WindhawkBlur BlurAmount=\"14\" TintColor=\"" + tint +
                    L"\" TintOpacity=\"" + opacity +
                    L"\" TintLuminosityOpacity=\"" + luminosity +
                    L"\" FallbackColor=\"" + fallback + L"\"/>";
        if (name == L"PISharedRadius") {
            size_t i = 0;
            while ((i = value.find(L"0.45", i)) != std::wstring::npos) {
                value.replace(i, 4, radiusFactor);
                i += radiusFactor.size();
            }
        }
    }
    return constants;
}
std::vector<std::wstring> PanelIslandsHoverStyles() {
    // Only the app icon child; all touched dependency properties are state-specific.
    std::vector<std::wstring> styles;
    for (auto state :
         {L"InactivePointerOver", L"ActivePointerOver",
          L"MultiWindowPointerOver", L"RequestingAttentionPointerOver"}) {
        styles.emplace_back(std::wstring(L"RenderTransformOrigin@") + state +
                            L"=0.5,0.5");
        styles.emplace_back(
            std::wstring(L"RenderTransform@") + state +
            L":=<ScaleTransform ScaleX=\"1.08\" ScaleY=\"1.08\"/>");
    }
    return styles;
}
void AddPanelIslandsHoverRule() {
    const std::wstring target =
        L"Microsoft.UI.Xaml.Controls.ItemsRepeater#TaskbarFrameRepeater > Taskbar.TaskListButton#TaskListButton > Grid#IconPanel@CommonStates > Image#Icon, Microsoft.UI.Xaml.Controls.ItemsRepeater#TaskbarFrameRepeater > Taskbar.TaskListButton#TaskListButton > Taskbar.TaskListLabeledButtonPanel#IconPanel@CommonStates > Image#Icon";
    AddElementCustomizationRules(target, PanelIslandsHoverStyles());
}
void ProcessAllStylesFromSettings() {
    const auto& theme = g_themePanelIslands;
    const auto options = PanelIslandsAdaptive::CurrentOptions();
    StyleConstants styleConstants = PanelIslandsStyleConstants(options);
    for (const auto& rule : theme.targetStyles) {
        try {
            std::vector<std::wstring> styles;
            styles.reserve(rule.styles.size());
            for (auto style : rule.styles)
                styles.push_back(ApplyStyleConstants(style, styleConstants));
            AddElementCustomizationRules(rule.target, styles);
        } catch (...) {
            Wh_Log(L"Panel Islands: native theme rule failed: %08X",
                   winrt::to_hresult());
        }
    }
    if (options.hover)
        AddPanelIslandsHoverRule();
    g_resourceVariables = ProcessResourceVariablesFromSettings(
        styleConstants, theme.themeResourceVariables);
}

void UninitializeResourceVariables() {
    // Unregister color change handler.
    if (g_colorValuesChangedToken) {
        g_uiSettings.ColorValuesChanged(g_colorValuesChangedToken);
        g_colorValuesChangedToken = {};
    }
    g_uiSettings = nullptr;
    ResetThreadLocal(g_resourceVariables);

    // Restore original resource values.
    auto resources = Application::Current().Resources();
    for (const auto& [key, originalValue] : g_originalResourceValues) {
        try {
            resources.Insert(winrt::box_value(key), originalValue);
        } catch (...) {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"Error %08X", hr);
        }
    }
    ResetThreadLocal(g_originalResourceValues);

    // Remove our merged theme dictionary.
    if (g_resourceVariablesThemeDict) {
        auto merged = resources.MergedDictionaries();
        uint32_t index;
        if (merged.IndexOf(g_resourceVariablesThemeDict, index)) {
            merged.RemoveAt(index);
        }
        g_resourceVariablesThemeDict = nullptr;
    }
    g_resourceVariablesThemeDictMerged = false;
    g_resourceVariablesTargetResources = nullptr;
}

bool OwnerNativeUiMutationActive() noexcept {
    const auto* adaptive = PanelIslandsAdaptive::state;
    return g_panelIslandsWatcherCallbackDepth ||
           g_panelIslandsNativeUiOperationDepth || g_elementPropertyModifying ||
           g_styleVariableStatePinDepth || g_styleVariablePropagationDepth ||
           (adaptive && adaptive->busy);
}
void UninitializeForCurrentThread() {
    PanelIslandsStop();
    // Drop the click-through subclasses before restoring the windows below.
    // ClearClickThroughRegions calls SetWindowRgn, which sends
    // WM_WINDOWPOSCHANGED synchronously, and a still-attached subclass would
    // reapply the very region being cleared.
    for (HWND hWnd : g_clickThroughSubclassedWindows) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(
            hWnd, ClickThroughTaskbarSubclassProc);
    }
    ResetThreadLocal(g_clickThroughSubclassedWindows);

    for (HWND hWnd : g_taskbarSurfaceSubclassedWindows) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(
            hWnd, TaskbarSurfaceSubclassProc);
    }
    ResetThreadLocal(g_taskbarSurfaceSubclassedWindows);

    // Restore taskbars clipped for click-through, then drop tracking (revokers
    // auto-unhook LayoutUpdated).
    ClearClickThroughRegions();
    g_clickThroughTaskbarState.clear();
    g_clickThroughIslandRoots.clear();

    for (const auto& [elementDo, asyncOp] : g_delayedBackgroundFillSet) {
        asyncOp.Cancel();
    }

    g_delayedBackgroundFillSet.clear();

    // Before the teardown below, so that no recycling callback can fire into
    // half-cleared state, and no pending release can consult state which is
    // being cleared.
    StopDiagnosticsReleases();
    StopRecycledItemCapturesRefresh();
    ResetThreadLocal(g_virtualizingRepeaters);
    ResetThreadLocal(g_recycledElements);
    ResetThreadLocal(g_elementMatchedItems);

    // Detached from the global before being walked: restoring a value runs
    // arbitrary XAML work, and whatever it re-enters looks its elements up in
    // g_elementsCustomizationState. Walking a map nothing else can reach keeps
    // a re-entrant insert or erase from invalidating this loop, and leaving the
    // global empty makes those lookups miss, which is what teardown wants.
    auto elementsCustomizationState = std::move(g_elementsCustomizationState);
    g_elementsCustomizationState.clear();

    for (const auto& [elementId, elementCustomizationState] :
         elementsCustomizationState) {
        auto element = elementCustomizationState.element;
        auto* state = elementCustomizationState.styleVariableState.get();

        RestoreCapturesForElement(element, elementCustomizationState);

        for (const auto& [visualStateGroup, stateIter] :
             elementCustomizationState.perVisualStateGroup) {
            RestoreCustomizationsForVisualStateGroup(
                state, elementId, element, visualStateGroup, *stateIter);
        }
    }

    // Before g_elementTreeNodes, since the states hold the last strong refs to
    // the spine nodes.
    elementsCustomizationState.clear();
    ResetThreadLocal(g_elementTreeNodes);
    g_elementTreeNodesReapThreshold = 64;
    ResetThreadLocal(g_pendingStyleVariablePropagations);
    g_styleVariableState.clear();

    // After everything keyed by an id. g_lastElementId keeps counting, since an
    // id must never name two elements.
    ResetThreadLocal(g_elementIds);
    g_elementIdsReapThreshold = 64;

    ResetThreadLocal(g_elementsCustomizationRules);

    UninitializeResourceVariables();

    g_noiseStream = nullptr;

    g_initializedForThread = false;
    UntrackNativeUiThread();
}
bool TryCleanupNativeUiThread() noexcept {
    // The caller's thread is irrelevant: a WH_CALLWNDPROC sent message can
    // reenter the actual owner inside a native XAML callback or Tick. Never
    // clear maps in that state. Tracking remains intact; the lifecycle caller
    // can quarantine safely instead of falsely acknowledging cleanup.
    if (OwnerNativeUiMutationActive())
        return false;
    PanelIslandsNativeUiOperation operation;
    try {
        UninitializeForCurrentThread();
        return !g_nativeThreadTracked;
    } catch (...) {
        Wh_Log(L"Panel Islands: owner native cleanup failed %08X",
               winrt::to_hresult());
        return false;
    }
}

winrt::com_ptr<VisualTreeWatcher> UninitializeSettingsAndTap() {
    // Closing the gate is immediate; a worker still inside Advise is not
    // synchronously waited on until the ordinary UI cleanup has run.
    return DetachVisualTreeWatcher(0, true);
}

// Bounds the wait for a thread which doesn't get to its messages, giving up the
// guarantee for that thread rather than hanging the caller.
constexpr UINT kUnadvisedVisualTreeWatcherWaitTimeout = 5000;

// Any window of the thread. EnumThreadWindows doesn't report message-only
// windows, so those are looked through when it finds none.
HWND FindThreadWindow(DWORD threadId) {
    HWND hWnd = nullptr;
    EnumThreadWindows(
        threadId,
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            *reinterpret_cast<HWND*>(lParam) = hWnd;
            return FALSE;
        },
        reinterpret_cast<LPARAM>(&hWnd));
    if (hWnd) {
        return hWnd;
    }

    while ((hWnd = FindWindowEx(HWND_MESSAGE, hWnd, nullptr, nullptr))) {
        if (GetWindowThreadProcessId(hWnd, nullptr) == threadId) {
            return hWnd;
        }
    }

    return nullptr;
}

// XAML calls the watcher without holding a reference, so a thread it was called
// on can still be inside a call after the unadvise. A thread which processes a
// message sent after the unadvise is past any such call.
//
// The watcher can hold the last reference to the diagnostics, whose destruction
// stops XAML from reporting mutations to any diagnostics created before it, so
// this has to come before the TAP is injected again.
bool RunFromWindowThread(HWND hWnd, void(WINAPI* proc)(PVOID), PVOID procParam);

void ReleaseUnadvisedVisualTreeWatcher(
    winrt::com_ptr<VisualTreeWatcher> watcher) {
    if (!watcher)
        return;
    if (!watcher->JoinStoppedWorker()) {
        QuarantineWatcher(std::move(watcher));
        return;
    }
    bool drained = true;
    try {
        // This is a single bounded budget for all prior callback threads.
        // Never send a blocking message from a native UI callback/thread.
        const ULONGLONG deadline =
            GetTickCount64() + kPanelIslandsWatcherJoinMs;
        for (DWORD threadId : watcher->GetCallbackThreadIds()) {
            if (threadId == GetCurrentThreadId()) {
                if (g_panelIslandsWatcherCallbackDepth)
                    drained = false;
                continue;
            }
            if (g_panelIslandsWasNativeUiThread || g_initializedForThread ||
                g_panelIslandsWatcherCallbackDepth) {
                drained = false;
                break;
            }
            HWND hWnd = FindThreadWindow(threadId);
            DWORD pid = 0;
            if (!hWnd || !GetWindowThreadProcessId(hWnd, &pid) ||
                pid != GetCurrentProcessId()) {
                // A dead thread is safe; a surviving one with no verifiable
                // message endpoint is not proof that raw callbacks drained.
                HANDLE thread = OpenThread(SYNCHRONIZE, FALSE, threadId);
                const bool exited =
                    thread && WaitForSingleObject(thread, 0) == WAIT_OBJECT_0;
                if (thread)
                    CloseHandle(thread);
                if (!exited)
                    drained = false;
                continue;
            }
            const auto now = GetTickCount64();
            if (now >= deadline ||
                !SendMessageTimeout(
                    hWnd, WM_NULL, 0, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK,
                    static_cast<UINT>(deadline - now), nullptr)) {
                drained = false;
                break;
            }
        }
        drained = drained && watcher->CallbacksDrained();
    } catch (...) {
        drained = false;
    }
    if (!drained) {
        QuarantineWatcher(std::move(watcher));
        return;
    }
    // Destruction of old XamlDiagnostics comes before the gate permits the
    // next injection. Do not hold the SRW lock across COM release.
    watcher = nullptr;
    AcquireSRWLockExclusive(&g_visualTreeWatcherLock);
    if (!g_tapQuarantined)
        g_tapRetiring = false;
    ReleaseSRWLockExclusive(&g_visualTreeWatcherLock);
}

void InitializeForCurrentThread() {
    g_panelIslandsWasNativeUiThread = true;
    if (g_initializedForThread || g_panelIslandsNativeUiOperationDepth)
        return;
    PanelIslandsNativeUiOperation operation;
    // Track under the same gate used by teardown, before the first mutation.
    // A concurrent retirement snapshots this thread even if initialization is
    // still in progress; the cleanup dispatch runs on that very thread.
    if (!TrackNativeUiThread())
        return;
    try {
        EnsureTaskbarSurfaceSubclasses();
        ProcessAllStylesFromSettings();
        g_initializedForThread = true;
    } catch (...) {
        Wh_Log(L"Panel Islands: native UI initialization failed %08X",
               winrt::to_hresult());
        // Leave a partially initialized thread tracked for eventual cleanup.
        QuarantineWatcher();
    }
}

void InitializeSettingsAndTap() {
    AcquireSRWLockExclusive(&g_visualTreeWatcherLock);
    const bool allowed =
        g_nativeInitializationAllowed.load(std::memory_order_acquire) &&
        !g_initialized.load(std::memory_order_acquire) && !g_tapRetiring &&
        !g_tapQuarantined && !g_tapInjectionInFlight;
    if (allowed) {
        g_initialized.store(true, std::memory_order_release);
        g_tapInjectionInFlight = true;
    }
    ReleaseSRWLockExclusive(&g_visualTreeWatcherLock);
    if (!allowed)
        return;
    const HRESULT hr = InjectWindhawkTAP();
    AcquireSRWLockExclusive(&g_visualTreeWatcherLock);
    g_tapInjectionInFlight = false;
    if (FAILED(hr) && !g_visualTreeWatcher)
        g_initialized.store(false, std::memory_order_release);
    ReleaseSRWLockExclusive(&g_visualTreeWatcherLock);
    if (FAILED(hr))
        Wh_Log(L"Panel Islands: TAP initialization failed %08X", hr);
}

using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID parameter);
// The old cross-thread dispatch sent a pointer to a caller's stack and waited
// indefinitely. Every actual cross-thread call in Panel Islands has nullptr
// data. Use an opaque token + retained request and a bounded send so a native
// hung thread cannot keep Windhawk's mod lifecycle waiting forever.
enum class NativeDispatchPhase : unsigned {
    Pending,
    Running,
    Completed,
    Failed,
    Cancelled
};
struct NativeDispatchRequest {
    HWND window{};
    DWORD thread{};
    RunFromWindowThreadProc_t proc{};
    std::atomic<NativeDispatchPhase> phase{NativeDispatchPhase::Pending};
};
[[clang::no_destroy]] std::mutex g_nativeDispatchMutex;
[[clang::no_destroy]] std::unordered_map<UINT_PTR,
                                         std::shared_ptr<NativeDispatchRequest>>
    g_nativeDispatchRequests;
UINT_PTR g_nativeDispatchNextToken = 1;
constexpr UINT kNativeDispatchTimeoutMs = 2000;
UINT NativeDispatchMessage() {
    static const UINT message = RegisterWindowMessageW(
        L"Windhawk_PanelIslands_RunFromWindowThread_" WH_MOD_ID);
    return message;
}
LRESULT CALLBACK NativeDispatchHook(int nCode,
                                    WPARAM wParam,
                                    LPARAM lParam) noexcept {
    if (nCode == HC_ACTION) {
        const auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
        if (cwp && cwp->message == NativeDispatchMessage())
            try {
                std::shared_ptr<NativeDispatchRequest> request;
                {
                    std::lock_guard lock(g_nativeDispatchMutex);
                    auto found = g_nativeDispatchRequests.find(
                        static_cast<UINT_PTR>(cwp->lParam));
                    if (found != g_nativeDispatchRequests.end() &&
                        found->second->thread == GetCurrentThreadId() &&
                        found->second->window == cwp->hwnd)
                        request = found->second;
                }
                if (request) {
                    auto expected = NativeDispatchPhase::Pending;
                    if (request->phase.compare_exchange_strong(
                            expected, NativeDispatchPhase::Running,
                            std::memory_order_acq_rel)) {
                        try {
                            request->proc(nullptr);
                            request->phase.store(NativeDispatchPhase::Completed,
                                                 std::memory_order_release);
                        } catch (...) {
                            request->phase.store(NativeDispatchPhase::Failed,
                                                 std::memory_order_release);
                        }
                    }
                }
            } catch (...) {
            }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}
bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         PVOID procParam) {
    DWORD process = 0;
    const DWORD thread = GetWindowThreadProcessId(hWnd, &process);
    if (!thread || process != GetCurrentProcessId() || !proc)
        return false;
    if (thread == GetCurrentThreadId())
        try {
            proc(procParam);
            return true;
        } catch (...) {
            return false;
        }
    // All current nonlocal call sites use nullptr. A caller-owned pointer
    // cannot be made lifetime-safe after a timed-out dispatch, so refuse it.
    if (procParam)
        return false;
    const UINT message = NativeDispatchMessage();
    if (!message)
        return false;
    UINT_PTR token = 0;
    HHOOK hook = nullptr;
    std::shared_ptr<NativeDispatchRequest> request;
    try {
        request = std::make_shared<NativeDispatchRequest>();
        request->window = hWnd;
        request->thread = thread;
        request->proc = proc;
        {
            std::lock_guard lock(g_nativeDispatchMutex);
            do {
                token = g_nativeDispatchNextToken++;
            } while (!token || g_nativeDispatchRequests.contains(token));
            g_nativeDispatchRequests.emplace(token, request);
        }
        hook = SetWindowsHookExW(WH_CALLWNDPROC, &NativeDispatchHook, nullptr,
                                 thread);
        if (!hook) {
            std::lock_guard lock(g_nativeDispatchMutex);
            g_nativeDispatchRequests.erase(token);
            return false;
        }
        DWORD_PTR ignored = 0;
        const bool sent = SendMessageTimeoutW(
                              hWnd, message, 0, static_cast<LPARAM>(token),
                              SMTO_ABORTIFHUNG | SMTO_BLOCK | SMTO_ERRORONEXIT,
                              kNativeDispatchTimeoutMs, &ignored) != 0;
        {
            std::lock_guard lock(g_nativeDispatchMutex);
            g_nativeDispatchRequests.erase(token);
        }
        // A message processed after timeout cannot acquire a removed token.
        // If already acquired, cancel a Pending request, or let an in-progress
        // request's shared ownership survive the caller. No stack/user pointer.
        auto expected = NativeDispatchPhase::Pending;
        request->phase.compare_exchange_strong(expected,
                                               NativeDispatchPhase::Cancelled,
                                               std::memory_order_acq_rel);
        const bool unhooked = UnhookWindowsHookEx(hook) != FALSE;
        hook = nullptr;
        // Even a successful unhook may overlap a callback already dispatched.
        // Confirm the precise owner thread processed a later message after it.
        DWORD endProcess = 0;
        const DWORD endThread = GetWindowThreadProcessId(hWnd, &endProcess);
        const bool drained =
            sent && unhooked && endProcess == process && endThread == thread &&
            SendMessageTimeoutW(
                hWnd, WM_NULL, 0, 0,
                SMTO_ABORTIFHUNG | SMTO_BLOCK | SMTO_ERRORONEXIT,
                kNativeDispatchTimeoutMs, nullptr) != 0;
        if (!drained) {
            QuarantineWatcher();
            return false;
        }
        return request->phase.load(std::memory_order_acquire) ==
               NativeDispatchPhase::Completed;
    } catch (...) {
        if (token) {
            std::lock_guard lock(g_nativeDispatchMutex);
            g_nativeDispatchRequests.erase(token);
        }
        if (request) {
            auto expected = NativeDispatchPhase::Pending;
            request->phase.compare_exchange_strong(
                expected, NativeDispatchPhase::Cancelled,
                std::memory_order_acq_rel);
        }
        if (hook) {
            UnhookWindowsHookEx(hook);
            QuarantineWatcher();
        }
        return false;
    }
}

void OnWindowCreated(HWND hWnd,
                     HWND hWndParent,
                     LPCWSTR lpClassName,
                     PCSTR funcName) {
    if (!g_nativeInitializationAllowed.load(std::memory_order_acquire))
        return;
    BOOL bTextualClassName = ((ULONG_PTR)lpClassName & ~(ULONG_PTR)0xffff) != 0;

    // Only on an initialized thread, since teardown only visits those and a
    // subclass left behind would outlive the mod. A taskbar created before its
    // thread is initialized is picked up by the sweep there.
    if (g_nativeInitializationAllowed.load(std::memory_order_acquire) &&
        g_initializedForThread && IsTaskbarTopLevelWindow(hWnd)) {
        EnsureTaskbarSurfaceSubclass(hWnd);
    }

    WCHAR className[64];
    if (hWndParent && GetClassName(hWnd, className, ARRAYSIZE(className)) &&
        _wcsicmp(className,
                 L"Windows.UI.Composition.DesktopWindowContentBridge") == 0 &&
        GetClassName(hWndParent, className, ARRAYSIZE(className)) &&
        _wcsicmp(className, L"Shell_TrayWnd") == 0) {
        Wh_Log(L"Initializing - Created DesktopWindowContentBridge window");
        InitializeForCurrentThread();
        InitializeSettingsAndTap();
        return;
    }

    if (bTextualClassName &&
        (_wcsicmp(lpClassName, L"XamlExplorerHostIslandWindow") == 0 ||
         _wcsicmp(lpClassName, L"Shell_InputSwitchTopLevelWindow") == 0)) {
        Wh_Log(L"Initializing - Created XAML host window: %08X via %S",
               (DWORD)(ULONG_PTR)hWnd, funcName);
        InitializeForCurrentThread();
        InitializeSettingsAndTap();
        return;
    }
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;
HWND WINAPI CreateWindowExW_Hook(DWORD dwExStyle,
                                 LPCWSTR lpClassName,
                                 LPCWSTR lpWindowName,
                                 DWORD dwStyle,
                                 int X,
                                 int Y,
                                 int nWidth,
                                 int nHeight,
                                 HWND hWndParent,
                                 HMENU hMenu,
                                 HINSTANCE hInstance,
                                 PVOID lpParam) {
    HWND hWnd = CreateWindowExW_Original(dwExStyle, lpClassName, lpWindowName,
                                         dwStyle, X, Y, nWidth, nHeight,
                                         hWndParent, hMenu, hInstance, lpParam);
    if (!hWnd) {
        return hWnd;
    }

    OnWindowCreated(hWnd, hWndParent, lpClassName, __FUNCTION__);

    return hWnd;
}

using CreateWindowInBand_t = HWND(WINAPI*)(DWORD dwExStyle,
                                           LPCWSTR lpClassName,
                                           LPCWSTR lpWindowName,
                                           DWORD dwStyle,
                                           int X,
                                           int Y,
                                           int nWidth,
                                           int nHeight,
                                           HWND hWndParent,
                                           HMENU hMenu,
                                           HINSTANCE hInstance,
                                           PVOID lpParam,
                                           DWORD dwBand);
CreateWindowInBand_t CreateWindowInBand_Original;
HWND WINAPI CreateWindowInBand_Hook(DWORD dwExStyle,
                                    LPCWSTR lpClassName,
                                    LPCWSTR lpWindowName,
                                    DWORD dwStyle,
                                    int X,
                                    int Y,
                                    int nWidth,
                                    int nHeight,
                                    HWND hWndParent,
                                    HMENU hMenu,
                                    HINSTANCE hInstance,
                                    PVOID lpParam,
                                    DWORD dwBand) {
    HWND hWnd = CreateWindowInBand_Original(
        dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight,
        hWndParent, hMenu, hInstance, lpParam, dwBand);
    if (!hWnd) {
        return hWnd;
    }

    OnWindowCreated(hWnd, hWndParent, lpClassName, __FUNCTION__);

    return hWnd;
}

using CreateWindowInBandEx_t = HWND(WINAPI*)(DWORD dwExStyle,
                                             LPCWSTR lpClassName,
                                             LPCWSTR lpWindowName,
                                             DWORD dwStyle,
                                             int X,
                                             int Y,
                                             int nWidth,
                                             int nHeight,
                                             HWND hWndParent,
                                             HMENU hMenu,
                                             HINSTANCE hInstance,
                                             PVOID lpParam,
                                             DWORD dwBand,
                                             DWORD dwTypeFlags);
CreateWindowInBandEx_t CreateWindowInBandEx_Original;
HWND WINAPI CreateWindowInBandEx_Hook(DWORD dwExStyle,
                                      LPCWSTR lpClassName,
                                      LPCWSTR lpWindowName,
                                      DWORD dwStyle,
                                      int X,
                                      int Y,
                                      int nWidth,
                                      int nHeight,
                                      HWND hWndParent,
                                      HMENU hMenu,
                                      HINSTANCE hInstance,
                                      PVOID lpParam,
                                      DWORD dwBand,
                                      DWORD dwTypeFlags) {
    HWND hWnd = CreateWindowInBandEx_Original(
        dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight,
        hWndParent, hMenu, hInstance, lpParam, dwBand, dwTypeFlags);
    if (!hWnd) {
        return hWnd;
    }

    OnWindowCreated(hWnd, hWndParent, lpClassName, __FUNCTION__);

    return hWnd;
}

PFN_INITIALIZE_XAML_DIAGNOSTICS_EX InitializeXamlDiagnosticsEx_Original;
HRESULT WINAPI
InitializeXamlDiagnosticsEx_Hook(_In_ PCWSTR endPointName,
                                 _In_ DWORD pid,
                                 _In_ PCWSTR wszDllXamlDiagnostics,
                                 _In_ PCWSTR wszTAPDllName,
                                 _In_ CLSID tapClsid,
                                 _In_opt_ PCWSTR wszInitializationData) {
    if (g_inInjectWindhawkTAP) {
        return InitializeXamlDiagnosticsEx_Original(
            endPointName, pid, wszDllXamlDiagnostics, wszTAPDllName, tapClsid,
            wszInitializationData);
    }

    bool blockCall = false;

    switch (g_settings.xamlDiagnosticsHandling) {
        case XamlDiagnosticsHandling::kAlert: {
            void* retAddress = __builtin_return_address(0);

            WCHAR modulePath[MAX_PATH];
            PCWSTR modulePathStr = L"<unknown>";
            HMODULE module;
            if (GetModuleHandleEx(
                    GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                        GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                    reinterpret_cast<LPCWSTR>(retAddress), &module)) {
                switch (GetModuleFileName(module, modulePath,
                                          ARRAYSIZE(modulePath))) {
                    case 0:
                    case ARRAYSIZE(modulePath):
                        break;

                    default:
                        modulePathStr = modulePath;
                        break;
                }
            }

            WCHAR message[1024];
            _snwprintf_s(
                message, _TRUNCATE,
                L"The following module is trying to use XAML diagnostics:\n\n"
                L"%s\n\n"
                L"There can only be one consumer at a time. Blocking it might "
                L"break that module, but allowing it might break this mod.\n\n"
                L"Do you want to block it?\n\n"
                L"Note: You can change this behavior in the mod settings.",
                modulePathStr);
            int result = MessageBox(nullptr, message,
                                    L"Windows 11 Taskbar Styler - Windhawk",
                                    MB_YESNO | MB_ICONQUESTION | MB_TOPMOST);
            blockCall = (result == IDYES);
            break;
        }

        case XamlDiagnosticsHandling::kBlock:
            blockCall = true;
            break;

        case XamlDiagnosticsHandling::kAllow:
            blockCall = false;
            break;
    }

    if (blockCall) {
        Wh_Log(L"Blocking InitializeXamlDiagnosticsEx call");
        // Return success to avoid exception in the caller.
        return S_OK;
    }

    Wh_Log(L"Allowing InitializeXamlDiagnosticsEx call");
    return InitializeXamlDiagnosticsEx_Original(
        endPointName, pid, wszDllXamlDiagnostics, wszTAPDllName, tapClsid,
        wszInitializationData);
}

bool HookInitializeXamlDiagnosticsExIfNeeded() {
    if (InitializeXamlDiagnosticsEx_Original) {
        return false;  // Already hooked
    }

    const HMODULE wux = GetModuleHandle(L"Windows.UI.Xaml.dll");
    if (!wux) {
        return false;  // DLL not loaded yet
    }

    const auto ixde = reinterpret_cast<PFN_INITIALIZE_XAML_DIAGNOSTICS_EX>(
        GetProcAddress(wux, "InitializeXamlDiagnosticsEx"));
    if (!ixde) {
        return false;
    }

    Wh_Log(L"Hooking InitializeXamlDiagnosticsEx to handle other consumers");
    return WindhawkUtils::SetFunctionHook(
        ixde, InitializeXamlDiagnosticsEx_Hook,
        &InitializeXamlDiagnosticsEx_Original);
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);

    if (module && !InitializeXamlDiagnosticsEx_Original && lpLibFileName) {
        PCWSTR fileName = wcsrchr(lpLibFileName, L'\\');
        fileName = fileName ? fileName + 1 : lpLibFileName;
        if (_wcsicmp(fileName, L"Windows.UI.Xaml.dll") == 0 &&
            HookInitializeXamlDiagnosticsExIfNeeded()) {
            Wh_ApplyHookOperations();
        }
    }

    return module;
}

using RegOpenKeyExW_t = decltype(&RegOpenKeyExW);
RegOpenKeyExW_t RegOpenKeyExW_Original;
LSTATUS WINAPI RegOpenKeyExW_Hook(HKEY hKey,
                                  LPCWSTR lpSubKey,
                                  DWORD ulOptions,
                                  REGSAM samDesired,
                                  PHKEY phkResult) {
    LSTATUS result = RegOpenKeyExW_Original(hKey, lpSubKey, ulOptions,
                                            samDesired, phkResult);
    if (result == ERROR_SUCCESS || !g_reportCompositionDiagAsDisabled ||
        hKey != HKEY_LOCAL_MACHINE || !lpSubKey ||
        _wcsicmp(lpSubKey, L"Software\\Microsoft\\XAML\\Debug") != 0) {
        return result;
    }

    // The key usually doesn't exist, and the value isn't queried unless the key
    // could be opened, so hand out a key which does exist.
    Wh_Log(L"Substituting the XAML debug key");
    return RegOpenKeyExW_Original(HKEY_LOCAL_MACHINE, L"Software\\Microsoft",
                                  ulOptions, samDesired, phkResult);
}

using RegQueryValueExW_t = decltype(&RegQueryValueExW);
RegQueryValueExW_t RegQueryValueExW_Original;
LSTATUS WINAPI RegQueryValueExW_Hook(HKEY hKey,
                                     LPCWSTR lpValueName,
                                     LPDWORD lpReserved,
                                     LPDWORD lpType,
                                     LPBYTE lpData,
                                     LPDWORD lpcbData) {
    if (!g_reportCompositionDiagAsDisabled || !lpValueName ||
        _wcsicmp(lpValueName, L"DisableCompositionDiag") != 0) {
        return RegQueryValueExW_Original(hKey, lpValueName, lpReserved, lpType,
                                         lpData, lpcbData);
    }

    Wh_Log(L"Reporting DisableCompositionDiag as set");

    if (lpType) {
        *lpType = REG_DWORD;
    }

    if (lpData && (!lpcbData || *lpcbData < sizeof(DWORD))) {
        if (lpcbData) {
            *lpcbData = sizeof(DWORD);
        }
        return ERROR_MORE_DATA;
    }

    if (lpData) {
        *reinterpret_cast<DWORD*>(lpData) = 1;
    }

    if (lpcbData) {
        *lpcbData = sizeof(DWORD);
    }

    return ERROR_SUCCESS;
}

std::vector<HWND> GetXamlHostWnds() {
    struct ENUM_WINDOWS_PARAM {
        std::vector<HWND>* hWnds;
    };

    std::vector<HWND> hWnds;
    ENUM_WINDOWS_PARAM param = {&hWnds};
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            ENUM_WINDOWS_PARAM& param = *(ENUM_WINDOWS_PARAM*)lParam;

            DWORD dwProcessId = 0;
            if (!GetWindowThreadProcessId(hWnd, &dwProcessId) ||
                dwProcessId != GetCurrentProcessId()) {
                return TRUE;
            }

            WCHAR szClassName[32];
            if (GetClassName(hWnd, szClassName, ARRAYSIZE(szClassName)) == 0) {
                return TRUE;
            }

            if (_wcsicmp(szClassName, L"XamlExplorerHostIslandWindow") == 0 ||
                _wcsicmp(szClassName, L"Shell_InputSwitchTopLevelWindow") ==
                    0) {
                param.hWnds->push_back(hWnd);
            }

            return TRUE;
        },
        (LPARAM)&param);

    return hWnds;
}

HWND FindCurrentProcessTaskbarWnd() {
    HWND hTaskbarWnd = nullptr;

    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD dwProcessId;
            WCHAR className[32];
            if (GetWindowThreadProcessId(hWnd, &dwProcessId) &&
                dwProcessId == GetCurrentProcessId() &&
                GetClassName(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(lParam) = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&hTaskbarWnd));

    return hTaskbarWnd;
}

HWND GetTaskbarUiWnd() {
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd) {
        return nullptr;
    }

    return FindWindowEx(hTaskbarWnd, nullptr,
                        L"Windows.UI.Composition.DesktopWindowContentBridge",
                        nullptr);
}

void LoadSettings() {
    // Preserve native taskbar hit targets and never block another XAML consumer.
    g_settings.clickThroughTaskbar = false;
    g_settings.xamlDiagnosticsHandling = XamlDiagnosticsHandling::kAlert;
    PanelIslandsAdaptive::ReadOptions();
}

bool CleanupTrackedNativeUiThreads() noexcept {
    bool clean = true;
    try {
        for (DWORD threadId : SnapshotNativeUiThreads()) {
            if (threadId == GetCurrentThreadId()) {
                if (!TryCleanupNativeUiThread())
                    clean = false;
                continue;
            }
            HWND hWnd = FindThreadWindow(threadId);
            DWORD pid = 0;
            if (!hWnd || GetWindowThreadProcessId(hWnd, &pid) != threadId ||
                pid != GetCurrentProcessId()) {
                clean = false;
                continue;
            }
            if (!RunFromWindowThread(
                    hWnd,
                    [](PVOID) {
                        // Evaluate TLS on the OWNER, not the requesting worker. A
                        // refused cleanup is a failed dispatch (never Completed).
                        if (!TryCleanupNativeUiThread())
                            throw winrt::hresult_error(E_ABORT);
                    },
                    nullptr))
                clean = false;
        }
        clean = clean && SnapshotNativeUiThreads().empty();
    } catch (...) {
        clean = false;
    }
    return clean;
}
bool InitializeKnownNativeTaskbarHosts() noexcept {
    bool found = false;
    try {
        auto windows = GetXamlHostWnds();
        if (HWND primary = GetTaskbarUiWnd())
            windows.insert(windows.begin(), primary);
        std::vector<DWORD> seen;
        for (HWND hWnd : windows) {
            if (!g_nativeInitializationAllowed.load(std::memory_order_acquire))
                break;
            DWORD pid = 0;
            DWORD tid = GetWindowThreadProcessId(hWnd, &pid);
            if (!tid || pid != GetCurrentProcessId() ||
                std::find(seen.begin(), seen.end(), tid) != seen.end())
                continue;
            seen.push_back(tid);
            if (!RunFromWindowThread(
                    hWnd, [](PVOID) { InitializeForCurrentThread(); },
                    nullptr)) {
                QuarantineWatcher();
                return false;
            }
            found = true;
        }
    } catch (...) {
        QuarantineWatcher();
        return false;
    }
    return found &&
           g_nativeInitializationAllowed.load(std::memory_order_acquire);
}
BOOL Wh_ModInit() {
    if (!OpenNativeInitializationGate())
        return FALSE;
    PanelIslandsAllowSamples();
    Wh_Log(L">");

    LoadSettings();

    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                   &CreateWindowExW_Original);

    HMODULE user32Module =
        LoadLibraryEx(L"user32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (user32Module) {
        auto pCreateWindowInBand = (CreateWindowInBand_t)GetProcAddress(
            user32Module, "CreateWindowInBand");
        if (pCreateWindowInBand) {
            WindhawkUtils::SetFunctionHook(pCreateWindowInBand,
                                           CreateWindowInBand_Hook,
                                           &CreateWindowInBand_Original);
        }

        auto pCreateWindowInBandEx = (CreateWindowInBandEx_t)GetProcAddress(
            user32Module, "CreateWindowInBandEx");
        if (pCreateWindowInBandEx) {
            WindhawkUtils::SetFunctionHook(pCreateWindowInBandEx,
                                           CreateWindowInBandEx_Hook,
                                           &CreateWindowInBandEx_Original);
        }
    }

    HMODULE kernelBaseModule = GetModuleHandle(L"kernelbase.dll");
    auto pKernelBaseLoadLibraryExW = (decltype(&LoadLibraryExW))GetProcAddress(
        kernelBaseModule, "LoadLibraryExW");
    WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,
                                   LoadLibraryExW_Hook,
                                   &LoadLibraryExW_Original);

    auto pKernelBaseRegOpenKeyExW =
        (RegOpenKeyExW_t)GetProcAddress(kernelBaseModule, "RegOpenKeyExW");
    WindhawkUtils::SetFunctionHook(pKernelBaseRegOpenKeyExW, RegOpenKeyExW_Hook,
                                   &RegOpenKeyExW_Original);

    auto pKernelBaseRegQueryValueExW = (RegQueryValueExW_t)GetProcAddress(
        kernelBaseModule, "RegQueryValueExW");
    WindhawkUtils::SetFunctionHook(pKernelBaseRegQueryValueExW,
                                   RegQueryValueExW_Hook,
                                   &RegQueryValueExW_Original);

    // Hook immediately if DLL is already loaded.
    HookInitializeXamlDiagnosticsExIfNeeded();

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");
    if (InitializeKnownNativeTaskbarHosts())
        InitializeSettingsAndTap();
}

void Wh_ModUninit() {
    CloseNativeInitializationGate();
    PanelIslandsStopWorker();
    Wh_Log(L">");

    HWND restartExplorerPromptWindow = g_restartExplorerPromptWindow;
    if (restartExplorerPromptWindow) {
        PostMessage(restartExplorerPromptWindow, WM_CLOSE, 0, 0);
    }

    if (g_restartExplorerPromptThread) {
        WaitForSingleObject(g_restartExplorerPromptThread, INFINITE);
        CloseHandle(g_restartExplorerPromptThread);
        g_restartExplorerPromptThread = nullptr;
    }

    auto unadvisedWatcher = UninitializeSettingsAndTap();
    const bool clean = CleanupTrackedNativeUiThreads();
    ReleaseUnadvisedVisualTreeWatcher(std::move(unadvisedWatcher));
    if (!clean)
        QuarantineWatcher();
    PanelIslandsEnsureSafeUnload();
    PanelIslandsClearCache();
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");
    CloseNativeInitializationGate();
    PanelIslandsStopWorker();
    auto unadvisedWatcher = UninitializeSettingsAndTap();
    const bool clean = CleanupTrackedNativeUiThreads();
    ReleaseUnadvisedVisualTreeWatcher(std::move(unadvisedWatcher));
    PanelIslandsClearCache();
    // No new native/adaptive generation until every tracked UI thread and
    // the old diagnostics registration have acknowledged retirement.
    if (!clean || !CanResumeNativeInitialization()) {
        QuarantineWatcher();
        return;
    }
    LoadSettings();
    if (!PanelIslandsResumeAfterSettings() || !OpenNativeInitializationGate()) {
        PanelIslandsStopWorker();
        QuarantineWatcher();
        return;
    }
    if (InitializeKnownNativeTaskbarHosts())
        InitializeSettingsAndTap();
}
