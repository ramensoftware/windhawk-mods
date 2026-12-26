// ==WindhawkMod==
// @id              glass-widget-bar
// @name            Glass Widget Bar
// @name:tr-TR      Cam Widget Barı
// @description     A movable glass bar for your desktop with a clock, calendar, music, notes and optional weather
// @description:tr-TR Saat, takvim, müzik, notlar ve isteğe bağlı hava durumunu gösteren taşınabilir masaüstü çubuğu
// @version         0.7.0
// @author          TheRealAlperN
// @github          https://github.com/Thevzai
// @license         GPL-3.0
// @include         windhawk.exe
// @compilerOptions -lgdiplus -lgdi32 -luser32 -lshell32 -lole32 -loleaut32 -ladvapi32 -lruntimeobject -lshcore -lwinhttp -ldwmapi -lwinmm -luxtheme -lcomctl32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Glass Widget Bar

Choose three widgets for your desktop. Scroll over a widget to change it.
Right-click the bar to choose a display or turn on **Free positioning**.
Drag the clock or a gap between widgets. The glass previews the wallpaper as you move.
Release to save the position and refresh the full-resolution blur.
Right-click and check **Lock position** to keep the bar there. Uncheck it to drag again.
Turn **Free positioning** off to return to the top or bottom center of the selected display.

Right-click and toggle **Vertical mode** to stack the widgets or return to a row.
**Orientation** in settings sets the default. **Theme** switches between dark and light glass.

![Glass Widget Bar in all 28 supported languages](https://raw.githubusercontent.com/Thevzai/glass-widget-bar/main/screenshots/glass-widget-bar-languages.gif)

| Widget | What it does |
| --- | --- |
| **Clock** | Analog clock with an orange second hand |
| **Calendar** | Weekday, large day number, month grid; today is highlighted in red |
| **Music** | The track that is playing right now (Spotify, browser, Media Player...), cover art, progress and ⏮ ⏯ ⏭ buttons. Click or drag the progress bar to jump to another position (when the player allows it) |
| **Notes** | Smoked-glass local scratchpad; click a note or "+ New note" to open the frosted-glass island editor |

## Stacks, edit mode and lock
Scroll the mouse wheel over any of the three cells to switch its widget page
(Clock, Calendar, Music, optional Weather, and Notes) with a card-stack
animation. Each cell remembers its page across restarts.

![Scrolling over a cell switches its widget with a card-stack animation](https://raw.githubusercontent.com/Thevzai/glass-widget-bar/main/screenshots/v061-stacks.gif)

Right-click anywhere on the bar for these controls:
- **Edit widgets**: highlights all three cells, shows each widget's name, makes
  the page dots larger and clickable, and lets you scroll every cell even when
  locked. Click **Done** in the floating controls outside the bar to leave edit mode and
  lock the pages (or toggle the lock icon next to it). Edit mode also exits
  automatically after 60 seconds without interaction.
- **Lock pages**: disables wheel page switching and hides the page dots (the
  thin vertical dividers return in their place). Persisted across restarts.
- Over the **Notes** widget, the menu also offers **New note** and **Open notes
  file**.

![Edit mode: pick each cell's widget with the page dots, then Done locks the pages](https://raw.githubusercontent.com/Thevzai/glass-widget-bar/main/screenshots/v061-edit-mode.gif)

## Notes and the notes file
Click a note in the bar to open the frosted-glass island editor directly on
that note, or click **New note** to start writing. Press **Enter** or click the
send button to save (**Shift+Enter** for a new line, **Esc** to cancel editing
or close). Click a note row to expand or collapse long text, double-click to
edit in place, or right-click a row to **Edit**, **Copy**, **Pin to top**, or
**Delete** (with a 5-second **Undo** pill). Use the **…** menu in the island
header to open the notes file in your default editor or show it in Explorer. The
stacks, menus and notes UI are translated into all 28 languages.

![Writing notes in the island editor with the send button](https://raw.githubusercontent.com/Thevzai/glass-widget-bar/main/screenshots/v061-notes.gif)

![Expanding, editing, pinning, deleting and undoing notes](https://raw.githubusercontent.com/Thevzai/glass-widget-bar/main/screenshots/v061-notes-manage.gif)

Notes are stored only locally in the mod's storage folder, one file per
Windows account (`notes-<your account SID>.txt`, readable only by that account;
UTF-8 with BOM, CRLF) in a human-readable format:

```
# Glass Widget Bar notes

=== 2026-12-05 11:40 · id 1764924000
first note text
can have many lines

=== 2026-12-05 11:52 · id 1764924720 · pinned · edited 2026-12-05 12:10
second note
```

If you have an old shared `notes.txt`, use **Open notes file** to create or
open your account's file and copy your own notes into it.

External edits to the notes file (e.g. in Notepad) are detected automatically
and reloaded without overwriting your changes. If a file cannot be read (for
example while another program has it locked), the bar keeps your notes and
does not save until it can read the file again. Lines the bar cannot read are
copied to `notes-<SID>.bak` before the file is rewritten. Notes are never sent
anywhere.

**Removing the mod deletes its storage folder, including your notes.** Copy the
notes file somewhere else first if you want to keep them.

If a save fails, the editor shows a message and keeps the draft while the mod
is running, including when the popup closes automatically. The editor holds
up to 500 saved notes. An unsuccessful Undo remains available to retry.

## Languages
Labels, day names and month names follow your **Windows display language**
automatically. You can also pick a language in the settings.

English, Türkçe, Deutsch, Français, Español, Italiano, Português (Brasil),
Nederlands, Polski, Русский, Українська, Čeština, Svenska, Dansk, Norsk bokmål,
Suomi, Ελληνικά, Magyar, Română, Български, Bahasa Indonesia, Tiếng Việt, ไทย,
हिन्दी, 日本語, 한국어, 简体中文, 繁體中文.

Other display languages fall back to English. The first day of the week in
the calendar follows your Windows regional format (or the chosen language).
Right-to-left languages are not supported yet. The translations are
machine-assisted, corrections are welcome.

## Notes
- The default layer is the **desktop**: windows cover the bar. Press the
  hotkey (default **Ctrl+Alt+W**) to bring it to the front (press again to
  send it back), or set "Always on top" in the settings.
- The hotkey, its modifier keys and its key can be changed or turned off in
  the settings. Windows reports AltGr as Ctrl+Alt, so if your keyboard layout
  types characters with AltGr, pick a combination without Alt. If another app
  already owns the combination it cannot be registered; the Windhawk log then
  says so.
- A picture wallpaper is expected. Different wallpapers on each display may not match the glass.
- The defaults of the frame (opacity 15, blur 10) match the dock mod this
  frame comes from. If your wallpaper is very bright, raise the opacity.
- The music widget reads the Windows media session, so every app that
  publishes one is shown. Browsers publish videos the same way as music, so a
  video playing in a browser can appear in the music widget. If that bothers
  you, set "Media from web browsers" to "Hide": browser sessions are then
  skipped and only other apps are shown (music inside a browser is hidden too),
  or to "Music only (auto)": a browser session is also shown when it reports an
  album title. Spotify Web, YouTube Music and Apple Music web do, a plain
  YouTube video does not.
  This is a guess from the album field, not a certain split. A browser is
  recognised by its app id (Chrome, Edge, Opera, Brave, Vivaldi, Yandex,
  Firefox); a browser that reports an id without its name, which Firefox may
  do, is treated like any other app and is not filtered.
- **Weather (optional, off by default).** In the settings, "Weather widget"
  adds the weather as a stack page and starts the chosen cell on it (on first
  run; scrolling persists your chosen pages). With the default "Off" the mod
  never uses the network. When it is on, the mod contacts two Open-Meteo hosts
  over HTTPS. **geocoding-api.open-meteo.com** gets the city name you typed and
  the language code of the bar (it only localizes the place name), to find the
  coordinates. **api.open-meteo.com** then gets the coordinates, about every 15
  minutes (every 2 minutes after a failed request; a city that is not found is
  not asked again until you change the settings). No API key, no account, and
  your location is never read from Windows or from your IP address. Weather
  data by
  [Open-Meteo.com](https://open-meteo.com/) (CC BY 4.0, free for
  non-commercial use); the credit "Open-Meteo.com" is shown in the weather
  area. The weather messages ("enter a city" and so on) are translated into all 28
  languages.
- Developed on Windows 11 (64-bit).

## Credits and license
The frame (rounded "squircle" corners, edge glow and edge lines) is ported
from **MacOS Style Dock** by Zach Vaughn (GPL-3.0). This mod is therefore
released under **GPL-3.0** as well.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- language: auto
  $name: Language
  $name:tr-TR: Dil
  $description: Language of the labels, day names and month names. "Automatic" follows the Windows display language.
  $description:tr-TR: Etiketlerin, gün ve ay adlarının dili. "Otomatik" Windows görüntüleme dilini izler.
  $options:
  - auto: Automatic (Windows display language)
  - en: English
  - tr: Türkçe
  - de: Deutsch
  - fr: Français
  - es: Español
  - it: Italiano
  - pt: Português (Brasil)
  - nl: Nederlands
  - pl: Polski
  - ru: Русский
  - ja: 日本語
  - ko: 한국어
  - zh-CN: 简体中文
  - zh-TW: 繁體中文
  - uk: Українська
  - cs: Čeština
  - sv: Svenska
  - da: Dansk
  - nb: Norsk bokmål
  - fi: Suomi
  - el: Ελληνικά
  - hu: Magyar
  - ro: Română
  - id: Bahasa Indonesia
  - vi: Tiếng Việt
  - th: ไทย
  - hi: हिन्दी
  - bg: Български
  $options:tr-TR:
  - auto: Otomatik (Windows görüntüleme dili)
  - en: English
  - tr: Türkçe
  - de: Deutsch
  - fr: Français
  - es: Español
  - it: Italiano
  - pt: Português (Brasil)
  - nl: Nederlands
  - pl: Polski
  - ru: Русский
  - ja: 日本語
  - ko: 한국어
  - zh-CN: 简体中文
  - zh-TW: 繁體中文
  - uk: Українська
  - cs: Čeština
  - sv: Svenska
  - da: Dansk
  - nb: Norsk bokmål
  - fi: Suomi
  - el: Ελληνικά
  - hu: Magyar
  - ro: Română
  - id: Bahasa Indonesia
  - vi: Tiếng Việt
  - th: ไทย
  - hi: हिन्दी
  - bg: Български
- orientation: horizontal
  $name: Orientation
  $name:tr-TR: Dizilim
  $description: Default layout. Right-click the bar to toggle Vertical mode for this account.
  $description:tr-TR: Varsayılan dizilim. Bu hesap için çubuğa sağ tıklayıp Dikey mod seçeneğini açıp kapatabilirsiniz.
  $options:
  - horizontal: Horizontal
  - vertical: Vertical
  $options:tr-TR:
  - horizontal: Yatay
  - vertical: Dikey
- position: top
  $description: Turn off Free positioning in the right-click menu to use this position and edge distance.
  $description:tr-TR: Bu konumu ve kenar uzaklığını kullanmak için sağ tık menüsünden Serbest konumlandırma seçeneğini kapatın.
  $name: Position
  $name:tr-TR: Konum
  $options:
  - top: Top center
  - bottom: Bottom center
  $options:tr-TR:
  - top: Üst orta
  - bottom: Alt orta
- layer: desktop
  $name: Layer
  $name:tr-TR: Katman
  $options:
  - desktop: Desktop (below windows)
  - top: Always on top
  $options:tr-TR:
  - desktop: Masaüstü (pencerelerin altında)
  - top: Hep üstte
- margin: 16
  $name: Distance from the screen edge (px)
  $name:tr-TR: Ekran kenarına uzaklık (px)
- theme: dark
  $name: Theme
  $name:tr-TR: Tema
  $options:
  - dark: Dark
  - light: Light
  $options:tr-TR:
  - dark: Koyu
  - light: Açık
- opacity: 15
  $name: Glass tint strength (0–100)
  $name:tr-TR: Cam renginin yoğunluğu (0–100)
- blur: 10
  $name: Wallpaper blur (0–100)
  $name:tr-TR: Duvar kağıdı bulanıklığı (0–100)
- browserMedia: show
  $name: Media from web browsers
  $name:tr-TR: Tarayıcıdaki medya
  $description: Hide ignores browser playback. Music only uses album information to identify songs and may include some videos or miss some songs.
  $description:tr-TR: Gizle seçeneği tarayıcıda çalan her şeyi gizler. Yalnız müzik seçeneği albüm bilgisine bakar. Bazı videolar görünebilir veya bazı şarkılar gizlenebilir.
  $options:
  - show: Show
  - hide: Hide
  - auto: Music only (auto)
  $options:tr-TR:
  - show: Göster
  - hide: Gizle
  - auto: Yalnız müzik (otomatik)
- weatherSlot: none
  $name: Weather widget
  $name:tr-TR: Hava durumu widget'ı
  $description: Off by default. Show the weather as a stack page; the chosen cell starts on it. Turning it on makes the mod contact open-meteo.com (see the readme).
  $description:tr-TR: Varsayılan kapalı. Hava durumunu yığın sayfası olarak gösterir; seçilen hücre onunla başlar. Açınca mod open-meteo.com'a bağlanır (bkz. readme).
  $options:
  - none: Off
  - clock: Clock
  - calendar: Calendar
  - music: Music
  $options:tr-TR:
  - none: Kapalı
  - clock: Saat
  - calendar: Takvim
  - music: Müzik
- weatherCity: ""
  $name: Weather city
  $name:tr-TR: Hava durumu şehri
  $description: City name, for example Istanbul or Berlin. This name is sent to geocoding-api.open-meteo.com to find the coordinates, together with the language code of the bar (only used to localize the place name).
  $description:tr-TR: Şehir adı, örneğin İstanbul ya da Berlin. Koordinatı bulmak için bu ad, barın dil koduyla birlikte (yalnız yer adını yerelleştirmek için) geocoding-api.open-meteo.com'a gönderilir.
- weatherFahrenheit: false
  $name: Show temperature in Fahrenheit
  $name:tr-TR: Sıcaklığı Fahrenheit göster
- hotkeyEnabled: true
  $name: Enable the "bring to front" hotkey
  $name:tr-TR: '"Öne getir" kısayolunu etkinleştir'
  $description: Turn this off if the key combination is needed by another app. A hotkey that another app already owns cannot be registered; the reason is written to the Windhawk log.
  $description:tr-TR: Tuş birleşimi başka bir uygulamada gerekiyorsa kapatın. Başka bir uygulamanın kullandığı kısayol kaydedilemez; sebep Windhawk günlüğüne yazılır.
- hotkeyModifiers: ctrl_alt
  $name: Hotkey modifier keys
  $name:tr-TR: Kısayol değiştirici tuşları
  $description: Windows reports AltGr as Ctrl+Alt. If your keyboard layout types characters with AltGr, pick a combination without Alt.
  $description:tr-TR: Windows, AltGr tuşunu Ctrl+Alt olarak bildirir. Klavye düzeniniz AltGr ile karakter yazıyorsa Alt içermeyen bir birleşim seçin.
  $options:
  - ctrl_alt: Ctrl + Alt
  - ctrl_shift: Ctrl + Shift
  - ctrl_alt_shift: Ctrl + Alt + Shift
  - win_shift: Win + Shift
  $options:tr-TR:
  - ctrl_alt: Ctrl + Alt
  - ctrl_shift: Ctrl + Shift
  - ctrl_alt_shift: Ctrl + Alt + Shift
  - win_shift: Win + Shift
- hotkeyKey: W
  $name: Hotkey key (a letter A-Z or a digit 0-9)
  $name:tr-TR: Kısayol tuşu (A-Z arası harf veya 0-9 arası rakam)
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <shellapi.h>
#include <sddl.h>
#include <commctrl.h>
#include <shellscalingapi.h>
#include <dwmapi.h>
#include <mmsystem.h>
#include <winhttp.h>
#include <objidl.h>
#include <gdiplus.h>

#include <algorithm>
#include <atomic>
#include <cctype>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cwctype>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.Media.Control.h>

using namespace Gdiplus;
namespace wmc = winrt::Windows::Media::Control;
namespace wss = winrt::Windows::Storage::Streams;

extern "C" IMAGE_DOS_HEADER __ImageBase;  // this mod's own module

namespace {

// ---------------------------------------------------------------- language
struct Lang {
    const wchar_t* id;      // value of the "language" setting
    const wchar_t* locale;  // locale name for day and month names
    const wchar_t* music;
    const wchar_t* playing;
    const wchar_t* paused;
    const wchar_t* idle;
};

const Lang kLangs[] = {
    {L"en", L"en-US", L"Music", L"Now playing", L"Paused", L"Nothing playing"},
    {L"tr", L"tr-TR", L"Müzik", L"Şu an çalıyor", L"Duraklatıldı", L"Çalan bir şey yok"},
    {L"de", L"de-DE", L"Musik", L"Läuft gerade", L"Pausiert", L"Keine Wiedergabe"},
    {L"fr", L"fr-FR", L"Musique", L"En cours de lecture", L"En pause", L"Aucune lecture"},
    {L"es", L"es-ES", L"Música", L"Reproduciendo", L"En pausa", L"Nada sonando"},
    {L"it", L"it-IT", L"Musica", L"In riproduzione", L"In pausa", L"Nessuna riproduzione"},
    {L"pt", L"pt-BR", L"Música", L"Tocando agora", L"Pausado", L"Nada tocando"},
    {L"nl", L"nl-NL", L"Muziek", L"Nu aan het afspelen", L"Gepauzeerd", L"Er speelt niets"},
    {L"pl", L"pl-PL", L"Muzyka", L"Teraz odtwarzane", L"Wstrzymano", L"Brak odtwarzania"},
    {L"ru", L"ru-RU", L"Музыка", L"Сейчас играет", L"Пауза", L"Ничего не играет"},
    {L"ja", L"ja-JP", L"ミュージック", L"再生中", L"一時停止中", L"再生中の曲はありません"},
    {L"ko", L"ko-KR", L"음악", L"지금 재생 중", L"일시 정지됨", L"재생 중인 항목 없음"},
    {L"zh-CN", L"zh-CN", L"音乐", L"正在播放", L"已暂停", L"没有正在播放的内容"},
    {L"zh-TW", L"zh-TW", L"音樂", L"正在播放", L"已暫停", L"沒有正在播放的內容"},
    {L"uk", L"uk-UA", L"Музика", L"Зараз грає", L"Пауза", L"Нічого не грає"},
    {L"cs", L"cs-CZ", L"Hudba", L"Právě hraje", L"Pozastaveno", L"Nic nehraje"},
    {L"sv", L"sv-SE", L"Musik", L"Spelas nu", L"Pausad", L"Inget spelas"},
    {L"da", L"da-DK", L"Musik", L"Afspiller nu", L"På pause", L"Intet spiller"},
    {L"nb", L"nb-NO", L"Musikk", L"Spilles nå", L"Satt på pause", L"Ingenting spilles"},
    {L"fi", L"fi-FI", L"Musiikki", L"Nyt soi", L"Tauolla", L"Ei soitettavaa"},
    {L"el", L"el-GR", L"Μουσική", L"Αναπαραγωγή τώρα", L"Σε παύση", L"Καμία αναπαραγωγή"},
    {L"hu", L"hu-HU", L"Zene", L"Most szól", L"Szüneteltetve", L"Nem szól semmi"},
    {L"ro", L"ro-RO", L"Muzică", L"Se redă acum", L"În pauză", L"Nimic în redare"},
    {L"id", L"id-ID", L"Musik", L"Sedang diputar", L"Dijeda", L"Tidak ada yang diputar"},
    {L"vi", L"vi-VN", L"Nhạc", L"Đang phát", L"Đã tạm dừng", L"Không có gì đang phát"},
    {L"th", L"th-TH", L"เพลง", L"กำลังเล่น", L"หยุดชั่วคราว", L"ไม่มีเพลงที่เล่นอยู่"},
    {L"hi", L"hi-IN", L"संगीत", L"अभी चल रहा है", L"रुका हुआ", L"कुछ नहीं चल रहा"},
    {L"bg", L"bg-BG", L"Музика", L"Възпроизвежда се", L"На пауза", L"Нищо не се възпроизвежда"},
};

struct UiText {
    const wchar_t* pageClock;
    const wchar_t* pageCalendar;
    const wchar_t* pageMusic;
    const wchar_t* pageWeather;
    const wchar_t* pageNotes;
    const wchar_t* editWidgets;
    const wchar_t* doneEditing;
    const wchar_t* lockPages;
    const wchar_t* done;
    const wchar_t* newNote;
    const wchar_t* openNotesFile;
    const wchar_t* showInFolder;
    const wchar_t* menuEdit;
    const wchar_t* menuCopy;
    const wchar_t* menuPin;
    const wchar_t* menuUnpin;
    const wchar_t* menuDelete;
    const wchar_t* undo;
    const wchar_t* noteDeleted;
    const wchar_t* editingNote;
    const wchar_t* editHint;
    const wchar_t* edited;
    const wchar_t* placeholder;
    const wchar_t* noNotes;
    const wchar_t* relNow;
    const wchar_t* relMinFmt;
    const wchar_t* relHourFmt;
    const wchar_t* relYesterday;
    const wchar_t* relDayFmt;
    const wchar_t* wxNeedCity;
    const wchar_t* wxLoading;
    const wchar_t* wxNotFound;
    const wchar_t* wxError;
};

const UiText kUiTexts[] = {
    // en
    {L"Clock", L"Calendar", L"Music", L"Weather", L"Notes",
     L"Edit widgets", L"Done editing", L"Lock pages", L"Done",
     L"New note", L"Open notes file", L"Show in folder",
     L"Edit", L"Copy", L"Pin to top", L"Unpin", L"Delete",
     L"Undo", L"Note deleted", L"Editing note", L"Enter save · Esc cancel", L"edited",
     L"Write a note…", L"No notes yet",
     L"now", L"%dm", L"%dh", L"yesterday", L"%dd",
     L"Enter a city in the settings", L"Loading…", L"City not found", L"Weather unavailable"},
    // tr
    {L"Saat", L"Takvim", L"Müzik", L"Hava Durumu", L"Notlar",
     L"Widget'ları düzenle", L"Düzenlemeyi bitir", L"Sayfaları kilitle", L"Bitti",
     L"Yeni not", L"Not dosyasını aç", L"Klasörde göster",
     L"Düzenle", L"Kopyala", L"Başa sabitle", L"Sabitlemeyi kaldır", L"Sil",
     L"Geri al", L"Not silindi", L"Notu düzenle", L"Enter kaydet · Esc iptal", L"düzenlendi",
     L"Yeni not yaz…", L"Henüz not yok",
     L"şimdi", L"%d dk", L"%d sa", L"dün", L"%d g",
     L"Ayarlardan bir şehir girin", L"Yükleniyor…", L"Şehir bulunamadı", L"Hava durumu alınamadı"},
    // de
    {L"Uhr", L"Kalender", L"Musik", L"Wetter", L"Notizen",
     L"Widgets bearbeiten", L"Bearbeitung beenden", L"Seiten sperren", L"Fertig",
     L"Neue Notiz", L"Notizdatei öffnen", L"Im Ordner zeigen",
     L"Bearbeiten", L"Kopieren", L"Oben anheften", L"Lösen", L"Löschen",
     L"Rückgängig", L"Notiz gelöscht", L"Notiz bearbeiten", L"Enter sichern · Esc abbr.", L"bearbeitet",
     L"Notiz schreiben…", L"Noch keine Notizen",
     L"jetzt", L"%d Min.", L"%d Std.", L"gestern", L"%d T.",
     L"Stadt in Einstellungen eingeben", L"Laden…", L"Stadt nicht gefunden", L"Wetter nicht verfügbar"},
    // fr
    {L"Horloge", L"Calendrier", L"Musique", L"Météo", L"Notes",
     L"Modifier les widgets", L"Terminer", L"Verrouiller les pages", L"Terminé",
     L"Nouvelle note", L"Ouvrir le fichier de notes", L"Afficher dans le dossier",
     L"Modifier", L"Copier", L"Épingler en haut", L"Détacher", L"Supprimer",
     L"Annuler", L"Note supprimée", L"Modification", L"Entrée enreg. · Échap", L"modifiée",
     L"Écrire une note…", L"Aucune note",
     L"maintenant", L"%d min", L"%d h", L"hier", L"%d j",
     L"Saisissez une ville dans les paramètres", L"Chargement…", L"Ville introuvable", L"Météo indisponible"},
    // es
    {L"Reloj", L"Calendario", L"Música", L"Tiempo", L"Notas",
     L"Editar widgets", L"Terminar edición", L"Bloquear páginas", L"Listo",
     L"Nueva nota", L"Abrir archivo de notas", L"Mostrar en carpeta",
     L"Editar", L"Copiar", L"Fijar arriba", L"Desfijar", L"Eliminar",
     L"Deshacer", L"Nota eliminada", L"Editando nota", L"Enter guardar · Esc canc.", L"editada",
     L"Escribe una nota…", L"Sin notas aún",
     L"ahora", L"%d min", L"%d h", L"ayer", L"%d d",
     L"Introduce una ciudad en ajustes", L"Cargando…", L"Ciudad no encontrada", L"Tiempo no disponible"},
    // it
    {L"Orologio", L"Calendario", L"Musica", L"Meteo", L"Note",
     L"Modifica widget", L"Fine modifica", L"Blocca pagine", L"Fine",
     L"Nuova nota", L"Apri file delle note", L"Mostra nella cartella",
     L"Modifica", L"Copia", L"Fissa in alto", L"Rimuovi fissaggio", L"Elimina",
     L"Annulla", L"Nota eliminata", L"Modifica nota", L"Invio salva · Esc annulla", L"modificata",
     L"Scrivi una nota…", L"Nessuna nota",
     L"ora", L"%d min", L"%d h", L"ieri", L"%d g",
     L"Inserisci una città nelle impostazioni", L"Caricamento…", L"Città non trovata", L"Meteo non disponibile"},
    // pt-BR
    {L"Relógio", L"Calendário", L"Música", L"Tempo", L"Notas",
     L"Editar widgets", L"Concluir edição", L"Bloquear páginas", L"Pronto",
     L"Nova nota", L"Abrir arquivo de notas", L"Mostrar na pasta",
     L"Editar", L"Copiar", L"Fixar no topo", L"Desafixar", L"Excluir",
     L"Desfazer", L"Nota excluída", L"Editando nota", L"Enter salvar · Esc canc.", L"editada",
     L"Escreva uma nota…", L"Nenhuma nota ainda",
     L"agora", L"%d min", L"%d h", L"ontem", L"%d d",
     L"Digite uma cidade nas configurações", L"Carregando…", L"Cidade não encontrada", L"Clima indisponível"},
    // nl
    {L"Klok", L"Agenda", L"Muziek", L"Weer", L"Notities",
     L"Widgets bewerken", L"Klaar met bewerken", L"Pagina's vergrendelen", L"Gereed",
     L"Nieuwe notitie", L"Notitiebestand openen", L"Tonen in map",
     L"Bewerken", L"Kopiëren", L"Vastmaken", L"Losmaken", L"Verwijderen",
     L"Herstel", L"Notitie verwijderd", L"Notitie bewerken", L"Enter opslaan · Esc ann.", L"bewerkt",
     L"Schrijf een notitie…", L"Nog geen notities",
     L"nu", L"%d min", L"%d u", L"gisteren", L"%d d",
     L"Voer een stad in bij instellingen", L"Laden…", L"Stad niet gevonden", L"Weer niet beschikbaar"},
    // pl
    {L"Zegar", L"Kalendarz", L"Muzyka", L"Pogoda", L"Notatki",
     L"Edytuj widżety", L"Zakończ edycję", L"Zablokuj strony", L"Gotowe",
     L"Nowa notatka", L"Otwórz plik notatek", L"Pokaż w folderze",
     L"Edytuj", L"Kopiuj", L"Przypnij na górze", L"Odepnij", L"Usuń",
     L"Cofnij", L"Usunięto notatkę", L"Edycja notatki", L"Enter zapisz · Esc anuluj", L"edytowano",
     L"Napisz notatkę…", L"Brak notatek",
     L"teraz", L"%d min", L"%d godz.", L"wczoraj", L"%d d",
     L"Wpisz miasto w ustawieniach", L"Ładowanie…", L"Nie znaleziono miasta", L"Pogoda niedostępna"},
    // ru
    {L"Часы", L"Календарь", L"Музыка", L"Погода", L"Заметки",
     L"Настроить виджеты", L"Готово", L"Закрепить страницы", L"Готово",
     L"Новая заметка", L"Открыть файл заметок", L"Показать в папке",
     L"Изменить", L"Копировать", L"Закрепить сверху", L"Открепить", L"Удалить",
     L"Отмена", L"Заметка удалена", L"Правка заметки", L"Enter сохр. · Esc отмена", L"изм.",
     L"Напишите заметку…", L"Пока нет заметок",
     L"сейчас", L"%d мин", L"%d ч", L"вчера", L"%d д",
     L"Укажите город в настройках", L"Загрузка…", L"Город не найден", L"Погода недоступна"},
    // ja
    {L"時計", L"カレンダー", L"ミュージック", L"天気", L"メモ",
     L"ウィジェットを編集", L"編集を完了", L"ページをロック", L"完了",
     L"新規メモ", L"メモファイルを開く", L"フォルダーに表示",
     L"編集", L"コピー", L"上部に固定", L"固定を解除", L"削除",
     L"元に戻す", L"メモを削除しました", L"メモを編集中", L"Enter 保存 · Esc キャンセル", L"編集済み",
     L"メモを入力…", L"メモはまだありません",
     L"今", L"%d分", L"%d時間", L"昨日", L"%d日",
     L"設定で都市を入力", L"読み込み中…", L"都市が見つかりません", L"天気を取得できません"},
    // ko
    {L"시계", L"달력", L"음악", L"날씨", L"메모",
     L"위젯 편집", L"편집 완료", L"페이지 잠금", L"완료",
     L"새 메모", L"메모 파일 열기", L"폴더에서 보기",
     L"편집", L"복사", L"상단에 고정", L"고정 해제", L"삭제",
     L"되돌리기", L"메모 삭제됨", L"메모 편집 중", L"Enter 저장 · Esc 취소", L"편집됨",
     L"메모 작성…", L"메모가 없습니다",
     L"방금", L"%d분", L"%d시간", L"어제", L"%d일",
     L"설정에서 도시를 입력하세요", L"불러오는 중…", L"도시를 찾을 수 없음", L"날씨 정보 없음"},
    // zh-CN
    {L"时钟", L"日历", L"音乐", L"天气", L"备忘录",
     L"编辑小组件", L"完成编辑", L"锁定页面", L"完成",
     L"新建备忘录", L"打开备忘录文件", L"在文件夹中显示",
     L"编辑", L"复制", L"置顶", L"取消置顶", L"删除",
     L"撤销", L"已删除备忘录", L"正在编辑", L"Enter 保存 · Esc 取消", L"已编辑",
     L"写一条备忘…", L"暂无备忘录",
     L"刚刚", L"%d分钟", L"%d小时", L"昨天", L"%d天",
     L"请在设置中输入城市", L"加载中…", L"未找到城市", L"无法获取天气"},
    // zh-TW
    {L"時鐘", L"行事曆", L"音樂", L"天氣", L"備忘錄",
     L"編輯小工具", L"完成編輯", L"鎖定頁面", L"完成",
     L"新增備忘錄", L"開啟備忘錄檔案", L"在資料夾中顯示",
     L"編輯", L"複製", L"置頂", L"取消置頂", L"刪除",
     L"復原", L"已刪除備忘錄", L"正在編輯", L"Enter 儲存 · Esc 取消", L"已編輯",
     L"輸入備忘…", L"尚無備忘錄",
     L"剛剛", L"%d分鐘", L"%d小時", L"昨天", L"%d天",
     L"請在設定中輸入城市", L"載入中…", L"找不到城市", L"無法取得天氣"},
    // uk
    {L"Годинник", L"Календар", L"Музика", L"Погода", L"Нотатки",
     L"Змінити віджети", L"Завершити", L"Заблокувати сторінки", L"Готово",
     L"Нова нотатка", L"Відкрити файл нотаток", L"Показати в папці",
     L"Змінити", L"Копіювати", L"Закріпити вгорі", L"Відкріпити", L"Видалити",
     L"Відміна", L"Нотатку видалено", L"Правка нотатки", L"Enter збер. · Esc скас.", L"зм.",
     L"Напишіть нотатку…", L"Нотаток ще немає",
     L"зараз", L"%d хв", L"%d год", L"вчора", L"%d д",
     L"Вкажіть місто в налаштуваннях", L"Завантаження…", L"Місто не знайдено", L"Погода недоступна"},
    // cs
    {L"Hodiny", L"Kalendář", L"Hudba", L"Počasí", L"Poznámky",
     L"Upravit widgety", L"Dokončit úpravy", L"Zamknout stránky", L"Hotovo",
     L"Nová poznámka", L"Otevřít soubor poznámek", L"Zobrazit ve složce",
     L"Upravit", L"Kopírovat", L"Připnout nahoru", L"Odepnout", L"Smazat",
     L"Zpět", L"Poznámka smazána", L"Úprava poznámky", L"Enter uložit · Esc zrušit", L"upraveno",
     L"Napište poznámku…", L"Zatím žádné poznámky",
     L"teď", L"%d min", L"%d h", L"včera", L"%d d",
     L"Zadejte město v nastavení", L"Načítání…", L"Město nenalezeno", L"Počasí nedostupné"},
    // sv
    {L"Klocka", L"Kalender", L"Musik", L"Väder", L"Anteckningar",
     L"Redigera widgetar", L"Klar med redigering", L"Lås sidor", L"Klar",
     L"Ny anteckning", L"Öppna anteckningsfil", L"Visa i mapp",
     L"Redigera", L"Kopiera", L"Fäst överst", L"Lossa", L"Radera",
     L"Ångra", L"Anteckning raderad", L"Redigerar", L"Enter spara · Esc avbryt", L"ändrad",
     L"Skriv en anteckning…", L"Inga anteckningar än",
     L"nu", L"%d min", L"%d tim", L"igår", L"%d d",
     L"Ange en stad i inställningarna", L"Läser in…", L"Staden hittades inte", L"Väder ej tillgängligt"},
    // da
    {L"Ur", L"Kalender", L"Musik", L"Vejr", L"Noter",
     L"Rediger widgets", L"Afslut redigering", L"Lås sider", L"Færdig",
     L"Ny note", L"Åbn notefil", L"Vis i mappe",
     L"Rediger", L"Kopiér", L"Fastgør øverst", L"Frigør", L"Slet",
     L"Fortryd", L"Note slettet", L"Redigerer note", L"Enter gem · Esc annuller", L"redigeret",
     L"Skriv en note…", L"Ingen noter endnu",
     L"nu", L"%d min", L"%d t", L"i går", L"%d d",
     L"Indtast en by i indstillinger", L"Indlæser…", L"By ikke fundet", L"Vejr utilgængeligt"},
    // nb
    {L"Klokke", L"Kalender", L"Musikk", L"Vær", L"Notater",
     L"Rediger widgeter", L"Fullfør redigering", L"Lås sider", L"Ferdig",
     L"Nytt notat", L"Åpne notatfil", L"Vis i mappe",
     L"Rediger", L"Kopier", L"Fest øverst", L"Løsne", L"Slett",
     L"Angre", L"Notat slettet", L"Redigerer notat", L"Enter lagre · Esc avbryt", L"redigert",
     L"Skriv et notat…", L"Ingen notater ennå",
     L"nå", L"%d min", L"%d t", L"i går", L"%d d",
     L"Skriv inn en by i innstillinger", L"Laster…", L"Fant ikke byen", L"Vær utilgjengelig"},
    // fi
    {L"Kello", L"Kalenteri", L"Musiikki", L"Sää", L"Muistiinpanot",
     L"Muokkaa widgetejä", L"Lopeta muokkaus", L"Lukitse sivut", L"Valmis",
     L"Uusi muistiinpano", L"Avaa muistiinpanotiedosto", L"Näytä kansiossa",
     L"Muokkaa", L"Kopioi", L"Kiinnitä ylös", L"Irrota", L"Poista",
     L"Kumoa", L"Poistettu", L"Muokataan", L"Enter tall. · Esc peru", L"muokattu",
     L"Kirjoita muistiinpano…", L"Ei muistiinpanoja",
     L"nyt", L"%d min", L"%d t", L"eilen", L"%d pv",
     L"Anna kaupunki asetuksissa", L"Ladataan…", L"Kaupunkia ei löytynyt", L"Sää ei saatavilla"},
    // el
    {L"Ρολόι", L"Ημερολόγιο", L"Μουσική", L"Καιρός", L"Σημειώσεις",
     L"Επεξεργασία widget", L"Τέλος επεξεργασίας", L"Κλείδωμα σελίδων", L"Τέλος",
     L"Νέα σημείωση", L"Άνοιγμα αρχείου σημειώσεων", L"Εμφάνιση σε φάκελο",
     L"Επεξεργασία", L"Αντιγραφή", L"Καρφίτσωμα", L"Ξεκαρφίτσωμα", L"Διαγραφή",
     L"Αναίρεση", L"Διαγράφηκε", L"Επεξεργασία", L"Enter αποθ. · Esc άκυρο", L"τροπ.",
     L"Γράψτε μια σημείωση…", L"Καμία σημείωση",
     L"τώρα", L"%d λ.", L"%d ώ.", L"χθες", L"%d ημ.",
     L"Εισάγετε πόλη στις ρυθμίσεις", L"Φόρτωση…", L"Η πόλη δεν βρέθηκε", L"Μη διαθέσιμος καιρός"},
    // hu
    {L"Óra", L"Naptár", L"Zene", L"Időjárás", L"Jegyzetek",
     L"Widgetek szerkesztése", L"Szerkesztés vége", L"Oldalak zárolása", L"Kész",
     L"Új jegyzet", L"Jegyzetfájl megnyitása", L"Megjelenítés mappában",
     L"Szerkesztés", L"Másolás", L"Rögzítés felül", L"Feloldás", L"Törlés",
     L"Vissza", L"Jegyzet törölve", L"Szerkesztés", L"Enter mentés · Esc mégse", L"szerk.",
     L"Írjon egy jegyzetet…", L"Még nincs jegyzet",
     L"most", L"%d p", L"%d ó", L"tegnap", L"%d n",
     L"Adjon meg várost a beállításokban", L"Betöltés…", L"Város nem található", L"Időjárás nem elérhető"},
    // ro
    {L"Ceas", L"Calendar", L"Muzică", L"Vreme", L"Notițe",
     L"Editează widgeturile", L"Termină editarea", L"Blochează paginile", L"Gata",
     L"Notiță nouă", L"Deschide fișierul de notițe", L"Arată în folder",
     L"Editează", L"Copiază", L"Fixează sus", L"Anulează fixarea", L"Șterge",
     L"Anulează", L"Notiță ștearsă", L"Editare notiță", L"Enter salv. · Esc anul.", L"editată",
     L"Scrie o notiță…", L"Nicio notiță încă",
     L"acum", L"%d min", L"%d h", L"ieri", L"%d z",
     L"Introduceți un oraș în setări", L"Se încarcă…", L"Oraș negăsit", L"Vreme indisponibilă"},
    // id
    {L"Jam", L"Kalender", L"Musik", L"Cuaca", L"Catatan",
     L"Edit widget", L"Selesai mengedit", L"Kunci halaman", L"Selesai",
     L"Catatan baru", L"Buka file catatan", L"Tampilkan di folder",
     L"Edit", L"Salin", L"Sematkan di atas", L"Lepas sematan", L"Hapus",
     L"Urungkan", L"Catatan dihapus", L"Mengedit catatan", L"Enter simpan · Esc batal", L"diedit",
     L"Tulis catatan…", L"Belum ada catatan",
     L"baru saja", L"%d mnt", L"%d jam", L"kemarin", L"%d hr",
     L"Masukkan kota di pengaturan", L"Memuat…", L"Kota tidak ditemukan", L"Cuaca tidak tersedia"},
    // vi
    {L"Đồng hồ", L"Lịch", L"Nhạc", L"Thời tiết", L"Ghi chú",
     L"Sửa tiện ích", L"Xong chỉnh sửa", L"Khóa trang", L"Xong",
     L"Ghi chú mới", L"Mở tệp ghi chú", L"Hiện trong thư mục",
     L"Sửa", L"Sao chép", L"Ghim lên đầu", L"Bỏ ghim", L"Xóa",
     L"Hoàn tác", L"Đã xóa ghi chú", L"Đang sửa ghi chú", L"Enter lưu · Esc hủy", L"đã sửa",
     L"Viết ghi chú…", L"Chưa có ghi chú",
     L"vừa xong", L"%d phút", L"%d giờ", L"hôm qua", L"%d ngày",
     L"Nhập thành phố trong cài đặt", L"Đang tải…", L"Không tìm thấy thành phố", L"Không có dữ liệu thời tiết"},
    // th
    {L"นาฬิกา", L"ปฏิทิน", L"เพลง", L"อากาศ", L"โน้ต",
     L"แก้ไขวิดเจ็ต", L"เสร็จสิ้นการแก้ไข", L"ล็อกหน้า", L"เสร็จ",
     L"โน้ตใหม่", L"เปิดไฟล์โน้ต", L"แสดงในโฟลเดอร์",
     L"แก้ไข", L"คัดลอก", L"ปักหมุดไว้บนสุด", L"เลิกปักหมุด", L"ลบ",
     L"เลิกทำ", L"ลบโน้ตแล้ว", L"กำลังแก้ไขโน้ต", L"Enter บันทึก · Esc ยกเลิก", L"แก้ไขแล้ว",
     L"เขียนโน้ต…", L"ยังไม่มีโน้ต",
     L"ตอนนี้", L"%d นาที", L"%d ชม.", L"เมื่อวาน", L"%d วัน",
     L"ใส่ชื่อเมืองในการตั้งค่า", L"กำลังโหลด…", L"ไม่พบเมือง", L"ไม่สามารถโหลดอากาศได้"},
    // hi
    {L"घड़ी", L"कैलेंडर", L"संगीत", L"मौसम", L"नोट्स",
     L"विजेट संपादित करें", L"संपादन पूर्ण", L"पेज लॉक करें", L"पूर्ण",
     L"नया नोट", L"नोट्स फ़ाइल खोलें", L"फ़ोल्डर में दिखाएं",
     L"संपादित करें", L"कॉपी करें", L"शीर्ष पर पिन करें", L"अनपिन करें", L"हटाएं",
     L"पूर्ववत", L"नोट हटाया गया", L"नोट संपादन", L"Enter सहेजें · Esc रद्द", L"संपादित",
     L"नोट लिखें…", L"अभी कोई नोट नहीं",
     L"अभी", L"%d मि", L"%d घं", L"कल", L"%d दि",
     L"सेटिंग में शहर दर्ज करें", L"लोड हो रहा है…", L"शहर नहीं मिला", L"मौसम उपलब्ध नहीं"},
    // bg
    {L"Часовник", L"Календар", L"Музика", L"Време", L"Бележки",
     L"Редактиране на джаджи", L"Край на редакцията", L"Заключи страниците", L"Готово",
     L"Нова бележка", L"Отвори файла с бележки", L"Покажи в папка",
     L"Редактирай", L"Копирай", L"Закачи отгоре", L"Откачи", L"Изтрий",
     L"Отмяна", L"Бележката е изтрита", L"Редакция", L"Enter запази · Esc отказ", L"ред.",
     L"Напишете бележка…", L"Няма бележки",
     L"сега", L"%d мин", L"%d ч", L"вчера", L"%d д",
     L"Въведете град в настройките", L"Зареждане…", L"Градът не е намерен", L"Няма данни за времето"},
};
static_assert(ARRAYSIZE(kUiTexts) == ARRAYSIZE(kLangs), "kUiTexts must match kLangs");

const Lang* g_lang = &kLangs[0];
const UiText* g_ui = &kUiTexts[0];
const wchar_t* g_dateLoc = L"en-US";
int g_firstDow = 0;  // first calendar column: 0 = Monday ... 6 = Sunday

const Lang* FindLang(const wchar_t* id) {
    for (const Lang& l : kLangs)
        if (wcscmp(l.id, id) == 0) return &l;
    return nullptr;
}

// Windows display language -> one of the supported languages (English if none).
const Lang* SystemLang() {
    LANGID id = GetUserDefaultUILanguage();
    const wchar_t* pick = L"en";
    switch (PRIMARYLANGID(id)) {
        case LANG_TURKISH: pick = L"tr"; break;
        case LANG_GERMAN: pick = L"de"; break;
        case LANG_FRENCH: pick = L"fr"; break;
        case LANG_SPANISH: pick = L"es"; break;
        case LANG_ITALIAN: pick = L"it"; break;
        case LANG_PORTUGUESE: pick = L"pt"; break;
        case LANG_DUTCH: pick = L"nl"; break;
        case LANG_POLISH: pick = L"pl"; break;
        case LANG_RUSSIAN: pick = L"ru"; break;
        case LANG_JAPANESE: pick = L"ja"; break;
        case LANG_KOREAN: pick = L"ko"; break;
        case LANG_UKRAINIAN: pick = L"uk"; break;
        case LANG_CZECH: pick = L"cs"; break;
        case LANG_SWEDISH: pick = L"sv"; break;
        case LANG_DANISH: pick = L"da"; break;
        case LANG_NORWEGIAN: pick = L"nb"; break;
        case LANG_FINNISH: pick = L"fi"; break;
        case LANG_GREEK: pick = L"el"; break;
        case LANG_HUNGARIAN: pick = L"hu"; break;
        case LANG_ROMANIAN: pick = L"ro"; break;
        case LANG_INDONESIAN: pick = L"id"; break;
        case LANG_VIETNAMESE: pick = L"vi"; break;
        case LANG_THAI: pick = L"th"; break;
        case LANG_HINDI: pick = L"hi"; break;
        case LANG_BULGARIAN: pick = L"bg"; break;
        case LANG_CHINESE: {
            WORD sub = SUBLANGID(id);
            bool traditional = sub == SUBLANG_CHINESE_TRADITIONAL ||
                               sub == SUBLANG_CHINESE_HONGKONG || sub == SUBLANG_CHINESE_MACAU;
            pick = traditional ? L"zh-TW" : L"zh-CN";
            break;
        }
    }
    return FindLang(pick);
}

void SelectLanguage(const wchar_t* setting) {
    const Lang* l = nullptr;
    if (setting && *setting && wcscmp(setting, L"auto") != 0) l = FindLang(setting);
    bool automatic = !l;
    if (!l) l = SystemLang();
    if (!l) l = &kLangs[0];
    g_lang = l;
    size_t idx = (size_t)(l - kLangs);
    g_ui = (idx < ARRAYSIZE(kUiTexts)) ? &kUiTexts[idx] : &kUiTexts[0];
    g_dateLoc = l->locale;

    // The week start is a Windows regional setting; follow it in automatic mode.
    DWORD v = 0;
    if (GetLocaleInfoEx(automatic ? LOCALE_NAME_USER_DEFAULT : l->locale,
                        LOCALE_IFIRSTDAYOFWEEK | LOCALE_RETURN_NUMBER, (LPWSTR)&v,
                        sizeof(v) / sizeof(wchar_t)) &&
        v <= 6)
        g_firstDow = (int)v;
    else
        g_firstDow = 0;
}

std::wstring Upper(const wchar_t* s) {
    wchar_t out[96] = L"";
    if (!LCMapStringEx(g_dateLoc, LCMAP_UPPERCASE | LCMAP_LINGUISTIC_CASING, s, -1, out, 96,
                       nullptr, nullptr, 0))
        return s;
    return out;
}

// ---------------------------------------------------------------- settings
// setting "browserMedia": 0 = show, 1 = hide, 2 = auto (music only) (read by the media thread)
std::atomic<int> g_browserMode{0};

enum { C_CLOCK, C_CAL, C_MUSIC, C_COUNT };
enum PageId { P_CLOCK, P_CAL, P_MUSIC, P_WEATHER, P_NOTES, P_COUNT };

// Weather: -1 = off (the default, and then nothing is ever sent over the network and the
// Weather page is omitted from the stacks); 0..2 = enabled, and that cell starts on Weather.
std::atomic<int> g_wxSlot{-1};
struct WxCfg {
    int slot = -1;
    std::wstring city;
    std::wstring lang;  // language code sent to the geocoder (only localizes the place name)
    bool fahrenheit = false;
};
WxCfg g_wxCfg;            // guarded by g_wxMx
std::mutex g_wxMx;
HANDLE g_wxEvt = nullptr;     // auto-reset: the settings changed, the weather thread should re-read
HANDLE g_wxThread = nullptr;

struct Settings {
    bool vertical = false;
    bool defaultVertical = false;
    bool light = false;
    bool bottom = false;
    bool topmost = false;
    int margin = 16;
    int opacity = 15;
    int blur = 10;
    bool hotkeyOn = true;
    UINT hotkeyMods = MOD_CONTROL | MOD_ALT;
    UINT hotkeyVk = 'W';
} g_set;

void LoadSettings() {
    PCWSTR orientation = Wh_GetStringSetting(L"orientation");
    g_set.defaultVertical = orientation && !wcscmp(orientation, L"vertical");
    g_set.vertical = g_set.defaultVertical;
    Wh_FreeStringSetting(orientation);
    PCWSTR theme = Wh_GetStringSetting(L"theme");
    g_set.light = theme && !wcscmp(theme, L"light");
    Wh_FreeStringSetting(theme);
    PCWSTR pos = Wh_GetStringSetting(L"position");
    g_set.bottom = pos && wcscmp(pos, L"bottom") == 0;
    Wh_FreeStringSetting(pos);

    PCWSTR layer = Wh_GetStringSetting(L"layer");
    g_set.topmost = layer && wcscmp(layer, L"top") == 0;
    Wh_FreeStringSetting(layer);

    g_set.margin = Wh_GetIntSetting(L"margin");
    if (g_set.margin <= 0) g_set.margin = 16;
    if (g_set.margin > 400) g_set.margin = 400;

    g_set.opacity = std::clamp(Wh_GetIntSetting(L"opacity"), 0, 100);
    g_set.blur = std::clamp(Wh_GetIntSetting(L"blur"), 0, 100);

    g_set.hotkeyOn = Wh_GetIntSetting(L"hotkeyEnabled") != 0;

    PCWSTR mods = Wh_GetStringSetting(L"hotkeyModifiers");
    g_set.hotkeyMods = MOD_CONTROL | MOD_ALT;
    if (mods) {
        if (wcscmp(mods, L"ctrl_shift") == 0) g_set.hotkeyMods = MOD_CONTROL | MOD_SHIFT;
        else if (wcscmp(mods, L"ctrl_alt_shift") == 0)
            g_set.hotkeyMods = MOD_CONTROL | MOD_ALT | MOD_SHIFT;
        else if (wcscmp(mods, L"win_shift") == 0) g_set.hotkeyMods = MOD_WIN | MOD_SHIFT;
    }
    Wh_FreeStringSetting(mods);

    PCWSTR key = Wh_GetStringSetting(L"hotkeyKey");
    g_set.hotkeyVk = 'W';
    if (key) {
        wchar_t c = key[0];
        if (c >= L'a' && c <= L'z') c = (wchar_t)(c - L'a' + L'A');
        if ((c >= L'A' && c <= L'Z') || (c >= L'0' && c <= L'9')) g_set.hotkeyVk = (UINT)c;
    }
    Wh_FreeStringSetting(key);

    PCWSTR bm = Wh_GetStringSetting(L"browserMedia");
    g_browserMode = !bm ? 0 : wcscmp(bm, L"hide") == 0 ? 1 : wcscmp(bm, L"auto") == 0 ? 2 : 0;
    Wh_FreeStringSetting(bm);

    PCWSTR lang = Wh_GetStringSetting(L"language");
    SelectLanguage(lang);  // before the weather config below, which carries the language code
    Wh_FreeStringSetting(lang);

    {
        PCWSTR ws = Wh_GetStringSetting(L"weatherSlot");
        int slot = -1;
        if (ws) {
            if (wcscmp(ws, L"clock") == 0) slot = C_CLOCK;
            else if (wcscmp(ws, L"calendar") == 0) slot = C_CAL;
            else if (wcscmp(ws, L"music") == 0) slot = C_MUSIC;
        }
        Wh_FreeStringSetting(ws);
        PCWSTR wc = Wh_GetStringSetting(L"weatherCity");
        std::wstring city = wc ? wc : L"";
        Wh_FreeStringSetting(wc);
        while (!city.empty() && iswspace(city.back())) city.pop_back();
        size_t lead = 0;
        while (lead < city.size() && iswspace(city[lead])) lead++;
        city.erase(0, lead);
        {
            std::lock_guard<std::mutex> lk(g_wxMx);
            g_wxCfg.slot = slot;
            g_wxCfg.city = city;
            g_wxCfg.lang = g_lang->id;
            size_t dash = g_wxCfg.lang.find(L'-');
            if (dash != std::wstring::npos) g_wxCfg.lang.resize(dash);
            g_wxCfg.fahrenheit = Wh_GetIntSetting(L"weatherFahrenheit") != 0;
        }
        g_wxSlot = slot;
        if (g_wxEvt) SetEvent(g_wxEvt);
    }

}

// ---------------------------------------------------------------- state
const float kCellW[C_COUNT] = {116, 236, 290};
enum { B_PREV, B_PLAY, B_NEXT, B_COUNT };

std::atomic<HWND> g_hwnd{nullptr};
HANDLE g_uiReady = nullptr;  // manual-reset event: set once the window exists
HANDLE g_thread = nullptr;
ULONG_PTR g_gdiTok = 0;

float S = 1.0f;       // DPI scale
float M = 8;          // window margin (px)
int W = 0, H = 0;     // window size
int g_winX = 0, g_winY = 0;
RectF g_bar;          // bar in window coordinates
RectF g_cell[C_COUNT];
RECT g_mon = {0, 0, 1920, 1080};

HDC g_memDC = nullptr;
HBITMAP g_dib = nullptr, g_oldBmp = nullptr;
void* g_bits = nullptr;
std::unique_ptr<Bitmap> g_frame, g_glass;
std::unique_ptr<Font> fNum, fTitle, fLabel, fSmall, fSmallB, fTiny, fNumeral, fSym, fTemp, fNotesHead;

// ---- high-resolution timing & dark native menus (UI thread only)
double NowSec() {
    static LARGE_INTEGER freq = []() {
        LARGE_INTEGER f = {};
        QueryPerformanceFrequency(&f);
        if (f.QuadPart <= 0) f.QuadPart = 1;
        return f;
    }();
    LARGE_INTEGER cur = {};
    QueryPerformanceCounter(&cur);
    return (double)cur.QuadPart / (double)freq.QuadPart;
}

bool g_hiResPeriodOn = false;
void SetHiResPeriod(bool on) {
    if (on == g_hiResPeriodOn) return;
    if (on) timeBeginPeriod(1);
    else timeEndPeriod(1);
    g_hiResPeriodOn = on;
}

void InitDarkMenus() {
    static bool done = false;
    if (done) return;
    done = true;
    HMODULE ux = LoadLibraryW(L"uxtheme.dll");
    if (!ux) return;
    using SetPreferredAppMode_t = int(WINAPI*)(int);
    using FlushMenuThemes_t = void(WINAPI*)();
    auto setMode = (SetPreferredAppMode_t)GetProcAddress(ux, MAKEINTRESOURCEA(135));
    auto flush = (FlushMenuThemes_t)GetProcAddress(ux, MAKEINTRESOURCEA(136));
    if (setMode) setMode(1);  // AllowDark
    if (flush) flush();
}

// ---- smart stacks, edit mode & lock (UI thread only)
struct CardCache {
    int page = -1;
    int pad = 0;
    int bw = 0, bh = 0;
    std::unique_ptr<Bitmap> lvl[4];  // 0 = crisp, 1..3 = vertical motion blur levels
    double lastRefresh = 0.0;
    void Reset() {
        page = -1;
        bw = bh = 0;
        for (int i = 0; i < 4; i++) lvl[i].reset();
    }
};

struct CellStack {
    int page = P_CLOCK;
    int fromPage = P_CLOCK;
    int fromIdx = 0;
    int toIdx = 0;
    int dir = 1;  // +1 = wheel down (next, moves up), -1 = wheel up (prev, moves down)
    bool anim = false;
    double animStart = 0.0;
    float animT = 1.0f;
    int wheelAccum = 0;
    int queuedDir = 0;  // at most 1 queued flip while animating
    float outStartDyFrac = 0.0f;
    float outStartScale = 1.0f;
    float outStartAlpha = 1.0f;
    CardCache outCache;
    CardCache inCache;
};
CellStack g_stack[C_COUNT];
int g_barTimer2Ms = 0;  // 0 = off, 10 = card flip, 16 = edit controls and glow
constexpr double kFlipSec = 0.420;
const wchar_t* const kPageKeys[C_COUNT] = {L"page0", L"page1", L"page2"};

bool g_locked = false;
bool g_editMode = false;
double g_editStartTime = 0.0;
bool g_controlsAbove = false;
constexpr float kControlsSpace = 52.0f;
double g_editLastActivity = 0.0;
bool g_barMenuOpen = false;

int g_hoverDotCell = -1;
int g_hoverDotIdx = -1;
bool g_hoverDoneBtn = false;
bool g_pressDoneBtn = false;
bool g_hoverLockBtn = false;
bool g_pressLockBtn = false;

int ActivePageCount() { return g_wxSlot >= 0 ? 5 : 4; }

int ActivePageAt(int idx) {
    static const int kWithWx[5] = {P_CLOCK, P_CAL, P_MUSIC, P_WEATHER, P_NOTES};
    static const int kNoWx[4] = {P_CLOCK, P_CAL, P_MUSIC, P_NOTES};
    int n = ActivePageCount();
    idx = ((idx % n) + n) % n;
    return g_wxSlot >= 0 ? kWithWx[idx] : kNoWx[idx];
}

int IndexOfPage(int page) {
    int n = ActivePageCount();
    for (int i = 0; i < n; i++)
        if (ActivePageAt(i) == page) return i;
    return -1;
}

bool AnyStackAnim() {
    for (int i = 0; i < C_COUNT; i++)
        if (g_stack[i].anim) return true;
    return false;
}

const std::wstring& CurrentUserSid() {
    static const std::wstring sid = []() -> std::wstring {
        HANDLE tok = nullptr;
        if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &tok)) return L"";
        DWORD len = 0;
        std::wstring out;
        if (!GetTokenInformation(tok, TokenUser, nullptr, 0, &len) &&
            GetLastError() == ERROR_INSUFFICIENT_BUFFER && len > 0) {
            std::vector<BYTE> buf(len);
            if (GetTokenInformation(tok, TokenUser, buf.data(), len, &len)) {
                auto* tu = reinterpret_cast<const TOKEN_USER*>(buf.data());
                LPWSTR sidStr = nullptr;
                if (tu->User.Sid && ConvertSidToStringSidW(tu->User.Sid, &sidStr) && sidStr) {
                    out = sidStr;
                    LocalFree(sidStr);
                }
            }
        }
        CloseHandle(tok);
        return out;
    }();
    return sid;
}

std::wstring UserValueKey(const wchar_t* base) {
    const std::wstring& sid = CurrentUserSid();
    return std::wstring(base) + L"-" + sid;
}

int LoadUserInt(const wchar_t* key, int fallback) {
    if (CurrentUserSid().empty()) return fallback;
    return Wh_GetIntValue(UserValueKey(key).c_str(), fallback);
}

void SaveUserInt(const wchar_t* key, int value) {
    if (!CurrentUserSid().empty()) Wh_SetIntValue(UserValueKey(key).c_str(), value);
}

void InitPages() {
    g_locked = LoadUserInt(L"locked", 0) != 0;
    for (int i = 0; i < C_COUNT; i++) {
        int def = (g_wxSlot == i) ? P_WEATHER : i;
        int saved = LoadUserInt(kPageKeys[i], -1);
        int p = (saved >= 0 && saved < P_COUNT && IndexOfPage(saved) >= 0) ? saved : def;
        g_stack[i].page = p;
        g_stack[i].fromPage = p;
        g_stack[i].anim = false;
        g_stack[i].animT = 1.0f;
        g_stack[i].wheelAccum = 0;
        g_stack[i].queuedDir = 0;
    }
}

void SyncPagesAfterSettings() {
    int wx = g_wxSlot;
    for (int i = 0; i < C_COUNT; i++) {
        if (wx < 0 && g_stack[i].page == P_WEATHER) {
            g_stack[i].page = i;
            g_stack[i].fromPage = i;
            g_stack[i].anim = false;
            g_stack[i].queuedDir = 0;
        } else if (wx == i && LoadUserInt(kPageKeys[i], -1) < 0) {
            g_stack[i].page = P_WEATHER;
            g_stack[i].fromPage = P_WEATHER;
            g_stack[i].anim = false;
            g_stack[i].queuedDir = 0;
        }
    }
}

void Render();
void OpenIsland(int cellIdx, int64_t focusNoteId = 0);
void CloseIsland(bool saveDraft);
void DestroyIslandNow(bool saveDraft);
void RenderIsland();
bool IsIslandFastAnim();
bool IsIslandAnyTimerNeeded();
bool IsIslandEditing();
void SyncAnimTimers();
void ApplyZOrder();

int g_hoverCell = -1;
int g_hoverBtn = -1;
int g_hoverNotesCell = -1;
int g_hoverNotesItem = -1;  // -1 = none, -2 = header, >=0 = index in NotesBarLayout::items
int g_pressNotesCell = -1;
int g_pressNotesItem = -1;
bool g_tracking = false;
bool g_peek = false;
int g_lastSec = -1;

// ---- music
struct MediaState {
    bool have = false;
    bool playing = false;
    bool canPrev = false, canNext = false, canToggle = false;
    bool hasTimeline = false;
    bool canSeek = false;  // the player accepts a new playback position
    double pos = 0, dur = 0;
    double start = 0;      // timeline start (seconds); a seek position is start + pos
    ULONGLONG posTick = 0;
    std::wstring title, artist;
    int artGen = 0;
    std::vector<BYTE> art;
};
MediaState g_media;
std::mutex g_mediaMx;
// A global strong reference to an out-of-process WinRT object: never destroyed at
// process exit (releasing the proxy during shutdown can hang).
[[clang::no_destroy]] wmc::GlobalSystemMediaTransportControlsSession g_session{nullptr};
HANDLE g_mediaThread = nullptr;
HANDLE g_stopEvt = nullptr;   // manual-reset: asks the media and weather threads to stop
HANDLE g_cmdEvt = nullptr;    // auto-reset: a button command is waiting for the media thread
std::vector<int> g_cmds;      // pending button commands (guarded by g_mediaMx)
std::atomic<unsigned> g_mediaSeq{0};  // bumped each time the media thread publishes a state

// UI side: a click flips the play/pause icon at once and keeps it until the player
// confirms (or 1.2 s pass), so the bar answers before the player does.
unsigned g_seqSeen = 0;
bool g_optOn = false;
bool g_optPlaying = false;
ULONGLONG g_optUntil = 0;
int g_pressCell = -1; // cell of the music button held down, -1 = none
int g_pressBtn = -1;  // button held down with the mouse, -1 = none

// Seeking on the progress bar (click or drag).
constexpr int kCmdSeek = 100;     // a command value in g_cmds, beside the B_* buttons
int64_t g_seekTicks = 0;          // requested position in 100 ns units (guarded by g_mediaMx)
int g_hoverProgCell = -1;         // cell whose progress bar is hovered, -1 = none
int g_scrubCell = -1;             // cell whose progress bar is being dragged, -1 = none
float g_scrubFrac = 0;            // dragged position, 0..1
bool g_seekHold = false;          // after a seek the bar shows the target until the player confirms
double g_seekTarget = 0;
ULONGLONG g_seekTick = 0, g_seekUntil = 0;

// copy on the UI side
MediaState g_m;
int g_artSeen = -1;
std::unique_ptr<Bitmap> g_artBmp;
bool g_dirty = true;

// ---------------------------------------------------------------- helpers
inline Color Ca(int a, int r, int g, int b) {
    // Only remap UI ink. Wallpaper, covers and colored artwork stay intact.
    if (g_set.light) {
        if (r >= 220 && g >= 220 && b >= 220)
            return Color((BYTE)std::clamp(a, 0, 255), 22, 30, 44);
        if (r == 255 && g == 69 && b == 58)
            return Color((BYTE)std::clamp(a, 0, 255), 177, 29, 43);
        if (r == 255 && g == 214 && b == 10)
            return Color((BYTE)std::clamp(a, 0, 255), 146, 87, 0);
    }
    return Color((BYTE)std::clamp(a, 0, 255), (BYTE)r, (BYTE)g, (BYTE)b);
}
const int RED[3] = {255, 69, 58};
const int ORANGE[3] = {255, 159, 10};
const int NOTE_ACCENT[3] = {255, 214, 10};  // #FFD60A warm yellow (Apple Notes)

void RRect(GraphicsPath& p, float x, float y, float w, float h, float r) {
    r = (std::min)(r, (std::min)(w, h) / 2);
    float d = r * 2;
    p.AddArc(x, y, d, d, 180, 90);
    p.AddArc(x + w - d, y, d, d, 270, 90);
    p.AddArc(x + w - d, y + h - d, d, d, 0, 90);
    p.AddArc(x, y + h - d, d, d, 90, 90);
    p.CloseFigure();
}

Font* MakeFont(std::initializer_list<const wchar_t*> names, float px, int style = FontStyleRegular) {
    for (const wchar_t* n : names) {
        FontFamily ff(n);
        if (ff.GetLastStatus() == Ok && ff.IsStyleAvailable(style))
            return new Font(&ff, px, style, UnitPixel);
    }
    return new Font(FontFamily::GenericSansSerif(), px, style, UnitPixel);
}

void Txt(Graphics& g, const std::wstring& s, Font* f, Color c, RectF r,
         StringAlignment ha = StringAlignmentNear,
         StringAlignment va = StringAlignmentNear, bool ellipsis = false) {
    StringFormat sf(StringFormat::GenericTypographic());
    sf.SetAlignment(ha);
    sf.SetLineAlignment(va);
    sf.SetFormatFlags(StringFormatFlagsNoWrap);
    if (ellipsis) sf.SetTrimming(StringTrimmingEllipsisCharacter);
    SolidBrush b(c);
    g.DrawString(s.c_str(), -1, f, r, &sf, &b);
}

void TxtShadow(Graphics& g, const std::wstring& s, Font* f, Color c, RectF r,
               StringAlignment ha = StringAlignmentNear,
               StringAlignment va = StringAlignmentNear, bool ellipsis = false,
               int shadowA = 90) {
    int sa = (int)std::lround((float)shadowA * (c.GetA() / 255.0f));
    if (sa > 0 && !g_set.light) {
        RectF sr(r.X, r.Y + 1.0f * S, r.Width, r.Height);
        Txt(g, s, f, Ca(sa, 0, 0, 0), sr, ha, va, ellipsis);
    }
    Txt(g, s, f, c, r, ha, va, ellipsis);
}

// ---------------------------------------------------------------- Apple corner (from dock)
// Dock-mode "squircle": an arc close to round, with flat edges smoothed by Beziers
// smoothed. Points are in radius units from the corner (along the edge, inward and outward).
constexpr float kCornerReach = 1.52866f;
const float kCorner[16][2] = {
    {kCornerReach, 0},
    {1.08849f, 0}, {0.86841f, 0}, {0.66993f, 0.06550f},
    {0.66993f, 0.06550f}, {0.63149f, 0.07491f}, {0.63149f, 0.07491f},
    {0.37282f, 0.16906f}, {0.16906f, 0.37282f}, {0.07491f, 0.63149f},
    {0.07491f, 0.63149f}, {0.06550f, 0.66993f}, {0.06550f, 0.66993f},
    {0, 0.86841f}, {0, 1.08849f}, {0, kCornerReach},
};

float SquircleRadius(float w, float h, float r) {
    return std::clamp((std::min)(w, h) / 2 / kCornerReach, 0.0f, r);
}

// Closed frame: one start point, then cubic curves of three points each (70 points).
std::vector<PointF> SquirclePts(float x, float y, float w, float h, float rx, float ry) {
    struct Corner { float x, y, inX, inY, outX, outY; };
    Corner corners[] = {{x + w, y, -1, 0, 0, 1}, {x + w, y + h, 0, -1, -1, 0},
                        {x, y + h, 1, 0, 0, -1}, {x, y, 0, 1, 1, 0}};
    std::vector<PointF> pts;
    for (auto& c : corners) {
        for (int i = 0; i < 16; i++) {
            float in = kCorner[i][0], out = kCorner[i][1];
            PointF p(c.x + (in * c.inX + out * c.outX) * rx,
                     c.y + (in * c.inY + out * c.outY) * ry);
            if (i == 0 && !pts.empty()) {
                PointF back = pts.back();
                pts.push_back(back);  // flat edge: control points at the ends
                pts.push_back(p);
            }
            pts.push_back(p);
        }
    }
    return pts;
}

void AddSquircle(GraphicsPath& gp, float x, float y, float w, float h, float rx, float ry) {
    auto pts = SquirclePts(x, y, w, h, rx, ry);
    gp.StartFigure();
    gp.AddBeziers(pts.data(), (INT)pts.size());
    gp.CloseFigure();
}

// ---------------------------------------------------------------- wallpaper
void BoxBlur(BYTE* px, int w, int h, int stride, int r) {
    if (r < 1 || w < 2 || h < 2) return;
    std::vector<BYTE> tmp((size_t)stride * h);
    int win = r * 2 + 1;
    for (int pass = 0; pass < 3; pass++) {
        for (int y = 0; y < h; y++) {
            BYTE* row = px + (size_t)y * stride;
            BYTE* out = tmp.data() + (size_t)y * stride;
            for (int c = 0; c < 4; c++) {
                int sum = 0;
                for (int k = -r; k <= r; k++)
                    sum += row[std::clamp(k, 0, w - 1) * 4 + c];
                for (int x = 0; x < w; x++) {
                    out[x * 4 + c] = (BYTE)(sum / win);
                    sum += row[(std::min)(x + r + 1, w - 1) * 4 + c];
                    sum -= row[(std::max)(x - r, 0) * 4 + c];
                }
            }
        }
        for (int x = 0; x < w; x++) {
            for (int c = 0; c < 4; c++) {
                int sum = 0;
                for (int k = -r; k <= r; k++)
                    sum += tmp[(size_t)std::clamp(k, 0, h - 1) * stride + x * 4 + c];
                for (int y = 0; y < h; y++) {
                    px[(size_t)y * stride + x * 4 + c] = (BYTE)(sum / win);
                    sum += tmp[(size_t)(std::min)(y + r + 1, h - 1) * stride + x * 4 + c];
                    sum -= tmp[(size_t)(std::max)(y - r, 0) * stride + x * 4 + c];
                }
            }
        }
    }
}

// Fast 2-pass vertical-only separable box blur for directional motion blur on PARGB bitmaps.
void VerticalBoxBlur(BYTE* px, int w, int h, int stride, int r) {
    if (r < 1 || w < 1 || h < 2) return;
    std::vector<BYTE> tmp((size_t)stride * (size_t)h);
    int win = r * 2 + 1;
    for (int pass = 0; pass < 2; pass++) {
        for (int x = 0; x < w; x++) {
            size_t xo = (size_t)x * 4;
            for (int c = 0; c < 4; c++) {
                int sum = 0;
                for (int k = -r; k <= r; k++) {
                    int yk = std::clamp(k, 0, h - 1);
                    sum += px[(size_t)yk * (size_t)stride + xo + (size_t)c];
                }
                for (int y = 0; y < h; y++) {
                    tmp[(size_t)y * (size_t)stride + xo + (size_t)c] = (BYTE)(sum / win);
                    int yAdd = (std::min)(y + r + 1, h - 1);
                    int ySub = (std::max)(y - r, 0);
                    sum += px[(size_t)yAdd * (size_t)stride + xo + (size_t)c];
                    sum -= px[(size_t)ySub * (size_t)stride + xo + (size_t)c];
                }
            }
        }
        memcpy(px, tmp.data(), (size_t)stride * (size_t)h);
    }
}

std::unique_ptr<Bitmap> LoadWallpaperScreen(int mw, int mh) {
    std::unique_ptr<Bitmap> scr(new Bitmap(mw, mh, PixelFormat32bppARGB));
    Graphics g(scr.get());
    COLORREF bg = GetSysColor(COLOR_DESKTOP);
    g.Clear(Color(255, GetRValue(bg), GetGValue(bg), GetBValue(bg)));

    wchar_t path[MAX_PATH] = {};
    SystemParametersInfoW(SPI_GETDESKWALLPAPER, MAX_PATH, path, 0);
    if (!path[0]) return scr;

    HANDLE f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
                           nullptr, OPEN_EXISTING, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) return scr;
    DWORD sz = GetFileSize(f, nullptr);
    // A wallpaper picture is never this large; refuse a failed size query or a huge file
    // instead of trying to allocate it.
    if (sz == INVALID_FILE_SIZE || sz == 0 || sz > 512u * 1024 * 1024) { CloseHandle(f); return scr; }
    HGLOBAL hg = GlobalAlloc(GMEM_MOVEABLE, sz);
    if (!hg) { CloseHandle(f); return scr; }
    void* mem = GlobalLock(hg);
    DWORD rd = 0;
    BOOL readOk = mem && ReadFile(f, mem, sz, &rd, nullptr) && rd == sz;
    if (mem) GlobalUnlock(hg);
    CloseHandle(f);
    if (!readOk) { GlobalFree(hg); return scr; }

    IStream* st = nullptr;
    if (FAILED(CreateStreamOnHGlobal(hg, TRUE, &st)) || !st) {
        GlobalFree(hg);
        return scr;
    }
    {
        Bitmap img(st);
        if (img.GetLastStatus() == Ok && img.GetWidth() > 0 && img.GetHeight() > 0) {
            int iw = img.GetWidth(), ih = img.GetHeight();
            wchar_t style[16] = L"10", tile[16] = L"0";
            DWORD n = sizeof(style);
            RegGetValueW(HKEY_CURRENT_USER, L"Control Panel\\Desktop",
                         L"WallpaperStyle", RRF_RT_REG_SZ, nullptr, style, &n);
            n = sizeof(tile);
            RegGetValueW(HKEY_CURRENT_USER, L"Control Panel\\Desktop",
                         L"TileWallpaper", RRF_RT_REG_SZ, nullptr, tile, &n);
            int st_ = _wtoi(style);
            bool tiled = _wtoi(tile) != 0;
            g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
            g.SetPixelOffsetMode(PixelOffsetModeHalf);
            auto draw = [&](float dx, float dy, float dw, float dh) {
                g.DrawImage(&img, RectF(dx, dy, dw, dh), 0.f, 0.f, (REAL)iw,
                            (REAL)ih, UnitPixel);
            };
            if (tiled && st_ == 0) {
                for (int y = 0; y < mh; y += ih)
                    for (int x = 0; x < mw; x += iw) draw((float)x, (float)y, (float)iw, (float)ih);
            } else if (st_ == 2) {
                draw(0, 0, (float)mw, (float)mh);
            } else if (st_ == 6) {
                float k = (std::min)((float)mw / iw, (float)mh / ih);
                draw((mw - iw * k) / 2, (mh - ih * k) / 2, iw * k, ih * k);
            } else if (st_ == 0) {
                draw((mw - iw) / 2.f, (mh - ih) / 2.f, (float)iw, (float)ih);
            } else {  // 10 fill, 22 span
                float k = (std::max)((float)mw / iw, (float)mh / ih);
                draw((mw - iw * k) / 2, (mh - ih * k) / 2, iw * k, ih * k);
            }
        }
    }
    st->Release();
    return scr;
}

// Takes a piece of the wallpaper and blurs it (at full resolution).
std::unique_ptr<Bitmap> BlurCrop(Bitmap* scr, int cx, int cy, int cw, int ch, int radius) {
    std::unique_ptr<Bitmap> out(new Bitmap(cw, ch, PixelFormat32bppARGB));
    {
        Graphics g(out.get());
        g.SetPixelOffsetMode(PixelOffsetModeHalf);
        g.DrawImage(scr, Rect(0, 0, cw, ch), cx, cy, cw, ch, UnitPixel);
    }
    BitmapData bd;
    Rect rc(0, 0, cw, ch);
    if (out->LockBits(&rc, ImageLockModeRead | ImageLockModeWrite, PixelFormat32bppARGB,
                      &bd) == Ok) {
        BoxBlur((BYTE*)bd.Scan0, cw, ch, bd.Stride, radius);
        out->UnlockBits(&bd);
    }
    return out;
}

// ---------------------------------------------------------------- wallpaper change
// The blurred plate is only built in BuildGlass. WM_SETTINGCHANGE does not fire
// on every change (slideshow, theme), or it fires before the file is written, so
// the wallpaper "signature" (path, file time/size, layout, solid color) is polled
// regularly; when it changes, the plate is rebuilt.
struct WpSig {
    std::wstring path;
    ULONGLONG mtime = 0, size = 0;
    int style = 0, tile = 0;
    DWORD bg = 0;
    bool operator==(const WpSig& o) const {
        return path == o.path && mtime == o.mtime && size == o.size && style == o.style &&
               tile == o.tile && bg == o.bg;
    }
};
WpSig g_wpSig, g_wpPending;
bool g_wpHavePending = false;

WpSig ReadWpSig() {
    WpSig s;
    wchar_t path[MAX_PATH] = {};
    SystemParametersInfoW(SPI_GETDESKWALLPAPER, MAX_PATH, path, 0);
    s.path = path;
    if (path[0]) {
        WIN32_FILE_ATTRIBUTE_DATA fd;
        if (GetFileAttributesExW(path, GetFileExInfoStandard, &fd)) {
            s.mtime = ((ULONGLONG)fd.ftLastWriteTime.dwHighDateTime << 32) |
                      fd.ftLastWriteTime.dwLowDateTime;
            s.size = ((ULONGLONG)fd.nFileSizeHigh << 32) | fd.nFileSizeLow;
        }
    }
    wchar_t v[16] = L"";
    DWORD n = sizeof(v);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Control Panel\\Desktop", L"WallpaperStyle",
                     RRF_RT_REG_SZ, nullptr, v, &n) == ERROR_SUCCESS)
        s.style = _wtoi(v);
    v[0] = 0;
    n = sizeof(v);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Control Panel\\Desktop", L"TileWallpaper",
                     RRF_RT_REG_SZ, nullptr, v, &n) == ERROR_SUCCESS)
        s.tile = _wtoi(v);
    s.bg = GetSysColor(COLOR_DESKTOP);
    return s;
}

void BuildGlass();

// True if the signature changed and is still the same at the next check (file write done).
bool CheckWallpaper() {
    WpSig cur = ReadWpSig();
    if (cur == g_wpSig) {
        g_wpHavePending = false;
        return false;
    }
    if (g_wpHavePending && cur == g_wpPending) {
        g_wpHavePending = false;
        BuildGlass();
        return true;
    }
    g_wpPending = cur;
    g_wpHavePending = true;
    return false;
}

// ---------------------------------------------------------------- glass frame (dock recipe)
// Dock's plate: blurred background → color → inward fading glow → top/bottom
// thin light line, side dark line. Dock settings: dark (#333), "mac" edge.
// The saved point is relative to the available travel on a display. It survives
// DPI, orientation and work area changes, including displays left of the origin.
struct Placement {
    std::wstring device;
    bool free = false;
    int x = -1, y = -1;
    bool locked = false;
    bool CanDrag() const { return free && !locked; }
} g_place;
UINT g_barDpi = 96;

struct BarDrag {
    bool pending = false, moving = false;
    POINT start{}, preview{};
    float grabX = 0, grabY = 0;
    bool dirty = false;
    double nextPaint = 0, paintCost = 0;
} g_drag;

// Keep a small wallpaper sample only when free placement is enabled.
// No wallpaper decoding or blur passes in the pointer/timer handlers.
std::vector<UINT> g_dragTint, g_dragPixels;
std::unique_ptr<Bitmap> g_dragWallpaper, g_dragPlate;
void ClearDragCache() {
    g_dragPlate.reset();
    g_dragWallpaper.reset();
    g_dragTint = std::vector<UINT>();
    g_dragPixels = std::vector<UINT>();
}

void CacheDragWallpaper(Bitmap* src, int mw, int mh, int radius) {
    static WpSig signature;
    static int width = 0, height = 0, lastRadius = -1;
    if (!g_place.CanDrag() || g_editMode) {
        ClearDragCache();
        return;
    }
    g_dragPlate.reset();
    g_dragTint.clear();
    if (g_dragWallpaper && signature == g_wpSig && mw == width &&
        mh == height && radius == lastRadius) return;
    g_dragWallpaper.reset();
    signature = g_wpSig;
    width = mw;
    height = mh;
    lastRadius = radius;
    int div = (std::max)({4, (mw + 959) / 960, (mh + 539) / 540});
    int w = (std::max)(1, mw / div), h = (std::max)(1, mh / div);
    Bitmap small(w, h, PixelFormat32bppARGB);
    {
        Graphics g(&small);
        g.SetInterpolationMode(InterpolationModeBilinear);
        g.SetPixelOffsetMode(PixelOffsetModeHalf);
        if (g.DrawImage(src, Rect(0, 0, w, h), 0, 0, mw, mh, UnitPixel) != Ok) return;
    }
    g_dragWallpaper = BlurCrop(&small, 0, 0, w, h, (radius + div/2) / div);
    if (!g_dragWallpaper->GetWidth() || !g_dragWallpaper->GetHeight()) g_dragWallpaper.reset();
}

void PaintGlass(Bitmap* target, Bitmap* sample, float offsetX, float offsetY);

void BuildGlass() {
    g_wpSig = ReadWpSig();  // wallpaper this plate was built from
    g_wpHavePending = false;
    g_glass.reset(new Bitmap(W, H, PixelFormat32bppPARGB));
    float bx = g_bar.X, by = g_bar.Y, bw = g_bar.Width, bh = g_bar.Height;
    // --- blurred wallpaper (dock: Blur 10 → offset 6 px)
    int mw = g_mon.right - g_mon.left, mh = g_mon.bottom - g_mon.top;
    std::unique_ptr<Bitmap> scr = LoadWallpaperScreen(mw, mh);
    int barSX = g_winX + (int)bx - g_mon.left;
    int barSY = g_winY + (int)by - g_mon.top;
    float sigma = g_set.blur * 0.6f * S;
    int rad = sigma < 0.6f ? 0 : (std::max)(1, (int)std::lround(sigma - 0.5f));
    int pad = rad * 3 + 6;
    int cx0 = (std::max)(0, barSX - pad), cy0 = (std::max)(0, barSY - pad);
    int cx1 = (std::min)(mw, barSX + (int)bw + pad);
    int cy1 = (std::min)(mh, barSY + (int)bh + pad);
    int cw = cx1 - cx0, ch = cy1 - cy0;
    if (cw < 8 || ch < 8) { ClearDragCache(); return; }
    std::unique_ptr<Bitmap> blur = BlurCrop(scr.get(), cx0, cy0, cw, ch, rad);
    CacheDragWallpaper(scr.get(), mw, mh, rad);
    PaintGlass(g_glass.get(), blur.get(), barSX - cx0, barSY - cy0);
    if (g_dragWallpaper) {
        g_dragTint.resize(size_t(W) * H);
        Bitmap overlay(W, H, W * 4, PixelFormat32bppPARGB, (BYTE*)g_dragTint.data());
        PaintGlass(&overlay, nullptr, 0, 0);
        // Preserve the original antialiased outline. Outside pixels and the
        // one-pixel fringe use the exact settled glass instead of the preview.
        BitmapData mask{};
        Rect bounds(0, 0, W, H);
        if (g_glass->LockBits(&bounds, ImageLockModeRead, PixelFormat32bppPARGB, &mask) == Ok) {
            for (int y = 0; y < H; ++y) {
                auto row = (const UINT*)((BYTE*)mask.Scan0 + y * mask.Stride);
                for (int x = 0; x < W; ++x)
                    if ((row[x] >> 24) < 255) g_dragTint[size_t(y)*W+x] = 0xffffffffu;
            }
            g_glass->UnlockBits(&mask);
        } else g_dragTint.clear();
    }
}

void PaintGlass(Bitmap* target, Bitmap* sample, float offsetX, float offsetY) {
    Graphics g(target);
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetPixelOffsetMode(PixelOffsetModeHalf);
    g.Clear(Color(0, 0, 0, 0));

    float bx = g_bar.X, by = g_bar.Y, bw = g_bar.Width, bh = g_bar.Height;
    float r = SquircleRadius(bw, bh, (float)(int)(148 * S * 0.3f + 0.5f));
    float in = (std::max)(0.0f, r - 1);

    GraphicsPath plate;
    AddSquircle(plate, bx, by, bw, bh, r, r);

    if (sample) {
        TextureBrush tb(sample, WrapModeClamp);
        tb.TranslateTransform(bx - offsetX, by - offsetY);
        g.FillPath(&tb, &plate);
    }

    // Refract the wallpaper around the lip with a second, slightly enlarged
    // sample. All glass work is cached, including the specular highlights.
    if (sample && g_set.light) {
        float lip = 5 * S;
        GraphicsPath ring;
        ring.SetFillMode(FillModeAlternate);
        ring.AddPath(&plate, FALSE);
        AddSquircle(ring, bx + lip, by + lip, bw - 2*lip, bh - 2*lip, r - lip, r - lip);
        TextureBrush refracted(sample, WrapModeClamp);
        float zx = 1 + 16 * S / bw, zy = 1 + 16 * S / bh;
        Matrix lens(zx, 0, 0, zy, bx - 8*S - offsetX*zx, by - 8*S - offsetY*zy);
        refracted.SetTransform(&lens);
        g.FillPath(&refracted, &ring);
    }

    // A translucent wash keeps the wallpaper visible behind the dark ink.
    int fillA = g_set.opacity * 255 / 100;
    {
        if (g_set.light) {
            int tint = 111 + fillA * 90 / 255;
            LinearGradientBrush wash(PointF(bx, by), PointF(bx + bw * .13f, by + bh),
                Color(tint + 30, 255, 255, 255), Color(tint, 231, 243, 255));
            wash.SetWrapMode(WrapModeTileFlipXY);
            g.FillPath(&wash, &plate);
            LinearGradientBrush gleam(PointF(bx, by), PointF(bx, by + bh),
                Color(96, 255, 255, 255), Color(24, 255, 255, 255));
            Color stops[] = {Color(108,255,255,255), Color(16,255,255,255),
                             Color(0,255,255,255), Color(12,44,73,114), Color(68,255,255,255)};
            REAL at[] = {0, .08f, .42f, .94f, 1};
            gleam.SetWrapMode(WrapModeTileFlipXY);
            gleam.SetInterpolationColors(stops, at, 5);
            g.FillPath(&gleam, &plate);
        } else {
            SolidBrush fb(Ca(fillA, 0x33, 0x33, 0x33));
            g.FillPath(&fb, &plate);
        }
    }

    // --- glow fading inward from top and bottom (half Gaussian)
    {
        const int steps = 10;
        const float falloff = 4.5f;
        float depth = 6.0f * 1.15f * S;  // dock: 6 px, scales with the dock
        float reach = std::clamp(depth / bh, 0.0f, 0.5f);
        int glowA = (int)std::lround(fillA * 0.6f);  // dock: glow opacity 60
        Color cols[steps * 2];
        REAL pos[steps * 2];
        float end = std::exp(-falloff);
        for (int i = 0; i < steps; i++) {
            float t = i / (steps - 1.0f);
            float strength = (std::exp(-falloff * t * t) - end) / (1 - end);
            Color c = Ca((int)std::lround(glowA * strength), 194, 194, 194);
            cols[i] = c;
            pos[i] = reach * t;
            cols[steps * 2 - 1 - i] = c;
            pos[steps * 2 - 1 - i] = 1 - reach * t;
        }
        LinearGradientBrush glow(PointF(0, by), PointF(0, by + bh), cols[0], cols[0]);
        glow.SetInterpolationColors(cols, pos, steps * 2);
        g.FillPath(&glow, &plate);
    }

    // --- edges: top/bottom light inside, sides dark outside
    {
        float t = std::clamp((float)g_set.opacity / 30.0f, 0.0f, 1.0f);
        int edgeA = (int)std::lround(255 * (0.20f + (0.65f - 0.20f) * t));
        GraphicsPath inner;
        inner.SetFillMode(FillModeAlternate);
        AddSquircle(inner, bx, by, bw, bh, r, r);
        AddSquircle(inner, bx, by + 1, bw, bh - 2, r, in);
        SolidBrush lb(Ca((int)std::lround(edgeA * 0.5f), 194, 194, 194));
        g.FillPath(&lb, &inner);

        GraphicsPath outer;
        outer.SetFillMode(FillModeAlternate);
        AddSquircle(outer, bx - 1, by, bw + 2, bh, r + 1, r);
        AddSquircle(outer, bx, by, bw, bh, r, r);
        SolidBrush db(Ca(edgeA, 15, 15, 15));
        g.FillPath(&db, &outer);
    }
}

// ---------------------------------------------------------------- layout
std::wstring g_wdInit[7];  // first letters of the weekdays, starting Monday

void BuildWeekdayInitials() {
    std::wstring names[7];
    for (int i = 0; i < 7; i++) {
        SYSTEMTIME st = {};
        // 1 Jan 2024 is a Monday; column i shows weekday (g_firstDow + i)
        st.wYear = 2024; st.wMonth = 1; st.wDay = (WORD)(1 + (g_firstDow + i) % 7);
        wchar_t buf[32] = L"";
        GetDateFormatEx(g_dateLoc, 0, &st, L"ddd", buf, 32, nullptr);
        names[i] = Upper(buf);
    }
    // Chinese short names all start with the same character ("周一".."周日"):
    // then the last character tells the days apart.
    bool sameFirst = true;
    for (int i = 1; i < 7; i++)
        if (names[i].empty() || names[0].empty() || names[i][0] != names[0][0]) sameFirst = false;
    for (int i = 0; i < 7; i++) {
        const std::wstring& up = names[i];
        // Vietnamese uses "T2".."T7": the first letter alone would be ambiguous
        bool digits = up.find_first_of(L"0123456789") != std::wstring::npos;
        g_wdInit[i] = up.empty() ? std::wstring(L"?")
                      : digits   ? up
                      : sameFirst ? up.substr(up.size() - 1)
                                  : up.substr(0, 1);
    }
}

using Displays = std::vector<MONITORINFOEXW>;
BOOL CALLBACK CollectDisplay(HMONITOR hm, HDC, LPRECT, LPARAM data) {
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof(mi);
    if (GetMonitorInfoW(hm, &mi)) reinterpret_cast<Displays*>(data)->push_back(mi);
    return TRUE;
}

// A menu choice survives restarts and unrelated settings changes. Once
// Windhawk's default matches that choice the override is no longer needed.
void ApplyOrientationOverride() {
    int choice = LoadUserInt(L"verticalOverride", -1);
    if (choice != 0 && choice != 1) return;
    g_set.vertical = choice != 0;
    if (g_set.vertical == g_set.defaultVertical) SaveUserInt(L"verticalOverride", -1);
}

void ToggleOrientation() {
    g_set.vertical = !g_set.vertical;
    SaveUserInt(L"verticalOverride", g_set.vertical == g_set.defaultVertical ? -1 : int(g_set.vertical));
}

void LoadPlacement() {
    wchar_t name[CCHDEVICENAME]{};
    if (!CurrentUserSid().empty())
        Wh_GetStringValue(UserValueKey(L"display").c_str(), name, CCHDEVICENAME);
    g_place = {name, LoadUserInt(L"free", 0) != 0,
               LoadUserInt(L"barX", -1), LoadUserInt(L"barY", -1)};
    g_place.locked = g_place.free && LoadUserInt(L"positionLocked", 0) != 0;
}

void SavePlacement() {
    if (CurrentUserSid().empty()) return;
    Wh_SetStringValue(UserValueKey(L"display").c_str(), g_place.device.c_str());
    SaveUserInt(L"free", g_place.free);
    SaveUserInt(L"positionLocked", g_place.locked);
    SaveUserInt(L"barX", g_place.x);
    SaveUserInt(L"barY", g_place.y);
}

HMONITOR BarDisplay() {
    if (!g_place.device.empty()) {
        Displays displays;
        EnumDisplayMonitors(nullptr, nullptr, CollectDisplay, (LPARAM)&displays);
        for (const auto& d : displays)
            if (d.szDevice == g_place.device)
                return MonitorFromRect(&d.rcMonitor, MONITOR_DEFAULTTOPRIMARY);
    }
    return MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
}

int PlaceAxis(int origin, int travel, int fallback, int& saved,
              bool free, bool dropping, int drop) {
    travel = (std::max)(0, travel);
    if (dropping) {
        int offset = std::clamp(drop - origin, 0, travel);
        saved = travel ? MulDiv(offset, 1000000, travel) : 0;
        return origin + offset;
    }
    if (free && saved >= 0 && saved <= 1000000)
        return origin + MulDiv(saved, travel, 1000000);
    return std::clamp(fallback, origin, origin + travel);
}

void Layout(const POINT* drop = nullptr) {
    DestroyIslandNow(true);
    for (int i = 0; i < C_COUNT; i++) {
        g_stack[i].anim = false;
        g_stack[i].animT = 1.0f;
        g_stack[i].wheelAccum = 0;
        g_stack[i].queuedDir = 0;
        g_stack[i].outCache.Reset();
        g_stack[i].inCache.Reset();
    }
    SyncAnimTimers();

    HMONITOR hm = BarDisplay();
    MONITORINFO mi = {}; mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(hm, &mi)) return;
    g_mon = mi.rcMonitor;
    const RECT& work = mi.rcWork;
    int workW = work.right - work.left, workH = work.bottom - work.top;
    UINT dpiX = 96, dpiY = 96;
    if (FAILED(GetDpiForMonitor(hm, MDT_EFFECTIVE_DPI, &dpiX, &dpiY)) || dpiX == 0) dpiX = 96;
    g_barDpi = dpiX;
    const bool vertical = g_set.vertical;
    float inner = 0;
    for (float w : kCellW) inner = vertical ? (std::max)(inner, w) : inner + w;
    float width = inner + 40 + (vertical ? 0 : 36 * (C_COUNT - 1));
    float height = vertical ? 148 * C_COUNT : 148;
    S = (std::min)({dpiX / 96.0f, workW / width, workH / (height + (g_editMode ? kControlsSpace : 0))});
    if (S <= 0) S = 1;
    M = 8 * S;
    float barW = width * S, barH = height * S;
    W = (int)std::ceil(barW + M * 2);
    H = (int)std::ceil(barH + M * 2);
    g_bar = RectF(M, M, barW, barH);
    float x = M + 20 * S, y = M + 16 * S;
    for (int i = 0; i < C_COUNT; i++) {
        g_cell[i] = RectF(x, y, (vertical ? inner : kCellW[i]) * S, 116 * S);
        if (vertical) y += 148 * S;
        else x += (kCellW[i] + 36) * S;
    }

    int margin = (int)(g_set.margin * S);
    int dockY = g_set.bottom ? work.bottom - margin - (int)barH : work.top + margin;
    g_winX = PlaceAxis(work.left - (int)M, workW - (int)std::ceil(barW),
                       mi.rcMonitor.left + (mi.rcMonitor.right - mi.rcMonitor.left - W) / 2,
                       g_place.x, g_place.free, drop != nullptr,
                       drop ? drop->x - (int)std::lround(g_drag.grabX * W) : 0);
    g_winY = PlaceAxis(work.top - (int)M, workH - (int)std::ceil(barH),
                       dockY - (int)M, g_place.y, g_place.free, drop != nullptr,
                       drop ? drop->y - (int)std::lround(g_drag.grabY * H) : 0);

    // Reserve transparent space only while editing. Keep the bar anchored
    // in screen coordinates, even when the controls need to open above it.
    if (g_editMode) {
        int extra = (int)std::ceil(kControlsSpace * S);
        int barTop = g_winY + (int)M;
        int barBottom = barTop + (int)std::ceil(barH);
        g_controlsAbove = work.bottom - barBottom < extra && barTop - work.top > work.bottom - barBottom;
        H += extra;
        if (g_controlsAbove) {
            g_winY = (std::max)(g_winY - extra, (int)work.top - (int)M);
            g_bar.Y += extra;
            for (auto& cell : g_cell) cell.Y += extra;
        } else {
            g_winY = (std::min)(g_winY, (int)work.bottom - extra - (int)std::ceil(barH) - (int)M);
        }
    }

    // drawing surface
    if (g_memDC) {
        g_frame.reset();
        SelectObject(g_memDC, g_oldBmp);
        DeleteObject(g_dib);
    } else {
        HDC sdc = GetDC(nullptr);
        g_memDC = CreateCompatibleDC(sdc);
        ReleaseDC(nullptr, sdc);
    }
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = W;
    bi.bmiHeader.biHeight = -H;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    g_dib = CreateDIBSection(g_memDC, &bi, DIB_RGB_COLORS, &g_bits, nullptr, 0);
    g_oldBmp = (HBITMAP)SelectObject(g_memDC, g_dib);
    g_frame.reset(new Bitmap(W, H, W * 4, PixelFormat32bppPARGB, (BYTE*)g_bits));

    fNum.reset(MakeFont({L"Segoe UI Variable Display Light", L"Segoe UI Light"}, 46 * S));
    fTitle.reset(MakeFont({L"Segoe UI Variable Display", L"Segoe UI"}, 15 * S, FontStyleBold));
    fLabel.reset(MakeFont({L"Segoe UI Variable Display", L"Segoe UI"}, 11 * S, FontStyleBold));
    fSmall.reset(MakeFont({L"Segoe UI Variable Display", L"Segoe UI"}, 12 * S));
    fSmallB.reset(MakeFont({L"Segoe UI Variable Display", L"Segoe UI"}, 10 * S, FontStyleBold));
    fTiny.reset(MakeFont({L"Segoe UI Variable Display", L"Segoe UI"}, 9.5f * S));
    fNumeral.reset(MakeFont({L"Segoe UI Variable Display", L"Segoe UI"}, 14 * S, FontStyleBold));
    fSym.reset(MakeFont({L"Segoe UI Symbol", L"Segoe UI"}, 40 * S));
    fTemp.reset(MakeFont({L"Segoe UI Variable Display Light", L"Segoe UI Light"}, 34 * S));
    {
        FontFamily sf(L"Segoe UI Semibold");
        if (sf.GetLastStatus() == Ok && sf.IsStyleAvailable(FontStyleRegular))
            fNotesHead.reset(new Font(&sf, 13.0f * S, FontStyleRegular, UnitPixel));
        else
            fNotesHead.reset(MakeFont({L"Segoe UI Variable Display", L"Segoe UI"}, 12.5f * S, FontStyleBold));
    }

    BuildWeekdayInitials();
    BuildGlass();
}

// ---------------------------------------------------------------- music data
// UI thread: only queues the command; the media thread sends it, so a slow player
// can never freeze the bar.
void MediaCommand(int which) {
    {
        std::lock_guard<std::mutex> lk(g_mediaMx);
        if (g_cmds.size() < 8) g_cmds.push_back(which);
    }
    if (g_cmdEvt) SetEvent(g_cmdEvt);
}

// UI thread: asks the player to jump to `sec` seconds from the start of the track.
void SeekCommand(double sec) {
    {
        std::lock_guard<std::mutex> lk(g_mediaMx);
        g_seekTicks = (int64_t)((g_m.start + sec) * 10000000.0);
        if (g_cmds.size() < 8) g_cmds.push_back(kCmdSeek);
    }
    if (g_cmdEvt) SetEvent(g_cmdEvt);
}

// Waits for a WinRT async operation for a bounded time so that the stop event is
// looked at regularly even when the media service or the playing app does not answer.
template <typename Op>
auto AwaitWithTimeout(const Op& op) {
    if (op.wait_for(std::chrono::seconds(3)) ==
        winrt::Windows::Foundation::AsyncStatus::Started) {
        op.Cancel();
        throw winrt::hresult_error(HRESULT_FROM_WIN32(ERROR_TIMEOUT));
    }
    return op.GetResults();
}

// Browsers publish videos and music the same way, so the only reliable split is by app.
bool IsBrowserApp(const winrt::hstring& appId) {
    std::wstring id = appId.c_str();
    for (wchar_t& ch : id) ch = (wchar_t)towlower(ch);
    static const wchar_t* kBrowsers[] = {L"chrome", L"msedge", L"firefox", L"opera",
                                         L"brave",  L"vivaldi", L"yandex"};
    for (const wchar_t* b : kBrowsers)
        if (id.find(b) != std::wstring::npos) return true;
    return false;
}

// Whether the bar may show this session. Apps other than browsers always; a browser
// session depends on the setting. In "auto" mode a browser session counts as music when it
// reports an album title: measured with Opera GX, Spotify Web, YouTube Music and Apple Music web report one,
// a plain YouTube video does not (it reports "Music" as the type too, so the type is useless).
bool SessionAllowed(const wmc::GlobalSystemMediaTransportControlsSession& x) {
    int mode = g_browserMode;
    if (mode == 0 || !IsBrowserApp(x.SourceAppUserModelId())) return true;
    if (mode == 1) return false;
    try {
        auto p = AwaitWithTimeout(x.TryGetMediaPropertiesAsync());
        return !p.AlbumTitle().empty();
    } catch (...) {
        return false;
    }
}

// The session the bar shows. Normally Windows' "current" one; with browser media hidden
// (or only music allowed) the first allowed session (a playing one first) is used instead.
wmc::GlobalSystemMediaTransportControlsSession PickSession(
    const wmc::GlobalSystemMediaTransportControlsSessionManager& mgr) {
    auto cur = mgr.GetCurrentSession();
    if (g_browserMode == 0) return cur;
    if (cur && SessionAllowed(cur)) return cur;
    wmc::GlobalSystemMediaTransportControlsSession best{nullptr};
    for (auto const& x : mgr.GetSessions()) {
        if (!SessionAllowed(x)) continue;
        if (x.GetPlaybackInfo().PlaybackStatus() ==
            wmc::GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing)
            return x;
        if (!best) best = x;
    }
    return best;
}

DWORD WINAPI MediaThread(LPVOID) {
    try { winrt::init_apartment(winrt::apartment_type::multi_threaded); } catch (...) {}
    wmc::GlobalSystemMediaTransportControlsSessionManager mgr{nullptr};
    std::wstring lastKey;
    std::vector<BYTE> art;
    int artGen = 0, artTries = 0;
    wmc::GlobalSystemMediaTransportControlsSession cur{nullptr};
    // After a button command the state is re-read quickly, because players answer late.
    static const DWORD kBurst[] = {150, 300, 500};
    int burst = 0;
    HANDLE waitHandles[2] = {g_stopEvt, g_cmdEvt};

    for (;;) {
        try {
            if (!mgr)
                mgr = AwaitWithTimeout(
                    wmc::GlobalSystemMediaTransportControlsSessionManager::RequestAsync());
            wmc::GlobalSystemMediaTransportControlsSession s = PickSession(mgr);
            MediaState ns;
            if (s) {
                auto props = AwaitWithTimeout(s.TryGetMediaPropertiesAsync());
                ns.title = props.Title().c_str();
                ns.artist = props.Artist().c_str();
                std::wstring key = ns.title + L"\x1f" + ns.artist + L"\x1f" + props.AlbumTitle().c_str();
                ns.have = !ns.title.empty() || !ns.artist.empty();

                if (key != lastKey) {
                    lastKey = key;
                    art.clear();
                    artTries = 0;
                    artGen++;
                }
                if (art.empty() && artTries < 6) {
                    artTries++;
                    try {
                        auto thumb = props.Thumbnail();
                        if (thumb) {
                            auto st = AwaitWithTimeout(thumb.OpenReadAsync());
                            uint64_t size = st.Size();
                            if (size > 0 && size < 8u * 1024 * 1024) {
                                wss::DataReader dr(st);
                                AwaitWithTimeout(dr.LoadAsync((uint32_t)size));
                                art.resize((size_t)size);
                                dr.ReadBytes(winrt::array_view<uint8_t>(art.data(), art.data() + art.size()));
                                artGen++;
                            }
                        }
                    } catch (...) {
                        art.clear();
                    }
                }

                auto pi = s.GetPlaybackInfo();
                ns.playing = pi.PlaybackStatus() ==
                             wmc::GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
                auto ctl = pi.Controls();
                ns.canPrev = ctl.IsPreviousEnabled();
                ns.canNext = ctl.IsNextEnabled();
                ns.canToggle = ctl.IsPlayEnabled() || ctl.IsPauseEnabled();

                auto tl = s.GetTimelineProperties();
                double start = std::chrono::duration<double>(tl.StartTime()).count();
                double end = std::chrono::duration<double>(tl.EndTime()).count();
                double pos = std::chrono::duration<double>(tl.Position()).count() - start;
                ns.dur = end - start;
                ns.hasTimeline = ns.dur > 1.0 && ns.dur < 6 * 3600.0;
                ns.start = start;
                ns.canSeek = ctl.IsPlaybackPositionEnabled();
                if (ns.hasTimeline) {
                    if (ns.playing) {
                        double since = std::chrono::duration<double>(
                            winrt::clock::now() - tl.LastUpdatedTime()).count();
                        if (since > 0 && since < ns.dur) pos += since;
                    }
                    ns.pos = std::clamp(pos, 0.0, ns.dur);
                }
                ns.posTick = GetTickCount64();
            }
            std::lock_guard<std::mutex> lk(g_mediaMx);
            ns.art = art;
            ns.artGen = artGen;
            g_media = std::move(ns);
            g_session = s;
            cur = s;
            g_mediaSeq++;
        } catch (...) {
            mgr = nullptr;
            cur = nullptr;
            std::lock_guard<std::mutex> lk(g_mediaMx);
            g_media = MediaState();
            g_session = nullptr;
            g_mediaSeq++;
        }

        DWORD w = WaitForMultipleObjects(2, waitHandles, FALSE, burst > 0 ? kBurst[3 - burst] : 800);
        if (w == WAIT_OBJECT_0) break;  // stop requested
        if (burst > 0) burst--;
        if (w == WAIT_OBJECT_0 + 1) {
            std::vector<int> cmds;
            int64_t seekTicks = 0;
            {
                std::lock_guard<std::mutex> lk(g_mediaMx);
                cmds.swap(g_cmds);
                seekTicks = g_seekTicks;
            }
            for (int which : cmds) {
                if (!cur) break;
                try {
                    if (which == kCmdSeek) AwaitWithTimeout(cur.TryChangePlaybackPositionAsync(seekTicks));
                    else if (which == B_PREV) AwaitWithTimeout(cur.TrySkipPreviousAsync());
                    else if (which == B_PLAY) AwaitWithTimeout(cur.TryTogglePlayPauseAsync());
                    else if (which == B_NEXT) AwaitWithTimeout(cur.TrySkipNextAsync());
                } catch (...) {
                }
            }
            burst = 3;
        }
    }

    {
        std::lock_guard<std::mutex> lk(g_mediaMx);
        g_session = nullptr;
    }
    cur = nullptr;
    mgr = nullptr;
    try { winrt::uninit_apartment(); } catch (...) {}
    return 0;
}

// ---------------------------------------------------------------- weather data
// Data: Open-Meteo (open-meteo.com), CC-BY 4.0, free for non-commercial use, no API key.
// Only the typed city name goes out (geocoding) and then the coordinates (forecast).
enum WxStatus { WX_OFF, WX_NEED_CITY, WX_LOADING, WX_OK, WX_ERROR, WX_NOT_FOUND };
struct WxState {
    int status = WX_OFF;
    double temp = 0;
    int code = 0;
    bool day = true;
    std::wstring place;
};
WxState g_wx;  // guarded by g_wxMx
std::atomic<unsigned> g_wxSeq{0};
unsigned g_wxSeqSeen = 0;
WxState g_wxUi;  // UI-side copy

std::string Utf8(const std::wstring& w) {
    if (w.empty()) return "";
    int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), nullptr, 0, nullptr, nullptr);
    std::string s(n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), s.data(), n, nullptr, nullptr);
    return s;
}

std::wstring FromUtf8(const std::string& s) {
    if (s.empty()) return L"";
    int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0);
    std::wstring w(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), w.data(), n);
    return w;
}

std::string UrlEncode(const std::string& s) {
    static const char* hex = "0123456789ABCDEF";
    std::string o;
    for (unsigned char c : s) {
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') o += (char)c;
        else {
            o += '%';
            o += hex[c >> 4];
            o += hex[c & 15];
        }
    }
    return o;
}

// HTTPS GET with short time limits; false on any failure or a status other than 200.
bool HttpGet(const wchar_t* host, const std::wstring& path, std::string& out) {
    out.clear();
    bool ok = false;
    HINTERNET ses = WinHttpOpen(L"GlassWidgetBar/0.4", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                                WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!ses) return false;
    WinHttpSetTimeouts(ses, 5000, 5000, 5000, 8000);
    HINTERNET con = WinHttpConnect(ses, host, INTERNET_DEFAULT_HTTPS_PORT, 0);
    HINTERNET req = con ? WinHttpOpenRequest(con, L"GET", path.c_str(), nullptr, WINHTTP_NO_REFERER,
                                             WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE)
                        : nullptr;
    if (req && WinHttpSendRequest(req, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
        WinHttpReceiveResponse(req, nullptr)) {
        DWORD status = 0, sz = sizeof(status);
        WinHttpQueryHeaders(req, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                            WINHTTP_HEADER_NAME_BY_INDEX, &status, &sz, WINHTTP_NO_HEADER_INDEX);
        if (status == 200) {
            ok = true;
            for (;;) {
                DWORD avail = 0;
                if (!WinHttpQueryDataAvailable(req, &avail)) { ok = false; break; }
                if (avail == 0) break;
                if (out.size() + avail > 256 * 1024) { ok = false; break; }
                size_t at = out.size();
                out.resize(at + avail);
                DWORD got = 0;
                if (!WinHttpReadData(req, &out[at], avail, &got)) { ok = false; break; }
                out.resize(at + got);
            }
        }
    }
    if (req) WinHttpCloseHandle(req);
    if (con) WinHttpCloseHandle(con);
    WinHttpCloseHandle(ses);
    return ok;
}

// Minimal JSON reading: the value after "key": at or after position `from`.
bool JsonNum(const std::string& s, size_t from, const char* key, double& v) {
    std::string k = std::string("\"") + key + "\":";
    size_t p = s.find(k, from);
    if (p == std::string::npos) return false;
    p += k.size();
    char* end = nullptr;
    v = strtod(s.c_str() + p, &end);
    return end != s.c_str() + p;
}

bool JsonStr(const std::string& s, size_t from, const char* key, std::string& v) {
    std::string k = std::string("\"") + key + "\":\"";
    size_t p = s.find(k, from);
    if (p == std::string::npos) return false;
    p += k.size();
    v.clear();
    while (p < s.size() && s[p] != '"') {
        if (s[p] == '\\' && p + 1 < s.size()) p++;
        v += s[p++];
    }
    return true;
}

void WxPublish(const WxState& st) {
    {
        std::lock_guard<std::mutex> lk(g_wxMx);
        g_wx = st;
    }
    g_wxSeq++;
}

DWORD WINAPI WeatherThread(LPVOID) {
    WxCfg last;
    bool haveLast = false;
    double lat = 0, lon = 0;
    std::wstring place;
    bool geoOk = false;
    bool notFound = false;  // the geocoder answered "no such city" for this city and language
    WxState lastGood;       // last successful reading, kept through a short outage
    bool haveGood = false;
    ULONGLONG goodTick = 0;
    ULONGLONG nextFetch = 0;
    HANDLE hs[2] = {g_stopEvt, g_wxEvt};

    for (;;) {
        WxCfg cfg;
        {
            std::lock_guard<std::mutex> lk(g_wxMx);
            cfg = g_wxCfg;
        }
        bool changed = !haveLast || cfg.slot != last.slot || cfg.city != last.city ||
                       cfg.lang != last.lang || cfg.fahrenheit != last.fahrenheit;
        // The geocoder is only asked again for another city or language, not for a new slot or unit.
        bool geoChanged = !haveLast || cfg.city != last.city || cfg.lang != last.lang;
        if (!haveLast || cfg.city != last.city || cfg.fahrenheit != last.fahrenheit) haveGood = false;
        DWORD waitMs = INFINITE;

        if (cfg.slot < 0) {
            if (changed) WxPublish(WxState());
        } else if (cfg.city.empty()) {
            if (changed) {
                WxState st;
                st.status = WX_NEED_CITY;
                WxPublish(st);
            }
        } else if (changed || GetTickCount64() >= nextFetch) {
            if (changed) {
                WxState st;
                if (haveGood) st = lastGood;
                else st.status = WX_LOADING;
                WxPublish(st);
            }
            bool ok = false;
            std::string body;
            if (geoChanged || (!geoOk && !notFound)) {
                geoOk = false;
                notFound = false;
                std::wstring path = L"/v1/search?count=1&format=json&language=" + cfg.lang +
                                    L"&name=" + FromUtf8(UrlEncode(Utf8(cfg.city)));
                if (HttpGet(L"geocoding-api.open-meteo.com", path, body)) {
                    size_t r = body.find("\"results\":[");
                    std::string nm;
                    if (r != std::string::npos && JsonNum(body, r, "latitude", lat) &&
                        JsonNum(body, r, "longitude", lon)) {
                        geoOk = true;
                        place = JsonStr(body, r, "name", nm) ? FromUtf8(nm) : cfg.city;
                    } else {
                        notFound = true;  // the service answered, but knows no such city
                    }
                }
            }
            WxState st;
            st.status = notFound ? WX_NOT_FOUND : WX_ERROR;
            // Unloading waits for this thread, so do not start the second request after a stop.
            if (geoOk && WaitForSingleObject(g_stopEvt, 0) != WAIT_OBJECT_0) {
                char coords[96];
                snprintf(coords, sizeof(coords), "latitude=%.4f&longitude=%.4f", lat, lon);
                std::string q = std::string("/v1/forecast?") + coords +
                                "&current=temperature_2m,weather_code,is_day&timezone=auto" +
                                (cfg.fahrenheit ? "&temperature_unit=fahrenheit" : "");
                if (HttpGet(L"api.open-meteo.com", FromUtf8(q), body)) {
                    size_t c = body.find("\"current\":{");
                    double t = 0, code = 0, day = 1;
                    if (c != std::string::npos && JsonNum(body, c, "temperature_2m", t) &&
                        JsonNum(body, c, "weather_code", code)) {
                        JsonNum(body, c, "is_day", day);
                        st.status = WX_OK;
                        st.temp = t;
                        st.code = (int)code;
                        st.day = day != 0;
                        st.place = place;
                        ok = true;
                    }
                }
            }
            ULONGLONG now = GetTickCount64();
            if (ok) {
                lastGood = st;
                haveGood = true;
                goodTick = now;
            } else if (st.status == WX_ERROR && haveGood && now - goodTick < 60ULL * 60 * 1000) {
                st = lastGood;  // a short outage: keep showing the last reading (for up to an hour)
            }
            WxPublish(st);
            // fresh data every 15 minutes; after a failure try again in 2 minutes; a city that
            // was not found is not retried until the settings change
            nextFetch = now + (ok ? 15ULL * 60 * 1000 : notFound ? 24ULL * 3600 * 1000 : 2ULL * 60 * 1000);
        }
        last = cfg;
        haveLast = true;

        if (cfg.slot >= 0 && !cfg.city.empty()) {
            ULONGLONG now = GetTickCount64();
            ULONGLONG left = nextFetch > now ? nextFetch - now : 0;
            waitMs = (DWORD)(std::min)(left, (ULONGLONG)60000) + 50;
        }
        DWORD w = WaitForMultipleObjects(2, hs, FALSE, waitMs);
        if (w == WAIT_OBJECT_0) break;  // stop requested
    }
    return 0;
}

std::unique_ptr<Bitmap> DecodeArt(const std::vector<BYTE>& bytes) {
    if (bytes.empty()) return nullptr;
    HGLOBAL hg = GlobalAlloc(GMEM_MOVEABLE, bytes.size());
    if (!hg) return nullptr;
    void* mem = GlobalLock(hg);
    memcpy(mem, bytes.data(), bytes.size());
    GlobalUnlock(hg);
    IStream* st = nullptr;
    if (FAILED(CreateStreamOnHGlobal(hg, TRUE, &st)) || !st) {
        GlobalFree(hg);
        return nullptr;
    }
    std::unique_ptr<Bitmap> out;
    {
        Bitmap img(st);
        if (img.GetLastStatus() == Ok && img.GetWidth() > 0 && img.GetHeight() > 0) {
            int w = img.GetWidth(), h = img.GetHeight();
            out.reset(new Bitmap(w, h, PixelFormat32bppPARGB));
            Graphics g(out.get());
            g.DrawImage(&img, Rect(0, 0, w, h), 0, 0, w, h, UnitPixel);
        }
    }
    st->Release();
    return out;
}

// UI side: copies the shared state. Returns true if anything changed.
// Called every timer tick (0.1 s); the copy itself only happens when the media thread
// has published something new, or when the click-feedback window ends.
bool MediaTick() {
    bool optEnded = false;
    if (g_optOn && GetTickCount64() >= g_optUntil) {
        g_optOn = false;
        optEnded = true;
    }
    unsigned seq = g_mediaSeq.load();
    if (seq == g_seqSeen && !optEnded) return false;
    g_seqSeen = seq;

    MediaState c;
    {
        std::lock_guard<std::mutex> lk(g_mediaMx);
        c = g_media;
    }
    if (g_optOn) {
        if (c.playing == g_optPlaying) g_optOn = false;  // the player confirmed
        else c.playing = g_optPlaying;                   // keep the instant icon for now
    }
    if (g_seekHold) {
        // After a seek keep showing the target until the player reports a position close to it.
        ULONGLONG now = GetTickCount64();
        double expected = g_seekTarget + (c.playing ? (now - g_seekTick) / 1000.0 : 0.0);
        if (now >= g_seekUntil || std::fabs(c.pos - expected) < 2.0) {
            g_seekHold = false;
        } else {
            c.pos = g_seekTarget;
            c.posTick = g_seekTick;
        }
    }
    bool changed = c.have != g_m.have || c.playing != g_m.playing || c.title != g_m.title ||
                   c.artist != g_m.artist || c.artGen != g_m.artGen ||
                   c.canPrev != g_m.canPrev || c.canNext != g_m.canNext;
    if (c.artGen != g_artSeen) {
        g_artBmp = DecodeArt(c.art);
        g_artSeen = c.artGen;
    }
    c.art.clear();
    g_m = std::move(c);
    return changed;
}

// A button was clicked: tell the player, and for play/pause answer on screen at once.
void ClickButton(int b) {
    MediaCommand(b);
    if (b == B_PLAY && g_m.have && g_m.canToggle) {
        ULONGLONG now = GetTickCount64();
        if (g_m.playing) g_m.pos += (now - g_m.posTick) / 1000.0;  // freeze the progress
        g_m.posTick = now;
        g_m.playing = !g_m.playing;
        g_optPlaying = g_m.playing;
        g_optOn = true;
        g_optUntil = now + 1200;
    }
    g_dirty = true;
}

// The progress bar was clicked or released at `frac` (0..1): jump there, and show the
// target at once (the player answers late).
void SeekFrac(float frac) {
    frac = std::clamp(frac, 0.0f, 1.0f);
    double sec = frac * g_m.dur;
    SeekCommand(sec);
    ULONGLONG now = GetTickCount64();
    g_m.pos = sec;
    g_m.posTick = now;
    g_seekHold = true;
    g_seekTarget = sec;
    g_seekTick = now;
    g_seekUntil = now + 2000;
    g_dirty = true;
}

std::wstring Mmss(double sec) {
    int s = (int)(sec + 0.5);
    wchar_t b[24];
    if (s >= 3600) wsprintfW(b, L"%d:%02d:%02d", s / 3600, (s / 60) % 60, s % 60);
    else wsprintfW(b, L"%d:%02d", s / 60, s % 60);
    return b;
}

// ---------------------------------------------------------------- drawing
// Critically-damped spring curve: fast start, long soft settle, normalized velocity in [0..1].
void SpringEval(float t, float& pos, float& velNorm) {
    t = std::clamp(t, 0.0f, 1.0f);
    if (t <= 0.0f) { pos = 0.0f; velNorm = 0.0f; return; }
    if (t >= 1.0f) { pos = 1.0f; velNorm = 0.0f; return; }
    constexpr float k = 6.2f;
    const float endVal = 1.0f - (1.0f + k) * std::exp(-k);
    float kt = k * t;
    float ex = std::exp(-kt);
    pos = (1.0f - (1.0f + kt) * ex) / endVal;
    float v = kt * std::exp(1.0f - kt);
    float tail = t > 0.85f ? (1.0f - t) / 0.15f : 1.0f;
    velNorm = std::clamp(v * tail, 0.0f, 1.0f);
}

const wchar_t* PageName(int page) {
    switch (page) {
        case P_CLOCK: return g_ui->pageClock;
        case P_CAL: return g_ui->pageCalendar;
        case P_MUSIC: return g_ui->pageMusic;
        case P_WEATHER: return g_ui->pageWeather;
        case P_NOTES: return g_ui->pageNotes;
        default: return L"";
    }
}

void PageDotMetrics(bool edit, float& dotD, float& pillH, float& gapY) {
    if (edit) {
        dotD = 6.5f * S;
        pillH = 14.0f * S;
        gapY = 5.5f * S;
    } else {
        dotD = 4.5f * S;
        pillH = 11.0f * S;
        gapY = 4.5f * S;
    }
}

float PageDotColumnX(int ci) {
    return (g_set.vertical || ci == 0) ? (g_bar.X + 10 * S)
                     : (g_cell[ci - 1].X + g_cell[ci - 1].Width + 18 * S);
}

RectF PageDotRect(int ci, int dotIdx, bool hitBox) {
    int n = ActivePageCount();
    float dotD, pillH, gapY;
    PageDotMetrics(g_editMode, dotD, pillH, gapY);
    float totalH = n * dotD + (pillH - dotD) + (n - 1) * gapY;
    float cx = PageDotColumnX(ci);
    float y = g_cell[ci].Y + (g_cell[ci].Height - totalH) * 0.5f;
    const CellStack& st = g_stack[ci];
    int curIdx = IndexOfPage(st.page);
    if (curIdx < 0) curIdx = 0;
    float e = 0.0f, vel = 0.0f;
    if (st.anim) SpringEval(st.animT, e, vel);
    for (int k = 0; k < n; k++) {
        float w = st.anim
            ? ((k == st.fromIdx ? (1.0f - e) : 0.0f) + (k == st.toIdx ? e : 0.0f))
            : (k == curIdx ? 1.0f : 0.0f);
        float h = dotD + (pillH - dotD) * w;
        if (k == dotIdx) {
            if (hitBox) {
                float hw = 18.0f * S;
                return RectF(cx - hw * 0.5f, y - gapY * 0.5f, hw, h + gapY);
            }
            return RectF(cx - dotD * 0.5f, y, dotD, h);
        }
        y += h + gapY;
    }
    return RectF();
}

void DrawPageDotsAndDividers(Graphics& g) {
    if (g_locked && !g_editMode) {
        // Locked: hide page dots and restore subtle vertical dividers between cells.
        for (int i = 1; i < C_COUNT; i++) {
            if (g_set.vertical) {
                Pen divider(Ca(38, 255, 255, 255), S);
                float lineY = g_cell[i].Y - 16 * S;
                g.DrawLine(&divider, g_cell[i].X, lineY, g_cell[i].GetRight(), lineY);
                continue;
            }
            float dx = g_cell[i - 1].X + g_cell[i - 1].Width + 18 * S;
            float dy = g_cell[i].Y + 12 * S;
            float dh = g_cell[i].Height - 24 * S;
            Color cols[3] = {Ca(0, 255, 255, 255), Ca(42, 255, 255, 255), Ca(0, 255, 255, 255)};
            REAL pos[3] = {0.0f, 0.5f, 1.0f};
            LinearGradientBrush br(PointF(dx, dy), PointF(dx, dy + dh), cols[0], cols[2]);
            br.SetInterpolationColors(cols, pos, 3);
            g.FillRectangle(&br, dx - 0.5f * S, dy, 1.0f * S, dh);
        }
        return;
    }

    int n = ActivePageCount();
    float dotD, pillH, gapY;
    PageDotMetrics(g_editMode, dotD, pillH, gapY);
    float totalH = n * dotD + (pillH - dotD) + (n - 1) * gapY;

    for (int i = 0; i < C_COUNT; i++) {
        float cx = PageDotColumnX(i);
        float y = g_cell[i].Y + (g_cell[i].Height - totalH) * 0.5f;
        const CellStack& st = g_stack[i];
        int curIdx = IndexOfPage(st.page);
        if (curIdx < 0) curIdx = 0;
        float e = 0.0f, vel = 0.0f;
        if (st.anim) SpringEval(st.animT, e, vel);
        for (int k = 0; k < n; k++) {
            float w = st.anim
                ? ((k == st.fromIdx ? (1.0f - e) : 0.0f) + (k == st.toIdx ? e : 0.0f))
                : (k == curIdx ? 1.0f : 0.0f);
            float h = dotD + (pillH - dotD) * w;
            bool hot = g_editMode && g_hoverDotCell == i && g_hoverDotIdx == k;
            if (hot) {
                GraphicsPath hp;
                float pad = 2.5f * S;
                RRect(hp, cx - dotD * 0.5f - pad, y - pad, dotD + pad * 2, h + pad * 2,
                      (dotD + pad * 2) * 0.5f);
                SolidBrush hb(Ca(42, 255, 255, 255));
                g.FillPath(&hb, &hp);
            }
            int baseA = g_editMode ? 110 : 80;
            int a = (int)std::lround((float)baseA + (245.0f - (float)baseA) * (hot ? (std::max)(w, 0.7f) : w));
            GraphicsPath dp;
            RRect(dp, cx - dotD * 0.5f, y, dotD, h, dotD * 0.5f);
            SolidBrush db(Ca(a, 255, 255, 255));
            g.FillPath(&db, &dp);
            y += h + gapY;
        }
    }
}

void EditControlsLayout(RectF& capsule, RectF& doneBtn, RectF& lockBtn) {
    float doneW = 76 * S;
    float lockW = 28 * S;
    float btnH = 28 * S;
    float gap = 4 * S;
    float pad = 3 * S;
    float capW = doneW + gap + lockW + pad * 2;
    float capH = btnH + pad * 2;
    float capX = g_bar.X + (g_bar.Width - capW) * 0.5f;
    float t = std::clamp((float)((NowSec() - g_editStartTime) / 0.21), 0.0f, 1.0f);
    float gapY = (12.0f - 9.0f * (1 - t) * (1 - t) * (1 - t)) * S;
    float capY = g_controlsAbove ? g_bar.Y - capH - gapY : g_bar.GetBottom() + gapY;
    capsule = RectF(capX, capY, capW, capH);
    doneBtn = RectF(capX + pad, capY + pad, doneW, btnH);
    lockBtn = RectF(doneBtn.X + doneW + gap, capY + pad, lockW, btnH);
}

void DrawLockGlyph(Graphics& g, float cx, float cy, float sz, bool locked, Color col) {
    float bw = sz * 0.64f, bh = sz * 0.46f;
    float bx = cx - bw * 0.5f, by = cy + sz * 0.02f;
    GraphicsPath body;
    RRect(body, bx, by, bw, bh, 2.0f * S);
    SolidBrush fb(col);
    g.FillPath(&fb, &body);

    float sw = sz * 0.38f, sh = sz * 0.42f;
    float sx = cx - sw * 0.5f;
    float sy = by - sh * 0.62f;
    Pen sp(col, 1.5f * S);
    sp.SetStartCap(LineCapRound);
    sp.SetEndCap(LineCapRound);
    if (locked) {
        g.DrawArc(&sp, sx, sy, sw, sh, 180.0f, 180.0f);
        g.DrawLine(&sp, sx, sy + sh * 0.5f, sx, by + 1.0f * S);
        g.DrawLine(&sp, sx + sw, sy + sh * 0.5f, sx + sw, by + 1.0f * S);
    } else {
        g.DrawArc(&sp, sx + sw * 0.25f, sy - 1.0f * S, sw, sh, 180.0f, 180.0f);
        g.DrawLine(&sp, sx + sw * 0.25f, sy - 1.0f * S + sh * 0.5f,
                   sx + sw * 0.25f, by + 1.0f * S);
    }
}

void DrawEditModeOverlay(Graphics& g) {
    if (!g_editMode) return;
    float pulse = 0.5f - 0.5f * std::cos((float)((NowSec() - g_editStartTime) * 2.4));

    for (int i = 0; i < C_COUNT; i++) {
        const RectF& c = g_cell[i];
        RectF ring(c.X - 2 * S, c.Y - 2 * S, c.Width + 4 * S, c.Height + 4 * S);
        GraphicsPath gp;
        RRect(gp, ring.X, ring.Y, ring.Width, ring.Height, 18 * S);

        // Gentle breathing outer halo + soft ~22% white outline
        Pen halo(Ca((int)std::lround(10.0f + 16.0f * pulse), 255, 255, 255), 3.6f * S);
        g.DrawPath(&halo, &gp);
        Pen outline(Ca((int)std::lround(46.0f + 22.0f * pulse), 255, 255, 255), 1.25f * S);
        g.DrawPath(&outline, &gp);

        // Widget name caption centred along the cell's top margin
        TxtShadow(g, PageName(g_stack[i].page), fSmallB.get(), Ca(200, 255, 255, 255),
                  RectF(c.X, c.Y - 14.5f * S, c.Width, 13 * S),
                  StringAlignmentCenter, StringAlignmentCenter, true, 100);
    }

    // Detached controls: "Done" / "Bitti" + Lock toggle
    RectF cap, doneBtn, lockBtn;
    EditControlsLayout(cap, doneBtn, lockBtn);
    float capR = cap.Height * 0.5f;

    for (int k = 0; k < 3; k++) {
        float exp = (k + 1) * 1.4f * S;
        GraphicsPath sp;
        RRect(sp, cap.X - exp, cap.Y - exp * 0.4f + (k + 1) * 1.0f * S,
              cap.Width + exp * 2, cap.Height + exp * 1.4f, capR + exp);
        SolidBrush sb(Ca(20, 0, 0, 0));
        g.FillPath(&sb, &sp);
    }
    GraphicsPath cp;
    RRect(cp, cap.X, cap.Y, cap.Width, cap.Height, capR);
    SolidBrush cb(g_set.light ? Color(240, 246, 248, 252) : Ca(198, 16, 16, 20));
    g.FillPath(&cb, &cp);
    {
        GraphicsPath rim;
        rim.SetFillMode(FillModeAlternate);
        RRect(rim, cap.X, cap.Y, cap.Width, cap.Height, capR);
        RRect(rim, cap.X, cap.Y + 1.0f * S, cap.Width, cap.Height - 1.0f * S,
              (std::max)(1.0f, capR - 0.5f * S));
        LinearGradientBrush rb(PointF(cap.X, cap.Y), PointF(cap.X, cap.Y + capR),
                               Ca(44, 255, 255, 255), Ca(0, 255, 255, 255));
        g.FillPath(&rb, &rim);
    }

    // Done button
    {
        GraphicsPath dp;
        RRect(dp, doneBtn.X, doneBtn.Y, doneBtn.Width, doneBtn.Height, doneBtn.Height * 0.5f);
        int fillA = g_pressDoneBtn ? 88 : (g_hoverDoneBtn ? 60 : 38);
        SolidBrush db(Ca(fillA, 255, 255, 255));
        g.FillPath(&db, &dp);
        Txt(g, g_ui->done, fLabel.get(), Ca(245, 255, 255, 255),
            doneBtn, StringAlignmentCenter, StringAlignmentCenter, true);
    }

    // Lock toggle icon button
    {
        int fillA = g_pressLockBtn ? 75 : (g_hoverLockBtn ? 46 : (g_locked ? 34 : 16));
        SolidBrush lb(g_locked
                          ? Ca(fillA, NOTE_ACCENT[0], NOTE_ACCENT[1], NOTE_ACCENT[2])
                          : Ca(fillA, 255, 255, 255));
        g.FillEllipse(&lb, lockBtn);
        Color iconCol = g_locked
                            ? Ca(245, NOTE_ACCENT[0], NOTE_ACCENT[1], NOTE_ACCENT[2])
                            : Ca(g_hoverLockBtn ? 245 : 195, 255, 255, 255);
        DrawLockGlyph(g, lockBtn.X + lockBtn.Width * 0.5f, lockBtn.Y + lockBtn.Height * 0.5f,
                      13.0f * S, g_locked, iconCol);
    }
}

void DrawClock(Graphics& g, const RectF& c, const SYSTEMTIME& lt) {
    float R = (std::min)(c.Width, c.Height) / 2 - 1 * S;
    float cx = c.X + c.Width / 2, cy = c.Y + c.Height / 2;
    const float kPi = 3.14159265f;

    SolidBrush face(g_set.light ? Color(128, 255, 255, 255) : Ca(64, 0, 0, 0));
    g.FillEllipse(&face, cx - R, cy - R, R * 2, R * 2);
    Pen ring(Ca(40, 255, 255, 255), 1.0f * S);
    g.DrawEllipse(&ring, cx - R, cy - R, R * 2, R * 2);

    for (int i = 0; i < 60; i++) {
        bool major = i % 5 == 0;
        float a = i * 6 * kPi / 180;
        float r1 = R - 3.5f * S, r2 = R - (major ? 10.0f : 6.5f) * S;
        Pen p(major ? Ca(235, 255, 255, 255) : Ca(85, 255, 255, 255), (major ? 2.0f : 1.0f) * S);
        p.SetStartCap(LineCapRound);
        p.SetEndCap(LineCapRound);
        g.DrawLine(&p, cx + std::sin(a) * r1, cy - std::cos(a) * r1, cx + std::sin(a) * r2,
                   cy - std::cos(a) * r2);
    }
    const wchar_t* nums[4] = {L"12", L"3", L"6", L"9"};
    for (int i = 0; i < 4; i++) {
        float a = i * 90 * kPi / 180, rn = R - 22 * S;
        float nx = cx + std::sin(a) * rn, ny = cy - std::cos(a) * rn;
        Txt(g, nums[i], fNumeral.get(), Ca(245, 255, 255, 255),
            RectF(nx - 16 * S, ny - 10 * S, 32 * S, 20 * S), StringAlignmentCenter,
            StringAlignmentCenter);
    }

    auto hand = [&](float deg, float len, float tail, float w, Color col) {
        float a = deg * kPi / 180;
        float dx = std::sin(a), dy = -std::cos(a);
        Pen p(col, w);
        p.SetStartCap(LineCapRound);
        p.SetEndCap(LineCapRound);
        g.DrawLine(&p, cx - dx * tail, cy - dy * tail, cx + dx * len, cy + dy * len);
    };
    float hourDeg = ((lt.wHour % 12) + lt.wMinute / 60.0f) * 30.0f;
    float minDeg = (lt.wMinute + lt.wSecond / 60.0f) * 6.0f;
    float secDeg = lt.wSecond * 6.0f;
    hand(hourDeg, R * 0.50f, 0, 4.2f * S, Ca(255, 255, 255, 255));
    hand(minDeg, R * 0.76f, 0, 3.0f * S, Ca(255, 255, 255, 255));
    hand(secDeg, R * 0.84f, R * 0.18f, 1.5f * S, Ca(255, ORANGE[0], ORANGE[1], ORANGE[2]));
    SolidBrush dot(Ca(255, ORANGE[0], ORANGE[1], ORANGE[2]));
    g.FillEllipse(&dot, cx - 3.6f * S, cy - 3.6f * S, 7.2f * S, 7.2f * S);
    SolidBrush hole(Ca(255, 30, 30, 30));
    g.FillEllipse(&hole, cx - 1.3f * S, cy - 1.3f * S, 2.6f * S, 2.6f * S);
}

int DaysInMonth(int y, int m) {
    static const int d[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m == 2 && ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0)) return 29;
    return d[m - 1];
}

void DrawCalendar(Graphics& g, const RectF& c, const SYSTEMTIME& lt) {
    wchar_t wd[48] = L"", my[48] = L"";
    GetDateFormatEx(g_dateLoc, 0, &lt, L"dddd", wd, 48, nullptr);
    std::wstring wdUp = Upper(wd);
    wchar_t day[8];
    wsprintfW(day, L"%d", lt.wDay);

    if (c.Width < 200 * S) {
        // compact: weekday label (red), big day number, short month+year; no month grid
        GetDateFormatEx(g_dateLoc, 0, &lt, L"MMM yyyy", my, 48, nullptr);
        float maxW = c.Width - 10 * S;
        Txt(g, wdUp, fSmallB.get(), Ca(255, RED[0], RED[1], RED[2]),
            RectF(c.X + 5 * S, c.Y + 8 * S, maxW, 15 * S),
            StringAlignmentCenter, StringAlignmentNear, true);
        Txt(g, day, fNum.get(), Ca(255, 255, 255, 255),
            RectF(c.X, c.Y + 23 * S, c.Width, 58 * S),
            StringAlignmentCenter, StringAlignmentCenter);
        {
            StringFormat mf(StringFormat::GenericTypographic());
            RectF bb;
            g.MeasureString(my, -1, fSmall.get(), PointF(0, 0), &mf, &bb);
            std::unique_ptr<Font> fit;
            Font* mfont = fSmall.get();
            if (bb.Width > maxW && bb.Width > 1.0f) {
                FontFamily fam;
                fSmall->GetFamily(&fam);
                fit.reset(new Font(&fam, fSmall->GetSize() * maxW / bb.Width, fSmall->GetStyle(),
                                   UnitPixel));
                mfont = fit.get();
            }
            Txt(g, my, mfont, Ca(160, 255, 255, 255),
                RectF(c.X + 5 * S, c.Y + 86 * S, maxW, 16 * S),
                StringAlignmentCenter, StringAlignmentNear, true);
        }
        return;
    }

    // wide: left block (weekday, big number, month+year) + right month grid
    GetDateFormatEx(g_dateLoc, DATE_YEARMONTH, &lt, nullptr, my, 48, nullptr);
    float lx = c.X + 4 * S;
    float lw = 96 * S;
    Txt(g, wdUp, fSmallB.get(), Ca(255, RED[0], RED[1], RED[2]),
        RectF(lx, c.Y + 6 * S, lw, 14 * S), StringAlignmentNear, StringAlignmentNear, true);
    Txt(g, day, fNum.get(), Ca(255, 255, 255, 255), RectF(lx - 2 * S, c.Y + 19 * S, lw, 60 * S));
    {
        // shrink long month names (e.g. "Tháng Mười Một 2026") to stay clear of the grid
        float maxW = lw + 6 * S;
        StringFormat mf(StringFormat::GenericTypographic());
        RectF bb;
        g.MeasureString(my, -1, fSmall.get(), PointF(0, 0), &mf, &bb);
        std::unique_ptr<Font> fit;
        Font* mfont = fSmall.get();
        if (bb.Width > maxW && bb.Width > 1.0f) {
            FontFamily fam;
            fSmall->GetFamily(&fam);
            fit.reset(new Font(&fam, fSmall->GetSize() * maxW / bb.Width, fSmall->GetStyle(),
                               UnitPixel));
            mfont = fit.get();
        }
        Txt(g, my, mfont, Ca(160, 255, 255, 255), RectF(lx, c.Y + 83 * S, maxW + 2 * S, 16 * S),
            StringAlignmentNear, StringAlignmentNear, true);
    }

    // right block: month grid
    float gx = c.X + 108 * S, gw = c.Width - 112 * S, colW = gw / 7, rowH = 15 * S;
    float gy = c.Y + 4 * S;
    for (int i = 0; i < 7; i++) {
        Txt(g, g_wdInit[i], fSmallB.get(), Ca(110, 255, 255, 255),
            RectF(gx + i * colW, gy, colW, rowH), StringAlignmentCenter, StringAlignmentCenter);
    }
    int first = ((lt.wDayOfWeek - (lt.wDay - 1)) % 7 + 7) % 7;  // 0 = Sunday
    int off = (((first + 6) % 7) - g_firstDow + 7) % 7;         // column of the 1st
    int n = DaysInMonth(lt.wYear, lt.wMonth);
    for (int d = 1; d <= n; d++) {
        int idx = off + d - 1;
        int col = idx % 7, row = idx / 7;
        RectF cell(gx + col * colW, gy + (row + 1) * rowH + 3 * S, colW, rowH);
        wchar_t t[8];
        wsprintfW(t, L"%d", d);
        if (d == lt.wDay) {
            SolidBrush b(Ca(255, RED[0], RED[1], RED[2]));
            float rr = 7.6f * S;
            g.FillEllipse(&b, cell.X + colW / 2 - rr, cell.Y + rowH / 2 - rr, rr * 2, rr * 2);
            Txt(g, t, fSmallB.get(), Color(255, 255, 255, 255), cell, StringAlignmentCenter,
                StringAlignmentCenter);
        } else {
            Txt(g, t, fTiny.get(), Ca(((g_firstDow + col) % 7) >= 5 ? 130 : 215, 255, 255, 255), cell,
                StringAlignmentCenter, StringAlignmentCenter);
        }
    }
}

void FillTri(Graphics& g, Color col, PointF a, PointF b, PointF c2) {
    PointF pts[3] = {a, b, c2};
    SolidBrush br(col);
    g.FillPolygon(&br, pts, 3);
}

struct MusicLayout {
    int mode = 2;  // 0 = compact (<200 px), 1 = medium (200-260 px), 2 = wide (>260 px)
    RectF art;
    float colX = 0, colW = 0;
    bool hasBtn[B_COUNT] = {};
    RectF btn[B_COUNT];
    bool hasProg = false;
    RectF prog;
};

MusicLayout CalcMusicLayout(const RectF& c) {
    MusicLayout ml;
    float w = c.Width / S;
    if (w < 200.0f) {
        ml.mode = 0;
        float as = 72 * S;
        ml.art = RectF(c.X + (c.Width - as) / 2, c.Y + 4 * S, as, as);
        float bs = 34 * S;
        float cx = c.X + c.Width / 2, cy = c.Y + 95 * S;
        ml.hasBtn[B_PLAY] = true;
        ml.btn[B_PLAY] = RectF(cx - bs / 2, cy - bs / 2, bs, bs);
    } else if (w <= 260.0f) {
        ml.mode = 1;
        float as = 92 * S;
        ml.art = RectF(c.X + 2 * S, c.Y + (c.Height - as) / 2, as, as);
        ml.colX = c.X + 104 * S;
        ml.colW = c.Width - 106 * S;
        float cx = ml.colX + ml.colW / 2, cy = c.Y + 92 * S, bs = 34 * S;
        float off[B_COUNT] = {-38 * S, 0, 38 * S};
        for (int i = 0; i < B_COUNT; i++) {
            ml.hasBtn[i] = true;
            ml.btn[i] = RectF(cx + off[i] - bs / 2, cy - bs / 2, bs, bs);
        }
    } else {
        ml.mode = 2;
        float as = 100 * S;
        ml.art = RectF(c.X, c.Y + (c.Height - as) / 2, as, as);
        ml.colX = c.X + 116 * S;
        ml.colW = c.Width - 116 * S;
        float cx = ml.colX + ml.colW / 2, cy = c.Y + 98 * S, bs = 36 * S;
        float off[B_COUNT] = {-46 * S, 0, 46 * S};
        for (int i = 0; i < B_COUNT; i++) {
            ml.hasBtn[i] = true;
            ml.btn[i] = RectF(cx + off[i] - bs / 2, cy - bs / 2, bs, bs);
        }
        ml.hasProg = true;
        ml.prog = RectF(ml.colX, c.Y + 60 * S, ml.colW, 16 * S);
    }
    return ml;
}

void DrawMusic(Graphics& g, int cellIdx, const RectF& c, bool interactive) {
    MusicLayout ml = CalcMusicLayout(c);
    RectF art = ml.art;
    float rad = (ml.mode == 0 ? 11.0f : 14.0f) * S;

    // album art shadow
    for (int i = 0; i < 6; i++) {
        float k = i * (ml.mode == 0 ? 1.1f : 1.6f) * S;
        GraphicsPath sp;
        RRect(sp, art.X - k, art.Y - k + 3 * S, art.Width + 2 * k, art.Height + 2 * k, rad + k);
        SolidBrush sb(Ca(9, 0, 0, 0));
        g.FillPath(&sb, &sp);
    }
    GraphicsPath ap;
    RRect(ap, art.X, art.Y, art.Width, art.Height, rad);
    if (g_artBmp) {
        int iw = g_artBmp->GetWidth(), ih = g_artBmp->GetHeight();
        float side = (float)(std::min)(iw, ih);
        GraphicsState st = g.Save();
        g.SetClip(&ap, CombineModeIntersect);
        g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
        g.DrawImage(g_artBmp.get(), art, (iw - side) / 2, (ih - side) / 2, side, side, UnitPixel);
        g.Restore(st);
    } else {
        LinearGradientBrush pb(PointF(art.X, art.Y), PointF(art.X, art.Y + art.Height),
                               Ca(62, 255, 255, 255), Ca(18, 255, 255, 255));
        g.FillPath(&pb, &ap);
        Txt(g, L"♪", fSym.get(), Ca(150, 255, 255, 255), art, StringAlignmentCenter,
            StringAlignmentCenter);
    }
    Pen artEdge(Ca(34, 255, 255, 255), 1.0f * S);
    g.DrawPath(&artEdge, &ap);

    // right column (medium and wide)
    if (ml.mode >= 1) {
        float colX = ml.colX, colW = ml.colW - 2 * S;
        float topOff = ml.mode == 1 ? 14 * S : 8 * S;
        std::wstring label = Upper(!g_m.have ? g_lang->music
                                             : (g_m.playing ? g_lang->playing : g_lang->paused));
        Txt(g, label, fSmallB.get(), Ca(125, 255, 255, 255),
            RectF(colX, c.Y + topOff, colW, 13 * S), StringAlignmentNear, StringAlignmentNear, true);
        std::wstring title = g_m.have && !g_m.title.empty() ? g_m.title : g_lang->idle;
        Txt(g, title, fTitle.get(), Ca(255, 255, 255, 255),
            RectF(colX, c.Y + topOff + 14 * S, colW, 20 * S),
            StringAlignmentNear, StringAlignmentNear, true);
        if (g_m.have)
            Txt(g, g_m.artist, fSmall.get(), Ca(150, 255, 255, 255),
                RectF(colX, c.Y + topOff + 34 * S, colW, 16 * S),
                StringAlignmentNear, StringAlignmentNear, true);
    }

    // progress (wide only)
    if (ml.hasProg && g_m.have && g_m.hasTimeline) {
        float colX = ml.colX, colW = ml.colW;
        double pos = g_m.pos;
        if (g_m.playing) pos += (GetTickCount64() - g_m.posTick) / 1000.0;
        pos = std::clamp(pos, 0.0, g_m.dur);
        bool scrubbing = interactive && g_scrubCell == cellIdx;
        if (scrubbing) pos = g_scrubFrac * g_m.dur;  // dragging: follow the mouse
        bool hot = interactive && (g_hoverProgCell == cellIdx || scrubbing) && g_m.canSeek;
        float labY = c.Y + 66 * S;  // the time labels stay where they are
        float bh = (hot ? 6.0f : 4.0f) * S, by = c.Y + 68 * S - bh / 2;
        GraphicsPath tp;
        RRect(tp, colX, by, colW, bh, bh / 2);
        SolidBrush tb(Ca(46, 255, 255, 255));
        g.FillPath(&tb, &tp);
        float fw = (std::max)(bh, colW * (float)(pos / g_m.dur));
        GraphicsPath fp;
        RRect(fp, colX, by, fw, bh, bh / 2);
        SolidBrush fb(Ca(hot ? 255 : 225, 255, 255, 255));
        g.FillPath(&fb, &fp);
        if (hot) {
            float kr = 6.0f * S, kx = (std::min)(colX + fw, colX + colW - kr);
            SolidBrush ks(Ca(60, 0, 0, 0));
            g.FillEllipse(&ks, kx - kr, by + bh / 2 - kr + 1.0f * S, kr * 2, kr * 2);
            SolidBrush kb(Ca(255, 255, 255, 255));
            g.FillEllipse(&kb, kx - kr, by + bh / 2 - kr, kr * 2, kr * 2);
        }
        Txt(g, Mmss(pos), fTiny.get(), Ca(120, 255, 255, 255), RectF(colX, labY + 6 * S, 60 * S, 12 * S));
        Txt(g, L"-" + Mmss(g_m.dur - pos), fTiny.get(), Ca(120, 255, 255, 255),
            RectF(colX + colW - 60 * S, labY + 6 * S, 60 * S, 12 * S), StringAlignmentFar);
    }

    // buttons
    float btnR = (ml.mode == 2 ? 16.0f : 15.0f) * S;
    for (int i = 0; i < B_COUNT; i++) {
        if (!ml.hasBtn[i]) continue;
        const RectF& b = ml.btn[i];
        bool enabled = !g_m.have ? false : (i == B_PREV ? g_m.canPrev : i == B_NEXT ? g_m.canNext : g_m.canToggle);
        bool hot = interactive && g_hoverCell == cellIdx && g_hoverBtn == i && enabled;
        bool pressed = interactive && g_pressCell == cellIdx && g_pressBtn == i && enabled;
        float cx = b.X + b.Width / 2, cy = b.Y + b.Height / 2;
        if (pressed) {
            SolidBrush pb2(Ca(70, 255, 255, 255));
            g.FillEllipse(&pb2, cx - btnR, cy - btnR, btnR * 2, btnR * 2);
        } else if (hot) {
            SolidBrush hb(Ca(34, 255, 255, 255));
            g.FillEllipse(&hb, cx - btnR, cy - btnR, btnR * 2, btnR * 2);
        }
        Color col = Ca(enabled ? 255 : 80, 255, 255, 255);
        if (i == B_PREV || i == B_NEXT) {
            float d = i == B_PREV ? -1.f : 1.f, w = 8.0f * S, h = 7.0f * S;
            for (int k = 0; k < 2; k++) {
                float bx = cx + d * (k - 0.5f) * w;
                FillTri(g, col, PointF(bx - d * w / 2, cy - h), PointF(bx - d * w / 2, cy + h),
                        PointF(bx + d * w / 2, cy));
            }
        } else if (g_m.playing) {
            float bw2 = 5.0f * S, bh2 = 15 * S, gp = 3.4f * S;
            GraphicsPath l, r;
            RRect(l, cx - gp - bw2, cy - bh2 / 2, bw2, bh2, 1.5f * S);
            RRect(r, cx + gp, cy - bh2 / 2, bw2, bh2, 1.5f * S);
            SolidBrush pb(col);
            g.FillPath(&pb, &l);
            g.FillPath(&pb, &r);
        } else {
            float h = 9.5f * S, w = 15 * S;
            FillTri(g, col, PointF(cx - w * 0.38f, cy - h), PointF(cx - w * 0.38f, cy + h),
                    PointF(cx + w * 0.62f, cy));
        }
    }
}

// ---------------------------------------------------------------- weather drawing
void WxCloud(Graphics& g, float cx, float cy, float s, int a) {
    // One path, filled once: overlapping parts of a semi-transparent cloud would show seams.
    GraphicsPath p(FillModeWinding);
    p.AddEllipse(cx - 0.40f * s, cy - 0.02f * s, 0.34f * s, 0.34f * s);
    p.AddEllipse(cx - 0.25f * s, cy - 0.30f * s, 0.50f * s, 0.50f * s);
    p.AddEllipse(cx + 0.06f * s, cy - 0.06f * s, 0.38f * s, 0.38f * s);
    p.AddRectangle(RectF(cx - 0.23f * s, cy + 0.12f * s, 0.48f * s, 0.20f * s));
    SolidBrush b(Ca(a, 255, 255, 255));
    g.FillPath(&b, &p);
}

void WxSun(Graphics& g, float cx, float cy, float r) {
    SolidBrush b(Ca(255, ORANGE[0], ORANGE[1], ORANGE[2]));
    g.FillEllipse(&b, cx - r, cy - r, 2 * r, 2 * r);
    Pen p(Ca(255, ORANGE[0], ORANGE[1], ORANGE[2]), r * 0.22f);
    p.SetStartCap(LineCapRound);
    p.SetEndCap(LineCapRound);
    for (int i = 0; i < 8; i++) {
        float a = i * 3.14159265f / 4;
        g.DrawLine(&p, cx + cosf(a) * r * 1.4f, cy + sinf(a) * r * 1.4f, cx + cosf(a) * r * 1.8f,
                   cy + sinf(a) * r * 1.8f);
    }
}

void WxMoon(Graphics& g, float cx, float cy, float r) {
    GraphicsPath full, cut;
    full.AddEllipse(cx - r, cy - r, 2 * r, 2 * r);
    cut.AddEllipse(cx - r + r * 0.55f, cy - r - r * 0.25f, 2 * r * 0.9f, 2 * r * 0.9f);
    Region reg(&full);
    reg.Exclude(&cut);
    SolidBrush b(Ca(235, 255, 255, 255));
    g.FillRegion(&b, &reg);
}

// s = size of the icon box; the picture is drawn around (cx, cy).
void DrawWxIcon(Graphics& g, float cx, float cy, float s, int code, bool day) {
    auto rain = [&](int n, bool heavy) {
        Pen p(Ca(255, 90, 170, 255), s * 0.045f);
        p.SetStartCap(LineCapRound);
        p.SetEndCap(LineCapRound);
        for (int i = 0; i < n; i++) {
            float x = cx - 0.20f * s + i * (0.40f * s / (n > 1 ? n - 1 : 1));
            g.DrawLine(&p, x, cy + 0.40f * s, x - 0.06f * s, cy + (heavy ? 0.62f : 0.55f) * s);
        }
    };
    bool partly = code == 2;
    if (code == 0 || code == 1) {
        if (day) WxSun(g, cx, cy, s * 0.22f);
        else WxMoon(g, cx, cy, s * 0.30f);
    } else if (partly) {
        if (day) WxSun(g, cx - 0.16f * s, cy - 0.16f * s, s * 0.15f);
        else WxMoon(g, cx - 0.16f * s, cy - 0.16f * s, s * 0.2f);
        WxCloud(g, cx + 0.06f * s, cy + 0.08f * s, s * 0.82f, 240);
    } else {
        WxCloud(g, cx, cy - 0.12f * s, s * 0.92f, code == 3 ? 225 : 240);
        if (code == 45 || code == 48) {
            Pen p(Ca(190, 255, 255, 255), s * 0.045f);
            p.SetStartCap(LineCapRound);
            p.SetEndCap(LineCapRound);
            for (int i = 0; i < 3; i++)
                g.DrawLine(&p, cx - 0.28f * s, cy + (0.36f + i * 0.11f) * s, cx + 0.28f * s,
                           cy + (0.36f + i * 0.11f) * s);
        } else if ((code >= 51 && code <= 57) || (code >= 61 && code <= 67) || (code >= 80 && code <= 82)) {
            rain(code >= 61 && code != 80 ? 4 : 3, code == 65 || code == 67 || code == 82);
        } else if ((code >= 71 && code <= 77) || code == 85 || code == 86) {
            SolidBrush b(Ca(240, 255, 255, 255));
            for (int i = 0; i < 3; i++) {
                float x = cx - 0.22f * s + i * 0.22f * s;
                float y = cy + (i == 1 ? 0.52f : 0.44f) * s;
                g.FillEllipse(&b, x - s * 0.04f, y - s * 0.04f, s * 0.08f, s * 0.08f);
            }
        } else if (code >= 95) {
            PointF bolt[6] = {PointF(cx + 0.04f * s, cy + 0.30f * s), PointF(cx - 0.12f * s, cy + 0.55f * s),
                              PointF(cx - 0.01f * s, cy + 0.55f * s), PointF(cx - 0.06f * s, cy + 0.78f * s),
                              PointF(cx + 0.16f * s, cy + 0.50f * s), PointF(cx + 0.04f * s, cy + 0.50f * s)};
            SolidBrush b(Ca(255, 255, 214, 10));
            g.FillPolygon(&b, bolt, 6);
        }
    }
}

bool WxTick() {
    unsigned seq = g_wxSeq.load();
    if (seq == g_wxSeqSeen) return false;
    g_wxSeqSeen = seq;
    std::lock_guard<std::mutex> lk(g_wxMx);
    g_wxUi = g_wx;
    return true;
}

// The Open-Meteo credit (CC BY 4.0 asks for it next to the data). It is kept faint on
// purpose so the bar stays calm.
void DrawWxCredit(Graphics& g, const RectF& r, StringAlignment ha) {
    Txt(g, L"Open-Meteo.com", fTiny.get(), Ca(70, 255, 255, 255), r, ha);
}

void DrawWeather(Graphics& g, const RectF& c) {
    const WxState& w = g_wxUi;
    if (w.status != WX_OK) {
        const wchar_t* msg = L"";
        if (w.status == WX_NEED_CITY) msg = g_ui->wxNeedCity;
        else if (w.status == WX_LOADING) msg = g_ui->wxLoading;
        else if (w.status == WX_NOT_FOUND) msg = g_ui->wxNotFound;
        else if (w.status == WX_ERROR) msg = g_ui->wxError;
        WxCloud(g, c.X + c.Width / 2, c.Y + c.Height / 2 - 18 * S, 44 * S, 70);
        StringFormat sf;
        sf.SetAlignment(StringAlignmentCenter);
        sf.SetLineAlignment(StringAlignmentNear);
        SolidBrush tb(Ca(150, 255, 255, 255));
        g.DrawString(msg, -1, fSmall.get(),
                     RectF(c.X + 4 * S, c.Y + c.Height / 2 + 12 * S, c.Width - 8 * S, 42 * S), &sf, &tb);
        return;
    }
    wchar_t tbuf[24];
    int t = (int)lround(w.temp);
    wsprintfW(tbuf, L"%d°", t);
    bool compact = c.Width < 160 * S;
    if (compact) {
        DrawWxIcon(g, c.X + c.Width / 2, c.Y + 24 * S, 50 * S, w.code, w.day);
        Txt(g, tbuf, fTemp.get(), Ca(255, 255, 255, 255), RectF(c.X, c.Y + 44 * S, c.Width, 42 * S),
            StringAlignmentCenter, StringAlignmentCenter);
        Txt(g, w.place, fSmallB.get(), Ca(150, 255, 255, 255), RectF(c.X + 4 * S, c.Y + 86 * S, c.Width - 8 * S, 14 * S),
            StringAlignmentCenter, StringAlignmentNear, true);
        DrawWxCredit(g, RectF(c.X, c.Y + 101 * S, c.Width, 12 * S), StringAlignmentCenter);
    } else {
        DrawWxIcon(g, c.X + 46 * S, c.Y + c.Height / 2 - 6 * S, 76 * S, w.code, w.day);
        float colX = c.X + 100 * S, colW = c.Width - 104 * S;
        Txt(g, w.place, fTitle.get(), Ca(255, 255, 255, 255), RectF(colX, c.Y + 22 * S, colW, 20 * S),
            StringAlignmentNear, StringAlignmentNear, true);
        Txt(g, tbuf, fNum.get(), Ca(255, 255, 255, 255), RectF(colX, c.Y + 40 * S, colW, 56 * S),
            StringAlignmentNear, StringAlignmentCenter);
        DrawWxCredit(g, RectF(colX, c.Y + 100 * S, colW, 12 * S), StringAlignmentNear);
    }
}

// ---------------------------------------------------------------- notes data & drawing
// All note access happens on the UI thread, so no mutex is needed.
constexpr size_t kMaxNotes = 500;
constexpr size_t kMaxNotesFileBytes = 8 * 1024 * 1024;
struct Note {
    int64_t id = 0;        // unique creation unix timestamp (+1 on collision)
    int64_t ts = 0;        // creation unix timestamp
    int64_t editedTs = 0;  // 0 = never edited
    bool pinned = false;
    std::wstring text;
    double addedSec = 0.0;  // non-zero while newly added note fades in inside the island
    bool expanded = false;  // UI-only: expanded in the island list
    float expandT = 0.0f;   // UI-only: animated expand progress 0..1
};
std::vector<Note> g_notes;  // pinned first, then newest first

struct NotesFileSig {
    bool exists = false;
    ULONGLONG mtime = 0;
    ULONGLONG size = 0;
    DWORD volume = 0;
    ULONGLONG fileIndex = 0;
    bool operator==(const NotesFileSig& o) const = default;
};
NotesFileSig g_notesFileSig;
bool g_notesReloadPending = false;

int64_t UnixNow() {
    FILETIME ft;
    GetSystemTimeAsFileTime(&ft);
    ULARGE_INTEGER uli;
    uli.LowPart = ft.dwLowDateTime;
    uli.HighPart = ft.dwHighDateTime;
    return (int64_t)(uli.QuadPart / 10000000ULL) - 11644473600LL;
}

std::string FormatUnixLocal(int64_t ts) {
    if (ts <= 0) return "1970-01-01 00:00";
    ULONGLONG ftVal = ((ULONGLONG)ts + 11644473600ULL) * 10000000ULL;
    FILETIME utc = {(DWORD)(ftVal & 0xFFFFFFFFULL), (DWORD)(ftVal >> 32)}, loc = {};
    SYSTEMTIME st = {};
    if (!FileTimeToLocalFileTime(&utc, &loc) || !FileTimeToSystemTime(&loc, &st))
        return "1970-01-01 00:00";
    char buf[32];
    snprintf(buf, sizeof(buf), "%04u-%02u-%02u %02u:%02u",
             (unsigned)st.wYear, (unsigned)st.wMonth, (unsigned)st.wDay,
             (unsigned)st.wHour, (unsigned)st.wMinute);
    return buf;
}

bool ParseLocalDateTime(const std::string& s, int64_t& outTs) {
    int y = 0, mo = 0, d = 0, h = 0, mi = 0;
    if (sscanf(s.c_str(), "%d-%d-%d %d:%d", &y, &mo, &d, &h, &mi) != 5) return false;
    if (y < 1970 || y > 2999 || mo < 1 || mo > 12 || d < 1 || d > 31 ||
        h < 0 || h > 23 || mi < 0 || mi > 59) return false;
    SYSTEMTIME st = {};
    st.wYear = (WORD)y;
    st.wMonth = (WORD)mo;
    st.wDay = (WORD)d;
    st.wHour = (WORD)h;
    st.wMinute = (WORD)mi;
    FILETIME loc = {}, utc = {};
    if (!SystemTimeToFileTime(&st, &loc) || !LocalFileTimeToFileTime(&loc, &utc)) return false;
    ULARGE_INTEGER uli;
    uli.LowPart = utc.dwLowDateTime;
    uli.HighPart = utc.dwHighDateTime;
    if (uli.QuadPart < 116444736000000000ULL) return false;
    outTs = (int64_t)(uli.QuadPart / 10000000ULL) - 11644473600LL;
    return true;
}

std::wstring FormatRelTime(int64_t ts, int64_t now) {
    int64_t diff = now > ts ? now - ts : 0;
    wchar_t buf[48] = {};
    if (diff < 60) return g_ui->relNow;
    if (diff < 3600) {
        swprintf(buf, ARRAYSIZE(buf), g_ui->relMinFmt, (int)(diff / 60));
        return buf;
    }
    if (diff < 86400) {
        swprintf(buf, ARRAYSIZE(buf), g_ui->relHourFmt, (int)(diff / 3600));
        return buf;
    }
    if (diff < 2 * 86400) return g_ui->relYesterday;
    if (diff < 7 * 86400) {
        swprintf(buf, ARRAYSIZE(buf), g_ui->relDayFmt, (int)(diff / 86400));
        return buf;
    }
    if (ts > 0) {
        ULONGLONG ftVal = ((ULONGLONG)ts + 11644473600ULL) * 10000000ULL;
        FILETIME utc = {(DWORD)(ftVal & 0xFFFFFFFFULL), (DWORD)(ftVal >> 32)}, loc = {};
        SYSTEMTIME st = {};
        if (FileTimeToLocalFileTime(&utc, &loc) && FileTimeToSystemTime(&loc, &st) &&
            GetDateFormatEx(g_dateLoc, 0, &st, L"d MMM", buf, (int)ARRAYSIZE(buf), nullptr))
            return buf;
    }
    swprintf(buf, ARRAYSIZE(buf), g_ui->relDayFmt, (int)(diff / 86400));
    return buf;
}

std::wstring NotesDir() {
    wchar_t buf[1024] = {};
    size_t n = Wh_GetModStoragePath(buf, ARRAYSIZE(buf));
    if (n == 0 || n >= ARRAYSIZE(buf)) return L"";
    return std::wstring(buf, n);
}

std::wstring NotesPathWithExt(const std::wstring& dir, const wchar_t* ext) {
    const std::wstring& sid = CurrentUserSid();
    if (dir.empty() || sid.empty()) return L"";
    return dir + L"\\notes-" + sid + ext;
}

std::wstring NotesFilePath() {
    return NotesPathWithExt(NotesDir(), L".txt");
}

struct UserOnlySecurity {
    SECURITY_ATTRIBUTES sa = {};
    PSECURITY_DESCRIPTOR sd = nullptr;
    bool valid = false;

    UserOnlySecurity() {
        const std::wstring& sid = CurrentUserSid();
        if (sid.empty()) return;
        std::wstring sddl = L"D:P(A;;FA;;;SY)(A;;FA;;;" + sid + L")";
        if (ConvertStringSecurityDescriptorToSecurityDescriptorW(
                sddl.c_str(), SDDL_REVISION_1, &sd, nullptr) && sd) {
            sa.nLength = sizeof(sa);
            sa.lpSecurityDescriptor = sd;
            sa.bInheritHandle = FALSE;
            valid = true;
        }
    }
    ~UserOnlySecurity() {
        if (sd) LocalFree(sd);
    }
    UserOnlySecurity(const UserOnlySecurity&) = delete;
    UserOnlySecurity& operator=(const UserOnlySecurity&) = delete;
    SECURITY_ATTRIBUTES* get() { return valid ? &sa : nullptr; }
};

std::wstring WritePrivateTemp(const std::wstring& dir, const std::string& data) {
    UserOnlySecurity sec;
    if (!sec.get()) return {};
    GUID id;
    wchar_t idText[39];
    if (FAILED(CoCreateGuid(&id)) || !StringFromGUID2(id, idText, ARRAYSIZE(idText))) return {};
    std::wstring suffix = std::wstring(L"-") + idText + L".tmp";
    std::wstring path = NotesPathWithExt(dir, suffix.c_str());
    if (path.empty()) return {};
    HANDLE f = CreateFileW(path.c_str(), GENERIC_WRITE, 0, sec.get(), CREATE_NEW,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return {};
    bool ok = true;
    const char* ptr = data.data();
    size_t remaining = data.size();
    while (remaining > 0) {
        DWORD chunk = (DWORD)(std::min)(remaining, (size_t)0x40000000u);
        DWORD wr = 0;
        if (!WriteFile(f, ptr, chunk, &wr, nullptr) || wr != chunk) {
            ok = false;
            break;
        }
        ptr += wr;
        remaining -= wr;
    }
    if (ok) ok = FlushFileBuffers(f) != FALSE;
    CloseHandle(f);
    if (!ok) {
        DeleteFileW(path.c_str());
        return {};
    }
    return path;
}

bool HasNonBlank(const std::string& s) {
    for (unsigned char c : s) {
        if (c != ' ' && c != '\t' && c != '\r' && c != '\n') return true;
    }
    return false;
}

bool NotesFileMissing(DWORD error) {
    return error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND;
}

std::optional<NotesFileSig> GetNotesFileSig(HANDLE file) {
    BY_HANDLE_FILE_INFORMATION info = {};
    if (!GetFileInformationByHandle(file, &info)) return std::nullopt;
    NotesFileSig sig;
    sig.exists = true;
    sig.mtime = (ULONGLONG(info.ftLastWriteTime.dwHighDateTime) << 32) |
                info.ftLastWriteTime.dwLowDateTime;
    sig.size = (ULONGLONG(info.nFileSizeHigh) << 32) | info.nFileSizeLow;
    sig.volume = info.dwVolumeSerialNumber;
    sig.fileIndex = (ULONGLONG(info.nFileIndexHigh) << 32) | info.nFileIndexLow;
    return sig;
}

std::optional<NotesFileSig> ReadNotesFileSig(const std::wstring& path) {
    if (path.empty()) return std::nullopt;
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ,
                              nullptr, OPEN_EXISTING, 0, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        if (NotesFileMissing(GetLastError())) return NotesFileSig{};
        return std::nullopt;
    }
    auto sig = GetNotesFileSig(file);
    CloseHandle(file);
    return sig;
}

bool NotesFileChangedOnDisk() {
    std::optional<NotesFileSig> current = ReadNotesFileSig(NotesFilePath());
    return !current || *current != g_notesFileSig;
}

void EnsureDir(const std::wstring& dir) {
    if (dir.empty()) return;
    for (size_t i = 0; i < dir.size(); i++) {
        if ((dir[i] == L'\\' || dir[i] == L'/') && i > 0 && dir[i - 1] != L':') {
            std::wstring sub = dir.substr(0, i);
            CreateDirectoryW(sub.c_str(), nullptr);
        }
    }
    CreateDirectoryW(dir.c_str(), nullptr);
}

std::string UnescapeNoteUtf8(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == '\\' && i + 1 < s.size()) {
            char nx = s[++i];
            if (nx == 'n') out += '\n';
            else if (nx == '\\') out += '\\';
            else out += nx;
        } else {
            out += s[i];
        }
    }
    return out;
}

std::wstring TrimNote(const std::wstring& raw) {
    std::wstring s;
    s.reserve(raw.size());
    for (size_t i = 0; i < raw.size(); i++) {
        if (raw[i] == L'\r') {
            if (i + 1 < raw.size() && raw[i + 1] == L'\n') continue;
            s += L'\n';
        } else {
            s += raw[i];
        }
    }
    while (!s.empty() && iswspace(s.back())) s.pop_back();
    size_t lead = 0;
    while (lead < s.size() && iswspace(s[lead])) lead++;
    s.erase(0, lead);
    return s;
}

std::wstring ToCrLf(const std::wstring& s) {
    std::wstring out;
    out.reserve(s.size() + 16);
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == L'\r') {
            if (i + 1 < s.size() && s[i + 1] == L'\n') continue;
            out += L"\r\n";
        } else if (s[i] == L'\n') {
            out += L"\r\n";
        } else {
            out += s[i];
        }
    }
    return out;
}

std::string TrimAscii(const std::string& s) {
    size_t a = 0, b = s.size();
    while (a < b && (unsigned char)s[a] <= ' ') a++;
    while (b > a && (unsigned char)s[b - 1] <= ' ') b--;
    return s.substr(a, b - a);
}

int64_t MakeUniqueNoteId(int64_t baseId, const std::vector<Note>& list) {
    int64_t id = baseId > 0 ? baseId : UnixNow();
    for (;;) {
        bool clash = false;
        for (const Note& n : list) {
            if (n.id == id) { clash = true; break; }
        }
        if (!clash) return id;
        id++;
    }
}

void SortNotesPinnedFirst() {
    std::stable_partition(g_notes.begin(), g_notes.end(), [](const Note& n) { return n.pinned; });
}

int FindNoteById(int64_t id) {
    for (size_t i = 0; i < g_notes.size(); i++)
        if (g_notes[i].id == id) return (int)i;
    return -1;
}

bool LoadNotes() {
    std::wstring dir = NotesDir();
    std::wstring path = NotesPathWithExt(dir, L".txt");
    if (path.empty()) return false;
    HANDLE f = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ,
                           nullptr, OPEN_EXISTING, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) {
        DWORD err = GetLastError();
        if (NotesFileMissing(err)) {
            g_notes.clear();
            g_notesFileSig = NotesFileSig{};
            return true;
        }
        return false;
    }
    auto fileSig = GetNotesFileSig(f);
    if (!fileSig || fileSig->size > kMaxNotesFileBytes) {
        CloseHandle(f);
        return false;
    }
    std::string data;
    if (fileSig->size > 0) {
        DWORD sz = (DWORD)fileSig->size;
        data.resize(sz);
        DWORD totalRead = 0;
        while (totalRead < sz) {
            DWORD rd = 0;
            if (!ReadFile(f, data.data() + totalRead, sz - totalRead, &rd, nullptr)) {
                CloseHandle(f);
                return false;
            }
            if (rd == 0) break;
            totalRead += rd;
        }
        if (totalRead != sz) {
            CloseHandle(f);
            return false;
        }
    }
    CloseHandle(f);

    // Strip UTF-8 BOM or decode UTF-16 (LE/BE) BOM to UTF-8
    std::string decodedUtf8;
    const std::string* parseSrc = &data;
    size_t startPos = 0;
    bool droppedContent = false;
    if (data.size() >= 3 && (unsigned char)data[0] == 0xEF &&
        (unsigned char)data[1] == 0xBB && (unsigned char)data[2] == 0xBF) {
        startPos = 3;
    } else if (data.size() >= 2 &&
               (((unsigned char)data[0] == 0xFF && (unsigned char)data[1] == 0xFE) ||
                ((unsigned char)data[0] == 0xFE && (unsigned char)data[1] == 0xFF))) {
        bool bigEndian = (unsigned char)data[0] == 0xFE;
        size_t payloadBytes = data.size() - 2;
        if ((payloadBytes & 1u) != 0) droppedContent = true;
        size_t wcharCount = payloadBytes / 2;
        std::wstring ws(wcharCount, L'\0');
        for (size_t i = 0; i < wcharCount; i++) {
            unsigned char b0 = (unsigned char)data[2 + i * 2];
            unsigned char b1 = (unsigned char)data[2 + i * 2 + 1];
            ws[i] = bigEndian ? (wchar_t)(((unsigned)b0 << 8) | b1)
                              : (wchar_t)(((unsigned)b1 << 8) | b0);
        }
        if (!ws.empty() && WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, ws.data(),
                                              (int)ws.size(), nullptr, 0, nullptr, nullptr) == 0) {
            droppedContent = true;
        }
        decodedUtf8 = Utf8(ws);
        parseSrc = &decodedUtf8;
        startPos = 0;
    }

    const std::string& src = *parseSrc;
    if (src.size() > startPos &&
        MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, src.data() + startPos,
                            (int)(src.size() - startPos), nullptr, 0) == 0) {
        droppedContent = true;
    }
    std::vector<std::string> lines;
    size_t pos = startPos;
    while (pos <= src.size()) {
        size_t nl = src.find('\n', pos);
        if (nl == std::string::npos) {
            std::string l = src.substr(pos);
            if (!l.empty() && l.back() == '\r') l.pop_back();
            lines.push_back(std::move(l));
            break;
        }
        size_t end = nl;
        if (end > pos && src[end - 1] == '\r') end--;
        lines.push_back(src.substr(pos, end - pos));
        pos = nl + 1;
        if (pos == src.size()) break;
    }

    bool isNewFmt = false;
    for (const std::string& l : lines) {
        if (l.rfind("=== ", 0) == 0 || l.rfind("# ", 0) == 0) {
            isNewFmt = true;
            break;
        }
    }

    std::vector<Note> parsed;
    if (isNewFmt) {
        bool inRec = false;
        Note cur;
        std::vector<std::string> body;
        auto flushRec = [&]() {
            if (!inRec) return;
            while (!body.empty() && TrimAscii(body.back()).empty()) body.pop_back();
            std::string joined;
            for (size_t i = 0; i < body.size(); i++) {
                if (i > 0) joined += '\n';
                joined += body[i];
            }
            std::wstring w = TrimNote(FromUtf8(joined));
            if (!w.empty()) {
                if (parsed.size() < kMaxNotes) {
                    cur.text = std::move(w);
                    cur.id = MakeUniqueNoteId(cur.id > 0 ? cur.id : cur.ts, parsed);
                    if (cur.ts <= 0) cur.ts = cur.id;
                    parsed.push_back(std::move(cur));
                } else {
                    droppedContent = true;
                }
            } else if (HasNonBlank(joined)) {
                droppedContent = true;
            }
            cur = Note();
            body.clear();
            inRec = false;
        };

        for (const std::string& line : lines) {
            if (line.rfind("=== ", 0) == 0) {
                flushRec();
                inRec = true;
                cur = Note();
                std::string hdr = line.substr(4);
                // Split by UTF-8 middle dot " · " (\xC2\xB7)
                std::vector<std::string> parts;
                size_t p = 0;
                const std::string sep = "\xC2\xB7";
                while (p <= hdr.size()) {
                    size_t fnd = hdr.find(sep, p);
                    if (fnd == std::string::npos) {
                        parts.push_back(TrimAscii(hdr.substr(p)));
                        break;
                    }
                    parts.push_back(TrimAscii(hdr.substr(p, fnd - p)));
                    p = fnd + sep.size();
                }
                int64_t parsedTs = 0;
                int64_t parsedId = 0;
                if (!parts.empty()) ParseLocalDateTime(parts[0], parsedTs);
                for (size_t i = 1; i < parts.size(); i++) {
                    const std::string& tok = parts[i];
                    if (tok == "pinned") {
                        cur.pinned = true;
                    } else if (tok.rfind("id ", 0) == 0) {
                        char* ep = nullptr;
                        long long v = std::strtoll(tok.c_str() + 3, &ep, 10);
                        if (ep != tok.c_str() + 3 && v > 0) parsedId = (int64_t)v;
                    } else if (tok.rfind("edited ", 0) == 0) {
                        int64_t ets = 0;
                        if (ParseLocalDateTime(tok.substr(7), ets)) cur.editedTs = ets;
                        else cur.editedTs = 1;
                    }
                }
                if (parsedId > 0 && parsedTs > 0) {
                    cur.id = parsedId;
                    cur.ts = (std::llabs(parsedId - parsedTs) < 60) ? parsedId : parsedTs;
                } else if (parsedId > 0) {
                    cur.id = parsedId;
                    cur.ts = parsedId;
                } else if (parsedTs > 0) {
                    cur.id = parsedTs;
                    cur.ts = parsedTs;
                } else {
                    cur.ts = UnixNow();
                    cur.id = cur.ts;
                }
            } else if (inRec) {
                if (line.rfind(" === ", 0) == 0) body.push_back(line.substr(1));
                else body.push_back(line);
            } else {
                if (HasNonBlank(line) && TrimAscii(line) != "# Glass Widget Bar notes") {
                    droppedContent = true;
                }
            }
        }
        flushRec();
    } else {
        // Legacy v0.5 format: <unix>\t<escaped text> (converted to v0.6 on first save)
        for (const std::string& line : lines) {
            if (!HasNonBlank(line)) continue;
            if (parsed.size() >= kMaxNotes) {
                droppedContent = true;
                break;
            }
            size_t tab = line.find('\t');
            if (tab == std::string::npos) {
                droppedContent = true;
                continue;
            }
            char* ep = nullptr;
            long long ts = std::strtoll(line.c_str(), &ep, 10);
            if (ep == line.c_str()) {
                droppedContent = true;
                continue;
            }
            std::wstring text = TrimNote(FromUtf8(UnescapeNoteUtf8(line.substr(tab + 1))));
            if (text.empty()) {
                droppedContent = true;
                continue;
            }
            Note n;
            n.ts = (int64_t)ts;
            n.id = MakeUniqueNoteId(n.ts, parsed);
            n.text = std::move(text);
            parsed.push_back(std::move(n));
        }
    }

    if (droppedContent) {
        std::wstring bak = NotesPathWithExt(dir, L".bak");
        std::wstring bakTmp = WritePrivateTemp(dir, data);
        if (bakTmp.empty()) return false;
        if (!MoveFileExW(bakTmp.c_str(), bak.c_str(), MOVEFILE_REPLACE_EXISTING)) {
            DeleteFileW(bakTmp.c_str());
            return false;
        }
    }
    g_notes = std::move(parsed);
    SortNotesPinnedFirst();
    g_notesFileSig = *fileSig;
    return true;
}

bool SaveNotes() {
    std::wstring dir = NotesDir();
    if (dir.empty() || CurrentUserSid().empty()) return false;
    EnsureDir(dir);

    std::string out;
    out += "\xEF\xBB\xBF";  // UTF-8 BOM
    out += "# Glass Widget Bar notes\r\n";

    for (const Note& n : g_notes) {
        out += "\r\n=== ";
        out += FormatUnixLocal(n.ts);
        out += " \xC2\xB7 id ";
        char ib[32];
        snprintf(ib, sizeof(ib), "%lld", (long long)n.id);
        out += ib;
        if (n.pinned) out += " \xC2\xB7 pinned";
        if (n.editedTs > 0) {
            out += " \xC2\xB7 edited ";
            out += FormatUnixLocal(n.editedTs);
        }
        out += "\r\n";

        std::string utf = Utf8(n.text);
        size_t p = 0;
        while (p <= utf.size()) {
            size_t nl = utf.find('\n', p);
            std::string ln = (nl == std::string::npos) ? utf.substr(p) : utf.substr(p, nl - p);
            if (!ln.empty() && ln.back() == '\r') ln.pop_back();
            if (ln.rfind("=== ", 0) == 0) out += ' ';
            out += ln;
            out += "\r\n";
            if (nl == std::string::npos) break;
            p = nl + 1;
        }
    }

    if (out.size() > kMaxNotesFileBytes) return false;
    std::wstring dst = NotesPathWithExt(dir, L".txt");
    std::wstring tmp = WritePrivateTemp(dir, out);
    if (tmp.empty()) return false;
    std::optional<NotesFileSig> saved = ReadNotesFileSig(tmp);
    std::optional<NotesFileSig> current = ReadNotesFileSig(dst);
    DWORD moveFlags = g_notesFileSig.exists ? MOVEFILE_REPLACE_EXISTING : 0;
    if (!saved || !saved->exists || !current || *current != g_notesFileSig ||
        !MoveFileExW(tmp.c_str(), dst.c_str(), moveFlags)) {
        DeleteFileW(tmp.c_str());
        return false;
    }
    g_notesFileSig = *saved;
    return true;
}

void OnNotesReloadedUi();

bool ReloadNotesPreservingUiState() {
    struct UiKeep { int64_t id; bool expanded; float expandT; double addedSec; };
    std::vector<UiKeep> kept;
    kept.reserve(g_notes.size());
    for (const Note& n : g_notes) {
        if (n.expanded || n.expandT > 0.0f || n.addedSec > 0.0)
            kept.push_back({n.id, n.expanded, n.expandT, n.addedSec});
    }
    if (!LoadNotes()) return false;
    for (Note& n : g_notes) {
        for (const UiKeep& k : kept) {
            if (k.id == n.id) {
                n.expanded = k.expanded;
                n.expandT = k.expandT;
                n.addedSec = k.addedSec;
                break;
            }
        }
    }
    OnNotesReloadedUi();
    return true;
}

template <typename Fn>
bool MutateNotesAndSave(Fn&& fn) {
    // If the file changed on disk but cannot be read right now (locked by
    // another program, too large, ...), do not save: SaveNotes would replace
    // the file with only what is in memory. The next tick retries the read.
    if (NotesFileChangedOnDisk() && !ReloadNotesPreservingUiState()) return false;
    auto previous = g_notes;
    fn();
    SortNotesPinnedFirst();
    if (g_notes.size() > kMaxNotes || !SaveNotes()) {
        g_notes = std::move(previous);
        return false;
    }
    g_dirty = true;
    Render();
    return true;
}

int64_t AddNote(const std::wstring& raw) {
    std::wstring t = TrimNote(raw);
    if (t.empty()) return 0;
    int64_t createdId = 0;
    bool saved = MutateNotesAndSave([&]() {
        Note n;
        n.ts = UnixNow();
        n.id = MakeUniqueNoteId(n.ts, g_notes);
        n.text = t;
        n.addedSec = NowSec();
        createdId = n.id;
        g_notes.insert(g_notes.begin(), std::move(n));
    });
    return saved ? createdId : 0;
}

bool EditNoteById(int64_t id, const std::wstring& raw) {
    std::wstring t = TrimNote(raw);
    if (t.empty()) return false;
    bool found = false;
    bool saved = MutateNotesAndSave([&]() {
        int idx = FindNoteById(id);
        if (idx >= 0) {
            g_notes[(size_t)idx].text = t;
            g_notes[(size_t)idx].editedTs = UnixNow();
            found = true;
        }
    });
    return saved && found;
}

void TogglePinNoteById(int64_t id) {
    MutateNotesAndSave([&]() {
        int idx = FindNoteById(id);
        if (idx < 0) return;
        Note n = std::move(g_notes[(size_t)idx]);
        g_notes.erase(g_notes.begin() + idx);
        n.pinned = !n.pinned;
        if (n.pinned) {
            g_notes.insert(g_notes.begin(), std::move(n));
        } else {
            // Place right after pinned notes
            size_t pos = 0;
            while (pos < g_notes.size() && g_notes[pos].pinned) pos++;
            g_notes.insert(g_notes.begin() + (ptrdiff_t)pos, std::move(n));
        }
    });
}

bool DeleteNoteById(int64_t id, Note& outDeleted, size_t& outIdx) {
    bool found = false;
    bool saved = MutateNotesAndSave([&]() {
        int idx = FindNoteById(id);
        if (idx < 0) return;
        outIdx = (size_t)idx;
        outDeleted = std::move(g_notes[(size_t)idx]);
        g_notes.erase(g_notes.begin() + idx);
        found = true;
    });
    return saved && found;
}

bool RestoreNote(const Note& note, size_t origIdx) {
    return MutateNotesAndSave([&]() {
        if (FindNoteById(note.id) >= 0) return;
        size_t pos = (std::min)(origIdx, g_notes.size());
        Note copy = note;
        copy.addedSec = NowSec();
        g_notes.insert(g_notes.begin() + (ptrdiff_t)pos, std::move(copy));
    });
}

void CopyTextToClipboard(HWND owner, const std::wstring& text) {
    std::wstring crlf = ToCrLf(text);
    size_t bytes = (crlf.size() + 1) * sizeof(wchar_t);
    HGLOBAL hg = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (!hg) return;
    void* mem = GlobalLock(hg);
    if (!mem) { GlobalFree(hg); return; }
    memcpy(mem, crlf.c_str(), bytes);
    GlobalUnlock(hg);
    if (OpenClipboard(owner)) {
        EmptyClipboard();
        if (!SetClipboardData(CF_UNICODETEXT, hg)) GlobalFree(hg);
        CloseClipboard();
    } else {
        GlobalFree(hg);
    }
}

void EnsureNotesFileExists() {
    if (auto current = ReadNotesFileSig(NotesFilePath()); current && !current->exists) {
        if (ReloadNotesPreservingUiState()) SaveNotes();
    }
}

void OpenNotesFile() {
    EnsureNotesFileExists();
    std::wstring path = NotesFilePath();
    if (path.empty()) return;
    ShellExecuteW(nullptr, L"open", path.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
}

void ShowNotesInFolder() {
    EnsureNotesFileExists();
    std::wstring path = NotesFilePath();
    if (path.empty()) return;
    std::wstring arg = L"/select,\"" + path + L"\"";
    ShellExecuteW(nullptr, L"open", L"explorer.exe", arg.c_str(), nullptr, SW_SHOWNORMAL);
}

std::wstring FlattenLine(const std::wstring& s) {
    std::wstring out;
    out.reserve(s.size());
    bool prevSp = false;
    for (wchar_t ch : s) {
        if (ch == L'\n' || ch == L'\r' || ch == L'\t') {
            if (!prevSp && !out.empty()) out += L' ';
            prevSp = true;
        } else {
            out += ch;
            prevSp = false;
        }
    }
    return out;
}

// Crisp anti-aliased rounded note/pencil icon in warm yellow (#FFD60A)
void DrawNoteGlyph(Graphics& g, float x, float y, float sz, Color col) {
    float rx = x + sz * 0.08f, ry = y + sz * 0.16f;
    float rw = sz * 0.72f, rh = sz * 0.76f;
    GraphicsPath pad;
    RRect(pad, rx, ry, rw, rh, sz * 0.20f);
    SolidBrush tint(Ca((int)std::lround(col.GetA() * 0.16f), col.GetR(), col.GetG(), col.GetB()));
    g.FillPath(&tint, &pad);
    Pen pen(col, (std::max)(1.15f, sz * 0.10f));
    pen.SetLineJoin(LineJoinRound);
    g.DrawPath(&pen, &pad);

    // Subtle ruled lines inside the note
    Pen linePen(Ca((int)std::lround(col.GetA() * 0.65f), col.GetR(), col.GetG(), col.GetB()),
                (std::max)(1.0f, sz * 0.08f));
    linePen.SetStartCap(LineCapRound);
    linePen.SetEndCap(LineCapRound);
    g.DrawLine(&linePen, rx + rw * 0.24f, ry + rh * 0.42f, rx + rw * 0.56f, ry + rh * 0.42f);
    g.DrawLine(&linePen, rx + rw * 0.24f, ry + rh * 0.68f, rx + rw * 0.68f, ry + rh * 0.68f);

    // Angled pencil stroke at top-right
    Pen pencil(col, (std::max)(1.4f, sz * 0.13f));
    pencil.SetStartCap(LineCapRound);
    pencil.SetEndCap(LineCapRound);
    g.DrawLine(&pencil, x + sz * 0.52f, y + sz * 0.50f, x + sz * 0.90f, y + sz * 0.12f);
}

// Small anti-aliased pin glyph for pinned notes
void DrawPinGlyph(Graphics& g, float cx, float cy, float sz, Color col) {
    GraphicsState st = g.Save();
    g.TranslateTransform(cx, cy);
    g.RotateTransform(35.0f);
    SolidBrush br(col);
    GraphicsPath head;
    RRect(head, -sz * 0.28f, -sz * 0.42f, sz * 0.56f, sz * 0.18f, sz * 0.08f);
    g.FillPath(&br, &head);
    GraphicsPath body;
    RRect(body, -sz * 0.22f, -sz * 0.26f, sz * 0.44f, sz * 0.30f, sz * 0.08f);
    g.FillPath(&br, &body);
    Pen needle(col, (std::max)(1.1f, sz * 0.12f));
    needle.SetEndCap(LineCapRound);
    g.DrawLine(&needle, 0.0f, sz * 0.04f, 0.0f, sz * 0.44f);
    g.Restore(st);
}

struct NotesBarItem {
    RectF rect;
    int64_t noteId = 0;  // 0 for the dashed "New note" button
    bool isNewBtn = false;
    bool twoLines = false;
};

struct NotesBarLayout {
    RectF panel;
    RectF header;
    bool compact = false;
    std::vector<NotesBarItem> items;
};

NotesBarLayout CalcNotesBarLayout(const RectF& c) {
    NotesBarLayout lo;
    float inset = 2 * S;
    lo.panel = RectF(c.X + inset, c.Y + inset, c.Width - inset * 2, c.Height - inset * 2);
    lo.compact = c.Width < 160 * S;
    float inPad = (lo.compact ? 8.0f : 12.0f) * S;
    float inX = lo.panel.X + inPad;
    float inW = lo.panel.Width - inPad * 2;
    lo.header = RectF(inX, lo.panel.Y + 8 * S, inW, 18 * S);

    float bodyY = lo.panel.Y + 30 * S;
    float bodyH = (std::max)(20.0f * S, lo.panel.Y + lo.panel.Height - 8 * S - bodyY);

    if (g_notes.empty()) {
        float bh = (std::min)(40.0f * S, bodyH);
        RectF br(inX, bodyY + (bodyH - bh) * 0.5f, inW, bh);
        lo.items.push_back({br, 0, true, false});
    } else if (lo.compact) {
        float nh = (std::min)(46.0f * S, bodyH - 28.0f * S);
        if (nh >= 22.0f * S) {
            lo.items.push_back({RectF(inX - 2 * S, bodyY, inW + 4 * S, nh), g_notes[0].id, false, true});
            float btnY = bodyY + nh + 4 * S;
            float btnH = (std::max)(20.0f * S, bodyY + bodyH - btnY);
            lo.items.push_back({RectF(inX, btnY, inW, btnH), 0, true, false});
        } else {
            lo.items.push_back({RectF(inX - 2 * S, bodyY, inW + 4 * S, bodyH), g_notes[0].id, false, true});
        }
    } else if (g_notes.size() == 1) {
        float nh = 40.0f * S;
        lo.items.push_back({RectF(inX - 4 * S, bodyY, inW + 8 * S, nh), g_notes[0].id, false, true});
        float btnY = bodyY + nh + 6 * S;
        float btnH = (std::max)(22.0f * S, bodyY + bodyH - btnY);
        lo.items.push_back({RectF(inX, btnY, inW, btnH), 0, true, false});
    } else if (g_notes.size() == 2) {
        float rowH = 22.0f * S;
        lo.items.push_back({RectF(inX - 4 * S, bodyY, inW + 8 * S, rowH), g_notes[0].id, false, false});
        lo.items.push_back({RectF(inX - 4 * S, bodyY + rowH + 2 * S, inW + 8 * S, rowH), g_notes[1].id, false, false});
        float btnY = bodyY + rowH * 2 + 6 * S;
        float btnH = (std::max)(22.0f * S, bodyY + bodyH - btnY);
        lo.items.push_back({RectF(inX, btnY, inW, btnH), 0, true, false});
    } else {
        float rowH = 23.0f * S;
        float gap = 2.0f * S;
        for (int i = 0; i < 3 && i < (int)g_notes.size(); i++) {
            float ry = bodyY + i * (rowH + gap);
            lo.items.push_back({RectF(inX - 4 * S, ry, inW + 8 * S, rowH), g_notes[(size_t)i].id, false, false});
        }
    }
    return lo;
}

void DrawCountPill(Graphics& g, float rightX, float centerY, int count, float alphaMul = 1.0f) {
    wchar_t cnt[16];
    wsprintfW(cnt, L"%d", count);
    StringFormat mf(StringFormat::GenericTypographic());
    RectF bb;
    g.MeasureString(cnt, -1, fTiny.get(), PointF(0, 0), &mf, &bb);
    float pillH = 16.0f * S;
    float pillW = (std::max)(20.0f * S, bb.Width + 10.0f * S);
    RectF pr(rightX - pillW, centerY - pillH * 0.5f, pillW, pillH);
    GraphicsPath pp;
    RRect(pp, pr.X, pr.Y, pr.Width, pr.Height, pillH * 0.5f);
    SolidBrush pb(Ca((int)std::lround(30.0f * alphaMul), 255, 255, 255));
    g.FillPath(&pb, &pp);
    Txt(g, cnt, fTiny.get(), Ca((int)std::lround(205.0f * alphaMul), 255, 255, 255),
        pr, StringAlignmentCenter, StringAlignmentCenter);
}

void DrawNotes(Graphics& g, int cellIdx, const RectF& c, bool interactive) {
    NotesBarLayout lo = CalcNotesBarLayout(c);
    const RectF& p = lo.panel;
    float rad = 16.0f * S;

    // Smoked glass: translucent dark gradient (~28% top to ~34% bottom), no hard box border
    GraphicsPath pp;
    RRect(pp, p.X, p.Y, p.Width, p.Height, rad);
    {
        LinearGradientBrush bg(PointF(p.X, p.Y), PointF(p.X, p.Y + p.Height),
                               g_set.light ? Color(98, 255, 255, 255) : Ca(72, 8, 8, 10),
                               g_set.light ? Color(144, 255, 255, 255) : Ca(88, 8, 8, 10));
        g.FillPath(&bg, &pp);
    }

    // 1 px curved top inner highlight (white ~14%), fading smoothly down the corners
    {
        GraphicsPath rim;
        rim.SetFillMode(FillModeAlternate);
        RRect(rim, p.X, p.Y, p.Width, p.Height, rad);
        RRect(rim, p.X, p.Y + 1.0f * S, p.Width, p.Height - 1.0f * S,
              (std::max)(1.0f, rad - 0.5f * S));
        LinearGradientBrush hi(PointF(p.X, p.Y), PointF(p.X, p.Y + rad),
                               Ca(36, 255, 255, 255), Ca(0, 255, 255, 255));
        g.FillPath(&hi, &rim);
    }

    // Header: yellow rounded note/pencil glyph + Notes title semibold + count pill
    float hdrCy = lo.header.Y + lo.header.Height * 0.5f;
    float glyphSz = 13.0f * S;
    DrawNoteGlyph(g, lo.header.X, hdrCy - glyphSz * 0.5f, glyphSz,
                  Ca(255, NOTE_ACCENT[0], NOTE_ACCENT[1], NOTE_ACCENT[2]));
    float titleX = lo.header.X + glyphSz + 6.0f * S;
    float titleW = (std::max)(16.0f * S, lo.header.Width - (glyphSz + 6.0f * S) - 28.0f * S);
    bool hdrHot = interactive && g_hoverNotesCell == cellIdx && g_hoverNotesItem == -2;
    TxtShadow(g, g_ui->pageNotes, fNotesHead.get(),
              Ca(hdrHot ? 255 : 240, 255, 255, 255),
              RectF(titleX, lo.header.Y, titleW, lo.header.Height),
              StringAlignmentNear, StringAlignmentCenter, true, 90);
    DrawCountPill(g, lo.header.X + lo.header.Width, hdrCy, (int)g_notes.size());

    int64_t now = UnixNow();
    for (size_t i = 0; i < lo.items.size(); i++) {
        const NotesBarItem& it = lo.items[i];
        bool hot = interactive && g_hoverNotesCell == cellIdx && g_hoverNotesItem == (int)i;

        if (it.isNewBtn) {
            GraphicsPath bp;
            float br = (std::min)(10.0f * S, it.rect.Height * 0.45f);
            RRect(bp, it.rect.X, it.rect.Y, it.rect.Width, it.rect.Height, br);
            if (hot) {
                SolidBrush hb(Ca(20, 255, 255, 255));  // white ~8%
                g.FillPath(&hb, &bp);
            }
            Pen dash(hot ? Ca(135, NOTE_ACCENT[0], NOTE_ACCENT[1], NOTE_ACCENT[2])
                         : Ca(64, 255, 255, 255),
                     1.1f * S);
            dash.SetDashStyle(DashStyleDash);
            g.DrawPath(&dash, &bp);

            std::wstring label = lo.compact ? std::wstring(L"+") : (std::wstring(L"+ ") + g_ui->newNote);
            TxtShadow(g, label, lo.compact ? fNotesHead.get() : fSmall.get(),
                      hot ? Ca(255, NOTE_ACCENT[0], NOTE_ACCENT[1], NOTE_ACCENT[2])
                          : Ca(185, 255, 255, 255),
                      it.rect, StringAlignmentCenter, StringAlignmentCenter, true, 80);
            continue;
        }

        int nIdx = FindNoteById(it.noteId);
        if (nIdx < 0) continue;
        const Note& note = g_notes[(size_t)nIdx];

        if (hot) {
            GraphicsPath hp;
            RRect(hp, it.rect.X, it.rect.Y, it.rect.Width, it.rect.Height, 8.0f * S);
            SolidBrush hb(Ca(20, 255, 255, 255));  // white ~8%
            g.FillPath(&hb, &hp);
        }

        float padX = lo.compact ? 3.0f * S : 4.0f * S;
        float tx = it.rect.X + padX;
        float twMax = it.rect.Width - padX * 2;

        if (it.twoLines) {
            float pinOff = 0.0f;
            if (note.pinned) {
                DrawPinGlyph(g, tx + 4.5f * S, it.rect.Y + 8.0f * S, 9.0f * S,
                             Ca(240, NOTE_ACCENT[0], NOTE_ACCENT[1], NOTE_ACCENT[2]));
                pinOff = 12.0f * S;
            }
            std::wstring rel = FormatRelTime(note.ts, now);
            float timeW = lo.compact ? 0.0f : 44.0f * S;
            RectF trc(tx + pinOff, it.rect.Y + 2 * S,
                      (std::max)(20.0f * S, twMax - pinOff - timeW),
                      it.rect.Height - (lo.compact ? 14 * S : 4 * S));
            StringFormat sf(StringFormat::GenericTypographic());
            sf.SetAlignment(StringAlignmentNear);
            sf.SetLineAlignment(StringAlignmentNear);
            sf.SetFormatFlags(StringFormatFlagsLineLimit);
            sf.SetTrimming(StringTrimmingEllipsisCharacter);
            SolidBrush sh(Ca(90, 0, 0, 0));
            RectF ssrc(trc.X, trc.Y + 1.0f * S, trc.Width, trc.Height);
            g.DrawString(note.text.c_str(), -1, fSmall.get(), ssrc, &sf, &sh);
            SolidBrush tb(Ca(240, 255, 255, 255));
            g.DrawString(note.text.c_str(), -1, fSmall.get(), trc, &sf, &tb);

            if (lo.compact) {
                TxtShadow(g, rel, fTiny.get(), Ca(140, 255, 255, 255),
                          RectF(tx, it.rect.Y + it.rect.Height - 13 * S, twMax, 12 * S),
                          StringAlignmentFar, StringAlignmentCenter, true, 75);
            } else {
                TxtShadow(g, rel, fTiny.get(), Ca(140, 255, 255, 255),
                          RectF(tx + twMax - timeW, it.rect.Y + 2 * S, timeW, 16 * S),
                          StringAlignmentFar, StringAlignmentNear, true, 75);
            }
        } else {
            float pinOff = 0.0f;
            if (note.pinned) {
                DrawPinGlyph(g, tx + 4.5f * S, it.rect.Y + it.rect.Height * 0.5f, 8.5f * S,
                             Ca(240, NOTE_ACCENT[0], NOTE_ACCENT[1], NOTE_ACCENT[2]));
                pinOff = 12.0f * S;
            }
            std::wstring rel = FormatRelTime(note.ts, now);
            StringFormat mf(StringFormat::GenericTypographic());
            RectF tbb;
            g.MeasureString(rel.c_str(), -1, fTiny.get(), PointF(0, 0), &mf, &tbb);
            float rw = (std::min)(tbb.Width + 4 * S, 54 * S);
            int textA = (i == 0) ? 242 : (i == 1 ? 205 : 170);
            std::wstring line = FlattenLine(note.text);
            TxtShadow(g, line, fSmall.get(), Ca(textA, 255, 255, 255),
                      RectF(tx + pinOff, it.rect.Y,
                            (std::max)(20.0f * S, twMax - pinOff - rw - 6 * S), it.rect.Height),
                      StringAlignmentNear, StringAlignmentCenter, true, 85);
            TxtShadow(g, rel, fTiny.get(), Ca(135, 255, 255, 255),
                      RectF(tx + twMax - rw, it.rect.Y, rw, it.rect.Height),
                      StringAlignmentFar, StringAlignmentCenter, true, 70);
        }
    }
}

void DrawPage(Graphics& g, int cellIdx, int page, const RectF& c, const SYSTEMTIME& lt,
              bool interactive) {
    switch (page) {
        case P_CLOCK: DrawClock(g, c, lt); break;
        case P_CAL: DrawCalendar(g, c, lt); break;
        case P_MUSIC: DrawMusic(g, cellIdx, c, interactive); break;
        case P_WEATHER: DrawWeather(g, c); break;
        case P_NOTES: DrawNotes(g, cellIdx, c, interactive); break;
    }
}

void BuildCardCache(CardCache& cc, int ci, int page, const SYSTEMTIME& lt, double now) {
    int pad = (std::max)(4, (int)std::ceil(12.0f * S));
    int cw = (std::max)(1, (int)std::ceil(g_cell[ci].Width));
    int ch = (std::max)(1, (int)std::ceil(g_cell[ci].Height));
    int bw = cw + pad * 2;
    int bh = ch + pad * 2;

    if (!cc.lvl[0] || cc.bw != bw || cc.bh != bh) {
        for (int k = 0; k < 4; k++)
            cc.lvl[k].reset(new Bitmap(bw, bh, PixelFormat32bppPARGB));
    }
    {
        Graphics bg(cc.lvl[0].get());
        bg.SetCompositingMode(CompositingModeSourceCopy);
        bg.Clear(Color(0, 0, 0, 0));
        bg.SetCompositingMode(CompositingModeSourceOver);
        bg.SetSmoothingMode(SmoothingModeAntiAlias);
        bg.SetTextRenderingHint(TextRenderingHintAntiAlias);
        bg.SetPixelOffsetMode(PixelOffsetModeHalf);
        DrawPage(bg, ci, page, RectF((float)pad, (float)pad, g_cell[ci].Width, g_cell[ci].Height),
                 lt, false);
    }

    // Generate 3 vertical motion blur levels from the cached crisp bitmap
    int radii[3] = {
        (std::max)(1, (int)std::lround(2.5f * S)),
        (std::max)(2, (int)std::lround(6.0f * S)),
        (std::max)(3, (int)std::lround(11.0f * S)),
    };
    Rect rc(0, 0, bw, bh);
    BitmapData srcBd;
    if (cc.lvl[0]->LockBits(&rc, ImageLockModeRead, PixelFormat32bppPARGB, &srcBd) == Ok) {
        for (int k = 1; k <= 3; k++) {
            BitmapData dstBd;
            if (cc.lvl[k]->LockBits(&rc, ImageLockModeWrite, PixelFormat32bppPARGB, &dstBd) == Ok) {
                for (int y = 0; y < bh; y++) {
                    memcpy((BYTE*)dstBd.Scan0 + (size_t)y * (size_t)dstBd.Stride,
                           (const BYTE*)srcBd.Scan0 + (size_t)y * (size_t)srcBd.Stride,
                           (size_t)bw * 4);
                }
                VerticalBoxBlur((BYTE*)dstBd.Scan0, bw, bh, dstBd.Stride, radii[k - 1]);
                cc.lvl[k]->UnlockBits(&dstBd);
            }
        }
        cc.lvl[0]->UnlockBits(&srcBd);
    }

    cc.page = page;
    cc.pad = pad;
    cc.bw = bw;
    cc.bh = bh;
    cc.lastRefresh = now;
}

// Composites a pre-cached card with scale, vertical offset, alpha, directional vertical motion blur,
// and a soft physical card shadow/edge behind it while in motion.
void DrawCachedCard(Graphics& dst, const CardCache& cc, const RectF& c, float dy, float scale,
                    float alpha, float blurAmt, float backingVis) {
    if (!cc.lvl[0] || alpha <= 0.004f) return;

    float dw = c.Width * scale;
    float dh = c.Height * scale;
    float dx = c.X + (c.Width - dw) * 0.5f;
    float dy0 = c.Y + (c.Height - dh) * 0.5f + dy;

    float cardVis = alpha * backingVis;
    if (cardVis > 0.01f) {
        float rad = 16.0f * S * scale;
        // Soft shadow behind the sliding card (~20% black total)
        for (int k = 0; k < 3; k++) {
            float ex = (k + 1) * 1.6f * S;
            GraphicsPath sp;
            RRect(sp, dx - ex * 0.5f, dy0 + (k + 1) * 1.8f * S, dw + ex, dh, rad + ex * 0.3f);
            SolidBrush sb(Ca((int)std::lround(20.0f * cardVis), 0, 0, 0));
            dst.FillPath(&sb, &sp);
        }
        // Very soft physical card backing so incoming card reads as sliding over the outgoing card
        GraphicsPath cp;
        RRect(cp, dx, dy0, dw, dh, rad);
        SolidBrush cb(Ca((int)std::lround(24.0f * cardVis), 10, 10, 14));
        dst.FillPath(&cb, &cp);

        // Subtle 6-10% white top edge highlight
        GraphicsPath rim;
        rim.SetFillMode(FillModeAlternate);
        RRect(rim, dx, dy0, dw, dh, rad);
        RRect(rim, dx, dy0 + 1.0f * S, dw, dh - 1.0f * S, (std::max)(1.0f, rad - 0.5f * S));
        LinearGradientBrush hi(PointF(dx, dy0), PointF(dx, dy0 + rad),
                               Ca((int)std::lround(22.0f * cardVis), 255, 255, 255),
                               Ca(0, 255, 255, 255));
        dst.FillPath(&hi, &rim);
    }

    float sx = dw / c.Width;
    float sy = dh / c.Height;
    RectF imgDst(dx - cc.pad * sx, dy0 - cc.pad * sy, cc.bw * sx, cc.bh * sy);

    dst.SetInterpolationMode(InterpolationModeBilinear);
    auto blitLvl = [&](int idx, float a) {
        if (a <= 0.004f || !cc.lvl[idx]) return;
        ColorMatrix cm = {};
        cm.m[0][0] = cm.m[1][1] = cm.m[2][2] = cm.m[4][4] = 1.0f;
        cm.m[3][3] = std::clamp(a, 0.0f, 1.0f);
        ImageAttributes ia;
        ia.SetColorMatrix(&cm, ColorMatrixFlagsDefault, ColorAdjustTypeBitmap);
        dst.DrawImage(cc.lvl[idx].get(), imgDst, 0.0f, 0.0f, (REAL)cc.bw, (REAL)cc.bh,
                      UnitPixel, &ia);
    };

    float bf = std::clamp(blurAmt, 0.0f, 1.0f) * 3.0f;
    int lo = std::clamp((int)std::floor(bf), 0, 3);
    int hi = (std::min)(3, lo + 1);
    float frac = bf - (float)lo;
    if (lo == hi || frac < 0.01f) {
        blitLvl(lo, alpha);
    } else if (frac > 0.99f) {
        blitLvl(hi, alpha);
    } else {
        float aHi = alpha * frac;
        float denom = 1.0f - aHi;
        float aLo = denom > 0.004f ? (alpha * (1.0f - frac) / denom) : 0.0f;
        if (aLo > 0.004f) blitLvl(lo, aLo);
        blitLvl(hi, aHi);
    }
}

void Render() {
    if (!g_frame || !g_glass || !g_hwnd) return;
    SYSTEMTIME lt;
    GetLocalTime(&lt);
    double now = NowSec();
    {
        Graphics g(g_frame.get());
        g.SetCompositingMode(CompositingModeSourceCopy);
        Bitmap* plate = g_drag.moving && g_dragPlate ? g_dragPlate.get() : g_glass.get();
        g.DrawImage(plate, Rect(0, 0, W, H), 0, 0, W, H, UnitPixel);
        g.SetCompositingMode(CompositingModeSourceOver);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.SetTextRenderingHint(TextRenderingHintAntiAlias);
        g.SetPixelOffsetMode(PixelOffsetModeHalf);

        DrawPageDotsAndDividers(g);
        for (int i = 0; i < C_COUNT; i++) {
            const RectF& c = g_cell[i];
            GraphicsState st = g.Save();
            GraphicsPath clip;
            RRect(clip, c.X, c.Y, c.Width, c.Height, 16 * S);
            g.SetClip(&clip, CombineModeIntersect);

            CellStack& cs = g_stack[i];
            if (cs.anim) {
                // Live content (clock hands, music progress) refreshes at most every 100 ms.
                auto maybeRefresh = [&](CardCache& cc, int page) {
                    bool live = (page == P_CLOCK || page == P_MUSIC);
                    if (!cc.lvl[0] || cc.page != page || (live && now - cc.lastRefresh >= 0.100)) {
                        BuildCardCache(cc, i, page, lt, now);
                    }
                };
                maybeRefresh(cs.outCache, cs.fromPage);
                maybeRefresh(cs.inCache, cs.page);

                float e = 0.0f, vel = 0.0f;
                SpringEval(cs.animT, e, vel);
                float d = (float)cs.dir;  // +1 = next (moves up), -1 = prev (moves down)
                float motionVis = std::sin(std::clamp(cs.animT, 0.0f, 1.0f) * 3.14159265f);

                // Outgoing card: moves up (-d), scales down to ~0.90, fades to 0
                float outDy = (cs.outStartDyFrac + (-d * 0.45f - cs.outStartDyFrac) * e) * c.Height;
                float outScale = cs.outStartScale + (0.90f - cs.outStartScale) * e;
                float outAlpha = cs.outStartAlpha * std::clamp(1.0f - e * 1.18f, 0.0f, 1.0f);
                DrawCachedCard(g, cs.outCache, c, outDy, outScale, outAlpha, vel * 0.78f,
                               motionVis * 0.65f);

                // Incoming card: rises from below (+d * 60%), scales 0.94 -> 1.0, fades 0 -> 1
                float inDy = d * 0.60f * (1.0f - e) * c.Height;
                float inScale = 0.94f + 0.06f * e;
                float inAlpha = std::clamp(e * 1.45f, 0.0f, 1.0f);
                DrawCachedCard(g, cs.inCache, c, inDy, inScale, inAlpha, vel, motionVis);
            } else {
                DrawPage(g, i, cs.page, c, lt, !g_editMode);
            }
            g.Restore(st);
        }

        DrawEditModeOverlay(g);
    }
    HDC sdc = GetDC(nullptr);
    POINT pt = g_drag.moving ? g_drag.preview : POINT{g_winX, g_winY};
    POINT src = {0, 0};
    SIZE sz = {W, H};
    BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_hwnd, sdc, &pt, &sz, g_memDC, &src, 0, &bf, ULW_ALPHA);
    ReleaseDC(nullptr, sdc);
}

// ---------------------------------------------------------------- notes island popup
enum IslandState { ISL_CLOSED, ISL_OPENING, ISL_OPEN, ISL_CLOSING };
constexpr double kIslOpenSec = 0.380;
constexpr double kIslCloseSec = 0.240;

HWND g_islHwnd = nullptr;
HWND g_islEditHost = nullptr;
HWND g_islEdit = nullptr;
bool g_editSubclassed = false;  // the island's EDIT is subclassed with SetWindowSubclass
HFONT g_islEditFont = nullptr;
HBRUSH g_islEditBrush = nullptr;
HBITMAP g_islCaretBmp = nullptr;
COLORREF g_islEditBgCol = RGB(36, 36, 40);

HDC g_islMemDC = nullptr;
HBITMAP g_islDib = nullptr, g_islOldBmp = nullptr;
void* g_islBits = nullptr;
std::unique_ptr<Bitmap> g_islFrame;
std::unique_ptr<Bitmap> g_islBlur;  // cached wallpaper blur covering full open/close motion
int g_islBlurScrX = 0, g_islBlurScrY = 0;

int g_islState = ISL_CLOSED;
int g_islCell = -1;
int g_islTimer1Ms = 0;
bool g_islReadyForDeactivate = false;
bool g_islMenuOpen = false;
bool g_islTracking = false;
bool g_islEditWasEmpty = true;
int64_t g_islEditNoteId = 0;  // 0 = creating new note, >0 = editing existing note in place
enum class IslandSaveError { None, Write, Full };
IslandSaveError g_islSaveError = IslandSaveError::None;

// Same order as kLangs.
const wchar_t* const kNoteSaveFailed[] = {
    L"Couldn’t save", L"Kaydedilemedi", L"Speichern fehlgeschlagen",
    L"Échec de l’enregistrement", L"No se pudo guardar", L"Salvataggio non riuscito",
    L"Não foi possível salvar", L"Opslaan mislukt", L"Nie udało się zapisać",
    L"Не удалось сохранить", L"保存できませんでした", L"저장하지 못했습니다",
    L"无法保存", L"無法儲存", L"Не вдалося зберегти", L"Uložení se nezdařilo",
    L"Kunde inte spara", L"Kunne ikke gemme", L"Kunne ikke lagre",
    L"Tallennus epäonnistui", L"Η αποθήκευση απέτυχε", L"Nem sikerült menteni",
    L"Salvarea a eșuat", L"Tidak dapat menyimpan", L"Không thể lưu",
    L"บันทึกไม่ได้", L"सहेजा नहीं जा सका", L"Запазването не бе успешно",
};
static_assert(ARRAYSIZE(kNoteSaveFailed) == ARRAYSIZE(kLangs));

struct IslandDraft {
    std::wstring text;
    int64_t noteId;
    IslandSaveError error;
};
std::optional<IslandDraft> g_islRetainedDraft;

RECT g_islWinRect = {};   // fixed screen rect of layered surface (union of start/end + shadow margin)
RECT g_islStart = {};     // screen rect of source Notes cell
RECT g_islEnd = {};       // screen rect of open island card
RectF g_islCurCard;       // current animated card rect in window-local coords
float g_islCurR = 16.0f;
RectF g_islCloseFrom;     // local card rect at the start of closing
float g_islCloseFromR = 24.0f;
double g_islAnimStart = 0.0;
double g_islLastTick = 0.0;

// Layout rects in window-local coords (relative to g_islWinRect.left/top)
RectF g_islCardRect;      // final open card rect in local coords
RectF g_islCloseRect;
RectF g_islMoreRect;
RectF g_islEditBannerRect;
RectF g_islEditBoxRect;
RectF g_islSendRect;
RectF g_islListRect;
RectF g_islUndoPillRect;
RectF g_islUndoBtnRect;

struct IslRowGeom {
    float top = 0.0f;
    float collapsedH = 0.0f;
    float expandedH = 0.0f;
    float curH = 0.0f;
};
std::vector<IslRowGeom> g_islRows;
float g_islTotalH = 0.0f;
float g_islScroll = 0.0f;
float g_islScrollTarget = 0.0f;
double g_islScrollVisUntil = 0.0;
float g_islScrollBarAlpha = 0.0f;

bool g_islCanSend = false;
bool g_islHoverClose = false;
bool g_islHoverMore = false;
bool g_islHoverSend = false;
bool g_islPressSend = false;
bool g_islHoverUndo = false;
int g_islHoverRow = -1;

struct UndoNote {
    bool active = false;
    Note note;
    size_t origIndex = 0;
    double expireAt = 0.0;  // An attempted restore stays available until it succeeds.
};
UndoNote g_islUndo;

bool IsIslandFamily(HWND h) {
    if (!h) return false;
    return h == g_islHwnd || h == g_islEditHost || h == g_islEdit ||
           (g_islEditHost && IsChild(g_islEditHost, h));
}

bool IsIslandEditing() {
    return g_islHwnd != nullptr && g_islState != ISL_CLOSED &&
           (g_islEditNoteId != 0 || !g_islEditWasEmpty);
}

bool IsIslandFastAnim() {
    if (!g_islHwnd) return false;
    if (g_islState == ISL_OPENING || g_islState == ISL_CLOSING) return true;
    if (std::fabs(g_islScrollTarget - g_islScroll) > 0.25f) return true;
    double now = NowSec();
    if (g_islScrollBarAlpha > 0.01f && now >= g_islScrollVisUntil) return true;
    if (now < g_islScrollVisUntil && g_islScrollBarAlpha < 0.99f) return true;
    for (const Note& n : g_notes) {
        if (n.addedSec > 0.0 && now - n.addedSec < 0.26) return true;
        float target = n.expanded ? 1.0f : 0.0f;
        if (std::fabs(n.expandT - target) > 0.005f) return true;
    }
    return false;
}

bool IsIslandAnyTimerNeeded() {
    if (!g_islHwnd) return false;
    if (IsIslandFastAnim()) return true;
    if (g_islScrollBarAlpha > 0.01f) return true;
    if (g_islUndo.active && g_islUndo.expireAt > 0.0) return true;
    return false;
}

void SyncAnimTimers() {
    bool stackAnim = AnyStackAnim();
    bool islFast = IsIslandFastAnim();
    SetHiResPeriod(stackAnim || islFast || g_editMode);

    constexpr int editFrameMs = 1000 / 60;
    int wantBarMs = stackAnim ? 10 : (g_editMode ? editFrameMs : 0);
    if (g_hwnd && wantBarMs != g_barTimer2Ms) {
        if (wantBarMs == 0) KillTimer(g_hwnd, 2);
        else SetTimer(g_hwnd, 2, (UINT)wantBarMs, nullptr);
        g_barTimer2Ms = wantBarMs;
    }

    int wantIslMs = islFast ? 10 : (IsIslandAnyTimerNeeded() ? 100 : 0);
    if (g_islHwnd && wantIslMs != g_islTimer1Ms) {
        if (wantIslMs == 0) KillTimer(g_islHwnd, 1);
        else SetTimer(g_islHwnd, 1, (UINT)wantIslMs, nullptr);
        g_islTimer1Ms = wantIslMs;
    } else if (!g_islHwnd) {
        g_islTimer1Ms = 0;
    }
}

std::wstring GetEditText() {
    if (!g_islEdit) return L"";
    int len = GetWindowTextLengthW(g_islEdit);
    if (len <= 0) return L"";
    std::wstring s((size_t)len + 1, L'\0');
    int got = GetWindowTextW(g_islEdit, s.data(), len + 1);
    s.resize((size_t)(std::max)(0, got));
    return s;
}

void ApplyYellowCaret(HWND editHwnd) {
    if (g_islCaretBmp) {
        DeleteObject(g_islCaretBmp);
        g_islCaretBmp = nullptr;
    }
    int cw = (std::max)(2, (int)std::lround(2.0f * S));
    int ch = (std::max)(12, (int)std::lround(17.0f * S));
    HDC sdc = GetDC(editHwnd);
    if (!sdc) return;
    HDC mdc = CreateCompatibleDC(sdc);
    HBITMAP bmp = CreateCompatibleBitmap(sdc, cw, ch);
    if (mdc && bmp) {
        HBITMAP old = (HBITMAP)SelectObject(mdc, bmp);
        // Win32 CreateCaret XORs the bitmap onto the background; XOR with bg to render exact #FFD60A
        COLORREF xorCol = RGB(NOTE_ACCENT[0] ^ GetRValue(g_islEditBgCol),
                              NOTE_ACCENT[1] ^ GetGValue(g_islEditBgCol),
                              NOTE_ACCENT[2] ^ GetBValue(g_islEditBgCol));
        HBRUSH br = CreateSolidBrush(xorCol);
        RECT rc = {0, 0, cw, ch};
        FillRect(mdc, &rc, br);
        DeleteObject(br);
        SelectObject(mdc, old);
        g_islCaretBmp = bmp;
        CreateCaret(editHwnd, g_islCaretBmp, cw, ch);
        ShowCaret(editHwnd);
    } else {
        if (bmp) DeleteObject(bmp);
    }
    if (mdc) DeleteDC(mdc);
    ReleaseDC(editHwnd, sdc);
}

void UpdateIslandSubLayout() {
    float pad = 16.0f * S;
    float cx = g_islCardRect.X, cy = g_islCardRect.Y;
    float cw = g_islCardRect.Width, ch = g_islCardRect.Height;
    float hdrCy = cy + pad + 14.0f * S;
    float btnSz = 28.0f * S;

    g_islCloseRect = RectF(cx + cw - pad - btnSz, hdrCy - btnSz * 0.5f, btnSz, btnSz);
    g_islMoreRect = RectF(g_islCloseRect.X - 6.0f * S - btnSz, hdrCy - btnSz * 0.5f, btnSz, btnSz);

    bool editing = g_islEditNoteId != 0;
    float fieldY = cy + pad + 28.0f * S + 12.0f * S;
    if (editing) {
        g_islEditBannerRect = RectF(cx + pad, fieldY - 4.0f * S, cw - pad * 2, 18.0f * S);
        fieldY += 16.0f * S;
    } else {
        g_islEditBannerRect = RectF();
    }
    float fieldH = editing ? 60.0f * S : 64.0f * S;
    g_islEditBoxRect = RectF(cx + pad, fieldY, cw - pad * 2, fieldH);

    float sendSz = 26.0f * S;
    g_islSendRect = RectF(g_islEditBoxRect.X + g_islEditBoxRect.Width - 8.0f * S - sendSz,
                          g_islEditBoxRect.Y + 7.0f * S, sendSz, sendSz);

    float listY = g_islEditBoxRect.Y + g_islEditBoxRect.Height + 12.0f * S;
    if (g_islSaveError != IslandSaveError::None) listY += 16.0f * S;
    g_islListRect = RectF(cx + pad, listY, cw - pad * 2,
                          (std::max)(40.0f * S, cy + ch - pad - listY));

    float pillH = 32.0f * S;
    float pillW = (std::min)(cw - pad * 2, 232.0f * S);
    g_islUndoPillRect = RectF(cx + (cw - pillW) * 0.5f, cy + ch - pad - pillH, pillW, pillH);
    float undoW = 68.0f * S;
    g_islUndoBtnRect = RectF(g_islUndoPillRect.X + g_islUndoPillRect.Width - undoW - 6.0f * S,
                             g_islUndoPillRect.Y + 4.0f * S, undoW, pillH - 8.0f * S);
}

void PositionIslandEditHost() {
    if (!g_islEditHost) return;
    int ex = g_islWinRect.left + (int)std::lround(g_islEditBoxRect.X + 10.0f * S);
    int ey = g_islWinRect.top + (int)std::lround(g_islEditBoxRect.Y + 8.0f * S);
    int ew = (std::max)(20, (int)std::lround(g_islSendRect.X - 6.0f * S - (g_islEditBoxRect.X + 10.0f * S)));
    int eh = (std::max)(16, (int)std::lround(g_islEditBoxRect.Height - 16.0f * S));
    SetWindowPos(g_islEditHost, HWND_TOPMOST, ex, ey, ew, eh, SWP_NOACTIVATE);
    if (g_islEdit) MoveWindow(g_islEdit, 0, 0, ew, eh, TRUE);
}

void RecomputeRowTops() {
    float y = 0.0f;
    for (size_t i = 0; i < g_islRows.size() && i < g_notes.size(); i++) {
        float t = std::clamp(g_notes[i].expandT, 0.0f, 1.0f);
        float u = 1.0f - t;
        float e = 1.0f - u * u * u;
        g_islRows[i].top = y;
        g_islRows[i].curH = g_islRows[i].collapsedH +
                            (g_islRows[i].expandedH - g_islRows[i].collapsedH) * e;
        y += g_islRows[i].curH + 8.0f * S;
    }
    g_islTotalH = y > 0.0f ? y - 8.0f * S : 0.0f;
    float maxScr = (std::max)(0.0f, g_islTotalH - g_islListRect.Height);
    g_islScrollTarget = std::clamp(g_islScrollTarget, 0.0f, maxScr);
    g_islScroll = std::clamp(g_islScroll, 0.0f, maxScr);
}

void BuildIslandRows() {
    g_islRows.clear();
    g_islTotalH = 0.0f;
    if (g_islListRect.Width <= 10 || !fSmall) return;

    Bitmap tmp(1, 1, PixelFormat32bppPARGB);
    Graphics g(&tmp);
    g.SetTextRenderingHint(TextRenderingHintAntiAlias);

    float rowW = g_islListRect.Width - 8.0f * S;
    float textW = (std::max)(40.0f * S, rowW - 24.0f * S);
    StringFormat sf(StringFormat::GenericTypographic());
    sf.SetAlignment(StringAlignmentNear);
    sf.SetLineAlignment(StringAlignmentNear);

    RectF line1, line2;
    g.MeasureString(L"Ag", -1, fSmall.get(), RectF(0, 0, textW, 100 * S), &sf, &line1);
    g.MeasureString(L"Ag\nAg", -1, fSmall.get(), RectF(0, 0, textW, 100 * S), &sf, &line2);
    float maxTwoLinesH = (std::max)(line2.Height + 1.0f * S, 32.0f * S);
    float minOneLineH = (std::max)(line1.Height, 16.0f * S);

    for (size_t i = 0; i < g_notes.size(); i++) {
        RectF fullBb;
        g.MeasureString(g_notes[i].text.c_str(), -1, fSmall.get(),
                        RectF(0, 0, textW, 4000.0f * S), &sf, &fullBb);
        float fullTextH = (std::max)(minOneLineH, fullBb.Height + 2.0f * S);
        float colTextH = (std::min)(fullTextH, maxTwoLinesH);
        // Padding: 10*S top, text, 6*S gap, 14*S metadata row, 8*S bottom = 38*S chrome
        IslRowGeom rg;
        rg.collapsedH = colTextH + 34.0f * S;
        rg.expandedH = fullTextH + 34.0f * S;
        g_islRows.push_back(rg);
    }
    RecomputeRowTops();
}

void OnNotesReloadedUi() {
    if (g_islHwnd && g_islState != ISL_CLOSED) {
        if (g_islEditNoteId != 0 && FindNoteById(g_islEditNoteId) < 0) {
            g_islEditNoteId = 0;
            UpdateIslandSubLayout();
            PositionIslandEditHost();
        }
        BuildIslandRows();
        RenderIsland();
    }
}

RectF IslandRowBox(size_t i) {
    float sbPad = g_islTotalH > g_islListRect.Height ? 8.0f * S : 0.0f;
    return RectF(g_islListRect.X, g_islListRect.Y + g_islRows[i].top - g_islScroll,
                 g_islListRect.Width - sbPad, g_islRows[i].curH);
}

int IslandRowAt(float x, float y) {
    if (g_islUndo.active && g_islUndoPillRect.Contains(x, y)) return -1;
    if (!g_islListRect.Contains(x, y)) return -1;
    for (size_t i = 0; i < g_islRows.size(); i++) {
        RectF box = IslandRowBox(i);
        if (box.Y + box.Height < g_islListRect.Y) continue;
        if (box.Y > g_islListRect.Y + g_islListRect.Height) break;
        if (box.Contains(x, y)) return (int)i;
    }
    return -1;
}

void UpdateIslandHover(float x, float y) {
    bool hc = g_islState == ISL_OPEN && g_islCloseRect.Contains(x, y);
    bool hm = g_islState == ISL_OPEN && g_islMoreRect.Contains(x, y);
    bool hs = g_islState == ISL_OPEN && g_islCanSend && g_islSendRect.Contains(x, y);
    bool hu = g_islState == ISL_OPEN && g_islUndo.active && g_islUndoBtnRect.Contains(x, y);
    int hr = g_islState == ISL_OPEN ? IslandRowAt(x, y) : -1;
    if (hc != g_islHoverClose || hm != g_islHoverMore || hs != g_islHoverSend ||
        hu != g_islHoverUndo || hr != g_islHoverRow) {
        g_islHoverClose = hc;
        g_islHoverMore = hm;
        g_islHoverSend = hs;
        g_islHoverUndo = hu;
        g_islHoverRow = hr;
        RenderIsland();
    }
}

void ScrollNoteIntoView(size_t idx) {
    if (idx >= g_islRows.size()) return;
    float top = g_islRows[idx].top;
    float bot = top + g_islRows[idx].curH;
    float maxScr = (std::max)(0.0f, g_islTotalH - g_islListRect.Height);
    if (top < g_islScrollTarget) g_islScrollTarget = top;
    else if (bot > g_islScrollTarget + g_islListRect.Height)
        g_islScrollTarget = bot - g_islListRect.Height;
    g_islScrollTarget = std::clamp(g_islScrollTarget, 0.0f, maxScr);
    g_islScrollVisUntil = NowSec() + 1.1;
    SyncAnimTimers();
}

bool CommitIslandDraftIfAny(int64_t* newNoteId = nullptr);

void StartEditingNote(int64_t noteId) {
    if (!g_islEdit) return;
    if (g_islEditNoteId == noteId) {
        SetFocus(g_islEdit);
        return;
    }
    if (g_islSaveError != IslandSaveError::None && g_islCanSend &&
        !CommitIslandDraftIfAny()) return;
    int idx = FindNoteById(noteId);
    if (idx < 0) return;
    g_islEditNoteId = noteId;
    std::wstring crlf = ToCrLf(g_notes[(size_t)idx].text);
    SetWindowTextW(g_islEdit, crlf.c_str());
    g_islEditWasEmpty = crlf.empty();
    g_islCanSend = !TrimNote(crlf).empty();
    int len = (int)crlf.size();
    SendMessageW(g_islEdit, EM_SETSEL, len, len);
    UpdateIslandSubLayout();
    PositionIslandEditHost();
    BuildIslandRows();
    if (g_islEditHost) {
        ShowWindow(g_islEditHost, SW_SHOW);
        SetFocus(g_islEdit);
    }
    RenderIsland();
}

void CancelEditingNote() {
    if (g_islEditNoteId == 0) return;
    g_islEditNoteId = 0;
    g_islSaveError = IslandSaveError::None;
    if (g_islEdit) {
        SetWindowTextW(g_islEdit, L"");
        g_islEditWasEmpty = true;
        InvalidateRect(g_islEdit, nullptr, TRUE);
    }
    g_islCanSend = false;
    g_islHoverSend = false;
    g_islPressSend = false;
    UpdateIslandSubLayout();
    PositionIslandEditHost();
    BuildIslandRows();
    RenderIsland();
}

void SaveEditAsNote() {
    int64_t newId = 0;
    if (!CommitIslandDraftIfAny(&newId)) return;
    if (newId != 0) {
        int idx = FindNoteById(newId);
        if (idx >= 0) ScrollNoteIntoView((size_t)idx);
    }
    SyncAnimTimers();
    RenderIsland();
}

void UndoIslandDeletion() {
    if (RestoreNote(g_islUndo.note, g_islUndo.origIndex)) {
        g_islUndo.active = false;
        g_islHoverUndo = false;
    } else {
        g_islUndo.expireAt = 0.0;
    }
    BuildIslandRows();
    SyncAnimTimers();
    RenderIsland();
}

void ActivateIsland(HWND hwnd) { SetForegroundWindow(hwnd); }

void ShowIslandMoreMenu() {
    if (!g_islHwnd) return;
    HMENU menu = CreatePopupMenu();
    if (!menu) return;
    AppendMenuW(menu, MF_STRING, 1, g_ui->openNotesFile);
    AppendMenuW(menu, MF_STRING, 2, g_ui->showInFolder);
    POINT pt = {
        g_islWinRect.left + (int)std::lround(g_islMoreRect.X),
        g_islWinRect.top + (int)std::lround(g_islMoreRect.Y + g_islMoreRect.Height + 4.0f * S)
    };
    g_islMenuOpen = true;
    SetForegroundWindow(g_islHwnd);
    UINT cmd = TrackPopupMenuEx(menu, TPM_RIGHTBUTTON | TPM_RETURNCMD | TPM_NONOTIFY,
                                pt.x, pt.y, g_islHwnd, nullptr);
    PostMessageW(g_islHwnd, WM_NULL, 0, 0);
    DestroyMenu(menu);
    g_islMenuOpen = false;
    if (cmd == 1) OpenNotesFile();
    else if (cmd == 2) ShowNotesInFolder();
}

void ShowIslandRowMenu(int rowIdx) {
    if (!g_islHwnd || rowIdx < 0 || rowIdx >= (int)g_notes.size()) return;
    int64_t noteId = g_notes[(size_t)rowIdx].id;
    bool pinned = g_notes[(size_t)rowIdx].pinned;
    HMENU menu = CreatePopupMenu();
    if (!menu) return;
    AppendMenuW(menu, MF_STRING, 1, g_ui->menuEdit);
    AppendMenuW(menu, MF_STRING, 2, g_ui->menuCopy);
    AppendMenuW(menu, MF_STRING, 3, pinned ? g_ui->menuUnpin : g_ui->menuPin);
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, 4, g_ui->menuDelete);

    POINT pt;
    GetCursorPos(&pt);
    g_islMenuOpen = true;
    SetForegroundWindow(g_islHwnd);
    UINT cmd = TrackPopupMenuEx(menu, TPM_RIGHTBUTTON | TPM_RETURNCMD | TPM_NONOTIFY,
                                pt.x, pt.y, g_islHwnd, nullptr);
    PostMessageW(g_islHwnd, WM_NULL, 0, 0);
    DestroyMenu(menu);
    g_islMenuOpen = false;

    int curIdx = FindNoteById(noteId);
    if (cmd == 1 && curIdx >= 0) {
        StartEditingNote(noteId);
    } else if (cmd == 2 && curIdx >= 0) {
        CopyTextToClipboard(g_islHwnd, g_notes[(size_t)curIdx].text);
    } else if (cmd == 3 && curIdx >= 0) {
        TogglePinNoteById(noteId);
        BuildIslandRows();
        RenderIsland();
    } else if (cmd == 4 && curIdx >= 0) {
        Note deleted;
        size_t origIdx = 0;
        if (DeleteNoteById(noteId, deleted, origIdx)) {
            if (g_islEditNoteId == noteId) CancelEditingNote();
            g_islUndo.active = true;
            g_islUndo.note = std::move(deleted);
            g_islUndo.origIndex = origIdx;
            g_islUndo.expireAt = NowSec() + 5.0;
            g_islHoverRow = -1;
            BuildIslandRows();
            SyncAnimTimers();
            RenderIsland();
        }
    }
}

void DrawSquircleGlassCard(Graphics& g, const RectF& rc, float rad, float cardAlpha) {
    if (rc.Width < 4.0f || rc.Height < 4.0f || cardAlpha <= 0.005f) return;
    float r = SquircleRadius(rc.Width, rc.Height, rad);
    float inR = (std::max)(0.0f, r - 1.0f);

    // Soft multi-layer elevation shadow outside the glass card
    for (int k = 0; k < 4; k++) {
        float ex = (k + 1) * 2.4f * S;
        float sy = (k + 1) * 2.2f * S;
        GraphicsPath sp;
        AddSquircle(sp, rc.X - ex * 0.6f, rc.Y - ex * 0.2f + sy,
                    rc.Width + ex * 1.2f, rc.Height + ex * 0.8f, r + ex * 0.3f, r + ex * 0.3f);
        SolidBrush sb(Ca((int)std::lround(17.0f * cardAlpha), 0, 0, 0));
        g.FillPath(&sb, &sp);
    }

    GraphicsPath plate;
    AddSquircle(plate, rc.X, rc.Y, rc.Width, rc.Height, r, r);

    // Blurred wallpaper cropped at exact screen coordinates (locked to desktop beneath!)
    if (g_islBlur) {
        if (cardAlpha >= 0.99f) {
            TextureBrush tb(g_islBlur.get(), WrapModeClamp);
            tb.TranslateTransform((float)(g_islBlurScrX - g_islWinRect.left),
                                  (float)(g_islBlurScrY - g_islWinRect.top));
            g.FillPath(&tb, &plate);
        } else {
            GraphicsState st = g.Save();
            g.SetClip(&plate, CombineModeIntersect);
            ColorMatrix cm = {};
            cm.m[0][0] = cm.m[1][1] = cm.m[2][2] = cm.m[4][4] = 1.0f;
            cm.m[3][3] = cardAlpha;
            ImageAttributes ia;
            ia.SetColorMatrix(&cm, ColorMatrixFlagsDefault, ColorAdjustTypeBitmap);
            g.DrawImage(g_islBlur.get(),
                        RectF((float)(g_islBlurScrX - g_islWinRect.left),
                              (float)(g_islBlurScrY - g_islWinRect.top),
                              (float)g_islBlur->GetWidth(), (float)g_islBlur->GetHeight()),
                        0.0f, 0.0f, (REAL)g_islBlur->GetWidth(), (REAL)g_islBlur->GetHeight(),
                        UnitPixel, &ia);
            g.Restore(st);
        }
    }

    // Darker smoked-glass tint (~40% black) for crisp text legibility
    {
        SolidBrush fb(g_set.light ? Color((BYTE)std::lround(178 * cardAlpha), 248, 250, 255)
                                 : Ca((int)std::lround(104.0f * cardAlpha), 14, 14, 16));
        g.FillPath(&fb, &plate);
    }

    // Inward half-Gaussian top/bottom edge glow matching the bar's glass recipe
    {
        const int steps = 10;
        const float falloff = 4.5f;
        float depth = 8.0f * S;
        float reach = std::clamp(depth / rc.Height, 0.0f, 0.5f);
        int glowA = (int)std::lround(42.0f * cardAlpha);
        Color cols[steps * 2];
        REAL pos[steps * 2];
        float end = std::exp(-falloff);
        for (int i = 0; i < steps; i++) {
            float t = i / (steps - 1.0f);
            float strength = (std::exp(-falloff * t * t) - end) / (1.0f - end);
            Color c = Ca((int)std::lround(glowA * strength), 210, 210, 215);
            cols[i] = c;
            pos[i] = reach * t;
            cols[steps * 2 - 1 - i] = c;
            pos[steps * 2 - 1 - i] = 1.0f - reach * t;
        }
        LinearGradientBrush glow(PointF(0, rc.Y), PointF(0, rc.Y + rc.Height), cols[0], cols[0]);
        glow.SetInterpolationColors(cols, pos, steps * 2);
        g.FillPath(&glow, &plate);
    }

    // Crisp squircle rim edges (light inner top/bottom, dark outer sides)
    {
        int edgeA = (int)std::lround(145.0f * cardAlpha);
        GraphicsPath inner;
        inner.SetFillMode(FillModeAlternate);
        AddSquircle(inner, rc.X, rc.Y, rc.Width, rc.Height, r, r);
        AddSquircle(inner, rc.X, rc.Y + 1.0f, rc.Width, rc.Height - 2.0f, r, inR);
        SolidBrush lb(Ca((int)std::lround(edgeA * 0.55f), 220, 220, 225));
        g.FillPath(&lb, &inner);

        GraphicsPath outer;
        outer.SetFillMode(FillModeAlternate);
        AddSquircle(outer, rc.X - 1.0f, rc.Y, rc.Width + 2.0f, rc.Height, r + 1.0f, r);
        AddSquircle(outer, rc.X, rc.Y, rc.Width, rc.Height, r, r);
        SolidBrush db(Ca(edgeA, 15, 15, 15));
        g.FillPath(&db, &outer);
    }
}

void DrawSendButton(Graphics& g, const RectF& sr, bool enabled, bool hot, bool pressed,
                    float contentA) {
    float scale = (enabled && pressed) ? 0.94f : ((enabled && hot) ? 1.04f : 1.0f);
    float cx = sr.X + sr.Width * 0.5f;
    float cy = sr.Y + sr.Height * 0.5f;
    float r = (sr.Width * 0.5f) * scale;

    int fillA = (int)std::lround((enabled ? 255.0f : 89.0f) * contentA);
    Color fillCol = (enabled && hot && !pressed)
                        ? Ca(fillA, 255, 224, 52)
                        : Ca(fillA, NOTE_ACCENT[0], NOTE_ACCENT[1], NOTE_ACCENT[2]);
    SolidBrush fb(fillCol);
    g.FillEllipse(&fb, cx - r, cy - r, r * 2.0f, r * 2.0f);

    int arrowA = (int)std::lround((enabled ? 230.0f : 128.0f) * contentA);
    Pen ap(Ca(arrowA, 0x1C, 0x1C, 0x1E), 2.1f * S * scale);
    ap.SetStartCap(LineCapRound);
    ap.SetEndCap(LineCapRound);
    ap.SetLineJoin(LineJoinRound);

    GraphicsPath arrow;
    arrow.AddLine(cx, cy + r * 0.44f, cx, cy - r * 0.34f);
    PointF chev[3] = {
        PointF(cx - r * 0.36f, cy - r * 0.06f),
        PointF(cx, cy - r * 0.42f),
        PointF(cx + r * 0.36f, cy - r * 0.06f),
    };
    arrow.StartFigure();
    arrow.AddLines(chev, 3);
    g.DrawPath(&ap, &arrow);
}

void DrawIslandContent(Graphics& g, float contentA, float slideY) {
    if (contentA <= 0.005f) return;
    float pad = 16.0f * S;
    float cx = g_islCardRect.X, cy = g_islCardRect.Y;
    float hdrCy = cy + pad + 14.0f * S + slideY;

    // Header row: glyph, Notes title, count pill, "…" button, "×" button on one centre line
    float glyphSz = 16.0f * S;
    DrawNoteGlyph(g, cx + pad, hdrCy - glyphSz * 0.5f, glyphSz,
                  Ca((int)std::lround(255.0f * contentA), NOTE_ACCENT[0], NOTE_ACCENT[1], NOTE_ACCENT[2]));

    std::wstring hdrTitle = g_ui->pageNotes;
    StringFormat mf(StringFormat::GenericTypographic());
    RectF tbb;
    g.MeasureString(hdrTitle.c_str(), -1, fTitle.get(), PointF(0, 0), &mf, &tbb);
    float titleX = cx + pad + glyphSz + 8.0f * S;
    TxtShadow(g, hdrTitle, fTitle.get(), Ca((int)std::lround(248.0f * contentA), 255, 255, 255),
              RectF(titleX, hdrCy - 12.0f * S, tbb.Width + 6.0f * S, 24.0f * S),
              StringAlignmentNear, StringAlignmentCenter, false, 85);

    // Count pill right next to the title, vertically centred
    {
        wchar_t cnt[16];
        wsprintfW(cnt, L"%d", (int)g_notes.size());
        RectF cbb;
        g.MeasureString(cnt, -1, fTiny.get(), PointF(0, 0), &mf, &cbb);
        float pillH = 18.0f * S;
        float pillW = (std::max)(22.0f * S, cbb.Width + 12.0f * S);
        float px = titleX + tbb.Width + 8.0f * S;
        RectF pr(px, hdrCy - pillH * 0.5f, pillW, pillH);
        GraphicsPath pp;
        RRect(pp, pr.X, pr.Y, pr.Width, pr.Height, pillH * 0.5f);
        SolidBrush pb(Ca((int)std::lround(30.0f * contentA), 255, 255, 255));
        g.FillPath(&pb, &pp);
        Txt(g, cnt, fTiny.get(), Ca((int)std::lround(215.0f * contentA), 255, 255, 255),
            pr, StringAlignmentCenter, StringAlignmentCenter);
    }

    // "…" more button
    {
        RectF mr(g_islMoreRect.X, g_islMoreRect.Y + slideY, g_islMoreRect.Width, g_islMoreRect.Height);
        if (g_islHoverMore && g_islState == ISL_OPEN) {
            SolidBrush hb(Ca((int)std::lround(32.0f * contentA), 255, 255, 255));
            g.FillEllipse(&hb, mr);
        }
        float mx = mr.X + mr.Width * 0.5f, my = mr.Y + mr.Height * 0.5f;
        float dr = 1.65f * S, sp = 4.6f * S;
        SolidBrush db(Ca((int)std::lround((g_islHoverMore ? 245.0f : 175.0f) * contentA), 255, 255, 255));
        for (int k = -1; k <= 1; k++)
            g.FillEllipse(&db, mx + k * sp - dr, my - dr, dr * 2, dr * 2);
    }

    // Close "×" button
    {
        RectF xr(g_islCloseRect.X, g_islCloseRect.Y + slideY, g_islCloseRect.Width, g_islCloseRect.Height);
        if (g_islHoverClose && g_islState == ISL_OPEN) {
            SolidBrush hb(Ca((int)std::lround(32.0f * contentA), 255, 255, 255));
            g.FillEllipse(&hb, xr);
        }
        float xc = xr.X + xr.Width * 0.5f, yc = xr.Y + xr.Height * 0.5f;
        Pen xp(Ca((int)std::lround((g_islHoverClose ? 245.0f : 175.0f) * contentA), 255, 255, 255),
               1.6f * S);
        xp.SetStartCap(LineCapRound);
        xp.SetEndCap(LineCapRound);
        float d = 4.6f * S;
        g.DrawLine(&xp, xc - d, yc - d, xc + d, yc + d);
        g.DrawLine(&xp, xc + d, yc - d, xc - d, yc + d);
    }

    // Editing note banner
    if (g_islEditNoteId != 0) {
        RectF br(g_islEditBannerRect.X, g_islEditBannerRect.Y + slideY,
                 g_islEditBannerRect.Width, g_islEditBannerRect.Height);
        SolidBrush dot(Ca((int)std::lround(255.0f * contentA),
                          NOTE_ACCENT[0], NOTE_ACCENT[1], NOTE_ACCENT[2]));
        g.FillEllipse(&dot, br.X + 2.0f * S, br.Y + br.Height * 0.5f - 3.0f * S, 6.0f * S, 6.0f * S);
        TxtShadow(g, g_ui->editingNote, fSmallB.get(),
                  Ca((int)std::lround(245.0f * contentA),
                     NOTE_ACCENT[0], NOTE_ACCENT[1], NOTE_ACCENT[2]),
                  RectF(br.X + 12.0f * S, br.Y, br.Width - 96.0f * S, br.Height),
                  StringAlignmentNear, StringAlignmentCenter, true, 75);
        Txt(g, g_ui->editHint, fTiny.get(),
            Ca((int)std::lround(135.0f * contentA), 255, 255, 255),
            RectF(br.X + br.Width - 140.0f * S, br.Y, 140.0f * S, br.Height),
            StringAlignmentFar, StringAlignmentCenter, true);
    }

    // Input field: rounded 12*S, sampled glass-matched fill (invisible seam with owned EDIT), 1px white ~14% stroke
    {
        RectF er(g_islEditBoxRect.X, g_islEditBoxRect.Y + slideY,
                 g_islEditBoxRect.Width, g_islEditBoxRect.Height);
        GraphicsPath ep;
        RRect(ep, er.X, er.Y, er.Width, er.Height, 12.0f * S);
        SolidBrush eb(Color((BYTE)std::lround(255.0f * contentA),
                         GetRValue(g_islEditBgCol), GetGValue(g_islEditBgCol),
                         GetBValue(g_islEditBgCol)));
        g.FillPath(&eb, &ep);
        bool focused = g_islEdit && GetFocus() == g_islEdit;
        Pen epen((focused || g_islEditNoteId != 0)
                     ? Ca((int)std::lround(135.0f * contentA),
                          NOTE_ACCENT[0], NOTE_ACCENT[1], NOTE_ACCENT[2])
                     : Ca((int)std::lround(36.0f * contentA), 255, 255, 255),
                 1.0f * S);
        g.DrawPath(&epen, &ep);

        // Round yellow send button inside the right edge of the input field
        RectF sr(g_islSendRect.X, g_islSendRect.Y + slideY,
                 g_islSendRect.Width, g_islSendRect.Height);
        bool sendHot = g_islState == ISL_OPEN && g_islCanSend && g_islHoverSend;
        bool sendPress = sendHot && g_islPressSend;
        DrawSendButton(g, sr, g_islCanSend, sendHot, sendPress, contentA);

        // During open/close animation (while EDIT popup is hidden), render placeholder text so it never looks blank
        if (g_islState != ISL_OPEN && g_islEditWasEmpty) {
            float phW = (std::max)(20.0f * S, g_islSendRect.X - 6.0f * S - (er.X + 12.0f * S));
            Txt(g, g_ui->placeholder, fSmall.get(), Ca((int)std::lround(130.0f * contentA), 255, 255, 255),
                RectF(er.X + 12.0f * S, er.Y + 8.0f * S, phW, 20.0f * S),
                StringAlignmentNear, StringAlignmentNear, true);
        }
    }

    if (g_islSaveError != IslandSaveError::None) {
        std::wstring status = kNoteSaveFailed[g_lang - kLangs];
        if (g_islSaveError == IslandSaveError::Full) {
            std::wstring limit = std::to_wstring(kMaxNotes);
            status += L" (" + limit + L"/" + limit + L")";
        }
        Txt(g, status.c_str(), fSmall.get(),
            Ca((int)std::lround(245.0f * contentA), 255, 173, 155),
            RectF(g_islEditBoxRect.X, g_islEditBoxRect.GetBottom() + 5.0f * S + slideY,
                  g_islEditBoxRect.Width, 20.0f * S),
            StringAlignmentNear, StringAlignmentCenter, true);
    }

    // Scrollable notes list
    RectF lr(g_islListRect.X, g_islListRect.Y + slideY, g_islListRect.Width, g_islListRect.Height);
    if (g_notes.empty()) {
        TxtShadow(g, g_ui->noNotes, fSmall.get(),
                  Ca((int)std::lround(135.0f * contentA), 255, 255, 255),
                  lr, StringAlignmentCenter, StringAlignmentCenter, false, 70);
    } else {
        GraphicsState st = g.Save();
        g.SetClip(lr, CombineModeIntersect);
        int64_t nowSec = UnixNow();
        double nowQpc = NowSec();

        for (size_t i = 0; i < g_notes.size() && i < g_islRows.size(); i++) {
            RectF box = IslandRowBox(i);
            box.Y += slideY;
            if (box.Y + box.Height < lr.Y) continue;
            if (box.Y > lr.Y + lr.Height) break;

            const Note& note = g_notes[i];
            float fade = contentA;
            if (note.addedSec > 0.0) {
                double dt = nowQpc - note.addedSec;
                fade *= std::clamp((float)(dt / 0.22), 0.0f, 1.0f);
            }
            bool rowHot = g_islState == ISL_OPEN && g_islHoverRow == (int)i;
            bool editingThis = (g_islEditNoteId != 0 && g_islEditNoteId == note.id);

            GraphicsPath rp;
            RRect(rp, box.X, box.Y, box.Width, box.Height, 12.0f * S);
            if (editingThis) {
                SolidBrush rb(Ca((int)std::lround(24.0f * fade),
                                 NOTE_ACCENT[0], NOTE_ACCENT[1], NOTE_ACCENT[2]));
                g.FillPath(&rb, &rp);
                Pen ep(Ca((int)std::lround(95.0f * fade),
                          NOTE_ACCENT[0], NOTE_ACCENT[1], NOTE_ACCENT[2]),
                       1.0f * S);
                g.DrawPath(&ep, &rp);
            } else {
                SolidBrush rb(Ca((int)std::lround((rowHot ? 26.0f : 14.0f) * fade), 255, 255, 255));
                g.FillPath(&rb, &rp);
            }

            // Note text (up to 2 lines when collapsed, full wrapped text when expanded/expanding)
            float textTop = box.Y + 10.0f * S;
            float textH = (std::max)(16.0f * S, box.Height - 34.0f * S);
            RectF trc(box.X + 12.0f * S, textTop,
                      (std::max)(24.0f * S, box.Width - 24.0f * S), textH);
            StringFormat sf(StringFormat::GenericTypographic());
            sf.SetAlignment(StringAlignmentNear);
            sf.SetLineAlignment(StringAlignmentNear);
            sf.SetFormatFlags(StringFormatFlagsLineLimit);
            if (note.expandT < 0.02f) sf.SetTrimming(StringTrimmingEllipsisCharacter);

            SolidBrush sh(Ca((int)std::lround(85.0f * fade), 0, 0, 0));
            RectF ssrc(trc.X, trc.Y + 1.0f * S, trc.Width, trc.Height);
            g.DrawString(note.text.c_str(), -1, fSmall.get(), ssrc, &sf, &sh);
            SolidBrush tb(Ca((int)std::lround(242.0f * fade), 255, 255, 255));
            g.DrawString(note.text.c_str(), -1, fSmall.get(), trc, &sf, &tb);

            // Bottom metadata line: pin glyph + relative time (+ localized "edited")
            float metaY = box.Y + box.Height - 20.0f * S;
            float metaX = box.X + 12.0f * S;
            if (note.pinned) {
                DrawPinGlyph(g, metaX + 4.5f * S, metaY + 6.5f * S, 9.0f * S,
                             Ca((int)std::lround(245.0f * fade),
                                NOTE_ACCENT[0], NOTE_ACCENT[1], NOTE_ACCENT[2]));
                metaX += 13.0f * S;
            }
            std::wstring meta = FormatRelTime(note.ts, nowSec);
            if (note.editedTs > 0) {
                meta += L" · ";
                meta += g_ui->edited;
            }
            Txt(g, meta, fTiny.get(), Ca((int)std::lround(135.0f * fade), 255, 255, 255),
                RectF(metaX, metaY, box.X + box.Width - 12.0f * S - metaX, 14.0f * S),
                StringAlignmentNear, StringAlignmentCenter, true);
        }

        // Thin auto-hiding scrollbar pill
        if (g_islTotalH > g_islListRect.Height && g_islScrollBarAlpha > 0.01f) {
            float ratio = g_islListRect.Height / g_islTotalH;
            float thumbH = (std::max)(22.0f * S, g_islListRect.Height * ratio);
            float maxScr = g_islTotalH - g_islListRect.Height;
            float thumbY = lr.Y + (g_islScroll / maxScr) * (g_islListRect.Height - thumbH);
            float sbW = 3.5f * S;
            GraphicsPath sp;
            RRect(sp, lr.X + lr.Width - sbW, thumbY, sbW, thumbH, sbW * 0.5f);
            SolidBrush sb(Ca((int)std::lround(96.0f * g_islScrollBarAlpha * contentA),
                             255, 255, 255));
            g.FillPath(&sb, &sp);
        }
        g.Restore(st);
    }

    // 5-second Undo pill floating at bottom of the island
    if (g_islUndo.active && g_islState == ISL_OPEN) {
        bool retry = g_islUndo.expireAt == 0.0;
        double left = retry ? 1.0 : g_islUndo.expireAt - NowSec();
        if (left > 0.0) {
            float uAlpha = contentA * (left < 0.25 ? (float)(left / 0.25) : 1.0f);
            RectF pr = g_islUndoPillRect;
            float rad = pr.Height * 0.5f;
            for (int k = 0; k < 3; k++) {
                float ex = (k + 1) * 1.5f * S;
                GraphicsPath sp;
                RRect(sp, pr.X - ex, pr.Y + (k + 1) * 1.2f * S, pr.Width + ex * 2, pr.Height, rad + ex);
                SolidBrush sb(Ca((int)std::lround(26.0f * uAlpha), 0, 0, 0));
                g.FillPath(&sb, &sp);
            }
            GraphicsPath pp;
            RRect(pp, pr.X, pr.Y, pr.Width, pr.Height, rad);
            SolidBrush pb(g_set.light ? Color((BYTE)std::lround(244 * uAlpha), 246, 248, 252)
                                      : Ca((int)std::lround(230.0f * uAlpha), 20, 20, 24));
            g.FillPath(&pb, &pp);
            Pen rim(Ca((int)std::lround(38.0f * uAlpha), 255, 255, 255), 1.0f * S);
            g.DrawPath(&rim, &pp);

            Txt(g, retry ? kNoteSaveFailed[g_lang - kLangs] : g_ui->noteDeleted, fSmall.get(),
                Ca((int)std::lround(220.0f * uAlpha), 255, 255, 255),
                RectF(pr.X + 14.0f * S, pr.Y, pr.Width - g_islUndoBtnRect.Width - 24.0f * S, pr.Height),
                StringAlignmentNear, StringAlignmentCenter, true);

            GraphicsPath ub;
            RRect(ub, g_islUndoBtnRect.X, g_islUndoBtnRect.Y,
                  g_islUndoBtnRect.Width, g_islUndoBtnRect.Height, g_islUndoBtnRect.Height * 0.5f);
            SolidBrush ubb(Ca((int)std::lround((g_islHoverUndo ? 48.0f : 24.0f) * uAlpha),
                              NOTE_ACCENT[0], NOTE_ACCENT[1], NOTE_ACCENT[2]));
            g.FillPath(&ubb, &ub);
            Txt(g, g_ui->undo, fLabel.get(),
                Ca((int)std::lround(255.0f * uAlpha), NOTE_ACCENT[0], NOTE_ACCENT[1], NOTE_ACCENT[2]),
                g_islUndoBtnRect, StringAlignmentCenter, StringAlignmentCenter, true);
        }
    }
}

void RenderIsland() {
    if (!g_islHwnd || !g_islFrame || !g_islMemDC) return;
    int iw = g_islWinRect.right - g_islWinRect.left;
    int ih = g_islWinRect.bottom - g_islWinRect.top;
    if (iw <= 0 || ih <= 0) return;

    float cardAlpha = 1.0f;
    float contentAlpha = 1.0f;
    float slideY = 0.0f;
    RectF card = g_islCardRect;
    float rad = 24.0f * S;

    if (g_islState == ISL_OPENING) {
        double now = NowSec();
        float t = std::clamp((float)((now - g_islAnimStart) / kIslOpenSec), 0.0f, 1.0f);
        card = g_islCurCard;
        rad = g_islCurR;
        cardAlpha = std::clamp(t / 0.14f, 0.0f, 1.0f);
        contentAlpha = std::clamp((t - 0.55f) / 0.45f, 0.0f, 1.0f);
        float u = 1.0f - contentAlpha;
        slideY = 8.0f * S * u * u;
    } else if (g_islState == ISL_CLOSING) {
        double now = NowSec();
        float t = std::clamp((float)((now - g_islAnimStart) / kIslCloseSec), 0.0f, 1.0f);
        card = g_islCurCard;
        rad = g_islCurR;
        contentAlpha = std::clamp(1.0f - t / 0.35f, 0.0f, 1.0f);
        cardAlpha = std::clamp(1.0f - (t - 0.70f) / 0.30f, 0.0f, 1.0f);
        slideY = 4.0f * S * (1.0f - contentAlpha);
    }

    {
        Graphics g(g_islFrame.get());
        g.SetCompositingMode(CompositingModeSourceCopy);
        g.Clear(Color(0, 0, 0, 0));
        g.SetCompositingMode(CompositingModeSourceOver);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.SetTextRenderingHint(TextRenderingHintAntiAlias);
        g.SetPixelOffsetMode(PixelOffsetModeHalf);

        DrawSquircleGlassCard(g, card, rad, cardAlpha);
        if (contentAlpha > 0.005f) {
            GraphicsState st = g.Save();
            GraphicsPath clip;
            float cr = SquircleRadius(card.Width, card.Height, rad);
            AddSquircle(clip, card.X, card.Y, card.Width, card.Height, cr, cr);
            g.SetClip(&clip, CombineModeIntersect);
            DrawIslandContent(g, contentAlpha, slideY);
            g.Restore(st);
        }
    }

    HDC sdc = GetDC(nullptr);
    POINT pt = {g_islWinRect.left, g_islWinRect.top}, src = {0, 0};
    SIZE sz = {iw, ih};
    BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_islHwnd, sdc, &pt, &sz, g_islMemDC, &src, 0, &bf, ULW_ALPHA);
    ReleaseDC(nullptr, sdc);
}

void UpdateIslandTick() {
    if (!g_islHwnd) return;
    if (IsIslandFastAnim()) DwmFlush();
    double now = NowSec();
    float dt = (float)std::clamp(now - g_islLastTick, 0.001, 0.050);
    g_islLastTick = now;

    if (g_islState == ISL_OPENING) {
        float t = (float)((now - g_islAnimStart) / kIslOpenSec);
        float startX = (float)(g_islStart.left - g_islWinRect.left);
        float startY = (float)(g_islStart.top - g_islWinRect.top);
        float startW = (float)(g_islStart.right - g_islStart.left);
        float startH = (float)(g_islStart.bottom - g_islStart.top);
        if (t >= 1.0f) {
            g_islState = ISL_OPEN;
            g_islCurCard = g_islCardRect;
            g_islCurR = 24.0f * S;
            RenderIsland();
            if (g_islEditHost && g_islEdit) {
                PositionIslandEditHost();
                ShowWindow(g_islEditHost, SW_SHOW);
                ActivateIsland(g_islEditHost);
                SetFocus(g_islEdit);
            }
            SyncAnimTimers();
            return;
        }
        float e = 0.0f, vel = 0.0f;
        SpringEval(t, e, vel);
        g_islCurCard.X = startX + (g_islCardRect.X - startX) * e;
        g_islCurCard.Y = startY + (g_islCardRect.Y - startY) * e;
        g_islCurCard.Width = startW + (g_islCardRect.Width - startW) * e;
        g_islCurCard.Height = startH + (g_islCardRect.Height - startH) * e;
        g_islCurR = 16.0f * S + (24.0f * S - 16.0f * S) * e;
        RenderIsland();
        return;
    }

    if (g_islState == ISL_CLOSING) {
        float t = (float)((now - g_islAnimStart) / kIslCloseSec);
        if (t >= 1.0f) {
            DestroyWindow(g_islHwnd);
            return;
        }
        float u = 1.0f - t;
        float e = 1.0f - u * u * u;
        float endX = (float)(g_islStart.left - g_islWinRect.left);
        float endY = (float)(g_islStart.top - g_islWinRect.top);
        float endW = (float)(g_islStart.right - g_islStart.left);
        float endH = (float)(g_islStart.bottom - g_islStart.top);
        g_islCurCard.X = g_islCloseFrom.X + (endX - g_islCloseFrom.X) * e;
        g_islCurCard.Y = g_islCloseFrom.Y + (endY - g_islCloseFrom.Y) * e;
        g_islCurCard.Width = g_islCloseFrom.Width + (endW - g_islCloseFrom.Width) * e;
        g_islCurCard.Height = g_islCloseFrom.Height + (endH - g_islCloseFrom.Height) * e;
        g_islCurR = g_islCloseFromR + (16.0f * S - g_islCloseFromR) * e;
        RenderIsland();
        return;
    }

    // Open-state animations: smooth scroll, row expand/collapse, note fade-in, scrollbar fade, undo expiry
    bool redraw = false;
    if (std::fabs(g_islScrollTarget - g_islScroll) > 0.25f) {
        float k = 1.0f - std::exp(-16.0f * dt);
        g_islScroll += (g_islScrollTarget - g_islScroll) * k;
        redraw = true;
    } else if (g_islScroll != g_islScrollTarget) {
        g_islScroll = g_islScrollTarget;
        redraw = true;
    }

    bool rowMoved = false;
    for (Note& n : g_notes) {
        if (n.addedSec > 0.0) {
            if (now - n.addedSec < 0.24) redraw = true;
            else { n.addedSec = 0.0; redraw = true; }
        }
        float target = n.expanded ? 1.0f : 0.0f;
        if (std::fabs(n.expandT - target) > 0.004f) {
            float step = dt / 0.22f;
            if (n.expandT < target) n.expandT = (std::min)(target, n.expandT + step);
            else n.expandT = (std::max)(target, n.expandT - step);
            rowMoved = true;
            redraw = true;
        } else if (n.expandT != target) {
            n.expandT = target;
            rowMoved = true;
            redraw = true;
        }
    }
    if (rowMoved) RecomputeRowTops();

    float wantSb = now < g_islScrollVisUntil ? 1.0f : 0.0f;
    if (std::fabs(g_islScrollBarAlpha - wantSb) > 0.005f) {
        float rate = wantSb > g_islScrollBarAlpha ? (dt / 0.12f) : (dt / 0.35f);
        if (g_islScrollBarAlpha < wantSb)
            g_islScrollBarAlpha = (std::min)(wantSb, g_islScrollBarAlpha + rate);
        else
            g_islScrollBarAlpha = (std::max)(wantSb, g_islScrollBarAlpha - rate);
        redraw = true;
    }

    if (g_islUndo.active && g_islUndo.expireAt > 0.0) {
        if (now >= g_islUndo.expireAt) {
            g_islUndo.active = false;
            g_islHoverUndo = false;
            redraw = true;
        } else if (g_islUndo.expireAt - now < 0.30) {
            redraw = true;
        }
    }

    if (redraw) RenderIsland();
    SyncAnimTimers();
}

LRESULT CALLBACK EditSubclassProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR, DWORD_PTR) {
    switch (msg) {
        case WM_NCDESTROY:
            RemoveWindowSubclass(hwnd, EditSubclassProc, 1);
            g_editSubclassed = false;
            break;
        case WM_KEYDOWN:
            if (wp == VK_ESCAPE) {
                if (g_islEditNoteId != 0) CancelEditingNote();
                else CloseIsland(false);
                return 0;
            }
            if (wp == VK_RETURN && (GetKeyState(VK_SHIFT) & 0x8000) == 0) {
                SaveEditAsNote();
                return 0;
            }
            if (wp == 'A' && (GetKeyState(VK_CONTROL) & 0x8000) != 0) {
                SendMessageW(hwnd, EM_SETSEL, 0, -1);
                return 0;
            }
            break;
        case WM_CHAR:
            if (wp == L'\r' && (GetKeyState(VK_SHIFT) & 0x8000) == 0) return 0;
            if (wp == 27 || wp == 1) return 0;
            break;
        case WM_MOUSEWHEEL: {
            if (g_islHwnd) {
                POINT pt = {(short)LOWORD(lp), (short)HIWORD(lp)};
                ScreenToClient(g_islHwnd, &pt);
                if (g_islListRect.Contains((float)pt.x, (float)pt.y) ||
                    SendMessageW(hwnd, EM_GETLINECOUNT, 0, 0) <= 3) {
                    SendMessageW(g_islHwnd, WM_MOUSEWHEEL, wp, lp);
                    return 0;
                }
            }
            break;
        }
        case WM_SETFOCUS: {
            LRESULT r = DefSubclassProc(hwnd, msg, wp, lp);
            ApplyYellowCaret(hwnd);
            if (g_islHwnd) RenderIsland();
            return r;
        }
        case WM_KILLFOCUS: {
            LRESULT r = DefSubclassProc(hwnd, msg, wp, lp);
            if (g_islHwnd) RenderIsland();
            return r;
        }
        case WM_PAINT: {
            LRESULT res = DefSubclassProc(hwnd, msg, wp, lp);
            if (GetWindowTextLengthW(hwnd) == 0) {
                HideCaret(hwnd);
                HDC hdc = GetDC(hwnd);
                if (hdc) {
                    HFONT oldF = g_islEditFont ? (HFONT)SelectObject(hdc, g_islEditFont) : nullptr;
                    SetBkMode(hdc, TRANSPARENT);
                    SetTextColor(hdc, g_set.light ? RGB(80, 87, 98) : RGB(150, 150, 158));
                    RECT rc;
                    GetClientRect(hwnd, &rc);
                    rc.left += (int)(2 * S);
                    DrawTextW(hdc, g_ui->placeholder, -1, &rc,
                              DT_LEFT | DT_TOP | DT_NOPREFIX | DT_SINGLELINE | DT_END_ELLIPSIS);
                    if (oldF) SelectObject(hdc, oldF);
                    ReleaseDC(hwnd, hdc);
                }
                ShowCaret(hwnd);
            }
            return res;
        }
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

LRESULT CALLBACK EditHostWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_ERASEBKGND: {
            if (g_islEditBrush) {
                RECT rc;
                GetClientRect(hwnd, &rc);
                FillRect((HDC)wp, &rc, g_islEditBrush);
            }
            return 1;
        }
        case WM_CTLCOLOREDIT: {
            HDC hdc = (HDC)wp;
            SetTextColor(hdc, g_set.light ? RGB(22, 30, 44) : RGB(245, 245, 247));
            SetBkColor(hdc, g_islEditBgCol);
            return (LRESULT)g_islEditBrush;
        }
        case WM_COMMAND:
            if ((HWND)lp == g_islEdit && HIWORD(wp) == EN_CHANGE) {
                std::wstring cur = GetEditText();
                bool empty = cur.empty();
                bool canSend = !TrimNote(cur).empty();
                if (empty != g_islEditWasEmpty) {
                    g_islEditWasEmpty = empty;
                    InvalidateRect(g_islEdit, nullptr, TRUE);
                }
                if (canSend != g_islCanSend) {
                    g_islCanSend = canSend;
                    if (!canSend) {
                        g_islHoverSend = false;
                        g_islPressSend = false;
                    }
                    if (g_islHwnd) RenderIsland();
                }
            }
            return 0;
        case WM_ACTIVATE:
            if (LOWORD(wp) == WA_INACTIVE && g_islReadyForDeactivate && !g_islMenuOpen &&
                g_islState != ISL_CLOSING && !IsIslandFamily((HWND)lp)) {
                CloseIsland(true);
            }
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

LRESULT CALLBACK IslandWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_TIMER:
            if (wp == 1) UpdateIslandTick();
            return 0;
        case WM_MOUSEMOVE: {
            if (!g_islTracking) {
                TRACKMOUSEEVENT te = {sizeof(te), TME_LEAVE, hwnd, 0};
                TrackMouseEvent(&te);
                g_islTracking = true;
            }
            UpdateIslandHover((float)(short)LOWORD(lp), (float)(short)HIWORD(lp));
            return 0;
        }
        case WM_MOUSELEAVE:
            g_islTracking = false;
            if (g_islHoverClose || g_islHoverMore || g_islHoverSend || g_islHoverUndo ||
                g_islHoverRow != -1) {
                g_islHoverClose = false;
                g_islHoverMore = false;
                g_islHoverSend = false;
                g_islHoverUndo = false;
                g_islHoverRow = -1;
                RenderIsland();
            }
            return 0;
        case WM_SETCURSOR: {
            POINT pt;
            GetCursorPos(&pt);
            ScreenToClient(hwnd, &pt);
            float mx = (float)pt.x, my = (float)pt.y;
            bool hand = g_islState == ISL_OPEN &&
                        (g_islCloseRect.Contains(mx, my) || g_islMoreRect.Contains(mx, my) ||
                         (g_islCanSend && g_islSendRect.Contains(mx, my)) ||
                         (g_islUndo.active && g_islUndoBtnRect.Contains(mx, my)) ||
                         IslandRowAt(mx, my) >= 0);
            SetCursor(LoadCursorW(nullptr, hand ? IDC_HAND : IDC_ARROW));
            return TRUE;
        }
        case WM_LBUTTONDOWN: {
            if (g_islState != ISL_OPEN) return 0;
            float mx = (float)(short)LOWORD(lp), my = (float)(short)HIWORD(lp);
            if (!g_islCardRect.Contains(mx, my)) {
                CloseIsland(true);
                return 0;
            }
            if (g_islCloseRect.Contains(mx, my)) {
                CloseIsland(false);
                return 0;
            }
            if (g_islMoreRect.Contains(mx, my)) {
                ShowIslandMoreMenu();
                return 0;
            }
            if (g_islUndo.active && g_islUndoBtnRect.Contains(mx, my)) {
                UndoIslandDeletion();
                return 0;
            }
            if (g_islSendRect.Contains(mx, my)) {
                if (g_islCanSend) {
                    g_islPressSend = true;
                    g_islHoverSend = true;
                    SetCapture(hwnd);
                    RenderIsland();
                }
                return 0;
            }
            if (g_islEditBoxRect.Contains(mx, my)) {
                if (g_islEditHost && g_islEdit) {
                    ActivateIsland(g_islEditHost);
                    SetFocus(g_islEdit);
                }
                return 0;
            }
            int row = IslandRowAt(mx, my);
            if (row >= 0 && row < (int)g_notes.size()) {
                g_notes[(size_t)row].expanded = !g_notes[(size_t)row].expanded;
                g_islLastTick = NowSec();
                SyncAnimTimers();
                RenderIsland();
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            if (g_islPressSend) {
                float mx = (float)(short)LOWORD(lp), my = (float)(short)HIWORD(lp);
                g_islPressSend = false;
                ReleaseCapture();
                bool inside = g_islState == ISL_OPEN && g_islCanSend && g_islSendRect.Contains(mx, my);
                g_islHoverSend = inside;
                if (inside) {
                    SaveEditAsNote();
                    if (g_islEditHost && g_islEdit) {
                        ActivateIsland(g_islEditHost);
                        SetFocus(g_islEdit);
                    }
                } else {
                    RenderIsland();
                }
            }
            return 0;
        }
        case WM_CAPTURECHANGED: {
            if (g_islPressSend) {
                g_islPressSend = false;
                RenderIsland();
            }
            return 0;
        }
        case WM_LBUTTONDBLCLK: {
            if (g_islState != ISL_OPEN) return 0;
            float mx = (float)(short)LOWORD(lp), my = (float)(short)HIWORD(lp);
            int row = IslandRowAt(mx, my);
            if (row >= 0 && row < (int)g_notes.size()) {
                StartEditingNote(g_notes[(size_t)row].id);
            }
            return 0;
        }
        case WM_RBUTTONUP: {
            if (g_islState != ISL_OPEN) return 0;
            float mx = (float)(short)LOWORD(lp), my = (float)(short)HIWORD(lp);
            int row = IslandRowAt(mx, my);
            if (row >= 0 && row < (int)g_notes.size()) {
                ShowIslandRowMenu(row);
            }
            return 0;
        }
        case WM_MOUSEWHEEL: {
            if (g_islState != ISL_OPEN) return 0;
            int delta = GET_WHEEL_DELTA_WPARAM(wp);
            float maxScr = (std::max)(0.0f, g_islTotalH - g_islListRect.Height);
            g_islScrollTarget = std::clamp(g_islScrollTarget - (delta / 120.0f) * 48.0f * S,
                                           0.0f, maxScr);
            g_islScrollVisUntil = NowSec() + 1.1;
            g_islLastTick = NowSec();
            SyncAnimTimers();
            return 0;
        }
        case WM_KEYDOWN:
            if (wp == VK_ESCAPE) {
                if (g_islEditNoteId != 0) CancelEditingNote();
                else CloseIsland(false);
                return 0;
            }
            return 0;
        case WM_ACTIVATE:
            if (LOWORD(wp) == WA_INACTIVE && g_islReadyForDeactivate && !g_islMenuOpen &&
                g_islState != ISL_CLOSING && !IsIslandFamily((HWND)lp)) {
                CloseIsland(true);
            }
            return 0;
        case WM_DESTROY:
            KillTimer(hwnd, 1);
            g_islTimer1Ms = 0;
            if (g_islEdit && g_editSubclassed)
                RemoveWindowSubclass(g_islEdit, EditSubclassProc, 1);
            g_editSubclassed = false;
            g_islEdit = nullptr;
            if (g_islEditHost) {
                HWND eh = g_islEditHost;
                g_islEditHost = nullptr;
                DestroyWindow(eh);
            }
            if (g_islCaretBmp) {
                DeleteObject(g_islCaretBmp);
                g_islCaretBmp = nullptr;
            }
            if (g_islEditFont) {
                DeleteObject(g_islEditFont);
                g_islEditFont = nullptr;
            }
            if (g_islEditBrush) {
                DeleteObject(g_islEditBrush);
                g_islEditBrush = nullptr;
            }
            g_islFrame.reset();
            g_islBlur.reset();
            if (g_islMemDC) {
                SelectObject(g_islMemDC, g_islOldBmp);
                DeleteObject(g_islDib);
                DeleteDC(g_islMemDC);
                g_islMemDC = nullptr;
                g_islDib = nullptr;
                g_islOldBmp = nullptr;
                g_islBits = nullptr;
            }
            g_islHwnd = nullptr;
            g_islState = ISL_CLOSED;
            g_islCell = -1;
            g_islEditNoteId = 0;
            g_islCanSend = false;
            g_islHoverSend = false;
            g_islPressSend = false;
            g_islReadyForDeactivate = false;
            g_islMenuOpen = false;
            g_islTracking = false;
            if (g_notesReloadPending) {
                g_notesReloadPending = false;
                ReloadNotesPreservingUiState();
                g_dirty = true;
                Render();
            }
            SyncAnimTimers();
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

bool CommitIslandDraftIfAny(int64_t* newNoteId) {
    if (!g_islEdit) return true;
    std::wstring t = GetEditText();
    if (TrimNote(t).empty()) return true;
    int64_t editId = g_islEditNoteId;
    int64_t createdId = editId == 0 ? AddNote(t) : 0;
    bool saved = editId != 0 ? EditNoteById(editId, t) : createdId != 0;
    if (!saved) {
        g_islSaveError = editId == 0 && g_notes.size() >= kMaxNotes
                             ? IslandSaveError::Full : IslandSaveError::Write;
        UpdateIslandSubLayout();
        BuildIslandRows();
        RenderIsland();
        return false;
    }
    if (newNoteId) *newNoteId = createdId;
    g_islSaveError = IslandSaveError::None;
    g_islEditNoteId = 0;
    SetWindowTextW(g_islEdit, L"");
    g_islEditWasEmpty = true;
    g_islCanSend = false;
    g_islHoverSend = false;
    g_islPressSend = false;
    InvalidateRect(g_islEdit, nullptr, TRUE);
    UpdateIslandSubLayout();
    PositionIslandEditHost();
    BuildIslandRows();
    return true;
}

void CommitOrKeepIslandDraft() {
    if (!CommitIslandDraftIfAny()) {
        g_islRetainedDraft = IslandDraft{GetEditText(), g_islEditNoteId, g_islSaveError};
    }
}

void RestoreIslandDraft() {
    if (!g_islRetainedDraft ||
        !SetWindowTextW(g_islEdit, g_islRetainedDraft->text.c_str())) return;
    const IslandDraft& draft = *g_islRetainedDraft;
    g_islEditNoteId = FindNoteById(draft.noteId) >= 0 ? draft.noteId : 0;
    g_islSaveError = draft.error;
    g_islEditWasEmpty = false;
    g_islCanSend = true;
    int len = GetWindowTextLengthW(g_islEdit);
    SendMessageW(g_islEdit, EM_SETSEL, len, len);
    g_islRetainedDraft.reset();
    UpdateIslandSubLayout();
    PositionIslandEditHost();
}

void DestroyIslandNow(bool saveDraft) {
    if (!g_islHwnd) return;
    if (saveDraft && g_islState != ISL_CLOSING) CommitOrKeepIslandDraft();
    g_islState = ISL_CLOSING;
    g_islReadyForDeactivate = false;
    if (g_islEditHost) ShowWindow(g_islEditHost, SW_HIDE);
    DestroyWindow(g_islHwnd);
}

void CloseIsland(bool saveDraft) {
    if (!g_islHwnd || g_islState == ISL_CLOSING || g_islState == ISL_CLOSED) return;
    if (saveDraft) CommitOrKeepIslandDraft();
    g_islEditNoteId = 0;
    g_islState = ISL_CLOSING;
    g_islReadyForDeactivate = false;
    if (g_islEditHost) ShowWindow(g_islEditHost, SW_HIDE);
    g_islCloseFrom = (g_islCurCard.Width > 4.0f) ? g_islCurCard : g_islCardRect;
    g_islCloseFromR = g_islCurR;
    g_islAnimStart = NowSec();
    g_islLastTick = g_islAnimStart;
    RenderIsland();
    SyncAnimTimers();
}

void SampleIslandEditBgColor() {
    int rSum = 0, gSum = 0, bSum = 0, cnt = 0;
    if (g_islBlur) {
        int bx = g_islWinRect.left + (int)std::lround(g_islEditBoxRect.X) - g_islBlurScrX;
        int by = g_islWinRect.top + (int)std::lround(g_islEditBoxRect.Y) - g_islBlurScrY;
        int bw = (int)std::lround(g_islEditBoxRect.Width);
        int bh = (int)std::lround(g_islEditBoxRect.Height);
        int imgW = (int)g_islBlur->GetWidth();
        int imgH = (int)g_islBlur->GetHeight();
        int x0 = std::clamp(bx, 0, (std::max)(0, imgW - 1));
        int y0 = std::clamp(by, 0, (std::max)(0, imgH - 1));
        int x1 = std::clamp(bx + bw, x0 + 1, imgW);
        int y1 = std::clamp(by + bh, y0 + 1, imgH);
        Rect rc(x0, y0, x1 - x0, y1 - y0);
        BitmapData bd;
        if (rc.Width > 0 && rc.Height > 0 &&
            g_islBlur->LockBits(&rc, ImageLockModeRead, PixelFormat32bppARGB, &bd) == Ok) {
            for (int y = 0; y < rc.Height; y += 4) {
                const BYTE* row = (const BYTE*)bd.Scan0 + (size_t)y * (size_t)bd.Stride;
                for (int x = 0; x < rc.Width; x += 4) {
                    bSum += row[x * 4 + 0];
                    gSum += row[x * 4 + 1];
                    rSum += row[x * 4 + 2];
                    cnt++;
                }
            }
            g_islBlur->UnlockBits(&bd);
        }
    }
    float br = cnt > 0 ? (float)rSum / cnt : 30.0f;
    float bg = cnt > 0 ? (float)gSum / cnt : 30.0f;
    float bb = cnt > 0 ? (float)bSum / cnt : 34.0f;
    // Composite island dark tint (~40% of #0E0E10) then ~8% white input field fill
    float a1 = 104.0f / 255.0f;
    float r1 = br * (1.0f - a1) + 14.0f * a1;
    float g1 = bg * (1.0f - a1) + 14.0f * a1;
    float b1 = bb * (1.0f - a1) + 16.0f * a1;
    float a2 = 21.0f / 255.0f;
    int fr = std::clamp((int)std::lround(r1 * (1.0f - a2) + 255.0f * a2), 0, 255);
    int fg = std::clamp((int)std::lround(g1 * (1.0f - a2) + 255.0f * a2), 0, 255);
    int fb = std::clamp((int)std::lround(b1 * (1.0f - a2) + 255.0f * a2), 0, 255);
    g_islEditBgCol = g_set.light ? RGB(230, 234, 242) : RGB(fr, fg, fb);
}

void OpenIsland(int cellIdx, int64_t focusNoteId) {
    if (cellIdx < 0 || cellIdx >= C_COUNT) return;
    if (g_islHwnd) DestroyIslandNow(true);
    if (NotesFileChangedOnDisk()) ReloadNotesPreservingUiState();

    HMONITOR hm = BarDisplay();
    MONITORINFO mi = {}; mi.cbSize = sizeof(mi);
    GetMonitorInfoW(hm, &mi);
    int padScr = (int)std::lround(8 * S);

    RectF c = g_cell[cellIdx];
    g_islStart.left = g_winX + (int)std::lround(c.X + 2 * S);
    g_islStart.top = g_winY + (int)std::lround(c.Y + 2 * S);
    g_islStart.right = g_winX + (int)std::lround(c.X + c.Width - 2 * S);
    g_islStart.bottom = g_winY + (int)std::lround(c.Y + c.Height - 2 * S);

    int workW = (int)(mi.rcWork.right - mi.rcWork.left);
    int workH = (int)(mi.rcWork.bottom - mi.rcWork.top);
    int fw = (std::min)((int)std::lround(460 * S), (std::max)(220, workW - padScr * 2));
    int fh = (std::min)((int)std::lround(340 * S), (std::max)(200, workH - padScr * 2));
    float cellCx = g_winX + c.X + c.Width * 0.5f;
    int fx = (int)std::lround(cellCx - fw * 0.5f);
    fx = std::clamp(fx, (int)mi.rcWork.left + padScr, (int)mi.rcWork.right - fw - padScr);
    int fy = g_set.bottom ? ((int)g_islStart.bottom - fh) : (int)g_islStart.top;
    fy = std::clamp(fy, (int)mi.rcWork.top + padScr, (int)mi.rcWork.bottom - fh - padScr);
    g_islEnd = {fx, fy, fx + fw, fy + fh};

    // Fixed layered surface covering union of start and end rects + soft shadow margin
    int shM = (int)std::ceil(18.0f * S);
    g_islWinRect.left = (std::min)(g_islStart.left, g_islEnd.left) - shM;
    g_islWinRect.top = (std::min)(g_islStart.top, g_islEnd.top) - shM;
    g_islWinRect.right = (std::max)(g_islStart.right, g_islEnd.right) + shM;
    g_islWinRect.bottom = (std::max)(g_islStart.bottom, g_islEnd.bottom) + shM;
    int winW = (int)(g_islWinRect.right - g_islWinRect.left);
    int winH = (int)(g_islWinRect.bottom - g_islWinRect.top);

    g_islCardRect = RectF((float)(g_islEnd.left - g_islWinRect.left),
                          (float)(g_islEnd.top - g_islWinRect.top), (float)fw, (float)fh);
    g_islCurCard = RectF((float)(g_islStart.left - g_islWinRect.left),
                         (float)(g_islStart.top - g_islWinRect.top),
                         (float)(g_islStart.right - g_islStart.left),
                         (float)(g_islStart.bottom - g_islStart.top));
    g_islCurR = 16.0f * S;

    g_islEditNoteId = 0;
    g_islSaveError = IslandSaveError::None;
    g_islScroll = 0.0f;
    g_islScrollTarget = 0.0f;
    g_islScrollBarAlpha = 0.0f;
    g_islScrollVisUntil = 0.0;
    g_islCanSend = false;
    g_islHoverClose = false;
    g_islHoverMore = false;
    g_islHoverSend = false;
    g_islPressSend = false;
    g_islHoverUndo = false;
    g_islHoverRow = -1;
    g_islEditWasEmpty = true;
    if (g_islUndo.expireAt > 0.0 && NowSec() >= g_islUndo.expireAt) {
        g_islUndo.active = false;
    }
    g_islCell = cellIdx;
    UpdateIslandSubLayout();

    // Cache blurred wallpaper crop ONCE before showing the island (zero per-frame blur!)
    {
        int mw = (int)(g_mon.right - g_mon.left);
        int mh = (int)(g_mon.bottom - g_mon.top);
        std::unique_ptr<Bitmap> scr = LoadWallpaperScreen(mw, mh);
        float sigma = (std::max)(g_set.blur, 10) * 0.65f * S;
        int rad = sigma < 0.6f ? 0 : (std::max)(1, (int)std::lround(sigma - 0.5f));
        int bpad = rad * 3 + 6;
        int sx0 = (std::max)(0, (int)(g_islWinRect.left - g_mon.left) - bpad);
        int sy0 = (std::max)(0, (int)(g_islWinRect.top - g_mon.top) - bpad);
        int sx1 = (std::min)(mw, (int)(g_islWinRect.right - g_mon.left) + bpad);
        int sy1 = (std::min)(mh, (int)(g_islWinRect.bottom - g_mon.top) + bpad);
        if (sx1 - sx0 >= 8 && sy1 - sy0 >= 8) {
            g_islBlur = BlurCrop(scr.get(), sx0, sy0, sx1 - sx0, sy1 - sy0, rad);
            g_islBlurScrX = (int)g_mon.left + sx0;
            g_islBlurScrY = (int)g_mon.top + sy0;
        } else {
            g_islBlur.reset();
        }
    }
    SampleIslandEditBgColor();

    // Allocate layered DIB for the island
    HDC sdc = GetDC(nullptr);
    g_islMemDC = CreateCompatibleDC(sdc);
    ReleaseDC(nullptr, sdc);
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = winW;
    bi.bmiHeader.biHeight = -winH;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    g_islDib = CreateDIBSection(g_islMemDC, &bi, DIB_RGB_COLORS, &g_islBits, nullptr, 0);
    g_islOldBmp = (HBITMAP)SelectObject(g_islMemDC, g_islDib);
    g_islFrame.reset(new Bitmap(winW, winH, winW * 4, PixelFormat32bppPARGB, (BYTE*)g_islBits));

    g_islEditBrush = CreateSolidBrush(g_islEditBgCol);
    const wchar_t* face = FontFamily(L"Segoe UI Variable Text").GetLastStatus() == Ok
                              ? L"Segoe UI Variable Text"
                              : L"Segoe UI";
    g_islEditFont = CreateFontW(-(int)std::lround(15 * S), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, face);

    g_islHwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST,
                                L"GlassWidgetBarIsland", g_ui->pageNotes, WS_POPUP,
                                g_islWinRect.left, g_islWinRect.top, winW, winH,
                                nullptr, nullptr, (HINSTANCE)&__ImageBase, nullptr);
    if (!g_islHwnd) {
        if (g_islEditFont) { DeleteObject(g_islEditFont); g_islEditFont = nullptr; }
        if (g_islEditBrush) { DeleteObject(g_islEditBrush); g_islEditBrush = nullptr; }
        g_islFrame.reset();
        g_islBlur.reset();
        if (g_islMemDC) {
            SelectObject(g_islMemDC, g_islOldBmp);
            DeleteObject(g_islDib);
            DeleteDC(g_islMemDC);
            g_islMemDC = nullptr;
        }
        return;
    }

    // Owned borderless non-layered popup hosting the native EDIT control (shown once open finishes)
    int ex = g_islWinRect.left + (int)std::lround(g_islEditBoxRect.X + 10.0f * S);
    int ey = g_islWinRect.top + (int)std::lround(g_islEditBoxRect.Y + 8.0f * S);
    int ew = (std::max)(20, (int)std::lround(g_islSendRect.X - 6.0f * S - (g_islEditBoxRect.X + 10.0f * S)));
    int eh = (std::max)(16, (int)std::lround(g_islEditBoxRect.Height - 16.0f * S));
    g_islEditHost = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST,
                                    L"GlassWidgetBarEditHost", L"", WS_POPUP | WS_CLIPCHILDREN,
                                    ex, ey, ew, eh, g_islHwnd, nullptr,
                                    (HINSTANCE)&__ImageBase, nullptr);
    if (g_islEditHost) {
        g_islEdit = CreateWindowExW(0, L"EDIT", L"",
                                    WS_CHILD | WS_VISIBLE | ES_MULTILINE | ES_AUTOVSCROLL | ES_WANTRETURN,
                                    0, 0, ew, eh, g_islEditHost, nullptr,
                                    (HINSTANCE)&__ImageBase, nullptr);
        if (g_islEdit) {
            SendMessageW(g_islEdit, WM_SETFONT, (WPARAM)g_islEditFont, FALSE);
            g_editSubclassed = SetWindowSubclass(g_islEdit, EditSubclassProc, 1, 0) != FALSE;
            RestoreIslandDraft();
        }
    }

    // Expand the clicked note immediately if opened from a specific row in the bar
    for (Note& n : g_notes) {
        bool target = (focusNoteId != 0 && n.id == focusNoteId);
        n.expanded = target;
        n.expandT = target ? 1.0f : 0.0f;
    }
    BuildIslandRows();
    if (focusNoteId != 0) {
        int fIdx = FindNoteById(focusNoteId);
        if (fIdx >= 0) {
            ScrollNoteIntoView((size_t)fIdx);
            g_islScroll = g_islScrollTarget;
        }
    }

    g_islState = ISL_OPENING;
    g_islAnimStart = NowSec();
    g_islLastTick = g_islAnimStart;
    // Render frame 0 BEFORE ShowWindow so there is never a black frame at start
    RenderIsland();
    ShowWindow(g_islHwnd, SW_SHOW);
    ActivateIsland(g_islHwnd);
    g_islReadyForDeactivate = true;
    SyncAnimTimers();
}

// ---------------------------------------------------------------- window
struct BtnHit {
    int cell = -1;
    int btn = -1;
};

struct DotHit {
    int cell = -1;
    int idx = -1;
};

struct NotesBarHit {
    int cell = -1;
    int item = -1;  // -1 = none, -2 = header, >=0 = item index
    int64_t noteId = 0;
};

BtnHit BtnAt(float x, float y) {
    if (g_editMode) return {};
    for (int ci = 0; ci < C_COUNT; ci++) {
        if (g_stack[ci].anim || g_stack[ci].page != P_MUSIC) continue;
        MusicLayout ml = CalcMusicLayout(g_cell[ci]);
        for (int b = 0; b < B_COUNT; b++)
            if (ml.hasBtn[b] && ml.btn[b].Contains(x, y)) return {ci, b};
    }
    return {};
}

// Returns the cell index when the point is over a seekable Music progress bar, or -1.
int ProgressCellAt(float x, float y) {
    if (g_editMode) return -1;
    if (!(g_m.have && g_m.hasTimeline && g_m.canSeek)) return -1;
    for (int ci = 0; ci < C_COUNT; ci++) {
        if (g_stack[ci].anim || g_stack[ci].page != P_MUSIC) continue;
        MusicLayout ml = CalcMusicLayout(g_cell[ci]);
        if (ml.hasProg && ml.prog.Contains(x, y)) return ci;
    }
    return -1;
}

float ProgressFrac(int ci, float x) {
    if (ci < 0 || ci >= C_COUNT) return 0.0f;
    MusicLayout ml = CalcMusicLayout(g_cell[ci]);
    return ml.prog.Width > 0 ? std::clamp((x - ml.prog.X) / ml.prog.Width, 0.0f, 1.0f) : 0.0f;
}

NotesBarHit NotesItemAt(float x, float y) {
    if (g_editMode) return {};
    for (int ci = 0; ci < C_COUNT; ci++) {
        if (g_stack[ci].anim || g_stack[ci].page != P_NOTES) continue;
        NotesBarLayout lo = CalcNotesBarLayout(g_cell[ci]);
        if (!lo.panel.Contains(x, y)) continue;
        for (size_t i = 0; i < lo.items.size(); i++) {
            if (lo.items[i].rect.Contains(x, y)) {
                return {ci, (int)i, lo.items[i].noteId};
            }
        }
        return {ci, -2, 0};  // header or empty panel area opens new-note mode
    }
    return {};
}

DotHit EditDotAt(float x, float y) {
    if (!g_editMode) return {};
    int n = ActivePageCount();
    for (int ci = 0; ci < C_COUNT; ci++) {
        for (int k = 0; k < n; k++) {
            if (PageDotRect(ci, k, true).Contains(x, y)) return {ci, k};
        }
    }
    return {};
}

int CellAt(float x, float y) {
    if (!g_bar.Contains(x, y)) return -1;
    for (int ci = 0; ci < C_COUNT; ci++) {
        if (g_cell[ci].Contains(x, y)) return ci;
    }
    if (g_set.vertical) {
        for (int i = 1; i < C_COUNT; ++i)
            if (y < (g_cell[i - 1].GetBottom() + g_cell[i].Y) / 2) return i - 1;
        return C_COUNT - 1;
    }
    float mid01 = (g_cell[0].X + g_cell[0].Width + g_cell[1].X) * 0.5f;
    float mid12 = (g_cell[1].X + g_cell[1].Width + g_cell[2].X) * 0.5f;
    if (x < mid01) return 0;
    if (x < mid12) return 1;
    return 2;
}

void EnterEditMode() {
    if (g_editMode) {
        g_editLastActivity = NowSec();
        return;
    }
    if (g_islHwnd) CloseIsland(true);
    if (g_scrubCell >= 0 || g_pressBtn >= 0 || g_pressNotesCell >= 0) {
        g_scrubCell = -1;
        g_pressCell = -1;
        g_pressBtn = -1;
        g_pressNotesCell = -1;
        g_pressNotesItem = -1;
        ReleaseCapture();
    }
    g_hoverCell = -1;
    g_hoverBtn = -1;
    g_hoverProgCell = -1;
    g_hoverNotesCell = -1;
    g_hoverNotesItem = -1;
    g_hoverDotCell = -1;
    g_hoverDotIdx = -1;
    g_hoverDoneBtn = false;
    g_pressDoneBtn = false;
    g_hoverLockBtn = false;
    g_pressLockBtn = false;

    g_editMode = true;
    Layout();
    g_editStartTime = NowSec();
    g_editLastActivity = g_editStartTime;
    SyncAnimTimers();
    Render();
}

void ExitEditMode(bool lockPages) {
    if (!g_editMode) return;
    g_editMode = false;
    Layout();
    g_hoverDotCell = -1;
    g_hoverDotIdx = -1;
    g_hoverDoneBtn = false;
    g_pressDoneBtn = false;
    g_hoverLockBtn = false;
    g_pressLockBtn = false;
    if (lockPages) {
        g_locked = true;
        SaveUserInt(L"locked", 1);
    }
    SyncAnimTimers();
    Render();
}

void StartCellFlipTo(int ci, int targetIdx, int dir) {
    if (ci < 0 || ci >= C_COUNT) return;
    CellStack& st = g_stack[ci];
    int n = ActivePageCount();
    int curIdx = IndexOfPage(st.page);
    if (curIdx < 0) curIdx = 0;
    targetIdx = ((targetIdx % n) + n) % n;
    int nextPage = ActivePageAt(targetIdx);
    if (nextPage == st.page) return;

    if (g_scrubCell == ci) { g_scrubCell = -1; ReleaseCapture(); }
    if (g_pressCell == ci) { g_pressCell = -1; g_pressBtn = -1; ReleaseCapture(); }
    if (g_pressNotesCell == ci) { g_pressNotesCell = -1; g_pressNotesItem = -1; ReleaseCapture(); }
    if (g_hoverCell == ci) { g_hoverCell = -1; g_hoverBtn = -1; }
    if (g_hoverProgCell == ci) g_hoverProgCell = -1;
    if (g_hoverNotesCell == ci) { g_hoverNotesCell = -1; g_hoverNotesItem = -1; }
    if (g_islHwnd && g_islCell == ci) CloseIsland(true);

    SYSTEMTIME lt;
    GetLocalTime(&lt);
    double now = NowSec();

    if (st.anim) {
        // Smooth retarget from the current mid-flight position: incoming card becomes outgoing
        float e = 0.0f, vel = 0.0f;
        SpringEval(st.animT, e, vel);
        float prevD = (float)st.dir;
        st.outStartDyFrac = prevD * 0.60f * (1.0f - e);
        st.outStartScale = 0.94f + 0.06f * e;
        st.outStartAlpha = std::clamp(e * 1.45f, 0.0f, 1.0f);
        std::swap(st.outCache, st.inCache);
        if (!st.outCache.lvl[0] || st.outCache.page != st.page) {
            BuildCardCache(st.outCache, ci, st.page, lt, now);
        }
    } else {
        st.outStartDyFrac = 0.0f;
        st.outStartScale = 1.0f;
        st.outStartAlpha = 1.0f;
        BuildCardCache(st.outCache, ci, st.page, lt, now);
    }
    BuildCardCache(st.inCache, ci, nextPage, lt, now);

    st.fromPage = st.page;
    st.page = nextPage;
    st.fromIdx = curIdx;
    st.toIdx = targetIdx;
    st.dir = dir >= 0 ? 1 : -1;
    st.anim = true;
    st.animStart = now;
    st.animT = 0.0f;
    st.queuedDir = 0;
    SaveUserInt(kPageKeys[ci], nextPage);

    SyncAnimTimers();
    Render();
}

void StartCellFlip(int ci, int dir) {
    if (ci < 0 || ci >= C_COUNT) return;
    int n = ActivePageCount();
    int curIdx = IndexOfPage(g_stack[ci].page);
    if (curIdx < 0) curIdx = 0;
    int nextIdx = ((curIdx + dir) % n + n) % n;
    StartCellFlipTo(ci, nextIdx, dir);
}

void ShowBarContextMenu(HWND hwnd, int ci) {
    HMENU menu = CreatePopupMenu();
    if (!menu) return;
    struct MenuLabels { PCWSTR display, primary, freePosition, vertical, lockPosition; };
    static constexpr MenuLabels labels[] = {
        {L"Display", L"Primary", L"Free positioning", L"Vertical mode", L"Lock position"},
        {L"Ekran", L"Ana ekran", L"Serbest konumlandırma", L"Dikey mod", L"Konumu kilitle"},
        {L"Bildschirm", L"Hauptbildschirm", L"Freie Positionierung", L"Vertikaler Modus", L"Position sperren"},
        {L"Écran", L"Écran principal", L"Positionnement libre", L"Mode vertical", L"Verrouiller la position"},
        {L"Pantalla", L"Pantalla principal", L"Posicionamiento libre", L"Modo vertical", L"Bloquear posición"},
        {L"Schermo", L"Schermo principale", L"Posizionamento libero", L"Modalità verticale", L"Blocca posizione"},
        {L"Tela", L"Tela principal", L"Posicionamento livre", L"Modo vertical", L"Bloquear posição"},
        {L"Beeldscherm", L"Hoofdscherm", L"Vrije positionering", L"Verticale modus", L"Positie vergrendelen"},
        {L"Ekran", L"Ekran główny", L"Swobodne pozycjonowanie", L"Tryb pionowy", L"Zablokuj pozycję"},
        {L"Экран", L"Основной экран", L"Свободное размещение", L"Вертикальный режим", L"Закрепить положение"},
        {L"ディスプレイ", L"メインディスプレイ", L"自由配置", L"縦表示", L"位置を固定"},
        {L"디스플레이", L"주 디스플레이", L"자유 배치", L"세로 모드", L"위치 잠금"},
        {L"显示器", L"主显示器", L"自由定位", L"竖向模式", L"锁定位置"},
        {L"顯示器", L"主顯示器", L"自由定位", L"垂直模式", L"鎖定位置"},
        {L"Екран", L"Основний екран", L"Вільне розміщення", L"Вертикальний режим", L"Зафіксувати положення"},
        {L"Obrazovka", L"Hlavní obrazovka", L"Volné umístění", L"Svislý režim", L"Uzamknout polohu"},
        {L"Bildskärm", L"Huvudbildskärm", L"Fri placering", L"Vertikalt läge", L"Lås position"},
        {L"Skærm", L"Primær skærm", L"Fri placering", L"Lodret tilstand", L"Lås placering"},
        {L"Skjerm", L"Hovedskjerm", L"Fri plassering", L"Vertikal modus", L"Lås plassering"},
        {L"Näyttö", L"Päänäyttö", L"Vapaa sijoittelu", L"Pystytila", L"Lukitse sijainti"},
        {L"Οθόνη", L"Κύρια οθόνη", L"Ελεύθερη τοποθέτηση", L"Κατακόρυφη λειτουργία", L"Κλείδωμα θέσης"},
        {L"Kijelző", L"Fő kijelző", L"Szabad elhelyezés", L"Függőleges mód", L"Pozíció zárolása"},
        {L"Ecran", L"Ecran principal", L"Poziționare liberă", L"Mod vertical", L"Blochează poziția"},
        {L"Layar", L"Layar utama", L"Penempatan bebas", L"Mode vertikal", L"Kunci posisi"},
        {L"Màn hình", L"Màn hình chính", L"Vị trí tự do", L"Chế độ dọc", L"Khóa vị trí"},
        {L"จอแสดงผล", L"จอแสดงผลหลัก", L"จัดตำแหน่งอิสระ", L"โหมดแนวตั้ง", L"ล็อกตำแหน่ง"},
        {L"डिस्प्ले", L"मुख्य डिस्प्ले", L"स्वतंत्र स्थिति", L"लंबवत मोड", L"स्थिति लॉक करें"},
        {L"Екран", L"Основен екран", L"Свободно позициониране", L"Вертикален режим", L"Заключване на позицията"},
    };
    static_assert(ARRAYSIZE(labels) == ARRAYSIZE(kLangs));
    const auto& ui = labels[g_lang - kLangs];
    const UINT positionFlags = g_place.locked ? MF_GRAYED : 0;
    Displays displays;
    EnumDisplayMonitors(nullptr, nullptr, CollectDisplay, (LPARAM)&displays);
    if (HMENU sub = CreatePopupMenu()) {
        HMONITOR selected = BarDisplay();
        for (size_t i = 0; i < displays.size(); ++i) {
            auto& d = displays[i];
            const RECT& r = d.rcMonitor;
            std::wstring label = d.szDevice;
            if (label.size() > 4) label.erase(0, 4);
            label += L"  (" + std::to_wstring(r.right - r.left) + L" × " +
                     std::to_wstring(r.bottom - r.top) + L")";
            if (d.dwFlags & MONITORINFOF_PRIMARY) label += std::wstring(L" · ") + ui.primary;
            bool current = MonitorFromRect(&r, MONITOR_DEFAULTTONULL) == selected;
            AppendMenuW(sub, MF_STRING | (current ? MF_CHECKED : 0), 100 + i, label.c_str());
        }
        if (displays.empty() || !AppendMenuW(menu, MF_POPUP | positionFlags, (UINT_PTR)sub, ui.display))
            DestroyMenu(sub);
    }
    AppendMenuW(menu, MF_STRING | positionFlags | (g_place.free ? MF_CHECKED : 0), 5,
                ui.freePosition);
    AppendMenuW(menu, MF_STRING | (g_place.free ? 0 : MF_GRAYED) |
                (g_place.locked ? MF_CHECKED : 0), 7, ui.lockPosition);
    AppendMenuW(menu, MF_STRING | (g_set.vertical ? MF_CHECKED : 0), 6, ui.vertical);
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, 1, g_editMode ? g_ui->doneEditing : g_ui->editWidgets);
    AppendMenuW(menu, MF_STRING | (g_locked ? MF_CHECKED : 0), 2, g_ui->lockPages);
    if (ci >= 0 && ci < C_COUNT && g_stack[ci].page == P_NOTES) {
        AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(menu, MF_STRING, 3, g_ui->newNote);
        AppendMenuW(menu, MF_STRING, 4, g_ui->openNotesFile);
    }

    POINT pt;
    GetCursorPos(&pt);
    g_barMenuOpen = true;
    SetForegroundWindow(hwnd);
    UINT cmd = TrackPopupMenuEx(menu, TPM_RIGHTBUTTON | TPM_RETURNCMD | TPM_NONOTIFY,
                                pt.x, pt.y, hwnd, nullptr);
    PostMessageW(hwnd, WM_NULL, 0, 0);
    DestroyMenu(menu);
    g_barMenuOpen = false;
    ApplyZOrder();

    if (cmd == 7 && g_place.free) {
        g_place.locked = !g_place.locked;
        SavePlacement();
        if (g_place.locked) ClearDragCache();
        else if (!g_editMode) BuildGlass();
    } else if (cmd == 6) {
        ToggleOrientation();
        if (g_editMode) g_editLastActivity = NowSec();
        Layout();
        Render();
    } else if (!g_place.locked && (cmd == 5 || (cmd >= 100 && cmd - 100 < displays.size()))) {
        if (g_editMode) ExitEditMode(false);
        if (cmd == 5) g_place.free = !g_place.free;
        else g_place.device = displays[cmd - 100].szDevice;
        SavePlacement();
        Layout();
        Render();
    } else if (cmd == 1) {
        if (g_editMode) ExitEditMode(false);
        else EnterEditMode();
    } else if (cmd == 2) {
        g_locked = !g_locked;
        SaveUserInt(L"locked", g_locked ? 1 : 0);
        if (g_editMode) g_editLastActivity = NowSec();
        Render();
    } else if (cmd == 3 && ci >= 0 && ci < C_COUNT) {
        if (g_editMode) ExitEditMode(false);
        OpenIsland(ci, 0);
    } else if (cmd == 4) {
        OpenNotesFile();
    }
}

void ApplyZOrder() {
    if (!g_hwnd) return;
    bool top = g_set.topmost || g_peek;
    SetWindowPos(g_hwnd, top ? HWND_TOPMOST : HWND_BOTTOM, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
}

// (Re)registers the "bring to front" hotkey from the settings; does nothing when it is off.
void ApplyHotkey(HWND hwnd) {
    UnregisterHotKey(hwnd, 1);
    if (!g_set.hotkeyOn) {
        g_peek = false;
        return;
    }
    if (!RegisterHotKey(hwnd, 1, g_set.hotkeyMods | MOD_NOREPEAT, g_set.hotkeyVk)) {
        Wh_Log(L"RegisterHotKey failed (error %lu): the key combination is probably used by another app",
               GetLastError());
    }
}

// Draw only the newest position. The full-resolution glass stays intact until drop.
void PaintDragPreview(const RECT& monitor) {
    if (!g_dragWallpaper || g_dragTint.size() != size_t(W)*H || !g_drag.moving ||
        monitor.right <= monitor.left || monitor.bottom <= monitor.top) return;
    if (!g_dragPlate) {
        g_dragPixels.resize(size_t(W) * H);
        g_dragPlate.reset(new Bitmap(W, H, W*4, PixelFormat32bppPARGB, (BYTE*)g_dragPixels.data()));
        Graphics init(g_dragPlate.get());
        init.SetCompositingMode(CompositingModeSourceCopy);
        init.DrawImage(g_glass.get(), 0, 0);
    }
    int w = g_dragWallpaper->GetWidth(), h = g_dragWallpaper->GetHeight();
    Rect rc(0, 0, w, h);
    BitmapData src{};
    if (g_dragWallpaper->LockBits(&rc, ImageLockModeRead, PixelFormat32bppARGB, &src) != Ok) return;

    // Fixed-point bilinear sampling. Blend the cached premultiplied tint
    // without rasterizing a path or applying a GDI+ transform on every tick.
    auto mix = [](UINT a, UINT b, UINT t) {
        constexpr UINT rb = 0x00ff00ff, green = 0x0000ff00;
        return ((((a & rb)*(256-t) + (b & rb)*t) >> 8) & rb) |
               ((((a & green)*(256-t) + (b & green)*t) >> 8) & green);
    };
    int mw = monitor.right - monitor.left, mh = monitor.bottom - monitor.top;
    int ox = g_drag.preview.x - monitor.left, oy = g_drag.preview.y - monitor.top;
    std::vector<int> cols(W);
    for (int x = 0; x < W; ++x)
        cols[x] = std::clamp(MulDiv(2*(ox+x)+1, w*128, mw)-128, 0, (w-1)*256);
    for (int y = 0; y < H; ++y) {
        int v = std::clamp(MulDiv(2*(oy+y)+1, h*128, mh)-128, 0, (h-1)*256);
        int sy = v >> 8;
        auto a = (const UINT*)((BYTE*)src.Scan0 + sy * src.Stride);
        auto b = sy+1 < h ? a + src.Stride/4 : a;
        for (int x = 0; x < W; ++x) {
            size_t i = size_t(y)*W + x;
            UINT tint = g_dragTint[i];
            if (tint == 0xffffffffu) continue;
            int u = cols[x], l = u >> 8, r = (std::min)(w-1, l+1);
            UINT bg = mix(mix(a[l], a[r], u&255), mix(b[l], b[r], u&255), v&255);
            g_dragPixels[i] = 0xff000000u | ((tint & 0xffffff) + mix(bg, 0, tint >> 24));
        }
    }
    g_dragWallpaper->UnlockBits(&src);
    Render();
}

void EndDragPreview(HWND hwnd) {
    KillTimer(hwnd, 3);
    g_dragPlate.reset();
    g_drag.nextPaint = g_drag.paintCost = 0;
    g_drag.dirty = false;
}

// A rolling deadline avoids rounding 16.67 ms up to two 16 ms timer ticks.
// Pointer events drive the animation. The timer also paints the last move
// when the pointer stops before the next deadline.
void UpdateDragPreview() {
    if (!g_drag.moving || !g_drag.dirty || !g_dragWallpaper) return;
    double now = NowSec();
    if (now + 0.001 < g_drag.nextPaint) return;  // tolerate 1 ms of input jitter
    g_drag.dirty = false;
    MONITORINFO mi = {};
    mi.cbSize = sizeof(mi);
    POINT grab = {g_drag.preview.x + LONG(g_drag.grabX * W),
                  g_drag.preview.y + LONG(g_drag.grabY * H)};
    if (!GetMonitorInfoW(MonitorFromPoint(grab, MONITOR_DEFAULTTONEAREST), &mi)) return;
    PaintDragPreview(mi.rcMonitor);
    double cost = NowSec() - now;
    g_drag.paintCost += (cost - g_drag.paintCost) * 0.2;
    // Target 60 Hz and back off when painting takes over ~22% of a core.
    double interval = std::clamp(g_drag.paintCost * 4.5, 1.0 / 60.0, 0.150);
    double due = g_drag.nextPaint + interval;
    g_drag.nextPaint = due < now + interval * 0.5 ? now + interval : due;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_TIMER: {
            if (wp == 3) {
                UpdateDragPreview();
                return 0;
            }
            if (wp == 1) {
                static int ticks = 0;
                bool dirty = g_dirty;
                g_dirty = false;
                SYSTEMTIME lt;
                GetLocalTime(&lt);
                if (lt.wSecond != g_lastSec) {
                    g_lastSec = lt.wSecond;
                    dirty = true;
                }
                ticks++;
                if (MediaTick()) dirty = true;
                if (WxTick()) dirty = true;
                if (ticks % 5 == 0 && CheckWallpaper()) dirty = true;  // about every 0.5 s
                if (ticks % 20 == 0 && NotesFileChangedOnDisk()) {     // about every 2 s
                    if (IsIslandEditing()) {
                        g_notesReloadPending = true;
                    } else {
                        ReloadNotesPreservingUiState();
                        dirty = true;
                    }
                }
                if (g_editMode && (NowSec() - g_editLastActivity >= 60.0)) {
                    ExitEditMode(false);
                    dirty = false;  // ExitEditMode already rendered
                }
                if (ticks % 40 == 0 && (IsIconic(hwnd) || !IsWindowVisible(hwnd))) {
                    ShowWindow(hwnd, SW_SHOWNOACTIVATE);
                    ApplyZOrder();
                }
                if (dirty) Render();
            } else if (wp == 2) {
                if (AnyStackAnim()) DwmFlush();
                double now = NowSec();
                for (int i = 0; i < C_COUNT; i++) {
                    CellStack& st = g_stack[i];
                    if (!st.anim) continue;
                    float t = (float)((now - st.animStart) / kFlipSec);
                    if (st.queuedDir != 0 && t >= 0.42f) {
                        int qd = st.queuedDir;
                        st.queuedDir = 0;
                        st.animT = std::clamp(t, 0.0f, 1.0f);
                        StartCellFlip(i, qd);
                        continue;
                    }
                    if (t >= 1.0f) {
                        st.anim = false;
                        st.animT = 1.0f;
                        st.outCache.Reset();
                        st.inCache.Reset();
                        if (st.queuedDir != 0) {
                            int qd = st.queuedDir;
                            st.queuedDir = 0;
                            StartCellFlip(i, qd);
                        }
                    } else {
                        st.animT = t;
                    }
                }
                SyncAnimTimers();
                Render();
            }
            return 0;
        }
        case WM_MOUSEWHEEL: {
            if (g_drag.pending || (g_locked && !g_editMode)) return 0;
            POINT pt = {(short)LOWORD(lp), (short)HIWORD(lp)};
            ScreenToClient(hwnd, &pt);
            int ci = CellAt((float)pt.x, (float)pt.y);
            if (ci < 0) return 0;
            if (g_editMode) g_editLastActivity = NowSec();
            int delta = GET_WHEEL_DELTA_WPARAM(wp);
            if ((delta > 0 && g_stack[ci].wheelAccum < 0) ||
                (delta < 0 && g_stack[ci].wheelAccum > 0)) {
                g_stack[ci].wheelAccum = 0;
            }
            g_stack[ci].wheelAccum += delta;
            int dir = 0;
            if (g_stack[ci].wheelAccum <= -WHEEL_DELTA) {
                g_stack[ci].wheelAccum = 0;
                dir = +1;  // wheel down = next page
            } else if (g_stack[ci].wheelAccum >= WHEEL_DELTA) {
                g_stack[ci].wheelAccum = 0;
                dir = -1;  // wheel up = previous page
            }
            if (dir != 0) {
                CellStack& st = g_stack[ci];
                if (st.anim) {
                    if (st.animT >= 0.42f) StartCellFlip(ci, dir);
                    else st.queuedDir = dir;  // queue at most one flip
                } else {
                    StartCellFlip(ci, dir);
                }
            }
            return 0;
        }
        case WM_MOUSEMOVE: {
            if (g_drag.pending) {
                POINT pt;
                if (!GetCursorPos(&pt)) return 0;
                LONG dx = pt.x - g_drag.start.x, dy = pt.y - g_drag.start.y;
                if (!g_drag.moving && std::abs(dx) < GetSystemMetrics(SM_CXDRAG) &&
                    std::abs(dy) < GetSystemMetrics(SM_CYDRAG)) return 0;
                if (g_drag.moving && g_drag.preview.x == g_winX + dx &&
                    g_drag.preview.y == g_winY + dy) return 0;
                if (!g_drag.moving && g_dragWallpaper) SetTimer(hwnd, 3, 16, nullptr);
                g_drag.dirty = true;
                g_drag.moving = true;
                g_drag.preview = {g_winX + dx, g_winY + dy};
                SetWindowPos(hwnd, nullptr, g_drag.preview.x, g_drag.preview.y, 0, 0,
                             SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
                UpdateDragPreview();
                return 0;
            }
            float mx = (float)(short)LOWORD(lp), my = (float)(short)HIWORD(lp);
            if (!g_tracking) {
                TRACKMOUSEEVENT te = {sizeof(te), TME_LEAVE, hwnd, 0};
                TrackMouseEvent(&te);
                g_tracking = true;
            }
            bool redraw = false;
            if (g_editMode) {
                g_editLastActivity = NowSec();
                RectF cap, doneBtn, lockBtn;
                EditControlsLayout(cap, doneBtn, lockBtn);
                bool hd = doneBtn.Contains(mx, my);
                bool hl = lockBtn.Contains(mx, my);
                DotHit dh = (hd || hl) ? DotHit{} : EditDotAt(mx, my);
                if (hd != g_hoverDoneBtn || hl != g_hoverLockBtn ||
                    dh.cell != g_hoverDotCell || dh.idx != g_hoverDotIdx) {
                    g_hoverDoneBtn = hd;
                    g_hoverLockBtn = hl;
                    g_hoverDotCell = dh.cell;
                    g_hoverDotIdx = dh.idx;
                    redraw = true;
                }
                if (redraw) Render();
                return 0;
            }
            BtnHit bh = BtnAt(mx, my);
            int hp = g_scrubCell >= 0 ? g_scrubCell : ProgressCellAt(mx, my);
            NotesBarHit nh = NotesItemAt(mx, my);
            if (bh.cell != g_hoverCell || bh.btn != g_hoverBtn) {
                g_hoverCell = bh.cell;
                g_hoverBtn = bh.btn;
                redraw = true;
            }
            if (hp != g_hoverProgCell) {
                g_hoverProgCell = hp;
                redraw = true;
            }
            if (nh.cell != g_hoverNotesCell || nh.item != g_hoverNotesItem) {
                g_hoverNotesCell = nh.cell;
                g_hoverNotesItem = nh.item;
                redraw = true;
            }
            if (g_scrubCell >= 0) {
                g_scrubFrac = ProgressFrac(g_scrubCell, mx);
                redraw = true;
            }
            if (redraw) Render();
            return 0;
        }
        case WM_MOUSELEAVE:
            g_tracking = false;
            if (g_editMode) {
                if (g_hoverDoneBtn || g_hoverLockBtn || g_hoverDotCell != -1) {
                    g_hoverDoneBtn = false;
                    g_hoverLockBtn = false;
                    g_hoverDotCell = -1;
                    g_hoverDotIdx = -1;
                    Render();
                }
                return 0;
            }
            if (g_hoverBtn != -1 || g_hoverNotesCell != -1 ||
                (g_hoverProgCell != -1 && g_scrubCell < 0)) {
                g_hoverCell = -1;
                g_hoverBtn = -1;
                g_hoverNotesCell = -1;
                g_hoverNotesItem = -1;
                if (g_scrubCell < 0) g_hoverProgCell = -1;
                Render();
            }
            return 0;
        case WM_SETCURSOR: {
            POINT pt;
            GetCursorPos(&pt);
            ScreenToClient(hwnd, &pt);
            float cx = (float)pt.x, cy = (float)pt.y;
            bool hand = false;
            if (g_editMode) {
                RectF cap, doneBtn, lockBtn;
                EditControlsLayout(cap, doneBtn, lockBtn);
                hand = doneBtn.Contains(cx, cy) || lockBtn.Contains(cx, cy) ||
                       EditDotAt(cx, cy).cell >= 0;
            } else {
                hand = BtnAt(cx, cy).btn >= 0 || g_scrubCell >= 0 ||
                       ProgressCellAt(cx, cy) >= 0 || NotesItemAt(cx, cy).cell >= 0;
            }
            SetCursor(LoadCursorW(nullptr, hand ? IDC_HAND : IDC_ARROW));
            return TRUE;
        }
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_RBUTTONUP: {
            float rx = (float)(short)LOWORD(lp), ry = (float)(short)HIWORD(lp);
            if (g_drag.pending || !g_bar.Contains(rx, ry)) return 0;
            if (g_editMode) g_editLastActivity = NowSec();
            ShowBarContextMenu(hwnd, CellAt(rx, ry));
            return 0;
        }
        case WM_LBUTTONDOWN: {
            float dx = (float)(short)LOWORD(lp), dy = (float)(short)HIWORD(lp);
            if (g_editMode) {
                g_editLastActivity = NowSec();
                RectF cap, doneBtn, lockBtn;
                EditControlsLayout(cap, doneBtn, lockBtn);
                if (doneBtn.Contains(dx, dy)) {
                    g_pressDoneBtn = true;
                    SetCapture(hwnd);
                    Render();
                    return 0;
                }
                if (lockBtn.Contains(dx, dy)) {
                    g_pressLockBtn = true;
                    SetCapture(hwnd);
                    Render();
                    return 0;
                }
                DotHit dh = EditDotAt(dx, dy);
                if (dh.cell >= 0) {
                    int curIdx = IndexOfPage(g_stack[dh.cell].page);
                    if (curIdx < 0) curIdx = 0;
                    if (dh.idx != curIdx) {
                        StartCellFlipTo(dh.cell, dh.idx, dh.idx > curIdx ? +1 : -1);
                    }
                }
                return 0;
            }
            int pc = ProgressCellAt(dx, dy);
            if (pc >= 0) {  // progress bar: click or drag to seek
                g_scrubCell = pc;
                g_hoverProgCell = pc;
                g_scrubFrac = ProgressFrac(pc, dx);
                SetCapture(hwnd);
                Render();
                return 0;
            }
            BtnHit bh = BtnAt(dx, dy);
            if (bh.btn >= 0) {
                g_pressCell = bh.cell;
                g_pressBtn = bh.btn;
                SetCapture(hwnd);
                Render();  // pressed look right away
                return 0;
            }
            NotesBarHit nh = NotesItemAt(dx, dy);
            if (nh.cell >= 0) {
                g_pressNotesCell = nh.cell;
                g_pressNotesItem = nh.item;
                SetCapture(hwnd);
            } else if (g_place.CanDrag() && g_bar.Contains(dx, dy) && GetCursorPos(&g_drag.start)) {
                SetCapture(hwnd);
                g_drag.pending = GetCapture() == hwnd;
                g_drag.grabX = dx / W;
                g_drag.grabY = dy / H;
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            if (g_drag.pending) {
                bool moved = g_drag.moving;
                EndDragPreview(hwnd);
                g_drag.pending = g_drag.moving = false;
                ReleaseCapture();
                if (moved) {
                    POINT pt;
                    MONITORINFOEXW mi{};
                    mi.cbSize = sizeof(mi);
                    if (GetCursorPos(&pt) &&
                        GetMonitorInfoW(MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST), &mi)) {
                        g_place.device = mi.szDevice;
                        Layout(&pt);
                        SavePlacement();
                    }
                    Render();
                }
                return 0;
            }
            float ux = (float)(short)LOWORD(lp), uy = (float)(short)HIWORD(lp);
            if (g_editMode) {
                g_editLastActivity = NowSec();
                RectF cap, doneBtn, lockBtn;
                EditControlsLayout(cap, doneBtn, lockBtn);
                if (g_pressDoneBtn) {
                    g_pressDoneBtn = false;
                    ReleaseCapture();
                    if (doneBtn.Contains(ux, uy)) ExitEditMode(true);  // Done leaves edit mode & locks
                    else Render();
                    return 0;
                }
                if (g_pressLockBtn) {
                    g_pressLockBtn = false;
                    ReleaseCapture();
                    if (lockBtn.Contains(ux, uy)) {
                        g_locked = !g_locked;
                        SaveUserInt(L"locked", g_locked ? 1 : 0);
                    }
                    Render();
                    return 0;
                }
                return 0;
            }
            if (g_scrubCell >= 0) {
                int sc = g_scrubCell;
                g_scrubCell = -1;
                ReleaseCapture();
                SeekFrac(ProgressFrac(sc, ux));
                g_hoverProgCell = ProgressCellAt(ux, uy);
                Render();
                return 0;
            }
            if (g_pressNotesCell >= 0) {
                int pn = g_pressNotesCell;
                int pi = g_pressNotesItem;
                g_pressNotesCell = -1;
                g_pressNotesItem = -1;
                ReleaseCapture();
                NotesBarHit nh = NotesItemAt(ux, uy);
                if (nh.cell == pn) {
                    if (g_islHwnd && g_islState != ISL_CLOSING && g_islCell == pn &&
                        nh.noteId == 0 && pi == nh.item) {
                        CloseIsland(true);
                    } else {
                        OpenIsland(pn, nh.noteId);
                    }
                }
                return 0;
            }
            int pressedCell = g_pressCell, pressedBtn = g_pressBtn;
            if (pressedBtn >= 0) {
                g_pressCell = -1;
                g_pressBtn = -1;
                ReleaseCapture();
            }
            BtnHit bh = BtnAt(ux, uy);
            if (bh.btn >= 0 && bh.cell == pressedCell && bh.btn == pressedBtn) ClickButton(bh.btn);
            Render();
            return 0;
        }
        case WM_CAPTURECHANGED: {
            bool redraw = false;
            if (g_drag.pending) {
                redraw = g_drag.moving;
                EndDragPreview(hwnd);
                g_drag = {};
            }
            if (g_scrubCell >= 0) {  // capture taken away while dragging: drop the drag, no seek
                g_scrubCell = -1;
                redraw = true;
            }
            if (g_pressBtn >= 0) {
                g_pressCell = -1;
                g_pressBtn = -1;
                redraw = true;
            }
            if (g_pressNotesCell >= 0) {
                g_pressNotesCell = -1;
                g_pressNotesItem = -1;
            }
            if (g_pressDoneBtn || g_pressLockBtn) {
                g_pressDoneBtn = false;
                g_pressLockBtn = false;
                redraw = true;
            }
            if (redraw) Render();
            return 0;
        }
        case WM_KILLFOCUS:
        case WM_ACTIVATE:
            if (!g_barMenuOpen) ApplyZOrder();
            return 0;
        case WM_HOTKEY:
            g_peek = !g_peek;
            ApplyZOrder();
            return 0;
        case WM_SETTINGCHANGE:
            // The wallpaper message may arrive before the file is written, so the plate is not
            // rebuilt here; the timer's signature check (CheckWallpaper) refreshes it.
            if (wp == SPI_SETWORKAREA) {
                if (g_drag.pending) ReleaseCapture();
                Layout();
                SetWindowPos(hwnd, nullptr, g_winX, g_winY, W, H, SWP_NOZORDER | SWP_NOACTIVATE);
                Render();
            }
            return 0;
        case WM_DPICHANGED:
            if (g_drag.pending || LOWORD(wp) == g_barDpi) return 0;
            [[fallthrough]];
        case WM_DISPLAYCHANGE:
            if (g_drag.pending) ReleaseCapture();
            Layout();
            Render();
            return 0;
        case WM_APP + 1:  // settings changed
            if (g_drag.pending) ReleaseCapture();
            LoadSettings();
            ApplyOrientationOverride();
            SyncPagesAfterSettings();
            if (g_cmdEvt) SetEvent(g_cmdEvt);  // media thread re-reads at once (browser setting)
            ApplyHotkey(hwnd);
            Layout();
            ApplyZOrder();
            Render();
            return 0;
        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            DestroyIslandNow(false);
            KillTimer(hwnd, 1);
            KillTimer(hwnd, 2);
            g_barTimer2Ms = 0;
            SetHiResPeriod(false);
            UnregisterHotKey(hwnd, 1);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

DWORD WINAPI UiThread(LPVOID) {
    // The scale is read per monitor in Layout(), so this thread must be per-monitor DPI
    // aware; otherwise Windows would virtualize the coordinates and scale the bar.
    if (HMODULE user32 = GetModuleHandleW(L"user32.dll")) {
        using SetThreadDpiAwarenessContext_t = DPI_AWARENESS_CONTEXT(WINAPI*)(DPI_AWARENESS_CONTEXT);
        auto setContext = (SetThreadDpiAwarenessContext_t)GetProcAddress(
            user32, "SetThreadDpiAwarenessContext");
        if (setContext) setContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    }
    InitDarkMenus();

    GdiplusStartupInput in;
    if (GdiplusStartup(&g_gdiTok, &in, nullptr) != Ok) return 1;

    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = (HINSTANCE)&__ImageBase;
    wc.lpszClassName = L"GlassWidgetBar";
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    if (!RegisterClassW(&wc)) {
        Wh_Log(L"RegisterClassW failed: %lu", GetLastError());
        GdiplusShutdown(g_gdiTok);
        return 1;
    }

    WNDCLASSW iwc = {};
    iwc.style = CS_DBLCLKS;
    iwc.lpfnWndProc = IslandWndProc;
    iwc.hInstance = (HINSTANCE)&__ImageBase;
    iwc.lpszClassName = L"GlassWidgetBarIsland";
    iwc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    bool islClassOk = RegisterClassW(&iwc) != 0;
    if (!islClassOk) Wh_Log(L"RegisterClassW(Island) failed: %lu", GetLastError());

    WNDCLASSW ewc = {};
    ewc.lpfnWndProc = EditHostWndProc;
    ewc.hInstance = (HINSTANCE)&__ImageBase;
    ewc.lpszClassName = L"GlassWidgetBarEditHost";
    ewc.hCursor = LoadCursorW(nullptr, IDC_IBEAM);
    bool editHostClassOk = RegisterClassW(&ewc) != 0;
    if (!editHostClassOk) Wh_Log(L"RegisterClassW(EditHost) failed: %lu", GetLastError());

    LoadSettings();
    ApplyOrientationOverride();
    LoadPlacement();
    InitPages();
    LoadNotes();
    Layout();
    MediaTick();

    HWND hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW, wc.lpszClassName,
                                L"Glass Widget Bar", WS_POPUP, g_winX, g_winY, W, H,
                                nullptr, nullptr, wc.hInstance, nullptr);
    if (hwnd) {
        g_hwnd = hwnd;
        if (g_uiReady) SetEvent(g_uiReady);
        Render();
        ShowWindow(hwnd, SW_SHOWNOACTIVATE);
        ApplyZOrder();
        Render();
        SetTimer(hwnd, 1, 100, nullptr);
        ApplyHotkey(hwnd);

        MSG m;
        while (GetMessageW(&m, nullptr, 0, 0) > 0) {
            TranslateMessage(&m);
            DispatchMessageW(&m);
        }
    }
    DestroyIslandNow(false);
    SetHiResPeriod(false);
    g_hwnd = nullptr;
    g_frame.reset();
    g_glass.reset();
    ClearDragCache();
    g_artBmp.reset();
    for (int i = 0; i < C_COUNT; i++) {
        g_stack[i].outCache.Reset();
        g_stack[i].inCache.Reset();
    }
    fNum.reset(); fTitle.reset(); fLabel.reset(); fSmall.reset(); fSmallB.reset();
    fTiny.reset(); fNumeral.reset(); fSym.reset(); fTemp.reset(); fNotesHead.reset();
    if (g_memDC) {
        SelectObject(g_memDC, g_oldBmp);
        DeleteObject(g_dib);
        DeleteDC(g_memDC);
        g_memDC = nullptr;
    }
    if (editHostClassOk) UnregisterClassW(ewc.lpszClassName, ewc.hInstance);
    if (islClassOk) UnregisterClassW(iwc.lpszClassName, iwc.hInstance);
    UnregisterClassW(wc.lpszClassName, wc.hInstance);
    GdiplusShutdown(g_gdiTok);
    return 0;
}

}  // namespace

BOOL WhTool_ModInit() {
    g_stopEvt = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_cmdEvt = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_wxEvt = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_uiReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvt || !g_cmdEvt || !g_wxEvt || !g_uiReady) {
        Wh_Log(L"CreateEventW failed: %lu", GetLastError());
        if (g_stopEvt) CloseHandle(g_stopEvt);
        if (g_cmdEvt) CloseHandle(g_cmdEvt);
        if (g_wxEvt) CloseHandle(g_wxEvt);
        if (g_uiReady) CloseHandle(g_uiReady);
        g_stopEvt = g_cmdEvt = g_wxEvt = g_uiReady = nullptr;
        return FALSE;
    }
    g_mediaThread = CreateThread(nullptr, 0, MediaThread, nullptr, 0, nullptr);
    g_wxThread = CreateThread(nullptr, 0, WeatherThread, nullptr, 0, nullptr);
    g_thread = CreateThread(nullptr, 0, UiThread, nullptr, 0, nullptr);
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    if (g_hwnd) PostMessageW(g_hwnd, WM_APP + 1, 0, 0);
}

void WhTool_ModUninit() {
    if (g_stopEvt) SetEvent(g_stopEvt);
    if (g_thread) {
        // Wait until the window exists, or until the thread has ended on its own
        // (startup failure); only then is it safe to ask it to close.
        HANDLE waits[] = {g_uiReady, g_thread};
        WaitForMultipleObjects(2, waits, FALSE, INFINITE);
        if (HWND hwnd = g_hwnd) PostMessageW(hwnd, WM_CLOSE, 0, 0);
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_mediaThread) {
        // The blocking WinRT calls in the thread have a time limit, so this ends.
        WaitForSingleObject(g_mediaThread, INFINITE);
        CloseHandle(g_mediaThread);
        g_mediaThread = nullptr;
    }
    if (g_wxThread) {
        // Network calls have time limits, so this ends too.
        WaitForSingleObject(g_wxThread, INFINITE);
        CloseHandle(g_wxThread);
        g_wxThread = nullptr;
    }
    if (g_wxEvt) {
        CloseHandle(g_wxEvt);
        g_wxEvt = nullptr;
    }
    if (g_stopEvt) {
        CloseHandle(g_stopEvt);
        g_stopEvt = nullptr;
    }
    if (g_cmdEvt) {
        CloseHandle(g_cmdEvt);
        g_cmdEvt = nullptr;
    }
    if (g_uiReady) {
        CloseHandle(g_uiReady);
        g_uiReady = nullptr;
    }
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
