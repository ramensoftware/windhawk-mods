// ==WindhawkMod==
// @id              desktop-app-groups-liquid
// @name            Desktop App Groups Liquid
// @description     Lightweight, stutter-free desktop icon groups with a real Liquid Glass popup: drag one icon onto another to group them
// @description:it-IT  Gruppi di icone desktop leggeri e senza scatti, con popup Liquid Glass vero: trascina un'icona sull'altra per raggrupparle
// @version         1.0.0
// @author          Lucamar99
// @github          https://github.com/Lucamar99
// @homepage        https://github.com/Lucamar99/desktop-app-groups-liquid
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -luuid -lole32 -lshell32 -lshlwapi -lcomctl32 -lgdi32 -lmsimg32 -ldwmapi -lshcore -ladvapi32 -luser32 -lcomdlg32 -ld2d1 -ldwrite
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Desktop App Groups Liquid

**Lightweight and stutter-free.** Group your desktop icons into folders
that open in a smooth popup beside the group, like Start menu folders --
with a real Liquid Glass material, search across all groups, and themes.
Drag one app onto another to make a group, then click the group (or just
hover over it) to open it. Your other desktop folders can open in the
same popup too.

This is a fork of
[Desktop App Groups](https://github.com/Markc719/desktop-app-groups) by
Markc719 (MIT). It exists because the original's popup animation could
stutter: every animation frame redrew the whole popup pixel by pixel in
software and rescaled the full image from scratch. This fork keeps the
same groups-as-folders model and fixes the performance first, then adds
the Liquid Glass material and the extra features below.

![A group open in the Liquid Glass popup, with the live wallpaper showing through the clear centre and refracting at the rim](https://raw.githubusercontent.com/Lucamar99/desktop-app-groups-liquid/main/screenshots/popup.png)

![Group icons on the desktop in the Liquid Glass icon style](https://raw.githubusercontent.com/Lucamar99/desktop-app-groups-liquid/main/screenshots/group-icons.png)

![The gear settings panel in frosted Regular glass, with small text readable over the wallpaper](https://raw.githubusercontent.com/Lucamar99/desktop-app-groups-liquid/main/screenshots/settings.png)

## Lightweight, no stutter

- The popup frame is rendered once and cached for the whole open/close
  animation; frames only scale and fade the finished image instead of
  redrawing every icon, label and shadow each time.
- Visible icons and labels (plus one extra row) are preloaded before the
  animation starts, so nothing loads mid-animation.
- Text and symbol masks are cached; blending and scaling use fast paths
  with reused buffers and no per-frame allocations.
- In internal micro-benchmarks of the changed drawing code, image
  scaling measured about 2.8x faster and popup-style painting about
  1.7-1.8x faster than the original code paths. The bigger win in
  practice is the cached frame: the animation itself does almost no
  drawing work.
- One self-contained file, no extra processes, no background service.
  The mod only runs inside Explorer, like the original.

## Liquid Glass, done properly

The default theme is a Liquid Glass material modelled on Apple's design
guidance:

- **Real refraction at the rim.** Just before the popup opens, the
  background behind it is captured in memory and bent at the rim like a
  lens, with a fresnel rim light, a specular highlight that follows the
  mouse, and colours sampled from your actual wallpaper.
- **Clear centre, live background.** The middle of the popup is clear
  glass with a light adaptive dimming, so the real background shows
  through sharp and keeps moving -- video, animated wallpapers and
  windows behind the popup stay alive inside the glass.
- **Regular glass where you read.** The gear settings panel uses the
  frosted Regular variant with a stronger adaptive veil, so small text
  stays readable over any background. The search window sits in between.
- **Materialize, don't fade.** Opening modulates the lensing itself
  (the Liquid Apple animation morphs from the group icon with a gel-like
  flex and a glow from the icon), and the material adapts its shadow,
  veil and highlights to how busy the background is.
- An intensity setting (light / medium / strong) controls the lens bend,
  chromatic fringe and rim light.

**Privacy:** the background capture exists only in memory while a popup,
panel or search window is open. It is never saved to disk, logged or
sent anywhere, and it is freed when the window closes. If the capture
fails, or Windows transparency is off, the mod falls back to a frosted
acrylic look; high contrast themes never use refraction.

## What's different from Desktop App Groups

- **Performance:** cached animation frames, preloaded icons, cached
  masks, faster blending/scaling (see above).
- **Themes:** Liquid Glass (default), Automatic (the classic look), Dark
  glass, Light glass, Solid, Neon outline and Gradient, plus a popup
  corner-radius setting. Group colours are respected; themes never apply
  with a high contrast theme.
- **10 group icon styles:** Liquid Glass (default, layered like Apple's
  app icons), Liquid Glass clear, Liquid Glass dark, Classic, Dark
  glass, Circle, Full colour, Neon outline, Stack and Glass folder,
  with an optional app-count badge (on by default).
- **5 opening animations:** Liquid Apple (default), Grow from the icon,
  Spring, Soft fade and Morph from the icon. Closing plays them in
  reverse; Windows' reduced-motion setting is respected.
- **Search across all groups:** press Ctrl+F on the desktop or in an
  open popup, type, and launch with Enter. Recent apps show first when
  the box is empty. An optional global hotkey (Ctrl+Alt+Space, off by
  default) opens the search from anywhere.
- **Group actions** in the gear panel: duplicate a group, dissolve it
  back onto the desktop (with confirmation), or add files with a picker.

Everything else works as in the original: create groups by dragging,
click/double-click/hover to open, scroll big groups, icon grid or list
view, add apps by dropping, rearrange inside the popup, drag an app out
to remove it, rename, shell context menus, per-group colours and
settings, and other desktop folders in the same popup if you turn that
on. The interface is translated into the same 14 languages as the
original; the new settings and search/actions strings are currently in
English and Italian, with English shown for other languages.

## Migrating from Desktop App Groups

**Do not keep both mods enabled at the same time** -- they would both
try to manage the same groups. Your groups themselves are ordinary
folders on the desktop, so they carry over:

1. In the original Desktop App Groups, turn on "Keep group data inside
   the group folders (for syncing)" in its Settings tab, and wait a few
   seconds. This moves each group's app order, settings and group
   status into the hidden `desktop.ini` inside its folder.
2. Disable the original mod (don't uninstall it yet, so you can go
   back).
3. Install and enable Desktop App Groups Liquid, then turn on the same
   "Keep group data inside the group folders" setting in its Settings
   tab. Your groups are recognised with their order and settings.
4. Re-apply any general settings you had changed (open with, hover
   times, rows, and so on): a new mod starts from its own defaults,
   which here are the Liquid Glass theme, Liquid Apple animation and
   Liquid Glass icon style.
5. Once everything looks right, you can uninstall the original. To roll
   back instead, disable this mod and re-enable the original; the group
   data is still in the folders.

## How groups are stored

A group is an ordinary folder on your desktop with your shortcuts in it,
so if you uninstall the mod, nothing is lost. Inside it are two hidden
files that Windows needs to show the group's icon: the icon itself and a
`desktop.ini` that points to it.

Each group's own data (that it's a group, your app order and the group's
own settings) is kept in Windhawk's storage on this PC by default. With
"Keep group data inside the group folders" on, it is kept in each
group's `desktop.ini` instead, so it travels with the folder when your
desktop is synced, copied or backed up -- at the cost of the mod writing
that file whenever you rearrange a group or change its settings, and the
data staying in the folders if you uninstall. Changing the setting moves
existing groups' data over.

## Uninstalling

Groups are normal folders, so they stay on your desktop with your
shortcuts in them, keeping their last group icon and the hidden
`desktop.ini` and `group-icon-....ico` files. To turn a group back into
a plain folder, move the shortcuts out and delete the folder, or restore
the default folder icon in Properties > Customize > Change Icon, then
delete `desktop.ini` and the `group-icon-....ico` file inside it (with
hidden items shown in File Explorer).

## Tips

- Ctrl+click a group to select it without opening it. Right-click it for
  the usual folder menu, including Open to see it as a normal folder.
- Ctrl+Z on the desktop undoes creating or renaming a group.
- With "Auto arrange icons" turned on (right-click the desktop, then
  View), Windows decides where icons go, so new groups appear in the
  next free spot.
- Some installers put shortcuts on the shared Public desktop, for all
  users. Moving one of those into a group needs administrator
  permission, and Windows will ask for it.
- If Liquid Glass text is hard to read over a very busy background,
  raise "Background colour strength" or lower the Liquid Glass
  intensity.

## Credits and license

Fork of [Desktop App Groups](https://github.com/Markc719/desktop-app-groups)
by Markc719, used under the MIT license; the original mod's design,
group model and most of its code are his. Liquid Glass material and
performance work, themes, icon styles, animations, search and group
actions were added in this fork. Liquid Glass is a design language by
Apple; this mod is an independent implementation for Windows and is not
affiliated with Apple.

Made for Windows 11.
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
- popupTheme: liquid
  $name: "Popup theme"
  $name:it-IT: "Tema del popup"
  $description: "Liquid Glass (the default) refracts the real background at the rim like a lens (captured in memory just before the popup opens, never saved), while the clear centre lets the live background show through sharp and moving; the settings panel uses a frosted Regular variant so small text stays readable. Automatic keeps the classic look and follows the blurred-background setting below. The other glass themes always use blur (when Windows transparency is on). The background colour strength controls how much colour and dimming lies over the glass. Solid, Neon and Gradient are opaque and ignore the blur settings. Themes never apply with a high contrast theme. Changing theme while a popup is open takes full effect the next time it opens."
  $description:it-IT: "Liquid Glass (predefinito) rifrange lo sfondo vero sul bordo come una lente (catturato in memoria un attimo prima che il popup si apra, mai salvato), mentre il centro limpido lascia vedere lo sfondo vivo nitido e in movimento; il pannello impostazioni usa la variante smerigliata Regular così il testo piccolo resta leggibile. Automatico mantiene l'aspetto classico e segue l'impostazione dello sfondo sfocato qui sotto. Gli altri temi glass usano sempre la sfocatura (se la trasparenza di Windows è attiva). L'intensità del colore di sfondo decide quanto colore e oscuramento si stendono sopra il vetro. Solido, Neon e Gradiente sono opachi e ignorano le impostazioni di sfocatura. I temi non si applicano mai con un tema a contrasto elevato. Cambiando tema a popup aperto, l'effetto completo si vede alla prossima apertura."
  $options:
  - auto: "Automatic (classic)"
  - liquid: "Liquid Glass"
  - darkGlass: "Dark glass"
  - lightGlass: "Light glass"
  - solid: "Solid"
  - neon: "Neon outline"
  - gradient: "Gradient"
  $options:it-IT:
  - auto: "Automatico (classico)"
  - liquid: "Liquid Glass"
  - darkGlass: "Glass scuro"
  - lightGlass: "Glass chiaro"
  - solid: "Solido"
  - neon: "Neon / contorno"
  - gradient: "Gradiente"
- liquidIntensity: medium
  $name: "Liquid Glass intensity"
  $name:it-IT: "Intensità Liquid Glass"
  $description: "How strong the Liquid Glass refraction is: how much the rim bends the background, the chromatic fringe and the rim light. Only applies to the Liquid Glass theme. If text is hard to read over a busy background, also raise the background colour strength above."
  $description:it-IT: "Quanto è forte la rifrazione del Liquid Glass: quanto il bordo piega lo sfondo, la frangia cromatica e la luce sul contorno. Vale solo per il tema Liquid Glass. Se il testo si legge male su uno sfondo carico, alza anche l'intensità del colore di sfondo qui sopra."
  $options:
  - light: "Light"
  - medium: "Medium"
  - strong: "Strong"
  $options:it-IT:
  - light: "Leggera"
  - medium: "Media"
  - strong: "Forte"
- popupCornerRadius: medium
  $name: "Popup corner radius"
  $name:it-IT: "Raggio angoli del popup"
  $description: "How rounded the popup, settings panel and search window corners and borders are."
  $description:it-IT: "Quanto sono arrotondati angoli e bordi di popup, pannello impostazioni e finestra di ricerca."
  $options:
  - small: "Small"
  - medium: "Medium"
  - large: "Large"
  $options:it-IT:
  - small: "Piccolo"
  - medium: "Medio"
  - large: "Grande"
- showAppCount: true
  $name: "App count badge on group icons"
  $name:it-IT: "Contatore app sulle icone dei gruppi"
  $description: "Shows a small badge with the number of apps at the bottom-right of each group's desktop icon."
  $description:it-IT: "Mostra un piccolo badge col numero di app in basso a destra sull'icona desktop di ogni gruppo."
- searchHotkey: false
  $name: "Global search hotkey (Ctrl+Alt+Space)"
  $name:it-IT: "Scorciatoia globale di ricerca (Ctrl+Alt+Spazio)"
  $description: "Opens the search across all groups from anywhere. Ctrl+F on the desktop always works, with or without this. If another program already uses Ctrl+Alt+Space, the hotkey simply won't register."
  $description:it-IT: "Apre la ricerca in tutti i gruppi da ovunque. Ctrl+F sul desktop funziona sempre, con o senza questa opzione. Se un altro programma usa già Ctrl+Alt+Spazio, la scorciatoia semplicemente non si registra."
- groupIconStyle: liquid
  $name: "Group icon style"
  $name:it-IT: "Stile icona dei gruppi"
  $description: "How each group's icon looks on the desktop. Changing it redraws every group icon. The app-count badge and the group's colour still apply where they make sense."
  $description:it-IT: "Come appare sul desktop l'icona di ogni gruppo. Cambiandolo, tutte le icone dei gruppi vengono ridisegnate. Il contatore app e il colore del gruppo restano applicati dove ha senso."
  $options:
  - classic: "Classic"
  - liquid: "Liquid Glass"
  - liquidClear: "Liquid Glass clear"
  - liquidDark: "Liquid Glass dark"
  - darkGlass: "Dark glass"
  - circle: "Circle"
  - tint: "Full colour"
  - neon: "Neon outline"
  - stack: "Stack"
  - folder: "Glass folder"
  $options:it-IT:
  - classic: "Classica"
  - liquid: "Liquid Glass"
  - liquidClear: "Liquid Glass chiaro"
  - liquidDark: "Liquid Glass scuro"
  - darkGlass: "Glass scuro"
  - circle: "Cerchio"
  - tint: "Tinta piena"
  - neon: "Neon / contorno"
  - stack: "Pila"
  - folder: "Cartella vetro"
- openAnimation: liquidApple
  $name: "Opening animation"
  $name:it-IT: "Animazione di apertura"
  $description: "How the popup opens (closing plays it in reverse). Grow is the classic one; Spring overshoots a little and settles; Soft fade fades in with a slight rise; Morph expands from the group's icon with the contents fading in; Liquid Apple morphs from the icon shape with a gel-like flex, growing lensing and a glow from the icon. The animation length setting still controls the timing."
  $description:it-IT: "Come si apre il popup (la chiusura la riproduce a ritroso). Cresce dall'icona è quella classica; Spring elastica supera di poco la dimensione finale e si assesta; Dissolvenza morbida sfuma salendo leggermente; Morph si espande dall'icona del gruppo con i contenuti che sfumano dentro; Liquid Apple fa il morph dalla forma dell'icona con flex gel, lente che cresce e bagliore dall'icona. La durata resta quella dell'impostazione apposita."
  $options:
  - grow: "Grow from the icon"
  - spring: "Spring"
  - fade: "Soft fade"
  - morph: "Morph from the icon"
  - liquidApple: "Liquid Apple"
  $options:it-IT:
  - grow: "Cresce dall'icona"
  - spring: "Spring elastica"
  - fade: "Dissolvenza morbida"
  - morph: "Morph dall'icona"
  - liquidApple: "Liquid Apple"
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
  $description: "Off (recommended): each group's app order, its own settings and its group status are kept in Windhawk's storage on this PC. On: they're kept in the hidden desktop.ini file inside each group instead, so they go with the folder when your desktop is synced (for example by OneDrive), copied or backed up, and the folders are still groups on another PC or after reinstalling the mod. Side effects of turning it on: the mod writes to that file every time you rearrange a group or change its settings, so syncing services upload it again each time; and the data stays in the folders if you uninstall the mod. Changing this moves your existing groups' data over."
  $description:de-DE: "Aus (empfohlen): Reihenfolge, eigene Einstellungen und Gruppenstatus jeder Gruppe werden im Windhawk-Speicher auf diesem PC abgelegt. Ein: Sie werden stattdessen in der versteckten Datei desktop.ini in jeder Gruppe gespeichert. So wandern sie mit dem Ordner, wenn der Desktop synchronisiert (etwa mit OneDrive), kopiert oder gesichert wird, und die Ordner bleiben auch auf einem anderen PC oder nach einer Neuinstallation des Mods Gruppen. Nebenwirkungen: Der Mod schreibt bei jedem Umordnen oder Ändern der Einstellungen in diese Datei, sodass Synchronisierungsdienste sie jedes Mal neu hochladen; und die Daten bleiben nach dem Deinstallieren des Mods in den Ordnern. Beim Umschalten werden die Daten vorhandener Gruppen übertragen."
  $description:es-ES: "Desactivado (recomendado): el orden, la configuración propia y el estado de grupo de cada grupo se guardan en el almacenamiento de Windhawk en este PC. Activado: se guardan en el archivo oculto desktop.ini de cada grupo, de modo que viajan con la carpeta cuando el escritorio se sincroniza (por ejemplo con OneDrive), se copia o se respalda, y las carpetas siguen siendo grupos en otro PC o tras reinstalar el mod. Efectos al activarlo: el mod escribe en ese archivo cada vez que reorganizas un grupo o cambias su configuración, por lo que los servicios de sincronización lo vuelven a subir cada vez; y los datos permanecen en las carpetas si desinstalas el mod. Al cambiar esta opción se trasladan los datos de los grupos existentes."
  $description:fr-FR: "Désactivé (recommandé) : l'ordre, les paramètres propres et le statut de groupe de chaque groupe sont conservés dans le stockage de Windhawk sur ce PC. Activé : ils sont conservés dans le fichier caché desktop.ini de chaque groupe, et suivent donc le dossier quand le bureau est synchronisé (par exemple avec OneDrive), copié ou sauvegardé ; les dossiers restent des groupes sur un autre PC ou après réinstallation du mod. Effets secondaires : le mod écrit dans ce fichier chaque fois que vous réorganisez un groupe ou changez ses paramètres, si bien que les services de synchronisation le renvoient à chaque fois ; et les données restent dans les dossiers si vous désinstallez le mod. Changer ce réglage déplace les données des groupes existants."
  $description:it-IT: "Disattivato (consigliato): l'ordine, le impostazioni proprie e lo stato di gruppo di ogni gruppo sono conservati nell'archivio di Windhawk su questo PC. Attivato: sono conservati nel file nascosto desktop.ini di ogni gruppo, quindi seguono la cartella quando il desktop viene sincronizzato (ad esempio con OneDrive), copiato o salvato, e le cartelle restano gruppi su un altro PC o dopo aver reinstallato la mod. Effetti collaterali: la mod scrive in quel file ogni volta che riordini un gruppo o ne cambi le impostazioni, quindi i servizi di sincronizzazione lo ricaricano ogni volta; e i dati restano nelle cartelle se disinstalli la mod. Cambiando questa opzione i dati dei gruppi esistenti vengono spostati."
  $description:ja-JP: "オフ (推奨): 各グループの並び順、独自の設定、グループであることは、この PC の Windhawk のストレージに保存されます。オン: 代わりに各グループ内の隠しファイル desktop.ini に保存されるため、デスクトップを同期 (OneDrive など)、コピー、バックアップしたときにフォルダーと一緒に移動し、別の PC や mod の再インストール後もグループのままになります。オンにした場合の影響: グループを並べ替えたり設定を変えたりするたびに mod がこのファイルに書き込むため、同期サービスが毎回アップロードし直します。また、mod をアンインストールしてもデータはフォルダーに残ります。この設定を変えると、既存のグループのデータが移動されます。"
  $description:ko-KR: "끔(권장): 각 그룹의 앱 순서, 자체 설정, 그룹 여부는 이 PC의 Windhawk 저장소에 보관됩니다. 켬: 대신 각 그룹 안의 숨김 파일 desktop.ini에 보관되므로, 바탕 화면을 동기화(예: OneDrive), 복사, 백업할 때 폴더와 함께 이동하고 다른 PC나 모드를 다시 설치한 뒤에도 그룹으로 남습니다. 켰을 때의 부작용: 그룹을 다시 정렬하거나 설정을 바꿀 때마다 모드가 이 파일에 쓰므로 동기화 서비스가 매번 다시 업로드합니다. 또한 모드를 제거해도 데이터가 폴더에 남습니다. 이 설정을 바꾸면 기존 그룹의 데이터가 옮겨집니다."
  $description:nl-NL: "Uit (aanbevolen): de volgorde, eigen instellingen en groepsstatus van elke groep worden bewaard in de opslag van Windhawk op deze pc. Aan: ze worden in plaats daarvan bewaard in het verborgen bestand desktop.ini in elke groep, zodat ze met de map meegaan als je bureaublad wordt gesynchroniseerd (bijvoorbeeld met OneDrive), gekopieerd of geback-upt, en de mappen ook op een andere pc of na het opnieuw installeren van de mod groepen blijven. Bijwerkingen: de mod schrijft naar dat bestand telkens als je een groep herschikt of de instellingen wijzigt, dus synchronisatiediensten uploaden het elke keer opnieuw; en de gegevens blijven in de mappen als je de mod verwijdert. Als je dit wijzigt, worden de gegevens van bestaande groepen overgezet."
  $description:pl-PL: "Wyłączone (zalecane): kolejność, własne ustawienia i status grupy są przechowywane w magazynie Windhawk na tym komputerze. Włączone: są przechowywane w ukrytym pliku desktop.ini w każdej grupie, więc przenoszą się z folderem, gdy pulpit jest synchronizowany (np. przez OneDrive), kopiowany lub archiwizowany, a foldery pozostają grupami na innym komputerze lub po ponownej instalacji moda. Skutki uboczne: mod zapisuje ten plik przy każdej zmianie kolejności lub ustawień grupy, więc usługi synchronizacji za każdym razem wysyłają go ponownie; a dane zostają w folderach po odinstalowaniu moda. Zmiana tej opcji przenosi dane istniejących grup."
  $description:pt-BR: "Desativado (recomendado): a ordem, as configurações próprias e o status de grupo de cada grupo ficam no armazenamento do Windhawk neste PC. Ativado: ficam no arquivo oculto desktop.ini dentro de cada grupo, então acompanham a pasta quando a área de trabalho é sincronizada (por exemplo pelo OneDrive), copiada ou salva em backup, e as pastas continuam sendo grupos em outro PC ou depois de reinstalar o mod. Efeitos colaterais: o mod grava nesse arquivo toda vez que você reorganiza um grupo ou muda as configurações dele, então os serviços de sincronização o enviam de novo a cada vez; e os dados ficam nas pastas se você desinstalar o mod. Mudar esta opção transfere os dados dos grupos existentes."
  $description:ru-RU: "Выключено (рекомендуется): порядок, собственные настройки и признак группы хранятся в хранилище Windhawk на этом ПК. Включено: они хранятся в скрытом файле desktop.ini внутри каждой группы, поэтому переносятся вместе с папкой при синхронизации рабочего стола (например, через OneDrive), копировании или резервном копировании, и папки остаются группами на другом ПК или после переустановки мода. Побочные эффекты: мод записывает этот файл при каждом изменении порядка или настроек группы, поэтому службы синхронизации каждый раз загружают его заново; а данные остаются в папках после удаления мода. При изменении этого параметра данные существующих групп переносятся."
  $description:tr-TR: "Kapalı (önerilir): her grubun uygulama sırası, kendi ayarları ve grup durumu bu bilgisayardaki Windhawk depolamasında tutulur. Açık: bunun yerine her grubun içindeki gizli desktop.ini dosyasında tutulur; böylece masaüstünüz eşitlendiğinde (örneğin OneDrive ile), kopyalandığında veya yedeklendiğinde klasörle birlikte taşınır ve klasörler başka bir bilgisayarda ya da modu yeniden yükledikten sonra da grup olarak kalır. Yan etkileri: bir grubu her yeniden düzenlediğinizde veya ayarlarını değiştirdiğinizde mod bu dosyaya yazar, bu yüzden eşitleme hizmetleri onu her seferinde yeniden yükler; ayrıca modu kaldırsanız da veriler klasörlerde kalır. Bu ayarı değiştirmek mevcut grupların verilerini taşır."
  $description:uk-UA: "Вимкнено (рекомендовано): порядок, власні налаштування й ознака групи зберігаються в сховищі Windhawk на цьому ПК. Увімкнено: вони зберігаються в прихованому файлі desktop.ini всередині кожної групи, тому переносяться разом із папкою під час синхронізації робочого столу (наприклад, через OneDrive), копіювання чи резервного копіювання, і папки лишаються групами на іншому ПК або після перевстановлення мода. Побічні ефекти: мод записує цей файл щоразу, коли ви змінюєте порядок чи налаштування групи, тож служби синхронізації щоразу завантажують його знову; а дані лишаються в папках після видалення мода. Зміна цього параметра переносить дані наявних груп."
  $description:zh-CN: "关闭（推荐）：每个组的应用顺序、自身设置和组状态保存在此电脑上的 Windhawk 存储中。开启：改为保存在每个组内的隐藏文件 desktop.ini 中，因此在桌面同步（例如通过 OneDrive）、复制或备份时会随文件夹一起移动，并且在另一台电脑上或重新安装本模组后，这些文件夹仍然是组。开启后的副作用：每次重新排列组或更改其设置时，模组都会写入该文件，因此同步服务每次都会重新上传；卸载模组后数据也会留在文件夹中。更改此设置会迁移现有组的数据。"
  $description:zh-TW: "關閉（建議）：每個群組的應用程式順序、自身設定和群組狀態保存在這台電腦的 Windhawk 儲存空間中。開啟：改為保存在每個群組內的隱藏檔案 desktop.ini 中，因此在桌面同步（例如透過 OneDrive）、複製或備份時會隨資料夾一起移動，而且在另一台電腦上或重新安裝此模組後，這些資料夾仍然是群組。開啟後的副作用：每次重新排列群組或變更其設定時，模組都會寫入該檔案，因此同步服務每次都會重新上傳；解除安裝模組後資料也會留在資料夾中。變更此設定會移轉現有群組的資料。"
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
#include <cstdint>  // frame-cache hash
#include <cmath>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <string>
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
    Count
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
     }},
};

std::atomic<int> g_languageIndex{0};  // Which row of kTranslations.

PCWSTR Tr(Text text) {
    return kTranslations[g_languageIndex].texts[(int)text];
}

// Strings for the new features. Italian and English only for
// now; every other language gets English (the settings page says so too
// by only carrying English and Italian names for the new settings).
bool IsItalian() {
    return wcscmp(kTranslations[g_languageIndex.load()].language, L"it") == 0;
}
PCWSTR Tr2(PCWSTR english, PCWSTR italian) {
    return IsItalian() ? italian : english;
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

// Popup themes. Automatic is the classic look.
// Liquid refracts a captured backdrop (see section 8).
enum class PopupTheme { Auto, Liquid, DarkGlass, LightGlass, Solid, Neon, Gradient };

// How a group's desktop icon is drawn.
enum class GroupIconStyle {
    Classic, Liquid, DarkGlass, Circle, Tint, Neon, Stack, Folder,
    // Apple-style clear/dark Liquid Glass icon variants.
    LiquidClear, LiquidDark
};

// How the popup opens (closing plays it in reverse).
enum class OpenAnimation { Grow, Spring, Fade, Morph, LiquidApple };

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
    PopupTheme popupTheme;
    int cornerRadius;       // 0 small, 1 medium, 2 large.
    bool showAppCount;      // Badge on group icons.
    bool searchHotkey;      // Global Ctrl+Alt+Space.
    GroupIconStyle groupIconStyle;
    OpenAnimation openAnimation;
    int liquidIntensity;            // 0 light, 1 medium, 2 strong.
} g_settings;

// Whether each group's data is kept in its desktop.ini (true) or in
// Windhawk's storage (false). See section 5. "atomic" because the group
// watcher thread reads it too.
std::atomic<bool> g_dataInFolder{false};

void LoadSettings() {
    // Text settings must be freed after reading them.
    PCWSTR trigger = Wh_GetStringSetting(L"groupTrigger");
    if (wcscmp(trigger, L"shift") == 0) {
        g_settings.trigger = GroupTrigger::Shift;
    } else if (wcscmp(trigger, L"always") == 0) {
        g_settings.trigger = GroupTrigger::Always;
    } else {
        g_settings.trigger = GroupTrigger::Hover;
    }
    Wh_FreeStringSetting(trigger);

    g_settings.hoverDelayMs = Wh_GetIntSetting(L"hoverDelay");
    if (g_settings.hoverDelayMs < 0) {
        g_settings.hoverDelayMs = 0;
    }

    // Booleans come back from Windhawk as 0 or 1.
    // With "hover", a single click opens groups too.
    PCWSTR openWith = Wh_GetStringSetting(L"openWith");
    g_settings.openWithSingleClick = wcscmp(openWith, L"double") != 0;
    g_settings.openWithHover = wcscmp(openWith, L"hover") == 0;
    Wh_FreeStringSetting(openWith);
    g_settings.openHoverDelayMs = std::max(50, Wh_GetIntSetting(L"openHoverDelay"));
    g_settings.openAnyFolder = Wh_GetIntSetting(L"openAnyFolder") != 0;

    g_settings.blurredPopup = Wh_GetIntSetting(L"blurredPopup") != 0;
    g_settings.popupOpacity = std::clamp(Wh_GetIntSetting(L"popupOpacity"), 0, 100);
    g_settings.openMilliseconds = std::clamp(Wh_GetIntSetting(L"animationDuration"), 50, 2000);
    g_settings.maxIconRows = std::clamp(Wh_GetIntSetting(L"maxIconRows"), 1, 30);
    g_settings.maxListRows = std::clamp(Wh_GetIntSetting(L"maxListRows"), 1, 60);

    PCWSTR language = Wh_GetStringSetting(L"language");
    g_languageIndex = FindLanguage(language);
    Wh_FreeStringSetting(language);
    g_settings.animatePopup = Wh_GetIntSetting(L"animatePopup") != 0;
    g_dataInFolder = Wh_GetIntSetting(L"groupDataInFolder") != 0;

    // Theme settings. Unknown/missing values fall back to the defaults.
    PCWSTR theme = Wh_GetStringSetting(L"popupTheme");
    if (wcscmp(theme, L"liquid") == 0) {
        g_settings.popupTheme = PopupTheme::Liquid;
    } else if (wcscmp(theme, L"darkGlass") == 0) {
        g_settings.popupTheme = PopupTheme::DarkGlass;
    } else if (wcscmp(theme, L"lightGlass") == 0) {
        g_settings.popupTheme = PopupTheme::LightGlass;
    } else if (wcscmp(theme, L"solid") == 0) {
        g_settings.popupTheme = PopupTheme::Solid;
    } else if (wcscmp(theme, L"neon") == 0) {
        g_settings.popupTheme = PopupTheme::Neon;
    } else if (wcscmp(theme, L"gradient") == 0) {
        g_settings.popupTheme = PopupTheme::Gradient;
    } else {
        g_settings.popupTheme = PopupTheme::Liquid;
    }
    Wh_FreeStringSetting(theme);
    PCWSTR radius = Wh_GetStringSetting(L"popupCornerRadius");
    g_settings.cornerRadius = wcscmp(radius, L"small") == 0   ? 0
                              : wcscmp(radius, L"large") == 0 ? 2
                                                              : 1;
    Wh_FreeStringSetting(radius);
    g_settings.showAppCount = Wh_GetIntSetting(L"showAppCount") != 0;
    g_settings.searchHotkey = Wh_GetIntSetting(L"searchHotkey") != 0;

    // Icon/animation settings, same fall-back-to-default rule.
    PCWSTR iconStyle = Wh_GetStringSetting(L"groupIconStyle");
    if (wcscmp(iconStyle, L"liquid") == 0) {
        g_settings.groupIconStyle = GroupIconStyle::Liquid;
    } else if (wcscmp(iconStyle, L"darkGlass") == 0) {
        g_settings.groupIconStyle = GroupIconStyle::DarkGlass;
    } else if (wcscmp(iconStyle, L"circle") == 0) {
        g_settings.groupIconStyle = GroupIconStyle::Circle;
    } else if (wcscmp(iconStyle, L"tint") == 0) {
        g_settings.groupIconStyle = GroupIconStyle::Tint;
    } else if (wcscmp(iconStyle, L"neon") == 0) {
        g_settings.groupIconStyle = GroupIconStyle::Neon;
    } else if (wcscmp(iconStyle, L"stack") == 0) {
        g_settings.groupIconStyle = GroupIconStyle::Stack;
    } else if (wcscmp(iconStyle, L"folder") == 0) {
        g_settings.groupIconStyle = GroupIconStyle::Folder;
    } else if (wcscmp(iconStyle, L"liquidClear") == 0) {
        g_settings.groupIconStyle = GroupIconStyle::LiquidClear;
    } else if (wcscmp(iconStyle, L"liquidDark") == 0) {
        g_settings.groupIconStyle = GroupIconStyle::LiquidDark;
    } else {
        g_settings.groupIconStyle = GroupIconStyle::Liquid;
    }
    Wh_FreeStringSetting(iconStyle);
    PCWSTR animation = Wh_GetStringSetting(L"openAnimation");
    if (wcscmp(animation, L"spring") == 0) {
        g_settings.openAnimation = OpenAnimation::Spring;
    } else if (wcscmp(animation, L"fade") == 0) {
        g_settings.openAnimation = OpenAnimation::Fade;
    } else if (wcscmp(animation, L"morph") == 0) {
        g_settings.openAnimation = OpenAnimation::Morph;
    } else if (wcscmp(animation, L"liquidApple") == 0) {
        g_settings.openAnimation = OpenAnimation::LiquidApple;
    } else {
        g_settings.openAnimation = OpenAnimation::LiquidApple;
    }
    Wh_FreeStringSetting(animation);
    PCWSTR intensity = Wh_GetStringSetting(L"liquidIntensity");
    g_settings.liquidIntensity = wcscmp(intensity, L"light") == 0    ? 0
                                 : wcscmp(intensity, L"strong") == 0 ? 2
                                                                     : 1;
    Wh_FreeStringSetting(intensity);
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
UINT g_msgSyncHotkey = 0;       // (Un)register the search hotkey (DefView).
UINT g_msgSettingsChanged = 0;  // Repaint open windows (their own thread).
// Timer/hotkey IDs differ from Desktop App Groups', so enabling both mods
// by mistake can't make one swallow the other's timers.
constexpr UINT_PTR kPlacementTimer = 0x4C51;  // An unusual number, to avoid
                                              // clashing with DefView's timers.

// Message names carry this mod's id: RegisterWindowMessageW names are
// system-wide, and sharing the original mod's names would let the two
// mods handle (and delete) each other's requests.
void RegisterModMessages() {
    g_msgGetItemPosition =
        RegisterWindowMessageW(L"desktop-app-groups-liquid_GetItemPosition");
    g_msgPlaceItem = RegisterWindowMessageW(L"desktop-app-groups-liquid_PlaceItem");
    g_msgStopPlacing =
        RegisterWindowMessageW(L"desktop-app-groups-liquid_StopPlacing");
    g_msgSyncHotkey = RegisterWindowMessageW(L"desktop-app-groups-liquid_SyncHotkey");
    g_msgSettingsChanged =
        RegisterWindowMessageW(L"desktop-app-groups-liquid_SettingsChanged");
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
// A group is a normal folder on your desktop. That keeps it simple and safe:
// if you uninstall the mod, your shortcuts are still in an ordinary folder.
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

// Makes sure a group's desktop.ini is stored as Unicode, so app names in any
// alphabet (Japanese, Greek...) survive being saved in it. Windows decides by
// the first two bytes: 0xFF 0xFE (a "byte order mark") means Unicode.
// Otherwise it uses the older one-byte-per-letter format, which garbles
// letters outside your PC's language. So: create the file with the mark, or
// convert an existing old-format file.
void EnsureUnicodeGroupIni(const std::wstring& folderPath) {
    std::wstring iniPath = folderPath + L"\\desktop.ini";
    std::vector<char> oldBytes;

    HANDLE file = CreateFileW(iniPath.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
                              OPEN_EXISTING, 0, nullptr);
    if (file != INVALID_HANDLE_VALUE) {
        LARGE_INTEGER size = {};
        GetFileSizeEx(file, &size);
        if (size.QuadPart > 0 && size.QuadPart < 1024 * 1024) {
            oldBytes.resize((size_t)size.QuadPart);
            DWORD read = 0;
            ReadFile(file, oldBytes.data(), (DWORD)oldBytes.size(), &read, nullptr);
            oldBytes.resize(read);
        }
        CloseHandle(file);
        if (oldBytes.size() >= 2 && (BYTE)oldBytes[0] == 0xFF && (BYTE)oldBytes[1] == 0xFE) {
            return;  // Already Unicode.
        }
    }

    // Convert the old text (if any) to Unicode, and write it back after the mark.
    std::wstring text;
    if (!oldBytes.empty()) {
        int length = MultiByteToWideChar(CP_ACP, 0, oldBytes.data(), (int)oldBytes.size(),
                                         nullptr, 0);
        text.resize(length);
        MultiByteToWideChar(CP_ACP, 0, oldBytes.data(), (int)oldBytes.size(), text.data(),
                            length);
    }
    text.insert(text.begin(), (WCHAR)0xFEFF);

    SetFileAttributesW(iniPath.c_str(), FILE_ATTRIBUTE_NORMAL);
    file = CreateFileW(iniPath.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                       FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file != INVALID_HANDLE_VALUE) {
        DWORD written = 0;
        WriteFile(file, text.data(), (DWORD)(text.size() * sizeof(WCHAR)), &written, nullptr);
        CloseHandle(file);
    }
    SetFileAttributesW(iniPath.c_str(), FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM);
}

// Windows won't let programs overwrite hidden system files, so the hidden
// and system flags come off while we write, and go back on afterwards.
void WriteGroupIniValue(const std::wstring& folderPath, PCWSTR section,
                        PCWSTR key, PCWSTR value) {
    std::wstring iniPath = folderPath + L"\\desktop.ini";
    EnsureUnicodeGroupIni(folderPath);
    SetFileAttributesW(iniPath.c_str(), FILE_ATTRIBUTE_NORMAL);
    WritePrivateProfileStringW(section, key, value, iniPath.c_str());
    WritePrivateProfileStringW(nullptr, nullptr, nullptr, iniPath.c_str());  // Save now.
    SetFileAttributesW(iniPath.c_str(), FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM);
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
        for (const auto& value : values) {
            WriteGroupIniValue(folderPath, kGroupIniSection, value.first.c_str(),
                               value.second.c_str());
        }
        if (ReadGroupIniNames(folderPath).size() < values.size()) {
            Wh_Log(L"Couldn't move the data for \"%s\" into its folder", folderPath.c_str());
            return;
        }
        ForgetStoredGroup(id);
        Wh_Log(L"Moved the data for \"%s\" into its desktop.ini", folderPath.c_str());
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

// Reads one value of a group's data ("" if it has none).
std::wstring ReadGroupValue(const std::wstring& folderPath, PCWSTR name) {
    std::wstring id = GroupIdOf(folderPath);
    std::wstring value;
    if (!id.empty() && GetStoredGroupValue(id, name, &value)) {
        return value;
    }
    return ReadGroupIniValue(folderPath, kGroupIniSection, name);
}

bool IsGroupFolder(const std::wstring& folderPath) {
    return ReadGroupValue(folderPath, L"IsGroup") == L"1";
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
        case DataPlace::Folder:
            WriteGroupIniValue(folderPath, kGroupIniSection, name, value);
            break;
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
};

// Group colours. A colour is stored as a COLORREF, a number of the form
// 0x00BBGGRR (blue, green, red), which is never negative, so -1 can mean
// "no colour". These are the preset swatches in the settings panel; any
// other colour can be picked with "Custom".
constexpr int kNoTint = -1;
constexpr int kCustomTint = -2;  // Only used for the "Custom" swatch itself.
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

// (CreateGroup is at the end of section 6, because it draws the group's
// icon.)

struct GroupEntry {
    std::wstring name;  // What Explorer shows, e.g. "Notepad" (no ".lnk").
    std::wstring path;  // Full path on disk.
    bool isFolder = false;
    ULONGLONG size = 0;    // In bytes, for files.
    size_t position = 0;   // Its place in the saved order (used for sorting).
};

std::wstring FileNameOf(const std::wstring& path) {
    return path.substr(path.find_last_of(L'\\') + 1);
}

// Lists what's in a group, in the order you arranged them in the popup.
// Anything not in the saved order (like apps added since) goes at the end,
// folders first, then sorted the way Explorer sorts ("App 2" before
// "App 10"). Hidden files, like desktop.ini and the icon, are skipped.
//
// The order is saved with the group's data as file names separated by "|",
// a character that can't appear in file names:
//   Order=Notepad.lnk|Paint.lnk|Calculator.lnk
std::vector<GroupEntry> ListGroupFiles(const std::wstring& folderPath) {
    std::vector<GroupEntry> entries;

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
    int blurredWidth = 0;   // The blurred copy is quarter-size.
    int blurredHeight = 0;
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
    IconCanvas() : m_width(0), m_height(0) {}
    explicit IconCanvas(int size) : IconCanvas(size, size) {}
    IconCanvas(int width, int height)
        : m_width(width), m_height(height),
          m_pixels((size_t)width * height, Pixel{0, 0, 0, 0}) {}

    int Size() const { return m_width; }  // For square icons.
    int Width() const { return m_width; }
    int Height() const { return m_height; }
    const std::vector<Pixel>& Pixels() const { return m_pixels; }
    std::vector<Pixel>& MutablePixels() { return m_pixels; }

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
    // (same result as the original, with the common cases --
    // fully opaque, fully transparent, no clip/fade -- kept short.)
    void BlendPixel(int x, int y, Pixel source) {
        if (x < 0 || y < 0 || x >= m_width || y >= m_height) {
            return;
        }
        if (m_clipped) {
            if (y < m_clipTop || y >= m_clipBottom) {
                return;
            }
            float strength = RowStrength(y);
            if (strength < 1) {
                source = {(BYTE)(source.b * strength), (BYTE)(source.g * strength),
                          (BYTE)(source.r * strength), (BYTE)(source.a * strength)};
            }
        }
        BlendInto(m_pixels[(size_t)y * m_width + x], source);
    }

    // Layer a colour at a given strength (0 to 1) over a pixel.
    void BlendColor(int x, int y, COLORREF color, float opacity) {
        if (opacity <= 0) {
            return;
        }
        int a = (int)std::lround(std::min(opacity, 1.0f) * 255);
        if (a > 0) {
            BlendPixel(x, y, Premultiplied(color, a));
        }
    }

    // Paint every pixel one solid colour.
    void FillAll(COLORREF color) {
        for (Pixel& p : m_pixels) {
            p = {GetBValue(color), GetGValue(color), GetRValue(color), 255};
        }
    }

    // a vertical colour gradient (Gradient theme). Written
    // row by row straight into the pixels; only used for the background
    // of a freshly drawn popup/panel/search window, never per animation
    // frame (the cached frame covers those).
    void FillVerticalGradient(COLORREF top, COLORREF bottom) {
        for (int y = 0; y < m_height; y++) {
            float amount = m_height > 1 ? (float)y / (m_height - 1) : 0.0f;
            auto mix = [&](BYTE a, BYTE b) {
                return (BYTE)std::lround(a + (b - a) * amount);
            };
            Pixel pixel = {mix(GetBValue(top), GetBValue(bottom)),
                           mix(GetGValue(top), GetGValue(bottom)),
                           mix(GetRValue(top), GetRValue(bottom)), 255};
            Pixel* row = &m_pixels[(size_t)y * m_width];
            std::fill(row, row + m_width, pixel);
        }
    }

    // the soft white reflection across the top of the glass
    // themes, fading out downwards. `cornerRadius` keeps it inside the
    // rounded top corners.
    void SheenBand(float heightFraction, float opacity, float cornerRadius,
                   float sideInset = 0) {
        int band = std::min(m_height, (int)std::lround(m_height * heightFraction));
        for (int y = 0; y < band; y++) {
            float strength = opacity * (1.0f - (float)y / std::max(1, band));
            int a = (int)std::lround(std::clamp(strength, 0.0f, 1.0f) * 255);
            if (a <= 0) {
                continue;
            }
            int keep = 255 - a;
            int inset = 0;
            if (y < cornerRadius) {
                float dy = cornerRadius - (y + 0.5f);
                inset = (int)std::ceil(cornerRadius -
                                       std::sqrt(std::max(0.0f, cornerRadius * cornerRadius -
                                                                    dy * dy)));
            }
            // White premultiplied at strength a: each channel is a.
            Pixel* row = &m_pixels[(size_t)y * m_width];
            int from = std::max(inset, (int)std::ceil(sideInset));
            for (int x = from; x < m_width - from; x++) {
                Pixel& target = row[x];
                target.b = (BYTE)(a + target.b * keep / 255);
                target.g = (BYTE)(a + target.g * keep / 255);
                target.r = (BYTE)(a + target.r * keep / 255);
                target.a = (BYTE)(a + target.a * keep / 255);
            }
        }
    }

    // a rounded rectangle filled with a vertical gradient
    // between two colours at two strengths (the glass group-icon styles).
    // Same signed-distance edge as FillRoundedRect.
    void FillRoundedRectGradient(float left, float top, float right, float bottom,
                                 float radius, COLORREF topColor, float topOpacity,
                                 COLORREF bottomColor, float bottomOpacity,
                                 COLORREF border = 0, float borderOpacity = 0,
                                 float borderWidth = 0) {
        float centerX = (left + right) / 2, centerY = (top + bottom) / 2;
        float halfWidth = (right - left) / 2, halfHeight = (bottom - top) / 2;
        int firstX = std::max(0, (int)std::floor(left) - 1);
        int lastX = std::min(m_width - 1, (int)std::ceil(right) + 1);
        int firstY = std::max(0, (int)std::floor(top) - 1);
        int lastY = std::min(m_height - 1, (int)std::ceil(bottom) + 1);
        for (int y = firstY; y <= lastY; y++) {
            float amount = bottom > top
                               ? std::clamp((y + 0.5f - top) / (bottom - top), 0.0f, 1.0f)
                               : 0.0f;
            auto mix = [&](BYTE a, BYTE b) {
                return (BYTE)std::lround(a + (b - a) * amount);
            };
            COLORREF fill = RGB(mix(GetRValue(topColor), GetRValue(bottomColor)),
                                mix(GetGValue(topColor), GetGValue(bottomColor)),
                                mix(GetBValue(topColor), GetBValue(bottomColor)));
            float fillOpacity = topOpacity + (bottomOpacity - topOpacity) * amount;
            float qy = std::fabs(y + 0.5f - centerY) - (halfHeight - radius);
            for (int x = firstX; x <= lastX; x++) {
                float qx = std::fabs(x + 0.5f - centerX) - (halfWidth - radius);
                float outsideX = std::max(qx, 0.0f);
                float outsideY = std::max(qy, 0.0f);
                float outside = (outsideX > 0 && outsideY > 0)
                                    ? std::hypot(outsideX, outsideY)
                                    : std::max(outsideX, outsideY);
                float distance = outside + std::min(std::max(qx, qy), 0.0f) - radius;
                float inShape = std::clamp(0.5f - distance, 0.0f, 1.0f);
                if (inShape <= 0) {
                    continue;
                }
                int a = (int)std::lround(std::min(fillOpacity * inShape, 1.0f) * 255);
                if (a > 0) {
                    BlendPixel(x, y, Premultiplied(fill, a));
                }
                if (borderOpacity > 0) {
                    float inInner = std::clamp(0.5f - (distance + borderWidth), 0.0f, 1.0f);
                    float strength = borderOpacity * (inShape - inInner);
                    int ba = (int)std::lround(std::min(strength, 1.0f) * 255);
                    if (ba > 0) {
                        BlendPixel(x, y, Premultiplied(border, ba));
                    }
                }
            }
        }
    }

    // just the border of a rounded rectangle. FillRoundedRect
    // with only a border would visit every pixel of a full-window shape;
    // this visits only the perimeter band (top/bottom rows in full, side
    // strips in between), so a themed window border costs almost nothing.
    void StrokeRoundedRect(float left, float top, float right, float bottom, float radius,
                           COLORREF border, float borderOpacity, float borderWidth) {
        if (borderOpacity <= 0) {
            return;
        }
        float centerX = (left + right) / 2, centerY = (top + bottom) / 2;
        float halfWidth = (right - left) / 2, halfHeight = (bottom - top) / 2;
        int firstX = std::max(0, (int)std::floor(left) - 1);
        int lastX = std::min(m_width - 1, (int)std::ceil(right) + 1);
        int firstY = std::max(0, (int)std::floor(top) - 1);
        int lastY = std::min(m_height - 1, (int)std::ceil(bottom) + 1);
        int band = (int)std::ceil(radius + borderWidth) + 2;
        Pixel byAlpha[256] = {};
        bool ready[256] = {};
        auto strokePixel = [&](int x, int y) {
            float qx = std::fabs(x + 0.5f - centerX) - (halfWidth - radius);
            float qy = std::fabs(y + 0.5f - centerY) - (halfHeight - radius);
            float outsideX = std::max(qx, 0.0f);
            float outsideY = std::max(qy, 0.0f);
            float outside = (outsideX > 0 && outsideY > 0)
                                ? std::hypot(outsideX, outsideY)
                                : std::max(outsideX, outsideY);
            float distance = outside + std::min(std::max(qx, qy), 0.0f) - radius;
            float inShape = std::clamp(0.5f - distance, 0.0f, 1.0f);
            float inInner = std::clamp(0.5f - (distance + borderWidth), 0.0f, 1.0f);
            float strength = borderOpacity * (inShape - inInner);
            if (strength <= 0) {
                return;
            }
            int a = (int)std::lround(std::min(strength, 1.0f) * 255);
            if (a <= 0) {
                return;
            }
            if (!ready[a]) {
                byAlpha[a] = Premultiplied(border, a);
                ready[a] = true;
            }
            BlendPixel(x, y, byAlpha[a]);
        };
        for (int y = firstY; y <= lastY; y++) {
            bool edgeRow = y < firstY + band || y > lastY - band;
            if (edgeRow) {
                for (int x = firstX; x <= lastX; x++) {
                    strokePixel(x, y);
                }
            } else {
                for (int x = firstX; x < firstX + band && x <= lastX; x++) {
                    strokePixel(x, y);
                }
                for (int x = std::max(firstX + band, lastX - band + 1); x <= lastX; x++) {
                    strokePixel(x, y);
                }
            }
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

        // the premultiplied colour for each possible strength is
        // worked out once, instead of once per pixel. Same values as
        // BlendColor produced.
        Pixel fillByAlpha[256] = {};
        Pixel borderByAlpha[256] = {};
        bool fillReady[256] = {};
        bool borderReady[256] = {};
        auto colourFor = [](COLORREF colour, int a, Pixel* cache, bool* ready) {
            if (!ready[a]) {
                cache[a] = Premultiplied(colour, a);
                ready[a] = true;
            }
            return cache[a];
        };

        for (int y = firstY; y <= lastY; y++) {
            float qy = std::fabs(y + 0.5f - centerY) - (halfHeight - radius);
            for (int x = firstX; x <= lastX; x++) {
                float qx = std::fabs(x + 0.5f - centerX) - (halfWidth - radius);
                // hypot() is only needed in the corner squares;
                // elsewhere the outside distance is one side or zero.
                float outsideX = std::max(qx, 0.0f);
                float outsideY = std::max(qy, 0.0f);
                float outside = (outsideX > 0 && outsideY > 0)
                                    ? std::hypot(outsideX, outsideY)
                                    : std::max(outsideX, outsideY);
                float distance = outside + std::min(std::max(qx, qy), 0.0f) - radius;

                float inShape = std::clamp(0.5f - distance, 0.0f, 1.0f);
                if (fillOpacity > 0 && inShape > 0) {
                    int a = (int)std::lround(std::min(fillOpacity * inShape, 1.0f) * 255);
                    if (a > 0) {
                        BlendPixel(x, y, colourFor(fill, a, fillByAlpha, fillReady));
                    }
                }
                if (borderOpacity > 0 && inShape > 0) {
                    float inInner = std::clamp(0.5f - (distance + borderWidth), 0.0f, 1.0f);
                    float strength = borderOpacity * (inShape - inInner);
                    if (strength > 0) {
                        int a = (int)std::lround(std::min(strength, 1.0f) * 255);
                        if (a > 0) {
                            BlendPixel(x, y,
                                       colourFor(border, a, borderByAlpha, borderReady));
                        }
                    }
                }
            }
        }
    }

    // Draw text (as a coverage map) in a colour, with its top-left at
    // (left, top). a 256-entry table holds the premultiplied
    // colour for every coverage value, rows outside the canvas/clip are
    // skipped up front, and the fade strength is worked out once per row
    // instead of once per pixel. Same result as before.
    void BlendMask(const TextMask& mask, int left, int top, COLORREF color) {
        int firstX = std::max(0, left);
        int lastX = std::min(m_width, left + mask.width);
        int firstY = std::max(0, top);
        int lastY = std::min(m_height, top + mask.height);
        if (m_clipped) {
            firstY = std::max(firstY, m_clipTop);
            lastY = std::min(lastY, m_clipBottom);
        }
        if (firstX >= lastX || firstY >= lastY) {
            return;
        }
        Pixel byCoverage[256];
        for (int coverage = 0; coverage < 256; coverage++) {
            byCoverage[coverage] = Premultiplied(color, coverage);
        }
        for (int y = firstY; y < lastY; y++) {
            float strength = m_clipped ? RowStrength(y) : 1.0f;
            const BYTE* source = &mask.coverage[(size_t)(y - top) * mask.width + (firstX - left)];
            Pixel* target = &m_pixels[(size_t)y * m_width + firstX];
            for (int x = firstX; x < lastX; x++, source++, target++) {
                BYTE covered = *source;
                if (!covered) {
                    continue;
                }
                Pixel pixel = byCoverage[covered];
                if (strength < 1) {
                    pixel = {(BYTE)(pixel.b * strength), (BYTE)(pixel.g * strength),
                             (BYTE)(pixel.r * strength), (BYTE)(pixel.a * strength)};
                }
                BlendInto(*target, pixel);
            }
        }
    }

    // Draw an icon at (left, top), at its own size. same
    // row-at-a-time treatment as BlendMask.
    void DrawImage(const IconImage& image, int left, int top) {
        int firstX = std::max(0, left);
        int lastX = std::min(m_width, left + image.size);
        int firstY = std::max(0, top);
        int lastY = std::min(m_height, top + image.size);
        if (m_clipped) {
            firstY = std::max(firstY, m_clipTop);
            lastY = std::min(lastY, m_clipBottom);
        }
        if (firstX >= lastX || firstY >= lastY || image.pixels.empty()) {
            return;
        }
        for (int y = firstY; y < lastY; y++) {
            float strength = m_clipped ? RowStrength(y) : 1.0f;
            const Pixel* source =
                &image.pixels[(size_t)(y - top) * image.size + (firstX - left)];
            Pixel* target = &m_pixels[(size_t)y * m_width + firstX];
            for (int x = firstX; x < lastX; x++, source++, target++) {
                Pixel pixel = *source;
                if (!pixel.a) {
                    continue;  // As before: fully transparent icon pixels.
                }
                if (strength < 1) {
                    pixel = {(BYTE)(pixel.b * strength), (BYTE)(pixel.g * strength),
                             (BYTE)(pixel.r * strength), (BYTE)(pixel.a * strength)};
                }
                BlendInto(*target, pixel);
            }
        }
    }

    // the soft shadow of an image layer (Apple icon layers
    // cast their own shadow on the layer below). Draws the image's
    // silhouette in black at `opacity`, offset by the caller; a few
    // offset copies at low opacity read as a blurred shadow.
    void DrawImageShadow(const IconImage& image, int left, int top,
                         float opacity) {
        if (opacity <= 0 || image.pixels.empty()) {
            return;
        }
        int firstX = std::max(0, left);
        int lastX = std::min(m_width, left + image.size);
        int firstY = std::max(0, top);
        int lastY = std::min(m_height, top + image.size);
        for (int y = firstY; y < lastY; y++) {
            const Pixel* source =
                &image.pixels[(size_t)(y - top) * image.size + (firstX - left)];
            for (int x = firstX; x < lastX; x++, source++) {
                if (!source->a) {
                    continue;
                }
                int a = (int)std::lround(source->a * opacity);
                if (a > 0) {
                    BlendPixel(x, y, {(BYTE)0, (BYTE)0, (BYTE)0, (BYTE)a});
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
    // A colour at strength a/255, premultiplied (as BlendColor made it).
    static Pixel Premultiplied(COLORREF color, int a) {
        return {(BYTE)(GetBValue(color) * a / 255), (BYTE)(GetGValue(color) * a / 255),
                (BYTE)(GetRValue(color) * a / 255), (BYTE)a};
    }

    // Layer one premultiplied pixel over another.
    static void BlendInto(Pixel& target, Pixel source) {
        if (source.a == 255) {
            target = source;
            return;
        }
        int keep = 255 - source.a;  // How much of the old pixel shows through.
        target.b = (BYTE)(source.b + target.b * keep / 255);
        target.g = (BYTE)(source.g + target.g * keep / 255);
        target.r = (BYTE)(source.r + target.r * keep / 255);
        target.a = (BYTE)(source.a + target.a * keep / 255);
    }

    // How strongly row y shows inside the clip (1 = fully, less in the
    // fading bands at the edges). Only meaningful while clipped.
    float RowStrength(int y) const {
        float strength = 1;
        if (m_fadeTop > 0 && y < m_clipTop + m_fadeTop) {
            strength = (y - m_clipTop + 0.5f) / m_fadeTop;
        }
        if (m_fadeBottom > 0 && y >= m_clipBottom - m_fadeBottom) {
            strength = std::min(strength, (m_clipBottom - y - 0.5f) / m_fadeBottom);
        }
        return strength;
    }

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

// Draws the whole group icon at one size.
// A colour `amount` (0 to 1) of the way from `from` to `to`.
COLORREF MixColors(COLORREF from, COLORREF to, float amount) {
    auto mix = [&](BYTE a, BYTE b) { return (BYTE)std::lround(a + (b - a) * amount); };
    return RGB(mix(GetRValue(from), GetRValue(to)), mix(GetGValue(from), GetGValue(to)),
               mix(GetBValue(from), GetBValue(to)));
}

// Draws the whole group icon at one size. `tint` is the group's colour, or
// kNoTint.
IconCanvas DrawGroupIcon(int size, const std::vector<GroupEntry>& apps, int tint) {
    IconCanvas canvas(size);
    float s = (float)size;

    // eight tile styles (the "Group icon style" setting).
    // All of them are drawn into the .ico with real alpha, so translucent
    // styles blend with the wallpaper behind the icon. Small sizes drop
    // the fine detail (sheen, glow) so they stay readable.
    GroupIconStyle style = g_settings.groupIconStyle;
    bool small = size < 32;
    COLORREF accent = tint != kNoTint ? (COLORREF)tint : GetSysColor(COLOR_HIGHLIGHT);
    float inset = s * 0.03f;
    float gridShiftX = 0, gridShiftY = 0;  // Stack/folder move the grid.
    float padding = s * 0.13f;
    // (Apple icon layers): the mini app icons are a
    // foreground layer over the tile, with their own soft shadow and,
    // on the Liquid styles, a translucent middle plate behind each.
    float miniShadow = small ? 0.0f : 0.16f;
    float plateOpacity = 0.0f;
    COLORREF plateColor = RGB(255, 255, 255);

    switch (style) {
        case GroupIconStyle::Liquid:
        case GroupIconStyle::LiquidClear:
        case GroupIconStyle::LiquidDark: {
            // Apple-style layered Liquid Glass icon.
            // Background layer: glass with a tone ramp from the group
            // colour (tinted variant) -- regular, clear (highly
            // translucent) or dark. Middle layer: a concentric inner
            // plate. Foreground layer: the mini app icons (below),
            // each on its own plate with a soft shadow. The system
            // effects Apple applies to layers are drawn here: a crisp
            // specular highlight inside the contour, a refraction rim
            // that picks up the tint colour, and a soft shadow under
            // the tile. Nothing is baked into the mini icons.
            bool clear = style == GroupIconStyle::LiquidClear;
            bool dark = style == GroupIconStyle::LiquidDark;
            inset = s * 0.055f;  // Room for shadow + specular outside.
            float tileRadius = s * 0.225f;
            COLORREF base = tint != kNoTint ? (COLORREF)tint : accent;
            COLORREF top, bottom;
            float topOpacity, bottomOpacity;
            if (dark) {
                top = MixColors(base, RGB(24, 26, 34), 0.62f);
                bottom = MixColors(base, RGB(8, 9, 14), 0.80f);
                topOpacity = 0.88f;
                bottomOpacity = 0.78f;
            } else if (clear) {
                top = MixColors(base, RGB(255, 255, 255), 0.72f);
                bottom = MixColors(base, RGB(255, 255, 255), 0.30f);
                topOpacity = 0.30f;
                bottomOpacity = 0.14f;
            } else {
                top = MixColors(base, RGB(255, 255, 255), 0.60f);
                bottom = MixColors(base, RGB(255, 255, 255), 0.18f);
                topOpacity = 0.54f;
                bottomOpacity = 0.30f;
            }
            if (!small) {
                // Soft shadow under the tile (presence, Apple-style):
                // a few offset copies, wider and fainter outwards.
                for (int i = 3; i >= 1; i--) {
                    float grow = i * s * 0.012f;
                    float drop = i * s * 0.010f;
                    canvas.FillRoundedRect(inset - grow, inset - grow + drop,
                                           s - inset + grow, s - inset + grow + drop,
                                           tileRadius + grow, RGB(0, 0, 0),
                                           0.055f);
                }
            }
            canvas.FillRoundedRectGradient(inset, inset, s - inset, s - inset,
                                           tileRadius, top, topOpacity, bottom,
                                           bottomOpacity, RGB(255, 255, 255),
                                           clear ? 0.95f : 0.85f,
                                           std::max(1.0f, s / 44.0f));
            if (!small) {
                // Middle layer: concentric inner plate (radius = tile
                // radius minus its inset, Apple's concentricity).
                float plateInset = inset + s * 0.045f;
                float plateRadius = std::max(2.0f, tileRadius - s * 0.045f);
                canvas.FillRoundedRectGradient(
                    plateInset, plateInset, s - plateInset, s - plateInset,
                    plateRadius, RGB(255, 255, 255), dark ? 0.05f : 0.10f,
                    base, dark ? 0.10f : 0.06f);
                // Refraction rim: just inside the edge the glass picks
                // up the tint colour, like light bending through it.
                float rimInset = inset + std::max(1.0f, s / 36.0f);
                canvas.StrokeRoundedRect(
                    rimInset, rimInset, s - rimInset, s - rimInset,
                    std::max(2.0f, tileRadius - s / 36.0f),
                    MixColors(base, RGB(255, 255, 255), dark ? 0.25f : 0.45f),
                    clear ? 0.55f : 0.40f, std::max(1.0f, s / 30.0f));
                // Crisp specular highlight inside the contour,
                // strongest towards the top (light from above).
                canvas.SheenBand(0.42f, clear ? 0.34f : 0.28f, tileRadius,
                                 inset + s * 0.015f);
                float specInset = inset + std::max(1.5f, s / 40.0f);
                canvas.StrokeRoundedRect(
                    specInset, specInset, s - specInset, s - specInset,
                    std::max(2.0f, tileRadius - s / 40.0f), RGB(255, 255, 255),
                    0.38f, std::max(1.0f, s / 64.0f));
            }
            padding = s * 0.155f;
            miniShadow = small ? 0.0f : (clear ? 0.30f : 0.24f);
            plateOpacity = small ? 0.0f : (dark ? 0.10f : clear ? 0.20f : 0.16f);
            plateColor = dark ? RGB(255, 255, 255)
                              : MixColors(base, RGB(255, 255, 255), 0.75f);
            break;
        }
        case GroupIconStyle::DarkGlass: {
            COLORREF top = tint != kNoTint
                               ? MixColors((COLORREF)tint, RGB(18, 18, 24), 0.55f)
                               : RGB(38, 40, 50);
            COLORREF bottom = tint != kNoTint
                                  ? MixColors((COLORREF)tint, RGB(10, 10, 14), 0.75f)
                                  : RGB(16, 17, 23);
            canvas.FillRoundedRectGradient(inset, inset, s - inset, s - inset, s * 0.24f,
                                           top, 0.86f, bottom, 0.68f, RGB(255, 255, 255),
                                           0.38f, std::max(1.0f, s / 48.0f));
            if (!small) {
                canvas.SheenBand(0.40f, 0.14f, s * 0.24f, inset + s * 0.02f);
                // faint inner specular, concentric with the tile.
                float inner = inset + std::max(1.5f, s / 36.0f);
                canvas.StrokeRoundedRect(inner, inner, s - inner, s - inner,
                                         s * 0.21f, RGB(255, 255, 255), 0.20f,
                                         std::max(1.0f, s / 64.0f));
            }
            break;
        }
        case GroupIconStyle::Circle: {
            COLORREF top = tint != kNoTint
                               ? MixColors((COLORREF)tint, RGB(255, 255, 255), 0.45f)
                               : RGB(255, 255, 255);
            COLORREF bottom = tint != kNoTint ? (COLORREF)tint : RGB(225, 233, 244);
            canvas.FillRoundedRectGradient(inset, inset, s - inset, s - inset, s * 0.5f,
                                           top, 0.50f, bottom, 0.34f, RGB(255, 255, 255),
                                           0.80f, std::max(1.0f, s / 40.0f));
            if (!small) {
                canvas.SheenBand(0.42f, 0.26f, s * 0.5f, s * 0.16f);
                // inner specular ring, concentric with the circle.
                float inner = inset + std::max(1.5f, s / 36.0f);
                canvas.StrokeRoundedRect(inner, inner, s - inner, s - inner,
                                         s * 0.5f - s / 36.0f, RGB(255, 255, 255),
                                         0.30f, std::max(1.0f, s / 64.0f));
            }
            padding = s * 0.19f;  // Keep the grid inside the circle.
            break;
        }
        case GroupIconStyle::Tint: {
            // Full colour: the group's colour (or the Windows accent),
            // lighter at the top.
            canvas.FillRoundedRectGradient(
                inset, inset, s - inset, s - inset, s * 0.24f,
                MixColors(accent, RGB(255, 255, 255), 0.28f), 0.97f,
                MixColors(accent, RGB(0, 0, 0), 0.16f), 0.97f, RGB(255, 255, 255), 0.35f,
                std::max(1.0f, s / 48.0f));
            if (!small) {
                canvas.SheenBand(0.38f, 0.16f, s * 0.24f, inset + s * 0.02f);
                // inner specular, concentric with the tile.
                float inner = inset + std::max(1.5f, s / 36.0f);
                canvas.StrokeRoundedRect(inner, inner, s - inner, s - inner,
                                         s * 0.21f, RGB(255, 255, 255), 0.28f,
                                         std::max(1.0f, s / 64.0f));
            }
            break;
        }
        case GroupIconStyle::Neon: {
            // Near-black tile, glowing outline in the group colour.
            canvas.FillRoundedRect(inset, inset, s - inset, s - inset, s * 0.22f,
                                   RGB(8, 10, 18), 0.90f);
            if (!small) {
                // The glow: two wider, fainter strokes under the rim.
                canvas.StrokeRoundedRect(inset, inset, s - inset, s - inset, s * 0.22f,
                                         accent, 0.20f, std::max(2.0f, s / 14.0f));
                canvas.StrokeRoundedRect(inset, inset, s - inset, s - inset, s * 0.22f,
                                         accent, 0.35f, std::max(1.5f, s / 24.0f));
            }
            canvas.StrokeRoundedRect(inset, inset, s - inset, s - inset, s * 0.22f, accent,
                                     0.95f, std::max(1.2f, s / 32.0f));
            break;
        }
        case GroupIconStyle::Stack: {
            // Cards piled up: two ghost cards offset behind the front one.
            float shift = small ? s * 0.035f : s * 0.055f;
            float card = s - 2 * inset - 2 * shift;
            COLORREF ghost = tint != kNoTint ? (COLORREF)tint : RGB(255, 255, 255);
            canvas.FillRoundedRect(inset + 2 * shift, inset + 2 * shift,
                                   inset + 2 * shift + card, inset + 2 * shift + card,
                                   s * 0.20f, ghost, 0.16f, RGB(255, 255, 255), 0.30f,
                                   std::max(1.0f, s / 56.0f));
            canvas.FillRoundedRect(inset + shift, inset + shift, inset + shift + card,
                                   inset + shift + card, s * 0.20f, ghost, 0.26f,
                                   RGB(255, 255, 255), 0.45f, std::max(1.0f, s / 48.0f));
            COLORREF top = tint != kNoTint
                               ? MixColors((COLORREF)tint, RGB(255, 255, 255), 0.50f)
                               : RGB(255, 255, 255);
            COLORREF bottom = tint != kNoTint
                                  ? MixColors((COLORREF)tint, RGB(255, 255, 255), 0.12f)
                                  : RGB(232, 240, 249);
            canvas.FillRoundedRectGradient(inset, inset, inset + card, inset + card,
                                           s * 0.20f, top, 0.52f, bottom, 0.34f,
                                           RGB(255, 255, 255), 0.80f,
                                           std::max(1.0f, s / 44.0f));
            if (!small) {
                canvas.SheenBand(0.40f, 0.24f, s * 0.20f, inset + s * 0.02f);
            }
            gridShiftX = -shift;
            gridShiftY = -shift;
            padding = s * 0.145f;
            break;
        }
        case GroupIconStyle::Folder: {
            // A glass folder: tab at the top-left, body below it.
            float tabTop = inset;
            float bodyTop = inset + s * 0.13f;
            COLORREF top = tint != kNoTint
                               ? MixColors((COLORREF)tint, RGB(255, 255, 255), 0.45f)
                               : RGB(255, 255, 255);
            COLORREF bottom = tint != kNoTint
                                  ? MixColors((COLORREF)tint, RGB(255, 255, 255), 0.08f)
                                  : RGB(226, 236, 248);
            canvas.FillRoundedRect(inset, tabTop, inset + s * 0.44f, bodyTop + s * 0.10f,
                                   s * 0.07f, top, 0.55f, RGB(255, 255, 255), 0.75f,
                                   std::max(1.0f, s / 48.0f));
            canvas.FillRoundedRectGradient(inset, bodyTop, s - inset, s - inset, s * 0.14f,
                                           top, 0.50f, bottom, 0.30f, RGB(255, 255, 255),
                                           0.85f, std::max(1.0f, s / 40.0f));
            if (!small) {
                canvas.SheenBand(0.34f, 0.22f, s * 0.14f, inset + s * 0.02f);
            }
            gridShiftY = s * 0.055f;
            padding = s * 0.15f;
            break;
        }
        case GroupIconStyle::Classic:
        default: {
            // The classic tile: frosted white, so it shows up on dark and
            // colourful wallpapers. With a group colour, frosted in that
            // colour instead, a bit stronger so it is easy to tell apart.
            COLORREF fill = RGB(255, 255, 255), border = RGB(255, 255, 255);
            float fillOpacity = 0.30f, borderOpacity = 0.55f;
            if (tint != kNoTint) {
                fill = (COLORREF)tint;
                border = MixColors((COLORREF)tint, RGB(255, 255, 255), 0.5f);
                fillOpacity = 0.60f;
                borderOpacity = 0.70f;
            }
            canvas.FillRoundedRect(inset, inset, s - inset, s - inset, s * 0.2f, fill,
                                   fillOpacity, border, borderOpacity,
                                   std::max(1.0f, s / 48.0f));
            if (!small) {
                // faint inner specular, concentric with the tile.
                float inner = inset + std::max(1.5f, s / 36.0f);
                canvas.StrokeRoundedRect(inner, inner, s - inner, s - inner,
                                         s * 0.175f, RGB(255, 255, 255), 0.22f,
                                         std::max(1.0f, s / 64.0f));
            }
            break;
        }
    }

    // The 2x2 grid of app icons inside it.
    float gap = s * 0.06f;
    float cell = (s - 2 * padding - gap) / 2;
    int cellPixels = std::max(1, (int)cell);

    int count = std::min((int)apps.size(), 4);
    for (int i = 0; i < count; i++) {
        int column = i % 2, row = i / 2;
        int left = (int)std::lround(padding + gridShiftX + column * (cell + gap));
        int top = (int)std::lround(padding + gridShiftY + row * (cell + gap));

        IconImage mini = LoadItemIcon(apps[i].path, cellPixels);
        if (plateOpacity > 0) {
            // Middle plate behind the foreground icon, radius
            // concentric with the tile (Apple layering).
            float platePad = cell * 0.05f;
            canvas.FillRoundedRect(left - platePad, top - platePad,
                                   left + cell + platePad, top + cell + platePad,
                                   cell * 0.26f, plateColor, plateOpacity,
                                   RGB(255, 255, 255), plateOpacity * 0.9f,
                                   std::max(1.0f, s / 72.0f));
        }
        if (miniShadow > 0) {
            // The foreground layer's own soft shadow on the plate.
            int drop = std::max(1, (int)std::lround(s * 0.012f));
            canvas.DrawImageShadow(mini, left, top + drop, miniShadow);
            canvas.DrawImageShadow(mini, left, top + drop * 2, miniShadow * 0.45f);
        }
        canvas.DrawImage(mini, left, top);
    }

    // the app-count badge, bottom-right. A small filled pill
    // in the group's colour (or dark grey) with the number in white,
    // drawn with a tiny 3x5 digit font scaled to the icon size. Skipped
    // on the smallest sizes, where it would be an unreadable blob.
    if (g_settings.showAppCount && !apps.empty() && size >= 32) {
        static const char* kDigits[10] = {
            "111101101101111", "010110010010111", "111001111100111",
            "111001111001111", "101101111001001", "111100111001111",
            "111100111101111", "111001010010010", "111101111101111",
            "111101111001111"};
        std::wstring number = std::to_wstring(apps.size());
        float unit = std::max(1.0f, s / 64.0f);  // One digit pixel.
        float digitWidth = 3 * unit, digitHeight = 5 * unit;
        float badgeWidth = number.size() * (digitWidth + unit) + 3 * unit;
        float badgeHeight = digitHeight + 3 * unit;
        float badgeRight = s - inset - unit;
        float badgeBottom = s - inset - unit;
        float badgeLeft = badgeRight - badgeWidth;
        float badgeTop = badgeBottom - badgeHeight;
        COLORREF badgeFill = tint != kNoTint ? (COLORREF)tint : RGB(45, 45, 48);
        // badge is a vibrant fill (never glass on glass), with
        // its own soft shadow and a specular top edge.
        if (size >= 48) {
            canvas.FillRoundedRect(badgeLeft, badgeTop + unit * 1.5f, badgeRight,
                                   badgeBottom + unit * 1.5f, badgeHeight / 2,
                                   RGB(0, 0, 0), 0.28f);
        }
        canvas.FillRoundedRect(badgeLeft, badgeTop, badgeRight, badgeBottom,
                               badgeHeight / 2, badgeFill, 0.94f, RGB(255, 255, 255),
                               0.90f, std::max(1.0f, unit));
        if (size >= 48) {
            canvas.FillRoundedRect(badgeLeft + badgeWidth * 0.18f, badgeTop + unit,
                                   badgeRight - badgeWidth * 0.18f,
                                   badgeTop + badgeHeight * 0.42f, badgeHeight / 4,
                                   RGB(255, 255, 255), 0.22f);
        }
        float x = badgeLeft + 2 * unit;
        for (wchar_t ch : number) {
            const char* glyph = kDigits[ch - L'0'];
            for (int row = 0; row < 5; row++) {
                for (int column = 0; column < 3; column++) {
                    if (glyph[row * 3 + column] != '1') {
                        continue;
                    }
                    float px = x + column * unit;
                    float py = badgeTop + 1.5f * unit + row * unit;
                    canvas.FillRoundedRect(px, py, px + unit, py + unit, unit / 2,
                                           RGB(255, 255, 255), 1.0f);
                }
            }
            x += digitWidth + unit;
        }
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
const int kIconVersion = 5;  // Apple-style layered Liquid icons.

// Does this group already have an up-to-date icon file that exists?
bool GroupHasIcon(const std::wstring& folderPath) {
    if (_wtoi(ReadGroupValue(folderPath, L"IconVersion").c_str()) != kIconVersion) {
        return false;
    }
    std::wstring resource = ReadGroupIniValue(folderPath, L".ShellClassInfo",
                                              L"IconResource");
    std::wstring iconPath = resource.substr(0, resource.find(L','));
    if (iconPath.empty()) {
        return false;
    }
    if (PathIsRelativeW(iconPath.c_str())) {
        iconPath = folderPath + L"\\" + iconPath;
    }
    return GetFileAttributesW(iconPath.c_str()) != INVALID_FILE_ATTRIBUTES;
}

// A short "fingerprint" of what the icon shows: the first four apps' file
// names, and the group's colour. If it hasn't changed, the icon doesn't need
// redrawing. (std::hash turns any text into a number; equal text always gives
// the same number.)
std::wstring IconFingerprint(const std::vector<GroupEntry>& apps, int tint) {
    // the badge means the total count (and whether the badge
    // is on) are part of what the icon shows, so they're in the print.
    std::wstring shown = L"style " + std::to_wstring((int)g_settings.groupIconStyle) +
                         L"|tint " + std::to_wstring(tint) + L"|count " +
                         std::to_wstring(g_settings.showAppCount ? (int)apps.size() : -1) +
                         L"|";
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
    int tint = GetGroupSetting(folderPath, kSettingTint);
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
            IconFingerprint(apps, GetGroupSetting(folderPath, kSettingTint))) {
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
// (unhidden), so nothing disappears from view.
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

bool CreateGroup(const std::vector<DesktopItem>& items, std::wstring* groupPathOut) {
    std::wstring desktopPath = GetDesktopFolderPath();
    if (desktopPath.empty()) {
        Wh_Log(L"Couldn't find the Desktop folder");
        return false;
    }

    // 1. Create "New group" (in the mod's language), or "New group (2)" if
    //    that name is taken, etc., and hide it while we set it up.
    std::wstring groupPath;
    for (int number = 1; number < 100; number++) {
        std::wstring candidate = desktopPath + L"\\" + Tr(Text::NewGroup);
        if (number > 1) {
            candidate += L" (" + std::to_wstring(number) + L")";
        }
        if (CreateDirectoryW(candidate.c_str(), nullptr)) {
            groupPath = candidate;
            break;
        }
        if (GetLastError() != ERROR_ALREADY_EXISTS) {
            break;
        }
    }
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
// renamed anywhere inside the Desktop folder (ReadDirectoryChangesW). When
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
                   const std::vector<GroupEntry>& entries,
                   bool notifyUser = false) {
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
        if (notifyUser) {
            // Asked for from the gear panel: say why nothing happened
            // instead of failing silently. (The automatic one-app
            // dissolve stays quiet.)
            MessageBoxW(nullptr,
                        Tr2(L"The group wasn't dissolved: its folder also "
                            L"contains a subfolder or a hidden file that "
                            L"isn't the group's own, so it was left "
                            L"untouched to avoid deleting anything of yours.",
                            L"Il gruppo non è stato sciolto: la sua cartella "
                            L"contiene anche una sottocartella o un file "
                            L"nascosto che non è del gruppo, quindi è stata "
                            L"lasciata intatta per non cancellare niente di "
                            L"tuo."),
                        Tr2(L"Dissolve group", L"Sciogli gruppo"),
                        MB_OK | MB_ICONINFORMATION);
        }
        return;
    }

    // Remember where the group is, so its last app can go there.
    POINT groupPosition = {};
    bool knowPosition = AskDesktopForPosition(folderPath, &groupPosition);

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

    // Move the apps back onto the desktop. (Originally only the last app,
    // for groups down to one; also dissolves whole groups on
    // request, so every entry moves.) FOF_RENAMEONCOLLISION picks a new
    // name ("App (2)") if the desktop already has one with the same name.
    if (!entries.empty()) {
        std::wstring desktopPath = folderPath.substr(0, folderPath.find_last_of(L'\\'));
        ComPtr<IFileOperation> operation;
        ComPtr<IShellItem> destination;
        if (FAILED(CoCreateInstance(CLSID_FileOperation, nullptr, CLSCTX_ALL,
                                    IID_PPV_ARGS(&operation))) ||
            FAILED(SHCreateItemFromParsingName(desktopPath.c_str(), nullptr,
                                               IID_PPV_ARGS(&destination)))) {
            unhide();
            return;
        }
        operation->SetOperationFlags(FOF_ALLOWUNDO | FOF_RENAMEONCOLLISION | FOF_SILENT);
        for (const GroupEntry& entry : entries) {
            ComPtr<IShellItem> source;
            if (SUCCEEDED(SHCreateItemFromParsingName(entry.path.c_str(), nullptr,
                                                      IID_PPV_ARGS(&source)))) {
                operation->MoveItem(source.Get(), destination.Get(), nullptr, nullptr);
            }
        }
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

        // Put the first app where the group was. (If the desktop already had
        // an app with the same name, Windows renamed this one, and it lands
        // in the next free spot instead.)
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
               entries.empty() ? L"it was empty" : L"its apps went back on the desktop",
               (unsigned)(GetTickCount64() - startTime));
    } else {
        Wh_Log(L"Couldn't remove the group folder (error %u)", (unsigned)GetLastError());
        unhide();
    }
}

// Looks at a group after it changed: remove it if it's down to one app,
// otherwise make sure its icon is up to date.
void CheckGroup(const std::wstring& folderPath) {
    if (!IsGroupFolder(folderPath)) {
        return;  // Not a group (or no longer exists).
    }
    // Make sure its data is where the setting says (it may have just been
    // changed, or the group may be from an older version of the mod).
    MoveGroupData(folderPath, GroupIdOf(folderPath), true);
    std::vector<GroupEntry> entries = ListGroupFiles(folderPath);
    if (GetGroupSetting(folderPath, kSettingRemoveWhenOneLeft) && entries.size() <= 1) {
        DissolveGroup(folderPath, entries);
        return;
    }
    RefreshGroupIcon(folderPath, entries);
}

DWORD WINAPI GroupWatcherThread(LPVOID) {
    // COM must be set up on each thread that uses it (for the icon drawing).
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    std::wstring desktopPath = GetDesktopFolderPath();
    if (desktopPath.empty()) {
        Wh_Log(L"Group watcher: couldn't find the Desktop folder");
        CoUninitialize();
        return 0;
    }

    // First, check every group once: draw icons for any that need one, and
    // remove any that are down to one app.
    for (const std::wstring& group : FindAllGroups(desktopPath)) {
        CheckGroup(desktopPath + L"\\" + group);
    }

    // FILE_FLAG_OVERLAPPED lets us wait for "changes arrived" and "stop" at
    // the same time, instead of being stuck waiting for changes.
    HANDLE directory = CreateFileW(
        desktopPath.c_str(), FILE_LIST_DIRECTORY,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
        OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OVERLAPPED, nullptr);
    if (directory == INVALID_HANDLE_VALUE) {
        Wh_Log(L"Group watcher: couldn't watch the Desktop folder");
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
            continue;
        }

        if (woke == WAIT_TIMEOUT) {
            for (const std::wstring& group : changedGroups) {
                CheckGroup(desktopPath + L"\\" + group);
            }
            changedGroups.clear();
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
            for (const std::wstring& group : FindAllGroups(desktopPath)) {
                changedGroups.insert(group);
            }
            continue;
        }

        // The buffer holds a chain of FILE_NOTIFY_INFORMATION records, each
        // with a path relative to the Desktop, like "New group\Notepad.lnk".
        BYTE* position = buffer;
        while (true) {
            auto* change = (FILE_NOTIFY_INFORMATION*)position;
            std::wstring path(change->FileName, change->FileNameLength / sizeof(WCHAR));

            size_t firstSlash = path.find(L'\\');
            if (firstSlash == std::wstring::npos) {
                // Something directly on the desktop. If a group was renamed,
                // refresh it so it's tracked under its new name.
                if (change->Action == FILE_ACTION_RENAMED_NEW_NAME) {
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

        // Remember where the target icon is, so the new group can take its
        // place.
        POINT targetPosition = {};
        bool knowPosition = GetViewItemPosition(spy->groupTarget.path, &targetPosition);

        std::wstring groupPath;
        if (CreateGroup(members, &groupPath) && knowPosition) {
            if (HWND desktopWindow = g_desktopDefView) {
                QueuePlacement(desktopWindow, groupPath, targetPosition);
            }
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
std::wstring g_panelClassName;   // The settings panel's (further down).
std::wstring g_searchClassName;  // the search window's.
bool g_windowClassesRegistered = false;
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

// The optional global search hotkey is (un)registered on the desktop
// window's own thread, asked for with g_msgSyncHotkey (a registered
// message: DefView is Explorer's window, so a fixed WM_APP number could
// collide with Explorer's or another mod's).
constexpr int kSearchHotkeyId = 0x4C53;

// The settings panel (further down) is opened from the popup.
void ToggleSettingsPanel(HWND popup);
void OpenSearchWindow();  // Defined further down.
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
    bool glass = false;           // See-through centre presentation on.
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
    // (Liquid Glass, Apple-style): materialize progression
    // (0.3 = lensing barely there, 1 = full material), cursor glow for
    // illumination/highlights, and Windows reduced-motion.
    float materialize = 1;
    POINT liquidGlow = {-10000, -10000};
    float liquidGlowStrength = 0;
    ULONGLONG liquidGlowPainted = 0;
    bool reducedMotion = false;
    // Liquid Apple opening glow, from the icon's centre.
    float appleGlowStrength = 0;
    float appleGlowRadius = 0;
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
    // Themes. Defaults reproduce the classic look exactly:
    // no drawn border, no sheen, no gradient.
    int theme = 0;                  // PopupTheme, for the frame hash.
    COLORREF background2 = 0;       // Gradient bottom colour.
    bool gradient = false;
    COLORREF border = 0;
    float borderOpacity = 0;
    float borderWidth = 1;          // In 96-dpi pixels (Px() scales it).
    float sheenOpacity = 0;         // White reflection across the top.
    bool wantsBlur = true;          // Glass themes blur; opaque ones don't.
    COLORREF blurBase = 0;          // Colour laid over the blur.
    float blurScale = 1;            // Multiplier on popupOpacity for blur.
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

// Same, with an explicit strength (forced dark/light themes
// can't rely on g_popup.dark, which follows Windows).
COLORREF TintedBy(COLORREF themeColor, float amount) {
    if (g_popup.tint == kNoTint || g_popup.highContrast) {
        return themeColor;
    }
    return MixColors(themeColor, (COLORREF)g_popup.tint, amount);
}

PopupColors GetPopupColors() {
    COLORREF accent = GetSysColor(COLOR_HIGHLIGHT);
    // The group's own colour wins over the Windows accent in the themes
    // that draw with an accent (neon border/hover, gradient).
    COLORREF themeAccent =
        (g_popup.tint != kNoTint && !g_popup.highContrast) ? (COLORREF)g_popup.tint : accent;
    PopupColors colors;
    colors.accent = accent;
    colors.onAccent = RGB(255, 255, 255);
    colors.theme = (int)g_settings.popupTheme;

    if (g_popup.highContrast) {
        // Themes never apply here: the theme's own colours, clear outline.
        COLORREF window = GetSysColor(COLOR_WINDOW);
        colors.background = window;
        colors.field = window;
        colors.text = GetSysColor(COLOR_WINDOWTEXT);
        colors.dimText = GetSysColor(COLOR_GRAYTEXT);
        colors.shade = accent;
        colors.hoverOpacity = 0.45f;
        colors.pressedOpacity = 0.30f;
        colors.onAccent = GetSysColor(COLOR_HIGHLIGHTTEXT);
        colors.border = colors.text;
        colors.borderOpacity = 1.0f;
        colors.wantsBlur = false;
        return colors;
    }

    switch (g_settings.popupTheme) {
        case PopupTheme::Liquid: {
            // Glass that follows Windows light/dark, with a bright rim and
            // a reflection across the top. More see-through than classic:
            // the blur tint is scaled down, popupOpacity still controls it.
            colors.wantsBlur = true;
            // NO acrylic under the Liquid centre
            // any more. History during development: every acrylic
            // tuning gave a flat uniform centre with no backdrop
            // detail in it (dark blue panel, milky
            // pale, mid tone) -- the conclusion was clear: the centre
            // never actually saw the background, the acrylic
            // flattened it away. With a valid capture the centre
            // is now clear glass (Apple Clear + adaptive dimming,
            // see LiquidBackground): nothing under it, the real
            // sharp live background shows through. blurScale /
            // blurBase below only serve the frosted fallback when
            // the capture failed.
            colors.blurScale = 0.16f;
            // with refraction the specular rim is drawn
            // from the backdrop itself, so the painted sheen is gentler
            // (it still serves the frosted fallback).
            colors.sheenOpacity = g_popup.dark ? 0.07f : 0.16f;
            colors.border = RGB(255, 255, 255);
            colors.borderOpacity = g_popup.dark ? 0.45f : 0.75f;
            colors.shade = RGB(255, 255, 255);  // Glassy hover.
            if (g_popup.dark) {
                colors.background = TintedBy(RGB(30, 34, 44), 0.40f);
                colors.field = RGB(52, 58, 70);
                colors.text = RGB(255, 255, 255);
                colors.dimText = RGB(185, 190, 200);
                colors.hoverOpacity = 0.18f;
                colors.pressedOpacity = 0.10f;
            } else {
                colors.background = TintedBy(RGB(238, 244, 250), 0.30f);
                colors.field = RGB(255, 255, 255);
                colors.text = RGB(18, 22, 30);
                colors.dimText = RGB(92, 100, 112);
                colors.hoverOpacity = 0.42f;
                colors.pressedOpacity = 0.25f;
            }
            // Deep neutral blue in dark mode (see above); white in
            // light mode, where dark text wants a light glass.
            colors.blurBase = g_popup.dark ? RGB(18, 26, 44) : RGB(255, 255, 255);
            return colors;
        }
        case PopupTheme::DarkGlass: {
            colors.wantsBlur = true;
            colors.blurScale = 1.15f;
            colors.sheenOpacity = 0.10f;
            colors.border = RGB(255, 255, 255);
            colors.borderOpacity = 0.32f;
            colors.background = TintedBy(RGB(22, 22, 27), 0.42f);
            colors.field = RGB(46, 46, 54);
            colors.text = RGB(255, 255, 255);
            colors.dimText = RGB(176, 176, 186);
            colors.shade = RGB(255, 255, 255);
            colors.hoverOpacity = 0.13f;
            colors.pressedOpacity = 0.07f;
            colors.blurBase = colors.background;
            return colors;
        }
        case PopupTheme::LightGlass: {
            colors.wantsBlur = true;
            colors.blurScale = 1.05f;
            colors.sheenOpacity = 0.34f;
            colors.border = RGB(255, 255, 255);
            colors.borderOpacity = 0.80f;
            colors.background = TintedBy(RGB(248, 248, 250), 0.28f);
            colors.field = RGB(255, 255, 255);
            colors.text = RGB(22, 22, 26);
            colors.dimText = RGB(100, 100, 108);
            colors.shade = RGB(255, 255, 255);
            colors.hoverOpacity = 0.45f;
            colors.pressedOpacity = 0.28f;
            colors.blurBase = colors.background;
            return colors;
        }
        case PopupTheme::Solid: {
            colors.wantsBlur = false;
            colors.border = g_popup.dark ? RGB(255, 255, 255) : RGB(0, 0, 0);
            colors.borderOpacity = 0.16f;
            if (g_popup.dark) {
                colors.background = TintedBackground(RGB(44, 44, 44));
                colors.field = RGB(56, 56, 56);
                colors.text = RGB(255, 255, 255);
                colors.dimText = RGB(170, 170, 170);
                colors.shade = RGB(255, 255, 255);
                colors.hoverOpacity = 0.10f;
                colors.pressedOpacity = 0.05f;
            } else {
                colors.background = TintedBackground(RGB(249, 249, 249));
                colors.field = RGB(255, 255, 255);
                colors.text = RGB(0, 0, 0);
                colors.dimText = RGB(96, 96, 96);
                colors.shade = RGB(0, 0, 0);
                colors.hoverOpacity = 0.07f;
                colors.pressedOpacity = 0.035f;
            }
            return colors;
        }
        case PopupTheme::Neon: {
            // Near-black, with border and hover in the group colour (or the
            // Windows accent when the group has no colour).
            colors.wantsBlur = false;
            colors.accent = themeAccent;
            colors.background = TintedBy(RGB(10, 12, 18), 0.22f);
            colors.field = RGB(22, 26, 38);
            colors.text = RGB(255, 255, 255);
            colors.dimText = RGB(172, 178, 194);
            colors.shade = themeAccent;
            colors.hoverOpacity = 0.30f;
            colors.pressedOpacity = 0.18f;
            colors.border = themeAccent;
            colors.borderOpacity = 0.95f;
            colors.borderWidth = 1.6f;
            colors.sheenOpacity = 0.05f;
            return colors;
        }
        case PopupTheme::Gradient: {
            // A vertical wash of the group colour (or accent), stronger at
            // the top. Text flips to whichever of black/white reads better
            // on the middle of the gradient.
            colors.wantsBlur = false;
            colors.gradient = true;
            colors.accent = themeAccent;
            COLORREF top = MixColors(themeAccent, g_popup.dark ? RGB(16, 16, 20)
                                                               : RGB(255, 255, 255),
                                     g_popup.dark ? 0.35f : 0.30f);
            COLORREF bottom = MixColors(themeAccent, g_popup.dark ? RGB(8, 8, 12)
                                                                  : RGB(238, 238, 242),
                                        g_popup.dark ? 0.72f : 0.62f);
            colors.background = top;
            colors.background2 = bottom;
            COLORREF middle = MixColors(top, bottom, 0.5f);
            float luminance = (0.299f * GetRValue(middle) + 0.587f * GetGValue(middle) +
                               0.114f * GetBValue(middle)) /
                              255.0f;
            bool lightText = luminance < 0.55f;
            colors.text = lightText ? RGB(255, 255, 255) : RGB(16, 16, 20);
            colors.dimText = lightText ? RGB(225, 228, 235) : RGB(70, 72, 82);
            colors.field = MixColors(middle, lightText ? RGB(0, 0, 0) : RGB(255, 255, 255),
                                     0.25f);
            colors.shade = lightText ? RGB(255, 255, 255) : RGB(0, 0, 0);
            colors.hoverOpacity = lightText ? 0.20f : 0.10f;
            colors.pressedOpacity = lightText ? 0.12f : 0.06f;
            colors.border = colors.shade;
            colors.borderOpacity = 0.35f;
            colors.sheenOpacity = 0.12f;
            return colors;
        }
        case PopupTheme::Auto:
        default:
            break;
    }

    // Automatic: exactly the classic colours. The blurred-background
    // setting decides the blur, popupOpacity its strength.
    colors.wantsBlur = g_settings.blurredPopup;
    colors.blurBase = TintedBackground(g_popup.dark ? RGB(32, 32, 32) : RGB(243, 243, 243));
    if (g_popup.dark) {
        colors.background = TintedBackground(RGB(44, 44, 44));
        colors.field = RGB(50, 50, 50);
        colors.text = RGB(255, 255, 255);
        colors.dimText = RGB(170, 170, 170);
        colors.shade = RGB(255, 255, 255);
        colors.hoverOpacity = 0.10f;
        colors.pressedOpacity = 0.05f;
    } else {
        colors.background = TintedBackground(RGB(249, 249, 249));
        colors.field = RGB(255, 255, 255);
        colors.text = RGB(0, 0, 0);
        colors.dimText = RGB(96, 96, 96);
        colors.shade = RGB(0, 0, 0);
        colors.hoverOpacity = 0.07f;
        colors.pressedOpacity = 0.035f;
    }
    return colors;
}

// The corner radius in pixels, from the setting.
int CornerRadiusPx() {
    static const int kRadius[] = {6, 10, 16};
    return Px(kRadius[std::clamp(g_settings.cornerRadius, 0, 2)]);
}

// Asks DWM for matching window corners (small radius gets
// DWM's small rounding; medium/large its normal rounding -- DWM has no
// larger option, the drawn border carries the rest of the effect).
void ApplyCornerPreference(HWND window) {
    DWORD cornerPreference = g_settings.cornerRadius == 0 ? 3 : 2;  // ROUNDSMALL / ROUND
    DwmSetWindowAttribute(window, 33, &cornerPreference, sizeof(cornerPreference));
}


// --- Liquid Glass with real refraction -------------------------
//
// The "Liquid Glass" was frosted glass: blur plus a bright rim. The
// real material refracts: the rim bends the background like a lens, with
// specular highlights and more saturated colour. Windows' blur cannot do
// that, so we do it ourselves:
//
//   1. Just before the popup/panel/search window is shown, the screen
//      rectangle it will cover is captured into memory (BitBlt from the
//      screen DC; the window is still hidden, so it isn't in the shot).
//   2. The background is rendered once from that capture: blurred in the
//      middle, sampled with a growing offset towards the centre near the
//      rim (the lens bend), a touch of chromatic aberration on the rim,
//      saturation/brightness lifted, a veil of the theme colour for text
//      readability, specular light on the top/left rim and a soft inner
//      shadow at the bottom.
//   3. The rendered background is cached and reused; animation frames
//      only scale/fade the finished picture.
//
// The capture lives only in RAM, is cleared when the window closes, and
// is never saved or logged.
//
// Hybrid live glass: a frozen background looked wrong,
// so when the DWM acrylic blur is available the middle of the window is
// left semi-transparent (premultiplied veil colour at low alpha) and
// Windows shows the live blurred background there -- video, animated
// wallpaper and moving windows keep moving inside the glass. Only the
// rim band is opaque refracted capture, where the lens bend lives, with
// a smoothstep alpha/colour transition into the live centre so there is
// no seam. During the opening animation the rim capture scales with the
// window; the centre is live throughout. If the blur is unavailable
// (Windows transparency off) the whole background is the opaque
// refracted capture; if the capture fails, frosted glass over
// DWM blur. High contrast never refracts.
//
// From a screenshot on a dark blue winter
// wallpaper: the live centre read as a dark flat panel (acrylic tint
// + luminosity + dark canvas veil stacked), and the rim showed
// rainbow barcode stripes (bend Px(30) + 2.5px fringe + fully sharp
// rim sampling on fine detail). Fixes: plain untinted blur under the
// centre, a much lighter veil coloured from the captured backdrop's
// average (lifted towards white, darkened only when a bright backdrop
// fights white text), and a gentler lens -- less bend, fringe and
// sharpness, narrower rim -- so shapes bend without fringing.

struct LiquidBackdrop {
    std::vector<Pixel> sharp;    // The capture, as-is.
    std::vector<Pixel> blurred;  // The same, blurred (down/up sampled).
    int width = 0;
    int height = 0;
    int blurredWidth = 0;   // The blurred copy is third-size.
    int blurredHeight = 0;
    float averageLuminance = 0.5f;  // 0 dark .. 1 bright, for the veil.
    float averageR = 128, averageG = 128, averageB = 128;  // Veil colour.
    float busy = 0;  // 0 uniform backdrop .. 1 busy/textured.
    unsigned serial = 0;            // Changes per capture (frame hash).
    IconCanvas rendered;            // Cached rendered background.
    uint64_t renderedKey = 0;
    bool valid = false;
    void Clear() {
        // Swap with empty vectors so the captured pixels' memory is
        // actually released, not just marked unused (vector::clear
        // keeps the buffer).
        std::vector<Pixel>().swap(sharp);
        std::vector<Pixel>().swap(blurred);
        rendered = IconCanvas();
        renderedKey = 0;
        width = height = blurredWidth = blurredHeight = 0;
        valid = false;
    }
};
LiquidBackdrop g_popupBackdrop;
LiquidBackdrop g_panelBackdrop;
LiquidBackdrop g_searchBackdrop;
unsigned g_backdropSerial = 0;

bool CaptureBackdrop(LiquidBackdrop& backdrop, const RECT& screenRect) {
    backdrop.Clear();
    int width = (int)(screenRect.right - screenRect.left);
    int height = (int)(screenRect.bottom - screenRect.top);
    if (width <= 0 || height <= 0 || width > 4096 || height > 4096) {
        return false;
    }
    HDC screen = GetDC(nullptr);
    if (!screen) {
        return false;
    }
    HDC memory = CreateCompatibleDC(screen);
    BITMAPINFO info = {};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height;  // Top-down.
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bitmap =
        CreateDIBSection(screen, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    bool ok = false;
    if (memory && bitmap && bits) {
        HGDIOBJ previous = SelectObject(memory, bitmap);
        // CAPTUREBLT so layered windows behind the popup (taskbar, other
        // popups) appear as they look on screen.
        ok = BitBlt(memory, 0, 0, width, height, screen, screenRect.left,
                    screenRect.top, SRCCOPY | CAPTUREBLT) != FALSE;
        if (ok) {
            backdrop.sharp.assign((const Pixel*)bits,
                                  (const Pixel*)bits + (size_t)width * height);
        }
        SelectObject(memory, previous);
    }
    if (bitmap) {
        DeleteObject(bitmap);
    }
    if (memory) {
        DeleteDC(memory);
    }
    ReleaseDC(nullptr, screen);
    if (!ok) {
        backdrop.Clear();
        return false;
    }

    // Screen captures have no meaningful alpha; make it opaque and note
    // the average brightness (sampled) for the readability veil.
    double luminanceSum = 0, sumR = 0, sumG = 0, sumB = 0;
    double luminanceSqSum = 0, edgeSum = 0;
    long long samples = 0, edgeSamples = 0;
    for (size_t i = 0; i < backdrop.sharp.size(); i++) {
        Pixel& pixel = backdrop.sharp[i];
        pixel.a = 255;
        if ((i & 15) == 0) {
            double lum = 0.299 * pixel.r + 0.587 * pixel.g + 0.114 * pixel.b;
            luminanceSum += lum;
            luminanceSqSum += lum * lum;
            // Edge density: how much the backdrop changes a few pixels
            // over (text/windows score high, a plain wallpaper low).
            size_t j = i + 4;
            if (j < backdrop.sharp.size() &&
                (j % (size_t)width) > (i % (size_t)width)) {
                const Pixel& other = backdrop.sharp[j];
                edgeSum += std::abs((int)pixel.r - other.r) +
                           std::abs((int)pixel.g - other.g) +
                           std::abs((int)pixel.b - other.b);
                edgeSamples++;
            }
            sumR += pixel.r;
            sumG += pixel.g;
            sumB += pixel.b;
            samples++;
        }
    }
    backdrop.averageLuminance =
        samples ? (float)(luminanceSum / samples / 255.0) : 0.5f;
    if (samples) {
        double mean = luminanceSum / samples;
        double variance = std::max(0.0, luminanceSqSum / samples - mean * mean);
        float spread = (float)std::min(1.0, std::sqrt(variance) / 70.0);
        float edges = edgeSamples
                          ? (float)std::min(1.0, edgeSum / edgeSamples / 90.0)
                          : 0.0f;
        backdrop.busy = std::clamp(0.45f * spread + 0.55f * edges, 0.0f, 1.0f);
        backdrop.averageR = (float)(sumR / samples);
        backdrop.averageG = (float)(sumG / samples);
        backdrop.averageB = (float)(sumB / samples);
    }

    // Blur by shrinking 3x (box average; lighter than the
    // original 4x, so the background stays recognisable through the
    // glass). The small picture is kept as
    // is and sampled bilinearly by the renderer, which is smooth enough
    // for the middle of the glass and much cheaper than growing it back
    // to full size here.
    int smallWidth = std::max(1, width / 3), smallHeight = std::max(1, height / 3);
    backdrop.blurred.assign((size_t)smallWidth * smallHeight, Pixel{0, 0, 0, 255});
    for (int y = 0; y < smallHeight; y++) {
        int y0 = y * height / smallHeight,
            y1 = std::max(y0 + 1, (y + 1) * height / smallHeight);
        for (int x = 0; x < smallWidth; x++) {
            int x0 = x * width / smallWidth,
                x1 = std::max(x0 + 1, (x + 1) * width / smallWidth);
            int sumB = 0, sumG = 0, sumR = 0, count = 0;
            for (int sy = y0; sy < y1; sy++) {
                const Pixel* row = &backdrop.sharp[(size_t)sy * width];
                for (int sx = x0; sx < x1; sx++) {
                    sumB += row[sx].b;
                    sumG += row[sx].g;
                    sumR += row[sx].r;
                    count++;
                }
            }
            backdrop.blurred[(size_t)y * smallWidth + x] = {
                (BYTE)(sumB / count), (BYTE)(sumG / count), (BYTE)(sumR / count), 255};
        }
    }
    backdrop.blurredWidth = smallWidth;
    backdrop.blurredHeight = smallHeight;

    backdrop.width = width;
    backdrop.height = height;
    backdrop.serial = ++g_backdropSerial;
    backdrop.valid = true;
    return true;
}

// [refraction-core-begin]
// Renders the liquid-glass background at canvas size w x h from a captured
// backdrop: `sharp` at bw x bh, `blurred` at sw x sh (third size is
// fine, it is sampled bilinearly). Pure pixel maths, no Windows calls, so
// it can be measured off-line. `veil` is the theme colour laid over the
// glass at `veilAmount` (0..1) for text readability. `ca` is the
// chromatic aberration at the rim in pixels, `specularScale` multiplies
// the rim light, `saturation` is the colour lift (1 = unchanged).
// `centerAlpha` > 0 selects clear-centre mode: the middle is
// premultiplied dimming colour (centerR/G/B) at that alpha and NOTHING
// sits under the window there, so the real sharp live background shows
// through; it fades into the opaque refracted rim. 0 renders the full
// opaque capture (transparency off).
std::vector<Pixel> RenderLiquidPixels(const Pixel* sharp, int bw, int bh,
                                      const Pixel* blurred, int sw, int sh, int w,
                                      int h, float radius, float rimWidth,
                                      float bend, float veilR, float veilG,
                                      float veilB, float veilAmount, float ca,
                                      float specularScale, float saturation,
                                      float centerAlpha, float centerR = 0,
                                      float centerG = 0, float centerB = 0,
                                      float shadowScale = 1.0f,
                                      float shadowGainOverride = -1.0f) {
    std::vector<Pixel> out((size_t)std::max(0, w) * std::max(0, h),
                           Pixel{0, 0, 0, 0});
    if (!sharp || !blurred || bw <= 0 || bh <= 0 || sw <= 0 || sh <= 0 || w <= 0 ||
        h <= 0) {
        return out;
    }
    auto sample = [](const Pixel* image, int iw, int ih, float sx, float sy,
                     float* r, float* g, float* b) {
        sx = std::clamp(sx, 0.0f, (float)(iw - 1));
        sy = std::clamp(sy, 0.0f, (float)(ih - 1));
        int x0 = (int)sx, y0 = (int)sy;
        int x1 = std::min(x0 + 1, iw - 1), y1 = std::min(y0 + 1, ih - 1);
        float fx = sx - x0, fy = sy - y0;
        const Pixel& a = image[(size_t)y0 * iw + x0];
        const Pixel& bb = image[(size_t)y0 * iw + x1];
        const Pixel& c = image[(size_t)y1 * iw + x0];
        const Pixel& d = image[(size_t)y1 * iw + x1];
        float w00 = (1 - fx) * (1 - fy), w10 = fx * (1 - fy);
        float w01 = (1 - fx) * fy, w11 = fx * fy;
        *r = a.r * w00 + bb.r * w10 + c.r * w01 + d.r * w11;
        *g = a.g * w00 + bb.g * w10 + c.g * w01 + d.g * w11;
        *b = a.b * w00 + bb.b * w10 + c.b * w01 + d.b * w11;
    };
    // Saturation lift + a touch of contrast + veil, folded into one
    // affine step: out = keep * (k * (sat * c + (1 - sat) * grey) + m)
    // + veil * veilAmount, with k/m the contrast around mid-grey.
    const float sat = saturation;
    const float contrast = 1.04f * 1.01f;  // Contrast, near-neutral light.
    const float lift = -0.04f * 128.0f * 1.01f;
    const float keep = 1.0f - veilAmount;
    const float addR = veilR * veilAmount + keep * lift;
    const float addG = veilG * veilAmount + keep * lift;
    const float addB = veilB * veilAmount + keep * lift;

    float centerX = w / 2.0f, centerY = h / 2.0f;
    float halfW = w / 2.0f, halfH = h / 2.0f;
    float scaleX = (float)bw / w, scaleY = (float)bh / h;
    float blurScaleX = (float)sw / w, blurScaleY = (float)sh / h;
    // Fixed-point column mapping for the blurred backdrop, for the fast
    // interior path below (most pixels are interior).
    std::vector<int> blurColumn(w), blurWeight(w);
    for (int x = 0; x < w; x++) {
        float sx = std::clamp((x + 0.5f) * blurScaleX - 0.5f, 0.0f, (float)(sw - 1));
        blurColumn[x] = (int)sx;
        blurWeight[x] = std::min(256, (int)std::lround((sx - (int)sx) * 256));
    }
    // The affine finish in fixed point (x256) for the interior path.
    int sat256 = (int)std::lround(keep * contrast * sat * 256);
    int grey256 = (int)std::lround(keep * contrast * (1.0f - sat) * 256);
    int addR256 = (int)std::lround(addR * 256), addG256 = (int)std::lround(addG * 256),
        addB256 = (int)std::lround(addB * 256);
    for (int y = 0; y < h; y++) {
        float py = y + 0.5f - centerY;
        float qy = std::fabs(py) - (halfH - radius);
        float blurY = (y + 0.5f) * blurScaleY - 0.5f;
        float sharpY = (y + 0.5f) * scaleY - 0.5f;
        int blurRow0 = std::clamp((int)blurY, 0, sh - 1);
        int blurRow1 = std::min(blurRow0 + 1, sh - 1);
        int blurWeightY = std::min(
            256, (int)std::lround((std::clamp(blurY, 0.0f, (float)(sh - 1)) - blurRow0) * 256));
        const Pixel* blurTop = &blurred[(size_t)blurRow0 * sw];
        const Pixel* blurBottom = &blurred[(size_t)blurRow1 * sw];
        Pixel* row = &out[(size_t)y * w];
        for (int x = 0; x < w; x++) {
            float px = x + 0.5f - centerX;
            float qx = std::fabs(px) - (halfW - radius);
            float outsideX = std::max(qx, 0.0f);
            float outsideY = std::max(qy, 0.0f);
            float outside = (outsideX > 0 && outsideY > 0)
                                ? std::hypot(outsideX, outsideY)
                                : std::max(outsideX, outsideY);
            float distance = outside + std::min(std::max(qx, qy), 0.0f) - radius;
            float coverage = std::clamp(0.5f - distance, 0.0f, 1.0f);
            if (coverage <= 0) {
                continue;
            }
            float rim = std::clamp(1.0f - (-distance) / rimWidth, 0.0f, 1.0f);
            float r, g, b;
            float specular = 0, shadow = 0;
            if (rim <= 0 && centerAlpha > 0) {
                // Clear centre: just the dimming colour at
                // low alpha, premultiplied; no acrylic underneath,
                // so the real background shows through sharp and
                // live, moving wallpaper included.
                row[x] = {(BYTE)std::lround(centerB * centerAlpha),
                          (BYTE)std::lround(centerG * centerAlpha),
                          (BYTE)std::lround(centerR * centerAlpha),
                          (BYTE)std::lround(centerAlpha * 255)};
                continue;
            }
            if (rim <= 0) {
                // The middle of the glass: plain blurred backdrop, in
                // fixed point. Coverage is 1 this far from the edge.
                int x0 = blurColumn[x];
                int x1 = std::min(x0 + 1, sw - 1);
                int fx = blurWeight[x], fy = blurWeightY;
                const Pixel& a = blurTop[x0];
                const Pixel& bb = blurTop[x1];
                const Pixel& c = blurBottom[x0];
                const Pixel& d = blurBottom[x1];
                auto mix = [&](BYTE Pixel::*channel) {
                    int top = a.*channel * (256 - fx) + bb.*channel * fx;
                    int bottom = c.*channel * (256 - fx) + d.*channel * fx;
                    return (top * (256 - fy) + bottom * fy + 32768) >> 16;
                };
                int ir = mix(&Pixel::r), ig = mix(&Pixel::g), ib = mix(&Pixel::b);
                int grey = (77 * ir + 150 * ig + 29 * ib) >> 8;
                auto finishInt = [&](int value, int add) {
                    int v = (sat256 * value + grey256 * grey + add + 128) >> 8;
                    return (BYTE)std::clamp(v, 0, 255);
                };
                row[x] = {finishInt(ib, addB256), finishInt(ig, addG256),
                          finishInt(ir, addR256), 255};
                continue;
            } else {
                // Outward normal of the rounded rectangle at this pixel.
                float dirX, dirY;
                if (qx > 0 && qy > 0) {
                    float vx = px - (px < 0 ? -1.0f : 1.0f) * (halfW - radius);
                    float vy = py - (py < 0 ? -1.0f : 1.0f) * (halfH - radius);
                    float length = std::max(0.001f, std::hypot(vx, vy));
                    dirX = vx / length;
                    dirY = vy / length;
                } else if (qx > qy) {
                    dirX = px < 0 ? -1.0f : 1.0f;
                    dirY = 0;
                } else {
                    dirX = 0;
                    dirY = py < 0 ? -1.0f : 1.0f;
                }
                // Lens bend: sampling towards the centre makes the
                // background look pushed outwards at the edge. The
                // profile is steep like a real lens: almost nothing
                // until the last stretch, maximum right at the edge.
                float bendAmount = bend * (0.05f * rim + 0.95f * rim * rim * rim * rim);
                float baseX = (x + 0.5f) * scaleX - 0.5f - dirX * bendAmount * scaleX;
                float baseY = sharpY - dirY * bendAmount * scaleY;
                float blurR, blurG, blurB;
                sample(blurred, sw, sh,
                       (x + 0.5f) * blurScaleX - 0.5f - dirX * bendAmount * blurScaleX,
                       blurY - dirY * bendAmount * blurScaleY, &blurR, &blurG, &blurB);
                // Sharper bent background on the rim, with a touch of
                // chromatic aberration (red/blue sampled either side).
                float fringe = ca * rim * rim;
                float sharpR, sharpG, sharpB, tmpR, tmpG, tmpB;
                sample(sharp, bw, bh, baseX - dirX * fringe * scaleX,
                       baseY - dirY * fringe * scaleY, &sharpR, &tmpG, &tmpB);
                sample(sharp, bw, bh, baseX, baseY, &tmpR, &sharpG, &tmpB);
                sample(sharp, bw, bh, baseX + dirX * fringe * scaleX,
                       baseY + dirY * fringe * scaleY, &tmpR, &tmpG, &sharpB);
                // never fully sharp -- a fully sharp rim on
                // fine detail turned into rainbow barcode stripes.
                // Keeping a quarter of the blurred sample softens the
                // fringe while the bend still reads as a lens.
                float sharpMix = std::min(0.75f, rim * rim * 0.9f);
                r = blurR + (sharpR - blurR) * sharpMix;
                g = blurG + (sharpG - blurG) * sharpMix;
                b = blurB + (sharpB - blurB) * sharpMix;
                // Rim light like the real material: a thin fresnel
                // thread all the way round the edge, a stronger
                // specular highlight along the top, a softer second
                // reflection along the bottom, and a faint inner
                // shadow just under the top edge (the glass thickness).
                float thread =
                    std::clamp(1.0f - std::fabs(distance + 1.0f) / 2.5f, 0.0f, 1.0f);
                float band =
                    std::clamp(1.0f - std::fabs(distance + 2.0f) / 6.0f, 0.0f, 1.0f);
                float topLight = std::clamp(-dirY, 0.0f, 1.0f);
                float bottomLight = std::clamp(dirY, 0.0f, 1.0f);
                // rim light a touch stronger, so the now
                // clearer glass still separates from the background.
                specular = specularScale *
                           (thread * 52.0f + band * topLight * 96.0f +
                            band * bottomLight * 44.0f +
                            band * std::clamp(-dirX, 0.0f, 1.0f) * 26.0f);
                float underTop =
                    std::clamp(1.0f - std::fabs(distance + 3.5f) / 4.5f, 0.0f, 1.0f);
                // adaptive shadow layer: separation shadow is
                // stronger over busy/textured backdrops, near-absent
                // over plain bright ones (shadowScale from the caller).
                // in clear-centre mode the inner shadow
                // made a dark rectangular frame against the live
                // centre; keep only a whisper right at the edge.
                float shadowGain = shadowGainOverride >= 0
                                       ? shadowGainOverride
                                       : (centerAlpha > 0 ? 0.35f : 1.0f);
                shadow = shadowScale * shadowGain *
                         (band * bottomLight * 26.0f + underTop * topLight * 20.0f);
            }
            float grey = 0.299f * r + 0.587f * g + 0.114f * b;
            float base = keep * contrast * (1.0f - sat) * grey;
            float fr = keep * contrast * sat * r + base + addR + specular - shadow;
            float fg = keep * contrast * sat * g + base + addG + specular - shadow;
            float fb = keep * contrast * sat * b + base + addB + specular - shadow;
            // Clear-centre mode: alpha ramps from the see-through
            // centre to the opaque rim. The colour is NOT
            // blended towards the dimming colour any more -- that
            // pulled the whole transition band towards near-black
            // (dark mode) while alpha rose, painting the dark
            // rectangular frame seen around the live centre.
            // Premultiplication already mixes with the live
            // background; the rim colour stays the refracted
            // capture, brightened a touch to match the centre,
            // and the ramp is wider (0 -> 0.85 of the rim) so the
            // inner boundary of the band disappears.
            float alpha = 1.0f;
            if (centerAlpha > 0) {
                float t = std::clamp(rim / 0.85f, 0.0f, 1.0f);
                float smooth = t * t * (3 - 2 * t);
                alpha = centerAlpha + (1.0f - centerAlpha) * smooth;
                float rimLift = 1.0f + 0.10f * smooth;
                fr *= rimLift;
                fg *= rimLift;
                fb *= rimLift;
            }
            float premultiply = coverage * alpha;
            auto finish = [&](float value) {
                return (BYTE)std::lround(std::clamp(value, 0.0f, 255.0f) * premultiply);
            };
            row[x] = {finish(fb), finish(fg), finish(fr),
                      (BYTE)std::lround(premultiply * 255)};
        }
    }
    return out;
}
// [refraction-core-end]

// The rendered liquid background, at the capture's size, from the cache
// when nothing it depends on has changed. Callers stretch it if their
// window has since resized (the search window does while typing), so
// refraction is rendered once per opening, never per resize or frame.
// Materialize modulation. While opening/closing, a second
// background is rendered once with lensing scaled down (0.3) and the
// animation crossfades between the two finished frames, so the material
// appears by its lensing growing -- Apple's materialize -- instead of a
// plain fade. 1 at rest.
float g_liquidLensingScale = 1.0f;

// surfaces: 0 = group popup (Clear centre), 1 = settings panel
// (Regular: lots of
// small text, readability first), 2 = search (in between).
const IconCanvas* LiquidBackground(LiquidBackdrop& backdrop,
                                   const PopupColors& colors, bool clearCentre,
                                   int surface = 0) {
    if (!backdrop.valid) {
        return nullptr;
    }
    int width = backdrop.width, height = backdrop.height;
    // intensity: light / medium / strong scale the lens
    // bend, chromatic fringe, rim light, saturation and veil together,
    // so the material can be tuned live from the settings.
    // gentler lens: a stronger bend/fringe/sharpness made
    // rainbow barcode stripes on fine detail (seen in testing).
    static const float kBend[] = {14.0f, 22.0f, 32.0f};        // 96-dpi px.
    static const float kFringe[] = {0.7f, 1.2f, 2.0f};         // Pixels.
    static const float kSpecular[] = {0.8f, 1.05f, 1.3f};
    static const float kSaturation[] = {1.30f, 1.38f, 1.48f};
    static const float kVeilScale[] = {0.75f, 1.0f, 1.3f};
    int intensity = std::clamp(g_settings.liquidIntensity, 0, 2);
    // Veil: clear glass, from the user's background-strength setting,
    // strengthened smoothly only when the captured background fights
    // the text colour (bright behind white text, dark behind dark
    // text). The veil is much lighter than an earlier attempt, whose
    // the acrylic tint made the centre a dark panel.
    float veilAmount =
        std::clamp(0.03f + g_settings.popupOpacity * 0.0015f, 0.03f, 0.18f) *
        kVeilScale[intensity];
    if (g_popup.dark && backdrop.averageLuminance > 0.55f) {
        veilAmount += 0.14f * std::min(1.0f, (backdrop.averageLuminance - 0.55f) / 0.35f);
    }
    if (!g_popup.dark && backdrop.averageLuminance < 0.35f) {
        veilAmount += 0.14f * std::min(1.0f, (0.35f - backdrop.averageLuminance) / 0.35f);
    }
    // Regular variant (Apple HIG: popovers with text): the veil
    // also answers how busy the backdrop is -- more separation over
    // text/texture, almost none over a plain bright backdrop -- and
    // reduced transparency (no live blur) gets a frostier veil.
    veilAmount += backdrop.busy * 0.07f;
    if (!clearCentre) {
        veilAmount += 0.10f;
    } else {
        // the rim veil darkened the refracting band
        // against the clear live centre (dark frame); in Clear
        // mode the dimming layer does the readability work, so
        // the rim keeps only a hint of veil.
        veilAmount *= 0.40f;
    }
    veilAmount = std::min(veilAmount, 0.42f);
    if (surface == 1) {
        // Regular panel: strong veil over the blurred
        // capture centre (below), adaptive to how busy/bright the
        // backdrop is. The rim keeps the same veil, so the panel
        // reads as one frosted material, lens rim included.
        float fight = g_popup.dark
                          ? std::clamp((backdrop.averageLuminance - 0.45f) / 0.45f,
                                       0.0f, 1.0f)
                          : std::clamp((0.55f - backdrop.averageLuminance) / 0.45f,
                                       0.0f, 1.0f);
        veilAmount = std::clamp(
            (0.55f + backdrop.busy * 0.08f + fight * 0.15f) *
                std::clamp(g_settings.popupOpacity / 60.0f, 0.85f, 1.15f),
            0.48f, 0.75f);
    }
    // clear centre (Apple Clear variant + adaptive
    // dimming): nothing under the window centre, only this dimming
    // layer in the canvas, so the real background shows through
    // sharp and live and the glass is defined by its rim. Dark
    // mode (white text): ~0.06 over a dark backdrop, rising to
    // ~0.30 over a bright one (Apple's ~35% dimming for Clear).
    // Light mode (dark text) mirrors it with a light veil. Busy
    // backdrops dim a little more; popupOpacity stays the user's
    // lever, scaled gently around its default.
    float centerAlpha = 0.0f;
    float centerR = 0, centerG = 0, centerB = 0;
    if (clearCentre) {
        float lum = backdrop.averageLuminance;
        if (g_popup.dark) {
            float t = std::clamp((lum - 0.35f) / 0.55f, 0.0f, 1.0f);
            centerAlpha = 0.06f + 0.24f * t * t * (3 - 2 * t);
            centerR = 10.0f;
            centerG = 12.0f;
            centerB = 18.0f;
        } else {
            float t = std::clamp((0.55f - lum) / 0.50f, 0.0f, 1.0f);
            centerAlpha = 0.08f + 0.22f * t * t * (3 - 2 * t);
            centerR = 248.0f;
            centerG = 250.0f;
            centerB = 252.0f;
        }
        centerAlpha += backdrop.busy * 0.05f;
        centerAlpha *= std::clamp(g_settings.popupOpacity / 60.0f, 0.5f, 1.5f);
        centerAlpha = std::clamp(centerAlpha, 0.03f, 0.35f);
        if (surface == 2) {
            // search: medium text over the live centre, so
            // dim noticeably more than the popup, less than the
            // panel's Regular frost.
            centerAlpha = std::clamp(centerAlpha + 0.16f, 0.22f, 0.45f);
        }
        if (surface == 1) {
            // Regular panel (Apple: popovers/alerts with a
            // lot of text blur and adjust luminosity; Clear is for
            // media with bold bright content on top). Centre =
            // blurred capture under the strong veil above, opaque:
            // the backdrop stays hinted, small text stays crisp.
            // The panel is transient, so a frozen blurred centre
            // is the right trade; the rim still refracts.
            centerAlpha = 0.0f;
        }
    }
    // Veil colour from the backdrop itself, so the glass tints like
    // the scene behind it. (Apple Regular: darker glass
    // over dark scenes, lighter over bright ones): in dark mode the
    // average is NOT lifted towards white over a dark backdrop --
    // that lift, plus acrylic's luminosity pass, made the
    // centre milky pale with white text drowning in it. The lift
    // only grows as the backdrop itself gets brighter. Only when a
    // bright backdrop fights white text does it swing dark for
    // readability; a hint of the theme/group colour is mixed in.
    float veilR = backdrop.averageR, veilG = backdrop.averageG,
          veilB = backdrop.averageB;
    {
        float lift = g_popup.dark
                         ? std::clamp((backdrop.averageLuminance - 0.25f) * 0.5f,
                                      0.0f, 0.30f)
                         : 0.50f;
        veilR += (255.0f - veilR) * lift;
        veilG += (255.0f - veilG) * lift;
        veilB += (255.0f - veilB) * lift;
        if (g_popup.dark && backdrop.averageLuminance > 0.65f) {
            float darken =
                std::min(0.5f, (backdrop.averageLuminance - 0.65f) * 1.4f);
            veilR += (40.0f - veilR) * darken;
            veilG += (45.0f - veilG) * darken;
            veilB += (55.0f - veilB) * darken;
        }
        // tint as a tone ramp, not a solid fill: the group/theme
        // tint is mapped onto the backdrop's own luminance (darker
        // glass over dark scenes, lighter over bright ones, dynamic
        // range compressed towards the middle) and mixed in gently.
        float tintR = (float)GetRValue(colors.background);
        float tintG = (float)GetGValue(colors.background);
        float tintB = (float)GetBValue(colors.background);
        float tintLum = 0.299f * tintR + 0.587f * tintG + 0.114f * tintB;
        float targetLum = 25.0f + backdrop.averageLuminance * 150.0f;
        float ramp = tintLum > 1.0f ? targetLum / tintLum : 1.0f;
        ramp = std::clamp(ramp, 0.35f, 2.2f);
        float tintMix = 0.08f + 0.10f * backdrop.averageLuminance;
        veilR += (std::min(255.0f, tintR * ramp) - veilR) * tintMix;
        veilG += (std::min(255.0f, tintG * ramp) - veilG) * tintMix;
        veilB += (std::min(255.0f, tintB * ramp) - veilB) * tintMix;
        if (surface == 1) {
            // Panel veil leans on the theme background colour
            // (dark neutral in dark mode, light in light mode) so
            // primary and dim/secondary text keep contrast on any
            // backdrop, bright or dark.
            veilR += (tintR - veilR) * 0.65f;
            veilG += (tintG - veilG) * 0.65f;
            veilB += (tintB - veilB) * 0.65f;
        }
    }
    uint64_t key = backdrop.serial * 1000003ULL +
                   (uint64_t)colors.background * 17 +
                   (uint64_t)g_settings.cornerRadius * 7 +
                   (uint64_t)intensity * 131 + (clearCentre ? 977ULL : 0ULL) +
                   (uint64_t)surface * 31337ULL +
                   (uint64_t)std::lround(veilAmount * 1000) +
                   (uint64_t)std::lround(veilR) * 10000019ULL +
                   (uint64_t)std::lround(veilG) * 100003ULL +
                   (uint64_t)std::lround(veilB) * 101ULL +
                   (uint64_t)std::lround(g_liquidLensingScale * 100) * 1000003ULL +
                   (uint64_t)std::lround(backdrop.busy * 100) * 7919ULL +
                   (uint64_t)std::lround(centerAlpha * 1000) * 104729ULL;
    if (backdrop.renderedKey != key || backdrop.rendered.Width() != width ||
        backdrop.rendered.Height() != height) {
        IconCanvas canvas(width, height);
        float radius = (float)CornerRadiusPx();
        // thickness by size (Apple: larger elements are thicker
        // glass -- deeper shadow, more pronounced lensing, softer
        // scattering; small ones lighter). Gentle scale only.
        float thickness =
            std::clamp(std::min(width, height) / (float)Px(380), 0.82f, 1.22f);
        float rimWidth = std::clamp(std::min(width, height) * 0.10f, (float)Px(12),
                                    (float)Px(24)) *
                         thickness;
        float shadowScale = (0.35f + 0.95f * backdrop.busy) * thickness;
        canvas.MutablePixels() = RenderLiquidPixels(
            backdrop.sharp.data(), backdrop.width, backdrop.height,
            backdrop.blurred.data(), backdrop.blurredWidth, backdrop.blurredHeight,
            width, height, radius, rimWidth,
            (float)Px((int)kBend[intensity]) * thickness * g_liquidLensingScale,
            veilR, veilG, veilB, veilAmount,
            kFringe[intensity] * g_liquidLensingScale,
            kSpecular[intensity] * (0.55f + 0.45f * g_liquidLensingScale),
            kSaturation[intensity], centerAlpha, centerR, centerG, centerB,
            shadowScale, surface == 1 ? 0.35f : -1.0f);
        backdrop.rendered = std::move(canvas);
        backdrop.renderedKey = key;
    }
    return &backdrop.rendered;
}

bool LiquidRefractionActive(const LiquidBackdrop& backdrop) {
    return g_settings.popupTheme == PopupTheme::Liquid && !g_popup.highContrast &&
           backdrop.valid;
}

// Paints a window's themed background into its canvas:
// gradient or solid fill when opaque, nothing but sheen and border over
// the blur when glass. Shared by popup, settings panel and search, so
// the three always match. Called once per fresh drawing; animation
// frames reuse the cached picture.
void DrawThemeBackground(IconCanvas& canvas, const PopupColors& colors, bool glass,
                         LiquidBackdrop* backdrop = nullptr, int surface = 0) {
    int width = canvas.Width(), height = canvas.Height();
    // Liquid Glass refracts the captured backdrop. The
    // rendered background already carries the fresnel rim light and
    // inner shadows; drops the flat painted border stroke that
    // used to sit on top of it (it read as a drawn outline, not glass).
    if (backdrop && LiquidRefractionActive(*backdrop)) {
        if (const IconCanvas* background = LiquidBackground(*backdrop, colors, glass, surface)) {
            if (background->Width() == width && background->Height() == height) {
                canvas.MutablePixels() = background->Pixels();
            } else {
                // Stretched copy (window resized since the capture).
                const std::vector<Pixel>& source = background->Pixels();
                int sourceWidth = background->Width();
                int sourceHeight = background->Height();
                std::vector<Pixel>& target = canvas.MutablePixels();
                for (int y = 0; y < height; y++) {
                    float fy = std::clamp((y + 0.5f) * sourceHeight / height - 0.5f,
                                          0.0f, (float)(sourceHeight - 1));
                    int y0 = (int)fy, y1 = std::min(y0 + 1, sourceHeight - 1);
                    int weightY = std::min(256, (int)std::lround((fy - y0) * 256));
                    const Pixel* row0 = &source[(size_t)y0 * sourceWidth];
                    const Pixel* row1 = &source[(size_t)y1 * sourceWidth];
                    Pixel* targetRow = &target[(size_t)y * width];
                    for (int x = 0; x < width; x++) {
                        float fx = std::clamp((x + 0.5f) * sourceWidth / width - 0.5f,
                                              0.0f, (float)(sourceWidth - 1));
                        int x0 = (int)fx, x1 = std::min(x0 + 1, sourceWidth - 1);
                        int weightX = std::min(256, (int)std::lround((fx - x0) * 256));
                        auto mix = [&](BYTE Pixel::*channel) {
                            int top = row0[x0].*channel * (256 - weightX) +
                                      row0[x1].*channel * weightX;
                            int bottom = row1[x0].*channel * (256 - weightX) +
                                         row1[x1].*channel * weightX;
                            return (BYTE)((top * (256 - weightY) + bottom * weightY +
                                           32768) >>
                                          16);
                        };
                        targetRow[x] = {mix(&Pixel::b), mix(&Pixel::g), mix(&Pixel::r),
                                        mix(&Pixel::a)};
                    }
                }
            }
            return;
        }
    }
    if (!glass) {
        if (colors.gradient) {
            canvas.FillVerticalGradient(colors.background, colors.background2);
        } else {
            canvas.FillAll(colors.background);
        }
    }
    if (colors.sheenOpacity > 0) {
        canvas.SheenBand(0.42f, colors.sheenOpacity, (float)CornerRadiusPx());
    }
    if (colors.borderOpacity > 0) {
        float radius = (float)CornerRadiusPx();
        canvas.StrokeRoundedRect(0.5f, 0.5f, width - 0.5f, height - 0.5f, radius,
                                 colors.border, colors.borderOpacity,
                                 std::max(1.0f, Px(1) * colors.borderWidth));
    }
}

// Text masks for symbols and panel labels used to be rendered
// again on every repaint (a DirectWrite render target each time, several
// per animation frame). They are now cached by font + text + size +
// format, and the cache is cleared whenever the popup fonts are recreated
// or the popup closes, so a stale mask can never outlive its font.
struct CachedTextMaskEntry {
    HFONT font;
    std::wstring text;
    int width;
    int height;
    UINT format;
    TextMask mask;
};
std::vector<CachedTextMaskEntry> g_textMaskCache;

void ClearTextMaskCache() {
    g_textMaskCache.clear();
}

// The cached full-size popup frame (see EnsurePopupFrame).
void InvalidatePopupFrame();

// The off-screen bitmap the popup/panel are copied through used
// to be created and destroyed on every repaint. One is now kept and
// reused (grown only when a bigger one is needed).
struct CachedDib {
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    HGDIOBJ previous = nullptr;
    void* bits = nullptr;
    int width = 0;   // Capacity: the bitmap may be bigger than the window.
    int height = 0;
};
CachedDib g_popupDib;
CachedDib g_panelDib;

void FreeCachedDib(CachedDib& dib) {
    if (dib.dc) {
        SelectObject(dib.dc, dib.previous);
        DeleteDC(dib.dc);
    }
    if (dib.bitmap) {
        DeleteObject(dib.bitmap);
    }
    dib = CachedDib{};
}

void CreatePopupFonts() {
    ClearTextMaskCache();  // The fonts are about to change.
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

// Finished-frame buffers reused between animation frames (no allocation
// per frame). They hold capture-derived pixels, so FreePopupResources
// releases them when a window closes; the next open reallocates.
std::vector<Pixel> g_scaleFadeResult;
std::vector<Pixel> g_scaleFadeBlendResult;
std::vector<Pixel> g_appleFrame;
// The low-lensing twin of the cached frame (see EnsureMaterializeFrame).
IconCanvas g_popupFrameLow;
bool g_popupFrameLowValid = false;

void FreePopupResources() {
    ClearTextMaskCache();
    InvalidatePopupFrame();
    g_popupBackdrop.Clear();   // Captures live only while open.
    g_panelBackdrop.Clear();
    g_searchBackdrop.Clear();
    std::vector<Pixel>().swap(g_scaleFadeResult);
    std::vector<Pixel>().swap(g_scaleFadeBlendResult);
    std::vector<Pixel>().swap(g_appleFrame);
    g_popupFrameLow = IconCanvas();
    g_popupFrameLowValid = false;
    FreeCachedDib(g_popupDib);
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
// Created on first use, and released when the mod unloads.
ComPtr<ID2D1Factory> g_d2dFactory;
ComPtr<IDWriteFactory> g_writeFactory;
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

// RenderTextMask through the cache above. The returned reference
// is only valid until the next CachedTextMask call, so use it straight
// away (every caller does).
const TextMask& CachedTextMask(HFONT font, const std::wstring& text, int width,
                               int height, UINT format) {
    for (const CachedTextMaskEntry& entry : g_textMaskCache) {
        if (entry.font == font && entry.width == width && entry.height == height &&
            entry.format == format && entry.text == text) {
            return entry.mask;
        }
    }
    if (g_textMaskCache.size() >= 256) {
        g_textMaskCache.clear();  // Bound the cache; it refills as needed.
    }
    g_textMaskCache.push_back(
        {font, text, width, height, format, RenderTextMask(font, text, width, height, format)});
    return g_textMaskCache.back().mask;
}

// Fetching an app's icon and rendering its name used to happen
// inside the first repaint that showed it -- during the opening
// animation. That work now lives here so it can be done ahead of time
// for the visible apps (PreloadVisiblePopupItems); DrawPopupApp still
// calls it, so anything not preloaded behaves exactly as before.
void EnsurePopupItemAssets(PopupItem& item, const RECT& cell) {
    int iconPixels = Px(ItemIconSize());
    if (!item.iconLoaded) {
        item.icon = LoadItemIcon(item.path, iconPixels);
        item.iconLoaded = true;
    }

    if (g_popup.listView) {
        int iconLeft = cell.left + Px(10);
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
        if (detailWidth > 0) {
            RECT detail = {label.right, cell.top, cell.right - Px(10), cell.bottom};
            width = detail.right - detail.left;
            if (item.detailMask.width != width || item.detailMask.height != height) {
                item.detailMask = RenderTextMask(
                    g_popup.labelFont, item.detail, width, height,
                    DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
            }
        }
        return;
    }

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
}

// Load the icons and names of the apps that will be visible
// (plus one row below the fold) before the popup is shown / animated, so
// no shell icon extraction or text rendering lands inside an animation
// frame. Apps further down still load on first show, as before, so a
// huge group doesn't delay opening.
void PreloadVisiblePopupItems() {
    int cellHeight = Px(CellHeight());
    if (cellHeight <= 0 || g_popup.layoutSize.cx <= 0) {
        return;
    }
    int rows = (g_popup.viewportHeight + cellHeight - 1) / cellHeight + 1;
    int count = std::min((int)g_popup.items.size(), rows * PopupColumns());
    for (int i = 0; i < count; i++) {
        EnsurePopupItemAssets(g_popup.items[i], PopupCellRect(i, g_popup.layoutSize.cx));
    }
}

// Draws one app: an optional rounded background, the icon, and the name
// underneath (up to two lines). In the list view: the icon on the left, the
// name beside it, and its size or "Folder" on the right.
void DrawPopupApp(IconCanvas& canvas, PopupItem& item, const RECT& cell,
                  COLORREF fillColor, float fillOpacity, const PopupColors& colors) {
    if (fillOpacity > 0) {
        // themed hovers (glass/neon/gradient) get a rim in
        // the same colour family; classic themes have no border opacity
        // on the cell and look exactly as before.
        // concentricity + no glass on glass: on Liquid the hover
        // tile's radius is the popup radius minus its inset, and the
        // hover is a thin vibrant fill with no rim of its own.
        bool liquid = colors.theme == (int)PopupTheme::Liquid;
        float rimOpacity =
            (colors.theme == (int)PopupTheme::Auto || liquid) ? 0.0f : 0.35f;
        float tileRadius = liquid ? std::clamp((float)CornerRadiusPx() - Px(6),
                                               (float)Px(4), (float)Px(14))
                                  : (float)Px(6);
        canvas.FillRoundedRect((float)cell.left + Px(2), (float)cell.top + Px(2),
                               (float)cell.right - Px(2), (float)cell.bottom - Px(2),
                               tileRadius, fillColor, fillOpacity, fillColor, rimOpacity,
                               (float)Px(1));
    }

    EnsurePopupItemAssets(item, cell);
    int iconPixels = Px(ItemIconSize());

    if (g_popup.listView) {
        int iconLeft = cell.left + Px(10);
        canvas.DrawImage(item.icon, iconLeft,
                         cell.top + (cell.bottom - cell.top - iconPixels) / 2);
        int detailWidth = item.detail.empty() ? 0 : Px(76);
        RECT label = {iconLeft + iconPixels + Px(10), cell.top,
                      cell.right - Px(10) - detailWidth, cell.bottom};
        canvas.BlendMask(item.labelMask, label.left, label.top, colors.text);
        if (detailWidth > 0) {
            RECT detail = {label.right, cell.top, cell.right - Px(10), cell.bottom};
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
// The same bilinear resize + fade, in fixed-point integer maths
// instead of floats and a lambda per channel, with the column mapping
// worked out once and the result buffer reused between frames (no
// allocation per frame). Output matches the original within one step
// per channel. Only called on the desktop thread, like the rest of the
// popup drawing, so the reused buffers need no locking.
const std::vector<Pixel>& ScaleAndFade(const IconCanvas& canvas, int width, int height,
                                       float opacity) {
    std::vector<Pixel>& result = g_scaleFadeResult;
    static std::vector<int> columnSource;  // First source column per x.
    static std::vector<int> columnWeight;  // Its blend weight, 0..256.
    result.resize((size_t)std::max(0, width) * std::max(0, height));
    if (width <= 0 || height <= 0 || opacity <= 0) {
        std::fill(result.begin(), result.end(), Pixel{0, 0, 0, 0});
        return result;
    }
    const std::vector<Pixel>& source = canvas.Pixels();
    int sourceWidth = canvas.Width(), sourceHeight = canvas.Height();
    if (sourceWidth <= 0 || sourceHeight <= 0) {
        std::fill(result.begin(), result.end(), Pixel{0, 0, 0, 0});
        return result;
    }
    int opacity256 = std::min(256, (int)std::lround(opacity * 256));

    columnSource.resize(width);
    columnWeight.resize(width);
    for (int x = 0; x < width; x++) {
        float sourceX = std::clamp((x + 0.5f) * sourceWidth / width - 0.5f, 0.0f,
                                   (float)(sourceWidth - 1));
        int x0 = (int)sourceX;
        columnSource[x] = x0;
        columnWeight[x] = std::min(256, (int)std::lround((sourceX - x0) * 256));
    }

    for (int y = 0; y < height; y++) {
        float sourceY = std::clamp((y + 0.5f) * sourceHeight / height - 0.5f, 0.0f,
                                   (float)(sourceHeight - 1));
        int y0 = (int)sourceY;
        int y1 = std::min(y0 + 1, sourceHeight - 1);
        int fy = std::min(256, (int)std::lround((sourceY - y0) * 256));
        const Pixel* row0 = &source[(size_t)y0 * sourceWidth];
        const Pixel* row1 = &source[(size_t)y1 * sourceWidth];
        Pixel* target = &result[(size_t)y * width];
        for (int x = 0; x < width; x++, target++) {
            int x0 = columnSource[x];
            int x1 = std::min(x0 + 1, sourceWidth - 1);
            int fx = columnWeight[x];
            const Pixel& a = row0[x0];
            const Pixel& b = row0[x1];
            const Pixel& c = row1[x0];
            const Pixel& d = row1[x1];
            auto mix = [&](BYTE Pixel::*channel) {
                int top = a.*channel * (256 - fx) + b.*channel * fx;
                int bottom = c.*channel * (256 - fx) + d.*channel * fx;
                int value = (top * (256 - fy) + bottom * fy + 32768) >> 16;
                return (BYTE)((value * opacity256 + 128) >> 8);
            };
            *target = {mix(&Pixel::b), mix(&Pixel::g), mix(&Pixel::r), mix(&Pixel::a)};
        }
    }
    return result;
}

// Materialize: like ScaleAndFade, but crossfades between
// the low-lensing frame (material barely there) and the full frame as
// `blend` goes 0 -> 1, so opening modulates the lensing itself.
const std::vector<Pixel>& ScaleAndFadeBlend(const IconCanvas& low,
                                            const IconCanvas& full, int width,
                                            int height, float opacity,
                                            float blend) {
    std::vector<Pixel>& result = g_scaleFadeBlendResult;
    result.resize((size_t)std::max(0, width) * std::max(0, height));
    if (width <= 0 || height <= 0 || opacity <= 0 || low.Width() <= 0 ||
        full.Width() <= 0) {
        std::fill(result.begin(), result.end(), Pixel{0, 0, 0, 0});
        return result;
    }
    auto sample = [](const IconCanvas& canvas, float sx, float sy, int* out) {
        int sw = canvas.Width(), sh = canvas.Height();
        sx = std::clamp(sx, 0.0f, (float)(sw - 1));
        sy = std::clamp(sy, 0.0f, (float)(sh - 1));
        int x0 = (int)sx, y0 = (int)sy;
        int x1 = std::min(x0 + 1, sw - 1), y1 = std::min(y0 + 1, sh - 1);
        float fx = sx - x0, fy = sy - y0;
        const std::vector<Pixel>& px = canvas.Pixels();
        const Pixel& a = px[(size_t)y0 * sw + x0];
        const Pixel& b = px[(size_t)y0 * sw + x1];
        const Pixel& c = px[(size_t)y1 * sw + x0];
        const Pixel& d = px[(size_t)y1 * sw + x1];
        auto mix = [&](BYTE Pixel::*ch) {
            return (int)std::lround((a.*ch * (1 - fx) + b.*ch * fx) * (1 - fy) +
                                    (c.*ch * (1 - fx) + d.*ch * fx) * fy);
        };
        out[0] = mix(&Pixel::b);
        out[1] = mix(&Pixel::g);
        out[2] = mix(&Pixel::r);
        out[3] = mix(&Pixel::a);
    };
    for (int y = 0; y < height; y++) {
        float syLow = (y + 0.5f) * low.Height() / height - 0.5f;
        float syFull = (y + 0.5f) * full.Height() / height - 0.5f;
        Pixel* target = &result[(size_t)y * width];
        for (int x = 0; x < width; x++, target++) {
            int lo[4], hi[4];
            sample(low, (x + 0.5f) * low.Width() / width - 0.5f, syLow, lo);
            sample(full, (x + 0.5f) * full.Width() / width - 0.5f, syFull, hi);
            auto finish = [&](int i) {
                float v = lo[i] + (hi[i] - lo[i]) * blend;
                return (BYTE)std::clamp(std::lround(v * opacity), 0L, 255L);
            };
            *target = {finish(0), finish(1), finish(2), finish(3)};
        }
    }
    return result;
}

// Copy finished pixels to the screen through a kept bitmap
// (see CachedDib) instead of creating one per repaint. The bitmap is
// grown to capacityWidth x capacityHeight at most, so the shrinking /
// growing window during the animation doesn't recreate it every frame.
void PresentPixels(HDC screen, const Pixel* pixels, int width, int height,
                   CachedDib& dib, int capacityWidth, int capacityHeight) {
    int needWidth = std::max(width, capacityWidth);
    int needHeight = std::max(height, capacityHeight);
    if (!dib.bitmap || dib.width < needWidth || dib.height < needHeight) {
        FreeCachedDib(dib);
        BITMAPINFO info = {};
        info.bmiHeader.biSize = sizeof(info.bmiHeader);
        info.bmiHeader.biWidth = needWidth;
        info.bmiHeader.biHeight = -needHeight;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        info.bmiHeader.biCompression = BI_RGB;
        dib.bitmap = CreateDIBSection(screen, &info, DIB_RGB_COLORS, &dib.bits, nullptr, 0);
        if (!dib.bitmap || !dib.bits) {
            FreeCachedDib(dib);
            return;
        }
        dib.dc = CreateCompatibleDC(screen);
        if (!dib.dc) {
            FreeCachedDib(dib);
            return;
        }
        dib.previous = SelectObject(dib.dc, dib.bitmap);
        dib.width = needWidth;
        dib.height = needHeight;
    }
    for (int y = 0; y < height; y++) {
        memcpy((BYTE*)dib.bits + (size_t)y * dib.width * sizeof(Pixel),
               pixels + (size_t)y * width, (size_t)width * sizeof(Pixel));
    }
    BitBlt(screen, 0, 0, width, height, dib.dc, 0, 0, SRCCOPY);
}

// Drawing the popup is split from showing it, so the finished
// full-size picture can be cached and reused for every frame of the
// open/close animation (EnsurePopupFrame below) instead of being
// redrawn from scratch each time. The drawing itself is unchanged.
// Illumination + highlights (Apple: the material flexes and
// energizes with light; highlights answer the geometry). A soft glow
// from inside the glass follows the cursor, and a travelling highlight
// brightens the rim nearest the cursor. Drawn over the background, under
// the contents; only on throttled mouse moves, never at rest.
void DrawLiquidGlow(IconCanvas& canvas) {
    if (g_popup.liquidGlowStrength <= 0 || g_popup.animation != 0) {
        return;
    }
    int width = canvas.Width(), height = canvas.Height();
    int cx = g_popup.liquidGlow.x, cy = g_popup.liquidGlow.y;
    int radius = Px(150);
    float peak = 0.10f * g_popup.liquidGlowStrength;
    int x0 = std::max(0, cx - radius), x1 = std::min(width, cx + radius);
    int y0 = std::max(0, cy - radius), y1 = std::min(height, cy + radius);
    for (int y = y0; y < y1; y++) {
        for (int x = x0; x < x1; x++) {
            float dx = (float)(x - cx) / radius, dy = (float)(y - cy) / radius;
            float d2 = dx * dx + dy * dy;
            if (d2 >= 1.0f) {
                continue;
            }
            float fall = 1.0f - d2;
            canvas.BlendColor(x, y, RGB(255, 250, 240), peak * fall * fall);
        }
    }
    // Travelling rim highlight: the edge band nearest the cursor
    // brightens, fading along the edge away from it.
    int band = std::max(2, Px(3));
    float rimPeak = 0.16f * g_popup.liquidGlowStrength;
    for (int x = 0; x < width; x++) {
        float along = std::exp(-std::pow((x - cx) / (float)Px(170), 2.0f));
        if (along < 0.02f) continue;
        float topNear = std::exp(-std::pow(cy / (float)Px(220), 2.0f));
        float bottomNear =
            std::exp(-std::pow((height - cy) / (float)Px(220), 2.0f));
        for (int i = 0; i < band; i++) {
            float fade = 1.0f - (float)i / band;
            canvas.BlendColor(x, i, RGB(255, 255, 255),
                              rimPeak * along * topNear * fade);
            canvas.BlendColor(x, height - 1 - i, RGB(255, 255, 255),
                              rimPeak * along * bottomNear * fade);
        }
    }
    for (int y = 0; y < height; y++) {
        float along = std::exp(-std::pow((y - cy) / (float)Px(170), 2.0f));
        if (along < 0.02f) continue;
        float leftNear = std::exp(-std::pow(cx / (float)Px(220), 2.0f));
        float rightNear =
            std::exp(-std::pow((width - cx) / (float)Px(220), 2.0f));
        for (int i = 0; i < band; i++) {
            float fade = 1.0f - (float)i / band;
            canvas.BlendColor(i, y, RGB(255, 255, 255),
                              rimPeak * along * leftNear * fade);
            canvas.BlendColor(width - 1 - i, y, RGB(255, 255, 255),
                              rimPeak * along * rightNear * fade);
        }
    }
}

IconCanvas RenderPopupCanvas(const PopupColors& colors, bool panelOpen) {
    // Always draw the popup at its full size. While it's animating, the
    // window is smaller, and the finished picture is scaled down to fit.
    int fullWidth = g_popup.layoutSize.cx, fullHeight = g_popup.layoutSize.cy;
    IconCanvas canvas(fullWidth, fullHeight);

    // With the blur, the background is left fully see-through, and Windows
    // shows the blurred desktop there. Otherwise, fill it in.
    // themes add gradient/sheen/border here (DrawThemeBackground).
    DrawThemeBackground(canvas, colors, g_popup.glass, &g_popupBackdrop);
    if (colors.theme == (int)PopupTheme::Liquid && !g_popup.highContrast) {
        DrawLiquidGlow(canvas);  // Illumination under the contents.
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
            canvas.BlendMask(CachedTextMask(g_popup.symbolFont, L"\xE70F",
                                            pencil.right - pencil.left,
                                            pencil.bottom - pencil.top,
                                            DT_CENTER | DT_VCENTER | DT_SINGLELINE),
                             pencil.left, pencil.top, colors.dimText);
        }
    }

    // The gear button: highlighted when hovered, and while its panel is open.
    RECT gear = PopupGearRect(fullWidth);
    if (g_popup.gearHovered || panelOpen) {
        float strength = (g_popup.gearPressed || panelOpen) ? colors.pressedOpacity * 2
                                                            : colors.hoverOpacity;
        canvas.FillRoundedRect((float)gear.left, (float)gear.top, (float)gear.right,
                               (float)gear.bottom, (float)Px(6), colors.shade, strength);
    }
    canvas.BlendMask(CachedTextMask(g_popup.symbolFont, L"\xE713", gear.right - gear.left,
                                    gear.bottom - gear.top,
                                    DT_CENTER | DT_VCENTER | DT_SINGLELINE),
                     gear.left, gear.top,
                     (g_popup.gearHovered || panelOpen) ? colors.text : colors.dimText);

    // The "open in File Explorer" button: an open folder symbol.
    RECT openButton = PopupOpenRect(fullWidth);
    if (g_popup.openHovered) {
        canvas.FillRoundedRect((float)openButton.left, (float)openButton.top,
                               (float)openButton.right, (float)openButton.bottom, (float)Px(6),
                               colors.shade,
                               g_popup.openPressed ? colors.pressedOpacity : colors.hoverOpacity);
    }
    canvas.BlendMask(CachedTextMask(g_popup.symbolFont, L"\xE838",
                                    openButton.right - openButton.left,
                                    openButton.bottom - openButton.top,
                                    DT_CENTER | DT_VCENTER | DT_SINGLELINE),
                     openButton.left, openButton.top,
                     g_popup.openHovered ? colors.text : colors.dimText);

    if (g_popup.items.empty()) {
        RECT message = {0, ContentTop(), fullWidth, ContentTop() + g_popup.viewportHeight};
        canvas.BlendMask(CachedTextMask(g_popup.labelFont,
                                        Tr(g_popup.isGroup ? Text::GroupEmpty
                                                           : Text::FolderEmpty),
                                        message.right - message.left,
                                        message.bottom - message.top,
                                        DT_CENTER | DT_VCENTER | DT_SINGLELINE),
                         message.left, message.top, colors.dimText);
    }

    // Each app, drawn where it currently is, moved up by the scroll
    // position, and only inside the scrolling area (fading out at an edge
    // with more to scroll to). Apps out of view are skipped. The highlight
    // shows which app the mouse is over, a little fainter while the button
    // is held down on it, so you can see a click is in progress.
    int viewTop = ContentTop(), viewBottom = ContentTop() + g_popup.viewportHeight;
    int scrolled = (int)std::lround(g_popup.scroll);
    // scroll edge effect: on Liquid the content dissolves over a
    // wider band and a soft veil gradient sits at the scroll edges, so
    // labels stay readable where they pass under the title/bottom.
    bool liquidTheme = colors.theme == (int)PopupTheme::Liquid;
    int fade = Px(liquidTheme ? 30 : 16);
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
        if (!g_popup.reordering && i == g_popup.hovered) {
            highlight = (i == g_popup.pressed) ? colors.pressedOpacity : colors.hoverOpacity;
        }
        DrawPopupApp(canvas, item, cell, colors.shade, highlight, colors);
    }
    canvas.ClearClip();
    if (liquidTheme && MaxScroll() > 0) {
        COLORREF edgeVeil = g_popup.dark ? RGB(10, 14, 22) : RGB(245, 248, 252);
        int band = Px(26);
        if (scrolled > 0) {
            for (int i = 0; i < band; i++) {
                float a = 0.20f * (1.0f - (float)i / band);
                for (int x = Px(4); x < fullWidth - Px(4); x++) {
                    canvas.BlendColor(x, viewTop + i, edgeVeil, a);
                }
            }
        }
        if (scrolled < MaxScroll()) {
            for (int i = 0; i < band; i++) {
                float a = 0.20f * (1.0f - (float)i / band);
                for (int x = Px(4); x < fullWidth - Px(4); x++) {
                    canvas.BlendColor(x, viewBottom - 1 - i, edgeVeil, a);
                }
            }
        }
    }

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

    return canvas;
}

// a fingerprint of everything that can change how the popup
// looks. If it matches the cached frame's, the cached picture is still
// exact; if anything at all differs, the popup is redrawn. Deliberately
// conservative: when in doubt, a field is included.
uint64_t PopupFrameHash(const PopupColors& colors, bool panelOpen) {
    uint64_t hash = 1469598103934665603ULL;  // FNV-1a offset basis.
    auto mix = [&hash](uint64_t value) {
        hash ^= value;
        hash *= 1099511628211ULL;  // FNV prime.
    };
    auto mixInt = [&mix](long long value) { mix((uint64_t)value); };
    auto mixFloat = [&mix](float value) {
        uint32_t bits = 0;
        memcpy(&bits, &value, sizeof(bits));
        mix(bits);
    };
    auto mixText = [&mix](const std::wstring& text) {
        mix(text.size());
        for (wchar_t c : text) {
            mix((uint64_t)(uint16_t)c);
        }
    };

    mixInt(g_popup.layoutSize.cx);
    mixInt(g_popup.layoutSize.cy);
    mixInt(g_popup.dpi);
    mixInt(g_popup.dark);
    mixInt(g_popup.highContrast);
    mixInt(g_popup.glass);
    mixInt(g_popup.isGroup);
    mixInt(g_languageIndex.load());
    mixText(g_popup.title);
    mixText(g_popup.folderPath);
    mixInt(g_popup.columns);
    mixInt(g_popup.iconSize);
    mixInt(g_popup.showLabels);
    mixInt(g_popup.tint);
    mixInt(g_popup.listView);
    mixInt(g_popup.spacing);
    mixInt(g_popup.viewportHeight);
    mixFloat(g_popup.scroll);
    mixInt(g_popup.hovered);
    mixInt(g_popup.pressed);
    mixInt(g_popup.titleHovered);
    mixInt(g_popup.titlePressed);
    mixInt(g_popup.renameBox != nullptr);
    mixInt(g_popup.gearHovered);
    mixInt(g_popup.gearPressed);
    mixInt(g_popup.openHovered);
    mixInt(g_popup.openPressed);
    mixInt(g_popup.scrollHovered);
    mixInt(g_popup.scrollDragging);
    mixInt(g_popup.reordering);
    mixInt(g_popup.dragged);
    mixInt(g_popup.reorderSlot);
    mixInt(g_popup.cursor.x);
    mixInt(g_popup.cursor.y);
    mixInt(g_popup.grabOffset.x);
    mixInt(g_popup.grabOffset.y);
    mixInt(panelOpen);
    mixInt(colors.background);
    mixInt(colors.field);
    mixInt(colors.text);
    mixInt(colors.dimText);
    mixInt(colors.accent);
    mixInt(colors.shade);
    mixFloat(colors.hoverOpacity);
    mixFloat(colors.pressedOpacity);
    mixInt(colors.onAccent);
    // every theme input, so changing theme/radius can never
    // reuse a stale cached frame.
    mixInt(colors.theme);
    mixInt(colors.background2);
    mixInt(colors.gradient);
    mixInt(colors.border);
    mixFloat(colors.borderOpacity);
    mixFloat(colors.borderWidth);
    mixFloat(colors.sheenOpacity);
    mixInt(g_settings.cornerRadius);
    // a new backdrop capture must never reuse the old frame.
    mixInt(g_popup.liquidGlow.x / 8);
    mixInt(g_popup.liquidGlow.y / 8);
    mixFloat(g_popup.liquidGlowStrength);
    mixInt(g_popupBackdrop.valid);
    mixInt((long long)g_popupBackdrop.serial);
    mixInt((long long)g_popup.items.size());
    for (const PopupItem& item : g_popup.items) {
        mixInt(std::lround(item.x));
        mixInt(std::lround(item.y));
        mixText(item.name);
        mixText(item.path);
        mixText(item.detail);
    }
    return hash;
}

IconCanvas g_popupFrame;
uint64_t g_popupFrameHash = 0;
bool g_popupFrameValid = false;

void InvalidatePopupFrame() {
    g_popupFrameValid = false;
    g_popupFrame = IconCanvas();
}

// The full-size popup picture, redrawn only when something that affects
// it has changed (see PopupFrameHash). During the open/close animation
// nothing changes -- the mouse is ignored then -- so one drawing serves
// every frame; only the resize/fade runs per frame.
const IconCanvas& EnsurePopupFrame() {
    PopupColors colors = GetPopupColors();
    bool panelOpen = IsSettingsPanelOpen();
    uint64_t hash = PopupFrameHash(colors, panelOpen);
    if (!g_popupFrameValid || hash != g_popupFrameHash ||
        g_popupFrame.Width() != g_popup.layoutSize.cx ||
        g_popupFrame.Height() != g_popup.layoutSize.cy) {
        g_popupFrame = RenderPopupCanvas(colors, panelOpen);
        g_popupFrameHash = hash;
        g_popupFrameValid = true;
    }
    return g_popupFrame;
}

// Renders the low-lensing twin of the cached frame once per open/close
// for the materialize crossfade (Liquid only).
void EnsureMaterializeFrame() {
    g_popupFrameLowValid = false;
    if (!LiquidRefractionActive(g_popupBackdrop)) {
        return;
    }
    g_liquidLensingScale = 0.3f;
    g_popupFrameLow = RenderPopupCanvas(GetPopupColors(), IsSettingsPanelOpen());
    g_liquidLensingScale = 1.0f;
    g_popupFrameLowValid = g_popupFrameLow.Width() > 0;
    // The full frame was already rendered at full lensing before the
    // animation (EnsurePopupFrame); if it wasn't, PaintPopup renders it
    // next and the backdrop cache switches back on its own key.
}

void PaintPopup(HWND window, HDC screen) {
    RECT client;
    GetClientRect(window, &client);
    if (client.right <= 0 || client.bottom <= 0 || g_popup.layoutSize.cx <= 0) {
        return;
    }
    int fullWidth = g_popup.layoutSize.cx, fullHeight = g_popup.layoutSize.cy;

    // While opening/closing, reuse the cached full-size picture; at any
    // other time draw fresh, exactly as before.
    IconCanvas fresh;
    const IconCanvas* canvas = &fresh;
    if (g_popup.animation != 0) {
        canvas = &EnsurePopupFrame();
    } else {
        fresh = RenderPopupCanvas(GetPopupColors(), IsSettingsPanelOpen());
    }

    // Copy the canvas to the screen (scaled and faded, if animating). Its
    // see-through pixels stay see-through, which is what lets the blur show.
    const Pixel* finished = canvas->Pixels().data();
    if (g_popup.animation != 0 && g_popupFrameLowValid &&
        g_popup.materialize < 1.0f) {
        float blend = std::clamp((g_popup.materialize - 0.15f) / 0.85f, 0.0f, 1.0f);  // 0.15 is the Liquid Apple start; others start at 0.3 and blend from ~0.18, imperceptibly ahead.
        finished = ScaleAndFadeBlend(g_popupFrameLow, *canvas, client.right,
                                     client.bottom, g_popup.contentOpacity, blend)
                       .data();
    } else if (client.right != fullWidth || client.bottom != fullHeight ||
               g_popup.contentOpacity < 1) {
        finished = ScaleAndFade(*canvas, client.right, client.bottom,
                                g_popup.contentOpacity)
                       .data();
    }
    // Liquid Apple energizes with light from the contact
    // point (the group icon): a warm glow expands from the icon's
    // centre over the cached frame while it morphs open, and gathers
    // back into the icon while closing. One radial pass over a copy
    // of the finished frame, only during this animation.
    std::vector<Pixel>& appleFrame = g_appleFrame;
    if (g_popup.animation != 0 && g_popup.appleGlowStrength > 0.01f &&
        client.right > 0 && client.bottom > 0) {
        appleFrame.assign(finished, finished + (size_t)client.right * client.bottom);
        RECT windowRect;
        GetWindowRect(window, &windowRect);
        float cx = (g_popup.iconRect.left + g_popup.iconRect.right) / 2.0f -
                   windowRect.left;
        float cy = (g_popup.iconRect.top + g_popup.iconRect.bottom) / 2.0f -
                   windowRect.top;
        float radius = std::max(8.0f, g_popup.appleGlowRadius);
        float peak = 0.20f * g_popup.appleGlowStrength;
        int x0 = std::max(0, (int)(cx - radius));
        int x1 = std::min((int)client.right, (int)(cx + radius) + 1);
        int y0 = std::max(0, (int)(cy - radius));
        int y1 = std::min((int)client.bottom, (int)(cy + radius) + 1);
        for (int y = y0; y < y1; y++) {
            Pixel* row = &appleFrame[(size_t)y * client.right];
            for (int x = x0; x < x1; x++) {
                float dx = (x - cx) / radius, dy = (y - cy) / radius;
                float d2 = dx * dx + dy * dy;
                if (d2 >= 1.0f) {
                    continue;
                }
                float fall = 1.0f - d2;
                int add = (int)std::lround(peak * fall * fall * 255);
                if (add <= 0) {
                    continue;
                }
                Pixel& px = row[x];
                px.r = (BYTE)std::min(255, px.r + add);
                px.g = (BYTE)std::min(255, px.g + add * 96 / 100);
                px.b = (BYTE)std::min(255, px.b + add * 88 / 100);
                px.a = (BYTE)std::min(255, px.a + add * 3 / 5);
            }
        }
        finished = appleFrame.data();
    }
    PresentPixels(screen, finished, client.right, client.bottom, g_popupDib, fullWidth,
                  fullHeight);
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
    operation->RenameItem(folder.Get(), newName.c_str(), nullptr);
    HRESULT result = operation->PerformOperations();
    BOOL aborted = FALSE;
    operation->GetAnyOperationsAborted(&aborted);
    if (FAILED(result) || aborted) {
        Wh_Log(L"Couldn't rename the group (error 0x%08X)", (unsigned)result);
        return;
    }

    Wh_Log(L"Renamed group \"%s\" to \"%s\"", oldName.c_str(), newName.c_str());
    g_popup.folderPath = newPath;
    g_popup.title = newName;
    // The apps' paths include the folder name, so update those too.
    for (PopupItem& item : g_popup.items) {
        item.path = newPath + item.path.substr(oldPath.size());
    }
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
    RECT client;
    GetClientRect(window, &client);
    RECT titleRect = PopupTitleRect(client.right);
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
//
// note: the 15 ms timer is kept as it was. WM_TIMER is normally
// delivered at the system timer resolution (about 15.6 ms), so asking
// for a shorter interval would not reliably produce more frames, and
// raising the global timer resolution from inside Explorer is not worth
// the power/thread risk. The fix here is making each frame cheap.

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

    // four opening animations (the "Opening animation"
    // setting), each played in reverse when closing. `progress` runs
    // 0 (at the icon) to 1 (fully open); spring overshoots past 1 a
    // little while opening and dips below 0 while closing.
    OpenAnimation kind = g_settings.openAnimation;
    if (g_popup.reducedMotion) {
        kind = OpenAnimation::Fade;  // no elasticity.
    }
    float progress;
    float opacity;
    if (kind == OpenAnimation::Spring) {
        // Ease-out-back opening, ease-in-back closing: a slight overshoot
        // and settle, like a spring. The constant keeps it gentle.
        const float c = 1.35f;
        if (opening) {
            float u = time - 1;
            progress = 1 + (c + 1) * u * u * u + c * u * u;
        } else {
            progress = 1 - ((c + 1) * time * time * time - c * time * time);
        }
        opacity = std::clamp(opening ? progress * 1.5f : progress * 1.5f, 0.0f, 1.0f);
    } else if (kind == OpenAnimation::Fade) {
        // Soft fade: barely any size change, a slight rise, opacity leads.
        float eased = opening ? 1 - std::pow(1 - time, 3.0f) : time * time;
        progress = opening ? eased : 1 - eased;
        opacity = opening ? std::clamp(time * 1.6f, 0.0f, 1.0f)
                          : std::clamp(1 - time * 1.6f, 0.0f, 1.0f);
    } else if (kind == OpenAnimation::Morph) {
        // Morph: ease-in-out, so it leaves the icon gently and lands
        // gently; the contents fade in over the second half.
        float eased = time < 0.5f ? 4 * time * time * time
                                  : 1 - std::pow(-2 * time + 2, 3.0f) / 2;
        progress = opening ? eased : 1 - eased;
        float fade = std::clamp((progress - 0.30f) / 0.70f, 0.0f, 1.0f);
        opacity = 0.30f + 0.70f * fade * fade * (3 - 2 * fade);
    } else if (kind == OpenAnimation::LiquidApple) {
        // Apple's dynamics: the bubble pops open from
        // the icon -- a soft gel flex (gentle ease-out-back, less
        // overshoot than Spring) over the morph geometry below, the
        // lensing materializes in sync (further down), and light
        // energizes from the icon (the glow in PaintPopup). Closing
        // gathers back into the icon. Reduced motion never reaches
        // here: it is mapped to Fade above.
        const float c = 0.85f;
        if (opening) {
            float u = time - 1;
            progress = 1 + (c + 1) * u * u * u + c * u * u;
        } else {
            progress = 1 - ((c + 1) * time * time * time - c * time * time);
        }
        float p = std::clamp(progress, 0.0f, 1.0f);
        float fade = std::clamp((p - 0.25f) / 0.75f, 0.0f, 1.0f);
        opacity = 0.35f + 0.65f * fade * fade * (3 - 2 * fade);
    } else {
        // Grow (classic): opening starts fast and slows down as it
        // settles; closing starts slowly and speeds up as it disappears.
        float eased = opening ? 1 - std::pow(1 - time, 3.0f) : time * time;
        progress = opening ? eased : 1 - eased;
        opacity = progress;
    }

    RECT rect;
    if (kind == OpenAnimation::Fade) {
        // Nearly full size throughout: scale 96% -> 100% around the
        // centre, rising a few pixels into place.
        const RECT& full = g_popup.fullRect;
        float scale = 0.96f + 0.04f * progress;
        float rise = (1 - progress) * Px(10);
        float centerX = (full.left + full.right) / 2.0f;
        float centerY = (full.top + full.bottom) / 2.0f;
        float halfW = (full.right - full.left) / 2.0f * scale;
        float halfH = (full.bottom - full.top) / 2.0f * scale;
        rect = {(LONG)std::lround(centerX - halfW),
                (LONG)std::lround(centerY - halfH + rise),
                (LONG)std::lround(centerX + halfW),
                (LONG)std::lround(centerY + halfH + rise)};
    } else if (kind == OpenAnimation::Morph ||
               kind == OpenAnimation::LiquidApple) {
        // Geometric size interpolation: the rectangle grows like a
        // zooming shape rather than sliding its edges linearly, which is
        // what makes it read as the icon itself expanding.
        const RECT& from = g_popup.iconRect;
        const RECT& to = g_popup.fullRect;
        auto blendLog = [&](float a, float b) {
            return std::exp(std::log(std::max(1.0f, a)) +
                            (std::log(std::max(1.0f, b)) - std::log(std::max(1.0f, a))) *
                                progress);
        };
        float width = blendLog((float)(from.right - from.left),
                               (float)(to.right - to.left));
        float height = blendLog((float)(from.bottom - from.top),
                                (float)(to.bottom - to.top));
        float centerX = (from.left + from.right) / 2.0f +
                        ((to.left + to.right) / 2.0f - (from.left + from.right) / 2.0f) *
                            progress;
        float centerY = (from.top + from.bottom) / 2.0f +
                        ((to.top + to.bottom) / 2.0f - (from.top + from.bottom) / 2.0f) *
                            progress;
        if (kind == OpenAnimation::LiquidApple) {
            // Gel flex: mid-flight the bubble stretches a touch
            // sideways and squashes vertically, settling exactly.
            // The corner radius scales with the shape, so it stays
            // concentric with the icon it came from.
            float flex = std::sin(std::clamp(time, 0.0f, 1.0f) * 3.14159265f) *
                         0.028f;
            width *= 1.0f + flex;
            height *= 1.0f - flex * 0.6f;
        }
        rect = {(LONG)std::lround(centerX - width / 2),
                (LONG)std::lround(centerY - height / 2),
                (LONG)std::lround(centerX + width / 2),
                (LONG)std::lround(centerY + height / 2)};
    } else {
        rect = BlendRects(g_popup.iconRect, g_popup.fullRect, progress);
    }

    // Spring overshoot (and any edge case) stays inside the work area.
    const RECT& work = g_popup.workArea;
    if (work.right > work.left && work.bottom > work.top) {
        rect.left = std::max(rect.left, work.left);
        rect.top = std::max(rect.top, work.top);
        rect.right = std::min(rect.right, work.right);
        rect.bottom = std::min(rect.bottom, work.bottom);
    }
    g_popup.contentOpacity = std::clamp(opacity, 0.0f, 1.0f);
    // materialize: lensing grows 30% -> 100% with progress
    // (and shrinks back while closing), smoothstepped.
    {
        float p = std::clamp(progress, 0.0f, 1.0f);
        g_popup.materialize = 0.3f + 0.7f * p * p * (3 - 2 * p);
        // Liquid Apple glow from the icon, expanding as
        // it opens and gathering back as it closes; materialize runs
        // a touch deeper (0.15 -> 1) in sync with the morph.
        if (kind == OpenAnimation::LiquidApple) {
            g_popup.materialize = 0.15f + 0.85f * p * p * (3 - 2 * p);
            float iconWidth = (float)(g_popup.iconRect.right - g_popup.iconRect.left);
            float fullDiag = std::hypot(
                (float)(g_popup.fullRect.right - g_popup.fullRect.left),
                (float)(g_popup.fullRect.bottom - g_popup.fullRect.top));
            if (opening) {
                float left = 1.0f - time;
                g_popup.appleGlowStrength = left * left;
                g_popup.appleGlowRadius =
                    iconWidth * 0.7f + (fullDiag * 0.75f - iconWidth * 0.7f) * p;
            } else {
                g_popup.appleGlowStrength = time * time * 0.8f;
                g_popup.appleGlowRadius =
                    fullDiag * 0.75f * (1.0f - time) + iconWidth * 0.7f * time;
            }
        } else {
            g_popup.appleGlowStrength = 0;
        }
    }
    SetWindowPos(window, nullptr, rect.left, rect.top,
                 std::max(1L, rect.right - rect.left), std::max(1L, rect.bottom - rect.top),
                 SWP_NOZORDER | SWP_NOACTIVATE);
    InvalidateRect(window, nullptr, FALSE);

    if (time >= 1) {
        KillTimer(window, kOpenCloseTimer);
        if (opening) {
            g_popup.animation = 0;
            g_popup.contentOpacity = 1;
            g_popup.materialize = 1;
            g_popup.appleGlowStrength = 0;
            g_popupFrameLowValid = false;
            // Land exactly on the full rectangle (spring/fade rounding).
            SetWindowPos(window, nullptr, g_popup.fullRect.left, g_popup.fullRect.top,
                         g_popup.fullRect.right - g_popup.fullRect.left,
                         g_popup.fullRect.bottom - g_popup.fullRect.top,
                         SWP_NOZORDER | SWP_NOACTIVATE);
            InvalidateRect(window, nullptr, FALSE);
        } else {
            DestroyWindow(window);
        }
    }
}

void StartOpenClose(HWND window, int animation) {
    // accessibility: Windows' animation setting off = reduced
    // motion (gentle fade, no spring). Transparency off is already
    // honoured by EnableBlurBehind (frostier opaque material).
    BOOL clientAnimation = TRUE;
    if (SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &clientAnimation,
                              0)) {
        g_popup.reducedMotion = !clientAnimation;
    }
    g_popup.liquidGlowStrength = 0;
    g_popup.appleGlowStrength = 0;
    EnsureMaterializeFrame();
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
    EnsurePopupFrame();  // the closing frames reuse this picture.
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

bool SetBlurTint(HWND window);  // Defined below, with the accent-policy code.

LRESULT CALLBACK PopupWindowProc(HWND window, UINT message, WPARAM wParam,
                                 LPARAM lParam) {
    BusyScope busy;  // Covers right-click menus, renaming and dragging out.
    if (message == g_msgSettingsChanged && message) {
        // Posted by Wh_ModSettingsChanged (another thread): touch the
        // popup's frame/colours here, on the thread that paints it.
        InvalidatePopupFrame();
        ApplyCornerPreference(window);
        if (g_popup.glass && !LiquidRefractionActive(g_popupBackdrop)) {
            SetBlurTint(window);
        }
        InvalidateRect(window, nullptr, FALSE);
        return 0;
    }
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

            // illumination: glow follows the cursor on Liquid,
            // stronger over an app; repaint throttled to ~30/s and
            // only when it actually moved.
            if (g_settings.popupTheme == PopupTheme::Liquid &&
                !g_popup.highContrast) {
                int moved = std::abs(point.x - g_popup.liquidGlow.x) +
                            std::abs(point.y - g_popup.liquidGlow.y);
                g_popup.liquidGlow = point;
                g_popup.liquidGlowStrength =
                    PopupHitTest(window, point) >= 0 ? 1.0f : 0.65f;
                ULONGLONG now = GetTickCount64();
                if (moved > 6 && now - g_popup.liquidGlowPainted >= 33) {
                    g_popup.liquidGlowPainted = now;
                    InvalidateRect(window, nullptr, FALSE);
                }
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
            g_popup.liquidGlowStrength = 0;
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

        case WM_KEYDOWN:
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
                StartRename(window);  // F2 renames, as it does in Explorer.
            } else if (wParam == 'F' && GetKeyState(VK_CONTROL) < 0) {
                OpenSearchWindow();  // search all groups.
            }
            return 0;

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
    int state;            // 4 = ACRYLICBLURBEHIND, 3 = BLURBEHIND (plain).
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
    PopupColors colors = GetPopupColors();
    AccentPolicy accent = {};
    // Always acrylic (state 4). Plain blur (state 3, tried in
    // /) renders a pure black centre on some Windows 11 builds
    // 11. Liquid with a valid capture never comes
    // here (PrepareGlassBehind leaves the centre clear); acrylic
    // remains for the other glass themes and the Liquid frosted
    // fallback when the capture failed.
    accent.state = 4;
    accent.flags = 2;
    // the theme picks the colour over the blur and scales
    // the strength; popupOpacity remains the user's control. Automatic
    // reproduces the classic values exactly.
    DWORD alpha = (DWORD)std::clamp(
        std::lround(g_settings.popupOpacity * 2.55 * colors.blurScale), 0L, 255L);
    accent.tintColor = (alpha << 24) | colors.blurBase;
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

// what sits under a glass window. Liquid Glass with
// a valid backdrop capture gets NO accent blur/acrylic at all: the
// acrylic flattened the centre into a uniform colour with no
// backdrop detail in it (dark panel, black, milky, mid tone --
// every tuning failed the same way, because the centre never saw
// the background). Instead the DWM frame is extended across the
// window and the accent policy explicitly disabled, so wherever
// the premultiplied canvas is see-through (the clear centre, only
// a faint adaptive dimming layer) the real sharp live background
// shows through, and the glass is defined by its refracted rim.
// Returns true when the see-through presentation is on (the
// caller's `glass` flag); false when Windows transparency is off,
// which makes Liquid render the full opaque capture instead.
// Capture failed (or another theme): frosted acrylic as before.
bool PrepareGlassBehind(HWND window, const LiquidBackdrop& backdrop) {
    if (!LiquidRefractionActive(backdrop)) {
        return EnableBlurBehind(window);
    }
    if (!IsTransparencyEnabled()) {
        Wh_Log(L"Windows' Transparency effects setting is off, so the popup uses a "
               L"solid background");
        return false;
    }
    MARGINS everywhere = {-1, -1, -1, -1};
    DwmExtendFrameIntoClientArea(window, &everywhere);
    if (auto setCompositionAttribute = GetSetWindowCompositionAttribute()) {
        AccentPolicy accent = {};  // State 0: accent disabled.
        WindowCompositionAttributeData data = {19, &accent, sizeof(accent)};
        setCompositionAttribute(window, &data);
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
    g_popup.tint = GetGroupSetting(g_popup.folderPath, kSettingTint);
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
        // a clear Liquid centre has no acrylic to retint.
        if (g_popup.glass && !LiquidRefractionActive(g_popupBackdrop)) {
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

    PreloadVisiblePopupItems();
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
    Scope, View, Columns, IconSize, Spacing, ShowNames, Tint, Sort, RemoveWhenOneLeft, Reset,
    // group actions (buttons, not settings).
    Duplicate, Dissolve, AddFiles
};

// group actions, defined after the panel (they need the popup).
void DuplicateCurrentGroup();
void DissolveCurrentGroup();
void AddFilesToCurrentGroup();

// Something you can click: one option of a choice, a toggle switch, or the
// reset button.
struct PanelControl {
    PanelAction action;
    int value = 0;           // For choices: the value this option stands for.
    RECT rect = {};
    std::wstring caption;    // For choices and the reset button.
    bool isToggle = false;
    bool isSwatch = false;   // A colour swatch; `value` is its colour.
    bool isAction = false;   // a group-action button.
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
        // a clear Liquid centre has no acrylic to retint.
        if (g_panel.glass && !LiquidRefractionActive(g_panelBackdrop)) {
            SetBlurTint(g_panel.window);
        }
        InvalidateRect(g_panel.window, nullptr, FALSE);
    }
}

GroupSettingId SettingForAction(PanelAction action) {
    switch (action) {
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

    // A setting's row: its name on the left, its choices on the right.
    auto addChoiceRow = [&](const std::wstring& name, PanelAction action,
                            const std::vector<std::pair<int, std::wstring>>& options,
                            int optionWidth) {
        int choicesWidth = choiceWidth(options, optionWidth) * (int)options.size();
        need(TextWidth(font, name) + Px(12) + choicesWidth);
        addText(name, {padding, y, right - choicesWidth - Px(8), y + Px(40)},
                PanelTextStyle::Row, SettingForAction(action));
        addChoices(action, options, {right - choicesWidth, y + Px(6), right, y + Px(34)});
        y += Px(40);
    };

    auto addToggleRow = [&](const std::wstring& name, PanelAction action) {
        need(TextWidth(font, name) + Px(56));
        addText(name, {padding, y, right - Px(48), y + Px(40)}, PanelTextStyle::Row,
                SettingForAction(action));
        PanelControl toggle;
        toggle.action = action;
        toggle.isToggle = true;
        toggle.rect = {right - Px(40), y + Px(10), right, y + Px(30)};
        layout.controls.push_back(toggle);
        y += Px(40);
    };

    // Other folders (not groups) share the all-groups settings, so with
    // those turned on, "All" covers them too.
    bool isGroup = g_popup.isGroup;
    std::wstring title = Tr(isGroup ? Text::GroupSettings : Text::FolderSettings);
    need(TextWidth(g_popup.titleFont, title));
    addText(title, {padding, y, right, y + Px(28)}, PanelTextStyle::Title);
    y += Px(36);

    std::vector<std::pair<int, std::wstring>> scopes = {
        {0, Tr(isGroup ? Text::ThisGroup : Text::ThisFolder)},
        {1, Tr(g_settings.openAnyFolder ? Text::All : Text::AllGroups)}};
    need(2 * choiceWidth(scopes, 0) + Px(16));
    addChoices(PanelAction::Scope, scopes, {padding, y, right, y + Px(32)});
    y += Px(48);

    // The list view has no rows of icons or names under them, so those
    // settings are only shown for the icon view.
    bool listView = PanelValue(PanelAction::View) == 1;
    addText(Tr(Text::Layout), {padding, y, right, y + Px(24)}, PanelTextStyle::Section);
    y += Px(24);
    addChoiceRow(Tr(Text::View), PanelAction::View,
                 {{0, Tr(Text::Icons)}, {1, Tr(Text::List)}}, 60);
    if (!listView) {
        addChoiceRow(Tr(isGroup ? Text::AppsPerRow : Text::ItemsPerRow), PanelAction::Columns,
                     {{3, L"3"}, {4, L"4"}, {5, L"5"}, {6, L"6"}}, 36);
    }
    addChoiceRow(Tr(Text::IconSize), PanelAction::IconSize,
                 {{32, Tr(Text::Small)}, {48, Tr(Text::Medium)}, {64, Tr(Text::Large)}}, 60);
    addChoiceRow(Tr(Text::Spacing), PanelAction::Spacing,
                 {{0, Tr(Text::Compact)}, {1, Tr(Text::Normal)}, {2, Tr(Text::Roomy)}}, 60);
    if (!listView) {
        addToggleRow(Tr(isGroup ? Text::ShowAppNames : Text::ShowNames), PanelAction::ShowNames);
    }

    // A row of colour swatches: None, the presets, and Custom.
    y += Px(8);
    addText(Tr(Text::Colour), {padding, y, right, y + Px(24)}, PanelTextStyle::Section,
            kSettingTint);
    y += Px(28);
    {
        std::vector<int> swatches = {kNoTint};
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
            swatch.action = PanelAction::Tint;
            swatch.value = swatches[i];
            swatch.isSwatch = true;
            swatch.rect = {left, y, left + size, y + size};
            layout.controls.push_back(swatch);
        }
        y += Px(32);
    }

    y += Px(8);
    addText(Tr(Text::Behaviour), {padding, y, right, y + Px(24)}, PanelTextStyle::Section);
    y += Px(24);
    addChoiceRow(Tr(isGroup ? Text::SortApps : Text::SortItems), PanelAction::Sort,
                 {{0, Tr(Text::MyOrder)}, {1, Tr(Text::AToZ)}}, 72);
    if (isGroup) {
        addToggleRow(Tr(Text::RemoveWhenOneLeft), PanelAction::RemoveWhenOneLeft);
    }

    // group actions. Only for groups (other folders keep
    // their normal Explorer life), and only in the "this group" scope is
    // not required -- they always act on the group whose popup is open.
    if (isGroup) {
        y += Px(8);
        addText(Tr2(L"Group actions", L"Azioni gruppo"), {padding, y, right, y + Px(24)},
                PanelTextStyle::Section);
        y += Px(28);
        std::vector<std::pair<PanelAction, std::wstring>> actions = {
            {PanelAction::Duplicate, Tr2(L"Duplicate", L"Duplica")},
            {PanelAction::Dissolve, Tr2(L"Dissolve", L"Sciogli")},
            {PanelAction::AddFiles, Tr2(L"Add files", L"Aggiungi file")}};
        int count = (int)actions.size();
        int gap = Px(8);
        int buttonWidth = ((right - padding) - gap * (count - 1)) / count;
        for (int i = 0; i < count; i++) {
            need(TextWidth(font, actions[i].second) * count + Px(48));
            PanelControl button;
            button.action = actions[i].first;
            button.caption = actions[i].second;
            button.isAction = true;
            int left = padding + i * (buttonWidth + gap);
            button.rect = {left, y, left + buttonWidth, y + Px(32)};
            layout.controls.push_back(button);
        }
        y += Px(40);
    }

    y += Px(12);
    if (g_panel.allGroups) {
        std::wstring note =
            Tr(g_settings.openAnyFolder ? Text::AppliesToGroupsAndFolders : Text::AppliesToGroups);
        need(TextWidth(font, note));
        addText(note, {padding, y, right, y + Px(32)}, PanelTextStyle::Note);
    } else {
        PanelControl reset;
        reset.action = PanelAction::Reset;
        reset.caption = Tr(isGroup ? Text::ResetToAllGroups : Text::ResetToShared);
        need(TextWidth(font, reset.caption) + Px(32));
        reset.rect = {padding, y, right, y + Px(32)};
        layout.controls.push_back(reset);
    }
    y += Px(32) + padding;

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

    int current = PanelValue(PanelAction::Tint);
    bool customChosen = current != kNoTint && !IsPresetTint(current);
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
    if (fill >= 0) {
        canvas.FillRoundedRect(centerX - inner, centerY - inner, centerX + inner,
                               centerY + inner, inner, (COLORREF)fill, 1.0f);
    } else {
        canvas.FillRoundedRect(centerX - inner, centerY - inner, centerX + inner,
                               centerY + inner, inner, 0, 0, colors.dimText, 1.0f,
                               (float)Px(1));
        if (control.value == kCustomTint) {
            canvas.BlendMask(CachedTextMask(g_popup.symbolFont, L"\xE710", r.right - r.left,
                                            r.bottom - r.top,
                                            DT_CENTER | DT_VCENTER | DT_SINGLELINE),
                             r.left, r.top, colors.dimText);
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
    DrawThemeBackground(canvas, colors, g_panel.glass, &g_panelBackdrop, 1);
    // secondary panel text gets extra contrast under Liquid
    // Glass (Regular panel, but small dim text over a bright
    // backdrop still needs help). Other themes unchanged.
    COLORREF panelDimText = colors.dimText;
    if (colors.theme == (int)PopupTheme::Liquid && !g_popup.highContrast) {
        panelDimText = g_popup.dark ? RGB(205, 210, 220) : RGB(70, 78, 90);
    }

    // Text: the title, section names, row names, and the note.
    for (const PanelText& text : layout.texts) {
        HFONT font = text.style == PanelTextStyle::Title ? g_popup.titleFont : g_popup.labelFont;
        COLORREF color = (text.style == PanelTextStyle::Section ||
                          text.style == PanelTextStyle::Note)
                             ? panelDimText
                             : colors.text;
        canvas.BlendMask(CachedTextMask(font, text.text, text.rect.right - text.rect.left,
                                        text.rect.bottom - text.rect.top,
                                        DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS |
                                            DT_NOPREFIX),
                         text.rect.left, text.rect.top, color);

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
        if (control.isAction) {
            // group-action button.
            canvas.FillRoundedRect((float)r.left, (float)r.top, (float)r.right,
                                   (float)r.bottom, (float)Px(6), colors.shade,
                                   hovered ? colors.hoverOpacity : colors.pressedOpacity);
            textColor = control.action == PanelAction::Dissolve ? colors.accent : colors.text;
        } else if (control.action == PanelAction::Reset) {
            // A text button. Faded when there's nothing to reset.
            bool enabled = GroupHasAnyOwnSettings();
            if (enabled && hovered) {
                canvas.FillRoundedRect((float)r.left, (float)r.top, (float)r.right,
                                       (float)r.bottom, (float)Px(6), colors.shade,
                                       colors.hoverOpacity);
            }
            textColor = enabled ? colors.accent : panelDimText;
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

        canvas.BlendMask(CachedTextMask(g_popup.labelFont, control.caption,
                                        r.right - r.left, r.bottom - r.top,
                                        DT_CENTER | DT_VCENTER | DT_SINGLELINE |
                                            DT_END_ELLIPSIS | DT_NOPREFIX),
                         r.left, r.top, textColor);
    }

    // Copy to the screen, faded while it slides open. (reused
    // scale buffer and bitmap, as in PaintPopup.)
    const Pixel* finished = canvas.Pixels().data();
    if (g_panel.opacity < 1) {
        finished = ScaleAndFade(canvas, client.right, client.bottom, g_panel.opacity).data();
    }
    PresentPixels(screen, finished, client.right, client.bottom, g_panelDib, client.right,
                  client.bottom);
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
}

// Opens Windows' standard colour picker. While it's open, the popup loses
// focus, which would normally make it close; menuOpen tells it to stay open,
// as for right-click menus. Returns false if the picker was cancelled.
bool PickCustomTint(int* tint) {
    // The picker's 16 "custom colours" boxes. "static" keeps them between
    // uses (until Explorer restarts).
    static COLORREF customColors[16] = {};

    HWND popup = g_popupWindow;
    int current = PanelValue(PanelAction::Tint);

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
    // actions may close the popup/panel, so handle them
    // before anything that touches the panel afterwards.
    if (control.isAction) {
        switch (control.action) {
            case PanelAction::Duplicate:
                DuplicateCurrentGroup();
                break;
            case PanelAction::Dissolve:
                DissolveCurrentGroup();
                break;
            case PanelAction::AddFiles:
                AddFilesToCurrentGroup();
                break;
            default:
                break;
        }
        return;
    }
    switch (control.action) {
        case PanelAction::Scope:
            g_panel.allGroups = (control.value == 1);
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
            break;

        case PanelAction::Tint: {
            int tint = control.value;
            if (tint == kCustomTint && !PickCustomTint(&tint)) {
                break;
            }
            ChangeGroupSetting(kSettingTint, tint);
            break;
        }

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
    if (message == g_msgSettingsChanged && message) {
        InvalidatePopupFrame();
        ApplyCornerPreference(window);
        InvalidateRect(window, nullptr, FALSE);
        return 0;
    }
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
            FreeCachedDib(g_panelDib);
            g_panelBackdrop.Clear();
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

    // capture the backdrop for Liquid Glass before the panel
    // exists. It may include part of the popup beside it, which is what
    // the eye would see through the glass anyway.
    g_panelBackdrop.Clear();
    if (g_settings.popupTheme == PopupTheme::Liquid && !g_popup.highContrast) {
        CaptureBackdrop(g_panelBackdrop, g_panel.finalRect);
    }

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
    ApplyCornerPreference(panel);
    BOOL darkMode = g_popup.dark;
    DwmSetWindowAttribute(panel, 20, &darkMode, sizeof(darkMode));
    // Liquid with a capture gets a clear centre (no
    // acrylic, real background sharp and live, rim refracted);
    // transparency off = opaque capture; no capture = frosted.
    g_panel.glass = GetPopupColors().wantsBlur && !g_popup.highContrast &&
                    PrepareGlassBehind(panel, g_panelBackdrop);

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

// --- group actions ----------------------------------------------
//
// Duplicate / dissolve / add-files, from the gear panel. They work on the
// group whose popup is open and keep the folder model: a duplicate is a
// new ordinary folder on the desktop (its file ID differs, so GroupIdOf
// gives it a fresh identity automatically), dissolving moves every app
// back to the desktop, adding copies the picked files in.

// Rebuilds the popup's item list from the folder (after files were added),
// keeping already-loaded icons, then resizes/repositions like a settings
// change does.
void ReloadPopupItems(HWND popup) {
    std::map<std::wstring, PopupItem> previous;
    for (PopupItem& item : g_popup.items) {
        previous[item.path] = item;
    }
    g_popup.items.clear();
    LoadGroupItems(g_popup.folderPath);
    SIZE size = PopupSize();
    for (int i = 0; i < (int)g_popup.items.size(); i++) {
        auto found = previous.find(g_popup.items[i].path);
        if (found != previous.end()) {
            g_popup.items[i].icon = found->second.icon;
            g_popup.items[i].iconLoaded = found->second.iconLoaded;
            g_popup.items[i].x = found->second.x;
            g_popup.items[i].y = found->second.y;
        } else {
            RECT cell = PopupCellRect(i, size.cx);
            g_popup.items[i].x = (float)cell.left;
            g_popup.items[i].y = (float)cell.top;
        }
    }
    ClampScroll();
    g_popup.layoutSize = size;
    g_popup.fullRect = ComputePopupRect(size);
    SetWindowPos(popup, nullptr, g_popup.fullRect.left, g_popup.fullRect.top, size.cx,
                 size.cy, SWP_NOZORDER | SWP_NOACTIVATE);
    PreloadVisiblePopupItems();
    InvalidatePopupFrame();
    StartAnimation(popup);
    PositionSettingsPanel();
    InvalidateRect(popup, nullptr, FALSE);
}

void DuplicateCurrentGroup() {
    std::wstring source = g_popup.folderPath;
    std::wstring desktopPath = source.substr(0, source.find_last_of(L'\\'));
    std::wstring baseName = FileNameOf(source);
    if (HWND popup = g_popupWindow) {
        DestroyWindow(popup);  // Also destroys the panel.
    }

    // "X copia", "X copia 2", ... (or "X copy" in English).
    std::wstring copyPath;
    for (int number = 1; number < 100; number++) {
        std::wstring candidate = desktopPath + L"\\" + baseName +
                                 Tr2(L" copy", L" copia") +
                                 (number > 1 ? L" " + std::to_wstring(number) : L"");
        if (CreateDirectoryW(candidate.c_str(), nullptr)) {
            copyPath = candidate;
            break;
        }
        if (GetLastError() != ERROR_ALREADY_EXISTS) {
            break;
        }
    }
    if (copyPath.empty()) {
        Wh_Log(L"Couldn't create the duplicate of \"%s\"", source.c_str());
        return;
    }
    SetFileAttributesW(copyPath.c_str(), FILE_ATTRIBUTE_HIDDEN);

    // Copy the visible contents (shortcuts, files, subfolders) with the
    // same engine Explorer uses, so undo and collision renaming work.
    // Our own hidden files (desktop.ini, group icon) are not copied; the
    // duplicate gets fresh ones below.
    bool copied = false;
    {
        ComPtr<IFileOperation> operation;
        ComPtr<IShellItem> destination;
        if (SUCCEEDED(CoCreateInstance(CLSID_FileOperation, nullptr, CLSCTX_ALL,
                                       IID_PPV_ARGS(&operation))) &&
            SUCCEEDED(SHCreateItemFromParsingName(copyPath.c_str(), nullptr,
                                                  IID_PPV_ARGS(&destination)))) {
            operation->SetOperationFlags(FOF_ALLOWUNDO | FOF_RENAMEONCOLLISION | FOF_SILENT);
            for (const GroupEntry& entry : ListGroupFiles(source)) {
                ComPtr<IShellItem> item;
                if (SUCCEEDED(SHCreateItemFromParsingName(entry.path.c_str(), nullptr,
                                                          IID_PPV_ARGS(&item)))) {
                    operation->CopyItem(item.Get(), destination.Get(), nullptr, nullptr);
                }
            }
            HRESULT result = operation->PerformOperations();
            BOOL aborted = FALSE;
            operation->GetAnyOperationsAborted(&aborted);
            copied = SUCCEEDED(result) && !aborted;
        }
    }
    if (!copied) {
        // Leave whatever arrived as a plain visible folder rather than
        // deleting anything of the user's.
        RemoveAttributes(copyPath, FILE_ATTRIBUTE_HIDDEN);
        Wh_Log(L"Duplicating \"%s\" didn't finish; left \"%s\" as a plain folder",
               source.c_str(), copyPath.c_str());
        SHChangeNotify(SHCNE_UPDATEITEM, SHCNF_PATHW | SHCNF_FLUSHNOWAIT, copyPath.c_str(),
                       nullptr);
        return;
    }

    // Mark it as a group and carry over the app order and this group's own
    // settings (colour, view, ...). Values go wherever the data-location
    // setting says, exactly like the original group's.
    MarkAsGroup(copyPath);
    std::wstring order = ReadGroupValue(source, L"Order");
    if (!order.empty()) {
        WriteGroupValue(copyPath, L"Order", order.c_str());
    }
    for (int id = 0; id < kGroupSettingCount; id++) {
        int value;
        if (GetGroupOwnSetting(source, (GroupSettingId)id, &value)) {
            SetGroupOwnSetting(copyPath, (GroupSettingId)id, value);
        }
    }
    ApplyGroupIcon(copyPath, ListGroupFiles(copyPath));
    RemoveAttributes(copyPath, FILE_ATTRIBUTE_HIDDEN);
    SHChangeNotify(SHCNE_UPDATEITEM, SHCNF_PATHW | SHCNF_FLUSHNOWAIT, copyPath.c_str(),
                   nullptr);
    RequestGroupCheck(copyPath);
    Wh_Log(L"Duplicated \"%s\" as \"%s\"", source.c_str(), copyPath.c_str());
}

void DissolveCurrentGroup() {
    HWND popup = g_popupWindow;
    std::wstring source = g_popup.folderPath;
    std::wstring title = g_popup.title;
    std::wstring question =
        IsItalian() ? L"Sciogliere il gruppo «" + title +
                          L"»? Tutte le app tornano sul desktop."
                    : L"Dissolve the group \"" + title +
                          L"\"? All its apps go back on the desktop.";
    g_popup.menuOpen = true;  // The popup must not close under the dialog.
    int answer = MessageBoxW(popup, question.c_str(),
                             Tr2(L"Dissolve group", L"Sciogli gruppo"),
                             MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON2);
    g_popup.menuOpen = false;
    if (answer != IDYES) {
        if (popup && IsWindow(popup)) {
            SetForegroundWindow(popup);
        }
        return;
    }
    if (popup) {
        DestroyWindow(popup);
    }
    DissolveGroup(source, ListGroupFiles(source), true);
}

void AddFilesToCurrentGroup() {
    HWND popup = g_popupWindow;
    std::wstring groupPath = g_popup.folderPath;

    std::vector<WCHAR> buffer(65536, L'\0');
    OPENFILENAMEW picker = {};
    picker.lStructSize = sizeof(picker);
    picker.hwndOwner = popup;
    picker.lpstrFilter = L"All files\0*.*\0";
    picker.lpstrFile = buffer.data();
    picker.nMaxFile = (DWORD)buffer.size();
    picker.lpstrTitle = Tr2(L"Add files to the group", L"Aggiungi file al gruppo");
    // OFN_NODEREFERENCELINKS: picking a shortcut copies the .lnk itself,
    // not the file it points at.
    picker.Flags = OFN_EXPLORER | OFN_ALLOWMULTISELECT | OFN_FILEMUSTEXIST |
                   OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR | OFN_NODEREFERENCELINKS;

    g_popup.menuOpen = true;  // Stay open under the picker.
    BOOL chosen = GetOpenFileNameW(&picker);
    g_popup.menuOpen = false;
    if (popup && IsWindow(popup)) {
        SetForegroundWindow(popup);
    }
    if (!chosen) {
        return;
    }

    // One file: the buffer holds its full path. Several: the folder, then
    // each file name, all zero-separated.
    std::vector<std::wstring> paths;
    const WCHAR* cursor = buffer.data();
    std::wstring first = cursor;
    cursor += first.size() + 1;
    if (*cursor == L'\0') {
        paths.push_back(first);
    } else {
        while (*cursor != L'\0') {
            std::wstring name = cursor;
            // A drive root already ends in a backslash ("C:\\").
            paths.push_back(first + ((!first.empty() && first.back() == L'\\') ? L"" : L"\\") + name);
            cursor += name.size() + 1;
        }
    }

    ComPtr<IFileOperation> operation;
    ComPtr<IShellItem> destination;
    if (FAILED(CoCreateInstance(CLSID_FileOperation, nullptr, CLSCTX_ALL,
                                IID_PPV_ARGS(&operation))) ||
        FAILED(SHCreateItemFromParsingName(groupPath.c_str(), nullptr,
                                           IID_PPV_ARGS(&destination)))) {
        Wh_Log(L"Couldn't start adding files to \"%s\"", groupPath.c_str());
        return;
    }
    operation->SetOperationFlags(FOF_ALLOWUNDO | FOF_RENAMEONCOLLISION);
    for (const std::wstring& path : paths) {
        ComPtr<IShellItem> item;
        if (SUCCEEDED(
                SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(&item)))) {
            operation->CopyItem(item.Get(), destination.Get(), nullptr, nullptr);
        }
    }
    HRESULT result = operation->PerformOperations();
    BOOL aborted = FALSE;
    operation->GetAnyOperationsAborted(&aborted);
    if (FAILED(result) || aborted) {
        Wh_Log(L"Adding files to \"%s\" didn't finish (error 0x%08X)", groupPath.c_str(),
               (unsigned)result);
    }
    RequestGroupCheck(groupPath);  // Icon/badge refresh via the watcher.
    if (popup && IsWindow(popup) && g_popup.folderPath == groupPath) {
        ReloadPopupItems(popup);
    }
}


// --- search across all groups -----------------------------------
//
// Ctrl+F on the desktop (or in a group popup), or the optional global
// Ctrl+Alt+Space hotkey, opens a small themed window listing apps from
// every group. Type to filter, arrows + Enter (or click) to launch, Esc
// to close. With an empty search it shows recently launched apps.
//
// The index is rebuilt each time the window opens (listing the group
// folders is cheap) and icons load lazily for the visible rows, through
// the same LoadItemIcon the popup uses. Recents live in the mod's
// storage. No keyboard hook: Ctrl+F is caught by the desktop windows we
// already subclass, and the global hotkey is a plain RegisterHotKey on
// the desktop window, so Explorer folder windows keep their own Ctrl+F.

struct SearchEntry {
    std::wstring name;
    std::wstring path;
    std::wstring group;  // The group's folder name.
    IconImage icon;
    bool iconLoaded = false;
};

struct {
    HWND window = nullptr;
    std::vector<SearchEntry> index;   // Every app in every group.
    std::vector<int> results;         // Indexes into `index`, best first.
    std::wstring query;
    int selected = 0;
    int offset = 0;                   // First visible result row.
    int hovered = -1;
    bool glass = false;
    bool caretOn = true;
    bool trackingMouse = false;
    RECT workArea = {};
} g_search;
CachedDib g_searchDib;
constexpr UINT_PTR kSearchCaretTimer = 11;
constexpr int kSearchVisibleRows = 8;

std::wstring LowerCopy(std::wstring text) {
    CharLowerBuffW(text.data(), (DWORD)text.size());
    return text;
}

void BuildSearchIndex() {
    g_search.index.clear();
    std::wstring desktopPath = GetDesktopFolderPath();
    for (const std::wstring& group : FindAllGroups(desktopPath)) {
        for (const GroupEntry& entry : ListGroupFiles(desktopPath + L"\\" + group)) {
            g_search.index.push_back({entry.name, entry.path, group, {}, false});
        }
    }
}

// Recent apps, most recent first, as "path|name|group" lines in storage.
std::vector<SearchEntry> LoadRecentApps() {
    std::vector<SearchEntry> recents;
    std::wstring text = LoadStoredText(L"RecentApps");
    size_t start = 0;
    while (start < text.size() && recents.size() < 8) {
        size_t end = text.find_first_of(L"*\n", start);
        std::wstring line = text.substr(start, end == std::wstring::npos
                                                   ? std::wstring::npos
                                                   : end - start);
        size_t firstBar = line.find(L'|');
        size_t secondBar =
            firstBar == std::wstring::npos ? std::wstring::npos : line.find(L'|', firstBar + 1);
        if (firstBar != std::wstring::npos && secondBar != std::wstring::npos) {
            std::wstring path = line.substr(0, firstBar);
            // Only keep recents that are still in a group.
            for (const SearchEntry& entry : g_search.index) {
                if (_wcsicmp(entry.path.c_str(), path.c_str()) == 0) {
                    recents.push_back(entry);
                    break;
                }
            }
        }
        if (end == std::wstring::npos) {
            break;
        }
        start = end + 1;
    }
    return recents;
}

void SaveRecentApp(const SearchEntry& launched) {
    std::vector<SearchEntry> recents = LoadRecentApps();
    recents.erase(std::remove_if(recents.begin(), recents.end(),
                                 [&](const SearchEntry& entry) {
                                     return _wcsicmp(entry.path.c_str(),
                                                     launched.path.c_str()) == 0;
                                 }),
                  recents.end());
    recents.insert(recents.begin(), launched);
    if (recents.size() > 8) {
        recents.resize(8);
    }
    std::wstring text;
    for (const SearchEntry& entry : recents) {
        text += entry.path + L"|" + entry.name + L"|" + entry.group + L"*";
    }
    StoreText(L"RecentApps", text.c_str());
}

void UpdateSearchResults() {
    g_search.results.clear();
    if (g_search.query.empty()) {
        // Recents first; before any exist, the first apps alphabetically.
        std::vector<SearchEntry> recents = LoadRecentApps();
        if (!recents.empty()) {
            for (const SearchEntry& recent : recents) {
                for (int i = 0; i < (int)g_search.index.size(); i++) {
                    if (_wcsicmp(g_search.index[i].path.c_str(), recent.path.c_str()) == 0) {
                        g_search.results.push_back(i);
                        break;
                    }
                }
            }
        } else {
            for (int i = 0; i < (int)g_search.index.size(); i++) {
                g_search.results.push_back(i);
            }
            std::sort(g_search.results.begin(), g_search.results.end(), [](int a, int b) {
                return StrCmpLogicalW(g_search.index[a].name.c_str(),
                                      g_search.index[b].name.c_str()) < 0;
            });
        }
    } else {
        std::wstring wanted = LowerCopy(g_search.query);
        std::vector<std::pair<int, int>> scored;  // (rank, index)
        for (int i = 0; i < (int)g_search.index.size(); i++) {
            std::wstring name = LowerCopy(g_search.index[i].name);
            size_t at = name.find(wanted);
            if (at != std::wstring::npos) {
                scored.push_back({at == 0 ? 0 : 1, i});
            } else if (LowerCopy(g_search.index[i].group).find(wanted) !=
                       std::wstring::npos) {
                scored.push_back({2, i});
            }
        }
        std::sort(scored.begin(), scored.end(), [](const auto& a, const auto& b) {
            if (a.first != b.first) {
                return a.first < b.first;
            }
            return StrCmpLogicalW(g_search.index[a.second].name.c_str(),
                                  g_search.index[b.second].name.c_str()) < 0;
        });
        for (const auto& entry : scored) {
            g_search.results.push_back(entry.second);
        }
    }
    g_search.selected = 0;
    g_search.offset = 0;
    g_search.hovered = -1;
}

int SearchWindowHeight() {
    int rows = std::clamp((int)g_search.results.size(), 1, kSearchVisibleRows);
    return Px(16) + Px(48) + Px(28) + rows * Px(48) + Px(30) + Px(12);
}

void ResizeSearchWindow() {
    if (!g_search.window) {
        return;
    }
    RECT current;
    GetWindowRect(g_search.window, &current);
    int width = Px(540);
    int height = SearchWindowHeight();
    int x = std::clamp((int)current.left, (int)g_search.workArea.left + Px(8),
                       (int)g_search.workArea.right - width - Px(8));
    int y = std::clamp((int)current.top, (int)g_search.workArea.top + Px(8),
                       (int)g_search.workArea.bottom - height - Px(8));
    SetWindowPos(g_search.window, nullptr, x, y, width, height,
                 SWP_NOZORDER | SWP_NOACTIVATE);
    InvalidateRect(g_search.window, nullptr, FALSE);
}

// The rectangle of visible row `row` (0-based on screen).
RECT SearchRowRect(int row, int clientWidth) {
    int top = Px(16) + Px(48) + Px(28) + row * Px(48);
    return {Px(12), top, clientWidth - Px(12), top + Px(48)};
}

void PaintSearch(HWND window, HDC screen) {
    RECT client;
    GetClientRect(window, &client);
    if (client.right <= 0 || client.bottom <= 0) {
        return;
    }
    PopupColors colors = GetPopupColors();
    IconCanvas canvas(client.right, client.bottom);
    DrawThemeBackground(canvas, colors, g_search.glass, &g_searchBackdrop, 2);

    // The search field.
    RECT field = {Px(16), Px(16), client.right - Px(16), Px(16) + Px(48)};
    canvas.FillRoundedRect((float)field.left, (float)field.top, (float)field.right,
                           (float)field.bottom, (float)Px(10), colors.field, 0.92f,
                           colors.accent, 0.45f, (float)Px(1));
    canvas.BlendMask(CachedTextMask(g_popup.symbolFont, L"\xE721", Px(32),
                                    field.bottom - field.top,
                                    DT_CENTER | DT_VCENTER | DT_SINGLELINE),
                     field.left + Px(8), field.top, colors.dimText);
    int textLeft = field.left + Px(48);
    std::wstring shown = g_search.query.empty()
                             ? Tr2(L"Search in all groups", L"Cerca in tutti i gruppi")
                             : g_search.query;
    canvas.BlendMask(CachedTextMask(g_popup.titleFont, shown,
                                    field.right - textLeft - Px(12),
                                    field.bottom - field.top,
                                    DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS |
                                        DT_NOPREFIX),
                     textLeft, field.top,
                     g_search.query.empty() ? colors.dimText : colors.text);
    if (g_search.caretOn) {
        int caretX = textLeft + (g_search.query.empty()
                                     ? 0
                                     : TextWidth(g_popup.titleFont, g_search.query) + Px(2));
        canvas.FillRoundedRect((float)caretX, (float)field.top + Px(12), (float)caretX + Px(2),
                               (float)field.bottom - Px(12), (float)Px(1), colors.accent,
                               1.0f);
    }

    // Section label: recents or results.
    std::wstring label = g_search.query.empty()
                             ? Tr2(L"Recent", L"Recenti")
                             : std::to_wstring(g_search.results.size()) +
                                   Tr2(L" results", L" risultati");
    canvas.BlendMask(CachedTextMask(g_popup.labelFont, label, client.right - Px(32), Px(28),
                                    DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX),
                     Px(16), Px(16) + Px(48), colors.dimText);

    if (g_search.results.empty()) {
        RECT message = {0, Px(92), client.right, Px(92) + Px(48)};
        canvas.BlendMask(CachedTextMask(g_popup.labelFont,
                                        Tr2(L"No app found", L"Nessuna app trovata"),
                                        message.right - message.left,
                                        message.bottom - message.top,
                                        DT_CENTER | DT_VCENTER | DT_SINGLELINE),
                         message.left, message.top, colors.dimText);
    }

    int visible = std::min(kSearchVisibleRows,
                           (int)g_search.results.size() - g_search.offset);
    for (int row = 0; row < visible; row++) {
        int resultIndex = g_search.offset + row;
        SearchEntry& entry = g_search.index[g_search.results[resultIndex]];
        RECT rect = SearchRowRect(row, client.right);
        if (resultIndex == g_search.selected || row == g_search.hovered) {
            float strength = resultIndex == g_search.selected
                                 ? std::max(colors.hoverOpacity, 0.16f)
                                 : colors.hoverOpacity;
            canvas.FillRoundedRect((float)rect.left, (float)rect.top + Px(2),
                                   (float)rect.right, (float)rect.bottom - Px(2),
                                   (float)Px(8), colors.shade, strength, colors.shade,
                                   colors.theme == (int)PopupTheme::Auto ? 0.0f : 0.35f,
                                   (float)Px(1));
        }
        if (!entry.iconLoaded) {
            entry.icon = LoadItemIcon(entry.path, Px(32));
            entry.iconLoaded = true;
        }
        canvas.DrawImage(entry.icon, rect.left + Px(10),
                         rect.top + (rect.bottom - rect.top - Px(32)) / 2);
        int nameLeft = rect.left + Px(54);
        int groupWidth = Px(150);
        canvas.BlendMask(CachedTextMask(g_popup.labelFont, entry.name,
                                        rect.right - groupWidth - nameLeft - Px(8),
                                        rect.bottom - rect.top,
                                        DT_LEFT | DT_VCENTER | DT_SINGLELINE |
                                            DT_END_ELLIPSIS | DT_NOPREFIX),
                         nameLeft, rect.top, colors.text);
        canvas.BlendMask(CachedTextMask(g_popup.labelFont, entry.group, groupWidth - Px(12),
                                        rect.bottom - rect.top,
                                        DT_RIGHT | DT_VCENTER | DT_SINGLELINE |
                                            DT_END_ELLIPSIS | DT_NOPREFIX),
                         rect.right - groupWidth, rect.top, colors.dimText);
    }

    // Footer hint.
    canvas.BlendMask(
        CachedTextMask(g_popup.labelFont,
                       Tr2(L"Enter opens - Esc closes - arrows move",
                           L"Invio apre - Esc chiude - frecce per scorrere"),
                       client.right - Px(32), Px(30),
                       DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX),
        Px(16), client.bottom - Px(12) - Px(30), colors.dimText);

    PresentPixels(screen, canvas.Pixels().data(), client.right, client.bottom, g_searchDib,
                  client.right, client.bottom);
}

void LaunchSearchResult(int resultIndex) {
    if (resultIndex < 0 || resultIndex >= (int)g_search.results.size()) {
        return;
    }
    SearchEntry entry = g_search.index[g_search.results[resultIndex]];
    SaveRecentApp(entry);
    if (g_search.window) {
        DestroyWindow(g_search.window);
    }
    SHELLEXECUTEINFOW info = {};
    info.cbSize = sizeof(info);
    info.lpFile = entry.path.c_str();
    info.nShow = SW_SHOWNORMAL;
    if (!ShellExecuteExW(&info)) {
        Wh_Log(L"Couldn't launch \"%s\" from search (error %u)", entry.path.c_str(),
               (unsigned)GetLastError());
    }
}

LRESULT CALLBACK SearchWindowProc(HWND window, UINT message, WPARAM wParam,
                                  LPARAM lParam) {
    BusyScope busy;
    if (message == g_msgSettingsChanged && message) {
        InvalidatePopupFrame();
        ApplyCornerPreference(window);
        InvalidateRect(window, nullptr, FALSE);
        return 0;
    }
    switch (message) {
        case WM_PAINT: {
            PAINTSTRUCT paint;
            HDC dc = BeginPaint(window, &paint);
            PaintSearch(window, dc);
            EndPaint(window, &paint);
            return 0;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_TIMER:
            if (wParam == kSearchCaretTimer) {
                g_search.caretOn = !g_search.caretOn;
                InvalidateRect(window, nullptr, FALSE);
            }
            return 0;
        case WM_KEYDOWN:
            if (wParam == VK_ESCAPE) {
                DestroyWindow(window);
            } else if (wParam == VK_RETURN) {
                LaunchSearchResult(g_search.selected);
            } else if (wParam == VK_DOWN || wParam == VK_UP) {
                int count = (int)g_search.results.size();
                if (count > 0) {
                    g_search.selected = std::clamp(
                        g_search.selected + (wParam == VK_DOWN ? 1 : -1), 0, count - 1);
                    if (g_search.selected < g_search.offset) {
                        g_search.offset = g_search.selected;
                    }
                    if (g_search.selected >= g_search.offset + kSearchVisibleRows) {
                        g_search.offset = g_search.selected - kSearchVisibleRows + 1;
                    }
                    g_search.caretOn = true;
                    InvalidateRect(window, nullptr, FALSE);
                }
            }
            return 0;
        case WM_CHAR:
            if (wParam == VK_BACK) {
                if (!g_search.query.empty()) {
                    g_search.query.pop_back();
                    UpdateSearchResults();
                    ResizeSearchWindow();
                }
            } else if (wParam >= 32 && wParam != 127) {
                g_search.query.push_back((wchar_t)wParam);
                g_search.caretOn = true;
                UpdateSearchResults();
                ResizeSearchWindow();
            }
            return 0;
        case WM_MOUSEMOVE: {
            if (!g_search.trackingMouse) {
                TRACKMOUSEEVENT track = {sizeof(track), TME_LEAVE, window, 0};
                TrackMouseEvent(&track);
                g_search.trackingMouse = true;
            }
            POINT point = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            RECT client;
            GetClientRect(window, &client);
            int hovered = -1;
            int visible = std::min(kSearchVisibleRows,
                                   (int)g_search.results.size() - g_search.offset);
            for (int row = 0; row < visible; row++) {
                RECT rowRect = SearchRowRect(row, client.right);
                if (PtInRect(&rowRect, point)) {
                    hovered = row;
                    break;
                }
            }
            if (hovered != g_search.hovered) {
                g_search.hovered = hovered;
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
            RECT client;
            GetClientRect(window, &client);
            int visible = std::min(kSearchVisibleRows,
                                   (int)g_search.results.size() - g_search.offset);
            for (int row = 0; row < visible; row++) {
                RECT rowRect = SearchRowRect(row, client.right);
                if (PtInRect(&rowRect, point)) {
                    LaunchSearchResult(g_search.offset + row);
                    break;
                }
            }
            return 0;
        }
        case WM_MOUSEWHEEL: {
            int delta = GET_WHEEL_DELTA_WPARAM(wParam);
            int maxOffset =
                std::max(0, (int)g_search.results.size() - kSearchVisibleRows);
            g_search.offset = std::clamp(g_search.offset + (delta < 0 ? 1 : -1), 0, maxOffset);
            InvalidateRect(window, nullptr, FALSE);
            return 0;
        }
        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE) {
                PostMessageW(window, WM_CLOSE, 0, 0);
            }
            break;
        case WM_CLOSE:
            DestroyWindow(window);
            return 0;
        case kMsgCloseNow:
            DestroyWindow(window);
            return 0;
        case WM_NCDESTROY:
            KillTimer(window, kSearchCaretTimer);
            FreeCachedDib(g_searchDib);
            g_searchBackdrop.Clear();
            g_search.window = nullptr;
            g_search.index.clear();
            g_search.results.clear();
            g_search.query.clear();
            g_search.trackingMouse = false;
            // The search borrowed the popup's fonts/colours state.
            FreePopupResources();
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

void OpenSearchWindow() {
    if (g_search.window) {
        SetForegroundWindow(g_search.window);
        return;
    }
    if (!g_windowClassesRegistered) {
        return;
    }
    if (HWND popup = g_popupWindow) {
        DestroyWindow(popup);  // Also destroys the settings panel.
    }

    // On the monitor under the mouse, centred, in the upper part.
    POINT cursor;
    GetCursorPos(&cursor);
    HMONITOR monitor = MonitorFromPoint(cursor, MONITOR_DEFAULTTONEAREST);
    UINT dpiX = 96, dpiY = 96;
    GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpiX, &dpiY);
    MONITORINFO monitorInfo = {};
    monitorInfo.cbSize = sizeof(monitorInfo);
    GetMonitorInfoW(monitor, &monitorInfo);
    g_search.workArea = monitorInfo.rcWork;

    // Borrow the popup's drawing state (fonts, colours, theme): no group
    // is open, so the tint is none and the theme stands on its own.
    g_popup.dpi = dpiX;
    g_popup.dark = IsSystemDarkMode();
    g_popup.highContrast = IsHighContrast();
    g_popup.tint = kNoTint;
    g_popup.folderPath.clear();
    g_popup.title.clear();
    g_popup.isGroup = true;
    CreatePopupFonts();

    BuildSearchIndex();
    g_search.query.clear();
    g_search.caretOn = true;
    UpdateSearchResults();

    int width = Px(540);
    int height = SearchWindowHeight();
    int x = g_search.workArea.left + ((g_search.workArea.right - g_search.workArea.left) - width) / 2;
    int y = g_search.workArea.top +
            ((g_search.workArea.bottom - g_search.workArea.top) - height) / 4;
    // capture the backdrop for Liquid Glass while the search
    // window doesn't exist yet. Resizing while typing stretches it.
    g_searchBackdrop.Clear();
    if (g_settings.popupTheme == PopupTheme::Liquid && !g_popup.highContrast) {
        CaptureBackdrop(g_searchBackdrop, {x, y, x + width, y + height});
    }
    HWND window = CreateWindowExW(WS_EX_TOOLWINDOW, g_searchClassName.c_str(),
                                  Tr2(L"Search groups", L"Cerca nei gruppi"), WS_POPUP, x, y,
                                  width, height, nullptr, nullptr, g_module, nullptr);
    if (!window) {
        Wh_Log(L"Couldn't create the search window (error %u)", (unsigned)GetLastError());
        FreePopupResources();
        return;
    }
    g_search.window = window;
    ApplyCornerPreference(window);
    BOOL darkMode = g_popup.dark;
    DwmSetWindowAttribute(window, 20, &darkMode, sizeof(darkMode));
    // Clear centre + refracted rim, as the popup (see there).
    g_search.glass = GetPopupColors().wantsBlur && !g_popup.highContrast &&
                     PrepareGlassBehind(window, g_searchBackdrop);
    SetTimer(window, kSearchCaretTimer, 530, nullptr);
    ShowWindow(window, SW_SHOW);
    SetForegroundWindow(window);
    SetFocus(window);
}

// Opens the popup for a group (or other folder), beside it on the desktop.
// `anchor` is the group's icon and `item` is the icon plus its label, both
// in screen coordinates. `byHover`: opened by hovering, so it doesn't take
// the focus, and closes when the mouse leaves (see CheckMouseLeft).
void ShowGroupPopup(const std::wstring& folderPath, const std::wstring& title,
                    const RECT& anchor, const RECT& item, bool isGroup, bool byHover) {
    // The search window borrows the popup's drawing state (fonts, items),
    // so it must close before a popup opens over it -- otherwise whichever
    // closes first frees the other's resources. (OpenSearchWindow does
    // the same to the popup.) DestroyWindow runs its cleanup now, on
    // this thread, before anything below touches that state.
    if (g_search.window) {
        DestroyWindow(g_search.window);
    }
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
    PreloadVisiblePopupItems();  // before the opening animation.
    g_popup.animation = 0;
    g_popup.contentOpacity = 1;

    // capture the backdrop for Liquid Glass now, while the
    // popup doesn't exist yet, so it isn't in its own picture. Only in
    // RAM, cleared on close; failure falls back to frosted glass.
    g_popupBackdrop.Clear();
    if (g_settings.popupTheme == PopupTheme::Liquid && !g_popup.highContrast) {
        CaptureBackdrop(g_popupBackdrop, g_popup.fullRect);
    }

    // With the animation, the window starts out exactly over the group's
    // icon, and grows from there. The soft fade instead starts at full
    // size and only fades/rises (see StepOpenClose).
    RECT start = g_popup.fullRect;
    if (g_settings.animatePopup && g_settings.openAnimation != OpenAnimation::Fade) {
        start = anchor;
    }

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
    ApplyCornerPreference(window);
    BOOL darkMode = g_popup.dark;
    DwmSetWindowAttribute(window, 20, &darkMode, sizeof(darkMode));

    // The blurred, see-through background, like the Start menu (see
    // EnableBlurBehind above). If it can't be turned on, the popup is solid.
    // Liquid Glass: with a captured backdrop there
    // is NO acrylic under the centre (it flattened the background
    // into a uniform colour); the centre is clear glass over the
    // real sharp live background and only the rim is refracted.
    // Transparency off: opaque capture. No capture: frosted glass.
    g_popup.glass = GetPopupColors().wantsBlur && !g_popup.highContrast &&
                    PrepareGlassBehind(window, g_popupBackdrop);

    if (g_settings.animatePopup) {
        g_popup.contentOpacity = 0;  // Fully faded until the first step.
        EnsurePopupFrame();  // draw once, before the animation.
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

constexpr UINT_PTR kHoverOpenTimer = 0x4C52;  // Not the original mod's ID.

LRESULT CALLBACK DesktopListSubclassProc(HWND list, UINT message, WPARAM wParam,
                                         LPARAM lParam, DWORD_PTR) {
    BusyScope busy;
    // Ctrl+F on the desktop searches all groups. Only the
    // desktop list sees this; Explorer folder windows keep their Ctrl+F.
    if (message == WM_KEYDOWN && wParam == 'F' && GetKeyState(VK_CONTROL) < 0 &&
        !(GetKeyState(VK_MENU) < 0)) {
        OpenSearchWindow();
        return 0;
    }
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
    }
    return DefSubclassProc(list, message, wParam, lParam);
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
    if (message == g_msgSyncHotkey && message) {
        // (Un)register the optional global search hotkey on the desktop
        // thread, which owns this window.
        UnregisterHotKey(window, kSearchHotkeyId);
        if (g_settings.searchHotkey &&
            !RegisterHotKey(window, kSearchHotkeyId,
                            MOD_CONTROL | MOD_ALT | MOD_NOREPEAT, VK_SPACE)) {
            Wh_Log(L"Couldn't register Ctrl+Alt+Space (already in use?)");
        }
        return 0;
    }
    if (message == WM_HOTKEY && wParam == kSearchHotkeyId) {
        OpenSearchWindow();
        return 0;
    }
    if (message == g_msgStopPlacing && message) {
        UnregisterHotKey(window, kSearchHotkeyId);
        g_placements.clear();
        KillTimer(window, kPlacementTimer);
        if (HWND list = g_desktopList) {
            KillTimer(list, kHoverOpenTimer);  // Same thread, so allowed here.
        }
        return 0;
    }
    if (message == WM_TIMER && wParam == kPlacementTimer) {
        ProcessPlacements(window);
        return 0;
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
// folder with that ID still exists, wherever it is on the drive. To be safe,
// this first checks that it works for the Desktop folder itself, and only
// looks at groups on the same drive as the Desktop.
void ForgetDeletedGroups() {
    HANDLE desktop = OpenForInfo(GetDesktopFolderPath());
    if (desktop == INVALID_HANDLE_VALUE) {
        return;
    }
    std::wstring desktopId = FileIdText(desktop);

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
        HANDLE file = OpenFileById(desktop, &descriptor, FILE_READ_ATTRIBUTES,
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
    if (!desktopId.empty() && exists(desktopId) == 1) {
        std::wstring drive = desktopId.substr(0, kDriveLength);
        std::vector<std::wstring> ids;
        {
            std::lock_guard<std::mutex> lock(g_storageLock);
            for (const auto& group : g_groupData) {
                ids.push_back(group.first);
            }
        }
        for (const std::wstring& id : ids) {
            if (id.compare(0, drive.size(), drive) == 0 && exists(id) == 0) {
                gone.push_back(id);
            }
        }
    }
    CloseHandle(desktop);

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
                    if (g_msgSyncHotkey) {
                        SendMessageW(defView, g_msgSyncHotkey, 0, 0);
                    }
                } else {
                    Wh_Log(L"Couldn't watch the desktop for double-clicks");
                }
                // And the icon list itself, for opening groups by hovering.
                if (!WindhawkUtils::SetWindowSubclassFromAnyThread(
                        list, DesktopListSubclassProc, 0)) {
                    Wh_Log(L"Couldn't watch the desktop for hovering");
                }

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
void RegisterWindowClasses() {
    std::wstring suffix = std::to_wstring(GetTickCount64());
    g_popupClassName = L"DesktopAppGroupsLiquid_Popup_" + suffix;
    g_panelClassName = L"DesktopAppGroupsLiquid_Settings_" + suffix;
    g_searchClassName = L"DesktopAppGroupsLiquid_Search_" + suffix;
    g_windowClassesRegistered =
        RegisterPopupClass() && RegisterPanelClass() && RegisterSearchClass();
    if (!g_windowClassesRegistered) {
        Wh_Log(L"Couldn't register the popup's window classes (error %u)",
               (unsigned)GetLastError());
    }
}

// Called first. Returning FALSE tells Windhawk to unload the mod.
BOOL Wh_ModInit() {
    Wh_Log(L"Starting in explorer.exe process %u",
           (unsigned)GetCurrentProcessId());
    LoadSettings();
    g_userPrefix = CurrentUserPrefix();
    LoadAllGroupsSettings();
    LoadStoredGroups();
    RegisterModMessages();

    // Remember which DLL we are, for registering the popup's window class.
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)&Wh_ModInit, &g_module);
    RegisterWindowClasses();

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) {
        return FALSE;
    }

    // Hook DoDragDrop (ole32 is already linked, see @compilerOptions).
    if (!WindhawkUtils::SetFunctionHook(DoDragDrop, DoDragDrop_Hook,
                                        &DoDragDrop_Original)) {
        Wh_Log(L"Couldn't hook DoDragDrop");
        return FALSE;
    }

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
    bool wasAppCount = g_settings.showAppCount;
    GroupIconStyle wasIconStyle = g_settings.groupIconStyle;
    StopWorker();
    LoadSettings();
    StartWorker();

    // hotkey on/off, badge on/off (redraw group icons), and
    // theme changes repaint whatever is open (full effect next open).
    if (HWND defView = g_desktopDefView) {
        if (g_msgSyncHotkey) {
            SendMessageW(defView, g_msgSyncHotkey, 0, 0);
        }
    }
    if ((g_settings.showAppCount != wasAppCount ||
         g_settings.groupIconStyle != wasIconStyle) &&
        g_watcherThread) {
        std::wstring desktopPath = GetDesktopFolderPath();
        for (const std::wstring& group : FindAllGroups(desktopPath)) {
            RequestGroupCheck(desktopPath + L"\\" + group);
        }
    }
    // Repaint whatever is open, but on its own thread: this callback runs
    // on Windhawk's engine thread, and freeing the cached popup frame
    // here could race a paint in progress. Each window handles
    // g_msgSettingsChanged itself; with nothing open, nothing is
    // painting, so invalidating directly is safe.
    bool posted = false;
    if (g_msgSettingsChanged) {
        for (HWND window :
             {g_popupWindow.load(), SettingsPanelWindow(), g_search.window}) {
            if (window) {
                posted |= PostMessageW(window, g_msgSettingsChanged, 0, 0) != FALSE;
            }
        }
    }
    if (!posted) {
        InvalidatePopupFrame();
    }

    // If "Keep group data inside the group folders" changed, have the group
    // watcher move every group's data over now. (If the watcher isn't running
    // yet, it checks every group when it starts anyway.)
    if (g_dataInFolder != wasInFolder && g_watcherThread) {
        std::wstring desktopPath = GetDesktopFolderPath();
        for (const std::wstring& group : FindAllGroups(desktopPath)) {
            RequestGroupCheck(desktopPath + L"\\" + group);
        }
    }
}

// Called when the mod is disabled or Explorer exits. Everything the mod set up
// must be undone here, because the mod's code is about to be removed from
// Explorer. (Windhawk removes the DoDragDrop hook for us.)
void Wh_ModUninit() {
    Wh_Log(L"Stopping");
    StopWorker();

    // Stop watching the desktop. First clear the placing to-do list and its
    // timer: timers can only be stopped from the window's own thread, which
    // SendMessage runs this on.
    if (HWND defView = g_desktopDefView) {
        SendMessageW(defView, g_msgStopPlacing, 0, 0);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(defView, DefViewSubclassProc);
        g_desktopDefView = nullptr;
    }
    if (HWND list = g_desktopList) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(list, DesktopListSubclassProc);
    }

    // Close the popup if it's open. SendMessage runs this on the popup's own
    // thread, which is required for destroying a window. Closing it also ends
    // its right-click menu or colour picker, if one is open.
    if (HWND popup = g_popupWindow) {
        SendMessageW(popup, kMsgCloseNow, 0, 0);
    }
    if (g_search.window) {
        SendMessageW(g_search.window, kMsgCloseNow, 0, 0);
    }

    // Wait for any of the mod's code that's still running to finish (see
    // "Staying safe while unloading" near the top). Usually there's none; if
    // you're mid-drag or answering a prompt, this waits until you're done.
    while (g_busyCount > 0) {
        Sleep(100);
    }

    if (g_windowClassesRegistered) {
        UnregisterClassW(g_popupClassName.c_str(), g_module);
        UnregisterClassW(g_panelClassName.c_str(), g_module);
        UnregisterClassW(g_searchClassName.c_str(), g_module);
        g_windowClassesRegistered = false;
    }

    // Stop the watcher last, since the popup can send it requests.
    StopGroupWatcher();

    // Nothing's drawing text any more.
    ReleaseTextFactories();

    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
}
