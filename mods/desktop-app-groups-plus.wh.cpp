// ==WindhawkMod==
// @id              desktop-app-groups-plus
// @name            Desktop App Groups Plus
// @description     Group desktop icons into Start-menu-style folders by dragging one onto another
// @description:de-DE  Desktopsymbole in Ordner wie im Startmenü gruppieren, indem man eines auf ein anderes zieht
// @description:es-ES  Agrupa los iconos del escritorio en carpetas como las del menú Inicio arrastrando uno sobre otro
// @description:fr-FR  Regroupez les icônes du bureau dans des dossiers comme ceux du menu Démarrer en faisant glisser l'une sur l'autre
// @description:it-IT  Raggruppa le icone del desktop in cartelle come quelle del menu Start trascinandone una sull'altra
// @description:ja-JP  デスクトップのアイコンを別のアイコンにドラッグして、スタート メニューのようなフォルダーにまとめます
// @description:ko-KR  바탕 화면 아이콘을 다른 아이콘 위로 끌어 시작 메뉴처럼 폴더로 묶습니다
// @description:nl-NL  Groepeer bureaubladpictogrammen in mappen zoals in het Startmenu door het ene op het andere te slepen
// @description:pl-PL  Grupuj ikony pulpitu w foldery jak w menu Start, przeciągając jedną na drugą
// @description:pt-BR  Agrupe ícones da área de trabalho em pastas como as do menu Iniciar arrastando um sobre o outro
// @description:ru-RU  Объединяйте значки рабочего стола в папки, как в меню «Пуск», перетаскивая один значок на другой
// @description:tr-TR  Masaüstü simgelerini birini diğerinin üzerine sürükleyerek Başlat menüsündeki gibi klasörlerde gruplayın
// @description:uk-UA  Об'єднуйте значки робочого столу в папки, як у меню «Пуск», перетягуючи один значок на інший
// @description:zh-CN  将一个桌面图标拖到另一个上，即可像“开始”菜单那样把它们归入文件夹
// @description:zh-TW  將一個桌面圖示拖曳到另一個上，即可像「開始」功能表一樣將它們歸入資料夾
// @version         1.0.12
// @author          UseAbout
// @github          https://github.com/UseAbout
// @homepage        https://github.com/UseAbout/desktop-app-groups-plus
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -luuid -lole32 -lshell32 -lshlwapi -lcomctl32 -lgdi32 -lmsimg32 -ldwmapi -lshcore -ladvapi32 -luser32 -lcomdlg32 -ld2d1 -ldwrite
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Desktop App Groups Plus

A fork of **Desktop App Groups** by Markc719 (MIT License) for Windows 11 and Windhawk. Desktop App Groups Plus turns desktop shortcuts and files into groups that live on the desktop as customizable tiles, with many extra tile options on top of the original mod.

![Desktop App Groups Plus tiles on the desktop](https://raw.githubusercontent.com/UseAbout/desktop-app-groups-plus/main/docs/screenshots/en-tiles.png)

## Features

- **Tile shapes and proportions:** square, horizontal or vertical rectangle in 4:3, 3:2, 2:1 or 16:9; the icon grid adapts automatically.
- **Background styles:** glass, solid colour or outline; light, normal or dense background; corner roundness from small to fully round.
- **Labels and app counter:** show or hide the label, three label sizes, single-line mode with ellipsis, label colour (presets or any custom colour); app counter as a corner badge, in the label, or off.
- **Custom tile icon:** choose a picture (PNG, JPG, GIF, BMP or ICO) to show on a tile instead of the grid of app icons.
- **Windows accent colour:** a tile colour swatch that follows the Windows accent colour automatically.
- **Tile icon size:** small, normal or large icons inside the tile grid.
- **Tile shadow and hover highlight** in the Windows accent colour.
- **Keyboard navigation:** from the desktop, Tab selects the first tile (Shift+Tab the last), the arrow keys move between tiles, Home/End jump to the first/last tile, letters select a tile by name, Enter opens the group, F2 renames it, Shift+F10 (or the Menu key) opens the tile menu and Esc returns to the desktop icons. In the popup, arrows/Home/End move through the apps, Enter launches the selected app and typing jumps to an app by name.
- **Tile menu:** right-click a tile (or press Shift+F10) for Open, Rename, Open folder, Add files to group..., Duplicate group, Custom tile icon, Remove custom icon, Dissolve group (returns items to the Desktop), Arrange all tiles in a row/grid, Search all groups, Create backup, Export/Import groups and settings, and Delete group with confirmation (moves the folder to the Recycle Bin).
- **Groups in File Explorer:** while the mod runs, every group is also listed as a folder in File Explorer's Desktop folder and pinned in its navigation pane, with the group's own icon, so its shortcuts can be browsed in Explorer. The entry is hidden from the desktop icon grid (only the mod's tile is shown there). While the mod runs, the entries are registered for the current user so File Explorer, other apps and their Open/Save file dialogs all see them; they are added, renamed and removed automatically as groups change and are cleaned up when the mod is disabled or removed. This integration is on by default and can be turned off in the mod settings (**Show groups in File Explorer and other apps' file dialogs**), which keeps the per-user registry untouched and leaves only the desktop tiles. If Explorer exits unexpectedly or crashes, the registry entries may remain until the mod next starts or the standalone uninstaller removes them. With "Show all folders" enabled in Explorer, the redundant second Desktop entry (the plain Desktop folder, which never lists namespace items) is hidden so the Desktop with the groups is the only one.
- **Search across all groups:** press Ctrl+F on the desktop, choose "Search all groups..." in the tile menu, or use the optional global hotkey (Ctrl+Alt+Space by default, configurable in Windhawk settings). Search accepts several words in any order, finds groups by name, shows recently launched apps when the box is empty, and Ctrl+Enter or the right-click menu opens the file's location.
- **Per-monitor layout memory:** tile positions are remembered for up to 8 monitor arrangements (resolution, scaling, connected monitors) and restored when the layout comes back.
- **Drag behaviour:** snap to the desktop icon grid and screen edges, magnetic alignment to neighbouring tiles with guide lines, bring-to-front on click, lock in place; hold Ctrl while dropping files onto a group to copy them instead of moving them.
- **Two-page settings panel:** Basic and Advanced, for one group or all groups at once, with "Reset appearance to defaults" and "Reset to all-groups settings".
- **Export, import, duplicate and quick backup:** back up all groups and settings to a folder (`DesktopAppGroupsPlus-Backup.ini` plus copies of the group folders) and restore them later, duplicate a single group from its tile menu, or create a quick backup in one click (saved to Documents\DesktopAppGroupsPlus Backups, keeping the five newest copies).
- **Responsive by design:** shortcut icon stamps and the search index are built on the background group watcher thread, so the desktop thread doesn't open shortcuts on every refresh.
- **Localization:** the interface is fully translated into all 15 supported languages plus "Same as Windows".

## How to use

- **Create a group:** drag one desktop icon onto another. A new group tile appears where the icons were. Groups can also be created from the desktop "New" menu when installed with the standalone installer from the repository below.
- **Add apps or files:** drag shortcuts and files onto a group tile, or into an open group window; hold Ctrl while dropping to copy instead of moving. You can also drag icons onto each other, as in the original mod, or use "Add files to group..." in the tile menu.
- **Open a group:** click its tile. The popup shows the group's apps; the folder button opens the group as a normal folder window.
- **Rearrange or remove apps:** drag apps inside the popup. Drag an app out of the popup to take it out of the group. A group that is down to one app returns that app to the desktop and disappears (unless disabled in the group settings).
- **Rename a group:** click its name at the top of the popup, press F2, or use Rename in the tile menu / tile keyboard mode.
- **Right-click:** right-click an app in the popup for its usual menu (Open file location, Pin to taskbar, Properties, ...); right-click a tile for the group's own menu (see above).
- **Settings:** the gear button next to the group's name opens the Basic / Advanced settings panel (shape, proportions, style, background density, corners, icon grid, tile icon size, label, label colour, app counter, shadow, hover highlight, snapping and more). Apply changes to this group or all groups.
- **Colour-code groups:** pick one of eight presets, any custom colour, or the Windows accent colour (follows theme changes); the tile and popup are tinted to match.
- **Do not enable together with the original Desktop App Groups mod:** both mods handle desktop icon drops and create groups, so use one at a time. If you switch from the original mod, remove or disable it first.

## How groups are stored

Group folders are stored in `%LOCALAPPDATA%\DesktopAppGroups\Groups` and are drawn on the desktop as tiles. While the mod is running, each group is also listed as a folder in File Explorer's Desktop folder and pinned in its navigation pane (hidden from the desktop icon grid so only the tile is shown there); the entries are registered for the current user and removed when the mod is disabled or uninstalled, so File Explorer, other apps and their Open/Save file dialogs all see them. This is on by default and can be turned off in the mod settings (**Show groups in File Explorer and other apps' file dialogs**), leaving the registry untouched and showing groups only as desktop tiles. The list of registered groups is kept in Windhawk's storage. If Explorer exits unexpectedly or crashes, the registry entries may remain until the mod next starts or the standalone uninstaller removes them. The folders contain your shortcuts and files, plus a hidden `desktop.ini` and a `group-icon-*.ico` file used for their icon. **If you disable the mod or uninstall it, the tiles disappear and the grouped shortcuts stay in that folder** - copy or move them back to the desktop from `%LOCALAPPDATA%\DesktopAppGroups\Groups` if you want them on the desktop again. Existing folders on the desktop, including groups made by the original Desktop App Groups mod, are never moved automatically. The mod's own per-group data (order, settings) is kept in Windhawk's storage; with "Keep group data inside the group folders" enabled it is kept in each group's `desktop.ini` instead. The standalone installer adds the "New -> App Group" / "Create group" desktop menu entry.

## Uninstalling

Disable or remove the mod in Windhawk, or uninstall "Desktop App Groups Plus" from Windows Settings -> Apps -> Installed apps if it was installed with the standalone installer. Your grouped shortcuts and files remain in `%LOCALAPPDATA%\DesktopAppGroups\Groups`; move them back to the desktop manually if needed. The standalone uninstaller also saves the group list and settings to `group-data-backup.reg` / `group-settings-backup.reg` in `%LOCALAPPDATA%\DesktopAppGroups`, which the installer restores on a fresh install; delete that folder after uninstalling to remove everything. Windhawk itself stays installed and can be removed separately.

![Group popup and settings](https://raw.githubusercontent.com/UseAbout/desktop-app-groups-plus/main/docs/screenshots/en-popup.png)

Source code, 7-language documentation, screenshots and the standalone installer: https://github.com/UseAbout/desktop-app-groups-plus
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- language: auto
  $name: "Language"
  $name:de-DE: "Sprache"
  $name:es-ES: "Idioma"
  $name:fr-FR: "Langue"
  $name:it-IT: "Lingua"
  $name:ja-JP: "言語"
  $name:ko-KR: "언어"
  $name:nl-NL: "Taal"
  $name:pl-PL: "Język"
  $name:pt-BR: "Idioma"
  $name:ru-RU: "Язык"
  $name:tr-TR: "Dil"
  $name:uk-UA: "Мова"
  $name:zh-CN: "语言"
  $name:zh-TW: "語言"
  $description: "The language of the popup, its settings panel and new group names."
  $description:de-DE: "Die Sprache des Popups, seines Einstellungsbereichs und neuer Gruppennamen."
  $description:es-ES: "El idioma de la ventana emergente, su panel de configuración y los nombres de los grupos nuevos."
  $description:fr-FR: "La langue de la fenêtre, de son panneau de paramètres et des noms des nouveaux groupes."
  $description:it-IT: "La lingua del popup, del suo pannello impostazioni e dei nomi dei nuovi gruppi."
  $description:ja-JP: "ポップアップ、設定パネル、新しいグループ名の言語です。"
  $description:ko-KR: "팝업, 설정 패널, 새 그룹 이름의 언어입니다."
  $description:nl-NL: "De taal van de pop-up, het instellingenpaneel en de namen van nieuwe groepen."
  $description:pl-PL: "Język okienka, jego panelu ustawień i nazw nowych grup."
  $description:pt-BR: "O idioma da janela pop-up, do painel de configurações e dos nomes de novos grupos."
  $description:ru-RU: "Язык всплывающего окна, панели настроек и названий новых групп."
  $description:tr-TR: "Açılır pencerenin, ayarlar panelinin ve yeni grup adlarının dili."
  $description:uk-UA: "Мова спливного вікна, панелі налаштувань і назв нових груп."
  $description:zh-CN: "弹出窗口、设置面板和新组名称所用的语言。"
  $description:zh-TW: "快顯視窗、設定面板和新群組名稱所用的語言。"
  $options:
  - auto: "Same as Windows"
  - en: "English"
  - de: "Deutsch"
  - es: "Español"
  - fr: "Français"
  - it: "Italiano"
  - ja: "日本語"
  - ko: "한국어"
  - nl: "Nederlands"
  - pl: "Polski"
  - pt: "Português (Brasil)"
  - ru: "Русский"
  - tr: "Türkçe"
  - uk: "Українська"
  - zh-CN: "简体中文"
  - zh-TW: "繁體中文"
  $options:de-DE:
  - auto: "Wie Windows"
  - en: "English"
  - de: "Deutsch"
  - es: "Español"
  - fr: "Français"
  - it: "Italiano"
  - ja: "日本語"
  - ko: "한국어"
  - nl: "Nederlands"
  - pl: "Polski"
  - pt: "Português (Brasil)"
  - ru: "Русский"
  - tr: "Türkçe"
  - uk: "Українська"
  - zh-CN: "简体中文"
  - zh-TW: "繁體中文"
  $options:es-ES:
  - auto: "Igual que Windows"
  - en: "English"
  - de: "Deutsch"
  - es: "Español"
  - fr: "Français"
  - it: "Italiano"
  - ja: "日本語"
  - ko: "한국어"
  - nl: "Nederlands"
  - pl: "Polski"
  - pt: "Português (Brasil)"
  - ru: "Русский"
  - tr: "Türkçe"
  - uk: "Українська"
  - zh-CN: "简体中文"
  - zh-TW: "繁體中文"
  $options:fr-FR:
  - auto: "Comme Windows"
  - en: "English"
  - de: "Deutsch"
  - es: "Español"
  - fr: "Français"
  - it: "Italiano"
  - ja: "日本語"
  - ko: "한국어"
  - nl: "Nederlands"
  - pl: "Polski"
  - pt: "Português (Brasil)"
  - ru: "Русский"
  - tr: "Türkçe"
  - uk: "Українська"
  - zh-CN: "简体中文"
  - zh-TW: "繁體中文"
  $options:it-IT:
  - auto: "Come Windows"
  - en: "English"
  - de: "Deutsch"
  - es: "Español"
  - fr: "Français"
  - it: "Italiano"
  - ja: "日本語"
  - ko: "한국어"
  - nl: "Nederlands"
  - pl: "Polski"
  - pt: "Português (Brasil)"
  - ru: "Русский"
  - tr: "Türkçe"
  - uk: "Українська"
  - zh-CN: "简体中文"
  - zh-TW: "繁體中文"
  $options:ja-JP:
  - auto: "Windows と同じ"
  - en: "English"
  - de: "Deutsch"
  - es: "Español"
  - fr: "Français"
  - it: "Italiano"
  - ja: "日本語"
  - ko: "한국어"
  - nl: "Nederlands"
  - pl: "Polski"
  - pt: "Português (Brasil)"
  - ru: "Русский"
  - tr: "Türkçe"
  - uk: "Українська"
  - zh-CN: "简体中文"
  - zh-TW: "繁體中文"
  $options:ko-KR:
  - auto: "Windows와 같게"
  - en: "English"
  - de: "Deutsch"
  - es: "Español"
  - fr: "Français"
  - it: "Italiano"
  - ja: "日本語"
  - ko: "한국어"
  - nl: "Nederlands"
  - pl: "Polski"
  - pt: "Português (Brasil)"
  - ru: "Русский"
  - tr: "Türkçe"
  - uk: "Українська"
  - zh-CN: "简体中文"
  - zh-TW: "繁體中文"
  $options:nl-NL:
  - auto: "Zoals Windows"
  - en: "English"
  - de: "Deutsch"
  - es: "Español"
  - fr: "Français"
  - it: "Italiano"
  - ja: "日本語"
  - ko: "한국어"
  - nl: "Nederlands"
  - pl: "Polski"
  - pt: "Português (Brasil)"
  - ru: "Русский"
  - tr: "Türkçe"
  - uk: "Українська"
  - zh-CN: "简体中文"
  - zh-TW: "繁體中文"
  $options:pl-PL:
  - auto: "Taki jak w Windows"
  - en: "English"
  - de: "Deutsch"
  - es: "Español"
  - fr: "Français"
  - it: "Italiano"
  - ja: "日本語"
  - ko: "한국어"
  - nl: "Nederlands"
  - pl: "Polski"
  - pt: "Português (Brasil)"
  - ru: "Русский"
  - tr: "Türkçe"
  - uk: "Українська"
  - zh-CN: "简体中文"
  - zh-TW: "繁體中文"
  $options:pt-BR:
  - auto: "Igual ao Windows"
  - en: "English"
  - de: "Deutsch"
  - es: "Español"
  - fr: "Français"
  - it: "Italiano"
  - ja: "日本語"
  - ko: "한국어"
  - nl: "Nederlands"
  - pl: "Polski"
  - pt: "Português (Brasil)"
  - ru: "Русский"
  - tr: "Türkçe"
  - uk: "Українська"
  - zh-CN: "简体中文"
  - zh-TW: "繁體中文"
  $options:ru-RU:
  - auto: "Как в Windows"
  - en: "English"
  - de: "Deutsch"
  - es: "Español"
  - fr: "Français"
  - it: "Italiano"
  - ja: "日本語"
  - ko: "한국어"
  - nl: "Nederlands"
  - pl: "Polski"
  - pt: "Português (Brasil)"
  - ru: "Русский"
  - tr: "Türkçe"
  - uk: "Українська"
  - zh-CN: "简体中文"
  - zh-TW: "繁體中文"
  $options:tr-TR:
  - auto: "Windows ile aynı"
  - en: "English"
  - de: "Deutsch"
  - es: "Español"
  - fr: "Français"
  - it: "Italiano"
  - ja: "日本語"
  - ko: "한국어"
  - nl: "Nederlands"
  - pl: "Polski"
  - pt: "Português (Brasil)"
  - ru: "Русский"
  - tr: "Türkçe"
  - uk: "Українська"
  - zh-CN: "简体中文"
  - zh-TW: "繁體中文"
  $options:uk-UA:
  - auto: "Як у Windows"
  - en: "English"
  - de: "Deutsch"
  - es: "Español"
  - fr: "Français"
  - it: "Italiano"
  - ja: "日本語"
  - ko: "한국어"
  - nl: "Nederlands"
  - pl: "Polski"
  - pt: "Português (Brasil)"
  - ru: "Русский"
  - tr: "Türkçe"
  - uk: "Українська"
  - zh-CN: "简体中文"
  - zh-TW: "繁體中文"
  $options:zh-CN:
  - auto: "与 Windows 相同"
  - en: "English"
  - de: "Deutsch"
  - es: "Español"
  - fr: "Français"
  - it: "Italiano"
  - ja: "日本語"
  - ko: "한국어"
  - nl: "Nederlands"
  - pl: "Polski"
  - pt: "Português (Brasil)"
  - ru: "Русский"
  - tr: "Türkçe"
  - uk: "Українська"
  - zh-CN: "简体中文"
  - zh-TW: "繁體中文"
  $options:zh-TW:
  - auto: "與 Windows 相同"
  - en: "English"
  - de: "Deutsch"
  - es: "Español"
  - fr: "Français"
  - it: "Italiano"
  - ja: "日本語"
  - ko: "한국어"
  - nl: "Nederlands"
  - pl: "Polski"
  - pt: "Português (Brasil)"
  - ru: "Русский"
  - tr: "Türkçe"
  - uk: "Українська"
  - zh-CN: "简体中文"
  - zh-TW: "繁體中文"
- groupTrigger: hover
  $name: "How to create a group"
  $name:de-DE: "Gruppe erstellen durch"
  $name:es-ES: "Cómo crear un grupo"
  $name:fr-FR: "Créer un groupe"
  $name:it-IT: "Come creare un gruppo"
  $name:ja-JP: "グループの作成方法"
  $name:ko-KR: "그룹 만드는 방법"
  $name:nl-NL: "Een groep maken door"
  $name:pl-PL: "Jak tworzyć grupę"
  $name:pt-BR: "Como criar um grupo"
  $name:ru-RU: "Как создать группу"
  $name:tr-TR: "Grup oluşturma yöntemi"
  $name:uk-UA: "Як створити групу"
  $name:zh-CN: "如何创建组"
  $name:zh-TW: "如何建立群組"
  $options:
  - hover: "Hover over an icon for a moment, then drop"
  - shift: "Hold Shift while dropping"
  - always: "Always group when dropping onto an icon"
  $options:de-DE:
  - hover: "Kurz über einem Symbol verweilen, dann ablegen"
  - shift: "Beim Ablegen Umschalt gedrückt halten"
  - always: "Immer beim Ablegen auf ein Symbol"
  $options:es-ES:
  - hover: "Mantener el puntero un momento sobre un icono y soltar"
  - shift: "Mantener Mayús al soltar"
  - always: "Agrupar siempre al soltar sobre un icono"
  $options:fr-FR:
  - hover: "Survoler une icône un instant, puis déposer"
  - shift: "Maintenir Maj en déposant"
  - always: "Toujours grouper en déposant sur une icône"
  $options:it-IT:
  - hover: "Tieni il puntatore su un'icona per un momento, poi rilascia"
  - shift: "Tieni premuto Maiusc mentre rilasci"
  - always: "Raggruppa sempre rilasciando su un'icona"
  $options:ja-JP:
  - hover: "アイコンの上で少し待ってからドロップ"
  - shift: "Shift キーを押しながらドロップ"
  - always: "アイコンにドロップすると常にグループ化"
  $options:ko-KR:
  - hover: "아이콘 위에 잠시 머문 뒤 놓기"
  - shift: "놓을 때 Shift 키 누르기"
  - always: "아이콘 위에 놓으면 항상 그룹화"
  $options:nl-NL:
  - hover: "Even boven een pictogram te blijven en dan los te laten"
  - shift: "Shift ingedrukt te houden bij het loslaten"
  - always: "Altijd te groeperen bij loslaten op een pictogram"
  $options:pl-PL:
  - hover: "Przytrzymaj chwilę nad ikoną, potem upuść"
  - shift: "Przytrzymaj Shift podczas upuszczania"
  - always: "Zawsze grupuj po upuszczeniu na ikonę"
  $options:pt-BR:
  - hover: "Parar sobre um ícone por um instante e soltar"
  - shift: "Segurar Shift ao soltar"
  - always: "Sempre agrupar ao soltar sobre um ícone"
  $options:ru-RU:
  - hover: "Задержать значок над другим, затем отпустить"
  - shift: "Удерживать Shift при отпускании"
  - always: "Всегда группировать при отпускании на значок"
  $options:tr-TR:
  - hover: "Bir simgenin üzerinde kısa süre bekleyip bırakın"
  - shift: "Bırakırken Shift tuşunu basılı tutun"
  - always: "Bir simgenin üzerine bırakınca her zaman gruplayın"
  $options:uk-UA:
  - hover: "Затримати значок над іншим, потім відпустити"
  - shift: "Утримувати Shift під час відпускання"
  - always: "Завжди групувати під час відпускання на значок"
  $options:zh-CN:
  - hover: "在图标上停留片刻后松开"
  - shift: "松开时按住 Shift"
  - always: "拖到图标上松开时总是创建组"
  $options:zh-TW:
  - hover: "在圖示上停留片刻後放開"
  - shift: "放開時按住 Shift"
  - always: "拖曳到圖示上放開時一律建立群組"
- hoverDelay: 600
  $name: "Hover time (milliseconds)"
  $name:de-DE: "Verweildauer (Millisekunden)"
  $name:es-ES: "Tiempo sobre el icono (milisegundos)"
  $name:fr-FR: "Durée de survol (millisecondes)"
  $name:it-IT: "Tempo di attesa (millisecondi)"
  $name:ja-JP: "待ち時間 (ミリ秒)"
  $name:ko-KR: "머무는 시간(밀리초)"
  $name:nl-NL: "Wachttijd (milliseconden)"
  $name:pl-PL: "Czas przytrzymania (milisekundy)"
  $name:pt-BR: "Tempo parado (milissegundos)"
  $name:ru-RU: "Время задержки (миллисекунды)"
  $name:tr-TR: "Bekleme süresi (milisaniye)"
  $name:uk-UA: "Час затримки (мілісекунди)"
  $name:zh-CN: "停留时间（毫秒）"
  $name:zh-TW: "停留時間（毫秒）"
  $description: "Only used with the \"hover\" option. 1000 = one second."
  $description:de-DE: "Nur für die Option „verweilen“. 1000 = eine Sekunde."
  $description:es-ES: "Solo con la opción de mantener el puntero. 1000 = un segundo."
  $description:fr-FR: "Uniquement avec l'option « survoler ». 1000 = une seconde."
  $description:it-IT: "Usato solo con l'opzione del puntatore. 1000 = un secondo."
  $description:ja-JP: "「少し待つ」オプションでのみ使用します。1000 = 1 秒。"
  $description:ko-KR: "\"잠시 머물기\" 옵션에서만 사용합니다. 1000 = 1초."
  $description:nl-NL: "Alleen bij de optie om even te blijven. 1000 = één seconde."
  $description:pl-PL: "Tylko przy opcji przytrzymania. 1000 = jedna sekunda."
  $description:pt-BR: "Usado só com a opção de parar sobre o ícone. 1000 = um segundo."
  $description:ru-RU: "Только для варианта с задержкой. 1000 = одна секунда."
  $description:tr-TR: "Yalnızca bekleme seçeneğinde kullanılır. 1000 = bir saniye."
  $description:uk-UA: "Лише для варіанта із затримкою. 1000 = одна секунда."
  $description:zh-CN: "仅用于“停留片刻”选项。1000 = 1 秒。"
  $description:zh-TW: "僅用於「停留片刻」選項。1000 = 1 秒。"
- openWith: single
  $name: "Open groups with"
  $name:de-DE: "Gruppen öffnen mit"
  $name:es-ES: "Abrir los grupos con"
  $name:fr-FR: "Ouvrir les groupes par"
  $name:it-IT: "Apri i gruppi con"
  $name:ja-JP: "グループを開く方法"
  $name:ko-KR: "그룹 여는 방법"
  $name:nl-NL: "Groepen openen met"
  $name:pl-PL: "Otwieraj grupy"
  $name:pt-BR: "Abrir grupos com"
  $name:ru-RU: "Открывать группы"
  $name:tr-TR: "Grupları açma yöntemi"
  $name:uk-UA: "Відкривати групи"
  $name:zh-CN: "打开组的方式"
  $name:zh-TW: "開啟群組的方式"
  $options:
  - single: "A single click, like Start menu folders"
  - double: "A double-click, like normal folders"
  - hover: "Hovering over them (a click opens them too)"
  $options:de-DE:
  - single: "Einfachklick, wie Ordner im Startmenü"
  - double: "Doppelklick, wie normale Ordner"
  - hover: "Darauf zeigen (ein Klick öffnet sie auch)"
  $options:es-ES:
  - single: "Un clic, como las carpetas del menú Inicio"
  - double: "Doble clic, como las carpetas normales"
  - hover: "Pasando el puntero por encima (un clic también los abre)"
  $options:fr-FR:
  - single: "Un clic, comme les dossiers du menu Démarrer"
  - double: "Un double-clic, comme les dossiers normaux"
  - hover: "Le survol (un clic les ouvre aussi)"
  $options:it-IT:
  - single: "Un clic, come le cartelle del menu Start"
  - double: "Un doppio clic, come le cartelle normali"
  - hover: "Passandoci sopra (anche un clic li apre)"
  $options:ja-JP:
  - single: "シングルクリック (スタート メニューのフォルダーと同じ)"
  - double: "ダブルクリック (通常のフォルダーと同じ)"
  - hover: "マウスを重ねる (クリックでも開きます)"
  $options:ko-KR:
  - single: "한 번 클릭(시작 메뉴 폴더처럼)"
  - double: "두 번 클릭(일반 폴더처럼)"
  - hover: "마우스 올리기(클릭해도 열림)"
  $options:nl-NL:
  - single: "Eén klik, zoals mappen in het Startmenu"
  - double: "Dubbelklikken, zoals gewone mappen"
  - hover: "Erboven zweven (een klik opent ze ook)"
  $options:pl-PL:
  - single: "Jednym kliknięciem, jak foldery w menu Start"
  - double: "Dwukrotnym kliknięciem, jak zwykłe foldery"
  - hover: "Po najechaniu kursorem (kliknięcie też je otwiera)"
  $options:pt-BR:
  - single: "Um clique, como as pastas do menu Iniciar"
  - double: "Clique duplo, como pastas normais"
  - hover: "Passando o mouse por cima (um clique também abre)"
  $options:ru-RU:
  - single: "Одним щелчком, как папки в меню «Пуск»"
  - double: "Двойным щелчком, как обычные папки"
  - hover: "При наведении (щелчок тоже открывает)"
  $options:tr-TR:
  - single: "Tek tıklama, Başlat menüsü klasörleri gibi"
  - double: "Çift tıklama, normal klasörler gibi"
  - hover: "Üzerine gelme (tıklama da açar)"
  $options:uk-UA:
  - single: "Одним клацанням, як папки в меню «Пуск»"
  - double: "Подвійним клацанням, як звичайні папки"
  - hover: "Під час наведення (клацання теж відкриває)"
  $options:zh-CN:
  - single: "单击，像“开始”菜单中的文件夹"
  - double: "双击，像普通文件夹"
  - hover: "鼠标悬停（单击也能打开）"
  $options:zh-TW:
  - single: "按一下，就像「開始」功能表中的資料夾"
  - double: "按兩下，就像一般資料夾"
  - hover: "滑鼠停留（按一下也能開啟）"
- openHoverDelay: 400
  $name: "Hover time before opening (milliseconds)"
  $name:de-DE: "Verweildauer vor dem Öffnen (Millisekunden)"
  $name:es-ES: "Tiempo antes de abrir al pasar el puntero (milisegundos)"
  $name:fr-FR: "Durée de survol avant ouverture (millisecondes)"
  $name:it-IT: "Tempo prima dell'apertura al passaggio (millisecondi)"
  $name:ja-JP: "開くまでの待ち時間 (ミリ秒)"
  $name:ko-KR: "열기 전 머무는 시간(밀리초)"
  $name:nl-NL: "Wachttijd voor openen bij zweven (milliseconden)"
  $name:pl-PL: "Czas przed otwarciem po najechaniu (milisekundy)"
  $name:pt-BR: "Tempo antes de abrir ao passar o mouse (milissegundos)"
  $name:ru-RU: "Время наведения перед открытием (миллисекунды)"
  $name:tr-TR: "Üzerine gelince açılmadan önceki süre (milisaniye)"
  $name:uk-UA: "Час наведення перед відкриттям (мілісекунди)"
  $name:zh-CN: "悬停多久后打开（毫秒）"
  $name:zh-TW: "停留多久後開啟（毫秒）"
  $description: "Only used when opening by hovering. A popup opened this way closes again when the mouse moves away from it, unless you click inside it first."
  $description:de-DE: "Nur beim Öffnen durch Darauf-zeigen. Ein so geöffnetes Popup schließt sich wieder, wenn die Maus es verlässt, außer man klickt vorher hinein."
  $description:es-ES: "Solo al abrir pasando el puntero. Una ventana abierta así se cierra al apartar el ratón, salvo que antes hagas clic dentro."
  $description:fr-FR: "Uniquement pour l'ouverture au survol. Une fenêtre ouverte ainsi se referme quand la souris s'en éloigne, sauf si vous cliquez dedans avant."
  $description:it-IT: "Usato solo per l'apertura al passaggio del puntatore. Un popup aperto così si richiude quando il mouse si allontana, a meno che tu non ci clicchi dentro prima."
  $description:ja-JP: "マウスを重ねて開く場合のみ使用します。この方法で開いたポップアップは、先に中をクリックしない限り、マウスが離れると閉じます。"
  $description:ko-KR: "마우스를 올려 열 때만 사용합니다. 이렇게 연 팝업은 먼저 안을 클릭하지 않으면 마우스가 벗어날 때 닫힙니다."
  $description:nl-NL: "Alleen bij openen door te zweven. Een pop-up die zo geopend is, sluit weer als de muis weggaat, tenzij je er eerst in klikt."
  $description:pl-PL: "Tylko przy otwieraniu po najechaniu. Tak otwarte okienko zamyka się, gdy kursor się oddali, chyba że najpierw w nie klikniesz."
  $description:pt-BR: "Usado só ao abrir passando o mouse. Uma janela aberta assim fecha quando o mouse se afasta, a menos que você clique dentro dela antes."
  $description:ru-RU: "Только при открытии наведением. Окно, открытое так, закрывается, когда мышь уходит с него, если только вы сначала не щёлкнете внутри."
  $description:tr-TR: "Yalnızca üzerine gelerek açarken kullanılır. Bu şekilde açılan pencere, önce içine tıklamazsanız fare uzaklaşınca kapanır."
  $description:uk-UA: "Лише під час відкриття наведенням. Вікно, відкрите так, закривається, коли миша відходить від нього, якщо ви спершу не клацнете всередині."
  $description:zh-CN: "仅用于悬停打开。以这种方式打开的弹出窗口在鼠标移开时会关闭，除非你先在其中单击。"
  $description:zh-TW: "僅用於滑鼠停留開啟。以這種方式開啟的快顯視窗會在滑鼠移開時關閉，除非你先在其中按一下。"
- desktopIconSize: large
  $name: "Group icon size on the desktop"
  $name:ru-RU: "Размер иконки групп на рабочем столе"
  $description: "How big a group is on the desktop: Small (48 px), Medium (64 px) or Large (96 px). Each group is drawn as its own tile; the tile and its working area - clicking, hovering, dragging it anywhere on the desktop, dropping files onto it - take that size. Applies to every group; the \"Desktop icon\" row in a popup's gear panel can also set it for a single group."
  $description:ru-RU: "Размер группы на рабочем столе: Маленькая (48 px), Средняя (64 px) или Большая (96 px). Каждая группа рисуется собственной плиткой; плитка и её рабочая область — клики, наведение, перетаскивание в любое место рабочего стола, сброс файлов на неё — занимают этот размер. Действует для всех групп; строкой «Иконка на рабочем столе» в шестерёнке окна группы размер можно задать и для одной группы."
  $options:
  - small: "Small (48 px)"
  - medium: "Medium (64 px)"
  - large: "Large (96 px)"
  $options:ru-RU:
  - small: "Маленькая (48 px)"
  - medium: "Средняя (64 px)"
  - large: "Большая (96 px)"
- openAnyFolder: false
  $name: "Open other desktop folders in the popup too"
  $name:de-DE: "Auch andere Desktopordner im Popup öffnen"
  $name:es-ES: "Abrir también otras carpetas del escritorio en la ventana emergente"
  $name:fr-FR: "Ouvrir aussi les autres dossiers du bureau dans la fenêtre"
  $name:it-IT: "Apri anche le altre cartelle del desktop nel popup"
  $name:ja-JP: "デスクトップの他のフォルダーもポップアップで開く"
  $name:ko-KR: "바탕 화면의 다른 폴더도 팝업으로 열기"
  $name:nl-NL: "Ook andere bureaubladmappen in de pop-up openen"
  $name:pl-PL: "Otwieraj w okienku także inne foldery z pulpitu"
  $name:pt-BR: "Abrir também outras pastas da área de trabalho na janela"
  $name:ru-RU: "Открывать во всплывающем окне и другие папки рабочего стола"
  $name:tr-TR: "Diğer masaüstü klasörlerini de açılır pencerede aç"
  $name:uk-UA: "Відкривати у спливному вікні й інші папки робочого столу"
  $name:zh-CN: "在弹出窗口中也打开其他桌面文件夹"
  $name:zh-TW: "在快顯視窗中也開啟其他桌面資料夾"
  $description: "Folders of your own, not just groups, open in the same popup, with the same options. Their icons aren't changed."
  $description:de-DE: "Eigene Ordner, nicht nur Gruppen, öffnen sich im selben Popup mit denselben Optionen. Ihre Symbole bleiben unverändert."
  $description:es-ES: "Tus propias carpetas, no solo los grupos, se abren en la misma ventana con las mismas opciones. Sus iconos no cambian."
  $description:fr-FR: "Vos propres dossiers, pas seulement les groupes, s'ouvrent dans la même fenêtre, avec les mêmes options. Leurs icônes ne changent pas."
  $description:it-IT: "Le tue cartelle, non solo i gruppi, si aprono nello stesso popup con le stesse opzioni. Le loro icone non cambiano."
  $description:ja-JP: "グループだけでなく自分のフォルダーも、同じポップアップと同じオプションで開きます。アイコンは変更されません。"
  $description:ko-KR: "그룹뿐 아니라 내 폴더도 같은 팝업에서 같은 옵션으로 열립니다. 아이콘은 바뀌지 않습니다."
  $description:nl-NL: "Je eigen mappen, niet alleen groepen, openen in dezelfde pop-up met dezelfde opties. Hun pictogrammen veranderen niet."
  $description:pl-PL: "Twoje własne foldery, nie tylko grupy, otwierają się w tym samym okienku z tymi samymi opcjami. Ich ikony się nie zmieniają."
  $description:pt-BR: "Suas próprias pastas, não só os grupos, abrem na mesma janela, com as mesmas opções. Os ícones delas não mudam."
  $description:ru-RU: "Ваши собственные папки, а не только группы, открываются в том же окне с теми же параметрами. Их значки не меняются."
  $description:tr-TR: "Yalnızca gruplar değil kendi klasörleriniz de aynı pencerede aynı seçeneklerle açılır. Simgeleri değişmez."
  $description:uk-UA: "Ваші власні папки, а не лише групи, відкриваються в тому самому вікні з тими самими параметрами. Їхні значки не змінюються."
  $description:zh-CN: "不只是组，你自己的文件夹也会在同一个弹出窗口中以相同选项打开。它们的图标不会改变。"
  $description:zh-TW: "不只是群組，你自己的資料夾也會在同一個快顯視窗中以相同選項開啟。它們的圖示不會改變。"
- maxIconRows: 5
  $name: "Rows of icons before scrolling"
  $name:de-DE: "Symbolzeilen vor dem Scrollen"
  $name:es-ES: "Filas de iconos antes de desplazarse"
  $name:fr-FR: "Lignes d'icônes avant le défilement"
  $name:it-IT: "Righe di icone prima dello scorrimento"
  $name:ja-JP: "スクロールまでのアイコンの行数"
  $name:ko-KR: "스크롤 전 아이콘 행 수"
  $name:nl-NL: "Rijen pictogrammen voor het schuiven"
  $name:pl-PL: "Wiersze ikon przed przewijaniem"
  $name:pt-BR: "Linhas de ícones antes de rolar"
  $name:ru-RU: "Строк значков до прокрутки"
  $name:tr-TR: "Kaydırmadan önceki simge satırı sayısı"
  $name:uk-UA: "Рядків значків до прокручування"
  $name:zh-CN: "滚动前的图标行数"
  $name:zh-TW: "捲動前的圖示列數"
  $description: "The popup shows up to this many rows of icons, then scrolls. It never grows taller than the screen."
  $description:de-DE: "Das Popup zeigt bis zu so viele Symbolzeilen und scrollt dann. Es wird nie höher als der Bildschirm."
  $description:es-ES: "La ventana muestra hasta este número de filas de iconos y luego se desplaza. Nunca es más alta que la pantalla."
  $description:fr-FR: "La fenêtre affiche jusqu'à ce nombre de lignes d'icônes, puis défile. Elle ne dépasse jamais la hauteur de l'écran."
  $description:it-IT: "Il popup mostra fino a questo numero di righe di icone, poi scorre. Non diventa mai più alto dello schermo."
  $description:ja-JP: "ポップアップはこの行数までアイコンを表示し、それ以上はスクロールします。画面より高くなることはありません。"
  $description:ko-KR: "팝업은 이 행 수까지 아이콘을 보여 주고 그 이상은 스크롤합니다. 화면보다 커지지 않습니다."
  $description:nl-NL: "De pop-up toont tot zoveel rijen pictogrammen en schuift daarna. Hij wordt nooit hoger dan het scherm."
  $description:pl-PL: "Okienko pokazuje do tylu wierszy ikon, a potem się przewija. Nigdy nie jest wyższe niż ekran."
  $description:pt-BR: "A janela mostra até este número de linhas de ícones e depois rola. Nunca fica mais alta que a tela."
  $description:ru-RU: "Окно показывает до стольких строк значков, а дальше прокручивается. Оно никогда не бывает выше экрана."
  $description:tr-TR: "Pencere bu kadar simge satırı gösterir, sonra kaydırılır. Hiçbir zaman ekrandan uzun olmaz."
  $description:uk-UA: "Вікно показує до стількох рядків значків, а далі прокручується. Воно ніколи не буває вищим за екран."
  $description:zh-CN: "弹出窗口最多显示这么多行图标，超出后滚动。它永远不会比屏幕高。"
  $description:zh-TW: "快顯視窗最多顯示這麼多列圖示，超過後會捲動。它永遠不會比螢幕高。"
- maxListRows: 12
  $name: "Rows in the list view before scrolling"
  $name:de-DE: "Zeilen in der Listenansicht vor dem Scrollen"
  $name:es-ES: "Filas en la vista de lista antes de desplazarse"
  $name:fr-FR: "Lignes en affichage liste avant le défilement"
  $name:it-IT: "Righe in visualizzazione elenco prima dello scorrimento"
  $name:ja-JP: "一覧表示でスクロールまでの行数"
  $name:ko-KR: "목록 보기에서 스크롤 전 행 수"
  $name:nl-NL: "Rijen in de lijstweergave voor het schuiven"
  $name:pl-PL: "Wiersze w widoku listy przed przewijaniem"
  $name:pt-BR: "Linhas na exibição em lista antes de rolar"
  $name:ru-RU: "Строк в виде списка до прокрутки"
  $name:tr-TR: "Liste görünümünde kaydırmadan önceki satır sayısı"
  $name:uk-UA: "Рядків у вигляді списку до прокручування"
  $name:zh-CN: "列表视图中滚动前的行数"
  $name:zh-TW: "清單檢視中捲動前的列數"
  $description: "The same, for the list view."
  $description:de-DE: "Dasselbe für die Listenansicht."
  $description:es-ES: "Lo mismo, para la vista de lista."
  $description:fr-FR: "Même chose, pour l'affichage en liste."
  $description:it-IT: "Lo stesso, per la visualizzazione elenco."
  $description:ja-JP: "一覧表示の場合の同じ設定です。"
  $description:ko-KR: "목록 보기에 대한 같은 설정입니다."
  $description:nl-NL: "Hetzelfde, voor de lijstweergave."
  $description:pl-PL: "To samo dla widoku listy."
  $description:pt-BR: "O mesmo, para a exibição em lista."
  $description:ru-RU: "То же самое для вида списка."
  $description:tr-TR: "Liste görünümü için aynısı."
  $description:uk-UA: "Те саме для вигляду списку."
  $description:zh-CN: "列表视图的相同设置。"
  $description:zh-TW: "清單檢視的相同設定。"
- blurredPopup: true
  $name: "Blurred popup background"
  $name:de-DE: "Unscharfer Popup-Hintergrund"
  $name:es-ES: "Fondo desenfocado"
  $name:fr-FR: "Arrière-plan flou"
  $name:it-IT: "Sfondo sfocato"
  $name:ja-JP: "ぼかした背景"
  $name:ko-KR: "흐린 팝업 배경"
  $name:nl-NL: "Vervaagde achtergrond"
  $name:pl-PL: "Rozmyte tło"
  $name:pt-BR: "Fundo desfocado"
  $name:ru-RU: "Размытый фон"
  $name:tr-TR: "Bulanık arka plan"
  $name:uk-UA: "Розмитий фон"
  $name:zh-CN: "模糊背景"
  $name:zh-TW: "模糊背景"
  $description: "A see-through, blurred background like the Start menu's. Uses a solid background instead if Windows' Transparency effects setting is off, or with a high contrast theme."
  $description:de-DE: "Ein durchscheinender, unscharfer Hintergrund wie im Startmenü. Ist die Windows-Einstellung „Transparenzeffekte“ aus oder ein Kontrastdesign aktiv, wird ein einfarbiger Hintergrund verwendet."
  $description:es-ES: "Un fondo translúcido y desenfocado como el del menú Inicio. Usa un fondo sólido si los efectos de transparencia de Windows están desactivados o con un tema de contraste alto."
  $description:fr-FR: "Un arrière-plan translucide et flou comme celui du menu Démarrer. Un fond uni est utilisé si les effets de transparence de Windows sont désactivés, ou avec un thème à contraste élevé."
  $description:it-IT: "Uno sfondo trasparente e sfocato come quello del menu Start. Usa uno sfondo pieno se gli effetti di trasparenza di Windows sono disattivati o con un tema a contrasto elevato."
  $description:ja-JP: "スタート メニューのような半透明のぼかし背景です。Windows の透明効果がオフの場合やハイ コントラスト テーマでは、単色の背景になります。"
  $description:ko-KR: "시작 메뉴처럼 반투명하고 흐린 배경입니다. Windows 투명 효과가 꺼져 있거나 고대비 테마에서는 단색 배경을 사용합니다."
  $description:nl-NL: "Een doorschijnende, vervaagde achtergrond zoals die van het Startmenu. Gebruikt een effen achtergrond als de transparantie-effecten van Windows uit staan, of met een thema met hoog contrast."
  $description:pl-PL: "Przezroczyste, rozmyte tło jak w menu Start. Używa jednolitego tła, gdy efekty przezroczystości Windows są wyłączone lub przy motywie o dużym kontraście."
  $description:pt-BR: "Um fundo translúcido e desfocado como o do menu Iniciar. Usa um fundo sólido se os efeitos de transparência do Windows estiverem desativados ou com um tema de alto contraste."
  $description:ru-RU: "Полупрозрачный размытый фон, как у меню «Пуск». Если эффекты прозрачности Windows выключены или включена контрастная тема, используется сплошной фон."
  $description:tr-TR: "Başlat menüsündeki gibi yarı saydam, bulanık bir arka plan. Windows saydamlık efektleri kapalıysa veya yüksek karşıtlık teması kullanılıyorsa düz bir arka plan kullanılır."
  $description:uk-UA: "Напівпрозорий розмитий фон, як у меню «Пуск». Якщо ефекти прозорості Windows вимкнено або ввімкнено контрастну тему, використовується суцільний фон."
  $description:zh-CN: "像“开始”菜单那样的半透明模糊背景。如果 Windows 的透明效果已关闭或使用高对比度主题，则使用纯色背景。"
  $description:zh-TW: "像「開始」功能表那樣的半透明模糊背景。如果 Windows 的透明效果已關閉或使用高對比佈景主題，則使用純色背景。"
- popupOpacity: 60
  $name: "Background colour strength (%)"
  $name:de-DE: "Farbstärke des Hintergrunds (%)"
  $name:es-ES: "Intensidad del color de fondo (%)"
  $name:fr-FR: "Intensité de la couleur de fond (%)"
  $name:it-IT: "Intensità del colore di sfondo (%)"
  $name:ja-JP: "背景色の濃さ (%)"
  $name:ko-KR: "배경색 강도(%)"
  $name:nl-NL: "Sterkte van de achtergrondkleur (%)"
  $name:pl-PL: "Intensywność koloru tła (%)"
  $name:pt-BR: "Intensidade da cor de fundo (%)"
  $name:ru-RU: "Насыщенность цвета фона (%)"
  $name:tr-TR: "Arka plan rengi yoğunluğu (%)"
  $name:uk-UA: "Насиченість кольору фону (%)"
  $name:zh-CN: "背景颜色强度（%）"
  $name:zh-TW: "背景色彩強度（%）"
  $description: "How much colour is laid over the blurred background, from 0 (most see-through) to 100 (solid)."
  $description:de-DE: "Wie viel Farbe über dem unscharfen Hintergrund liegt, von 0 (am durchsichtigsten) bis 100 (deckend)."
  $description:es-ES: "Cuánto color se pone sobre el fondo desenfocado, de 0 (más transparente) a 100 (sólido)."
  $description:fr-FR: "La quantité de couleur posée sur l'arrière-plan flou, de 0 (le plus transparent) à 100 (opaque)."
  $description:it-IT: "Quanto colore viene steso sullo sfondo sfocato, da 0 (più trasparente) a 100 (pieno)."
  $description:ja-JP: "ぼかした背景に重ねる色の量です。0 (最も透明) から 100 (不透明) まで。"
  $description:ko-KR: "흐린 배경 위에 얹는 색의 양으로, 0(가장 투명)부터 100(불투명)까지입니다."
  $description:nl-NL: "Hoeveel kleur over de vervaagde achtergrond ligt, van 0 (het meest doorschijnend) tot 100 (effen)."
  $description:pl-PL: "Ile koloru nakłada się na rozmyte tło, od 0 (najbardziej przezroczyste) do 100 (jednolite)."
  $description:pt-BR: "Quanta cor é aplicada sobre o fundo desfocado, de 0 (mais transparente) a 100 (sólido)."
  $description:ru-RU: "Сколько цвета накладывается на размытый фон: от 0 (самый прозрачный) до 100 (сплошной)."
  $description:tr-TR: "Bulanık arka planın üzerine ne kadar renk konacağı; 0 (en saydam) ile 100 (düz) arası."
  $description:uk-UA: "Скільки кольору накладається на розмитий фон: від 0 (найпрозоріший) до 100 (суцільний)."
  $description:zh-CN: "叠加在模糊背景上的颜色多少，从 0（最透明）到 100（纯色）。"
  $description:zh-TW: "疊加在模糊背景上的色彩多寡，從 0（最透明）到 100（純色）。"
- animatePopup: true
  $name: "Animate the popup"
  $name:de-DE: "Popup animieren"
  $name:es-ES: "Animar la ventana emergente"
  $name:fr-FR: "Animer la fenêtre"
  $name:it-IT: "Anima il popup"
  $name:ja-JP: "ポップアップのアニメーション"
  $name:ko-KR: "팝업 애니메이션"
  $name:nl-NL: "Pop-up animeren"
  $name:pl-PL: "Animuj okienko"
  $name:pt-BR: "Animar a janela"
  $name:ru-RU: "Анимировать всплывающее окно"
  $name:tr-TR: "Açılır pencereyi canlandır"
  $name:uk-UA: "Анімувати спливне вікно"
  $name:zh-CN: "弹出窗口动画"
  $name:zh-TW: "快顯視窗動畫"
  $description: "Grow out of the group's icon when opening, and shrink back into it when closing, like Start menu folders."
  $description:de-DE: "Beim Öffnen aus dem Gruppensymbol herauswachsen und beim Schließen wieder hineinschrumpfen, wie Ordner im Startmenü."
  $description:es-ES: "Crece desde el icono del grupo al abrirse y vuelve a él al cerrarse, como las carpetas del menú Inicio."
  $description:fr-FR: "Elle sort de l'icône du groupe à l'ouverture et y retourne à la fermeture, comme les dossiers du menu Démarrer."
  $description:it-IT: "Esce dall'icona del gruppo all'apertura e vi rientra alla chiusura, come le cartelle del menu Start."
  $description:ja-JP: "スタート メニューのフォルダーのように、開くときはグループのアイコンから広がり、閉じるときはアイコンに戻ります。"
  $description:ko-KR: "시작 메뉴 폴더처럼 열 때는 그룹 아이콘에서 커지고 닫을 때는 다시 줄어듭니다."
  $description:nl-NL: "Groeit bij openen uit het groepspictogram en krimpt bij sluiten weer terug, zoals mappen in het Startmenu."
  $description:pl-PL: "Wyrasta z ikony grupy przy otwieraniu i wraca do niej przy zamykaniu, jak foldery w menu Start."
  $description:pt-BR: "Cresce a partir do ícone do grupo ao abrir e volta para ele ao fechar, como as pastas do menu Iniciar."
  $description:ru-RU: "При открытии вырастает из значка группы, а при закрытии сжимается обратно, как папки в меню «Пуск»."
  $description:tr-TR: "Başlat menüsü klasörleri gibi açılırken grup simgesinden büyür, kapanırken ona geri küçülür."
  $description:uk-UA: "Під час відкриття виростає зі значка групи, а під час закриття стискається назад, як папки в меню «Пуск»."
  $description:zh-CN: "像“开始”菜单中的文件夹一样，打开时从组图标中展开，关闭时缩回。"
  $description:zh-TW: "像「開始」功能表中的資料夾一樣，開啟時從群組圖示展開，關閉時縮回。"
- animationDuration: 200
  $name: "Animation length (milliseconds)"
  $name:de-DE: "Animationsdauer (Millisekunden)"
  $name:es-ES: "Duración de la animación (milisegundos)"
  $name:fr-FR: "Durée de l'animation (millisecondes)"
  $name:it-IT: "Durata dell'animazione (millisecondi)"
  $name:ja-JP: "アニメーションの長さ (ミリ秒)"
  $name:ko-KR: "애니메이션 길이(밀리초)"
  $name:nl-NL: "Duur van de animatie (milliseconden)"
  $name:pl-PL: "Długość animacji (milisekundy)"
  $name:pt-BR: "Duração da animação (milissegundos)"
  $name:ru-RU: "Длительность анимации (миллисекунды)"
  $name:tr-TR: "Animasyon süresi (milisaniye)"
  $name:uk-UA: "Тривалість анімації (мілісекунди)"
  $name:zh-CN: "动画时长（毫秒）"
  $name:zh-TW: "動畫長度（毫秒）"
  $description: "How long the popup takes to open. Closing takes three quarters of this time."
  $description:de-DE: "Wie lange das Öffnen des Popups dauert. Das Schließen dauert drei Viertel davon."
  $description:es-ES: "Cuánto tarda en abrirse la ventana. Al cerrarse tarda tres cuartas partes de ese tiempo."
  $description:fr-FR: "Le temps que met la fenêtre à s'ouvrir. La fermeture prend les trois quarts de ce temps."
  $description:it-IT: "Quanto impiega il popup ad aprirsi. La chiusura richiede tre quarti di questo tempo."
  $description:ja-JP: "ポップアップが開くまでの時間です。閉じるときはその 4 分の 3 の時間です。"
  $description:ko-KR: "팝업이 열리는 데 걸리는 시간입니다. 닫힐 때는 이 시간의 4분의 3이 걸립니다."
  $description:nl-NL: "Hoe lang het openen van de pop-up duurt. Sluiten duurt driekwart van die tijd."
  $description:pl-PL: "Jak długo otwiera się okienko. Zamykanie trwa trzy czwarte tego czasu."
  $description:pt-BR: "Quanto tempo a janela leva para abrir. Fechar leva três quartos desse tempo."
  $description:ru-RU: "Сколько времени открывается окно. Закрытие занимает три четверти этого времени."
  $description:tr-TR: "Pencerenin açılmasının ne kadar sürdüğü. Kapanma bu sürenin dörtte üçü kadar sürer."
  $description:uk-UA: "Скільки часу відкривається вікно. Закриття триває три чверті цього часу."
  $description:zh-CN: "弹出窗口打开所需的时间。关闭所需时间为其四分之三。"
  $description:zh-TW: "快顯視窗開啟所需的時間。關閉所需時間為其四分之三。"
- groupDataInFolder: false
  $name: "Keep group data inside the group folders (for syncing)"
  $name:de-DE: "Gruppendaten in den Gruppenordnern speichern (zum Synchronisieren)"
  $name:es-ES: "Guardar los datos de los grupos en sus carpetas (para sincronizar)"
  $name:fr-FR: "Garder les données des groupes dans leurs dossiers (pour la synchronisation)"
  $name:it-IT: "Conserva i dati dei gruppi nelle loro cartelle (per la sincronizzazione)"
  $name:ja-JP: "グループのデータをグループのフォルダー内に保存する (同期用)"
  $name:ko-KR: "그룹 데이터를 그룹 폴더 안에 저장(동기화용)"
  $name:nl-NL: "Groepsgegevens in de groepsmappen bewaren (voor synchronisatie)"
  $name:pl-PL: "Przechowuj dane grup w ich folderach (do synchronizacji)"
  $name:pt-BR: "Guardar os dados dos grupos nas pastas deles (para sincronizar)"
  $name:ru-RU: "Хранить данные групп в их папках (для синхронизации)"
  $name:tr-TR: "Grup verilerini grup klasörlerinin içinde tut (eşitleme için)"
  $name:uk-UA: "Зберігати дані груп у їхніх папках (для синхронізації)"
  $name:zh-CN: "将组数据保存在组文件夹中（用于同步）"
  $name:zh-TW: "將群組資料保存在群組資料夾中（用於同步）"
  $description: "Off (recommended): each group's app order, its own settings and its group status are kept in Windhawk's storage on this PC. On: they're kept in the hidden desktop.ini file inside each group folder instead, so they travel with the folder if you copy, back up or sync the groups folder yourself (for example DesktopAppGroups in LocalAppData), and the folders are still recognized as groups after reinstalling the mod. Side effects of turning it on: the mod writes to that file every time you rearrange a group or change its settings, so syncing services upload it again each time; and the data stays in the folders if you uninstall the mod. Changing this moves your existing groups' data over."
  $description:de-DE: "Aus (empfohlen): Reihenfolge, eigene Einstellungen und Gruppenstatus jeder Gruppe werden im Windhawk-Speicher auf diesem PC abgelegt. Ein: Sie werden stattdessen in der versteckten Datei desktop.ini im Ordner jeder Gruppe gespeichert. So wandern sie mit dem Ordner, wenn du den Gruppenordner selbst kopierst, sicherst oder synchronisierst (z. B. DesktopAppGroups in LocalAppData), und die Ordner werden nach einer Neuinstallation des Mods weiterhin als Gruppen erkannt. Nebenwirkungen: Der Mod schreibt bei jedem Umordnen oder Ändern der Einstellungen in diese Datei, sodass Synchronisierungsdienste sie jedes Mal neu hochladen; und die Daten bleiben nach dem Deinstallieren des Mods in den Ordnern. Beim Umschalten werden die Daten vorhandener Gruppen übertragen."
  $description:es-ES: "Desactivado (recomendado): el orden, la configuración propia y el estado de grupo de cada grupo se guardan en el almacenamiento de Windhawk en este PC. Activado: se guardan en el archivo oculto desktop.ini dentro de la carpeta de cada grupo, de modo que viajan con la carpeta si copias, respaldas o sincronizas tú mismo la carpeta de grupos (por ejemplo, DesktopAppGroups en LocalAppData), y las carpetas siguen reconociéndose como grupos tras reinstalar el mod. Efectos al activarlo: el mod escribe en ese archivo cada vez que reorganizas un grupo o cambias su configuración, por lo que los servicios de sincronización lo vuelven a subir cada vez; y los datos permanecen en las carpetas si desinstalas el mod. Al cambiar esta opción se trasladan los datos de los grupos existentes."
  $description:fr-FR: "Désactivé (recommandé) : l'ordre, les paramètres propres et le statut de groupe de chaque groupe sont conservés dans le stockage de Windhawk sur ce PC. Activé : ils sont conservés dans le fichier caché desktop.ini du dossier de chaque groupe, et suivent donc le dossier si vous copiez, sauvegardez ou synchronisez vous-même le dossier des groupes (par exemple DesktopAppGroups dans LocalAppData) ; les dossiers restent reconnus comme groupes après réinstallation du mod. Effets secondaires : le mod écrit dans ce fichier chaque fois que vous réorganisez un groupe ou changez ses paramètres, si bien que les services de synchronisation le renvoient à chaque fois ; et les données restent dans les dossiers si vous désinstallez le mod. Changer ce réglage déplace les données des groupes existants."
  $description:it-IT: "Disattivato (consigliato): l'ordine, le impostazioni proprie e lo stato di gruppo di ogni gruppo sono conservati nell'archivio di Windhawk su questo PC. Attivato: sono conservati nel file nascosto desktop.ini nella cartella di ogni gruppo, quindi seguono la cartella se copi, salvi o sincronizzi tu stesso la cartella dei gruppi (ad esempio DesktopAppGroups in LocalAppData), e le cartelle restano riconosciute come gruppi dopo aver reinstallato la mod. Effetti collaterali: la mod scrive in quel file ogni volta che riordini un gruppo o ne cambi le impostazioni, quindi i servizi di sincronizzazione lo ricaricano ogni volta; e i dati restano nelle cartelle se disinstalli la mod. Cambiando questa opzione i dati dei gruppi esistenti vengono spostati."
  $description:ja-JP: "オフ (推奨): 各グループの並び順、独自の設定、グループであることは、この PC の Windhawk のストレージに保存されます。オン: 代わりに各グループのフォルダー内の隠しファイル desktop.ini に保存されるため、グループ フォルダー (LocalAppData の DesktopAppGroups など) を自分でコピー、バックアップ、同期したときにフォルダーと一緒に移動し、mod の再インストール後もグループとして認識されます。オンにした場合の影響: グループを並べ替えたり設定を変えたりするたびに mod がこのファイルに書き込むため、同期サービスが毎回アップロードし直します。また、mod をアンインストールしてもデータはフォルダーに残ります。この設定を変えると、既存のグループのデータが移動されます。"
  $description:ko-KR: "끔(권장): 각 그룹의 앱 순서, 자체 설정, 그룹 여부는 이 PC의 Windhawk 저장소에 보관됩니다. 켬: 대신 각 그룹 폴더 안의 숨김 파일 desktop.ini에 보관되므로, 그룹 폴더(LocalAppData의 DesktopAppGroups 등)를 직접 복사, 백업, 동기화할 때 폴더와 함께 이동하고 모드를 다시 설치한 뒤에도 그룹으로 인식됩니다. 켰을 때의 부작용: 그룹을 다시 정렬하거나 설정을 바꿀 때마다 모드가 이 파일에 쓰므로 동기화 서비스가 매번 다시 업로드합니다. 또한 모드를 제거해도 데이터가 폴더에 남습니다. 이 설정을 바꾸면 기존 그룹의 데이터가 옮겨집니다."
  $description:nl-NL: "Uit (aanbevolen): de volgorde, eigen instellingen en groepsstatus van elke groep worden bewaard in de opslag van Windhawk op deze pc. Aan: ze worden in plaats daarvan bewaard in het verborgen bestand desktop.ini in de map van elke groep, zodat ze met de map meegaan als je de groepenmap zelf kopieert, back-upt of synchroniseert (bijvoorbeeld DesktopAppGroups in LocalAppData), en de mappen na het opnieuw installeren van de mod nog steeds als groepen worden herkend. Bijwerkingen: de mod schrijft naar dat bestand telkens als je een groep herschikt of de instellingen wijzigt, dus synchronisatiediensten uploaden het elke keer opnieuw; en de gegevens blijven in de mappen als je de mod verwijdert. Als je dit wijzigt, worden de gegevens van bestaande groepen overgezet."
  $description:pl-PL: "Wyłączone (zalecane): kolejność, własne ustawienia i status grupy są przechowywane w magazynie Windhawk na tym komputerze. Włączone: są przechowywane w ukrytym pliku desktop.ini w folderze każdej grupy, więc przenoszą się z folderem, gdy samodzielnie skopiujesz, zarchiwizujesz lub zsynchronizujesz folder grup (np. DesktopAppGroups w LocalAppData), a foldery nadal są rozpoznawane jako grupy po ponownej instalacji moda. Skutki uboczne: mod zapisuje ten plik przy każdej zmianie kolejności lub ustawień grupy, więc usługi synchronizacji za każdym razem wysyłają go ponownie; a dane zostają w folderach po odinstalowaniu moda. Zmiana tej opcji przenosi dane istniejących grup."
  $description:pt-BR: "Desativado (recomendado): a ordem, as configurações próprias e o status de grupo de cada grupo ficam no armazenamento do Windhawk neste PC. Ativado: ficam no arquivo oculto desktop.ini dentro da pasta de cada grupo, então acompanham a pasta se você mesmo copiar, fizer backup ou sincronizar a pasta de grupos (por exemplo, DesktopAppGroups em LocalAppData), e as pastas continuam sendo reconhecidas como grupos após reinstalar o mod. Efeitos colaterais: o mod grava nesse arquivo toda vez que você reorganiza um grupo ou muda as configurações dele, então os serviços de sincronização o enviam de novo a cada vez; e os dados ficam nas pastas se você desinstalar o mod. Mudar esta opção transfere os dados dos grupos existentes."
  $description:ru-RU: "Выключено (рекомендуется): порядок приложений, собственные настройки и признак группы хранятся в хранилище Windhawk на этом ПК. Включено: они хранятся в скрытом файле desktop.ini внутри папки каждой группы, поэтому переносятся вместе с папкой, если вы копируете, резервируете или синхронизируете папку групп сами (например, DesktopAppGroups в LocalAppData), и папки по-прежнему распознаются как группы после переустановки мода. Побочные эффекты: мод записывает этот файл при каждом изменении порядка или настроек группы, поэтому службы синхронизации загружают его заново; данные остаются в папках после удаления мода. При изменении параметра данные существующих групп переносятся."
  $description:tr-TR: "Kapalı (önerilir): her grubun uygulama sırası, kendi ayarları ve grup durumu bu bilgisayardaki Windhawk depolamasında tutulur. Açık: bunun yerine her grubun klasöründeki gizli desktop.ini dosyasında tutulur; böylece grup klasörünü kendiniz kopyalar, yedekler veya eşitlerseniz (örneğin LocalAppData içindeki DesktopAppGroups) klasörle birlikte taşınır ve modu yeniden yükledikten sonra da klasörler grup olarak tanınır. Yan etkileri: bir grubu her yeniden düzenlediğinizde veya ayarlarını değiştirdiğinizde mod bu dosyaya yazar, bu yüzden eşitleme hizmetleri onu her seferinde yeniden yükler; ayrıca modu kaldırsanız da veriler klasörlerde kalır. Bu ayarı değiştirmek mevcut grupların verilerini taşır."
  $description:uk-UA: "Вимкнено (рекомендовано): порядок, власні налаштування й ознака групи зберігаються в сховищі Windhawk на цьому ПК. Увімкнено: вони зберігаються в прихованому файлі desktop.ini у папці кожної групи, тому переносяться разом із папкою, якщо ви самі копіюєте, резервуєте чи синхронізуєте папку груп (наприклад, DesktopAppGroups у LocalAppData), і папки й надалі розпізнаються як групи після перевстановлення мода. Побічні ефекти: мод записує цей файл щоразу, коли ви змінюєте порядок чи налаштування групи, тож служби синхронізації щоразу завантажують його знову; а дані лишаються в папках після видалення мода. Зміна цього параметра переносить дані наявних груп."
  $description:zh-CN: "关闭（推荐）：每个组的应用顺序、自身设置和组状态保存在此电脑上的 Windhawk 存储中。开启：改为保存在每个组文件夹内的隐藏文件 desktop.ini 中，因此当你自行复制、备份或同步分组文件夹（例如 LocalAppData 中的 DesktopAppGroups）时，这些数据会随文件夹一起移动，并且在重新安装本模组后文件夹仍会被识别为组。开启后的副作用：每次重新排列组或更改其设置时，模组都会写入该文件，因此同步服务每次都会重新上传；卸载模组后数据也会留在文件夹中。更改此设置会迁移现有组的数据。"
  $description:zh-TW: "關閉（建議）：每個群組的應用程式順序、自身設定和群組狀態保存在這台電腦的 Windhawk 儲存空間中。開啟：改為保存在每個群組資料夾內的隱藏檔案 desktop.ini 中，因此當你自行複製、備份或同步群組資料夾（例如 LocalAppData 中的 DesktopAppGroups）時，這些資料會隨資料夾一起移動，而且在重新安裝此模組後資料夾仍會被辨識為群組。開啟後的副作用：每次重新排列群組或變更其設定時，模組都會寫入該檔案，因此同步服務每次都會重新上傳；解除安裝模組後資料也會留在資料夾中。變更此設定會移轉現有群組的資料。"
- searchHotkey: "Ctrl+Alt+Space"
  $name: "Global search hotkey"
  $name:de-DE: "Globaler Such-Hotkey"
  $name:es-ES: "Atajo global de búsqueda"
  $name:fr-FR: "Raccourci global de recherche"
  $name:it-IT: "Scorciatoia globale di ricerca"
  $name:ja-JP: "グローバル検索ホットキー"
  $name:ko-KR: "전체 검색 단축키"
  $name:nl-NL: "Globale zoeksneltoets"
  $name:pl-PL: "Globalny skrót wyszukiwania"
  $name:pt-BR: "Atalho global de pesquisa"
  $name:ru-RU: "Глобальная горячая клавиша поиска"
  $name:tr-TR: "Genel arama kısayolu"
  $name:uk-UA: "Глобальна гаряча клавіша пошуку"
  $name:zh-CN: "全局搜索快捷键"
  $name:zh-TW: "全域搜尋快速鍵"
  $description: "Keyboard shortcut that opens search across all groups from any application (for example Ctrl+Alt+Space). Leave empty to turn it off."
  $description:de-DE: "Tastenkürzel, das die Suche in allen Gruppen aus jeder Anwendung öffnet (zum Beispiel Ctrl+Alt+Space). Leer lassen, um es auszuschalten."
  $description:es-ES: "Combinación de teclas que abre la búsqueda en todos los grupos desde cualquier aplicación (por ejemplo, Ctrl+Alt+Space). Déjalo vacío para desactivarlo."
  $description:fr-FR: "Raccourci clavier qui ouvre la recherche dans tous les groupes depuis n'importe quelle application (par exemple Ctrl+Alt+Space). Laissez vide pour le désactiver."
  $description:it-IT: "Scorciatoia da tastiera che apre la ricerca in tutti i gruppi da qualsiasi applicazione (ad esempio Ctrl+Alt+Space). Lascia vuoto per disattivarla."
  $description:ja-JP: "任意のアプリからすべてのグループの検索を開くキーボード ショートカット (例: Ctrl+Alt+Space)。空にすると無効になります。"
  $description:ko-KR: "어떤 앱에서나 모든 그룹 검색을 여는 키보드 단축키입니다(예: Ctrl+Alt+Space). 비워 두면 꺼집니다."
  $description:nl-NL: "Sneltoets die het zoeken in alle groepen vanuit elke toepassing opent (bijvoorbeeld Ctrl+Alt+Space). Laat leeg om dit uit te schakelen."
  $description:pl-PL: "Skrót klawiszowy otwierający wyszukiwanie we wszystkich grupach z dowolnej aplikacji (na przykład Ctrl+Alt+Space). Pozostaw pusty, aby wyłączyć."
  $description:pt-BR: "Atalho de teclado que abre a pesquisa em todos os grupos a partir de qualquer aplicativo (por exemplo, Ctrl+Alt+Space). Deixe vazio para desativar."
  $description:ru-RU: "Сочетание клавиш, открывающее поиск по всем группам из любого приложения (например, Ctrl+Alt+Space). Оставьте пустым, чтобы отключить."
  $description:tr-TR: "Herhangi bir uygulamadan tüm gruplarda aramayı açan klavye kısayolu (örneğin Ctrl+Alt+Space). Kapatmak için boş bırakın."
  $description:uk-UA: "Сполучення клавіш, що відкриває пошук у всіх групах з будь-якої програми (наприклад, Ctrl+Alt+Space). Залиште порожнім, щоб вимкнути."
  $description:zh-CN: "从任意应用打开所有组搜索的键盘快捷键（例如 Ctrl+Alt+Space）。留空则关闭。"
  $description:zh-TW: "從任何應用程式開啟所有群組搜尋的鍵盤快速鍵（例如 Ctrl+Alt+Space）。留空即可關閉。"
- fileDialogsIntegration: true
  $name: "Show groups in File Explorer and other apps' file dialogs"
  $name:de-DE: "Gruppen im Datei-Explorer und in Dateidialogen anderer Apps anzeigen"
  $name:es-ES: "Mostrar los grupos en el Explorador de archivos y en los diálogos de archivos de otras aplicaciones"
  $name:fr-FR: "Afficher les groupes dans l’Explorateur de fichiers et les boîtes de dialogue d’autres applications"
  $name:it-IT: "Mostra i gruppi in Esplora file e nelle finestre di dialogo di altri programmi"
  $name:ja-JP: "グループをファイル エクスプローラーと他のアプリのファイル ダイアログに表示する"
  $name:ko-KR: "파일 탐색기와 다른 앱의 파일 대화 상자에 그룹 표시"
  $name:nl-NL: "Groepen tonen in Verkenner en in bestandsdialoogvensters van andere apps"
  $name:pl-PL: "Pokazuj grupy w Eksploratorze plików i oknach dialogowych innych programów"
  $name:pt-BR: "Mostrar os grupos no Explorador de Arquivos e nas caixas de diálogo de arquivos de outros aplicativos"
  $name:ru-RU: "Показывать группы в Проводнике и диалогах файлов других программ"
  $name:tr-TR: "Grupları Dosya Gezgini'nde ve diğer uygulamaların dosya iletişim kutularında göster"
  $name:uk-UA: "Показувати групи в Проводнику та діалогах файлів інших програм"
  $name:zh-CN: "在文件资源管理器和其他程序的文件对话框中显示分组"
  $name:zh-TW: "在檔案總管和其他程式的檔案對話方塊中顯示群組"
  $description: "On (default): while the mod runs, each group is registered as a per-user namespace entry in HKCU (Classes\\CLSID, Explorer\\Desktop\\NameSpace, HideDesktopIcons\\NewStartPanel), so File Explorer, other apps and their Open/Save file dialogs see it. Entries are removed when the mod is disabled or unloaded and reconciled on the next start, but may remain after an Explorer crash until then. Off: groups appear only as desktop tiles; nothing is written to the registry."
  $description:de-DE: "Ein (Standard): Solange der Mod läuft, wird jede Gruppe als Namespace-Eintrag des aktuellen Benutzers in HKCU registriert (Classes\\CLSID, Explorer\\Desktop\\NameSpace, HideDesktopIcons\\NewStartPanel), sodass Datei-Explorer, andere Apps und ihre Öffnen-/Speichern-Dialoge sie sehen. Einträge werden beim Deaktivieren oder Entladen entfernt und beim nächsten Start abgeglichen, können nach einem Explorer-Absturz aber bis dahin bleiben. Aus: Gruppen erscheinen nur als Desktop-Kacheln; es wird nichts in die Registry geschrieben."
  $description:es-ES: "Activado (predeterminado): mientras el mod se ejecuta, cada grupo se registra como una entrada de espacio de nombres del usuario actual en HKCU (Classes\\CLSID, Explorer\\Desktop\\NameSpace, HideDesktopIcons\\NewStartPanel), de modo que el Explorador de archivos, otras aplicaciones y sus diálogos Abrir/Guardar los ven. Las entradas se eliminan al desactivar o descargar el mod y se reconcilian en el siguiente inicio, pero pueden permanecer tras un cierre inesperado del Explorador hasta entonces. Desactivado: los grupos solo aparecen como mosaicos del escritorio; no se escribe nada en el registro."
  $description:fr-FR: "Activé (par défaut) : tant que le mod fonctionne, chaque groupe est enregistré comme entrée d’espace de noms de l’utilisateur actuel dans HKCU (Classes\\CLSID, Explorer\\Desktop\\NameSpace, HideDesktopIcons\\NewStartPanel), afin que l’Explorateur de fichiers, les autres applications et leurs boîtes de dialogue Ouvrir/Enregistrer le voient. Les entrées sont supprimées quand le mod est désactivé ou déchargé et réconciliées au démarrage suivant, mais peuvent subsister après un plantage de l’Explorateur jusqu’à ce démarrage. Désactivé : les groupes n’apparaissent que comme tuiles du bureau ; rien n’est écrit dans le registre."
  $description:it-IT: "Attivo (predefinito): mentre il mod è in esecuzione, ogni gruppo viene registrato come voce dello spazio dei nomi dell’utente corrente in HKCU (Classes\\CLSID, Explorer\\Desktop\\NameSpace, HideDesktopIcons\\NewStartPanel), così Esplora file, altre app e le relative finestre Apri/Salva lo visualizzano. Le voci vengono rimosse quando il mod viene disattivato o scaricato e riconciliate al successivo avvio, ma possono restare dopo un arresto anomalo di Esplora file fino ad allora. Disattivo: i gruppi compaiono solo come riquadri del desktop; non viene scritto nulla nel registro."
  $description:ja-JP: "オン (既定): MOD の実行中、各グループは現在のユーザーの名前空間エントリとして HKCU に登録され (Classes\\CLSID、Explorer\\Desktop\\NameSpace、HideDesktopIcons\\NewStartPanel)、ファイル エクスプローラーや他のアプリの [開く]/[保存] ダイアログに表示されます。エントリは MOD の無効化・アンロード時に削除され、次回起動時に照合されますが、エクスプローラーが異常終了した場合はその起動まで残ることがあります。オフ: グループはデスクトップのタイルとしてのみ表示され、レジストリには何も書き込まれません。"
  $description:ko-KR: "켬(기본값): 모드가 실행 중일 때 각 그룹은 현재 사용자의 네임스페이스 항목으로 HKCU에 등록되어(Classes\\CLSID, Explorer\\Desktop\\NameSpace, HideDesktopIcons\\NewStartPanel) 파일 탐색기와 다른 앱의 열기/저장 대화 상자에 표시됩니다. 항목은 모드를 비활성화하거나 언로드할 때 제거되고 다음 시작 시 조정되지만, 탐색기가 비정상 종료되면 그때까지 남을 수 있습니다. 끔: 그룹은 바탕 화면 타일로만 표시되며 레지스트리에 아무것도 기록되지 않습니다."
  $description:nl-NL: "Aan (standaard): zolang de mod draait, wordt elke groep geregistreerd als een namespace-item van de huidige gebruiker in HKCU (Classes\\CLSID, Explorer\\Desktop\\NameSpace, HideDesktopIcons\\NewStartPanel), zodat Verkenner, andere apps en hun Openen/Opslaan-dialoogvensters ze zien. Items worden verwijderd wanneer de mod wordt uitgeschakeld of geladen en bij de volgende start afgestemd, maar kunnen na een crash van Verkenner tot die start blijven staan. Uit: groepen verschijnen alleen als tegels op het bureaublad; er wordt niets in het register geschreven."
  $description:pl-PL: "Włączone (domyślnie): gdy mod działa, każda grupa jest rejestrowana jako wpis przestrzeni nazw bieżącego użytkownika w HKCU (Classes\\CLSID, Explorer\\Desktop\\NameSpace, HideDesktopIcons\\NewStartPanel), dzięki czemu Eksplorator plików, inne programy i ich okna Otwórz/Zapisz ją widzą. Wpisy są usuwane po wyłączeniu lub wyładowaniu moda i uzgadniane przy następnym starcie, ale po awarii Eksploratora mogą pozostać do tego czasu. Wyłączone: grupy pojawiają się tylko jako kafelki pulpitu; nic nie jest zapisywane w rejestrze."
  $description:pt-BR: "Ativado (padrão): enquanto o mod está em execução, cada grupo é registrado como uma entrada de namespace do usuário atual em HKCU (Classes\\CLSID, Explorer\\Desktop\\NameSpace, HideDesktopIcons\\NewStartPanel), para que o Explorador de Arquivos, outros aplicativos e suas caixas Abrir/Salvar o vejam. As entradas são removidas quando o mod é desativado ou descarregado e reconciliadas na próxima inicialização, mas podem permanecer após uma falha do Explorador até então. Desativado: os grupos aparecem apenas como blocos da área de trabalho; nada é gravado no registro."
  $description:ru-RU: "Включено (по умолчанию): пока мод запущен, каждая группа регистрируется как элемент пространства имён текущего пользователя в HKCU (Classes\\CLSID, Explorer\\Desktop\\NameSpace, HideDesktopIcons\\NewStartPanel), поэтому её видят Проводник, другие программы и их диалоги «Открыть/Сохранить». Записи удаляются при отключении или выгрузке мода и сверяются при следующем запуске, но после сбоя Проводника могут оставаться до него. Выключено: группы показываются только плитками на рабочем столе; в реестр ничего не записывается."
  $description:tr-TR: "Açık (varsayılan): mod çalışırken her grup geçerli kullanıcının ad alanı girdisi olarak HKCU'ya kaydedilir (Classes\\CLSID, Explorer\\Desktop\\NameSpace, HideDesktopIcons\\NewStartPanel); böylece Dosya Gezgini, diğer uygulamalar ve Aç/Kaydet iletişim kutuları grupları görür. Girdiler mod devre dışı bırakıldığında veya kaldırıldığında silinir ve sonraki başlatmada eşitlenir, ancak Gezgin çöktüğünde o başlatmaya kadar kalabilir. Kapalı: gruplar yalnızca masaüstü kutucukları olarak görünür; kayıt defterine hiçbir şey yazılmaz."
  $description:uk-UA: "Увімкнено (типово): поки мод запущено, кожна група реєструється як елемент простору імен поточного користувача в HKCU (Classes\\CLSID, Explorer\\Desktop\\NameSpace, HideDesktopIcons\\NewStartPanel), тому її бачать Провідник, інші програми та їхні діалоги «Відкрити/Зберегти». Записи видаляються після вимкнення чи вивантаження мода й звіряються під час наступного запуску, але після збою Провідника можуть залишатися до нього. Вимкнено: групи показуються лише плитками на робочому столі; у реєстр нічого не записується."
  $description:zh-CN: "开启（默认）：模组运行期间，每个分组都会在当前用户的 HKCU 中注册命名空间条目（Classes\\CLSID、Explorer\\Desktop\\NameSpace、HideDesktopIcons\\NewStartPanel），因此文件资源管理器、其他程序及其“打开/保存”对话框都能看到分组。停用或卸载模组时会删除条目，并在下次启动时核对，但如果资源管理器异常退出，条目可能保留到下次启动。关闭：分组仅显示为桌面磁贴，不会向注册表写入任何内容。"
  $description:zh-TW: "開啟（預設）：模組執行期間，每個群組都會在目前使用者的 HKCU 中註冊命名空間項目（Classes\\CLSID、Explorer\\Desktop\\NameSpace、HideDesktopIcons\\NewStartPanel），因此檔案總管、其他程式及其「開啟/儲存」對話方塊都能看到群組。停用或解除載入模組時會移除項目，並在下次啟動時核對，但如果檔案總管異常結束，項目可能保留到下次啟動。關閉：群組僅顯示為桌面磚，不會向登錄寫入任何內容。"
*/
// ==/WindhawkModSettings==

// -----------------------------------------------------------------------------
// HOW THIS FILE IS ORGANISED
//
// 1. Settings      - values the user can change in Windhawk's Settings tab
// 2. Finding       - locating the desktop's icon list inside Explorer
// 3. Reading       - asking that list for icon names, positions, selection
// 4. Desktop icons as files - finding the real file behind each icon
// 5. Groups        - creating groups, recognising them, listing their apps
// 6. Group icons   - drawing the 2x2 preview icons
// 7. Watching groups - updating icons, removing one-app groups
// 8. Watching drags - spotting icon-onto-icon drops and making groups
// 9. The group popup - the Start-menu-style window, and its settings panel
// 10. Opening groups - catching double-clicks on groups
// 11. Worker thread - finds the desktop in the background at startup
// 12. Windhawk callbacks - the functions Windhawk calls to start/stop the mod
// -----------------------------------------------------------------------------

#include <windows.h>
#include <windowsx.h>        // GET_X_LPARAM / GET_Y_LPARAM
#include <commctrl.h>        // list-view messages (LVM_...)
#include <ole2.h>            // drag and drop (DoDragDrop, IDropSource)
#include <shlobj.h>          // shell folders and known folders (the Desktop path)
#include <shellapi.h>        // DragQueryFileW: files dropped onto a group tile
#include <shobjidl.h>        // IFolderView, IFileOperation, IShellItemImageFactory
#include <exdisp.h>          // IShellWindows
#include <shlwapi.h>         // StrRetToBufW, StrCmpLogicalW
#include <dwmapi.h>          // rounded corners for the popup
#include <shellscalingapi.h> // GetDpiForMonitor
#include <sddl.h>            // ConvertSidToStringSidW: your user account's ID as text
#include <commdlg.h>         // ChooseColorW: Windows' colour picker
#include <d2d1.h>            // Direct2D and DirectWrite: drawing text the way
#include <dwrite.h>          // the Start menu does (see RenderTextMask)
#include <wincodec.h>        // WIC: saving pictures as PNG
#include <wrl/client.h>      // ComPtr: releases COM objects for us automatically

#include <windhawk_utils.h>  // WindhawkUtils::SetWindowSubclassFromAnyThread

#include <algorithm>
#include <atomic>
#include <climits>
#include <cmath>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <string>
#include <utility>
#include <vector>

using Microsoft::WRL::ComPtr;

// ---- Staying safe while unloading -------------------------------------------
//
// Windhawk can unload the mod at any time (when you disable or update it).
// Some of the mod's code can be in the middle of running then: a right-click
// menu, the colour picker, a drag, or a "Do you want to allow this?" prompt
// all wait for you inside the mod's code. If the mod's code were removed from
// Explorer while that's happening, Explorer would crash when it returned.
//
// So every entry point that Windows calls into (window message handlers, and
// the DoDragDrop hook) counts itself in and out with a BusyScope, and
// Wh_ModUninit waits until the count is back to zero before letting the mod
// be unloaded.

std::atomic<int> g_busyCount{0};
// Set while the mod is being unloaded, so queued work on the desktop thread
// (tile sync, icon placement) stops instead of re-creating windows or timers
// after the teardown started.
std::atomic<bool> g_stopping{false};

struct BusyScope {
    BusyScope() { g_busyCount++; }
    ~BusyScope() { g_busyCount--; }  // Runs when the function returns, however it returns.
};

// ---- Translations ---------------------------------------------------------
//
// Everything the mod shows (apart from file names) comes from this table,
// in the language chosen in the "Language" setting, or Windows' own
// display language. Tr(Text::Layout), for example, gives "Layout" in
// English and "Ansicht" in German. The Windhawk settings page is
// translated separately, in the settings block at the top of the file
// (the "$name:de-DE" lines and so on).
//
// To add a language: add a row to kTranslations (each text in the same
// order as the Text list), a matching option to the "language" setting,
// and its translations of the settings.

enum class Text {
    GroupSettings,
    FolderSettings,
    ThisGroup,
    ThisFolder,
    AllGroups,
    All,
    Layout,
    View,
    Icons,
    List,
    AppsPerRow,
    ItemsPerRow,
    IconSize,
    Small,
    Medium,
    Large,
    Spacing,
    Compact,
    Normal,
    Roomy,
    ShowAppNames,
    ShowNames,
    Colour,
    Behaviour,
    SortApps,
    SortItems,
    MyOrder,
    AToZ,
    RemoveWhenOneLeft,
    AppliesToGroups,
    AppliesToGroupsAndFolders,
    ResetToAllGroups,
    ResetToShared,
    GroupEmpty,
    FolderEmpty,
    FolderDetail,
    NewGroup,
    DesktopIconSize,
    DesktopIconSmall,
    DesktopIconMedium,
    DesktopIconLarge,
    TileShape,
    ShapeHorizontal,
    ShapeSquare,
    ShapeVertical,
    TileSize,
    ShowTileLabel,
    ShowAppCount,
    LockTile,
    TileRatio,
    TileFill,
    FillLight,
    FillNormal,
    FillDense,
    TileShadow,
    SnapToGrid,
    EdgeSnap,
    PageBasic,
    PageAdvanced,
    GroupWindow,
    TileStyle,
    StyleGlass,
    StyleSolid,
    StyleOutline,
    TileCorners,
    CornersSmall,
    CornersMedium,
    CornersLarge,
    CornersRound,
    TileHoverGlow,
    TileLabelSize,
    TileLabelSingleLine,
    TileIconGrid,
    GridStandard,
    GridDense,
    SmartAlign,
    RaiseOnUse,
    CountBadge,
    CountInLabel,
    CountOff,
    LabelAndCounter,
    TileFineTuning,
    TileBehaviour,
    TileMenuOpen,
    TileMenuRename,
    TileMenuOpenFolder,
    TileMenuDissolve,
    TileMenuArrangeRow,
    TileMenuArrangeGrid,
    TileMenuDelete,
    TileMenuDeleteTitle,
    TileMenuDeleteConfirm,
    TileMenuDuplicate,
    TileMenuSearch,
    TileMenuCustomIcon,
    TileMenuClearIcon,
    TileMenuExport,
    TileMenuImport,
    TileGridIconSize,
    TileLabelColour,
    ResetStyle,
    SearchPlaceholder,
    SearchNoMatches,
    FileFilterImages,
    FileFilterAll,
    CustomIconLoadFailed,
    BackupExportTitle,
    BackupImportTitle,
    BackupExportDone,
    BackupExportFailed,
    BackupImportConfirm,
    BackupNotFound,
    BackupImportDone,
    BackupImportFailed,
CopySuffix,
TileMenuAddFiles,
AddFilesFailed,
TileMenuBackup,
SearchRecent,
SearchGroupBadge,
OpenFileLocation,
Count,
};
constexpr int kTextCount = (int)Text::Count;

struct Translation {
    PCWSTR language;  // As in the "language" setting: "de", "zh-TW"...
    PCWSTR texts[kTextCount];
};

const Translation kTranslations[] = {
    {L"en",
     {
         L"Group settings",
         L"Folder settings",
         L"This group",
         L"This folder",
         L"All groups",
         L"All",
         L"Layout",
         L"View",
         L"Icons",
         L"List",
         L"Apps per row",
         L"Items per row",
         L"Icon size",
         L"Small",
         L"Medium",
         L"Large",
         L"Spacing",
         L"Compact",
         L"Normal",
         L"Roomy",
         L"Show app names",
         L"Show names",
         L"Colour",
         L"Behaviour",
         L"Sort apps",
         L"Sort items",
         L"My order",
         L"A to Z",
         L"Remove when one app is left",
         L"Changes apply to every group.",
         L"Changes apply to every group and folder.",
         L"Reset to all-groups settings",
         L"Reset to shared settings",
         L"This group is empty",
         L"This folder is empty",
         L"Folder",
         L"New group",
         L"Desktop icon",
         L"Small",
         L"Medium",
         L"Large",
         L"Shape",
         L"Horizontal",
         L"Square",
         L"Vertical",
         L"Size",
         L"Show label under tile",
         L"App counter",
         L"Lock in place",
         L"Proportions",
         L"Background density",
         L"Light",
         L"Normal",
         L"Dense",
         L"Tile shadow",
         L"Snap to desktop grid",
         L"Snap to screen edges",
         L"Basic",
         L"Advanced",
         L"Group window",
         L"Background style",
         L"Glass",
         L"Solid",
         L"Outline",
         L"Corners",
         L"Small",
         L"Medium",
         L"Large",
         L"Round",
         L"Highlight on hover",
         L"Label size",
         L"Label on one line",
         L"Icon grid",
         L"Larger",
         L"Denser",
         L"Align to neighbours",
         L"Bring to front on click",
         L"Badge in corner",
         L"In the label",
         L"Off",
         L"Label and counter",
         L"Tile details",
         L"Tile behaviour",
         L"Open",
         L"Rename",
         L"Open folder",
         L"Dissolve group (return items to Desktop)",
         L"Arrange all tiles in a row",
         L"Arrange all tiles in a grid",
         L"Delete group…",
         L"Delete group",
         L"Delete this group and all shortcuts and files in it?\n\nThe group folder will be moved to the Recycle Bin.",
         L"Duplicate group",
         L"Search all groups…",
         L"Custom tile icon…",
         L"Remove custom icon",
         L"Export groups and settings…",
         L"Import groups and settings…",
         L"Icon size in tile",
         L"Label colour",
         L"Reset appearance to defaults",
         L"Search apps in all groups…",
         L"No matches",
         L"Images",
         L"All files",
         L"Couldn't load this image. Choose a PNG, JPG, GIF, BMP or ICO file.",
         L"Export groups and settings",
         L"Import groups and settings",
         L"Groups and settings exported.",
         L"Couldn't export groups and settings.",
         L"Import groups and settings from this folder?\n\nMissing groups will be restored and the saved settings applied. Existing groups are kept.",
         L"This folder doesn't contain a Desktop App Groups Plus backup.",
         L"Groups and settings imported.",
         L"Couldn't import groups and settings.",
         L" - Copy",
         L"Add files to group…",
         L"Couldn't add one or more files to the group.",
         L"Create backup",
         L"Recent",
         L"Group",
         L"Open file location",
     }},
    {L"de",
     {
         L"Gruppeneinstellungen",
         L"Ordnereinstellungen",
         L"Diese Gruppe",
         L"Dieser Ordner",
         L"Alle Gruppen",
         L"Alle",
         L"Layout",
         L"Ansicht",
         L"Symbole",
         L"Liste",
         L"Apps pro Zeile",
         L"Elemente pro Zeile",
         L"Symbolgröße",
         L"Klein",
         L"Mittel",
         L"Groß",
         L"Abstand",
         L"Kompakt",
         L"Normal",
         L"Weit",
         L"App-Namen anzeigen",
         L"Namen anzeigen",
         L"Farbe",
         L"Verhalten",
         L"Apps sortieren",
         L"Elemente sortieren",
         L"Eigene Reihenfolge",
         L"A bis Z",
         L"Entfernen, wenn nur eine App übrig ist",
         L"Änderungen gelten für alle Gruppen.",
         L"Änderungen gelten für alle Gruppen und Ordner.",
         L"Auf Einstellungen aller Gruppen zurücksetzen",
         L"Auf gemeinsame Einstellungen zurücksetzen",
         L"Diese Gruppe ist leer",
         L"Dieser Ordner ist leer",
         L"Ordner",
         L"Neue Gruppe",
         L"Desktopsymbol",
         L"Klein",
         L"Mittel",
         L"Groß",
         L"Form",
         L"Horizontal",
         L"Quadrat",
         L"Vertikal",
         L"Größe",
         L"Beschriftung unter Kachel anzeigen",
         L"App-Zähler",
         L"An Ort und Stelle fixieren",
         L"Seitenverhältnis",
         L"Hintergrunddichte",
         L"Leicht",
         L"Normal",
         L"Dicht",
         L"Kachelschatten",
         L"Am Desktop-Raster einrasten",
         L"An Bildschirmrändern einrasten",
         L"Allgemein",
         L"Erweitert",
         L"Gruppenfenster",
         L"Hintergrundstil",
         L"Glas",
         L"Einfarbig",
         L"Kontur",
         L"Ecken",
         L"Klein",
         L"Mittel",
         L"Groß",
         L"Rund",
         L"Beim Daraufzeigen hervorheben",
         L"Beschriftungsgröße",
         L"Beschriftung in einer Zeile",
         L"Symbolraster",
         L"Größer",
         L"Dichter",
         L"An Nachbarn ausrichten",
         L"Beim Klicken in den Vordergrund",
         L"Badge in der Ecke",
         L"In der Beschriftung",
         L"Aus",
         L"Beschriftung und Zähler",
         L"Kacheldetails",
         L"Kachelverhalten",
         L"Öffnen",
         L"Umbenennen",
         L"Ordner öffnen",
         L"Gruppe auflösen (Elemente auf den Desktop zurücklegen)",
         L"Alle Kacheln in einer Reihe anordnen",
         L"Alle Kacheln im Raster anordnen",
         L"Gruppe löschen…",
         L"Gruppe löschen",
         L"Diese Gruppe und alle Verknüpfungen und Dateien darin löschen?\n\nDer Gruppenordner wird in den Papierkorb verschoben.",
         L"Gruppe duplizieren",
         L"Alle Gruppen durchsuchen…",
         L"Eigenes Kachelsymbol…",
         L"Eigenes Symbol entfernen",
         L"Gruppen und Einstellungen exportieren…",
         L"Gruppen und Einstellungen importieren…",
         L"Symbolgröße in der Kachel",
         L"Farbe der Beschriftung",
         L"Darstellung auf Standard zurücksetzen",
         L"Apps in allen Gruppen suchen…",
         L"Keine Treffer",
         L"Bilder",
         L"Alle Dateien",
         L"Dieses Bild konnte nicht geladen werden. Wählen Sie eine PNG-, JPG-, GIF-, BMP- oder ICO-Datei.",
         L"Gruppen und Einstellungen exportieren",
         L"Gruppen und Einstellungen importieren",
         L"Gruppen und Einstellungen exportiert.",
         L"Gruppen und Einstellungen konnten nicht exportiert werden.",
         L"Gruppen und Einstellungen aus diesem Ordner importieren?\n\nFehlende Gruppen werden wiederhergestellt und die gespeicherten Einstellungen übernommen. Vorhandene Gruppen bleiben erhalten.",
         L"Dieser Ordner enthält keine Desktop App Groups Plus-Sicherung.",
         L"Gruppen und Einstellungen importiert.",
         L"Gruppen und Einstellungen konnten nicht importiert werden.",
         L" - Kopie",
         L"Dateien zur Gruppe hinzufügen…",
         L"Eine oder mehrere Dateien konnten nicht zur Gruppe hinzugefügt werden.",
         L"Sicherung erstellen",
         L"Zuletzt verwendet",
         L"Gruppe",
         L"Dateispeicherort öffnen",
     }},
    {L"es",
     {
         L"Configuración del grupo",
         L"Configuración de la carpeta",
         L"Este grupo",
         L"Esta carpeta",
         L"Todos los grupos",
         L"Todos",
         L"Diseño",
         L"Vista",
         L"Iconos",
         L"Lista",
         L"Apps por fila",
         L"Elementos por fila",
         L"Tamaño de icono",
         L"Pequeño",
         L"Mediano",
         L"Grande",
         L"Espaciado",
         L"Compacto",
         L"Normal",
         L"Amplio",
         L"Mostrar nombres de apps",
         L"Mostrar nombres",
         L"Color",
         L"Comportamiento",
         L"Ordenar apps",
         L"Ordenar elementos",
         L"Mi orden",
         L"De la A a la Z",
         L"Quitar cuando quede una sola app",
         L"Los cambios se aplican a todos los grupos.",
         L"Los cambios se aplican a todos los grupos y carpetas.",
         L"Restablecer a la configuración de todos los grupos",
         L"Restablecer a la configuración compartida",
         L"Este grupo está vacío",
         L"Esta carpeta está vacía",
         L"Carpeta",
         L"Nuevo grupo",
         L"Icono del escritorio",
         L"Pequeño",
         L"Mediano",
         L"Grande",
         L"Forma",
         L"Horizontal",
         L"Cuadrado",
         L"Vertical",
         L"Tamaño",
         L"Mostrar etiqueta bajo la tarjeta",
         L"Contador de apps",
         L"Bloquear en su sitio",
         L"Proporciones",
         L"Densidad del fondo",
         L"Claro",
         L"Normal",
         L"Denso",
         L"Sombra de la tarjeta",
         L"Ajustar a la cuadrícula del escritorio",
         L"Ajustar a los bordes de la pantalla",
         L"Básico",
         L"Avanzado",
         L"Ventana del grupo",
         L"Estilo de fondo",
         L"Cristal",
         L"Sólido",
         L"Contorno",
         L"Esquinas",
         L"Pequeñas",
         L"Medianas",
         L"Grandes",
         L"Redondas",
         L"Resaltar al pasar el cursor",
         L"Tamaño de etiqueta",
         L"Etiqueta en una línea",
         L"Cuadrícula de iconos",
         L"Más grande",
         L"Más densa",
         L"Alinear con los vecinos",
         L"Traer al frente al hacer clic",
         L"Insignia en la esquina",
         L"En la etiqueta",
         L"Desactivado",
         L"Etiqueta y contador",
         L"Detalles de la tarjeta",
         L"Comportamiento de la tarjeta",
         L"Abrir",
         L"Cambiar nombre",
         L"Abrir carpeta",
         L"Disolver grupo (devolver elementos al escritorio)",
         L"Organizar todas las tarjetas en una fila",
         L"Organizar todas las tarjetas en una cuadrícula",
         L"Eliminar grupo…",
         L"Eliminar grupo",
         L"¿Eliminar este grupo y todos los accesos directos y archivos que contiene?\n\nLa carpeta del grupo se moverá a la Papelera de reciclaje.",
         L"Duplicar grupo",
         L"Buscar en todos los grupos…",
         L"Icono de mosaico personalizado…",
         L"Quitar icono personalizado",
         L"Exportar grupos y ajustes…",
         L"Importar grupos y ajustes…",
         L"Tamaño del icono en el mosaico",
         L"Color de la etiqueta",
         L"Restablecer apariencia a los valores predeterminados",
         L"Buscar aplicaciones en todos los grupos…",
         L"Sin coincidencias",
         L"Imágenes",
         L"Todos los archivos",
         L"No se pudo cargar esta imagen. Elige un archivo PNG, JPG, GIF, BMP o ICO.",
         L"Exportar grupos y ajustes",
         L"Importar grupos y ajustes",
         L"Grupos y ajustes exportados.",
         L"No se pudieron exportar los grupos y ajustes.",
         L"¿Importar grupos y ajustes desde esta carpeta?\n\nSe restaurarán los grupos que falten y se aplicarán los ajustes guardados. Los grupos existentes se conservan.",
         L"Esta carpeta no contiene una copia de seguridad de Desktop App Groups Plus.",
         L"Grupos y ajustes importados.",
         L"No se pudieron importar los grupos y ajustes.",
         L" - Copia",
         L"Añadir archivos al grupo…",
         L"No se pudieron añadir uno o más archivos al grupo.",
         L"Crear copia de seguridad",
         L"Recientes",
         L"Grupo",
         L"Abrir ubicación del archivo",
     }},
    {L"fr",
     {
         L"Paramètres du groupe",
         L"Paramètres du dossier",
         L"Ce groupe",
         L"Ce dossier",
         L"Tous les groupes",
         L"Tous",
         L"Disposition",
         L"Affichage",
         L"Icônes",
         L"Liste",
         L"Applis par ligne",
         L"Éléments par ligne",
         L"Taille des icônes",
         L"Petite",
         L"Moyenne",
         L"Grande",
         L"Espacement",
         L"Compact",
         L"Normal",
         L"Aéré",
         L"Afficher le nom des applis",
         L"Afficher les noms",
         L"Couleur",
         L"Comportement",
         L"Trier les applis",
         L"Trier les éléments",
         L"Mon ordre",
         L"De A à Z",
         L"Supprimer s'il reste une seule appli",
         L"Les modifications s'appliquent à tous les groupes.",
         L"Les modifications s'appliquent à tous les groupes et dossiers.",
         L"Rétablir les paramètres de tous les groupes",
         L"Rétablir les paramètres communs",
         L"Ce groupe est vide",
         L"Ce dossier est vide",
         L"Dossier",
         L"Nouveau groupe",
         L"Icône du bureau",
         L"Petite",
         L"Moyenne",
         L"Grande",
         L"Forme",
         L"Horizontal",
         L"Carré",
         L"Vertical",
         L"Taille",
         L"Afficher l’étiquette sous la tuile",
         L"Compteur d’applis",
         L"Verrouiller en place",
         L"Proportions",
         L"Densité du fond",
         L"Légère",
         L"Normale",
         L"Dense",
         L"Ombre de la tuile",
         L"Aligner sur la grille du bureau",
         L"Aligner sur les bords de l’écran",
         L"Général",
         L"Avancé",
         L"Fenêtre du groupe",
         L"Style du fond",
         L"Verre",
         L"Uni",
         L"Contour",
         L"Coins",
         L"Petit",
         L"Moyen",
         L"Grand",
         L"Arrondi",
         L"Surligner au survol",
         L"Taille de l’étiquette",
         L"Étiquette sur une ligne",
         L"Grille d’icônes",
         L"Plus grande",
         L"Plus dense",
         L"Aligner sur les voisins",
         L"Mettre au premier plan au clic",
         L"Badge dans le coin",
         L"Dans l’étiquette",
         L"Désactivé",
         L"Étiquette et compteur",
         L"Détails de la tuile",
         L"Comportement de la tuile",
         L"Ouvrir",
         L"Renommer",
         L"Ouvrir le dossier",
         L"Dissoudre le groupe (remettre les éléments sur le bureau)",
         L"Aligner toutes les tuiles sur une ligne",
         L"Aligner toutes les tuiles en grille",
         L"Supprimer le groupe…",
         L"Supprimer le groupe",
         L"Supprimer ce groupe ainsi que tous ses raccourcis et fichiers ?\n\nLe dossier du groupe sera déplacé vers la Corbeille.",
         L"Dupliquer le groupe",
         L"Rechercher dans tous les groupes…",
         L"Icône de tuile personnalisée…",
         L"Supprimer l’icône personnalisée",
         L"Exporter les groupes et les paramètres…",
         L"Importer les groupes et les paramètres…",
         L"Taille des icônes dans la tuile",
         L"Couleur du libellé",
         L"Rétablir l’apparence par défaut",
         L"Rechercher des applications dans tous les groupes…",
         L"Aucun résultat",
         L"Images",
         L"Tous les fichiers",
         L"Impossible de charger cette image. Choisissez un fichier PNG, JPG, GIF, BMP ou ICO.",
         L"Exporter les groupes et les paramètres",
         L"Importer les groupes et les paramètres",
         L"Groupes et paramètres exportés.",
         L"Impossible d’exporter les groupes et les paramètres.",
         L"Importer les groupes et les paramètres depuis ce dossier ?\n\nLes groupes manquants seront restaurés et les paramètres enregistrés appliqués. Les groupes existants sont conservés.",
         L"Ce dossier ne contient pas de sauvegarde Desktop App Groups Plus.",
         L"Groupes et paramètres importés.",
         L"Impossible d’importer les groupes et les paramètres.",
         L" - Copie",
         L"Ajouter des fichiers au groupe…",
         L"Impossible d’ajouter un ou plusieurs fichiers au groupe.",
         L"Créer une sauvegarde",
         L"Récents",
         L"Groupe",
         L"Ouvrir l’emplacement du fichier",
     }},
    {L"it",
     {
         L"Impostazioni gruppo",
         L"Impostazioni cartella",
         L"Questo gruppo",
         L"Questa cartella",
         L"Tutti i gruppi",
         L"Tutti",
         L"Layout",
         L"Visualizzazione",
         L"Icone",
         L"Elenco",
         L"App per riga",
         L"Elementi per riga",
         L"Dimensione icone",
         L"Piccole",
         L"Medie",
         L"Grandi",
         L"Spaziatura",
         L"Compatta",
         L"Normale",
         L"Ampia",
         L"Mostra nomi app",
         L"Mostra nomi",
         L"Colore",
         L"Comportamento",
         L"Ordina app",
         L"Ordina elementi",
         L"Il mio ordine",
         L"Dalla A alla Z",
         L"Rimuovi quando resta una sola app",
         L"Le modifiche si applicano a tutti i gruppi.",
         L"Le modifiche si applicano a tutti i gruppi e le cartelle.",
         L"Ripristina impostazioni di tutti i gruppi",
         L"Ripristina impostazioni condivise",
         L"Questo gruppo è vuoto",
         L"Questa cartella è vuota",
         L"Cartella",
         L"Nuovo gruppo",
         L"Icona del desktop",
         L"Piccolo",
         L"Medio",
         L"Grande",
         L"Forma",
         L"Orizzontale",
         L"Quadrato",
         L"Verticale",
         L"Dimensione",
         L"Mostra etichetta sotto la tessera",
         L"Contatore app",
         L"Blocca sul posto",
         L"Proporzioni",
         L"Densità dello sfondo",
         L"Chiaro",
         L"Normale",
         L"Denso",
         L"Ombra della tessera",
         L"Aggancia alla griglia del desktop",
         L"Aggancia ai bordi dello schermo",
         L"Base",
         L"Avanzate",
         L"Finestra del gruppo",
         L"Stile dello sfondo",
         L"Vetro",
         L"Tinta unita",
         L"Contorno",
         L"Angoli",
         L"Piccoli",
         L"Medi",
         L"Grandi",
         L"Arrotondati",
         L"Evidenzia al passaggio del mouse",
         L"Dimensione etichetta",
         L"Etichetta su una riga",
         L"Griglia di icone",
         L"Più grande",
         L"Più densa",
         L"Allinea ai vicini",
         L"Porta in primo piano al clic",
         L"Badge nell'angolo",
         L"Nell'etichetta",
         L"Disattivato",
         L"Etichetta e contatore",
         L"Dettagli tessera",
         L"Comportamento tessera",
         L"Apri",
         L"Rinomina",
         L"Apri cartella",
         L"Sciogli gruppo (riporta gli elementi sul desktop)",
         L"Disponi tutte le tessere in una riga",
         L"Disponi tutte le tessere in una griglia",
         L"Elimina gruppo…",
         L"Elimina gruppo",
         L"Eliminare questo gruppo e tutti i collegamenti e file al suo interno?\n\nLa cartella del gruppo verrà spostata nel Cestino.",
         L"Duplica gruppo",
         L"Cerca in tutti i gruppi…",
         L"Icona della tessera personalizzata…",
         L"Rimuovi icona personalizzata",
         L"Esporta gruppi e impostazioni…",
         L"Importa gruppi e impostazioni…",
         L"Dimensione icone nella tessera",
         L"Colore etichetta",
         L"Ripristina aspetto predefinito",
         L"Cerca app in tutti i gruppi…",
         L"Nessun risultato",
         L"Immagini",
         L"Tutti i file",
         L"Impossibile caricare questa immagine. Scegli un file PNG, JPG, GIF, BMP o ICO.",
         L"Esporta gruppi e impostazioni",
         L"Importa gruppi e impostazioni",
         L"Gruppi e impostazioni esportati.",
         L"Impossibile esportare gruppi e impostazioni.",
         L"Importare gruppi e impostazioni da questa cartella?\n\nI gruppi mancanti verranno ripristinati e le impostazioni salvate applicate. I gruppi esistenti vengono conservati.",
         L"Questa cartella non contiene un backup di Desktop App Groups Plus.",
         L"Gruppi e impostazioni importati.",
         L"Impossibile importare gruppi e impostazioni.",
         L" - Copia",
         L"Aggiungi file al gruppo…",
         L"Impossibile aggiungere uno o più file al gruppo.",
         L"Crea backup",
         L"Recenti",
         L"Gruppo",
         L"Apri percorso file",
     }},
    {L"ja",
     {
         L"グループの設定",
         L"フォルダーの設定",
         L"このグループ",
         L"このフォルダー",
         L"すべてのグループ",
         L"すべて",
         L"レイアウト",
         L"表示",
         L"アイコン",
         L"一覧",
         L"1 行のアプリ数",
         L"1 行の項目数",
         L"アイコンのサイズ",
         L"小",
         L"中",
         L"大",
         L"間隔",
         L"狭い",
         L"標準",
         L"広い",
         L"アプリ名を表示",
         L"名前を表示",
         L"色",
         L"動作",
         L"アプリの並び順",
         L"項目の並び順",
         L"自分の順序",
         L"名前順",
         L"アプリが 1 つになったら削除",
         L"変更はすべてのグループに適用されます。",
         L"変更はすべてのグループとフォルダーに適用されます。",
         L"すべてのグループの設定に戻す",
         L"共通の設定に戻す",
         L"このグループは空です",
         L"このフォルダーは空です",
         L"フォルダー",
         L"新しいグループ",
         L"デスクトップ アイコン",
         L"小",
         L"中",
         L"大",
         L"形状",
         L"横長",
         L"正方形",
         L"縦長",
         L"サイズ",
         L"タイルの下にラベルを表示",
         L"アプリ数",
         L"位置を固定",
         L"縦横比",
         L"背景の濃度",
         L"薄め",
         L"標準",
         L"濃いめ",
         L"タイルの影",
         L"デスクトップのグリッドにスナップ",
         L"画面の端にスナップ",
         L"基本",
         L"詳細",
         L"グループ ウィンドウ",
         L"背景スタイル",
         L"ガラス",
         L"単色",
         L"枠線",
         L"角丸",
         L"小",
         L"中",
         L"大",
         L"丸",
         L"ポイント時に強調表示",
         L"ラベルのサイズ",
         L"ラベルを 1 行で表示",
         L"アイコン グリッド",
         L"大きめ",
         L"高密度",
         L"隣接タイルに合わせる",
         L"クリック時に最前面へ移動",
         L"隅にバッジ",
         L"ラベル内",
         L"オフ",
         L"ラベルとカウンター",
         L"タイルの詳細",
         L"タイルの動作",
         L"開く",
         L"名前の変更",
         L"フォルダーを開く",
         L"グループを解散 (項目をデスクトップに戻す)",
         L"すべてのタイルを 1 行に整列",
         L"すべてのタイルをグリッドに整列",
         L"グループを削除…",
         L"グループを削除",
         L"このグループとその中のすべてのショートカットとファイルを削除しますか?\n\nグループ フォルダーはごみ箱に移動されます。",
         L"グループを複製",
         L"すべてのグループを検索…",
         L"タイルのカスタム アイコン…",
         L"カスタム アイコンを削除",
         L"グループと設定をエクスポート…",
         L"グループと設定をインポート…",
         L"タイル内のアイコンの大きさ",
         L"ラベルの色",
         L"外観を既定に戻す",
         L"すべてのグループのアプリを検索…",
         L"一致なし",
         L"画像",
         L"すべてのファイル",
         L"この画像を読み込めませんでした。PNG、JPG、GIF、BMP、ICO ファイルを選択してください。",
         L"グループと設定をエクスポート",
         L"グループと設定をインポート",
         L"グループと設定をエクスポートしました。",
         L"グループと設定をエクスポートできませんでした。",
         L"このフォルダーからグループと設定をインポートしますか?\n\n不足しているグループは復元され、保存された設定が適用されます。既存のグループは保持されます。",
         L"このフォルダーには Desktop App Groups Plus のバックアップがありません。",
         L"グループと設定をインポートしました。",
         L"グループと設定をインポートできませんでした。",
         L" - コピー",
         L"グループにファイルを追加…",
         L"グループに 1 つ以上のファイルを追加できませんでした。",
         L"バックアップを作成",
         L"最近使用した項目",
         L"グループ",
         L"ファイルの場所を開く",
     }},
    {L"ko",
     {
         L"그룹 설정",
         L"폴더 설정",
         L"이 그룹",
         L"이 폴더",
         L"모든 그룹",
         L"모두",
         L"레이아웃",
         L"보기",
         L"아이콘",
         L"목록",
         L"행당 앱 수",
         L"행당 항목 수",
         L"아이콘 크기",
         L"작게",
         L"보통",
         L"크게",
         L"간격",
         L"좁게",
         L"보통",
         L"넓게",
         L"앱 이름 표시",
         L"이름 표시",
         L"색",
         L"동작",
         L"앱 정렬",
         L"항목 정렬",
         L"내 순서",
         L"이름순",
         L"앱이 하나 남으면 제거",
         L"변경 내용은 모든 그룹에 적용됩니다.",
         L"변경 내용은 모든 그룹과 폴더에 적용됩니다.",
         L"모든 그룹 설정으로 재설정",
         L"공유 설정으로 재설정",
         L"이 그룹은 비어 있습니다",
         L"이 폴더는 비어 있습니다",
         L"폴더",
         L"새 그룹",
         L"바탕 화면 아이콘",
         L"작게",
         L"보통",
         L"크게",
         L"모양",
         L"가로",
         L"정사각형",
         L"세로",
         L"크기",
         L"타일 아래에 레이블 표시",
         L"앱 카운터",
         L"위치 고정",
         L"비율",
         L"배경 농도",
         L"옅게",
         L"보통",
         L"진하게",
         L"타일 그림자",
         L"바탕 화면 눈금에 맞추기",
         L"화면 가장자리에 맞추기",
         L"기본",
         L"고급",
         L"그룹 창",
         L"배경 스타일",
         L"유리",
         L"단색",
         L"테두리",
         L"모서리",
         L"작게",
         L"보통",
         L"크게",
         L"둥글게",
         L"마우스를 올리면 강조",
         L"레이블 크기",
         L"레이블 한 줄로 표시",
         L"아이콘 격자",
         L"크게",
         L"촘촘히",
         L"이웃 타일에 맞추기",
         L"클릭 시 맨 앞으로 가져오기",
         L"모서리 배지",
         L"레이블에 표시",
         L"끔",
         L"레이블 및 카운터",
         L"타일 세부 정보",
         L"타일 동작",
         L"열기",
         L"이름 바꾸기",
         L"폴더 열기",
         L"그룹 해제(항목을 바탕 화면으로 되돌리기)",
         L"모든 타일을 한 줄로 정렬",
         L"모든 타일을 그리드로 정렬",
         L"그룹 삭제…",
         L"그룹 삭제",
         L"이 그룹과 그 안의 모든 바로 가기 및 파일을 삭제할까요?\n\n그룹 폴더는 휴지통으로 이동됩니다.",
         L"그룹 복제",
         L"모든 그룹 검색…",
         L"사용자 지정 타일 아이콘…",
         L"사용자 지정 아이콘 제거",
         L"그룹 및 설정 내보내기…",
         L"그룹 및 설정 가져오기…",
         L"타일 아이콘 크기",
         L"레이블 색",
         L"모양을 기본값으로 재설정",
         L"모든 그룹에서 앱 검색…",
         L"일치 항목 없음",
         L"이미지",
         L"모든 파일",
         L"이미지를 불러올 수 없습니다. PNG, JPG, GIF, BMP 또는 ICO 파일을 선택하세요.",
         L"그룹 및 설정 내보내기",
         L"그룹 및 설정 가져오기",
         L"그룹 및 설정을 내보냈습니다.",
         L"그룹 및 설정을 내보낼 수 없습니다.",
         L"이 폴더에서 그룹 및 설정을 가져오시겠습니까?\n\n없는 그룹은 복원되고 저장된 설정이 적용됩니다. 기존 그룹은 유지됩니다.",
         L"이 폴더에는 Desktop App Groups Plus 백업이 없습니다.",
         L"그룹 및 설정을 가져왔습니다.",
         L"그룹 및 설정을 가져올 수 없습니다.",
         L" - 복사본",
         L"그룹에 파일 추가…",
         L"그룹에 파일을 하나 이상 추가하지 못했습니다.",
         L"백업 만들기",
         L"최근 항목",
         L"그룹",
         L"파일 위치 열기",
     }},
    {L"nl",
     {
         L"Groepsinstellingen",
         L"Mapinstellingen",
         L"Deze groep",
         L"Deze map",
         L"Alle groepen",
         L"Alle",
         L"Indeling",
         L"Weergave",
         L"Pictogrammen",
         L"Lijst",
         L"Apps per rij",
         L"Items per rij",
         L"Pictogramgrootte",
         L"Klein",
         L"Middel",
         L"Groot",
         L"Afstand",
         L"Compact",
         L"Normaal",
         L"Ruim",
         L"App-namen tonen",
         L"Namen tonen",
         L"Kleur",
         L"Gedrag",
         L"Apps sorteren",
         L"Items sorteren",
         L"Mijn volgorde",
         L"A tot Z",
         L"Verwijderen als er één app over is",
         L"Wijzigingen gelden voor alle groepen.",
         L"Wijzigingen gelden voor alle groepen en mappen.",
         L"Terugzetten naar instellingen van alle groepen",
         L"Terugzetten naar gedeelde instellingen",
         L"Deze groep is leeg",
         L"Deze map is leeg",
         L"Map",
         L"Nieuwe groep",
         L"Bureaubladpictogram",
         L"Klein",
         L"Middel",
         L"Groot",
         L"Vorm",
         L"Horizontaal",
         L"Vierkant",
         L"Verticaal",
         L"Grootte",
         L"Label onder tegel tonen",
         L"App-teller",
         L"Vastzetten op plaats",
         L"Verhoudingen",
         L"Achtergronddichtheid",
         L"Licht",
         L"Normaal",
         L"Dicht",
         L"Tegelschaduw",
         L"Uitlijnen op bureaubladraster",
         L"Uitlijnen op schermranden",
         L"Basis",
         L"Geavanceerd",
         L"Groepsvenster",
         L"Achtergrondstijl",
         L"Glas",
         L"Effen",
         L"Omlijning",
         L"Hoeken",
         L"Klein",
         L"Middel",
         L"Groot",
         L"Rond",
         L"Markeren bij aanwijzen",
         L"Labelgrootte",
         L"Label op één regel",
         L"Pictogramraster",
         L"Groter",
         L"Dichter",
         L"Uitlijnen op buren",
         L"Naar voren bij klikken",
         L"Badge in hoek",
         L"In het label",
         L"Uit",
         L"Label en teller",
         L"Tegeldetails",
         L"Tegelgedrag",
         L"Openen",
         L"Naam wijzigen",
         L"Map openen",
         L"Groep opheffen (items terug naar bureaublad)",
         L"Alle tegels in één rij rangschikken",
         L"Alle tegels in een raster rangschikken",
         L"Groep verwijderen…",
         L"Groep verwijderen",
         L"Deze groep en alle snelkoppelingen en bestanden erin verwijderen?\n\nDe groepsmap wordt naar de Prullenbak verplaatst.",
         L"Groep dupliceren",
         L"Alle groepen doorzoeken…",
         L"Aangepast tegelpictogram…",
         L"Aangepast pictogram verwijderen",
         L"Groepen en instellingen exporteren…",
         L"Groepen en instellingen importeren…",
         L"Pictogramgrootte in tegel",
         L"Kleur van het label",
         L"Uiterlijk terugzetten naar standaard",
         L"Apps in alle groepen zoeken…",
         L"Geen resultaten",
         L"Afbeeldingen",
         L"Alle bestanden",
         L"Kan deze afbeelding niet laden. Kies een PNG-, JPG-, GIF-, BMP- of ICO-bestand.",
         L"Groepen en instellingen exporteren",
         L"Groepen en instellingen importeren",
         L"Groepen en instellingen geëxporteerd.",
         L"Kan groepen en instellingen niet exporteren.",
         L"Groepen en instellingen uit deze map importeren?\n\nOntbrekende groepen worden hersteld en de opgeslagen instellingen toegepast. Bestaande groepen blijven behouden.",
         L"Deze map bevat geen back-up van Desktop App Groups Plus.",
         L"Groepen en instellingen geïmporteerd.",
         L"Kan groepen en instellingen niet importeren.",
         L" - Kopie",
         L"Bestanden aan groep toevoegen…",
         L"Kan een of meer bestanden niet aan de groep toevoegen.",
         L"Back-up maken",
         L"Recent",
         L"Groep",
         L"Bestandslocatie openen",
     }},
    {L"pl",
     {
         L"Ustawienia grupy",
         L"Ustawienia folderu",
         L"Ta grupa",
         L"Ten folder",
         L"Wszystkie grupy",
         L"Wszystkie",
         L"Układ",
         L"Widok",
         L"Ikony",
         L"Lista",
         L"Aplikacje w wierszu",
         L"Elementy w wierszu",
         L"Rozmiar ikon",
         L"Małe",
         L"Średnie",
         L"Duże",
         L"Odstępy",
         L"Wąskie",
         L"Normalne",
         L"Szerokie",
         L"Pokaż nazwy aplikacji",
         L"Pokaż nazwy",
         L"Kolor",
         L"Zachowanie",
         L"Sortuj aplikacje",
         L"Sortuj elementy",
         L"Moja kolejność",
         L"Od A do Z",
         L"Usuń, gdy zostanie jedna aplikacja",
         L"Zmiany dotyczą wszystkich grup.",
         L"Zmiany dotyczą wszystkich grup i folderów.",
         L"Przywróć ustawienia wszystkich grup",
         L"Przywróć wspólne ustawienia",
         L"Ta grupa jest pusta",
         L"Ten folder jest pusty",
         L"Folder",
         L"Nowa grupa",
         L"Ikona na pulpicie",
         L"Mały",
         L"Średni",
         L"Duży",
         L"Kształt",
         L"Poziomy",
         L"Kwadrat",
         L"Pionowy",
         L"Rozmiar",
         L"Pokaż etykietę pod kafelkiem",
         L"Licznik aplikacji",
         L"Zablokuj w miejscu",
         L"Proporcje",
         L"Gęstość tła",
         L"Jasne",
         L"Normalne",
         L"Gęste",
         L"Cień kafelka",
         L"Przyciągaj do siatki pulpitu",
         L"Przyciągaj do krawędzi ekranu",
         L"Podstawowe",
         L"Zaawansowane",
         L"Okno grupy",
         L"Styl tła",
         L"Szkło",
         L"Jednolity",
         L"Obrys",
         L"Rogi",
         L"Małe",
         L"Średnie",
         L"Duże",
         L"Zaokrąglone",
         L"Podświetlaj po najechaniu",
         L"Rozmiar etykiety",
         L"Etykieta w jednej linii",
         L"Siatka ikon",
         L"Większa",
         L"Gęstsza",
         L"Wyrównaj do sąsiadów",
         L"Przenieś na wierzch po kliknięciu",
         L"Plakietka w rogu",
         L"W etykiecie",
         L"Wyłączone",
         L"Etykieta i licznik",
         L"Szczegóły kafelka",
         L"Zachowanie kafelka",
         L"Otwórz",
         L"Zmień nazwę",
         L"Otwórz folder",
         L"Rozwiąż grupę (przenieś elementy z powrotem na pulpit)",
         L"Ułóż wszystkie kafelki w jednym rzędzie",
         L"Ułóż wszystkie kafelki w siatce",
         L"Usuń grupę…",
         L"Usuń grupę",
         L"Usunąć tę grupę oraz wszystkie skróty i pliki w niej?\n\nFolder grupy zostanie przeniesiony do Kosza.",
         L"Duplikuj grupę",
         L"Przeszukaj wszystkie grupy…",
         L"Niestandardowa ikona kafelka…",
         L"Usuń niestandardową ikonę",
         L"Eksportuj grupy i ustawienia…",
         L"Importuj grupy i ustawienia…",
         L"Rozmiar ikon na kafelku",
         L"Kolor etykiety",
         L"Przywróć domyślny wygląd",
         L"Szukaj aplikacji we wszystkich grupach…",
         L"Brak wyników",
         L"Obrazy",
         L"Wszystkie pliki",
         L"Nie można wczytać tego obrazu. Wybierz plik PNG, JPG, GIF, BMP lub ICO.",
         L"Eksportuj grupy i ustawienia",
         L"Importuj grupy i ustawienia",
         L"Wyeksportowano grupy i ustawienia.",
         L"Nie można wyeksportować grup i ustawień.",
         L"Zaimportować grupy i ustawienia z tego folderu?\n\nBrakujące grupy zostaną przywrócone, a zapisane ustawienia zastosowane. Istniejące grupy zostaną zachowane.",
         L"Ten folder nie zawiera kopii zapasowej Desktop App Groups Plus.",
         L"Zaimportowano grupy i ustawienia.",
         L"Nie można zaimportować grup i ustawień.",
         L" - Kopia",
         L"Dodaj pliki do grupy…",
         L"Nie udało się dodać co najmniej jednego pliku do grupy.",
         L"Utwórz kopię zapasową",
         L"Ostatnie",
         L"Grupa",
         L"Otwórz lokalizację pliku",
     }},
    {L"pt",
     {
         L"Configurações do grupo",
         L"Configurações da pasta",
         L"Este grupo",
         L"Esta pasta",
         L"Todos os grupos",
         L"Todos",
         L"Layout",
         L"Exibição",
         L"Ícones",
         L"Lista",
         L"Apps por linha",
         L"Itens por linha",
         L"Tamanho dos ícones",
         L"Pequeno",
         L"Médio",
         L"Grande",
         L"Espaçamento",
         L"Compacto",
         L"Normal",
         L"Amplo",
         L"Mostrar nomes dos apps",
         L"Mostrar nomes",
         L"Cor",
         L"Comportamento",
         L"Ordenar apps",
         L"Ordenar itens",
         L"Minha ordem",
         L"De A a Z",
         L"Remover quando restar um só app",
         L"As alterações valem para todos os grupos.",
         L"As alterações valem para todos os grupos e pastas.",
         L"Redefinir para as configurações de todos os grupos",
         L"Redefinir para as configurações compartilhadas",
         L"Este grupo está vazio",
         L"Esta pasta está vazia",
         L"Pasta",
         L"Novo grupo",
         L"Ícone da área de trabalho",
         L"Pequeno",
         L"Médio",
         L"Grande",
         L"Forma",
         L"Horizontal",
         L"Quadrado",
         L"Vertical",
         L"Tamanho",
         L"Mostrar rótulo sob o bloco",
         L"Contador de apps",
         L"Bloquear no lugar",
         L"Proporções",
         L"Densidade do fundo",
         L"Claro",
         L"Normal",
         L"Denso",
         L"Sombra do bloco",
         L"Ajustar à grade da área de trabalho",
         L"Ajustar às bordas da tela",
         L"Básico",
         L"Avançado",
         L"Janela do grupo",
         L"Estilo de fundo",
         L"Vidro",
         L"Sólido",
         L"Contorno",
         L"Cantos",
         L"Pequenos",
         L"Médios",
         L"Grandes",
         L"Arredondados",
         L"Destacar ao passar o mouse",
         L"Tamanho do rótulo",
         L"Rótulo em uma linha",
         L"Grade de ícones",
         L"Maior",
         L"Mais densa",
         L"Alinhar aos vizinhos",
         L"Trazer para frente ao clicar",
         L"Selo no canto",
         L"No rótulo",
         L"Desativado",
         L"Rótulo e contador",
         L"Detalhes do bloco",
         L"Comportamento do bloco",
         L"Abrir",
         L"Renomear",
         L"Abrir pasta",
         L"Dissolver grupo (devolver itens para a área de trabalho)",
         L"Organizar todos os blocos em uma linha",
         L"Organizar todos os blocos em uma grade",
         L"Excluir grupo…",
         L"Excluir grupo",
         L"Excluir este grupo e todos os atalhos e arquivos contidos nele?\n\nA pasta do grupo será movida para a Lixeira.",
         L"Duplicar grupo",
         L"Pesquisar em todos os grupos…",
         L"Ícone de bloco personalizado…",
         L"Remover ícone personalizado",
         L"Exportar grupos e configurações…",
         L"Importar grupos e configurações…",
         L"Tamanho do ícone no bloco",
         L"Cor do rótulo",
         L"Redefinir aparência para o padrão",
         L"Pesquisar aplicativos em todos os grupos…",
         L"Nenhum resultado",
         L"Imagens",
         L"Todos os arquivos",
         L"Não foi possível carregar esta imagem. Escolha um arquivo PNG, JPG, GIF, BMP ou ICO.",
         L"Exportar grupos e configurações",
         L"Importar grupos e configurações",
         L"Grupos e configurações exportados.",
         L"Não foi possível exportar os grupos e configurações.",
         L"Importar grupos e configurações desta pasta?\n\nGrupos ausentes serão restaurados e as configurações salvas aplicadas. Os grupos existentes serão mantidos.",
         L"Esta pasta não contém um backup do Desktop App Groups Plus.",
         L"Grupos e configurações importados.",
         L"Não foi possível importar os grupos e configurações.",
         L" - Cópia",
         L"Adicionar arquivos ao grupo…",
         L"Não foi possível adicionar um ou mais arquivos ao grupo.",
         L"Criar backup",
         L"Recentes",
         L"Grupo",
         L"Abrir local do arquivo",
     }},
    {L"ru",
     {
         L"Настройки группы",
         L"Настройки папки",
         L"Эта группа",
         L"Эта папка",
         L"Все группы",
         L"Все",
         L"Макет",
         L"Вид",
         L"Значки",
         L"Список",
         L"Приложений в строке",
         L"Элементов в строке",
         L"Размер значков",
         L"Мелкие",
         L"Средние",
         L"Крупные",
         L"Интервалы",
         L"Плотно",
         L"Обычно",
         L"Свободно",
         L"Показывать названия приложений",
         L"Показывать названия",
         L"Цвет",
         L"Поведение",
         L"Сортировка приложений",
         L"Сортировка элементов",
         L"Мой порядок",
         L"От А до Я",
         L"Удалять, когда остаётся одно приложение",
         L"Изменения применяются ко всем группам.",
         L"Изменения применяются ко всем группам и папкам.",
         L"Сбросить к настройкам всех групп",
         L"Сбросить к общим настройкам",
         L"Эта группа пуста",
         L"Эта папка пуста",
         L"Папка",
         L"Новая группа",
         L"Иконка на рабочем столе",
         L"Маленькая",
         L"Средняя",
         L"Большая",
         L"Форма",
         L"Горизонтальный",
         L"Квадрат",
         L"Вертикальный",
         L"Размер",
         L"Подпись под плиткой",
         L"Счётчик приложений",
         L"Закрепить на месте",
         L"Пропорции",
         L"Плотность фона",
         L"Лёгкий",
         L"Обычный",
         L"Плотный",
         L"Тень плитки",
         L"Привязка к сетке",
         L"Прилипание к краям",
         L"Основные",
         L"Дополнительные",
         L"Окно группы",
         L"Стиль фона",
         L"Стекло",
         L"Сплошной цвет",
         L"Контур",
         L"Углы",
         L"Малые",
         L"Средние",
         L"Крупные",
         L"Круглые",
         L"Подсветка при наведении",
         L"Размер подписи",
         L"Подпись в одну строку",
         L"Сетка иконок",
         L"Крупнее",
         L"Мельче",
         L"Выравнивание по соседям",
         L"Поднимать наверх при клике",
         L"Бейдж в углу",
         L"В подписи",
         L"Выкл.",
         L"Подпись и счётчик",
         L"Детали плитки",
         L"Поведение плитки",
         L"Открыть",
         L"Переименовать",
         L"Открыть папку",
         L"Растворить группу (вернуть элементы на рабочий стол)",
         L"Выровнять все плитки в ряд",
         L"Выровнять все плитки сеткой",
         L"Удалить группу…",
         L"Удалить группу",
         L"Удалить эту группу и все ярлыки и файлы в ней?\n\nПапка группы будет перемещена в Корзину.",
         L"Дублировать группу",
         L"Поиск по всем группам…",
         L"Свой значок плитки…",
         L"Убрать свой значок",
         L"Экспорт групп и настроек…",
         L"Импорт групп и настроек…",
         L"Размер значков в плитке",
         L"Цвет подписи",
         L"Сбросить оформление",
         L"Поиск приложений во всех группах…",
         L"Ничего не найдено",
         L"Изображения",
         L"Все файлы",
         L"Не удалось загрузить это изображение. Выберите файл PNG, JPG, GIF, BMP или ICO.",
         L"Экспорт групп и настроек",
         L"Импорт групп и настроек",
         L"Группы и настройки экспортированы.",
         L"Не удалось экспортировать группы и настройки.",
         L"Импортировать группы и настройки из этой папки?\n\nНедостающие группы будут восстановлены, а сохранённые настройки применены. Существующие группы останутся на месте.",
         L"В этой папке нет резервной копии Desktop App Groups Plus.",
         L"Группы и настройки импортированы.",
         L"Не удалось импортировать группы и настройки.",
         L" - копия",
         L"Добавить файлы в группу…",
         L"Не удалось добавить один или несколько файлов в группу.",
         L"Создать резервную копию",
         L"Недавние",
         L"Группа",
         L"Открыть расположение файла",
     }},
    {L"tr",
     {
         L"Grup ayarları",
         L"Klasör ayarları",
         L"Bu grup",
         L"Bu klasör",
         L"Tüm gruplar",
         L"Tümü",
         L"Düzen",
         L"Görünüm",
         L"Simgeler",
         L"Liste",
         L"Satır başına uygulama",
         L"Satır başına öğe",
         L"Simge boyutu",
         L"Küçük",
         L"Orta",
         L"Büyük",
         L"Aralık",
         L"Sıkı",
         L"Normal",
         L"Geniş",
         L"Uygulama adlarını göster",
         L"Adları göster",
         L"Renk",
         L"Davranış",
         L"Uygulamaları sırala",
         L"Öğeleri sırala",
         L"Benim sıram",
         L"A'dan Z'ye",
         L"Tek uygulama kalınca kaldır",
         L"Değişiklikler tüm gruplara uygulanır.",
         L"Değişiklikler tüm gruplara ve klasörlere uygulanır.",
         L"Tüm grupların ayarlarına sıfırla",
         L"Ortak ayarlara sıfırla",
         L"Bu grup boş",
         L"Bu klasör boş",
         L"Klasör",
         L"Yeni grup",
         L"Masaüstü simgesi",
         L"Küçük",
         L"Orta",
         L"Büyük",
         L"Şekil",
         L"Yatay",
         L"Kare",
         L"Dikey",
         L"Boyut",
         L"Kutucuk altında etiketi göster",
         L"Uygulama sayacı",
         L"Yerinde kilitle",
         L"Oranlar",
         L"Arka plan yoğunluğu",
         L"Açık",
         L"Normal",
         L"Yoğun",
         L"Kutucuk gölgesi",
         L"Masaüstü kılavuz çizgisine yapıştır",
         L"Ekran kenarlarına yapıştır",
         L"Temel",
         L"Gelişmiş",
         L"Grup penceresi",
         L"Arka plan stili",
         L"Cam",
         L"Düz",
         L"Çerçeve",
         L"Köşeler",
         L"Küçük",
         L"Orta",
         L"Büyük",
         L"Yuvarlak",
         L"Üzerine gelince vurgula",
         L"Etiket boyutu",
         L"Tek satırda etiket",
         L"Simge ızgarası",
         L"Daha büyük",
         L"Daha sık",
         L"Komşulara hizala",
         L"Tıklamada öne getir",
         L"Köşede rozet",
         L"Etiketin içinde",
         L"Kapalı",
         L"Etiket ve sayaç",
         L"Kutucuk ayrıntıları",
         L"Kutucuk davranışı",
         L"Aç",
         L"Yeniden adlandır",
         L"Klasörü aç",
         L"Grubu dağıt (öğeleri masaüstüne geri döndür)",
         L"Tüm kutucukları tek satırda hizala",
         L"Tüm kutucukları ızgarada hizala",
         L"Grubu sil…",
         L"Grubu sil",
         L"Bu grup ve içindeki tüm kısayollar ve dosyalar silinsin mi?\n\nGrup klasörü Geri Dönüşüm Kutusu'na taşınacak.",
         L"Grubu çoğalt",
         L"Tüm gruplarda ara…",
         L"Özel kutucuk simgesi…",
         L"Özel simgeyi kaldır",
         L"Grupları ve ayarları dışa aktar…",
         L"Grupları ve ayarları içe aktar…",
         L"Kutucuktaki simge boyutu",
         L"Etiket rengi",
         L"Görünümü varsayılana sıfırla",
         L"Tüm gruplardaki uygulamalarda ara…",
         L"Eşleşme yok",
         L"Resimler",
         L"Tüm dosyalar",
         L"Bu resim yüklenemedi. PNG, JPG, GIF, BMP veya ICO dosyası seçin.",
         L"Grupları ve ayarları dışa aktar",
         L"Grupları ve ayarları içe aktar",
         L"Gruplar ve ayarlar dışa aktarıldı.",
         L"Gruplar ve ayarlar dışa aktarılamadı.",
         L"Bu klasörden gruplar ve ayarlar içe aktarılsın mı?\n\nEksik gruplar geri yüklenir ve kayıtlı ayarlar uygulanır. Mevcut gruplar korunur.",
         L"Bu klasörde Desktop App Groups Plus yedeği yok.",
         L"Gruplar ve ayarlar içe aktarıldı.",
         L"Gruplar ve ayarlar içe aktarılamadı.",
         L" - Kopya",
         L"Gruba dosya ekle…",
         L"Bir veya daha fazla dosya gruba eklenemedi.",
         L"Yedek oluştur",
         L"Son kullanılanlar",
         L"Grup",
         L"Dosya konumunu aç",
     }},
    {L"uk",
     {
         L"Налаштування групи",
         L"Налаштування папки",
         L"Ця група",
         L"Ця папка",
         L"Усі групи",
         L"Усі",
         L"Макет",
         L"Вигляд",
         L"Значки",
         L"Список",
         L"Програм у рядку",
         L"Елементів у рядку",
         L"Розмір значків",
         L"Малі",
         L"Середні",
         L"Великі",
         L"Інтервали",
         L"Щільно",
         L"Звичайно",
         L"Вільно",
         L"Показувати назви програм",
         L"Показувати назви",
         L"Колір",
         L"Поведінка",
         L"Сортування програм",
         L"Сортування елементів",
         L"Мій порядок",
         L"Від А до Я",
         L"Видаляти, коли лишається одна програма",
         L"Зміни застосовуються до всіх груп.",
         L"Зміни застосовуються до всіх груп і папок.",
         L"Скинути до налаштувань усіх груп",
         L"Скинути до спільних налаштувань",
         L"Ця група порожня",
         L"Ця папка порожня",
         L"Папка",
         L"Нова група",
         L"Значок на робочому столі",
         L"Малий",
         L"Середній",
         L"Великий",
         L"Форма",
         L"Горизонтальна",
         L"Квадрат",
         L"Вертикальна",
         L"Розмір",
         L"Показувати підпис під плиткою",
         L"Лічильник програм",
         L"Закріпити на місці",
         L"Пропорції",
         L"Щільність фону",
         L"Світлий",
         L"Звичайний",
         L"Щільний",
         L"Тінь плитки",
         L"Прив’язувати до сітки робочого столу",
         L"Прив’язувати до країв екрана",
         L"Основні",
         L"Додаткові",
         L"Вікно групи",
         L"Стиль фону",
         L"Скло",
         L"Суцільний",
         L"Контур",
         L"Кути",
         L"Малі",
         L"Середні",
         L"Великі",
         L"Заокруглені",
         L"Підсвічувати при наведенні",
         L"Розмір підпису",
         L"Підпис в один рядок",
         L"Сітка значків",
         L"Більша",
         L"Щільніша",
         L"Вирівнювати із сусідами",
         L"Піднімати наверх при кліку",
         L"Значок у куті",
         L"У підписі",
         L"Вимкнено",
         L"Підпис і лічильник",
         L"Деталі плитки",
         L"Поведінка плитки",
         L"Відкрити",
         L"Перейменувати",
         L"Відкрити папку",
         L"Розпустити групу (повернути елементи на робочий стіл)",
         L"Вирівняти всі плитки в ряд",
         L"Вирівняти всі плитки сіткою",
         L"Видалити групу…",
         L"Видалити групу",
         L"Видалити цю групу та всі ярлики й файли в ній?\n\nПапку групи буде переміщено до Кошика.",
         L"Дублювати групу",
         L"Пошук по всіх групах…",
         L"Власний значок плитки…",
         L"Прибрати власний значок",
         L"Експорт груп і налаштувань…",
         L"Імпорт груп і налаштувань…",
         L"Розмір значків у плитці",
         L"Колір підпису",
         L"Скинути оформлення",
         L"Пошук програм у всіх групах…",
         L"Нічого не знайдено",
         L"Зображення",
         L"Усі файли",
         L"Не вдалося завантажити це зображення. Виберіть файл PNG, JPG, GIF, BMP або ICO.",
         L"Експорт груп і налаштувань",
         L"Імпорт груп і налаштувань",
         L"Групи й налаштування експортовано.",
         L"Не вдалося експортувати групи й налаштування.",
         L"Імпортувати групи й налаштування з цієї папки?\n\nВідсутні групи буде відновлено, а збережені налаштування застосовано. Наявні групи залишаться на місці.",
         L"У цій папці немає резервної копії Desktop App Groups Plus.",
         L"Групи й налаштування імпортовано.",
         L"Не вдалося імпортувати групи й налаштування.",
         L" - копія",
         L"Додати файли до групи…",
         L"Не вдалося додати один або кілька файлів до групи.",
         L"Створити резервну копію",
         L"Нещодавні",
         L"Група",
         L"Відкрити розташування файлу",
     }},
    {L"zh-CN",
     {
         L"组设置",
         L"文件夹设置",
         L"此组",
         L"此文件夹",
         L"所有组",
         L"全部",
         L"布局",
         L"视图",
         L"图标",
         L"列表",
         L"每行应用数",
         L"每行项目数",
         L"图标大小",
         L"小",
         L"中",
         L"大",
         L"间距",
         L"紧凑",
         L"正常",
         L"宽松",
         L"显示应用名称",
         L"显示名称",
         L"颜色",
         L"行为",
         L"应用排序",
         L"项目排序",
         L"我的顺序",
         L"按名称",
         L"仅剩一个应用时删除",
         L"更改将应用于所有组。",
         L"更改将应用于所有组和文件夹。",
         L"重置为所有组的设置",
         L"重置为共享设置",
         L"此组为空",
         L"此文件夹为空",
         L"文件夹",
         L"新建组",
         L"桌面图标",
         L"小",
         L"中",
         L"大",
         L"形状",
         L"横向",
         L"正方形",
         L"纵向",
         L"大小",
         L"在磁贴下显示标签",
         L"应用计数",
         L"锁定位置",
         L"比例",
         L"背景密度",
         L"淡",
         L"正常",
         L"浓",
         L"磁贴阴影",
         L"对齐到桌面网格",
         L"吸附到屏幕边缘",
         L"基本",
         L"高级",
         L"组窗口",
         L"背景样式",
         L"玻璃",
         L"纯色",
         L"描边",
         L"圆角",
         L"小",
         L"中",
         L"大",
         L"圆",
         L"悬停时高亮",
         L"标签大小",
         L"标签单行显示",
         L"图标网格",
         L"较大",
         L"较密",
         L"与相邻磁贴对齐",
         L"点击时置顶",
         L"角标",
         L"标签中",
         L"关闭",
         L"标签和计数",
         L"磁贴细节",
         L"磁贴行为",
         L"打开",
         L"重命名",
         L"打开文件夹",
         L"解散分组（将项目移回桌面）",
         L"将所有磁贴排成一行",
         L"将所有磁贴排列成网格",
         L"删除分组…",
         L"删除分组",
         L"要删除此分组及其中的所有快捷方式和文件吗？\n\n分组文件夹将被移到回收站。",
         L"复制组",
         L"搜索所有组…",
         L"自定义磁贴图标…",
         L"移除自定义图标",
         L"导出组和设置…",
         L"导入组和设置…",
         L"磁贴中的图标大小",
         L"标签颜色",
         L"将外观重置为默认值",
         L"在所有组中搜索应用…",
         L"没有匹配项",
         L"图像",
         L"所有文件",
         L"无法加载此图像。请选择 PNG、JPG、GIF、BMP 或 ICO 文件。",
         L"导出组和设置",
         L"导入组和设置",
         L"已导出组和设置。",
         L"无法导出组和设置。",
         L"从此文件夹导入组和设置？\n\n缺少的组将被恢复，已保存的设置将被应用。现有组将保留。",
         L"此文件夹中没有 Desktop App Groups Plus 备份。",
         L"已导入组和设置。",
         L"无法导入组和设置。",
         L" - 副本",
         L"将文件添加到组…",
         L"无法将一个或多个文件添加到组。",
         L"创建备份",
         L"最近使用",
         L"组",
         L"打开文件位置",
     }},
    {L"zh-TW",
     {
         L"群組設定",
         L"資料夾設定",
         L"此群組",
         L"此資料夾",
         L"所有群組",
         L"全部",
         L"版面配置",
         L"檢視",
         L"圖示",
         L"清單",
         L"每列應用程式數",
         L"每列項目數",
         L"圖示大小",
         L"小",
         L"中",
         L"大",
         L"間距",
         L"緊密",
         L"標準",
         L"寬鬆",
         L"顯示應用程式名稱",
         L"顯示名稱",
         L"色彩",
         L"行為",
         L"應用程式排序",
         L"項目排序",
         L"我的順序",
         L"依名稱",
         L"只剩一個應用程式時移除",
         L"變更會套用到所有群組。",
         L"變更會套用到所有群組和資料夾。",
         L"重設為所有群組的設定",
         L"重設為共用設定",
         L"此群組是空的",
         L"此資料夾是空的",
         L"資料夾",
         L"新群組",
         L"桌面圖示",
         L"小",
         L"中",
         L"大",
         L"形狀",
         L"橫向",
         L"正方形",
         L"直向",
         L"大小",
         L"在磚塊下方顯示標籤",
         L"應用程式計數",
         L"鎖定位置",
         L"比例",
         L"背景密度",
         L"淡",
         L"標準",
         L"濃",
         L"磚塊陰影",
         L"對齊桌面格線",
         L"吸附到螢幕邊緣",
         L"基本",
         L"進階",
         L"群組視窗",
         L"背景樣式",
         L"玻璃",
         L"純色",
         L"外框",
         L"圓角",
         L"小",
         L"中",
         L"大",
         L"圓",
         L"暫留時醒目提示",
         L"標籤大小",
         L"標籤單行顯示",
         L"圖示格線",
         L"較大",
         L"較密",
         L"與相鄰磚塊對齊",
         L"點擊時移至最上層",
         L"角落徽章",
         L"標籤中",
         L"關閉",
         L"標籤與計數",
         L"磚塊詳細資料",
         L"磚塊行為",
         L"開啟",
         L"重新命名",
         L"開啟資料夾",
         L"解散群組（將項目移回桌面）",
         L"將所有磚塊排列成一行",
         L"將所有磚塊排列成網格",
         L"刪除群組…",
         L"刪除群組",
         L"要刪除此群組及其中的所有捷徑與檔案嗎？\n\n群組資料夾將被移至資源回收筒。",
         L"複製群組",
         L"搜尋所有群組…",
         L"自訂磚塊圖示…",
         L"移除自訂圖示",
         L"匯出群組與設定…",
         L"匯入群組與設定…",
         L"磚塊中的圖示大小",
         L"標籤色彩",
         L"將外觀重設為預設值",
         L"在所有群組中搜尋應用程式…",
         L"沒有相符項目",
         L"影像",
         L"所有檔案",
         L"無法載入此影像。請選擇 PNG、JPG、GIF、BMP 或 ICO 檔案。",
         L"匯出群組與設定",
         L"匯入群組與設定",
         L"已匯出群組與設定。",
         L"無法匯出群組與設定。",
         L"從此資料夾匯入群組與設定？\n\n缺少的群組將會還原，並套用已儲存的設定。現有群組會保留。",
         L"此資料夾中沒有 Desktop App Groups Plus 備份。",
         L"已匯入群組與設定。",
         L"無法匯入群組與設定。",
         L" - 複本",
         L"將檔案加入群組…",
         L"無法將一或多個檔案加入群組。",
         L"建立備份",
         L"最近使用",
         L"群組",
         L"開啟檔案位置",
     }},
};

std::atomic<int> g_languageIndex{0};  // Which row of kTranslations.

PCWSTR Tr(Text text) {
    return kTranslations[g_languageIndex].texts[(int)text];
}

// Finds the row for the "language" setting. For "auto", uses Windows' display
// language: Chinese in Taiwan, Hong Kong and Macao gets Traditional Chinese,
// other Chinese gets Simplified, and other languages are matched by their
// first part ("pt-PT" and "pt-BR" both get "pt"). English if nothing matches.
int FindLanguage(PCWSTR setting) {
    std::wstring wanted = setting ? setting : L"auto";
    if (wanted.empty() || wanted == L"auto") {
        WCHAR name[LOCALE_NAME_MAX_LENGTH] = L"";
        if (!LCIDToLocaleName(MAKELCID(GetUserDefaultUILanguage(), SORT_DEFAULT), name,
                              LOCALE_NAME_MAX_LENGTH, 0)) {
            return 0;
        }
        wanted = name;
        if (_wcsnicmp(name, L"zh", 2) == 0) {
            bool traditional = wcsstr(name, L"Hant") || wcsstr(name, L"TW") ||
                               wcsstr(name, L"HK") || wcsstr(name, L"MO");
            wanted = traditional ? L"zh-TW" : L"zh-CN";
        } else {
            wanted = wanted.substr(0, wanted.find(L'-'));
        }
    }
    for (int i = 0; i < (int)ARRAYSIZE(kTranslations); i++) {
        if (_wcsicmp(kTranslations[i].language, wanted.c_str()) == 0) {
            return i;
        }
    }
    return 0;
}

// ---- 1. Settings ------------------------------------------------------------

enum class GroupTrigger { Hover, Shift, Always };

struct {
    GroupTrigger trigger;
    int hoverDelayMs;
    bool openWithSingleClick;
    bool openWithHover;
    int openHoverDelayMs;
    bool openAnyFolder;
    bool blurredPopup;
    int popupOpacity;  // 0 to 100.
    bool animatePopup;
    int openMilliseconds;   // How long the popup takes to open (closing
                            // takes three quarters of this).
    int maxIconRows;        // Rows shown before scrolling, with icons...
    int maxListRows;        // ...and in the list view.
    int desktopIconSize;    // Group icon on the desktop: 0 = small, 1 = medium, 2 = large.
    bool searchHotkeyValid = false;  // A global search hotkey was configured.
    UINT searchHotkeyMods = 0;
    UINT searchHotkeyVk = 0;
} g_settings;

// Whether each group's data is kept in its desktop.ini (true) or in
// Windhawk's storage (false). See section 5. "atomic" because the group
// watcher thread reads it too.
std::atomic<bool> g_dataInFolder{false};

// Whether groups are registered as per-user namespace entries so Explorer,
// other apps and their file dialogs see them. Default on (the reported bug was
// that other apps' file dialogs did not see the groups); can be turned off to
// keep the registry untouched.
std::atomic<bool> g_fileDialogsIntegration{true};

// Parses a hotkey description such as "Ctrl+Alt+Space". Modifiers are Ctrl,
// Alt, Shift and Win; the key can be A-Z, 0-9, F1-F24 or a common key name
// (Space, Enter, Tab, Esc, arrows, ...).
bool ParseHotkeyText(const std::wstring& text, UINT* modsOut, UINT* vkOut) {
    auto trim = [](const std::wstring& value) {
        size_t first = value.find_first_not_of(L" \t\r\n");
        if (first == std::wstring::npos) {
            return std::wstring();
        }
        size_t last = value.find_last_not_of(L" \t\r\n");
        return value.substr(first, last - first + 1);
    };
    std::wstring trimmed = trim(text);
    if (trimmed.empty()) {
        return false;
    }
    UINT mods = 0, vk = 0;
    bool haveKey = false;
    for (size_t start = 0; start <= trimmed.size();) {
        size_t end = trimmed.find(L'+', start);
        if (end == std::wstring::npos) {
            end = trimmed.size();
        }
        std::wstring token = trim(trimmed.substr(start, end - start));
        if (token.empty()) {
            return false;
        }
        CharLowerBuffW(token.data(), (DWORD)token.size());
        if (token == L"ctrl" || token == L"control") {
            mods |= MOD_CONTROL;
        } else if (token == L"alt") {
            mods |= MOD_ALT;
        } else if (token == L"shift") {
            mods |= MOD_SHIFT;
        } else if (token == L"win" || token == L"windows") {
            mods |= MOD_WIN;
        } else {
            if (haveKey) {
                return false;
            }
            if (token.size() == 1) {
                WCHAR ch = (WCHAR)towupper(token[0]);
                if ((ch >= L'A' && ch <= L'Z') || (ch >= L'0' && ch <= L'9')) {
                    vk = (UINT)ch;
                    haveKey = true;
                } else {
                    return false;
                }
            } else if (token[0] == L'f' && token.size() >= 2 &&
                       token.find_first_not_of(L"0123456789", 1) == std::wstring::npos) {
                int number = _wtoi(token.c_str() + 1);
                if (number < 1 || number > 24) {
                    return false;
                }
                vk = VK_F1 + (UINT)(number - 1);
                haveKey = true;
            } else {
                static const struct { PCWSTR name; UINT vk; } kKeys[] = {
                    {L"space", VK_SPACE}, {L"enter", VK_RETURN}, {L"return", VK_RETURN},
                    {L"tab", VK_TAB}, {L"esc", VK_ESCAPE}, {L"escape", VK_ESCAPE},
                    {L"backspace", VK_BACK}, {L"back", VK_BACK}, {L"delete", VK_DELETE},
                    {L"del", VK_DELETE}, {L"insert", VK_INSERT}, {L"ins", VK_INSERT},
                    {L"home", VK_HOME}, {L"end", VK_END}, {L"pgup", VK_PRIOR},
                    {L"pageup", VK_PRIOR}, {L"pgdn", VK_NEXT}, {L"pagedown", VK_NEXT},
                    {L"up", VK_UP}, {L"down", VK_DOWN}, {L"left", VK_LEFT},
                    {L"right", VK_RIGHT}, {L"pause", VK_PAUSE},
                };
                bool matched = false;
                for (const auto& key : kKeys) {
                    if (token == key.name) {
                        vk = key.vk;
                        matched = true;
                        break;
                    }
                }
                if (!matched) {
                    return false;
                }
                haveKey = true;
            }
        }
        if (end == trimmed.size()) {
            break;
        }
        start = end + 1;
    }
    if (!haveKey) {
        return false;
    }
    // Plain letters/numbers would get in the way of normal typing.
    if (mods == 0 && !(vk >= VK_F1 && vk <= VK_F24)) {
        return false;
    }
    *modsOut = mods;
    *vkOut = vk;
    return true;
}

void LoadSettings() {
    // StringSetting frees each text setting when it goes out of scope.
    {
        auto trigger = WindhawkUtils::StringSetting::make(L"groupTrigger");
        if (wcscmp(trigger.get(), L"shift") == 0) {
            g_settings.trigger = GroupTrigger::Shift;
        } else if (wcscmp(trigger.get(), L"always") == 0) {
            g_settings.trigger = GroupTrigger::Always;
        } else {
            g_settings.trigger = GroupTrigger::Hover;
        }
    }

    g_settings.hoverDelayMs = Wh_GetIntSetting(L"hoverDelay");
    if (g_settings.hoverDelayMs < 0) {
        g_settings.hoverDelayMs = 0;
    }

    // Booleans come back from Windhawk as 0 or 1.
    // With "hover", a single click opens groups too.
    {
        auto openWith = WindhawkUtils::StringSetting::make(L"openWith");
        g_settings.openWithSingleClick = wcscmp(openWith.get(), L"double") != 0;
        g_settings.openWithHover = wcscmp(openWith.get(), L"hover") == 0;
    }
    g_settings.openHoverDelayMs = std::max(50, Wh_GetIntSetting(L"openHoverDelay"));
    g_settings.openAnyFolder = Wh_GetIntSetting(L"openAnyFolder") != 0;

    g_settings.blurredPopup = Wh_GetIntSetting(L"blurredPopup") != 0;
    g_settings.popupOpacity = std::clamp(Wh_GetIntSetting(L"popupOpacity"), 0, 100);
    g_settings.openMilliseconds = std::clamp(Wh_GetIntSetting(L"animationDuration"), 50, 2000);
    g_settings.maxIconRows = std::clamp(Wh_GetIntSetting(L"maxIconRows"), 1, 30);
    g_settings.maxListRows = std::clamp(Wh_GetIntSetting(L"maxListRows"), 1, 60);

    {
        auto desktopIconSize = WindhawkUtils::StringSetting::make(L"desktopIconSize");
        if (wcscmp(desktopIconSize.get(), L"small") == 0) {
            g_settings.desktopIconSize = 0;
        } else if (wcscmp(desktopIconSize.get(), L"medium") == 0) {
            g_settings.desktopIconSize = 1;
        } else {
            g_settings.desktopIconSize = 2;  // Large: fills the standard icon cell.
        }
    }

    {
        auto language = WindhawkUtils::StringSetting::make(L"language");
        g_languageIndex = FindLanguage(language.get());
    }
    g_settings.animatePopup = Wh_GetIntSetting(L"animatePopup") != 0;
    g_dataInFolder = Wh_GetIntSetting(L"groupDataInFolder") != 0;
    g_fileDialogsIntegration = Wh_GetIntSetting(L"fileDialogsIntegration") != 0;

    {
        auto hotkey = WindhawkUtils::StringSetting::make(L"searchHotkey");
        std::wstring text = hotkey.get() ? hotkey.get() : L"";
        g_settings.searchHotkeyValid = false;
        g_settings.searchHotkeyMods = 0;
        g_settings.searchHotkeyVk = 0;
        if (text.find_first_not_of(L" \t\r\n") != std::wstring::npos) {
            UINT mods = 0, vk = 0;
            if (ParseHotkeyText(text, &mods, &vk)) {
                g_settings.searchHotkeyValid = true;
                g_settings.searchHotkeyMods = mods;
                g_settings.searchHotkeyVk = vk;
            } else {
                Wh_Log(L"Invalid global search hotkey \"%s\"", text.c_str());
            }
        }
    }
}

// ---- 2. Finding the desktop icon list ---------------------------------------
//
// The desktop is made of nested windows:
//
//   Progman (or sometimes a "WorkerW" window)   <- the desktop itself
//     └─ SHELLDLL_DefView                       <- Explorer's folder view
//          └─ SysListView32                     <- the list of icons

// Once found, these are remembered here. "atomic" makes it safe to set them on
// one thread (the worker) and read them on another (the desktop's).
std::atomic<HWND> g_desktopList{nullptr};
std::atomic<HWND> g_desktopDefView{nullptr};
std::atomic<HWND> g_desktopHost{nullptr};  // DefView's top-level parent (Progman/WorkerW).

// The search can end three ways: found it, "not yet" (try again shortly), or
// "never" (this explorer.exe doesn't own the desktop, so stop looking).
enum class SearchResult { Found, NotYet, NotThisProcess };

// When `explain` is true, the function writes to the log why it couldn't
// find the list. Messages like these are the main way to debug a mod.
SearchResult FindDesktopListView(HWND* listOut, bool explain) {
    // GetShellWindow() returns the main desktop window (Progman).
    HWND shellWindow = GetShellWindow();
    if (!shellWindow) {
        if (explain) Wh_Log(L"Step 1 failed: the desktop window doesn't exist yet");
        return SearchResult::NotYet;
    }

    // Windhawk loads this mod into every explorer.exe. Only one of them owns
    // the desktop, so the others can stop here.
    DWORD ownerProcessId = 0;
    GetWindowThreadProcessId(shellWindow, &ownerProcessId);
    if (ownerProcessId != GetCurrentProcessId()) {
        Wh_Log(L"The desktop belongs to explorer.exe process %u, not this one. "
               L"Nothing to do here.", (unsigned)ownerProcessId);
        return SearchResult::NotThisProcess;
    }

    HWND defView = FindWindowExW(shellWindow, nullptr, L"SHELLDLL_DefView", nullptr);

    if (!defView) {
        // Windows sometimes moves the icons into a "WorkerW" window (for
        // example after Win+Tab or with a wallpaper slideshow). Depending on
        // the Windows version, WorkerW is either a top-level window or a
        // child of Progman, so check both places.
        HWND parents[] = {nullptr, shellWindow};
        for (HWND parent : parents) {
            HWND workerW = nullptr;
            while (!defView &&
                   (workerW = FindWindowExW(parent, workerW, L"WorkerW", nullptr))) {
                defView = FindWindowExW(workerW, nullptr, L"SHELLDLL_DefView", nullptr);
            }
            if (defView) {
                break;
            }
        }
    }

    if (!defView) {
        if (explain) Wh_Log(L"Step 2 failed: found the desktop window but not "
                            L"SHELLDLL_DefView inside it");
        return SearchResult::NotYet;
    }

    HWND list = FindWindowExW(defView, nullptr, L"SysListView32", nullptr);
    if (!list) {
        if (explain) Wh_Log(L"Step 3 failed: found SHELLDLL_DefView but not "
                            L"SysListView32 inside it");
        return SearchResult::NotYet;
    }

    *listOut = list;
    return SearchResult::Found;
}

// ---- 3. Reading the icons ---------------------------------------------------
//
// Windows controls are driven by "messages". To ask the list how many icons
// it has, we send it LVM_GETITEMCOUNT; to get an icon's name, LVM_GETITEMTEXTW.
// We use SendMessageTimeoutW so that if Explorer is busy, we give up after a
// second instead of freezing.

bool SendToList(HWND list, UINT message, WPARAM wParam, LPARAM lParam,
                LRESULT* result = nullptr) {
    DWORD_PTR value = 0;
    if (!SendMessageTimeoutW(list, message, wParam, lParam,
                             SMTO_ABORTIFHUNG, 1000, &value)) {
        return false;
    }
    if (result) {
        *result = (LRESULT)value;
    }
    return true;
}

std::wstring GetIconName(HWND list, int index) {
    WCHAR name[MAX_PATH] = L"";

    LVITEMW item = {};
    item.iSubItem = 0;
    item.pszText = name;
    item.cchTextMax = ARRAYSIZE(name);
    SendToList(list, LVM_GETITEMTEXTW, index, (LPARAM)&item);

    return name;
}

// Returns the numbers of all currently selected icons. When you drag, the
// selected icons are the ones being dragged.
std::vector<int> GetSelectedIcons(HWND list) {
    std::vector<int> selected;
    LRESULT index = -1;
    while (SendToList(list, LVM_GETNEXTITEM, (WPARAM)index, LVNI_SELECTED, &index) &&
           index != -1) {
        selected.push_back((int)index);
    }
    return selected;
}

// Returns the number of the icon under the mouse pointer, or -1 if the
// pointer is over empty desktop.
int GetIconUnderCursor(HWND list) {
    LVHITTESTINFO hit = {};
    GetCursorPos(&hit.pt);           // Screen coordinates...
    ScreenToClient(list, &hit.pt);   // ...converted to the list's own.

    LRESULT index = -1;
    SendToList(list, LVM_HITTEST, 0, (LPARAM)&hit, &index);
    if (index >= 0 && (hit.flags & LVHT_ONITEM)) {
        return (int)index;
    }
    return -1;
}

void LogDesktopIcons(HWND list) {
    LRESULT count = 0;
    if (SendToList(list, LVM_GETITEMCOUNT, 0, 0, &count)) {
        Wh_Log(L"Found the desktop (%d icons)", (int)count);
    } else {
        Wh_Log(L"The desktop didn't respond");
    }
}

// ---- 4. Desktop icons as files ----------------------------------------------
//
// The icon list only knows each icon's label, like "Car Mechanic Simulator
// 2021". To move things we need the real file behind each icon, like
// "C:\Users\Mark\Desktop\Car Mechanic Simulator 2021.lnk".
//
// Explorer offers an official way to ask: the desktop's "folder view"
// (IFolderView). We reach it through IShellWindows, which lists every Explorer
// window, including the desktop.
//
// Objects like these are "COM objects". You use them through pointers, and
// must "Release" each one when finished. ComPtr does the releasing for us.

struct DesktopItem {
    std::wstring name;        // The label under the icon.
    std::wstring path;        // Full path on disk. Empty for Recycle Bin, This PC, etc.
    bool isDirectory = false; // True for folders (including groups).
};

ComPtr<IFolderView> GetDesktopFolderView() {
    ComPtr<IShellWindows> shellWindows;
    if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL,
                                IID_PPV_ARGS(&shellWindows)))) {
        return nullptr;
    }

    // Ask for "the window showing the desktop".
    VARIANT location = {};
    location.vt = VT_I4;
    location.lVal = CSIDL_DESKTOP;
    VARIANT empty = {};
    empty.vt = VT_EMPTY;
    long windowHandle = 0;
    ComPtr<IDispatch> desktopWindow;
    if (shellWindows->FindWindowSW(&location, &empty, SWC_DESKTOP, &windowHandle,
                                   SWFO_NEEDDISPATCH, &desktopWindow) != S_OK ||
        !desktopWindow) {
        return nullptr;
    }

    // Window -> browser -> current view -> folder view.
    ComPtr<IServiceProvider> serviceProvider;
    ComPtr<IShellBrowser> browser;
    ComPtr<IShellView> view;
    ComPtr<IFolderView> folderView;
    if (FAILED(desktopWindow.As(&serviceProvider)) ||
        FAILED(serviceProvider->QueryService(SID_STopLevelBrowser,
                                             IID_PPV_ARGS(&browser))) ||
        FAILED(browser->QueryActiveShellView(&view)) ||
        FAILED(view.As(&folderView))) {
        return nullptr;
    }
    return folderView;
}

// Reads one item of the folder view: its label, and if it's a real file or
// folder, its path.
bool ReadFolderViewItem(IFolderView* folderView, int index, DesktopItem* out) {
    ComPtr<IShellFolder> folder;
    if (FAILED(folderView->GetFolder(IID_PPV_ARGS(&folder)))) {
        return false;
    }

    // An "item ID" is how Explorer identifies an item, file or not.
    PITEMID_CHILD itemId = nullptr;
    if (FAILED(folderView->Item(index, &itemId))) {
        return false;
    }

    WCHAR buffer[MAX_PATH] = L"";
    STRRET text;

    if (SUCCEEDED(folder->GetDisplayNameOf(itemId, SHGDN_INFOLDER, &text))) {
        StrRetToBufW(&text, itemId, buffer, ARRAYSIZE(buffer));
    }
    out->name = buffer;

    // Is it a real file or folder on disk?
    PCUITEMID_CHILD items[] = {itemId};
    SFGAOF attributes = SFGAO_FILESYSTEM;
    folder->GetAttributesOf(1, items, &attributes);

    out->path.clear();
    out->isDirectory = false;
    if ((attributes & SFGAO_FILESYSTEM) &&
        SUCCEEDED(folder->GetDisplayNameOf(itemId, SHGDN_FORPARSING, &text))) {
        StrRetToBufW(&text, itemId, buffer, ARRAYSIZE(buffer));
        out->path = buffer;

        DWORD fileAttributes = GetFileAttributesW(buffer);
        out->isDirectory = fileAttributes != INVALID_FILE_ATTRIBUTES &&
                           (fileAttributes & FILE_ATTRIBUTE_DIRECTORY);
    }

    CoTaskMemFree(itemId);
    return true;
}

// Finds the file behind icon number `index` in the icon list.
//
// Usually icon N in the list is item N in the folder view, but we double-check
// by comparing labels. If they don't match, we search by label instead. Safety
// checks like this matter: moving the wrong file would be a real problem.
bool GetDesktopItem(IFolderView* folderView, HWND list, int index,
                    DesktopItem* out) {
    std::wstring label = GetIconName(list, index);

    if (ReadFolderViewItem(folderView, index, out) && out->name == label) {
        return true;
    }

    int count = 0;
    folderView->ItemCount(SVGIO_ALLVIEW, &count);
    for (int i = 0; i < count; i++) {
        if (ReadFolderViewItem(folderView, i, out) && out->name == label) {
            Wh_Log(L"(Found \"%s\" by its label instead of its position)",
                   label.c_str());
            return true;
        }
    }

    Wh_Log(L"Couldn't find the file behind \"%s\"", label.c_str());
    return false;
}

// Something can only go into a group if it's a real file that isn't a folder.
bool CanBeGrouped(const DesktopItem& item) {
    return !item.path.empty() && !item.isDirectory;
}

// --- Placing icons -----------------------------------------------------------
//
// Windows puts new desktop items in the next free spot. We'd rather a new
// group appear where you dropped, and a removed group's last app appear
// where the group was.
//
// The folder view can tell us where an item is (GetItemPosition) and move it
// (SelectAndPositionItems). But a new item only shows up in the view a moment
// after its file appears, so we keep a short to-do list, "put this item here
// once it shows up", and check it every 50 ms (for up to 3 seconds) using a
// timer on the desktop window.
//
// The folder view belongs to the desktop's thread, so this all runs there.
// The group watcher thread asks for it by sending the desktop window our own
// messages. Those message numbers come from RegisterWindowMessageW, which
// hands out numbers no other program uses. (Fixed numbers like WM_APP + 1
// are only safe in our own windows; the desktop window is Explorer's, and
// Explorer may already use them.)

UINT g_msgGetItemPosition = 0;  // lParam: std::shared_ptr<PositionRequest>*
UINT g_msgPlaceItem = 0;        // lParam: Placement*
UINT g_msgStopPlacing = 0;      // Clears the to-do list (when the mod stops).
UINT g_msgSyncTiles = 0;        // Brings the desktop's group tiles up to date.
UINT g_msgStopTiles = 0;        // Destroys the group tiles (when the mod stops).
UINT g_msgCreateGroup = 0;      // Makes a new, empty group (desktop "Create" menu).
constexpr UINT_PTR kPlacementTimer = 0x5DB7;  // Our own timer ID, different from
                                              // the original mod's and DefView's.

void RegisterPlacementMessages() {
    g_msgGetItemPosition = RegisterWindowMessageW(L"DesktopAppGroupsPlus_GetItemPosition");
    g_msgPlaceItem = RegisterWindowMessageW(L"DesktopAppGroupsPlus_PlaceItem");
    g_msgStopPlacing = RegisterWindowMessageW(L"DesktopAppGroupsPlus_StopPlacing");
    g_msgSyncTiles = RegisterWindowMessageW(L"DesktopAppGroupsPlus_SyncTiles");
    g_msgStopTiles = RegisterWindowMessageW(L"DesktopAppGroupsPlus_StopTiles");
    g_msgCreateGroup = RegisterWindowMessageW(L"DesktopAppGroupsPlus_CreateGroup");
}

struct Placement {
    std::wstring path;
    POINT position;
    ULONGLONG giveUpTime;
};
std::vector<Placement> g_placements;  // Only used on the desktop's thread.

// Finds an item in the desktop's folder view by its path. Returns its number,
// or -1.
int FindViewItem(IFolderView* folderView, const std::wstring& path) {
    int count = 0;
    folderView->ItemCount(SVGIO_ALLVIEW, &count);
    for (int i = 0; i < count; i++) {
        DesktopItem item;
        if (ReadFolderViewItem(folderView, i, &item) &&
            _wcsicmp(item.path.c_str(), path.c_str()) == 0) {
            return i;
        }
    }
    return -1;
}

// Where is this item on the desktop? (Desktop's thread only.)
bool GetViewItemPosition(const std::wstring& path, POINT* position) {
    ComPtr<IFolderView> folderView = GetDesktopFolderView();
    int index = folderView ? FindViewItem(folderView.Get(), path) : -1;
    PITEMID_CHILD itemId = nullptr;
    if (index < 0 || FAILED(folderView->Item(index, &itemId))) {
        return false;
    }
    HRESULT result = folderView->GetItemPosition(itemId, position);
    CoTaskMemFree(itemId);
    return SUCCEEDED(result);
}

// Moves an item to a position, if it's in the view yet. (Desktop's thread.)
bool PlaceViewItem(const std::wstring& path, POINT position) {
    ComPtr<IFolderView> folderView = GetDesktopFolderView();
    int index = folderView ? FindViewItem(folderView.Get(), path) : -1;
    PITEMID_CHILD itemId = nullptr;
    if (index < 0 || FAILED(folderView->Item(index, &itemId))) {
        return false;
    }
    PCUITEMID_CHILD items[] = {itemId};
    HRESULT result = folderView->SelectAndPositionItems(1, items, &position, SVSI_POSITIONITEM);
    CoTaskMemFree(itemId);
    return SUCCEEDED(result);
}

// Adds to the to-do list. (Desktop's thread; `desktopWindow` is DefView.)
void QueuePlacement(HWND desktopWindow, const std::wstring& path, POINT position) {
    if (g_stopping || !desktopWindow || !g_desktopDefView) {
        return;  // The mod is unloading: don't arm timers again.
    }
    g_placements.push_back({path, position, GetTickCount64() + 3000});
    SetTimer(desktopWindow, kPlacementTimer, 50, nullptr);
}

// Called by the timer: places whatever has shown up, drops anything that's
// taken too long, and stops the timer once the list is empty.
void ProcessPlacements(HWND desktopWindow) {
    ULONGLONG now = GetTickCount64();
    for (size_t i = 0; i < g_placements.size();) {
        if (PlaceViewItem(g_placements[i].path, g_placements[i].position) ||
            now > g_placements[i].giveUpTime) {
            g_placements.erase(g_placements.begin() + i);
        } else {
            i++;
        }
    }
    if (g_placements.empty()) {
        KillTimer(desktopWindow, kPlacementTimer);
    }
}

// For other threads (the group watcher): the same, by asking the desktop's
// thread with a message.
//
// Careful: a message must never point at data the sender might throw away
// before the message is handled. SendMessageTimeoutW gives up waiting after
// 2 seconds if the desktop is busy, but the message stays queued, and the
// desktop's thread handles it later. So each request lives on the heap
// (created with "new"), and the desktop's thread frees it when it's done.

// The request and its answer. Both threads keep a reference to it (a
// shared_ptr, which counts its users), and it's freed when the last one lets
// go. So if the asker gives up, the desktop's thread can still answer safely.
struct PositionRequest {
    std::wstring path;
    POINT position = {};
    bool found = false;
};

bool AskDesktopForPosition(const std::wstring& path, POINT* position) {
    HWND desktopWindow = g_desktopDefView;
    if (!desktopWindow) {
        return false;
    }
    auto request = std::make_shared<PositionRequest>();
    request->path = path;
    // The desktop's thread's own reference, which it deletes once it answers.
    auto* message = new std::shared_ptr<PositionRequest>(request);

    DWORD_PTR ignored = 0;
    if (!SendMessageTimeoutW(desktopWindow, g_msgGetItemPosition, 0, (LPARAM)message,
                             SMTO_ABORTIFHUNG, 2000, &ignored)) {
        // Gave up waiting. If the message is handled later, the desktop's
        // thread frees it then. (If it never is, a few bytes are lost, which
        // is harmless.)
        return false;
    }
    *position = request->position;
    return request->found;
}

// No answer is needed here, so the message is posted (queued without
// waiting) instead of sent.
void AskDesktopToPlace(const std::wstring& path, POINT position) {
    HWND desktopWindow = g_desktopDefView;
    if (!desktopWindow) {
        return;
    }
    auto* request = new Placement{path, position, 0};
    if (!PostMessageW(desktopWindow, g_msgPlaceItem, 0, (LPARAM)request)) {
        delete request;  // Not queued, so nobody else will free it.
    }
}

// ---- 5. Groups --------------------------------------------------------------
//
// A group is a folder stored in %LOCALAPPDATA%\DesktopAppGroups\Groups (see
// GetGroupsRootPath) and drawn on the desktop as a tile. Your shortcuts and
// files stay in that ordinary folder, so if you disable or uninstall the mod
// nothing is deleted - but the folder is no longer shown as a desktop icon,
// so copy its contents back to the desktop if you want them there.
//
// Each group also has some data of the mod's own: a marker saying "this
// folder is a group", the order you arranged its apps in, its own settings
// from the gear panel, and which icon it has. Where that's kept depends on
// the "Keep group data inside the group folders" setting:
//
//   - Off (the default): in the mod's storage in Windhawk, on this PC. Each
//     group is recognised by its folder's file ID, a number Windows gives
//     every file and folder, which stays the same when the folder is renamed
//     or moved around the same drive.
//   - On: in the group's hidden "desktop.ini" file (a standard Windows file
//     for folder settings), so the data goes wherever the folder goes.
//
// Either way, desktop.ini holds the line Windows needs to show the group's
// icon. With the setting on, the mod's data is in there too:
//
//   [.ShellClassInfo]
//   IconResource=C:\...\group-icon-123.ico,0   <- the group's icon
//   [DesktopAppGroups]                         <- only with the setting on:
//   IsGroup=1                                  <- "this folder is a group"
//   IconVersion=2                              <- which icon style it has
//   IconFingerprint=123456                     <- which apps the icon shows
//   Order=Notepad.lnk|Paint.lnk                <- your arrangement
//   Tint=255                                   <- the group's own settings
//
// When the setting changes, each group's data is moved over (MoveGroupData).
// If the drive has no file IDs (some network drives), the data stays in
// desktop.ini whatever the setting, since there's nothing else to recognise
// the folder by.

const WCHAR kGroupIniSection[] = L"DesktopAppGroups";

std::wstring ReadGroupIniValue(const std::wstring& folderPath, PCWSTR section,
                               PCWSTR key) {
    std::wstring iniPath = folderPath + L"\\desktop.ini";
    // Big enough for a long list of app names (the saved order).
    std::vector<WCHAR> value(32 * 1024, L'\0');
    GetPrivateProfileStringW(section, key, L"", value.data(), (DWORD)value.size(),
                             iniPath.c_str());
    return value.data();
}

// Extracts the file path from an IconResource/DefaultIcon value such as
// `C:\path\icon.ico,0`, `"C:\path, with comma\icon.ico",0` or
// `C:\Windows\system32\imageres.dll,-3`. A comma in a folder or user name
// must not cut the path short.
std::wstring IconPathFromResourceValue(const std::wstring& resource) {
    size_t start = resource.find_first_not_of(L" \t");
    if (start == std::wstring::npos) {
        return L"";
    }
    size_t end = resource.find_last_not_of(L" \t");
    std::wstring text = resource.substr(start, end - start + 1);
    if (text.size() >= 2 && text.front() == L'"') {
        size_t closing = text.find(L'"', 1);
        if (closing != std::wstring::npos) {
            return text.substr(1, closing - 1);
        }
    }
    size_t comma = text.find_last_of(L',');
    if (comma != std::wstring::npos) {
        std::wstring suffix = text.substr(comma + 1);
        size_t s = suffix.find_first_not_of(L" \t");
        bool numeric = s != std::wstring::npos;
        if (numeric && (suffix[s] == L'-' || suffix[s] == L'+')) {
            s++;
        }
        if (numeric && s < suffix.size()) {
            for (size_t i = s; i < suffix.size() && numeric; i++) {
                if (suffix[i] < L'0' || suffix[i] > L'9') {
                    if (suffix[i] != L' ' && suffix[i] != L'\t') {
                        numeric = false;
                    }
                }
            }
        } else {
            numeric = false;
        }
        if (numeric) {
            text.resize(comma);
        }
    }
    while (!text.empty() && (text.back() == L' ' || text.back() == L'\t')) {
        text.pop_back();
    }
    return text;
}

// Formats a file path and icon index for DefaultIcon / IconResource. Paths
// containing a comma are quoted so the comma isn't taken for the separator.
std::wstring FormatIconResourceValue(const std::wstring& path, int index) {
    std::wstring result = path;
    if (result.find(L',') != std::wstring::npos) {
        result = L"\"" + result + L"\"";
    }
    result += L",";
    result += std::to_wstring(index);
    return result;
}

// Makes sure a group's desktop.ini is stored as Unicode, so app names in any
// alphabet (Japanese, Greek...) survive being saved in it. Windows decides by
// the first two bytes: 0xFF 0xFE (a "byte order mark") means Unicode.
// Otherwise it uses the older one-byte-per-letter format, which garbles
// letters outside your PC's language. So: create the file with the mark, or
// convert an existing old-format file. Returns false without touching the
// file if an existing desktop.ini can't be read safely.
bool EnsureUnicodeGroupIni(const std::wstring& folderPath) {
    std::wstring iniPath = folderPath + L"\\desktop.ini";
    std::vector<char> oldBytes;

    HANDLE file = CreateFileW(iniPath.c_str(), GENERIC_READ,
                              FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                              nullptr, OPEN_EXISTING, 0, nullptr);
    if (file != INVALID_HANDLE_VALUE) {
        LARGE_INTEGER size = {};
        bool readOk = GetFileSizeEx(file, &size) != FALSE;
        if (readOk && (size.QuadPart < 0 || size.QuadPart >= 8 * 1024 * 1024)) {
            Wh_Log(L"desktop.ini is too large to convert safely: \"%s\"", folderPath.c_str());
            readOk = false;
        }
        if (readOk && size.QuadPart > 0) {
            oldBytes.resize((size_t)size.QuadPart);
            DWORD read = 0;
            if (!ReadFile(file, oldBytes.data(), (DWORD)oldBytes.size(), &read, nullptr) ||
                read != oldBytes.size()) {
                Wh_Log(L"Couldn't read desktop.ini for \"%s\" (error %u)", folderPath.c_str(),
                       (unsigned)GetLastError());
                readOk = false;
            }
        }
        CloseHandle(file);
        if (!readOk) {
            return false;
        }
        if (oldBytes.size() >= 2 && (BYTE)oldBytes[0] == 0xFF && (BYTE)oldBytes[1] == 0xFE) {
            return true;  // Already Unicode.
        }
    } else {
        DWORD error = GetLastError();
        if (error != ERROR_FILE_NOT_FOUND && error != ERROR_PATH_NOT_FOUND) {
            Wh_Log(L"Couldn't open desktop.ini for \"%s\" (error %u)", folderPath.c_str(),
                   (unsigned)error);
            return false;
        }
    }

    // Convert the old text (if any) to Unicode, and write it back after the mark.
    std::wstring text;
    if (!oldBytes.empty()) {
        int length = MultiByteToWideChar(CP_ACP, 0, oldBytes.data(), (int)oldBytes.size(),
                                         nullptr, 0);
        if (length <= 0) {
            Wh_Log(L"Couldn't decode desktop.ini for \"%s\"", folderPath.c_str());
            return false;
        }
        text.resize(length);
        MultiByteToWideChar(CP_ACP, 0, oldBytes.data(), (int)oldBytes.size(), text.data(),
                            length);
    }
    text.insert(text.begin(), (WCHAR)0xFEFF);

    SetFileAttributesW(iniPath.c_str(), FILE_ATTRIBUTE_NORMAL);
    file = CreateFileW(iniPath.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                       FILE_ATTRIBUTE_NORMAL, nullptr);
    bool writtenOk = false;
    if (file != INVALID_HANDLE_VALUE) {
        DWORD bytes = (DWORD)(text.size() * sizeof(WCHAR));
        DWORD written = 0;
        writtenOk = WriteFile(file, text.data(), bytes, &written, nullptr) && written == bytes;
        if (!writtenOk) {
            Wh_Log(L"Couldn't write desktop.ini for \"%s\" (error %u)", folderPath.c_str(),
                   (unsigned)GetLastError());
        }
        CloseHandle(file);
    } else {
        Wh_Log(L"Couldn't create desktop.ini for \"%s\" (error %u)", folderPath.c_str(),
               (unsigned)GetLastError());
    }
    SetFileAttributesW(iniPath.c_str(), FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM);
    return writtenOk;
}

// Windows won't let programs overwrite hidden system files, so the hidden
// and system flags come off while we write, and go back on afterwards.
bool WriteGroupIniValue(const std::wstring& folderPath, PCWSTR section,
                        PCWSTR key, PCWSTR value) {
    std::wstring iniPath = folderPath + L"\\desktop.ini";
    if (!EnsureUnicodeGroupIni(folderPath)) {
        return false;
    }
    SetFileAttributesW(iniPath.c_str(), FILE_ATTRIBUTE_NORMAL);
    BOOL ok = WritePrivateProfileStringW(section, key, value, iniPath.c_str());
    WritePrivateProfileStringW(nullptr, nullptr, nullptr, iniPath.c_str());  // Save now.
    SetFileAttributesW(iniPath.c_str(), FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM);
    return ok != FALSE;
}

// Lists the names in a group's [DesktopAppGroups] section (none if it has
// no such section).
std::vector<std::wstring> ReadGroupIniNames(const std::wstring& folderPath) {
    std::wstring iniPath = folderPath + L"\\desktop.ini";
    std::vector<WCHAR> buffer(8 * 1024, L'\0');
    // Asking for a value with no name (nullptr) gives the list of names,
    // each ending with a 0.
    DWORD length = GetPrivateProfileStringW(kGroupIniSection, nullptr, L"", buffer.data(),
                                            (DWORD)buffer.size(), iniPath.c_str());
    std::vector<std::wstring> names;
    for (DWORD start = 0; start < length;) {
        std::wstring name = buffer.data() + start;
        if (name.empty()) {
            break;
        }
        names.push_back(name);
        start += (DWORD)name.size() + 1;
    }
    return names;
}

// --- Group data in Windhawk's storage ----------------------------------------
//
// Each group's data is one stored text value, named "Group-" plus the
// folder's ID, holding "name=value" entries (the same names as in
// desktop.ini), each ending with "*":
//   IsGroup=1*Order=Notepad.lnk|Paint.lnk*Tint=255*
// "*" can't appear in a file name, so it can't appear in a value. (Not line
// breaks: portable Windhawk keeps its storage in an .ini file, which can't
// hold them.) A list of all the IDs is kept as well, in "GroupList", so the
// mod can tidy up after groups deleted while it wasn't running.
//
// Two things can get long: a folder's saved order (it names every item, and
// with "Open other desktop folders" a folder can hold thousands), and the
// list of IDs. Windhawk can't keep a value that long (portable Windhawk only
// reads back up to 32,767 characters), so those are kept separately, split
// into pieces (see WriteLongStoredText). That keeps each group's main value,
// with "IsGroup" and its settings, small.
//
// Windhawk's storage for a mod is shared by everyone who uses the PC, but
// each person has their own desktop and their own groups. So the names of
// these values start with the ID of your Windows account (your "SID", like
// "S-1-5-21-...-1001-"). Each account has exactly one Explorer showing its
// desktop, so that Explorer is the only one writing its values.
//
// Windhawk doesn't promise its storage functions are safe to use from two
// threads at once, and both the desktop's thread and the group watcher need
// group data. So every use of the storage holds g_storageLock, and a copy of
// all group data is kept in memory (g_groupData) for quick reading.

std::mutex g_storageLock;
using GroupValues = std::map<std::wstring, std::wstring>;
std::map<std::wstring, GroupValues> g_groupData;  // Folder ID -> its values.
// The order last saved (in pieces) for each folder, so it's only written
// again when it changes.
std::map<std::wstring, std::wstring> g_savedOrders;

// The start of the names of this account's values (see above). Set once in
// Wh_ModInit. "" if Windows couldn't tell us the account's ID.
std::wstring g_userPrefix;

std::wstring CurrentUserPrefix() {
    std::wstring prefix;
    HANDLE token;
    if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        alignas(TOKEN_USER) BYTE buffer[sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE];
        DWORD size = 0;
        PWSTR sid = nullptr;
        if (GetTokenInformation(token, TokenUser, buffer, sizeof(buffer), &size) &&
            ConvertSidToStringSidW(((TOKEN_USER*)buffer)->User.Sid, &sid)) {
            prefix = std::wstring(sid) + L"-";
            LocalFree(sid);
        }
        CloseHandle(token);
    }
    return prefix;
}

// The full stored name of one of this account's values.
std::wstring UserValueName(const std::wstring& name) {
    return g_userPrefix + name;
}

// Reads a stored text value ("" if there's none). Hold g_storageLock. Long
// text is saved in pieces (see WriteLongStoredText), so values stay well
// under this size.
std::wstring ReadStoredText(const std::wstring& name) {
    std::vector<WCHAR> buffer(64 * 1024, L'\0');
    Wh_GetStringValue(name.c_str(), buffer.data(), buffer.size());
    return buffer.data();
}

// Saves a text value, and checks it reads back the same. Hold g_storageLock.
bool WriteStoredText(const std::wstring& name, const std::wstring& text) {
    if (!Wh_SetStringValue(name.c_str(), text.c_str()) || ReadStoredText(name) != text) {
        Wh_Log(L"Couldn't save \"%s\" in Windhawk's storage", name.c_str());
        return false;
    }
    return true;
}

// --- Recently launched apps (shown by the search window when it's empty) -----
constexpr size_t kMaxRecentApps = 8;
std::mutex g_recentAppsLock;
std::vector<std::wstring> g_recentApps;

void LoadRecentApps() {
    std::wstring text;
    {
        std::lock_guard<std::mutex> lock(g_storageLock);
        text = ReadStoredText(UserValueName(L"RecentApps"));
    }
    std::vector<std::wstring> recent;
    for (size_t start = 0; start < text.size();) {
        size_t end = text.find(L'|', start);
        if (end == std::wstring::npos) {
            end = text.size();
        }
        std::wstring path = text.substr(start, end - start);
        if (!path.empty() && recent.size() < kMaxRecentApps) {
            recent.push_back(path);
        }
        start = end + 1;
    }
    std::lock_guard<std::mutex> lock(g_recentAppsLock);
    g_recentApps = std::move(recent);
}

std::vector<std::wstring> GetRecentApps() {
    std::lock_guard<std::mutex> lock(g_recentAppsLock);
    return g_recentApps;
}

void RecordRecentApp(const std::wstring& path) {
    if (path.empty()) {
        return;
    }
    std::wstring text;
    {
        std::lock_guard<std::mutex> lock(g_recentAppsLock);
        for (auto it = g_recentApps.begin(); it != g_recentApps.end();) {
            if (_wcsicmp(it->c_str(), path.c_str()) == 0) {
                it = g_recentApps.erase(it);
            } else {
                ++it;
            }
        }
        g_recentApps.insert(g_recentApps.begin(), path);
        if (g_recentApps.size() > kMaxRecentApps) {
            g_recentApps.resize(kMaxRecentApps);
        }
        for (size_t i = 0; i < g_recentApps.size(); i++) {
            if (i) {
                text.push_back(L'|');
            }
            text += g_recentApps[i];
        }
    }
    std::lock_guard<std::mutex> lock(g_storageLock);
    WriteStoredText(UserValueName(L"RecentApps"), text);
}

// --- Long text, in pieces ---
//
// Long text is split into pieces of at most 30,000 characters, saved as
// "<name>-<generation>-0", "<name>-<generation>-1" and so on. "<name>-Pieces"
// says which generation is current (0 or 1) and how many pieces it has, as
// generation x 1,000,000 + count. A save writes the *other* generation's
// pieces first, then switches "-Pieces" over in a single write, and only
// then deletes the old pieces. So if Explorer stops halfway through, the old
// text is still whole. Each piece is wrapped in "*" characters, so portable
// Windhawk's .ini file can't trim spaces off its ends.

constexpr size_t kPieceLength = 30000;
constexpr int kGenerationStep = 1000000;

// Reads long text. Sets `found` to whether it was ever saved. Hold
// g_storageLock.
std::wstring ReadLongStoredText(const std::wstring& name, bool* found = nullptr) {
    int pieces = Wh_GetIntValue((name + L"-Pieces").c_str(), -1);
    if (found) {
        *found = pieces >= 0;
    }
    if (pieces <= 0) {
        return L"";
    }
    int generation = pieces / kGenerationStep, count = pieces % kGenerationStep;
    std::wstring text;
    for (int i = 0; i < count; i++) {
        std::wstring piece = ReadStoredText(name + L"-" + std::to_wstring(generation) + L"-" +
                                            std::to_wstring(i));
        if (piece.size() < 2 || piece.front() != L'*' || piece.back() != L'*') {
            Wh_Log(L"A piece of \"%s\" is missing", name.c_str());
            return L"";
        }
        text += piece.substr(1, piece.size() - 2);
    }
    return text;
}

void DeletePieces(const std::wstring& name, int generation, int count) {
    for (int i = 0; i < count; i++) {
        Wh_DeleteValue(
            (name + L"-" + std::to_wstring(generation) + L"-" + std::to_wstring(i)).c_str());
    }
}

// Saves long text (see above). If it fails, the old text is kept. Hold
// g_storageLock.
bool WriteLongStoredText(const std::wstring& name, const std::wstring& text) {
    int old = std::max(0, Wh_GetIntValue((name + L"-Pieces").c_str(), 0));
    int oldGeneration = old / kGenerationStep, oldCount = old % kGenerationStep;
    int generation = 1 - oldGeneration;
    int count = (int)((text.size() + kPieceLength - 1) / kPieceLength);

    for (int i = 0; i < count; i++) {
        std::wstring piece = L"*" + text.substr(i * kPieceLength, kPieceLength) + L"*";
        if (!WriteStoredText(name + L"-" + std::to_wstring(generation) + L"-" +
                                 std::to_wstring(i),
                             piece)) {
            DeletePieces(name, generation, i + 1);
            return false;
        }
    }
    int pieces = generation * kGenerationStep + count;
    if (!Wh_SetIntValue((name + L"-Pieces").c_str(), pieces) ||
        Wh_GetIntValue((name + L"-Pieces").c_str(), -1) != pieces) {
        Wh_Log(L"Couldn't save \"%s\" in Windhawk's storage", name.c_str());
        DeletePieces(name, generation, count);
        return false;
    }
    DeletePieces(name, oldGeneration, oldCount);
    return true;
}

void DeleteLongStoredText(const std::wstring& name) {
    int old = Wh_GetIntValue((name + L"-Pieces").c_str(), -1);
    if (old < 0) {
        return;
    }
    DeletePieces(name, old / kGenerationStep, old % kGenerationStep);
    Wh_DeleteValue((name + L"-Pieces").c_str());
}

// For single values of this account's (UnfinishedGroup), without holding
// the lock.
std::wstring LoadStoredText(PCWSTR name) {
    std::lock_guard<std::mutex> lock(g_storageLock);
    return ReadStoredText(UserValueName(name));
}

void StoreText(PCWSTR name, PCWSTR text) {
    std::lock_guard<std::mutex> lock(g_storageLock);
    WriteStoredText(UserValueName(name), text);
}

void DeleteStoredValue(PCWSTR name) {
    std::lock_guard<std::mutex> lock(g_storageLock);
    Wh_DeleteValue(UserValueName(name).c_str());
}

// A file or folder's ID, as text: "V", its drive's serial number (16
// hexadecimal digits), "F", and its file ID (32 hexadecimal digits). "" if
// Windows can't tell us (for example, the drive doesn't have file IDs).
std::wstring FileIdText(HANDLE file) {
    FILE_ID_INFO info = {};
    if (!GetFileInformationByHandleEx(file, FileIdInfo, &info, sizeof(info))) {
        return L"";
    }
    bool allZero = true;
    for (BYTE b : info.FileId.Identifier) {
        allZero = allZero && b == 0;
    }
    if (allZero) {
        return L"";  // Some drives answer, but with no real ID.
    }
    const WCHAR digits[] = L"0123456789ABCDEF";
    auto hex = [&](const BYTE* bytes, size_t count) {
        std::wstring text;
        for (size_t i = 0; i < count; i++) {
            text += digits[bytes[i] >> 4];
            text += digits[bytes[i] & 15];
        }
        return text;
    };
    return L"V" + hex((const BYTE*)&info.VolumeSerialNumber, sizeof(info.VolumeSerialNumber)) +
           L"F" + hex(info.FileId.Identifier, sizeof(info.FileId.Identifier));
}

// Opens a folder just to read its information. FILE_FLAG_BACKUP_SEMANTICS
// is what allows opening folders (not just files).
HANDLE OpenForInfo(const std::wstring& path) {
    return CreateFileW(path.c_str(), FILE_READ_ATTRIBUTES,
                       FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                       OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, nullptr);
}

std::wstring GroupIdOf(const std::wstring& folderPath) {
    HANDLE folder = OpenForInfo(folderPath);
    if (folder == INVALID_HANDLE_VALUE) {
        return L"";
    }
    std::wstring id = FileIdText(folder);
    CloseHandle(folder);
    return id;
}

// Turns a stored group back into its values.
GroupValues ParseStoredGroup(const std::wstring& text) {
    GroupValues values;
    for (size_t start = 0; start < text.size();) {
        // Entries end with "*". (Line breaks are accepted too, from test
        // versions of the mod.)
        size_t end = text.find_first_of(L"*\n", start);
        if (end == std::wstring::npos) {
            end = text.size();
        }
        std::wstring entry = text.substr(start, end - start);
        start = end + 1;
        size_t equals = entry.find(L'=');
        if (equals != std::wstring::npos && equals > 0) {
            values[entry.substr(0, equals)] = entry.substr(equals + 1);
        }
    }
    return values;
}

// Splits a list of IDs separated by "|".
std::vector<std::wstring> SplitIdList(const std::wstring& list) {
    std::vector<std::wstring> ids;
    for (size_t start = 0; start < list.size();) {
        size_t end = list.find(L'|', start);
        if (end == std::wstring::npos) {
            end = list.size();
        }
        if (end > start) {
            ids.push_back(list.substr(start, end - start));
        }
        start = end + 1;
    }
    return ids;
}

bool SaveGroupIdList();
bool SaveStoredGroup(const std::wstring& id);

// Loads all of this account's stored group data into memory. Called once, at
// startup.
void LoadStoredGroups() {
    std::lock_guard<std::mutex> lock(g_storageLock);
    g_groupData.clear();
    g_savedOrders.clear();

    // The list of IDs. Earlier versions kept it as one value, "Groups"; it's
    // saved in pieces from now on.
    bool listInPieces = false;
    std::wstring list = ReadLongStoredText(UserValueName(L"GroupList"), &listInPieces);
    if (!listInPieces) {
        list = ReadStoredText(UserValueName(L"Groups"));
    }
    for (const std::wstring& id : SplitIdList(list)) {
        GroupValues values = ParseStoredGroup(ReadStoredText(UserValueName(L"Group-" + id)));
        // The order, kept in pieces. (Earlier versions kept it in the main
        // value, which ParseStoredGroup has already read; it moves to
        // pieces the next time the group is saved.)
        bool orderInPieces = false;
        std::wstring order = ReadLongStoredText(UserValueName(L"Order-" + id), &orderInPieces);
        if (orderInPieces && !order.empty()) {
            values[L"Order"] = order;
            g_savedOrders[id] = order;
        }
        if (!values.empty()) {
            g_groupData[id] = values;
        }
    }
    if (!listInPieces && !g_groupData.empty() && SaveGroupIdList()) {
        Wh_DeleteValue(UserValueName(L"Groups").c_str());
    }

    // Test versions of the mod saved groups without the account's ID in the
    // names. Take those over, under this account's names.
    if (g_userPrefix.empty()) {
        return;
    }
    std::vector<std::wstring> oldIds = SplitIdList(ReadStoredText(L"Groups"));
    if (oldIds.empty()) {
        return;
    }
    bool allSaved = true;
    for (const std::wstring& id : oldIds) {
        GroupValues values = ParseStoredGroup(ReadStoredText(L"Group-" + id));
        if (!values.empty() && g_groupData.find(id) == g_groupData.end()) {
            g_groupData[id] = values;
            allSaved = SaveStoredGroup(id) && allSaved;
        }
    }
    if (allSaved && SaveGroupIdList()) {
        for (const std::wstring& id : oldIds) {
            Wh_DeleteValue((L"Group-" + id).c_str());
        }
        Wh_DeleteValue(L"Groups");
        Wh_Log(L"Moved %d group(s) from an earlier test version", (int)oldIds.size());
    }
}

// Saves the list of IDs. Hold g_storageLock.
bool SaveGroupIdList() {
    std::wstring list;
    for (const auto& group : g_groupData) {
        if (!list.empty()) {
            list += L"|";
        }
        list += group.first;
    }
    return WriteLongStoredText(UserValueName(L"GroupList"), list);
}

// Saves one group's data from memory: the order in pieces (only if it
// changed), and everything else in the group's main value. The main value
// is always saved, even if the order couldn't be, so the group never loses
// "IsGroup" or its settings. Hold g_storageLock.
bool SaveStoredGroup(const std::wstring& id) {
    const GroupValues& values = g_groupData[id];
    auto order = values.find(L"Order");
    std::wstring orderText = order != values.end() ? order->second : L"";
    auto saved = g_savedOrders.find(id);
    bool orderSaved = true;
    if (saved == g_savedOrders.end() || saved->second != orderText) {
        std::wstring name = UserValueName(L"Order-" + id);
        if (orderText.empty()) {
            DeleteLongStoredText(name);
            g_savedOrders.erase(id);
        } else if (WriteLongStoredText(name, orderText)) {
            g_savedOrders[id] = orderText;
        } else {
            orderSaved = false;
        }
    }

    std::wstring text;
    for (const auto& value : values) {
        if (value.first != L"Order") {
            text += value.first + L"=" + value.second + L"*";
        }
    }
    return WriteStoredText(UserValueName(L"Group-" + id), text) && orderSaved;
}

// Removes a group's stored values (not its data in memory). Hold
// g_storageLock.
void DeleteStoredGroup(const std::wstring& id) {
    Wh_DeleteValue(UserValueName(L"Group-" + id).c_str());
    DeleteLongStoredText(UserValueName(L"Order-" + id));
    g_savedOrders.erase(id);
}

bool GetStoredGroupValue(const std::wstring& id, PCWSTR name, std::wstring* value) {
    std::lock_guard<std::mutex> lock(g_storageLock);
    auto group = g_groupData.find(id);
    if (group == g_groupData.end()) {
        return false;
    }
    auto entry = group->second.find(name);
    if (entry == group->second.end()) {
        return false;
    }
    *value = entry->second;
    return true;
}

// Sets (or, with nullptr, removes) one value of a group's stored data.
void SetStoredGroupValue(const std::wstring& id, PCWSTR name, PCWSTR value) {
    std::lock_guard<std::mutex> lock(g_storageLock);
    bool isNew = g_groupData.find(id) == g_groupData.end();
    if (value) {
        g_groupData[id][name] = value;
    } else if (isNew) {
        return;
    } else {
        g_groupData[id].erase(name);
        if (g_groupData[id].empty()) {
            g_groupData.erase(id);
            DeleteStoredGroup(id);
            SaveGroupIdList();
            return;
        }
    }
    // (A failed save is logged by WriteStoredText. The value stays in
    // memory, so it still works until Explorer restarts.)
    if (SaveStoredGroup(id) && isNew) {
        SaveGroupIdList();
    }
}

// Removes all of a group's stored data, when the group is removed.
void ForgetStoredGroup(const std::wstring& id) {
    if (id.empty()) {
        return;
    }
    std::lock_guard<std::mutex> lock(g_storageLock);
    if (g_groupData.erase(id)) {
        DeleteStoredGroup(id);
        SaveGroupIdList();
    }
}

// Copies one group's stored values to another group's ID (used when a group
// is duplicated: the copy gets the same settings, app order and tile
// positions as the original). Hold nothing; takes g_storageLock itself.
void CopyStoredGroupData(const std::wstring& fromId, const std::wstring& toId) {
    if (fromId.empty() || toId.empty() || fromId == toId) {
        return;
    }
    std::lock_guard<std::mutex> lock(g_storageLock);
    auto source = g_groupData.find(fromId);
    if (source == g_groupData.end()) {
        return;
    }
    g_groupData[toId] = source->second;
    if (SaveStoredGroup(toId)) {
        SaveGroupIdList();
    }
}

// --- Group data, wherever it's kept ------------------------------------------

// Where a folder's data belongs. A group's follows the "Keep group data
// inside the group folders" setting. Other folders (opened in the popup with
// "Open other desktop folders") only ever use Windhawk's storage, so the mod
// never writes into folders of your own; without a file ID, their settings
// just aren't kept.
enum class DataPlace { Folder, Storage, Nowhere };

DataPlace PlaceForData(const std::wstring& id, bool isGroup) {
    if (!isGroup) {
        return id.empty() ? DataPlace::Nowhere : DataPlace::Storage;
    }
    return (g_dataInFolder || id.empty()) ? DataPlace::Folder : DataPlace::Storage;
}

// Moves a group's data to where the setting says it belongs, if it's in the
// other place. Each value is copied first, and only removed from the old
// place once it's safely saved in the new one.
void MoveGroupData(const std::wstring& folderPath, const std::wstring& id, bool isGroup) {
    if (!isGroup) {
        // Other folders' data lives only in Windhawk's storage; never touch
        // their desktop.ini (it may belong to another mod or app).
        return;
    }
    DataPlace place = PlaceForData(id, isGroup);
    if (place == DataPlace::Nowhere) {
        return;
    }
    if (place == DataPlace::Folder) {
        if (id.empty()) {
            return;
        }
        GroupValues values;
        {
            std::lock_guard<std::mutex> lock(g_storageLock);
            auto group = g_groupData.find(id);
            if (group == g_groupData.end()) {
                return;  // Nothing stored: already in the folder, or not a group.
            }
            values = group->second;
        }
        // Windows' profile/INI APIs read values back in at most 32K characters.
        // Keep longer values (for example the Order of a group with >1500
        // items) in Windhawk's storage instead of truncating them in desktop.ini.
        constexpr size_t kMaxIniValueLength = 30000;
        GroupValues retained;
        for (const auto& value : values) {
            if (value.second.size() >= kMaxIniValueLength) {
                retained[value.first] = value.second;
                continue;
            }
            bool written = WriteGroupIniValue(folderPath, kGroupIniSection,
                                              value.first.c_str(), value.second.c_str());
            std::wstring readBack =
                ReadGroupIniValue(folderPath, kGroupIniSection, value.first.c_str());
            if (!written || readBack != value.second) {
                retained[value.first] = value.second;
            }
        }
        if (retained.size() == values.size()) {
            Wh_Log(L"Couldn't move the data for \"%s\" into its folder", folderPath.c_str());
            return;
        }
        if (retained.empty()) {
            ForgetStoredGroup(id);
            Wh_Log(L"Moved the data for \"%s\" into its desktop.ini", folderPath.c_str());
        } else {
            // Keep only the values that couldn't round-trip through desktop.ini.
            std::lock_guard<std::mutex> lock(g_storageLock);
            g_groupData[id] = retained;
            DeleteStoredGroup(id);
            SaveStoredGroup(id);
            Wh_Log(L"Moved the data for \"%s\" into its desktop.ini (kept %d long value(s) in storage)",
                   folderPath.c_str(), (int)retained.size());
        }
    } else {
        std::vector<std::wstring> names = ReadGroupIniNames(folderPath);
        if (names.empty()) {
            return;  // Nothing in desktop.ini: already in storage, or not a group.
        }
        {
            std::lock_guard<std::mutex> lock(g_storageLock);
            bool isNew = g_groupData.find(id) == g_groupData.end();
            for (const std::wstring& name : names) {
                g_groupData[id][name] = ReadGroupIniValue(folderPath, kGroupIniSection,
                                                          name.c_str());
            }
            if (!SaveStoredGroup(id)) {
                Wh_Log(L"Couldn't save the data for \"%s\" in storage", folderPath.c_str());
                return;
            }
            if (isNew) {
                SaveGroupIdList();
            }
        }
        // Writing "no name" (nullptr) removes the whole section.
        WriteGroupIniValue(folderPath, kGroupIniSection, nullptr, nullptr);
        Wh_Log(L"Moved the data for \"%s\" into Windhawk's storage", folderPath.c_str());
    }
}

std::wstring GetGroupsRootPath();

// True if `folderPath` is a folder directly inside this mod's groups root.
bool IsInGroupsRoot(const std::wstring& folderPath) {
    std::wstring root = GetGroupsRootPath();
    if (root.size() >= 2 && (root.back() == L'\\' || root.back() == L'/')) {
        root.pop_back();
    }
    if (root.empty() || folderPath.size() <= root.size() + 1) {
        return false;
    }
    if (_wcsnicmp(folderPath.c_str(), root.c_str(), root.size()) != 0) {
        return false;
    }
    WCHAR separator = folderPath[root.size()];
    if (separator != L'\\' && separator != L'/') {
        return false;
    }
    return folderPath.find_first_of(L"\\/", root.size() + 1) == std::wstring::npos;
}

// Reads one value of a group's data ("" if it has none). Only folders inside
// the groups root read desktop.ini; for other folders (e.g. groups made by
// the original Desktop App Groups mod, or plain folders) their desktop.ini is
// left untouched and ignored here.
std::wstring ReadGroupValue(const std::wstring& folderPath, PCWSTR name) {
    std::wstring id = GroupIdOf(folderPath);
    std::wstring value;
    if (!id.empty() && GetStoredGroupValue(id, name, &value)) {
        return value;
    }
    if (IsInGroupsRoot(folderPath)) {
        return ReadGroupIniValue(folderPath, kGroupIniSection, name);
    }
    return L"";
}

bool IsGroupFolder(const std::wstring& folderPath) {
    // Only folders that live directly in this mod's groups root are groups.
    // Ordinary desktop folders - including groups made by the original
    // Desktop App Groups mod - are left alone.
    return IsInGroupsRoot(folderPath) && ReadGroupValue(folderPath, L"IsGroup") == L"1";
}

// Sets (or, with nullptr, removes) one value of a group's (or other
// folder's) data, in the place it belongs (see PlaceForData). Any data still
// in the other place is moved first, so it's never split between the two.
void WriteGroupValue(const std::wstring& folderPath, PCWSTR name, PCWSTR value) {
    std::wstring id = GroupIdOf(folderPath);
    bool markingAsGroup = wcscmp(name, L"IsGroup") == 0 && value && wcscmp(value, L"1") == 0;
    bool isGroup = markingAsGroup || IsGroupFolder(folderPath);
    MoveGroupData(folderPath, id, isGroup);
    switch (PlaceForData(id, isGroup)) {
        case DataPlace::Folder: {
            const size_t kMaxIniValueLength = 30000;
            std::wstring expected = value ? value : L"";
            bool fitsInIni = value && expected.size() < kMaxIniValueLength;
            bool written = false;
            if (value) {
                if (fitsInIni) {
                    written = WriteGroupIniValue(folderPath, kGroupIniSection, name, value);
                    if (written) {
                        written = ReadGroupIniValue(folderPath, kGroupIniSection, name) ==
                                  expected;
                    }
                }
            } else {
                written = WriteGroupIniValue(folderPath, kGroupIniSection, name, nullptr);
                if (written) {
                    written = ReadGroupIniValue(folderPath, kGroupIniSection, name).empty();
                }
            }
            // Values too long for a Windows INI value (or ones desktop.ini
            // refuses) stay in Windhawk's storage; ReadGroupValue checks
            // storage first, so they keep working. Remove any stale stored copy
            // once the value has safely been written to desktop.ini.
            if (written) {
                if (!id.empty()) {
                    SetStoredGroupValue(id, name, nullptr);
                }
            } else if (value && !id.empty()) {
                SetStoredGroupValue(id, name, value);
            }
            break;
        }
        case DataPlace::Storage:
            SetStoredGroupValue(id, name, value);
            break;
        case DataPlace::Nowhere:
            break;
    }
}

void MarkAsGroup(const std::wstring& folderPath) {
    WriteGroupValue(folderPath, L"IsGroup", L"1");

    // Windows only reads a folder's desktop.ini (for the icon) if the folder
    // has the "read-only" flag. (For folders this flag doesn't make anything
    // read-only; it just means "has custom settings".)
    DWORD folderAttributes = GetFileAttributesW(folderPath.c_str());
    if (folderAttributes != INVALID_FILE_ATTRIBUTES) {
        SetFileAttributesW(folderPath.c_str(), folderAttributes | FILE_ATTRIBUTE_READONLY);
    }
}

// --- Group settings ----------------------------------------------------------
//
// The settings you change with the gear button in the popup. Each one can be
// set for all groups, or for one group only:
//
//   - The all-groups value is kept in the mod's own storage (Wh_SetIntValue),
//     which Windhawk keeps safe between restarts.
//   - A group's own value is kept with the rest of the group's data (see the
//     start of this section). A group with no value of its own uses the
//     all-groups one.

enum GroupSettingId {
    kSettingColumns,
    kSettingIconSize,
    kSettingShowNames,
    kSettingSort,
    kSettingRemoveWhenOneLeft,
    kSettingTint,
    kSettingView,
    kSettingSpacing,
    kSettingDesktopIcon,
    kSettingTileShape,
    kSettingShowTileLabel,
    kSettingShowAppCount,
    kSettingLockTile,
    kSettingTileRatio,
    kSettingTileFill,
    kSettingTileShadow,
    kSettingSnapToGrid,
    kSettingEdgeSnap,
    kSettingTileStyle,
    kSettingTileCorners,
    kSettingTileIconDensity,
    kSettingTileHoverGlow,
    kSettingTileLabelSize,
    kSettingTileLabelSingleLine,
    kSettingSmartAlign,
    kSettingRaiseOnUse,
    kSettingTileLabelColor,
    kSettingTileIconScale,
    kGroupSettingCount
};

struct GroupSettingInfo {
    PCWSTR key;        // Its name in storage and in desktop.ini.
    int defaultValue;
};

const GroupSettingInfo kGroupSettings[kGroupSettingCount] = {
    {L"Columns", 4},            // Apps per row, 3 to 6.
    {L"IconSize", 48},          // 32, 48 or 64 pixels.
    {L"ShowNames", 1},          // 1 = show app names under the icons.
    {L"Sort", 0},               // 0 = your arrangement, 1 = A to Z.
    {L"RemoveWhenOneLeft", 1},  // 1 = remove a group that's down to one app.
    {L"Tint", -1},              // The group's colour, or -1 for none.
    {L"View", 0},               // 0 = icons in a grid, 1 = a list.
    {L"Spacing", 1},            // 0 = compact, 1 = normal, 2 = roomy.
    {L"DesktopIcon", 2},        // 0 = small, 1 = medium, 2 = large tile on the desktop.
    {L"TileShape", 0},          // 0 = square, 1 = horizontal, 2 = vertical rectangle.
    {L"ShowTileLabel", 1},      // 1 = show the group name under the desktop tile.
    {L"ShowAppCount", 0},       // 0 = off, 1 = badge in the tile's corner, 2 = number in its label.
    {L"LockTile", 0},           // 1 = the desktop tile can't be dragged around.
    {L"TileRatio", 1},          // Rectangles: 0 = 4:3, 1 = 3:2, 2 = 2:1, 3 = 16:9.
    {L"TileFill", 1},           // Background density: 0 = light, 1 = normal, 2 = dense.
    {L"TileShadow", 0},         // 1 = soft shadow under the desktop tile.
    {L"SnapToGrid", 0},         // 1 = dropped tiles snap to the desktop icon grid.
    {L"EdgeSnap", 0},           // 1 = dropped tiles snap to the screen edges.
    {L"TileStyle", 0},          // 0 = frosted glass, 1 = solid colour, 2 = outline only.
    {L"TileCorners", 1},        // 0 = small, 1 = medium, 2 = large, 3 = round corners.
    {L"TileIconDensity", 0},    // 0 = standard icon grid, 1 = denser (more icons).
    {L"TileHoverGlow", 0},      // 1 = accent highlight around the tile under the mouse.
    {L"TileLabelSize", 1},      // 0 = small, 1 = normal, 2 = large label text.
    {L"TileLabelSingleLine", 0},// 1 = keep the tile label on one line with an ellipsis.
    {L"SmartAlign", 0},         // 1 = magnet a dragged tile to other tiles' edges/centres.
    {L"RaiseOnUse", 0},         // 1 = clicking or dragging a tile brings it above the others.
    {L"TileLabelColor", -1},    // Label colour, or -1 for the default white label.
    {L"TileIconScale", 1},      // 0 = small icons in the tile, 1 = normal, 2 = large.
};

// Group colours. A colour is stored as a COLORREF, a number of the form
// 0x00BBGGRR (blue, green, red), which is never negative, so -1 can mean
// "no colour". These are the preset swatches in the settings panel; any
// other colour can be picked with "Custom".
constexpr int kNoTint = -1;
constexpr int kCustomTint = -2;  // Only used for the "Custom" swatch itself.
constexpr int kAccentTint = -3;  // Follow the Windows accent colour.
const COLORREF kTintPresets[] = {
    RGB(209, 52, 56),   // Red
    RGB(247, 99, 12),   // Orange
    RGB(255, 185, 0),   // Yellow
    RGB(16, 137, 62),   // Green
    RGB(0, 153, 188),   // Teal
    RGB(0, 120, 212),   // Blue
    RGB(136, 23, 152),  // Purple
    RGB(227, 0, 140),   // Pink
};

COLORREF SystemAccentColor() {
    DWORD color = 0;
    BOOL opaque = FALSE;
    if (SUCCEEDED(DwmGetColorizationColor(&color, &opaque))) {
        COLORREF accent = RGB((color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF);
        if (accent) {
            return accent;
        }
    }
    return RGB(0, 120, 212);
}

int ResolveTint(int tint) {
    return tint == kAccentTint ? (int)SystemAccentColor() : tint;
}

bool IsPresetTint(int tint) {
    for (COLORREF preset : kTintPresets) {
        if ((int)preset == tint) {
            return true;
        }
    }
    return false;
}

// The all-groups values, kept in memory so they're quick to read from any
// thread. ("atomic" makes it safe for one thread to read while another
// writes.) Like group data, they're stored separately for each Windows
// account (see "Group data in Windhawk's storage" above).
std::atomic<int> g_allGroupsValues[kGroupSettingCount];

void LoadAllGroupsSettings() {
    std::lock_guard<std::mutex> lock(g_storageLock);
    for (int id = 0; id < kGroupSettingCount; id++) {
        // If this account hasn't saved one yet, start from the value saved by
        // an earlier version (which wasn't per account), or the default.
        int earlierValue =
            Wh_GetIntValue(kGroupSettings[id].key, kGroupSettings[id].defaultValue);
        g_allGroupsValues[id] =
            Wh_GetIntValue(UserValueName(kGroupSettings[id].key).c_str(), earlierValue);
    }
}

int GetAllGroupsSetting(GroupSettingId id) {
    return g_allGroupsValues[id];
}

void SetAllGroupsSetting(GroupSettingId id, int value) {
    g_allGroupsValues[id] = value;
    std::lock_guard<std::mutex> lock(g_storageLock);
    Wh_SetIntValue(UserValueName(kGroupSettings[id].key).c_str(), value);
}

// Does this group have its own value for a setting? If so, it's put in `value`.
bool GetGroupOwnSetting(const std::wstring& folderPath, GroupSettingId id, int* value) {
    std::wstring text = ReadGroupValue(folderPath, kGroupSettings[id].key);
    if (text.empty()) {
        return false;
    }
    *value = _wtoi(text.c_str());
    return true;
}

void SetGroupOwnSetting(const std::wstring& folderPath, GroupSettingId id, int value) {
    WriteGroupValue(folderPath, kGroupSettings[id].key, std::to_wstring(value).c_str());
}

void ClearGroupOwnSetting(const std::wstring& folderPath, GroupSettingId id) {
    WriteGroupValue(folderPath, kGroupSettings[id].key, nullptr);  // nullptr: remove it.
}

// The value that applies to a group: its own if it has one, otherwise the
// all-groups value.
int GetGroupSetting(const std::wstring& folderPath, GroupSettingId id) {
    int value;
    if (GetGroupOwnSetting(folderPath, id, &value)) {
        return value;
    }
    return GetAllGroupsSetting(id);
}

// Applies the "Group icon size on the desktop" choice from Windhawk's
// Settings tab to all groups. Runs only when that setting changes (or on the
// first start), so choosing a size for one group in its gear panel is kept
// until another size is picked in the Settings tab. When it does change, any
// group's own DesktopIcon value is cleared so every group follows the new
// choice; the group watcher then redraws the icons.
std::wstring GetDesktopFolderPath();
std::wstring GetGroupsRootPath();
std::vector<std::wstring> FindAllGroups(const std::wstring& groupsRoot);
void RequestGroupCheck(const std::wstring& folderPath);
void RequestTilesSync();
void SaveNewGroupTilePosition(const std::wstring& folderPath, const RECT& oldIconRect);
bool ReadTileCenter(const std::wstring& folderPath, POINT* center);

void ApplyDesktopIconPresetIfChanged() {
    int preset = std::clamp(g_settings.desktopIconSize, 0, 2);
    std::wstring key = UserValueName(L"AppliedDesktopIconPreset");
    int last;
    {
        std::lock_guard<std::mutex> lock(g_storageLock);
        last = Wh_GetIntValue(key.c_str(), -1);
    }
    if (last == preset) {
        return;
    }
    SetAllGroupsSetting(kSettingDesktopIcon, preset);
    std::wstring groupsRoot = GetGroupsRootPath();
    if (!groupsRoot.empty()) {
        for (const std::wstring& group : FindAllGroups(groupsRoot)) {
            std::wstring folderPath = groupsRoot + L"\\" + group;
            int ownValue;
            if (GetGroupOwnSetting(folderPath, kSettingDesktopIcon, &ownValue)) {
                ClearGroupOwnSetting(folderPath, kSettingDesktopIcon);
            }
        }
    }
    {
        std::lock_guard<std::mutex> lock(g_storageLock);
        Wh_SetIntValue(key.c_str(), preset);
    }
    RequestTilesSync();
    Wh_Log(L"Applied desktop icon size %d for all groups", preset);
}

// (CreateGroup is at the end of section 6, because it draws the group's
// icon.)

struct GroupEntry {
    std::wstring name;  // What Explorer shows, e.g. "Notepad" (no ".lnk").
    std::wstring path;  // Full path on disk.
    bool isFolder = false;
    ULONGLONG size = 0;    // In bytes, for files.
    size_t position = 0;   // Its place in the saved order (used for sorting).
    ULONGLONG iconStamp = 0;  // Changes when the app's displayed icon source changes.
};

std::wstring FileNameOf(const std::wstring& path) {
    return path.substr(path.find_last_of(L'\\') + 1);
}

// True for UNC paths and for folders on a remote or disconnected drive:
// asking Windows about files there can block for many seconds (an offline
// mapped drive, for example), so icon stamps skip them.
bool IsRemoteOrOfflinePath(const std::wstring& path) {
    if (path.size() >= 2 && path[0] == L'\\' && path[1] == L'\\') {
        return true;
    }
    if (path.size() >= 2 && path[1] == L':') {
        WCHAR root[4] = {path[0], L':', L'\\', L'\0'};
        UINT type = GetDriveTypeW(root);
        if (type == DRIVE_REMOTE || type == DRIVE_NO_ROOT_DIR || type == DRIVE_UNKNOWN) {
            return true;
        }
    }
    return false;
}

// A cheap stamp of a file's contents/metadata for icon cache invalidation:
// its last write time mixed with its size. 0 if the file can't be read.
ULONGLONG FileWriteStamp(const std::wstring& path) {
    if (IsRemoteOrOfflinePath(path)) {
        return 0;
    }
    WIN32_FILE_ATTRIBUTE_DATA data;
    if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &data)) {
        return 0;
    }
    ULONGLONG write = ((ULONGLONG)data.ftLastWriteTime.dwHighDateTime << 32) |
                      data.ftLastWriteTime.dwLowDateTime;
    ULONGLONG size = ((ULONGLONG)data.nFileSizeHigh << 32) | data.nFileSizeLow;
    return write ^ (size * 0x9E3779B97F4A7C15ULL);
}

ULONGLONG CombineStamp(ULONGLONG seed, ULONGLONG value) {
    return seed ^ (value + 0x9E3779B97F4A7C15ULL + (seed << 6) + (seed >> 2));
}

// A cheap stamp from what FindFirstFile already returned: the entry's own last
// write time and size. It needs no disk access beyond listing the folder.
ULONGLONG CheapEntryStamp(const WIN32_FIND_DATAW& found) {
    ULONGLONG write = ((ULONGLONG)found.ftLastWriteTime.dwHighDateTime << 32) |
                      found.ftLastWriteTime.dwLowDateTime;
    ULONGLONG size = ((ULONGLONG)found.nFileSizeHigh << 32) | found.nFileSizeLow;
    return write ^ (size * 0x9E3779B97F4A7C15ULL);
}

// What determines the icon Explorer shows for a group entry: the file itself,
// plus for shortcuts the target (whose icon an app update can change) and any
// custom icon file. This reads the shortcut and the target's file details, so
// it only runs on the group watcher thread (see the icon stamp cache below).
ULONGLONG ComputeEntryIconStamp(const std::wstring& path, bool isFolder,
                                const WIN32_FIND_DATAW& found) {
    ULONGLONG stamp = CheapEntryStamp(found);
    if (isFolder) {
        return stamp;
    }
    if (path.size() < 4 || _wcsicmp(path.c_str() + path.size() - 4, L".lnk") != 0) {
        return stamp;
    }
    ComPtr<IShellLinkW> link;
    ComPtr<IPersistFile> persist;
    if (SUCCEEDED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER,
                                   IID_PPV_ARGS(&link))) &&
        SUCCEEDED(link.As(&persist)) &&
        SUCCEEDED(persist->Load(path.c_str(), STGM_READ))) {
        WCHAR target[MAX_PATH] = L"";
        if (SUCCEEDED(link->GetPath(target, ARRAYSIZE(target), nullptr, 0)) && target[0]) {
            stamp = CombineStamp(stamp, FileWriteStamp(target));
        }
        WCHAR iconPath[MAX_PATH] = L"";
        int iconIndex = 0;
        if (SUCCEEDED(link->GetIconLocation(iconPath, ARRAYSIZE(iconPath), &iconIndex)) &&
            iconPath[0]) {
            std::wstring resolved = iconPath;
            if (PathIsRelativeW(resolved.c_str())) {
                resolved = path.substr(0, path.find_last_of(L'\\') + 1) + resolved;
            }
            stamp = CombineStamp(stamp, FileWriteStamp(resolved));
            stamp = CombineStamp(stamp, (ULONGLONG)(DWORD)iconIndex);
        }
    }
    return stamp;
}

// The desktop thread shouldn't open shortcuts or read their targets' file
// details (a sleeping disk or slow USB drive would stall the desktop). The
// watcher computes the full stamps and leaves them here; ListGroupFiles on the
// desktop thread uses the cached value while the entry itself (its write time
// and size) is unchanged, and otherwise falls back to the cheap stamp and asks
// the watcher to check the group.
struct CachedIconStamp {
    ULONGLONG cheapStamp = 0;
    ULONGLONG fullStamp = 0;
};

thread_local bool t_isWatcherThread = false;
std::mutex g_iconStampCacheLock;
std::map<std::wstring, std::map<std::wstring, CachedIconStamp>> g_iconStampCache;

std::wstring LowerTextKey(std::wstring text) {
    CharLowerBuffW(text.data(), (DWORD)text.size());
    return text;
}

// Lists what's in a group, in the order you arranged them in the popup.
// Anything not in the saved order (like apps added since) goes at the end,
// folders first, then sorted the way Explorer sorts ("App 2" before
// "App 10"). Hidden files, like desktop.ini and the icon, are skipped.
//
// The order is saved with the group's data as file names separated by "|",
// a character that can't appear in file names:
//   Order=Notepad.lnk|Paint.lnk|Calculator.lnk
std::vector<GroupEntry> ListGroupFiles(const std::wstring& folderPath, bool resolveIcons = false) {
    std::vector<GroupEntry> entries;
    std::wstring folderKey = LowerTextKey(folderPath);
    std::map<std::wstring, CachedIconStamp> cachedFolder;
    if (!resolveIcons) {
        std::lock_guard<std::mutex> lock(g_iconStampCacheLock);
        auto cached = g_iconStampCache.find(folderKey);
        if (cached != g_iconStampCache.end()) {
            cachedFolder = cached->second;
        }
    }
    std::map<std::wstring, CachedIconStamp> newCache;
    bool cacheMiss = false;

    WIN32_FIND_DATAW found;
    HANDLE search = FindFirstFileW((folderPath + L"\\*").c_str(), &found);
    if (search == INVALID_HANDLE_VALUE) {
        return entries;
    }

    do {
        std::wstring fileName = found.cFileName;
        if (fileName == L"." || fileName == L".." ||
            (found.dwFileAttributes & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM))) {
            continue;
        }

        GroupEntry entry;
        entry.path = folderPath + L"\\" + fileName;
        entry.name = fileName;
        entry.isFolder = (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        entry.size = ((ULONGLONG)found.nFileSizeHigh << 32) | found.nFileSizeLow;
        ULONGLONG cheapStamp = CheapEntryStamp(found);
        if (resolveIcons) {
            entry.iconStamp = ComputeEntryIconStamp(entry.path, entry.isFolder, found);
            newCache[LowerTextKey(fileName)] = {cheapStamp, entry.iconStamp};
        } else {
            auto cached = cachedFolder.find(LowerTextKey(fileName));
            if (cached != cachedFolder.end() && cached->second.cheapStamp == cheapStamp) {
                entry.iconStamp = cached->second.fullStamp;
            } else {
                entry.iconStamp = cheapStamp;
                cacheMiss = true;
            }
        }

        ComPtr<IShellItem> shellItem;
        PWSTR displayName = nullptr;
        if (SUCCEEDED(SHCreateItemFromParsingName(entry.path.c_str(), nullptr,
                                                  IID_PPV_ARGS(&shellItem))) &&
            SUCCEEDED(shellItem->GetDisplayName(SIGDN_NORMALDISPLAY, &displayName))) {
            entry.name = displayName;
            CoTaskMemFree(displayName);
        }

        entries.push_back(entry);
    } while (FindNextFileW(search, &found));
    FindClose(search);

    if (resolveIcons) {
        std::lock_guard<std::mutex> lock(g_iconStampCacheLock);
        g_iconStampCache[folderKey] = std::move(newCache);
    } else if (cacheMiss && !t_isWatcherThread) {
        RequestGroupCheck(folderPath);
    }

    // Turn the saved order into "file name -> position". Names are compared
    // without caring about capitals, like Windows does.
    // With the "A to Z" setting, the saved order is ignored.
    std::vector<std::wstring> savedOrder;
    std::wstring orderText;
    if (GetGroupSetting(folderPath, kSettingSort) == 0) {
        orderText = ReadGroupValue(folderPath, L"Order");
    }
    for (size_t start = 0; start < orderText.size();) {
        size_t end = orderText.find(L'|', start);
        if (end == std::wstring::npos) {
            end = orderText.size();
        }
        savedOrder.push_back(orderText.substr(start, end - start));
        start = end + 1;
    }
    // Look each entry up once (not on every comparison while sorting, which
    // would be slow for a big folder). Names are compared in lower case, so
    // capitals don't matter, as in Windows.
    auto lowerCase = [](std::wstring text) {
        CharLowerBuffW(text.data(), (DWORD)text.size());
        return text;
    };
    std::map<std::wstring, size_t> savedPositions;
    for (size_t i = 0; i < savedOrder.size(); i++) {
        savedPositions.emplace(lowerCase(savedOrder[i]), i);
    }
    for (GroupEntry& entry : entries) {
        auto saved = savedPositions.find(lowerCase(FileNameOf(entry.path)));
        // Not in the saved order: after the rest.
        entry.position = saved != savedPositions.end() ? saved->second : savedOrder.size();
    }

    std::sort(entries.begin(), entries.end(), [](const GroupEntry& a, const GroupEntry& b) {
        if (a.position != b.position) {
            return a.position < b.position;
        }
        if (a.isFolder != b.isFolder) {
            return a.isFolder;
        }
        return StrCmpLogicalW(a.name.c_str(), b.name.c_str()) < 0;
    });
    return entries;
}

// Gets an item's icon as a picture of the given size, with see-through edges.
HBITMAP GetItemIcon(const std::wstring& path, int pixels) {
    ComPtr<IShellItem> shellItem;
    ComPtr<IShellItemImageFactory> imageFactory;
    HBITMAP bitmap = nullptr;
    if (SUCCEEDED(SHCreateItemFromParsingName(path.c_str(), nullptr,
                                              IID_PPV_ARGS(&shellItem))) &&
        SUCCEEDED(shellItem.As(&imageFactory))) {
        SIZE size = {pixels, pixels};
        imageFactory->GetImage(size, SIIGBF_ICONONLY, &bitmap);
    }
    return bitmap;
}

// ---- 6. Group icons ---------------------------------------------------------
//
// A group's icon is a rounded, see-through tile with the first four apps
// inside in a 2x2 grid, like a Start menu folder.
//
// Windows shows desktop icons at many sizes (small, medium, large, and scaled
// for high-DPI screens), so an .ico file holds several pictures: 16x16 up to
// 256x256. We draw each size separately, so small sizes stay sharp.
//
// We draw pixel by pixel instead of using GDI, because GDI can't draw
// see-through colours. Each pixel has four parts: blue, green, red, and alpha
// (how opaque it is). We use "premultiplied" alpha, the format Windows icons
// come in: each colour is already multiplied by the pixel's opacity. That
// makes layering one picture over another a simple formula (see BlendPixel).

// One pixel, in the order Windows stores them.
struct Pixel {
    BYTE b, g, r, a;
};

// Text drawn as a "coverage map": for each pixel, how much of it the text
// covers (0 = none, 255 = fully). See RenderTextMask in section 9.
struct TextMask {
    int width = 0;
    int height = 0;
    std::vector<BYTE> coverage;
};

// An app's icon, ready to draw: a square picture, in premultiplied pixels.
// See LoadItemIcon (after IconCanvas) for how it's made smooth.
struct IconImage {
    int size = 0;
    std::vector<Pixel> pixels;
};

// A picture we draw into pixel by pixel. Used for group icons (square), and
// for the popup and settings panel (any size), because it can draw
// see-through colours, which their blurred backgrounds need.
class IconCanvas {
public:
    explicit IconCanvas(int size) : IconCanvas(size, size) {}
    IconCanvas(int width, int height)
        : m_width(width), m_height(height),
          m_pixels((size_t)width * height, Pixel{0, 0, 0, 0}) {}

    int Size() const { return m_width; }  // For square icons.
    int Width() const { return m_width; }
    int Height() const { return m_height; }
    const std::vector<Pixel>& Pixels() const { return m_pixels; }

    // From now on, only draw on rows top to bottom (not including bottom),
    // fading out over `fadeTop` and `fadeBottom` rows at the edges. The
    // popup's scrolling area uses this, so apps scrolled partly out of view
    // fade softly instead of being cut off.
    void SetClip(int top, int bottom, int fadeTop, int fadeBottom) {
        m_clipped = true;
        m_clipTop = top;
        m_clipBottom = bottom;
        m_fadeTop = fadeTop;
        m_fadeBottom = fadeBottom;
    }

    void ClearClip() { m_clipped = false; }

    // Layer a (premultiplied) pixel over what's already there.
    void BlendPixel(int x, int y, Pixel source) {
        if (x < 0 || y < 0 || x >= m_width || y >= m_height) {
            return;
        }
        if (m_clipped) {
            if (y < m_clipTop || y >= m_clipBottom) {
                return;
            }
            float strength = 1;
            if (m_fadeTop > 0 && y < m_clipTop + m_fadeTop) {
                strength = (y - m_clipTop + 0.5f) / m_fadeTop;
            }
            if (m_fadeBottom > 0 && y >= m_clipBottom - m_fadeBottom) {
                strength = std::min(strength, (m_clipBottom - y - 0.5f) / m_fadeBottom);
            }
            if (strength < 1) {
                source = {(BYTE)(source.b * strength), (BYTE)(source.g * strength),
                          (BYTE)(source.r * strength), (BYTE)(source.a * strength)};
            }
        }
        Pixel& target = m_pixels[(size_t)y * m_width + x];
        int keep = 255 - source.a;  // How much of the old pixel shows through.
        target.b = (BYTE)(source.b + target.b * keep / 255);
        target.g = (BYTE)(source.g + target.g * keep / 255);
        target.r = (BYTE)(source.r + target.r * keep / 255);
        target.a = (BYTE)(source.a + target.a * keep / 255);
    }

    // Layer a colour at a given strength (0 to 1) over a pixel.
    void BlendColor(int x, int y, COLORREF color, float opacity) {
        if (opacity <= 0) {
            return;
        }
        BYTE a = (BYTE)std::lround(std::min(opacity, 1.0f) * 255);
        BlendPixel(x, y, {(BYTE)(GetBValue(color) * a / 255),
                          (BYTE)(GetGValue(color) * a / 255),
                          (BYTE)(GetRValue(color) * a / 255), a});
    }

    // Paint every pixel one solid colour.
    void FillAll(COLORREF color) {
        for (Pixel& p : m_pixels) {
            p = {GetBValue(color), GetGValue(color), GetRValue(color), 255};
        }
    }

    // A rounded rectangle with soft (anti-aliased) edges, plus an optional
    // border. For each pixel we work out how far it is from the shape's
    // edge: inside is negative, outside positive. Pixels right on the edge
    // get partly coloured, which is what makes the edge look smooth.
    void FillRoundedRect(float left, float top, float right, float bottom,
                         float radius, COLORREF fill, float fillOpacity,
                         COLORREF border = 0, float borderOpacity = 0,
                         float borderWidth = 0) {
        float centerX = (left + right) / 2, centerY = (top + bottom) / 2;
        float halfWidth = (right - left) / 2, halfHeight = (bottom - top) / 2;

        // Only visit pixels near the shape, not the whole picture.
        int firstX = std::max(0, (int)std::floor(left) - 1);
        int lastX = std::min(m_width - 1, (int)std::ceil(right) + 1);
        int firstY = std::max(0, (int)std::floor(top) - 1);
        int lastY = std::min(m_height - 1, (int)std::ceil(bottom) + 1);

        for (int y = firstY; y <= lastY; y++) {
            for (int x = firstX; x <= lastX; x++) {
                float qx = std::fabs(x + 0.5f - centerX) - (halfWidth - radius);
                float qy = std::fabs(y + 0.5f - centerY) - (halfHeight - radius);
                float outside = std::hypot(std::max(qx, 0.0f), std::max(qy, 0.0f));
                float distance = outside + std::min(std::max(qx, qy), 0.0f) - radius;

                float inShape = std::clamp(0.5f - distance, 0.0f, 1.0f);
                float inInner = std::clamp(0.5f - (distance + borderWidth), 0.0f, 1.0f);

                BlendColor(x, y, fill, fillOpacity * inShape);
                if (borderOpacity > 0) {
                    BlendColor(x, y, border, borderOpacity * (inShape - inInner));
                }
            }
        }
    }

    // Draw text (as a coverage map) in a colour, with its top-left at
    // (left, top).
    void BlendMask(const TextMask& mask, int left, int top, COLORREF color) {
        for (int y = 0; y < mask.height; y++) {
            for (int x = 0; x < mask.width; x++) {
                BYTE covered = mask.coverage[(size_t)y * mask.width + x];
                if (covered) {
                    BlendColor(left + x, top + y, color, covered / 255.0f);
                }
            }
        }
    }

    // Draw an icon at (left, top), at its own size.
    void DrawImage(const IconImage& image, int left, int top) {
        for (int y = 0; y < image.size; y++) {
            for (int x = 0; x < image.size; x++) {
                const Pixel& pixel = image.pixels[(size_t)y * image.size + x];
                if (pixel.a) {
                    BlendPixel(left + x, top + y, pixel);
                }
            }
        }
    }

    // PNG files store colours not multiplied by opacity ("straight" alpha),
    // so undo the premultiplication.
    std::vector<Pixel> StraightPixels() const {
        std::vector<Pixel> result = m_pixels;
        for (Pixel& p : result) {
            if (p.a > 0 && p.a < 255) {
                p.b = (BYTE)std::min(255, p.b * 255 / p.a);
                p.g = (BYTE)std::min(255, p.g * 255 / p.a);
                p.r = (BYTE)std::min(255, p.r * 255 / p.a);
            }
        }
        return result;
    }

private:
    int m_width;
    int m_height;
    std::vector<Pixel> m_pixels;
    bool m_clipped = false;
    int m_clipTop = 0, m_clipBottom = 0, m_fadeTop = 0, m_fadeBottom = 0;
};

// --- Smooth icons -------------------------------------------------------------
//
// To look as smooth as the Start menu's, icons are made the way it makes
// them: from a big, detailed version of the icon, shrunk down smoothly.
//
//   1. Ask Windows for the icon at 256x256 (or, for small icons, at the exact
//      size: icons often have small versions drawn specially to stay crisp).
//   2. Windows gives icons in "straight" alpha, where the colours aren't
//      multiplied by how opaque each pixel is. We draw in "premultiplied"
//      alpha (see BlendPixel), so convert. Without this, the soft edge pixels
//      come out at full colour, and edges look jagged.
//   3. Shrink it to the size needed by averaging: each new pixel is the
//      average of all the source pixels it covers ("area averaging"), so
//      every detail contributes and edges stay soft.

// Reads a Windows bitmap's pixels (top row first). Empty if it fails.
std::vector<Pixel> ReadBitmapPixels(HBITMAP bitmap, int* width, int* height) {
    BITMAP info;
    if (!GetObjectW(bitmap, sizeof(info), &info) || info.bmWidth <= 0) {
        return {};
    }
    *width = info.bmWidth;
    *height = std::abs(info.bmHeight);
    std::vector<Pixel> pixels((size_t)*width * *height);
    BITMAPINFO format = {};
    format.bmiHeader.biSize = sizeof(format.bmiHeader);
    format.bmiHeader.biWidth = *width;
    format.bmiHeader.biHeight = -*height;  // Negative = top row first.
    format.bmiHeader.biPlanes = 1;
    format.bmiHeader.biBitCount = 32;
    format.bmiHeader.biCompression = BI_RGB;
    HDC screen = GetDC(nullptr);
    int rows = GetDIBits(screen, bitmap, 0, *height, pixels.data(), &format, DIB_RGB_COLORS);
    ReleaseDC(nullptr, screen);
    if (rows != *height) {
        return {};
    }
    return pixels;
}

// Step 2: makes sure the pixels are premultiplied. In premultiplied pixels a
// colour can never be brighter than the opacity, so if any is, these are
// straight. (Old icons with no transparency at all come with every opacity
// at 0; those are made fully opaque.)
void PremultiplyIfNeeded(std::vector<Pixel>& pixels) {
    bool anyOpacity = false, anyColour = false, straight = false;
    for (const Pixel& p : pixels) {
        anyOpacity = anyOpacity || p.a;
        anyColour = anyColour || p.r || p.g || p.b;
        straight = straight || p.r > p.a || p.g > p.a || p.b > p.a;
    }
    if (!anyOpacity && anyColour) {
        for (Pixel& p : pixels) {
            p.a = 255;
        }
        return;
    }
    if (straight) {
        for (Pixel& p : pixels) {
            p.r = (BYTE)((p.r * p.a + 127) / 255);
            p.g = (BYTE)((p.g * p.a + 127) / 255);
            p.b = (BYTE)((p.b * p.a + 127) / 255);
        }
    }
}

// Step 3: resizes a square picture. Shrinking averages every source pixel a
// new pixel covers (partly covered ones count partly). Growing, which only
// happens if Windows gave us a smaller picture than we asked for, blends the
// four nearest pixels instead.
std::vector<Pixel> ResizeSquare(const std::vector<Pixel>& source, int from, int to) {
    if (from == to) {
        return source;
    }
    std::vector<Pixel> result((size_t)to * to);
    if (from < to) {
        for (int y = 0; y < to; y++) {
            float sy = std::clamp((y + 0.5f) * from / to - 0.5f, 0.0f, (float)(from - 1));
            int y0 = (int)sy, y1 = std::min(y0 + 1, from - 1);
            float fy = sy - y0;
            for (int x = 0; x < to; x++) {
                float sx = std::clamp((x + 0.5f) * from / to - 0.5f, 0.0f, (float)(from - 1));
                int x0 = (int)sx, x1 = std::min(x0 + 1, from - 1);
                float fx = sx - x0;
                const Pixel& a = source[(size_t)y0 * from + x0];
                const Pixel& b = source[(size_t)y0 * from + x1];
                const Pixel& c = source[(size_t)y1 * from + x0];
                const Pixel& d = source[(size_t)y1 * from + x1];
                auto mix = [&](BYTE Pixel::*channel) {
                    float top = a.*channel + (b.*channel - a.*channel) * fx;
                    float bottom = c.*channel + (d.*channel - c.*channel) * fx;
                    return (BYTE)std::lround(top + (bottom - top) * fy);
                };
                result[(size_t)y * to + x] = {mix(&Pixel::b), mix(&Pixel::g), mix(&Pixel::r),
                                              mix(&Pixel::a)};
            }
        }
        return result;
    }

    // Shrinking, in two passes: across each row, then down each column.
    // `weights` lists, for each new position, which source positions it
    // covers and by how much.
    struct Weight {
        int index;
        float amount;
    };
    std::vector<std::vector<Weight>> weights(to);
    float scale = (float)from / to;
    for (int i = 0; i < to; i++) {
        float start = i * scale, end = (i + 1) * scale;
        for (int s = (int)start; s < from && s < end; s++) {
            float covered = std::min(end, s + 1.0f) - std::max(start, (float)s);
            if (covered > 0) {
                weights[i].push_back({s, covered / scale});
            }
        }
    }

    std::vector<float> across((size_t)to * from * 4);  // `to` wide, `from` tall.
    for (int y = 0; y < from; y++) {
        for (int x = 0; x < to; x++) {
            float sum[4] = {};
            for (const Weight& w : weights[x]) {
                const Pixel& p = source[(size_t)y * from + w.index];
                sum[0] += p.b * w.amount;
                sum[1] += p.g * w.amount;
                sum[2] += p.r * w.amount;
                sum[3] += p.a * w.amount;
            }
            std::copy(sum, sum + 4, &across[((size_t)y * to + x) * 4]);
        }
    }
    for (int y = 0; y < to; y++) {
        for (int x = 0; x < to; x++) {
            float sum[4] = {};
            for (const Weight& w : weights[y]) {
                const float* p = &across[((size_t)w.index * to + x) * 4];
                for (int c = 0; c < 4; c++) {
                    sum[c] += p[c] * w.amount;
                }
            }
            auto channel = [&](int c) {
                return (BYTE)std::clamp((int)std::lround(sum[c]), 0, 255);
            };
            result[(size_t)y * to + x] = {channel(0), channel(1), channel(2), channel(3)};
        }
    }
    return result;
}

// Asks Windows for an item's icon at `request` x `request`, as premultiplied
// pixels (steps 1 and 2 above). Sets `side` to the size it came back at.
// Empty if Windows has no icon for it.
std::vector<Pixel> LoadIconPixels(const std::wstring& path, int request, int* side) {
    HBITMAP bitmap = GetItemIcon(path, request);
    if (!bitmap) {
        return {};
    }
    int width = 0, height = 0;
    std::vector<Pixel> source = ReadBitmapPixels(bitmap, &width, &height);
    DeleteObject(bitmap);
    if (source.empty()) {
        return {};
    }
    if (width != height) {
        // Not square (unusual for icons): use the middle square of it.
        int square = std::min(width, height);
        std::vector<Pixel> middle((size_t)square * square);
        int left = (width - square) / 2, top = (height - square) / 2;
        for (int y = 0; y < square; y++) {
            for (int x = 0; x < square; x++) {
                middle[(size_t)y * square + x] = source[(size_t)(y + top) * width + x + left];
            }
        }
        source.swap(middle);
        width = square;
    }
    PremultiplyIfNeeded(source);
    *side = width;
    return source;
}

// How much is drawn in a picture: every pixel's opacity, added up.
double TotalOpacity(const std::vector<Pixel>& pixels) {
    double total = 0;
    for (const Pixel& p : pixels) {
        total += p.a;
    }
    return total;
}

// An item's icon at `pixels` x `pixels`, made smooth as described above.
// Empty (size 0) if Windows has no icon for it.
//
// Some icons only come in small sizes (game shortcuts made by Steam, for
// example, are often 32x32 or smaller). Asked for those at 256x256, Windows
// doesn't enlarge them: it puts the small icon in the middle of a big empty
// box. So for big icons we also ask at 48x48, which Windows does fill, and
// compare. Shrunk to the same size, the same icon covers about the same
// amount either way; if the big one covers much less, it's a small icon in a
// box, and we enlarge the 48x48 one smoothly instead, like the Start menu.
IconImage LoadItemIcon(const std::wstring& path, int pixels) {
    IconImage image;
    if (pixels <= 0) {
        return image;
    }
    int request = pixels <= 32 ? pixels : std::max(256, pixels);
    int side = 0;
    std::vector<Pixel> source = LoadIconPixels(path, request, &side);
    if (source.empty()) {
        return image;
    }

    if (request > 48) {
        int smallSide = 0;
        std::vector<Pixel> small = LoadIconPixels(path, 48, &smallSide);
        if (!small.empty()) {
            double bigCoverage = TotalOpacity(ResizeSquare(source, side, smallSide));
            double smallCoverage = TotalOpacity(small);
            if (smallCoverage > 0 && bigCoverage < 0.6 * smallCoverage) {
                source.swap(small);
                side = smallSide;
            }
        }
    }

    image.pixels = ResizeSquare(source, side, pixels);
    image.size = pixels;
    return image;
}

// Loads a picture file (PNG, JPG, GIF, BMP or ICO) into a square icon of
// `pixels` x `pixels`, keeping its proportions and centring it with a
// see-through margin if it isn't square. WIC does the decoding; for things it
// can't read (rare icon formats) we fall back to Windows' own icon extractor.
IconImage LoadPictureFile(const std::wstring& path, int pixels) {
    IconImage image;
    if (path.empty() || pixels <= 0) {
        return image;
    }
    std::vector<Pixel> source;
    int side = 0;
    bool loaded = false;
    ComPtr<IWICImagingFactory> factory;
    if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                   IID_PPV_ARGS(&factory)))) {
        ComPtr<IWICBitmapDecoder> decoder;
        ComPtr<IWICBitmapFrameDecode> frame;
        ComPtr<IWICFormatConverter> converter;
        if (SUCCEEDED(factory->CreateDecoderFromFilename(
                path.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnLoad,
                &decoder)) &&
            SUCCEEDED(decoder->GetFrame(0, &frame)) &&
            SUCCEEDED(factory->CreateFormatConverter(&converter)) &&
            SUCCEEDED(converter->Initialize(frame.Get(), GUID_WICPixelFormat32bppBGRA,
                                           WICBitmapDitherTypeNone, nullptr, 0.0,
                                           WICBitmapPaletteTypeCustom))) {
            UINT width = 0, height = 0;
            converter->GetSize(&width, &height);
            if (width > 0 && height > 0 && width <= 16384 && height <= 16384) {
                // Decode at a sensible size: at most 1024 pixels on the long
                // side, and at least twice the icon we're making.
                int longSide = (int)std::max(width, height);
                int limit = std::max(1024, pixels * 2);
                double factor = longSide > limit ? (double)limit / longSide : 1.0;
                int targetW = std::max(1, (int)std::lround(width * factor));
                int targetH = std::max(1, (int)std::lround(height * factor));
                ComPtr<IWICBitmapSource> scaledSource = converter;
                ComPtr<IWICBitmapScaler> scaler;
                if (targetW != (int)width || targetH != (int)height) {
                    if (SUCCEEDED(factory->CreateBitmapScaler(&scaler)) &&
                        SUCCEEDED(scaler->Initialize(converter.Get(), targetW, targetH,
                                                     WICBitmapInterpolationModeCubic))) {
                        scaledSource = scaler;
                    }
                }
                UINT readW = 0, readH = 0;
                scaledSource->GetSize(&readW, &readH);
                std::vector<BYTE> bytes((size_t)readW * readH * 4);
                if (readW > 0 && readH > 0 &&
                    SUCCEEDED(scaledSource->CopyPixels(nullptr, readW * 4, (UINT)bytes.size(),
                                                       bytes.data()))) {
                    side = (int)std::max(readW, readH);
                    source.assign((size_t)side * side, Pixel{0, 0, 0, 0});
                    int offsetX = (side - (int)readW) / 2, offsetY = (side - (int)readH) / 2;
                    for (UINT y = 0; y < readH; y++) {
                        for (UINT x = 0; x < readW; x++) {
                            const BYTE* p = &bytes[((size_t)y * readW + x) * 4];
                            Pixel& dst = source[(size_t)(y + offsetY) * side + (x + offsetX)];
                            BYTE a = p[3];
                            dst = {(BYTE)(p[0] * a / 255), (BYTE)(p[1] * a / 255),
                                   (BYTE)(p[2] * a / 255), a};
                        }
                    }
                    loaded = true;
                }
            }
        }
    }
    if (!loaded) {
        int shellSide = 0;
        std::vector<Pixel> shell = LoadIconPixels(path, 256, &shellSide);
        if (shell.empty()) {
            return image;
        }
        source.swap(shell);
        side = shellSide;
    }
    image.pixels = ResizeSquare(source, side, pixels);
    image.size = pixels;
    return image;
}

// Draws the whole group icon at one size.
// A colour `amount` (0 to 1) of the way from `from` to `to`.
COLORREF MixColors(COLORREF from, COLORREF to, float amount) {
    auto mix = [&](BYTE a, BYTE b) { return (BYTE)std::lround(a + (b - a) * amount); };
    return RGB(mix(GetRValue(from), GetRValue(to)), mix(GetGValue(from), GetGValue(to)),
               mix(GetBValue(from), GetBValue(to)));
}

// Draws the whole group icon (the folder's own icon, shown by Explorer in
// lists and dialogs) at one size. It is always drawn at full size inside the
// square: the desktop tile size only affects the tile on the desktop, which
// the mod draws itself (see DrawGroupTileIcon), so changing it no longer
// rewrites the folder's .ico file.
IconCanvas DrawGroupIcon(int size, const std::vector<GroupEntry>& apps, int tint) {
    IconCanvas canvas(size);
    float s = (float)size;
    float offset = 0.0f;

    // The tile: frosted white, so it shows up on dark and colourful
    // wallpapers. With a group colour, frosted in that colour instead, a bit
    // stronger so the colour is easy to tell apart.
    COLORREF fill = RGB(255, 255, 255), border = RGB(255, 255, 255);
    float fillOpacity = 0.30f, borderOpacity = 0.55f;
    if (tint != kNoTint) {
        fill = (COLORREF)tint;
        border = MixColors((COLORREF)tint, RGB(255, 255, 255), 0.5f);
        fillOpacity = 0.60f;
        borderOpacity = 0.70f;
    }
    float inset = s * 0.03f;
    canvas.FillRoundedRect(offset + inset, offset + inset, offset + s - inset,
                           offset + s - inset, s * 0.2f, fill, fillOpacity, border,
                           borderOpacity, std::max(1.0f, s / 48.0f));

    // The 2x2 grid of app icons inside it.
    float padding = s * 0.13f;
    float gap = s * 0.06f;
    float cell = (s - 2 * padding - gap) / 2;
    int cellPixels = std::max(1, (int)cell);

    int count = std::min((int)apps.size(), 4);
    for (int i = 0; i < count; i++) {
        int column = i % 2, row = i / 2;
        int left = (int)std::lround(offset + padding + column * (cell + gap));
        int top = (int)std::lround(offset + padding + row * (cell + gap));

        canvas.DrawImage(LoadItemIcon(apps[i].path, cellPixels), left, top);
    }
    return canvas;
}

// Shapes of the desktop tile, for the "Shape" row in the gear panel:
// 0 = square (the original look), 1 = horizontal rectangle, 2 = vertical
// rectangle.
constexpr int kTileShapeSquare = 0;
constexpr int kTileShapeHorizontal = 1;
constexpr int kTileShapeVertical = 2;

// Proportions (long side to short side) for rectangular tiles, for the
// "Proportions" row: 4:3, 3:2 (the original rectangle), 2:1 and 16:9.
constexpr int kTileRatioCount = 4;
constexpr int kTileRatioDefault = 1;
const int kTileRatioWidth[kTileRatioCount] = {4, 3, 2, 16};
const int kTileRatioHeight[kTileRatioCount] = {3, 2, 1, 9};

// How see-through the tile background is, for the "Background density"
// row: 0 = light, 1 = normal, 2 = dense.
constexpr int kTileFillLevels = 3;
constexpr int kTileFillDefault = 1;

// Background styles, for the "Background style" row.
constexpr int kTileStyleGlass = 0;
constexpr int kTileStyleSolid = 1;
constexpr int kTileStyleOutline = 2;

// Corner presets, for the "Corners" row: small, medium (the original), large
// and fully round (a circle in a square tile, pill-like ends in a rectangle).
// The factor is the corner radius as a share of the tile's short side.
constexpr int kTileCornerPresets = 4;
constexpr int kTileCornerDefault = 1;
const float kTileCornerFactors[kTileCornerPresets] = {0.08f, 0.20f, 0.34f, 0.50f};

// How the app count is shown ("ShowAppCount" setting).
constexpr int kTileCountOff = 0;
constexpr int kTileCountBadge = 1;
constexpr int kTileCountInLabel = 2;

// Draws the tile picture for the desktop at an exact width and height.
// `fillLevel`, `style` and `corners` shape the rounded tile background; the
// icons inside are square cells: the short side fits two cells (three with
// the denser grid), and a longer side fits as many more as there's room for
// (for example 3x2 in a 3:2 tile, 4x2 in a 2:1 one, 2x2 in a square).
// `iconScale` (0 = small, 1 = normal, 2 = large) changes how much of each
// cell an icon fills. When `customIconPath` points to a readable picture,
// it is shown instead of the grid of app icons.
IconCanvas DrawGroupTileIcon(int width, int height, const std::vector<GroupEntry>& apps,
                             int tint, int fillLevel, int style, int corners,
                             int iconDensity, int iconScale, const std::wstring& customIconPath) {
    IconCanvas canvas(width, height);
    float w = (float)width, h = (float)height;
    float minSide = std::min(w, h);
    int fillIndex = std::clamp(fillLevel, 0, kTileFillLevels - 1);
    int cornerIndex = std::clamp(corners, 0, kTileCornerPresets - 1);
    bool tinted = tint != kNoTint;
    float inset = minSide * 0.03f;
    float radius = minSide * kTileCornerFactors[cornerIndex];
    float borderWidth = std::max(1.0f, minSide / 48.0f);

    COLORREF fill = RGB(255, 255, 255), border = RGB(255, 255, 255);
    float fillOpacity = 0, borderOpacity = 0;
    if (style == kTileStyleSolid) {
        // A solid card: the group's colour, or dark slate when it has none,
        // with a lighter rim so it reads on dark wallpapers.
        static const float kSolidFill[kTileFillLevels] = {0.82f, 0.93f, 1.0f};
        static const float kSolidBorder[kTileFillLevels] = {0.40f, 0.50f, 0.58f};
        fill = tinted ? (COLORREF)tint : RGB(30, 32, 40);
        border = MixColors(fill, RGB(255, 255, 255), 0.45f);
        fillOpacity = kSolidFill[fillIndex];
        borderOpacity = kSolidBorder[fillIndex];
        borderWidth = std::max(1.0f, minSide / 64.0f);
    } else if (style == kTileStyleOutline) {
        // Just a rounded outline (thicker than the glass rim), no fill.
        static const float kOutlineBorder[kTileFillLevels] = {0.55f, 0.78f, 1.0f};
        fillOpacity = 0;
        border = tinted ? (COLORREF)tint : RGB(255, 255, 255);
        borderOpacity = kOutlineBorder[fillIndex];
        borderWidth = std::max(1.5f, minSide / 34.0f);
    } else {
        // Frosted glass: white, or the group's colour, with a lighter rim.
        static const float kWhiteFill[kTileFillLevels] = {0.16f, 0.30f, 0.50f};
        static const float kWhiteBorder[kTileFillLevels] = {0.32f, 0.55f, 0.75f};
        static const float kTintFill[kTileFillLevels] = {0.36f, 0.60f, 0.86f};
        static const float kTintBorder[kTileFillLevels] = {0.48f, 0.70f, 0.90f};
        fillOpacity = tinted ? kTintFill[fillIndex] : kWhiteFill[fillIndex];
        borderOpacity = tinted ? kTintBorder[fillIndex] : kWhiteBorder[fillIndex];
        if (tinted) {
            fill = (COLORREF)tint;
            border = MixColors((COLORREF)tint, RGB(255, 255, 255), 0.5f);
        }
    }
    canvas.FillRoundedRect(inset, inset, w - inset, h - inset, radius, fill, fillOpacity,
                           border, borderOpacity, borderWidth);

    // The icon size choices: how much of each cell an icon fills.
    static const float kIconScaleFactors[3] = {0.80f, 1.0f, 1.14f};
    float iconFactor = kIconScaleFactors[std::clamp(iconScale, 0, 2)];

    // A custom picture replaces the grid of app icons, centred in the tile.
    // Remote/offline pictures are skipped (as with shortcut targets), because
    // decoding them on the desktop thread could stall it for many seconds;
    // they also fall back to the grid when the file is missing or unreadable.
    if (!customIconPath.empty() && !IsRemoteOrOfflinePath(customIconPath)) {
        int customSide =
            std::max(8, (int)std::lround(minSide * 0.68f * iconFactor));
        IconImage custom = LoadPictureFile(customIconPath, customSide);
        if (custom.size > 0) {
            int left = (int)std::lround((w - custom.size) / 2.0f);
            int top = (int)std::lround((h - custom.size) / 2.0f);
            canvas.DrawImage(custom, left, top);
            return canvas;
        }
        // The picture was moved or deleted: fall back to the grid of app icons.
    }

    bool dense = iconDensity != 0;
    int cellsShort = dense ? 3 : 2;
    float padding = minSide * (dense ? 0.10f : 0.13f);
    float gap = minSide * 0.06f;
    float cell = (minSide - 2 * padding - (cellsShort - 1) * gap) / cellsShort;
    float minMargin = minSide * 0.07f;
    int columns = std::max(cellsShort, (int)std::floor((w - 2 * minMargin + gap) / (cell + gap)));
    int rows = std::max(cellsShort, (int)std::floor((h - 2 * minMargin + gap) / (cell + gap)));
    float gridWidth = columns * cell + (columns - 1) * gap;
    float gridHeight = rows * cell + (rows - 1) * gap;
    float gridLeft = (w - gridWidth) / 2;
    float gridTop = (h - gridHeight) / 2;
    int cellPixels = std::max(1, (int)std::lround(cell * iconFactor));

    int count = std::min((int)apps.size(), columns * rows);
    for (int i = 0; i < count; i++) {
        int column = i % columns, row = i / columns;
        int slotLeft = (int)std::lround(gridLeft + column * (cell + gap));
        int slotTop = (int)std::lround(gridTop + row * (cell + gap));
        int left = slotLeft + ((int)std::lround(cell) - cellPixels) / 2;
        int top = slotTop + ((int)std::lround(cell) - cellPixels) / 2;
        canvas.DrawImage(LoadItemIcon(apps[i].path, cellPixels), left, top);
    }
    return canvas;
}

// Turns a picture into PNG file data, using WIC (Windows Imaging Component).
bool EncodePng(const IconCanvas& canvas, std::vector<BYTE>* pngOut) {
    std::vector<Pixel> pixels = canvas.StraightPixels();
    UINT size = canvas.Size();

    ComPtr<IWICImagingFactory> factory;
    ComPtr<IStream> stream;
    ComPtr<IWICBitmapEncoder> encoder;
    ComPtr<IWICBitmapFrameEncode> frame;
    WICPixelFormatGUID format = GUID_WICPixelFormat32bppBGRA;

    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                                CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory))) ||
        FAILED(CreateStreamOnHGlobal(nullptr, TRUE, &stream)) ||
        FAILED(factory->CreateEncoder(GUID_ContainerFormatPng, nullptr, &encoder)) ||
        FAILED(encoder->Initialize(stream.Get(), WICBitmapEncoderNoCache)) ||
        FAILED(encoder->CreateNewFrame(&frame, nullptr)) ||
        FAILED(frame->Initialize(nullptr)) ||
        FAILED(frame->SetSize(size, size)) ||
        FAILED(frame->SetPixelFormat(&format)) ||
        format != GUID_WICPixelFormat32bppBGRA ||
        FAILED(frame->WritePixels(size, size * 4, size * size * 4,
                                  (BYTE*)pixels.data())) ||
        FAILED(frame->Commit()) || FAILED(encoder->Commit())) {
        return false;
    }

    // Copy the finished PNG out of the in-memory stream.
    HGLOBAL memory = nullptr;
    STATSTG stats = {};
    if (FAILED(GetHGlobalFromStream(stream.Get(), &memory)) ||
        FAILED(stream->Stat(&stats, STATFLAG_NONAME))) {
        return false;
    }
    BYTE* data = (BYTE*)GlobalLock(memory);
    if (!data) {
        return false;
    }
    pngOut->assign(data, data + stats.cbSize.LowPart);
    GlobalUnlock(memory);
    return true;
}

// An .ico file is a short header listing each picture's size and where its
// data starts, followed by the pictures themselves (PNGs, in our case).
#pragma pack(push, 2)
struct IconFileHeader {
    WORD reserved;  // Always 0.
    WORD type;      // 1 = icon.
    WORD count;     // How many pictures.
};
struct IconFileEntry {
    BYTE width;     // 0 means 256.
    BYTE height;
    BYTE colorCount;
    BYTE reserved;
    WORD planes;
    WORD bitCount;
    DWORD dataSize;
    DWORD dataOffset;
};
#pragma pack(pop)

// The .ico format needs these exact sizes. If they were wrong, Windows would
// misread the file, so make the compiler check them for us.
static_assert(sizeof(IconFileHeader) == 6, "icon header must be 6 bytes");
static_assert(sizeof(IconFileEntry) == 16, "icon entry must be 16 bytes");

// The classic way to store an icon picture, used for every size except
// 256x256: a BITMAPINFOHEADER, then the pixels starting from the bottom row,
// then a 1-bit "mask" marking fully see-through pixels. (The header's height
// is doubled because it counts the pixels and the mask together.)
std::vector<BYTE> EncodeIconBitmap(const IconCanvas& canvas) {
    int size = canvas.Size();
    std::vector<Pixel> pixels = canvas.StraightPixels();
    int maskRowBytes = ((size + 31) / 32) * 4;  // Rows are padded to 4 bytes.

    BITMAPINFOHEADER header = {};
    header.biSize = sizeof(header);
    header.biWidth = size;
    header.biHeight = size * 2;
    header.biPlanes = 1;
    header.biBitCount = 32;
    header.biCompression = BI_RGB;
    header.biSizeImage = size * size * 4 + maskRowBytes * size;

    std::vector<BYTE> data(sizeof(header) + header.biSizeImage, 0);
    memcpy(data.data(), &header, sizeof(header));
    BYTE* colorData = data.data() + sizeof(header);
    BYTE* maskData = colorData + size * size * 4;

    for (int y = 0; y < size; y++) {
        int sourceRow = size - 1 - y;  // Bottom row first.
        memcpy(colorData + y * size * 4, &pixels[sourceRow * size], size * 4);
        for (int x = 0; x < size; x++) {
            if (pixels[sourceRow * size + x].a == 0) {
                maskData[y * maskRowBytes + x / 8] |= (BYTE)(0x80 >> (x % 8));
            }
        }
    }
    return data;
}

bool WriteGroupIconFile(const std::wstring& iconPath,
                        const std::vector<GroupEntry>& apps, int tint) {
    const int sizes[] = {16, 20, 24, 32, 40, 48, 64, 96, 128, 256};
    const int count = ARRAYSIZE(sizes);

    // 256x256 is stored as PNG to keep the file small; the others use the
    // classic format, which every part of Windows can read.
    std::vector<std::vector<BYTE>> pictures(count);
    for (int i = 0; i < count; i++) {
        IconCanvas canvas = DrawGroupIcon(sizes[i], apps, tint);
        if (sizes[i] == 256) {
            if (!EncodePng(canvas, &pictures[i])) {
                Wh_Log(L"Couldn't save the 256x256 picture as PNG");
                return false;
            }
        } else {
            pictures[i] = EncodeIconBitmap(canvas);
        }
    }

    IconFileHeader header = {0, 1, (WORD)count};
    std::vector<IconFileEntry> entries(count);
    DWORD offset = sizeof(header) + count * sizeof(IconFileEntry);
    for (int i = 0; i < count; i++) {
        entries[i] = {};
        entries[i].width = (BYTE)(sizes[i] == 256 ? 0 : sizes[i]);
        entries[i].height = entries[i].width;
        entries[i].planes = 1;
        entries[i].bitCount = 32;
        entries[i].dataSize = (DWORD)pictures[i].size();
        entries[i].dataOffset = offset;
        offset += entries[i].dataSize;
    }

    HANDLE file = CreateFileW(iconPath.c_str(), GENERIC_WRITE, 0, nullptr,
                              CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return false;
    }
    DWORD written = 0;
    bool ok = WriteFile(file, &header, sizeof(header), &written, nullptr) &&
              WriteFile(file, entries.data(), count * sizeof(IconFileEntry),
                        &written, nullptr);
    for (int i = 0; ok && i < count; i++) {
        ok = WriteFile(file, pictures[i].data(), (DWORD)pictures[i].size(),
                       &written, nullptr);
    }
    CloseHandle(file);
    if (!ok) {
        DeleteFileW(iconPath.c_str());
    }
    return ok;
}

const WCHAR kIconFilePrefix[] = L"group-icon-";

// Bump this whenever the icon's look or format changes, and every group gets
// a fresh icon the next time the mod starts.
const int kIconVersion = 3;

// Does this group already have an up-to-date icon file that exists?
bool GroupHasIcon(const std::wstring& folderPath) {
    if (_wtoi(ReadGroupValue(folderPath, L"IconVersion").c_str()) != kIconVersion) {
        return false;
    }
    std::wstring resource = ReadGroupIniValue(folderPath, L".ShellClassInfo",
                                              L"IconResource");
    std::wstring iconPath = IconPathFromResourceValue(resource);
    if (iconPath.empty()) {
        return false;
    }
    if (PathIsRelativeW(iconPath.c_str())) {
        iconPath = folderPath + L"\\" + iconPath;
    }
    return GetFileAttributesW(iconPath.c_str()) != INVALID_FILE_ATTRIBUTES;
}

// A short "fingerprint" of what the icon shows: the first four apps' file
// names and the group's colour. (The desktop tile size isn't part of it: the
// tile is drawn by the mod itself, so changing its size doesn't need a new
// icon file for the folder.) If it hasn't changed, the icon doesn't need
// redrawing. (std::hash turns any text into a number; equal text always
// gives the same number.)
std::wstring IconFingerprint(const std::vector<GroupEntry>& apps, int tint) {
    std::wstring shown = L"tint " + std::to_wstring(tint) + L"|v" +
                         std::to_wstring(kIconVersion) + L"|";
    for (size_t i = 0; i < apps.size() && i < 4; i++) {
        shown += apps[i].path.substr(apps[i].path.find_last_of(L'\\') + 1) + L"|";
    }
    return std::to_wstring(std::hash<std::wstring>{}(shown));
}

// Draws an icon showing `apps`, saves it in the group folder, sets it as the
// folder's icon, and tells Explorer to show it straight away.
//
// Explorer remembers ("caches") icons by file name, so if we overwrote the
// same file it might keep showing the old picture. Instead each new icon gets
// a new name (with a number that changes every time), and old ones are
// deleted.
bool ApplyGroupIcon(const std::wstring& folderPath,
                    const std::vector<GroupEntry>& apps) {
    ULONGLONG startTime = GetTickCount64();
    int tint = ResolveTint(GetGroupSetting(folderPath, kSettingTint));
    std::wstring fingerprint = IconFingerprint(apps, tint);
    std::wstring iconName = kIconFilePrefix + std::to_wstring(GetTickCount64()) + L".ico";
    std::wstring iconPath = folderPath + L"\\" + iconName;

    if (!WriteGroupIconFile(iconPath, apps, tint)) {
        Wh_Log(L"Couldn't save the icon for \"%s\"", folderPath.c_str());
        return false;
    }
    SetFileAttributesW(iconPath.c_str(), FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM);

    // Check Windows can actually read the file we just wrote.
    HICON testIcon = nullptr;
    HRESULT loaded = SHDefExtractIconW(iconPath.c_str(), 0, 0, &testIcon, nullptr, 32);
    if (testIcon) {
        DestroyIcon(testIcon);
    } else {
        Wh_Log(L"  Windows can't read the new icon file (error 0x%08X)", (unsigned)loaded);
    }

    // Set the folder's icon with Windows' official function for it, the one
    // behind Properties > Customize > Change Icon. It updates desktop.ini and
    // tells Explorer to forget its cached copy of the folder's settings.
    // (It only changes the icon line, so any [DesktopAppGroups] data stays.)
    EnsureUnicodeGroupIni(folderPath);  // Before Windows creates it the old way.
    std::vector<WCHAR> iconPathBuffer(iconPath.begin(), iconPath.end());
    iconPathBuffer.push_back(L'\0');
    SHFOLDERCUSTOMSETTINGS settings = {};
    settings.dwSize = sizeof(settings);
    settings.dwMask = FCSM_ICONFILE;
    settings.pszIconFile = iconPathBuffer.data();
    settings.iIconIndex = 0;
    HRESULT result = SHGetSetFolderCustomSettings(&settings, folderPath.c_str(),
                                                  FCS_FORCEWRITE);
    if (FAILED(result)) {
        Wh_Log(L"  Couldn't set the folder icon (error 0x%08X)", (unsigned)result);
        return false;
    }
    WriteGroupValue(folderPath, L"IconVersion", std::to_wstring(kIconVersion).c_str());
    WriteGroupValue(folderPath, L"IconFingerprint", fingerprint.c_str());

    // Delete older icon files.
    WIN32_FIND_DATAW found;
    HANDLE search = FindFirstFileW(
        (folderPath + L"\\" + kIconFilePrefix + L"*.ico").c_str(), &found);
    if (search != INVALID_HANDLE_VALUE) {
        do {
            if (iconName != found.cFileName) {
                std::wstring oldPath = folderPath + L"\\" + found.cFileName;
                SetFileAttributesW(oldPath.c_str(), FILE_ATTRIBUTE_NORMAL);
                DeleteFileW(oldPath.c_str());
            }
        } while (FindNextFileW(search, &found));
        FindClose(search);
    }

    // Tell Explorer this folder's look has changed. Windows normally collects
    // these notices and delivers them in a batch a moment later;
    // SHCNF_FLUSHNOWAIT asks for delivery right now.
    SHChangeNotify(SHCNE_UPDATEITEM, SHCNF_PATHW | SHCNF_FLUSHNOWAIT, folderPath.c_str(),
                   nullptr);

    Wh_Log(L"Updated the icon for \"%s\" (%d apps) in %u ms", folderPath.c_str(),
           (int)apps.size(), (unsigned)(GetTickCount64() - startTime));
    return true;
}

// Redraws a group's icon, unless it already shows these apps. Skipping
// unneeded redraws also stops our own writes (which the watcher can see as
// changes) from causing endless redraws.
void RefreshGroupIcon(const std::wstring& folderPath,
                      const std::vector<GroupEntry>& apps) {
    if (GroupHasIcon(folderPath) &&
        ReadGroupValue(folderPath, L"IconFingerprint") ==
            IconFingerprint(apps, ResolveTint(GetGroupSetting(folderPath, kSettingTint)))) {
        return;
    }
    ApplyGroupIcon(folderPath, apps);
}

std::wstring GetDesktopFolderPath() {
    PWSTR path = nullptr;
    std::wstring result;
    if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_Desktop, 0, nullptr, &path))) {
        result = path;
    }
    CoTaskMemFree(path);
    return result;
}

// Where the group folders themselves live. They're kept out of the Desktop
// folder so Explorer doesn't draw its own icon for them: the mod draws each
// group as its own tile on the desktop instead (see "Group tiles").
std::wstring GetGroupsRootPath() {
    // The path is resolved once per process; this is called for every group
    // value lookup, so it must stay cheap.
    static std::once_flag once;
    static std::wstring root;
    std::call_once(once, []() {
        PWSTR localAppData = nullptr;
        std::wstring path;
        if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &localAppData))) {
            path = localAppData;
        }
        CoTaskMemFree(localAppData);
        if (path.empty()) {
            return;
        }
        path += L"\\DesktopAppGroups\\Groups";
        root = std::move(path);
    });
    return root;
}

// Creates the groups root when it's needed (when a group is created or the
// watcher starts), rather than on every path lookup.
bool EnsureGroupsRootExists() {
    std::wstring root = GetGroupsRootPath();
    if (root.empty()) {
        return false;
    }
    if (GetFileAttributesW(root.c_str()) != INVALID_FILE_ATTRIBUTES) {
        return true;
    }
    SHCreateDirectoryExW(nullptr, root.c_str(), nullptr);
    return GetFileAttributesW(root.c_str()) != INVALID_FILE_ATTRIBUTES;
}

// Lists the names of all folders on the desktop (groups or not).
std::vector<std::wstring> FindAllFolders(const std::wstring& desktopPath) {
    std::vector<std::wstring> folders;
    WIN32_FIND_DATAW found;
    HANDLE search = FindFirstFileW((desktopPath + L"\\*").c_str(), &found);
    if (search == INVALID_HANDLE_VALUE) {
        return folders;
    }
    do {
        std::wstring name = found.cFileName;
        if ((found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && name != L"." &&
            name != L"..") {
            folders.push_back(name);
        }
    } while (FindNextFileW(search, &found));
    FindClose(search);
    return folders;
}

// Lists the names of all groups on the desktop.
std::vector<std::wstring> FindAllGroups(const std::wstring& desktopPath) {
    std::vector<std::wstring> groups;
    WIN32_FIND_DATAW found;
    HANDLE search = FindFirstFileW((desktopPath + L"\\*").c_str(), &found);
    if (search == INVALID_HANDLE_VALUE) {
        return groups;
    }
    do {
        std::wstring name = found.cFileName;
        if ((found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && name != L"." &&
            name != L".." && IsGroupFolder(desktopPath + L"\\" + name)) {
            groups.push_back(name);
        }
    } while (FindNextFileW(search, &found));
    FindClose(search);
    return groups;
}

// --- File Explorer integration -----------------------------------------------
//
// Groups are also listed in File Explorer's Desktop folder and pinned in its
// navigation pane while the mod runs. The entries are registered in the
// current user's registry so every program sees them, including File Explorer
// and the standard Open/Save file dialogs of other apps. To keep the real
// registry clean:
//   - Each group is a per-user shell instance object (CLSID) whose
//     TargetFolderPath points at the group folder. Its GUID is derived from the
//     lower-cased group name and carries the fixed {70310000-...} prefix.
//   - It is added to HKCU\...\Explorer\Desktop\NameSpace and pinned to the
//     navigation pane (System.IsPinnedToNameSpaceTree = 1).
//     System.HideOnDesktop = 1 and a value in HKCU\...\HideDesktopIcons\
//     NewStartPanel keep it off the desktop icon grid (only the mod's tile is
//     shown there).
//   - The registered GUIDs are tracked in Windhawk's storage for this user
//     (the old 1.0.10 HKCU tracking key is removed during cleanup). When a
//     group is renamed or deleted, its old entry is removed; when the mod is
//     disabled or unloaded, all its entries are removed. The next start
//     removes entries left by a previous crash, and the uninstaller removes
//     them too.
//
// In explorer.exe a small registry enumeration hook hides the physical Desktop
// folder child that Windows 11 26H2 adds to Desktop\NameSpace while "Show all
// folders" is enabled (it would show as a second Desktop entry without groups).

const WCHAR kFxGuidPrefix[] = L"{70310000-";
const std::wstring kFxClsidPath = L"Software\\Classes\\CLSID";
const std::wstring kFxNsPath =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Desktop\\NameSpace";
const std::wstring kFxHidePath =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\HideDesktopIcons\\NewStartPanel";
const std::wstring kFxLegacyTrackingPath =
    L"Software\\DesktopAppGroupsPlus\\ExplorerNamespace";
const std::wstring kFxNsHklmKernelPath =
    L"hklm\\software\\microsoft\\windows\\currentversion\\explorer\\desktop\\namespace";
// Windows 11 26H2 lists the physical Desktop folder as a namespace child of
// the Desktop root (HKLM\...\Explorer\Desktop\NameSpace\{B4BFCC3A-...}). With
// "Show all folders" on, Explorer shows that child as a second "Desktop" node,
// but it is a plain folder view and never lists namespace entries such as the
// mod's groups. Hide it in Explorer's navigation pane while "Show all folders"
// is on so the Desktop root (which has the groups) is the only Desktop entry.
const WCHAR kFxPhysicalDesktopGuid[] = L"{b4bfcc3a-db2c-424c-b029-7fe99a87c641}";
const WCHAR kFxShellInstanceClsid[] = L"{0E5AAE11-A475-4C5B-AB00-C66DE400274E}";

std::wstring LowerW(std::wstring value) {
    if (!value.empty()) {
        CharLowerBuffW(value.data(), (DWORD)value.size());
    }
    return value;
}

bool StartsWithW(const std::wstring& value, const WCHAR* prefix) {
    size_t length = wcslen(prefix);
    return value.size() >= length && value.compare(0, length, prefix) == 0;
}

bool EndsWithW(const std::wstring& value, const WCHAR* suffix) {
    size_t length = wcslen(suffix);
    return value.size() >= length && value.compare(value.size() - length, length, suffix) == 0;
}

// A stable GUID for a group name (two FNV-1a passes with a murmur-style
// finaliser). The fixed {70310000-...} prefix lets the mod recognise its own
// namespace entries without keeping a list of every GUID at hand.
std::wstring NamespaceGuidForGroup(const std::wstring& name) {
    std::wstring key = L"DesktopAppGroupsPlus\\";
    key += name;
    CharLowerBuffW(key.data(), (DWORD)key.size());
    auto hash = [](const std::wstring& text, unsigned long long seed) {
        unsigned long long h = seed;
        for (WCHAR ch : text) {
            h ^= (unsigned long long)ch;
            h *= 1099511628211ULL;
        }
        h ^= h >> 33;
        h *= 0xff51afd7ed558ccdULL;
        h ^= h >> 33;
        h *= 0xc4ceb9fe1a85ec53ULL;
        h ^= h >> 33;
        return h;
    };
    unsigned long long a = hash(key, 1469598103934665603ULL);
    unsigned long long b = hash(key + L"#ns", 1099511628211ULL);
    WCHAR buffer[64];
    swprintf_s(buffer, L"{70310000-%04x-%04x-%04x-%012llx}",
               (unsigned)((a >> 16) & 0xFFFFULL), (unsigned)((a >> 32) & 0xFFFFULL),
               (unsigned)((a >> 48) & 0xFFFFULL),
               (unsigned long long)(b & 0xFFFFFFFFFFFFULL));
    return buffer;
}

bool IsModGuid(const WCHAR* name) {
    if (!name || wcslen(name) != 38) {
        return false;
    }
    if (_wcsnicmp(name, kFxGuidPrefix, 10) != 0) {
        return false;
    }
    if (name[0] != L'{' || name[9] != L'-' || name[14] != L'-' || name[19] != L'-' ||
        name[24] != L'-' || name[37] != L'}') {
        return false;
    }
    for (int i = 10; i < 37; i++) {
        if (i == 14 || i == 19 || i == 24) {
            continue;
        }
        WCHAR c = name[i];
        if (!((c >= L'0' && c <= L'9') || (c >= L'a' && c <= L'f') ||
              (c >= L'A' && c <= L'F'))) {
            return false;
        }
    }
    return true;
}

// The icon File Explorer shows for a group's namespace entry: its generated
// group-icon-*.ico if present, otherwise the standard folder icon.
std::wstring NamespaceIconForGroup(const std::wstring& folderPath) {
    std::wstring resource = ReadGroupIniValue(folderPath, L".ShellClassInfo", L"IconResource");
    std::wstring iconPath = IconPathFromResourceValue(resource);
    if (!iconPath.empty()) {
        if (PathIsRelativeW(iconPath.c_str())) {
            iconPath = folderPath + L"\\" + iconPath;
        }
        if (GetFileAttributesW(iconPath.c_str()) != INVALID_FILE_ATTRIBUTES) {
            return FormatIconResourceValue(iconPath, 0);
        }
    }
    WCHAR windowsDir[MAX_PATH];
    if (GetWindowsDirectoryW(windowsDir, ARRAYSIZE(windowsDir))) {
        return std::wstring(windowsDir) + L"\\system32\\imageres.dll,-3";
    }
    return L"C:\\Windows\\system32\\imageres.dll,-3";
}

std::wstring Shell32Path() {
    WCHAR systemDir[MAX_PATH];
    if (GetSystemDirectoryW(systemDir, ARRAYSIZE(systemDir))) {
        return std::wstring(systemDir) + L"\\shell32.dll";
    }
    return L"C:\\Windows\\System32\\shell32.dll";
}

// ---- Per-user namespace registration ----------------------------------------

bool OpenRegKeyForWrite(HKEY root, const std::wstring& sub, HKEY* out) {
    return RegCreateKeyExW(root, sub.c_str(), 0, nullptr, 0,
                           KEY_QUERY_VALUE | KEY_SET_VALUE, nullptr, out,
                           nullptr) == ERROR_SUCCESS;
}

// Writes a value only if it differs, so repeated tile syncs don't churn the
// registry. Sets *changed when a value was actually written.
bool SetRegValueInKey(HKEY key, const WCHAR* name, DWORD type, const void* data,
                      DWORD size, bool* changed) {
    DWORD currentType = 0;
    DWORD currentSize = 0;
    if (RegQueryValueExW(key, name, nullptr, &currentType, nullptr, &currentSize) ==
            ERROR_SUCCESS &&
        currentType == type && currentSize == size) {
        std::vector<BYTE> current(size ? size : 1);
        if (RegQueryValueExW(key, name, nullptr, nullptr, current.data(), &currentSize) ==
                ERROR_SUCCESS &&
            memcmp(current.data(), data, size) == 0) {
            return true;
        }
    }
    LSTATUS status = RegSetValueExW(key, name, 0, type, (const BYTE*)data, size);
    if (status != ERROR_SUCCESS) {
        return false;
    }
    if (changed) {
        *changed = true;
    }
    return true;
}

bool SetRegStringInKey(HKEY key, const WCHAR* name, const std::wstring& value,
                       bool* changed) {
    return SetRegValueInKey(key, name, REG_SZ, value.c_str(),
                            (DWORD)((value.size() + 1) * sizeof(WCHAR)), changed);
}

bool SetRegDwordInKey(HKEY key, const WCHAR* name, DWORD value, bool* changed) {
    return SetRegValueInKey(key, name, REG_DWORD, &value, sizeof(value), changed);
}

// Writes one group's shell instance object, namespace entry and hide value.
// All strings are REG_SZ so a group name or path containing %...% is never
// expanded as an environment variable.
bool WriteNamespaceRegistration(const std::wstring& guid, const std::wstring& name,
                                const std::wstring& folderPath, const std::wstring& icon,
                                DWORD sortIndex, bool* changed) {
    bool ok = true;
    auto str = [&](HKEY key, const WCHAR* valueName, const std::wstring& value) {
        if (!SetRegStringInKey(key, valueName, value, changed)) {
            ok = false;
        }
    };
    auto dword = [&](HKEY key, const WCHAR* valueName, DWORD value) {
        if (!SetRegDwordInKey(key, valueName, value, changed)) {
            ok = false;
        }
    };
    auto open = [&](const std::wstring& sub) -> HKEY {
        HKEY key = nullptr;
        if (!OpenRegKeyForWrite(HKEY_CURRENT_USER, sub, &key)) {
            ok = false;
            return nullptr;
        }
        return key;
    };

    std::wstring clsid = kFxClsidPath + L"\\" + guid;
    HKEY key = open(clsid);
    if (key) {
        str(key, nullptr, name);
        dword(key, L"System.IsPinnedToNameSpaceTree", 1);
        // Windows 11 26H2 checks this per-item property before the hide list.
        dword(key, L"System.HideOnDesktop", 1);
        dword(key, L"SortOrderIndex", sortIndex);
        RegCloseKey(key);
    }
    key = open(clsid + L"\\DefaultIcon");
    if (key) {
        str(key, nullptr, icon);
        RegCloseKey(key);
    }
    key = open(clsid + L"\\InProcServer32");
    if (key) {
        str(key, nullptr, Shell32Path());
        RegCloseKey(key);
    }
    key = open(clsid + L"\\Instance");
    if (key) {
        str(key, L"CLSID", kFxShellInstanceClsid);
        RegCloseKey(key);
    }
    key = open(clsid + L"\\Instance\\InitPropertyBag");
    if (key) {
        dword(key, L"Attributes", 0x11);
        str(key, L"TargetFolderPath", folderPath);
        RegCloseKey(key);
    }
    key = open(clsid + L"\\ShellFolder");
    if (key) {
        dword(key, L"FolderValueFlags", 0x28);
        dword(key, L"Attributes", 0xF080004D);
        RegCloseKey(key);
    }
    key = open(kFxNsPath + L"\\" + guid);
    if (key) {
        str(key, nullptr, name);
        RegCloseKey(key);
    }
    key = open(kFxHidePath);
    if (key) {
        dword(key, guid.c_str(), 1);
        RegCloseKey(key);
    }
    return ok;
}

void RemoveNamespaceRegistration(const std::wstring& guid) {
    RegDeleteTreeW(HKEY_CURRENT_USER, (kFxClsidPath + L"\\" + guid).c_str());
    RegDeleteTreeW(HKEY_CURRENT_USER, (kFxNsPath + L"\\" + guid).c_str());
    HKEY hide = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kFxHidePath.c_str(), 0, KEY_SET_VALUE, &hide) ==
        ERROR_SUCCESS) {
        RegDeleteValueW(hide, guid.c_str());
        RegCloseKey(hide);
    }
}

std::vector<std::wstring> ListValueNames(HKEY root, const std::wstring& sub) {
    std::vector<std::wstring> names;
    HKEY key = nullptr;
    if (RegOpenKeyExW(root, sub.c_str(), 0, KEY_READ, &key) != ERROR_SUCCESS) {
        return names;
    }
    for (DWORD index = 0;; index++) {
        WCHAR buffer[512];
        DWORD length = ARRAYSIZE(buffer);
        LSTATUS status = RegEnumValueW(key, index, buffer, &length, nullptr, nullptr,
                                       nullptr, nullptr);
        if (status == ERROR_NO_MORE_ITEMS) {
            break;
        }
        if (status == ERROR_SUCCESS) {
            names.emplace_back(buffer, length);
        } else if (status != ERROR_MORE_DATA) {
            break;
        }
    }
    RegCloseKey(key);
    return names;
}

std::vector<std::wstring> ListModGuidsInSubKeys(HKEY root, const std::wstring& sub) {
    std::vector<std::wstring> guids;
    HKEY key = nullptr;
    if (RegOpenKeyExW(root, sub.c_str(), 0, KEY_READ, &key) != ERROR_SUCCESS) {
        return guids;
    }
    for (DWORD index = 0;; index++) {
        WCHAR buffer[256];
        DWORD length = ARRAYSIZE(buffer);
        LSTATUS status =
            RegEnumKeyExW(key, index, buffer, &length, nullptr, nullptr, nullptr, nullptr);
        if (status == ERROR_NO_MORE_ITEMS) {
            break;
        }
        if (status == ERROR_SUCCESS) {
            if (IsModGuid(buffer)) {
                guids.push_back(LowerW(buffer));
            }
        } else if (status != ERROR_MORE_DATA) {
            break;
        }
    }
    RegCloseKey(key);
    return guids;
}

const WCHAR kFxStorageTrackingName[] = L"ExplorerNamespace";

std::vector<std::wstring> ReadTrackedGuids() {
    std::wstring text;
    {
        std::lock_guard<std::mutex> lock(g_storageLock);
        bool found = false;
        std::wstring name = UserValueName(kFxStorageTrackingName);
        text = ReadLongStoredText(name, &found);
        if (!found) {
            // 1.0.10/1.0.11 kept the list as one plain value.
            text = ReadStoredText(name);
        }
    }
    std::vector<std::wstring> guids;
    for (size_t start = 0; start < text.size();) {
        size_t end = text.find(L'|', start);
        if (end == std::wstring::npos) {
            end = text.size();
        }
        std::wstring guid = text.substr(start, end - start);
        if (IsModGuid(guid.c_str())) {
            guids.push_back(LowerW(guid));
        }
        start = end + 1;
    }
    return guids;
}

void WriteTrackedGuids(const std::vector<std::wstring>& guids) {
    std::wstring text;
    for (const std::wstring& guid : guids) {
        if (!text.empty()) {
            text.push_back(L'|');
        }
        text += guid;
    }
    std::lock_guard<std::mutex> lock(g_storageLock);
    std::wstring name = UserValueName(kFxStorageTrackingName);
    if (text.empty()) {
        DeleteLongStoredText(name);
        Wh_DeleteValue(name.c_str());
    } else if (WriteLongStoredText(name, text)) {
        // The plain 1.0.11 value is superseded by the long (piece) value.
        Wh_DeleteValue(name.c_str());
    } else {
        Wh_Log(L"Couldn't save the Explorer namespace tracking list");
    }
}

bool IsTargetFolderInGroupsRoot(const std::wstring& folderPath) {
    std::wstring root = LowerW(GetGroupsRootPath());
    while (!root.empty() && (root.back() == L'\\' || root.back() == L'/')) {
        root.pop_back();
    }
    if (root.empty()) {
        return false;
    }
    std::wstring target = LowerW(folderPath);
    while (!target.empty() && (target.back() == L'\\' || target.back() == L'/')) {
        target.pop_back();
    }
    if (target.size() <= root.size() + 1 ||
        target.compare(0, root.size(), root) != 0 || target[root.size()] != L'\\') {
        return false;
    }
    std::wstring rest = target.substr(root.size() + 1);
    // Must be exactly one folder directly under the groups root: reject "..",
    // ".", embedded separators and drive/stream tricks.
    if (rest.empty() || rest == L"." || rest == L".." ||
        rest.find_first_of(L"\\/:") != std::wstring::npos) {
        return false;
    }
    return true;
}

// True if the CLSID key exists and its TargetFolderPath points into the mod's
// groups root. Used before deleting an orphaned {70310000-...} entry that is
// not in the tracking list, so an unrelated key with the same prefix is kept.
bool IsOurNamespaceRegistration(const std::wstring& guid) {
    HKEY key = nullptr;
    std::wstring sub =
        kFxClsidPath + L"\\" + guid + L"\\Instance\\InitPropertyBag";
    if (RegOpenKeyExW(HKEY_CURRENT_USER, sub.c_str(), 0, KEY_QUERY_VALUE, &key) !=
        ERROR_SUCCESS) {
        return false;
    }
    WCHAR buffer[1024] = L"";
    DWORD size = sizeof(buffer);
    DWORD type = 0;
    bool ours = false;
    if (RegQueryValueExW(key, L"TargetFolderPath", nullptr, &type, (LPBYTE)buffer, &size) ==
            ERROR_SUCCESS &&
        type == REG_SZ && size >= sizeof(WCHAR)) {
        buffer[ARRAYSIZE(buffer) - 1] = L'\0';
        ours = IsTargetFolderInGroupsRoot(buffer);
    }
    RegCloseKey(key);
    return ours;
}

void RemoveLegacyTrackingKey() {
    RegDeleteTreeW(HKEY_CURRENT_USER, kFxLegacyTrackingPath.c_str());
    RegDeleteKeyW(HKEY_CURRENT_USER, L"Software\\DesktopAppGroupsPlus");
}

// Removes every mod-owned entry whose GUID is not in "keep". The GUID list is
// kept in Windhawk's storage (plus the old 1.0.10 HKCU tracking key while it
// exists). When scanAll is true, also finds orphaned entries that aren't in
// either list (left by an earlier crash), but only deletes them if their
// CLSID's TargetFolderPath points into the mod's groups root. Returns true if
// anything was removed.
bool CleanupNamespaceEntries(const std::set<std::wstring>& keep, bool scanAll) {
    std::set<std::wstring> tracked;
    for (const std::wstring& guid : ReadTrackedGuids()) {
        tracked.insert(guid);
    }
    for (const std::wstring& value :
         ListValueNames(HKEY_CURRENT_USER, kFxLegacyTrackingPath)) {
        if (IsModGuid(value.c_str())) {
            tracked.insert(LowerW(value));
        }
    }
    std::set<std::wstring> candidates = tracked;
    if (scanAll) {
        for (const std::wstring& guid :
             ListModGuidsInSubKeys(HKEY_CURRENT_USER, kFxNsPath)) {
            candidates.insert(guid);
        }
        for (const std::wstring& value :
             ListValueNames(HKEY_CURRENT_USER, kFxHidePath)) {
            if (IsModGuid(value.c_str())) {
                candidates.insert(LowerW(value));
            }
        }
        for (const std::wstring& guid :
             ListModGuidsInSubKeys(HKEY_CURRENT_USER, kFxClsidPath)) {
            candidates.insert(guid);
        }
    }
    std::set<std::wstring> remove;
    for (const std::wstring& guid : candidates) {
        if (keep.count(guid)) {
            continue;
        }
        if (tracked.count(guid) || IsOurNamespaceRegistration(guid)) {
            remove.insert(guid);
        }
    }
    for (const std::wstring& guid : remove) {
        RemoveNamespaceRegistration(guid);
    }
    if (!remove.empty()) {
        Wh_Log(L"File Explorer integration: removed %d old namespace entr%s",
               (int)remove.size(), remove.size() == 1 ? L"y" : L"ies");
    }
    RemoveLegacyTrackingKey();
    return !remove.empty();
}

// ---- Registry read hook: hide the duplicate physical Desktop entry --------

using NtQueryKey_t = LONG(NTAPI*)(HANDLE, int, PVOID, ULONG, PULONG);
NtQueryKey_t g_fxNtQueryKey = nullptr;

SRWLOCK g_fxHandlesLock = SRWLOCK_INIT;
struct FxTrackedKeyState {
    bool showAllFolders = false;
    bool hasHidden = false;
    DWORD hiddenIndex = 0;
};
std::map<HKEY, FxTrackedKeyState> g_fxNsHandles;
volatile LONG g_fxTrackedCount = 0;
volatile bool g_fxFilterEnabled = false;

// Cheap test on a sub key before doing any real work.
bool MightBeOurs(const WCHAR* sub) {
    return sub && *sub && StrStrIW(sub, L"namespace") != nullptr;
}

std::wstring NormalizeKeyPath(std::wstring k) {
    auto cut = [&](const std::wstring& prefix, const std::wstring& to) {
        if (k.compare(0, prefix.size(), prefix) == 0 &&
            (k.size() == prefix.size() || k[prefix.size()] == L'\\')) {
            k = to + k.substr(prefix.size());
            return true;
        }
        return false;
    };
    if (cut(L"\\registry\\machine\\software\\classes", L"classes")) return k;
    if (cut(L"\\registry\\machine", L"hklm")) return k;
    if (k.compare(0, 15, L"\\registry\\user\\") == 0) {
        size_t sidEnd = k.find(L'\\', 15);
        std::wstring sid =
            k.substr(15, sidEnd == std::wstring::npos ? std::wstring::npos : sidEnd - 15);
        std::wstring rest = sidEnd == std::wstring::npos ? L"" : k.substr(sidEnd);
        if (EndsWithW(sid, L"_classes")) return L"classes" + rest;
        k = L"hkcu" + rest;
    }
    if (cut(L"hkcu\\software\\classes", L"classes")) return k;
    if (cut(L"hklm\\software\\classes", L"classes")) return k;
    return StartsWithW(k, L"classes") || StartsWithW(k, L"hkcu") || StartsWithW(k, L"hklm")
               ? k
               : std::wstring();
}

std::wstring FxKeyPath(HKEY h) {
    if (h == HKEY_CLASSES_ROOT) return L"classes";
    if (h == HKEY_CURRENT_USER) return L"hkcu";
    if (h == HKEY_LOCAL_MACHINE) return L"hklm";
    if (!g_fxNtQueryKey || ((ULONG_PTR)h & 0x80000000) == 0x80000000) {
        return {};
    }
    alignas(8) BYTE buffer[4096];
    ULONG length = 0;
    if (g_fxNtQueryKey(h, 3 /* KeyNameInformation */, buffer, sizeof(buffer), &length) < 0) {
        return {};
    }
    ULONG nameLength = *(ULONG*)buffer;
    if (nameLength > sizeof(buffer) - sizeof(ULONG)) {
        return {};
    }
    return NormalizeKeyPath(LowerW(std::wstring((WCHAR*)(buffer + sizeof(ULONG)),
                                                nameLength / sizeof(WCHAR))));
}

std::wstring JoinKeyPath(const std::wstring& base, const WCHAR* sub) {
    if (base.empty()) {
        return {};
    }
    std::wstring s = sub ? LowerW(sub) : L"";
    while (!s.empty() && s[0] == L'\\') s.erase(0, 1);
    while (!s.empty() && s.back() == L'\\') s.pop_back();
    return NormalizeKeyPath(s.empty() ? base : base + L"\\" + s);
}

using RegOpenKeyExW_t = decltype(&RegOpenKeyExW);
RegOpenKeyExW_t RegOpenKeyExW_Original;
using RegCloseKey_t = decltype(&RegCloseKey);
RegCloseKey_t RegCloseKey_Original;
using RegEnumKeyExW_t = decltype(&RegEnumKeyExW);
RegEnumKeyExW_t RegEnumKeyExW_Original;
using RegQueryInfoKeyW_t = decltype(&RegQueryInfoKeyW);
RegQueryInfoKeyW_t RegQueryInfoKeyW_Original;
using RegCreateKeyExW_t = decltype(&RegCreateKeyExW);
RegCreateKeyExW_t RegCreateKeyExW_Original;

// True while Explorer's "Show all folders" option is on
// (HKCU\...\Explorer\Advanced\NavPaneShowAllFolders = 1).
bool ShowAllFoldersEnabled() {
    if (!RegOpenKeyExW_Original || !RegCloseKey_Original) {
        return false;
    }
    HKEY key = nullptr;
    if (RegOpenKeyExW_Original(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced", 0,
            KEY_QUERY_VALUE, &key) != ERROR_SUCCESS) {
        return false;
    }
    DWORD value = 0;
    DWORD size = sizeof(value);
    DWORD type = 0;
    LSTATUS status = RegQueryValueExW(key, L"NavPaneShowAllFolders", nullptr, &type,
                                      (LPBYTE)&value, &size);
    RegCloseKey_Original(key);
    return status == ERROR_SUCCESS && type == REG_DWORD && size == sizeof(value) &&
           value != 0;
}

// Position of a sub key in the key's enumeration order, or false if absent.
bool FindSubKeyIndex(HKEY key, const WCHAR* name, DWORD* index) {
    if (!RegEnumKeyExW_Original) {
        return false;
    }
    WCHAR buffer[256];
    for (DWORD i = 0;; i++) {
        DWORD length = ARRAYSIZE(buffer);
        LSTATUS status =
            RegEnumKeyExW_Original(key, i, buffer, &length, nullptr, nullptr, nullptr, nullptr);
        if (status == ERROR_MORE_DATA) {
            continue;
        }
        if (status != ERROR_SUCCESS) {
            return false;
        }
        if (_wcsicmp(buffer, name) == 0) {
            *index = i;
            return true;
        }
    }
}

// Work out once per opened key whether the physical Desktop entry is present
// and should be skipped, so enumeration doesn't re-read the setting or
// re-scan the key for every index.
void TrackHandle(HKEY h) {
    FxTrackedKeyState state;
    state.showAllFolders = ShowAllFoldersEnabled();
    if (state.showAllFolders) {
        state.hasHidden = FindSubKeyIndex(h, kFxPhysicalDesktopGuid, &state.hiddenIndex);
    }
    AcquireSRWLockExclusive(&g_fxHandlesLock);
    g_fxNsHandles[h] = state;
    g_fxTrackedCount = (LONG)g_fxNsHandles.size();
    ReleaseSRWLockExclusive(&g_fxHandlesLock);
}

// Info for an HKLM Desktop\NameSpace key opened through the hooks, or false.
bool GetTrackedState(HKEY h, FxTrackedKeyState* state) {
    if (!g_fxTrackedCount) {
        return false;
    }
    bool found = false;
    AcquireSRWLockShared(&g_fxHandlesLock);
    auto it = g_fxNsHandles.find(h);
    if (it != g_fxNsHandles.end()) {
        *state = it->second;
        found = true;
    }
    ReleaseSRWLockShared(&g_fxHandlesLock);
    return found && FxKeyPath(h) == kFxNsHklmKernelPath;
}

LSTATUS WINAPI RegOpenKeyExW_Hook(HKEY hKey, LPCWSTR sub, DWORD options, REGSAM sam,
                                  PHKEY result) {
    LSTATUS status = RegOpenKeyExW_Original(hKey, sub, options, sam, result);
    if (g_fxFilterEnabled && g_fileDialogsIntegration.load() && status == ERROR_SUCCESS &&
        result && sub && MightBeOurs(sub)) {
        std::wstring full = JoinKeyPath(FxKeyPath(hKey), sub);
        if (full == kFxNsHklmKernelPath) {
            TrackHandle(*result);
        }
    }
    return status;
}

LSTATUS WINAPI RegCreateKeyExW_Hook(HKEY hKey, LPCWSTR sub, DWORD reserved, LPWSTR cls,
                                    DWORD options, REGSAM sam,
                                    const LPSECURITY_ATTRIBUTES security, PHKEY result,
                                    LPDWORD disposition) {
    LSTATUS status = RegCreateKeyExW_Original(hKey, sub, reserved, cls, options, sam,
                                              security, result, disposition);
    if (g_fxFilterEnabled && g_fileDialogsIntegration.load() && status == ERROR_SUCCESS &&
        result && sub && MightBeOurs(sub)) {
        std::wstring full = JoinKeyPath(FxKeyPath(hKey), sub);
        if (full == kFxNsHklmKernelPath) {
            TrackHandle(*result);
        }
    }
    return status;
}

LSTATUS WINAPI RegCloseKey_Hook(HKEY hKey) {
    if (g_fxFilterEnabled && g_fxTrackedCount) {
        AcquireSRWLockExclusive(&g_fxHandlesLock);
        if (g_fxNsHandles.erase(hKey)) {
            g_fxTrackedCount = (LONG)g_fxNsHandles.size();
        }
        ReleaseSRWLockExclusive(&g_fxHandlesLock);
    }
    return RegCloseKey_Original(hKey);
}

// On the real HKLM NameSpace key, skips the physical Desktop folder item while
// "Show all folders" is on, so Explorer doesn't list a second Desktop without
// the groups.
LSTATUS WINAPI RegEnumKeyExW_Hook(HKEY hKey, DWORD index, LPWSTR name, LPDWORD nameLen,
                                  LPDWORD reserved, LPWSTR cls, LPDWORD clsLen,
                                  PFILETIME lastWrite) {
    FxTrackedKeyState state;
    if (g_fxFilterEnabled && g_fileDialogsIntegration.load() &&
        GetTrackedState(hKey, &state) && state.showAllFolders && state.hasHidden &&
        index >= state.hiddenIndex) {
        index++;
    }
    return RegEnumKeyExW_Original(hKey, index, name, nameLen, reserved, cls, clsLen,
                                  lastWrite);
}

LSTATUS WINAPI RegQueryInfoKeyW_Hook(HKEY hKey, LPWSTR cls, LPDWORD clsLen, LPDWORD reserved,
                                     LPDWORD subKeys, LPDWORD maxSubKeyLen, LPDWORD maxClassLen,
                                     LPDWORD values, LPDWORD maxValueNameLen, LPDWORD maxValueLen,
                                     LPDWORD securityLen, PFILETIME lastWrite) {
    LSTATUS status = RegQueryInfoKeyW_Original(hKey, cls, clsLen, reserved, subKeys,
                                               maxSubKeyLen, maxClassLen, values,
                                               maxValueNameLen, maxValueLen, securityLen,
                                               lastWrite);
    FxTrackedKeyState state;
    if (status == ERROR_SUCCESS && g_fxFilterEnabled && subKeys &&
        g_fileDialogsIntegration.load() && GetTrackedState(hKey, &state) &&
        state.showAllFolders && state.hasHidden && *subKeys > 0) {
        (*subKeys)--;
    }
    return status;
}

FARPROC KernelBaseFunction(const char* name) {
    HMODULE module = GetModuleHandleW(L"kernelbase.dll");
    FARPROC proc = module ? GetProcAddress(module, name) : nullptr;
    if (!proc) {
        module = GetModuleHandleW(L"advapi32.dll");
        if (module) {
            proc = GetProcAddress(module, name);
        }
    }
    return proc;
}

template <typename T>
bool HookKernelBase(const char* name, T hook, T* original) {
    T target = (T)(void*)KernelBaseFunction(name);
    if (!target || !WindhawkUtils::SetFunctionHook(target, hook, original)) {
        Wh_Log(L"File Explorer integration: couldn't hook %S", name);
        return false;
    }
    return true;
}

// ---- Sync, notifications and lifecycle ------------------------------------

void NotifyDesktopChanged() {
    PIDLIST_ABSOLUTE desktop = nullptr;
    if (SUCCEEDED(SHGetSpecialFolderLocation(nullptr, CSIDL_DESKTOP, &desktop))) {
        SHChangeNotify(SHCNE_UPDATEDIR, SHCNF_IDLIST | SHCNF_FLUSHNOWAIT, desktop, nullptr);
        CoTaskMemFree(desktop);
    }
}

// True if this explorer.exe shows the shell (taskbar, desktop) or folder
// windows. The short-lived explorer.exe instances started by menu verbs only
// own hidden helper windows, so they're excluded.
BOOL CALLBACK FindShellWindowProc(HWND window, LPARAM param) {
    DWORD pid = 0;
    GetWindowThreadProcessId(window, &pid);
    if (pid != GetCurrentProcessId()) {
        return TRUE;
    }
    WCHAR cls[64];
    if (!GetClassNameW(window, cls, ARRAYSIZE(cls))) {
        return TRUE;
    }
    bool shell = _wcsicmp(cls, L"Shell_TrayWnd") == 0 || _wcsicmp(cls, L"Progman") == 0 ||
                 (_wcsicmp(cls, L"CabinetWClass") == 0 && IsWindowVisible(window));
    if (!shell) {
        return TRUE;
    }
    *(bool*)param = true;
    return FALSE;
}

bool HasShellWindows() {
    bool found = false;
    EnumWindows(FindShellWindowProc, (LPARAM)&found);
    return found;
}

// True if this explorer.exe owns the taskbar/desktop (as opposed to a folder
// window in a separate process). Unlike HasShellWindows, folder windows don't
// count.
BOOL CALLBACK FindDesktopShellProc(HWND window, LPARAM param) {
    DWORD pid = 0;
    GetWindowThreadProcessId(window, &pid);
    if (pid != GetCurrentProcessId()) {
        return TRUE;
    }
    WCHAR cls[64];
    if (!GetClassNameW(window, cls, ARRAYSIZE(cls))) {
        return TRUE;
    }
    if (_wcsicmp(cls, L"Shell_TrayWnd") != 0 && _wcsicmp(cls, L"Progman") != 0) {
        return TRUE;
    }
    *(bool*)param = true;
    return FALSE;
}

bool HasDesktopShell() {
    bool found = false;
    EnumWindows(FindDesktopShellProc, (LPARAM)&found);
    return found;
}

void FxNotifyIfChanged(bool changed) {
    if (changed && HasShellWindows()) {
        SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST | SHCNF_FLUSHNOWAIT, nullptr, nullptr);
        NotifyDesktopChanged();
    }
}

std::mutex g_fxSyncLock;
bool g_fxOwner = false;  // True in the explorer.exe that owns the desktop.
bool g_fxOrphanScanDone = false;

// Called from SyncGroupTiles (desktop thread) whenever the groups change.
// Keeps the per-user namespace registrations in line with the groups.
void SyncExplorerNamespace(const std::wstring& groupsRoot,
                           const std::vector<std::wstring>& groups) {
    std::lock_guard<std::mutex> lock(g_fxSyncLock);
    // Wh_ModUninit sets g_stopping before it takes this lock. Checking it here
    // closes the race where a tile sync already past its own g_stopping check
    // would re-create the entries after UninitExplorerIntegration removed them.
    if (g_stopping.load()) {
        return;
    }
    g_fxOwner = true;
    if (!g_fileDialogsIntegration.load()) {
        std::set<std::wstring> none;
        bool changed = CleanupNamespaceEntries(none, true);
        if (!ReadTrackedGuids().empty()) {
            WriteTrackedGuids({});
        }
        FxNotifyIfChanged(changed);
        return;
    }
    struct Node {
        std::wstring guid;
        std::wstring name;
        std::wstring path;
        std::wstring icon;
    };
    std::vector<Node> nodes;
    std::set<std::wstring> wanted;
    for (const std::wstring& name : groups) {
        Node node;
        node.guid = NamespaceGuidForGroup(name);
        node.name = name;
        node.path = groupsRoot + L"\\" + name;
        node.icon = NamespaceIconForGroup(node.path);
        wanted.insert(node.guid);
        nodes.push_back(std::move(node));
    }
    bool changed = CleanupNamespaceEntries(wanted, !g_fxOrphanScanDone);
    g_fxOrphanScanDone = true;
    DWORD sortIndex = 0x42;
    for (const Node& node : nodes) {
        if (!WriteNamespaceRegistration(node.guid, node.name, node.path, node.icon,
                                        sortIndex++, &changed)) {
            Wh_Log(L"File Explorer integration: couldn't register \"%s\"",
                   node.name.c_str());
        }
    }
    std::vector<std::wstring> guids;
    for (const Node& node : nodes) {
        guids.push_back(node.guid);
    }
    if (ReadTrackedGuids() != guids) {
        WriteTrackedGuids(guids);
    }
    FxNotifyIfChanged(changed);
}

// Previous versions kept a private registry hive per Explorer process in the
// mod's storage (<user>-groups-<pid>.hiv plus transaction logs). Namespace
// entries now live directly in the current user's registry, so remove those
// leftover hive files.
void CleanupLegacyHiveFiles() {
    WCHAR storage[MAX_PATH];
    if (!Wh_GetModStoragePath(storage, ARRAYSIZE(storage))) {
        return;
    }
    std::wstring pattern = std::wstring(storage) + L"\\*-groups-*.hiv*";
    WIN32_FIND_DATAW found;
    HANDLE search = FindFirstFileW(pattern.c_str(), &found);
    if (search == INVALID_HANDLE_VALUE) {
        return;
    }
    int removed = 0;
    do {
        if (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            continue;
        }
        std::wstring path = std::wstring(storage) + L"\\" + found.cFileName;
        if (DeleteFileW(path.c_str())) {
            removed++;
        }
    } while (FindNextFileW(search, &found));
    FindClose(search);
    if (removed) {
        Wh_Log(L"File Explorer integration: removed %d old hive file(s)", removed);
    }
}

// Called from Wh_ModInit (in every explorer.exe process). Never fails the mod:
// if the duplicate-Desktop filter can't be installed, the registry entries
// still work in every app.
void InitExplorerIntegration() {
    CleanupLegacyHiveFiles();
    g_fxNtQueryKey = (NtQueryKey_t)(void*)GetProcAddress(GetModuleHandleW(L"ntdll.dll"),
                                                         "NtQueryKey");
    if (!g_fxNtQueryKey) {
        Wh_Log(L"File Explorer integration: NtQueryKey not found");
        return;
    }
    bool ok = HookKernelBase("RegOpenKeyExW", RegOpenKeyExW_Hook, &RegOpenKeyExW_Original) &&
              HookKernelBase("RegCloseKey", RegCloseKey_Hook, &RegCloseKey_Original) &&
              HookKernelBase("RegEnumKeyExW", RegEnumKeyExW_Hook, &RegEnumKeyExW_Original) &&
              HookKernelBase("RegQueryInfoKeyW", RegQueryInfoKeyW_Hook,
                             &RegQueryInfoKeyW_Original);
    if (ok) {
        g_fxFilterEnabled = true;
        Wh_Log(L"File Explorer integration: ready");
    } else {
        Wh_Log(L"File Explorer integration: duplicate Desktop filter unavailable");
    }
}

// Called from Wh_ModUninit: when the mod is disabled or unloaded, remove the
// namespace entries owned by the desktop process and let the shell refresh.
void UninitExplorerIntegration() {
    bool hadEntries = false;
    {
        std::lock_guard<std::mutex> lock(g_fxSyncLock);
        if (!g_fxOwner && !HasDesktopShell()) {
            return;
        }
        g_fxOwner = false;
        std::set<std::wstring> none;
        hadEntries = CleanupNamespaceEntries(none, true);
        if (!ReadTrackedGuids().empty()) {
            WriteTrackedGuids({});
        }
    }
    if (hadEntries) {
        FxNotifyIfChanged(true);
    }
}

// --- Creating a group --------------------------------------------------------
//
// The icon is drawn *before* the group appears, so it never shows up as a
// plain folder first:
//
//   1. Create the folder, hidden.
//   2. Draw its icon from the apps, while they're still on the desktop.
//   3. Move the apps in.
//   4. Mark it as a group and unhide it. It appears looking like a group.
//
// The apps keep their file names when they move, so the icon's fingerprint
// still matches afterwards and the group watcher won't redraw it.

// Takes flags off a file or folder, such as hidden or read-only.
void RemoveAttributes(const std::wstring& path, DWORD attributesToRemove) {
    DWORD attributes = GetFileAttributesW(path.c_str());
    if (attributes == INVALID_FILE_ATTRIBUTES) {
        return;
    }
    attributes &= ~(attributesToRemove | FILE_ATTRIBUTE_DIRECTORY);
    SetFileAttributesW(path.c_str(), attributes ? attributes : FILE_ATTRIBUTE_NORMAL);
}

// Tidies up a half-made group after something went wrong: our own files, then
// the folder if it's empty. If some apps did get moved in, the folder stays
// in the groups root (with its hidden/read-only flags cleared), so the files
// remain reachable.
void CleanUpFailedGroup(const std::wstring& groupPath) {
    ForgetStoredGroup(GroupIdOf(groupPath));  // Its icon details, if any were saved.

    WIN32_FIND_DATAW found;
    HANDLE search = FindFirstFileW((groupPath + L"\\*").c_str(), &found);
    if (search != INVALID_HANDLE_VALUE) {
        do {
            std::wstring name = found.cFileName;
            if (_wcsicmp(name.c_str(), L"desktop.ini") == 0 ||
                _wcsnicmp(name.c_str(), kIconFilePrefix, wcslen(kIconFilePrefix)) == 0) {
                std::wstring path = groupPath + L"\\" + name;
                SetFileAttributesW(path.c_str(), FILE_ATTRIBUTE_NORMAL);
                DeleteFileW(path.c_str());
            }
        } while (FindNextFileW(search, &found));
        FindClose(search);
    }
    RemoveAttributes(groupPath, FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_READONLY);
    if (!RemoveDirectoryW(groupPath.c_str())) {
        Wh_Log(L"Kept \"%s\" because some files were moved into it", groupPath.c_str());
    }
}

void RequestGroupCheck(const std::wstring& folderPath);  // In section 7.

// Creates a new, uniquely named folder directly inside the groups root:
// "base", "base (2)", "base (3)" and so on. Shared by group creation and the
// desktop "New -> App Group" helper.
std::wstring CreateUniqueGroupFolder(const std::wstring& baseName) {
    std::wstring groupsRoot = GetGroupsRootPath();
    if (groupsRoot.empty()) {
        return L"";
    }
    for (int number = 1; number < 100; number++) {
        std::wstring candidate = groupsRoot + L"\\" + baseName;
        if (number > 1) {
            candidate += L" (" + std::to_wstring(number) + L")";
        }
        if (CreateDirectoryW(candidate.c_str(), nullptr)) {
            return candidate;
        }
        if (GetLastError() != ERROR_ALREADY_EXISTS) {
            break;
        }
    }
    return L"";
}

bool CreateGroup(const std::vector<DesktopItem>& items, std::wstring* groupPathOut) {
    std::wstring groupsRoot = GetGroupsRootPath();
    if (groupsRoot.empty() || !EnsureGroupsRootExists()) {
        Wh_Log(L"Couldn't find where to keep groups");
        return false;
    }

    // 1. Create "New group" (in the mod's language), or "New group (2)" if
    //    that name is taken, etc., and hide it while we set it up.
    std::wstring groupPath = CreateUniqueGroupFolder(Tr(Text::NewGroup));
    if (groupPath.empty()) {
        Wh_Log(L"Couldn't create the group folder");
        return false;
    }
    SetFileAttributesW(groupPath.c_str(), FILE_ATTRIBUTE_HIDDEN);

    // Note the folder in the mod's storage until it's finished. If Explorer
    // stops before then (say it crashes while Windows is asking for
    // permission), the folder would be left hidden with some shortcuts
    // already in it. At the next start, RecoverUnfinishedGroup finds this note
    // and puts things right.
    StoreText(L"UnfinishedGroup", groupPath.c_str());
    Wh_Log(L"Created \"%s\"", groupPath.c_str());

    // 2. Draw the icon from the apps where they are now, in the same order
    //    the popup will show them. If this fails, carry on: the group watcher
    //    will draw it a moment later instead.
    std::vector<GroupEntry> apps;
    for (const DesktopItem& item : items) {
        apps.push_back({item.name, item.path});
    }
    std::sort(apps.begin(), apps.end(), [](const GroupEntry& a, const GroupEntry& b) {
        return StrCmpLogicalW(a.name.c_str(), b.name.c_str()) < 0;
    });
    ApplyGroupIcon(groupPath, apps);

    // 3. Move the apps in using IFileOperation, the same engine Explorer uses
    //    when you move files yourself. It handles undo (Ctrl+Z), OneDrive,
    //    and asks for permission if a shortcut belongs to all users.
    ComPtr<IFileOperation> operation;
    ComPtr<IShellItem> destination;
    if (FAILED(CoCreateInstance(CLSID_FileOperation, nullptr, CLSCTX_ALL,
                                IID_PPV_ARGS(&operation))) ||
        FAILED(SHCreateItemFromParsingName(groupPath.c_str(), nullptr,
                                           IID_PPV_ARGS(&destination)))) {
        Wh_Log(L"Couldn't start the file move");
        CleanUpFailedGroup(groupPath);
        DeleteStoredValue(L"UnfinishedGroup");
        return false;
    }

    operation->SetOperationFlags(FOF_ALLOWUNDO | FOF_NOCONFIRMMKDIR);

    for (const DesktopItem& item : items) {
        ComPtr<IShellItem> source;
        if (SUCCEEDED(SHCreateItemFromParsingName(item.path.c_str(), nullptr,
                                                  IID_PPV_ARGS(&source)))) {
            operation->MoveItem(source.Get(), destination.Get(), nullptr, nullptr);
        }
    }

    HRESULT result = operation->PerformOperations();
    BOOL aborted = FALSE;
    operation->GetAnyOperationsAborted(&aborted);

    if (FAILED(result) || aborted) {
        Wh_Log(L"The move didn't finish (error 0x%08X)", (unsigned)result);
        CleanUpFailedGroup(groupPath);
        DeleteStoredValue(L"UnfinishedGroup");
        return false;
    }

    // 4. Only mark it as a group once everything is safely inside (so the
    //    watcher never sees a "group" with one app mid-move and removes it),
    //    then unhide it.
    MarkAsGroup(groupPath);
    RemoveAttributes(groupPath, FILE_ATTRIBUTE_HIDDEN);
    *groupPathOut = groupPath;
    DeleteStoredValue(L"UnfinishedGroup");  // Finished.
    SHChangeNotify(SHCNE_UPDATEITEM, SHCNF_PATHW | SHCNF_FLUSHNOWAIT, groupPath.c_str(),
                   nullptr);

    // Have the group watcher look at the new group once it's complete. (It
    // also hears about the apps arriving, but that's before the group was
    // marked, so it might have skipped it.)
    RequestGroupCheck(groupPath);
    return true;
}

// ---- 7. Watching groups -----------------------------------------------------
//
// Group icons should update whenever a group's contents change, however that
// happens: our own drop, dragging something into a group, deleting something
// in an Explorer window...
//
// So a background thread asks Windows to report every file added, removed or
// renamed anywhere inside the groups root folder (ReadDirectoryChangesW). When
// something changes inside a group, it waits until things have been quiet
// for 100 ms (one drop can cause several changes within a few
// milliseconds), then checks that group once.
//
// Writing a new icon file counts as a change too, so icon files are ignored.
// Otherwise each new icon would trigger another new icon, forever.
//
// Like Start menu folders, a group that's down to one app is removed (unless
// that's turned off in the group settings). The app goes back on the desktop
// and the empty group is deleted.

HANDLE g_watcherThread = nullptr;
HANDLE g_watcherStopEvent = nullptr;

// Asking the watcher to check a group straight away.
//
// The watcher only hears about files being added, removed or renamed. Some
// changes, like saving a new app order, don't add or remove any file, so it
// never hears about those. Instead, the popup asks it directly with
// RequestGroupCheck.
//
// The popup and the watcher run on different threads, at the same time. If
// both used the list of requests at once, it could get corrupted. A "mutex"
// (mutual exclusion) prevents that: whoever holds the lock has the list to
// themselves, and the other waits a moment. Then an "event" wakes the watcher
// up, like a doorbell.
std::mutex g_checkRequestsLock;
std::vector<std::wstring> g_checkRequests;  // Group folder paths to check.
HANDLE g_watcherWakeEvent = nullptr;

void RequestGroupCheck(const std::wstring& folderPath) {
    if (!g_watcherWakeEvent) {
        return;  // The watcher isn't running.
    }
    {
        std::lock_guard<std::mutex> lock(g_checkRequestsLock);  // Released at "}".
        for (const std::wstring& pending : g_checkRequests) {
            if (_wcsicmp(pending.c_str(), folderPath.c_str()) == 0) {
                return;  // Already queued.
            }
        }
        g_checkRequests.push_back(folderPath);
    }
    SetEvent(g_watcherWakeEvent);
}

bool IsIconFile(const std::wstring& fileName) {
    return _wcsnicmp(fileName.c_str(), kIconFilePrefix, wcslen(kIconFilePrefix)) == 0;
}

// Removes a group with one app (or none) left. It only ever deletes the
// group's own hidden files (desktop.ini and the icon). If the folder holds
// anything else, like a subfolder or some other hidden file, the group is
// left alone rather than risk deleting something of yours.
void DissolveGroup(const std::wstring& folderPath,
                   const std::vector<GroupEntry>& entries) {
    ULONGLONG startTime = GetTickCount64();
    std::wstring id = GroupIdOf(folderPath);  // While the folder still exists.

    // Safety check: is everything in the folder either the last app, or one
    // of our own files?
    WIN32_FIND_DATAW found;
    HANDLE search = FindFirstFileW((folderPath + L"\\*").c_str(), &found);
    if (search == INVALID_HANDLE_VALUE) {
        return;
    }
    bool onlyExpectedFiles = true;
    size_t visibleFiles = 0;
    do {
        std::wstring name = found.cFileName;
        if (name == L"." || name == L"..") {
            continue;
        }
        bool isFolder = found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY;
        bool isHidden = found.dwFileAttributes & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM);
        bool isOurs = _wcsicmp(name.c_str(), L"desktop.ini") == 0 || IsIconFile(name);
        if (isFolder || (isHidden && !isOurs)) {
            onlyExpectedFiles = false;
        } else if (!isHidden) {
            visibleFiles++;
        }
    } while (FindNextFileW(search, &found));
    FindClose(search);

    // Also make sure nothing was added since we looked (visibleFiles should
    // match what CheckGroup saw).
    if (!onlyExpectedFiles || visibleFiles != entries.size()) {
        Wh_Log(L"Not removing \"%s\": it has other files in it", folderPath.c_str());
        return;
    }

    // Remember where the group is, so its last app can go there. Groups live
    // in the groups root, not on the Desktop, so first use the saved tile
    // position: aim a desktop icon cell at the centre of where the tile was.
    POINT groupPosition = {};
    bool knowPosition = false;
    POINT tileCenter;
    if (ReadTileCenter(folderPath, &tileCenter)) {
        UINT dpi = 96, dpiY = 96;
        GetDpiForMonitor(MonitorFromPoint(tileCenter, MONITOR_DEFAULTTONEAREST),
                         MDT_EFFECTIVE_DPI, &dpi, &dpiY);
        int cellW = MulDiv(76, (int)dpi, 96);
        int cellH = MulDiv(100, (int)dpi, 96);
        groupPosition = {tileCenter.x - cellW / 2, tileCenter.y - cellH / 2};
        knowPosition = true;
    } else {
        knowPosition = AskDesktopForPosition(folderPath, &groupPosition);
    }

    // Hide the group first and tell Explorer right away, so
    // it disappears from the desktop the moment removal starts, instead of
    // when Explorer eventually notices it's gone.
    DWORD originalAttributes = GetFileAttributesW(folderPath.c_str());
    SetFileAttributesW(folderPath.c_str(),
                       (originalAttributes & ~FILE_ATTRIBUTE_DIRECTORY) | FILE_ATTRIBUTE_HIDDEN);
    SHChangeNotify(SHCNE_UPDATEITEM, SHCNF_PATHW | SHCNF_FLUSHNOWAIT, folderPath.c_str(),
                   nullptr);

    // If anything goes wrong from here, unhide the group again.
    auto unhide = [&]() {
        RemoveAttributes(folderPath, FILE_ATTRIBUTE_HIDDEN);
        SHChangeNotify(SHCNE_UPDATEITEM, SHCNF_PATHW | SHCNF_FLUSHNOWAIT,
                       folderPath.c_str(), nullptr);
    };

    // Move the last app back onto the desktop. FOF_RENAMEONCOLLISION picks a
    // new name ("App (2)") if the desktop already has one with the same name.
    if (!entries.empty()) {
        std::wstring desktopPath = GetDesktopFolderPath();
        if (desktopPath.empty()) {
            unhide();
            return;
        }
        ComPtr<IFileOperation> operation;
        ComPtr<IShellItem> source;
        ComPtr<IShellItem> destination;
        if (FAILED(CoCreateInstance(CLSID_FileOperation, nullptr, CLSCTX_ALL,
                                    IID_PPV_ARGS(&operation))) ||
            FAILED(SHCreateItemFromParsingName(entries[0].path.c_str(), nullptr,
                                               IID_PPV_ARGS(&source))) ||
            FAILED(SHCreateItemFromParsingName(desktopPath.c_str(), nullptr,
                                               IID_PPV_ARGS(&destination)))) {
            unhide();
            return;
        }
        operation->SetOperationFlags(FOF_ALLOWUNDO | FOF_RENAMEONCOLLISION | FOF_SILENT);
        operation->MoveItem(source.Get(), destination.Get(), nullptr, nullptr);
        HRESULT result = operation->PerformOperations();
        BOOL aborted = FALSE;
        operation->GetAnyOperationsAborted(&aborted);
        if (FAILED(result) || aborted) {
            Wh_Log(L"Couldn't move the last app out of \"%s\" (error 0x%08X)",
                   folderPath.c_str(), (unsigned)result);
            unhide();
            return;
        }

        // Deliver the "app moved" notice now. (Event 0 means "no new notice,
        // just send the waiting ones".)
        SHChangeNotify(0, SHCNF_FLUSHNOWAIT, nullptr, nullptr);

        // Put it where the group was. (If the desktop already had an app with
        // the same name, Windows renamed this one, and it lands in the next
        // free spot instead.)
        if (knowPosition) {
            AskDesktopToPlace(desktopPath + L"\\" + FileNameOf(entries[0].path), groupPosition);
        }
    }

    // Delete our own files, then the (now empty) folder. RemoveDirectoryW
    // refuses to remove a folder that isn't empty, as a last safety net.
    search = FindFirstFileW((folderPath + L"\\*").c_str(), &found);
    if (search != INVALID_HANDLE_VALUE) {
        do {
            std::wstring name = found.cFileName;
            if (_wcsicmp(name.c_str(), L"desktop.ini") == 0 || IsIconFile(name)) {
                std::wstring path = folderPath + L"\\" + name;
                SetFileAttributesW(path.c_str(), FILE_ATTRIBUTE_NORMAL);
                DeleteFileW(path.c_str());
            }
        } while (FindNextFileW(search, &found));
        FindClose(search);
    }
    DWORD folderAttributes = GetFileAttributesW(folderPath.c_str());
    if (folderAttributes != INVALID_FILE_ATTRIBUTES) {
        // Take off the read-only flag we added in MarkAsGroup.
        SetFileAttributesW(folderPath.c_str(),
                           folderAttributes & ~(FILE_ATTRIBUTE_READONLY | FILE_ATTRIBUTE_DIRECTORY));
    }
    if (RemoveDirectoryW(folderPath.c_str())) {
        ForgetStoredGroup(id);

        // Tell Explorer the folder is gone, right now. Without this, the
        // desktop waits for its own file watching to catch up, and if
        // Explorer still had the folder open, Windows only finishes deleting
        // it once Explorer lets go.
        SHChangeNotify(SHCNE_RMDIR, SHCNF_PATHW | SHCNF_FLUSHNOWAIT, folderPath.c_str(),
                       nullptr);
        Wh_Log(L"Removed group \"%s\" (%s) in %u ms", folderPath.c_str(),
               entries.empty() ? L"it was empty" : L"its last app went back on the desktop",
               (unsigned)(GetTickCount64() - startTime));
    } else {
        Wh_Log(L"Couldn't remove the group folder (error %u)", (unsigned)GetLastError());
        unhide();
    }
}

// A group being dissolved or deleted from its tile menu shouldn't be touched by
// the watcher at the same time. Keyed by folder path, compared without case.
std::mutex g_busyGroupsLock;
std::set<std::wstring> g_busyGroups;

bool GroupPathIsBusy(const std::wstring& folderPath) {
    std::lock_guard<std::mutex> lock(g_busyGroupsLock);
    for (const std::wstring& path : g_busyGroups) {
        if (_wcsicmp(path.c_str(), folderPath.c_str()) == 0) {
            return true;
        }
    }
    return false;
}

// Marks the path busy if it isn't already; returns false when another thread
// is already working on it.
bool TrySetGroupPathBusy(const std::wstring& folderPath) {
    std::lock_guard<std::mutex> lock(g_busyGroupsLock);
    for (const std::wstring& path : g_busyGroups) {
        if (_wcsicmp(path.c_str(), folderPath.c_str()) == 0) {
            return false;
        }
    }
    g_busyGroups.insert(folderPath);
    return true;
}

void SetGroupPathBusy(const std::wstring& folderPath, bool busy) {
    std::lock_guard<std::mutex> lock(g_busyGroupsLock);
    if (busy) {
        g_busyGroups.insert(folderPath);
    } else {
        for (auto it = g_busyGroups.begin(); it != g_busyGroups.end();) {
            if (_wcsicmp(it->c_str(), folderPath.c_str()) == 0) {
                it = g_busyGroups.erase(it);
            } else {
                ++it;
            }
        }
    }
}

struct GroupBusyScope {
    std::wstring path;
    bool acquired = false;
    explicit GroupBusyScope(const std::wstring& folderPath, bool tryAcquire = true)
        : path(folderPath) {
        if (tryAcquire) {
            acquired = TrySetGroupPathBusy(path);
        } else {
            SetGroupPathBusy(path, true);
            acquired = true;
        }
    }
    ~GroupBusyScope() {
        if (acquired) {
            SetGroupPathBusy(path, false);
        }
    }
};

// "Dissolve group" from the tile menu: moves every item in the group back to
// the Desktop (undoable), then removes the group's own hidden files and the
// empty folder. Unlike DissolveGroup (the one-app-left rule), this works for
// any number of items. If moving fails, the folder is left as it was.
void DissolveGroupToDesktop(std::wstring folderPath) {
    if (!IsGroupFolder(folderPath)) {
        return;
    }
    GroupBusyScope busy(folderPath);
    if (!busy.acquired) {
        Wh_Log(L"Group \"%s\" is busy; not dissolving it now", folderPath.c_str());
        return;
    }
    std::vector<GroupEntry> entries = ListGroupFiles(folderPath);
    std::wstring desktopPath = GetDesktopFolderPath();
    if (desktopPath.empty()) {
        Wh_Log(L"Couldn't find the Desktop folder to dissolve \"%s\"", folderPath.c_str());
        return;
    }
    std::wstring id = GroupIdOf(folderPath);

    ComPtr<IFileOperation> operation;
    ComPtr<IShellItem> destination;
    if (FAILED(CoCreateInstance(CLSID_FileOperation, nullptr, CLSCTX_ALL,
                                IID_PPV_ARGS(&operation))) ||
        FAILED(SHCreateItemFromParsingName(desktopPath.c_str(), nullptr,
                                           IID_PPV_ARGS(&destination)))) {
        Wh_Log(L"Couldn't start dissolving \"%s\"", folderPath.c_str());
        return;
    }
    operation->SetOperationFlags(FOF_ALLOWUNDO | FOF_RENAMEONCOLLISION);
    bool queuedAll = true;
    for (const GroupEntry& entry : entries) {
        ComPtr<IShellItem> source;
        if (FAILED(SHCreateItemFromParsingName(entry.path.c_str(), nullptr,
                                               IID_PPV_ARGS(&source)))) {
            queuedAll = false;
            break;
        }
        operation->MoveItem(source.Get(), destination.Get(), nullptr, nullptr);
    }
    if (!queuedAll) {
        Wh_Log(L"Couldn't queue all items of \"%s\" to dissolve it", folderPath.c_str());
        return;
    }
    HRESULT result = operation->PerformOperations();
    BOOL aborted = FALSE;
    operation->GetAnyOperationsAborted(&aborted);
    if (FAILED(result) || aborted) {
        Wh_Log(L"Dissolving \"%s\" didn't finish (error 0x%08X)", folderPath.c_str(),
               (unsigned)result);
        return;
    }

    // Only delete our own hidden files and the folder when nothing else is
    // left (a Thumbs.db, a file that couldn't be moved, ...): if something
    // stays behind, keeping desktop.ini keeps the folder a visible group
    // instead of a hidden folder with no tile.
    bool hasOtherItems = false;
    WIN32_FIND_DATAW found;
    HANDLE search = FindFirstFileW((folderPath + L"\\*").c_str(), &found);
    if (search != INVALID_HANDLE_VALUE) {
        do {
            std::wstring name = found.cFileName;
            if (name == L"." || name == L"..") {
                continue;
            }
            if (_wcsicmp(name.c_str(), L"desktop.ini") == 0 || IsIconFile(name)) {
                continue;
            }
            hasOtherItems = true;
            break;
        } while (FindNextFileW(search, &found));
        FindClose(search);
    }
    if (hasOtherItems) {
        Wh_Log(L"Items were moved out, but \"%s\" still has other files; kept the group data",
               folderPath.c_str());
        RequestTilesSync();
        return;
    }
    search = FindFirstFileW((folderPath + L"\\*").c_str(), &found);
    if (search != INVALID_HANDLE_VALUE) {
        do {
            std::wstring name = found.cFileName;
            if (_wcsicmp(name.c_str(), L"desktop.ini") == 0 || IsIconFile(name)) {
                std::wstring path = folderPath + L"\\" + name;
                SetFileAttributesW(path.c_str(), FILE_ATTRIBUTE_NORMAL);
                DeleteFileW(path.c_str());
            }
        } while (FindNextFileW(search, &found));
        FindClose(search);
    }
    DWORD attributes = GetFileAttributesW(folderPath.c_str());
    if (attributes != INVALID_FILE_ATTRIBUTES) {
        SetFileAttributesW(folderPath.c_str(),
                           attributes & ~(FILE_ATTRIBUTE_READONLY | FILE_ATTRIBUTE_DIRECTORY));
    }
    if (RemoveDirectoryW(folderPath.c_str())) {
        if (!id.empty()) {
            ForgetStoredGroup(id);
        }
        SHChangeNotify(SHCNE_RMDIR, SHCNF_PATHW | SHCNF_FLUSHNOWAIT, folderPath.c_str(), nullptr);
        Wh_Log(L"Dissolved group \"%s\" (%d items returned to the Desktop)", folderPath.c_str(),
               (int)entries.size());
    } else {
        Wh_Log(L"Couldn't remove the dissolved group folder (error %u)", (unsigned)GetLastError());
    }
    RequestTilesSync();
}

// Looks at a group after it changed: remove it if it's down to one app,
// otherwise make sure its icon is up to date.
void CheckGroup(const std::wstring& folderPath) {
    if (!IsGroupFolder(folderPath)) {
        return;  // Not a group, no longer exists, or busy dissolving from its menu.
    }
    // Serialize the whole check with menu dissolve/delete on the same group
    // (and with another check), instead of only testing busy at the start.
    GroupBusyScope busy(folderPath, true);
    if (!busy.acquired) {
        return;
    }
    if (!IsGroupFolder(folderPath)) {
        return;
    }
    // Make sure its data is where the setting says (it may have just been
    // changed, or the group may be from an older version of the mod).
    MoveGroupData(folderPath, GroupIdOf(folderPath), true);
    std::vector<GroupEntry> entries = ListGroupFiles(folderPath, true);
    // A group made from the desktop's "Create" menu starts out empty, so the
    // "remove when one app is left" rule waits until it has held two or more
    // apps - otherwise the new empty group would remove itself straight away.
    bool keepWhileSingle = ReadGroupValue(folderPath, L"KeepWhileSingle") == L"1";
    if (keepWhileSingle && entries.size() >= 2) {
        WriteGroupValue(folderPath, L"KeepWhileSingle", nullptr);
        keepWhileSingle = false;
    }
    if (GetGroupSetting(folderPath, kSettingRemoveWhenOneLeft) && entries.size() <= 1 &&
        !keepWhileSingle) {
        DissolveGroup(folderPath, entries);
        return;
    }
    RefreshGroupIcon(folderPath, entries);
}

// --- Background search index --------------------------------------------------
// The watcher builds the index used by the Ctrl+F search window, so opening
// search (or typing in it) never walks every group folder on the desktop
// thread. The desktop thread copies the result when the window opens (and
// again when the watcher posts kMsgSearchRefresh after an update).
struct SearchIndexApp {
    std::wstring name;
    std::wstring path;
    std::wstring group;
};

struct SearchIndexGroup {
    std::wstring name;
    std::wstring path;
};

std::mutex g_searchIndexLock;
std::vector<SearchIndexApp> g_searchIndexApps;
std::vector<SearchIndexGroup> g_searchIndexGroups;
void NotifySearchIndexUpdated();

void RebuildSearchIndex(const std::wstring& groupsRoot) {
    std::vector<SearchIndexApp> apps;
    std::vector<SearchIndexGroup> groups;
    for (const std::wstring& group : FindAllGroups(groupsRoot)) {
        std::wstring folderPath = groupsRoot + L"\\" + group;
        groups.push_back({group, folderPath});
        if (apps.size() >= 5000) {
            continue;
        }
        for (const GroupEntry& entry : ListGroupFiles(folderPath)) {
            apps.push_back({entry.name, entry.path, group});
            if (apps.size() >= 5000) {
                break;
            }
        }
    }
    {
        std::lock_guard<std::mutex> lock(g_searchIndexLock);
        g_searchIndexApps = std::move(apps);
        g_searchIndexGroups = std::move(groups);
    }
    NotifySearchIndexUpdated();
}

DWORD WINAPI GroupWatcherThread(LPVOID) {
    t_isWatcherThread = true;
    // COM must be set up on each thread that uses it (for the icon drawing).
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    std::wstring groupsRoot = GetGroupsRootPath();
    if (groupsRoot.empty() || !EnsureGroupsRootExists()) {
        Wh_Log(L"Group watcher: couldn't find the groups folder");
        CoUninitialize();
        return 0;
    }

    // First, check every group once: draw icons for any that need one, and
    // remove any that are down to one app.
    for (const std::wstring& group : FindAllGroups(groupsRoot)) {
        CheckGroup(groupsRoot + L"\\" + group);
    }
    RebuildSearchIndex(groupsRoot);
    RequestTilesSync();

    // FILE_FLAG_OVERLAPPED lets us wait for "changes arrived" and "stop" at
    // the same time, instead of being stuck waiting for changes.
    HANDLE directory = CreateFileW(
        groupsRoot.c_str(), FILE_LIST_DIRECTORY,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
        OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OVERLAPPED, nullptr);
    if (directory == INVALID_HANDLE_VALUE) {
        Wh_Log(L"Group watcher: couldn't watch the groups folder");
        CoUninitialize();
        return 0;
    }

    alignas(DWORD) BYTE buffer[16 * 1024];
    OVERLAPPED overlapped = {};
    overlapped.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    std::set<std::wstring> changedGroups;
    bool reading = false;

    while (true) {
        if (!reading) {
            ResetEvent(overlapped.hEvent);
            if (!ReadDirectoryChangesW(directory, buffer, sizeof(buffer), TRUE,
                                       FILE_NOTIFY_CHANGE_FILE_NAME |
                                           FILE_NOTIFY_CHANGE_DIR_NAME,
                                       nullptr, &overlapped, nullptr)) {
                Wh_Log(L"Group watcher: stopped (error %u)", (unsigned)GetLastError());
                break;
            }
            reading = true;
        }

        // Wait for: the mod stopping, changes arriving, a request from the
        // popup, or (if changes are waiting to be handled) 100 ms of quiet.
        HANDLE events[] = {g_watcherStopEvent, overlapped.hEvent, g_watcherWakeEvent};
        DWORD timeout = changedGroups.empty() ? INFINITE : 100;
        DWORD woke = WaitForMultipleObjects(3, events, FALSE, timeout);

        if (woke == WAIT_OBJECT_0) {
            break;  // The mod is stopping.
        }

        if (woke == WAIT_OBJECT_0 + 2) {
            // The popup asked us to check some groups. Take the list (holding
            // the lock only briefly), then check them straight away.
            std::vector<std::wstring> requests;
            {
                std::lock_guard<std::mutex> lock(g_checkRequestsLock);
                requests.swap(g_checkRequests);
            }
            for (const std::wstring& groupPath : requests) {
                CheckGroup(groupPath);
            }
            RebuildSearchIndex(groupsRoot);
            RequestTilesSync();
            continue;
        }

        if (woke == WAIT_TIMEOUT) {
            for (const std::wstring& group : changedGroups) {
                CheckGroup(groupsRoot + L"\\" + group);
            }
            changedGroups.clear();
            RebuildSearchIndex(groupsRoot);
            RequestTilesSync();
            continue;
        }

        // Changes arrived.
        reading = false;
        DWORD bytes = 0;
        if (!GetOverlappedResult(directory, &overlapped, &bytes, FALSE)) {
            break;
        }
        if (bytes == 0) {
            // Too many changes at once to list. Just check every group.
            for (const std::wstring& group : FindAllGroups(groupsRoot)) {
                changedGroups.insert(group);
            }
            continue;
        }

        // The buffer holds a chain of FILE_NOTIFY_INFORMATION records, each
        // with a path relative to the groups folder, like "New group\Notepad.lnk".
        BYTE* position = buffer;
        while (true) {
            auto* change = (FILE_NOTIFY_INFORMATION*)position;
            std::wstring path(change->FileName, change->FileNameLength / sizeof(WCHAR));

            size_t firstSlash = path.find(L'\\');
            if (firstSlash == std::wstring::npos) {
                // A group folder itself was renamed, created or removed. Check
                // it so a renamed group is tracked under its new name and a
                // removed one's tile goes away.
                if (change->Action != FILE_ACTION_RENAMED_OLD_NAME) {
                    changedGroups.insert(path);
                }
            } else {
                // Something inside a folder. Only direct contents matter, and
                // not icon files.
                std::wstring fileName = path.substr(firstSlash + 1);
                if (fileName.find(L'\\') == std::wstring::npos && !IsIconFile(fileName)) {
                    changedGroups.insert(path.substr(0, firstSlash));
                }
            }

            if (change->NextEntryOffset == 0) {
                break;
            }
            position += change->NextEntryOffset;
        }
    }

    if (reading) {
        CancelIoEx(directory, &overlapped);
        DWORD bytes = 0;
        GetOverlappedResult(directory, &overlapped, &bytes, TRUE);
    }
    CloseHandle(overlapped.hEvent);
    CloseHandle(directory);
    CoUninitialize();
    return 0;
}

void StartGroupWatcher() {
    if (g_watcherThread) {
        return;  // Already running.
    }
    if (!g_watcherStopEvent) {
        g_watcherStopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    }
    ResetEvent(g_watcherStopEvent);
    if (!g_watcherWakeEvent) {
        // "Auto-reset": it switches itself off again once the watcher wakes.
        g_watcherWakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    }
    g_watcherThread = CreateThread(nullptr, 0, GroupWatcherThread, nullptr, 0, nullptr);
}

void StopGroupWatcher() {
    if (g_watcherThread) {
        SetEvent(g_watcherStopEvent);
        WaitForSingleObject(g_watcherThread, INFINITE);
        CloseHandle(g_watcherThread);
        g_watcherThread = nullptr;
    }
    if (g_watcherStopEvent) {
        CloseHandle(g_watcherStopEvent);
        g_watcherStopEvent = nullptr;
    }
    if (g_watcherWakeEvent) {
        CloseHandle(g_watcherWakeEvent);
        g_watcherWakeEvent = nullptr;
    }
}

// ---- 8. Watching drags ------------------------------------------------------
//
// Every drag-and-drop in Windows goes through one function, DoDragDrop. It
// takes an "IDropSource" object, which DoDragDrop keeps asking "should the
// drag continue?" every time the mouse moves or a key/button changes.
//
// We "hook" DoDragDrop so Windhawk sends every call to our function first. If
// the drag started on the desktop, we wrap Explorer's IDropSource in our own
// object (DropSourceSpy) that passes every question through to Explorer.
//
// When you let go over another icon and the group trigger is met, the spy
// answers "cancel" instead of "drop". Windows then does nothing, and we create
// the group ourselves after the drag ends.

class DropSourceSpy final : public IDropSource {
public:
    DropSourceSpy(IDropSource* explorerDropSource, HWND list,
                  IFolderView* folderView, std::vector<int> draggedIcons,
                  bool canGroup)
        : m_inner(explorerDropSource),
          m_list(list),
          m_folderView(folderView),
          m_draggedIcons(std::move(draggedIcons)),
          m_canGroup(canGroup) {
        m_inner->AddRef();
    }

    // Results, read after the drag finishes.
    bool dropped = false;
    int dropTargetIcon = -1;
    ULONGLONG hoveredMsAtDrop = 0;
    bool groupRequested = false;
    DesktopItem groupTarget;

    // --- IUnknown: reference counting, required by every COM object ---------

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** object) override {
        if (riid == IID_IUnknown || riid == IID_IDropSource) {
            *object = static_cast<IDropSource*>(this);
            AddRef();
            return S_OK;
        }
        // Anything else we don't know about, Explorer's object can answer.
        return m_inner->QueryInterface(riid, object);
    }

    ULONG STDMETHODCALLTYPE AddRef() override { return ++m_refCount; }

    ULONG STDMETHODCALLTYPE Release() override {
        ULONG count = --m_refCount;
        if (count == 0) {
            delete this;
        }
        return count;
    }

    // --- IDropSource: the two questions DoDragDrop asks ---------------------

    // "Should the drag continue, drop, or cancel?"
    HRESULT STDMETHODCALLTYPE QueryContinueDrag(BOOL escapePressed,
                                                DWORD keyState) override {
        HRESULT answer = m_inner->QueryContinueDrag(escapePressed, keyState);

        // Keep track of which icon we're over, and since when.
        int hovered = GetOtherIconUnderCursor();
        if (hovered != m_lastHovered) {
            m_lastHovered = hovered;
            m_hoverStartTime = GetTickCount64();
        }

        if (answer == DRAGDROP_S_DROP) {
            dropped = true;
            dropTargetIcon = hovered;
            hoveredMsAtDrop = GetTickCount64() - m_hoverStartTime;

            if (hovered >= 0 && m_canGroup && TriggerMet(keyState)) {
                DesktopItem target;
                if (GetDesktopItem(m_folderView, m_list, hovered, &target) &&
                    CanBeGrouped(target)) {
                    groupRequested = true;
                    groupTarget = target;
                    return DRAGDROP_S_CANCEL;  // Stop Windows' normal drop.
                }
            }
        }
        return answer;
    }

    // "What should the mouse pointer look like?" We don't change it.
    HRESULT STDMETHODCALLTYPE GiveFeedback(DWORD effect) override {
        return m_inner->GiveFeedback(effect);
    }

private:
    // "virtual" makes `delete this` in Release() safe. Without it, the
    // compiler warns that the wrong destructor could run.
    virtual ~DropSourceSpy() { m_inner->Release(); }

    bool HoveredLongEnough() {
        return GetTickCount64() - m_hoverStartTime >=
               (ULONGLONG)g_settings.hoverDelayMs;
    }

    // Has the user done what the "How to create a group" setting asks?
    bool TriggerMet(DWORD keyState) {
        switch (g_settings.trigger) {
            case GroupTrigger::Always:
                return true;
            case GroupTrigger::Shift:
                return (keyState & MK_SHIFT) != 0;
            case GroupTrigger::Hover:
                return HoveredLongEnough();
        }
        return false;
    }

    // Like GetIconUnderCursor, but ignores the icons being dragged, since the
    // pointer starts out on top of them.
    int GetOtherIconUnderCursor() {
        POINT cursor;
        GetCursorPos(&cursor);
        if (WindowFromPoint(cursor) != m_list) {
            return -1;  // Over a group tile, a popup or another window, not the icon list.
        }
        int icon = GetIconUnderCursor(m_list);
        for (int dragged : m_draggedIcons) {
            if (icon == dragged) {
                return -1;
            }
        }
        return icon;
    }

    IDropSource* m_inner;
    HWND m_list;
    IFolderView* m_folderView;
    std::vector<int> m_draggedIcons;
    bool m_canGroup;
    int m_lastHovered = -1;
    ULONGLONG m_hoverStartTime = 0;
    ULONG m_refCount = 1;
};

// The real DoDragDrop. Windhawk fills this in when it sets up the hook, and
// we call it to let the drag actually happen.
using DoDragDrop_t = HRESULT(WINAPI*)(IDataObject*, IDropSource*, DWORD, DWORD*);
DoDragDrop_t DoDragDrop_Original;

// True while an app is being dragged out of the group popup (section 9). The
// popup runs on the desktop's thread too, so without this the hook below
// would mistake that drag for a desktop icon drag.
bool g_draggingFromPopup = false;

HRESULT WINAPI DoDragDrop_Hook(IDataObject* dataObject, IDropSource* dropSource,
                               DWORD allowedEffects, DWORD* effect) {
    BusyScope busy;  // See "Staying safe while unloading" near the top.
    // Only interested in drags that start on the desktop. The desktop's list
    // runs on its own thread, so if we're on that thread, it's a desktop drag.
    HWND list = g_desktopList;
    bool isDesktopDrag = list && IsWindow(list) && !g_draggingFromPopup &&
                         GetWindowThreadProcessId(list, nullptr) == GetCurrentThreadId();
    if (!isDesktopDrag) {
        return DoDragDrop_Original(dataObject, dropSource, allowedEffects, effect);
    }

    // Work out which files are being dragged, and whether they can be grouped.
    std::vector<int> draggedIcons = GetSelectedIcons(list);
    ComPtr<IFolderView> folderView = GetDesktopFolderView();
    if (!folderView) {
        Wh_Log(L"Couldn't reach the desktop's folder view, so grouping is off "
               L"for this drag");
    }

    std::vector<DesktopItem> draggedItems;
    bool canGroup = folderView && !draggedIcons.empty();
    for (int icon : draggedIcons) {
        DesktopItem item;
        if (folderView && GetDesktopItem(folderView.Get(), list, icon, &item)) {
            if (!CanBeGrouped(item)) {
                canGroup = false;  // A folder, or a special icon like the Recycle Bin.
            }
            draggedItems.push_back(item);
        } else {
            canGroup = false;
        }
    }

    DropSourceSpy* spy = new DropSourceSpy(dropSource, list, folderView.Get(),
                                           draggedIcons, canGroup);
    HRESULT result = DoDragDrop_Original(dataObject, spy, allowedEffects, effect);

    if (spy->groupRequested) {
        // The target goes first, then whatever was dragged onto it.
        std::vector<DesktopItem> members = {spy->groupTarget};
        members.insert(members.end(), draggedItems.begin(), draggedItems.end());

        // Remember where the target icon is on screen, so the new group's
        // tile appears in its place.
        RECT targetIconRect = {};
        bool knowRect = false;
        if (folderView) {
            int targetIndex = FindViewItem(folderView.Get(), spy->groupTarget.path);
            if (targetIndex >= 0) {
                targetIconRect.left = LVIR_ICON;
                if (SendToList(list, LVM_GETITEMRECT, targetIndex, (LPARAM)&targetIconRect)) {
                    MapWindowPoints(list, nullptr, (POINT*)&targetIconRect, 2);
                    knowRect = true;
                }
            }
        }

        std::wstring groupPath;
        if (CreateGroup(members, &groupPath)) {
            if (knowRect) {
                SaveNewGroupTilePosition(groupPath, targetIconRect);
            }
            RequestTilesSync();
        }
    }

    spy->Release();
    return result;
}

// ---- 9. The group popup -----------------------------------------------------
//
// The popup is our own window. Creating a window in Windows takes three steps:
//
//   1. Register a "window class": a name plus the function that handles the
//      window's messages (PopupWindowProc below).
//   2. Create the window with CreateWindowExW.
//   3. Handle its messages: WM_PAINT to draw it, WM_MOUSEMOVE for hover
//      effects, WM_LBUTTONUP for clicks, and so on.
//
// We draw everything ourselves with GDI, Windows' classic drawing library.
// To avoid flicker we draw into an off-screen picture first, then copy it to
// the screen in one go ("double buffering").
//
// What you can do in it:
//   - Click the title (or press F2) to rename the group. The text box is a
//     standard Windows "EDIT" control, placed over the title.
//   - Press on an app and move the mouse to drag it out of the group, onto
//     the desktop or anywhere else you can drop files.
//   - Scroll, if there are more apps than fit (see "Scrolling" below).
//
// The same popup also shows other desktop folders, with the "Open other
// desktop folders in the popup too" setting. g_popup.isGroup tells them apart.

// The popup's window class name. It's made unique each time the mod loads
// (see RegisterWindowClasses in section 12).
std::wstring g_popupClassName;
std::wstring g_panelClassName;  // The settings panel's (further down).
bool g_windowClassesRegistered = false;
bool g_popupClassRegistered = false;
bool g_panelClassRegistered = false;
bool g_tileClassRegistered = false;
bool g_guideClassRegistered = false;
bool g_searchClassRegistered = false;
HMODULE g_module = nullptr;  // This mod's DLL, needed to register the class.
std::atomic<HWND> g_popupWindow{nullptr};

// Which group's popup closed most recently, and when. Used so that clicking a
// group while its popup is open closes it, instead of closing and reopening.
std::wstring g_lastClosedGroup;
ULONGLONG g_lastClosedTime = 0;

// With "Open groups with: hovering": the desktop icon the mouse is resting
// on (see "Opening by hovering" in section 10), or -1.
int g_hoverIcon = -1;

// A message of our own that the rename box sends the popup: "finish
// renaming". wParam is 1 to keep the new name, 0 to cancel. Numbers from
// WM_APP upwards are free for programs to use for their own messages.
constexpr UINT kMsgFinishRename = WM_APP + 1;

// Another message of our own: "close right now, no animation". Used when the
// mod is being unloaded, since its code is about to be removed from Explorer.
constexpr UINT kMsgCloseNow = WM_APP + 2;

// The settings panel (further down) is opened from the popup.
void ToggleSettingsPanel(HWND popup);
void CloseSettingsPanel();
void PositionSettingsPanel();
void RefreshSettingsPanel();
void RetintSettingsPanel();
bool IsSettingsPanelOpen();
HWND SettingsPanelWindow();

struct PopupItem {
    std::wstring name;
    std::wstring path;
    std::wstring detail;      // For the list view: its size, or "Folder".
    IconImage icon;
    bool iconLoaded = false;  // Icons are fetched when first shown (see
                              // DrawPopupApp), so big folders open quickly.
    float x = 0, y = 0;  // Where it's drawn right now (top-left corner, before
                         // scrolling). This differs from its slot while it
                         // slides into place.
    TextMask labelMask;  // The name, ready to draw (see RenderTextMask)...
    bool labelIsList = false;  // ...and whether it was laid out for the list.
    TextMask detailMask;
};

// Everything the popup needs. Only touched on the desktop's thread.
struct {
    std::wstring title;
    std::wstring folderPath;      // Which group (or folder) is showing.
    bool isGroup = true;          // False for other folders.
    ULONGLONG openedTime = 0;     // When it opened (GetTickCount64).
    bool hoverOpened = false;     // Opened by hovering over the group...
    bool closeOnLeave = false;    // ...so it closes when the mouse leaves it,
                                  // until you click inside it.
    ULONGLONG leftTime = 0;       // When the mouse left (0 = it hasn't).
    std::vector<PopupItem> items;
    int hovered = -1;
    int keyboard = -1;            // The app selected with the keyboard (arrows / type search).
    std::wstring typeSearch;      // Letters typed to jump to an app...
    ULONGLONG typeSearchTime = 0; // ...and when the last one was typed.
    int pressed = -1;             // The app the mouse button went down on, or -1.
    POINT pressPoint = {};        // Where it went down, to tell clicks from drags.
    bool titleHovered = false;
    bool titlePressed = false;
    HWND renameBox = nullptr;     // The text box, while renaming.
    HBRUSH renameBoxBrush = nullptr;
    bool draggingOut = false;     // An app is being dragged out.
    bool reordering = false;      // An app is lifted, being rearranged.
    int dragged = -1;             // Which app is lifted.
    int reorderSlot = -1;         // Where it would land if let go now.
    POINT grabOffset = {};        // Where on the app the mouse grabbed it.
    POINT cursor = {};            // The mouse position while rearranging.
    bool menuOpen = false;        // A right-click menu (or its command) is running.
    IContextMenu2* contextMenu2 = nullptr;  // The open right-click menu's
    IContextMenu3* contextMenu3 = nullptr;  // helpers for submenus (see below).
    UINT dpi = 96;
    bool dark = false;
    bool highContrast = false;    // A high contrast theme is on.
    bool glass = false;           // Using the blurred background.
    SIZE layoutSize = {};         // The popup's full size. While it's
                                  // animating, the window is smaller.
    int animation = 0;            // 0 = none, 1 = opening, 2 = closing.
    ULONGLONG animationStart = 0;
    RECT iconRect = {};           // The group's icon on screen...
    RECT fullRect = {};           // ...and the popup's full position.
    float contentOpacity = 1;     // Fades the contents in and out.
    RECT itemRect = {};           // The group's icon and label on screen.
    RECT workArea = {};           // The screen, minus the taskbar.
    int columns = 4;              // Layout settings for this group
    int iconSize = 48;            // (see "Group settings" in section 5).
    bool showLabels = true;
    int tint = -1;                // The group's colour (kNoTint for none).
    bool listView = false;
    int spacing = 1;              // 0 = compact, 1 = normal, 2 = roomy.
    bool gearHovered = false;
    bool gearPressed = false;
    bool openHovered = false;     // The "open in File Explorer" button.
    bool openPressed = false;
    int viewportHeight = 0;       // The height of the area apps scroll in.
    float scroll = 0;             // How far it's scrolled down, in pixels...
    float scrollTarget = 0;       // ...and where it's heading (it glides).
    bool scrollHovered = false;   // The mouse is over the scroll bar.
    bool scrollDragging = false;  // The scroll bar is being dragged...
    int scrollGrab = 0;           // ...held at this far down its thumb.
    TextMask titleMask;           // The title, ready to draw...
    std::wstring titleMaskText;   // ...and which text that was.
    bool trackingMouse = false;
    HFONT titleFont = nullptr;
    HFONT labelFont = nullptr;
    HFONT symbolFont = nullptr;   // Windows' icon font, for the pencil symbol.
} g_popup;

// Sizes, in pixels at 100% display scaling. Px() scales them for the
// monitor's actual scaling (150%, 200%, ...).
namespace Layout {
constexpr int padding = 16;
constexpr int titleHeight = 36;
constexpr int labelGap = 6;
constexpr int minWidth = 280;
constexpr int screenMargin = 8;
}  // namespace Layout

int Px(int value) {
    return MulDiv(value, g_popup.dpi, 96);
}

// Each app's space depends on the view, the icon size and whether names are
// shown (all adjustable in the settings panel). In sizes at 100% scaling.
// In the list view, icons are smaller: 20, 24 or 32 pixels.
int ItemIconSize() {
    if (g_popup.listView) {
        return g_popup.iconSize <= 32 ? 20 : (g_popup.iconSize >= 64 ? 32 : 24);
    }
    return g_popup.iconSize;
}

// The "Spacing" setting changes the room around each icon: the space above
// it (IconTop), and how much wider and taller than the icon its cell is. The
// space for the name (two lines) stays the same.
int IconTop() {
    static const int kTop[] = {6, 10, 16};
    return kTop[g_popup.spacing];
}

int CellWidth() {
    static const int kExtraWidth[] = {24, 44, 68};
    return g_popup.listView ? 300 : g_popup.iconSize + kExtraWidth[g_popup.spacing];
}

int CellHeight() {
    if (g_popup.listView) {
        static const int kExtraHeight[] = {8, 16, 24};
        return ItemIconSize() + kExtraHeight[g_popup.spacing];
    }
    // Icon, plus the space above it and the same below. With names: above
    // it, a gap, two lines of name, and a little below.
    static const int kBottomWithNames[] = {2, 4, 10};
    if (!g_popup.showLabels) {
        return g_popup.iconSize + 2 * IconTop();
    }
    return g_popup.iconSize + IconTop() + Layout::labelGap + 32 + kBottomWithNames[g_popup.spacing];
}

int PopupColumns() {
    if (g_popup.listView) {
        return 1;
    }
    return std::clamp((int)g_popup.items.size(), 1, g_popup.columns);
}

int PopupRows() {
    int count = (int)g_popup.items.size();
    return count == 0 ? 1 : (count + PopupColumns() - 1) / PopupColumns();
}

// --- Scrolling ---------------------------------------------------------------
//
// The popup shows at most 5 rows of icons (or 12 rows in the list view; both
// are settings), and never more than fits on screen. If there are more, they
// scroll, with the mouse wheel or the thin scroll bar on the right.
//
// The apps keep their positions as if nothing was scrolled ("content"
// positions), and are drawn `g_popup.scroll` pixels higher. Anything about
// the mouse (which is in window positions) adds the scroll back on.

// The top of the area the apps scroll in, below the title.
int ContentTop() {
    return Px(Layout::padding) + Px(Layout::titleHeight);
}

// The height of all the rows together.
int ContentHeight() {
    return PopupRows() * Px(CellHeight());
}

int MaxScroll() {
    return std::max(0, ContentHeight() - g_popup.viewportHeight);
}

RECT ViewportRect(int clientWidth) {
    return {0, ContentTop(), clientWidth, ContentTop() + g_popup.viewportHeight};
}

// Works out the popup's size, including how tall the scrolling area is.
SIZE PopupSize() {
    int gridWidth = PopupColumns() * Px(CellWidth());
    int visibleRows = std::min(PopupRows(), g_popup.listView ? g_settings.maxListRows
                                                             : g_settings.maxIconRows);
    int viewport = visibleRows * Px(CellHeight());

    // Never taller than the screen (minus the taskbar).
    int chrome = ContentTop() + Px(Layout::padding);
    int screenSpace = (g_popup.workArea.bottom - g_popup.workArea.top) -
                      2 * Px(Layout::screenMargin) - chrome;
    if (screenSpace > 0 && viewport > screenSpace) {
        viewport = std::max(Px(CellHeight()), screenSpace);
    }
    g_popup.viewportHeight = viewport;

    SIZE size;
    size.cx = std::max(Px(Layout::minWidth), gridWidth + 2 * Px(Layout::padding));
    size.cy = chrome + viewport;
    return size;
}

// Keeps the scroll position within range (after the contents change).
void ClampScroll() {
    float maxScroll = (float)MaxScroll();
    g_popup.scrollTarget = std::clamp(g_popup.scrollTarget, 0.0f, maxScroll);
    g_popup.scroll = std::clamp(g_popup.scroll, 0.0f, maxScroll);
}

// A mouse position (in the window) as a content position.
POINT ToContent(POINT point) {
    return {point.x, point.y + (LONG)std::lround(g_popup.scroll)};
}

// The scroll bar: a thin rounded bar at the right edge. The area that reacts
// to the mouse is wider than the bar itself, so it's easy to grab.
RECT ScrollTrackRect(int clientWidth) {
    RECT viewport = ViewportRect(clientWidth);
    return {clientWidth - Px(14), viewport.top + Px(4), clientWidth - Px(2),
            viewport.bottom - Px(4)};
}

// The part of the bar that shows where you are. False if nothing scrolls.
bool ScrollThumbRect(int clientWidth, RECT* thumb) {
    int maxScroll = MaxScroll();
    if (maxScroll <= 0) {
        return false;
    }
    RECT track = ScrollTrackRect(clientWidth);
    int trackHeight = track.bottom - track.top;
    int thumbHeight = std::max(Px(24), trackHeight * g_popup.viewportHeight / ContentHeight());
    int top = track.top + (int)std::lround((trackHeight - thumbHeight) * g_popup.scroll / maxScroll);
    *thumb = {track.left, top, track.right, top + thumbHeight};
    return true;
}

// The title area, which you click to rename the group. Two buttons sit to
// its right, on the same row: "open in File Explorer", and the gear.
RECT PopupTitleRect(int clientWidth) {
    RECT title;
    title.left = Px(Layout::padding);
    title.top = Px(Layout::padding) - Px(4);
    title.right = clientWidth - Px(Layout::padding) - Px(76);
    title.bottom = Px(Layout::padding) + Px(Layout::titleHeight) - Px(8);
    return title;
}

RECT PopupGearRect(int clientWidth) {
    RECT title = PopupTitleRect(clientWidth);
    RECT gear;
    gear.right = clientWidth - Px(Layout::padding);
    gear.left = gear.right - Px(32);
    gear.top = title.top;
    gear.bottom = title.bottom;
    return gear;
}

RECT PopupOpenRect(int clientWidth) {
    RECT gear = PopupGearRect(clientWidth);
    return {gear.left - Px(36), gear.top, gear.left - Px(4), gear.bottom};
}

// Where app number `index` goes inside the popup (a content position).
RECT PopupCellRect(int index, int clientWidth) {
    int columns = PopupColumns();
    int gridLeft = (clientWidth - columns * Px(CellWidth())) / 2;
    int column = index % columns;
    int row = index / columns;

    RECT cell;
    cell.left = gridLeft + column * Px(CellWidth());
    cell.top = ContentTop() + row * Px(CellHeight());
    cell.right = cell.left + Px(CellWidth());
    cell.bottom = cell.top + Px(CellHeight());
    return cell;
}

// Which app is at this mouse position (or -1). Only inside the scrolling
// area: an app scrolled up under the title can't be clicked there.
int PopupHitTest(HWND window, POINT point) {
    RECT client;
    GetClientRect(window, &client);
    RECT viewport = ViewportRect(client.right);
    if (!PtInRect(&viewport, point)) {
        return -1;
    }
    POINT content = ToContent(point);
    for (int i = 0; i < (int)g_popup.items.size(); i++) {
        RECT cell = PopupCellRect(i, client.right);
        if (PtInRect(&cell, content)) {
            return i;
        }
    }
    return -1;
}

bool PopupTitleHitTest(HWND window, POINT point) {
    RECT client;
    GetClientRect(window, &client);
    RECT title = PopupTitleRect(client.right);
    return PtInRect(&title, point) != FALSE;
}

bool PopupGearHitTest(HWND window, POINT point) {
    RECT client;
    GetClientRect(window, &client);
    RECT gear = PopupGearRect(client.right);
    return PtInRect(&gear, point) != FALSE;
}

bool PopupOpenHitTest(HWND window, POINT point) {
    RECT client;
    GetClientRect(window, &client);
    RECT button = PopupOpenRect(client.right);
    return PtInRect(&button, point) != FALSE;
}

bool PopupScrollBarHitTest(HWND window, POINT point) {
    if (MaxScroll() <= 0) {
        return false;
    }
    RECT client;
    GetClientRect(window, &client);
    RECT track = ScrollTrackRect(client.right);
    return PtInRect(&track, point) != FALSE;
}

// Match the Start menu, which follows the Windows (not app) light/dark mode.
bool IsSystemDarkMode() {
    DWORD value = 1;
    DWORD size = sizeof(value);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &value,
                     &size) != ERROR_SUCCESS) {
        return false;
    }
    return value == 0;
}

// The popup's colours. Hover and pressed highlights are a see-through shade
// (white in dark mode, black in light mode) rather than a solid colour, so
// they look right on both the blurred and the solid background.
struct PopupColors {
    COLORREF background;    // Only used for the solid background.
    COLORREF field;         // Behind the rename box.
    COLORREF text;
    COLORREF dimText;
    COLORREF accent;
    COLORREF shade;
    float hoverOpacity;
    float pressedOpacity;
    COLORREF onAccent;      // Text on the accent colour.
};

// Is a high contrast theme on? Then the popup uses the theme's own colours,
// with no blur or group colours, and a clear border.
bool IsHighContrast() {
    HIGHCONTRASTW contrast = {};
    contrast.cbSize = sizeof(contrast);
    return SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(contrast), &contrast, 0) &&
           (contrast.dwFlags & HCF_HIGHCONTRASTON);
}

// The popup's background colour, mixed with the group's colour if it has
// one. Not at full strength, so text stays easy to read: a bit less in light
// mode, where strong colours would wash out the dark text.
COLORREF TintedBackground(COLORREF themeColor) {
    if (g_popup.tint == kNoTint || g_popup.highContrast) {
        return themeColor;
    }
    return MixColors(themeColor, (COLORREF)g_popup.tint, g_popup.dark ? 0.45f : 0.35f);
}

PopupColors GetPopupColors() {
    COLORREF accent = GetSysColor(COLOR_HIGHLIGHT);
    if (g_popup.highContrast) {
        COLORREF window = GetSysColor(COLOR_WINDOW);
        return {window, window, GetSysColor(COLOR_WINDOWTEXT), GetSysColor(COLOR_GRAYTEXT),
                accent, accent, 0.45f, 0.30f, GetSysColor(COLOR_HIGHLIGHTTEXT)};
    }
    if (g_popup.dark) {
        return {TintedBackground(RGB(44, 44, 44)), RGB(50, 50, 50), RGB(255, 255, 255),
                RGB(170, 170, 170), accent, RGB(255, 255, 255), 0.10f, 0.05f, RGB(255, 255, 255)};
    }
    return {TintedBackground(RGB(249, 249, 249)), RGB(255, 255, 255), RGB(0, 0, 0),
            RGB(96, 96, 96), accent, RGB(0, 0, 0), 0.07f, 0.035f, RGB(255, 255, 255)};
}

void CreatePopupFonts() {
    // Start from the font Windows uses for message boxes (Segoe UI), at the
    // right size for this monitor's scaling.
    NONCLIENTMETRICSW metrics = {};
    metrics.cbSize = sizeof(metrics);
    SystemParametersInfoForDpi(SPI_GETNONCLIENTMETRICS, sizeof(metrics), &metrics,
                               0, g_popup.dpi);

    // Grayscale smoothing instead of ClearType's coloured edges: see
    // RenderTextMask below for why.
    LOGFONTW label = metrics.lfMessageFont;
    label.lfQuality = ANTIALIASED_QUALITY;
    g_popup.labelFont = CreateFontIndirectW(&label);

    LOGFONTW title = metrics.lfMessageFont;
    title.lfHeight = MulDiv(title.lfHeight, 4, 3);  // A third bigger.
    title.lfWeight = FW_SEMIBOLD;
    title.lfQuality = ANTIALIASED_QUALITY;
    g_popup.titleFont = CreateFontIndirectW(&title);

    // "Segoe Fluent Icons" is the Windows 11 font of symbols (pencil, gear...).
    // Windows 10 doesn't have it, but has the older "Segoe MDL2 Assets", with
    // the same symbols at the same codes. If Windows gave us a different font
    // than we asked for, it doesn't have the first one, so use the second.
    for (PCWSTR fontName : {L"Segoe Fluent Icons", L"Segoe MDL2 Assets"}) {
        if (g_popup.symbolFont) {
            DeleteObject(g_popup.symbolFont);
        }
        g_popup.symbolFont = CreateFontW(-Px(14), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                         DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                                         CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
                                         DEFAULT_PITCH, fontName);
        WCHAR actualName[LF_FACESIZE] = L"";
        HDC dc = GetDC(nullptr);
        HGDIOBJ previousFont = SelectObject(dc, g_popup.symbolFont);
        GetTextFaceW(dc, LF_FACESIZE, actualName);
        SelectObject(dc, previousFont);
        ReleaseDC(nullptr, dc);
        if (_wcsicmp(actualName, fontName) == 0) {
            break;
        }
    }
}

// What the list view shows beside an item: "Folder", or a file's size (like
// "1.2 MB"). Nothing for shortcuts, whose size means nothing to you.
std::wstring ItemDetail(const GroupEntry& entry) {
    if (entry.isFolder) {
        return Tr(Text::FolderDetail);
    }
    PCWSTR extension = PathFindExtensionW(entry.path.c_str());
    if (_wcsicmp(extension, L".lnk") == 0 || _wcsicmp(extension, L".url") == 0) {
        return L"";
    }
    WCHAR size[32] = L"";
    StrFormatByteSizeW((LONGLONG)entry.size, size, ARRAYSIZE(size));
    return size;
}

// Reads the group's apps (see ListGroupFiles in section 5), in the same order
// as the group's icon. Their icons are fetched later, when first shown.
void LoadGroupItems(const std::wstring& folderPath) {
    for (const GroupEntry& entry : ListGroupFiles(folderPath)) {
        PopupItem item;
        item.name = entry.name;
        item.path = entry.path;
        item.detail = ItemDetail(entry);
        g_popup.items.push_back(item);
    }
}

// Forgets the apps' icons, so they're fetched again at a new size.
void ResetItemIcons() {
    for (PopupItem& item : g_popup.items) {
        item.icon = {};
        item.iconLoaded = false;
    }
}

void FreePopupResources() {
    g_popup.items.clear();
    for (HFONT* font : {&g_popup.titleFont, &g_popup.labelFont, &g_popup.symbolFont}) {
        if (*font) {
            DeleteObject(*font);
            *font = nullptr;
        }
    }
    if (g_popup.renameBoxBrush) {
        DeleteObject(g_popup.renameBoxBrush);
        g_popup.renameBoxBrush = nullptr;
    }
    g_popup.titleMask = {};
    g_popup.titleMaskText.clear();
    g_popup.renameBox = nullptr;  // Windows destroys child windows for us.
    g_popup.hovered = -1;
    g_popup.pressed = -1;
    g_popup.titleHovered = false;
    g_popup.titlePressed = false;
    g_popup.openHovered = false;
    g_popup.openPressed = false;
    g_popup.scrollHovered = false;
    g_popup.scrollDragging = false;
    g_popup.draggingOut = false;
    g_popup.reordering = false;
    g_popup.dragged = -1;
    g_popup.menuOpen = false;
    g_popup.contextMenu2 = nullptr;
    g_popup.contextMenu3 = nullptr;
    g_popup.animation = 0;
    g_popup.contentOpacity = 1;
    g_popup.trackingMouse = false;
}

// --- Drawing text on a see-through background --------------------------------
//
// The popup's background is see-through, so its text has to be drawn as a
// see-through layer too: each pixel of a letter says how much of the pixel
// the letter covers (its "coverage"), and IconCanvas::BlendMask paints the
// text's colour in by that much.
//
// The coverage comes from DirectWrite (with Direct2D), the text engine the
// Start menu and the rest of Windows 11 use. Drawing onto a fully
// transparent picture, it works out each pixel's coverage directly, with the
// same smoothing Windows uses for text on see-through backgrounds, so the
// letters come out as crisp and even as the Start menu's. (If DirectWrite
// isn't available, for some reason, GDI's DrawText is used instead.)
//
// Working out coverage takes a little time, so each label's is worked out
// once and remembered (PopupItem::labelMask), which keeps the sliding
// animations smooth.

// The Direct2D and DirectWrite "factories", which make everything else.
// Created on first use, and released when the mod unloads
// (ReleaseTextFactories, called from Wh_ModUninit).
//
// [[clang::no_destroy]]: when Explorer itself exits (a restart, signing out
// or shutting down), Windhawk doesn't call Wh_ModUninit, and C++ would
// release these automatically at the very end. By then Windows has already
// stopped Explorer's other threads, and releasing them could get stuck on a
// lock one of those threads held, hanging or crashing Explorer as it exits.
// This tells C++ not to: Windows reclaims everything when Explorer exits
// anyway.
[[clang::no_destroy]] ComPtr<ID2D1Factory> g_d2dFactory;
[[clang::no_destroy]] ComPtr<IDWriteFactory> g_writeFactory;
std::mutex g_textLock;  // In case two threads draw text at once.

bool EnsureTextFactories() {
    if (g_d2dFactory && g_writeFactory) {
        return true;
    }
    if (!g_d2dFactory &&
        FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED, g_d2dFactory.GetAddressOf()))) {
        return false;
    }
    if (!g_writeFactory &&
        FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                   (IUnknown**)g_writeFactory.GetAddressOf()))) {
        return false;
    }
    return true;
}

void ReleaseTextFactories() {
    std::lock_guard<std::mutex> lock(g_textLock);
    g_writeFactory.Reset();
    g_d2dFactory.Reset();
}

// Lays out `text` in a `width` x `height` box, matching the DrawText flags
// the mod uses: DT_LEFT/DT_CENTER/DT_RIGHT, DT_VCENTER, DT_SINGLELINE or
// DT_WORDBREAK, and DT_END_ELLIPSIS (text that doesn't fit ends with "...").
// The font is the same one as the GDI font `font` (its name, size and
// weight). Hold g_textLock.
ComPtr<IDWriteTextLayout> CreateTextLayout(HFONT font, const std::wstring& text, float width,
                                           float height, UINT format) {
    LOGFONTW logFont = {};
    if (!GetObjectW(font, sizeof(logFont), &logFont)) {
        return nullptr;
    }
    // A negative height is the letters' size in pixels, which is what
    // DirectWrite wants (we draw at 96 DPI, where its units are pixels).
    float size = logFont.lfHeight < 0 ? (float)-logFont.lfHeight
                                      : std::max(1.0f, logFont.lfHeight * 0.8f);
    ComPtr<IDWriteTextFormat> textFormat;
    if (FAILED(g_writeFactory->CreateTextFormat(
            logFont.lfFaceName, nullptr,
            (DWRITE_FONT_WEIGHT)(logFont.lfWeight ? logFont.lfWeight : FW_NORMAL),
            logFont.lfItalic ? DWRITE_FONT_STYLE_ITALIC : DWRITE_FONT_STYLE_NORMAL,
            DWRITE_FONT_STRETCH_NORMAL, size, L"", &textFormat))) {
        return nullptr;
    }
    textFormat->SetTextAlignment((format & DT_CENTER)  ? DWRITE_TEXT_ALIGNMENT_CENTER
                                 : (format & DT_RIGHT) ? DWRITE_TEXT_ALIGNMENT_TRAILING
                                                       : DWRITE_TEXT_ALIGNMENT_LEADING);
    textFormat->SetParagraphAlignment((format & DT_VCENTER) ? DWRITE_PARAGRAPH_ALIGNMENT_CENTER
                                                            : DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
    // Long words that don't fit on a line are broken, like DT_EDITCONTROL.
    textFormat->SetWordWrapping((format & DT_SINGLELINE) ? DWRITE_WORD_WRAPPING_NO_WRAP
                                                         : DWRITE_WORD_WRAPPING_EMERGENCY_BREAK);

    ComPtr<IDWriteTextLayout> layout;
    if (FAILED(g_writeFactory->CreateTextLayout(text.c_str(), (UINT32)text.size(),
                                                textFormat.Get(), width, height, &layout))) {
        return nullptr;
    }
    if (format & DT_END_ELLIPSIS) {
        // "..." at the end of the last line that fits.
        ComPtr<IDWriteInlineObject> ellipsis;
        if (SUCCEEDED(g_writeFactory->CreateEllipsisTrimmingSign(textFormat.Get(), &ellipsis))) {
            DWRITE_TRIMMING trimming = {DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
            layout->SetTrimming(&trimming, ellipsis.Get());
        }
    }
    return layout;
}

// The older way, with GDI: draw the text white on black, and read how
// bright each pixel came out as its coverage. Only used if DirectWrite
// can't be.
TextMask RenderTextMaskWithGdi(HFONT font, const std::wstring& text, int width, int height,
                               UINT format) {
    TextMask mask;
    BITMAPINFO info = {};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height;  // Negative = top row first.
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bitmap || !bits) {
        return mask;
    }
    memset(bits, 0, (size_t)width * height * 4);  // Black.

    HDC dc = CreateCompatibleDC(nullptr);
    HGDIOBJ previousBitmap = SelectObject(dc, bitmap);
    HGDIOBJ previousFont = SelectObject(dc, font);
    SetTextColor(dc, RGB(255, 255, 255));
    SetBkMode(dc, TRANSPARENT);
    RECT area = {0, 0, width, height};
    DrawTextW(dc, text.c_str(), -1, &area, format);
    GdiFlush();  // Make sure GDI has finished drawing before we read the pixels.

    mask.width = width;
    mask.height = height;
    mask.coverage.resize((size_t)width * height);
    const Pixel* pixels = (const Pixel*)bits;
    for (size_t i = 0; i < mask.coverage.size(); i++) {
        mask.coverage[i] = std::max({pixels[i].r, pixels[i].g, pixels[i].b});
    }

    SelectObject(dc, previousFont);
    SelectObject(dc, previousBitmap);
    DeleteDC(dc);
    DeleteObject(bitmap);
    return mask;
}

// Works out the coverage of `text` drawn in a `width` x `height` box. `font`
// and `format` are as for GDI's DrawText (see CreateTextLayout).
TextMask RenderTextMask(HFONT font, const std::wstring& text, int width, int height,
                        UINT format) {
    TextMask mask;
    if (width <= 0 || height <= 0) {
        return mask;
    }

    // A transparent picture for Direct2D to draw into.
    BITMAPINFO info = {};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height;  // Negative = top row first.
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bitmap || !bits) {
        return mask;
    }
    memset(bits, 0, (size_t)width * height * 4);
    HDC dc = CreateCompatibleDC(nullptr);
    HGDIOBJ previousBitmap = SelectObject(dc, bitmap);

    bool drawn = false;
    {
        std::lock_guard<std::mutex> lock(g_textLock);
        ComPtr<ID2D1DCRenderTarget> target;
        ComPtr<ID2D1SolidColorBrush> white;
        ComPtr<IDWriteTextLayout> layout;
        // Drawn by the processor ("software"), not the graphics card: for small
        // pictures that's quicker than sending them to the card and back.
        D2D1_RENDER_TARGET_PROPERTIES properties = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_SOFTWARE,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96.0f,
            96.0f);
        RECT area = {0, 0, width, height};
        if (EnsureTextFactories() &&
            SUCCEEDED(g_d2dFactory->CreateDCRenderTarget(&properties, &target)) &&
            SUCCEEDED(target->BindDC(dc, &area)) &&
            SUCCEEDED(target->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1), &white)) &&
            (layout = CreateTextLayout(font, text, (float)width, (float)height, format))) {
            target->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
            target->BeginDraw();
            target->Clear(D2D1::ColorF(0, 0, 0, 0));
            target->DrawTextLayout(D2D1::Point2F(0, 0), layout.Get(), white.Get(),
                                   D2D1_DRAW_TEXT_OPTIONS_CLIP);
            drawn = SUCCEEDED(target->EndDraw());
        }
    }

    if (drawn) {
        GdiFlush();
        mask.width = width;
        mask.height = height;
        mask.coverage.resize((size_t)width * height);
        const Pixel* pixels = (const Pixel*)bits;
        for (size_t i = 0; i < mask.coverage.size(); i++) {
            mask.coverage[i] = pixels[i].a;  // White, so the opacity is the coverage.
        }
    }
    SelectObject(dc, previousBitmap);
    DeleteDC(dc);
    DeleteObject(bitmap);

    return drawn ? mask : RenderTextMaskWithGdi(font, text, width, height, format);
}

// Draws one app: an optional rounded background, the icon, and the name
// underneath (up to two lines). In the list view: the icon on the left, the
// name beside it, and its size or "Folder" on the right.
void DrawPopupApp(IconCanvas& canvas, PopupItem& item, const RECT& cell,
                  COLORREF fillColor, float fillOpacity, const PopupColors& colors) {
    if (fillOpacity > 0) {
        canvas.FillRoundedRect((float)cell.left + Px(2), (float)cell.top + Px(2),
                               (float)cell.right - Px(2), (float)cell.bottom - Px(2),
                               (float)Px(6), fillColor, fillOpacity);
    }

    int iconPixels = Px(ItemIconSize());
    if (!item.iconLoaded) {
        item.icon = LoadItemIcon(item.path, iconPixels);
        item.iconLoaded = true;
    }

    if (g_popup.listView) {
        int iconLeft = cell.left + Px(10);
        canvas.DrawImage(item.icon, iconLeft,
                         cell.top + (cell.bottom - cell.top - iconPixels) / 2);
        int detailWidth = item.detail.empty() ? 0 : Px(76);
        RECT label = {iconLeft + iconPixels + Px(10), cell.top,
                      cell.right - Px(10) - detailWidth, cell.bottom};
        int width = label.right - label.left, height = label.bottom - label.top;
        if (!item.labelIsList || item.labelMask.width != width ||
            item.labelMask.height != height) {
            item.labelMask = RenderTextMask(
                g_popup.labelFont, item.name, width, height,
                DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
            item.labelIsList = true;
        }
        canvas.BlendMask(item.labelMask, label.left, label.top, colors.text);

        if (detailWidth > 0) {
            RECT detail = {label.right, cell.top, cell.right - Px(10), cell.bottom};
            width = detail.right - detail.left;
            if (item.detailMask.width != width || item.detailMask.height != height) {
                item.detailMask = RenderTextMask(
                    g_popup.labelFont, item.detail, width, height,
                    DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
            }
            canvas.BlendMask(item.detailMask, detail.left, detail.top, colors.dimText);
        }
        return;
    }

    canvas.DrawImage(item.icon, cell.left + (Px(CellWidth()) - iconPixels) / 2,
                     cell.top + Px(IconTop()));

    if (!g_popup.showLabels) {
        return;
    }
    RECT label = {cell.left + Px(4),
                  cell.top + Px(IconTop()) + iconPixels + Px(Layout::labelGap),
                  cell.right - Px(4), cell.bottom - Px(4)};
    int width = label.right - label.left, height = label.bottom - label.top;
    if (item.labelIsList || item.labelMask.width != width || item.labelMask.height != height) {
        item.labelMask = RenderTextMask(
            g_popup.labelFont, item.name, width, height,
            DT_CENTER | DT_WORDBREAK | DT_END_ELLIPSIS | DT_EDITCONTROL | DT_NOPREFIX);
        item.labelIsList = false;
    }
    canvas.BlendMask(item.labelMask, label.left, label.top, colors.text);
}

// Where the lifted app is drawn while rearranging: under the mouse, held at
// the same spot you grabbed it.
RECT FloatingCellRect() {
    RECT cell;
    cell.left = g_popup.cursor.x - g_popup.grabOffset.x;
    cell.top = g_popup.cursor.y - g_popup.grabOffset.y;
    cell.right = cell.left + Px(CellWidth());
    cell.bottom = cell.top + Px(CellHeight());
    return cell;
}

// Draws the whole popup into a canvas, then copies it to the screen in one go
// (so there's no flicker).
// For the open/close animation: resizes the finished picture to the window's
// current size, and fades it. Each target pixel blends the four nearest
// source pixels ("bilinear" sampling), so it looks smooth rather than blocky.
std::vector<Pixel> ScaleAndFade(const IconCanvas& canvas, int width, int height,
                                float opacity) {
    std::vector<Pixel> result((size_t)width * height);
    const std::vector<Pixel>& source = canvas.Pixels();
    int sourceWidth = canvas.Width(), sourceHeight = canvas.Height();

    for (int y = 0; y < height; y++) {
        float sourceY = std::clamp((y + 0.5f) * sourceHeight / height - 0.5f, 0.0f,
                                   (float)(sourceHeight - 1));
        int y0 = (int)sourceY, y1 = std::min(y0 + 1, sourceHeight - 1);
        float fy = sourceY - y0;
        for (int x = 0; x < width; x++) {
            float sourceX = std::clamp((x + 0.5f) * sourceWidth / width - 0.5f, 0.0f,
                                       (float)(sourceWidth - 1));
            int x0 = (int)sourceX, x1 = std::min(x0 + 1, sourceWidth - 1);
            float fx = sourceX - x0;

            const Pixel& a = source[(size_t)y0 * sourceWidth + x0];
            const Pixel& b = source[(size_t)y0 * sourceWidth + x1];
            const Pixel& c = source[(size_t)y1 * sourceWidth + x0];
            const Pixel& d = source[(size_t)y1 * sourceWidth + x1];
            auto mix = [&](BYTE Pixel::*channel) {
                float top = a.*channel + (b.*channel - a.*channel) * fx;
                float bottom = c.*channel + (d.*channel - c.*channel) * fx;
                return (BYTE)std::lround((top + (bottom - top) * fy) * opacity);
            };
            result[(size_t)y * width + x] = {mix(&Pixel::b), mix(&Pixel::g),
                                             mix(&Pixel::r), mix(&Pixel::a)};
        }
    }
    return result;
}

void PaintPopup(HWND window, HDC screen) {
    RECT client;
    GetClientRect(window, &client);
    if (client.right <= 0 || client.bottom <= 0 || g_popup.layoutSize.cx <= 0) {
        return;
    }
    PopupColors colors = GetPopupColors();

    // Always draw the popup at its full size. While it's animating, the
    // window is smaller, and the finished picture is scaled down to fit.
    int fullWidth = g_popup.layoutSize.cx, fullHeight = g_popup.layoutSize.cy;
    IconCanvas canvas(fullWidth, fullHeight);

    // With the blur, the background is left fully see-through, and Windows
    // shows the blurred desktop there. Otherwise, fill it in.
    if (!g_popup.glass) {
        canvas.FillAll(colors.background);
    }

    // Title: the group's name. Hovering shows a highlight and a pencil, to
    // hint that you can click to rename. While renaming, the text box sits on
    // top, and we draw a field behind it with a coloured line underneath, like
    // Windows 11 text fields.
    RECT titleRect = PopupTitleRect(fullWidth);
    bool renaming = g_popup.renameBox != nullptr;
    if (renaming) {
        canvas.FillRoundedRect((float)titleRect.left, (float)titleRect.top,
                               (float)titleRect.right, (float)titleRect.bottom,
                               (float)Px(6), colors.field, 1.0f);
        canvas.FillRoundedRect((float)titleRect.left + Px(4), (float)titleRect.bottom - Px(2),
                               (float)titleRect.right - Px(4), (float)titleRect.bottom,
                               (float)Px(1), colors.accent, 1.0f);
    } else if (g_popup.titleHovered) {
        canvas.FillRoundedRect((float)titleRect.left, (float)titleRect.top,
                               (float)titleRect.right, (float)titleRect.bottom,
                               (float)Px(6), colors.shade,
                               g_popup.titlePressed ? colors.pressedOpacity
                                                    : colors.hoverOpacity);
    }

    if (!renaming) {
        RECT text = {titleRect.left + Px(8), titleRect.top, titleRect.right - Px(32),
                     titleRect.bottom};
        int width = text.right - text.left, height = text.bottom - text.top;
        if (g_popup.titleMaskText != g_popup.title || g_popup.titleMask.width != width ||
            g_popup.titleMask.height != height) {
            g_popup.titleMask = RenderTextMask(
                g_popup.titleFont, g_popup.title, width, height,
                DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
            g_popup.titleMaskText = g_popup.title;
        }
        canvas.BlendMask(g_popup.titleMask, text.left, text.top, colors.text);

        if (g_popup.titleHovered) {
            RECT pencil = {titleRect.right - Px(32), titleRect.top, titleRect.right - Px(8),
                           titleRect.bottom};
            TextMask symbol = RenderTextMask(g_popup.symbolFont, L"\xE70F",
                                             pencil.right - pencil.left,
                                             pencil.bottom - pencil.top,
                                             DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            canvas.BlendMask(symbol, pencil.left, pencil.top, colors.dimText);
        }
    }

    // The gear button: highlighted when hovered, and while its panel is open.
    RECT gear = PopupGearRect(fullWidth);
    bool panelOpen = IsSettingsPanelOpen();
    if (g_popup.gearHovered || panelOpen) {
        float strength = (g_popup.gearPressed || panelOpen) ? colors.pressedOpacity * 2
                                                            : colors.hoverOpacity;
        canvas.FillRoundedRect((float)gear.left, (float)gear.top, (float)gear.right,
                               (float)gear.bottom, (float)Px(6), colors.shade, strength);
    }
    TextMask gearSymbol = RenderTextMask(g_popup.symbolFont, L"\xE713", gear.right - gear.left,
                                         gear.bottom - gear.top,
                                         DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    canvas.BlendMask(gearSymbol, gear.left, gear.top,
                     (g_popup.gearHovered || panelOpen) ? colors.text : colors.dimText);

    // The "open in File Explorer" button: an open folder symbol.
    RECT openButton = PopupOpenRect(fullWidth);
    if (g_popup.openHovered) {
        canvas.FillRoundedRect((float)openButton.left, (float)openButton.top,
                               (float)openButton.right, (float)openButton.bottom, (float)Px(6),
                               colors.shade,
                               g_popup.openPressed ? colors.pressedOpacity : colors.hoverOpacity);
    }
    TextMask openSymbol = RenderTextMask(g_popup.symbolFont, L"\xE838",
                                         openButton.right - openButton.left,
                                         openButton.bottom - openButton.top,
                                         DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    canvas.BlendMask(openSymbol, openButton.left, openButton.top,
                     g_popup.openHovered ? colors.text : colors.dimText);

    if (g_popup.items.empty()) {
        RECT message = {0, ContentTop(), fullWidth, ContentTop() + g_popup.viewportHeight};
        TextMask text = RenderTextMask(g_popup.labelFont,
                                       Tr(g_popup.isGroup ? Text::GroupEmpty
                                                          : Text::FolderEmpty),
                                       message.right - message.left,
                                       message.bottom - message.top,
                                       DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        canvas.BlendMask(text, message.left, message.top, colors.dimText);
    }

    // Each app, drawn where it currently is, moved up by the scroll
    // position, and only inside the scrolling area (fading out at an edge
    // with more to scroll to). Apps out of view are skipped. The highlight
    // shows which app the mouse is over, a little fainter while the button
    // is held down on it, so you can see a click is in progress.
    int viewTop = ContentTop(), viewBottom = ContentTop() + g_popup.viewportHeight;
    int scrolled = (int)std::lround(g_popup.scroll);
    int fade = Px(16);
    canvas.SetClip(viewTop, viewBottom, scrolled > 0 ? fade : 0,
                   scrolled < MaxScroll() ? fade : 0);
    for (int i = 0; i < (int)g_popup.items.size(); i++) {
        if (g_popup.reordering && i == g_popup.dragged) {
            continue;  // The lifted app is drawn last, on top of the others.
        }
        PopupItem& item = g_popup.items[i];
        RECT cell;
        cell.left = (int)std::lround(item.x);
        cell.top = (int)std::lround(item.y) - scrolled;
        cell.right = cell.left + Px(CellWidth());
        cell.bottom = cell.top + Px(CellHeight());
        if (cell.bottom <= viewTop || cell.top >= viewBottom) {
            continue;
        }

        float highlight = 0;
        if (!g_popup.reordering && (i == g_popup.hovered || i == g_popup.keyboard)) {
            highlight = (i == g_popup.pressed) ? colors.pressedOpacity : colors.hoverOpacity;
        }
        DrawPopupApp(canvas, item, cell, colors.shade, highlight, colors);
    }
    canvas.ClearClip();

    // The scroll bar, if there's anything to scroll: thin, and wider while
    // the mouse is over it.
    RECT thumb;
    if (ScrollThumbRect(fullWidth, &thumb)) {
        bool active = g_popup.scrollHovered || g_popup.scrollDragging;
        int barWidth = Px(active ? 6 : 3);
        float right = (float)thumb.right - Px(2);
        canvas.FillRoundedRect(right - barWidth, (float)thumb.top, right, (float)thumb.bottom,
                               barWidth / 2.0f, colors.text, active ? 0.55f : 0.35f);
    }

    // The app being rearranged, "lifted" under the mouse. It gets a mostly
    // solid tile, so it stays readable as it passes over the other apps.
    if (g_popup.reordering) {
        DrawPopupApp(canvas, g_popup.items[g_popup.dragged], FloatingCellRect(),
                     colors.field, 0.92f, colors);
    }

    // High contrast themes rely on clear outlines.
    if (g_popup.highContrast) {
        canvas.FillRoundedRect(0, 0, (float)fullWidth, (float)fullHeight, (float)Px(8), 0, 0,
                               colors.text, 1.0f, (float)Px(1));
    }

    // Copy the canvas to the screen (scaled and faded, if animating). Its
    // see-through pixels stay see-through, which is what lets the blur show.
    std::vector<Pixel> scaled;
    const Pixel* finished = canvas.Pixels().data();
    if (client.right != fullWidth || client.bottom != fullHeight ||
        g_popup.contentOpacity < 1) {
        scaled = ScaleAndFade(canvas, client.right, client.bottom, g_popup.contentOpacity);
        finished = scaled.data();
    }

    BITMAPINFO info = {};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = client.right;
    info.bmiHeader.biHeight = -client.bottom;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP buffer = CreateDIBSection(screen, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!buffer || !bits) {
        return;
    }
    memcpy(bits, finished, (size_t)client.right * client.bottom * sizeof(Pixel));
    HDC dc = CreateCompatibleDC(screen);
    HGDIOBJ previousBitmap = SelectObject(dc, buffer);
    BitBlt(screen, 0, 0, client.right, client.bottom, dc, 0, 0, SRCCOPY);
    SelectObject(dc, previousBitmap);
    DeleteDC(dc);
    DeleteObject(buffer);
}

void SetPopupHovered(HWND window, int index) {
    if (index != g_popup.hovered) {
        g_popup.hovered = index;
        InvalidateRect(window, nullptr, FALSE);  // Ask Windows to repaint.
    }
}

void LaunchPopupItem(HWND window, int index) {
    // Copy the path first: closing the popup frees the item list.
    std::wstring path = g_popup.items[index].path;
    DestroyWindow(window);
    RecordRecentApp(path);

    SHELLEXECUTEINFOW info = {};
    info.cbSize = sizeof(info);
    info.lpFile = path.c_str();
    info.nShow = SW_SHOWNORMAL;
    if (!ShellExecuteExW(&info)) {
        Wh_Log(L"Couldn't launch it (error %u)", (unsigned)GetLastError());
    }
}

// Opens the group (or folder) as a normal File Explorer window.
void OpenFolderInExplorer(HWND window) {
    std::wstring path = g_popup.folderPath;
    DestroyWindow(window);

    SHELLEXECUTEINFOW info = {};
    info.cbSize = sizeof(info);
    info.lpVerb = L"open";
    info.lpFile = path.c_str();
    info.nShow = SW_SHOWNORMAL;
    if (!ShellExecuteExW(&info)) {
        Wh_Log(L"Couldn't open the folder (error %u)", (unsigned)GetLastError());
    }
}

// --- Renaming ----------------------------------------------------------------

// Windows doesn't allow some characters in file and folder names, or names
// that end in a space or dot. Tidy up whatever was typed.
std::wstring CleanGroupName(std::wstring name) {
    name.erase(std::remove_if(name.begin(), name.end(),
                              [](wchar_t c) {
                                  return c < 32 || wcschr(L"\\/:*?\"<>|", c) != nullptr;
                              }),
               name.end());
    size_t start = name.find_first_not_of(L' ');
    if (start == std::wstring::npos) {
        return L"";
    }
    name = name.substr(start);
    while (!name.empty() && (name.back() == L' ' || name.back() == L'.')) {
        name.pop_back();
    }
    return name;
}

// Renames the group folder. The desktop label updates by itself, and the
// group watcher (section 7) notices the rename and fixes up the icon.
void RenameGroup(const std::wstring& typedName) {
    HWND popupWindow = g_popupWindow;
    if (!popupWindow) {
        return;
    }
    std::wstring oldPath = g_popup.folderPath;
    size_t lastSlash = oldPath.find_last_of(L'\\');
    std::wstring parent = oldPath.substr(0, lastSlash);
    std::wstring oldName = oldPath.substr(lastSlash + 1);

    std::wstring newName = CleanGroupName(typedName);
    if (newName.empty() || newName == oldName) {
        return;
    }
    std::wstring newPath = parent + L"\\" + newName;

    // Changing only capital letters ("games" to "Games") is fine, but any
    // other name that's already taken isn't.
    if (_wcsicmp(newName.c_str(), oldName.c_str()) != 0 &&
        GetFileAttributesW(newPath.c_str()) != INVALID_FILE_ATTRIBUTES) {
        Wh_Log(L"Can't rename the group: \"%s\" already exists", newName.c_str());
        MessageBeep(MB_ICONWARNING);
        return;
    }

    // IFileOperation again, so Ctrl+Z on the desktop undoes the rename.
    ComPtr<IFileOperation> operation;
    ComPtr<IShellItem> folder;
    if (FAILED(CoCreateInstance(CLSID_FileOperation, nullptr, CLSCTX_ALL,
                                IID_PPV_ARGS(&operation))) ||
        FAILED(SHCreateItemFromParsingName(oldPath.c_str(), nullptr,
                                           IID_PPV_ARGS(&folder)))) {
        Wh_Log(L"Couldn't start renaming the group");
        return;
    }
    operation->SetOperationFlags(FOF_ALLOWUNDO);
    operation->SetOwnerWindow(popupWindow);
    operation->RenameItem(folder.Get(), newName.c_str(), nullptr);
    HRESULT result = operation->PerformOperations();
    BOOL aborted = FALSE;
    operation->GetAnyOperationsAborted(&aborted);
    if (FAILED(result) || aborted) {
        Wh_Log(L"Couldn't rename the group (error 0x%08X)", (unsigned)result);
        return;
    }

    Wh_Log(L"Renamed group \"%s\" to \"%s\"", oldName.c_str(), newName.c_str());
    // If another group's popup opened while the rename prompt was showing,
    // leave its state alone; the group watcher/tile sync still updates the
    // tile name.
    if (g_popupWindow != popupWindow || g_popup.folderPath != oldPath) {
        RequestTilesSync();
        return;
    }
    g_popup.folderPath = newPath;
    g_popup.title = newName;
    // The apps' paths include the folder name, so update those too.
    for (PopupItem& item : g_popup.items) {
        item.path = newPath + item.path.substr(oldPath.size());
    }
    RequestTilesSync();  // Show the new name under the tile straight away.
}

// The rename box is a standard Windows EDIT control. It does almost
// everything for us (typing, selecting, copy and paste). We subclass it only
// to catch Enter (keep the name), Esc (cancel) and clicking away (keep).
// Instead of finishing straight away, it posts a message to the popup: a
// window shouldn't be destroyed while it's still handling one of its own
// messages.
LRESULT CALLBACK RenameBoxProc(HWND box, UINT message, WPARAM wParam, LPARAM lParam,
                               UINT_PTR id, DWORD_PTR) {
    BusyScope busy;
    switch (message) {
        case WM_KEYDOWN:
            if (wParam == VK_RETURN || wParam == VK_ESCAPE) {
                PostMessageW(GetParent(box), kMsgFinishRename, wParam == VK_RETURN, 0);
                return 0;
            }
            break;

        case WM_CHAR:
            // Stop the "ding" Windows plays for Enter/Esc in a one-line box.
            if (wParam == VK_RETURN || wParam == VK_ESCAPE) {
                return 0;
            }
            break;

        case WM_KILLFOCUS:
            PostMessageW(GetParent(box), kMsgFinishRename, 1, 0);
            break;

        case WM_NCDESTROY:
            RemoveWindowSubclass(box, RenameBoxProc, id);
            break;
    }
    return DefSubclassProc(box, message, wParam, lParam);
}

void StartRename(HWND window) {
    if (g_popup.renameBox) {
        return;
    }

    // Size the box to one line of title text, centred in the title area.
    // Use the popup's full layout width: while the opening animation runs the
    // client rect is still only the icon-sized starting rect, which would give
    // the edit box a zero/negative width.
    RECT client;
    GetClientRect(window, &client);
    int layoutWidth = g_popup.layoutSize.cx > 0 ? g_popup.layoutSize.cx : client.right;
    RECT titleRect = PopupTitleRect(layoutWidth);
    HDC dc = GetDC(window);
    HGDIOBJ previousFont = SelectObject(dc, g_popup.titleFont);
    TEXTMETRICW metrics = {};
    GetTextMetricsW(dc, &metrics);
    SelectObject(dc, previousFont);
    ReleaseDC(window, dc);
    int height = metrics.tmHeight;
    int top = titleRect.top + (titleRect.bottom - titleRect.top - height) / 2;

    HWND box = CreateWindowExW(0, L"EDIT", g_popup.title.c_str(),
                               WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
                               titleRect.left + Px(8), top,
                               titleRect.right - titleRect.left - Px(16), height,
                               window, nullptr, g_module, nullptr);
    if (!box) {
        return;
    }
    g_popup.renameBox = box;
    g_popup.renameBoxBrush = CreateSolidBrush(GetPopupColors().field);

    // The text box draws itself with GDI, which on the blurred background
    // would come out see-through and garbled. Making it a "layered" window
    // with full opacity (255) tells Windows to show it solid.
    if (g_popup.glass) {
        SetWindowLongPtrW(box, GWL_EXSTYLE, GetWindowLongPtrW(box, GWL_EXSTYLE) | WS_EX_LAYERED);
        SetLayeredWindowAttributes(box, 0, 255, LWA_ALPHA);
    }

    SendMessageW(box, WM_SETFONT, (WPARAM)g_popup.titleFont, FALSE);
    SendMessageW(box, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN, 0);
    SendMessageW(box, EM_LIMITTEXT, 100, 0);
    SetWindowSubclass(box, RenameBoxProc, 1, 0);
    SendMessageW(box, EM_SETSEL, 0, -1);  // Select all, ready to type over.
    SetFocus(box);
    InvalidateRect(window, nullptr, FALSE);
}

// Ends renaming. `keep` applies the typed name. `refocus` gives the keyboard
// back to the popup (so Esc closes it), which only makes sense if the popup
// is still the active window.
void FinishRename(HWND window, bool keep, bool refocus) {
    HWND box = g_popup.renameBox;
    if (!box) {
        return;  // Already finished (this can be asked twice; see above).
    }
    g_popup.renameBox = nullptr;

    WCHAR typed[MAX_PATH] = L"";
    GetWindowTextW(box, typed, ARRAYSIZE(typed));
    if (refocus) {
        SetFocus(window);
    }
    DestroyWindow(box);
    if (g_popup.renameBoxBrush) {
        DeleteObject(g_popup.renameBoxBrush);
        g_popup.renameBoxBrush = nullptr;
    }

    if (keep) {
        RenameGroup(typed);
    }
    InvalidateRect(window, nullptr, FALSE);
}

// --- Dragging apps out -------------------------------------------------------
//
// To drag a file, Windows needs an "IDataObject" describing it. The file's
// IShellItem can make one for us (BindToHandler with BHID_DataObject), and
// SHDoDragDrop runs the drag. Whatever you drop onto (the desktop, a folder,
// the taskbar...) decides what happens; dropping onto the desktop moves the
// app out of the group.
//
// The popup hides while you drag, so you can drop onto the desktop under it.

void DragAppOut(HWND window, int index) {
    std::wstring path = g_popup.items[index].path;
    g_popup.pressed = -1;
    if (GetCapture() == window) {
        ReleaseCapture();
    }

    ComPtr<IShellItem> item;
    ComPtr<IDataObject> data;
    if (FAILED(SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(&item))) ||
        FAILED(item->BindToHandler(nullptr, BHID_DataObject, IID_PPV_ARGS(&data)))) {
        Wh_Log(L"Couldn't start dragging \"%s\"", path.c_str());
        return;
    }

    // Show the app's icon under the pointer while dragging.
    ComPtr<IDragSourceHelper> dragImageHelper;
    if (SUCCEEDED(CoCreateInstance(CLSID_DragDropHelper, nullptr, CLSCTX_INPROC_SERVER,
                                   IID_PPV_ARGS(&dragImageHelper)))) {
        int size = Px(ItemIconSize());
        SHDRAGIMAGE image = {};
        image.sizeDragImage = {size, size};
        image.ptOffset = {size / 2, size / 2};
        image.hbmpDragImage = GetItemIcon(path, size);
        image.crColorKey = CLR_NONE;
        // On success the helper owns the picture; otherwise we delete it.
        if (image.hbmpDragImage &&
            FAILED(dragImageHelper->InitializeFromBitmap(&image, data.Get()))) {
            DeleteObject(image.hbmpDragImage);
        }
    }

    CloseSettingsPanel();
    g_popup.draggingOut = true;
    g_draggingFromPopup = true;
    ShowWindow(window, SW_HIDE);

    DWORD effect = DROPEFFECT_NONE;
    HRESULT result = SHDoDragDrop(window, data.Get(), nullptr,
                                  DROPEFFECT_MOVE | DROPEFFECT_COPY | DROPEFFECT_LINK,
                                  &effect);

    g_draggingFromPopup = false;
    (void)result;  // Whatever happened, the popup closes now.
    DestroyWindow(window);
}

// --- Rearranging apps --------------------------------------------------------
//
// Pressing on an app and moving the mouse "lifts" it: it follows the pointer,
// and the other apps slide aside to show where it would go. Letting go puts
// it there and saves the new order. Moving past the popup's edge switches to
// dragging the app out of the group instead (DragAppOut, above).
//
// The sliding is a simple animation. A timer fires about 60 times a second,
// and each time, every app moves a third of the way from where it's drawn to
// where it belongs. That gives a quick start and a gentle stop.

constexpr UINT_PTR kAnimationTimer = 1;

// The order apps are shown in right now. Normally that's the item list's
// order, but while rearranging, the lifted app is moved to the slot under the
// mouse and the others shuffle along to make room.
std::vector<int> DisplayOrder() {
    std::vector<int> order;
    for (int i = 0; i < (int)g_popup.items.size(); i++) {
        if (!g_popup.reordering || i != g_popup.dragged) {
            order.push_back(i);
        }
    }
    if (g_popup.reordering) {
        order.insert(order.begin() + g_popup.reorderSlot, g_popup.dragged);
    }
    return order;
}

// The slot whose centre is nearest the mouse (`point` is a content position).
int SlotNearest(POINT point, int clientWidth) {
    int nearest = 0;
    long long nearestDistance = LLONG_MAX;
    for (int slot = 0; slot < (int)g_popup.items.size(); slot++) {
        RECT cell = PopupCellRect(slot, clientWidth);
        long long dx = (cell.left + cell.right) / 2 - point.x;
        long long dy = (cell.top + cell.bottom) / 2 - point.y;
        if (dx * dx + dy * dy < nearestDistance) {
            nearestDistance = dx * dx + dy * dy;
            nearest = slot;
        }
    }
    return nearest;
}

// Moves every app one step closer to its slot. Returns false once they've
// all arrived.
bool StepAnimation(HWND window) {
    RECT client;
    GetClientRect(window, &client);
    bool stillMoving = false;
    auto step = [&](float& position, float goal) {
        float distance = goal - position;
        if (std::fabs(distance) < 0.5f) {
            position = goal;
        } else {
            position += distance * 0.35f;
            stillMoving = true;
        }
    };

    std::vector<int> order = DisplayOrder();
    for (int slot = 0; slot < (int)order.size(); slot++) {
        PopupItem& item = g_popup.items[order[slot]];
        RECT target = PopupCellRect(slot, client.right);
        step(item.x, (float)target.left);
        step(item.y, (float)target.top);
    }
    return stillMoving;
}

void StartAnimation(HWND window) {
    SetTimer(window, kAnimationTimer, 15, nullptr);  // Every 15 ms.
}

// --- Gliding while scrolling -------------------------------------------------
//
// The mouse wheel moves g_popup.scrollTarget, and a timer glides the scroll
// position towards it, like the animation above. While an app is lifted to
// be rearranged and held near the top or bottom of the scrolling area, the
// timer keeps scrolling that way (faster the closer to the edge), so it can
// go anywhere in a long list.

constexpr UINT_PTR kScrollTimer = 4;

void StartScrolling(HWND window) {
    SetTimer(window, kScrollTimer, 15, nullptr);
}

// The apps' highlight follows the mouse as the contents move under it.
void UpdateHoveredFromCursor(HWND window) {
    if (g_popup.pressed >= 0 || g_popup.reordering) {
        return;
    }
    POINT cursor;
    GetCursorPos(&cursor);
    ScreenToClient(window, &cursor);
    SetPopupHovered(window, PopupHitTest(window, cursor));
}

// One step. Returns false once there's nothing left to do.
bool StepScroll(HWND window) {
    RECT client;
    GetClientRect(window, &client);
    float maxScroll = (float)MaxScroll();

    bool keepGoing = false;
    if (g_popup.reordering) {
        RECT viewport = ViewportRect(client.right);
        int band = Px(32);
        float speed = 0;
        if (g_popup.cursor.y < viewport.top + band) {
            speed = -(float)(viewport.top + band - g_popup.cursor.y) / band;
        } else if (g_popup.cursor.y > viewport.bottom - band) {
            speed = (float)(g_popup.cursor.y - (viewport.bottom - band)) / band;
        }
        speed = std::clamp(speed, -1.5f, 1.5f);
        g_popup.scrollTarget += speed * Px(14);
        keepGoing = (speed < 0 && g_popup.scrollTarget > 0) ||
                    (speed > 0 && g_popup.scrollTarget < maxScroll);
    }
    g_popup.scrollTarget = std::clamp(g_popup.scrollTarget, 0.0f, maxScroll);

    float distance = g_popup.scrollTarget - g_popup.scroll;
    bool moving = std::fabs(distance) >= 0.5f;
    g_popup.scroll = moving ? g_popup.scroll + distance * 0.35f : g_popup.scrollTarget;

    if (g_popup.reordering) {
        // The lifted app is over a different spot now.
        int slot = SlotNearest(ToContent(g_popup.cursor), client.right);
        if (slot != g_popup.reorderSlot) {
            g_popup.reorderSlot = slot;
            StartAnimation(window);
        }
    } else {
        UpdateHoveredFromCursor(window);
    }
    InvalidateRect(window, nullptr, FALSE);
    return moving || keepGoing;
}

// Scrolls by `amount` pixels (negative: up), gliding there.
void ScrollBy(HWND window, float amount) {
    g_popup.scrollTarget =
        std::clamp(g_popup.scrollTarget + amount, 0.0f, (float)MaxScroll());
    StartScrolling(window);
}

// Moves the scroll bar's thumb to follow the mouse while it's dragged.
void DragScrollBar(HWND window, POINT point) {
    RECT client;
    GetClientRect(window, &client);
    RECT track = ScrollTrackRect(client.right);
    RECT thumb;
    if (!ScrollThumbRect(client.right, &thumb)) {
        return;
    }
    int travel = (track.bottom - track.top) - (thumb.bottom - thumb.top);
    if (travel <= 0) {
        return;
    }
    float position = (float)(point.y - g_popup.scrollGrab - track.top) / travel;
    g_popup.scroll = g_popup.scrollTarget =
        std::clamp(position, 0.0f, 1.0f) * (float)MaxScroll();
    InvalidateRect(window, nullptr, FALSE);
}

// Selects an app using the keyboard (arrows or type-ahead search), scrolling
// it into view if needed and highlighting it like the mouse does.
void PopupSelectFromKeyboard(HWND window, int index) {
    if (index < 0 || index >= (int)g_popup.items.size()) {
        return;
    }
    g_popup.keyboard = index;
    RECT client;
    GetClientRect(window, &client);
    RECT cell = PopupCellRect(index, client.right);
    float viewTop = (float)ContentTop();
    float viewBottom = viewTop + g_popup.viewportHeight;
    if (cell.top < viewTop + g_popup.scrollTarget) {
        g_popup.scrollTarget = (float)cell.top - viewTop;
    } else if (cell.bottom > viewBottom + g_popup.scrollTarget) {
        g_popup.scrollTarget = (float)cell.bottom - viewBottom;
    }
    g_popup.scrollTarget =
        std::clamp(g_popup.scrollTarget, 0.0f, (float)MaxScroll());
    if (std::fabs(g_popup.scrollTarget - g_popup.scroll) >= 0.5f) {
        StartScrolling(window);
    }
    InvalidateRect(window, nullptr, FALSE);
}

// --- Closing when the mouse leaves -------------------------------------------
//
// A popup opened by hovering is just a peek: it closes once the mouse has
// been away from it (and from the group's icon) for a moment. Clicking inside
// it makes it stay, like a popup opened by clicking. Nothing closes while
// something's in progress, like a right-click menu or renaming.

constexpr UINT_PTR kLeaveTimer = 5;
constexpr int kCloseAfterLeavingMilliseconds = 400;

void ClosePopupAnimated(HWND window);

void CheckMouseLeft(HWND window) {
    if (!g_popup.closeOnLeave || g_popup.animation == 2) {
        return;
    }
    if (GetForegroundWindow() == window) {
        // You clicked inside it: it stays, and closes when you click away.
        g_popup.closeOnLeave = false;
        KillTimer(window, kLeaveTimer);
        return;
    }
    if (g_popup.menuOpen || g_popup.renameBox || g_popup.reordering ||
        g_popup.draggingOut || g_popup.pressed >= 0 || g_popup.scrollDragging ||
        GetCapture() == window) {
        g_popup.leftTime = 0;
        return;
    }

    POINT cursor;
    GetCursorPos(&cursor);
    RECT popupRect, panelRect = {};
    GetWindowRect(window, &popupRect);
    if (HWND panel = SettingsPanelWindow()) {
        GetWindowRect(panel, &panelRect);
    }
    bool inside = PtInRect(&popupRect, cursor) || PtInRect(&g_popup.itemRect, cursor) ||
                  PtInRect(&panelRect, cursor);
    ULONGLONG now = GetTickCount64();
    if (inside) {
        g_popup.leftTime = 0;
    } else if (!g_popup.leftTime) {
        g_popup.leftTime = now;
    } else if (now - g_popup.leftTime >= kCloseAfterLeavingMilliseconds) {
        ClosePopupAnimated(window);
    }
}

void SaveGroupOrder(const std::wstring& folderPath, const std::vector<PopupItem>& items) {
    std::wstring order;
    for (const PopupItem& item : items) {
        if (!order.empty()) {
            order += L"|";
        }
        order += FileNameOf(item.path);
    }
    WriteGroupValue(folderPath, L"Order", order.c_str());

    // Ask the group watcher (section 7) to redraw the group's icon now, in
    // the background, so the popup's animation stays smooth. (It only
    // redraws if the first four apps are different.)
    RequestGroupCheck(folderPath);
}

void StartReorder(HWND window, int index, POINT point) {
    RECT client;
    GetClientRect(window, &client);
    RECT cell = PopupCellRect(index, client.right);

    g_popup.reordering = true;
    g_popup.dragged = index;
    g_popup.reorderSlot = index;
    POINT pressed = ToContent(g_popup.pressPoint);
    g_popup.grabOffset = {pressed.x - cell.left, pressed.y - cell.top};
    g_popup.cursor = point;
    g_popup.pressed = -1;
    g_popup.hovered = -1;
    InvalidateRect(window, nullptr, FALSE);
}

// Ends rearranging. `keep` applies the new order; otherwise the app goes
// back where it was.
void FinishReorder(HWND window, bool keep) {
    if (!g_popup.reordering) {
        return;
    }
    std::vector<int> order = DisplayOrder();

    // Let the lifted app glide from under the mouse into its slot.
    RECT floating = FloatingCellRect();
    g_popup.items[g_popup.dragged].x = (float)floating.left;
    g_popup.items[g_popup.dragged].y = (float)floating.top + g_popup.scroll;
    g_popup.reordering = false;
    g_popup.dragged = -1;

    bool changed = false;
    for (int slot = 0; slot < (int)order.size(); slot++) {
        changed = changed || order[slot] != slot;
    }
    if (keep && changed) {
        std::vector<PopupItem> rearranged;
        for (int index : order) {
            rearranged.push_back(g_popup.items[index]);
        }
        g_popup.items = rearranged;

        // Arranging apps by hand only makes sense with "My order", so if this
        // group was sorted A to Z, switch it. (Other folders' orders are
        // only kept in Windhawk's storage; see PlaceForData.)
        if (GetGroupSetting(g_popup.folderPath, kSettingSort) != 0) {
            SetGroupOwnSetting(g_popup.folderPath, kSettingSort, 0);
            RefreshSettingsPanel();
        }
        SaveGroupOrder(g_popup.folderPath, g_popup.items);
    }

    StartAnimation(window);
    InvalidateRect(window, nullptr, FALSE);
}

// --- Right-click menus -------------------------------------------------------
//
// Windows can build the same right-click menu Explorer shows for any file or
// folder. We ask the item's IShellItem for its "IContextMenu" object, have it
// fill an empty menu with its commands, show the menu, and then ask it to run
// whichever command was chosen.
//
// Some entries, like "Open with" and "Send to", only build their submenus
// when you open them, and draw their own icons. For that, the menu object
// needs to see a few of our window's messages while the menu is open
// (IContextMenu2 and IContextMenu3 are versions of it that can take them).
// See the top of PopupWindowProc.

// Command numbers the menu object may use. 0 means "nothing chosen".
constexpr UINT kFirstMenuCommand = 1;
constexpr UINT kLastMenuCommand = 0x7FFF;

void ShowContextMenu(HWND window, const std::wstring& path, POINT screenPoint) {
    ComPtr<IShellItem> item;
    ComPtr<IContextMenu> menu;
    if (FAILED(SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(&item))) ||
        FAILED(item->BindToHandler(nullptr, BHID_SFUIObject, IID_PPV_ARGS(&menu)))) {
        Wh_Log(L"Couldn't get the right-click menu for \"%s\"", path.c_str());
        return;
    }

    HMENU popupMenu = CreatePopupMenu();
    if (!popupMenu) {
        return;
    }

    // Shift+right-click shows extra commands, as it does on the desktop.
    bool shiftHeld = GetKeyState(VK_SHIFT) < 0;
    UINT flags = CMF_NORMAL | (shiftHeld ? CMF_EXTENDEDVERBS : 0);
    if (FAILED(menu->QueryContextMenu(popupMenu, 0, kFirstMenuCommand, kLastMenuCommand,
                                      flags))) {
        DestroyMenu(popupMenu);
        return;
    }

    ComPtr<IContextMenu2> menu2;
    ComPtr<IContextMenu3> menu3;
    menu.As(&menu2);
    menu.As(&menu3);
    g_popup.contextMenu2 = menu2.Get();
    g_popup.contextMenu3 = menu3.Get();
    g_popup.menuOpen = true;

    // Show the menu and wait until something is chosen (or it's dismissed).
    // TPM_RETURNCMD makes it return the chosen command's number.
    UINT command = TrackPopupMenuEx(popupMenu, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                    screenPoint.x, screenPoint.y, window, nullptr);
    g_popup.contextMenu2 = nullptr;
    g_popup.contextMenu3 = nullptr;

    if (command < kFirstMenuCommand) {
        // Dismissed without choosing anything. If that was by clicking
        // somewhere else (so the popup isn't the active window any more),
        // close the popup too, as clicking away normally would. Otherwise
        // keep it open.
        DestroyMenu(popupMenu);
        g_popup.menuOpen = false;
        if (GetForegroundWindow() != window) {
            DestroyWindow(window);
        }
        return;
    }

    // Like the Start menu, the popup goes away once you pick a command. Hide
    // it now, and destroy it after the command has run.
    CloseSettingsPanel();
    ShowWindow(window, SW_HIDE);


    // Any windows the command opens (like Properties, or "Are you sure?")
    // belong to the desktop rather than the popup, so they don't vanish
    // when the popup is destroyed.
    HWND owner = g_desktopDefView ? (HWND)g_desktopDefView : GetShellWindow();

    CMINVOKECOMMANDINFOEX invoke = {};
    invoke.cbSize = sizeof(invoke);
    invoke.fMask = CMIC_MASK_UNICODE | CMIC_MASK_PTINVOKE |
                   (shiftHeld ? CMIC_MASK_SHIFT_DOWN : 0) |
                   (GetKeyState(VK_CONTROL) < 0 ? CMIC_MASK_CONTROL_DOWN : 0);
    invoke.hwnd = owner;
    // The command is identified by its number, counted from the first one.
    invoke.lpVerb = MAKEINTRESOURCEA(command - kFirstMenuCommand);
    invoke.lpVerbW = MAKEINTRESOURCEW(command - kFirstMenuCommand);
    invoke.nShow = SW_SHOWNORMAL;
    invoke.ptInvoke = screenPoint;
    HRESULT result = menu->InvokeCommand((CMINVOKECOMMANDINFO*)&invoke);
    if (FAILED(result) && result != HRESULT_FROM_WIN32(ERROR_CANCELLED)) {
        Wh_Log(L"  ...that command failed (error 0x%08X)", (unsigned)result);
    }

    DestroyMenu(popupMenu);
    DestroyWindow(window);
}

// --- Opening and closing animation -------------------------------------------
//
// Like a Start menu folder, the popup grows out of the group's icon as it
// opens, with its contents fading in, and shrinks back into the icon as it
// closes. A timer moves the window a step at a time (about 60 times a
// second). How far along it should be is worked out from the time since the
// animation started, so it takes the same time even if a step runs late.

constexpr UINT_PTR kOpenCloseTimer = 2;
// How long opening takes is a setting ("Animation length"); closing takes
// three quarters of that, as closing should feel quicker.
int OpenCloseMilliseconds(bool opening) {
    return opening ? g_settings.openMilliseconds : g_settings.openMilliseconds * 3 / 4;
}

// A point `progress` (0 to 1) of the way from one rectangle to another.
RECT BlendRects(const RECT& from, const RECT& to, float progress) {
    auto blend = [&](LONG a, LONG b) { return (LONG)std::lround(a + (b - a) * progress); };
    return {blend(from.left, to.left), blend(from.top, to.top), blend(from.right, to.right),
            blend(from.bottom, to.bottom)};
}

void StepOpenClose(HWND window) {
    bool opening = g_popup.animation == 1;
    int duration = OpenCloseMilliseconds(opening);
    float time = std::min(1.0f, (GetTickCount64() - g_popup.animationStart) / (float)duration);

    // "Easing" curves, so the motion doesn't start and stop abruptly:
    // opening starts fast and slows down as it settles; closing starts
    // slowly and speeds up as it disappears.
    float progress = opening ? 1 - std::pow(1 - time, 3.0f) : time * time;

    RECT rect = opening ? BlendRects(g_popup.iconRect, g_popup.fullRect, progress)
                        : BlendRects(g_popup.fullRect, g_popup.iconRect, progress);
    g_popup.contentOpacity = opening ? progress : 1 - progress;
    SetWindowPos(window, nullptr, rect.left, rect.top,
                 std::max(1L, rect.right - rect.left), std::max(1L, rect.bottom - rect.top),
                 SWP_NOZORDER | SWP_NOACTIVATE);
    InvalidateRect(window, nullptr, FALSE);

    if (time >= 1) {
        KillTimer(window, kOpenCloseTimer);
        if (opening) {
            g_popup.animation = 0;
            g_popup.contentOpacity = 1;
        } else {
            DestroyWindow(window);
        }
    }
}

void StartOpenClose(HWND window, int animation) {
    g_popup.animation = animation;
    g_popup.animationStart = GetTickCount64();
    SetTimer(window, kOpenCloseTimer, 15, nullptr);
    StepOpenClose(window);
}

// Closes the popup by shrinking it back into the group's icon (or straight
// away, if animations are turned off).
void ClosePopupAnimated(HWND window) {
    if (g_popup.animation == 2) {
        return;  // Already closing.
    }
    CloseSettingsPanel();
    FinishReorder(window, false);
    if (GetCapture() == window) {
        ReleaseCapture();
    }
    if (!g_settings.animatePopup || !IsWindowVisible(window)) {
        DestroyWindow(window);
        return;
    }
    // If it's still opening, carry on from wherever it's got to.
    RECT current;
    GetWindowRect(window, &current);
    g_popup.fullRect = current;
    g_popup.hovered = -1;
    g_popup.keyboard = -1;
    g_popup.typeSearch.clear();
    StartOpenClose(window, 2);
}

// --- The popup's message handler ---------------------------------------------

// Cancels any dialog box on this thread that belongs to the popup (directly,
// or through the settings panel), as if you'd clicked Cancel.
void CloseDialogsOwnedBy(HWND popup) {
    EnumThreadWindows(
        GetCurrentThreadId(),
        [](HWND window, LPARAM popupParam) -> BOOL {
            WCHAR className[16] = L"";
            GetClassNameW(window, className, ARRAYSIZE(className));
            if (wcscmp(className, L"#32770") != 0) {  // The class of dialog boxes.
                return TRUE;
            }
            for (HWND owner = GetWindow(window, GW_OWNER); owner;
                 owner = GetWindow(owner, GW_OWNER)) {
                if (owner == (HWND)popupParam) {
                    SendMessageW(window, WM_COMMAND, IDCANCEL, 0);
                    break;
                }
            }
            return TRUE;
        },
        (LPARAM)popup);
}

LRESULT CALLBACK PopupWindowProc(HWND window, UINT message, WPARAM wParam,
                                 LPARAM lParam) {
    BusyScope busy;  // Covers right-click menus, renaming and dragging out.
    // While a right-click menu is open, pass the messages it needs for its
    // submenus and icons to the menu object.
    if ((g_popup.contextMenu2 || g_popup.contextMenu3) &&
        (message == WM_INITMENUPOPUP || message == WM_DRAWITEM ||
         message == WM_MEASUREITEM || message == WM_MENUCHAR)) {
        LRESULT result = 0;
        if (g_popup.contextMenu3 &&
            SUCCEEDED(g_popup.contextMenu3->HandleMenuMsg2(message, wParam, lParam, &result))) {
            return result;
        }
        if (g_popup.contextMenu2 && message != WM_MENUCHAR &&
            SUCCEEDED(g_popup.contextMenu2->HandleMenuMsg(message, wParam, lParam))) {
            return message == WM_INITMENUPOPUP ? 0 : TRUE;
        }
    }

    switch (message) {
        case WM_PAINT: {
            PAINTSTRUCT paint;
            HDC dc = BeginPaint(window, &paint);
            PaintPopup(window, dc);
            EndPaint(window, &paint);
            return 0;
        }

        case WM_ERASEBKGND:
            return 1;  // WM_PAINT draws the background, so skip this step.

        case WM_CTLCOLOREDIT: {
            // The rename box asks what colours to use. Match the popup.
            HDC dc = (HDC)wParam;
            PopupColors colors = GetPopupColors();
            SetTextColor(dc, colors.text);
            SetBkColor(dc, colors.field);
            return (LRESULT)g_popup.renameBoxBrush;
        }

        case WM_MOUSEMOVE: {
            if (g_popup.animation) {
                return 0;  // Ignore the mouse while opening or closing.
            }
            if (g_popup.keyboard >= 0) {
                g_popup.keyboard = -1;
                g_popup.typeSearch.clear();
                InvalidateRect(window, nullptr, FALSE);
            }
            // Ask for a WM_MOUSELEAVE message when the mouse leaves.
            if (!g_popup.trackingMouse) {
                TRACKMOUSEEVENT track = {sizeof(track), TME_LEAVE, window, 0};
                TrackMouseEvent(&track);
                g_popup.trackingMouse = true;
            }
            POINT point = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            RECT client;
            GetClientRect(window, &client);

            if (g_popup.scrollDragging) {
                DragScrollBar(window, point);
                return 0;
            }

            // While rearranging, the lifted app follows the mouse, and the
            // others make room. Past the popup's edge, it becomes a drag out
            // of the group. (We get mouse messages even outside the popup,
            // because the mouse is "captured" while the button is down.)
            if (g_popup.reordering) {
                if (!PtInRect(&client, point)) {
                    int index = g_popup.dragged;
                    FinishReorder(window, false);
                    DragAppOut(window, index);
                    return 0;
                }
                g_popup.cursor = point;
                int slot = SlotNearest(ToContent(point), client.right);
                if (slot != g_popup.reorderSlot) {
                    g_popup.reorderSlot = slot;
                    StartAnimation(window);
                }
                // Near the top or bottom: scroll that way (see StepScroll).
                RECT viewport = ViewportRect(client.right);
                if (MaxScroll() > 0 && (point.y < viewport.top + Px(32) ||
                                        point.y > viewport.bottom - Px(32))) {
                    StartScrolling(window);
                }
                InvalidateRect(window, nullptr, FALSE);
                return 0;
            }

            // Pressing on an app and moving a few pixels lifts it to be
            // rearranged (or drags it out, if the mouse is already outside the
            // popup). The distance is Windows' own drag threshold, so it feels
            // the same as dragging anything else.
            if (g_popup.pressed >= 0 && (wParam & MK_LBUTTON) &&
                (std::abs(point.x - g_popup.pressPoint.x) > GetSystemMetrics(SM_CXDRAG) ||
                 std::abs(point.y - g_popup.pressPoint.y) > GetSystemMetrics(SM_CYDRAG))) {
                if (PtInRect(&client, point)) {
                    StartReorder(window, g_popup.pressed, point);
                } else {
                    DragAppOut(window, g_popup.pressed);
                }
                return 0;
            }

            bool overScrollBar = PopupScrollBarHitTest(window, point);
            SetPopupHovered(window, overScrollBar ? -1 : PopupHitTest(window, point));
            bool overTitle = PopupTitleHitTest(window, point);
            bool overGear = PopupGearHitTest(window, point);
            bool overOpen = PopupOpenHitTest(window, point);
            if (overTitle != g_popup.titleHovered || overGear != g_popup.gearHovered ||
                overOpen != g_popup.openHovered || overScrollBar != g_popup.scrollHovered) {
                g_popup.titleHovered = overTitle;
                g_popup.gearHovered = overGear;
                g_popup.openHovered = overOpen;
                g_popup.scrollHovered = overScrollBar;
                InvalidateRect(window, nullptr, FALSE);
            }
            return 0;
        }

        case WM_MOUSEWHEEL: {
            // One row per notch of the wheel (three in the list view).
            // Touchpads send smaller amounts, for smooth scrolling.
            if (g_popup.animation || MaxScroll() <= 0) {
                return 0;
            }
            int delta = GET_WHEEL_DELTA_WPARAM(wParam);
            float rowsPerNotch = g_popup.listView ? 3.0f : 1.0f;
            ScrollBy(window, -(float)delta / WHEEL_DELTA * rowsPerNotch * Px(CellHeight()));
            return 0;
        }

        case WM_MOUSELEAVE:
            g_popup.trackingMouse = false;
            g_popup.titleHovered = false;
            g_popup.gearHovered = false;
            g_popup.openHovered = false;
            g_popup.scrollHovered = false;
            SetPopupHovered(window, -1);
            InvalidateRect(window, nullptr, FALSE);
            return 0;

        // A click only counts if the button went down AND came back up on the
        // same thing, like a real button. This matters because the popup can
        // open right under the mouse: the release of the click that opened it
        // lands on the popup, and must not launch anything.
        case WM_LBUTTONDOWN: {
            if (g_popup.animation) {
                return 0;
            }
            g_popup.keyboard = -1;
            g_popup.typeSearch.clear();
            // If you double-click a group out of habit, the first click opens
            // the popup and the second lands on it. Ignore presses that come
            // within Windows' double-click time of the popup opening. (Not
            // for a popup opened by hovering, which no click opened.)
            if (!g_popup.hoverOpened &&
                GetTickCount64() - g_popup.openedTime < GetDoubleClickTime()) {
                g_popup.pressed = -1;
                return 0;
            }

            POINT point = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};

            // The scroll bar: drag its thumb, or click above or below it to
            // move a page.
            if (PopupScrollBarHitTest(window, point)) {
                RECT client, thumb;
                GetClientRect(window, &client);
                if (ScrollThumbRect(client.right, &thumb)) {
                    if (point.y >= thumb.top && point.y < thumb.bottom) {
                        g_popup.scrollDragging = true;
                        g_popup.scrollGrab = point.y - thumb.top;
                        SetCapture(window);
                    } else {
                        float page = g_popup.viewportHeight * 0.9f;
                        ScrollBy(window, point.y < thumb.top ? -page : page);
                    }
                }
                InvalidateRect(window, nullptr, FALSE);
                return 0;
            }

            g_popup.pressPoint = point;
            g_popup.pressed = PopupHitTest(window, point);
            g_popup.titlePressed = g_popup.pressed < 0 && !g_popup.renameBox &&
                                   PopupTitleHitTest(window, point);
            g_popup.gearPressed = g_popup.pressed < 0 && PopupGearHitTest(window, point);
            g_popup.openPressed = g_popup.pressed < 0 && PopupOpenHitTest(window, point);
            if (g_popup.pressed >= 0 || g_popup.titlePressed || g_popup.gearPressed ||
                g_popup.openPressed) {
                // "Capture" the mouse, so we still hear about the release
                // even if the pointer is dragged outside the popup first.
                SetCapture(window);
            }
            InvalidateRect(window, nullptr, FALSE);
            return 0;
        }

        case WM_LBUTTONUP: {
            if (g_popup.animation) {
                return 0;
            }
            if (g_popup.scrollDragging) {
                g_popup.scrollDragging = false;
                if (GetCapture() == window) {
                    ReleaseCapture();
                }
                InvalidateRect(window, nullptr, FALSE);
                return 0;
            }
            if (g_popup.reordering) {
                FinishReorder(window, true);  // Drop the lifted app here.
                if (GetCapture() == window) {
                    ReleaseCapture();
                }
                return 0;
            }

            POINT point = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            int index = PopupHitTest(window, point);
            int pressed = g_popup.pressed;
            bool titlePressed = g_popup.titlePressed;
            bool gearPressed = g_popup.gearPressed;
            bool openPressed = g_popup.openPressed;
            g_popup.pressed = -1;
            g_popup.titlePressed = false;
            g_popup.gearPressed = false;
            g_popup.openPressed = false;
            if (GetCapture() == window) {
                ReleaseCapture();
            }

            if (openPressed && PopupOpenHitTest(window, point)) {
                OpenFolderInExplorer(window);
            } else if (gearPressed && PopupGearHitTest(window, point)) {
                ToggleSettingsPanel(window);
            } else if (titlePressed && PopupTitleHitTest(window, point)) {
                StartRename(window);
            } else if (index >= 0 && index == pressed) {
                LaunchPopupItem(window, index);
            } else {
                InvalidateRect(window, nullptr, FALSE);
            }
            return 0;
        }

        case WM_CAPTURECHANGED:
            // Something else took the mouse (e.g. a window popped up), so
            // the click or rearrange in progress is cancelled.
            FinishReorder(window, false);
            if (g_popup.pressed >= 0 || g_popup.titlePressed || g_popup.gearPressed ||
                g_popup.openPressed || g_popup.scrollDragging) {
                g_popup.pressed = -1;
                g_popup.titlePressed = false;
                g_popup.gearPressed = false;
                g_popup.openPressed = false;
                g_popup.scrollDragging = false;
                InvalidateRect(window, nullptr, FALSE);
            }
            return 0;

        case WM_KEYDOWN: {
            if (wParam == VK_ESCAPE && g_popup.reordering) {
                // Esc while rearranging puts the app back where it was.
                FinishReorder(window, false);
                if (GetCapture() == window) {
                    ReleaseCapture();
                }
            } else if (wParam == VK_ESCAPE && IsSettingsPanelOpen()) {
                CloseSettingsPanel();  // Esc closes the settings panel first.
            } else if (wParam == VK_ESCAPE) {
                ClosePopupAnimated(window);
            } else if (wParam == VK_F2) {
                if (!IsSettingsPanelOpen() && !g_popup.reordering) {
                    StartRename(window);  // F2 renames, as it does in Explorer.
                }
            } else if (!IsSettingsPanelOpen() && !g_popup.reordering && !g_popup.renameBox) {
                int count = (int)g_popup.items.size();
                if (count > 0 &&
                    (wParam == VK_RETURN || wParam == VK_LEFT || wParam == VK_RIGHT ||
                     wParam == VK_UP || wParam == VK_DOWN || wParam == VK_HOME ||
                     wParam == VK_END)) {
                    g_popup.typeSearch.clear();
                    int index = g_popup.keyboard;
                    if (wParam == VK_RETURN) {
                        if (index >= 0 && index < count) {
                            LaunchPopupItem(window, index);
                        }
                        return 0;
                    }
                    int columns = std::max(1, PopupColumns());
                    if (wParam == VK_HOME) {
                        index = 0;
                    } else if (wParam == VK_END) {
                        index = count - 1;
                    } else if (index < 0) {
                        index = (wParam == VK_UP || wParam == VK_LEFT) ? count - 1 : 0;
                    } else if (wParam == VK_LEFT) {
                        if (index % columns > 0) {
                            index--;
                        }
                    } else if (wParam == VK_RIGHT) {
                        if (index % columns < columns - 1 && index + 1 < count) {
                            index++;
                        }
                    } else if (wParam == VK_UP) {
                        if (index >= columns) {
                            index -= columns;
                        }
                    } else if (wParam == VK_DOWN) {
                        if (index + columns < count) {
                            index += columns;
                        }
                    }
                    PopupSelectFromKeyboard(window, std::clamp(index, 0, count - 1));
                    return 0;
                }
            }
            return 0;
        }

        case WM_CHAR: {
            if (g_popup.renameBox || IsSettingsPanelOpen() || g_popup.reordering ||
                wParam < L' ' || wParam == 127) {
                break;
            }
            int count = (int)g_popup.items.size();
            if (count == 0) {
                return 0;
            }
            ULONGLONG now = GetTickCount64();
            if (now - g_popup.typeSearchTime > 1000) {
                g_popup.typeSearch.clear();
            }
            g_popup.typeSearchTime = now;
            WCHAR ch = (WCHAR)wParam;
            CharLowerBuffW(&ch, 1);
            g_popup.typeSearch.push_back(ch);
            int start = 0;
            if (g_popup.typeSearch.size() == 1) {
                start = g_popup.keyboard >= 0 ? (g_popup.keyboard + 1) % count : 0;
            } else {
                start = g_popup.keyboard >= 0 ? g_popup.keyboard : 0;
            }
            for (int n = 0; n < count; n++) {
                int i = (start + n) % count;
                std::wstring name = g_popup.items[i].name;
                CharLowerBuffW(name.data(), (DWORD)name.size());
                if (name.size() >= g_popup.typeSearch.size() &&
                    name.compare(0, g_popup.typeSearch.size(), g_popup.typeSearch) == 0) {
                    PopupSelectFromKeyboard(window, i);
                    break;
                }
            }
            return 0;
        }

        case kMsgFinishRename:
            FinishRename(window, wParam != 0, true);
            return 0;

        case WM_CLOSE:
            // Posted when the popup loses focus, and sent when the group is
            // clicked again. Shrink back into the icon instead of vanishing.
            ClosePopupAnimated(window);
            return 0;

        case kMsgCloseNow:
            // Sent when the mod is unloading. A right-click menu or a window
            // Windows opened for us (the colour picker, a delete
            // confirmation) would keep the mod's code waiting underneath it,
            // so close those first; then the popup itself.
            EndMenu();
            CloseDialogsOwnedBy(window);
            DestroyWindow(window);
            return 0;

        case WM_TIMER:
            if (wParam == kOpenCloseTimer) {
                StepOpenClose(window);
                return 0;
            }
            if (wParam == kAnimationTimer) {
                if (!StepAnimation(window)) {
                    KillTimer(window, kAnimationTimer);  // Everything's in place.
                }
                InvalidateRect(window, nullptr, FALSE);
            }
            if (wParam == kScrollTimer && !StepScroll(window)) {
                KillTimer(window, kScrollTimer);
            }
            if (wParam == kLeaveTimer) {
                CheckMouseLeft(window);
            }
            return 0;

        case WM_CONTEXTMENU: {
            // Right-click (or the Menu key). On an app: that app's menu.
            // Anywhere else: the group folder's menu.
            if (g_popup.reordering || g_popup.menuOpen || g_popup.animation) {
                return 0;
            }
            FinishRename(window, true, true);

            POINT screenPoint = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            int index;
            if (screenPoint.x == -1 && screenPoint.y == -1) {
                // From the keyboard, so there's no click position. Use the
                // app under the mouse, and show the menu over it.
                index = g_popup.hovered;
                RECT client;
                GetClientRect(window, &client);
                RECT area = PopupTitleRect(client.right);
                if (index >= 0) {
                    area = PopupCellRect(index, client.right);
                    OffsetRect(&area, 0, -(int)std::lround(g_popup.scroll));
                }
                screenPoint = {(area.left + area.right) / 2, (area.top + area.bottom) / 2};
                ClientToScreen(window, &screenPoint);
            } else {
                POINT clientPoint = screenPoint;
                ScreenToClient(window, &clientPoint);
                index = PopupHitTest(window, clientPoint);
            }

            std::wstring path = index >= 0 ? g_popup.items[index].path : g_popup.folderPath;
            ShowContextMenu(window, path, screenPoint);
            return 0;
        }

        case WM_ACTIVATE:
            // While a right-click menu or its command is running, the popup
            // may lose focus (to an "Are you sure?" box, say). It closes
            // itself afterwards, so don't close it here.
            if (LOWORD(wParam) == WA_INACTIVE && !g_popup.menuOpen) {
                // Clicking away while renaming keeps the new name, like in
                // Explorer. Then close, like a menu (unless an app is being
                // dragged out, which hides the popup on purpose). Posting the
                // close lets Windows finish switching windows first.
                FinishRename(window, true, false);
                if (!g_popup.draggingOut) {
                    PostMessageW(window, WM_CLOSE, 0, 0);
                }
            }
            break;

        case WM_NCDESTROY: {
            // The very last message a window gets. Clean up here.
            g_lastClosedGroup = g_popup.folderPath;
            g_lastClosedTime = GetTickCount64();

            // For opening by hovering: if the mouse is still resting on the
            // group's icon, it shouldn't open again until it moves off.
            // Otherwise, coming back to it should open it again.
            POINT cursor;
            GetCursorPos(&cursor);
            HWND list = g_desktopList;
            if (!list || WindowFromPoint(cursor) != list) {
                g_hoverIcon = -1;
            }
            FreePopupResources();
            g_popupWindow = nullptr;
            break;
        }
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

bool RegisterPopupClass() {
    WNDCLASSEXW windowClass = {};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.style = CS_DROPSHADOW;  // A soft shadow, like menus have.
    windowClass.lpfnWndProc = PopupWindowProc;
    windowClass.hInstance = g_module;
    windowClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
    windowClass.lpszClassName = g_popupClassName.c_str();
    return RegisterClassExW(&windowClass) != 0;
}

// --- The blurred background --------------------------------------------------
//
// Windows has an official way to ask for a blurred "acrylic" background
// (DWMWA_SYSTEMBACKDROP_TYPE), but on borderless popups like ours it can
// quietly fall back to a plain colour.
//
// Instead we use the "accent policy", an older method that Windows' own
// taskbar uses, as do many Windhawk mods. It's undocumented: Microsoft hasn't
// published it, so we declare its structures ourselves (below) and look the
// function up by name. If it ever disappears, GetProcAddress gives us
// nullptr and the popup simply uses the solid background.

struct AccentPolicy {
    int state;            // 4 = ACCENT_ENABLE_ACRYLICBLURBEHIND.
    DWORD flags;          // 2 = use our tint colour.
    DWORD tintColor;      // 0xAABBGGRR: alpha (AA) is how strong the tint is.
    DWORD animationId;
};

struct WindowCompositionAttributeData {
    int attribute;        // 19 = WCA_ACCENT_POLICY.
    void* data;
    SIZE_T dataSize;
};

using SetWindowCompositionAttribute_t =
    BOOL(WINAPI*)(HWND, WindowCompositionAttributeData*);

// Is Windows' "Transparency effects" setting (Settings > Personalization >
// Colors) turned on? When it's off, Windows avoids blur everywhere.
bool IsTransparencyEnabled() {
    DWORD value = 1;
    DWORD size = sizeof(value);
    RegGetValueW(HKEY_CURRENT_USER,
                 L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                 L"EnableTransparency", RRF_RT_REG_DWORD, nullptr, &value, &size);
    return value != 0;
}

SetWindowCompositionAttribute_t GetSetWindowCompositionAttribute() {
    // GetProcAddress returns a generic function pointer; going through void*
    // turns it into the specific kind we declared.
    return (SetWindowCompositionAttribute_t)(void*)GetProcAddress(
        GetModuleHandleW(L"user32.dll"), "SetWindowCompositionAttribute");
}

// Sets (or changes) the blur and the colour laid over it: the theme's
// background colour, mixed with the group's colour if it has one, at the
// strength set in the "Background colour strength" setting (60% by
// default), so what's behind still shows through softly.
bool SetBlurTint(HWND window) {
    auto setCompositionAttribute = GetSetWindowCompositionAttribute();
    if (!setCompositionAttribute) {
        return false;
    }
    AccentPolicy accent = {};
    accent.state = 4;
    accent.flags = 2;
    DWORD alpha = (DWORD)std::lround(g_settings.popupOpacity * 2.55);
    accent.tintColor = (alpha << 24) |
                       TintedBackground(g_popup.dark ? RGB(32, 32, 32) : RGB(243, 243, 243));
    WindowCompositionAttributeData data = {19, &accent, sizeof(accent)};
    return setCompositionAttribute(window, &data) != FALSE;
}

bool EnableBlurBehind(HWND window) {
    if (!IsTransparencyEnabled()) {
        Wh_Log(L"Windows' Transparency effects setting is off, so the popup uses a "
               L"solid background");
        return false;
    }
    if (!GetSetWindowCompositionAttribute()) {
        Wh_Log(L"Blur isn't available on this version of Windows");
        return false;
    }

    // Let Windows use our see-through pixels across the whole window, so the
    // blur shows wherever we leave the canvas see-through.
    MARGINS everywhere = {-1, -1, -1, -1};
    DwmExtendFrameIntoClientArea(window, &everywhere);

    if (!SetBlurTint(window)) {
        Wh_Log(L"Couldn't turn on the blur (error %u)", (unsigned)GetLastError());
        return false;
    }
    return true;
}

// --- Applying group settings to the popup ------------------------------------

// Reads this group's layout settings (see "Group settings" in section 5).
void ReadPopupLayoutSettings() {
    g_popup.columns = std::clamp(GetGroupSetting(g_popup.folderPath, kSettingColumns), 3, 6);
    int iconSize = GetGroupSetting(g_popup.folderPath, kSettingIconSize);
    g_popup.iconSize = iconSize <= 32 ? 32 : (iconSize >= 64 ? 64 : 48);
    g_popup.showLabels = GetGroupSetting(g_popup.folderPath, kSettingShowNames) != 0;
    g_popup.tint = ResolveTint(GetGroupSetting(g_popup.folderPath, kSettingTint));
    g_popup.listView = GetGroupSetting(g_popup.folderPath, kSettingView) == 1;
    g_popup.spacing = std::clamp(GetGroupSetting(g_popup.folderPath, kSettingSpacing), 0, 2);
}

// Where the popup goes: beside the group, with its top level with the top of
// the group's icon. To the right if there's room, otherwise to the left, and
// always fully on screen (above the taskbar).
RECT ComputePopupRect(SIZE size) {
    const RECT& work = g_popup.workArea;
    int margin = Px(Layout::screenMargin);
    int gap = Px(8);

    int x = g_popup.itemRect.right + gap;
    if (x + size.cx > work.right - margin) {
        int leftSide = g_popup.itemRect.left - gap - size.cx;
        if (leftSide >= work.left + margin) {
            x = leftSide;
        }
    }
    int y = g_popup.iconRect.top;

    x = std::max((int)(work.left + margin), std::min(x, (int)(work.right - size.cx - margin)));
    y = std::max((int)(work.top + margin), std::min(y, (int)(work.bottom - size.cy - margin)));
    return {x, y, x + size.cx, y + size.cy};
}

// After a setting changes: re-read the layout, fetch icons again if their
// size changed, put the apps in the right order, resize the popup, and let
// the apps slide into their new places.
void ApplyPopupSettings(HWND window) {
    int oldIconSize = ItemIconSize();
    int oldTint = g_popup.tint;
    ReadPopupLayoutSettings();

    // A new colour: change the colour over the blur, for the popup and the
    // settings panel. (Without the blur, the next repaint uses it.)
    if (g_popup.tint != oldTint) {
        if (g_popup.glass) {
            SetBlurTint(window);
        }
        RetintSettingsPanel();
    }

    if (ItemIconSize() != oldIconSize) {
        ResetItemIcons();  // Fetched again at the new size when shown.
    }

    // Reorder to match the group's sort setting, keeping each app's icon and
    // current position (so it can slide to its new place).
    std::vector<PopupItem> sorted;
    for (const GroupEntry& entry : ListGroupFiles(g_popup.folderPath)) {
        for (size_t i = 0; i < g_popup.items.size(); i++) {
            if (_wcsicmp(g_popup.items[i].path.c_str(), entry.path.c_str()) == 0) {
                sorted.push_back(g_popup.items[i]);
                g_popup.items.erase(g_popup.items.begin() + i);
                break;
            }
        }
    }
    sorted.insert(sorted.end(), g_popup.items.begin(), g_popup.items.end());
    g_popup.items = sorted;

    SIZE size = PopupSize();
    ClampScroll();
    g_popup.layoutSize = size;
    g_popup.fullRect = ComputePopupRect(size);
    SetWindowPos(window, nullptr, g_popup.fullRect.left, g_popup.fullRect.top, size.cx,
                 size.cy, SWP_NOZORDER | SWP_NOACTIVATE);

    StartAnimation(window);
    PositionSettingsPanel();
    InvalidateRect(window, nullptr, FALSE);
}

// --- The settings panel ------------------------------------------------------
//
// Clicking the gear button opens a panel beside the popup, with the group's
// settings. A switch at the top chooses whether changes are for "This group"
// or "All groups". Changes apply straight away, so you can watch the popup
// change as you go.
//
// The panel is a second window, "owned" by the popup: Windows keeps it above
// the popup and destroys it along with the popup. It's also
// WS_EX_NOACTIVATE, so clicking it doesn't take the focus from the popup
// (which would make the popup close itself, as if you'd clicked away).
//
// Everything in it (the switches, buttons and text) is drawn on a canvas,
// like the popup. To work out what's where, BuildPanelLayout lists every
// piece with its position. The same list is used for drawing and for
// working out what the mouse is over, so the two always agree.

constexpr UINT_PTR kPanelTimer = 3;
constexpr int kPanelOpenMilliseconds = 150;

enum class PanelAction {
    Page, Scope, DesktopIconSize, TileShape, TileRatio, TileFill, ShowTileLabel,
    ShowAppCount, TileShadow, LockTile, SnapToGrid, EdgeSnap, TileStyle, TileCorners,
    TileIconDensity, TileHoverGlow, TileLabelSize, TileLabelSingleLine, SmartAlign,
    RaiseOnUse, TileLabelColor, TileIconScale, View, Columns, IconSize, Spacing,
    ShowNames, Tint, Sort, RemoveWhenOneLeft, Reset, ResetStyle
};

// Something you can click: one option of a choice, a toggle switch, or the
// reset button.
struct PanelControl {
    PanelAction action;
    int value = 0;           // For choices: the value this option stands for.
    RECT rect = {};
    std::wstring caption;    // For choices and the reset button.
    bool isToggle = false;
    bool isSwatch = false;   // A colour swatch; `value` is its colour.
};

enum class PanelTextStyle { Title, Section, Row, Note };

struct PanelText {
    std::wstring text;
    RECT rect = {};
    PanelTextStyle style = PanelTextStyle::Row;
    int settingId = -1;      // For rows: which setting (to show the dot).
};

struct PanelLayout {
    SIZE size = {};
    std::vector<PanelControl> controls;
    std::vector<PanelText> texts;
    std::vector<RECT> choiceBackgrounds;  // Behind each set of choices.
};

struct {
    HWND window = nullptr;
    bool allGroups = false;   // The "This group / All groups" switch.
    int page = 0;             // 0 = basic settings page, 1 = advanced page.
    int hovered = -1;         // Which control the mouse is over.
    int pressed = -1;         // Which control the button went down on.
    bool trackingMouse = false;
    bool glass = false;
    ULONGLONG openedTime = 0;
    float opacity = 1;
    RECT finalRect = {};
    int slideDirection = 1;   // +1: slides out to the right; -1: to the left.
} g_panel;

bool IsSettingsPanelOpen() {
    return g_panel.window != nullptr;
}

HWND SettingsPanelWindow() {
    return g_panel.window;
}

// Redraws the panel (if it's open), e.g. after a setting changed elsewhere.
void RefreshSettingsPanel() {
    if (g_panel.window) {
        InvalidateRect(g_panel.window, nullptr, FALSE);
    }
}

// Updates the colour over the panel's blur, after the group's colour changed.
void RetintSettingsPanel() {
    if (g_panel.window) {
        if (g_panel.glass) {
            SetBlurTint(g_panel.window);
        }
        InvalidateRect(g_panel.window, nullptr, FALSE);
    }
}

GroupSettingId SettingForAction(PanelAction action) {
    switch (action) {
        case PanelAction::DesktopIconSize:
            return kSettingDesktopIcon;
        case PanelAction::TileShape:
            return kSettingTileShape;
        case PanelAction::TileRatio:
            return kSettingTileRatio;
        case PanelAction::TileFill:
            return kSettingTileFill;
        case PanelAction::ShowTileLabel:
            return kSettingShowTileLabel;
        case PanelAction::ShowAppCount:
            return kSettingShowAppCount;
        case PanelAction::TileShadow:
            return kSettingTileShadow;
        case PanelAction::LockTile:
            return kSettingLockTile;
        case PanelAction::SnapToGrid:
            return kSettingSnapToGrid;
        case PanelAction::EdgeSnap:
            return kSettingEdgeSnap;
        case PanelAction::TileStyle:
            return kSettingTileStyle;
        case PanelAction::TileCorners:
            return kSettingTileCorners;
        case PanelAction::TileIconDensity:
            return kSettingTileIconDensity;
        case PanelAction::TileHoverGlow:
            return kSettingTileHoverGlow;
        case PanelAction::TileLabelSize:
            return kSettingTileLabelSize;
        case PanelAction::TileLabelSingleLine:
            return kSettingTileLabelSingleLine;
        case PanelAction::SmartAlign:
            return kSettingSmartAlign;
        case PanelAction::RaiseOnUse:
            return kSettingRaiseOnUse;
        case PanelAction::TileLabelColor:
            return kSettingTileLabelColor;
        case PanelAction::TileIconScale:
            return kSettingTileIconScale;
        case PanelAction::View:
            return kSettingView;
        case PanelAction::Columns:
            return kSettingColumns;
        case PanelAction::IconSize:
            return kSettingIconSize;
        case PanelAction::Spacing:
            return kSettingSpacing;
        case PanelAction::ShowNames:
            return kSettingShowNames;
        case PanelAction::Sort:
            return kSettingSort;
        case PanelAction::Tint:
            return kSettingTint;
        default:
            return kSettingRemoveWhenOneLeft;
    }
}

// The value a control shows: for "All groups", the all-groups value; for
// "This group", whatever applies to this group.
int PanelValue(PanelAction action) {
    if (action == PanelAction::Scope) {
        return g_panel.allGroups ? 1 : 0;
    }
    if (action == PanelAction::Page) {
        return g_panel.page == 1 ? 1 : 0;
    }
    GroupSettingId id = SettingForAction(action);
    return g_panel.allGroups ? GetAllGroupsSetting(id) : GetGroupSetting(g_popup.folderPath, id);
}

bool GroupHasAnyOwnSettings() {
    for (int id = 0; id < kGroupSettingCount; id++) {
        int value;
        if (GetGroupOwnSetting(g_popup.folderPath, (GroupSettingId)id, &value)) {
            return true;
        }
    }
    return false;
}

// How wide `text` is in `font`, in pixels. Measured with DirectWrite, the
// same way it's drawn (see RenderTextMask), so characters Windows takes from
// another font (like Chinese, Japanese and Korean) are measured right too.
int TextWidth(HFONT font, const std::wstring& text) {
    {
        std::lock_guard<std::mutex> lock(g_textLock);
        ComPtr<IDWriteTextLayout> layout;
        DWRITE_TEXT_METRICS metrics = {};
        if (EnsureTextFactories() &&
            (layout = CreateTextLayout(font, text, 100000.0f, 1000.0f,
                                       DT_LEFT | DT_SINGLELINE)) &&
            SUCCEEDED(layout->GetMetrics(&metrics))) {
            return (int)std::ceil(metrics.widthIncludingTrailingWhitespace);
        }
    }
    HDC dc = CreateCompatibleDC(nullptr);
    HGDIOBJ oldFont = SelectObject(dc, font);
    RECT rect = {0, 0, 0, 0};
    DrawTextW(dc, text.c_str(), (int)text.size(), &rect,
              DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
    SelectObject(dc, oldFont);
    DeleteDC(dc);
    return rect.right - rect.left;
}

// Lays the panel out at `width`. Sets `neededWidth` to the width everything
// would need to fit without being cut short: in some languages the words
// are longer, so BuildPanelLayout widens the panel to match.
PanelLayout BuildPanelLayoutAt(int width, int* neededWidth) {
    PanelLayout layout;
    int padding = Px(16);
    int right = width - padding;
    int y = padding;
    *neededWidth = 0;
    auto need = [&](int contentWidth) {
        *neededWidth = std::max(*neededWidth, contentWidth + 2 * padding);
    };
    HFONT font = g_popup.labelFont;

    auto addText = [&](const std::wstring& text, RECT rect, PanelTextStyle style,
                       int settingId = -1) {
        layout.texts.push_back({text, rect, style, settingId});
    };

    // A row of choices that fill `area`, one option per {value, caption}.
    auto addChoices = [&](PanelAction action,
                          const std::vector<std::pair<int, std::wstring>>& options, RECT area) {
        layout.choiceBackgrounds.push_back(area);
        int count = (int)options.size();
        for (int i = 0; i < count; i++) {
            PanelControl control;
            control.action = action;
            control.value = options[i].first;
            control.caption = options[i].second;
            control.rect = {area.left + (area.right - area.left) * i / count, area.top,
                            area.left + (area.right - area.left) * (i + 1) / count, area.bottom};
            layout.controls.push_back(control);
        }
    };

    // The widest caption among some choices, plus room around it.
    auto choiceWidth = [&](const std::vector<std::pair<int, std::wstring>>& options,
                           int minimum) {
        int widest = Px(minimum);
        for (const auto& option : options) {
            widest = std::max(widest, TextWidth(font, option.second) + Px(16));
        }
        return widest;
    };

    // A colour section: a heading, then a row of colour swatches: None (the
    // default), the presets, and Custom.
    auto addSwatchRow = [&](const std::wstring& name, PanelAction action) {
        y += Px(6);
        addText(name, {padding, y, right, y + Px(20)}, PanelTextStyle::Section,
                SettingForAction(action));
        y += Px(22);
        std::vector<int> swatches = {kNoTint, kAccentTint};
        for (COLORREF preset : kTintPresets) {
            swatches.push_back((int)preset);
        }
        swatches.push_back(kCustomTint);
        int count = (int)swatches.size();
        int size = Px(24);
        int spare = (right - padding) - count * size;  // Shared out as gaps.
        for (int i = 0; i < count; i++) {
            int left = padding + i * size + spare * i / (count - 1);
            PanelControl swatch;
            swatch.action = action;
            swatch.value = swatches[i];
            swatch.isSwatch = true;
            swatch.rect = {left, y, left + size, y + size};
            layout.controls.push_back(swatch);
        }
        y += Px(28);
    };

    // Rows are kept fairly compact so the Advanced page fits on a 1080p
    // screen without scrolling.
    const int rowHeight = 34;

    // A setting's row: its name on the left, its choices on the right.
    auto addChoiceRow = [&](const std::wstring& name, PanelAction action,
                            const std::vector<std::pair<int, std::wstring>>& options,
                            int optionWidth) {
        int choicesWidth = choiceWidth(options, optionWidth) * (int)options.size();
        need(TextWidth(font, name) + Px(12) + choicesWidth);
        addText(name, {padding, y, right - choicesWidth - Px(8), y + Px(rowHeight)},
                PanelTextStyle::Row, SettingForAction(action));
        addChoices(action, options, {right - choicesWidth, y + Px(5), right, y + Px(rowHeight - 5)});
        y += Px(rowHeight);
    };

    auto addToggleRow = [&](const std::wstring& name, PanelAction action) {
        need(TextWidth(font, name) + Px(56));
        addText(name, {padding, y, right - Px(48), y + Px(rowHeight)}, PanelTextStyle::Row,
                SettingForAction(action));
        PanelControl toggle;
        toggle.action = action;
        toggle.isToggle = true;
        toggle.rect = {right - Px(40), y + Px(7), right, y + Px(27)};
        layout.controls.push_back(toggle);
        y += Px(rowHeight);
    };

    // Other folders (not groups) share the all-groups settings, so with
    // those turned on, "All" covers them too.
    bool isGroup = g_popup.isGroup;
    std::wstring title = Tr(isGroup ? Text::GroupSettings : Text::FolderSettings);
    need(TextWidth(g_popup.titleFont, title));
    addText(title, {padding, y, right, y + Px(26)}, PanelTextStyle::Title);
    y += Px(32);

    std::vector<std::pair<int, std::wstring>> scopes = {
        {0, Tr(isGroup ? Text::ThisGroup : Text::ThisFolder)},
        {1, Tr(g_settings.openAnyFolder ? Text::All : Text::AllGroups)}};
    need(2 * choiceWidth(scopes, 0) + Px(16));
    addChoices(PanelAction::Scope, scopes, {padding, y, right, y + Px(32)});
    y += Px(38);

    // Two pages keep the panel short: the basic look most people change,
    // and the finer details.
    std::vector<std::pair<int, std::wstring>> pages = {
        {0, Tr(Text::PageBasic)},
        {1, Tr(Text::PageAdvanced)},
    };
    need(2 * choiceWidth(pages, 0) + Px(16));
    addChoices(PanelAction::Page, pages, {padding, y, right, y + Px(32)});
    y += Px(40);

    // What some rows depend on: the list view has no rows of icons or names
    // under them, and the label's own tune-ups only matter when the label is
    // shown at all.
    bool listView = PanelValue(PanelAction::View) == 1;
    bool advanced = g_panel.page == 1;
    if (!advanced) {
        // --- Basic page: the popup's and the tile's main look. -------------
        addText(Tr(Text::GroupWindow), {padding, y, right, y + Px(22)},
                PanelTextStyle::Section);
        y += Px(22);
        addChoiceRow(Tr(Text::View), PanelAction::View,
                     {{0, Tr(Text::Icons)}, {1, Tr(Text::List)}}, 60);
        addChoiceRow(Tr(Text::IconSize), PanelAction::IconSize,
                     {{32, Tr(Text::Small)}, {48, Tr(Text::Medium)}, {64, Tr(Text::Large)}}, 60);

        y += Px(4);
        addText(Tr(Text::DesktopIconSize), {padding, y, right, y + Px(22)},
                PanelTextStyle::Section, kSettingDesktopIcon);
        y += Px(22);
        addChoiceRow(Tr(Text::TileShape), PanelAction::TileShape,
                     {{kTileShapeHorizontal, Tr(Text::ShapeHorizontal)},
                      {kTileShapeSquare, Tr(Text::ShapeSquare)},
                      {kTileShapeVertical, Tr(Text::ShapeVertical)}},
                     0);
        if (PanelValue(PanelAction::TileShape) != kTileShapeSquare) {
            addChoiceRow(Tr(Text::TileRatio), PanelAction::TileRatio,
                         {{0, L"4:3"}, {1, L"3:2"}, {2, L"2:1"}, {3, L"16:9"}}, 44);
        }
        addChoiceRow(Tr(Text::TileSize), PanelAction::DesktopIconSize,
                     {{0, Tr(Text::DesktopIconSmall)},
                      {1, Tr(Text::DesktopIconMedium)},
                      {2, Tr(Text::DesktopIconLarge)}},
                     60);
        addChoiceRow(Tr(Text::TileStyle), PanelAction::TileStyle,
                     {{kTileStyleGlass, Tr(Text::StyleGlass)},
                      {kTileStyleSolid, Tr(Text::StyleSolid)},
                      {kTileStyleOutline, Tr(Text::StyleOutline)}},
                     60);
        addChoiceRow(Tr(Text::TileCorners), PanelAction::TileCorners,
                     {{0, Tr(Text::CornersSmall)},
                      {1, Tr(Text::CornersMedium)},
                      {2, Tr(Text::CornersLarge)},
                      {3, Tr(Text::CornersRound)}},
                     48);

        // A row of colour swatches: None, the presets, and Custom.
        addSwatchRow(Tr(Text::Colour), PanelAction::Tint);
    } else {
        // --- Advanced page: finer details, layout and behaviour. -----------
        addText(Tr(Text::GroupWindow), {padding, y, right, y + Px(22)},
                PanelTextStyle::Section);
        y += Px(22);
        if (!listView) {
            addChoiceRow(Tr(isGroup ? Text::AppsPerRow : Text::ItemsPerRow), PanelAction::Columns,
                         {{3, L"3"}, {4, L"4"}, {5, L"5"}, {6, L"6"}}, 36);
        }
        addChoiceRow(Tr(Text::Spacing), PanelAction::Spacing,
                     {{0, Tr(Text::Compact)}, {1, Tr(Text::Normal)}, {2, Tr(Text::Roomy)}}, 60);
        if (!listView) {
            addToggleRow(Tr(isGroup ? Text::ShowAppNames : Text::ShowNames), PanelAction::ShowNames);
        }
        addChoiceRow(Tr(isGroup ? Text::SortApps : Text::SortItems), PanelAction::Sort,
                     {{0, Tr(Text::MyOrder)}, {1, Tr(Text::AToZ)}}, 72);
        if (isGroup) {
            addToggleRow(Tr(Text::RemoveWhenOneLeft), PanelAction::RemoveWhenOneLeft);
        }

        y += Px(4);
        addText(Tr(Text::TileFineTuning), {padding, y, right, y + Px(22)},
                PanelTextStyle::Section);
        y += Px(22);
        addChoiceRow(Tr(Text::TileFill), PanelAction::TileFill,
                     {{0, Tr(Text::FillLight)},
                      {1, Tr(Text::FillNormal)},
                      {2, Tr(Text::FillDense)}},
                     60);
        addChoiceRow(Tr(Text::TileIconGrid), PanelAction::TileIconDensity,
                     {{0, Tr(Text::GridStandard)}, {1, Tr(Text::GridDense)}}, 72);
        addChoiceRow(Tr(Text::TileGridIconSize), PanelAction::TileIconScale,
                     {{0, Tr(Text::DesktopIconSmall)},
                      {1, Tr(Text::DesktopIconMedium)},
                      {2, Tr(Text::DesktopIconLarge)}},
                     60);
        addToggleRow(Tr(Text::TileShadow), PanelAction::TileShadow);
        addToggleRow(Tr(Text::TileHoverGlow), PanelAction::TileHoverGlow);

        y += Px(4);
        addText(Tr(Text::LabelAndCounter), {padding, y, right, y + Px(22)},
                PanelTextStyle::Section);
        y += Px(22);
        addToggleRow(Tr(Text::ShowTileLabel), PanelAction::ShowTileLabel);
        if (PanelValue(PanelAction::ShowTileLabel) != 0) {
            addChoiceRow(Tr(Text::TileLabelSize), PanelAction::TileLabelSize,
                         {{0, Tr(Text::DesktopIconSmall)},
                          {1, Tr(Text::DesktopIconMedium)},
                          {2, Tr(Text::DesktopIconLarge)}},
                         60);
            addToggleRow(Tr(Text::TileLabelSingleLine), PanelAction::TileLabelSingleLine);
            addSwatchRow(Tr(Text::TileLabelColour), PanelAction::TileLabelColor);
        }
        addChoiceRow(Tr(Text::ShowAppCount), PanelAction::ShowAppCount,
                     {{kTileCountBadge, Tr(Text::CountBadge)},
                      {kTileCountInLabel, Tr(Text::CountInLabel)},
                      {kTileCountOff, Tr(Text::CountOff)}},
                     68);

        y += Px(4);
        addText(Tr(Text::TileBehaviour), {padding, y, right, y + Px(22)},
                PanelTextStyle::Section);
        y += Px(22);
        addToggleRow(Tr(Text::LockTile), PanelAction::LockTile);
        addToggleRow(Tr(Text::SnapToGrid), PanelAction::SnapToGrid);
        addToggleRow(Tr(Text::EdgeSnap), PanelAction::EdgeSnap);
        addToggleRow(Tr(Text::SmartAlign), PanelAction::SmartAlign);
        addToggleRow(Tr(Text::RaiseOnUse), PanelAction::RaiseOnUse);

        y += Px(6);
        PanelControl resetStyle;
        resetStyle.action = PanelAction::ResetStyle;
        resetStyle.caption = Tr(Text::ResetStyle);
        need(TextWidth(font, resetStyle.caption) + Px(32));
        resetStyle.rect = {padding, y, right, y + Px(30)};
        layout.controls.push_back(resetStyle);
        y += Px(30);
    }

    y += Px(8);
    if (g_panel.allGroups) {
        std::wstring note =
            Tr(g_settings.openAnyFolder ? Text::AppliesToGroupsAndFolders : Text::AppliesToGroups);
        need(TextWidth(font, note));
        addText(note, {padding, y, right, y + Px(30)}, PanelTextStyle::Note);
    } else {
        PanelControl reset;
        reset.action = PanelAction::Reset;
        reset.caption = Tr(isGroup ? Text::ResetToAllGroups : Text::ResetToShared);
        need(TextWidth(font, reset.caption) + Px(32));
        reset.rect = {padding, y, right, y + Px(30)};
        layout.controls.push_back(reset);
    }
    y += Px(30) + padding;

    layout.size = {width, y};
    return layout;
}

// The panel is 320 wide (at 100% scaling), or wider if its text needs it,
// up to 520.
PanelLayout BuildPanelLayout() {
    int needed = 0;
    PanelLayout layout = BuildPanelLayoutAt(Px(320), &needed);
    if (needed > Px(320)) {
        layout = BuildPanelLayoutAt(std::min(needed, Px(520)), &needed);
    }
    return layout;
}

// A Windows 11-style on/off switch: a pill with a round knob.
void DrawToggle(IconCanvas& canvas, const RECT& rect, bool on, bool hovered,
                const PopupColors& colors) {
    float left = (float)rect.left, top = (float)rect.top;
    float right = (float)rect.right, bottom = (float)rect.bottom;
    float radius = (bottom - top) / 2;

    if (on) {
        canvas.FillRoundedRect(left, top, right, bottom, radius, colors.accent, 1.0f);
    } else {
        canvas.FillRoundedRect(left, top, right, bottom, radius, colors.shade,
                               hovered ? colors.hoverOpacity : colors.pressedOpacity,
                               colors.dimText, 1.0f, (float)Px(1));
    }

    float knob = (bottom - top) - Px(on ? 8 : 10);
    float centerX = on ? right - radius : left + radius;
    float centerY = (top + bottom) / 2;
    canvas.FillRoundedRect(centerX - knob / 2, centerY - knob / 2, centerX + knob / 2,
                           centerY + knob / 2, knob / 2, on ? colors.onAccent : colors.dimText,
                           1.0f);
}

// A colour swatch: a filled circle, with a ring around the chosen one. "None"
// is an empty circle. "Custom" shows a plus sign, or the custom colour once
// one has been picked.
void DrawSwatch(IconCanvas& canvas, const PanelControl& control, bool hovered,
                const PopupColors& colors) {
    const RECT& r = control.rect;
    float centerX = (r.left + r.right) / 2.0f, centerY = (r.top + r.bottom) / 2.0f;
    float outer = (r.right - r.left) / 2.0f;
    float inner = outer - Px(4);

    int current = PanelValue(control.action);
    bool customChosen = current != kNoTint && current != kAccentTint && !IsPresetTint(current);
    bool selected = control.value == kCustomTint ? customChosen : current == control.value;

    // The ring. (A rounded rectangle with no fill, just a border, and a
    // radius of half its width, is a circle outline.)
    if (selected || hovered) {
        canvas.FillRoundedRect(centerX - outer, centerY - outer, centerX + outer,
                               centerY + outer, outer, 0, 0,
                               selected ? colors.text : colors.dimText, 1.0f,
                               (float)Px(selected ? 2 : 1));
    }

    int fill = control.value;
    if (control.value == kCustomTint && customChosen) {
        fill = current;
    }
    if (fill == kAccentTint) {
        fill = (int)SystemAccentColor();
    }
    if (fill >= 0) {
        canvas.FillRoundedRect(centerX - inner, centerY - inner, centerX + inner,
                               centerY + inner, inner, (COLORREF)fill, 1.0f);
    } else {
        canvas.FillRoundedRect(centerX - inner, centerY - inner, centerX + inner,
                               centerY + inner, inner, 0, 0, colors.dimText, 1.0f,
                               (float)Px(1));
        if (control.value == kCustomTint) {
            TextMask plus = RenderTextMask(g_popup.symbolFont, L"\xE710", r.right - r.left,
                                           r.bottom - r.top,
                                           DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            canvas.BlendMask(plus, r.left, r.top, colors.dimText);
        }
    }
}

void PaintPanel(HWND window, HDC screen) {
    RECT client;
    GetClientRect(window, &client);
    if (client.right <= 0 || client.bottom <= 0) {
        return;
    }
    PopupColors colors = GetPopupColors();
    PanelLayout layout = BuildPanelLayout();
    IconCanvas canvas(client.right, client.bottom);
    if (!g_panel.glass) {
        canvas.FillAll(colors.background);
    }

    // Text: the title, section names, row names, and the note.
    for (const PanelText& text : layout.texts) {
        HFONT font = text.style == PanelTextStyle::Title ? g_popup.titleFont : g_popup.labelFont;
        COLORREF color = (text.style == PanelTextStyle::Section ||
                          text.style == PanelTextStyle::Note)
                             ? colors.dimText
                             : colors.text;
        TextMask mask = RenderTextMask(font, text.text, text.rect.right - text.rect.left,
                                       text.rect.bottom - text.rect.top,
                                       DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS |
                                           DT_NOPREFIX);
        canvas.BlendMask(mask, text.rect.left, text.rect.top, color);

        // A small dot beside settings this group has its own value for.
        int ownValue;
        if (!g_panel.allGroups && text.settingId >= 0 &&
            GetGroupOwnSetting(g_popup.folderPath, (GroupSettingId)text.settingId, &ownValue)) {
            float centerX = (float)text.rect.left - Px(8);
            float centerY = (text.rect.top + text.rect.bottom) / 2.0f;
            float dot = (float)Px(3);
            canvas.FillRoundedRect(centerX - dot, centerY - dot, centerX + dot, centerY + dot,
                                   dot, colors.accent, 1.0f);
        }
    }

    // A faint rounded background behind each set of choices.
    for (const RECT& area : layout.choiceBackgrounds) {
        canvas.FillRoundedRect((float)area.left, (float)area.top, (float)area.right,
                               (float)area.bottom, (float)Px(6), colors.shade,
                               colors.pressedOpacity);
    }

    for (int i = 0; i < (int)layout.controls.size(); i++) {
        const PanelControl& control = layout.controls[i];
        bool hovered = (i == g_panel.hovered);
        const RECT& r = control.rect;

        if (control.isToggle) {
            DrawToggle(canvas, r, PanelValue(control.action) != 0, hovered, colors);
            continue;
        }
        if (control.isSwatch) {
            DrawSwatch(canvas, control, hovered, colors);
            continue;
        }

        COLORREF textColor = colors.text;
        if (control.action == PanelAction::Reset || control.action == PanelAction::ResetStyle) {
            // A text button. "Reset to all-groups" is faded when there's
            // nothing to reset; "Reset appearance" is always available.
            bool enabled = control.action == PanelAction::ResetStyle ||
                           GroupHasAnyOwnSettings();
            if (enabled && hovered) {
                canvas.FillRoundedRect((float)r.left, (float)r.top, (float)r.right,
                                       (float)r.bottom, (float)Px(6), colors.shade,
                                       colors.hoverOpacity);
            }
            textColor = enabled ? colors.accent : colors.dimText;
        } else if (PanelValue(control.action) == control.value) {
            // The chosen option: filled with the accent colour.
            canvas.FillRoundedRect((float)r.left + Px(2), (float)r.top + Px(2),
                                   (float)r.right - Px(2), (float)r.bottom - Px(2),
                                   (float)Px(4), colors.accent, 1.0f);
            textColor = colors.onAccent;
        } else if (hovered) {
            canvas.FillRoundedRect((float)r.left + Px(2), (float)r.top + Px(2),
                                   (float)r.right - Px(2), (float)r.bottom - Px(2),
                                   (float)Px(4), colors.shade, colors.hoverOpacity);
        }

        TextMask caption = RenderTextMask(g_popup.labelFont, control.caption,
                                          r.right - r.left, r.bottom - r.top,
                                          DT_CENTER | DT_VCENTER | DT_SINGLELINE |
                                              DT_END_ELLIPSIS | DT_NOPREFIX);
        canvas.BlendMask(caption, r.left, r.top, textColor);
    }

    if (g_popup.highContrast) {
        canvas.FillRoundedRect(0, 0, (float)client.right, (float)client.bottom, (float)Px(8), 0, 0,
                               colors.text, 1.0f, (float)Px(1));
    }

    // Copy to the screen, faded while it slides open.
    std::vector<Pixel> faded;
    const Pixel* finished = canvas.Pixels().data();
    if (g_panel.opacity < 1) {
        faded = ScaleAndFade(canvas, client.right, client.bottom, g_panel.opacity);
        finished = faded.data();
    }
    BITMAPINFO info = {};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = client.right;
    info.bmiHeader.biHeight = -client.bottom;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP buffer = CreateDIBSection(screen, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!buffer || !bits) {
        return;
    }
    memcpy(bits, finished, (size_t)client.right * client.bottom * sizeof(Pixel));
    HDC dc = CreateCompatibleDC(screen);
    HGDIOBJ previousBitmap = SelectObject(dc, buffer);
    BitBlt(screen, 0, 0, client.right, client.bottom, dc, 0, 0, SRCCOPY);
    SelectObject(dc, previousBitmap);
    DeleteDC(dc);
    DeleteObject(buffer);
}

// Where the panel goes: beside the popup, on the side away from the group if
// there's room, otherwise the other side. Always kept on screen.
RECT ComputePanelRect(SIZE size) {
    const RECT& popup = g_popup.fullRect;
    const RECT& work = g_popup.workArea;
    int gap = Px(8);
    int margin = Px(Layout::screenMargin);

    bool popupIsRightOfGroup = (popup.left + popup.right) / 2 >=
                               (g_popup.itemRect.left + g_popup.itemRect.right) / 2;
    int rightSide = popup.right + gap;
    int leftSide = popup.left - gap - size.cx;
    int x;
    if (popupIsRightOfGroup) {
        x = (rightSide + size.cx <= work.right - margin) ? rightSide : leftSide;
    } else {
        x = (leftSide >= work.left + margin) ? leftSide : rightSide;
    }
    g_panel.slideDirection = (x >= popup.right) ? 1 : -1;

    x = std::max((int)(work.left + margin), std::min(x, (int)(work.right - size.cx - margin)));
    int y = std::max((int)(work.top + margin),
                     std::min((int)popup.top, (int)(work.bottom - size.cy - margin)));
    return {x, y, x + size.cx, y + size.cy};
}

void PositionSettingsPanel() {
    if (!g_panel.window) {
        return;
    }
    PanelLayout layout = BuildPanelLayout();
    g_panel.finalRect = ComputePanelRect(layout.size);
    SetWindowPos(g_panel.window, nullptr, g_panel.finalRect.left, g_panel.finalRect.top,
                 layout.size.cx, layout.size.cy, SWP_NOZORDER | SWP_NOACTIVATE);
    InvalidateRect(g_panel.window, nullptr, FALSE);
}

// The settings that make up a tile's look. "Reset appearance" puts these
// back to their built-in defaults (and removes a custom tile icon) without
// touching the popup layout, sorting or the tile's behaviour switches.
const GroupSettingId kTileAppearanceSettings[] = {
    kSettingDesktopIcon,       kSettingTileShape,          kSettingTileRatio,
    kSettingTileFill,          kSettingTileStyle,          kSettingTileCorners,
    kSettingTileIconDensity,   kSettingTileIconScale,      kSettingShowTileLabel,
    kSettingShowAppCount,      kSettingTileLabelSize,      kSettingTileLabelSingleLine,
    kSettingTileShadow,        kSettingTileHoverGlow,      kSettingTileLabelColor,
};

void ResetTileAppearance() {
    if (g_panel.allGroups) {
        for (GroupSettingId id : kTileAppearanceSettings) {
            SetAllGroupsSetting(id, kGroupSettings[id].defaultValue);
        }
        std::wstring groupsRoot = GetGroupsRootPath();
        if (!groupsRoot.empty()) {
            for (const std::wstring& folder : FindAllGroups(groupsRoot)) {
                std::wstring groupPath = groupsRoot + L"\\" + folder;
                for (GroupSettingId id : kTileAppearanceSettings) {
                    int ownValue;
                    if (GetGroupOwnSetting(groupPath, id, &ownValue)) {
                        ClearGroupOwnSetting(groupPath, id);
                    }
                }
                if (!ReadGroupValue(groupPath, L"TileIconPath").empty()) {
                    WriteGroupValue(groupPath, L"TileIconPath", nullptr);
                }
            }
        }
        Wh_Log(L"Reset tile appearance for all groups");
    } else {
        for (GroupSettingId id : kTileAppearanceSettings) {
            SetGroupOwnSetting(g_popup.folderPath, id, kGroupSettings[id].defaultValue);
        }
        if (!ReadGroupValue(g_popup.folderPath, L"TileIconPath").empty()) {
            WriteGroupValue(g_popup.folderPath, L"TileIconPath", nullptr);
        }
        Wh_Log(L"Reset tile appearance for \"%s\"", g_popup.title.c_str());
    }
    if (HWND popup = g_popupWindow) {
        ApplyPopupSettings(popup);
    }
    RequestTilesSync();
    RefreshSettingsPanel();
}

// Changes a setting, for this group or for all groups (whichever the switch
// says), then updates the popup so you can see the result.
void ChangeGroupSetting(GroupSettingId id, int value) {
    if (g_panel.allGroups) {
        SetAllGroupsSetting(id, value);
        // "All groups" means every group (and other folder), so any group's
        // own value for this setting is removed. Sorting and colour change
        // how group icons look, so ask the group watcher to redraw those (it
        // skips folders that aren't groups).
        std::wstring desktopPath = GetDesktopFolderPath();
        for (const std::wstring& folder : FindAllFolders(desktopPath)) {
            std::wstring groupPath = desktopPath + L"\\" + folder;
            int ownValue;
            if (GetGroupOwnSetting(groupPath, id, &ownValue)) {
                ClearGroupOwnSetting(groupPath, id);
            }
            if (id == kSettingSort || id == kSettingTint) {
                RequestGroupCheck(groupPath);
            }
        }
        // The groups themselves live in their own folder (see "Group tiles").
        std::wstring groupsRoot = GetGroupsRootPath();
        if (!groupsRoot.empty()) {
            for (const std::wstring& folder : FindAllGroups(groupsRoot)) {
                std::wstring groupPath = groupsRoot + L"\\" + folder;
                int ownValue;
                if (GetGroupOwnSetting(groupPath, id, &ownValue)) {
                    ClearGroupOwnSetting(groupPath, id);
                }
                if (id == kSettingSort || id == kSettingTint) {
                    RequestGroupCheck(groupPath);
                }
            }
        }
        Wh_Log(L"Set %s to %d for all groups", kGroupSettings[id].key, value);
    } else {
        SetGroupOwnSetting(g_popup.folderPath, id, value);
        if (id == kSettingSort || id == kSettingTint) {
            RequestGroupCheck(g_popup.folderPath);
        }
        Wh_Log(L"Set %s to %d for \"%s\"", kGroupSettings[id].key, value,
               g_popup.title.c_str());
    }

    if (HWND popup = g_popupWindow) {
        ApplyPopupSettings(popup);
    }
    RequestTilesSync();  // The tile shows the new size, colour or content.
}

// Opens Windows' standard colour picker for a colour setting (the group
// colour or the label colour). While it's open, the popup loses focus, which
// would normally make it close; menuOpen tells it to stay open, as for
// right-click menus. Returns false if the picker was cancelled.
bool PickCustomColor(PanelAction action, int* tint) {
    // The picker's 16 "custom colours" boxes. "static" keeps them between
    // uses (until Explorer restarts).
    static COLORREF customColors[16] = {};

    HWND popup = g_popupWindow;
    int current = PanelValue(action);

    CHOOSECOLORW picker = {};
    picker.lStructSize = sizeof(picker);
    picker.hwndOwner = popup;
    picker.lpCustColors = customColors;
    picker.rgbResult = current >= 0 ? (COLORREF)current : RGB(0, 120, 212);
    picker.Flags = CC_FULLOPEN | CC_RGBINIT | CC_ANYCOLOR;

    g_popup.menuOpen = true;
    BOOL chosen = ChooseColorW(&picker);
    g_popup.menuOpen = false;
    if (popup && IsWindow(popup)) {
        SetForegroundWindow(popup);
    }

    if (!chosen) {
        return false;
    }
    *tint = (int)(picker.rgbResult & 0x00FFFFFF);
    return true;
}

void ActivatePanelControl(const PanelControl& control) {
    switch (control.action) {
        case PanelAction::Page:
            if (g_panel.page != control.value) {
                g_panel.page = control.value == 1 ? 1 : 0;
                g_panel.hovered = -1;
                g_panel.pressed = -1;
                PositionSettingsPanel();  // The other page may be taller or shorter.
            }
            break;

        case PanelAction::Scope:
            if (g_panel.allGroups != (control.value == 1)) {
                g_panel.allGroups = (control.value == 1);
                g_panel.hovered = -1;
                g_panel.pressed = -1;
                // The other scope can show different rows (for example the
                // all-groups view may be a list while this group's is icons),
                // so the panel may need to grow or shrink.
                PositionSettingsPanel();
            }
            break;

        case PanelAction::Reset:
            if (!GroupHasAnyOwnSettings()) {
                break;
            }
            for (int id = 0; id < kGroupSettingCount; id++) {
                ClearGroupOwnSetting(g_popup.folderPath, (GroupSettingId)id);
            }
            Wh_Log(L"\"%s\" now uses the all-groups settings", g_popup.title.c_str());
            RequestGroupCheck(g_popup.folderPath);
            if (HWND popup = g_popupWindow) {
                ApplyPopupSettings(popup);
            }
            RequestTilesSync();
            break;

        case PanelAction::Tint:
        case PanelAction::TileLabelColor: {
            int tint = control.value;
            if (tint == kCustomTint && !PickCustomColor(control.action, &tint)) {
                break;
            }
            ChangeGroupSetting(SettingForAction(control.action), tint);
            break;
        }

        case PanelAction::ResetStyle:
            ResetTileAppearance();
            break;

        default: {
            int value = control.isToggle ? (PanelValue(control.action) ? 0 : 1) : control.value;
            ChangeGroupSetting(SettingForAction(control.action), value);
            break;
        }
    }
    if (g_panel.window) {
        InvalidateRect(g_panel.window, nullptr, FALSE);
    }
}

int PanelHitTest(POINT point) {
    PanelLayout layout = BuildPanelLayout();
    for (int i = 0; i < (int)layout.controls.size(); i++) {
        if (PtInRect(&layout.controls[i].rect, point)) {
            return i;
        }
    }
    return -1;
}

// The panel slides a little way out from the popup while fading in.
void StepPanelAnimation(HWND window) {
    float time = std::min(1.0f, (GetTickCount64() - g_panel.openedTime) /
                                    (float)kPanelOpenMilliseconds);
    float progress = 1 - std::pow(1 - time, 3.0f);
    int offset = (int)std::lround((1 - progress) * Px(12)) * -g_panel.slideDirection;
    g_panel.opacity = progress;
    SetWindowPos(window, nullptr, g_panel.finalRect.left + offset, g_panel.finalRect.top, 0, 0,
                 SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    InvalidateRect(window, nullptr, FALSE);
    if (time >= 1) {
        KillTimer(window, kPanelTimer);
        g_panel.opacity = 1;
    }
}

LRESULT CALLBACK PanelWindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    BusyScope busy;  // Covers the colour picker.
    switch (message) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;  // Clicking doesn't take the focus.

        case WM_PAINT: {
            PAINTSTRUCT paint;
            HDC dc = BeginPaint(window, &paint);
            PaintPanel(window, dc);
            EndPaint(window, &paint);
            return 0;
        }

        case WM_ERASEBKGND:
            return 1;

        case WM_MOUSEMOVE: {
            if (!g_panel.trackingMouse) {
                TRACKMOUSEEVENT track = {sizeof(track), TME_LEAVE, window, 0};
                TrackMouseEvent(&track);
                g_panel.trackingMouse = true;
            }
            POINT point = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            int hovered = PanelHitTest(point);
            if (hovered != g_panel.hovered) {
                g_panel.hovered = hovered;
                InvalidateRect(window, nullptr, FALSE);
            }
            return 0;
        }

        case WM_MOUSELEAVE:
            g_panel.trackingMouse = false;
            g_panel.hovered = -1;
            InvalidateRect(window, nullptr, FALSE);
            return 0;

        case WM_LBUTTONDOWN: {
            POINT point = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            g_panel.pressed = PanelHitTest(point);
            if (g_panel.pressed >= 0) {
                SetCapture(window);
            }
            return 0;
        }

        case WM_LBUTTONUP: {
            POINT point = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            int index = PanelHitTest(point);
            int pressed = g_panel.pressed;
            g_panel.pressed = -1;
            if (GetCapture() == window) {
                ReleaseCapture();
            }
            // Same rule as the popup: press and release on the same control.
            if (index >= 0 && index == pressed) {
                PanelLayout layout = BuildPanelLayout();
                ActivatePanelControl(layout.controls[index]);
            }
            return 0;
        }

        case WM_CAPTURECHANGED:
            g_panel.pressed = -1;
            return 0;

        case WM_TIMER:
            if (wParam == kPanelTimer) {
                StepPanelAnimation(window);
            }
            return 0;

        case WM_NCDESTROY:
            g_panel.window = nullptr;
            g_panel.hovered = -1;
            g_panel.pressed = -1;
            g_panel.trackingMouse = false;
            if (HWND popup = g_popupWindow) {
                InvalidateRect(popup, nullptr, FALSE);  // Un-highlight the gear.
            }
            break;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

bool RegisterPanelClass() {
    WNDCLASSEXW windowClass = {};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.style = CS_DROPSHADOW;
    windowClass.lpfnWndProc = PanelWindowProc;
    windowClass.hInstance = g_module;
    windowClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
    windowClass.lpszClassName = g_panelClassName.c_str();
    return RegisterClassExW(&windowClass) != 0;
}

void OpenSettingsPanel(HWND popup) {
    if (g_panel.window || !g_windowClassesRegistered) {
        return;
    }
    g_panel.allGroups = false;
    g_panel.hovered = -1;
    g_panel.pressed = -1;

    PanelLayout layout = BuildPanelLayout();
    g_panel.finalRect = ComputePanelRect(layout.size);
    RECT start = g_panel.finalRect;

    // The popup is the "owner" (the parent argument, for a WS_POPUP window).
    HWND panel = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, g_panelClassName.c_str(),
                                 L"Group settings", WS_POPUP, start.left, start.top,
                                 layout.size.cx, layout.size.cy, popup, nullptr, g_module,
                                 nullptr);
    if (!panel) {
        Wh_Log(L"Couldn't open the settings panel (error %u)", (unsigned)GetLastError());
        return;
    }
    g_panel.window = panel;

    // Same styling as the popup: rounded corners, dark border, and blur.
    DWORD cornerPreference = 2;
    DwmSetWindowAttribute(panel, 33, &cornerPreference, sizeof(cornerPreference));
    BOOL darkMode = g_popup.dark;
    DwmSetWindowAttribute(panel, 20, &darkMode, sizeof(darkMode));
    g_panel.glass = g_popup.glass && EnableBlurBehind(panel);

    if (g_settings.animatePopup) {
        g_panel.opacity = 0;
        g_panel.openedTime = GetTickCount64();
        SetTimer(panel, kPanelTimer, 15, nullptr);
        StepPanelAnimation(panel);
    } else {
        g_panel.opacity = 1;
    }
    ShowWindow(panel, SW_SHOWNOACTIVATE);
    InvalidateRect(popup, nullptr, FALSE);  // Highlight the gear.
}

void CloseSettingsPanel() {
    if (HWND panel = g_panel.window) {
        DestroyWindow(panel);
    }
}

void ToggleSettingsPanel(HWND popup) {
    if (g_panel.window) {
        CloseSettingsPanel();
    } else {
        OpenSettingsPanel(popup);
    }
}

// --- Searching apps across all groups ----------------------------------------
//
// A small search window opened from the desktop (Ctrl+F, the tile menu or the
// keyboard tile mode). It lists apps from every group whose name contains
// what you type, and launches the chosen one with Enter or a click. Like the
// popup, it is drawn on a canvas so it can blur the desktop behind it.

struct SearchHit {
    std::wstring name;
    std::wstring path;
    std::wstring group;
    bool isGroup = false;
    IconImage icon;
    bool iconLoaded = false;
};

void OpenGroupPopupByFolder(const std::wstring& folderPath);

struct {
    HWND window = nullptr;
    std::wstring query;
    std::vector<SearchHit> index;
    std::vector<int> matches;  // Indices into `index`.
    int selected = 0;
    int scroll = 0;
    int hovered = -1;
    int dpi = 96;
    bool dark = false;
    bool highContrast = false;
    bool glass = false;
    bool trackingMouse = false;
    bool menuOpen = false;
    RECT workArea = {};
    RECT fullRect = {};
    HFONT labelFont = nullptr;
    HFONT titleFont = nullptr;
    HFONT symbolFont = nullptr;
} g_search;

std::wstring g_searchClassName;
std::atomic<HWND> g_searchWindowForNotify{nullptr};
constexpr UINT kMsgSearchRefresh = WM_APP + 21;

// Called from the watcher thread after the background search index changed.
void NotifySearchIndexUpdated() {
    if (HWND window = g_searchWindowForNotify.load()) {
        PostMessageW(window, kMsgSearchRefresh, 0, 0);
    }
}

int SPx(int value) {
    return MulDiv(value, g_search.dpi, 96);
}

int SearchRowHeight() {
    return SPx(44);
}

int SearchRowsTop() {
    return SPx(12 + 40 + 8);
}

bool SearchShowingRecent() {
    return g_search.query.empty() && !g_search.matches.empty();
}

int SearchResultsTop() {
    return SearchRowsTop() + (SearchShowingRecent() ? SPx(24) : 0);
}

int SearchVisibleRows() {
    return 8;
}

void FreeSearchFonts() {
    if (g_search.labelFont) {
        DeleteObject(g_search.labelFont);
        g_search.labelFont = nullptr;
    }
    if (g_search.titleFont) {
        DeleteObject(g_search.titleFont);
        g_search.titleFont = nullptr;
    }
    if (g_search.symbolFont) {
        DeleteObject(g_search.symbolFont);
        g_search.symbolFont = nullptr;
    }
}

void CreateSearchFonts() {
    FreeSearchFonts();
    NONCLIENTMETRICSW metrics = {};
    metrics.cbSize = sizeof(metrics);
    SystemParametersInfoForDpi(SPI_GETNONCLIENTMETRICS, sizeof(metrics), &metrics, 0,
                               g_search.dpi);
    LOGFONTW label = metrics.lfMessageFont;
    label.lfQuality = ANTIALIASED_QUALITY;
    g_search.labelFont = CreateFontIndirectW(&label);
    LOGFONTW title = metrics.lfMessageFont;
    title.lfHeight = MulDiv(title.lfHeight, 5, 4);
    title.lfWeight = FW_SEMIBOLD;
    title.lfQuality = ANTIALIASED_QUALITY;
    g_search.titleFont = CreateFontIndirectW(&title);
    for (PCWSTR fontName : {L"Segoe Fluent Icons", L"Segoe MDL2 Assets"}) {
        if (g_search.symbolFont) {
            DeleteObject(g_search.symbolFont);
        }
        g_search.symbolFont = CreateFontW(
            -SPx(16), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH,
            fontName);
        WCHAR actualName[LF_FACESIZE] = L"";
        HDC dc = GetDC(nullptr);
        HGDIOBJ previousFont = SelectObject(dc, g_search.symbolFont);
        GetTextFaceW(dc, LF_FACESIZE, actualName);
        SelectObject(dc, previousFont);
        ReleaseDC(nullptr, dc);
        if (_wcsicmp(actualName, fontName) == 0) {
            break;
        }
    }
}

bool EnableSearchBlur(HWND window) {
    if (!IsTransparencyEnabled()) {
        return false;
    }
    auto setCompositionAttribute = GetSetWindowCompositionAttribute();
    if (!setCompositionAttribute) {
        return false;
    }
    MARGINS everywhere = {-1, -1, -1, -1};
    DwmExtendFrameIntoClientArea(window, &everywhere);
    AccentPolicy accent = {};
    accent.state = 4;
    accent.flags = 2;
    DWORD alpha = (DWORD)std::lround(g_settings.popupOpacity * 2.55);
    COLORREF base = g_search.dark ? RGB(32, 32, 32) : RGB(243, 243, 243);
    accent.tintColor = (alpha << 24) | base;
    WindowCompositionAttributeData data = {19, &accent, sizeof(accent)};
    return setCompositionAttribute(window, &data) != FALSE;
}

PopupColors GetSearchColors() {
    COLORREF accent = GetSysColor(COLOR_HIGHLIGHT);
    if (g_search.highContrast) {
        COLORREF window = GetSysColor(COLOR_WINDOW);
        return {window, window, GetSysColor(COLOR_WINDOWTEXT), GetSysColor(COLOR_GRAYTEXT),
                accent, accent, 0.45f, 0.30f, GetSysColor(COLOR_HIGHLIGHTTEXT)};
    }
    if (g_search.dark) {
        return {RGB(44, 44, 44), RGB(50, 50, 50), RGB(255, 255, 255), RGB(170, 170, 170),
                accent, RGB(255, 255, 255), 0.10f, 0.05f, RGB(255, 255, 255)};
    }
    return {RGB(249, 249, 249), RGB(255, 255, 255), RGB(0, 0, 0), RGB(96, 96, 96), accent,
            RGB(0, 0, 0), 0.07f, 0.035f, RGB(255, 255, 255)};
}

SIZE SearchWindowSize() {
    int width = SPx(460);
    int rows = 0;
    if (!g_search.matches.empty()) {
        rows = std::min((int)g_search.matches.size(), SearchVisibleRows());
    } else if (!g_search.query.empty()) {
        rows = 1;  // "No matches"
    }
    int height = SearchResultsTop() + rows * SearchRowHeight() + SPx(8);
    return {width, height};
}

RECT SearchRectForSize(SIZE size) {
    const RECT& work = g_search.workArea;
    int x = work.left + ((work.right - work.left) - size.cx) / 2;
    int y = work.top + ((work.bottom - work.top) - size.cy) / 3;
    x = std::max((int)work.left, x);
    y = std::max((int)work.top, y);
    return {x, y, x + size.cx, y + size.cy};
}

void ResizeSearchWindow() {
    if (!g_search.window) {
        return;
    }
    SIZE size = SearchWindowSize();
    RECT rect = SearchRectForSize(size);
    g_search.fullRect = rect;
    SetWindowPos(g_search.window, nullptr, rect.left, rect.top, size.cx, size.cy,
                 SWP_NOZORDER | SWP_NOACTIVATE);
    InvalidateRect(g_search.window, nullptr, FALSE);
}

void RefreshSearchIndexCopy() {
    std::vector<SearchHit> items;
    std::wstring groupBadge = Tr(Text::SearchGroupBadge);
    {
        std::lock_guard<std::mutex> lock(g_searchIndexLock);
        items.reserve(g_searchIndexApps.size() + g_searchIndexGroups.size());
        for (const SearchIndexApp& app : g_searchIndexApps) {
            SearchHit hit;
            hit.name = app.name;
            hit.path = app.path;
            hit.group = app.group;
            hit.isGroup = false;
            items.push_back(std::move(hit));
        }
        for (const SearchIndexGroup& group : g_searchIndexGroups) {
            SearchHit hit;
            hit.name = group.name;
            hit.path = group.path;
            hit.group = groupBadge;
            hit.isGroup = true;
            items.push_back(std::move(hit));
        }
    }
    g_search.index = std::move(items);
}

void RecomputeSearchMatches() {
    g_search.matches.clear();
    g_search.selected = 0;
    g_search.scroll = 0;
    g_search.hovered = -1;
    if (g_search.query.empty()) {
        // Empty query: show recently launched apps that are still in a group.
        for (const std::wstring& path : GetRecentApps()) {
            for (int i = 0; i < (int)g_search.index.size(); i++) {
                if (!g_search.index[i].isGroup &&
                    _wcsicmp(g_search.index[i].path.c_str(), path.c_str()) == 0) {
                    g_search.matches.push_back(i);
                    break;
                }
            }
            if (g_search.matches.size() >= kMaxRecentApps) {
                break;
            }
        }
        ResizeSearchWindow();
        return;
    }

    // Split the query into words; every word must appear in the app's name
    // or group name, in any order ("chr map" finds Character Map).
    std::vector<std::wstring> words;
    for (size_t start = 0; start < g_search.query.size();) {
        while (start < g_search.query.size() && iswspace(g_search.query[start])) {
            start++;
        }
        size_t end = start;
        while (end < g_search.query.size() && !iswspace(g_search.query[end])) {
            end++;
        }
        if (end > start) {
            std::wstring word = g_search.query.substr(start, end - start);
            CharLowerBuffW(word.data(), (DWORD)word.size());
            words.push_back(std::move(word));
        }
        start = end;
    }
    if (!words.empty()) {
        std::vector<std::pair<int, int>> found;  // {score, index}; lower score first.
        for (int i = 0; i < (int)g_search.index.size(); i++) {
            const SearchHit& item = g_search.index[i];
            std::wstring haystack =
                item.isGroup ? item.name : item.name + L" " + item.group;
            CharLowerBuffW(haystack.data(), (DWORD)haystack.size());
            int score = INT_MAX;
            bool allMatch = true;
            for (const std::wstring& word : words) {
                size_t position = haystack.find(word);
                if (position == std::wstring::npos) {
                    allMatch = false;
                    break;
                }
                score = std::min(score, (int)position);
            }
            if (allMatch) {
                found.push_back({score, i});
            }
        }
        std::stable_sort(found.begin(), found.end(),
                         [](const auto& a, const auto& b) { return a.first < b.first; });
        for (size_t i = 0; i < found.size() && i < 60; i++) {
            g_search.matches.push_back(found[i].second);
        }
    }
    ResizeSearchWindow();
}

void LaunchSearchPath(std::wstring path, bool isGroup) {
    if (HWND window = g_search.window) {
        DestroyWindow(window);
    }
    if (isGroup) {
        OpenGroupPopupByFolder(path);
        return;
    }
    RecordRecentApp(path);
    SHELLEXECUTEINFOW info = {};
    info.cbSize = sizeof(info);
    info.lpFile = path.c_str();
    info.nShow = SW_SHOWNORMAL;
    if (!ShellExecuteExW(&info)) {
        Wh_Log(L"Couldn't launch \"%s\" (error %u)", path.c_str(), (unsigned)GetLastError());
    }
}

void OpenSearchLocationPath(std::wstring path, bool isGroup) {
    if (HWND window = g_search.window) {
        DestroyWindow(window);
    }
    if (isGroup) {
        SHELLEXECUTEINFOW info = {};
        info.cbSize = sizeof(info);
        info.lpVerb = L"open";
        info.lpFile = path.c_str();
        info.nShow = SW_SHOWNORMAL;
        if (!ShellExecuteExW(&info)) {
            Wh_Log(L"Couldn't open the group folder (error %u)", (unsigned)GetLastError());
        }
        return;
    }
    PIDLIST_ABSOLUTE pidl = ILCreateFromPathW(path.c_str());
    if (pidl) {
        SHOpenFolderAndSelectItems(pidl, 0, nullptr, 0);
        ILFree(pidl);
    } else {
        Wh_Log(L"Couldn't find \"%s\" to open its location", path.c_str());
    }
}

void LaunchSearchHit(int index) {
    if (index < 0 || index >= (int)g_search.matches.size()) {
        return;
    }
    const SearchHit hit = g_search.index[g_search.matches[index]];
    LaunchSearchPath(hit.path, hit.isGroup);
}

void OpenSearchHitLocation(int index) {
    if (index < 0 || index >= (int)g_search.matches.size()) {
        return;
    }
    const SearchHit hit = g_search.index[g_search.matches[index]];
    OpenSearchLocationPath(hit.path, hit.isGroup);
}

void EnsureSearchSelectionVisible() {
    int visible = SearchVisibleRows();
    if (g_search.selected < g_search.scroll) {
        g_search.scroll = g_search.selected;
    } else if (g_search.selected >= g_search.scroll + visible) {
        g_search.scroll = g_search.selected - visible + 1;
    }
    g_search.scroll = std::clamp(g_search.scroll, 0,
                                 std::max(0, (int)g_search.matches.size() - visible));
}

int SearchRowAtPoint(POINT point) {
    RECT client;
    GetClientRect(g_search.window, &client);
    int top = SearchResultsTop();
    if (point.y < top) {
        return -1;
    }
    int row = (point.y - top) / SearchRowHeight() + g_search.scroll;
    if (row < 0 || row >= (int)g_search.matches.size()) {
        return -1;
    }
    if (point.y >= top + SearchVisibleRows() * SearchRowHeight()) {
        return -1;
    }
    return row;
}

void PaintSearch(HWND window, HDC screen) {
    RECT client;
    GetClientRect(window, &client);
    if (client.right <= 0 || client.bottom <= 0) {
        return;
    }
    PopupColors colors = GetSearchColors();
    IconCanvas canvas(client.right, client.bottom);
    if (!g_search.glass) {
        canvas.FillAll(colors.background);
    }

    int padding = SPx(12);
    RECT field = {padding, padding, client.right - padding, padding + SPx(40)};
    canvas.FillRoundedRect((float)field.left, (float)field.top, (float)field.right,
                           (float)field.bottom, (float)SPx(8), colors.field,
                           g_search.glass ? 0.55f : 1.0f, colors.dimText, 0.25f, 1.0f);

    RECT glyph = {field.left + SPx(8), field.top, field.left + SPx(36), field.bottom};
    TextMask glyphMask = RenderTextMask(g_search.symbolFont, L"\xE721",
                                        glyph.right - glyph.left, glyph.bottom - glyph.top,
                                        DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    canvas.BlendMask(glyphMask, glyph.left, glyph.top, colors.dimText);

    RECT text = {glyph.right + SPx(2), field.top, field.right - SPx(8), field.bottom};
    int textWidth = text.right - text.left;
    int textHeight = text.bottom - text.top;
    if (g_search.query.empty()) {
        TextMask placeholder = RenderTextMask(g_search.titleFont, Tr(Text::SearchPlaceholder),
                                              textWidth - SPx(6), textHeight,
                                              DT_LEFT | DT_VCENTER | DT_SINGLELINE |
                                                  DT_END_ELLIPSIS | DT_NOPREFIX);
        canvas.BlendMask(placeholder, text.left + SPx(6), text.top, colors.dimText);
    } else {
        TextMask typed = RenderTextMask(g_search.titleFont, g_search.query, textWidth,
                                        textHeight,
                                        DT_LEFT | DT_VCENTER | DT_SINGLELINE |
                                            DT_END_ELLIPSIS | DT_NOPREFIX);
        canvas.BlendMask(typed, text.left, text.top, colors.text);
    }
    // A caret after the text, like a text field's.
    int caretX = text.left + std::min(TextWidth(g_search.titleFont, g_search.query),
                                      std::max(0, textWidth - SPx(4)));
    canvas.FillRoundedRect((float)caretX + 1.0f, (float)field.top + SPx(9),
                           (float)caretX + 1.0f + (float)SPx(2),
                           (float)field.bottom - SPx(9), (float)SPx(1), colors.text, 0.9f);

    int rowsTop = SearchRowsTop();
    int resultsTop = SearchResultsTop();
    int rowHeight = SearchRowHeight();
    if (SearchShowingRecent()) {
        RECT heading = {padding + SPx(10), rowsTop, client.right - padding, resultsTop};
        TextMask headingMask = RenderTextMask(
            g_search.labelFont, Tr(Text::SearchRecent), heading.right - heading.left,
            heading.bottom - heading.top,
            DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        canvas.BlendMask(headingMask, heading.left, heading.top, colors.dimText);
    }
    if (!g_search.query.empty() && g_search.matches.empty()) {
        RECT message = {padding, rowsTop, client.right - padding, rowsTop + rowHeight};
        TextMask empty = RenderTextMask(g_search.labelFont, Tr(Text::SearchNoMatches),
                                        message.right - message.left,
                                        message.bottom - message.top,
                                        DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        canvas.BlendMask(empty, message.left, message.top, colors.dimText);
    } else {
        int visible = SearchVisibleRows();
        for (int row = 0; row < visible; row++) {
            int matchIndex = g_search.scroll + row;
            if (matchIndex >= (int)g_search.matches.size()) {
                break;
            }
            SearchHit& hit = g_search.index[g_search.matches[matchIndex]];
            RECT cell = {padding, resultsTop + row * rowHeight, client.right - padding,
                         resultsTop + (row + 1) * rowHeight};
            bool chosen = matchIndex == g_search.selected;
            bool hovered = matchIndex == g_search.hovered;
            if (chosen || hovered) {
                canvas.FillRoundedRect((float)cell.left + SPx(2), (float)cell.top + SPx(2),
                                       (float)cell.right - SPx(2), (float)cell.bottom - SPx(2),
                                       (float)SPx(6), chosen ? colors.accent : colors.shade,
                                       chosen ? 0.22f : colors.hoverOpacity);
            }
            int iconSide = SPx(28);
            int iconLeft = cell.left + SPx(10);
            int iconTop = cell.top + (rowHeight - iconSide) / 2;
            if (!hit.iconLoaded) {
                hit.icon = LoadItemIcon(hit.path, iconSide);
                hit.iconLoaded = true;
            }
            if (hit.icon.size > 0) {
                canvas.DrawImage(hit.icon, iconLeft, iconTop);
            }
            int nameLeft = iconLeft + iconSide + SPx(10);
            int groupWidth = std::min(TextWidth(g_search.labelFont, hit.group) + SPx(12),
                                      (int)(cell.right - nameLeft) / 2);
            RECT nameRect = {nameLeft, cell.top, cell.right - SPx(10) - groupWidth, cell.bottom};
            TextMask nameMask = RenderTextMask(g_search.labelFont, hit.name,
                                               std::max(10, (int)(nameRect.right - nameRect.left)),
                                               rowHeight,
                                               DT_LEFT | DT_VCENTER | DT_SINGLELINE |
                                                   DT_END_ELLIPSIS | DT_NOPREFIX);
            canvas.BlendMask(nameMask, nameRect.left, nameRect.top, colors.text);
            if (groupWidth > SPx(24)) {
                RECT groupRect = {cell.right - SPx(10) - groupWidth, cell.top, cell.right - SPx(10),
                                  cell.bottom};
                TextMask groupMask =
                    RenderTextMask(g_search.labelFont, hit.group, groupWidth, rowHeight,
                                   DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS |
                                       DT_NOPREFIX);
                canvas.BlendMask(groupMask, groupRect.left, groupRect.top, colors.dimText);
            }
        }
    }

    if (g_search.highContrast) {
        canvas.FillRoundedRect(0, 0, (float)client.right, (float)client.bottom, (float)SPx(8), 0,
                               0, colors.text, 1.0f, (float)SPx(1));
    }

    BITMAPINFO info = {};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = client.right;
    info.bmiHeader.biHeight = -client.bottom;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP buffer = CreateDIBSection(screen, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!buffer || !bits) {
        return;
    }
    memcpy(bits, canvas.Pixels().data(), (size_t)client.right * client.bottom * sizeof(Pixel));
    HDC dc = CreateCompatibleDC(screen);
    HGDIOBJ previousBitmap = SelectObject(dc, buffer);
    BitBlt(screen, 0, 0, client.right, client.bottom, dc, 0, 0, SRCCOPY);
    SelectObject(dc, previousBitmap);
    DeleteDC(dc);
    DeleteObject(buffer);
}

LRESULT CALLBACK SearchWindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    BusyScope busy;
    switch (message) {
        case WM_MOUSEACTIVATE:
            return MA_ACTIVATE;

        case WM_PAINT: {
            PAINTSTRUCT paint;
            HDC dc = BeginPaint(window, &paint);
            PaintSearch(window, dc);
            EndPaint(window, &paint);
            return 0;
        }

        case WM_ERASEBKGND:
            return 1;

        case WM_MOUSEMOVE: {
            if (!g_search.trackingMouse) {
                TRACKMOUSEEVENT track = {sizeof(track), TME_LEAVE, window, 0};
                TrackMouseEvent(&track);
                g_search.trackingMouse = true;
            }
            POINT point = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            int row = SearchRowAtPoint(point);
            if (row != g_search.hovered) {
                g_search.hovered = row;
                InvalidateRect(window, nullptr, FALSE);
            }
            return 0;
        }

        case WM_MOUSELEAVE:
            g_search.trackingMouse = false;
            g_search.hovered = -1;
            InvalidateRect(window, nullptr, FALSE);
            return 0;

        case WM_LBUTTONUP: {
            POINT point = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            int row = SearchRowAtPoint(point);
            if (row >= 0) {
                LaunchSearchHit(row);
            }
            return 0;
        }

        case WM_RBUTTONUP: {
            POINT point = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            int row = SearchRowAtPoint(point);
            if (row < 0) {
                return 0;
            }
            // Capture the hit before the menu runs: if the background index
            // refreshes meanwhile, row numbers could point at another item.
            const SearchHit& clicked = g_search.index[g_search.matches[row]];
            std::wstring clickedPath = clicked.path;
            bool clickedIsGroup = clicked.isGroup;
            g_search.selected = row;
            POINT screen = point;
            ClientToScreen(window, &screen);
            HMENU menu = CreatePopupMenu();
            if (!menu) {
                return 0;
            }
            AppendMenuW(menu, MF_STRING, 1, Tr(Text::TileMenuOpen));
            AppendMenuW(menu, MF_STRING, 2, Tr(Text::OpenFileLocation));
            SetMenuDefaultItem(menu, 1, FALSE);
            g_search.menuOpen = true;
            UINT command = TrackPopupMenuEx(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON, screen.x,
                                            screen.y, window, nullptr);
            g_search.menuOpen = false;
            DestroyMenu(menu);
            if (!IsWindow(window)) {
                return 0;
            }
            if (command == 1) {
                LaunchSearchPath(clickedPath, clickedIsGroup);
            } else if (command == 2) {
                OpenSearchLocationPath(clickedPath, clickedIsGroup);
            }
            if (IsWindow(window)) {
                InvalidateRect(window, nullptr, FALSE);
            }
            return 0;
        }

        case WM_KEYDOWN: {
            int count = (int)g_search.matches.size();
            if (wParam == VK_ESCAPE) {
                DestroyWindow(window);
            } else if (wParam == VK_BACK) {
                if (!g_search.query.empty()) {
                    g_search.query.pop_back();
                    RecomputeSearchMatches();
                    InvalidateRect(window, nullptr, FALSE);
                }
            } else if (wParam == VK_UP && count > 0) {
                g_search.selected = std::max(0, g_search.selected - 1);
                EnsureSearchSelectionVisible();
                InvalidateRect(window, nullptr, FALSE);
            } else if (wParam == VK_DOWN && count > 0) {
                g_search.selected = std::min(count - 1, g_search.selected + 1);
                EnsureSearchSelectionVisible();
                InvalidateRect(window, nullptr, FALSE);
            } else if (wParam == VK_PRIOR && count > 0) {
                g_search.selected = std::max(0, g_search.selected - SearchVisibleRows());
                EnsureSearchSelectionVisible();
                InvalidateRect(window, nullptr, FALSE);
            } else if (wParam == VK_NEXT && count > 0) {
                g_search.selected = std::min(count - 1, g_search.selected + SearchVisibleRows());
                EnsureSearchSelectionVisible();
                InvalidateRect(window, nullptr, FALSE);
            } else if (wParam == VK_RETURN) {
                if (count > 0) {
                    if (GetKeyState(VK_CONTROL) & 0x8000) {
                        OpenSearchHitLocation(g_search.selected);
                    } else {
                        LaunchSearchHit(g_search.selected);
                    }
                }
            } else if (wParam == 'V' && (GetKeyState(VK_CONTROL) & 0x8000)) {
                if (OpenClipboard(window)) {
                    HANDLE data = GetClipboardData(CF_UNICODETEXT);
                    if (data) {
                        if (const WCHAR* text = (const WCHAR*)GlobalLock(data)) {
                            for (const WCHAR* p = text; *p && g_search.query.size() < 120; p++) {
                                if (*p >= L' ' && *p != 127) {
                                    g_search.query.push_back(*p);
                                } else if (*p == L'\n' || *p == L'\r') {
                                    break;
                                }
                            }
                            GlobalUnlock(data);
                            RecomputeSearchMatches();
                            InvalidateRect(window, nullptr, FALSE);
                        }
                    }
                    CloseClipboard();
                }
            }
            return 0;
        }

        case WM_CHAR: {
            WCHAR ch = (WCHAR)wParam;
            if (ch >= L' ' && ch != 127 && g_search.query.size() < 120) {
                g_search.query.push_back(ch);
                RecomputeSearchMatches();
                InvalidateRect(window, nullptr, FALSE);
            }
            return 0;
        }

        case kMsgSearchRefresh: {
            if (g_search.menuOpen) {
                // Don't reorder or reset rows under an open context menu; the
                // watcher posts another refresh once the index changes again.
                return 0;
            }
            // Keep the selected row on the same item across re-indexing.
            std::wstring selectedPath;
            bool selectedIsGroup = false;
            int selectedOffset = std::max(0, g_search.selected - g_search.scroll);
            if (g_search.selected >= 0 && g_search.selected < (int)g_search.matches.size()) {
                const SearchHit& selected =
                    g_search.index[g_search.matches[g_search.selected]];
                selectedPath = selected.path;
                selectedIsGroup = selected.isGroup;
            }
            RefreshSearchIndexCopy();
            RecomputeSearchMatches();
            if (!selectedPath.empty()) {
                for (int i = 0; i < (int)g_search.matches.size(); i++) {
                    const SearchHit& hit = g_search.index[g_search.matches[i]];
                    if (hit.isGroup == selectedIsGroup &&
                        _wcsicmp(hit.path.c_str(), selectedPath.c_str()) == 0) {
                        g_search.selected = i;
                        g_search.scroll = std::clamp(
                            std::max(0, i - selectedOffset), 0,
                            std::max(0, (int)g_search.matches.size() - SearchVisibleRows()));
                        break;
                    }
                }
            }
            InvalidateRect(window, nullptr, FALSE);
            return 0;
        }

        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE && !g_search.menuOpen) {
                PostMessageW(window, WM_CLOSE, 0, 0);
            }
            break;

        case WM_CLOSE:
            DestroyWindow(window);
            return 0;

        case WM_NCDESTROY:
            g_search.window = nullptr;
            if (g_searchWindowForNotify.load() == window) {
                g_searchWindowForNotify.store(nullptr);
            }
            g_search.trackingMouse = false;
            g_search.menuOpen = false;
            g_search.hovered = -1;
            FreeSearchFonts();
            g_search.index.clear();
            g_search.matches.clear();
            break;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

bool RegisterSearchClass() {
    WNDCLASSEXW windowClass = {};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.style = CS_DROPSHADOW;
    windowClass.lpfnWndProc = SearchWindowProc;
    windowClass.hInstance = g_module;
    windowClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
    windowClass.lpszClassName = g_searchClassName.c_str();
    return RegisterClassExW(&windowClass) != 0;
}

void CloseGlobalSearch() {
    if (HWND window = g_search.window) {
        DestroyWindow(window);
    }
}

// The optional system-wide hotkey that opens the search from any app. It is
// registered on the desktop's DefView window, so WM_HOTKEY arrives on the
// desktop thread and is handled by DefViewSubclassProc.
constexpr int kSearchHotkeyId = 0xD4A1;
bool g_searchHotkeyRegistered = false;
bool g_searchHotkeyAttempted = false;
HWND g_searchHotkeyWindow = nullptr;
UINT g_searchHotkeyAttemptMods = 0;
UINT g_searchHotkeyAttemptVk = 0;

void UpdateSearchHotkey(HWND window) {
    if (!window || !IsWindow(window)) {
        return;
    }
    if (g_searchHotkeyRegistered && g_searchHotkeyWindow != window) {
        g_searchHotkeyRegistered = false;
        g_searchHotkeyAttempted = false;
    }
    if (g_searchHotkeyRegistered) {
        if (g_settings.searchHotkeyValid && g_searchHotkeyWindow == window &&
            g_settings.searchHotkeyMods == g_searchHotkeyAttemptMods &&
            g_settings.searchHotkeyVk == g_searchHotkeyAttemptVk) {
            return;
        }
        UnregisterHotKey(g_searchHotkeyWindow, kSearchHotkeyId);
        g_searchHotkeyRegistered = false;
    }
    if (!g_settings.searchHotkeyValid) {
        g_searchHotkeyAttempted = false;
        return;
    }
    if (g_searchHotkeyAttempted && g_searchHotkeyWindow == window &&
        g_settings.searchHotkeyMods == g_searchHotkeyAttemptMods &&
        g_settings.searchHotkeyVk == g_searchHotkeyAttemptVk) {
        return;  // Already tried this combination (it may be taken by another app).
    }
    g_searchHotkeyAttempted = true;
    g_searchHotkeyWindow = window;
    g_searchHotkeyAttemptMods = g_settings.searchHotkeyMods;
    g_searchHotkeyAttemptVk = g_settings.searchHotkeyVk;
    if (RegisterHotKey(window, kSearchHotkeyId,
                       g_settings.searchHotkeyMods | MOD_NOREPEAT,
                       g_settings.searchHotkeyVk)) {
        g_searchHotkeyRegistered = true;
        Wh_Log(L"Registered the global search hotkey");
    } else {
        Wh_Log(L"Couldn't register the global search hotkey (error %u)",
               (unsigned)GetLastError());
    }
}

void UnregisterSearchHotkey() {
    if (g_searchHotkeyRegistered && g_searchHotkeyWindow) {
        UnregisterHotKey(g_searchHotkeyWindow, kSearchHotkeyId);
    }
    g_searchHotkeyRegistered = false;
    g_searchHotkeyAttempted = false;
    g_searchHotkeyWindow = nullptr;
}

void OpenGlobalSearch() {
    if (g_stopping) {
        return;
    }
    if (g_search.window) {
        DestroyWindow(g_search.window);
    }
    if (!g_windowClassesRegistered || g_searchClassName.empty()) {
        return;
    }
    if (g_popupWindow) {
        ClosePopupAnimated(g_popupWindow);
    }
    g_search.query.clear();
    g_search.matches.clear();
    g_search.selected = 0;
    g_search.scroll = 0;
    g_search.hovered = -1;
    g_search.trackingMouse = false;
    g_search.menuOpen = false;
    RefreshSearchIndexCopy();
    POINT cursor;
    GetCursorPos(&cursor);
    HMONITOR monitor = MonitorFromPoint(cursor, MONITOR_DEFAULTTONEAREST);
    MONITORINFO info = {};
    info.cbSize = sizeof(info);
    if (!GetMonitorInfoW(monitor, &info)) {
        RECT work = {0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
        g_search.workArea = work;
    } else {
        g_search.workArea = info.rcWork;
    }
    UINT dpiX = 96, dpiY = 96;
    GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpiX, &dpiY);
    g_search.dpi = (int)dpiX;
    g_search.dark = IsSystemDarkMode();
    g_search.highContrast = IsHighContrast();
    CreateSearchFonts();
    RecomputeSearchMatches();  // Fills in recent apps for the empty query too.
    SIZE size = SearchWindowSize();
    RECT rect = SearchRectForSize(size);
    HWND window = CreateWindowExW(WS_EX_TOOLWINDOW, g_searchClassName.c_str(), L"Search",
                                  WS_POPUP, rect.left, rect.top, size.cx, size.cy, nullptr,
                                  nullptr, g_module, nullptr);
    if (!window) {
        Wh_Log(L"Couldn't create the search window (error %u)", (unsigned)GetLastError());
        FreeSearchFonts();
        return;
    }
    g_search.window = window;
    g_searchWindowForNotify.store(window);
    g_search.fullRect = rect;
    DWORD cornerPreference = 2;
    DwmSetWindowAttribute(window, 33, &cornerPreference, sizeof(cornerPreference));
    BOOL darkMode = g_search.dark;
    DwmSetWindowAttribute(window, 20, &darkMode, sizeof(darkMode));
    g_search.glass =
        g_settings.blurredPopup && !g_search.highContrast && EnableSearchBlur(window);
    ShowWindow(window, SW_SHOW);
    SetForegroundWindow(window);
    InvalidateRect(window, nullptr, FALSE);
}

// Opens the popup for a group (or other folder), beside it on the desktop.
// `anchor` is the group's icon and `item` is the icon plus its label, both
// in screen coordinates. `byHover`: opened by hovering, so it doesn't take
// the focus, and closes when the mouse leaves (see CheckMouseLeft).
void ShowGroupPopup(const std::wstring& folderPath, const std::wstring& title,
                    const RECT& anchor, const RECT& item, bool isGroup, bool byHover) {
    if (HWND existing = g_popupWindow) {
        DestroyWindow(existing);
    }
    if (!g_windowClassesRegistered) {
        return;
    }

    // Which monitor is the group on, and what's its display scaling?
    POINT center = {(anchor.left + anchor.right) / 2, (anchor.top + anchor.bottom) / 2};
    HMONITOR monitor = MonitorFromPoint(center, MONITOR_DEFAULTTONEAREST);
    UINT dpiX = 96, dpiY = 96;
    GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpiX, &dpiY);

    g_popup.dpi = dpiX;
    g_popup.dark = IsSystemDarkMode();
    g_popup.highContrast = IsHighContrast();
    g_popup.title = title;
    g_popup.folderPath = folderPath;
    g_popup.isGroup = isGroup;
    g_popup.hoverOpened = byHover;
    g_popup.closeOnLeave = byHover;
    g_popup.leftTime = 0;
    g_popup.scroll = 0;
    g_popup.scrollTarget = 0;
    g_popup.openedTime = GetTickCount64();
    g_popup.hovered = -1;
    g_popup.keyboard = -1;
    g_popup.typeSearch.clear();
    g_popup.typeSearchTime = 0;
    g_popup.pressed = -1;
    g_popup.titleHovered = false;
    g_popup.titlePressed = false;
    g_popup.draggingOut = false;
    g_popup.reordering = false;
    g_popup.dragged = -1;
    g_popup.gearHovered = false;
    g_popup.gearPressed = false;
    ReadPopupLayoutSettings();
    LoadGroupItems(folderPath);
    CreatePopupFonts();

    MONITORINFO monitorInfo = {};
    monitorInfo.cbSize = sizeof(monitorInfo);
    GetMonitorInfoW(monitor, &monitorInfo);
    g_popup.workArea = monitorInfo.rcWork;  // PopupSize needs this.
    SIZE size = PopupSize();

    // Every app starts in its own slot, so there's nothing to animate yet.
    // (A WS_POPUP window has no border, so its inside is as wide as it is.)
    for (int i = 0; i < (int)g_popup.items.size(); i++) {
        RECT cell = PopupCellRect(i, size.cx);
        g_popup.items[i].x = (float)cell.left;
        g_popup.items[i].y = (float)cell.top;
    }
    g_popup.iconRect = anchor;
    g_popup.itemRect = item;

    g_popup.layoutSize = size;
    g_popup.fullRect = ComputePopupRect(size);
    g_popup.animation = 0;
    g_popup.contentOpacity = 1;

    // With the animation, the window starts out exactly over the group's
    // icon, and grows from there.
    RECT start = g_settings.animatePopup ? anchor : g_popup.fullRect;

    // WS_POPUP: no title bar or border. WS_EX_TOOLWINDOW: no taskbar button.
    HWND window = CreateWindowExW(
        WS_EX_TOOLWINDOW, g_popupClassName.c_str(), title.c_str(), WS_POPUP, start.left, start.top,
        std::max(1L, start.right - start.left), std::max(1L, start.bottom - start.top),
        nullptr, nullptr, g_module, nullptr);
    if (!window) {
        Wh_Log(L"Couldn't create the popup (error %u)", (unsigned)GetLastError());
        FreePopupResources();
        return;
    }
    g_popupWindow = window;

    // Windows 11 window styling: rounded corners, and a dark border in dark
    // mode. The numbers are DWMWA_WINDOW_CORNER_PREFERENCE (33) with
    // DWMWCP_ROUND (2), and DWMWA_USE_IMMERSIVE_DARK_MODE (20).
    DWORD cornerPreference = 2;
    DwmSetWindowAttribute(window, 33, &cornerPreference, sizeof(cornerPreference));
    BOOL darkMode = g_popup.dark;
    DwmSetWindowAttribute(window, 20, &darkMode, sizeof(darkMode));

    // The blurred, see-through background, like the Start menu (see
    // EnableBlurBehind above). If it can't be turned on, the popup is solid.
    g_popup.glass = g_settings.blurredPopup && !g_popup.highContrast && EnableBlurBehind(window);

    if (g_settings.animatePopup) {
        g_popup.contentOpacity = 0;  // Fully faded until the first step.
    }
    if (byHover) {
        // Shown on top, but without taking the focus from whatever has it.
        ShowWindow(window, SW_SHOWNOACTIVATE);
        SetWindowPos(window, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        SetTimer(window, kLeaveTimer, 100, nullptr);
    } else {
        ShowWindow(window, SW_SHOW);
        SetForegroundWindow(window);
    }
    if (g_settings.animatePopup) {
        StartOpenClose(window, 1);
    }
}

// ---- 9b. Group tiles on the desktop ----------------------------------------
//
// Windows draws every ordinary desktop icon in the same fixed-size grid cell,
// so a folder's icon can't be bigger (or smaller) than the others. To give
// each group its own size - and a working area to match - the mod draws the
// groups itself: each group is a small see-through window (a "tile") on the
// desktop, with its tile picture, its name, and a click/hover/drop area the
// size of the whole window. The group folders themselves are kept in
// %LOCALAPPDATA%\DesktopAppGroups\Groups, off the desktop, so Explorer
// doesn't draw its own icon for them next to the tiles.
//
// The tiles are child windows of the desktop's folder view (SHELLDLL_DefView),
// created and handled on the desktop's thread, like the popup. Each tile
// remembers where it was put ("TilePos" in the group's data) and can be
// dragged anywhere on the desktop.

// Sizes of the tile's short side at 100% display scaling, for the three
// "Desktop icon" choices: Small, Medium, Large. Rectangular shapes make the
// other side longer according to the chosen proportions (see TilePixelSize).
const int kTileSizes[] = {48, 64, 96};

// Everything about how a group's tile looks and behaves on the desktop,
// read from the group's settings (see "Group settings").
struct TileSettings {
    int preset = 2;                   // 0 = small, 1 = medium, 2 = large.
    int shape = kTileShapeSquare;     // Square, horizontal or vertical rectangle.
    int ratio = kTileRatioDefault;    // 4:3, 3:2, 2:1 or 16:9 for rectangles.
    int fill = kTileFillDefault;      // Background density: 0 light, 1 normal, 2 dense.
    int style = kTileStyleGlass;      // Background: 0 glass, 1 solid colour, 2 outline.
    int corners = kTileCornerDefault; // 0 small, 1 medium, 2 large, 3 round.
    int iconDensity = 0;              // 0 = standard icon grid, 1 = denser (more icons).
    bool showLabel = true;            // Draw the group's name under the tile.
    int countMode = kTileCountOff;    // 0 = off, 1 = corner badge, 2 = in the label.
    int labelSize = 1;                // 0 = small, 1 = normal, 2 = large label text.
    bool labelSingleLine = false;     // Keep the label on one line with an ellipsis.
    bool shadow = false;              // Draw a soft shadow under the tile.
    bool hoverGlow = false;           // Accent highlight around the tile under the mouse.
    bool locked = false;              // Don't let the tile be dragged around.
    bool snapToGrid = false;          // Dropped tiles snap to the desktop icon grid.
    bool edgeSnap = false;            // Dropped tiles snap to the screen edges.
    bool smartAlign = false;          // Magnet to other tiles while dragging.
    bool raiseOnUse = false;          // Clicking or dragging brings the tile to the front.
    int iconScale = 1;                // 0 = small tile icons, 1 = normal, 2 = large.
    int labelColor = -1;              // Label colour, or -1 for the default white.
    std::wstring customIconPath;      // Picture shown instead of the app icons.
};

TileSettings ReadTileSettings(const std::wstring& folderPath) {
    TileSettings s;
    s.preset = std::clamp(GetGroupSetting(folderPath, kSettingDesktopIcon), 0, 2);
    s.shape = std::clamp(GetGroupSetting(folderPath, kSettingTileShape), 0, 2);
    s.ratio = std::clamp(GetGroupSetting(folderPath, kSettingTileRatio), 0, kTileRatioCount - 1);
    s.fill = std::clamp(GetGroupSetting(folderPath, kSettingTileFill), 0, kTileFillLevels - 1);
    s.style = std::clamp(GetGroupSetting(folderPath, kSettingTileStyle), 0, 2);
    s.corners = std::clamp(GetGroupSetting(folderPath, kSettingTileCorners), 0,
                           kTileCornerPresets - 1);
    s.iconDensity = GetGroupSetting(folderPath, kSettingTileIconDensity) != 0 ? 1 : 0;
    s.showLabel = GetGroupSetting(folderPath, kSettingShowTileLabel) != 0;
    s.countMode = std::clamp(GetGroupSetting(folderPath, kSettingShowAppCount), 0, 2);
    s.labelSize = std::clamp(GetGroupSetting(folderPath, kSettingTileLabelSize), 0, 2);
    s.labelSingleLine = GetGroupSetting(folderPath, kSettingTileLabelSingleLine) != 0;
    s.shadow = GetGroupSetting(folderPath, kSettingTileShadow) != 0;
    s.hoverGlow = GetGroupSetting(folderPath, kSettingTileHoverGlow) != 0;
    s.locked = GetGroupSetting(folderPath, kSettingLockTile) != 0;
    s.snapToGrid = GetGroupSetting(folderPath, kSettingSnapToGrid) != 0;
    s.edgeSnap = GetGroupSetting(folderPath, kSettingEdgeSnap) != 0;
    s.smartAlign = GetGroupSetting(folderPath, kSettingSmartAlign) != 0;
    s.raiseOnUse = GetGroupSetting(folderPath, kSettingRaiseOnUse) != 0;
    s.iconScale = std::clamp(GetGroupSetting(folderPath, kSettingTileIconScale), 0, 2);
    s.labelColor = ResolveTint(GetGroupSetting(folderPath, kSettingTileLabelColor));
    s.customIconPath = ReadGroupValue(folderPath, L"TileIconPath");
    return s;
}

class TileDropTarget;

struct GroupTile {
    HWND hwnd = nullptr;
    std::wstring folderPath;  // The group's folder (in the groups folder).
    std::wstring title;       // What's written under the tile.
    int preset = 2;           // 0 = small, 1 = medium, 2 = large.
    int shape = kTileShapeSquare;   // Square, horizontal or vertical rectangle.
    int ratio = kTileRatioDefault;  // Proportions of a rectangular tile.
    int fill = kTileFillDefault;    // Background density.
    int style = kTileStyleGlass;    // Background style.
    int corners = kTileCornerDefault;  // Corner roundness preset.
    int iconDensity = 0;      // 0 = standard icon grid, 1 = denser.
    bool showLabel = true;    // Draw the group's name under the tile.
    int countMode = kTileCountOff;  // 0 = off, 1 = badge, 2 = in the label.
    int labelSize = 1;        // 0 = small, 1 = normal, 2 = large label text.
    bool labelSingleLine = false;  // Keep the label on one line.
    bool shadow = false;      // Draw a soft shadow under the tile.
    bool hoverGlow = false;   // Accent highlight around the tile under the mouse.
    bool locked = false;      // Don't let the tile be dragged around.
    bool snapToGrid = false;  // Snap to the desktop icon grid after a drag.
    bool edgeSnap = false;    // Snap to the screen edges after a drag.
    bool smartAlign = false;  // Magnet to other tiles while dragging.
    bool raiseOnUse = false;  // Bring the tile above others when clicked/dragged.
    int iconScale = 1;        // 0 = small tile icons, 1 = normal, 2 = large.
    int labelColor = -1;      // Label colour, or -1 for the default white.
    std::wstring customIconPath;  // Picture shown instead of the app icons.
    bool keyboardFocused = false; // Selected with the keyboard from the desktop.
    int dpi = 96;
    int tileW = 48, tileH = 48;  // The tile picture's size in pixels.
    int width = 0, height = 0;
    HFONT labelFont = nullptr;
    RECT rect = {};           // Screen coordinates of the whole tile window.
    std::wstring layoutKey;   // Display layout TilePos/layout positions belong to.

    // Mouse state.
    bool trackingMouse = false;
    bool pressed = false;
    bool dragging = false;
    bool suppressClick = false;
    bool hoverBlocked = false;  // Opened by hovering: wait until the mouse
                                // leaves before opening again.
    bool hovered = false;       // The mouse is over the tile (for the highlight).
    POINT pressCursor = {};     // Cursor (screen) when the button went down.
    POINT grabOffset = {};      // Cursor minus the window's corner.

    // Cached tile picture (shadow, icon, badge, label) without the hover
    // highlight. Rebuilt only when the group's apps or tile settings change,
    // so hovering and dragging don't read the folder and reload every icon.
    int tint = 0;
    bool baseValid = false;
    std::vector<Pixel> basePixels;
    std::vector<GroupEntry> cachedApps;

    TileDropTarget* dropTarget = nullptr;  // Registered with OLE; released with the tile.
};

std::vector<GroupTile*> g_tiles;  // Desktop thread only.
std::wstring g_tileClassName;

// Keyboard navigation of the tiles from the desktop (Tab enters it, arrows
// and Tab move between tiles, Enter opens, Shift+F10 opens the menu, Esc
// leaves). Only one tile is highlighted at a time.
GroupTile* g_keyboardTile = nullptr;
std::wstring g_tileTypeSearch;
ULONGLONG g_tileTypeSearchTime = 0;
void ExitTileKeyboardMode();

constexpr UINT_PTR kTileHoverTimer = 1;

GroupTile* TileFromWindow(HWND window) {
    return (GroupTile*)GetWindowLongPtrW(window, GWLP_USERDATA);
}

// The tile picture's size for a size preset, shape and proportions at `dpi`.
// The short side comes from kTileSizes; a rectangle's long side is the
// chosen proportion of that (4:3, 3:2, 2:1 or 16:9).
void TilePixelSize(int preset, int shape, int ratio, int dpi, int* tileW, int* tileH) {
    int side = MulDiv(kTileSizes[std::clamp(preset, 0, 2)], dpi, 96);
    int r = std::clamp(ratio, 0, kTileRatioCount - 1);
    int longSide = MulDiv(side, kTileRatioWidth[r], kTileRatioHeight[r]);
    if (shape == kTileShapeHorizontal) {
        *tileW = longSide;
        *tileH = side;
    } else if (shape == kTileShapeVertical) {
        *tileW = side;
        *tileH = longSide;
    } else {
        *tileW = side;
        *tileH = side;
    }
}

// The window's size: the tile picture on top, and room for the name
// underneath (two lines, or one when asked) - the whole of this is the
// tile's working area. With the label hidden, the window stops just below
// the picture.
bool TileWindowSize(HFONT font, int tileW, int tileH, bool showLabel, bool singleLine,
                    int dpi, int* width, int* height) {
    int gap = MulDiv(4, dpi, 96);
    *width = tileW + MulDiv(24, dpi, 96);
    if (!showLabel) {
        *height = tileH + gap;
        return true;
    }
    HDC dc = GetDC(nullptr);
    HGDIOBJ previous = SelectObject(dc, font);
    TEXTMETRICW metrics = {};
    bool ok = GetTextMetricsW(dc, &metrics) != 0;
    SelectObject(dc, previous);
    ReleaseDC(nullptr, dc);
    if (!ok) {
        return false;
    }
    int lines = singleLine ? 1 : 2;
    *height = tileH + gap + metrics.tmHeight * lines + MulDiv(2, dpi, 96);
    return true;
}

// The label's font at `dpi`; `sizeLevel` is 0 = small (85%), 1 = normal,
// 2 = large (125%).
HFONT CreateTileLabelFont(int dpi, int sizeLevel) {
    NONCLIENTMETRICSW metrics = {};
    metrics.cbSize = sizeof(metrics);
    if (!SystemParametersInfoForDpi(SPI_GETNONCLIENTMETRICS, sizeof(metrics), &metrics, 0,
                                    dpi)) {
        metrics.lfMessageFont.lfHeight = -MulDiv(12, dpi, 96);
        wcscpy_s(metrics.lfMessageFont.lfFaceName, L"Segoe UI");
    }
    LOGFONTW label = metrics.lfMessageFont;
    float scale = sizeLevel == 0 ? 0.85f : (sizeLevel == 2 ? 1.25f : 1.0f);
    label.lfHeight = (LONG)std::lround(label.lfHeight * scale);
    if (label.lfHeight == 0) {
        label.lfHeight = -MulDiv(12, dpi, 96);
    }
    label.lfQuality = ANTIALIASED_QUALITY;
    return CreateFontIndirectW(&label);
}

// Works out the tile's picture size and the window's size (tile + name below
// it) for a tile's settings at `dpi`. Used both when creating a tile and when
// saving where a new group should first appear.
bool ComputeTileMetrics(const TileSettings& s, int dpi, int* tileW, int* tileH, int* width,
                        int* height) {
    TilePixelSize(s.preset, s.shape, s.ratio, dpi, tileW, tileH);
    HFONT font = CreateTileLabelFont(dpi, s.labelSize);
    if (!font) {
        return false;
    }
    bool ok = TileWindowSize(font, *tileW, *tileH, s.showLabel, s.labelSingleLine, dpi,
                             width, height);
    DeleteObject(font);
    return ok;
}

bool ReadTilePosition(const std::wstring& folderPath, POINT* point) {
    std::wstring text = ReadGroupValue(folderPath, L"TilePos");
    if (text.empty()) {
        return false;
    }
    WCHAR* end = nullptr;
    long x = wcstol(text.c_str(), &end, 10);
    if (!end || *end != L',') {
        return false;
    }
    long y = wcstol(end + 1, &end, 10);
    if (!end || *end != L'\0') {
        return false;
    }
    point->x = (LONG)x;
    point->y = (LONG)y;
    return true;
}

// The centre of a tile's picture, worked out from its saved TilePos and the
// group's tile settings. Used when a group is dissolved so its last app can
// go back where the tile was. False if there's no saved position.
bool ReadTileCenter(const std::wstring& folderPath, POINT* center) {
    POINT pos;
    if (!ReadTilePosition(folderPath, &pos)) {
        return false;
    }
    TileSettings s = ReadTileSettings(folderPath);
    POINT probe = {pos.x + 24, pos.y + 24};
    UINT dpi = 96, dpiY = 96;
    GetDpiForMonitor(MonitorFromPoint(probe, MONITOR_DEFAULTTONEAREST),
                     MDT_EFFECTIVE_DPI, &dpi, &dpiY);
    int tileW = 0, tileH = 0, width = 0, height = 0;
    if (!ComputeTileMetrics(s, (int)dpi, &tileW, &tileH, &width, &height)) {
        return false;
    }
    center->x = pos.x + width / 2;
    center->y = pos.y + tileH / 2;
    return true;
}

// Keeps a tile's whole working area on the monitor it's on.
void ClampTilePosition(const RECT& rect, int* x, int* y) {
    POINT center = {(rect.left + rect.right) / 2, (rect.top + rect.bottom) / 2};
    HMONITOR monitor = MonitorFromPoint(center, MONITOR_DEFAULTTONEAREST);
    MONITORINFO info = {};
    info.cbSize = sizeof(info);
    if (!GetMonitorInfoW(monitor, &info)) {
        return;
    }
    int width = rect.right - rect.left, height = rect.bottom - rect.top;
    *x = std::clamp(*x, (int)info.rcWork.left,
                    std::max((int)info.rcWork.left, (int)info.rcWork.right - width));
    *y = std::clamp(*y, (int)info.rcWork.top,
                    std::max((int)info.rcWork.top, (int)info.rcWork.bottom - height));
}

// Snaps a tile after it's dropped, according to the "Snap to desktop grid"
// and "Snap to screen edges" settings. The grid cell size comes from the
// desktop's own icon list (LVM_GETITEMSPACING), so tiles line up with the
// normal desktop icons.
void SnapTilePosition(GroupTile* tile, int* x, int* y) {
    if (tile->snapToGrid) {
        int cellW = MulDiv(76, tile->dpi, 96);
        int cellH = MulDiv(100, tile->dpi, 96);
        HWND list = g_desktopList;
        POINT origin = {0, 0};
        if (list && IsWindow(list)) {
            DWORD spacing =
                (DWORD)(UINT_PTR)SendMessageW(list, LVM_GETITEMSPACING, FALSE, 0);
            int cx = LOWORD(spacing), cy = HIWORD(spacing);
            if (cx >= 16 && cy >= 16) {
                cellW = cx;
                cellH = cy;
            }
            MapWindowPoints(list, nullptr, &origin, 1);
        }
        // Line the tile picture's centre up with the nearest grid cell's centre.
        double centerX = *x + tile->width / 2.0;
        double centerY = *y + tile->tileH / 2.0;
        auto nearestCell = [](double value, int originValue, int cell) {
            return (int)std::llround((value - originValue - cell / 2.0) / cell);
        };
        int column = nearestCell(centerX, origin.x, cellW);
        int row = nearestCell(centerY, origin.y, cellH);
        *x = origin.x + column * cellW + cellW / 2 - tile->width / 2;
        *y = origin.y + row * cellH + cellH / 2 - tile->tileH / 2;
    }
    if (tile->edgeSnap) {
        // Magnetic screen edges: when let go near a work-area edge, sit flush.
        POINT center = {*x + tile->width / 2, *y + tile->tileH / 2};
        HMONITOR monitor = MonitorFromPoint(center, MONITOR_DEFAULTTONEAREST);
        MONITORINFO info = {};
        info.cbSize = sizeof(info);
        if (GetMonitorInfoW(monitor, &info)) {
            int threshold = MulDiv(28, tile->dpi, 96);
            if (std::abs(*x - (int)info.rcWork.left) <= threshold) {
                *x = info.rcWork.left;
            } else if (std::abs((int)info.rcWork.right - (*x + tile->width)) <= threshold) {
                *x = (int)info.rcWork.right - tile->width;
            }
            if (std::abs(*y - (int)info.rcWork.top) <= threshold) {
                *y = info.rcWork.top;
            } else if (std::abs((int)info.rcWork.bottom - (*y + tile->height)) <= threshold) {
                *y = (int)info.rcWork.bottom - tile->height;
            }
        }
    }
}

// ---- Remembering tile positions per display layout --------------------------
//
// TilePos holds the current position (kept for compatibility and for the
// single-app dissolve fallback). TileLayouts remembers positions for up to 8
// monitor arrangements, keyed by a hash of all monitors' device names, work
// areas and DPIs, so changing resolution, scaling or unplugging a monitor and
// coming back later restores every tile to where it was.

BOOL CALLBACK CollectDisplayLayoutProc(HMONITOR monitor, HDC, LPRECT, LPARAM param) {
    auto* parts = (std::vector<std::wstring>*)param;
    MONITORINFOEXW info = {};
    info.cbSize = sizeof(info);
    if (!GetMonitorInfoW(monitor, &info)) {
        return TRUE;
    }
    UINT dpiX = 96, dpiY = 96;
    GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpiX, &dpiY);
    WCHAR text[256] = L"";
    swprintf_s(text, L"%s:%ld,%ld,%ld,%ld:%ld,%ld,%ld,%ld:%u", info.szDevice,
               info.rcMonitor.left, info.rcMonitor.top, info.rcMonitor.right,
               info.rcMonitor.bottom, info.rcWork.left, info.rcWork.top, info.rcWork.right,
               info.rcWork.bottom, dpiX);
    parts->push_back(text);
    return TRUE;
}

std::wstring CurrentDisplayLayoutKey() {
    std::vector<std::wstring> parts;
    EnumDisplayMonitors(nullptr, nullptr, CollectDisplayLayoutProc, (LPARAM)&parts);
    if (parts.empty()) {
        return L"";
    }
    std::sort(parts.begin(), parts.end());
    ULONGLONG hash = 1469598103934665603ULL;
    for (const std::wstring& part : parts) {
        for (WCHAR ch : part) {
            hash ^= (unsigned)ch;
            hash *= 1099511628211ULL;
        }
        hash ^= 0xFF;
        hash *= 1099511628211ULL;
    }
    WCHAR text[17] = L"";
    swprintf_s(text, L"%016llX", hash);
    return text;
}

bool ParseLayoutPosition(const std::wstring& item, POINT* point) {
    size_t equals = item.find(L'=');
    if (equals == std::wstring::npos) {
        return false;
    }
    std::wstring coords = item.substr(equals + 1);
    WCHAR* end = nullptr;
    long x = wcstol(coords.c_str(), &end, 10);
    if (!end || *end != L',') {
        return false;
    }
    long y = wcstol(end + 1, &end, 10);
    if (!end || *end != L'\0') {
        return false;
    }
    point->x = x;
    point->y = y;
    return true;
}

bool ReadLayoutPosition(const std::wstring& folderPath, const std::wstring& layoutKey,
                        POINT* point) {
    if (layoutKey.empty()) {
        return false;
    }
    std::wstring text = ReadGroupValue(folderPath, L"TileLayouts");
    for (size_t start = 0; start < text.size();) {
        size_t end = text.find(L';', start);
        if (end == std::wstring::npos) {
            end = text.size();
        }
        std::wstring item = text.substr(start, end - start);
        size_t equals = item.find(L'=');
        if (equals != std::wstring::npos &&
            _wcsicmp(item.substr(0, equals).c_str(), layoutKey.c_str()) == 0 &&
            ParseLayoutPosition(item, point)) {
            return true;
        }
        start = end + 1;
    }
    return false;
}

void WriteTileLayoutPosition(const std::wstring& folderPath, const std::wstring& layoutKey,
                             int x, int y) {
    if (layoutKey.empty()) {
        return;
    }
    std::wstring text = ReadGroupValue(folderPath, L"TileLayouts");
    std::vector<std::wstring> entries;
    for (size_t start = 0; start < text.size();) {
        size_t end = text.find(L';', start);
        if (end == std::wstring::npos) {
            end = text.size();
        }
        std::wstring item = text.substr(start, end - start);
        size_t equals = item.find(L'=');
        if (equals != std::wstring::npos &&
            _wcsicmp(item.substr(0, equals).c_str(), layoutKey.c_str()) != 0) {
            entries.push_back(item);
        }
        start = end + 1;
    }
    const size_t kMaxLayouts = 8;
    if (entries.size() >= kMaxLayouts) {
        entries.erase(entries.begin(), entries.begin() + (entries.size() - kMaxLayouts + 1));
    }
    entries.push_back(layoutKey + L"=" + std::to_wstring(x) + L"," + std::to_wstring(y));
    std::wstring result;
    for (const std::wstring& entry : entries) {
        if (!result.empty()) {
            result += L';';
        }
        result += entry;
    }
    WriteGroupValue(folderPath, L"TileLayouts", result.c_str());
}

void SaveTilePosition(GroupTile* tile, int screenX, int screenY) {
    tile->rect = {screenX, screenY, screenX + tile->width, screenY + tile->height};
    std::wstring pos = std::to_wstring(screenX) + L"," + std::to_wstring(screenY);
    WriteGroupValue(tile->folderPath, L"TilePos", pos.c_str());
    std::wstring layoutKey = CurrentDisplayLayoutKey();
    if (!layoutKey.empty()) {
        tile->layoutKey = layoutKey;
        WriteTileLayoutPosition(tile->folderPath, layoutKey, screenX, screenY);
    }
}

// ---- Alignment guides and smart alignment while dragging --------------------

std::wstring g_guideClassName;
HWND g_guideWindows[2] = {nullptr, nullptr};  // 0 = vertical strip, 1 = horizontal strip.

struct GuideWindowState {
    bool visible = false;
    bool vertical = false;
    int vx = 0, vTop = 0, vBottom = 0;
    bool horizontal = false;
    int hy = 0, hLeft = 0, hRight = 0;
};
GuideWindowState g_guides;

// The Windows accent colour, taken from DWM once; for the hover highlight
// and the alignment guides.
COLORREF TileAccentColor() {
    return SystemAccentColor();
}

LRESULT CALLBACK GuideWindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_NCDESTROY) {
        for (HWND& guide : g_guideWindows) {
            if (guide == window) {
                guide = nullptr;
            }
        }
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

bool RegisterGuideClass() {
    WNDCLASSEXW windowClass = {};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = GuideWindowProc;
    windowClass.hInstance = g_module;
    windowClass.lpszClassName = g_guideClassName.c_str();
    return RegisterClassExW(&windowClass) != 0;
}

void HideGuideWindow() {
    for (HWND guide : g_guideWindows) {
        if (guide && IsWindow(guide)) {
            ShowWindow(guide, SW_HIDE);
        }
    }
    g_guides = {};
}

void DestroyGuideWindow() {
    for (HWND& guide : g_guideWindows) {
        if (guide && IsWindow(guide)) {
            DestroyWindow(guide);
        }
        guide = nullptr;
    }
    g_guides = {};
}

// Draws one thin accent strip (the vertical or horizontal guide line) into a
// small layered window. Two strips instead of one bounding box means even
// very large multi-monitor layouts need only a few kilobytes of bitmap.
bool UpdateGuideStrip(int which, bool shown, int left, int top, int width, int height,
                      COLORREF accent) {
    if (!shown) {
        if (g_guideWindows[which] && IsWindow(g_guideWindows[which])) {
            ShowWindow(g_guideWindows[which], SW_HIDE);
        }
        return true;
    }
    if (width <= 0 || height <= 0 || width > 32767 || height > 32767) {
        return false;
    }
    if (!g_guideWindows[which] && !g_guideClassName.empty()) {
        g_guideWindows[which] = CreateWindowExW(
            WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE |
                WS_EX_TOPMOST,
            g_guideClassName.c_str(), L"", WS_POPUP, left, top, width, height,
            nullptr, nullptr, g_module, nullptr);
    }
    HWND window = g_guideWindows[which];
    if (!window || !IsWindow(window)) {
        return false;
    }

    BITMAPINFO info = {};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    HDC screenDc = GetDC(nullptr);
    HDC memoryDc = CreateCompatibleDC(screenDc);
    void* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(screenDc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    bool ok = false;
    if (bitmap && bits) {
        memset(bits, 0, (size_t)width * height * 4);
        Pixel* pixels = (Pixel*)bits;
        BYTE alpha = 235;
        Pixel line = {(BYTE)(GetBValue(accent) * alpha / 255),
                      (BYTE)(GetGValue(accent) * alpha / 255),
                      (BYTE)(GetRValue(accent) * alpha / 255), alpha};
        const int thickness = 2;
        const int pad = 3;
        if (which == 0) {
            for (int y = 0; y < height; y++) {
                for (int x = pad; x < pad + thickness && x < width; x++) {
                    pixels[(size_t)y * width + x] = line;
                }
            }
        } else {
            for (int y = pad; y < pad + thickness && y < height; y++) {
                for (int x = 0; x < width; x++) {
                    pixels[(size_t)y * width + x] = line;
                }
            }
        }
        HGDIOBJ previous = SelectObject(memoryDc, bitmap);
        SIZE size = {width, height};
        POINT source = {0, 0};
        POINT destination = {left, top};
        BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        ok = UpdateLayeredWindow(window, screenDc, &destination, &size, memoryDc,
                                 &source, 0, &blend, ULW_ALPHA) != FALSE;
        SelectObject(memoryDc, previous);
    }
    if (bitmap) {
        DeleteObject(bitmap);
    }
    DeleteDC(memoryDc);
    ReleaseDC(nullptr, screenDc);
    if (ok) {
        ShowWindow(window, SW_SHOWNOACTIVATE);
    }
    return ok;
}

// Shows (or updates) thin accent lines marking the edges/centres a dragged
// tile lined up with. The windows are click-through and never take focus.
void ShowGuideLines(bool vertical, int vx, int vTop, int vBottom, bool horizontal, int hy,
                    int hLeft, int hRight) {
    if (!vertical && !horizontal) {
        HideGuideWindow();
        return;
    }
    if (g_guides.visible && g_guides.vertical == vertical &&
        g_guides.horizontal == horizontal && g_guides.vx == vx && g_guides.vTop == vTop &&
        g_guides.vBottom == vBottom && g_guides.hy == hy && g_guides.hLeft == hLeft &&
        g_guides.hRight == hRight) {
        return;  // Nothing moved: keep what's already on screen.
    }
    const int thickness = 2;
    const int pad = 3;
    COLORREF accent = TileAccentColor();
    bool ok = true;
    if (vertical) {
        ok = UpdateGuideStrip(0, true, vx - pad, vTop - pad, thickness + pad * 2,
                              (vBottom - vTop + 1) + pad * 2, accent) && ok;
    } else {
        UpdateGuideStrip(0, false, 0, 0, 0, 0, accent);
    }
    if (horizontal) {
        ok = UpdateGuideStrip(1, true, hLeft - pad, hy - pad, (hRight - hLeft + 1) + pad * 2,
                              thickness + pad * 2, accent) && ok;
    } else {
        UpdateGuideStrip(1, false, 0, 0, 0, 0, accent);
    }
    if (!ok) {
        HideGuideWindow();
        return;
    }
    g_guides.visible = true;
    g_guides.vertical = vertical;
    g_guides.vx = vx;
    g_guides.vTop = vTop;
    g_guides.vBottom = vBottom;
    g_guides.horizontal = horizontal;
    g_guides.hy = hy;
    g_guides.hLeft = hLeft;
    g_guides.hRight = hRight;
}

// While dragging a tile with "Align to neighbours" on, magnet its picture to
// other tiles' edges and centres, and show thin guide lines where it lined
// up. Updates `x`/`y` (the window's screen position).
void ApplySmartGuides(GroupTile* tile, int* x, int* y) {
    int margin = (tile->width - tile->tileW) / 2;
    int picLeft = *x + margin, picTop = *y;
    int picRight = picLeft + tile->tileW, picBottom = picTop + tile->tileH;
    int dragX[3] = {picLeft, (picLeft + picRight) / 2, picRight};
    int dragY[3] = {picTop, (picTop + picBottom) / 2, picBottom};
    int threshold = MulDiv(8, tile->dpi, 96);
    int bestDx = 0, bestDy = 0, bestAbsX = threshold + 1, bestAbsY = threshold + 1;
    bool hasX = false, hasY = false;
    int guideX = 0, guideY = 0, partnerTop = 0, partnerBottom = 0, partnerLeft = 0,
        partnerRight = 0;

    for (GroupTile* other : g_tiles) {
        if (!other || other == tile || !other->hwnd || !IsWindow(other->hwnd)) {
            continue;
        }
        int om = (other->width - other->tileW) / 2;
        int oLeft = other->rect.left + om, oTop = other->rect.top;
        int oRight = oLeft + other->tileW, oBottom = oTop + other->tileH;
        int otherX[3] = {oLeft, (oLeft + oRight) / 2, oRight};
        int otherY[3] = {oTop, (oTop + oBottom) / 2, oBottom};
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                int deltaX = otherX[j] - dragX[i];
                if (std::abs(deltaX) <= threshold && std::abs(deltaX) < bestAbsX) {
                    bestAbsX = std::abs(deltaX);
                    bestDx = deltaX;
                    hasX = true;
                    guideX = otherX[j];
                    partnerTop = oTop;
                    partnerBottom = oBottom;
                }
                int deltaY = otherY[j] - dragY[i];
                if (std::abs(deltaY) <= threshold && std::abs(deltaY) < bestAbsY) {
                    bestAbsY = std::abs(deltaY);
                    bestDy = deltaY;
                    hasY = true;
                    guideY = otherY[j];
                    partnerLeft = oLeft;
                    partnerRight = oRight;
                }
            }
        }
    }
    if (!hasX && !hasY) {
        HideGuideWindow();
        return;
    }
    *x += bestDx;
    *y += bestDy;
    int newLeft = picLeft + bestDx, newRight = picRight + bestDx;
    int newTop = picTop + bestDy, newBottom = picBottom + bestDy;
    int vTop = hasX ? std::min(newTop, partnerTop) : 0;
    int vBottom = hasX ? std::max(newBottom, partnerBottom) : 0;
    int hLeft = hasY ? std::min(newLeft, partnerLeft) : 0;
    int hRight = hasY ? std::max(newRight, partnerRight) : 0;
    ShowGuideLines(hasX, guideX, vTop, vBottom, hasY, guideY, hLeft, hRight);
}

// Brings a tile above its neighbours when "Bring to front on click" is on.
void RaiseTileToFront(GroupTile* tile) {
    if (!tile || !tile->raiseOnUse || !tile->hwnd) {
        return;
    }
    for (size_t i = 0; i < g_tiles.size(); i++) {
        if (g_tiles[i] == tile) {
            g_tiles.erase(g_tiles.begin() + i);
            g_tiles.push_back(tile);
            break;
        }
    }
    SetWindowPos(tile->hwnd, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
}

// Where a newly created group should first appear: centred on the desktop
// icon it replaces (or, without one, in the top-left corner), kept on screen.
void SaveNewGroupTilePosition(const std::wstring& folderPath, const RECT& oldIconRect) {
    if (!ReadGroupValue(folderPath, L"TilePos").empty()) {
        return;  // It already remembers where it was.
    }
    TileSettings s = ReadTileSettings(folderPath);
    int tileW = 0, tileH = 0, width = 0, height = 0;
    if (!ComputeTileMetrics(s, 96, &tileW, &tileH, &width, &height)) {
        return;
    }
    bool hasOld = oldIconRect.right > oldIconRect.left && oldIconRect.bottom > oldIconRect.top;
    POINT center = hasOld ? POINT{(oldIconRect.left + oldIconRect.right) / 2,
                                  (oldIconRect.top + oldIconRect.bottom) / 2}
                          : POINT{0, 0};
    HMONITOR monitor = MonitorFromPoint(center, MONITOR_DEFAULTTONEAREST);
    UINT dpi = 96, dpiY = 96;
    GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpi, &dpiY);
    ComputeTileMetrics(s, (int)dpi, &tileW, &tileH, &width, &height);
    int x, y;
    if (hasOld) {
        x = center.x - width / 2;
        y = center.y - tileH / 2;
    } else {
        MONITORINFO info = {};
        info.cbSize = sizeof(info);
        GetMonitorInfoW(monitor, &info);
        x = info.rcWork.left + MulDiv(24, (int)dpi, 96);
        y = info.rcWork.top + MulDiv(92, (int)dpi, 96);
    }
    RECT rect = {x, y, x + width, y + height};
    ClampTilePosition(rect, &x, &y);
    std::wstring pos = std::to_wstring(x) + L"," + std::to_wstring(y);
    WriteGroupValue(folderPath, L"TilePos", pos.c_str());
}

bool SameGroupEntries(const std::vector<GroupEntry>& a, const std::vector<GroupEntry>& b) {
    if (a.size() != b.size()) {
        return false;
    }
    for (size_t i = 0; i < a.size(); i++) {
        if (a[i].path != b[i].path || a[i].name != b[i].name ||
            a[i].isFolder != b[i].isFolder || a[i].size != b[i].size ||
            a[i].iconStamp != b[i].iconStamp) {
            return false;
        }
    }
    return true;
}

// The rounded-rectangle bounds used by the tile picture and its highlight.
void TileShapeBounds(const GroupTile* tile, int iconLeft, float* left, float* top, float* right,
                     float* bottom, float* radius, float* step) {
    float minSide = (float)std::min(tile->tileW, tile->tileH);
    float inset = minSide * 0.03f;
    int cornerIndex = std::clamp(tile->corners, 0, kTileCornerPresets - 1);
    *radius = minSide * kTileCornerFactors[cornerIndex];
    *left = (float)iconLeft + inset;
    *top = inset;
    *right = (float)iconLeft + tile->tileW - inset;
    *bottom = (float)tile->tileH - inset;
    *step = std::max(1.0f, tile->dpi / 96.0f);
}

// Draws the static part of a tile (shadow, icon, app-count badge and optional
// name) into `canvas`, using the apps already listed from the group's folder.
void PaintTileBase(GroupTile* tile, IconCanvas& canvas, const std::vector<GroupEntry>& apps) {
    IconCanvas icon = DrawGroupTileIcon(tile->tileW, tile->tileH, apps, tile->tint, tile->fill,
                                        tile->style, tile->corners, tile->iconDensity,
                                        tile->iconScale, tile->customIconPath);
    int iconLeft = (canvas.Width() - tile->tileW) / 2;
    float left, top, right, bottom, radius, step;
    TileShapeBounds(tile, iconLeft, &left, &top, &right, &bottom, &radius, &step);

    if (tile->shadow) {
        // A soft shadow: a few widening, slightly lowered rounded rectangles
        // under the tile, each fainter than the one above it.
        for (int layer = 3; layer >= 1; layer--) {
            float grow = layer * step * 1.4f;
            float drop = layer * step * 0.9f;
            canvas.FillRoundedRect(left - grow, top - grow + drop, right + grow,
                                   bottom + grow + drop, radius + grow, RGB(0, 0, 0),
                                   0.10f);
        }
    }
    const std::vector<Pixel>& pixels = icon.Pixels();
    for (int y = 0; y < tile->tileH; y++) {
        for (int x = 0; x < tile->tileW; x++) {
            canvas.BlendPixel(iconLeft + x, y, pixels[(size_t)y * tile->tileW + x]);
        }
    }

    std::wstring labelText = tile->title;
    if (tile->countMode == kTileCountInLabel) {
        labelText += L" (" + std::to_wstring(apps.size()) + L")";
    }

    // An app-count badge in the tile's top-right corner, when chosen: a small
    // dark pill with the number of items in the group.
    if (tile->countMode == kTileCountBadge) {
        std::wstring count = std::to_wstring(apps.size());
        int minSidePx = std::min(tile->tileW, tile->tileH);
        int badgeHeight = std::max(MulDiv(15, tile->dpi, 96),
                                   (int)std::lround(minSidePx * 0.20f));
        int fontHeight = std::max(MulDiv(9, tile->dpi, 96),
                                  (int)std::lround(badgeHeight * 0.62f));
        HFONT badgeFont = CreateFontW(
            -fontHeight, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
            DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
        int textWidth = badgeFont ? TextWidth(badgeFont, count) : 0;
        int padX = std::max(MulDiv(5, tile->dpi, 96),
                            (int)std::lround(badgeHeight * 0.38f));
        int badgeWidth = std::max(badgeHeight, textWidth + 2 * padX);
        int margin = std::max(MulDiv(4, tile->dpi, 96),
                              (int)std::lround(minSidePx * 0.055f));
        float badgeRight = (float)(iconLeft + tile->tileW - margin);
        float badgeTop = (float)margin;
        float badgeLeft = badgeRight - badgeWidth;
        float badgeBottom = badgeTop + badgeHeight;
        canvas.FillRoundedRect(badgeLeft, badgeTop, badgeRight, badgeBottom,
                               badgeHeight / 2.0f, RGB(12, 14, 20), 0.82f,
                               RGB(255, 255, 255), 0.22f, 1.0f);
        if (badgeFont) {
            TextMask mask = RenderTextMask(badgeFont, count, badgeWidth, badgeHeight,
                                           DT_CENTER | DT_VCENTER | DT_SINGLELINE |
                                               DT_NOPREFIX);
            canvas.BlendMask(mask, (int)std::lround(badgeLeft),
                             (int)std::lround(badgeTop), RGB(255, 255, 255));
            DeleteObject(badgeFont);
        }
    }

    if (!tile->showLabel) {
        return;
    }
    int gap = MulDiv(4, tile->dpi, 96);
    int labelTop = tile->tileH + gap;
    int labelHeight = canvas.Height() - labelTop;
    UINT labelFormat = DT_CENTER | DT_END_ELLIPSIS | DT_NOPREFIX |
                       (tile->labelSingleLine ? DT_SINGLELINE
                                              : (DT_WORDBREAK | DT_EDITCONTROL));
    TextMask mask = RenderTextMask(tile->labelFont, labelText, canvas.Width(), labelHeight,
                                   labelFormat);
    if (mask.width <= 0 || mask.height <= 0) {
        return;
    }
    // A dark shadow first, so the name stays readable on light wallpapers,
    // then the white letters.
    int shadow = std::max(1, MulDiv(1, tile->dpi, 96));
    for (int y = 0; y < mask.height; y++) {
        for (int x = 0; x < mask.width; x++) {
            BYTE covered = mask.coverage[(size_t)y * mask.width + x];
            if (covered) {
                canvas.BlendColor(x + shadow, labelTop + y + shadow, RGB(0, 0, 0),
                                  covered / 255.0f * 0.75f);
            }
        }
    }
    COLORREF labelColor = tile->labelColor >= 0 ? (COLORREF)tile->labelColor : RGB(255, 255, 255);
    canvas.BlendMask(mask, 0, labelTop, labelColor);
}

// The soft accent halo drawn behind the tile while the mouse is over it or it
// is being dragged.
void PaintTileHalo(GroupTile* tile, IconCanvas& canvas) {
    int iconLeft = (canvas.Width() - tile->tileW) / 2;
    float left, top, right, bottom, radius, step;
    TileShapeBounds(tile, iconLeft, &left, &top, &right, &bottom, &radius, &step);
    COLORREF accent = TileAccentColor();
    for (int layer = 3; layer >= 1; layer--) {
        float grow = layer * step * 1.6f;
        canvas.FillRoundedRect(left - grow, top - grow, right + grow, bottom + grow,
                               radius + grow, 0, 0, accent, 0.34f / layer, grow + 1.0f);
    }
}

// The crisp accent ring hugging the tile's edge, drawn over the cached picture.
void PaintTileRing(GroupTile* tile, IconCanvas& canvas) {
    int iconLeft = (canvas.Width() - tile->tileW) / 2;
    float left, top, right, bottom, radius, step;
    TileShapeBounds(tile, iconLeft, &left, &top, &right, &bottom, &radius, &step);
    canvas.FillRoundedRect(left - 1.0f, top - 1.0f, right + 1.0f, bottom + 1.0f,
                           radius + 1.0f, 0, 0, TileAccentColor(), 0.95f, 2.0f * step);
}

// Puts the tile's picture on its see-through window. The static part is cached
// in the tile; hover/drag redraws only blend the highlight around/over it.
void RenderTile(GroupTile* tile) {
    if (!tile->hwnd || tile->width <= 0 || tile->height <= 0) {
        return;
    }
    size_t pixelCount = (size_t)tile->width * tile->height;
    if (!tile->baseValid || tile->basePixels.size() != pixelCount) {
        std::vector<GroupEntry> apps = ListGroupFiles(tile->folderPath);
        IconCanvas base(tile->width, tile->height);
        PaintTileBase(tile, base, apps);
        tile->basePixels = base.Pixels();
        tile->cachedApps = std::move(apps);
        tile->baseValid = true;
    }

    std::vector<Pixel> pixels;
    bool highlighted =
        (tile->hoverGlow && (tile->hovered || tile->dragging)) || tile->keyboardFocused;
    if (highlighted) {
        IconCanvas canvas(tile->width, tile->height);
        PaintTileHalo(tile, canvas);
        for (int y = 0; y < tile->height; y++) {
            for (int x = 0; x < tile->width; x++) {
                const Pixel& pixel = tile->basePixels[(size_t)y * tile->width + x];
                if (pixel.a) {
                    canvas.BlendPixel(x, y, pixel);
                }
            }
        }
        PaintTileRing(tile, canvas);
        pixels = canvas.Pixels();
    } else {
        pixels = tile->basePixels;
    }

    // Layered windows let the mouse through see-through (alpha 0) pixels.
    // Give the empty pixels the tiniest opacity, so the whole tile window -
    // the tile picture and the label area around it - catches clicks and
    // hovering: that whole area is the group's working area.
    for (Pixel& pixel : pixels) {
        if (pixel.a == 0) {
            pixel = {0, 0, 0, 1};
        }
    }

    BITMAPINFO info = {};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = tile->width;
    info.bmiHeader.biHeight = -tile->height;  // Top row first.
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;

    HDC screenDc = GetDC(nullptr);
    HDC memoryDc = CreateCompatibleDC(screenDc);
    void* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(screenDc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (bitmap && bits) {
        memcpy(bits, pixels.data(), (size_t)tile->width * tile->height * sizeof(Pixel));
        HGDIOBJ previous = SelectObject(memoryDc, bitmap);
        SIZE size = {tile->width, tile->height};
        POINT source = {0, 0};
        BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        if (!UpdateLayeredWindow(tile->hwnd, screenDc, nullptr, &size, memoryDc, &source, 0,
                                 &blend, ULW_ALPHA)) {
            Wh_Log(L"Couldn't show a group tile (error %u)", (unsigned)GetLastError());
        }
        SelectObject(memoryDc, previous);
    }
    if (bitmap) {
        DeleteObject(bitmap);
    }
    DeleteDC(memoryDc);
    ReleaseDC(nullptr, screenDc);
}

// Lets files and shortcuts be dropped onto a group's tile, like onto a
// folder: they're moved into the group's folder.
class TileDropTarget : public IDropTarget {
public:
    explicit TileDropTarget(GroupTile* tile) : m_tile(tile) {}

    // Called when the tile is destroyed, in case OLE still holds a reference.
    void DetachTile() { m_tile = nullptr; }

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** result) override {
        if (riid == IID_IUnknown || riid == IID_IDropTarget) {
            *result = static_cast<IDropTarget*>(this);
            AddRef();
            return S_OK;
        }
        *result = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++m_refCount; }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG count = --m_refCount;
        if (!count) {
            delete this;
        }
        return count;
    }

    HRESULT STDMETHODCALLTYPE DragEnter(IDataObject* data, DWORD keyState, POINTL,
                                        DWORD* effect) override {
        BusyScope busy;
        return SetEffect(data, keyState, effect);
    }
    HRESULT STDMETHODCALLTYPE DragOver(DWORD keyState, POINTL, DWORD* effect) override {
        BusyScope busy;
        return SetEffect(nullptr, keyState, effect);
    }
    HRESULT STDMETHODCALLTYPE DragLeave() override {
        BusyScope busy;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE Drop(IDataObject* data, DWORD keyState, POINTL,
                                   DWORD* effect) override {
        BusyScope busy;
        DWORD incomingEffect = effect ? *effect : DROPEFFECT_NONE;
        *effect = DROPEFFECT_NONE;
        if (!data || !m_tile || m_tile->folderPath.empty() ||
            !IsGroupFolder(m_tile->folderPath)) {
            return S_OK;
        }
        FORMATETC format = {CF_HDROP, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
        STGMEDIUM medium = {};
        if (FAILED(data->GetData(&format, &medium))) {
            return S_OK;
        }
        std::vector<std::wstring> paths;
        HDROP drop = (HDROP)GlobalLock(medium.hGlobal);
        if (drop) {
            UINT count = DragQueryFileW(drop, 0xFFFFFFFF, nullptr, 0);
            for (UINT i = 0; i < count; i++) {
                UINT length = DragQueryFileW(drop, i, nullptr, 0);
                if (length == 0) {
                    continue;
                }
                std::wstring path(length + 1, L'\0');
                DragQueryFileW(drop, i, &path[0], length + 1);
                path.resize(length);
                paths.push_back(path);
            }
            GlobalUnlock(medium.hGlobal);
        }
        ReleaseStgMedium(&medium);
        if (paths.empty()) {
            return S_OK;
        }

        std::wstring folderPath = m_tile->folderPath;
        // Holding Ctrl copies the dropped items instead of moving them, as in
        // Explorer. The effect from DragOver also tells us when the source
        // itself only allows copying.
        bool copy = (keyState & MK_CONTROL) != 0 ||
                    ((incomingEffect & DROPEFFECT_COPY) != 0 &&
                     (incomingEffect & DROPEFFECT_MOVE) == 0);
        ComPtr<IFileOperation> operation;
        ComPtr<IShellItem> destination;
        if (FAILED(CoCreateInstance(CLSID_FileOperation, nullptr, CLSCTX_ALL,
                                    IID_PPV_ARGS(&operation))) ||
            FAILED(SHCreateItemFromParsingName(folderPath.c_str(), nullptr,
                                               IID_PPV_ARGS(&destination)))) {
            return S_OK;
        }
        operation->SetOperationFlags(FOF_ALLOWUNDO | FOF_NOCONFIRMMKDIR);
        for (const std::wstring& path : paths) {
            ComPtr<IShellItem> source;
            if (SUCCEEDED(SHCreateItemFromParsingName(path.c_str(), nullptr,
                                                      IID_PPV_ARGS(&source)))) {
                if (copy) {
                    operation->CopyItem(source.Get(), destination.Get(), nullptr, nullptr);
                } else {
                    operation->MoveItem(source.Get(), destination.Get(), nullptr, nullptr);
                }
            }
        }
        HRESULT result = operation->PerformOperations();
        BOOL aborted = FALSE;
        operation->GetAnyOperationsAborted(&aborted);
        if (SUCCEEDED(result) && !aborted) {
            SHChangeNotify(0, SHCNF_FLUSHNOWAIT, nullptr, nullptr);
            *effect = copy ? DROPEFFECT_COPY : DROPEFFECT_MOVE;
            RequestGroupCheck(folderPath);
            RequestTilesSync();
        }
        return S_OK;
    }

private:
    ~TileDropTarget() = default;

    HRESULT SetEffect(IDataObject* data, DWORD keyState, DWORD* effect) {
        if (!effect) {
            return S_OK;
        }
        bool ok = m_tile && !m_tile->folderPath.empty();
        if (ok && data) {
            FORMATETC format = {CF_HDROP, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
            ok = data->QueryGetData(&format) == S_OK;
        }
        if (!ok) {
            *effect = DROPEFFECT_NONE;
            return S_OK;
        }
        DWORD allowed = *effect;
        bool ctrl = (keyState & MK_CONTROL) != 0 || (GetKeyState(VK_CONTROL) & 0x8000) != 0;
        if (ctrl && (allowed & DROPEFFECT_COPY)) {
            *effect = DROPEFFECT_COPY;
        } else if (!ctrl && (allowed & DROPEFFECT_MOVE)) {
            *effect = DROPEFFECT_MOVE;
        } else if (allowed & DROPEFFECT_COPY) {
            *effect = DROPEFFECT_COPY;
        } else if (allowed & DROPEFFECT_MOVE) {
            *effect = DROPEFFECT_MOVE;
        } else {
            *effect = DROPEFFECT_NONE;
        }
        return S_OK;
    }

    GroupTile* m_tile;
    ULONG m_refCount = 1;
};

// Custom right-click menu for a tile. It replaces the shell's folder menu so
// "Delete" cannot silently wipe a group (it asks first), and adds a safe way
// to dissolve the group back to the Desktop and to arrange all tiles.
enum TileMenuCommand : UINT {
    kTileMenuNone = 0,
    kTileMenuOpen = 1,
    kTileMenuRename = 2,
    kTileMenuOpenFolder = 3,
    kTileMenuDissolve = 4,
    kTileMenuArrangeRow = 5,
    kTileMenuArrangeGrid = 6,
    kTileMenuDelete = 7,
    kTileMenuDuplicate = 8,
    kTileMenuSearch = 9,
    kTileMenuCustomIcon = 10,
    kTileMenuClearIcon = 11,
    kTileMenuExport = 12,
    kTileMenuImport = 13,
    kTileMenuAddFiles = 14,
    kTileMenuBackup = 15,
};

constexpr UINT kMsgTileMenuCommand = WM_APP + 20;  // wParam = tile menu command.

// Copies a folder tree with Explorer's own file engine (used for duplicating a
// group and for backups). `to` is the new folder's full path.
bool CopyFolderTree(HWND owner, const std::wstring& from, const std::wstring& to) {
    std::vector<WCHAR> fromBuffer(from.begin(), from.end());
    fromBuffer.push_back(L'\0');
    fromBuffer.push_back(L'\0');
    std::vector<WCHAR> toBuffer(to.begin(), to.end());
    toBuffer.push_back(L'\0');
    toBuffer.push_back(L'\0');
    SHFILEOPSTRUCTW operation = {};
    operation.hwnd = owner;
    operation.wFunc = FO_COPY;
    operation.pFrom = fromBuffer.data();
    operation.pTo = toBuffer.data();
    operation.fFlags = FOF_NOCONFIRMATION | FOF_NOCONFIRMMKDIR | FOF_NOERRORUI | FOF_SILENT;
    return SHFileOperationW(&operation) == 0 && !operation.fAnyOperationsAborted;
}

// Removes a folder this mod has just created itself (a partial copy after a
// failed duplicate); it goes to the Recycle Bin, never permanently deleted.
void DeleteFolderTreeQuietly(const std::wstring& path) {
    if (GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES) {
        return;
    }
    std::vector<WCHAR> buffer(path.begin(), path.end());
    buffer.push_back(L'\0');
    buffer.push_back(L'\0');
    SHFILEOPSTRUCTW operation = {};
    operation.wFunc = FO_DELETE;
    operation.pFrom = buffer.data();
    operation.fFlags = FOF_ALLOWUNDO | FOF_NOCONFIRMATION | FOF_NOERRORUI | FOF_SILENT;
    SHFileOperationW(&operation);
}

// Creates a copy of a group: the folder (shortcuts and files), its settings,
// app order, custom icon and tile position, slightly offset from the original.
void DuplicateGroup(HWND owner, GroupTile* tile) {
    if (!tile || tile->folderPath.empty() || !IsGroupFolder(tile->folderPath)) {
        return;
    }
    // Copy everything we need before the file operation, which runs its own
    // message loop: the tile may be renamed or removed while it runs.
    std::wstring sourcePath = tile->folderPath;
    std::wstring baseName = tile->title + Tr(Text::CopySuffix);
    int dpi = tile->dpi;
    RECT tileRect = tile->rect;
    int tileWidth = tile->width, tileHeight = tile->height;
    std::wstring groupsRoot = GetGroupsRootPath();
    if (groupsRoot.empty()) {
        return;
    }
    std::wstring newPath;
    for (int number = 1; number < 100; number++) {
        std::wstring name = baseName;
        if (number > 1) {
            name += L" (" + std::to_wstring(number) + L")";
        }
        std::wstring candidate = groupsRoot + L"\\" + name;
        if (GetFileAttributesW(candidate.c_str()) != INVALID_FILE_ATTRIBUTES) {
            continue;
        }
        if (CopyFolderTree(owner, sourcePath, candidate) &&
            GetFileAttributesW(candidate.c_str()) != INVALID_FILE_ATTRIBUTES) {
            newPath = candidate;
            break;
        }
        DeleteFolderTreeQuietly(candidate);
        break;  // Not a name clash: retrying other names wouldn't help.
    }
    if (newPath.empty()) {
        Wh_Log(L"Couldn't duplicate \"%s\"", sourcePath.c_str());
        return;
    }

    std::wstring oldId = GroupIdOf(sourcePath);
    std::wstring newId = GroupIdOf(newPath);
    // If the data lives in Windhawk's storage, copy the original's stored
    // values; in folder mode they came along with desktop.ini.
    CopyStoredGroupData(oldId, newId);
    MarkAsGroup(newPath);

    int offset = MulDiv(24, dpi, 96);
    int x = tileRect.left + offset, y = tileRect.top + offset;
    RECT rect = {x, y, x + tileWidth, y + tileHeight};
    ClampTilePosition(rect, &x, &y);
    WriteGroupValue(newPath, L"TileLayouts", nullptr);  // Start with one fresh position.
    std::wstring position = std::to_wstring(x) + L"," + std::to_wstring(y);
    WriteGroupValue(newPath, L"TilePos", position.c_str());

    std::vector<GroupEntry> apps = ListGroupFiles(newPath);
    RefreshGroupIcon(newPath, apps);
    MarkAsGroup(newPath);
    SHChangeNotify(SHCNE_UPDATEITEM, SHCNF_PATHW | SHCNF_FLUSHNOWAIT, newPath.c_str(), nullptr);
    RequestGroupCheck(newPath);
    RequestTilesSync();
    Wh_Log(L"Duplicated \"%s\" as \"%s\"", sourcePath.c_str(), newPath.c_str());
}

// Asks for a picture file to use as a tile's icon.
bool PickCustomIconFile(HWND owner, std::wstring* pathOut) {
    WCHAR file[MAX_PATH] = L"";
    std::wstring filter;
    filter += Tr(Text::FileFilterImages);
    filter.push_back(L'\0');
    filter += L"*.png;*.jpg;*.jpeg;*.bmp;*.gif;*.ico";
    filter.push_back(L'\0');
    filter += Tr(Text::FileFilterAll);
    filter.push_back(L'\0');
    filter += L"*.*";
    filter.push_back(L'\0');
    filter.push_back(L'\0');
    OPENFILENAMEW dialog = {};
    dialog.lStructSize = sizeof(dialog);
    dialog.hwndOwner = owner;
    dialog.lpstrFilter = filter.c_str();
    dialog.lpstrFile = file;
    dialog.nMaxFile = ARRAYSIZE(file);
    dialog.lpstrTitle = Tr(Text::TileMenuCustomIcon);
    dialog.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR | OFN_HIDEREADONLY;
    if (!GetOpenFileNameW(&dialog)) {
        return false;
    }
    *pathOut = file;
    return true;
}

// --- Backups: export and import groups and settings ---------------------------

const WCHAR kBackupIniName[] = L"DesktopAppGroupsPlus-Backup.ini";
const WCHAR kBackupGroupsFolder[] = L"Groups";

bool PickFolderDialog(HWND owner, const std::wstring& title, std::wstring* folderOut) {
    ComPtr<IFileOpenDialog> dialog;
    if (FAILED(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_ALL,
                                IID_PPV_ARGS(&dialog)))) {
        return false;
    }
    DWORD options = 0;
    if (SUCCEEDED(dialog->GetOptions(&options))) {
        dialog->SetOptions(options | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM | FOS_PATHMUSTEXIST);
    }
    dialog->SetTitle(title.c_str());
    if (FAILED(dialog->Show(owner))) {
        return false;
    }
    ComPtr<IShellItem> result;
    PWSTR path = nullptr;
    if (FAILED(dialog->GetResult(&result)) ||
        FAILED(result->GetDisplayName(SIGDN_FILESYSPATH, &path))) {
        return false;
    }
    *folderOut = path;
    CoTaskMemFree(path);
    return true;
}

void WriteBackupIniValue(const std::wstring& file, PCWSTR section, PCWSTR key,
                         const std::wstring& value) {
    WritePrivateProfileStringW(section, key, value.c_str(), file.c_str());
}

std::wstring ReadBackupIniValue(const std::wstring& file, PCWSTR section, PCWSTR key) {
    std::vector<WCHAR> buffer(32768, L'\0');
    GetPrivateProfileStringW(section, key, L"", buffer.data(), (DWORD)buffer.size(), file.c_str());
    return buffer.data();
}

// Writes an empty UTF-16 INI file, so the profile functions keep non-ASCII
// group names and paths (they would otherwise create an ANSI file).
void CreateUnicodeBackupIni(const std::wstring& file) {
    HANDLE handle = CreateFileW(file.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                                FILE_ATTRIBUTE_NORMAL, nullptr);
    if (handle != INVALID_HANDLE_VALUE) {
        WORD bom = 0xFEFF;
        DWORD written = 0;
        WriteFile(handle, &bom, sizeof(bom), &written, nullptr);
        CloseHandle(handle);
    }
}

// True when `path` is `root` itself or lies inside it (case-insensitive, after
// resolving relative parts).
bool IsSameOrInsidePath(const std::wstring& path, const std::wstring& root) {
    if (path.empty() || root.empty()) {
        return false;
    }
    WCHAR fullA[MAX_PATH * 4], fullB[MAX_PATH * 4];
    DWORD lenA = GetFullPathNameW(path.c_str(), ARRAYSIZE(fullA), fullA, nullptr);
    DWORD lenB = GetFullPathNameW(root.c_str(), ARRAYSIZE(fullB), fullB, nullptr);
    if (lenA == 0 || lenA >= ARRAYSIZE(fullA) || lenB == 0 || lenB >= ARRAYSIZE(fullB)) {
        return true;  // Be conservative if a path can't be resolved.
    }
    std::wstring a(fullA), b(fullB);
    while (a.size() > 3 && (a.back() == L'\\' || a.back() == L'/')) a.pop_back();
    while (b.size() > 3 && (b.back() == L'\\' || b.back() == L'/')) b.pop_back();
    if (a.size() < b.size() || _wcsnicmp(a.c_str(), b.c_str(), b.size()) != 0) {
        return false;
    }
    return a.size() == b.size() || a[b.size()] == L'\\' || a[b.size()] == L'/';
}

bool ParseBackupInt(const std::wstring& text, int* out) {
    if (text.empty() || text.find(L'*') != std::wstring::npos) {
        return false;
    }
    WCHAR* end = nullptr;
    long value = wcstol(text.c_str(), &end, 10);
    if (!end || *end != L'\0' || value < INT_MIN || value > INT_MAX) {
        return false;
    }
    *out = (int)value;
    return true;
}

bool ParseTilePosText(const std::wstring& text, long* x, long* y) {
    if (text.find(L'*') != std::wstring::npos) {
        return false;
    }
    WCHAR* end = nullptr;
    long px = wcstol(text.c_str(), &end, 10);
    if (!end || *end != L',') {
        return false;
    }
    long py = wcstol(end + 1, &end, 10);
    if (!end || *end != L'\0') {
        return false;
    }
    *x = px;
    *y = py;
    return true;
}

bool IsValidTileLayoutsText(const std::wstring& text) {
    if (text.find(L'*') != std::wstring::npos) {
        return false;
    }
    size_t start = 0;
    while (start < text.size()) {
        size_t end = text.find(L';', start);
        if (end == std::wstring::npos) {
            end = text.size();
        }
        std::wstring item = text.substr(start, end - start);
        if (!item.empty()) {
            size_t equals = item.find(L'=');
            if (equals == std::wstring::npos || equals == 0) {
                return false;
            }
            for (size_t i = 0; i < equals; i++) {
                if (!iswxdigit(item[i])) {
                    return false;
                }
            }
            long x, y;
            if (!ParseTilePosText(item.substr(equals + 1), &x, &y)) {
                return false;
            }
        }
        start = end + 1;
    }
    return true;
}

// Backup INI section names are encoded so a group name containing '[' or ']'
// can't end the section header early (Windows truncates a section name at the
// first ']'). Existing plain names decode unchanged.
std::wstring EncodeBackupSectionName(const std::wstring& name) {
    std::wstring encoded = L"Group:";
    for (WCHAR ch : name) {
        if (ch == L'%') {
            encoded += L"%25";
        } else if (ch == L'[') {
            encoded += L"%5B";
        } else if (ch == L']') {
            encoded += L"%5D";
        } else {
            encoded += ch;
        }
    }
    return encoded;
}

std::wstring DecodeBackupGroupName(const std::wstring& encoded) {
    auto hex = [](WCHAR ch) -> int {
        if (ch >= L'0' && ch <= L'9') {
            return ch - L'0';
        }
        if (ch >= L'a' && ch <= L'f') {
            return ch - L'a' + 10;
        }
        if (ch >= L'A' && ch <= L'F') {
            return ch - L'A' + 10;
        }
        return -1;
    };
    std::wstring name;
    for (size_t i = 0; i < encoded.size();) {
        if (encoded[i] == L'%' && i + 2 < encoded.size()) {
            int hi = hex(encoded[i + 1]);
            int lo = hex(encoded[i + 2]);
            if (hi >= 0 && lo >= 0) {
                name += (WCHAR)((hi << 4) | lo);
                i += 3;
                continue;
            }
        }
        name += encoded[i++];
    }
    return name;
}

bool IsSafeBackupGroupName(const std::wstring& name) {
    if (name.empty() || name == L"." || name == L"..") {
        return false;
    }
    if (name.find_first_of(L"\\/:*?\"<>|") != std::wstring::npos ||
        name.find(L"..") != std::wstring::npos) {
        return false;
    }
    if (name.front() == L' ' || name.back() == L' ' || name.back() == L'.') {
        return false;
    }
    for (WCHAR ch : name) {
        if (ch < L' ') {
            return false;
        }
    }
    return true;
}

bool IsValidBackupStringValue(PCWSTR key, const std::wstring& value) {
    if (value.find(L'*') != std::wstring::npos) {
        return false;
    }
    if (_wcsicmp(key, L"TilePos") == 0) {
        long x, y;
        return ParseTilePosText(value, &x, &y);
    }
    if (_wcsicmp(key, L"TileLayouts") == 0) {
        return IsValidTileLayoutsText(value);
    }
    return true;  // TileIconPath, Order: only the packing character is unsafe.
}

constexpr PCWSTR kExportBackupPrefix = L"DesktopAppGroupsPlus-Backup-";
// Quick backups use their own prefix so pruning them never touches manual
// exports that happen to be saved into the same folder.
constexpr PCWSTR kQuickBackupPrefix = L"DesktopAppGroupsPlus-QuickBackup-";

// Creates a new timestamped backup folder inside `parent` and copies all groups
// and settings into it. Sets `destinationOut` to the new folder (empty if it
// couldn't be created) and returns whether everything was copied.
bool CreateBackupInParent(HWND owner, const std::wstring& parent, PCWSTR namePrefix,
                          std::wstring* destinationOut) {
    destinationOut->clear();
    SYSTEMTIME now = {};
    GetLocalTime(&now);
    WCHAR stamp[32];
    swprintf_s(stamp, L"%04u%02u%02u-%02u%02u%02u", now.wYear, now.wMonth, now.wDay,
               now.wHour, now.wMinute, now.wSecond);
    std::wstring destination;
    for (int attempt = 1; attempt < 100; attempt++) {
        std::wstring name = std::wstring(namePrefix) + stamp;
        if (attempt > 1) {
            name += L"-" + std::to_wstring(attempt);
        }
        std::wstring candidate = parent + L"\\" + name;
        if (CreateDirectoryW(candidate.c_str(), nullptr)) {
            destination = candidate;
            break;
        }
        if (GetLastError() != ERROR_ALREADY_EXISTS) {
            break;
        }
    }
    if (destination.empty()) {
        return false;
    }
    *destinationOut = destination;

    bool allOk = true;
    std::wstring backupGroups = destination + L"\\" + kBackupGroupsFolder;
    if (!CreateDirectoryW(backupGroups.c_str(), nullptr)) {
        allOk = false;
    }
    std::wstring iniPath = destination + L"\\" + kBackupIniName;
    CreateUnicodeBackupIni(iniPath);
    WriteBackupIniValue(iniPath, L"Backup", L"Version", L"1");
    for (int id = 0; id < kGroupSettingCount; id++) {
        WriteBackupIniValue(iniPath, L"AllGroups", kGroupSettings[id].key,
                            std::to_wstring(GetAllGroupsSetting((GroupSettingId)id)));
    }

    std::wstring groupsRoot = GetGroupsRootPath();
    if (!groupsRoot.empty()) {
        for (const std::wstring& name : FindAllGroups(groupsRoot)) {
            std::wstring folderPath = groupsRoot + L"\\" + name;
            std::wstring section = EncodeBackupSectionName(name);
            for (int id = 0; id < kGroupSettingCount; id++) {
                int value;
                if (GetGroupOwnSetting(folderPath, (GroupSettingId)id, &value)) {
                    WriteBackupIniValue(iniPath, section.c_str(), kGroupSettings[id].key,
                                        std::to_wstring(value));
                }
            }
            for (PCWSTR key : {L"TilePos", L"TileLayouts", L"TileIconPath", L"Order"}) {
                std::wstring value = ReadGroupValue(folderPath, key);
                if (!value.empty()) {
                    WriteBackupIniValue(iniPath, section.c_str(), key, value);
                }
            }
            std::wstring target = backupGroups + L"\\" + name;
            if (!CopyFolderTree(owner, folderPath, target)) {
                allOk = false;
                Wh_Log(L"Backup: couldn't copy \"%s\"", folderPath.c_str());
            }
        }
    }
    return allOk;
}

void ExportGroupsAndSettings(HWND owner) {
    std::wstring groupsRoot = GetGroupsRootPath();
    if (groupsRoot.empty()) {
        MessageBoxW(owner, Tr(Text::BackupExportFailed), Tr(Text::BackupExportTitle),
                    MB_OK | MB_ICONWARNING);
        return;
    }
    std::wstring chosen;
    if (!PickFolderDialog(owner, Tr(Text::BackupExportTitle), &chosen) || g_stopping) {
        return;  // Cancelled.
    }
    // Never export into a folder whose "Groups" subfolder is the live groups
    // root or inside it, and never into the groups root itself.
    if (IsSameOrInsidePath(chosen, groupsRoot) ||
        IsSameOrInsidePath(chosen + L"\\" + kBackupGroupsFolder, groupsRoot)) {
        MessageBoxW(owner, Tr(Text::BackupExportFailed), Tr(Text::BackupExportTitle),
                    MB_OK | MB_ICONWARNING);
        Wh_Log(L"Backup: refusing export folder \"%s\" (overlaps the groups root)",
               chosen.c_str());
        return;
    }
    // Each backup goes into its own new subfolder, so nothing already in the
    // chosen folder is overwritten or deleted.
    std::wstring destination;
    bool allOk = CreateBackupInParent(owner, chosen, kExportBackupPrefix, &destination);
    if (destination.empty()) {
        MessageBoxW(owner, Tr(Text::BackupExportFailed), Tr(Text::BackupExportTitle),
                    MB_OK | MB_ICONWARNING);
        return;
    }
    std::wstring message =
        std::wstring(Tr(allOk ? Text::BackupExportDone : Text::BackupExportFailed)) +
        L"\n\n" + destination;
    MessageBoxW(owner, message.c_str(), Tr(Text::BackupExportTitle),
                MB_OK | (allOk ? MB_ICONINFORMATION : MB_ICONWARNING));
    Wh_Log(L"Exported backup to \"%s\" (ok=%d)", destination.c_str(), allOk ? 1 : 0);
}

// Quick backup: one click in the tile menu, saved into Documents under
// "DesktopAppGroupsPlus Backups", keeping the five newest copies.
std::wstring GetQuickBackupRoot() {
    PWSTR documents = nullptr;
    std::wstring root;
    if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_Documents, 0, nullptr, &documents)) &&
        documents) {
        root = std::wstring(documents) + L"\\DesktopAppGroupsPlus Backups";
    }
    CoTaskMemFree(documents);
    if (root.empty()) {
        return root;
    }
    if (!CreateDirectoryW(root.c_str(), nullptr) && GetLastError() != ERROR_ALREADY_EXISTS) {
        return L"";
    }
    DWORD attributes = GetFileAttributesW(root.c_str());
    if (attributes == INVALID_FILE_ATTRIBUTES ||
        !(attributes & FILE_ATTRIBUTE_DIRECTORY) ||
        (attributes & FILE_ATTRIBUTE_REPARSE_POINT)) {
        return L"";
    }
    return root;
}

void PruneQuickBackups(const std::wstring& root, size_t keep) {
    const std::wstring prefix = kQuickBackupPrefix;
    std::vector<std::wstring> names;
    WIN32_FIND_DATAW found;
    HANDLE search = FindFirstFileW((root + L"\\*").c_str(), &found);
    if (search == INVALID_HANDLE_VALUE) {
        return;
    }
    do {
        std::wstring name = found.cFileName;
        if ((found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
            _wcsnicmp(name.c_str(), prefix.c_str(), prefix.size()) == 0) {
            std::wstring full = root + L"\\" + name;
            if (GetFileAttributesW((full + L"\\" + kBackupIniName).c_str()) !=
                INVALID_FILE_ATTRIBUTES) {
                names.push_back(name);
            }
        }
    } while (FindNextFileW(search, &found));
    FindClose(search);
    std::sort(names.begin(), names.end(),
              [](const std::wstring& a, const std::wstring& b) { return a > b; });
    for (size_t i = keep; i < names.size(); i++) {
        std::wstring full = root + L"\\" + names[i];
        DWORD attributes = GetFileAttributesW(full.c_str());
        if (attributes == INVALID_FILE_ATTRIBUTES ||
            !(attributes & FILE_ATTRIBUTE_DIRECTORY) ||
            (attributes & FILE_ATTRIBUTE_REPARSE_POINT)) {
            continue;
        }
        std::vector<WCHAR> buffer(full.begin(), full.end());
        buffer.push_back(L'\0');
        buffer.push_back(L'\0');
        SHFILEOPSTRUCTW operation = {};
        operation.wFunc = FO_DELETE;
        operation.pFrom = buffer.data();
        operation.fFlags = FOF_ALLOWUNDO | FOF_NOCONFIRMATION | FOF_NOERRORUI | FOF_SILENT;
        if (SHFileOperationW(&operation) == 0) {
            Wh_Log(L"Removed old quick backup \"%s\" (to Recycle Bin)", full.c_str());
        }
    }
}

void CreateQuickBackup(HWND owner) {
    std::wstring groupsRoot = GetGroupsRootPath();
    if (groupsRoot.empty()) {
        MessageBoxW(owner, Tr(Text::BackupExportFailed), Tr(Text::TileMenuBackup),
                    MB_OK | MB_ICONWARNING);
        return;
    }
    std::wstring root = GetQuickBackupRoot();
    if (root.empty()) {
        MessageBoxW(owner, Tr(Text::BackupExportFailed), Tr(Text::TileMenuBackup),
                    MB_OK | MB_ICONWARNING);
        Wh_Log(L"Quick backup: couldn't create the backups folder");
        return;
    }
    std::wstring destination;
    bool allOk = CreateBackupInParent(owner, root, kQuickBackupPrefix, &destination);
    if (destination.empty()) {
        MessageBoxW(owner, Tr(Text::BackupExportFailed), Tr(Text::TileMenuBackup),
                    MB_OK | MB_ICONWARNING);
        return;
    }
    PruneQuickBackups(root, 5);
    std::wstring message =
        std::wstring(Tr(allOk ? Text::BackupExportDone : Text::BackupExportFailed)) +
        L"\n\n" + destination;
    MessageBoxW(owner, message.c_str(), Tr(Text::TileMenuBackup),
                MB_OK | (allOk ? MB_ICONINFORMATION : MB_ICONWARNING));
    Wh_Log(L"Quick backup to \"%s\" (ok=%d)", destination.c_str(), allOk ? 1 : 0);
}

void ImportGroupsAndSettings(HWND owner) {
    std::wstring groupsRoot = GetGroupsRootPath();
    if (groupsRoot.empty() || !EnsureGroupsRootExists()) {
        MessageBoxW(owner, Tr(Text::BackupImportFailed), Tr(Text::BackupImportTitle),
                    MB_OK | MB_ICONWARNING);
        return;
    }
    std::wstring source;
    if (!PickFolderDialog(owner, Tr(Text::BackupImportTitle), &source) || g_stopping) {
        return;  // Cancelled.
    }
    std::wstring iniPath = source + L"\\" + kBackupIniName;
    if (GetFileAttributesW(iniPath.c_str()) == INVALID_FILE_ATTRIBUTES ||
        ReadBackupIniValue(iniPath, L"Backup", L"Version").empty()) {
        MessageBoxW(owner, Tr(Text::BackupNotFound), Tr(Text::BackupImportTitle),
                    MB_OK | MB_ICONWARNING);
        return;
    }
    if (MessageBoxW(owner, Tr(Text::BackupImportConfirm), Tr(Text::BackupImportTitle),
                    MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON2) != IDYES ||
        g_stopping) {
        return;
    }

    // The all-groups settings first: these are the defaults every group uses
    // unless it has its own value.
    for (int id = 0; id < kGroupSettingCount; id++) {
        std::wstring value = ReadBackupIniValue(iniPath, L"AllGroups", kGroupSettings[id].key);
        int parsed;
        if (!value.empty() && ParseBackupInt(value, &parsed)) {
            SetAllGroupsSetting((GroupSettingId)id, parsed);
        }
    }

    std::vector<WCHAR> sections(65536, L'\0');
    GetPrivateProfileSectionNamesW(sections.data(), (DWORD)sections.size(), iniPath.c_str());
    std::wstring backupGroups = source + L"\\" + kBackupGroupsFolder;
    bool anyFailed = false;
    int restored = 0;
    for (const WCHAR* section = sections.data(); *section;
         section += wcslen(section) + 1) {
        std::wstring sectionName = section;
        const std::wstring prefix = L"Group:";
        if (sectionName.compare(0, prefix.size(), prefix) != 0) {
            continue;
        }
        std::wstring name = DecodeBackupGroupName(sectionName.substr(prefix.size()));
        if (!IsSafeBackupGroupName(name)) {
            anyFailed = true;
            Wh_Log(L"Import: skipping unsafe group name \"%s\"", name.c_str());
            continue;
        }
        std::wstring target = groupsRoot + L"\\" + name;
        if (!IsInGroupsRoot(target)) {
            anyFailed = true;
            Wh_Log(L"Import: skipping group outside the groups root \"%s\"", name.c_str());
            continue;
        }
        DWORD targetAttributes = GetFileAttributesW(target.c_str());
        if (targetAttributes == INVALID_FILE_ATTRIBUTES) {
            std::wstring backupFolder = backupGroups + L"\\" + name;
            if (!CopyFolderTree(owner, backupFolder, target) ||
                GetFileAttributesW(target.c_str()) == INVALID_FILE_ATTRIBUTES) {
                anyFailed = true;
                Wh_Log(L"Import: couldn't restore group \"%s\"", name.c_str());
                continue;
            }
        } else if (!(targetAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            anyFailed = true;
            Wh_Log(L"Import: \"%s\" exists and isn't a group folder", target.c_str());
            continue;
        }
        MarkAsGroup(target);
        for (int id = 0; id < kGroupSettingCount; id++) {
            std::wstring value =
                ReadBackupIniValue(iniPath, sectionName.c_str(), kGroupSettings[id].key);
            int parsed;
            if (!value.empty() && ParseBackupInt(value, &parsed)) {
                SetGroupOwnSetting(target, (GroupSettingId)id, parsed);
            }
        }
        for (PCWSTR key : {L"TilePos", L"TileLayouts", L"TileIconPath", L"Order"}) {
            std::wstring value = ReadBackupIniValue(iniPath, sectionName.c_str(), key);
            if (!value.empty() && IsValidBackupStringValue(key, value)) {
                WriteGroupValue(target, key, value.c_str());
            }
        }
        MarkAsGroup(target);
        std::vector<GroupEntry> apps = ListGroupFiles(target);
        RefreshGroupIcon(target, apps);
        MarkAsGroup(target);
        SHChangeNotify(SHCNE_UPDATEITEM, SHCNF_PATHW | SHCNF_FLUSHNOWAIT, target.c_str(),
                       nullptr);
        RequestGroupCheck(target);
        restored++;
    }
    RequestTilesSync();
    Wh_Log(L"Imported backup from \"%s\" (%d groups, failed=%d)", source.c_str(), restored,
           anyFailed ? 1 : 0);
    std::wstring message =
        std::wstring(Tr(anyFailed ? Text::BackupImportFailed : Text::BackupImportDone)) +
        L"\n\n" + source;
    MessageBoxW(owner, message.c_str(), Tr(Text::BackupImportTitle),
                MB_OK | (anyFailed ? MB_ICONWARNING : MB_ICONINFORMATION));
}

bool PickFilesDialog(HWND owner, const std::wstring& title,
                     std::vector<std::wstring>* pathsOut) {
    ComPtr<IFileOpenDialog> dialog;
    if (FAILED(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_ALL,
                                IID_PPV_ARGS(&dialog)))) {
        return false;
    }
    DWORD options = 0;
    if (SUCCEEDED(dialog->GetOptions(&options))) {
        dialog->SetOptions(options | FOS_ALLOWMULTISELECT | FOS_FILEMUSTEXIST |
                           FOS_PATHMUSTEXIST | FOS_FORCEFILESYSTEM | FOS_NOCHANGEDIR);
    }
    dialog->SetTitle(title.c_str());
    if (FAILED(dialog->Show(owner))) {
        return false;
    }
    ComPtr<IShellItemArray> results;
    if (FAILED(dialog->GetResults(&results))) {
        return false;
    }
    DWORD count = 0;
    results->GetCount(&count);
    for (DWORD i = 0; i < count; i++) {
        ComPtr<IShellItem> item;
        PWSTR path = nullptr;
        if (SUCCEEDED(results->GetItemAt(i, &item)) &&
            SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &path))) {
            if (path && path[0]) {
                pathsOut->push_back(path);
            }
            CoTaskMemFree(path);
        }
    }
    return !pathsOut->empty();
}

// "Add files to group...": copies the chosen files (or shortcuts) into the
// group folder, keeping the originals where they are. Existing files are kept;
// a copy gets a " (2)" suffix like in Explorer.
void AddFilesToGroup(HWND owner, const std::wstring& folderPath) {
    std::vector<std::wstring> files;
    if (!PickFilesDialog(owner, Tr(Text::TileMenuAddFiles), &files) || g_stopping) {
        return;
    }
    // The dialog is modal: the group may have been renamed or removed meanwhile.
    if (!IsGroupFolder(folderPath)) {
        Wh_Log(L"Add files: group \"%s\" is no longer there", folderPath.c_str());
        return;
    }
    int copied = 0;
    bool anyFailed = false;
    for (const std::wstring& source : files) {
        if (source.empty()) {
            continue;
        }
        size_t slash = source.find_last_of(L"\\/");
        std::wstring sourceFolder = slash == std::wstring::npos ? L"" : source.substr(0, slash);
        if (_wcsicmp(sourceFolder.c_str(), folderPath.c_str()) == 0) {
            continue;  // Already in this group's folder.
        }
        std::wstring name = FileNameOf(source);
        if (name.empty()) {
            continue;
        }
        std::wstring target = folderPath + L"\\" + name;
        if (GetFileAttributesW(target.c_str()) != INVALID_FILE_ATTRIBUTES) {
            std::wstring base = name, extension;
            size_t dot = name.find_last_of(L'.');
            if (dot != std::wstring::npos && dot > 0) {
                base = name.substr(0, dot);
                extension = name.substr(dot);
            }
            bool foundName = false;
            for (int number = 2; number < 1000; number++) {
                target = folderPath + L"\\" + base + L" (" + std::to_wstring(number) + L")" +
                         extension;
                if (GetFileAttributesW(target.c_str()) == INVALID_FILE_ATTRIBUTES) {
                    foundName = true;
                    break;
                }
            }
            if (!foundName) {
                anyFailed = true;
                continue;
            }
        }
        if (!CopyFileW(source.c_str(), target.c_str(), TRUE)) {
            anyFailed = true;
            Wh_Log(L"Add files: couldn't copy \"%s\" (error %u)", source.c_str(),
                   (unsigned)GetLastError());
        } else {
            copied++;
        }
    }
    if (copied > 0) {
        RequestGroupCheck(folderPath);
        RequestTilesSync();
        Wh_Log(L"Added %d file(s) to \"%s\"", copied, folderPath.c_str());
    }
    if (anyFailed) {
        MessageBoxW(owner, Tr(Text::AddFilesFailed), Tr(Text::TileMenuAddFiles),
                    MB_OK | MB_ICONWARNING);
    }
}

UINT ShowTileContextMenu(HWND window, POINT screenPoint, bool hasCustomIcon) {
    HMENU menu = CreatePopupMenu();
    if (!menu) {
        return kTileMenuNone;
    }
    AppendMenuW(menu, MF_STRING, kTileMenuOpen, Tr(Text::TileMenuOpen));
    AppendMenuW(menu, MF_STRING, kTileMenuRename, Tr(Text::TileMenuRename));
    AppendMenuW(menu, MF_STRING, kTileMenuOpenFolder, Tr(Text::TileMenuOpenFolder));
    AppendMenuW(menu, MF_STRING, kTileMenuAddFiles, Tr(Text::TileMenuAddFiles));
    AppendMenuW(menu, MF_STRING, kTileMenuDuplicate, Tr(Text::TileMenuDuplicate));
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, kTileMenuCustomIcon, Tr(Text::TileMenuCustomIcon));
    AppendMenuW(menu, MF_STRING | (hasCustomIcon ? 0 : MF_GRAYED), kTileMenuClearIcon,
                Tr(Text::TileMenuClearIcon));
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, kTileMenuDissolve, Tr(Text::TileMenuDissolve));
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, kTileMenuArrangeRow, Tr(Text::TileMenuArrangeRow));
    AppendMenuW(menu, MF_STRING, kTileMenuArrangeGrid, Tr(Text::TileMenuArrangeGrid));
    AppendMenuW(menu, MF_STRING, kTileMenuSearch, Tr(Text::TileMenuSearch));
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, kTileMenuBackup, Tr(Text::TileMenuBackup));
    AppendMenuW(menu, MF_STRING, kTileMenuExport, Tr(Text::TileMenuExport));
    AppendMenuW(menu, MF_STRING, kTileMenuImport, Tr(Text::TileMenuImport));
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, kTileMenuDelete, Tr(Text::TileMenuDelete));
    SetMenuDefaultItem(menu, kTileMenuOpen, FALSE);
    UINT command = TrackPopupMenuEx(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                    screenPoint.x, screenPoint.y, window, nullptr);
    DestroyMenu(menu);
    return command;
}

GroupTile* FindTileByFolderPath(const std::wstring& folderPath);

void OpenTilePopup(GroupTile* tile, bool byHover) {
    RECT rect = {};
    if (!tile->hwnd || !GetWindowRect(tile->hwnd, &rect)) {
        rect = tile->rect;
    }
    int iconLeft = rect.left + (rect.right - rect.left - tile->tileW) / 2;
    RECT iconRect = {iconLeft, rect.top, iconLeft + tile->tileW, rect.top + tile->tileH};
    ShowGroupPopup(tile->folderPath, tile->title, iconRect, rect, true, byHover);
}

// Used when a group row in the search window is chosen: open the group's popup
// beside its tile, or its folder in Explorer if the tile isn't on the desktop.
void OpenGroupPopupByFolder(const std::wstring& folderPath) {
    GroupTile* tile = FindTileByFolderPath(folderPath);
    if (tile && tile->hwnd && IsWindowVisible(tile->hwnd)) {
        OpenTilePopup(tile, false);
        return;
    }
    SHELLEXECUTEINFOW info = {};
    info.cbSize = sizeof(info);
    info.lpVerb = L"open";
    info.lpFile = folderPath.c_str();
    info.nShow = SW_SHOWNORMAL;
    if (!ShellExecuteExW(&info)) {
        Wh_Log(L"Couldn't open the group folder (error %u)", (unsigned)GetLastError());
    }
}

// A click on a tile (or hovering it, with "open groups with: hovering"):
// opens the popup, or closes it when it's already open for this group.
void ClickTile(GroupTile* tile, bool byHover) {
    if (g_keyboardTile) {
        ExitTileKeyboardMode();
    }
    if (!IsGroupFolder(tile->folderPath)) {
        RequestTilesSync();  // The group is gone; tidy up.
        return;
    }
    ULONGLONG now = GetTickCount64();
    HWND openPopup = g_popupWindow;
    if (openPopup && g_popup.folderPath == tile->folderPath) {
        if (byHover) {
            return;  // Already showing.
        }
        if (g_popup.closeOnLeave) {
            // It opened by hovering; clicking the tile makes it stay.
            g_popup.closeOnLeave = false;
            SetForegroundWindow(openPopup);
            return;
        }
        // A second click of a quick double-click shouldn't close it again.
        if (now - g_popup.openedTime >= GetDoubleClickTime()) {
            PostMessageW(openPopup, WM_CLOSE, 0, 0);
        }
        return;
    }
    OpenTilePopup(tile, byHover);
}

// Lays out all tiles on the anchor tile's monitor: in a centered row (wrapping
// into rows if the screen is too narrow), or in a centered grid.
void ArrangeAllTiles(GroupTile* anchor, bool grid) {
    if (!anchor || g_tiles.empty()) {
        return;
    }
    std::vector<GroupTile*> tiles;
    for (GroupTile* tile : g_tiles) {
        if (tile && tile->hwnd) {
            tiles.push_back(tile);
        }
    }
    if (tiles.empty()) {
        return;
    }
    std::sort(tiles.begin(), tiles.end(), [](GroupTile* a, GroupTile* b) {
        if (a->rect.top != b->rect.top) {
            return a->rect.top < b->rect.top;
        }
        return a->rect.left < b->rect.left;
    });

    POINT center = {(anchor->rect.left + anchor->rect.right) / 2,
                    (anchor->rect.top + anchor->rect.bottom) / 2};
    HMONITOR monitor = MonitorFromPoint(center, MONITOR_DEFAULTTONEAREST);
    MONITORINFO info = {};
    info.cbSize = sizeof(info);
    if (!GetMonitorInfoW(monitor, &info)) {
        return;
    }
    RECT work = info.rcWork;
    UINT dpi = 96, dpiY = 96;
    GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpi, &dpiY);
    int gap = MulDiv(24, (int)dpi, 96);
    int margin = MulDiv(24, (int)dpi, 96);

    auto placeTile = [](GroupTile* tile, int x, int y) {
        RECT rect = {x, y, x + tile->width, y + tile->height};
        ClampTilePosition(rect, &x, &y);
        HWND parent = GetParent(tile->hwnd);
        if (parent) {
            POINT client = {x, y};
            MapWindowPoints(nullptr, parent, &client, 1);
            SetWindowPos(tile->hwnd, nullptr, client.x, client.y, 0, 0,
                         SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
        }
        SaveTilePosition(tile, x, y);
        tile->rect = {x, y, x + tile->width, y + tile->height};
    };

    int workW = (int)(work.right - work.left);
    int workH = (int)(work.bottom - work.top);
    int maxW = 0, maxH = 0;
    for (GroupTile* tile : tiles) {
        maxW = std::max(maxW, tile->width);
        maxH = std::max(maxH, tile->height);
    }

    if (grid) {
        int cols = std::max(1, (workW - 2 * margin + gap) / std::max(1, maxW + gap));
        cols = std::min(cols, (int)tiles.size());
        int rows = ((int)tiles.size() + cols - 1) / cols;
        int gridW = cols * maxW + (cols - 1) * gap;
        int gridH = rows * maxH + (rows - 1) * gap;
        int left = work.left + std::max(margin / 2, (workW - gridW) / 2);
        int top = work.top + std::max(margin / 2, (workH - gridH) / 2);
        for (int i = 0; i < (int)tiles.size(); i++) {
            int col = i % cols, row = i / cols;
            int x = left + col * (maxW + gap) + (maxW - tiles[i]->width) / 2;
            int y = top + row * (maxH + gap) + (maxH - tiles[i]->height) / 2;
            placeTile(tiles[i], x, y);
        }
    } else {
        std::vector<std::vector<GroupTile*>> rows(1);
        int rowWidth = 0;
        for (GroupTile* tile : tiles) {
            int add = (rows.back().empty() ? 0 : gap) + tile->width;
            if (!rows.back().empty() && rowWidth + add > workW - 2 * margin) {
                rows.emplace_back();
                rowWidth = 0;
            }
            rowWidth += (rows.back().empty() ? 0 : gap) + tile->width;
            rows.back().push_back(tile);
        }
        int rowsCount = (int)rows.size();
        std::vector<int> rowWidths(rowsCount, 0), rowHeights(rowsCount, 0);
        int totalH = 0;
        for (int r = 0; r < rowsCount; r++) {
            for (GroupTile* tile : rows[r]) {
                rowWidths[r] += (rowWidths[r] ? gap : 0) + tile->width;
                rowHeights[r] = std::max(rowHeights[r], tile->height);
            }
            totalH += rowHeights[r] + (r ? gap : 0);
        }
        int y = work.top + std::max(margin / 2, (workH - totalH) / 2);
        for (int r = 0; r < rowsCount; r++) {
            int x = work.left + std::max(margin / 2, (workW - rowWidths[r]) / 2);
            for (GroupTile* tile : rows[r]) {
                placeTile(tile, x, y + (rowHeights[r] - tile->height) / 2);
                x += tile->width + gap;
            }
            y += rowHeights[r] + gap;
        }
    }
    RequestTilesSync();
}

// Moves the group folder (with everything in it) to the Recycle Bin.
void DeleteGroupFolderToRecycleBin(HWND owner, std::wstring folderPath) {
    ComPtr<IShellItem> folder;
    ComPtr<IFileOperation> operation;
    if (FAILED(SHCreateItemFromParsingName(folderPath.c_str(), nullptr, IID_PPV_ARGS(&folder))) ||
        FAILED(CoCreateInstance(CLSID_FileOperation, nullptr, CLSCTX_ALL,
                                IID_PPV_ARGS(&operation)))) {
        Wh_Log(L"Couldn't start deleting group \"%s\"", folderPath.c_str());
        return;
    }
    operation->SetOwnerWindow(owner);
    operation->SetOperationFlags(FOF_ALLOWUNDO | FOF_NOCONFIRMATION | FOF_WANTNUKEWARNING);
    operation->DeleteItem(folder.Get(), nullptr);
    HRESULT result = operation->PerformOperations();
    BOOL aborted = FALSE;
    operation->GetAnyOperationsAborted(&aborted);
    if (FAILED(result) || aborted) {
        Wh_Log(L"Couldn't delete group \"%s\" (error 0x%08X)", folderPath.c_str(),
               (unsigned)result);
        return;
    }
    RequestTilesSync();
    Wh_Log(L"Deleted group \"%s\" to the Recycle Bin", folderPath.c_str());
}

GroupTile* FindTileByFolderPath(const std::wstring& folderPath) {
    for (GroupTile* tile : g_tiles) {
        if (tile && _wcsicmp(tile->folderPath.c_str(), folderPath.c_str()) == 0) {
            return tile;
        }
    }
    return nullptr;
}

// Runs one command of the tile context menu. The folder path is passed by
// value, and the tile is looked up again after every dialog: the tile can be
// renamed or removed (and its GroupTile freed by SyncGroupTiles) while a
// message box, file dialog or shell operation is open.
void RunTileMenuCommand(std::wstring folderPath, UINT command) {
    GroupTile* tile = FindTileByFolderPath(folderPath);
    if (!tile) {
        return;
    }
    HWND owner = tile->hwnd ? GetAncestor(tile->hwnd, GA_ROOT) : nullptr;
    if (!owner) {
        owner = g_desktopList.load();
    }
    if (!owner) {
        owner = g_desktopDefView.load();
    }
    if (!owner) {
        return;
    }
    std::wstring title = tile->title;
    switch (command) {
        case kTileMenuOpen:
            OpenTilePopup(tile, false);
            break;
        case kTileMenuRename:
            OpenTilePopup(tile, false);
            if (g_popupWindow) {
                PostMessageW(g_popupWindow, WM_KEYDOWN, VK_F2, 0);
            }
            break;
        case kTileMenuOpenFolder: {
            SHELLEXECUTEINFOW info = {};
            info.cbSize = sizeof(info);
            info.hwnd = owner;
            info.lpVerb = L"open";
            info.lpFile = folderPath.c_str();
            info.nShow = SW_SHOWNORMAL;
            if (!ShellExecuteExW(&info)) {
                Wh_Log(L"Couldn't open the group folder (error %u)", (unsigned)GetLastError());
            }
            break;
        }
        case kTileMenuAddFiles:
            AddFilesToGroup(owner, folderPath);
            break;
        case kTileMenuDuplicate:
            DuplicateGroup(owner, tile);
            break;
        case kTileMenuSearch:
            OpenGlobalSearch();
            break;
        case kTileMenuCustomIcon: {
            std::wstring path;
            if (!PickCustomIconFile(owner, &path) || g_stopping) {
                break;
            }
            GroupTile* current = FindTileByFolderPath(folderPath);
            if (!current) {
                Wh_Log(L"Custom icon: group \"%s\" is no longer there", folderPath.c_str());
                break;
            }
            if (LoadPictureFile(path, 64).size == 0) {
                MessageBoxW(owner, Tr(Text::CustomIconLoadFailed), Tr(Text::TileMenuCustomIcon),
                            MB_OK | MB_ICONWARNING);
                break;
            }
            if (g_stopping || !FindTileByFolderPath(folderPath)) {
                break;
            }
            WriteGroupValue(folderPath, L"TileIconPath", path.c_str());
            RequestTilesSync();
            Wh_Log(L"Custom icon for \"%s\": \"%s\"", title.c_str(), path.c_str());
            break;
        }
        case kTileMenuClearIcon:
            WriteGroupValue(folderPath, L"TileIconPath", nullptr);
            RequestTilesSync();
            break;
        case kTileMenuBackup:
            CreateQuickBackup(owner);
            break;
        case kTileMenuExport:
            ExportGroupsAndSettings(owner);
            break;
        case kTileMenuImport:
            ImportGroupsAndSettings(owner);
            break;
        case kTileMenuDissolve:
            DissolveGroupToDesktop(folderPath);
            break;
        case kTileMenuArrangeRow:
            ArrangeAllTiles(tile, false);
            break;
        case kTileMenuArrangeGrid:
            ArrangeAllTiles(tile, true);
            break;
        case kTileMenuDelete: {
            if (MessageBoxW(owner, Tr(Text::TileMenuDeleteConfirm), Tr(Text::TileMenuDeleteTitle),
                            MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2) != IDYES ||
                g_stopping) {
                break;
            }
            GroupTile* current = FindTileByFolderPath(folderPath);
            if (!current) {
                Wh_Log(L"Delete: group \"%s\" is no longer there", folderPath.c_str());
                break;
            }
            if (g_popupWindow && _wcsicmp(g_popup.folderPath.c_str(), folderPath.c_str()) == 0) {
                ClosePopupAnimated(g_popupWindow);
            }
            DeleteGroupFolderToRecycleBin(owner, folderPath);
            break;
        }
    }
}

// Closes the group's popup, shows the tile context menu and runs the chosen
// command. The folder path is a copy, so the tile can go away while the menu
// is open; RunTileMenuCommand looks the tile up again afterwards.
void ShowTileMenu(HWND window, std::wstring folderPath, POINT screenPoint) {
    if (g_popupWindow && _wcsicmp(g_popup.folderPath.c_str(), folderPath.c_str()) == 0) {
        ClosePopupAnimated(g_popupWindow);
    }
    bool hasCustomIcon = !ReadGroupValue(folderPath, L"TileIconPath").empty();
    UINT command = ShowTileContextMenu(window, screenPoint, hasCustomIcon);
    if (command) {
        RunTileMenuCommand(folderPath, command);
    }
}

// --- Keyboard navigation of tiles from the desktop ---------------------------
//
// When the desktop icon list has focus, Tab selects the first tile (Shift+Tab
// the last) and clears the icon list's selection. Then Tab/Shift+Tab step
// through the tiles, the arrow keys move to the nearest tile in that
// direction, Home/End jump to the first/last one, Enter opens the group, F2
// opens it for renaming, Delete opens the group delete confirmation, Shift+F10
// (or the Menu key) opens the tile menu, typing letters selects a tile by its
// name, and Esc returns to the desktop icons. Tab past the last tile (or
// Shift+Tab before the first one) leaves tile mode and lets Explorer handle
// the key. The focused tile gets an accent ring.

std::vector<GroupTile*> KeyboardTilesInReadingOrder() {
    std::vector<GroupTile*> tiles;
    int rowHeight = INT_MAX;
    for (GroupTile* tile : g_tiles) {
        if (tile && tile->hwnd && IsWindowVisible(tile->hwnd)) {
            tiles.push_back(tile);
            rowHeight = std::min(rowHeight, std::max(1, tile->height));
        }
    }
    if (rowHeight == INT_MAX) {
        return tiles;
    }
    // Group tiles into rows first (a fixed row height keeps the comparator a
    // strict weak ordering), then order each row from left to right.
    std::sort(tiles.begin(), tiles.end(), [rowHeight](GroupTile* a, GroupTile* b) {
        int ay = (a->rect.top + a->rect.bottom) / 2;
        int by = (b->rect.top + b->rect.bottom) / 2;
        int rowA = ay / rowHeight;
        int rowB = by / rowHeight;
        if (rowA != rowB) {
            return rowA < rowB;
        }
        int ax = (a->rect.left + a->rect.right) / 2;
        int bx = (b->rect.left + b->rect.right) / 2;
        if (ax != bx) {
            return ax < bx;
        }
        return _wcsicmp(a->folderPath.c_str(), b->folderPath.c_str()) < 0;
    });
    return tiles;
}

// Clears the desktop icon list's selection: while a tile is selected its
// accent ring is the only selection, and Delete / clipboard keys must not act
// on desktop icons the user can't see are selected.
void ClearDesktopIconSelection() {
    HWND list = g_desktopList.load();
    if (!list) {
        return;
    }
    LVITEMW item = {};
    item.stateMask = LVIS_SELECTED | LVIS_FOCUSED;
    item.state = 0;
    SendToList(list, LVM_SETITEMSTATE, (WPARAM)-1, (LPARAM)&item);
}

void SetKeyboardTile(GroupTile* next) {
    if (g_keyboardTile == next) {
        return;
    }
    if (!g_keyboardTile && next) {
        ClearDesktopIconSelection();
    }
    if (g_keyboardTile) {
        g_keyboardTile->keyboardFocused = false;
        if (g_keyboardTile->hwnd) {
            RenderTile(g_keyboardTile);
        }
    }
    g_keyboardTile = next;
    if (g_keyboardTile) {
        g_keyboardTile->keyboardFocused = true;
        if (g_keyboardTile->hwnd) {
            RenderTile(g_keyboardTile);
        }
    }
}

void ExitTileKeyboardMode() {
    if (g_keyboardTile) {
        SetKeyboardTile(nullptr);
    }
    g_tileTypeSearch.clear();
}

bool KeyboardTileMove(int dx, int dy) {
    if (!g_keyboardTile) {
        return false;
    }
    double cx = (g_keyboardTile->rect.left + g_keyboardTile->rect.right) / 2.0;
    double cy = (g_keyboardTile->rect.top + g_keyboardTile->rect.bottom) / 2.0;
    GroupTile* best = nullptr;
    double bestScore = 1e18;
    for (GroupTile* tile : g_tiles) {
        if (!tile || tile == g_keyboardTile || !tile->hwnd || !IsWindowVisible(tile->hwnd)) {
            continue;
        }
        double tx = (tile->rect.left + tile->rect.right) / 2.0;
        double ty = (tile->rect.top + tile->rect.bottom) / 2.0;
        double ddx = tx - cx, ddy = ty - cy;
        double along = dx ? ddx * dx : ddy * dy;
        if (along <= 1.0) {
            continue;  // Not in that direction.
        }
        double across = dx ? std::fabs(ddy) : std::fabs(ddx);
        double score = along + across * 2.0;
        if (score < bestScore) {
            bestScore = score;
            best = tile;
        }
    }
    if (best) {
        SetKeyboardTile(best);
        return true;
    }
    return false;
}

bool KeyboardTileCycle(int step) {
    std::vector<GroupTile*> tiles = KeyboardTilesInReadingOrder();
    if (tiles.empty()) {
        return false;
    }
    int current = -1;
    for (int i = 0; i < (int)tiles.size(); i++) {
        if (tiles[i] == g_keyboardTile) {
            current = i;
            break;
        }
    }
    int count = (int)tiles.size();
    int next = current < 0 ? (step > 0 ? 0 : count - 1) : current + step;
    if (next < 0 || next >= count) {
        // Tab after the last tile (or Shift+Tab before the first one): leave
        // tile mode and let Explorer move the focus on to the taskbar.
        return false;
    }
    SetKeyboardTile(tiles[next]);
    return true;
}

void TileKeyboardTypeAhead(WCHAR ch) {
    ULONGLONG now = GetTickCount64();
    if (now - g_tileTypeSearchTime > 1000) {
        g_tileTypeSearch.clear();
    }
    g_tileTypeSearchTime = now;
    CharLowerBuffW(&ch, 1);
    g_tileTypeSearch.push_back(ch);
    std::vector<GroupTile*> tiles = KeyboardTilesInReadingOrder();
    if (tiles.empty()) {
        return;
    }
    int current = -1;
    for (int i = 0; i < (int)tiles.size(); i++) {
        if (tiles[i] == g_keyboardTile) {
            current = i;
            break;
        }
    }
    int start = 0;
    if (g_tileTypeSearch.size() == 1) {
        start = current >= 0 ? (current + 1) % (int)tiles.size() : 0;
    } else {
        start = current >= 0 ? current : 0;
    }
    for (int n = 0; n < (int)tiles.size(); n++) {
        int i = (start + n) % (int)tiles.size();
        std::wstring title = tiles[i]->title;
        CharLowerBuffW(title.data(), (DWORD)title.size());
        if (title.size() >= g_tileTypeSearch.size() &&
            title.compare(0, g_tileTypeSearch.size(), g_tileTypeSearch) == 0) {
            SetKeyboardTile(tiles[i]);
            break;
        }
    }
}

// Explorer's desktop message loop runs keyboard messages through
// IsDialogMessage, which moves the focus to the taskbar on Tab before the
// icon list ever sees the key. So tile keyboard navigation also listens to
// the desktop thread's message queue through a thread-local GetMessage hook,
// where the key can be handled (and consumed) first. The hook only acts when
// the keyboard focus is on one of the desktop windows, never in folder
// windows, dialogs or the popup.
HHOOK g_desktopGetMessageHook = nullptr;
bool HandleTileKeyboardMessage(UINT message, WPARAM wParam, LRESULT* result);

bool IsDesktopKeyboardWindow(HWND window) {
    if (!window) {
        return false;
    }
    return window == g_desktopList.load() || window == g_desktopDefView.load() ||
           window == g_desktopHost.load();
}

LRESULT CALLBACK DesktopGetMessageHookProc(int code, WPARAM wParam, LPARAM lParam) {
    BusyScope busy;
    if (code >= 0 && wParam == PM_REMOVE && !g_stopping) {
        MSG* message = (MSG*)lParam;
        if (message && (message->message == WM_KEYDOWN || message->message == WM_SYSKEYDOWN ||
                        message->message == WM_CHAR)) {
            HWND focus = GetFocus();
            if (IsDesktopKeyboardWindow(focus) || IsDesktopKeyboardWindow(message->hwnd)) {
                LRESULT handled = 0;
                if (HandleTileKeyboardMessage(message->message, message->wParam, &handled)) {
                    message->message = WM_NULL;
                    message->wParam = 0;
                    message->lParam = 0;
                }
            }
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

// Returns true if the message was meant for tile keyboard navigation and was
// handled. Called from the desktop windows' subclass procedures and from the
// message queue hook above.
bool HandleTileKeyboardMessage(UINT message, WPARAM wParam, LRESULT* result) {
    if (message == WM_CHAR) {
        if (g_keyboardTile && wParam >= L' ' && wParam != 127) {
            TileKeyboardTypeAhead((WCHAR)wParam);
            *result = 0;
            return true;
        }
        return false;
    }
    if (message == WM_SYSKEYDOWN) {
        message = WM_KEYDOWN;  // F10 and the Menu key arrive as system keys.
    }
    if (message != WM_KEYDOWN) {
        return false;
    }
    bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
    bool alt = (GetKeyState(VK_MENU) & 0x8000) != 0;
    bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
    if (ctrl && !alt && !shift && (wParam == 'F' || wParam == 'f')) {
        // Only take Ctrl+F when there really are tiles to search.
        if (!KeyboardTilesInReadingOrder().empty()) {
            OpenGlobalSearch();
            *result = 0;
            return true;
        }
        return false;
    }
    if (!g_keyboardTile) {
        if (wParam == VK_TAB && !ctrl && !alt) {
            std::vector<GroupTile*> tiles = KeyboardTilesInReadingOrder();
            if (!tiles.empty()) {
                g_tileTypeSearch.clear();
                SetKeyboardTile(tiles[shift ? tiles.size() - 1 : 0]);
                *result = 0;
                return true;
            }
        }
        return false;
    }

    // Tile mode. The icon list still has the keyboard focus, so keys the tile
    // mode doesn't use must not reach it (Delete, clipboard shortcuts) while
    // other combinations (Alt+Left, Ctrl+Tab, ...) should pass through.
    if (!alt) {
        bool clipboardLetter = ctrl && !shift &&
                               (wParam == 'A' || wParam == 'C' || wParam == 'X' ||
                                wParam == 'V' || wParam == 'a' || wParam == 'c' ||
                                wParam == 'x' || wParam == 'v');
        bool clipboardInsert = (ctrl || shift) && wParam == VK_INSERT;
        if (clipboardLetter || clipboardInsert) {
            *result = 0;
            return true;
        }
    }
    if (ctrl || alt) {
        return false;
    }

    GroupTile* tile = g_keyboardTile;
    switch (wParam) {
        case VK_ESCAPE:
            ExitTileKeyboardMode();
            break;
        case VK_TAB:
            if (!KeyboardTileCycle(shift ? -1 : 1)) {
                ExitTileKeyboardMode();
                return false;  // Let Explorer handle Tab and move the focus on.
            }
            break;
        case VK_LEFT:
            KeyboardTileMove(-1, 0);
            break;
        case VK_RIGHT:
            KeyboardTileMove(1, 0);
            break;
        case VK_UP:
            KeyboardTileMove(0, -1);
            break;
        case VK_DOWN:
            KeyboardTileMove(0, 1);
            break;
        case VK_HOME: {
            std::vector<GroupTile*> tiles = KeyboardTilesInReadingOrder();
            if (!tiles.empty()) {
                SetKeyboardTile(tiles.front());
            }
            break;
        }
        case VK_END: {
            std::vector<GroupTile*> tiles = KeyboardTilesInReadingOrder();
            if (!tiles.empty()) {
                SetKeyboardTile(tiles.back());
            }
            break;
        }
        case VK_RETURN: {
            std::wstring folder = tile->folderPath;
            GroupTile* current = tile;
            ExitTileKeyboardMode();
            if (IsGroupFolder(folder)) {
                ClickTile(current, false);
            } else {
                RequestTilesSync();
            }
            break;
        }
        case VK_F2: {
            GroupTile* current = tile;
            ExitTileKeyboardMode();
            OpenTilePopup(current, false);
            if (g_popupWindow) {
                PostMessageW(g_popupWindow, WM_KEYDOWN, VK_F2, 0);
            }
            break;
        }
        case VK_DELETE: {
            HWND tileHwnd = tile->hwnd;
            ExitTileKeyboardMode();
            if (tileHwnd) {
                // Run the confirmation from the tile window, outside the hook.
                PostMessageW(tileHwnd, kMsgTileMenuCommand, kTileMenuDelete, 0);
            }
            break;
        }
        case VK_APPS:
        case VK_F10: {
            if (wParam == VK_F10 && !shift) {
                return false;
            }
            POINT point = {(tile->rect.left + tile->rect.right) / 2,
                           (tile->rect.top + tile->rect.bottom) / 2};
            HWND tileHwnd = tile->hwnd;
            ExitTileKeyboardMode();
            if (tileHwnd) {
                // Show the menu from the tile window itself, not inside this
                // message hook, so its modal loop doesn't run inside the hook.
                PostMessageW(tileHwnd, WM_CONTEXTMENU, (WPARAM)tileHwnd,
                             MAKELPARAM(point.x, point.y));
            }
            break;
        }
        default: {
            // Letters are handled through WM_CHAR (type-ahead); other keys are
            // left alone while a tile is selected.
            return false;
        }
    }
    *result = 0;
    return true;
}

LRESULT CALLBACK TileWindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    BusyScope busy;
    if (message == WM_NCCREATE) {
        CREATESTRUCTW* create = (CREATESTRUCTW*)lParam;
        GroupTile* tile = (GroupTile*)create->lpCreateParams;
        if (tile) {
            tile->hwnd = window;
        }
        SetWindowLongPtrW(window, GWLP_USERDATA, (LONG_PTR)tile);
        return DefWindowProcW(window, message, wParam, lParam);
    }

    GroupTile* tile = TileFromWindow(window);
    if (!tile) {
        return DefWindowProcW(window, message, wParam, lParam);
    }

    switch (message) {
        case WM_NCDESTROY:
            SetWindowLongPtrW(window, GWLP_USERDATA, 0);
            tile->hwnd = nullptr;
            break;

        case WM_ERASEBKGND:
            return 1;

        case WM_PAINT: {
            PAINTSTRUCT paint;
            BeginPaint(window, &paint);
            EndPaint(window, &paint);
            return 0;
        }

        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;  // Clicking a tile doesn't take the focus
                                   // from the popup or an app.

        case WM_MOUSEMOVE: {
            if (tile->pressed && (wParam & MK_LBUTTON)) {
                if (tile->locked) {
                    return 0;  // Locked in place: dragging doesn't move it.
                }
                POINT cursor;
                GetCursorPos(&cursor);
                if (!tile->dragging &&
                    (std::abs(cursor.x - tile->pressCursor.x) > GetSystemMetrics(SM_CXDRAG) ||
                     std::abs(cursor.y - tile->pressCursor.y) > GetSystemMetrics(SM_CYDRAG))) {
                    // Dragging the tile moves it freely around the desktop.
                    tile->dragging = true;
                    if (tile->hoverGlow) {
                        RenderTile(tile);  // Keep the highlight on while dragging.
                    }
                    if (g_popupWindow && g_popup.folderPath == tile->folderPath) {
                        ClosePopupAnimated(g_popupWindow);
                    }
                }
                if (tile->dragging) {
                    int screenX = cursor.x - tile->grabOffset.x;
                    int screenY = cursor.y - tile->grabOffset.y;
                    if (tile->smartAlign) {
                        ApplySmartGuides(tile, &screenX, &screenY);
                    } else {
                        HideGuideWindow();
                    }
                    POINT client = {screenX, screenY};
                    MapWindowPoints(nullptr, GetParent(window), &client, 1);
                    SetWindowPos(window, nullptr, client.x, client.y, 0, 0,
                                 SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
                    tile->rect = {screenX, screenY, screenX + tile->width,
                                  screenY + tile->height};
                }
                return 0;
            }
            if (!tile->trackingMouse) {
                TRACKMOUSEEVENT track = {sizeof(track), TME_LEAVE, window, 0};
                TrackMouseEvent(&track);
                tile->trackingMouse = true;
                if (g_settings.openWithHover && !tile->hoverBlocked && !tile->pressed) {
                    SetTimer(window, kTileHoverTimer, g_settings.openHoverDelayMs, nullptr);
                }
            }
            if (tile->hoverGlow && !tile->hovered) {
                tile->hovered = true;
                RenderTile(tile);
            }
            return 0;
        }

        case WM_MOUSELEAVE:
            tile->trackingMouse = false;
            tile->hoverBlocked = false;
            KillTimer(window, kTileHoverTimer);
            if (tile->hovered) {
                tile->hovered = false;
                if (!tile->dragging) {
                    RenderTile(tile);
                }
            }
            return 0;

        case WM_TIMER:
            if (wParam == kTileHoverTimer) {
                KillTimer(window, kTileHoverTimer);
                POINT cursor;
                GetCursorPos(&cursor);
                bool buttonHeld = (GetKeyState(VK_LBUTTON) | GetKeyState(VK_RBUTTON) |
                                   GetKeyState(VK_MBUTTON)) & 0x8000;
                RECT rect;
                GetWindowRect(window, &rect);
                if (g_settings.openWithHover && !buttonHeld && PtInRect(&rect, cursor) &&
                    WindowFromPoint(cursor) == window) {
                    tile->hoverBlocked = true;
                    ClickTile(tile, true);
                }
                return 0;
            }
            break;

        case WM_LBUTTONDOWN: {
            KillTimer(window, kTileHoverTimer);
            if (g_keyboardTile) {
                ExitTileKeyboardMode();
            }
            RaiseTileToFront(tile);
            tile->pressed = true;
            tile->dragging = false;
            tile->suppressClick = false;
            if (tile->hoverGlow && !tile->hovered) {
                tile->hovered = true;
                RenderTile(tile);
            }
            POINT cursor;
            GetCursorPos(&cursor);
            tile->pressCursor = cursor;
            tile->grabOffset = {cursor.x - tile->rect.left, cursor.y - tile->rect.top};
            SetCapture(window);
            return 0;
        }

        case WM_LBUTTONDBLCLK:
            tile->suppressClick = true;
            if (!g_settings.openWithSingleClick) {
                ClickTile(tile, false);
            }
            return 0;

        case WM_LBUTTONUP: {
            bool wasPressed = tile->pressed;
            bool dragged = tile->dragging;
            bool suppress = tile->suppressClick;
            tile->pressed = false;
            tile->dragging = false;
            tile->suppressClick = false;
            if (GetCapture() == window) {
                ReleaseCapture();
            }
            if (!wasPressed) {
                return 0;
            }
            if (dragged) {
                HideGuideWindow();
                // Let go: snap to the icon grid or screen edges if asked to,
                // then keep the tile on screen.
                int x = tile->rect.left, y = tile->rect.top;
                SnapTilePosition(tile, &x, &y);
                RECT dropped = {x, y, x + tile->width, y + tile->height};
                ClampTilePosition(dropped, &x, &y);
                if (x != tile->rect.left || y != tile->rect.top) {
                    POINT client = {x, y};
                    MapWindowPoints(nullptr, GetParent(window), &client, 1);
                    SetWindowPos(window, nullptr, client.x, client.y, 0, 0,
                                 SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
                }
                SaveTilePosition(tile, x, y);
                // Moving to a monitor with a different scale updates the
                // tile's DPI, size and font in the next sync.
                RequestTilesSync();
                POINT cursor;
                GetCursorPos(&cursor);
                RECT placed = {x, y, x + tile->width, y + tile->height};
                bool over = PtInRect(&placed, cursor) != FALSE;
                if (tile->hovered != over) {
                    tile->hovered = over;
                    if (tile->hoverGlow) {
                        RenderTile(tile);
                    }
                }
                tile->hoverBlocked = true;  // Don't open just from being dropped here.
            } else if (!suppress && g_settings.openWithSingleClick) {
                ClickTile(tile, false);
            }
            return 0;
        }

        case WM_CAPTURECHANGED:
            if ((HWND)lParam != window) {
                bool wasDragging = tile->dragging;
                tile->pressed = false;
                tile->dragging = false;
                if (wasDragging) {
                    HideGuideWindow();
                    if (tile->hoverGlow) {
                        RenderTile(tile);
                    }
                }
            }
            return 0;

        case WM_RBUTTONDOWN:
            if (g_keyboardTile) {
                ExitTileKeyboardMode();
            }
            RaiseTileToFront(tile);
            return 0;

        case kMsgTileMenuCommand:
            RunTileMenuCommand(tile->folderPath, (UINT)wParam);
            return 0;

        case WM_CONTEXTMENU: {
            POINT screenPoint = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            if (screenPoint.x == -1 && screenPoint.y == -1) {
                GetCursorPos(&screenPoint);
            }
            ShowTileMenu(window, tile->folderPath, screenPoint);
            return 0;
        }

        case WM_RBUTTONUP: {
            POINT screenPoint;
            GetCursorPos(&screenPoint);
            ShowTileMenu(window, tile->folderPath, screenPoint);
            return 0;
        }
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

bool RegisterTileClass() {
    WNDCLASSEXW windowClass = {};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.style = CS_DBLCLKS;
    windowClass.lpfnWndProc = TileWindowProc;
    windowClass.hInstance = g_module;
    windowClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
    windowClass.lpszClassName = g_tileClassName.c_str();
    return RegisterClassExW(&windowClass) != 0;
}

// Asks the desktop's thread to bring the tiles up to date (they can only be
// created and changed on that thread). Safe to call from any thread.
void RequestTilesSync() {
    if (g_stopping) {
        return;
    }
    HWND defView = g_desktopDefView;
    if (defView && g_msgSyncTiles) {
        PostMessageW(defView, g_msgSyncTiles, 0, 0);
    }
}

void DestroyTile(GroupTile* tile) {
    if (!tile) {
        return;
    }
    if (g_keyboardTile == tile) {
        g_keyboardTile = nullptr;
        g_tileTypeSearch.clear();
    }
    HWND hwnd = tile->hwnd;
    if (tile->dropTarget) {
        tile->dropTarget->DetachTile();
    }
    if (hwnd && IsWindow(hwnd)) {
        if (tile->dropTarget) {
            RevokeDragDrop(hwnd);
        }
        DestroyWindow(hwnd);
    }
    if (tile->dropTarget) {
        tile->dropTarget->Release();
        tile->dropTarget = nullptr;
    }
    if (tile->labelFont) {
        DeleteObject(tile->labelFont);
        tile->labelFont = nullptr;
    }
    delete tile;
}

void DestroyAllTiles() {
    HideGuideWindow();
    CloseGlobalSearch();
    g_keyboardTile = nullptr;
    g_tileTypeSearch.clear();
    std::vector<GroupTile*> tiles;
    tiles.swap(g_tiles);
    for (GroupTile* tile : tiles) {
        DestroyTile(tile);
    }
    DestroyGuideWindow();
}

// True when Explorer's "Show desktop icons" option is off. Tiles follow it:
// they hide with the desktop icons and come back when the icons are shown.
bool AreDesktopIconsHidden() {
    SHELLSTATE state = {};
    SHGetSetSettings(&state, SSF_HIDEICONS, FALSE);
    return state.fHideIcons != 0;
}

GroupTile* CreateTile(const std::wstring& folderPath, const std::wstring& title,
                      const TileSettings& settings, HWND defView) {
    if (g_stopping) {
        return nullptr;
    }
    std::wstring layoutKey = CurrentDisplayLayoutKey();
    POINT screenPos = {};
    bool havePos = ReadLayoutPosition(folderPath, layoutKey, &screenPos);
    if (!havePos) {
        havePos = ReadTilePosition(folderPath, &screenPos);
    }
    if (!havePos) {
        screenPos = {0, 0};
    }
    POINT probe = havePos ? POINT{screenPos.x + 24, screenPos.y + 24} : POINT{0, 0};
    HMONITOR monitor = MonitorFromPoint(probe, MONITOR_DEFAULTTONEAREST);
    UINT dpi = 96, dpiY = 96;
    GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpi, &dpiY);

    GroupTile* tile = new GroupTile();
    tile->folderPath = folderPath;
    tile->title = title;
    tile->preset = std::clamp(settings.preset, 0, 2);
    tile->shape = std::clamp(settings.shape, 0, 2);
    tile->ratio = std::clamp(settings.ratio, 0, kTileRatioCount - 1);
    tile->fill = std::clamp(settings.fill, 0, kTileFillLevels - 1);
    tile->style = std::clamp(settings.style, 0, 2);
    tile->corners = std::clamp(settings.corners, 0, kTileCornerPresets - 1);
    tile->iconDensity = settings.iconDensity != 0 ? 1 : 0;
    tile->showLabel = settings.showLabel;
    tile->countMode = std::clamp(settings.countMode, 0, 2);
    tile->labelSize = std::clamp(settings.labelSize, 0, 2);
    tile->labelSingleLine = settings.labelSingleLine;
    tile->shadow = settings.shadow;
    tile->hoverGlow = settings.hoverGlow;
    tile->locked = settings.locked;
    tile->snapToGrid = settings.snapToGrid;
    tile->edgeSnap = settings.edgeSnap;
    tile->smartAlign = settings.smartAlign;
    tile->raiseOnUse = settings.raiseOnUse;
    tile->iconScale = std::clamp(settings.iconScale, 0, 2);
    tile->labelColor = settings.labelColor;
    tile->customIconPath = settings.customIconPath;
    tile->tint = ResolveTint(GetGroupSetting(folderPath, kSettingTint));
    tile->dpi = (int)dpi;
    int tileW = 0, tileH = 0, width = 0, height = 0;
    if (!ComputeTileMetrics(settings, (int)dpi, &tileW, &tileH, &width, &height)) {
        delete tile;
        return nullptr;
    }
    tile->tileW = tileW;
    tile->tileH = tileH;
    tile->width = width;
    tile->height = height;
    tile->labelFont = CreateTileLabelFont(tile->dpi, tile->labelSize);
    if (!tile->labelFont) {
        delete tile;
        return nullptr;
    }

    if (!havePos) {
        // No remembered place: start near the top-left corner, stepped along
        // for each tile that has no place yet.
        MONITORINFO info = {};
        info.cbSize = sizeof(info);
        GetMonitorInfoW(monitor, &info);
        int step = MulDiv(36, tile->dpi, 96);
        screenPos.x = info.rcWork.left + MulDiv(24, tile->dpi, 96) + (int)g_tiles.size() * step;
        screenPos.y = info.rcWork.top + MulDiv(92, tile->dpi, 96) + (int)g_tiles.size() * step;
    }
    RECT rect = {screenPos.x, screenPos.y, screenPos.x + width, screenPos.y + height};
    int x = screenPos.x, y = screenPos.y;
    ClampTilePosition(rect, &x, &y);
    tile->layoutKey = layoutKey;
    SaveTilePosition(tile, x, y);

    POINT client = {x, y};
    MapWindowPoints(nullptr, defView, &client, 1);
    DWORD style = WS_CHILD | (AreDesktopIconsHidden() ? 0 : WS_VISIBLE);
    HWND hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_NOACTIVATE, g_tileClassName.c_str(),
                                 title.c_str(), style, client.x, client.y,
                                 width, height, defView, nullptr, g_module, tile);
    if (!hwnd) {
        Wh_Log(L"Couldn't create the tile for \"%s\" (error %u)", folderPath.c_str(),
               (unsigned)GetLastError());
        DeleteObject(tile->labelFont);
        delete tile;
        return nullptr;
    }
    // The tiles belong above the desktop's icon list, both to be seen and to
    // get the mouse: the whole tile window is the group's working area.
    SetWindowPos(hwnd, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);

    // Explorer's desktop thread already has OLE initialized (DefView registers
    // its own drop target), so RegisterDragDrop works without OleInitialize.
    TileDropTarget* dropTarget = new TileDropTarget(tile);
    tile->dropTarget = dropTarget;  // Keeps one reference; released with the tile.
    if (FAILED(RegisterDragDrop(hwnd, dropTarget))) {
        Wh_Log(L"Couldn't let files be dropped onto \"%s\"", folderPath.c_str());
        tile->dropTarget->Release();
        tile->dropTarget = nullptr;
    }

    g_tiles.push_back(tile);
    RenderTile(tile);
    return tile;
}

// Creates a new, empty group from the desktop's right-click "Create" menu.
// It appears where the mouse is as a tile that is ready for apps and files
// to be dropped onto it. Until it has held two or more apps it stays empty
// or with one app instead of being removed by the "one app left" rule.
// Desktop thread only (the menu helper sends g_msgCreateGroup to DefView).
void CreateEmptyDesktopGroup() {
    if (g_stopping) {
        return;
    }
    std::wstring groupsRoot = GetGroupsRootPath();
    if (groupsRoot.empty() || !EnsureGroupsRootExists()) {
        return;
    }
    std::wstring groupPath = CreateUniqueGroupFolder(Tr(Text::NewGroup));
    if (groupPath.empty()) {
        Wh_Log(L"Couldn't create an empty group folder");
        return;
    }
    MarkAsGroup(groupPath);
    WriteGroupValue(groupPath, L"KeepWhileSingle", L"1");

    // Put the tile where the mouse was when the menu command was chosen.
    POINT cursor = {0, 0};
    GetCursorPos(&cursor);
    TileSettings s = ReadTileSettings(groupPath);
    HMONITOR monitor = MonitorFromPoint(cursor, MONITOR_DEFAULTTONEAREST);
    UINT dpi = 96, dpiY = 96;
    GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpi, &dpiY);
    int tileW = 0, tileH = 0, width = 0, height = 0;
    if (ComputeTileMetrics(s, (int)dpi, &tileW, &tileH, &width, &height)) {
        int x = cursor.x - width / 2;
        int y = cursor.y - tileH / 2;
        RECT rect = {x, y, x + width, y + height};
        ClampTilePosition(rect, &x, &y);
        std::wstring pos = std::to_wstring(x) + L"," + std::to_wstring(y);
        WriteGroupValue(groupPath, L"TilePos", pos.c_str());
    }

    // Its folder gets the usual (empty) group icon.
    std::vector<GroupEntry> noApps;
    ApplyGroupIcon(groupPath, noApps);
    SHChangeNotify(SHCNE_UPDATEITEM, SHCNF_PATHW | SHCNF_FLUSHNOWAIT, groupPath.c_str(),
                   nullptr);
    RequestTilesSync();
    Wh_Log(L"Created empty group \"%s\"", groupPath.c_str());
}

// Brings the desktop's tiles in line with the groups: creates tiles for new
// groups, removes tiles of groups that are gone, updates the others (their
// size, name, apps, colour). Desktop thread only (see RequestTilesSync).
void SyncGroupTiles() {
    if (g_stopping) {
        return;
    }
    HWND defView = g_desktopDefView;
    if (!defView || !IsWindow(defView) || !g_windowClassesRegistered ||
        g_tileClassName.empty()) {
        return;
    }
    UpdateSearchHotkey(defView);
    // Keyboard navigation of the tiles: a GetMessage hook on this (the
    // desktop's) thread sees Tab and the other keys before IsDialogMessage
    // turns them into focus changes. It has to be installed from this thread.
    if (!g_desktopGetMessageHook && g_desktopList.load()) {
        // A thread hook inside this process: hMod must be nullptr, otherwise
        // Windows keeps its own reference to the mod DLL after unhooking and
        // the mod image isn't unloaded when Windhawk unloads it.
        g_desktopGetMessageHook = SetWindowsHookExW(WH_GETMESSAGE,
                                                    DesktopGetMessageHookProc, nullptr,
                                                    GetCurrentThreadId());
        if (!g_desktopGetMessageHook) {
            Wh_Log(L"Couldn't hook the desktop's message queue (error %u)",
                   (unsigned)GetLastError());
        }
    }
    std::wstring groupsRoot = GetGroupsRootPath();
    if (groupsRoot.empty()) {
        return;
    }
    auto pathFor = [&](const std::wstring& name) { return groupsRoot + L"\\" + name; };
    std::vector<std::wstring> groups = FindAllGroups(groupsRoot);
    SyncExplorerNamespace(groupsRoot, groups);
    std::wstring currentLayoutKey = CurrentDisplayLayoutKey();

    // 1. Remove tiles whose group is gone (deleted, or moved elsewhere). A
    // renamed group gets a new tile below, at the same remembered spot.
    for (size_t i = 0; i < g_tiles.size();) {
        GroupTile* tile = g_tiles[i];
        bool stillThere = false;
        for (const std::wstring& name : groups) {
            if (_wcsicmp(pathFor(name).c_str(), tile->folderPath.c_str()) == 0) {
                stillThere = true;
                break;
            }
        }
        if (!stillThere) {
            g_tiles.erase(g_tiles.begin() + i);
            DestroyTile(tile);
        } else {
            i++;
        }
    }

    // 2. Make sure every group has its tile, in its place.
    for (const std::wstring& name : groups) {
        std::wstring folderPath = pathFor(name);
        GroupTile* tile = nullptr;
        for (GroupTile* existing : g_tiles) {
            if (_wcsicmp(existing->folderPath.c_str(), folderPath.c_str()) == 0) {
                tile = existing;
                break;
            }
        }
        TileSettings s = ReadTileSettings(folderPath);
        if (!tile) {
            CreateTile(folderPath, name, s, defView);
            continue;
        }
        int tint = ResolveTint(GetGroupSetting(folderPath, kSettingTint));
        bool layoutChanged = !currentLayoutKey.empty() && tile->layoutKey != currentLayoutKey;
        POINT layoutPos = {};
        bool haveLayoutPos = layoutChanged && !tile->dragging &&
                             ReadLayoutPosition(folderPath, currentLayoutKey, &layoutPos);
        UINT dpi = 96, dpiY = 96;
        POINT probe = {tile->rect.left + 24, tile->rect.top + 24};
        if (haveLayoutPos) {
            probe = {layoutPos.x + 24, layoutPos.y + 24};
        }
        HMONITOR monitor = MonitorFromPoint(probe, MONITOR_DEFAULTTONEAREST);
        GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpi, &dpiY);
        bool dpiChanged = !tile->dragging && (int)dpi != tile->dpi;
        bool geometryChanged = dpiChanged || tile->title != name || tile->preset != s.preset ||
                               tile->shape != s.shape || tile->ratio != s.ratio ||
                               tile->showLabel != s.showLabel ||
                               tile->labelSize != s.labelSize ||
                               tile->labelSingleLine != s.labelSingleLine;
        bool relayout = geometryChanged || (layoutChanged && !tile->dragging);
        bool labelFontChanged = tile->labelSize != s.labelSize;
        bool appearanceChanged =
            geometryChanged || tile->fill != s.fill || tile->style != s.style ||
            tile->corners != s.corners || tile->iconDensity != s.iconDensity ||
            tile->iconScale != s.iconScale || tile->labelColor != s.labelColor ||
            tile->customIconPath != s.customIconPath || tile->countMode != s.countMode ||
            tile->shadow != s.shadow || tile->hoverGlow != s.hoverGlow || tile->tint != tint;
        tile->locked = s.locked;
        tile->fill = s.fill;
        tile->style = s.style;
        tile->corners = s.corners;
        tile->iconDensity = s.iconDensity;
        tile->iconScale = s.iconScale;
        tile->labelColor = s.labelColor;
        tile->customIconPath = s.customIconPath;
        tile->countMode = s.countMode;
        tile->labelSize = s.labelSize;
        tile->labelSingleLine = s.labelSingleLine;
        tile->shadow = s.shadow;
        tile->hoverGlow = s.hoverGlow;
        tile->tint = tint;
        tile->snapToGrid = s.snapToGrid;
        tile->edgeSnap = s.edgeSnap;
        tile->smartAlign = s.smartAlign;
        tile->raiseOnUse = s.raiseOnUse;
        if (relayout) {
            // Size, shape, proportions, label, name, DPI or display layout
            // changed. Keep the tile centred on the same spot (or restore its
            // remembered place for this display layout) and update its font,
            // size and remembered place.
            RECT oldRect = tile->rect;
            int centerX, centerY;
            if (haveLayoutPos) {
                centerX = layoutPos.x + tile->width / 2;
                centerY = layoutPos.y + tile->tileH / 2;
            } else {
                centerX = (oldRect.left + oldRect.right) / 2;
                centerY = oldRect.top + tile->tileH / 2;
            }
            tile->title = name;
            tile->folderPath = folderPath;
            tile->preset = s.preset;
            tile->shape = s.shape;
            tile->ratio = s.ratio;
            tile->showLabel = s.showLabel;

            if (dpiChanged || layoutChanged || !tile->labelFont || labelFontChanged) {
                if (tile->labelFont) {
                    DeleteObject(tile->labelFont);
                }
                tile->dpi = (int)dpi;
                tile->labelFont = CreateTileLabelFont(tile->dpi, s.labelSize);
            }
            int tileW = 0, tileH = 0, width = 0, height = 0;
            if (tile->labelFont &&
                ComputeTileMetrics(s, tile->dpi, &tileW, &tileH, &width, &height)) {
                tile->tileW = tileW;
                tile->tileH = tileH;
                tile->width = width;
                tile->height = height;
                int x, y;
                if (haveLayoutPos) {
                    // Restore the saved top-left exactly. Going through the
                    // old centre would shift the tile whenever the new DPI
                    // gives it a different size.
                    x = layoutPos.x;
                    y = layoutPos.y;
                } else {
                    x = centerX - width / 2;
                    y = centerY - tileH / 2;
                }
                RECT rect = {x, y, x + width, y + height};
                ClampTilePosition(rect, &x, &y);
                POINT client = {x, y};
                MapWindowPoints(nullptr, defView, &client, 1);
                SetWindowPos(tile->hwnd, nullptr, client.x, client.y, width, height,
                             SWP_NOZORDER | SWP_NOACTIVATE);
                tile->layoutKey = currentLayoutKey;
                SaveTilePosition(tile, x, y);
            }
        } else {
            tile->layoutKey = currentLayoutKey;
        }
        // Rebuild the cached tile picture only when its apps or look changed;
        // hover and drag repaints reuse it.
        std::vector<GroupEntry> apps = ListGroupFiles(tile->folderPath);
        if (!tile->baseValid || appearanceChanged ||
            !SameGroupEntries(tile->cachedApps, apps)) {
            tile->baseValid = false;
        }
        RenderTile(tile);
    }

    // Keep the tiles above the desktop's icon list (it's a sibling window),
    // and follow Explorer's "Show desktop icons" option.
    bool iconsHidden = AreDesktopIconsHidden();
    for (GroupTile* tile : g_tiles) {
        if (!tile->hwnd) {
            continue;
        }
        bool visible = IsWindowVisible(tile->hwnd) != FALSE;
        if (iconsHidden) {
            if (visible) {
                ShowWindow(tile->hwnd, SW_HIDE);
            }
            if (g_keyboardTile) {
                ExitTileKeyboardMode();
            }
            continue;
        }
        if (!visible) {
            ShowWindow(tile->hwnd, SW_SHOWNA);
        }
        SetWindowPos(tile->hwnd, HWND_TOP, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
}

// ---- 10. Opening groups ----------------------------------------------------
//
// The icon list tells its parent window, SHELLDLL_DefView, about clicks by
// sending it WM_NOTIFY messages:
//
//   NM_CLICK         - an icon was clicked (pressed and released without
//                      dragging, so clicks that start a drag don't count)
//   LVN_ITEMACTIVATE - an icon was "activated": double-clicked, or Enter
//                      pressed. DefView opens the item when it gets this.
//
// We "subclass" DefView: put our own function in front of its message handler.
// If a group was clicked (or activated), we show our popup and don't pass the
// message on, so DefView never opens the folder window. Everything else passes
// straight through.

// Click: a single click (NM_CLICK). Activate: a double-click or Enter.
// Hover: the mouse rested on the icon (with "Open groups with: hovering").
enum class OpenReason { Click, Activate, Hover };

bool TryOpenGroup(HWND list, int index, OpenReason reason) {
    bool isClick = reason == OpenReason::Click;
    if (index < 0) {
        // Keyboard activation may not say which icon; use the focused one.
        LRESULT focused = -1;
        SendToList(list, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_FOCUSED, &focused);
        index = (int)focused;
    }
    if (index < 0) {
        return false;
    }
    if (reason != OpenReason::Hover && GetSelectedIcons(list).size() != 1) {
        return false;  // Several icons opened at once: leave it.
    }

    // Groups, and with "Open other desktop folders" turned on, any folder.
    ComPtr<IFolderView> folderView = GetDesktopFolderView();
    DesktopItem item;
    if (!folderView || !GetDesktopItem(folderView.Get(), list, index, &item) ||
        !item.isDirectory) {
        return false;  // Not a folder: let Windows open it normally.
    }
    bool isGroup = IsGroupFolder(item.path);
    if (!isGroup && !g_settings.openAnyFolder) {
        return false;
    }

    ULONGLONG now = GetTickCount64();
    HWND openPopup = g_popupWindow;
    if (reason == OpenReason::Hover && openPopup && !g_popup.closeOnLeave) {
        return false;  // A popup you clicked open stays until you're done.
    }
    if (openPopup && g_popup.folderPath == item.path) {
        if (reason == OpenReason::Hover) {
            return true;  // Already showing.
        }
        if (isClick && g_popup.closeOnLeave) {
            // It opened by hovering; clicking the group makes it stay.
            g_popup.closeOnLeave = false;
            SetForegroundWindow(openPopup);
            return true;
        }
        // This group's popup is already open. If it only just opened, this is
        // the same click arriving a second time (Windows can send both
        // NM_CLICK and LVN_ITEMACTIVATE for one click), so do nothing.
        // Otherwise it's a fresh click on the group: close the popup, like
        // clicking a Start menu folder again.
        if (now - g_popup.openedTime >= GetDoubleClickTime() && isClick) {
            PostMessageW(openPopup, WM_CLOSE, 0, 0);  // Shrinks back into the icon.
        }
        return true;
    }
    if (reason != OpenReason::Activate && item.path == g_lastClosedGroup &&
        now - g_lastClosedTime < 300) {
        // Clicking the desktop closed this group's popup a moment ago, and
        // this is that same click. Leave it closed.
        return true;
    }

    // Where's the group on screen? The popup opens beside it, and grows out
    // of its icon. LVIR_ICON asks for just the icon; LVIR_BOUNDS for the icon
    // and its label together.
    RECT iconRect = {};
    iconRect.left = LVIR_ICON;
    SendToList(list, LVM_GETITEMRECT, index, (LPARAM)&iconRect);
    MapWindowPoints(list, nullptr, (POINT*)&iconRect, 2);

    RECT itemRect = {};
    itemRect.left = LVIR_BOUNDS;
    SendToList(list, LVM_GETITEMRECT, index, (LPARAM)&itemRect);
    MapWindowPoints(list, nullptr, (POINT*)&itemRect, 2);

    ShowGroupPopup(item.path, item.name, iconRect, itemRect, isGroup,
                   reason == OpenReason::Hover);
    return true;
}

// --- Opening by hovering -----------------------------------------------------
//
// With "Open groups with: hovering", we also watch the icon list itself
// (subclassing it, like DefView). Each time the mouse moves onto a different
// icon, a timer starts; if the mouse is still on that icon when it fires, the
// group opens. Nothing happens while a mouse button is held (you might be
// dragging), or for icons that aren't groups (or folders, with "Open other
// desktop folders" on).

constexpr UINT_PTR kHoverOpenTimer = 0x5DA7;

LRESULT CALLBACK DesktopListSubclassProc(HWND list, UINT message, WPARAM wParam,
                                         LPARAM lParam, DWORD_PTR) {
    BusyScope busy;
    if (message == WM_MOUSEMOVE && g_settings.openWithHover) {
        int index = -1;
        if (!(wParam & (MK_LBUTTON | MK_RBUTTON | MK_MBUTTON))) {
            LVHITTESTINFO hit = {};
            hit.pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            LRESULT result = SendMessageW(list, LVM_HITTEST, 0, (LPARAM)&hit);
            if (result >= 0 && (hit.flags & LVHT_ONITEM)) {
                index = (int)result;
            }
        }
        if (index != g_hoverIcon) {
            g_hoverIcon = index;
            KillTimer(list, kHoverOpenTimer);
            if (index >= 0) {
                SetTimer(list, kHoverOpenTimer, g_settings.openHoverDelayMs, nullptr);
            }
        }
    } else if (message == WM_TIMER && wParam == kHoverOpenTimer) {
        KillTimer(list, kHoverOpenTimer);
        int index = g_hoverIcon;
        g_hoverIcon = -1;  // So moving back onto it later starts again.

        // Still there, with no buttons held, and the list is what's under
        // the mouse (not some window in front of it)?
        POINT cursor;
        GetCursorPos(&cursor);
        bool buttonHeld = (GetKeyState(VK_LBUTTON) | GetKeyState(VK_RBUTTON) |
                           GetKeyState(VK_MBUTTON)) & 0x8000;
        if (g_settings.openWithHover && index >= 0 && !buttonHeld &&
            WindowFromPoint(cursor) == list && GetIconUnderCursor(list) == index) {
            TryOpenGroup(list, index, OpenReason::Hover);
            g_hoverIcon = index;  // Don't start again until it moves off.
        }
        return 0;
    } else if (message == WM_SHOWWINDOW) {
        // Explorer may hide/show the icon list when "Show desktop icons" is
        // toggled; keep the tiles in step.
        RequestTilesSync();
    } else if (message == WM_KILLFOCUS) {
        // Focus went to the taskbar, another window or the popup: leave tile
        // mode so Enter/type-ahead don't keep going to the old tile later.
        if (g_keyboardTile) {
            ExitTileKeyboardMode();
        }
    } else if (message == WM_LBUTTONDOWN || message == WM_RBUTTONDOWN) {
        // Clicking the desktop returns from the tiles to the desktop icons.
        if (g_keyboardTile) {
            ExitTileKeyboardMode();
        }
    } else if (message == WM_KEYDOWN || message == WM_SYSKEYDOWN || message == WM_CHAR) {
        // Keyboard navigation of the tiles (Ctrl+F opens the global search).
        LRESULT handled = 0;
        if (HandleTileKeyboardMessage(message, wParam, &handled)) {
            return handled;
        }
    }
    return DefSubclassProc(list, message, wParam, lParam);
}

// DefView is a child window, so it doesn't get broadcast messages like
// WM_SETTINGCHANGE. Watch its top-level parent (Progman/WorkerW) for those.
LRESULT CALLBACK DesktopHostSubclassProc(HWND window, UINT message, WPARAM wParam,
                                          LPARAM lParam, DWORD_PTR) {
    BusyScope busy;
    if (message == WM_SETTINGCHANGE || message == WM_DISPLAYCHANGE) {
        RequestTilesSync();
    } else if (message == WM_KILLFOCUS) {
        if (g_keyboardTile) {
            ExitTileKeyboardMode();
        }
    } else if (message == WM_LBUTTONDOWN || message == WM_RBUTTONDOWN) {
        if (g_keyboardTile) {
            ExitTileKeyboardMode();
        }
    } else if (message == WM_KEYDOWN || message == WM_SYSKEYDOWN || message == WM_CHAR) {
        // On Windows 11 a click on an empty spot of the desktop leaves the
        // keyboard focus on Progman/WorkerW, not on the icon list, so the
        // tile keyboard navigation has to listen here as well.
        LRESULT handled = 0;
        if (HandleTileKeyboardMessage(message, wParam, &handled)) {
            return handled;
        }
    }
    return DefSubclassProc(window, message, wParam, lParam);
}

LRESULT CALLBACK DefViewSubclassProc(HWND window, UINT message, WPARAM wParam,
                                     LPARAM lParam, DWORD_PTR) {
    BusyScope busy;
    // Placing icons (section 4): requests from other threads, and the timer.
    // Registered message numbers aren't fixed, so they can't go in a
    // "switch"; plain "if"s instead.
    if (message == g_msgGetItemPosition && message) {
        auto* request = (std::shared_ptr<PositionRequest>*)lParam;
        (*request)->found = GetViewItemPosition((*request)->path, &(*request)->position);
        delete request;  // Our reference; see AskDesktopForPosition.
        return 0;
    }
    if (message == g_msgPlaceItem && message) {
        auto* request = (Placement*)lParam;
        QueuePlacement(window, request->path, request->position);
        delete request;  // See AskDesktopToPlace.
        return 0;
    }
    if (message == g_msgStopPlacing && message) {
        g_placements.clear();
        KillTimer(window, kPlacementTimer);
        if (HWND list = g_desktopList) {
            KillTimer(list, kHoverOpenTimer);  // Same thread, so allowed here.
        }
        return 0;
    }
    if (message == g_msgSyncTiles && message) {
        SyncGroupTiles();
        return 0;
    }
    if (message == g_msgStopTiles && message) {
        UnregisterSearchHotkey();
        // Unhook the message queue hook from the thread that installed it.
        if (g_desktopGetMessageHook) {
            UnhookWindowsHookEx(g_desktopGetMessageHook);
            g_desktopGetMessageHook = nullptr;
        }
        DestroyAllTiles();
        return 0;
    }
    if (message == g_msgCreateGroup && message) {
        CreateEmptyDesktopGroup();
        return 0;
    }
    if (message == WM_TIMER && wParam == kPlacementTimer) {
        ProcessPlacements(window);
        return 0;
    }
    if (message == WM_HOTKEY && (int)wParam == kSearchHotkeyId) {
        if (g_search.window) {
            SetForegroundWindow(g_search.window);
        } else {
            OpenGlobalSearch();
        }
        return 0;
    }

    if (message == WM_SETTINGCHANGE) {
        // "Show desktop icons" (ShellState), display scaling, theme, etc.:
        // re-check tile visibility and DPI.
        RequestTilesSync();
    }

    if (message == WM_KILLFOCUS && g_keyboardTile) {
        ExitTileKeyboardMode();
    }

    // Keyboard navigation of the tiles, in case DefView itself has the focus.
    if (message == WM_KEYDOWN || message == WM_SYSKEYDOWN || message == WM_CHAR) {
        LRESULT handled = 0;
        if (HandleTileKeyboardMessage(message, wParam, &handled)) {
            return handled;
        }
    }

    if (message == WM_NOTIFY) {
        NMHDR* header = (NMHDR*)lParam;
        HWND list = g_desktopList;
        if (header && header->hwndFrom == list) {
            NMITEMACTIVATE* details = (NMITEMACTIVATE*)lParam;

            if (header->code == NM_CLICK && g_settings.openWithSingleClick &&
                details->iItem >= 0) {
                // Ctrl/Shift/Alt+click are for selecting, so leave those alone.
                bool modifierHeld = details->uKeyFlags &
                                    (LVKF_CONTROL | LVKF_SHIFT | LVKF_ALT);
                if (!modifierHeld && TryOpenGroup(list, details->iItem, OpenReason::Click)) {
                    return 0;  // Handled.
                }
            }

            if (header->code == LVN_ITEMACTIVATE &&
                TryOpenGroup(list, details->iItem, OpenReason::Activate)) {
                return 0;  // Handled: don't let DefView open a folder window.
            }
        }
    }
    if (message == WM_NCDESTROY) {
        // The tiles are children of this window; forget them so nothing keeps
        // pointing at a window that's going away.
        DestroyAllTiles();
    }
    return DefSubclassProc(window, message, wParam, lParam);
}

// ---- 11. Worker thread ------------------------------------------------------

// If Explorer stopped while a group was being created, CreateGroup's note of
// the folder is still in the mod's storage. If that folder was finished (it's
// marked as a group), it only needs unhiding. Otherwise it's tidied up like a
// failed group: removed if it's empty, or unhidden if shortcuts were already
// moved into it, so they're never left out of sight.
void RecoverUnfinishedGroup() {
    std::wstring pathText = LoadStoredText(L"UnfinishedGroup");
    if (pathText.empty()) {
        return;
    }
    DeleteStoredValue(L"UnfinishedGroup");
    PCWSTR path = pathText.c_str();

    DWORD attributes = GetFileAttributesW(path);
    if (attributes == INVALID_FILE_ATTRIBUTES || !(attributes & FILE_ATTRIBUTE_DIRECTORY)) {
        return;
    }
    if (IsGroupFolder(path)) {
        RemoveAttributes(path, FILE_ATTRIBUTE_HIDDEN);
    } else {
        CleanUpFailedGroup(path);
    }
    SHChangeNotify(SHCNE_UPDATEITEM, SHCNF_PATHW | SHCNF_FLUSHNOWAIT, path, nullptr);
    Wh_Log(L"Recovered \"%s\", left unfinished when Explorer stopped", path);
}

// Forgets the stored data of groups whose folders no longer exist: deleted
// while the mod wasn't running, or emptied from the Recycle Bin. (A folder
// in the Recycle Bin still exists, so a group you restore from there is
// still a group.)
//
// Windows can open a file by its ID (OpenFileById), which tells us whether a
// folder with that ID still exists, wherever it is on the drive. Our groups
// live in the groups root (under LocalAppData), so this uses a handle to that
// folder rather than the Desktop: it works even when the Desktop is on
// another drive (for example, redirected to D:).
void ForgetDeletedGroups() {
    std::wstring groupsRoot = GetGroupsRootPath();
    HANDLE groupFolder = groupsRoot.empty() ? INVALID_HANDLE_VALUE : OpenForInfo(groupsRoot);
    if (groupFolder == INVALID_HANDLE_VALUE) {
        return;
    }
    std::wstring rootId = FileIdText(groupFolder);

    // Turns the hexadecimal digits back into an ID for OpenFileById.
    // (The parts are always in the same places: "V" + 16 digits + "F" + 32.)
    const size_t kDriveLength = 17;
    auto descriptorFor = [&](const std::wstring& id, FILE_ID_DESCRIPTOR* descriptor) {
        size_t start = kDriveLength;
        if (id.size() != kDriveLength + 1 + 32 || id[start] != L'F') {
            return false;
        }
        *descriptor = {};
        descriptor->dwSize = sizeof(*descriptor);
        descriptor->Type = ExtendedFileIdType;
        for (int i = 0; i < 16; i++) {
            std::wstring pair = id.substr(start + 1 + i * 2, 2);
            descriptor->ExtendedFileId.Identifier[i] = (BYTE)wcstoul(pair.c_str(), nullptr, 16);
        }
        return true;
    };
    // 1 = exists, 0 = doesn't, -1 = couldn't tell.
    auto exists = [&](const std::wstring& id) {
        FILE_ID_DESCRIPTOR descriptor;
        if (!descriptorFor(id, &descriptor)) {
            return -1;
        }
        HANDLE file = OpenFileById(groupFolder, &descriptor, FILE_READ_ATTRIBUTES,
                                   FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                   nullptr, FILE_FLAG_BACKUP_SEMANTICS);
        if (file != INVALID_HANDLE_VALUE) {
            CloseHandle(file);
            return 1;
        }
        DWORD error = GetLastError();
        return (error == ERROR_INVALID_PARAMETER || error == ERROR_FILE_NOT_FOUND) ? 0 : -1;
    };

    std::vector<std::wstring> gone;
    if (!rootId.empty() && exists(rootId) == 1) {
        std::wstring volume = rootId.substr(0, kDriveLength);
        std::vector<std::wstring> ids;
        {
            std::lock_guard<std::mutex> lock(g_storageLock);
            for (const auto& group : g_groupData) {
                ids.push_back(group.first);
            }
        }
        for (const std::wstring& id : ids) {
            if (id.compare(0, volume.size(), volume) == 0 && exists(id) == 0) {
                gone.push_back(id);
            }
        }
    }
    CloseHandle(groupFolder);

    for (const std::wstring& id : gone) {
        ForgetStoredGroup(id);
    }
    if (!gone.empty()) {
        Wh_Log(L"Forgot the data of %d deleted group(s)", (int)gone.size());
    }
}

//
// When Windows starts, Windhawk loads the mod before the desktop exists, so we
// keep checking every half second for up to a minute.

HANDLE g_stopEvent = nullptr;     // Signalled when the mod is being unloaded.
HANDLE g_workerThread = nullptr;

DWORD WINAPI WorkerThread(LPVOID) {
    const int maxAttempts = 120;  // 120 x 500 ms = 1 minute
    for (int attempt = 1; attempt <= maxAttempts; attempt++) {
        // Only explain failures on the last attempt, so the log isn't flooded.
        bool lastAttempt = (attempt == maxAttempts);

        HWND list = nullptr;
        switch (FindDesktopListView(&list, lastAttempt)) {
            case SearchResult::Found: {
                // Only the explorer.exe that owns the desktop gets here, so
                // only one copy of the mod does this.
                RecoverUnfinishedGroup();
                ForgetDeletedGroups();
                g_desktopList = list;
                LogDesktopIcons(list);

                // Start watching DefView for double-clicks. The window belongs
                // to another thread, which is why we need Windhawk's
                // "FromAnyThread" version of SetWindowSubclass.
                HWND defView = GetParent(list);
                if (WindhawkUtils::SetWindowSubclassFromAnyThread(
                        defView, DefViewSubclassProc, 0)) {
                    g_desktopDefView = defView;
                } else {
                    Wh_Log(L"Couldn't watch the desktop for double-clicks");
                }
                // And the icon list itself, for opening groups by hovering.
                if (!WindhawkUtils::SetWindowSubclassFromAnyThread(
                        list, DesktopListSubclassProc, 0)) {
                    Wh_Log(L"Couldn't watch the desktop for hovering");
                }
                // DefView's top-level parent gets display/ShellState broadcasts.
                HWND host = defView ? GetParent(defView) : nullptr;
                if (host && WindhawkUtils::SetWindowSubclassFromAnyThread(
                                host, DesktopHostSubclassProc, 0)) {
                    g_desktopHost = host;
                }
                RequestTilesSync();

                // Start keeping group icons up to date. Only the explorer.exe
                // that owns the desktop gets here, so only one copy runs.
                StartGroupWatcher();
                return 0;
            }
            case SearchResult::NotThisProcess:
                return 0;
            case SearchResult::NotYet:
                break;  // Keep trying.
        }

        // Wait 500 ms, but wake up immediately if the mod is being unloaded.
        if (WaitForSingleObject(g_stopEvent, 500) == WAIT_OBJECT_0) {
            return 0;
        }
    }

    Wh_Log(L"Gave up looking for the desktop after 1 minute");
    return 0;
}

void StartWorker() {
    ResetEvent(g_stopEvent);
    g_workerThread = CreateThread(nullptr, 0, WorkerThread, nullptr, 0, nullptr);
}

void StopWorker() {
    if (!g_workerThread) {
        return;
    }
    SetEvent(g_stopEvent);
    WaitForSingleObject(g_workerThread, INFINITE);
    CloseHandle(g_workerThread);
    g_workerThread = nullptr;
}

// ---- 12. Windhawk callbacks -------------------------------------------------

// Registers the popup's and settings panel's window classes, once per load.
// The names get a number that's different every time the mod loads, so a
// class left behind by an earlier load (whose message handler no longer
// exists) can never be picked up by mistake.
// Unregisters whichever of the mod's window classes actually got registered.
void UnregisterWindowClasses() {
    if (g_searchClassRegistered) {
        UnregisterClassW(g_searchClassName.c_str(), g_module);
        g_searchClassRegistered = false;
    }
    if (g_guideClassRegistered) {
        UnregisterClassW(g_guideClassName.c_str(), g_module);
        g_guideClassRegistered = false;
    }
    if (g_tileClassRegistered) {
        UnregisterClassW(g_tileClassName.c_str(), g_module);
        g_tileClassRegistered = false;
    }
    if (g_panelClassRegistered) {
        UnregisterClassW(g_panelClassName.c_str(), g_module);
        g_panelClassRegistered = false;
    }
    if (g_popupClassRegistered) {
        UnregisterClassW(g_popupClassName.c_str(), g_module);
        g_popupClassRegistered = false;
    }
    g_windowClassesRegistered = false;
}

void RegisterWindowClasses() {
    std::wstring suffix = std::to_wstring(GetTickCount64());
    g_popupClassName = L"DesktopAppGroups_Popup_" + suffix;
    g_panelClassName = L"DesktopAppGroups_Settings_" + suffix;
    g_tileClassName = L"DesktopAppGroups_Tile_" + suffix;
    g_guideClassName = L"DesktopAppGroups_Guides_" + suffix;
    g_searchClassName = L"DesktopAppGroups_Search_" + suffix;
    g_popupClassRegistered = RegisterPopupClass();
    g_panelClassRegistered = g_popupClassRegistered && RegisterPanelClass();
    g_tileClassRegistered = g_panelClassRegistered && RegisterTileClass();
    g_guideClassRegistered = g_tileClassRegistered && RegisterGuideClass();
    g_searchClassRegistered = g_guideClassRegistered && RegisterSearchClass();
    g_windowClassesRegistered = g_searchClassRegistered;
    if (!g_windowClassesRegistered) {
        Wh_Log(L"Couldn't register the mod's window classes (error %u)",
               (unsigned)GetLastError());
        UnregisterWindowClasses();  // Undo a partial registration.
    }
}

// Called first. Returning FALSE tells Windhawk to unload the mod.
BOOL Wh_ModInit() {
    Wh_Log(L"Desktop App Groups Plus: starting in explorer.exe process %u",
           (unsigned)GetCurrentProcessId());
    g_stopping.store(false);
    LoadSettings();
    g_userPrefix = CurrentUserPrefix();
    LoadRecentApps();
    LoadAllGroupsSettings();
    LoadStoredGroups();
    ApplyDesktopIconPresetIfChanged();
    RegisterPlacementMessages();

    // Remember which DLL we are, for registering the popup's window class.
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)&Wh_ModInit, &g_module);
    RegisterWindowClasses();

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) {
        return FALSE;
    }

    // Find DoDragDrop inside ole32.dll and ask Windhawk to hook it.
    HMODULE ole32 = LoadLibraryW(L"ole32.dll");
    DoDragDrop_t doDragDrop =
        ole32 ? (DoDragDrop_t)(void*)GetProcAddress(ole32, "DoDragDrop") : nullptr;
    if (!doDragDrop ||
        !WindhawkUtils::SetFunctionHook(doDragDrop, DoDragDrop_Hook, &DoDragDrop_Original)) {
        Wh_Log(L"Couldn't hook DoDragDrop");
        return FALSE;
    }

    // File Explorer integration (never fails the mod; it is simply disabled if
    // a hook or the private hive is unavailable).
    InitExplorerIntegration();

    return TRUE;
}

// Called once Windhawk has finished setting the mod up, including the hook.
// A safe place to start background work.
void Wh_ModAfterInit() {
    StartWorker();
}

// Called when the user changes a setting. Re-read settings and list the icons
// again so you can see the difference straight away.
void Wh_ModSettingsChanged() {
    bool wasInFolder = g_dataInFolder;
    StopWorker();
    LoadSettings();
    ApplyDesktopIconPresetIfChanged();
    StartWorker();

    // If "Keep group data inside the group folders" changed, have the group
    // watcher move every group's data over now. (If the watcher isn't running
    // yet, it checks every group when it starts anyway.)
    if (g_dataInFolder != wasInFolder && g_watcherThread) {
        std::wstring groupsRoot = GetGroupsRootPath();
        for (const std::wstring& group : FindAllGroups(groupsRoot)) {
            RequestGroupCheck(groupsRoot + L"\\" + group);
        }
    }
}

// Called when the mod is disabled or Explorer exits. Everything the mod set up
// must be undone here, because the mod's code is about to be removed from
// Explorer. (Windhawk removes the DoDragDrop hook for us.)
void Wh_ModUninit() {
    Wh_Log(L"Desktop App Groups Plus: stopping");
    g_stopping.store(true);
    StopWorker();
    UninitExplorerIntegration();

    // Stop watching the desktop. First clear the placing to-do list and its
    // timer: timers can only be stopped from the window's own thread, which
    // SendMessage runs this on. Forget g_desktopDefView before the sends so
    // queued messages arriving during unload are ignored.
    HWND defView = g_desktopDefView;
    g_desktopDefView = nullptr;
    if (defView) {
        SendMessageW(defView, g_msgStopPlacing, 0, 0);
        // Also unhooks the desktop message queue hook on the desktop's thread
        // and destroys the group tiles.
        SendMessageW(defView, g_msgStopTiles, 0, 0);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(defView, DefViewSubclassProc);
    }
    // Normally already unhooked by g_msgStopTiles above; this covers a
    // desktop that disappeared without that message being handled.
    if (g_desktopGetMessageHook) {
        UnhookWindowsHookEx(g_desktopGetMessageHook);
        g_desktopGetMessageHook = nullptr;
    }
    if (HWND list = g_desktopList) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(list, DesktopListSubclassProc);
        g_desktopList = nullptr;
    }
    HWND host = g_desktopHost;
    g_desktopHost = nullptr;
    if (host) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(host, DesktopHostSubclassProc);
    }

    // Close the popup if it's open. SendMessage runs this on the popup's own
    // thread, which is required for destroying a window. Closing it also ends
    // its right-click menu or colour picker, if one is open.
    if (HWND popup = g_popupWindow) {
        SendMessageW(popup, kMsgCloseNow, 0, 0);
    }
    // The search window lives on the desktop thread too.
    if (HWND search = g_search.window) {
        SendMessageW(search, WM_CLOSE, 0, 0);
    }

    // Wait for any of the mod's code that's still running to finish (see
    // "Staying safe while unloading" near the top). Usually there's none; if
    // you're mid-drag or answering a prompt, this waits until you're done.
    while (g_busyCount > 0) {
        Sleep(100);
    }

    UnregisterWindowClasses();

    // Stop the watcher last, since the popup can send it requests.
    StopGroupWatcher();

    // Nothing's drawing text any more.
    ReleaseTextFactories();

    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
}
