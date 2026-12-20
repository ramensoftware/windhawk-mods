// ==WindhawkMod==
// @id              pebble-shell
// @name            Pebble Shell
// @description     Customize your Windows desktop with a top bar, floating or tiled windows, workspaces, app search, media controls and a notification center.
// @version         1.0
// @author          moksha
// @github          https://github.com/anlyetim
// @license         GPL-3.0
// @include         windhawk.exe
// @include         explorer.exe
// @include         ShellExperienceHost.exe
// @compilerOptions -ld2d1 -ldwrite -ld3d11 -ldxgi -ldcomp -ldwmapi -lole32 -loleaut32 -luuid -lruntimeobject -lwindowsapp -lshcore -lshell32 -lshlwapi -luser32 -lgdi32 -ladvapi32 -lwindowscodecs -lpowrprof -lversion -ldxva2 -lwbemuuid -lwinmm -lcomctl32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Pebble Shell

Pebble Shell brings a customizable top bar, workspaces and a notification
center to Windows. It includes its own window manager. Choose floating
windows or automatic tiling in Settings.

![Pebble Shell top bar with sample data](https://raw.githubusercontent.com/anlyetim/windhawk-mods/a630804b49b302235bcc52bef6299768ac7967b0/floating-bar.png)

## How the pieces work together

Unlike a standalone top bar or tiling manager, Pebble Shell uses one
workspace model for the bar, app search, live previews and window placement.
The notification center groups messages by app. Its cards share the shell's
theme, Do Not Disturb switch and reply flow. The AI rings sit inside this
bar and follow its layout and scale, independent of the Windows taskbar.

## Getting started

- Disable Compact Notifications before enabling Pebble Shell. Both intercept
  Windows banners and can show duplicate cards. Also disable other tiling
  managers and any earlier local Winpulse shells to avoid competing shortcuts.
- Changes made in Pebble Shell settings override the corresponding Windhawk
  setting until you change that value in Windhawk.
- Press Win to open the workspace overview and search for apps.
- Open Settings to rearrange bar items, adjust panel scale or restore the
  Windows taskbar, which is hidden by default.
- Allow desktop apps to access notifications in Windows privacy settings
  to populate the notification center.

![Rearrange items in the bar layout editor](https://raw.githubusercontent.com/anlyetim/windhawk-mods/a630804b49b302235bcc52bef6299768ac7967b0/layout.png)

## AI usage

Hover over a provider icon to see usage for the last five hours and week
when available. A dash means that the provider has no data for that period.
The indicators use local Codex session records and Claude usage history.
When the indicators are enabled and Antigravity is installed, Pebble Shell
automatically runs `agy usage --json` every five minutes. The CLI may contact
its provider. Turn off AI usage indicators in Settings to stop these checks.

## Privacy and controls

- The clipboard history button enables an in-memory history of copied text
  and images, which can include sensitive content. Turning it off clears
  this history and stops collection. Images are limited to 16 MiB each and
  the combined history payload to 48 MiB, including pins.
- Notification cards use local images. The sidebar can optionally fetch
  missing avatars from HTTPS URLs embedded in notifications. Any sending
  app can specify a host, which can see your IP address and request time.
  **Download remote notification avatars** is off by default in Windhawk.
  Leave it off to prevent these requests.
- Workspace and closing animations can keep screen captures of windows
  in memory, including overlapping content. Both effects can be disabled.
- Night light temporarily adjusts the display gamma ramps. Turn it off
  to restore the calibration captured before the adjustment.

## Credits

Created by moksha. Inspired by end-4's illogical impulse.
Includes illogical winpulse Tiling and Material Symbols (Apache 2.0).
Notification cards adapted from Compact Notifications 1.2 by Wheatlay,
with detection techniques from Toast auto-dismiss by nikitor32 and
Notifications placement by m417z. Licensed under GPL-3.0.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- palette: orchid
  $name: Color scheme
  $name:tr: Renk şeması
  $options:
  - orchid: Orchid
  - ocean: Ocean
  - forest: Forest
  - sunset: Sunset
  - rose: Rose
  - teal: Teal
  - crimson: Crimson
  - monochrome: Monochrome
  - amoled: AMOLED
- theme: dark
  $name: Theme
  $name:tr: Tema
  $options:
  - dark: Dark
  - light: Light
  $options:tr:
  - dark: Koyu
  - light: Açık
- iconStyle: rounded
  $name: Icon style
  $name:tr: Simge stili
  $options:
  - rounded: Rounded
  - outlined: Outlined
  - sharp: Sharp
  - roundedFilled: Rounded Filled
  - outlinedFilled: Outlined Filled
  - sharpFilled: Sharp Filled
- fontFamily: "Segoe UI Variable Text"
  $name: Font
  $name:tr: Yazı tipi
  $description: Google Sans Flex or Rubik look closest to illogical impulse when installed.
  $description:tr: Yüklüyse Google Sans Flex veya Rubik, illogical impulse görünümüne en yakın sonucu verir.
- barStyle: hug
  $name: Bar style
  $name:tr: Bar stili
  $options:
  - hug: Hug
  - float: Float
  - rect: Rect
  - simplePills: Pills
  - pills: Pills (Modern)
  - transparent: Transparent
- barScale: pct100
  $name: Bar scale
  $name:tr: Üst çubuk ölçeği
  $options:
  - pct100: "100%"
  - pct90: "90%"
  - pct80: "80%"
  - pct70: "70%"
- panelScale: pct100
  $name: Panel scale
  $name:tr: Panel ölçeği
  $description: Scales the sidebar, bar popups and volume or brightness indicators.
  $description:tr: Sağ paneli, açılır panelleri, ses ve parlaklık göstergelerini ölçekler.
  $options:
  - pct100: "100%"
  - pct90: "90%"
  - pct80: "80%"
  - pct70: "70%"
- popupScale: 100
  $name: Additional popup scale (%)
  $name:tr: Açılır paneller için ek ölçek (%)
  $description: Applied on top of Panel scale. Leave at 100 to match the sidebar.
  $description:tr: Panel ölçeği üzerine uygulanır. Sağ panelle aynı ölçek için 100 bırakın.
- notificationCorner: topRight
  $name: Notification position
  $name:tr: Bildirim konumu
  $options:
  - topRight: Top right
  - topLeft: Top left
  - bottomRight: Bottom right
  - bottomLeft: Bottom left
  $options:tr:
  - topRight: Sağ üst
  - topLeft: Sol üst
  - bottomRight: Sağ alt
  - bottomLeft: Sol alt
- sidebarWidth: 420
  $name: Sidebar width
  $name:tr: Kenar çubuğu genişliği
- notificationSize: 100
  $name: Notification pop-up size (%)
  $name:tr: Bildirim pop-up boyutu (%)
  $description: Size of the notification cards that pop up (50-150).
  $description:tr: Açılan bildirim kartlarının boyutu (50-150).
- mainMonitor: system
  $name: Main monitor
  $name:tr: Ana monitör
  $description: Monitors are numbered from left to right. The main monitor always gets the full bar.
  $description:tr: Monitörler soldan sağa numaralanır. Ana monitörde her zaman tam bar görünür.
  $options:
  - system: Windows primary
  - "1": Monitor 1
  - "2": Monitor 2
  - "3": Monitor 3
  $options:tr:
  - system: Windows ana ekranı
  - "1": 1. monitör
  - "2": 2. monitör
  - "3": 3. monitör
- secondaryBar: full
  $name: Bar on other monitors
  $name:tr: Diğer monitörlerde bar
  $description: Simple shows only the workspaces and clock in the middle and the notification button on the right.
  $description:tr: Basit, ortada yalnızca çalışma alanlarını ve saati, sağda bildirim düğmesini gösterir.
  $options:
  - full: Full
  - simple: Simple
  $options:tr:
  - full: Tam
  - simple: Basit
- barHeight: 40
  $name: Bar height
  $name:tr: Bar yüksekliği

- workspaceStyle: icons
  $name: Workspace buttons
  $name:tr: Çalışma alanı düğmeleri
  $options:
  - icons: App icons and dots
  - numbers: Numbers
  - roman: Roman numerals
  - dots: Dots only
  $options:tr:
  - icons: Uygulama simgeleri ve noktalar
  - numbers: Numaralar
  - roman: Roma rakamları
  - dots: Yalnızca noktalar
- showLeftSection: true
  $name: Overview and title when taskbar is off
  $name:tr: Görev çubuğu kapalıyken genel görünüm ve başlık
- floatingTaskbar: true
  $name: Minimized windows taskbar (tiling and floating)
  $name:tr: Küçültülmüş pencereler (döşeme ve serbest mod)
- showAiUsage: true
  $name: AI usage indicators
  $name:tr: Yapay zekâ kullanım göstergeleri
- showResources: true
  $name: Show CPU, memory and swap
  $name:tr: CPU, bellek ve takas göster
- showMedia: true
  $name: Show media
  $name:tr: Medyayı göster
- showScreenshot: true
  $name: Screenshot button
  $name:tr: Ekran görüntüsü düğmesi
- showPicker: true
  $name: Color picker button
  $name:tr: Renk seçici düğmesi
- showTheme: true
  $name: Theme button
  $name:tr: Tema düğmesi
- showMic: true
  $name: Microphone button
  $name:tr: Mikrofon düğmesi
- showVolume: true
  $name: Volume button
  $name:tr: Ses düğmesi
- showClipboard: true
  $name: Clipboard history button
  $name:tr: Pano geçmişi düğmesi
- showCalculator: true
  $name: Calculator button
  $name:tr: Hesap makinesi düğmesi
- showTerminal: true
  $name: Terminal button
  $name:tr: Terminal düğmesi
- terminal: ""
  $name: Terminal
  $name:tr: Terminal
  $description: wt, pwsh, powershell, cmd, gitbash, wsl, wezterm or alacritty. Empty uses the first one found.
- dndSilence: true
  $name: Do not disturb silences notification sounds
  $name:tr: Rahatsız etmeyin bildirim seslerini de kapatır
  $description: The shell's do not disturb (middle click on the notification button) is not Windows' own. With this off, Windows may still play notification sounds.
- timeFormat: "HH:mm"
  $name: Time format
  $name:tr: Saat biçimi
- dateFormat: "ddd, dd/MM"
  $name: Date format
  $name:tr: Tarih biçimi
- hideTaskbar: true
  $name: Hide the Windows taskbar
  $name:tr: Windows görev çubuğunu gizle
- screenCorners: true
  $name: Round screen corners
  $name:tr: Ekran köşelerini yuvarla
- frameRate: 0
  $name: Frame rate (0 = monitor)
  $name:tr: Kare hızı (0 = monitör)
- overviewShortcut: "Win+Tab"
  $name: Overview shortcut (Win+Tab also enables Win alone)
  $name:tr: Genel görünüm kısayolu (Win+Tab tek başına Win tuşunu da etkinleştirir)
- sidebarShortcut: "Win+N"
  $name: Notification center shortcut
  $name:tr: Bildirim merkezi kısayolu
- overviewBlur: true
  $name: Blur the background of the overview
  $name:tr: Genel görünümde arka planı bulanıklaştır
- sessionShortcut: ""
  $name: Session screen shortcut (optional)
  $name:tr: Oturum ekranı kısayolu (isteğe bağlı)
- nightLightKelvin: 4500
  $name: Night light temperature (K)
  $name:tr: Gece ışığı sıcaklığı (K)
- pomodoroMinutes: 25
  $name: Focus timer (minutes)
  $name:tr: Odak zamanlayıcısı (dakika)
- breakMinutes: 5
  $name: Break timer (minutes)
  $name:tr: Mola zamanlayıcısı (dakika)
- appearance:
  - theme: winpulse
    $name: Theme
    $options:
    - winpulse: Pebble Shell
    - auto: Follow Windows
    - dark: Always black
    - light: Always white
  - size: 100
    $name: Size (%)
    $description: 100 is the base size. From 80 to 200.
  - maxLines: 4
    $name: Lines of text
    $description: Longer messages make the card taller up to this many lines; the rest is cut off with "…". From 1 to 10.
  - width: 392
    $name: Card width
    $description: In pixels at 100% size. From 280 to 600.
  - cornerRadius: 22
    $name: Corner radius
    $description: Roundness of the cards, in pixels. 0 makes square corners. From 0 to 24.
  - opacity: 100
    $name: Background opacity (%)
    $description: Below 100 the desktop shows through the cards. From 30 to 100.
  - cardColor: ""
    $name: Card color
    $description: Hex color like #202020. Empty uses the theme's color.
  - textColor: ""
    $name: Text color
    $description: Hex color like #FFFFFF. Empty uses the theme's color.
  - margin: 6
    $name: Distance from the screen edge
    $description: Extra space between the cards and the screen edge, in pixels. From 0 to 200.
  $name: Appearance
- avatars:
  - show: true
    $name: App icons and sender photos
    $name:tr: Uygulama simgeleri ve gönderen fotoğrafları
    $description: Show the source app icon beside the sender photo, or on its own when there is no photo.
  - shape: circle
    $name: Shape
    $options:
    - circle: Circle
    - rounded: Rounded square
    - square: Square
  - appName: true
    $name: Show the app name
    $description: Adds the app's name before the sender, e.g. "Discord · Anna".
  $name: Avatars
- remoteAvatars: false
  $name: Download remote notification avatars
  $name:tr: Uzak bildirim profil fotoğraflarını indir
  $description: Allow HTTPS image requests to hosts specified by notifications when no local photo is available.
  $description:tr: Yerel fotoğraf yoksa bildirimdeki sunucudan HTTPS ile görsel al.
- animation:
  - enabled: true
    $name: Animate cards
    $description: Slide in and fade out. When off, cards appear and disappear at once.
  - playful: true
    $name: Playful animations
    $description: Cards pop out of the corner like a bubble and shrink away, the other cards glide to their new place, pressed buttons bounce. When off, or when Windows animation effects are off, cards just slide in and fade out.
  - speed: 100
    $name: Animation speed (%)
    $description: 200 is twice as fast, 50 half as fast. From 25 to 400.
  - maxCards: 5
    $name: Most cards at once
    $description: When more notifications come, the oldest cards fade out (the notifications stay in the notification center). From 1 to 10.
  $name: Animation
- position:
  - monitor: cursor
    $name: Monitor
    $options:
    - cursor: The one with the mouse pointer
    - primary: The primary monitor
  - corner: shell
    $name: Corner
    $name:tr: Konum
    $options:
    - shell: Pebble Shell (default top right)
    - bottomRight: Bottom right
    - topRight: Top right
    - bottomLeft: Bottom left
    - topLeft: Top left
  $name: Position
- behavior:
  - showActions: true
    $name: Show buttons and reply boxes
    $description: When off, cards only show the text; use the notification center to reply.
  - copyCodes: false
    $name: Copy button for codes
    $description: A notification with a one-time code (for example an SMS from Phone Link) gets a button that copies the code, unless the app already has its own copy button.
  - copyInSystemLanguage: true
    $name: Copy button in the Windows language
    $description: The button says "Copy" in the language of Windows (the word Windows uses in its own menus). Turn off for English.
  - markdown: true
    $name: Format chat text
    $description: Shows **bold**, *italic*, __underline__, ~~strike~~ and `code` as chat apps (Discord, Slack, Teams) mean them, instead of the raw marks. Turn off if an app's text loses characters (e.g. file names like __init__.py).
  - highlightPriority: true
    $name: Highlight priority notifications
    $description: Colored outline for reminders, alarms and incoming calls.
  - unmuteAll: false
    $name: Unmute apps muted for good
    $description: The moon button's ∞ mutes an app until you change this switch (either way) and save.
  - priorityColor: "#F0A020"
    $name: Priority color
    $description: Hex color, for example #F0A020 (orange) or #E0102F (red).
  $name: Behavior
- sound:
  - mode: card
    $name: Notification sound
    $options:
    - card: When the card shows
    - windows: As Windows plays it (when its banner would show, can come after the card is gone)
    - off: No sound
    $description: Reminders, alarms and calls keep their looping sound from Windows either way.
  - file: ""
    $name: Sound file
    $description: Full path to a .wav file played instead of the Windows sound, e.g. C:\Users\Me\ding.wav. Empty uses the sound from the Windows sound scheme. Only with "When the card shows".
  $name: Sound
- appRules:
  - - app: ""
      $name: App name
      $description: As shown on the notification or in the notification center, e.g. "Discord" or "Mozilla Firefox". Not case-sensitive.
    - show: card
      $name: Notifications from this app
      $options:
      - card: Show a card
      - mute: Don't show (they still go to the notification center)
    - buttons: true
      $name: Show buttons
    - replyBox: true
      $name: Show the reply box
    - avatar: true
      $name: Show the avatar
  $name: Per-app rules
  $description: Settings for single apps; they override the ones above. Add one entry per app.
- monitors:
  - ""
  $name: Monitors
  $name:tr: Monitörler
  $description: Add one row per monitor from left to right. Enter 1,2,3 in the first row and 4,5,6 in the second to split workspaces between two monitors. The first assignment wins.
  $description:tr: Her monitör için soldan sağa bir satır ekleyin. İlk satıra 1,2,3 ve ikinci satıra 4,5,6 yazarsanız ilk üç alan solda, diğerleri sağda açılır. Aynı numara iki kez yazılırsa ilk kayıt kullanılır.
- shortcuts:
  - - combo: ""
      $name: Shortcut
      $name:tr: Kısayol
      $description: Win+Q, Win+1 or Win+Shift+1
      $description:tr: Win+Q, Win+1 veya Win+Shift+1
    - action: close
      $name: Action
      $name:tr: Görev
      $options:
      - close: Close window
      - focus-workspace: Switch to numbered workspace
      - move-to-workspace: Move window and follow to numbered workspace
      - send-to-workspace: Send window to numbered workspace
      - scratch-send: Send to scratchpad
      - scratch-toggle: Toggle scratchpad
      - scratch-restore: Restore from scratchpad
      - toggle-floating: Toggle floating
      - toggle-fullscreen: Toggle fullscreen
      - terminal: Open terminal
      - toggle-tiling: Toggle tiling
      - toggle-minimized: Minimize or restore
      - toggle-tiling-direction: Change split direction
      - cycle-focus: Cycle between tiled and floating windows
      - focus-left: Focus left
      - focus-right: Focus right
      - focus-up: Focus up
      - focus-down: Focus down
      - move-left: Move left
      - move-right: Move right
      - move-up: Move up
      - move-down: Move down
      - grow-width: Increase width
      - shrink-width: Decrease width
      - grow-height: Increase height
      - shrink-height: Decrease height
      - next-workspace: Next workspace
      - prev-workspace: Previous workspace
      - next-active-workspace: Next occupied workspace
      - prev-active-workspace: Previous occupied workspace
      - recent-workspace: Last workspace
      - move-workspace-left: Move workspace to left monitor
      - move-workspace-right: Move workspace to right monitor
      - move-workspace-up: Move workspace to monitor above
      - move-workspace-down: Move workspace to monitor below
      - next-layout: Next layout
      - layout-tiling: Tree
      - layout-columns: Columns
      - layout-rows: Rows
      - layout-grid: Grid
      - layout-master: Master and stack
      - layout-monocle: Monocle
      - layout-spiral: Spiral
      - toggle-pause: Pause or resume
      - redraw: Rearrange windows
      - exit: Release all windows
      $options:tr:
      - close: Pencereyi kapat
      - focus-workspace: Çalışma alanına git (tuştaki rakam)
      - move-to-workspace: Pencereyi taşı ve alana git (tuştaki rakam)
      - send-to-workspace: Pencereyi gönder ve burada kal (tuştaki rakam)
      - scratch-send: Scratchpad’e gönder
      - scratch-toggle: Scratchpad göster/gizle
      - scratch-restore: Scratchpad’den eski yerine döndür
      - toggle-floating: Floating aç/kapat
      - toggle-fullscreen: Tam ekran aç/kapat
      - terminal: Terminal aç
      - toggle-tiling: Tiling aç/kapat
      - toggle-minimized: Küçült / geri getir
      - toggle-tiling-direction: Bölme yönünü değiştir
      - cycle-focus: Tiling ve floating arasında geç
      - focus-left: Soldaki pencereye odaklan
      - focus-right: Sağdaki pencereye odaklan
      - focus-up: Üstteki pencereye odaklan
      - focus-down: Alttaki pencereye odaklan
      - move-left: Pencereyi sola taşı
      - move-right: Pencereyi sağa taşı
      - move-up: Pencereyi yukarı taşı
      - move-down: Pencereyi aşağı taşı
      - grow-width: Genişliği artır
      - shrink-width: Genişliği azalt
      - grow-height: Yüksekliği artır
      - shrink-height: Yüksekliği azalt
      - next-workspace: Sonraki çalışma alanı
      - prev-workspace: Önceki çalışma alanı
      - next-active-workspace: Sonraki dolu alan
      - prev-active-workspace: Önceki dolu alan
      - recent-workspace: Son kullanılan alan
      - move-workspace-left: Alanı soldaki monitöre taşı
      - move-workspace-right: Alanı sağdaki monitöre taşı
      - move-workspace-up: Alanı üstteki monitöre taşı
      - move-workspace-down: Alanı alttaki monitöre taşı
      - next-layout: Sonraki düzen
      - layout-tiling: Ağaç düzeni
      - layout-columns: Sütun düzeni
      - layout-rows: Satır düzeni
      - layout-grid: Izgara düzeni
      - layout-master: Ana pencere ve yığın
      - layout-monocle: Üst üste düzen
      - layout-spiral: Spiral düzen
      - toggle-pause: Duraklat / devam et
      - redraw: Yeniden diz
      - exit: Tüm pencereleri serbest bırak
  $name: Shortcuts
  $name:tr: Kısayollar
  $description: Choose an action for each shortcut. For example, use Win+Q to close a window, Win+1 to switch to workspace 1 or Win+Shift+1 to move a window there. Empty rows are ignored.
  $description:tr: Win+Q → Pencereyi kapat. Win+1 → 1. alana git. Win+Shift+1 → Pencereyi 1. alana taşı ve git. Her satır için görevi alttan seçin. Boş satırlar kısayol oluşturmaz.
- windowMode: tiling
  $name: Window mode
  $name:tr: Pencere modu
  $description: Tiling arranges windows automatically. Floating keeps their original position and size with workspace switching and animations.
  $description:tr: Tiling pencereleri dizer. Floating'de her pencere Windows'un açtığı yerde ve boyutta kalır; çalışma alanları ve kaydırma yine çalışır.
  $options:
  - tiling: Tiling
  - floating: Floating
- innerGap: 10
  $name: Gap between windows (px)
  $name:tr: İç boşluk (px)
- squareDropHint: false
  $name: Use square corners for the drop preview
  $name:tr: Önizlemede düz köşeler kullan
  $description: Turn off for rounded corners.
  $description:tr: Kapalıyken bırakma alanının köşeleri yuvarlaktır.
- dropRadius: 14
  $name: Drop preview corner radius (px)
  $name:tr: Önizleme köşe yarıçapı (px)
  $description: Choose 1–80. Adjusts to display scale.
  $description:tr: 1–80 arası bir değer seçin. Ekran ölçeğine göre ayarlanır.
- hideDropHint: false
  $name: Hide drop preview
  $name:tr: Bırakma önizlemesini tamamen kapat
  $description: Drag with Win and the left mouse button. Green swaps windows. Blue splits a tile or moves the window to an empty area. Edge splitting requires tree layout.
  $description:tr: Win + sol tıkla sürükleyin. Yeşil alan takas, mavi alan bölme veya boş alana taşıma anlamına gelir. Kenardan bölme ağaç düzeninde çalışır.
- frameHz: 0
  $name: Window animation frame rate (Hz)
  $name:tr: Kare hızı (Hz)
  $description: Use 0 for the monitor refresh rate or set a limit such as 60 or 120.
  $description:tr: 0 monitör hızını kullanır. Örneğin 60 veya 120 yazarak üst sınır belirleyin.
- disableOpenGrowth: false
  $name: Disable opening animation
  $name:tr: Açılışta büyümeyi kapat
- openScale: 35
  $name: Opening size (%)
  $name:tr: Açılış boyutu (%)
  $description: Start at the center of the target tile. Choose 10–95.
  $description:tr: Hedef bölmenin merkezinden başlar. 10–95 arasında seçin.
- openMs: 260
  $name: Opening duration (ms)
  $name:tr: Açılış (ms)
  $description: 20–2000 ms. Lower values are faster.
  $description:tr: 20–2000 ms. Küçük değer daha hızlıdır.
- openCurve: material
  $name: Open curve
  $options:
  - material: Material
  - quick: Quick settle
  - smooth: Smooth
  - easeIn: Ease in
  - easeOut: Ease out
  - easeInOut: Ease in and out
  - linear: Linear
- closeMs: 160
  $name: Closing duration (ms)
  $name:tr: Kapanış (ms)
  $description: 20–2000 ms. Lower values are faster.
  $description:tr: 20–2000 ms. Küçük değer daha hızlıdır.
- closeCurve: material
  $name: Close curve
  $options:
  - material: Material
  - quick: Quick settle
  - smooth: Smooth
  - easeIn: Ease in
  - easeOut: Ease out
  - easeInOut: Ease in and out
  - linear: Linear
- layoutMs: 240
  $name: Layout duration (ms)
  $name:tr: Yerleşim (ms)
  $description: 20–2000 ms. Lower values are faster.
  $description:tr: 20–2000 ms. Küçük değer daha hızlıdır.
- layoutCurve: material
  $name: Layout curve
  $options:
  - material: Material
  - quick: Quick settle
  - smooth: Smooth
  - easeIn: Ease in
  - easeOut: Ease out
  - easeInOut: Ease in and out
  - linear: Linear
- swapMs: 240
  $name: Swap duration (ms)
  $name:tr: Yer değiştirme (ms)
  $description: 20–2000 ms. Lower values are faster.
  $description:tr: 20–2000 ms. Küçük değer daha hızlıdır.
- swapCurve: material
  $name: Swap curve
  $options:
  - material: Material
  - quick: Quick settle
  - smooth: Smooth
  - easeIn: Ease in
  - easeOut: Ease out
  - easeInOut: Ease in and out
  - linear: Linear
- fullMs: 260
  $name: Fullscreen duration (ms)
  $name:tr: Tam ekran (ms)
  $description: 20–2000 ms. Lower values are faster.
  $description:tr: 20–2000 ms. Küçük değer daha hızlıdır.
- fullCurve: material
  $name: Fullscreen curve
  $options:
  - material: Material
  - quick: Quick settle
  - smooth: Smooth
  - easeIn: Ease in
  - easeOut: Ease out
  - easeInOut: Ease in and out
  - linear: Linear
- floatingMs: 230
  $name: Floating (ms)
  $description: 20–2000 ms. Lower values are faster.
  $description:tr: 20–2000 ms. Küçük değer daha hızlıdır.
- floatingCurve: material
  $name: Floating curve
  $options:
  - material: Material
  - quick: Quick settle
  - smooth: Smooth
  - easeIn: Ease in
  - easeOut: Ease out
  - easeInOut: Ease in and out
  - linear: Linear
- liftMs: 180
  $name: Drag reflow duration (ms)
  $name:tr: Sürüklerken boşluğu doldurma (ms)
  $description: 20–2000 ms. Lower values are faster.
  $description:tr: 20–2000 ms. Küçük değer daha hızlıdır.
- liftCurve: material
  $name: Drag reflow curve
  $options:
  - material: Material
  - quick: Quick settle
  - smooth: Smooth
  - easeIn: Ease in
  - easeOut: Ease out
  - easeInOut: Ease in and out
  - linear: Linear
- slideMs: 260
  $name: Workspace slide duration (ms)
  $name:tr: Çalışma alanı kayması (ms)
  $description: 20–2000 ms. Lower values are faster.
  $description:tr: 20–2000 ms. Küçük değer daha hızlıdır.
- slideCurve: material
  $name: Workspace slide curve
  $options:
  - material: Material
  - quick: Quick settle
  - smooth: Smooth
  - easeIn: Ease in
  - easeOut: Ease out
  - easeInOut: Ease in and out
  - linear: Linear
- fadeMs: 90
  $name: Workspace fade duration (ms)
  $name:tr: Çalışma alanı geçiş sonu (ms)
  $description: 20–2000 ms. Lower values are faster.
  $description:tr: 20–2000 ms. Küçük değer daha hızlıdır.
- fadeCurve: material
  $name: Workspace fade curve
  $options:
  - material: Material
  - quick: Quick settle
  - smooth: Smooth
  - easeIn: Ease in
  - easeOut: Ease out
  - easeInOut: Ease in and out
  - linear: Linear
- disableWindowAnimations: false
  $name: Disable window opening, closing and layout animations
  $name:tr: Pencere açılış, kapanış ve yerleşim animasyonlarını kapat
  $description: The closing effect briefly holds a screen capture of the visible window area in memory, including overlapping content.
  $description:tr: Kapanış efekti için pencerenin ekranda görünen kısmı, üstteki içerik dahil, kısa süre bellekte tutulur.
- disableWorkspaceSlides: false
  $name: Disable workspace animations
  $name:tr: Çalışma alanı geçiş animasyonunu kapat
  $description: GPU transitions keep screen captures of visible window areas, including overlapping content, in memory until the workspace is shown again.
  $description:tr: Geçişlerde GPU kullanılır. Pencere alanlarının ekranda görünen hâli, üstteki içerik dâhil, çalışma alanına dönene kadar bellekte tutulur.
- workspaceBadge: true
  $name: Show workspace badges on the taskbar
  $name:tr: Görev çubuğunda çalışma alanlarını göster
  $description: Fallback when the top bar is unavailable. The active workspace is circled.
  $description:tr: Aktif alanın numarası daire içinde gösterilir. Atanmamış boş alanlar ilk monitörde listelenir.
- badgeX1: 160
  $name: Monitor 1 • Left (px)
  $name:tr: Monitör 1 • Soldan (px)
- badgeY1: 5
  $name: Monitor 1 • Top (px)
  $name:tr: Monitör 1 • Üstten (px)
- badgeX2: 70
  $name: Monitor 2 • Left (px)
  $name:tr: Monitör 2 • Soldan (px)
- badgeY2: 5
  $name: Monitor 2 • Top (px)
  $name:tr: Monitör 2 • Üstten (px)
- fullscreenMode: autoHide
  $name: Fullscreen behavior
  $name:tr: Tam ekran davranışı
  $options:
  - autoHide: Temporarily hide the taskbar on this monitor
  - padded: Fill the workspace with padding
  $options:tr:
  - autoHide: Bu monitörün görev çubuğunu geçici olarak gizle
  - padded: Çalışma alanını dış boşluk bırakarak doldur
- outerGap: 10
  $name: Gap at screen edges (px)
  $name:tr: Dış boşluk (px)
- focusBorders: true
  $name: Highlight the focused window (Windows 11)
  $name:tr: Odak çerçevesi (Windows 11)
- activeBorderColor: "#8dbcff"
  $name: Focused window border color
  $name:tr: Odaktaki pencere çerçeve rengi
- inactiveBorders: false
  $name: Color inactive window borders
  $name:tr: Diğer pencerelerin çerçevesini de renklendir
- inactiveBorderColor: "#a1a1a1"
  $name: Inactive window border color
  $name:tr: Diğer pencereler çerçeve rengi
- focusFollowsCursor: false
  $name: Focus follows cursor
  $name:tr: Odak imleci takip etsin
- cursorFollowsFocus: false
  $name: Cursor follows focus
  $name:tr: İmleç odağı takip etsin
- workspaceBackAndForth: false
  $name: Workspace back-and-forth
  $description: Selecting the current workspace returns to the previous one.
  $description:tr: Açık olan workspace'e tekrar gitmek bir öncekine döndürür
- floatNonResizable: true
  $name: Center fixed-size windows and dialogs
  $name:tr: Sabit boyutlu pencereleri ve diyalogları ortada aç
  $description: Property sheets, file transfers, confirmations and tools open at their original size. Owned dialogs are centered on the parent window’s monitor.
  $description:tr: Özellikler, dosya aktarımı, onay kutuları ve ayrı araç pencereleri kendi boyutlarıyla floating açılır. Uygulamaya bağlı pencereler ana pencerenin monitöründe ortalanır.
- windowRules:
  - - command: ignore
      $name: Command
      $name:tr: Komut
      $description: ignore, set-floating --centered, set-tiling, set-fullscreen, move --workspace 3 ...
    - matchProcess: zebar
      $name: Process (without .exe)
      $name:tr: Process (.exe olmadan)
    - matchClass: ""
      $name: Window class
    - matchTitle: ""
      $name: Window title
  - - command: ignore
    - matchTitle: "*Picture-in-Picture*"
  - - command: ignore
    - matchTitle: "*Picture in picture*"
  - - command: ignore
    - matchProcess: PowerToys
    - matchClass: "HwndWrapper[PowerToys.PowerAccent*"
  - - command: ignore
    - matchProcess: PowerToys
    - matchTitle: "* - Peek"
  - - command: ignore
    - matchProcess: Lively
    - matchClass: "HwndWrapper*"
  - - command: set-floating --centered
    - matchClass: "#32770"
  $name: Window rules
*/
// ==/WindhawkModSettings==

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <windowsx.h>
#include <unknwn.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <shobjidl.h>
#include <propkey.h>
#include <shcore.h>
#include <shellscalingapi.h>
#include <d3d11.h>
#include <dxgi1_3.h>
#include <d2d1_3.h>
#include <dwrite_3.h>
#include <dcomp.h>
#include <wincodec.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <powrprof.h>
#include <highlevelmonitorconfigurationapi.h>
#include <physicalmonitorenumerationapi.h>
#include <wbemidl.h>
#include <wrl/client.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cwchar>
#include <ctime>
#include <set>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <thread>
#include <unordered_map>
#include <vector>

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Data.Json.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.Notifications.h>
#include <winrt/Windows.UI.Notifications.Management.h>
#include <winrt/Windows.ApplicationModel.h>
#include <winrt/Windows.Devices.Radios.h>
#include <winrt/Windows.Networking.Connectivity.h>
#include <winrt/Windows.Web.Http.h>

#ifdef WP_STANDALONE
#include <cstdio>
#define DIAG(...) (fwprintf(stderr, __VA_ARGS__), fflush(stderr))
#else
#define DIAG(...) ((void)0)
#endif

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

using Microsoft::WRL::ComPtr;

#if defined(WP_TEST) || defined(WP_STANDALONE)
// Offline renderer: the same drawing code, Windhawk calls answered with defaults.
static std::map<std::wstring, std::wstring> g_testSettings;
inline PCWSTR Wh_GetStringSetting(PCWSTR name, ...) {
    auto it = g_testSettings.find(name);
    return _wcsdup(it == g_testSettings.end() ? L"" : it->second.c_str());
}
inline void Wh_FreeStringSetting(PCWSTR s) { free((void*)s); }
inline int Wh_GetIntSetting(PCWSTR name, ...) {
    auto it = g_testSettings.find(name);
    if (it == g_testSettings.end()) return -12345;
    if (it->second == L"true") return 1;
    return _wtoi(it->second.c_str());
}
inline size_t Wh_GetStringValue(PCWSTR, PWSTR buf, size_t n) { if (n) buf[0] = 0; return 0; }
inline BOOL Wh_SetStringValue(PCWSTR, PCWSTR) { return TRUE; }
#endif

// Generated by FontPack from Material Symbols (Apache License 2.0, Google).
static const char kIconFont0[] =
    "AAEAAAAKAIAAAwAgT1MvMmFVZokAAACsAAAAYGNtYXB+IY5aAAABDAAAA5xnbHlmPMuEgwAABKgAAE1IaGVhZDFSg2UAAFHwAAAANmhoZWEH4weEAABSKAAA"
    "ACRobXR4pAA/eQAAUkwAAAHAbG9jYQAQUcgAAFQMAAABxG1heHAAkwFuAABV0AAAACBuYW1lS/2GBAAAVfAAAAMccG9zdAADAAEAAFkMAAAAIAAEA8ABkAAF"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABQoBAwECAgICAgAAAAEQAAAAAAAAAAAAAABHT09HAMAADf//BCD/oAAABCYAWwAAAAEAAAAAA8ADwAAAACAAKwAA"
    "AAEAAwABAAAADAAEA5AAAADgAIAABgBgACDgAuAZ4CngK+A04DfgQuBE4EXgR+BN4E7gT+BQ4LjhReFM4U3hT+FQ4VzhZuFs4ZLho+Gk4afhqOGp4azhreG4"
    "4bzhveH54o7jDOMQ4xLjE+MW4yLjLeOh46vjt+O45AjkCeQi5CXkKeUY5Rzlw+XE5cnlyuXO5c/l0OXU5djmPuZI5l/mlOaq5rHn9Of35/joNuhs6HHocuh3"
    "6I3ojuiV6J/oquis6LbouOjU6N/psOm66gvqNepf6y/rjuvM69Tr2evd7BrvW+9e7+/wRfBT8PvxS/T+96P30vfk//8AAAAg4ALgGeAp4CvgNOA34ELgROBF"
    "4EfgTeBO4E/gUOC44UXhTOFN4U/hUOFc4WbhbOGS4aPhpOGn4ajhqeGs4a3huOG84b3h+eKO4wzjEOMS4xPjFuMi4y3joeOr47fjuOQI5AnkIuQl5CnlGOUc"
    "5cPlxOXJ5crlzuXP5dDl1OXY5j7mSOZf5pTmquax5/Tn9+f46DbobOhx6HLod+iN6I7oleif6KrorOi26Ljo1Ojf6bDpuuoL6jXqX+sv647rzOvU69nr3ewa"
    "71vvXu/v8EXwU/D78Uv0/vej99L35P//AE8f/x/pH9of2R/RH88fxR/EH8Qfwx++H74fvh++H1ceyx7FHsUexB7EHrkesB6rHoYedh52HnQedB50HnIech5o"
    "HmUeZR4qHZYdGR0WHRUdFR0THQgc/hyLHIIcdxx3HCgcKBwQHA4cCxsdGxoadBp0GnAacBptGm0abRpqGmcaAhn5GeMZrxmaGZQYUhhQGFAYExfeF9oX2hfW"
    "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"
    "S4NhOQF4ZAsiCwsLcAYPCJ8RFxcRAAAAAAMAUAB4A3ADSAAfAC8APwAAZTUjIiY1ETQ2MyEyFhURFAYjIxUzMhYUBiMjIiY0NjMnITAwMREwMDEhMDAxETAw"
    "MTAwMREwMDExMDAxETAwMQGQ8CEvLyECgCEvLyHwKBEXFxHwERcXEcgCgP2AyFAvIQGQIS8vIf5wIS9QFyIXFyIXoAGQ/nABkP5wAAAAAAUAeAB4A0gDSAAq"
    "ADcARABRAF4AAGUjIiY1ETQ+AjMyHgIVERQGIyMiJjU1NDYzMzU0JiIGFRUzMhYVFRQGJyMVMDAxMzAwMTUwMCEVMDAxMzAwMTUjMDAhMDAxMTAwMSMwMDEx"
    "ITAwMTMxMDAxIzAwMQEYUCEvOWGDS0uDYTkvIVAhLy8hUKPqo1AhLy8hUFABkFBQ/nBQAeBQUHgvIQEYS4NhOTlhg0v+6CEvLyGgIS8odaOjdSgvIaAhL/Cg"
    "oKCgAAAOAFAAyANwAvgADwAfAC0APQBFAE0AVQBdAGUAbQB1AH0AhQCNAAB3IiY1ETQ2MyEyFhURFAYjJSEwMDERMDAxITAwMREwMDczMjY1NCYjIyIGFRQW"
    "BzAwMREwMDExMDAxETAwMRI2NCYiBhQWMjY0JiIGFBYyNjQmIgYUFjI2NCYiBhQWMjY0JiIGFBYENjQmIgYUFjI2NCYiBhQWMjY0JiIGFBYyNjQmIgYUFjI2"
    "NCYiBhQWoCEvLyECgCEvLyH9gAKA/YDI8BEXFxHwERcXt2EXFyIXF5oXFyIXF5oXFyIXF5oXFyIXF5oXFyIXF/5CFxciFxeaFxciFxeaFxciFxeaFxciFxea"
    "FxciFxfILyEBkCEvLyH+cCEvUAGQ/nAoFxERFxcRERcoAZD+cAEYFyIXFyIXFyIXFyIXFyIXFyIXFyIXFyIXFyIXFyIXeBciFxciFxciFxciFxciFxciFxci"
    "FxciFxciFxciFwAAAAEBAQFpAr8CbwASAABAJicnJjQ2MhcXNzYyFhQHBwYGAdgOBrgLFiILnJwLIhYLuAYOAWkFBrgLIhYLnJwLFiILuAYFAAAAAAEBAQFp"
    "Ar8CcAAQAABBBwYiJjQ3NzYyFxcWFAYiJwHgnAsiFgu4DCAMuAsWIgsCEJwLFiILuAwMuAsiFgsAAAAFAHgAeANIA0gADwATAGMAcwB3AABBNTQ2MzMyFhUV"
    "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"
    "EaARFxcRERd4ERcXEXgXIhcXjxEXFxEBQBEXFxGxFxciF3gRFxcReBf+DxEXFxEBQBEXFxF4FxGgERcXESgXIhcoERdQFyIXFyIXoBcRKBciFygRFxcRoBEX"
    "UBciFxciF6AXEaARFxcRKBciFygRF1AXIhcXIhcAAAsAKAAoA5gDmAAHAA8AGwAnADMAPwBNAFsAaQB3AH8AAEA2NCYiBhQWBiY0NjIWFAYlIiY0NjMzMhYU"
    "BiMhIiY0NjMzMhYUBiMAJjU1NDYyFhUVFAYCJjU1NDYyFhUVFAYBJyY2NzYyFxcWFAcGJgEnJjQ3NhYXFxYGBwYiAyY2Nzc2FhcWFAcHBiIBJjQ3NzYyFxYG"
    "BwcGJgA4BgISRkZkRkYhdXWmdXX+HREXFxFQERcXEQKAERcXEVARFxcR/l8XFyIXFyIXFyIXF/7xKwwBCwwiCyoLCwshAeIqCwsLIQwrDAELDCI1DAELKgsi"
    "DAwMKwwg/gUMDCsMIQsMAQsqCyIBHQFoRmRGRmRGUHWmdXWmdaAXIhcXIhcXIhcXIhcBQBcRUBEXFxFQERf9MBcRUBEXFxFQERcCfioLIgwMDCsMIAwMAf4c"
    "KwwhCwwBCyoLIgwMAfsLIQwrDAELDCILKgv+HAwiCyoLCwshDCsMAQE0AAMAeAB4A0gDSAAdAC8AQQAAZSImNTQ2NzYWFxYWBwYGFRQWMzI2NzYWFxYWBwYG"
    "JzI2NwYGIyImNTQ2NwYGFRQWEzAwMTAwMTAwMTAwMTAwMTAwAeCX0bSMDRQGBgEIERF+Wh89GAsXCQoLAg7PiViMIBQoFHutBgVOYaRqeNGXissRAgsJCRgL"
    "GjogWn4SEAcBBQUUDoq2UGFOBQatexQoFCCMWHSkAQ4AAAAJAKAAoAMgAyAABwAPABcAHwAnAC8ANwA/AEcAAHYmNDYyFhQGMiY0NjIWFAYyJjQ2MhYUBiQm"
    "NDYyFhQGMiY0NjIWFAYyJjQ2MhYUBiQmNDYyFhQGMiY0NjIWFAYyJjQ2MhYUBs8vL0IvL64vL0IvL64vL0IvL/3eLy9CLy+uLy9CLy+uLy9CLy/93i8vQi8v"
    "ri8vQi8vri8vQi8voC9CLy9CLy9CLy9CLy9CLy9CL/AvQi8vQi8vQi8vQi8vQi8vQi/wL0IvL0IvL0IvL0IvL0IvL0IvAAABALEAsAMgAw8AGwAAQRcWBgcG"
    "BicBJiY0NjcBNjIXFhQHByEyFhQGIwE5xAwBDAwgDP74BgUFBgEICyEMDAzDAb8RFxcRAbjEDCAMCwEMAQgGDhAOBgEICwsMIQzDFyIXAAAABABQAFADcANw"
    "ABsALwA7AEcAAEEXFjI2NCcnNzY0JiIHBycmIgYUFxcHBhQWMjcXIi4CNTQ+AjMyHgIVFA4CJzI2NTQmIyIGFRQWEzAwMTAwMTAwMTAwAeB0CyIWC3R0CxYi"
    "C3R0CyIWC3R0CxYiC3RTkmw/P2ySU1OSbD8/bJJThrq6hoa6uoYBqHQLFiILdHQLIhYLdHQLFiILdHQLIhYL5D9sklNTkmw/P2ySU1OSbD9QuoaGurqGhroB"
    "QAAAAQCqAQADFQLBABAAAEEBNjIWFAcBBiInJyY2NjIXAX4BUwwgGAz+kQwgDKwMARghDAFiAVMMGCEM/pAMDKwMIRgMAAABAQEBagK/AnAAEgAAQQcGIiY0"
    "Nzc2NjIWFxcWFAYiJwHgnAsiFgu4Bg4QDga4CxYiCwIRnAsWIgu4BgUFBrgLIhYLAAEBAQFqAr8CcAASAABAJicnJjQ2MhcXNzYyFhQHBwYGAdgOBrgLFiIL"
    "nJwLIhYLuAYOAWoFBrgLIhYLnJwLFiILuAYFAAAAAAQAeAB4A0gDSAAQACEAMgBDAAB3MzIWFAYjIyImNTU0NjIWFQU1NDYyFhUVFAYjIyImNDYzARUUBiIm"
    "NTU0NjMzMhYUBiMhIyImNDYzMzIWFRUUBiImNchQERcXEXgRFxciFwIwFyIXFxF4ERcXEf4gFyIXFxF4ERcXEQHgUBEXFxF4ERcXIhfIFyIXFxF4ERcXEVBQ"
    "ERcXEXgRFxciFwIwUBEXFxF4ERcXIhcXIhcXEXgRFxcRAAADAZAAoAIwAyAACwAXACMAAGUiJjU0NjMyFhUUBiciJjU0NjMyFhUUBiciJjU0NjMyFhUUBgHg"
    "IS8vISEvLyEhLy8hIS8vISEvLyEhLy+gLyEhLy8hIS/wLyEhLy8hIS/wLyEhLy8hIS8AAAABALAAoAMPAw8AGwAAQQcGJicmJjcBNjYyFhcBFhQHBiInJxEU"
    "BiImNQG4xAwgDAsBDAEIBg4QDgYBCAsLDCEMwxciFwKHxAwBDAwgDAEIBgUFBv74CyEMDAzD/kERFxcRAAAAAwAYAHgDqAMgAAcAHgA0AABkJjQ2MhYUBhIW"
    "FxYWBwYGJyYmIyIGBwYmJyY0Nz4CFhcWFgcGBicmJiIGBwYmJyY2NzY2AbY6OlQ6OiGHNxQBEhEyFCZcMzNcJhQyEREUN4fI3VgUAhIRMhRIs8izSBQyERIC"
    "FFjdeDpUOjpUOgG4MCoPMRIRAQ4aHh4aDgIREjEPKi/wUksRMhIRARA7QUE7EAEREjIRS1IAAAQAGABIA6gDPwAnADEAQQBYAABlAQYGBwYGJyY2NzY2NycG"
    "BgcGIicmNjc2NjcnJjQ3NjIXARYUBwYGJCY1NDYyFhUUBhMGJicmJicnJjYXFhYXFhY3BgYnJiYjIgYHBiYmNjc2NjMyFhcWFgL6/qQfORkVMxESAxQXMxta"
    "GjEXFDMREgIUFi4aOAsLCyILAqcMDAwh/rA6OlQ6OucQKxAFCgVgDRAULVEjEgWVETIUSLNkFScUGSgIHhkYMRl93VgUAlQBXgcYEQ4BEhIzDxEcDFoOHxIQ"
    "EhIyEBIhDjgLIgsLC/1ZDCEMCwEwOykqOjoqKTsBExABEAUKBWANHAULKBsOLZQSARA7QQMDBB0yKAQEA1NJETIAAAAABQBTAEQDfAN4ABsANwA/AFsAYwAA"
    "QScmJjQ2PwI2NjIWHwIWFhQGDwIGBiImJwEnJiY0Nj8CNjYyFh8CFhYUBg8CBgYiJic/AicnBwcXAScmJjQ2PwI2NjIWHwIWFhQGDwIGBiImJwE5BgLCRgYF"
    "BQZGIAMKCgoDIEYGBgYGRiADCgoKA/4ioAkICAmgSQQPEA8ESaAJCAgJoEkEDxAPBBsoVlYoKFZWAYZGBgYGBkYgAwoKCgMgRgYGBgZGIAMKCgoD/oICwiAD"
    "CgoKAyBGBgYGBkYgAwoKCgMgRgYFBQb/AEkEDxAPBEmgCQgICaBJBA8QDwRJoAkICAmGVigoVlYoKP7eIAMKCgoDIEYGBgYGRiADCgoKAyBGBgYGBgGQAAAA"
    "AAEAUABQA3ADSAAwAABTEzY2MzMyFhcTEzY2MzMyFhcXMzIWFAYjIyImJycDBgYjIyImJwMDBgYjIyImNDYz0GoDFQ4RDhUDc0cDFQ4TDhQDQVgRFxcRdw4V"
    "BChLAxUOEQ4WA3FRAxYOeBEXFxEBQAHqDhARDv3jAS4NERAN+xciFxAOnv7CDhARDgIT/o0OERciFwADAPAALgLQA0gAKQAvADUAAEERFxYWFRUUBiMjFRQG"
    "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"
    "ACcAMQA5AEkAAHciJjURNDYzMzU0NjIWFRUzMhYVERQGIyUhMDAxETAwMSEwMDERMDAkNjU0JiIGFRQWAzM1NCYiBhUDMDAxETAwMTEwMDERMDAx8CEvLyEo"
    "daZ1KCEvLyH+IAHg/iABES8vQi8vV/BGZEZ4UC8hAZAhL1BTdXVTUC8h/nAhL1ABkP5weC8hIS8vISEvAWhQMkZGMv3QAZD+cAAABQBQAFADcANwAAsAFgAq"
    "ADYAQgAAQDY1NTQmIgYVFRQWEjY1NCYjIgYVFBYTIi4CNTQ+AjMyHgIVFA4CJzI2NTQmIyIGFRQWEzAwMTAwMTAwMTAwAfEXFyIXFyIXFxERFxcRU5JsPz9s"
    "klNTkmw/P2ySU4a6uoaGurqGARgXEaARFxcRoBEXAUAXEREXFxERF/34P2ySU1OSbD8/bJJTU5JsP1C6hoa6uoaGugFAAAACAHgAeANIA0gAIwA7AAB3IiY1"
    "ETQ2MzMyFhQGIyMwMDERMDAxITAwMTU0NjIWFRUUBiMRAQYiJjQ3ASMiJjQ2MzMyFhUVFAYiJjXIIS8vIfARFxcR8AIwFyIXLyH+qAsiFgsBWGgRFxcRyBEX"
    "FyIXeC8hAjAhLxciF/3Q8BEXFxHwIS8CSP6oCxYiCwFYFyIXFxHIERcXEQAAAAAEAGEAYQNfA18AGQA1AE8AawAAZTU0NjIWFRU3NjIWFAcHBgYiJicnJjY2"
    "MhcnFxYUBwYiJycmJjQ2Nzc2MhcWFAcHMzIWFAYjISMiJjQ2MzMnJjQ2MhcXFhYUBgcHBiYmNDcDBwYiJyY0Nzc2NjIWFxcWFAcGIicnFRQGIiY1AbgXIhcr"
    "DCIYDHEGDhAOBnIMARghDKEsDAwMIgxxBgUFBnEMIQwMDCx+ERcXEQFufhEXFxF9LAwYIgxxBgUFBnIMIBgM8i0MIAwMDHEGDhAOBnIMDAwhDC0XIhfqfhEX"
    "FxF9LAwYIgxxBgUFBnIMIRgMoSsMIgwMDHEGDhAOBnEMDAwhDCwXIhcXIhcrDCIYDHEGDhAOBnIMARghDAFKLQwMDCEMcgYFBQZyDCAMDAwsfhEXFxEAAAAF"
    "AFAAoANwAyAADwAfAC8APwBDAAB3IiY1ETQ2MyEyFhURFAYjJSEwMDERMDAxITAwMREwMDEwMDERMDAxMTAwMREwMDElMzI2NTU0JiMjIgYVFRQWNzUzFaAh"
    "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"
    "NTQ2MzMyFhQGIyEjIiY0NjMzMhYVFRQGIiY1ESMiJjQ2MzM1NDYyFhUVMzIWFAYjIxUUBiImNQEYUBEXFxF4ERcXIhcXIhcXEXgRFxcRAUBQERcXEXgRFxci"
    "F1ARFxcRUBciF1ARFxcRUBciFwEYFyIXFxF4ERcXEQFAUBEXFxF4ERcXIhcXIhcXEXgRFxcR/nAXIhdQERcXEVAXIhdQERcXEQAABAB4AHgDSANIAA8AGQAj"
    "AC0AAHciJjURNDYzITIWFREUBiMlESMwMDERMDAxMyEwMDERMDAxIQMjMDAxMTAwMTPIIS8vIQIwIS8vIf5IeMgBaP6YUHh4eC8hAjAhLy8h/dAhL1ACMP3Q"
    "AjD90AAAAAEAAAAC/S8AAAAAXw889QACA8AAAAAA5z0ZWwAAAADnPSi4//T/pQPMA8IAAAAGAAIAAQAAAAAAAQAABCD/oAAAA8D/9P/0A8wDwAAAAAAAAAAA"
    "AAAAAAAAAHADwADIA8AARQPAAFADwADJA8AASQPAAMgDwAFAA8AAeAPAANwDwADcA8AA8APAAMgDwAEYA8AASQPAAHgDwAB4A8AAyAPAANkDwAB4A8AAeAPA"
    "AHgDwABQA8AAsQPAAFADwABQA8ABGAPAARgDwADZA8AAjAPAAEkDwAA8A8AAPAPAAHgDwAB4A8AAeAPAAFADwAB4A8AAUAPAAHgDwABQA8ABAQPAAQEDwAB4"
    "A8AAyAPAAPADwAA8A8AAUAPAAHgDwAFRA8ABUQPAAFADwAB4A8AAeAPAACgDwAB4A8AAoAPAALEDwABQA8AAqgPAAQEDwAEBA8AAeAPAAZADwACwA8AAGAPA"
    "ABgDwABTA8AAUAPAAPADwABhA8AAoAPAAFADwACgA8AAUAPAAFADwAB4A8AAoAPAADoDwACgA8AAUAPAAHgDwABhA8AAUAPAAFADwAB4A8AAXwPAAGEDwAB4"
    "A8AAeAPAAHgDwAC9A8AAeAPAAHgDwAB4A8AAUAPAAHgDwAEYA8ABGAPAARgDwACgA8AAUAPAAKADwACgA8AAUAPAAKADwAEYA8AAeAPAAKADwABQA8AAyAPA"
    "AHgDwAAAAAAAAAAAAFAAAADkAAABjAAAAkAAAANIAAAD2AAABDQAAATAAAAFPAAABbQAAAYcAAAGmAAABvAAAAgkAAAI6AAACVgAAAmsAAAKFAAACrQAAAtI"
    "AAALzAAADGAAAAzYAAANoAAADkQAAA7sAAAPOAAAD9gAABCoAAARUAAAElwAABNgAAAUFAAAFSAAABY8AAAWzAAAF5AAABggAAAY5AAAGlQAABqcAAAa3AAA"
    "G/gAABysAAAc+AAAHfwAAB78AAAfnAAAH+AAACAkAAAgxAAAIXgAACJ8AAAj8AAAJJwAACV0AAAl2AAAJpgAACbcAAAnIAAAJ2gAACggAAAojAAAKPAAACmc"
    "AAAquAAAK9wAACxwAAAtAAAALcAAAC5IAAAvQAAAMBgAADB4AAAxIAAAMiAAADLgAAAzjAAANDwAADTsAAA1iAAANsAAADdcAAA38AAAOFgAADoAAAA6rAAA"
    "O1gAADxQAAA86AAAPVgAAD4oAAA/lAAAQHgAAEEgAABCWAAAQrQAAEMQAABDbAAAREAAAETYAABFgAAARiwAAEfcAABIoAAASSAAAEogAABK2AAATAgAAEzY"
    "AABNSAAATUgAAQAAAHABbQAiAAAAAAABAAAAAAAAAAAAAAAAAAAAAAAAABQA9gADAAEECQAAAGABxgADAAEECQABADABlgADAAEECQACAA4BiAADAAEECQAD"
    "AFIBNgADAAEECQAEAEAA9gADAAEECQAFABoA3AADAAEECQAGADwAoAADAAEECQAIAAwAlAADAAEECQEAAAgAjAADAAEECQEBAAoAggADAAEECQECABgAagAD"
    "AAEECQEDAAwAXgADAAEECQEEAAgAVgADAAEECQEFABQAQgADAAEECQEGAAoAOAADAAEECQEHAAwALAADAAEECQEIABAAHAADAAEECQEJAAgAFAADAAEECQEK"
    "AAwACAADAAEECQELAAgAAAAyADQAcAB0AE4AbwByAG0AYQBsAEIAbwBsAGQAUwBlAG0AaQBCAG8AbABkAE0AZQBkAGkAdQBtAEwAaQBnAGgAdABFAHgAdABy"
    "AGEATABpAGcAaAB0AFQAaABpAG4AVwBlAGkAZwBoAHQATwBwAHQAaQBjAGEAbAAgAFMAaQB6AGUARwByAGEAZABlAEYAaQBsAGwARwBvAG8AZwBsAGUATQBh"
    "AHQAZQByAGkAYQBsAFMAeQBtAGIAbwBsAHMAUgBvAHUAbgBkAGUAZAAtAFIAZQBnAHUAbABhAHIAVgBlAHIAcwBpAG8AbgAgADIALgA5ADgAOQBNAGEAdABl"
    "AHIAaQBhAGwAIABTAHkAbQBiAG8AbABzACAAUgBvAHUAbgBkAGUAZAAgAFIAZQBnAHUAbABhAHIAMgAuADkAOAA5ADsARwBPAE8ARwA7AE0AYQB0AGUAcgBp"
    "AGEAbABTAHkAbQBiAG8AbABzAFIAbwB1AG4AZABlAGQALQBSAGUAZwB1AGwAYQByAFIAZQBnAHUAbABhAHIATQBhAHQAZQByAGkAYQBsACAAUwB5AG0AYgBv"
    "AGwAcwAgAFIAbwB1AG4AZABlAGQAQwBvAHAAeQByAGkAZwBoAHQAIAAyADAAMgA2ACAARwBvAG8AZwBsAGUAIABMAEwAQwAuACAAIABBAGwAbAAgAFIAaQBn"
    "AGgAdABzACAAUgBlAHMAZQByAHYAZQBkAC4AAwAAAAAAAAAAAAAAAAABAAAAAAAAAAAAAAAAAAAAAA=="
    ;
static const char kIconFont1[] =
    "AAEAAAAKAIAAAwAgT1MvMmFVZokAAACsAAAAYGNtYXB+IY5aAAABDAAAA5xnbHlmOjMDIgAABKgAAFCIaGVhZDFSg2UAAFUwAAAANmhoZWEH4weEAABVaAAA"
    "ACRobXR4pAA/oQAAVYwAAAHAbG9jYQAQ/awAAFdMAAABxG1heHAAkwFuAABZEAAAACBuYW1lVbWSvQAAWTAAAANocG9zdAADAAEAAFyYAAAAIAAEA8ABkAAF"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABQoBAwECAgICAgAAAAEQAAAAAAAAAAAAAABHT09HAMAADf//BCD/oAAABCYAWwAAAAEAAAAAA8ADwAAAACAAKwAA"
    "AAEAAwABAAAADAAEA5AAAADgAIAABgBgACDgAuAZ4CngK+A04DfgQuBE4EXgR+BN4E7gT+BQ4LjhReFM4U3hT+FQ4VzhZuFs4ZLho+Gk4afhqOGp4azhreG4"
    "4bzhveH54o7jDOMQ4xLjE+MW4yLjLeOh46vjt+O45AjkCeQi5CXkKeUY5Rzlw+XE5cnlyuXO5c/l0OXU5djmPuZI5l/mlOaq5rHn9Of35/joNuhs6HHocuh3"
    "6I3ojuiV6J/oquis6LbouOjU6N/psOm66gvqNepf6y/rjuvM69Tr2evd7BrvW+9e7+/wRfBT8PvxS/T+96P30vfk//8AAAAg4ALgGeAp4CvgNOA34ELgROBF"
    "4EfgTeBO4E/gUOC44UXhTOFN4U/hUOFc4WbhbOGS4aPhpOGn4ajhqeGs4a3huOG84b3h+eKO4wzjEOMS4xPjFuMi4y3joeOr47fjuOQI5AnkIuQl5CnlGOUc"
    "5cPlxOXJ5crlzuXP5dDl1OXY5j7mSOZf5pTmquax5/Tn9+f46DbobOhx6HLod+iN6I7oleif6KrorOi26Ljo1Ojf6bDpuuoL6jXqX+sv647rzOvU69nr3ewa"
    "71vvXu/v8EXwU/D78Uv0/vej99L35P//AE8f/x/pH9of2R/RH88fxR/EH8Qfwx++H74fvh++H1ceyx7FHsUexB7EHrkesB6rHoYedh52HnQedB50HnIech5o"
    "HmUeZR4qHZYdGR0WHRUdFR0THQgc/hyLHIIcdxx3HCgcKBwQHA4cCxsdGxoadBp0GnAacBptGm0abRpqGmcaAhn5GeMZrxmaGZQYUhhQGFAYExfeF9oX2hfW"
    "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"
    "Sv4USkwAAAAABQCMAGADNANgAAcADwA7AD4AQQAAUiY0NjIWFAYgJjQ2MhYUBgE1BwYiJyY0NzcnJjQ3NjIXFzU0NjMyFhcXFhYUBgcHFxYWFAYHBwYGIyIm"
    "EzcnETcnryMjMiMjAf4jIzIjI/6nnAsiCwsLxMQLCwsiC5wYEAgOBqwGBQUGkJAGBQUGrAYOCBAYUExMTEwBpCMyIyMyIyMyIyMyI/7l95wLCwsiC8TECyIL"
    "Cwuc9xIXBgasBg4QDgaQkAYOEA4GrAYGFwHJTEr+FEpMAAAAAAMASQBJAz8DYAAeACEANAAAQQcGIicmNDc3ASY0NzYyFwEWFAcGIicnBwYGIyImNTc3Jzcn"
    "NycVJzU0NjMyFhcXFhYUBgcBuJwLIgsLC6j+yAsLCyILAqgLCwsiC4x0Bg4IEBhQLi4sOFhMUBgQCA4GrAYFBQYBgJwLCwsiC6gBOAsiCwsL/VgLIgsLC4x0"
    "BgYXEmEuLrY4WEquUL8SFwYGrAYOEA4GAAQAPAA8A4QDhAAvADcAXwCHAABlIyImNTUnJiY0Njc3NTQ2MzM3NjYyFhcXMzIWFRUXFhYUBgcHFRQGIyMHBgYi"
    "Jic2NjQmIgYUFgcXMDAxNzMwMDE1NzAwMSc1MDAxIycwMDEHIzAwMRUHMDAxFxUwMDEXJyMwMDE1JzAwMTc1MDAxMzcwMDEXMzAwMRUXMDAxBxUwMDEjBzAw"
    "AVpqIS9NCwwMC00vIWpODB0eHQxOaiEvTQsMDAtNLyFqTgwdHh0Mi3V1pnV1EWRkjGRkjGRkjGRk8GSMZGSMZGSMZGSMZKAvIWpODB0eHQxOaiEvTQsMDAtN"
    "LyFqTgwdHh0MTmohL00LDAwLxXWmdXWmdShkZIxkZIxkZIxkZIxkZIxkZIxkZIxkZIxkAAAAAAUAPAA8A4QDhAAvADcAPwBnAG8AAGUjIiY1NScmJjQ2Nzc1"
    "NDYzMzc2NjIWFxczMhYVFRcWFhQGBwcVFAYjIwcGBiImJzY2NCYiBhQWNiY0NjIWFAYHFzAwMTczMDAxNTcwMDEnNTAwMSMnMDAxByMwMDEVBzAwMRcVMDAx"
    "JDY0JiIGFBYBWmohL00LDAwLTS8hak4MHR4dDE5qIS9NCwwMC00vIWpODB0eHQyLdXWmdXUhRkZkRkaWZGSMZGSMZGSMZGQBIkZGZEZGoC8hak4MHR4dDE5q"
    "IS9NCwwMC00vIWpODB0eHQxOaiEvTQsMDAvFdaZ1daZ1UEZkRkZkRnhkZIxkZIxkZIxkZIx4RmRGRmRGAAUAeABQA0gDcAALABcAIwAvADsAAEERNDYyFhUR"
    "FAYiJhcRNDYyFhURFAYiJgE1NDYyFhUVFAYiJgURNDYyFhURFAYiJjc1NDYyFhUVFAYiJgEYFyIXFyIXoBciFxciF/7AFyIXFyIXAeAXIhcXIhegFyIXFyIX"
    "ARgBkBEXFxH+cBEXF48C0BEXFxH9MBEXFwFRUBEXFxFQERcXjwGQERcXEf5wERcXsVARFxcRUBEXFwAAAAYAeAB4A0gDSAATACcAOABMAGAAaAAAdyImNTU0"
    "NjIWFRUwMDEzMhYUBiMhIyImNDYzMzAwMTU0NjIWFRUUBiU3NjIXFxYGIyEiJjc3NjIXATQ2MzMyFhQGIyMwMDEVFAYiJjUlFRQGIiY1NTAwMSMiJjQ2MzMy"
    "FgYmNDYyFhQGyCEvFyIXyBEXFxEBaMgRFxcRyBciFy/+qWgGFAZuCAwM/nAMDAhQBhQG/wAvIcgRFxcRyBciFwLQFyIXyBEXFxHIIS/2IiI0IiJ4LyHIERcX"
    "EcgXIhcXIhfIERcXEcghL8iLCAiTChYWCmsICAFVIS8XIhfIERcXEcjIERcXEcgXIhcv6SI0IiI0IgAMAHgAeANrA2sAFwAnADcARwBLAE8AUwBXAFsAXwBj"
    "AGcAAEEnJiY0Njc3NjYyFhcXFhYUBgcHBgYiJiU1NDYzMzIWFRUUBiMjIiYBNTQ2MzMyFhUVFAYjIyImJTU0NjMzMhYVFRQGIyMiJhMzNSMFNycHEzM1IwUz"
    "NSM1NTMVBSc3FwE1MxUzNTMVAn6qBgUFBqoGDhAOBqoGBQUGqgYOEA799BcR8BEXFxHwERcBkBcR8BEXFxHwERf+cBcR8BEXFxHwERdQoKAB03FxcS6goP5w"
    "oKCgATNxcXH9vKDwoAHUqgYOEA4GqgYFBQaqBg4QDgaqBgUFYvARFxcR8BEXF/6B8BEXFxHwERcXEfARFxcR8BEXFwHJoNBxcXH+L6CgoPCgoDBxcXH+L6Cg"
    "oKAAAwBQAFADZwNmABYAJQA0AABlIi4CNTQ2NzYWBwYWFxYWNzYWBwYGJzI2NyYmJyYmJwYGFRQWMyImNTQ2NxYWFxYWFwYGAeRUk21AkHkWJgEDPDw8mlUa"
    "GQgsz4BYlitWmj09SAdNV72Hh71XTQdIPT2aViuWUEBtk1SA0CoIGxdVmjw8PAMBJRd4kVBYTQhHPT2aViuXWIe9vYdYlytWmj09RwhNWAAAAgB4AHgDSANI"
    "ADIARAAAZSImJyY2NzYWFxYWMzI2NTQmIyIGBzMyFhQGIyMiJjU1NDYyFhUVNjYzMh4CFRQOAgMXFhQHBiInJyYmNTU0NjIWFQHgfsIdBBQREBoFGJZfdaOj"
    "dUV4KUYRFxcRoBEXFyIXM5NSS4NhOTlhgyNkCwsLIgtwBgYXIhd4mXcPGQICEBBacqN1daNAOBciFxcRoBEXFxE2QEY5YYNLS4NhOQF4ZAsiCwsLcAYPCJ8R"
    "FxcRAAAAAAMAUAB4A3ADSAAfAC8APwAAZTUjIiY1ETQ2MyEyFhURFAYjIxUzMhYUBiMjIiY0NjMnITAwMREwMDEhMDAxETAwMTAwMREwMDEhMDAxETAwMQGQ"
    "8CEvLyECgCEvLyHwKBEXFxHwERcXEcgCgP2AAoDIUC8hAZAhLy8h/nAhL1AXIhcXIhegAZD+cAGQ/nAAAAUAeAB4A0gDSAAqADcARABRAF4AAGUjIiY1ETQ+"
    "AjMyHgIVERQGIyMiJjU1NDYzMzU0JiIGFRUzMhYVFRQGJyMVMDAxMzAwMTUwMCEVMDAxMzAwMTUjMDAhMDAxFTAwMSMwMDE1ITAwMTMVMDAxIzAwMQEYUCEv"
    "OWGDS0uDYTkvIVAhLy8hUKPqo1AhLy8hUFABkFBQ/nBQAeBQUHgvIQEYS4NhOTlhg0v+6CEvLyGgIS8odaOjdSgvIaAhL/CgoKCgoKCgAAAADgBQAMgDcAL4"
    "AA8AHwAtAD0ARQBNAFUAXQBlAG0AdQB9AIUAjQAAdyImNRE0NjMhMhYVERQGIyUhMDAxETAwMSEwMDERMDA3MzI2NTQmIyMiBhUUFgcwMDERMDAxITAwMREw"
    "MDEANjQmIgYUFjI2NCYiBhQWMjY0JiIGFBYyNjQmIgYUFjI2NCYiBhQWBDY0JiIGFBYyNjQmIgYUFjI2NCYiBhQWMjY0JiIGFBYyNjQmIgYUFqAhLy8hAoAh"
    "Ly8h/YACgP2AyPARFxcR8BEXF7cCgP3hFxciFxeaFxciFxeaFxciFxeaFxciFxeaFxciFxf+QhcXIhcXmhcXIhcXmhcXIhcXmhcXIhcXmhcXIhcXyC8hAZAh"
    "Ly8h/nAhL1ABkP5wKBcRERcXEREXKAGQ/nABGBciFxciFxciFxciFxciFxciFxciFxciFxciFxciF3gXIhcXIhcXIhcXIhcXIhcXIhcXIhcXIhcXIhcXIhcA"
    "AAAAAQEBAWkCvwJvABIAAEAmJycmNDYyFxc3NjIWFAcHBgYB2A4GuAsWIgucnAsiFgu4Bg4BaQUGuAsiFgucnAsWIgu4BgUAAAAAAQEBAWkCvwJwABAAAEEH"
    "BiImNDc3NjIXFxYUBiInAeCcCyIWC7gMIAy4CxYiCwIQnAsWIgu4DAy4CyIWCwAAAAUAeAB4A0gDSAAPABMAYwBzAHcAAEE1NDYzMzIWFRUUBiMjIiY3MzUj"
    "AzUjIiY1NSMiJjQ2MzM1IyImNDYzMzU0NjMzNTQ2MhYVFTM1NDYyFhUVMzIWFRUzMhYUBiMjFTMyFhQGIyMVFAYjIxUUBiImNTUjFRQGIiYlMDAxETAwMSEw"
    "MDERMDAxNzUzFQFoFxGgERcXEaARF1BQUFBQIS8oERcXESgoERcXESgvIVAXIhdQFyIXUCEvKBEXFxEoKBEXFxEoLyFQFyIXUBciFwFA/nCgUAGQoBEXFxGg"
    "ERcXOVD+mCgvIVAXIhdQFyIXUCEvKBEXFxEoKBEXFxEoLyFQFyIXUBciF1AhLygRFxcRKCgRFxeJAZD+cKBQUAAAAAYAyABQAvgDcAAPAB8AJwAvADcARwAA"
    "ZSEiJjURNDYzITIWFREUBicwMDERMDAxITAwMREwMDESNjQmIgYUFhI2NCYiBhQWNiY0NjIWFAYDITAwMREwMDEhMDAxETAwAqj+cCEvLyEBkCEvLyH+cOkv"
    "L0IvL2NeXoReXiEvL0IvL+kBkP5wUC8hAoAhLy8h/YAhL1ACgP2AAbgvQi8vQi/+cF6EXl6EXlAvQi8vQi8CCP2AAoAAAAABAPAAeALQA0gAFwAAZCY0NjMy"
    "FhcRNDYzMzIWFRUUBiMjERQGAU5eXkIXJxIXEaARFxcReF54XoReCwsBfhEXFxFQERf+cEJeAAAABAA8ADwDhAOEAC8AVwBdAIUAAGUjIiY1NScmJjQ2Nzc1"
    "NDYzMzc2NjIWFxczMhYVFRcWFhQGBwcVFAYjIwcGBiImJycXMDAxNzMwMDE1NzAwMSc1MDAxIycwMDEHIzAwMRUHMDAxFxUwMDE3MjY0JiMRJyMwMDE1JzAw"
    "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"
    "BhUUFjMyNjc2FhcWFgcGBicyNjcGBiMiJjU0NjcGBhUUFjMiJjU0NjcGBhUUFjMyNjcGBgHgl9G0jA0UBgYBCBERflofPRgLFwkKCwIOz4lYjCAUKBR7rQYF"
    "TmGkdHSkYU4FBq17FCgUIIx40ZeKyxECCwkJGAsaOiBafhIQBwEFBRQOirZQYU4FBq17FCgUIIxYdKSkdFiMIBQoFHutBgVOYQAACQCgAKADIAMgAAcADwAX"
    "AB8AJwAvADcAPwBHAAB2JjQ2MhYUBjImNDYyFhQGMiY0NjIWFAYkJjQ2MhYUBjImNDYyFhQGMiY0NjIWFAYkJjQ2MhYUBjImNDYyFhQGMiY0NjIWFAbPLy9C"
    "Ly+uLy9CLy+uLy9CLy/93i8vQi8vri8vQi8vri8vQi8v/d4vL0IvL64vL0IvL64vL0IvL6AvQi8vQi8vQi8vQi8vQi8vQi/wL0IvL0IvL0IvL0IvL0IvL0Iv"
    "8C9CLy9CLy9CLy9CLy9CLy9CLwAAAQCxALADIAMPABsAAEEXFgYHBgYnASYmNDY3ATYyFxYUBwchMhYUBiMBOcQMAQwMIAz++AYFBQYBCAshDAwMwwG/ERcX"
    "EQG4xAwgDAsBDAEIBg4QDgYBCAsLDCEMwxciFwAAAAQAUABQA3ADcAAbAC8AOwBHAABBFxYyNjQnJzc2NCYiBwcnJiIGFBcXBwYUFjI3FyIuAjU0PgIzMh4C"
    "FRQOAicyNjU0JiMiBhUUFjMiJjU0NjMyFhUUBgHgdAsiFgt0dAsWIgt0dAsiFgt0dAsWIgt0U5JsPz9sklNTkmw/P2ySU4a6uoaGurqGhrq6hoa6ugGodAsW"
    "Igt0dAsiFgt0dAsWIgt0dAsiFgvkP2ySU1OSbD8/bJJTU5JsP1C6hoa6uoaGurqGhrq6hoa6AAEAqgEAAxUCwQAQAABBATYyFhQHAQYiJycmNjYyFwF+AVMM"
    "IBgM/pEMIAysDAEYIQwBYgFTDBghDP6QDAysDCEYDAAAAQEBAWoCvwJwABIAAEEHBiImNDc3NjYyFhcXFhQGIicB4JwLIhYLuAYOEA4GuAsWIgsCEZwLFiIL"
    "uAYFBQa4CyIWCwABAQEBagK/AnAAEgAAQCYnJyY0NjIXFzc2MhYUBwcGBgHYDga4CxYiC5ycCyIWC7gGDgFqBQa4CyIWC5ycCxYiC7gGBQAAAAAEAHgAeANI"
    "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"
    "FyIXFxF4ERcXEQFAUBEXFxF4ERcXIhdQERcXEVAXIhdQERcXEVAXIhcBGBciFxcReBEXFxEBQFARFxcReBEXFyIXFyIXFxF4ERcXEf5wFyIXUBEXFxFQFyIX"
    "UBEXFxEAAAQAeAB4A0gDSAAPABkAIwAtAAB3IiY1ETQ2MyEyFhURFAYjJREjMDAxETAwMTMhMDAxETAwMSEDIzAwMREwMDEzyCEvLyECMCEvLyH+SHjIAWj+"
    "mFB4eHgvIQIwIS8vIf3QIS9QAjD90AIw/dACMAABAAAAAv0vAAAAAF8PPPUAAgPAAAAAAOc9GVsAAAAA5z0ouP/0/6UDzAPCAAAABgACAAEAAAAAAAEAAAQg"
    "/6AAAAPA//T/9APMA8AAAAAAAAAAAAAAAAAAAABwA8AAyAPAAEUDwABQA8AAyQPAAEkDwADwA8ABQAPAAHgDwADcA8AA3APAAPADwADIA8ABGAPAAEkDwAB4"
    "A8AAeAPAAMgDwADZA8AAeAPAAHgDwAB4A8AAUAPAALEDwABQA8AAUAPAARgDwAEYA8AA2QPAAIwDwABJA8AAPAPAADwDwAB4A8AAeAPAAHgDwABQA8AAeAPA"
    "AFADwAB4A8AAUAPAAQEDwAEBA8AAeAPAAMgDwADwA8AAPAPAAFADwAB4A8ABUQPAAVEDwABQA8AAeAPAAHgDwAAoA8AAeAPAAKADwACxA8AAUAPAAKoDwAEB"
    "A8ABAQPAAHgDwAGQA8AAsAPAABgDwAAYA8AAUwPAAFADwADwA8AAYQPAAKADwABQA8AAoAPAAFADwABQA8AAeAPAAKADwAA6A8AAoAPAAFADwAB4A8AAYQPA"
    "AFADwABQA8AAeAPAAF8DwABhA8AAeAPAAHgDwAB4A8AAvQPAAHgDwAB4A8AAeAPAAFADwAB4A8ABGAPAARgDwAEYA8AAoAPAAFADwACgA8AAoAPAAFADwACg"
    "A8ABGAPAAHgDwACgA8AAUAPAAMgDwAB4A8AAAAAAAAAAAABQAAAA7AAAAaQAAAJoAAADgAAABAgAAARoAAAE9AAABXQAAAXwAAAGXAAABuAAAAdAAAAIfAAA"
    "CUgAAAm4AAAKDAAACnQAAAsUAAALqAAADDwAAAzcAAANVAAADhwAAA7MAAAPjAAAD9gAABB4AAARSAAAEfAAABMcAAAUMAAAFOQAABXwAAAXIAAAF8gAABiM"
    "AAAZHAAAGeQAABtYAAAboAAAG+AAAB0AAAAduAAAHgQAAB8oAAAgRAAAIOgAACEsAAAhcAAAIiAAACLgAAAj5AAAJWgAACYsAAAnBAAAJ2gAACg0AAAoeAAA"
    "KLwAACkEAAApvAAAKigAACqMAAArOAAALFQAAC2IAAAuHAAALrgAAC94AAAwEAAAMRQAADH8AAAyXAAAMxQAADQkAAA06AAANZQAADZIAAA3BAAAN6AAADjY"
    "AAA5dAAAOggAADpwAAA8bAAAPRgAAD3IAAA+1AAAP2wAAD/kAABBBAAAQnQAAENkAABEDAAARUgAAEWkAABGAAAARlwAAEc8AABH1AAASJQAAElMAABLAAAA"
    "S8QAAExEAABNTAAAThQAAE9IAABQGAAAUIgAAFCIAAEAAABwAW0AIgAAAAAAAQAAAAAAAAAAAAAAAAAAAAAAAAAWAQ4AAwABBAkAAABgAfoAAwABBAkAAQA+"
    "AbwAAwABBAkAAgAOAa4AAwABBAkAAwBeAVAAAwABBAkABABOAQIAAwABBAkABQAaAOgAAwABBAkABgBIAKAAAwABBAkACAAMAJQAAwABBAkAEAA+AbwAAwAB"
    "BAkAEQAOAa4AAwABBAkBAAAIAIwAAwABBAkBAQAKAIIAAwABBAkBAgAYAGoAAwABBAkBAwAMAF4AAwABBAkBBAAIAFYAAwABBAkBBQAUAEIAAwABBAkBBgAK"
    "ADgAAwABBAkBBwAMACwAAwABBAkBCAAQABwAAwABBAkBCQAIABQAAwABBAkBCgAMAAgAAwABBAkBCwAIAAAAMgA0AHAAdABOAG8AcgBtAGEAbABCAG8AbABk"
    "AFMAZQBtAGkAQgBvAGwAZABNAGUAZABpAHUAbQBMAGkAZwBoAHQARQB4AHQAcgBhAEwAaQBnAGgAdABUAGgAaQBuAFcAZQBpAGcAaAB0AE8AcAB0AGkAYwBh"
    "AGwAIABTAGkAegBlAEcAcgBhAGQAZQBGAGkAbABsAEcAbwBvAGcAbABlAE0AYQB0AGUAcgBpAGEAbABTAHkAbQBiAG8AbABzAFIAbwB1AG4AZABlAGQARgBp"
    "AGwAbABlAGQALQBSAGUAZwB1AGwAYQByAFYAZQByAHMAaQBvAG4AIAAyAC4AOQA4ADkATQBhAHQAZQByAGkAYQBsACAAUwB5AG0AYgBvAGwAcwAgAFIAbwB1"
    "AG4AZABlAGQAIABGAGkAbABsAGUAZAAgAFIAZQBnAHUAbABhAHIAMgAuADkAOAA5ADsARwBPAE8ARwA7AE0AYQB0AGUAcgBpAGEAbABTAHkAbQBiAG8AbABz"
    "AFIAbwB1AG4AZABlAGQARgBpAGwAbABlAGQALQBSAGUAZwB1AGwAYQByAFIAZQBnAHUAbABhAHIATQBhAHQAZQByAGkAYQBsACAAUwB5AG0AYgBvAGwAcwAg"
    "AFIAbwB1AG4AZABlAGQAIABGAGkAbABsAGUAZABDAG8AcAB5AHIAaQBnAGgAdAAgADIAMAAyADYAIABHAG8AbwBnAGwAZQAgAEwATABDAC4AIAAgAEEAbABs"
    "ACAAUgBpAGcAaAB0AHMAIABSAGUAcwBlAHIAdgBlAGQALgADAAAAAAAAAAAAAAAAAAEAAAAAAAAAAAAAAAAAAAAA"
    ;
static const char kIconFont2[] =
    "AAEAAAAKAIAAAwAgT1MvMmFVZokAAACsAAAAYGNtYXB+IY5aAAABDAAAA5xnbHlmRNFJ0QAABKgAADO8aGVhZDFSg2MAADhkAAAANmhoZWEH4weEAAA4nAAA"
    "ACRobXR4pAA9MgAAOMAAAAHAbG9jYQAKuWgAADqAAAABxG1heHAAkwFkAAA8RAAAACBuYW1lTXOGfgAAPGQAAAMkcG9zdAADAAEAAD+IAAAAIAAEA8ABkAAF"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABQoBAwECAgICAgAAAAEQAAAAAAAAAAAAAABHT09HAMAADf//BCD/oAAABCYAWwAAAAEAAAAAA8ADwAAAACAAKwAA"
    "AAEAAwABAAAADAAEA5AAAADgAIAABgBgACDgAuAZ4CngK+A04DfgQuBE4EXgR+BN4E7gT+BQ4LjhReFM4U3hT+FQ4VzhZuFs4ZLho+Gk4afhqOGp4azhreG4"
    "4bzhveH54o7jDOMQ4xLjE+MW4yLjLeOh46vjt+O45AjkCeQi5CXkKeUY5Rzlw+XE5cnlyuXO5c/l0OXU5djmPuZI5l/mlOaq5rHn9Of35/joNuhs6HHocuh3"
    "6I3ojuiV6J/oquis6LbouOjU6N/psOm66gvqNepf6y/rjuvM69Tr2evd7BrvW+9e7+/wRfBT8PvxS/T+96P30vfk//8AAAAg4ALgGeAp4CvgNOA34ELgROBF"
    "4EfgTeBO4E/gUOC44UXhTOFN4U/hUOFc4WbhbOGS4aPhpOGn4ajhqeGs4a3huOG84b3h+eKO4wzjEOMS4xPjFuMi4y3joeOr47fjuOQI5AnkIuQl5CnlGOUc"
    "5cPlxOXJ5crlzuXP5dDl1OXY5j7mSOZf5pTmquax5/Tn9+f46DbobOhx6HLod+iN6I7oleif6KrorOi26Ljo1Ojf6bDpuuoL6jXqX+sv647rzOvU69nr3ewa"
    "71vvXu/v8EXwU/D78Uv0/vej99L35P//AE8f/x/pH9of2R/RH88fxR/EH8Qfwx++H74fvh++H1ceyx7FHsUexB7EHrkesB6rHoYedh52HnQedB50HnIech5o"
    "HmUeZR4qHZYdGR0WHRUdFR0THQgc/hyLHIIcdxx3HCgcKBwQHA4cCxsdGxoadBp0GnAacBptGm0abRpqGmcaAhn5GeMZrxmaGZQYUhhQGFAYExfeF9oX2hfW"
    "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"
    "MzIWFwYGFRQWMzI2NxYWFRQGJzI2NwYGIyImNTQ2NwYGFRQWEzAwMTAwMTAwMTAwMTAwMTAwAeCW0tKWDhsNKTF+WjdcHQIC0pZYjCAUKBR7rQYFTmGkanjS"
    "lpbSAgIdXTZafjEpDRsOltJQYU4FBq17FCgUIIxYdKQBDgAJAKAAoAMgAyAABwAPABcAHwAnAC8ANwA/AEcAAHYmNDYyFhQGMiY0NjIWFAYyJjQ2MhYUBiQm"
    "NDYyFhQGMiY0NjIWFAYyJjQ2MhYUBiQmNDYyFhQGMiY0NjIWFAYyJjQ2MhYUBs8vL0IvL64vL0IvL64vL0IvL/3eLy9CLy+uLy9CLy+uLy9CLy/93i8vQi8v"
    "ri8vQi8vri8vQi8voC9CLy9CLy9CLy9CLy9CLy9CL/AvQi8vQi8vQi8vQi8vQi8vQi/wL0IvL0IvL0IvL0IvL0IvL0IvAAABAKAAoAMgAyAACAAAQRcHAQEX"
    "ByEVATngOf7AAUA54AHnAbjgOAFAAUA44FAAAAAEAFAAUANwA3AACwAfACsANwAAQTcXNyc3JwcnBxcHEyIuAjU0PgIzMh4CFRQOAicyNjU0JiMiBhUUFhMw"
    "MDEwMDEwMDEwMAFQkJA4kJA4kJA4kJDIU5JsPz9sklNTkmw/P2ySU4a6uoaGurqGARiQkDiQkDiQkDiQkP8AP2ySU1OSbD8/bJJTU5JsP1C6hoa6uoaGugFA"
    "AAEAmgDwAyYC0QAFAABlJzcXARcBfuQ5qwFvOfDkOasBbzkAAAEA8AFZAtACgQAFAABBJzcXBycBKDjw8Di4AVk48PA4uAAAAAEA8AFZAtACgQAFAABBJzcX"
    "NxcB4PA4uLg4AVnwOLi4OAAAAAQAeAB4A0gDSAAFAAsAEQAXAAB3NTMVMxUhNTM1MxUBNTMVIxUhNSM1MxV4UHgBQHhQ/TDIeAIweMh4yHhQUHjIAgjIUHh4"
    "UMgAAAADAZAAoAIwAyAACwAXACMAAGUiJjU0NjMyFhUUBiciJjU0NjMyFhUUBiciJjU0NjMyFhUUBgHgIS8vISEvLyEhLy8hIS8vISEvLyEhLy+gLyEhLy8h"
    "IS/wLyEhLy8hIS/wLyEhLy8hIS8AAAABAKAAoAMgAyAACAAAZREHJwEBBycRAbjgOAFAAUA44KAB5+A5AUD+wDng/hkAAAADAAAAeAPAAyAABwATAB8AAGQm"
    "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"
    "If5IeMgBaP6YUHh4eC8hAjAhLy8h/dAhL1ACMP3QAjD90AAAAAEAAAAC/S8AAAAAXw889QACA8AAAAAA5z0ZWwAAAADnPSi3//T/pQPMA8EAAAAGAAIAAQAA"
    "AAAAAQAABCD/oAAAA8D/9P/0A8wDwAAAAAAAAAAAAAAAAAAAAHADwADIA8AAKAPAAFADwADIA8AAOAPAAMgDwAFAA8AAeAPAANwDwADcA8AA8APAAMgDwAEY"
    "A8AAOAPAAHgDwAB4A8AAyAPAAMgDwAB4A8AAeAPAAHgDwABQA8AAoAPAAFADwABQA8ABGAPAARgDwADIA8AAjAPAADgDwAAcA8AAHAPAAHgDwAB4A8AAeAPA"
    "AFADwAB4A8AAUAPAAHgDwABQA8AA8APAAPADwAB4A8AAyAPAAPADwAAcA8AAUAPAAHgDwAFAA8ABQAPAAFADwAB4A8AAeAPAACgDwAB4A8AAoAPAAKADwABQ"
    "A8AAmgPAAPADwADwA8AAeAPAAZADwACgA8AAAAPAAAADwAAoA8AAUAPAAPADwABQA8AAoAPAAFADwACgA8AAUAPAAFADwAB4A8AAoAPAACoDwACgA8AAUAPA"
    "AHgDwABQA8AAUAPAAFADwAB4A8AATgPAAFADwAB4A8AAeAPAAHgDwACgA8AAeAPAAHgDwAB4A8AAUAPAAHgDwAEYA8ABGAPAARgDwACgA8AAUAPAAKADwACg"
    "A8AAUAPAAKADwAEYA8AAeAPAAKADwABQA8AAyAPAAHgDwAAAAAAAAAAAAFAAAACkAAABTAAAAdQAAAJ4AAAC0AAAAvwAAANYAAADkAAAA8gAAAQAAAAEUAAA"
    "BIgAAAUsAAAFpAAABdgAAAYEAAAGOAAABsQAAAdMAAAHvAAACDwAAAiEAAAJBAAACYgAAAn4AAAKOAAACogAAAsIAAALZAAAC+wAAAyEAAAM1AAADXAAAA4I"
    "AAAOiAAADwAAAA98AAAQDAAAEPgAABEcAAARQAAAEfAAABKkAAAS3AAAE1gAABRYAAAU4AAAFQQAABUoAAAVuAAAFjwAABasAAAXYAAAF/QAABjMAAAY/AAA"
    "GZQAABm4AAAZ3AAAGgAAABpMAAAauAAAGugAABtYAAAcCAAAHIgAABzMAAAdIAAAHXAAAB3kAAAejAAAHxwAAB98AAAgBAAAIJQAACEMAAAhUAAAIgAAACKc"
    "AAAjAAAAI3wAACQAAAAkbAAAJMQAACYEAAAmTAAAJuQAACd4AAAnzAAAKBQAACjcAAAprAAAKjAAACqcAAArwAAALAwAACxYAAAspAAALWwAAC3kAAAubAAA"
    "LwQAADBAAAAwsAAAMOgAADGUAAAyOAAAMvQAADNMAAAzvAAAM7wAAQAAAHABYwAiAAAAAAABAAAAAAAAAAAAAAAAAAAAAAAAABQA9gADAAEECQAAAGABzgAD"
    "AAEECQABADIBnAADAAEECQACAA4BjgADAAEECQADAFQBOgADAAEECQAEAEIA+AADAAEECQAFABoA3gADAAEECQAGAD4AoAADAAEECQAIAAwAlAADAAEECQEA"
    "AAgAjAADAAEECQEBAAoAggADAAEECQECABgAagADAAEECQEDAAwAXgADAAEECQEEAAgAVgADAAEECQEFABQAQgADAAEECQEGAAoAOAADAAEECQEHAAwALAAD"
    "AAEECQEIABAAHAADAAEECQEJAAgAFAADAAEECQEKAAwACAADAAEECQELAAgAAAAyADQAcAB0AE4AbwByAG0AYQBsAEIAbwBsAGQAUwBlAG0AaQBCAG8AbABk"
    "AE0AZQBkAGkAdQBtAEwAaQBnAGgAdABFAHgAdAByAGEATABpAGcAaAB0AFQAaABpAG4AVwBlAGkAZwBoAHQATwBwAHQAaQBjAGEAbAAgAFMAaQB6AGUARwBy"
    "AGEAZABlAEYAaQBsAGwARwBvAG8AZwBsAGUATQBhAHQAZQByAGkAYQBsAFMAeQBtAGIAbwBsAHMATwB1AHQAbABpAG4AZQBkAC0AUgBlAGcAdQBsAGEAcgBW"
    "AGUAcgBzAGkAbwBuACAAMgAuADkAOAA5AE0AYQB0AGUAcgBpAGEAbAAgAFMAeQBtAGIAbwBsAHMAIABPAHUAdABsAGkAbgBlAGQAIABSAGUAZwB1AGwAYQBy"
    "ADIALgA5ADgAOQA7AEcATwBPAEcAOwBNAGEAdABlAHIAaQBhAGwAUwB5AG0AYgBvAGwAcwBPAHUAdABsAGkAbgBlAGQALQBSAGUAZwB1AGwAYQByAFIAZQBn"
    "AHUAbABhAHIATQBhAHQAZQByAGkAYQBsACAAUwB5AG0AYgBvAGwAcwAgAE8AdQB0AGwAaQBuAGUAZABDAG8AcAB5AHIAaQBnAGgAdAAgADIAMAAyADYAIABH"
    "AG8AbwBnAGwAZQAgAEwATABDAC4AIAAgAEEAbABsACAAUgBpAGcAaAB0AHMAIABSAGUAcwBlAHIAdgBlAGQALgADAAAAAAAAAAAAAAAAAAEAAAAAAAAAAAAA"
    "AAAAAAAA"
    ;
static const char kIconFont3[] =
    "AAEAAAAKAIAAAwAgT1MvMmFVZokAAACsAAAAYGNtYXB+IY5aAAABDAAAA5xnbHlm4PeG+AAABKgAADcoaGVhZDFSg2MAADvQAAAANmhoZWEH4weEAAA8CAAA"
    "ACRobXR4pAA9WgAAPCwAAAHAbG9jYQALbcwAAD3sAAABxG1heHAAkwFkAAA/sAAAACBuYW1lVt2TkwAAP9AAAANwcG9zdAADAAEAAENAAAAAIAAEA8ABkAAF"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABQoBAwECAgICAgAAAAEQAAAAAAAAAAAAAABHT09HAMAADf//BCD/oAAABCYAWwAAAAEAAAAAA8ADwAAAACAAKwAA"
    "AAEAAwABAAAADAAEA5AAAADgAIAABgBgACDgAuAZ4CngK+A04DfgQuBE4EXgR+BN4E7gT+BQ4LjhReFM4U3hT+FQ4VzhZuFs4ZLho+Gk4afhqOGp4azhreG4"
    "4bzhveH54o7jDOMQ4xLjE+MW4yLjLeOh46vjt+O45AjkCeQi5CXkKeUY5Rzlw+XE5cnlyuXO5c/l0OXU5djmPuZI5l/mlOaq5rHn9Of35/joNuhs6HHocuh3"
    "6I3ojuiV6J/oquis6LbouOjU6N/psOm66gvqNepf6y/rjuvM69Tr2evd7BrvW+9e7+/wRfBT8PvxS/T+96P30vfk//8AAAAg4ALgGeAp4CvgNOA34ELgROBF"
    "4EfgTeBO4E/gUOC44UXhTOFN4U/hUOFc4WbhbOGS4aPhpOGn4ajhqeGs4a3huOG84b3h+eKO4wzjEOMS4xPjFuMi4y3joeOr47fjuOQI5AnkIuQl5CnlGOUc"
    "5cPlxOXJ5crlzuXP5dDl1OXY5j7mSOZf5pTmquax5/Tn9+f46DbobOhx6HLod+iN6I7oleif6KrorOi26Ljo1Ojf6bDpuuoL6jXqX+sv647rzOvU69nr3ewa"
    "71vvXu/v8EXwU/D78Uv0/vej99L35P//AE8f/x/pH9of2R/RH88fxR/EH8Qfwx++H74fvh++H1ceyx7FHsUexB7EHrkesB6rHoYedh52HnQedB50HnIech5o"
    "HmUeZR4qHZYdGR0WHRUdFR0THQgc/hyLHIIcdxx3HCgcKBwQHA4cCxsdGxoadBp0GnAacBptGm0abRpqGmcaAhn5GeMZrxmaGZQYUhhQGFAYExfeF9oX2hfW"
    "F8EXwRe7F7IXqBenF54XnReCF3gWqBafFk8WJhX9FS4U0BSTFIwUiBSFFEkRCREHEHcQIhAVD24PHwttCMkImwiKAAEAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAFAMgAAAL4A8AAAwAGAAkADAAPAABzESERJRMDAREDAyEDNRMhyAIw/iCysgGQssgBZLKw/qADwPxAfAFkAWb9NgLK"
    "/pz+bgFkWgFiAAAAAAUAKAB4A5gDcAACAAUADQARABQAAHcBASUhARI2NCYiBhQWJzM1IwkCKAG4Abj9GgJc/tIRFxciFxcXUFD++gEuAS54Avj9CFACCP4g"
    "FyIXFyIXeMj+mAII/fgABQBQAFADcANwAAsAEwAnADMAPwAAQTI2NTQmIyIGFRQWNiY0NjIWFAYDIi4CNTQ+AjMyHgIVFA4CJzI2NTQmIyIGFRQWMyImNTQ2"
    "MzIWFRQGAeBLaWlLS2lpOhcXIhcXEVOSbD8/bJJTU5JsPz9sklOGurqGhrq6hoa6uoaGuroBLGlLS2lpS0tpjBciFxciF/6YP2ySU1OSbD8/bJJTU5JsP1C6"
    "hoa6uoaGurqGhrq6hoa6AAAAAAQAyAB4AvgDcAALABcAJwAzAABAJjU1NDYyFhUVFAYCFhUVFAYiJjU1NDYDNSYmNTMUFjI2NTMUBgcVAjY1NTQmIgYVFRQW"
    "Aa5GRmRGRiEXFyIXFxdoiFB1pnVQiGgXFxciFxcBkEYy8DJGRjLwMkYBkBcR8BEXFxHwERf9WHsOnmlTdXVTaZ4OewFoFxHwERcXEfARFwAABQA4ADgDUANw"
    "AAcADwAjADQAOAAAQSc2NjUzFAYCFhUVJzU0NhMnNTQmIgYVFSc1NDYzMhYVFRQGAzUmJjUzFBYzMjY3FwYGBxUFATcBAsY6Dg5QGu0XUBeBSBciF1BGMjJG"
    "BZtoiFB1UyI9GTkdRScBEP0gOALgAWo6FzIbLE8BkxcRzlB+ERf+wkjOERcXEX5QLjJGRjLwCxL+jXwOnWlTdRUTORcfBXxAAuA4/SAAAAAABgDwAMgC0AL4"
    "AAMABwALAA8AEwAXAABlETMRIREzETcxETEBMRE5AhExATERMQIwoP4goPD+wAFAyAIw/dACMP3QUAGQ/nABkP5wAZD+cAADAUAAyAL4AvgAAgAFAAgAAGUR"
    "ASUXBzE3JwFAAbj+mNLS0tLIAjD+6IaGhoaGAAABAHgAUANIA5gAHQAAZC4CNTMUFjI2NTQmIyMXByc3FwczMh4CFA4CAZWDYTlQo+qjo3UGPjigoDg+BkuD"
    "YTk5YYNQOWGDS3Wjo3V1oz46oKA6Pjlhg5aDYTkAAAQA3ADwAuQC0AADAAYACQAMAABlETMRIREFJRcHMTcnApRQ/fgBaP7oiIiIiPAB4P4gAeDwWlpaWloA"
    "AAQA3ADwAuQC0AADAAYACQAMAAB3ETMRISUlBxUnFzUH3FABuP6YAWhQiIiI8AHg/iDw8Ja0Wlq0WgAAAAMA8ADwAtAC0AADAAcACwAAQSERIQcRIRElIREh"
    "AUABQP7AUAHg/nABQP7AAoD+wFAB4P4gUAFAAAAAAAQAyACgAuQDIAAFAAwAEgAYAABTNTM3EScFERYWFRQGAwcjFTMXMScjNTM3yKDIyAEYLTc3zVZyclZW"
    "cnJWAWjwyP2AyCgBQhVYNTVWAQlWUFZWUFYAAAADARgAoAKAAyAABQALABEAAEE1MzcRJyczFzUHIxU1MzcVJwEYoMjIUHJWVnJyVlYBaPDI/YDIUFb8VlBQ"
    "VvxWAAAAAAYAOAA4A1ADUAARAB8AJwAqADEAOAAAZScGBgc1NjY3JxUnIzUzJzcBJyc2NjU0Jic1FhYVFAYnJzUWFhUUBicnNwM1JzEjFTMXJyM1MzEXAxh5"
    "GTgeDhsMhciggMA4AuBAOhERblp8nB2hWi81Ba9oaFBIgHJWVnKASDh5EBcHUgUKB4XQyPDAOP0gsDofRCRelBpSHMN/NWJcWoIWWDQPHZxoaP5CXkhQVlZQ"
    "SAAABQB4AIMDSAM/AA0AEwAaACAAJgAAZTU2NjU0Jic1FhYVFAYlNTM3EScFERYWFRQGAwcjFTMXMScjNTM3AjBabm5afJyc/cygyMgBGC81Nc9WcnJWVnJy"
    "VoNSGpReXpQaUhzDf3/DyfDI/YDIKAFCFlg0M1cBCFZQVlZQVgAAAAADAHgBGANIAqgAAwAHAAsAAFM1IRUlNSEVJTUhFXgCMP4gAjD+IAIwARhQUKBQUKBQ"
    "UAAAAQDIAMgC+AL4AAsAAEEjNTM1MxUzFSMVIwG48PBQ8PBQAbhQ8PBQ8AAAAAABAMgAyAL4AvgACwAAZSc3JzcXNxcHFwcnAQA44OA44OA44OA44Mg44OA4"
    "4OA44OA44AAABAB4AFADIANwAA8AHwArADsAAGUiJjURNDYzITIWFREUBiMlITAwMREwMDEhMDAxETAwByImNREzETAwMSEVJTAwMREwMDEhMDAxETAwMQFo"
    "IS8vIQFoIS8vIf6YAWj+mKAhL1ABuP7oAWjwLyEB4CEvLyH+ICEvUAHg/iDwLyECMP3QUPAB4P4gAAADAHgAeANIA5gAFgAqADIAAHciJjURNDYzMzY2MzIW"
    "FzMyFhURFAYjJSEwMDERMDAxIxUhNSMwMDERMDAANjQmIgYUFsghLy8hpwtAJig/C6YhLy8h/dACMFD+cFABKRcXIhcXeC8hAjAhLyMtLSMvIf3QIS9QAjB4"
    "eP3QAjAXIhcXIhcAAAAABAB4AHgDSANIAAQAFQAZAB4AAHczAScBBzUBNjYzMhYXFxYWFRQGBwEBNycHATUBFwHIOQGHOf55UAIQDB0QEB4LNwwLCwz98QGe"
    "ODg4/kABhzn+ecgBhzn+eYmqAg8LDAwMOAseDxAdDP3xAhA4ODj+CDkBhzn+eQAAAAQAUABQA3ADcAADABcAIwAvAABBITUhEyIuAjU0PgIzMh4CFRQOAicy"
    "NjU0JiMiBhUUFjMiJjU0NjMyFhUUBgEYAZD+cMhTkmw/P2ySU1OSbD8/bJJThrq6hoa6uoaGurqGhrq6AbhQ/kg/bJJTU5JsPz9sklNTkmw/ULqGhrq6hoa6"
    "uoaGurqGhroAAQCgAMgDIAMgABQAAGU1ITI2NCYjIxcHJzcXBzMyFhQGIwEYARw/XV0//Gg4yMg4aPxhi4thyFBQeFBoOMjIOGh+vH4AAAAABgBQAMgDcAMM"
    "AAMABwALAB0AJwAxAABlNTMVAzUhFQU1MxUlIzUzNTMVMxUjERQGIyMiJjUTETAwMTMwMDERIzMRMDAxIzAwMQJYoKABGP7o8P0wKKCgoCgvIfAhL1Dw8PDw"
    "8FBQAUBQUKBQUPBQPDxQ/pghLy8hAWj+mAFo/pgAAAAABABQAFADcANwAAUAGQAlADEAAEE3JzUjFRMiLgI1ND4CMzIeAhUUDgInIiY1NDYzMhYVFAYjMjY1"
    "NCYjIgYVFBYCZDiUUChTkmw/P2ySU1OSbD8/bJJThbu7hYW7u4WFu7uFhbu7ASQ4lLjY/oA/bJJTU5JsPz9sklNTkmw/ULuFhbu7hYW7u4WFu7uFhbsAAwEY"
    "AFADIANwAAUADwAqAABlNSM3FTMFETMVBgYVFBYXByImNRE0NjMzNTMVMzIWFREiBgc1IxEzFhYXApRkjGT+SPBGWgcHhhEXFxFQoFARFxUoE/BeCBcQUHjI"
    "eHgCMP4Ze04VKBNQFxECgBEXUFAXEf7oBwf+/dAXKBEAAAABARgAUAKoA3AAEwAAZSImNRE0NjMzNTMVMzIWFREUBiMBQBEXFxFQoFARFxcRUBcRAoARF1BQ"
    "FxH9gBEXAAAAAwDIAFACxANwAA0AEAATAABlEQcnNyc3FxEzFwcXBxM3JxE3JwG4uDjg4Di4KOSsrOQoTExMTFABMLg44OA4uAEw5Kys5AHwTEr+FEpMAAAF"
    "AIwAUAM0A3AADQAQABMAGwAjAABlEQcnNyc3FxEzFwcXBxM3JxE3JyQmNDYyFhQGICY0NjIWFAYBuLg44OA4uCjkrKzkKExMTEz+pyMjMiMjAf4jIzIjI1AB"
    "MLg44OA4uAEw5Kys5AHwTEr+FEpMJCMyIyMyIyMyIyMyIwAAAAMAOAA4A1ADcAAKAA0AFgAAZScHIxEHJzcBNwElNyc3JzcnFSc1MxcDGKiQKLg4xP6sOALg"
    "/rguLiw4WExQKOQ4qJABMLg4xAFUOP0gei4utjhYSq5Q+OQAAAAABQAcABwDpAOkAA8AFwAfAC8APwAAZScjNSc3NTM3FzMVFwcVIyY2NCYiBhQWNiY0NjIW"
    "FAYHNzM1Nyc1IycHIxUHFxUzFycjNSc3NTM3FzMVFwcVIwHghrqEhLqGhrqEhLozdXWmdXUhRkZkRkYyZIxkZIxkZIxkZIxkZIxkZIxkZIxkZIwchLqGhrqE"
    "hLqGhrp4daZ1daZ1UEZkRkZkRtxkjGRkjGRkjGRkjGRkjGRkjGRkjGRkjAAAAAAFABwAHAOkA6QADwAXAB8ALwA3AABlJyM1Jzc1MzcXMxUXBxUjJjY0JiIG"
    "FBY2JjQ2MhYUBgc3MzU3JzUjJwcjFQcXFTM2NjQmIgYUFgHghrqEhLqGhrqEhLozdXWmdXUhRkZkRkYyZIxkZIxkZIxkZIyWRkZkRkYchLqGhrqEhLqGhrp4"
    "daZ1daZ1UEZkRkZkRtxkjGRkjGRkjGRkjHhGZEZGZEYAAAAFAHgAUANIA3AAAwAHAAsADwATAABlETMRFxEzEQE1MxUFETMRNzUzFQEYUFBQ/nBQAZBQUFDw"
    "AeD+IKADIPzgAUCgoKAB4P4goKCgAAAAAAYAeAB4A0gDSAALABcAHAAoADQAPAAAdyImNTUzFTAwMTMVMzUzMDAxNTMVFAYjJTcXNxclNTQ2MzMVIzAwMRUh"
    "NTAwMSM1MzIWFRUmJjQ2MhYUBsghL1DwUPBQLyH9+HhaeJb9qC8h8PACMPDwIS/2IiI0IiJ4LyHw8FBQ8PAhL6CgeKDI8PAhL1Dw8FAvIfAoIjQiIjQiAAAA"
    "AAwAeAB4A3wDfAADAAcACwAPABMAFwAbAB8AIwAnACsALwAAQSc3FwURIRETESERIREhEQMzNSMFNycHEzM1IwUzNSM1NTMVBSc3FwE1MxUzNTMVApri4uL8"
    "/AFAUAFA/TABQPCgoAHTcXFxLqCg/nCgoKABM3Fxcf28oPCgAbji4uKSAUD+wP5wAUD+wAFA/sAB4KDQcXFx/i+goKDwoKAwcXFx/i+goKCgAAADAFAAUANw"
    "A3AAEAAfAC4AAGUiLgI1NDY3BhYXFhY3BgYnMjY3JiYnJiYnBgYVFBYzIiY1NDY3FhYXFhYXBgYB5FSTbUC6kBI6R0e9YxrgkliWK1aaPT1IB01XvYeHvVdN"
    "B0g9PZpWK5ZQQG2TVJLfG2O9R0c6EpC6UFhNCEc9PZpWK5dYh729h1iXK1aaPT1HCE1YAAAAAAIAeAB4A0gDSAAiACgAAGUiJiczFhYzMjY1NCYjIgYHMxUj"
    "NTMVNjYzMh4CFRQOAjcnNTMVFwHgis0PUg6daXWjo3VFeClu8FAzk1JLg2E5OWGDJZhQgHi3iWiIo3V1o0A4UPBeQEY5YYNLS4NhOcCY2LiAAAAAAAMAUAB4"
    "A3ADSAAXACcANwAAZTUzNSMiJjURNDYzITIWFREUBiMjFTMVJSEwMDERMDAxITAwMREwMDEwMDERMDAxITAwMREwMDEBQFDwIS8vIQKAIS8vIfBQ/iACgP2A"
    "AoB4UFAvIQGQIS8vIf5wIS9QUPABkP5wAZD+cAAFAHgAeANIA0gAHgAlACwAMwA6AABlIyImNRE0PgIzMh4CFREUBiMjETM1NCYiBhUVMwcjFTAwMTMlFTMw"
    "MDE1IRUjMDAxNSEzFTAwMSMBaKAhLzlhg0tLg2E5LyGgoKPqo6BQUFABkFD+IFAB4FBQeC8hARhLg2E5OWGDS/7oIS8BQCh1o6N1KFCgoKCgoKCgAAAADgBQ"
    "AMgDcAL4AA8AHwAjACcAKwAvADMANwA7AD8AQwBHAEsAWwAAdyImNRE0NjMhMhYVERQGIyUhMDAxETAwMSEwMDERMDA3ITUhJzM1IxczNSMXMzUjFzM1Ixcz"
    "NSMlMzUjFzM1IxczNSMXMzUjFzM1IwEwMDERMDAxITAwMREwMDGgIS8vIQKAIS8vIf2AAoD9gKABQP7AeFBQeFBQeFBQeFBQeFBQ/iBQUHhQUHhQUHhQUHhQ"
    "UP34AoDILyEBkCEvLyH+cCEvUAGQ/nAoUChQUFBQUFBQUFAoUFBQUFBQUFBQ/pgBkP5wAAABAPABWALQAoAABQAAQSc3FzcXAeDwOLi4OAFY8Di4uDgAAAAB"
    "APABWALQAoAABQAAQQcnNxcHAeC4OPDwOAIQuDjw8DgAAAAFAHgAeANIA0gAAwAHADcARwBLAABBNTMVJzM1IwM1IyImNTUjNTM1IzUzNTQ2MzM1MxUzNTMV"
    "MzIWFRUzFSMVMxUjFRQGIyMVIzUjFTcwMDERMDAxITAwMREwMDE3NTMVAWjwoFBQUFAhL1BQUFAvIVBQUFBQIS9QUFBQLyFQUFDw/nCgUAFo8PBQUP5wUC8h"
    "UFBQUFAhL1BQUFAvIVBQUFBQIS9QUFCgAZD+cKBQUAAAAAAGAMgAUAL4A3AADwAfACcALwA3AEcAAGUhIiY1ETQ2MyEyFhURFAYnMDAxETAwMSEwMDERMDAx"
    "EjY0JiIGFBYSNjQmIgYUFjYmNDYyFhQGAyEwMDERMDAxITAwMREwMAKo/nAhLy8hAZAhLy8h/nDpLy9CLy9jXl6EXl4hLy9CLy/pAZD+cFAvIQKAIS8vIf2A"
    "IS9QAoD9gAG4L0IvL0Iv/nBehF5ehF5QL0IvL0IvAgj9gAKAAAAAAQDwAHgC0ANIAA4AAGQmNDYzMhYXETMVIxEUBgFOXl5CFycS8KBeeF6EXgsLAaag/nBC"
    "XgAAAAAEABwAHAOkA6QADwAVACUANQAAZScjNSc3NTM3FzMVFwcVIycyNjQmIxE3MzU3JzUjJwcjFQcXFTMXJyM1Jzc1MzcXMxUXBxUjAeCGuoSEuoaGuoSE"
    "uoZTdXVTZIxkZIxkZIxkZIxkZIxkZIxkZIxkZIwchLqGhrqEhLqGhrp4daZ1/eRkjGRkjGRkjGRkjGRkjGRkjGRkjGRkjAAHAFAAUANwA3AAGwAxADkAQQBJ"
    "AFEAZwAAZSIuAjU0PgIzMh4CFRQGIyMiBhUUFhUUBiciJjU0NjMyFhUUBiMjIgYVFBYVFAYCNjQmIgYUFjY2NCYiBhQWMjY0JiIGFBYWNjQmIgYUFgMyNjU0"
    "JjU0NjMzMjY1NCYjIgYVFBYB4FKSbT9Bb5RUUI5rP4xkSgkHHjcthbvAiH+5XkJGKjoeC8siIjQiIqwiIjQiIvwiIjQiIqwiIjQiIsIJCx46KkZCXrl/iMC7"
    "UD9tklJTkmw/N2GFTXN7CgYMLR0yMFC7hYa6oXlRTTIqJiYOCAoBGCI0IiI0IqAiNCIiNCIiNCIiNCKgIjQiIjQi/ugKCA4mJioyTVF5obqGhbsAAAQAeAB4"
    "A0cDRwAYAB0AIQAlAAB3NQEnNxc3NjYzMhYXFxYWFRQGBwcXBycBJzMBJwEBNycHFyc3F3gBZjo6THwFDwgIDgZeBQYGBXtMOTj+mm5OAUxM/rIBv2AlYCUl"
    "YCV4vgFmODhMfAUGBgVeBg4ICA8Fe045Ov6aUAFOTP60AUxgJWAlJWAlAAAAAQFAAPACaALQAAUAAGUnNxcHFwIw8PA4uLjw8PA4uLgAAAAAAQFAAPACaALQ"
    "AAUAAEEnNxcHJwH4uDjw8DgB4Lg48PA4AAAABABQAFADcANwAAoAHgAqADYAAGUyNjU0JiMVBxYWFyIuAjU0PgIzMh4CFRQOAicyNjU0JiMiBhUUFjMiJjU0"
    "NjMyFhUUBgHgZIyMZKojVzBTkmw/P2ySU1OSbD8/bJJThrq6hoa6uoaGurqGhrq68IxkZIzwqiEloD9sklNTkmw/P2ySU1OSbD9QuoaGurqGhrq6hoa6uoaG"
    "ugAABQB4AFADSAOYAAMABwAdACUALQAAQTUzFQMzNSMCLgI0PgIzMhYXNxcHFhYVFA4CNjY0JiIGFBYwJjQ2MhYUBgFo8KBQUCKDYjk5YoNKPnIyODg4Jig5"
    "YoMqpKTopKSkpOikpANIUFD+SPD90Dlig5SDYjkoJjg4ODJyPkqDYjlQpOikpOikpOikpOikAAAABgB4AHgDSANIAAcACwATABcAHwAjAABlNTMVIRUhFSU1"
    "MxUnNSM1MzUzFTc1IRUnNTMVMxUjFSU1IRUBuFABQP7A/nDwUKCgUFABkPBQoKD90AGQePBQUFBQUFCgUFBQ8FBQUKDwUFBQUFBQAAAAAAsAKAAoA5gDmAAH"
    "AA8AEwAXABsAHwAjACcAKwAvADcAAEA2NCYiBhQWBiY0NjIWFAYlIzUzBSM1MyU1MxUDNTMVASc3FwEnNxcDNxcHATcXBzYmNDYyFhQGAhJGRmRGRiF1daZ1"
    "df6VoKAC0KCg/iBQUFD++GU5YAG4YTVlm2E7ZP3YZTdh2UZGZEZGAWhGZEZGZEZQdaZ1daZ1oFBQUPCgoP0woKACYmE7ZP3YZTdhAetlOWD+SGE1Zc1GZEZG"
    "ZEYAAAADAHgAeANIA0gAFwApADsAAGUiJjU0NjMyFhcGBhUUFjMyNjcWFhUUBicyNjcGBiMiJjU0NjcGBhUUFjMiJjU0NjcGBhUUFjMyNjcGBgHgltLSlg4b"
    "DSkxflo3XB0CAtKWWIwgFCgUe60GBU5hpHR0pGFOBQatexQoFCCMeNKWltICAh1dNlp+MSkNGw6W0lBhTgUGrXsUKBQgjFh0pKR0WIwgFCgUe60GBU5hAAAA"
    "AAkAoACgAyADIAAHAA8AFwAfACcALwA3AD8ARwAAdiY0NjIWFAYyJjQ2MhYUBjImNDYyFhQGJCY0NjIWFAYyJjQ2MhYUBjImNDYyFhQGJCY0NjIWFAYyJjQ2"
    "MhYUBjImNDYyFhQGzy8vQi8vri8vQi8vri8vQi8v/d4vL0IvL64vL0IvL64vL0IvL/3eLy9CLy+uLy9CLy+uLy9CLy+gL0IvL0IvL0IvL0IvL0IvL0Iv8C9C"
    "Ly9CLy9CLy9CLy9CLy9CL/AvQi8vQi8vQi8vQi8vQi8vQi8AAAEAoACgAyADIAAIAABBFwcBARcHIRUBOeA5/sABQDngAecBuOA4AUABQDjgUAAAAAQAUABQ"
    "A3ADcAALAB8AKwA3AABBNxc3JzcnBycHFwcTIi4CNTQ+AjMyHgIVFA4CJzI2NTQmIyIGFRQWMyImNTQ2MzIWFRQGAVCQkDiQkDiQkDiQkMhTkmw/P2ySU1OS"
    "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"
    "STmqqjlJUKo5SaalSTo8qqk5SFBIOjlJUEg6qlCmSTmqqjlJpgAAAAAFAFAAoANwAyAADwAfAC8AMwA3AAB3IiY1ETQ2MyEyFhURFAYjJSEwMDERMDAxITAw"
    "MREwMDEwMDERMDAxITAwMREwMDElITUhFzkCoCEvLyECgCEvLyH9gAKA/YACgP6YAUD+wKCgLyEB4CEvLyH+ICEvUAHg/iAB4P4gyPB4AAIAUABQA3ADcAAd"
    "ACEAAGUiLgI1NDY3FwYGFRQWMzI2NTQmJzcWFhUUDgIDETMRAeBTkmw/PzY4LDG6hoa6MSw4Nj8/bJJ7UFA/bJJTVJE2OCx0Q4a6uoZDdCw4NpFUU5JsPwFo"
    "Abj+SAAAAAIAeAB4A0gDSAAQABoAAGUnBgYjIiY0NjMyFhUUBgcXJTI2NCYjIgYUFgMQ/B5OLG2Xl21tlxwY/P40S2lpS0tpaXj8GByX2peXbSxOHvzgaZZp"
    "aZZpAAAEAE4AUANyA3AAKQBTAF0AhwAAZScmJicHJzcmNDU0NDcnNxc2Njc3MxcWFhc3FwcWFBUUFAcXBycGBgcHJzM3NjY3FzcnNjY1NCYnNycHJiYnJyMH"
    "BgYHJwcXBgYVFBYXBxc3FhYXNzI2NCYjIgYUFhcnJiYnByc3JiY1NDY3JzcXNjY3NzMXFhYXNxcHFhYVFAYHFwcnBgYHBwFyEA0XC3duZwEBZ253CxgMENwQ"
    "DRcLd25nAQJnbnYLGAwQlk8OHzUWYydWBQQEBVYnYxY1Hw1PDh81FmMnVgUEBAVWJ2MWNR83OlJSOjtRURENHzUWYydWBQQEBVYnYxY1Hw5PDR81FmMnVgUE"
    "BAVWJ2MWNR8OUIAFDggyvk4HDQcHDQdOvjIIDgWAgAUOCDK+TgcNBwcNB06+MggOBYBQaggfFilEQQ4fEBAfDkFEKhcfCGpqCB8WKURADx4REB4PQUQqFx8I"
    "SlJ0UlJ0UrRqCB8XKkRBDx4QER4PQEQpFh8IamoIHxcqREEOHxAQHw5BRCkWHwhqAAIAUACgA3ADIAAIABEAAGUnNxcHIRUhFyUnNyE1ISc3FwEYyMg4ZwEf"
    "/uFnAVg4Z/7hAR9nOMigyMg5Z1BntzlnUGc5yAAAAAUAeABQA0gDcAAHAB8AKQAzAD0AAEAmNDYyFhQGByImNRE0NjMzNTMVITUzFTMyFhURFAYjJSEwMDER"
    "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"
    "L1ACMP3QAjD90AIwAAEAAAAC/S8AAAAAXw889QACA8AAAAAA5z0ZWwAAAADnPSi3//T/pQPMA8EAAAAGAAIAAQAAAAAAAQAABCD/oAAAA8D/9P/0A8wDwAAA"
    "AAAAAAAAAAAAAAAAAHADwADIA8AAKAPAAFADwADIA8AAOAPAAPADwAFAA8AAeAPAANwDwADcA8AA8APAAMgDwAEYA8AAOAPAAHgDwAB4A8AAyAPAAMgDwAB4"
    "A8AAeAPAAHgDwABQA8AAoAPAAFADwABQA8ABGAPAARgDwADIA8AAjAPAADgDwAAcA8AAHAPAAHgDwAB4A8AAeAPAAFADwAB4A8AAUAPAAHgDwABQA8AA8APA"
    "APADwAB4A8AAyAPAAPADwAAcA8AAUAPAAHgDwAFAA8ABQAPAAFADwAB4A8AAeAPAACgDwAB4A8AAoAPAAKADwABQA8AAmgPAAPADwADwA8AAeAPAAZADwACg"
    "A8AAAAPAAAADwAAoA8AAUAPAAPADwABQA8AAoAPAAFADwACgA8AAUAPAAFADwAB4A8AAoAPAACoDwACgA8AAUAPAAHgDwABQA8AAUAPAAFADwAB4A8AATgPA"
    "AFADwAB4A8AAeAPAAHgDwACgA8AAeAPAAHgDwAB4A8AAUAPAAHgDwAEYA8ABGAPAARgDwACgA8AAUAPAAKADwACgA8AAUAPAAKADwAEYA8AAeAPAAKADwABQ"
    "A8AAyAPAAHgDwAAAAAAAAAAAAFAAAACsAAABZAAAAfwAAAKwAAADAAAAAzAAAAOMAAADyAAABAQAAARAAAAEmAAABNwAAAWMAAAGDAAABkAAAAZsAAAGoAAA"
    "BywAAAe0AAAIMAAACLwAAAkEAAAJiAAAChgAAAqYAAAK2AAACygAAAuoAAAMBAAADMAAAA1oAAANuAAADlQAAA8AAAAPmAAAEBAAABCMAAARIAAAEgwAABIw"
    "AAASVAAAEwgAABPAAAAT+AAAFJQAABWwAAAWPAAAFmAAABaEAAAXIAAAF7AAABggAAAY5AAAGZQAABpsAAAanAAAG0QAABtoAAAbjAAAG7AAABv8AAAcaAAA"
    "HJgAAB0IAAAduAAAHkwAAB6QAAAe8AAAH0AAAB/EAAAgfAAAIRwAACF8AAAiFAAAIrQAACMwAAAjdAAAJCgAACTQAAAlNAAAJbAAACYwAAAmnAAAJvQAACiI"
    "AAAo0AAAKWwAACoYAAAqbAAAKsAAACvYAAAsrAAALTwAAC2oAAAu0AAALxwAAC9oAAAvtAAAMIwAADEIAAAxqAAAMkwAADOMAAAz/AAANDQAADTsAAA1oAAA"
    "NmAAADa4AAA3KAAANygAAQAAAHABYwAiAAAAAAABAAAAAAAAAAAAAAAAAAAAAAAAABYBDgADAAEECQAAAGACAgADAAEECQABAEABwgADAAEECQACAA4BtAAD"
    "AAEECQADAGABVAADAAEECQAEAFABBAADAAEECQAFABoA6gADAAEECQAGAEoAoAADAAEECQAIAAwAlAADAAEECQAQAEABwgADAAEECQARAA4BtAADAAEECQEA"
    "AAgAjAADAAEECQEBAAoAggADAAEECQECABgAagADAAEECQEDAAwAXgADAAEECQEEAAgAVgADAAEECQEFABQAQgADAAEECQEGAAoAOAADAAEECQEHAAwALAAD"
    "AAEECQEIABAAHAADAAEECQEJAAgAFAADAAEECQEKAAwACAADAAEECQELAAgAAAAyADQAcAB0AE4AbwByAG0AYQBsAEIAbwBsAGQAUwBlAG0AaQBCAG8AbABk"
    "AE0AZQBkAGkAdQBtAEwAaQBnAGgAdABFAHgAdAByAGEATABpAGcAaAB0AFQAaABpAG4AVwBlAGkAZwBoAHQATwBwAHQAaQBjAGEAbAAgAFMAaQB6AGUARwBy"
    "AGEAZABlAEYAaQBsAGwARwBvAG8AZwBsAGUATQBhAHQAZQByAGkAYQBsAFMAeQBtAGIAbwBsAHMATwB1AHQAbABpAG4AZQBkAEYAaQBsAGwAZQBkAC0AUgBl"
    "AGcAdQBsAGEAcgBWAGUAcgBzAGkAbwBuACAAMgAuADkAOAA5AE0AYQB0AGUAcgBpAGEAbAAgAFMAeQBtAGIAbwBsAHMAIABPAHUAdABsAGkAbgBlAGQAIABG"
    "AGkAbABsAGUAZAAgAFIAZQBnAHUAbABhAHIAMgAuADkAOAA5ADsARwBPAE8ARwA7AE0AYQB0AGUAcgBpAGEAbABTAHkAbQBiAG8AbABzAE8AdQB0AGwAaQBu"
    "AGUAZABGAGkAbABsAGUAZAAtAFIAZQBnAHUAbABhAHIAUgBlAGcAdQBsAGEAcgBNAGEAdABlAHIAaQBhAGwAIABTAHkAbQBiAG8AbABzACAATwB1AHQAbABp"
    "AG4AZQBkACAARgBpAGwAbABlAGQAQwBvAHAAeQByAGkAZwBoAHQAIAAyADAAMgA2ACAARwBvAG8AZwBsAGUAIABMAEwAQwAuACAAIABBAGwAbAAgAFIAaQBn"
    "AGgAdABzACAAUgBlAHMAZQByAHYAZQBkAC4AAwAAAAAAAAAAAAAAAAABAAAAAAAAAAAAAAAAAAAAAA=="
    ;
static const char kIconFont4[] =
    "AAEAAAAKAIAAAwAgT1MvMmFVZokAAACsAAAAYGNtYXB+IY5aAAABDAAAA5xnbHlmvFk9+AAABKgAAC5gaGVhZDFDg3sAADMIAAAANmhoZWEH1AdzAAAzQAAA"
    "ACRobXR4pAA8/wAAM2QAAAHAbG9jYQAJ3sAAADUkAAABxG1heHAAkwFkAAA26AAAACBuYW1lSh+ETgAANwgAAAMMcG9zdAADAAEAADoUAAAAIAAEA8ABkAAF"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABQoBAwECAgICAgAAAAEQAAAAAAAAAAAAAABHT09HAMAADf//BCD/oAAABCYAWwAAAAEAAAAAA8ADwAAAACAAKwAA"
    "AAEAAwABAAAADAAEA5AAAADgAIAABgBgACDgAuAZ4CngK+A04DfgQuBE4EXgR+BN4E7gT+BQ4LjhReFM4U3hT+FQ4VzhZuFs4ZLho+Gk4afhqOGp4azhreG4"
    "4bzhveH54o7jDOMQ4xLjE+MW4yLjLeOh46vjt+O45AjkCeQi5CXkKeUY5Rzlw+XE5cnlyuXO5c/l0OXU5djmPuZI5l/mlOaq5rHn9Of35/joNuhs6HHocuh3"
    "6I3ojuiV6J/oquis6LbouOjU6N/psOm66gvqNepf6y/rjuvM69Tr2evd7BrvW+9e7+/wRfBT8PvxS/T+96P30vfk//8AAAAg4ALgGeAp4CvgNOA34ELgROBF"
    "4EfgTeBO4E/gUOC44UXhTOFN4U/hUOFc4WbhbOGS4aPhpOGn4ajhqeGs4a3huOG84b3h+eKO4wzjEOMS4xPjFuMi4y3joeOr47fjuOQI5AnkIuQl5CnlGOUc"
    "5cPlxOXJ5crlzuXP5dDl1OXY5j7mSOZf5pTmquax5/Tn9+f46DbobOhx6HLod+iN6I7oleif6KrorOi26Ljo1Ojf6bDpuuoL6jXqX+sv647rzOvU69nr3ewa"
    "71vvXu/v8EXwU/D78Uv0/vej99L35P//AE8f/x/pH9of2R/RH88fxR/EH8Qfwx++H74fvh++H1ceyx7FHsUexB7EHrkesB6rHoYedh52HnQedB50HnIech5o"
    "HmUeZR4qHZYdGR0WHRUdFR0THQgc/hyLHIIcdxx3HCgcKBwQHA4cCxsdGxoadBp0GnAacBptGm0abRpqGmcaAhn5GeMZrxmaGZQYUhhQGFAYExfeF9oX2hfW"
    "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"
    "AjY2NCYiBhQWEjgGAWjwoFBQIoNiOTlig0o+cjI4ODgmKDligyqkpOikpHQDSFBQ/kjw/dA5YoOUg2I5KCY4ODgycj5Kg2I5UKTopKTopAEYAAAAAAYAeAB4"
    "A0gDSAAHAAsAEwAXAB8AIwAAZTUzFSEVIRUlNTMVJzUjNTM1MxU3NSEVJzUzFTMVIxUlNSEVAbhQAUD+wP5w8FCgoFBQAZDwUKCg/dABkHjwUFBQUFBQoFBQ"
    "UPBQUFCg8FBQUFBQUAAAAAALACgAKAOYA5gABwAPABMAFwAbAB8AIwAnACsALwA3AABANjQmIgYUFgYmNDYyFhQGJSM1MwUjNTMlNTMVAzUzFQEnNxcBJzcX"
    "AzcXBwE3FwcAOAYCEkZGZEZGIXV1pnV1/pWgoALQoKD+IFBQUP74ZTlgAbhhNWWbYTtk/dhlN2EBCwFoRmRGRmRGUHWmdXWmdaBQUFDwoKD9MKCgAmJhO2T9"
    "2GU3YQHrZTlg/khhNWUBRQADAHgAeANIA0gAFwApADsAAGUiJjU0NjMyFhcGBhUUFjMyNjcWFhUUBicyNjcGBiMiJjU0NjcGBhUUFhMwMDEwMDEwMDEwMDEw"
    "MDEwMAHgltLSlg4bDSkxflo3XB0CAtKWWIwgFCgUe60GBU5hpGp40paW0gICHV02Wn4xKQ0bDpbSUGFOBQatexQoFCCMWHSkAQ4ACQCgAKADIAMgAAcADwAX"
    "AB8AJwAvADcAPwBHAAB2JjQ2MhYUBjImNDYyFhQGMiY0NjIWFAYkJjQ2MhYUBjImNDYyFhQGMiY0NjIWFAYkJjQ2MhYUBjImNDYyFhQGMiY0NjIWFAbPLy9C"
    "Ly+uLy9CLy+uLy9CLy/93i8vQi8vri8vQi8vri8vQi8v/d4vL0IvL64vL0IvL64vL0IvL6AvQi8vQi8vQi8vQi8vQi8vQi/wL0IvL0IvL0IvL0IvL0IvL0Iv"
    "8C9CLy9CLy9CLy9CLy9CLy9CLwAAAQCgAKADIAMgAAgAAEEXBwEBFwchFQE54Dn+wAFAOeAB5wG44DgBQAFAOOBQAAAABABQAFADcANwAAsAHwArADcAAEE3"
    "FzcnNycHJwcXBxMiLgI1ND4CMzIeAhUUDgInMjY1NCYjIgYVFBYTMDAxMDAxMDAxMDABUJCQOJCQOJCQOJCQyFOSbD8/bJJTU5JsPz9sklOGurqGhrq6hgEY"
    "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"
    "hBstOkQbWlr5C0QZLxESEEQRFCoqc2sAAAQAoABQA0gDcAAGABUAMQA5AABlIiY1MxQGAzEwMDEwMDEwMDEwMDExATUzETQ2NzUzFQYGFyYmIyIGFREhERYW"
    "MxUzFQImNDYyFhQGAeAhL6AvIf7AUGRQeAsKAQoTC0JeAUASKRVQgkZGZEZGUC8hIS8BpP7UUAEYU4EUWEkWLhgCA15C/ugBAQgJ8FABkEZkRkZkRgAABgBQ"
    "AHgDcANIAAMABwALAA8AEwAvAABTMzUjFzM1IxczNSMBIREhERExERc1IxEzNTMVMzUzFTM1MxUzESMVIzUjFSM1IxXwUFDIUFDIUFD+IAKA/YAoeHhQoFCg"
    "UHh4UKBQoAFo8PDw8PD+wAGQ/nABkP5woFACMFBQUFBQUP3QUFBQUFAAAAQAyABQA3AC+AALABEAFwAdAABlNSM1MzUzFTMVIxUlNTMVMxUDNTMVIxUhNSM1"
    "MxUCqHh4UHh4/dBQeMjIeAGQeMhQeFB4eFB4eMh4UAFoyFB4eFDIAAAEAHgAeANIA0gAAwAHAAsADwAAdzMRIxMhESEDIzEzBxEhEch4eMgBaP6YUHh4yALQ"
    "yAIw/dACMP3QUALQ/TAAAQAAAAL9LwAAAABfDzz1AAIDwAAAAADnPRlbAAAAAOc9KLf/1P+lA90D2QAAAAYAAgABAAAAAAABAAAEIP+gAAADwP/U/+MD3QPA"
    "AAAAAAAAAAAAAAAAAAAAcAPAAMgDwAAoA8AAUAPAAMgDwAA4A8AAyAPAAUADwAB4A8AA3APAANwDwADwA8AAyAPAARgDwAA4A8AAeAPAAHgDwADIA8AAyAPA"
    "AHgDwAB4A8AAeAPAAFADwACgA8AAUAPAAFADwAEYA8ABGAPAAMgDwACMA8AAOAPAABwDwAAcA8AAeAPAAHgDwAB4A8AAUAPAAHgDwABQA8AAeAPAAFADwADw"
    "A8AA8APAAHgDwADIA8AA8APAABwDwABQA8AAeAPAAUADwAFAA8AAUAPAAHgDwAB4A8AAKAPAAHgDwACgA8AAoAPAAFADwACaA8AA8APAAPADwAB4A8ABkAPA"
    "AKADwAAAA8AAAAPAACgDwABQA8AA8APAAFADwACgA8AAUAPAAKADwABQA8AAUAPAAHgDwACgA8AAKgPAAKADwABQA8AAeAPAAFADwABQA8AAUAPAAHgDwABO"
    "A8AAUAPAAHgDwAB4A8AAeAPAAKADwAB4A8AAeAPAAHgDwABQA8AAeAPAARgDwAEYA8ABGAPAAI8DwABQA8AAoAPAAKADwABQA8AAoAPAARgDwABWA8AAoAPA"
    "AFADwADIA8AAeAPAAAAAAAAAAAAAUAAAAKQAAAFMAAAB1AAAAngAAALQAAAC/AAAA1gAAAOQAAADyAAABAAAAARQAAAEiAAABSwAAAWkAAAF2AAABgQAAAY4"
    "AAAGhAAABuAAAAcwAAAHsAAAB/gAAAhgAAAI5AAACUAAAAlkAAAJtAAACjQAAAqQAAALGAAAC7AAAAwAAAAMeAAADRAAAA2QAAAOCAAADlAAAA7IAAAPfAAA"
    "D6AAAA/EAAAQTAAAENAAABEIAAARhAAAEoQAABLsAAATEAAAEzQAABPEAAAUSAAAFLgAABVsAAAWAAAAFtgAABcIAAAXoAAAF8QAABfoAAAYDAAAGFgAABjE"
    "AAAY9AAAGWgAABoUAAAalAAAGtgAABssAAAbfAAAG+gAAByEAAAdCAAAHWgAAB3wAAAegAAAHtwAAB8gAAAfnAAAIDgAACCAAAAg/AAAIVAAACG8AAAiFAAA"
    "I1QAACOcAAAkBAAAJJgAACTYAAAlIAAAJegAACaEAAAnCAAAJ1QAACfkAAAoFAAAKEQAACh0AAApAAAAKUQAACnMAAAqYAAAK3AAACvgAAAsGAAALKgAAC1A"
    "AAAtyAAALiAAAC5gAAAuYAABAAAAcAFjACIAAAAAAAEAAAAAAAAAAAAAAAAAAAAAAAAAFAD2AAMAAQQJAAAAYAG2AAMAAQQJAAEALAGKAAMAAQQJAAIADgF8"
    "AAMAAQQJAAMATgEuAAMAAQQJAAQAPADyAAMAAQQJAAUAGgDYAAMAAQQJAAYAOACgAAMAAQQJAAgADACUAAMAAQQJAQAACACMAAMAAQQJAQEACgCCAAMAAQQJ"
    "AQIAGABqAAMAAQQJAQMADABeAAMAAQQJAQQACABWAAMAAQQJAQUAFABCAAMAAQQJAQYACgA4AAMAAQQJAQcADAAsAAMAAQQJAQgAEAAcAAMAAQQJAQkACAAU"
    "AAMAAQQJAQoADAAIAAMAAQQJAQsACAAAADIANABwAHQATgBvAHIAbQBhAGwAQgBvAGwAZABTAGUAbQBpAEIAbwBsAGQATQBlAGQAaQB1AG0ATABpAGcAaAB0"
    "AEUAeAB0AHIAYQBMAGkAZwBoAHQAVABoAGkAbgBXAGUAaQBnAGgAdABPAHAAdABpAGMAYQBsACAAUwBpAHoAZQBHAHIAYQBkAGUARgBpAGwAbABHAG8AbwBn"
    "AGwAZQBNAGEAdABlAHIAaQBhAGwAUwB5AG0AYgBvAGwAcwBTAGgAYQByAHAALQBSAGUAZwB1AGwAYQByAFYAZQByAHMAaQBvAG4AIAAyAC4AOQA4ADkATQBh"
    "AHQAZQByAGkAYQBsACAAUwB5AG0AYgBvAGwAcwAgAFMAaABhAHIAcAAgAFIAZQBnAHUAbABhAHIAMgAuADkAOAA5ADsARwBPAE8ARwA7AE0AYQB0AGUAcgBp"
    "AGEAbABTAHkAbQBiAG8AbABzAFMAaABhAHIAcAAtAFIAZQBnAHUAbABhAHIAUgBlAGcAdQBsAGEAcgBNAGEAdABlAHIAaQBhAGwAIABTAHkAbQBiAG8AbABz"
    "ACAAUwBoAGEAcgBwAEMAbwBwAHkAcgBpAGcAaAB0ACAAMgAwADIANgAgAEcAbwBvAGcAbABlACAATABMAEMALgAgACAAQQBsAGwAIABSAGkAZwBoAHQAcwAg"
    "AFIAZQBzAGUAcgB2AGUAZAAuAAMAAAAAAAAAAAAAAAAAAQAAAAAAAAAAAAAAAAAAAAA="
    ;
static const char kIconFont5[] =
    "AAEAAAAKAIAAAwAgT1MvMmFVZokAAACsAAAAYGNtYXB+IY5aAAABDAAAA5xnbHlmByjcoQAABKgAADHAaGVhZDFNg3sAADZoAAAANmhoZWEH3gdzAAA2oAAA"
    "ACRobXR4pAA9JwAANsQAAAHAbG9jYQAKkVAAADiEAAABxG1heHAAkwFkAAA6SAAAACBuYW1lU7+RAwAAOmgAAANYcG9zdAADAAEAAD3AAAAAIAAEA8ABkAAF"
    "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABQoBAwECAgICAgAAAAEQAAAAAAAAAAAAAABHT09HAMAADf//BCD/oAAABCYAWwAAAAEAAAAAA8ADwAAAACAAKwAA"
    "AAEAAwABAAAADAAEA5AAAADgAIAABgBgACDgAuAZ4CngK+A04DfgQuBE4EXgR+BN4E7gT+BQ4LjhReFM4U3hT+FQ4VzhZuFs4ZLho+Gk4afhqOGp4azhreG4"
    "4bzhveH54o7jDOMQ4xLjE+MW4yLjLeOh46vjt+O45AjkCeQi5CXkKeUY5Rzlw+XE5cnlyuXO5c/l0OXU5djmPuZI5l/mlOaq5rHn9Of35/joNuhs6HHocuh3"
    "6I3ojuiV6J/oquis6LbouOjU6N/psOm66gvqNepf6y/rjuvM69Tr2evd7BrvW+9e7+/wRfBT8PvxS/T+96P30vfk//8AAAAg4ALgGeAp4CvgNOA34ELgROBF"
    "4EfgTeBO4E/gUOC44UXhTOFN4U/hUOFc4WbhbOGS4aPhpOGn4ajhqeGs4a3huOG84b3h+eKO4wzjEOMS4xPjFuMi4y3joeOr47fjuOQI5AnkIuQl5CnlGOUc"
    "5cPlxOXJ5crlzuXP5dDl1OXY5j7mSOZf5pTmquax5/Tn9+f46DbobOhx6HLod+iN6I7oleif6KrorOi26Ljo1Ojf6bDpuuoL6jXqX+sv647rzOvU69nr3ewa"
    "71vvXu/v8EXwU/D78Uv0/vej99L35P//AE8f/x/pH9of2R/RH88fxR/EH8Qfwx++H74fvh++H1ceyx7FHsUexB7EHrkesB6rHoYedh52HnQedB50HnIech5o"
    "HmUeZR4qHZYdGR0WHRUdFR0THQgc/hyLHIIcdxx3HCgcKBwQHA4cCxsdGxoadBp0GnAacBptGm0abRpqGmcaAhn5GeMZrxmaGZQYUhhQGFAYExfeF9oX2hfW"
    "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"
    "u4WFu7uFhbsAAwEYAFADIANwAAUADwAhAABlNSM3FTMFETMVBgYVFBYXBxEzNTMVMxEiBgc1IxEzFhYXApRkjGT+SPBGWgcHrnigeBUoE/BeCBcQUHjIeHgC"
    "MP4Ze04VKBNQAtBQUP7ABwf+/dAXKBEAAAAAAQEYAFACqANwAAcAAGURMzUzFTMRARh4oHhQAtBQUP0wAAAAAwDIAFACxANwAA0AEAATAABlEQcnNyc3FxEz"
    "FwcXBxM3JxE3JwG4uDjg4Di4KOSsrOQoTExMTFABMLg44OA4uAEw5Kys5AHwTEr+FEpMAAAFAIwAUAM0A3AADQAQABMAGwAjAABlEQcnNyc3FxEzFwcXBxM3"
    "JxE3JyQmNDYyFhQGICY0NjIWFAYBuLg44OA4uCjkrKzkKExMTEz+pyMjMiMjAf4jIzIjI1ABMLg44OA4uAEw5Kys5AHwTEr+FEpMJCMyIyMyIyMyIyMyIwAA"
    "AAMAOAA4A1ADcAAKAA0AFgAAZScHIxEHJzcBNwElNyc3JzcnFSc1MxcDGKiQKLg4xP6sOALg/rguLiw4WExQKOQ4qJABMLg4xAFUOP0gei4utjhYSq5Q+OQA"
    "AAAABQAcABwDpAOkAA8AFwAfAC8APwAAZScjNSc3NTM3FzMVFwcVIyY2NCYiBhQWNiY0NjIWFAYHNzM1Nyc1IycHIxUHFxUzFycjNSc3NTM3FzMVFwcVIwHg"
    "hrqEhLqGhrqEhLozdXWmdXUhRkZkRkYyZIxkZIxkZIxkZIxkZIxkZIxkZIxkZIwchLqGhrqEhLqGhrp4daZ1daZ1UEZkRkZkRtxkjGRkjGRkjGRkjGRkjGRk"
    "jGRkjGRkjAAAAAAFABwAHAOkA6QADwAXAB8ALwA3AABlJyM1Jzc1MzcXMxUXBxUjJjY0JiIGFBY2JjQ2MhYUBgc3MzU3JzUjJwcjFQcXFTM2NjQmIgYUFgHg"
    "hrqEhLqGhrqEhLozdXWmdXUhRkZkRkYyZIxkZIxkZIxkZIyWRkZkRkYchLqGhrqEhLqGhrp4daZ1daZ1UEZkRkZkRtxkjGRkjGRkjGRkjHhGZEZGZEYAAAAF"
    "AHgAUANIA3AAAwAHAAsADwATAABlETMRFxEzEQE1MxUFETMRNzUzFQEYUFBQ/nBQAZBQUFDwAeD+IKADIPzgAUCgoKAB4P4goKCgAAAAAAYAeAB4A0gDSAAF"
    "AAsAEAAWABwAJAAAdxEzFTMVMzUzNTMRJTcXNxclESEVIxUhNSM1IREmJjQ2MhYUBnhQ8FDwUP2oeFp4lv2oAUDwAjDwAUD2IiI0IiJ4AUDwUFDw/sCgoHig"
    "yPABQFDw8FD+wCgiNCIiNCIAAAwAeAB4A3wDfAADAAcACwAPABMAFwAbAB8AIwAnACsALwAAQSc3FwURIRETESERIREhEQMzNSMFNycHEzM1IwUzNSM1NTMV"
    "BSc3FwE1MxUzNTMVApri4uL8/AFAUAFA/TABQPCgoAHTcXFxLqCg/nCgoKABM3Fxcf28oPCgAbji4uKSAUD+wP5wAUD+wAFA/sAB4KDQcXFx/i+goKDwoKAw"
    "cXFx/i+goKCgAAADAFAAUANwA3AAEAAfAC4AAGUiLgI1NDY3BhYXFhY3BgYnMjY3JiYnJiYnBgYVFBYzIiY1NDY3FhYXFhYXBgYB5FSTbUC6kBI6R0e9Yxrg"
    "kliWK1aaPT1IB01XvYeHvVdNB0g9PZpWK5ZQQG2TVJLfG2O9R0c6EpC6UFhNCEc9PZpWK5dYh729h1iXK1aaPT1HCE1YAAAAAAIAeAB4A0gDSAAiACgAAGUi"
    "JiczFhYzMjY1NCYjIgYHMxUjNTMVNjYzMh4CFRQOAjcnNTMVFwHgis0PUg6daXWjo3VFeClu8FAzk1JLg2E5OWGDJZhQgHi3iWiIo3V1o0A4UPBeQEY5YYNL"
    "S4NhOcCY2LiAAAAAAAMAUAB4A3ADSAALAA8AEwAAZTUzNSERIREhFTMVJSERIRERIREBQFD+wAMg/sBQ/iACgP2AAoB4UFACMP3QUFDwAZD+cAGQ/nAAAAAF"
    "AHgAeANIA0gAGAAcACAAJAAoAABlIxE0PgIzMh4CFREjETM1NCYiBhUVMwcjFTMlFTM1IRUjNSEzFSMBaPA5YYNLS4NhOfCgo+qjoFBQUAGQUP4gUAHgUFB4"
    "AWhLg2E5OWGDS/6YAUAodaOjdShQoKCgoKCgoAAOAFAAyANwAvgAAwAHAAsADwATABcAGwAfACMAJwArAC8AMwA3AAB3ESERJSERIRMhNSEnMzUjFzM1Ixcz"
    "NSMXMzUjFzM1IyUzNSMXMzUjFzM1IxczNSMXMzUjAREhEVADIP0wAoD9gKABQP7AeFBQeFBQeFBQeFBQeFBQ/iBQUHhQUHhQUHhQUHhQUP34AoDIAjD90FAB"
    "kP6YUChQUFBQUFBQUFAoUFBQUFBQUFBQ/pgBkP5wAAAAAQDwAVgC0AKAAAUAAEEnNxc3FwHg8Di4uDgBWPA4uLg4AAAAAQDwAVgC0AKAAAUAAEEHJzcXBwHg"
    "uDjw8DgCELg48PA4AAAABQB4AHgDSANIAAMABwArAC8AMwAAQTUzFSczNSMDNSM1IzUzNSM1MzUzNTMVMzUzFTMVMxUjFTMVIxUjFSM1IxU3ESERNzUzFQFo"
    "8KBQUFCgUFBQUKBQUFCgUFBQUKBQUPD+cKBQAWjw8FBQ/nBQoFBQUKBQUFBQoFBQUKBQUFCgAZD+cKBQUAAAAAAGAMgAUAL4A3AAAwAHAA8AFwAfACkAAGUh"
    "ESEDESEREjY0JiIGFBYSNjQmIgYUFjYmNDYyFhQGAyEwMRExITAxEQL4/dACMFD+cOkvL0IvL2NeXoReXiEvL0IvL+kBkP5wUAMg/TACgP2AAbgvQi8vQi/+"
    "cF6EXl6EXlAvQi8vQi8CCP2AAoAAAQDwAHgC0ANIAA4AAGQmNDYzMhYXETMVIxEUBgFOXl5CFycS8KBeeF6EXgsLAaag/nBCXgAAAAAEABwAHAOkA6QADwAV"
    "ACUANQAAZScjNSc3NTM3FzMVFwcVIycyNjQmIxE3MzU3JzUjJwcjFQcXFTMXJyM1Jzc1MzcXMxUXBxUjAeCGuoSEuoaGuoSEuoZTdXVTZIxkZIxkZIxkZIxk"
    "ZIxkZIxkZIxkZIwchLqGhrqEhLqGhrp4daZ1/eRkjGRkjGRkjGRkjGRkjGRkjGRkjGRkjAAHAFAAUANwA3AAGwAxADkAQQBJAFEAZwAAZSIuAjU0PgIzMh4C"
    "FRQGIyMiBhUUFhUUBiciJjU0NjMyFhUUBiMjIgYVFBYVFAYCNjQmIgYUFjY2NCYiBhQWMjY0JiIGFBYWNjQmIgYUFgMyNjU0JjU0NjMzMjY1NCYjIgYVFBYB"
    "4FKSbT9Bb5RUUI5rP4xkSgkHHjcthbvAiH+5XkJGKjoeC8siIjQiIqwiIjQiIvwiIjQiIqwiIjQiIsIJCx46KkZCXrl/iMC7UD9tklJTkmw/N2GFTXN7CgYM"
    "LR0yMFC7hYa6oXlRTTIqJiYOCAoBGCI0IiI0IqAiNCIiNCIiNCIiNCKgIjQiIjQi/ugKCA4mJioyTVF5obqGhbsAAAQAeAB4A1gDWAAMABEAFQAZAAB3NQEn"
    "Nxc3FwcXBycBJzMBJwEBNycHFyc3F3gBZjo6TJiWl0w5OP6abk4BTEz+sgG/YCVgJSVgJXi+AWY4OEyYlpdOOTr+mlABTkz+tAFMYCVgJSVgJQAAAAEBQADw"
    "AmgC0AAFAABlJzcXBxcCMPDwOLi48PDwOLi4AAAAAAEBQADwAmgC0AAFAABBJzcXBycB+Lg48PA4AeC4OPDwOAAAAAQAUABQA3ADcAAKAB4AKgA2AABlMjY1"
    "NCYjFQcWFhciLgI1ND4CMzIeAhUUDgInMjY1NCYjIgYVFBYzIiY1NDYzMhYVFAYB4GSMjGSqI1cwU5JsPz9sklNTkmw/P2ySU4a6uoaGurqGhrq6hoa6uvCM"
    "ZGSM8KohJaA/bJJTU5JsPz9sklNTkmw/ULqGhrq6hoa6uoaGurqGhroAAAUAeABQA0gDmAADAAcAHQAlAC0AAEE1MxUDMzUjAi4CND4CMzIWFzcXBxYWFRQO"
    "AjY2NCYiBhQWMCY0NjIWFAYBaPCgUFAig2I5OWKDSj5yMjg4OCYoOWKDKqSk6KSkpKTopKQDSFBQ/kjw/dA5YoOUg2I5KCY4ODgycj5Kg2I5UKTopKTopKTo"
    "pKTopAAAAAYAeAB4A0gDSAAHAAsAEwAXAB8AIwAAZTUzFSEVIRUlNTMVJzUjNTM1MxU3NSEVJzUzFTMVIxUlNSEVAbhQAUD+wP5w8FCgoFBQAZDwUKCg/dAB"
    "kHjwUFBQUFBQoFBQUPBQUFCg8FBQUFBQUAAAAAALACgAKAOYA5gABwAPABMAFwAbAB8AIwAnACsALwA3AABANjQmIgYUFgYmNDYyFhQGJSM1MwUjNTMlNTMV"
    "AzUzFQEnNxcBJzcXAzcXBwE3Fwc2JjQ2MhYUBgISRkZkRkYhdXWmdXX+laCgAtCgoP4gUFBQ/vhlOWABuGE1ZZthO2T92GU3YdlGRmRGRgFoRmRGRmRGUHWm"
    "dXWmdaBQUFDwoKD9MKCgAmJhO2T92GU3YQHrZTlg/khhNWXNRmRGRmRGAAAAAwB4AHgDSANIABcAKQA7AABlIiY1NDYzMhYXBgYVFBYzMjY3FhYVFAYnMjY3"
    "BgYjIiY1NDY3BgYVFBYzIiY1NDY3BgYVFBYzMjY3BgYB4JbS0pYOGw0pMX5aN1wdAgLSlliMIBQoFHutBgVOYaR0dKRhTgUGrXsUKBQgjHjSlpbSAgIdXTZa"
    "fjEpDRsOltJQYU4FBq17FCgUIIxYdKSkdFiMIBQoFHutBgVOYQAAAAAJAKAAoAMgAyAABwAPABcAHwAnAC8ANwA/AEcAAHYmNDYyFhQGMiY0NjIWFAYyJjQ2"
    "MhYUBiQmNDYyFhQGMiY0NjIWFAYyJjQ2MhYUBiQmNDYyFhQGMiY0NjIWFAYyJjQ2MhYUBs8vL0IvL64vL0IvL64vL0IvL/3eLy9CLy+uLy9CLy+uLy9CLy/9"
    "3i8vQi8vri8vQi8vri8vQi8voC9CLy9CLy9CLy9CLy9CLy9CL/AvQi8vQi8vQi8vQi8vQi8vQi/wL0IvL0IvL0IvL0IvL0IvL0IvAAABAKAAoAMgAyAACAAA"
    "QRcHAQEXByEVATngOf7AAUA54AHnAbjgOAFAAUA44FAAAAAEAFAAUANwA3AACwAfACsANwAAQTcXNyc3JwcnBxcHEyIuAjU0PgIzMh4CFRQOAicyNjU0JiMi"
    "BhUUFjMiJjU0NjMyFhUUBgFQkJA4kJA4kJA4kJDIU5JsPz9sklNTkmw/P2ySU4a6uoaGurqGhrq6hoa6ugEYkJA4kJA4kJA4kJD/AD9sklNTkmw/P2ySU1OS"
    "bD9QuoaGurqGhrq6hoa6uoaGugAAAAABAJoA8AMmAtEABQAAZSc3FwEXAX7kOasBbznw5DmrAW85AAABAPABWQLQAoEABQAAQSc3FwcnASg48PA4uAFZOPDw"
    "OLgAAAABAPABWQLQAoEABQAAQSc3FzcXAeDwOLi4OAFZ8Di4uDgAAAAEAHgAeANIA0gABQALABEAFwAAdzUzFTMVITUzNTMVATUzFSMVITUjNTMVeFB4AUB4"
    "UP0wyHgCMHjIeMh4UFB4yAIIyFB4eFDIAAAAAwGQAKACMAMgAAsAFwAjAABlIiY1NDYzMhYVFAYnIiY1NDYzMhYVFAYnIiY1NDYzMhYVFAYB4CEvLyEhLy8h"
    "IS8vISEvLyEhLy8hIS8voC8hIS8vISEv8C8hIS8vISEv8C8hIS8vISEvAAAAAQCgAKADIAMgAAgAAGURBycBAQcnEQG44DgBQAFAOOCgAefgOQFA/sA54P4Z"
    "AAAAAwAAAHgDwAMgAAwAGAAgAABTJzY2MzIWFwcmJiIGJyc2NiAWFwcmJiIGASc2NjMyFhf+VD6gWFihPVQtdYB111Rf+QEQ+V9UT83gzQE9jRxJKChJHAFa"
    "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"
    "MDEWFhcRBTUzETQ2NzUzFQYGFyYmIyIGFREhERYWMxUzFQImNDYyFhQGAeAhL6AvwV5CCxMKAkI0/iBQZFB4CwoBChMLQl4BQBIpFVCCRkZkRkZQLyEhL8gB"
    "GEJeAwI8Xxf+/1BQARhTgRRYSRYuGAIDXkL+6AEBCAnwUAGQRmRGRmRGAAYAUAB4A3ADSAADAAcACwAPABMALwAAUzM1IxczNSMXMzUjASERIRERIREFNSMR"
    "MzUzFTM1MxUzNTMVMxEjFSM1IxUjNSMV8FBQyFBQyFBQ/iACgP2AAoD9qHh4UKBQoFB4eFCgUKABaPDw8PDw/sABkP5wAZD+cKBQAjBQUFBQUFD90FBQUFBQ"
    "AAAABADIAFADcAL4AAsAEQAXAB0AAGU1IzUzNTMVMxUjFSU1MxUzFQM1MxUjFSE1IzUzFQKoeHhQeHj90FB4yMh4AZB4yFB4UHh4UHh4yHhQAWjIUHh4UMgA"
    "AAQAeAB4A0gDSAADAAcACwAPAAB3MxEjEyERIQMjETMDESERyHh4yAFo/phQeHjIAtDIAjD90AIw/dACMP2AAtD9MAAAAQAAAAL9LwAAAABfDzz1AAIDwAAA"
    "AADnPRlbAAAAAOc9KLf/3v+lA90D2QAAAAYAAgABAAAAAAABAAAEIP+gAAADwP/e/+MD3QPAAAAAAAAAAAAAAAAAAAAAcAPAAMgDwAAoA8AAUAPAAMgDwAA4"
    "A8AA8APAAUADwAB4A8AA3APAANwDwADwA8AAyAPAARgDwAA4A8AAeAPAAHgDwADIA8AAyAPAAHgDwAB4A8AAeAPAAFADwACgA8AAUAPAAFADwAEYA8ABGAPA"
    "AMgDwACMA8AAOAPAABwDwAAcA8AAeAPAAHgDwAB4A8AAUAPAAHgDwABQA8AAeAPAAFADwADwA8AA8APAAHgDwADIA8AA8APAABwDwABQA8AAeAPAAUADwAFA"
    "A8AAUAPAAHgDwAB4A8AAKAPAAHgDwACgA8AAoAPAAFADwACaA8AA8APAAPADwAB4A8ABkAPAAKADwAAAA8AAAAPAACgDwABQA8AA8APAAFADwACgA8AAUAPA"
    "AKADwABQA8AAUAPAAHgDwACgA8AAKgPAAKADwABQA8AAeAPAAFADwABQA8AAUAPAAHgDwABOA8AAUAPAAHgDwAB4A8AAeAPAAKADwAB4A8AAeAPAAHgDwABQ"
    "A8AAeAPAARgDwAEYA8ABGAPAAI8DwABQA8AAoAPAAKADwABQA8AAoAPAARgDwABWA8AAoAPAAFADwADIA8AAeAPAAAAAAAAAAAAAUAAAAKwAAAFkAAAB/AAA"
    "ArAAAAMAAAADMAAAA4wAAAPIAAAEBAAABEAAAASYAAAE3AAABYwAAAYMAAAGQAAABmwAAAagAAAG7AAAB0gAAAekAAAIMAAACHgAAAjgAAAJcAAACdwAAAoA"
    "AAAKUAAACtAAAAssAAAL6AAADJAAAAzgAAANWAAADgQAAA6cAAAPFAAAD2AAAA/YAAAQkAAAELQAABDYAAARZAAAEewAABIkAAASwAAAE9wAABRIAAAUbAAA"
    "FJAAABUsAAAVvAAAFiwAABbwAAAXoAAAGHgAABioAAAZUAAAGXQAABmYAAAZvAAAGggAABp0AAAapAAAGxgAABvEAAAcWAAAHJwAABz8AAAdTAAAHcgAAB5w"
    "AAAfBAAAH2QAAB/8AAAgnAAAIPwAACFAAAAhvAAAImQAACKsAAAjKAAAI3gAACPkAAAkPAAAJdAAACYYAAAmhAAAJzAAACdwAAAnxAAAKNwAACl4AAAqCAAA"
    "KlQAACroAAArGAAAK0gAACt4AAAsFAAALFwAACz8AAAtnAAALqwAAC8cAAAvVAAAL/AAADCYAAAxJAAAMXwAADHAAAAxwAABAAAAcAFjACIAAAAAAAEAAAAA"
    "AAAAAAAAAAAAAAAAAAAAFgEOAAMAAQQJAAAAYAHqAAMAAQQJAAEAOgGwAAMAAQQJAAIADgGiAAMAAQQJAAMAWgFIAAMAAQQJAAQASgD+AAMAAQQJAAUAGgDk"
    "AAMAAQQJAAYARACgAAMAAQQJAAgADACUAAMAAQQJABAAOgGwAAMAAQQJABEADgGiAAMAAQQJAQAACACMAAMAAQQJAQEACgCCAAMAAQQJAQIAGABqAAMAAQQJ"
    "AQMADABeAAMAAQQJAQQACABWAAMAAQQJAQUAFABCAAMAAQQJAQYACgA4AAMAAQQJAQcADAAsAAMAAQQJAQgAEAAcAAMAAQQJAQkACAAUAAMAAQQJAQoADAAI"
    "AAMAAQQJAQsACAAAADIANABwAHQATgBvAHIAbQBhAGwAQgBvAGwAZABTAGUAbQBpAEIAbwBsAGQATQBlAGQAaQB1AG0ATABpAGcAaAB0AEUAeAB0AHIAYQBM"
    "AGkAZwBoAHQAVABoAGkAbgBXAGUAaQBnAGgAdABPAHAAdABpAGMAYQBsACAAUwBpAHoAZQBHAHIAYQBkAGUARgBpAGwAbABHAG8AbwBnAGwAZQBNAGEAdABl"
    "AHIAaQBhAGwAUwB5AG0AYgBvAGwAcwBTAGgAYQByAHAARgBpAGwAbABlAGQALQBSAGUAZwB1AGwAYQByAFYAZQByAHMAaQBvAG4AIAAyAC4AOQA4ADkATQBh"
    "AHQAZQByAGkAYQBsACAAUwB5AG0AYgBvAGwAcwAgAFMAaABhAHIAcAAgAEYAaQBsAGwAZQBkACAAUgBlAGcAdQBsAGEAcgAyAC4AOQA4ADkAOwBHAE8ATwBH"
    "ADsATQBhAHQAZQByAGkAYQBsAFMAeQBtAGIAbwBsAHMAUwBoAGEAcgBwAEYAaQBsAGwAZQBkAC0AUgBlAGcAdQBsAGEAcgBSAGUAZwB1AGwAYQByAE0AYQB0"
    "AGUAcgBpAGEAbAAgAFMAeQBtAGIAbwBsAHMAIABTAGgAYQByAHAAIABGAGkAbABsAGUAZABDAG8AcAB5AHIAaQBnAGgAdAAgADIAMAAyADYAIABHAG8AbwBn"
    "AGwAZQAgAEwATABDAC4AIAAgAEEAbABsACAAUgBpAGcAaAB0AHMAIABSAGUAcwBlAHIAdgBlAGQALgADAAAAAAAAAAAAAAAAAAEAAAAAAAAAAAAAAAAAAAAA"
    ;
namespace ic {
constexpr wchar_t add[] = L"\xe145";
constexpr wchar_t album[] = L"\xe019";
constexpr wchar_t apps[] = L"\xe5c3";
constexpr wchar_t arrow_back[] = L"\xe5c4";
constexpr wchar_t arrow_upward[] = L"\xe5d8";
constexpr wchar_t auto_awesome[] = L"\xe65f";
constexpr wchar_t battery_1_bar[] = L"\xebd9";
constexpr wchar_t battery_3_bar[] = L"\xebdd";
constexpr wchar_t battery_5_bar[] = L"\xebd4";
constexpr wchar_t battery_charging_full[] = L"\xe1a3";
constexpr wchar_t battery_full[] = L"\xe1a4";
constexpr wchar_t bedtime[] = L"\xe1f9";
constexpr wchar_t bluetooth[] = L"\xe1a7";
constexpr wchar_t bluetooth_connected[] = L"\xe1a8";
constexpr wchar_t bluetooth_disabled[] = L"\xe1a9";
constexpr wchar_t bolt[] = L"\xea0b";
constexpr wchar_t brightness_6[] = L"\xe3ab";
constexpr wchar_t brightness_high[] = L"\xe1ac";
constexpr wchar_t brightness_low[] = L"\xe1ad";
constexpr wchar_t calculate[] = L"\xea5f";
constexpr wchar_t calendar_month[] = L"\xebcc";
constexpr wchar_t cancel[] = L"\xe5c9";
constexpr wchar_t check[] = L"\xe5ca";
constexpr wchar_t check_circle[] = L"\xe86c";
constexpr wchar_t checklist[] = L"\xe6b1";
constexpr wchar_t chevron_left[] = L"\xe408";
constexpr wchar_t chevron_right[] = L"\xe409";
constexpr wchar_t clear_all[] = L"\xe0b8";
constexpr wchar_t close[] = L"\xe14c";
constexpr wchar_t coffee[] = L"\xefef";
constexpr wchar_t colorize[] = L"\xe3b8";
constexpr wchar_t content_copy[] = L"\xe14d";
constexpr wchar_t content_paste[] = L"\xe14f";
constexpr wchar_t dark_mode[] = L"\xe51c";
constexpr wchar_t dashboard[] = L"\xe871";
constexpr wchar_t delete_[] = L"\xe872";
constexpr wchar_t delete_sweep[] = L"\xe16c";
constexpr wchar_t desktop_windows[] = L"\xe30c";
constexpr wchar_t do_not_disturb_on[] = L"\xe15c";
constexpr wchar_t dock_to_right[] = L"\xf7e4";
constexpr wchar_t done_all[] = L"\xe877";
constexpr wchar_t eco[] = L"\xea35";
constexpr wchar_t edit[] = L"\xe150";
constexpr wchar_t energy_savings_leaf[] = L"\xec1a";
constexpr wchar_t expand_less[] = L"\xe5ce";
constexpr wchar_t expand_more[] = L"\xe5cf";
constexpr wchar_t fullscreen[] = L"\xe5d0";
constexpr wchar_t graphic_eq[] = L"\xe1b8";
constexpr wchar_t grid_view[] = L"\xe9b0";
constexpr wchar_t headphones[] = L"\xe310";
constexpr wchar_t history[] = L"\xe28e";
constexpr wchar_t info[] = L"\xe88e";
constexpr wchar_t keep[] = L"\xe6aa";
constexpr wchar_t keyboard[] = L"\xe312";
constexpr wchar_t keyboard_arrow_down[] = L"\xe313";
constexpr wchar_t keyboard_arrow_up[] = L"\xe316";
constexpr wchar_t lan[] = L"\xeb2f";
constexpr wchar_t light_mode[] = L"\xe518";
constexpr wchar_t lock[] = L"\xe88d";
constexpr wchar_t logout[] = L"\xe9ba";
constexpr wchar_t memory[] = L"\xe322";
constexpr wchar_t memory_alt[] = L"\xf7a3";
constexpr wchar_t mic[] = L"\xe029";
constexpr wchar_t mic_off[] = L"\xe02b";
constexpr wchar_t monitor[] = L"\xef5b";
constexpr wchar_t more_vert[] = L"\xe5d4";
constexpr wchar_t music_note[] = L"\xe3a1";
constexpr wchar_t nightlight[] = L"\xef5e";
constexpr wchar_t notifications[] = L"\xe7f4";
constexpr wchar_t notifications_active[] = L"\xe7f7";
constexpr wchar_t notifications_paused[] = L"\xe7f8";
constexpr wchar_t notifications_unread[] = L"\xf4fe";
constexpr wchar_t open_in_new[] = L"\xe895";
constexpr wchar_t open_with[] = L"\xe89f";
constexpr wchar_t palette[] = L"\xe3b7";
constexpr wchar_t pause[] = L"\xe034";
constexpr wchar_t picture_in_picture[] = L"\xe8aa";
constexpr wchar_t pin[] = L"\xf045";
constexpr wchar_t planner_review[] = L"\xe694";
constexpr wchar_t play_arrow[] = L"\xe037";
constexpr wchar_t power_settings_new[] = L"\xe8ac";
constexpr wchar_t radio_button_unchecked[] = L"\xe836";
constexpr wchar_t replay[] = L"\xe042";
constexpr wchar_t restart_alt[] = L"\xf053";
constexpr wchar_t schedule[] = L"\xe192";
constexpr wchar_t screenshot_region[] = L"\xf7d2";
constexpr wchar_t search[] = L"\xe8b6";
constexpr wchar_t settings[] = L"\xe8b8";
constexpr wchar_t skip_next[] = L"\xe044";
constexpr wchar_t skip_previous[] = L"\xe045";
constexpr wchar_t sound_detection_loud_sound[] = L"\xf14b";
constexpr wchar_t speaker[] = L"\xe32d";
constexpr wchar_t stop[] = L"\xe047";
constexpr wchar_t swap_horiz[] = L"\xe8d4";
constexpr wchar_t terminal[] = L"\xeb8e";
constexpr wchar_t timelapse[] = L"\xe422";
constexpr wchar_t timer[] = L"\xe425";
constexpr wchar_t today[] = L"\xe8df";
constexpr wchar_t tune[] = L"\xe429";
constexpr wchar_t undo[] = L"\xe166";
constexpr wchar_t upgrade[] = L"\xf0fb";
constexpr wchar_t volume_down[] = L"\xe04d";
constexpr wchar_t volume_mute[] = L"\xe04e";
constexpr wchar_t volume_off[] = L"\xe04f";
constexpr wchar_t volume_up[] = L"\xe050";
constexpr wchar_t wallpaper[] = L"\xe1bc";
constexpr wchar_t warning[] = L"\xe002";
constexpr wchar_t widgets[] = L"\xe1bd";
constexpr wchar_t wifi[] = L"\xe63e";
constexpr wchar_t wifi_off[] = L"\xe648";
}


namespace {

// ============================================================================
// Basics
// ============================================================================

constexpr UINT WM_TILING = WM_APP + 170;      // Tiling bridge, see Tiling 1.11.6
constexpr UINT WM_SHELL_RELOAD = WM_APP + 300;
constexpr UINT WM_SHELL_DATA = WM_APP + 301;  // worker thread refreshed data
constexpr UINT WM_SHELL_HOTKEY = WM_APP + 302;
constexpr UINT WM_SHELL_ART = WM_APP + 303;

HANDLE g_stop;
HANDLE g_uiThread;
DWORD g_uiThreadId;
HWND g_msgWnd;
std::atomic<bool> g_exiting{false};

double NowMs() {
    static LARGE_INTEGER f{};
    if (!f.QuadPart) QueryPerformanceFrequency(&f);
    LARGE_INTEGER c;
    QueryPerformanceCounter(&c);
    return double(c.QuadPart) * 1000.0 / double(f.QuadPart);
}

std::wstring RawString(const wchar_t* name) {
    PCWSTR v = Wh_GetStringSetting(name);
    std::wstring s = v ? v : L"";
    Wh_FreeStringSetting(v);
    return s;
}

// Values changed in the shell's own settings panel. Each keeps the Windhawk value it replaced:
// once Windhawk's value differs from that base, Windhawk wins and the override is dropped.
struct Override { std::wstring value, base; };
std::map<std::wstring, std::wstring> tileCache;
std::recursive_mutex overrideLock;
std::map<std::wstring, Override> g_overrides;
bool g_overridesLoaded = false;
constexpr wchar_t kOverridesKey[] = L"settingsPanel";

void LoadOverrides() {
    std::lock_guard lock(overrideLock);
    g_overridesLoaded = true;
    g_overrides.clear();
    std::vector<wchar_t> buf(32768);
    if (!Wh_GetStringValue(kOverridesKey, buf.data(), buf.size())) return;
    std::wstring all = buf.data();
    size_t pos = 0;
    while (pos < all.size()) {
        size_t e = all.find(L'\x1e', pos);
        if (e == std::wstring::npos) e = all.size();
        std::wstring rec = all.substr(pos, e - pos);
        size_t a = rec.find(L'\t'), b = a == std::wstring::npos ? a : rec.find(L'\t', a + 1);
        if (b != std::wstring::npos) g_overrides[rec.substr(0, a)] = {rec.substr(a + 1, b - a - 1), rec.substr(b + 1)};
        pos = e + 1;
    }
}

void SaveOverrides() {
    std::lock_guard lock(overrideLock);
    std::wstring all;
    for (auto& [k, o] : g_overrides) all += k + L"\t" + o.value + L"\t" + o.base + L"\x1e";
    Wh_SetStringValue(kOverridesKey, all.c_str());
}

std::wstring RawValue(const wchar_t* name, bool isInt) {
    return isInt ? std::to_wstring(Wh_GetIntSetting(name)) : RawString(name);
}

bool OverrideFor(const wchar_t* name, bool isInt, std::wstring& out) {
    std::lock_guard lock(overrideLock);
    if (!g_overridesLoaded) LoadOverrides();
    auto it = g_overrides.find(name);
    if (it == g_overrides.end()) return false;
    if (RawValue(name, isInt) != it->second.base) {
        // Refresh other settings before discarding a stale override.
        // stored now, never write back an older copy of the others.
        LoadOverrides();
        g_overrides.erase(name);
        SaveOverrides();
        return false;
    }
    out = it->second.value;
    return true;
}

void SetOverride(const wchar_t* name, const std::wstring& value, bool isInt) {
    std::lock_guard lock(overrideLock);
    LoadOverrides();  // the stored list as it is now (other processes may have changed it)
    tileCache.erase(name);
    g_overrides[name] = {value, RawValue(name, isInt)};
    SaveOverrides();
}

// Replying from cards and the panel is offered for WhatsApp only (by app name or app id).
bool ReplyAllowed(const std::wstring& appOrId) {
    std::wstring s = appOrId;
    for (auto& c : s) c = (wchar_t)towlower(c);
    return s.find(L"whatsapp") != std::wstring::npos;
}

// May be empty (optional settings such as shortcuts).
std::wstring SettingOrEmpty(const wchar_t* name) {
    std::wstring v;
    if (OverrideFor(name, false, v)) return v;
    return RawString(name);
}

std::wstring Setting(const wchar_t* name, const wchar_t* def = L"") {
    std::wstring s = SettingOrEmpty(name);
    return s.empty() ? def : s;
}

std::wstring Lower(std::wstring s) {
    for (auto& c : s) c = towlower(c);
    return s;
}

std::wstring Trim(const std::wstring& s) {
    size_t a = s.find_first_not_of(L" \t\r\n"), b = s.find_last_not_of(L" \t\r\n");
    return a == std::wstring::npos ? L"" : s.substr(a, b - a + 1);
}

std::wstring Fmt(const wchar_t* f, ...) {
    wchar_t buf[512];
    va_list a;
    va_start(a, f);
    _vsnwprintf_s(buf, _countof(buf), _TRUNCATE, f, a);
    va_end(a);
    return buf;
}

// .NET style date pattern: d dd ddd dddd M MM MMM MMMM yy yyyy H HH h hh m mm s ss tt
std::wstring FormatTime(const std::wstring& pat, const SYSTEMTIME& t) {
    static const wchar_t* dn[] = {L"Sunday", L"Monday", L"Tuesday", L"Wednesday", L"Thursday", L"Friday", L"Saturday"};
    static const wchar_t* mn[] = {L"January", L"February", L"March", L"April", L"May", L"June", L"July",
                                  L"August", L"September", L"October", L"November", L"December"};
    std::wstring o;
    for (size_t i = 0; i < pat.size();) {
        wchar_t c = pat[i];
        size_t n = 1;
        while (i + n < pat.size() && pat[i + n] == c) n++;
        auto num = [&](int v, size_t w) { o += Fmt(w >= 2 ? L"%02d" : L"%d", v); };
        if (c == L'\'') {
            size_t e = pat.find(L'\'', i + 1);
            if (e == std::wstring::npos) e = pat.size();
            o += pat.substr(i + 1, e - i - 1);
            i = e + 1;
            continue;
        }
        switch (c) {
            case L'd':
                if (n >= 4) o += dn[t.wDayOfWeek];
                else if (n == 3) o += std::wstring(dn[t.wDayOfWeek]).substr(0, 3);
                else num(t.wDay, n);
                break;
            case L'M':
                if (n >= 4) o += mn[t.wMonth - 1];
                else if (n == 3) o += std::wstring(mn[t.wMonth - 1]).substr(0, 3);
                else num(t.wMonth, n);
                break;
            case L'y': o += n <= 2 ? Fmt(L"%02d", t.wYear % 100) : Fmt(L"%d", t.wYear); break;
            case L'H': num(t.wHour, n); break;
            case L'h': num(t.wHour % 12 ? t.wHour % 12 : 12, n); break;
            case L'm': num(t.wMinute, n); break;
            case L's': num(t.wSecond, n); break;
            case L't': o += t.wHour < 12 ? (n > 1 ? L"AM" : L"A") : (n > 1 ? L"PM" : L"P"); break;
            default: o += std::wstring(n, c);
        }
        i += n;
    }
    return o;
}

// ============================================================================
// Colors: Material You style tonal palettes in CIE LCh(ab)
// ============================================================================

struct Col {
    float r = 0, g = 0, b = 0, a = 1;
    D2D1_COLOR_F d2d() const { return {r, g, b, a}; }
    Col alpha(float x) const { return {r, g, b, a * x}; }
};

Col Hex(const std::wstring& s, Col def = {0.56f, 0.44f, 0.76f, 1}) {
    std::wstring h = s;
    if (!h.empty() && h[0] == L'#') h = h.substr(1);
    if (h.size() != 6) return def;
    unsigned v = wcstoul(h.c_str(), nullptr, 16);
    return {((v >> 16) & 255) / 255.f, ((v >> 8) & 255) / 255.f, (v & 255) / 255.f, 1};
}

Col Mix(Col a, Col b, float t) {  // t = share of a (ii ColorUtils.mix)
    return {a.r * t + b.r * (1 - t), a.g * t + b.g * (1 - t), a.b * t + b.b * (1 - t), a.a * t + b.a * (1 - t)};
}

double SrgbToLinear(double c) { return c <= 0.04045 ? c / 12.92 : std::pow((c + 0.055) / 1.055, 2.4); }
double LinearToSrgb(double c) { return c <= 0.0031308 ? c * 12.92 : 1.055 * std::pow(c, 1 / 2.4) - 0.055; }

struct Lch { double l, c, h; };

Lch ToLch(Col k) {
    double r = SrgbToLinear(k.r), g = SrgbToLinear(k.g), b = SrgbToLinear(k.b);
    double x = (0.4124 * r + 0.3576 * g + 0.1805 * b) / 0.95047;
    double y = 0.2126 * r + 0.7152 * g + 0.0722 * b;
    double z = (0.0193 * r + 0.1192 * g + 0.9505 * b) / 1.08883;
    auto f = [](double t) { return t > 216.0 / 24389 ? std::cbrt(t) : (24389.0 / 27 * t + 16) / 116; };
    double fx = f(x), fy = f(y), fz = f(z);
    double L = 116 * fy - 16, A = 500 * (fx - fy), B = 200 * (fy - fz);
    double h = std::atan2(B, A) * 180 / M_PI;
    if (h < 0) h += 360;
    return {L, std::hypot(A, B), h};
}

bool FromLch(double L, double C, double H, Col& out) {
    double A = C * std::cos(H * M_PI / 180), B = C * std::sin(H * M_PI / 180);
    double fy = (L + 16) / 116, fx = fy + A / 500, fz = fy - B / 200;
    auto fi = [](double t) { return t * t * t > 216.0 / 24389 ? t * t * t : (116 * t - 16) * 27 / 24389; };
    double x = fi(fx) * 0.95047, y = fi(fy), z = fi(fz) * 1.08883;
    double r = 3.2406 * x - 1.5372 * y - 0.4986 * z;
    double g = -0.9689 * x + 1.8758 * y + 0.0415 * z;
    double b = 0.0557 * x - 0.2040 * y + 1.0570 * z;
    bool in = r >= -1e-4 && g >= -1e-4 && b >= -1e-4 && r <= 1.0001 && g <= 1.0001 && b <= 1.0001;
    auto cl = [](double v) { return (float)std::clamp(LinearToSrgb(std::clamp(v, 0.0, 1.0)), 0.0, 1.0); };
    out = {cl(r), cl(g), cl(b), 1};
    return in;
}

// Color at tone (L*) with the requested chroma, reduced until it fits sRGB.
Col Tone(double hue, double chroma, double tone) {
    Col c;
    if (FromLch(tone, chroma, hue, c)) return c;
    double lo = 0, hi = chroma;
    for (int i = 0; i < 18; i++) {
        double mid = (lo + hi) / 2;
        if (FromLch(tone, mid, hue, c)) lo = mid; else hi = mid;
    }
    FromLch(tone, lo, hue, c);
    return c;
}

struct Palette { double hue, chroma; Col at(double t) const { return Tone(hue, chroma, t); } };

struct Scheme {
    bool dark = true;
    Col primary, onPrimary, primaryContainer, onPrimaryContainer;
    Col secondary, onSecondary, secondaryContainer, onSecondaryContainer;
    Col tertiary, onTertiary, tertiaryContainer, onTertiaryContainer;
    Col background, onBackground, surface, onSurface, onSurfaceVariant;
    Col surfaceLowest, surfaceLow, surfaceContainer, surfaceHigh, surfaceHighest;
    Col outline, outlineVariant, inverseSurface, inverseOnSurface;
    Col error, onError, errorContainer, onErrorContainer, shadow;
    // ii layer roles
    Col layer0, onLayer0, layer0Border, layer1, onLayer1, onLayer1Inactive, layer2, onLayer2, layer3, layer4;
    Col subtext;
};

double Wrap(double h) { h = std::fmod(h, 360); return h < 0 ? h + 360 : h; }

Scheme MakeScheme(Col seed, const std::wstring& variant, bool dark, bool transparent) {
    Lch s = ToLch(seed);
    double h = s.h, c = std::max(s.c, 1.0);
    Palette p{h, 36}, sp{h, 16}, tp{Wrap(h + 60), 24}, n{h, 6}, nv{h, 8};
    if (variant == L"neutral") { p = {h, 12}; sp = {h, 8}; tp = {Wrap(h + 60), 16}; n = {h, 2}; nv = {h, 2}; }
    else if (variant == L"vibrant") { p = {h, 200}; sp = {Wrap(h + 15), 24}; tp = {Wrap(h + 30), 32}; n = {h, 10}; nv = {h, 12}; }
    else if (variant == L"expressive") { p = {Wrap(h + 240), 40}; sp = {Wrap(h + 15), 24}; tp = {Wrap(h + 90), 32}; n = {Wrap(h + 15), 8}; nv = {Wrap(h + 15), 12}; }
    else if (variant == L"fidelity" || variant == L"content") {
        p = {h, c};
        sp = {h, std::max(c - 32, c * 0.5)};
        tp = {Wrap(h + (variant == L"content" ? 50 : 60)), std::max(c * 0.6, 16.0)};
        n = {h, c / 8};
        nv = {h, c / 8 + 4};
    }
    else if (variant == L"monochrome") { p = {h, 0}; sp = {h, 0}; tp = {h, 0}; n = {h, 0}; nv = {h, 0}; }
    else if (variant == L"rainbow") { p = {h, 48}; sp = {h, 16}; tp = {Wrap(h + 60), 24}; n = {h, 0}; nv = {h, 0}; }
    else if (variant == L"fruitSalad") { p = {Wrap(h - 50), 48}; sp = {Wrap(h - 50), 36}; tp = {h, 36}; n = {h, 10}; nv = {h, 16}; }
    Palette e{25, 84};
    Scheme k;
    k.dark = dark;
    auto set4 = [&](const Palette& pp, Col& a, Col& on, Col& cont, Col& onCont) {
        a = pp.at(dark ? 80 : 40); on = pp.at(dark ? 20 : 100);
        cont = pp.at(dark ? 30 : 90); onCont = pp.at(dark ? 90 : 10);
    };
    set4(p, k.primary, k.onPrimary, k.primaryContainer, k.onPrimaryContainer);
    set4(sp, k.secondary, k.onSecondary, k.secondaryContainer, k.onSecondaryContainer);
    set4(tp, k.tertiary, k.onTertiary, k.tertiaryContainer, k.onTertiaryContainer);
    set4(e, k.error, k.onError, k.errorContainer, k.onErrorContainer);
    k.background = k.surface = n.at(dark ? 6 : 98);
    k.onBackground = k.onSurface = n.at(dark ? 90 : 10);
    k.surfaceLowest = n.at(dark ? 4 : 100);
    k.surfaceLow = n.at(dark ? 10 : 96);
    k.surfaceContainer = n.at(dark ? 12 : 94);
    k.surfaceHigh = n.at(dark ? 17 : 92);
    k.surfaceHighest = n.at(dark ? 22 : 90);
    k.onSurfaceVariant = nv.at(dark ? 80 : 30);
    k.outline = nv.at(dark ? 60 : 50);
    k.outlineVariant = nv.at(dark ? 30 : 80);
    k.inverseSurface = n.at(dark ? 90 : 20);
    k.inverseOnSurface = n.at(dark ? 20 : 95);
    k.shadow = {0, 0, 0, 1};
    // Layers as in ii Appearance.qml
    float bgAlpha = transparent ? 0.89f : 1.f;
    k.layer0 = Mix(k.background, k.primary, 0.99f).alpha(bgAlpha);
    k.onLayer0 = k.onBackground;
    k.layer0Border = Mix(k.outlineVariant, k.layer0, 0.4f);
    k.layer1 = k.surfaceLow;
    k.onLayer1 = k.onSurfaceVariant;
    k.onLayer1Inactive = Mix(k.onLayer1, k.layer1, 0.55f);
    k.layer2 = k.surfaceContainer;
    k.onLayer2 = k.onSurface;
    k.layer3 = k.surfaceHigh;
    k.layer4 = k.surfaceHighest;
    k.subtext = k.outline;
    return k;
}

Scheme T;  // current theme

// Most frequent chromatic color of the wallpaper, sampled small.

}  // namespace

namespace {

// ============================================================================
// Motion: cubic bezier curves from ii Appearance.animationCurves
// ============================================================================

struct Curve { float x1, y1, x2, y2; };
constexpr Curve kEmphDecel{0.05f, 0.7f, 0.1f, 1.f};
constexpr Curve kEmphAccel{0.3f, 0.f, 0.8f, 0.15f};
constexpr Curve kExprDefault{0.38f, 1.21f, 0.22f, 1.f};
constexpr Curve kExprFast{0.42f, 1.67f, 0.21f, 0.90f};
constexpr Curve kExprEffects{0.34f, 0.8f, 0.34f, 1.f};
constexpr Curve kStandard{0.2f, 0.f, 0.f, 1.f};

float Bezier(const Curve& c, float x) {
    if (x <= 0) return 0;
    if (x >= 1) return 1;
    auto bx = [&](float t) { return 3 * (1 - t) * (1 - t) * t * c.x1 + 3 * (1 - t) * t * t * c.x2 + t * t * t; };
    auto by = [&](float t) { return 3 * (1 - t) * (1 - t) * t * c.y1 + 3 * (1 - t) * t * t * c.y2 + t * t * t; };
    float lo = 0, hi = 1, t = x;
    for (int i = 0; i < 24; i++) {
        float v = bx(t);
        if (std::fabs(v - x) < 1e-4f) break;
        if (v < x) lo = t; else hi = t;
        t = (lo + hi) / 2;
    }
    return by(t);
}

struct Anim {
    float from = 0, to = 0;
    double start = 0;
    float dur = 1;
    Curve curve{};
    bool init = false;
};

std::unordered_map<uint64_t, Anim> g_anims;
bool g_frameWanted = false;  // some animation still running
bool g_noAnimations = false;

uint64_t Key(const char* s, int64_t a = 0, int64_t b = 0) {
    uint64_t h = 1469598103934665603ull;
    for (; *s; s++) h = (h ^ (uint8_t)*s) * 1099511628211ull;
    h = (h ^ (uint64_t)a) * 1099511628211ull;
    h = (h ^ (uint64_t)b) * 1099511628211ull;
    return h;
}

float AnimValue(const Anim& a, double now) {
    float t = a.dur <= 0 ? 1.f : float((now - a.start) / a.dur);
    if (t >= 1) return a.to;
    return a.from + (a.to - a.from) * Bezier(a.curve, std::max(0.f, t));
}

// Value moving toward target; retargets from where it currently is.
float Animate(uint64_t key, float target, float ms = 300, Curve curve = kEmphDecel) {
    double now = NowMs();
    Anim& a = g_anims[key];
    if (!a.init || g_noAnimations) {
        a = {target, target, now, 0, curve, true};
        return target;
    }
    if (a.to != target) {
        a.from = AnimValue(a, now);
        a.to = target;
        a.start = now;
        a.dur = ms;
        a.curve = curve;
    }
    float v = AnimValue(a, now);
    if (now - a.start < a.dur) g_frameWanted = true;
    return v;
}

void SnapAnim(uint64_t key, float v) { g_anims[key] = {v, v, NowMs(), 0, kStandard, true}; }

// ============================================================================
// Graphics devices, fonts, text
// ============================================================================

struct Gfx {
    ComPtr<ID3D11Device> d3d;
    ComPtr<IDXGIDevice> dxgi;
    ComPtr<IDXGIFactory2> dxgiFactory;
    ComPtr<ID2D1Factory1> factory;
    ComPtr<ID2D1Device> device;
    ComPtr<ID2D1DeviceContext> dc;
    ComPtr<IDWriteFactory5> dw;
    ComPtr<IDCompositionDevice> dcomp;
    ComPtr<IWICImagingFactory> wic;
    ComPtr<ID2D1SolidColorBrush> brush;
    ComPtr<IDWriteFontCollection1> iconFonts[6];
    std::wstring iconFamily[6];
    ComPtr<IDWriteInMemoryFontFileLoader> loader;
    std::map<std::tuple<std::wstring, int, int, int>, ComPtr<IDWriteTextFormat>> formats;
    std::wstring family = L"Segoe UI Variable Text";
    int iconStyle = 0;  // 0 rounded, 1 outlined, 2 sharp
    bool iconFilled = false;
};
[[clang::no_destroy]] Gfx G;

std::vector<uint8_t> Base64(const char* s) {
    static int8_t map[256];
    static bool ready = false;
    if (!ready) {
        memset(map, -1, sizeof(map));
        const char* a = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
        for (int i = 0; i < 64; i++) map[(uint8_t)a[i]] = (int8_t)i;
        ready = true;
    }
    std::vector<uint8_t> out;
    unsigned v = 0;
    int bits = 0;
    for (; *s; s++) {
        int d = map[(uint8_t)*s];
        if (d < 0) continue;
        v = (v << 6) | d;
        bits += 6;
        if (bits >= 8) {
            bits -= 8;
            out.push_back(uint8_t(v >> bits));
        }
    }
    return out;
}

void LoadIconFonts() {
    const char* data[6] = {kIconFont0, kIconFont1, kIconFont2, kIconFont3, kIconFont4, kIconFont5};
    if (FAILED(G.dw->CreateInMemoryFontFileLoader(&G.loader))) return;
    G.dw->RegisterFontFileLoader(G.loader.Get());
    for (int i = 0; i < 6; i++) {
        auto bytes = Base64(data[i]);
        ComPtr<IDWriteFontFile> file;
        if (FAILED(G.loader->CreateInMemoryFontFileReference(G.dw.Get(), bytes.data(), (UINT32)bytes.size(), nullptr, &file))) continue;
        ComPtr<IDWriteFontSetBuilder1> builder;
        ComPtr<IDWriteFontSet> set;
        if (FAILED(G.dw->CreateFontSetBuilder(&builder)) || FAILED(builder->AddFontFile(file.Get())) ||
            FAILED(builder->CreateFontSet(&set)) || FAILED(G.dw->CreateFontCollectionFromFontSet(set.Get(), &G.iconFonts[i])))
            continue;
        ComPtr<IDWriteFontFamily1> fam;
        ComPtr<IDWriteLocalizedStrings> names;
        if (SUCCEEDED(G.iconFonts[i]->GetFontFamily(0, &fam)) && SUCCEEDED(fam->GetFamilyNames(&names))) {
            wchar_t n[128]{};
            names->GetString(0, n, 128);
            G.iconFamily[i] = n;
        }
    }
}

bool InitGfx() {
    D3D_FEATURE_LEVEL fl;
    UINT flags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;
    HRESULT hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags, nullptr, 0, D3D11_SDK_VERSION, &G.d3d, &fl, nullptr);
    if (FAILED(hr)) hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, flags, nullptr, 0, D3D11_SDK_VERSION, &G.d3d, &fl, nullptr);
    if (FAILED(hr)) return false;
    G.d3d.As(&G.dxgi);
    ComPtr<IDXGIAdapter> adapter;
    G.dxgi->GetAdapter(&adapter);
    adapter->GetParent(IID_PPV_ARGS(&G.dxgiFactory));
    D2D1_FACTORY_OPTIONS fo{};
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory1), &fo, (void**)G.factory.GetAddressOf()))) return false;
    if (FAILED(G.factory->CreateDevice(G.dxgi.Get(), &G.device))) return false;
    if (FAILED(G.device->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, &G.dc))) return false;
    G.dc->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    G.dc->CreateSolidColorBrush({1, 1, 1, 1}, &G.brush);
    if (FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory5), (IUnknown**)G.dw.GetAddressOf()))) return false;
    if (!G.wic) CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&G.wic));
#ifndef WP_TEST
    if (FAILED(DCompositionCreateDevice(G.dxgi.Get(), IID_PPV_ARGS(&G.dcomp)))) return false;
#endif
    LoadIconFonts();
    return true;
}

IDWriteTextFormat* Format(float size, int weight, bool icon = false, bool fill = false) {
    fill = fill || (icon && G.iconFilled);
    std::wstring fam = icon ? G.iconFamily[G.iconStyle * 2 + (fill ? 1 : 0)] : G.family;
    auto key = std::make_tuple(fam, int(size * 4), weight, icon ? 1 : 0);
    auto it = G.formats.find(key);
    if (it != G.formats.end()) return it->second.Get();
    ComPtr<IDWriteTextFormat> f;
    IDWriteFontCollection* col = icon ? G.iconFonts[G.iconStyle * 2 + (fill ? 1 : 0)].Get() : nullptr;
    HRESULT hr = G.dw->CreateTextFormat(fam.c_str(), col, (DWRITE_FONT_WEIGHT)weight, DWRITE_FONT_STYLE_NORMAL,
                                        DWRITE_FONT_STRETCH_NORMAL, size, L"en-us", &f);
    if (FAILED(hr) && !icon)
        hr = G.dw->CreateTextFormat(L"Segoe UI", nullptr, (DWRITE_FONT_WEIGHT)weight, DWRITE_FONT_STYLE_NORMAL,
                                    DWRITE_FONT_STRETCH_NORMAL, size, L"en-us", &f);
    if (FAILED(hr)) return nullptr;
    f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    f->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    G.formats[key] = f;
    return f.Get();
}

D2D1_RECT_F R(float x, float y, float w, float h) { return {x, y, x + w, y + h}; }
bool In(const D2D1_RECT_F& r, float x, float y) { return x >= r.left && x < r.right && y >= r.top && y < r.bottom; }

ComPtr<IDWriteTextLayout> Layout(const std::wstring& s, float size, int weight, float maxW, float maxH, bool wrap = false) {
    ComPtr<IDWriteTextLayout> l;
    auto* f = Format(size, weight);
    if (!f) return l;
    G.dw->CreateTextLayout(s.c_str(), (UINT32)s.size(), f, std::max(1.f, maxW), std::max(1.f, maxH), &l);
    if (!l) return l;
    if (wrap) {
        l->SetWordWrapping(DWRITE_WORD_WRAPPING_WRAP);
    }
    DWRITE_TRIMMING tr{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
    ComPtr<IDWriteInlineObject> sign;
    G.dw->CreateEllipsisTrimmingSign(f, &sign);
    l->SetTrimming(&tr, sign.Get());
    return l;
}

float TextW(const std::wstring& s, float size, int weight = 450) {
    auto l = Layout(s, size, weight, 10000, 200);
    DWRITE_TEXT_METRICS m{};
    if (l) l->GetMetrics(&m);
    return m.widthIncludingTrailingWhitespace;
}

float TextH(const std::wstring& s, float size, int weight, float w) {
    auto l = Layout(s, size, weight, w, 10000, true);
    DWRITE_TEXT_METRICS m{};
    if (l) l->GetMetrics(&m);
    return m.height;
}

void Fill(const D2D1_RECT_F& r, float radius, Col c) {
    if (c.a <= 0) return;
    G.brush->SetColor(c.d2d());
    if (radius <= 0) G.dc->FillRectangle(r, G.brush.Get());
    else {
        float rr = std::min(radius, std::min(r.right - r.left, r.bottom - r.top) / 2);
        G.dc->FillRoundedRectangle({r, rr, rr}, G.brush.Get());
    }
}

void Stroke(const D2D1_RECT_F& r, float radius, Col c, float width = 1) {
    G.brush->SetColor(c.d2d());
    float h = width / 2;
    D2D1_RECT_F q{r.left + h, r.top + h, r.right - h, r.bottom - h};
    float rr = std::min(radius, std::min(q.right - q.left, q.bottom - q.top) / 2);
    G.dc->DrawRoundedRectangle({q, rr, rr}, G.brush.Get(), width);
}

void Circle(float cx, float cy, float r, Col c) {
    G.brush->SetColor(c.d2d());
    G.dc->FillEllipse({{cx, cy}, r, r}, G.brush.Get());
}

void Line(float x1, float y1, float x2, float y2, Col c, float w = 1) {
    G.brush->SetColor(c.d2d());
    ComPtr<ID2D1StrokeStyle> st;
    D2D1_STROKE_STYLE_PROPERTIES p{D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND};
    G.factory->CreateStrokeStyle(p, nullptr, 0, &st);
    G.dc->DrawLine({x1, y1}, {x2, y2}, G.brush.Get(), w, st.Get());
}

// Circular progress like ii CircularProgress: track + arc from 12 o'clock.
void Ring(float cx, float cy, float r, float value, Col track, Col fill, float width) {
    ComPtr<ID2D1StrokeStyle> st;
    D2D1_STROKE_STYLE_PROPERTIES p{D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND};
    G.factory->CreateStrokeStyle(p, nullptr, 0, &st);
    G.brush->SetColor(track.d2d());
    G.dc->DrawEllipse({{cx, cy}, r, r}, G.brush.Get(), width);
    value = std::clamp(value, 0.f, 1.f);
    if (value <= 0.001f) return;
    if (value >= 0.999f) {
        G.brush->SetColor(fill.d2d());
        G.dc->DrawEllipse({{cx, cy}, r, r}, G.brush.Get(), width);
        return;
    }
    ComPtr<ID2D1PathGeometry> geo;
    ComPtr<ID2D1GeometrySink> sink;
    G.factory->CreatePathGeometry(&geo);
    geo->Open(&sink);
    float a = float(value * 2 * M_PI);
    sink->BeginFigure({cx, cy - r}, D2D1_FIGURE_BEGIN_HOLLOW);
    sink->AddArc({{cx + r * std::sin(a), cy - r * std::cos(a)}, {r, r}, 0, D2D1_SWEEP_DIRECTION_CLOCKWISE,
                  value > 0.5f ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL});
    sink->EndFigure(D2D1_FIGURE_END_OPEN);
    sink->Close();
    G.brush->SetColor(fill.d2d());
    G.dc->DrawGeometry(geo.Get(), G.brush.Get(), width, st.Get());
}

// align: 0 left, 1 center, 2 right. Vertically centered in the rect.
void Text(const std::wstring& s, const D2D1_RECT_F& r, float size, Col c, int weight = 450, int align = 0, bool wrap = false) {
    if (s.empty() || r.right <= r.left) return;
    auto l = Layout(s, size, weight, r.right - r.left, r.bottom - r.top, wrap);
    if (!l) return;
    l->SetTextAlignment(align == 1 ? DWRITE_TEXT_ALIGNMENT_CENTER : align == 2 ? DWRITE_TEXT_ALIGNMENT_TRAILING : DWRITE_TEXT_ALIGNMENT_LEADING);
    if (wrap) l->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
    G.brush->SetColor(c.d2d());
    G.dc->PushAxisAlignedClip(r, D2D1_ANTIALIAS_MODE_ALIASED);
    G.dc->DrawTextLayout({r.left, r.top}, l.Get(), G.brush.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
    G.dc->PopAxisAlignedClip();
}

void Icon(const wchar_t* ic, float cx, float cy, float size, Col c, bool fill = false) {
    auto* f = Format(size, 400, true, fill);
    if (!f) return;
    G.brush->SetColor(c.d2d());
    D2D1_RECT_F r{cx - size, cy - size / 2 - 1, cx + size, cy + size / 2 + 1};
    f->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
    G.dc->DrawText(ic, (UINT32)wcslen(ic), f, r, G.brush.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
}

void Image(ID2D1Bitmap* bmp, const D2D1_RECT_F& r, float radius = 0, float opacity = 1, bool cover = true) {
    if (!bmp) return;
    auto sz = bmp->GetSize();
    if (sz.width <= 0 || sz.height <= 0) return;
    float rw = r.right - r.left, rh = r.bottom - r.top;
    float s = cover ? std::max(rw / sz.width, rh / sz.height) : std::min(rw / sz.width, rh / sz.height);
    float w = sz.width * s, h = sz.height * s;
    float x = r.left + (rw - w) / 2, y = r.top + (rh - h) / 2;
    if (radius <= 0) {
        G.dc->PushAxisAlignedClip(r, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        G.dc->DrawBitmap(bmp, {x, y, x + w, y + h}, opacity, D2D1_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC, nullptr);
        G.dc->PopAxisAlignedClip();
        return;
    }
    ComPtr<ID2D1BitmapBrush1> bb;
    D2D1_BITMAP_BRUSH_PROPERTIES1 bp{D2D1_EXTEND_MODE_CLAMP, D2D1_EXTEND_MODE_CLAMP, D2D1_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC};
    D2D1_BRUSH_PROPERTIES brp{opacity, D2D1::Matrix3x2F::Scale(s, s) * D2D1::Matrix3x2F::Translation(x, y)};
    if (FAILED(G.dc->CreateBitmapBrush(bmp, bp, brp, &bb))) return;
    float rr = std::min(radius, std::min(rw, rh) / 2);
    G.dc->FillRoundedRectangle({r, rr, rr}, bb.Get());
}

ComPtr<ID2D1Bitmap> BitmapFromWic(IWICBitmapSource* src) {
    ComPtr<ID2D1Bitmap> b;
    ComPtr<IWICFormatConverter> conv;
    if (!src || FAILED(G.wic->CreateFormatConverter(&conv)) ||
        FAILED(conv->Initialize(src, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom)))
        return b;
    G.dc->CreateBitmapFromWicBitmap(conv.Get(), nullptr, &b);
    return b;
}

ComPtr<ID2D1Bitmap> BitmapFromHicon(HICON ic) {
    ComPtr<IWICBitmap> w;
    if (!ic || FAILED(G.wic->CreateBitmapFromHICON(ic, &w))) return {};
    return BitmapFromWic(w.Get());
}

// HBITMAP from IShellItemImageFactory carries premultiplied-ish 32bpp alpha.
ComPtr<ID2D1Bitmap> BitmapFromHbitmap(HBITMAP hb) {
    ComPtr<IWICBitmap> w;
    if (!hb || FAILED(G.wic->CreateBitmapFromHBITMAP(hb, nullptr, WICBitmapUsePremultipliedAlpha, &w))) return {};
    return BitmapFromWic(w.Get());
}

ComPtr<ID2D1Bitmap> BitmapFromBytes(const std::vector<uint8_t>& bytes, UINT maxSide = 320) {
    ComPtr<IWICStream> st;
    ComPtr<IWICBitmapDecoder> dec;
    ComPtr<IWICBitmapFrameDecode> fr;
    if (bytes.empty() || FAILED(G.wic->CreateStream(&st)) ||
        FAILED(st->InitializeFromMemory((BYTE*)bytes.data(), (DWORD)bytes.size())) ||
        FAILED(G.wic->CreateDecoderFromStream(st.Get(), nullptr, WICDecodeMetadataCacheOnLoad, &dec)) ||
        FAILED(dec->GetFrame(0, &fr)))
        return {};
    UINT w = 0, h = 0;
    fr->GetSize(&w, &h);
    ComPtr<IWICBitmapSource> src = fr;
    if (w > maxSide || h > maxSide) {
        ComPtr<IWICBitmapScaler> sc;
        float s = float(maxSide) / std::max(w, h);
        if (SUCCEEDED(G.wic->CreateBitmapScaler(&sc)) &&
            SUCCEEDED(sc->Initialize(fr.Get(), std::max(1u, UINT(w * s)), std::max(1u, UINT(h * s)), WICBitmapInterpolationModeFant)))
            src = sc;
    }
    return BitmapFromWic(src.Get());
}

// ============================================================================
// Surfaces: one composition swap chain per window
// ============================================================================

enum class Kind { Bar, Corner, Popup, Sidebar, Overview, Session, Osd, Picker, Settings };

struct Input {
    float x = -1, y = -1;
    bool inside = false, down = false;
    bool click = false, rclick = false, mclick = false;
    float cx = 0, cy = 0;  // click position
    float px = 0, py = 0;  // press position
    float wheel = 0;
    std::wstring chars;
    std::vector<UINT> keys;
};

struct Surface {
    Kind kind;
    int mon = 0;
    HWND hwnd = nullptr;
    int pw = 0, ph = 0;  // pixels
    float dpi = 96;
    RECT rc{};  // screen pixels
    ComPtr<IDXGISwapChain1> chain;
    ComPtr<ID2D1Bitmap1> target;
    ComPtr<IDCompositionTarget> ctarget;
    ComPtr<IDCompositionVisual> visual;
    bool dirty = true, shown = false, wantShow = false;
    bool hand = false;
    struct TrayHit { D2D1_RECT_F box; std::wstring identity; };
    std::vector<TrayHit> trayHits;
    float traySplit = 0;
    std::wstring movingIcon;
    Input in;
    float W() const { return pw * 96.f / dpi; }
    float H() const { return ph * 96.f / dpi; }
    float S() const { return dpi / 96.f; }
    float zoom = 1;  // content scale (popup size setting); input is mapped back
};

Surface* g_cur;  // surface being drawn
Input& In() { return g_cur->in; }

bool Hover(const D2D1_RECT_F& r) {
    return g_cur && g_cur->in.inside && In(r, g_cur->in.x / g_cur->zoom, g_cur->in.y / g_cur->zoom);
}

bool Clicked(const D2D1_RECT_F& r) {
    if (!g_cur || !g_cur->in.click || !In(r, g_cur->in.cx / g_cur->zoom, g_cur->in.cy / g_cur->zoom)) return false;
    g_cur->in.click = false;
    return true;
}

bool RightClicked(const D2D1_RECT_F& r) {
    if (!g_cur || !g_cur->in.rclick || !In(r, g_cur->in.cx / g_cur->zoom, g_cur->in.cy / g_cur->zoom)) return false;
    g_cur->in.rclick = false;
    return true;
}

bool MiddleClicked(const D2D1_RECT_F& r) {
    if (!g_cur || !g_cur->in.mclick || !In(r, g_cur->in.cx / g_cur->zoom, g_cur->in.cy / g_cur->zoom)) return false;
    g_cur->in.mclick = false;
    return true;
}

float WheelIn(const D2D1_RECT_F& r) {
    if (!g_cur || !g_cur->in.wheel || !Hover(r)) return 0;
    float w = g_cur->in.wheel;
    g_cur->in.wheel = 0;
    return w;
}

// State layer like ii RippleButton: hover and press tint.
Col StateTint(Col base, Col on, bool hover, bool press) {
    if (press) return Mix(on, base, 0.15f);
    if (hover) return Mix(on, base, 0.08f);
    return base;
}

bool Button(const D2D1_RECT_F& r, float radius, Col base, Col on, bool* hovered = nullptr) {
    bool h = Hover(r);
    if (h) g_cur->hand = true;
    if (hovered) *hovered = h;
    Col fill = StateTint(base, on, h, h && g_cur->in.down);
    if (base.a == 0 && h) fill = on.alpha(g_cur->in.down ? 0.15f : 0.08f);
    Fill(r, radius, fill);
    return Clicked(r);
}

const wchar_t* kClass = L"PebbleShell";
LRESULT CALLBACK SurfaceProc(HWND, UINT, WPARAM, LPARAM);

void ReleaseTarget(Surface& s) {
    G.dc->SetTarget(nullptr);
    s.target.Reset();
}

bool MakeTarget(Surface& s) {
#ifndef WP_TEST
    ComPtr<IDXGISurface> back;
    if (FAILED(s.chain->GetBuffer(0, IID_PPV_ARGS(&back)))) return false;
    D2D1_BITMAP_PROPERTIES1 bp{{DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED}, s.dpi, s.dpi,
                               D2D1_BITMAP_OPTIONS_TARGET | D2D1_BITMAP_OPTIONS_CANNOT_DRAW, nullptr};
    return SUCCEEDED(G.dc->CreateBitmapFromDxgiSurface(back.Get(), &bp, &s.target));
#else
    D2D1_BITMAP_PROPERTIES1 bp{{DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED}, s.dpi, s.dpi,
                               D2D1_BITMAP_OPTIONS_TARGET, nullptr};
    return SUCCEEDED(G.dc->CreateBitmap({UINT(s.pw), UINT(s.ph)}, nullptr, 0, &bp, &s.target));
#endif
}

bool Resize(Surface& s, int w, int h) {
    w = std::max(1, w);
    h = std::max(1, h);
    if (s.target && w == s.pw && h == s.ph) return true;
    ReleaseTarget(s);
    s.pw = w;
    s.ph = h;
#ifndef WP_TEST
    if (!s.chain) {
        DXGI_SWAP_CHAIN_DESC1 d{};
        d.Width = w;
        d.Height = h;
        d.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        d.SampleDesc.Count = 1;
        d.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        d.BufferCount = 2;
        d.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
        d.AlphaMode = DXGI_ALPHA_MODE_PREMULTIPLIED;
        if (FAILED(G.dxgiFactory->CreateSwapChainForComposition(G.d3d.Get(), &d, nullptr, &s.chain))) return false;
        if (FAILED(G.dcomp->CreateTargetForHwnd(s.hwnd, TRUE, &s.ctarget)) || FAILED(G.dcomp->CreateVisual(&s.visual)))
            return false;
        s.visual->SetContent(s.chain.Get());
        s.ctarget->SetRoot(s.visual.Get());
        G.dcomp->Commit();
    } else if (FAILED(s.chain->ResizeBuffers(2, w, h, DXGI_FORMAT_B8G8R8A8_UNORM, 0))) {
        return false;
    }
#endif
    s.dirty = true;
    return MakeTarget(s);
}

[[clang::no_destroy]] std::vector<std::unique_ptr<Surface>> g_surfaces;

Surface* CreateSurface(Kind k, int mon, bool clickThrough, bool activatable) {
    auto s = std::make_unique<Surface>();
    s->kind = k;
    s->mon = mon;
#ifndef WP_TEST
    DWORD ex = WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOREDIRECTIONBITMAP;
    if (!activatable) ex |= WS_EX_NOACTIVATE;
    if (clickThrough) ex |= WS_EX_TRANSPARENT | WS_EX_LAYERED;
    s->hwnd = CreateWindowExW(ex, kClass, L"Pebble Shell", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr,
                              GetModuleHandleW(nullptr), nullptr);
    if (!s->hwnd) return nullptr;
    if (clickThrough) SetLayeredWindowAttributes(s->hwnd, 0, 255, LWA_ALPHA);
    SetWindowLongPtrW(s->hwnd, GWLP_USERDATA, (LONG_PTR)s.get());
    // Keep the shell out of Alt+Tab, Task View and DWM peek.
    BOOL yes = TRUE;
    DwmSetWindowAttribute(s->hwnd, DWMWA_EXCLUDED_FROM_PEEK, &yes, sizeof(yes));
    DWMNCRENDERINGPOLICY pol = DWMNCRP_DISABLED;
    DwmSetWindowAttribute(s->hwnd, DWMWA_NCRENDERING_POLICY, &pol, sizeof(pol));
#endif
    g_surfaces.push_back(std::move(s));
    return g_surfaces.back().get();
}

void DestroySurface(Surface* s) {
    if (!s) return;
    if (g_cur == s) g_cur = nullptr;
    ReleaseTarget(*s);
    s->visual.Reset();
    s->ctarget.Reset();
    s->chain.Reset();
    if (s->hwnd) DestroyWindow(s->hwnd);
    g_surfaces.erase(std::remove_if(g_surfaces.begin(), g_surfaces.end(), [&](auto& p) { return p.get() == s; }), g_surfaces.end());
}

Surface* g_topSurface = nullptr;  // full-screen surface that must stay above the bar (session screen)

void ForceForeground(HWND h);

// Place in screen pixels and show without activation (unless asked).
void Place(Surface& s, RECT r, float dpi, bool activate = false) {
    s.rc = r;
    if (s.dpi != dpi) {
        s.dpi = dpi;
        ReleaseTarget(s);
        s.pw = 0;
    }
    Resize(s, r.right - r.left, r.bottom - r.top);
#ifndef WP_TEST
    SetWindowPos(s.hwnd, HWND_TOPMOST, r.left, r.top, r.right - r.left, r.bottom - r.top,
                 (activate ? 0 : SWP_NOACTIVATE) | SWP_SHOWWINDOW);
    if (activate) ForceForeground(s.hwnd);
#endif
#ifndef WP_TEST
    // Re-placing the bar or a panel lifts it to the top of the topmost band; keep the session screen above it.
    if (g_topSurface && g_topSurface != &s && g_topSurface->shown)
        SetWindowPos(g_topSurface->hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
#endif
    s.shown = true;
    s.dirty = true;
}

void Hide(Surface* s) {
    if (!s || !s->shown) return;
    s->shown = false;
#ifndef WP_TEST
    ShowWindow(s->hwnd, SW_HIDE);
#endif
    s->in = {};
}

}  // namespace

namespace {

// ============================================================================
// Settings
// ============================================================================

struct Config {
    std::wstring palette = L"orchid", theme = L"dark";
    int iconStyle = 0;
    bool iconFilled = false;
    std::wstring font = L"Segoe UI Variable Text";
    std::wstring barStyle = L"hug";
    int barHeight = 40;
    int barScale=100, panelScale=100;

    std::wstring workspaceStyle = L"icons";
    bool showResources = true, showMedia = true;
    bool showScreenshot = true, showPicker = true, showTheme = true;
    bool showMic = true, showVolume = true, showClipboard = true, showCalculator = true, showTerminal = true;
    std::wstring terminal;     // id of the terminal the bar button opens (empty: the first one found)
    bool dndSilence = true;    // the shell's do not disturb also mutes notification sounds
    std::wstring timeFormat = L"HH:mm", dateFormat = L"ddd, dd/MM";
    bool hideTaskbar = true, screenCorners = true;
    int frameRate = 0;
    std::wstring overviewKey = L"Win+Tab", sidebarKey, sessionKey;
    int nightKelvin = 4500, focusMin = 25, breakMin = 5;
    std::wstring notificationCorner = L"topRight";
    int popupScale = 100, sidebarWidth = 420, notificationSize = 100;
    std::wstring mainMonitor = L"system", secondaryBar = L"full";
    bool showLeft = true, overviewBlur = true;
    bool floatingTaskbar = true;
    bool showAi = true;
} C;

// Windhawk stores numbers and switches as DWORD values; out-of-range numbers fall back to the default.
int IntSetting(const wchar_t* n, int def, int lo, int hi) {
    std::wstring o;
    if (OverrideFor(n, true, o)) return std::clamp(_wtoi(o.c_str()), lo, hi);
    int v = Wh_GetIntSetting(n);
#if defined(WP_TEST) || defined(WP_STANDALONE)
    if (v == -12345) return def;
#endif
    if (v < lo || v > hi) return v == 0 ? def : std::clamp(v, lo, hi);
    return v;
}

bool BoolSetting(const wchar_t* n, bool def) {
    std::wstring o;
    if (OverrideFor(n, true, o)) return _wtoi(o.c_str()) != 0;
    int v = Wh_GetIntSetting(n);
#if defined(WP_TEST) || defined(WP_STANDALONE)
    if (v == -12345) return def;
#endif
    return v != 0;
}

int ScalePreset(const wchar_t* name) {
    auto value=Setting(name,L"pct100");
    if (value==L"pct70") return 70;
    if (value==L"pct80") return 80;
    if (value==L"pct90") return 90;
    return 100;
}

std::atomic<bool> remoteAvatars{false};
void LoadConfig() {
    remoteAvatars = BoolSetting(L"remoteAvatars", false);
    tileCache.clear();
    Config c;
    c.palette = Setting(L"palette", L"orchid");
    c.theme = Setting(L"theme", L"dark");
    std::wstring is = Setting(L"iconStyle", L"rounded");
    c.iconStyle = is.rfind(L"outlined", 0) == 0 ? 1 : is.rfind(L"sharp", 0) == 0 ? 2 : 0;
    c.iconFilled = is.find(L"Filled") != std::wstring::npos;
    c.font = Setting(L"fontFamily", L"Segoe UI Variable Text");
    c.barStyle = Setting(L"barStyle", L"hug");
    c.barHeight = IntSetting(L"barHeight", 40, 28, 64);
    c.barScale=ScalePreset(L"barScale");
    c.panelScale=ScalePreset(L"panelScale");

    c.workspaceStyle = Setting(L"workspaceStyle", L"icons");
    c.showResources = BoolSetting(L"showResources", true);
    c.showMedia = BoolSetting(L"showMedia", true);
    c.showScreenshot = BoolSetting(L"showScreenshot", true);
    c.showPicker = BoolSetting(L"showPicker", true);
    c.showTheme = BoolSetting(L"showTheme", true);
    c.showMic = BoolSetting(L"showMic", true);
    c.showVolume = BoolSetting(L"showVolume", true);
    c.showClipboard = BoolSetting(L"showClipboard", true);
    c.showCalculator = BoolSetting(L"showCalculator", true);
    c.showTerminal = BoolSetting(L"showTerminal", true);
    c.terminal = SettingOrEmpty(L"terminal");
    c.dndSilence = BoolSetting(L"dndSilence", true);
    c.timeFormat = Setting(L"timeFormat", L"HH:mm");
    c.dateFormat = Setting(L"dateFormat", L"ddd, dd/MM");
    c.hideTaskbar = BoolSetting(L"hideTaskbar", true);
    c.screenCorners = BoolSetting(L"screenCorners", true);
    c.frameRate = IntSetting(L"frameRate", 0, 0, 500);
    c.overviewKey = Setting(L"overviewShortcut", L"Win+Tab");
    // Empty means "no shortcut" for the optional ones.
    c.sidebarKey = Trim(SettingOrEmpty(L"sidebarShortcut"));
    c.sessionKey = Trim(SettingOrEmpty(L"sessionShortcut"));
    c.nightKelvin = IntSetting(L"nightLightKelvin", 4500, 1900, 6500);
    c.focusMin = IntSetting(L"pomodoroMinutes", 25, 1, 180);
    c.breakMin = IntSetting(L"breakMinutes", 5, 1, 60);
    c.popupScale = IntSetting(L"popupScale", 100, 50, 150);
    c.showLeft = BoolSetting(L"showLeftSection", true);
    c.floatingTaskbar = BoolSetting(L"floatingTaskbar", true);
    c.showAi = BoolSetting(L"showAiUsage", true);
    c.overviewBlur = BoolSetting(L"overviewBlur", true);
    c.notificationCorner = Setting(L"notificationCorner", L"topRight");
    c.sidebarWidth = IntSetting(L"sidebarWidth", 420, 320, 700);
    c.notificationSize = IntSetting(L"notificationSize", 100, 50, 150);
    c.mainMonitor = Setting(L"mainMonitor", L"system");
    c.secondaryBar = Setting(L"secondaryBar", L"full");
    C = c;
    G.family = C.font;
    G.iconStyle = C.iconStyle;
    G.iconFilled = C.iconFilled;
    G.formats.clear();
}

// Nine fixed schemes: seven tonal palettes from a seed, monochrome and AMOLED.
// Nothing is read from Windows, so changing the scheme never touches explorer.
struct Preset { const wchar_t* id; const wchar_t* seed; };
constexpr Preset kPresets[] = {
    {L"orchid", L"#8f6fc1"}, {L"ocean", L"#3b78c4"}, {L"forest", L"#4f8a4a"}, {L"sunset", L"#d9793b"},
    {L"rose", L"#c95a86"},   {L"teal", L"#2a9d8f"},  {L"crimson", L"#c0392b"},
};

bool g_darkNow = true;  // Theme setting, flipped at runtime by the bar button

void ApplyTheme() {
    bool dark = g_darkNow;
    if (C.palette == L"monochrome") {
        T = MakeScheme(Hex(L"#808080"), L"monochrome", dark, false);
        return;
    }
    if (C.palette == L"amoled") {
        // Pure black surfaces with a soft lavender accent, always dark.
        T = MakeScheme(Hex(L"#8f6fc1"), L"neutral", true, false);
        T.background = T.surface = T.surfaceLowest = Hex(L"#000000");
        T.layer0 = Hex(L"#000000").alpha(1.f);
        T.layer1 = T.surfaceLow = Hex(L"#0c0c0e");
        T.layer2 = T.surfaceContainer = Hex(L"#141416");
        T.layer3 = T.surfaceHigh = Hex(L"#1c1c1f");
        T.layer4 = T.surfaceHighest = Hex(L"#252528");
        T.layer0Border = Hex(L"#1e1e22");
        T.secondaryContainer = Hex(L"#26232e");
        T.onLayer1Inactive = Mix(T.onLayer1, T.layer1, 0.55f);
        return;
    }
    const wchar_t* seed = kPresets[0].seed;
    for (auto& p : kPresets)
        if (C.palette == p.id) seed = p.seed;
    T = MakeScheme(Hex(seed), L"tonalSpot", dark, false);
}

// ============================================================================
// Monitors
// ============================================================================

struct Mon {
    HMONITOR hm;
    RECT rc, work;
    float dpi = 96;
    int hz = 60;
    bool primary = false;  // Windows' primary display
};
std::vector<Mon> g_mons;

BOOL CALLBACK MonProc(HMONITOR hm, HDC, LPRECT, LPARAM) {
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(hm, &mi)) return TRUE;
    Mon m{hm, mi.rcMonitor, mi.rcWork};
    m.primary = (mi.dwFlags & MONITORINFOF_PRIMARY) != 0;
    UINT dx = 96, dy = 96;
    if (SUCCEEDED(GetDpiForMonitor(hm, MDT_EFFECTIVE_DPI, &dx, &dy))) m.dpi = (float)dx;
    DEVMODEW dm{};
    dm.dmSize = sizeof(dm);
    if (EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS, &dm) && dm.dmDisplayFrequency > 1) m.hz = dm.dmDisplayFrequency;
    g_mons.push_back(m);
    return TRUE;
}

void RefreshMonitors() {
    g_mons.clear();
    EnumDisplayMonitors(nullptr, nullptr, MonProc, 0);
    std::stable_sort(g_mons.begin(), g_mons.end(), [](const Mon& a, const Mon& b) {
        return a.rc.left != b.rc.left ? a.rc.left < b.rc.left : a.rc.top < b.rc.top;
    });
}

// The main monitor (settings: Windows primary or monitor N, counted left to right) always has the full bar.
bool IsMainMon(int i) {
    if (i < 0 || i >= (int)g_mons.size()) return false;
    int n = _wtoi(C.mainMonitor.c_str());
    if (n >= 1 && n <= (int)g_mons.size()) return i == n - 1;
    return g_mons[i].primary;
}
bool SimpleBar(int mon) { return C.secondaryBar == L"simple" && g_mons.size() > 1 && !IsMainMon(mon); }

int MonAt(POINT pt) {
    for (size_t i = 0; i < g_mons.size(); i++)
        if (PtInRect(&g_mons[i].rc, pt)) return (int)i;
    return 0;
}

int MonUnderCursor() {
    POINT pt;
    GetCursorPos(&pt);
    return MonAt(pt);
}

// ============================================================================
// Tiling bridge (WM_APP+170, scalar answers only)
// ============================================================================

struct Ws {
    int idx = 0, id = 0, mon = 0, count = 0;
    bool shown = false, full = false;
    HWND barWindow = nullptr;
    std::vector<HWND> wins;
};

struct Tiling {
    HWND wnd = nullptr;

    bool ok = false;
    std::vector<Ws> ws;
    std::vector<int> monMap;  // tiling monitor index -> our monitor
    uint64_t signature = 0;
} g_tiling;
constexpr UINT WM_PEBBLE_REFRESH = WM_APP + 361;
enum Refresh : unsigned { WindowsChanged=1, SoundChanged=2, DevicesChanged=4 };
std::atomic<HWND> refreshTarget{nullptr};
std::atomic<unsigned> refreshFlags{0};
void RequestRefresh(unsigned flags) {
    if (HWND h = refreshTarget.load()) {
        if (!refreshFlags.fetch_or(flags)) PostMessageW(h, WM_PEBBLE_REFRESH, 0, 0);
    }
}
bool bridgeTimedOut = false;
// The bar shows a requested workspace at once; Tiling confirms on the next poll.
int g_wsPredict = -1;
double g_wsPredictAt = 0;

LRESULT Ask(int k, int i, int j = 0, bool* ok = nullptr) {
    DWORD_PTR r = 0;
    bool good = !bridgeTimedOut && g_tiling.wnd && SendMessageTimeoutW(g_tiling.wnd, WM_TILING, k, MAKELPARAM(i, j), SMTO_ABORTIFHUNG, 35, &r);
    if (!good) bridgeTimedOut = true;
    if (ok) *ok = good;
    return good ? (LRESULT)r : -1;
}

int BarPixelHeight();

// Returns true when the workspace picture changed.
// Do not change the bridge indices used by the overview thumbnails.
HWND VisibleWorkspaceApp(const Ws& ws) {
    if (!ws.shown || ws.wins.empty() || (size_t)ws.mon >= g_mons.size()) return nullptr;
    const RECT& screen = g_mons[ws.mon].rc;
    HRGN freeArea = CreateRectRgnIndirect(&screen);
    HRGN rect = CreateRectRgn(0,0,0,0);
    HRGN piece = CreateRectRgn(0,0,0,0);
    HWND result = nullptr;
    int budget = 512;
    for (HWND h = GetTopWindow(nullptr); h && budget--; h = GetWindow(h, GW_HWNDNEXT)) {
        RECT bounds{}, clip{};
        if (!IsWindowVisible(h) || IsIconic(h) || !GetWindowRect(h, &bounds) ||
            !IntersectRect(&clip, &screen, &bounds)) continue;
        DWORD pid = 0, cloaked = 0;
        GetWindowThreadProcessId(h, &pid);
        if (pid == GetCurrentProcessId()) continue;
        DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
        if (cloaked) continue;
        DwmGetWindowAttribute(h, DWMWA_EXTENDED_FRAME_BOUNDS, &bounds, sizeof(bounds));
        SetRectRgn(rect, bounds.left, bounds.top, bounds.right, bounds.bottom);
        if (CombineRgn(piece, freeArea, rect, RGN_AND) <= NULLREGION) continue;
        if (std::find(ws.wins.begin(), ws.wins.end(), h) != ws.wins.end()) {
            result = h;
            break;
        }
        if (!(GetWindowLongPtrW(h,GWL_EXSTYLE) & (WS_EX_TRANSPARENT | WS_EX_LAYERED | WS_EX_TOOLWINDOW)) &&
            CombineRgn(freeArea, freeArea, rect, RGN_DIFF) == NULLREGION) break;
    }
    DeleteObject(piece);
    DeleteObject(rect);
    DeleteObject(freeArea);
    return result;
}

bool PollTiling() {
    bridgeTimedOut = false;
    HWND w = FindWindowW(L"PebbleShellTiling", nullptr);
    DWORD pid = 0;
    if (w && (!GetWindowThreadProcessId(w, &pid) || pid != GetCurrentProcessId())) w = nullptr;
    if (w != g_tiling.wnd) {
        g_tiling.wnd = w;


        g_tiling.monMap.clear();
    }
    bool ok = false;
    int height = std::min(128, BarPixelHeight());
    LRESULT n = Ask(0, height, C.hideTaskbar ? 1 : 0, &ok);
    std::vector<Ws> list;
    if (ok && n > 0 && n < 256) {
        if (g_tiling.monMap.empty()) {
            // Tiling 1.11.6 answers monitor origins; older versions use the same sort order.
            LRESULT mc = Ask(12, 0);
            for (int m = 0; m < (mc > 0 && mc < 32 ? mc : (int)g_mons.size()); m++) {
                LRESULT o = mc > 0 ? Ask(11, m) : -1;
                int found = m < (int)g_mons.size() ? m : 0;
                if (o != -1 && mc > 0) {
                    short x = (short)LOWORD(o), y = (short)HIWORD(o);
                    for (size_t q = 0; q < g_mons.size(); q++)
                        if (g_mons[q].rc.left == x && g_mons[q].rc.top == y) found = (int)q;
                }
                g_tiling.monMap.push_back(found);
            }
        }
        for (int i = 0; i < n; i++) {
            Ws s;
            s.idx = i;
            s.id = (int)Ask(1, i);
            int tm = (int)Ask(2, i);
            s.mon = tm >= 0 && tm < (int)g_tiling.monMap.size() ? g_tiling.monMap[tm] : 0;
            s.shown = Ask(3, i) == 1;
            s.count = (int)std::max<LRESULT>(0, Ask(4, i));
            if (s.shown) s.full = Ask(6, i) == 1;
            for (int j = 0; j < std::min(s.count, 12); j++) {
                HWND h = (HWND)Ask(7, i, j);
                if (h && h != (HWND)-1) s.wins.push_back(h);
            }
            s.barWindow = VisibleWorkspaceApp(s);
            s.count = s.barWindow ? 1 : 0;
            list.push_back(s);
        }
    }
    if (w && bridgeTimedOut) return false;
    g_tiling.ok = ok && n > 0;
    uint64_t sig = 1469598103934665603ull;
    auto mix = [&](uint64_t v) { sig = (sig ^ v) * 1099511628211ull; };
    for (auto& s : list) {
        mix(s.id); mix(s.mon); mix(s.shown); mix(s.count); mix(s.full);
        mix((uintptr_t)s.barWindow);
        for (HWND h : s.wins) mix((uint64_t)h);
    }
    g_tiling.ws = std::move(list);
    for (auto& w : g_tiling.ws)
        if (w.shown && w.idx == g_wsPredict) g_wsPredict = -1;  // confirmed
    bool changed = sig != g_tiling.signature;
    g_tiling.signature = sig;
    return changed;
}

void FocusWorkspace(int idx) {
    g_wsPredict = idx;
    g_wsPredictAt = NowMs();
    if (g_tiling.wnd) PostMessageW(g_tiling.wnd, WM_TILING, 5, MAKELPARAM(idx, 0));
}

// The Explorer subclass answers scalar queries against one immutable tray snapshot.
UINT TrayQueryMessage() {
    static UINT id = RegisterWindowMessageW(L"PebbleShell.TraySnapshot.v1");
    return id;
}
std::wstring ProcessPath(HWND);
struct TrayItem {
    HWND hwnd;
    UINT id, msg, version;
    HICON icon;
    std::wstring identity, pin;
    mutable ComPtr<ID2D1Bitmap> bitmap;
};
std::vector<std::wstring> trayPins;
void LoadTrayPins() {
    std::vector<wchar_t> buf(65536);
    if (!Wh_GetStringValue(L"trayPins", buf.data(), buf.size())) return;
    std::wstring all(buf.data());
    for (size_t start = 0, end; start < all.size(); start = end + 1) {
        end = all.find_first_of(L"\n\x1e", start);
        if (end == std::wstring::npos) end = all.size();
        if (end > start) trayPins.push_back(all.substr(start, end - start));
    }
}
void SaveTrayPins() {
    std::wstring all;
    for (auto& key : trayPins) all += key + L"\x1e";
    if (all.size() < 65535) Wh_SetStringValue(L"trayPins", all.c_str());
}
void MatchTrayPins(std::vector<TrayItem>& items) {
    for (auto& key : trayPins) {
        auto it = std::find_if(items.begin(), items.end(), [&](auto& t){return t.identity == key;});
        if (it == items.end()) {
            // Some programs regenerate their notification ID on every launch.
            auto prefix = key.substr(0, key.rfind(L'|') + 1);
            auto matches = [&](auto& t){return t.identity.starts_with(prefix);};
            if (std::count_if(items.begin(), items.end(), matches) != 1) continue;
            it = std::find_if(items.begin(), items.end(), matches);
        }
        if (it->pin.empty()) it->pin = key;
    }
}
std::vector<TrayItem> g_tray;
bool g_trayOpen = false;

void PollTray() {
    std::vector<TrayItem> list;
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    UINT query = TrayQueryMessage();
    if (!tray || !query) { g_tray.clear(); return; }
    bool failed = false;
    auto ask = [&](UINT field, UINT index) {
        DWORD_PTR value = 0;
        if (!failed && !SendMessageTimeoutW(tray, query, field, index,
                                            SMTO_ABORTIFHUNG | SMTO_ERRORONEXIT, 35, &value))
            failed = true;
        return value;
    };
    UINT count = (UINT)ask(20, 0);
    for (UINT i = 0; !failed && i < count && i < 64; ++i) {
        TrayItem t{(HWND)ask(21,i), (UINT)ask(22,i), (UINT)ask(23,i),
                   (UINT)ask(25,i), (HICON)ask(24,i)};
        if (failed) return;
        if (!t.hwnd || t.hwnd == (HWND)-1 || !t.icon || !IsWindow(t.hwnd)) continue;
        auto path = Lower(ProcessPath(t.hwnd));
        if (!path.empty()) t.identity = path + L"|" + std::to_wstring(t.id);
        for (auto& old : g_tray) {
            if (old.hwnd == t.hwnd && old.id == t.id && old.icon == t.icon && old.identity == t.identity) {
                t.bitmap = old.bitmap;
                break;
            }
        }
        list.push_back(std::move(t));
    }
    if (failed) return;
    MatchTrayPins(list);
    g_tray = std::move(list);
}

// Deliver a click the way the taskbar does (NOTIFYICON_VERSION_4 or the older form).
void TrayClick(const TrayItem& t, bool right, POINT pt) {
    DWORD pid = 0;
    GetWindowThreadProcessId(t.hwnd, &pid);
    AllowSetForegroundWindow(pid);
    auto send = [&](UINT ev) {
        if (t.version >= 4) PostMessageW(t.hwnd, t.msg, MAKEWPARAM(pt.x, pt.y), MAKELPARAM(ev, t.id));
        else PostMessageW(t.hwnd, t.msg, t.id, ev);
    };
    if (right) {
        send(WM_RBUTTONDOWN);
        send(WM_RBUTTONUP);
        if (t.version >= 4) send(WM_CONTEXTMENU);
    } else {
        send(WM_LBUTTONDOWN);
        send(WM_LBUTTONUP);
        if (t.version >= 4) send(WM_USER);  // NIN_SELECT
    }
}

// Release the reserved strip and restore the taskbar right away.
void TilingGoodbye() {
    if (g_tiling.wnd) {
        DWORD_PTR r;
        SendMessageTimeoutW(g_tiling.wnd, WM_TILING, 0, MAKELPARAM(0, 0), SMTO_ABORTIFHUNG, 200, &r);
    }
}

// ============================================================================
// Processes, icons and app names
// ============================================================================

std::wstring ProcessPath(HWND h) {
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!p) return L"";
    wchar_t buf[MAX_PATH * 2];
    DWORD n = _countof(buf);
    std::wstring s;
    if (QueryFullProcessImageNameW(p, 0, buf, &n)) s.assign(buf, n);
    CloseHandle(p);
    return s;
}

// UWP windows live inside ApplicationFrameHost: use the hosted core window.
HWND RealWindow(HWND h) {
    wchar_t cls[64]{};
    GetClassNameW(h, cls, 64);
    if (wcscmp(cls, L"ApplicationFrameWindow") != 0) return h;
    HWND child = nullptr;
    while ((child = FindWindowExW(h, child, L"Windows.UI.Core.CoreWindow", nullptr)))
        return child;
    return h;
}

std::map<std::wstring, std::wstring> g_descCache;

std::wstring AppName(const std::wstring& path) {
    if (path.empty()) return L"";
    auto it = g_descCache.find(path);
    if (it != g_descCache.end()) return it->second;
    std::wstring name;
    DWORD dummy = 0, size = GetFileVersionInfoSizeW(path.c_str(), &dummy);
    if (size) {
        std::vector<uint8_t> data(size);
        if (GetFileVersionInfoW(path.c_str(), 0, size, data.data())) {
            struct Lang { WORD lang, cp; }* langs = nullptr;
            UINT len = 0;
            if (VerQueryValueW(data.data(), L"\\VarFileInfo\\Translation", (void**)&langs, &len) && len >= sizeof(Lang)) {
                wchar_t* desc = nullptr;
                UINT dl = 0;
                std::wstring q = Fmt(L"\\StringFileInfo\\%04x%04x\\FileDescription", langs[0].lang, langs[0].cp);
                if (VerQueryValueW(data.data(), q.c_str(), (void**)&desc, &dl) && dl > 1) name = desc;
            }
        }
    }
    if (name.empty()) {
        name = PathFindFileNameW(path.c_str());
        size_t dot = name.rfind(L'.');
        if (dot != std::wstring::npos) name = name.substr(0, dot);
    }
    g_descCache[path] = name;
    return name;
}

std::map<std::wstring, ComPtr<ID2D1Bitmap>> g_iconCache;

ComPtr<ID2D1Bitmap> ShellItemIcon(const std::wstring& parsing, int size = 64) {
    auto key = L"item:" + parsing;
    auto it = g_iconCache.find(key);
    if (it != g_iconCache.end()) return it->second;
    ComPtr<ID2D1Bitmap> bmp;
    ComPtr<IShellItemImageFactory> f;
    if (SUCCEEDED(SHCreateItemFromParsingName(parsing.c_str(), nullptr, IID_PPV_ARGS(&f)))) {
        HBITMAP hb = nullptr;
        // In this 32-bit process ICONONLY gives packaged (Start menu) apps a blank document icon; their own logo
        // comes without it.
        bool packaged = !_wcsnicmp(parsing.c_str(), L"shell:AppsFolder", 16);
        SIIGBF flags = packaged ? SIIGBF_RESIZETOFIT : SIIGBF(SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK);
        if (SUCCEEDED(f->GetImage({size, size}, flags, &hb)) && hb) {
            bmp = BitmapFromHbitmap(hb);
            DeleteObject(hb);
        }
    }
    g_iconCache[key] = bmp;
    return bmp;
}

ComPtr<ID2D1Bitmap> WindowIcon(HWND h) {
    std::wstring path = ProcessPath(RealWindow(h));
    std::wstring key = path.empty() ? Fmt(L"hwnd:%p", h) : path;
    auto it = g_iconCache.find(key);
    if (it != g_iconCache.end() && it->second) return it->second;
    ComPtr<ID2D1Bitmap> bmp;
    if (!path.empty()) {
        // Packaged apps: icon of the AppUserModelID shell item.
        ComPtr<IPropertyStore> ps;
        if (SUCCEEDED(SHGetPropertyStoreForWindow(h, IID_PPV_ARGS(&ps)))) {
            PROPVARIANT v;
            PropVariantInit(&v);
            if (SUCCEEDED(ps->GetValue(PKEY_AppUserModel_ID, &v)) && v.vt == VT_LPWSTR && v.pwszVal && *v.pwszVal)
                bmp = ShellItemIcon(std::wstring(L"shell:AppsFolder\\") + v.pwszVal);
            PropVariantClear(&v);
        }
        if (!bmp) {
            ComPtr<IShellItemImageFactory> f;
            if (SUCCEEDED(SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(&f)))) {
                HBITMAP hb = nullptr;
                if (SUCCEEDED(f->GetImage({64, 64}, SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK, &hb)) && hb) {
                    bmp = BitmapFromHbitmap(hb);
                    DeleteObject(hb);
                }
            }
        }
    }
    if (!bmp) {
        DWORD_PTR ic = 0;
        SendMessageTimeoutW(h, WM_GETICON, ICON_BIG, 0, SMTO_ABORTIFHUNG, 50, &ic);
        if (!ic) ic = GetClassLongPtrW(h, GCLP_HICON);
        if (ic) bmp = BitmapFromHicon((HICON)ic);
    }
    g_iconCache[key] = bmp;
    return bmp;
}

// ============================================================================
// Audio (UI thread)
// ============================================================================

struct CaptureVolume {
    std::wstring id;
    ComPtr<IAudioEndpointVolume> endpoint;
    bool primary{};
};
struct Audio {
    ComPtr<IAudioEndpointVolume> out;
    std::vector<CaptureVolume> inputs;
    std::vector<std::wstring> mutedHere;
    bool incomplete=false;
    float volume = -1;
    bool muted = false, micMuted = false;
    double lastOpen = 0;
};
[[clang::no_destroy]] Audio g_audio;

// Audio callbacks only enqueue a coalesced UI update. Unregister before replacing endpoints.
class SoundEvents final : public IAudioEndpointVolumeCallback, public IMMNotificationClient {
    std::atomic<ULONG> refs{1};
public:
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        if (!out) return E_POINTER;
        *out = nullptr;
        if (iid == IID_IUnknown || iid == __uuidof(IAudioEndpointVolumeCallback))
            *out = static_cast<IAudioEndpointVolumeCallback*>(this);
        else if (iid == __uuidof(IMMNotificationClient))
            *out = static_cast<IMMNotificationClient*>(this);
        else return E_NOINTERFACE;
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override {
        auto left = --refs;
        if (!left) delete this;
        return left;
    }
    HRESULT STDMETHODCALLTYPE OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA) override {
        RequestRefresh(SoundChanged);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(EDataFlow, ERole, LPCWSTR) override {
        RequestRefresh(DevicesChanged);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR, DWORD) override { RequestRefresh(DevicesChanged); return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR) override { RequestRefresh(DevicesChanged); return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR) override { RequestRefresh(DevicesChanged); return S_OK; }
    HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) override { return S_OK; }
};
[[clang::no_destroy]] ComPtr<SoundEvents> soundEvents;
[[clang::no_destroy]] ComPtr<IMMDeviceEnumerator> deviceEvents;
void DisconnectVolumeEvents() {
    if (!soundEvents) return;
    if (g_audio.out) g_audio.out->UnregisterControlChangeNotify(soundEvents.Get());
    for (auto& mic : g_audio.inputs) mic.endpoint->UnregisterControlChangeNotify(soundEvents.Get());
}
void OpenAudio() {
    g_audio.lastOpen=NowMs();
    ComPtr<IMMDeviceEnumerator> en;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator),nullptr,CLSCTX_ALL,IID_PPV_ARGS(&en)))) {
        g_audio.incomplete=true;
        return;
    }
    DisconnectVolumeEvents();
    if (!soundEvents) soundEvents.Attach(new SoundEvents);
    if (!deviceEvents && SUCCEEDED(en->RegisterEndpointNotificationCallback(soundEvents.Get()))) deviceEvents = en;
    ComPtr<IMMDevice> d;
    g_audio.out.Reset();
    if (SUCCEEDED(en->GetDefaultAudioEndpoint(eRender,eConsole,&d)))
        d->Activate(__uuidof(IAudioEndpointVolume),CLSCTX_ALL,nullptr,(void**)g_audio.out.GetAddressOf());
    std::wstring primary;
    d.Reset();
    if (SUCCEEDED(en->GetDefaultAudioEndpoint(eCapture,eConsole,&d))) {
        LPWSTR id=nullptr;
        if (SUCCEEDED(d->GetId(&id))) { primary=id; CoTaskMemFree(id); }
    }
    ComPtr<IMMDeviceCollection> devices;
    UINT n=0;
    g_audio.inputs.clear();
    g_audio.incomplete=FAILED(en->EnumAudioEndpoints(eCapture,DEVICE_STATE_ACTIVE,&devices)) ||
                       FAILED(devices->GetCount(&n));
    for (UINT i=0;i<n;++i) {
        CaptureVolume mic;
        LPWSTR id=nullptr;
        d.Reset();
        if (FAILED(devices->Item(i,&d)) ||
            FAILED(d->Activate(__uuidof(IAudioEndpointVolume),CLSCTX_ALL,nullptr,(void**)mic.endpoint.GetAddressOf())) ||
            FAILED(d->GetId(&id))) {g_audio.incomplete=true;continue;}
        mic.id=id; CoTaskMemFree(id);
        mic.primary=mic.id==primary;
        g_audio.inputs.push_back(std::move(mic));
    }
    if (g_audio.out) g_audio.out->RegisterControlChangeNotify(soundEvents.Get());
    for (auto& mic : g_audio.inputs) mic.endpoint->RegisterControlChangeNotify(soundEvents.Get());
}

bool InputsMuted(bool requireAll=true) {
    if ((requireAll && g_audio.incomplete) || g_audio.inputs.empty()) return false;
    for (auto& mic:g_audio.inputs) {
        BOOL mute=FALSE;
        if (FAILED(mic.endpoint->GetMute(&mute)) || !mute) return false;
    }
    return true;
}

// Re-read each endpoint: an unchecked SetMute must never be presented as a successful mute.
bool SwitchInputs() {
    OpenAudio();
    auto& ids=g_audio.mutedHere;
    // A device that failed activation must not trap the other microphones on mute.
    bool restore=InputsMuted(ids.empty());
    bool any=false,ok=!g_audio.incomplete;
    for (auto& mic:g_audio.inputs) {
        auto it=std::find(ids.begin(),ids.end(),mic.id);
        if (restore && (ids.empty() ? !mic.primary : it==ids.end())) continue;
        BOOL state=FALSE;
        if (FAILED(mic.endpoint->GetMute(&state))) {ok=false;continue;}
        if (!!state!=restore) continue;
        BOOL wanted=restore?FALSE:TRUE;
        if (FAILED(mic.endpoint->SetMute(wanted,nullptr)) ||
            FAILED(mic.endpoint->GetMute(&state)) || state!=wanted) {ok=false;continue;}
        any=true;
        if (!restore && it==ids.end()) ids.push_back(mic.id);
    }
    if (restore) ids.clear();
    return ok && any && InputsMuted()!=restore;
}

// Returns true when volume or mute changed.
bool PollAudio() {
    if (NowMs() - g_audio.lastOpen > 30000) OpenAudio();  // follow default device changes
    float v = -1;
    BOOL m = FALSE, mm = FALSE;
    if (g_audio.out) {
        g_audio.out->GetMasterVolumeLevelScalar(&v);
        g_audio.out->GetMute(&m);
    }
    mm = InputsMuted();
    bool changed = std::fabs(v - g_audio.volume) > 0.004f || g_audio.muted != !!m;
    g_audio.volume = v;
    g_audio.muted = m;
    g_audio.micMuted = mm;
    return changed;
}

void SetVolume(float v) {
    if (!g_audio.out) return;
    g_audio.out->SetMasterVolumeLevelScalar(std::clamp(v, 0.f, 1.f), nullptr);
    if (v > 0 && g_audio.muted) g_audio.out->SetMute(FALSE, nullptr);
}

void ToggleMute() { if (g_audio.out) g_audio.out->SetMute(!g_audio.muted, nullptr); }
// Input changes are dispatched by OnAudioSwitch outside rendering.

// Output devices, for the volume slider's right-click list. Windows has no public call that changes the default
// device; this is the interface its own sound settings use (present since Windows 7).
struct IPolicyConfig : IUnknown {  // {f8679f50-850a-41cf-9c72-430f290290c8}
    virtual HRESULT STDMETHODCALLTYPE GetMixFormat(PCWSTR, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDeviceFormat(PCWSTR, INT, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE ResetDeviceFormat(PCWSTR) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDeviceFormat(PCWSTR, void*, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProcessingPeriod(PCWSTR, INT, void*, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetProcessingPeriod(PCWSTR, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetShareMode(PCWSTR, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetShareMode(PCWSTR, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyValue(PCWSTR, const PROPERTYKEY&, PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetPropertyValue(PCWSTR, const PROPERTYKEY&, PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDefaultEndpoint(PCWSTR, ERole) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetEndpointVisibility(PCWSTR, INT) = 0;
};
constexpr GUID kPolicyConfigClient = {0x870af99c, 0x171d, 0x4f9e, {0xaf, 0x0d, 0xe6, 0x3d, 0xf4, 0x0c, 0x2b, 0xc9}};
constexpr GUID kIidPolicyConfig = {0xf8679f50, 0x850a, 0x41cf, {0x9c, 0x72, 0x43, 0x0f, 0x29, 0x02, 0x90, 0xc8}};

struct AudioDevice { std::wstring id, name; bool current = false; };

std::vector<AudioDevice> ListAudioDevices(EDataFlow flow) {
    std::vector<AudioDevice> out;
    ComPtr<IMMDeviceEnumerator> en;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&en)))) return out;
    std::wstring current;
    ComPtr<IMMDevice> def;
    if (SUCCEEDED(en->GetDefaultAudioEndpoint(flow, eConsole, &def))) {
        LPWSTR id = nullptr;
        if (SUCCEEDED(def->GetId(&id))) { current = id; CoTaskMemFree(id); }
    }
    ComPtr<IMMDeviceCollection> all;
    UINT n = 0;
    if (FAILED(en->EnumAudioEndpoints(flow, DEVICE_STATE_ACTIVE, &all)) || FAILED(all->GetCount(&n))) return out;
    static const PROPERTYKEY kFriendlyName = {{0xa45c254e, 0xdf1c, 0x4efd, {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}}, 14};
    for (UINT i = 0; i < n; i++) {
        ComPtr<IMMDevice> d;
        LPWSTR id = nullptr;
        if (FAILED(all->Item(i, &d)) || FAILED(d->GetId(&id))) continue;
        AudioDevice a;
        a.id = id;
        CoTaskMemFree(id);
        ComPtr<IPropertyStore> props;
        if (SUCCEEDED(d->OpenPropertyStore(STGM_READ, &props))) {
            PROPVARIANT v;
            PropVariantInit(&v);
            if (SUCCEEDED(props->GetValue(kFriendlyName, &v)) && v.vt == VT_LPWSTR && v.pwszVal) a.name = v.pwszVal;
            PropVariantClear(&v);
        }
        if (a.name.empty()) a.name = L"Audio device";
        a.current = a.id == current;
        out.push_back(a);
    }
    return out;
}
std::vector<AudioDevice> ListOutputDevices() { return ListAudioDevices(eRender); }

// Vista's version of the same interface: no ResetDeviceFormat, so SetDefaultEndpoint sits one slot earlier.
struct IPolicyConfigVista : IUnknown {  // {568b9108-44bf-40b4-9006-86afe5b5a620}
    virtual HRESULT STDMETHODCALLTYPE GetMixFormat(PCWSTR, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDeviceFormat(PCWSTR, INT, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDeviceFormat(PCWSTR, void*, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProcessingPeriod(PCWSTR, INT, void*, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetProcessingPeriod(PCWSTR, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetShareMode(PCWSTR, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetShareMode(PCWSTR, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyValue(PCWSTR, const PROPERTYKEY&, PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetPropertyValue(PCWSTR, const PROPERTYKEY&, PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDefaultEndpoint(PCWSTR, ERole) = 0;
};

std::wstring DefaultDeviceId(EDataFlow flow) {
    std::wstring current;
    ComPtr<IMMDeviceEnumerator> en;
    ComPtr<IMMDevice> def;
    LPWSTR id = nullptr;
    if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&en))) &&
        SUCCEEDED(en->GetDefaultAudioEndpoint(flow, eConsole, &def)) && SUCCEEDED(def->GetId(&id))) {
        current = id;
        CoTaskMemFree(id);
    }
    return current;
}



bool SetAudioDevice(const std::wstring& id, EDataFlow flow) {
#ifdef WP_TEST
    return false;  // the preview never switches the real device
#endif
    // Try each known version of the interface until Windows really reports the new default.
    static const GUID iids[] = {
        kIidPolicyConfig,                                                                    // Windows 7 and later
        {0xca286fc3, 0x91fd, 0x42c3, {0x8e, 0x9b, 0xca, 0xaf, 0xa6, 0x62, 0x42, 0xe3}},   // Windows 10
        {0x568b9108, 0x44bf, 0x40b4, {0x90, 0x06, 0x86, 0xaf, 0xe5, 0xb5, 0xa6, 0x20}}};  // Vista layout

    bool ok = false;
    for (int i = 0; i < 3 && !ok; i++) {
        void* p = nullptr;
        HRESULT hr = CoCreateInstance(kPolicyConfigClient, nullptr, CLSCTX_ALL, iids[i], &p);

        if (FAILED(hr) || !p) continue;
        for (ERole role : {eConsole, eMultimedia, eCommunications}) {
            HRESULT sr = i == 2 ? ((IPolicyConfigVista*)p)->SetDefaultEndpoint(id.c_str(), role)
                                : ((IPolicyConfig*)p)->SetDefaultEndpoint(id.c_str(), role);

        }
        ((IUnknown*)p)->Release();
        ok = DefaultDeviceId(flow) == id;

    }

    OpenAudio();  // the slider follows the new device at once
    PollAudio();
    return ok;
}

bool SetOutputDevice(const std::wstring& id) { return SetAudioDevice(id, eRender); }

// Ctrl+wheel on the bar: the next or previous speaker (output device) becomes the default. Shows its name.
void ShowMessage(const std::wstring& text, Col swatch);
void CycleOutputDevice(int step) {
    auto all = ListAudioDevices(eRender);
    if (all.empty()) { ShowMessage(L"No speakers", {0, 0, 0, 0}); return; }
    int cur = 0;
    for (int i = 0; i < (int)all.size(); i++) if (all[i].current) cur = i;
    int next = ((cur + step) % (int)all.size() + (int)all.size()) % (int)all.size();
    if (all.size() > 1 && !SetAudioDevice(all[next].id, eRender)) { ShowMessage(L"Couldn't switch the speaker", {0, 0, 0, 0}); return; }
    ShowMessage(L"Speaker: " + all[next].name, {0, 0, 0, 0});
}

// Device switches and lists talk to Windows' audio service, and a call to it can handle other window messages while
// it waits. Inside a frame that drew another surface in the middle of this one and the device was reset (the bar
// blinked away). So drawing code only asks, with WM_AUDIO_SWITCH, and the switch runs here between frames.
constexpr UINT WM_AUDIO_SWITCH = WM_APP + 333;  // wp: 0 cycle speakers by lp (+1/-1), 1 make g_audioPick default
std::wstring g_audioPick;
void RequestAudio(WPARAM what, LPARAM step = 0, const std::wstring& id = L"") {
    if (!id.empty()) g_audioPick = id;
    PostMessageW(g_msgWnd, WM_AUDIO_SWITCH, what, step);
}

// ============================================================================
// System numbers (UI thread)
// ============================================================================

struct Stats {
    float cpu = 0, ram = 0, swap = 0;
    double ramUsedGb = 0, ramTotalGb = 0, swapUsedGb = 0, swapTotalGb = 0;
    ULONGLONG idle = 0, total = 0;
    int battery = -1;
    bool charging = false, hasBattery = false;
} g_stats;

void PollStats() {
    FILETIME i, k, u;
    if (GetSystemTimes(&i, &k, &u)) {
        auto q = [](FILETIME f) { return (ULONGLONG(f.dwHighDateTime) << 32) | f.dwLowDateTime; };
        ULONGLONG idle = q(i), total = q(k) + q(u);
        if (g_stats.total && total > g_stats.total)
            g_stats.cpu = 1.f - float(idle - g_stats.idle) / float(total - g_stats.total);
        g_stats.idle = idle;
        g_stats.total = total;
    }
    MEMORYSTATUSEX ms{sizeof(ms)};
    if (GlobalMemoryStatusEx(&ms)) {
        g_stats.ram = ms.dwMemoryLoad / 100.f;
        g_stats.ramTotalGb = ms.ullTotalPhys / 1073741824.0;
        g_stats.ramUsedGb = (ms.ullTotalPhys - ms.ullAvailPhys) / 1073741824.0;
        double commitUsed = double(ms.ullTotalPageFile - ms.ullAvailPageFile);
        double physUsed = double(ms.ullTotalPhys - ms.ullAvailPhys);
        double swapTotal = double(ms.ullTotalPageFile) - double(ms.ullTotalPhys);
        double swapUsed = std::max(0.0, commitUsed - physUsed);
        g_stats.swapTotalGb = std::max(0.0, swapTotal) / 1073741824.0;
        g_stats.swapUsedGb = std::min(swapUsed, std::max(0.0, swapTotal)) / 1073741824.0;
        g_stats.swap = swapTotal > 0 ? float(std::min(1.0, swapUsed / swapTotal)) : 0;
    }
    SYSTEM_POWER_STATUS ps{};
    if (GetSystemPowerStatus(&ps)) {
        g_stats.hasBattery = ps.BatteryFlag != 128 && ps.BatteryFlag != 255 && ps.BatteryLifePercent <= 100;
        g_stats.battery = g_stats.hasBattery ? ps.BatteryLifePercent : -1;
        g_stats.charging = ps.ACLineStatus == 1;
    }
}

// ============================================================================
// Worker thread: WinRT media, notifications, radios, network, brightness
// ============================================================================

struct Note {
    uint32_t id = 0;
    std::wstring app, title, body, aumid;
    int64_t time = 0;  // unix seconds
    std::shared_ptr<std::vector<uint8_t>> logo, avatar;  // app logo; sender picture from the toast payload
    std::wstring source;
    bool canReply = false;  // the stored toast has a reply box
};

// Worker-only local usage reader. Never persist session content or contact an API.
struct AiUsage {
    int left[2]{-1,-1};
    int64_t reset[2]{};
    int64_t sampled{};
    std::wstring stamp;
    bool operator==(const AiUsage&) const = default;
};
bool ReadCodexEvent(std::string_view line,AiUsage& best) {
    if (line.size()>16384 || !line.starts_with("{\"timestamp\":\"") ||
        !line.contains("\"type\":\"event_msg\",\"payload\":{\"type\":\"token_count\"") ||
        !line.contains("\"rate_limits\":{")) return false;
    using namespace winrt::Windows::Data::Json;
    try {
        auto ev=JsonObject::Parse(winrt::to_hstring(line));
        auto payload=ev.GetNamedObject(L"payload");
        if (ev.GetNamedString(L"type")!=L"event_msg" || payload.GetNamedString(L"type")!=L"token_count") return false;
        auto limits=payload.GetNamedObject(L"rate_limits");
        if (limits.GetNamedString(L"limit_id",L"codex")!=L"codex") return false;
        AiUsage u;
        u.stamp=ev.GetNamedString(L"timestamp").c_str();
        if (u.stamp.size()<19 || u.stamp.size()>40 || u.stamp<=best.stamp) return false;
        for (auto name:{L"primary",L"secondary"}) {
            auto part=limits.GetNamedObject(name,nullptr);
            if (!part) continue;
            double minutes=part.GetNamedNumber(L"window_minutes",0.);
            int i=minutes==300?0:minutes==10080?1:-1;
            double used=part.GetNamedNumber(L"used_percent",-1.);
            if (i<0 || used<0 || used>100) continue;
            u.left[i]=(int)std::lround(100-used);
            u.reset[i]=(int64_t)part.GetNamedNumber(L"resets_at",0.);
        }
        SYSTEMTIME st{};
        if (swscanf_s(u.stamp.c_str(),L"%hu-%hu-%huT%hu:%hu:%hu",&st.wYear,&st.wMonth,&st.wDay,&st.wHour,&st.wMinute,&st.wSecond)!=6) return false;
        FILETIME ft{};
        if (!SystemTimeToFileTime(&st,&ft)) return false;
        u.sampled=(int64_t(((ULONGLONG)ft.dwHighDateTime<<32)|ft.dwLowDateTime)/10000000)-11644473600LL;
        best=std::move(u);
        return true;
    } catch (...) {return false;}
}
struct UsageFile { ULONGLONG modified; std::wstring path; };
void FindUsageFiles(const std::wstring& path,int depth,std::vector<UsageFile>& files) {
    WIN32_FIND_DATAW fd{};
    HANDLE search=FindFirstFileW((path+(depth?L"\\*":L"\\rollout-*.jsonl")).c_str(),&fd);
    if (search==INVALID_HANDLE_VALUE) return;
    do {
        if (g_exiting) break;
        if (fd.dwFileAttributes&FILE_ATTRIBUTE_REPARSE_POINT) continue;
        bool dir=fd.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY;
        std::wstring name=fd.cFileName;
        if (depth && dir && name.size()==(depth==3?4:2) && name.find_first_not_of(L"0123456789")==std::wstring::npos)
            FindUsageFiles(path+L"\\"+name,depth-1,files);
        if (!depth && !dir) files.push_back({(ULONGLONG(fd.ftLastWriteTime.dwHighDateTime)<<32)|fd.ftLastWriteTime.dwLowDateTime,path+L"\\"+name});
    } while (FindNextFileW(search,&fd));
    FindClose(search);
}
AiUsage LocalCodexUsage() {
    wchar_t home[1024]{};
    DWORD n=GetEnvironmentVariableW(L"CODEX_HOME",home,ARRAYSIZE(home));
    bool custom=n!=0;
    if (!custom) n=GetEnvironmentVariableW(L"USERPROFILE",home,ARRAYSIZE(home));
    if (!n || n>=ARRAYSIZE(home) || home[1]!=L':' || home[2]!=L'\\') return {};
    std::vector<UsageFile> files;
    FindUsageFiles(std::wstring(home)+(custom?L"\\sessions":L"\\.codex\\sessions"),3,files);
    std::sort(files.begin(),files.end(),[](auto& a,auto& b){return a.modified>b.modified;});
    static std::map<std::wstring,std::pair<ULONGLONG,AiUsage>> cache;
    if (cache.size()>16) cache.clear();
    AiUsage best;
    for (size_t i=0;i<std::min<size_t>(4,files.size()) && !g_exiting;++i) {
        auto& f=files[i];
        auto& [stamp,last]=cache[f.path];
        if (stamp!=f.modified) {
            HANDLE h=CreateFileW(f.path.c_str(),GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
                                 nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
            if (h==INVALID_HANDLE_VALUE) continue;
            LARGE_INTEGER size{},start{};
            DWORD got=0;
            std::string tail(512*1024,'\0');
            if (GetFileSizeEx(h,&size)) {
                start.QuadPart=std::max<LONGLONG>(0,size.QuadPart-(LONGLONG)tail.size());
                if (SetFilePointerEx(h,start,nullptr,FILE_BEGIN)) ReadFile(h,tail.data(),(DWORD)tail.size(),&got,nullptr);
            }
            CloseHandle(h);
            if (!got) continue;
            stamp=f.modified;
            std::string_view data(tail.data(),got);
            while (!data.empty()) {
                auto pos=data.rfind('\n');
                if (pos==data.npos && start.QuadPart) break;
                if (ReadCodexEvent(data.substr(pos+1),last) || pos==data.npos) break;
                data=data.substr(0,pos);
            }
        }
        if (last.stamp>best.stamp) best=last;
    }
    return best;
}
enum { AiCodex, AiClaude, AiGravity, AiCount };
const wchar_t* aiNames[]={L"Codex", L"Claude", L"Antigravity"};
std::atomic<unsigned> aiMask{};
std::wstring LocalAiPath(const wchar_t* suffix) {
    wchar_t local[1024]{};
    DWORD n=GetEnvironmentVariableW(L"LOCALAPPDATA",local,ARRAYSIZE(local));
    if (!n || n>=ARRAYSIZE(local) || local[1]!=L':' || local[2]!=L'\\') return {};
    return std::wstring(local)+suffix;
}
using AiJson=winrt::Windows::Data::Json::JsonObject;
AiUsage ReadClaudePlan(const AiJson& plan) {
    AiUsage u;
    auto samples=plan.GetNamedArray(L"samples");
    for (uint32_t i=samples.Size();i>0;--i) {
        auto sample=samples.GetObjectAt(i-1);
        auto v=sample.GetNamedObject(L"u",nullptr);
        if (!v) continue;
        u.sampled=(int64_t)(sample.GetNamedNumber(L"t",0.)/1000);
        for (int j=0;j<2;++j) {
            double used=v.GetNamedNumber(j?L"sd":L"fh",-1.);
            if (used>=0 && used<=100) u.left[j]=100-(int)std::lround(used);
        }
        break;
    }
    return u;
}
AiUsage LocalClaudeUsage() {
    for (auto suffix:{L"\\Claude-Data\\claude_pzs8sxrjxfjjc\\plan-usage-history.json",L"\\Claude\\plan-usage-history.json"}) {
        auto path=LocalAiPath(suffix);
        HANDLE h=CreateFileW(path.c_str(),GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
                             nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
        if (h==INVALID_HANDLE_VALUE) continue;
        LARGE_INTEGER n{};
        DWORD got=0;
        std::string data;
        if (GetFileSizeEx(h,&n) && n.QuadPart>0 && n.QuadPart<=4*1024*1024) {
            data.resize((size_t)n.QuadPart);
            ReadFile(h,data.data(),(DWORD)data.size(),&got,nullptr);
        }
        CloseHandle(h);
        if (got && got==data.size()) return ReadClaudePlan(AiJson::Parse(winrt::to_hstring(data)));
    }
    return {};
}
AiUsage ParseAgy(const std::string& output) {
    AiUsage u;
    auto root=AiJson::Parse(winrt::to_hstring(output));
    auto cmd=root.GetNamedObject(L"command");
    if (cmd.GetNamedString(L"name",L"")!=L"usage") return {};
    auto groups=cmd.GetNamedObject(L"data").GetNamedArray(L"groups");
    for (unsigned i=0;i<groups.Size();++i) {
        auto buckets=groups.GetObjectAt(i).GetNamedArray(L"buckets");
        for (unsigned j=0;j<buckets.Size();++j) {
            auto b=buckets.GetObjectAt(j);
            auto window=Lower(b.GetNamedString(L"window",L"").c_str());
            int k=window==L"weekly"?1:(window==L"5h" || window==L"five_hour" || window==L"five_hourly" ||
                    window==L"5_hour" || window==L"five_hours" || window==L"rolling_5h" || window==L"fivehour")?0:-1;
            double fraction=b.GetNamedNumber(L"remaining_fraction",-1.);
            if (k<0 || fraction<0 || fraction>1) continue;
            int left=(int)std::lround(fraction*100);
            if (u.left[k]>=0 && u.left[k]<=left) continue;
            u.left[k]=left;
            u.reset[k]=0;
            auto date=b.GetNamedString(L"reset_time",L"");
            SYSTEMTIME st{};
            FILETIME ft{};
            if (date.size()>=20 && date[date.size()-1]==L'Z' &&
                swscanf_s(date.c_str(),L"%hu-%hu-%huT%hu:%hu:%hu",&st.wYear,&st.wMonth,&st.wDay,&st.wHour,&st.wMinute,&st.wSecond)==6 &&
                SystemTimeToFileTime(&st,&ft))
                u.reset[k]=(int64_t(((ULONGLONG)ft.dwHighDateTime<<32)|ft.dwLowDateTime)/10000000)-11644473600LL;
        }
    }
    u.sampled=time(nullptr);
    return u;
}
// Only the explicitly installed CLI, no shell, no PATH lookup, no temporary files.
// Pump stdout incrementally on the existing worker so media and notification polling continue.
struct AgyPoll {
    HANDLE process{}, reader{};
    ULONGLONG started{}, next{};
    std::string output;
    void stop() {
        if (process) {
            if (WaitForSingleObject(process,0)==WAIT_TIMEOUT) TerminateProcess(process,1);
            CloseHandle(process);
        }
        if (reader) CloseHandle(reader);
        process=reader=nullptr;
        output.clear();
    }
    ~AgyPoll(){stop();}
    bool start() {
        auto exe=LocalAiPath(L"\\agy\\bin\\agy.exe");
        if (exe.empty() || GetFileAttributesW(exe.c_str())==INVALID_FILE_ATTRIBUTES) return false;
        SECURITY_ATTRIBUTES sa{sizeof(sa),nullptr,TRUE};
        HANDLE writer{};
        if (!CreatePipe(&reader,&writer,&sa,65536)) return false;
        SetHandleInformation(reader,HANDLE_FLAG_INHERIT,0);
        HANDLE nul=CreateFileW(L"NUL",GENERIC_READ|GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE,&sa,OPEN_EXISTING,0,nullptr);
        STARTUPINFOEXW si{};
        si.StartupInfo.cb=sizeof(si);
        si.StartupInfo.dwFlags=STARTF_USESTDHANDLES|STARTF_USESHOWWINDOW;
        si.StartupInfo.wShowWindow=SW_HIDE;
        si.StartupInfo.hStdInput=si.StartupInfo.hStdError=nul;
        si.StartupInfo.hStdOutput=writer;
        PROCESS_INFORMATION pi{};
        SIZE_T bytes{};
        InitializeProcThreadAttributeList(nullptr,1,0,&bytes);
        std::vector<BYTE> buf(bytes);
        si.lpAttributeList=(LPPROC_THREAD_ATTRIBUTE_LIST)buf.data();
        HANDLE handles[]{writer,nul};
        std::wstring line=L"\""+exe+L"\" usage --json";
        if (nul!=INVALID_HANDLE_VALUE && InitializeProcThreadAttributeList(si.lpAttributeList,1,0,&bytes)) {
            if (UpdateProcThreadAttribute(si.lpAttributeList,0,PROC_THREAD_ATTRIBUTE_HANDLE_LIST,handles,sizeof(handles),nullptr,nullptr)
                && CreateProcessW(exe.c_str(),line.data(),nullptr,nullptr,TRUE,CREATE_NO_WINDOW|EXTENDED_STARTUPINFO_PRESENT,
                                  nullptr,exe.substr(0,exe.rfind(L'\\')).c_str(),&si.StartupInfo,&pi)) {
                process=pi.hProcess;
                CloseHandle(pi.hThread);
            }
            DeleteProcThreadAttributeList(si.lpAttributeList);
        }
        CloseHandle(writer);
        if (nul!=INVALID_HANDLE_VALUE) CloseHandle(nul);
        if (!process) stop();
        return process!=nullptr;
    }
    bool step(AiUsage& u) {
        auto now=GetTickCount64();
        if (!process) {
            if (now<next) return false;
            started=now; next=now+300000;
            if (!start()) {u={};return true;}
        }
        DWORD status=WaitForSingleObject(process,0);
        DWORD n{};
        while (PeekNamedPipe(reader,nullptr,0,nullptr,&n,nullptr) && n) {
            char buf[4096]{};
            if (!ReadFile(reader,buf,std::min<DWORD>(n,sizeof(buf)),&n,nullptr) || !n) break;
            output.append(buf,n);
            if (output.size()>262144) {stop();u={};return true;}
        }
        if (status==WAIT_TIMEOUT && now-started<20000) return false;
        DWORD exitCode{};
        u={};
        if (status==WAIT_OBJECT_0 && GetExitCodeProcess(process,&exitCode) && !exitCode)
            try {u=ParseAgy(output);} catch (...) {}
        stop();
        return true;
    }
};

struct Shared {
    AiUsage usage[AiCount];
    std::mutex m;
    // media
    bool hasMedia = false, playing = false;
    std::wstring title, artist, album, source;
    double position = 0, duration = 0, updated = 0;  // seconds; updated = NowMs at read
    std::vector<uint8_t> art;
    uint32_t artVersion = 0;
    // notifications
    int access = 0;  // 0 unknown, 1 allowed, 2 denied
    std::vector<Note> notes;
    bool quiet = false;
    // radios / network
    int wifi = -1, bluetooth = -1;  // -1 unknown, 0 off, 1 on
    std::wstring network;
    bool wlan = false, online = false;
    int bars = 0;
    // brightness 0..100, -1 unknown
    int brightness = -1;
    double brightSetAt = -1e9;  // the user set it: reads lag behind while the display ramps, so they wait
    uint32_t version = 0;
} g_shared;

std::mutex g_cmdLock;
std::vector<std::function<void()>> g_cmds;
HANDLE g_workEvent;
[[clang::no_destroy]] std::thread g_worker;

void Work(std::function<void()> f) {
    {
        std::lock_guard<std::mutex> l(g_cmdLock);
        g_cmds.push_back(std::move(f));
    }
    if (g_workEvent) SetEvent(g_workEvent);
}

void Notify() {
    if (g_msgWnd) PostMessageW(g_msgWnd, WM_SHELL_DATA, 0, 0);
}

namespace wf = winrt::Windows::Foundation;
namespace wmc = winrt::Windows::Media::Control;
namespace wun = winrt::Windows::UI::Notifications;
namespace wr = winrt::Windows::Devices::Radios;

wmc::GlobalSystemMediaTransportControlsSessionManager g_media{nullptr};
std::wstring g_artKey;

wmc::GlobalSystemMediaTransportControlsSession CurrentSession() {
    try {
        if (!g_media) g_media = wmc::GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get();
        return g_media ? g_media.GetCurrentSession() : nullptr;
    } catch (...) {
        g_media = nullptr;
        return nullptr;
    }
}

void PollMedia() {
    auto s = CurrentSession();
    bool has = false, playing = false;
    std::wstring title, artist, album, source;
    double pos = 0, dur = 0;
    std::vector<uint8_t> art;
    bool newArt = false;
    if (s) {
        try {
            auto info = s.GetPlaybackInfo();
            playing = info.PlaybackStatus() == wmc::GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
            auto props = s.TryGetMediaPropertiesAsync().get();
            title = props.Title().c_str();
            artist = props.Artist().c_str();
            album = props.AlbumTitle().c_str();
            source = s.SourceAppUserModelId().c_str();
            has = !title.empty();
            auto tl = s.GetTimelineProperties();
            dur = std::chrono::duration<double>(tl.EndTime() - tl.StartTime()).count();
            pos = std::chrono::duration<double>(tl.Position() - tl.StartTime()).count();
            if (playing) {
                auto last = tl.LastUpdatedTime();
                auto now = winrt::clock::now();
                double since = std::chrono::duration<double>(now - last).count();
                if (since > 0 && since < 36000) pos += since;
            }
            if (dur > 0) pos = std::clamp(pos, 0.0, dur);
            std::wstring key = title + L"\x1f" + artist + L"\x1f" + album;
            if (key != g_artKey) {
                g_artKey = key;
                newArt = true;
                if (auto th = props.Thumbnail()) {
                    auto stream = th.OpenReadAsync().get();
                    uint64_t size = stream.Size();
                    if (size > 0 && size < 16 * 1024 * 1024) {
                        winrt::Windows::Storage::Streams::DataReader reader(stream);
                        reader.LoadAsync((uint32_t)size).get();
                        art.resize((size_t)size);
                        reader.ReadBytes(art);
                    }
                }
            }
        } catch (...) {
        }
    } else if (!g_artKey.empty()) {
        g_artKey.clear();
        newArt = true;
    }
    std::lock_guard<std::mutex> l(g_shared.m);
    // A jump of the position (seek in the player itself) also counts as a change.
    double predicted = g_shared.position + (g_shared.playing ? (NowMs() - g_shared.updated) / 1000.0 : 0);
    bool jumped = dur > 0 && std::fabs(pos - predicted) > 1.5;
    bool changed = jumped || dur != g_shared.duration || has != g_shared.hasMedia || playing != g_shared.playing || title != g_shared.title || artist != g_shared.artist;
    g_shared.hasMedia = has;
    g_shared.playing = playing;
    g_shared.title = title;
    g_shared.artist = artist;
    g_shared.album = album;
    g_shared.source = source;
    g_shared.position = pos;
    g_shared.duration = dur;
    g_shared.updated = NowMs();
    if (newArt) {
        g_shared.art = std::move(art);
        g_shared.artVersion++;
        changed = true;
    }
    if (changed) DIAG(L"media has=%d playing=%d title=%ls pos=%.1f dur=%.1f art=%d\n", has, playing, title.c_str(), pos, dur, (int)g_shared.art.size());
    if (changed) g_shared.version++;
}

void MediaCommand(int k) {  // 0 toggle, -1 previous, 1 next
    if (k == 0) {
        // Show the new state at once; the next poll confirms it.
        std::lock_guard<std::mutex> l(g_shared.m);
        if (g_shared.hasMedia) {
            g_shared.playing = !g_shared.playing;
            g_shared.updated = NowMs();
            g_shared.version++;
        }
    } else {
        // Previous / next: the new track starts from zero.
        std::lock_guard<std::mutex> l(g_shared.m);
        if (g_shared.hasMedia) {
            g_shared.position = 0;
            g_shared.updated = NowMs();
            g_shared.version++;
        }
    }
    Notify();
    Work([k] {
        auto s = CurrentSession();
        try {
            if (s) {
                if (k == 0) s.TryTogglePlayPauseAsync().get();
                else if (k < 0) s.TrySkipPreviousAsync().get();
                else s.TrySkipNextAsync().get();
            } else {
                BYTE vk = k == 0 ? VK_MEDIA_PLAY_PAUSE : k < 0 ? VK_MEDIA_PREV_TRACK : VK_MEDIA_NEXT_TRACK;
                keybd_event(vk, 0, 0, 0);
                keybd_event(vk, 0, KEYEVENTF_KEYUP, 0);
            }
        } catch (...) {
        }
        Sleep(300);  // players publish the new state a moment later
        PollMedia();
        Notify();
    });
}

void SeekMedia(double fraction) {
    {
        // Move the bar and the panel at once; the player confirms on the next poll.
        std::lock_guard<std::mutex> l(g_shared.m);
        if (g_shared.duration > 0) {
            g_shared.position = fraction * g_shared.duration;
            g_shared.updated = NowMs();
            g_shared.version++;
        }
    }
    Notify();
    Work([fraction] {
        auto s = CurrentSession();
        try {
            if (s) {
                auto tl = s.GetTimelineProperties();
                auto span = tl.EndTime() - tl.StartTime();
                auto to = tl.StartTime() + std::chrono::duration_cast<wf::TimeSpan>(span * fraction);
                s.TryChangePlaybackPositionAsync(to.count()).get();
            }
        } catch (...) {
        }
        Sleep(250);
        PollMedia();
        Notify();
    });
}

bool g_accessAsked = false;

// The listener worker owns the encoded logo cache. Only the UI thread creates D2D bitmaps.
using NoteLogo = std::shared_ptr<std::vector<uint8_t>>;
NoteLogo ReadNoteLogo(const wun::UserNotification& n,const std::wstring& key) {
    static std::map<std::wstring,std::pair<NoteLogo,double>> cache;
    if (cache.size()>128) cache.clear();
    auto& entry=cache[key];
    if (entry.second>NowMs()) return entry.first;
    entry.second=NowMs()+60000;
    try {
        auto stream=n.AppInfo().DisplayInfo().GetLogo({64,64}).OpenReadAsync().get();
        auto count=stream.Size();
        if (count && count<=1048576) {
            winrt::Windows::Storage::Streams::DataReader reader(stream);
            if (reader.LoadAsync((uint32_t)count).get()==count) {
                auto data=std::make_shared<std::vector<uint8_t>>((size_t)count);
                reader.ReadBytes(*data);
                entry.first=data;
                entry.second=NowMs()+1800000;
            }
        }
    } catch (...) {}
    return entry.first;
}

// Apps such as WhatsApp replace their previous toast with each new message, so Windows keeps only the newest one.
// The panel keeps its own copy of every notification it has seen until the user dismisses or clears it here.
// Used only on the worker thread (PollNotes and DismissNotes run there).
std::map<uint32_t,Note> g_noteHistory;
void KeepNoteHistory(std::vector<Note>& notes) {
    std::set<uint32_t> live;
    for (auto& n:notes) { live.insert(n.id); g_noteHistory[n.id]=n; }
    for (auto& [id,n]:g_noteHistory) if (!live.count(id)) notes.push_back(n);
    std::sort(notes.begin(), notes.end(), [](const Note& a, const Note& b) { return a.time != b.time ? a.time > b.time : a.id > b.id; });
    if (notes.size()>100) {
        for (size_t i=100;i<notes.size();++i) g_noteHistory.erase(notes[i].id);
        notes.resize(100);
    }
}

#if !defined(WP_TEST) && !defined(WP_STANDALONE)
void ResolvePanelSources(std::vector<Note>&);
void ClosePanelSources();
#else
void ResolvePanelSources(std::vector<Note>&) {}
void ClosePanelSources() {}
#endif

void PollNotes() {
    int access = 0;
    std::vector<Note> notes;
    bool quiet = false;
    try {
        auto lis = winrt::Windows::UI::Notifications::Management::UserNotificationListener::Current();
        auto st = lis.GetAccessStatus();
        if (st == winrt::Windows::UI::Notifications::Management::UserNotificationListenerAccessStatus::Unspecified && !g_accessAsked) {
            g_accessAsked = true;
            try { st = lis.RequestAccessAsync().get(); } catch (...) {}
        }
        access = st == winrt::Windows::UI::Notifications::Management::UserNotificationListenerAccessStatus::Allowed ? 1 : 2;
        if (access == 1) {
            auto list = lis.GetNotificationsAsync(wun::NotificationKinds::Toast).get();
            for (auto const& n : list) {
                Note x;
                x.id = n.Id();
                try { x.app = n.AppInfo().DisplayInfo().DisplayName().c_str(); } catch (...) {}
                try { x.aumid = n.AppInfo().AppUserModelId().c_str(); } catch (...) {}
                x.time = std::chrono::duration_cast<std::chrono::seconds>(winrt::clock::to_sys(n.CreationTime()).time_since_epoch()).count();
                try {
                    auto binding = n.Notification().Visual().GetBinding(wun::KnownNotificationBindings::ToastGeneric());
                    if (binding) {
                        int k = 0;
                        for (auto const& t : binding.GetTextElements()) {
                            std::wstring s = t.Text().c_str();
                            if (k++ == 0) x.title = s;
                            else x.body += (x.body.empty() ? L"" : L"\n") + s;
                        }
                    }
                } catch (...) {}
                x.app=Trim(x.app);
                x.source=Lower(Trim(x.aumid));
                if (x.source.empty()) x.source=Lower(x.app);
                if (x.source.empty()) x.source=L"unknown:"+std::to_wstring(x.id);
                x.logo=ReadNoteLogo(n,x.source);
                notes.push_back(std::move(x));
            }
            try { ResolvePanelSources(notes); } catch (...) {}
            KeepNoteHistory(notes);
        }
    } catch (...) {
        access = 2;
    }
    try {
        quiet = wun::ToastNotificationManager::GetDefault().NotificationMode() != wun::ToastNotificationMode::Unrestricted;
    } catch (...) {
    }
    std::lock_guard<std::mutex> l(g_shared.m);
    bool changed = access != g_shared.access || quiet != g_shared.quiet || notes.size() != g_shared.notes.size();
    for (size_t i=0;!changed && i<notes.size();++i) {
        auto& fresh=notes[i]; auto& old=g_shared.notes[i];
        changed=fresh.id!=old.id || fresh.source!=old.source || fresh.app!=old.app || fresh.avatar!=old.avatar || fresh.canReply!=old.canReply || fresh.title!=old.title ||
                fresh.body!=old.body || fresh.time!=old.time || fresh.logo!=old.logo;
    }
    g_shared.access = access;
    g_shared.quiet = quiet;
    g_shared.notes = std::move(notes);
    if (changed) g_shared.version++;
}

void DismissNotes(std::vector<uint32_t> ids, bool all) {
    Work([ids, all] {
        try {
            auto lis = winrt::Windows::UI::Notifications::Management::UserNotificationListener::Current();
            if (all) lis.ClearNotifications();
            else for (auto id : ids) lis.RemoveNotification(id);
        } catch (...) {
        }
        if (all) g_noteHistory.clear();
        else for (auto id : ids) g_noteHistory.erase(id);
        PollNotes();
        Notify();
    });
}

std::vector<wr::Radio> g_radios;
bool g_radiosReady = false;

void PollRadios() {
    try {
        if (!g_radiosReady) {
            g_radiosReady = true;
            if (wr::Radio::RequestAccessAsync().get() == wr::RadioAccessStatus::Allowed)
                for (auto const& r : wr::Radio::GetRadiosAsync().get()) g_radios.push_back(r);
        }
    } catch (...) {
    }
    int wifi = -1, bt = -1;
    for (auto& r : g_radios) {
        try {
            int on = r.State() == wr::RadioState::On ? 1 : 0;
            if (r.Kind() == wr::RadioKind::WiFi) wifi = std::max(wifi, on);
            if (r.Kind() == wr::RadioKind::Bluetooth) bt = std::max(bt, on);
        } catch (...) {
        }
    }
    std::wstring name;
    bool wlan = false, online = false;
    int bars = 0;
    try {
        auto p = winrt::Windows::Networking::Connectivity::NetworkInformation::GetInternetConnectionProfile();
        if (p) {
            online = p.GetNetworkConnectivityLevel() == winrt::Windows::Networking::Connectivity::NetworkConnectivityLevel::InternetAccess;
            name = p.ProfileName().c_str();
            wlan = p.IsWlanConnectionProfile();
            auto b = p.GetSignalBars();
            if (b) bars = b.Value();
        }
    } catch (...) {
    }
    std::lock_guard<std::mutex> l(g_shared.m);
    bool changed = wifi != g_shared.wifi || bt != g_shared.bluetooth || name != g_shared.network || wlan != g_shared.wlan || online != g_shared.online || bars != g_shared.bars;
    g_shared.wifi = wifi;
    g_shared.bluetooth = bt;
    g_shared.network = name;
    g_shared.wlan = wlan;
    g_shared.online = online;
    g_shared.bars = bars;
    if (changed) g_shared.version++;
}

void ToggleRadio(bool wifi) {
    Work([wifi] {
        bool done = false;
        for (auto& r : g_radios) {
            try {
                if (r.Kind() != (wifi ? wr::RadioKind::WiFi : wr::RadioKind::Bluetooth)) continue;
                auto to = r.State() == wr::RadioState::On ? wr::RadioState::Off : wr::RadioState::On;
                done = r.SetStateAsync(to).get() == wr::RadioAccessStatus::Allowed;
            } catch (...) {
            }
        }
        if (!done) ShellExecuteW(nullptr, nullptr, wifi ? L"ms-settings:network-wifi" : L"ms-settings:bluetooth", nullptr, nullptr, SW_SHOWNORMAL);
        PollRadios();
        Notify();
    });
}

// Brightness: WMI for built-in panels, DDC/CI for external monitors.
int ReadBrightnessWmi(bool set = false, int value = 0) {
    ComPtr<IWbemLocator> loc;
    ComPtr<IWbemServices> svc;
    if (FAILED(CoCreateInstance(CLSID_WbemLocator, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&loc)))) return -1;
    BSTR ns = SysAllocString(L"ROOT\\WMI");
    HRESULT hr = loc->ConnectServer(ns, nullptr, nullptr, nullptr, 0, nullptr, nullptr, &svc);
    SysFreeString(ns);
    if (FAILED(hr)) return -1;
    CoSetProxyBlanket(svc.Get(), RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE, nullptr, RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE, nullptr, EOAC_NONE);
    int result = -1;
    BSTR lang = SysAllocString(L"WQL");
    BSTR q = SysAllocString(set ? L"SELECT * FROM WmiMonitorBrightnessMethods" : L"SELECT CurrentBrightness FROM WmiMonitorBrightness");
    ComPtr<IEnumWbemClassObject> en;
    if (SUCCEEDED(svc->ExecQuery(lang, q, WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY, nullptr, &en))) {
        ComPtr<IWbemClassObject> obj;
        ULONG got = 0;
        if (SUCCEEDED(en->Next(2000, 1, &obj, &got)) && got) {
            VARIANT v;
            VariantInit(&v);
            if (!set) {
                if (SUCCEEDED(obj->Get(L"CurrentBrightness", 0, &v, nullptr, nullptr))) result = v.bVal;
                VariantClear(&v);
            } else if (SUCCEEDED(obj->Get(L"__PATH", 0, &v, nullptr, nullptr))) {
                ComPtr<IWbemClassObject> cls, inDef, inst;
                BSTR clsName = SysAllocString(L"WmiMonitorBrightnessMethods");
                BSTR method = SysAllocString(L"WmiSetBrightness");
                if (SUCCEEDED(svc->GetObject(clsName, 0, nullptr, &cls, nullptr)) &&
                    SUCCEEDED(cls->GetMethod(method, 0, &inDef, nullptr)) && SUCCEEDED(inDef->SpawnInstance(0, &inst))) {
                    VARIANT t, b;
                    t.vt = VT_I4; t.lVal = 0;
                    b.vt = VT_UI1; b.bVal = (BYTE)value;
                    inst->Put(L"Timeout", 0, &t, 0);
                    inst->Put(L"Brightness", 0, &b, 0);
                    if (SUCCEEDED(svc->ExecMethod(v.bstrVal, method, 0, nullptr, inst.Get(), nullptr, nullptr))) result = value;
                }
                SysFreeString(clsName);
                SysFreeString(method);
                VariantClear(&v);
            }
        }
    }
    SysFreeString(q);
    SysFreeString(lang);
    return result;
}

// DDC/CI brightness of one display (external monitors).
int DdcBrightness(HMONITOR hm, bool set, int value) {
    DWORD n = 0;
    if (!hm || !GetNumberOfPhysicalMonitorsFromHMONITOR(hm, &n) || !n) return -1;
    std::vector<PHYSICAL_MONITOR> pm(n);
    if (!GetPhysicalMonitorsFromHMONITOR(hm, n, pm.data())) return -1;
    int result = -1;
    DWORD lo = 0, cur = 0, hi = 0;
    if (GetMonitorBrightness(pm[0].hPhysicalMonitor, &lo, &cur, &hi) && hi > lo) {
        if (set) {
            if (SetMonitorBrightness(pm[0].hPhysicalMonitor, lo + (hi - lo) * value / 100)) result = value;
        } else result = int((cur - lo) * 100 / (hi - lo));
    }
    DestroyPhysicalMonitors(n, pm.data());
    return result;
}

// Per display: 1 built-in panel (WMI), 2 DDC/CI, 3 not adjustable. The worker owns these maps.
std::map<HMONITOR, int> g_brightModes;
std::map<HMONITOR, int> g_brightValues;
std::atomic<HMONITOR> g_brightMon{nullptr};  // display the sidebar slider and the bar scroll act on

int ReadBrightnessOf(HMONITOR hm) {
    int& mode = g_brightModes[hm];
    int b = -1;
    if (mode == 0 || mode == 2) {
        b = DdcBrightness(hm, false, 0);
        if (b >= 0) mode = 2;
    }
    if (b < 0 && (mode == 0 || mode == 1)) {
        b = ReadBrightnessWmi();
        mode = b >= 0 ? 1 : 3;
    }
    if (b >= 0) g_brightValues[hm] = b;
    return b;
}

void WriteBrightnessOf(HMONITOR hm, int v) {
    int mode = g_brightModes[hm];
    if (mode == 0) { ReadBrightnessOf(hm); mode = g_brightModes[hm]; }
    if (mode == 1) ReadBrightnessWmi(true, v);
    else if (mode == 2) DdcBrightness(hm, true, v);
    if (mode == 1 || mode == 2) g_brightValues[hm] = v;
}

void PublishBrightness(int b, bool user = false) {
    std::lock_guard<std::mutex> l(g_shared.m);
    if (user) g_shared.brightSetAt = NowMs();
    else if (NowMs() - g_shared.brightSetAt < 4000) return;  // a read in the middle of the display's own fade
    if (b != g_shared.brightness) {
        g_shared.brightness = b;
        g_shared.version++;
    }
}

void PollBrightness() {
    HMONITOR hm = g_brightMon.load();
    if (!hm) hm = MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
    PublishBrightness(ReadBrightnessOf(hm));
}

// Point the slider at another display and read its value.
void SelectBrightnessMonitor(HMONITOR hm) {
    if (g_brightMon.exchange(hm) == hm) return;
    Work([] { PollBrightness(); Notify(); });
}

std::atomic<int> g_brightTarget{-1};

void SetBrightness(int v) {
    v = std::clamp(v, 0, 100);
    {
        std::lock_guard<std::mutex> l(g_shared.m);
        g_shared.brightness = v;
        g_shared.brightSetAt = NowMs();
        g_shared.version++;
    }
    // Coalesce drags: the worker applies the latest value.
    if (g_brightTarget.exchange(v) != -1) return;
    Work([] {
        int v = g_brightTarget.exchange(-1);
        if (v < 0) return;
        HMONITOR hm = g_brightMon.load();
        if (!hm) hm = MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
        WriteBrightnessOf(hm, v);
        if (g_brightTarget.load() == -1) PublishBrightness(v, true);  // the last value of a drag
        Notify();  // the panel pulls the value the user set last, not one read in between
    });
}

// Bar scroll: step the display under the pointer; the sidebar follows that display.
std::atomic<int> g_brightDelta{0};

void StepBrightness(HMONITOR hm, int delta) {
    SelectBrightnessMonitor(hm);
    g_brightDelta += delta;
    Work([hm] {
        int d = g_brightDelta.exchange(0);
        if (!d) return;
        auto it = g_brightValues.find(hm);
        int cur = it != g_brightValues.end() ? it->second : ReadBrightnessOf(hm);
        if (cur < 0) return;
        int v = std::clamp(cur + d, 0, 100);
        WriteBrightnessOf(hm, v);
        if (g_brightMon.load() == hm) PublishBrightness(v, true);
        Notify();
    });
}

void PollAi(AgyPoll& agy) {
    static ULONGLONG next{};
    static unsigned lastMask{};
    unsigned mask=aiMask.load();
    auto now=GetTickCount64();
    bool due=now>=next || mask!=lastMask;
    if (due) { next=now+15000; lastMask=mask; }
    for (int i=0;i<AiCount;++i) {
        AiUsage value;
        if (!(mask&(1u<<i))) {
            if (i==AiGravity) { if (agy.process) agy.stop(); agy.next=0; }
            if (!due) continue;
        } else if (i==AiGravity) {
            if (!agy.step(value)) continue;
        } else {
            if (!due) continue;
            try {value=i==AiClaude?LocalClaudeUsage():LocalCodexUsage();} catch (...) {continue;}
        }
        std::lock_guard<std::mutex> l(g_shared.m);
        if (!(g_shared.usage[i]==value)) {g_shared.usage[i]=std::move(value);++g_shared.version;}
    }
}

void WorkerMain() {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);
    int tick = 0;
    HANDLE waits[2] = {g_stop, g_workEvent};
    AgyPoll agy;
    while (true) {
        std::vector<std::function<void()>> cmds;
        {
            std::lock_guard<std::mutex> l(g_cmdLock);
            cmds.swap(g_cmds);
        }
        for (auto& c : cmds) {
            try { c(); } catch (...) {}
        }
        uint32_t before;
        {
            std::lock_guard<std::mutex> l(g_shared.m);
            before = g_shared.version;
        }
        try { PollAi(agy); } catch (...) { agy.stop(); }
        try { PollMedia(); } catch (...) {}
        if (tick % 3 == 0) try { PollNotes(); } catch (...) {}
        if (tick % 4 == 0) try { PollRadios(); } catch (...) {}
        if (tick % 10 == 0) try { PollBrightness(); } catch (...) {}
        tick++;
        {
            std::lock_guard<std::mutex> l(g_shared.m);
            if (g_shared.version != before) Notify();
        }
        DWORD r = WaitForMultipleObjects(2, waits, FALSE, 700);
        if (r == WAIT_OBJECT_0 || g_exiting) break;
    }
    ClosePanelSources();
    g_media = nullptr;
    g_radios.clear();
    winrt::uninit_apartment();
}

}  // namespace
namespace {

// ============================================================================
// Shell state shared by the drawing code
// ============================================================================

enum class PopKind { None, Resources, Media, Clock, Battery, Clipboard, Calculator, TaskPreview, TaskMenu, AiUsagePanel };

struct ShellState {
    AiUsage usage[AiCount];
    // Snapshot of the worker data, refreshed on WM_SHELL_DATA
    bool hasMedia = false, playing = false;
    std::wstring title, artist, album;
    double position = 0, duration = 0, mediaRead = 0;
    uint32_t artVersion = 0;
    ComPtr<ID2D1Bitmap> art;
    Scheme artScheme;
    bool artSchemeValid = false;
    int access = 0;
    std::vector<Note> notes;
    bool quiet = false;
    int wifi = -1, bluetooth = -1, bars = 0, brightness = -1;
    std::wstring network;
    bool wlan = false, online = false;
    // UI
    std::wstring activeApp, activeTitle;
    HWND activeWnd = nullptr;
    SYSTEMTIME now{};
    bool sidebarOpen = false;
    int sidebarMon = -1;
    bool overviewOpen = false;
    int overviewMon = -1;
    bool sessionOpen = false;
    bool darkOverride = false, darkOverrideSet = false;
    bool nightLight = false, keepAwake = false;
    // Popup hover machine
    PopKind hoverKind = PopKind::None;
    int hoverMon = -1;
    D2D1_RECT_F hoverAnchor{};  // in screen DIPs of that monitor (relative to monitor origin)
    double hoverSince = 0, leftSince = 0;
    PopKind popKind = PopKind::None;
    int popMon = -1;
    D2D1_RECT_F popAnchor{};
    bool popPinned = false;
    double popOpened = 0;
    bool popClosing = false;
} S;

Surface* g_popup;

void ToggleSidebar(int mon);
void ShowOsd(int kind);
void ToggleOverview(int mon);
void OpenSession();
void StartColorPicker();
void ToggleDarkMode();
void Launch(const std::wstring& what, const std::wstring& args = L"");
void SendKeys(std::initializer_list<BYTE> keys);

float Hb() { return (float)C.barHeight; }
float BarMargin() { return C.barStyle == L"float" ? 6.f : 0.f; }
// Layout uses logical units. Bar and sidebar windows use their own effective DPI
// for rendering and pointer input; monitor offsets remain in physical pixels.
float BarScale() { return C.barScale/100.f; }
float PanelScale() { return C.panelScale/100.f; }
float PopupZoom() { return PanelScale()*(C.popupScale/100.f); }
float BarInset() { return (Hb()+2*BarMargin())*BarScale(); }
int BarPixels(float dpi) { return (int)std::ceil(BarInset()*dpi/96.f-0.0001f); }

int BarPixelHeight() {
    float maxDpi = 96;
    for (auto& m : g_mons) maxDpi = std::max(maxDpi, m.dpi);
    return BarPixels(maxDpi);
}

// ============================================================================
// Bar pieces
// ============================================================================

void Sparkle(float cx, float cy, float r, Col c) {
    // Four-pointed star of the ii left button.
    ComPtr<ID2D1PathGeometry> g;
    ComPtr<ID2D1GeometrySink> k;
    G.factory->CreatePathGeometry(&g);
    g->Open(&k);
    float q = r * 0.16f;
    k->BeginFigure({cx, cy - r}, D2D1_FIGURE_BEGIN_FILLED);
    k->AddBezier({{cx + q, cy - q}, {cx + q, cy - q}, {cx + r, cy}});
    k->AddBezier({{cx + q, cy + q}, {cx + q, cy + q}, {cx, cy + r}});
    k->AddBezier({{cx - q, cy + q}, {cx - q, cy + q}, {cx - r, cy}});
    k->AddBezier({{cx - q, cy - q}, {cx - q, cy - q}, {cx, cy - r}});
    k->EndFigure(D2D1_FIGURE_END_CLOSED);
    k->Close();
    G.brush->SetColor(c.d2d());
    G.dc->FillGeometry(g.Get(), G.brush.Get());
}

std::wstring Roman(int n) {
    if (n <= 0 || n > 3999) return Fmt(L"%d", n);
    static const struct { int v; const wchar_t* s; } t[] = {{1000, L"M"}, {900, L"CM"}, {500, L"D"}, {400, L"CD"}, {100, L"C"}, {90, L"XC"},
                                                             {50, L"L"},  {40, L"XL"},  {10, L"X"},  {9, L"IX"},   {5, L"V"},   {4, L"IV"}, {1, L"I"}};
    std::wstring o;
    for (auto& e : t)
        while (n >= e.v) { o += e.s; n -= e.v; }
    return o;
}

// Group background per bar style: filled (hug/rect/float), outlined pills, or nothing.
bool FlatBar() { return C.barStyle == L"transparent" || C.barStyle == L"simplePills"; }
bool PillBar() { return C.barStyle == L"pills" || C.barStyle == L"simplePills"; }
// ---------------------------------------------------------------- do not disturb (the shell's own)
// Middle click on the notification button. Pop-up cards stay away (reminders, alarms and calls still come) and, with
// dndSilence, their sounds too. Saved in the mod's storage. The cards part (Explorer, ShellExperienceHost) reads it
// from this process's message window: WP.Dnd (1 off, 2 on) and WP.DndSound (1 sounds allowed, 2 silenced).
bool g_dnd = false;
void DirtyAll();
void PublishDnd() {
    if (!g_msgWnd) return;
    SetPropW(g_msgWnd, L"WP.Dnd", (HANDLE)(UINT_PTR)(g_dnd ? 2 : 1));
    SetPropW(g_msgWnd, L"WP.DndSound", (HANDLE)(UINT_PTR)(C.dndSilence ? 2 : 1));
}
void LoadDnd() {
    wchar_t buf[8]{};
    g_dnd = Wh_GetStringValue(L"dnd", buf, 8) && buf[0] == L'1';
    PublishDnd();
}
void SetDnd(bool on) {
    g_dnd = on;
    Wh_SetStringValue(L"dnd", on ? L"1" : L"");
    PublishDnd();
    ShowMessage(on ? L"Do not disturb on" : L"Do not disturb off", {0, 0, 0, 0});
    DirtyAll();
}

// A bar button's panel (clipboard, calculator): opens pinned under the button, a second click closes it.
void TogglePopup(PopKind k, int mon, D2D1_RECT_F anchor) {
    if (S.popKind == k && S.popPinned && !S.popClosing) {
        S.popPinned = false;
        S.popClosing = true;
    } else {
        if (S.popKind == PopKind::None) { SnapAnim(Key("pop-open"), 0); SnapAnim(Key("pop-move"), 0); }
        S.popKind = k;
        S.popMon = mon;
        S.popAnchor = anchor;
        S.popPinned = true;
        S.popClosing = false;
        S.popOpened = NowMs();
    }
    if (g_popup) g_popup->dirty = true;
}

// A running pomodoro or stopwatch, shown right of the clock (see SidebarState).
bool BarTimer(std::wstring& text, bool& onBreak);
void OpenTimerPanel(int mon);

// ---------------------------------------------------------------- terminals (the bar's terminal button)
// Found on this system, in this order; the settings window shows them with their icons to pick one. This process can
// be 32-bit: System32 is reached through Sysnative there, and Program Files through ProgramW6432.
struct TermInfo { std::wstring id, name, path, icon; };
const std::vector<TermInfo>& Terminals(bool refresh = false) {
    static std::vector<TermInfo> list;
    static bool done = false;
    if (done && !refresh) return list;
    done = true;
    list.clear();
    auto env = [](const wchar_t* n) {
        wchar_t b[MAX_PATH]{};
        DWORD k = GetEnvironmentVariableW(n, b, MAX_PATH);
        return k && k < MAX_PATH ? std::wstring(b) : std::wstring();
    };
    BOOL wow = FALSE;
    IsWow64Process(GetCurrentProcess(), &wow);
    std::wstring win = env(L"WINDIR"), sys = win + (wow ? L"\\Sysnative" : L"\\System32");
    std::wstring pf = env(L"ProgramW6432");
    if (pf.empty()) pf = env(L"ProgramFiles");
    std::wstring local = env(L"LOCALAPPDATA");
    auto exists = [](const std::wstring& p) { return !p.empty() && GetFileAttributesW(p.c_str()) != INVALID_FILE_ATTRIBUTES; };
    auto add = [&](const wchar_t* id, const wchar_t* name, const std::wstring& path, const std::wstring& icon = L"") {
        if (exists(path)) list.push_back({id, name, path, icon.empty() ? path : icon});
    };
    add(L"wt", L"Terminal", local + L"\\Microsoft\\WindowsApps\\wt.exe",
        L"shell:AppsFolder\\Microsoft.WindowsTerminal_8wekyb3d8bbwe!App");
    add(L"pwsh", L"PowerShell 7", pf + L"\\PowerShell\\7\\pwsh.exe");
    add(L"powershell", L"Windows PowerShell", sys + L"\\WindowsPowerShell\\v1.0\\powershell.exe");
    add(L"cmd", L"Command Prompt", sys + L"\\cmd.exe");
    add(L"gitbash", L"Git Bash", pf + L"\\Git\\git-bash.exe");
    add(L"wsl", L"WSL", sys + L"\\wsl.exe");
    add(L"wezterm", L"WezTerm", pf + L"\\WezTerm\\wezterm-gui.exe");
    add(L"alacritty", L"Alacritty", pf + L"\\Alacritty\\alacritty.exe");
    return list;
}
// The chosen terminal (setting "terminal"), or the first one found.
const TermInfo* ChosenTerminal() {
    auto& all = Terminals();
    for (auto& t : all) if (t.id == C.terminal) return &t;
    return all.empty() ? nullptr : &all.front();
}
void LaunchTerminal() {
    const TermInfo* t = ChosenTerminal();
    if (!t) return;
    wchar_t home[MAX_PATH]{};
    GetEnvironmentVariableW(L"USERPROFILE", home, MAX_PATH);
    ShellExecuteW(nullptr, L"open", t->path.c_str(), nullptr, home[0] ? home : nullptr, SW_SHOWNORMAL);
}

bool BarButton(D2D1_RECT_F r, float radius, Col base, Col on) {
    if (!FlatBar()) return Button(r, radius, base, on);
    if (Hover(r)) g_cur->hand = true;
    return Clicked(r);
}
void Group(const D2D1_RECT_F& r) {
    if (C.barStyle == L"transparent") return;
    if (C.barStyle == L"pills") {
        float rad = (r.bottom - r.top) / 2;
        Fill(r, rad, T.layer1);
        Stroke(r, rad, T.outlineVariant);
        return;
    }
    Fill(r, PillBar() ? (r.bottom-r.top)/2 : 12.f, T.layer1);
}

float ResourceWidth() { return 22 + TextW(L"100", 15) + 2; }

// ii Resource: clipped circular progress with an icon, then the percentage.
float ResourceItem(float x, float cy, const wchar_t* icon, float value, bool warning) {
    Col prog = warning ? T.error : T.onSecondaryContainer;
    if (!FlatBar()) {
        Circle(x + 10, cy, 10, T.secondaryContainer);
        Ring(x + 10, cy, 9, value, T.secondaryContainer, prog, 2);
    }
    Icon(icon, x+10,cy,FlatBar()?16:13,FlatBar() ? (warning ? T.error : T.onLayer1) : T.onSecondaryContainer);
    float tw = TextW(L"100", 15);
    Text(Fmt(L"%d", (int)std::lround(value * 100)), R(x + 22, cy - 12, tw + 2, 24), 15, T.onLayer1);
    return 22 + tw + 2;
}

const wchar_t* VolumeIcon() {
    if (g_audio.muted || g_audio.volume <= 0.001f) return ic::volume_off;
    if (g_audio.volume < 0.34f) return ic::volume_mute;
    if (g_audio.volume < 0.67f) return ic::volume_down;
    return ic::volume_up;
}

const wchar_t* NetworkIcon() {
    if (!S.online && S.network.empty()) return S.wifi == 0 ? ic::wifi_off : ic::lan;
    return S.wlan ? ic::wifi : ic::lan;
}

struct BarRects { D2D1_RECT_F resources{}, media{}, clock{}, battery{}, indicators{}, ws{}; };
std::vector<BarRects> g_barRects;

void DrawWorkspaces(Surface& s, float x, float top, float h, std::vector<const Ws*>& list) {
    const float bw = 26, cy = top + h / 2;
    int n = (int)list.size();
    if (!n) return;
    int active = 0;
    for (int i = 0; i < n; i++)
        if (list[i]->shown) active = i;
    if (g_wsPredict >= 0 && NowMs() - g_wsPredictAt < 700)
        for (int i = 0; i < n; i++)
            if (list[i]->idx == g_wsPredict) active = i;
    // Occupied runs, joined like ii.
    for (int i = 0; !FlatBar() && i < n;) {
        if (!list[i]->count) { i++; continue; }
        int j = i;
        while (j + 1 < n && list[j + 1]->count) j++;
        Fill(R(x + i * bw, cy - bw / 2, (j - i + 1) * bw, bw), bw / 2, Mix(T.secondaryContainer, T.layer1, 0.6f));
        i = j + 1;
    }
    // Active indicator: two ends move at different speeds (ii AnimatedTabIndexPair).
    float a1 = Animate(Key("ws1", s.mon), (float)active, 160, kEmphDecel);
    float a2 = Animate(Key("ws2", s.mon), (float)active, 320, kEmphDecel);
    float lo = std::min(a1, a2), hi = std::max(a1, a2);
    if (FlatBar()) Line(x + lo*bw + 6, cy+11, x + hi*bw + bw-6, cy+11, T.primary, 2);
    else
    Fill(R(x + lo * bw + 2, cy - bw / 2 + 2, (hi - lo) * bw + bw - 4, bw - 4), (bw - 4) / 2, T.primary);
    for (int i = 0; i < n; i++) {
        auto* w = list[i];
        D2D1_RECT_F r = R(x + i * bw, cy - bw / 2, bw, bw);
        bool isActive = i == active;
        if (Hover(r)) {
            s.hand = true;
            if (!FlatBar() && !isActive) Fill(R(r.left + 2, r.top + 2, bw - 4, bw - 4), (bw - 4) / 2, T.onLayer1.alpha(0.08f));
        }
        if (Clicked(r)) FocusWorkspace(w->idx);
        Col fg = FlatBar() ? (isActive || Hover(r) ? T.primary : T.onLayer1) :
            (isActive ? T.onPrimary : w->count ? T.onSecondaryContainer : T.onLayer1Inactive);
        bool drawn = false;
        if (C.workspaceStyle == L"icons" && w->barWindow) {
            auto bmp = WindowIcon(w->barWindow);
            if (bmp) {
                float is = bw * 0.69f;
                Image(bmp.Get(), R(r.left + (bw - is) / 2, r.top + (bw - is) / 2, is, is), 0, 1, false);
                drawn = true;
            }
        }
        if (!drawn) {
            if (C.workspaceStyle == L"roman") {
                std::wstring rn = Roman(w->id);
                Text(rn, r, rn.size() >= 4 ? 10.f : rn.size() == 3 ? 12.f : 14.f, fg, 500, 1);
            } else if (C.workspaceStyle == L"numbers" || (C.workspaceStyle == L"icons" && w->count))
                Text(Fmt(L"%d", w->id), r, w->id >= 10 ? 13.f : 15.f, fg, 450, 1);
            else
                Circle(r.left + bw / 2, cy, bw * 0.09f, fg);
        }
    }
}

void DirtyBars();
void HandleTrayDrag(Surface& s) {
    auto& in = s.in;
    if (!in.down && !in.click) s.movingIcon.clear();
    if ((in.down || in.click) && s.movingIcon.empty()) {
        for (auto& hit : s.trayHits)
            if (In(hit.box, in.px, in.py)) { s.movingIcon = hit.identity; break; }
    }
    s.trayHits.clear();
    if (s.movingIcon.empty() || !in.click) return;
    auto key = std::move(s.movingIcon);
    s.movingIcon.clear();
    if (std::abs(in.cx - in.px) < 6) return;
    in.click = false;
    if (in.cy < -20 || in.cy > s.H() + 20) return;
    for (auto& item : g_tray) {
        if (item.identity != key) continue;
        if (item.pin.empty() && in.cx > s.traySplit) {
            item.pin = key;
            trayPins.push_back(key);
        } else if (!item.pin.empty() && in.cx < s.traySplit) {
            std::erase(trayPins, item.pin);
            item.pin.clear();
        } else return;
        SaveTrayPins();
        DirtyBars();
        g_frameWanted = true;
        return;
    }
}

// Stable IDs are also used by the persisted left | middle | right order.
enum BarPart { BTasks, BAi, BStats, BMusic, BSpaces, BClock, BTools, BPower, BTray, BStatus, BCount };
struct BarOrder {
    std::vector<int> zone[3];
    bool operator==(const BarOrder&) const = default;
};
BarOrder DefaultOrder() { return {{{BTasks},{BAi,BStats,BMusic,BSpaces,BClock,BTools,BPower},{BTray,BStatus}}}; }
BarOrder barOrder=DefaultOrder();
std::wstring EncodeOrder(const BarOrder& order) {
    std::wstring value;
    for (int z=0;z<3;++z) {
        if (z) value+=L'|';
        for (int part:order.zone[z]) value+=(wchar_t)(L'A'+part);
    }
    return value;
}
BarOrder DecodeOrder(const std::wstring& value) {
    BarOrder result;
    bool seen[BCount]{};
    int z=0,count=0;
    for (wchar_t ch:value) {
        if (ch==L'|') { if (++z>2) return DefaultOrder(); continue; }
        int part=ch-L'A';
        if (part<0 || part>=BCount || seen[part]) return DefaultOrder();
        seen[part]=true;
        result.zone[z].push_back(part);
        ++count;
    }
    return z==2 && count==BCount?result:DefaultOrder();
}
void LoadBarOrder() {
    wchar_t value[64]{};
    if (Wh_GetStringValue(L"barOrderV1",value,ARRAYSIZE(value))) barOrder=DecodeOrder(value);
}
constexpr UINT WM_SAVE_BAR_ORDER=WM_APP+335;
void CommitBarOrder(const BarOrder& order) {
    if (barOrder==order) return;
    barOrder=order;
    if (g_msgWnd) PostMessageW(g_msgWnd,WM_SAVE_BAR_ORDER,0,0);
    DirtyBars();
    g_frameWanted=true;
}
struct BarPlan {
    float w[BCount]{}, x[BCount]{}, scale=1;
    void arrange(float from,float to,bool simple,float shortClock,bool tasks) {
        const BarOrder small={{{},{BSpaces,BClock},{BStatus}}};
        auto& order=simple?small:barOrder;
        float available=std::max(1.f,to-from);
        constexpr float gap=6;
        int active=0;
        float total=0;
        for (float width:w) if (width>0) { total+=width; ++active; }
        total+=gap*std::max(0,active-1);
        auto trim=[&](int part,float minimum) {
            float cut=std::clamp(total-available,0.f,std::max(0.f,w[part]-minimum));
            w[part]-=cut; total-=cut;
        };
        trim(BTasks,tasks?112.f:80.f);
        trim(BMusic,104);
        if (total>available && w[BClock]>shortClock) {
            total-=w[BClock]-shortClock; w[BClock]=shortClock;
        }
        trim(BTasks,tasks?44.f:46.f);
        trim(BMusic,66);
        if (tasks && w[BTasks]>0) {
            float rounded=10+34*std::floor((w[BTasks]-10+.01f)/34);
            total-=w[BTasks]-rounded; w[BTasks]=rounded;
        }
        // Preserve the order even when an expanded tray consumes the entire free area.
        if (total>available) scale=available/total;
        from/=scale; to/=scale;
        float span[3]{};
        for (int z=0;z<3;++z) for (int id:order.zone[z]) if (w[id]>0)
            span[z]+=w[id]+(span[z]>0?gap:0);
        float low=from+span[0]+(span[0]?gap:0);
        float high=to-span[2]-(span[2]?gap:0)-span[1];
        float start[]={from,std::clamp((from+to-span[1])/2,low,std::max(low,high)),to-span[2]};
        for (int z=0;z<3;++z) for (int id:order.zone[z]) if (w[id]>0) {
            x[id]=start[z]; start[z]+=w[id]+gap;
        }
    }
};

// Floating task strip. Only the timer resolves window metadata and shell icons.
bool IsOurWindow(HWND);
struct MiniTask {
    HWND hwnd{};
    DWORD pid{};
    unsigned id{};
    std::wstring app, title;
    ComPtr<ID2D1Bitmap> icon;
    double leaving{};
};
std::vector<MiniTask> miniTasks;
bool miniMode{};
unsigned miniHover{}, miniPopup{}, miniNext{};
int miniOffset{};
HTHUMBNAIL miniThumb{};
unsigned thumbTask{};
void DropMiniThumb() {
    if (miniThumb) DwmUnregisterThumbnail(miniThumb);
    miniThumb = nullptr;
    thumbTask = 0;
}
MiniTask* MiniById(unsigned id) {
    for (auto& t : miniTasks) if (t.id == id && !t.leaving) return &t;
    return nullptr;
}
bool MiniEnabled() {
    return C.floatingTaskbar;
}
bool MiniCandidate(HWND h) {
    if (!IsIconic(h) || !IsWindowVisible(h) || IsOurWindow(h) || GetWindow(h,GW_OWNER) ||
        (GetWindowLongPtrW(h,GWL_EXSTYLE) & WS_EX_TOOLWINDOW) || h == GetShellWindow()) return false;
    DWORD cloaked{};
    return SUCCEEDED(DwmGetWindowAttribute(h,DWMWA_CLOAKED,&cloaked,sizeof(cloaked))) && !cloaked;
}
DWORD MiniOwner(HWND h) {
    if (!MiniCandidate(h)) return 0;
    DWORD pid{};
    GetWindowThreadProcessId(h,&pid);
    return pid==GetCurrentProcessId()?0:pid;
}
void CloseMini() {
    if (S.popKind != PopKind::TaskPreview && S.popKind != PopKind::TaskMenu) return;
    S.popPinned = false;
    S.popClosing = true;
    if (g_popup) g_popup->dirty = true;
    DirtyBars();
}
using MiniPair = std::pair<HWND,DWORD>;
BOOL CALLBACK CollectMini(HWND h,LPARAM p) {
    if (DWORD pid=MiniOwner(h)) reinterpret_cast<std::vector<MiniPair>*>(p)->emplace_back(h,pid);
    return TRUE;
}
bool PollMiniTasks() {
    static bool busy;
    if (busy) return false;
    busy = true;
    struct Reset { bool& flag; ~Reset(){flag=false;} } reset{busy};
    bool enabled = MiniEnabled(), changed = false;
    changed=enabled!=miniMode;
    miniMode=enabled;
    std::vector<MiniPair> found;
    if (enabled && !EnumWindows(CollectMini,(LPARAM)&found)) return false;
    double now = NowMs();
    std::erase_if(miniTasks,[&](MiniTask& t) {
        if (std::find(found.begin(),found.end(),MiniPair{t.hwnd,t.pid}) != found.end()) {
            if (t.leaving) { t.leaving=0; changed=true; }
            return false;
        }
        if (!t.leaving) { t.leaving=now; changed=true; }
        if (enabled && now-t.leaving < 190) return false;
        for (int m=0;m<(int)g_mons.size();++m)
            for (auto key: {"mini-in","mini-x","mini-hot"}) g_anims.erase(Key(key,t.id,m));
        changed=true;
        return true;
    });
    for (auto [h,pid]:found) {
        wchar_t title[512]{};
        InternalGetWindowText(h,title,512);
        auto it=std::find_if(miniTasks.begin(),miniTasks.end(),[&](auto& t){return t.hwnd==h && t.pid==pid;});
        if (it!=miniTasks.end()) {
            if (it->title!=title) { it->title=title; changed=true; }
            continue;
        }
        MiniTask task{h,pid,++miniNext,AppName(ProcessPath(RealWindow(h))),title,WindowIcon(h)};
        if (task.app.empty()) task.app=L"Application";
        for (int m=0;m<(int)g_mons.size();++m) SnapAnim(Key("mini-in",task.id,m),0);
        miniTasks.push_back(std::move(task));
        changed=true;
    }
    if (changed) {
        if (!MiniById(miniHover) && S.hoverKind==PopKind::TaskPreview) S.hoverKind=PopKind::None;
        if (!MiniById(miniPopup)) CloseMini();
        if (g_popup && S.popKind==PopKind::TaskPreview) g_popup->dirty=true;
        if (miniTasks.empty()) miniOffset=0;
    }
    return changed;
}

enum class MiniAction { Restore, Maximize, Close, Location, End };
struct MiniRequest { unsigned id; MiniAction action; };
MiniRequest miniPending{};
constexpr UINT WM_MINI_ACTION = WM_APP+334;
void RequestMini(unsigned id, MiniAction action) {
    if (!miniPending.id) {
        miniPending={id,action};
        if (!PostMessageW(g_msgWnd,WM_MINI_ACTION,0,0)) miniPending={};
    }
    CloseMini();
    S.hoverKind=PopKind::None;
}
// Windows owns the per-window normal rectangle (including DPI and work-area
// offsets). Only select the show state here; never replay minimized bounds.
int FloatRestoreCommand(HWND h) {
    WINDOWPLACEMENT wp{sizeof(wp)};
    if (GetWindowPlacement(h,&wp) && (wp.flags&WPF_RESTORETOMAXIMIZED))
        return SW_SHOWMAXIMIZED;
    return SW_RESTORE;
}
void RunMiniAction() {
    auto req=miniPending;
    miniPending={};
    auto* t=MiniById(req.id);
    if (!t || !MiniEnabled() || MiniOwner(t->hwnd)!=t->pid) return;
    HWND h=t->hwnd;
    if (req.action==MiniAction::Restore || req.action==MiniAction::Maximize) {
        bool floating=g_tiling.wnd && (UINT_PTR)GetPropW(g_tiling.wnd,L"WP.Mode")==2;
        int cmd=req.action==MiniAction::Maximize?SW_MAXIMIZE:(floating?FloatRestoreCommand(h):SW_RESTORE);
        ShowWindowAsync(h,cmd);
        ForceForeground(h);
        return;
    }
    if (req.action==MiniAction::Close) {
        if (!PostMessageW(h,WM_CLOSE,0,0)) ShowMessage(L"Cannot close window",{});
        return;
    }
    HWND real=RealWindow(h);
    DWORD pid{};
    GetWindowThreadProcessId(real,&pid);
    if (req.action==MiniAction::Location) {
        auto path=ProcessPath(real);
        wchar_t dir[MAX_PATH]{};
        GetWindowsDirectoryW(dir,MAX_PATH);
        // Native Explorer resolves the original System32 path, not the tool's SysWOW64.
        if (!path.empty() && (INT_PTR)ShellExecuteW(nullptr,L"open",(std::wstring(dir)+L"\\explorer.exe").c_str(),
            (L"/select,\""+path+L"\"").c_str(),nullptr,SW_SHOWNORMAL)>32) return;
        ShowMessage(L"File location unavailable",{});
        return;
    }
    DWORD shell{};
    GetWindowThreadProcessId(GetShellWindow(),&shell);
    bool ended=false;
    if (pid && pid!=shell && pid!=GetCurrentProcessId()) {
        HANDLE p=OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION|PROCESS_TERMINATE,FALSE,pid);
        if (p) {
            BOOL critical=TRUE;
            DWORD current{};
            GetWindowThreadProcessId(real,&current);
            using CheckCritical=BOOL (WINAPI*)(HANDLE,PBOOL);
            auto check=reinterpret_cast<CheckCritical>(GetProcAddress(GetModuleHandleW(L"kernel32.dll"),"IsProcessCritical"));
            if (current==pid && MiniOwner(h)==t->pid && RealWindow(h)==real && check && check(p,&critical) && !critical)
                ended=TerminateProcess(p,1)!=FALSE;
            CloseHandle(p);
        }
    }
    if (!ended) ShowMessage(L"Cannot end task",{});
}

void DrawMiniIcon(const MiniTask& t,float x,float y,float size,float alpha) {
    if (t.icon) Image(t.icon.Get(),R(x-size/2,y-size/2,size,size),0,alpha,false);
    else Icon(ic::apps,x,y,size,T.primary.alpha(alpha));
}
void DrawMiniStrip(Surface& s,float x,float cy,int slots,unsigned& hot,D2D1_RECT_F& anchor,float sx) {
    int count=0;
    for (auto& t:miniTasks) if (!t.leaving) ++count;
    auto view=R(x,cy-16,slots*34.f,32);
    float wheel=WheelIn(view);
    miniOffset=std::clamp(miniOffset+(wheel<0?1:wheel>0?-1:0),0,std::max(0,count-slots));
    G.dc->PushAxisAlignedClip(view,D2D1_ANTIALIAS_MODE_ALIASED);
    int index=0;
    for (auto& t:miniTasks) {
        float a=Animate(Key("mini-in",t.id,s.mon),t.leaving?0.f:1.f,t.leaving?160:240,kEmphDecel);
        auto key=Key("mini-x",t.id,s.mon);
        float cx=x+17+(index-miniOffset)*34.f;
        if (!t.leaving) ++index;
        else if (g_anims.contains(key)) cx=g_anims[key].to;
        cx=Animate(key,cx,210,kEmphDecel);
        if (cx<x-16 || cx>view.right+16 || a<.01f) continue;
        auto hit=R(std::max(x,cx-16),cy-16,std::min(view.right,cx+16)-std::max(x,cx-16),32);
        bool hover=!t.leaving && Hover(hit);
        bool selected=S.popKind==PopKind::TaskMenu && S.popPinned && miniPopup==t.id;
        float glow=Animate(Key("mini-hot",t.id,s.mon),hover||selected?1.f:0.f,140);
        if (hover) { s.hand=true; hot=t.id; anchor=hit; }
        Fill(R(cx-15,cy-15,30,30),15,T.primary.alpha(.18f*glow*a));
        DrawMiniIcon(t,cx,cy+7*(1-a),(21+2*glow)*(.55f+.45f*a),a);
        if (t.leaving) continue;
        if (Clicked(hit)) RequestMini(t.id,MiniAction::Restore);
        if (RightClicked(hit)) {
            if (miniPopup!=t.id && S.popKind==PopKind::TaskMenu) S.popPinned=false;
            if (S.popKind!=PopKind::TaskMenu || miniPopup!=t.id) {
                SnapAnim(Key("pop-open"),0);
                SnapAnim(Key("pop-move"),0);
                for (int i=0;i<5;++i) SnapAnim(Key("mini-row",i),0);
            }
            miniPopup=t.id;
            hit.left*=sx; hit.right*=sx;
            TogglePopup(PopKind::TaskMenu,s.mon,hit);
            g_frameWanted=true;
        }
    }
    G.dc->PopAxisAlignedClip();
}

// Resolve installed apps and logos between frames, including Store packages.
ComPtr<ID2D1Bitmap> aiIcon[AiCount];
void DetectAiApps() {
    if (!C.showAi) { aiMask=0; return; }
    std::wstring item[AiCount];
    ComPtr<IShellItem> folder;
    ComPtr<IEnumShellItems> items;
    if (SUCCEEDED(SHGetKnownFolderItem(FOLDERID_AppsFolder,KF_FLAG_DEFAULT,nullptr,IID_PPV_ARGS(&folder))) &&
        SUCCEEDED(folder->BindToHandler(nullptr,BHID_EnumItems,IID_PPV_ARGS(&items)))) {
        ComPtr<IShellItem> it;
        while (items->Next(1,&it,nullptr)==S_OK) {
            LPWSTR name=nullptr, id=nullptr;
            if (SUCCEEDED(it->GetDisplayName(SIGDN_NORMALDISPLAY,&name)) &&
                SUCCEEDED(it->GetDisplayName(SIGDN_PARENTRELATIVEPARSING,&id))) {
                auto n=Lower(name);
                int i=(n==L"codex"||n==L"chatgpt")?AiCodex:
                      (n==L"claude"||n==L"claude code")?AiClaude:
                      (n==L"antigravity"||n==L"antigravity ide")?AiGravity:-1;
                if (i>=0 && (item[i].empty() || n==L"codex" || n==L"antigravity" || n==L"claude"))
                    item[i]=std::wstring(L"shell:AppsFolder\\")+id;
            }
            CoTaskMemFree(name); CoTaskMemFree(id); it.Reset();
        }
    }
    auto installed=[&](int i,const std::wstring& path) {
        if (item[i].empty() && GetFileAttributesW(path.c_str())!=INVALID_FILE_ATTRIBUTES) item[i]=path;
    };
    installed(AiGravity,LocalAiPath(L"\\Programs\\Antigravity\\Antigravity.exe"));
    installed(AiGravity,LocalAiPath(L"\\Programs\\Antigravity IDE\\Antigravity IDE.exe"));
    installed(AiGravity,LocalAiPath(L"\\agy\\bin\\agy.exe"));
    installed(AiClaude,LocalAiPath(L"\\AnthropicClaude\\Claude.exe"));
    wchar_t profile[1024]{};
    DWORD len=GetEnvironmentVariableW(L"USERPROFILE",profile,ARRAYSIZE(profile));
    if (len && len<ARRAYSIZE(profile)) {
        installed(AiClaude,std::wstring(profile)+L"\\.local\\bin\\claude.exe");
        installed(AiCodex,std::wstring(profile)+L"\\.local\\bin\\codex.exe");
    }
    unsigned mask=0;
    for (int i=0;i<AiCount;++i) {
        aiIcon[i].Reset();
        if (item[i].empty()) continue;
        mask|=1u<<i;
        aiIcon[i]=ShellItemIcon(item[i],64);
    }
    aiMask=mask;
}
int AiUsed(int i,int k) {
    auto& u=S.usage[i];
    int64_t now=time(nullptr);
    if (u.left[k]<0 || !u.sampled || (u.reset[k] && u.reset[k]<=now) ||
        (!u.reset[k] && now-u.sampled>(k?604800:18000))) return -1;
    return 100-u.left[k];
}
Col AiColor(int used) {
    return used>=90?T.error:used>=70?T.secondary:T.primary;
}
void AiLogo(int i,float x,float y,float size) {
    auto rect=R(x-size/2,y-size/2,size,size);
    if (aiIcon[i]) Image(aiIcon[i].Get(),rect,size*.22f,1,false);
    else Text(i==0?L"GPT":i==1?L"CL":L"AG",rect,size*.4f,T.onLayer0,600,1);
}
int aiHover{},aiPopup{};
float AiStripScale() { return (Hb()-8.f)/32.f; }
float AiStripWidth(int count) { return count ? (35.f*count+6)*AiStripScale() : 0.f; }
D2D1_RECT_F DrawAiStrip(float right,float cy,float space,int mon,int& hot,float& width) {
    unsigned mask=aiMask.load();
    int count=0;
    for (int i=0;i<AiCount;++i) if (mask&(1u<<i)) ++count;
    if (!count || space<=0) return {};
    float scale=std::min(AiStripScale(),space/(35.f*count+6));
    float pitch=35*scale, height=32*scale;
    width=space;
    float x=right-width+3*scale;
    Group(R(right-width,cy-height/2,width,height));
    D2D1_RECT_F anchor{};
    for (int i=0;i<AiCount;++i) if (mask&(1u<<i)) {
        auto hit=R(x,cy-height/2,pitch,height);
        bool over=Hover(hit);
        if (over) {hot=i;anchor=hit;}
        float hover=Animate(Key("ai-hot",i,mon),over?1.f:0.f,160);
        float cx=x+pitch/2, rad=(12.5f+hover)*scale;
        int used=std::max(AiUsed(i,0),AiUsed(i,1));
        Circle(cx,cy,rad,T.primary.alpha(.13f*hover));
        Ring(cx,cy,rad,Animate(Key("ai-usage",i,mon),std::max(0,used)/100.f,400),
             T.onLayer0.alpha(.20f),AiColor(used),2*scale);
        AiLogo(i,cx,cy,rad*1.278f);
        if (used<0) Circle(cx+rad*.72f,cy+rad*.72f,2.2f*scale,T.subtext);
        x+=pitch;
    }
    return anchor;
}
void DrawAiPanel(D2D1_RECT_F box) {
    int i=aiPopup;
    Fill(box,16,T.layer0);
    Stroke(box,16,T.layer0Border);
    float x=box.left,y=box.top;
    AiLogo(i,x+28,y+26,24);
    Text(aiNames[i],R(x+49,y+7,195,22),16,T.onLayer0,600);
    auto age=time(nullptr)-S.usage[i].sampled;
    auto status=!S.usage[i].sampled?std::wstring(L"No usage data"):
        age<60?std::wstring(L"Usage · just now"):age<3600?Fmt(L"Usage · %lldm ago",(long long)age/60):
        Fmt(L"Usage · %lldh ago",(long long)age/3600);
    Text(status,R(x+49,y+28,197,16),12,T.subtext);
    for (int k=0;k<2;++k) {
        int used=AiUsed(i,k);
        float cx=x+68+k*120.f,cy=y+105;
        Ring(cx,cy,42,Animate(Key("ai-detail",i,k),std::max(0,used)/100.f,330),
             T.onLayer0.alpha(.14f),AiColor(used),5);
        Text(k?L"Week":L"5h",R(cx-37,cy-23,74,19),13,T.subtext,500,1);
        Text(used<0?L"—":Fmt(L"%d%%",used),R(cx-38,cy-5,76,28),20,used<0?T.subtext:T.onLayer0,600,1);
    }
}

void DrawBar(Surface& s) {
    HandleTrayDrag(s);
    // Ctrl+wheel anywhere on the bar: the next or previous speaker (before any part of the bar takes the wheel).
    if (s.in.wheel && s.in.inside && (GetAsyncKeyState(VK_CONTROL) & 0x8000)) {  // the bar never has keyboard focus
        float wh = s.in.wheel;
        s.in.wheel = 0;
        RequestAudio(0, wh > 0 ? -1 : 1);  // switched between frames, see WM_AUDIO_SWITCH
    }
    float W = s.W(), m = BarMargin();
    BarRects& br = g_barRects[s.mon];
    D2D1_RECT_F bar = R(m, m, W - 2 * m, Hb());
    if (C.barStyle == L"float") {
        Fill(bar, 18, T.layer0);
        Stroke(bar, 18, T.layer0Border);
    } else if (C.barStyle == L"hug" || C.barStyle == L"rect") {
        Fill(bar, 0, T.layer0);
    }  // pills and transparent: no bar background
    float top = bar.top, h = Hb(), cy = top + h / 2;
    // Simple bar (a second monitor's choice): workspaces and clock in the middle, the notification button right.
    bool simple = SimpleBar(s.mon);
    bool showRes = C.showResources && !simple, showMed = C.showMedia && !simple;
    bool bat = g_stats.hasBattery && !simple;
    float gTop = top + 4, gH = h - 8;

    // ---------- center column ----------
    std::vector<const Ws*> list;
    for (auto& w : g_tiling.ws)
        if (w.mon == s.mon) list.push_back(&w);
    std::sort(list.begin(), list.end(), [](const Ws* a, const Ws* b) { return a->id < b->id; });
    float wsW = std::max<size_t>(list.size(), 1) * 26.f + 8;
    // Intrinsic widths are resolved before any part is painted.
    float utilW = simple ? 0.f : 30.f * (C.showScreenshot + C.showPicker + C.showTheme + C.showMic + C.showVolume +
                                          C.showClipboard + C.showCalculator + C.showTerminal);
    // The clock and its optional timer travel together.
    std::wstring tmNow = FormatTime(C.timeFormat, S.now), dtNow = FormatTime(C.dateFormat, S.now);
    float clockNeed = TextW(tmNow, 17) + (dtNow.empty() ? 0.f : 8 + TextW(L"•", 15) + TextW(dtNow, 15)) + 30;
    // Clock width can collapse to time alone.
    // A running pomodoro or stopwatch sits right of the clock: the right group grows (the workspaces stay in the
    // middle) and the clock slides left to make room; when it stops, both go back.
    std::wstring timerText;
    bool onBreak = false, timerOn = BarTimer(timerText, onBreak);
    static std::wstring lastTimer;
    static bool lastBreak = false;
    if (timerOn) { lastTimer = timerText; lastBreak = onBreak; }
    float tt = std::max(0.f, Animate(Key("bar-timer", s.mon), timerOn ? 1.f : 0.f, timerOn ? 450.f : 320.f,
                                     timerOn ? kExprFast : kEmphDecel));
    std::wstring stable = lastTimer;  // digits as zeros: the width doesn't jump every second
    for (auto& ch : stable) if (iswdigit(ch)) ch = L'0';
    float timerFull = lastTimer.empty() ? 0.f : TextW(stable, 15, 600) + 24 + 12;
    float timerW = timerFull * tt;
    std::vector<const wchar_t*> icons;
    if (g_audio.muted) icons.push_back(ic::volume_off);
    if (g_audio.micMuted) icons.push_back(ic::mic_off);
    icons.push_back(S.quiet ? ic::notifications_paused : ic::notifications);
    if (simple) icons.assign(1, S.quiet ? ic::notifications_paused : ic::notifications);
    else {
        icons.push_back(NetworkIcon());
        icons.push_back(S.bluetooth == 1 ? ic::bluetooth : ic::bluetooth_disabled);
    }
    float iw = icons.size() * 19 + (icons.size() - 1) * 8.f + 20;
    BarPlan plan;
    int providers=0;
    if (C.showAi && !simple) for (int i=0;i<AiCount;++i) if (aiMask.load()&(1u<<i)) ++providers;
    std::vector<const TrayItem*> pinned, hidden;
    if (!simple) {
        for (auto& key:trayPins)
            for (auto& t:g_tray) if (t.pin==key) pinned.push_back(&t);
        for (auto& t:g_tray) if (t.pin.empty()) hidden.push_back(&t);
    }
    constexpr float step=28;
    float open=Animate(Key("tray-open",s.mon),g_trayOpen?1.f:0.f,280,kEmphDecel);
    float full=hidden.size()*step;
    float batW=bat?48.f:0;
    plan.w[BTasks]=simple?0:miniMode?(miniTasks.empty()?0:10+34.f*miniTasks.size()):C.showLeft?254.f:0;
    plan.w[BAi]=AiStripWidth(providers);
    plan.w[BStats]=showRes?10+3*(ResourceWidth()+6):0;
    plan.w[BMusic]=showMed?212:0;
    plan.w[BSpaces]=wsW;
    plan.w[BClock]=clockNeed+timerW;
    plan.w[BTools]=utilW?utilW+12:0;
    plan.w[BPower]=batW;
    plan.w[BTray]=simple?0:30+step*pinned.size()+full*open;
    plan.w[BStatus]=iw+8;
    plan.arrange(bar.left+11,bar.right-11,simple,TextW(tmNow,17)+24+timerW,miniMode);
    float wsX=plan.x[BSpaces];
    float sx=plan.scale;
    auto mapAnchor=[&](D2D1_RECT_F a){a.left*=sx; a.right*=sx;return a;};
    float originalX=s.in.x, originalCx=s.in.cx, originalPx=s.in.px;
    s.in.x/=sx; s.in.cx/=sx; s.in.px/=sx;
    G.dc->SetTransform(D2D1::Matrix3x2F::Scale(sx,1));
    auto lg=R(plan.x[BMusic],gTop,plan.w[BMusic],gH);
    float x=lg.left;
    br.resources = {};
    if (showRes) {
        D2D1_RECT_F rg0 = R(plan.x[BStats],gTop,plan.w[BStats],gH);
        Group(rg0);
        float rx = rg0.left + 8;
        rx += ResourceItem(rx, cy, ic::memory, g_stats.ram, g_stats.ram > 0.9f) + 6;
        rx += ResourceItem(rx, cy, ic::swap_horiz, g_stats.swap, g_stats.swap > 0.9f) + 6;
        rx += ResourceItem(rx, cy, ic::planner_review, g_stats.cpu, g_stats.cpu > 0.9f) + 6;
        br.resources = rg0;
        x = lg.left;
    }
    br.media = {};
    if (showMed && lg.right - x > 60) {
        Group(R(x, gTop, lg.right - x, gH));
        x += 8;
        D2D1_RECT_F mr{x, gTop, lg.right - 4, gTop + gH};
        br.media = lg;
        bool hov = Hover(lg);
        if (hov) s.hand = true;
        float frac = S.duration > 0 ? float(std::min(1.0, (S.position + (S.playing ? (NowMs() - S.mediaRead) / 1000 : 0)) / S.duration)) : 0;
        if (!FlatBar()) {
            Circle(x+10,cy,10,T.secondaryContainer);
            Ring(x+10,cy,9,frac,T.secondaryContainer,T.onSecondaryContainer,2);
        }
        float pk = Animate(Key("media-icon", s.mon), S.playing ? 1.f : 0.f, 350, kExprFast);
        if (pk < 0.99f) Icon(ic::music_note, x + 10, cy, 13 * std::clamp(1.3f - pk, 0.3f, 1.f), T.onSecondaryContainer.alpha(std::clamp(1 - pk, 0.f, 1.f)));
        if (pk > 0.01f) Icon(ic::pause, x + 10, cy, 13 * std::clamp(0.3f + pk, 0.3f, 1.f), T.onSecondaryContainer.alpha(std::clamp(pk, 0.f, 1.f)));
        std::wstring label = S.hasMedia ? S.title + (S.artist.empty() ? L"" : L" • " + S.artist) : L"No media";
        Text(label, R(x + 24, gTop, mr.right - x - 30, gH), 15, T.onLayer1, 450, 1);
        if (RightClicked(lg)) MediaCommand(1);
        if (MiddleClicked(lg)) MediaCommand(-1);
    }

    // Workspaces
    D2D1_RECT_F wg = R(wsX, gTop, wsW, gH);
    Group(wg);
    br.ws = wg;
    if (list.empty()) {
        Circle(wsX + wsW / 2, cy, 2.5f, T.onLayer1Inactive);
    } else {
        DrawWorkspaces(s, wsX + 4, top, h, list);
    }
    if (float wh = WheelIn(wg)) {
        int cur = 0;
        for (size_t i = 0; i < list.size(); i++)
            if (list[i]->shown) cur = (int)i;
        int next = std::clamp(cur + (wh < 0 ? 1 : -1), 0, (int)list.size() - 1);
        if (!list.empty() && next != cur) FocusWorkspace(list[next]->idx);
    }

    // Each part owns its own anchor. Shortcuts move as one pill.
    x = plan.x[BClock]+10;
    std::wstring tm = FormatTime(C.timeFormat, S.now), dt = FormatTime(C.dateFormat, S.now);
    float tw = TextW(tm, 17), dw = dt.empty() ? 0 : TextW(dt, 15), bw = TextW(L"•", 15);

    float clockW = tw + (dt.empty() ? 0 : 4 + bw + 4 + dw);
    br.clock = R(plan.x[BClock],gTop,plan.w[BClock],gH);
    if (C.barStyle != L"transparent") Fill(br.clock, gH / 2, T.layer1);
    if (C.barStyle == L"pills") Stroke(br.clock, gH / 2, T.outlineVariant);
    if (utilW) Group(R(plan.x[BTools],gTop,plan.w[BTools],gH));
    float avail = br.clock.right - x - 10;
    bool showDate = !dt.empty() && clockW + timerW <= avail;
    if (!showDate) clockW = tw;
    // Center the clock in the free part like ii's fillWidth layout.
    float cx0 = x + std::max(0.f, (avail - clockW - timerW) / 2);

    Text(tm, R(cx0, gTop, tw + 2, gH), 17, T.onLayer1);
    if (showDate) {
        Text(L"•", R(cx0 + tw + 4, gTop, bw + 2, gH), 15, T.onLayer1);
        Text(dt, R(cx0 + tw + 8 + bw, gTop, dw + 2, gH), 15, T.onLayer1);
    }
    if (tt > 0.01f && timerFull > 0) {
        float a = std::clamp(tt, 0.f, 1.f);
        float tx = cx0 + clockW + 12 + (1 - a) * 12;
        D2D1_RECT_F pill = R(tx - 6, cy - 12, timerFull - 12 + 10, 24);
        Fill(pill, 12, (lastBreak ? T.tertiary : T.primary).alpha(.18f * a));
        Icon(lastBreak ? ic::coffee : ic::timer, tx + 9, cy, 15, (lastBreak ? T.tertiary : T.primary).alpha(a));
        Text(lastTimer, R(tx + 22, gTop, timerFull - 24, gH), 15, T.onLayer1.alpha(a), 600);
        if (Hover(pill)) s.hand = true;
        if (Clicked(pill)) OpenTimerPanel(s.mon);
    }
    x = plan.x[BTools]+6;
    if (utilW) {
        // screenshot, color picker, clipboard, calculator, terminal, microphone, volume, theme (each can be turned off)
        enum { Shot, Pick, Clip, Calc, Term, Mic, Vol, Theme };
        bool shown[] = {C.showScreenshot, C.showPicker, C.showClipboard, C.showCalculator, C.showTerminal,
                        C.showMic, C.showVolume, C.showTheme};
        for (int id = 0; id < 8; id++) {
            if (!shown[id]) continue;
            D2D1_RECT_F r = R(x + 2, cy - 13, 26, 26);
            float bx = x + 15;
            // a button whose panel is open stays lit
            bool panel = S.popPinned && !S.popClosing && S.popMon == s.mon &&
                         ((id == Clip && S.popKind == PopKind::Clipboard) || (id == Calc && S.popKind == PopKind::Calculator));
            float lit = std::clamp(Animate(Key("util-lit", s.mon, id), panel ? 1.f : 0.f, 260, kExprFast), 0.f, 1.f);
            Col base = Mix(T.secondaryContainer, T.layer2, lit), ink = lit > .5f ? T.onSecondaryContainer : T.onLayer2;
            if (id == Mic) {  // muted: the button turns to the error color
                float m = std::clamp(Animate(Key("util-mic", s.mon), g_audio.micMuted ? 1.f : 0.f, 260, kExprFast), 0.f, 1.f);
                base = Mix(T.errorContainer, T.layer2, m);
                if (m > .5f) ink = T.onErrorContainer;
            }
            bool click = BarButton(r, 13, base, ink);
            switch (id) {
                case Shot:
                    if (click) SendKeys({VK_LWIN, VK_SHIFT, 'S'});
                    Icon(ic::screenshot_region, bx, cy, 17, ink);
                    break;
                case Pick:
                    if (click) StartColorPicker();
                    Icon(ic::colorize, bx, cy, 17, ink);
                    break;
                case Clip:
                    if (click) TogglePopup(PopKind::Clipboard, s.mon, mapAnchor(r));
                    Icon(ic::content_paste, bx, cy, 17, ink);
                    break;
                case Calc:
                    if (click) TogglePopup(PopKind::Calculator, s.mon, mapAnchor(r));
                    Icon(ic::calculate, bx, cy, 17, ink);
                    break;
                case Term:
                    if (click) PostMessageW(g_msgWnd,WM_APP+336,0,0);
                    Icon(ic::terminal, bx, cy, 17, ink);
                    break;
                case Mic:
                    if (click) RequestAudio(4);
                    Icon(g_audio.micMuted ? ic::mic_off : ic::mic, bx, cy, 17, ink);
                    break;
                case Vol: {
                    // the ring shows the level as it changes (keys, other apps, the panel); click mutes, wheel sets
                    if (click) RequestAudio(5);
                    if (float wh=WheelIn(r)) RequestAudio(6,(LPARAM)std::lround(wh*20));
                    float level = g_audio.muted ? 0.f : std::max(0.f, g_audio.volume);
                    float shownLevel = std::clamp(Animate(Key("util-vol", s.mon), level, 220, kEmphDecel), 0.f, 1.f);
                    if (!FlatBar()) Ring(bx, cy, 12, shownLevel, T.outlineVariant, g_audio.muted ? T.error : T.primary, 2);
                    Icon(VolumeIcon(), bx, cy, 15, g_audio.muted ? T.error : ink);
                    break;
                }
                case Theme:
                    if (click) ToggleDarkMode();
                    Icon(T.dark ? ic::light_mode : ic::dark_mode, bx, cy, 17, ink);
                    break;
            }
            x += 30;
        }
    }
    br.battery = {};
    x=plan.x[BPower];
    if (bat) {
        Group(R(x,gTop,batW,gH));
        D2D1_RECT_F pill = R(x + 6, cy - 9, 36, 18);
        br.battery = {x, gTop, x + batW, gTop + gH};
        bool low = g_stats.battery <= 20 && !g_stats.charging;
        Col hi = low ? T.error : T.onSecondaryContainer;
        if (FlatBar()) {
            Text(Fmt(L"%d%%",g_stats.battery),pill,12,low ? T.error : T.onLayer1,600,1);
        } else {
        Fill(pill, 9, T.secondaryContainer);
        float fw = 36 * std::clamp(g_stats.battery / 100.f, 0.f, 1.f);
        G.dc->PushAxisAlignedClip(R(pill.left, pill.top, fw, 18), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        Fill(pill, 9, hi);
        G.dc->PopAxisAlignedClip();
        std::wstring pct = Fmt(L"%d", g_stats.battery);
        if (g_stats.charging && g_stats.battery < 100) Icon(ic::bolt, pill.left + 8, cy, 12, T.onSecondaryContainer.alpha(0.9f));
        Text(pct, pill, 12, fw > 22 ? (low ? T.onError : T.secondaryContainer) : T.onSecondaryContainer, 600, 1);
        }
    }

    // ---------- left section (can be turned off) ----------
    unsigned hoveredTask=0;
    D2D1_RECT_F taskAnchor{};
    int hoveredAi=-1;
    float aiWidth=0;
    D2D1_RECT_F aiAnchor{};
    if (providers) aiAnchor=DrawAiStrip(plan.x[BAi]+plan.w[BAi],cy,plan.w[BAi],s.mon,hoveredAi,aiWidth);
    if (miniMode && !simple) {
        float x=plan.x[BTasks]+5;
        int slots=std::max(0,(int)((plan.w[BTasks]-10+.01f)/34));
        if (slots) {
            if (PillBar()) Group(R(x-5,gTop,slots*34.f+10,gH));
            DrawMiniStrip(s,x,cy,slots,hoveredTask,taskAnchor,sx);
        }
    } else if (C.showLeft && !simple) {
    float lx=plan.x[BTasks]+10, endLeft=plan.x[BTasks]+plan.w[BTasks]+5;
    if (PillBar()) {
        // One pill around the left button and the window title.
        float tr = endLeft - 13, tx = lx + 36;
        float tw2 = 0;
        if (tr - tx > 40) {
            bool here = S.activeWnd && MonitorFromWindow(S.activeWnd, MONITOR_DEFAULTTONEAREST) == g_mons[s.mon].hm;
            tw2 = std::min(tr - tx, std::max(TextW(here ? S.activeApp : L"Desktop", 12), TextW(here ? S.activeTitle : L"Workspace 10", 15)) + 14);
        }
        Group(R(lx - 10, gTop, 36 + 10 + tw2, gH));
    }
    D2D1_RECT_F lb = R(lx - 6, cy - 16, 32, 32);
    bool lbOn = S.overviewOpen && S.overviewMon == s.mon;
    if (BarButton(lb, 16, lbOn ? T.secondaryContainer : Col{0, 0, 0, 0}, T.onLayer0)) ToggleOverview(s.mon);
    Sparkle(lx + 10, cy, 10, lbOn ? T.onSecondaryContainer : T.onLayer0);
    float titleX = lx + 36, titleR = endLeft - 13;
    if (titleR - titleX > 40) {
        bool here = S.activeWnd && MonitorFromWindow(S.activeWnd, MONITOR_DEFAULTTONEAREST) == g_mons[s.mon].hm;
        std::wstring app = here ? S.activeApp : L"Desktop";
        std::wstring title = here ? S.activeTitle : Fmt(L"Workspace %d", [&] {
            for (auto* w : list) if (w->shown) return w->id;
            return 1;
        }());
        Text(app, R(titleX, cy - 17, titleR - titleX, 16), 12, T.subtext);
        Text(title, R(titleX, cy - 3, titleR - titleX, 20), 15, T.onLayer0);
    }

    }  // left section

    // ---------- right section: indicators ----------
    float ix = plan.x[BStatus]+4;
    D2D1_RECT_F ir = R(ix, cy - 15, iw, 30);
    br.indicators = ir;
    if (PillBar()) Group(R(ir.left-4,gTop,ir.right-ir.left+8,gH));
    bool on = S.sidebarOpen && S.sidebarMon == s.mon;
    if (MiddleClicked(ir)) SetDnd(!g_dnd);  // the shell's do not disturb
    if (BarButton(ir, 15, on ? T.secondaryContainer : Col{0, 0, 0, 0}, T.onLayer0)) ToggleSidebar(s.mon);
    Col fg = on ? T.onSecondaryContainer : T.onLayer0;
    float px = ix + 10 + 9.5f;
    float dndT = std::clamp(Animate(Key("dnd-icon", s.mon), g_dnd ? 1.f : 0.f, 320, kExprFast), 0.f, 1.f);
    for (auto* icn : icons) {
        if (icn == ic::notifications || icn == ic::notifications_paused) {
            // the bell turns into the do-not-disturb sign and back
            if (dndT < .99f) Icon(icn, px, cy, 19 * (1 - .3f * dndT), fg.alpha(1 - dndT));
            if (dndT > .01f) Icon(ic::do_not_disturb_on, px, cy, 19 * (.7f + .3f * dndT), fg.alpha(dndT));
        } else Icon(icn, px, cy, 19, fg);
        if (icn == ic::notifications && !g_dnd && !S.notes.empty()) {
            float bx = px + 6, by = cy - 7;
            std::wstring cnt = S.notes.size() > 99 ? L"99" : Fmt(L"%d", (int)S.notes.size());
            float bwid = std::max(13.f, TextW(cnt, 10, 600) + 5);
            if (!FlatBar()) Fill(R(bx-bwid/2,by-6.5f,bwid,13),6.5f,fg);
            Text(cnt,R(bx-bwid/2,by-6.5f,bwid,13),10,FlatBar()?T.primary:(on?T.secondaryContainer:T.layer0),600,1);
        }
        px += 27;
    }

    // The tray reserves its animated width before adjacent parts are placed.
    if (!simple) {
        float edge=plan.x[BTray]+plan.w[BTray];
        auto arrow = R(edge - 30 - pinned.size()*step, cy - 15, 30, 30);
        s.traySplit = arrow.left + 15;
        auto pill=D2D1_RECT_F{arrow.left-full*open,cy-15,edge,cy+15};
        if (C.barStyle != L"transparent") Fill(pill,15,T.layer1);

        auto& in = s.in;
        bool dragging = in.down && !s.movingIcon.empty() && std::abs(in.x-in.px) >= 6;
        ComPtr<ID2D1Bitmap> ghost;
        auto drawItem = [&](const TrayItem& item, float x, bool active) {
            auto cell = R(x, cy-13, 26, 26);
            if (active) {
                s.trayHits.push_back({cell,item.identity});
                if (Hover(cell)) { s.hand = true; if (!FlatBar()) Fill(cell,13,T.onLayer1.alpha(.12f)); }
                bool right = RightClicked(cell);
                if (right || Clicked(cell)) {
                    POINT pt{};
                    GetCursorPos(&pt);
                    TrayClick(item,right,pt);
                }
            }
        auto& bmp = item.bitmap;
            if (!bmp) bmp = BitmapFromHicon(item.icon);
            bool moving = dragging && item.identity == s.movingIcon;
            if (moving) ghost = bmp;
            if (bmp) Image(bmp.Get(), R(x+4,cy-9,18,18),0,moving ? .25f : 1.f,false);
        };
        if (open > .001f && full) {
            G.dc->PushAxisAlignedClip({pill.left,pill.top,arrow.left,pill.bottom},D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
            for (size_t i=0; i<hidden.size(); ++i)
                drawItem(*hidden[i],pill.left + 2 + i*step, g_trayOpen && open>.99f);
            G.dc->PopAxisAlignedClip();
        }
        for (size_t i=0; i<pinned.size(); ++i) drawItem(*pinned[i],arrow.right + i*step,true);
        // Keep the Modern outline continuous around the arrow and pinned icons.
        bool modern = C.barStyle == L"pills";
        bool toggle;
        if (modern) {
            bool over = Hover(arrow);
            if (over) s.hand = true;
            if (g_trayOpen || over) {
                auto tint = g_trayOpen ? T.secondaryContainer : T.onLayer1.alpha(.12f);
                Fill(R(arrow.left+2,cy-13,26,26),13,tint);
            }
            Stroke(pill,15,T.outlineVariant);
            toggle = Clicked(arrow);
        } else {
            toggle = BarButton(arrow,15,g_trayOpen ? T.secondaryContainer : T.layer1,T.onLayer1);
        }
        if (toggle) {
            g_trayOpen = !g_trayOpen;
            if (g_trayOpen) PollTray();
            g_frameWanted = true;
            DirtyBars();
        }
        Icon(g_trayOpen ? ic::chevron_right : ic::chevron_left,s.traySplit,cy,20,
             g_trayOpen ? T.onSecondaryContainer : T.onLayer1);
        if (ghost) {
            Circle(in.x,cy,14,T.primary);
            Image(ghost.Get(),R(in.x-10,cy-10,20,20),0,1,false);
        }
    }

    // Scroll zones: left 30% volume, right 30% brightness of this display (the middle switches workspaces).
    if (s.in.wheel && s.in.inside) {
        float wh = s.in.wheel;
        s.in.wheel = 0;
        float fx = s.in.x / W;
        if (fx < 0.3f) {
            RequestAudio(6,(LPARAM)std::lround(wh*20));
        } else if (fx > 0.7f) {
            int d = (int)std::lround((wh > 0 ? 5 : -5) * std::fabs(wh));
            HMONITOR hm = g_mons[s.mon].hm;
            if (S.brightness >= 0 && g_brightMon.load() == hm) S.brightness = std::clamp(S.brightness + d, 0, 100);
            StepBrightness(hm, d);
            ShowOsd(1);
            DirtyBars();
        }
    }

    // Hover targets for popups (bar coordinates == monitor-relative DIPs)
    PopKind k = PopKind::None;
    D2D1_RECT_F a{};
    if (hoveredAi>=0) {
        if (aiHover!=hoveredAi) S.hoverSince=NowMs();
        aiHover=hoveredAi;
        k=PopKind::AiUsagePanel; a=aiAnchor;
    } else if (hoveredTask) {
        if (miniHover!=hoveredTask) S.hoverSince=NowMs();
        miniHover=hoveredTask;
        k=PopKind::TaskPreview; a=taskAnchor;
    } else if (showRes && Hover(br.resources)) { k = PopKind::Resources; a = br.resources; }
    else if (showMed && Hover(br.media)) { k = PopKind::Media; a = br.media; }
    else if (Hover(br.clock)) { k = PopKind::Clock; a = br.clock; }
    else if (bat && Hover(br.battery)) { k = PopKind::Battery; a = br.battery; }
    if (k != PopKind::None) {
        if (S.hoverKind != k || S.hoverMon != s.mon) S.hoverSince = NowMs();
        S.hoverKind = k;
        S.hoverMon = s.mon;
        S.hoverAnchor = mapAnchor(a);
    } else if (S.hoverMon == s.mon) {
        S.hoverKind = PopKind::None;
    }
    if (showMed && Clicked(br.media)) MediaCommand(0);
    s.in.x=originalX; s.in.cx=originalCx; s.in.px=originalPx;
    s.traySplit*=sx;
    for (auto& hit:s.trayHits) hit.box=mapAnchor(hit.box);
    G.dc->SetTransform(D2D1::Matrix3x2F::Identity());
}

// Concave screen corner (ii ScreenCorners / hug corners). corner: 0 TL, 1 TR, 2 BL, 3 BR
void DrawCorner(Surface& s, int corner, Col c) {
    float r = s.W();
    ComPtr<ID2D1PathGeometry> g;
    ComPtr<ID2D1GeometrySink> k;
    G.factory->CreatePathGeometry(&g);
    g->Open(&k);
    D2D1_POINT_2F p0, p1, p2;
    switch (corner) {
        case 0: p0 = {0, 0}; p1 = {r, 0}; p2 = {0, r}; break;
        case 1: p0 = {r, 0}; p1 = {r, r}; p2 = {0, 0}; break;
        case 2: p0 = {0, r}; p1 = {0, 0}; p2 = {r, r}; break;
        default: p0 = {r, r}; p1 = {0, r}; p2 = {r, 0}; break;
    }
    k->BeginFigure(p0, D2D1_FIGURE_BEGIN_FILLED);
    k->AddLine(p1);
    k->AddArc({p2, {r, r}, 0, D2D1_SWEEP_DIRECTION_COUNTER_CLOCKWISE, D2D1_ARC_SIZE_SMALL});
    k->EndFigure(D2D1_FIGURE_END_CLOSED);
    k->Close();
    G.brush->SetColor(c.d2d());
    G.dc->FillGeometry(g.Get(), G.brush.Get());
}

// ============================================================================
// Bar popups
// ============================================================================

std::wstring Gb(double v) { return Fmt(v >= 10 ? L"%.0f GB" : L"%.1f GB", v); }

std::wstring Clock(double sec) {
    int s = (int)std::max(0.0, sec);
    return s >= 3600 ? Fmt(L"%d:%02d:%02d", s / 3600, s / 60 % 60, s % 60) : Fmt(L"%d:%02d", s / 60, s % 60);
}

std::wstring Uptime() {
    ULONGLONG ms = GetTickCount64();
    int m = int(ms / 60000);
    if (m < 60) return Fmt(L"Up %dm", m);
    if (m < 60 * 24) return Fmt(L"Up %dh %dm", m / 60, m % 60);
    return Fmt(L"Up %dd %dh", m / 1440, m / 60 % 24);
}

void PopupHeader(float x, float& y, const wchar_t* icon, const std::wstring& label, Col fg) {
    Icon(icon, x + 10, y + 11, 19, fg);
    Text(label, R(x + 26, y, 200, 22), 15, fg, 600);
    y += 28;
}

void PopupRow(float x, float& y, float w, const wchar_t* icon, const std::wstring& label, const std::wstring& value) {
    Icon(icon, x + 9, y + 10, 15, T.onSurfaceVariant);
    Text(label, R(x + 24, y, w - 24, 20), 13, T.onSurfaceVariant);
    Text(value, R(x + 24, y, w - 24, 20), 13, T.onSurface, 500, 2);
    y += 22;
}

D2D1_SIZE_F PopupSize(PopKind k) {
    switch (k) {
        case PopKind::Resources: return {C.showResources ? 470.f : 300.f, 128};
        case PopKind::Media: return {440, 160};
        case PopKind::Clock: return {260, 96};
        case PopKind::Battery: return {220, 84};
        case PopKind::Clipboard: return {380, 460};
        case PopKind::Calculator: return {300, 420};
        case PopKind::TaskPreview: return {320, 224};
        case PopKind::TaskMenu: return {254, 265};
        case PopKind::AiUsagePanel: return {256,168};
        default: return {10, 10};
    }
}

void DrawMediaPanel(D2D1_RECT_F box) {
    Scheme& k = T;  // the selected theme, not the cover colors
    Fill(box, 23, k.layer0);
    Stroke(box, 23, k.layer0Border);
    float pad = 13, cs = box.bottom - box.top - 2 * pad;
    D2D1_RECT_F cover = R(box.left + pad, box.top + pad, cs, cs);
    if (S.art) Image(S.art.Get(), cover, 8);
    else {
        Fill(cover, 8, k.layer1.alpha(0.5f));
        Icon(ic::music_note, cover.left + cs / 2, cover.top + cs / 2, 40, k.onLayer1);
    }
    float x = cover.right + 15, w = box.right - pad - x;
    Text(S.hasMedia ? S.title : L"No media", R(x, box.top + pad, w, 24), 17, k.onLayer0);
    Text(S.artist, R(x, box.top + pad + 24, w, 18), 12, k.subtext);
    double pos = S.position + (S.playing ? (NowMs() - S.mediaRead) / 1000.0 : 0);
    if (S.duration > 0) pos = std::min(pos, S.duration);
    float frac = S.duration > 0 ? float(pos / S.duration) : 0;
    float by = box.bottom - pad - 24;
    Text(Clock(pos) + L" / " + Clock(S.duration), R(x, by - 22, w, 18), 15, k.subtext);
    // prev, progress, next, play
    float bs = 24;
    D2D1_RECT_F prev = R(x, by, bs, bs), play = R(box.right - pad - 44, by - 10, 44, 44);
    D2D1_RECT_F next = R(play.left - 6 - bs, by, bs, bs);
    if (Button(prev, 12, Col{0, 0, 0, 0}, k.onLayer0)) MediaCommand(-1);
    Icon(ic::skip_previous, prev.left + bs / 2, prev.top + bs / 2, 22, k.onSecondaryContainer);
    if (Button(next, 12, Col{0, 0, 0, 0}, k.onLayer0)) MediaCommand(1);
    Icon(ic::skip_next, next.left + bs / 2, next.top + bs / 2, 22, k.onSecondaryContainer);
    float px = prev.right + 8, pw = next.left - 8 - px, pyc = by + bs / 2;
    D2D1_RECT_F track = R(px - 6, pyc - 16, pw + 12, 32);  // generous hit area
    // Drag to seek: the handle follows the pointer, the player is asked on release.
    auto& in = g_cur->in;
    static bool seeking = false;
    float z = g_cur->zoom;
    if (in.down && !seeking && In(track, in.px / z, in.py / z) && S.duration > 0) seeking = true;
    if (seeking) {
        frac = std::clamp((in.x / z - px) / pw, 0.f, 1.f);
        g_frameWanted = true;
        if (!in.down) {
            seeking = false;
            SeekMedia(frac);
        }
    }
    // Wavy played part like ii StyledSlider (wave when playing)
    float filled = pw * frac;
    if (filled > 1) {
        if (S.playing) {
            ComPtr<ID2D1PathGeometry> g;
            ComPtr<ID2D1GeometrySink> sk;
            G.factory->CreatePathGeometry(&g);
            g->Open(&sk);
            double ph = NowMs() / 1000.0 * 6;
            sk->BeginFigure({px, pyc}, D2D1_FIGURE_BEGIN_HOLLOW);
            for (float t = 2; t <= filled; t += 2) sk->AddLine({px + t, pyc + 3 * (float)std::sin(t * 0.35 - ph)});
            sk->EndFigure(D2D1_FIGURE_END_OPEN);
            sk->Close();
            ComPtr<ID2D1StrokeStyle> st;
            D2D1_STROKE_STYLE_PROPERTIES p{D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_LINE_JOIN_ROUND};
            G.factory->CreateStrokeStyle(p, nullptr, 0, &st);
            G.brush->SetColor(k.primary.d2d());
            G.dc->DrawGeometry(g.Get(), G.brush.Get(), 3, st.Get());
            g_frameWanted = true;
        } else Line(px, pyc, px + filled, pyc, k.primary, 3);
    }
    Line(std::min(px + filled + 6, px + pw), pyc, px + pw, pyc, k.secondaryContainer, 3);
    Fill(R(px + filled - 2, pyc - 8, 4, 16), 2, k.primary);
    if (Hover(track)) g_cur->hand = true;
    Clicked(track);  // handled by the drag above
    // ii PlayerControl: circle when paused, rounded square when playing, colors cross-fade.
    float pt = Animate(Key("media-play"), S.playing ? 1.f : 0.f, 350, kExprFast);
    float pc = std::clamp(pt, 0.f, 1.f);
    Col pBg = Mix(k.primary, k.secondaryContainer, pc), pFg = Mix(k.onPrimary, k.onSecondaryContainer, pc);
    float prad = 22 - 8 * pt;
    if (Button(play, prad, pBg, pFg)) MediaCommand(0);
    float isz = 24 * (0.85f + 0.15f * std::fabs(2 * pc - 1));
    if (pc < 0.99f) Icon(ic::play_arrow, play.left + 22, play.top + 22, isz, pFg.alpha(1 - pc), true);
    if (pc > 0.01f) Icon(ic::pause, play.left + 22, play.top + 22, isz, pFg.alpha(pc), true);
}

void DrawClipboardPanel(D2D1_RECT_F box);
void DrawCalculatorPanel(D2D1_RECT_F box);
void DrawMiniPanel(D2D1_RECT_F box) {
    auto* t=MiniById(miniPopup);
    Fill(box,16,T.layer0);
    Stroke(box,16,T.layer0Border);
    if (!t) return;
    float x=box.left+10, y=box.top+10, w=box.right-x-10;
    DrawMiniIcon(*t,x+18,y+20,27,1);
    Text(t->app,R(x+42,y,w-46,17),12,T.subtext,500);
    Text(t->title.empty()?t->app:t->title,R(x+42,y+16,w-46,24),15,T.onLayer0,600);
    y+=48;
    if (S.popKind==PopKind::TaskPreview) {
        auto rect=R(x,y,w,box.bottom-y-10);
        Fill(rect,11,T.layer1);
        DrawMiniIcon(*t,x+w/2,(y+rect.bottom)/2,68,1);
        if (Hover(box)) g_cur->hand=true;
        if (Clicked(box)) RequestMini(t->id,MiniAction::Restore);
        return;
    }
    struct Entry { const wchar_t* label; const wchar_t* icon; MiniAction action; };
    const Entry items[]={
        {L"Restore",ic::open_in_new,MiniAction::Restore},
        {L"Maximize",ic::fullscreen,MiniAction::Maximize},
        {L"Close",ic::close,MiniAction::Close},
        {L"Open file location",ic::open_with,MiniAction::Location},
        {L"End task",ic::delete_,MiniAction::End}
    };
    for (auto& item:items) {
        bool danger=item.action==MiniAction::End;
        if (danger) { Fill(R(x+8,y+5,w-16,1),0,T.outlineVariant); y+=12; }
        auto row=R(x,y,w,36);
        Col ink=danger?T.error:T.onLayer0;
        float hover=Animate(Key("mini-row",(int)item.action),Hover(row)?1.f:0.f,130);
        Fill(row,10,(danger?T.error:T.primary).alpha(.14f*hover));
        Icon(item.icon,x+20,y+18,19,ink);
        Text(item.label,R(x+40,y,w-46,36),14,ink,500);
        if (Hover(row)) g_cur->hand=true;
        if (Clicked(row)) RequestMini(t->id,item.action);
        y+=37;
    }
}

// DWM owns the image. Register only after the popup's entrance motion settles.
void SyncMiniThumb() {
    auto* t=MiniById(miniPopup);
    if (!g_popup || !g_popup->shown || S.popKind!=PopKind::TaskPreview || S.popClosing ||
        !t || NowMs()-S.popOpened<350) { DropMiniThumb(); return; }
    if (thumbTask==t->id) return;
    DropMiniThumb();
    thumbTask=t->id;
    SIZE src{};
    HTHUMBNAIL thumb{};
    if (FAILED(DwmRegisterThumbnail(g_popup->hwnd,t->hwnd,&thumb))) return;
    if (FAILED(DwmQueryThumbnailSourceSize(thumb,&src)) || src.cx<=0 || src.cy<=0) {
        DwmUnregisterThumbnail(thumb); return;
    }
    float z=g_popup->dpi/96.f*PopupZoom();
    float scale=std::min(284.f/src.cx,146.f/src.cy)*z;
    int w=(int)(src.cx*scale), h=(int)(src.cy*scale);
    int x=(int)(170*z)-w/2, y=(int)(146*z)-h/2;
    DWM_THUMBNAIL_PROPERTIES props{};
    props.dwFlags=DWM_TNP_RECTDESTINATION|DWM_TNP_VISIBLE|DWM_TNP_OPACITY;
    props.rcDestination={x,y,x+w,y+h};
    props.fVisible=TRUE;
    props.opacity=255;
    if (!w || !h || FAILED(DwmUpdateThumbnailProperties(thumb,&props))) DwmUnregisterThumbnail(thumb);
    else { miniThumb=thumb; g_popup->dirty=true; }
}

void DrawPopup(Surface& s) {
    const float m = 10;  // ii elevationMargin
    s.zoom = PopupZoom();
    float bw = s.W() / s.zoom, bh = s.H() / s.zoom;
    // ii motion: opacity on the effects curve, size and position on the expressive spatial spring.
    float t = Animate(Key("pop-open"), S.popClosing ? 0.f : 1.f, S.popClosing ? 120.f : 200.f, S.popClosing ? kEmphAccel : kExprEffects);
    float sp = Animate(Key("pop-move"), S.popClosing ? 0.f : 1.f, S.popClosing ? 150.f : 350.f, S.popClosing ? kEmphAccel : kExprFast);
    float sc = 0.9f + 0.1f * sp;
    G.dc->SetTransform(D2D1::Matrix3x2F::Scale(sc, sc, {bw / 2, 0}) * D2D1::Matrix3x2F::Translation(0, (1 - sp) * -10) *
                       D2D1::Matrix3x2F::Scale(s.zoom, s.zoom));
    t = std::clamp(t, 0.f, 1.f);
    D2D1_RECT_F box = R(m, m, bw - 2 * m, bh - 2 * m);
    ComPtr<ID2D1Layer> layer;
    G.dc->CreateLayer(&layer);
    G.dc->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE, D2D1::IdentityMatrix(), t), layer.Get());
    // soft shadow
    for (int i = 3; i >= 1; i--) Fill(R(box.left - i, box.top - i + 2, box.right - box.left + 2 * i, box.bottom - box.top + 2 * i), 14.f + i, T.shadow.alpha(0.05f));
    if (S.popKind==PopKind::AiUsagePanel) DrawAiPanel(box);
    else if (S.popKind==PopKind::TaskPreview || S.popKind==PopKind::TaskMenu) {
        DrawMiniPanel(box);
    } else if (S.popKind == PopKind::Media) {
        DrawMediaPanel(box);
    } else if (S.popKind == PopKind::Clipboard) {
        DrawClipboardPanel(box);
    } else if (S.popKind == PopKind::Calculator) {
        DrawCalculatorPanel(box);
    } else {
        Fill(box, 12, T.layer0);
        Stroke(box, 12, T.layer0Border);
        float x = box.left + 12, y = box.top + 12;
        if (S.popKind == PopKind::Resources) {
            float cw = (box.right - box.left - 24 - 24) / 3;
            float yy = y;
            PopupHeader(x, yy, ic::memory, L"RAM", T.onSurface);
            PopupRow(x, yy, cw, ic::timelapse, L"Used:", Gb(g_stats.ramUsedGb));
            PopupRow(x, yy, cw, ic::check_circle, L"Free:", Gb(g_stats.ramTotalGb - g_stats.ramUsedGb));
            PopupRow(x, yy, cw, ic::dashboard, L"Total:", Gb(g_stats.ramTotalGb));
            x += cw + 12;
            yy = y;
            PopupHeader(x, yy, ic::swap_horiz, L"Swap", T.onSurface);
            PopupRow(x, yy, cw, ic::timelapse, L"Used:", Gb(g_stats.swapUsedGb));
            PopupRow(x, yy, cw, ic::check_circle, L"Free:", Gb(std::max(0.0, g_stats.swapTotalGb - g_stats.swapUsedGb)));
            PopupRow(x, yy, cw, ic::dashboard, L"Total:", Gb(g_stats.swapTotalGb));
            x += cw + 12;
            yy = y;
            PopupHeader(x, yy, ic::planner_review, L"CPU", T.onSurface);
            PopupRow(x, yy, cw, ic::bolt, L"Load:", Fmt(L"%d%%", (int)std::lround(g_stats.cpu * 100)));
            PopupRow(x, yy, cw, ic::schedule, Uptime(), L"");
        } else if (S.popKind == PopKind::Clock) {
            PopupHeader(x, y, ic::calendar_month, FormatTime(L"dddd, d MMMM yyyy", S.now), T.onSurface);
            PopupRow(x, y, box.right - x - 12, ic::schedule, L"Uptime", Uptime().substr(3));
            PopupRow(x, y, box.right - x - 12, ic::notifications, L"Notifications", Fmt(L"%d", (int)S.notes.size()));
        } else if (S.popKind == PopKind::Battery) {
            PopupHeader(x, y, g_stats.charging ? ic::battery_charging_full : ic::battery_full, L"Battery", T.onSurface);
            PopupRow(x, y, box.right - x - 12, ic::bolt, L"Charge:", Fmt(L"%d%%", g_stats.battery));
            PopupRow(x, y, box.right - x - 12, ic::info, L"State:", g_stats.charging ? L"Charging" : L"Discharging");
        }
    }
    G.dc->PopLayer();
    G.dc->SetTransform(D2D1::Matrix3x2F::Identity());
    if (S.popClosing && t <= 0.01f) {
        S.popKind = PopKind::None;
        S.popClosing = false;
        S.popPinned = false;
    }
}

}  // namespace

namespace {

// ============================================================================
// Surfaces per monitor
// ============================================================================

struct MonSurfaces {
    Surface* bar = nullptr;
    Surface* corners[4] = {};
};
std::vector<MonSurfaces> g_ms;

void ShowOsd(int kind);
void CloseSidebar();
void CloseSession();
void CloseOverview();
void ForceForeground(HWND h);
float CornerR() { return 23.f; }  // ii rounding.screenRounding

void DrawSurface(Surface& s);

void BuildSurfaces() {
    DropMiniThumb();
    for (auto& m : g_ms) {
        DestroySurface(m.bar);
        for (auto* c : m.corners) DestroySurface(c);
    }
    g_ms.clear();
    DestroySurface(g_popup);
    g_popup = nullptr;
    RefreshMonitors();
    g_barRects.assign(g_mons.size(), {});
    for (size_t i = 0; i < g_mons.size(); i++) {
        MonSurfaces ms;
        ms.bar = CreateSurface(Kind::Bar, (int)i, false, false);
        for (int c = 0; c < 4; c++) ms.corners[c] = CreateSurface(Kind::Corner, (int)i * 4 + c, true, false);
        g_ms.push_back(ms);
    }
    g_popup = CreateSurface(Kind::Popup, 0, false, false);
}

bool MonitorFullscreen(int mon) {
    for (auto& w : g_tiling.ws)
        if (w.mon == mon && w.shown && w.full) return true;
    return false;
}

// Capture overlays already display a frozen desktop. Do not put a second live bar above it.
bool CaptureOverlay(HWND h) {
    if (!h || !IsWindowVisible(h) || IsIconic(h)) return false;
    auto path = ProcessPath(h);
    auto exe = PathFindFileNameW(path.c_str());
    if (_wcsicmp(exe,L"ScreenClippingHost.exe") && _wcsicmp(exe,L"SnippingTool.exe") &&
        _wcsicmp(exe,L"ScreenSketch.exe")) return false;
    DWORD cloaked = 0;
    DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
    if (cloaked) return false;
    LONG style = GetWindowLongW(h,GWL_STYLE);
    return !(style & WS_CHILD) && !(style & WS_CAPTION) && !(style & WS_THICKFRAME);
}
bool CoversDisplay(HWND h, const RECT& rc) {
    RECT r{};
    return GetWindowRect(h, &r) && r.left <= rc.left+2 && r.top <= rc.top+2 &&
           r.right >= rc.right-2 && r.bottom >= rc.bottom-2;
}
std::set<HWND> captureOverlays;
constexpr UINT WM_CAPTURE_OVERLAY = WM_APP + 365;
constexpr UINT WM_REDIRECT_START = WM_APP + 366;
bool IsStartHost(HWND h) {
    if (!h) return false;
    auto path = ProcessPath(h);
    return !_wcsicmp(PathFindFileNameW(path.c_str()), L"StartMenuExperienceHost.exe");
}
void RedirectStart(HWND h);

void PlaceSurfaces() {
    for (size_t i = 0; i < g_ms.size() && i < g_mons.size(); i++) {
        auto& mon = g_mons[i];
        float sc = mon.dpi / 96.f;
        int barPx=BarPixels(mon.dpi);
        float barDpi=mon.dpi*BarScale();
        bool full = MonitorFullscreen((int)i);
        for (HWND overlay : captureOverlays)
            if (CoversDisplay(overlay, mon.rc)) full = true;
        if (full) {
            Hide(g_ms[i].bar);
            for (auto* c : g_ms[i].corners) Hide(c);
            continue;
        }
        Surface* b = g_ms[i].bar;
        RECT br{mon.rc.left, mon.rc.top, mon.rc.right, mon.rc.top + barPx};
        if (!b->shown || !EqualRect(&b->rc,&br) || b->dpi!=barDpi) Place(*b,br,barDpi);
        bool hug = C.barStyle == L"hug";
        for (int c = 0; c < 4; c++) {
            Surface* s = g_ms[i].corners[c];
            bool top = c < 2;
            bool want = top ? (hug || C.screenCorners) : C.screenCorners;
            if (!want) { Hide(s); continue; }
            int r=(int)std::ceil(CornerR()*sc*(top&&hug?BarScale():1.f));
            int x = (c % 2 == 0) ? mon.rc.left : mon.rc.right - r;
            int y = top ? (hug ? mon.rc.top + barPx : mon.rc.top) : mon.rc.bottom - r;
            RECT cr{x, y, x + r, y + r};
            if (!s->shown || !EqualRect(&s->rc, &cr) || s->dpi != mon.dpi) Place(*s, cr, mon.dpi);
        }
    }
}

void DirtyAll() {
    for (auto& s : g_surfaces) s->dirty = true;
}

void DirtyBars() {
    for (auto& m : g_ms)
        if (m.bar) m.bar->dirty = true;
    if (g_popup) g_popup->dirty = true;
    // the open panel shows the same volume, brightness and notifications
    for (auto& s : g_surfaces)
        if (s->kind == Kind::Sidebar && s->shown) s->dirty = true;
}

// ============================================================================
// Popups: hover machine like ii StyledPopup
// ============================================================================

void PlacePopup() {
    if (!g_popup) return;
    if (S.popKind == PopKind::None || S.popMon < 0 || S.popMon >= (int)g_mons.size()) {
        Hide(g_popup);
        return;
    }
    auto& mon = g_mons[S.popMon];
    float sc = mon.dpi / 96.f;
    auto sz = PopupSize(S.popKind);
    float z=PopupZoom();
    float w=(sz.width+20)*z, h=(sz.height+20)*z;
    float cx=(S.popAnchor.left+S.popAnchor.right)*.5f*BarScale();
    float x=std::clamp(cx-w/2,0.f,std::max(0.f,(mon.rc.right-mon.rc.left)/sc-w));
    LONG left=mon.rc.left+LONG(std::lround(x*sc));
    LONG top=mon.rc.top+BarPixels(mon.dpi)-LONG(std::lround(4*z*sc));
    RECT r{left,top,left+LONG(std::lround(w*sc)),top+LONG(std::lround(h*sc))};
    if (!g_popup->shown || !EqualRect(&g_popup->rc, &r) || g_popup->dpi != mon.dpi) {
        if (!g_popup->shown) { SnapAnim(Key("pop-open"), 0); SnapAnim(Key("pop-move"), 0); }
        DropMiniThumb();
        Place(*g_popup, r, mon.dpi);
    }
}

void StepPopups() {
    double now = NowMs();
    bool overPopup = g_popup && g_popup->shown && g_popup->in.inside;
    if (S.hoverKind != PopKind::None) {
        bool same = S.popKind == S.hoverKind && S.popMon == S.hoverMon && !S.popClosing &&
                    (S.hoverKind!=PopKind::AiUsagePanel || aiPopup==aiHover) &&
                    (S.hoverKind!=PopKind::TaskPreview || miniPopup==miniHover);
        if (!same && !S.popPinned && now - S.hoverSince > 150) {
            if (S.popKind == PopKind::None) { SnapAnim(Key("pop-open"), 0); SnapAnim(Key("pop-move"), 0); }
            S.popKind = S.hoverKind;
            if (S.popKind==PopKind::TaskPreview) miniPopup=miniHover;
            if (S.popKind==PopKind::AiUsagePanel) aiPopup=aiHover;
            S.popMon = S.hoverMon;
            S.popAnchor = S.hoverAnchor;
            S.popClosing = false;
            S.popOpened = now;
            if (g_popup) g_popup->dirty = true;
        }
        S.leftSince = now;
    } else if (S.popKind != PopKind::None && !S.popPinned && !S.popClosing) {
        if (overPopup) S.leftSince = now;
        else if (now - S.leftSince > 120) {
            S.popClosing = true;
            if (g_popup) g_popup->dirty = true;
        }
    }
    PlacePopup();
    SyncMiniThumb();
}

// ============================================================================
// Actions
// ============================================================================

// windhawk.exe is 32-bit here: a bare "taskmgr.exe" would resolve to SysWOW64 (the legacy Task Manager).
// Use the 64-bit system copy through Sysnative when one exists.
bool ShellOpenQuietly(const wchar_t* file, const wchar_t* args = nullptr) {
    SHELLEXECUTEINFOW info{sizeof(info)};
    info.fMask = SEE_MASK_FLAG_NO_UI;
    info.lpFile = file;
    info.lpParameters = args;
    info.nShow = SW_SHOWNORMAL;
    return ShellExecuteExW(&info) != FALSE;
}
void OpenWindhawk() {
    wchar_t path[32768];
    DWORD n = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (n && n < ARRAYSIZE(path)) Launch(path);
}
void Launch(const std::wstring& what, const std::wstring& args) {
    std::wstring file = what;
    BOOL wow = FALSE;
    if (file.find(L'\\') == std::wstring::npos && file.find(L':') == std::wstring::npos && IsWow64Process(GetCurrentProcess(), &wow) && wow) {
        wchar_t win[MAX_PATH];
        GetWindowsDirectoryW(win, MAX_PATH);
        std::wstring native = std::wstring(win) + L"\\Sysnative\\" + file;
        if (GetFileAttributesW(native.c_str()) != INVALID_FILE_ATTRIBUTES) file = native;
    }
    ShellOpenQuietly(file.c_str(), args.empty() ? nullptr : args.c_str());
}

// Retry with an unassigned key so foreground activation does not toggle menu bars.
void ForceForeground(HWND h) {
    if (SetForegroundWindow(h) && GetForegroundWindow() == h) return;
    INPUT in[2]{};
    in[0].type = in[1].type = INPUT_KEYBOARD;
    in[0].ki.wVk = in[1].ki.wVk = 0xE8;
    in[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, in, sizeof(INPUT));
    SetForegroundWindow(h);
}

void SendKeys(std::initializer_list<BYTE> keys) {
    std::vector<INPUT> in;
    for (BYTE k : keys) {
        INPUT i{INPUT_KEYBOARD};
        i.ki.wVk = k;
        in.push_back(i);
    }
    for (auto it = keys.end(); it != keys.begin();) {
        --it;
        INPUT i{INPUT_KEYBOARD};
        i.ki.wVk = *it;
        i.ki.dwFlags = KEYEVENTF_KEYUP;
        in.push_back(i);
    }
    SendInput((UINT)in.size(), in.data(), sizeof(INPUT));
}

// Only numeric color and geometry properties cross into the Explorer mod.
void PublishCardStyle() {
    if (!g_msgWnd) return;
    auto put = [](PCWSTR key, unsigned value) {
        SetPropW(g_msgWnd,key,(HANDLE)(uintptr_t)(value+1));
    };
    auto color = [&](PCWSTR key, Col c) {
        auto byte = [](float x){ return unsigned(std::clamp(x,0.f,1.f)*255+.5f); };
        put(key,(byte(c.r)<<16)|(byte(c.g)<<8)|byte(c.b));
    };
    color(L"WP.Card",T.surfaceContainer);
    color(L"WP.Hover",T.surfaceHigh);
    color(L"WP.Border",T.outlineVariant);
    color(L"WP.Text",T.onSurface);
    color(L"WP.Body",T.onSurfaceVariant);
    color(L"WP.Accent",T.primary);
    color(L"WP.Chip",T.secondaryContainer);
    color(L"WP.ChipText",T.onSecondaryContainer);
    put(L"WP.Top",unsigned(std::ceil(BarInset())));
    put(L"WP.Size",unsigned(C.notificationSize));
    put(L"WP.Corner",(C.notificationCorner.starts_with(L"bottom")?2:0) |
                     (C.notificationCorner.ends_with(L"Left")?1:0));
    if (HWND cards=FindWindowW(L"PebbleCards",nullptr))
        PostMessageW(cards,WM_APP+201,0,0);
}

void RefreshTheme() {
    ApplyTheme();
    PublishCardStyle();
    DirtyAll();
}

// Shell-only light/dark switch; Windows' own theme is left alone.
void ToggleDarkMode() {
    g_darkNow = !g_darkNow;
    Wh_SetStringValue(L"darkMode", g_darkNow ? L"1" : L"0");
    RefreshTheme();
}

// Night light: warm gamma ramp on every display (ii Hyprsunset equivalent).
struct GammaRamp { WORD level[3][256]; };
std::mutex gammaLock;
std::map<std::wstring, GammaRamp> savedGamma;
#if !defined(WP_TEST) && !defined(WP_STANDALONE)
// Persist the untinted ramp before touching hardware. Both process roles can restore it.
std::wstring RampKey(const wchar_t* device) {
    DWORD session = 0;
    ProcessIdToSessionId(GetCurrentProcessId(), &session);
    return Fmt(L"gammaBackup%lu_%s", session, PathFindFileNameW(device));
}
void RestoreInterruptedGamma() {
    DISPLAY_DEVICEW dd{sizeof(dd)};
    for (DWORD i=0; EnumDisplayDevicesW(nullptr,i,&dd,0); ++i) {
        auto key = RampKey(dd.DeviceName);
        GammaRamp base{};
        if (Wh_GetBinaryValue(key.c_str(), &base, sizeof(base)) != sizeof(base)) continue;
        if (HDC dc = CreateDCW(nullptr,dd.DeviceName,nullptr,nullptr)) {
            if (SetDeviceGammaRamp(dc,&base)) Wh_DeleteValue(key.c_str());
            DeleteDC(dc);
        }
    }
}
#endif
void RestoreGammaLocked() {
    for (auto it = savedGamma.begin(); it != savedGamma.end();) {
        HDC dc = CreateDCW(nullptr, it->first.c_str(), nullptr, nullptr);
        bool ok = dc && SetDeviceGammaRamp(dc, &it->second);
        if (dc) DeleteDC(dc);
#if !defined(WP_TEST) && !defined(WP_STANDALONE)
        if (ok) Wh_DeleteValue(RampKey(it->first.c_str()).c_str());
#endif
        if (ok) it = savedGamma.erase(it);
        else ++it;
    }
}
void RestoreGamma() {
    std::lock_guard lock(gammaLock);
    RestoreGammaLocked();
}
void ApplyNightLight(bool on) {
    std::lock_guard lock(gammaLock);
    if (!on || g_exiting) {
        RestoreGammaLocked();
        S.nightLight = !savedGamma.empty();
        return;
    }
    double k = C.nightKelvin / 100.0;
    double r = 1, g = 1, b = 1;
    if (on) {
        g = std::clamp((99.4708025861 * std::log(k) - 161.1195681661) / 255, 0.0, 1.0);
        b = k <= 19 ? 0 : std::clamp((138.5177312231 * std::log(k - 10) - 305.0447927307) / 255, 0.0, 1.0);
    }

    DISPLAY_DEVICEW dd{sizeof(dd)};
    for (DWORD i = 0; EnumDisplayDevicesW(nullptr, i, &dd, 0); i++) {
        if (!(dd.StateFlags & DISPLAY_DEVICE_ACTIVE)) continue;
        HDC dc = CreateDCW(nullptr, dd.DeviceName, nullptr, nullptr);
        if (dc) {
            GammaRamp base{};
            auto it = savedGamma.find(dd.DeviceName);
            if (it != savedGamma.end()) base = it->second;
            else if (!GetDeviceGammaRamp(dc, &base)) { DeleteDC(dc); continue; }
#if !defined(WP_TEST) && !defined(WP_STANDALONE)
            auto key = RampKey(dd.DeviceName);
            bool createdBackup = false;
            if (it == savedGamma.end()) {
                GammaRamp pending{};
                if (Wh_GetBinaryValue(key.c_str(), &pending, sizeof(pending)) == sizeof(pending))
                    base = pending;
                else if (!Wh_SetBinaryValue(key.c_str(), &base, sizeof(base))) {
                    DeleteDC(dc);
                    continue;
                } else createdBackup = true;
            }
#endif
            GammaRamp next = base;
            for (int j = 0; j < 256; ++j) {
                next.level[0][j] = WORD(base.level[0][j] * r);
                next.level[1][j] = WORD(base.level[1][j] * g);
                next.level[2][j] = WORD(base.level[2][j] * b);
            }
            if (SetDeviceGammaRamp(dc, &next)) savedGamma[dd.DeviceName] = base;
#if !defined(WP_TEST) && !defined(WP_STANDALONE)
            else if (createdBackup) Wh_DeleteValue(key.c_str());
#endif
            DeleteDC(dc);
        }
        dd.cb = sizeof(dd);
    }
    S.nightLight = !savedGamma.empty();
}

void SetKeepAwake(bool on) {
    SetThreadExecutionState(on ? (ES_CONTINUOUS | ES_DISPLAY_REQUIRED | ES_SYSTEM_REQUIRED) : ES_CONTINUOUS);
    S.keepAwake = on;
}

// ============================================================================
// Data refresh
// ============================================================================

void PullShared() {
    uint32_t artVer;
    std::vector<uint8_t> art;
    {
        std::lock_guard<std::mutex> l(g_shared.m);
        S.hasMedia = g_shared.hasMedia;
        S.playing = g_shared.playing;
        S.title = g_shared.title;
        S.artist = g_shared.artist;
        S.album = g_shared.album;
        S.position = g_shared.position;
        S.duration = g_shared.duration;
        S.mediaRead = g_shared.updated;
        S.access = g_shared.access;
        S.notes = g_shared.notes;
        S.quiet = g_shared.quiet;
        S.wifi = g_shared.wifi;
        S.bluetooth = g_shared.bluetooth;
        S.bars = g_shared.bars;
        S.network = g_shared.network;
        S.wlan = g_shared.wlan;
        S.online = g_shared.online;
        S.brightness = g_shared.brightness;
        for (int i=0;i<AiCount;++i) S.usage[i]=g_shared.usage[i];
        artVer = g_shared.artVersion;
        if (artVer != S.artVersion) art = g_shared.art;
    }
    if (artVer != S.artVersion) {
        S.artVersion = artVer;
        S.art = BitmapFromBytes(art, 320);
        S.artSchemeValid = false;
        if (S.art && !art.empty()) {
            // Blend the media panel colors from the cover like ii PlayerControl.
            ComPtr<IWICStream> st;
            ComPtr<IWICBitmapDecoder> dec;
            ComPtr<IWICBitmapFrameDecode> fr;
            ComPtr<IWICBitmapScaler> sc;
            ComPtr<IWICFormatConverter> cv;
            if (SUCCEEDED(G.wic->CreateStream(&st)) && SUCCEEDED(st->InitializeFromMemory(art.data(), (DWORD)art.size())) &&
                SUCCEEDED(G.wic->CreateDecoderFromStream(st.Get(), nullptr, WICDecodeMetadataCacheOnLoad, &dec)) &&
                SUCCEEDED(dec->GetFrame(0, &fr)) && SUCCEEDED(G.wic->CreateBitmapScaler(&sc)) &&
                SUCCEEDED(sc->Initialize(fr.Get(), 24, 24, WICBitmapInterpolationModeFant)) &&
                SUCCEEDED(G.wic->CreateFormatConverter(&cv)) &&
                SUCCEEDED(cv->Initialize(sc.Get(), GUID_WICPixelFormat32bppBGR, WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom))) {
                std::vector<uint8_t> px(24 * 24 * 4);
                if (SUCCEEDED(cv->CopyPixels(nullptr, 24 * 4, (UINT)px.size(), px.data()))) {
                    double best = -1;
                    Col seed = T.primary;
                    for (size_t i = 0; i < px.size(); i += 4) {
                        Col c{px[i + 2] / 255.f, px[i + 1] / 255.f, px[i] / 255.f, 1};
                        Lch l = ToLch(c);
                        double score = l.c * (1 - std::fabs(l.l - 55) / 80);
                        if (score > best) { best = score; seed = c; }
                    }
                    S.artScheme = MakeScheme(seed, L"tonalSpot", T.dark, false);
                    S.artSchemeValid = true;
                }
            }
        }
    }
    DirtyBars();
}

bool IsOurWindow(HWND h) {
    wchar_t cls[64]{};
    GetClassNameW(h, cls, 64);
    return wcscmp(cls, kClass) == 0;
}

bool PollForeground() {
    HWND h = GetForegroundWindow();
    if (!h || IsOurWindow(h)) return false;
    wchar_t cls[64]{};
    GetClassNameW(h, cls, 64);
    std::wstring app, title;
    if (!wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW") || !wcscmp(cls, L"Shell_TrayWnd") || !wcscmp(cls, L"Shell_SecondaryTrayWnd")) {
        h = nullptr;
    } else {
        wchar_t t[512]{};
        InternalGetWindowText(h, t, 512);
        title = t;
        app = AppName(ProcessPath(RealWindow(h)));
        if (title.empty()) title = app;
    }
    bool changed = h != S.activeWnd || app != S.activeApp || title != S.activeTitle;
    S.activeWnd = h;
    S.activeApp = app;
    S.activeTitle = title;
    return changed;
}

// ============================================================================
// Shortcuts (low-level keyboard hook)
// ============================================================================

struct Combo { bool win = false, ctrl = false, alt = false, shift = false; UINT vk = 0; };

Combo ParseCombo(const std::wstring& s) {
    Combo c;
    std::wstring k = Lower(Trim(s));
    if (k.empty()) return c;
    size_t pos = 0;
    while (true) {
        size_t p = k.find(L'+', pos);
        std::wstring part = Trim(k.substr(pos, p == std::wstring::npos ? std::wstring::npos : p - pos));
        if (part == L"win" || part == L"super") c.win = true;
        else if (part == L"ctrl" || part == L"control") c.ctrl = true;
        else if (part == L"alt") c.alt = true;
        else if (part == L"shift") c.shift = true;
        else if (part == L"tab") c.vk = VK_TAB;
        else if (part == L"space") c.vk = VK_SPACE;
        else if (part == L"esc" || part == L"escape") c.vk = VK_ESCAPE;
        else if (part == L"enter") c.vk = VK_RETURN;
        else if (part == L"delete" || part == L"del") c.vk = VK_DELETE;
        else if (part.size() == 1 && iswalnum(part[0])) c.vk = towupper(part[0]);
        else if (part.size() >= 2 && part[0] == L'f' && iswdigit(part[1])) c.vk = VK_F1 + _wtoi(part.c_str() + 1) - 1;
        if (p == std::wstring::npos) break;
        pos = p + 1;
    }
    return c;
}

Combo g_keys[3];  // overview, sidebar, session
bool g_overviewReady = true, g_sidebarReady = true, g_sessionReady = true;
HHOOK g_kbHook, g_mouseHook;
DWORD g_swallowVk = 0, g_winTap = 0;
// The window manager counts Win shortcuts and Win+mouse gestures.
UINT_PTR g_winUseAtDown = 0;

constexpr ULONG_PTR kWinMaskTag = 0x5750544D;
DWORD g_winMaskPending = 0;
bool Down(int vk);
bool MaskWinStart(DWORD vk, bool release, bool tap = false) {
    INPUT keys[3]{};
    for (auto& key : keys) {
        key.type = INPUT_KEYBOARD;
        key.ki.dwExtraInfo = kWinMaskTag;
    }
    keys[0].ki.wVk = keys[1].ki.wVk = tap && !Down(VK_CONTROL) &&
        !Down(VK_SHIFT) && !Down(VK_MENU) ? VK_LCONTROL : 0xE8;
    keys[1].ki.dwFlags = KEYEVENTF_KEYUP;
    keys[2].ki.wVk = (WORD)vk;
    keys[2].ki.dwFlags = KEYEVENTF_EXTENDEDKEY | KEYEVENTF_KEYUP;
    UINT sent = SendInput(release ? 3 : 2, keys, sizeof(INPUT));
    if (sent == 1) SendInput(1, keys + 1, sizeof(INPUT));
    return sent == 3;
}

void CancelWinTap(int) { g_winTap = 0; }
UINT_PTR TilingWinUses() {
    HWND t = FindWindowW(L"PebbleShellTiling", nullptr);
    return t ? (UINT_PTR)GetPropW(t, L"WP.WinUse") : 0;
}

bool Down(int vk) { return (GetAsyncKeyState(vk) & 0x8000) != 0; }

LRESULT CALLBACK KeyboardProc(int code, WPARAM wp, LPARAM lp) {
    if (code == HC_ACTION) {
        auto* k = (KBDLLHOOKSTRUCT*)lp;
        bool down = wp == WM_KEYDOWN || wp == WM_SYSKEYDOWN;
        bool injected = (k->flags & LLKHF_INJECTED) != 0;
        if (injected && k->dwExtraInfo == kWinMaskTag &&
            (k->vkCode == 0xE8 || k->vkCode == VK_LCONTROL)) {
            if (down) g_winMaskPending = 0;
            return CallNextHookEx(nullptr, code, wp, lp);
        }
        // Tiling may consume Win+1 or Win+drag first. Its own mask still cancels the tap.
        if (injected && down && k->vkCode != VK_LWIN && k->vkCode != VK_RWIN) CancelWinTap(2);
        if (!injected) {
            // Ctrl+Esc is the other standard Start gesture. Keep Ctrl+Shift+Esc for Task Manager.
            if (down && k->vkCode == VK_ESCAPE && Down(VK_CONTROL) && !Down(VK_SHIFT) &&
                !Down(VK_MENU) && !Down(VK_LWIN) && !Down(VK_RWIN)) {
                if (g_swallowVk != VK_ESCAPE) PostMessageW(g_msgWnd, WM_SHELL_HOTKEY, 0, 0);
                g_swallowVk = VK_ESCAPE;
                return 1;
            }
            bool winKey = k->vkCode == VK_LWIN || k->vkCode == VK_RWIN;
            if (down && !winKey) CancelWinTap(1);
            if (winKey && down && !Down(k->vkCode)) {
                g_winTap = 0;
                if (g_overviewReady && !Down(VK_CONTROL) && !Down(VK_SHIFT) &&
                    !Down(VK_MENU) && !Down(VK_LWIN) && !Down(VK_RWIN)) {
                    g_winTap = k->vkCode;
                    g_winUseAtDown = TilingWinUses();

                    // Suppress Start before a mouse gesture or another hook can cancel the tap.
                    g_winMaskPending = k->vkCode;
                    MaskWinStart(k->vkCode, false);
                }
            }
            if (!down && winKey) {
                if (g_winTap == k->vkCode && TilingWinUses() != g_winUseAtDown) CancelWinTap(4);
                bool tap = g_winTap == k->vkCode;
                if (tap) g_winTap = 0;
                // Mask every bare release, even when the down-time mask already arrived.
                bool replaced = false;
                if (tap || g_winMaskPending == k->vkCode) {
                    g_winMaskPending = 0;
                    replaced = MaskWinStart(k->vkCode, true, tap);
                }
                if (tap) PostMessageW(g_msgWnd, WM_SHELL_HOTKEY, 0, 0);

                if (replaced) return 1;
            }
        }
        if (!down && g_swallowVk == k->vkCode) {
            g_swallowVk = 0;
            return 1;
        }
        if (down && !injected) {
            bool ready[3] = {g_overviewReady, g_sidebarReady, g_sessionReady};
            for (int i = 0; i < 3; i++) {
                const Combo& c = g_keys[i];
                if (!ready[i] || !c.vk || c.vk != k->vkCode) continue;
                bool win = Down(VK_LWIN) || Down(VK_RWIN);
                if (win != c.win || Down(VK_CONTROL) != c.ctrl || Down(VK_MENU) != c.alt || Down(VK_SHIFT) != c.shift) continue;
                g_swallowVk = k->vkCode;
                if (c.win) {
                    // Keep the Start menu closed when Win is released.
                    INPUT in[2]{};
                    in[0].type = in[1].type = INPUT_KEYBOARD;
                    in[0].ki.wVk = in[1].ki.wVk = 0xE8;
                    in[1].ki.dwFlags = KEYEVENTF_KEYUP;
                    SendInput(2, in, sizeof(INPUT));
                }
                PostMessageW(g_msgWnd, WM_SHELL_HOTKEY, i, 0);
                return 1;
            }
        }
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

constexpr UINT WM_SHELL_CLICK = WM_APP + 304;

LRESULT CALLBACK MouseProc(int code, WPARAM wp, LPARAM lp) {
    if (code == HC_ACTION && (wp == WM_LBUTTONDOWN || wp == WM_RBUTTONDOWN ||
        wp == WM_MBUTTONDOWN || wp == WM_XBUTTONDOWN || wp == WM_MOUSEWHEEL)) CancelWinTap(3);
    if (code == HC_ACTION && (wp == WM_LBUTTONDOWN || wp == WM_RBUTTONDOWN)) {
        auto* m = (MSLLHOOKSTRUCT*)lp;
        PostMessageW(g_msgWnd, WM_SHELL_CLICK, 0, MAKELPARAM((short)m->pt.x, (short)m->pt.y));
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

// The keyboard and mouse hooks get their own thread: the UI thread draws, and a hook that answers late is skipped by
// Windows for that input (the Win tap logic then misses the keys and clicks that cancel it).
[[clang::no_destroy]] std::thread g_hookThread;
DWORD g_hookThreadId = 0;
void StartHookThread(HINSTANCE inst) {
    HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_hookThread = std::thread([inst, ready] {
        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);
        g_hookThreadId = GetCurrentThreadId();
        MSG m;
        PeekMessageW(&m, nullptr, 0, 0, PM_NOREMOVE);
        g_kbHook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProc, inst, 0);
        g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, MouseProc, inst, 0);
        SetEvent(ready);
        while (GetMessageW(&m, nullptr, 0, 0) > 0) DispatchMessageW(&m);
        if (g_kbHook) UnhookWindowsHookEx(g_kbHook);
        if (g_mouseHook) UnhookWindowsHookEx(g_mouseHook);
        g_kbHook = g_mouseHook = nullptr;
    });
    WaitForSingleObject(ready, 2000);
    CloseHandle(ready);
}
void StopHookThread() {
    if (!g_hookThread.joinable()) return;
    PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
    g_hookThread.join();
}

void HandleOutsideClick(POINT pt) {
    HWND h = WindowFromPoint(pt);
    HWND root = h ? GetAncestor(h, GA_ROOT) : nullptr;
    if (root && IsOurWindow(root)) return;
    if (S.sidebarOpen) CloseSidebar();
    if (S.sessionOpen) CloseSession();
    if (S.overviewOpen) CloseOverview();
    if (S.popPinned) {
        if (S.popKind==PopKind::TaskMenu) DirtyBars();
        S.popPinned = false;
        S.popClosing = true;
        if (g_popup) g_popup->dirty = true;
    }
}

// ============================================================================
// Window procedures
// ============================================================================

LRESULT CALLBACK SurfaceProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    auto* s = (Surface*)GetWindowLongPtrW(h, GWLP_USERDATA);
    if (!s) return DefWindowProcW(h, msg, wp, lp);
    float sc = s->dpi / 96.f;
    switch (msg) {
        case WM_MOUSEMOVE: {
            s->in.x = GET_X_LPARAM(lp) / sc;
            s->in.y = GET_Y_LPARAM(lp) / sc;
            if (!s->in.inside) {
                TRACKMOUSEEVENT t{sizeof(t), TME_LEAVE, h, 0};
                TrackMouseEvent(&t);
            }
            s->in.inside = true;
            s->dirty = true;
            return 0;
        }
        case WM_MOUSELEAVE:
            s->in.inside = false;
            if (GetCapture() != h) s->in.down = false;
            s->dirty = true;
            return 0;
        case WM_LBUTTONDOWN:
            s->movingIcon.clear();
            s->in.down = true;
            s->in.x = GET_X_LPARAM(lp) / sc;
            s->in.y = GET_Y_LPARAM(lp) / sc;
            s->in.px = s->in.x;
            s->in.py = s->in.y;
            SetCapture(h);  // keep slider drags alive outside the window
            s->dirty = true;
            return 0;
            // A completed drag keeps its original icon through mouse capture.
        case WM_LBUTTONUP:
            ReleaseCapture();
            if (s->in.down) {
                s->in.click = true;
                s->in.cx = GET_X_LPARAM(lp) / sc;
                s->in.cy = GET_Y_LPARAM(lp) / sc;
            }
            s->in.down = false;
            s->dirty = true;
            return 0;
        case WM_RBUTTONUP:
            s->in.rclick = true;
            s->in.cx = GET_X_LPARAM(lp) / sc;
            s->in.cy = GET_Y_LPARAM(lp) / sc;
            s->dirty = true;
            return 0;
        case WM_MBUTTONUP:
            s->in.mclick = true;
            s->in.cx = GET_X_LPARAM(lp) / sc;
            s->in.cy = GET_Y_LPARAM(lp) / sc;
            s->dirty = true;
            return 0;
        case WM_MOUSEWHEEL: {
            POINT pt{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            ScreenToClient(h, &pt);
            s->in.x = pt.x / sc;
            s->in.y = pt.y / sc;
            s->in.inside = true;
            s->in.wheel += GET_WHEEL_DELTA_WPARAM(wp) / 120.f;
            s->dirty = true;
            return 0;
        }
        case WM_SETCURSOR:
            if (LOWORD(lp) == HTCLIENT) {
                SetCursor(LoadCursorW(nullptr, s->kind == Kind::Picker ? IDC_CROSS : s->hand ? IDC_HAND : IDC_ARROW));
                return TRUE;
            }
            break;
        case WM_MOUSEACTIVATE:
            // the calculator takes the focus on a click, so its keys can be typed
            if (s->kind == Kind::Popup && S.popKind == PopKind::Calculator) return MA_ACTIVATE;
            if (s->kind == Kind::Bar || s->kind == Kind::Popup || s->kind == Kind::Corner || s->kind == Kind::Osd) return MA_NOACTIVATE;
            break;
        case WM_CHAR:
            if (wp >= 32 || wp == 8 || wp == 13 || wp == 27) s->in.chars += (wchar_t)wp;
            s->dirty = true;
            return 0;
        case WM_KEYDOWN:
            s->in.keys.push_back((UINT)wp);
            s->dirty = true;
            return 0;
        case WM_ACTIVATE:
            if (LOWORD(wp) == WA_INACTIVE) PostMessageW(g_msgWnd, WM_APP + 305, (WPARAM)s->kind, 0);
            break;
        case WM_NCHITTEST:
            if (s->kind == Kind::Settings) {
                // The title strip moves the settings window (close button excluded).
                POINT pt{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
                ScreenToClient(h, &pt);
                if (pt.y / sc < 56 && pt.x / sc < s->W() - 64) return HTCAPTION;
            }
            return HTCLIENT;
        case WM_ERASEBKGND:
            return 1;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

void OnDeactivated(Kind k);
void LoadTodos();

constexpr UINT_PTR TIMER_FAST = 1, TIMER_SLOW = 2, TIMER_REBUILD = 3;

void OnPanelReplyResult(LPARAM result);
void OnAppMenu(WPARAM wp, LPARAM lp);
void OnAudioSwitch(WPARAM what, LPARAM step);
void SyncClipListener(bool enable);
void ReadClipboard();
void OnClipTimer(UINT_PTR id);

void PlaceSidebar();
LRESULT CALLBACK MsgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_REDIRECT_START:
            RedirectStart((HWND)wp);
            return 0;
        case WM_CAPTURE_OVERLAY: {
            HWND overlay = (HWND)wp;
            if (lp && CaptureOverlay(overlay)) captureOverlays.insert(overlay);
            else captureOverlays.erase(overlay);
            PlaceSurfaces();
            DirtyBars();
            return 0;
        }
        case WM_PEBBLE_REFRESH:
            SetTimer(h, TIMER_FAST, 25, nullptr);
            return 0;
        case WM_TIMER:
            if (wp == TIMER_FAST) {
                KillTimer(h, TIMER_FAST);
                unsigned pending = refreshFlags.exchange(0);
                if (pending & DevicesChanged) OpenAudio();
                bool changed = false;
                if (pending & WindowsChanged) {
                    changed = PollTiling();
                    changed |= PollForeground();
                    changed |= PollMiniTasks();
                }
                bool oldMic=g_audio.micMuted;
                bool vol = (pending & (DevicesChanged | SoundChanged)) && PollAudio();
                if (vol) {

                    static bool first = true;
                    if (!first) ShowOsd(0);
                    first = false;
                }
                if (changed || vol || oldMic!=g_audio.micMuted) {
                    PlaceSurfaces();
                    DirtyBars();
                }
            } else if (wp == TIMER_SLOW) {
                static unsigned heartbeat = 0;
                if (std::erase_if(captureOverlays, [](HWND w){ return !CaptureOverlay(w); }))
                    PlaceSurfaces();
                if (++heartbeat % 2 == 0) RequestRefresh(WindowsChanged | SoundChanged);
                OnAudioSwitch(3, 0);  // the open device list follows changes made in Windows
                PollStats();
                if (g_trayOpen || !trayPins.empty()) PollTray();
                static int checkApps=0;
                if (++checkApps>=300) {checkApps=0; DetectAiApps();}
                if (S.popKind==PopKind::AiUsagePanel && g_popup) g_popup->dirty=true;
                SYSTEMTIME t;
                GetLocalTime(&t);
                S.now = t;
                DirtyBars();
            } else if (wp == 40 || wp == 41) {  // clipboard history: read again, paste (TIMER_CLIP_*)
                OnClipTimer(wp);
            } else if (wp == TIMER_REBUILD) {
                KillTimer(h, TIMER_REBUILD);
                DetectAiApps();
                BuildSurfaces();
                RequestRefresh(WindowsChanged);
                PlaceSurfaces();
                if (S.sidebarOpen) PlaceSidebar();
                DirtyAll();
            }
            return 0;

        case WM_APP+319:  // the cards part sent (or couldn't send) a reply: 1 accepted, 2 unknown, other failed
            OnPanelReplyResult(lp);
            return 0;
        case WM_SHELL_DATA:
            PullShared();
            return 0;
        case WM_SHELL_RELOAD:
            LoadConfig();
            SyncClipListener(C.showClipboard);
            PublishDnd();
            g_darkNow = C.theme != L"light";
            Wh_SetStringValue(L"darkMode", L"");
            g_keys[0] = ParseCombo(C.overviewKey);
            g_keys[1] = ParseCombo(C.sidebarKey);
            g_keys[2] = ParseCombo(C.sessionKey);
            RefreshTheme();
            SetTimer(h, TIMER_REBUILD, 10, nullptr);
            if (S.nightLight) ApplyNightLight(true);
            return 0;
        case WM_SHELL_HOTKEY:
            if (wp == 0) ToggleOverview(MonUnderCursor());
            if (wp == 1) ToggleSidebar(MonUnderCursor());
            if (wp == 2) OpenSession();
            return 0;
        case WM_CLIPBOARDUPDATE:
            ReadClipboard();
            return 0;
        case WM_MINI_ACTION:
            RunMiniAction();
            return 0;
        case WM_APP+336:
            LaunchTerminal();
            return 0;
        case WM_SAVE_BAR_ORDER:
            if (!Wh_SetStringValue(L"barOrderV1",EncodeOrder(barOrder).c_str()))
                ShowMessage(L"Could not save bar layout",{});
            return 0;
        case WM_APP + 333:  // WM_AUDIO_SWITCH: a device switch or list asked for by drawing code
            OnAudioSwitch(wp, lp);
            return 0;
        case WM_APP + 332:  // WM_APP_MENU: an app's right-click menu in the search results
            OnAppMenu(wp, lp);
            return 0;

        case WM_SHELL_CLICK:
            HandleOutsideClick({(short)LOWORD(lp), (short)HIWORD(lp)});
            return 0;
        case WM_APP + 305:
            OnDeactivated((Kind)wp);
            return 0;
        case WM_SETTINGCHANGE:
            if ((lp && !wcscmp((LPCWSTR)lp, L"ImmersiveColorSet")) || wp == SPI_SETDESKWALLPAPER) RefreshTheme();
            return 0;
        case WM_DISPLAYCHANGE:
        case WM_DPICHANGED:
            SetTimer(h, TIMER_REBUILD, 300, nullptr);
            return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

extern Surface* g_overview;
void RedirectStart(HWND h) {
    if (h != GetForegroundWindow() || !IsStartHost(h)) return;
    // Dismiss only the native Start host. Never send Escape to the user's application.
    PostMessageW(h, WM_CANCELMODE, 0, 0);
    PostMessageW(h, WM_KEYDOWN, VK_ESCAPE, 1);
    PostMessageW(h, WM_KEYUP, VK_ESCAPE, 0xC0000001);
    if (!S.overviewOpen) ToggleOverview(MonUnderCursor());
    if (g_overview && S.overviewOpen) ForceForeground(g_overview->hwnd);
}

// ============================================================================
// Rendering
// ============================================================================

void DrawSurface(Surface& s);

bool RenderSurface(Surface& s) {
    if (!s.target) return false;
    g_cur = &s;
    s.hand = false;
    bool before = g_frameWanted;
    g_frameWanted = false;
    G.dc->SetTarget(s.target.Get());
    G.dc->SetDpi(s.dpi, s.dpi);
    G.dc->BeginDraw();
    G.dc->SetTransform(D2D1::Matrix3x2F::Identity());
    G.dc->Clear({0, 0, 0, 0});
    DrawSurface(s);
    HRESULT hr = G.dc->EndDraw();
    G.dc->SetTarget(nullptr);
    bool anim = g_frameWanted;
    g_frameWanted = before || anim;
    // Input events are consumed by this frame.
    s.in.click = s.in.rclick = s.in.mclick = false;
    s.in.wheel = 0;
    s.in.chars.clear();
    s.in.keys.clear();
    s.dirty = anim;
#ifndef WP_TEST
    if (s.chain) s.chain->Present(0, 0);
#endif
    g_cur = nullptr;
    return SUCCEEDED(hr);
}

int FrameHz() {
    if (C.frameRate > 0) return C.frameRate;
    int hz = 60;
    for (auto& m : g_mons) hz = std::max(hz, m.hz);
    return hz;
}

}  // namespace

namespace {

// ============================================================================
// On-screen display (ii OnScreenDisplay: volume / brightness pill)
// ============================================================================

Surface* g_osd;
int g_osdKind = 0;  // 0 volume, 1 brightness, 2 message
double g_osdUntil = 0;
std::wstring g_osdText;
Col g_osdSwatch{0, 0, 0, 0};

void PlaceOsd() {
    if (!g_osd) g_osd = CreateSurface(Kind::Osd, 0, true, false);
    int mon = MonUnderCursor();
    if (mon >= (int)g_mons.size()) return;
    auto& m = g_mons[mon];
    float dpi=m.dpi*PanelScale(), sc=dpi/96.f;
    float w=g_osdKind==2?std::max(200.f,TextW(g_osdText,15)+90):200.f;
    LONG width=LONG(std::lround(w*sc));
    LONG x=m.rc.left+(m.rc.right-m.rc.left-width)/2, y=m.rc.top+BarPixels(m.dpi);
    RECT r{x,y,x+width,y+LONG(std::lround(70*sc))};
    g_osd->mon = mon;
    if (!g_osd->shown) SnapAnim(Key("osd"), 0);
    if (!g_osd->shown || !EqualRect(&g_osd->rc,&r) || g_osd->dpi!=dpi) Place(*g_osd,r,dpi);
    g_osd->dirty = true;
}

void ShowOsd(int kind) {
    g_osdKind = kind;
    g_osdUntil = NowMs() + 1100;
    PlaceOsd();
}

void ShowMessage(const std::wstring& text, Col swatch = {0, 0, 0, 0}) {
    g_osdText = text;
    g_osdSwatch = swatch;
    g_osdKind = 2;
    g_osdUntil = NowMs() + 1800;
    PlaceOsd();
}

void DrawOsd(Surface& s) {
    bool live = NowMs() < g_osdUntil;
    float t = Animate(Key("osd"), live ? 1.f : 0.f, live ? 250.f : 180.f, live ? kEmphDecel : kEmphAccel);
    if (live) g_frameWanted = true;
    if (!live && t <= 0.01f) {
        Hide(&s);
        return;
    }
    const float m = 10;
    D2D1_RECT_F box = R(m, m, s.W() - 2 * m, s.H() - 2 * m);
    ComPtr<ID2D1Layer> layer;
    G.dc->CreateLayer(&layer);
    G.dc->SetTransform(D2D1::Matrix3x2F::Translation(0, (1 - t) * -10));
    G.dc->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE, D2D1::IdentityMatrix(), t), layer.Get());
    float rad = (box.bottom - box.top) / 2;
    Fill(box, rad, T.layer0);
    Stroke(box, rad, T.layer0Border);
    float cy = (box.top + box.bottom) / 2;
    if (g_osdKind == 2) {
        float x = box.left + 16;
        if (g_osdSwatch.a > 0) {
            Circle(x + 12, cy, 12, g_osdSwatch);
            x += 32;
        } else {
            Icon(ic::check_circle, x + 12, cy, 22, T.primary);
            x += 32;
        }
        Text(g_osdText, R(x, box.top, box.right - x - 16, box.bottom - box.top), 15, T.onLayer0);
    } else {
        float v = g_osdKind == 0 ? (g_audio.muted ? 0 : g_audio.volume) : std::max(0, S.brightness) / 100.f;
        const wchar_t* icon = g_osdKind == 0 ? VolumeIcon() : ic::brightness_6;
        Icon(icon, box.left + 26, cy, 22, T.onLayer0);
        float x = box.left + 46, w = box.right - 18 - x;
        Text(g_osdKind == 0 ? L"Volume" : L"Brightness", R(x, cy - 16, w, 20), 13, T.onLayer0);
        Text(Fmt(L"%d", (int)std::lround(v * 100)), R(x, cy - 16, w, 20), 13, T.onLayer0, 600, 2);
        float pv = Animate(Key("osd-v"), v, 200, kEmphDecel);
        float by = cy + 9;
        Fill(R(x, by - 2, w, 4), 2, T.secondaryContainer);
        Fill(R(x, by - 2, std::max(4.f, w * pv), 4), 2, T.primary);
    }
    G.dc->PopLayer();
    G.dc->SetTransform(D2D1::Matrix3x2F::Identity());
}

// ============================================================================
// Color picker (ii hyprpicker button)
// ============================================================================

Surface* g_picker;

void StartColorPicker() {
    if (!g_picker) {
        g_picker = CreateSurface(Kind::Picker, 0, false, true);
#ifndef WP_TEST
        if (g_picker) SetWindowDisplayAffinity(g_picker->hwnd, WDA_EXCLUDEFROMCAPTURE);
#endif
    }
    if (!g_picker) return;
    int mon = MonUnderCursor();
    g_picker->mon = mon;
    Place(*g_picker, g_mons[mon].rc, g_mons[mon].dpi, true);
}

Col ScreenPixel(POINT pt) {
    HDC dc = GetDC(nullptr);
    COLORREF c = GetPixel(dc, pt.x, pt.y);
    ReleaseDC(nullptr, dc);
    return {GetRValue(c) / 255.f, GetGValue(c) / 255.f, GetBValue(c) / 255.f, 1};
}

std::wstring HexOf(Col c) {
    return Fmt(L"#%02X%02X%02X", (int)std::lround(c.r * 255), (int)std::lround(c.g * 255), (int)std::lround(c.b * 255));
}

void CopyText(const std::wstring& s) {
    if (!OpenClipboard(g_msgWnd)) return;
    EmptyClipboard();
    HGLOBAL g = GlobalAlloc(GMEM_MOVEABLE, (s.size() + 1) * sizeof(wchar_t));
    if (g) {
        memcpy(GlobalLock(g), s.c_str(), (s.size() + 1) * sizeof(wchar_t));
        GlobalUnlock(g);
        SetClipboardData(CF_UNICODETEXT, g);
    }
    CloseClipboard();
}

// ---------------------------------------------------------------- text fields
// One editor for every field (search, settings, shortcuts, to-do, reply): caret, selection, words, clipboard.
// The state is kept per edited string (its address), so a field only passes the string it edits.
struct EditState {
    size_t caret = 0, anchor = 0;
    float scroll = 0;
    bool pressed = false;
    double lastPress = 0, changed = 0;
    size_t lastPressAt = 0;
};
std::map<const void*, EditState> g_edits;
EditState& EditOf(const std::wstring& t) {
    auto& e = g_edits[&t];
    e.caret = std::min(e.caret, t.size());
    e.anchor = std::min(e.anchor, t.size());
    return e;
}
// Puts the caret at the end (a field that starts editing).
void EditToEnd(const std::wstring& t) {
    auto& e = EditOf(t);
    e.caret = e.anchor = t.size();
    e.scroll = 1e9f;
}

std::wstring ClipboardText() {
    std::wstring s;
    if (!OpenClipboard(g_msgWnd)) return s;
    if (HANDLE data = GetClipboardData(CF_UNICODETEXT)) {
        if (auto* p = (const wchar_t*)GlobalLock(data)) {
            s.assign(p, wcsnlen(p, std::min<size_t>(65536, GlobalSize(data) / sizeof(wchar_t))));
            GlobalUnlock(data);
        }
    }
    CloseClipboard();
    return s;
}

bool IsWordChar(wchar_t c) { return iswalnum(c) || c == L'_'; }
size_t WordLeft(const std::wstring& t, size_t i) {
    while (i > 0 && !IsWordChar(t[i - 1])) i--;
    while (i > 0 && IsWordChar(t[i - 1])) i--;
    return i;
}
size_t WordRight(const std::wstring& t, size_t i) {
    while (i < t.size() && !IsWordChar(t[i])) i++;
    while (i < t.size() && IsWordChar(t[i])) i++;
    return i;
}

// Applies this frame's typing and editing keys to `text`. Returns 13 for Enter, 27 for Esc, otherwise 0.
// Editing keys are taken out of in.keys; others (arrows up/down, Enter, Esc) stay for the field's own use.
int EditInput(std::wstring& text, Input& in, bool multiline = false) {
    auto& e = EditOf(text);
    bool ctrl = GetKeyState(VK_CONTROL) < 0, shift = GetKeyState(VK_SHIFT) < 0;
    auto lo = [&] { return std::min(e.caret, e.anchor); };
    auto hi = [&] { return std::max(e.caret, e.anchor); };
    auto eraseSel = [&] {
        if (e.caret == e.anchor) return false;
        size_t a = lo();
        text.erase(a, hi() - a);
        e.caret = e.anchor = a;
        return true;
    };
    auto insert = [&](std::wstring s) {
        if (!multiline)
            for (auto& c : s) if (c == L'\r' || c == L'\n' || c == L'\t') c = L' ';
        eraseSel();
        text.insert(e.caret, s);
        e.caret += s.size();
        e.anchor = e.caret;
    };
    auto moveTo = [&](size_t i) {
        e.caret = std::min(i, text.size());
        if (!shift) e.anchor = e.caret;
    };
    std::wstring before = text;
    size_t caretBefore = e.caret, anchorBefore = e.anchor;
    std::vector<UINT> rest;
    for (UINT k : in.keys) {
        bool used = true;
        switch (k) {
            case VK_LEFT:
                if (e.caret != e.anchor && !shift) moveTo(lo());
                else moveTo(ctrl ? WordLeft(text, e.caret) : e.caret ? e.caret - 1 : 0);
                break;
            case VK_RIGHT:
                if (e.caret != e.anchor && !shift) moveTo(hi());
                else moveTo(ctrl ? WordRight(text, e.caret) : e.caret + 1);
                break;
            case VK_HOME: moveTo(0); break;
            case VK_END: moveTo(text.size()); break;
            case VK_DELETE:
                if (!eraseSel() && e.caret < text.size()) {
                    size_t b = ctrl ? WordRight(text, e.caret) : e.caret + 1;
                    text.erase(e.caret, b - e.caret);
                }
                break;
            case 'A':
                if (ctrl) { e.anchor = 0; e.caret = text.size(); } else used = false;
                break;
            case 'C':
                if (ctrl) { if (e.caret != e.anchor) CopyText(text.substr(lo(), hi() - lo())); } else used = false;
                break;
            case 'X':
                if (ctrl) { if (e.caret != e.anchor) { CopyText(text.substr(lo(), hi() - lo())); eraseSel(); } } else used = false;
                break;
            case 'V':
                if (ctrl) insert(ClipboardText()); else used = false;
                break;
            default: used = false;
        }
        if (!used) rest.push_back(k);
    }
    in.keys = rest;
    int result = 0;
    for (wchar_t c : in.chars) {
        if (c == 8 || c == 127) {  // Backspace; Ctrl+Backspace arrives as 127 and takes a word
            if (!eraseSel() && e.caret > 0) {
                size_t a = (c == 127 || ctrl) ? WordLeft(text, e.caret) : e.caret - 1;
                text.erase(a, e.caret - a);
                e.caret = e.anchor = a;
            }
        } else if (c == 13) {
            if (multiline && shift) insert(L"\n");
            else { result = 13; break; }
        } else if (c == 27) { result = 27; break; }
        else if (c >= 32) insert(std::wstring(1, c));
    }
    in.chars.clear();
    if (text != before || e.caret != caretBefore || e.anchor != anchorBefore) e.changed = NowMs();
    return result;
}

// Draws one line of `text` in `box` (vertically centered) with its selection and blinking caret, scrolled so the caret
// stays in view. With focus a press places the caret, a drag selects, a double click selects a word, Shift+click extends.
void EditDraw(std::wstring& text, D2D1_RECT_F box, float size, Col color, bool focus,
              const std::wstring& placeholder = L"", Col placeholderColor = {0, 0, 0, 0}, int weight = 450) {
    auto& e = EditOf(text);
    float w = box.right - box.left, h = box.bottom - box.top;
    auto l = Layout(text, size, weight, 100000, h);
    auto xAt = [&](size_t i) {
        float x = 0, y = 0;
        DWRITE_HIT_TEST_METRICS m{};
        if (l) l->HitTestTextPosition((UINT32)i, FALSE, &x, &y, &m);
        return x;
    };
    auto indexAt = [&](float x) {
        if (!l) return (size_t)0;
        BOOL trailing = FALSE, inside = FALSE;
        DWRITE_HIT_TEST_METRICS m{};
        l->HitTestPoint(x, h / 2, &trailing, &inside, &m);
        return std::min(text.size(), (size_t)m.textPosition + (trailing ? m.length : 0));
    };
    if (focus && g_cur) {
        auto& in = g_cur->in;
        float z = g_cur->zoom;
        bool pressHere = In(box, in.px / z, in.py / z);
        if (in.down && pressHere) {
            size_t at = indexAt(in.x / z - box.left + e.scroll);
            if (!e.pressed) {
                e.pressed = true;
                double now = NowMs();
                if (now - e.lastPress < 400 && at == e.lastPressAt) {  // double click: the word under the pointer
                    size_t a = at, b = at;
                    while (a > 0 && IsWordChar(text[a - 1])) a--;
                    while (b < text.size() && IsWordChar(text[b])) b++;
                    e.anchor = a;
                    e.caret = b;
                } else {
                    e.caret = at;
                    if (GetKeyState(VK_SHIFT) >= 0) e.anchor = at;
                }
                e.lastPress = now;
                e.lastPressAt = at;
            } else if (std::abs(in.x - in.px) > 3) e.caret = at;  // dragging selects
            e.changed = NowMs();
            g_frameWanted = true;
        }
        if (!in.down) e.pressed = false;
    }
    float cx = xAt(e.caret), total = xAt(text.size());
    if (cx - e.scroll > w - 2) e.scroll = cx - w + 2;
    if (cx - e.scroll < 0) e.scroll = cx;
    e.scroll = std::clamp(e.scroll, 0.f, std::max(0.f, total - w + 2));
    G.dc->PushAxisAlignedClip(box, D2D1_ANTIALIAS_MODE_ALIASED);
    if (focus && e.caret != e.anchor && l) {
        size_t a = std::min(e.caret, e.anchor), b = std::max(e.caret, e.anchor);
        UINT32 n = 0;
        l->HitTestTextRange((UINT32)a, (UINT32)(b - a), 0, 0, nullptr, 0, &n);
        std::vector<DWRITE_HIT_TEST_METRICS> ms(n);
        if (n && SUCCEEDED(l->HitTestTextRange((UINT32)a, (UINT32)(b - a), 0, 0, ms.data(), n, &n)))
            for (auto& m : ms)
                Fill(R(box.left - e.scroll + m.left, box.top + m.top, m.width, m.height), 3, T.primary.alpha(.32f));
    }
    if (text.empty()) {
        if (!placeholder.empty()) Text(placeholder, box, size, placeholderColor, weight);
    } else if (l) {
        G.brush->SetColor(color.d2d());
        G.dc->DrawTextLayout({box.left - e.scroll, box.top}, l.Get(), G.brush.Get());
    }
    if (focus) {
        // solid while typing, then blinking
        if (NowMs() - e.changed < 500 || fmod(NowMs(), 1000) < 600) {
            float x = box.left - e.scroll + cx;
            Line(x + 1, box.top + h / 2 - size * .62f, x + 1, box.top + h / 2 + size * .62f, T.primary, 1.5f);
        }
        g_frameWanted = true;
    }
    G.dc->PopAxisAlignedClip();
}

// The same pointer handling and selection for a field that lays out its own (wrapping) text.
void EditPointer(const std::wstring& text, IDWriteTextLayout* l, D2D1_POINT_2F origin, D2D1_RECT_F box) {
    if (!g_cur) return;
    auto& e = EditOf(text);
    auto& in = g_cur->in;
    float z = g_cur->zoom;
    if (!in.down) { e.pressed = false; return; }
    if (!In(box, in.px / z, in.py / z)) return;
    size_t at = text.size();
    if (l) {
        BOOL trailing = FALSE, inside = FALSE;
        DWRITE_HIT_TEST_METRICS m{};
        l->HitTestPoint(in.x / z - origin.x, in.y / z - origin.y, &trailing, &inside, &m);
        at = std::min(text.size(), (size_t)m.textPosition + (trailing ? m.length : 0));
    }
    if (!e.pressed) {
        e.pressed = true;
        double now = NowMs();
        if (now - e.lastPress < 400 && at == e.lastPressAt) {
            size_t a = at, b = at;
            while (a > 0 && IsWordChar(text[a - 1])) a--;
            while (b < text.size() && IsWordChar(text[b])) b++;
            e.anchor = a;
            e.caret = b;
        } else {
            e.caret = at;
            if (GetKeyState(VK_SHIFT) >= 0) e.anchor = at;
        }
        e.lastPress = now;
        e.lastPressAt = at;
    } else if (std::abs(in.x - in.px) + std::abs(in.y - in.py) > 3) e.caret = at;
    e.changed = NowMs();
    g_frameWanted = true;
}
void EditSelection(const std::wstring& text, IDWriteTextLayout* l, D2D1_POINT_2F origin) {
    auto& e = EditOf(text);
    if (!l || e.caret == e.anchor) return;
    size_t a = std::min(e.caret, e.anchor), b = std::max(e.caret, e.anchor);
    UINT32 n = 0;
    l->HitTestTextRange((UINT32)a, (UINT32)(b - a), 0, 0, nullptr, 0, &n);
    std::vector<DWRITE_HIT_TEST_METRICS> ms(n);
    if (n && SUCCEEDED(l->HitTestTextRange((UINT32)a, (UINT32)(b - a), 0, 0, ms.data(), n, &n)))
        for (auto& m : ms) Fill(R(origin.x + m.left, origin.y + m.top, std::max(m.width, 4.f), m.height), 3, T.primary.alpha(.32f));
}

void DrawPicker(Surface& s) {
    // Nearly invisible: the window only catches the click; it is excluded from capture.
    Fill(R(0, 0, s.W(), s.H()), 0, {0, 0, 0, 0.004f});
    POINT pt;
    GetCursorPos(&pt);
    Col c = ScreenPixel(pt);
    float x = s.in.x, y = s.in.y;
    if (x >= 0) {
        D2D1_RECT_F bubble = R(x + 22, y + 22, 150, 44);
        if (bubble.right > s.W()) bubble = R(x - 172, y + 22, 150, 44);
        Fill(bubble, 22, T.layer0);
        Stroke(bubble, 22, T.layer0Border);
        Circle(bubble.left + 22, bubble.top + 22, 14, c);
        Text(HexOf(c), R(bubble.left + 44, bubble.top, 100, 44), 15, T.onLayer0, 500);
        g_frameWanted = true;
    }
    g_cur->hand = false;
    bool cancel = s.in.rclick;
    for (UINT k : s.in.keys) if (k == VK_ESCAPE) cancel = true;
    if (s.in.click) {
        s.in.click = false;
        std::wstring hex = HexOf(c);
        CopyText(hex);
        Hide(&s);
        ShowMessage(L"Copied " + hex, c);
        return;
    }
    if (cancel) Hide(&s);
}

}  // namespace

namespace {

// ============================================================================
// Right sidebar: illogical impulse notification / control center
// ============================================================================

Surface* g_sidebar;
void OpenSettings();

struct SidebarState {
    int tab = 0;  // 0 calendar, 1 to do, 2 timer
    bool collapsed = false;
    float scroll = 0;
    std::map<std::wstring, bool> expanded;  // per notification group
    uint32_t replyId = 0;                   // notification whose reply field is open
    std::wstring replyText;
    std::map<uint32_t, int> replyStatus;    // 1 sending, 2 sent, 3 failed, 4 unknown
    uint32_t replyPending = 0;              // the reply the cards part is sending
    std::vector<uint32_t> replyIds;         // that sender's notifications: dismissed once the reply went
    int drag = -1;                          // slider being dragged
    std::wstring input;
    bool inputFocus = false;
    int monthOffset = 0;
    bool todoDone = false;
    float taskScroll[2]{};
    std::vector<Note> clearing;
    bool devicesOpen = false;          // the volume slider's list of output devices
    std::vector<AudioDevice> devices;
    struct Fling { float from = 0; double start = 0; bool out = false; std::vector<uint32_t> ids; };
    std::map<uint32_t, Fling> flings;  // released swipes, by their first notification
    std::set<uint32_t> gone;           // thrown away: hidden until Windows drops them
    std::wstring listSig;              // the groups shown, to notice one coming or going
    double glideUntil = 0;
    double clearStart = 0;
    // timer
    int timerTab = 0;  // 0 pomodoro, 1 stopwatch
    bool pomoRunning = false, pomoBreak = false;
    double pomoStart = 0, pomoAcc = 0;
    bool swRunning = false;
    double swStart = 0, swAcc = 0;
    double closingSince = 0;
} SB;

struct Todo {
    std::wstring text;
    bool done = false, expanded = false;
    static inline int nextId = 0;
    int id = ++nextId;
};
std::vector<Todo> g_todos;
constexpr size_t kTaskLimit = 8192;
constexpr size_t kTaskCount = 4096;
std::vector<std::wstring> savedTasks;
void LoadTodos() {
    g_todos.clear();
    savedTasks.clear();
    std::vector<wchar_t> buf(65536);
    wchar_t count[24]{};
    if (Wh_GetStringValue(L"taskCount", count, ARRAYSIZE(count))) {
        int n = std::clamp(_wtoi(count), 0, (int)kTaskCount);
        for (int i = 0; i < n; ++i) {
            if (!Wh_GetStringValue(Fmt(L"task%d", i).c_str(), buf.data(), buf.size())) continue;
            std::wstring value(buf.data());
            if (value.size() < 2) continue;
            savedTasks.push_back(value);
            g_todos.push_back({value.substr(2), value[0] == L'1'});
        }
        return;
    }
    // Import the original newline-separated list on first edit.
    if (!Wh_GetStringValue(L"todos", buf.data(), buf.size())) return;
    std::wstring all = buf.data();
    size_t pos = 0;
    while (pos < all.size()) {
        size_t e = all.find(L'\n', pos);
        if (e == std::wstring::npos) e = all.size();
        std::wstring line = all.substr(pos, e - pos);
        if (line.size() >= 2) g_todos.push_back({line.substr(2), line[0] == L'1'});
        pos = e + 1;
    }
}

void SaveTodos() {
    std::vector<std::wstring> next;
    for (auto& t : g_todos) {
        auto line = (t.done ? L"1|" : L"0|") + t.text;
        for (auto& ch : line) if (ch == L'\r' || ch == L'\n') ch = L' ';
        size_t i = next.size();
        if (i >= savedTasks.size() || savedTasks[i] != line) {
            if (!Wh_SetStringValue(Fmt(L"task%d", (int)i).c_str(), line.c_str())) {
                ShowMessage(L"Could not save task");
                savedTasks.clear();
                return;
            }
        }
        next.push_back(std::move(line));
    }
    if (!Wh_SetStringValue(L"taskCount", std::to_wstring(next.size()).c_str())) {
        ShowMessage(L"Could not save task list");
        savedTasks.clear();
        return;
    }
    for (size_t i = next.size(); i < savedTasks.size(); ++i)
        Wh_SetStringValue(Fmt(L"task%d", (int)i).c_str(), L"");
    savedTasks = std::move(next);
}

int RemainingTasks() {
    int n = 0;
    for (auto& t : g_todos) n += !t.done;
    return n;
}

void PlaceSidebar() {
    if (!g_sidebar || S.sidebarMon < 0 || S.sidebarMon >= (int)g_mons.size()) return;
    auto& m = g_mons[S.sidebarMon];
    float dpi=m.dpi*PanelScale();
    LONG top=m.rc.top+BarPixels(m.dpi);
    LONG width=LONG(std::ceil((C.sidebarWidth+16)*dpi/96.f));
    LONG height=LONG(std::lround((m.rc.bottom-top)*PanelScale()));
    RECT r{m.rc.right-width,top,m.rc.right,top+height};
    g_sidebar->mon = S.sidebarMon;
    if (!g_sidebar->shown || !EqualRect(&g_sidebar->rc,&r) || g_sidebar->dpi!=dpi) Place(*g_sidebar,r,dpi,true);
}

void ToggleSidebar(int mon) {
    if (!g_sidebar) g_sidebar = CreateSurface(Kind::Sidebar, mon, false, true);
    if (!g_sidebar) return;
    if (S.sidebarOpen && S.sidebarMon == mon) {
        S.sidebarOpen = false;
        SB.closingSince = NowMs();
        SB.inputFocus = false;
        g_sidebar->dirty = true;
        DirtyBars();
        return;
    }
    bool wasShown = g_sidebar->shown && S.sidebarMon == mon;
    S.sidebarOpen = true;
    S.sidebarMon = mon;
    if (!wasShown) SnapAnim(Key("sb-open"), 0);
    PlaceSidebar();
    if (mon < (int)g_mons.size()) SelectBrightnessMonitor(g_mons[mon].hm);
    Work([] { PollNotes(); PollRadios(); PollBrightness(); Notify(); });
    DirtyBars();
}

void CloseSidebar() {
    if (S.sidebarOpen) ToggleSidebar(S.sidebarMon);
}

// ---------------------------------------------------------------- widgets

// ii StyledSlider (QuickSliders): thick track, primary fill, thin handle with gaps, icons inside.
void QuickSlider(int id, const D2D1_RECT_F& r, float value, const wchar_t* icon, const wchar_t* icon2, std::function<void(float)> set) {
    auto& in = g_cur->in;
    const float hm = 4, handleW = 3, trackH = r.bottom - r.top;
    float x0 = r.left + hm, x1 = r.right - hm, w = x1 - x0;
    bool hov = Hover(r);
    if (hov) g_cur->hand = true;
    // What the user just did wins over polled values for a moment: no jumping back while the system catches up.
    static float held[4];
    static double heldAt[4];
    double now = NowMs();
    bool holding = now - heldAt[id] < 1500;
    if (holding) value = held[id];
    auto apply = [&](float nv) {
        held[id] = nv;
        heldAt[id] = now;
        holding = true;
        value = nv;
        set(nv);
    };
    if (in.down && SB.drag == -1 && In(r, in.px, in.py)) SB.drag = id;
    if (!in.down && SB.drag == id) SB.drag = -1;
    if (SB.drag == id) {
        float nv = std::clamp((in.x - x0) / w, 0.f, 1.f);
        if (std::fabs(nv - value) > 0.004f) apply(nv);
        held[id] = nv;
        heldAt[id] = now;
        value = nv;
        g_frameWanted = true;
    }
    Clicked(r);  // a click is a drag of zero length
    if (float wh = WheelIn(r)) apply(std::clamp(value + (wh > 0 ? 0.05f : -0.05f), 0.f, 1.f));
    if (holding) g_frameWanted = true;
    // Follow the pointer exactly; only outside changes glide.
    float v = holding ? value : Animate(Key("qs", id), value, 250.f, kEmphDecel);
    if (holding) SnapAnim(Key("qs", id), value);
    float hx = x0 + v * w;
    float rad = std::min(9.f, trackH / 2);
    float cy = (r.top + r.bottom) / 2;
    // filled part, gap, handle, gap, rest
    if (hx - handleW / 2 - hm > r.left + 1) Fill({r.left, r.top, hx - handleW / 2 - hm, r.bottom}, rad, T.primary);
    if (r.right > hx + handleW / 2 + hm + 1) Fill({hx + handleW / 2 + hm, r.top, r.right, r.bottom}, rad, T.secondaryContainer);
    float hh = trackH + 9;
    bool pressed = SB.drag == id;
    float hwid = pressed ? 1.5f : handleW;
    Fill(R(hx - hwid / 2, cy - hh / 2, hwid, hh), hwid / 2, T.primary);
    // icons: primary icon rides at the left inside the fill, the secondary sits at the right end
    bool nearFull = v > 0.92f;
    // ii: the icon rides at the right end of the fill (8 px from the handle gap), stays inside at low values
    float iconX = std::max(r.left + 20, hx - hm - handleW / 2 - 8 - 10);
    Icon(icon, iconX, cy, 20, iconX < hx - hm ? T.onPrimary : T.onSecondaryContainer);
    // the riding icon takes the right end's place as it arrives there: the fixed one fades out instead of overlapping
    if (icon2) {
        float room = std::clamp((r.right - 20 - iconX - 14) / 14.f, 0.f, 1.f);
        if (room > 0.01f) Icon(icon2, r.right - 20, cy, 20, (nearFull ? T.onPrimary : T.onSecondaryContainer).alpha(room));
    }
    // tooltip like ii: value above the handle while hovering or dragging
    if (hov || pressed) {
        std::wstring tip = Fmt(L"%d%%", (int)std::lround(value * 100));
        float tw = TextW(tip, 12) + 12;
        D2D1_RECT_F tr = R(hx - tw / 2, r.top - 26, tw, 22);
        Fill(tr, 6, T.inverseSurface);
        Text(tip, tr, 12, T.inverseOnSurface, 500, 1);
    }
}

// ii AndroidQuickToggleButton
struct Toggle {
    const wchar_t* icon;
    std::wstring name, status;
    bool on;
    int size;  // cells
    std::function<void()> act, alt;
};

void DrawToggle(const Toggle& t, D2D1_RECT_F r, int id) {
    const float pad = 6;
    float h = r.bottom - r.top;
    bool hov = Hover(r);
    if (hov) g_cur->hand = true;
    bool expanded = t.size > 1;
    float onA = Animate(Key("tg-on", id), t.on ? 1.f : 0.f, 350, kExprFast);
    float radius = std::max(0.f, h / 2 + (23 - h / 2) * onA);
    Col bg = expanded ? T.layer2 : Mix(T.primary, T.layer2, std::clamp(onA, 0.f, 1.f));
    if (hov) bg = Mix(expanded || !t.on ? T.onSurface : T.onPrimary, bg, g_cur->in.down ? 0.15f : 0.08f);
    Fill(r, radius, bg);
    float iconBox = h - 2 * pad;
    D2D1_RECT_F ib = R(r.left + pad, r.top + pad, iconBox, iconBox);
    Col fg;
    if (expanded) {
        Col ibg = Mix(T.primary, T.layer3, std::clamp(onA, 0.f, 1.f));
        Fill(ib, std::max(0.f, radius - pad), ibg);
        fg = t.on ? T.onPrimary : T.onLayer2;
        Icon(t.icon, ib.left + iconBox / 2, ib.top + iconBox / 2, 22, fg, t.on);
        float tx = ib.right + 8, tw = r.right - pad - tx;
        Text(t.name, R(tx, r.top + 8, tw, 20), 13, T.onLayer2, 500);
        Text(t.status, R(tx, r.top + 27, tw, 18), 12, T.onLayer2.alpha(0.75f));
    } else {
        fg = t.on ? T.onPrimary : T.onLayer2;
        Icon(t.icon, (r.left + r.right) / 2, (r.top + r.bottom) / 2, 24, fg, t.on);
    }
    if (Clicked(r)) {
        if (expanded && t.alt && !In(ib, g_cur->in.cx, g_cur->in.cy)) t.alt();
        else if (t.act) t.act();
    }
    if (RightClicked(r) && t.alt) t.alt();
}

void SysButton(const D2D1_RECT_F& r, const wchar_t* icon, std::function<void()> act) {
    if (Button(r, (r.bottom - r.top) / 2, Col{0, 0, 0, 0}, T.onLayer1)) act();
    Icon(icon, (r.left + r.right) / 2, (r.top + r.bottom) / 2, 22, T.onLayer1);
}

void WindowsLogo(float cx, float cy, float s, Col c) {
    float g = s * 0.08f, q = (s - g) / 2;
    Fill(R(cx - s / 2, cy - s / 2, q, q), 1, c);
    Fill(R(cx + g / 2, cy - s / 2, q, q), 1, c);
    Fill(R(cx - s / 2, cy + g / 2, q, q), 1, c);
    Fill(R(cx + g / 2, cy + g / 2, q, q), 1, c);
}

std::wstring Ago(int64_t t) {
    int64_t d = (int64_t)time(nullptr) - t;
    if (d < 60) return L"Now";
    if (d < 3600) return Fmt(L"%dm", (int)(d / 60));
    if (d < 86400) return Fmt(L"%dh", (int)(d / 3600));
    if (d < 172800) return L"Yesterday";
    return Fmt(L"%dd", (int)(d / 86400));
}

// ---------------------------------------------------------------- notifications

struct NoteGroup {
    std::wstring app, aumid;
    std::vector<const Note*> items;
    std::wstring key;
};
ComPtr<ID2D1Bitmap> PanelAppIcon(const NoteGroup& group);
std::vector<NoteGroup> GroupNotes(const std::vector<Note>& notes) {
    std::vector<NoteGroup> groups;
    for (const auto& n:notes) {
        auto name=Lower(Trim(n.app));
        auto id=Lower(Trim(n.aumid));
        auto it=std::find_if(groups.begin(),groups.end(),[&](const NoteGroup& g) {
            return (!id.empty() && id==Lower(g.aumid)) || (!name.empty() && name==Lower(g.app));
        });
        if (it==groups.end()) {
            auto key=!name.empty()?name:(!id.empty()?id:std::to_wstring(n.id));
            groups.push_back({n.app,n.aumid,{&n},key});
        } else {
            it->items.push_back(&n);
            if (it->aumid.empty()) it->aumid=n.aumid;
            if (it->app.empty()) it->app=n.app;
        }
    }
    return groups;
}

// Messages of one sender inside an app group, newest first (the group's items are already newest first).
struct SenderBlock { std::wstring name; std::vector<const Note*> items; };
std::vector<SenderBlock> SenderBlocks(const NoteGroup& g) {
    std::vector<SenderBlock> blocks;
    for (auto* n:g.items) {
        auto it=std::find_if(blocks.begin(),blocks.end(),[&](const SenderBlock& b){return Lower(b.name)==Lower(n->title);});
        if (it==blocks.end()) blocks.push_back({n->title,{n}});
        else it->items.push_back(n);
    }
    return blocks;
}

ComPtr<ID2D1Bitmap> NoteFace(const Note* n) {
    if (!n || !n->avatar) return nullptr;
    auto key=Fmt(L"avatar:%p",(void*)n->avatar.get());
    if (auto it=g_iconCache.find(key);it!=g_iconCache.end()) return it->second;
    auto face=BitmapFromBytes(*n->avatar,96);
    g_iconCache[key]=face;
    return face;
}
ComPtr<ID2D1Bitmap> BlockFace(const SenderBlock& b) {
    for (auto* n:b.items) if (auto f=NoteFace(n)) return f;
    return nullptr;
}

void SendPanelReply(const Note& n);

// Reply (when the toast has a reply box), then the reply field and its result.
float NoteActionsH(const Note* target) {
    float h=target->canReply?40.f:0.f;
    if (SB.replyId==target->id) h+=40;
    if (SB.replyStatus.count(target->id)) h+=20;
    return h;
}
void DrawNoteActions(const Note* target, float ax, float yy, float aw) {
    if (target->canReply) {
        D2D1_RECT_F rb=R(ax,yy+4,aw,32);
        bool on=SB.replyId==target->id;
        if (Button(rb,8,on?T.secondaryContainer:T.layer3,on?T.onSecondaryContainer:T.onLayer2)) {
            if (on) SB.replyId=0;
            else { SB.replyId=target->id; SB.replyText.clear(); SB.replyStatus.erase(target->id); SB.inputFocus=false; }
            g_frameWanted=true;
        }
        Text(L"Reply",rb,13,on?T.onSecondaryContainer:T.onLayer2,600,1);
        yy+=40;
    }
    if (SB.replyId==target->id) {
        D2D1_RECT_F field=R(ax,yy+2,aw-44,34), send=R(ax+aw-38,yy+2,38,34);
        int done=EditInput(SB.replyText,g_cur->in);
        if (done==27) SB.replyId=0;
        else if (done==13 && !Trim(SB.replyText).empty()) SendPanelReply(*target);
        Stroke(field,17,T.primary,2);
        EditDraw(SB.replyText,R(field.left+14,field.top,field.right-field.left-28,34),13,T.onLayer2,true,L"Reply to "+target->title,T.outline);
        bool ready=!Trim(SB.replyText).empty();
        if (Button(send,17,ready?T.primary:T.layer3,ready?T.onPrimary:T.subtext) && ready) SendPanelReply(*target);
        Icon(ic::arrow_upward,(send.left+send.right)/2,(send.top+send.bottom)/2,18,ready?T.onPrimary:T.subtext);
        yy+=40;
    }
    if (auto it=SB.replyStatus.find(target->id);it!=SB.replyStatus.end()) {
        static const wchar_t* says[]={L"",L"Sending…",L"Sent",L"Couldn't send — Windows didn't accept the reply",L""};
        Text(says[std::clamp(it->second,0,4)],R(ax,yy,aw,18),12,it->second==3?T.error:T.subtext,500);
    }
}

// Replies go through the cards part of the mod in Explorer: it finds this sender's newest toast in the notification
// center and sends the text with the toast's own reply box (see WPCards' WM_COPYDATA). It answers with WM_APP+319.
constexpr ULONG_PTR kPanelReplyData = 0x57505259;  // 'WPRY'
// what: 0 cycle speakers by step, 1 make g_audioPick the default, 2 list the devices, 3 list them if the list is open.
void OnAudioSwitch(WPARAM what, LPARAM step) {
#ifdef WP_TEST
    return;  // the preview never touches the real devices
#endif
    if (what>=4) {
        if (what==4) {
            bool ok=SwitchInputs();
            PollAudio();
            if (!ok) ShowMessage(L"Check microphone settings");
        } else {
            if (what==5) ToggleMute();
            if (what==7) SetVolume((float)step/1000.f);
            if (what==6) SetVolume((g_audio.muted?0:g_audio.volume)+(float)step/1000.f);
            PollAudio();
            if (what!=7) ShowOsd(0);
        }
        DirtyBars();
        return;
    }
    if (what == 3 && !SB.devicesOpen) return;
    if (what == 0) CycleOutputDevice((int)step);
    else if (what == 1) {
        if (SetOutputDevice(g_audioPick)) ShowOsd(0);
        else ShowMessage(L"Couldn't switch the output device");
    }
    if (SB.devicesOpen) SB.devices = ListOutputDevices();
    if (what <= 1) PollAudio();
    DirtyBars();
}

void OnPanelReplyResult(LPARAM result) {
    if (SB.replyPending) {
        if (result == 1 || result == 2) {
            // answered: the conversation leaves the panel (thrown out like a swipe)
            SB.replyStatus.erase(SB.replyPending);
            if (!SB.replyIds.empty()) {
                for (auto id : SB.replyIds) SB.gone.insert(id);
                DismissNotes(SB.replyIds, false);
            }
        } else SB.replyStatus[SB.replyPending] = 3;
    }
    SB.replyPending = 0;
    SB.replyIds.clear();
    DirtyAll();
}
void SendPanelReply(const Note& n) {
    auto text = Trim(SB.replyText);
    HWND cards = FindWindowW(L"PebbleCards", nullptr);
    if (text.empty()) return;
    if (!cards || n.aumid.empty()) { SB.replyStatus[n.id] = 3; return; }
    std::wstring data = n.aumid + L'\0' + n.title + L'\0' + text + L'\0';
    COPYDATASTRUCT cds{kPanelReplyData, (DWORD)(data.size() * sizeof(wchar_t)), (void*)data.data()};
    DWORD_PTR ok = 0;
    if (!SendMessageTimeoutW(cards, WM_COPYDATA, (WPARAM)g_msgWnd, (LPARAM)&cds, SMTO_ABORTIFHUNG, 1500, &ok) || !ok) {
        SB.replyStatus[n.id] = 3;
        return;
    }
    // The cards part knows the toast, not the panel's id: the answer names the request by this id.
    SB.replyStatus[n.id] = 1;
    SB.replyPending = n.id;
    SB.replyIds.clear();
    for (auto& o : S.notes)
        if (o.aumid == n.aumid && o.title == n.title) SB.replyIds.push_back(o.id);
    SB.replyText.clear();
    SB.replyId = 0;
}

float DrawNoteGroup(
const NoteGroup& g, float x, float y, float w, bool measureOnly, D2D1_RECT_F viewport = {}) {
    const float pad = 10, iconS = 38;
    bool multi = g.items.size() > 1;
    bool& open=SB.expanded[g.key];
    float tx = x + pad + iconS + 10, tw = x + w - pad - tx;
    auto blocks = multi ? SenderBlocks(g) : std::vector<SenderBlock>{};
    const float faceS = 24, bx = tx + faceS + 8, bw = tw - faceS - 8;  // a sender's messages, right of its picture
    // height: closed, open, and the animated value between them
    float closedH = multi ? 92.f : 62.f;
    float openH = pad + 22 + 4;
    if (!multi) {
        auto* n=g.items[0];
        openH += (n->body.empty()?0:TextH(n->body,13,450,tw)+4) + NoteActionsH(n);
    } else {
        for (auto& b:blocks) {
            openH += 28;
            for (auto* n:b.items) openH += (n->body.empty()?18:TextH(n->body,13,450,bw)) + 6;
            openH += NoteActionsH(b.items[0]) + 6;
        }
    }
    openH += pad - 4;
    float t = Animate(Key("noteGroup", (int64_t)std::hash<std::wstring>{}(g.key)), open ? 1.f : 0.f, 340);
    float h = closedH + (openH - closedH) * t;
    if (measureOnly) return h;
    bool showOpen = open || t > 0.001f;
    // Swiping moves a card (or a sender's block) like an object: it follows the pointer and fades with the distance.
    // Let go past the threshold and it is thrown off that side, then dismissed; short of it, it springs back.
    auto swipe = [&](D2D1_RECT_F bounds, std::vector<uint32_t> only) {
        if (!SB.clearing.empty()) return 0.f;
        std::vector<uint32_t> ids = only;
        if (ids.empty()) for (auto* n : g.items) ids.push_back(n->id);
        if (ids.empty()) return 0.f;
        if (auto it = SB.flings.find(ids.front()); it != SB.flings.end()) {
            auto& f = it->second;
            float t = std::clamp(float((NowMs() - f.start) / (f.out ? 230.0 : 340.0)), 0.f, 1.f);
            g_frameWanted = true;
            if (f.out) {
                float side = f.from < 0 ? -1.f : 1.f;
                float dx = f.from + (side * (w + 16) - f.from) * Bezier(kEmphDecel, t);
                if (t >= 1) {
                    for (auto id : f.ids) SB.gone.insert(id);
                    DismissNotes(f.ids, false);
                    SB.flings.erase(it);
                }
                return dx;
            }
            float dx = f.from * (1 - Bezier(kExprFast, t));
            if (t >= 1) SB.flings.erase(it);
            return dx;
        }
        auto& in = g_cur->in;
        float z = g_cur->zoom;
        if (!(in.down || in.click) || !In(viewport, in.px/z, in.py/z) ||
            !In(bounds, in.px/z, in.py/z)) return 0.f;
        float dx = ((in.click ? in.cx : in.x) - in.px)/z;
        float dy = ((in.click ? in.cy : in.y) - in.py)/z;
        if (std::abs(dx) < 8 || std::abs(dx) < std::abs(dy)) return 0.f;
        dx = std::clamp(dx, -w, w);
        if (in.click) {
            in.click = false;
            bool out = std::abs(dx) >= std::min(100.f, w * .3f);
            SB.flings[ids.front()] = {dx, NowMs(), out, ids};
            g_frameWanted = true;
        }
        return dx;
    };
    // fully transparent at the side of the panel
    auto fade = [&](float dx) { return 1.f - std::clamp(std::abs(dx) / (w * .9f), 0.f, 1.f); };
    float cardAlpha = 1;
    if (!multi || !showOpen) {
        float dx = SB.replyId ? 0.f : swipe(R(x, y, w, h), {});
        cardAlpha = fade(dx);
        x += dx; tx += dx;
    }
    ComPtr<ID2D1Layer> cardLayer;
    if (cardAlpha < 1) {
        G.dc->CreateLayer(&cardLayer);
        G.dc->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                              D2D1::IdentityMatrix(), cardAlpha), cardLayer.Get());
    }
    D2D1_RECT_F card = R(x, y, w, h);
    if (multi && !showOpen) {
        if (g.items.size()>2) Fill(R(x+14,y+10,w-28,h-10),16,T.layer4);
        Fill(R(x+7,y+5,w-14,h-10),16,T.layer3);
        card.bottom-=10;
    }
    Fill(card, 17, T.layer2);
    // icon: a single notification shows its sender with the app as a badge; a group shows the app
    D2D1_RECT_F icr = R(x + pad, y + pad, iconS, iconS);
    Fill(icr, iconS / 2, T.secondaryContainer);
    auto bmp=PanelAppIcon(g);
    auto face=multi?nullptr:NoteFace(g.items[0]);
    if (face) {
        Image(face.Get(),icr,iconS/2,1,true);
        if (bmp) {
            Fill(R(icr.right-17,icr.bottom-17,22,22),11,T.layer2);
            Image(bmp.Get(),R(icr.right-15,icr.bottom-15,18,18),0,1,false);
        }
    }
    else if (bmp) Image(bmp.Get(),R(icr.left+3,icr.top+3,32,32),16,1,true);  // clipped round: some tiles are square
    else if (!g.app.empty()) Text(g.app.substr(0,1),icr,17,T.onSecondaryContainer,600,1);
    else Icon(ic::apps,icr.left+19,icr.top+19,21,T.onSecondaryContainer);
    // header: expand button (with the count when grouped), name and age
    float eb = multi ? 38 : 24;
    D2D1_RECT_F er = R(x + w - pad - eb, y + pad, eb, 22);
    float yy = y + pad;
    std::wstring head=multi ? (g.app.empty()?g.items[0]->title:g.app) : g.items[0]->title;
    Text(head,R(tx,yy,tw-eb-54,22),15,T.onLayer2,600);
    Text(Ago(g.items[0]->time), R(tx, yy, tw - eb - 6, 22), 12, T.subtext, 450, 2);
    if (Button(er,11,T.layer3,T.onLayer2)) {open=!open;g_frameWanted=true;}
    if (multi) Text(g.items.size()>99?L"99+":std::to_wstring(g.items.size()),R(er.left+2,er.top,20,22),11,T.onLayer2,600,1);
    Icon(open ? ic::expand_less : ic::expand_more, er.right - 11, er.top + 11, 16, T.onLayer2);
    yy += 22;
    G.dc->PushAxisAlignedClip(card, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    if (!showOpen) {
        if (!multi) {
            Text(g.items[0]->body, R(tx, yy, tw, 20), 13, T.subtext);
        } else {
            const auto& last=*g.items.front();
            Text(blocks.size()>1?Fmt(L"%d people",(int)blocks.size()):last.title,R(tx,yy,tw,20),13,T.primary,550);
            Text(last.body,R(tx,yy+20,tw,20),13,T.subtext);
        }
    } else if (!multi) {
        auto* n=g.items[0];
        yy+=4;
        if (!n->body.empty()) {
            float bh = TextH(n->body, 13, 450, tw);
            Text(n->body, R(tx, yy, tw, bh + 2), 13, T.subtext, 450, 0, true);
            yy += bh + 4;
        }
        DrawNoteActions(n,tx,yy,tw);
    } else {
        yy+=4;
        // per sender: small picture and name, then the messages (oldest first, like a chat), then reply to the
        // newest. A sender is swiped away with all of their messages.
        for (auto& b:blocks) {
            float blockH=28;
            for (auto* n:b.items) blockH+=(n->body.empty()?18:TextH(n->body,13,450,bw))+6;
            blockH+=NoteActionsH(b.items[0]);
            std::vector<uint32_t> ids;
            for (auto* n:b.items) ids.push_back(n->id);
            D2D1_RECT_F whole=R(tx-4,yy-2,tw+4,blockH+4);
            float dx=SB.replyId?0.f:swipe(whole,ids);
            ComPtr<ID2D1Layer> blockLayer;
            if (dx != 0) {
                G.dc->CreateLayer(&blockLayer);
                G.dc->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                      D2D1::IdentityMatrix(), fade(dx)), blockLayer.Get());
            }
            G.dc->PushAxisAlignedClip(R(tx-4,yy-2,tw+4,blockH+4),D2D1_ANTIALIAS_MODE_ALIASED);
            float bxs=bx+dx;
            D2D1_RECT_F fr=R(tx+dx,yy+2,faceS,faceS);
            if (auto f=BlockFace(b)) Image(f.Get(),fr,faceS/2,1,true);
            else { Fill(fr,faceS/2,T.secondaryContainer); Text(b.name.substr(0,1),fr,12,T.onSecondaryContainer,600,1); }
            Text(b.name,R(bxs,yy,bw-40,28),13,T.onLayer2,600);
            Text(Ago(b.items[0]->time),R(bxs,yy,bw,28),12,T.subtext,450,2);
            yy+=28;
            for (auto it=b.items.rbegin();it!=b.items.rend();++it) {
                auto* n=*it;
                float mh=(n->body.empty()?18:TextH(n->body,13,450,bw))+6;
                Text(n->body.empty()?L"…":n->body,R(bxs,yy,bw,mh),13,T.subtext,450,0,true);
                yy+=mh;
            }
            DrawNoteActions(b.items[0],bxs,yy,bw);
            G.dc->PopAxisAlignedClip();
            if (blockLayer) G.dc->PopLayer();
            yy+=NoteActionsH(b.items[0])+6;
        }
    }
    G.dc->PopAxisAlignedClip();
    if (cardLayer) G.dc->PopLayer();
    if (MiddleClicked(card)) {
        std::vector<uint32_t> ids;
        for (auto* n : g.items) ids.push_back(n->id);
        DismissNotes(ids, false);
    }
    if (Clicked(card) && !open) {open=true; g_frameWanted=true;}
    return h;
}

void ScrollThumb(D2D1_RECT_F view, float offset, float limit) {
    float h = view.bottom - view.top;
    if (limit <= 0 || h < 24) return;
    float thumb = std::max(20.f, h*h/(h+limit));
    float top = view.top + (h-thumb)*std::clamp(offset/limit,0.f,1.f);
    Fill(R(view.right+3,top,3,thumb),1.5f,T.primary.alpha(.74f));
}

void DrawNotifications(D2D1_RECT_F area) {
    double elapsed = NowMs() - SB.clearStart;
    if (!SB.clearing.empty()) {
        if (elapsed >= 420) SB.clearing.clear();
        else g_frameWanted = true;
    }
    // Thrown-away cards stay hidden until Windows has dropped them, and a throw that ended off screen still counts.
    for (auto it = SB.flings.begin(); it != SB.flings.end();) {
        if (it->second.out && NowMs() - it->second.start >= 230) {
            for (auto id : it->second.ids) SB.gone.insert(id);
            DismissNotes(it->second.ids, false);
            it = SB.flings.erase(it);
        } else ++it;
    }
    for (auto it = SB.gone.begin(); it != SB.gone.end();)
        it = std::any_of(S.notes.begin(), S.notes.end(), [&](const Note& n) { return n.id == *it; }) ? std::next(it) : SB.gone.erase(it);
    std::vector<Note> shown;
    for (auto& n : SB.clearing.empty() ? S.notes : SB.clearing) if (!SB.gone.count(n.id)) shown.push_back(n);
    auto& notes = shown;
    const float statusH = 36;
    D2D1_RECT_F list = {area.left, area.top, area.right, area.bottom - statusH - 8};
    float w = list.right - list.left;
    if (S.access == 2) {
        float cy = (list.top + list.bottom) / 2;
        Icon(ic::notifications_paused, (list.left + list.right) / 2, cy - 40, 48, T.subtext);
        Text(L"Allow notification access for desktop apps", R(list.left, cy, w, 22), 15, T.subtext, 450, 1);
        D2D1_RECT_F b = R((list.left + list.right) / 2 - 80, cy + 32, 160, 36);
        if (Button(b, 18, T.secondaryContainer, T.onSecondaryContainer)) Launch(L"ms-settings:privacy-notifications");
        Text(L"Open settings", b, 13, T.onSecondaryContainer, 500, 1);
    } else if (notes.empty()) {
        float cy = (list.top + list.bottom) / 2;
        Icon(ic::notifications_active, (list.left + list.right) / 2, cy - 18, 56, T.outlineVariant);
        Text(L"No notifications", R(list.left, cy + 22, w, 22), 15, T.outline, 450, 1);
    } else {
        auto groups=GroupNotes(notes);
        // a card came or went: for a moment the others glide to their new places
        std::wstring sig;
        for (auto& g : groups) sig += g.key + L"#" + std::to_wstring(g.items.size()) + L"|";
        if (sig != SB.listSig) { if (!SB.listSig.empty()) SB.glideUntil = NowMs() + 300; SB.listSig = sig; }
        float total = 0;
        for (auto& g : groups) total += DrawNoteGroup(g, 0, 0, w, true) + 6;
        float maxScroll = std::max(0.f, total - (list.bottom - list.top));
        SB.scroll -= WheelIn(area) * 64;
        SB.scroll = std::clamp(SB.scroll, 0.f, maxScroll);
        float sy = Animate(Key("sb-scroll"), SB.scroll, 220, kEmphDecel);
        ScrollThumb(list,sy,maxScroll);
        G.dc->PushAxisAlignedClip(list, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        float y = list.top - sy;
        int stagger = 0;
        for (auto& g : groups) {
            float h = DrawNoteGroup(g, 0, 0, w, true);
            // the cards below one that was thrown away (or above a new one) glide into their new place
            uint64_t gk = Key("noteY", (int64_t)std::hash<std::wstring>{}(g.key));
            float off = y - (list.top - sy);
            if (NowMs() < SB.glideUntil) off = Animate(gk, off, 280);
            else SnapAnim(gk, off);  // following an opening group directly, without lag
            float gy = list.top - sy + off;
            if (gy + h >= list.top && gy <= list.bottom) {
                float t = SB.clearing.empty() ? 0.f :
                    std::clamp(float(elapsed - std::min(stagger++,4)*35)/280.f,0.f,1.f);
                if (t < 1) DrawNoteGroup(g,list.left - (w+8)*t*t, gy,w,false,list);
            }
            y += h + 6;
        }
        G.dc->PopAxisAlignedClip();
    }
    // status row: silent, count, clear (ii NotificationStatusButton, 36 high)
    float y = area.bottom - statusH;
    D2D1_RECT_F silent = R(area.left, y, 56, statusH);
    D2D1_RECT_F clear = R(area.right - 56, y, 56, statusH);
    D2D1_RECT_F count = R(silent.right + 6, y, clear.left - 6 - silent.right - 6, statusH);
    // the shell's do not disturb (also: middle click on the bar's notification button); right click: Windows' settings
    bool quietNow = g_dnd || S.quiet;
    if (Button(silent, statusH / 2, quietNow ? T.primary : T.layer2, quietNow ? T.onPrimary : T.onLayer2)) SetDnd(!g_dnd);
    if (RightClicked(silent)) Launch(L"ms-settings:notifications");
    Icon(g_dnd ? ic::do_not_disturb_on : S.quiet ? ic::notifications_paused : ic::notifications_active, (silent.left + silent.right) / 2,
         y + statusH / 2, 22, quietNow ? T.onPrimary : T.onLayer2);
    Fill(count, statusH / 2, T.layer2);
    Text(Fmt(L"%d notification%s", (int)S.notes.size(), S.notes.size() == 1 ? L"" : L"s"), count, 15, T.onLayer2, 450, 1);
    if (Button(clear, statusH / 2, T.layer2, T.onLayer2) && SB.clearing.empty() && !S.notes.empty()) {
        SB.clearing = S.notes;
        SB.clearStart = NowMs();
        std::vector<uint32_t> ids;
        for (auto& n : SB.clearing) ids.push_back(n.id);
        DismissNotes(ids, false);
        g_frameWanted = true;
    }
    Icon(ic::delete_sweep, (clear.left + clear.right) / 2, y + statusH / 2, 22, T.onLayer2);
}

// ---------------------------------------------------------------- bottom widgets

void DrawCalendar(D2D1_RECT_F r) {
    SYSTEMTIME now = S.now;
    int y = now.wYear, m = now.wMonth - 1 + SB.monthOffset;
    y += m >= 0 ? m / 12 : (m - 11) / 12;
    m = ((m % 12) + 12) % 12;
    static const wchar_t* months[] = {L"January", L"February", L"March", L"April", L"May", L"June", L"July", L"August", L"September", L"October", L"November", L"December"};
    float x = r.left, top = r.top + 10;
    D2D1_RECT_F title = R(x + 4, top, 200, 30);
    if (Hover(title)) g_cur->hand = true;
    if (Clicked(title)) SB.monthOffset = 0;
    Text(Fmt(L"%ls %d", months[m], y), title, 19, T.onLayer1, 500);
    D2D1_RECT_F prev = R(r.right - 70, top, 30, 30), next = R(r.right - 34, top, 30, 30);
    if (Button(prev, 15, Col{0, 0, 0, 0}, T.onLayer1)) SB.monthOffset--;
    Icon(ic::chevron_left, prev.left + 15, prev.top + 15, 19, T.onLayer1);
    if (Button(next, 15, Col{0, 0, 0, 0}, T.onLayer1)) SB.monthOffset++;
    Icon(ic::chevron_right, next.left + 15, next.top + 15, 19, T.onLayer1);
    if (float wh = WheelIn(r)) SB.monthOffset += wh > 0 ? -1 : 1;
    const wchar_t* wd[] = {L"Mo", L"Tu", L"We", L"Th", L"Fr", L"Sa", L"Su"};
    float cw = (r.right - r.left) / 7, ch = 38, gy = top + 38;
    for (int i = 0; i < 7; i++) Text(wd[i], R(x + i * cw, gy, cw, ch), 15, T.onLayer1, 450, 1);
    // first day of month (Monday first)
    auto dow = [](int yy, int mm, int dd) {  // Sakamoto, 0 = Sunday
        static int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
        if (mm < 3) yy -= 1;
        return (yy + yy / 4 - yy / 100 + yy / 400 + t[mm - 1] + dd) % 7;
    };
    auto days = [](int yy, int mm) {
        static int d[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        bool leap = (yy % 4 == 0 && yy % 100 != 0) || yy % 400 == 0;
        return mm == 2 && leap ? 29 : d[mm - 1];
    };
    int first = (dow(y, m + 1, 1) + 6) % 7;
    int pm = m == 0 ? 12 : m, py = m == 0 ? y - 1 : y;
    int prevDays = days(py, pm), cur = days(y, m + 1);
    for (int cell = 0; cell < 42; cell++) {
        int row = cell / 7, col = cell % 7;
        int day = cell - first + 1;
        bool inMonth = day >= 1 && day <= cur;
        int shown = inMonth ? day : day < 1 ? prevDays + day : day - cur;
        D2D1_RECT_F c = R(x + col * cw + (cw - 38) / 2, gy + ch * (row + 1), 38, 38);
        bool today = inMonth && SB.monthOffset == 0 && day == now.wDay;
        if (today) Fill(c, 10, T.primary);
        Text(Fmt(L"%d", shown), c, 15, today ? T.onPrimary : inMonth ? T.onLayer1 : T.outline.alpha(0.6f), today ? 600 : 450, 1);
    }
}

void DrawTodo(D2D1_RECT_F r) {
    float top = r.top + 10;
    // Unfinished / Done tabs
    D2D1_RECT_F t1 = R(r.left, top, (r.right - r.left) / 2, 30), t2 = R(t1.right, top, (r.right - r.left) / 2, 30);
    for (int i = 0; i < 2; i++) {
        D2D1_RECT_F t = i ? t2 : t1;
        bool sel = SB.todoDone == (i == 1);
        if (Hover(t)) g_cur->hand = true;
        if (Clicked(t)) { SB.todoDone = i == 1; g_frameWanted = true; }
        int n = 0;
        for (auto& td : g_todos) n += td.done == (i == 1);
        Text(Fmt(i ? L"Done (%d)" : L"Unfinished (%d)", n), t, 13, sel ? T.primary : T.onLayer1, sel ? 600 : 450, 1);
        if (sel) Fill(R(t.left + 20, t.bottom - 3, t.right - t.left - 40, 3), 1.5f, T.primary);
    }
    const float fieldW = r.right - r.left - 74;
    auto taskLayout = [](const std::wstring& text, float width) {
        auto l = Layout(text, 15, 450, width, 100000, true);
        if (l) {
            l->SetWordWrapping(DWRITE_WORD_WRAPPING_EMERGENCY_BREAK);
            l->SetLineSpacing(DWRITE_LINE_SPACING_METHOD_UNIFORM, 21, 16);
            l->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
        }
        return l;
    };
    auto inputLayout = taskLayout(SB.input, fieldW);
    DWRITE_TEXT_METRICS inputMetrics{};
    if (inputLayout) inputLayout->GetMetrics(&inputMetrics);
    float inputH = std::clamp(float(inputMetrics.lineCount), 1.f, 3.f) * 21;
    float y = t1.bottom + 8, bottom = r.bottom - 52 - (inputH - 21);
    D2D1_RECT_F view{r.left, y, r.right, bottom};
    auto& scroll = SB.taskScroll[SB.todoDone];
    scroll = std::max(0.f, scroll - WheelIn(r) * 46);
    y -= scroll;
    G.dc->PushAxisAlignedClip(view, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    auto& input = g_cur->in;
    float z = g_cur->zoom;
    float dx = ((input.click ? input.cx : input.x) - input.px)/z;
    float dy = ((input.click ? input.cy : input.y) - input.py)/z;
    bool swipe = (input.down || input.click) && In(view,input.px/z,input.py/z) &&
                 std::abs(dx)>8 && std::abs(dx)>std::abs(dy);
    bool released = swipe && input.click;
    if (released) input.click = false;
    bool outsideClick = input.click && !In(view, input.cx/g_cur->zoom, input.cy/g_cur->zoom);
    if (outsideClick) input.click = false;
    int shown = 0;
    for (size_t i = 0; i < g_todos.size(); i++) {
        auto& td = g_todos[i];
        if (td.done != SB.todoDone) continue;
        float width = r.right - r.left - 94;
        auto layout = taskLayout(td.text, width);
        DWRITE_TEXT_METRICS m{};
        if (layout) layout->GetMetrics(&m);
        bool more = m.lineCount > 3;
        if (more) {
            layout = taskLayout(td.text, width - 32);
            if (layout) layout->GetMetrics(&m);
        }
        float full = std::max(21.f, m.lineCount * 21.f);
        float visible = Animate(Key("todo-height", td.id), more && !td.expanded ? 63.f : full, 260, kEmphDecel);
        D2D1_RECT_F row = R(r.left, y, r.right - r.left, visible + 19);
        y = row.bottom + 6;
        shown++;
        if (row.bottom < view.top || row.top >= bottom) continue;
        if (swipe && In(row,input.px/z,input.py/z)) {
            float width = row.right - row.left;
            if (released && std::abs(dx) >= std::min(96.f, width*.28f)) {
                g_todos.erase(g_todos.begin()+i);
                SaveTodos();
                g_frameWanted = true;
                break;
            }
            if (!released) {
                Fill(row,12,T.error);
                Icon(ic::delete_,dx>0 ? row.left+22 : row.right-22,row.top+20,20,T.onError);
                row.left += dx;
                row.right += dx;
            }
        }
        Fill(row, 12, T.layer2);
        if (layout) {
            G.brush->SetColor(T.onLayer2.d2d());
            G.dc->PushAxisAlignedClip(R(row.left + 12, row.top + 9, width, visible), D2D1_ANTIALIAS_MODE_ALIASED);
            G.dc->DrawTextLayout({row.left + 12, row.top + 9}, layout.Get(), G.brush.Get());
            G.dc->PopAxisAlignedClip();
        }
        if (more) {
            auto arrow = R(row.right - 110, row.top + 4, 32, 32);
            if (Button(arrow, 16, Col{0,0,0,0}, T.onLayer2)) {
                td.expanded = !td.expanded;
                g_frameWanted = true;
            }
            Icon(td.expanded ? ic::keyboard_arrow_up : ic::keyboard_arrow_down,
                 arrow.left + 16, arrow.top + 16, 20, T.primary);
        }
        D2D1_RECT_F b1 = R(row.right - 76, row.top + 4, 32, 32), b2 = R(row.right - 40, row.top + 4, 32, 32);
        if (Button(b1, 16, Col{0, 0, 0, 0}, T.onLayer2)) { td.done = !td.done; SaveTodos(); g_frameWanted = true; }
        Icon(td.done ? ic::undo : ic::check, b1.left + 16, b1.top + 16, 20, T.onLayer2);
        if (Button(b2, 16, Col{0, 0, 0, 0}, T.onLayer2)) { g_todos.erase(g_todos.begin() + i); SaveTodos(); g_frameWanted = true; break; }
        Icon(ic::delete_, b2.left + 16, b2.top + 16, 20, T.onLayer2);
    }
    if (outsideClick) input.click = true;
    float limit = std::max(0.f, y + scroll - 6 - bottom);
    if (scroll > limit) { scroll = limit; g_frameWanted = true; }
    G.dc->PopAxisAlignedClip();
    ScrollThumb(view,scroll,limit);
    if (!shown) {
        Icon(SB.todoDone ? ic::checklist : ic::check_circle, (r.left + r.right) / 2, (t1.bottom + bottom) / 2 - 10, 40, T.outlineVariant);
        Text(SB.todoDone ? L"Finished tasks will go here" : L"Nothing here!", R(r.left, (t1.bottom + bottom) / 2 + 16, r.right - r.left, 20), 13, T.outline, 450, 1);
    }
    // input row
    D2D1_RECT_F field = R(r.left, r.bottom - 44, r.right - r.left - 50, 40), add = R(r.right - 44, r.bottom - 44, 40, 40);
    field.top -= inputH - 21;
    bool focus = SB.inputFocus;
    Fill(field, 12, T.layer2);
    Stroke(field, 12, focus ? T.primary : T.outlineVariant, focus ? 2.f : 1.f);
    if (Hover(field)) g_cur->hand = true;
    if (Clicked(field)) SB.inputFocus = true;
    auto submit = [&] {
        std::wstring t = Trim(SB.input);
            if (t.size() > kTaskLimit || g_todos.size() >= kTaskCount) {
                ShowMessage(t.size() > kTaskLimit ? L"Task exceeds 8192 characters" : L"Task list is full");
                return;
            }
        if (!t.empty()) { g_todos.push_back({t, false}); SaveTodos(); SB.todoDone = false; }
        SB.input.clear();
        g_frameWanted = true;
    };
    if (SB.inputFocus) {
        if (EditInput(SB.input, g_cur->in) == 13) submit();
        g_frameWanted = true;
    }
    // laid out again after this frame's typing; the field shows the caret's line
    auto lay = SB.input.empty() ? ComPtr<IDWriteTextLayout>() : Layout(SB.input, 15, 450, fieldW, 10000, true);
    if (lay) lay->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
    auto& ed = EditOf(SB.input);
    float caretX = 0, caretY = 0;
    DWRITE_HIT_TEST_METRICS caretHit{};
    if (lay) lay->HitTestTextPosition((UINT32)ed.caret, FALSE, &caretX, &caretY, &caretHit);
    float offset = std::max(0.f, caretY + 21.f - inputH);
    D2D1_POINT_2F origin{field.left + 12, field.top + 9 - offset};
    if (focus) EditPointer(SB.input, lay.Get(), origin, field);
    G.dc->PushAxisAlignedClip(field, D2D1_ANTIALIAS_MODE_ALIASED);
    if (lay) {
        if (focus) EditSelection(SB.input, lay.Get(), origin);
        G.brush->SetColor(T.onLayer2.d2d());
        G.dc->DrawTextLayout(origin, lay.Get(), G.brush.Get());
    } else if (!focus) Text(L"Add a task", R(field.left + 12, field.top, fieldW, 40), 15, T.outline);
    if (focus && (NowMs() - ed.changed < 500 || fmod(NowMs(), 1000) < 600))
        Line(origin.x + caretX + 1, origin.y + caretY + 2, origin.x + caretX + 1, origin.y + caretY + 19, T.primary, 1.5f);
    G.dc->PopAxisAlignedClip();
    if (focus) g_frameWanted = true;
    if (Button(add, 12, T.primary, T.onPrimary)) submit();
    Icon(ic::add, add.left + 20, add.top + 20, 22, T.onPrimary);
}

std::wstring Hms(double sec, bool showMs = false) {
    int s = (int)std::max(0.0, sec);
    std::wstring o = s >= 3600 ? Fmt(L"%d:%02d:%02d", s / 3600, s / 60 % 60, s % 60) : Fmt(L"%02d:%02d", s / 60, s % 60);
    if (showMs) o += Fmt(L".%02d", (int)(std::fmod(std::max(0.0, sec), 1.0) * 100));
    return o;
}

// The bar's timer, right of the clock: a running pomodoro (time left; it switches between focus and break by itself,
// also while the panel is closed) or a running stopwatch.
bool BarTimer(std::wstring& text, bool& onBreak) {
    double now = NowMs();
    if (SB.pomoRunning) {
        double len = (SB.pomoBreak ? C.breakMin : C.focusMin) * 60.0;
        double el = SB.pomoAcc + (now - SB.pomoStart) / 1000;
        if (el >= len) {
            SB.pomoBreak = !SB.pomoBreak;
            SB.pomoAcc = 0;
            SB.pomoStart = now;
            el = 0;
            len = (SB.pomoBreak ? C.breakMin : C.focusMin) * 60.0;
            ShowMessage(SB.pomoBreak ? L"Focus done, take a break" : L"Break over, back to focus");
        }
        text = Hms(len - el);
        onBreak = SB.pomoBreak;
        return true;
    }
    if (SB.swRunning) {
        text = Hms(SB.swAcc + (now - SB.swStart) / 1000);
        onBreak = false;
        return true;
    }
    return false;
}

// A click on the bar's timer opens the panel at its timer.
void OpenTimerPanel(int mon) {
    SB.tab = 2;
    SB.collapsed = false;
    if (!S.sidebarOpen || S.sidebarMon != mon) ToggleSidebar(mon);
    DirtyAll();
}

void DrawTimer(D2D1_RECT_F r) {
    float top = r.top + 10;
    D2D1_RECT_F t1 = R(r.left, top, (r.right - r.left) / 2, 30), t2 = R(t1.right, top, (r.right - r.left) / 2, 30);
    for (int i = 0; i < 2; i++) {
        D2D1_RECT_F t = i ? t2 : t1;
        bool sel = SB.timerTab == i;
        if (Hover(t)) g_cur->hand = true;
        if (Clicked(t)) SB.timerTab = i;
        Text(i ? L"Stopwatch" : L"Pomodoro", t, 13, sel ? T.primary : T.onLayer1, sel ? 600 : 450, 1);
        if (sel) Fill(R(t.left + 20, t.bottom - 3, t.right - t.left - 40, 3), 1.5f, T.primary);
    }
    float cx = (r.left + r.right) / 2, cy = (t1.bottom + r.bottom - 50) / 2 + 4;
    double now = NowMs();
    if (SB.timerTab == 0) {
        double len = (SB.pomoBreak ? C.breakMin : C.focusMin) * 60.0;
        double el = SB.pomoAcc + (SB.pomoRunning ? (now - SB.pomoStart) / 1000 : 0);
        if (el >= len) {  // phase finished: switch and keep going
            SB.pomoBreak = !SB.pomoBreak;
            SB.pomoAcc = 0;
            SB.pomoStart = now;
            el = 0;
            ShowMessage(SB.pomoBreak ? L"Focus done, take a break" : L"Break over, back to focus");
        }
        float rad = std::min(r.right - r.left, r.bottom - t1.bottom - 70) / 2 - 6;
        Ring(cx, cy, rad, float(el / len), T.secondaryContainer, T.primary, 8);
        Text(Hms(len - el), R(cx - rad, cy - 26, rad * 2, 40), 30, T.onLayer1, 500, 1);
        Text(SB.pomoBreak ? L"Break" : L"Focus", R(cx - rad, cy + 12, rad * 2, 20), 13, T.subtext, 450, 1);
        if (SB.pomoRunning) g_frameWanted = true;
    } else {
        double el = SB.swAcc + (SB.swRunning ? (now - SB.swStart) / 1000 : 0);
        Text(Hms(el, true), R(r.left, cy - 30, r.right - r.left, 50), 40, T.onLayer1, 500, 1);
        if (SB.swRunning) g_frameWanted = true;
    }
    bool running = SB.timerTab == 0 ? SB.pomoRunning : SB.swRunning;
    D2D1_RECT_F play = R(cx - 96, r.bottom - 46, 92, 40), reset = R(cx + 4, r.bottom - 46, 92, 40);
    if (Button(play, 20, running ? T.secondaryContainer : T.primary, running ? T.onSecondaryContainer : T.onPrimary)) {
        if (SB.timerTab == 0) {
            if (SB.pomoRunning) SB.pomoAcc += (now - SB.pomoStart) / 1000; else SB.pomoStart = now;
            SB.pomoRunning = !SB.pomoRunning;
        } else {
            if (SB.swRunning) SB.swAcc += (now - SB.swStart) / 1000; else SB.swStart = now;
            SB.swRunning = !SB.swRunning;
        }
    }
    Icon(running ? ic::pause : ic::play_arrow, play.left + 26, play.top + 20, 20, running ? T.onSecondaryContainer : T.onPrimary, true);
    Text(running ? L"Pause" : L"Start", R(play.left + 38, play.top, 50, 40), 13, running ? T.onSecondaryContainer : T.onPrimary, 500);
    if (Button(reset, 20, T.layer2, T.onLayer2)) {
        if (SB.timerTab == 0) { SB.pomoRunning = false; SB.pomoAcc = 0; SB.pomoBreak = false; }
        else { SB.swRunning = false; SB.swAcc = 0; }
    }
    Icon(ic::replay, reset.left + 26, reset.top + 20, 20, T.onLayer2);
    Text(L"Reset", R(reset.left + 38, reset.top, 50, 40), 13, T.onLayer2, 500);
}

void DrawBottomGroup(D2D1_RECT_F r) {
    Fill(r, 17, T.layer1);
    if (SB.collapsed) {
        D2D1_RECT_F b = R(r.left + 10, r.top + 10, 30, 30);
        if (Button(b, 15, Col{0, 0, 0, 0}, T.onLayer1)) SB.collapsed = false;
        Icon(ic::keyboard_arrow_up, b.left + 15, b.top + 15, 19, T.onLayer1);
        int n = RemainingTasks();
        Text(FormatTime(L"ddd, dd/MM", S.now) + Fmt(L"   •   %d task%s", n, n == 1 ? L"" : L"s"), R(b.right + 15, r.top, r.right - b.right - 25, r.bottom - r.top), 17, T.onLayer1);
        return;
    }
    // collapse button and nav rail
    D2D1_RECT_F cb = R(r.left + 10, r.top + 10, 30, 30);
    if (Button(cb, 15, Col{0, 0, 0, 0}, T.onLayer1)) SB.collapsed = true;
    Icon(ic::keyboard_arrow_down, cb.left + 15, cb.top + 15, 19, T.onLayer1);
    struct Tab { const wchar_t* icon; const wchar_t* name; } tabs[] = {{ic::calendar_month, L"Calendar"}, {ic::done_all, L"To Do"}, {ic::timer, L"Timer"}};
    float railW = 76, ty = (r.top + r.bottom) / 2 - 3 * 56 / 2.f + 10;
    for (int i = 0; i < 3; i++) {
        D2D1_RECT_F item = R(r.left + 10, ty + i * 56, railW, 54);
        bool sel = SB.tab == i;
        float pill = Animate(Key("rail", i), sel ? 1.f : 0.f, 300, kExprFast);
        D2D1_RECT_F ib = R(item.left + railW / 2 - 28 * std::max(0.f, pill), item.top, 56 * std::max(0.f, pill), 30);
        if (pill > 0.02f) Fill(ib, 15, T.secondaryContainer);
        if (Hover(item)) {
            g_cur->hand = true;
            if (!sel) Fill(R(item.left + railW / 2 - 28, item.top, 56, 30), 15, T.onLayer1.alpha(0.08f));
        }
        if (Clicked(item)) SB.tab = i;
        Icon(tabs[i].icon, item.left + railW / 2, item.top + 15, 22, sel ? T.onSecondaryContainer : T.onLayer1, sel);
        Text(tabs[i].name, R(item.left - 4, item.top + 30, railW + 8, 20), 13, T.onLayer1, sel ? 600 : 450, 1);
    }
    D2D1_RECT_F content = {r.left + 10 + railW + 14, r.top + 4, r.right - 12, r.bottom - 10};
    if (SB.tab == 0) DrawCalendar(content);
    else if (SB.tab == 1) DrawTodo(content);
    else DrawTimer(content);
}

// ---------------------------------------------------------------- the panel

void DrawSidebar(Surface& s) {
    bool open = S.sidebarOpen;
    float t = Animate(Key("sb-open"), open ? 1.f : 0.f, open ? 500.f : 200.f, open ? kExprDefault : kEmphAccel);
    if (!open && t <= 0.005f) {
        Hide(&s);
        return;
    }
    const float gap = 6, elev = 10, pad = 10;
    float W = C.sidebarWidth;
    float slide = (1 - t) * (W + elev + gap);
    G.dc->SetTransform(D2D1::Matrix3x2F::Translation(slide, 0));
    D2D1_RECT_F panel = R(elev, gap, W, s.H() - gap * 2);
    // shadow
    for (int i = 4; i >= 1; i--) Fill(R(panel.left - i, panel.top - i + 2, W + 2 * i, panel.bottom - panel.top + 2 * i), 19.f + i, T.shadow.alpha(0.05f));
    Fill(panel, 19, T.layer0);
    Stroke(panel, 19, T.layer0Border);
    float x = panel.left + pad, w = W - pad * 2, y = panel.top + pad + 5;

    // ---- header: uptime pill + system buttons
    std::wstring up = Uptime();
    float upW = TextW(up, 16) + 25 + 8 + 24;
    D2D1_RECT_F upr = R(x, y, upW, 40);
    Fill(upr, 20, T.layer1);
    WindowsLogo(upr.left + 12 + 12, y + 20, 18, T.onLayer0);
    Text(up, R(upr.left + 12 + 25 + 8, y, upW, 40), 16, T.onLayer0);
    D2D1_RECT_F sys = R(x + w - (4 * 40 + 8), y, 4 * 40 + 8, 48 - 8);
    Fill(sys, 20, T.layer1);
    SysButton(R(sys.left + 4, y, 40, 40), ic::edit, [] { OpenWindhawk(); });
    SysButton(R(sys.left + 44, y, 40, 40), ic::restart_alt, [] { RefreshTheme(); Work([] { PollNotes(); PollRadios(); PollBrightness(); PollMedia(); Notify(); }); });
    SysButton(R(sys.left + 84, y, 40, 40), ic::settings, [] { CloseSidebar(); OpenSettings(); });
    SysButton(R(sys.left + 124, y, 40, 40), ic::power_settings_new, [] { CloseSidebar(); OpenSession(); });
    y += 40 + pad;

    // ---- quick sliders
    bool hasBright = S.brightness >= 0;
    int sliders = 1 + (hasBright ? 1 : 0);
    float sh = 30, sliderCard = sliders * sh + (sliders - 1) * 8 + 8 + 18;
    D2D1_RECT_F sc = R(x, y, w, sliderCard);
    Fill(sc, 17, T.layer1);
    float sy = y + 4 + 9;
    if (hasBright) {
        QuickSlider(0, R(x + 12, sy, w - 24, sh), S.brightness / 100.f, ic::brightness_low, ic::light_mode,
                    [](float v) {
                        // shown at once (OSD and slider): the worker only writes it
                        S.brightness = (int)std::lround(v * 100);
                        SetBrightness(S.brightness);
                        ShowOsd(1);
                    });
        sy += sh + 8;
    }
    D2D1_RECT_F volRect = R(x + 12, sy, w - 24, sh);
    if (RightClicked(volRect)) {
        SB.devicesOpen = !SB.devicesOpen;
        if (SB.devicesOpen) RequestAudio(2);  // listed between frames
    }
    QuickSlider(1, volRect, g_audio.muted ? 0 : std::max(0.f, g_audio.volume), VolumeIcon(), ic::volume_up,
                [](float v) { RequestAudio(7,(LPARAM)std::lround(v*1000)); });
    y += sliderCard + pad;

    // ---- output devices (right-click on the volume slider): opens under the sliders, pushing the rest down
    {
        // the list is read between frames (WM_AUDIO_SWITCH) and refreshed each second while open
        const float rowH = 38;
        float listH = SB.devices.empty() ? rowH : SB.devices.size() * rowH;
        float full = 34 + listH + 8;
        float dt = Animate(Key("sb-devices"), SB.devicesOpen ? 1.f : 0.f, SB.devicesOpen ? 320.f : 200.f,
                           SB.devicesOpen ? kExprFast : kEmphAccel);
        dt = std::max(0.f, dt);
        if (dt > 0.005f) {
            D2D1_RECT_F card = R(x, y, w, full * std::min(dt, 1.f));
            G.dc->PushAxisAlignedClip(card, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
            Fill(R(x, y, w, full), 17, T.layer1);
            Text(L"Output device", R(x + 16, y + 6, w - 60, 26), 13, T.subtext, 600);
            D2D1_RECT_F close = R(x + w - 36, y + 5, 28, 28);
            if (Button(close, 14, Col{0, 0, 0, 0}, T.onLayer1)) SB.devicesOpen = false;
            Icon(ic::expand_less, close.left + 14, close.top + 14, 18, T.onLayer1);
            float ry = y + 34;
            if (SB.devices.empty()) Text(L"No output devices", R(x + 16, ry, w - 32, rowH), 13, T.subtext, 450);
            for (auto& d : SB.devices) {
                D2D1_RECT_F row = R(x + 6, ry, w - 12, rowH - 2);
                bool cur = d.current;
                if (Button(row, 12, cur ? T.secondaryContainer : Col{0, 0, 0, 0}, cur ? T.onSecondaryContainer : T.onLayer1) && !cur) {
                    for (auto& o : SB.devices) o.current = o.id == d.id;  // shown at once; switched between frames
                    RequestAudio(1, 0, d.id);
                }
                std::wstring low = d.name;
                for (auto& c : low) c = towlower(c);
                bool phones = low.find(L"head") != std::wstring::npos || low.find(L"kulakl") != std::wstring::npos ||
                              low.find(L"earbud") != std::wstring::npos || low.find(L"buds") != std::wstring::npos;
                Col ink = cur ? T.onSecondaryContainer : T.onLayer1;
                Icon(phones ? ic::headphones : ic::speaker, row.left + 20, row.top + (rowH - 2) / 2, 19, ink);
                Text(d.name, R(row.left + 40, row.top, row.right - row.left - 76, rowH - 2), 13, ink, cur ? 600 : 450);
                if (cur) Icon(ic::check, row.right - 18, row.top + (rowH - 2) / 2, 18, ink);
                ry += rowH;
            }
            G.dc->PopAxisAlignedClip();
            y += full * dt + pad * std::min(dt, 1.f);
        }
    }

    // ---- quick toggles (5 columns, 56 high cells)
    bool wifiOn = S.wifi == 1 || (S.wifi < 0 && S.wlan);
    std::vector<Toggle> toggles = {
        {S.wlan || S.wifi >= 0 ? (wifiOn ? ic::wifi : ic::wifi_off) : ic::lan, S.wlan ? L"Wi-Fi" : L"Internet",
         S.network.empty() ? (wifiOn ? L"Not connected" : L"Off") : S.network, wifiOn || S.online, 2,
         [] { ToggleRadio(true); }, [] { Launch(L"ms-settings:network"); }},
        {S.bluetooth == 1 ? ic::bluetooth : ic::bluetooth_disabled, L"Bluetooth", S.bluetooth == 1 ? L"On" : S.bluetooth == 0 ? L"Off" : L"Unavailable",
         S.bluetooth == 1, 2, [] { ToggleRadio(false); }, [] { Launch(L"ms-settings:bluetooth"); }},
        {g_audio.micMuted ? ic::mic_off : ic::mic, L"Mic", L"", !g_audio.micMuted, 1, [] { RequestAudio(4); }, [] { Launch(L"ms-settings:sound"); }},
        {ic::nightlight, L"Night Light", S.nightLight ? L"Active" : L"Inactive", S.nightLight, 2,
         [] { ApplyNightLight(!S.nightLight); }, [] { ApplyNightLight(!S.nightLight); }},
        {ic::coffee, L"Keep awake", L"", S.keepAwake, 1, [] { SetKeepAwake(!S.keepAwake); }, nullptr},
        {T.dark ? ic::dark_mode : ic::light_mode, L"Dark mode", L"", T.dark, 1, [] { ToggleDarkMode(); }, nullptr},
        {ic::colorize, L"Color picker", L"", false, 1, [] { CloseSidebar(); StartColorPicker(); }, nullptr},
    };
    const float tPad = 6, tSp = 6, cellH = 56;
    float cellW = (w - tPad * 2 - tSp * 4) / 5;
    std::vector<std::vector<int>> rows(1);
    int used = 0;
    for (size_t i = 0; i < toggles.size(); i++) {
        if (used + toggles[i].size > 5) { rows.emplace_back(); used = 0; }
        rows.back().push_back((int)i);
        used += toggles[i].size;
    }
    float tgH = rows.size() * cellH + (rows.size() - 1) * tSp + tPad * 2;
    Fill(R(x, y, w, tgH), 17, T.layer1);
    float ry = y + tPad;
    for (auto& row : rows) {
        float rx = x + tPad;
        for (int i : row) {
            float tw = cellW * toggles[i].size + tSp * (toggles[i].size - 1);
            DrawToggle(toggles[i], R(rx, ry, tw, cellH), i);
            rx += tw + tSp;
        }
        ry += cellH + tSp;
    }
    y += tgH + pad;

    // ---- bottom widget group and notifications fill the rest
    float bottomH = SB.collapsed ? 50.f : 350.f;
    float bh = Animate(Key("sb-bottom"), bottomH, 400, kExprDefault);
    D2D1_RECT_F bottom = R(x, panel.bottom - pad - bh, w, bh);
    DrawNotifications({x, y, x + w, bottom.top - pad});
    G.dc->PushAxisAlignedClip(bottom, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    DrawBottomGroup(bottom);
    G.dc->PopAxisAlignedClip();

    for (UINT k : s.in.keys)
        if (k == VK_ESCAPE) {
            if (SB.inputFocus) SB.inputFocus = false;
            else CloseSidebar();
        }
    if (s.in.click) SB.inputFocus = false;  // click outside the field
    G.dc->SetTransform(D2D1::Matrix3x2F::Identity());
}

// ============================================================================
// Session screen (ii SessionScreen)
// ============================================================================

Surface* g_session;
ComPtr<ID2D1Bitmap> g_sessionShot;  // what was on screen when the session screen opened

// Copy the monitor before covering it; drawn blurred under the buttons.
ComPtr<ID2D1Bitmap> CaptureMonitor(int mon) {
    ComPtr<ID2D1Bitmap> shot;
    RECT rc = g_mons[mon].rc;
    int w = rc.right - rc.left, h = rc.bottom - rc.top;
    HDC screen = GetDC(nullptr), mem = CreateCompatibleDC(screen);
    BITMAPINFO bi{};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB};
    void* bits = nullptr;
    HBITMAP hb = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (hb) {
        HGDIOBJ old = SelectObject(mem, hb);
        BitBlt(mem, 0, 0, w, h, screen, rc.left, rc.top, SRCCOPY | CAPTUREBLT);
        SelectObject(mem, old);
        for (int i = 0; i < w * h; i++) ((uint8_t*)bits)[i * 4 + 3] = 255;  // GDI leaves alpha empty
        D2D1_BITMAP_PROPERTIES bp{{DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED}, 96, 96};
        G.dc->CreateBitmap({UINT(w), UINT(h)}, bits, w * 4, bp, &shot);
        DeleteObject(hb);
    }
    DeleteDC(mem);
    ReleaseDC(nullptr, screen);
    return shot;
}

// Blurred copy of the screen under a dark scrim (session screen, overview).
void DrawBlurred(ID2D1Bitmap* shot, float amount, float scrim, float W, float H) {
    if (shot) {
        ComPtr<ID2D1Effect> blur;
        if (SUCCEEDED(G.dc->CreateEffect(CLSID_D2D1GaussianBlur, &blur))) {
            blur->SetInput(0, shot);
            blur->SetValue(D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION, 18.f * amount);
            blur->SetValue(D2D1_GAUSSIANBLUR_PROP_BORDER_MODE, D2D1_BORDER_MODE_HARD);
            auto old = G.dc->GetUnitMode();
            G.dc->SetUnitMode(D2D1_UNIT_MODE_PIXELS);
            G.dc->DrawImage(blur.Get());
            G.dc->SetUnitMode(old);
        }
    }
    Fill(R(0, 0, W, H), 0, Col{0, 0, 0, scrim});
}

void EnablePrivilege(const wchar_t* name) {
    HANDLE tok;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &tok)) return;
    TOKEN_PRIVILEGES tp{1};
    if (LookupPrivilegeValueW(nullptr, name, &tp.Privileges[0].Luid)) {
        tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
        AdjustTokenPrivileges(tok, FALSE, &tp, 0, nullptr, nullptr);
    }
    CloseHandle(tok);
}

void OpenSession() {
    if (!g_session) g_session = CreateSurface(Kind::Session, 0, false, true);
    if (!g_session) return;
    int mon = MonUnderCursor();
    g_session->mon = mon;
    if (!g_session->shown) g_sessionShot = CaptureMonitor(mon);
    S.sessionOpen = true;
    g_topSurface = g_session;
    SnapAnim(Key("session"), 0);
    Place(*g_session, g_mons[mon].rc, g_mons[mon].dpi, true);
}

void CloseSession() {
    S.sessionOpen = false;
    if (g_session) g_session->dirty = true;
}

void DrawSession(Surface& s) {
    float t = Animate(Key("session"), S.sessionOpen ? 1.f : 0.f, S.sessionOpen ? 350.f : 150.f, S.sessionOpen ? kEmphDecel : kEmphAccel);
    if (!S.sessionOpen && t <= 0.01f) {
        Hide(&s);
        g_topSurface = nullptr;
        g_sessionShot.Reset();
        return;
    }
    if (g_sessionShot) {
        // Blurred desktop under a dark scrim, fading in with the screen.
        ComPtr<ID2D1Effect> blur;
        if (SUCCEEDED(G.dc->CreateEffect(CLSID_D2D1GaussianBlur, &blur))) {
            blur->SetInput(0, g_sessionShot.Get());
            blur->SetValue(D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION, 18.f * t);
            blur->SetValue(D2D1_GAUSSIANBLUR_PROP_BORDER_MODE, D2D1_BORDER_MODE_HARD);
            auto old = G.dc->GetUnitMode();
            G.dc->SetUnitMode(D2D1_UNIT_MODE_PIXELS);
            G.dc->DrawImage(blur.Get());
            G.dc->SetUnitMode(old);
        }
    }
    Fill(R(0, 0, s.W(), s.H()), 0, Col{0, 0, 0, 0.45f * t});
    struct Act { const wchar_t* icon; const wchar_t* name; int id; } acts[] = {
        {ic::lock, L"Lock", 0}, {ic::bedtime, L"Sleep", 1}, {ic::logout, L"Logout", 2}, {ic::monitor, L"Task Manager", 3},
        {ic::power_settings_new, L"Shutdown", 4}, {ic::restart_alt, L"Reboot", 5}};
    const float bs = 120, sp = 15;
    float total = 6 * bs + 5 * sp;
    float x0 = (s.W() - total) / 2, y0 = s.H() / 2 - bs / 2 + (1 - t) * 30;
    ComPtr<ID2D1Layer> layer;
    G.dc->CreateLayer(&layer);
    G.dc->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE, D2D1::IdentityMatrix(), t), layer.Get());
    Text(L"Session", R(0, y0 - 90, s.W(), 40), 30, Col{1, 1, 1, 1}, 500, 1);
    Text(L"Esc or click anywhere to cancel", R(0, y0 - 50, s.W(), 24), 15, Col{1, 1, 1, 0.7f}, 450, 1);
    int chosen = -1;
    for (int i = 0; i < 6; i++) {
        D2D1_RECT_F r = R(x0 + i * (bs + sp), y0, bs, bs);
        bool hov = Hover(r);
        if (hov) g_cur->hand = true;
        float hv = Animate(Key("sess-h", i), hov ? 1.f : 0.f, 200, kEmphDecel);
        Fill(r, 23 + 20 * hv, Mix(T.primary, T.secondaryContainer, hv));
        Icon(acts[i].icon, (r.left + r.right) / 2, (r.top + r.bottom) / 2, 44, Mix(T.onPrimary, T.onSecondaryContainer, hv));
        if (hov) Text(acts[i].name, R(r.left - 20, r.bottom + 10, bs + 40, 24), 15, Col{1, 1, 1, 1}, 500, 1);
        if (Clicked(r)) chosen = acts[i].id;
    }
    G.dc->PopLayer();
    for (UINT k : s.in.keys)
        if (k == VK_ESCAPE) CloseSession();
    if (s.in.click || s.in.rclick) CloseSession();  // click outside the buttons
    if (chosen >= 0) {
        CloseSession();
        switch (chosen) {
            case 0: LockWorkStation(); break;
            case 1: EnablePrivilege(SE_SHUTDOWN_NAME); SetSuspendState(FALSE, FALSE, FALSE); break;
            case 2: ExitWindowsEx(EWX_LOGOFF, SHTDN_REASON_FLAG_PLANNED); break;
            case 3: Launch(L"taskmgr.exe"); break;
            case 4: EnablePrivilege(SE_SHUTDOWN_NAME); ExitWindowsEx(EWX_POWEROFF, SHTDN_REASON_FLAG_PLANNED); break;
            case 5: EnablePrivilege(SE_SHUTDOWN_NAME); ExitWindowsEx(EWX_REBOOT, SHTDN_REASON_FLAG_PLANNED); break;
        }
    }
}

void OnDeactivated(Kind k) {
    if (k == Kind::Sidebar && S.sidebarOpen) CloseSidebar();
    if (k == Kind::Session && S.sessionOpen) CloseSession();
    if (k == Kind::Overview && S.overviewOpen) CloseOverview();
    if (k == Kind::Picker && g_picker) Hide(g_picker);
}

// ============================================================================
// Overview (ii Overview): search, calculate or run, and the workspaces of this display
// ============================================================================

Surface* g_overview;
ComPtr<ID2D1Bitmap> g_overviewShot;

struct OvWindow { HWND hwnd; RECT rc; HTHUMBNAIL thumb = nullptr; ComPtr<ID2D1Bitmap> preview; };
struct OvWs { int idx, id; bool shown; std::vector<OvWindow> wins; };
std::vector<OvWs> g_ov;

struct AppEntry { std::wstring name, parsing, lower; };
std::vector<AppEntry> g_apps;
bool g_appsLoaded = false;

struct OverviewState {
    std::wstring query;
    int selected = 0, first = 0;
    float wheel = 0;
} OV;

void LaunchApp(AppEntry app) {
    Work([app] {
        // Desktop browsers can expose an opaque AppID. Prefer the registered
        // Start menu shortcut, including its working directory and arguments.
        if (app.name.find_first_of(L"\\/:*?\"<>|") == std::wstring::npos) {
            for (int folder : {CSIDL_PROGRAMS, CSIDL_COMMON_PROGRAMS}) {
                wchar_t path[MAX_PATH]{};
                if (FAILED(SHGetFolderPathW(nullptr, folder, nullptr, SHGFP_TYPE_CURRENT, path))) continue;
                auto link = std::wstring(path) + L"\\" + app.name + L".lnk";
                if (GetFileAttributesW(link.c_str()) == INVALID_FILE_ATTRIBUTES) continue;
                if ((INT_PTR)ShellExecuteW(nullptr, L"open", link.c_str(), nullptr, nullptr, SW_SHOWNORMAL) > 32) return;
            }
        }
        Launch(L"explorer.exe", L"\"shell:AppsFolder\\" + app.parsing + L"\"");
    });
}

// Right-click on an app in the search results: a menu in the shell's own style with Windows' commands for that app
// (open, open file location, run as administrator, uninstall, pin ...), read from the app's shell context menu so they
// are the same ones, in the system's language, as the Start menu's. Built and run outside drawing (WM_APP+332):
// a command may start a consent prompt or a window and must not run inside a frame.
struct AppMenuItem { UINT id; std::wstring text, verb; };
struct AppMenuState {
    bool open = false;
    D2D1_POINT_2F at{};
    std::vector<AppMenuItem> items;
    ComPtr<IContextMenu> cm;
    HMENU menu = nullptr;
} AM;
AppEntry g_menuApp;
HWND g_menuOwner = nullptr;
D2D1_POINT_2F g_menuAt{};

void CloseAppMenu() {
    AM.open = false;
    AM.items.clear();
    AM.cm.Reset();
    if (AM.menu) DestroyMenu(AM.menu);
    AM.menu = nullptr;
}

bool BuildAppMenu(const AppEntry& app) {
    CloseAppMenu();
    if (app.parsing.empty()) return false;
    static const GUID kBhidSFUIObject = {0x3981e225, 0xf559, 0x11d3, {0x8e, 0x3a, 0x00, 0xc0, 0x4f, 0x68, 0x37, 0xd5}};
    ComPtr<IShellItem> item;
    if (FAILED(SHCreateItemFromParsingName((L"shell:AppsFolder\\" + app.parsing).c_str(), nullptr, IID_PPV_ARGS(&item))))
        return false;
    if (FAILED(item->BindToHandler(nullptr, kBhidSFUIObject, IID_PPV_ARGS(&AM.cm)))) return false;
    AM.menu = CreatePopupMenu();
    if (!AM.menu || FAILED(AM.cm->QueryContextMenu(AM.menu, 0, 1, 0x7FFF, CMF_NORMAL))) { CloseAppMenu(); return false; }
    int n = GetMenuItemCount(AM.menu);
    for (int i = 0; i < n; i++) {
        wchar_t buf[256]{};
        MENUITEMINFOW mi{sizeof(mi)};
        mi.fMask = MIIM_FTYPE | MIIM_STATE | MIIM_ID | MIIM_SUBMENU | MIIM_STRING;
        mi.dwTypeData = buf;
        mi.cch = 255;
        if (!GetMenuItemInfoW(AM.menu, i, TRUE, &mi)) continue;
        if ((mi.fType & MFT_SEPARATOR) || mi.hSubMenu || (mi.fState & (MFS_DISABLED | MFS_GRAYED)) || !mi.wID) continue;
        std::wstring text;
        for (wchar_t* p = buf; *p && *p != L'\t'; p++) if (*p != L'&') text += *p;
        if (Trim(text).empty()) continue;
        wchar_t verb[128]{};
        if (FAILED(AM.cm->GetCommandString(mi.wID - 1, GCS_VERBW, nullptr, (LPSTR)verb, 127))) verb[0] = 0;
        if (Lower(verb) == L"link") continue;  // "create shortcut" (on the desktop) is left out
        AM.items.push_back({mi.wID, Trim(text), Lower(verb)});
    }
    // When Windows offers no uninstall for this app, ours opens Settings at the installed apps.
    bool hasUninstall = std::any_of(AM.items.begin(), AM.items.end(), [](const AppMenuItem& i) {
        auto t = Lower(i.text);
        return i.verb.find(L"uninstall") != std::wstring::npos || t.find(L"uninstall") != std::wstring::npos ||
               t.find(L"kald\x131r") != std::wstring::npos;
    });
    if (!hasUninstall) AM.items.push_back({0, L"Uninstall", L"uninstall"});
    AM.open = !AM.items.empty();
    if (!AM.open) CloseAppMenu();
    return AM.open;
}

void InvokeAppMenu(size_t index) {
    if (!AM.cm || index >= AM.items.size()) { CloseAppMenu(); return; }
    UINT id = AM.items[index].id;
    if (!id) {  // our own item: uninstall in Settings
        CloseAppMenu();
        CloseOverview();
        Launch(L"ms-settings:appsfeatures");
        return;
    }
    POINT pt;
    GetCursorPos(&pt);
    CMINVOKECOMMANDINFOEX ci{};
    ci.cbSize = sizeof(ci);
    ci.fMask = CMIC_MASK_UNICODE | CMIC_MASK_PTINVOKE | CMIC_MASK_ASYNCOK;
    ci.hwnd = g_menuOwner;
    ci.lpVerb = MAKEINTRESOURCEA(id - 1);
    ci.lpVerbW = MAKEINTRESOURCEW(id - 1);
    ci.nShow = SW_SHOWNORMAL;
    ci.ptInvoke = pt;
    auto cm = AM.cm;  // kept alive through the call
    CloseAppMenu();
    CloseOverview();
    cm->InvokeCommand((CMINVOKECOMMANDINFO*)&ci);
}

// wp 0: open the menu for g_menuApp at g_menuAt; wp 1: run item lp.
void OnAppMenu(WPARAM wp, LPARAM lp) {
    if (!S.overviewOpen) { CloseAppMenu(); return; }
    if (wp == 0) {
        if (BuildAppMenu(g_menuApp)) AM.at = g_menuAt;
    } else InvokeAppMenu((size_t)lp);
    DirtyAll();
}

const wchar_t* AppMenuIcon(const AppMenuItem& it) {
    auto has = [&](const wchar_t* s) { return it.verb.find(s) != std::wstring::npos; };
    if (has(L"runas")) return ic::lock;
    if (has(L"uninstall")) return ic::delete_;
    if (has(L"location") || has(L"containing") || has(L"openfolder")) return ic::open_with;
    if (has(L"pin")) return ic::keep;
    if (has(L"open")) return ic::open_in_new;
    return ic::apps;
}

D2D1_RECT_F AppMenuRect(Surface& s, D2D1_RECT_F* items) {
    const float w = 280, rowH = 40, pad = 6;
    float h = pad * 2 + AM.items.size() * rowH;
    float x = std::clamp(AM.at.x, 8.f, s.W() - w - 8), y = std::clamp(AM.at.y, 8.f, s.H() - h - 8);
    if (items)
        for (size_t i = 0; i < AM.items.size(); i++) items[i] = R(x + pad, y + pad + i * rowH, w - pad * 2, rowH);
    return R(x, y, w, h);
}

// Before the overview handles input: while the menu is open it takes clicks, Esc and typing.
void AppMenuInput(Surface& s) {
    if (!AM.open) return;
    auto& in = s.in;
    float z = s.zoom;
    std::vector<D2D1_RECT_F> rows(AM.items.size());
    D2D1_RECT_F box = AppMenuRect(s, rows.data());
    if (in.click) {
        in.click = false;
        bool hit = false;
        for (size_t i = 0; i < rows.size(); i++)
            if (In(rows[i], in.cx / z, in.cy / z)) { PostMessageW(g_msgWnd, WM_APP + 332, 1, (LPARAM)i); hit = true; }
        if (!hit) CloseAppMenu();
    }
    if (in.rclick) { in.rclick = false; if (!In(box, in.cx / z, in.cy / z)) CloseAppMenu(); }
    std::vector<UINT> rest;
    for (UINT k : in.keys) if (k == VK_ESCAPE) CloseAppMenu(); else rest.push_back(k);
    in.keys = rest;
    in.chars.clear();
}

// After the overview: drawn on top of everything.
void AppMenuDraw(Surface& s) {
    if (!AM.open) return;
    std::vector<D2D1_RECT_F> rows(AM.items.size());
    D2D1_RECT_F box = AppMenuRect(s, rows.data());
    float t = Animate(Key("app-menu"), 1.f, 180, kEmphDecel);
    ComPtr<ID2D1Layer> layer;
    G.dc->CreateLayer(&layer);
    G.dc->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                          D2D1::IdentityMatrix(), std::clamp(t, 0.f, 1.f)), layer.Get());
    for (int i = 3; i >= 1; i--)
        Fill(R(box.left - i, box.top - i + 2, box.right - box.left + 2 * i, box.bottom - box.top + 2 * i), 16.f + i, T.shadow.alpha(0.06f));
    Fill(box, 16, T.layer0);
    Stroke(box, 16, T.layer0Border);
    for (size_t i = 0; i < rows.size(); i++) {
        bool hov = Hover(rows[i]);
        if (hov) { s.hand = true; Fill(rows[i], 12, T.secondaryContainer); }
        Col ink = hov ? T.onSecondaryContainer : T.onLayer0;
        Icon(AppMenuIcon(AM.items[i]), rows[i].left + 20, (rows[i].top + rows[i].bottom) / 2, 18, ink);
        Text(AM.items[i].text, R(rows[i].left + 42, rows[i].top, rows[i].right - rows[i].left - 50, rows[i].bottom - rows[i].top), 14, ink, hov ? 550 : 450);
    }
    G.dc->PopLayer();
}


void LoadApps() {
    g_appsLoaded = true;
    ComPtr<IShellItem> folder;
    if (FAILED(SHGetKnownFolderItem(FOLDERID_AppsFolder, KF_FLAG_DEFAULT, nullptr, IID_PPV_ARGS(&folder)))) return;
    ComPtr<IEnumShellItems> items;
    if (FAILED(folder->BindToHandler(nullptr, BHID_EnumItems, IID_PPV_ARGS(&items)))) return;
    ComPtr<IShellItem> it;
    while (items->Next(1, &it, nullptr) == S_OK) {
        LPWSTR name = nullptr, parsing = nullptr;
        if (SUCCEEDED(it->GetDisplayName(SIGDN_NORMALDISPLAY, &name)) && SUCCEEDED(it->GetDisplayName(SIGDN_PARENTRELATIVEPARSING, &parsing))) {
            std::wstring n = name;
            if (Lower(n).find(L"uninstall") == std::wstring::npos) g_apps.push_back({n, parsing, Lower(n)});
        }
        CoTaskMemFree(name);
        CoTaskMemFree(parsing);
        it.Reset();
    }
    std::sort(g_apps.begin(), g_apps.end(), [](const AppEntry& a, const AppEntry& b) { return a.lower < b.lower; });
}

ComPtr<ID2D1Bitmap> PanelAppIcon(const NoteGroup& group) {
    auto key=L"notification:"+group.key;
    if (auto it=g_iconCache.find(key);it!=g_iconCache.end() && it->second) return it->second;
    ComPtr<ID2D1Bitmap> icon;
    // The Start menu icon first: for some packaged apps (WhatsApp) the listener's logo is a blank document.
    if (!group.aumid.empty()) icon=ShellItemIcon(L"shell:AppsFolder\\"+group.aumid,64);
    for(auto n:group.items) {
        if(icon) break;
        if(n->logo) icon=BitmapFromBytes(*n->logo,64);
    }
    if (!icon && !group.app.empty()) {
        if(!g_appsLoaded) LoadApps();
        auto name=Lower(group.app);
        for(auto& app:g_apps) if(app.lower==name) {
            icon=ShellItemIcon(L"shell:AppsFolder\\"+app.parsing,64);
            if(icon) break;
        }
    }
    if(icon) g_iconCache[key]=icon;
    return icon;
}



// Small calculator: + - * / ^ % and parentheses.
struct Calc {
    const wchar_t* p;
    bool ok = true;
    unsigned depth = 0;
    void ws() { while (*p == L' ') p++; }
    double num() {
        ws();
        if (*p == L'(') { if (++depth > 64) { ok=false; return 0; } p++; double v = expr(); --depth; ws(); if (*p == L')') p++; else ok = false; return v; }
        if (*p == L'-') { if (++depth > 64) { ok=false; return 0; } p++; double v = -num(); --depth; return v; }
        wchar_t* e;
        double v = wcstod(p, &e);
        if (e == p) ok = false;
        p = e;
        return v;
    }
    double pow_() { double v = num(); ws(); if (*p == L'^') { if (++depth > 64) { ok=false; return 0; } p++; v = std::pow(v, pow_()); --depth; } return v; }
    double term() {
        double v = pow_();
        for (ws(); *p == L'*' || *p == L'/' || *p == L'%'; ws()) {
            wchar_t o = *p++;
            double r = pow_();
            v = o == L'*' ? v * r : o == L'/' ? v / r : std::fmod(v, r);
        }
        return v;
    }
    double expr() {
        double v = term();
        for (ws(); *p == L'+' || *p == L'-'; ws()) { wchar_t o = *p++; double r = term(); v = o == L'+' ? v + r : v - r; }
        return v;
    }
};

bool Calculate(const std::wstring& s, std::wstring& out) {
    if (s.find_first_of(L"0123456789") == std::wstring::npos || s.find_first_of(L"+-*/^%") == std::wstring::npos) return false;
    Calc c{s.c_str()};
    double v = c.expr();
    c.ws();
    if (!c.ok || *c.p || !std::isfinite(v)) return false;
    out = Fmt(L"%.10g", v);
    return true;
}

// ---------------------------------------------------------------- clipboard history (the bar's clipboard panel)
// Kept in memory only, never on disk (copied passwords stay private): the last 30 entries, pinned ones on top of that.
// Copies that password managers mark (ExcludeClipboardContentFromMonitorProcessing, Clipboard Viewer Ignore,
// CanIncludeInClipboardHistory = 0) are left out, as in Windows' own history.
struct ClipItem {
    int id = 0;
    std::wstring text;
    std::vector<uint8_t> dib;  // CF_DIB of an image
    ComPtr<ID2D1Bitmap> thumb;
    bool pinned = false;
};
std::vector<ClipItem> g_clips;
int g_clipSeq = 0;
float g_clipScroll = 0;
constexpr UINT_PTR TIMER_CLIP_RETRY = 40, TIMER_CLIP_PASTE = 41;
bool listeningForClips = false;
void SyncClipListener(bool enable) {
    if (enable && !listeningForClips) listeningForClips = !!AddClipboardFormatListener(g_msgWnd);
    if (!enable) {
        if (listeningForClips) RemoveClipboardFormatListener(g_msgWnd);
        listeningForClips = false;
        KillTimer(g_msgWnd, TIMER_CLIP_RETRY);
        KillTimer(g_msgWnd, TIMER_CLIP_PASTE);
        g_clips.clear();
    }
}
void ReadClipboard() {
    if (!listeningForClips || !C.showClipboard) return;
    static UINT exclude = RegisterClipboardFormatW(L"ExcludeClipboardContentFromMonitorProcessing");
    static UINT viewerIgnore = RegisterClipboardFormatW(L"Clipboard Viewer Ignore");
    static UINT canInclude = RegisterClipboardFormatW(L"CanIncludeInClipboardHistory");
    if (IsClipboardFormatAvailable(exclude) || IsClipboardFormatAvailable(viewerIgnore)) return;
    if (!OpenClipboard(g_msgWnd)) {  // the app that copied may still hold it
        SetTimer(g_msgWnd, TIMER_CLIP_RETRY, 80, nullptr);
        return;
    }
    bool allowed = true;
    if (IsClipboardFormatAvailable(canInclude))
        if (HANDLE h = GetClipboardData(canInclude); h && GlobalSize(h) >= sizeof(DWORD))
            if (auto* p = (const DWORD*)GlobalLock(h)) { allowed = *p != 0; GlobalUnlock(h); }
    ClipItem item;
    if (allowed) {
        if (IsClipboardFormatAvailable(CF_UNICODETEXT)) {
            if (HANDLE h = GetClipboardData(CF_UNICODETEXT))
                if (auto* p = (const wchar_t*)GlobalLock(h)) {
                    size_t n = wcsnlen(p, GlobalSize(h) / sizeof(wchar_t));
                try { item.text.assign(p, std::min<size_t>(n, 200000)); } catch (const std::bad_alloc&) {}
                    GlobalUnlock(h);
                }
        } else if (IsClipboardFormatAvailable(CF_DIB)) {
            if (HANDLE h = GetClipboardData(CF_DIB)) {
                SIZE_T n = GlobalSize(h);
                if (n > sizeof(BITMAPINFOHEADER) && n <= (16u << 20))
                if (auto* p = (const uint8_t*)GlobalLock(h)) {
                    try { item.dib.assign(p, p + n); } catch (const std::bad_alloc&) {}
                    GlobalUnlock(h);
                }
            }
        }
    }
    CloseClipboard();
    if (item.dib.empty() && item.text.empty()) return;
    // the same thing copied again moves to the top and keeps its pin
    for (auto it = g_clips.begin(); it != g_clips.end(); ++it)
        if (item.dib.empty() ? it->text == item.text : it->dib == item.dib) {
            item.pinned = it->pinned;
            item.thumb = it->thumb;
            g_clips.erase(it);
            break;
        }
    item.id = ++g_clipSeq;
    auto bytes = [](const ClipItem& c) { return c.dib.size() + c.text.size() * sizeof(wchar_t); };
    size_t total = bytes(item);
    for (auto& c : g_clips) total += bytes(c);
    while (total > (48u << 20) || g_clips.size() >= 60) {
        auto it = std::find_if(g_clips.rbegin(), g_clips.rend(), [](auto& c){ return !c.pinned; });
        if (it == g_clips.rend()) return;
        total -= bytes(*it);
        g_clips.erase(std::prev(it.base()));
    }
    try { g_clips.insert(g_clips.begin(), std::move(item)); }
    catch (const std::bad_alloc&) { return; }
    size_t kept = 0;
    std::erase_if(g_clips, [&](auto& c) { return !c.pinned && ++kept > 30; });
    if (S.popKind == PopKind::Clipboard && g_popup) g_popup->dirty = true;
}

// A picture for the list: the DIB with a file header in front is a .bmp that WIC reads.
ComPtr<ID2D1Bitmap> ClipThumb(ClipItem& item) {
    if (item.thumb || item.dib.size() < sizeof(BITMAPINFOHEADER)) return item.thumb;
    auto* bih = (const BITMAPINFOHEADER*)item.dib.data();
    DWORD off = bih->biSize;
    if (bih->biCompression == BI_BITFIELDS && bih->biSize == sizeof(BITMAPINFOHEADER)) off += 12;
    DWORD colors = bih->biClrUsed ? bih->biClrUsed : (bih->biBitCount <= 8 ? 1u << bih->biBitCount : 0);
    off += colors * 4;
    std::vector<uint8_t> file;
    try { file.resize(14 + item.dib.size()); } catch (const std::bad_alloc&) { return {}; }
    BITMAPFILEHEADER fh{};
    fh.bfType = 0x4D42;
    fh.bfSize = (DWORD)file.size();
    fh.bfOffBits = 14 + off;
    memcpy(file.data(), &fh, 14);
    memcpy(file.data() + 14, item.dib.data(), item.dib.size());
    item.thumb = BitmapFromBytes(file, 400);
    return item.thumb;
}

// Puts an entry back on the clipboard and pastes it into the window in front (the panel never takes the focus).
void ClipPaste(int id) {
    auto it = std::find_if(g_clips.begin(), g_clips.end(), [id](const ClipItem& c) { return c.id == id; });
    if (it == g_clips.end() || !OpenClipboard(g_msgWnd)) return;
    EmptyClipboard();
    const void* data = it->dib.empty() ? (const void*)it->text.c_str() : (const void*)it->dib.data();
    size_t size = it->dib.empty() ? (it->text.size() + 1) * sizeof(wchar_t) : it->dib.size();
    if (HGLOBAL g = GlobalAlloc(GMEM_MOVEABLE, size)) {
        memcpy(GlobalLock(g), data, size);
        GlobalUnlock(g);
        if (!SetClipboardData(it->dib.empty() ? CF_UNICODETEXT : CF_DIB, g)) GlobalFree(g);
    }
    CloseClipboard();
    S.popPinned = false;
    S.popClosing = true;
    SetTimer(g_msgWnd, TIMER_CLIP_PASTE, 60, nullptr);
}

void OnClipTimer(UINT_PTR id) {
    KillTimer(g_msgWnd, id);
    if (id == TIMER_CLIP_RETRY) ReadClipboard();
    else if (id == TIMER_CLIP_PASTE) {
        HWND fg = GetForegroundWindow();
        if (fg && !IsOurWindow(fg)) SendKeys({VK_CONTROL, 'V'});
    }
}

void DrawClipboardPanel(D2D1_RECT_F box) {
    Fill(box, 23, T.layer0);
    Stroke(box, 23, T.layer0Border);
    const float pad = 14;
    float x = box.left + pad, w = box.right - box.left - 2 * pad, y = box.top + pad;
    Icon(ic::content_paste, x + 12, y + 16, 20, T.primary);
    Text(L"Clipboard", R(x + 32, y, 200, 32), 16, T.onLayer0, 600);
    bool unpinned = std::any_of(g_clips.begin(), g_clips.end(), [](const ClipItem& c) { return !c.pinned; });
    if (unpinned) {
        D2D1_RECT_F clear = R(box.right - pad - 34, y, 34, 32);
        if (Button(clear, 16, Col{0, 0, 0, 0}, T.onLayer0))
            std::erase_if(g_clips, [](const ClipItem& c) { return !c.pinned; });
        Icon(ic::delete_sweep, (clear.left + clear.right) / 2, y + 16, 20, T.onLayer0);
    }
    y += 42;
    D2D1_RECT_F list = {box.left + pad - 4, y, box.right - pad + 4, box.bottom - pad};
    if (g_clips.empty()) {
        float cy = (list.top + list.bottom) / 2;
        Icon(ic::content_paste, (list.left + list.right) / 2, cy - 30, 48, T.outlineVariant);
        Text(L"Copied text and images show up here", R(list.left, cy + 6, list.right - list.left, 22), 14, T.outline, 450, 1);
        Text(L"Kept only while the shell runs", R(list.left, cy + 28, list.right - list.left, 20), 12, T.outline, 450, 1);
        return;
    }
    float rowW = list.right - list.left - 8;
    auto rowH = [&](const ClipItem& c) {
        if (!c.dib.empty()) return 118.f;
        return std::clamp(TextH(c.text.substr(0, 400), 13, 450, rowW - 60), 18.f, 54.f) + 22;
    };
    float total = 0;
    for (auto& c : g_clips) total += rowH(c) + 6;
    float maxScroll = std::max(0.f, total - (list.bottom - list.top));
    g_clipScroll = std::clamp(g_clipScroll - WheelIn(list) * 60, 0.f, maxScroll);
    float sy = Animate(Key("clip-scroll"), g_clipScroll, 200, kEmphDecel);
    ScrollThumb({list.left, list.top + 4, list.right - 4, list.bottom - 4}, sy, maxScroll);
    G.dc->PushAxisAlignedClip(list, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    int paste = 0, remove = 0, pin = 0;
    float off = 0;
    for (auto& c : g_clips) {
        float h = rowH(c);
        // entries glide to their new place when one comes in or goes
        float top = list.top - sy + Animate(Key("clip-y", c.id), off, 260, kEmphDecel);
        off += h + 6;
        if (top > list.bottom || top + h < list.top) continue;
        D2D1_RECT_F row = R(list.left + 4, top, rowW, h);
        bool hov = Hover(row);
        if (hov) g_cur->hand = true;
        Fill(row, 14, hov ? T.layer2 : T.layer1);
        if (c.pinned) Fill(R(row.left, row.top + 10, 3, h - 20), 1.5f, T.primary);
        D2D1_RECT_F content = R(row.left + 12, row.top + 10, rowW - 64, h - 20);
        if (!c.dib.empty()) {
            if (auto b = ClipThumb(c)) Image(b.Get(), content, 8, 1, false);
            else Icon(ic::wallpaper, content.left + 20, (content.top + content.bottom) / 2, 24, T.subtext);
        } else {
            std::wstring shown = c.text.substr(0, 400);
            for (auto& ch : shown) if (ch == L'\r' || ch == L'\t') ch = L' ';
            Text(shown, content, 13, T.onLayer1, 450, 0, true);
        }
        // pin and remove: on hover, the pin also while pinned
        D2D1_RECT_F pr = R(row.right - 52, row.top + 6, 24, 24), xr = R(row.right - 28, row.top + 6, 24, 24);
        if (hov || c.pinned) {
            if (Button(pr, 12, Col{0, 0, 0, 0}, T.onLayer1)) pin = c.id;
            Icon(ic::keep, (pr.left + pr.right) / 2, pr.top + 12, 15, c.pinned ? T.primary : T.subtext, c.pinned);
        }
        if (hov) {
            if (Button(xr, 12, Col{0, 0, 0, 0}, T.onLayer1)) remove = c.id;
            Icon(ic::close, (xr.left + xr.right) / 2, xr.top + 12, 15, T.subtext);
        }
        if (MiddleClicked(row)) remove = c.id;
        if (Clicked(row)) paste = c.id;
    }
    G.dc->PopAxisAlignedClip();
    if (pin)
        for (auto& c : g_clips) if (c.id == pin) c.pinned = !c.pinned;
    if (remove) std::erase_if(g_clips, [remove](const ClipItem& c) { return c.id == remove; });
    if (paste) ClipPaste(paste);
}

// ---------------------------------------------------------------- calculator (the bar's calculator panel)
// The expression is kept with + - * / and shown with the usual signs. Keys work while the panel has the focus
// (a click in it gives it the focus); the result can be copied with a click on it.
struct CalcPad {
    std::wstring expr, last;  // last: the expression that gave the result now shown
    bool done = false;
} CP;

bool CalcEval(const std::wstring& e, std::wstring& out) {
    if (e.empty()) return false;
    Calc c{e.c_str()};
    double v = c.expr();
    c.ws();
    if (!c.ok || *c.p || !std::isfinite(v)) return false;
    out = Fmt(L"%.12g", v);
    return true;
}
std::wstring CalcShow(std::wstring s) {
    std::wstring out;
    for (wchar_t ch : s) out += ch == L'*' ? std::wstring(L"×") : ch == L'/' ? std::wstring(L"÷") : ch == L'-' ? std::wstring(L"−") : std::wstring(1, ch);
    return out;
}
bool CalcOp(wchar_t ch) { return ch == L'+' || ch == L'-' || ch == L'*' || ch == L'/'; }
// Start of the number at the end of the expression.
size_t CalcLastNumber(const std::wstring& e) {
    size_t i = e.size();
    while (i > 0 && (iswdigit(e[i - 1]) || e[i - 1] == L'.')) i--;
    return i;
}
void CalcKey(wchar_t k) {
    auto& e = CP.expr;
    if (iswdigit(k) || k == L'.') {
        if (CP.done) e.clear();
        CP.done = false;
        if (k == L'.') {
            std::wstring num = e.substr(CalcLastNumber(e));
            if (num.find(L'.') != std::wstring::npos) return;
            if (num.empty()) e += L'0';
        }
        e += k;
    } else if (CalcOp(k)) {
        CP.done = false;
        if (e.empty() && k != L'-') e = L"0";
        if (!e.empty() && CalcOp(e.back())) e.back() = k;
        else e += k;
    } else if (k == L'(' || k == L')') {
        if (CP.done) { e.clear(); CP.done = false; }
        e += k;
    } else if (k == L'=') {
        std::wstring r;
        if (CalcEval(e, r)) { CP.last = e; e = r; CP.done = true; }
    } else if (k == L'C') {
        e.clear();
        CP.last.clear();
        CP.done = false;
    } else if (k == L'B') {
        if (CP.done) { e.clear(); CP.done = false; }
        else if (!e.empty()) e.pop_back();
    } else if (k == L'%' || k == L'N') {  // percent of the last number; N: its sign
        size_t i = CalcLastNumber(e);
        if (i == e.size()) return;
        if (k == L'%') {
            std::wstring r;
            if (CalcEval(e.substr(i) + L"/100", r)) e = e.substr(0, i) + r;
        } else if (i > 0 && e[i - 1] == L'-' && (i == 1 || CalcOp(e[i - 2]) || e[i - 2] == L'(')) e.erase(i - 1, 1);
        else e.insert(i, L"-");
        CP.done = false;
    }
}

void DrawCalculatorPanel(D2D1_RECT_F box) {
    Fill(box, 23, T.layer0);
    Stroke(box, 23, T.layer0Border);
    const float pad = 14;
    float x = box.left + pad, w = box.right - box.left - 2 * pad, y = box.top + pad;
    // keyboard (when the panel has the focus)
    for (wchar_t ch : g_cur->in.chars) {
        if (iswdigit(ch) || ch == L'.' || ch == L'+' || ch == L'-' || ch == L'*' || ch == L'/' || ch == L'(' || ch == L')' || ch == L'%') CalcKey(ch);
        else if (ch == L',') CalcKey(L'.');
        else if (ch == L'=' || ch == 13) CalcKey(L'=');
        else if (ch == 8) CalcKey(L'B');
        else if (ch == 27) { S.popPinned = false; S.popClosing = true; }
    }
    g_cur->in.chars.clear();
    for (UINT k : g_cur->in.keys) if (k == VK_DELETE) CalcKey(L'C');
    // display: the expression above, the value below (live while typing)
    D2D1_RECT_F disp = R(x, y, w, 96);
    Fill(disp, 18, T.layer1);
    std::wstring live;
    bool hasLive = !CP.done && CalcEval(CP.expr, live) && live != CP.expr;
    std::wstring small = CP.done ? CalcShow(CP.last) + L" =" : CalcShow(CP.expr);
    std::wstring big = CP.done ? CP.expr : hasLive ? live : (CP.expr.empty() ? L"0" : CalcShow(CP.expr));
    Text(small, R(disp.left + 14, disp.top + 8, disp.right - disp.left - 28, 26), 14, T.subtext, 450, 2);
    float size = 34;
    while (size > 18 && TextW(big, size, 500) > disp.right - disp.left - 28) size -= 2;
    float pop = Animate(Key("calc-done"), CP.done ? 1.f : 0.f, 260, kExprFast);
    Text(big, R(disp.left + 14, disp.top + 36, disp.right - disp.left - 28, 52), size,
         Mix(T.primary, T.onLayer1, std::clamp(pop, 0.f, 1.f)), 500, 2);
    if (Hover(disp)) g_cur->hand = true;
    if (Clicked(disp) && (CP.done || hasLive)) { CopyText(big); ShowMessage(L"Copied " + big); }
    y += 96 + 12;
    // keypad
    struct K { const wchar_t* label; wchar_t key; int kind; };  // kind: 0 digit, 1 operator, 2 function, 3 equals
    static const K keys[] = {
        {L"C", L'C', 2}, {L"⌫", L'B', 2}, {L"%", L'%', 2}, {L"÷", L'/', 1},
        {L"7", L'7', 0}, {L"8", L'8', 0}, {L"9", L'9', 0}, {L"×", L'*', 1},
        {L"4", L'4', 0}, {L"5", L'5', 0}, {L"6", L'6', 0}, {L"−", L'-', 1},
        {L"1", L'1', 0}, {L"2", L'2', 0}, {L"3", L'3', 0}, {L"+", L'+', 1},
        {L"±", L'N', 2}, {L"0", L'0', 0}, {L".", L'.', 0}, {L"=", L'=', 3}};
    float gap = 8, kw = (w - 3 * gap) / 4, kh = (box.bottom - pad - y - 4 * gap) / 5;
    for (int i = 0; i < 20; i++) {
        auto& k = keys[i];
        D2D1_RECT_F r = R(x + (i % 4) * (kw + gap), y + (i / 4) * (kh + gap), kw, kh);
        Col bg = k.kind == 3 ? T.primary : k.kind == 1 ? T.secondaryContainer : k.kind == 2 ? T.layer3 : T.layer2;
        Col fg = k.kind == 3 ? T.onPrimary : k.kind == 1 ? T.onSecondaryContainer : T.onLayer2;
        // a pressed key rounds into a pill for a moment
        bool down = g_cur->in.down && In(r, g_cur->in.px / g_cur->zoom, g_cur->in.py / g_cur->zoom);
        float press = std::clamp(Animate(Key("calc-key", i), down ? 1.f : 0.f, down ? 90.f : 280.f, kExprFast), 0.f, 1.f);
        if (Button(r, 12 + (kh / 2 - 12) * press, bg, fg)) CalcKey(k.key);
        Text(k.label, r, k.kind == 0 ? 20 : 19, fg, k.kind == 0 ? 500 : 600, 1);
    }
}

void ClearThumbs() {
    for (auto& w : g_ov)
        for (auto& x : w.wins)
            if (x.thumb) DwmUnregisterThumbnail(x.thumb);
    g_ov.clear();
}

// Both threads live in the tool. Keep preview pixels private to this process.
std::mutex previewLock;
HWND previewSource{};
using PreviewPixels = std::vector<uint32_t>;
std::shared_ptr<PreviewPixels> previewResult;
ComPtr<ID2D1Bitmap> TilingPreview(int ws, int j, HWND h) {
    if (Ask(10, ws, j) != 1) return {};
    std::shared_ptr<PreviewPixels> pixels;
    {
        std::lock_guard lock(previewLock);
        if (previewSource != h) return {};
        pixels = std::move(previewResult);
        previewSource = nullptr;
    }
    if (!pixels) return {};
    ComPtr<ID2D1Bitmap> b;
    D2D1_BITMAP_PROPERTIES bp{{DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED}, 96, 96};
    G.dc->CreateBitmap({320, 180}, pixels->data(), 320 * 4, bp, &b);
    return b;
}

void LoadOverviewData(int mon) {
    ClearThumbs();
    PollTiling();
    for (auto& w : g_tiling.ws) {
        if (w.mon != mon) continue;
        OvWs o{w.idx, w.id, w.shown, {}};
        for (int j = 0; j < (int)w.wins.size(); j++) {
            HWND h = w.wins[j];
            LRESULT pos = Ask(8, w.idx, j), size = Ask(9, w.idx, j);
            RECT rc{(short)LOWORD(pos), (short)HIWORD(pos), 0, 0};
            rc.right = rc.left + LOWORD(size);
            rc.bottom = rc.top + HIWORD(size);
            if (w.shown && IsWindowVisible(h)) GetWindowRect(h, &rc);
            OvWindow ow{h, rc};
            if (w.shown && IsWindowVisible(h)) DwmRegisterThumbnail(g_overview->hwnd, h, &ow.thumb);
            else ow.preview = TilingPreview(w.idx, j, h);
            o.wins.push_back(std::move(ow));
        }
        g_ov.push_back(std::move(o));
    }
    std::sort(g_ov.begin(), g_ov.end(), [](const OvWs& a, const OvWs& b) { return a.id < b.id; });
}

void CloseOverview() {
    CloseAppMenu();
    if (!S.overviewOpen) return;
    S.overviewOpen = false;
    // RenderSurface replaces dirty at the end of a frame. Keep the close
    // animation alive even when activation happened inside DrawOverview.
    g_frameWanted = true;
    for (auto& w : g_ov)
        for (auto& x : w.wins)
            if (x.thumb) { DwmUnregisterThumbnail(x.thumb); x.thumb = nullptr; }
    if (g_overview) g_overview->dirty = true;
    DirtyBars();
}

void ToggleOverview(int mon) {
    if (S.overviewOpen) { CloseOverview(); return; }
    if (!g_overview) g_overview = CreateSurface(Kind::Overview, mon, false, true);
    if (!g_overview || mon >= (int)g_mons.size()) return;
    if (!g_appsLoaded) LoadApps();
    g_overview->mon = mon;
    g_overviewShot = C.overviewBlur ? CaptureMonitor(mon) : nullptr;
    S.overviewOpen = true;
    S.overviewMon = mon;
    OV.query.clear();
    OV.selected = OV.first = 0;
    OV.wheel = 0;
    SnapAnim(Key("ov"), 0);
    Place(*g_overview, g_mons[mon].rc, g_mons[mon].dpi, true);
    g_topSurface = g_overview;
    LoadOverviewData(mon);
    DirtyBars();
}

void Run(const std::wstring& text) {
    std::wstring t = Trim(text), file = t, args;
    if (!t.empty() && t[0] == L'"') {
        size_t e = t.find(L'"', 1);
        file = t.substr(1, e == std::wstring::npos ? std::wstring::npos : e - 1);
        if (e != std::wstring::npos) args = Trim(t.substr(e + 1));
    } else if (size_t sp = t.find(L' '); sp != std::wstring::npos && t.find(L"://") == std::wstring::npos) {
        file = t.substr(0, sp);
        args = Trim(t.substr(sp + 1));
    }
    Launch(file, args);
}

void DrawOverview(Surface& s) {
    bool open = S.overviewOpen;
    float t = Animate(Key("ov"), open ? 1.f : 0.f, open ? 350.f : 150.f, open ? kEmphDecel : kEmphAccel);
    if (!open && t <= 0.01f) {
        Hide(&s);
        ClearThumbs();
        g_overviewShot.Reset();
        if (g_topSurface == &s) g_topSurface = nullptr;
        return;
    }
    float W = s.W(), H = s.H(), sc = s.S();
    if (g_overviewShot) DrawBlurred(g_overviewShot.Get(), t, 0.35f * t, W, H);
    else Fill(R(0, 0, W, H), 0, Col{0, 0, 0, 0.45f * t});
    float slide = (1 - t) * -20;
    AppMenuInput(s);  // an open app menu takes the clicks, Esc and typing first

    // keyboard: everything typed goes to the search field
    std::wstring typedBefore = OV.query;
    EditInput(OV.query, s.in);  // Enter and Esc stay in s.in.keys for the list below
    if (OV.query != typedBefore) { OV.selected = 0; OV.first = 0; OV.wheel = 0; }

    // search bar
    float barTop = BarInset() + 10 + slide;
    float sw = OV.query.empty() ? 360.f : 560.f;
    float swA = Animate(Key("ov-sw"), sw, 300, kExprFast);
    D2D1_RECT_F sb = R((W - swA) / 2, barTop, swA, 52);
    Fill(sb, 26, T.layer0);
    Stroke(sb, 26, T.layer0Border);
    Icon(ic::search, sb.left + 30, sb.top + 26, 22, T.onLayer0);
    bool empty = OV.query.empty();
    EditDraw(OV.query, R(sb.left + 54, sb.top, swA - 70, 52), 15, T.onLayer0, true, L"Search, calculate or run", T.subtext);
    Clicked(sb);  // a click in the field keeps the overview open
    g_frameWanted = true;

    bool enter = false, esc = false;
    for (UINT k : s.in.keys) {
        if (k == VK_RETURN) enter = true;
        if (k == VK_ESCAPE) esc = true;
        if (k == VK_DOWN) OV.selected++;
        if (k == VK_UP) OV.selected = std::max(0, OV.selected - 1);
    }

    if (!empty) {
        // results: calculator, apps, run
        struct Res { const wchar_t* icon; std::wstring title, sub; std::function<void()> act; ComPtr<ID2D1Bitmap> img; };
        std::vector<Res> res;
        std::wstring calc;
        if (Calculate(OV.query, calc)) res.push_back({ic::calculate, calc, L"Copy result", [calc] { CopyText(calc); }});
        std::wstring q = Lower(Trim(OV.query));
        std::vector<const AppEntry*> starts, contains;
        for (auto& a : g_apps) {
            size_t f = a.lower.find(q);
            if (f == 0) starts.push_back(&a);
            else if (f != std::wstring::npos) contains.push_back(&a);
        }
        starts.insert(starts.end(), contains.begin(), contains.end());
        for (size_t i = 0; i < starts.size(); i++) {
            const AppEntry* a = starts[i];
            res.push_back({ic::apps,a->name,L"Application",[a]{LaunchApp(*a);}});
        }
        std::wstring query = OV.query;
        res.push_back({ic::terminal, OV.query, L"Run command", [query] { Run(query); }});
        OV.selected = std::clamp(OV.selected, 0, (int)res.size() - 1);
        int rows = std::min((int)res.size(),std::clamp(int((H-sb.bottom-42)/56),1,8));
        int last = int(res.size())-rows;
        OV.first = std::clamp(OV.first,0,last);
        OV.first = std::clamp(OV.first,OV.selected-rows+1,OV.selected);
        D2D1_RECT_F list = R(sb.left,sb.bottom+10,swA,rows*56.f+12);
        OV.wheel -= 3*WheelIn({sb.left,sb.top,sb.right,list.bottom});
        int step = int(OV.wheel);
        OV.wheel -= step;
        if (step) {
            OV.first = std::clamp(OV.first+step,0,last);
            OV.selected = std::clamp(OV.selected,OV.first,OV.first+rows-1);
        }
        Fill(list, 23, T.layer0);
        Stroke(list, 23, T.layer0Border);
        ScrollThumb({list.left,list.top+10,list.right-11,list.bottom-10},OV.first*56.f,last*56.f);
        int base = int(res.size())-int(starts.size())-1;
        for (int i=OV.first; i<OV.first+rows; ++i) {
            if (i>=base && i<base+(int)starts.size() && !starts[i-base]->parsing.empty())
                res[i].img = ShellItemIcon(L"shell:AppsFolder\\"+starts[i-base]->parsing,48);
            auto row = R(list.left+6,list.top+6+(i-OV.first)*56.f,swA-(last?20:12),56);
            bool sel = (int)i == OV.selected, hov = Hover(row);
            if (hov) s.hand = true;
            if (sel || hov) Fill(row, 18, sel ? T.secondaryContainer : T.onLayer0.alpha(0.06f));
            if (res[i].img) Image(res[i].img.Get(), R(row.left + 14, row.top + 12, 32, 32), 0, 1, false);
            else Icon(res[i].icon, row.left + 30, row.top + 28, 24, sel ? T.onSecondaryContainer : T.onLayer0);
            Text(res[i].title, R(row.left + 58, row.top + 6, row.right - row.left - 70, 26), 15, sel ? T.onSecondaryContainer : T.onLayer0, 500);
            Text(res[i].sub, R(row.left + 58, row.top + 30, row.right - row.left - 70, 20), 12, T.subtext);
            if (Clicked(row)) { CloseOverview(); res[i].act(); return; }
            if (i >= base && i < base + (int)starts.size() && RightClicked(row)) {
                // opened after this frame: the menu runs its own message loop, which must not start inside a draw
                g_menuApp = *starts[i - base];
                g_menuOwner = s.hwnd;
                g_menuAt = {s.in.cx / s.zoom, s.in.cy / s.zoom};
                PostMessageW(g_msgWnd, WM_APP + 332, 0, 0);
            }
        }
        if (enter) { CloseOverview(); res[OV.selected].act(); return; }
        // thumbnails would draw over the results
        for (auto& w : g_ov)
            for (auto& x : w.wins)
                if (x.thumb) {
                    DWM_THUMBNAIL_PROPERTIES p{DWM_TNP_VISIBLE};
                    p.fVisible = FALSE;
                    DwmUpdateThumbnailProperties(x.thumb, &p);
                }
    } else {
        // workspace grid, ii layout: up to 5 per row
        auto& mon = g_mons[s.mon];
        float mw = float(mon.rc.right - mon.rc.left), mh = float(mon.rc.bottom - mon.rc.top);
        int n = std::max<int>(1, (int)g_ov.size());
        int cols = std::min(5, n), rows = (n + cols - 1) / cols;
        float tw = std::min((W - 120) / cols - 8, 340.f), th = tw * mh / mw;
        float gw = cols * (tw + 8) + 16, gh = rows * (th + 8) + 16;
        D2D1_RECT_F panel = R((W - gw) / 2, sb.bottom + 24, gw, gh);
        Fill(panel, 23, T.layer0);
        Stroke(panel, 23, T.layer0Border);
        for (int i = 0; i < (int)g_ov.size(); i++) {
            auto& w = g_ov[i];
            D2D1_RECT_F tile = R(panel.left + 12 + (i % cols) * (tw + 8), panel.top + 12 + (i / cols) * (th + 8), tw, th);
            bool hov = Hover(tile);
            if (hov) s.hand = true;
            Fill(tile, 8, T.layer1);
            if (w.wins.empty()) Text(Fmt(L"%d", w.id), tile, th * 0.35f, T.onLayer1.alpha(0.3f), 500, 1);
            G.dc->PushAxisAlignedClip(tile, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
            for (auto it = w.wins.rbegin(); it != w.wins.rend(); ++it) {
                auto& x = *it;
                float l = tile.left + (x.rc.left - mon.rc.left) / mw * tw, tp = tile.top + (x.rc.top - mon.rc.top) / mh * th;
                float ww = (x.rc.right - x.rc.left) / mw * tw, hh = (x.rc.bottom - x.rc.top) / mh * th;
                D2D1_RECT_F wr = R(l + 2, tp + 2, std::max(12.f, ww - 4), std::max(12.f, hh - 4));  // small gap between windows
                if (x.thumb) {
                    DWM_THUMBNAIL_PROPERTIES p{DWM_TNP_RECTDESTINATION | DWM_TNP_VISIBLE | DWM_TNP_OPACITY | DWM_TNP_SOURCECLIENTAREAONLY};
                    p.rcDestination = {(LONG)(wr.left * sc), (LONG)((wr.top + 0) * sc), (LONG)(wr.right * sc), (LONG)(wr.bottom * sc)};
                    p.fVisible = t > 0.6f;
                    p.opacity = (BYTE)(255 * std::clamp(t, 0.f, 1.f));
                    p.fSourceClientAreaOnly = FALSE;
                    DwmUpdateThumbnailProperties(x.thumb, &p);
                    Fill(wr, 6, T.layer2);
                } else {
                    Fill(wr, 6, T.layer2);
                    if (x.preview) Image(x.preview.Get(), wr, 6, 1, true);
                    auto ic2 = WindowIcon(x.hwnd);
                    float is = std::min(48.f, std::min(ww, hh) * 0.5f);
                    if (ic2 && is > 8) Image(ic2.Get(), R((wr.left + wr.right - is) / 2, (wr.top + wr.bottom - is) / 2, is, is), 0, 1, false);
                }
            }
            G.dc->PopAxisAlignedClip();
            if (w.shown || hov) Stroke(tile, 8, w.shown ? T.primary : T.outline, 2);
            if (Clicked(tile)) { FocusWorkspace(w.idx); CloseOverview(); return; }
        }
        if (s.in.click) { CloseOverview(); return; }  // empty space
    }
    AppMenuDraw(s);
    if (esc) CloseOverview();
}

}  // namespace

namespace {

// ============================================================================
// Settings window (ii Settings): every mod setting, editable in place
// ============================================================================

enum class CT { Chips, Switch, Spin, Text, Preview, Keys, Terminal, Note };

struct COpt { const wchar_t* value; const wchar_t* label; };

struct CItem {
    const wchar_t* key;
    CT type;
    const wchar_t* label;
    const wchar_t* icon;
    std::vector<COpt> opts = {};
    int lo = 0, hi = 0, step = 1;
};

struct CSection { const wchar_t* title; const wchar_t* icon; std::vector<CItem> items; };
struct CPage { const wchar_t* name; const wchar_t* icon; std::vector<CSection> sections; };

const std::vector<CPage>& Pages() {
    static const std::vector<CPage> pages = {
        {L"Quick", ic::tune, {
            {L"Colors", ic::palette, {
                {L"palette", CT::Chips, L"Color scheme", nullptr,
                 {{L"orchid", L"Orchid"}, {L"ocean", L"Ocean"}, {L"forest", L"Forest"}, {L"sunset", L"Sunset"}, {L"rose", L"Rose"},
                  {L"teal", L"Teal"}, {L"crimson", L"Crimson"}, {L"monochrome", L"Monochrome"}, {L"amoled", L"AMOLED"}}},
                {L"theme", CT::Chips, L"Theme", nullptr, {{L"dark", L"Dark"}, {L"light", L"Light"}}},
            }},
            {L"Icons", ic::widgets, {
                {L"iconStyle", CT::Chips, L"Icon style", nullptr,
                 {{L"rounded", L"Rounded"}, {L"outlined", L"Outlined"}, {L"sharp", L"Sharp"},
                  {L"roundedFilled", L"Rounded Filled"}, {L"outlinedFilled", L"Outlined Filled"}, {L"sharpFilled", L"Sharp Filled"}}},
            }},
        }},
        {L"Bar", ic::dashboard, {
            {L"Bar & screen", ic::monitor, {
                {L"barStyle", CT::Chips, L"Bar style", nullptr,
                 {{L"hug",L"Hug"}, {L"float",L"Float"}, {L"rect",L"Rect"}, {L"simplePills",L"Pills"},
                  {L"pills",L"Pills (Modern)"}, {L"transparent",L"Transparent"}}},
                {L"barHeight", CT::Spin, L"Bar height", ic::open_with, {}, 28, 64, 2},
                {L"barScale", CT::Chips, L"Bar scale", nullptr, {{L"pct100",L"100%"},{L"pct90",L"90%"},{L"pct80",L"80%"},{L"pct70",L"70%"}}},
                {L"panelScale", CT::Chips, L"Panel scale", nullptr, {{L"pct100",L"100%"},{L"pct90",L"90%"},{L"pct80",L"80%"},{L"pct70",L"70%"}}},

                {L"screenCorners", CT::Switch, L"Round screen corners", ic::fullscreen},
                {L"hideTaskbar", CT::Switch, L"Hide the Windows taskbar", ic::picture_in_picture},
            }},
            {L"Monitors", ic::monitor, {
                {L"mainMonitor", CT::Chips, L"Main monitor (numbered left to right)", nullptr,
                 {{L"system",L"Windows primary"}, {L"1",L"Monitor 1"}, {L"2",L"Monitor 2"}, {L"3",L"Monitor 3"}}},
                {L"secondaryBar", CT::Chips, L"Bar on other monitors", nullptr,
                 {{L"full",L"Full"}, {L"simple",L"Simple"}}},
            }},
            {L"Content", ic::widgets, {
                {L"showLeftSection", CT::Switch, L"Overview and title when taskbar is off", ic::auto_awesome},
                {L"floatingTaskbar", CT::Switch, L"Taskbar in tiling and floating modes", ic::apps},
                {L"showAiUsage", CT::Switch, L"AI usage indicators", ic::auto_awesome},
                {L"showResources", CT::Switch, L"CPU, memory and swap", ic::memory},
                {L"showMedia", CT::Switch, L"Media", ic::music_note},
                {L"workspaceStyle", CT::Chips, L"Workspace buttons", nullptr,
                 {{L"icons", L"App icons"}, {L"numbers", L"Numbers"}, {L"roman", L"Roman"}, {L"dots", L"Dots"}}},
            }},
            {L"Clock", ic::schedule, {
                {L"timeFormat", CT::Text, L"Time format", nullptr},
                {L"dateFormat", CT::Text, L"Date format", nullptr},
            }},
        }},
        {L"Bar layout", ic::grid_view, {}},
        {L"Bar buttons", ic::widgets, {
            {L"Quick buttons", ic::widgets, {
                {L"showScreenshot", CT::Switch, L"Screenshot button", ic::screenshot_region},
                {L"showPicker", CT::Switch, L"Color picker button", ic::colorize},
                {L"showClipboard", CT::Switch, L"Clipboard history button", ic::content_paste},
                {L"showCalculator", CT::Switch, L"Calculator button", ic::calculate},
                {L"showTerminal", CT::Switch, L"Terminal button", ic::terminal},
                {L"terminal", CT::Terminal, L"Terminal the button opens", nullptr},
                {L"showMic", CT::Switch, L"Microphone button", ic::mic},
                {L"showVolume", CT::Switch, L"Volume button", ic::volume_up},
                {L"showTheme", CT::Switch, L"Theme button", ic::light_mode},
            }},
        }},
        {L"Interface", ic::widgets, {
            {L"Panels", ic::dock_to_right, {
                {L"popupScale", CT::Spin, L"Additional popup scale (%)", ic::open_with, {}, 50, 150, 5},
                {L"sidebarWidth", CT::Spin, L"Sidebar width", ic::dock_to_right, {}, 320, 700, 10},
            }},
            {L"Notifications", ic::notifications, {
                {L"notificationCorner", CT::Chips, L"Position", nullptr,
                 {{L"topRight",L"Top right"},{L"topLeft",L"Top left"},{L"bottomRight",L"Bottom right"},{L"bottomLeft",L"Bottom left"}}},
                {L"notificationSize", CT::Spin, L"Pop-up size (%)", ic::open_with, {}, 50, 150, 5},
                {L"dndSilence", CT::Switch, L"Do not disturb also silences notification sounds", ic::do_not_disturb_on},
                {L"dndNote", CT::Note, L"Middle click on the notification button turns do not disturb on or off. It is the shell's own, not Windows': with the switch above off, Windows may still play notification sounds.", nullptr},
                {L"previewCard", CT::Preview, L"Preview notification", ic::notifications_active},
            }},
            {L"Text & motion", ic::tune, {
                {L"fontFamily", CT::Text, L"Font", nullptr},
                {L"frameRate", CT::Spin, L"Frame rate (0 = monitor)", ic::graphic_eq, {}, 0, 360, 10},
                {L"overviewBlur", CT::Switch, L"Blur behind the overview", ic::grid_view},
            }},
        }},
        {L"Tiling", ic::grid_view, {
            {L"Mode", ic::grid_view, {
                {L"windowMode", CT::Chips, L"Windows", nullptr, {{L"tiling", L"Tiling (arranged)"}, {L"floating", L"Floating (Windows default)"}}},
            }},
            {L"Layout", ic::dashboard, {
                {L"innerGap", CT::Spin, L"Gap between windows (px)", ic::open_with, {}, 0, 80, 2},
                {L"outerGap", CT::Spin, L"Gap at the screen edges (px)", ic::fullscreen, {}, 0, 80, 2},
                {L"fullscreenMode", CT::Chips, L"Fullscreen windows", nullptr, {{L"autoHide", L"Hide the bar"}, {L"padded", L"Keep gaps"}}},
                {L"floatNonResizable", CT::Switch, L"Float windows that can't be resized", ic::picture_in_picture},
                {L"workspaceBackAndForth", CT::Switch, L"Same workspace key goes back", ic::swap_horiz},
                {L"workspaceBadge", CT::Switch, L"Workspace number badge", ic::info},
            }},
            {L"Focus", ic::check_circle, {
                {L"focusBorders", CT::Switch, L"Border on the focused window", ic::check_circle},
                {L"activeBorderColor", CT::Text, L"Focused border color (#RRGGBB)", nullptr},
                {L"inactiveBorders", CT::Switch, L"Borders on other windows", ic::grid_view},
                {L"inactiveBorderColor", CT::Text, L"Other border color (#RRGGBB)", nullptr},
                {L"focusFollowsCursor", CT::Switch, L"Focus follows the cursor", ic::open_with},
                {L"cursorFollowsFocus", CT::Switch, L"Cursor follows focus", ic::open_with},
            }},
            {L"Drag and drop", ic::open_with, {
                {L"hideDropHint", CT::Switch, L"Hide the drop preview", ic::grid_view},
                {L"squareDropHint", CT::Switch, L"Square preview corners", ic::dashboard},
                {L"dropRadius", CT::Spin, L"Preview corner radius (px)", ic::tune, {}, 1, 80, 1},
            }},
            {L"Window motion", ic::auto_awesome, {
                {L"disableWindowAnimations", CT::Switch, L"Turn off window animations", ic::auto_awesome},
                {L"disableWorkspaceSlides", CT::Switch, L"Turn off workspace slides", ic::swap_horiz},
                {L"disableOpenGrowth", CT::Switch, L"No growth when a window opens", ic::open_with},
                {L"openScale", CT::Spin, L"Opening size (%)", ic::open_with, {}, 10, 95, 5},
                {L"openMs", CT::Spin, L"Open (ms)", ic::timer, {}, 20, 2000, 20},
                {L"closeMs", CT::Spin, L"Close (ms)", ic::timer, {}, 20, 2000, 20},
                {L"layoutMs", CT::Spin, L"Layout (ms)", ic::timer, {}, 20, 2000, 20},
                {L"swapMs", CT::Spin, L"Swap (ms)", ic::timer, {}, 20, 2000, 20},
                {L"slideMs", CT::Spin, L"Workspace slide (ms)", ic::timer, {}, 20, 2000, 20},
                {L"frameHz", CT::Spin, L"Frame rate (0 = monitor)", ic::graphic_eq, {}, 0, 360, 10},
            }},
            {L"Monitors", ic::monitor, {
                {L"monitors[0]", CT::Text, L"Monitor 1 workspaces (e.g. 1,2,3)", nullptr},
                {L"monitors[1]", CT::Text, L"Monitor 2 workspaces (e.g. 4,5,6)", nullptr},
                {L"monitors[2]", CT::Text, L"Monitor 3 workspaces", nullptr},
            }},
        }},
        {L"Shortcuts", ic::keyboard, {
            {L"Shell", ic::dashboard, {
                {L"overviewShortcut", CT::Text, L"Overview", nullptr},
                {L"sidebarShortcut", CT::Text, L"Notification center", nullptr},
                {L"sessionShortcut", CT::Text, L"Session screen (optional)", nullptr},
            }},
            {L"Windows", ic::picture_in_picture, {{L"keys:windows", CT::Keys, L"", nullptr}}},
            {L"Focus", ic::check_circle, {{L"keys:focus", CT::Keys, L"", nullptr}}},
            {L"Move windows", ic::open_with, {{L"keys:move", CT::Keys, L"", nullptr}}},
            {L"Resize", ic::fullscreen, {{L"keys:resize", CT::Keys, L"", nullptr}}},
            {L"Workspaces", ic::grid_view, {{L"keys:workspaces", CT::Keys, L"", nullptr}}},
            {L"Layouts", ic::dashboard, {{L"keys:layouts", CT::Keys, L"", nullptr}}},
            {L"Scratchpad", ic::widgets, {{L"keys:scratchpad", CT::Keys, L"", nullptr}}},
            {L"Tiling", ic::tune, {{L"keys:tiling", CT::Keys, L"", nullptr}}},
        }},
        {L"Services", ic::timer, {
            {L"Night light", ic::nightlight, {
                {L"nightLightKelvin", CT::Spin, L"Temperature (K)", ic::nightlight, {}, 1900, 6500, 100},
            }},
            {L"Timer", ic::timer, {
                {L"pomodoroMinutes", CT::Spin, L"Focus (minutes)", ic::timer, {}, 1, 180, 1},
                {L"breakMinutes", CT::Spin, L"Break (minutes)", ic::coffee, {}, 1, 60, 1},
            }},
        }},
        {L"About", ic::info, {}},
    };
    return pages;
}

std::wstring TileValue(const std::wstring& k);

// Current values come from the loaded config (reading Windhawk on every frame is too slow).
std::wstring CurrentValue(const wchar_t* key) {
    std::wstring k = key;
    auto b = [](bool v) { return std::wstring(v ? L"1" : L"0"); };
    auto i = [](int v) { return std::to_wstring(v); };
    static const wchar_t* styles[] = {L"rounded", L"outlined", L"sharp"};
    if (k == L"palette") return C.palette;
    if (k == L"theme") return C.theme;
    if (k == L"iconStyle") return std::wstring(styles[C.iconStyle]) + (C.iconFilled ? L"Filled" : L"");
    if (k == L"barStyle") return C.barStyle;
    if (k == L"barHeight") return i(C.barHeight);
    if (k == L"barScale") return L"pct"+i(C.barScale);
    if (k == L"panelScale") return L"pct"+i(C.panelScale);

    if (k == L"screenCorners") return b(C.screenCorners);
    if (k == L"hideTaskbar") return b(C.hideTaskbar);
    if (k == L"showLeftSection") return b(C.showLeft);
    if (k == L"floatingTaskbar") return b(C.floatingTaskbar);
    if (k == L"showAiUsage") return b(C.showAi);
    if (k == L"overviewBlur") return b(C.overviewBlur);
    if (k == L"showResources") return b(C.showResources);
    if (k == L"showMedia") return b(C.showMedia);
    if (k == L"showScreenshot") return b(C.showScreenshot);
    if (k == L"showPicker") return b(C.showPicker);
    if (k == L"showTheme") return b(C.showTheme);
    if (k == L"showMic") return b(C.showMic);
    if (k == L"showVolume") return b(C.showVolume);
    if (k == L"showClipboard") return b(C.showClipboard);
    if (k == L"showCalculator") return b(C.showCalculator);
    if (k == L"showTerminal") return b(C.showTerminal);
    if (k == L"terminal") return C.terminal;
    if (k == L"dndSilence") return b(C.dndSilence);
    if (k == L"workspaceStyle") return C.workspaceStyle;
    if (k == L"timeFormat") return C.timeFormat;
    if (k == L"dateFormat") return C.dateFormat;
    if (k == L"popupScale") return i(C.popupScale);
    if (k == L"notificationCorner") return C.notificationCorner;
    if (k == L"sidebarWidth") return i(C.sidebarWidth);
    if (k == L"notificationSize") return i(C.notificationSize);
    if (k == L"mainMonitor") return C.mainMonitor;
    if (k == L"secondaryBar") return C.secondaryBar;
    if (k == L"fontFamily") return C.font;
    if (k == L"frameRate") return i(C.frameRate);
    if (k == L"overviewShortcut") return C.overviewKey;
    if (k == L"sidebarShortcut") return C.sidebarKey;
    if (k == L"sessionShortcut") return C.sessionKey;
    if (k == L"nightLightKelvin") return i(C.nightKelvin);
    if (k == L"pomodoroMinutes") return i(C.focusMin);
    if (k == L"breakMinutes") return i(C.breakMin);
    return TileValue(k);  // tiling's settings
}

void ApplyConfigChange() {
    LoadConfig();
    SyncClipListener(C.showClipboard);
    PublishDnd();  // dndSilence
    g_keys[0] = ParseCombo(C.overviewKey);
    g_keys[1] = ParseCombo(C.sidebarKey);
    g_keys[2] = ParseCombo(C.sessionKey);
    RefreshTheme();
    if (S.nightLight) ApplyNightLight(true);
    SetTimer(g_msgWnd, TIMER_REBUILD, 10, nullptr);  // bar size and style
    if (HWND tiling = FindWindowW(L"PebbleShellTiling", nullptr)) PostMessageW(tiling, WM_APP + 2, 0, 0);  // its WM_APP_RELOAD
}

void Change(const CItem& it, const std::wstring& v) {
    bool isInt = it.type == CT::Switch || it.type == CT::Spin;
    SetOverride(it.key, v, isInt);
    ApplyConfigChange();
}

Surface* g_settings;
struct SettingsState {
    int page = 0;
    float scroll = 0;
    std::wstring editKey, editText;
    bool open = false;
    bool escUsed = false;  // Esc that cancelled an edit does not close the window
} SS;

void OpenSettings() {
    if (!g_settings) g_settings = CreateSurface(Kind::Settings, 0, false, true);
    if (!g_settings) return;
    int mon = MonUnderCursor();
    auto& m = g_mons[mon];
    float sc = m.dpi / 96.f;
    float w = std::min(980.f, (m.rc.right - m.rc.left) / sc - 40), h = std::min(700.f, (m.rc.bottom - m.rc.top) / sc - 80);
    int pw = (int)(w * sc), ph = (int)(h * sc);
    RECT r{m.rc.left + (m.rc.right - m.rc.left - pw) / 2, m.rc.top + (m.rc.bottom - m.rc.top - ph) / 2, 0, 0};
    r.right = r.left + pw;
    r.bottom = r.top + ph;
    g_settings->mon = mon;
    SS.open = true;
    SnapAnim(Key("settings"), 0);
    Place(*g_settings, r, m.dpi, true);
}

void CommitEdit() {
    if (SS.editKey.empty()) return;
    for (auto& p : Pages())
        for (auto& sec : p.sections)
            for (auto& it : sec.items)
                if (SS.editKey == it.key && SS.editText != CurrentValue(it.key)) Change(it, Trim(SS.editText));
    if (SS.editKey.starts_with(L"shortcuts[") && Trim(SS.editText) != TileValue(SS.editKey)) {
        SetOverride(SS.editKey.c_str(), Trim(SS.editText), false);
        ApplyConfigChange();
    }
    SS.editKey.clear();
}

int layoutDrag=-1;
void CloseSettings() {
    layoutDrag=-1;
    CommitEdit();
    SS.open = false;
    if (g_settings) g_settings->dirty = true;
}

// ii ConfigSwitch: M3 switch with an icon and a label
float DrawSwitchRow(const CItem& it, float x, float y, float w) {
    bool on = CurrentValue(it.key) == L"1";
    D2D1_RECT_F row = R(x, y, w, 44);
    bool hov = Hover(row);
    if (hov) { g_cur->hand = true; Fill(row, 12, T.onLayer1.alpha(0.05f)); }
    if (it.icon) Icon(it.icon, x + 18, y + 22, 20, T.onLayer1);
    Text(it.label, R(x + 40, y, w - 110, 44), 15, T.onLayer1);
    float t = Animate(Key("sw", (int64_t)(uintptr_t)it.key), on ? 1.f : 0.f, 300, kExprFast);
    float tc = std::clamp(t, 0.f, 1.f);
    D2D1_RECT_F track = R(x + w - 62, y + 8, 52, 28);
    Fill(track, 14, Mix(T.primary, T.surfaceHighest, tc));
    if (tc < 0.99f) Stroke(track, 14, T.outline.alpha(1 - tc), 2);
    float knob = 8 + 4 * t + (hov ? 1 : 0);
    float kx = track.left + 14 + (52 - 28) * t;
    Circle(kx, y + 22, knob, Mix(T.onPrimary, T.outline, tc));
    if (on && t > 0.5f) Icon(ic::check, kx, y + 22, 14, T.onPrimaryContainer.alpha(std::clamp((t - 0.5f) * 2, 0.f, 1.f)));
    if (Clicked(row)) Change(it, on ? L"0" : L"1");
    return 46;
}

// ii selection button group: joined chips, the chosen one turns into a primary pill
// The terminals found on this system as chips with their icons; the chosen one is highlighted.
float DrawTerminalRow(const CItem& it, float x, float y, float w) {
    Text(it.label, R(x + 4, y, w, 22), 13, T.subtext, 500);
    y += 26;
    auto& all = Terminals();
    if (all.empty()) {
        Text(L"No terminal found", R(x + 4, y, w, 30), 14, T.outline);
        return 26 + 40;
    }
    const TermInfo* chosen = ChosenTerminal();
    float cx = x, rowH = 40, sp = 6, used = 26;
    for (size_t i = 0; i < all.size(); i++) {
        auto& term = all[i];
        float cw = TextW(term.name, 14) + 56;
        if (cx + cw > x + w) { cx = x; y += rowH + sp; used += rowH + sp; }
        D2D1_RECT_F c = R(cx, y, cw, rowH);
        bool sel = chosen == &term;
        float t = Animate(Key("term-chip", (int64_t)i), sel ? 1.f : 0.f, 300, kExprFast);
        bool hov = Hover(c);
        if (hov) g_cur->hand = true;
        Col bg = Mix(T.primary, T.layer2, std::clamp(t, 0.f, 1.f));
        if (hov && !sel) bg = Mix(T.onLayer2, bg, 0.08f);
        Fill(c, 10 + (rowH / 2 - 10) * std::clamp(t, 0.f, 1.f), bg);
        auto icon = g_iconCache[L"item:"+term.icon];
        if (!icon && term.icon != term.path) icon=g_iconCache[L"item:"+term.path];
        if (icon) Image(icon.Get(), R(c.left + 12, y + 10, 20, 20), 0, 1, false);
        else Icon(ic::terminal, c.left + 22, y + 20, 18, sel ? T.onPrimary : T.onLayer2);
        Text(term.name, R(c.left + 40, y, cw - 50, rowH), 14, sel ? T.onPrimary : T.onLayer2, sel ? 600 : 450);
        if (Clicked(c) && !sel) Change(it, term.id);
        cx += cw + sp;
    }
    return used + rowH + 10;
}

// A short explanation under the setting before it.
float DrawNoteRow(const CItem& it, float x, float y, float w) {
    float h = TextH(it.label, 12, 450, w - 40);
    Icon(ic::info, x + 18, y + 10, 16, T.subtext);
    Text(it.label, R(x + 40, y, w - 40, h + 4), 12, T.subtext, 450, 0, true);
    return h + 14;
}

float DrawChipsRow(const CItem& it, float x, float y, float w) {
    Text(it.label, R(x + 4, y, w, 22), 13, T.subtext, 500);
    y += 26;
    std::wstring cur = CurrentValue(it.key);
    float cx = x, rowH = 38, sp = 4, used = 26;
    for (size_t i = 0; i < it.opts.size(); i++) {
        auto& o = it.opts[i];
        float cw = TextW(o.label, 15) + 28;
        if (cx + cw > x + w) { cx = x; y += rowH + sp; used += rowH + sp; }
        D2D1_RECT_F c = R(cx, y, cw, rowH);
        bool sel = cur == o.value;
        float t = Animate(Key("chip", (int64_t)(uintptr_t)it.key, (int64_t)i), sel ? 1.f : 0.f, 300, kExprFast);
        float rad = 8 + (rowH / 2 - 8) * std::clamp(t, 0.f, 1.f);
        bool hov = Hover(c);
        if (hov) g_cur->hand = true;
        Col bg = Mix(T.primary, T.layer2, std::clamp(t, 0.f, 1.f));
        if (hov && !sel) bg = Mix(T.onLayer2, bg, 0.08f);
        Fill(c, rad, bg);
        Text(o.label, c, 15, sel ? T.onPrimary : T.onLayer2, sel ? 600 : 450, 1);
        if (Clicked(c) && !sel) Change(it, o.value);
        cx += cw + sp;
    }
    return used + rowH + 10;
}

// ii ConfigSpinBox: label, minus, value, plus
float DrawSpinRow(const CItem& it, float x, float y, float w) {
    int v = _wtoi(CurrentValue(it.key).c_str());
    if (it.icon) Icon(it.icon, x + 18, y + 22, 20, T.onLayer1);
    Text(it.label, R(x + 40, y, w - 190, 44), 15, T.onLayer1);
    D2D1_RECT_F minus = R(x + w - 150, y + 4, 36, 36), plus = R(x + w - 40, y + 4, 36, 36);
    D2D1_RECT_F val = R(minus.right + 4, y + 4, plus.left - minus.right - 8, 36);
    Fill(val, 10, T.layer2);
    Text(std::to_wstring(v), val, 15, T.onLayer2, 500, 1);
    if (Button(minus, 18, T.layer2, T.onLayer2) && v - it.step >= it.lo) Change(it, std::to_wstring(v - it.step));
    Icon(ic::chevron_left, minus.left + 18, minus.top + 18, 20, T.onLayer2);
    if (Button(plus, 18, T.layer2, T.onLayer2) && v + it.step <= it.hi) Change(it, std::to_wstring(v + it.step));
    Icon(ic::chevron_right, plus.left + 18, plus.top + 18, 20, T.onLayer2);
    if (float wh = WheelIn(val)) {
        int nv = std::clamp(v + (wh > 0 ? it.step : -it.step), it.lo, it.hi);
        if (nv != v) Change(it, std::to_wstring(nv));
    }
    return 46;
}

// ii MaterialTextField: outlined field with a floating label
float DrawTextRow(const CItem& it, float x, float y, float w) {
    bool editing = SS.editKey == it.key;
    D2D1_RECT_F f = R(x, y + 8, w, 48);
    bool hov = Hover(f);
    if (hov) g_cur->hand = true;
    Stroke(f, 8, editing ? T.primary : hov ? T.onLayer1 : T.outline, editing ? 2.f : 1.f);
    // floating label on the border
    float lw = TextW(it.label, 12) + 8;
    Fill(R(f.left + 10, f.top - 8, lw, 16), 0, T.layer1);
    Text(it.label, R(f.left + 14, f.top - 9, lw, 18), 12, editing ? T.primary : T.subtext, 500);
    if (editing) {
        int done = EditInput(SS.editText, g_cur->in);
        if (done == 13) CommitEdit();
        else if (done == 27) { SS.editKey.clear(); SS.escUsed = true; }
    }
    if (SS.editKey == it.key) EditDraw(SS.editText, R(f.left + 14, f.top, w - 28, 48), 15, T.onLayer1, true);
    else {
        std::wstring shown = CurrentValue(it.key);
        if (shown.empty()) Text(L"Not set", R(f.left + 14, f.top, w - 28, 48), 15, T.outline);
        else Text(shown, R(f.left + 14, f.top, w - 28, 48), 15, T.onLayer1);
    }
    if (Clicked(f) && !editing) {
        CommitEdit();
        SS.editKey = it.key;
        SS.editText = CurrentValue(it.key);
        EditToEnd(SS.editText);
    }
    return 66;
}

// ---- Tiling settings in the shell's window ----
// Tiling's numbers and switches (Windhawk stores them as DWORDs); everything else of it is text.
bool TileIntKey(const std::wstring& k) {
    static const std::set<std::wstring> keys = {
        L"innerGap", L"outerGap", L"squareDropHint", L"dropRadius", L"hideDropHint", L"frameHz", L"disableOpenGrowth",
        L"openScale", L"openMs", L"closeMs", L"layoutMs", L"swapMs", L"fullMs", L"floatingMs", L"liftMs", L"slideMs",
        L"fadeMs", L"disableWindowAnimations", L"disableWorkspaceSlides", L"workspaceBadge", L"badgeX1", L"badgeY1",
        L"badgeX2", L"badgeY2", L"focusBorders", L"inactiveBorders", L"focusFollowsCursor", L"cursorFollowsFocus",
        L"workspaceBackAndForth", L"floatNonResizable"};
    return keys.count(k) > 0;
}
std::wstring ReadTileValue(const std::wstring& k) {
    std::wstring o;
    bool isInt = TileIntKey(k);
    if (OverrideFor(k.c_str(), isInt, o)) return o;
    if (!isInt) {
        auto s = RawString(k.c_str());
        return s.empty() && k == L"windowMode" ? L"tiling" : s;  // installed before the setting existed
    }
    // Tiling reads 0 (or a missing value) as its default for these: show that default.
    static const std::map<std::wstring, int> defaults = {
        {L"dropRadius", 14}, {L"openScale", 35}, {L"openMs", 260}, {L"closeMs", 160}, {L"layoutMs", 240},
        {L"swapMs", 240}, {L"fullMs", 260}, {L"floatingMs", 230}, {L"liftMs", 180}, {L"slideMs", 260}, {L"fadeMs", 90}};
    int v = Wh_GetIntSetting(k.c_str());
    if (auto it = defaults.find(k); it != defaults.end() && v <= 0) v = it->second;
    return std::to_wstring(std::max(v, 0));
}
std::wstring TileValue(const std::wstring& k) {
    auto [it, inserted] = tileCache.try_emplace(k);
    if (inserted) it->second = ReadTileValue(k);
    return it->second;
}

// Tiling's shortcuts (an array of combo + action) shown in panels by what they do.
struct KeyAction { const wchar_t* id; const wchar_t* label; };
struct KeyGroup { const wchar_t* id; std::vector<KeyAction> actions; };
const std::vector<KeyGroup>& KeyGroups() {
    static const std::vector<KeyGroup> groups = {
        {L"windows", {{L"close", L"Close window"}, {L"toggle-floating", L"Floating on/off"}, {L"toggle-fullscreen", L"Fullscreen on/off"},
                      {L"toggle-minimized", L"Minimize / restore"}, {L"cycle-focus", L"Switch tiling / floating"}, {L"terminal", L"Open terminal"}}},
        {L"focus", {{L"focus-left", L"Focus left"}, {L"focus-right", L"Focus right"}, {L"focus-up", L"Focus up"}, {L"focus-down", L"Focus down"}}},
        {L"move", {{L"move-left", L"Move left"}, {L"move-right", L"Move right"}, {L"move-up", L"Move up"}, {L"move-down", L"Move down"}}},
        {L"resize", {{L"grow-width", L"Wider"}, {L"shrink-width", L"Narrower"}, {L"grow-height", L"Taller"}, {L"shrink-height", L"Shorter"}}},
        {L"workspaces", {{L"focus-workspace", L"Go to workspace (key's digit)"}, {L"move-to-workspace", L"Move window and go (digit)"},
                         {L"send-to-workspace", L"Send window, stay (digit)"}, {L"next-workspace", L"Next workspace"},
                         {L"prev-workspace", L"Previous workspace"}, {L"next-active-workspace", L"Next used workspace"},
                         {L"prev-active-workspace", L"Previous used workspace"}, {L"recent-workspace", L"Last workspace"},
                         {L"move-workspace-left", L"Workspace to left monitor"}, {L"move-workspace-right", L"Workspace to right monitor"},
                         {L"move-workspace-up", L"Workspace to upper monitor"}, {L"move-workspace-down", L"Workspace to lower monitor"}}},
        {L"layouts", {{L"next-layout", L"Next layout"}, {L"layout-tiling", L"Tree"}, {L"layout-columns", L"Columns"}, {L"layout-rows", L"Rows"},
                      {L"layout-grid", L"Grid"}, {L"layout-master", L"Master and stack"}, {L"layout-monocle", L"Monocle"},
                      {L"layout-spiral", L"Spiral"}, {L"toggle-tiling-direction", L"Split direction"}}},
        {L"scratchpad", {{L"scratch-send", L"Send to scratchpad"}, {L"scratch-toggle", L"Show / hide scratchpad"},
                         {L"scratch-restore", L"Restore from scratchpad"}}},
        {L"tiling", {{L"toggle-tiling", L"Tiling on/off"}, {L"toggle-pause", L"Pause / resume"}, {L"redraw", L"Re-tile"},
                     {L"exit", L"Release all windows"}}},
    };
    return groups;
}
std::wstring ComboKey(int i) { return Fmt(L"shortcuts[%d].combo", i); }
std::wstring ActionKey(int i) { return Fmt(L"shortcuts[%d].action", i); }
int ShortcutCount() {
    int n = 0;
    while (n < 1000 && !(Trim(TileValue(ComboKey(n))).empty() && Trim(TileValue(ActionKey(n))).empty())) n++;
    return n;
}

// One panel of shortcuts: each row is what it does, its keys (click to edit) and a remove button; below, the panel's
// actions as chips add a new row.
float DrawKeysRow(const CItem& it, float x, float y, float w) {
    const KeyGroup* group = nullptr;
    for (auto& g : KeyGroups()) if (std::wstring(g.id) == it.key + 5) group = &g;  // key: "keys:<group>"
    if (!group) return 0;
    float y0 = y;
    int count = ShortcutCount();
    for (int i = 0; i < count; i++) {
        std::wstring action = Lower(Trim(TileValue(ActionKey(i))));
        const KeyAction* known = nullptr;
        for (auto& a : group->actions) if (action == a.id) known = &a;
        if (!known) continue;
        std::wstring ck = ComboKey(i);
        bool editing = SS.editKey == ck;
        std::wstring combo = Trim(TileValue(ck));
        if (combo.empty() && !editing) continue;  // removed
        D2D1_RECT_F row = R(x, y, w, 44);
        Text(known->label, R(x + 12, y, w * .5f - 12, 44), 15, T.onLayer1);
        D2D1_RECT_F field = R(x + w * .5f, y + 4, w * .5f - 46, 36), del = R(x + w - 40, y + 4, 36, 36);
        bool hov = Hover(field);
        if (hov) g_cur->hand = true;
        Fill(field, 10, editing ? T.layer2 : T.layer2);
        if (editing) Stroke(field, 10, T.primary, 2);
        D2D1_RECT_F textBox = R(field.left + 12, field.top, field.right - field.left - 24, 36);
        if (editing) {
            int done = EditInput(SS.editText, g_cur->in);
            if (done == 13) CommitEdit();
            else if (done == 27) { SS.editKey.clear(); SS.escUsed = true; }
        }
        if (editing && SS.editKey == ck)
            EditDraw(SS.editText, textBox, 14, T.onLayer2, true, L"Press to type, e.g. Win+Shift+Q", T.outline, 500);
        else Text(combo.empty() ? L"Press to type, e.g. Win+Shift+Q" : combo, textBox, 14, combo.empty() ? T.outline : T.onLayer2, 500);
        if (!editing && Clicked(field)) {
            CommitEdit();
            SS.editKey = ck;
            SS.editText = combo;
            EditToEnd(SS.editText);
        }
        if (Button(del, 18, Col{0, 0, 0, 0}, T.onLayer1)) {
            if (editing) SS.editKey.clear();
            SetOverride(ck.c_str(), L"", false);
            ApplyConfigChange();
        }
        Icon(ic::close, del.left + 18, del.top + 18, 18, T.subtext);
        (void)row;
        y += 48;
    }
    // add: one chip per action of this panel
    Text(L"Add", R(x + 4, y + 4, w, 20), 12, T.subtext, 500);
    y += 26;
    float cx = x;
    for (auto& a : group->actions) {
        float cw = TextW(a.label, 13, 500) + 36;
        if (cx + cw > x + w) { cx = x; y += 38; }
        D2D1_RECT_F chip = R(cx, y, cw, 32);
        if (Button(chip, 16, T.layer2, T.onLayer2)) {
            CommitEdit();
            int n = ShortcutCount();
            SetOverride(ActionKey(n).c_str(), a.id, false);
            SetOverride(ComboKey(n).c_str(), L"", false);
            SS.editKey = ComboKey(n);
            SS.editText.clear();
        }
        Icon(ic::add, chip.left + 15, chip.top + 16, 16, T.onLayer2);
        Text(a.label, R(chip.left + 26, chip.top, cw - 30, 32), 13, T.onLayer2, 500);
        cx += cw + 6;
    }
    y += 32 + 10;
    return y - y0;
}


void MovePart(BarOrder& order,int id,int zone,int at) {
    if (id<0 || id>=BCount || zone<0 || zone>2) return;
    for (auto& col:order.zone) std::erase(col,id);
    auto& target=order.zone[zone];
    target.insert(target.begin()+std::clamp(at,0,(int)target.size()),id);
}

float DrawBarEditor(float x,float y,float w,D2D1_RECT_F panel) {
    auto& in=In();
    const wchar_t* columns[]={L"Left side",L"Middle side",L"Right side"};
    const wchar_t* labels[]={L"Taskbar / title",L"AI usage",L"Resources",L"Music",L"Workspaces",
                             L"Clock & timer",L"Quick buttons",L"Battery",L"Tray",L"Status icons"};
    const wchar_t* symbols[]={ic::apps,ic::auto_awesome,ic::memory,ic::music_note,ic::grid_view,ic::schedule,
                              ic::widgets,ic::bolt,ic::chevron_left,ic::notifications};
    float cw=(w-24)/3, top=y+72, step=42, height=step*int(BCount)+18;
    auto cell=[&](int z,int i){return R(x+z*(cw+12)+6,top+6+i*step,cw-12,37);};
    auto row=[&](D2D1_RECT_F r,int id,bool raised) {
        auto fg=raised?T.onPrimaryContainer:T.onLayer1;
        Fill(r,10,raised?T.primaryContainer:Hover(r)?T.layer3:T.layer2);
        if (raised) Stroke(r,10,T.primary);
        float mid=r.top+18.5f;
        Icon(symbols[id],r.left+18,mid,17,raised?fg:T.primary);
        Text(labels[id],R(r.left+33,r.top,r.right-r.left-57,37),13,fg,500);
        for (int j=-1;j<=1;++j) for (int d=0;d<2;++d)
            Circle(r.right-17+d*5,mid+j*5,1.25f,fg.alpha(.65f));
    };
    Text(L"Bar layout",R(x,y,w-104,28),21,T.onLayer1,600);
    Text(L"Drag between columns. Top to bottom becomes left to right.",R(x,y+30,w-94,23),13,T.subtext);
    auto reset=R(x+w-82,y+6,82,34);
    if (layoutDrag>=0) Fill(reset,17,T.secondaryContainer);
    else if (Button(reset,17,T.secondaryContainer,T.onSecondaryContainer)) CommitBarOrder(DefaultOrder());
    Text(L"Reset",reset,14,T.onSecondaryContainer,500,1);
    top+=34;
    if (!in.down && !in.click) layoutDrag=-1;
    if (layoutDrag<0 && (in.down || in.click) && In(panel,in.px,in.py)) {
        for (int z=0;z<3;++z) for (int i=0;i<(int)barOrder.zone[z].size();++i)
            if (In(cell(z,i),in.px,in.py)) layoutDrag=barOrder.zone[z][i];
    }
    float mx=in.click?in.cx:in.x,my=in.click?in.cy:in.y;
    int dst=-1,slot=-1;
    BarOrder preview=barOrder;
    if (layoutDrag>=0 && In(panel,mx,my)) {
        for (int z=0;z<3;++z) if (In(R(x+z*(cw+12),top-34,cw,height+34),mx,my)) dst=z;
        if (dst>=0) {
            auto& col=preview.zone[dst];
            int count=(int)col.size();
            slot=std::clamp((int)std::floor((my-top-6+step/2)/step),0,count);
            auto old=std::find(col.begin(),col.end(),layoutDrag);
            if (old!=col.end() && old-col.begin()<slot) --slot;
            MovePart(preview,layoutDrag,dst,slot);
        }
    }
    for (int z=0;z<3;++z) {
        auto box=R(x+z*(cw+12),top,cw,height);
        Fill(box,14,T.layer0);
        Stroke(box,14,z==dst?T.primary:T.outlineVariant);
        Text(columns[z],R(box.left+4,top-35,cw-8,28),15,z==dst?T.primary:T.onLayer1,600);
        int k=0;
        for (int id:preview.zone[z]) {
            auto r=cell(z,k++);
            if (id==layoutDrag) {
                Fill(r,10,T.primary.alpha(.14f));
                Stroke(r,10,T.primary.alpha(.5f));
                continue;
            }
            float yy=Animate(Key("order-y",id),r.top-top,150,kEmphDecel);
            r=R(r.left,top+yy,cw-12,37);
            if (Hover(r)) g_cur->hand=true;
            row(r,id,false);
        }
        if (!k) Text(L"Drop here",R(box.left,top+12,cw,32),13,T.subtext,500,1);
    }
    if (layoutDrag>=0) {
        g_cur->hand=true;
        if (in.click) {
            if (dst>=0) CommitBarOrder(preview);
            layoutDrag=-1; in.click=false;
        } else {
            if (my<panel.top+24) SS.scroll-=5;
            if (my>panel.bottom-24) SS.scroll+=5;
            auto ghost=R(mx-(cw-12)/2,my-18,cw-12,37);
            Fill(R(ghost.left,ghost.top+4,cw-12,37),10,T.shadow.alpha(.22f));
            row(ghost,layoutDrag,true);
        }
        g_frameWanted=true;
    }
    return top+height-y;
}

void DrawSettings(Surface& s) {
    float t = Animate(Key("settings"), SS.open ? 1.f : 0.f, SS.open ? 350.f : 150.f, SS.open ? kExprDefault : kEmphAccel);
    if (!SS.open && t <= 0.01f) {
        Hide(&s);
        return;
    }
    float W = s.W(), H = s.H();
    float sc = 0.94f + 0.06f * t;
    G.dc->SetTransform(D2D1::Matrix3x2F::Scale(sc, sc, {W / 2, H / 2}));
    ComPtr<ID2D1Layer> layer;
    G.dc->CreateLayer(&layer);
    G.dc->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE, D2D1::IdentityMatrix(), std::clamp(t, 0.f, 1.f)), layer.Get());
    D2D1_RECT_F win = R(0, 0, W, H);
    Fill(win, 18, T.layer0);
    Stroke(win, 18, T.layer0Border);
    // A layout drop outside the panel must not activate the rail or launch Windhawk.
    if (layoutDrag>=0 && s.in.click && (s.in.cx<182 || s.in.cy<64)) {
        s.in.click=false;
        layoutDrag=-1;
    }
    // title bar
    Text(L"Settings", R(0, 10, W, 40), 22, T.onLayer0, 500, 1);
    D2D1_RECT_F close = R(W - 52, 12, 36, 36);
    if (Button(close, 18, Col{0, 0, 0, 0}, T.onLayer0)) CloseSettings();
    Icon(ic::close, close.left + 18, close.top + 18, 20, T.onLayer0);
    // nav rail
    float railX = 16, ry = 70;
    D2D1_RECT_F fab = R(railX, ry, 150, 56);
    if (Button(fab, 16, T.primaryContainer, T.onPrimaryContainer)) OpenWindhawk();
    Icon(ic::open_in_new, fab.left + 26, fab.top + 28, 20, T.onPrimaryContainer);
    Text(L"Windhawk", R(fab.left + 44, fab.top, 100, 56), 15, T.onPrimaryContainer, 500);
    ry += 76;
    auto& pages = Pages();
    float navStep=std::min(54.f,(H-154)/pages.size());
    for (size_t i = 0; i < pages.size(); i++) {
        D2D1_RECT_F item = R(railX, ry, 150, navStep-4);
        bool sel = SS.page == (int)i;
        float a = Animate(Key("nav", (int64_t)i), sel ? 1.f : 0.f, 300, kExprFast);
        if (a > 0.02f) Fill(R(item.left + 75 * (1 - a), item.top, 150 * a, navStep-4), 24, T.secondaryContainer);
        if (Hover(item)) {
            g_cur->hand = true;
            if (!sel) Fill(item, 24, T.onLayer0.alpha(0.06f));
        }
        if (Clicked(item)) { CommitEdit(); SS.page = (int)i; SS.scroll = 0; }
        Col fg = sel ? T.onSecondaryContainer : T.onLayer0;
        Icon(pages[i].icon, item.left + 26, item.top + (navStep-4)/2, 22, fg, sel);
        Text(pages[i].name, R(item.left + 48, item.top, 100, navStep-4), 15, fg, sel ? 600 : 450);
        ry += navStep;
    }
    // content panel
    D2D1_RECT_F panel = {railX + 150 + 16, 64, W - 16, H - 16};
    Fill(panel, 17, T.layer1);
    float cw = std::min(620.f, panel.right - panel.left - 48);
    float cx = panel.left + (panel.right - panel.left - cw) / 2;
    const CPage& page = pages[SS.page];
    G.dc->PushAxisAlignedClip(panel, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    float y0 = panel.top + 20 - Animate(Key("set-scroll"), SS.scroll, 220, kEmphDecel), y = y0;
    if (std::wstring_view(page.name)==L"Bar layout") y+=DrawBarEditor(cx,y,cw,panel);
    else if (page.sections.empty()) {  // About
        Sparkle(cx + 30, y + 40, 26, T.primary);
        Text(L"Pebble Shell", R(cx + 70, y + 14, cw - 70, 30), 22, T.onLayer1, 600);
        Text(L"Version 1.0  ·  Windhawk tool mod", R(cx + 70, y + 44, cw - 70, 22), 15, T.subtext);
        y += 100;
        std::wstring about =
            L"A Windows port of end-4's illogical impulse shell, drawn inside Windhawk.\n\n"
            L"Changes made here are kept by the mod. If the same setting is later changed in Windhawk, "
            L"Windhawk's value is used again.\n\nIcons: Material Symbols (Apache License 2.0).";
        float th = TextH(about, 15, 450, cw);
        Text(about, R(cx, y, cw, th + 4), 15, T.onLayer1, 450, 0, true);
        y += th;
    }
    for (auto& sec : page.sections) {
        Icon(sec.icon, cx + 12, y + 16, 22, T.onLayer1);
        Text(sec.title, R(cx + 32, y, cw, 32), 19, T.onLayer1, 600);
        y += 42;
        for (auto& it : sec.items) {
            switch (it.type) {
                case CT::Preview: {
                    HWND cards = FindWindowW(L"PebbleCards",nullptr);
                    auto r = R(cx,y,cards?214.f:310.f,38);
                    if (Button(r,19,T.secondaryContainer,T.onSecondaryContainer) && cards)
                        PostMessageW(cards, WM_APP+202,0,0);
                    Icon(it.icon,cx+22,y+19,18,T.onSecondaryContainer);
                    Text(cards?it.label:L"Notification cards unavailable",R(cx+40,y,r.right-cx-45,38),14,T.onSecondaryContainer,550);
                    y+=48;
                    break;
                }
                case CT::Switch: y += DrawSwitchRow(it, cx, y, cw); break;
                case CT::Chips: y += DrawChipsRow(it, cx, y, cw); break;
                case CT::Spin: y += DrawSpinRow(it, cx, y, cw); break;
                case CT::Text: y += DrawTextRow(it, cx, y, cw); break;
                case CT::Keys: y += DrawKeysRow(it, cx, y, cw); break;
                case CT::Terminal: y += DrawTerminalRow(it, cx, y, cw); break;
                case CT::Note: y += DrawNoteRow(it, cx, y, cw); break;
            }
        }
        y += 18;
    }
    G.dc->PopAxisAlignedClip();
    float contentH = y - y0 + 20, viewH = panel.bottom - panel.top;
    if (float wh = WheelIn(panel)) SS.scroll -= wh * 80;
    SS.scroll = std::clamp(SS.scroll, 0.f, std::max(0.f, contentH - viewH));
    G.dc->PopLayer();
    G.dc->SetTransform(D2D1::Matrix3x2F::Identity());
    for (UINT k : s.in.keys)
        if (k == VK_ESCAPE && SS.editKey.empty() && !SS.escUsed) CloseSettings();
    SS.escUsed = false;
    if (s.in.click) CommitEdit();  // click outside any field
}

}  // namespace

namespace {

// ============================================================================
// Dispatch
// ============================================================================

void DrawSidebar(Surface& s);
void DrawOverview(Surface& s);
void DrawSession(Surface& s);
void DrawSettings(Surface& s);

void DrawSurface(Surface& s) {
    switch (s.kind) {
        case Kind::Bar: DrawBar(s); break;
        case Kind::Corner: {
            int c = s.mon % 4;
            bool hugTop = C.barStyle == L"hug" && c < 2;
            DrawCorner(s, c, hugTop ? T.layer0 : Col{0, 0, 0, 1});
            break;
        }
        case Kind::Popup: DrawPopup(s); break;
        case Kind::Osd: DrawOsd(s); break;
        case Kind::Picker: DrawPicker(s); break;
        case Kind::Sidebar: DrawSidebar(s); break;
        case Kind::Overview: DrawOverview(s); break;
        case Kind::Session: DrawSession(s); break;
        case Kind::Settings: DrawSettings(s); break;
    }
}

// ============================================================================
// UI thread
// ============================================================================

void RenderDue() {
    for (size_t i = 0; i < g_surfaces.size(); i++) {
        Surface* s = g_surfaces[i].get();
        if (s->shown && s->dirty) {
            if (!RenderSurface(*s)) {
                // Device lost: rebuild everything on the next tick.
                SetTimer(g_msgWnd, 3, 50, nullptr);
                return;
            }
        }
    }
}

bool AnyDirty() {
    for (auto& s : g_surfaces)
        if (s->shown && s->dirty) return true;
    return false;
}

void UiMain() {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    LoadConfig();
    DIAG(L"config loaded\n");
    if (!InitGfx()) {
        DIAG(L"InitGfx failed\n");
#if !defined(WP_TEST) && !defined(WP_STANDALONE)
        Wh_Log(L"Graphics init failed");
#endif
        CoUninitialize();
        return;
    }
    wchar_t dm[8]{};
    g_darkNow = C.theme != L"light";
    if (Wh_GetStringValue(L"darkMode", dm, 8) && dm[0]) g_darkNow = dm[0] == L'1';
    HINSTANCE inst = GetModuleHandleW(nullptr);
    WNDCLASSW wc{};
    wc.lpfnWndProc = SurfaceProc;
    wc.hInstance = inst;
    wc.lpszClassName = kClass;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassW(&wc);
    WNDCLASSW mc{};
    mc.lpfnWndProc = MsgProc;
    mc.hInstance = inst;
    mc.lpszClassName = L"PebbleShellMsg";
    RegisterClassW(&mc);
    // Top-level (not message-only) so that setting broadcasts arrive.
    g_msgWnd = CreateWindowExW(WS_EX_TOOLWINDOW, mc.lpszClassName, L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, inst, nullptr);
    if (g_msgWnd) ChangeWindowMessageFilterEx(g_msgWnd, WM_APP + 319, MSGFLT_ALLOW, nullptr);
    g_keys[0] = ParseCombo(C.overviewKey);
    LoadBarOrder();
    for (auto& term:Terminals()) {
        if (!ShellItemIcon(term.icon,32) && term.icon!=term.path) ShellItemIcon(term.path,32);
    }
    g_keys[1] = ParseCombo(C.sidebarKey);
    g_keys[2] = ParseCombo(C.sessionKey);
    RefreshTheme();
    refreshTarget.store(g_msgWnd);
    OpenAudio();
    PollAudio();
    PollStats();
    GetLocalTime(&S.now);
    LoadTodos();
    LoadTrayPins();
    BuildSurfaces();
    PollTiling();
    DetectAiApps();
    PollMiniTasks();
    if (!trayPins.empty()) PollTray();
    PollForeground();
    PlaceSurfaces();
    {
        int shown = 0;
        for (auto& s : g_surfaces) shown += s->shown;
        DIAG(L"surfaces %d shown %d monitors %d tiling %d ws %d\n",
             (int)g_surfaces.size(), shown, (int)g_mons.size(),
             (int)g_tiling.ok, (int)g_tiling.ws.size());
    }
    g_workEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_worker = std::thread(WorkerMain);
    StartHookThread(inst);
    LoadDnd();  // the shell's do not disturb, kept across restarts
    SyncClipListener(C.showClipboard);
    RequestRefresh(WindowsChanged | SoundChanged);
    SetTimer(g_msgWnd, TIMER_SLOW, 1000, nullptr);
    HANDLE timer = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
    if (!timer) timer = CreateWaitableTimerW(nullptr, FALSE, nullptr);
    double next = NowMs();
    while (true) {
        StepPopups();
        g_frameWanted = false;
        RenderDue();
        bool anim = g_frameWanted || AnyDirty();
        HANDLE waits[2] = {g_stop, timer};
        DWORD count = 1, timeout = INFINITE;
        if (anim) {
            double period = 1000.0 / std::max(30, FrameHz());
            next = std::max(next + period, NowMs() + 1);
            if (next > NowMs() + period * 2) next = NowMs() + period;
            LARGE_INTEGER due;
            due.QuadPart = -std::max<LONGLONG>(1, LONGLONG((next - NowMs()) * 10000));
            if (timer && SetWaitableTimer(timer, &due, 0, nullptr, nullptr, FALSE)) count = 2;
            else timeout = (DWORD)std::max(1.0, next - NowMs());
        } else {
            next = NowMs();
            // An unpinned hover panel must notice the pointer leaving without waiting for a timer.
            if (S.popKind != PopKind::None && !S.popPinned) timeout = 30;
            else if (S.hoverKind != PopKind::None) timeout = 40;
        }
        DWORD r = MsgWaitForMultipleObjectsEx(count, waits, timeout, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (r == WAIT_OBJECT_0) break;
        MSG msg;
        int budget = 200;
        while (budget-- && PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    g_exiting = true;
    refreshTarget.store(nullptr);
    if (g_workEvent) SetEvent(g_workEvent);
    SyncClipListener(false);
    RestoreGamma();
    StopHookThread();
    if (g_worker.joinable()) g_worker.join();
    TilingGoodbye();
    if (S.nightLight) ApplyNightLight(false);
    if (S.keepAwake) SetKeepAwake(false);
    if (timer) CloseHandle(timer);
    DropMiniThumb();
    miniTasks.clear();
    for (auto& icon:aiIcon) icon.Reset();
    while (!g_surfaces.empty()) DestroySurface(g_surfaces.back().get());
    g_ms.clear();
    g_iconCache.clear();
    CloseAppMenu();
    g_overviewShot.Reset();
    g_sessionShot.Reset();
    S.art.Reset();
    DisconnectVolumeEvents();
    if (deviceEvents) deviceEvents->UnregisterEndpointNotificationCallback(soundEvents.Get());
    deviceEvents.Reset();
    soundEvents.Reset();
    g_clips.clear();
    g_tray.clear();
    g_audio = {};
    DestroyWindow(g_msgWnd);
    g_msgWnd = nullptr;
    UnregisterClassW(kClass, inst);
    UnregisterClassW(L"PebbleShellMsg", inst);
    G.formats.clear();
    if (G.loader && G.dw) G.dw->UnregisterFontFileLoader(G.loader.Get());
    G = Gfx{};
    if (g_workEvent) CloseHandle(g_workEvent);
    g_workEvent = nullptr;
    CoUninitialize();
}

DWORD WINAPI UiThread(LPVOID) {
    UiMain();
    return 0;
}

}  // namespace

#if !defined(WP_TEST) && !defined(WP_STANDALONE)
namespace WPTiling {
BOOL TilingInit();
void TilingUninit();
void TilingSettingsChanged();
void TrayStart();
void TrayStop();
BOOL CALLBACK RecoverWindow(HWND, LPARAM);
}
BOOL WhTool_ModInit() {
    RestoreInterruptedGamma();
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stop || !WPTiling::TilingInit()) return FALSE;
    g_uiThread = CreateThread(nullptr, 0, UiThread, nullptr, 0, &g_uiThreadId);
    if (!g_uiThread) WPTiling::TilingUninit();
    return g_uiThread != nullptr;
}

void WhTool_ModSettingsChanged() {
    if (g_msgWnd) PostMessageW(g_msgWnd, WM_SHELL_RELOAD, 0, 0);
    WPTiling::TilingSettingsChanged();
}

void WhTool_ModUninit() {
    g_exiting = true;
    if (g_stop) SetEvent(g_stop);
    RestoreGamma();
    if (g_uiThread) {
        WaitForSingleObject(g_uiThread, 10000);
        RestoreGamma();
        CloseHandle(g_uiThread);
        g_uiThread = nullptr;
    }
    WPTiling::TilingUninit();
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The mod will load and run in a dedicated windhawk.exe process.

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

#include <windows.h>
#include <d2d1.h>
#include <dwrite.h>
#include <shellscalingapi.h>
#include <uiautomation.h>
#include <wincodec.h>
#include <appmodel.h>
#include <shellapi.h>
#include <shobjidl.h>
#include <shlobj.h>
#include <dwmapi.h>
#include <mmsystem.h>

#include <windhawk_utils.h>

#include <climits>
#include <wchar.h>

#include <algorithm>
#include <atomic>
#include <mutex>
#include <string>
#include <vector>
namespace WPCards {
#ifndef Log
#define Log(...) ((void)0)  // Never write notification content to logs.
#endif

// The banner window title in every Windows display language (String resource \ActionCenter\AC_ToastCenter_Title in
// Windows.UI.ShellCommon.<locale>.pri). The list comes from the "Notifications placement" mod by m417z, which collected
// it from https://github.com/m417z/windows-language-files.
// clang-format off
const wchar_t* const kBannerTitles[] = {
    L"Nuwe kennisgewing", // AF-ZA
    L"አዲስ ማሳወቂያ", // AM-ET
    L"নতুন জাননী", // AS-IN
    L"Yeni bildiriş", // AZ-LATN-AZ
    L"Новае апавяшчэнне", // BE-BY
    L"নতুন বিজ্ঞপ্তি", // BN-IN
    L"Novo obavještenje", // BS-LATN-BA
    L"Notificació nova", // CA-ES-VALENCIA
    L"ᎢᏤᎢ ᎧᏃᎮᏓ", // CHR-CHER-US
    L"Hysbysiad newydd", // CY-GB
    L"اعلان جدید", // FA-IR
    L"Bagong notification", // FIL-PH
    L"Fógra nua", // GA-IE
    L"Brath ùr", // GD-GB
    L"નવી સૂચના", // GU-IN
    L"नई अधिसूचना", // HI-IN
    L"Նոր ծանուցում", // HY-AM
    L"Ný tilkynning", // IS-IS
    L"ახალი შეტყობინება", // KA-GE
    L"Жаңа хабарландыру", // KK-KZ
    L"ការ\u200bជូន\u200bដំណឹង\u200bថ្មី", // KM-KH
    L"ಹೊಸ ಪ್ರಕಟಣೆ", // KN-IN
    L"नवी अधिसुचोवणी", // KOK-IN
    L"Nei Notifikatioun", // LB-LU
    L"ການແຈ້ງເຕືອນໃໝ່", // LO-LA
    L"Whakamōhiotanga hōu", // MI-NZ
    L"Ново известување", // MK-MK
    L"പുതിയ അറിയിപ്പ്", // ML-IN
    L"नवीन सूचना", // MR-IN
    L"Pemberitahuan baharu", // MS-MY
    L"Notifika ġdida", // MT-MT
    L"नयाँ सूचना", // NE-NP
    L"Nytt varsel", // NN-NO
    L"ନୂତନ ବିଜ୍ଞପ୍ତି", // OR-IN
    L"ਨਵੀਂ ਸੂਚਨਾ", // PA-IN
    L"Musuq willana", // QUZ-PE
    L"Njoftim i ri", // SQ-AL
    L"Ново обавјештење", // SR-CYRL-BA
    L"Ново обавештење", // SR-CYRL-RS
    L"புதிய அறிவிப்பு", // TA-IN
    L"కొత్త నోటిఫికేషన్", // TE-IN
    L"Яңа белдерү", // TT-RU
    L"يېڭى ئۇقتۇرۇش", // UG-CN
    L"نئی اطلاع", // UR-PK
    L"Yangi xabarnoma", // UZ-LATN-UZ
    L"\u200f\u200fإعلام جديد", // AR-SA
    L"Ново известие", // BG-BG
    L"Notificació nova", // CA-ES
    L"Nové oznámení", // CS-CZ
    L"Ny meddelelse", // DA-DK
    L"Neue Benachrichtigung", // DE-DE
    L"Νέα ειδοποίηση", // EL-GR
    L"New notification", // EN-GB
    L"New notification", // EN-US
    L"Notificación nueva", // ES-ES
    L"Nueva notificación", // ES-MX
    L"Uus teatis", // ET-EE
    L"Jakinarazpen berria", // EU-ES
    L"Uusi ilmoitus", // FI-FI
    L"Nouvelle notification", // FR-CA
    L"Nouvelle notification", // FR-FR
    L"Nova notificación", // GL-ES
    L"הודעה חדשה", // HE-IL
    L"Nova obavijesti", // HR-HR
    L"Új értesítés", // HU-HU
    L"Pemberitahuan baru", // ID-ID
    L"Nuova notifica", // IT-IT
    L"新しい通知", // JA-JP
    L"새 알림", // KO-KR
    L"Naujas pranešimas", // LT-LT
    L"Jauns paziņojums", // LV-LV
    L"Ny varsling", // NB-NO
    L"Nieuwe melding", // NL-NL
    L"Nowe powiadomienie", // PL-PL
    L"Nova notificação", // PT-BR
    L"Nova notificação", // PT-PT
    L"Notificare nouă", // RO-RO
    L"Новое уведомление", // RU-RU
    L"Nové oznámenie", // SK-SK
    L"Novo obvestilo", // SL-SI
    L"Novo obaveštenje", // SR-LATN-RS
    L"Nytt meddelande", // SV-SE
    L"การแจ้งให้ทราบใหม่", // TH-TH
    L"Yeni bildirim", // TR-TR
    L"Нове сповіщення", // UK-UA
    L"Thông báo mới", // VI-VN
    L"新通知", // ZH-CN
    L"新通知", // ZH-TW
};
// clang-format on

bool IsBannerTitle(HWND hwnd) {
    WCHAR title[64];
    if (!InternalGetWindowText(hwnd, title, ARRAYSIZE(title))) {
        return false;
    }
    for (auto known : kBannerTitles) {
        if (wcscmp(title, known) == 0) {
            return true;
        }
    }
    return false;
}

bool IsCoreWindowClass(HWND hwnd) {
    WCHAR className[32];
    return GetClassNameW(hwnd, className, ARRAYSIZE(className)) && wcscmp(className, L"Windows.UI.Core.CoreWindow") == 0;
}

bool ProcessIsShellExperienceHost(DWORD pid) {
    bool result = false;
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (h) {
        WCHAR path[MAX_PATH] = {};
        DWORD size = ARRAYSIZE(path);
        if (QueryFullProcessImageNameW(h, 0, path, &size)) {
            const WCHAR* base = wcsrchr(path, L'\\');
            result = _wcsicmp(base ? base + 1 : path, L"ShellExperienceHost.exe") == 0;
        }
        CloseHandle(h);
    }
    return result;
}

// The banner window, cached by handle: a window never changes process or class.
bool IsBannerWindow(HWND hwnd) {
    static std::atomic<HWND> lastYes{nullptr};
    if (!hwnd || !IsCoreWindowClass(hwnd) || !IsBannerTitle(hwnd)) {
        return false;
    }
    if (lastYes.load() == hwnd) {
        return true;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!ProcessIsShellExperienceHost(pid)) {
        return false;
    }
    lastYes.store(hwnd);
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// Hiding: inside ShellExperienceHost and explorer, every move of the banner window goes off the screen.

using SetWindowPos_t = decltype(&SetWindowPos);
SetWindowPos_t SetWindowPos_Original;

int OffscreenX() {
    return GetSystemMetrics(SM_XVIRTUALSCREEN) + GetSystemMetrics(SM_CXVIRTUALSCREEN) + 200;
}

// The card window (in the shell's explorer). The banner is hidden only while it exists, so if nothing draws cards
// (explorer restarting, Direct2D unavailable) the normal banners show.
constexpr wchar_t kWindowClass[] = L"PebbleCards";

// The card window's title while the mod opens the notification center itself (see OpenCenter): the center is kept
// off the screen then. A window title is the flag because ShellExperienceHost, an app container, can't open the
// named objects of explorer, but can find its windows.
constexpr wchar_t kCardTitle[] = L"Pebble Shell Notifications";
constexpr wchar_t kCenterTitle[] = L"Pebble Shell Notifications (center)";

bool g_explorer = false;  // this copy runs in explorer (else in ShellExperienceHost)

std::atomic<int> g_bannerX{INT_MIN};  // where Windows last put the banner, for RestoreBanner

// The notification center: ShellExperienceHost's other core window.
bool IsCenterWindow(HWND hwnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    return !g_explorer && pid == GetCurrentProcessId() && IsCoreWindowClass(hwnd) && !IsBannerTitle(hwnd);
}

BOOL WINAPI SetWindowPos_Hook(HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags) {
    if ((uFlags & (SWP_NOMOVE | SWP_NOSIZE)) != (SWP_NOMOVE | SWP_NOSIZE) &&
        ((IsBannerWindow(hWnd) && FindWindowW(kWindowClass, nullptr)) ||
         (IsCenterWindow(hWnd) && FindWindowW(kWindowClass, kCenterTitle)))) {
        if (uFlags & SWP_NOMOVE) {
            RECT rc{};
            GetWindowRect(hWnd, &rc);
            Y = rc.top;
            uFlags &= ~SWP_NOMOVE;
        } else if (IsBannerTitle(hWnd)) {
            g_bannerX = X;
        }
        X = OffscreenX();
    }
    return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
}

// This process's banner window, if it has one (ShellExperienceHost).
HWND OwnBanner() {
    HWND hwnd = nullptr;
    while ((hwnd = FindWindowExW(HWND_DESKTOP, hwnd, L"Windows.UI.Core.CoreWindow", nullptr)) != nullptr) {
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        if (pid == GetCurrentProcessId() && IsBannerWindow(hwnd)) {
            return hwnd;
        }
    }
    return nullptr;
}

void HideExistingBanner() {
    HWND hwnd = OwnBanner();
    RECT rc{};
    if (hwnd && FindWindowW(kWindowClass, nullptr) && GetWindowRect(hwnd, &rc)) {
        SetWindowPos_Original(hwnd, nullptr, OffscreenX(), rc.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
}

void RestoreBanner() {
    HWND hwnd = OwnBanner();
    RECT rc{};
    int x = g_bannerX;
    if (hwnd && x != INT_MIN && GetWindowRect(hwnd, &rc) && rc.left >= OffscreenX()) {
        SetWindowPos_Original(hwnd, nullptr, x, rc.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Reading: a worker thread finds the banner and reads its toasts through UI Automation.

struct ToastInfo {
    // App, title and text (plus a counter for identical toasts). UIA runtime ids change while the banner lives.
    std::wstring id;
    long long arrival = 0;  // a stored toast's ArrivalTime (its row in the database), 0 for one read from the banner
    std::wstring app;
    std::wstring title;
    std::wstring text;
    std::wstring image;  // local file of the avatar (appLogoOverride), empty if none
    std::vector<std::wstring> buttons;
    bool hasInput = false;
    std::wstring placeholder;
    std::wstring inputValue;  // the reply typed on the card (the card thread's own state)
    bool inputFocused = false;
    bool priority = false;  // reminders, alarms, calls: they stay until handled
    std::wstring aumid;     // the app's id (stored toasts only), for its sound setting
    bool silent = false;    // <audio silent="true"/>
    std::wstring sound;     // sound alias from <audio src="ms-winsoundevent:...">, empty for the default
    bool appSound = false;  // <audio src> is the app's own file: Windows plays it (it isn't under %WINDIR%\Media)
};

// The <audio> element of a toast: silent, a Windows sound event or the app's own file.
void ReadAudio(const std::string& payload, const std::wstring& aumid, ToastInfo& info);

////////////////////////////////////////////////////////////////////////////////
// Avatar: UI Automation doesn't expose images, so the toast XML is read from the notification database
// (%LOCALAPPDATA%\Microsoft\Windows\Notifications\wpndatabase.db) through the SQLite that ships with Windows.

struct sqlite3;
struct sqlite3_stmt;
struct Sqlite {
    int (__stdcall *open_v2)(const char*, sqlite3**, int, const char*);
    int (__stdcall *prepare_v2)(sqlite3*, const char*, int, sqlite3_stmt**, const char**);
    int (__stdcall *step)(sqlite3_stmt*);
    const void* (__stdcall *column_blob)(sqlite3_stmt*, int);
    int (__stdcall *column_bytes)(sqlite3_stmt*, int);
    int (__stdcall *finalize)(sqlite3_stmt*);
    int (__stdcall *close)(sqlite3*);
    bool loaded = false;
} g_sqlite;

constexpr int SQLITE_OPEN_READONLY = 0x1;
constexpr int SQLITE_ROW = 100;
constexpr int SQLITE_DONE = 101;

HMODULE sqliteModule = nullptr;
bool LoadSqlite() {
    if (g_sqlite.loaded) {
        return true;
    }
    HMODULE module = LoadLibraryExW(L"winsqlite3.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Log(L"winsqlite3.dll unavailable");
        return false;
    }
    auto get = [module](const char* name) { return (void*)GetProcAddress(module, name); };
    *(void**)&g_sqlite.open_v2 = get("sqlite3_open_v2");
    *(void**)&g_sqlite.prepare_v2 = get("sqlite3_prepare_v2");
    *(void**)&g_sqlite.step = get("sqlite3_step");
    *(void**)&g_sqlite.column_blob = get("sqlite3_column_blob");
    *(void**)&g_sqlite.column_bytes = get("sqlite3_column_bytes");
    *(void**)&g_sqlite.finalize = get("sqlite3_finalize");
    *(void**)&g_sqlite.close = get("sqlite3_close");
    g_sqlite.loaded = g_sqlite.open_v2 && g_sqlite.prepare_v2 && g_sqlite.step && g_sqlite.column_blob &&
                      g_sqlite.column_bytes && g_sqlite.finalize && g_sqlite.close;
    if (g_sqlite.loaded) sqliteModule = module;
    else { FreeLibrary(module); g_sqlite = {}; }
    return g_sqlite.loaded;
}

std::string ToUtf8(const std::wstring& text) {
    int size = WideCharToMultiByte(CP_UTF8, 0, text.c_str(), (int)text.size(), nullptr, 0, nullptr, nullptr);
    std::string result(size, '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.c_str(), (int)text.size(), result.data(), size, nullptr, nullptr);
    return result;
}

std::wstring FromUtf8(const std::string& text) {
    int size = MultiByteToWideChar(CP_UTF8, 0, text.c_str(), (int)text.size(), nullptr, 0);
    std::wstring result(size, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.c_str(), (int)text.size(), result.data(), size);
    return result;
}

std::string XmlUnescape(std::string s) {
    const std::pair<const char*, const char*> entities[] = {
        {"&lt;", "<"}, {"&gt;", ">"}, {"&quot;", "\""}, {"&apos;", "'"}, {"&#xA;", "\n"}, {"&amp;", "&"}};
    for (auto [from, to] : entities) {
        for (size_t at = 0; (at = s.find(from, at)) != std::string::npos; at += strlen(to)) {
            s.replace(at, strlen(from), to);
        }
    }
    return s;
}

std::string PercentDecode(const std::string& s) {
    std::string result;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == '%' && i + 2 < s.size() && isxdigit((unsigned char)s[i + 1]) && isxdigit((unsigned char)s[i + 2])) {
            result += (char)strtol(s.substr(i + 1, 2).c_str(), nullptr, 16);
            i += 2;
        } else {
            result += s[i];
        }
    }
    return result;
}

// Value of an attribute inside one tag, still XML-escaped.
std::string Attribute(const std::string& tag, const char* name) {
    std::string key = std::string(" ") + name + "=\"";
    size_t at = tag.find(key);
    if (at == std::string::npos) {
        return {};
    }
    at += key.size();
    size_t end = tag.find('"', at);
    return end == std::string::npos ? std::string() : tag.substr(at, end - at);
}

bool FileExists(const std::wstring& path) {
    DWORD attributes = GetFileAttributesW(path.c_str());
    return attributes != INVALID_FILE_ATTRIBUTES && !(attributes & FILE_ATTRIBUTE_DIRECTORY);
}

// Install folder of a Store app from its package family name (the part of the AUMID before "!").
std::wstring PackagePath(const std::wstring& family) {
    UINT32 count = 0, bufferLength = 0;
    if (GetPackagesByPackageFamily(family.c_str(), &count, nullptr, &bufferLength, nullptr) != ERROR_INSUFFICIENT_BUFFER ||
        !count) {
        return {};
    }
    std::vector<PWSTR> names(count);
    std::vector<WCHAR> buffer(bufferLength);
    if (GetPackagesByPackageFamily(family.c_str(), &count, names.data(), &bufferLength, buffer.data()) != ERROR_SUCCESS) {
        return {};
    }
    UINT32 length = 0;
    GetPackagePathByFullName(names[0], &length, nullptr);
    std::wstring path(length, L'\0');
    if (!length || GetPackagePathByFullName(names[0], &length, path.data()) != ERROR_SUCCESS) {
        return {};
    }
    path.resize(wcslen(path.c_str()));
    return path;
}

// Store apps ship images in several scales (logo.scale-200.png) and refer to them without one (logo.png).
std::wstring WithScale(const std::wstring& path) {
    if (FileExists(path)) {
        return path;
    }
    size_t dot = path.rfind(L'.');
    if (dot == std::wstring::npos) {
        return {};
    }
    for (const wchar_t* scale : {L".scale-200", L".scale-150", L".scale-125", L".scale-100", L".scale-400"}) {
        std::wstring candidate = path.substr(0, dot) + scale + path.substr(dot);
        if (FileExists(candidate)) {
            return candidate;
        }
    }
    return {};
}

// The avatar file from a toast payload: the appLogoOverride image as a local file (web images are skipped);
// ms-appx and ms-appdata point into the app's package and data folders.
// Use the app icon rather than a screenshot or attachment when there is no avatar.
std::wstring ImageFromPayload(const std::string& payload, const std::wstring& aumid, bool logoOnly);
std::wstring AvatarFromPayload(const std::string& payload, const std::wstring& aumid) {
    return ImageFromPayload(payload,aumid,true);
}

std::wstring ImageFromPayload(const std::string& payload, const std::wstring& aumid, bool logoOnly) {
    for (size_t at = 0; (at = payload.find("<image", at)) != std::string::npos; at++) {
        size_t end = payload.find('>', at);
        if (end == std::string::npos) {
            break;
        }
        std::string tag = payload.substr(at, end - at);
        if ((Attribute(tag, "placement") == "appLogoOverride") != logoOnly) {
            continue;
        }
        std::wstring src = FromUtf8(XmlUnescape(Attribute(tag, "src")));
        if (src.empty()) continue;
        // Some desktop clients use file:/C:/ or file://C:/ in place of file:///C:/.
        if (_wcsnicmp(src.c_str(),L"file:",5)==0) {
            size_t drive=src.find_first_not_of(L"/\\",5);
            if (drive==std::wstring::npos || drive>8 || drive+2>=src.size() ||
                !iswalpha(src[drive]) || src[drive+1]!=L':') continue;
            src=L"file:///"+src.substr(drive);
        }
        std::wstring family = aumid.substr(0, aumid.find(L'!'));
        auto after = [&](const wchar_t* prefix) {
            std::wstring rest = FromUtf8(PercentDecode(ToUtf8(src.substr(wcslen(prefix)))));
            std::replace(rest.begin(), rest.end(), L'/', L'\\');
            return rest;
        };
        auto starts = [&](const wchar_t* prefix) { return _wcsnicmp(src.c_str(), prefix, wcslen(prefix)) == 0; };
        if (starts(L"http://") || starts(L"https://")) {
            continue;  // Cards are local-only. The sidebar has a separate opt-in for HTTPS.
        }
        if (starts(L"ms-appx:///")) {
            std::wstring root = PackagePath(family);
            return root.empty() ? std::wstring() : WithScale(root + L"\\" + after(L"ms-appx:///"));
        }
        if (starts(L"ms-appdata:///")) {
            // ms-appdata:///local/x.png -> %LOCALAPPDATA%\Packages\<family>\LocalState\x.png (also roaming, temp).
            std::wstring rest = after(L"ms-appdata:///");
            const std::pair<const wchar_t*, const wchar_t*> folders[] = {
                {L"local\\", L"LocalState\\"}, {L"roaming\\", L"RoamingState\\"}, {L"temp\\", L"TempState\\"}};
            WCHAR localAppData[MAX_PATH];
            if (!GetEnvironmentVariableW(L"LOCALAPPDATA", localAppData, ARRAYSIZE(localAppData))) {
                return {};
            }
            for (auto [from, to] : folders) {
                if (_wcsnicmp(rest.c_str(), from, wcslen(from)) == 0) {
                    return WithScale(std::wstring(localAppData) + L"\\Packages\\" + family + L"\\" + to +
                                     rest.substr(wcslen(from)));
                }
            }
            return {};
        }
        if (starts(L"file:///")) {
            // Local drives only: a network path (file://///server/share) would be opened over SMB.
            std::wstring path = after(L"file:///");
            return path.size() > 2 && path[1] == L':' ? path : std::wstring();
        }
        std::replace(src.begin(), src.end(), L'/', L'\\');
        return src.size() > 2 && src[1] == L':' ? src : std::wstring();
    }
    return {};
}

std::wstring NotificationFolder() {
    WCHAR localAppData[MAX_PATH];
    if (!GetEnvironmentVariableW(L"LOCALAPPDATA", localAppData, ARRAYSIZE(localAppData))) {
        return {};
    }
    return std::wstring(localAppData) + L"\\Microsoft\\Windows\\Notifications";
}

// One read-only connection, opened when first needed and kept by the worker thread (the only one that reads the
// database) until it ends: the worker reads every pass while cards are up. Closed and opened again after an error.
sqlite3* g_db = nullptr;

sqlite3* OpenNotificationDb() {
    if (g_db) {
        return g_db;
    }
    std::wstring folder = NotificationFolder();
    if (folder.empty() || !LoadSqlite()) {
        return nullptr;
    }
    std::string path = ToUtf8(folder + L"\\wpndatabase.db");
    if (g_sqlite.open_v2(path.c_str(), &g_db, SQLITE_OPEN_READONLY, nullptr) != 0) {
        Log(L"Opening the notification database failed");
        if (g_db) {
            g_sqlite.close(g_db);
            g_db = nullptr;
        }
    }
    return g_db;
}

void CloseNotificationDb() {
    if (g_db) {
        g_sqlite.close(g_db);
        g_db = nullptr;
    }
}

// Runs a query on the shared connection; on a failed prepare the connection is dropped, so the next read reopens it.
sqlite3_stmt* Prepare(const std::string& sql) {
    sqlite3* db = OpenNotificationDb();
    sqlite3_stmt* stmt = nullptr;
    if (db && g_sqlite.prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != 0) {
        stmt = nullptr;
        CloseNotificationDb();
    }
    return stmt;
}

// Finds the newest stored toast whose text contains both the title and the message, and returns its avatar.
// A card made from the banner also takes the toast's sound details from it (into audio, when given).
std::wstring FindAvatar(const std::wstring& title, const std::wstring& text, ToastInfo* audio = nullptr) {
    if (title.empty() && text.empty()) return {};
    // Only the start of the message: the banner can show it with other line breaks or cut off (Firefox, Gmail).
    std::wstring start = text.substr(0, std::min(text.find_first_of(L"\r\n"), (size_t)24));
    std::string wantTitle = ToUtf8(title), wantText = ToUtf8(start);
    std::string payload, aumid;
    if (sqlite3_stmt* stmt =
            Prepare("SELECT n.Payload, h.PrimaryId FROM Notification n JOIN NotificationHandler h "
                    "ON h.RecordId = n.HandlerId WHERE n.Type = 'toast' ORDER BY n.ArrivalTime DESC LIMIT 30")) {
        while (g_sqlite.step(stmt) == SQLITE_ROW) {
            auto data = (const char*)g_sqlite.column_blob(stmt, 0);
            int size = g_sqlite.column_bytes(stmt, 0);
            if (!data || size <= 0) {
                continue;
            }
            std::string candidate(data, size);
            std::string plain = XmlUnescape(candidate);
            if (plain.find(wantTitle) != std::string::npos && plain.find(wantText) != std::string::npos) {
                payload = candidate;
                if (auto id = (const char*)g_sqlite.column_blob(stmt, 1)) {
                    aumid.assign(id, g_sqlite.column_bytes(stmt, 1));
                }
                break;
            }
        }
        g_sqlite.finalize(stmt);
    }
    if (payload.empty()) {
        return std::wstring();
    }
    if (audio) {
        ReadAudio(payload, FromUtf8(aumid), *audio);
    }
    return AvatarFromPayload(payload, FromUtf8(aumid));
}

// The icon a desktop app registered for its notifications (HKCU\Software\Classes\AppUserModelId\<id>, IconUri),
// found by the app name the banner shows. Used when the toast itself has no image or isn't in the database
// (older Firefox versions didn't store their toasts there).
std::wstring AppIcon(const std::wstring& app) {
    HKEY root;
    if (app.empty() || RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Classes\\AppUserModelId", 0, KEY_READ, &root) !=
                           ERROR_SUCCESS) {
        return {};
    }
    std::wstring icon;
    WCHAR name[512];
    for (DWORD i = 0; icon.empty(); i++) {
        DWORD nameLength = ARRAYSIZE(name);
        if (RegEnumKeyExW(root, i, name, &nameLength, nullptr, nullptr, nullptr, nullptr) != ERROR_SUCCESS) {
            break;
        }
        WCHAR value[MAX_PATH];
        DWORD size = sizeof(value);
        if (RegGetValueW(root, name, L"DisplayName", RRF_RT_REG_SZ, nullptr, value, &size) != ERROR_SUCCESS ||
            app != value) {
            continue;
        }
        size = sizeof(value);
        if (RegGetValueW(root, name, L"IconUri", RRF_RT_REG_SZ, nullptr, value, &size) == ERROR_SUCCESS &&
            value[1] == L':' && FileExists(value)) {  // local drives only, no network paths
            icon = value;
        }
    }
    RegCloseKey(root);
    return icon;
}

////////////////////////////////////////////////////////////////////////////////
// Stored toasts: Windows shows one banner at a time and queues the rest (about 7 s each), but writes every toast
// to the database at once. Cards are made from there, so toasts that come in a row show together.

// Every <name ...>content</name> (self-closing ones with empty content): the opening tag and the content,
// both still XML-escaped.
std::vector<std::pair<std::string, std::string>> Elements(const std::string& xml, const char* name) {
    std::vector<std::pair<std::string, std::string>> result;
    std::string open = std::string("<") + name, close = std::string("</") + name + ">";
    for (size_t at = 0; (at = xml.find(open, at)) != std::string::npos; at += open.size()) {
        char next = at + open.size() < xml.size() ? xml[at + open.size()] : 0;
        if (next != ' ' && next != '>' && next != '/') {
            continue;  // <actions> when looking for <action>
        }
        size_t end = xml.find('>', at);
        if (end == std::string::npos) {
            break;
        }
        std::string content;
        if (xml[end - 1] != '/') {
            size_t stop = xml.find(close, end);
            if (stop == std::string::npos) {
                break;
            }
            content = xml.substr(end + 1, stop - end - 1);
        }
        result.push_back({xml.substr(at, end - at), content});
    }
    return result;
}

// The app's name as the banner shows it: what Start shows for the AppUserModelID, else the name the app registered
// for its notifications (HKCU\Software\Classes\AppUserModelId\<id>, e.g. Firefox's per-install id).
std::wstring AppName(const std::wstring& aumid) {
    std::wstring name;
    IShellItem* item = nullptr;
    if (SUCCEEDED(SHCreateItemFromParsingName((L"shell:AppsFolder\\" + aumid).c_str(), nullptr, IID_PPV_ARGS(&item)))) {
        PWSTR display = nullptr;
        if (SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &display)) && display) {
            name = display;
            CoTaskMemFree(display);
        }
        item->Release();
    }
    if (name.empty()) {
        WCHAR value[256];
        DWORD size = sizeof(value);
        if (RegGetValueW(HKEY_CURRENT_USER, (L"Software\\Classes\\AppUserModelId\\" + aumid).c_str(), L"DisplayName",
                         RRF_RT_REG_SZ, nullptr, value, &size) == ERROR_SUCCESS) {
            name = value;
        }
    }
    return name;
}

DWORD UserDword(const std::wstring& key, const wchar_t* name, DWORD missing) {
    DWORD value = 0, size = sizeof(value);
    return RegGetValueW(HKEY_CURRENT_USER, key.c_str(), name, RRF_RT_REG_DWORD, nullptr, &value, &size) == ERROR_SUCCESS
               ? value
               : missing;
}

// Do not disturb (Focus assist): SHQueryUserNotificationState doesn't report it on Windows 11. The shell publishes the
// active profile as the WNF state WNF_SHEL_QUIETHOURS_ACTIVE_PROFILE_CHANGED (0 off, 1 priority only, 2 alarms only),
// read through ntdll's NtQueryWnfStateData (undocumented; if it's missing or fails, the check is skipped).
bool QuietHours() {
    using Query = LONG(NTAPI*)(const ULONGLONG*, const void*, const void*, ULONG*, void*, ULONG*);
    static Query query = (Query)(void*)GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "NtQueryWnfStateData");
    if (!query) {
        return false;
    }
    const ULONGLONG name = 0x0D83063EA3BF1C75;
    ULONG changeStamp = 0, profile = 0, size = sizeof(profile);
    return query(&name, nullptr, nullptr, &changeStamp, &profile, &size) >= 0 && size == sizeof(profile) && profile;
}

// Whether Windows shows a banner for the app's toasts: notifications on, the app's banners on, no Do not disturb
// or full-screen app. Otherwise the toast only goes to the notification center, and gets no card either. (With Do not
// disturb, apps allowed through it still get cards: from their banner, which Windows does show.)
bool BannerAllowed(const std::wstring& aumid) {
    QUERY_USER_NOTIFICATION_STATE state;
    if (SUCCEEDED(SHQueryUserNotificationState(&state)) && state != QUNS_ACCEPTS_NOTIFICATIONS && state != QUNS_APP) {
        return false;
    }
    if (QuietHours()) {
        return false;
    }
    const std::wstring settings = L"Software\\Microsoft\\Windows\\CurrentVersion\\Notifications\\Settings";
    return UserDword(L"Software\\Microsoft\\Windows\\CurrentVersion\\PushNotifications", L"ToastEnabled", 1) &&
           UserDword(settings, L"NOC_GLOBAL_SETTING_TOASTS_ENABLED", 1) &&
           UserDword(settings + L"\\" + aumid, L"Enabled", 1) && UserDword(settings + L"\\" + aumid, L"ShowBanner", 1);
}

// The sound for a new card, as Windows would play it for the banner (see CreateFileW_Hook): not for silent toasts,
// with notification sounds turned off (for all apps or for this one), or for a toast that isn't fresh (cards made
// for toasts already there when the mod starts). Looping sounds stay with the banner. Returns whether it played.
void ReadAudio(const std::string& payload, const std::wstring& aumid, ToastInfo& info) {
    info.aumid = aumid;
    for (auto& [tag, content] : Elements(payload, "audio")) {
        info.silent = Attribute(tag, "silent") == "true";
        std::string src = Attribute(tag, "src");
        if (src.rfind("ms-winsoundevent:", 0) == 0) {
            info.sound = FromUtf8(src.substr(17));
        } else {
            info.appSound = !src.empty();
        }
        break;
    }
}

bool PlayCardSound(const ToastInfo& info, const std::wstring& file) {
    if (info.silent || info.appSound || info.sound.find(L"Looping") != std::wstring::npos) {
        return false;
    }
    const std::wstring settings = L"Software\\Microsoft\\Windows\\CurrentVersion\\Notifications\\Settings";
    if (!UserDword(settings, L"NOC_GLOBAL_SETTING_ALLOW_NOTIFICATION_SOUND", 1) ||
        (!info.aumid.empty() && !UserDword(settings + L"\\" + info.aumid, L"SoundFile", 1))) {
        return false;
    }
    if (info.arrival) {
        FILETIME ft;
        GetSystemTimeAsFileTime(&ft);
        long long now = ((long long)ft.dwHighDateTime << 32) | ft.dwLowDateTime;
        if (now - info.arrival > 30LL * 10000000) {
            return false;
        }
    }
    // On the system sounds volume, without blocking the card thread, and nothing when the sound is missing.
    constexpr DWORD kFlags = SND_ASYNC | SND_NODEFAULT | SND_SYSTEM;
    // Own file from the settings; a missing or broken file falls back to the sound from the Windows sound scheme.
    if (!file.empty() && PlaySoundW(file.c_str(), nullptr, kFlags | SND_FILENAME)) {
        Log(L"Card sound played (own file)");
        return true;
    }
    std::wstring alias = info.sound.empty() ? L"Notification.Default" : info.sound;
    if (!PlaySoundW(alias.c_str(), nullptr, kFlags | SND_ALIAS) && alias != L"Notification.Default") {
        PlaySoundW(L"Notification.Default", nullptr, kFlags | SND_ALIAS);
    }
    Log(L"Card sound played");
    return true;
}

ToastInfo ToastFromPayload(const std::string& payload, const std::wstring& aumid) {
    ToastInfo info;
    std::vector<std::wstring> texts;
    for (auto& [tag, content] : Elements(payload, "text")) {
        if (!content.empty() && Attribute(tag, "placement") != "attribution") {
            texts.push_back(FromUtf8(XmlUnescape(content)));
        }
    }
    for (size_t i = 0; i < texts.size(); i++) {
        if (i == 0) {
            info.title = texts[0];
        } else {
            info.text += (i > 1 ? L"\n" : L"") + texts[i];
        }
    }
    for (auto& [tag, content] : Elements(payload, "action")) {
        if (_stricmp(Attribute(tag, "placement").c_str(), "contextMenu") != 0) {  // Firefox writes "contextmenu"
            info.buttons.push_back(FromUtf8(XmlUnescape(Attribute(tag, "content"))));
        }
    }
    for (auto& [tag, content] : Elements(payload, "input")) {
        if (Attribute(tag, "type") == "text") {
            info.hasInput = true;
            info.placeholder = FromUtf8(XmlUnescape(Attribute(tag, "placeHolderContent")));
            break;
        }
    }
    std::string scenario = Attribute(payload.substr(0, payload.find('>')), "scenario");
    info.priority = scenario == "reminder" || scenario == "alarm" || scenario == "incomingCall" || scenario == "urgent";
    ReadAudio(payload, aumid, info);
    info.app = AppName(aumid);
    info.image = AvatarFromPayload(payload, aumid);

    return info;
}

std::string Column(sqlite3_stmt* stmt, int index) {
    auto data = (const char*)g_sqlite.column_blob(stmt, index);
    int size = g_sqlite.column_bytes(stmt, index);
    return data && size > 0 ? std::string(data, size) : std::string();
}

// Toasts that arrived after lastArrival (ArrivalTime, a FILETIME). Not [Order]: it is the row id, and when an app
// removes its newest toasts (Discord does once a message is read) the next ones get the same numbers again.
// The first call (lastArrival -1) only finds the newest one: older toasts came before the mod.
std::vector<ToastInfo> NewStoredToasts(long long& lastArrival) {
    std::vector<ToastInfo> result;
    bool first = lastArrival < 0;
    bool read = false;  // a row came back: only then the first call sets where reading starts
    std::string sql = first ? "SELECT MAX(ArrivalTime) FROM Notification"
                            : "SELECT n.ArrivalTime, n.Payload, h.PrimaryId FROM Notification n JOIN NotificationHandler h "
                              "ON h.RecordId = n.HandlerId WHERE n.Type = 'toast' AND n.ArrivalTime > " +
                                  std::to_string(lastArrival) + " ORDER BY n.ArrivalTime";
    if (sqlite3_stmt* stmt = Prepare(sql)) {
        while (g_sqlite.step(stmt) == SQLITE_ROW) {
            read = true;
            long long arrival = atoll(Column(stmt, 0).c_str());
            lastArrival = std::max(lastArrival, arrival);
            if (first) {
                break;
            }
            std::wstring aumid = FromUtf8(Column(stmt, 2));
            if (!BannerAllowed(aumid)) {
                continue;
            }
            ToastInfo info = ToastFromPayload(Column(stmt, 1), aumid);
            if (info.title.empty() && info.text.empty()) {
                continue;
            }
            info.id = L"stored#" + std::to_wstring(arrival);
            info.arrival = arrival;
            result.push_back(info);
        }
        g_sqlite.finalize(stmt);
    }
    // A failed first read (database busy or missing) tries again next time; starting from 0 would make a card of
    // every toast in the database.
    if (!first || read) {
        lastArrival = std::max(lastArrival, 0LL);
    }
    return result;
}

// Which of the stored toasts (by ArrivalTime) the apps took back: an app removes its toast once handled in the app
// (an answered call). One query for all of them; nothing counts as gone when the database can't be read.
std::vector<long long> StoredToastsGone(const std::vector<long long>& arrivals) {
    if (arrivals.empty()) {
        return {};
    }
    std::string sql = "SELECT ArrivalTime FROM Notification WHERE ArrivalTime IN (";
    for (size_t i = 0; i < arrivals.size(); i++) {
        sql += (i ? "," : "") + std::to_string(arrivals[i]);
    }
    sql += ")";
    sqlite3_stmt* stmt = Prepare(sql);
    if (!stmt) {
        return {};
    }
    std::vector<long long> gone = arrivals;
    int rc;
    while ((rc = g_sqlite.step(stmt)) == SQLITE_ROW) {
        std::erase(gone, atoll(Column(stmt, 0).c_str()));
    }
    g_sqlite.finalize(stmt);
    return rc == SQLITE_DONE ? gone : std::vector<long long>();  // a read cut short (busy) proves nothing
}

// Texts as compared between the database, the banner and the notification center: without the direction marks some
// apps (Discord) put around names, and only the start of the message (the banner may cut or rewrap it).
std::wstring Plain(const std::wstring& s) {
    std::wstring r;
    for (wchar_t c : s) {
        if ((c<0x2066 || c>0x2069) && !(c>=0x200b && c<=0x200f) &&
            !(c>=0x202a && c<=0x202e) && c!=0xfeff && c!=0x2060) {
            r += iswspace(c) ? L' ' : c;
        }
    }
    size_t a = r.find_first_not_of(L' '), b = r.find_last_not_of(L' ');
    return a == std::wstring::npos ? std::wstring() : r.substr(a, b - a + 1);
}
// Some apps expose an empty UI Automation reply shell before filling the message.
bool EmptyChatShell(const ToastInfo& info) {
    if (info.priority || !info.hasInput || !Plain(info.text).empty()) return false;
    auto title=Plain(info.title), app=Plain(info.app);
    return title.empty() || (!app.empty() && !_wcsicmp(title.c_str(),app.c_str()));
}


bool SameToast(const ToastInfo& info, const std::wstring& title, const std::wstring& text) {
    if (Plain(info.title) != Plain(title)) {
        return false;
    }
    std::wstring a = Plain(info.text), b = Plain(text);
    size_t n = std::min({a.size(), b.size(), (size_t)24});
    return a.compare(0, n, b, 0, n) == 0;
}

enum class Action { Open, Dismiss, Button };

struct Command {
    ToastInfo info;  // the card's toast: found by id on the banner, by title and text in the notification center
    Action action;
    int index = 0;      // which button
    unsigned ticket=0;
    std::wstring reply;  // typed on the card: put into the toast's reply box before the button is pressed
    std::wstring lookupAumid;  // a reply from the panel: find this app's newest toast from info.title first
    HWND notify = nullptr;     // the panel's window, told the result (WM_APP+319)
};

std::mutex g_mutex;
std::vector<ToastInfo> g_snapshot;  // guarded by g_mutex
constexpr UINT WM_WP_REPLY=WM_APP+211;
std::vector<Command> g_commands;    // guarded by g_mutex

// A reply asked for by the panel (the tool process): the newest stored toast of the app from the same sender that
// has a reply box, and the button tied to that box (hint-inputId), or the only button. Worker thread only.
bool FindReplyToast(Command& command) {
    std::string id = ToUtf8(command.lookupAumid);
    for (size_t at = 0; (at = id.find('\'', at)) != std::string::npos; at += 2) id.insert(at, 1, '\'');
    sqlite3_stmt* stmt = Prepare("SELECT n.Payload FROM Notification n JOIN NotificationHandler h ON h.RecordId=n.HandlerId "
                                 "WHERE n.Type='toast' AND h.PrimaryId='" + id + "' ORDER BY n.ArrivalTime DESC");
    if (!stmt) return false;
    bool found = false;
    while (!found && g_sqlite.step(stmt) == SQLITE_ROW) {
        std::string payload = Column(stmt, 0);
        ToastInfo info = ToastFromPayload(payload, command.lookupAumid);
        if (!info.hasInput || Plain(info.title) != Plain(command.info.title)) continue;
        std::wstring sendLabel;
        for (size_t at = 0; (at = payload.find("<action", at)) != std::string::npos; at++) {
            size_t end = payload.find('>', at);
            if (end == std::string::npos) break;
            std::string tag = payload.substr(at, end - at);
            if (!Attribute(tag, "hint-inputId").empty()) { sendLabel = FromUtf8(XmlUnescape(Attribute(tag, "content"))); break; }
        }
        int index = -1;
        for (int i = 0; i < (int)info.buttons.size(); i++) {
            auto label = Plain(info.buttons[i]);
            if ((!sendLabel.empty() && label == Plain(sendLabel)) || !_wcsicmp(label.c_str(), L"Send") ||
                !_wcsicmp(label.c_str(), L"Reply") || !_wcsicmp(label.c_str(), L"Gönder") || !_wcsicmp(label.c_str(), L"Yanıtla")) {
                index = i;
                break;
            }
        }
        if (index < 0 && info.buttons.size() == 1) index = 0;
        if (index < 0) continue;
        info.inputValue.clear();
        command.info = info;
        command.index = index;
        found = true;
    }
    g_sqlite.finalize(stmt);
    return found;
}




HANDLE g_stopEvent = nullptr;
HANDLE g_wakeEvent = nullptr;  // set when the banner window shows or moves, or a card is clicked
HANDLE g_workerReady = nullptr;  // set once the worker can read toasts (UI Automation works)
HANDLE g_workerThread = nullptr;
HANDLE g_uiThread = nullptr;
std::atomic<HWND> g_window{nullptr};  // created by the card thread, posted to by the worker
// Cards don't run out under the mouse (the banner's own timer doesn't see the mouse on a card): until this tick
// (GetTickCount64), set by the card thread, the worker keeps every card. Max while hovering, a short grace after.
std::atomic<ULONGLONG> g_holdUntil{0};
constexpr ULONGLONG kHoverGraceMs = 2000;
std::atomic<DWORD> g_shellPid{0};  // ShellExperienceHost, whose window events wake the worker
HWINEVENTHOOK g_eventHook = nullptr;  // owned by the card thread

constexpr UINT WM_APP_SNAPSHOT = WM_APP + 1;
constexpr UINT WM_APP_SETTINGS = WM_APP + 2;
constexpr UINT WM_APP_REHOOK = WM_APP + 3;  // ShellExperienceHost restarted: watch the new process
constexpr UINT WM_APP_CENTER = WM_APP + 4;  // wParam 1: the mod opens the notification center (keep it off the screen)
// While a banner or a stored toast's card is up, the worker passes every kBannerMs (removed toasts, new stored ones,
// cards running out). Showing, hiding and resizing the banner wake the worker at once through window events. With
// nothing up it sleeps and only checks every kIdleMs in case something was missed.
constexpr DWORD kBannerMs = 500, kIdleMs = 2000;

// The banner window: the persistent one (any size) or only while it shows a toast.
HWND FindBanner(bool showing) {
    HWND hwnd = nullptr;
    while ((hwnd = FindWindowExW(HWND_DESKTOP, hwnd, L"Windows.UI.Core.CoreWindow", nullptr)) != nullptr) {
        if (!IsBannerWindow(hwnd)) {
            continue;
        }
        if (!showing) {
            return hwnd;
        }
        if (!IsWindowVisible(hwnd)) {
            continue;
        }
        // At rest the window shrinks to a sliver; a real banner is at least ~80 px tall.
        RECT rc;
        UINT dpi = GetDpiForWindow(hwnd);
        if (GetWindowRect(hwnd, &rc) && rc.bottom - rc.top >= MulDiv(80, dpi ? dpi : 96, 96)) {
            return hwnd;
        }
    }
    return nullptr;
}

HWND FindVisibleBanner() {
    return FindBanner(true);
}

DWORD BannerProcess() {
    DWORD pid = 0;
    if (HWND banner = FindBanner(false)) {
        GetWindowThreadProcessId(banner, &pid);
    }
    return pid;
}

void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD, HWND hwnd, LONG idObject, LONG, DWORD, DWORD) {
    if (idObject == OBJID_WINDOW && hwnd && IsBannerWindow(hwnd)) {
        SetEvent(g_wakeEvent);
    }
}

// Window shown, hidden or moved/resized in ShellExperienceHost (the banner grows from a sliver when a toast comes).
HWINEVENTHOOK HookBannerEvents() {
    DWORD pid = BannerProcess();
    g_shellPid = pid;
    if (!pid) {
        return nullptr;  // not running yet: the worker's idle check hooks it later
    }
    return SetWinEventHook(EVENT_OBJECT_SHOW, EVENT_OBJECT_LOCATIONCHANGE, nullptr, WinEventProc, pid, 0,
                           WINEVENT_OUTOFCONTEXT);
}

bool Stopping() {
    return WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0;
}

// The cards belong to the shell's explorer, the one that owns the desktop window. Others (folder windows in their
// own process, "Launch folder windows in a separate process") come and go, so they don't draw. At logon the
// desktop window may not exist yet. False: another process is the shell, or the mod is unloading.
bool IsShellProcess() {
    for (;;) {
        if (HWND shell = GetShellWindow()) {
            DWORD pid = 0;
            GetWindowThreadProcessId(shell, &pid);
            return pid == GetCurrentProcessId();
        }
        if (WaitForSingleObject(g_stopEvent, 500) == WAIT_OBJECT_0) {
            return false;
        }
    }
}

template <typename T>
struct Com {
    T* p = nullptr;
    Com() = default;
    Com(const Com&) = delete;
    Com& operator=(const Com&) = delete;
    ~Com() {
        if (p) {
            p->Release();
        }
    }
    T** put() {
        if (p) {
            p->Release();
            p = nullptr;
        }
        return &p;
    }
    T* operator->() const { return p; }
    explicit operator bool() const { return p != nullptr; }
};

std::wstring RuntimeId(IUIAutomationElement* element) {
    SAFEARRAY* array = nullptr;
    std::wstring id;
    if (SUCCEEDED(element->GetRuntimeId(&array)) && array) {
        LONG lo = 0, hi = -1;
        SafeArrayGetLBound(array, 1, &lo);
        SafeArrayGetUBound(array, 1, &hi);
        for (LONG i = lo; i <= hi; i++) {
            int value = 0;
            SafeArrayGetElement(array, &i, &value);
            id += std::to_wstring(value) + L".";
        }
        SafeArrayDestroy(array);
    }
    return id;
}

void NewIdCondition(IUIAutomation* uia, const wchar_t* automationId, Com<IUIAutomationCondition>& condition) {
    VARIANT v{};
    v.vt = VT_BSTR;
    v.bstrVal = SysAllocString(automationId);
    uia->CreatePropertyCondition(UIA_AutomationIdPropertyId, v, condition.put());
    VariantClear(&v);
}

std::wstring ChildName(IUIAutomationElement* toast, IUIAutomationCondition* condition) {
    Com<IUIAutomationElement> child;
    std::wstring result;
    if (condition && SUCCEEDED(toast->FindFirst(TreeScope_Descendants, condition, child.put())) && child) {
        BSTR name = nullptr;
        if (SUCCEEDED(child->get_CurrentName(&name)) && name) {
            result = name;
            SysFreeString(name);
        }
    }
    return result;
}


bool InvokeElement(IUIAutomationElement* element) {
    Com<IUIAutomationInvokePattern> invoke;
    if (SUCCEEDED(element->GetCurrentPatternAs(UIA_InvokePatternId, __uuidof(IUIAutomationInvokePattern),
                                               reinterpret_cast<void**>(invoke.put()))) &&
        invoke) {
        return SUCCEEDED(invoke->Invoke());
    }
    return false;
}

////////////////////////////////////////////////////////////////////////////////
// Notification center: a toast still waiting in the banner's queue has no banner to click, but it is already in the
// notification center, with the same buttons and reply box. The mod opens the center off the screen (Win+N; the
// ShellExperienceHost copy moves it away, see SetWindowPos_Hook), acts there and closes it.

void PressKeys(std::initializer_list<WORD> keys) {
    std::vector<INPUT> inputs;
    for (WORD key : keys) {
        INPUT input{};
        input.type = INPUT_KEYBOARD;
        input.ki.wVk = key;
        inputs.push_back(input);
    }
    for (size_t i = keys.size(); i-- > 0;) {
        INPUT input = inputs[i];
        input.ki.dwFlags = KEYEVENTF_KEYUP;
        inputs.push_back(input);
    }
    SendInput((UINT)inputs.size(), inputs.data(), sizeof(INPUT));
}

void SetCenterHidden(bool hidden) {
    if (HWND window = g_window) {
        SendMessageTimeoutW(window, WM_APP_CENTER, hidden, 0, SMTO_ABORTIFHUNG, 500, nullptr);
    }
}

// The center takes the foreground while it is open.
HWND ForegroundCenter() {
    HWND hwnd = GetForegroundWindow();
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    return hwnd && IsCoreWindowClass(hwnd) && !IsBannerTitle(hwnd) && ProcessIsShellExperienceHost(pid) ? hwnd
                                                                                                         : nullptr;
}

// Windows keeps the center where it last was and doesn't place it again when it opens, so the mod moves it back after
// using it. Where it belongs: its last on-screen spot, or the right edge of the taskbar's monitor.
int g_centerX = INT_MIN;

int CenterHomeX(HWND hwnd) {
    if (g_centerX != INT_MIN) {
        return g_centerX;
    }
    RECT rc{};
    GetWindowRect(hwnd, &rc);
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfo(MonitorFromWindow(FindWindowW(L"Shell_TrayWnd", nullptr), MONITOR_DEFAULTTOPRIMARY), &mi);
    return mi.rcWork.right - (rc.right - rc.left);
}

// Puts the center back on the screen if it was left off it (also at load, after a crash or an old version).
void RestoreCenter(HWND hwnd) {
    RECT rc;
    if (hwnd && GetWindowRect(hwnd, &rc) && rc.left >= OffscreenX() - 200) {
        // Async: a hung ShellExperienceHost must not block the worker (and with it the mod's unload).
        SetWindowPos(hwnd, nullptr, CenterHomeX(hwnd), rc.top, 0, 0,
                     SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
    }
}

// At load: a center left off the screen (Explorer crashed while the mod used it) goes back.
void RestoreLostCenter(DWORD shellPid) {
    HWND hwnd = nullptr;
    while ((hwnd = FindWindowExW(HWND_DESKTOP, hwnd, L"Windows.UI.Core.CoreWindow", nullptr)) != nullptr) {
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        if (pid == shellPid && !IsBannerTitle(hwnd)) {
            RestoreCenter(hwnd);
        }
    }
}

HWND OpenCenter() {
    if (HWND hwnd = ForegroundCenter()) {
        return hwnd;
    }
    SetCenterHidden(true);
    PressKeys({VK_LWIN, 'N'});
    for (int i = 0; i < 75 && !Stopping(); i++) {
        if (HWND hwnd = ForegroundCenter()) {
            RECT rc;
            if (GetWindowRect(hwnd, &rc) && rc.left < OffscreenX() - 200) {
                g_centerX = rc.left;
                SetWindowPos(hwnd, nullptr, OffscreenX(), rc.top, 0, 0,
                             SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
            }
            return hwnd;
        }
        Sleep(20);
    }
    Log(L"The notification center didn't open");
    SetCenterHidden(false);
    RestoreLostCenter(BannerProcess());  // the hook may have moved it off the screen meanwhile
    return nullptr;
}

void CloseCenter(HWND hwnd) {
    // Opening an item closes the center by itself (and the app takes the foreground): Esc only for a center that is
    // still open after that, so it never reaches the app.
    for (int i = 0; i < 25 && ForegroundCenter() == hwnd; i++) {
        Sleep(20);
    }
    if (ForegroundCenter() == hwnd) {
        PressKeys({VK_ESCAPE});
        Sleep(300);  // closing animation, still off the screen
    }
    SetCenterHidden(false);
    RestoreCenter(hwnd);
}

DWORD WINAPI WorkerThread(LPVOID) {
    if (!IsShellProcess() || FAILED(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) {
        return 0;
    }
    {
        Com<IUIAutomation> uia;
        if (FAILED(CoCreateInstance(__uuidof(CUIAutomation), nullptr, CLSCTX_INPROC_SERVER, __uuidof(IUIAutomation),
                                    reinterpret_cast<void**>(uia.put())))) {
            Log(L"UI Automation unavailable");
            CoUninitialize();
            return 0;
        }
        // The banner's process can stall; without limits a call could hang and block unloading the mod.
        {
            Com<IUIAutomation2> uia2;
            if (SUCCEEDED(uia->QueryInterface(__uuidof(IUIAutomation2), reinterpret_cast<void**>(uia2.put())))) {
                uia2->put_ConnectionTimeout(1000);
                uia2->put_TransactionTimeout(1000);
            }
        }
        // Only now the card window may come (and with it the banner hiding): without a reader, banners stay.
        SetEvent(g_workerReady);
        auto classCondition = [&](const wchar_t* className, Com<IUIAutomationCondition>& condition) {
            VARIANT v{};
            v.vt = VT_BSTR;
            v.bstrVal = SysAllocString(className);
            uia->CreatePropertyCondition(UIA_ClassNamePropertyId, v, condition.put());
            VariantClear(&v);
        };
        Com<IUIAutomationCondition> toastCondition;
        classCondition(L"FlexibleToastView", toastCondition);
        // The notification center: a list item per toast under a header per app.
        Com<IUIAutomationCondition> itemCondition;
        classCondition(L"ListViewItem", itemCondition);
        Com<IUIAutomationCondition> headerCondition;
        classCondition(L"ListViewHeaderItem", headerCondition);
        Com<IUIAutomationCondition> contentCondition;
        NewIdCondition(uia.p, L"Content", contentCondition);
        Com<IUIAutomationCondition> moreCondition;
        NewIdCondition(uia.p, L"SeeMoreLessButton", moreCondition);
        Com<IUIAutomationCondition> expandCondition;
        NewIdCondition(uia.p, L"ExpandButton", expandCondition);
        Com<IUIAutomationCondition> senderCondition;
        NewIdCondition(uia.p, L"SenderName", senderCondition);
        Com<IUIAutomationCondition> titleCondition;
        NewIdCondition(uia.p, L"Title", titleCondition);
        Com<IUIAutomationCondition> textCondition;
        NewIdCondition(uia.p, L"MessageText", textCondition);
        Com<IUIAutomationCondition> dismissCondition;
        NewIdCondition(uia.p, L"DismissButton", dismissCondition);
        Com<IUIAutomationCondition> verbCondition;
        NewIdCondition(uia.p, L"VerbButton", verbCondition);
        Com<IUIAutomationCondition> editCondition;
        NewIdCondition(uia.p, L"Edit", editCondition);
        Com<IUIAutomationCondition> editByType;
        VARIANT kind{}; kind.vt=VT_I4; kind.lVal=UIA_EditControlTypeId;
        uia->CreatePropertyCondition(UIA_ControlTypePropertyId,kind,editByType.put());
        Com<IUIAutomationCondition> buttonByType;
        kind.lVal=UIA_ButtonControlTypeId;
        uia->CreatePropertyCondition(UIA_ControlTypePropertyId,kind,buttonByType.put());

        // Toasts on the banner. The element is needed to click, dismiss or type; runtimeId only saves re-reading
        // the texts while it stays the same.
        struct Known {
            ToastInfo info;
            std::wstring runtimeId;
            IUIAutomationElement* element;
            bool hidden = false;  // its stored card already came and went: the banner shows it late, no second card
            ULONGLONG until = 0;  // a stored toast's card time, kept when the banner takes it over (0: banner's time)
        };
        std::vector<Known> known;
        std::vector<ToastInfo> lastSent;

        // Toasts from the database that the banner hasn't shown yet. Their cards last as long as a banner would;
        // a toast the banner shows meanwhile continues the card and lives on with the banner.
        struct Pending {
            ToastInfo info;
            ULONGLONG until;
        };
        std::vector<Pending> pending;
        std::vector<std::pair<ToastInfo, ULONGLONG>> expired;  // card gone, banner not seen yet (and when)
        long long lastArrival = -1;
        NewStoredToasts(lastArrival);
        ULONGLONG lastDbRead = GetTickCount64();
        auto cardMs = [] {
            UINT seconds = 5;
            SystemParametersInfoW(SPI_GETMESSAGEDURATION, 0, &seconds, 0);
            return (ULONGLONG)seconds * 1000 + 1500;
        };
        // The database changes when a toast comes: that wakes the worker at once.
        HANDLE dbChange = FindFirstChangeNotificationW(NotificationFolder().c_str(), FALSE,
                                                       FILE_NOTIFY_CHANGE_LAST_WRITE | FILE_NOTIFY_CHANGE_SIZE);
        auto findChildren = [](IUIAutomationElement* toast, IUIAutomationCondition* condition) {
            std::vector<IUIAutomationElement*> result;
            Com<IUIAutomationElementArray> array;
            if (condition && SUCCEEDED(toast->FindAll(TreeScope_Descendants, condition, array.put())) && array) {
                int count = 0;
                array->get_Length(&count);
                for (int i = 0; i < count; i++) {
                    IUIAutomationElement* element = nullptr;
                    if (SUCCEEDED(array->GetElement(i, &element)) && element) {
                        result.push_back(element);
                    }
                }
            }
            return result;
        };
        auto release = [](std::vector<IUIAutomationElement*>& elements) {
            for (auto element : elements) {
                element->Release();
            }
        };

        // The toast's item in the open notification center (AddRef'd), or nullptr.
        // A panel reply may go to any toast of the sender (they answer the same chat): with several alike, the
        // newest (the center lists it first) is used, and the app name the center shows isn't required to match.
        bool anyOfSender = false;
        auto centerItem = [&](IUIAutomationElement* root, const ToastInfo& info) {
            std::vector<IUIAutomationElement*> candidates;
            IUIAutomationElement* exact = nullptr;
            int exactCount = 0;
            auto items = findChildren(root, itemCondition.p);
            for (auto item : items) {
                auto title=ChildName(item,titleCondition.p);
                auto body=ChildName(item,contentCondition.p);
                if (body.empty()) body=ChildName(item,textCondition.p);
                if (!SameToast(info,title,body)) continue;
                auto sender=Plain(ChildName(item,senderCondition.p));
                if (!anyOfSender && !sender.empty() && !info.app.empty() && _wcsicmp(sender.c_str(),Plain(info.app).c_str())) continue;
                candidates.push_back(item);
                if (Plain(body) == Plain(info.text)) { exact = item; exactCount++; }
            }
            IUIAutomationElement* found = nullptr;
            if (candidates.size() == 1) found = candidates[0];
            else if (exactCount == 1) found = exact;
            else if (anyOfSender && !candidates.empty()) found = candidates[0];
            if (found) found->AddRef();
            release(items);
            return found;
        };
        // Older toasts of an app are folded under its newest one ("Notifications (+3)").
        auto unfold = [&](IUIAutomationElement* root, const std::wstring& app) {
            auto headers = findChildren(root, headerCondition.p);
            for (auto header : headers) {
                if (Plain(ChildName(header, titleCondition.p)) == Plain(app)) {
                    auto more = findChildren(header, moreCondition.p);
                    for (auto button : more) {
                        InvokeElement(button);
                    }
                    release(more);
                }
            }
            release(headers);
        };
        // Presses a button of a toast (banner or notification center), first putting the reply typed on the card
        // into the toast's reply box.
        auto named=[](IUIAutomationElement* button) {
            BSTR label=nullptr;
            button->get_CurrentName(&label);
            auto s=Plain(label?label:L"");
            SysFreeString(label);
            return s;
        };
        auto editsFor=[&](IUIAutomationElement* toast) {
            auto edits=findChildren(toast,editByType.p);
            if (edits.empty()) edits=findChildren(toast,editCondition.p);
            return edits;
        };
        // 0: no invocation, 1: accepted by Windows, 2: result unknown. Never retry an invocation.
        auto pressButton = [&](IUIAutomationElement* toast, const Command& command) -> int {
            if (command.index<0 || command.index>=(int)command.info.buttons.size()) return 0;
            auto expected=Plain(command.info.buttons[command.index]);
            Com<IUIAutomationValuePattern> value;
            int failure=5;
            if (!command.reply.empty()) {
                for (int attempt=0;attempt<6 && !Stopping() && !value;++attempt) {
                    auto edits=editsFor(toast);
                    if (edits.size()==1) {
                        edits.front()->GetCurrentPatternAs(UIA_ValuePatternId,__uuidof(IUIAutomationValuePattern),
                                                          reinterpret_cast<void**>(value.put()));
                        if (value) edits.front()->SetFocus();
                    }
                    release(edits);
                    if (!value) Sleep(80);
                }
                if (!value) return 5;
                BSTR text=SysAllocString(command.reply.c_str());
                if (!text) return 0;
                HRESULT hr=value->SetValue(text);
                SysFreeString(text);
                if (FAILED(hr)) return 6;
                failure=6;
            }
            for(int tries=0; tries<8 && !Stopping(); ++tries) {
                if (value || tries) Sleep(60);
                if (value) {
                    BSTR now=nullptr;
                    bool filled=SUCCEEDED(value->get_CurrentValue(&now)) && now && command.reply==now;
                    SysFreeString(now);
                    if (!filled) continue;
                }
                auto buttons=findChildren(toast,verbCondition.p);
                bool nativeVerb=!buttons.empty();
                if (!nativeVerb || tries>=3) {
                    release(buttons);
                    buttons=findChildren(toast,buttonByType.p);
                    nativeVerb=false;
                }
                failure=7;
                IUIAutomationElement* target=nullptr;
                for (auto button:buttons) {
                    auto label=named(button);
                    if ((!expected.empty() && !_wcsicmp(expected.c_str(),label.c_str())) ||
                        (nativeVerb && buttons.size()==1 && command.info.buttons.size()==1 && label.empty())) {
                        if (target) { target=nullptr; break; }
                        target=button;
                    }
                }
                BOOL enabled=FALSE;
                if (target) failure=8;
                if (target && SUCCEEDED(target->get_CurrentIsEnabled(&enabled)) && enabled) {
                    bool ok=InvokeElement(target);
                    release(buttons);
                    if (!ok) return 2;
                    if (value) {
                        // Some providers report S_OK but leave the draft untouched.
                        for (int i=0;i<6;i++) {
                            Sleep(70);
                            BSTR after=nullptr;
                            HRESULT read=value->get_CurrentValue(&after);
                            bool consumed=read==UIA_E_ELEMENTNOTAVAILABLE || (SUCCEEDED(read) && (!after || !*after));
                            SysFreeString(after);
                            if (consumed) return 1;
                        }
                        return 2;
                    }
                    return 1;
                }
                release(buttons);
            }
            return failure;
        };
        // Does the card's action in the notification center. False if the toast wasn't found there.
        auto centerCommand = [&](const ToastInfo& info, const Command& command) -> int {
            HWND hwnd = OpenCenter();
            if (!hwnd) {
                return 3;
            }
            int done = 4;
            Com<IUIAutomationElement> root;
            if (SUCCEEDED(uia->ElementFromHandle(hwnd, root.put())) && root) {
                IUIAutomationElement* item = nullptr;
                // The list fills in a moment after opening.
                for (int attempt = 0; attempt < 8 && !item && !Stopping(); attempt++) {
                    if (attempt) {
                        Sleep(150);
                    }
                    if (attempt == 3) {
                        unfold(root.p, info.app);
                        Sleep(250);
                    }
                    item = centerItem(root.p, info);
                }
                if (item && command.action == Action::Open) {
                    InvokeElement(item);
                    done = true;
                } else if (item && command.action == Action::Dismiss) {
                    auto targets = findChildren(item, dismissCondition.p);
                    if (!targets.empty()) {
                        InvokeElement(targets[0]);
                        done = true;
                    }
                    release(targets);
                } else if (item) {
                    // Buttons and the reply box show only when the item is expanded, which builds it anew.
                    auto verbs = findChildren(item, verbCondition.p);
                    auto inputs=editsFor(item);
                    bool needInput=!command.reply.empty() && inputs.empty();
                    release(inputs);
                    if ((verbs.empty() && command.reply.empty()) || needInput) {
                        auto expand = findChildren(item, expandCondition.p);
                        if (!expand.empty()) {
                            InvokeElement(expand[0]);
                            Sleep(300);
                            if (IUIAutomationElement* fresh = centerItem(root.p, info)) {
                                item->Release();
                                item = fresh;
                            }
                        }
                        release(expand);
                    }
                    release(verbs);
                    done = pressButton(item, command);
                }
                if (item) {
                    item->Release();
                }
            }
            Log(L"Center %s %d: %s", done ? L"did" : L"didn't find", (int)command.action, info.title.c_str());
            if (done && !command.reply.empty()) Sleep(250);
            CloseCenter(hwnd);
            return done;
        };

        bool busy = true;  // a banner was up on the last pass (or this is the first pass)
        bool centerChecked = false;
        HANDLE waits[] = {g_stopEvent, g_wakeEvent, dbChange};
        DWORD waitCount = dbChange != INVALID_HANDLE_VALUE ? 3 : 2;
        DWORD woke;
        while ((woke = WaitForMultipleObjects(waitCount, waits, FALSE,
                                              busy || !pending.empty() ? kBannerMs : kIdleMs)) != WAIT_OBJECT_0) {
            if (woke == WAIT_OBJECT_0 + 2) {
                FindNextChangeNotification(dbChange);
            }
            if (!centerChecked && g_shellPid) {
                RestoreLostCenter(g_shellPid);
                centerChecked = true;
            }
            if (!busy) {
                // ShellExperienceHost restarts (or starts late): its window events need a new hook.
                DWORD pid = BannerProcess();
                HWND window = g_window;
                if (pid && pid != g_shellPid && window) {
                    PostMessage(window, WM_APP_REHOOK, 0, 0);
                }
            }
            std::vector<Command> commands;
            {
                std::lock_guard<std::mutex> lock(g_mutex);
                commands.swap(g_commands);
            }
            for (auto& command : commands) {
                if (Stopping()) {
                    break;
                }
                if (!command.lookupAumid.empty()) {
                    anyOfSender = true;
                    int result = FindReplyToast(command) ? centerCommand(command.info, command) : 9;
                    anyOfSender = false;

                    PostMessageW(command.notify, WM_APP + 319, 0, result);
                    continue;
                }
                const std::wstring& id = command.info.id;
                auto onBanner = std::find_if(known.begin(), known.end(), [&](const Known& k) { return k.info.id == id; });
                if (command.ticket) {
                    int result=0;
                    if (onBanner!=known.end() &&
                        SameToast(command.info,ChildName(onBanner->element,titleCondition.p),ChildName(onBanner->element,textCondition.p)))
                        result=pressButton(onBanner->element,command);
                    if (result!=1 && result!=2) {
                        int viaCenter=centerCommand(command.info,command);
                        if (viaCenter==1 || viaCenter==2 || !result || viaCenter>result) result=viaCenter;
                    }

                    if (HWND window=g_window.load()) PostMessageW(window,WM_WP_REPLY,command.ticket,result);
                    if (result==1 && onBanner!=known.end()) onBanner->until=0;
                    continue;
                }
                if (onBanner != known.end()) {
                    onBanner->until = 0;  // handled: its card goes with the banner
                    if (command.action == Action::Button) {
                        pressButton(onBanner->element, command);
                    } else if (command.action == Action::Dismiss) {
                        auto targets = findChildren(onBanner->element, dismissCondition.p);
                        if (!targets.empty()) {
                            InvokeElement(targets[0]);
                        }
                        release(targets);
                    } else {
                        InvokeElement(onBanner->element);
                    }
                    continue;
                }
                // Not on the banner (still queued, or the banner already let it go): through the notification
                // center. × only closes the card, the toast stays there (as for banner toasts).
                if (command.action != Action::Dismiss) {
                    centerCommand(command.info, command);
                }
                auto waiting = std::find_if(pending.begin(), pending.end(),
                                            [&](const Pending& p) { return p.info.id == id; });
                if (waiting != pending.end()) {
                    expired.push_back({waiting->info, GetTickCount64()});
                    pending.erase(waiting);
                }
            }

            // New stored toasts (the same pass reads the banner after this, so a toast shown at once is matched).
            // The folder change notification comes late or not at all for the database's writes, so it is read on
            // every pass while toasts are on the screen (every kBannerMs), and otherwise when something woke the
            // worker (a banner showing, the folder changing) or every kIdleMs.
            ULONGLONG now = GetTickCount64();
            std::vector<ToastInfo> stored;
            if (woke != WAIT_TIMEOUT || busy || !pending.empty() || now - lastDbRead >= kIdleMs) {
                stored = NewStoredToasts(lastArrival);
                lastDbRead = now;
            }
            for (auto& info : stored) {
                bool shown = std::any_of(known.begin(), known.end(),
                                         [&](const Known& k) { return SameToast(info, k.info.title, k.info.text); });
                Log(L"Stored toast %s: %s (%zu chars)%s", info.app.c_str(), info.title.c_str(), info.text.size(),
                    shown ? L" (already on the banner)" : L"");
                if (!shown) {
                    pending.push_back({info, now + cardMs()});
                }
            }
            std::vector<long long> arrivals;
            for (auto& p : pending) {
                if (p.info.arrival) {
                    arrivals.push_back(p.info.arrival);
                }
            }
            std::vector<long long> taken = StoredToastsGone(arrivals);
            for (auto it = pending.begin(); it != pending.end();) {
                // The app took its toast back (a call answered or declined in the app, a message read): no card.
                if (it->info.arrival && std::find(taken.begin(), taken.end(), it->info.arrival) != taken.end()) {
                    Log(L"Stored toast removed by the app: %s", it->info.title.c_str());
                    it = pending.erase(it);
                    continue;
                }
                // Priority toasts (reminders, calls) wait for the banner, which keeps them until handled.
                if (now < it->until || now < g_holdUntil || (it->info.priority && now < it->until + 10 * 60 * 1000)) {
                    ++it;
                    continue;
                }
                expired.push_back({it->info, now});
                it = pending.erase(it);
            }
            std::erase_if(expired, [&](const auto& e) { return now - e.second > 2 * 60 * 1000; });

            std::vector<Known> current;
            HWND banner = FindVisibleBanner();
            busy = banner != nullptr;
            if (banner) {
                Com<IUIAutomationElement> root;
                Com<IUIAutomationElementArray> toasts;
                if (SUCCEEDED(uia->ElementFromHandle(banner, root.put())) && root &&
                    SUCCEEDED(root->FindAll(TreeScope_Descendants, toastCondition.p, toasts.put())) && toasts) {
                    int count = 0;
                    toasts->get_Length(&count);
                    // Each UIA call can take up to its timeout when the banner's process hangs, so unloading
                    // the mod doesn't wait for the whole pass.
                    for (int i = 0; i < count && !Stopping(); i++) {
                        IUIAutomationElement* element = nullptr;
                        if (FAILED(toasts->GetElement(i, &element)) || !element) {
                            continue;
                        }
                        std::wstring runtimeId = RuntimeId(element);
                        auto same = std::find_if(known.begin(), known.end(),
                                                 [&](const Known& k) { return k.runtimeId == runtimeId; });
                        ToastInfo info;
                        // An app can update a toast in place (Discord does for messages sent in a row): the
                        // element and its runtimeId stay, only the texts change, so they are compared every pass.
                        std::wstring title = ChildName(element, titleCondition.p);
                        std::wstring text = ChildName(element, textCondition.p);
                        bool hidden = false;
                        ULONGLONG until = 0;
                        if (same != known.end() && same->info.title == title && same->info.text == text) {
                            info = same->info;
                            hidden = same->hidden;
                            until = same->until;
                        } else {
                            info.app = same != known.end() ? same->info.app : ChildName(element, senderCondition.p);
                            info.title = title;
                            info.text = text;

                            if (Stopping()) {
                                element->Release();  // a new toast takes many UIA calls; don't make unloading wait
                                break;
                            }
                            std::wstring key = info.app + L"\n" + info.title + L"\n" + info.text + L"#";
                            int n = (int)std::count_if(current.begin(), current.end(), [&](const Known& k) {
                                return k.info.id.rfind(key, 0) == 0;
                            });
                            info.id = key + std::to_wstring(n);
                            // A stored toast reaching the banner: the card it already has goes on (or, if that card
                            // is gone, none comes back).
                            std::wstring image;
                            auto waiting = std::find_if(pending.begin(), pending.end(), [&](const Pending& p) {
                                return SameToast(p.info, title, text);
                            });
                            auto gone = std::find_if(expired.begin(), expired.end(), [&](const auto& e) {
                                return SameToast(e.first, title, text);
                            });
                            if (waiting != pending.end()) {
                                info.id = waiting->info.id;
                                info.arrival = waiting->info.arrival;
                                image = waiting->info.image;
                                info.aumid = waiting->info.aumid;
                                info.silent = waiting->info.silent;
                                info.sound = waiting->info.sound;
                                info.appSound = waiting->info.appSound;
                                until = waiting->until;
                                pending.erase(waiting);
                            } else if (gone != expired.end()) {
                                info.id = gone->first.id;
                                info.arrival = gone->first.arrival;
                                hidden = true;
                                expired.erase(gone);
                            }
                            auto old = std::find_if(known.begin(), known.end(),
                                                    [&](const Known& k) { return k.info.id == info.id; });
                            if (old != known.end()) {
                                info = old->info;
                                hidden = old->hidden;
                                until = old->until;
                            } else {
                                info.image = image;
                                if (image.empty() && info.aumid.empty() && (!Plain(title).empty() || !Plain(text).empty()))
                                    info.image = FindAvatar(info.title, info.text, &info);
                                BSTR automationId = nullptr;
                                element->get_CurrentAutomationId(&automationId);
                                info.priority = automationId && wcsncmp(automationId, L"PriorityToastView", 17) == 0;
                                SysFreeString(automationId);
                                auto buttons = findChildren(element, verbCondition.p);
                                for (auto button : buttons) {
                                    BSTR name = nullptr;
                                    button->get_CurrentName(&name);
                                    info.buttons.push_back(name ? name : L"");
                                    SysFreeString(name);
                                }
                                release(buttons);
                                auto edits = findChildren(element, editCondition.p);
                                info.hasInput = !edits.empty();
                                release(edits);
                                info.placeholder = ChildName(element, editCondition.p);
                                Log(L"Toast %s: %s (%zu chars) [%s] %d buttons%s%s", info.app.c_str(), info.title.c_str(),
                                    info.text.size(), info.image.c_str(), (int)info.buttons.size(),
                                    info.hasInput ? L", reply box" : L"",
                                    hidden                              ? L" (its card already went)"
                                    : info.id.rfind(L"stored#", 0) == 0 ? L" (continues its card)"
                                                                        : L"");
                            }
                        }
                        // Its card ends on time unless it waits to be handled (the card keeps itself while the user
                        // types in it).
                        if (until && GetTickCount64() > until && GetTickCount64() >= g_holdUntil && !info.priority) {
                            hidden = true;
                        }
                        current.push_back({info, runtimeId, element, hidden, until});
                    }
                }
            }
            for (auto& k : known) {
                // The banner drops a toast before its card's time is up when the notification center opens (the
                // mod's own Win+N too): the card stays, now acting through the center.
                bool kept = std::any_of(current.begin(), current.end(),
                                        [&](const Known& c) { return c.info.id == k.info.id; });
                // Also when its time ran out under the mouse: the card waits for the mouse to leave.
                ULONGLONG tick = GetTickCount64();
                if (!kept && !k.hidden && ((k.until && tick < k.until) || (tick < g_holdUntil && !k.info.priority))) {
                    pending.push_back({k.info, k.until});
                }
                k.element->Release();
            }
            known.swap(current);
            if (Stopping()) {
                break;  // the pass may be incomplete
            }

            std::vector<ToastInfo> infos;
            for (auto& k : known) {
                if (!k.hidden && !EmptyChatShell(k.info)) {
                    infos.push_back(k.info);
                }
            }
            for (auto& p : pending) {
                if (!EmptyChatShell(p.info)) infos.push_back(p.info);
            }
            bool changed = infos.size() != lastSent.size() ||
                           !std::equal(infos.begin(), infos.end(), lastSent.begin(),
                                       [](const ToastInfo& a, const ToastInfo& b) { return a.id == b.id; });
            if (changed) {
                {
                    std::lock_guard<std::mutex> lock(g_mutex);
                    g_snapshot = infos;
                }
                lastSent = infos;
                if (HWND window = g_window) {
                    PostMessage(window, WM_APP_SNAPSHOT, 0, 0);
                }
            }
        }
        for (auto& k : known) {
            k.element->Release();
        }
        if (dbChange != INVALID_HANDLE_VALUE) {
            FindCloseChangeNotification(dbChange);
        }
        CloseNotificationDb();
    }
    CoUninitialize();
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// Drawing: one layered, never-activated window in a bottom corner with a stack of cards:
// newest at the bottom, slides in from the right, fades out. Buttons and the reply box sit under the text.

constexpr float kPad = 10;
constexpr float kCardPadX = 18, kCardPadY = 16, kAvatar = 42, kGap = 14;
constexpr float kFontSize = 14, kLine = 20;
constexpr float kFieldHeight = 34, kRowGap = 10, kFieldRadius = 17, kButtonGap = 8;
constexpr DWORD kInMs = 280, kOutMs = 400;
// Playful style: pop in from the corner, shrink away, glide to a new place, bounce a pressed button.
constexpr DWORD kPopInMs = 380, kPopOutMs = 260, kShiftMs = 420, kPressMs = 380;

// Mod settings (WindhawkModSettings). Sizes are in CSS pixels; "size" scales all of them.
enum class ThemeChoice { Auto, Dark, Light };
enum class AvatarShape { Circle, Rounded, Square };
constexpr UINT32 kNoColor = 0xFFFFFFFF;

struct AppRule {
    std::wstring app;
    bool mute = false;
    bool buttons = true, replyBox = true, avatar = true;
};

struct Settings {
    bool followShell = true, followCorner = true;
    ThemeChoice theme = ThemeChoice::Auto;
    float zoom = 1.3f;
    float maxLines = 4;  // longer messages make the card taller up to this; the rest is cut with an ellipsis
    float width = 360;   // window width; cards are width - 2 * kPad wide
    float radius = 12;
    float opacity = 1;
    UINT32 cardColor = kNoColor, textColor = kNoColor;
    float margin = 0;
    bool showAvatars = true;
    AvatarShape avatarShape = AvatarShape::Circle;
    bool appName = false;
    DWORD inMs = kInMs, outMs = kOutMs;  // 0 without animation
    bool playful = true;                 // never with animation off
    DWORD popInMs = kPopInMs, popOutMs = kPopOutMs, shiftMs = kShiftMs, pressMs = kPressMs;
    int maxCards = 5;
    bool cursorMonitor = true;
    bool top = false, left = false;  // corner
    bool showActions = true;
    bool highlightPriority = true;
    bool copyCodes = true;
    bool copyInSystemLanguage = true;
    bool markdown = true;
    int soundMode = 0;  // 0 when the card shows, 1 as Windows plays it, 2 none
    std::wstring soundFile;
    UINT32 priorityColor = 0xF0A020;  // reminders, alarms, calls
    std::vector<AppRule> rules;
} g_settings;

// The sound mode for CreateFileW_Hook, which runs on ShellExperienceHost's threads while settings load on another.
std::atomic<int> g_soundMode{0};

std::wstring StringSetting(const wchar_t* name) {
    return WindhawkUtils::StringSetting(Wh_GetStringSetting(name)).get();
}

// "#RRGGBB" or "RRGGBB"; kNoColor when empty or invalid.
UINT32 ColorSetting(const wchar_t* name) {
    std::wstring color = StringSetting(name);
    if (!color.empty() && color[0] == L'#') {
        color.erase(0, 1);
    }
    if (color.size() == 6 && color.find_first_not_of(L"0123456789abcdefABCDEF") == std::wstring::npos) {
        return wcstoul(color.c_str(), nullptr, 16);
    }
    return kNoColor;
}

// The rule for an app, or the default one (everything on).
AppRule RuleFor(const std::wstring& app) {
    for (const AppRule& rule : g_settings.rules) {
        if (_wcsicmp(rule.app.c_str(), app.c_str()) == 0) {
            return rule;
        }
    }
    return {};
}

void LoadMutedForever();

void LoadSettings() {
    Settings s;
    std::wstring theme = StringSetting(L"appearance.theme");
    s.followShell = theme.empty() || theme == L"winpulse";
    s.theme = theme == L"dark" ? ThemeChoice::Dark : theme == L"light" ? ThemeChoice::Light : ThemeChoice::Auto;
    if (int size = Wh_GetIntSetting(L"appearance.size")) {
        s.zoom = std::clamp(size, 80, 200) / 100.0f;
    }
    if (int lines = Wh_GetIntSetting(L"appearance.maxLines")) {
        s.maxLines = (float)std::clamp(lines, 1, 10);
    }
    s.cursorMonitor = StringSetting(L"position.monitor") != L"primary";
    std::wstring corner = StringSetting(L"position.corner");
    s.followCorner = corner.empty() || corner == L"shell";
    s.top = s.followCorner || corner.rfind(L"top",0)==0;
    s.left = corner.find(L"Left") != std::wstring::npos;
    s.showActions = Wh_GetIntSetting(L"behavior.showActions") != 0;
    s.highlightPriority = Wh_GetIntSetting(L"behavior.highlightPriority") != 0;
    s.copyCodes = Wh_GetIntSetting(L"behavior.copyCodes") != 0;
    s.copyInSystemLanguage = Wh_GetIntSetting(L"behavior.copyInSystemLanguage") != 0;
    s.markdown = Wh_GetIntSetting(L"behavior.markdown") != 0;
    std::wstring soundMode = StringSetting(L"sound.mode");
    s.soundMode = soundMode == L"windows" ? 1 : soundMode == L"off" ? 2 : 0;
    g_soundMode = s.soundMode;
    s.soundFile = StringSetting(L"sound.file");
    if (s.soundFile.size() >= 2 && s.soundFile.front() == L'"' && s.soundFile.back() == L'"') {
        s.soundFile = s.soundFile.substr(1, s.soundFile.size() - 2);  // "Copy as path" adds quotes
    }
    if (UINT32 color = ColorSetting(L"behavior.priorityColor"); color != kNoColor) {
        s.priorityColor = color;
    }
    // A missing number reads as 0, so only values in range replace the defaults.
    int width = Wh_GetIntSetting(L"appearance.width");
    if (width) {
        s.width = (float)std::clamp(width, 280, 600);
    }
    s.radius = (float)std::clamp(Wh_GetIntSetting(L"appearance.cornerRadius"), 0, 24);
    if (int opacity = Wh_GetIntSetting(L"appearance.opacity")) {
        s.opacity = std::clamp(opacity, 30, 100) / 100.0f;
    }
    s.cardColor = ColorSetting(L"appearance.cardColor");
    s.textColor = ColorSetting(L"appearance.textColor");
    s.margin = (float)std::clamp(Wh_GetIntSetting(L"appearance.margin"), 0, 200);
    s.showAvatars = Wh_GetIntSetting(L"avatars.show") != 0;
    std::wstring shape = StringSetting(L"avatars.shape");
    s.avatarShape = shape == L"rounded" ? AvatarShape::Rounded : shape == L"square" ? AvatarShape::Square
                                                                                   : AvatarShape::Circle;
    s.appName = Wh_GetIntSetting(L"avatars.appName") != 0;
    if (!Wh_GetIntSetting(L"animation.enabled")) {
        s.inMs = s.outMs = 0;
        s.playful = false;
    } else {
        s.playful = Wh_GetIntSetting(L"animation.playful") != 0;
        if (int speed = Wh_GetIntSetting(L"animation.speed")) {
            speed = std::clamp(speed, 25, 400);
            s.inMs = kInMs * 100 / speed;
            s.outMs = kOutMs * 100 / speed;
            s.popInMs = kPopInMs * 100 / speed;
            s.popOutMs = kPopOutMs * 100 / speed;
            s.shiftMs = kShiftMs * 100 / speed;
            s.pressMs = kPressMs * 100 / speed;
        }
    }
    if (int maxCards = Wh_GetIntSetting(L"animation.maxCards")) {
        s.maxCards = std::clamp(maxCards, 1, 10);
    }
    for (int i = 0; i < 100; i++) {
        AppRule rule;
        rule.app = WindhawkUtils::StringSetting(Wh_GetStringSetting(L"appRules[%d].app", i)).get();
        if (rule.app.empty()) {
            break;
        }
        rule.mute = std::wstring(WindhawkUtils::StringSetting(Wh_GetStringSetting(L"appRules[%d].show", i)).get()) ==
                    L"mute";
        rule.buttons = Wh_GetIntSetting(L"appRules[%d].buttons", i) != 0;
        rule.replyBox = Wh_GetIntSetting(L"appRules[%d].replyBox", i) != 0;
        rule.avatar = Wh_GetIntSetting(L"appRules[%d].avatar", i) != 0;
        s.rules.push_back(rule);
    }
    g_settings = s;
    if (g_explorer) {  // only the shell's Explorer draws cards; the other process needs no list
        LoadMutedForever();
    }
    Log(L"Settings: theme %d, size %d%%, %d lines, width %d, %s monitor, corner %s%s, actions %d, priority %d #%06X, "
        L"%d rules",
        (int)s.theme, (int)(s.zoom * 100 + 0.5f), (int)s.maxLines, (int)s.width,
        s.cursorMonitor ? L"cursor" : L"primary", s.top ? L"top" : L"bottom", s.left ? L"Left" : L"Right",
        s.showActions, s.highlightPriority, s.priorityColor, (int)s.rules.size());
}

// Black cards in dark mode, white ones in light mode.
struct Theme {
    UINT32 card, cardHover, border, ink, field, fieldHover;
    float borderAlpha;
    UINT32 accent=0xd5baff, body=0xccc4d0, chipInk=0xe9ddf8;
};
constexpr Theme kDark{0x000000, 0x121212, 0x3a3b3c, 0xe4e6eb, 0x1c1c1d, 0x2a2b2c, 0.9f};
constexpr Theme kLight{0xffffff, 0xf2f2f2, 0x808080, 0x050505, 0xf0f2f5, 0xe4e6eb, 0.25f};

// a + (b - a) * t per channel.
UINT32 Mix(UINT32 a, UINT32 b, float t) {
    UINT32 result = 0;
    for (int shift = 0; shift <= 16; shift += 8) {
        float x = (float)((a >> shift) & 0xff), y = (float)((b >> shift) & 0xff);
        result |= (UINT32)(x + (y - x) * t + 0.5f) << shift;
    }
    return result;
}

// The theme with the colors from the settings; hover and field shades are derived from the card color.
Theme CustomTheme(Theme theme) {
    if (g_settings.textColor != kNoColor) {
        theme.ink = g_settings.textColor;
    }
    if (g_settings.cardColor != kNoColor) {
        theme.card = g_settings.cardColor;
        theme.cardHover = Mix(theme.card, theme.ink, 0.07f);
        theme.field = Mix(theme.card, theme.ink, 0.11f);
        theme.fieldHover = Mix(theme.card, theme.ink, 0.17f);
    }
    return theme;
}

bool SystemUsesLightTheme() {
    DWORD value = 0, size = sizeof(value);
    return RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                        L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &value, &size) == ERROR_SUCCESS &&
           value != 0;
}

int g_barInset = 0;
// The shell's do not disturb (WP.Dnd, WP.DndSound on its message window): no cards and, when it says so, no sounds.
bool ShellDnd(bool* silenceSounds = nullptr) {
    HWND host = FindWindowW(L"PebbleShellMsg", nullptr);
    if (!host) return false;
    bool on = (uintptr_t)GetPropW(host, L"WP.Dnd") == 2;
    if (silenceSounds) *silenceSounds = (uintptr_t)GetPropW(host, L"WP.DndSound") != 1;
    return on;
}

Theme CurrentTheme() {
    HWND host=FindWindowW(L"PebbleShellMsg",nullptr);
    auto read=[&](PCWSTR key, UINT32 fallback) {
        auto v=host ? (uintptr_t)GetPropW(host,key) : 0;
        return v && v<=0x1000000 ? UINT32(v-1) : fallback;
    };
    g_barInset = (int)std::min(96u,read(L"WP.Top",0));
    // The shell's pop-up size setting (its settings window) wins over this part's own appearance.size.
    if (UINT32 size=read(L"WP.Size",0)) g_settings.zoom=std::clamp<UINT32>(size,50,150)/100.0f;
    if (g_settings.followCorner) {
        UINT32 pos=read(L"WP.Corner",0);
        g_settings.top=!(pos&2);
        g_settings.left=(pos&1)!=0;
    }
    bool light=g_settings.theme==ThemeChoice::Light ||
               (g_settings.theme==ThemeChoice::Auto && SystemUsesLightTheme());
    Theme t=light?kLight:kDark;
    if (g_settings.followShell && host) {
        t.card=read(L"WP.Card",t.card);
        t.cardHover=read(L"WP.Hover",t.cardHover);
        t.ink=read(L"WP.Text",t.ink);
        t.border=read(L"WP.Border",t.border);
        t.borderAlpha=.55f;
        t.field=read(L"WP.Chip",t.field);
        t.chipInk=read(L"WP.ChipText",t.ink);
        t.accent=read(L"WP.Accent",t.ink);
        t.body=read(L"WP.Body",t.ink);
        t.fieldHover=Mix(t.field,t.chipInk,.12f);
    } else {
        t.body=t.chipInk=t.ink;
        t.accent=light?0x6750a4:0xd0bcff;
    }
    t=CustomTheme(t);
    if (g_settings.cardColor!=kNoColor || g_settings.textColor!=kNoColor)
        t.body=t.chipInk=t.accent=t.ink;
    return t;
}

enum class Part { None, Body, Close, Mute, MuteChoice, Button, Input };

// The moon button's list of times (an in-card list: a popup menu in explorer.exe comes up empty).
struct MuteTime {
    const wchar_t* label;
    ULONGLONG minutes;
};
constexpr ULONGLONG kMuteForever = 0;  // minutes of the last choice (∞): kept in the mod's storage
constexpr MuteTime kMuteTimes[] = {
    {L"15 min", 15}, {L"1 h", 60}, {L"8 h", 8 * 60}, {L"24 h", 24 * 60}, {L"∞", kMuteForever}};
constexpr int kMuteTimeCount = (int)(sizeof(kMuteTimes) / sizeof(kMuteTimes[0]));
constexpr float kMuteLabelLeft = 30, kMuteLabelWidth = 64;

// Apps muted from a card's moon button for a while, until a tick count (GetTickCount64). Only in memory: a restart
// clears it.
std::vector<std::pair<std::wstring, ULONGLONG>> g_muted;
// Apps muted for good (∞), saved in the mod's storage as one value per app (mutedForever0, 1, ...) and a count: the
// portable version keeps storage in an INI file, which can't hold line breaks. Flipping the "unmuteAll" setting
// (either way) empties the list: its last seen value is stored too, and LoadSettings compares them.
std::vector<std::wstring> g_mutedForever;
constexpr wchar_t kMutedForeverCountKey[] = L"mutedForeverCount";
constexpr wchar_t kUnmuteSeenKey[] = L"unmuteAllSeen";

void SaveMutedForever() {
    int count = 0;
    for (const std::wstring& app : g_mutedForever) {
        WCHAR name[32];
        swprintf_s(name, L"mutedForever%d", count++);
        Wh_SetStringValue(name, app.c_str());
    }
    Wh_SetIntValue(kMutedForeverCountKey, count);
}

void LoadMutedForever() {
    g_mutedForever.clear();
    int unmuteAll = Wh_GetIntSetting(L"behavior.unmuteAll") != 0;
    if (Wh_GetIntValue(kUnmuteSeenKey, 0) != unmuteAll) {
        Wh_SetIntValue(kUnmuteSeenKey, unmuteAll);
        Wh_SetIntValue(kMutedForeverCountKey, 0);
        Log(L"Unmuted all apps muted for good");
        return;
    }
    int count = Wh_GetIntValue(kMutedForeverCountKey, 0);
    for (int i = 0; i < count; i++) {
        WCHAR name[32], app[512] = L"";
        swprintf_s(name, L"mutedForever%d", i);
        if (Wh_GetStringValue(name, app, ARRAYSIZE(app)) && *app) {
            g_mutedForever.push_back(app);
        }
    }
}

bool AppMuted(const std::wstring& app) {
    auto same = [&](const std::wstring& other) { return _wcsicmp(other.c_str(), app.c_str()) == 0; };
    if (std::any_of(g_mutedForever.begin(), g_mutedForever.end(), same)) {
        return true;
    }
    ULONGLONG now = GetTickCount64();
    std::erase_if(g_muted, [&](const auto& m) { return m.second <= now; });
    return std::any_of(g_muted.begin(), g_muted.end(), [&](const auto& m) { return same(m.first); });
}

bool PolishUI() {
    return PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_POLISH;
}

struct Hit {
    int card = -1;
    Part part = Part::None;
    int index = 0;
    bool operator==(const Hit&) const = default;
};

struct Card {
    unsigned ticket=0;
    int failed=0;
    bool preview = false;
    ToastInfo info;
    IDWriteTextLayout* title = nullptr;
    IDWriteTextLayout* text = nullptr;
    ID2D1Bitmap* avatar = nullptr;
    ID2D1Bitmap* sourceIcon = nullptr;
    bool showAvatar = true;   // the avatars setting and the app's rule
    bool waitsForUser = false;  // a reminder, alarm or call (with or without the highlight setting)
    float contentHeight = 0;  // avatar and texts, without buttons and the reply box
    float height = 0;
    ULONGLONG shownAt = 0;
    ULONGLONG goneAt = 0;  // 0 while the system banner still has the toast
    float top = 0;         // last drawn position, for hit testing
    std::wstring code;     // one-time code found in the text, copied by the mod's own last button
    int copyButton = -1;   // its index in info.buttons (after the app's buttons), -1 if none
    ULONGLONG copiedAt = 0;  // the copy button was pressed: it reads "Copied" for a moment, then the card goes
    // Playful style: distance of the card's top from the corner's edge (glides between edgeFrom and edgeTo).
    float edgeFrom = -1, edgeTo = -1;
    ULONGLONG shiftAt = 0;
    int pressedButton = -1;  // bounces for a moment after a press
    ULONGLONG pressedAt = 0;
    bool muteOpen = false;  // the moon button's list of times covers the card
    float dragX = 0;        // dragged sideways: past a third of the width it is dismissed
    float flingFrom = 0;    // released: dragX glides from here, off the side (flingOut) or back to 0
    ULONGLONG flingAt = 0;
    bool flingOut = false;
    ULONGLONG mutedAt = 0;  // a time was picked: the card says until when for a moment, then goes
    std::wstring mutedNote;
};

constexpr ULONGLONG kMutedMs = 1800;
constexpr DWORD kFlingMs = 230, kSpringMs = 320;  // a released swipe: thrown away, or back into place

// A time in the open mute list, in card coordinates: one row, between the label and the close button.
D2D1_RECT_F MuteChoiceRect(const Card& card, int index, float cardWidth) {
    float left = kMuteLabelLeft + kMuteLabelWidth, right = cardWidth - 30;
    float width = (right - left - kButtonGap * (kMuteTimeCount - 1)) / kMuteTimeCount;
    float x = left + index * (width + kButtonGap), y = card.height / 2 - kFieldHeight / 2;
    return {x, y, x + width, y + kFieldHeight};
}

constexpr ULONGLONG kCopiedMs = 900;

std::vector<Card> g_cards;
int g_dragCard = -1;      // card being swiped (index in g_cards)
float g_dragStart = 0;
bool g_dragMoved = false;
std::vector<std::wstring> g_skipped;  // ids of toasts shown without a card (see ApplySnapshot)
Hit g_hover;
Theme g_theme = kDark;
HMONITOR g_monitor = nullptr;  // where the current stack is shown

ID2D1Factory* g_d2d = nullptr;
IDWriteFactory* g_dwrite = nullptr;
IWICImagingFactory* g_wic = nullptr;
IDWriteTextFormat* g_titleFormat = nullptr;
IDWriteTextFormat* g_textFormat = nullptr;
IDWriteTextFormat* g_letterFormat = nullptr;
IDWriteTextFormat* g_buttonFormat = nullptr;  // centered, one line
IDWriteTextFormat* g_iconFormat = nullptr;    // Segoe Fluent Icons (MDL2 Assets on older systems), centered
IDWriteTextFormat* g_bigIconFormat = nullptr; // the same, avatar-sized
IDWriteTextFormat* g_fieldFormat = nullptr;   // reply box: left, vertically centered, one line
ID2D1DCRenderTarget* g_target = nullptr;
HDC g_memDC = nullptr;
HBITMAP g_bitmap = nullptr;
HGDIOBJ g_originalBitmap = nullptr;
SIZE g_bitmapSize{};

HMONITOR Monitor() {
    return g_monitor ? g_monitor : MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
}

float Scale() {
    UINT dpiX = 96, dpiY = 96;
    GetDpiForMonitor(Monitor(), MDT_EFFECTIVE_DPI, &dpiX, &dpiY);
    return dpiX / 96.0f * g_settings.zoom;
}

RECT WorkArea() {
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfo(Monitor(), &mi);
    if (g_settings.top)
        mi.rcWork.top=std::max(mi.rcWork.top,mi.rcMonitor.top+LONG(g_barInset*Scale()/g_settings.zoom+.5f));
    return mi.rcWork;
}

// Milliseconds for animations. GetTickCount64 only moves every ~15.6 ms, so on a 144 Hz screen several frames in a
// row would draw the same step.
ULONGLONG NowMs() {
    static LARGE_INTEGER frequency = [] {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        return f;
    }();
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return (ULONGLONG)(counter.QuadPart * 1000 / frequency.QuadPart);
}

// How far an animation of ms milliseconds is after elapsed ones, 0 to 1 (done at once when ms is 0).
float Progress(ULONGLONG elapsed, DWORD ms) {
    return ms ? std::clamp(elapsed / (float)ms, 0.0f, 1.0f) : 1.0f;
}

float EaseOut(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    return 1 - (1 - t) * (1 - t) * (1 - t);
}

// Ease-out that overshoots a little before settling.
float EaseOutBack(float t) {
    t = std::clamp(t, 0.0f, 1.0f) - 1;
    const float c = 1.2f;
    return 1 + (c + 1) * t * t * t + c * t * t;
}

// A value through keyframes {time 0..1, value}, smoothed within each segment.
float Keyframes(float t, std::initializer_list<std::pair<float, float>> keys) {
    auto prev = *keys.begin();
    for (auto key : keys) {
        if (t <= key.first) {
            if (key.first <= prev.first) {
                return key.second;
            }
            float u = (t - prev.first) / (key.first - prev.first);
            u = u * u * (3 - 2 * u);
            return prev.second + (key.second - prev.second) * u;
        }
        prev = key;
    }
    return prev.second;
}

// Playful animations: the setting, unless Windows animation effects are off (checked at most once a second).
bool Playful() {
    static ULONGLONG checkedAt = 0;
    static BOOL systemOn = TRUE;
    ULONGLONG now = NowMs();
    if (!checkedAt || now - checkedAt > 1000) {
        checkedAt = now;
        if (!SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &systemOn, 0)) {
            systemOn = TRUE;
        }
    }
    return g_settings.playful && systemOn;
}

DWORD OutMs() {
    return Playful() ? g_settings.popOutMs : g_settings.outMs;
}

void ReleaseCard(Card& card) {
    for (IUnknown* object : std::initializer_list<IUnknown*>{card.title, card.text, card.avatar, card.sourceIcon}) {
        if (object) {
            object->Release();
        }
    }
}

// Decodes an image file into a bitmap for the render target (premultiplied BGRA, as Direct2D wants it).
ID2D1Bitmap* LoadBitmap(const std::wstring& path) {
    if (path.empty() || !g_wic) {
        return nullptr;
    }
    ID2D1Bitmap* bitmap = nullptr;
    IWICBitmapDecoder* decoder = nullptr;
    IWICBitmapFrameDecode* frame = nullptr;
    IWICBitmapScaler* scaler = nullptr;
    IWICFormatConverter* converter = nullptr;
    if (SUCCEEDED(g_wic->CreateDecoderFromFilename(path.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnLoad,
                                                   &decoder)) &&
        SUCCEEDED(decoder->GetFrame(0, &frame))) {
        // Only the avatar's size is kept (a screenshot would take tens of MB for a 40 px circle): the shorter side
        // is scaled down to the avatar's size in screen pixels, as the image fills the avatar (cover).
        IWICBitmapSource* source = frame;
        UINT width = 0, height = 0;
        UINT side = (UINT)(kAvatar * Scale() + 1);
        if (SUCCEEDED(frame->GetSize(&width, &height)) && width && height && std::min(width, height) > side &&
            SUCCEEDED(g_wic->CreateBitmapScaler(&scaler))) {
            double fit = (double)side / std::min(width, height);
            UINT w = std::max(1u, (UINT)(width * fit + 0.5)), h = std::max(1u, (UINT)(height * fit + 0.5));
            if (SUCCEEDED(scaler->Initialize(frame, w, h, WICBitmapInterpolationModeFant))) {
                source = scaler;
            }
        }
        if (SUCCEEDED(g_wic->CreateFormatConverter(&converter)) &&
            SUCCEEDED(converter->Initialize(source, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0,
                                            WICBitmapPaletteTypeMedianCut))) {
            g_target->CreateBitmapFromWicBitmap(converter, nullptr, &bitmap);
        }
    }
    if (!bitmap) {
        Log(L"Loading the avatar failed: %s", path.c_str());
    }
    for (IUnknown* object : std::initializer_list<IUnknown*>{converter, scaler, frame, decoder}) {
        if (object) {
            object->Release();
        }
    }
    return bitmap;
}

// Room the avatar takes left of the texts.
float AvatarSpace(const Card& card) {
    return card.showAvatar ? kAvatar + kGap : 0;
}

// Simple Markdown as chat apps (Slack, Discord, Teams) leave it in toasts: **bold**, __underline__ (as Discord
// shows it), *italic*, ~~strike~~, `code`. Marks are removed; each pair becomes a styled range. An unpaired mark stays
// as text. The "Format chat text" setting turns it off.
struct MarkRange {
    UINT32 start, length;
    int style;  // 0 bold, 1 italic, 2 strike, 3 code, 4 underline
};

std::wstring StripMarkdown(const std::wstring& in, std::vector<MarkRange>& ranges) {
    static const struct { const wchar_t* mark; int style; } kMarks[] = {
        {L"**", 0}, {L"__", 4}, {L"~~", 2}, {L"`", 3}, {L"*", 1}};
    std::wstring out;
    size_t i = 0;
    while (i < in.size()) {
        bool matched = false;
        for (auto& m : kMarks) {
            size_t len = wcslen(m.mark);
            if (in.compare(i, len, m.mark) != 0) continue;
            size_t close = in.find(m.mark, i + len);
            // "***" closing "**...*x***": the inner mark closes first, the outer one is the last two.
            while (close != std::wstring::npos && close + len < in.size() && in[close + len] == m.mark[0]) close++;
            // Content must be non-empty and not start with a space ("2 * 3 * 4" stays as is).
            if (close == std::wstring::npos || close == i + len || iswspace(in[i + len]) ||
                iswspace(in[close - 1])) {
                continue;
            }
            std::vector<MarkRange> inner;
            std::wstring content = m.style == 3 ? in.substr(i + len, close - i - len)
                                                : StripMarkdown(in.substr(i + len, close - i - len), inner);
            UINT32 base = (UINT32)out.size();
            for (auto& r : inner) ranges.push_back({base + r.start, r.length, r.style});
            ranges.push_back({base, (UINT32)content.size(), m.style});
            out += content;
            i = close + len;
            matched = true;
            break;
        }
        if (!matched) out += in[i++];
    }
    return out;
}

    // Card app icons always come from the local Apps folder.
ID2D1Bitmap* IconById(const std::wstring& id) {
    if (!g_wic) return nullptr;
    if (id.empty()) return nullptr;
    Com<IShellItemImageFactory> factory;
    auto path=L"shell:AppsFolder\\"+id;
    if (SUCCEEDED(SHCreateItemFromParsingName(path.c_str(),nullptr,IID_PPV_ARGS(factory.put())))) {
        HBITMAP image=nullptr;
        if (SUCCEEDED(factory->GetImage({64,64},SIIGBF_ICONONLY|SIIGBF_BIGGERSIZEOK,&image)) && image) {
            Com<IWICBitmap> source;
            Com<IWICFormatConverter> converted;
            ID2D1Bitmap* result=nullptr;
            if (SUCCEEDED(g_wic->CreateBitmapFromHBITMAP(image,nullptr,WICBitmapUsePremultipliedAlpha,source.put())) &&
                SUCCEEDED(g_wic->CreateFormatConverter(converted.put())) &&
                SUCCEEDED(converted->Initialize(source.p,GUID_WICPixelFormat32bppPBGRA,WICBitmapDitherTypeNone,
                                                 nullptr,0,WICBitmapPaletteTypeCustom)))
                g_target->CreateBitmapFromWicBitmap(converted.p,nullptr,&result);
            DeleteObject(image);
            if (result) return result;
        }
    }
    auto bang=id.find(L'!');
    if (bang!=std::wstring::npos) {
        auto root=PackagePath(id.substr(0,bang));
        if (!root.empty()) {
            for (auto name : {L"\\Assets\\Square44x44Logo.png",L"\\Assets\\StoreLogo.png",L"\\Assets\\logo.ico"})
                if (auto* bmp=LoadBitmap(WithScale(root+name))) return bmp;
        }
    }
    return nullptr;
}

// Resolve name-only banners using AppsFolder, which includes both Store and desktop apps.
struct InstalledApp { std::wstring name, id; };
const std::vector<InstalledApp>& InstalledApps() {
    static std::vector<InstalledApp> apps;
    static ULONGLONG refresh=0;
    if (GetTickCount64()<refresh) return apps;
    refresh=GetTickCount64()+300000;
    Com<IShellItem> folder;
    Com<IEnumShellItems> list;
    if (FAILED(SHGetKnownFolderItem(FOLDERID_AppsFolder,KF_FLAG_DEFAULT,nullptr,IID_PPV_ARGS(folder.put()))) ||
        FAILED(folder->BindToHandler(nullptr,BHID_EnumItems,IID_PPV_ARGS(list.put())))) return apps;
    std::vector<InstalledApp> current;
    Com<IShellItem> item;
    while (list->Next(1,item.put(),nullptr)==S_OK) {
        PWSTR name=nullptr, id=nullptr;
        if (SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY,&name)) &&
            SUCCEEDED(item->GetDisplayName(SIGDN_PARENTRELATIVEPARSING,&id)) && name && id)
            current.push_back({Plain(name),id});
        CoTaskMemFree(name);
        CoTaskMemFree(id);
    }
    apps.swap(current);
    return apps;
}

ID2D1Bitmap* ApplicationImage(const ToastInfo& info) {
    if (auto* icon=IconById(info.aumid)) return icon;
    auto name=Plain(info.app);
    if (name.empty()) return nullptr;
    if (auto* icon=LoadBitmap(AppIcon(name))) return icon;
    for (auto& app:InstalledApps()) {
        if (app.id!=info.aumid && !_wcsicmp(name.c_str(),app.name.c_str()))
            if (auto* icon=IconById(app.id)) return icon;
    }
    return nullptr;
}

void LayoutCard(Card& card) {
    float textWidth = g_settings.width - 2 * kPad - 2 * kCardPadX - AvatarSpace(card);
    std::wstring title = card.info.title.empty() ? card.info.app : card.info.title;
    if (g_settings.appName && !card.info.app.empty() && title != card.info.app) {
        title = card.info.app + L" · " + title;
    }
    g_dwrite->CreateTextLayout(title.c_str(), (UINT32)title.size(), g_titleFormat, textWidth, kLine, &card.title);
    std::vector<MarkRange> ranges;
    std::wstring text = g_settings.markdown ? StripMarkdown(card.info.text, ranges) : card.info.text;
    // Keep one-letter words and numbers with the next word ("za 1 h", "w domu"): a no-break space after them.
    for (size_t i = 1; i < text.size(); i++) {
        if (text[i] != L' ') continue;
        size_t start = i;
        while (start > 0 && !iswspace(text[start - 1])) start--;
        bool number = start < i && std::all_of(text.begin() + start, text.begin() + i, iswdigit);
        if (i - start == 1 || number) text[i] = 0x00A0;
    }
    g_dwrite->CreateTextLayout(text.c_str(), (UINT32)text.size(), g_textFormat, textWidth,
                               g_settings.maxLines * kLine, &card.text);
    if (card.text) {
        for (auto& r : ranges) {
            DWRITE_TEXT_RANGE range{r.start, r.length};
            if (r.style == 0) card.text->SetFontWeight(DWRITE_FONT_WEIGHT_BOLD, range);
            if (r.style == 1) card.text->SetFontStyle(DWRITE_FONT_STYLE_ITALIC, range);
            if (r.style == 2) card.text->SetStrikethrough(TRUE, range);
            if (r.style == 3) card.text->SetFontFamilyName(L"Consolas", range);
            if (r.style == 4) card.text->SetUnderline(TRUE, range);
        }
    }
    DWRITE_TEXT_METRICS metrics{};
    float textHeight = 0;
    if (card.text && SUCCEEDED(card.text->GetMetrics(&metrics))) {
        textHeight = std::min(metrics.height, g_settings.maxLines * kLine);
    }
    card.contentHeight = std::max(card.showAvatar ? kAvatar : 0, kLine + textHeight);
    card.height = card.contentHeight + 2 * kCardPadY;
    if (card.info.hasInput) {
        card.height += kRowGap + kFieldHeight;
    }
    if (!card.info.buttons.empty()) {
        card.height += kRowGap + kFieldHeight;
    }
    card.avatar = card.showAvatar ? LoadBitmap(card.info.image) : nullptr;
    card.sourceIcon=card.showAvatar ? ApplicationImage(card.info) : nullptr;
}

// Rows under the text, in card coordinates (left edge 0): the reply box, then the buttons side by side.
D2D1_RECT_F InputRect(const Card& card) {
    float top = kCardPadY + card.contentHeight + kRowGap;
    return {kCardPadX, top, g_settings.width - 2 * kPad - kCardPadX, top + kFieldHeight};
}

D2D1_RECT_F ButtonRect(const Card& card, int index) {
    float top = kCardPadY + card.contentHeight + kRowGap + (card.info.hasInput ? kFieldHeight + kRowGap : 0);
    int count = (int)card.info.buttons.size();
    float width = (g_settings.width - 2 * kPad - 2 * kCardPadX - (count - 1) * kButtonGap) / count;
    float left = kCardPadX + index * (width + kButtonGap);
    return {left, top, left + width, top + kFieldHeight};
}

// A one-time code in a notification: 4-8 digits (groups like "123 456" or "123-456" are joined), only when the
// texts mention a code, so phone numbers, amounts and dates in ordinary messages don't count. The digits nearest
// after the keyword win.
std::wstring FindCode(const std::wstring& title, const std::wstring& body) {
    std::wstring all = title + L"\n" + body;
    std::wstring lower = all;
    for (auto& c : lower) {
        c = towlower(c);
    }
    static const wchar_t* keywords[] = {L"code", L"kod", L"otp", L"pin", L"passcode", L"password", L"hasło",
                                        L"haslo", L"verif", L"weryfik", L"blik", L"2fa", L"token", L"código", L"sign in", L"sign-in",
                                        L"log in", L"login", L"security", L"logowa", L"zaloguj"};
    size_t keyword = std::wstring::npos;
    for (auto k : keywords) {
        keyword = std::min(keyword, lower.find(k));
    }
    if (keyword == std::wstring::npos) {
        return L"";
    }
    auto digit = [&](size_t i) { return i < all.size() && all[i] >= L'0' && all[i] <= L'9'; };
    auto word = [&](size_t i) { return i < all.size() && (iswalnum(all[i]) || all[i] == L'%'); };
    std::vector<std::pair<size_t, std::wstring>> found;
    size_t i = 0;
    while (i < all.size()) {
        // A number starts after a non-word character that isn't part of another number (+48, 12.50, 1,5).
        bool starts = digit(i) && (i == 0 || !(word(i - 1) || all[i - 1] == L'+' ||
                                               ((all[i - 1] == L'.' || all[i - 1] == L',') && digit(i - 2))));
        if (!starts) {
            i++;
            continue;
        }
        size_t start = i;
        std::wstring digits;
        while (true) {
            size_t group = i;
            while (digit(i)) {
                digits += all[i++];
            }
            // Groups of three are joined: "123 456", "123-456".
            if (i - group == 3 && (all[i] == L' ' || all[i] == L'-') && digit(i + 1) && digit(i + 3) && !digit(i + 4)) {
                i++;
                continue;
            }
            break;
        }
        // Ends at a non-word character, not in the middle of 12.50, 10:30 or 25%.
        bool ends = !word(i) && !((all[i] == L'.' || all[i] == L',' || all[i] == L':') && digit(i + 1));
        if (ends && digits.size() >= 4 && digits.size() <= 8) {
            found.push_back({start, digits});
        }
    }
    for (auto& [at, digits] : found) {
        if (at > keyword) return digits;
    }
    return found.size() == 1 ? found[0].second : L"";
}

// "Copy" in the Windows display language: the Copy item of the standard edit-box context menu
// (user32.dll menu 1, item id WM_COPY), without the '&' and the "\tCtrl+C". English if not found.
const std::wstring& SystemCopyWord() {
    static const std::wstring word = [] {
        std::wstring result = L"Copy";
        if (HMENU menu = LoadMenuW(GetModuleHandleW(L"user32.dll"), MAKEINTRESOURCEW(1))) {
            wchar_t buf[64] = {};
            HMENU sub = GetSubMenu(menu, 0);
            if (sub && GetMenuStringW(sub, WM_COPY, buf, ARRAYSIZE(buf), MF_BYCOMMAND) > 0) {
                std::wstring text;
                for (auto c : std::wstring(buf)) {
                    if (c == L'\t') break;
                    if (c != L'&') text += c;
                }
                while (!text.empty() && iswspace(text.back())) text.pop_back();
                if (!text.empty()) result = text;
            }
            DestroyMenu(menu);
        }
        return result;
    }();
    return word;
}

std::wstring CopyWord() {
    return g_settings.copyInSystemLanguage ? SystemCopyWord() : L"Copy";
}

// The app's own copy button (Phone Link has one for codes): then the mod adds none.
bool HasCopyButton(const std::vector<std::wstring>& buttons, const std::wstring& code) {
    for (auto name : buttons) {
        for (auto& c : name) c = towlower(c);
        std::wstring digits;
        for (auto c : name) if (iswdigit(c)) digits += c;
        std::wstring word = SystemCopyWord();
        for (auto& c : word) c = towlower(c);
        if (name.find(L"cop") != std::wstring::npos || name.find(L"kopi") != std::wstring::npos ||
            name.find(word) != std::wstring::npos ||
            (!code.empty() && digits.find(code) != std::wstring::npos)) {
            return true;
        }
    }
    return false;
}

bool CopyText(HWND hwnd, const std::wstring& text) {
    if (!OpenClipboard(hwnd)) return false;
    EmptyClipboard();
    bool ok = false;
    if (HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, (text.size() + 1) * sizeof(wchar_t))) {
        memcpy(GlobalLock(memory), text.c_str(), (text.size() + 1) * sizeof(wchar_t));
        GlobalUnlock(memory);
        ok = SetClipboardData(CF_UNICODETEXT, memory) != nullptr;
        if (!ok) GlobalFree(memory);
    }
    CloseClipboard();
    return ok;
}

void ApplySnapshot() {
    std::vector<ToastInfo> snapshot;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        snapshot = g_snapshot;
    }
    ULONGLONG now = NowMs();
    for (auto& card : g_cards) {
        if (card.preview) continue;
        // A card being typed into stays until the typing ends (EndTyping applies the snapshot again).
        // A just-muted card keeps its note for kMutedMs (Render closes it).
        bool live = card.ticket || card.failed || !card.info.inputValue.empty() || card.info.inputFocused || card.mutedAt ||
                    std::any_of(snapshot.begin(), snapshot.end(), [&](const ToastInfo& t) { return t.id == card.info.id; });
        if (!live && !card.goneAt) {
            card.goneAt = now;
        }
    }
    // Toasts that get no card (muted apps, cards pushed out by "Most cards at once") are remembered while the
    // banner still has them, so they don't come back on the next snapshot.
    std::erase_if(g_skipped, [&](const std::wstring& id) {
        return std::none_of(snapshot.begin(), snapshot.end(), [&](const ToastInfo& t) { return t.id == id; });
    });
    bool played = false;
    for (auto& info : snapshot) {
        bool have = std::any_of(g_cards.begin(), g_cards.end(), [&](const Card& c) { return c.info.id == info.id; });
        if (have || std::find(g_skipped.begin(), g_skipped.end(), info.id) != g_skipped.end()) {
            continue;
        }
        AppRule rule = RuleFor(info.app);
        if (rule.mute || AppMuted(info.app)) {
            g_skipped.push_back(info.id);
            continue;
        }
        bool dndSilence = true;
        if (!info.priority && ShellDnd(&dndSilence)) {  // the shell's do not disturb: reminders, alarms and calls still come
            g_skipped.push_back(info.id);
            if (!dndSilence && !played && g_settings.soundMode == 0) played = PlayCardSound(info, g_settings.soundFile);
            continue;
        }
        // A new stack follows the cursor's monitor and the current theme; a growing one stays where it is.
        if (std::all_of(g_cards.begin(), g_cards.end(), [](const Card& c) { return c.goneAt; })) {
            POINT cursor{};
            GetCursorPos(&cursor);
            g_monitor = g_settings.cursorMonitor ? MonitorFromPoint(cursor, MONITOR_DEFAULTTOPRIMARY) : nullptr;
            g_theme = CurrentTheme();
        }
        Card card;
        card.info = info;
        if (!g_settings.showActions || !rule.buttons) {
            card.info.buttons.clear();
        }
        if (!g_settings.showActions || !rule.replyBox) {
            card.info.hasInput = false;
        }
        // Replies are kept for WhatsApp only (other apps' reply boxes were unreliable).
        if (!::ReplyAllowed(info.app) && !::ReplyAllowed(info.aumid)) card.info.hasInput = false;
        if (g_settings.showActions && rule.buttons && g_settings.copyCodes) {
            std::wstring code = FindCode(info.title, info.text);
            if (!code.empty() && !HasCopyButton(card.info.buttons, code)) {
                card.code = code;
                card.copyButton = (int)card.info.buttons.size();
                card.info.buttons.push_back(CopyWord() + L" " + code);
                Log(L"Code found: copy button");
            }
        }
        card.showAvatar = g_settings.showAvatars && rule.avatar;
        card.waitsForUser = card.info.priority;
        card.info.priority = card.info.priority && g_settings.highlightPriority;  // drawn with the outline
        card.shownAt = now;
        LayoutCard(card);
        g_cards.push_back(card);
        if (!played && g_settings.soundMode == 0) {
            played = PlayCardSound(info, g_settings.soundFile);  // one sound for cards that come together
        }
    }
    // Over the limit, the oldest cards still showing fade out. Not reminders, alarms and calls: their banner is hidden
    // too, so they would vanish while still waiting to be handled.
    int showing = (int)std::count_if(g_cards.begin(), g_cards.end(), [](const Card& c) { return !c.goneAt; });
    for (auto& card : g_cards) {
        if (showing <= g_settings.maxCards) {
            break;
        }
        if (!card.goneAt && !card.waitsForUser && !card.ticket && !card.failed && card.info.inputValue.empty()) {
            card.goneAt = now;
            g_skipped.push_back(card.info.id);
            showing--;
        }
    }
}

ID2D1SolidColorBrush* Brush(UINT32 rgb, float alpha) {
    ID2D1SolidColorBrush* brush = nullptr;
    D2D1_COLOR_F color{((rgb >> 16) & 0xff) / 255.0f, ((rgb >> 8) & 0xff) / 255.0f, (rgb & 0xff) / 255.0f, alpha};
    g_target->CreateSolidColorBrush(&color, nullptr, &brush);
    return brush;
}

void FillRounded(D2D1_RECT_F rect, float radius, UINT32 rgb, float alpha) {
    if (ID2D1SolidColorBrush* brush = Brush(rgb, alpha)) {
        D2D1_ROUNDED_RECT rounded{rect, radius, radius};
        g_target->FillRoundedRectangle(&rounded, brush);
        brush->Release();
    }
}

void StrokeRounded(D2D1_RECT_F rect, float radius, UINT32 rgb, float alpha, float width) {
    if (ID2D1SolidColorBrush* brush = Brush(rgb, alpha)) {
        D2D1_RECT_F inner{rect.left + width / 2, rect.top + width / 2, rect.right - width / 2, rect.bottom - width / 2};
        D2D1_ROUNDED_RECT rounded{inner, radius, radius};
        g_target->DrawRoundedRectangle(&rounded, brush, width);
        brush->Release();
    }
}

void DrawString(const std::wstring& text, IDWriteTextFormat* format, D2D1_RECT_F box, UINT32 rgb, float alpha) {
    if (ID2D1SolidColorBrush* ink = Brush(rgb, alpha)) {
        g_target->DrawText(text.c_str(), (UINT32)text.size(), format, &box, ink, D2D1_DRAW_TEXT_OPTIONS_CLIP);
        ink->Release();
    }
}

D2D1_RECT_F Offset(D2D1_RECT_F rect, float x, float y) {
    return {rect.left + x, rect.top + y, rect.right + x, rect.bottom + y};
}

void DrawCard(Card& card, int index, float x, float alpha) {
    const Theme& theme = g_theme;
    float cardWidth = g_settings.width - 2 * kPad;
    x += card.dragX;
    alpha *= 1 - std::min(1.f, std::abs(card.dragX) / cardWidth);  // gone by the side of the window
    D2D1_RECT_F rect{x, card.top, x + cardWidth, card.top + card.height};
    bool live = !card.goneAt;
    bool hovered = live && !card.mutedAt && g_hover.card == index;

    // Soft shadow: a few widening, fading layers (box-shadow: 0 4px 14px rgba(0,0,0,.35)).
    for (int layer = 4; layer >= 1; layer--) {
        float grow = layer * 2.0f;
        FillRounded(D2D1_RECT_F{rect.left - grow, rect.top - grow + 4, rect.right + grow, rect.bottom + grow + 4},
                    g_settings.radius + grow, 0x000000, 0.06f * g_settings.opacity * alpha);
    }
    FillRounded(rect, g_settings.radius, hovered && g_hover.part == Part::Body ? theme.cardHover : theme.card,
                g_settings.opacity * alpha);
    if (card.info.priority) {
        // Reminders, alarms and calls: accent outline and a bar along the left edge.
        StrokeRounded(rect, g_settings.radius, g_settings.priorityColor, alpha, 1.5f);
        FillRounded(D2D1_RECT_F{rect.left + 4, rect.top + g_settings.radius, rect.left + 7, rect.bottom - g_settings.radius}, 1.5f,
                    g_settings.priorityColor, alpha);
    } else {
        StrokeRounded(rect, g_settings.radius, theme.border, theme.borderAlpha * alpha, 1);
    }

    // Avatar: the toast's image cropped to the avatar shape (object-fit: cover), otherwise the app's first letter.
    float cx = rect.left + kCardPadX + kAvatar / 2, cy = rect.top + kCardPadY + card.contentHeight / 2;
    auto fillAvatar = [&](ID2D1Brush* brush) {
        if (g_settings.avatarShape == AvatarShape::Circle) {
            D2D1_ELLIPSE circle{{cx, cy}, kAvatar / 2, kAvatar / 2};
            g_target->FillEllipse(&circle, brush);
        } else {
            float r = g_settings.avatarShape == AvatarShape::Rounded ? kAvatar * 0.22f : 0;
            D2D1_ROUNDED_RECT square{{cx - kAvatar / 2, cy - kAvatar / 2, cx + kAvatar / 2, cy + kAvatar / 2}, r, r};
            g_target->FillRoundedRectangle(&square, brush);
        }
    };
    ID2D1BitmapBrush* avatarBrush = nullptr;
    if (card.showAvatar && card.avatar) {
        D2D1_SIZE_F size = card.avatar->GetSize();
        float fit = kAvatar / std::min(size.width, size.height);
        D2D1_BITMAP_BRUSH_PROPERTIES brushProps{D2D1_EXTEND_MODE_CLAMP, D2D1_EXTEND_MODE_CLAMP,
                                                D2D1_BITMAP_INTERPOLATION_MODE_LINEAR};
        D2D1_BRUSH_PROPERTIES common{alpha, D2D1::Matrix3x2F::Scale(fit, fit) *
                                                D2D1::Matrix3x2F::Translation(cx - size.width * fit / 2,
                                                                              cy - size.height * fit / 2)};
        g_target->CreateBitmapBrush(card.avatar, &brushProps, &common, &avatarBrush);
    }
    if (avatarBrush) {
        fillAvatar(avatarBrush);
        avatarBrush->Release();
    } else if (card.showAvatar && !card.sourceIcon) {
        if (ID2D1SolidColorBrush* fill=Brush(card.info.priority?g_settings.priorityColor:theme.field,alpha)) {
            fillAvatar(fill);
            fill->Release();
        }
        std::wstring source = card.info.app.empty() ? card.info.title : card.info.app;
        if (!source.empty()) {
            std::wstring letter(1, (wchar_t)towupper(source[0]));
            DrawString(letter, g_letterFormat, {cx - kAvatar / 2, cy - kAvatar / 2, cx + kAvatar / 2, cy + kAvatar / 2},
                       theme.chipInk, alpha);
        }
    }
    if (card.showAvatar && card.sourceIcon) {
        bool badge=card.avatar!=nullptr;
        float x0=badge ? cx+kAvatar*.36f : cx;
        float y0=badge ? cy+kAvatar*.36f : cy;
        float half=badge ? 10.f : kAvatar*.5f;
        if (badge) FillRounded({x0-12,y0-12,x0+12,y0+12},12,theme.card,alpha);
        g_target->DrawBitmap(card.sourceIcon,{x0-half,y0-half,x0+half,y0+half},alpha,
                             D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
    }

    float textLeft = rect.left + kCardPadX + AvatarSpace(card);
    DWRITE_TEXT_METRICS metrics{};
    float textHeight = card.text && SUCCEEDED(card.text->GetMetrics(&metrics)) ? std::min(metrics.height, g_settings.maxLines * kLine) : 0;
    float textTop = rect.top + kCardPadY + (card.contentHeight - kLine - textHeight) / 2;
    if (ID2D1SolidColorBrush* ink = Brush(theme.ink, alpha)) {
        if (card.title) {
            g_target->DrawTextLayout(D2D1_POINT_2F{textLeft, textTop}, card.title, ink, D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }
        ink->Release();
    }
    if (ID2D1SolidColorBrush* ink = Brush(theme.body, alpha)) {
        if (card.text) {
            g_target->DrawTextLayout(D2D1_POINT_2F{textLeft, textTop + kLine}, card.text, ink, D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }
        ink->Release();
    }

    // Reply box: what is typed on the card, with a caret while it has the keyboard.
    if (card.info.hasInput) {
        D2D1_RECT_F box = Offset(InputRect(card), rect.left, rect.top);
        bool over = hovered && g_hover.part == Part::Input;
        FillRounded(box, kFieldRadius, over || card.info.inputFocused ? theme.fieldHover : theme.field, alpha);
        if (card.info.inputFocused) {
            StrokeRounded(box, kFieldRadius, card.info.priority ? g_settings.priorityColor : theme.accent, alpha, 1.5f);
        }
        D2D1_RECT_F textBox{box.left + 10, box.top, box.right - 10, box.bottom};
        bool empty = card.info.inputValue.empty();
        DrawString(empty ? card.info.placeholder : card.info.inputValue, g_fieldFormat, textBox, theme.ink,
                   (empty ? 0.5f : 1.0f) * alpha);
        if (card.info.inputFocused) {
            float caretX = textBox.left;
            IDWriteTextLayout* layout = nullptr;
            if (!empty && SUCCEEDED(g_dwrite->CreateTextLayout(card.info.inputValue.c_str(),
                                                              (UINT32)card.info.inputValue.size(), g_fieldFormat,
                                                              10000, kFieldHeight, &layout))) {
                DWRITE_TEXT_METRICS m{};
                layout->GetMetrics(&m);
                caretX = std::min(textBox.left + m.widthIncludingTrailingWhitespace + 1, textBox.right);
                layout->Release();
            }
            if (ID2D1SolidColorBrush* ink = Brush(theme.ink, alpha)) {
                g_target->DrawLine({caretX, box.top + 7}, {caretX, box.bottom - 7}, ink, 1);
                ink->Release();
            }
        }
    }


    for (int i = 0; i < (int)card.info.buttons.size(); i++) {
        D2D1_RECT_F button = Offset(ButtonRect(card, i), rect.left, rect.top);
        bool over = hovered && g_hover.part == Part::Button && g_hover.index == i;
        // A pressed button squeezes and springs back (playful style).
        D2D1_MATRIX_3X2_F before;
        g_target->GetTransform(&before);
        bool bounce = i == card.pressedButton && card.pressedAt && Playful();
        if (bounce) {
            float t = Progress(NowMs() - card.pressedAt, g_settings.pressMs);
            float s = Keyframes(t, {{0, 1}, {0.3f, 0.92f}, {0.65f, 1.06f}, {1, 1}});
            D2D1_POINT_2F center{(button.left + button.right) / 2, (button.top + button.bottom) / 2};
            g_target->SetTransform(D2D1::Matrix3x2F::Scale(s, s, center) * before);
        }
        FillRounded(button, kFieldRadius, over ? theme.fieldHover : theme.field, alpha);
        auto label=card.info.buttons[i];
        if (i==card.pressedButton && card.ticket) label=L"Sending…";
        if (i==card.pressedButton && card.failed) {
            switch(card.failed) {
                case 2: label=L"Status unknown · Check the app"; break;
                case 3: label=L"Could not open notification center"; break;
                case 4: label=L"Notification not found · Ctrl+C"; break;
                case 5: label=L"Reply field not found"; break;
                case 6: label=L"Could not enter text"; break;
                case 7: label=L"Send button not found"; break;
                case 8: label=L"Send button disabled"; break;
                default: label=L"Delivery failed · Try again";
            }
        }
        DrawString(label,g_buttonFormat,button,theme.chipInk,alpha);
        if (bounce) {
            g_target->SetTransform(before);
        }
    }

    // Just muted: a moon in the avatar's place and until when, over the card's content.
    if (card.mutedAt) {
        FillRounded(rect, g_settings.radius, theme.card, alpha);
        float cx = rect.left + kCardPadX + kAvatar / 2, cy = rect.top + card.height / 2;
        FillRounded({cx - kAvatar / 2, cy - kAvatar / 2, cx + kAvatar / 2, cy + kAvatar / 2}, kAvatar / 2, theme.field,
                    alpha);
        if (g_bigIconFormat) {
            DrawString(L"\xE708", g_bigIconFormat, {cx - kAvatar / 2, cy - kAvatar / 2, cx + kAvatar / 2, cy + kAvatar / 2},
                       theme.ink, alpha);
        }
        float textLeft = rect.left + kCardPadX + kAvatar + kGap;
        DrawString(card.mutedNote, g_fieldFormat, {textLeft, rect.top, rect.right - kCardPadX, rect.bottom}, theme.ink,
                   alpha);
    }

    // The open mute list covers the card's content.
    if (hovered && card.muteOpen) {
        FillRounded(rect, g_settings.radius, theme.card, alpha);
        DrawString(PolishUI() ? L"Wycisz na" : L"Mute for", g_fieldFormat,
                   {rect.left + kMuteLabelLeft, rect.top, rect.left + kMuteLabelLeft + kMuteLabelWidth, rect.bottom},
                   theme.ink, alpha);
        for (int i = 0; i < kMuteTimeCount; i++) {
            D2D1_RECT_F chip = Offset(MuteChoiceRect(card, i, cardWidth), rect.left, rect.top);
            bool over = g_hover.part == Part::MuteChoice && g_hover.index == i;
            FillRounded(chip, kFieldRadius, over ? theme.fieldHover : theme.field, alpha);
            DrawString(kMuteTimes[i].label,g_buttonFormat,chip,theme.chipInk,alpha);
        }
    }

    // No close or mute button: a card is dismissed by swiping it sideways (see WM_LBUTTONDOWN).
}

// Returns whether anything is still animating.
bool Render() {
    ULONGLONG now = NowMs();
    for (auto& c : g_cards) {
        if (c.copiedAt && !c.goneAt && now - c.copiedAt >= kCopiedMs) {
            c.goneAt = now;
        }
        if (c.mutedAt && !c.goneAt && now - c.mutedAt >= kMutedMs) {
            c.goneAt = now;
        }
    }
    g_cards.erase(std::remove_if(g_cards.begin(), g_cards.end(),
                                 [&](Card& c) {
                                     bool done = c.goneAt && now - c.goneAt >= (c.flingOut ? kFlingMs : OutMs());
                                     if (done) {
                                         ReleaseCard(c);
                                     }
                                     return done;
                                 }),
                  g_cards.end());
    if (g_cards.empty()) {
        ShowWindow(g_window, SW_HIDE);
        g_hover = {};
        // The window hid under the mouse: no WM_MOUSELEAVE may come, and the next cards mustn't wait for one.
        if (g_holdUntil == ULLONG_MAX) {
            g_holdUntil = GetTickCount64() + kHoverGraceMs;
        }
        return false;
    }

    float scale = Scale();
    bool playful = Playful();
    float layoutHeight = kPad;
    for (auto& card : g_cards) {
        layoutHeight += card.height + kPad;
    }
    // Newest card next to the screen edge: at the bottom in bottom corners, at the top in top corners. Positions are
    // kept as the distance of a card's top from that edge, so a card that changes place (playful style) glides there
    // while the window grows or shrinks under it.
    std::vector<float> edges(g_cards.size());
    float heightDip = layoutHeight;
    float y = kPad;
    bool animating = false;
    for (size_t n = 0; n < g_cards.size(); n++) {
        size_t i = g_settings.top ? g_cards.size() - 1 - n : n;
        Card& card = g_cards[i];
        float target = g_settings.top ? y : layoutHeight - y;
        y += card.height + kPad;
        float edge = target;
        if (card.edgeTo < 0) {
            card.edgeFrom = card.edgeTo = target;
        } else {
            if (target != card.edgeTo) {
                // Start the glide from wherever the card is now (also in the middle of an earlier one).
                float glide = (playful ? EaseOutBack : EaseOut)(Progress(now - card.shiftAt, g_settings.shiftMs));
                card.edgeFrom += (card.edgeTo - card.edgeFrom) * glide;
                card.edgeTo = target;
                card.shiftAt = now;
            }
            float t = Progress(now - card.shiftAt, g_settings.shiftMs);
            edge = card.edgeFrom + (card.edgeTo - card.edgeFrom) * (playful ? EaseOutBack(t) : EaseOut(t));
            animating |= t < 1;
        }
        edges[i] = edge;
        heightDip = std::max(heightDip, g_settings.top ? edge + card.height + kPad : edge + kPad);
    }
    SIZE size{(LONG)(g_settings.width * scale + 0.5f), (LONG)(heightDip * scale + 0.5f)};
    if (size.cx != g_bitmapSize.cx || size.cy != g_bitmapSize.cy) {

        BITMAPINFO bi{};
        bi.bmiHeader = {sizeof(BITMAPINFOHEADER), size.cx, -size.cy, 1, 32, BI_RGB};
        void* bits = nullptr;
        HBITMAP next = CreateDIBSection(g_memDC, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!next) return false;
        HGDIOBJ previous = SelectObject(g_memDC, next);
        if (!previous || previous == HGDI_ERROR) {
            DeleteObject(next);
            return false;
        }
        if (!g_originalBitmap) g_originalBitmap = previous;
        if (g_bitmap) DeleteObject(g_bitmap);
        g_bitmap = next;
        g_bitmapSize = size;
    }
    RECT bindRect{0, 0, size.cx, size.cy};
    g_target->BindDC(g_memDC, &bindRect);
    g_target->SetDpi(96 * scale, 96 * scale);
    g_target->BeginDraw();
    D2D1_COLOR_F transparent{0, 0, 0, 0};
    g_target->Clear(&transparent);

    float cardWidth = g_settings.width - 2 * kPad;
    for (size_t i = 0; i < g_cards.size(); i++) {
        Card& card = g_cards[i];
        card.top = g_settings.top ? edges[i] : heightDip - edges[i];
        if (card.flingAt) {
            // A released swipe: thrown off the side, or springing back into place.
            float t = Progress(now - card.flingAt, card.flingOut ? kFlingMs : kSpringMs);
            float side = card.flingFrom < 0 ? -1.f : 1.f;
            card.dragX = card.flingOut ? card.flingFrom + (side * cardWidth * 1.05f - card.flingFrom) * EaseOut(t)
                                       : card.flingFrom * (1 - EaseOutBack(t));
            animating |= t < 1;
            if (t >= 1 && !card.flingOut) card.flingAt = 0;
        }
        if (card.flingOut) {  // only the swipe moves and fades it
            DrawCard(card, (int)i, kPad, 1);
            continue;
        }
        animating |= card.goneAt || card.copiedAt || card.mutedAt || (card.pressedAt && now - card.pressedAt < g_settings.pressMs);
        if (!playful) {
            float in = EaseOut(Progress(now - card.shownAt, g_settings.inMs));
            float alpha = card.goneAt ? 1 - Progress(now - card.goneAt, g_settings.outMs) : 1.0f;
            animating |= in < 1;
            float slide = (1 - in) * cardWidth * 1.1f;
            DrawCard(card, (int)i, kPad + (g_settings.left ? -slide : slide), alpha);
            continue;
        }
        // Bubble: grows out of the corner nearest the screen corner with a little tilt, bursts back into it.
        float pop, turn, alpha;
        float in = Progress(now - card.shownAt, g_settings.popInMs);
        animating |= in < 1;
        if (card.goneAt) {
            float out = Progress(now - card.goneAt, g_settings.popOutMs);
            pop = Keyframes(out, {{0, 1}, {0.35f, 1.05f}, {1, 0}});
            alpha = Keyframes(out, {{0, 1}, {0.35f, 1}, {1, 0}});
            turn = 0;
        } else {
            pop = Keyframes(in, {{0, 0.2f}, {0.6f, 1.06f}, {0.82f, 0.98f}, {1, 1}});
            turn = Keyframes(in, {{0, 8}, {0.6f, -1.5f}, {1, 0}});
            alpha = Keyframes(in, {{0, 0}, {0.6f, 1}, {1, 1}});
        }
        if (g_settings.left != g_settings.top) {
            turn = -turn;  // tilt away from the screen corner on either side
        }
        D2D1_POINT_2F origin{g_settings.left ? kPad : kPad + cardWidth, g_settings.top ? card.top : card.top + card.height};
        g_target->SetTransform(D2D1::Matrix3x2F::Scale(pop, pop, origin) * D2D1::Matrix3x2F::Rotation(turn, origin));
        DrawCard(card, (int)i, kPad, std::clamp(alpha, 0.0f, 1.0f));
        g_target->SetTransform(D2D1::Matrix3x2F::Identity());
    }
    g_target->EndDraw();

    RECT work = WorkArea();
    LONG margin = (LONG)(g_settings.margin * Scale() / g_settings.zoom + 0.5f);  // screen pixels, not zoomed
    POINT dst{g_settings.left ? work.left + margin : work.right - size.cx - margin,
              g_settings.top ? work.top + margin : work.bottom - size.cy - margin};
    POINT src{0, 0};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_window, nullptr, &dst, &size, g_memDC, &src, 0, &blend, ULW_ALPHA);
    if (!IsWindowVisible(g_window)) {
        ShowWindow(g_window, SW_SHOWNOACTIVATE);
    }
    SetWindowPos(g_window, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    return animating;
}

// While cards move or fade, the card thread draws a frame per screen refresh (see UiThread).
bool g_animating = false;

void Redraw() {
    g_animating = Render();
}

bool Inside(D2D1_RECT_F rect, float x, float y) {
    return x >= rect.left && x < rect.right && y >= rect.top && y < rect.bottom;
}

// What is under a point in window pixels.
Hit HitTest(POINT pt) {
    float scale = Scale();
    float x = pt.x / scale, y = pt.y / scale;
    for (size_t i = 0; i < g_cards.size(); i++) {
        const Card& card = g_cards[i];
        if (card.goneAt || card.mutedAt || x < kPad || x >= g_settings.width - kPad || y < card.top || y >= card.top + card.height) {
            continue;
        }
        float cardX = x - kPad, cardY = y - card.top;
        if (card.muteOpen) {  // the list covers the buttons and the reply box
            for (int t = 0; t < kMuteTimeCount; t++) {
                if (Inside(MuteChoiceRect(card, t, g_settings.width - 2 * kPad), cardX, cardY)) {
                    return {(int)i, Part::MuteChoice, t};
                }
            }
            return {(int)i, Part::Body};
        }
        if (card.info.hasInput && Inside(InputRect(card), cardX, cardY)) {
            return {(int)i, Part::Input};
        }
        for (int b = 0; b < (int)card.info.buttons.size(); b++) {
            if (Inside(ButtonRect(card, b), cardX, cardY)) {
                return {(int)i, Part::Button, b};
            }
        }
        return {(int)i, Part::Body};
    }
    return {};
}

void CloseMuteLists() {
    for (auto& card : g_cards) {
        card.muteOpen = false;
    }
}

void MutedUntilNote(Card& clicked, ULONGLONG minutes);

// Mutes an app for a while (only in memory) or for good (kMuteForever, saved): its cards go (the notifications stay
// in the notification center) and its next toasts get none until the time is up.
// The clicked card says until when for a moment (kMutedMs), then goes; the app's other cards go at once.
void MuteApp(Card& clicked, ULONGLONG minutes) {
    std::wstring app = clicked.info.app;
    std::erase_if(g_muted, [&](const auto& m) { return _wcsicmp(m.first.c_str(), app.c_str()) == 0; });
    ULONGLONG now = NowMs();
    if (minutes == kMuteForever) {
        g_mutedForever.push_back(app);
        SaveMutedForever();
        Log(L"Muted %s for good", app.c_str());
        clicked.mutedNote = PolishUI() ? L"Wyciszono na stałe" : L"Muted for good";
    } else {
        g_muted.push_back({app, GetTickCount64() + minutes * 60 * 1000});
        Log(L"Muted %s for %llu min", app.c_str(), minutes);
        MutedUntilNote(clicked, minutes);
    }
    clicked.mutedAt = now;
    clicked.muteOpen = false;
    clicked.info.inputFocused = false;
    g_skipped.push_back(clicked.info.id);
    for (auto& card : g_cards) {
        if (!card.goneAt && !card.mutedAt && _wcsicmp(card.info.app.c_str(), app.c_str()) == 0) {
            card.info.inputFocused = false;
            card.muteOpen = false;
            card.goneAt = now;
            g_skipped.push_back(card.info.id);
        }
    }
}

// "Muted until 13:45" (in the user's clock format), with "tomorrow" for a day.
void MutedUntilNote(Card& clicked, ULONGLONG minutes) {
    // The end time in the user's clock format (13:45 or 1:45 PM).
    FILETIME ft;
    GetSystemTimeAsFileTime(&ft);
    ULARGE_INTEGER t{{ft.dwLowDateTime, ft.dwHighDateTime}};
    t.QuadPart += minutes * 60 * 10000000ULL;
    ft = {t.LowPart, t.HighPart};
    FILETIME localFt;
    SYSTEMTIME local{};
    wchar_t clock[32] = L"";
    if (FileTimeToLocalFileTime(&ft, &localFt) && FileTimeToSystemTime(&localFt, &local)) {
        GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, TIME_NOSECONDS, &local, nullptr, clock, ARRAYSIZE(clock));
    }
    clicked.mutedNote = (PolishUI() ? L"Wyciszono do " : L"Muted until ") + std::wstring(clock);
    if (minutes >= 24 * 60) {
        clicked.mutedNote += PolishUI() ? L" jutro" : L" tomorrow";
    }
}

void SendCommand(const Card& card, Action action, int index = 0) {
    std::lock_guard<std::mutex> lock(g_mutex);
    g_commands.push_back({card.info,action,index,card.ticket,action==Action::Button?card.info.inputValue:L""});
    SetEvent(g_wakeEvent);
}

// The reply is typed on the card itself: the card window takes the keyboard while its reply box is focused, and the
// text goes to the toast only with the button (see Command::reply). So typing is instant and needs no hidden window.
Card* TypingCard() {
    auto it = std::find_if(g_cards.begin(), g_cards.end(), [](const Card& c) { return c.info.inputFocused && !c.goneAt; });
    return it == g_cards.end() ? nullptr : &*it;
}

void EndTyping() {
    bool was = false;
    for (auto& card : g_cards) {
        was = was || card.info.inputFocused;
        card.info.inputFocused = false;
    }
    if (was) {
        ApplySnapshot();  // a card whose toast went meanwhile goes now
        Redraw();
    }
}

void StartTyping(HWND hwnd, Card& card) {
    for (auto& other : g_cards) {
        other.info.inputFocused = false;
    }
    card.info.inputFocused = true;
    // Never activated by a click (WM_MOUSEACTIVATE): only now, for the keyboard. Clicking elsewhere ends it.
    SetForegroundWindow(hwnd);
    SetFocus(hwnd);
}

// Retain drafts until Windows accepts the native action.
void SendReply(Card& card, int button) {
    if (card.ticket) return;
    if (!card.copiedAt) {
        card.pressedButton = button;
        card.pressedAt = NowMs();
    }
    if (button == card.copyButton) {
        // The mod's own button: the code goes to the clipboard, the button says so for a moment, then the card
        // closes (Render); the toast stays in the center.
        if (card.copiedAt) {
            return;
        }
        bool ok = CopyText(g_window, card.code);
        card.info.buttons[button] = ok ? std::wstring(L"✓") : std::wstring(L"✗");
        card.info.inputFocused = false;
        card.copiedAt = NowMs();
        EndTyping();
        return;
    }
    if (!card.info.inputValue.empty()) {
        static unsigned seq=0;
        card.ticket=++seq;
        card.failed=0;
        card.info.inputFocused=false;
        SendCommand(card,Action::Button,button);
        Redraw();
        return;
    }
    SendCommand(card,Action::Button,button);
    card.info.inputFocused=false;
    card.goneAt=NowMs();
    g_skipped.push_back(card.info.id);
    EndTyping();
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_COPYDATA: {
            // A reply typed in the panel: app id, sender (the toast's title) and the text, each ending in a null.
            auto data = (const COPYDATASTRUCT*)lParam;
            HWND from = (HWND)wParam;
            wchar_t cls[32]{};
            if (!data || data->dwData != 0x57505259 || !data->lpData || data->cbData > 65536 || !IsWindow(from) ||
                !GetClassNameW(from, cls, 32) || wcscmp(cls, L"PebbleShellMsg") != 0) return FALSE;
            if (data->cbData % sizeof(wchar_t)) return FALSE;
            auto image = ::ProcessPath(from);
            if (image.empty() || _wcsicmp(PathFindFileNameW(image.c_str()), L"windhawk.exe") != 0)
                return FALSE;
            std::wstring all((const wchar_t*)data->lpData, data->cbData / sizeof(wchar_t));
            std::vector<std::wstring> parts;
            for (size_t start = 0, end; (end = all.find(L'\0', start)) != std::wstring::npos; start = end + 1)
                parts.push_back(all.substr(start, end - start));
            if (parts.size() != 3 || !::ReplyAllowed(parts[0]) || parts[2].empty()) return FALSE;
            Command command{};
            command.action = Action::Button;
            command.info.title = parts[1];
            command.reply = parts[2];
            command.lookupAumid = parts[0];
            command.notify = from;
            {
                std::lock_guard<std::mutex> lock(g_mutex);
                g_commands.push_back(std::move(command));
            }
            SetEvent(g_wakeEvent);
            return TRUE;
        }
        case WM_APP+201:
            g_theme=CurrentTheme();
            for (auto& card:g_cards) card.edgeFrom=card.edgeTo=-1;
            if (!g_cards.empty()) Redraw();
            return 0;
        case WM_WP_REPLY:
            for (auto& card:g_cards) if (card.ticket && card.ticket==wParam) {
                card.ticket=0;
                if (lParam==1 || lParam==2) {  // 2: sent, delivery not confirmed (WhatsApp): treated as sent
                    card.info.inputValue.clear();
                    card.info.inputFocused=false;
                    SendCommand(card, Action::Dismiss);  // answered: the notification goes too
                    card.goneAt=NowMs();
                    g_skipped.push_back(card.info.id);
                } else card.failed=lParam>=2 && lParam<=8 ? (int)lParam : 1;
                break;
            }
            Redraw();
            return 0;
        case WM_APP+202: {
            g_theme=CurrentTheme();
            for (auto& card:g_cards) if (card.preview && !card.goneAt) {
                SetTimer(hwnd,101,4500,nullptr);
                Redraw();
                return 0;
            }
            if (g_cards.empty()) {
                POINT cursor{};
                GetCursorPos(&cursor);
                g_monitor=g_settings.cursorMonitor?MonitorFromPoint(cursor,MONITOR_DEFAULTTOPRIMARY):nullptr;
            }
            Card demo;
            demo.preview=true;
            demo.info.id=L"Pebble-local-preview";
            demo.info.app=L"Pebble Shell";
            if (wParam) {
                auto& apps=InstalledApps();
                if (wParam<=apps.size()) demo.info.app=apps[wParam-1].name;
            }
            demo.info.title=L"Notification preview";
            demo.info.text=L"New notifications appear in the selected corner using your theme colors.";
            demo.info.buttons={L"OK"};
            demo.showAvatar=g_settings.showAvatars;
            demo.shownAt=NowMs();
            LayoutCard(demo);
            bool hasImage=demo.sourceIcon!=nullptr;
            g_cards.push_back(std::move(demo));
            SetTimer(hwnd,101,4500,nullptr);
            Redraw();
            return hasImage ? 2 : 1;
        }
        case WM_TIMER:
            if (wParam==101) {
                KillTimer(hwnd,101);
                for (auto& card:g_cards) if (card.preview && !card.goneAt) card.goneAt=NowMs();
                Redraw();
            }
            return 0;
        case WM_APP_SNAPSHOT:
            ApplySnapshot();
            Redraw();
            return 0;
        case WM_APP_CENTER:
            SetWindowTextW(hwnd, wParam ? kCenterTitle : kCardTitle);
            return 0;
        case WM_APP_REHOOK:
            if (g_eventHook) {
                UnhookWinEvent(g_eventHook);
            }
            g_eventHook = HookBannerEvents();
            Log(L"Watching ShellExperienceHost %lu", g_shellPid.load());
            return 0;
        case WM_APP_SETTINGS:
            // Size, lines, colors and avatars change the cards already shown.
            LoadSettings();
            g_theme = CurrentTheme();
            for (auto& card : g_cards) {
                card.showAvatar = g_settings.showAvatars && RuleFor(card.info.app).avatar;
                ReleaseCard(card);
                card.title = card.text = nullptr;
                card.avatar = card.sourceIcon = nullptr;
                LayoutCard(card);
            }
            Redraw();
            return 0;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_LBUTTONDOWN: {
            // A press on a card (not its reply box or buttons) may become a sideways swipe that dismisses it.
            Hit hit = HitTest(POINT{(short)LOWORD(lParam), (short)HIWORD(lParam)});
            if (hit.card >= 0 && hit.part != Part::Input && hit.part != Part::Button && !g_cards[hit.card].ticket) {
                g_dragCard = hit.card;
                if (!g_cards[hit.card].flingOut) g_cards[hit.card].flingAt = 0;  // caught while springing back
                g_dragStart = (short)LOWORD(lParam) / Scale();
                g_dragMoved = false;
                SetCapture(hwnd);
            }
            return 0;
        }
        case WM_CAPTURECHANGED:
            if (g_dragCard >= 0 && g_dragCard < (int)g_cards.size() && (HWND)lParam != hwnd) {
                g_cards[g_dragCard].dragX = 0;
                g_dragCard = -1;
                Redraw();
            }
            return 0;
        case WM_MOUSEMOVE: {
            if (g_dragCard >= 0 && (wParam & MK_LBUTTON)) {
                if (g_dragCard < (int)g_cards.size()) {
                    float dx = (short)LOWORD(lParam) / Scale() - g_dragStart;
                    if (std::abs(dx) > 6) g_dragMoved = true;
                    g_cards[g_dragCard].dragX = g_dragMoved ? dx : 0;
                    g_holdUntil = ULLONG_MAX;
                    Redraw();
                }
                return 0;
            }
            Hit hit = HitTest(POINT{(short)LOWORD(lParam), (short)HIWORD(lParam)});
            g_holdUntil = hit.card >= 0 ? ULLONG_MAX : GetTickCount64() + kHoverGraceMs;
            if (!(hit == g_hover)) {
                if (hit.card != g_hover.card) {
                    CloseMuteLists();
                }
                g_hover = hit;
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                TrackMouseEvent(&tme);
                Redraw();
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            g_holdUntil = GetTickCount64() + kHoverGraceMs;
            g_hover = {};
            CloseMuteLists();
            Redraw();
            return 0;
        case WM_LBUTTONUP: {
            if (g_dragCard >= 0) {
                int index = g_dragCard;
                bool moved = g_dragMoved;
                g_dragCard = -1;
                ReleaseCapture();
                if (moved && index < (int)g_cards.size()) {
                    Card& card = g_cards[index];
                    float cardWidth = g_settings.width - 2 * kPad;
                    if (std::abs(card.dragX) >= std::min(100.f, cardWidth * .3f)) {
                        card.flingFrom = card.dragX;
                        card.flingAt = NowMs();
                        card.flingOut = true;
                        SendCommand(card, Action::Dismiss);
                        card.info.inputFocused = false;
                        card.goneAt = NowMs();
                        g_skipped.push_back(card.info.id);
                    } else {
                        card.flingFrom = card.dragX;
                        card.flingAt = NowMs();
                        card.flingOut = false;
                    }
                    Redraw();
                    return 0;
                }
            }
            Hit hit = HitTest(POINT{(short)LOWORD(lParam), (short)HIWORD(lParam)});
            if (hit.card < 0) {
                return 0;
            }
            Card& card = g_cards[hit.card];
            if (card.ticket) return 0;
            if (card.preview) {
                card.goneAt=NowMs();
                Redraw();
                return 0;
            }
            switch (hit.part) {
                case Part::Body:
                    if (card.muteOpen) {  // a click beside the list's times only closes it
                        card.muteOpen = false;
                        break;
                    }
                    [[fallthrough]];
                case Part::Close:
                    SendCommand(card, hit.part == Part::Body ? Action::Open : Action::Dismiss);
                    card.info.inputFocused = false;
                    card.goneAt = NowMs();
                    g_skipped.push_back(card.info.id);  // the banner may still list it: no new card for it
                    break;
                case Part::Mute:
                    card.muteOpen = !card.muteOpen;
                    break;
                case Part::MuteChoice:
                    MuteApp(card, kMuteTimes[hit.index].minutes);
                    break;
                case Part::Button:
                    SendReply(card, hit.index);
                    break;
                case Part::Input:
                    StartTyping(hwnd, card);
                    break;
                case Part::None:
                    break;
            }
            Redraw();
            return 0;
        }
        case WM_KILLFOCUS:
            EndTyping();
            return 0;
        case WM_CHAR: {
            Card* card = TypingCard();
            if (!card) {
                return 0;
            }
            std::wstring& text = card->info.inputValue;
            wchar_t c = (wchar_t)wParam;
            if (c == L'\r') {
                if (Plain(text).empty()) return 0;
                int send=-1;
                for (int i=0;i<(int)card->info.buttons.size();++i) {
                    if (i==card->copyButton) continue;
                    auto label=Plain(card->info.buttons[i]);
                    if (!_wcsicmp(label.c_str(),L"Send") || !_wcsicmp(label.c_str(),L"Reply") ||
                        !_wcsicmp(label.c_str(),L"Gönder") || !_wcsicmp(label.c_str(),L"Yanıtla")) {
                        send=i; break;
                    }
                }
                if (send>=0 && card->failed!=2) SendReply(*card,send);
            } else if (c==3 && !text.empty()) {
                CopyText(hwnd,text);
            } else if (c == 27) {
                EndTyping();
            } else if (c == L'\b') {
                if (!text.empty()) {
                    text.pop_back();
                    if (!text.empty() && IS_HIGH_SURROGATE(text.back())) {
                        text.pop_back();
                    }
                }
            } else if (c == 0x7F) {  // Ctrl+Backspace: the last word
                while (!text.empty() && iswspace(text.back())) text.pop_back();
                while (!text.empty() && !iswspace(text.back())) text.pop_back();
            } else if (c == 0x16) {  // Ctrl+V
                if (OpenClipboard(hwnd)) {
                    if (HANDLE data = GetClipboardData(CF_UNICODETEXT)) {
                        if (auto clip = (const wchar_t*)GlobalLock(data)) {
                            for (const wchar_t* p = clip; *p; p++) {
                                text += *p == L'\r' || *p == L'\n' || *p == L'\t' ? L' ' : *p;
                            }
                            GlobalUnlock(data);
                        }
                    }
                    CloseClipboard();
                }
            } else if (c >= 0x20) {
                text += c;
            }
            Redraw();
            return 0;
        }
        case WM_SETCURSOR: {
            POINT pt;
            GetCursorPos(&pt);
            ScreenToClient(hwnd, &pt);
            SetCursor(LoadCursor(nullptr, HitTest(pt).part == Part::Input ? IDC_IBEAM : IDC_HAND));
            return TRUE;
        }
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

bool CreateResources() {
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory), nullptr,
                                 reinterpret_cast<void**>(&g_d2d))) ||
        FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                   reinterpret_cast<IUnknown**>(&g_dwrite)))) {
        return false;
    }
    // Without WIC the cards just show letters instead of avatars.
    CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&g_wic));
    auto format = [](DWRITE_FONT_WEIGHT weight, float size, IDWriteTextFormat** out) {
        g_dwrite->CreateTextFormat(L"Segoe UI", nullptr, weight, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                                   size, L"", out);
    };
    format(DWRITE_FONT_WEIGHT_SEMI_BOLD, kFontSize, &g_titleFormat);
    format(DWRITE_FONT_WEIGHT_NORMAL, kFontSize, &g_textFormat);
    format(DWRITE_FONT_WEIGHT_SEMI_BOLD, 17, &g_letterFormat);
    format(DWRITE_FONT_WEIGHT_SEMI_BOLD, kFontSize, &g_buttonFormat);
    format(DWRITE_FONT_WEIGHT_NORMAL, kFontSize, &g_fieldFormat);
    if (!g_titleFormat || !g_textFormat || !g_letterFormat || !g_buttonFormat || !g_fieldFormat) {
        return false;
    }
    // Name on one line, text on at most maxLines lines, both cut with an ellipsis (text-overflow, -webkit-line-clamp).
    DWRITE_TRIMMING trimming{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
    for (IDWriteTextFormat* f : {g_titleFormat, g_textFormat, g_buttonFormat, g_fieldFormat}) {
        IDWriteInlineObject* ellipsis = nullptr;
        g_dwrite->CreateEllipsisTrimmingSign(f, &ellipsis);
        f->SetTrimming(&trimming, ellipsis);
        if (ellipsis) {
            ellipsis->Release();
        }
    }
    for (IDWriteTextFormat* f : {g_titleFormat, g_textFormat}) {
        f->SetLineSpacing(DWRITE_LINE_SPACING_METHOD_UNIFORM, kLine, kLine * 0.8f);
    }
    g_titleFormat->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    g_textFormat->SetWordWrapping(DWRITE_WORD_WRAPPING_EMERGENCY_BREAK);
    for (IDWriteTextFormat* f : {g_buttonFormat, g_fieldFormat}) {
        f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        f->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    }
    g_buttonFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
    g_letterFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
    g_letterFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    // Icon font for the mute button; without one the button is an empty circle.
    IDWriteFontCollection* fonts = nullptr;
    if (SUCCEEDED(g_dwrite->GetSystemFontCollection(&fonts, FALSE))) {
        for (const wchar_t* family : {L"Segoe Fluent Icons", L"Segoe MDL2 Assets"}) {
            UINT32 at = 0;
            BOOL exists = FALSE;
            if (SUCCEEDED(fonts->FindFamilyName(family, &at, &exists)) && exists) {
                g_dwrite->CreateTextFormat(family, nullptr, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
                                           DWRITE_FONT_STRETCH_NORMAL, 11, L"", &g_iconFormat);
                g_dwrite->CreateTextFormat(family, nullptr, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
                                           DWRITE_FONT_STRETCH_NORMAL, 18, L"", &g_bigIconFormat);
                break;
            }
        }
        fonts->Release();
    }
    for (IDWriteTextFormat* f : {g_iconFormat, g_bigIconFormat}) {
        if (f) {
            f->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            f->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
    }

    D2D1_RENDER_TARGET_PROPERTIES props{D2D1_RENDER_TARGET_TYPE_DEFAULT,
                                        {DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED},
                                        0,
                                        0,
                                        D2D1_RENDER_TARGET_USAGE_NONE,
                                        D2D1_FEATURE_LEVEL_DEFAULT};
    if (FAILED(g_d2d->CreateDCRenderTarget(&props, &g_target))) {
        return false;
    }
    g_target->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    g_memDC = CreateCompatibleDC(nullptr);
    return true;
}

void ReleaseResources() {
    for (auto& card : g_cards) {
        ReleaseCard(card);
    }
    g_cards.clear();
    if (g_bitmap) {
        if (g_originalBitmap) SelectObject(g_memDC, g_originalBitmap);
        DeleteObject(g_bitmap);
        g_bitmap = nullptr;
        g_originalBitmap = nullptr;
        g_bitmapSize = {};
    }
    if (g_memDC) {
        DeleteDC(g_memDC);
        g_memDC = nullptr;
    }
    for (IUnknown* object : std::initializer_list<IUnknown*>{g_target, g_iconFormat, g_bigIconFormat, g_fieldFormat, g_buttonFormat, g_letterFormat,
                                                             g_textFormat, g_titleFormat, g_dwrite, g_wic, g_d2d}) {
        if (object) {
            object->Release();
        }
    }
}

extern "C" IMAGE_DOS_HEADER __ImageBase;

DWORD WINAPI UiThread(LPVOID) {
    if (!IsShellProcess()) {
        return 0;
    }
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    WNDCLASSW wc{};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = (HINSTANCE)&__ImageBase;
    wc.lpszClassName = kWindowClass;
    // The card window hides the banners (SetWindowPos_Hook), so it comes only once the worker can read toasts; if the
    // worker ends first (no UI Automation), the normal banners stay.
    HANDLE waits[] = {g_stopEvent, g_workerReady, g_workerThread};
    bool workerReady = WaitForMultipleObjects(3, waits, FALSE, INFINITE) == WAIT_OBJECT_0 + 1;
    if (!workerReady) {
        Log(L"No card window: the worker didn't start");
    } else if (!CreateResources()) {
        Log(L"Direct2D/DirectWrite unavailable");
    } else if (!RegisterClassW(&wc)) {
        Log(L"Registering the window class failed (%lu)", GetLastError());
    } else {
        g_window = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kWindowClass,
                                   kCardTitle, WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, wc.hInstance, nullptr);
        Log(L"Card window %p (error %lu)", g_window.load(), g_window ? 0 : GetLastError());
        // Out-of-context window events arrive through this thread's message loop.
        g_eventHook = HookBannerEvents();
        // Waiting on the stop event directly: a WM_QUIT posted before this thread had a message queue would be lost.
        // While animating it doesn't wait: after the messages, DwmFlush waits for the next screen refresh and a frame
        // is drawn, so animations run at the monitor's rate (60, 144 Hz...) instead of a ~64 Hz timer.
        for (;;) {
            DWORD woke = MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, g_animating ? 0 : INFINITE, QS_ALLINPUT);
            if (woke == WAIT_OBJECT_0 || woke == WAIT_FAILED) {
                break;
            }
            MSG msg;
            while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
                TranslateMessage(&msg);  // keys to WM_CHAR for the reply typed on a card
                DispatchMessage(&msg);
            }
            if (g_animating) {
                if (FAILED(DwmFlush())) {
                    Sleep(8);
                }
                Redraw();
            }
        }
        if (g_eventHook) {
            UnhookWinEvent(g_eventHook);
            g_eventHook = nullptr;
        }
        HWND window = g_window.exchange(nullptr);
        DestroyWindow(window);
        UnregisterClassW(kWindowClass, wc.hInstance);
    }
    ReleaseResources();
    CoUninitialize();
    return 0;
}

// Tray capture must still work when notifications or card rendering are unavailable.
HANDLE trayThread{};
void RecoverLostShell() {
    if (FindWindowW(L"PebbleShellTiling", nullptr)) return;
    EnumWindows(WPTiling::RecoverWindow, 0);
    RestoreInterruptedGamma();
}

DWORD WINAPI TrayWorker(LPVOID) {
    if (!IsShellProcess()) return 0;
    HANDLE waits[] = {g_stopEvent, nullptr};
    bool missing = false;
    for (;;) {
        WPTiling::TrayStart();
        if (!waits[1]) {
            HWND h = FindWindowW(L"PebbleShellTiling", nullptr);
            DWORD pid = 0;
            if (h && GetWindowThreadProcessId(h, &pid) && pid) {
                waits[1] = OpenProcess(SYNCHRONIZE, FALSE, pid);
                missing = false;
            } else if (!missing) {
                RecoverLostShell();
                missing = true;
            }
        }
        DWORD result = WaitForMultipleObjects(waits[1] ? 2 : 1, waits, FALSE, waits[1] ? 2000 : 500);
        if (result == WAIT_OBJECT_0 || result == WAIT_FAILED) break;
        if (result == WAIT_OBJECT_0 + 1) {
            CloseHandle(waits[1]);
            waits[1] = nullptr;
            RecoverLostShell();
            missing = true;
        }
    }
    if (waits[1]) CloseHandle(waits[1]);
    WPTiling::TrayStop();
    return 0;
}

bool StartCards() {
    g_stopEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    g_wakeEvent = CreateEvent(nullptr, FALSE, FALSE, nullptr);
    g_workerReady = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent || !g_wakeEvent || !g_workerReady) {
        return false;
    }
    trayThread = CreateThread(nullptr, 0, TrayWorker, nullptr, 0, nullptr);
    // The worker first: the card thread waits for it (see UiThread).
    g_workerThread = CreateThread(nullptr, 0, WorkerThread, nullptr, 0, nullptr);
    if (!g_workerThread) {
        return false;
    }
    g_uiThread = CreateThread(nullptr, 0, UiThread, nullptr, 0, nullptr);
    return g_uiThread != nullptr;
}

// Both threads end soon after the stop event: the card thread waits on it, the worker checks it between toasts
// and while reading a new one.
// Let the taskbar process synchronous subclass messages during shutdown.
void StopCards() {
    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }
    for (HANDLE* handle : {&trayThread, &g_uiThread, &g_workerThread, &g_wakeEvent, &g_workerReady, &g_stopEvent}) {
        if (*handle) {
            if (handle == &trayThread || handle == &g_uiThread || handle == &g_workerThread) {
                while (MsgWaitForMultipleObjectsEx(1, handle, INFINITE, QS_SENDMESSAGE,
                                                   MWMO_INPUTAVAILABLE) == WAIT_OBJECT_0 + 1) {
                    MSG msg;
                    PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE | PM_QS_SENDMESSAGE);
                }
                WaitForSingleObject(*handle, INFINITE);
            }
            CloseHandle(*handle);
            *handle = nullptr;
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
// Process roles: ShellExperienceHost only hides the banner; explorer hides it too (some builds move it from there),
// Explorer also runs the notification UI and the tray subclass. Tiling runs in the tool process.

// Sound: ShellExperienceHost plays a toast's sound by opening its .wav when the banner comes up, and banners come one
// at a time (about 7 s each), so with the cards the sounds would keep coming after the cards are gone. While the card
// window exists, opening a sound from %WINDIR%\Media fails there, and the card thread plays one sound per new batch
// of cards (PlayCardSound). Looping alarm and call sounds (Alarm*, Ring*) stay with Windows: those toasts wait for
// their banner anyway.
using CreateFileW_t = decltype(&CreateFileW);
CreateFileW_t CreateFileW_Original;
HANDLE WINAPI CreateFileW_Hook(LPCWSTR name, DWORD access, DWORD share, LPSECURITY_ATTRIBUTES sa, DWORD disposition,
                               DWORD flags, HANDLE templateFile) {
    static const std::wstring media = [] {
        WCHAR dir[MAX_PATH];
        UINT n = GetWindowsDirectoryW(dir, ARRAYSIZE(dir));
        return n && n < ARRAYSIZE(dir) ? std::wstring(dir) + L"\\Media\\" : std::wstring();
    }();
    if (name && !media.empty()) {
        size_t n = wcslen(name);
        const WCHAR* file = name + std::min(n, media.size());
        if (n > media.size() + 4 && _wcsnicmp(name, media.c_str(), media.size()) == 0 &&
            _wcsicmp(name + n - 4, L".wav") == 0 && !wcschr(file, L'\\') && _wcsnicmp(file, L"Alarm", 5) != 0 &&
            _wcsnicmp(file, L"Ring", 4) != 0 && FindWindowW(kWindowClass, nullptr) &&
            // with Windows playing the sounds, only the shell's do not disturb (when it silences sounds) mutes them
            (g_soundMode != 1 || [] { bool silence = false; return ShellDnd(&silence) && silence; }())) {
            Log(L"Banner sound muted");
            SetLastError(ERROR_FILE_NOT_FOUND);
            return INVALID_HANDLE_VALUE;
        }
    }
    return CreateFileW_Original(name, access, share, sa, disposition, flags, templateFile);
}

BOOL CardsInit() {
    WCHAR path[MAX_PATH];
    if (!GetModuleFileName(nullptr, path, ARRAYSIZE(path))) {
        return FALSE;
    }
    const WCHAR* base = wcsrchr(path, L'\\');
    base = base ? base + 1 : path;
    bool explorer = _wcsicmp(base, L"explorer.exe") == 0;
    if (!explorer && _wcsicmp(base, L"ShellExperienceHost.exe") != 0) {
        return FALSE;
    }
    WindhawkUtils::SetFunctionHook(SetWindowPos, SetWindowPos_Hook, &SetWindowPos_Original);
    if (!explorer) {
        // kernelbase's export: kernel32's CreateFileW is only a stub, and most Windows DLLs call kernelbase directly.
        if (auto createFile = (CreateFileW_t)(void*)GetProcAddress(GetModuleHandleW(L"kernelbase.dll"), "CreateFileW")) {
            WindhawkUtils::SetFunctionHook(createFile, CreateFileW_Hook, &CreateFileW_Original);
        }
    }
    g_explorer = explorer;
    Log(L"Loaded in %s", base);
    return TRUE;
}

void CardsAfterInit() {
    HideExistingBanner();
    LoadSettings();
    if (g_explorer && !StartCards()) {
        Log(L"Starting the cards failed");
    }
}

void CardsSettingsChanged() {
    if (!g_explorer) {
        LoadSettings();  // ShellExperienceHost: only the sound mode matters here (see g_soundMode)
    } else if (HWND window = g_window) {
        PostMessage(window, WM_APP_SETTINGS, 0, 0);
    }
}

void CardsBeforeUninit() {
    // A banner that stays up (a reminder, an alarm) would otherwise stay off the screen until Windows moves it.
    RestoreBanner();
}

void CardsUninit() {
    if (g_explorer) {
        StopCards();
        DWORD shellPid = 0;
        GetWindowThreadProcessId(GetShellWindow(), &shellPid);
        if (shellPid == GetCurrentProcessId()) RecoverLostShell();
        if (sqliteModule) { FreeLibrary(sqliteModule); sqliteModule = nullptr; }
    }
}

} // WPCards
#undef Log
namespace {
// The panel worker's own read-only connection. WPCards::g_db belongs to the card worker thread alone: sharing it
// (1.4.3) let one thread close or step it while the other used it, corrupting the heap (0xC0000374).
WPCards::sqlite3* g_panelDb = nullptr;
void ClosePanelSources() {
    if (g_panelDb) { WPCards::g_sqlite.close(g_panelDb); g_panelDb = nullptr; }
}
WPCards::sqlite3_stmt* PanelPrepare(const std::string& sql) {
    if (!g_panelDb) {
        auto folder = WPCards::NotificationFolder();
        if (folder.empty() || !WPCards::LoadSqlite()) return nullptr;
        auto path = WPCards::ToUtf8(folder + L"\\wpndatabase.db");
        if (WPCards::g_sqlite.open_v2(path.c_str(), &g_panelDb, WPCards::SQLITE_OPEN_READONLY, nullptr) != 0) {
            ClosePanelSources();
            return nullptr;
        }
    }
    WPCards::sqlite3_stmt* stmt = nullptr;
    if (WPCards::g_sqlite.prepare_v2(g_panelDb, sql.c_str(), -1, &stmt, nullptr) != 0) return nullptr;
    return stmt;
}

// Called only by the listener worker after notification access has been granted.
// The tool process has its own read-only connection, independent of Explorer.
void ResolvePanelSources(std::vector<Note>& notes) {
    if (notes.empty()) return;
    // Per notification: the app's AUMID and the sender's picture (appLogoOverride) from the stored toast payload.
    struct Found { std::wstring id; std::shared_ptr<std::vector<uint8_t>> avatar; bool done = false, canReply = false; };
    static std::map<std::wstring,std::wstring> names;
    static std::map<std::pair<uint32_t,int64_t>,Found> known;
    static std::map<std::wstring,std::shared_ptr<std::vector<uint8_t>>> pictures;
    auto assign=[&](Note& n,const Found& f) {
        if (n.aumid.empty() && !f.id.empty()) n.aumid=f.id;
        if (!n.aumid.empty()) {
            n.source=Lower(n.aumid);
            if (n.app.empty()) {
                auto& name=names[n.aumid];
                if (name.empty()) name=WPCards::AppName(n.aumid);
                n.app=name;
            }
        }
        n.avatar=f.avatar;
        n.canReply=f.canReply;
    };
    auto picture=[&](const std::wstring& path) -> std::shared_ptr<std::vector<uint8_t>> {
        if (path.empty()) return nullptr;
        if (auto it=pictures.find(path);it!=pictures.end()) return it->second;
        std::shared_ptr<std::vector<uint8_t>> data;
        HANDLE f=CreateFileW(path.c_str(),GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,nullptr,OPEN_EXISTING,0,nullptr);
        if (f!=INVALID_HANDLE_VALUE) {
            LARGE_INTEGER size{};
            if (GetFileSizeEx(f,&size) && size.QuadPart>0 && size.QuadPart<=4194304) {
                auto bytes=std::make_shared<std::vector<uint8_t>>((size_t)size.QuadPart);
                DWORD read=0;
                if (ReadFile(f,bytes->data(),(DWORD)bytes->size(),&read,nullptr) && read==bytes->size()) data=bytes;
            }
            CloseHandle(f);
        }
        if (pictures.size()>256) pictures.clear();
        pictures[path]=data;
        return data;
    };
    auto deadline = GetTickCount64() + 2500;
    auto webPicture=[&](const std::string& payload) -> std::shared_ptr<std::vector<uint8_t>> {
        if (!remoteAvatars || g_exiting || GetTickCount64() >= deadline) return nullptr;
        for (size_t at=0;(at=payload.find("<image",at))!=std::string::npos;at++) {
            size_t end=payload.find('>',at);
            if (end==std::string::npos) break;
            std::string tag=payload.substr(at,end-at);
            if (WPCards::Attribute(tag,"placement")!="appLogoOverride") continue;
            auto src=WPCards::FromUtf8(WPCards::XmlUnescape(WPCards::Attribute(tag,"src")));
            if (_wcsnicmp(src.c_str(),L"https://",8)!=0) return nullptr;
            if (auto it=pictures.find(src);it!=pictures.end()) return it->second;
            std::shared_ptr<std::vector<uint8_t>> data;
            try {
                winrt::Windows::Web::Http::HttpClient client;
                auto ready = [&](auto const& op) {
                    using winrt::Windows::Foundation::AsyncStatus;
                    while (op.Status() == AsyncStatus::Started) {
                        if (!remoteAvatars || g_exiting || GetTickCount64() >= deadline) {
                            op.Cancel();
                            return false;
                        }
                        Sleep(25);
                    }
                    return op.Status() == AsyncStatus::Completed;
                };
                using namespace winrt::Windows::Storage::Streams;
                auto open = client.GetInputStreamAsync(winrt::Windows::Foundation::Uri(src));
                if (!ready(open)) return nullptr;
                auto stream = open.GetResults();
                constexpr uint32_t limit = 4u << 20;
                auto read = stream.ReadAsync(Buffer(limit + 1), limit + 1, InputStreamOptions::None);
                if (!ready(read)) return nullptr;
                auto buffer = read.GetResults();
                if (buffer.Length()>0 && buffer.Length()<=limit) {
                    data=std::make_shared<std::vector<uint8_t>>(buffer.data(),buffer.data()+buffer.Length());
                }
            } catch (...) {}
            if (pictures.size()>16) pictures.clear();
            pictures[src]=data;
            return data;
        }
        return nullptr;
    };
    if (known.size()>1024) known.clear();
    std::vector<Note*> missing;
    for (auto& n:notes) {
        auto it=known.find({n.id,n.time});
        if (it!=known.end() && it->second.done) assign(n,it->second);
        else missing.push_back(&n);
    }
    if(missing.empty()) return;
    const std::string join=" FROM Notification n JOIN NotificationHandler h ON h.RecordId=n.HandlerId WHERE n.Type='toast'";
    auto rows=PanelPrepare("SELECT n.Id,n.ArrivalTime,h.PrimaryId,n.Payload"+join);
    if(!rows) rows=PanelPrepare("SELECT 0,n.ArrivalTime,h.PrimaryId,n.Payload"+join);
    if(!rows) return;
    struct Finalize { WPCards::sqlite3_stmt* p; ~Finalize(){ WPCards::g_sqlite.finalize(p); } } guard{rows};
    struct Row { std::wstring id; std::string payload; };
    std::map<uint32_t,Row> ids;
    std::map<int64_t,Row> bySecond;
    std::set<int64_t> ambiguous;
    while(WPCards::g_sqlite.step(rows)==WPCards::SQLITE_ROW) {
        uint32_t id=(uint32_t)strtoull(WPCards::Column(rows,0).c_str(),nullptr,10);
        int64_t sec=atoll(WPCards::Column(rows,1).c_str())/10000000LL-11644473600LL;
        Row row{WPCards::FromUtf8(WPCards::Column(rows,2)),WPCards::Column(rows,3)};
        if (row.id.empty()) continue;
        if(id) ids[id]=row;
        auto [it,inserted]=bySecond.emplace(sec,row);
        if(!inserted && it->second.id!=row.id) ambiguous.insert(sec);
    }
    for (auto n:missing) {
        const Row* row=nullptr;
        if (auto it=ids.find(n->id);it!=ids.end()) row=&it->second;
        else if (auto it=bySecond.find(n->time);it!=bySecond.end() && !ambiguous.count(n->time)) row=&it->second;
        Found f;
        f.done=true;
        if (row) {
            f.id=row->id;
            f.canReply=row->payload.find("<input")!=std::string::npos && (ReplyAllowed(n->aumid) || ReplyAllowed(n->app));
            f.avatar=picture(WPCards::AvatarFromPayload(row->payload,n->aumid.empty()?row->id:n->aumid));
            if (!f.avatar) f.avatar=webPicture(row->payload);
        }
        known[{n->id,n->time}]=f;
        assign(*n,f);
    }
}
}

////////////////////////////////////////////////////////////////////////////////
// The window manager runs on its own thread inside the existing Windhawk tool.
// Kept in its own namespace: its names (g_stop, g_hwnd, Trim, ...) are its own.
////////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include <dwmapi.h>
#include <d3d11.h>
#include <dcomp.h>
#include <wrl/client.h>
#include <shellapi.h>
#include <shellscalingapi.h>

#include <algorithm>
#include <climits>
#include <cmath>
#include <cstdio>
#include <cwctype>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

#ifndef EVENT_OBJECT_UNCLOAKED
#define EVENT_OBJECT_UNCLOAKED 0x8018
#endif

namespace WPTiling {

// A value set in the shell's settings window wins until the same setting is changed in Windhawk.
int TileInt(const wchar_t* name) {
    std::wstring o;
    if (::OverrideFor(name, true, o)) return _wtoi(o.c_str());
    return Wh_GetIntSetting(name);
}

// ============================================================================
// Types
// ============================================================================

enum class Axis { H, V };
enum class Dir { None, Left, Right, Up, Down };
enum class State { Tiling, Floating, Fullscreen, Minimized };
enum class Layout { Tree, Columns, Rows, Grid, Master, Monocle, Spiral };

constexpr UINT KM_ALT = 1, KM_CTRL = 2, KM_SHIFT = 4, KM_WIN = 8;
constexpr DWORD kBorderAttr = 34;  // DWMWA_BORDER_COLOR
constexpr COLORREF kColorDefault = 0xFFFFFFFF;
constexpr UINT WM_APP_BINDING = WM_APP + 1;
constexpr UINT WM_APP_RELOAD = WM_APP + 2;
constexpr UINT_PTR TIMER_SWEEP = 1, TIMER_FFC = 2, TIMER_FOCUSCHECK = 3,
                   TIMER_RELAYOUT = 4, TIMER_MONITORS = 5;

struct Workspace;
struct Monitor;

struct Preview;
struct Curve {
    double x1=.2,y1=0,x2=0,y2=1;
    static double coord(double t,double a,double b) {
        double u=1-t;
        return 3*u*t*(u*a+t*b)+t*t*t;
    }
    double sample(double x) const {
        if(x<=0 || x>=1) return std::clamp(x,0.,1.);
        double lo=0,hi=1;
        for(int i=0;i<18;++i) {
            double mid=(lo+hi)*.5;
            if(coord(mid,x1,x2)<x) lo=mid; else hi=mid;
        }
        return coord((lo+hi)*.5,y1,y2);
    }
};
Curve ParseCurve(const std::wstring& name) {
    if(name==L"linear") return {0,0,1,1};
    if(name==L"smooth") return {1./3,0,2./3,1};
    if(name==L"easeIn") return {.42,0,1,1};
    if(name==L"easeOut") return {0,0,.58,1};
    if(name==L"easeInOut") return {.42,0,.58,1};
    if(name==L"quick") return {.05,.7,.1,1};
    return {};
}

struct Node {
    int minW=1,minH=1,misses=0;
    Curve animCurve{};
    RECT pendingBase{};
    double pendingUntil=0;
    RECT animFrom{},animTo{};
    double animStart=0,animNext=0,animDuration=0;
    bool entering=false;
    std::shared_ptr<Preview> preview;
    bool isSplit = false;
    Node* parent = nullptr;
    std::vector<Node*> children;
    Axis axis = Axis::H;
    double size = 1.0;
    RECT rect{};
    // window
    HWND hwnd = nullptr;
    State state = State::Tiling;
    State prevState = State::Tiling;
    Workspace* ws = nullptr;
    RECT floatRect{};
    bool utilityDrag = false;
    bool fixedSize = false;
    bool centerOnOpen = false;
    bool centerOnRestore = false;
    ULONGLONG checkCenterAt = 0;
    bool hasFloatRect = false;
    bool hiddenByWm = false;
    DWORD visTick = 0;
    bool maximized = false;
    DWORD launchTick = 0;
    COLORREF border = kColorDefault;
};

struct Monitor {
    double hz=60;
    std::wstring device;
    HMONITOR h = nullptr;
    RECT rc{}, work{};
    UINT dpi = 96;
    bool landscape = true;
    Workspace* active = nullptr;
    bool alive = true;
};

struct Workspace {
    std::wstring name;
    int bind = -1;
    Monitor* mon = nullptr;
    Node* root = nullptr;
    std::vector<Node*> focus;  // MRU
    Layout layout = Layout::Tree;
    Layout cfgLayout = Layout::Tree;
    // Relative split positions for fixed presets, independent of DPI.
    struct Divider { int at; double offset; };
    std::vector<Divider> cuts[2];
    size_t lastCount = 0;
    double masterRatio = 0.55;
};

struct Combo {
    UINT vk;
    UINT mods;
};
struct Binding {
    Combo combo;
    std::wstring action, value;
};
struct Rule {
    std::wstring proc, cls, title, command;
};
struct WsCfg {
    std::wstring name;
    int bind;
    Layout layout;
};

struct Settings {
    int frameHz=0, openScale=35, openMs=260, closeMs=160, layoutMs=240, swapMs=240, fullMs=260, floatingMs=230, liftMs=180, slideMs=260, fadeMs=90;
    int dropRadius=14;
    Curve openCurve,closeCurve,layoutCurve,swapCurve,fullCurve,floatingCurve,liftCurve,slideCurve,fadeCurve;
    bool noGrowth=false;
    bool squareDropHint=false;
    bool hideDropHint=false, noMotion=false;
    bool noSlides = false;
    bool badge = true;
    int badgeX[2]{}, badgeY[2]{};
    bool padded = false;
    int innerGap = 10, outerGap = 10;
    bool borders = true, inactiveBorders = false;
    COLORREF activeColor = RGB(0x8d, 0xbc, 0xff);
    COLORREF inactiveColor = RGB(0xa1, 0xa1, 0xa1);
    bool focusFollowsCursor = false, cursorFollowsFocus = false;
    bool floatAll = false;  // windowMode: floating: every window keeps the place Windows gives it
    bool backAndForth = false, floatNonResizable = true;
    std::vector<Binding> bindings;
    std::vector<Rule> rules;
    std::vector<WsCfg> workspaces;
} S;

// ============================================================================
// Globals
// ============================================================================

HANDLE g_thread = nullptr, g_stop = nullptr;
int dotsHeight=0; ULONGLONG dotsUntil=0;
HWND g_hwnd = nullptr;
HHOOK g_kbHook = nullptr;
std::vector<HWINEVENTHOOK> g_evHooks;
std::vector<std::unique_ptr<Monitor>> g_mons;
std::vector<std::unique_ptr<Workspace>> g_wss;
std::vector<Node*> g_wins;
Workspace parking;
struct ScratchSlot {
    HWND hwnd{},neighbor{};
    std::wstring home;
    State state{},previous{};
    Layout layout{};
    RECT rect{};
    Axis axis{};
    double share{};
    size_t index{};
    bool after{},hasRect{};
} pad;
std::vector<HWND> g_ignored;
// Windows managed once and let go while still alive (hidden by their app, or a late hide during quick switches).
// When one comes back it stays on its own display: only new windows open where the pointer is.
std::set<HWND> g_seen;
Workspace* g_lastWs = nullptr;
Workspace* g_recentWs = nullptr;
Workspace* g_focusCheckWs = nullptr;
bool g_paused = false, g_exited = false;
std::vector<DWORD> g_swallowed;
HWND g_msHwnd = nullptr;
RECT g_msStart{};

// forward
void StopDrag(bool restore);
void LayoutWs(Workspace* ws);
void UpdateBorders();
void RebuildKeyTable();
void FocusNode(Node* n);
void FocusWsContent(Workspace* ws);
void ShowWsOn(Workspace* ws, Monitor* m, bool animate=false);
void MoveNodeToWs(Node* n, Workspace* dst, Dir edge, bool keepPos);
void ExecCommandString(const std::wstring& s, Node* subj);
void Unmanage(HWND h);
void SetState(Node* n, State s, bool centered = false, bool asked = false, bool nativeRestore = false);
Node* FindInDirection(Workspace* ws, Node* cur, RECT ref, Dir d,
                      bool floatMode);
Node* MonocleNeighbor(Workspace* ws, Node* cur, Dir d, bool wrap);

// ============================================================================
// Utils
// ============================================================================

std::wstring Lower(std::wstring s) {
    for (auto& c : s) c = (wchar_t)towlower(c);
    return s;
}

std::wstring Trim(const std::wstring& s) {
    size_t a = s.find_first_not_of(L" \t\r\n");
    if (a == std::wstring::npos) return L"";
    size_t b = s.find_last_not_of(L" \t\r\n");
    return s.substr(a, b - a + 1);
}

bool WildMatch(const wchar_t* p, const wchar_t* s) {
    const wchar_t* star = nullptr;
    const wchar_t* ss = nullptr;
    while (*s) {
        if (*p == L'?' ||
            (*p && *p != L'*' && towlower(*p) == towlower(*s))) {
            p++;
            s++;
            continue;
        }
        if (*p == L'*') {
            star = p++;
            ss = s;
            continue;
        }
        if (star) {
            p = star + 1;
            s = ++ss;
            continue;
        }
        return false;
    }
    while (*p == L'*') p++;
    return !*p;
}

std::vector<std::wstring> SplitOutsideQuotes(const std::wstring& s,
                                             wchar_t sep) {
    std::vector<std::wstring> out;
    std::wstring cur;
    bool q = false;
    for (wchar_t c : s) {
        if (c == L'"') q = !q;
        if (c == sep && !q) {
            out.push_back(cur);
            cur.clear();
        } else {
            cur += c;
        }
    }
    out.push_back(cur);
    return out;
}

std::vector<std::wstring> Tokenize(const std::wstring& s) {
    std::vector<std::wstring> out;
    std::wstring cur;
    bool q = false, has = false;
    for (wchar_t c : s) {
        if (c == L'"') {
            q = !q;
            has = true;
            continue;
        }
        if (!q && iswspace(c)) {
            if (has || !cur.empty()) out.push_back(cur);
            cur.clear();
            has = false;
            continue;
        }
        cur += c;
    }
    if (has || !cur.empty()) out.push_back(cur);
    return out;
}

int RW(const RECT& r) { return r.right - r.left; }
int RH(const RECT& r) { return r.bottom - r.top; }

std::wstring GetStr(const wchar_t* name) {
    std::wstring o;
    if (::OverrideFor(name, false, o)) return o;
    PCWSTR v = Wh_GetStringSetting(name);
    std::wstring r = v ? v : L"";
    Wh_FreeStringSetting(v);
    return r;
}

COLORREF ParseColor(std::wstring s, COLORREF def) {
    s = Trim(s);
    if (!s.empty() && s[0] == L'#') s = s.substr(1);
    if (s.size() != 6) return def;
    wchar_t* e = nullptr;
    unsigned long v = wcstoul(s.c_str(), &e, 16);
    if (e && *e) return def;
    return RGB((v >> 16) & 0xff, (v >> 8) & 0xff, v & 0xff);
}

Layout ParseLayout(const std::wstring& s) {
    std::wstring l = Lower(Trim(s));
    if (l == L"columns") return Layout::Columns;
    if (l == L"rows") return Layout::Rows;
    if (l == L"grid") return Layout::Grid;
    if (l == L"master") return Layout::Master;
    if (l == L"monocle") return Layout::Monocle;
    if (l == L"spiral" || l == L"dwindle") return Layout::Spiral;
    return Layout::Tree;
}

// ============================================================================
// Keys
// ============================================================================

UINT KeyFromName(const std::wstring& k) {
    if (k.empty()) return 0;
    if (k.size() == 1) {
        wchar_t c = (wchar_t)towupper(k[0]);
        if ((c >= L'A' && c <= L'Z') || (c >= L'0' && c <= L'9')) return c;
        switch (c) {
            case L',': return VK_OEM_COMMA;
            case L'.': return VK_OEM_PERIOD;
            case L'-': return VK_OEM_MINUS;
            case L'=': return VK_OEM_PLUS;
            case L';': return VK_OEM_1;
            case L'/': return VK_OEM_2;
            case L'`': return VK_OEM_3;
            case L'[': return VK_OEM_4;
            case L'\\': return VK_OEM_5;
            case L']': return VK_OEM_6;
            case L'\'': return VK_OEM_7;
        }
        return 0;
    }
    if (k[0] == L'f' && k.size() <= 3 && iswdigit(k[1])) {
        int n = _wtoi(k.c_str() + 1);
        if (n >= 1 && n <= 24) return VK_F1 + n - 1;
    }
    if (k.rfind(L"numpad", 0) == 0 && k.size() == 7 && iswdigit(k[6]))
        return VK_NUMPAD0 + (k[6] - L'0');
    static const struct {
        const wchar_t* n;
        UINT vk;
    } kKeys[] = {
        {L"left", VK_LEFT},          {L"right", VK_RIGHT},
        {L"up", VK_UP},              {L"down", VK_DOWN},
        {L"enter", VK_RETURN},       {L"return", VK_RETURN},
        {L"space", VK_SPACE},        {L"tab", VK_TAB},
        {L"escape", VK_ESCAPE},      {L"esc", VK_ESCAPE},
        {L"backspace", VK_BACK},     {L"delete", VK_DELETE},
        {L"del", VK_DELETE},         {L"insert", VK_INSERT},
        {L"home", VK_HOME},          {L"end", VK_END},
        {L"pageup", VK_PRIOR},       {L"pagedown", VK_NEXT},
        {L"minus", VK_OEM_MINUS},    {L"plus", VK_OEM_PLUS},
        {L"equal", VK_OEM_PLUS},     {L"comma", VK_OEM_COMMA},
        {L"period", VK_OEM_PERIOD},  {L"semicolon", VK_OEM_1},
        {L"slash", VK_OEM_2},        {L"backtick", VK_OEM_3},
        {L"bracketleft", VK_OEM_4},  {L"backslash", VK_OEM_5},
        {L"bracketright", VK_OEM_6}, {L"quote", VK_OEM_7},
        {L"printscreen", VK_SNAPSHOT}, {L"pause", VK_PAUSE},
        {L"capslock", VK_CAPITAL},   {L"scrolllock", VK_SCROLL},
        {L"numlock", VK_NUMLOCK},    {L"numpadadd", VK_ADD},
        {L"numpadsubtract", VK_SUBTRACT}, {L"numpadmultiply", VK_MULTIPLY},
        {L"numpaddivide", VK_DIVIDE}, {L"numpaddecimal", VK_DECIMAL},
    };
    for (auto& e : kKeys)
        if (k == e.n) return e.vk;
    return 0;
}

std::vector<Combo> ParseCombos(const std::wstring& s) {
    std::vector<Combo> out;
    for (auto& part : SplitOutsideQuotes(Lower(s), L',')) {
        std::wstring p = Trim(part);
        if (p.empty()) continue;
        Combo c{0, 0};
        bool bad = false;
        for (auto& tok : SplitOutsideQuotes(p, L'+')) {
            std::wstring t = Trim(tok);
            if (t == L"alt" || t == L"lalt" || t == L"ralt" || t == L"menu")
                c.mods |= KM_ALT;
            else if (t == L"ctrl" || t == L"control" || t == L"lctrl" ||
                     t == L"rctrl")
                c.mods |= KM_CTRL;
            else if (t == L"shift" || t == L"lshift" || t == L"rshift")
                c.mods |= KM_SHIFT;
            else if (t == L"win" || t == L"lwin" || t == L"rwin" ||
                     t == L"super")
                c.mods |= KM_WIN;
            else {
                UINT vk = KeyFromName(t);
                if (!vk || c.vk) bad = true;
                c.vk = vk;
            }
        }
        if (!bad && c.vk) out.push_back(c);
        else Wh_Log(L"Invalid key combo: %s", p.c_str());
        break;  // one key per binding
    }
    return out;
}

bool IsModifierVk(DWORD vk) {
    switch (vk) {
        case VK_SHIFT: case VK_LSHIFT: case VK_RSHIFT:
        case VK_CONTROL: case VK_LCONTROL: case VK_RCONTROL:
        case VK_MENU: case VK_LMENU: case VK_RMENU:
        case VK_LWIN: case VK_RWIN:
            return true;
    }
    return false;
}

UINT CurMods() {
    auto d = [](int k) { return (GetAsyncKeyState(k) & 0x8000) != 0; };
    UINT m = 0;
    if (d(VK_MENU)) m |= KM_ALT;
    if (d(VK_CONTROL)) m |= KM_CTRL;
    if (d(VK_SHIFT)) m |= KM_SHIFT;
    if (d(VK_LWIN) || d(VK_RWIN)) m |= KM_WIN;
    return m;
}

static BOOL elevatedProcess(HANDLE p) {
    HANDLE token=NULL;
    if (!OpenProcessToken(p,TOKEN_QUERY,&token)) return FALSE;
    TOKEN_ELEVATION level={0};
    DWORD size=0;
    BOOL elevated=GetTokenInformation(token,TokenElevation,&level,sizeof(level),&size)
                  && level.TokenIsElevated;
    CloseHandle(token);
    return elevated;
}
// Counts each time Tiling acts on a Win shortcut or Win+mouse. The shell reads it from this window (GetPropW) to tell
// a lone Win tap (opens its search) from Win used for something here, which its own hooks may never see.
void NoteWinUse() {
    static std::atomic<UINT_PTR> uses{0};  // the keyboard hook thread and the mouse hook (window manager thread)
    if (g_hwnd) SetPropW(g_hwnd, L"WP.WinUse", (HANDLE)++uses);
}
static void maskDragWin(void) {
    if ((GetAsyncKeyState(VK_LWIN)|GetAsyncKeyState(VK_RWIN))&0x8000) NoteWinUse();
    if (!((GetAsyncKeyState(VK_LWIN)|GetAsyncKeyState(VK_RWIN))&0x8000) ||
        (GetAsyncKeyState(VK_CONTROL)&0x8000)) return;
    INPUT in[2]={0};
    in[0].type=in[1].type=INPUT_KEYBOARD;
    in[0].ki.wVk=in[1].ki.wVk=VK_LCONTROL;
    in[1].ki.dwFlags=KEYEVENTF_KEYUP;
    SendInput(2,in,sizeof(INPUT));
}

void SendMaskKey() {
    INPUT in[2] = {};
    in[0].type = INPUT_KEYBOARD;
    in[0].ki.wVk = 0xE8;  // unassigned; prevents Alt menu / Start menu
    in[1] = in[0];
    in[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, in, sizeof(INPUT));
}

// ============================================================================
// Settings
// ============================================================================

// A monitor is one CSV row. The first occurrence owns a workspace.
void AddMonitorRow(Settings& s,int index,const std::wstring& row) {
    for (auto& raw:SplitOutsideQuotes(row,L',')) {
        auto name=Trim(raw);
        if (name.empty() || name.size()>9 ||
            name.find_first_not_of(L"0123456789")!=std::wstring::npos) continue;
        name=std::to_wstring(_wtoi(name.c_str()));
        if (std::any_of(s.workspaces.begin(),s.workspaces.end(),
            [&](const WsCfg& c){return c.name==name;})) continue;
        std::wstring key=L"layout-"+name;
        int saved=Wh_GetIntValue(key.c_str(),0);
        Layout layout=saved>=0 && saved<7 ? Layout(saved) : Layout::Tree;
        s.workspaces.push_back({name,index,layout});
    }
}

void AddShortcut(Settings& s,std::wstring combo,std::wstring action) {
    if (combo.empty() || action.empty() || combo.find(L',')!=std::wstring::npos) return;
    auto keys=ParseCombos(combo);
    if (keys.empty()) return;
    Combo key=keys.front();
    std::wstring value;
    if (action==L"focus-workspace" || action==L"move-to-workspace" ||
        action==L"send-to-workspace") {
        if (key.vk>='0' && key.vk<='9') value=std::to_wstring(key.vk-'0');
        else if (key.vk>=VK_NUMPAD0 && key.vk<=VK_NUMPAD9)
            value=std::to_wstring(key.vk-VK_NUMPAD0);
        else return;
    } else if (action==L"terminal") {
            action=L"pebble-terminal";

    } else if (action.rfind(L"layout-",0)==0) {
        value=action.substr(7);
        action=L"set-layout";
    }
    s.bindings.push_back({key,action,value});
}


void LoadSettings() {
    ::LoadOverrides();
    Settings s;
    s.openCurve=ParseCurve(GetStr(L"openCurve"));
    s.closeCurve=ParseCurve(GetStr(L"closeCurve"));
    s.layoutCurve=ParseCurve(GetStr(L"layoutCurve"));
    s.swapCurve=ParseCurve(GetStr(L"swapCurve"));
    s.fullCurve=ParseCurve(GetStr(L"fullCurve"));
    s.floatingCurve=ParseCurve(GetStr(L"floatingCurve"));
    s.liftCurve=ParseCurve(GetStr(L"liftCurve"));
    s.slideCurve=ParseCurve(GetStr(L"slideCurve"));
    s.fadeCurve=ParseCurve(GetStr(L"fadeCurve"));
    if (int v=TileInt(L"frameHz"); v>0) s.frameHz=std::clamp(v,1,1000);
    if (int v=TileInt(L"openScale"); v>0) s.openScale=std::clamp(v,10,95);
    if (int v=TileInt(L"openMs"); v>0) s.openMs=std::clamp(v,20,2000);
    if (int v=TileInt(L"closeMs"); v>0) s.closeMs=std::clamp(v,20,2000);
    if (int v=TileInt(L"layoutMs"); v>0) s.layoutMs=std::clamp(v,20,2000);
    if (int v=TileInt(L"swapMs"); v>0) s.swapMs=std::clamp(v,20,2000);
    if (int v=TileInt(L"fullMs"); v>0) s.fullMs=std::clamp(v,20,2000);
    if (int v=TileInt(L"floatingMs"); v>0) s.floatingMs=std::clamp(v,20,2000);
    if (int v=TileInt(L"liftMs"); v>0) s.liftMs=std::clamp(v,20,2000);
    if (int v=TileInt(L"slideMs"); v>0) s.slideMs=std::clamp(v,20,2000);
    if (int v=TileInt(L"fadeMs"); v>0) s.fadeMs=std::clamp(v,20,2000);
    s.noGrowth=TileInt(L"disableOpenGrowth")!=0;
    s.squareDropHint=TileInt(L"squareDropHint")!=0;
    if(int v=TileInt(L"dropRadius"); v>0) s.dropRadius=std::clamp(v,1,80);
    s.hideDropHint=TileInt(L"hideDropHint")!=0;
    s.noMotion=TileInt(L"disableWindowAnimations")!=0;
    s.noSlides = TileInt(L"disableWorkspaceSlides") != 0;
    s.badge = TileInt(L"workspaceBadge") != 0;
    s.badgeX[0] = TileInt(L"badgeX1");
    s.badgeX[1] = TileInt(L"badgeX2");
    s.badgeY[0] = TileInt(L"badgeY1");
    s.badgeY[1] = TileInt(L"badgeY2");
    s.padded = GetStr(L"fullscreenMode") == L"padded";
    s.innerGap = std::clamp((int)TileInt(L"innerGap"), 0, 80);
    s.outerGap = std::clamp((int)TileInt(L"outerGap"), 0, 80);
    s.borders = TileInt(L"focusBorders") != 0;
    s.activeColor = ParseColor(GetStr(L"activeBorderColor"), s.activeColor);
    s.inactiveBorders = TileInt(L"inactiveBorders") != 0;
    s.inactiveColor =
        ParseColor(GetStr(L"inactiveBorderColor"), s.inactiveColor);
    s.focusFollowsCursor = TileInt(L"focusFollowsCursor") != 0;
    s.cursorFollowsFocus = TileInt(L"cursorFollowsFocus") != 0;
    s.backAndForth = TileInt(L"workspaceBackAndForth") != 0;
    s.floatNonResizable = TileInt(L"floatNonResizable") != 0;
    s.floatAll = Lower(Trim(GetStr(L"windowMode"))) == L"floating";

    wchar_t buf[160];
    for (int i = 0; i < 1000; i++) {
        swprintf(buf,160,L"shortcuts[%d].combo",i);
        auto combo=Trim(GetStr(buf));
        swprintf(buf,160,L"shortcuts[%d].action",i);
        auto action=Lower(Trim(GetStr(buf)));
        if (combo.empty() && action.empty()) break;
        AddShortcut(s,combo,action);
    }
    for (int i = 0; i < 1000; i++) {
        Rule r;
        swprintf(buf, 160, L"windowRules[%d].command", i);
        r.command = Trim(GetStr(buf));
        swprintf(buf, 160, L"windowRules[%d].matchProcess", i);
        r.proc = Trim(GetStr(buf));
        swprintf(buf, 160, L"windowRules[%d].matchClass", i);
        r.cls = Trim(GetStr(buf));
        swprintf(buf, 160, L"windowRules[%d].matchTitle", i);
        r.title = Trim(GetStr(buf));
        if (r.command.empty() && r.proc.empty() && r.cls.empty() &&
            r.title.empty())
            break;
        if (!r.command.empty()) s.rules.push_back(std::move(r));
    }
    for (int i=0;i<32;++i) {
        swprintf(buf,160,L"monitors[%d]",i);
        AddMonitorRow(s,i,GetStr(buf));
    }
    S = std::move(s);
}

// ============================================================================
// Tree
// ============================================================================

Node* NewSplit(Axis a) {
    Node* n = new Node();
    n->isSplit = true;
    n->axis = a;
    return n;
}

Axis Flip(Axis a) { return a == Axis::H ? Axis::V : Axis::H; }

size_t IndexOf(Node* p, Node* c) {
    for (size_t i = 0; i < p->children.size(); i++)
        if (p->children[i] == c) return i;
    return (size_t)-1;
}

void NormalizeSizes(Node* p) {
    if (p->children.empty()) return;
    double t = 0;
    for (Node* c : p->children) t += std::max(c->size, 0.0);
    for (Node* c : p->children)
        c->size = t > 0 ? std::max(c->size, 0.0) / t
                        : 1.0 / (double)p->children.size();
}

void InsertChild(Node* p, Node* n, size_t idx) {
    size_t cnt = p->children.size();
    if (idx > cnt) idx = cnt;
    if (cnt == 0) {
        n->size = 1.0;
    } else {
        double share = 1.0 / (double)(cnt + 1);
        for (Node* c : p->children) c->size *= (1.0 - share);
        n->size = share;
    }
    p->children.insert(p->children.begin() + idx, n);
    n->parent = p;
}

void RemoveChild(Node* n) {
    Node* p = n->parent;
    if (!p) return;
    size_t i = IndexOf(p, n);
    if (i != (size_t)-1) p->children.erase(p->children.begin() + i);
    n->parent = nullptr;
    n->size = 1.0;
    NormalizeSizes(p);
}

// Removes empty split / replaces single-child split by its child (non-root).
void CollapseUp(Node* p) {
    while (p && p->parent) {
        Node* gp = p->parent;
        if (p->children.empty()) {
            RemoveChild(p);
            delete p;
            p = gp;
            continue;
        }
        if (p->children.size() == 1) {
            Node* c = p->children[0];
            size_t i = IndexOf(gp, p);
            c->size = p->size;
            c->parent = gp;
            gp->children[i] = c;
            p->children.clear();
            delete p;
        }
        break;
    }
}

void Normalize(Node* p) {
    for (size_t i = 0; i < p->children.size();) {
        Node* c = p->children[i];
        if (c->isSplit) {
            Normalize(c);
            if (c->children.empty()) {
                p->children.erase(p->children.begin() + i);
                delete c;
                NormalizeSizes(p);
                continue;
            }
            if (c->children.size() == 1 && c->children[0]->isSplit) {
                Node* g = c->children[0];
                g->size = c->size;
                g->parent = p;
                p->children[i] = g;
                c->children.clear();
                delete c;
                continue;
            }
            if (c->axis == p->axis) {
                std::vector<Node*> kids = c->children;
                double s = c->size;
                p->children.erase(p->children.begin() + i);
                for (Node* k : kids) {
                    k->size *= s;
                    k->parent = p;
                }
                p->children.insert(p->children.begin() + i, kids.begin(),
                                   kids.end());
                c->children.clear();
                delete c;
                continue;
            }
        }
        i++;
    }
    if (!p->parent && p->children.size() == 1 && p->children[0]->isSplit) {
        Node* c = p->children[0];
        p->axis = c->axis;
        p->children = c->children;
        for (Node* k : p->children) k->parent = p;
        c->children.clear();
        delete c;
        Normalize(p);
        return;
    }
    NormalizeSizes(p);
}

void DeleteSplits(Node* n) {
    for (Node* c : n->children)
        if (c->isSplit) {
            DeleteSplits(c);
            delete c;
        }
    n->children.clear();
}

void SwapNodes(Node* a, Node* b) {
    Node* pa = a->parent;
    Node* pb = b->parent;
    if (!pa || !pb) return;
    size_t ia = IndexOf(pa, a), ib = IndexOf(pb, b);
    pa->children[ia] = b;
    pb->children[ib] = a;
    std::swap(a->parent, b->parent);
    std::swap(a->size, b->size);
}

// ============================================================================
// Lookup helpers
// ============================================================================

Node* FindNode(HWND h) {
    if (!h) return nullptr;
    for (Node* n : g_wins)
        if (n->hwnd == h) return n;
    return nullptr;
}

bool NodeAlive(Node* n) {
    return std::find(g_wins.begin(), g_wins.end(), n) != g_wins.end();
}

bool IsDisplayed(Workspace* ws) {
    return ws && ws->mon && ws->mon->active == ws;
}

bool HasWindows(Workspace* ws) {
    for (Node* n : g_wins)
        if (n->ws == ws) return true;
    return false;
}

Workspace* FindWs(const std::wstring& name) {
    std::wstring l = Lower(Trim(name));
    for (auto& w : g_wss)
        if (Lower(w->name) == l) return w.get();
    return nullptr;
}

void TouchFocus(Node* n) {
    auto& f = n->ws->focus;
    f.erase(std::remove(f.begin(), f.end(), n), f.end());
    f.insert(f.begin(), n);
}

void RemoveFocus(Node* n) {
    if (!n->ws) return;
    auto& f = n->ws->focus;
    f.erase(std::remove(f.begin(), f.end(), n), f.end());
}

int MonIndex(Monitor* m) {
    for (size_t i = 0; i < g_mons.size(); i++)
        if (g_mons[i].get() == m) return (int)i;
    return -1;
}

Axis AxisFor(Monitor* m) {
    return (!m || m->landscape) ? Axis::H : Axis::V;
}

Workspace* NewWorkspace(const std::wstring& name, int bind,
                        Layout layout = Layout::Tree) {
    auto w = std::make_unique<Workspace>();
    w->name = name;
    w->bind = bind;
    w->layout = layout;
    w->cfgLayout = layout;
    w->root = NewSplit(layout == Layout::Rows ? Axis::V : Axis::H);
    Workspace* r = w.get();
    g_wss.push_back(std::move(w));
    return r;
}

Workspace* FreeWorkspaceFor(Monitor* m, Workspace* exclude) {
    int idx = MonIndex(m);
    for (auto& w : g_wss)
        if (w.get() != exclude && !w->mon && w->bind == idx) return w.get();
    for (auto& w : g_wss)
        if (w.get() != exclude && !w->mon && w->bind < 0) return w.get();
    for (int k = 1;; k++) {
        std::wstring nm = std::to_wstring(k);
        if (!FindWs(nm)) return NewWorkspace(nm, -1);
    }
}

Monitor* MonFromHmon(HMONITOR hm) {
    for (auto& m : g_mons)
        if (m->h == hm) return m.get();
    return g_mons.empty() ? nullptr : g_mons[0].get();
}

Monitor* MonFromHwnd(HWND h) {
    return MonFromHmon(MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST));
}

Monitor* MonFromPt(POINT pt) {
    return MonFromHmon(MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST));
}

Monitor* MonitorInDir(Monitor* from, Dir d) {
    if (!from) return nullptr;
    RECT a = from->rc;
    long acx = (a.left + a.right) / 2, acy = (a.top + a.bottom) / 2;
    Monitor* best = nullptr;
    long bestD = LONG_MAX;
    for (auto& mp : g_mons) {
        Monitor* m = mp.get();
        if (m == from) continue;
        RECT b = m->rc;
        long bcx = (b.left + b.right) / 2, bcy = (b.top + b.bottom) / 2;
        bool ok = false;
        long dist = 0;
        switch (d) {
            case Dir::Left:
                ok = b.right <= a.left + 10;
                dist = (a.left - b.right) + labs(bcy - acy);
                break;
            case Dir::Right:
                ok = b.left >= a.right - 10;
                dist = (b.left - a.right) + labs(bcy - acy);
                break;
            case Dir::Up:
                ok = b.bottom <= a.top + 10;
                dist = (a.top - b.bottom) + labs(bcx - acx);
                break;
            case Dir::Down:
                ok = b.top >= a.bottom - 10;
                dist = (b.top - a.bottom) + labs(bcx - acx);
                break;
            default:
                break;
        }
        if (ok && dist < bestD) {
            bestD = dist;
            best = m;
        }
    }
    return best;
}

Dir ParseDir(const std::wstring& s) {
    std::wstring l = Lower(s);
    if (l == L"left") return Dir::Left;
    if (l == L"right") return Dir::Right;
    if (l == L"up") return Dir::Up;
    if (l == L"down") return Dir::Down;
    return Dir::None;
}

bool IsShellWnd(HWND h) {
    wchar_t c[64] = {};
    GetClassNameW(h, c, 64);
    return !wcscmp(c, L"Progman") || !wcscmp(c, L"WorkerW") ||
           !wcscmp(c, L"Shell_TrayWnd") ||
           !wcscmp(c, L"Shell_SecondaryTrayWnd");
}

Workspace* FocusedWs() {
    if (Node* n = FindNode(GetForegroundWindow()))
        if (IsDisplayed(n->ws)) return n->ws;
    if (g_lastWs && IsDisplayed(g_lastWs)) return g_lastWs;
    POINT pt;
    GetCursorPos(&pt);
    Monitor* m = MonFromPt(pt);
    return m ? m->active : nullptr;
}

Node* FocusedNode() {
    Node* n = FindNode(GetForegroundWindow());
    if (n && IsDisplayed(n->ws) && !n->hiddenByWm) return n;
    return nullptr;
}

// ============================================================================
// Window geometry / visibility
// ============================================================================

RECT VisibleRect(HWND h) {
    RECT r{};
    if (FAILED(DwmGetWindowAttribute(h, DWMWA_EXTENDED_FRAME_BOUNDS, &r,
                                     sizeof(r))))
        GetWindowRect(h, &r);
    return r;
}

// Fullscreen owned by an app must never enter our fullscreen/tile machinery.
struct PendingWindow {
    HWND hwnd;
    DWORD pid;
    POINT pointer;
    ULONGLONG due;
    bool fullscreen;
};
std::vector<PendingWindow> pendingWindows;
constexpr UINT_PTR TIMER_ADMISSION=10;

bool NativeFullscreen(HWND h) {
    if (!h || !IsWindowVisible(h) || IsIconic(h) || h==g_hwnd) return false;
    LONG style=GetWindowLongW(h,GWL_STYLE);
    LONG ex=GetWindowLongW(h,GWL_EXSTYLE);
    if ((style&WS_CHILD) || (ex&(WS_EX_TOOLWINDOW|WS_EX_NOACTIVATE)) ||
        IsShellWnd(h)) return false;
    Node* n=FindNode(h);
    if (n && (n->hiddenByWm || (n->state==State::Fullscreen && !n->maximized)))
        return false;
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(MonitorFromWindow(h,MONITOR_DEFAULTTONULL),&mi)) return false;
    RECT frame{},client{};
    if (!GetWindowRect(h,&frame) || !GetClientRect(h,&client)) return false;
    MapWindowPoints(h,nullptr,(POINT*)&client,2);
    auto fills=[&](RECT r) {
        return r.left<=mi.rcMonitor.left+1 && r.top<=mi.rcMonitor.top+1 &&
               r.right>=mi.rcMonitor.right-1 && r.bottom>=mi.rcMonitor.bottom-1;
    };
    if (!fills(frame)) return false;
    bool framed=(style&WS_CAPTION)==WS_CAPTION;
    if (IsZoomed(h) && framed && !fills(client)) return false;
    // With zero gaps and a hidden taskbar, our own tile can fill the monitor.
    if (n && n->state==State::Tiling && fills(n->rect) && framed &&
        (style&WS_THICKFRAME) && !IsZoomed(h)) return false;
    return fills(client) || !framed;
}

void ForgetPending(HWND h) {
    if (pendingWindows.empty()) return;
    pendingWindows.erase(std::remove_if(pendingWindows.begin(),pendingWindows.end(),
        [h](const PendingWindow& p){return p.hwnd==h;}),pendingWindows.end());
    if (g_hwnd && pendingWindows.empty()) KillTimer(g_hwnd,TIMER_ADMISSION);
}

void QueueWindow(HWND h,bool fullscreen) {
    DWORD pid=0;
    GetWindowThreadProcessId(h,&pid);
    for (auto& p:pendingWindows) if (p.hwnd==h && p.pid==pid) {
        if (fullscreen) {p.fullscreen=true; p.due=0;}
        return;
    }
    POINT pt{};
    GetCursorPos(&pt);
    pendingWindows.push_back({h,pid,pt,fullscreen?0:GetTickCount64()+150,fullscreen});
    if (g_hwnd && pendingWindows.size()==1)
        SetTimer(g_hwnd,TIMER_ADMISSION,50,nullptr);
}

bool LeaveFullscreenAlone(HWND h) {
    if (!NativeFullscreen(h)) return false;
    QueueWindow(h,true);
    if (FindNode(h)) {
        if (g_msHwnd==h) g_msHwnd=nullptr;
        Unmanage(h);
    }
    return true;
}

RECT WindowFrame(HWND h, const RECT& r) {
    RECT m{}, wr{}, fr{};
    GetWindowRect(h, &wr);
    if (SUCCEEDED(DwmGetWindowAttribute(h, DWMWA_EXTENDED_FRAME_BOUNDS, &fr,
                                        sizeof(fr)))) {
        m.left = fr.left - wr.left;
        m.top = fr.top - wr.top;
        m.right = wr.right - fr.right;
        m.bottom = wr.bottom - fr.bottom;
        if (m.left < 0 || m.left > 40 || m.top < 0 || m.top > 40 ||
            m.right < 0 || m.right > 40 || m.bottom < 0 || m.bottom > 40)
            m = RECT{};
    }
    int x = r.left - m.left, y = r.top - m.top;
    int w = RW(r) + m.left + m.right, hh = RH(r) + m.top + m.bottom;
    return {x,y,x+w,y+hh};
}

double FrameNow();
void PlaceNow(HWND h, const RECT& r,bool intermediate=false) {
    if (h && (h==g_msHwnd || NativeFullscreen(h))) return;
    if (S.floatAll && (IsIconic(h) || IsZoomed(h))) {
        if (auto* n=FindNode(h); n && n->state==State::Floating) return;
    }
    if (IsZoomed(h)) {
        ShowWindowAsync(h, SW_SHOWNOACTIVATE);
        // frame margins differ while maximized; redo once restored
        if (g_hwnd) SetTimer(g_hwnd, TIMER_RELAYOUT, 150, nullptr);
    }
    // Re-showing a correctly positioned window needs no new resize request.
    RECT current=VisibleRect(h);
    Node* node=FindNode(h);
    RECT raw{};
    bool waiting=node && node->pendingUntil && GetWindowRect(h,&raw) &&
        EqualRect(&raw,&node->pendingBase);
    // Skip stale samples while the other UI thread is still applying the last one.
    // Always deliver the final target, even if an older request is still pending.
    if(intermediate && waiting && FrameNow()<node->pendingUntil) return;
    if(node) node->pendingUntil=0;
    if (!waiting && IsWindowVisible(h) && !IsZoomed(h) && EqualRect(&current,&r)) return;
    if (intermediate && node && GetWindowRect(h,&node->pendingBase))
        node->pendingUntil=FrameNow()+80;
    RECT frame=WindowFrame(h,r);
    int x=frame.left, y=frame.top, w=RW(frame), hh=RH(frame);
    UINT f = SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER |
             SWP_ASYNCWINDOWPOS;
    if (auto* n=FindNode(h); n && n->fixedSize && n->state==State::Floating)
        f |= SWP_NOSIZE;
    HMONITOR before = MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST);
    if (!SetWindowPos(h, nullptr, x, y, w, hh, f)) {
        if (GetLastError()==ERROR_ACCESS_DENIED && g_hwnd)
            PostMessageW(g_hwnd,WM_APP+84,(WPARAM)h,0);
        return;
    }
    HMONITOR target = MonitorFromRect(&r, MONITOR_DEFAULTTONEAREST);
    if (before != target)  // second pass after per-monitor DPI change
        SetWindowPos(h, nullptr, x, y, w, hh, f);
}

constexpr UINT_PTR TIMER_EXITFX=12;
double FrameNow() {
    static const double scale=[](){LARGE_INTEGER f; QueryPerformanceFrequency(&f); return 1000.0/f.QuadPart;}();
    LARGE_INTEGER t; QueryPerformanceCounter(&t); return t.QuadPart*scale;
}
double Period(Monitor* m) {
    double hz=m?m->hz:60;
    return 1000.0/(S.frameHz?std::min(hz,double(S.frameHz)):hz);
}
double NextFrame(double due,double now,double period) {
    return due+(1+std::floor(std::max(0.,now-due)/period))*period;
}
bool movingFrames=false;
int motionMs=0;
const Curve* motionCurve=nullptr;
int motionDepth=0;
struct MotionScope {
    int previous=motionMs;
    const Curve* previousCurve=motionCurve;
    MotionScope(int duration=0,const Curve* c=nullptr){++motionDepth;motionMs=duration;motionCurve=c;}
    ~MotionScope(){--motionDepth;motionMs=previous;motionCurve=previousCurve;}

};
bool CanAnimate(Node* n) {
    return n && !S.noMotion && !g_paused && g_hwnd && !n->hiddenByWm &&
        IsDisplayed(n->ws) && !n->fixedSize && !n->utilityDrag && !n->centerOnOpen &&
        n->hwnd!=g_msHwnd && IsWindowVisible(n->hwnd) && !IsIconic(n->hwnd) &&
        !IsZoomed(n->hwnd) && !NativeFullscreen(n->hwnd);
}
void MoveWin(HWND h,const RECT& r) {
    Node* n=FindNode(h);
    if (n && n->animStart && EqualRect(&r,&n->animTo) && CanAnimate(n)) return;
    bool interrupted=n && n->animStart;
    if (n) n->animStart=0;
    if (motionDepth && !(n && n->entering && S.noGrowth) && CanAnimate(n)) {
        RECT from=VisibleRect(h);
        if (n->entering) {
            from=r;
            InflateRect(&from,-MulDiv(RW(r),100-S.openScale,200),-MulDiv(RH(r),100-S.openScale,200));
        }
        if (!IsRectEmpty(&from) && !EqualRect(&from,&r) &&
            MonitorFromRect(&from,MONITOR_DEFAULTTONEAREST)==MonitorFromRect(&r,MONITOR_DEFAULTTONEAREST)) {

            n->animFrom=from;
            n->animTo=r;
            n->animStart=FrameNow();
            n->animDuration=n->entering?S.openMs:(motionMs?motionMs:S.layoutMs);
            n->animCurve=n->entering?S.openCurve:(motionCurve?*motionCurve:S.layoutCurve);
            if(interrupted) n->animDuration=std::min(n->animDuration,90.);
            n->animNext=n->animStart+std::min(Period(n->ws->mon),n->animDuration);
            movingFrames=true;
            if (n->entering) PlaceNow(h,from,true);
            return;
        }
    }
    PlaceNow(h,r);
}
void TickMotion(bool finish=false) {
    bool busy=false;
    auto now=FrameNow();
    for (Node* n:g_wins) if (n->animStart) {
        if (!finish && now<n->animNext) { busy=true; continue; }
        double x=std::max(0.,(now-n->animStart)/n->animDuration);
        if (!CanAnimate(n)) { n->animStart=0; continue; }
        if (finish || x>=1) {
            n->animStart=0;
            PlaceNow(n->hwnd,n->animTo);
            continue;
        }
        busy=true;
        n->animNext=std::min(n->animStart+n->animDuration,NextFrame(n->animNext,now,Period(n->ws->mon)));
        double k=n->animCurve.sample(x);





        auto mix=[k](LONG a,LONG b){return LONG(std::lround(a+(b-a)*k));};
        RECT a=n->animFrom,b=n->animTo;
        PlaceNow(n->hwnd,{mix(a.left,b.left),mix(a.top,b.top),
                          mix(a.right,b.right),mix(a.bottom,b.bottom)},true);
    }
    movingFrames=busy;
}

// An unrelated old transition must not keep running for seconds after input.
void LimitRunningMotion() {
    if(!movingFrames) return;
    const double now=FrameNow();
    for(auto* n:g_wins) if(n->animStart && n->animStart+n->animDuration>now+90) {
        if(!CanAnimate(n)) {n->animStart=0;continue;}
        n->animFrom=VisibleRect(n->hwnd);
        n->animStart=now;
        n->animDuration=90;
        n->animCurve=ParseCurve(L"easeOut");
        n->animNext=now;
    }
}

void RaiseWin(HWND h) {
    SetWindowPos(h, HWND_TOP, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                     SWP_ASYNCWINDOWPOS);
}

// Workspace switches hide and show windows. Without this DWM plays each window's own hide/show animation (it looks
// like minimizing) on top of the slide. The window's transitions come back a moment after it is shown again.
constexpr UINT_PTR TIMER_TRANSITIONS = 22;
std::vector<std::pair<HWND, ULONGLONG>> transitionsOff;
void SetTransitions(HWND h, bool on) {
    BOOL off = on ? FALSE : TRUE;
    DwmSetWindowAttribute(h, DWMWA_TRANSITIONS_FORCEDISABLED, &off, sizeof(off));
}
void RestoreTransitions(bool all = false) {
    ULONGLONG now = GetTickCount64();
    for (auto it = transitionsOff.begin(); it != transitionsOff.end();) {
        Node* n = FindNode(it->first);
        if (!IsWindow(it->first)) it = transitionsOff.erase(it);
        else if (all || (it->second && now >= it->second && !(n && n->hiddenByWm))) {
            SetTransitions(it->first, true);
            it = transitionsOff.erase(it);
        } else ++it;
    }
    if (g_hwnd && transitionsOff.empty()) KillTimer(g_hwnd, TIMER_TRANSITIONS);
}
void TransitionsOff(HWND h, ULONGLONG backAt) {
    auto it = std::find_if(transitionsOff.begin(), transitionsOff.end(), [h](auto& p) { return p.first == h; });
    if (it == transitionsOff.end()) {
        SetTransitions(h, false);
        transitionsOff.push_back({h, backAt});
    } else it->second = backAt;
    if (backAt && g_hwnd) SetTimer(g_hwnd, TIMER_TRANSITIONS, 250, nullptr);
}

// Properties survive the tool process but disappear with the HWND. Never hide
// a window if it could not be marked for recovery (e.g. higher integrity).
constexpr wchar_t kHidden[] = L"PebbleShell.Hidden.v1";
bool ParkWindow(HWND h, bool minimized) {
    if (!SetPropW(h, kHidden, (HANDLE)(UINT_PTR)(minimized ? 2 : 1))) return false;
    if (ShowWindowAsync(h, SW_HIDE)) return true;
    RemovePropW(h, kHidden);
    return false;
}
void ReturnWindow(HWND h, bool minimized) {
    if (ShowWindowAsync(h, minimized ? SW_SHOWMINNOACTIVE : SW_SHOWNA))
        RemovePropW(h, kHidden);
}
BOOL CALLBACK RecoverWindow(HWND h, LPARAM) {
    auto state = (UINT_PTR)GetPropW(h, kHidden);
    if (state == 1 || state == 2) {
        if (!IsWindowVisible(h)) {
            ReturnWindow(h, state == 2);
            SetTransitions(h, true);
        }
        else RemovePropW(h, kHidden);
    }
    return TRUE;
}

void HideNode(Node* n) {
    if (n->hiddenByWm) return;
    // A floating window comes back where it was left, also when it was moved by its own title bar.
    if (n->state == State::Floating && IsWindowVisible(n->hwnd) && !IsIconic(n->hwnd) && !IsZoomed(n->hwnd)) {
        n->floatRect = VisibleRect(n->hwnd);
        n->hasFloatRect = true;
    }
    n->hiddenByWm = true;
    n->visTick = GetTickCount();
    TransitionsOff(n->hwnd, 0);
    if (!ParkWindow(n->hwnd, n->state == State::Minimized)) {
        n->hiddenByWm = false;
        TransitionsOff(n->hwnd, GetTickCount64() + 100);
    }
}

void ShowNode(Node* n) {
    if (!n->hiddenByWm) return;
    n->hiddenByWm = false;
    n->visTick = GetTickCount();
    TransitionsOff(n->hwnd, GetTickCount64() + 600);
    ReturnWindow(n->hwnd, n->state == State::Minimized);
}

void CenterFloat(Node* n, Monitor* m, bool center) {
    if (!m) return;
    RECT v = n->hasFloatRect ? n->floatRect : VisibleRect(n->hwnd);
    RECT wa = m->work;
    int w = RW(v), h = RH(v);
    if (!n->centerOnOpen && !n->fixedSize) {
        if (w < 100 || w > RW(wa)*95/100) w=RW(wa)*2/3;
        if (h < 80 || h > RH(wa)*95/100) h=RH(wa)*2/3;
    }
    int x = v.left, y = v.top;
    POINT c{x + w / 2, y + h / 2};
    if (center || !PtInRect(&wa, c)) {
        RECT bounds=n->centerOnOpen ? m->rc : wa;
        x = bounds.left + (RW(bounds) - w) / 2;
        y = bounds.top + (RH(bounds) - h) / 2;
        // Keep the title bar accessible when a fixed window exceeds the work area.
        if (n->centerOnOpen) {
            if (w <= RW(wa)) x=std::clamp(x,int(wa.left),int(wa.right)-w);
            y=std::clamp(y,int(wa.top),std::max(int(wa.top),int(wa.bottom)-h));
        }
    }
    n->floatRect = RECT{x, y, x + w, y + h};
    n->hasFloatRect = true;
}

// Some dialogs set their final size only after the first paint. Recheck
// once, without tracking them continuously or undoing a user drag.
void FinishOpeningDialogs() {
    const auto now=GetTickCount64();
    for (Node* n:g_wins) {
        if (!n->checkCenterAt || now<n->checkCenterAt) continue;
        n->checkCenterAt=0;
        if (g_paused || n->state!=State::Floating || !IsDisplayed(n->ws) ||
            n->hiddenByWm || n->hwnd==g_msHwnd || IsIconic(n->hwnd) ||
            IsZoomed(n->hwnd) || !IsWindowVisible(n->hwnd) ||
            NativeFullscreen(n->hwnd)) continue;
        RECT actual=VisibleRect(n->hwnd);
        if (RW(actual)<=1 || RH(actual)<=1) continue;
        n->floatRect=actual;
        CenterFloat(n,n->ws->mon,true);
        if (!EqualRect(&actual,&n->floatRect)) MoveWin(n->hwnd,n->floatRect);
    }
}

void TranslateFloat(Node* n, Monitor* from, Monitor* to) {
    if (!n->hasFloatRect || !from || !to || from == to) return;
    RECT fw = from->work, tw = to->work;
    int w = n->fixedSize ? RW(n->floatRect) : std::min(RW(n->floatRect), RW(tw));
    int h = n->fixedSize ? RH(n->floatRect) : std::min(RH(n->floatRect), RH(tw));
    int x = tw.left + (n->floatRect.left - fw.left);
    int y = tw.top + (n->floatRect.top - fw.top);
    x = std::max((int)tw.left, std::min(x, (int)tw.right - w));
    y = std::max((int)tw.top, std::min(y, (int)tw.bottom - h));
    n->floatRect = RECT{x, y, x + w, y + h};
}

// ============================================================================
// Layout
// ============================================================================

int RequiredSpan(Node* n,bool horizontal,int gap) {
    if(!n->isSplit) return horizontal?n->minW:n->minH;
    int span=0;
    for(auto* c:n->children) {
        int v=RequiredSpan(c,horizontal,gap);
        if((n->axis==Axis::H)==horizontal) span+=v+(span?gap:0);
        else span=std::max(span,v);
    }
    return span;
}
void LayoutNode(Node* n, RECT r, int gap) {
    n->rect = r;
    if (!n->isSplit) {
        if (n->state == State::Tiling && !n->hiddenByWm) MoveWin(n->hwnd, r);
        return;
    }
    size_t cnt = n->children.size();
    if (!cnt) return;
    bool h = n->axis == Axis::H;
    int start = h ? r.left : r.top;
    int end = h ? r.right : r.bottom;
    int avail = (end - start) - gap * (int)(cnt - 1);
    int pos = start;
    int reserve=0;
    for(Node* child:n->children) reserve+=RequiredSpan(child,h,gap);
    bool fits=reserve<=avail;
    for (size_t i = 0; i < cnt; i++) {
        Node* c = n->children[i];
        int ext = (i == cnt - 1) ? end - pos
                                 : (int)std::lround(avail * c->size);
        if(fits) {
            int least=RequiredSpan(c,h,gap);
            reserve-=least;
            ext=std::clamp(ext,least,end-pos-gap*int(cnt-i-1)-reserve);
        }
        if (ext < 1) ext = 1;
        RECT cr = h ? RECT{pos, r.top, pos + ext, r.bottom}
                    : RECT{r.left, pos, r.right, pos + ext};
        LayoutNode(c, cr, gap);
        pos += ext + gap;
    }
}

void PlaceLeaf(Node* n, RECT r) {
    auto* ws = n->ws;
    RECT area = ws->root->rect;
    int gap = MulDiv(S.innerGap, ws->mon->dpi, 96);
    auto adjust = [&](LONG& edge, int start, int extent, int axis, bool end) {
        if (extent <= 0 || edge == start || edge == start + extent) return;
        int at = edge - start + (end ? gap : 0);
        for (auto& cut : ws->cuts[axis])
            if (abs(MulDiv(cut.at, extent, 10000) - at) <= 1) {
                edge += (LONG)std::lround(cut.offset * extent);
                break;
            }
    };
    adjust(r.left, area.left, RW(area), 0, false);
    adjust(r.right, area.left, RW(area), 0, true);
    adjust(r.top, area.top, RH(area), 1, false);
    adjust(r.bottom, area.top, RH(area), 1, true);
    n->rect = r;
    // LayoutAuto produces geometry first. Apply it after minimum-size constraints.
}

// i-th of count equal slices of [start, end) with gaps
void Slice(int start, int end, int count, int gap, int i, int& s, int& e) {
    int avail = (end - start) - gap * (count - 1);
    int each = count > 0 ? avail / count : avail;
    s = start + i * (each + gap);
    e = (i == count - 1) ? end : s + each;
}

void LayoutAuto(Workspace* ws, RECT r, int g) {
    Node* root = ws->root;
    root->rect = r;
    auto& L = root->children;
    int n = (int)L.size();
    if (ws->lastCount != L.size()) {
        ws->lastCount = L.size();
        for (auto& cuts : ws->cuts) cuts.clear();
    }
    if (!n) return;
    switch (ws->layout) {
        case Layout::Grid: {
            int a = (int)std::ceil(std::sqrt((double)n));
            int b = (n + a - 1) / a;
            int cols = RW(r) >= RH(r) ? a : b;
            int rows = (n + cols - 1) / cols;
            for (int row = 0, idx = 0; row < rows; row++) {
                int inRow = std::min(cols, n - idx);
                int ys, ye;
                Slice(r.top, r.bottom, rows, g, row, ys, ye);
                for (int c = 0; c < inRow; c++, idx++) {
                    int xs, xe;
                    Slice(r.left, r.right, inRow, g, c, xs, xe);
                    PlaceLeaf(L[idx], RECT{xs, ys, xe, ye});
                }
            }
            break;
        }
        case Layout::Master: {
            if (n == 1) {
                PlaceLeaf(L[0], r);
                break;
            }
            bool horiz = RW(r) >= RH(r);
            double ratio = std::clamp(ws->masterRatio, 0.1, 0.9);
            if (horiz) {
                int mw = (int)((RW(r) - g) * ratio);
                PlaceLeaf(L[0], RECT{r.left, r.top, r.left + mw, r.bottom});
                for (int i = 1; i < n; i++) {
                    int ys, ye;
                    Slice(r.top, r.bottom, n - 1, g, i - 1, ys, ye);
                    PlaceLeaf(L[i], RECT{r.left + mw + g, ys, r.right, ye});
                }
            } else {
                int mh = (int)((RH(r) - g) * ratio);
                PlaceLeaf(L[0], RECT{r.left, r.top, r.right, r.top + mh});
                for (int i = 1; i < n; i++) {
                    int xs, xe;
                    Slice(r.left, r.right, n - 1, g, i - 1, xs, xe);
                    PlaceLeaf(L[i], RECT{xs, r.top + mh + g, xe, r.bottom});
                }
            }
            break;
        }
        case Layout::Monocle:
            for (Node* c : L) PlaceLeaf(c, r);
            break;
        case Layout::Spiral: {
            RECT cur = r;
            for (int i = 0; i < n; i++) {
                if (i == n - 1) {
                    PlaceLeaf(L[i], cur);
                    break;
                }
                if (RW(cur) >= RH(cur)) {
                    int w = (RW(cur) - g) / 2;
                    PlaceLeaf(L[i], RECT{cur.left, cur.top, cur.left + w,
                                         cur.bottom});
                    cur.left += w + g;
                } else {
                    int h = (RH(cur) - g) / 2;
                    PlaceLeaf(L[i], RECT{cur.left, cur.top, cur.right,
                                         cur.top + h});
                    cur.top += h + g;
                }
            }
            break;
        }
        default:
            break;
    }
}

bool IsAutoLayout(Workspace* ws) {
    return ws->layout == Layout::Grid || ws->layout == Layout::Master ||
           ws->layout == Layout::Monocle || ws->layout == Layout::Spiral;
}

void CollectLeaves(Node* n, std::vector<Node*>& out) {
    for (Node* c : n->children) {
        if (c->isSplit) CollectLeaves(c, out);
        else out.push_back(c);
    }
}

void FlattenRoot(Workspace* ws) {
    std::vector<Node*> leaves;
    CollectLeaves(ws->root, leaves);
    bool flat = true;
    for (Node* c : ws->root->children)
        if (c->isSplit) flat = false;
    if (flat) return;
    DeleteSplits(ws->root);
    for (Node* l : leaves) {
        l->parent = ws->root;
        l->size = 1.0 / (double)leaves.size();
    }
    ws->root->children = leaves;
}

void ApplyLayout(Workspace* ws, Layout lay) {
    for (auto& cuts : ws->cuts) cuts.clear();
    ws->layout = lay;
    if (lay != Layout::Tree) {
        FlattenRoot(ws);
        for (Node* c : ws->root->children) c->size = 1.0;
        NormalizeSizes(ws->root);
    }
    if (lay == Layout::Columns) ws->root->axis = Axis::H;
    if (lay == Layout::Rows) ws->root->axis = Axis::V;
    if (lay == Layout::Tree && ws->root->children.empty())
        ws->root->axis = AxisFor(ws->mon);
    MotionScope motion;
    LayoutWs(ws);
}

// Hide only the affected monitor's taskbar. Never modify the saved appbar state.
std::vector<HMONITOR> fullscreenTrays;
void SyncShellTrays();
void SyncTaskbar(bool shutdown = false) {
    std::vector<HMONITOR> next;
    if (!shutdown && !g_paused && !S.padded) {
        for (Node* n : g_wins) {
            if (n->state == State::Fullscreen && !n->maximized && !n->hiddenByWm &&
                IsDisplayed(n->ws) && n->ws->mon) next.push_back(n->ws->mon->h);
        }
    }
    if (next != fullscreenTrays) {
        fullscreenTrays.swap(next);
        SyncShellTrays();
    }
}

void DetachTiling(Node* n);
// Propagate minimum lengths through adjacent preset tiles, independently on each axis.
void FitPreset(Workspace* ws,RECT area,int gap,bool horizontal) {
    auto list=ws->root->children;
    if(list.empty() || list.size()>128 || ws->layout==Layout::Monocle)return;
    auto start=[=](RECT& r)->LONG&{return horizontal?r.left:r.top;};
    auto end=[=](RECT& r)->LONG&{return horizontal?r.right:r.bottom;};
    auto minimum=[=](Node* n){return horizontal?n->minW:n->minH;};
    std::sort(list.begin(),list.end(),[&](Node* a,Node* b){return start(a->rect)<start(b->rect);});
    auto touches=[=](RECT a,RECT b){return horizontal? a.top<b.bottom && b.top<a.bottom:a.left<b.right && b.left<a.right;};
    std::vector<int> limit(list.size(),end(area));
    for(int i=int(list.size())-1;i>=0;--i){
        for(int j=i+1;j<int(list.size());j++)if(touches(list[i]->rect,list[j]->rect))
            limit[i]=std::min(limit[i],limit[j]-minimum(list[j])-gap);
        if(limit[i]-minimum(list[i])<start(area))return;
    }
    for(size_t i=0;i<list.size();++i){
        RECT& r=list[i]->rect;
        int low=start(area);
        for(size_t j=0;j<i;j++)if(touches(list[j]->rect,r))
            low=std::max(low,int(end(list[j]->rect))+gap);
        start(r)=std::clamp(int(start(r)),low,limit[i]-minimum(list[i]));
        end(r)=std::clamp(int(end(r)),int(start(r))+minimum(list[i]),limit[i]);
    }
}
void LayoutWs(Workspace* ws) {
    SyncTaskbar();
    RequestRefresh(WindowsChanged);
    if (!IsDisplayed(ws)) return;
    // A floating or minimized leaf must never consume a layout slot.
    for (auto* n:g_wins)
        if (n->ws==ws && n->parent && n->state!=State::Tiling)
            DetachTiling(n);
    Monitor* m = ws->mon;
    int og = MulDiv(S.outerGap, m->dpi, 96);
    int ig = MulDiv(S.innerGap, m->dpi, 96);
    RECT r = m->work;
    og = std::min(og, std::max(0, (std::min(RW(r), RH(r)) - 1) / 2));
    r.left += og;
    r.top += og;
    r.right -= og;
    r.bottom -= og;
    RECT padded = r;

    if (IsAutoLayout(ws)) {
        LayoutAuto(ws,r,ig);
        FitPreset(ws,r,ig,true);FitPreset(ws,r,ig,false);
        for(auto* n:ws->root->children)if(!n->hiddenByWm && n->state==State::Tiling)
            MoveWin(n->hwnd,n->rect);
    }
    else LayoutNode(ws->root, r, ig);
    for (Node* n : g_wins)
        if (n->ws == ws && n->state == State::Fullscreen && !n->maximized &&
            !n->hiddenByWm) {
            n->rect = S.padded ? padded : m->rc;
            MoveWin(n->hwnd, n->rect);
        }
}

void LayoutAll() {
    for (auto& m : g_mons)
        if (m->active) LayoutWs(m->active);
}

void RedrawAll() {
    LayoutAll();
    for (Node* n : g_wins)
        if (n->state == State::Floating && IsDisplayed(n->ws) && n->hasFloatRect &&
            !(S.floatAll && (IsZoomed(n->hwnd) || IsIconic(n->hwnd))))
            MoveWin(n->hwnd, n->floatRect);
    UpdateBorders();
}

// ============================================================================
// Borders / focus
// ============================================================================

void SetBorder(Node* n, COLORREF c) {
    if (n->border == c) return;
    n->border = c;
    DwmSetWindowAttribute(n->hwnd, kBorderAttr, &c, sizeof(c));
}

void UpdateBorders() {
    RequestRefresh(WindowsChanged);
    HWND fg = GetForegroundWindow();
    for (Node* n : g_wins) {
        COLORREF c = kColorDefault;
        if (S.borders && !g_paused) {
            if (n->hwnd == fg) c = S.activeColor;
            else if (S.inactiveBorders) c = S.inactiveColor;
        }
        SetBorder(n, c);
    }
}

void ForceForeground(HWND h) {
    if (!h || GetForegroundWindow() == h) return;
    SendMaskKey();  // gives this process the "last input" right
    SetForegroundWindow(h);
}

void FocusNode(Node* n) {
    if (!n) return;
    if (!IsDisplayed(n->ws)) {
        Workspace* cur = FocusedWs();
        Monitor* t = n->ws->mon ? n->ws->mon
                                : (cur ? cur->mon
                                       : (g_mons.empty() ? nullptr
                                                         : g_mons[0].get()));
        ShowWsOn(n->ws, t);
        if (cur != n->ws) g_recentWs = cur;
    }
    if (n->state==State::Minimized && IsIconic(n->hwnd))
        ShowWindowAsync(n->hwnd,S.floatAll?FloatRestoreCommand(n->hwnd):SW_RESTORE);
    ForceForeground(n->hwnd);
    TouchFocus(n);
    g_lastWs = n->ws;
    if (S.cursorFollowsFocus) {
        RECT r = n->state == State::Tiling ? n->rect : VisibleRect(n->hwnd);
        SetCursorPos((r.left + r.right) / 2, (r.top + r.bottom) / 2);
    }
    UpdateBorders();
}

void FocusWsContent(Workspace* ws) {
    if (!ws) return;
    g_lastWs = ws;
    for (Node* n : ws->focus)
        if (n->state != State::Minimized) {
            FocusNode(n);
            return;
        }
    if (HWND desk = GetShellWindow()) ForceForeground(desk);
    if (S.cursorFollowsFocus && ws->mon) {
        RECT w = ws->mon->work;
        SetCursorPos((w.left + w.right) / 2, (w.top + w.bottom) / 2);
    }
    UpdateBorders();
}

void ScheduleFocusCheck(Workspace* ws) {
    g_focusCheckWs = ws;
    if (g_hwnd) SetTimer(g_hwnd, TIMER_FOCUSCHECK, 80, nullptr);
}

void FocusCheck() {
    Workspace* ws = g_focusCheckWs;
    g_focusCheckWs = nullptr;
    if (!ws || !IsDisplayed(ws) || g_paused) return;
    HWND fg = GetForegroundWindow();
    if (fg && IsWindowVisible(fg) && !IsShellWnd(fg)) return;
    FocusWsContent(ws);
}

// ============================================================================
// Workspaces
// ============================================================================

// Slide only disposable images, never move, reshape or cloak an app HWND.
constexpr UINT_PTR TIMER_DRAG=8,TIMER_NATIVE=9;
double dragDue=0,nativeDue=0;
size_t previewBytes=0;
struct Preview {
    size_t bytes{};
    HBITMAP bitmap{};
    void* pixels{};
    RECT rect{};
    std::shared_ptr<PreviewPixels> thumbnail;
    ~Preview() { if (bitmap) DeleteObject(bitmap); previewBytes-=bytes; }
};
using Microsoft::WRL::ComPtr;
struct Compositor {
    ComPtr<ID3D11Device> device;
    ComPtr<ID3D11DeviceContext> context;
    ComPtr<IDCompositionDevice> comp;

    bool Init() {
        if (comp) return true;
        ComPtr<IDXGIDevice> dxgi;
        return SUCCEEDED(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_HARDWARE,nullptr,
            D3D11_CREATE_DEVICE_BGRA_SUPPORT,nullptr,0,D3D11_SDK_VERSION,
            device.ReleaseAndGetAddressOf(),nullptr,context.ReleaseAndGetAddressOf())) &&
            SUCCEEDED(device.As(&dxgi)) &&
            SUCCEEDED(DCompositionCreateDevice(dxgi.Get(),IID_PPV_ARGS(comp.GetAddressOf())));
    }
};
[[clang::no_destroy]] Compositor gpu;

struct Slide {
    Workspace* outgoing{};
    Workspace* incoming{};
    RECT area{};
    int direction{};
    HWND host{};
    bool revealed{}, fading{};
    double revealTime{},visibleSince{},fadeTime{},due{},period{};
    ComPtr<IDCompositionTarget> target;
    ComPtr<IDCompositionVisual> root;
};
[[clang::no_destroy]] Slide slide;
// Use continuous compositor curves at native refresh, discrete samples for a custom cap.
bool SmoothCurve(IDCompositionAnimation* a,float from,float to,int ms,double period,const Curve& curve) {
    // Compositor samples short continuous segments at native refresh.
    // For an explicit lower frame cap, hold each value until the next sample.
    bool hold=S.frameHz && S.frameHz*period<=1000.01;
    double step=hold?period:double(ms)/64;
    int count=hold?int(std::ceil(ms/step)):64;
    for(int i=0;i<count;++i){
        double t=i*step, end=std::min(double(ms),t+step);
        if(t>=ms) break;
        double v=curve.sample(t/ms);
        double slope=hold?0:(curve.sample(end/ms)-v)*1000/(end-t);
        if(FAILED(a->AddCubic(t/1000.,float(from+(to-from)*v),float((to-from)*slope),0,0))) return false;
    }
    return SUCCEEDED(a->End(ms/1000.,to));
}

bool UploadPreview(Preview& p,ComPtr<IDCompositionVisual>& visual) {
    int w=RW(p.rect),h=RH(p.rect);
    ComPtr<IDCompositionSurface> surface;

    if (FAILED(gpu.comp->CreateSurface(w,h,DXGI_FORMAT_B8G8R8A8_UNORM,
            DXGI_ALPHA_MODE_IGNORE,&surface)) ||
        FAILED(gpu.comp->CreateVisual(&visual))) return false;
    ComPtr<IDXGISurface> dx;
    POINT offset{};
    if (FAILED(surface->BeginDraw(nullptr,IID_PPV_ARGS(dx.GetAddressOf()),&offset))) return false;
    ComPtr<ID3D11Texture2D> tex;
    bool ok=SUCCEEDED(dx.As(&tex));
    if (ok) {
        UINT x=offset.x,y=offset.y;
        D3D11_BOX box{x,y,0,x+UINT(w),y+UINT(h),1};
        gpu.context->UpdateSubresource(tex.Get(),0,&box,p.pixels,w*4,0);
    }
    tex.Reset();
    dx.Reset();
    if (FAILED(surface->EndDraw()) || !ok) return false;
    return SUCCEEDED(visual->SetContent(surface.Get()));
}
bool AddVisual(Preview& p,bool incoming) {
    ComPtr<IDCompositionVisual> visual;
    return UploadPreview(p,visual) &&
        SUCCEEDED(visual->SetOffsetX(float(p.rect.left-slide.area.left+
            (incoming?slide.direction*RW(slide.area):0)))) &&
        SUCCEEDED(visual->SetOffsetY(float(p.rect.top-slide.area.top))) &&
        SUCCEEDED(slide.root->AddVisual(visual.Get(),TRUE,nullptr));
}

bool ComposeSlide() {
    RECT r=slide.area;
    if (!gpu.Init()) return false;
    slide.host=CreateWindowExW(WS_EX_NOACTIVATE|WS_EX_TOOLWINDOW|WS_EX_TOPMOST|
        WS_EX_NOREDIRECTIONBITMAP|WS_EX_TRANSPARENT,L"STATIC",L"",WS_POPUP,
        r.left,r.top,RW(r),RH(r),nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
    if (!slide.host ||
        FAILED(gpu.comp->CreateTargetForHwnd(slide.host,TRUE,&slide.target)) ||
        FAILED(gpu.comp->CreateVisual(&slide.root)) ||
        FAILED(slide.target->SetRoot(slide.root.Get()))) return false;
    bool any=false;
    for (auto* ws:{slide.outgoing,slide.incoming}) {
        for (auto it=ws->focus.rbegin();it!=ws->focus.rend();++it) {
            Node* n=*it;
            if (n->state==State::Minimized || !n->preview) continue;
            if (!AddVisual(*n->preview,ws==slide.incoming)) return false;
            any=true;
        }
    }
    // One shared curve for both workspaces. DWM samples at the display cadence.
    ComPtr<IDCompositionAnimation> curve;

    float delta=float(-slide.direction*RW(r));
    if (!any || FAILED(gpu.comp->CreateAnimation(&curve)) ||
        !SmoothCurve(curve.Get(),0,delta,S.slideMs,slide.period,S.slideCurve) ||
        FAILED(slide.root->SetOffsetX(curve.Get())) ||

        FAILED(gpu.comp->Commit())) return false;
    ShowWindow(slide.host,SW_SHOWNOACTIVATE);
    return true;
}
// Read the composited screen pixels before hiding any window. This includes
// glass, blur and layered effects that are absent from the application DC.
std::shared_ptr<Preview> Snapshot(Node* n,RECT area,HDC screen) {
    HWND h=n->hwnd;
    RECT r{},visible=VisibleRect(h);
    DWORD affinity=0;
    if (!IsWindowVisible(h) || IsIconic(h) || IsHungAppWindow(h) ||
        (GetWindowDisplayAffinity(h,&affinity) && affinity!=WDA_NONE) ||
        !IntersectRect(&r,&visible,&area)) return {};
    size_t bytes=size_t(RW(r))*RH(r)*4;
    if (previewBytes+bytes>128u*1024*1024) return {};
    if (!screen) return {};
    auto p=std::make_shared<Preview>();
    p->rect=r;
    p->bytes=bytes;
    previewBytes+=bytes;
    HDC dc=CreateCompatibleDC(screen);
    BITMAPINFO info{};
    info.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth=RW(r);
    info.bmiHeader.biHeight=-RH(r);
    info.bmiHeader.biPlanes=1;
    info.bmiHeader.biBitCount=32;
    p->bitmap=CreateDIBSection(screen,&info,DIB_RGB_COLORS,&p->pixels,nullptr,0);
    bool ok=false;
    if (dc && p->bitmap) {
        auto before=SelectObject(dc,p->bitmap);
        ok=BitBlt(dc,0,0,RW(r),RH(r),screen,r.left,r.top,SRCCOPY|CAPTUREBLT);
        SelectObject(dc,before);
    }
    if (dc) DeleteDC(dc);
    if (!ok) return {};
    return p;
}

struct CloseEffect {
    HWND source{},host{};
    ULONGLONG stamp{};
    std::shared_ptr<Preview> pic;
    ComPtr<IDCompositionTarget> target;
};
[[clang::no_destroy]] CloseEffect closeFx;
void ClearClose() {
    if (g_hwnd) KillTimer(g_hwnd,TIMER_EXITFX);
    HWND host=closeFx.host;
    closeFx={};
    if (host) DestroyWindow(host);
}
void CaptureClose(HWND h) {
    Node* n=FindNode(h);
    if (slide.outgoing || h!=GetForegroundWindow() || !CanAnimate(n)) return;
    ClearClose();
    HDC dc=GetDC(nullptr);
    if (!dc) return;
    closeFx.pic=Snapshot(n,n->ws->mon->work,dc);
    GdiFlush();
    ReleaseDC(nullptr,dc);
    closeFx.source=h;
    closeFx.stamp=GetTickCount64();
    if (!closeFx.pic || !SetTimer(g_hwnd,TIMER_EXITFX,850,nullptr)) ClearClose();
}
bool AnimateClose() {
    if (!closeFx.pic || GetTickCount64()-closeFx.stamp>850 || !gpu.Init()) return false;
    RECT r=closeFx.pic->rect;
    auto& f=closeFx;
    f.source=nullptr;
    f.host=CreateWindowExW(WS_EX_NOACTIVATE|WS_EX_TOOLWINDOW|WS_EX_TOPMOST|
        WS_EX_NOREDIRECTIONBITMAP|WS_EX_TRANSPARENT,L"STATIC",L"",WS_POPUP,
        r.left,r.top,RW(r),RH(r),nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
    ComPtr<IDCompositionVisual> v;
    ComPtr<IDCompositionScaleTransform> scale;
    ComPtr<IDCompositionEffectGroup> fade;
    ComPtr<IDCompositionAnimation> z,alpha;
    double period=Period(MonFromPt(POINT{r.left+RW(r)/2,r.top+RH(r)/2}));
    auto curve=[period](IDCompositionAnimation* a,float d){
        return SmoothCurve(a,1,1-d,S.closeMs,period,S.closeCurve);
    };




    auto c=gpu.comp.Get();
    if (!f.host || FAILED(c->CreateTargetForHwnd(f.host,TRUE,&f.target)) ||
        !UploadPreview(*f.pic,v) || FAILED(c->CreateScaleTransform(&scale)) ||
        FAILED(c->CreateEffectGroup(&fade)) || FAILED(c->CreateAnimation(&z)) ||
        FAILED(c->CreateAnimation(&alpha)) || !curve(z.Get(),.1f) || !curve(alpha.Get(),1) ||
        FAILED(scale->SetCenterX(RW(r)*.5f)) || FAILED(scale->SetCenterY(RH(r)*.5f)) ||
        FAILED(scale->SetScaleX(z.Get())) || FAILED(scale->SetScaleY(z.Get())) ||
        FAILED(v->SetTransform(scale.Get())) || FAILED(fade->SetOpacity(alpha.Get())) ||
        FAILED(v->SetEffect(fade.Get())) || FAILED(f.target->SetRoot(v.Get())) ||
        FAILED(c->Commit())) return false;
    f.pic.reset();
    ShowWindow(f.host,SW_SHOWNOACTIVATE);
    return SetTimer(g_hwnd,TIMER_EXITFX,S.closeMs+40,nullptr)!=0;
}

// Show the real windows under the last opaque preview, then reveal them
// only after the asynchronous ShowWindow requests have reached the desktop.
void RevealWorkspace(Workspace* ws) {
    if (!IsDisplayed(ws)) return;
    for (Node* n:g_wins) if (n->ws==ws) {
        ShowNode(n);
        n->preview.reset();
        if (n->state==State::Floating && n->hasFloatRect && !IsZoomed(n->hwnd))
            MoveWin(n->hwnd,n->floatRect);
    }
    LayoutWs(ws);
    if (!g_paused && g_lastWs==ws) FocusWsContent(ws);
}

bool WindowsVisible(Workspace* ws) {
    for (auto* n:g_wins) {
        if (n->ws!=ws || n->state==State::Minimized || !IsWindow(n->hwnd)) continue;
        DWORD cloaked=0;
        if (!IsWindowVisible(n->hwnd) || IsIconic(n->hwnd) ||
            (SUCCEEDED(DwmGetWindowAttribute(n->hwnd,DWMWA_CLOAKED,
                                             &cloaked,sizeof(cloaked))) && cloaked))
            return false;
    }
    return true;
}


bool FadePreview() {
    if (!gpu.comp || !slide.root) return false;
    ComPtr<IDCompositionAnimation> alpha;
    ComPtr<IDCompositionEffectGroup> effect;

    return SUCCEEDED(gpu.comp->CreateAnimation(&alpha)) &&
        SUCCEEDED(gpu.comp->CreateEffectGroup(&effect)) &&
        SmoothCurve(alpha.Get(),1,0,S.fadeMs,slide.period,S.fadeCurve) &&

        SUCCEEDED(effect->SetOpacity(alpha.Get())) &&
        SUCCEEDED(slide.root->SetEffect(effect.Get())) &&
        SUCCEEDED(gpu.comp->Commit());
}

double skipSlideUntil=0;
void EndSlide() {
    if (!slide.outgoing) return;

    if(!slide.fading || FrameNow()-slide.fadeTime<S.fadeMs) skipSlideUntil=FrameNow()+125;
    auto done=std::move(slide);
    slide={};
    if (!done.revealed) RevealWorkspace(done.incoming);
    if (done.host) DestroyWindow(done.host);
    done.target.Reset();
    done.root.Reset();
    if (gpu.comp && FAILED(gpu.comp->Commit())) gpu={};
}
void StartSlide(Monitor* m,Workspace* next) {
    Workspace* old=m->active;
    if (!old || g_paused || g_msHwnd || (next->mon && next->mon!=m)) return;
    auto index=[](Workspace* w) {
        for (size_t i=0;i<g_wss.size();++i) if (g_wss[i].get()==w) return i;
        return g_wss.size();
    };
    slide.period=Period(m);
    slide.area=m->work;
    slide.direction=index(next)>index(old)?1:-1;
    slide.outgoing=old;
    slide.incoming=next;
    // A previous transition may have just been interrupted. Wait until
    // its transparent host has left the desktop before sampling again.
    DwmFlush();
    HDC screen=GetDC(nullptr);
    for (auto* n:old->focus) {
        n->preview.reset();
        if (n->state!=State::Minimized && !n->hiddenByWm)
            n->preview=Snapshot(n,slide.area,screen);
    }
    GdiFlush();
    if (screen) ReleaseDC(nullptr,screen);
    if (!ComposeSlide()) { EndSlide(); return; }
    slide.due=FrameNow()+S.slideMs;




}

void TickSlide() {
    if (!slide.outgoing) return;
    const auto now=FrameNow();
    slide.due=NextFrame(slide.due,now,slide.period);
    if (!slide.revealed) {
        slide.revealed=true;
        slide.revealTime=now;
        RevealWorkspace(slide.incoming);
        if (slide.host) SetWindowPos(slide.host,HWND_TOPMOST,0,0,0,0,
            SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE|SWP_NOOWNERZORDER);

        return;
    }
    if (slide.fading) {
        if (now-slide.fadeTime >= S.fadeMs+slide.period) EndSlide();
        return;
    }
    // Visibility alone does not imply that the application has repainted yet.
    // Let it submit several frames, but never block input on a stalled app.
    if (!WindowsVisible(slide.incoming)) slide.visibleSince=0;
    else if (!slide.visibleSince) {
        slide.visibleSince=now;
        SetWindowPos(slide.host,HWND_TOPMOST,0,0,0,0,
            SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE|SWP_NOOWNERZORDER);
    }
    if ((!slide.visibleSince || now-slide.visibleSince<std::min(64.,slide.period*2)) && now-slide.revealTime<150)
        return;
    if (!FadePreview()) { EndSlide(); return; }
    slide.fading=true;
    slide.fadeTime=FrameNow();
}
void ShowWsOn(Workspace* ws, Monitor* m, bool animate) {
    ClearClose();
    StopDrag(true);
    EndSlide();
    if (!ws || !m) return;
    for(auto* n:g_wins) if(n->animStart && n->ws==m->active) n->animStart=0;
    Workspace* old = m->active;
    if (old == ws) return;
    if (animate && !S.noSlides) {
        if(FrameNow()>=skipSlideUntil) StartSlide(m,ws);
        else skipSlideUntil=FrameNow()+125;
    }
    Monitor* prev = ws->mon;
    bool moved = prev && prev != m;
    if (moved) {
        if (prev->active == ws) prev->active = nullptr;
        for (Node* n : g_wins)
            if (n->ws == ws && n->hasFloatRect) TranslateFloat(n, prev, m);
    }
    ws->mon = m;
    m->active = ws;
    if (ws->root->children.empty() && ws->layout == Layout::Tree)
        ws->root->axis = AxisFor(m);
    if (old) {
        for (Node* n:g_wins) if (n->ws==old) HideNode(n);
        if (!HasWindows(old)) old->mon=nullptr;
    }
    if (slide.outgoing) {
        g_lastWs=ws;
        SyncTaskbar();
        return;
    }
    for (Node* n:g_wins) if (n->ws==ws) {
        ShowNode(n);
        n->preview.reset();
    }
    LayoutWs(ws);
    if (moved || ws->bind>=0)
        for (Node* n:g_wins)
            if (n->ws==ws && n->state==State::Floating)
                MoveWin(n->hwnd,n->floatRect);
    if (moved && !prev->active) ShowWsOn(FreeWorkspaceFor(prev, ws), prev);
}

void CmdFocusWorkspace(Workspace* ws) {
    EndSlide();
    if (!ws) return;
    Workspace* cur = FocusedWs();
    if (ws == cur && IsDisplayed(ws) && HasWindows(ws)) {
        if (S.backAndForth && g_recentWs && g_recentWs != ws)
            ws = g_recentWs;
        else
            return;
    }
    if (!IsDisplayed(ws)) {
        Monitor* t = ws->mon;
        if (!t) {
            if (ws->bind >= 0 && ws->bind < (int)g_mons.size())
                t = g_mons[ws->bind].get();
            else if (cur)
                t = cur->mon;
            else if (!g_mons.empty())
                t = g_mons[0].get();
        }
        ShowWsOn(ws, t, true);
    }
    if (cur != ws) g_recentWs = cur;
    if (!slide.outgoing) FocusWsContent(ws);
}

Workspace* WsRelative(Workspace* cur, int delta, bool activeOnly) {
    int n = (int)g_wss.size();
    if (!n || !cur) return nullptr;
    int i = 0;
    for (; i < n; i++)
        if (g_wss[i].get() == cur) break;
    for (int k = 1; k < n; k++) {
        Workspace* w = g_wss[(((i + delta * k) % n) + n) % n].get();
        if (!activeOnly || w->mon) return w;
    }
    return nullptr;
}

void CmdMoveWorkspace(Dir d) {
    EndSlide();
    Workspace* ws = FocusedWs();
    if (!ws || !ws->mon) return;
    Monitor* from = ws->mon;
    Monitor* to = MonitorInDir(from, d);
    if (!to) return;
    Workspace* repl = FreeWorkspaceFor(from, ws);
    Workspace* oldTo = to->active;
    for (Node* n : g_wins)
        if (n->ws == ws && n->hasFloatRect) TranslateFloat(n, from, to);
    ws->mon = to;
    to->active = ws;
    from->active = nullptr;
    ShowWsOn(repl, from);
    if (oldTo && oldTo != ws) {
        for (Node* n : g_wins)
            if (n->ws == oldTo) HideNode(n);
        if (!HasWindows(oldTo)) oldTo->mon = nullptr;
    }
    if (ws->root->children.empty() && ws->layout == Layout::Tree)
        ws->root->axis = AxisFor(to);
    LayoutWs(ws);
    for (Node* n : g_wins)
        if (n->ws == ws && n->state == State::Floating)
            MoveWin(n->hwnd, n->floatRect);
    FocusWsContent(ws);
}

// ============================================================================
// Window management
// ============================================================================

std::wstring ProcName(HWND h, std::wstring* path=nullptr, BOOL* elevated=nullptr) {
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!p) return L"";
    if (elevated) *elevated=elevatedProcess(p);
    wchar_t buf[MAX_PATH];
    DWORD sz = MAX_PATH;
    std::wstring r;
    if (QueryFullProcessImageNameW(p, 0, buf, &sz)) {
        r = buf;
        if (path) *path=Lower(r);
        size_t s = r.find_last_of(L"\\/");
        if (s != std::wstring::npos) r = r.substr(s + 1);
    }
    CloseHandle(p);
    return r;
}

std::wstring ClassOf(HWND h) {
    wchar_t b[256] = {};
    GetClassNameW(h, b, 256);
    return b;
}

std::wstring TitleOf(HWND h) {
    wchar_t b[512] = {};
    InternalGetWindowText(h, b, 512);
    return b;
}

std::wstring StripExe(std::wstring s) {
    s = Lower(Trim(s));
    if (s.size() > 4 && s.compare(s.size() - 4, 4, L".exe") == 0)
        s.resize(s.size() - 4);
    return s;
}

bool RuleMatch(const Rule& r, const std::wstring& proc,
               const std::wstring& cls, const std::wstring& title) {
    if (r.proc.empty() && r.cls.empty() && r.title.empty()) return false;
    if (!r.proc.empty() &&
        !WildMatch(StripExe(r.proc).c_str(), StripExe(proc).c_str()))
        return false;
    if (!r.cls.empty() && !WildMatch(r.cls.c_str(), cls.c_str()))
        return false;
    if (!r.title.empty() && !WildMatch(r.title.c_str(), title.c_str()))
        return false;
    return true;
}

bool FixedClient(const std::wstring& proc) {
    auto p=StripExe(proc);
    return p==L"riot client" || p==L"riotclient" || p==L"riotclientux" ||
           p==L"leagueclientux" || p==L"leagueclient";
}

// Some custom frames advertise WS_THICKFRAME but lock both tracking axes.
// Query only once, after the launch delay, with a bounded wait.
bool LockedTrackingSize(HWND h) {
    MINMAXINFO limits{};
    limits.ptMaxTrackSize={GetSystemMetrics(SM_CXMAXTRACK),GetSystemMetrics(SM_CYMAXTRACK)};
    limits.ptMinTrackSize={GetSystemMetrics(SM_CXMINTRACK),GetSystemMetrics(SM_CYMINTRACK)};
    DWORD_PTR result{};
    if (!SendMessageTimeoutW(h,WM_GETMINMAXINFO,0,(LPARAM)&limits,
           SMTO_ABORTIFHUNG|SMTO_BLOCK|SMTO_ERRORONEXIT,35,&result)) return false;
    return limits.ptMinTrackSize.x>0 && limits.ptMinTrackSize.y>0 &&
           limits.ptMinTrackSize.x==limits.ptMaxTrackSize.x &&
           limits.ptMinTrackSize.y==limits.ptMaxTrackSize.y;
}

bool IsDialogOrPanel(HWND h,const std::wstring& cls,LONG st,LONG ex) {
    if (cls==L"#32770" || cls==L"OperationStatusWindow" ||
        cls==L"ProgressDialog" || (ex&WS_EX_DLGMODALFRAME)) return true;
    const bool owner=GetWindow(h,GW_OWNER)!=nullptr;
    const bool caption=(st&WS_CAPTION)==WS_CAPTION;
    if ((ex&WS_EX_TOOLWINDOW) && (caption || (st&WS_THICKFRAME))) return true;
    if (!owner) return false;
    if (caption || (st&WS_THICKFRAME)) return true;
    // Custom drawn, independently activatable utility panels.
    return (ex&WS_EX_TOOLWINDOW) && (st&WS_POPUP) && (st&WS_SYSMENU);
}

bool ShouldManage(HWND h, bool& forceFloat) {
    forceFloat = false;
    if (!IsWindow(h) || !IsWindowVisible(h) || h == g_hwnd) return false;
    DWORD ownerPid = 0;
    GetWindowThreadProcessId(h, &ownerPid);
    if (ownerPid == GetCurrentProcessId()) return false;
    if (CaptureOverlay(h) || IsStartHost(h)) return false;
    if (GetAncestor(h, GA_ROOT) != h) return false;
    LONG st = GetWindowLongW(h, GWL_STYLE);
    LONG ex = GetWindowLongW(h, GWL_EXSTYLE);
    if (st & WS_CHILD) return false;
    if (ex & WS_EX_NOACTIVATE) return false;
    BOOL cloaked = FALSE;
    DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
    if (cloaked) return false;
    bool caption = (st & WS_CAPTION) == WS_CAPTION;
    bool thick = (st & WS_THICKFRAME) != 0;
    static const wchar_t* deny[] = {
        L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd", L"Progman", L"WorkerW",
        L"Windows.UI.Core.CoreWindow", L"XamlExplorerHostIslandWindow",
        L"TopLevelWindowForOverflowXamlIsland", L"NotifyIconOverflowWindow",
        L"MultitaskingViewFrame", L"ForegroundStaging",
        L"Shell_InputSwitchTopLevelWindow", L"TaskListThumbnailWnd",
        L"#32768", L"tooltips_class32", L"SysShadow", L"ComboLBox",
        L"IME", L"MSCTFIME UI", L"Windows.UI.Composition.DesktopWindowContentBridge",
        L"Chrome_RenderWidgetHostHWND",
        L"Xaml_WindowedPopupClass", L"Microsoft.UI.Content.PopupWindowSiteBridge"};
    std::wstring cls = ClassOf(h);
    for (auto d : deny)
        if (cls == d) return false;
    RECT r;
    GetWindowRect(h, &r);
    if (RW(r) <= 1 || RH(r) <= 1) return false;
    bool panel=S.floatNonResizable && IsDialogOrPanel(h,cls,st,ex);
    if ((ex&WS_EX_TOOLWINDOW) && !panel) return false;
    if (!caption && !thick && !panel && !(S.floatNonResizable &&
        ((st&WS_MINIMIZEBOX) || (ex&WS_EX_APPWINDOW) || FixedClient(ProcName(h)))))
        return false;
    if (panel || GetWindow(h, GW_OWNER)) forceFloat = true;
    if (S.floatNonResizable && !thick) forceFloat = true;
    if (ex & WS_EX_DLGMODALFRAME) forceFloat = true;
    if (ex & WS_EX_TOPMOST) forceFloat = true;
    return true;
}

void InsertTiling(Workspace* ws, Node* n) {
    Node* ref = nullptr;
    for (Node* f : ws->focus)
        if (f != n && f->state == State::Tiling && f->parent) {
            ref = f;
            break;
        }
    if (ref)
        InsertChild(ref->parent, n, IndexOf(ref->parent, ref) + 1);
    else
        InsertChild(ws->root, n, ws->root->children.size());
    n->state = State::Tiling;
}

void DetachTiling(Node* n) {
    if (!n->parent) return;
    Node* p = n->parent;
    RemoveChild(n);
    CollapseUp(p);
    Normalize(n->ws->root);
}

// Squared distance also selects a stable target inside gaps.
double TileDistance(RECT r, POINT pt) {
    double dx = std::max({0L,r.left-pt.x,pt.x-r.right+1});
    double dy = std::max({0L,r.top-pt.y,pt.y-r.bottom+1});
    return dx*dx+dy*dy;
}

void InsertAtPointer(Workspace* ws, Node* n, POINT pt) {
    Node* root = ws->root;
    n->state = State::Tiling;
    if (root->children.empty()) {
        InsertChild(root,n,0);
        return;
    }
    if (IsAutoLayout(ws)) {
        // Predict the slots with one extra leaf. Hidden stand-ins never move HWNDs.
        Workspace preview;
        Node split;
        preview.root = &split;
        preview.mon = ws->mon;
        preview.layout = ws->layout;
        preview.masterRatio = ws->masterRatio;
        std::vector<Node> slots(root->children.size()+1);
        for (auto& leaf : slots) {
            leaf.ws = &preview;
            leaf.hiddenByWm = true;
            split.children.push_back(&leaf);
        }
        RECT bounds = ws->mon->work;
        int gap = MulDiv(S.outerGap,ws->mon->dpi,96);
        InflateRect(&bounds,-gap,-gap);
        LayoutAuto(&preview,bounds,MulDiv(S.innerGap,ws->mon->dpi,96));
        size_t best = 0;
        for (size_t i=1;i<slots.size();++i)
            if (TileDistance(slots[i].rect,pt) < TileDistance(slots[best].rect,pt))
                best = i;
        InsertChild(root,n,best);
        return;
    }
    std::vector<Node*> leaves;
    CollectLeaves(root,leaves);
    if (leaves.empty()) { InsertChild(root,n,0); return; }
    Node* ref = *std::min_element(leaves.begin(),leaves.end(),[&](Node* a,Node* b){
        return TileDistance(a->rect,pt) < TileDistance(b->rect,pt);
    });
    Node* parent = ref->parent;
    size_t idx = IndexOf(parent,ref);
    RECT r = ref->rect;
    double x = (2.0*pt.x-r.left-r.right)/std::max(1,RW(r));
    double y = (2.0*pt.y-r.top-r.bottom)/std::max(1,RH(r));
    Axis axis = parent->axis;
    if (ws->layout == Layout::Tree) {
        axis = std::abs(x) >= std::abs(y) ? Axis::H : Axis::V;
        if (parent->children.size()==1) parent->axis = axis;
        if (parent->axis != axis) {
            Node* pair = NewSplit(axis);
            pair->parent = parent;
            pair->size = ref->size;
            parent->children[idx] = pair;
            InsertChild(pair,ref,0);
            parent = pair;
            idx = 0;
        }
    }
    bool after = (axis == Axis::H ? x : y) >= 0;
    if (ws->layout == Layout::Tree) {
        n->parent = parent;
        n->size = ref->size *= .5;
        parent->children.insert(parent->children.begin()+idx+after,n);
    } else InsertChild(parent,n,idx+after);
}

bool TryManage(HWND h, bool startup, const POINT* launchPoint=nullptr) {
    if (g_paused || FindNode(h)) return false;
    if (std::find(g_ignored.begin(), g_ignored.end(), h) != g_ignored.end())
        return false;
    bool forceFloat = false;
    if (LeaveFullscreenAlone(h)) return false;
    if (!ShouldManage(h, forceFloat)) return false;
    if (!startup && !launchPoint && !GetWindow(h,GW_OWNER) && !forceFloat) {
        QueueWindow(h,false);
        return false;
    }

    std::wstring path;
    BOOL elevated=FALSE;
    std::wstring proc = ProcName(h,&path,&elevated), cls = ClassOf(h), title = TitleOf(h);
    if(Lower(proc)==L"dots.exe") return false;
    if(Lower(proc)==L"windowslandsettings.exe") return false;
    const auto exe=StripExe(proc);
    bool utility=exe==L"taskmgr" || exe==L"windhawk" ||
        path.ends_with(L"\\windhawk\\ui\\vscodium.exe") ||
        ((exe==L"vscodium" || exe.empty()) && cls==L"Chrome_WidgetWin_1" &&
         Lower(title)==L"windhawk") || cls==L"TaskManagerWindow";
    std::vector<std::wstring> cmds;
    for (auto& r : S.rules) {
        if (!RuleMatch(r, proc, cls, title)) continue;
        if (Lower(r.command) == L"ignore") {
            g_ignored.push_back(h);
            return false;
        }
        cmds.push_back(r.command);
    }

    bool fixedSize=S.floatNonResizable &&
        (FixedClient(proc) || !(GetWindowLongW(h,GWL_STYLE)&WS_THICKFRAME) ||
         LockedTrackingSize(h));
    bool centerOnOpen=utility || fixedSize || (S.floatNonResizable &&
        IsDialogOrPanel(h,cls,GetWindowLongW(h,GWL_STYLE),GetWindowLongW(h,GWL_EXSTYLE)));
    if (centerOnOpen || elevated || S.floatAll) forceFloat=true;
    if (S.floatAll) centerOnOpen = false;  // floating mode: Windows decides where and how big
    POINT pointer{};
    bool atPointer = !startup && (launchPoint || GetCursorPos(&pointer));
    if (g_seen.count(h)) atPointer = false;
    if (launchPoint) pointer=*launchPoint;
    Workspace* ws = nullptr;
    if (HWND owner = GetWindow(h, GW_OWNER))
        if (Node* on = FindNode(owner)) ws = on->ws;
    if (!ws) {
        Monitor* m = S.floatAll ? MonFromHwnd(h)  // floating: the workspace of the display Windows put it on
                   : atPointer ? MonFromPt(pointer) : MonFromHwnd(h);
        ws = m ? m->active : FocusedWs();
    }
    if (!ws || !ws->mon) return false;

    Node* n = new Node();
    n->hwnd = h;
    n->ws = ws;
    MINMAXINFO hint{};
    DWORD_PTR result{};
    if(SendMessageTimeoutW(h,WM_GETMINMAXINFO,0,(LPARAM)&hint,SMTO_ABORTIFHUNG|SMTO_BLOCK,25,&result)){
        n->minW=std::clamp(int(hint.ptMinTrackSize.x),1,RW(ws->mon->work));
        n->minH=std::clamp(int(hint.ptMinTrackSize.y),1,RH(ws->mon->work));
    }
    n->visTick = GetTickCount();
    n->utilityDrag=elevated || (utility && exe!=L"windhawk");
    n->fixedSize=fixedSize;
    n->centerOnOpen=centerOnOpen;
    n->centerOnRestore=centerOnOpen && IsIconic(h);
    n->floatRect = VisibleRect(h);
    n->hasFloatRect = !n->centerOnRestore && !(S.floatAll && (IsIconic(h) || IsZoomed(h)));
    g_wins.push_back(n);

    bool needMove = false;
    n->prevState = forceFloat ? State::Floating : State::Tiling;
    if (IsIconic(h)) {
        n->state = State::Minimized;
    } else if (startup && IsZoomed(h) && !forceFloat) {
        n->state = State::Fullscreen;
        n->maximized = true;
    } else if (forceFloat) {
        n->state = State::Floating;
        if (!IsZoomed(h) && (centerOnOpen || (!S.floatAll && MonFromHwnd(h) != ws->mon))) {
            if (centerOnOpen) n->checkCenterAt=GetTickCount64()+220;
            CenterFloat(n, ws->mon, true);
            needMove = true;
        }
    } else {
        if (atPointer) {
            n->launchTick = GetTickCount();
            InsertAtPointer(ws,n,pointer);
        }
        else InsertTiling(ws,n);
        Normalize(ws->root);
    }
    if (startup) ws->focus.push_back(n);
    else ws->focus.insert(ws->focus.begin(), n);

    for (auto& c : cmds) {
        if (centerOnOpen && Lower(Trim(c))==L"set-floating --centered") continue;
        ExecCommandString(c, n);
        if (!NodeAlive(n)) return false;
    }

    if (!IsDisplayed(n->ws)) {
        HideNode(n);
    } else if (needMove && n->state == State::Floating) {
        if(!startup) LimitRunningMotion();
        MotionScope opening; n->entering=!startup; MoveWin(n->hwnd,n->floatRect); n->entering=false;
    }
    if (!startup) {
        if(n->state==State::Tiling) LimitRunningMotion();
        MotionScope motion;
        n->entering=n->state==State::Tiling;
        LayoutWs(n->ws);
        n->entering=false;
        UpdateBorders();
    }
    return true;
}

void AdmitWindows() {
    if (g_paused) return;
    const auto now=GetTickCount64();
    std::vector<PendingWindow> ready;
    for (auto it=pendingWindows.begin();it!=pendingWindows.end();) {
        DWORD pid=0;
        GetWindowThreadProcessId(it->hwnd,&pid);
        if (!pid || pid!=it->pid || FindNode(it->hwnd)) {
            it=pendingWindows.erase(it);
            continue;
        }
        if (it->fullscreen && (!IsWindowVisible(it->hwnd) || IsIconic(it->hwnd) ||
                               NativeFullscreen(it->hwnd))) {
            it->due=0;
            ++it;
            continue;
        }
        if (!it->due) it->due=now+300;
        if (it->due>now) { ++it; continue; }
        ready.push_back(*it);
        it=pendingWindows.erase(it);
    }
    for (auto& p:ready) {
        if (p.fullscreen) {
            // Return to the monitor where the app left its native mode.
            if (TryManage(p.hwnd,true))
                if (Node* n=FindNode(p.hwnd)) LayoutWs(n->ws);
        } else TryManage(p.hwnd,false,&p.pointer);
        if (GetForegroundWindow()==p.hwnd)
            if (Node* n=FindNode(p.hwnd)) {TouchFocus(n); g_lastWs=n->ws;}
    }
    if (pendingWindows.empty() && g_hwnd) KillTimer(g_hwnd,TIMER_ADMISSION);
}

void Unmanage(HWND h) {
    Node* n = FindNode(h);
    if (n && IsWindow(h)) g_seen.insert(h);
    if (n) StopDrag(true);
    if (n && slide.outgoing) { EndSlide(); n=FindNode(h); }
    if(n) LimitRunningMotion();
    if (!n) return;
    if (n->hiddenByWm && IsWindow(h)) ReturnWindow(h, n->state == State::Minimized);
    if(h==pad.hwnd) pad={};
    if(h==pad.neighbor) pad.neighbor=nullptr;
    if (h==closeFx.source && (!IsWindow(h) || !IsWindowVisible(h)) && !AnimateClose()) ClearClose();
    Workspace* ws = n->ws;
    bool wasTop = !ws->focus.empty() && ws->focus[0] == n;
    DetachTiling(n);
    RemoveFocus(n);
    g_wins.erase(std::remove(g_wins.begin(), g_wins.end(), n), g_wins.end());
    if (IsWindow(h) && n->border != kColorDefault) {
        COLORREF c = kColorDefault;
        DwmSetWindowAttribute(h, kBorderAttr, &c, sizeof(c));
    }
    delete n;
    if (IsDisplayed(ws)) {
    MotionScope motion;
        LayoutWs(ws);
        if (wasTop && !NativeFullscreen(GetForegroundWindow())) ScheduleFocusCheck(ws);
    } else if (!HasWindows(ws)) {
        ws->mon = nullptr;
    }
}

void UnmanageAll() {
    pad={};
    ClearClose(); TickMotion(true);
    StopDrag(true);
    EndSlide();
    SyncTaskbar(true);
    for (Node* n : g_wins) {
        if (IsWindow(n->hwnd)) {
            if (n->hiddenByWm)
                ReturnWindow(n->hwnd, n->state == State::Minimized);
            if (n->border != kColorDefault) {
                COLORREF c = kColorDefault;
                DwmSetWindowAttribute(n->hwnd, kBorderAttr, &c, sizeof(c));
            }
        }
        delete n;
    }
    g_wins.clear();
    RestoreTransitions(true);
    for (auto& w : g_wss) {
        DeleteSplits(w->root);
        w->focus.clear();
        if (!IsDisplayed(w.get())) w->mon = nullptr;
    }
}

BOOL CALLBACK EnumWinProc(HWND h, LPARAM lp) {
    reinterpret_cast<std::vector<HWND>*>(lp)->push_back(h);
    return TRUE;
}

void ManageExisting() {
    std::vector<HWND> list;
    EnumWindows(EnumWinProc, (LPARAM)&list);
    for (HWND h : list) TryManage(h, true);
    LayoutAll();
    UpdateBorders();
}

void Sweep() {
    std::vector<HWND> dead;
    DWORD now = GetTickCount();
    for (Node* n : g_wins) {
        if (!IsWindow(n->hwnd))
            dead.push_back(n->hwnd);
        else if (!n->hiddenByWm && now - n->visTick > 4000 &&
                 !IsWindowVisible(n->hwnd))
            dead.push_back(n->hwnd);
    }
    for (HWND h : dead) Unmanage(h);
    // A window of a hidden workspace that stayed on screen (a late show request) is hidden again.
    for (Node* n : g_wins)
        if (n->hiddenByWm && now - n->visTick > 1000 && IsWindowVisible(n->hwnd) && GetForegroundWindow() != n->hwnd) {
            n->visTick = now;
            TransitionsOff(n->hwnd, 0);
            ParkWindow(n->hwnd, n->state == State::Minimized);
        }
    std::vector<HWND> fullscreen;
    for (Node* n:g_wins) if (NativeFullscreen(n->hwnd)) fullscreen.push_back(n->hwnd);
    for (HWND h:fullscreen) LeaveFullscreenAlone(h);
    g_ignored.erase(std::remove_if(g_ignored.begin(), g_ignored.end(),
                                   [](HWND h) { return !IsWindow(h); }),
                    g_ignored.end());
    for (auto it = g_seen.begin(); it != g_seen.end();) it = IsWindow(*it) ? std::next(it) : g_seen.erase(it);
}

// ============================================================================
// State changes
// ============================================================================

void RememberNormalFloat(Node* n) {
    HWND h=n->hwnd;
    if (n->hiddenByWm || !IsWindowVisible(h) || IsIconic(h) || IsZoomed(h) || n->animStart) return;
    RECT normal=VisibleRect(h);
    if (IsRectEmpty(&normal) || !MonitorFromRect(&normal,MONITOR_DEFAULTTONULL)) return;
    n->floatRect=normal;
    n->hasFloatRect=true;
}

void SetState(Node* n, State s, bool centered, bool asked, bool nativeRestore) {
    // Floating mode: nothing becomes tiled on its own (a drag, a restore, a monitor change); only a tiling command.
    if (S.floatAll && s == State::Tiling && !asked) s = State::Floating;
    bool full=s==State::Fullscreen || n->state==State::Fullscreen;
    MotionScope motion(full?S.fullMs:S.floatingMs,full?&S.fullCurve:&S.floatingCurve);
    State old = n->state;
    Workspace* ws = n->ws;
    bool disp = IsDisplayed(ws);
    if (old == s) {
        if (s == State::Floating && centered && disp) {
            CenterFloat(n, ws->mon, true);
            MoveWin(n->hwnd, n->floatRect);
        }
        return;
    }
    DetachTiling(n);
    if (old == State::Fullscreen) n->maximized = false;
    if (old != State::Minimized) n->prevState = old;
    n->state = s;
    if (S.floatAll && old==State::Minimized && s==State::Floating && !centered) {
        // No CenterFloat, PlaceNow or size animation on a native restore.
        n->animStart=0;
        n->pendingUntil=0;
        n->centerOnRestore=false;
        n->checkCenterAt=0;
        n->hasFloatRect=false;
        if (!nativeRestore && IsIconic(n->hwnd) && !n->hiddenByWm)
            ShowWindowAsync(n->hwnd,FloatRestoreCommand(n->hwnd));
        else RememberNormalFloat(n);
        if (disp && !n->hiddenByWm) RaiseWin(n->hwnd);
        LayoutWs(ws);
        UpdateBorders();
        return;
    }
    if (old == State::Minimized && IsIconic(n->hwnd) && !n->hiddenByWm)
        ShowWindowAsync(n->hwnd, SW_RESTORE);
    switch (s) {
        case State::Tiling:
            InsertTiling(ws, n);
            Normalize(ws->root);
            break;
        case State::Floating:
            if (n->centerOnOpen && old==State::Minimized && !IsIconic(n->hwnd)) {
                n->floatRect=VisibleRect(n->hwnd);
                n->hasFloatRect=true;
            }
            if (n->centerOnRestore) {
                n->centerOnRestore=false;
                centered=true;
                n->checkCenterAt=GetTickCount64()+220;
            }
            CenterFloat(n, ws->mon, centered);
            if (disp) {
                MoveWin(n->hwnd, n->floatRect);
                RaiseWin(n->hwnd);
            }
            break;
        case State::Fullscreen:
            if (disp && !n->maximized) {
                RaiseWin(n->hwnd);
            }
            break;
        case State::Minimized:
            if (!IsIconic(n->hwnd)) ShowWindowAsync(n->hwnd, SW_MINIMIZE);
            break;
    }
    LayoutWs(ws);
    UpdateBorders();
}

State RestoreFromFullscreen(Node* n) {
    State s = n->prevState;
    if (s == State::Fullscreen || s == State::Minimized) s = State::Tiling;
    return s;
}

State RestoreFromMinimized(Node* n) {
    State s = n->prevState;
    if (s == State::Minimized) s = State::Tiling;
    return s;
}

// ============================================================================
// Movement
// ============================================================================

void MoveNodeToWs(Node* n, Workspace* dst, Dir edge, bool keepPos) {
    EndSlide();
    Workspace* src = n->ws;
    if (!dst || dst == src) return;
    if (!dst->mon) {
        dst->mon = (dst->bind >= 0 && dst->bind < (int)g_mons.size())
                       ? g_mons[dst->bind].get()
                       : src->mon;
    }
    Monitor* fromM = src->mon;
    bool wasTiling = n->state == State::Tiling;
    DetachTiling(n);
    RemoveFocus(n);
    n->preview.reset();
    n->ws = dst;
    if (wasTiling) {
        Node* root = dst->root;
        if (root->children.empty() && dst->layout == Layout::Tree)
            root->axis = AxisFor(dst->mon);
        Axis ea = (edge == Dir::Left || edge == Dir::Right) ? Axis::H
                                                            : Axis::V;
        if (edge != Dir::None && root->axis == ea)
            InsertChild(root, n,
                        (edge == Dir::Right || edge == Dir::Down)
                            ? 0
                            : root->children.size());
        else
            InsertTiling(dst, n);
        Normalize(root);
    } else if (n->hasFloatRect && !keepPos) {
        TranslateFloat(n, fromM, dst->mon);
    }
    dst->focus.insert(dst->focus.begin(), n);
    if (IsDisplayed(dst)) {
        ShowNode(n);
        if (n->state == State::Floating && !keepPos)
            MoveWin(n->hwnd, n->floatRect);
        LayoutWs(dst);
    } else {
        HideNode(n);
    }
    if (IsDisplayed(src))
        LayoutWs(src);
    else if (!HasWindows(src))
        src->mon = nullptr;
    UpdateBorders();
}

void MoveTiling(Node* n, Dir d) {
    Workspace* ws = n->ws;
    Axis axis = (d == Dir::Left || d == Dir::Right) ? Axis::H : Axis::V;
    bool fwd = (d == Dir::Right || d == Dir::Down);
    Node* p = n->parent;
    if (!p) return;

    if (ws->layout != Layout::Tree) {
        Node* target = ws->layout == Layout::Monocle
                           ? MonocleNeighbor(ws, n, d, false)
                           : FindInDirection(ws, n, n->rect, d, false);
        if (target) {
            SwapNodes(n, target);
            LayoutWs(ws);
            return;
        }
        Monitor* m = MonitorInDir(ws->mon, d);
        if (!m || !m->active) return;
        MoveNodeToWs(n, m->active, d, false);
        FocusNode(n);
        return;
    }

    // 1) sibling in direction inside a matching container
    if (p->axis == axis) {
        long idx = (long)IndexOf(p, n);
        long si = fwd ? idx + 1 : idx - 1;
        if (si >= 0 && si < (long)p->children.size()) {
            Node* sib = p->children[si];
            if (!sib->isSplit) {
                std::swap(p->children[idx], p->children[si]);
                std::swap(n->size, sib->size);
            } else {
                RemoveChild(n);
                if (sib->axis == axis)
                    InsertChild(sib, n, fwd ? 0 : sib->children.size());
                else
                    InsertChild(sib, n, sib->children.size());
                CollapseUp(p);
            }
            Normalize(ws->root);
            LayoutWs(ws);
            return;
        }
    }

    // 2) move out to nearest ancestor with matching axis
    Node* c = n;
    Node* a = p;
    while (a) {
        if (a != p && a->axis == axis) break;
        c = a;
        a = a->parent;
    }
    if (a) {
        RemoveChild(n);
        long ci = (long)IndexOf(a, c);
        InsertChild(a, n, fwd ? ci + 1 : ci);
        CollapseUp(p);
        Normalize(ws->root);
        LayoutWs(ws);
        return;
    }

    // 3) root has other axis: restructure root
    Node* root = ws->root;
    if (root->axis != axis && !(p == root && root->children.size() == 1)) {
        RemoveChild(n);
        CollapseUp(p);
        Node* w = NewSplit(root->axis);
        w->children = root->children;
        for (Node* k : w->children) k->parent = w;
        w->parent = root;
        w->size = 1.0;
        root->children.clear();
        root->children.push_back(w);
        root->axis = axis;
        InsertChild(root, n, fwd ? 1 : 0);
        Normalize(root);
        LayoutWs(ws);
        return;
    }

    // 4) at workspace edge: move to monitor in direction
    Monitor* m = MonitorInDir(ws->mon, d);
    if (!m || !m->active) return;
    MoveNodeToWs(n, m->active, d, false);
    FocusNode(n);
}

void CmdMoveDirection(Node* n, Dir d) {
    if (!n || d == Dir::None) return;
    if (n->state == State::Tiling) {
        MotionScope motion(S.swapMs,&S.swapCurve);
        MoveTiling(n, d);
        UpdateBorders();
        return;
    }
    if (n->state != State::Floating) return;
    Monitor* m = n->ws->mon;
    if (!m) return;
    RECT wa = m->work;
    RECT r = VisibleRect(n->hwnd);
    int dx = 0, dy = 0;
    switch (d) {
        case Dir::Left: dx = -RW(wa) / 10; break;
        case Dir::Right: dx = RW(wa) / 10; break;
        case Dir::Up: dy = -RH(wa) / 10; break;
        case Dir::Down: dy = RH(wa) / 10; break;
        default: break;
    }
    RECT nr = r;
    OffsetRect(&nr, dx, dy);
    bool beyond = (d == Dir::Left && nr.left < wa.left) ||
                  (d == Dir::Right && nr.right > wa.right) ||
                  (d == Dir::Up && nr.top < wa.top) ||
                  (d == Dir::Down && nr.bottom > wa.bottom);
    if (beyond) {
        bool atEdge = (d == Dir::Left && r.left <= wa.left) ||
                      (d == Dir::Right && r.right >= wa.right) ||
                      (d == Dir::Up && r.top <= wa.top) ||
                      (d == Dir::Down && r.bottom >= wa.bottom);
        Monitor* t = MonitorInDir(m, d);
        if (atEdge && t && t->active) {
            n->floatRect = r;
            MoveNodeToWs(n, t->active, Dir::None, false);
            FocusNode(n);
            return;
        }
        int w = RW(nr), h = RH(nr);
        nr.left = std::max((int)wa.left, std::min((int)nr.left,
                                                  (int)wa.right - w));
        nr.top = std::max((int)wa.top, std::min((int)nr.top,
                                                (int)wa.bottom - h));
        nr.right = nr.left + w;
        nr.bottom = nr.top + h;
    }
    n->floatRect = nr;
    MoveWin(n->hwnd, nr);
}

Node* FindInDirection(Workspace* ws, Node* cur, RECT ref, Dir d,
                      bool floatMode) {
    Node* best = nullptr;
    double bestScore = 0;
    for (Node* c : ws->focus) {
        if (c == cur) continue;
        if (floatMode ? c->state != State::Floating
                      : c->state != State::Tiling)
            continue;
        RECT r = floatMode ? VisibleRect(c->hwnd) : c->rect;
        double cx = (r.left + r.right) / 2.0, cy = (r.top + r.bottom) / 2.0;
        double primary = 0, ov = 0;
        bool ok = false;
        switch (d) {
            case Dir::Left:
                ok = cx < ref.left;
                primary = ref.left - r.right;
                ov = std::min(r.bottom, ref.bottom) - std::max(r.top, ref.top);
                break;
            case Dir::Right:
                ok = cx > ref.right;
                primary = r.left - ref.right;
                ov = std::min(r.bottom, ref.bottom) - std::max(r.top, ref.top);
                break;
            case Dir::Up:
                ok = cy < ref.top;
                primary = ref.top - r.bottom;
                ov = std::min(r.right, ref.right) - std::max(r.left, ref.left);
                break;
            case Dir::Down:
                ok = cy > ref.bottom;
                primary = r.top - ref.bottom;
                ov = std::min(r.right, ref.right) - std::max(r.left, ref.left);
                break;
            default:
                break;
        }
        if (!ok) continue;
        double score = std::max(primary, 0.0) + (ov > 0 ? 0.0 : -ov * 2.0);
        if (!best || score < bestScore - 4) {
            best = c;
            bestScore = score;
        }
    }
    return best;
}

// Monocle: previous / next in order
Node* MonocleNeighbor(Workspace* ws, Node* cur, Dir d, bool wrap) {
    auto& L = ws->root->children;
    if (L.empty()) return nullptr;
    long i = cur ? (long)IndexOf(ws->root, cur) : 0;
    if (i < 0 || i >= (long)L.size()) i = 0;
    long j = (d == Dir::Left || d == Dir::Up) ? i - 1 : i + 1;
    if (wrap) j = ((j % (long)L.size()) + (long)L.size()) % (long)L.size();
    if (j < 0 || j >= (long)L.size() || L[j] == cur) return nullptr;
    return L[j];
}

void FocusDirection(Dir d) {
    if (d == Dir::None) return;
    Workspace* ws = FocusedWs();
    if (!ws || !ws->mon) return;
    Node* cur = FocusedNode();
    bool floatMode = cur && cur->state == State::Floating;
    if (ws->layout == Layout::Monocle && !floatMode) {
        if (Node* nb = MonocleNeighbor(ws, cur, d, true)) {
            FocusNode(nb);
            RaiseWin(nb->hwnd);
        }
        return;
    }
    RECT ref;
    if (cur) {
        ref = floatMode ? VisibleRect(cur->hwnd) : cur->rect;
    } else {
        RECT w = ws->mon->work;
        int cx = (w.left + w.right) / 2, cy = (w.top + w.bottom) / 2;
        ref = RECT{cx, cy, cx, cy};
    }
    if (Node* best = FindInDirection(ws, cur, ref, d, floatMode)) {
        FocusNode(best);
        return;
    }
    Monitor* m = MonitorInDir(ws->mon, d);
    if (m && m->active) FocusWsContent(m->active);
}

// ============================================================================
// Resize / direction
// ============================================================================

void ApplyResize(Node* p, Node* c, double delta) {
    const double minS = 0.05;
    size_t k = p->children.size();
    if (k < 2) return;
    double maxS = 1.0 - minS * (double)(k - 1);
    double ns = std::clamp(c->size + delta, minS, maxS);
    double actual = ns - c->size;
    if (std::fabs(actual) < 1e-6) return;
    double others = 1.0 - c->size;
    for (Node* s : p->children) {
        if (s == c) continue;
        s->size -= actual * (others > 0 ? s->size / others
                                        : 1.0 / (double)(k - 1));
        if (s->size < minS) s->size = minS;
    }
    c->size = ns;
    NormalizeSizes(p);
}

void ResizeTilingPx(Node* n, Axis axis, double deltaPx) {
    Workspace* ws = n->ws;
    if (ws->layout == Layout::Master) {
        auto& L = ws->root->children;
        if (L.size() < 2) return;
        RECT r = ws->root->rect;
        bool horiz = RW(r) >= RH(r);
        if ((axis == Axis::H) != horiz) return;
        double ext = horiz ? RW(r) : RH(r);
        if (ext <= 0) return;
        double d = deltaPx / ext;
        if (L[0] != n) d = -d;
        ws->masterRatio = std::clamp(ws->masterRatio + d, 0.1, 0.9);
        return;
    }
    if (IsAutoLayout(ws)) return;
    Node* c = n;
    while (c->parent &&
           !(c->parent->axis == axis && c->parent->children.size() > 1))
        c = c->parent;
    if (!c->parent) return;
    Node* p = c->parent;
    int pext = axis == Axis::H ? RW(p->rect) : RH(p->rect);
    if (pext <= 0) return;
    ApplyResize(p, c, deltaPx / pext);
}

void CmdResize(Node* n, Axis axis, std::wstring v) {
    if (!n || !n->ws->mon) return;
    v = Lower(Trim(v));
    if (v.empty()) return;
    bool rel = v[0] == L'+' || v[0] == L'-';
    double num = wcstod(v.c_str(), nullptr);
    RECT wa = n->ws->mon->work;
    int monExt = axis == Axis::H ? RW(wa) : RH(wa);
    double px = (v.find(L'%') != std::wstring::npos) ? num / 100.0 * monExt
                                                       : num;
    if (n->state == State::Floating) {
        RECT r = VisibleRect(n->hwnd);
        int ext = axis == Axis::H ? RW(r) : RH(r);
        int ne = std::max(50, (int)(rel ? ext + px : px));
        if (axis == Axis::H) r.right = r.left + ne;
        else r.bottom = r.top + ne;
        n->floatRect = r;
        MoveWin(n->hwnd, r);
        return;
    }
    if (n->state != State::Tiling) return;
    if (IsAutoLayout(n->ws)) {
        int ext = axis == Axis::H ? RW(n->rect) : RH(n->rect);
        ResizeTilingPx(n, axis, rel ? px : px - ext);
        LayoutWs(n->ws);
        return;
    }
    Node* c = n;
    while (c->parent &&
           !(c->parent->axis == axis && c->parent->children.size() > 1))
        c = c->parent;
    if (!c->parent) return;
    int cext = axis == Axis::H ? RW(c->rect) : RH(c->rect);
    ResizeTilingPx(n, axis, rel ? px : px - cext);
    LayoutWs(n->ws);
}

void CmdTilingDirection(Node* n, int mode /* -1 toggle, 0 H, 1 V */) {
    Workspace* ws = n ? n->ws : FocusedWs();
    if (!ws) return;
    if (ws->layout == Layout::Columns || ws->layout == Layout::Rows) {
        Layout to = mode < 0 ? (ws->layout == Layout::Columns ? Layout::Rows
                                                              : Layout::Columns)
                             : (mode == 0 ? Layout::Columns : Layout::Rows);
        ApplyLayout(ws, to);
        return;
    }
    if (ws->layout != Layout::Tree) return;
    if (!n || n->state != State::Tiling || !n->parent) {
        ws->root->axis = mode < 0 ? Flip(ws->root->axis)
                                  : (mode == 0 ? Axis::H : Axis::V);
        Normalize(ws->root);
        LayoutWs(ws);
        return;
    }
    Node* p = n->parent;
    Axis target = mode < 0 ? Flip(p->axis) : (mode == 0 ? Axis::H : Axis::V);
    if (p->axis == target) return;
    if (p->children.size() == 1) {
        p->axis = target;
    } else {
        Node* s = NewSplit(target);
        size_t i = IndexOf(p, n);
        s->size = n->size;
        s->parent = p;
        p->children[i] = s;
        n->parent = s;
        n->size = 1.0;
        s->children.push_back(n);
    }
    Normalize(ws->root);
    LayoutWs(ws);
}

// ============================================================================
// Pause / exit / reload
// ============================================================================

void TogglePause() {
    StopDrag(true);
    EndSlide();
    if (g_msHwnd) {
        nativeDue=0;
        g_msHwnd=nullptr;
    }
    if (g_exited) {
        g_exited = false;
        g_paused = false;
        RemovePropW(g_hwnd,L"GlazePaused");
        ManageExisting();
        return;
    }
    ClearClose(); TickMotion(true);
    g_paused = !g_paused;
    if (g_paused) SetPropW(g_hwnd,L"GlazePaused",(HANDLE)1);
    else RemovePropW(g_hwnd,L"GlazePaused");
    SyncTaskbar();
    if (!g_paused) {
        Sweep();
        ManageExisting();
    }
    UpdateBorders();
}

void ExitWm() {
    EndSlide();
    UnmanageAll();
    g_paused = true;
    g_exited = true;
    SetPropW(g_hwnd,L"GlazePaused",(HANDLE)1);
}

// Reconcile live and hidden workspaces after a binding or topology change.
void RebindWorkspaces() {
    for (auto& w : g_wss) {
        if (!w->mon || w->bind < 0 || w->bind >= (int)g_mons.size()) continue;
        Monitor* dst = g_mons[w->bind].get();
        if (dst == w->mon) continue;
        if (IsDisplayed(w.get())) {
            ShowWsOn(w.get(), dst);
        } else {
            for (Node* n : g_wins)
                if (n->ws == w.get() && n->hasFloatRect)
                    TranslateFloat(n, w->mon, dst);
            w->mon = dst;
        }
    }
}

// Keep live trees for surviving IDs. Retire removed IDs only after moving
// their windows to the visible workspace on the same display.
void SyncWorkspaceLists() {
    if (g_mons.empty()) return;
    auto previous=std::move(g_wss);
    g_wss.clear();
    for (auto& c:S.workspaces) {
        auto it=std::find_if(previous.begin(),previous.end(),
            [&](auto& w){return w && w->name==c.name;});
        if (it==previous.end()) NewWorkspace(c.name,c.bind,c.layout);
        else {
            (*it)->bind=c.bind;
            g_wss.push_back(std::move(*it));
        }
    }
    for (int i=0;i<(int)g_mons.size();++i) {
        if (std::any_of(g_wss.begin(),g_wss.end(),[i](auto& w){return w->bind==i;}))
            continue;
        int id=1;
        while (FindWs(std::to_wstring(id))) ++id;
        auto name=std::to_wstring(id);
        auto it=std::find_if(previous.begin(),previous.end(),
            [&](auto& w){return w && w->name==name;});
        if (it==previous.end()) NewWorkspace(name,i);
        else {
            (*it)->bind=i;
            g_wss.push_back(std::move(*it));
        }
    }
    std::vector<Workspace*> selected(g_mons.size(),nullptr);
    for (auto& w:g_wss) {
        int i=w->bind;
        if (i<0 || i>=(int)g_mons.size()) continue;
        auto* dst=g_mons[i].get();
        if (!selected[i] || dst->active==w.get()) selected[i]=w.get();
        if (w->mon && w->mon!=dst)
            for (Node* n:g_wins)
                if (n->ws==w.get()) TranslateFloat(n,w->mon,dst);
        w->mon=dst;
        if (w->layout==Layout::Tree && w->root->children.empty())
            w->root->axis=AxisFor(dst);
    }
    for (size_t i=0;i<g_mons.size();++i) g_mons[i]->active=selected[i];
    for (auto& w:previous) {
        if (!w) continue;
        Workspace* dst=w->mon ? w->mon->active : selected.front();
        for (auto* n:g_wins)
            if (n->ws==w.get()) MoveNodeToWs(n,dst,Dir::None,false);
        if (g_lastWs==w.get()) g_lastWs=dst;
        if (g_recentWs==w.get()) g_recentWs=nullptr;
        if (g_focusCheckWs==w.get()) g_focusCheckWs=nullptr;
        DeleteSplits(w->root);
        delete w->root;
    }
    for (Node* n:g_wins) {
        if (IsDisplayed(n->ws)) ShowNode(n);
        else HideNode(n);
    }
    if (!IsDisplayed(g_lastWs)) g_lastWs=selected.front();
}

// windowMode changed while running: tiled windows float where they are, or floating ones are tiled again
// (dialogs, fixed-size and utility windows keep floating either way).
void ApplyWindowMode() {
    std::vector<Node*> nodes(g_wins.begin(), g_wins.end());
    for (Node* n : nodes) {
        if (!NodeAlive(n)) continue;
        bool keepsFloating = n->fixedSize || n->centerOnOpen || n->utilityDrag;
        if (n->state == State::Minimized) {
            if (!keepsFloating && n->prevState != State::Fullscreen) n->prevState = S.floatAll ? State::Floating : State::Tiling;
        } else if (S.floatAll && n->state == State::Tiling) {
            if (!n->hiddenByWm) {
                n->floatRect = VisibleRect(n->hwnd);
                n->hasFloatRect = true;
            }
            SetState(n, State::Floating, false);
        } else if (!S.floatAll && n->state == State::Floating && !keepsFloating) {
            SetState(n, State::Tiling);
        }
    }
    UpdateBorders();
}

void ReloadConfig() {
    StopDrag(true);
    EndSlide();
    for (auto* n:g_wins) n->preview.reset();
    LoadSettings();
    SyncWorkspaceLists();
    if (g_hwnd) {
        KillTimer(g_hwnd, TIMER_FFC);
        if (S.focusFollowsCursor) SetTimer(g_hwnd, TIMER_FFC, 100, nullptr);
    }
    RebuildKeyTable();
    if (!g_paused) RedrawAll();
    UpdateBorders();
}

// ============================================================================
// Commands
// ============================================================================

bool Has(const std::vector<std::wstring>& t, const wchar_t* f) {
    for (auto& s : t)
        if (Lower(s) == f) return true;
    return false;
}

std::wstring Arg(const std::vector<std::wstring>& t, const wchar_t* f) {
    for (size_t i = 0; i + 1 < t.size(); i++)
        if (Lower(t[i]) == f) return t[i + 1];
    return L"";
}

void ShellExec(const std::wstring& rest) {
    std::wstring r = Trim(rest), file, params;
    if (r.empty()) return;
    if (r[0] == L'"') {
        size_t e = r.find(L'"', 1);
        file = r.substr(1, e == std::wstring::npos ? std::wstring::npos
                                                   : e - 1);
        if (e != std::wstring::npos) params = Trim(r.substr(e + 1));
    } else {
        size_t sp = r.find_first_of(L" \t");
        file = r.substr(0, sp);
        if (sp != std::wstring::npos) params = Trim(r.substr(sp));
    }
    ShellOpenQuietly(file.c_str(), params.empty() ? nullptr : params.c_str());
}

// The parking workspace never participates in monitor selection or normal focus.
void ParkScratch(Node* n) {
    Workspace* src=n->ws;
    if (src==&parking) return;
    bool displayed=IsDisplayed(src);
    n->animStart=0;
    n->checkCenterAt=0;
    n->preview.reset();
    DetachTiling(n);
    RemoveFocus(n);
    n->state=State::Floating;
    n->maximized=false;
    n->ws=&parking;
    HideNode(n);
    if(displayed) {
        MotionScope motion;
        LayoutWs(src);
        ScheduleFocusCheck(src);
    }
    UpdateBorders();
}

void RestoreScratch() {
    Node* n=FindNode(pad.hwnd);
    if(!n) { pad={}; return; }
    Workspace* dst=FindWs(pad.home);
    if(!dst) dst=FocusedWs();
    if(!dst) return;
    Workspace* src=n->ws;
    DetachTiling(n);
    RemoveFocus(n);
    n->preview.reset();
    n->animStart=0;
    n->ws=dst;
    n->state=pad.state;
    n->prevState=pad.previous;
    n->maximized=false;
    n->floatRect=pad.rect;
    n->hasFloatRect=pad.hasRect;
    if(n->state==State::Tiling) {
        Node* sibling=FindNode(pad.neighbor);
        if(sibling && sibling!=n && sibling->ws==dst && sibling->parent &&
           sibling->state==State::Tiling && dst->layout==pad.layout) {
            Node* p=sibling->parent;
            if(dst->layout==Layout::Tree && p->axis!=pad.axis) {
                Node* pair=NewSplit(pad.axis);
                pair->size=sibling->size;
                pair->parent=p;
                p->children[IndexOf(p,sibling)]=pair;
                InsertChild(pair,sibling,0);
                p=pair;
            }
            InsertChild(p,n,IndexOf(p,sibling)+(pad.after?1:0));
            if(p->children.size()>1 && pad.share>0 && pad.share<1) {
                double factor=(1-pad.share)/(1-n->size);
                for(auto* c:p->children) if(c!=n) c->size*=factor;
                n->size=pad.share;
            }
        } else InsertChild(dst->root,n,std::min(pad.index,dst->root->children.size()));
        Normalize(dst->root);
    }
    pad={};
    TouchFocus(n);
    MotionScope motion;
    if(src!=dst && IsDisplayed(src)) LayoutWs(src);
    if(IsDisplayed(dst)) {
        ShowNode(n);
        if(IsIconic(n->hwnd)) ShowWindowAsync(n->hwnd,SW_RESTORE);
        if(n->state==State::Floating) {
            CenterFloat(n,dst->mon,false);
            MoveWin(n->hwnd,n->floatRect);
        }
        LayoutWs(dst);
        FocusNode(n);
    } else HideNode(n);
    UpdateBorders();
}

void ScratchCommand(const std::wstring& cmd,Node* active) {
    if(g_msHwnd) return;
    StopDrag(true);
    EndSlide();
    TickMotion(true);
    if(cmd==L"scratch-restore") { RestoreScratch(); return; }
    Node* n=FindNode(pad.hwnd);
    if(cmd==L"scratch-send") {
        if(!active || !NodeAlive(active) || active->hiddenByWm || active->utilityDrag ||
           active->maximized || IsZoomed(active->hwnd) || NativeFullscreen(active->hwnd) ||
           (active->state!=State::Tiling && active->state!=State::Floating)) return;
        if(n!=active) {
            if(n) RestoreScratch();
            if(pad.hwnd || !NodeAlive(active)) return;
            pad.hwnd=active->hwnd;
            pad.home=active->ws->name;
            pad.layout=active->ws->layout;
            pad.state=active->state;
            pad.previous=active->prevState;
            pad.rect=active->state==State::Floating?VisibleRect(active->hwnd):active->floatRect;
            pad.hasRect=active->hasFloatRect || active->state==State::Floating;
            if(auto* p=active->parent) {
                pad.index=IndexOf(p,active);
                pad.share=active->size;
                pad.axis=p->axis;
                pad.after=pad.index>0;
                if(p->children.size()>1)
                    pad.neighbor=p->children[pad.after?pad.index-1:1]->hwnd;
            }
        }
        ParkScratch(active);
        return;
    }
    if(!n) return;
    POINT pt{};
    if(!GetCursorPos(&pt)) return;
    Monitor* m=MonFromPt(pt);
    if(!m || !m->active) return;
    if(n->ws==m->active && !n->hiddenByWm && !IsIconic(n->hwnd)) {
        ParkScratch(n);
        return;
    }
    if(n->ws!=&parking) ParkScratch(n);
    n->ws=m->active;
    n->state=State::Floating;
    CenterFloat(n,m,true);
    MoveWin(n->hwnd,n->floatRect);
    ShowNode(n);
    if(IsIconic(n->hwnd)) ShowWindowAsync(n->hwnd,SW_RESTORE);
    RaiseWin(n->hwnd);
    FocusNode(n);
}

void ExecOne(const std::wstring& raw, Node* subj) {
    auto t = Tokenize(raw);
    if (t.empty()) return;
    std::wstring c = Lower(t[0]);

    if (c == L"wm-toggle-pause") {
        TogglePause();
        return;
    }
    if (g_paused) return;

    Node* n = subj ? subj : FocusedNode();
    if(c==L"scratch-send" || c==L"scratch-toggle" || c==L"scratch-restore") {
        ScratchCommand(c,n);
        return;
    }
    if(n && n->ws==&parking) return;

    if (c == L"focus") {
        if (Has(t, L"--direction"))
            FocusDirection(ParseDir(Arg(t, L"--direction")));
        else if (Has(t, L"--workspace"))
            CmdFocusWorkspace(FindWs(Arg(t, L"--workspace")));
        else if (Has(t, L"--next-workspace"))
            CmdFocusWorkspace(WsRelative(FocusedWs(), 1, false));
        else if (Has(t, L"--prev-workspace"))
            CmdFocusWorkspace(WsRelative(FocusedWs(), -1, false));
        else if (Has(t, L"--next-active-workspace"))
            CmdFocusWorkspace(WsRelative(FocusedWs(), 1, true));
        else if (Has(t, L"--prev-active-workspace"))
            CmdFocusWorkspace(WsRelative(FocusedWs(), -1, true));
        else if (Has(t, L"--recent-workspace"))
            CmdFocusWorkspace(g_recentWs);
        else if (Has(t, L"--monitor")) {
            int i = _wtoi(Arg(t, L"--monitor").c_str());
            if (i >= 0 && i < (int)g_mons.size() && g_mons[i]->active)
                FocusWsContent(g_mons[i]->active);
        }
    } else if (c == L"move") {
        if (!n) return;
        if (Has(t, L"--direction")) {
            CmdMoveDirection(n, ParseDir(Arg(t, L"--direction")));
        } else {
            Workspace* dst = nullptr;
            if (Has(t, L"--workspace")) dst = FindWs(Arg(t, L"--workspace"));
            else if (Has(t, L"--next-workspace"))
                dst = WsRelative(n->ws, 1, false);
            else if (Has(t, L"--prev-workspace"))
                dst = WsRelative(n->ws, -1, false);
            if (!dst || dst == n->ws) return;
            bool wasFocused = !subj && n == FocusedNode();
            Workspace* src = n->ws;
            MoveNodeToWs(n, dst, Dir::None, false);
            if (wasFocused && IsDisplayed(src) && !IsDisplayed(dst))
                FocusWsContent(src);
        }
    } else if (c == L"move-workspace") {
        CmdMoveWorkspace(ParseDir(Arg(t, L"--direction")));
    } else if (c == L"resize") {
        if (Has(t, L"--width")) CmdResize(n, Axis::H, Arg(t, L"--width"));
        if (Has(t, L"--height")) CmdResize(n, Axis::V, Arg(t, L"--height"));
    } else if (c == L"set-floating") {
        if (n) SetState(n, State::Floating, Has(t, L"--centered"));
    } else if (c == L"set-tiling") {
        if (n) SetState(n, State::Tiling, false, true);
    } else if (c == L"set-fullscreen") {
        if (n) SetState(n, State::Fullscreen);
    } else if (c == L"set-minimized") {
        if (n) {
            Workspace* ws = n->ws;
            SetState(n, State::Minimized);
            if (!subj) FocusWsContent(ws);
        }
    } else if (c == L"toggle-floating") {
        if (!n) return;
        if (n->state == State::Floating) SetState(n, State::Tiling, false, true);
        else SetState(n, State::Floating, Has(t, L"--centered"));
    } else if (c == L"toggle-tiling") {
        if (!n) return;
        if (n->state == State::Tiling)
            SetState(n, State::Floating, Has(t, L"--centered"));
        else SetState(n, State::Tiling, false, true);
    } else if (c == L"toggle-fullscreen") {
        if (!n) return;
        if (n->state == State::Fullscreen) {
            if (n->maximized) ShowWindowAsync(n->hwnd, SW_SHOWNOACTIVATE);
            SetState(n, RestoreFromFullscreen(n));
        } else {
            SetState(n, State::Fullscreen);
        }
    } else if (c == L"toggle-minimized") {
        if (!n) return;
        if (n->state == State::Minimized) {
            SetState(n, RestoreFromMinimized(n));
        } else {
            Workspace* ws = n->ws;
            SetState(n, State::Minimized);
            if (!subj) FocusWsContent(ws);
        }
    } else if (c == L"toggle-tiling-direction") {
        CmdTilingDirection(n, -1);
    } else if (c == L"set-tiling-direction") {
        std::wstring a = t.size() > 1 ? Lower(t[1]) : L"";
        if (a == L"--direction" && t.size() > 2) a = Lower(t[2]);
        if (a == L"horizontal") CmdTilingDirection(n, 0);
        else if (a == L"vertical") CmdTilingDirection(n, 1);
    } else if (c == L"wm-cycle-focus") {
        Workspace* ws = FocusedWs();
        if (!ws) return;
        bool wantFloat = !(n && n->state == State::Floating);
        for (Node* f : ws->focus)
            if (wantFloat ? f->state == State::Floating
                          : f->state == State::Tiling) {
                FocusNode(f);
                return;
            }
    } else if (c == L"close") {
        if (n) { CaptureClose(n->hwnd); PostMessageW(n->hwnd, WM_CLOSE, 0, 0); }
    } else if (c == L"shell-exec") {
        size_t pos = Lower(raw).find(L"shell-exec");
        ShellExec(raw.substr(pos + 10));
    } else if (c == L"wm-redraw") {
        RedrawAll();
    } else if (c == L"wm-exit") {
        ExitWm();
    } else if (c == L"wm-reload-config") {
        ReloadConfig();
    } else if (c == L"set-layout" || c == L"cycle-layout") {
        Workspace* ws = n ? n->ws : FocusedWs();
        if (!ws) return;
        Layout to;
        if (c == L"set-layout") {
            std::wstring a = t.size() > 1 ? t[1] : L"";
            if (Lower(a) == L"--name" && t.size() > 2) a = t[2];
            to = ParseLayout(a);
        } else {
            to = (Layout)(((int)ws->layout + 1) % 7);
        }
        ApplyLayout(ws, to);
        Wh_SetIntValue((L"layout-"+ws->name).c_str(),int(to));
        UpdateBorders();
    } else if (c == L"ignore") {
        if (n) {
            HWND h = n->hwnd;
            g_ignored.push_back(h);
            Unmanage(h);
        }
    } else {
        Wh_Log(L"Unknown command: %s", raw.c_str());
    }
}

void ExecCommandString(const std::wstring& s, Node* subj) {
    for (auto& part : SplitOutsideQuotes(s, L';')) {
        std::wstring p = Trim(part);
        if (p.empty()) continue;
        if (subj && !NodeAlive(subj)) return;
        ExecOne(p, subj);
    }
}

// ============================================================================
// Monitors
// ============================================================================

BOOL CALLBACK EnumMonProc(HMONITOR hm, HDC, LPRECT, LPARAM lp) {
    auto* out = reinterpret_cast<std::vector<Monitor>*>(lp);
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(hm, &mi)) return TRUE;
    Monitor m;
    m.device = mi.szDevice;
    DEVMODEW mode{};
    mode.dmSize=sizeof(mode);
    if (EnumDisplaySettingsW(mi.szDevice,ENUM_CURRENT_SETTINGS,&mode) && mode.dmDisplayFrequency>1)
        m.hz=mode.dmDisplayFrequency;
    m.h = hm;
    m.rc = mi.rcMonitor;
    m.work = mi.rcWork;
    if(dotsHeight) {
        // Only reclaim the strip occupied by a hidden shell taskbar on this display.
        for(auto cls:{L"Shell_TrayWnd",L"Shell_SecondaryTrayWnd"}){
            HWND tray=nullptr;
            while((tray=FindWindowExW(nullptr,tray,cls,nullptr))){
                RECT r{};
                if(IsWindowVisible(tray) || !GetWindowRect(tray,&r) ||
                    MonitorFromWindow(tray,MONITOR_DEFAULTTONULL)!=hm)continue;
                if(r.top==m.work.bottom && r.bottom>=m.rc.bottom)m.work.bottom=m.rc.bottom;
                if(r.bottom==m.work.top && r.top<=m.rc.top)m.work.top=m.rc.top;
            }
        }
        m.work.top=std::max<LONG>(m.work.top,m.rc.top+dotsHeight);
    }
    UINT dx = 96, dy = 96;
    if (FAILED(GetDpiForMonitor(hm, MDT_EFFECTIVE_DPI, &dx, &dy))) dx = 96;
    m.dpi = dx;
    m.landscape = RW(m.rc) >= RH(m.rc);
    out->push_back(m);
    return TRUE;
}

std::vector<Monitor> EnumMonitorsList() {
    std::vector<Monitor> list;
    EnumDisplayMonitors(nullptr, nullptr, EnumMonProc, (LPARAM)&list);
    return list;
}

void SortMonitors() {
    std::stable_sort(g_mons.begin(), g_mons.end(),
                     [](const std::unique_ptr<Monitor>& a,
                        const std::unique_ptr<Monitor>& b) {
                         if (a->rc.left != b->rc.left)
                             return a->rc.left < b->rc.left;
                         return a->rc.top < b->rc.top;
                     });
}

void RefreshMonitors() {
    StopDrag(true);
    EndSlide();
    for (auto* n:g_wins) n->preview.reset();
    auto list = EnumMonitorsList();
    if (list.empty()) return;
    for (auto& m : g_mons) m->alive = false;
    for (auto& info : list) {
        Monitor* found = nullptr;
        for (auto& m : g_mons)
            if (m->device == info.device) found = m.get();
        if (found) {
            bool wasLand = found->landscape;
            found->h = info.h;
            if (!EqualRect(&found->rc,&info.rc))
                for (auto& w : g_wss)
                    if (w->mon == found)
                        for (auto& cuts : w->cuts) cuts.clear();
            found->rc = info.rc;
            found->work = info.work;
            found->dpi = info.dpi;
            found->hz=info.hz;
            found->landscape = info.landscape;
            found->alive = true;
            if (wasLand != found->landscape)
                for (auto& w : g_wss)
                    if (w->mon == found && w->layout == Layout::Tree) {
                        w->root->axis = AxisFor(found);
                        Normalize(w->root);
                    }
        } else {
            auto nm = std::make_unique<Monitor>(info);
            nm->active = nullptr;
            nm->alive = true;
            g_mons.push_back(std::move(nm));
        }
    }
    Monitor* fallback = nullptr;
    for (auto& m : g_mons)
        if (m->alive) {
            fallback = m.get();
            break;
        }
    for (auto& m : g_mons) {
        if (m->alive) continue;
        for (auto& w : g_wss) {
            if (w->mon != m.get()) continue;
            w->mon = nullptr;
            if (HasWindows(w.get())) {
                for (Node* n : g_wins)
                    if (n->ws == w.get()) HideNode(n);
                w->mon = fallback;
            }
        }
        m->active = nullptr;
    }
    g_mons.erase(std::remove_if(g_mons.begin(), g_mons.end(),
                                [](const std::unique_ptr<Monitor>& m) {
                                    return !m->alive;
                                }),
                 g_mons.end());
    SortMonitors();
    RebindWorkspaces();
    for (auto& m : g_mons)
        if (!m->active || m->active->mon != m.get()) {
            m->active = nullptr;
            ShowWsOn(FreeWorkspaceFor(m.get(), nullptr), m.get());
        }
    if (!g_exited) RedrawAll();
}

void InitWorld() {
    g_mons.clear();
    for (auto& info : EnumMonitorsList())
        g_mons.push_back(std::make_unique<Monitor>(info));
    SortMonitors();
    g_wss.clear();
    for (auto& c : S.workspaces) NewWorkspace(c.name, c.bind, c.layout);
    for (auto& m : g_mons) {
        Workspace* w = FreeWorkspaceFor(m.get(), nullptr);
        w->mon = m.get();
        m->active = w;
        if (w->layout == Layout::Tree) w->root->axis = AxisFor(m.get());
    }
    POINT pt;
    GetCursorPos(&pt);
    if (Monitor* m = MonFromPt(pt)) g_lastWs = m->active;
    ManageExisting();
}

// ============================================================================
// Events
// ============================================================================

void OnForeground(HWND h) {
    Node* n = FindNode(h);
    if (!n && TryManage(h, false)) n = FindNode(h);
    if (n && !n->hiddenByWm && IsDisplayed(n->ws)) {
        TouchFocus(n);
        g_lastWs = n->ws;
    } else if (!slide.outgoing && !n && h && IsShellWnd(h)) {
        POINT pt;
        GetCursorPos(&pt);
        if (Monitor* m = MonFromPt(pt)) g_lastWs = m->active;
    }
    UpdateBorders();
}

// Native border drags keep control of the active HWND. Lay out its
// neighbours each tick and reconcile the active frame when Windows exits.
void DragDivider(Node*,bool,bool,int);
RECT nativeLast{};
bool nativeResized=false;
void NativeFrame() {
    Node* n=FindNode(g_msHwnd);
    if (!n || g_paused || n->hiddenByWm || n->state!=State::Tiling ||
        IsZoomed(g_msHwnd) || !IsDisplayed(n->ws)) return;
    RECT r=VisibleRect(g_msHwnd);
    int dw=RW(r)-RW(nativeLast), dh=RH(r)-RH(nativeLast);
    if (!dw && !dh) return;
    if (!nativeResized && abs(dw)<=2 && abs(dh)<=2) return;
    bool left=abs(r.left-nativeLast.left)>abs(r.right-nativeLast.right);
    bool top=abs(r.top-nativeLast.top)>abs(r.bottom-nativeLast.bottom);
    nativeLast=r;
    nativeResized=true;
    if (dw) DragDivider(n,false,left,left?-dw:dw);
    if (dh) DragDivider(n,true,top,top?-dh:dh);
    LayoutWs(n->ws);
}

void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD ev, HWND h, LONG idObj,
                           LONG idChild, DWORD, DWORD) {
    if (!h || idObj != OBJID_WINDOW || idChild != CHILDID_SELF) return;
    static std::set<HWND> clipping;
    if (ev == EVENT_OBJECT_HIDE || ev == EVENT_OBJECT_DESTROY) {
        if (clipping.erase(h))
            if (HWND ui = refreshTarget.load()) PostMessageW(ui, WM_CAPTURE_OVERLAY, (WPARAM)h, FALSE);
    } else if ((ev == EVENT_SYSTEM_FOREGROUND || ev == EVENT_OBJECT_SHOW ||
                ev == EVENT_OBJECT_UNCLOAKED) && GetAncestor(h, GA_ROOT) == h) {
        if (ev == EVENT_SYSTEM_FOREGROUND && IsStartHost(h)) {
            if (HWND ui = refreshTarget.load()) PostMessageW(ui, WM_REDIRECT_START, (WPARAM)h, 0);
            return;
        }
        if (CaptureOverlay(h)) {
            clipping.insert(h);
            if (HWND ui = refreshTarget.load()) PostMessageW(ui, WM_CAPTURE_OVERLAY, (WPARAM)h, TRUE);
            return;
        }
    }
    if (ev == EVENT_SYSTEM_FOREGROUND || ev == EVENT_SYSTEM_MINIMIZESTART ||
        ev == EVENT_SYSTEM_MINIMIZEEND || ev == EVENT_OBJECT_SHOW ||
        ev == EVENT_OBJECT_HIDE || ev == EVENT_OBJECT_DESTROY ||
        (ev == EVENT_OBJECT_LOCATIONCHANGE && h == GetForegroundWindow()))
        RequestRefresh(WindowsChanged);
    if (ev==EVENT_OBJECT_DESTROY) ForgetPending(h);
    if (h==pad.hwnd && ev!=EVENT_OBJECT_DESTROY) {
        auto* parked=FindNode(h);
        if(parked && parked->ws==&parking) {
            if((ev==EVENT_OBJECT_SHOW || ev==EVENT_OBJECT_UNCLOAKED) && IsWindowVisible(h))
                ParkWindow(h, parked->state == State::Minimized);
            return;
        }
    }
    if (g_paused) return;
    if ((ev==EVENT_OBJECT_LOCATIONCHANGE || ev==EVENT_SYSTEM_FOREGROUND ||
         ev==EVENT_OBJECT_SHOW || ev==EVENT_SYSTEM_MINIMIZEEND) &&
        FindNode(h) && LeaveFullscreenAlone(h)) return;
    switch (ev) {
        case EVENT_OBJECT_SHOW:
        case EVENT_OBJECT_UNCLOAKED: {
            Node* n = FindNode(h);
            if (!n) {
                TryManage(h, false);
            } else if (n->hiddenByWm && GetTickCount() - n->visTick > 400 &&
                       IsWindowVisible(h)) {
                // The app showed a window of a hidden workspace again (or our own hide/show requests arrived late
                // during quick switches). A window never moves to another workspace by itself: if the user brought
                // it up (it is in front), its workspace is shown; otherwise it is hidden again.
                if (GetForegroundWindow() == h && !slide.outgoing) FocusNode(n);
                else {
                    n->visTick = GetTickCount();
                    TransitionsOff(h, 0);
                    ParkWindow(h, n->state == State::Minimized);
                }
            }
            break;
        }
        case EVENT_OBJECT_DESTROY:
            Unmanage(h);
            g_ignored.erase(
                std::remove(g_ignored.begin(), g_ignored.end(), h),
                g_ignored.end());
            break;
        case EVENT_OBJECT_HIDE: {
            Node* n = FindNode(h);
            if (!n || n->hiddenByWm) break;
            // A hide of ours that a busy app applied late (we already showed it again) is not the app closing it.
            if (GetTickCount() - n->visTick < 2500) break;
            if (IsWindowVisible(h)) break;
            Unmanage(h);
            break;
        }
        case EVENT_SYSTEM_FOREGROUND:
            OnForeground(h);
            break;
        case EVENT_SYSTEM_MINIMIZESTART: {
            Node* n = FindNode(h);
            if (!n || n->hiddenByWm || n->state == State::Minimized) break;
            Workspace* ws = n->ws;
            bool top = !ws->focus.empty() && ws->focus[0] == n;
            DetachTiling(n);
            n->prevState = n->state;
            n->state = State::Minimized;
            LayoutWs(ws);
            if (top) ScheduleFocusCheck(ws);
            break;
        }
        case EVENT_SYSTEM_MINIMIZEEND: {
            Node* n = FindNode(h);
            if (n && S.floatAll && n->state==State::Floating) {
                RememberNormalFloat(n);
                break;
            }
            if (!n || n->state != State::Minimized) break;
            State to = RestoreFromMinimized(n);
            if (to == State::Fullscreen && n->maximized && !IsZoomed(h)) {
                n->maximized = false;
                to = State::Tiling;
            }
            SetState(n, to, false, false, true);
            if (!IsDisplayed(n->ws)) FocusNode(n);
            break;
        }
        case EVENT_SYSTEM_MOVESIZESTART:
            if (auto* moving=FindNode(h)) {
                moving->checkCenterAt=0;
                if (auto* moving=FindNode(h)) moving->animStart=0;
                g_msHwnd = h;
                nativeLast = g_msStart = VisibleRect(h);
                nativeResized = false;
                nativeDue=FrameNow();
            }
            break;
        case EVENT_SYSTEM_MOVESIZEEND: {
            Node* n = FindNode(h);
            if (h != g_msHwnd) break;
        nativeDue=0;
            NativeFrame();
            g_msHwnd = nullptr;
            if (!n) break;
            if (nativeResized && n->state==State::Tiling) {
                LayoutWs(n->ws);
                break;
            }
            RECT e = VisibleRect(h);
            if (n->state == State::Floating) {
                n->floatRect = e;
                n->hasFloatRect = true;
                Monitor* m = MonFromHwnd(h);
                if (m && m != n->ws->mon && m->active)
                    MoveNodeToWs(n, m->active, Dir::None, true);
                break;
            }
            if (n->state != State::Tiling) break;
            int dw = RW(e) - RW(g_msStart), dh = RH(e) - RH(g_msStart);
            if (abs(dw) > 4 || abs(dh) > 4) {
                if (abs(dw) > 4) ResizeTilingPx(n, Axis::H, RW(e) - RW(n->rect));
                if (abs(dh) > 4) ResizeTilingPx(n, Axis::V, RH(e) - RH(n->rect));
                LayoutWs(n->ws);
                break;
            }
            POINT pt;
            GetCursorPos(&pt);
            Node* target = nullptr;
            for (Node* w : g_wins)
                if (w != n && w->state == State::Tiling && !w->hiddenByWm &&
                    IsDisplayed(w->ws) && PtInRect(&w->rect, pt))
                    target = w;
            Workspace* src = n->ws;
            if (target) {
                if (target->ws == n->ws) {
                    SwapNodes(n, target);
                } else {
                    MoveNodeToWs(n, target->ws, Dir::None, false);
                    if (n->parent && target->parent) {
                        Node* p = n->parent;
                        RemoveChild(n);
                        CollapseUp(p);
                        Normalize(target->ws->root);
                        InsertChild(target->parent, n,
                                    IndexOf(target->parent, target) + 1);
                        Normalize(target->ws->root);
                    }
                }
            } else {
                Monitor* m = MonFromPt(pt);
                if (m && m->active && m->active != n->ws)
                    MoveNodeToWs(n, m->active, Dir::None, false);
            }
        MotionScope motion(S.swapMs,&S.swapCurve);
            LayoutWs(src);
            LayoutWs(n->ws);
            UpdateBorders();
            break;
        }
        case EVENT_OBJECT_LOCATIONCHANGE: {
            Node* n = FindNode(h);
            if (!n && GetForegroundWindow()==h && !IsShellWnd(h))
                TryManage(h,false);
            if (!n || n->hiddenByWm || n->state == State::Minimized) break;
            bool z = IsZoomed(h) != FALSE;
            if (n->utilityDrag && n->state==State::Floating && !z && !IsIconic(h)) {
                n->checkCenterAt=0;
                n->floatRect=VisibleRect(h);
                n->hasFloatRect=true;
                Monitor* target=MonFromHwnd(h);
                if (target && target->active && target!=n->ws->mon)
                    MoveNodeToWs(n,target->active,Dir::None,true);
            } else if (n->centerOnOpen && n->state==State::Floating && !z && !IsIconic(h)) {
                n->floatRect=VisibleRect(h);
                n->hasFloatRect=true;
            } else if (S.floatAll && n->state==State::Floating && !z && h!=g_msHwnd) {
                RememberNormalFloat(n);
            }
            if (z && n->state == State::Tiling && n->launchTick &&
                GetTickCount()-n->launchTick < 500) {
                SetTimer(g_hwnd,TIMER_RELAYOUT,100,nullptr);
                break;
            }
            // floating mode: a maximized window stays Windows' own maximized window
            if (z && !n->maximized && !S.floatAll &&
                (n->state == State::Tiling || n->state == State::Floating)) {
                n->maximized = true;
                SetState(n, State::Fullscreen);
            } else if (!z && n->maximized && n->state == State::Fullscreen) {
                n->maximized = false;
                State to = n->prevState == State::Floating ? State::Floating
                                                           : State::Tiling;
                SetState(n, to);
            }
            break;
        }
    }
}

// ============================================================================
// Keyboard hook
// ============================================================================

int MatchBinding(DWORD vk, UINT mods) {
    for (size_t i = 0; i < S.bindings.size(); i++) {
        auto& b = S.bindings[i];
        if (g_paused && b.action != L"toggle-pause") continue;
        if (b.combo.vk != vk || b.combo.mods != mods) continue;
        if ((b.action==L"focus-workspace" || b.action==L"move-to-workspace" ||
             b.action==L"send-to-workspace") && !FindWs(b.value)) continue;
        return (int)i;
    }
    return -1;
}

std::wstring Quote(const std::wstring& v) { return L"\"" + v + L"\""; }

std::wstring ActionCommand(const Binding& b) {
    const std::wstring& a = b.action;
    std::wstring v = Trim(b.value);
    auto amt = [&](const wchar_t* sign) {
        std::wstring x = v.empty() ? L"2%" : v;
        if (x[0] == L'+' || x[0] == L'-') x = x.substr(1);
        return std::wstring(sign) + x;
    };
    static const struct {
        const wchar_t* a;
        const wchar_t* c;
    } kSimple[] = {
        {L"focus-left", L"focus --direction left"},
        {L"focus-right", L"focus --direction right"},
        {L"focus-up", L"focus --direction up"},
        {L"focus-down", L"focus --direction down"},
        {L"move-left", L"move --direction left"},
        {L"move-right", L"move --direction right"},
        {L"move-up", L"move --direction up"},
        {L"move-down", L"move --direction down"},
        {L"scratch-send",L"scratch-send"},
        {L"scratch-toggle",L"scratch-toggle"},
        {L"scratch-restore",L"scratch-restore"},
        {L"toggle-floating", L"toggle-floating --centered"},
        {L"toggle-tiling", L"toggle-tiling --centered"},
        {L"toggle-fullscreen", L"toggle-fullscreen"},
        {L"toggle-minimized", L"toggle-minimized"},
        {L"toggle-tiling-direction", L"toggle-tiling-direction"},
        {L"cycle-focus", L"wm-cycle-focus"},
        {L"close", L"close"},
        {L"next-workspace", L"focus --next-workspace"},
        {L"prev-workspace", L"focus --prev-workspace"},
        {L"next-active-workspace", L"focus --next-active-workspace"},
        {L"prev-active-workspace", L"focus --prev-active-workspace"},
        {L"recent-workspace", L"focus --recent-workspace"},
        {L"move-workspace-left", L"move-workspace --direction left"},
        {L"move-workspace-right", L"move-workspace --direction right"},
        {L"move-workspace-up", L"move-workspace --direction up"},
        {L"move-workspace-down", L"move-workspace --direction down"},
        {L"next-layout", L"cycle-layout"},
        {L"toggle-pause", L"wm-toggle-pause"},
        {L"redraw", L"wm-redraw"},
        {L"exit", L"wm-exit"},
    };
    for (auto& e : kSimple)
        if (a == e.a) return e.c;
    if (a == L"grow-width") return L"resize --width " + amt(L"+");
    if (a == L"shrink-width") return L"resize --width " + amt(L"-");
    if (a == L"grow-height") return L"resize --height " + amt(L"+");
    if (a == L"shrink-height") return L"resize --height " + amt(L"-");
    if (v.empty()) return L"";
    if (a == L"focus-workspace") return L"focus --workspace " + Quote(v);
    if (a == L"move-to-workspace")
        return L"move --workspace " + Quote(v) + L"; focus --workspace " +
               Quote(v);
    if (a == L"send-to-workspace") return L"move --workspace " + Quote(v);
    if (a == L"set-layout") return L"set-layout " + v;
    if (a == L"custom") return v;
    return L"";
}

void RunProgram(std::wstring v) {
    v = Trim(v);
    if (v.empty()) return;
    wchar_t exp[2048];
    DWORD len = ExpandEnvironmentStringsW(v.c_str(), exp, ARRAYSIZE(exp));
    if (len && len <= ARRAYSIZE(exp)) v = exp;
    std::wstring unq = v;
    if (unq.size() >= 2 && unq.front() == L'"' && unq.back() == L'"')
        unq = unq.substr(1, unq.size() - 2);
    if (GetFileAttributesW(unq.c_str()) != INVALID_FILE_ATTRIBUTES) {
        ShellOpenQuietly(unq.c_str());
        return;
    }
    if (Lower(v) == L"wt.exe") {
        if (!ShellOpenQuietly(L"wt.exe"))
            ShellExec(L"cmd.exe");
        return;
    }
    ShellExec(v);
}

// The keyboard hook runs on its own thread: the window manager's thread may be busy for a moment (a workspace slide
// samples the screen), and a hook that answers late makes Windows drop it for that key. A dropped key-up left the key
// marked as held, so the next press was ignored. The hook reads a copy of the shortcut table and only posts work.
struct KeyEntry { DWORD vk; UINT mods; int index; bool focus, repeatOnce, panel, pause; };
std::mutex g_keyLock;                          // g_keyTable, pendingFocus, lastWasFocus
std::vector<KeyEntry> g_keyTable;
bool FloatingModeAction(const std::wstring& a) {
    static const std::set<std::wstring> keep = {
        L"focus-workspace", L"move-to-workspace", L"send-to-workspace", L"next-workspace", L"prev-workspace",
        L"next-active-workspace", L"prev-active-workspace", L"recent-workspace", L"move-workspace-left",
        L"move-workspace-right", L"move-workspace-up", L"move-workspace-down", L"run", L"close", L"toggle-pause",
        L"exit", L"windowsland-panel", L"scratch-send", L"scratch-toggle", L"scratch-restore"};
    return keep.count(a) > 0;
}
void RebuildKeyTable() {
    std::vector<KeyEntry> t;
    for (size_t i = 0; i < S.bindings.size(); i++) {
        auto& b = S.bindings[i];
        // Floating mode is Windows' own behaviour: only workspace, launcher and pause shortcuts stay. The rest (focus,
        // move, resize, layouts, Win+arrows) reach Windows again.
        if (S.floatAll && !FloatingModeAction(b.action)) continue;
        if ((b.action == L"focus-workspace" || b.action == L"move-to-workspace" || b.action == L"send-to-workspace") &&
            !FindWs(b.value)) continue;
        t.push_back({(DWORD)b.combo.vk, b.combo.mods, (int)i, b.action == L"focus-workspace",
                     b.action == L"focus-workspace" || b.action.rfind(L"toggle-", 0) == 0 || b.action.rfind(L"scratch-", 0) == 0,
                     b.action == L"windowsland-panel", b.action == L"toggle-pause"});
    }
    std::lock_guard<std::mutex> l(g_keyLock);
    g_keyTable = std::move(t);
}

// Only merge adjacent absolute workspace selections. Commands such as
// move, close and relative navigation retain their original order.
struct WorkspaceRequest { size_t index; };
std::vector<WorkspaceRequest> pendingFocus;
bool lastWasFocus=false;
DWORD panelHeld=0;
std::vector<std::pair<DWORD, DWORD>> keyHeld;  // swallowed keys still down, with the time of their last key-down
LRESULT CALLBACK KbProc(int code, WPARAM wp, LPARAM lp) {
    if (code == HC_ACTION) {
        auto* k = reinterpret_cast<KBDLLHOOKSTRUCT*>(lp);
        if (!(k->flags & LLKHF_INJECTED)) {
            DWORD vk = k->vkCode;
            auto held = std::find_if(keyHeld.begin(), keyHeld.end(), [vk](auto& p) { return p.first == vk; });
            if (wp == WM_KEYDOWN || wp == WM_SYSKEYDOWN) {
                if (vk==VK_F4 && (k->flags & LLKHF_ALTDOWN) && !S.noMotion) PostMessageW(g_hwnd,WM_APP+86,(WPARAM)GetForegroundWindow(),0);
                if (!IsModifierVk(vk)) {
                    UINT mods = CurMods();
                    KeyEntry e{};
                    bool found = false;
                    {
                        std::lock_guard<std::mutex> l(g_keyLock);
                        for (auto& c : g_keyTable)
                            if (c.vk == vk && c.mods == mods && (!g_paused || c.pause)) { e = c; found = true; break; }
                    }
                    if (found) {
                        // Auto-repeat follows within a few hundred ms; a press after a longer gap is a new press
                        // even if its key-up never arrived.
                        bool repeat = held != keyHeld.end() && k->time - held->second < 900;
                        if (held != keyHeld.end()) held->second = k->time;
                        else keyHeld.push_back({vk, k->time});
                        if (repeat && e.repeatOnce) return 1;
                        if (mods & KM_WIN) NoteWinUse();
                        if (mods & (KM_ALT | KM_WIN)) SendMaskKey();
                        if (e.focus) {
                            std::lock_guard<std::mutex> l(g_keyLock);
                            if (lastWasFocus && !pendingFocus.empty()) pendingFocus.back().index = e.index;
                            else if (PostMessageW(g_hwnd, WM_APP_BINDING, 0, 1)) pendingFocus.push_back({size_t(e.index)});
                            lastWasFocus = true;
                        } else {
                            {
                                std::lock_guard<std::mutex> l(g_keyLock);
                                lastWasFocus = false;
                            }
                            if (!e.panel || !panelHeld) PostMessageW(g_hwnd, WM_APP_BINDING, (WPARAM)e.index, 0);
                        }
                        if (e.panel) panelHeld = vk;
                        return 1;
                    }
                }
            } else if (wp == WM_KEYUP || wp == WM_SYSKEYUP) {
                if(panelHeld==vk) panelHeld=0;
                if (held != keyHeld.end()) {
                    keyHeld.erase(held);
                    return 1;
                }
            }
        }
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

LRESULT CALLBACK MouseProc(int code, WPARAM msg, LPARAM lp);
DWORD g_kbThreadId = 0;
HANDLE g_kbThread = nullptr;
DWORD WINAPI KbThread(LPVOID ready) {
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);
    MSG m;
    PeekMessageW(&m, nullptr, 0, 0, PM_NOREMOVE);  // a message queue before anyone posts WM_QUIT
    g_kbHook = SetWindowsHookExW(WH_KEYBOARD_LL, KbProc, GetModuleHandleW(nullptr), 0);
    HHOOK mouse = SetWindowsHookExW(WH_MOUSE_LL, MouseProc, GetModuleHandleW(nullptr), 0);
    SetEvent((HANDLE)ready);
    while (GetMessageW(&m, nullptr, 0, 0) > 0) DispatchMessageW(&m);
    if (mouse) UnhookWindowsHookEx(mouse);
    if (g_kbHook) UnhookWindowsHookEx(g_kbHook);
    g_kbHook = nullptr;
    return 0;
}
void StartKbThread() {
    RebuildKeyTable();
    HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!ready) return;
    g_kbThread = CreateThread(nullptr, 0, KbThread, ready, 0, &g_kbThreadId);
    if (g_kbThread) WaitForSingleObject(ready, INFINITE);
    CloseHandle(ready);
}
void StopKbThread() {
    if (!g_kbThread) return;
    PostThreadMessageW(g_kbThreadId, WM_QUIT, 0, 0);
    WaitForSingleObject(g_kbThread, INFINITE);
    CloseHandle(g_kbThread);
    g_kbThread = nullptr;
}

// ============================================================================
// Focus follows cursor
// ============================================================================

void FfcTick() {
    if (g_paused || slide.outgoing || !S.focusFollowsCursor || NativeFullscreen(GetForegroundWindow())) return;
    if ((GetAsyncKeyState(VK_LBUTTON) | GetAsyncKeyState(VK_RBUTTON) |
         GetAsyncKeyState(VK_MBUTTON)) &
        0x8000)
        return;
    POINT pt;
    GetCursorPos(&pt);
    HWND h = WindowFromPoint(pt);
    if (!h) return;
    h = GetAncestor(h, GA_ROOT);
    Node* n = FindNode(h);
    if (!n || n->hiddenByWm || !IsDisplayed(n->ws)) return;
    HWND fg = GetForegroundWindow();
    if (fg == h || !FindNode(fg)) return;
    ForceForeground(h);
}

// ============================================================================
// Thread / window
// ============================================================================

// Move a shared divider. At the outer edge use the opposite side.
void DragDivider(Node* n, bool vertical, bool nearEdge, int delta) {
    if (!delta) return;
    Workspace* ws = n->ws;
    Axis axis = vertical ? Axis::V : Axis::H;
    auto lo = [&](RECT r) { return vertical ? r.top : r.left; };
    auto hi = [&](RECT r) { return vertical ? r.bottom : r.right; };
    RECT area = ws->root->rect;
    if (n->parent==ws->root && ws->root->children.size()==1) return;
    if (lo(n->rect) == lo(area)) nearEdge = false;
    if (hi(n->rect) == hi(area)) nearEdge = true;
    if (!IsAutoLayout(ws)) {
        Node* child = n;
        while (child->parent) {
            Node* p = child->parent;
            int i = (int)IndexOf(p, child);
            int j = nearEdge ? i - 1 : i + 1;
            if (p->axis == axis && j >= 0 && j < (int)p->children.size()) {
                auto* other = p->children[j];
                double total = child->size + other->size;
                double pixels = hi(child->rect) - lo(child->rect) +
                                hi(other->rect) - lo(other->rect);
                if (pixels <= 0) return;
                child->size = std::clamp(child->size + (nearEdge ? -delta : delta) *
                    total / pixels, total * .08, total * .92);
                other->size = total - child->size;
                return;
            }
            child = p;
        }
        return;
    }
    int gap = MulDiv(S.innerGap, ws->mon->dpi, 96);
    int extent = hi(area) - lo(area);
    int pos = nearEdge ? lo(n->rect) : hi(n->rect) + gap;
    if (pos <= lo(area) || pos >= hi(area)) return;
    int limit = vertical ? 64 : 100;
    int low = extent, high = extent;
    for (Node* c : ws->root->children) {
        int room = std::max(0, int(hi(c->rect) - lo(c->rect)) - limit);
        if (hi(c->rect) + gap == pos) low = std::min(low,room);
        if (lo(c->rect) == pos) high = std::min(high,room);
    }
    if (low == extent || high == extent) return;
    delta = std::clamp(delta, -low, high);
    auto& cuts = ws->cuts[vertical];
    for (auto& cut : cuts) {
        int current = MulDiv(cut.at, extent, 10000) +
                      (int)std::lround(cut.offset * extent);
        if (abs(current - (pos - lo(area))) <= 1) {
            cut.offset += double(delta) / extent;
            return;
        }
    }
    if (delta) cuts.push_back({MulDiv(pos - lo(area),10000,extent),
                               double(delta) / extent});
}

constexpr UINT_PTR TIMER_BADGE = 6;
constexpr wchar_t badgeClass[] = L"WindhawkGlazeWorkspaceBadge";
struct Badge {
    HWND window{};
    std::wstring text;
    int dpi{}, width{};
} badges[2];

LRESULT CALLBACK BadgeProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_NCHITTEST) return HTTRANSPARENT;
    if (msg != WM_PAINT) return DefWindowProcW(h,msg,wp,lp);
    PAINTSTRUCT paint{};
    HDC dc = BeginPaint(h,&paint);
    RECT box{};
    GetClientRect(h,&box);
    HBRUSH bg = CreateSolidBrush(RGB(0,77,157));
    FillRect(dc,&box,bg);
    DeleteObject(bg);
    auto* b = reinterpret_cast<Badge*>(GetWindowLongPtrW(h,GWLP_USERDATA));
    if (b) {
        HFONT font = CreateFontW(-MulDiv(17,b->dpi,96),0,0,0,FW_SEMIBOLD,
            FALSE,FALSE,FALSE,DEFAULT_CHARSET,0,0,ANTIALIASED_QUALITY,0,L"Segoe UI Symbol");
        auto old = SelectObject(dc,font);
        SetBkMode(dc,TRANSPARENT);
        int x = MulDiv(12,b->dpi,96);
        bool active = false;
        for (wchar_t ch : b->text) {
            if (ch == 1 || ch == 2) { active = ch == 1; continue; }
            SetTextColor(dc,active ? RGB(255,255,255) : RGB(235,245,255));
            SIZE size{};
            GetTextExtentPoint32W(dc,&ch,1,&size);
            TextOutW(dc,x,(box.bottom-size.cy)/2,&ch,1);
            x += size.cx;
        }
        SelectObject(dc,old);
        DeleteObject(font);
    }
    EndPaint(h,&paint);
    return 0;
}

std::wstring BadgeText(Monitor* m) {
    std::wstring result;
    int count = 0;
    for (auto& item : g_wss) {
        Workspace* w = item.get();
        Monitor* owner = w->mon;
        if (!owner && w->bind >= 0 && w->bind < (int)g_mons.size())
            owner = g_mons[w->bind].get();
        if (!owner) owner = g_mons.front().get();
        if (owner != m) continue;
        if (count++) result += L"   ";
        if (m->active == w) {
            result += L"\1";
            if (w->name.size() == 1 && w->name[0] >= L'1' && w->name[0] <= L'9')
                result += wchar_t(0x2780 + w->name[0] - L'1');
            else
                result += L"(" + w->name + L")";
            result += L"\2";
        } else result += w->name;
    }
    return result;
}

void CheckTileBounds() {
    if(g_msHwnd || g_paused || slide.outgoing || movingFrames)return;
    for(auto* n:g_wins) {
        if(!n->parent || !IsDisplayed(n->ws) || n->hiddenByWm || n->state!=State::Tiling ||
           IsZoomed(n->hwnd) || IsIconic(n->hwnd) || !IsWindowVisible(n->hwnd))continue;
        RECT live=VisibleRect(n->hwnd);
        bool wide=RW(live)>RW(n->rect)+4 && RW(live)>n->minW;
        bool tall=RH(live)>RH(n->rect)+4 && RH(live)>n->minH;
        if(!wide && !tall){n->misses=0;continue;}
        if(++n->misses==3)PlaceNow(n->hwnd,n->rect);
        if(n->misses<6 || IsHungAppWindow(n->hwnd))continue;
        if(wide)n->minW=RW(live);
        if(tall)n->minH=RH(live);
        n->misses=0;LayoutWs(n->ws);break;
    }
}
void UpdateBadges() {
    HWND bars[2]{};
    HWND fg=GetForegroundWindow();
    HMONITOR game=NativeFullscreen(fg)?MonitorFromWindow(fg,MONITOR_DEFAULTTONULL):nullptr;
    for (auto cls : {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd"}) {
        HWND bar = nullptr;
        while ((bar = FindWindowExW(nullptr,bar,cls,nullptr))) {
            if (!IsWindowVisible(bar)) continue;
            RECT r{};
            if (!GetWindowRect(bar,&r)) continue;
            for (int i=0; i<2 && i<(int)g_mons.size(); ++i) {
                RECT visible{};
                if (IntersectRect(&visible,&r,&g_mons[i]->rc) &&
                    RH(visible) >= 20 && RW(visible) >= 40) bars[i] = bar;
            }
        }
    }
    for (int i=0;i<2;++i) {
        auto& b = badges[i];
        RECT r{};
        if (dotsHeight || !S.badge || g_exited || !bars[i] || g_mons[i]->h==game || !GetWindowRect(bars[i],&r)) {
            if (b.window && IsWindowVisible(b.window)) ShowWindow(b.window,SW_HIDE);
            continue;
        }
        Monitor* m = g_mons[i].get();
        if (!b.window) {
            b.window = CreateWindowExW(WS_EX_TOOLWINDOW|WS_EX_NOACTIVATE|
                WS_EX_LAYERED|WS_EX_TRANSPARENT,badgeClass,L"",WS_POPUP,
                0,0,0,0,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
            if (!b.window) continue;
            SetWindowLongPtrW(b.window,GWLP_USERDATA,(LONG_PTR)&b);
            SetLayeredWindowAttributes(b.window,0,174,LWA_ALPHA);
        }
        auto label = BadgeText(m);
        bool change = label != b.text || b.dpi != (int)m->dpi;
        b.text = label;
        b.dpi = m->dpi;
        int height = std::min(RH(r),MulDiv(34,b.dpi,96));
        if (change) {
        int width = MulDiv(24,b.dpi,96);
        HDC dc = GetDC(b.window);
        HFONT f = CreateFontW(-MulDiv(17,b.dpi,96),0,0,0,FW_SEMIBOLD,
            FALSE,FALSE,FALSE,DEFAULT_CHARSET,0,0,ANTIALIASED_QUALITY,0,L"Segoe UI Symbol");
        auto old = SelectObject(dc,f);
        for (wchar_t ch : label) if (ch > 2) {
            SIZE size{};
            GetTextExtentPoint32W(dc,&ch,1,&size);
            width += size.cx;
        }
        SelectObject(dc,old);
        DeleteObject(f);
        ReleaseDC(b.window,dc);
        b.width = width;
        }
        int width = std::min(b.width,RW(r));
        int x = r.left + std::clamp(S.badgeX[i],0,RW(r)-width);
        int y = r.top + std::clamp(S.badgeY[i],0,RH(r)-height);
        RECT prev{};
        GetWindowRect(b.window,&prev);
        if (change || !IsWindowVisible(b.window) || prev.left != x || prev.top != y ||
            RW(prev) != width || RH(prev) != height) {
            SetWindowPos(b.window,HWND_TOPMOST,x,y,width,height,SWP_NOACTIVATE|SWP_SHOWWINDOW);
            int corner = MulDiv(19,b.dpi,96);
            HRGN region = CreateRoundRectRgn(0,0,width+1,height+1,corner,corner);
            if (region && !SetWindowRgn(b.window,region,TRUE)) DeleteObject(region);
            InvalidateRect(b.window,nullptr,FALSE);
        }
    }
}

constexpr UINT WM_DRAG_FRAME = WM_APP + 83;
struct Reflow {
    HWND hwnd;
    RECT start,target;
};
struct MouseDrag {
    HWND hwnd{};
    POINT start{}, pt{}, last{};
    RECT rect{};
    bool resize{}, ending{}, pending{};
    bool raised{}, wasZoomed{};
    int snapDistance=32;
    double began{};
    std::vector<Reflow> reflow;
    HWND hint{};
    RECT hintRect{};
    bool swapHint{},reflowDone{};
} drag;

// Build a temporary tree without the held leaf. Never detach the original:
// ratios, grid dividers and nested splits survive a cancelled drop.
Node* CopyForLift(Node* source,Node* held,Workspace& scratch,
                  std::vector<std::unique_ptr<Node>>& nodes) {
    if (source==held) return nullptr;
    nodes.push_back(std::make_unique<Node>());
    auto* copy=nodes.back().get();
    copy->ws=&scratch;
    copy->hiddenByWm=true;
    copy->isSplit=source->isSplit;
    copy->axis=source->axis;
    copy->size=source->size;
    copy->hwnd=source->hwnd;
    if (source->isSplit) {
        for (auto* child:source->children) {
            if (auto* c=CopyForLift(child,held,scratch,nodes))
                copy->children.push_back(c);
        }
        if (copy->children.empty()) return nullptr;
        NormalizeSizes(copy);
    }
    return copy;
}

constexpr UINT liftFlags=SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE|
                         SWP_NOOWNERZORDER|SWP_ASYNCWINDOWPOS;
void BeginLift(Node* n) {
    HWND h=n->hwnd;
    drag.snapDistance=MulDiv(32,n->ws->mon->dpi,96);
    if (!(GetWindowLongW(h,GWL_EXSTYLE)&WS_EX_TOPMOST))
        drag.raised=SetWindowPos(h,HWND_TOPMOST,0,0,0,0,liftFlags)!=FALSE;
    if (n->state!=State::Tiling) return;
    Workspace scratch;
    scratch.layout=n->ws->layout;
    scratch.masterRatio=n->ws->masterRatio;
    scratch.mon=n->ws->mon;
    std::vector<std::unique_ptr<Node>> nodes;
    scratch.root=CopyForLift(n->ws->root,n,scratch,nodes);
    if (!scratch.root) return;
    RECT r=scratch.mon->work;
    int outer=MulDiv(S.outerGap,scratch.mon->dpi,96);
    int inner=MulDiv(S.innerGap,scratch.mon->dpi,96);
    InflateRect(&r,-outer,-outer);
    if (IsAutoLayout(&scratch)) LayoutAuto(&scratch,r,inner);
    else LayoutNode(scratch.root,r,inner);
    for (auto& c:nodes) if (!c->isSplit) {
        Node* real=FindNode(c->hwnd);
        if (real && !real->hiddenByWm && !EqualRect(&real->rect,&c->rect))
            drag.reflow.push_back({c->hwnd,VisibleRect(c->hwnd),c->rect});
    }
    drag.began=FrameNow();
}

void ReflowFrame() {
    if (drag.reflowDone || drag.reflow.empty() || drag.ending) return;
    Node* held=FindNode(drag.hwnd);
    if (!held || held->hiddenByWm || !IsDisplayed(held->ws)) return;
    double t=std::min(1.0,(FrameNow()-drag.began)/S.liftMs);
    double k=S.noMotion?1.:S.liftCurve.sample(t);
    auto lerp=[k](LONG a,LONG b){return LONG(std::lround(a+(b-a)*k));};
    for (auto& item:drag.reflow) {
        Node* n=FindNode(item.hwnd);
        if (!n || n->ws!=held->ws || n->state!=State::Tiling || n->hiddenByWm) continue;
        const RECT& a=item.start;
        const RECT& b=item.target;
        n->animStart=0;
        PlaceNow(n->hwnd,{lerp(a.left,b.left),lerp(a.top,b.top),
                         lerp(a.right,b.right),lerp(a.bottom,b.bottom)},t<1 && !S.noMotion);
    }
    if (t>=1 || S.noMotion) drag.reflowDone=true;
}

bool NearGrabPoint(POINT pt) {
    double dx=pt.x-drag.start.x,dy=pt.y-drag.start.y;
    return dx*dx+dy*dy<=drag.snapDistance*drag.snapDistance;
}

struct DropPlan {
    Workspace* dst{};
    Node* target{};
    RECT zone{};
    Dir edge=Dir::None;
};

// Only the visual is cached. Resolve the target again on button-up.
void ShowDrop(const DropPlan& plan) {
    auto& h=drag.hint;
    RECT r=plan.zone;
    if (!plan.dst || IsRectEmpty(&r) || S.hideDropHint) {
        if (h) { DestroyWindow(h); h=nullptr; }
        return;
    }
    bool swap=plan.target && plan.edge==Dir::None;
    if (h && EqualRect(&drag.hintRect,&r) && swap==drag.swapHint) return;
    int w=RW(r),height=RH(r);
    if (!h) h=CreateWindowExW(WS_EX_TOOLWINDOW|WS_EX_NOACTIVATE|WS_EX_TRANSPARENT|
        WS_EX_TOPMOST|WS_EX_LAYERED,L"STATIC",L"",WS_POPUP,0,0,0,0,nullptr,nullptr,
        GetModuleHandleW(nullptr),nullptr);
    if (!h) return;
    HDC dc=CreateCompatibleDC(nullptr);
    BITMAPINFO bi{};
    bi.bmiHeader={sizeof(BITMAPINFOHEADER),w,-height,1,32,BI_RGB};
    void* data=nullptr;
    HBITMAP bmp=dc?CreateDIBSection(dc,&bi,DIB_RGB_COLORS,&data,nullptr,0):nullptr;
    bool ok=false;
    if (bmp && data) {
        auto old=SelectObject(dc,bmp);
        auto* pixels=static_cast<DWORD*>(data);
        int border=std::max(2,MulDiv(3,plan.dst->mon->dpi,96));
        // Premultiplied BGRA. Green indicates swap, blue indicates insertion.
        DWORD fill=swap?0x300b2a20:0x300d1f30;
        DWORD line=swap?0xe040cf99:0xe04899e0;
        for(int y=0;y<height;y++) {
            auto* row=pixels+size_t(y)*w;
            if(y<border || y>=height-border || w<=2*border)
                std::fill_n(row,w,line);
            else {
                std::fill_n(row,border,line);
                std::fill(row+border,row+w-border,fill);
                std::fill_n(row+w-border,border,line);
            }
        }
        // Limit antialiasing work to the four corners of the cached bitmap.
        int radius=S.squareDropHint?0:std::min({w/2,height/2,MulDiv(S.dropRadius,plan.dst->mon->dpi,96)});
        for(int y=0;y<radius;y++) for(int x=0;x<radius;x++) {
            double dx=radius-x-.5,dy=radius-y-.5;
            double edge=radius+.5-std::sqrt(dx*dx+dy*dy);
            double outer=std::clamp(edge,0.,1.);
            double inner=std::clamp(edge-border,0.,1.);
            DWORD color=0;
            for(int shift=0;shift<32;shift+=8) {
                double c=((line>>shift)&255)*(outer-inner)+((fill>>shift)&255)*inner;
                color|=DWORD(std::lround(c))<<shift;
            }
            for(int row:{y,height-1-y}) {
                auto* dst=pixels+size_t(row)*w;
                dst[x]=dst[w-1-x]=color;
            }
        }
        POINT pos{r.left,r.top},zero{};
        SIZE size{w,height};
        BLENDFUNCTION blend{AC_SRC_OVER,0,255,AC_SRC_ALPHA};
        ok=UpdateLayeredWindow(h,nullptr,&pos,&size,dc,&zero,0,&blend,ULW_ALPHA)!=FALSE;
        SelectObject(dc,old);
    }
    if(bmp) DeleteObject(bmp);
    if(dc) DeleteDC(dc);
    if(!ok) { DestroyWindow(h); h=nullptr; return; }
    drag.hintRect=r;
    drag.swapHint=swap;
    SetWindowPos(h,HWND_TOPMOST,0,0,0,0,SWP_SHOWWINDOW|SWP_NOACTIVATE|
                 SWP_NOMOVE|SWP_NOSIZE|SWP_NOOWNERZORDER);
}

DropPlan PlanDrop(Node* held,POINT pt) {
    Monitor* m=MonFromPt(pt);
    if(!m || !m->active || !PtInRect(&m->work,pt) || NearGrabPoint(pt) ||
       !held->parent) return {};
    auto* dst=m->active;
    bool local=dst==held->ws;
    DropPlan plan;
    plan.dst=dst;
    double best=1e30;
    RECT tile{};
    for(auto* t:dst->focus) {
        if(t==held || !t->parent || t->state!=State::Tiling || t->hiddenByWm ||
           IsIconic(t->hwnd)) continue;
        RECT r=t->rect;
        if(local) for(auto& item:drag.reflow)
            if(item.hwnd==t->hwnd) { r=item.target; break; }
        double distance=TileDistance(r,pt);
        if(distance>=best || IsRectEmpty(&r)) continue;
        best=distance;
        plan.target=t;
        tile=r;
    }
    if(!plan.target) {
        if(local || !dst->root->children.empty()) return {};
        plan.zone=m->work;
        int outer=MulDiv(S.outerGap,m->dpi,96);
        InflateRect(&plan.zone,-outer,-outer);
        return plan;
    }
    plan.zone=plan.target->rect;
    if(dst->layout!=Layout::Tree) return plan;
    double x=(2.*pt.x-tile.left-tile.right)/RW(tile);
    double y=(2.*pt.y-tile.top-tile.bottom)/RH(tile);
    if(std::max(std::abs(x),std::abs(y))<.5) return plan;
    bool horizontal=std::abs(x)>=std::abs(y);
    int gap=MulDiv(S.innerGap,m->dpi,96);
    int span=horizontal?RW(tile):RH(tile);
    if(span-gap<2*MulDiv(horizontal?100:64,m->dpi,96)) return plan;
    int half=(span-gap+1)/2;
    plan.zone=tile;
    if(horizontal) {
        plan.edge=x<0?Dir::Left:Dir::Right;
        if(x<0) plan.zone.right=tile.left+half;
        else plan.zone.left=tile.left+half+gap;
    } else {
        plan.edge=y<0?Dir::Up:Dir::Down;
        if(y<0) plan.zone.bottom=tile.top+half;
        else plan.zone.top=tile.top+half+gap;
    }
    return plan;
}

void CommitDrop(Node* n,DropPlan plan) {
    MotionScope motion(S.swapMs,&S.swapCurve);
    Workspace *src=n->ws,*dst=plan.dst;
    Node* t=plan.target;
    if(!dst) { LayoutWs(src); return; }
    if(!t) { MoveNodeToWs(n,dst,Dir::None,true); return; }
    if(plan.edge==Dir::None) {
        SwapNodes(n,t);
        if(src!=dst) {
            RemoveFocus(n); RemoveFocus(t);
            n->preview.reset(); t->preview.reset();
            std::swap(n->ws,t->ws);
            TouchFocus(t);
        }
    } else {
        DetachTiling(n);
        if(src!=dst) {
            RemoveFocus(n);
            n->preview.reset();
            n->ws=dst;
        }
        // Detaching can collapse parents. Look up the live parent afterwards.
        Node* p=t->parent;
        bool horizontal=plan.edge==Dir::Left || plan.edge==Dir::Right;
        bool first=plan.edge==Dir::Left || plan.edge==Dir::Up;
        Node* pair=NewSplit(horizontal?Axis::H:Axis::V);
        pair->size=t->size;
        pair->parent=p;
        p->children[IndexOf(p,t)]=pair;
        InsertChild(pair,t,0);
        InsertChild(pair,n,first?0:1);
        Normalize(dst->root);
    }
    TouchFocus(n);
    g_lastWs=dst;
    if(src!=dst) LayoutWs(src);
    LayoutWs(dst);
    UpdateBorders();
}

void StopDrag(bool restore) {
    if (drag.hint) ShowDrop({});
    if (!drag.hwnd) return;
    dragDue=0;
    Node* n=FindNode(drag.hwnd);
    if (drag.raised && IsWindow(drag.hwnd))
        SetWindowPos(drag.hwnd,HWND_NOTOPMOST,0,0,0,0,liftFlags);
    if (restore && n && !drag.resize && !n->hiddenByWm && IsDisplayed(n->ws)) {
        if (n->state==State::Tiling) LayoutWs(n->ws);
        else if (n->state==State::Floating) {
            n->floatRect=drag.rect;
            MoveWin(n->hwnd,drag.rect);
        }
        if (drag.wasZoomed) ShowWindowAsync(n->hwnd,SW_MAXIMIZE);
    }
    drag={};
}

// The mouse hook runs on its own thread (with the keyboard hook's, see KbThread): a low-level mouse hook holds back
// every pointer move until it returns, so on the window manager's thread any busy moment (a slide sampling the
// screen) stuttered the whole pointer. The hook decides only from a copy of the window list and posts the work.
struct NodeSnap { HWND hwnd; bool floating, tiling, soleTile, utility, eligible, fixedFloat; };
std::mutex g_snapLock;
std::vector<NodeSnap> g_snap;
std::atomic<bool> hkDrag{false}, hkResize{false}, skipSoloRelease{false};
constexpr UINT WM_DRAG_BEGIN = WM_APP + 87, WM_DRAG_END = WM_APP + 88, WM_CORNER_CLICK = WM_APP + 89;
void RebuildSnapshot() {
    std::vector<NodeSnap> s;
    s.reserve(g_wins.size());
    for (Node* n : g_wins) {
        bool tiling = n->state == State::Tiling, floating = n->state == State::Floating;
        s.push_back({n->hwnd, floating, tiling,
                     tiling && n->parent == n->ws->root && n->parent->children.size() == 1, n->utilityDrag,
                     !S.floatAll &&                      !n->hiddenByWm && IsDisplayed(n->ws) && (floating || tiling || n->maximized),  // floating mode: no Win+drag, windows move as usual
                     n->fixedSize && floating});
    }
    std::lock_guard<std::mutex> l(g_snapLock);
    g_snap = std::move(s);
}

LRESULT CALLBACK MouseProc(int code, WPARAM msg, LPARAM lp) {
    if (code != HC_ACTION) return CallNextHookEx(nullptr,code,msg,lp);
    auto* e = reinterpret_cast<MSLLHOOKSTRUCT*>(lp);
    if (msg==WM_LBUTTONDOWN && !S.noMotion && !g_paused && !hkDrag)
        PostMessageW(g_hwnd, WM_CORNER_CLICK, 0, MAKELPARAM((short)e->pt.x, (short)e->pt.y));  // close button: see there
    if (msg==WM_RBUTTONUP && skipSoloRelease.exchange(false)) {
        maskDragWin();
        return 1;
    }
    if (msg==WM_RBUTTONDOWN) skipSoloRelease=false;
    if (hkDrag && msg == (hkResize ? WM_RBUTTONUP : WM_LBUTTONUP)) {
        hkDrag = false;
        maskDragWin();
        PostMessageW(g_hwnd, WM_DRAG_END, 0, MAKELPARAM((short)e->pt.x, (short)e->pt.y));
        return 1;
    }
    if (!g_paused && !hkDrag && !(e->flags & LLMHF_INJECTED) &&
        (msg == WM_LBUTTONDOWN || msg == WM_RBUTTONDOWN) && CurMods() == KM_WIN) {
        HWND h = GetAncestor(WindowFromPoint(e->pt), GA_ROOT);
        NodeSnap n{};
        bool found = false;
        {
            std::lock_guard<std::mutex> l(g_snapLock);
            for (auto& s : g_snap) if (s.hwnd == h) { n = s; found = true; break; }
        }
        if (!found) return CallNextHookEx(nullptr,code,msg,lp);
        if (msg==WM_RBUTTONDOWN && n.soleTile) {
            skipSoloRelease=true;
            maskDragWin();
            return 1;
        }
        // Elevated windows cannot be moved from explorer and no helper process is started.
        if (msg==WM_LBUTTONDOWN && n.utility) return CallNextHookEx(nullptr,code,msg,lp);
        if (n.eligible && !(msg==WM_RBUTTONDOWN && n.fixedFloat)) {
            hkResize = msg == WM_RBUTTONDOWN;
            hkDrag = true;
            maskDragWin();
            PostMessageW(g_hwnd, WM_DRAG_BEGIN, (WPARAM)h, MAKELPARAM((short)e->pt.x, (short)e->pt.y));
            return 1;
        }
    }
    return CallNextHookEx(nullptr,code,msg,lp);
}

void DragFrame(bool begin);
// Window manager side of the hook's messages.
void OnDragBegin(HWND h, POINT pt, bool resize) {
    Node* n = FindNode(h);
    if (drag.hwnd || !n || n->hiddenByWm || !IsDisplayed(n->ws)) { hkDrag = false; return; }
    drag = {h, pt, pt, pt, VisibleRect(h), resize};
    DragFrame(true);
}
void OnDragEnd(POINT pt) {
    if (!drag.hwnd || drag.ending) return;
    drag.pt = pt;
    drag.ending = true;
    DragFrame(false);
}
void OnCornerClick(POINT pt) {
    if (drag.hwnd || S.floatAll) return;
    HWND h = GetForegroundWindow();
    RECT r{};
    if (FindNode(h) && GetWindowRect(h, &r) && PtInRect(&r, pt)) {
        int unit = MulDiv(60, GetDpiForWindow(h), 96);
        if (pt.x >= r.right - unit && pt.y <= r.top + unit) CaptureClose(h);
    }
}

void DragFrame(bool begin) {
    Node* n = FindNode(drag.hwnd);
    if (begin) { ClearClose(); LimitRunningMotion(); if(n) n->animStart=0; }
    if (begin) { EndSlide(); n=FindNode(drag.hwnd); if (n) n->checkCenterAt=0; }
    if (begin && n && n->maximized && n->state == State::Fullscreen) {
        drag.wasZoomed=true;
        ShowWindowAsync(n->hwnd, SW_SHOWNOACTIVATE);
        SetState(n,RestoreFromFullscreen(n));
    }
    if (!n || g_paused || n->hiddenByWm ||
        (n->state != State::Floating && n->state != State::Tiling)) {
        StopDrag(true);
        return;
    }
    if (begin) {
        dragDue=FrameNow();
        ForceForeground(n->hwnd);
        if (!drag.resize && drag.hwnd==n->hwnd) BeginLift(n);
        return;
    }
    drag.pending = false;
    RECT r = drag.rect;
    POINT pt = drag.pt;
    if (drag.ending && !drag.resize && NearGrabPoint(pt)) {
        StopDrag(true);
        return;
    }
    int dx = pt.x - drag.start.x, dy = pt.y - drag.start.y;
    bool left = drag.start.x < r.left + RW(r)/2;
    bool top = drag.start.y < r.top + RH(r)/2;
    if (drag.resize && n->state == State::Tiling) {
        if (n->parent==n->ws->root && n->parent->children.size()==1) { StopDrag(false); return; }
        DragDivider(n,false,left,pt.x - drag.last.x);
        DragDivider(n,true,top,pt.y - drag.last.y);
        LayoutWs(n->ws);
    } else {
        if (!drag.resize) OffsetRect(&r,dx,dy);
        else {
            if (left) r.left = std::min(r.right-100,r.left+dx);
            else r.right = std::max(r.left+100,r.right+dx);
            if (top) r.top = std::min(r.bottom-64,r.top+dy);
            else r.bottom = std::max(r.top+64,r.bottom+dy);
        }
        MoveWin(n->hwnd,r);
        if (n->state == State::Floating) {
            n->floatRect = r;
            n->hasFloatRect = true;
        }
        if (!drag.resize && n->state==State::Tiling) {
            auto plan=PlanDrop(n,pt);
            if (drag.ending) {
                ShowDrop({});
                CommitDrop(n,plan);
            } else ShowDrop(plan);
        } else if (drag.ending && !drag.resize) {
            Monitor* m=MonFromPt(pt);
            if (m && m->active && m->active!=n->ws)
                MoveNodeToWs(n,m->active,Dir::None,true);
        }











    }
    drag.last = pt;
    if (drag.ending) StopDrag(false);
}

// Tray icons for Shell 2.x. Applications register notification icons by sending
// WM_COPYDATA (dwData 1) to Shell_TrayWnd. The taskbar keeps working as before:
// these messages are only read here and passed on unchanged.
struct TrayNid32 {  // NOTIFYICONDATAW with 32-bit handles, as sent to the taskbar
    DWORD cbSize, hWnd, uID, uFlags, uCallbackMessage, hIcon;
    WCHAR szTip[128];
    DWORD dwState, dwStateMask;
    WCHAR szInfo[256];
    UINT uVersion;
    WCHAR szInfoTitle[64];
    DWORD dwInfoFlags;
    GUID guidItem;
    DWORD hBalloonIcon;
};
struct TrayData32 { DWORD dwSignature, dwMessage; TrayNid32 nid; };
struct TrayIcon { HWND hwnd; UINT id; UINT msg; HICON icon; UINT version; GUID guid; bool hidden; };
std::vector<TrayIcon> trayIcons;
std::mutex trayLock;
std::atomic<HWND> trayWnd{nullptr};

std::vector<TrayIcon> traySnapshot;
void TrayUpdate(DWORD op, const TrayNid32& n) {
    std::lock_guard<std::mutex> l(trayLock);
    bool byGuid=(n.uFlags & NIF_GUID) && n.cbSize>=offsetof(TrayNid32,hBalloonIcon);
    auto same=[&](const TrayIcon& t){
        return byGuid ? IsEqualGUID(t.guid,n.guidItem) : (t.hwnd==(HWND)(ULONG_PTR)n.hWnd && t.id==n.uID);
    };
    auto it=std::find_if(trayIcons.begin(),trayIcons.end(),same);
    if(op==NIM_DELETE){ if(it!=trayIcons.end()) trayIcons.erase(it); return; }
    if(op!=NIM_ADD && op!=NIM_MODIFY && op!=NIM_SETVERSION) return;
    if(it==trayIcons.end()){
        if(op!=NIM_ADD && op!=NIM_MODIFY) return;
        trayIcons.push_back({(HWND)(ULONG_PTR)n.hWnd,n.uID,0,nullptr,0,byGuid?n.guidItem:GUID{},false});
        it=trayIcons.end()-1;
    }
    if(n.hWnd) it->hwnd=(HWND)(ULONG_PTR)n.hWnd;
    if(n.uFlags & NIF_MESSAGE) it->msg=n.uCallbackMessage;
    if((n.uFlags & NIF_ICON) && n.hIcon) it->icon=(HICON)(ULONG_PTR)n.hIcon;
    if(n.uFlags & NIF_STATE) it->hidden=(n.dwState & n.dwStateMask & NIS_HIDDEN)!=0;
    if(op==NIM_SETVERSION) it->version=n.uVersion;
}

LRESULT CALLBACK TrayHookProc(HWND h, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR) {
    if (msg >= 0xC000 && msg == TrayQueryMessage()) {
        std::lock_guard lock(trayLock);
        if (wp == 20) {
            std::erase_if(trayIcons, [](const TrayIcon& t) { return !IsWindow(t.hwnd); });
            traySnapshot.clear();
            for (const auto& t : trayIcons)
                if (!t.hidden && t.icon && traySnapshot.size() < 64) traySnapshot.push_back(t);
            return traySnapshot.size();
        }
        if ((size_t)lp >= traySnapshot.size()) return 0;
        const auto& t = traySnapshot[lp];
        switch (wp) {
            case 21: return (LRESULT)t.hwnd;
            case 22: return t.id;
            case 23: return t.msg;
            case 24: return (LRESULT)t.icon;
            case 25: return t.version;
        }
        return 0;
    }
    if (msg == WM_NCDESTROY) {
        // Windhawk removes the subclass on destruction. Retry when Explorer recreates the tray.
        HWND expected = h;
        if (trayWnd.compare_exchange_strong(expected, nullptr)) {
            std::lock_guard<std::mutex> lock(trayLock);
            trayIcons.clear();
            traySnapshot.clear();
        }
    } else if (msg == WM_COPYDATA) {
        auto* cd=(COPYDATASTRUCT*)lp;
        if(cd && cd->lpData && cd->dwData==1 && cd->cbData>=sizeof(DWORD)*2+sizeof(DWORD)*6) {
            auto* d=(TrayData32*)cd->lpData;
            if(d->dwSignature==0x34753423) {
                TrayNid32 n{};
                memcpy(&n,&d->nid,std::min<size_t>(sizeof(n),cd->cbData-sizeof(DWORD)*2));
                TrayUpdate(d->dwMessage,n);
            }
        }
    }
    return DefSubclassProc(h, msg, wp, lp);
}

void TrayStart() {
    if (trayWnd.load()) return;
    HWND h = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD pid = 0;
    if (!h || !GetWindowThreadProcessId(h, &pid) || pid != GetCurrentProcessId()) return;
    // Publish before installing so WM_NCDESTROY during installation can clear the handle.
    trayWnd.store(h);
    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(h, TrayHookProc, 0)) {
        trayWnd.store(nullptr);
        return;
    }
    if (trayWnd.load() != h) return;
    // Ask every application to register its icons again, as after an explorer restart.
    UINT created=RegisterWindowMessageW(L"TaskbarCreated");
    if(created) PostMessageW(HWND_BROADCAST,created,0,0);
}

void TrayStop() {
    // The helper synchronously contacts the tray thread. Never hold trayLock here.
    HWND h = trayWnd.exchange(nullptr);
    DWORD pid = 0;
    if (h && GetWindowThreadProcessId(h, &pid) && pid == GetCurrentProcessId())
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(h, TrayHookProc);
    std::lock_guard<std::mutex> l(trayLock);
    traySnapshot.clear();
    trayIcons.clear();
}

// Shell 2.x asks the taskbar to be hidden through the heartbeat. The taskbar
// comes back as soon as the heartbeat stops, the option is turned off or the
// mod unloads.
bool shellHideTray=false;
std::vector<HWND> shellHidden;

void RestoreShellTrays() {
    bool any=!shellHidden.empty();
    for (HWND t : shellHidden) if (IsWindow(t)) ReturnWindow(t, false);
    shellHidden.clear();
    if(any && g_hwnd) SetTimer(g_hwnd,TIMER_MONITORS,80,nullptr);
}

void SyncShellTrays() {
    bool all = shellHideTray && dotsHeight && GetTickCount64() <= dotsUntil;
    if (!all && fullscreenTrays.empty()) { RestoreShellTrays(); return; }
    auto shouldHide = [&](HWND t) {
        auto mon = MonitorFromWindow(t, MONITOR_DEFAULTTONEAREST);
        return all || std::find(fullscreenTrays.begin(), fullscreenTrays.end(), mon) != fullscreenTrays.end();
    };
    std::erase_if(shellHidden, [&](HWND t) {
        if (!IsWindow(t)) return true;
        if (shouldHide(t)) return false;
        ReturnWindow(t, false);
        return true;
    });
    bool hid=false;
    for(auto cls:{L"Shell_TrayWnd",L"Shell_SecondaryTrayWnd"}) {
        HWND t=nullptr;
        while((t=FindWindowExW(nullptr,t,cls,nullptr))) {
            if (!IsWindowVisible(t) || !shouldHide(t) || !ParkWindow(t, false)) continue;
            if(std::find(shellHidden.begin(),shellHidden.end(),t)==shellHidden.end()) shellHidden.push_back(t);

            hid=true;
        }
    }
    if(hid && g_hwnd) SetTimer(g_hwnd,TIMER_MONITORS,80,nullptr);
}

LRESULT CALLBACK WndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_APP+86: CaptureClose((HWND)wp); return 0;
        case WM_DRAG_BEGIN: OnDragBegin((HWND)wp, {(short)LOWORD(lp), (short)HIWORD(lp)}, hkResize); return 0;
        case WM_DRAG_END: OnDragEnd({(short)LOWORD(lp), (short)HIWORD(lp)}); return 0;
        case WM_CORNER_CLICK: OnCornerClick({(short)LOWORD(lp), (short)HIWORD(lp)}); return 0;
        case WM_APP+84: {
            Node* n=FindNode((HWND)wp);
            if (n && n->state==State::Tiling && !n->hiddenByWm) {
                DetachTiling(n);
                n->state=State::Floating;
                n->floatRect=VisibleRect(n->hwnd);
                n->hasFloatRect=true;
                LayoutWs(n->ws);
            }
            return 0;
        }
        case WM_DRAG_FRAME: DragFrame(wp != 0); return 0;
        case WM_APP+170: {
            // Dots bridge. All responses are scalars. No client pointers.
            size_t i=LOWORD(lp), j=HIWORD(lp);
            if(wp==0) {
                // Heartbeat: LOWORD bar height in pixels (0 = goodbye), HIWORD bit 0 = hide the taskbar.
                if(i>128) return 0;
                shellHideTray=(j&1)!=0;
                dotsUntil=i?GetTickCount64()+3500:0;
                if(dotsHeight!=int(i)){dotsHeight=i;SetTimer(h,TIMER_MONITORS,80,nullptr);}
                SyncShellTrays();
                return g_wss.size();
            }
            if(wp==12)return g_mons.size();

            if(wp==11){
                if(i>=g_mons.size())return -1;
                return MAKELONG((short)g_mons[i]->rc.left,(short)g_mons[i]->rc.top);
            }
            if(i>=g_wss.size())return -1;
            auto* ws=g_wss[i].get();
            if(wp==1)return _wtoi(ws->name.c_str());
            if(wp==2)return ws->mon?MonIndex(ws->mon):std::max(0,ws->bind);
            if(wp==3)return IsDisplayed(ws);
            if(wp==4)return ws->focus.size();
            if(wp==5){CmdFocusWorkspace(ws);return 1;}
            if(wp==6){
                HWND fg=GetForegroundWindow();
                if(ws->mon && NativeFullscreen(fg) && MonFromHwnd(fg)==ws->mon)return 1;
                for(auto* n:ws->focus) if(n->state==State::Fullscreen && !S.padded)return 1;
                return 0;
            }
            if(j>=ws->focus.size())return 0;
            Node* n=ws->focus[j];
            if(wp==7)return (LRESULT)n->hwnd;
            RECT rc=n->state==State::Floating?n->floatRect:n->rect;
            if(n->preview)rc=n->preview->rect;
            if(wp==8)return MAKELONG(rc.left,rc.top);
            if(wp==9)return MAKELONG(RW(rc),RH(rc));
            if(wp==10 && n->preview && n->preview->pixels) {
                auto& p=*n->preview;
                if (!p.thumbnail) {
                    if (RW(rc) <= 0 || RH(rc) <= 0) return 0;
                    auto pixels = std::make_shared<PreviewPixels>(320 * 180);
                    for (int y = 0; y < 180; ++y) {
                        auto row = (DWORD*)p.pixels + (y * RH(rc) / 180) * RW(rc);
                        for (int x = 0; x < 320; ++x)
                            (*pixels)[y * 320 + x] = row[x * RW(rc) / 320] | 0xff000000;
                    }
                    p.thumbnail = std::move(pixels);
                }
                std::lock_guard lock(previewLock);
                previewSource = n->hwnd;
                previewResult = p.thumbnail;
                return 1;
            }
            return 0;
        }
        case WM_APP_BINDING:
            if(lp==1) {
                {
                    std::lock_guard<std::mutex> l(g_keyLock);
                    if(pendingFocus.empty()) return 0;
                    wp=pendingFocus.front().index;
                    pendingFocus.erase(pendingFocus.begin());
                }
                if(wp>=S.bindings.size() || S.bindings[wp].action!=L"focus-workspace") return 0;
            }
            if(closeFx.host) ClearClose();
            LimitRunningMotion();
            StopDrag(true);
            EndSlide();
            if (wp < S.bindings.size()) {
                Binding b = S.bindings[wp];
                if (b.action == L"pebble-terminal") {
                    if (HWND ui = refreshTarget.load(); ui && !g_paused) PostMessageW(ui, WM_APP + 336, 0, 0);
                } else if (b.action == L"run") {
                    if (!g_paused) RunProgram(b.value);
                } else {
                    std::wstring cmd = ActionCommand(b);
                    if (!cmd.empty()) ExecCommandString(cmd, nullptr);
                }
            }
            return 0;
        case WM_APP_RELOAD:
            {
                std::lock_guard<std::mutex> l(g_keyLock);
                lastWasFocus=false;
            }
    ClearClose(); TickMotion(true);
            {
                bool wasFloating = S.floatAll;
                ReloadConfig();
                if (wasFloating != S.floatAll) {

                    ApplyWindowMode();
                }
                SetPropW(h, L"WP.Mode", (HANDLE)(UINT_PTR)(S.floatAll ? 2 : 1));  // diagnostics: 1 tiling, 2 floating

            }
            return 0;
        case WM_DISPLAYCHANGE:
    ClearClose(); TickMotion(true);
            SetTimer(h, TIMER_MONITORS, 400, nullptr);
            return 0;
        case WM_SETTINGCHANGE:
            if (wp == SPI_SETWORKAREA)
                SetTimer(h, TIMER_MONITORS, 400, nullptr);
            break;
        case WM_TIMER:
            switch (wp) {

                case TIMER_EXITFX: ClearClose(); break;
                case TIMER_TRANSITIONS: RestoreTransitions(); break;
                case TIMER_ADMISSION: AdmitWindows(); break;

                case TIMER_NATIVE:
                    if (!IsWindow(g_msHwnd) || g_paused) {
                        g_msHwnd=nullptr;
        nativeDue=0;
                    } else NativeFrame();
                    break;
                case TIMER_DRAG:
                    if (drag.hwnd && (!FindNode(drag.hwnd) || !IsWindow(drag.hwnd))) {
                        StopDrag(true);
                        break;
                    }
                    if (drag.hwnd && !drag.ending) {
                        ReflowFrame();
                        if (!drag.pending) GetCursorPos(&drag.pt);
                        if (drag.pt.x!=drag.last.x || drag.pt.y!=drag.last.y)
                            DragFrame(false);
                        else drag.pending=false;
                    }
                    break;
                case TIMER_BADGE:
                    if (dotsHeight && GetTickCount64() > dotsUntil) {
                        dotsHeight = 0;
                        SetTimer(h, TIMER_MONITORS, 80, nullptr);
                    }
                    SyncShellTrays();
                    FinishOpeningDialogs();
                    if (!drag.hwnd) CheckTileBounds();
                    UpdateBadges();
                    break;
                case TIMER_SWEEP:

                    if (!g_paused) Sweep();
                    RebuildKeyTable();
                    break;
                case TIMER_FFC:
                    if (!drag.hwnd) FfcTick();
                    break;
                case TIMER_FOCUSCHECK:
                    KillTimer(h, TIMER_FOCUSCHECK);
                    FocusCheck();
                    break;
                case TIMER_RELAYOUT:
                    KillTimer(h, TIMER_RELAYOUT);
                    if (!g_paused) LayoutAll();
                    break;
                case TIMER_MONITORS:
                    KillTimer(h, TIMER_MONITORS);
                    RefreshMonitors();
                    RebuildKeyTable();  // workspaces may have come or gone
                    break;
            }
            return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

// All frame state belongs to WmThread. No waiting in hooks or worker callbacks.
double PumpFrames() {
    double now=FrameNow();
    if(slide.outgoing && slide.due && slide.due<=now) TickSlide();
    if(movingFrames) TickMotion();
    if(nativeDue && nativeDue<=now) {
        nativeDue=NextFrame(nativeDue,now,Period(MonFromHwnd(g_msHwnd)));
        SendMessageW(g_hwnd,WM_TIMER,TIMER_NATIVE,0);
    }
    if(dragDue && dragDue<=now) {
        dragDue=NextFrame(dragDue,now,Period(MonFromPt(drag.pt)));
        SendMessageW(g_hwnd,WM_TIMER,TIMER_DRAG,0);
    }
    double due=0;
    auto take=[&](double v){if(v>0 && (!due || v<due)) due=v;};
    take(slide.due); take(nativeDue); take(dragDue);
    if(movingFrames) for(auto* n:g_wins) if(n->animStart) take(n->animNext);
    return due;
}

DWORD WINAPI WmThread(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (!S.noSlides) gpu.Init();

    WNDCLASSW wc{};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"PebbleShellTiling";
    RegisterClassW(&wc);
    g_hwnd = CreateWindowExW(WS_EX_TOOLWINDOW, wc.lpszClassName, L"", WS_POPUP,
                             0, 0, 0, 0, nullptr, nullptr, wc.hInstance,
                             nullptr);

    WNDCLASSW badgeWc{};
    badgeWc.lpfnWndProc = BadgeProc;
    badgeWc.hInstance = wc.hInstance;
    badgeWc.lpszClassName = badgeClass;
    RegisterClassW(&badgeWc);
    EnumWindows(RecoverWindow, 0);
    InitWorld();
    RequestRefresh(WindowsChanged);

    SetTimer(g_hwnd,TIMER_BADGE,200,nullptr);

    StartKbThread();
    SetPropW(g_hwnd, L"WP.Mode", (HANDLE)(UINT_PTR)(S.floatAll ? 2 : 1));
    const DWORD ranges[][2] = {
        {EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND},
        {EVENT_SYSTEM_MOVESIZESTART, EVENT_SYSTEM_MOVESIZEEND},
        {EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND},
        {EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE},
        {EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE},
        {EVENT_OBJECT_UNCLOAKED, EVENT_OBJECT_UNCLOAKED},
    };
    for (auto& r : ranges)
        if (HWINEVENTHOOK hk = SetWinEventHook(r[0], r[1], nullptr,
                                               WinEventProc, 0, 0,
                                               WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS))
            g_evHooks.push_back(hk);

    SetTimer(g_hwnd, TIMER_SWEEP, 2000, nullptr);
    if (S.focusFollowsCursor) SetTimer(g_hwnd, TIMER_FFC, 100, nullptr);

    HANDLE waits[]={g_stop,CreateWaitableTimerExW(nullptr,nullptr,2,TIMER_MODIFY_STATE|SYNCHRONIZE)};
    if(!waits[1]) waits[1]=CreateWaitableTimerW(nullptr,FALSE,nullptr);
    for (;;) {
        RebuildSnapshot();  // what the mouse hook thread decides from
        double due=PumpFrames();
        DWORD count=1,timeout=INFINITE;
        if(due) {
            double remaining=std::max(0.,due-FrameNow());
            LARGE_INTEGER rel{};
            rel.QuadPart=-std::max<LONGLONG>(1,LONGLONG(remaining*10000));
            if(waits[1] && SetWaitableTimer(waits[1],&rel,0,nullptr,nullptr,FALSE)) count=2;
            else timeout=DWORD(std::ceil(remaining));
        }
        DWORD r=MsgWaitForMultipleObjectsEx(count,waits,timeout,QS_ALLINPUT,MWMO_INPUTAVAILABLE);


        if (r == WAIT_OBJECT_0) break;
        MSG msg;
        bool quit = false;
        int budget=128;
        while (budget-- && PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            // Periodically yield under sustained mouse and location events.
            if (msg.message == WM_QUIT) {
                quit = true;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (quit) break;
    }

    if(waits[1]) CloseHandle(waits[1]);
    for (auto hk : g_evHooks) UnhookWinEvent(hk);
    g_evHooks.clear();
    EndSlide();
    StopKbThread();
    UnmanageAll();
    RestoreTransitions(true);
    for (auto& w : g_wss) delete w->root;
    g_wss.clear();
    g_mons.clear();
    for (auto& b : badges) if (b.window) DestroyWindow(b.window);
    UnregisterClassW(badgeClass,wc.hInstance);

    RestoreShellTrays();
    RemovePropW(g_hwnd, L"WP.Mode");
    RemovePropW(g_hwnd, L"WP.WinUse");
    RemovePropW(g_hwnd,L"GlazePaused");
    DestroyWindow(g_hwnd);
    g_hwnd = nullptr;
    UnregisterClassW(wc.lpszClassName, wc.hInstance);
    gpu={};
    CoUninitialize();
    return 0;
}


BOOL TilingInit() {


    LoadSettings();
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stop) return FALSE;
    g_thread = CreateThread(nullptr, 0, WmThread, nullptr, 0, nullptr);
    if (g_thread) return TRUE;
    CloseHandle(g_stop);
    g_stop = nullptr;
    return FALSE;
}

void TilingUninit() {

    if (g_stop) SetEvent(g_stop);
    if (g_thread) {
        // Continue processing sent messages while the window manager restores application windows.
        // Leave posted input and quit messages in the queue.
        while (MsgWaitForMultipleObjectsEx(1, &g_thread, INFINITE, QS_SENDMESSAGE,
                                           MWMO_INPUTAVAILABLE) == WAIT_OBJECT_0 + 1) {
            MSG msg;
            PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE | PM_QS_SENDMESSAGE);
        }
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_stop) {
        CloseHandle(g_stop);
        g_stop = nullptr;
    }
}

void TilingSettingsChanged() {
    if (g_hwnd) PostMessageW(g_hwnd, WM_APP_RELOAD, 0, 0);
}

}  // namespace WPTiling

static bool g_cardHost=false;

void Wh_ModBeforeUninit() { if (g_cardHost) WPCards::CardsBeforeUninit(); }
BOOL Wh_ModInit() {
    WCHAR module[MAX_PATH]{};
    if (!GetModuleFileNameW(nullptr,module,MAX_PATH)) return FALSE;
    if (_wcsicmp(PathFindFileNameW(module),L"windhawk.exe")!=0) {
        g_cardHost=true;
        return WPCards::CardsInit();
    }
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) && sessionId == 0) {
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
        if (wcscmp(argv[i], L"-service") == 0 || wcscmp(argv[i], L"-service-start") == 0 ||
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
        g_toolModProcessMutex = CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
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

        IMAGE_DOS_HEADER* dosHeader = (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
        IMAGE_NT_HEADERS* ntHeaders = (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);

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
    if (g_cardHost) return WPCards::CardsAfterInit();
    if (!g_isToolModProcessLauncher) {
        return;
    }

    WCHAR currentProcessPath[MAX_PATH];
    switch (GetModuleFileName(nullptr, currentProcessPath, ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }

    WCHAR commandLine[MAX_PATH + 2 + (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath, WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandle(L"kernel32.dll");
        if (!kernelModule) {
            Wh_Log(L"No kernelbase.dll/kernel32.dll");
            return;
        }
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine, LPSECURITY_ATTRIBUTES lpProcessAttributes,
        LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles, DWORD dwCreationFlags, LPVOID lpEnvironment,
        LPCWSTR lpCurrentDirectory, LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation,
        PHANDLE hRestrictedUserToken);
    CreateProcessInternalW_t pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule, "CreateProcessInternalW");
    if (!pCreateProcessInternalW) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFO si{
        .cb = sizeof(STARTUPINFO),
        .dwFlags = STARTF_FORCEOFFFEEDBACK,
    };
    PROCESS_INFORMATION pi;
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine, nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                 nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {

    if (g_cardHost) return WPCards::CardsSettingsChanged();
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {

    if (g_cardHost) return WPCards::CardsUninit();
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}

#elif defined(WP_STANDALONE)

int wmain(int argc, wchar_t** argv) {
    int seconds = argc > 1 ? _wtoi(argv[1]) : 8;
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    HANDLE t = CreateThread(nullptr, 0, UiThread, nullptr, 0, nullptr);
    DWORD r = WaitForSingleObject(t, seconds * 1000);
    DIAG(L"ui thread %ls\n", r == WAIT_OBJECT_0 ? L"ended early" : L"was running");
    SetEvent(g_stop);
    WaitForSingleObject(t, 10000);
    DIAG(L"stopped\n");
    return 0;
}

#else  // WP_TEST: render every surface kind to PNG files with sample data

static void SavePng(Surface& s, const wchar_t* path) {
    D2D1_BITMAP_PROPERTIES1 bp{{DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED}, s.dpi, s.dpi,
                               D2D1_BITMAP_OPTIONS_CPU_READ | D2D1_BITMAP_OPTIONS_CANNOT_DRAW, nullptr};
    ComPtr<ID2D1Bitmap1> cpu;
    if (FAILED(G.dc->CreateBitmap({UINT(s.pw), UINT(s.ph)}, nullptr, 0, &bp, &cpu))) return;
    cpu->CopyFromBitmap(nullptr, s.target.Get(), nullptr);
    D2D1_MAPPED_RECT mr;
    if (FAILED(cpu->Map(D2D1_MAP_OPTIONS_READ, &mr))) return;
    ComPtr<IWICStream> st;
    ComPtr<IWICBitmapEncoder> enc;
    ComPtr<IWICBitmapFrameEncode> fr;
    G.wic->CreateStream(&st);
    st->InitializeFromFilename(path, GENERIC_WRITE);
    G.wic->CreateEncoder(GUID_ContainerFormatPng, nullptr, &enc);
    enc->Initialize(st.Get(), WICBitmapEncoderNoCache);
    enc->CreateNewFrame(&fr, nullptr);
    fr->Initialize(nullptr);
    fr->SetSize(s.pw, s.ph);
    WICPixelFormatGUID f = GUID_WICPixelFormat32bppPBGRA;
    fr->SetPixelFormat(&f);
    fr->WritePixels(s.ph, mr.pitch, mr.pitch * s.ph, mr.bits);
    fr->Commit();
    enc->Commit();
    cpu->Unmap();
}

// Paint a background and the surface over it so transparency is visible.
static void Shot(Surface& s, const wchar_t* path, Col bg) {
    Resize(s, s.pw, s.ph);
    for (int i = 0; i < 2; i++) {  // second pass settles hover/layout state
        g_cur = &s;
        G.dc->SetTarget(s.target.Get());
        G.dc->SetDpi(s.dpi, s.dpi);
        G.dc->BeginDraw();
        G.dc->Clear(bg.d2d());
        DrawSurface(s);
        G.dc->EndDraw();
        G.dc->SetTarget(nullptr);
    }
    SavePng(s, path);
}

#ifdef WP_TEST_DLL
extern "C" __declspec(dllexport) int CheckUsage() {
    int flags=aiMask.load()<<8;
    try {
        auto a=LocalCodexUsage(), b=LocalClaudeUsage();
        AgyPoll q;
        AiUsage c;
        if (aiMask.load()&(1u<<AiGravity)) while (!q.step(c)) Sleep(50);
        for (int i=0;i<2;++i) {
            if (a.left[i]>=0) flags|=1<<i;
            if (b.left[i]>=0) flags|=4<<i;
            if (c.left[i]>=0) flags|=16<<i;
        }
    } catch (...) {return -1;}
    return flags;
}
extern "C" __declspec(dllexport) int CheckMiniFilter() {
    HWND h=CreateWindowExW(WS_EX_NOACTIVATE,L"STATIC",L"",WS_POPUP,0,0,120,80,nullptr,nullptr,nullptr,nullptr);
    if (!h) return -1;
    ShowWindow(h,SW_SHOWMINNOACTIVE);
    DwmFlush();
    int result=MiniCandidate(h)?1:0;
    SetWindowLongPtrW(h,GWL_EXSTYLE,WS_EX_NOACTIVATE|WS_EX_TOOLWINDOW);
    if (!MiniCandidate(h)) result|=2;
    SetWindowLongPtrW(h,GWL_EXSTYLE,WS_EX_NOACTIVATE);
    ShowWindowAsync(h,SW_HIDE);
    MSG msg;
    while (PeekMessageW(&msg,h,0,0,PM_REMOVE)) DispatchMessageW(&msg);
    if (IsIconic(h) && !IsWindowVisible(h) && !MiniCandidate(h)) result|=4;
    DestroyWindow(h);
    return result;
}
// Use children of a hidden owner to exercise Win32 restore without touching user windows.
extern "C" __declspec(dllexport) int CheckRestore() {
    HWND parent=CreateWindowExW(WS_EX_TOOLWINDOW|WS_EX_NOACTIVATE,L"STATIC",L"",WS_POPUP,
        0,0,1200,800,nullptr,nullptr,nullptr,nullptr);
    if (!parent) return -1;
    int passed=0;
    for (int i=0;i<3;++i) {
        HWND h=CreateWindowExW(0,L"STATIC",L"",WS_CHILD|WS_VISIBLE|WS_CAPTION|WS_THICKFRAME|WS_MAXIMIZEBOX|WS_MINIMIZEBOX,
            12+i*3,15+i*4,i?512:1160,i?370:775,parent,nullptr,nullptr,nullptr);
        if (!h) continue;
        RECT before{},after{};
        GetWindowRect(h,&before);
        if (i==2) ShowWindow(h,SW_SHOWMAXIMIZED);
        ShowWindow(h,SW_SHOWMINNOACTIVE);
        bool minimized=IsIconic(h);
        ShowWindow(h,FloatRestoreCommand(h));
        GetWindowRect(h,&after);
        if (minimized && !IsIconic(h) && (i==2?IsZoomed(h):EqualRect(&before,&after))) passed|=1<<i;
    }
    DestroyWindow(parent);
    return passed;
}
extern "C" __declspec(dllexport) int RunPreview(const wchar_t* dir) {
    wchar_t* argv[]={nullptr,const_cast<wchar_t*>(dir)};
    int argc=2;
#else
int wmain(int argc, wchar_t** argv) {
#endif
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    std::wstring out = argc > 1 ? argv[1] : L".";
    for (int i = 2; i + 1 < argc; i += 2) g_testSettings[argv[i]] = argv[i + 1];
    g_noAnimations = true;
    LoadConfig();
    if (!InitGfx()) return 1;
    RefreshMonitors();
    g_mons.resize(1);
    g_mons[0].rc = {0, 0, 1920, 1080};
    g_mons[0].dpi = 96;
    ApplyTheme();
    g_barRects.assign(1, {});
    // sample data
    PollStats();
    PollStats();
    g_stats.hasBattery = true;
    g_stats.battery = 92;
    g_stats.charging = true;
    g_audio.volume = 0.6f;
    S.now = {2026, 4, 6, 11, 23, 47, 0, 0};
    S.activeApp = L"GNOME Tweaks";
    S.activeTitle = L"org.gnome.tweaks";
    S.activeWnd = nullptr;
    S.hasMedia = true;
    S.playing = true;
    S.title = L"Deep Deeper";
    S.artist = L"EastNewSound";
    S.position = 181;
    S.duration = 264;
    S.mediaRead = NowMs();
    S.bluetooth = 1;
    S.wlan = true;
    S.online = true;
    S.network = L"home";
    S.brightness = 69;
    int64_t nowT = (int64_t)time(nullptr);
    S.notes = {{1, L"Discord", L"Test notification with body image", L"This notification should contain your user account picture", L"", nowT - 18 * 60},
               {2, L"Shell", L"Music Recognized", L"iro ha niohe do chirinuru wo", L"", nowT - 32 * 60},
               {3, L"Shell", L"Music Recognized", L"Panda Panda - szklarnia", L"", nowT - 40 * 60},
               {4, L"Settings", L"Upscale?", L"Image resolution (2588x752) is lower than screen resolution (1920x1080)", L"", nowT - 86400 - 60}};
    S.access = 1;
    SB.expanded[L"Settings"] = true;
    g_tiling.ws.clear();
    int ids[] = {1, 2, 3, 4, 5, 6, 7};
    int counts[] = {1, 2, 0, 1, 0, 0, 3};
    for (int i = 0; i < 7; i++) {
        Ws w;
        w.idx = i;
        w.id = ids[i];
        w.count = counts[i];
        w.shown = i == 1;
        g_tiling.ws.push_back(w);
    }
    auto shoot = [&](Kind k, int w, int h, const wchar_t* name, Col bg, float mx = -1, float my = -1) {
        Surface s;
        s.kind = k;
        s.mon = 0;
        s.dpi=96*(k==Kind::Bar?BarScale():(k==Kind::Sidebar || k==Kind::Osd)?PanelScale():1.f);
        s.pw = w;
        s.ph = h;
        s.shown = true;
        if (mx >= 0) { s.in.inside = true; s.in.x = mx; s.in.y = my; }
        if (std::wstring(name)==L"drag-layout.png" || std::wstring(name)==L"drop-layout.png") {
            s.in.px=570; s.in.py=297;
            s.in.click=std::wstring(name)==L"drop-layout.png";
            s.in.down=!s.in.click;
            s.in.cx=mx; s.in.cy=my;
        }
        if (std::wstring(name)==L"same-column.png") {
            s.in.px=570; s.in.py=213;
            s.in.click=true; s.in.cx=mx; s.in.cy=my;
        }
        if (std::wstring(name)==L"media-toggle.png") {
            s.in.click=true; s.in.cx=mx; s.in.cy=my;
        }
        if (std::wstring(name).ends_with(L"-scroll.png")) s.in.wheel=-3;
        if (std::wstring(name)==L"devices-click.png") { s.in.px=s.in.x=s.in.cx=200; s.in.py=s.in.y=s.in.cy=265; s.in.click=true; s.in.inside=true; }
        if (std::wstring(name)==L"note-drag.png") { s.in.px=300; s.in.py=345; s.in.x=s.in.cx=140; s.in.y=s.in.cy=348; s.in.down=true; }
        if (std::wstring(name)==L"todo-swipe.png" || std::wstring(name)==L"todo-release.png") {
            s.in.px=275; s.in.py=745;
            s.in.x=s.in.cx=145; s.in.y=s.in.cy=745;
            s.in.click=std::wstring(name)==L"todo-release.png";
            s.in.down=!s.in.click;
        }
        Resize(s, w, h);
        Shot(s, (out + L"\\" + name).c_str(), bg);
        ReleaseTarget(s);
    };
    Col wall = Hex(L"#3a2f45");
    {
        for (auto file : {L"notepad.exe",L"calc.exe",L"mspaint.exe",L"cmd.exe"}) {
            auto path=std::wstring(L"C:\\Windows\\System32\\")+file;
            miniTasks.push_back({nullptr,0,++miniNext,L"Not Defteri",L"Proje notları.txt",ShellItemIcon(path)});
        }
        miniMode=true;
        DetectAiApps();
        for (int i=0;i<AiCount;++i) {
            S.usage[i].left[0]=i==2?-1:68-i*19;
            S.usage[i].left[1]=80-i*23;
            S.usage[i].sampled=time(nullptr);
        }
        miniPopup=miniTasks.front().id;
        shoot(Kind::Bar,1920,(int)(Hb()+BarMargin()*2),L"floating-bar.png",wall,76,20);
#ifdef WP_TEST_DLL
        auto media=g_barRects[0].media;
        for (int click=0;click<2;++click) {
            auto before=g_cmds.size();
            g_shared.hasMedia=true;
            shoot(Kind::Bar,1920,(int)(Hb()+BarMargin()*2),L"media-toggle.png",wall,
                  (media.left+media.right)/2,(media.top+media.bottom)/2);
            if (g_cmds.size()!=before+1 || S.popPinned || S.hoverKind!=PopKind::Media ||
                g_shared.playing!=(click==0)) return 23;
        }
        g_cmds.clear(); // no real player commands
#endif
        shoot(Kind::Bar,1366,(int)(Hb()+BarMargin()*2),L"floating-compact.png",wall);
        auto allApps=aiMask.load();
        aiMask=allApps&~(1u<<AiClaude);
        shoot(Kind::Bar,1920,(int)(Hb()+BarMargin()*2),L"floating-two.png",wall);
        aiMask=allApps;
        S.popKind=PopKind::AiUsagePanel;
        for (int i=0;i<AiCount;++i) if (aiMask.load()&(1u<<i)) {
            aiPopup=i;
            shoot(Kind::Popup,276,188,Fmt(L"ai-%d.png",i).c_str(),wall);
            if (i==0) {
                auto saved=S.usage[i].sampled;
                for (int seconds : {300,7200,0}) {
                    S.usage[i].sampled=seconds?time(nullptr)-seconds:0;
                    shoot(Kind::Popup,276,188,Fmt(L"age-%d.png",seconds).c_str(),wall);
                }
                S.usage[i].sampled=saved;
            }
        }
        S.popKind=PopKind::TaskPreview;
        shoot(Kind::Popup,340,244,L"floating-preview.png",wall);
        S.popKind=PopKind::TaskMenu;
        shoot(Kind::Popup,274,285,L"floating-menu.png",wall,100,120);
        S.popKind=PopKind::None;
        S.hoverKind=PopKind::None;
        for (auto& term:Terminals()) {
            if (!ShellItemIcon(term.icon,32) && term.icon!=term.path) ShellItemIcon(term.path,32);
        }
        SS.open=true;
        SS.page=2;
        shoot(Kind::Settings,980,700,L"layout.png",wall);
        shoot(Kind::Settings,980,700,L"drag-layout.png",wall,350,208);
        shoot(Kind::Settings,980,700,L"drop-layout.png",wall,350,208);
        if (barOrder.zone[0].empty() || barOrder.zone[0].front()!=BMusic) return 22;
        barOrder=DefaultOrder();
        shoot(Kind::Settings,980,700,L"same-column.png",wall,570,336);
        if (barOrder.zone[1][2]!=BAi) return 24;
        barOrder=DefaultOrder();
        SS.page=3;
        shoot(Kind::Settings,980,860,L"buttons.png",wall);
        SS.open=false;
        auto oldOrder=barOrder;
        MovePart(barOrder,BMusic,0,0);
        MovePart(barOrder,BTools,2,0);
        MovePart(barOrder,BClock,1,0);
        if (!(DecodeOrder(EncodeOrder(barOrder))==barOrder)) return 21;
        shoot(Kind::Bar,1920,(int)(Hb()+BarMargin()*2),L"reordered.png",wall);
        barOrder=oldOrder;
#ifdef WP_TEST_DLL
        auto saved=C;
        for (int pct:{100,90,80,70}) {
            C.barScale=pct;
            C.panelScale=pct;
            C.popupScale=100;
            C.barHeight=40;
            if (BarPixels(96)!=pct*40/100 || BarPixels(144)!=pct*60/100) return 31;
            shoot(Kind::Bar,1366,BarPixels(96),Fmt(L"bar-%d.png",pct).c_str(),wall);
            S.popKind=PopKind::AiUsagePanel;
            aiPopup=0;
            shoot(Kind::Popup,int(std::lround(276*PopupZoom())),int(std::lround(188*PopupZoom())),
                  Fmt(L"panel-%d.png",pct).c_str(),wall);
            S.popKind=PopKind::None;
            S.sidebarOpen=true;
            shoot(Kind::Sidebar,int(std::ceil((C.sidebarWidth+16)*PanelScale())),int(1040*PanelScale()),
                  Fmt(L"sidebar-%d.png",pct).c_str(),wall);
            S.sidebarOpen=false;
        }
        SS.open=true; SS.page=1;
        C.barScale=90; C.panelScale=80;
        shoot(Kind::Settings,980,700,L"scales.png",wall);
        SS.open=false; C=saved;
        for (int height:{28,52,64}) {
            C.barHeight=height;
            shoot(Kind::Bar,1366,BarPixels(96),Fmt(L"height-%d.png",height).c_str(),wall);
        }
        C=saved;
#endif
        miniTasks.clear();
        shoot(Kind::Bar,1920,(int)(Hb()+BarMargin()*2),L"floating-empty.png",wall);
        miniMode=false;
    }
#ifdef WP_TEST_DLL
    return 0;
#endif
    shoot(Kind::Bar, 1920, (int)(Hb() + BarMargin() * 2), L"bar.png", wall);
    {  // every bar button, a running stopwatch by the clock and do not disturb on
        SB.swRunning = true;
        SB.swStart = NowMs() - 754000;
        g_dnd = true;
        shoot(Kind::Bar, 1920, (int)(Hb() + BarMargin() * 2), L"bar-tools.png", wall);
        SB.swRunning = false;
        g_dnd = false;
    }
    auto original = C;
    for (auto style : {L"transparent",L"simplePills",L"pills"}) {
        C.barStyle=style;
        shoot(Kind::Bar,1920,(int)Hb(),Fmt(L"%s.png",style).c_str(),wall);
    }
    C.showPicker=C.showScreenshot=false;
    shoot(Kind::Bar,1920,(int)Hb(),L"theme-only.png",wall);
    C=original;
    {  // a second monitor with the simple bar
        auto mons = g_mons;
        g_mons.resize(2, g_mons[0]);
        C.mainMonitor = L"2";
        C.secondaryBar = L"simple";
        shoot(Kind::Bar, 1920, (int)(Hb() + BarMargin() * 2), L"bar-simple.png", wall);
        g_mons = mons;
        C = original;
    }
    for (int c = 0; c < 4; c++) {
        Surface cs;
        cs.kind = Kind::Corner;
        cs.mon = c;
        cs.dpi = 96;
        cs.pw = cs.ph = 23;
        cs.shown = true;
        Resize(cs, 23, 23);
        Shot(cs, (out + Fmt(L"\\corner%d.png", c)).c_str(), Hex(L"#ff00ff"));
        ReleaseTarget(cs);
    }
    S.popKind = PopKind::Resources;
    shoot(Kind::Popup, (int)PopupSize(S.popKind).width + 20, (int)PopupSize(S.popKind).height + 20, L"popup-resources.png", wall);
    S.popKind = PopKind::Media;
    shoot(Kind::Popup, 460, 180, L"popup-media.png", wall);
    S.popKind = PopKind::Clock;
    shoot(Kind::Popup, 280, 116, L"popup-clock.png", wall);
    S.popKind = PopKind::Clipboard;
    g_clips.clear();
    for (auto t : {L"git commit -m \"bar buttons\"", L"https://github.com/end-4/dots-hyprland", L"Pinned: the address for the meeting, Friday 14:00, second floor", L"Merhaba, akşam görüşelim mi?"}) {
        ClipItem c;
        c.id = ++g_clipSeq;
        c.text = t;
        g_clips.push_back(c);
    }
    g_clips[2].pinned = true;
    shoot(Kind::Popup, (int)PopupSize(S.popKind).width + 20, (int)PopupSize(S.popKind).height + 20, L"popup-clipboard.png", wall);
    g_clips.clear();
    S.popKind = PopKind::Calculator;
    CP.expr = L"128*3-24/4";
    shoot(Kind::Popup, (int)PopupSize(S.popKind).width + 20, (int)PopupSize(S.popKind).height + 20, L"popup-calc.png", wall);
    CP = {};
    g_osdKind = 0;
    g_osdUntil = NowMs() + 100000;
    shoot(Kind::Osd, 200, 70, L"osd.png", wall);
    S.sidebarOpen = true;
    S.sidebarMon = 0;
    shoot(Kind::Sidebar, 480, 1040, L"sidebar.png", wall);
    {  // volume at 100 % (one icon only) and the output device list
        float vol = g_audio.volume;
        g_audio.volume = 1;
        SB.devicesOpen = true;
        SB.devices = {{L"a", L"Speakers (Realtek(R) Audio)", true}, {L"b", L"Headphones (WH-1000XM4)", false}};
        shoot(Kind::Sidebar, 480, 1040, L"sidebar-devices.png", wall);
        g_osdKind = 0;
        shoot(Kind::Sidebar, 480, 1040, L"devices-click.png", wall);
        fwprintf(stderr, L"DEVCLICK osdKind=%d text=%ls\n", g_osdKind, g_osdText.c_str());
        SB.devicesOpen = false;
        SnapAnim(Key("sb-devices"), 0);
        SB.devices.clear();
        g_audio.volume = vol;
    }
    {  // a notification dragged 160 px to the left: it follows and fades
        shoot(Kind::Sidebar, 480, 1040, L"note-drag.png", wall);
    }
    SB.clearing = S.notes;
    SB.clearStart = NowMs()-195;
    shoot(Kind::Sidebar,480,1040,L"clear-slide.png",wall);
    SB.clearing.clear();
    SB.tab = 1;
    g_todos = {{L"Short task"}, {L"With a sufficiently long task, this text should wrap over three lines before showing the arrow. More detail follows here so the last part stays hidden until the row expands."}};
    shoot(Kind::Sidebar, 480, 1040, L"todo.png", wall);
    g_todos.back().expanded = true;
    shoot(Kind::Sidebar, 480, 1040, L"todo-open.png", wall);
    if (argc <= 2) {
        shoot(Kind::Sidebar,480,1040,L"todo-swipe.png",wall);
        shoot(Kind::Sidebar,480,1040,L"todo-release.png",wall);
        if (g_todos.size()!=1 || g_todos.front().text==L"Short task") return 13;
        for(int j=0;j<15;j++) g_todos.push_back({Fmt(L"Task %d",j+1)});
        shoot(Kind::Sidebar,480,1040,L"todo-scroll.png",wall,215,780);
        if (SB.taskScroll[0]<=0) return 15;
        for(int j=0;j<15;j++) S.notes.push_back({uint32_t(80+j),Fmt(L"Item %d",j+1),L"Reminder",L"Sample",L"",nowT});
        shoot(Kind::Sidebar,480,1040,L"notes-scroll.png",wall,215,430);
        if (SB.scroll<=0) return 16;
    }
    {
        HICON hi = LoadIconW(nullptr, IDI_APPLICATION), hw = LoadIconW(nullptr, IDI_WARNING), hq = LoadIconW(nullptr, IDI_INFORMATION);
        g_tray = {{nullptr, 1, 0, 4, hi}, {nullptr, 2, 0, 4, hw}, {nullptr, 3, 0, 4, hq}, {nullptr, 4, 0, 4, hi}};
        // Exercise a real drag release, then simulate a restart with a new icon ID.
        Surface drag{};
        drag.dpi=96; drag.ph=40; drag.traySplit=100;
        g_tray[0].identity=L"sample|1";
        drag.trayHits.push_back({R(40,5,26,26),g_tray[0].identity});
        drag.in.px=50; drag.in.py=18; drag.in.cx=120; drag.in.cy=18; drag.in.click=true;
        HandleTrayDrag(drag);
        if (trayPins.size()!=1 || drag.in.click) return 11;
        g_tray[0].identity=L"sample|27";
        g_tray[0].pin.clear();
        MatchTrayPins(g_tray);
        if (g_tray[0].pin!=L"sample|1") return 12;
        auto previousStyle = C.barStyle;
        C.barStyle = L"pills";
        g_tray[1].identity = g_tray[1].pin = L"second|2";
        trayPins.push_back(g_tray[1].pin);
        shoot(Kind::Bar,1920,(int)Hb(),L"modern-tray.png",wall);
        trayPins.pop_back();
        g_tray[1].pin.clear();
        C.barStyle = previousStyle;
        shoot(Kind::Bar, 1920, (int)(Hb()+BarMargin()*2), L"bar-pinned.png",wall);
        g_trayOpen = true;
        shoot(Kind::Bar, 1920, (int)(Hb() + BarMargin() * 2), L"bar-tray.png", wall);
        g_trayOpen = false;
        drag.trayHits.push_back({R(110,5,26,26),g_tray[0].identity});
        drag.in.px=120; drag.in.cx=50; drag.in.click=true;
        HandleTrayDrag(drag);
        if (!trayPins.empty() || !g_tray[0].pin.empty()) return 14;
        g_ov = {{0, 1, false, {}}, {1, 2, true, {{nullptr, {0, 0, 960, 1080}}, {nullptr, {960, 0, 1920, 1080}}}}, {2, 3, false, {{nullptr, {100, 100, 1820, 980}}}}, {3, 4, false, {}}, {4, 5, false, {}}, {5, 6, false, {}}, {6, 7, false, {}}};
    }
    S.overviewOpen = true;
    S.overviewMon = 0;
    shoot(Kind::Overview, 1920, 1080, L"overview.png", wall);
    OV.query=L"test";
    for (int j=1;j<=30;j++) g_apps.push_back({Fmt(L"Test %d",j),L"",L"test"});
    shoot(Kind::Overview,1280,720,L"search-scroll.png",wall,620,88);
    if (OV.first!=9 || OV.selected!=9) return 17;
    {  // the search field with part of its text selected (shared text editor)
        OV.query = L"visual studio";
        auto& e = EditOf(OV.query);
        e.anchor = 0;
        e.caret = 6;
        e.changed = NowMs();
        shoot(Kind::Overview, 1280, 720, L"search-select.png", wall);
        AM.items = {{1, L"Aç", L"open"}, {2, L"Yönetici olarak çalıştır", L"runas"}, {3, L"Dosya konumunu aç", L"openfilelocation"}, {4, L"Başlangıca sabitle", L"pintostartscreen"}, {5, L"Kaldır", L"uninstall"}};
        AM.open = true;
        AM.at = {560, 150};
        shoot(Kind::Overview, 1280, 720, L"search-menu.png", wall);
        CloseAppMenu();
        OV.query = L"test";
    }
    S.sessionOpen = true;
    shoot(Kind::Session, 1920, 1080, L"session.png", wall);
    SS.open = true;
    for (int pg = 0; pg < 3; pg++) {
        SS.page = pg;
        shoot(Kind::Settings, 980, pg ? 1800 : 700, Fmt(L"settings%d.png", pg).c_str(), wall);  // Bar and Interface in full
    }
    for (auto [k, v] : std::initializer_list<std::pair<const wchar_t*, const wchar_t*>>{
             {L"shortcuts[0].combo", L"Win+Q"}, {L"shortcuts[0].action", L"close"}, {L"shortcuts[1].combo", L"Win+H"},
             {L"shortcuts[1].action", L"focus-left"}, {L"shortcuts[2].combo", L"Win+L"}, {L"shortcuts[2].action", L"focus-right"},
             {L"shortcuts[3].combo", L"Win+1"}, {L"shortcuts[3].action", L"focus-workspace"}, {L"innerGap", L"10"},
             {L"outerGap", L"10"}, {L"focusBorders", L"1"}, {L"activeBorderColor", L"#8dbcff"}, {L"fullscreenMode", L"autoHide"}})
        g_testSettings[k] = v;
    for (int pg = 3; pg < 5; pg++) {  // Tiling, Shortcuts
        SS.page = pg;
        shoot(Kind::Settings, 980, 1500, Fmt(L"settings%d.png", pg).c_str(), wall);
    }
    return 0;
}

#endif
