// ==WindhawkMod==
// @id              dynamic-island-shelf
// @name            Dynamic Island Shelf
// @name:tr-TR      Dosya Rafı
// @description     Drop files on an island at the top of the screen to turn them into PDFs, merge or zip them. With reminders, clipboard, quick controls and an optional rounded taskbar
// @description:tr-TR Dosyaları ekranın üstündeki adaya bırak; PDF yap, birleştir, sıkıştır. Hatırlatıcı, pano, denetimler ve isteğe bağlı yuvarlak alt çubuk da var
// @version         4.0
// @author          Nmuysa171
// @github          https://github.com/Nmuysa171
// @include         windhawk.exe
// @include         explorer.exe
// @compilerOptions -lole32 -loleaut32 -lshell32 -lshlwapi -lgdi32 -lgdiplus -ldwmapi -lwindowscodecs -luuid -lpdh -lshcore -lruntimeobject -lwinhttp -lwlanapi -lwinmm -lversion -lcomctl32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Dynamic Island Shelf

**Drop files on the top of your screen. Get a PDF back.**

I wanted one quiet place at the top of my screen for the small things I do all
day: park a few files, turn them into a PDF, check the time, note a reminder.
So the island stays tiny until I rest the mouse on it, and gets out of the way
when I move on. If you like, it also gives the taskbar the same look: a short
rounded bar at the bottom.

![Opening the island and switching tabs](https://raw.githubusercontent.com/Nmuysa171/windhawk-mods/35f51a8b9b1b226e8ec435ff3944e96f1eb3d9bf/images/demo.gif)

**On this page:** [Quick start](#quick-start) ·
[Files](#files) · [Calendar and reminders](#calendar-and-reminders) ·
[Other tabs](#the-other-tabs) · [Closed island](#the-closed-island) ·
[Bottom bar](#the-bottom-bar) · [Settings](#all-settings) ·
[Privacy](#privacy-and-what-the-mod-changes) · [Questions](#questions)

## Quick start

1. Install the mod. The island appears at the top center of the screen.
2. **Rest the mouse on it** for a moment, click it, or press
   **Ctrl+Shift+Space**. Just passing over it does not open it.
3. Pick a tab with the round icons at the top left.
4. Move the mouse away and it closes by itself.

| I want to... | Do this |
|---|---|
| Put files on the shelf | Drag them onto the island |
| Turn files into a PDF at once | Drag them onto the island and drop them on **To PDF** |
| Set a reminder | Calendar tab, type `call mom 18:00`, press Enter |
| Paste something I copied earlier | Clipboard tab, click it |
| Open a favorite app | Quick access tab, click it |
| Get the rounded taskbar | Settings, **Bottom bar**, turn it on |

## Files

![Files tab](https://raw.githubusercontent.com/Nmuysa171/windhawk-mods/35f51a8b9b1b226e8ec435ff3944e96f1eb3d9bf/images/files.png)

**Adding files.** Drag them from anywhere onto the island. The **Paste** button
takes files you copied, or saves a copied picture as a file. The shelf holds up
to 100 files and remembers them after a restart.

While you drag, the island opens with three places to drop on:

![Drop zones](https://raw.githubusercontent.com/Nmuysa171/windhawk-mods/35f51a8b9b1b226e8ec435ff3944e96f1eb3d9bf/images/drop.png)

- **Add to shelf** only keeps them there.
- **To PDF** makes one PDF from each file.
- **Merge into one PDF** joins everything into a single PDF.

**Choosing files.** Click a file to select it. If nothing is selected, a tool
works on every file on the shelf.

**The tools**

| Tool | What it does |
|---|---|
| **To PDF** | Word, Excel, PowerPoint, text and image files become PDFs |
| **Merge** | Joins two or more files into one PDF |
| **Word** | Turns a PDF into an editable Word document |
| **Text** | Saves the text of a PDF as a text file |
| **Split** | Saves each page of a PDF as its own file |
| **Rotate** | Turns the pages of a PDF to the right |
| **Shrink** | Makes a PDF smaller |
| **ZIP** | Packs the files into one ZIP |
| **PNG, JPG, BMP, TIFF** | Converts images, or turns PDF pages into images |

**Where the result goes.** It is saved next to the original and also lands on
the shelf, already selected. If that folder cannot be written to, it goes to
*Pictures\File Shelf*. Your originals are never changed.

**Using the result.** Drag it from the island into any app or folder. The small
buttons under the files open a file, show it in its folder, copy it, copy its
path, or take it off the shelf. Right-click a file for the same actions.
Removing a file from the shelf, or pressing **Clear**, never deletes it.

**Works with:** PDF; PNG, JPG, BMP, GIF, TIFF, WebP, HEIC, AVIF, ICO and JXR;
DOC, DOCX, RTF, ODT, TXT and HTML; XLS, XLSX, CSV and ODS; PPT, PPTX and ODP.
HEIC, WebP and AVIF need the Windows extension for that format.

**Limits:** Office files, and PDF to Word or text, need Microsoft Office on the
PC. Password protected files are skipped.

## Calendar and reminders

![Calendar, weather and reminders](https://raw.githubusercontent.com/Nmuysa171/windhawk-mods/35f51a8b9b1b226e8ec435ff3944e96f1eb3d9bf/images/calendar.png)

Type what you want to remember together with a time, then press Enter:

| You type | You are reminded |
|---|---|
| `call mom 18:00` | Today at 18:00, or tomorrow if that has passed |
| `tea in 10 min` | In ten minutes |
| `meeting tomorrow 10:00` | Tomorrow at 10:00 |
| `gym friday 7pm` | On Friday at 19:00 |
| `rent 15 december 09:00` | On that date |

You can also click a day in the calendar first and type only the text and time.
Turkish works too, for example `annemi ara yarın 18:00`.

When it is time, a small banner drops down, also over a fullscreen window. **In
10 min** asks again later, **OK** closes it:

![Reminder banner](https://raw.githubusercontent.com/Nmuysa171/windhawk-mods/35f51a8b9b1b226e8ec435ff3944e96f1eb3d9bf/images/reminder.png)

**Weather:** click the pencil, type your city and press Enter. Until you do,
nothing is sent anywhere.

## The other tabs

![Quick access](https://raw.githubusercontent.com/Nmuysa171/windhawk-mods/35f51a8b9b1b226e8ec435ff3944e96f1eb3d9bf/images/apps.png)

**Quick access** keeps your favorite apps. Press **Add**, search, and click the
apps you want. Click one to start it. Right-click to move it to the front or
remove it from the panel.

![Screen time](https://raw.githubusercontent.com/Nmuysa171/windhawk-mods/35f51a8b9b1b226e8ec435ff3944e96f1eb3d9bf/images/usage.png)

**Screen time** shows how long you used each app today and in the last 7 days.
It pauses when you have not touched the PC for 3 minutes, unless something is
playing.

![Controls](https://raw.githubusercontent.com/Nmuysa171/windhawk-mods/35f51a8b9b1b226e8ec435ff3944e96f1eb3d9bf/images/controls.png)

**Controls** has sliders for volume and brightness, and buttons for mute, Wi-Fi,
Bluetooth and live captions. Night light, airplane mode and energy saver open
their page in Windows settings.

![Notifications](https://raw.githubusercontent.com/Nmuysa171/windhawk-mods/35f51a8b9b1b226e8ec435ff3944e96f1eb3d9bf/images/notifications.png)

**Notifications** lists what is in the Windows notification center. Click one to
open its app, or remove it. Windows may ask for permission the first time.

![Clipboard](https://raw.githubusercontent.com/Nmuysa171/windhawk-mods/35f51a8b9b1b226e8ec435ff3944e96f1eb3d9bf/images/clipboard.png)

**Clipboard** shows your Win+V history. Click an entry to paste it into the
window you were using. Clipboard history must be on in Windows (press Win+V
once). Clearing the list keeps the entries you pinned.

![Media](https://raw.githubusercontent.com/Nmuysa171/windhawk-mods/35f51a8b9b1b226e8ec435ff3944e96f1eb3d9bf/images/media.png)

**Media** shows what is playing, with previous, pause and next.

![System](https://raw.githubusercontent.com/Nmuysa171/windhawk-mods/35f51a8b9b1b226e8ec435ff3944e96f1eb3d9bf/images/system.png)

**System** shows the load and temperature of the processor and graphics card,
memory, and free space on your disks. A value the PC does not report is shown as
a dash.

## The closed island

Closed, it shows the time, date, battery, and small rings for processor,
temperature, graphics card and memory. You choose which ones, and in which order.

- Over a **maximized** window it shrinks to a small clock, so it does not cover
  tabs and menus. Move the mouse to the top center to bring it back.
- In **fullscreen** it is also a small clock, or it hides completely if you turn
  that on.
- With **several monitors** it can follow the mouse, stay on the main monitor, or
  show on all of them.

## The bottom bar

![Bottom bar](https://raw.githubusercontent.com/Nmuysa171/windhawk-mods/9d53f088e61f4cbfa3585c307e19b5aa80a574ed/images/bar.png)

Off by default. Turn it on in the settings under **Bottom bar** and the Windows
11 taskbar becomes a short rounded bar, with your apps and the system tray side
by side. It is still the real taskbar: pinned apps, right-click menus, previews
and the tray work as before.

- **Make it yours:** color, transparency, corner radius, gaps, icon size, border,
  the line before the tray, and the dots under running apps.
- **Tidier:** the arrow of the hidden icons and the notification bell can be
  hidden, and "show desktop" becomes a small button at the end.
- **Out of the way:** clicks beside the bar reach the window behind it.
- **Going back:** turn it off, and the normal taskbar returns at once.

Good to know:

- It needs a horizontal Windows 11 taskbar. The widgets button is hidden while
  the bar is on.
- Use only one mod that changes the look of the taskbar. Turn off *Windows 11
  Taskbar Styler* or *Floating Taskbar* first.
- For icons that grow under the mouse, add
  [Taskbar Dock Animation](https://windhawk.net/mods/taskbar-dock-animation). To
  hide the bar only behind maximized windows, add
  [Taskbar auto-hide when maximized](https://windhawk.net/mods/taskbar-auto-hide-when-maximized).

## All settings

Open the mod in Windhawk and go to **Settings**. Changes apply when you save.

**How the island behaves**

| Setting | Default | What it does |
|---|---|---|
| Language | Automatic | English, Turkish, or the same as Windows |
| Ctrl+Shift+Space opens the island | On | Turn it off if another program needs this shortcut |
| Open delay | 350 ms | How long the mouse must rest on the island before it opens |
| Close delay | 500 ms | How long it stays open after the mouse leaves |
| Shrink over maximized windows | On | Shows only a small clock there |
| Show on every monitor | On | A closed island on top of each monitor |
| Follow the mouse between monitors | On | The island opens on the monitor you are using |

**What the island shows**

| Setting | Default | What it does |
|---|---|---|
| Closed island items | All | Clock, date, battery, CPU, temperature, GPU, RAM, in your order |
| Tabs | All | Which tabs there are, and their order |
| File tools | All | Which tools the Files tab has, and their order |
| Shelf order | Order added | Or by name, date or type |
| JPG quality | 90 | 1 to 100, higher is sharper and larger |

**Look of the island**

| Setting | Default | What it does |
|---|---|---|
| Size | 100 | 80 to 150 percent, for small or very large screens |
| Color | Empty | Your own color, such as `#101418`. The text is light, so choose a dark one |
| Opacity | 100 | 40 to 100, lower is more transparent |
| Animations | On | When off, the island opens and closes at once |
| 12-hour clock | Off | 6:30 instead of 18:30 |
| Hide completely in fullscreen | Off | No clock over games and videos. Reminders still drop down |

**Bottom bar**

| Setting | Default | What it does |
|---|---|---|
| Turn on the bottom bar | Off | The switch for everything below |
| Color | Empty | Your own color, or empty to follow the light or dark Windows theme |
| Color strength | 72 | 0 to 100, lower lets more of the background through |
| Corner radius | 15 | 0 is square, 40 is very round |
| Gap above, gap below | 2, 4 | Lifts the bar off the screen edge and sets its height |
| Space at both ends | 6 | Room before the first and after the last icon |
| App icon size | 0 | Up to 48. 0 keeps the size Windows uses |
| Corner radius of the app buttons | 10 | The highlight behind an app |
| Thin border | On | A soft line around the bar |
| Line before the tray | On | Separates the apps from the system tray |
| Dots under running apps | On | A dot for a running app, a wider one for the app in front |
| Show desktop as a small button | On | Replaces the thin line at the end of the taskbar |
| Hide the arrow of the hidden icons | On | Turn it off if you use the icons behind it |
| Hide the notification bell | On | The clock still opens the notification center |
| Clicks beside the bar reach the window below | On | The empty sides no longer block other windows |

### Ideas to try

- **Quiet:** keep only Clock in the closed island items, and turn on *Hide
  completely in fullscreen*.
![Two other looks of the bottom bar](https://raw.githubusercontent.com/Nmuysa171/windhawk-mods/1275e1b6cfaca7cfba64badbd703275e0415a297/images/bar-looks.png)

- **Navy and square** (top): color `#103A5C`, color strength 85, corner radius 5,
  space at both ends 8.
- **Plum and round** (bottom): color `#4A2545`, color strength 80, corner radius
  22, app icon size 32, space at both ends 14.
- **Glass:** set the color strength of the bottom bar to 30 and the opacity of
  the island to 85.
- **One color:** use the same color, such as `#101418`, for the island and the
  bottom bar.
- **Large screen:** set the island to 125 and the app icons to 32.

**To hide a tab you do not need,** delete its row in **Tabs**. An empty list
shows everything.

## Privacy and what the mod changes

- **Weather** is the only thing that uses the internet. After you type a city,
  and only while the Calendar tab is open, its name is sent to
  geocoding-api.open-meteo.com and the coordinates it returns to
  api.open-meteo.com, at most every 30 minutes (5 after a failed try). Remove the
  Calendar tab to turn it off. Everything else stays on this PC.
- **Screen time** is counted only while its tab is in the settings. Removing the
  tab stops the counting and deletes the data.
- **Word setting:** while a PDF is read through Word, the mod sets Word's
  `DisableConvertPdfWarning` registry value, because Word's question would block
  the hidden window. The old value is put back when the job ends, or at the next
  start if the process was killed.

## Questions

**The island does not open.** Keep the mouse still on it for a moment, or click
it. You can make the open delay shorter in the settings.

**The shortcut does nothing.** Another program is probably using
Ctrl+Shift+Space.

**A brightness slider is missing.** Some external monitors cannot be adjusted by
Windows.

**How is it different from the other island mods?** They focus on media,
notifications or a dock. This one is built around working on files.

## Credits

- The idea of a shelf in an island comes from the Nashi and PixelPerch apps; no
  code was taken from them.
- The bottom bar was inspired by the dock themes of
  [Windows 11 Taskbar Styler](https://windhawk.net/mods/windows-11-taskbar-styler)
  by [m417z](https://github.com/m417z). It is written from scratch for this mod.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- language: auto
  $name: Language
  $name:tr-TR: Dil
  $description: Automatic follows the Windows display language
  $description:tr-TR: Otomatik, Windows'un görüntü dilini izler
  $options:
  - auto: Automatic
  - en: English
  - tr: Türkçe
  $options:tr-TR:
  - auto: Otomatik
  - en: English
  - tr: Türkçe
- hotkey: true
  $name: Ctrl+Shift+Space opens the island
  $name:tr-TR: Ctrl+Shift+Boşluk adayı açsın
- openDelayMs: 350
  $name: Open delay (milliseconds)
  $name:tr-TR: Açılma gecikmesi (milisaniye)
  $description: How long the mouse must rest still on the island before it opens; a click opens it at once
  $description:tr-TR: Fare adanın üzerinde bu kadar kıpırdamadan durunca açılır; tıklayınca hemen açılır
- closeDelayMs: 500
  $name: Close delay (milliseconds)
  $name:tr-TR: Kapanma gecikmesi (milisaniye)
  $description: How long to wait after the mouse leaves the island
  $description:tr-TR: Fare adadan ayrıldıktan sonra beklenecek süre
- jpegQuality: 90
  $name: JPG quality (1-100)
  $name:tr-TR: JPG kalitesi (1-100)
- hideOnMaximized: true
  $name: Shrink over maximized windows
  $name:tr-TR: Büyütülmüş pencerede incel
  $description: >-
    When the window under it is maximized, the island shrinks to a small clock so
    it does not cover the window's tabs and menus (always so in fullscreen).
    Move the mouse to the top center to bring it back; notifications still drop
    down.
  $description:tr-TR: >-
    Altındaki pencere büyütülmüşse ada, onun sekmelerini ve menülerini kapatmasın
    diye incelip yalnız saati gösterir (tam ekranda her zaman böyle). Fareyi
    ekranın en üst ortasına götürünce büyür, bildirim gelince yine aşağı açılır.
- allScreens: true
  $name: Show on every monitor
  $name:tr-TR: Her ekranda göster
  $description: With several monitors, the closed island appears on top of each one
  $description:tr-TR: Birden çok ekran varsa her ekranın üstünde kapalı ada görünür
- followCursor: true
  $name: Follow the mouse between monitors
  $name:tr-TR: Fareyle ekran değiştirsin
  $description: >-
    The island opens on the monitor the mouse is on. When off, it always opens
    on the main monitor.
  $description:tr-TR: >-
    Fare hangi ekrana giderse açılan ada orada çıkar. Kapalıysa ada hep ana
    ekranda açılır.
- closedItems:
  - - item: clock
      $name: Item
      $name:tr-TR: Bilgi
      $options:
      - clock: Clock
      - date: Date
      - battery: Battery
      - cpu: CPU
      - heat: CPU temperature
      - gpu: GPU
      - ram: RAM
      $options:tr-TR:
      - clock: Saat
      - date: Tarih
      - battery: Pil
      - cpu: CPU
      - heat: Isı
      - gpu: GPU
      - ram: RAM
  - - item: date
  - - item: battery
  - - item: cpu
  - - item: heat
  - - item: gpu
  - - item: ram
  $name: Closed island items
  $name:tr-TR: Kapalı adadaki bilgiler
  $description: >-
    Shown left to right in this order. Add or delete rows to show or hide an
    item, change the choices to reorder. An empty list shows everything.
  $description:tr-TR: >-
    Soldan sağa bu sırayla. Satır ekleyip silerek göster ya da gizle,
    seçimleri değiştirerek sırala. Liste boşsa hepsi görünür.
- tools:
  - - tool: pdf
      $name: Tool
      $name:tr-TR: Araç
      $options:
      - pdf: To PDF
      - merge: Merge
      - word: Word
      - text: Text
      - split: Split
      - rotate: Rotate
      - shrink: Shrink
      - zip: ZIP
      $options:tr-TR:
      - pdf: PDF yap
      - merge: Birleştir
      - word: Word
      - text: Metin
      - split: Ayır
      - rotate: Döndür
      - shrink: Küçült
      - zip: ZIP
  - - tool: merge
  - - tool: word
  - - tool: text
  - - tool: split
  - - tool: rotate
  - - tool: shrink
  - - tool: zip
  $name: File tools
  $name:tr-TR: Dosya araçları
  $description: >-
    The buttons on the Files tab, in this order (two rows of four). An empty
    list shows everything.
  $description:tr-TR: >-
    Dosyalar sekmesindeki düğmeler, bu sırayla (dörderli iki satır). Liste
    boşsa hepsi görünür.
- sortFiles: added
  $name: Shelf order
  $name:tr-TR: Raftaki dosyaların sırası
  $options:
  - added: Order added
  - name: By name
  - date: By date (newest first)
  - type: By type
  $options:tr-TR:
  - added: Eklenme sırası
  - name: Ada göre
  - date: Tarihe göre (en yeni başta)
  - type: Türe göre
- tabs:
  - - tab: files
      $name: Tab
      $name:tr-TR: Sekme
      $options:
      - files: Files
      - apps: Quick access
      - calendar: Calendar and weather
      - usage: Screen time
      - controls: Controls
      - notes: Notifications
      - clips: Clipboard
      - music: Media
      - system: System
      $options:tr-TR:
      - files: Dosyalar
      - apps: Hızlı erişim
      - calendar: Takvim ve hava
      - usage: Ekran süresi
      - controls: Denetimler
      - notes: Bildirimler
      - clips: Pano
      - music: Müzik
      - system: Sistem
  - - tab: apps
  - - tab: calendar
  - - tab: usage
  - - tab: controls
  - - tab: notes
  - - tab: clips
  - - tab: music
  - - tab: system
  $name: Tabs
  $name:tr-TR: Sekmeler
  $description: >-
    The tabs across the top, left to right in this order. Add or delete rows,
    change the choices to reorder. An empty list shows every tab. Removing the
    Screen time tab also stops the counting and deletes its data.
  $description:tr-TR: >-
    Adanın üstündeki sekmeler, soldan sağa bu sırayla. Satır ekleyip silerek
    göster ya da gizle, seçimleri değiştirerek sırala. Liste boşsa hepsi
    görünür. Ekran süresi sekmesi silinirse sayım durur, kaydı da silinir.
- island:
  - size: 100
    $name: "Size (80-150)"
    $name:tr-TR: "Boyut (80-150)"
    $description: >-
      Percent of the normal size.
    $description:tr-TR: >-
      Normal boyutun yüzdesi.
  - color: ""
    $name: "Color (#RRGGBB)"
    $name:tr-TR: "Renk (#RRGGBB)"
    $description: >-
      The text is light, so choose a dark color, for example #101418. Leave it
      empty for the default look.
    $description:tr-TR: >-
      Yazılar açık renkli, o yüzden koyu bir renk seç, örneğin #101418. Boş
      bırakırsan varsayılan görünüm kalır.
  - opacity: 100
    $name: "Opacity (40-100)"
    $name:tr-TR: "Opaklık (40-100)"
  - animations: true
    $name: "Animations"
    $name:tr-TR: "Animasyonlar"
  - clock12: false
    $name: "12-hour clock"
    $name:tr-TR: "12 saatlik saat"
  - hideInFullscreen: false
    $name: "Hide completely in fullscreen"
    $name:tr-TR: "Tam ekranda tamamen gizlen"
    $description: >-
      When off, a small clock stays on top of games and videos. Reminders drop
      down either way.
    $description:tr-TR: >-
      Kapalıyken oyun ve videoların üstünde küçük bir saat kalır. Hatırlatmalar
      iki durumda da aşağı açılır.
  $name: Look of the island
  $name:tr-TR: Adanın görünümü
- bottomBar:
  - enabled: false
    $name: "Turn on the bottom bar"
    $name:tr-TR: "Alt çubuğu aç"
    $description: >-
      Turns the Windows 11 taskbar into a short rounded bar with the apps and
      the system tray side by side. When off, the taskbar is not touched.
    $description:tr-TR: >-
      Windows 11 görev çubuğunu, uygulamalarla sistem simgelerinin yan yana
      durduğu kısa ve yuvarlak bir çubuğa çevirir. Kapalıyken görev çubuğuna
      dokunulmaz.
  - color: ""
    $name: "Color (#RRGGBB)"
    $name:tr-TR: "Renk (#RRGGBB)"
    $description: >-
      For example #2B2628. Leave it empty to follow the light or dark Windows
      theme.
    $description:tr-TR: >-
      Örneğin #2B2628. Boş bırakırsan Windows'un açık ya da koyu temasını
      izler.
  - opacity: 72
    $name: "Color strength (0-100)"
    $name:tr-TR: "Renk yoğunluğu (0-100)"
    $description: >-
      Lower values let more of what is behind the bar shine through.
    $description:tr-TR: >-
      Düşük değerlerde çubuğun arkası daha çok görünür.
  - radius: 15
    $name: "Corner radius (0-40)"
    $name:tr-TR: "Köşe yuvarlaklığı (0-40)"
  - topGap: 2
    $name: "Gap above the bar (0-20)"
    $name:tr-TR: "Çubuğun üstündeki boşluk (0-20)"
  - bottomGap: 4
    $name: "Gap below the bar (0-20)"
    $name:tr-TR: "Çubuğun altındaki boşluk (0-20)"
  - padding: 6
    $name: "Space at both ends (0-40)"
    $name:tr-TR: "İki uçtaki boşluk (0-40)"
  - iconSize: 0
    $name: "App icon size (0-48)"
    $name:tr-TR: "Uygulama simgesi boyutu (0-48)"
    $description: >-
      0 keeps the size Windows uses.
    $description:tr-TR: >-
      0 yazarsan Windows'un boyutu değişmez.
  - buttonRadius: 10
    $name: "Corner radius of the app buttons (0-24)"
    $name:tr-TR: "Uygulama düğmelerinin köşe yuvarlaklığı (0-24)"
  - border: true
    $name: "Thin border"
    $name:tr-TR: "İnce kenar çizgisi"
  - divider: true
    $name: "Line between the apps and the system tray"
    $name:tr-TR: "Uygulamalarla sistem simgeleri arasında çizgi"
  - dots: true
    $name: "Dots under running apps"
    $name:tr-TR: "Açık uygulamaların altında nokta"
  - desktopButton: true
    $name: "Show desktop as a small button"
    $name:tr-TR: "Masaüstünü göster, küçük düğme olsun"
  - hideChevron: true
    $name: "Hide the arrow of the hidden icons"
    $name:tr-TR: "Gizli simgeler okunu gizle"
  - hideBell: true
    $name: "Hide the notification bell"
    $name:tr-TR: "Bildirim zilini gizle"
  - clickThrough: true
    $name: "Clicks beside the bar reach the window below"
    $name:tr-TR: "Çubuğun yanındaki tıklamalar alttaki pencereye geçsin"
  $name: Bottom bar
  $name:tr-TR: Alt çubuk
  $description: >-
    Do not use it together with another mod that changes the look of the
    taskbar, such as Windows 11 Taskbar Styler.
  $description:tr-TR: >-
    Görev çubuğunun görünümünü değiştiren başka bir modla (örneğin Windows 11
    Taskbar Styler) birlikte kullanma.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windowsx.h>
#include <mmsystem.h>

#include <windhawk_utils.h>

#include <dwmapi.h>
#include <endpointvolume.h>
#include <mmdeviceapi.h>
#include <objidl.h>
#include <ole2.h>
#include <pdh.h>
#include <pdhmsg.h>
#include <propidl.h>
#include <shcore.h>
#include <shellscalingapi.h>
#include <shellapi.h>
#include <sddl.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <shobjidl.h>
#include <wincodec.h>
#include <winhttp.h>
#include <wlanapi.h>
#include <wrl/client.h>

#include <algorithm>
using std::max;
using std::min;
#include <gdiplus.h>

#undef GetCurrentTime
#include <winrt/Windows.ApplicationModel.DataTransfer.h>
#include <winrt/Windows.ApplicationModel.h>
#include <winrt/Windows.Data.Json.h>
#include <winrt/Windows.Data.Pdf.h>
#include <winrt/Windows.Devices.Radios.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Networking.Connectivity.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.Notifications.Management.h>
#include <winrt/Windows.UI.Notifications.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.h>

#include <atomic>
#include <cmath>
#include <condition_variable>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <thread>
#include <tuple>
#include <vector>

using Microsoft::WRL::ComPtr;

const PROPERTYKEY PKEY_Device_FriendlyName = {
    {0xa45c254e, 0xdf1c, 0x4efd, {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}},
    14};

struct {
    bool hotkey = true;
    int openDelayMs = 350;
    int closeDelayMs = 500;
    std::atomic<int> jpegQuality = 90;
    bool hideOnMaximized = true;
    bool allScreens = true;
    bool followCursor = true;
    std::vector<int> closedItems;  // empty means all
    std::vector<int> tools;        // empty means all
    float size = 1;
    int color = -1;  // -1: the default look
    BYTE opacity = 255;
    bool animations = true;
    bool clock12 = false;
    bool hideInFullscreen = false;
    int sortFiles = 0;  // 0: order added, 1: name, 2: date, 3: type
} g_settings;

// Interface language: Turkish if Windows is Turkish, otherwise English (the
// setting overrides it).
std::atomic<bool> g_english =
    PRIMARYLANGID(GetUserDefaultUILanguage()) != LANG_TURKISH;

// Reads a #RRGGBB setting; -1 if it is empty or not a color.
int ReadColorSetting(PCWSTR name) {
    PCWSTR value = Wh_GetStringSetting(name);
    PCWSTR digits = *value == L'#' ? value + 1 : value;
    int color = -1;
    if (wcslen(digits) == 6 &&
        wcsspn(digits, L"0123456789abcdefABCDEF") == 6) {
        color = (int)wcstol(digits, nullptr, 16);
    }
    Wh_FreeStringSetting(value);
    return color;
}

inline PCWSTR T(PCWSTR turkish, PCWSTR english) {
    return g_english ? english : turkish;
}

// Turkish puts the percent sign first (%52), English last (52%).
std::wstring PercentText(int value) {
    return g_english ? std::to_wstring(value) + L"%" : L"%" + std::to_wstring(value);
}

WICBitmapTransformOptions ReadOrientation(IWICBitmapFrameDecode* frame,
                                          REFGUID container) {
    PCWSTR query = nullptr;
    if (container == GUID_ContainerFormatJpeg) {
        query = L"/app1/ifd/{ushort=274}";
    } else if (container == GUID_ContainerFormatTiff) {
        query = L"/ifd/{ushort=274}";
    }
    ComPtr<IWICMetadataQueryReader> reader;
    if (!query || FAILED(frame->GetMetadataQueryReader(&reader))) {
        return WICBitmapTransformRotate0;
    }
    PROPVARIANT value;
    PropVariantInit(&value);
    USHORT orientation = 1;
    if (SUCCEEDED(reader->GetMetadataByName(query, &value)) &&
        value.vt == VT_UI2) {
        orientation = value.uiVal;
    }
    PropVariantClear(&value);

    int transform = WICBitmapTransformRotate0;
    switch (orientation) {
        case 2:
            transform = WICBitmapTransformFlipHorizontal;
            break;
        case 3:
            transform = WICBitmapTransformRotate180;
            break;
        case 4:
            transform = WICBitmapTransformFlipVertical;
            break;
        case 5:
            transform =
                WICBitmapTransformRotate270 | WICBitmapTransformFlipHorizontal;
            break;
        case 6:
            transform = WICBitmapTransformRotate90;
            break;
        case 7:
            transform =
                WICBitmapTransformRotate90 | WICBitmapTransformFlipHorizontal;
            break;
        case 8:
            transform = WICBitmapTransformRotate270;
            break;
    }
    return static_cast<WICBitmapTransformOptions>(transform);
}

// Puts transparent areas on a white background.
HRESULT FlattenOnWhite(IWICImagingFactory* factory,
                       IWICBitmapSource* source,
                       ComPtr<IWICBitmapSource>& result) {
    ComPtr<IWICFormatConverter> converter;
    HRESULT hr = factory->CreateFormatConverter(&converter);
    if (SUCCEEDED(hr)) {
        hr = converter->Initialize(source, GUID_WICPixelFormat32bppPBGRA,
                                   WICBitmapDitherTypeNone, nullptr, 0,
                                   WICBitmapPaletteTypeCustom);
    }
    UINT w = 0, h = 0;
    if (SUCCEEDED(hr)) {
        hr = converter->GetSize(&w, &h);
    }
    if (FAILED(hr)) {
        return hr;
    }
    ComPtr<IWICBitmap> bitmap;
    hr = factory->CreateBitmap(w, h, GUID_WICPixelFormat24bppBGR,
                               WICBitmapCacheOnLoad, &bitmap);
    if (FAILED(hr)) {
        return hr;
    }
    double dpiX = 96, dpiY = 96;
    source->GetResolution(&dpiX, &dpiY);
    bitmap->SetResolution(dpiX, dpiY);

    ComPtr<IWICBitmapLock> lock;
    WICRect all{0, 0, (INT)w, (INT)h};
    hr = bitmap->Lock(&all, WICBitmapLockWrite, &lock);
    UINT stride = 0, size = 0;
    BYTE* data = nullptr;
    if (SUCCEEDED(hr)) {
        hr = lock->GetStride(&stride);
    }
    if (SUCCEEDED(hr)) {
        hr = lock->GetDataPointer(&size, &data);
    }
    std::vector<BYTE> row((size_t)w * 4);
    for (UINT y = 0; SUCCEEDED(hr) && y < h; y++) {
        WICRect line{0, (INT)y, (INT)w, 1};
        hr = converter->CopyPixels(&line, w * 4, (UINT)row.size(), row.data());
        BYTE* out = data + (size_t)y * stride;
        for (UINT x = 0; x < w; x++) {
            BYTE white = 255 - row[x * 4 + 3];
            for (int c = 0; c < 3; c++) {
                out[x * 3 + c] = (BYTE)min(255, row[x * 4 + c] + white);
            }
        }
    }
    lock.Reset();
    if (SUCCEEDED(hr)) {
        result = bitmap;
    }
    return hr;
}

////////////////////////////////////////////////////////////////////////////////
// PDF engine: merge, split, rotate and shrink. Pages are never turned into
// images, so text stays selectable.

namespace pdf {

struct Error : std::runtime_error {
    using std::runtime_error::runtime_error;
};

struct Value {
    enum Type { Null, Raw, Ref, Array, Dict } type = Null;
    std::string raw;  // Number, /Name, (string), <hex>, true...
    int num = 0;
    std::vector<Value> items;
    std::vector<std::pair<std::string, Value>> dict;

    const Value* Find(std::string_view key) const {
        for (const auto& [k, v] : dict) {
            if (k == key) {
                return &v;
            }
        }
        return nullptr;
    }
    void Set(std::string_view key, Value value) {
        for (auto& [k, v] : dict) {
            if (k == key) {
                v = std::move(value);
                return;
            }
        }
        dict.emplace_back(std::string(key), std::move(value));
    }
    void Remove(std::string_view key) {
        std::erase_if(dict,
                      [&](const auto& entry) { return entry.first == key; });
    }
    bool Is(std::string_view text) const { return type == Raw && raw == text; }
    static Value Make(Type type) {
        Value v;
        v.type = type;
        return v;
    }
    static Value MakeRaw(std::string text) {
        Value v = Make(Raw);
        v.raw = std::move(text);
        return v;
    }
    static Value MakeInt(long long n) { return MakeRaw(std::to_string(n)); }
    static Value MakeRef(int n) {
        Value v = Make(Ref);
        v.num = n;
        return v;
    }
};

struct Object {
    Value value;
    bool hasStream = false;
    std::string stream;
};

bool IsSpace(unsigned char c) {
    return c == 0 || c == 9 || c == 10 || c == 12 || c == 13 || c == 32;
}
bool IsDelimiter(unsigned char c) {
    return c && strchr("()<>[]{}/%", c);
}

class Parser {
   public:
    Parser(std::string_view data, size_t pos = 0) : d(data), p(pos) {}
    std::string_view d;
    size_t p;

    void SkipSpace() {
        while (p < d.size()) {
            if (IsSpace(d[p])) {
                p++;
            } else if (d[p] == '%') {
                while (p < d.size() && d[p] != '\r' && d[p] != '\n') {
                    p++;
                }
            } else {
                break;
            }
        }
    }
    std::string Word() {
        SkipSpace();
        size_t start = min(p, d.size());
        while (p < d.size() && !IsSpace(d[p]) && !IsDelimiter(d[p])) {
            p++;
        }
        return std::string(d.substr(start, p - start));
    }
    bool TryWord(std::string_view word) {
        size_t save = p;
        if (Word() == word) {
            return true;
        }
        p = save;
        return false;
    }
    static bool IsInt(const std::string& s) {
        return !s.empty() && s.size() < 11 &&
               s.find_first_not_of("0123456789") == std::string::npos;
    }

    Value Parse(int depth = 0) {
        if (depth > 200) {
            throw Error("ic ice cok derin");
        }
        SkipSpace();
        if (p >= d.size()) {
            throw Error("beklenmeyen son");
        }
        char c = d[p];
        size_t start = p;
        if (c == '<' && p + 1 < d.size() && d[p + 1] == '<') {
            p += 2;
            Value v = Value::Make(Value::Dict);
            while (true) {
                SkipSpace();
                if (p + 1 < d.size() && d[p] == '>' && d[p + 1] == '>') {
                    p += 2;
                    return v;
                }
                if (p >= d.size() || d[p] != '/') {
                    throw Error("sozluk bozuk");
                }
                std::string key = Parse(depth + 1).raw;
                SkipSpace();
                if (p < d.size() && d[p] == '>') {
                    continue;  // Key without a value
                }
                v.dict.emplace_back(std::move(key), Parse(depth + 1));
            }
        }
        if (c == '[') {
            p++;
            Value v = Value::Make(Value::Array);
            while (true) {
                SkipSpace();
                if (p >= d.size()) {
                    throw Error("dizi bozuk");
                }
                if (d[p] == ']') {
                    p++;
                    return v;
                }
                v.items.push_back(Parse(depth + 1));
            }
        }
        if (c == '(') {
            int level = 0;
            while (p < d.size()) {
                char ch = d[p++];
                if (ch == '\\') {
                    p++;
                } else if (ch == '(') {
                    level++;
                } else if (ch == ')' && --level == 0) {
                    break;
                }
            }
            p = min(p, d.size());
            return Value::MakeRaw(std::string(d.substr(start, p - start)));
        }
        if (c == '<') {
            size_t end = d.find('>', p);
            if (end == std::string_view::npos) {
                throw Error("metin bozuk");
            }
            p = end + 1;
            return Value::MakeRaw(std::string(d.substr(start, p - start)));
        }
        if (c == '/') {
            p++;
            while (p < d.size() && !IsSpace(d[p]) && !IsDelimiter(d[p])) {
                p++;
            }
            return Value::MakeRaw(std::string(d.substr(start, p - start)));
        }
        std::string word = Word();
        if (word.empty()) {
            throw Error("bilinmeyen karakter");
        }
        if (IsInt(word)) {
            size_t save = p;
            if (IsInt(Word()) && TryWord("R")) {
                return Value::MakeRef(atoi(word.c_str()));
            }
            p = save;
        }
        return word == "null" ? Value{} : Value::MakeRaw(std::move(word));
    }
};

// RFC 1951 inflate. A PDF's internal streams may be compressed.
class Inflater {
   public:
    static std::string Run(std::string_view in) {
        if (in.size() < 2) {
            throw Error("sikistirma bozuk");
        }
        Inflater i(in.substr(2));  // The first two bytes are the zlib header
        i.All();
        return std::move(i.out);
    }

   private:
    explicit Inflater(std::string_view data) : in(data) {}
    std::string_view in;
    std::string out;
    size_t pos = 0;
    unsigned bits = 0;
    int count = 0;

    struct Table {
        unsigned short counts[16]{};
        unsigned short symbols[288]{};
    };

    unsigned Bits(int n) {
        while (count < n) {
            if (pos >= in.size()) {
                throw Error("sikistirma kesik");
            }
            bits |= (unsigned)(unsigned char)in[pos++] << count;
            count += 8;
        }
        unsigned v = bits & ((1u << n) - 1);
        bits >>= n;
        count -= n;
        return v;
    }
    static void Build(Table& t, const unsigned char* lengths, int n) {
        t = {};
        for (int i = 0; i < n; i++) {
            t.counts[lengths[i]]++;
        }
        t.counts[0] = 0;
        unsigned short offsets[16]{};
        for (int i = 1; i < 16; i++) {
            offsets[i] = offsets[i - 1] + t.counts[i - 1];
        }
        for (int i = 0; i < n; i++) {
            if (lengths[i]) {
                t.symbols[offsets[lengths[i]]++] = (unsigned short)i;
            }
        }
    }
    int Symbol(const Table& t) {
        int code = 0, first = 0, index = 0;
        for (int length = 1; length < 16; length++) {
            code |= (int)Bits(1);
            int n = t.counts[length];
            if (code - n < first) {
                return t.symbols[index + code - first];
            }
            index += n;
            first = (first + n) << 1;
            code <<= 1;
        }
        throw Error("sikistirma kodu bozuk");
    }
    void Codes(const Table& lit, const Table& dist) {
        static const unsigned short lenBase[] = {
            3,  4,  5,  6,  7,  8,  9,  10, 11,  13,  15,  17,  19,  23, 27,
            31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258};
        static const unsigned char lenExtra[] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 1,
                                                 1, 1, 2, 2, 2, 2, 3, 3, 3, 3,
                                                 4, 4, 4, 4, 5, 5, 5, 5, 0};
        static const unsigned short distBase[] = {
            1,    2,    3,    4,    5,    7,    9,    13,    17,    25,
            33,   49,   65,   97,   129,  193,  257,  385,   513,   769,
            1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577};
        static const unsigned char distExtra[] = {
            0, 0, 0, 0, 1, 1, 2, 2,  3,  3,  4,  4,  5,  5,  6,
            6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13};
        while (true) {
            int symbol = Symbol(lit);
            if (symbol < 256) {
                out.push_back((char)symbol);
            } else if (symbol == 256) {
                return;
            } else {
                symbol -= 257;
                if (symbol >= 29) {
                    throw Error("sikistirma bozuk");
                }
                size_t length = lenBase[symbol] + Bits(lenExtra[symbol]);
                int ds = Symbol(dist);
                if (ds >= 30) {
                    throw Error("sikistirma bozuk");
                }
                size_t distance = distBase[ds] + Bits(distExtra[ds]);
                if (distance > out.size()) {
                    throw Error("sikistirma bozuk");
                }
                for (size_t from = out.size() - distance; length--; from++) {
                    char c = out[from];
                    out.push_back(c);
                }
            }
            if (out.size() > (256u << 20)) {
                throw Error("cok buyuk");
            }
        }
    }
    void All() {
        bool last;
        do {
            last = Bits(1);
            unsigned type = Bits(2);
            if (type == 0) {
                bits = 0;
                count = 0;
                if (pos + 4 > in.size()) {
                    throw Error("sikistirma kesik");
                }
                size_t n = (unsigned char)in[pos] |
                           (unsigned)(unsigned char)in[pos + 1] << 8;
                pos += 4;
                if (pos + n > in.size()) {
                    throw Error("sikistirma kesik");
                }
                out.append(in.substr(pos, n));
                pos += n;
            } else if (type == 1) {
                unsigned char lengths[320];
                for (int i = 0; i < 288; i++) {
                    lengths[i] = i < 144 ? 8 : i < 256 ? 9 : i < 280 ? 7 : 8;
                }
                Table lit, dist;
                Build(lit, lengths, 288);
                memset(lengths, 5, 30);
                Build(dist, lengths, 30);
                Codes(lit, dist);
            } else if (type == 2) {
                static const unsigned char order[] = {16, 17, 18, 0, 8,  7, 9,
                                                      6,  10, 5,  11, 4, 12, 3,
                                                      13, 2,  14, 1,  15};
                int nlen = Bits(5) + 257;
                int ndist = Bits(5) + 1;
                int ncode = Bits(4) + 4;
                if (nlen > 286 || ndist > 30) {
                    throw Error("sikistirma bozuk");
                }
                unsigned char lengths[320]{};
                for (int i = 0; i < ncode; i++) {
                    lengths[order[i]] = (unsigned char)Bits(3);
                }
                Table codes;
                Build(codes, lengths, 19);
                memset(lengths, 0, sizeof(lengths));
                for (int i = 0; i < nlen + ndist;) {
                    int symbol = Symbol(codes);
                    if (symbol < 16) {
                        lengths[i++] = (unsigned char)symbol;
                        continue;
                    }
                    unsigned char previous = 0;
                    int repeat;
                    if (symbol == 16) {
                        if (!i) {
                            throw Error("sikistirma bozuk");
                        }
                        previous = lengths[i - 1];
                        repeat = 3 + Bits(2);
                    } else {
                        repeat = symbol == 17 ? 3 + Bits(3) : 11 + Bits(7);
                    }
                    if (i + repeat > nlen + ndist) {
                        throw Error("sikistirma bozuk");
                    }
                    while (repeat--) {
                        lengths[i++] = previous;
                    }
                }
                Table lit, dist;
                Build(lit, lengths, nlen);
                Build(dist, lengths + nlen, ndist);
                Codes(lit, dist);
            } else {
                throw Error("sikistirma bozuk");
            }
        } while (!last);
    }
};

class Document {
   public:
    explicit Document(std::string bytes) : data(std::move(bytes)) {
        if (data.substr(0, 1024).find("%PDF-") == std::string::npos) {
            throw Error("PDF degil");
        }
        try {
            ReadXref();
            if (!trailer.Find("/Encrypt")) {
                FindPages();
            }
        } catch (const std::exception&) {
            pages.clear();
        }
        if (pages.empty() && !trailer.Find("/Encrypt")) {
            Rebuild();
            if (!trailer.Find("/Encrypt")) {
                FindPages();
            }
        }
        if (trailer.Find("/Encrypt")) {
            throw Error("sifreli");
        }
        if (pages.empty()) {
            throw Error("sayfa yok");
        }
    }

    std::vector<int> pages;
    std::map<int, Value> inherited;  // What a page inherits from its parent nodes
    Value trailer = Value::Make(Value::Dict);

    Object& Get(int num) {
        if (auto it = cache.find(num); it != cache.end()) {
            return it->second;
        }
        Object object;
        auto it = entries.find(num);
        if (it != entries.end() && !loading.contains(num)) {
            loading.insert(num);
            try {
                object = it->second.container
                             ? FromContainer(it->second.container, num)
                             : ReadAt(it->second.offset, num);
            } catch (const std::exception&) {
                object = {};
            }
            loading.erase(num);
        }
        Object& slot = cache[num];
        slot = std::move(object);
        return slot;
    }
    const Value& Resolve(const Value& v) {
        const Value* current = &v;
        for (int i = 0; i < 20 && current->type == Value::Ref; i++) {
            current = &Get(current->num).value;
        }
        return *current;
    }
    const Value* Find(const Value& dict, std::string_view key) {
        const Value* v = dict.Find(key);
        return v ? &Resolve(*v) : nullptr;
    }
    long long Int(const Value& dict, std::string_view key, long long fallback) {
        const Value* v = Find(dict, key);
        return v && v->type == Value::Raw ? atoll(v->raw.c_str()) : fallback;
    }
    std::vector<int> AllObjects() {
        std::vector<int> result;
        for (const auto& [num, entry] : entries) {
            result.push_back(num);
        }
        return result;
    }

   private:
    struct Entry {
        size_t offset = 0;
        int container = 0;
    };
    std::string data;
    std::map<int, Entry> entries;
    std::map<int, Object> cache;
    std::set<int> loading;
    std::map<int, std::map<int, Object>> containers;

    Object ReadAt(size_t offset, int expected, int* found = nullptr) {
        if (offset >= data.size()) {
            throw Error("konum bozuk");
        }
        Parser parser(data, offset);
        std::string num = parser.Word();
        if (!Parser::IsInt(num) || !Parser::IsInt(parser.Word()) ||
            !parser.TryWord("obj")) {
            throw Error("nesne bozuk");
        }
        if (found) {
            *found = atoi(num.c_str());
        } else if (atoi(num.c_str()) != expected) {
            throw Error("nesne numarasi yanlis");
        }
        Object object;
        object.value = parser.Parse();
        if (object.value.type != Value::Dict || !parser.TryWord("stream")) {
            return object;
        }
        size_t start = parser.p;
        if (start < data.size() && data[start] == '\r') {
            start++;
        }
        if (start < data.size() && data[start] == '\n') {
            start++;
        }
        long long length = Int(object.value, "/Length", -1);
        bool valid = false;
        if (length >= 0 && start + (size_t)length <= data.size()) {
            Parser tail(data, start + (size_t)length);
            valid = tail.TryWord("endstream");
        }
        if (!valid) {
            size_t end = data.find("endstream", start);
            if (end == std::string::npos) {
                throw Error("akis bozuk");
            }
            if (end > start && data[end - 1] == '\n') {
                end--;
            }
            if (end > start && data[end - 1] == '\r') {
                end--;
            }
            length = (long long)(end - start);
        }
        object.hasStream = true;
        object.stream = data.substr(start, (size_t)length);
        return object;
    }

    std::string Decode(const Object& object) {
        const Value* filter = Find(object.value, "/Filter");
        const Value* params = Find(object.value, "/DecodeParms");
        if (filter && filter->type == Value::Array) {
            if (filter->items.size() > 1) {
                throw Error("suzgec desteklenmiyor");
            }
            filter =
                filter->items.empty() ? nullptr : &Resolve(filter->items[0]);
        }
        if (params && params->type == Value::Array) {
            params =
                params->items.empty() ? nullptr : &Resolve(params->items[0]);
        }
        if (!filter || filter->type == Value::Null) {
            return object.stream;
        }
        if (!filter->Is("/FlateDecode") && !filter->Is("/Fl")) {
            throw Error("suzgec desteklenmiyor");
        }
        std::string out = Inflater::Run(object.stream);
        long long predictor = params ? Int(*params, "/Predictor", 1) : 1;
        if (predictor < 10) {
            return out;
        }
        size_t columns = (size_t)std::clamp(Int(*params, "/Columns", 1), 1LL,
                                            1000000LL);
        std::string result, previous(columns, '\0');
        for (size_t p = 0; p + 1 + columns <= out.size(); p += columns + 1) {
            std::string row = out.substr(p + 1, columns);
            for (size_t i = 0; i < columns; i++) {
                int a = i ? (unsigned char)row[i - 1] : 0;
                int b = (unsigned char)previous[i];
                int c = i ? (unsigned char)previous[i - 1] : 0;
                int add = 0;
                switch (out[p]) {
                    case 1:
                        add = a;
                        break;
                    case 2:
                        add = b;
                        break;
                    case 3:
                        add = (a + b) / 2;
                        break;
                    case 4: {
                        int e = a + b - c;
                        int pa = abs(e - a), pb = abs(e - b), pc = abs(e - c);
                        add = pa <= pb && pa <= pc ? a : pb <= pc ? b : c;
                        break;
                    }
                }
                row[i] = (char)(row[i] + add);
            }
            result += row;
            previous = std::move(row);
        }
        return result;
    }

    const std::map<int, Object>& Container(int container) {
        auto it = containers.find(container);
        if (it != containers.end()) {
            return it->second;
        }
        std::map<int, Object> objects;
        const Object& stream = Get(container);
        std::string body = Decode(stream);
        size_t first = (size_t)Int(stream.value, "/First", 0);
        long long n = Int(stream.value, "/N", 0);
        Parser header(body);
        for (long long i = 0; i < n && header.p < body.size(); i++) {
            int id = atoi(header.Word().c_str());
            size_t offset = (size_t)atoll(header.Word().c_str());
            if (first + offset < body.size()) {
                Parser parser(body, first + offset);
                try {
                    objects[id].value = parser.Parse();
                } catch (const Error&) {
                }
            }
        }
        return containers.emplace(container, std::move(objects)).first->second;
    }
    Object FromContainer(int container, int num) {
        const auto& objects = Container(container);
        auto object = objects.find(num);
        return object == objects.end() ? Object{} : object->second;
    }

    void ReadXref() {
        size_t tail = data.rfind("startxref");
        if (tail == std::string::npos) {
            throw Error("dizin yok");
        }
        std::set<size_t> seen;
        std::vector<size_t> queue{
            (size_t)atoll(Parser(data, tail + 9).Word().c_str())};
        for (size_t i = 0; i < queue.size(); i++) {
            size_t offset = queue[i];
            if (offset >= data.size() || !seen.insert(offset).second) {
                continue;
            }
            Value part;
            Parser parser(data, offset);
            if (parser.TryWord("xref")) {
                while (!parser.TryWord("trailer")) {
                    std::string a = parser.Word(), b = parser.Word();
                    if (!Parser::IsInt(a) || !Parser::IsInt(b)) {
                        throw Error("dizin bozuk");
                    }
                    int first = atoi(a.c_str()), n = atoi(b.c_str());
                    for (int k = 0; k < n; k++) {
                        size_t position = (size_t)atoll(parser.Word().c_str());
                        parser.Word();
                        std::string kind = parser.Word();
                        if (kind != "n" && kind != "f") {
                            throw Error("dizin bozuk");
                        }
                        entries.try_emplace(
                            first + k,
                            Entry{kind == "n" ? position : data.size(), 0});
                    }
                }
                part = parser.Parse();
                if (const Value* v = part.Find("/XRefStm")) {
                    queue.insert(queue.begin() + i + 1,
                                 (size_t)atoll(v->raw.c_str()));
                }
            } else {
                int num = 0;
                Object stream = ReadAt(offset, 0, &num);
                if (!stream.hasStream) {
                    throw Error("dizin bozuk");
                }
                part = stream.value;
                AddXrefStream(stream);
            }
            for (const auto& [key, value] : part.dict) {
                if (!trailer.Find(key)) {
                    trailer.dict.emplace_back(key, value);
                }
            }
            if (const Value* v = part.Find("/Prev")) {
                queue.push_back((size_t)atoll(v->raw.c_str()));
            }
        }
    }

    void AddXrefStream(const Object& stream) {
        std::string body = Decode(stream);
        const Value* w = stream.value.Find("/W");
        if (!w || w->items.size() < 3) {
            throw Error("dizin bozuk");
        }
        int widths[3];
        for (int k = 0; k < 3; k++) {
            widths[k] = std::clamp(atoi(w->items[k].raw.c_str()), 0, 8);
        }
        std::vector<long long> ranges;
        if (const Value* index = stream.value.Find("/Index")) {
            for (const Value& v : index->items) {
                ranges.push_back(atoll(v.raw.c_str()));
            }
        } else {
            ranges = {0, Int(stream.value, "/Size", 0)};
        }
        size_t p = 0, size = widths[0] + widths[1] + widths[2];
        for (size_t r = 0; r + 1 < ranges.size() && size; r += 2) {
            for (long long k = 0; k < ranges[r + 1] && p + size <= body.size();
                 k++) {
                unsigned long long f[3] = {widths[0] ? 0ull : 1ull, 0, 0};
                for (int c = 0; c < 3; c++) {
                    for (int b = 0; b < widths[c]; b++) {
                        f[c] = f[c] << 8 | (unsigned char)body[p++];
                    }
                }
                Entry entry{data.size(), 0};
                if (f[0] == 1) {
                    entry.offset = (size_t)f[1];
                } else if (f[0] == 2) {
                    entry.container = (int)f[1];
                }
                entries.try_emplace((int)(ranges[r] + k), entry);
            }
        }
    }

    // Finds objects in files with a broken index by scanning from start to end.
    void Rebuild() {
        entries.clear();
        cache.clear();
        containers.clear();
        inherited.clear();
        trailer = Value::Make(Value::Dict);
        for (size_t p = data.find("obj"); p != std::string::npos;
             p = data.find("obj", p + 3)) {
            size_t q = p;
            auto back = [&](auto test) {
                size_t end = q;
                while (q > 0 && test(data[q - 1])) {
                    q--;
                }
                return end != q;
            };
            auto space = [](char c) { return IsSpace(c); };
            auto digit = [](char c) { return c >= '0' && c <= '9'; };
            if (back(space) && back(digit) && back(space) && back(digit)) {
                entries[atoi(data.c_str() + q)] = Entry{q, 0};
            }
        }
        for (size_t p = data.find("trailer"); p != std::string::npos;
             p = data.find("trailer", p + 7)) {
            try {
                Parser parser(data, p + 7);
                Value part = parser.Parse();
                for (auto& [key, value] : part.dict) {
                    trailer.Set(key, value);
                }
            } catch (const Error&) {
            }
        }
        for (int num : AllObjects()) {
            const Value value = Get(num).value;
            const Value* type = value.Find("/Type");
            if (!type) {
                continue;
            }
            if (type->Is("/XRef")) {
                for (PCSTR key : {"/Root", "/Encrypt"}) {
                    if (const Value* v = value.Find(key)) {
                        trailer.Set(key, *v);
                    }
                }
            } else if (type->Is("/ObjStm")) {
                try {
                    for (const auto& [id, unused] : Container(num)) {
                        entries.try_emplace(id, Entry{0, num});
                    }
                } catch (const std::exception&) {
                }
            }
        }
        cache.clear();
        const Value* root = Find(trailer, "/Root");
        if (!root || !root->Find("/Pages")) {
            for (int num : AllObjects()) {
                const Value* type = Get(num).value.Find("/Type");
                if (type && type->Is("/Catalog")) {
                    trailer.Set("/Root", Value::MakeRef(num));
                }
            }
        }
    }

    void FindPages() {
        const Value* root = Find(trailer, "/Root");
        const Value* top = root ? root->Find("/Pages") : nullptr;
        std::set<int> seen;
        if (top && top->type == Value::Ref) {
            Walk(top->num, Value::Make(Value::Dict), seen, 0);
        }
    }
    void Walk(int num, Value attributes, std::set<int>& seen, int depth) {
        if (depth > 100 || !seen.insert(num).second) {
            return;
        }
        const Value node = Get(num).value;
        for (PCSTR key : {"/Resources", "/MediaBox", "/CropBox", "/Rotate"}) {
            if (const Value* v = node.Find(key)) {
                attributes.Set(key, *v);
            }
        }
        const Value* kids = Find(node, "/Kids");
        if (kids && kids->type == Value::Array) {
            const std::vector<Value> list = kids->items;
            for (const Value& kid : list) {
                if (kid.type == Value::Ref) {
                    Walk(kid.num, attributes, seen, depth + 1);
                }
            }
        } else if (node.type == Value::Dict) {
            pages.push_back(num);
            inherited[num] = std::move(attributes);
        }
    }
};

class Writer {
   public:
    Writer() : bodies(2) {}  // 1: catalog, 2: page tree

    int Reserve() {
        bodies.emplace_back();
        return (int)bodies.size();
    }
    void Put(int num, const Value& value, const std::string* stream = nullptr) {
        std::string& out = bodies[num - 1];
        Write(out, value);
        if (stream) {
            out += "\nstream\n";
            out += *stream;
            out += "\nendstream";
        }
    }
    int AddStream(Value dict, const std::string& stream) {
        dict.Set("/Length", Value::MakeInt((long long)stream.size()));
        int num = Reserve();
        Put(num, dict, &stream);
        return num;
    }
    void AddPage(int num) { pages.push_back(Value::MakeRef(num)); }

    // Copies the chosen pages together with everything they use.
    void CopyPages(Document& doc, const std::vector<int>& which) {
        std::map<int, int> map;
        std::set<int> all(doc.pages.begin(), doc.pages.end());
        std::vector<int> queue;
        for (int page : which) {
            map[page] = Reserve();
            AddPage(map[page]);
        }
        for (int page : which) {
            Value value = doc.Get(page).value;
            for (const auto& [key, v] : doc.inherited[page].dict) {
                if (!value.Find(key)) {
                    value.Set(key, v);
                }
            }
            // These belong to the whole document and do not move with a page.
            for (PCSTR key : {"/Parent", "/B", "/StructParents", "/Tabs"}) {
                value.Remove(key);
            }
            Translate(doc, value, map, queue, &all);
            value.Set("/Parent", Value::MakeRef(2));
            Put(map[page], value);
        }
        CopyQueue(doc, map, queue, &all);
        CopyLayers(doc, map);
    }

    // Rewrites the whole document (bookmarks and forms included).
    static std::string Rewrite(Document& doc) {
        Writer writer;
        writer.bodies.clear();
        std::map<int, int> map;
        std::vector<int> queue;
        const Value* found = doc.trailer.Find("/Root");
        Value root = found ? *found : Value{};
        writer.Translate(doc, root, map, queue, nullptr);
        if (root.type != Value::Ref) {
            throw Error("katalog yok");
        }
        writer.CopyQueue(doc, map, queue, nullptr);
        return writer.Serialize(root.num);
    }

    std::string Finish() {
        Value tree = Value::Make(Value::Dict);
        tree.Set("/Type", Value::MakeRaw("/Pages"));
        tree.Set("/Count", Value::MakeInt((long long)pages.size()));
        Value kids = Value::Make(Value::Array);
        kids.items = pages;
        tree.Set("/Kids", kids);
        Put(2, tree);
        Value root = Value::Make(Value::Dict);
        root.Set("/Type", Value::MakeRaw("/Catalog"));
        root.Set("/Pages", Value::MakeRef(2));
        if (!layers.items.empty()) {
            Value state = Value::Make(Value::Dict);
            state.Set("/Order", layers);
            state.Set("/OFF", hiddenLayers);
            Value properties = Value::Make(Value::Dict);
            properties.Set("/OCGs", layers);
            properties.Set("/D", state);
            root.Set("/OCProperties", properties);
        }
        Put(1, root);
        return Serialize(1);
    }

   private:
    std::vector<std::string> bodies;
    std::vector<Value> pages;
    Value layers = Value::Make(Value::Array);
    Value hiddenLayers = Value::Make(Value::Array);

    static void Write(std::string& out, const Value& v) {
        switch (v.type) {
            case Value::Null:
                out += "null";
                break;
            case Value::Raw:
                out += v.raw;
                break;
            case Value::Ref:
                out += std::to_string(v.num) + " 0 R";
                break;
            case Value::Array:
                out += '[';
                for (const Value& item : v.items) {
                    Write(out, item);
                    out += ' ';
                }
                out += ']';
                break;
            case Value::Dict:
                out += "<<";
                for (const auto& [key, value] : v.dict) {
                    out += key + ' ';
                    Write(out, value);
                    out += '\n';
                }
                out += ">>";
                break;
        }
    }
    void Translate(Document& doc,
                   Value& v,
                   std::map<int, int>& map,
                   std::vector<int>& queue,
                   const std::set<int>* allPages) {
        if (v.type == Value::Ref) {
            auto it = map.find(v.num);
            if (it == map.end()) {
                const Value& target = doc.Get(v.num).value;
                const Value* type = target.Find("/Type");
                // Links to pages that are not taken are nulled; otherwise the
                // whole document would follow.
                if (target.type == Value::Null ||
                    (allPages &&
                     (allPages->contains(v.num) ||
                      (type && (type->Is("/Pages") || type->Is("/Catalog") ||
                                type->Is("/StructElem") ||
                                type->Is("/StructTreeRoot")))))) {
                    v = Value{};
                    return;
                }
                it = map.emplace(v.num, Reserve()).first;
                queue.push_back(v.num);
            }
            v.num = it->second;
        }
        for (Value& item : v.items) {
            Translate(doc, item, map, queue, allPages);
        }
        for (auto& [key, value] : v.dict) {
            Translate(doc, value, map, queue, allPages);
        }
    }
    void CopyQueue(Document& doc,
                   std::map<int, int>& map,
                   std::vector<int>& queue,
                   const std::set<int>* allPages) {
        while (!queue.empty()) {
            int num = queue.back();
            queue.pop_back();
            const Object& object = doc.Get(num);
            Value value = object.value;
            if (object.hasStream) {
                value.Set("/Length",
                          Value::MakeInt((long long)object.stream.size()));
            }
            Translate(doc, value, map, queue, allPages);
            Put(map[num], value, object.hasStream ? &object.stream : nullptr);
        }
    }

    // Layers in CAD drawings: hidden ones stay hidden.
    void CopyLayers(Document& doc, const std::map<int, int>& map) {
        const Value* root = doc.Find(doc.trailer, "/Root");
        const Value* props = root ? doc.Find(*root, "/OCProperties") : nullptr;
        const Value* groups = props ? doc.Find(*props, "/OCGs") : nullptr;
        if (!groups) {
            return;
        }
        auto numbers = [](const Value* list) {
            std::set<int> result;
            for (size_t i = 0; list && i < list->items.size(); i++) {
                result.insert(list->items[i].num);
            }
            return result;
        };
        const Value* state = doc.Find(*props, "/D");
        const Value* base = state ? doc.Find(*state, "/BaseState") : nullptr;
        bool allOff = base && base->Is("/OFF");
        std::set<int> off = numbers(state ? doc.Find(*state, "/OFF") : nullptr);
        std::set<int> on = numbers(state ? doc.Find(*state, "/ON") : nullptr);
        for (const Value& group : groups->items) {
            auto it = map.find(group.num);
            if (group.type != Value::Ref || it == map.end()) {
                continue;
            }
            layers.items.push_back(Value::MakeRef(it->second));
            if (off.contains(group.num) ||
                (allOff && !on.contains(group.num))) {
                hiddenLayers.items.push_back(Value::MakeRef(it->second));
            }
        }
    }

    std::string Serialize(int root) {
        std::string out = "%PDF-1.7\n%\xE2\xE3\xCF\xD3\n";
        std::vector<size_t> offsets;
        for (size_t i = 0; i < bodies.size(); i++) {
            offsets.push_back(out.size());
            out += std::to_string(i + 1) + " 0 obj\n";
            out += bodies[i].empty() ? "null" : bodies[i];
            out += "\nendobj\n";
            std::string().swap(bodies[i]);
        }
        size_t xref = out.size();
        out += "xref\n0 " + std::to_string(offsets.size() + 1) +
               "\n0000000000 65535 f \n";
        for (size_t offset : offsets) {
            char line[32];
            snprintf(line, sizeof(line), "%010u 00000 n \n", (unsigned)offset);
            out += line;
        }
        out += "trailer\n<</Size " + std::to_string(offsets.size() + 1) +
               " /Root " + std::to_string(root) + " 0 R>>\nstartxref\n" +
               std::to_string(xref) + "\n%%EOF\n";
        return out;
    }
};

void Rotate(Document& doc, int degrees) {
    for (int page : doc.pages) {
        long long now = doc.Int(doc.inherited[page], "/Rotate", 0);
        Value angle = Value::MakeInt(((now + degrees) % 360 + 360) % 360);
        doc.Get(page).value.Set("/Rotate", angle);
    }
}

}  // namespace pdf

////////////////////////////////////////////////////////////////////////////////
// Conversions. Each one makes a new file and never touches the original.

enum class Kind { Image, Pdf, Word, Excel, Slides, Other };

Kind KindOf(const std::wstring& path) {
    static const struct {
        Kind kind;
        PCWSTR extensions;
    } table[] = {
        {Kind::Pdf, L"|.pdf|"},
        {Kind::Image,
         L"|.png|.jpg|.jpeg|.jpe|.jfif|.bmp|.gif|.tif|.tiff|.webp|.heic|.heif|"
         L".avif|.ico|.jxr|"},
        {Kind::Word, L"|.doc|.docx|.docm|.rtf|.odt|.txt|.htm|.html|"},
        {Kind::Excel, L"|.xls|.xlsx|.xlsm|.xlsb|.csv|.ods|"},
        {Kind::Slides, L"|.ppt|.pptx|.pptm|.pps|.ppsx|.odp|"},
    };
    std::wstring ext = PathFindExtensionW(path.c_str());
    if (ext.empty()) {
        return Kind::Other;
    }
    CharLowerW(ext.data());
    ext = L"|" + ext + L"|";
    for (const auto& row : table) {
        if (wcsstr(row.extensions, ext.c_str())) {
            return row.kind;
        }
    }
    return Kind::Other;
}

enum class Job {
    PdfEach,
    PdfOne,
    Word,
    Text,
    Split,
    Rotate,
    Shrink,
    Png,
    Jpg,
    Bmp,
    Tiff,
    Zip,
};

struct JobResult {
    std::vector<std::wstring> outputs;
    int skipped = 0;
    int failed = 0;
    std::wstring reason;
};

// An error carrying the reason shown to the user.
struct UserError {
    std::wstring text;
};

void Check(HRESULT hr) {
    if (FAILED(hr)) {
        winrt::throw_hresult(hr);
    }
}

std::wstring WithoutExtension(const std::wstring& path) {
    return path.substr(0, PathFindExtensionW(path.c_str()) - path.c_str());
}

std::wstring OutputFolder() {
    std::wstring result;
    PWSTR folder = nullptr;
    if (SUCCEEDED(
            SHGetKnownFolderPath(FOLDERID_Pictures, 0, nullptr, &folder))) {
        result = std::wstring(folder) + T(L"\\Dosya Rafı", L"\\File Shelf");
        CreateDirectoryW(result.c_str(), nullptr);
    }
    CoTaskMemFree(folder);
    return result;
}

class TempFolder {
   public:
    TempFolder() {
        static std::atomic<unsigned> counter;
        WCHAR temp[MAX_PATH];
        GetTempPathW(MAX_PATH, temp);
        path = std::wstring(temp) + L"DosyaRafi-" +
               std::to_wstring(GetCurrentProcessId()) + L"-" +
               std::to_wstring(GetTickCount()) + L"-" +
               std::to_wstring(++counter);
        CreateDirectoryW(path.c_str(), nullptr);
    }
    ~TempFolder() {
        WIN32_FIND_DATAW data;
        HANDLE find = FindFirstFileW((path + L"\\*").c_str(), &data);
        if (find != INVALID_HANDLE_VALUE) {
            do {
                DeleteFileW((path + L"\\" + data.cFileName).c_str());
            } while (FindNextFileW(find, &data));
            FindClose(find);
        }
        RemoveDirectoryW(path.c_str());
    }
    TempFolder(const TempFolder&) = delete;
    TempFolder& operator=(const TempFolder&) = delete;

    std::wstring NewFile(PCWSTR ext) {
        return path + L"\\" + std::to_wstring(++files) + ext;
    }

   private:
    std::wstring path;
    int files = 0;
};

// Puts the finished file in place without overwriting any file. If the source
// folder is not writable, Pictures\File Shelf is used.
std::wstring Publish(const std::wstring& temp,
                     const std::wstring& base,
                     PCWSTR ext) {
    for (bool fallback : {false, true}) {
        std::wstring candidate =
            fallback ? OutputFolder() + L"\\" + PathFindFileNameW(base.c_str())
                     : base;
        for (int i = 1; i < 1000; i++) {
            std::wstring target = candidate;
            if (i > 1) {
                target += L" (" + std::to_wstring(i) + L")";
            }
            target += ext;
            if (MoveFileExW(temp.c_str(), target.c_str(),
                            MOVEFILE_COPY_ALLOWED)) {
                return target;
            }
            DWORD error = GetLastError();
            if (error != ERROR_ALREADY_EXISTS && error != ERROR_FILE_EXISTS) {
                break;
            }
        }
    }
    throw UserError{T(L"dosya kaydedilemedi", L"could not save the file")};
}

std::wstring PublishFolder(const std::wstring& base) {
    for (bool fallback : {false, true}) {
        std::wstring candidate =
            fallback ? OutputFolder() + L"\\" + PathFindFileNameW(base.c_str())
                     : base;
        for (int i = 1; i < 1000; i++) {
            std::wstring target = candidate;
            if (i > 1) {
                target += L" (" + std::to_wstring(i) + L")";
            }
            if (CreateDirectoryW(target.c_str(), nullptr)) {
                return target;
            }
            if (GetLastError() != ERROR_ALREADY_EXISTS) {
                break;
            }
        }
    }
    throw UserError{T(L"klasör oluşturulamadı", L"could not create the folder")};
}

std::string ReadWholeFile(const std::wstring& path) {
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ,
                              FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                              OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        throw UserError{T(L"dosya açılamadı", L"could not open the file")};
    }
    LARGE_INTEGER size{};
    GetFileSizeEx(file, &size);
    if (size.QuadPart > (200ll << 20)) {
        CloseHandle(file);
        throw UserError{T(L"dosya 200 MB'tan büyük", L"file is larger than 200 MB")};
    }
    std::string data((size_t)size.QuadPart, '\0');
    DWORD read = 0;
    BOOL ok = ReadFile(file, data.data(), (DWORD)data.size(), &read, nullptr);
    CloseHandle(file);
    if (!ok || read != data.size()) {
        throw UserError{T(L"dosya okunamadı", L"could not read the file")};
    }
    return data;
}

void WriteWholeFile(const std::wstring& path, std::string_view data) {
    HANDLE file = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr,
                              CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    DWORD written = 0;
    bool ok = file != INVALID_HANDLE_VALUE &&
              WriteFile(file, data.data(), (DWORD)data.size(), &written,
                        nullptr) &&
              written == data.size();
    if (file != INVALID_HANDLE_VALUE) {
        CloseHandle(file);
    }
    if (!ok) {
        throw UserError{T(L"diske yazılamadı", L"could not write to disk")};
    }
}

////////////////////////////////////////////////////////////////////////////////
// Images (Windows Imaging Component)

struct LoadedImage {
    ComPtr<IWICBitmapSource> source;
    ComPtr<IWICColorContext> color;
};

ComPtr<IWICImagingFactory> ImagingFactory() {
    ComPtr<IWICImagingFactory> factory;
    Check(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                           CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory)));
    return factory;
}

LoadedImage LoadImageFile(IWICImagingFactory* factory,
                          const std::wstring& path,
                          bool opaque) {
    ComPtr<IWICBitmapDecoder> decoder;
    ComPtr<IWICBitmapFrameDecode> frame;
    WICPixelFormatGUID pixelFormat{};
    Check(factory->CreateDecoderFromFilename(path.c_str(), nullptr, GENERIC_READ,
                                             WICDecodeMetadataCacheOnDemand,
                                             &decoder));
    Check(decoder->GetFrame(0, &frame));
    Check(frame->GetPixelFormat(&pixelFormat));

    BOOL hasAlpha = FALSE;
    UINT channels = 3;
    ComPtr<IWICComponentInfo> info;
    ComPtr<IWICPixelFormatInfo2> formatInfo;
    if (SUCCEEDED(factory->CreateComponentInfo(pixelFormat, &info)) &&
        SUCCEEDED(info.As(&formatInfo))) {
        formatInfo->SupportsTransparency(&hasAlpha);
        formatInfo->GetChannelCount(&channels);
    }
    // In palette images the transparency lives in the palette.
    if (pixelFormat == GUID_WICPixelFormat1bppIndexed ||
        pixelFormat == GUID_WICPixelFormat2bppIndexed ||
        pixelFormat == GUID_WICPixelFormat4bppIndexed ||
        pixelFormat == GUID_WICPixelFormat8bppIndexed) {
        ComPtr<IWICPalette> palette;
        hasAlpha = FALSE;
        if (SUCCEEDED(factory->CreatePalette(&palette)) &&
            SUCCEEDED(frame->CopyPalette(palette.Get()))) {
            palette->HasAlpha(&hasAlpha);
        }
    }

    LoadedImage image;
    // The color profile of RGB images is kept. CMYK and gray profiles do not
    // fit an RGB output and are dropped.
    if (channels == 3 || (channels == 4 && hasAlpha)) {
        UINT count = 0;
        if (FAILED(factory->CreateColorContext(&image.color)) ||
            FAILED(frame->GetColorContexts(1, image.color.GetAddressOf(),
                                           &count)) ||
            count == 0) {
            image.color.Reset();
        }
    }

    GUID container{};
    decoder->GetContainerFormat(&container);
    WICBitmapTransformOptions transform =
        ReadOrientation(frame.Get(), container);
    if (hasAlpha && opaque) {
        Check(FlattenOnWhite(factory, frame.Get(), image.source));
    } else {
        ComPtr<IWICFormatConverter> converter;
        Check(factory->CreateFormatConverter(&converter));
        Check(converter->Initialize(
            frame.Get(),
            hasAlpha ? GUID_WICPixelFormat32bppBGRA : GUID_WICPixelFormat24bppBGR,
            WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom));
        image.source = converter;
    }
    if (transform != WICBitmapTransformRotate0) {
        // Rotation reads rows in random order, so the image is loaded into
        // memory.
        ComPtr<IWICBitmap> cached;
        ComPtr<IWICBitmapFlipRotator> rotator;
        Check(factory->CreateBitmapFromSource(image.source.Get(),
                                              WICBitmapCacheOnLoad, &cached));
        Check(factory->CreateBitmapFlipRotator(&rotator));
        Check(rotator->Initialize(cached.Get(), transform));
        image.source = rotator;
    }
    return image;
}

void EncodeImage(IWICImagingFactory* factory,
                 IWICBitmapSource* source,
                 IWICColorContext* color,
                 REFGUID container,
                 float quality,
                 IStream* stream) {
    ComPtr<IWICBitmapEncoder> encoder;
    ComPtr<IWICBitmapFrameEncode> frame;
    ComPtr<IPropertyBag2> options;
    Check(factory->CreateEncoder(container, nullptr, &encoder));
    Check(encoder->Initialize(stream, WICBitmapEncoderNoCache));
    Check(encoder->CreateNewFrame(&frame, &options));
    if (container == GUID_ContainerFormatJpeg) {
        WCHAR name[] = L"ImageQuality";
        PROPBAG2 option{};
        option.pstrName = name;
        VARIANT value;
        VariantInit(&value);
        value.vt = VT_R4;
        value.fltVal = quality;
        options->Write(1, &option, &value);
    }
    Check(frame->Initialize(options.Get()));
    UINT w = 0, h = 0;
    double dpiX = 96, dpiY = 96;
    WICPixelFormatGUID pixelFormat{};
    Check(source->GetSize(&w, &h));
    Check(source->GetPixelFormat(&pixelFormat));
    Check(frame->SetSize(w, h));
    Check(frame->SetPixelFormat(&pixelFormat));
    source->GetResolution(&dpiX, &dpiY);
    frame->SetResolution(dpiX, dpiY);
    if (color) {
        // Not every format supports a color profile; the error does not matter.
        frame->SetColorContexts(1, &color);
    }
    Check(frame->WriteSource(source, nullptr));
    Check(frame->Commit());
    Check(encoder->Commit());
}

std::string StreamBytes(IStream* stream) {
    STATSTG stat{};
    Check(stream->Stat(&stat, STATFLAG_NONAME));
    Check(stream->Seek({}, STREAM_SEEK_SET, nullptr));
    std::string data((size_t)stat.cbSize.QuadPart, '\0');
    ULONG read = 0;
    Check(stream->Read(data.data(), (ULONG)data.size(), &read));
    data.resize(read);
    return data;
}

const GUID& ContainerFor(Job job) {
    switch (job) {
        case Job::Jpg:
            return GUID_ContainerFormatJpeg;
        case Job::Bmp:
            return GUID_ContainerFormatBmp;
        case Job::Tiff:
            return GUID_ContainerFormatTiff;
        default:
            return GUID_ContainerFormatPng;
    }
}

PCWSTR ExtensionFor(Job job) {
    switch (job) {
        case Job::Jpg:
            return L".jpg";
        case Job::Bmp:
            return L".bmp";
        case Job::Tiff:
            return L".tiff";
        default:
            return L".png";
    }
}

bool HasSameFormat(const std::wstring& path, Job job) {
    PCWSTR ext = PathFindExtensionW(path.c_str());
    return !_wcsicmp(ext, ExtensionFor(job)) ||
           (job == Job::Jpg && !_wcsicmp(ext, L".jpeg")) ||
           (job == Job::Tiff && !_wcsicmp(ext, L".tif"));
}

void SaveImage(IWICImagingFactory* factory,
               const LoadedImage& image,
               Job job,
               const std::wstring& file) {
    ComPtr<IWICStream> stream;
    Check(factory->CreateStream(&stream));
    Check(stream->InitializeFromFilename(file.c_str(), GENERIC_WRITE));
    EncodeImage(factory, image.source.Get(), image.color.Get(),
                ContainerFor(job), g_settings.jpegQuality / 100.0f,
                stream.Get());
}

std::wstring ConvertImage(const std::wstring& path, Job job, TempFolder& temp) {
    auto factory = ImagingFactory();
    bool opaque = job == Job::Jpg || job == Job::Bmp;
    LoadedImage image = LoadImageFile(factory.Get(), path, opaque);
    std::wstring file = temp.NewFile(ExtensionFor(job));
    SaveImage(factory.Get(), image, job, file);
    return Publish(file, WithoutExtension(path), ExtensionFor(job));
}

////////////////////////////////////////////////////////////////////////////////
// PDF jobs

pdf::Document OpenPdf(const std::wstring& path) {
    try {
        return pdf::Document(ReadWholeFile(path));
    } catch (const pdf::Error& e) {
        Wh_Log(L"PDF: %S", e.what());
        throw UserError{!strcmp(e.what(), "sifreli") ? T(L"PDF şifreli", L"PDF is encrypted")
                                                     : T(L"PDF okunamadı", L"could not read the PDF")};
    }
}

void AddImagePage(pdf::Writer& writer, const std::wstring& path) {
    using pdf::Value;
    auto factory = ImagingFactory();
    LoadedImage image = LoadImageFile(factory.Get(), path, true);
    UINT w = 0, h = 0;
    Check(image.source->GetSize(&w, &h));

    ComPtr<IStream> stream;
    stream.Attach(SHCreateMemStream(nullptr, 0));
    bool jpeg = HasSameFormat(path, Job::Jpg);
    float quality = g_settings.jpegQuality / 100.0f;
    EncodeImage(factory.Get(), image.source.Get(), image.color.Get(),
                GUID_ContainerFormatJpeg, jpeg ? quality : max(quality, 0.95f),
                stream.Get());

    Value picture = Value::Make(Value::Dict);
    picture.Set("/Type", Value::MakeRaw("/XObject"));
    picture.Set("/Subtype", Value::MakeRaw("/Image"));
    picture.Set("/Width", Value::MakeInt(w));
    picture.Set("/Height", Value::MakeInt(h));
    picture.Set("/ColorSpace", Value::MakeRaw("/DeviceRGB"));
    picture.Set("/BitsPerComponent", Value::MakeInt(8));
    picture.Set("/Filter", Value::MakeRaw("/DCTDecode"));
    int pictureId = writer.AddStream(picture, StreamBytes(stream.Get()));

    // A4, portrait or landscape to match the image; the image is fitted and
    // centered.
    double pageW = 595, pageH = 842;
    if (w > h) {
        std::swap(pageW, pageH);
    }
    double scale = min(pageW / w, pageH / h);
    char content[160];
    snprintf(content, sizeof(content), "q %d.%03d 0 0 %d.%03d %d %d cm /I Do Q",
             (int)(w * scale), (int)(fmod(w * scale, 1) * 1000),
             (int)(h * scale), (int)(fmod(h * scale, 1) * 1000),
             (int)((pageW - w * scale) / 2), (int)((pageH - h * scale) / 2));
    int contentId = writer.AddStream(Value::Make(Value::Dict), content);

    Value box = Value::Make(Value::Array);
    box.items = {Value::MakeInt(0), Value::MakeInt(0),
                 Value::MakeInt((int)pageW), Value::MakeInt((int)pageH)};
    Value objects = Value::Make(Value::Dict);
    objects.Set("/I", Value::MakeRef(pictureId));
    Value resources = Value::Make(Value::Dict);
    resources.Set("/XObject", objects);
    Value page = Value::Make(Value::Dict);
    page.Set("/Type", Value::MakeRaw("/Page"));
    page.Set("/Parent", Value::MakeRef(2));
    page.Set("/MediaBox", box);
    page.Set("/Resources", resources);
    page.Set("/Contents", Value::MakeRef(contentId));
    int pageId = writer.Reserve();
    writer.Put(pageId, page);
    writer.AddPage(pageId);
}

// Shrinks only the photos inside; text and drawings stay as they are.
int ShrinkImages(pdf::Document& doc) {
    auto factory = ImagingFactory();
    int changed = 0;
    for (int num : doc.AllObjects()) {
        pdf::Object& object = doc.Get(num);
        if (!object.hasStream) {
            continue;
        }
        const pdf::Value* subtype = doc.Find(object.value, "/Subtype");
        const pdf::Value* filter = doc.Find(object.value, "/Filter");
        if (filter && filter->type == pdf::Value::Array &&
            filter->items.size() == 1) {
            filter = &doc.Resolve(filter->items[0]);
        }
        if (!subtype || !subtype->Is("/Image") || !filter ||
            !filter->Is("/DCTDecode") || object.value.Find("/Decode") ||
            object.value.Find("/Mask") || object.stream.size() < 20000) {
            continue;
        }
        try {
            ComPtr<IStream> input, output;
            input.Attach(SHCreateMemStream((const BYTE*)object.stream.data(),
                                           (UINT)object.stream.size()));
            output.Attach(SHCreateMemStream(nullptr, 0));
            ComPtr<IWICBitmapDecoder> decoder;
            ComPtr<IWICBitmapFrameDecode> frame;
            WICPixelFormatGUID pixelFormat{};
            UINT w = 0, h = 0;
            Check(factory->CreateDecoderFromStream(
                input.Get(), nullptr, WICDecodeMetadataCacheOnDemand, &decoder));
            Check(decoder->GetFrame(0, &frame));
            Check(frame->GetPixelFormat(&pixelFormat));
            Check(frame->GetSize(&w, &h));
            if (pixelFormat != GUID_WICPixelFormat24bppBGR &&
                pixelFormat != GUID_WICPixelFormat8bppGray) {
                continue;
            }
            double scale = min(1.0, 1600.0 / max(w, h));
            UINT newW = max(1u, (UINT)(w * scale)),
                 newH = max(1u, (UINT)(h * scale));
            ComPtr<IWICBitmapScaler> scaler;
            Check(factory->CreateBitmapScaler(&scaler));
            Check(scaler->Initialize(frame.Get(), newW, newH,
                                     WICBitmapInterpolationModeFant));
            ComPtr<IWICFormatConverter> converter;
            Check(factory->CreateFormatConverter(&converter));
            Check(converter->Initialize(scaler.Get(), pixelFormat,
                                        WICBitmapDitherTypeNone, nullptr, 0,
                                        WICBitmapPaletteTypeCustom));
            EncodeImage(factory.Get(), converter.Get(), nullptr,
                        GUID_ContainerFormatJpeg, 0.6f, output.Get());
            std::string smaller = StreamBytes(output.Get());
            if (smaller.size() < object.stream.size() * 9 / 10) {
                object.stream = std::move(smaller);
                object.value.Set("/Width", pdf::Value::MakeInt(newW));
                object.value.Set("/Height", pdf::Value::MakeInt(newH));
                changed++;
            }
        } catch (const winrt::hresult_error&) {
        }
    }
    return changed;
}

std::vector<std::wstring> PdfToImages(const std::wstring& path,
                                      Job job,
                                      TempFolder& temp) {
    namespace wdp = winrt::Windows::Data::Pdf;
    namespace wss = winrt::Windows::Storage::Streams;
    wss::IRandomAccessStream input{nullptr};
    Check(CreateRandomAccessStreamOnFile(
        path.c_str(), 0 /* FileAccessMode::Read */,
        winrt::guid_of<wss::IRandomAccessStream>(), winrt::put_abi(input)));
    wdp::PdfDocument document{nullptr};
    try {
        document = wdp::PdfDocument::LoadFromStreamAsync(input).get();
    } catch (const winrt::hresult_error& e) {
        throw UserError{e.code() == HRESULT_FROM_WIN32(ERROR_WRONG_PASSWORD)
                            ? T(L"PDF şifreli", L"PDF is encrypted")
                            : T(L"PDF okunamadı", L"could not read the PDF")};
    }

    uint32_t count = document.PageCount();
    std::wstring base = WithoutExtension(path);
    std::wstring folder;
    std::vector<std::wstring> outputs;
    for (uint32_t i = 0; i < count; i++) {
        auto page = document.GetPage(i);
        wdp::PdfPageRenderOptions options;
        // Page size is 96 DPI; 200 DPI keeps text readable.
        double width = min(page.Size().Width * 200 / 96.0, 8000.0);
        options.DestinationWidth((uint32_t)max(width, 1.0));
        if (job == Job::Jpg) {
            options.BitmapEncoderId(winrt::guid(CLSID_WICJpegEncoder));
        }
        wss::InMemoryRandomAccessStream output;
        page.RenderToStreamAsync(output, options).get();
        uint32_t size = (uint32_t)output.Size();
        wss::DataReader reader(output.GetInputStreamAt(0));
        reader.LoadAsync(size).get();
        std::string bytes(size, '\0');
        reader.ReadBytes({(uint8_t*)bytes.data(), size});
        page.Close();

        std::wstring file = temp.NewFile(ExtensionFor(job));
        WriteWholeFile(file, bytes);
        if (count == 1) {
            outputs.push_back(Publish(file, base, ExtensionFor(job)));
            break;
        }
        if (folder.empty()) {
            folder = PublishFolder(base + T(L" - sayfalar", L" - pages"));
            outputs.push_back(folder);
        }
        WCHAR name[32];
        swprintf_s(name, T(L"\\Sayfa %03u", L"\\Page %03u"), i + 1);
        Publish(file, folder + name, ExtensionFor(job));
    }
    return outputs;
}

////////////////////////////////////////////////////////////////////////////////
// Office. Documents open read-only with macros disabled.

class Var : public VARIANT {
   public:
    Var() { VariantInit(this); }
    Var(int value) : Var() {
        vt = VT_I4;
        lVal = value;
    }
    Var(bool value) : Var() {
        vt = VT_BOOL;
        boolVal = value ? VARIANT_TRUE : VARIANT_FALSE;
    }
    Var(const std::wstring& value) : Var() {
        vt = VT_BSTR;
        bstrVal = SysAllocString(value.c_str());
    }
    Var(const Var& other) : Var() { VariantCopy(this, const_cast<Var*>(&other)); }
    Var& operator=(const Var& other) {
        VariantCopy(this, const_cast<Var*>(&other));
        return *this;
    }
    ~Var() { VariantClear(this); }
    static Var Missing() {
        Var v;
        v.vt = VT_ERROR;
        v.scode = DISP_E_PARAMNOTFOUND;
        return v;
    }
};

Var Invoke(IDispatch* object,
           PCWSTR name,
           WORD flags,
           std::vector<Var> args = {}) {
    if (!object) {
        winrt::throw_hresult(E_POINTER);
    }
    // English language id: Excel rejects ids other than its own language.
    constexpr LCID lcid = 0x409;
    LPOLESTR mutableName = const_cast<LPOLESTR>(name);
    DISPID id;
    Check(object->GetIDsOfNames(IID_NULL, &mutableName, 1, lcid, &id));
    std::reverse(args.begin(), args.end());
    DISPPARAMS params{args.data(), nullptr, (UINT)args.size(), 0};
    DISPID put = DISPID_PROPERTYPUT;
    if (flags == DISPATCH_PROPERTYPUT) {
        params.rgdispidNamedArgs = &put;
        params.cNamedArgs = 1;
    }
    Var result;
    EXCEPINFO info{};
    HRESULT hr = object->Invoke(id, IID_NULL, lcid, flags, &params,
                                flags == DISPATCH_PROPERTYPUT ? nullptr : &result,
                                &info, nullptr);
    if (FAILED(hr)) {
        Wh_Log(L"Office %s: %08X %s", name, hr,
               info.bstrDescription ? info.bstrDescription : L"");
    }
    SysFreeString(info.bstrDescription);
    SysFreeString(info.bstrSource);
    SysFreeString(info.bstrHelpFile);
    Check(hr);
    return result;
}

ComPtr<IDispatch> GetObjectProperty(IDispatch* object, PCWSTR name) {
    Var v = Invoke(object, name, DISPATCH_PROPERTYGET);
    ComPtr<IDispatch> result;
    if (v.vt == VT_DISPATCH) {
        result = v.pdispVal;
    }
    return result;
}

ComPtr<IDispatch> CallForObject(IDispatch* object,
                                PCWSTR name,
                                std::vector<Var> args) {
    Var v = Invoke(object, name, DISPATCH_METHOD, std::move(args));
    ComPtr<IDispatch> result;
    if (v.vt == VT_DISPATCH) {
        result = v.pdispVal;
    }
    return result;
}

void Put(IDispatch* object, PCWSTR name, Var value) {
    Invoke(object, name, DISPATCH_PROPERTYPUT, {value});
}

////////////////////////////////////////////////////////////////////////////////
// Persistent data. Windhawk's storage belongs to the computer and is shared by
// its accounts, so every name carries the account's SID.

const std::wstring& UserSid() {
    static const std::wstring sid = [] {
        std::wstring result;
        HANDLE token = nullptr;
        if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
            alignas(TOKEN_USER) BYTE
                buffer[sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE];
            DWORD size = 0;
            PWSTR text = nullptr;
            if (GetTokenInformation(token, TokenUser, buffer, sizeof(buffer),
                                    &size) &&
                ConvertSidToStringSidW(((TOKEN_USER*)buffer)->User.Sid, &text)) {
                result = text;
                LocalFree(text);
            }
            CloseHandle(token);
        }
        return result;
    }();
    return sid;
}

std::wstring UserKey(PCWSTR name) {
    return std::wstring(name) + L"-" + UserSid();
}

// Ends a record in a stored list. Line breaks do not survive portable Windhawk,
// which keeps the values in an INI file.
constexpr WCHAR kRecordEnd = 0x1E;

void SaveText(PCWSTR name, const std::wstring& text) {
    if (text.empty()) {
        Wh_DeleteValue(UserKey(name).c_str());
    } else {
        Wh_SetStringValue(UserKey(name).c_str(), text.c_str());
    }
}

std::wstring LoadText(PCWSTR name) {
    std::vector<WCHAR> buffer(256 * 1024);
    Wh_GetStringValue(UserKey(name).c_str(), buffer.data(), buffer.size());
    return buffer.data();
}

////////////////////////////////////////////////////////////////////////////////
// Word asks before it opens a PDF, which would stop an invisible Word. The
// question is turned off only while a conversion runs. The old state is stored
// first, so it is also put back at the next start if the process was killed.

constexpr PCWSTR kPdfWarning = L"DisableConvertPdfWarning";
// The unloading thread can restore while the job thread is still writing.
std::mutex g_pdfWarningMutex;

void RestorePdfWarning() {
    std::lock_guard lock(g_pdfWarningMutex);
    // <1: value existed, 0: not>|<old value>|<key>
    std::wstring saved = LoadText(L"wordWarning");
    size_t first = saved.find(L'|'), second = saved.find(L'|', first + 1);
    if (first == std::wstring::npos || second == std::wstring::npos) {
        return;
    }
    std::wstring key = saved.substr(second + 1);
    if (saved[0] == L'1') {
        DWORD value = wcstoul(saved.c_str() + first + 1, nullptr, 10);
        RegSetKeyValueW(HKEY_CURRENT_USER, key.c_str(), kPdfWarning, REG_DWORD,
                        &value, sizeof(value));
    } else {
        RegDeleteKeyValueW(HKEY_CURRENT_USER, key.c_str(), kPdfWarning);
    }
    SaveText(L"wordWarning", L"");
}

class QuietPdfOpen {
   public:
    QuietPdfOpen() {
        WCHAR version[64] = L"";
        DWORD size = sizeof(version);
        RegGetValueW(HKEY_CLASSES_ROOT, L"Word.Application\\CurVer", nullptr,
                     RRF_RT_REG_SZ, nullptr, version, &size);
        PCWSTR number = wcsrchr(version, L'.');
        if (!number) {
            return;  // Word is not installed.
        }
        std::wstring key = std::wstring(L"Software\\Microsoft\\Office\\") +
                           (number + 1) + L".0\\Word\\Options";
        std::lock_guard lock(g_pdfWarningMutex);
        // The key is missing if this user has never opened Word; Word creates it
        // at its first start anyway.
        HKEY options = nullptr;
        if (RegCreateKeyExW(HKEY_CURRENT_USER, key.c_str(), 0, nullptr, 0,
                            KEY_QUERY_VALUE | KEY_SET_VALUE, nullptr, &options,
                            nullptr)) {
            return;
        }
        DWORD before = 0, quiet = 1;
        size = sizeof(before);
        bool existed = RegGetValueW(options, nullptr, kPdfWarning,
                                    RRF_RT_REG_DWORD, nullptr, &before,
                                    &size) == ERROR_SUCCESS;
        SaveText(L"wordWarning", std::wstring(existed ? L"1|" : L"0|") +
                                     std::to_wstring(before) + L"|" + key);
        RegSetValueExW(options, kPdfWarning, 0, REG_DWORD, (const BYTE*)&quiet,
                       sizeof(quiet));
        RegCloseKey(options);
    }
    ~QuietPdfOpen() { RestorePdfWarning(); }
};

class Office {
   public:
    ~Office() {
        Quit(word, false);
        Quit(excel, false);
        Quit(slides, true);
    }

    // Saves as PDF, DOCX or plain text.
    void SaveFromWord(const std::wstring& input,
                      const std::wstring& output,
                      Job job) {
        if (!word) {
            word = Start(L"Word.Application", L"Word");
            Put(word.Get(), L"Visible", false);
            Put(word.Get(), L"DisplayAlerts", 0);
            Put(word.Get(), L"AutomationSecurity", 3);
        }
        Var none = Var::Missing();
        bool text = !_wcsicmp(PathFindExtensionW(input.c_str()), L".txt");
        // With a password Word does not ask; it is ignored for files without
        // one.
        auto documents = GetObjectProperty(word.Get(), L"Documents");
        auto document = CallForObject(
            documents.Get(), L"Open",
            {Var(input), Var(false), Var(true), Var(false),
             Var(std::wstring(L"?")), none, none, none, none, none,
             text ? Var(TextEncoding(input)) : none, Var(false), none, none,
             Var(true)});
        try {
            if (job == Job::Word) {
                Invoke(document.Get(), L"SaveAs2", DISPATCH_METHOD,
                       {Var(output), Var(16)});
            } else if (job == Job::Text) {
                Invoke(document.Get(), L"SaveAs2", DISPATCH_METHOD,
                       {Var(output), Var(2), none, none, Var(false), none, none,
                        none, none, none, none, Var(65001)});
            } else {
                Invoke(document.Get(), L"ExportAsFixedFormat", DISPATCH_METHOD,
                       {Var(output), Var(17)});
            }
        } catch (...) {
            Close(document.Get(), {Var(0)});
            throw;
        }
        Close(document.Get(), {Var(0)});
    }

    void PdfFromExcel(const std::wstring& input, const std::wstring& output) {
        if (!excel) {
            excel = Start(L"Excel.Application", L"Excel");
            Put(excel.Get(), L"Visible", false);
            Put(excel.Get(), L"DisplayAlerts", false);
            Put(excel.Get(), L"AutomationSecurity", 3);
        }
        Var none = Var::Missing();
        auto books = GetObjectProperty(excel.Get(), L"Workbooks");
        auto book = CallForObject(
            books.Get(), L"Open",
            {Var(input), Var(0), Var(true), none, Var(std::wstring(L"?")), none,
             Var(true), none, none, none, Var(false), none, Var(false),
             Var(true)});
        try {
            Invoke(book.Get(), L"ExportAsFixedFormat", DISPATCH_METHOD,
                   {Var(0), Var(output)});
        } catch (...) {
            Close(book.Get(), {Var(false)});
            throw;
        }
        Close(book.Get(), {Var(false)});
    }

    void PdfFromSlides(const std::wstring& input, const std::wstring& output) {
        if (!slides) {
            slides = Start(L"PowerPoint.Application", L"PowerPoint");
            Put(slides.Get(), L"AutomationSecurity", 3);
        }
        auto presentations = GetObjectProperty(slides.Get(), L"Presentations");
        auto presentation =
            CallForObject(presentations.Get(), L"Open",
                          {Var(input), Var(-1), Var(0), Var(0)});
        try {
            Invoke(presentation.Get(), L"SaveAs", DISPATCH_METHOD,
                   {Var(output), Var(32)});
        } catch (...) {
            Close(presentation.Get(), {});
            throw;
        }
        Close(presentation.Get(), {});
    }

   private:
    ComPtr<IDispatch> word, excel, slides;

    static ComPtr<IDispatch> Start(PCWSTR progId, PCWSTR name) {
        CLSID clsid;
        ComPtr<IDispatch> app;
        if (FAILED(CLSIDFromProgID(progId, &clsid)) ||
            FAILED(CoCreateInstance(clsid, nullptr, CLSCTX_LOCAL_SERVER,
                                    IID_PPV_ARGS(&app)))) {
            throw UserError{std::wstring(name) + T(L" açılamadı", L" could not open")};
        }
        return app;
    }
    static void Close(IDispatch* document, std::vector<Var> args) {
        try {
            Invoke(document, L"Close", DISPATCH_METHOD, std::move(args));
        } catch (const winrt::hresult_error&) {
        }
    }
    static void Quit(ComPtr<IDispatch>& app, bool shared) {
        if (!app) {
            return;
        }
        try {
            // PowerPoint runs as a single instance: if the user has a
            // presentation open, the program is not closed.
            if (shared) {
                auto open = GetObjectProperty(app.Get(), L"Presentations");
                Var count = Invoke(open.Get(), L"Count", DISPATCH_PROPERTYGET);
                Var visible = Invoke(app.Get(), L"Visible", DISPATCH_PROPERTYGET);
                if (count.lVal > 0 || visible.lVal != 0) {
                    return;
                }
            }
            Invoke(app.Get(), L"Quit", DISPATCH_METHOD);
        } catch (const winrt::hresult_error&) {
        }
    }
    static int TextEncoding(const std::wstring& path) {
        std::string data = ReadWholeFile(path);
        if (data.starts_with("\xFF\xFE")) {
            return 1200;
        }
        return data.empty() ||
                       MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS,
                                           data.data(), (int)data.size(),
                                           nullptr, 0)
                   ? 65001
                   : (int)GetACP();
    }
};

// New password-protected Office files start with the old OLE container instead
// of ZIP. Trying to open them can hang on a hidden password window.
void RefuseLockedOffice(const std::wstring& path) {
    PCWSTR ext = PathFindExtensionW(path.c_str());
    if (wcslen(ext) != 5 || towlower(ext[4]) == L'l') {
        return;
    }
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ,
                              FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                              OPEN_EXISTING, 0, nullptr);
    BYTE head[4]{};
    DWORD read = 0;
    if (file != INVALID_HANDLE_VALUE) {
        ReadFile(file, head, 4, &read, nullptr);
        CloseHandle(file);
    }
    if (head[0] == 0xD0 && head[1] == 0xCF) {
        throw UserError{T(L"belge parolalı", L"document is password protected")};
    }
}

std::wstring MakePdf(const std::wstring& path, Office& office, TempFolder& temp) {
    std::wstring output = temp.NewFile(L".pdf");
    Kind kind = KindOf(path);
    if (kind == Kind::Image) {
        pdf::Writer writer;
        AddImagePage(writer, path);
        WriteWholeFile(output, writer.Finish());
        return output;
    }
    RefuseLockedOffice(path);
    if (kind == Kind::Word) {
        office.SaveFromWord(path, output, Job::PdfEach);
    } else if (kind == Kind::Excel) {
        office.PdfFromExcel(path, output);
    } else {
        office.PdfFromSlides(path, output);
    }
    return output;
}

////////////////////////////////////////////////////////////////////////////////
// ZIP (with the tar.exe that ships with Windows)

std::wstring MakeZip(const std::vector<std::wstring>& paths, TempFolder& temp) {
    WCHAR windows[MAX_PATH];
    GetWindowsDirectoryW(windows, MAX_PATH);
    BOOL wow64 = FALSE;
    IsWow64Process(GetCurrentProcess(), &wow64);
    std::wstring tar = std::wstring(windows) +
                       (wow64 ? L"\\Sysnative" : L"\\System32") + L"\\tar.exe";
    std::wstring output = temp.NewFile(L".zip");
    std::wstring command = L"\"" + tar + L"\" -a -cf \"" + output + L"\"";
    for (const std::wstring& path : paths) {
        size_t slash = path.find_last_of(L'\\');
        std::wstring folder = path.substr(0, slash), name = path.substr(slash + 1);
        if (folder.ends_with(L':')) {
            folder += L"\\.";
        }
        if (name.starts_with(L'@') || name.starts_with(L'-')) {
            name = L"./" + name;
        }
        command += L" -C \"" + folder + L"\" \"" + name + L"\"";
    }
    if (command.size() > 32000) {
        throw UserError{T(L"çok fazla dosya", L"too many files")};
    }
    STARTUPINFOW si{.cb = sizeof(si)};
    PROCESS_INFORMATION pi{};
    if (!CreateProcessW(tar.c_str(), command.data(), nullptr, nullptr, FALSE,
                        CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
        throw UserError{T(L"ZIP aracı bulunamadı", L"ZIP tool not found")};
    }
    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD code = 1;
    GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    if (code != 0) {
        throw UserError{T(L"ZIP yapılamadı", L"could not create ZIP")};
    }
    std::wstring base = paths.size() == 1 ? WithoutExtension(paths[0])
                                          : paths[0].substr(
                                                0, paths[0].find_last_of(L'\\')) +
                                                T(L"\\Arşiv", L"\\Archive");
    return Publish(output, base, L".zip");
}

////////////////////////////////////////////////////////////////////////////////

bool JobAccepts(Job job, Kind kind) {
    switch (job) {
        case Job::PdfEach:
            return kind != Kind::Pdf && kind != Kind::Other;
        case Job::PdfOne:
            return kind != Kind::Other;
        case Job::Word:
        case Job::Text:
        case Job::Split:
        case Job::Rotate:
        case Job::Shrink:
            return kind == Kind::Pdf;
        case Job::Png:
        case Job::Jpg:
            return kind == Kind::Image || kind == Kind::Pdf;
        case Job::Bmp:
        case Job::Tiff:
            return kind == Kind::Image;
        case Job::Zip:
            return true;
    }
    return false;
}

void RunOne(Job job,
            const std::wstring& path,
            Office& office,
            TempFolder& temp,
            JobResult& result) {
    std::wstring base = WithoutExtension(path);
    switch (job) {
        case Job::PdfEach:
            result.outputs.push_back(
                Publish(MakePdf(path, office, temp), base, L".pdf"));
            break;
        case Job::Word:
        case Job::Text: {
            OpenPdf(path);  // If encrypted or damaged, do not open Word at all
            PCWSTR ext = job == Job::Word ? L".docx" : L".txt";
            std::wstring file = temp.NewFile(ext), copy = temp.NewFile(L".pdf");
            if (!CopyFileW(path.c_str(), copy.c_str(), TRUE)) {
                throw UserError{T(L"dosya okunamadı", L"could not read the file")};
            }
            SetFileAttributesW(copy.c_str(), FILE_ATTRIBUTE_NORMAL);
            QuietPdfOpen quiet;
            office.SaveFromWord(copy, file, job);
            result.outputs.push_back(Publish(file, base, ext));
            break;
        }
        case Job::Split: {
            pdf::Document doc = OpenPdf(path);
            if (doc.pages.size() < 2) {
                result.skipped++;
                result.reason = T(L"PDF tek sayfa", L"PDF has one page");
                break;
            }
            std::wstring folder = PublishFolder(base + T(L" - sayfalar", L" - pages"));
            for (size_t i = 0; i < doc.pages.size(); i++) {
                pdf::Writer writer;
                writer.CopyPages(doc, {doc.pages[i]});
                std::wstring file = temp.NewFile(L".pdf");
                WriteWholeFile(file, writer.Finish());
                WCHAR name[32];
                swprintf_s(name, T(L"\\Sayfa %03u", L"\\Page %03u"), (unsigned)i + 1);
                Publish(file, folder + name, L".pdf");
            }
            result.outputs.push_back(folder);
            break;
        }
        case Job::Rotate: {
            pdf::Document doc = OpenPdf(path);
            pdf::Rotate(doc, 90);
            std::wstring file = temp.NewFile(L".pdf");
            WriteWholeFile(file, pdf::Writer::Rewrite(doc));
            result.outputs.push_back(
                Publish(file, base + T(L" - döndürülmüş", L" - rotated"), L".pdf"));
            break;
        }
        case Job::Shrink: {
            size_t before = ReadWholeFile(path).size();
            pdf::Document doc = OpenPdf(path);
            int changed = ShrinkImages(doc);
            std::string smaller =
                changed ? pdf::Writer::Rewrite(doc) : std::string();
            if (!changed || smaller.size() > before * 95 / 100) {
                result.skipped++;
                result.reason = T(L"PDF zaten küçük", L"PDF is already small");
                break;
            }
            std::wstring file = temp.NewFile(L".pdf");
            WriteWholeFile(file, smaller);
            result.outputs.push_back(Publish(file, base + T(L" - küçük", L" - small"), L".pdf"));
            break;
        }
        case Job::Png:
        case Job::Jpg:
        case Job::Bmp:
        case Job::Tiff:
            if (KindOf(path) == Kind::Pdf) {
                for (auto& output : PdfToImages(path, job, temp)) {
                    result.outputs.push_back(std::move(output));
                }
            } else if (HasSameFormat(path, job)) {
                result.skipped++;
                result.reason = T(L"zaten bu türde", L"already this type");
            } else {
                result.outputs.push_back(ConvertImage(path, job, temp));
            }
            break;
        default:
            break;
    }
}

JobResult RunJob(Job job, const std::vector<std::wstring>& paths) {
    JobResult result;
    auto guarded = [&](auto work) {
        try {
            work();
        } catch (const UserError& e) {
            result.failed++;
            result.reason = e.text;
        } catch (const winrt::hresult_error& e) {
            Wh_Log(L"Job error: %08X", (unsigned)e.code().value);
            result.failed++;
            result.reason = T(L"dosya açılamadı veya desteklenmiyor", L"file could not be opened or is not supported");
        } catch (const std::exception& e) {
            Wh_Log(L"Job error: %S", e.what());
            result.failed++;
            result.reason = T(L"dosya işlenemedi", L"could not process the file");
        }
    };
    TempFolder temp;
    if (job == Job::Zip) {
        guarded([&] { result.outputs.push_back(MakeZip(paths, temp)); });
        return result;
    }
    Office office;
    if (job == Job::PdfOne) {
        // If even one fails nothing is merged: a missing document might go
        // unnoticed.
        guarded([&] {
            pdf::Writer writer;
            for (const std::wstring& path : paths) {
                try {
                    if (KindOf(path) == Kind::Image) {
                        AddImagePage(writer, path);
                    } else {
                        pdf::Document doc = OpenPdf(
                            KindOf(path) == Kind::Pdf ? path
                                                      : MakePdf(path, office, temp));
                        writer.CopyPages(doc, doc.pages);
                    }
                } catch (const UserError& e) {
                    throw UserError{std::wstring(PathFindFileNameW(path.c_str())) +
                                    L": " + e.text};
                }
            }
            std::wstring file = temp.NewFile(L".pdf");
            WriteWholeFile(file, writer.Finish());
            result.outputs.push_back(Publish(
                file, WithoutExtension(paths[0]) + T(L" - birleşik", L" - merged"), L".pdf"));
        });
        return result;
    }
    for (const std::wstring& path : paths) {
        guarded([&] { RunOne(job, path, office, temp, result); });
    }
    return result;
}

////////////////////////////////////////////////////////////////////////////////
// Reminders. Times are local minutes since 1601.

using Minutes = long long;
constexpr Minutes kDay = 24 * 60;

Minutes ToMinutes(SYSTEMTIME t) {
    FILETIME f;
    t.wSecond = t.wMilliseconds = 0;
    if (!SystemTimeToFileTime(&t, &f)) {
        return 0;
    }
    return (Minutes)(((ULONGLONG)f.dwHighDateTime << 32 | f.dwLowDateTime) /
                     600000000);
}

SYSTEMTIME FromMinutes(Minutes minutes) {
    ULONGLONG ticks = (ULONGLONG)minutes * 600000000;
    FILETIME f{(DWORD)ticks, (DWORD)(ticks >> 32)};
    SYSTEMTIME t{};
    FileTimeToSystemTime(&f, &t);
    return t;
}

Minutes Now() {
    SYSTEMTIME t;
    GetLocalTime(&t);
    return ToMinutes(t);
}

Minutes DayOf(Minutes minutes) {
    return minutes / kDay;
}

constexpr PCWSTR kMonthsTr[] = {L"Ocak",    L"Şubat", L"Mart",  L"Nisan",
                                L"Mayıs",   L"Haziran", L"Temmuz", L"Ağustos",
                                L"Eylül",   L"Ekim",  L"Kasım", L"Aralık"};
constexpr PCWSTR kDaysTr[] = {L"Pazar",    L"Pazartesi", L"Salı", L"Çarşamba",
                              L"Perşembe", L"Cuma",      L"Cumartesi"};
constexpr PCWSTR kShortDaysTr[] = {L"Paz", L"Pzt", L"Sal", L"Çar",
                                   L"Per", L"Cum", L"Cmt"};
constexpr PCWSTR kMonthsEn[] = {L"January", L"February", L"March",
                                L"April",   L"May",      L"June",
                                L"July",    L"August",   L"September",
                                L"October", L"November", L"December"};
constexpr PCWSTR kDaysEn[] = {L"Sunday",   L"Monday", L"Tuesday", L"Wednesday",
                              L"Thursday", L"Friday", L"Saturday"};
constexpr PCWSTR kShortDaysEn[] = {L"Sun", L"Mon", L"Tue", L"Wed",
                                   L"Thu", L"Fri", L"Sat"};
// Shown names follow the interface language; reminder text understands both
// languages.
#define kMonths (g_english ? kMonthsEn : kMonthsTr)
#define kDays (g_english ? kDaysEn : kDaysTr)
#define kShortDays (g_english ? kShortDaysEn : kShortDaysTr)

struct Reminder {
    Minutes when;
    std::wstring text;
};

std::wstring Lower(const std::wstring& text) {
    std::wstring out(text.size(), L'\0');
    LCMapStringEx(T(L"tr-TR", L"en-US"), LCMAP_LOWERCASE | LCMAP_LINGUISTIC_CASING,
                  text.c_str(), (int)text.size(), out.data(), (int)out.size(),
                  nullptr, nullptr, 0);
    return out;
}

std::vector<std::wstring> Split(const std::wstring& text, WCHAR separator) {
    std::vector<std::wstring> parts;
    for (size_t start = 0; start <= text.size();) {
        size_t end = min(text.find(separator, start), text.size());
        if (end > start) {
            parts.push_back(text.substr(start, end - start));
        }
        start = end + 1;
    }
    return parts;
}

// "annemi ara 18:00", "yarın 9.30 toplantı", "akşam 6'da spor", "call mum 6pm",
// "10 dk sonra çay", "15 aralık 14:00 diş", "cuma 10:00 ödeme"
bool ParseReminder(const std::wstring& input,
                   Minutes now,
                   Minutes chosenDay,
                   Reminder& out) {
    auto words = Split(input, L' ');
    std::vector<std::wstring> low;
    for (const auto& word : words) {
        low.push_back(Lower(word));
    }
    std::vector<bool> used(words.size());
    auto number = [](const std::wstring& s, size_t& at) {
        int value = -1;
        size_t start = at;
        while (at < s.size() && at - start < 4 && iswdigit(s[at])) {
            value = max(value, 0) * 10 + (s[at++] - L'0');
        }
        return value;
    };
    auto is = [](const std::wstring& s, std::initializer_list<PCWSTR> list) {
        return std::any_of(list.begin(), list.end(),
                           [&](PCWSTR x) { return s == x; });
    };

    // "10 dk sonra", "in 10 min"
    for (size_t i = 0; i + 2 < words.size(); i++) {
        size_t at = 0, n = low[i] == L"in" ? i + 1 : i;
        int value = number(low[n], at);
        bool minute = is(low[n + 1], {L"dk", L"dakika", L"min", L"mins",
                                      L"minute", L"minutes"});
        bool hour = is(low[n + 1], {L"saat", L"sa", L"h", L"hour", L"hours"});
        if (value > 0 && at == low[n].size() && (minute || hour) &&
            (n > i || low[i + 2] == L"sonra")) {
            used[i] = used[i + 1] = used[i + 2] = true;
            out.when = now + value * (hour ? 60 : 1);
            goto text;
        }
    }
    {
        Minutes day = chosenDay;
        bool dated = chosenDay != DayOf(now);
        int hour = -1, minute = 0;
        bool exact = false, evening = false, morning = false;
        for (size_t i = 0; i < words.size(); i++) {
            const std::wstring& w = low[i];
            if (is(w, {L"akşam", L"gece"})) {
                evening = used[i] = true;
                continue;
            }
            if (is(w, {L"sabah"})) {
                morning = used[i] = true;
                continue;
            }
            if (is(w, {L"bugün", L"today"})) {
                day = DayOf(now);
                dated = used[i] = true;
                continue;
            }
            if (is(w, {L"yarın", L"tomorrow"})) {
                day = DayOf(now) + 1;
                dated = used[i] = true;
                continue;
            }
            int weekday = -1;
            for (int d = 0; d < 7; d++) {
                if (w == Lower(kDaysTr[d]) || w == Lower(kDaysEn[d]) ||
                    w == Lower(kShortDaysEn[d])) {
                    weekday = d;
                }
            }
            if (weekday >= 0) {
                int today = FromMinutes(now).wDayOfWeek;
                day = DayOf(now) + (weekday - today + 7) % 7;
                dated = used[i] = true;
                continue;
            }
            size_t at = 0;
            int value = number(w, at);
            if (value < 0) {
                continue;
            }
            // "15 aralık" (15 December)
            if (at == w.size() && i + 1 < words.size()) {
                int month = -1;
                for (int m = 0; m < 12; m++) {
                    if (low[i + 1] == Lower(kMonthsTr[m]) ||
                        low[i + 1] == Lower(kMonthsEn[m]) ||
                        low[i + 1] == Lower(std::wstring(kMonthsEn[m], 3))) {
                        month = m + 1;
                    }
                }
                if (month > 0) {
                    SYSTEMTIME t = FromMinutes(now);
                    t.wMonth = (WORD)month;
                    t.wDay = (WORD)value;
                    t.wHour = t.wMinute = 0;
                    if (!ToMinutes(t)) {
                        return false;
                    }
                    if (DayOf(ToMinutes(t)) < DayOf(now)) {
                        t.wYear++;
                    }
                    day = DayOf(ToMinutes(t));
                    dated = used[i] = used[i + 1] = true;
                    i++;
                    continue;
                }
            }
            if (hour >= 0 || value > 23) {
                continue;
            }
            int part = 0;
            bool colon = false;
            if (at + 2 < w.size() + 0 && (w[at] == L':' || w[at] == L'.') &&
                iswdigit(w[at + 1]) && iswdigit(w[at + 2])) {
                at++;
                part = number(w, at);
                colon = true;
                if (part > 59) {
                    continue;
                }
            }
            std::wstring tail = w.substr(at);
            bool am = tail == L"am", pm = tail == L"pm";
            bool suffix = is(tail, {L"'da", L"'de", L"'ta", L"'te", L"’da",
                                    L"’de", L"’ta", L"’te", L"da", L"de", L"ta",
                                    L"te"});
            bool before = i && is(low[i - 1], {L"saat", L"akşam", L"sabah",
                                               L"gece", L"at"});
            if (!(tail.empty() ? colon || before : am || pm || suffix)) {
                continue;
            }
            hour = value;
            minute = part;
            exact = am || pm || w[0] == L'0' || value > 12;
            if (pm && hour < 12) {
                hour += 12;
            }
            if (am && hour == 12) {
                hour = 0;
            }
            used[i] = true;
            if (i && is(low[i - 1], {L"saat", L"at"})) {
                used[i - 1] = true;
            }
        }
        if (hour < 0) {
            return false;
        }
        if (evening && hour < 12 && hour > 4) {
            hour += 12;
        } else if (!exact && !morning && !dated && hour < 12 &&
                   day * kDay + hour * 60 + minute <= now &&
                   day * kDay + (hour + 12) * 60 + minute > now) {
            hour += 12;  // "6:30" written in the afternoon means the evening.
        }
        out.when = day * kDay + hour * 60 + minute;
        if (out.when <= now) {
            if (dated && day != DayOf(now)) {
                return false;
            }
            out.when += kDay;
        }
    }
text:
    out.text.clear();
    for (size_t i = 0; i < words.size(); i++) {
        if (!used[i]) {
            out.text += (out.text.empty() ? L"" : L" ") + words[i];
        }
    }
    if (out.text.empty()) {
        out.text = T(L"Hatırlatma", L"Reminder");
    }
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// Persistent list

std::vector<std::wstring> LoadLines(PCWSTR name) {
    return Split(LoadText(name), kRecordEnd);
}

////////////////////////////////////////////////////////////////////////////////
// Weather (open-meteo.com). The city name goes to the geocoding address, the
// coordinates it returns to the forecast address. Nothing is sent until the
// user types a city.

struct Weather {
    struct Day {
        std::wstring name;
        int low = 0, high = 0, code = 0;
    };
    bool ok = false;
    std::wstring city, error;
    int temperature = 0, feels = 0, code = 0;
    std::vector<Day> days;
};

std::string HttpGet(PCWSTR host, const std::wstring& path) {
    struct Handle {
        HINTERNET h;
        ~Handle() { WinHttpCloseHandle(h); }
    };
    Handle session{WinHttpOpen(L"Windhawk-" WH_MOD_ID, WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                               nullptr, nullptr, 0)};
    WinHttpSetTimeouts(session.h, 5000, 5000, 8000, 8000);
    Handle connection{
        WinHttpConnect(session.h, host, INTERNET_DEFAULT_HTTPS_PORT, 0)};
    Handle request{WinHttpOpenRequest(connection.h, L"GET", path.c_str(),
                                      nullptr, nullptr, nullptr,
                                      WINHTTP_FLAG_SECURE)};
    DWORD status = 0, size = sizeof(status);
    if (!WinHttpSendRequest(request.h, nullptr, 0, nullptr, 0, 0, 0) ||
        !WinHttpReceiveResponse(request.h, nullptr) ||
        !WinHttpQueryHeaders(request.h,
                             WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                             nullptr, &status, &size, nullptr) ||
        status != 200) {
        throw UserError{T(L"Hava durumu alınamadı", L"Could not get the weather")};
    }
    std::string body;
    char buffer[8192];
    while (WinHttpReadData(request.h, buffer, sizeof(buffer), &size) && size &&
           body.size() < (1 << 20)) {
        body.append(buffer, size);
    }
    return body;
}

std::wstring UrlEncode(const std::wstring& text) {
    std::wstring out;
    for (unsigned char c : winrt::to_string(text)) {
        WCHAR hex[8];
        swprintf_s(hex, L"%%%02X", c);
        out += hex;
    }
    return out;
}

Weather FetchWeather(const std::wstring& city) {
    namespace json = winrt::Windows::Data::Json;
    Weather w;
    w.city = city;
    try {
        auto places = json::JsonObject::Parse(winrt::to_hstring(HttpGet(
            L"geocoding-api.open-meteo.com",
            T(L"/v1/search?count=1&language=tr&name=", L"/v1/search?count=1&language=en&name=") + UrlEncode(city))));
        auto results = places.TryLookup(L"results");
        if (!results || !results.GetArray().Size()) {
            throw UserError{T(L"Şehir bulunamadı", L"City not found")};
        }
        auto place = results.GetArray().GetObjectAt(0);
        w.city = place.GetNamedString(L"name");
        WCHAR path[400];
        swprintf_s(path,
                   L"/v1/forecast?latitude=%.4f&longitude=%.4f&current="
                   L"temperature_2m,apparent_temperature,weather_code&daily="
                   L"weather_code,temperature_2m_max,temperature_2m_min"
                   L"&forecast_days=4&timezone=auto",
                   place.GetNamedNumber(L"latitude"),
                   place.GetNamedNumber(L"longitude"));
        auto root = json::JsonObject::Parse(
            winrt::to_hstring(HttpGet(L"api.open-meteo.com", path)));
        auto current = root.GetNamedObject(L"current");
        auto round = [](double v) { return (int)floor(v + 0.5); };
        w.temperature = round(current.GetNamedNumber(L"temperature_2m"));
        w.feels = round(current.GetNamedNumber(L"apparent_temperature"));
        w.code = (int)current.GetNamedNumber(L"weather_code");
        auto daily = root.GetNamedObject(L"daily");
        auto time = daily.GetNamedArray(L"time");
        for (uint32_t i = 0; i < time.Size(); i++) {
            SYSTEMTIME t{};
            std::wstring date(time.GetStringAt(i));
            swscanf_s(date.c_str(), L"%hd-%hd-%hd", &t.wYear, &t.wMonth, &t.wDay);
            w.days.push_back(
                {kShortDays[FromMinutes(ToMinutes(t)).wDayOfWeek],
                 round(daily.GetNamedArray(L"temperature_2m_min").GetNumberAt(i)),
                 round(daily.GetNamedArray(L"temperature_2m_max").GetNumberAt(i)),
                 (int)daily.GetNamedArray(L"weather_code").GetNumberAt(i)});
        }
        w.ok = !w.days.empty();
    } catch (const UserError& e) {
        w.error = e.text;
    } catch (const winrt::hresult_error&) {
        w.error = T(L"Hava durumu alınamadı", L"Could not get the weather");
    }
    return w;
}

std::wstring WeatherText(int code) {
    return code == 0    ? T(L"Açık", L"Clear")
           : code <= 2  ? T(L"Parçalı bulutlu", L"Partly cloudy")
           : code == 3  ? T(L"Kapalı", L"Overcast")
           : code <= 48 ? T(L"Sisli", L"Fog")
           : code <= 57 ? T(L"Çiseleme", L"Drizzle")
           : code <= 67 ? T(L"Yağmurlu", L"Rain")
           : code <= 77 ? T(L"Karlı", L"Snow")
           : code <= 82 ? T(L"Sağanak", L"Showers")
           : code <= 86 ? T(L"Kar sağanağı", L"Snow showers")
                        : T(L"Fırtına", L"Thunderstorm");
}

////////////////////////////////////////////////////////////////////////////////
// Quick controls

struct Controls {
    float volume = -1;
    bool muted = false;
    std::wstring speaker, network;
    int brightness = -1;
    int wifi = -1, bluetooth = -1, night = -1;  // -1: missing or unreadable
};

ComPtr<IMMDevice> Speaker() {
    ComPtr<IMMDeviceEnumerator> devices;
    ComPtr<IMMDevice> device;
    if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                   CLSCTX_ALL, IID_PPV_ARGS(&devices)))) {
        devices->GetDefaultAudioEndpoint(eRender, eConsole, &device);
    }
    return device;
}

ComPtr<IAudioEndpointVolume> SpeakerVolume() {
    ComPtr<IAudioEndpointVolume> volume;
    if (auto device = Speaker()) {
        device->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr,
                         (void**)volume.GetAddressOf());
    }
    return volume;
}

ComPtr<IDispatch> BrightnessObject(const std::wstring& name) {
    CLSID clsid;
    ComPtr<IDispatch> locator;
    Check(CLSIDFromProgID(L"WbemScripting.SWbemLocator", &clsid));
    Check(CoCreateInstance(clsid, nullptr, CLSCTX_INPROC_SERVER,
                           IID_PPV_ARGS(&locator)));
    auto service = CallForObject(locator.Get(), L"ConnectServer",
                                 {std::wstring(L"."), std::wstring(L"root\\wmi")});
    auto found = CallForObject(service.Get(), L"ExecQuery",
                               {L"SELECT * FROM " + name});
    return CallForObject(found.Get(), L"ItemIndex", {0});
}

void SetBrightness(int percent) {
    try {
        Invoke(BrightnessObject(L"WmiMonitorBrightnessMethods").Get(),
               L"WmiSetBrightness", DISPATCH_METHOD, {0, percent});
    } catch (const winrt::hresult_error&) {
    }
}

// Reads the on/off state of every radio; changes it first if asked.
int WifiState(int wanted = -1) {
    HANDLE client;
    DWORD version, size;
    int state = -1;
    if (WlanOpenHandle(2, nullptr, &version, &client)) {
        return -1;
    }
    WLAN_INTERFACE_INFO_LIST* list = nullptr;
    WlanEnumInterfaces(client, nullptr, &list);
    for (DWORD i = 0; list && i < list->dwNumberOfItems; i++) {
        const GUID* id = &list->InterfaceInfo[i].InterfaceGuid;
        WLAN_RADIO_STATE* radio = nullptr;
        if (WlanQueryInterface(client, id, wlan_intf_opcode_radio_state, nullptr,
                               &size, (void**)&radio, nullptr)) {
            continue;
        }
        for (DWORD p = 0; wanted >= 0 && p < radio->dwNumberOfPhys; p++) {
            WLAN_PHY_RADIO_STATE phy = radio->PhyRadioState[p];
            phy.dot11SoftwareRadioState =
                wanted ? dot11_radio_state_on : dot11_radio_state_off;
            if (!WlanSetInterface(client, id, wlan_intf_opcode_radio_state,
                                  sizeof(phy), &phy, nullptr)) {
                radio->PhyRadioState[p] = phy;
            }
        }
        if (radio->dwNumberOfPhys) {
            state = radio->PhyRadioState[0].dot11SoftwareRadioState ==
                        dot11_radio_state_on &&
                    radio->PhyRadioState[0].dot11HardwareRadioState ==
                        dot11_radio_state_on;
        }
        WlanFreeMemory(radio);
    }
    if (list) {
        WlanFreeMemory(list);
    }
    WlanCloseHandle(client, nullptr);
    return state;
}

int BluetoothState(int wanted = -1) {
    namespace radios = winrt::Windows::Devices::Radios;
    for (const auto& radio : radios::Radio::GetRadiosAsync().get()) {
        if (radio.Kind() == radios::RadioKind::Bluetooth) {
            if (wanted >= 0) {
                radio
                    .SetStateAsync(wanted ? radios::RadioState::On
                                          : radios::RadioState::Off)
                    .get();
            }
            return radio.State() == radios::RadioState::On;
        }
    }
    return -1;
}

// Night light has no official API. Windows keeps its state in this registry
// value. It is only read, to show on or off; the button opens the settings page.
using Bytes = std::vector<BYTE>;

int NightState(const Bytes& data) {
    bool known = data.size() > 40 && data[0] == 0x43 && data[1] == 0x42 &&
                 data[19] == 0x43 && data[20] == 0x42;
    return !known              ? -1
           : data[18] == 0x15  ? 1
           : data[18] == 0x13  ? 0
                               : -1;
}

int NightLight() {
    constexpr PCWSTR key =
        L"Software\\Microsoft\\Windows\\CurrentVersion\\CloudStore\\Store\\"
        L"DefaultAccount\\Current\\default$windows.data.bluelightreduction."
        L"bluelightreductionstate\\windows.data.bluelightreduction."
        L"bluelightreductionstate";
    Bytes data(1024);
    DWORD size = (DWORD)data.size();
    if (RegGetValueW(HKEY_CURRENT_USER, key, L"Data", RRF_RT_REG_BINARY, nullptr,
                     data.data(), &size)) {
        return -1;
    }
    data.resize(size);
    return NightState(data);
}

Controls ReadControls() {
    Controls c;
    if (auto volume = SpeakerVolume()) {
        BOOL muted = FALSE;
        volume->GetMasterVolumeLevelScalar(&c.volume);
        volume->GetMute(&muted);
        c.muted = muted;
        ComPtr<IPropertyStore> store;
        PROPVARIANT name;
        PropVariantInit(&name);
        auto device = Speaker();
        if (device && SUCCEEDED(device->OpenPropertyStore(STGM_READ, &store)) &&
            SUCCEEDED(store->GetValue(PKEY_Device_FriendlyName, &name)) &&
            name.vt == VT_LPWSTR) {
            c.speaker = name.pwszVal;
        }
        PropVariantClear(&name);
    }
    try {
        Var level = Invoke(BrightnessObject(L"WmiMonitorBrightness").Get(),
                           L"CurrentBrightness", DISPATCH_PROPERTYGET);
        if (SUCCEEDED(VariantChangeType(&level, &level, 0, VT_I4))) {
            c.brightness = level.lVal;
        }
    } catch (const winrt::hresult_error&) {
    }
    c.wifi = WifiState();
    c.night = NightLight();
    try {
        c.bluetooth = BluetoothState();
        auto profile = winrt::Windows::Networking::Connectivity::
            NetworkInformation::GetInternetConnectionProfile();
        if (profile && profile.IsWlanConnectionProfile()) {
            c.network = profile.ProfileName();
        }
    } catch (const winrt::hresult_error&) {
    }
    return c;
}

////////////////////////////////////////////////////////////////////////////////
// Apps and notifications

// The shell's app name; an AUMID or a file path can be given.
std::wstring ShellName(const std::wstring& path) {
    ComPtr<IShellItem> item;
    PWSTR name = nullptr;
    std::wstring result;
    if (SUCCEEDED(SHCreateItemFromParsingName(path.c_str(), nullptr,
                                              IID_PPV_ARGS(&item))) &&
        SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &name))) {
        result = name;
        CoTaskMemFree(name);
    }
    return result;
}

struct App {
    std::wstring path, name;
    bool operator==(const App& other) const { return path == other.path; }
};

constexpr WCHAR kAppsFolder[] = L"shell:AppsFolder\\";

std::vector<App> InstalledApps() {
    std::vector<App> apps;
    ComPtr<IShellItem> folder;
    ComPtr<IEnumShellItems> items;
    if (FAILED(SHGetKnownFolderItem(FOLDERID_AppsFolder, KF_FLAG_DEFAULT,
                                    nullptr, IID_PPV_ARGS(&folder))) ||
        FAILED(folder->BindToHandler(nullptr, BHID_EnumItems,
                                     IID_PPV_ARGS(&items)))) {
        return apps;
    }
    ComPtr<IShellItem> item;
    while (items->Next(1, item.ReleaseAndGetAddressOf(), nullptr) == S_OK) {
        PWSTR name = nullptr, id = nullptr;
        item->GetDisplayName(SIGDN_NORMALDISPLAY, &name);
        item->GetDisplayName(SIGDN_PARENTRELATIVEPARSING, &id);
        // Web addresses and documents are not apps.
        if (name && id && !wcsstr(id, L"://")) {
            apps.push_back({kAppsFolder + std::wstring(id), name});
        }
        CoTaskMemFree(name);
        CoTaskMemFree(id);
    }
    std::sort(apps.begin(), apps.end(), [](const App& a, const App& b) {
        return CompareStringEx(L"tr-TR", NORM_IGNORECASE, a.name.c_str(), -1,
                               b.name.c_str(), -1, nullptr, nullptr,
                               0) == CSTR_LESS_THAN;
    });
    return apps;
}

struct Note {
    uint32_t id;
    std::wstring app, path, title, body;
    Minutes when;
};

namespace toasts = winrt::Windows::UI::Notifications;

// UserNotification.AppInfo does not work in a 32-bit process (E_NOTIMPL). The
// notification's owner is read from the Windows notification database, read-
// only.
std::map<uint32_t, std::wstring> NoteOwners() {
    std::map<uint32_t, std::wstring> owners;
    static HMODULE dll =
        LoadLibraryExW(L"winsqlite3.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!dll) {
        return owners;
    }
    auto open = (int(WINAPI*)(const char*, void**, int, const char*))
        GetProcAddress(dll, "sqlite3_open_v2");
    auto prepare = (int(WINAPI*)(void*, const char*, int, void**, const char**))
        GetProcAddress(dll, "sqlite3_prepare_v2");
    auto step = (int(WINAPI*)(void*))GetProcAddress(dll, "sqlite3_step");
    auto number = (int(WINAPI*)(void*, int))GetProcAddress(dll, "sqlite3_column_int");
    auto text = (const char*(WINAPI*)(void*, int))
        GetProcAddress(dll, "sqlite3_column_text");
    auto finish = (int(WINAPI*)(void*))GetProcAddress(dll, "sqlite3_finalize");
    auto close = (int(WINAPI*)(void*))GetProcAddress(dll, "sqlite3_close");
    if (!open || !prepare || !step || !number || !text || !finish || !close) {
        return owners;
    }
    WCHAR path[MAX_PATH];
    ExpandEnvironmentStringsW(
        L"%LOCALAPPDATA%\\Microsoft\\Windows\\Notifications\\wpndatabase.db", path,
        MAX_PATH);
    void *db = nullptr, *query = nullptr;
    constexpr int readOnly = 1, row = 100;
    if (!open(winrt::to_string(path).c_str(), &db, readOnly, nullptr) &&
        !prepare(db,
                 "SELECT n.Id, h.PrimaryId FROM Notification n JOIN "
                 "NotificationHandler h ON n.HandlerId = h.RecordId",
                 -1, &query, nullptr)) {
        while (step(query) == row) {
            if (const char* id = text(query, 1)) {
                owners[(uint32_t)number(query, 0)] = winrt::to_hstring(id);
            }
        }
        finish(query);
    }
    if (db) {
        close(db);
    }
    return owners;
}

std::vector<Note> ReadNotes() {
    std::vector<Note> notes;
    auto listener = toasts::Management::UserNotificationListener::Current();
    auto list =
        listener.GetNotificationsAsync(toasts::NotificationKinds::Toast).get();
    static std::map<std::wstring, std::wstring> names;
    auto owners = NoteOwners();
    for (const auto& toast : list) {
        try {
            Note note{toast.Id()};
            std::wstring id = owners[note.id];
            if (id.empty()) {
                id = T(L"Diğer", L"Other");
            }
            note.path = kAppsFolder + id;
            if (!names.contains(id)) {
                names[id] = ShellName(note.path);
                if (names[id].empty()) {
                    PCWSTR file = PathFindFileNameW(id.c_str());
                    names[id] = StrStrIW(file, L".exe")
                                    ? std::wstring(file, (PCWSTR)StrStrIW(file, L".exe"))
                                    : id.substr(id.rfind(L'.') + 1);
                }
            }
            note.app = names[id];
            FILETIME utc = winrt::clock::to_file_time(toast.CreationTime());
            SYSTEMTIME a, b;
            FileTimeToSystemTime(&utc, &a);
            SystemTimeToTzSpecificLocalTime(nullptr, &a, &b);
            note.when = ToMinutes(b);
            auto binding =
                toast.Notification().Visual().GetBinding(L"ToastGeneric");
            if (binding) {
                for (const auto& text : binding.GetTextElements()) {
                    std::wstring line(text.Text());
                    std::replace(line.begin(), line.end(), L'\n', L' ');
                    if (note.title.empty()) {
                        note.title = line;
                    } else {
                        note.body += (note.body.empty() ? L"" : L" ") + line;
                    }
                }
            }
            if (!note.title.empty()) {
                notes.push_back(std::move(note));
            }
        } catch (const winrt::hresult_error&) {
        }
    }
    std::stable_sort(notes.begin(), notes.end(), [](const Note& a, const Note& b) {
        return a.when > b.when;
    });
    return notes;
}

////////////////////////////////////////////////////////////////////////////////
// Clipboard history (Win+V)

namespace clips = winrt::Windows::ApplicationModel::DataTransfer;

struct Clip {
    winrt::hstring id;
    clips::ClipboardHistoryItem item{nullptr};
    std::wstring text;
    std::shared_ptr<Gdiplus::Bitmap> image;
    Minutes when = 0;
};

std::shared_ptr<Gdiplus::Bitmap> SmallImage(const std::string& bytes, int size) {
    ComPtr<IStream> stream;
    stream.Attach(
        SHCreateMemStream((const BYTE*)bytes.data(), (UINT)bytes.size()));
    Gdiplus::Bitmap original(stream.Get());
    float w = (float)original.GetWidth(), h = (float)original.GetHeight();
    if (original.GetLastStatus() != Gdiplus::Ok || w < 1 || h < 1) {
        return nullptr;
    }
    float scale = min(1.0f, size / max(w, h));
    auto result = std::make_shared<Gdiplus::Bitmap>(
        max(1, (int)(w * scale)), max(1, (int)(h * scale)),
        PixelFormat32bppPARGB);
    Gdiplus::Graphics g(result.get());
    g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
    g.DrawImage(&original, 0, 0, (int)result->GetWidth(), (int)result->GetHeight());
    return result;
}

// Items already read are taken from "known"; only new ones are opened.
std::vector<Clip> ReadClips(const std::vector<Clip>& known, int imageSize) {
    std::vector<Clip> result;
    auto history = clips::Clipboard::GetHistoryItemsAsync().get();
    if (history.Status() != clips::ClipboardHistoryItemsResultStatus::Success) {
        throw winrt::hresult_error(E_ACCESSDENIED);
    }
    for (const auto& item : history.Items()) {
        auto old = std::find_if(known.begin(), known.end(),
                                [&](const Clip& c) { return c.id == item.Id(); });
        if (old != known.end()) {
            result.push_back(*old);
            continue;
        }
        try {
            Clip clip{item.Id(), item};
            FILETIME utc = winrt::clock::to_file_time(item.Timestamp());
            SYSTEMTIME a, b;
            FileTimeToSystemTime(&utc, &a);
            SystemTimeToTzSpecificLocalTime(nullptr, &a, &b);
            clip.when = ToMinutes(b);
            auto content = item.Content();
            if (content.Contains(clips::StandardDataFormats::Text())) {
                clip.text = content.GetTextAsync().get();
                clip.text.resize(min<size_t>(clip.text.size(), 400));
                for (WCHAR& c : clip.text) {
                    c = c < 32 ? L' ' : c;
                }
                clip.text.erase(0, clip.text.find_first_not_of(L' '));
            } else if (content.Contains(clips::StandardDataFormats::Bitmap())) {
                auto stream = content.GetBitmapAsync().get().OpenReadAsync().get();
                uint32_t size = (uint32_t)min<uint64_t>(stream.Size(), 64 << 20);
                winrt::Windows::Storage::Streams::DataReader reader(
                    stream.GetInputStreamAt(0));
                size = reader.LoadAsync(size).get();
                std::string bytes(size, 0);
                reader.ReadBytes({(uint8_t*)bytes.data(), size});
                clip.image = SmallImage(bytes, imageSize);
            }
            if (clip.image || !clip.text.empty()) {
                result.push_back(std::move(clip));
            }
        } catch (const winrt::hresult_error&) {
        }
    }
    return result;
}

////////////////////////////////////////////////////////////////////////////////
// Screen time: day -> program -> seconds

using Usage = std::map<Minutes, std::map<std::wstring, int>>;

std::wstring UsageToText(const Usage& usage) {
    std::wstring all;
    for (const auto& [day, apps] : usage) {
        for (const auto& [path, seconds] : apps) {
            all += std::to_wstring(day) + L"|" + std::to_wstring(seconds) + L"|" +
                   path + kRecordEnd;
        }
    }
    return all;
}

Usage UsageFromLines(const std::vector<std::wstring>& lines, Minutes today) {
    Usage usage;
    for (const auto& line : lines) {
        auto parts = Split(line, L'|');
        if (parts.size() == 3) {
            Minutes day = _wtoi64(parts[0].c_str());
            if (day > today - 7 && day <= today) {
                usage[day][parts[2]] = _wtoi(parts[1].c_str());
            }
        }
    }
    return usage;
}

// The program of the front window. Store apps use a shared frame window; the
// real program is in another process's window inside it.
std::wstring ProgramOf(HWND hwnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    auto pathOf = [](DWORD id) {
        std::wstring path(1024, L'\0');
        DWORD size = (DWORD)path.size();
        HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, id);
        if (!process || !QueryFullProcessImageNameW(process, 0, path.data(), &size)) {
            size = 0;
        }
        if (process) {
            CloseHandle(process);
        }
        path.resize(size);
        return path;
    };
    std::wstring path = pathOf(pid);
    if (!_wcsicmp(PathFindFileNameW(path.c_str()), L"ApplicationFrameHost.exe")) {
        struct Search {
            DWORD frame, app;
        } search{pid, 0};
        EnumChildWindows(
            hwnd,
            [](HWND child, LPARAM param) __attribute__((stdcall)) -> BOOL {
                auto* s = (Search*)param;
                DWORD id = 0;
                GetWindowThreadProcessId(child, &id);
                if (id && id != s->frame) {
                    s->app = id;
                    return FALSE;
                }
                return TRUE;
            },
            (LPARAM)&search);
        path = search.app ? pathOf(search.app) : std::wstring();
    }
    PCWSTR file = PathFindFileNameW(path.c_str());
    return !_wcsicmp(file, L"LockApp.exe") || !_wcsicmp(file, L"LogonUI.exe")
               ? std::wstring()
               : path;
}

std::wstring ProgramName(const std::wstring& path) {
    static std::map<std::wstring, std::wstring> cache;
    auto& name = cache[path];
    if (name.empty()) {
        DWORD ignored, size = GetFileVersionInfoSizeW(path.c_str(), &ignored);
        std::vector<BYTE> data(size);
        struct {
            WORD language, page;
        }* translation = nullptr;
        UINT length = 0;
        if (size && GetFileVersionInfoW(path.c_str(), 0, size, data.data()) &&
            VerQueryValueW(data.data(), L"\\VarFileInfo\\Translation",
                           (void**)&translation, &length) &&
            length >= 4) {
            WCHAR key[80];
            swprintf_s(key, L"\\StringFileInfo\\%04x%04x\\FileDescription",
                       translation->language, translation->page);
            PWSTR text = nullptr;
            if (VerQueryValueW(data.data(), key, (void**)&text, &length) && text) {
                name = text;
            }
        }
        if (name.find_first_not_of(L' ') == std::wstring::npos) {
            name = PathFindFileNameW(path.c_str());
            name = name.substr(0, name.rfind(L'.'));
        }
    }
    return name;
}

std::wstring DurationText(int seconds) {
    int minutes = seconds / 60;
    if (seconds && !minutes) {
        return T(L"1 dk'dan az", L"under 1 min");
    }
    return (minutes >= 60 ? std::to_wstring(minutes / 60) + T(L" sa ", L" h ") : L"") +
           std::to_wstring(minutes % 60) + T(L" dk", L" min");
}
////////////////////////////////////////////////////////////////////////////////
// Island: state

constexpr WCHAR kClassName[] = L"DosyaRafi_" WH_MOD_ID;
constexpr UINT WM_APP_THUMB = WM_APP + 1;
constexpr UINT WM_APP_JOB_DONE = WM_APP + 2;
constexpr UINT WM_APP_SETTINGS = WM_APP + 3;
constexpr UINT WM_APP_QUIT = WM_APP + 4;
constexpr UINT WM_APP_SAMPLE = WM_APP + 5;
constexpr UINT WM_APP_CALL = WM_APP + 6;
constexpr UINT_PTR kTickTimer = 1, kHoverTimer = 2, kPulseTimer = 3;
constexpr int kHotkeyId = 1;
constexpr size_t kMaxItems = 100;

// Sizes are for 96 DPI.
constexpr float kOpenW = 760, kMaxH = 400, kAlertW = 420;
constexpr float kEar = 10, kClosedH = 34;
constexpr float kPad = 18, kTileW = 92, kTileH = 108, kTileY = 52;
constexpr float kThumb = 60;

using Gdiplus::RectF;
using BitmapPtr = std::shared_ptr<Gdiplus::Bitmap>;

enum class Tab { Files, Apps, Calendar, Usage, Controls, Notes, Clips, Music, System };

// Commands after the Job values that do not convert files.
enum Command {
    kCmdOpen = 100,
    kCmdShow,
    kCmdCopy,
    kCmdCopyPath,
    kCmdRemove,
    kCmdPaste,
    kCmdClear,
    kCmdPrevious,
    kCmdPlayPause,
    kCmdNext,
    kCmdTab = 200,      // + tab
    kCmdChip = 500,     // + button command
    kCmdTile = 1000,    // + file index
    kCmdTileX = 2000,   // + file index
    kCmdDay = 3000,     // + calendar cell
    kCmdReminderX = 3100,
    kCmdField = 4200,   // + text field
    kCmdToggle = 4400,
    kCmdMonthBack = 4500,
    kCmdMonthNext,
    kCmdUsageDay,
    kCmdUsageWeek,
    kCmdVolume,
    kCmdBrightness,
    kCmdMute,
    kCmdAlertOk,
    kCmdAlertLater,
    kCmdAppsAdd,
    kCmdAppsDone,
    kCmdNotesClear,
    kCmdClipsClear,
    kCmdApp = 10000,
    kCmdNote = 20000,
    kCmdNoteX = 30000,
    kCmdClip = 40000,
    kCmdClipX = 50000,
};

struct Item {
    std::wstring path;
    BitmapPtr thumb;
    bool selected = false;
};

struct ThumbResult {
    std::wstring path;
    BitmapPtr bitmap;
};

// A button on the Files page. Its place is fixed; it is dimmed when it does not
// fit the selection.
struct Chip {
    std::wstring icon, text, hint;
    int command;
    RectF rect;
    bool enabled;
};

struct Hit {
    RectF rect;
    int command;
};

struct Sample {
    int cpu = 0, ram = 0, cpuTemp = 0, gpu = -1, gpuTemp = 0;
    double ramUsed = 0, ramTotal = 0;
    struct Drive {
        WCHAR letter;
        double part, freeGb;
    };
    std::vector<Drive> drives;
    bool hasMedia = false, playing = false;
    std::wstring title, artist;
    double position = 0, duration = 0;
    ULONGLONG positionAt = 0;
    std::string art;
    unsigned artId = 0;
};

struct Spring {
    double value = 0, velocity = 0, target = 0;
    bool Step(double dt, double response, double damping) {
        double omega = 2 * 3.14159265 / response;
        velocity += (omega * omega * (target - value) -
                     2 * damping * omega * velocity) *
                    dt;
        value += velocity * dt;
        if (fabs(target - value) < 0.2 && fabs(velocity) < 4) {
            value = target;
            velocity = 0;
            return false;
        }
        return true;
    }
};

HWND g_hwnd;
HANDLE g_uiThread;
HANDLE g_readyEvent;
float g_scale = 1;
std::vector<Item> g_items;
std::vector<Chip> g_chips;
std::vector<Hit> g_hits;
constexpr float g_filesHeight = 250;
constexpr float kShelfW = 384, kShelfView = kShelfW - 20;
Tab g_tab = Tab::Files;
// The tabs from the settings, in display order. Empty means all.
std::vector<Tab> g_tabs;

std::vector<Tab> ShownTabs() {
    if (!g_tabs.empty()) {
        return g_tabs;
    }
    std::vector<Tab> all;
    for (int i = 0; i < 9; i++) {
        all.push_back((Tab)i);
    }
    return all;
}
bool g_open;
// With a fullscreen or maximized window the island shrinks and shows only the
// clock.
bool g_mini;
constexpr float kMiniW = 62, kMiniH = 22;
bool g_dropHover, g_draggingOut, g_menuOpen;
int g_dropZone = -1;
int g_jobsPending;
ULONGLONG g_jobStart;
std::atomic<DWORD> g_jobThreadId;
float g_scroll, g_listScroll, g_listMax;
long long g_firstCell;
int g_hover = 0, g_press = 0;
bool g_ignoreUp, g_mouseTracked, g_dirty = true;
POINT g_pressPoint;
ULONGLONG g_keepOpenUntil, g_flashUntil;
std::wstring g_status, g_flash;
int g_minute = -1;
size_t g_notesCount, g_clipsCount;
double g_pulse;
Spring g_w, g_h;
double g_fade;  // 0: closed view, 1: open view
LARGE_INTEGER g_lastFrame;

std::mutex g_sampleMutex;
Sample g_shared;
Sample g_now;
BitmapPtr g_art;
unsigned g_artId;
std::atomic<bool> g_systemVisible;
std::atomic<int> g_mediaCommand;

void Redraw() {
    g_dirty = true;
}

////////////////////////////////////////////////////////////////////////////////
// Background threads

class Worker {
   public:
    void Start(DWORD apartment) {
        thread = std::thread([this, apartment] {
            HRESULT hr = CoInitializeEx(nullptr, apartment);
            CoEnableCallCancellation(nullptr);
            threadId = GetCurrentThreadId();
            std::unique_lock lock(mutex);
            while (true) {
                wake.wait(lock, [this] { return stop || !jobs.empty(); });
                if (stop) {
                    break;
                }
                auto job = std::move(jobs.front());
                jobs.pop_front();
                lock.unlock();
                job();
                job = nullptr;
                lock.lock();
            }
            lock.unlock();
            if (SUCCEEDED(hr)) {
                CoUninitialize();
            }
        });
    }
    void Queue(std::function<void()> job) {
        {
            std::lock_guard lock(mutex);
            jobs.push_back(std::move(job));
        }
        wake.notify_one();
    }
    void Stop() {
        {
            std::lock_guard lock(mutex);
            stop = true;
        }
        wake.notify_one();
        if (thread.joinable()) {
            thread.join();
        }
    }
    std::atomic<DWORD> threadId = 0;

   private:
    std::thread thread;
    std::mutex mutex;
    std::condition_variable wake;
    std::deque<std::function<void()>> jobs;
    bool stop = false;
};

// Thumbnails run separately so they do not wait for long conversions.
Worker g_thumbWorker, g_jobWorker;

// NVIDIA GPU. Reading can wake a sleeping GPU, so it is queried only while the
// System tab is open.
class NvidiaGpu {
   public:
    void Read(int& temperature) {
        temperature = 0;
        if (!Load()) {
            return;
        }
        struct {
            DWORD version, count;
            struct {
                int controller, low, high, current, target;
            } sensors[3];
        } thermal{};
        thermal.version = sizeof(thermal) | 2 << 16;
        if (getThermal && getThermal(gpu, 15, &thermal) == 0 && thermal.count) {
            temperature = thermal.sensors[0].current;
        }
    }

   private:
    bool tried = false;
    void* gpu = nullptr;
    int(__cdecl* getThermal)(void*, DWORD, void*) = nullptr;

    bool Load() {
        if (tried) {
            return gpu;
        }
        tried = true;
        HMODULE dll =
            LoadLibraryExW(sizeof(void*) == 8 ? L"nvapi64.dll" : L"nvapi.dll",
                           nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        auto query = dll ? (void*(__cdecl*)(DWORD))GetProcAddress(
                               dll, "nvapi_QueryInterface")
                         : nullptr;
        if (!query) {
            return false;
        }
        auto initialize = (int(__cdecl*)())query(0x0150E828);
        auto enumerate = (int(__cdecl*)(void**, DWORD*))query(0xE5AC921F);
        void* gpus[64]{};
        DWORD count = 0;
        if (initialize && enumerate && initialize() == 0 &&
            enumerate(gpus, &count) == 0 && count) {
            gpu = gpus[0];
        }
        getThermal = (decltype(getThermal))query(0xE3640A56);
        return gpu;
    }
};

namespace wmc = winrt::Windows::Media::Control;

// Waits with a timeout so an unresponsive program cannot freeze the island.
template <typename Operation>
auto WaitFor(Operation operation) {
    if (operation.wait_for(std::chrono::seconds(2)) !=
        winrt::Windows::Foundation::AsyncStatus::Completed) {
        operation.Cancel();
        throw winrt::hresult_error(E_ABORT);
    }
    return operation.GetResults();
}

class Sampler {
   public:
    void Start() { thread = std::thread([this] { Run(); }); }
    void Wake() {
        {
            std::lock_guard lock(mutex);
            poked = true;
        }
        wake.notify_one();
    }
    void Stop() {
        stop = true;
        Wake();
        if (thread.joinable()) {
            thread.join();
        }
    }

   private:
    std::thread thread;
    std::mutex mutex;
    std::condition_variable wake;
    bool poked = false;
    std::atomic<bool> stop = false;
    ULONGLONG lastIdle = 0, lastTotal = 0;
    NvidiaGpu gpu;
    wmc::GlobalSystemMediaTransportControlsSessionManager media{nullptr};
    std::wstring artKey;
    int artTries = 0;
    unsigned round = 0;

    void Run() {
        HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        PDH_HQUERY query = nullptr;
        PDH_HCOUNTER counter = nullptr;
        PdhOpenQueryW(nullptr, 0, &query);
        if (query) {
            PdhAddEnglishCounterW(
                query,
                L"\\Thermal Zone Information(*)\\High Precision Temperature", 0,
                &counter);
        }
        // Separate query: it has hundreds of instances and is read every two
        // seconds.
        PDH_HQUERY gpuQuery = nullptr;
        PDH_HCOUNTER gpuCounter = nullptr;
        PdhOpenQueryW(nullptr, 0, &gpuQuery);
        if (gpuQuery) {
            PdhAddEnglishCounterW(
                gpuQuery, L"\\GPU Engine(*engtype_3D)\\Utilization Percentage", 0,
                &gpuCounter);
        }
        Sample sample;
        while (!stop) {
            ReadSystem(sample, query, counter);
            if (round++ % 2 == 0) {
                ReadGpu(sample, gpuQuery, gpuCounter);
            }
            try {
                ReadMedia(sample);
            } catch (const winrt::hresult_error&) {
                sample.hasMedia = sample.playing = false;
                media = nullptr;
            }
            {
                std::lock_guard lock(g_sampleMutex);
                g_shared = sample;
            }
            PostMessageW(g_hwnd, WM_APP_SAMPLE, 0, 0);
            std::unique_lock lock(mutex);
            wake.wait_for(lock, std::chrono::milliseconds(1000),
                          [this] { return poked; });
            poked = false;
        }
        media = nullptr;
        for (PDH_HQUERY each : {query, gpuQuery}) {
            if (each) {
                PdhCloseQuery(each);
            }
        }
        if (SUCCEEDED(hr)) {
            CoUninitialize();
        }
    }

    // Instance name: pid_1_luid_0x0_0x1_phys_0_eng_0_engtype_3D. All programs
    // of the same GPU are summed and the busiest GPU is shown.
    void ReadGpu(Sample& s, PDH_HQUERY query, PDH_HCOUNTER counter) {
        DWORD size = 0, count = 0;
        if (!counter || PdhCollectQueryData(query) != ERROR_SUCCESS ||
            PdhGetFormattedCounterArrayW(counter, PDH_FMT_DOUBLE, &size, &count,
                                         nullptr) != (PDH_STATUS)PDH_MORE_DATA) {
            return;
        }
        std::vector<BYTE> buffer(size);
        auto* values = (PDH_FMT_COUNTERVALUE_ITEM_W*)buffer.data();
        if (PdhGetFormattedCounterArrayW(counter, PDH_FMT_DOUBLE, &size, &count,
                                         values) != ERROR_SUCCESS) {
            return;
        }
        std::map<std::wstring, double> engines;
        double most = 0;
        for (DWORD i = 0; i < count; i++) {
            PCWSTR luid = wcsstr(values[i].szName, L"luid");
            if (luid && !values[i].FmtValue.CStatus) {
                most = max(most, engines[luid] += values[i].FmtValue.doubleValue);
            }
        }
        s.gpu = (int)min(100.0, most + 0.5);
    }

    void ReadSystem(Sample& s, PDH_HQUERY query, PDH_HCOUNTER counter) {
        FILETIME idleTime, kernelTime, userTime;
        if (GetSystemTimes(&idleTime, &kernelTime, &userTime)) {
            auto value = [](FILETIME t) {
                return (ULONGLONG)t.dwHighDateTime << 32 | t.dwLowDateTime;
            };
            ULONGLONG idle = value(idleTime);
            ULONGLONG total = value(kernelTime) + value(userTime);
            if (lastTotal && total > lastTotal) {
                s.cpu = (int)std::clamp<double>(
                    100.0 - 100.0 * (idle - lastIdle) / (total - lastTotal) + 0.5,
                    0, 100);
            }
            lastIdle = idle;
            lastTotal = total;
        }
        MEMORYSTATUSEX memory{.dwLength = sizeof(memory)};
        if (GlobalMemoryStatusEx(&memory)) {
            s.ram = (int)memory.dwMemoryLoad;
            s.ramTotal = memory.ullTotalPhys / 1073741824.0;
            s.ramUsed = s.ramTotal - memory.ullAvailPhys / 1073741824.0;
        }
        s.cpuTemp = 0;
        DWORD size = 0, count = 0;
        if (counter && PdhCollectQueryData(query) == ERROR_SUCCESS &&
            PdhGetFormattedCounterArrayW(counter, PDH_FMT_LONG, &size, &count,
                                         nullptr) == (PDH_STATUS)PDH_MORE_DATA) {
            std::vector<BYTE> buffer(size);
            auto* values = (PDH_FMT_COUNTERVALUE_ITEM_W*)buffer.data();
            if (PdhGetFormattedCounterArrayW(counter, PDH_FMT_LONG, &size,
                                             &count,
                                             values) == ERROR_SUCCESS) {
                for (DWORD i = 0; i < count; i++) {
                    int celsius =
                        (int)(values[i].FmtValue.longValue / 10.0 - 272.65);
                    if (celsius > 0 && celsius < 130) {
                        s.cpuTemp = max(s.cpuTemp, celsius);
                    }
                }
            }
        }
        if (g_systemVisible) {
            gpu.Read(s.gpuTemp);
            s.drives.clear();
            DWORD mask = GetLogicalDrives();
            for (WCHAR letter = L'A'; letter <= L'Z'; letter++) {
                WCHAR root[] = {letter, L':', L'\\', 0};
                ULARGE_INTEGER available, total;
                if ((mask >> (letter - L'A') & 1) &&
                    GetDriveTypeW(root) == DRIVE_FIXED &&
                    GetDiskFreeSpaceExW(root, &available, &total, nullptr) &&
                    total.QuadPart) {
                    s.drives.push_back(
                        {letter,
                         1 - (double)available.QuadPart / total.QuadPart,
                         available.QuadPart / 1073741824.0});
                }
            }
        }
    }

    void ReadMedia(Sample& s) {
        if (!media) {
            media = WaitFor(
                wmc::GlobalSystemMediaTransportControlsSessionManager::
                    RequestAsync());
        }
        auto session = media.GetCurrentSession();
        int command = g_mediaCommand.exchange(0);
        if (!session) {
            s.hasMedia = s.playing = false;
            return;
        }
        if (command) {
            auto operation = command == kCmdPrevious
                                 ? session.TrySkipPreviousAsync()
                             : command == kCmdNext
                                 ? session.TrySkipNextAsync()
                                 : session.TryTogglePlayPauseAsync();
            WaitFor(operation);
            Sleep(150);
        }
        auto properties = WaitFor(session.TryGetMediaPropertiesAsync());
        s.title = properties.Title();
        s.artist = properties.Artist();
        s.hasMedia = !s.title.empty();
        s.playing =
            session.GetPlaybackInfo().PlaybackStatus() ==
            wmc::GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
        auto timeline = session.GetTimelineProperties();
        auto seconds = [](winrt::Windows::Foundation::TimeSpan span) {
            return std::chrono::duration<double>(span).count();
        };
        s.duration = seconds(timeline.EndTime());
        s.position = seconds(timeline.Position());
        double age =
            seconds(winrt::clock::now() - timeline.LastUpdatedTime());
        if (s.playing && age > 0 && age < 36000) {
            s.position += age;
        }
        s.positionAt = GetTickCount64();

        // The cover art sometimes arrives a little after the track.
        std::wstring key = s.title + L"\n" + s.artist;
        if (key != artKey) {
            artKey = key;
            artTries = 0;
            s.art.clear();
            s.artId++;
        }
        if (s.art.empty() && artTries++ < 5 && properties.Thumbnail()) {
            auto stream = WaitFor(properties.Thumbnail().OpenReadAsync());
            uint32_t size = (uint32_t)min<uint64_t>(stream.Size(), 8 << 20);
            winrt::Windows::Storage::Streams::DataReader reader(
                stream.GetInputStreamAt(0));
            size = WaitFor(reader.LoadAsync(size));
            s.art.resize(size);
            reader.ReadBytes({(uint8_t*)s.art.data(), size});
            s.artId++;
        }
    }
};

Sampler g_sampler;

////////////////////////////////////////////////////////////////////////////////
// Shelf contents

void UpdateLayout();

void SaveShelf() {
    std::wstring all;
    for (const Item& item : g_items) {
        if (!all.empty()) {
            all += L'|';  // A character that cannot appear in file names
        }
        all += item.path;
    }
    SaveText(L"items", all);
}

void RequestThumb(const std::wstring& path) {
    HWND hwnd = g_hwnd;
    int size = (int)(kThumb * g_scale);
    g_thumbWorker.Queue([=] {
        ComPtr<IShellItemImageFactory> factory;
        HBITMAP handle = nullptr;
        if (FAILED(SHCreateItemFromParsingName(path.c_str(), nullptr,
                                               IID_PPV_ARGS(&factory))) ||
            FAILED(factory->GetImage({size, size}, SIIGBF_RESIZETOFIT,
                                     &handle))) {
            return;
        }
        BITMAP bm{};
        GetObject(handle, sizeof(bm), &bm);
        BITMAPINFO info{};
        info.bmiHeader = {sizeof(BITMAPINFOHEADER), bm.bmWidth, -bm.bmHeight, 1,
                          32, BI_RGB};
        std::vector<DWORD> pixels((size_t)bm.bmWidth * bm.bmHeight);
        HDC dc = GetDC(nullptr);
        GetDIBits(dc, handle, 0, bm.bmHeight, pixels.data(), &info,
                  DIB_RGB_COLORS);
        ReleaseDC(nullptr, dc);
        DeleteObject(handle);
        if (std::none_of(pixels.begin(), pixels.end(),
                         [](DWORD p) { return p >> 24; })) {
            for (DWORD& p : pixels) {
                p |= 0xFF000000;
            }
        }
        auto bitmap = std::make_shared<Gdiplus::Bitmap>(
            bm.bmWidth, bm.bmHeight, PixelFormat32bppPARGB);
        Gdiplus::BitmapData data;
        Gdiplus::Rect all(0, 0, bm.bmWidth, bm.bmHeight);
        if (bitmap->LockBits(&all, Gdiplus::ImageLockModeWrite,
                             PixelFormat32bppPARGB, &data) == Gdiplus::Ok) {
            for (int y = 0; y < bm.bmHeight; y++) {
                memcpy((BYTE*)data.Scan0 + (ptrdiff_t)y * data.Stride,
                       pixels.data() + (size_t)y * bm.bmWidth,
                       (size_t)bm.bmWidth * 4);
            }
            bitmap->UnlockBits(&data);
        }
        auto* result = new ThumbResult{path, bitmap};
        if (!PostMessageW(hwnd, WM_APP_THUMB, 0, (LPARAM)result)) {
            delete result;
        }
    });
}

float MaxScroll() {
    return max(0.0f, g_items.size() * kTileW - 6 - kShelfView);
}

bool AddItem(const std::wstring& path) {
    for (const Item& item : g_items) {
        if (!_wcsicmp(item.path.c_str(), path.c_str())) {
            return false;
        }
    }
    if (g_items.size() >= kMaxItems) {
        g_status = T(L"Raf dolu (en fazla 100 dosya)", L"Shelf is full (100 files max)");
        return false;
    }
    g_items.push_back({path});
    RequestThumb(path);
    return true;
}

// Sorts the shelf by the setting; "order added" keeps the order.
void SortItems() {
    if (g_settings.sortFiles == 0) {
        return;
    }
    auto name = [](const Item& item) {
        return std::wstring(PathFindFileNameW(item.path.c_str()));
    };
    auto stamp = [](const Item& item) {
        WIN32_FILE_ATTRIBUTE_DATA data;
        if (!GetFileAttributesExW(item.path.c_str(), GetFileExInfoStandard, &data)) {
            return 0ULL;
        }
        return (ULONGLONG)data.ftLastWriteTime.dwHighDateTime << 32 |
               data.ftLastWriteTime.dwLowDateTime;
    };
    std::stable_sort(g_items.begin(), g_items.end(), [&](const Item& a, const Item& b) {
        if (g_settings.sortFiles == 2) {
            return stamp(a) > stamp(b);
        }
        if (g_settings.sortFiles == 3) {
            int c = _wcsicmp(PathFindExtensionW(a.path.c_str()),
                             PathFindExtensionW(b.path.c_str()));
            if (c) {
                return c < 0;
            }
        }
        return StrCmpLogicalW(name(a).c_str(), name(b).c_str()) < 0;
    });
}

void ItemsChanged(bool scrollToEnd) {
    SortItems();
    g_scroll = scrollToEnd ? MaxScroll() : min(g_scroll, MaxScroll());
    g_hover = 0;
    SaveShelf();
    UpdateLayout();
}

std::vector<std::wstring> AddFromHdrop(HDROP drop, int* added) {
    std::vector<std::wstring> paths;
    UINT count = DragQueryFileW(drop, 0xFFFFFFFF, nullptr, 0);
    *added = 0;
    for (UINT i = 0; i < count; i++) {
        UINT length = DragQueryFileW(drop, i, nullptr, 0);
        std::wstring path(length + 1, L'\0');
        DragQueryFileW(drop, i, path.data(), length + 1);
        path.resize(length);
        if (!path.empty()) {
            *added += AddItem(path);
            paths.push_back(path);
        }
    }
    ItemsChanged(*added > 0);
    return paths;
}

void LoadShelf() {
    std::wstring all = LoadText(L"items");
    for (size_t start = 0; start < all.size();) {
        size_t end = min(all.find(L'|', start), all.size());
        std::wstring path = all.substr(start, end - start);
        // Network paths can stall opening, so only local ones are checked.
        if (!path.empty() &&
            (PathIsNetworkPathW(path.c_str()) ||
             GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES)) {
            AddItem(path);
        }
        start = end + 1;
    }
}

// The selected files; all of them if none is selected.
std::vector<std::wstring> Targets() {
    std::vector<std::wstring> selected, all;
    for (const Item& item : g_items) {
        all.push_back(item.path);
        if (item.selected) {
            selected.push_back(item.path);
        }
    }
    return selected.empty() ? all : selected;
}

void StartJob(Job job, std::vector<std::wstring> paths) {
    std::erase_if(paths, [job](const std::wstring& path) {
        return !JobAccepts(job, KindOf(path));
    });
    if (paths.empty() || (job == Job::PdfOne && paths.size() < 2)) {
        g_status = job == Job::PdfOne
                       ? T(L"Birleştirmek için en az iki dosya gerekli", L"Merging needs at least two files")
                       : T(L"Bu işlem için uygun dosya yok", L"No suitable files for this action");
        Redraw();
        return;
    }
    g_status = T(L"Hazırlanıyor…", L"Working…");
    if (!g_jobsPending++) {
        g_jobStart = GetTickCount64();
    }
    HWND hwnd = g_hwnd;
    g_jobWorker.Queue([=] {
        auto* result = new JobResult(RunJob(job, paths));
        if (!PostMessageW(hwnd, WM_APP_JOB_DONE, 0, (LPARAM)result)) {
            delete result;
        }
    });
    UpdateLayout();
}

void OnJobDone(JobResult* result) {
    g_jobsPending--;
    g_jobStart = GetTickCount64();
    if (!result->outputs.empty()) {
        for (Item& item : g_items) {
            item.selected = false;
        }
        for (const std::wstring& path : result->outputs) {
            AddItem(path);
            for (Item& item : g_items) {
                item.selected |= item.path == path;
            }
        }
    }
    size_t done = result->outputs.size();
    if (done == 1 && !result->failed) {
        g_status = T(L"Hazır: ", L"Done: ");
        g_status += PathFindFileNameW(result->outputs[0].c_str());
    } else if (done) {
        g_status = std::to_wstring(done) + T(L" dosya hazır", L" files ready");
    } else {
        g_status.clear();
    }
    if (result->failed || (result->skipped && !done)) {
        g_status += (g_status.empty() ? T(L"Olmadı: ", L"Failed: ") : T(L", bazıları olmadı: ", L", some failed: ")) +
                    result->reason;
    }
    g_flash = result->failed ? T(L"Olmadı", L"Failed") : done ? T(L"Hazır", L"Done") : T(L"Gerek yok", L"Not needed");
    g_flashUntil = GetTickCount64() + 3500;
    g_keepOpenUntil = max(g_keepOpenUntil, GetTickCount64() + 2000);
    delete result;
    ItemsChanged(true);
}

////////////////////////////////////////////////////////////////////////////////
// Clipboard

std::wstring SaveClipboardImage() {
    SYSTEMTIME t;
    GetLocalTime(&t);
    WCHAR name[64];
    swprintf_s(name, T(L"\\Pano %04d-%02d-%02d %02d.%02d.%02d",
                       L"\\Clipboard %04d-%02d-%02d %02d.%02d.%02d"), t.wYear, t.wMonth,
               t.wDay, t.wHour, t.wMinute, t.wSecond);
    TempFolder temp;
    std::wstring file = temp.NewFile(L".png");

    // Browsers and screenshot tools also put a PNG that keeps transparency.
    HANDLE png = GetClipboardData(RegisterClipboardFormatW(L"PNG"));
    if (void* data = png ? GlobalLock(png) : nullptr) {
        std::string bytes((const char*)data, GlobalSize(png));
        GlobalUnlock(png);
        WriteWholeFile(file, bytes);
        return Publish(file, OutputFolder() + name, L".png");
    }
    HBITMAP bitmap = (HBITMAP)GetClipboardData(CF_BITMAP);
    if (!bitmap) {
        return {};
    }
    auto factory = ImagingFactory();
    ComPtr<IWICBitmap> source;
    ComPtr<IWICFormatConverter> converter;
    Check(factory->CreateBitmapFromHBITMAP(bitmap, nullptr, WICBitmapIgnoreAlpha,
                                           &source));
    Check(factory->CreateFormatConverter(&converter));
    Check(converter->Initialize(source.Get(), GUID_WICPixelFormat24bppBGR,
                                WICBitmapDitherTypeNone, nullptr, 0,
                                WICBitmapPaletteTypeCustom));
    LoadedImage image;
    image.source = converter;
    SaveImage(factory.Get(), image, Job::Png, file);
    return Publish(file, OutputFolder() + name, L".png");
}

void PasteFromClipboard() {
    if (!OpenClipboard(g_hwnd)) {
        g_status = T(L"Pano şu an meşgul, tekrar dene", L"Clipboard is busy, try again");
        return;
    }
    if (HANDLE drop = GetClipboardData(CF_HDROP)) {
        int added;
        AddFromHdrop((HDROP)drop, &added);
        g_status = added ? std::to_wstring(added) + T(L" dosya eklendi", L" files added")
                         : T(L"Bu dosyalar zaten rafta", L"These files are already on the shelf");
    } else {
        std::wstring path;
        try {
            path = SaveClipboardImage();
        } catch (const UserError&) {
        } catch (const winrt::hresult_error&) {
        }
        if (path.empty()) {
            g_status = T(L"Panoda dosya veya resim yok", L"No files or image on the clipboard");
        } else {
            AddItem(path);
            ItemsChanged(true);
            g_status = T(L"Resim, Resimler\\Dosya Rafı'na kaydedildi", L"Image saved to Pictures\\File Shelf");
        }
    }
    CloseClipboard();
}

void CopyText(const std::wstring& text) {
    if (!OpenClipboard(g_hwnd)) {
        g_status = T(L"Pano şu an meşgul, tekrar dene", L"Clipboard is busy, try again");
        return;
    }
    EmptyClipboard();
    size_t size = (text.size() + 1) * sizeof(WCHAR);
    if (HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, size)) {
        memcpy(GlobalLock(memory), text.c_str(), size);
        GlobalUnlock(memory);
        if (!SetClipboardData(CF_UNICODETEXT, memory)) {
            GlobalFree(memory);
        }
    }
    CloseClipboard();
    g_status = T(L"Yol kopyalandı", L"Path copied");
}

////////////////////////////////////////////////////////////////////////////////
// Opening, closing and drawing

void RefreshTab();
void LeaveField();
extern bool g_picking;
extern std::vector<std::wstring> g_alerts;
void OnClick(int hit);

// Brought to the top when opening so it does not stay under other topmost
// windows (taskbar, game overlays).
void BringToFront() {
    SetWindowPos(g_hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
}

void SetOpen(bool open) {
    if (g_open == open) {
        return;
    }
    g_open = open;
    g_hover = 0;
    if (open) {
        BringToFront();
        g_keepOpenUntil = GetTickCount64() + g_settings.closeDelayMs;
    } else {
        if (!g_jobsPending) {
            g_status.clear();
        }
        LeaveField();
        g_picking = false;
        g_listScroll = 0;
    }
    KillTimer(g_hwnd, kHoverTimer);
    SetTimer(g_hwnd, kTickTimer, open ? 100 : 250, nullptr);
    UpdateLayout();
    if (open) {
        g_sampler.Wake();
        RefreshTab();
    }
}

void SetTab(Tab tab) {
    LeaveField();
    g_picking = false;
    g_tab = tab;
    g_hover = 0;
    g_listScroll = g_listMax = 0;
    UpdateLayout();
    g_sampler.Wake();
    RefreshTab();
}

struct Fonts {
    Gdiplus::FontFamily icons{L"Segoe Fluent Icons"};
    using Font = std::unique_ptr<Gdiplus::Font>;
    Font small_, smallBold_, normal_, bold_, title_, big_, huge_;
    Gdiplus::Font &small, &smallBold, &normal, &bold, &title, &big, &huge;
    Font mini_;
    Gdiplus::Font& mini;
    Gdiplus::Font tinyIcon{&icons, 10, Gdiplus::FontStyleRegular,
                           Gdiplus::UnitPixel};
    Gdiplus::Font smallIcon{&icons, 12, Gdiplus::FontStyleRegular,
                            Gdiplus::UnitPixel};
    Gdiplus::Font icon{&icons, 16, Gdiplus::FontStyleRegular,
                       Gdiplus::UnitPixel};
    Gdiplus::Font toolIcon{&icons, 19, Gdiplus::FontStyleRegular,
                           Gdiplus::UnitPixel};
    Gdiplus::Font bigIcon{&icons, 23, Gdiplus::FontStyleRegular,
                          Gdiplus::UnitPixel};
    // Windows 11's display font for crisp small text (the same as the taskbar
    // clock). Sizes are whole pixels so the glyphs land on the pixel grid.
    Font Make(bool strong, float size) {
        Gdiplus::FontFamily variable(strong ? L"Segoe UI Variable Text Semibold"
                                            : L"Segoe UI Variable Text");
        Gdiplus::FontFamily plain(L"Segoe UI"), heavy(L"Segoe UI Semibold");
        return std::make_unique<Gdiplus::Font>(
            variable.IsAvailable() ? &variable : strong ? &heavy : &plain, size,
            Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
    }
    Fonts()
        : small_(Make(false, 11)),
          smallBold_(Make(true, 11)),
          normal_(Make(false, 13)),
          bold_(Make(true, 13)),
          title_(Make(true, 17)),
          big_(Make(true, 25)),
          huge_(Make(true, 35)),
          small(*small_),
          smallBold(*smallBold_),
          normal(*normal_),
          bold(*bold_),
          title(*title_),
          big(*big_),
          huge(*huge_),
          mini_(Make(true, 10)),
          mini(*mini_) {}
};
std::unique_ptr<Fonts> g_fonts;

// One drawing surface as large as the biggest island, reused every frame.
struct Surface {
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    HGDIOBJ old = nullptr;
    void* bits = nullptr;
    int width = 0, height = 0;
    std::unique_ptr<Gdiplus::Bitmap> image;

    void Create() {
        Destroy();
        width = (int)ceil((kOpenW + 60) * g_scale);
        height = (int)ceil((kMaxH + 40) * g_scale);
        BITMAPINFO info{};
        info.bmiHeader = {sizeof(BITMAPINFOHEADER), width, -height, 1, 32,
                          BI_RGB};
        dc = CreateCompatibleDC(nullptr);
        bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
        old = SelectObject(dc, bitmap);
        image = std::make_unique<Gdiplus::Bitmap>(
            width, height, width * 4, PixelFormat32bppPARGB, (BYTE*)bits);
    }
    void Destroy() {
        image.reset();
        if (dc) {
            SelectObject(dc, old);
            DeleteObject(bitmap);
            DeleteDC(dc);
            dc = nullptr;
        }
    }
} g_surface;

float g_alpha = 1;

Gdiplus::Color Rgb(int rgb, float alpha = 1) {
    return Gdiplus::Color((BYTE)(255 * alpha * g_alpha), (BYTE)(rgb >> 16),
                          (BYTE)(rgb >> 8), (BYTE)rgb);
}

// "Glass" colors: surfaces are translucent white, the selected one solid
// white; color only in data.
constexpr int kWhite = 0xF7F4F2, kMuted = 0xCFC9C8, kSolid = 0xF4F1EF,
              kDark = 0x1D1B1F, kBlue = 0xAEBBD0, kGreen = 0xA9C9B1,
              kOrange = 0xE3C4A0, kRed = 0xE39A8E, kPurple = 0xC5BED6;

void AddRound(Gdiplus::GraphicsPath& path, RectF r, float radius) {
    float d = min(radius * 2, min(r.Width, r.Height));
    path.AddArc(r.X, r.Y, d, d, 180, 90);
    path.AddArc(r.GetRight() - d, r.Y, d, d, 270, 90);
    path.AddArc(r.GetRight() - d, r.GetBottom() - d, d, d, 0, 90);
    path.AddArc(r.X, r.GetBottom() - d, d, d, 90, 90);
    path.CloseFigure();
}

void FillRound(Gdiplus::Graphics& g, RectF r, float radius, Gdiplus::Color c) {
    if (r.Width <= 0 || r.Height <= 0) {
        return;
    }
    Gdiplus::GraphicsPath path;
    AddRound(path, r, radius);
    Gdiplus::SolidBrush brush(c);
    g.FillPath(&brush, &path);
}

// Glass panel: the top left and bottom right of the edge catch the light.
void Glass(Gdiplus::Graphics& g, RectF r, float radius, bool hover = false) {
    FillRound(g, r, radius, Rgb(kWhite, hover ? 0.19f : 0.1f));
    Gdiplus::GraphicsPath path;
    AddRound(path, RectF(r.X + 0.6f, r.Y + 0.6f, r.Width - 1.2f, r.Height - 1.2f),
             radius - 0.6f);
    Gdiplus::LinearGradientBrush light(
        Gdiplus::PointF(r.X - 1, r.Y - 1),
        Gdiplus::PointF(r.GetRight() + 1, r.GetBottom() + 1), Rgb(kWhite),
        Rgb(kWhite));
    Gdiplus::Color colors[] = {Rgb(kWhite, 0.5f), Rgb(kWhite, 0.16f),
                               Rgb(kWhite, 0.16f), Rgb(kWhite, 0.4f)};
    Gdiplus::REAL stops[] = {0, 0.35f, 0.7f, 1};
    light.SetInterpolationColors(colors, stops, 4);
    Gdiplus::Pen pen(&light, 1.1f);
    g.DrawPath(&pen, &path);
}

enum Align { kLeft, kCenter, kRight, kWrap, kParagraph };

void Text(Gdiplus::Graphics& g,
          const std::wstring& text,
          const Gdiplus::Font& font,
          RectF r,
          Gdiplus::Color color,
          Align align = kLeft) {
    Gdiplus::StringFormat format(Gdiplus::StringFormat::GenericTypographic());
    format.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
    INT flags = Gdiplus::StringFormatFlagsLineLimit;
    if (align < kWrap) {
        flags |= Gdiplus::StringFormatFlagsNoWrap;
        format.SetLineAlignment(Gdiplus::StringAlignmentCenter);
    }
    format.SetFormatFlags(flags);
    format.SetAlignment(align == kLeft || align == kParagraph ? Gdiplus::StringAlignmentNear
                        : align == kRight ? Gdiplus::StringAlignmentFar
                                          : Gdiplus::StringAlignmentCenter);
    Gdiplus::SolidBrush brush(color);
    g.DrawString(text.c_str(), (INT)text.size(), &font, r, &format, &brush);
}

float TextWidth(const std::wstring& text, const Gdiplus::Font& font) {
    Gdiplus::Graphics g(g_surface.image.get());
    RectF bounds;
    g.MeasureString(text.c_str(), (INT)text.size(), &font,
                    Gdiplus::PointF(0, 0),
                    Gdiplus::StringFormat::GenericTypographic(), &bounds);
    return bounds.Width;
}

void Image(Gdiplus::Graphics& g, Gdiplus::Bitmap* bitmap, RectF r, float radius) {
    Gdiplus::ColorMatrix matrix = {{{1, 0, 0, 0, 0},
                                    {0, 1, 0, 0, 0},
                                    {0, 0, 1, 0, 0},
                                    {0, 0, 0, g_alpha, 0},
                                    {0, 0, 0, 0, 1}}};
    Gdiplus::ImageAttributes attributes;
    attributes.SetColorMatrix(&matrix);
    attributes.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
    auto state = g.Save();
    if (radius > 0) {
        Gdiplus::GraphicsPath path;
        AddRound(path, r, radius);
        g.SetClip(&path, Gdiplus::CombineModeIntersect);
    }
    g.DrawImage(bitmap, r, 0, 0, (float)bitmap->GetWidth(),
                (float)bitmap->GetHeight(), Gdiplus::UnitPixel, &attributes);
    g.Restore(state);
}

std::wstring ClockText() {
    SYSTEMTIME t;
    GetLocalTime(&t);
    WCHAR text[16];
    if (g_settings.clock12) {
        swprintf_s(text, L"%d:%02d", (t.wHour + 11) % 12 + 1, t.wMinute);
    } else {
        swprintf_s(text, L"%02d:%02d", t.wHour, t.wMinute);
    }
    return text;
}

int HeatColor(int celsius) {
    return celsius >= 85 ? kRed : celsius >= 70 ? kOrange : kGreen;
}

int LoadColor(int percent) {
    return percent >= 90 ? kRed : percent >= 70 ? kOrange : kBlue;
}

bool Flashing() {
    return GetTickCount64() < g_flashUntil;
}

bool Pulsing() {
    return g_jobsPending || (!g_open && g_now.playing) ||
           (g_open && g_tab == Tab::Music && g_now.playing);
}

// Decides which buttons are shown and the island's size from the selection.
float ClosedWidth();

void UpdateLayout() {
    auto paths = Targets();
    int counts[6]{};
    for (const std::wstring& path : paths) {
        counts[(int)KindOf(path)]++;
    }
    int images = counts[(int)Kind::Image], pdfs = counts[(int)Kind::Pdf];
    int office = counts[(int)Kind::Word] + counts[(int)Kind::Excel] +
                 counts[(int)Kind::Slides];
    bool any = !paths.empty(), one = paths.size() == 1;
    g_chips.clear();

    // Right panel: four columns, two rows of PDF actions and the image formats
    // below.
    float x0 = kPad + kShelfW + 12 + 10, y0 = kTileY + 10;
    float w = (kOpenW - kPad - 10 - x0 - 3 * 6) / 4;
    // Tool order from the settings: each tool's slot in the grid, -1 if hidden.
    int place[8];
    for (int i = 0; i < 8; i++) {
        place[i] = g_settings.tools.empty() ? i : -1;
    }
    for (size_t i = 0; i < g_settings.tools.size(); i++) {
        place[g_settings.tools[i]] = (int)i;
    }
    auto action = [&](int id, PCWSTR icon, PCWSTR text, PCWSTR hint, Job job,
                      bool enabled) {
        int at = place[id];
        if (at < 0) {
            return;
        }
        g_chips.push_back({icon, text, hint, (int)job,
                           RectF(x0 + at % 4 * (w + 6), y0 + at / 4 * 64, w, 58),
                           enabled});
    };
    action(0, L"\uEA90", T(L"PDF yap", L"To PDF"), T(L"Word, Excel, PowerPoint ve resimleri PDF yapar", L"Turns Word, Excel, PowerPoint and images into PDF"),
           Job::PdfEach, images + office);
    action(1, L"\uEA3C", T(L"Birleştir", L"Merge"), T(L"Hepsini tek PDF'te birleştirir (en az iki dosya)", L"Merges everything into one PDF (two files or more)"),
           Job::PdfOne, images + office + pdfs >= 2);
    action(2, L"\uE8A5", L"Word", T(L"PDF'i düzenlenebilir Word belgesine çevirir", L"Turns the PDF into an editable Word document"),
           Job::Word, pdfs);
    action(3, L"\uE8D2", T(L"Metin", L"Text"), T(L"PDF'in yazısını metin dosyasına alır", L"Saves the PDF's text to a text file"), Job::Text,
           pdfs);
    action(4, L"\uE8C6", T(L"Ayır", L"Split"), T(L"PDF'in her sayfasını ayrı dosya yapar", L"Saves each PDF page as its own file"),
           Job::Split, pdfs);
    action(5, L"\uE7AD", T(L"Döndür", L"Rotate"), T(L"PDF sayfalarını sağa döndürür", L"Rotates the PDF pages right"), Job::Rotate,
           pdfs);
    action(6, L"\uE73F", T(L"Küçült", L"Shrink"), T(L"PDF'in boyutunu küçültür", L"Makes the PDF smaller"), Job::Shrink, pdfs);
    action(7, L"\uF012", L"ZIP", T(L"Dosyaları tek ZIP'te toplar", L"Packs the files into one ZIP"), Job::Zip, any);
    const std::tuple<PCWSTR, Job, bool> formats[] = {
        {L"PNG", Job::Png, pdfs + images},
        {L"JPG", Job::Jpg, pdfs + images},
        {L"BMP", Job::Bmp, images},
        {L"TIFF", Job::Tiff, images}};
    for (int i = 0; i < 4; i++) {
        auto [text, job, enabled] = formats[i];
        g_chips.push_back({L"", text, std::wstring(text) + T(L" resmine çevirir", L" image"),
                           (int)job, RectF(x0 + i * (w + 6), y0 + 129, w, 25),
                           enabled});
    }

    // Bottom of the left panel: icons only, the name appears on hover.
    const std::tuple<PCWSTR, PCWSTR, int, bool> files[] = {
        {L"\uE8E5", T(L"Aç", L"Open"), kCmdOpen, one},
        {L"\uE838", T(L"Klasörde göster", L"Show in folder"), kCmdShow, one},
        {L"\uE8C8", T(L"Kopyala", L"Copy"), kCmdCopy, any},
        {L"\uE71B", T(L"Yolu kopyala", L"Copy path"), kCmdCopyPath, any},
        {L"\uE711", T(L"Raftan çıkar, dosya silinmez", L"Remove from shelf, the file is kept"), kCmdRemove, any}};
    for (int i = 0; i < 5; i++) {
        auto [icon, hint, command, enabled] = files[i];
        g_chips.push_back({icon, L"", hint, command,
                           RectF(kPad + 10 + i * 42, kTileY + 135, 38, 29),
                           enabled});
    }

    if (!g_alerts.empty()) {
        g_w.target = kAlertW;
        g_h.target = 56;
    } else if (g_open) {
        g_w.target = kOpenW;
        g_h.target = g_dropHover           ? 196
                     : g_tab == Tab::Files ? g_filesHeight
                     : g_tab == Tab::Music ? 172
                                           : kTileY + 274 + kPad;
    } else {
        g_w.target = ClosedWidth();
        g_h.target = g_mini ? kMiniH : kClosedH;
    }
    g_systemVisible = g_open && g_tab == Tab::System;
    if (Pulsing()) {
        SetTimer(g_hwnd, kPulseTimer, 100, nullptr);
    } else {
        KillTimer(g_hwnd, kPulseTimer);
    }
    Redraw();
}

void AddHit(RectF r, int command) {
    g_hits.push_back({r, command});
}

void DrawSpinner(Gdiplus::Graphics& g, float cx, float cy) {
    for (int i = 0; i < 8; i++) {
        double angle = i * 3.14159265 / 4;
        float strength = (float)(((i - (int)g_pulse) % 8 + 8) % 8) / 8;
        Gdiplus::SolidBrush brush(Rgb(kWhite, 0.2f + 0.8f * strength));
        g.FillEllipse(&brush, cx + (float)cos(angle) * 6 - 1.4f,
                      cy + (float)sin(angle) * 6 - 1.4f, 2.8f, 2.8f);
    }
}

void DrawBars(Gdiplus::Graphics& g, float x, float cy) {
    for (int i = 0; i < 4; i++) {
        float h = g_now.playing
                      ? 4 + 9 * (float)fabs(sin(g_pulse * (0.55 + i * 0.17) + i))
                      : 3;
        FillRound(g, RectF(x + i * 5, cy - h / 2, 3, h), 1.5f, Rgb(kGreen));
    }
}

void DrawBattery(Gdiplus::Graphics& g, float x, float cy, int percent, bool plugged) {
    RectF body(x, cy - 5, 20, 10);
    Gdiplus::GraphicsPath path;
    AddRound(path, body, 3);
    Gdiplus::Pen pen(Rgb(kMuted), 1.2f);
    g.DrawPath(&pen, &path);
    FillRound(g, RectF(x + 21, cy - 2, 2, 4), 1, Rgb(kMuted));
    FillRound(g, RectF(x + 2, cy - 3, max(2.0f, 16 * percent / 100.0f), 6), 1.5f,
              Rgb(plugged ? kGreen : percent <= 20 ? kRed : kWhite));
}

// Usage ring: large ones on the open pages and small ones on the closed island.
void Ring(Gdiplus::Graphics& g, RectF r, float thick, double part, int color) {
    Gdiplus::Pen track(Rgb(kWhite, 0.18f), thick);
    g.DrawEllipse(&track, r);
    if (part > 0.005) {
        Gdiplus::Pen pen(Rgb(color), thick);
        pen.SetLineCap(Gdiplus::LineCapRound, Gdiplus::LineCapRound,
                       Gdiplus::DashCapRound);
        g.DrawArc(&pen, r, -90, (float)(360 * min(part, 1.0)));
    }
}

// Closed view: time, date, battery; rings for CPU, temperature, GPU and RAM.
// Every part has a fixed width so nothing shifts as numbers change.
void Divider(Gdiplus::Graphics& g, float x, float cy) {
    FillRound(g, RectF(x - 0.5f, cy - 7, 1, 14), 0.5f, Rgb(kWhite, 0.16f));
}

// Closed island items in settings order: 0 clock, 1 date, 2 battery, 3 CPU, 4
// temperature, 5 GPU, 6 RAM.
std::vector<int> ClosedItems() {
    std::vector<int> items = g_settings.closedItems;
    if (items.empty()) {
        items = {0, 1, 2, 3, 4, 5, 6};
    }
    SYSTEM_POWER_STATUS power;
    if (!GetSystemPowerStatus(&power) || power.BatteryLifePercent > 100) {
        std::erase(items, 2);
    }
    return items;
}

// Clock and date are one group, battery one, the rings one; a divider between
// groups.
int ClosedGroup(int item) {
    return item <= 1 ? 0 : item == 2 ? 1 : 2;
}

float ClosedItemWidth(int item) {
    if (item == 4 && g_english) {
        return 63;  // "Temp" is longer than the other labels.
    }
    static const float widths[] = {48, 56, 58, 54, 54, 54, 54};
    return widths[item];
}

float ClosedWidth() {
    if (g_mini) {
        return kMiniW;
    }
    auto items = ClosedItems();
    float w = 16 - 2 + (g_now.playing ? 26 : 0);
    for (size_t i = 0; i < items.size(); i++) {
        w += ClosedItemWidth(items[i]);
        if (i && ClosedGroup(items[i]) != ClosedGroup(items[i - 1])) {
            w += 10;
        }
    }
    return max(w, 120.0f);
}

void DrawClosed(Gdiplus::Graphics& g, float w, float h) {
    if (g_mini) {
        Text(g, ClockText(), g_fonts->bold, RectF(0, -1, w, h), Rgb(kWhite), kCenter);
        return;
    }
    float x = (w - ClosedWidth()) / 2 + 16;
    float cy = h / 2;
    if (g_now.playing) {
        DrawBars(g, x, cy);
        x += 26;
    }
    auto items = ClosedItems();
    // While a job runs or a result message shows, it replaces the date.
    bool status = g_jobsPending || Flashing();
    if (status && std::find(items.begin(), items.end(), 1) == items.end()) {
        auto clock = std::find(items.begin(), items.end(), 0);
        items.insert(clock == items.end() ? items.begin() : clock + 1, 1);
    }
    for (size_t i = 0; i < items.size(); i++) {
        int item = items[i];
        if (i && ClosedGroup(item) != ClosedGroup(items[i - 1])) {
            x -= 2;
            Divider(g, x, cy);
            x += 12;
        }
        if (item == 0) {
            Text(g, ClockText(), g_fonts->bold, RectF(x, 0, 40, h), Rgb(kWhite),
                 kCenter);
        } else if (item == 1) {
            if (g_jobsPending) {
                DrawSpinner(g, x + 7, cy);
            } else if (Flashing()) {
                Text(g, g_flash, g_fonts->smallBold, RectF(x, 0, 60, h),
                     Rgb(g_flash == T(L"Olmadı", L"Failed") ? kRed : kGreen));
            } else {
                SYSTEMTIME t;
                GetLocalTime(&t);
                Text(g, std::to_wstring(t.wDay) + L" " +
                            std::wstring(kMonths[t.wMonth - 1], 3),
                     g_fonts->normal, RectF(x, 0, 52, h), Rgb(kMuted));
            }
        } else if (item == 2) {
            SYSTEM_POWER_STATUS power;
            GetSystemPowerStatus(&power);
            DrawBattery(g, x, cy, power.BatteryLifePercent,
                        power.ACLineStatus == 1);
            Text(g, PercentText(power.BatteryLifePercent),
                 g_fonts->smallBold, RectF(x + 27, 0, 30, h), Rgb(kWhite));
        } else {
            const PCWSTR names[] = {L"CPU", T(L"Isı", L"Temp"), L"GPU", L"RAM"};
            int value = item == 3   ? g_now.cpu
                        : item == 4 ? g_now.cpuTemp
                        : item == 5 ? g_now.gpu
                                    : g_now.ram;
            int color = item == 4 ? HeatColor(value) : LoadColor(value);
            RectF r(x, cy - 11, 22, 22);
            Ring(g, r, 2.2f, value / 100.0, color);
            Text(g, value < 0 ? L"–" : std::to_wstring(value), g_fonts->mini,
                 RectF(r.X - 4, r.Y, r.Width + 8, r.Height), Rgb(kWhite), kCenter);
            Text(g, names[item - 3], g_fonts->small, RectF(x + 26, 0, 34, h),
                 Rgb(kMuted));
        }
        x += ClosedItemWidth(item);
    }
}

void DrawHeader(Gdiplus::Graphics& g) {
    static const PCWSTR icons[] = {L"\uE8B7", L"\uECAA", L"\uE787", L"\uE823",
                                   L"\uE9E9", L"\uEA8F", L"\uE77F", L"\uE8D6",
                                   L"\uE9D9"};
    auto tabs = ShownTabs();
    for (size_t at = 0; at < tabs.size(); at++) {
        int i = (int)tabs[at];
        RectF r(kPad + at * 46, 12, 42, 30);
        bool active = i == (int)g_tab;
        if (active || g_hover == kCmdTab + i) {
            FillRound(g, r, 15,
                      active ? Rgb(kSolid) : Rgb(kWhite, 0.16f));
        }
        Text(g, icons[i], g_fonts->icon, r, Rgb(active ? kDark : kMuted), kCenter);
        AddHit(r, kCmdTab + i);
    }
    float right = kOpenW - kPad;
    auto action = [&](PCWSTR text, int command) {
        float w = TextWidth(text, g_fonts->normal) + 26;
        RectF r(right - w, 12, w, 30);
        FillRound(g, r, 15, Rgb(kWhite, g_hover == command ? 0.22f : 0.11f));
        Text(g, text, g_fonts->normal, r, Rgb(kWhite), kCenter);
        AddHit(r, command);
        right -= w + 6;
    };
    if (g_tab == Tab::Files && !g_dropHover) {
        action(T(L"Temizle", L"Clear"), kCmdClear);
        action(T(L"Panodan al", L"Paste"), kCmdPaste);
    } else {
        if (g_tab == Tab::Notes && g_notesCount) {
            action(T(L"Tümünü temizle", L"Clear all"), kCmdNotesClear);
        }
        if (g_tab == Tab::Clips && g_clipsCount) {
            action(T(L"Geçmişi temizle", L"Clear history"), kCmdClipsClear);
        }
        Text(g, ClockText(), g_fonts->bold, RectF(right - 70, 12, 64, 30),
             Rgb(kWhite), kRight);
    }
}

RectF DropZoneRect(int index) {
    float w = (kOpenW - 2 * kPad - 16) / 3;
    return RectF(kPad + index * (w + 8), kTileY, w, 124);
}

void DrawDropZones(Gdiplus::Graphics& g) {
    const struct {
        PCWSTR icon, text;
        int color;
    } zones[] = {{L"\uE8B7", T(L"Rafa koy", L"Add to shelf"), kBlue},
                 {L"\uEA90", T(L"PDF yap", L"To PDF"), kRed},
                 {L"\uE71B", T(L"Tek PDF'te birleştir", L"Merge into one PDF"), kRed}};
    for (int i = 0; i < 3; i++) {
        RectF r = DropZoneRect(i);
        bool active = i == g_dropZone;
        Glass(g, r, 22, active);
        if (active) {
            FillRound(g, r, 22, Rgb(zones[i].color, 0.28f));
        }
        Text(g, zones[i].icon, g_fonts->bigIcon,
             RectF(r.X, r.Y + 26, r.Width, 36), Rgb(zones[i].color), kCenter);
        Text(g, zones[i].text, g_fonts->bold, RectF(r.X, r.Y + 68, r.Width, 24),
             Rgb(kWhite), kCenter);
    }
}

void DrawFiles(Gdiplus::Graphics& g) {
    RectF shelf(kPad, kTileY, kShelfW, 174);
    RectF tools(shelf.GetRight() + 12, kTileY, kOpenW - 2 * kPad - kShelfW - 12,
                174);
    Glass(g, shelf, 22);
    Glass(g, tools, 22);
    RectF view(shelf.X + 10, shelf.Y + 10, kShelfView, kTileH);
    if (g_items.empty()) {
        Text(g, L"\uE896", g_fonts->bigIcon,
             RectF(view.X, view.Y + 22, view.Width, 32), Rgb(kMuted), kCenter);
        Text(g, T(L"Dosyaları buraya sürükle", L"Drag files here"), g_fonts->normal,
             RectF(view.X, view.Y + 60, view.Width, 22), Rgb(kMuted), kCenter);
    }
    auto state = g.Save();
    g.SetClip(view, Gdiplus::CombineModeIntersect);
    for (int i = 0; i < (int)g_items.size(); i++) {
        const Item& item = g_items[i];
        RectF r(view.X + i * kTileW - g_scroll, view.Y, kTileW - 6, kTileH);
        if (r.GetRight() < view.X || r.X > view.GetRight()) {
            continue;
        }
        bool hover = g_hover == kCmdTile + i || g_hover == kCmdTileX + i;
        FillRound(g, r, 15,
                  item.selected ? Rgb(kWhite, 0.3f)
                                : Rgb(kWhite, hover ? 0.17f : 0.07f));
        if (item.selected) {
            Gdiplus::GraphicsPath path;
            AddRound(path, RectF(r.X + 1, r.Y + 1, r.Width - 2, r.Height - 2),
                     14);
            Gdiplus::Pen pen(Rgb(kSolid), 2);
            g.DrawPath(&pen, &path);
        }
        if (item.thumb) {
            float w = item.thumb->GetWidth() / g_scale;
            float h = item.thumb->GetHeight() / g_scale;
            Image(g, item.thumb.get(),
                  RectF(r.X + (r.Width - w) / 2, r.Y + 8 + (kThumb - h) / 2, w,
                        h),
                  0);
        }
        Text(g, PathFindFileNameW(item.path.c_str()), g_fonts->small,
             RectF(r.X + 5, r.Y + 73, r.Width - 10, 31), Rgb(kWhite), kWrap);
        RectF visible;
        if (hover) {
            RectF x(r.GetRight() - 22, r.Y + 3, 19, 19);
            FillRound(g, x, 10,
                      Rgb(g_hover == kCmdTileX + i ? kRed : kSolid));
            Text(g, L"\uE711", g_fonts->tinyIcon, x, Rgb(kDark), kCenter);
            RectF::Intersect(visible, x, view);
            AddHit(visible, kCmdTileX + i);
        }
        RectF::Intersect(visible, r, view);
        AddHit(visible, kCmdTile + i);
    }
    g.Restore(state);
    if (float most = MaxScroll(); most > 0) {
        float thumb = max(40.0f, kShelfView * kShelfView / (kShelfView + most));
        FillRound(g,
                  RectF(view.X + (kShelfView - thumb) * g_scroll / most,
                        view.GetBottom() + 5, thumb, 3),
                  1.5f, Rgb(kWhite, 0.28f));
    }

    std::wstring hint = g_status;
    for (const Chip& chip : g_chips) {
        bool hover = g_hover == kCmdChip + chip.command;
        bool pdf = !chip.icon.empty() && !chip.text.empty();
        float ink = chip.enabled ? 1 : 0.3f;
        if (hover) {
            hint = chip.hint;
        }
        FillRound(g, chip.rect, pdf ? 15 : 12,
                  Rgb(kWhite, !chip.enabled ? 0.04f : hover ? 0.24f : 0.1f));
        if (pdf) {
            RectF r = chip.rect;
            Text(g, chip.icon, g_fonts->toolIcon, RectF(r.X, r.Y + 8, r.Width, 24),
                 Rgb(chip.command == (int)Job::Zip ? kWhite : kRed, ink), kCenter);
            Text(g, chip.text, g_fonts->smallBold,
                 RectF(r.X, r.Y + 34, r.Width, 16), Rgb(kWhite, ink), kCenter);
        } else if (chip.icon.empty()) {
            Text(g, chip.text, g_fonts->smallBold, chip.rect, Rgb(kWhite, ink),
                 kCenter);
        } else {
            Text(g, chip.icon, g_fonts->icon, chip.rect, Rgb(kWhite, ink),
                 kCenter);
        }
        if (chip.enabled) {
            AddHit(chip.rect, kCmdChip + chip.command);
        }
    }
    int selected = (int)std::count_if(g_items.begin(), g_items.end(),
                                      [](const Item& i) { return i.selected; });
    if (!g_items.empty()) {
        Text(g, std::to_wstring(selected ? selected : g_items.size()) +
                    (selected ? T(L" seçili", L" selected") : T(L" dosya", L" files")),
             g_fonts->small, RectF(shelf.GetRight() - 110, kTileY + 135, 96, 29),
             Rgb(kMuted), kRight);
    }

    RectF status(kPad + 8, g_filesHeight - 22, kOpenW - 2 * kPad - 16, 16);
    if (g_jobsPending) {
        DrawSpinner(g, status.X + 6, status.Y + 8);
        status.X += 22;
        status.Width -= 22;
    }
    if (hint.empty() && !g_items.empty() && !selected) {
        hint = T(L"İşlem hepsine uygulanır, seçmek için dosyaya tıkla", L"Actions apply to all files, click a file to select it");
    }
    Text(g, hint, g_fonts->small, status, Rgb(kMuted));
}

std::wstring TimeText(double seconds) {
    WCHAR text[16];
    int s = (int)max(0.0, seconds);
    swprintf_s(text, L"%d:%02d", s / 60, s % 60);
    return text;
}

void DrawMusic(Gdiplus::Graphics& g) {
    if (!g_now.hasMedia) {
        Text(g, T(L"Şu an bir şey çalmıyor", L"Nothing is playing"), g_fonts->normal,
             RectF(0, kTileY, kOpenW, 90), Rgb(kMuted), kCenter);
        return;
    }
    RectF cover(kPad + 4, kTileY, 96, 96);
    if (g_art) {
        Image(g, g_art.get(), cover, 16);
    } else {
        Glass(g, cover, 16);
        Text(g, L"\uE8D6", g_fonts->bigIcon, cover, Rgb(kMuted), kCenter);
    }
    float x = cover.GetRight() + 18, right = kOpenW - kPad - 4;
    Text(g, g_now.title, g_fonts->title, RectF(x, kTileY, right - x - 160, 28),
         Rgb(kWhite));
    Text(g, g_now.artist, g_fonts->normal,
         RectF(x, kTileY + 28, right - x - 160, 20), Rgb(kMuted));
    float bx = right - 144;
    for (auto [icon, command] :
         {std::pair{L"\uE892", kCmdPrevious},
          {g_now.playing ? L"\uE769" : L"\uE768", kCmdPlayPause},
          {L"\uE893", kCmdNext}}) {
        RectF r(bx, kTileY + 2, 44, 44);
        if (g_hover == command) {
            FillRound(g, r, 22, Rgb(kWhite, 0.18f));
        }
        Text(g, icon, g_fonts->bigIcon, r, Rgb(kWhite), kCenter);
        AddHit(r, command);
        bx += 50;
    }
    if (g_now.duration > 0) {
        double position = g_now.position;
        if (g_now.playing) {
            position += (GetTickCount64() - g_now.positionAt) / 1000.0;
        }
        position = min(position, g_now.duration);
        RectF track(x, kTileY + 66, right - x, 5);
        FillRound(g, track, 2.5f, Rgb(kWhite, 0.18f));
        RectF done = track;
        done.Width = (float)(track.Width * position / g_now.duration);
        FillRound(g, done, 2.5f, Rgb(kWhite));
        RectF times(x, kTileY + 74, right - x, 18);
        Text(g, TimeText(position), g_fonts->small, times, Rgb(kMuted));
        Text(g, TimeText(g_now.duration), g_fonts->small, times, Rgb(kMuted),
             kRight);
    }
}

////////////////////////////////////////////////////////////////////////////////
// New tabs: data

Worker g_dataWorker, g_netWorker;
void OpenPath(const std::wstring& path);
std::map<std::wstring, BitmapPtr> g_icons;

// Runs the job on the UI thread.
void OnUi(std::function<void()> work) {
    auto* call = new std::function<void()>(std::move(work));
    if (!PostMessageW(g_hwnd, WM_APP_CALL, 0, (LPARAM)call)) {
        delete call;
    }
}

Gdiplus::Bitmap* Icon(const std::wstring& path) {
    auto [it, added] = g_icons.try_emplace(path);
    if (added) {
        RequestThumb(path);
    }
    return it->second.get();
}

// Text fields
enum class Field { None, Reminder, City, AppSearch };
Field g_field = Field::None;
std::wstring g_input;
HWND g_focusBefore;

void FocusField(Field field, const std::wstring& text = {}) {
    g_field = field;
    g_input = text;
    if (GetForegroundWindow() != g_hwnd) {
        g_focusBefore = GetForegroundWindow();
        SetForegroundWindow(g_hwnd);
    }
    SetFocus(g_hwnd);
    Redraw();
}

void LeaveField() {
    if (g_field != Field::None) {
        g_field = Field::None;
        g_input.clear();
        if (GetForegroundWindow() == g_hwnd && g_focusBefore) {
            SetForegroundWindow(g_focusBefore);
        }
        g_focusBefore = nullptr;
        Redraw();
    }
}

// Reminders and calendar
std::vector<Reminder> g_reminders;
std::vector<std::wstring> g_alerts;
std::wstring g_reminderError;
Minutes g_chosenDay = 0;
int g_monthOffset = 0;

void SaveReminders() {
    std::sort(g_reminders.begin(), g_reminders.end(),
              [](const Reminder& a, const Reminder& b) { return a.when < b.when; });
    std::wstring all;
    for (const Reminder& r : g_reminders) {
        all += std::to_wstring(r.when) + L"|" + r.text + kRecordEnd;
    }
    SaveText(L"reminders", all);
}

void LoadReminders() {
    for (const auto& line : LoadLines(L"reminders")) {
        size_t bar = line.find(L'|');
        if (bar != std::wstring::npos) {
            g_reminders.push_back(
                {_wtoi64(line.c_str()), line.substr(bar + 1)});
        }
    }
}

void ShowAlert(const std::wstring& text) {
    g_alerts.push_back(text);
    PlaySoundW(L"Notification.Reminder", nullptr,
               SND_ALIAS | SND_ASYNC | SND_NODEFAULT);
    SetOpen(true);
    UpdateLayout();
}

void CheckAlerts() {
    Minutes now = Now();
    bool changed = false;
    while (!g_reminders.empty() && g_reminders[0].when <= now) {
        Reminder due = g_reminders[0];
        g_reminders.erase(g_reminders.begin());
        changed = true;
        ShowAlert(due.text);
    }
    if (changed) {
        SaveReminders();
    }
}

// Weather
Weather g_weather;
std::wstring g_city;
ULONGLONG g_weatherAt;
bool g_weatherBusy;

void RefreshWeather(bool force = false) {
    ULONGLONG age = GetTickCount64() - g_weatherAt;
    // A failed try is repeated after 5 minutes.
    if (g_city.empty() || g_weatherBusy ||
        (!force && g_weatherAt && age < (g_weather.ok ? 30 : 5) * 60000ull)) {
        return;
    }
    g_weatherBusy = true;
    g_netWorker.Queue([city = g_city] {
        Weather weather = FetchWeather(city);
        OnUi([weather] {
            g_weatherBusy = false;
            g_weatherAt = GetTickCount64();
            if (weather.ok || !g_weather.ok || g_weather.city != weather.city) {
                g_weather = weather;
            }
            Redraw();
        });
    });
}

// Controls
Controls g_controls;
bool g_controlsRead, g_controlsBusy;
std::atomic<int> g_wantedVolume = -1, g_wantedBrightness = -1;

void RefreshControls() {
    if (g_controlsBusy) {
        return;
    }
    g_controlsBusy = true;
    g_dataWorker.Queue([] {
        Controls controls = ReadControls();
        OnUi([controls] {
            g_controlsBusy = false;
            g_controlsRead = true;
            // A dragged slider must not jump back to the old value.
            float volume = g_controls.volume;
            int brightness = g_controls.brightness;
            g_controls = controls;
            if (g_press == kCmdVolume) {
                g_controls.volume = volume;
            }
            if (g_press == kCmdBrightness) {
                g_controls.brightness = brightness;
            }
            Redraw();
        });
    });
}

void SetSlider(int command, float part) {
    part = std::clamp(part, 0.0f, 1.0f);
    bool sound = command == kCmdVolume;
    auto& wanted = sound ? g_wantedVolume : g_wantedBrightness;
    if (sound) {
        g_controls.volume = part;
        g_controls.muted = false;
    } else {
        g_controls.brightness = (int)(part * 100 + 0.5f);
    }
    // Only the last value is applied; fast dragging does not pile up work.
    if (wanted.exchange((int)(part * 100 + 0.5f)) < 0) {
        g_dataWorker.Queue([sound] {
            if (sound) {
                if (auto volume = SpeakerVolume()) {
                    volume->SetMute(FALSE, nullptr);
                    volume->SetMasterVolumeLevelScalar(
                        g_wantedVolume.exchange(-1) / 100.0f, nullptr);
                }
                g_wantedVolume = -1;
            } else {
                SetBrightness(g_wantedBrightness.exchange(-1));
            }
        });
    }
    Redraw();
}

enum Toggle { kWifi, kBluetooth, kNight, kCaptions, kAirplane, kSaver };

void RunToggle(int toggle) {
    auto open = [](PCWSTR page) {
        ShellExecuteW(nullptr, nullptr, page, nullptr, nullptr, SW_SHOWNORMAL);
        SetOpen(false);
    };
    auto change = [](int& state, int (*apply)(int)) {
        if (state < 0) {
            return;
        }
        state = !state;
        g_dataWorker.Queue([wanted = state, apply] {
            try {
                apply(wanted);
            } catch (const winrt::hresult_error&) {
            }
            OnUi([] { RefreshControls(); });
        });
    };
    switch (toggle) {
        case kWifi:
            change(g_controls.wifi, WifiState);
            break;
        case kBluetooth:
            change(g_controls.bluetooth, BluetoothState);
            break;
        case kNight:
            open(L"ms-settings:nightlight");
            break;
        case kCaptions: {
            INPUT keys[6]{};
            const WORD codes[] = {VK_LWIN, VK_CONTROL, 'L', 'L', VK_CONTROL,
                                  VK_LWIN};
            for (int i = 0; i < 6; i++) {
                keys[i].type = INPUT_KEYBOARD;
                keys[i].ki.wVk = codes[i];
                keys[i].ki.dwFlags = i > 2 ? KEYEVENTF_KEYUP : 0;
            }
            SendInput(6, keys, sizeof(INPUT));
            break;
        }
        case kAirplane:
            open(L"ms-settings:network-airplanemode");
            break;
        case kSaver:
            open(L"ms-settings:powersleep");
            break;
    }
    Redraw();
}

// Notifications
std::vector<Note> g_notes;
bool g_notesBusy, g_notesRead, g_notesFailed;

void RefreshNotes() {
    if (g_notesBusy) {
        return;
    }
    g_notesBusy = true;
    g_dataWorker.Queue([] {
        std::vector<Note> notes;
        bool failed = false;
        try {
            notes = ReadNotes();
        } catch (const winrt::hresult_error&) {
            failed = true;
        }
        OnUi([notes, failed] {
            g_notesBusy = false;
            g_notesRead = true;
            g_notesFailed = failed;
            g_notes = notes;
            Redraw();
        });
    });
}

void RemoveNotes(std::vector<uint32_t> ids) {
    std::erase_if(g_notes, [&](const Note& note) {
        return std::find(ids.begin(), ids.end(), note.id) != ids.end();
    });
    g_dataWorker.Queue([ids] {
        try {
            auto listener =
                toasts::Management::UserNotificationListener::Current();
            for (uint32_t id : ids) {
                listener.RemoveNotification(id);
            }
        } catch (const winrt::hresult_error&) {
        }
    });
    Redraw();
}

// Clipboard
std::vector<Clip> g_clips;
bool g_clipsBusy, g_clipsRead, g_clipsFailed;

void RefreshClips() {
    if (g_clipsBusy) {
        return;
    }
    g_clipsBusy = true;
    g_dataWorker.Queue([known = g_clips, size = (int)(110 * g_scale)] {
        std::vector<Clip> list;
        bool failed = false;
        try {
            list = ReadClips(known, size);
        } catch (const winrt::hresult_error&) {
            failed = true;
        }
        OnUi([list, failed] {
            g_clipsBusy = false;
            g_clipsRead = true;
            g_clipsFailed = failed;
            g_clips = list;
            Redraw();
        });
    });
}

// Like Win+V: puts the item on the clipboard, then pastes into the front
// window.
void PasteClip(const Clip& clip) {
    SetOpen(false);
    g_dataWorker.Queue([item = clip.item] {
        try {
            if (clips::Clipboard::SetHistoryItemAsContent(item) !=
                clips::SetHistoryItemAsContentStatus::Success) {
                return;
            }
        } catch (const winrt::hresult_error&) {
            return;
        }
        Sleep(80);  // Give focus back from the text field.
        if (GetForegroundWindow() == g_hwnd) {
            return;
        }
        INPUT keys[4]{};
        const WORD codes[] = {VK_CONTROL, 'V', 'V', VK_CONTROL};
        for (int i = 0; i < 4; i++) {
            keys[i].type = INPUT_KEYBOARD;
            keys[i].ki.wVk = codes[i];
            keys[i].ki.dwFlags = i > 1 ? KEYEVENTF_KEYUP : 0;
        }
        SendInput(4, keys, sizeof(INPUT));
    });
}

// Quick access
std::vector<App> g_apps, g_allApps;
bool g_picking;

void SaveApps() {
    std::wstring all;
    for (const App& app : g_apps) {
        all += app.path + L"|" + app.name + kRecordEnd;
    }
    SaveText(L"apps", all);
}

void LoadApps() {
    for (const auto& line : LoadLines(L"apps")) {
        size_t bar = line.rfind(L'|');
        if (bar != std::wstring::npos) {
            g_apps.push_back({line.substr(0, bar), line.substr(bar + 1)});
        }
    }
}

void StartPicking() {
    g_picking = true;
    g_listScroll = 0;
    FocusField(Field::AppSearch);
    g_thumbWorker.Queue([] {
        auto apps = InstalledApps();
        OnUi([apps] {
            g_allApps = apps;
            Redraw();
        });
    });
    UpdateLayout();
}

std::vector<App> ShownApps() {
    if (!g_picking) {
        return g_apps;
    }
    std::vector<App> found;
    std::wstring search = Lower(g_input);
    for (const App& app : g_allApps) {
        if (search.empty() || Lower(app.name).find(search) != std::wstring::npos) {
            found.push_back(app);
        }
    }
    return found;
}

// Screen time
Usage g_usage;
bool g_usageWeek;

// Counted only while the Screen time tab is in use.
bool UsageOn() {
    auto tabs = ShownTabs();
    return std::find(tabs.begin(), tabs.end(), Tab::Usage) != tabs.end();
}

// A file, because the list can outgrow a stored value.
std::wstring UsageFile() {
    WCHAR folder[MAX_PATH] = L"";
    if (!Wh_GetModStoragePath(folder, ARRAYSIZE(folder))) {
        return {};
    }
    return std::wstring(folder) + L"\\" + UserKey(L"usage") + L".txt";
}

void SaveUsage() {
    std::wstring file = UsageFile(), temp = file + L".new";
    if (!UsageOn() || file.empty()) {
        return;
    }
    try {
        WriteWholeFile(temp, winrt::to_string(UsageToText(g_usage)));
        MoveFileExW(temp.c_str(), file.c_str(), MOVEFILE_REPLACE_EXISTING);
    } catch (const UserError&) {
        Wh_Log(L"Could not save the screen time");
    }
}

// Called at start and when the settings change.
void LoadUsage() {
    std::wstring file = UsageFile();
    if (!UsageOn()) {
        g_usage.clear();
        DeleteFileW(file.c_str());
    } else if (g_usage.empty()) {
        try {
            g_usage = UsageFromLines(
                Split(std::wstring(winrt::to_hstring(ReadWholeFile(file))),
                      kRecordEnd),
                DayOf(Now()));
        } catch (const UserError&) {  // No file yet.
        }
    }
}

void CountUsage() {
    if (!UsageOn()) {
        return;
    }
    static ULONGLONG last, saved;
    static HWND lastWindow;
    static std::wstring program;
    static double part;
    ULONGLONG now = GetTickCount64();
    double elapsed = min<ULONGLONG>(now - last, 2000) / 1000.0;
    bool first = !last;
    last = now;
    HWND hwnd = GetForegroundWindow();
    if (hwnd != lastWindow || program.empty()) {
        lastWindow = hwnd;
        WCHAR cls[64] = L"";
        GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
        bool desktop = !wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW");
        program = !hwnd || desktop || hwnd == g_hwnd ? L"" : ProgramOf(hwnd);
    }
    LASTINPUTINFO input{.cbSize = sizeof(input)};
    GetLastInputInfo(&input);
    bool away = (DWORD)now - input.dwTime > 3 * 60 * 1000 && !g_now.playing;
    if (first || program.empty() || away) {
        return;
    }
    part += elapsed;
    if (part >= 1) {
        Minutes today = DayOf(Now());
        g_usage[today][program] += (int)part;
        part -= (int)part;
        while (g_usage.begin()->first <= today - 7) {
            g_usage.erase(g_usage.begin());
        }
    }
    if (now - saved > 60000) {
        saved = now;
        SaveUsage();
    }
}

// Refreshes the data of the open tab.
void RefreshTab() {
    if (!g_open) {
        return;
    }
    switch (g_tab) {
        case Tab::Calendar:
            RefreshWeather();
            break;
        case Tab::Controls:
            RefreshControls();
            break;
        case Tab::Notes:
            RefreshNotes();
            break;
        case Tab::Clips:
            RefreshClips();
            break;
        default:
            break;
    }
}

////////////////////////////////////////////////////////////////////////////////
// New tabs: drawing

constexpr float kTop = kTileY, kBody = 274, kGap = 12;
constexpr float kInner = kOpenW - 2 * kPad;

void Button(Gdiplus::Graphics& g,
            RectF r,
            const std::wstring& text,
            int command,
            bool solid = false,
            float radius = 14) {
    bool hover = g_hover == command;
    if (solid) {
        FillRound(g, r, radius, Rgb(kSolid, hover ? 0.88f : 1));
    } else {
        FillRound(g, r, radius, Rgb(kWhite, hover ? 0.22f : 0.11f));
    }
    Text(g, text, g_fonts->normal, r, Rgb(solid ? kDark : kWhite), kCenter);
    AddHit(r, command);
}

void IconButton(Gdiplus::Graphics& g, RectF r, PCWSTR icon, int command) {
    if (g_hover == command) {
        FillRound(g, r, r.Height / 2, Rgb(kWhite, 0.18f));
    }
    Text(g, icon, g_fonts->smallIcon, r,
         Rgb(g_hover == command ? kWhite : kMuted), kCenter);
    AddHit(r, command);
}

void Input(Gdiplus::Graphics& g, RectF r, Field field, const std::wstring& hint) {
    bool active = g_field == field;
    FillRound(g, r, r.Height / 2, Rgb(kWhite, active ? 0.2f : 0.11f));
    RectF inner(r.X + 14, r.Y, r.Width - 28, r.Height);
    if (!active || g_input.empty()) {
        Text(g, hint, g_fonts->normal, inner, Rgb(kMuted, 0.8f));
    }
    if (active) {
        // Keep the end of long text visible.
        float w = TextWidth(g_input + L".", g_fonts->normal) -
                  TextWidth(L".", g_fonts->normal);
        float shift = max(0.0f, w - inner.Width + 4);
        auto state = g.Save();
        g.SetClip(inner, Gdiplus::CombineModeIntersect);
        Text(g, g_input, g_fonts->normal,
             RectF(inner.X - shift, r.Y, w + 40, r.Height), Rgb(kWhite));
        if (GetTickCount64() / 530 % 2 == 0) {
            Gdiplus::SolidBrush caret(Rgb(kWhite));
            g.FillRectangle(&caret, inner.X - shift + w + 1,
                            r.Y + r.Height / 2 - 8, 1.4f, 16.0f);
        }
        g.Restore(state);
    }
    AddHit(r, kCmdField + (int)field);
}

void Bar(Gdiplus::Graphics& g, RectF r, double part, int color) {
    FillRound(g, r, r.Height / 2, Rgb(kWhite, 0.16f));
    r.Width *= (float)std::clamp(part, 0.0, 1.0);
    if (r.Width > 0) {
        r.Width = max(r.Width, r.Height);
        FillRound(g, r, r.Height / 2, Rgb(color));
    }
}

void DrawSky(Gdiplus::Graphics& g, int code, float x, float y, float s) {
    bool sun = code <= 2, cloud = code >= 1, rain = code >= 51 && code <= 82 &&
                                                    !(code >= 71 && code <= 77);
    bool snow = (code >= 71 && code <= 77) || code == 85 || code == 86;
    if (sun) {
        float d = s * (cloud ? 0.42f : 0.46f);
        float cx = x + s * (cloud ? 0.66f : 0.5f), cy = y + s * (cloud ? 0.34f : 0.5f);
        Gdiplus::SolidBrush brush(Rgb(kOrange));
        g.FillEllipse(&brush, cx - d / 2, cy - d / 2, d, d);
        Gdiplus::Pen ray(Rgb(kOrange), s * 0.06f);
        ray.SetLineCap(Gdiplus::LineCapRound, Gdiplus::LineCapRound,
                       Gdiplus::DashCapRound);
        for (int i = 0; i < 8; i++) {
            float a = i * 0.7853982f;
            g.DrawLine(&ray, cx + cosf(a) * d * 0.72f, cy + sinf(a) * d * 0.72f,
                       cx + cosf(a) * d * 0.92f, cy + sinf(a) * d * 0.92f);
        }
    }
    if (cloud) {
        float lift = rain || snow || code >= 95 ? s * 0.12f : 0;
        Gdiplus::GraphicsPath path(Gdiplus::FillModeWinding);
        path.AddEllipse(x + s * 0.06f, y + s * 0.5f - lift, s * 0.36f, s * 0.36f);
        path.AddEllipse(x + s * 0.24f, y + s * 0.34f - lift, s * 0.42f, s * 0.42f);
        path.AddEllipse(x + s * 0.5f, y + s * 0.46f - lift, s * 0.4f, s * 0.4f);
        path.AddRectangle(
            RectF(x + s * 0.24f, y + s * 0.6f - lift, s * 0.46f, s * 0.26f));
        Gdiplus::SolidBrush brush(Rgb(code == 3 || code >= 45 ? 0xCDC8CE : kSolid));
        g.FillPath(&brush, &path);
    }
    if (rain || snow || code >= 95) {
        Gdiplus::Pen pen(Rgb(code >= 95 ? kOrange : kBlue), s * 0.065f);
        pen.SetLineCap(Gdiplus::LineCapRound, Gdiplus::LineCapRound,
                       snow ? Gdiplus::DashCapRound : Gdiplus::DashCapFlat);
        for (int i = 0; i < 3; i++) {
            float px = x + s * (0.32f + i * 0.18f), py = y + s * 0.84f;
            g.DrawLine(&pen, px, py, px - (snow ? 0.1f : s * 0.05f),
                       py + (snow ? 0.1f : s * 0.13f));
        }
    }
}

std::wstring DegreeText(int value) {
    return std::to_wstring(value) + L"°";
}

std::wstring ReminderTime(Minutes when) {
    SYSTEMTIME t = FromMinutes(when);
    WCHAR clock[16];
    swprintf_s(clock, L"%02d:%02d", t.wHour, t.wMinute);
    Minutes days = DayOf(when) - DayOf(Now());
    std::wstring day = days == 0   ? L""
                       : days == 1 ? T(L"Yarın ", L"Tomorrow ")
                                   : std::to_wstring(t.wDay) + L" " +
                                         std::wstring(kMonths[t.wMonth - 1], 3) +
                                         L" ";
    return day + clock;
}

void DrawCalendar(Gdiplus::Graphics& g) {
    constexpr float leftW = 306;
    // Weather
    RectF sky(kPad, kTop, leftW, 130);
    Glass(g, sky, 22);
    if (g_field == Field::City) {
        Input(g, RectF(sky.X + 10, sky.Y + 8, 190, 28), Field::City,
              T(L"Şehir yaz, Enter'a bas", L"Type a city, press Enter"));
    } else {
        std::wstring name = !g_weather.city.empty() ? g_weather.city
                            : g_city.empty()        ? T(L"Hava durumu", L"Weather")
                                                    : g_city;
        float w = min(140.0f, TextWidth(name, g_fonts->bold) + 4);
        Text(g, name, g_fonts->bold, RectF(sky.X + 16, sky.Y + 10, w, 22),
             Rgb(kWhite));
        IconButton(g, RectF(sky.X + 18 + w, sky.Y + 9, 24, 24), L"",
                   kCmdField + (int)Field::City);
    }
    if (g_weather.ok) {
        Text(g, DegreeText(g_weather.temperature), g_fonts->huge,
             RectF(sky.X + 15, sky.Y + 36, 90, 44), Rgb(kWhite));
        DrawSky(g, g_weather.code, sky.X + 92, sky.Y + 38, 40);
        Text(g, WeatherText(g_weather.code), g_fonts->normal,
             RectF(sky.X + 16, sky.Y + 82, 130, 18), Rgb(kWhite));
        Text(g, T(L"Hissedilen ", L"Feels like ") + DegreeText(g_weather.feels), g_fonts->small,
             RectF(sky.X + 16, sky.Y + 101, 130, 16), Rgb(kMuted));
        for (size_t i = 1; i < g_weather.days.size() && i < 4; i++) {
            const auto& day = g_weather.days[i];
            float x = sky.X + 150 + (i - 1) * 49;
            Text(g, day.name, g_fonts->small, RectF(x, sky.Y + 40, 49, 16),
                 Rgb(kMuted), kCenter);
            DrawSky(g, day.code, x + 11, sky.Y + 58, 27);
            Text(g, DegreeText(day.high), g_fonts->normal,
                 RectF(x, sky.Y + 87, 49, 16), Rgb(kWhite), kCenter);
            Text(g, DegreeText(day.low), g_fonts->small,
                 RectF(x, sky.Y + 104, 49, 14), Rgb(kMuted), kCenter);
        }
    } else {
        Text(g, g_city.empty() ? T(L"Kalemle şehrini yaz", L"Set your city with the pencil")
                : g_weatherBusy || g_weather.error.empty() ? T(L"Yükleniyor…", L"Loading…")
                                                         : g_weather.error,
             g_fonts->normal, RectF(sky.X + 16, sky.Y + 50, leftW - 32, 24),
             Rgb(kMuted));
    }

    // Reminders
    Minutes now = Now(), today = DayOf(now);
    Minutes chosen = g_chosenDay ? g_chosenDay : today;
    RectF card(kPad, kTop + 130 + kGap, leftW, kBody - 130 - kGap);
    Glass(g, card, 22);
    float y = card.Y + 10;
    int shown = 0, hidden = 0;
    for (size_t i = 0; i < g_reminders.size(); i++) {
        const Reminder& r = g_reminders[i];
        if (chosen != today && DayOf(r.when) != chosen) {
            continue;
        }
        if (shown == 3) {
            hidden++;
            continue;
        }
        std::wstring time = ReminderTime(r.when);
        float w = TextWidth(time, g_fonts->bold) + 10;
        Text(g, time, g_fonts->bold, RectF(card.X + 16, y, w, 24), Rgb(kWhite));
        Text(g, r.text, g_fonts->normal,
             RectF(card.X + 16 + w, y, leftW - 60 - w, 24), Rgb(kMuted));
        IconButton(g, RectF(card.GetRight() - 38, y, 24, 24), L"",
                   kCmdReminderX + (int)i);
        y += 25;
        shown++;
    }
    if (!shown) {
        Text(g, chosen == today ? T(L"Hatırlatıcı yok", L"No reminders") : T(L"Bu gün için hatırlatıcı yok", L"No reminders for this day"),
             g_fonts->normal, RectF(card.X + 16, card.Y + 14, leftW - 32, 24),
             Rgb(kMuted));
    }
    SYSTEMTIME c = FromMinutes(chosen * kDay);
    std::wstring hint = chosen == today
                            ? T(L"annemi ara 18:00", L"call mom 18:00")
                            : std::to_wstring(c.wDay) + L" " +
                                  kMonths[c.wMonth - 1] + T(L": toplantı 10:00", L": meeting 10:00");
    if (!g_reminderError.empty()) {
        Text(g, g_reminderError, g_fonts->small,
             RectF(card.X + 18, card.GetBottom() - 58, leftW - 36, 14),
             Rgb(kRed));
    } else if (hidden) {
        Text(g, T(L"ve ", L"and ") + std::to_wstring(hidden) + T(L" tane daha", L" more"), g_fonts->small,
             RectF(card.X + 160, card.GetBottom() - 56, leftW - 178, 14),
             Rgb(kMuted), kRight);
    }
    Input(g, RectF(card.X + 10, card.GetBottom() - 40, leftW - 20, 30),
          Field::Reminder, hint);

    // Month
    RectF month(kPad + leftW + kGap, kTop, kInner - leftW - kGap, kBody);
    Glass(g, month, 22);
    SYSTEMTIME first = FromMinutes(now);
    int index = first.wYear * 12 + first.wMonth - 1 + g_monthOffset;
    first.wYear = (WORD)(index / 12);
    first.wMonth = (WORD)(index % 12 + 1);
    first.wDay = 1;
    first.wHour = first.wMinute = 0;
    Text(g, std::wstring(kMonths[first.wMonth - 1]) + L" " +
                std::to_wstring(first.wYear),
         g_fonts->title, RectF(month.X + 20, month.Y + 10, 240, 30),
         Rgb(kWhite));
    IconButton(g, RectF(month.GetRight() - 80, month.Y + 10, 30, 30), L"",
               kCmdMonthBack);
    IconButton(g, RectF(month.GetRight() - 46, month.Y + 10, 30, 30), L"",
               kCmdMonthNext);
    Minutes start = DayOf(ToMinutes(first));
    start -= (FromMinutes(start * kDay).wDayOfWeek + 6) % 7;
    g_firstCell = start;
    float cellW = (month.Width - 28) / 7, cellH = (month.Height - 74) / 6;
    for (int i = 0; i < 7; i++) {
        Text(g, kShortDays[(i + 1) % 7], g_fonts->small,
             RectF(month.X + 14 + i * cellW, month.Y + 44, cellW, 18),
             Rgb(kMuted), kCenter);
    }
    for (int i = 0; i < 42; i++) {
        Minutes day = start + i;
        SYSTEMTIME t = FromMinutes(day * kDay);
        RectF cell(month.X + 14 + i % 7 * cellW, month.Y + 64 + i / 7 * cellH,
                   cellW, cellH);
        float d = min(cellH - 2, 31.0f), cx = cell.X + cellW / 2,
              cy = cell.Y + cellH / 2;
        RectF circle(cx - d / 2, cy - d / 2, d, d);
        bool picked = day == chosen;
        if (picked) {
            FillRound(g, circle, d / 2, Rgb(kSolid));
        } else if (day == today || g_hover == kCmdDay + i) {
            FillRound(g, circle, d / 2, Rgb(kWhite, 0.18f));
        }
        Text(g, std::to_wstring(t.wDay), picked ? g_fonts->bold : g_fonts->normal,
             RectF(cell.X, cell.Y - 1, cellW, cellH),
             Rgb(picked ? kDark : kWhite, t.wMonth == first.wMonth ? 1 : 0.35f),
             kCenter);
        if (std::any_of(g_reminders.begin(), g_reminders.end(),
                        [&](const Reminder& r) { return DayOf(r.when) == day; })) {
            Gdiplus::SolidBrush dot(Rgb(picked ? kDark : kOrange));
            g.FillEllipse(&dot, cx - 2, cy + d / 2 - 6, 4.0f, 4.0f);
        }
        AddHit(cell, kCmdDay + i);
    }
}

void ListScrollbar(Gdiplus::Graphics& g, RectF view, float content) {
    g_listMax = max(0.0f, content - view.Height);
    g_listScroll = min(g_listScroll, g_listMax);
    if (g_listMax > 0) {
        float h = max(28.0f, view.Height * view.Height / content);
        FillRound(g,
                  RectF(view.GetRight() - 3,
                        view.Y + (view.Height - h) * g_listScroll / g_listMax, 3,
                        h),
                  1.5f, Rgb(kWhite, 0.28f));
    }
}

void DrawUsage(Gdiplus::Graphics& g) {
    Minutes today = DayOf(Now());
    RectF left(kPad, kTop, 260, kBody);
    Glass(g, left, 22);
    Button(g, RectF(left.X + 12, left.Y + 12, 74, 28), T(L"Bugün", L"Today"), kCmdUsageDay,
           !g_usageWeek);
    Button(g, RectF(left.X + 92, left.Y + 12, 74, 28), T(L"7 gün", L"7 days"), kCmdUsageWeek,
           g_usageWeek);
    std::map<std::wstring, int> apps;
    int days[7]{}, total = 0, most = 1;
    for (const auto& [day, programs] : g_usage) {
        int at = (int)(day - today + 6);
        for (const auto& [path, seconds] : programs) {
            if (at >= 0 && at < 7) {
                days[at] += seconds;
                if (g_usageWeek || day == today) {
                    apps[path] += seconds;
                    total += seconds;
                }
            }
        }
    }
    for (int seconds : days) {
        most = max(most, seconds);
    }
    SYSTEMTIME t = FromMinutes(today * kDay);
    Text(g, DurationText(total), g_fonts->big,
         RectF(left.X + 16, left.Y + 50, 230, 34), Rgb(kWhite));
    Text(g, g_usageWeek ? T(L"Son 7 gün", L"Last 7 days")
                        : std::to_wstring(t.wDay) + L" " + kMonths[t.wMonth - 1] +
                              L" " + kDays[t.wDayOfWeek],
         g_fonts->normal, RectF(left.X + 16, left.Y + 84, 230, 20), Rgb(kMuted));
    for (int i = 0; i < 7; i++) {
        float w = (left.Width - 28) / 7, x = left.X + 14 + i * w;
        float h = max(4.0f, 118.0f * days[i] / most);
        bool strong = g_usageWeek || i == 6;
        FillRound(g, RectF(x + 5, left.Y + 238 - h, w - 10, h), 7,
                  Rgb(strong ? kSolid : kWhite, strong ? 1 : 0.22f));
        Text(g, kShortDays[FromMinutes((today - 6 + i) * kDay).wDayOfWeek],
             i == 6 ? g_fonts->smallBold : g_fonts->small,
             RectF(x, left.Y + 244, w, 18), Rgb(i == 6 ? kWhite : kMuted),
             kCenter);
    }

    RectF right(kPad + 260 + kGap, kTop, kInner - 260 - kGap, kBody);
    Glass(g, right, 22);
    std::vector<std::pair<int, std::wstring>> list;
    for (const auto& [path, seconds] : apps) {
        if (seconds >= 5) {
            list.push_back({seconds, path});
        }
    }
    std::sort(list.rbegin(), list.rend());
    if (list.empty()) {
        Text(g, T(L"Kayıt yeni başladı, birazdan dolacak", L"Tracking just started, check back soon"), g_fonts->normal, right,
             Rgb(kMuted), kCenter);
        g_listMax = 0;
        return;
    }
    RectF view(right.X + 10, right.Y + 10, right.Width - 18, right.Height - 20);
    auto state = g.Save();
    g.SetClip(view, Gdiplus::CombineModeIntersect);
    for (size_t i = 0; i < list.size(); i++) {
        float y = view.Y + i * 46 - g_listScroll;
        if (y > view.GetBottom() || y < view.Y - 46) {
            continue;
        }
        if (auto* icon = Icon(list[i].second)) {
            Image(g, icon, RectF(view.X + 6, y + 8, 30, 30), 0);
        }
        Text(g, ProgramName(list[i].second), g_fonts->bold,
             RectF(view.X + 48, y + 5, view.Width - 160, 20), Rgb(kWhite));
        Text(g, DurationText(list[i].first), g_fonts->normal,
             RectF(view.GetRight() - 112, y + 5, 100, 20), Rgb(kMuted), kRight);
        Bar(g, RectF(view.X + 48, y + 30, view.Width - 62, 4),
            (double)list[i].first / list[0].first, kPurple);
    }
    g.Restore(state);
    ListScrollbar(g, view, list.size() * 46.0f);
}

void DrawSlider(Gdiplus::Graphics& g, RectF r, float part, int command) {
    Bar(g, RectF(r.X, r.Y + r.Height / 2 - 3, r.Width, 6), part, kSolid);
    float x = r.X + r.Width * std::clamp(part, 0.0f, 1.0f);
    float d = g_hover == command || g_press == command ? 20.0f : 17.0f;
    FillRound(g, RectF(x - d / 2, r.Y + (r.Height - d) / 2, d, d), d / 2,
              Rgb(kSolid));
    AddHit(r, command);
}

void DrawControls(Gdiplus::Graphics& g) {
    constexpr float leftW = 306;
    auto percent = [](int v) { return PercentText(v); };
    RectF sound(kPad, kTop, leftW, 122);
    Glass(g, sound, 22);
    RectF mute(sound.X + 12, sound.Y + 12, 34, 34);
    FillRound(g, mute, 17,
              Rgb(g_controls.muted ? kSolid : kWhite,
                  g_controls.muted ? 1
                  : g_hover == kCmdMute ? 0.28f
                                        : 0.15f));
    Text(g, g_controls.muted ? L"" : L"", g_fonts->icon, mute,
         Rgb(g_controls.muted ? kDark : kWhite), kCenter);
    AddHit(mute, kCmdMute);
    Text(g, T(L"Ses", L"Volume"), g_fonts->bold, RectF(sound.X + 56, sound.Y + 12, 100, 34),
         Rgb(kWhite));
    if (g_controls.volume >= 0) {
        Text(g, percent((int)(g_controls.volume * 100 + 0.5f)), g_fonts->normal,
             RectF(sound.GetRight() - 76, sound.Y + 12, 60, 34), Rgb(kMuted),
             kRight);
        DrawSlider(g, RectF(sound.X + 20, sound.Y + 54, leftW - 40, 26),
                   g_controls.volume, kCmdVolume);
    }
    Text(g, g_controls.speaker, g_fonts->small,
         RectF(sound.X + 20, sound.Y + 90, leftW - 40, 18), Rgb(kMuted));

    RectF light(kPad, sound.GetBottom() + kGap, leftW, 94);
    Glass(g, light, 22);
    Text(g, L"", g_fonts->icon, RectF(light.X + 12, light.Y + 10, 34, 34),
         Rgb(kWhite), kCenter);
    Text(g, T(L"Parlaklık", L"Brightness"), g_fonts->bold,
         RectF(light.X + 56, light.Y + 10, 120, 34), Rgb(kWhite));
    if (g_controls.brightness >= 0) {
        Text(g, percent(g_controls.brightness), g_fonts->normal,
             RectF(light.GetRight() - 76, light.Y + 10, 60, 34), Rgb(kMuted),
             kRight);
        DrawSlider(g, RectF(light.X + 20, light.Y + 52, leftW - 40, 26),
                   g_controls.brightness / 100.0f, kCmdBrightness);
    } else if (g_controlsRead) {
        Text(g, T(L"Bu ekranda ayarlanamıyor", L"Not adjustable on this display"), g_fonts->small,
             RectF(light.X + 20, light.Y + 54, leftW - 40, 20), Rgb(kMuted));
    }
    SYSTEM_POWER_STATUS power;
    if (GetSystemPowerStatus(&power) && power.BatteryLifePercent <= 100) {
        bool plugged = power.ACLineStatus == 1;
        DrawBattery(g, kPad + 8, light.GetBottom() + 22, power.BatteryLifePercent,
                    plugged);
        Text(g, percent(power.BatteryLifePercent) +
                    (plugged ? T(L", şarja takılı", L", charging") : T(L", pilde", L", on battery")),
             g_fonts->normal,
             RectF(kPad + 38, light.GetBottom() + 12, 200, 20), Rgb(kMuted));
    }

    struct Tile {
        PCWSTR icon;
        std::wstring text;
        int state;
        bool opens;
    } tiles[] = {
        {L"",
         g_controls.wifi == 1 && !g_controls.network.empty() ? g_controls.network
                                                              : L"Wi-Fi",
         g_controls.wifi, false},
        {L"", L"Bluetooth", g_controls.bluetooth, false},
        {L"", T(L"Gece ışığı", L"Night light"), g_controls.night, g_controls.night < 0},
        {L"", T(L"Canlı altyazı", L"Live captions"), 0, false},
        {L"", T(L"Uçak modu", L"Airplane mode"), 0, true},
        {L"", T(L"Enerji tasarrufu", L"Energy saver"), 0, true},
    };
    float x0 = kPad + leftW + kGap, w = (kInner - leftW - 3 * kGap) / 3,
          h = (kBody - kGap) / 2;
    for (int i = 0; i < 6; i++) {
        RectF r(x0 + i % 3 * (w + kGap), kTop + i / 3 * (h + kGap), w, h);
        bool on = tiles[i].state == 1, gone = tiles[i].state < 0 && !tiles[i].opens;
        bool hover = g_hover == kCmdToggle + i && !gone;
        if (on) {
            FillRound(g, r, 22, Rgb(kSolid, hover ? 0.88f : 1));
        } else {
            Glass(g, r, 22, hover);
        }
        auto ink = Rgb(on ? kDark : kWhite, gone ? 0.35f : 1);
        Text(g, tiles[i].icon, g_fonts->bigIcon,
             RectF(r.X, r.Y + 26, r.Width, 34), ink, kCenter);
        Text(g, tiles[i].text, g_fonts->bold,
             RectF(r.X + 8, r.Y + 72, r.Width - 16, 20), ink, kCenter);
        Text(g, tiles[i].opens ? T(L"Ayarı aç", L"Open settings")
                : i == kCaptions ? T(L"Aç veya kapat", L"Turn on or off")
                : gone           ? (g_controlsRead ? T(L"Bulunamadı", L"Not found") : L"…")
                : on             ? T(L"Açık", L"On")
                                 : T(L"Kapalı", L"Off"),
             g_fonts->small, RectF(r.X + 8, r.Y + 92, r.Width - 16, 16),
             on ? Rgb(kDark, 0.65f) : Rgb(kMuted, gone ? 0.35f : 1), kCenter);
        if (!gone) {
            AddHit(r, kCmdToggle + i);
        }
    }
}

std::wstring AgeText(Minutes when) {
    Minutes age = max<Minutes>(0, Now() - when);
    return age < 1         ? T(L"şimdi", L"now")
           : age < 60      ? std::to_wstring(age) + T(L" dk", L" min")
           : age < kDay    ? std::to_wstring(age / 60) + T(L" sa", L" h")
                           : std::to_wstring(age / kDay) + T(L" gün", L" d");
}

void DrawNotes(Gdiplus::Graphics& g) {
    RectF view(kPad, kTop, kInner, kBody);
    if (g_notes.empty()) {
        Glass(g, view, 22);
        Text(g, g_notesFailed  ? T(L"Windows bildirimleri okumaya izin vermedi", L"Windows did not allow reading notifications")
                : g_notesRead ? T(L"Yeni bildirim yok", L"No new notifications")
                              : T(L"Yükleniyor…", L"Loading…"),
             g_fonts->normal, view, Rgb(kMuted), kCenter);
        g_listMax = 0;
        return;
    }
    auto state = g.Save();
    g.SetClip(view, Gdiplus::CombineModeIntersect);
    float y = view.Y - g_listScroll;
    // Notifications of the same app stay together; ordered by the newest.
    std::vector<std::wstring> order;
    for (const Note& note : g_notes) {
        if (std::find(order.begin(), order.end(), note.app) == order.end()) {
            order.push_back(note.app);
        }
    }
    for (const auto& app : order) {
        Text(g, app, g_fonts->smallBold, RectF(view.X + 6, y, 400, 22),
             Rgb(kMuted));
        y += 24;
        for (size_t i = 0; i < g_notes.size(); i++) {
            const Note& note = g_notes[i];
            if (note.app != app) {
                continue;
            }
            RectF r(view.X, y, view.Width - 10, 58);
            y += 64;
            if (r.Y > view.GetBottom() || r.GetBottom() < view.Y) {
                continue;
            }
            Glass(g, r, 18, g_hover == kCmdNote + (int)i);
            if (auto* icon = Icon(note.path)) {
                Image(g, icon, RectF(r.X + 14, r.Y + 14, 30, 30), 0);
            }
            Text(g, note.title, g_fonts->bold,
                 RectF(r.X + 56, r.Y + 9, r.Width - 160, 20), Rgb(kWhite));
            Text(g, note.body, g_fonts->normal,
                 RectF(r.X + 56, r.Y + 30, r.Width - 110, 20), Rgb(kMuted));
            Text(g, AgeText(note.when), g_fonts->small,
                 RectF(r.GetRight() - 104, r.Y + 9, 60, 20), Rgb(kMuted), kRight);
            IconButton(g, RectF(r.GetRight() - 36, r.Y + 7, 24, 24), L"",
                       kCmdNoteX + (int)i);
            RectF visible;
            RectF::Intersect(visible, r, view);
            AddHit(visible, kCmdNote + (int)i);
        }
        y += 6;
    }
    g.Restore(state);
    ListScrollbar(g, view, y + g_listScroll - view.Y);
}

void DrawClips(Gdiplus::Graphics& g) {
    RectF view(kPad, kTop, kInner, kBody);
    if (g_clips.empty()) {
        Glass(g, view, 22);
        Text(g, g_clipsFailed ? T(L"Pano geçmişi okunamadı. Win+V ile açık mı bak.", L"Could not read clipboard history. Check that Win+V is on.")
                : g_clipsRead ? T(L"Pano geçmişi boş", L"Clipboard history is empty")
                              : T(L"Yükleniyor…", L"Loading…"),
             g_fonts->normal, view, Rgb(kMuted), kCenter);
        g_listMax = 0;
        return;
    }
    constexpr int columns = 3;
    constexpr float gap = 8, h = 86;
    float w = (kInner - 10 - (columns - 1) * gap) / columns;
    auto state = g.Save();
    g.SetClip(view, Gdiplus::CombineModeIntersect);
    for (size_t i = 0; i < g_clips.size(); i++) {
        const Clip& clip = g_clips[i];
        RectF r(view.X + i % columns * (w + gap),
                view.Y + i / columns * (h + gap) - g_listScroll, w, h);
        if (r.Y > view.GetBottom() || r.GetBottom() < view.Y) {
            continue;
        }
        bool remove = g_hover == kCmdClipX + (int)i;
        bool hover = remove || g_hover == kCmdClip + (int)i;
        Glass(g, r, 16, hover);
        if (clip.image) {
            float iw = (float)clip.image->GetWidth(),
                  ih = (float)clip.image->GetHeight();
            float scale = min((r.Width - 24) / iw, (h - 20) / ih);
            iw *= min(scale, 1.0f);
            ih *= min(scale, 1.0f);
            Image(g, clip.image.get(),
                  RectF(r.X + 12, r.Y + (h - ih) / 2, iw, ih), 6);
            Text(g, T(L"Resim", L"Image"), g_fonts->small,
                 RectF(r.X + 22 + iw, r.Y + 10, 60, 18), Rgb(kMuted));
        } else {
            Text(g, clip.text, g_fonts->normal,
                 RectF(r.X + 13, r.Y + 11, r.Width - 26, 50), Rgb(kWhite),
                 kParagraph);
        }
        Text(g, AgeText(clip.when), g_fonts->small,
             RectF(r.GetRight() - 92, r.GetBottom() - 22, 80, 16), Rgb(kMuted),
             kRight);
        RectF visible;
        if (hover) {
            RectF x(r.GetRight() - 25, r.Y + 6, 19, 19);
            FillRound(g, x, 10, Rgb(remove ? kRed : kSolid));
            Text(g, L"\uE711", g_fonts->tinyIcon, x, Rgb(kDark), kCenter);
            RectF::Intersect(visible, x, view);
            AddHit(visible, kCmdClipX + (int)i);
        }
        RectF::Intersect(visible, r, view);
        AddHit(visible, kCmdClip + (int)i);
    }
    g.Restore(state);
    ListScrollbar(g, view,
                  ((g_clips.size() + columns - 1) / columns) * (h + gap) - gap);
}

void DrawApps(Gdiplus::Graphics& g) {
    RectF view(kPad, kTop, kInner, kBody);
    if (g_picking) {
        Input(g, RectF(kPad, kTop, kInner - 90, 32), Field::AppSearch,
              T(L"Uygulama ara", L"Search apps"));
        Button(g, RectF(kOpenW - kPad - 80, kTop, 80, 32), T(L"Bitti", L"Done"), kCmdAppsDone,
               true, 16);
        view.Y += 42;
        view.Height -= 42;
    }
    auto apps = ShownApps();
    if (g_picking && apps.empty()) {
        Text(g, g_allApps.empty() ? T(L"Uygulamalar listeleniyor…", L"Listing apps…")
                                  : T(L"Bu adla uygulama bulunamadı", L"No app with this name"),
             g_fonts->normal, view, Rgb(kMuted), kCenter);
        g_listMax = 0;
        return;
    }
    constexpr int columns = 7;
    constexpr float gap = 8;
    float w = (kInner - 8 - (columns - 1) * gap) / columns;
    float h = g_picking ? 108 : (kBody - gap) / 2;
    size_t count = apps.size() + !g_picking;
    auto state = g.Save();
    g.SetClip(view, Gdiplus::CombineModeIntersect);
    for (size_t i = 0; i < count; i++) {
        RectF r(view.X + i % columns * (w + gap),
                view.Y + i / columns * (h + gap) - g_listScroll, w, h);
        if (r.Y > view.GetBottom() || r.GetBottom() < view.Y) {
            continue;
        }
        bool add = i == apps.size();
        int command = add ? kCmdAppsAdd : kCmdApp + (int)i;
        Glass(g, r, 20, g_hover == command);
        float iy = r.Y + (h - 84) / 2;
        if (add) {
            Text(g, L"", g_fonts->bigIcon, RectF(r.X, iy, w, 46),
                 Rgb(kWhite), kCenter);
        } else if (auto* icon = Icon(apps[i].path)) {
            Image(g, icon, RectF(r.X + (w - 44) / 2, iy + 2, 44, 44), 0);
        }
        Text(g, add ? T(L"Ekle", L"Add") : apps[i].name, g_fonts->smallBold,
             RectF(r.X + 6, iy + 54, w - 12, 30), Rgb(kWhite), kWrap);
        if (g_picking && std::find(g_apps.begin(), g_apps.end(), apps[i]) !=
                             g_apps.end()) {
            RectF check(r.GetRight() - 27, r.Y + 8, 19, 19);
            FillRound(g, check, 10, Rgb(kSolid));
            Text(g, L"", g_fonts->tinyIcon, check, Rgb(kDark), kCenter);
        }
        RectF visible;
        RectF::Intersect(visible, r, view);
        AddHit(visible, command);
    }
    g.Restore(state);
    ListScrollbar(g, view, ((count + columns - 1) / columns) * (h + gap) - gap);
}

void DrawSystem(Gdiplus::Graphics& g) {
    auto percent = [](int v) {
        return v < 0 ? std::wstring(L"–") : PercentText(v);
    };
    auto degrees = [](int v) {
        return v ? std::to_wstring(v) + L"°" : std::wstring(L"–");
    };
    struct Gauge {
        PCWSTR name;
        std::wstring value;
        double part;
        int color;
    };
    const Gauge gauges[] = {
        {T(L"İşlemci", L"CPU"), percent(g_now.cpu), g_now.cpu / 100.0, LoadColor(g_now.cpu)},
        {T(L"İşlemci ısısı", L"CPU temp"), degrees(g_now.cpuTemp), g_now.cpuTemp / 100.0,
         HeatColor(g_now.cpuTemp)},
        {L"RAM", percent(g_now.ram), g_now.ram / 100.0, LoadColor(g_now.ram)},
        {T(L"Ekran kartı", L"GPU"), percent(g_now.gpu), g_now.gpu / 100.0,
         LoadColor(g_now.gpu)},
        {T(L"Kart ısısı", L"GPU temp"), degrees(g_now.gpuTemp), g_now.gpuTemp / 100.0,
         HeatColor(g_now.gpuTemp)},
    };
    RectF top(kPad, kTop, kInner, 128);
    Glass(g, top, 22);
    float w = (kInner - 40) / 5;
    for (int i = 0; i < 5; i++) {
        const Gauge& gauge = gauges[i];
        float cx = kPad + 20 + w * i + w / 2;
        RectF ring(cx - 33, top.Y + 16, 66, 66);
        Ring(g, ring, 6, gauge.part, gauge.color);
        Text(g, gauge.value, g_fonts->bold, ring, Rgb(kWhite), kCenter);
        Text(g, gauge.name, g_fonts->small, RectF(cx - w / 2, top.Y + 96, w, 18),
             Rgb(kMuted), kCenter);
    }

    RectF disks(kPad, top.GetBottom() + kGap, kInner, kBody - 128 - kGap);
    Glass(g, disks, 22);
    Text(g, T(L"Diskler", L"Disks"), g_fonts->bold, RectF(disks.X + 18, disks.Y + 10, 120, 22),
         Rgb(kWhite));
    WCHAR memory[64];
    swprintf_s(memory, T(L"Bellek %.0f / %.0f GB", L"Memory %.0f / %.0f GB"), g_now.ramUsed, g_now.ramTotal);
    Text(g, memory, g_fonts->small,
         RectF(disks.GetRight() - 198, disks.Y + 10, 180, 22), Rgb(kMuted),
         kRight);
    float y = disks.Y + 38;
    for (const auto& [letter, part, freeGb] : g_now.drives) {
        if (y > disks.GetBottom() - 26) {
            break;
        }
        WCHAR text[48];
        swprintf_s(text, T(L"%.0f GB boş", L"%.0f GB free"), freeGb);
        Text(g, std::wstring(1, letter) + T(L" diski", L" drive"), g_fonts->normal,
             RectF(disks.X + 18, y, 120, 18), Rgb(kWhite));
        Text(g, text, g_fonts->small, RectF(disks.GetRight() - 138, y, 120, 18),
             Rgb(kMuted), kRight);
        Bar(g, RectF(disks.X + 18, y + 21, disks.Width - 36, 5), part,
            part > 0.9 ? kRed : kBlue);
        y += 34;
    }
}

void DrawAlert(Gdiplus::Graphics& g) {
    float x = (kOpenW - kAlertW) / 2;
    RectF bell(x + 14, 12, 32, 32);
    FillRound(g, bell, 16, Rgb(kWhite, 0.16f));
    Text(g, L"", g_fonts->icon, bell, Rgb(kOrange), kCenter);
    Text(g, g_alerts[0], g_fonts->bold, RectF(x + 56, 10, kAlertW - 236, 20),
         Rgb(kWhite));
    Text(g, ClockText(), g_fonts->small, RectF(x + 56, 29, 100, 16), Rgb(kMuted));
    Button(g, RectF(x + kAlertW - 172, 14, 92, 28), T(L"10 dk sonra", L"In 10 min"),
           kCmdAlertLater, false);
    Button(g, RectF(x + kAlertW - 74, 14, 60, 28), T(L"Tamam", L"OK"), kCmdAlertOk,
           true);
}

////////////////////////////////////////////////////////////////////////////////
// New tabs: clicks

void SubmitField() {
    if (g_field == Field::Reminder && !g_input.empty()) {
        Reminder reminder;
        Minutes now = Now();
        if (ParseReminder(g_input, now, g_chosenDay ? g_chosenDay : DayOf(now),
                          reminder)) {
            g_reminders.push_back(reminder);
            SaveReminders();
            g_input.clear();
            g_reminderError.clear();
        } else {
            g_reminderError = T(L"Saatini de yaz, örneğin: annemi ara 18:00", L"Add a time too, e.g. call mom 18:00");
        }
        Redraw();
    } else if (g_field == Field::City) {
        if (!g_input.empty()) {
            g_city = g_input;
            SaveText(L"city", g_city);
            g_weather = {};
            RefreshWeather(true);
        }
        LeaveField();
    } else if (g_field == Field::AppSearch) {
        auto apps = ShownApps();
        if (apps.size() == 1) {
            OnClick(kCmdApp);
        }
    } else {
        LeaveField();
    }
}

void OnChar(WCHAR c) {
    if (g_field == Field::None) {
        return;
    }
    g_reminderError.clear();
    if (c == L'\r') {
        SubmitField();
    } else if (c == 27) {
        LeaveField();
    } else if (c == 8) {
        if (!g_input.empty()) {
            g_input.pop_back();
        }
    } else if (c == 127) {  // Ctrl+Backspace
        g_input.clear();
    } else if (c == 22) {  // Ctrl+V
        if (OpenClipboard(g_hwnd)) {
            if (HANDLE data = GetClipboardData(CF_UNICODETEXT)) {
                if (auto* text = (PCWSTR)GlobalLock(data)) {
                    for (; *text && g_input.size() < 120; text++) {
                        g_input += *text < 32 ? L' ' : *text;
                    }
                    GlobalUnlock(data);
                }
            }
            CloseClipboard();
        }
    } else if (c >= 32 && g_input.size() < 120) {
        g_input += c;
    }
    g_listScroll = 0;
    Redraw();
}

// Returns true if the click belongs to one of these tabs.
bool OnPageClick(int hit) {
    auto in = [&](int base, size_t count) {
        return hit >= base && hit < base + (int)count;
    };
    if (in(kCmdField, 4)) {
        Field field = (Field)(hit - kCmdField);
        if (g_field != field) {
            FocusField(field);
        }
        return true;
    }
    if (hit == kCmdAlertOk || hit == kCmdAlertLater) {
        if (!g_alerts.empty()) {
            if (hit == kCmdAlertLater) {
                g_reminders.push_back({Now() + 10, g_alerts[0]});
                SaveReminders();
            }
            g_alerts.erase(g_alerts.begin());
        }
        g_keepOpenUntil = 0;
        UpdateLayout();
    } else if (in(kCmdDay, 42)) {
        g_chosenDay = g_firstCell + hit - kCmdDay;
        if (g_chosenDay < DayOf(Now())) {
            g_chosenDay = 0;  // A reminder cannot be set in the past.
        }
    } else if (in(kCmdReminderX, g_reminders.size())) {
        g_reminders.erase(g_reminders.begin() + (hit - kCmdReminderX));
        SaveReminders();
    } else if (hit == kCmdMonthBack || hit == kCmdMonthNext) {
        g_monthOffset += hit == kCmdMonthNext ? 1 : -1;
    } else if (hit == kCmdUsageDay || hit == kCmdUsageWeek) {
        g_usageWeek = hit == kCmdUsageWeek;
        g_listScroll = 0;
    } else if (hit == kCmdMute) {
        g_controls.muted = !g_controls.muted;
        g_dataWorker.Queue([muted = g_controls.muted] {
            if (auto volume = SpeakerVolume()) {
                volume->SetMute(muted, nullptr);
            }
        });
    } else if (in(kCmdToggle, 6)) {
        RunToggle(hit - kCmdToggle);
    } else if (hit == kCmdNotesClear) {
        std::vector<uint32_t> ids;
        for (const Note& note : g_notes) {
            ids.push_back(note.id);
        }
        RemoveNotes(ids);
    } else if (in(kCmdNoteX, g_notes.size())) {
        RemoveNotes({g_notes[hit - kCmdNoteX].id});
    } else if (in(kCmdNote, g_notes.size())) {
        OpenPath(g_notes[hit - kCmdNote].path);
        SetOpen(false);
    } else if (hit == kCmdClipsClear) {
        g_dataWorker.Queue([] {
            try {
                clips::Clipboard::ClearHistory();  // Pinned ones stay.
            } catch (const winrt::hresult_error&) {
            }
            OnUi([] { RefreshClips(); });
        });
    } else if (in(kCmdClipX, g_clips.size())) {
        auto at = g_clips.begin() + (hit - kCmdClipX);
        g_dataWorker.Queue([item = at->item] {
            try {
                clips::Clipboard::DeleteItemFromHistory(item);
            } catch (const winrt::hresult_error&) {
            }
        });
        g_clips.erase(at);
    } else if (in(kCmdClip, g_clips.size())) {
        PasteClip(g_clips[hit - kCmdClip]);
    } else if (hit == kCmdAppsAdd) {
        StartPicking();
    } else if (hit == kCmdAppsDone) {
        g_picking = false;
        g_listScroll = 0;
        LeaveField();
    } else if (hit >= kCmdApp && hit < kCmdApp + (int)ShownApps().size()) {
        App app = ShownApps()[hit - kCmdApp];
        if (!g_picking) {
            OpenPath(app.path);
            SetOpen(false);
        } else {
            auto it = std::find(g_apps.begin(), g_apps.end(), app);
            if (it == g_apps.end()) {
                g_apps.push_back(app);
            } else {
                g_apps.erase(it);
            }
            SaveApps();
        }
    } else {
        return false;
    }
    Redraw();
    return true;
}

void ShowAppMenu(int index) {
    std::wstring path = g_apps[index].path;
    HMENU menu = CreatePopupMenu();
    AppendMenuW(menu, MF_STRING, 1, T(L"Başa al", L"Move to front"));
    AppendMenuW(menu, MF_STRING, 2, T(L"Panelden çıkar (uygulama silinmez)", L"Remove from panel (the app is kept)"));
    POINT pt;
    GetCursorPos(&pt);
    g_menuOpen = true;
    SetForegroundWindow(g_hwnd);
    int command = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON, pt.x,
                                 pt.y, 0, g_hwnd, nullptr);
    g_menuOpen = false;
    DestroyMenu(menu);
    auto it = std::find_if(g_apps.begin(), g_apps.end(),
                           [&](const App& app) { return app.path == path; });
    if (command == 1) {
        std::rotate(g_apps.begin(), it, it + 1);
    } else if (command == 2) {
        g_apps.erase(it);
    }
    if (command) {
        SaveApps();
        Redraw();
    }
}
// An island stuck to the top edge: the top corners curve toward the screen.
void IslandPath(Gdiplus::GraphicsPath& path, float w, float h, float r) {
    float e = min(kEar, h / 3);
    path.AddArc(-2 * e, 0.0f, 2 * e, 2 * e, 270, 90);
    path.AddArc(0.0f, h - 2 * r, 2 * r, 2 * r, 180, -90);
    path.AddArc(w - 2 * r, h - 2 * r, 2 * r, 2 * r, 90, -90);
    path.AddArc(w, 0.0f, 2 * e, 2 * e, 180, 90);
    path.CloseFigure();
}

// Must be released before GDI+ shuts down, so it is not a static inside the
// function.
std::unique_ptr<Gdiplus::Bitmap> g_wallpaper;

// Like a blurred wallpaper: warm at the top left, navy toward the bottom.
void Wallpaper(Gdiplus::Graphics& g, float w) {
    auto& cache = g_wallpaper;
    if (!cache) {
        cache = std::make_unique<Gdiplus::Bitmap>(190, 100,
                                                  PixelFormat32bppPARGB);
        Gdiplus::Graphics c(cache.get());
        Gdiplus::LinearGradientBrush base(
            Gdiplus::PointF(0, -1), Gdiplus::PointF(0, 101),
            Gdiplus::Color(255, 0x3A, 0x33, 0x31),
            Gdiplus::Color(255, 0x24, 0x22, 0x2E));
        c.FillRectangle(&base, 0, 0, 190, 100);
        auto glow = [&](float x, float y, float rx, float ry, int rgb, BYTE a) {
            Gdiplus::GraphicsPath path;
            path.AddEllipse(x - rx, y - ry, rx * 2, ry * 2);
            Gdiplus::PathGradientBrush brush(&path);
            brush.SetCenterColor(Gdiplus::Color(a, (BYTE)(rgb >> 16),
                                                (BYTE)(rgb >> 8), (BYTE)rgb));
            Gdiplus::Color edge(0, (BYTE)(rgb >> 16), (BYTE)(rgb >> 8), (BYTE)rgb);
            int n = 1;
            brush.SetSurroundColors(&edge, &n);
            c.FillPath(&brush, &path);
        };
        glow(10, 20, 100, 80, 0x7A5A3C, 190);
        glow(165, 35, 90, 75, 0x6E6670, 170);
        glow(95, 0, 60, 45, 0x14110F, 170);
    }
    Image(g, cache.get(), RectF(0, 0, w, kMaxH), 0);
}

// Like the taskbar clock: grayscale smoothing without color fringes, glyphs
// fitted to the pixel grid, highest contrast. ClearType left blue-orange edges
// on small text.
void SetTextQuality(Gdiplus::Graphics& g) {
    g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
    g.SetTextContrast(0);
}

// The monitor the island is on. The main monitor or the mouse's monitor, by the
// setting.
HMONITOR g_monitor;

MONITORINFO CurrentMonitorInfo() {
    MONITORINFO mi{.cbSize = sizeof(mi)};
    if (!g_monitor || !GetMonitorInfoW(g_monitor, &mi)) {
        g_monitor = MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
        GetMonitorInfoW(g_monitor, &mi);
    }
    return mi;
}

float MonitorScale(HMONITOR monitor) {
    UINT dx = 96, dy = 96;
    if (FAILED(GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dx, &dy)) || !dx) {
        dx = 96;
    }
    return dx / 96.0f * g_settings.size;
}

// When the monitor scale changes, the drawing surface and thumbnails are
// rebuilt.
void ApplyScale(float scale) {
    if (scale == g_scale) {
        return;
    }
    g_scale = scale;
    g_surface.Create();
    g_icons.clear();
    for (const Item& item : g_items) {
        RequestThumb(item.path);
    }
}

void Render() {
    g_dirty = false;
    g_hits.clear();
    if (!g_surface.image) {
        return;
    }
    float w = (float)g_w.value, h = (float)max(2.0, g_h.value);
    // An even width keeps the centered island from jittering.
    int pixelW = min((int)ceil((w + 2 * kEar) * g_scale / 2) * 2, g_surface.width);
    int pixelH = min((int)ceil(h * g_scale), g_surface.height);
    w = pixelW / g_scale - 2 * kEar;

    {
        Gdiplus::Graphics g(g_surface.image.get());
        g.SetClip(Gdiplus::Rect(0, 0, pixelW, pixelH));
        g.Clear(Gdiplus::Color(0, 0, 0, 0));
        g.ScaleTransform(g_scale, g_scale);
        g.TranslateTransform(kEar, 0);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
        g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
        SetTextQuality(g);

        g_alpha = 1;
        float radius = min(h / 2 - 1, (float)(14 + 16 * g_fade));
        Gdiplus::GraphicsPath shape;
        IslandPath(shape, w, h, radius);
        Gdiplus::SolidBrush base(
            Rgb(g_settings.color >= 0 ? g_settings.color : 0x1F1C20));
        g.FillPath(&base, &shape);
        bool open = g_open || g_fade > 0;
        if (open && g_settings.color < 0) {
            // Filling leaves a soft edge, clipping does not; the paper is
            // clipped one pixel inside.
            auto state = g.Save();
            g.SetClip(&shape, Gdiplus::CombineModeIntersect);
            g_alpha = (float)g_fade;
            Wallpaper(g, w);
            g.Restore(state);
            g_alpha = 1;
        }
        Gdiplus::GraphicsPath edge;
        edge.AddArc(0.5f, h - 2 * radius - 0.5f, 2 * radius, 2 * radius, 180, -90);
        edge.AddArc(w - 2 * radius - 0.5f, h - 2 * radius - 0.5f, 2 * radius,
                    2 * radius, 90, -90);
        Gdiplus::Pen border(Rgb(kWhite, 0.22f), 1);
        g.DrawPath(&border, &edge);

        double fade = g_fade;
        if (fade < 0.5) {
            g_alpha = (float)(1 - fade * 2);
            DrawClosed(g, w, (float)min<double>(h, kClosedH));
        } else {
            g_alpha = (float)(fade * 2 - 1);
            g.SetClip(&shape, Gdiplus::CombineModeIntersect);
            g.TranslateTransform((w - kOpenW) / 2, 0);
            if (!g_alerts.empty()) {
                DrawAlert(g);
            } else {
                g_notesCount = g_notes.size();
                g_clipsCount = g_clips.size();
                DrawHeader(g);
                if (g_dropHover) {
                    DrawDropZones(g);
                } else {
                    static void (*const pages[])(Gdiplus::Graphics&) = {
                        DrawFiles,    DrawApps,  DrawCalendar, DrawUsage,
                        DrawControls, DrawNotes, DrawClips,    DrawMusic,
                        DrawSystem};
                    pages[(int)g_tab](g);
                }
            }
        }
        g_alpha = 1;
    }

    MONITORINFO mi = CurrentMonitorInfo();
    POINT position{(mi.rcMonitor.left + mi.rcMonitor.right - pixelW) / 2,
                   mi.rcMonitor.top};
    POINT source{0, 0};
    SIZE size{pixelW, pixelH};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, g_settings.opacity, AC_SRC_ALPHA};
    GdiFlush();
    UpdateLayeredWindow(g_hwnd, nullptr, &position, &size, g_surface.dc, &source,
                        0, &blend, ULW_ALPHA);
}

// Advances one frame; returns true while anything still moves.
bool Animate() {
    LARGE_INTEGER now, frequency;
    QueryPerformanceCounter(&now);
    QueryPerformanceFrequency(&frequency);
    double dt = min(0.04, (double)(now.QuadPart - g_lastFrame.QuadPart) /
                              frequency.QuadPart);
    g_lastFrame = now;
    double fadeTarget = g_open ? 1 : 0;
    bool moving = g_w.value != g_w.target || g_h.value != g_h.target ||
                  g_fade != fadeTarget;
    if (!moving) {
        return false;
    }
    if (!g_settings.animations) {
        g_w.value = g_w.target;
        g_h.value = g_h.target;
        g_w.velocity = g_h.velocity = 0;
        g_fade = fadeTarget;
        Redraw();
        return true;
    }
    double response = g_open ? 0.36 : 0.30, damping = g_open ? 0.80 : 1.0;
    // Small steps keep the spring stable even at low frame rates.
    for (int i = 0; i < 8; i++) {
        g_w.Step(dt / 8, response, damping);
        g_h.Step(dt / 8, response, damping);
    }
    double step = dt / (g_open ? 0.24 : 0.16);
    g_fade = g_open ? min(1.0, g_fade + step) : max(0.0, g_fade - step);
    Redraw();
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// Drag and drop

ComPtr<IDataObject> CreateFileDataObject(
    const std::vector<std::wstring>& paths) {
    std::vector<PIDLIST_ABSOLUTE> pidls;
    for (const std::wstring& path : paths) {
        PIDLIST_ABSOLUTE pidl = nullptr;
        if (SUCCEEDED(
                SHParseDisplayName(path.c_str(), nullptr, &pidl, 0, nullptr))) {
            pidls.push_back(pidl);
        }
    }
    ComPtr<IDataObject> data;
    ComPtr<IShellItemArray> array;
    if (!pidls.empty() &&
        SUCCEEDED(SHCreateShellItemArrayFromIDLists(
            (UINT)pidls.size(), (PCIDLIST_ABSOLUTE_ARRAY)pidls.data(),
            &array))) {
        array->BindToHandler(nullptr, BHID_DataObject, IID_PPV_ARGS(&data));
    }
    for (auto pidl : pidls) {
        CoTaskMemFree(pidl);
    }
    return data;
}

class DropTarget : public IDropTarget {
   public:
    DropTarget() {
        CoCreateInstance(CLSID_DragDropHelper, nullptr, CLSCTX_INPROC_SERVER,
                         IID_PPV_ARGS(&helper));
    }
    virtual ~DropTarget() = default;

    STDMETHODIMP QueryInterface(REFIID riid, void** object) override {
        if (riid == IID_IUnknown || riid == IID_IDropTarget) {
            *object = static_cast<IDropTarget*>(this);
            AddRef();
            return S_OK;
        }
        *object = nullptr;
        return E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return ++refs; }
    STDMETHODIMP_(ULONG) Release() override {
        ULONG count = --refs;
        if (!count) {
            delete this;
        }
        return count;
    }

    STDMETHODIMP DragEnter(IDataObject* data,
                           DWORD,
                           POINTL pt,
                           DWORD* effect) override {
        FORMATETC format{CF_HDROP, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
        accept = !g_draggingOut && data->QueryGetData(&format) == S_OK;
        *effect = Choose(*effect);
        if (accept) {
            g_dropHover = true;
            g_dropZone = 0;
            g_tab = Tab::Files;
            SetOpen(true);
            UpdateLayout();
        }
        if (helper) {
            POINT p{pt.x, pt.y};
            helper->DragEnter(g_hwnd, data, &p, *effect);
        }
        return S_OK;
    }
    STDMETHODIMP DragOver(DWORD, POINTL pt, DWORD* effect) override {
        *effect = Choose(*effect);
        if (accept) {
            int zone = ZoneAt(pt);
            if (zone != g_dropZone) {
                g_dropZone = zone;
                Redraw();
            }
        }
        if (helper) {
            POINT p{pt.x, pt.y};
            helper->DragOver(&p, *effect);
        }
        return S_OK;
    }
    STDMETHODIMP DragLeave() override {
        EndHover();
        if (helper) {
            helper->DragLeave();
        }
        return S_OK;
    }
    STDMETHODIMP Drop(IDataObject* data,
                      DWORD,
                      POINTL pt,
                      DWORD* effect) override {
        *effect = Choose(*effect);
        if (helper) {
            POINT p{pt.x, pt.y};
            helper->Drop(data, &p, *effect);
        }
        FORMATETC format{CF_HDROP, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
        STGMEDIUM medium{};
        if (accept && SUCCEEDED(data->GetData(&format, &medium))) {
            int zone = ZoneAt(pt), added;
            auto paths = AddFromHdrop((HDROP)medium.hGlobal, &added);
            ReleaseStgMedium(&medium);
            g_status = added ? std::to_wstring(added) + T(L" dosya eklendi", L" files added")
                             : T(L"Bu dosyalar zaten rafta", L"These files are already on the shelf");
            if (zone == 1) {
                StartJob(Job::PdfEach, paths);
            } else if (zone == 2) {
                StartJob(Job::PdfOne, paths);
            }
        }
        EndHover();
        g_keepOpenUntil = GetTickCount64() + 1800;
        return S_OK;
    }

   private:
    // "Move" is never reported: the source program could then delete the
    // original file.
    DWORD Choose(DWORD allowed) {
        if (!accept) {
            return DROPEFFECT_NONE;
        }
        return allowed & DROPEFFECT_COPY ? DROPEFFECT_COPY
                                         : allowed & DROPEFFECT_LINK;
    }
    static int ZoneAt(POINTL pt) {
        RECT r;
        GetWindowRect(g_hwnd, &r);
        float x = ((float)pt.x - (float)(r.left + r.right) / 2) / g_scale +
                  kOpenW / 2;
        float w = (kOpenW - 2 * kPad) / 3;
        return std::clamp((int)((x - kPad) / w), 0, 2);
    }
    void EndHover() {
        g_dropHover = false;
        g_keepOpenUntil = GetTickCount64() + g_settings.closeDelayMs;
        UpdateLayout();
    }

    std::atomic<ULONG> refs = 1;
    bool accept = false;
    ComPtr<IDropTargetHelper> helper;
};

void DragOut(int tile) {
    std::vector<std::wstring> paths = {g_items[tile].path};
    if (g_items[tile].selected) {
        paths = Targets();
    }
    auto data = CreateFileDataObject(paths);
    if (!data) {
        g_status = T(L"Dosya bulunamadı", L"File not found");
        Redraw();
        return;
    }
    g_draggingOut = true;
    DWORD effect = 0;
    // "Move" is not offered; the original file always stays in place.
    SHDoDragDrop(g_hwnd, data.Get(), nullptr, DROPEFFECT_COPY | DROPEFFECT_LINK,
                 &effect);
    g_draggingOut = false;
    g_keepOpenUntil = GetTickCount64() + g_settings.closeDelayMs;
}

////////////////////////////////////////////////////////////////////////////////
// Commands

void OpenPath(const std::wstring& path) {
    if ((INT_PTR)ShellExecuteW(g_hwnd, nullptr, path.c_str(), nullptr, nullptr,
                               SW_SHOWNORMAL) <= 32) {
        g_status = T(L"Dosya açılamadı", L"Could not open the file");
    }
}

void RemoveItems(const std::vector<std::wstring>& paths) {
    std::erase_if(g_items, [&](const Item& item) {
        return std::find(paths.begin(), paths.end(), item.path) != paths.end();
    });
    g_status = T(L"Raftan çıkarıldı, dosya silinmedi", L"Removed from shelf, the file was kept");
    ItemsChanged(false);
}

void RunCommand(int command, const std::vector<std::wstring>& paths) {
    switch (command) {
        case kCmdOpen:
            OpenPath(paths.at(0));
            break;
        case kCmdShow: {
            PIDLIST_ABSOLUTE pidl = nullptr;
            if (SUCCEEDED(SHParseDisplayName(paths.at(0).c_str(), nullptr,
                                             &pidl, 0, nullptr))) {
                SHOpenFolderAndSelectItems(pidl, 0, nullptr, 0);
                CoTaskMemFree(pidl);
            } else {
                g_status = T(L"Dosya bulunamadı", L"File not found");
            }
            break;
        }
        case kCmdCopy: {
            auto data = CreateFileDataObject(paths);
            if (data && SUCCEEDED(OleSetClipboard(data.Get()))) {
                OleFlushClipboard();
                g_status = T(L"Kopyalandı, istediğin yere yapıştır", L"Copied, paste it anywhere");
            } else {
                g_status = T(L"Kopyalanamadı", L"Could not copy");
            }
            break;
        }
        case kCmdCopyPath: {
            std::wstring text;
            for (const std::wstring& path : paths) {
                text += (text.empty() ? L"" : L"\r\n") + path;
            }
            CopyText(text);
            break;
        }
        case kCmdRemove:
            RemoveItems(paths);
            break;
        case kCmdPaste:
            PasteFromClipboard();
            break;
        case kCmdClear:
            g_items.clear();
            g_status = T(L"Raf boşaltıldı, dosyalar silinmedi", L"Shelf cleared, the files were kept");
            ItemsChanged(false);
            break;
        case kCmdPrevious:
        case kCmdPlayPause:
        case kCmdNext:
            g_mediaCommand = command;
            g_sampler.Wake();
            break;
        default:
            if (command >= 0 && command <= (int)Job::Zip) {
                StartJob((Job)command, paths);
            }
            break;
    }
    Redraw();
}

void ShowTileMenu(int tile) {
    std::vector<std::wstring> paths = {g_items[tile].path};
    HMENU menu = CreatePopupMenu();
    AppendMenuW(menu, MF_STRING, kCmdOpen, T(L"Aç", L"Open"));
    AppendMenuW(menu, MF_STRING, kCmdShow, T(L"Klasörde göster", L"Show in folder"));
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, kCmdCopy, T(L"Kopyala", L"Copy"));
    AppendMenuW(menu, MF_STRING, kCmdCopyPath, T(L"Yolu kopyala", L"Copy path"));
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, kCmdRemove, T(L"Raftan çıkar (dosya silinmez)", L"Remove from shelf (the file is kept)"));
    POINT pt;
    GetCursorPos(&pt);
    g_menuOpen = true;
    SetForegroundWindow(g_hwnd);
    int command = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON, pt.x,
                                 pt.y, 0, g_hwnd, nullptr);
    g_menuOpen = false;
    DestroyMenu(menu);
    g_keepOpenUntil = GetTickCount64() + g_settings.closeDelayMs;
    if (command) {
        RunCommand(command, paths);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Window

// The desktop and the task view cover the screen but are not fullscreen apps.
bool IsShellSurface(HWND hwnd) {
    WCHAR cls[64] = L"";
    GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
    return !wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW") ||
           !wcscmp(cls, L"XamlExplorerHostIslandWindow");
}

bool IsFullscreen(HWND fg) {
    if (IsShellSurface(fg)) {
        return false;
    }
    // With the taskbar hidden a maximized window also covers the screen.
    // Maximized windows without a title bar (Chrome, ChatGPT, VS Code) still
    // have a sizing frame; real fullscreen windows do not.
    if (IsZoomed(fg) &&
        (GetWindowLongW(fg, GWL_STYLE) & (WS_CAPTION | WS_THICKFRAME))) {
        return false;
    }
    MONITORINFO mi = CurrentMonitorInfo();
    RECT r;
    return GetWindowRect(fg, &r) && r.left <= mi.rcMonitor.left &&
           r.top <= mi.rcMonitor.top && r.right >= mi.rcMonitor.right &&
           r.bottom >= mi.rcMonitor.bottom;
}

struct UnderIsland {
    POINT point;
    HWND found;
};

BOOL CALLBACK FindUnderIsland(HWND hwnd, LPARAM param) {
    auto& search = *(UnderIsland*)param;
    RECT r;
    // Overlays and the island itself are tool windows.
    if (!IsWindowVisible(hwnd) || IsIconic(hwnd) ||
        !GetWindowRect(hwnd, &r) || !PtInRect(&r, search.point)) {
        return TRUE;
    }
    bool shell = IsShellSurface(hwnd);
    if (!shell &&
        (GetWindowLongW(hwnd, GWL_EXSTYLE) &
         (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT))) {
        return TRUE;
    }
    DWORD cloaked = 0;
    DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
    if (cloaked) {
        return TRUE;
    }
    search.found = shell ? nullptr : hwnd;
    return FALSE;
}

// The window at the top center of a monitor, where the island sits. It need not
// be the focused one: a maximized window stays under the island while the user
// works on another monitor or in a small window.
HWND WindowUnderIsland(const RECT& monitor) {
    UnderIsland search{
        {(monitor.left + monitor.right) / 2, monitor.top + 1}, nullptr};
    RECT r;
    HWND fg = GetForegroundWindow();
    if (fg && !IsShellSurface(fg) && GetWindowRect(fg, &r) &&
        PtInRect(&r, search.point)) {
        return fg;
    }
    EnumWindows(FindUnderIsland, (LPARAM)&search);
    return search.found;
}

bool IsCursorInside() {
    POINT pt;
    RECT r;
    return GetCursorPos(&pt) && GetWindowRect(g_hwnd, &r) && PtInRect(&r, pt);
}

// With "every monitor" on, copies that show only the closed view sit on top of
// the other monitors. They pass clicks through: when the mouse moves to that
// monitor the real island moves there and the copy hides.
constexpr WCHAR kMirrorClass[] = L"DosyaRafiAyna_" WH_MOD_ID;

struct Mirror {
    HMONITOR monitor;
    HWND hwnd;
};
std::vector<Mirror> g_mirrors;

void DestroyMirrors() {
    for (const Mirror& m : g_mirrors) {
        DestroyWindow(m.hwnd);
    }
    g_mirrors.clear();
}

void RenderMirror(const Mirror& m) {
    MONITORINFO mi{.cbSize = sizeof(mi)};
    if (!GetMonitorInfoW(m.monitor, &mi)) {
        return;
    }
    // If a window covers the whole screen (game, video), the copy hides.
    HWND fg = WindowUnderIsland(mi.rcMonitor);
    RECT fr;
    bool full = fg && GetWindowRect(fg, &fr) && fr.left <= mi.rcMonitor.left &&
                fr.top <= mi.rcMonitor.top && fr.right >= mi.rcMonitor.right &&
                fr.bottom >= mi.rcMonitor.bottom && !IsZoomed(fg);
    if (full && g_settings.hideInFullscreen) {
        ShowWindow(m.hwnd, SW_HIDE);
        return;
    }
    // With a fullscreen or maximized window the copy shrinks too.
    bool mainMini = g_mini;
    g_mini = full || (fg && g_settings.hideOnMaximized && IsZoomed(fg));
    float scale = MonitorScale(m.monitor);
    float w = ClosedWidth(), h = g_mini ? kMiniH : kClosedH;
    int pixelW = (int)ceil((w + 2 * kEar) * scale / 2) * 2;
    int pixelH = (int)ceil(h * scale);
    w = pixelW / scale - 2 * kEar;

    BITMAPINFO info{};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), pixelW, -pixelH, 1, 32, BI_RGB};
    HDC dc = CreateCompatibleDC(nullptr);
    void* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bitmap) {
        DeleteDC(dc);
        g_mini = mainMini;
        return;
    }
    HGDIOBJ old = SelectObject(dc, bitmap);
    {
        Gdiplus::Bitmap image(pixelW, pixelH, pixelW * 4, PixelFormat32bppPARGB,
                              (BYTE*)bits);
        Gdiplus::Graphics g(&image);
        g.Clear(Gdiplus::Color(0, 0, 0, 0));
        g.ScaleTransform(scale, scale);
        g.TranslateTransform(kEar, 0);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
        SetTextQuality(g);
        g_alpha = 1;
        float radius = min(h / 2 - 1, 14.0f);
        Gdiplus::GraphicsPath shape;
        IslandPath(shape, w, h, radius);
        Gdiplus::SolidBrush base(
            Rgb(g_settings.color >= 0 ? g_settings.color : 0x1F1C20));
        g.FillPath(&base, &shape);
        Gdiplus::GraphicsPath edge;
        edge.AddArc(0.5f, h - 2 * radius - 0.5f, 2 * radius, 2 * radius, 180, -90);
        edge.AddArc(w - 2 * radius - 0.5f, h - 2 * radius - 0.5f, 2 * radius,
                    2 * radius, 90, -90);
        Gdiplus::Pen border(Rgb(kWhite, 0.22f), 1);
        g.DrawPath(&border, &edge);
        DrawClosed(g, w, h);
    }
    POINT position{(mi.rcMonitor.left + mi.rcMonitor.right - pixelW) / 2,
                   mi.rcMonitor.top};
    POINT source{0, 0};
    SIZE size{pixelW, pixelH};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, g_settings.opacity, AC_SRC_ALPHA};
    GdiFlush();
    UpdateLayeredWindow(m.hwnd, nullptr, &position, &size, dc, &source, 0,
                        &blend, ULW_ALPHA);
    SetWindowPos(m.hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    g_mini = mainMini;
    SelectObject(dc, old);
    DeleteObject(bitmap);
    DeleteDC(dc);
}

BOOL CALLBACK CollectMonitor(HMONITOR monitor, HDC, LPRECT, LPARAM list) {
    ((std::vector<HMONITOR>*)list)->push_back(monitor);
    return TRUE;
}

// Adds, removes and redraws the copies to match the monitors.
void UpdateMirrors() {
    std::vector<HMONITOR> wanted;
    if (g_settings.allScreens) {
        std::vector<HMONITOR> all;
        EnumDisplayMonitors(nullptr, nullptr, CollectMonitor, (LPARAM)&all);
        for (HMONITOR monitor : all) {
            if (monitor != g_monitor) {
                wanted.push_back(monitor);
            }
        }
    }
    for (auto it = g_mirrors.begin(); it != g_mirrors.end();) {
        if (std::find(wanted.begin(), wanted.end(), it->monitor) == wanted.end()) {
            DestroyWindow(it->hwnd);
            it = g_mirrors.erase(it);
        } else {
            ++it;
        }
    }
    for (HMONITOR monitor : wanted) {
        auto it = std::find_if(g_mirrors.begin(), g_mirrors.end(),
                               [&](const Mirror& m) { return m.monitor == monitor; });
        if (it == g_mirrors.end()) {
            static bool registered;
            if (!registered) {
                WNDCLASSEXW wc{.cbSize = sizeof(wc)};
                wc.lpfnWndProc = DefWindowProcW;
                wc.hInstance = GetModuleHandleW(nullptr);
                wc.lpszClassName = kMirrorClass;
                registered = RegisterClassExW(&wc) != 0;
            }
            HWND hwnd = CreateWindowExW(
                WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW |
                    WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
                kMirrorClass, L"Dosya Rafı", WS_POPUP, 0, 0, 10, 10, nullptr,
                nullptr, GetModuleHandleW(nullptr), nullptr);
            if (!hwnd) {
                continue;
            }
            g_mirrors.push_back({monitor, hwnd});
            it = g_mirrors.end() - 1;
        }
        RenderMirror(*it);
    }
}


// While closed, the island picks its monitor by the setting; while open it
// stays put.
void ChooseMonitor() {
    if (g_open || g_dropHover || g_draggingOut || g_menuOpen) {
        return;
    }
    HMONITOR target = MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
    POINT pt;
    if (g_settings.followCursor && GetCursorPos(&pt)) {
        target = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    }
    if (target != g_monitor) {
        g_monitor = target;
        ApplyScale(MonitorScale(target));
        UpdateLayout();
        UpdateMirrors();
    }
}

// Opening waits until the mouse has come to rest on the island; just passing
// over it on the way somewhere else does not open it.
POINT g_hoverFrom;

void WaitForHover() {
    GetCursorPos(&g_hoverFrom);
    SetTimer(g_hwnd, kHoverTimer, g_settings.openDelayMs, nullptr);
}

// A small tremble of the hand does not count as moving.
bool HoverMoved() {
    POINT pt;
    return GetCursorPos(&pt) &&
           hypotf((float)(pt.x - g_hoverFrom.x),
                  (float)(pt.y - g_hoverFrom.y)) > 6 * g_scale;
}

void OnTick() {
    ULONGLONG now = GetTickCount64();
    // If the island moves under the cursor by itself (monitor change, growing
    // from the small clock) Windows sends no mouse move; hover is caught here
    // too.
    if (!g_open && !g_mouseTracked && IsCursorInside()) {
        TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, g_hwnd, 0};
        g_mouseTracked = TrackMouseEvent(&track);
        BringToFront();
        WaitForHover();
    }
    static ULONGLONG refreshed, mirrored;
    ChooseMonitor();
    if (now - mirrored >= 1000) {
        mirrored = now;
        UpdateMirrors();
    }
    CountUsage();
    CheckAlerts();
    if (g_open && now - refreshed > 2000) {
        refreshed = now;
        RefreshTab();
    }
    if (g_field != Field::None) {
        Redraw();  // Blinking caret
    }
    HWND fg = GetForegroundWindow();
    static HWND lastFg;
    if (fg != lastFg) {
        // A newly focused window may be topmost; the island must not stay under
        // it.
        lastFg = fg;
        if (fg != g_hwnd) {
            BringToFront();
        }
    }
    // Over a fullscreen window the small clock grows when the mouse reaches the
    // top center (like the Mac menu bar) and shrinks again after the mouse
    // leaves and the island closes.
    static bool peek, wasAtTop;
    {
        MONITORINFO mi = CurrentMonitorInfo();
        POINT pt;
        bool atTop = GetCursorPos(&pt) && pt.y <= mi.rcMonitor.top + 2 &&
                     abs(pt.x - (mi.rcMonitor.left + mi.rcMonitor.right) / 2) <
                         ClosedWidth() / 2 * g_scale;
        // Two checks in a row: touching the edge for a moment is not enough.
        peek = (atTop && wasAtTop) || (peek && (g_open || IsCursorInside()));
        wasAtTop = atTop;
    }
    if (fg != g_hwnd) {
        HWND under = WindowUnderIsland(CurrentMonitorInfo().rcMonitor);
        bool full = under && IsFullscreen(under);
        bool covered =
            full || (under && g_settings.hideOnMaximized && IsZoomed(under));
        // With a window covering the screen the island does not hide; it
        // shrinks to the clock and still drops down for notifications.
        bool mini = covered && !peek && !g_dropHover && !g_draggingOut;
        if (mini != g_mini) {
            g_mini = mini;
            if (mini) {
                SetOpen(false);
            }
            UpdateLayout();
        }
        bool away = g_settings.hideInFullscreen && mini && !g_open &&
                    g_alerts.empty() && full;
        if (away == (IsWindowVisible(g_hwnd) != FALSE)) {
            ShowWindow(g_hwnd, away ? SW_HIDE : SW_SHOWNOACTIVATE);
        }
    }
    if (g_flashUntil && now >= g_flashUntil) {
        g_flashUntil = 0;
        UpdateLayout();
    }
    if (g_jobsPending && now - g_jobStart > 5 * 60 * 1000) {
        // Office may be stuck on an invisible window.
        CoCancelCall(g_jobWorker.threadId, 0);
        g_jobStart = now;
    }
    SYSTEMTIME t;
    GetLocalTime(&t);
    if (t.wMinute != g_minute) {
        g_minute = t.wMinute;
        Redraw();
    }
    if (g_open) {
        if (IsCursorInside() || g_dropHover || g_draggingOut || g_menuOpen ||
            !g_alerts.empty() || g_press == kCmdVolume ||
            g_press == kCmdBrightness ||
            (g_field != Field::None && fg == g_hwnd)) {
            g_keepOpenUntil =
                max(g_keepOpenUntil, now + g_settings.closeDelayMs);
        } else if (now >= g_keepOpenUntil) {
            SetOpen(false);
        }
    }
}

int HitTest(LPARAM lParam) {
    float x = GET_X_LPARAM(lParam) / g_scale - kEar -
              (float)(g_w.value - kOpenW) / 2;
    float y = GET_Y_LPARAM(lParam) / g_scale;
    for (const Hit& hit : g_hits) {
        if (hit.rect.Contains(x, y)) {
            return hit.command;
        }
    }
    return 0;
}

int TileOf(int hit) {
    int tile = hit >= kCmdTileX ? hit - kCmdTileX
               : hit >= kCmdTile ? hit - kCmdTile
                                 : -1;
    return tile < (int)g_items.size() ? tile : -1;
}

// Brings the held slider to the mouse position.
void DragSlider(LPARAM lParam) {
    float x = GET_X_LPARAM(lParam) / g_scale - kEar -
              (float)(g_w.value - kOpenW) / 2;
    for (const Hit& hit : g_hits) {
        if (hit.command == g_press) {
            SetSlider(g_press, (x - hit.rect.X) / hit.rect.Width);
            return;
        }
    }
}

void OnClick(int hit) {
    if (hit >= kCmdTab && hit < kCmdTab + 9) {
        SetTab((Tab)(hit - kCmdTab));
        return;
    }
    if (OnPageClick(hit)) {
        return;
    }
    int tile = TileOf(hit);
    if (tile >= 0) {
        if (hit >= kCmdTileX) {
            RemoveItems({g_items[tile].path});
        } else {
            g_items[tile].selected = !g_items[tile].selected;
            g_status.clear();
            UpdateLayout();
        }
        return;
    }
    for (const Chip& chip : g_chips) {
        if (g_tab == Tab::Files && hit == kCmdChip + chip.command) {
            int command = chip.command;
            RunCommand(command, Targets());
            return;
        }
    }
    if (hit) {
        RunCommand(hit, {});
    }
}

void ApplyHotkey() {
    UnregisterHotKey(g_hwnd, kHotkeyId);
    if (g_settings.hotkey &&
        !RegisterHotKey(g_hwnd, kHotkeyId,
                        MOD_CONTROL | MOD_SHIFT | MOD_NOREPEAT, VK_SPACE)) {
        Wh_Log(L"The shortcut is used by another program");
    }
}

void LoadSettings() {
    g_settings.hotkey = Wh_GetIntSetting(L"hotkey") != 0;
    g_settings.openDelayMs =
        std::clamp(Wh_GetIntSetting(L"openDelayMs"), 10, 5000);
    g_settings.closeDelayMs =
        std::clamp(Wh_GetIntSetting(L"closeDelayMs"), 100, 60000);
    g_settings.jpegQuality =
        std::clamp(Wh_GetIntSetting(L"jpegQuality"), 1, 100);
    PCWSTR language = Wh_GetStringSetting(L"language");
    g_english = !wcscmp(language, L"en")   ? true
                : !wcscmp(language, L"tr") ? false
                                           : PRIMARYLANGID(GetUserDefaultUILanguage()) !=
                                                 LANG_TURKISH;
    Wh_FreeStringSetting(language);
    g_settings.hideOnMaximized = Wh_GetIntSetting(L"hideOnMaximized") != 0;
    g_settings.allScreens = Wh_GetIntSetting(L"allScreens") != 0;
    g_settings.followCursor = Wh_GetIntSetting(L"followCursor") != 0;
    g_settings.size =
        std::clamp(Wh_GetIntSetting(L"island.size"), 80, 150) / 100.0f;
    g_settings.color = ReadColorSetting(L"island.color");
    g_settings.opacity =
        (BYTE)(std::clamp(Wh_GetIntSetting(L"island.opacity"), 40, 100) * 255 /
               100);
    g_settings.animations = Wh_GetIntSetting(L"island.animations") != 0;
    g_settings.clock12 = Wh_GetIntSetting(L"island.clock12") != 0;
    g_settings.hideInFullscreen =
        Wh_GetIntSetting(L"island.hideInFullscreen") != 0;
    // Reads the dropdown list settings in order; the same value is never taken
    // twice.
    auto readList = [](PCWSTR format, std::initializer_list<PCWSTR> names) {
        std::vector<int> list;
        for (int i = 0; i < 30; i++) {
            PCWSTR value = Wh_GetStringSetting(format, i);
            int at = 0;
            for (PCWSTR name : names) {
                if (!wcscmp(value, name) &&
                    std::find(list.begin(), list.end(), at) == list.end()) {
                    list.push_back(at);
                }
                at++;
            }
            bool empty = !*value;
            Wh_FreeStringSetting(value);
            if (empty) {
                break;
            }
        }
        return list;
    };
    g_settings.closedItems =
        readList(L"closedItems[%d].item",
                 {L"clock", L"date", L"battery", L"cpu", L"heat", L"gpu", L"ram"});
    g_settings.tools = readList(L"tools[%d].tool",
                                {L"pdf", L"merge", L"word", L"text", L"split",
                                 L"rotate", L"shrink", L"zip"});
    PCWSTR sort = Wh_GetStringSetting(L"sortFiles");
    g_settings.sortFiles = !wcscmp(sort, L"name")   ? 1
                           : !wcscmp(sort, L"date") ? 2
                           : !wcscmp(sort, L"type") ? 3
                                                    : 0;
    Wh_FreeStringSetting(sort);
    SortItems();

    static const PCWSTR names[] = {L"files", L"apps",  L"calendar",
                                   L"usage", L"controls", L"notes",
                                   L"clips", L"music", L"system"};
    g_tabs.clear();
    for (int i = 0; i < 20; i++) {
        PCWSTR value = Wh_GetStringSetting(L"tabs[%d].tab", i);
        for (int t = 0; t < 9; t++) {
            if (!wcscmp(value, names[t]) &&
                std::find(g_tabs.begin(), g_tabs.end(), (Tab)t) == g_tabs.end()) {
                g_tabs.push_back((Tab)t);
            }
        }
        bool empty = !*value;
        Wh_FreeStringSetting(value);
        if (empty) {
            break;
        }
    }
    // If the open tab was removed from the list, switch to the first tab.
    auto shown = ShownTabs();
    if (std::find(shown.begin(), shown.end(), g_tab) == shown.end()) {
        g_tab = shown[0];
    }
}

void OnSample() {
    {
        std::lock_guard lock(g_sampleMutex);
        g_now = g_shared;
    }
    if (g_now.artId != g_artId) {
        g_artId = g_now.artId;
        g_art.reset();
        if (!g_now.art.empty()) {
            ComPtr<IStream> stream;
            stream.Attach(SHCreateMemStream((const BYTE*)g_now.art.data(),
                                            (UINT)g_now.art.size()));
            Gdiplus::Bitmap original(stream.Get());
            int size = (int)(96 * g_scale);
            float w = (float)original.GetWidth(), h = (float)original.GetHeight();
            float side = min(w, h);
            if (side > 0) {
                g_art = std::make_shared<Gdiplus::Bitmap>(size, size,
                                                          PixelFormat32bppPARGB);
                Gdiplus::Graphics g(g_art.get());
                g.SetInterpolationMode(
                    Gdiplus::InterpolationModeHighQualityBicubic);
                g.DrawImage(&original, RectF(0, 0, (float)size, (float)size),
                            (w - side) / 2, (h - side) / 2, side, side,
                            Gdiplus::UnitPixel);
            }
        }
    }
    UpdateLayout();
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_TIMER:
            if (wParam == kTickTimer) {
                OnTick();
            } else if (wParam == kPulseTimer) {
                g_pulse += 1;
                Redraw();
            } else if (wParam == kHoverTimer) {
                // Button held: a window or text is being dragged, do not open.
                if (g_open || !IsCursorInside() ||
                    GetAsyncKeyState(VK_LBUTTON) < 0) {
                    KillTimer(hwnd, kHoverTimer);
                } else if (HoverMoved()) {
                    WaitForHover();
                } else {
                    SetOpen(true);
                }
            }
            // Menus and dragging run their own message loop.
            if (g_menuOpen || g_draggingOut) {
                Animate();
                if (g_dirty) {
                    Render();
                }
            }
            return 0;
        case WM_HOTKEY:
            SetOpen(!g_open);
            // Give the mouse time to reach the island if it is far away.
            g_keepOpenUntil = GetTickCount64() + 4000;
            return 0;
        case WM_DPICHANGED:
        case WM_DISPLAYCHANGE:
        case WM_SETTINGCHANGE:
            CurrentMonitorInfo();
            if (float scale = MonitorScale(g_monitor); scale != g_scale) {
                g_scale = scale;
                g_surface.Create();
                g_icons.clear();
                for (const Item& item : g_items) {
                    RequestThumb(item.path);
                }
            }
            UpdateLayout();
            return 0;
        case WM_LBUTTONDOWN:
        case WM_LBUTTONDBLCLK:
            g_ignoreUp = false;
            if (!g_open) {
                SetOpen(true);
                g_ignoreUp = true;
                return 0;
            }
            g_pressPoint = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            g_press = HitTest(lParam);
            if (int tile = TileOf(g_press); msg == WM_LBUTTONDBLCLK &&
                                            tile >= 0 && g_press < kCmdTileX) {
                OpenPath(g_items[tile].path);
                g_press = 0;
                g_ignoreUp = true;
                return 0;
            }
            SetCapture(hwnd);
            if (g_press == kCmdVolume || g_press == kCmdBrightness) {
                DragSlider(lParam);
            }
            return 0;
        case WM_MOUSEMOVE: {
            if (!g_mouseTracked) {
                TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, hwnd, 0};
                g_mouseTracked = TrackMouseEvent(&track);
                if (!g_open) {
                    BringToFront();
                    WaitForHover();
                }
            }
            if (!g_open) {
                if (HoverMoved()) {
                    WaitForHover();
                }
                return 0;
            }
            if ((wParam & MK_LBUTTON) &&
                (g_press == kCmdVolume || g_press == kCmdBrightness)) {
                DragSlider(lParam);
                return 0;
            }
            int tile = g_press < kCmdTileX ? TileOf(g_press) : -1;
            if ((wParam & MK_LBUTTON) && tile >= 0 &&
                (abs(GET_X_LPARAM(lParam) - g_pressPoint.x) >
                     GetSystemMetrics(SM_CXDRAG) ||
                 abs(GET_Y_LPARAM(lParam) - g_pressPoint.y) >
                     GetSystemMetrics(SM_CYDRAG))) {
                g_press = 0;
                g_ignoreUp = true;
                ReleaseCapture();
                DragOut(tile);
                return 0;
            }
            if (int hit = HitTest(lParam); hit != g_hover) {
                g_hover = hit;
                Redraw();
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            g_mouseTracked = false;
            g_hover = 0;
            KillTimer(hwnd, kHoverTimer);
            Redraw();
            return 0;
        case WM_LBUTTONUP: {
            if (GetCapture() == hwnd) {
                ReleaseCapture();
            }
            int press = g_press;
            g_press = 0;
            if (!g_ignoreUp && g_open && press && HitTest(lParam) == press) {
                OnClick(press);
            }
            g_ignoreUp = false;
            return 0;
        }
        case WM_RBUTTONUP:
            if (int tile = g_open ? TileOf(HitTest(lParam)) : -1; tile >= 0) {
                ShowTileMenu(tile);
            } else if (int hit = g_open ? HitTest(lParam) : 0;
                       !g_picking && hit >= kCmdApp &&
                       hit < kCmdApp + (int)g_apps.size()) {
                ShowAppMenu(hit - kCmdApp);
            }
            return 0;
        case WM_CHAR:
            OnChar((WCHAR)wParam);
            return 0;
        case WM_KILLFOCUS:
            g_focusBefore = nullptr;
            LeaveField();
            return 0;
        case WM_APP_CALL: {
            std::unique_ptr<std::function<void()>> call(
                (std::function<void()>*)lParam);
            (*call)();
            return 0;
        }
        case WM_MOUSEWHEEL:
        case WM_MOUSEHWHEEL: {
            float delta = GET_WHEEL_DELTA_WPARAM(wParam) / (float)WHEEL_DELTA;
            if (g_tab != Tab::Files) {
                g_listScroll =
                    std::clamp(g_listScroll - delta * 60, 0.0f, g_listMax);
                Redraw();
                return 0;
            }
            g_scroll = std::clamp(
                g_scroll + (msg == WM_MOUSEWHEEL ? -delta : delta) * kTileW,
                0.0f, MaxScroll());
            Redraw();
            return 0;
        }
        case WM_APP_THUMB: {
            std::unique_ptr<ThumbResult> result((ThumbResult*)lParam);
            if (auto it = g_icons.find(result->path); it != g_icons.end()) {
                it->second = result->bitmap;
            }
            for (Item& item : g_items) {
                if (item.path == result->path) {
                    item.thumb = result->bitmap;
                }
            }
            Redraw();
            return 0;
        }
        case WM_APP_JOB_DONE:
            OnJobDone((JobResult*)lParam);
            return 0;
        case WM_APP_SAMPLE:
            OnSample();
            return 0;
        case WM_APP_SETTINGS:
            LoadSettings();
            LoadUsage();
            ApplyHotkey();
            ApplyScale(MonitorScale(g_monitor));
            UpdateLayout();
            return 0;
        case WM_APP_QUIT:
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            DestroyMirrors();
            UnregisterHotKey(hwnd, kHotkeyId);
            RevokeDragDrop(hwnd);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void MessageLoop() {
    while (true) {
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                return;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        bool moving = Animate();
        if (g_dirty) {
            Render();
        }
        if (!moving) {
            WaitMessage();
            QueryPerformanceCounter(&g_lastFrame);
        } else if (FAILED(DwmFlush())) {
            Sleep(8);
        }
    }
}

DWORD WINAPI UiThread(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HRESULT hrOle = OleInitialize(nullptr);
    ULONG_PTR gdiplusToken = 0;
    Gdiplus::GdiplusStartupInput gdiplusInput;
    Gdiplus::GdiplusStartup(&gdiplusToken, &gdiplusInput, nullptr);

    WNDCLASSEXW wc{.cbSize = sizeof(wc)};
    wc.style = CS_DBLCLKS;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.hCursor = LoadCursorW(nullptr, (LPCWSTR)IDC_ARROW);
    wc.lpszClassName = kClassName;
    RegisterClassExW(&wc);
    g_hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        kClassName, L"Dosya Rafı", WS_POPUP, 0, 0, 10, 10, nullptr, nullptr,
        wc.hInstance, nullptr);
    if (g_hwnd) {
        CurrentMonitorInfo();
        g_settings.size =
            std::clamp(Wh_GetIntSetting(L"island.size"), 80, 150) / 100.0f;
        g_scale = MonitorScale(g_monitor);
        g_fonts = std::make_unique<Fonts>();
        g_surface.Create();
        RestorePdfWarning();
        LoadSettings();
        ApplyHotkey();
        g_thumbWorker.Start(COINIT_APARTMENTTHREADED);
        g_jobWorker.Start(COINIT_MULTITHREADED);
        g_dataWorker.Start(COINIT_MULTITHREADED);
        g_netWorker.Start(COINIT_MULTITHREADED);
        LoadShelf();
        SortItems();
        LoadReminders();
        LoadApps();
        LoadUsage();
        g_city = LoadText(L"city");
        UpdateLayout();
        g_w.value = g_w.target;
        g_h.value = g_h.target;
        auto* dropTarget = new DropTarget;
        HRESULT hr = RegisterDragDrop(g_hwnd, dropTarget);
        dropTarget->Release();
        if (FAILED(hr)) {
            Wh_Log(L"RegisterDragDrop: %08X", hr);
        }
        Render();
        ShowWindow(g_hwnd, SW_SHOWNOACTIVATE);
        SetTimer(g_hwnd, kTickTimer, 250, nullptr);
        g_sampler.Start();
    }
    SetEvent(g_readyEvent);

    if (g_hwnd) {
        MessageLoop();
        g_sampler.Stop();
        g_thumbWorker.Stop();
        g_jobWorker.Stop();
        g_dataWorker.Stop();
        g_netWorker.Stop();
        SaveUsage();
        g_icons.clear();
        g_wallpaper.reset();
        g_clips.clear();
        g_items.clear();
        g_art.reset();
        g_fonts.reset();
        g_surface.Destroy();
    }
    UnregisterClassW(kClassName, wc.hInstance);
    UnregisterClassW(kMirrorClass, wc.hInstance);
    Gdiplus::GdiplusShutdown(gdiplusToken);
    if (SUCCEEDED(hrOle)) {
        OleUninitialize();
    }
    return 0;
}

BOOL WhTool_ModInit() {
    g_readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_uiThread = CreateThread(nullptr, 0, UiThread, nullptr, 0, nullptr);
    return g_uiThread != nullptr;
}

void WhTool_ModSettingsChanged() {
    WaitForSingleObject(g_readyEvent, 5000);
    PostMessageW(g_hwnd, WM_APP_SETTINGS, 0, 0);
}

void WhTool_ModUninit() {
    WaitForSingleObject(g_readyEvent, 5000);
    PostMessageW(g_hwnd, WM_APP_QUIT, 0, 0);
    // A conversion can take minutes. Then the process ends at once, because the
    // worker threads are still running and must not see destroyed globals.
    if (WaitForSingleObject(g_uiThread, 5000) == WAIT_TIMEOUT) {
        RestorePdfWarning();
        TerminateProcess(GetCurrentProcess(), 0);
    }
}


////////////////////////////////////////////////////////////////////////////////
// Bottom bar. This part runs in explorer.exe, and only while it is turned on in
// the settings. It gives the Windows 11 taskbar the look of a short floating
// bar: the apps and the system tray sit side by side on one rounded
// background. Every changed property is recorded and put back when the bar is
// turned off or the mod is unloaded.

#ifdef _WIN64

namespace BottomBar {

namespace wf = winrt::Windows::Foundation;
namespace wux = winrt::Windows::UI::Xaml;
using winrt::Windows::UI::Color;
using wux::DependencyObject;
using wux::DependencyProperty;
using wux::FrameworkElement;
using wux::UIElement;
using wux::Media::VisualTreeHelper;

struct Settings {
    bool enabled = false;
    int color = -1;  // -1: follows the Windows theme
    int opacity = 72;
    int radius = 15;
    int topGap = 2;
    int bottomGap = 4;
    int padding = 6;
    int iconSize = 0;  // 0: unchanged
    int buttonRadius = 10;
    bool border = true;
    bool divider = true;
    bool dots = true;
    bool hideChevron = true;
    bool hideBell = true;
    bool desktopButton = true;
    bool clickThrough = true;
};

std::mutex g_settingsMutex;
Settings g_current;

Settings CurrentSettings() {
    std::lock_guard lock(g_settingsMutex);
    return g_current;
}

void LoadSettings() {
    Settings s;
    auto number = [](PCWSTR name, int low, int high) {
        return std::clamp(Wh_GetIntSetting(name), low, high);
    };
    s.enabled = Wh_GetIntSetting(L"bottomBar.enabled") != 0;
    s.color = ReadColorSetting(L"bottomBar.color");
    s.opacity = number(L"bottomBar.opacity", 0, 100);
    s.radius = number(L"bottomBar.radius", 0, 40);
    s.topGap = number(L"bottomBar.topGap", 0, 20);
    s.bottomGap = number(L"bottomBar.bottomGap", 0, 20);
    s.padding = number(L"bottomBar.padding", 0, 40);
    s.iconSize = number(L"bottomBar.iconSize", 0, 48);
    s.buttonRadius = number(L"bottomBar.buttonRadius", 0, 24);
    s.border = Wh_GetIntSetting(L"bottomBar.border") != 0;
    s.divider = Wh_GetIntSetting(L"bottomBar.divider") != 0;
    s.dots = Wh_GetIntSetting(L"bottomBar.dots") != 0;
    s.hideChevron = Wh_GetIntSetting(L"bottomBar.hideChevron") != 0;
    s.hideBell = Wh_GetIntSetting(L"bottomBar.hideBell") != 0;
    s.desktopButton = Wh_GetIntSetting(L"bottomBar.desktopButton") != 0;
    s.clickThrough = Wh_GetIntSetting(L"bottomBar.clickThrough") != 0;
    std::lock_guard lock(g_settingsMutex);
    g_current = s;
}

// A changed property and its earlier local value.
struct Change {
    winrt::weak_ref<DependencyObject> object;
    void* id;
    DependencyProperty property;
    wf::IInspectable before;
};

struct StateWatch {
    winrt::weak_ref<wux::VisualStateGroup> group;
    winrt::event_token token;
};

// The line or dot under an app.
struct Indicator {
    winrt::weak_ref<FrameworkElement> element;
    winrt::hstring state;
    bool pending;
};

// One per taskbar. Used only on the taskbar's own thread.
struct Bar {
    DWORD thread = 0;
    winrt::weak_ref<FrameworkElement> frame;
    winrt::weak_ref<FrameworkElement> repeater;
    winrt::weak_ref<FrameworkElement> background;
    winrt::weak_ref<FrameworkElement> host;
    winrt::weak_ref<FrameworkElement> tray;
    winrt::event_token layoutToken{};
    std::vector<Change> changes;
    std::vector<StateWatch> watches;
    std::vector<Indicator> indicators;
    std::map<void*, winrt::weak_ref<DependencyObject>> styled;
    wux::Media::TranslateTransform iconsMove{nullptr};
    wux::Media::TranslateTransform trayMove{nullptr};
    double trayWidth = -1;
    ULONGLONG burstStart = 0;
    int burst = 0;
    bool touched = false;
    bool light = false;
    bool busy = false;
    winrt::weak_ref<FrameworkElement> controls;
    bool mainBar = false;
    HWND window = nullptr;
    bool windowMain = false;
    int windowWidth = 0;
    RECT region{};
};

// Only touched on the taskbar thread.
[[clang::no_destroy]] std::optional<std::vector<std::unique_ptr<Bar>>>
    g_bars(std::in_place);
std::atomic<bool> g_hooked;
std::atomic<bool> g_stopping;

constexpr UINT_PTR kRetryTimer = 0x5DA7;

UINT BarMessage() {
    static UINT message =
        RegisterWindowMessageW(L"Windhawk_BottomBar_" WH_MOD_ID);
    return message;
}

void LogError(PCWSTR where) {
    Wh_Log(L"Bottom bar, %s: %08X", where, (unsigned)winrt::to_hresult());
}

void Set(Bar& bar, DependencyObject const& object,
         DependencyProperty const& property, wf::IInspectable const& value) {
    void* id = winrt::get_abi(object);
    bool known = std::any_of(
        bar.changes.begin(), bar.changes.end(), [&](const Change& c) {
            return c.id == id && c.property == property && c.object.get();
        });
    if (!known) {
        bar.changes.push_back({winrt::make_weak(object), id, property,
                               object.ReadLocalValue(property)});
    }
    object.SetValue(property, value);
    bar.touched = true;
}

// Whether an auto-hidden taskbar is off the screen now, except for the thin
// strip that brings it back.
bool IsHiddenAway(HWND window) {
    RECT r{}, seen{};
    MONITORINFO info{sizeof(info)};
    if (!GetWindowRect(window, &r) ||
        !GetMonitorInfoW(MonitorFromPoint({(r.left + r.right) / 2, r.top},
                                          MONITOR_DEFAULTTONEAREST),
                         &info)) {
        return false;
    }
    IntersectRect(&seen, &r, &info.rcMonitor);
    return seen.bottom - seen.top <= (r.bottom - r.top) / 8;
}

void ApplyRegion(Bar& bar) {
    if (!bar.window || IsRectEmpty(&bar.region)) {
        return;
    }
    RECT box{};
    int kind = GetWindowRgnBox(bar.window, &box);
    if (IsHiddenAway(bar.window)) {
        // The whole edge of the screen brings the bar back, not only the part
        // where the bar is.
        if (kind != ERROR) {
            SetWindowRgn(bar.window, nullptr, TRUE);
        }
        return;
    }
    if (kind == SIMPLEREGION && EqualRect(&box, &bar.region)) {
        return;
    }
    SetWindowRgn(bar.window, CreateRectRgnIndirect(&bar.region), TRUE);
}

void Restore(Bar& bar) {
    for (const StateWatch& watch : bar.watches) {
        if (auto group = watch.group.get()) {
            group.CurrentStateChanged(watch.token);
        }
    }
    bar.watches.clear();
    bar.indicators.clear();
    for (auto it = bar.changes.rbegin(); it != bar.changes.rend(); ++it) {
        auto object = it->object.get();
        if (!object) {
            continue;
        }
        try {
            if (it->before == DependencyProperty::UnsetValue()) {
                object.ClearValue(it->property);
            } else {
                object.SetValue(it->property, it->before);
            }
        } catch (...) {
            LogError(L"restore");
        }
    }
    bar.changes.clear();
    bar.styled.clear();
    bar.iconsMove = nullptr;
    bar.trayMove = nullptr;
    bar.trayWidth = -1;
    if (!IsRectEmpty(&bar.region) && bar.window) {
        SetWindowRgn(bar.window, nullptr, TRUE);
    }
    bar.region = {};
    bar.window = nullptr;
    bar.windowWidth = 0;
}

// Calls the function for every element under the node, until it returns true.
template <typename F>
bool Walk(DependencyObject const& node, F const& function) {
    int count = VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < count; i++) {
        auto child = VisualTreeHelper::GetChild(node, i);
        if (auto element = child.try_as<FrameworkElement>();
            element && function(element)) {
            return true;
        }
        if (Walk(child, function)) {
            return true;
        }
    }
    return false;
}

FrameworkElement FindNamed(DependencyObject const& node, std::wstring_view name) {
    FrameworkElement found{nullptr};
    Walk(node, [&](FrameworkElement const& element) {
        if (element.Name() != name) {
            return false;
        }
        found = element;
        return true;
    });
    return found;
}

FrameworkElement FindClass(DependencyObject const& node, std::wstring_view name) {
    FrameworkElement found{nullptr};
    Walk(node, [&](FrameworkElement const& element) {
        if (winrt::get_class_name(element) != name) {
            return false;
        }
        found = element;
        return true;
    });
    return found;
}

DependencyObject RootOf(DependencyObject node) {
    while (auto parent = VisualTreeHelper::GetParent(node)) {
        node = parent;
    }
    return node;
}

bool IsInside(DependencyObject node, DependencyObject const& ancestor) {
    while (node && node != ancestor) {
        node = VisualTreeHelper::GetParent(node);
    }
    return node != nullptr;
}

// The layout position in the window. Render transforms, such as ours or the
// ones of a hover animation, are not counted.
double LayoutX(UIElement element) {
    double x = 0;
    while (element) {
        x += element.ActualOffset().x;
        auto parent = VisualTreeHelper::GetParent(element);
        element = parent ? parent.try_as<UIElement>() : nullptr;
    }
    return x;
}

Color MakeColor(int rgb, double alpha) {
    return {(BYTE)(alpha * 255 + 0.5), (BYTE)(rgb >> 16), (BYTE)(rgb >> 8),
            (BYTE)rgb};
}

wux::Media::SolidColorBrush Brush(int rgb, double alpha) {
    return wux::Media::SolidColorBrush(MakeColor(rgb, alpha));
}

int InkColor(const Bar& bar) {
    return bar.light ? 0x1F1C20 : 0xF7F4F2;
}

// A line that fades out toward its ends.
wux::Media::LinearGradientBrush LineBrush(int rgb, bool vertical) {
    wux::Media::LinearGradientBrush brush;
    brush.StartPoint({0, 0});
    brush.EndPoint(vertical ? wf::Point{0, 1} : wf::Point{1, 1});
    auto stop = [&](double offset, double alpha) {
        wux::Media::GradientStop s;
        s.Offset(offset);
        s.Color(MakeColor(rgb, alpha));
        brush.GradientStops().Append(s);
    };
    if (vertical) {
        stop(0.15, 0);
        stop(0.5, 0.25);
        stop(0.85, 0);
    } else {
        stop(0, 0.5);
        stop(0.35, 0.18);
        stop(0.7, 0.18);
        stop(1, 0.4);
    }
    return brush;
}

// A small dot for running apps, a wider one for the app in front.
void StyleIndicator(Bar& bar, FrameworkElement const& indicator,
                    winrt::hstring const& state) {
    using wux::Shapes::Shape;
    bool active = state == L"ActiveRunningIndicator";
    bool attention = state == L"RequestingAttentionRunningIndicator";
    Set(bar, indicator, FrameworkElement::WidthProperty(),
        winrt::box_value(active ? 14.0 : 4.0));
    Set(bar, indicator, Shape::FillProperty(),
        attention ? Brush(0xE39A8E, 1) : Brush(InkColor(bar), active ? 1 : 0.65));
}

void WatchIndicator(Bar& bar, FrameworkElement const& button,
                    FrameworkElement const& indicator) {
    using wux::Shapes::Rectangle;
    Set(bar, indicator, FrameworkElement::HeightProperty(), winrt::box_value(4.0));
    Set(bar, indicator, Rectangle::RadiusXProperty(), winrt::box_value(2.0));
    Set(bar, indicator, Rectangle::RadiusYProperty(), winrt::box_value(2.0));
    wux::Media::TranslateTransform up;
    up.Y(-3);
    Set(bar, indicator, UIElement::RenderTransformProperty(), up);
    Walk(button, [&](FrameworkElement const& element) {
        for (auto const& group :
             wux::VisualStateManager::GetVisualStateGroups(element)) {
            if (group.Name() != L"RunningIndicatorStates") {
                continue;
            }
            auto now = group.CurrentState();
            StyleIndicator(bar, indicator, now ? now.Name() : winrt::hstring());
            bar.indicators.push_back({winrt::make_weak(indicator), {}, false});
            auto token = group.CurrentStateChanged(
                [&bar, weak = winrt::make_weak(indicator)](
                    wf::IInspectable const&,
                    wux::VisualStateChangedEventArgs const& args) {
                    try {
                        auto strong = weak.get();
                        auto state = args.NewState();
                        if (!strong || !state) {
                            return;
                        }
                        // The new state writes its own size and color after
                        // this event, so ours follow with the next layout.
                        for (Indicator& item : bar.indicators) {
                            if (item.element.get() == strong) {
                                item.state = state.Name();
                                item.pending = true;
                            }
                        }
                        strong.InvalidateMeasure();
                    } catch (...) {
                        LogError(L"indicator");
                    }
                });
            bar.watches.push_back({winrt::make_weak(group), token});
            return true;
        }
        return false;
    });
}

// Returns false while the button's parts are not created yet.
bool StyleButton(Bar& bar, const Settings& s, FrameworkElement const& button) {
    auto back = FindNamed(button, L"BackgroundElement");
    if (!back) {
        return false;
    }
    if (auto border = back.try_as<wux::Controls::Border>()) {
        double r = s.buttonRadius;
        Set(bar, border, wux::Controls::Border::CornerRadiusProperty(),
            winrt::box_value(wux::CornerRadius{r, r, r, r}));
    }
    if (s.iconSize) {
        if (auto icon = FindNamed(button, L"Icon")) {
            if (icon.try_as<wux::Controls::Image>()) {
                auto size = winrt::box_value((double)s.iconSize);
                Set(bar, icon, FrameworkElement::WidthProperty(), size);
                Set(bar, icon, FrameworkElement::HeightProperty(), size);
            } else if (icon.ActualWidth() > 0) {
                // The taskbar itself controls the size of the Start icon, so it
                // is only drawn smaller or larger.
                wux::Media::ScaleTransform scale;
                scale.ScaleX(s.iconSize / icon.ActualWidth());
                scale.ScaleY(scale.ScaleX());
                Set(bar, icon, UIElement::RenderTransformOriginProperty(),
                    winrt::box_value(wf::Point{0.5f, 0.5f}));
                Set(bar, icon, UIElement::RenderTransformProperty(), scale);
            }
        }
    }
    if (s.dots) {
        if (auto indicator = FindNamed(button, L"RunningIndicator")) {
            WatchIndicator(bar, button, indicator);
        }
    }
    return true;
}

// Turns the thin "show desktop" line at the end into a small button.
void StyleDesktopButton(Bar& bar, FrameworkElement const& stack) {
    using wux::Controls::Grid;
    using wux::Shapes::Rectangle;
    using wux::Shapes::Shape;
    auto pipe = FindNamed(stack, L"ShowDesktopPipe");
    if (!pipe) {
        return;
    }
    auto width = winrt::box_value(32.0);
    Set(bar, stack, FrameworkElement::WidthProperty(), width);
    Set(bar, stack, FrameworkElement::MarginProperty(),
        winrt::box_value(wux::Thickness{}));
    Walk(stack, [&](FrameworkElement const& element) {
        auto name = element.Name();
        if (name == L"SystemTrayIcon" || name == L"ContainerGrid") {
            Set(bar, element, FrameworkElement::WidthProperty(), width);
        }
        return false;
    });
    Set(bar, pipe, Grid::RowProperty(), winrt::box_value(0));
    Set(bar, pipe, Grid::RowSpanProperty(), winrt::box_value(3));
    Set(bar, pipe, Grid::ColumnProperty(), winrt::box_value(0));
    Set(bar, pipe, Grid::ColumnSpanProperty(), winrt::box_value(3));
    Set(bar, pipe, UIElement::VisibilityProperty(),
        winrt::box_value(wux::Visibility::Visible));
    Set(bar, pipe, UIElement::OpacityProperty(), winrt::box_value(1.0));
    Set(bar, pipe, FrameworkElement::HorizontalAlignmentProperty(),
        winrt::box_value(wux::HorizontalAlignment::Center));
    Set(bar, pipe, FrameworkElement::VerticalAlignmentProperty(),
        winrt::box_value(wux::VerticalAlignment::Center));
    Set(bar, pipe, FrameworkElement::MarginProperty(),
        winrt::box_value(wux::Thickness{}));
    Set(bar, pipe, FrameworkElement::WidthProperty(), winrt::box_value(16.0));
    Set(bar, pipe, FrameworkElement::HeightProperty(), winrt::box_value(12.0));
    Set(bar, pipe, Rectangle::RadiusXProperty(), winrt::box_value(3.0));
    Set(bar, pipe, Rectangle::RadiusYProperty(), winrt::box_value(3.0));
    Set(bar, pipe, Shape::StrokeProperty(), Brush(InkColor(bar), 1));
    Set(bar, pipe, Shape::StrokeThicknessProperty(), winrt::box_value(1.5));
    // Almost invisible, but it still receives the mouse.
    Set(bar, pipe, Shape::FillProperty(), Brush(InkColor(bar), 0.01));
}

void StyleTray(Bar& bar, const Settings& s, FrameworkElement const& tray) {
    using wux::Controls::Grid;
    using wux::Controls::StackPanel;
    auto collapsed = winrt::box_value(wux::Visibility::Collapsed);
    std::vector<FrameworkElement> hidden;
    FrameworkElement desktop{nullptr}, bell{nullptr}, panel{nullptr};
    Walk(tray, [&](FrameworkElement const& element) {
        auto name = element.Name();
        if (name == L"ShowDesktopStack") {
            desktop = element;
        } else if (name == L"NotificationCenterButton") {
            bell = element;
        } else if (name == L"SystemTrayFrameGrid") {
            panel = element;
        } else if (s.hideChevron && winrt::get_class_name(element) ==
                                        L"SystemTray.ChevronIconView") {
            hidden.push_back(element);
        }
        return false;
    });
    if (bell && s.hideBell) {
        if (auto icon = FindClass(bell, L"SystemTray.TextIconContent")) {
            hidden.push_back(icon);
        }
    }
    for (auto const& element : hidden) {
        Set(bar, element, UIElement::VisibilityProperty(), collapsed);
    }
    if (desktop && s.desktopButton) {
        StyleDesktopButton(bar, desktop);
    }
    // Only the main taskbar shows the network and volume button. Whether it
    // is visible is checked on every update, because at startup it may not be
    // yet.
    bar.controls = winrt::make_weak(FindNamed(tray, L"ControlCenterButton"));
    if (panel && s.divider) {
        bool grid = panel.try_as<Grid>() != nullptr;
        if (grid || panel.try_as<StackPanel>()) {
            Set(bar, panel,
                grid ? Grid::BorderThicknessProperty()
                     : StackPanel::BorderThicknessProperty(),
                winrt::box_value(wux::Thickness{1, 0, 0, 0}));
            Set(bar, panel,
                grid ? Grid::BorderBrushProperty()
                     : StackPanel::BorderBrushProperty(),
                LineBrush(InkColor(bar), true));
            Set(bar, panel,
                grid ? Grid::PaddingProperty() : StackPanel::PaddingProperty(),
                winrt::box_value(wux::Thickness{8, 0, 0, 0}));
        }
    }
}

void StyleBackground(Bar& bar, const Settings& s,
                     FrameworkElement const& background,
                     FrameworkElement const& host) {
    using wux::Controls::Grid;
    auto collapsed = winrt::box_value(wux::Visibility::Collapsed);
    for (PCWSTR name : {L"BackgroundFill", L"BackgroundStroke"}) {
        if (auto part = FindNamed(background, name)) {
            Set(bar, part, UIElement::VisibilityProperty(), collapsed);
        }
    }
    int rgb = s.color >= 0 ? s.color : bar.light ? 0xF1EDEC : 0x2B2628;
    double opacity = s.opacity / 100.0;
    wux::Media::AcrylicBrush glass;
    glass.BackgroundSource(wux::Media::AcrylicBackgroundSource::HostBackdrop);
    glass.TintColor(MakeColor(rgb, 1));
    glass.TintOpacity(opacity);
    glass.FallbackColor(MakeColor(rgb, max(opacity, 0.9)));
    double r = s.radius;
    Set(bar, host, wux::Controls::Panel::BackgroundProperty(), glass);
    Set(bar, host, Grid::CornerRadiusProperty(),
        winrt::box_value(wux::CornerRadius{r, r, r, r}));
    if (s.border) {
        Set(bar, host, Grid::BorderThicknessProperty(),
            winrt::box_value(wux::Thickness{1, 1, 1, 1}));
        Set(bar, host, Grid::BorderBrushProperty(),
            LineBrush(InkColor(bar), false));
    }
}

BOOL CALLBACK CollectTaskbar(HWND window, LPARAM list) {
    DWORD process = 0;
    WCHAR name[40] = L"";
    GetWindowThreadProcessId(window, &process);
    GetClassNameW(window, name, ARRAYSIZE(name));
    if (process == GetCurrentProcessId() &&
        (!wcscmp(name, L"Shell_TrayWnd") ||
         !wcscmp(name, L"Shell_SecondaryTrayWnd"))) {
        ((std::vector<HWND>*)list)->push_back(window);
    }
    return TRUE;
}

std::vector<HWND> TaskbarWindows() {
    std::vector<HWND> windows;
    EnumWindows(CollectTaskbar, (LPARAM)&windows);
    return windows;
}

// The window of this bar, needed to let clicks through beside it. XAML does not
// tell it, so it is found by kind and width. Null if it is not certain.
HWND WindowOf(const Bar& bar, int width) {
    HWND found = nullptr;
    for (HWND window : TaskbarWindows()) {
        bool taken = std::any_of(g_bars->begin(), g_bars->end(), [&](auto& other) {
            return other.get() != &bar && other->window == window;
        });
        if (taken) {
            continue;
        }
        WCHAR name[40] = L"";
        RECT r;
        GetClassNameW(window, name, ARRAYSIZE(name));
        bool mainBar = !wcscmp(name, L"Shell_TrayWnd");
        if (mainBar != bar.mainBar || !GetClientRect(window, &r) ||
            abs(r.right - width) > 2) {
            continue;
        }
        if (found) {
            return nullptr;
        }
        found = window;
    }
    return found;
}

bool FindParts(Bar& bar, FrameworkElement const& frame) {
    if (!bar.repeater.get() || !bar.background.get() || !bar.host.get()) {
        auto root = FindNamed(frame, L"RootGrid");
        if (!root) {
            return false;
        }
        auto repeater = FindNamed(root, L"TaskbarFrameRepeater");
        auto background = FindClass(root, L"Taskbar.TaskbarBackground");
        if (!repeater || !background ||
            !VisualTreeHelper::GetChildrenCount(background)) {
            return false;
        }
        auto host = VisualTreeHelper::GetChild(background, 0)
                        .try_as<wux::Controls::Grid>();
        if (!host) {
            return false;
        }
        bar.repeater = winrt::make_weak(repeater);
        bar.background = winrt::make_weak(background);
        bar.host = winrt::make_weak(host.as<FrameworkElement>());
    }
    if (!bar.tray.get()) {
        auto tray = FindClass(RootOf(frame), L"SystemTray.SystemTrayFrame");
        if (!tray) {
            return false;
        }
        bar.tray = winrt::make_weak(tray);
        bar.trayWidth = -1;
    }
    return true;
}

void Move(Bar& bar, wux::Media::TranslateTransform& move,
          FrameworkElement const& element, double x, double y) {
    if (!move) {
        move = wux::Media::TranslateTransform();
        Set(bar, element, UIElement::RenderTransformProperty(), move);
    }
    if (fabs(move.X() - x) > 0.4) {
        move.X(x);
        bar.touched = true;
    }
    if (fabs(move.Y() - y) > 0.1) {
        move.Y(y);
    }
}

void Update(Bar& bar, const Settings& s) {
    auto frame = bar.frame.get();
    if (!frame) {
        return;
    }
    auto xamlRoot = frame.XamlRoot();
    if (!xamlRoot) {
        return;
    }
    double width = xamlRoot.Size().Width, height = xamlRoot.Size().Height;
    if (width < height || height <= 0) {
        Restore(bar);  // A vertical taskbar keeps its own look.
        return;
    }
    if (!FindParts(bar, frame)) {
        return;
    }
    auto repeater = bar.repeater.get(), background = bar.background.get(),
         host = bar.host.get(), tray = bar.tray.get();
    bool light = frame.ActualTheme() == wux::ElementTheme::Light;
    if (light != bar.light) {
        Restore(bar);
        bar.light = light;
    }
    if (bar.changes.empty()) {
        StyleBackground(bar, s, background, host);
    }

    std::erase_if(bar.indicators, [&](Indicator& item) {
        auto element = item.element.get();
        if (element && item.pending) {
            item.pending = false;
            StyleIndicator(bar, element, item.state);
        }
        return !element;
    });

    // The buttons come and go; each is styled once. The part between the first
    // and the last one is the width of the apps.
    double left = 1e9, right = -1e9;
    std::erase_if(bar.styled,
                  [](auto const& entry) { return !entry.second.get(); });
    int count = VisualTreeHelper::GetChildrenCount(repeater);
    for (int i = 0; i < count; i++) {
        auto child =
            VisualTreeHelper::GetChild(repeater, i).try_as<FrameworkElement>();
        if (!child || IsInside(tray, child)) {
            continue;
        }
        if (winrt::get_class_name(child) == L"Taskbar.AugmentedEntryPointButton") {
            // The widgets button stands far away from the apps.
            if (child.Visibility() != wux::Visibility::Collapsed) {
                Set(bar, child, UIElement::VisibilityProperty(),
                    winrt::box_value(wux::Visibility::Collapsed));
            }
            continue;
        }
        double x = child.ActualOffset().x, w = child.ActualWidth();
        if (x < -1000 || w <= 0 ||
            child.Visibility() != wux::Visibility::Visible) {
            continue;
        }
        left = min(left, x);
        right = max(right, x + w);
        void* id = winrt::get_abi(child);
        if (!bar.styled.contains(id) && StyleButton(bar, s, child)) {
            bar.styled.emplace(id, winrt::make_weak(child.as<DependencyObject>()));
        }
    }
    if (left > right) {
        return;
    }
    if (tray.ActualWidth() != bar.trayWidth) {
        bar.trayWidth = tray.ActualWidth();
        StyleTray(bar, s, tray);
    }

    bool trayInside = IsInside(tray, repeater);
    double icons = right - left, trayWidth = bar.trayWidth;
    double total = min(width, icons + trayWidth + 2 * s.padding);
    double start = floor((width - total) / 2);
    double iconsX = start + s.padding - (LayoutX(repeater) + left);
    double trayX = start + s.padding + icons - LayoutX(tray);
    if (trayInside) {
        trayX -= iconsX;  // It moves along with the apps.
    }
    double y = (s.topGap - s.bottomGap) / 2.0;
    Move(bar, bar.iconsMove, repeater, iconsX, y);
    Move(bar, bar.trayMove, tray, trayX, trayInside ? 0 : y);

    double backX = LayoutX(background);
    wux::Thickness margin{start - backX, (double)s.topGap,
                          backX + background.ActualWidth() - start - total,
                          (double)s.bottomGap};
    auto old = host.Margin();
    if (fabs(old.Left - margin.Left) > 0.4 ||
        fabs(old.Right - margin.Right) > 0.4 || old.Top != margin.Top ||
        old.Bottom != margin.Bottom) {
        Set(bar, host, FrameworkElement::MarginProperty(),
            winrt::box_value(margin));
    }

    if (s.clickThrough) {
        double scale = xamlRoot.RasterizationScale();
        auto controls = bar.controls.get();
        if (!controls) {
            return;  // Not known yet which taskbar this is.
        }
        bar.mainBar = controls.Visibility() == wux::Visibility::Visible &&
                      controls.ActualWidth() > 0;
        int pixels = (int)lround(width * scale);
        if (!bar.window || !IsWindow(bar.window) ||
            bar.windowMain != bar.mainBar || bar.windowWidth != pixels) {
            // The bar was given the wrong window, for example while the
            // taskbars were still starting: the old one gets its whole area
            // back.
            if (bar.window && !IsRectEmpty(&bar.region)) {
                SetWindowRgn(bar.window, nullptr, TRUE);
            }
            bar.region = {};
            bar.windowMain = bar.mainBar;
            bar.windowWidth = pixels;
            bar.window = WindowOf(bar, pixels);
        }
        RECT client{};
        if (bar.window && GetClientRect(bar.window, &client)) {
            bar.region = {max(0L, (LONG)floor((start - 2) * scale)), 0,
                          min(client.right, (LONG)ceil((start + total + 2) * scale)),
                          client.bottom};
            ApplyRegion(bar);
        }
    }
}


void SafeUpdate(Bar& bar) {
    if (bar.busy || g_stopping) {
        return;
    }
    // If our changes and someone else's keep undoing each other, the layout
    // would never end and Windows would close Explorer. Then we give way.
    ULONGLONG now = GetTickCount64();
    if (now - bar.burstStart > 2000) {
        bar.burstStart = now;
        bar.burst = 0;
    }
    if (bar.burst > 40) {
        // Tried again once things have calmed down.
        for (HWND window : TaskbarWindows()) {
            if (GetWindowThreadProcessId(window, nullptr) == bar.thread) {
                SetTimer(window, kRetryTimer, 2500, nullptr);
                break;
            }
        }
        return;
    }
    bar.busy = true;
    bar.touched = false;
    try {
        if (Settings s = CurrentSettings(); s.enabled) {
            Update(bar, s);
        }
    } catch (...) {
        LogError(L"update");
    }
    bar.burst += bar.touched;
    bar.busy = false;
}

// Runs on the taskbar's thread.
LRESULT CALLBACK TaskbarProc(HWND window, UINT message, WPARAM wParam,
                             LPARAM lParam, DWORD_PTR) {
    if (message == BarMessage()) {
        // wParam 1: the settings changed, 0: everything goes back.
        DWORD thread = GetCurrentThreadId();
        for (auto& bar : *g_bars) {
            if (bar->thread != thread) {
                continue;
            }
            try {
                Restore(*bar);
                if (wParam) {
                    SafeUpdate(*bar);
                } else if (auto frame = bar->frame.get()) {
                    frame.LayoutUpdated(bar->layoutToken);
                }
            } catch (...) {
                LogError(L"message");
            }
        }
        if (!wParam) {
            KillTimer(window, kRetryTimer);
            std::erase_if(*g_bars,
                          [&](auto& bar) { return bar->thread == thread; });
        }
        return 0;
    }
    if (message == WM_TIMER && wParam == kRetryTimer) {
        KillTimer(window, kRetryTimer);
        DWORD thread = GetCurrentThreadId();
        for (auto& bar : *g_bars) {
            if (bar->thread == thread) {
                bar->burst = 0;
                SafeUpdate(*bar);
            }
        }
        return 0;
    }
    LRESULT result = DefSubclassProc(window, message, wParam, lParam);
    if (message == WM_WINDOWPOSCHANGED && !g_stopping) {
        // The taskbar sets its own region now and then.
        for (auto& bar : *g_bars) {
            if (bar->window == window && !bar->busy) {
                bar->busy = true;
                ApplyRegion(*bar);
                bar->busy = false;
            }
        }
    }
    return result;
}

void Attach(void* overrides) {
    wf::IUnknown unknown{nullptr};
    winrt::copy_from_abi(unknown, overrides);
    auto frame = unknown.try_as<FrameworkElement>();
    if (!frame) {
        return;
    }
    for (auto& bar : *g_bars) {
        if (bar->frame.get() == frame) {
            return;
        }
    }
    std::erase_if(*g_bars, [](auto& bar) { return !bar->frame.get(); });
    auto bar = std::make_unique<Bar>();
    bar->thread = GetCurrentThreadId();
    bar->frame = winrt::make_weak(frame);
    bar->layoutToken = frame.LayoutUpdated(
        [raw = bar.get()](wf::IInspectable const&, wf::IInspectable const&) {
            SafeUpdate(*raw);
        });
    g_bars->push_back(std::move(bar));
    for (HWND window : TaskbarWindows()) {
        if (GetWindowThreadProcessId(window, nullptr) == GetCurrentThreadId()) {
            WindhawkUtils::SetWindowSubclassFromAnyThread(window, TaskbarProc, 0);
        }
    }
}

using MeasureOverride_t = int(WINAPI*)(void*, wf::Size, wf::Size*);
MeasureOverride_t MeasureOverride_Original;
int WINAPI MeasureOverride_Hook(void* self, wf::Size size, wf::Size* result) {
    int hr = MeasureOverride_Original(self, size, result);
    if (!g_stopping && CurrentSettings().enabled) {
        try {
            Attach(self);
        } catch (...) {
            LogError(L"attach");
        }
    }
    return hr;
}

bool HookTaskbarView(HMODULE module) {
    if (g_hooked.exchange(true)) {
        return false;
    }
    // Taskbar.View.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {{
        {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
        &MeasureOverride_Original,
        MeasureOverride_Hook,
    }};
    if (!WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks))) {
        Wh_Log(L"The taskbar's symbols were not found");
        return false;
    }
    return true;
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR name, HANDLE file, DWORD flags) {
    HMODULE module = LoadLibraryExW_Original(name, file, flags);
    if (module && !g_hooked && !g_stopping && CurrentSettings().enabled &&
        module == GetModuleHandleW(L"Taskbar.View.dll") &&
        HookTaskbarView(module)) {
        Wh_ApplyHookOperations();
    }
    return module;
}

// A taskbar that is already running does not lay itself out again by itself, so
// the hook would not see it. Its content is made one pixel narrower for a
// moment.
void RequestLayout() {
    for (int narrower : {1, 0}) {
        for (HWND window : TaskbarWindows()) {
            HWND content = FindWindowExW(
                window, nullptr,
                L"Windows.UI.Composition.DesktopWindowContentBridge", nullptr);
            RECT r;
            if (content && GetClientRect(window, &r)) {
                SetWindowPos(content, nullptr, 0, 0, r.right - narrower, r.bottom,
                             SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
            }
        }
        if (narrower) {
            Sleep(150);
        }
    }
}

BOOL Init() {
    LoadSettings();
    if (!CurrentSettings().enabled) {
        // Nothing stays in Explorer. Windhawk loads the mod again when the
        // settings change.
        return FALSE;
    }
    if (HMODULE module = GetModuleHandleW(L"Taskbar.View.dll")) {
        HookTaskbarView(module);
        return TRUE;
    }
    if (HMODULE kernel = GetModuleHandleW(L"kernelbase.dll")) {
        auto target = (LoadLibraryExW_t)GetProcAddress(kernel, "LoadLibraryExW");
        WindhawkUtils::SetFunctionHook(target, LoadLibraryExW_Hook,
                                       &LoadLibraryExW_Original);
    }
    return TRUE;
}

void AfterInit() {
    if (g_hooked) {
        RequestLayout();
    }
}

// Returns false when the bar was turned off: the mod then leaves Explorer.
bool SettingsChanged() {
    LoadSettings();
    if (!CurrentSettings().enabled) {
        return false;
    }
    if (!g_hooked) {
        HMODULE module = GetModuleHandleW(L"Taskbar.View.dll");
        if (module && HookTaskbarView(module)) {
            Wh_ApplyHookOperations();
        }
    }
    for (HWND window : TaskbarWindows()) {
        SendMessageW(window, BarMessage(), 1, 0);
    }
    RequestLayout();
    return true;
}

void Uninit() {
    g_stopping = true;
    for (HWND window : TaskbarWindows()) {
        SendMessageW(window, BarMessage(), 0, 0);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(window, TaskbarProc);
    }
    if (g_bars->empty()) {
        g_bars.reset();
    }
}

}  // namespace BottomBar

#endif  // _WIN64

// The mod is also loaded in explorer.exe, only for the bottom bar.
bool IsExplorer() {
    WCHAR path[MAX_PATH] = L"";
    GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    return !_wcsicmp(PathFindFileNameW(path), L"explorer.exe");
}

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
//
// This mod is also loaded in explorer.exe for the bottom bar; the parts marked
// "explorer.exe" are not in the original code.

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    if (IsExplorer()) {  // explorer.exe
#ifdef _WIN64
        return BottomBar::Init();
#else
        return FALSE;
#endif
    }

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
#ifdef _WIN64
    if (IsExplorer()) {  // explorer.exe
        BottomBar::AfterInit();
        return;
    }
#endif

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

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
#ifdef _WIN64
    if (IsExplorer()) {  // explorer.exe
        // A reload with the bar off ends in Wh_ModInit returning FALSE.
        *bReload = !BottomBar::SettingsChanged();
        return TRUE;
    }
#endif

    if (!g_isToolModProcessLauncher) {
        WhTool_ModSettingsChanged();
    }
    return TRUE;
}

void Wh_ModUninit() {
#ifdef _WIN64
    if (IsExplorer()) {  // explorer.exe
        BottomBar::Uninit();
        return;
    }
#endif

    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}
