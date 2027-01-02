// ==WindhawkMod==
// @id              lumen-dock
// @name            Lumen Dock
// @description     Swap the Windows taskbar for a light, floating dock with your apps, music, quick controls and messages in one place.
// @description:pt  Troca a barra de tarefas do Windows por uma dock flutuante e leve, com as tuas apps, a música, os controlos rápidos e as mensagens num só sítio.
// @version         0.2.0
// @author          strikerRx
// @github          https://github.com/JohnnyCSilva
// @include         explorer.exe
// @include         windhawk.exe
// @compilerOptions -ld2d1 -ldwrite -ldwmapi -lshell32 -lole32 -loleaut32 -lgdi32 -luser32 -lwindowscodecs -luuid -lruntimeobject -ladvapi32 -lwbemuuid -lwlanapi -ldxva2 -lpowrprof -lwinhttp -liphlpapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Lumen

Lumen brings widgets to the Windows taskbar: a new look for the bar, organised your way. Music, the weather, system controls, a clock and a calendar sit right next to your apps, and you decide what shows, where it goes and how it looks. Drawn natively with Direct2D, and idle when nothing changes.

![Customize the widgets](https://i.imgur.com/vjWWji6.png)

## Make it yours

- **Choose and arrange the widgets.** Right-click any widget on the dock to open Customize: the widgets in a grid with their icons, a click to show or hide each. While it is open the widgets on the dock jiggle, and you drag them right there into the order you like. Pick the Command Center's buttons, their order and where the power button goes, and show the battery as its percentage instead of its icon.
- **Place the bar your way.** A floating dock or a full-width bar. With full width, put the apps and widgets in the centre, on the left, on the right, or the apps on the left and the widgets on the right. Without it, keep one bar, split it into two cards (the apps and the widgets) or give each widget its own card.
- **Your apps, your way.** Light up the tile, grow the icon or do nothing under the pointer; mark open apps with dots (one per window), a bar or nothing; keep or drop the line between pinned and open apps.
- **Six themes:** dark, light, glass dark, glass clear, and light or dark without a background. Plus an accent colour, and the size, padding, spacing, distance from the edge and corner radius.
- **A style for each widget:** a digital or flip clock, with a seconds ring and the day; a normal, compact or mini music player, tinted with the album colour; a large or mini weather tile, with a round or square range on the mini, with or without the sky behind it, in °C or °F.
- **Auto-hide** always, always but shown on the desktop, or only behind maximised windows, with a reveal hotkey (Ctrl+Alt+D by default). Every monitor or just one, and the bar's space kept free for windows or not.

## The widgets

- **Keep the music close.** Pick a normal, compact or mini player, or click the cover for full playback controls.
- **The weather (off by default).** Turn it on in Customize and type your city once in the settings. The mini shows today's low to high on a round or square line round the icon, with a dot at the temperature now; a click shows now and the next days.
- **Stay in control.** Change volume and brightness, switch audio outputs, check Wi-Fi, Bluetooth and battery from the Command Center (Wi-Fi, Bluetooth, Quiet, Screen on, Screenshot, Settings, Task Manager, File Explorer, and the Ethernet cable on PCs with one: with both connected, the Wi-Fi network shows as a backup). Volume and brightness keys show only Lumen's indicator, never two at once.
- **The time, your way.** A digital or flip clock, with a ring for the seconds.
- **Today at a glance (off by default).** Turn on the calendar widget in Customize and paste your calendar's iCal link (Google, Outlook or iCloud): it shows the day and the next event of today with a countdown, and a click opens the same popup as the clock: the time, one month or two side by side (Calendar › Months in the popup), with a dot on the days with events, and the events to come.
- **A timer (off by default).** A small watch face: a ring empties round the time left; the panel shows a big dial and when it ends. Click it for quick lengths, a minute more or less, pause and stop; at the end it rings, the dock comes up and the tile pulses red until you click it.
- **See who's writing.** New messages appear above the dock in Lumen's own banners. Hover to open the app or clear the notification. When you bring an app to the front, its notifications are cleared from the Windows notification center too, as if you had read them.
- **Switch windows.** Hover over a running app to see live previews of its windows, then click one to bring it forward, even when minimized. Each dot is a window; the active one becomes a short bar.
- **Right-click, the Lumen way.** App menus match the dock's style and work with the keyboard too. Pin and unpin apps from there.
- **Hidden icons, without the taskbar.** Open background apps from a tidy grid. Right-click an icon for the app's own menu, with Exit and everything else, just like the Windows tray. For apps that added their icon before Lumen was turned on, the app's own menu works once the app updates its icon or after Explorer restarts; until then Lumen shows its own menu.

More widgets are on the way, such as system performance widgets, and suggestions are always welcome.

## Screenshots

### Themes

| Dark | Light | Glass, dark |
|:-:|:-:|:-:|
| ![Dark](https://i.imgur.com/0s7A5L8.png) | ![Light](https://i.imgur.com/QMMrJ2X.png) | ![Glass, dark](https://i.imgur.com/Udvd0dE.png) |
| **Glass, clear** | **No background, light** | **No background, dark** |
| ![Glass, clear](https://i.imgur.com/3GNdX1D.png) | ![No background, light](https://i.imgur.com/5ZCPu1a.png) | ![No background, dark](https://i.imgur.com/H1RvIv8.png) |

### Music

| Popup | Normal | Compact | Mini |
|:-:|:-:|:-:|:-:|
| ![Music popup](https://i.imgur.com/Oo3N2AY.png) | ![Normal player](https://i.imgur.com/32qAIvU.png) | ![Compact player](https://i.imgur.com/62s8i0v.png) | ![Mini player](https://i.imgur.com/rpCRhmo.png) |

### Weather

| Popup | Large | Large, with the sky |
|:-:|:-:|:-:|
| ![Weather popup](https://i.imgur.com/Bup8oYZ.png) | ![Large weather](https://i.imgur.com/nlvcOS5.png) | ![Large weather with the sky](https://i.imgur.com/YI6f19O.png) |
| **Mini** | **Mini, round, with the sky** | |
| ![Mini weather](https://i.imgur.com/K4uweku.png) | ![Mini weather, round, with the sky](https://i.imgur.com/0vOTvRq.png) | |

### Command Center

| Popup | Widget |
|:-:|:-:|
| ![Command Center](https://i.imgur.com/TvYi8RB.png) | ![Controls widget](https://i.imgur.com/9EC4DNj.png) |

### Clock and calendar

| Flip clock | Digital clock | Calendar popup | Calendar widget |
|:-:|:-:|:-:|:-:|
| ![Flip clock](https://i.imgur.com/Egf07Cj.png) | ![Digital clock](https://i.imgur.com/gi7J0jH.png) | ![Calendar popup](https://i.imgur.com/TPG8dkJ.png) | ![Calendar widget](https://i.imgur.com/13wuNeU.png) |

### Other ways to set up the bar

![The bar in another layout](https://i.imgur.com/jtVVEkl.png)

![The bar in another layout](https://i.imgur.com/vuk0x0x.png)

![The bar in another layout](https://i.imgur.com/ExbLNIr.png)

## How it works

The Windows taskbar stays out of sight, even when the Start menu opens, and comes back as soon as you turn the mod off. Lumen does not change your taskbar settings: while it runs, Explorer is told the taskbar auto-hides so the space is free. If that hook cannot be set up, the taskbar is still hidden but maximized windows keep clear of its old strip. Disable other taskbar replacements before enabling Lumen.

The dock runs in its own Windhawk tool process, so a problem there never affects Explorer: the taskbar simply comes back.

Lumen was inspired by Mac Island & Dock, which recreates the macOS look: an island at the top of the screen and a dock, and it can also run as a dock alone, without the island. The two overlap there: both can replace the taskbar with a floating dock and offer a clock, quick controls, notifications, media and tray icons. In Lumen the widgets sit inside the bottom bar itself, next to your apps (a clock, quick controls, music, a calendar and the weather), you choose which ones show and in what order by dragging them, and the bar has its own set of themes. If you want the macOS look or the island, use Mac Island & Dock.

## Privacy and what Lumen changes

- **Notifications.** Sender photos and banners require notification access, which you grant from the dock. Lumen reads the picture reference for displayed notifications from the local Windows notification database in read-only mode. Pictures load locally; if none is available, Lumen shows the app icon or initial.
- **WhatsApp photos (off by default).** With "Load WhatsApp contact photos from the internet" on, the photo of a notification from the official WhatsApp app is requested over HTTPS from *.whatsapp.net (the address WhatsApp put in the notification), through your system proxy, each time that notification is drawn.
- **Moving Windows banners off the screen (on by default).** With "Move Windows' banners off the screen" on, while Lumen shows a banner, the Windows banner for the same notification is moved off the screen. No setting is changed, so nothing stays behind if Lumen stops. If you prefer, turn off "Show notification banners" for each app in Settings > System > Notifications: the notifications still reach Lumen, which shows its own.
- **Calendar (off by default).** The iCal link you paste is kept in the mod's storage and never written to the log. With the calendar widget on, Lumen reads that link over HTTPS (or HTTP if the link says so), through your system proxy, following the redirects the server sends, when the dock starts, when you open the calendar or the clock's popup (they share it) and about every 30 minutes (every 5 minutes while a read keeps failing). Remove the link from the calendar panel.
- **Weather (off by default).** With the weather widget on, the city you type is sent to geocoding-api.open-meteo.com once to find its coordinates (kept in the mod's storage), and those coordinates are sent to api.open-meteo.com over HTTPS, through your system proxy, when the dock starts, when you open the weather and about every 30 minutes (every 5 minutes while a read keeps failing).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- theme: dark
  $name: Theme
  $name:pt: Tema
  $options:
  - dark: Dark
  - light: Light
  - glassDark: Glass, dark
  - glassClear: Glass, clear
  - clearLight: No background, light
  - clearDark: No background, dark
- accent: "#0a84ff"
  $name: Accent colour
- tileSize: 50
  $name: Tile height (px)
- padding: 5
  $name: Dock padding (px)
- spacing: 5
  $name: Space between widgets (px)
- distance: 10
  $name: Distance from the bottom edge (px)
- radius: 16
  $name: Corner radius (px)
- autoHide: true
  $name: Hide the dock until the mouse reaches the bottom edge
- hideMode: always
  $name: When auto-hide hides the dock
  $name:pt: Quando a ocultação automática esconde a dock
  $description: Only while auto-hide is on.
  $description:pt: Só com a ocultação automática ligada.
  $options:
  - always: Always
  - desktop: Always, but show it while the desktop is in view
  - maximized: Only while a maximised window is on its screen
  $options:pt:
  - always: Sempre
  - desktop: Sempre, mas mostrar quando se vê o ambiente de trabalho
  - maximized: Só quando há uma janela maximizada no ecrã
- fullWidth: false
  $name: Full width
  $name:pt: Largura total
  $description: The bar spans the whole screen, with the same gap at the sides as at the bottom. Apps and widgets sit where Alignment says.
  $description:pt: A barra ocupa o ecrã todo, com a mesma distância aos lados que em baixo. As apps e os widgets ficam onde disseres em Alinhamento.
- alignment: center
  $name: Alignment (full width)
  $name:pt: Alinhamento (largura total)
  $description: Where the apps and widgets sit in a full-width bar.
  $description:pt: Onde ficam as apps e os widgets na barra de largura total.
  $options:
  - center: Centre
  - left: Left
  - right: Right
  - justify: Apps on the left, widgets on the right
  $options:pt:
  - center: Ao centro
  - left: À esquerda
  - right: À direita
  - justify: Apps à esquerda, widgets à direita
- cards: one
  $name: Cards
  $name:pt: Cartões
  $description: Without full width, the bar can split into separate cards.
  $description:pt: Sem a largura total, a barra pode separar-se em vários cartões.
  $options:
  - one: One bar
  - split: Two cards, the apps and the widgets
  - each: The apps, and each widget in its own card
  $options:pt:
  - one: Uma só barra
  - split: Dois cartões, as apps e os widgets
  - each: As apps, e cada widget no seu cartão
- reserveSpace: true
  $name: Reserve the dock's space
  $description: Maximised windows stop above the dock. Only while auto-hide is off.
- allMonitors: true
  $name: Show on all screens
  $name:pt: Mostrar em todos os ecrãs
  $description: With auto-hide, only the screen under the pointer reveals the dock. Otherwise every screen shows it.
  $description:pt: Com ocultação automática, a barra só aparece no ecrã do rato. Sem ocultação, aparece em todos.
- monitor: 0
  $name: Preferred screen
  $description: >-
    Used for the first dock and when showing only one dock. 0 = the main screen. 1, 2, 3... = the screen Windows calls DISPLAY1, DISPLAY2, DISPLAY3...
    (the mod's log lists them). If that screen is not connected, the dock goes to the main
    screen and comes back when it is.
- revealHotkey: Ctrl+Alt+D
  $name: Shortcut to show the dock
  $description: >-
    Shows the dock for a few seconds while auto-hide is on. Ctrl, Alt, Shift and Win plus a
    letter, a digit, F1-F24 or Space (for example Ctrl+Alt+D). Empty = no shortcut.
- showStart: true
  $name: Start button
- showRunning: true
  $name: Show open apps that are not pinned
- divider: true
  $name: Line between pinned and open apps
  $name:pt: Linha entre as fixadas e as abertas
- hoverEffect: highlight
  $name: Pointer over an app
  $name:pt: Rato por cima de uma app
  $options:
  - highlight: Light up its tile
  - grow: The icon grows a little
  - none: Nothing
  $options:pt:
  - highlight: Iluminar o fundo
  - grow: O ícone cresce um pouco
  - none: Nada
- indicator: dots
  $name: Open app marker
  $name:pt: Marca de app aberta
  $description: Dots is one per window, the active one longer. Bar is one short line under the icon.
  $description:pt: Pontos é um por janela, o da janela ativa mais comprido. Barra é uma linha curta debaixo do ícone.
  $options:
  - dots: Dots
  - bar: Bar
  - none: None
  $options:pt:
  - dots: Pontos
  - bar: Barra
  - none: Nenhuma
- pinnedApps:
  - '%WINDIR%\explorer.exe'
  - MSEdge
  $name: Pinned apps
  $name:pt: Apps fixadas
  $description: >-
    One per line, in order: an app ID from the Start menu (for example MSEdge or
    MSTeams_8wekyb3d8bbwe!MSTeams; PowerShell's Get-StartApps lists them), or the path of a
    program or shortcut (%APPDATA% and other variables work). Open apps join their pin; the
    rest appear after a thin line. You can also right-click an app in the dock to pin or unpin
    it; those changes are not shown here, and editing this list replaces them.
  $description:pt: >-
    Uma por linha, pela ordem: o ID de uma app do menu Iniciar (por exemplo MSEdge ou
    MSTeams_8wekyb3d8bbwe!MSTeams; o Get-StartApps do PowerShell lista-os), ou o caminho de um
    programa ou atalho (%APPDATA% e outras variáveis funcionam). As apps abertas juntam-se à sua
    fixação; as restantes aparecem depois de uma linha fina. Também podes afixar ou desafixar com
    o botão direito numa app da barra; essas mudanças não aparecem aqui, e editar esta lista
    substitui-as.
- animations: true
  $name: Panel animations
  $name:pt: Animações dos painéis
- showBanners: true
  $name: Message banners above the dock
  $name:pt: Avisos animados por cima da dock
  $description: New notifications slide in above the dock (needs notification access).
  $description:pt: As notificações novas aparecem por cima da dock (precisa do acesso às notificações).
- hideWindowsPopup: true
  $name: Hide Windows' volume and brightness popup
  $name:pt: Esconder o popup de volume e brilho do Windows
  $description: >-
    Only Lumen's indicator shows. Windows uses the same popup for airplane mode, the keyboard
    light, and the microphone and camera keys, so those do not show either. It stays as usual
    in full screen, with the controls widget hidden, and when Lumen is off.
  $description:pt: >-
    Só aparece o indicador da Lumen. O Windows usa o mesmo popup para o modo de avião, a luz do
    teclado e as teclas do microfone e da câmara, por isso esses também deixam de aparecer.
    Continua como sempre em ecrã inteiro, com o widget de controlos escondido e com a Lumen
    desligada.
- moveWindowsBanners: true
  $name: Move Windows' banners off the screen
  $name:pt: Tirar as faixas do Windows do ecrã
  $description: >-
    On by default. While Lumen shows a banner, the Windows banner for the same notification is
    moved off the screen. No setting is changed: the notification still reaches the notification
    center, and the next banner shows in its usual place when Lumen is off.
  $description:pt: >-
    Ligado por defeito. Enquanto a Lumen mostra um aviso, a faixa do Windows da mesma
    notificação é movida para fora do ecrã. Nenhuma definição é alterada: a notificação continua a
    chegar ao centro de notificações, e com a Lumen desligada a faixa seguinte aparece no sítio de
    sempre.
- whatsAppPhotos: false
  $name: Load WhatsApp contact photos from the internet
  $name:pt: Carregar as fotos dos contactos do WhatsApp da internet
  $description: >-
    Off by default. When on, the photo of a WhatsApp notification is requested over HTTPS from
    *.whatsapp.net (the address WhatsApp put in the notification), through the system proxy,
    each time that notification is drawn. Off: the app icon is shown instead.
  $description:pt: >-
    Desligado por defeito. Ligado, a foto de uma notificação do WhatsApp é pedida por HTTPS a
    *.whatsapp.net (o endereço que o WhatsApp pôs na notificação), pelo proxy do sistema, sempre
    que essa notificação é desenhada. Desligado: aparece o ícone da app.
- clock:
  - style: digital
    $name: Style
    $name:pt: Estilo
    $description: Flip shows each digit on its own card, always in 24 h. With the seconds ring on, the seconds get two cards instead of the ring.
    $description:pt: Flip mostra cada algarismo no seu cartão, sempre em 24 h. Com o anel de segundos ligado, os segundos ganham dois cartões em vez do anel.
    $options:
    - digital: Digital
    - flip: Flip
  - secondsRing: true
    $name: Seconds ring
  - showDay: false
    $name: Show the day
  $name: Clock
  $name:pt: Relógio
  $description: >-
    To show or hide the widgets (clock, controls, music, calendar, weather, timer) and change their
    order, right-click a widget on the dock: it opens Customize. The calendar, the weather and the
    timer start hidden.
  $description:pt: >-
    Para mostrar ou esconder os widgets (relógio, controlos, música, calendário, tempo,
    temporizador) e mudar a ordem, clica com o botão direito num widget da dock: abre o
    Personalizar. O calendário, o tempo e o temporizador começam escondidos.
- music:
  - format: normal
    $name: Format
    $name:pt: Formato
    $options:
    - normal: Normal
    - compact: Compact
    - mini: Mini
  - popupAccent: true
    $name: Tint the popup with the album colour
  - albumAccent: true
    $name: Tint the tile with the album colour
  $name: Music
- calendar:
  - months: one
    $name: Months in the popup
    $name:pt: Meses no popup
    $description: The clock's and the calendar's popup show the time, the month and the events to come. Two shows this month and the next side by side.
    $description:pt: O popup do relógio e do calendário mostra as horas, o mês e os próximos eventos. Dois mostra este mês e o seguinte lado a lado.
    $options:
    - one: One month
    - two: Two months side by side
    $options:pt:
    - one: Um mês
    - two: Dois meses lado a lado
  $name: Calendar
  $name:pt: Calendário
- weather:
  - city: ""
    $name: City
    $name:pt: Cidade
    $description: For example Lisbon, or Porto, Portugal. Looked up once on Open-Meteo.
    $description:pt: Por exemplo Lisboa, ou Porto, Portugal. Procurada uma vez no Open-Meteo.
  - format: large
    $name: Format
    $name:pt: Formato
    $options:
    - large: Large
    - mini: Mini
    $options:pt:
    - large: Grande
    - mini: Mini
  - gauge: round
    $name: Mini's range
    $name:pt: Amplitude no Mini
    $description: How the Mini shows today's low to high. Round is an arc round the icon; square is a rounded square inside the tile, like the volume and battery buttons. Both are open at the bottom, where the number sits. A dot marks the temperature now.
    $description:pt: Como o Mini mostra da mínima à máxima de hoje. Redondo é um arco à volta do ícone; quadrado é um quadrado arredondado dentro do widget, como os botões do volume e da bateria. Os dois abrem em baixo, onde fica o número. Uma bolinha marca a temperatura de agora.
    $options:
    - round: Round
    - square: Square
    $options:pt:
    - round: Redondo
    - square: Quadrado
  - background: true
    $name: Sky background
    $name:pt: Fundo com o céu
    $description: The colour of the sky behind the widget. When off, the dock's own tile.
    $description:pt: A cor do céu atrás do widget. Quando desligado, o fundo normal da dock.
  - unit: celsius
    $name: Unit
    $name:pt: Unidade
    $options:
    - celsius: Celsius
    - fahrenheit: Fahrenheit
  $name: Weather
  $name:pt: Tempo
*/
// ==/WindhawkModSettings==

// How it works
// ------------
// The same file runs in two processes:
//
// * explorer.exe (the "explorer part"): hooks ShowWindow / ShowWindowAsync /
// SetWindowPos so
//   Explorer itself can never show its taskbars while the dock is up, sets the
//   taskbar to auto-hide so it gives its space back, and puts everything back
//   when the dock goes away. It never depends on the dock: it waits on the
//   dock's process and restores the taskbar when that process ends, however it
//   ends.
// * windhawk.exe (a "tool mod" process, see the end of the file): the dock
// (window, drawing,
//   AppBar, auto-hide). Windhawk starts it and owns its lifetime. A crash there
//   only ends that process: Explorer restores its taskbar.
//
// The two talk with registered window messages: the dock says hello (wParam =
// its process id) and goodbye; Explorer's TaskbarCreated tells the dock that
// Explorer restarted.

#include <windows.h>
#include <windhawk_utils.h>
#include <shellapi.h>
#include <windowsx.h>
#include <tlhelp32.h>
#include <dwmapi.h>
#include <shlobj.h>
#include <exdisp.h>
#include <shldisp.h>
#include <shobjidl.h>
#include <propsys.h>
#include <wincodec.h>
#include <d2d1.h>
#include <dwrite_3.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <roapi.h>
#include <wbemidl.h>
#include <wlanapi.h>
// The cable's status: iphlpapi declares the interface table only after
// ws2ipdef, which needs winsock2. Windhawk includes windows.h first; MinGW's
// does not pull in the old winsock.h, so winsock2's reminder about the order
// does not apply.
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-W#warnings"
#include <winsock2.h>
#pragma clang diagnostic pop
#include <ws2ipdef.h>
#include <iphlpapi.h>
#include <winhttp.h>
#include <winrt/Windows.Data.Xml.Dom.h>
#include <powrprof.h>
#include <physicalmonitorenumerationapi.h>
#include <lowlevelmonitorconfigurationapi.h>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <deque>
#include <winrt/Windows.Devices.Radios.h>
#include <winrt/Windows.Devices.Enumeration.h>
#include <winrt/Windows.Devices.Bluetooth.h>
#include <winrt/Windows.UI.Notifications.h>
#include <winrt/Windows.UI.Notifications.Management.h>
#include <winrt/Windows.ApplicationModel.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cwchar>
#include <initializer_list>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>

// Music: Windows' media sessions (the list the media flyout shows), read with
// C++/WinRT.
#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Data.Json.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Storage.Streams.h>
// Logos of Store apps (the shell cannot draw them in a 32-bit process).
#include <winrt/Windows.Management.Deployment.h>
#include <winrt/Windows.ApplicationModel.Core.h>
// The glass themes' own blur (Windows.UI.Composition in the glass window).
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Composition.Desktop.h>
#include <windows.ui.composition.interop.h>
#include <dispatcherqueue.h>
#include <thread>

namespace {

// ---------------------------------------------------------------------------------------------
// Shared
// ---------------------------------------------------------------------------------------------

enum class Role { None, Dock, Explorer };
Role g_role = Role::None;

constexpr wchar_t kDockClass[] = L"Lumen.Dock";
constexpr wchar_t kEdgeClass[] = L"Lumen.DockEdge";
constexpr wchar_t kExplorerPartClass[] = L"Lumen.ExplorerPart";
constexpr wchar_t kMsgHello[] =
    L"Lumen.DockHello";  // dock -> explorer, wParam = dock pid
constexpr wchar_t kMsgBye[] =
    L"Lumen.DockBye";  // dock -> explorer, wParam = dock pid
// Window property on the dock: it shows its own volume/brightness indicator
// right now, so the explorer part keeps Windows' popup away. Gone with the
// dock's window, whatever ends it.
constexpr wchar_t kPropIndicator[] = L"Lumen.ShowsIndicator";
constexpr wchar_t kMsgAppBar[] =
    L"Lumen.DockAppBar";  // shell -> dock (AppBar callback)
constexpr wchar_t kExplorerStarts[] = L"explorerStarts";

// dock -> explorer (WM_COPYDATA): open a tray icon's own menu, as a right click
// on it would.
constexpr ULONG_PTR kCopyTrayMenu = 0x4C4D4E31;
struct TrayMenuRequest {
    uint64_t hwnd;  // the icon's owner window (unused when guid is set)
    UINT uid;
    GUID guid;  // GUID_NULL: the icon is known by hwnd + uid
    POINT at;   // where the menu goes, in screen pixels
};
// Sent from the 32-bit dock (Windhawk 1.7) to the 64-bit Explorer: same layout
// in both.
static_assert(sizeof(TrayMenuRequest) == 40);

struct Settings {
    int tileSize;
    int padding;
    int spacing;
    int distance;
    int radius;
    bool autoHide;
    enum HideMode {
        HideAlways,
        HideButDesktop,
        HideMaximized
    } hideMode = HideAlways;
    bool fullWidth;
    enum Align {
        AlignCenter,
        AlignLeft,
        AlignRight,
        AlignJustify
    } align = AlignCenter;  // full width
    enum Cards {
        CardsOne,
        CardsSplit,
        CardsEach
    } cards = CardsOne;  // without full width
    bool reserveSpace;
    bool allMonitors;
    bool secondsRing;
    bool showDay;
    bool flipClock;  // the clock's "Flip" style (24 h cards)
    bool animations, showBanners, hideWindowsPopup, moveWindowsBanners,
        whatsAppPhotos;
    bool albumAccent;
    bool popupAccent;
    bool hidden[6];  // clock, controls, music, calendar, weather, timer
    bool twoMonths = false;  // the clock's and calendar's popup: two months
    std::wstring weatherCity;
    enum WeatherFormat {
        WeatherLarge,
        WeatherMini
    } weatherFormat = WeatherLarge;
    bool weatherBackground = true, fahrenheit = false;
    bool weatherSquare = false;  // the Mini's range along the tile's edge
    enum Format { Normal, Compact, Mini } format;
    std::vector<int> widgets;
    std::vector<int> controls;
    COLORREF accent;
    int theme;               // theme
    int monitor;             // 0 = primary, n = \\.\DISPLAYn
    WCHAR revealHotkey[64];  // as typed in the settings; parsed by the dock
    bool showStart;
    bool showRunning;
    bool divider = true;  // a thin line between the pinned and the open apps
    enum Hover { HoverHighlight, HoverGrow, HoverNone } hover = HoverHighlight;
    enum Marker { MarkerDots, MarkerBar, MarkerNone } marker = MarkerDots;
    std::vector<std::wstring> pinnedApps;  // as typed; resolved by the dock
};

Settings g_settings{};

int ClampInt(int value, int low, int high) {
    return value < low ? low : (value > high ? high : value);
}

// "#rrggbb" (or "rrggbb") -> COLORREF; anything else keeps the fallback.
COLORREF ParseColor(PCWSTR text, COLORREF fallback) {
    if (!text) {
        return fallback;
    }
    if (*text == L'#') {
        ++text;
    }
    if (wcslen(text) != 6) {
        return fallback;
    }
    unsigned value = 0;
    for (int i = 0; i < 6; ++i) {
        wchar_t c = text[i];
        unsigned digit;
        if (c >= L'0' && c <= L'9') {
            digit = c - L'0';
        } else if (c >= L'a' && c <= L'f') {
            digit = c - L'a' + 10;
        } else if (c >= L'A' && c <= L'F') {
            digit = c - L'A' + 10;
        } else {
            return fallback;
        }
        value = value * 16 + digit;
    }
    return RGB((value >> 16) & 0xff, (value >> 8) & 0xff, value & 0xff);
}

enum ControlId {
    CenterButton,
    VolumeButton,
    BatteryButton,
    NoticesButton,
    TrayButton
};

std::vector<int> ReadOrder(PCWSTR key,
                           std::initializer_list<PCWSTR> names,
                           bool required) {
    const std::wstring input = WindhawkUtils::StringSetting::make(key).get();
    std::vector<int> order;
    auto append = [&](int id) {
        if (std::find(order.begin(), order.end(), id) == order.end())
            order.push_back(id);
    };
    constexpr PCWSTR sep = L",; \t";
    size_t pos = input.find_first_not_of(sep);
    while (pos != std::wstring::npos) {
        size_t end = input.find_first_of(sep, pos);
        auto token = input.substr(pos, end - pos);
        int i = 0;
        for (auto name : names) {
            if (!_wcsicmp(name, token.c_str()))
                append(i);
            ++i;
        }
        pos = input.find_first_not_of(sep, end);
    }
    if (required || order.empty()) {
        for (int i = 0; i < static_cast<int>(names.size()); ++i)
            append(i);
    }
    return order;
}

void LoadSettings() {
    // No longer in the settings (the editor chooses them): read so an order set
    // there before carries over into the editor's record the first time.
    g_settings.widgets = ReadOrder(
        L"widgetOrder",
        {L"clock", L"controls", L"music", L"calendar", L"weather", L"timer"},
        true);
    g_settings.controls = ReadOrder(
        L"controlOrder",
        {L"commandCenter", L"volume", L"battery", L"notifications", L"tray"},
        false);
    g_settings.tileSize = ClampInt(Wh_GetIntSetting(L"tileSize"), 24, 120);
    g_settings.padding = ClampInt(Wh_GetIntSetting(L"padding"), 0, 30);
    g_settings.spacing = ClampInt(Wh_GetIntSetting(L"spacing"), 0, 30);
    g_settings.distance = ClampInt(Wh_GetIntSetting(L"distance"), 0, 60);
    g_settings.radius = ClampInt(Wh_GetIntSetting(L"radius"), 0, 40);
    g_settings.autoHide = Wh_GetIntSetting(L"autoHide") != 0;
    {
        const auto mode = WindhawkUtils::StringSetting::make(L"hideMode");
        g_settings.hideMode =
            !_wcsicmp(mode, L"desktop")     ? Settings::HideButDesktop
            : !_wcsicmp(mode, L"maximized") ? Settings::HideMaximized
                                            : Settings::HideAlways;
    }
    g_settings.fullWidth = Wh_GetIntSetting(L"fullWidth") != 0;
    {
        const auto align = WindhawkUtils::StringSetting::make(L"alignment");
        g_settings.align = !_wcsicmp(align, L"left")    ? Settings::AlignLeft
                           : !_wcsicmp(align, L"right") ? Settings::AlignRight
                           : !_wcsicmp(align, L"justify")
                               ? Settings::AlignJustify
                               : Settings::AlignCenter;
        const auto cards = WindhawkUtils::StringSetting::make(L"cards");
        g_settings.cards = !_wcsicmp(cards, L"split")  ? Settings::CardsSplit
                           : !_wcsicmp(cards, L"each") ? Settings::CardsEach
                                                       : Settings::CardsOne;
    }
    g_settings.reserveSpace = Wh_GetIntSetting(L"reserveSpace") != 0;
    g_settings.secondsRing = Wh_GetIntSetting(L"clock.secondsRing") != 0;
    g_settings.showDay = Wh_GetIntSetting(L"clock.showDay") != 0;
    g_settings.twoMonths = !_wcsicmp(
        WindhawkUtils::StringSetting::make(L"calendar.months"), L"two");
    g_settings.flipClock =
        !_wcsicmp(WindhawkUtils::StringSetting::make(L"clock.style"), L"flip");
    g_settings.animations = Wh_GetIntSetting(L"animations") != 0;
    g_settings.showBanners = Wh_GetIntSetting(L"showBanners") != 0;
    g_settings.hideWindowsPopup = Wh_GetIntSetting(L"hideWindowsPopup") != 0;
    g_settings.moveWindowsBanners =
        Wh_GetIntSetting(L"moveWindowsBanners") != 0;
    g_settings.whatsAppPhotos = Wh_GetIntSetting(L"whatsAppPhotos") != 0;
    // Shown or hidden only in the editor (right-click a widget). These are the
    // defaults it starts from and goes back to: the calendar, the weather and
    // the timer hidden.
    for (int i = 0; i < 6; ++i)
        g_settings.hidden[i] = i >= 3;
    {
        std::wstring city =
            WindhawkUtils::StringSetting::make(L"weather.city").get();
        const size_t a = city.find_first_not_of(L" \t"),
                     b = city.find_last_not_of(L" \t");
        g_settings.weatherCity =
            a == std::wstring::npos ? L"" : city.substr(a, b - a + 1);
        const auto look = WindhawkUtils::StringSetting::make(L"weather.format");
        g_settings.weatherFormat =
            !_wcsicmp(look, L"mini") ? Settings::WeatherMini
                                     : Settings::WeatherLarge;
        g_settings.weatherSquare = !_wcsicmp(
            WindhawkUtils::StringSetting::make(L"weather.gauge"), L"square");
        g_settings.weatherBackground =
            Wh_GetIntSetting(L"weather.background") != 0;
        g_settings.fahrenheit = !_wcsicmp(
            WindhawkUtils::StringSetting::make(L"weather.unit"), L"fahrenheit");
    }
    g_settings.popupAccent = Wh_GetIntSetting(L"music.popupAccent") != 0;
    const auto format = WindhawkUtils::StringSetting::make(L"music.format");
    g_settings.format = !_wcsicmp(format, L"compact") ? Settings::Compact
                        : !_wcsicmp(format, L"mini")  ? Settings::Mini
                                                      : Settings::Normal;
    g_settings.albumAccent = Wh_GetIntSetting(L"music.albumAccent") != 0;
    g_settings.accent = ParseColor(
        WindhawkUtils::StringSetting::make(L"accent"), RGB(0x0a, 0x84, 0xff));
    const auto theme = WindhawkUtils::StringSetting::make(L"theme");
    g_settings.theme = 0;  // dark, also for anything unknown
    PCWSTR names[] = {L"dark",       L"light",      L"glassDark",
                      L"glassClear", L"clearLight", L"clearDark"};
    for (int i = 0; i < int(ARRAYSIZE(names)); ++i)
        if (!_wcsicmp(theme, names[i]))
            g_settings.theme = i;
    g_settings.allMonitors = Wh_GetIntSetting(L"allMonitors") != 0;
    g_settings.monitor = ClampInt(Wh_GetIntSetting(L"monitor"), 0, 32);
    wcsncpy_s(g_settings.revealHotkey,
              WindhawkUtils::StringSetting::make(L"revealHotkey").get(),
              _TRUNCATE);
    g_settings.showStart = Wh_GetIntSetting(L"showStart") != 0;
    g_settings.showRunning = Wh_GetIntSetting(L"showRunning") != 0;
    g_settings.divider = Wh_GetIntSetting(L"divider") != 0;
    {
        const auto hover = WindhawkUtils::StringSetting::make(L"hoverEffect");
        g_settings.hover = !_wcsicmp(hover, L"grow")   ? Settings::HoverGrow
                           : !_wcsicmp(hover, L"none") ? Settings::HoverNone
                                                       : Settings::HoverHighlight;
        const auto marker = WindhawkUtils::StringSetting::make(L"indicator");
        g_settings.marker = !_wcsicmp(marker, L"bar")    ? Settings::MarkerBar
                            : !_wcsicmp(marker, L"none") ? Settings::MarkerNone
                                                         : Settings::MarkerDots;
    }
    g_settings.pinnedApps.clear();
    for (int i = 0; i < 64; ++i) {
        const auto pin =
            WindhawkUtils::StringSetting::make(L"pinnedApps[%d]", i);
        if (*pin.get()) {
            g_settings.pinnedApps.push_back(pin.get());
        }
    }
}

// ---- Keyboard shortcut text ("Ctrl+Alt+D") ----

struct Hotkey {
    UINT modifiers = 0;  // MOD_CONTROL | MOD_ALT | MOD_SHIFT | MOD_WIN
    UINT vk = 0;
};

// Case-insensitive comparison of `len` chars of `token` with a whole word.
bool TokenIs(PCWSTR token, size_t len, PCWSTR word) {
    return wcslen(word) == len && _wcsnicmp(token, word, len) == 0;
}

// Virtual key for one key name: A-Z, 0-9, F1-F24, Space. 0 if unknown.
UINT KeyFromName(PCWSTR name, size_t len) {
    if (len == 1) {
        wchar_t c = towupper(name[0]);
        if ((c >= L'A' && c <= L'Z') || (c >= L'0' && c <= L'9')) {
            return static_cast<UINT>(
                c);  // VK_A.. and VK_0.. are the ASCII codes
        }
        return 0;
    }
    if (TokenIs(name, len, L"Space")) {
        return VK_SPACE;
    }
    if ((name[0] == L'F' || name[0] == L'f') && len <= 3) {
        int n = 0;
        for (size_t i = 1; i < len; ++i) {
            if (name[i] < L'0' || name[i] > L'9') {
                return 0;
            }
            n = n * 10 + (name[i] - L'0');
        }
        if (n >= 1 && n <= 24) {
            return VK_F1 + n - 1;
        }
    }
    return 0;
}

// Parses "Ctrl+Alt+D". At least one modifier and exactly one key; spaces around
// '+' are fine. Returns false for empty text or anything it does not understand
// (`*error` says what).
bool ParseHotkey(PCWSTR text, Hotkey* out, PCWSTR* error) {
    *out = Hotkey{};
    *error = L"empty";
    if (!text) {
        return false;
    }
    const wchar_t* p = text;
    bool any = false;
    while (*p) {
        while (*p == L' ') {
            ++p;
        }
        const wchar_t* start = p;
        while (*p && *p != L'+') {
            ++p;
        }
        const wchar_t* end = p;
        while (end > start && end[-1] == L' ') {
            --end;
        }
        size_t len = static_cast<size_t>(end - start);
        if (*p == L'+') {
            ++p;
        }
        if (len == 0) {
            continue;
        }
        any = true;
        if (TokenIs(start, len, L"Ctrl") || TokenIs(start, len, L"Control")) {
            out->modifiers |= MOD_CONTROL;
        } else if (TokenIs(start, len, L"Alt")) {
            out->modifiers |= MOD_ALT;
        } else if (TokenIs(start, len, L"Shift")) {
            out->modifiers |= MOD_SHIFT;
        } else if (TokenIs(start, len, L"Win") ||
                   TokenIs(start, len, L"Windows")) {
            out->modifiers |= MOD_WIN;
        } else {
            if (out->vk != 0) {
                *error = L"more than one key";
                return false;
            }
            out->vk = KeyFromName(start, len);
            if (out->vk == 0) {
                *error = L"unknown key name";
                return false;
            }
        }
    }
    if (!any) {
        return false;
    }
    if (out->vk == 0) {
        *error = L"no key after the modifiers";
        return false;
    }
    if (out->modifiers == 0) {
        *error = L"needs Ctrl, Alt, Shift or Win";
        return false;
    }
    return true;
}

PCWSTR ExeName(PWSTR buffer, DWORD size) {
    DWORD len = GetModuleFileNameW(nullptr, buffer, size);
    if (len == 0 || len == size) {
        return nullptr;
    }
    PCWSTR name = wcsrchr(buffer, L'\\');
    return name ? name + 1 : buffer;
}

// The DLL this mod was compiled into (window classes are registered with it).
HINSTANCE ThisModule() {
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&ThisModule), &module);
    return module;
}

// Finds a top-level window by class name. FindWindow did not see the explorer
// part's window from another process on the test machine, so this walks the
// windows and compares names.
struct ClassSearch {
    PCWSTR cls;
    HWND found;
};

BOOL CALLBACK MatchClass(HWND hwnd, LPARAM param) {
    auto* search = reinterpret_cast<ClassSearch*>(param);
    WCHAR name[64];
    if (GetClassNameW(hwnd, name, ARRAYSIZE(name)) > 0 &&
        wcscmp(name, search->cls) == 0) {
        search->found = hwnd;
        return FALSE;
    }
    return TRUE;
}

HWND FindTopLevel(PCWSTR cls) {
    ClassSearch search{cls, nullptr};
    EnumWindows(MatchClass, reinterpret_cast<LPARAM>(&search));
    return search.found;
}

// Windows 11 starts at build 22000. The builds below are the ones Lumen was
// checked on; the explorer part only uses public APIs, so other Windows 11
// builds run too, with a log line.
bool IsSupportedWindows(DWORD* buildOut) {
    using RtlGetVersionFn = LONG(WINAPI*)(PRTL_OSVERSIONINFOW);
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    if (!ntdll) {
        return false;
    }
    auto rtlGetVersion = reinterpret_cast<RtlGetVersionFn>(
        GetProcAddress(ntdll, "RtlGetVersion"));
    if (!rtlGetVersion) {
        return false;
    }
    RTL_OSVERSIONINFOW info{};
    info.dwOSVersionInfoSize = sizeof(info);
    if (rtlGetVersion(&info) != 0) {
        return false;
    }
    *buildOut = info.dwBuildNumber;
    return info.dwMajorVersion == 10 && info.dwBuildNumber >= 22000;
}

// windhawk_api.h includes <windows.h> with an older target version, so these
// two (Windows 10 1607 / 8.1 and up, always there on Windows 11) are looked up
// at run time.
UINT DpiForMonitor(HMONITOR monitor) {
    using Fn = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static Fn fn = [] {
        HMODULE shcore = LoadLibraryExW(L"shcore.dll", nullptr,
                                        LOAD_LIBRARY_SEARCH_SYSTEM32);
        return shcore ? reinterpret_cast<Fn>(
                            GetProcAddress(shcore, "GetDpiForMonitor"))
                      : nullptr;
    }();
    UINT x = 96, y = 96;
    if (!fn || FAILED(fn(monitor, 0 /* MDT_EFFECTIVE_DPI */, &x, &y)) ||
        x == 0) {
        return 96;
    }
    return x;
}

void UsePerMonitorDpiOnThisThread() {
    using Fn = HANDLE(WINAPI*)(HANDLE);
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    auto fn = user32 ? reinterpret_cast<Fn>(GetProcAddress(
                           user32, "SetThreadDpiAwarenessContext"))
                     : nullptr;
    // DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2
    if (!fn || !fn(reinterpret_cast<HANDLE>(static_cast<INT_PTR>(-4)))) {
        Wh_Log(L"Dock: per-monitor DPI not available on this thread");
    }
}

bool IsKnownBuild(DWORD build) {
    static constexpr DWORD kKnown[] = {22000, 22621, 22631, 26100, 26200};
    for (DWORD known : kKnown) {
        if (build == known) {
            return true;
        }
    }
    return false;
}

// ---------------------------------------------------------------------------------------------
// Explorer part
// ---------------------------------------------------------------------------------------------

// Earlier versions (up to 0.0.2) could turn off Windows' own banners for
// non-system apps, keeping the original values in the mod's Windhawk storage,
// one numbered slot per app. That option is gone (moveWindowsBanners changes no
// setting); what is left puts any value it changed back, at dock start and
// from Explorer when the dock ends.
namespace banners {
constexpr PCWSTR kSettings =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\Notifications\\Settings";
constexpr PCWSTR kCount = L"BannerBackupCount";
struct Key {
    HKEY handle = nullptr;
    ~Key() {
        if (handle)
            RegCloseKey(handle);
    }
    Key() = default;
    Key(const Key&) = delete;
};
bool SystemSender(PCWSTR name) {
    if (!name || !*name || wcschr(name, L'\\'))
        return true;
    for (auto prefix :
         {L"Windows.", L"Microsoft.Windows.", L"Microsoft.AAD.",
          L"Microsoft.SecHealthUI", L"Microsoft.WindowsStore",
          L"Microsoft.WindowsFeedbackHub", L"Microsoft.WindowsDefender",
          L"MicrosoftCorporationII.WindowsSecurity",
          L"Microsoft.SystemSettings", L"Microsoft.Windows_",
          L"MicrosoftWindows."})
        if (!_wcsnicmp(name, prefix, wcslen(prefix)))
            return true;
    return false;
}
struct Original {
    DWORD present = 0, value = 0;
};
struct Saved {
    Original old;
    WCHAR app[256]{};
};  // one storage slot
LONG Read(HKEY key, PCWSTR name, DWORD& value) {
    DWORD bytes = sizeof(value);
    return RegGetValueW(key, nullptr, name, RRF_RT_REG_DWORD, nullptr, &value,
                        &bytes);
}
std::wstring SlotName(int i) {
    return L"BannerBackup" + std::to_wstring(i);
}
std::vector<Saved> LoadSaved() {
    std::vector<Saved> all;
    int count = std::clamp(Wh_GetIntValue(kCount, 0), 0, 4096);
    for (int i = 0; i < count; ++i) {
        Saved s{};
        if (Wh_GetBinaryValue(SlotName(i).c_str(), &s, sizeof(s)) ==
                sizeof(s) &&
            s.old.present <= 1) {
            s.app[ARRAYSIZE(s.app) - 1] = 0;
            all.push_back(s);
        }
    }
    return all;
}
bool StoreSaved(const std::vector<Saved>& all) {
    int before = std::clamp(Wh_GetIntValue(kCount, 0), 0, 4096);
    bool ok = true;
    for (int i = 0; i < int(all.size()); ++i)
        ok &= Wh_SetBinaryValue(SlotName(i).c_str(), &all[i], sizeof(Saved)) !=
              FALSE;
    for (int i = int(all.size()); i < before; ++i)
        Wh_DeleteValue(SlotName(i).c_str());
    if (all.empty())
        Wh_DeleteValue(kCount);
    else
        ok &= Wh_SetIntValue(kCount, int(all.size())) != FALSE;
    return ok;
}
// Puts one app's value back. False if it must be tried again later.
bool PutBack(HKEY settings, PCWSTR app, const Original& old) {
    if (SystemSender(app))
        return true;
    Key key;
    LONG err = RegOpenKeyExW(settings, app, 0, KEY_QUERY_VALUE | KEY_SET_VALUE,
                             &key.handle);
    if (err == ERROR_SUCCESS) {
        DWORD now = 0;
        err = Read(key.handle, L"ShowBanner", now);
        // Do not undo a change the user made in Windows while Lumen was
        // running.
        if (err == ERROR_SUCCESS && now == 0) {
            err = old.present ? RegSetValueExW(
                                    key.handle, L"ShowBanner", 0, REG_DWORD,
                                    reinterpret_cast<const BYTE*>(&old.value),
                                    sizeof(old.value))
                              : RegDeleteValueW(key.handle, L"ShowBanner");
        }
    }
    if (err == ERROR_SUCCESS || err == ERROR_FILE_NOT_FOUND)
        return true;
    Wh_Log(L"Notifications: restore deferred (%ld)", err);
    return false;
}
void Restore() {
    Key settings;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kSettings, 0, KEY_ENUMERATE_SUB_KEYS,
                      &settings.handle) != ERROR_SUCCESS)
        return;
    auto saved = LoadSaved();
    if (saved.empty())
        return;
    std::vector<Saved> left;
    for (const auto& s : saved)
        if (!PutBack(settings.handle, s.app, s.old))
            left.push_back(s);
    StoreSaved(left);
}
}  // namespace banners

namespace ex {

constexpr UINT kWmDockGone = WM_APP + 1;
constexpr UINT kWmStop = WM_APP + 2;
constexpr UINT_PTR kTimerReapply = 1;

std::atomic<bool> g_hideBars{false};  // read by the hooks on Explorer's threads
std::atomic<bool> g_stopping{false};
bool g_disabled = false;  // set in Wh_ModInit, read-only afterwards
HANDLE g_thread = nullptr;
HANDLE g_hooksReady =
    nullptr;  // set in Wh_ModAfterInit, when the hooks are live
std::atomic<HWND> g_wnd{nullptr};
UINT g_msgTaskbarCreated = 0;
UINT g_msgHello = 0;
UINT g_msgBye = 0;

// Helper-thread only.
DWORD g_dockPid = 0;
HANDLE g_dockProcess = nullptr;
HANDLE g_dockWait = nullptr;
bool g_loggedHidden = false;

decltype(&ShowWindow) ShowWindow_Original;
decltype(&ShowWindowAsync) ShowWindowAsync_Original;
decltype(&SetWindowPos) SetWindowPos_Original;

bool IsTaskbarClass(HWND hwnd) {
    WCHAR name[32];
    int len = GetClassNameW(hwnd, name, ARRAYSIZE(name));
    if (len <= 0) {
        return false;
    }
    return wcscmp(name, L"Shell_TrayWnd") == 0 ||
           wcscmp(name, L"Shell_SecondaryTrayWnd") == 0;
}

bool IsOwnTaskbar(HWND hwnd) {
    if (!hwnd || !IsTaskbarClass(hwnd)) {
        return false;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    return pid == GetCurrentProcessId();
}

// Windows' volume/brightness popup is a XAML window of this Explorer. Other
// panels (the task switcher, for one) use the same class; its thread is the one
// Windows names "HardwareConfirmator".
std::atomic<HWND> g_dockWnd{nullptr};
std::atomic<HWND> g_cloakedPopup{nullptr};
bool IsWindowsPopup(HWND hwnd) {
    WCHAR cls[48];
    if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) <= 0 ||
        wcscmp(cls, L"XamlExplorerHostIslandWindow") != 0) {
        return false;
    }
    DWORD pid = 0;
    const DWORD tid = GetWindowThreadProcessId(hwnd, &pid);
    HANDLE thread =
        tid && pid == GetCurrentProcessId()
            ? OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, tid)
            : nullptr;
    if (!thread) {
        return false;
    }
    PWSTR name = nullptr;
    const bool match = SUCCEEDED(GetThreadDescription(thread, &name)) && name &&
                       wcsncmp(name, L"HardwareConfirmator", 19) == 0;
    LocalFree(name);
    CloseHandle(thread);
    return match;
}

// True while the dock shows its own indicator (it says so with a property on
// its window).
bool ShouldHidePopup(HWND hwnd) {
    const HWND dock = g_dockWnd.load(std::memory_order_relaxed);
    return dock && !g_stopping && IsWindowsPopup(hwnd) &&
           GetPropW(dock, kPropIndicator);
}

bool ShouldKeepHidden(HWND hwnd) {
    return (g_hideBars.load(std::memory_order_relaxed) && IsOwnTaskbar(hwnd)) ||
           ShouldHidePopup(hwnd);
}

BOOL WINAPI ShowWindow_Hook(HWND hwnd, int cmd) {
    if (cmd != SW_HIDE && ShouldKeepHidden(hwnd)) {
        return FALSE;  // "it was hidden" - and it stays that way
    }
    return ShowWindow_Original(hwnd, cmd);
}

BOOL WINAPI ShowWindowAsync_Hook(HWND hwnd, int cmd) {
    if (cmd != SW_HIDE && ShouldKeepHidden(hwnd)) {
        return TRUE;
    }
    return ShowWindowAsync_Original(hwnd, cmd);
}

BOOL WINAPI SetWindowPos_Hook(HWND hwnd,
                              HWND after,
                              int x,
                              int y,
                              int cx,
                              int cy,
                              UINT flags) {
    if ((flags & SWP_SHOWWINDOW) && ShouldKeepHidden(hwnd)) {
        flags &= ~SWP_SHOWWINDOW;
    }
    return SetWindowPos_Original(hwnd, after, x, y, cx, cy, flags);
}

// DWM cloak: even when Explorer shows a bar by a path the hooks do not see (the
// Start menu unhides the auto-hide bar), DWM does not draw it and it gets no
// clicks.
constexpr DWORD kDwmCloak = 13;  // DWMWA_CLOAK
void CloakBar(HWND bar, BOOL on) {
    HRESULT hr = DwmSetWindowAttribute(bar, kDwmCloak, &on, sizeof(on));
    if (FAILED(hr)) {
        Wh_Log(L"Explorer: DWMWA_CLOAK %d failed (0x%08X)", on,
               static_cast<unsigned>(hr));
    }
}

struct Bars {
    HWND primary = nullptr;
    std::vector<HWND> all;
};

Bars FindBars() {
    Bars bars;
    DWORD me = GetCurrentProcessId();
    for (PCWSTR cls : {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd"}) {
        HWND h = nullptr;
        while ((h = FindWindowExW(nullptr, h, cls, nullptr)) != nullptr &&
               bars.all.size() < 32) {
            DWORD pid = 0;
            GetWindowThreadProcessId(h, &pid);
            if (pid != me) {
                continue;
            }
            if (!bars.primary && wcscmp(cls, L"Shell_TrayWnd") == 0) {
                bars.primary = h;
            }
            bars.all.push_back(h);
        }
    }
    return bars;
}

UINT GetTaskbarState(HWND tray) {
    APPBARDATA abd{};
    abd.cbSize = sizeof(abd);
    abd.hWnd = tray;
    return static_cast<UINT>(SHAppBarMessage(ABM_GETSTATE, &abd));
}

void SetTaskbarState(HWND tray, UINT state) {
    APPBARDATA abd{};
    abd.cbSize = sizeof(abd);
    abd.hWnd = tray;
    abd.lParam = state;
    SHAppBarMessage(ABM_SETSTATE, &abd);
}

// ---- The taskbar's space, without changing the user's auto-hide setting ----
// Explorer leaves the taskbar's strip out of the work area only when the
// taskbar auto-hides. While Lumen hides the bars, TrayUI::GetAutoHideFlags
// (Taskbar.dll) reports auto-hide on, and the work area is recomputed by
// switching auto-hide over and straight back. The stored setting ends exactly
// as it was. If the symbol cannot be found, the bars are still hidden but the
// work area stays as it is.
std::atomic<bool> g_reportAutoHide{false};
std::atomic<bool> g_autoHideHooked{false};
std::atomic<bool> g_taskbarDllSeen{false};
bool g_workAreaGiven = false;  // helper thread only
using GetAutoHideFlags_t = UINT(WINAPI*)(void*);
GetAutoHideFlags_t GetAutoHideFlags_Original;
UINT WINAPI GetAutoHideFlags_Hook(void* self) {
    UINT flags = GetAutoHideFlags_Original(self);
    return g_reportAutoHide ? (flags | ABS_AUTOHIDE) : flags;
}
bool HookTaskbarDll(HMODULE module) {
    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {{L"public: virtual unsigned int __cdecl "
          L"TrayUI::GetAutoHideFlags(void)"},
         &GetAutoHideFlags_Original,
         GetAutoHideFlags_Hook},
    };
    if (!WindhawkUtils::HookSymbols(module, taskbarDllHooks,
                                    ARRAYSIZE(taskbarDllHooks))) {
        Wh_Log(
            L"Explorer: TrayUI::GetAutoHideFlags not found; the taskbar's "
            L"strip stays "
            L"reserved while the dock is up");
        return false;
    }
    g_autoHideHooked = true;
    return true;
}
// Taskbar.dll was not loaded yet when the mod started (Explorer starting): hook
// it when it is.
decltype(&LoadLibraryExW) LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR name, HANDLE file, DWORD flags) {
    HMODULE module = LoadLibraryExW_Original(name, file, flags);
    if (module && name && !g_autoHideHooked) {
        size_t len = wcslen(name);
        constexpr size_t kLen = 11;  // "taskbar.dll"
        if (len >= kLen && !_wcsicmp(name + len - kLen, L"taskbar.dll") &&
            (len == kLen || name[len - kLen - 1] == L'\\' ||
             name[len - kLen - 1] == L'/') &&
            !g_taskbarDllSeen.exchange(true) && HookTaskbarDll(module)) {
            Wh_ApplyHookOperations();
        }
    }
    return module;
}
// Explorer recomputes the work area when auto-hide changes: switch it over and
// back.
void RecomputeWorkArea(HWND tray, UINT real) {
    SetTaskbarState(tray, real ^ ABS_AUTOHIDE);
    SetTaskbarState(tray, real);
}

// Other taskbar replacements loaded in this Explorer: Lumen steps aside instead
// of fighting.
PCWSTR FindConflictingShellMod() {
    if (GetModuleHandleW(L"StartAllBackX64.dll") ||
        GetModuleHandleW(L"StartAllBackARM64.dll")) {
        return L"StartAllBack";
    }
    if (GetModuleHandleW(L"ExplorerPatcher.amd64.dll") ||
        GetModuleHandleW(L"ExplorerPatcher.arm64.dll")) {
        return L"ExplorerPatcher";
    }
    // ExplorerPatcher also loads itself as %WINDIR%\dxgi.dll (the real one is
    // in System32).
    if (HMODULE dxgi = GetModuleHandleW(L"dxgi.dll")) {
        WCHAR path[MAX_PATH];
        WCHAR windir[MAX_PATH];
        WCHAR expected[MAX_PATH + 16];
        if (GetModuleFileNameW(dxgi, path, MAX_PATH) &&
            GetWindowsDirectoryW(windir, MAX_PATH)) {
            swprintf_s(expected, L"%s\\dxgi.dll", windir);
            if (_wcsicmp(path, expected) == 0) {
                return L"ExplorerPatcher";
            }
        }
    }
    return nullptr;
}

// Puts the taskbar back exactly as it was. Safe to call any number of times,
// from any thread.
void Restore() {
    if (HWND popup = g_cloakedPopup.exchange(nullptr);
        popup && IsWindow(popup)) {
        CloakBar(popup, FALSE);
    }
    bool wasHiding = g_hideBars.exchange(false);
    if (!wasHiding) {
        return;
    }
    Bars bars = FindBars();
    if (bars.all.empty()) {
        // Explorer has no taskbar yet (or is closing): a new one is created as
        // usual.
        Wh_Log(L"Explorer: no taskbar to restore");
        g_reportAutoHide = false;
        g_workAreaGiven = false;
        return;
    }
    g_reportAutoHide = false;
    if (g_workAreaGiven && bars.primary) {
        RecomputeWorkArea(bars.primary, GetTaskbarState(bars.primary));
    }
    g_workAreaGiven = false;
    for (HWND bar : bars.all) {
        CloakBar(bar, FALSE);
        ShowWindowAsync(
            bar, SW_SHOWNA);  // g_hideBars is off: the hook lets it through
    }
    g_loggedHidden = false;
    Wh_Log(L"Explorer: taskbar restored (%zu bar(s))", bars.all.size());
}

// Hides every taskbar of this Explorer. Idempotent and quiet when nothing
// changes, because it also runs after WM_SETTINGCHANGE (which our own
// ABM_SETSTATE causes).
void ApplyHide() {
    if (g_disabled || g_stopping || !ShowWindow_Original) {
        return;
    }
    if (PCWSTR other = FindConflictingShellMod()) {
        Wh_Log(L"Explorer: %s is loaded; Lumen leaves the taskbar alone",
               other);
        Restore();
        return;
    }
    // On first: from now on Explorer cannot show a bar, even one it is still
    // creating.
    g_hideBars = true;
    Bars bars = FindBars();
    if (bars.all.empty()) {
        return;  // TaskbarCreated brings us back here
    }
    if (bars.primary && g_autoHideHooked && !g_workAreaGiven) {
        UINT real = GetTaskbarState(
            bars.primary);  // read before the hook reports auto-hide
        g_reportAutoHide = true;
        RecomputeWorkArea(bars.primary, real);
        g_workAreaGiven = true;
    }
    int hidden = 0;
    for (HWND bar : bars.all) {
        CloakBar(bar, TRUE);
        if (IsWindowVisible(bar)) {
            ShowWindow_Original(bar, SW_HIDE);
            ++hidden;
        }
    }
    if (hidden > 0 || !g_loggedHidden) {
        Wh_Log(L"Explorer: taskbar hidden (%d of %zu bar(s) were showing)",
               hidden, bars.all.size());
        g_loggedHidden = true;
    }
}

DWORD FindDockPid() {
    HWND dock = FindTopLevel(kDockClass);
    if (!dock) {
        return 0;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(dock, &pid);
    return pid;
}

void CALLBACK DockProcessEnded(PVOID param, BOOLEAN) {
    if (HWND wnd = g_wnd.load()) {
        PostMessageW(wnd, kWmDockGone, reinterpret_cast<WPARAM>(param), 0);
    }
}

void StopWatchingDock() {
    if (g_dockWait) {
        UnregisterWaitEx(g_dockWait, INVALID_HANDLE_VALUE);
        g_dockWait = nullptr;
    }
    if (g_dockProcess) {
        CloseHandle(g_dockProcess);
        g_dockProcess = nullptr;
    }
    g_dockPid = 0;
    g_dockWnd = nullptr;
}

void OnDockHello(DWORD pid) {
    if (pid == 0 || g_disabled) {
        return;
    }
    if (pid != g_dockPid) {
        StopWatchingDock();
        g_dockPid = pid;
        g_dockProcess = OpenProcess(SYNCHRONIZE, FALSE, pid);
        if (!g_dockProcess ||
            !RegisterWaitForSingleObject(
                &g_dockWait, g_dockProcess, DockProcessEnded,
                reinterpret_cast<PVOID>(static_cast<DWORD_PTR>(pid)), INFINITE,
                WT_EXECUTEONLYONCE)) {
            Wh_Log(
                L"Explorer: cannot watch the dock process (error %lu); the "
                L"taskbar comes "
                L"back when the dock closes or Explorer restarts",
                GetLastError());
            g_dockWait = nullptr;
        }
        Wh_Log(L"Explorer: the dock is up (process %lu)", pid);
    }
    g_dockWnd = FindTopLevel(kDockClass);
    ApplyHide();
}

void OnDockGone(DWORD pid, PCWSTR why) {
    if (pid == 0 || pid != g_dockPid) {
        return;
    }
    StopWatchingDock();
    banners::Restore();
    Wh_Log(L"Explorer: the dock is gone (%s); restoring the taskbar", why);
    Restore();
}

void HookTray();
void OnTaskbarCreated() {
    HookTray();
    DWORD pid = g_disabled ? 0 : FindDockPid();
    if (pid) {
        g_loggedHidden = false;
        OnDockHello(pid);
    } else {
        if (g_dockPid) {
            OnDockGone(g_dockPid, L"not found after the taskbar was created");
        }
        Restore();
    }
}

// Tray icons as apps register them: Shell_NotifyIcon sends WM_COPYDATA (dwData
// 1) to Shell_TrayWnd. Only what a right click needs is kept: the owner, its id
// and the message the app wants its clicks in. The shell's own table cannot be
// read.
struct TrayNid32 {  // handles as 32-bit values, so 32- and 64-bit apps send the
                    // same layout
    DWORD cbSize, hWnd;
    UINT uID, uFlags, uCallbackMessage;
    DWORD hIcon;
    WCHAR szTip[128];
    DWORD dwState, dwStateMask;
    WCHAR szInfo[256];
    UINT uVersion;
    WCHAR szInfoTitle[64];
    DWORD dwInfoFlags;
    GUID guidItem;
    DWORD hBalloonIcon;
};
struct TrayCopy32 {
    DWORD signature, message;
    TrayNid32 nid;
};
struct TrayCopyNative {
    DWORD signature, message;
    NOTIFYICONDATAW nid;
};
constexpr DWORD kTraySignature = 0x34753423;
struct TrayIcon {
    HWND hwnd = nullptr;
    UINT uid = 0, callback = 0, version = 0;
    GUID guid{};
};
SRWLOCK g_trayLock = SRWLOCK_INIT;
std::vector<TrayIcon>
    g_trayIcons;  // under g_trayLock: written on the taskbar's thread
HHOOK g_trayHook = nullptr;  // helper-thread only
DWORD g_trayThread = 0;
std::atomic<bool> g_trayLayoutLogged{false};

void NoteTrayIcon(DWORD message,
                  HWND hwnd,
                  UINT uid,
                  UINT flags,
                  UINT callback,
                  UINT version,
                  const GUID& guid) {
    const bool byGuid = (flags & NIF_GUID) && guid != GUID_NULL;
    AcquireSRWLockExclusive(&g_trayLock);
    auto it = std::find_if(
        g_trayIcons.begin(), g_trayIcons.end(), [&](const TrayIcon& t) {
            return byGuid
                       ? t.guid == guid
                       : t.guid == GUID_NULL && t.hwnd == hwnd && t.uid == uid;
        });
    if (message == NIM_DELETE) {
        if (it != g_trayIcons.end())
            g_trayIcons.erase(it);
    } else if (message == NIM_ADD || message == NIM_MODIFY ||
               message == NIM_SETVERSION) {
        if (it == g_trayIcons.end() && g_trayIcons.size() < 512) {
            g_trayIcons.push_back({});
            it = g_trayIcons.end() - 1;
            it->guid = byGuid ? guid : GUID_NULL;
        }
        if (it != g_trayIcons.end()) {
            it->hwnd = hwnd;
            it->uid = uid;
            if (flags & NIF_MESSAGE)
                it->callback = callback;
            if (message == NIM_SETVERSION)
                it->version = version;
        }
    }
    ReleaseSRWLockExclusive(&g_trayLock);
}

LRESULT CALLBACK TrayCallWndProc(int code, WPARAM wParam, LPARAM lParam) {
    auto* call = reinterpret_cast<const CWPSTRUCT*>(lParam);
    if (code == HC_ACTION && call && call->message == WM_COPYDATA &&
        call->lParam) {
        auto* cds = reinterpret_cast<const COPYDATASTRUCT*>(call->lParam);
        if (cds->dwData == 1 && cds->lpData &&
            cds->cbData >= 2 * sizeof(DWORD) &&
            *static_cast<const DWORD*>(cds->lpData) == kTraySignature) {
            if (!g_trayLayoutLogged.exchange(true)) {
                Wh_Log(
                    L"Explorer: tray data is %lu bytes (32-bit layout %zu, "
                    L"native %zu)",
                    cds->cbData, sizeof(TrayCopy32), sizeof(TrayCopyNative));
            }
            if (cds->cbData == sizeof(TrayCopyNative)) {
                auto* d = static_cast<const TrayCopyNative*>(cds->lpData);
                NoteTrayIcon(d->message, d->nid.hWnd, d->nid.uID, d->nid.uFlags,
                             d->nid.uCallbackMessage, d->nid.uVersion,
                             d->nid.guidItem);
            } else if (cds->cbData >= sizeof(TrayCopy32)) {
                auto* d = static_cast<const TrayCopy32*>(cds->lpData);
                NoteTrayIcon(
                    d->message,
                    reinterpret_cast<HWND>(static_cast<ULONG_PTR>(d->nid.hWnd)),
                    d->nid.uID, d->nid.uFlags, d->nid.uCallbackMessage,
                    d->nid.uVersion, d->nid.guidItem);
            }
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

void UnhookTray() {
    if (g_trayHook) {
        UnhookWindowsHookEx(g_trayHook);
        g_trayHook = nullptr;
    }
    g_trayThread = 0;
}

// Watches the taskbar's thread. Again after TaskbarCreated: a new taskbar may
// be a new thread.
void HookTray() {
    if (g_disabled)
        return;
    HWND tray = FindBars().primary;
    DWORD thread = tray ? GetWindowThreadProcessId(tray, nullptr) : 0;
    if (!thread || thread == g_trayThread)
        return;
    UnhookTray();
    AcquireSRWLockExclusive(&g_trayLock);
    g_trayIcons.clear();
    ReleaseSRWLockExclusive(&g_trayLock);
    g_trayHook =
        SetWindowsHookExW(WH_CALLWNDPROC, TrayCallWndProc, nullptr, thread);
    if (!g_trayHook) {
        Wh_Log(
            L"Explorer: SetWindowsHookEx failed (%lu); tray app menus "
            L"unavailable",
            GetLastError());
        return;
    }
    g_trayThread = thread;
}

// Replays a right click on a tray icon, as the shell does, so the app opens its
// own menu.
bool OpenTrayMenu(const TrayMenuRequest& req) {
    TrayIcon icon;
    bool found = false;
    AcquireSRWLockShared(&g_trayLock);
    for (const auto& t : g_trayIcons) {
        if (req.guid != GUID_NULL
                ? t.guid == req.guid
                : t.guid == GUID_NULL &&
                      t.hwnd == reinterpret_cast<HWND>(req.hwnd) &&
                      t.uid == req.uid) {
            icon = t;
            found = true;
            break;
        }
    }
    ReleaseSRWLockShared(&g_trayLock);
    if (!found || !icon.callback || !IsWindow(icon.hwnd)) {
        Wh_Log(L"Explorer: tray icon not known (yet); no app menu");
        return false;
    }
    const UINT steps[] = {WM_RBUTTONDOWN, WM_RBUTTONUP, WM_CONTEXTMENU};
    for (UINT step : steps) {
        if (icon.version >= NOTIFYICON_VERSION_4) {
            PostMessageW(icon.hwnd, icon.callback,
                         MAKEWPARAM(req.at.x, req.at.y),
                         MAKELPARAM(step, icon.uid));
        } else if (step != WM_CONTEXTMENU ||
                   icon.version >= NOTIFYICON_VERSION) {
            PostMessageW(icon.hwnd, icon.callback, icon.uid, step);
        }
    }
    return true;
}

// Explorer showed a bar anyway (the hooks missed the path): hide it again at
// once.
void CALLBACK OnBarShown(HWINEVENTHOOK,
                         DWORD,
                         HWND hwnd,
                         LONG idObject,
                         LONG idChild,
                         DWORD,
                         DWORD) {
    static bool s_logged = false;
    if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF || g_stopping) {
        return;
    }
    // Windows' popup, shown past the hooks: DWM stops drawing it (it hides by
    // itself later), until it shows again at a time when the dock has no
    // indicator of its own.
    if (IsWindowsPopup(hwnd)) {
        const bool hide = ShouldHidePopup(hwnd);
        if (hide != (g_cloakedPopup == hwnd)) {
            CloakBar(hwnd, hide);
            g_cloakedPopup = hide ? hwnd : nullptr;
            if (hide)
                Wh_Log(
                    L"Explorer: Windows' popup was shown past the hooks; "
                    L"cloaked");
        }
        return;
    }
    if (!ShouldKeepHidden(hwnd)) {
        return;
    }
    CloakBar(hwnd, TRUE);
    ShowWindowAsync_Original(hwnd,
                             SW_HIDE);  // async: the bar's thread may be busy
    if (!s_logged) {
        Wh_Log(L"Explorer: a bar was shown past the hooks; hidden again");
        s_logged = true;
    }
}

LRESULT CALLBACK PartWndProc(HWND hwnd,
                             UINT msg,
                             WPARAM wParam,
                             LPARAM lParam) {
    if (msg != 0 && msg == g_msgTaskbarCreated) {
        OnTaskbarCreated();
        return 0;
    }
    if (msg != 0 && msg == g_msgHello) {
        OnDockHello(static_cast<DWORD>(wParam));
        return 0;
    }
    if (msg != 0 && msg == g_msgBye) {
        OnDockGone(static_cast<DWORD>(wParam), L"it closed");
        return 0;
    }
    switch (msg) {
        case WM_COPYDATA: {
            auto* cds = reinterpret_cast<const COPYDATASTRUCT*>(lParam);
            if (cds && cds->dwData == kCopyTrayMenu &&
                cds->cbData == sizeof(TrayMenuRequest) && cds->lpData) {
                return OpenTrayMenu(
                    *static_cast<const TrayMenuRequest*>(cds->lpData));
            }
            return FALSE;
        }
        case kWmDockGone:
            OnDockGone(static_cast<DWORD>(wParam), L"its process ended");
            return 0;
        case WM_DISPLAYCHANGE:
        case WM_SETTINGCHANGE:
            // A new screen may have brought a new secondary taskbar.
            if (g_hideBars) {
                SetTimer(hwnd, kTimerReapply, 700, nullptr);
            }
            break;
        case WM_TIMER:
            if (wParam == kTimerReapply) {
                KillTimer(hwnd, kTimerReapply);
                if (g_hideBars && g_dockPid) {
                    ApplyHide();
                }
                return 0;
            }
            break;
        case kWmStop:
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            StopWatchingDock();
            g_wnd = nullptr;
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

LONGLONG FileTimeSeconds(const FILETIME& ft);
DWORD WINAPI PartThread(void*) {
    // The hooks go live after Wh_ModInit returns; hiding a bar needs
    // ShowWindow_Original.
    if (g_hooksReady &&
        WaitForSingleObject(g_hooksReady, 5000) != WAIT_OBJECT_0) {
        Wh_Log(L"Explorer: Wh_ModAfterInit did not come; carrying on");
    }
    Wh_Log(L"Explorer: helper thread running%s",
           g_disabled ? L" (taskbar part off)" : L"");
    HINSTANCE instance = ThisModule();
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = PartWndProc;
    wc.hInstance = instance;
    wc.lpszClassName = kExplorerPartClass;
    if (!RegisterClassExW(&wc)) {
        Wh_Log(L"Explorer: RegisterClassEx failed (%lu)", GetLastError());
        return 1;
    }
    // A hidden top-level window (not message-only): it must receive the
    // TaskbarCreated broadcast, and the dock finds it with FindWindow.
    HWND hwnd = CreateWindowExW(WS_EX_TOOLWINDOW, kExplorerPartClass, L"Lumen",
                                WS_POPUP, 0, 0, 0, 0, nullptr, nullptr,
                                instance, nullptr);
    if (!hwnd) {
        Wh_Log(L"Explorer: CreateWindowEx failed (%lu)", GetLastError());
        UnregisterClassW(kExplorerPartClass, instance);
        return 1;
    }
    g_wnd = hwnd;
    if (g_stopping) {  // Uninit came before the window existed: it posted
                       // nothing to us
        DestroyWindow(hwnd);
    }
    Wh_Log(L"Explorer: helper window ready");

    // Icons added before the mod was on are learnt when their app next updates
    // them (or after an Explorer restart); until then the dock shows its own
    // menu for them.
    HookTray();

    // Is a dock already up? If not, a taskbar left hidden by an earlier run
    // comes back. Windhawk starts the dock (its tool process), which then says
    // hello.
    if (DWORD pid = g_disabled ? 0 : FindDockPid()) {
        OnDockHello(pid);
    } else {
        Restore();
    }

    HWINEVENTHOOK showHook = nullptr;
    if (!g_disabled) {
        showHook = SetWinEventHook(EVENT_OBJECT_SHOW, EVENT_OBJECT_SHOW,
                                   nullptr, OnBarShown, GetCurrentProcessId(),
                                   0, WINEVENT_OUTOFCONTEXT);
        if (!showHook) {
            Wh_Log(
                L"Explorer: SetWinEventHook failed (%lu); only the hooks keep "
                L"the bar hidden",
                GetLastError());
        }
    }

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    if (showHook) {
        UnhookWinEvent(showHook);
    }
    UnhookTray();
    UnregisterClassW(kExplorerPartClass, instance);
    return 0;
}

// Only the shell Explorer: folder windows in their own process carry "/factory"
// or "-Embedding".
bool IsShellExplorer() {
    WCHAR cmd[1024];
    if (wcsncpy_s(cmd, GetCommandLineW(), _TRUNCATE) != 0 && cmd[0] == 0) {
        return false;
    }
    _wcslwr_s(cmd);
    return !wcsstr(cmd, L"/factory") && !wcsstr(cmd, L"-embedding");
}

LONGLONG FileTimeSeconds(const FILETIME& ft) {
    ULARGE_INTEGER value;
    value.LowPart = ft.dwLowDateTime;
    value.HighPart = ft.dwHighDateTime;
    return static_cast<LONGLONG>(value.QuadPart / 10000000ULL);
}

// True on the third Explorer start in less than a minute (two restarts): the
// explorer part then does nothing in this Explorer, in case it is the reason.
bool IsRestartLoop() {
    FILETIME created, exited, kernel, user, now;
    if (!GetProcessTimes(GetCurrentProcess(), &created, &exited, &kernel,
                         &user)) {
        return false;
    }
    GetSystemTimeAsFileTime(&now);
    LONGLONG nowSec = FileTimeSeconds(now);
    if (nowSec - FileTimeSeconds(created) > 30) {
        return false;  // the mod was turned on in an Explorer that was already
                       // running
    }
    LONGLONG starts[2] = {0, 0};
    if (Wh_GetBinaryValue(kExplorerStarts, starts, sizeof(starts)) !=
        sizeof(starts)) {
        starts[0] = starts[1] = 0;
    }
    bool loop = starts[0] > 0 && nowSec - starts[0] < 60;
    starts[0] = starts[1];
    starts[1] = nowSec;
    Wh_SetBinaryValue(kExplorerStarts, starts, sizeof(starts));
    return loop;
}

BOOL Init() {
    if (!IsShellExplorer()) {
        return FALSE;
    }
    g_msgTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    g_msgHello = RegisterWindowMessageW(kMsgHello);
    g_msgBye = RegisterWindowMessageW(kMsgBye);

    if (IsRestartLoop()) {
        g_disabled = true;
        Wh_Log(
            L"Explorer: restarted twice in under a minute; the explorer part "
            L"stays off in "
            L"this Explorer and the taskbar stays");
    }
    if (!g_disabled) {
        if (!WindhawkUtils::SetFunctionHook(ShowWindow, ShowWindow_Hook,
                                            &ShowWindow_Original) ||
            !WindhawkUtils::SetFunctionHook(ShowWindowAsync,
                                            ShowWindowAsync_Hook,
                                            &ShowWindowAsync_Original) ||
            !WindhawkUtils::SetFunctionHook(SetWindowPos, SetWindowPos_Hook,
                                            &SetWindowPos_Original)) {
            Wh_Log(
                L"Explorer: could not hook the window functions; the taskbar "
                L"stays");
            g_disabled = true;
        }
        if (!g_disabled) {
            if (HMODULE taskbar = GetModuleHandleW(L"taskbar.dll")) {
                g_taskbarDllSeen = true;
                HookTaskbarDll(taskbar);
            } else if (HMODULE kernelBase =
                           GetModuleHandleW(L"kernelbase.dll")) {
                auto* load = reinterpret_cast<decltype(&LoadLibraryExW)>(
                    GetProcAddress(kernelBase, "LoadLibraryExW"));
                if (!load ||
                    !WindhawkUtils::SetFunctionHook(load, LoadLibraryExW_Hook,
                                                    &LoadLibraryExW_Original))
                    Wh_Log(
                        L"Explorer: cannot watch for Taskbar.dll; auto-hide is "
                        L"switched on instead");
            }
        }
    }
    // The helper thread starts here (it waits for g_hooksReady before touching
    // any bar), so it runs even if Wh_ModAfterInit never comes.
    g_hooksReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_thread = CreateThread(nullptr, 0, PartThread, nullptr, 0, nullptr);
    if (!g_thread) {
        Wh_Log(L"Explorer: CreateThread failed (%lu)", GetLastError());
    }
    return TRUE;
}

void AfterInit() {
    if (g_hooksReady) {
        SetEvent(g_hooksReady);
    }
}

void BeforeUninit() {
    g_stopping = true;
    Restore();
}

void Uninit() {
    g_stopping = true;
    if (HWND wnd = g_wnd.load()) {
        PostMessageW(wnd, kWmStop, 0, 0);
    }
    if (g_hooksReady) {
        SetEvent(g_hooksReady);  // a thread still waiting for it must not wait
                                 // any longer
    }
    if (g_thread) {
        // Its code is in this module: it must be gone before Windhawk unloads
        // us. Nothing it does blocks for long, and it sees the stop request at
        // any point (see PartThread).
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_hooksReady) {
        CloseHandle(g_hooksReady);
        g_hooksReady = nullptr;
    }
    Restore();
}

}  // namespace ex

// ---------------------------------------------------------------------------------------------
// Dock (in its own windhawk.exe tool process)
// ---------------------------------------------------------------------------------------------

namespace dock {

constexpr UINT kWmQuit = WM_APP + 10;
constexpr UINT kWmSettings = WM_APP + 11;
constexpr UINT_PTR kTimerRelayout = 1;
constexpr UINT_PTR kTimerHide = 2;
constexpr UINT_PTR kTimerAnim = 3;
constexpr UINT_PTR kTimerRefit = 4;
constexpr UINT kHideDelayMs = 650;   // pointer away this long -> slide away
constexpr UINT kFirstHideMs = 1500;  // after start, so the dock is seen once
constexpr UINT kSlideMs = 230;
constexpr UINT kRelayoutMs = 120;
constexpr UINT kRefitMs = 400;
constexpr UINT kRevealHoldMs =
    2500;  // the shortcut keeps the dock up at least this long
constexpr int kHotkeyId = 1;
constexpr int kEdgePx =
    2;  // physical px at the bottom that reveal a hidden dock

HANDLE g_stop = nullptr;
HANDLE g_thread = nullptr;
std::atomic<HWND> g_wnd{nullptr};
HWND g_edge = nullptr;
UINT g_msgTaskbarCreated = 0;
UINT g_msgHello = 0;
UINT g_msgBye = 0;
UINT g_msgAppBar = 0;
HWINEVENTHOOK g_foregroundHook = nullptr;

// ---- Themes (black, white, glass, clear) ----

constexpr D2D1_COLOR_F Rgba(int r, int g, int b, float a = 1.0f) {
    return D2D1_COLOR_F{r / 255.0f, g / 255.0f, b / 255.0f, a};
}

// The dock's surfaces (bar and tiles).
struct Theme {
    D2D1_COLOR_F bar;
    D2D1_COLOR_F barLine;
    D2D1_COLOR_F barHighlight;
    D2D1_COLOR_F tile;
    D2D1_COLOR_F tileHover;
    D2D1_COLOR_F tileLine;
    D2D1_COLOR_F tileHighlight;
    D2D1_COLOR_F shadow;
    float shadowStrength;  // 1 = the Black theme's shadow
    bool noBar;            // Clear: only the tiles, each with its own shadow
    bool glass;  // the desktop blurred behind the bar; tiles like app icons on
                 // glass (lighter top, fading rim)
    bool lightPlates =
        false;  // glass: the apps' icon tiles are light, not dark
};

// Text, panels, menus and controls.
struct Palette {
    D2D1_COLOR_F fg, dim, faint, track, input, hover, card, cardLine, onAccent;
};

constexpr Theme kBlack = {
    Rgba(9, 9, 10, 0.97f),       // bar
    Rgba(255, 255, 255, 0.08f),  // bar line
    Rgba(255, 255, 255, 0.05f),  // bar highlight
    Rgba(0x18, 0x18, 0x1a),      // tile
    Rgba(0x21, 0x21, 0x24),      // tile hover
    Rgba(255, 255, 255, 0.05f),  // tile line
    Rgba(255, 255, 255, 0.04f),  // tile highlight
    Rgba(0, 0, 0, 0.5f),         // shadow colour
    1.0f,
    false,
    false,
};
constexpr Theme kWhite = {
    Rgba(250, 250, 252, 0.97f),
    Rgba(0, 0, 0, 0.09f),
    Rgba(255, 255, 255, 0.9f),
    Rgba(0, 0, 0, 0.038f),
    Rgba(0, 0, 0, 0.065f),
    Rgba(0, 0, 0, 0.05f),
    Rgba(255, 255, 255, 0.7f),
    Rgba(16, 18, 40),
    0.45f,
    false,
    false,
};
// Glass: the macOS-style dock, as one bar or as cards ("Cards" setting).
// Behind each, the desktop blurred (its own window, cut to the rounded shapes);
// on it a tint with a soft gradient and a fine light rim. The apps and the
// widgets sit on macOS-style tiles (DrawIconPlate). Dark: a dark tint, dark
// tiles, no shadows. Clear: smoked glass with a soft shadow and see-through
// tiles.
constexpr Theme kGlassDark = {
    Rgba(24, 24, 28, 0.5f),  // a dark frosted bar, like the macOS dock
    Rgba(255, 255, 255, 0.14f),
    Rgba(255, 255, 255, 0.22f),
    Rgba(10, 10, 12, 0.9f),
    Rgba(30, 30, 34, 0.92f),
    Rgba(255, 255, 255, 0.13f),
    Rgba(255, 255, 255, 0.08f),
    Rgba(0, 0, 0),
    0.0f,
    false,
    true,
};
constexpr Theme kGlassClear = {
    Rgba(28,
         28,
         36,
         0.34f),  // smoked glass: darker than the desktop, see-through
    Rgba(255, 255, 255, 0.20f),
    Rgba(255, 255, 255, 0.30f),
    Rgba(255, 255, 255, 0.12f),
    Rgba(255, 255, 255, 0.22f),
    Rgba(255, 255, 255, 0.30f),
    Rgba(255, 255, 255, 0.30f),
    Rgba(0, 0, 0),
    0.8f,  // a soft shadow round the bar and the panels
    false,
    true,
    true,  // light icon tiles
};
constexpr Theme kClearDark = {
    // clear + widget style black
    Rgba(0, 0, 0, 0),
    Rgba(0, 0, 0, 0),
    Rgba(0, 0, 0, 0),
    Rgba(12, 12, 15, 0.86f),
    Rgba(24, 24, 28, 0.9f),
    Rgba(255, 255, 255, 0.08f),
    Rgba(255, 255, 255, 0.06f),
    Rgba(0, 0, 0),
    0.6f,
    true,
    false,
};
constexpr Theme kClearLight = {
    // clear + widget style white
    Rgba(0, 0, 0, 0),
    Rgba(0, 0, 0, 0),
    Rgba(0, 0, 0, 0),
    Rgba(252, 252, 254, 0.9f),
    Rgba(255, 255, 255, 0.97f),
    Rgba(0, 0, 0, 0.06f),
    Rgba(255, 255, 255, 1.0f),
    Rgba(10, 12, 30),
    0.45f,
    true,
    false,
};

constexpr Palette kDarkInk = {
    Rgba(0xf5, 0xf5, 0xf7),        Rgba(0xf5, 0xf5, 0xf7, 0.62f),
    Rgba(0xf5, 0xf5, 0xf7, 0.38f), Rgba(255, 255, 255, 0.11f),
    Rgba(255, 255, 255, 0.06f),    Rgba(255, 255, 255, 0.07f),
    Rgba(0x12, 0x12, 0x14),        Rgba(255, 255, 255, 0.09f),
    Rgba(255, 255, 255),
};
constexpr Palette kLightInk = {
    Rgba(0x15, 0x15, 0x1a), Rgba(21, 21, 26, 0.62f), Rgba(21, 21, 26, 0.4f),
    Rgba(0, 0, 0, 0.085f),  Rgba(0, 0, 0, 0.045f),   Rgba(0, 0, 0, 0.05f),
    Rgba(255, 255, 255),    Rgba(0, 0, 0, 0.09f),    Rgba(255, 255, 255),
};
// Glass panels are blurred too (their own glass window), so their card is a
// dark tint.
constexpr Palette kGlassDarkInk = {
    Rgba(255, 255, 255),        Rgba(255, 255, 255, 0.72f),
    Rgba(255, 255, 255, 0.48f), Rgba(255, 255, 255, 0.16f),
    Rgba(255, 255, 255, 0.08f), Rgba(255, 255, 255, 0.10f),
    Rgba(10, 10, 14, 0.6f),     Rgba(255, 255, 255, 0.14f),
    Rgba(255, 255, 255),
};
// Glass clear: smoked glass (a dark, see-through tint) with white ink.
constexpr Palette kGlassClearInk = {
    Rgba(255, 255, 255),        Rgba(255, 255, 255, 0.8f),
    Rgba(255, 255, 255, 0.56f), Rgba(255, 255, 255, 0.22f),
    Rgba(255, 255, 255, 0.12f), Rgba(255, 255, 255, 0.14f),
    Rgba(24, 24, 32, 0.40f),    Rgba(255, 255, 255, 0.26f),
    Rgba(255, 255, 255),
};

Theme g_theme = kBlack;

// ---- Geometry (physical px) ----

struct Geometry {
    HMONITOR monitorHandle = nullptr;
    RECT monitor{};
    RECT work{};
    WCHAR device[CCHDEVICENAME]{};
    UINT dpi = 96;
    float scale = 1.0f;
    int winW = 0;
    int winH = 0;
    POINT shown{};      // window top-left when fully shown
    D2D1_RECT_F bar{};  // in window coordinates: every card together
    std::vector<D2D1_RECT_F>
        cards;  // what is drawn: the bar, or the apps and widgets apart
    float barRadius = 0;
    float tileRadius = 0;
    std::vector<D2D1_RECT_F> tiles;  // the widget tiles, in window coordinates
    std::vector<D2D1_RECT_F>
        apps;  // Start and the app slots, in window coordinates
    float dividerX =
        -1;       // the line between pinned and other open apps (-1 = none)
    RECT edge{};  // the reveal strip, screen coordinates
};

bool g_haveGeo = false;

// ---- Visibility ----

bool g_hover = false;
bool g_tracking = false;
bool g_fullscreen = false;
float g_slide = 0.0f;  // 0 = shown, 1 = hidden below the edge
float g_slideFrom = 0.0f;
float g_slideTo = 0.0f;
ULONGLONG g_slideStart = 0;
bool g_animating = false;
int g_hoverTile = -1;
int g_hoverApp = -1;
int g_pressApp = -1;
bool g_wasShown = false;
ULONGLONG g_heldUntil =
    0;  // GetTickCount64() until which the shortcut keeps the dock up
bool g_hotkeyRegistered = false;

// ---- Rendering ----

ID2D1Factory* g_d2d = nullptr;
ID2D1DCRenderTarget* g_rt = nullptr;
ID2D1SolidColorBrush* g_brush = nullptr;

// A 32-bit top-down DIB in a memory DC: what a layered window is drawn from.
struct Surface {
    HDC dc = nullptr;
    HBITMAP dib = nullptr;
    HGDIOBJ old = nullptr;
    int w = 0;
    int h = 0;
};
// The original window still owns timers, subscriptions and the Explorer
// connection. Each output has its own layout, backing bitmap and shell
// work-area registration.
// ---- Glass (Glass themes) ----
// The blur lives in its own small window, exactly the size of the glass shape
// (the bar or a popup's card), cut to its rounded corners and kept just under
// its owner. Windows' blur fills a whole window and ignores any shape inside
// it; the owner's window is bigger than the glass (room for the shadow), so
// blurring the owner itself showed a second, square pane. Moved only when its
// owner moves; nothing runs while nothing changes.
constexpr wchar_t kGlassClass[] = L"Lumen.Glass";
namespace wuc = winrt::Windows::UI::Composition;
struct GlassShape {
    HWND back = nullptr;
    // Lumen's own blur: the backdrop Windows gives (blurred) in a visual cut
    // to the rounded shape, with smooth corners. Null when the window uses
    // the older DWM blur instead.
    wuc::Desktop::DesktopWindowTarget target{nullptr};
    wuc::ContainerVisual root{nullptr};
    SIZE size{};  // the full shape (the window may be cropped while the dock
                  // slides)
    int radius = 0;
    std::vector<RECT>
        parts;  // several rounded shapes in it (the dock's cards), or none
    BYTE alpha = 255;
};
bool SetAccentBlur(HWND wnd, bool on) {
    struct AccentPolicy {
        DWORD state, flags, gradient, animation;
    };
    struct CompositionData {
        DWORD attribute;
        void* data;
        SIZE_T size;
    };
    using SetAttribute = BOOL(WINAPI*)(HWND, CompositionData*);
    static auto set = reinterpret_cast<SetAttribute>(GetProcAddress(
        GetModuleHandleW(L"user32.dll"), "SetWindowCompositionAttribute"));
    if (!set)
        return false;
    AccentPolicy accent{on ? 3u : 0u, 0, 0, 0};  // 3 = ACCENT_ENABLE_BLURBEHIND
    CompositionData data{19, &accent,
                         sizeof(accent)};  // 19 = WCA_ACCENT_POLICY
    return set(wnd, &data) != FALSE;
}
// The compositor of the dock thread (every glass window lives there), with
// the dispatcher queue it needs on the thread. Made on first use; if Windows
// refuses, the glass falls back to the DWM blur for the rest of the run.
winrt::Windows::System::DispatcherQueueController g_compositionQueue{nullptr};
wuc::Compositor g_compositor{nullptr};
bool g_compositionFailed = false;
bool EnsureCompositor() {
    if (g_compositor)
        return true;
    if (g_compositionFailed)
        return false;
    g_compositionFailed = true;
    try {
        if (!winrt::Windows::System::DispatcherQueue::GetForCurrentThread()) {
            using Create = HRESULT(WINAPI*)(DispatcherQueueOptions,
                                            PDISPATCHERQUEUECONTROLLER*);
            HMODULE messaging = LoadLibraryExW(L"CoreMessaging.dll", nullptr,
                                               LOAD_LIBRARY_SEARCH_SYSTEM32);
            auto create =
                messaging ? reinterpret_cast<Create>(GetProcAddress(
                                messaging, "CreateDispatcherQueueController"))
                          : nullptr;
            if (!create) {
                Wh_Log(L"Glass: no dispatcher queue here; using the DWM blur");
                return false;
            }
            DispatcherQueueOptions options{
                sizeof(options), DQTYPE_THREAD_CURRENT, DQTAT_COM_NONE};
            const HRESULT hr =
                create(options, reinterpret_cast<PDISPATCHERQUEUECONTROLLER*>(
                                    winrt::put_abi(g_compositionQueue)));
            if (FAILED(hr)) {
                Wh_Log(
                    L"Glass: CreateDispatcherQueueController failed "
                    L"(0x%08lX); using the DWM blur",
                    hr);
                return false;
            }
        }
        g_compositor = wuc::Compositor();
        g_compositor.CreateHostBackdropBrush();  // Windows 10 1809 and later
    } catch (const winrt::hresult_error& e) {
        Wh_Log(
            L"Glass: Windows.UI.Composition unavailable (0x%08lX); using "
            L"the DWM blur",
            static_cast<long>(e.code()));
        g_compositor = nullptr;
        return false;
    } catch (...) {
        g_compositor = nullptr;
        return false;
    }
    g_compositionFailed = false;
    return true;
}
void ReleaseCompositor() {
    g_compositor = nullptr;
    g_compositionQueue = nullptr;
}
// The glass window with a composition target (no layered bitmap: the visuals
// are all it shows). False, with nothing left behind, if any step fails.
// The Windows SDK's ICompositorDesktopInterop
// (windows.ui.composition.interop.h), which Windhawk's MinGW headers leave out.
struct ICompositorDesktopInterop : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE
    CreateDesktopWindowTarget(HWND window, BOOL topmost, void** target) = 0;
    virtual HRESULT STDMETHODCALLTYPE EnsureOnThread(DWORD thread) = 0;
};
constexpr GUID kDesktopInteropId = {
    0x29e691fa,
    0x4567,
    0x4dca,
    {0xb3, 0x19, 0xd0, 0xf2, 0x07, 0xeb, 0x68, 0x07}};
constexpr DWORD kNoRedirectionBitmap = 0x00200000;  // WS_EX_NOREDIRECTIONBITMAP
bool ComposeGlass(GlassShape& glass) {
    if (!EnsureCompositor())
        return false;
    HWND back = CreateWindowExW(kNoRedirectionBitmap | WS_EX_TOOLWINDOW |
                                    WS_EX_TOPMOST | WS_EX_NOACTIVATE,
                                kGlassClass, L"", WS_POPUP, 0, 0, 1, 1, nullptr,
                                nullptr, ThisModule(), nullptr);
    if (!back) {
        Wh_Log(L"Glass: CreateWindowEx failed (%lu)", GetLastError());
        return false;
    }
    // Windows 11 shows the host backdrop only when the window asks for it
    // (DWMWA_USE_HOSTBACKDROPBRUSH); Windows 10 does not know the attribute.
    BOOL use = TRUE;
    DwmSetWindowAttribute(back, 17, &use, sizeof(use));
    try {
        winrt::com_ptr<ICompositorDesktopInterop> interop;
        winrt::check_hresult(
            static_cast<::IUnknown*>(winrt::get_abi(g_compositor))
                ->QueryInterface(kDesktopInteropId, interop.put_void()));
        winrt::check_hresult(interop->CreateDesktopWindowTarget(
            back, FALSE, winrt::put_abi(glass.target)));
        glass.root = g_compositor.CreateContainerVisual();
        glass.target.Root(glass.root);
    } catch (...) {
        Wh_Log(L"Glass: no composition target (0x%08lX); using the DWM blur",
               static_cast<long>(winrt::to_hresult()));
        glass.root = nullptr;
        glass.target = nullptr;
        DestroyWindow(back);
        return false;
    }
    glass.back = back;
    return true;
}
// The rounded shapes of the composed glass, in its window's pixels: each a
// visual filled with the blurred backdrop and clipped with smooth corners.
bool ShapeComposedGlass(GlassShape& glass,
                        const std::vector<RECT>& shapes,
                        float radius) {
    try {
        auto children = glass.root.Children();
        children.RemoveAll();
        for (const RECT& r : shapes) {
            const float w = float(r.right - r.left),
                        h = float(r.bottom - r.top);
            auto sprite = g_compositor.CreateSpriteVisual();
            sprite.Brush(g_compositor.CreateHostBackdropBrush());
            sprite.Offset({float(r.left), float(r.top), 0});
            sprite.Size({w, h});
            auto shape = g_compositor.CreateRoundedRectangleGeometry();
            shape.Size({w, h});
            const float corner = std::min(radius, std::min(w, h) / 2);
            shape.CornerRadius({corner, corner});
            sprite.Clip(g_compositor.CreateGeometricClip(shape));
            children.InsertAtTop(sprite);
        }
        return true;
    } catch (...) {
        Wh_Log(L"Glass: could not shape the blur (0x%08lX)",
               static_cast<long>(winrt::to_hresult()));
        return false;
    }
}
void HideGlass(GlassShape& glass) {
    if (glass.back && IsWindowVisible(glass.back))
        ShowWindow(glass.back, SW_HIDE);
}
void DropGlass(GlassShape& glass) {
    glass.root = nullptr;
    glass.target = nullptr;
    if (glass.back)
        DestroyWindow(glass.back);
    glass = {};
}
// Puts the glass under `owner`: `rect` is in the owner's window pixels, the
// owner's top-left is at `origin` on screen (its window position if left out),
// and `visibleH` crops the glass to the owner's visible height (the dock while
// it slides). Hides it when `on` is false.
void SetGlass(HWND owner,
              GlassShape& glass,
              bool on,
              RECT rect = {},
              int radius = 0,
              const POINT* origin = nullptr,
              float opacity = 1,
              int visibleH = INT_MAX,
              const std::vector<RECT>& parts = {}) {
    if (!owner || !on || IsRectEmpty(&rect) || opacity <= 0) {
        HideGlass(glass);
        return;
    }
    POINT at{};
    if (origin)
        at = *origin;
    else {
        RECT wr{};
        if (!GetWindowRect(owner, &wr))
            return;
        at = {wr.left, wr.top};
    }
    if (!glass.back && !ComposeGlass(glass)) {
        glass.back =
            CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST |
                                WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
                            kGlassClass, L"", WS_POPUP, 0, 0, 1, 1, nullptr,
                            nullptr, ThisModule(), nullptr);
        if (!glass.back) {
            Wh_Log(L"Glass: CreateWindowEx failed (%lu); no glass",
                   GetLastError());
            return;
        }
        SetLayeredWindowAttributes(glass.back, 0, 255, LWA_ALPHA);
        if (!SetAccentBlur(glass.back, true)) {
            Wh_Log(L"Glass: Windows refused the blur; the glass stays clear");
        }
    }
    const int w = rect.right - rect.left, h = rect.bottom - rect.top;
    const bool sameParts =
        parts.size() == glass.parts.size() &&
        std::equal(parts.begin(), parts.end(), glass.parts.begin(),
                   [](const RECT& a, const RECT& b) {
                       return EqualRect(&a, &b) != FALSE;
                   });
    if (w != glass.size.cx || h != glass.size.cy || radius != glass.radius ||
        !sameParts) {
        // One pixel inside the shape: the owner's anti-aliased edge covers the
        // region's steps. The composed glass has smooth corners of its own:
        // its region (only for the mouse, around the corners) goes one pixel
        // outside them instead.
        const bool composed = glass.root != nullptr;
        if (composed) {
            std::vector<RECT> shapes;
            if (parts.empty())
                shapes.push_back({0, 0, w, h});
            for (const RECT& p : parts)
                shapes.push_back({p.left - rect.left, p.top - rect.top,
                                  p.right - rect.left, p.bottom - rect.top});
            if (!ShapeComposedGlass(glass, shapes, float(radius))) {
                HideGlass(glass);
                return;
            }
        }
        const int r = std::max(0, radius - 1);
        const int in = composed ? 0 : 1, out = composed ? 1 : 0;
        HRGN region = nullptr;
        if (parts.empty() && composed)
            region = CreateRoundRectRgn(0, 0, w + 1, h + 1, 2 * r, 2 * r);
        else if (parts.empty())
            region = CreateRoundRectRgn(1, 1, w, h, 2 * r, 2 * r);
        else
            for (const RECT& p :
                 parts) {  // in the owner's coordinates, like rect
                HRGN one = CreateRoundRectRgn(
                    p.left - rect.left + in, p.top - rect.top + in,
                    p.right - rect.left + out, p.bottom - rect.top + out, 2 * r,
                    2 * r);
                if (!one) {
                    if (region)
                        DeleteObject(region);
                    region = nullptr;
                    break;
                }
                if (!region)
                    region = one;
                else {
                    CombineRgn(region, region, one, RGN_OR);
                    DeleteObject(one);
                }
            }
        glass.parts = parts;
        if (!region || !SetWindowRgn(glass.back, region, FALSE)) {
            if (region)
                DeleteObject(region);
            Wh_Log(L"Glass: SetWindowRgn failed (%lu)", GetLastError());
            HideGlass(glass);
            return;
        }
        glass.size = {w, h};
        glass.radius = radius;
    }
    const BYTE alpha = BYTE(std::lround(255 * std::clamp(opacity, 0.f, 1.f)));
    if (alpha != glass.alpha) {
        if (glass.root)
            glass.root.Opacity(alpha / 255.f);
        else
            SetLayeredWindowAttributes(glass.back, 0, alpha, LWA_ALPHA);
        glass.alpha = alpha;
    }
    const int shownH = std::min(h, visibleH - int(rect.top));
    if (shownH <= 0) {
        HideGlass(glass);
        return;
    }
    SetWindowPos(glass.back, owner, at.x + rect.left, at.y + rect.top, w,
                 shownH, SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW);
}
LRESULT CALLBACK GlassWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_NCHITTEST)
        return HTTRANSPARENT;
    return DefWindowProcW(hwnd, msg, wp, lp);
}
RECT GlassRect(const D2D1_RECT_F& r) {
    return {LONG(std::floor(r.left)), LONG(std::floor(r.top)),
            LONG(std::ceil(r.right)), LONG(std::ceil(r.bottom))};
}

struct DockScreen {
    HWND wnd = nullptr, edge = nullptr;
    Geometry geo;
    Surface image;
    RECT reserved{};
    bool registered = false, reserving = false, dirty = true,
         fullscreen = false;
    bool visible = false;
    GlassShape glass;  // DWM blur behind the bar or each card (Glass themes)
};
DockScreen g_primary;
std::vector<std::unique_ptr<DockScreen>> g_more;
DockScreen* g_view = &g_primary;
Geometry& Geo() {
    return g_view->geo;
}
template <class F>
void ForScreens(F fn) {
    fn(g_primary);
    for (auto& screen : g_more)
        fn(*screen);
}
DockScreen* FindScreen(HWND wnd) {
    if (!wnd)
        return nullptr;
    if (wnd == g_primary.wnd || wnd == g_primary.edge)
        return &g_primary;
    for (auto& s : g_more)
        if (wnd == s->wnd || wnd == s->edge)
            return s.get();
    return nullptr;
}
Surface g_panelSurface;

template <typename T>
void SafeRelease(T*& p) {
    if (p) {
        p->Release();
        p = nullptr;
    }
}

namespace cal {
bool Wide();
bool Linked();
bool HasEventOn(int year, int month, int day);
float PaintPanel(bool draw, float left, float top, float width);
}

// The clock's "Flip" cards in DIPs for a tile height h: as tall as the control
// buttons.
struct FlipLayout {
    float inset, cardW, cardH, gap, middle;
};
FlipLayout FlipLayoutDip(float h) {
    const float inset = std::round(0.12f * h);
    // The space between pairs holds the ":" (two dots, no card).
    return {inset, std::round(0.52f * h), h - 2 * inset, std::round(0.05f * h),
            std::round(0.2f * h)};
}
float FlipWidthDip(float h) {
    const FlipLayout f = FlipLayoutDip(h);
    const int count = g_settings.secondsRing ? 6 : 4;
    return 2 * f.inset + count * f.cardW + (count / 2) * f.gap +
           (count / 2 - 1) * f.middle;
}

// Widths of the tiles in DIPs for a tile height h. The calendar is square until
// it shows an event.
std::vector<float> TileWidthsDip(float h) {
    float clock = g_settings.flipClock
                      ? FlipWidthDip(h)
                      : std::round(1.5f * h);  // 75 px at h = 50
    float inset = std::round(0.12f * h);
    float button = h - 2 * inset;
    float gap = std::round(0.08f * h);
    float controls = h + (g_settings.controls.size() - 1) * (button + gap);
    float music = (g_settings.format == Settings::Mini      ? 1
                   : g_settings.format == Settings::Compact ? 3
                                                            : 4) *
                  h;
    float calendar = cal::Wide() ? std::round(4.2f * h) : h;
    float weather =
        g_settings.weatherFormat == Settings::WeatherMini
            ? h
            : std::round(3.6f * h);
    return {clock, controls, music, calendar, weather, h};  // + the timer
}

// ---- Apps (part of the bar itself: Start, pinned apps, open apps) ----

constexpr UINT_PTR kTimerApps = 5;
constexpr UINT kAppsSettleMs =
    60;  // window events come in bursts: look once they settle
constexpr DWORD kDwmCloaked = 14;          // DWMWA_CLOAKED
constexpr DWORD kEventCloaked = 0x8017;    // EVENT_OBJECT_CLOAKED
constexpr DWORD kEventUncloaked = 0x8018;  // EVENT_OBJECT_UNCLOAKED

// Spelled out here so no extra import library is needed.
const PROPERTYKEY kKeyAppId = {
    {0x9F4C2855,
     0x9F79,
     0x4B39,
     {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}},
    5};
const PROPERTYKEY kKeyLinkTarget = {
    {0xB9B4B3FC,
     0x2B51,
     0x4A42,
     {0xB5, 0xD8, 0x32, 0x41, 0x46, 0xAF, 0xCF, 0x25}},
    2};
const GUID kAppsFolder = {0x1e87508d,
                          0x89c2,
                          0x42f0,
                          {0x8a, 0x7e, 0x64, 0x5a, 0x0f, 0x50, 0xca, 0x58}};

struct Pin {
    std::wstring text;    // as written in the settings
    std::wstring launch;  // what ShellExecute opens
    std::wstring icon;    // "aumid:<app id>" or a file path
    std::wstring appId;   // AppUserModelID, when known
    std::wstring exe;     // the program, when known
    std::wstring name;
};

struct WindowIdent {
    DWORD pid = 0;
    uint64_t position = 0;
    std::wstring exe;
    std::wstring appId;
};

struct DockApp {
    int pin = -1;  // index in g_pins, or -1 for an open app that is not pinned
    std::wstring key;  // groups the windows of an app that is not pinned
    std::wstring appId;
    std::wstring exe;
    std::wstring name;
    std::wstring icon;     // first choice for the icon
    std::wstring iconAlt;  // second choice
    std::wstring launch;
    std::vector<HWND> windows;  // front-most first
    std::vector<HWND>
        display;  // stable preview order, independent of click cycling
    HWND active = nullptr;
    UINT order = 0;  // when it was first seen (open apps that are not pinned)
};

std::vector<Pin> g_pins;
std::vector<DockApp> g_apps;
std::unordered_map<HWND, WindowIdent> g_idents;
std::unordered_map<std::wstring, UINT> g_seen;
UINT g_seenCounter = 0;
bool g_appsDirty = true;  // something changed while the dock was hidden
HWINEVENTHOOK g_windowHooks[3] = {};

std::wstring Lower(std::wstring s) {
    if (!s.empty()) {
        CharLowerBuffW(s.data(), static_cast<DWORD>(s.size()));
    }
    return s;
}

bool SameText(const std::wstring& a, const std::wstring& b) {
    return !a.empty() && a.size() == b.size() &&
           CompareStringOrdinal(a.c_str(), static_cast<int>(a.size()),
                                b.c_str(), static_cast<int>(b.size()),
                                TRUE) == CSTR_EQUAL;
}

bool EndsWithText(const std::wstring& s, PCWSTR end) {
    size_t n = wcslen(end);
    return s.size() >= n && _wcsicmp(s.c_str() + s.size() - n, end) == 0;
}

// In a 32-bit process (Windhawk 1.7.3) Windows turns "C:\Program Files" into
// "C:\Program Files (x86)", in %ProgramFiles% and in shortcut targets. Undone
// when only the real one exists.
std::wstring RealProgramPath(const std::wstring& path) {
    WCHAR x86[MAX_PATH], real[MAX_PATH];
    const DWORD n =
        GetEnvironmentVariableW(L"ProgramFiles(x86)", x86, ARRAYSIZE(x86));
    const DWORD m =
        GetEnvironmentVariableW(L"ProgramW6432", real, ARRAYSIZE(real));
    if (!n || n >= ARRAYSIZE(x86) || !m || m >= ARRAYSIZE(real) ||
        path.size() <= n || path[n] != L'\\' ||
        _wcsnicmp(path.c_str(), x86, n) != 0 ||
        GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES) {
        return path;
    }
    std::wstring other = real + path.substr(n);
    return GetFileAttributesW(other.c_str()) != INVALID_FILE_ATTRIBUTES ? other
                                                                        : path;
}

std::wstring Expand(const std::wstring& s) {
    WCHAR buffer[MAX_PATH * 2];
    DWORD n = ExpandEnvironmentStringsW(s.c_str(), buffer, ARRAYSIZE(buffer));
    return RealProgramPath(
        n > 0 && n <= ARRAYSIZE(buffer) ? std::wstring(buffer) : s);
}

// "C:\...\Spotify.exe" -> "Spotify"
std::wstring FileStem(const std::wstring& path) {
    size_t slash = path.find_last_of(L"\\/");
    std::wstring name =
        slash == std::wstring::npos ? path : path.substr(slash + 1);
    size_t dot = name.rfind(L'.');
    if (dot != std::wstring::npos && dot > 0) {
        name.resize(dot);
    }
    if (!name.empty()) {
        CharUpperBuffW(name.data(), 1);
    }
    return name;
}

std::wstring PropString(IPropertyStore* store, const PROPERTYKEY& key) {
    std::wstring out;
    PROPVARIANT value;
    PropVariantInit(&value);
    if (SUCCEEDED(store->GetValue(key, &value)) && value.vt == VT_LPWSTR &&
        value.pwszVal) {
        out = value.pwszVal;
    }
    PropVariantClear(&value);
    return out;
}

// ---- Pinned apps ----

bool ReadShortcut(const std::wstring& path, Pin& pin) {
    IShellLinkW* link = nullptr;
    if (FAILED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(&link)))) {
        return false;
    }
    bool ok = false;
    IPersistFile* file = nullptr;
    if (SUCCEEDED(link->QueryInterface(IID_PPV_ARGS(&file)))) {
        if (SUCCEEDED(file->Load(path.c_str(), STGM_READ))) {
            ok = true;
            WCHAR target[MAX_PATH] = L"";
            if (link->GetPath(target, ARRAYSIZE(target), nullptr, 0) == S_OK &&
                *target) {
                pin.exe = Expand(target);
            }
            IPropertyStore* store = nullptr;
            if (SUCCEEDED(link->QueryInterface(IID_PPV_ARGS(&store)))) {
                pin.appId = PropString(store, kKeyAppId);
                store->Release();
            }
        }
        file->Release();
    }
    link->Release();
    return ok;
}

// A pin is an app ID from the Start menu ("Chrome",
// "MSTeams_8wekyb3d8bbwe!MSTeams") or the path of a program or shortcut
// (environment variables allowed).
Pin ResolvePin(const std::wstring& text) {
    Pin pin;
    pin.text = text;
    std::wstring value = Expand(text);
    const bool isPath = value.find_first_of(L"\\/") != std::wstring::npos ||
                        (value.size() > 1 && value[1] == L':');
    if (isPath) {
        pin.launch = value;
        pin.icon = value;
        pin.name = FileStem(value);
        if (EndsWithText(value, L".lnk")) {
            if (!ReadShortcut(value, pin)) {
                Wh_Log(L"Apps: pinned shortcut not readable: %s",
                       value.c_str());
            }
        } else {
            pin.exe = value;
        }
        if (GetFileAttributesW(value.c_str()) == INVALID_FILE_ATTRIBUTES) {
            Wh_Log(L"Apps: pinned file not found: %s", value.c_str());
        }
        return pin;
    }
    pin.appId = value;
    pin.launch = L"shell:AppsFolder\\" + value;
    pin.icon = L"aumid:" + value;
    pin.name = value;
    IShellItem2* item = nullptr;
    if (SUCCEEDED(SHCreateItemInKnownFolder(kAppsFolder, 0, value.c_str(),
                                            IID_PPV_ARGS(&item)))) {
        PWSTR text2 = nullptr;
        if (SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &text2))) {
            pin.name = text2;
            CoTaskMemFree(text2);
        }
        // Desktop apps listed by app ID: their program, so their windows find
        // the pin.
        if (SUCCEEDED(item->GetString(kKeyLinkTarget, &text2))) {
            pin.exe = Expand(text2);
            CoTaskMemFree(text2);
        }
        item->Release();
    } else {
        Wh_Log(L"Apps: pinned app \"%s\" is not in the Start menu's app list",
               value.c_str());
    }
    return pin;
}

// Pins changed from the right-click menu. A mod cannot write its own settings,
// so the list is kept in the mod's storage, with the settings list it started
// from: once that one is edited in Windhawk, the settings win again.
constexpr WCHAR kPinsValue[] = L"Pins";
// Neither can appear in a path or an app ID, and no line breaks: portable
// Windhawk keeps the storage in an INI file, which cannot hold them. It also
// drops control characters at the end of a value, so the value ends in a dot.
constexpr WCHAR kPinsSplit = L'\x1e';
constexpr WCHAR kPinEnd = L'\x1f';
constexpr WCHAR kPinsEnd = L'.';
constexpr size_t kMaxPins = 64;

std::wstring JoinPins(const std::vector<std::wstring>& list) {
    std::wstring out;
    for (const std::wstring& text : list) {
        out += text + kPinEnd;
    }
    return out;
}

std::vector<std::wstring> EffectivePins() {
    std::vector<WCHAR> buffer(32768);
    const size_t n =
        Wh_GetStringValue(kPinsValue, buffer.data(), buffer.size());
    const std::wstring saved(buffer.data(), std::min(n, buffer.size()));
    const size_t split = saved.find(kPinsSplit);
    if (split == std::wstring::npos || saved.back() != kPinsEnd ||
        saved.substr(0, split) != JoinPins(g_settings.pinnedApps)) {
        return g_settings.pinnedApps;
    }
    std::vector<std::wstring> list;
    for (size_t at = split + 1; at < saved.size() && list.size() < kMaxPins;) {
        const size_t end = saved.find(kPinEnd, at);
        if (end == std::wstring::npos) {
            break;
        }
        if (end > at) {
            list.push_back(saved.substr(at, end - at));
        }
        at = end + 1;
    }
    return list;
}

bool SavePins(const std::vector<std::wstring>& list) {
    const std::wstring value = JoinPins(g_settings.pinnedApps) + kPinsSplit +
                               JoinPins(list) + kPinsEnd;
    if (value.size() >= 32768 ||
        !Wh_SetStringValue(kPinsValue, value.c_str())) {
        Wh_Log(L"Apps: could not save the pinned apps");
        return false;
    }
    return true;
}

// How to write an open app as a pin: its app ID when the Start menu knows it,
// else its program. (An ID with a backslash would read as a path.) Empty = it
// cannot be pinned.
std::wstring PinText(const std::wstring& appId, const std::wstring& exe) {
    if (!appId.empty() && appId.find_first_of(L"\\/:") == std::wstring::npos) {
        IShellItem* item = nullptr;
        if (SUCCEEDED(SHCreateItemInKnownFolder(kAppsFolder, 0, appId.c_str(),
                                                IID_PPV_ARGS(&item)))) {
            item->Release();
            return appId;
        }
    }
    return exe;
}

void LoadPins() {
    g_pins.clear();
    for (const std::wstring& text : EffectivePins()) {
        g_pins.push_back(ResolvePin(text));
    }
    Wh_Log(L"Apps: %u pinned", static_cast<unsigned>(g_pins.size()));
}

// ---- Open windows (the ones the Windows taskbar would show) ----

using GetAppIdFn = LONG(WINAPI*)(HANDLE, UINT32*, PWSTR);

std::wstring PackagedAppId(HANDLE process) {
    static auto fn = reinterpret_cast<GetAppIdFn>(GetProcAddress(
        GetModuleHandleW(L"kernel32.dll"), "GetApplicationUserModelId"));
    WCHAR id[256];
    UINT32 len = ARRAYSIZE(id);
    return fn && fn(process, &len, id) == ERROR_SUCCESS ? std::wstring(id)
                                                        : std::wstring();
}

// The window's app ID and, when the app gave one, the program the taskbar
// would open again for it (AppUserModel.RelaunchCommand).
std::wstring WindowAppId(HWND hwnd, std::wstring* relaunch = nullptr) {
    std::wstring id;
    IPropertyStore* store = nullptr;
    if (SUCCEEDED(SHGetPropertyStoreForWindow(hwnd, IID_PPV_ARGS(&store)))) {
        id = PropString(store, kKeyAppId);
        if (relaunch) {
            PROPERTYKEY key = kKeyAppId;
            key.pid = 2;  // RelaunchCommand
            *relaunch = PropString(store, key);
        }
        store->Release();
    }
    return id;
}

// The program a relaunch command opens, when it is a program that exists:
// "C:\...\steam.exe" or C:\...\steam.exe -silent. Empty otherwise.
std::wstring RelaunchProgram(const std::wstring& command) {
    std::wstring path;
    if (!command.empty() && command[0] == L'"') {
        const size_t end = command.find(L'"', 1);
        if (end == std::wstring::npos)
            return {};
        path = command.substr(1, end - 1);
    } else {
        const size_t end = Lower(command).find(L".exe");
        if (end == std::wstring::npos)
            return {};
        path = command.substr(0, end + 4);
    }
    const DWORD attributes = GetFileAttributesW(path.c_str());
    if (attributes == INVALID_FILE_ATTRIBUTES ||
        (attributes & FILE_ATTRIBUTE_DIRECTORY) || !EndsWithText(path, L".exe"))
        return {};
    return path;
}

// Store apps live in an ApplicationFrameHost window; the app's own process owns
// a child of it.
BOOL CALLBACK FindHostedChild(HWND child, LPARAM param) {
    auto* pids = reinterpret_cast<DWORD*>(param);
    DWORD pid = 0;
    GetWindowThreadProcessId(child, &pid);
    if (pid && pid != pids[1]) {
        pids[0] = pid;
        return FALSE;
    }
    return TRUE;
}

WindowIdent Identify(HWND hwnd, DWORD pid, bool frame) {
    WindowIdent id;
    id.pid = pid;
    std::wstring relaunch;
    id.appId = WindowAppId(hwnd, &relaunch);
    DWORD realPid = pid;
    if (frame) {
        DWORD pids[2] = {0, pid};
        EnumChildWindows(hwnd, FindHostedChild, reinterpret_cast<LPARAM>(pids));
        if (pids[0]) {
            realPid = pids[0];
        }
    }
    HANDLE process =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, realPid);
    if (process) {
        WCHAR path[MAX_PATH * 2];
        DWORD size = ARRAYSIZE(path);
        if (QueryFullProcessImageNameW(process, 0, path, &size)) {
            id.exe = path;
        }
        if (id.appId.empty()) {
            id.appId = PackagedAppId(process);
        }
        CloseHandle(process);
    }
    // Some apps draw their window in a helper (Steam: steamwebhelper.exe) and
    // tell the taskbar which program opens them again (steam.exe). The window
    // then counts as that program, so it is pinned and opened as that one: the
    // helper alone opens nothing. Only for a program in the helper's folder or
    // one above it.
    if (!relaunch.empty() && !id.exe.empty()) {
        std::wstring host = RelaunchProgram(relaunch);
        const size_t slash = host.find_last_of(L'\\');
        if (slash != std::wstring::npos && !SameText(host, id.exe) &&
            Lower(id.exe).rfind(Lower(host.substr(0, slash + 1)), 0) == 0) {
            Wh_Log(L"Apps: %s shows its window for %s", id.exe.c_str(),
                   host.c_str());
            id.exe = std::move(host);
        }
    }
    return id;
}

bool IsCloaked(HWND hwnd) {
    DWORD cloaked = 0;
    return SUCCEEDED(DwmGetWindowAttribute(hwnd, kDwmCloaked, &cloaked,
                                           sizeof(cloaked))) &&
           cloaked != 0;
}

// True when the window would get a button on the Windows taskbar.
bool ShowsOnTaskbar(HWND hwnd, DWORD* pidOut) {
    if (!IsWindowVisible(hwnd) || GetWindowTextLengthW(hwnd) == 0) {
        return false;
    }
    const LONG ex = GetWindowLongW(hwnd, GWL_EXSTYLE);
    const bool appWindow = (ex & WS_EX_APPWINDOW) != 0;
    if (!appWindow && ((ex & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) ||
                       GetWindow(hwnd, GW_OWNER))) {
        return false;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!pid || pid == GetCurrentProcessId() || IsCloaked(hwnd)) {
        return false;
    }
    // Windows that cannot be seen: no size at all, or fully transparent (some
    // apps keep one like that for themselves). Clicking them would bring
    // nothing to the front.
    RECT rect{};
    if (!GetWindowRect(hwnd, &rect) || rect.right <= rect.left ||
        rect.bottom <= rect.top) {
        return false;
    }
    if (ex & WS_EX_LAYERED) {
        BYTE alpha = 255;
        DWORD flags = 0;
        if (GetLayeredWindowAttributes(hwnd, nullptr, &alpha, &flags) &&
            (flags & LWA_ALPHA) && alpha == 0) {
            return false;
        }
    }
    WCHAR cls[64];
    if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) > 0) {
        for (PCWSTR skip :
             {L"Progman", L"WorkerW", L"Shell_TrayWnd",
              L"Shell_SecondaryTrayWnd", L"Windows.UI.Core.CoreWindow"}) {
            if (wcscmp(cls, skip) == 0) {
                return false;
            }
        }
    }
    if (pidOut) {
        *pidOut = pid;
    }
    return true;
}

BOOL CALLBACK CollectTaskbarWindow(HWND hwnd, LPARAM param) {
    DWORD pid = 0;
    if (ShowsOnTaskbar(hwnd, &pid)) {
        reinterpret_cast<std::vector<std::pair<HWND, DWORD>>*>(param)
            ->push_back({hwnd, pid});
    }
    return TRUE;
}

// A window belongs to a pin with the same app ID, or (when one of them has no
// app ID) with the same program. Different app IDs on the same program stay
// apart (a browser's web apps).
bool PinMatches(const Pin& pin, const WindowIdent& id) {
    if (!pin.appId.empty() && !id.appId.empty()) {
        return SameText(pin.appId, id.appId);
    }
    return SameText(pin.exe, id.exe);
}

// The name the Start menu gives the app, else the program's; looked up once per
// app.
std::wstring AppName(const WindowIdent& id) {
    static std::unordered_map<std::wstring, std::wstring> s_names;
    const std::wstring key = Lower(!id.appId.empty() ? id.appId : id.exe);
    auto known = s_names.find(key);
    if (known != s_names.end()) {
        return known->second;
    }
    std::wstring name;
    IShellItem* item = nullptr;
    if (!id.appId.empty() &&
        SUCCEEDED(SHCreateItemInKnownFolder(kAppsFolder, 0, id.appId.c_str(),
                                            IID_PPV_ARGS(&item)))) {
        PWSTR text = nullptr;
        if (SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &text))) {
            name = text;
            CoTaskMemFree(text);
        }
        item->Release();
    }
    if (name.empty()) {
        name = FileStem(id.exe.empty() ? id.appId : id.exe);
    }
    s_names[key] = name;
    return name;
}

enum class AppsChange { None, Redraw, Relayout };

// Rebuilds g_apps from the pins and the open windows. Cheap (one EnumWindows;
// each window is identified once). Says what the dock has to do about it.
AppsChange RebuildApps() {
    g_appsDirty = false;
    std::vector<std::pair<HWND, DWORD>> windows;
    EnumWindows(CollectTaskbarWindow, reinterpret_cast<LPARAM>(&windows));
    const HWND foreground = GetForegroundWindow();

    std::vector<DockApp> apps;
    for (size_t i = 0; i < g_pins.size(); ++i) {
        const Pin& pin = g_pins[i];
        DockApp app;
        app.pin = static_cast<int>(i);
        app.appId = pin.appId;
        app.exe = pin.exe;
        app.name = pin.name;
        app.icon = pin.icon;
        app.iconAlt = pin.exe;
        app.launch = pin.launch;
        apps.push_back(std::move(app));
    }
    std::unordered_map<HWND, WindowIdent> idents;
    std::unordered_map<std::wstring, UINT> seen;
    for (const auto& [hwnd, pid] : windows) {
        WCHAR cls[64] = L"";
        GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
        const bool frame = wcscmp(cls, L"ApplicationFrameWindow") == 0;
        WindowIdent id;
        auto known = g_idents.find(hwnd);
        if (known != g_idents.end() && known->second.pid == pid &&
            !(frame && known->second.appId.empty())) {
            id = known->second;
        } else {
            id = Identify(hwnd, pid, frame);
        }
        static uint64_t nextPosition = 0;
        if (!id.position)
            id.position = ++nextPosition;
        idents[hwnd] = id;

        int index = -1;
        for (size_t i = 0; i < g_pins.size(); ++i) {
            if (PinMatches(g_pins[i], id)) {
                index = static_cast<int>(i);
                break;
            }
        }
        if (index < 0) {
            if (!g_settings.showRunning) {
                continue;
            }
            std::wstring key = Lower(!id.appId.empty() ? id.appId : id.exe);
            if (key.empty()) {
                continue;
            }
            for (size_t i = g_pins.size(); i < apps.size(); ++i) {
                if (apps[i].key == key) {
                    index = static_cast<int>(i);
                    break;
                }
            }
            if (index < 0) {
                DockApp app;
                app.key = key;
                app.appId = id.appId;
                app.exe = id.exe;
                app.name = AppName(id);
                app.icon = id.appId.empty() ? id.exe : L"aumid:" + id.appId;
                app.iconAlt = id.exe;
                // Store apps only start through their app ID; programs through
                // their file.
                app.launch =
                    id.appId.find(L'!') != std::wstring::npos || id.exe.empty()
                        ? L"shell:AppsFolder\\" + id.appId
                        : id.exe;
                auto it = g_seen.find(key);
                app.order = it != g_seen.end() ? it->second : ++g_seenCounter;
                seen[key] = app.order;
                index = static_cast<int>(apps.size());
                apps.push_back(std::move(app));
            }
        }
        DockApp& app = apps[index];
        app.windows.push_back(hwnd);
        if (hwnd == foreground) {
            app.active = hwnd;
        }
    }
    for (auto& app : apps) {
        app.display = app.windows;
        std::sort(app.display.begin(), app.display.end(), [&](HWND a, HWND b) {
            return idents.at(a).position < idents.at(b).position;
        });
    }
    g_idents.swap(idents);
    g_seen.swap(
        seen);  // an app that closes goes to the end when it opens again
    std::stable_sort(
        apps.begin() + g_pins.size(), apps.end(),
        [](const DockApp& a, const DockApp& b) { return a.order < b.order; });

    AppsChange change = AppsChange::None;
    if (apps.size() != g_apps.size()) {
        change = AppsChange::Relayout;
    } else {
        for (size_t i = 0; i < apps.size(); ++i) {
            const DockApp& a = apps[i];
            const DockApp& b = g_apps[i];
            if (a.pin != b.pin || a.key != b.key || a.active != b.active ||
                a.display != b.display) {
                change = AppsChange::Redraw;
                break;
            }
        }
    }
    g_apps.swap(apps);
    return change;
}

// ---- Monitors ----

struct MonitorEntry {
    HMONITOR handle = nullptr;
    WCHAR device[CCHDEVICENAME]{};
    RECT rect{};
    bool primary = false;
};

BOOL CALLBACK CollectMonitor(HMONITOR monitor, HDC, LPRECT, LPARAM param) {
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof(mi);
    if (GetMonitorInfoW(monitor, &mi)) {
        MonitorEntry entry;
        entry.handle = monitor;
        wcscpy_s(entry.device, mi.szDevice);
        entry.rect = mi.rcMonitor;
        entry.primary = (mi.dwFlags & MONITORINFOF_PRIMARY) != 0;
        reinterpret_cast<std::vector<MonitorEntry>*>(param)->push_back(entry);
    }
    return TRUE;
}

std::vector<MonitorEntry> ListMonitors() {
    std::vector<MonitorEntry> list;
    EnumDisplayMonitors(nullptr, nullptr, CollectMonitor,
                        reinterpret_cast<LPARAM>(&list));
    return list;
}

// "\\.\DISPLAY2" -> 2; anything else -> 0.
int DisplayNumber(PCWSTR device) {
    PCWSTR digits = device + wcslen(device);
    while (digits > device && digits[-1] >= L'0' && digits[-1] <= L'9') {
        --digits;
    }
    if (*digits == 0 || digits - device < 7 ||
        _wcsnicmp(digits - 7, L"DISPLAY", 7) != 0) {
        return 0;
    }
    return _wtoi(digits);
}

// The screens as last logged: "\\.\DISPLAY1*,\\.\DISPLAY2" (* = primary).
// Logged on change only.
WCHAR g_monitorList[512]{};

void LogMonitorsIfChanged(const std::vector<MonitorEntry>& list) {
    WCHAR text[512] = L"";
    for (const MonitorEntry& m : list) {
        if (text[0]) {
            wcscat_s(text, L", ");
        }
        WCHAR one[96];
        swprintf_s(one, L"%s%s (%ldx%ld)", m.device, m.primary ? L" main" : L"",
                   m.rect.right - m.rect.left, m.rect.bottom - m.rect.top);
        wcscat_s(text, one);
    }
    if (wcscmp(text, g_monitorList) != 0) {
        wcscpy_s(g_monitorList, text);
        Wh_Log(L"Dock: screens: %s", text);
    }
}

// The screen from the "Screen" setting, by device name (handles change when
// screens come and go; names do not). Falls back to the primary screen, which
// also follows a new primary.
HMONITOR ChooseMonitor(const std::vector<MonitorEntry>& list) {
    LogMonitorsIfChanged(list);
    static int s_loggedMissing = -1;
    if (g_settings.monitor > 0) {
        for (const MonitorEntry& m : list) {
            if (DisplayNumber(m.device) == g_settings.monitor) {
                s_loggedMissing = -1;
                return m.handle;
            }
        }
        if (s_loggedMissing != g_settings.monitor) {
            Wh_Log(
                L"Dock: DISPLAY%d is not connected; using the main screen "
                L"until it is",
                g_settings.monitor);
            s_loggedMissing = g_settings.monitor;
        }
    }
    for (const MonitorEntry& m : list) {
        if (m.primary) {
            return m.handle;
        }
    }
    return MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
}

bool ReadMonitor(Geometry& g, HMONITOR monitor) {
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof(mi);
    if (!monitor || !GetMonitorInfoW(monitor, &mi)) {
        return false;
    }
    g.monitorHandle = monitor;
    g.monitor = mi.rcMonitor;
    g.work = mi.rcWork;
    wcscpy_s(g.device, mi.szDevice);
    UINT dpiX = DpiForMonitor(monitor);
    g.dpi = dpiX;
    g.scale = dpiX / 96.0f;
    return true;
}

// Sizes in physical px for the current settings and DPI. Position comes later.
void MeasureDock(Geometry& g) {
    const float h = static_cast<float>(g_settings.tileSize);
    const float pad = static_cast<float>(g_settings.padding);
    const float gap = static_cast<float>(g_settings.spacing);
    std::vector<float> widths = TileWidthsDip(h);

    // The apps come first: Start, the pins, a thin line, then open apps that
    // are not pinned.
    const int slots =
        (g_settings.showStart ? 1 : 0) + static_cast<int>(g_apps.size());
    const int firstOpen =
        (g_settings.showStart ? 1 : 0) + static_cast<int>(g_pins.size());
    const bool divider = g_settings.divider && !g_pins.empty() &&
                         g_apps.size() > g_pins.size();
    float appsWDip = 0;
    const int visible = std::count(std::begin(g_settings.hidden),
                                   std::end(g_settings.hidden), false);
    if (slots > 0) {
        appsWDip = slots * h + slots * gap +
                   (divider ? 1 + gap : 0);  // gap before the widgets
    }

    if (!visible && slots)
        appsWDip -= gap;
    // Cards: one bar; the apps and the widgets apart; or the apps and each
    // widget apart. A full-width bar is always one. Where a card ends and the
    // next begins: the padding of both and a wider gap, instead of the usual
    // one.
    const int cards =
        g_settings.fullWidth ? Settings::CardsOne : g_settings.cards;
    const float apart = 2 * pad + std::max(2 * gap, 6.0f) - gap;
    const bool appsApart =
        cards != Settings::CardsOne && slots > 0 && visible > 0;
    const bool widgetsApart = cards == Settings::CardsEach;
    float barWDip = 2 * pad + appsWDip + gap * std::max(0, visible - 1) +
                    (appsApart ? apart : 0) +
                    (widgetsApart ? apart * std::max(0, visible - 1) : 0);
    for (int id : g_settings.widgets) {
        if (!g_settings.hidden[id])
            barWDip += widths[id];
    }
    barWDip = std::max(barWDip, h);
    // Fit narrow displays without clipping the outermost app or widget.
    LONG available = g.monitor.right - g.monitor.left;
    if (available > 0)
        g.scale = std::min(g.scale, float(available) / (barWDip + 36.f));
    const float s = g.scale;
    const float barHDip = h + 2 * pad;
    const int contentW = static_cast<int>(std::lround(barWDip * s));
    int barW = contentW;
    const int barH = static_cast<int>(std::lround(barHDip * s));
    int side =
        static_cast<int>(std::lround(18 * s));  // room for the soft shadow
    const int top = static_cast<int>(std::lround(2 * s));
    const int bottom = static_cast<int>(std::lround(g_settings.distance * s));
    // Full width: the bar spans the screen with the bottom's gap at each side
    // (the window is the screen's width, so the shadow only shows where the gap
    // leaves room). The free room goes before the apps (centre: half; right:
    // all) or, justified, between the apps and the widgets.
    float appsShift = 0, widgetsShift = 0;
    if (g_settings.fullWidth && available > 2 * bottom + contentW) {
        side = bottom;
        barW = static_cast<int>(available) - 2 * bottom;
        const float room = static_cast<float>(barW - contentW);
        switch (g_settings.align) {
            case Settings::AlignLeft:
                break;
            case Settings::AlignRight:
                appsShift = room;
                break;
            case Settings::AlignJustify:
                widgetsShift = room;
                break;
            default:
                appsShift = std::round(room / 2);
                break;
        }
    }

    g.winW = barW + 2 * side;
    g.winH = top + barH + bottom;
    g.bar = D2D1::RectF(static_cast<float>(side), static_cast<float>(top),
                        static_cast<float>(side + barW),
                        static_cast<float>(top + barH));
    g.barRadius = std::fmin(g_settings.radius * s, barH / 2.0f);
    // Tile 12 / bar 18: the tile radius follows the bar's.
    g.tileRadius =
        std::fmin(12.0f * (g_settings.radius / 18.0f) * s, h * s / 2.0f);

    g.tiles.clear();
    g.apps.clear();
    g.dividerX = -1;
    g.cards.clear();
    float x = g.bar.left + appsShift + pad * s;
    const float y = g.bar.top + pad * s;
    for (int i = 0; i < slots; ++i) {
        if (divider && i == firstOpen) {
            g.dividerX = std::round(x) + 0.5f * s;
            x += (1 + gap) * s;
        }
        g.apps.push_back(D2D1::RectF(std::round(x), std::round(y),
                                     std::round(x + h * s),
                                     std::round(y + h * s)));
        x += (h + gap) * s;
    }
    if (appsApart) {
        g.cards.push_back(D2D1::RectF(g.bar.left, g.bar.top,
                                      g.apps.back().right + std::round(pad * s),
                                      g.bar.bottom));
        x += apart * s;
    }
    x += widgetsShift;
    // Keep stable IDs for hit testing, panel placement and partial repaints.
    g.tiles.resize(widths.size());
    float first = -1;
    for (int id : g_settings.widgets) {
        if (g_settings.hidden[id])
            continue;
        if (widgetsApart && first >= 0)
            x += apart * s;
        const float w = widths[id];
        g.tiles[id] = D2D1::RectF(std::round(x), std::round(y),
                                  std::round(x + w * s), std::round(y + h * s));
        if (first < 0)
            first = g.tiles[id].left;
        if (widgetsApart) {
            g.cards.push_back(D2D1::RectF(
                g.tiles[id].left - std::round(pad * s), g.bar.top,
                g.tiles[id].right + std::round(pad * s), g.bar.bottom));
        }
        x += (w + gap) * s;
    }
    if (appsApart && !widgetsApart && first >= 0) {
        g.cards.push_back(D2D1::RectF(first - std::round(pad * s), g.bar.top,
                                      g.bar.right, g.bar.bottom));
    }
    if (g.cards.empty())
        g.cards.push_back(g.bar);
    else {
        // Rounding may leave the last card a pixel short or long of the bar:
        // they end together.
        g.cards.front().left = g.bar.left;
        g.cards.back().right = g.bar.right;
    }
}

// ---- AppBar (reserved space) ----

void EnsureAppBar(DockScreen& screen) {
    HWND wnd = screen.wnd;
    if (screen.registered || !wnd) {
        return;
    }
    APPBARDATA abd{};
    abd.cbSize = sizeof(abd);
    abd.hWnd = wnd;
    abd.uCallbackMessage = g_msgAppBar;
    screen.registered = SHAppBarMessage(ABM_NEW, &abd) != 0;
    screen.reserving = false;
    screen.reserved = RECT{};
    if (!screen.registered) {
        Wh_Log(
            L"Dock: the shell refused the AppBar; maximised windows may cover "
            L"the dock");
    }
}

void RemoveAppBar(DockScreen& screen) {
    HWND wnd = screen.wnd;
    if (!screen.registered || !wnd) {
        return;
    }
    APPBARDATA abd{};
    abd.cbSize = sizeof(abd);
    abd.hWnd = wnd;
    SHAppBarMessage(ABM_REMOVE, &abd);
    screen.registered = false;
    screen.reserving = false;
    screen.reserved = RECT{};
}

// ABM_QUERYPOS + ABM_SETPOS for a strip `thickness` px tall at the bottom of
// `monitor`. Skips ABM_SETPOS when nothing changed (our own SETPOS causes
// WM_SETTINGCHANGE -> relayout).
RECT Reserve(DockScreen& screen, const RECT& monitor, int thickness) {
    APPBARDATA abd{};
    abd.cbSize = sizeof(abd);
    abd.hWnd = screen.wnd;
    abd.uEdge = ABE_BOTTOM;
    abd.rc = monitor;
    if (!SHAppBarMessage(ABM_QUERYPOS, &abd) || abd.rc.bottom <= monitor.top ||
        abd.rc.bottom > monitor.bottom) {
        Wh_Log(L"Dock: cannot query the monitor work area");
        return monitor;
    }
    abd.rc.top = abd.rc.bottom - thickness;
    if (screen.reserving && EqualRect(&abd.rc, &screen.reserved)) {
        return screen.reserved;
    }
    if (!SHAppBarMessage(ABM_SETPOS, &abd)) {
        Wh_Log(L"Dock: could not reserve space on this monitor");
        return monitor;
    }
    abd.rc.top = abd.rc.bottom - thickness;
    bool first = !screen.reserving;
    screen.reserving = true;
    screen.reserved = abd.rc;
    Wh_Log(L"Dock: space reserved, %d px at the bottom (y %ld..%ld)", thickness,
           abd.rc.top, abd.rc.bottom);
    if (first) {
        SetTimer(g_wnd.load(), kTimerRefit, kRefitMs, nullptr);
    }
    return abd.rc;
}

// Gives the strip back; stays registered for the shell's notifications (full
// screen, etc.).
void Unreserve(DockScreen& screen) {
    if (!screen.reserving) {
        return;
    }
    RemoveAppBar(screen);
    EnsureAppBar(screen);
    Wh_Log(L"Dock: reserved space given back");
    SetTimer(g_wnd.load(), kTimerRefit, kRefitMs, nullptr);
}

// Windows leaves already-maximised windows at their old size when the work area
// changes: stretch the ones on the dock's monitor to the new work area (same
// frame overhang).
BOOL CALLBACK CollectWindow(HWND hwnd, LPARAM param) {
    reinterpret_cast<std::vector<HWND>*>(param)->push_back(hwnd);
    return TRUE;
}

void RefitMaximized(const DockScreen& screen) {
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!g_haveGeo || !GetMonitorInfoW(screen.geo.monitorHandle, &mi)) {
        return;
    }
    const RECT work = mi.rcWork;
    std::vector<HWND> windows;
    EnumWindows(CollectWindow, reinterpret_cast<LPARAM>(&windows));
    DWORD me = GetCurrentProcessId();
    int moved = 0;
    for (HWND h : windows) {
        if (!IsWindowVisible(h) || !IsZoomed(h)) {
            continue;
        }
        DWORD pid = 0;
        GetWindowThreadProcessId(h, &pid);
        if (pid == me || MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST) !=
                             screen.geo.monitorHandle) {
            continue;
        }
        RECT r;
        if (!GetWindowRect(h, &r)) {
            continue;
        }
        int overhang = work.left - r.left;
        if (overhang < 0) {
            overhang = 0;
        }
        RECT target{work.left - overhang, r.top, work.right + overhang,
                    work.bottom + overhang};
        if (EqualRect(&target, &r)) {
            continue;
        }
        if (SetWindowPos(h, nullptr, target.left, target.top,
                         target.right - target.left, target.bottom - target.top,
                         SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER |
                             SWP_ASYNCWINDOWPOS)) {
            ++moved;
        }
    }
    if (moved > 0) {
        Wh_Log(L"Dock: %d maximised window(s) fitted to the new work area",
               moved);
    }
}

// ---- Drawing ----

bool EnsureSurface(Surface& surface, int w, int h) {
    if (surface.dc && surface.dib && w == surface.w && h == surface.h) {
        return true;
    }
    if (!surface.dc) {
        surface.dc = CreateCompatibleDC(nullptr);
        if (!surface.dc) {
            Wh_Log(L"Dock: CreateCompatibleDC failed");
            return false;
        }
    }
    if (surface.dib) {
        SelectObject(surface.dc, surface.old);
        DeleteObject(surface.dib);
        surface.dib = nullptr;
    }
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;  // top-down
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    surface.dib =
        CreateDIBSection(surface.dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!surface.dib) {
        Wh_Log(L"Dock: CreateDIBSection %dx%d failed", w, h);
        surface.w = surface.h = 0;
        return false;
    }
    surface.old = SelectObject(surface.dc, surface.dib);
    surface.w = w;
    surface.h = h;
    return true;
}

void ReleaseSurface(Surface& surface) {
    if (surface.dc) {
        if (surface.dib) {
            SelectObject(surface.dc, surface.old);
            DeleteObject(surface.dib);
        }
        DeleteDC(surface.dc);
    }
    surface = Surface{};
}

bool EnsureRenderTarget() {
    if (g_rt) {
        return true;
    }
    D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_DEFAULT,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                          D2D1_ALPHA_MODE_PREMULTIPLIED),
        96.0f, 96.0f);
    HRESULT hr = g_d2d->CreateDCRenderTarget(&props, &g_rt);
    if (FAILED(hr)) {
        Wh_Log(L"Dock: CreateDCRenderTarget failed (0x%08lX)", hr);
        return false;
    }
    hr = g_rt->CreateSolidColorBrush(D2D1::ColorF(0, 0, 0, 1), &g_brush);
    if (FAILED(hr)) {
        Wh_Log(L"Dock: CreateSolidColorBrush failed (0x%08lX)", hr);
        SafeRelease(g_rt);
        return false;
    }
    g_rt->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    // ClearType needs an opaque background; the layered window is not.
    g_rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    return true;
}

void FillRounded(const D2D1_RECT_F& r,
                 float radius,
                 const D2D1_COLOR_F& color) {
    g_brush->SetColor(color);
    g_rt->FillRoundedRectangle(D2D1::RoundedRect(r, radius, radius), g_brush);
}

// A 1 px line just inside the shape's edge.
void StrokeRounded(const D2D1_RECT_F& r,
                   float radius,
                   const D2D1_COLOR_F& color) {
    g_brush->SetColor(color);
    D2D1_RECT_F inner = D2D1::RectF(r.left + 0.5f, r.top + 0.5f, r.right - 0.5f,
                                    r.bottom - 0.5f);
    float rr = std::fmax(0.0f, radius - 0.5f);
    g_rt->DrawRoundedRectangle(D2D1::RoundedRect(inner, rr, rr), g_brush, 1.0f);
}

// While alive, drawing lands only outside a rounded shape: a shadow round a
// glass card must not darken the glass itself. Does nothing when `active` is
// false (or if the mask fails).
struct OutsideOnly {
    ID2D1PathGeometry* mask = nullptr;
    bool pushed = false;
    OutsideOnly(const D2D1_RECT_F& r, float radius, bool active) {
        if (!active || !g_d2d)
            return;
        ID2D1RectangleGeometry* all = nullptr;
        ID2D1RoundedRectangleGeometry* shape = nullptr;
        ID2D1GeometrySink* sink = nullptr;
        const D2D1_RECT_F big{r.left - 2000, r.top - 2000, r.right + 2000,
                              r.bottom + 2000};
        if (SUCCEEDED(g_d2d->CreateRectangleGeometry(big, &all)) &&
            SUCCEEDED(g_d2d->CreateRoundedRectangleGeometry(
                D2D1::RoundedRect(r, radius, radius), &shape)) &&
            SUCCEEDED(g_d2d->CreatePathGeometry(&mask)) &&
            SUCCEEDED(mask->Open(&sink)) &&
            SUCCEEDED(all->CombineWithGeometry(shape, D2D1_COMBINE_MODE_EXCLUDE,
                                               nullptr, sink)) &&
            SUCCEEDED(sink->Close())) {
            g_rt->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), mask),
                            nullptr);
            pushed = true;
        }
        if (sink)
            sink->Release();
        if (shape)
            shape->Release();
        if (all)
            all->Release();
    }
    // Outside several shapes that do not overlap (the dock's cards): a big
    // rectangle with the shapes in it, filled alternately, is everything but
    // them.
    ID2D1GeometryGroup* group = nullptr;
    OutsideOnly(const std::vector<D2D1_RECT_F>& shapes,
                float radius,
                bool active) {
        if (!active || !g_d2d || shapes.empty())
            return;
        std::vector<ID2D1Geometry*> parts;
        D2D1_RECT_F big = shapes.front();
        for (const auto& r : shapes) {
            big = {std::fmin(big.left, r.left), std::fmin(big.top, r.top),
                   std::fmax(big.right, r.right),
                   std::fmax(big.bottom, r.bottom)};
        }
        ID2D1RectangleGeometry* all = nullptr;
        bool ok = SUCCEEDED(g_d2d->CreateRectangleGeometry(
            {big.left - 2000, big.top - 2000, big.right + 2000,
             big.bottom + 2000},
            &all));
        if (ok)
            parts.push_back(all);
        for (const auto& r : shapes) {
            ID2D1RoundedRectangleGeometry* shape = nullptr;
            if (!ok || FAILED(g_d2d->CreateRoundedRectangleGeometry(
                           D2D1::RoundedRect(r, radius, radius), &shape))) {
                ok = false;
                break;
            }
            parts.push_back(shape);
        }
        if (ok && SUCCEEDED(g_d2d->CreateGeometryGroup(
                      D2D1_FILL_MODE_ALTERNATE, parts.data(),
                      UINT32(parts.size()), &group))) {
            g_rt->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), group),
                            nullptr);
            pushed = true;
        }
        for (auto* part : parts)
            part->Release();
    }
    ~OutsideOnly() {
        if (pushed)
            g_rt->PopLayer();
        if (mask)
            mask->Release();
        if (group)
            group->Release();
    }
    OutsideOnly(const OutsideOnly&) = delete;
    OutsideOnly& operator=(const OutsideOnly&) = delete;
};

// ---- App icons (from the shell, kept per source and size) ----

struct AppIconCache {
    std::wstring source;
    int px = 0;
    ID2D1Bitmap* bitmap = nullptr;  // belongs to g_rt
    ULONGLONG retryAt = 0;  // a stand-in icon: read the real one again then
};
std::vector<AppIconCache> g_icons;
constexpr int kIconSourcePx = 256;  // what the shell is asked for
IWICImagingFactory* g_wic = nullptr;

void DropIcons() {
    for (AppIconCache& icon : g_icons) {
        SafeRelease(icon.bitmap);
    }
    g_icons.clear();
}

void DropCovers();

// The render target is gone (or going): so are the bitmaps made on it.
void DropRenderTarget() {
    DropIcons();
    DropCovers();
    SafeRelease(g_brush);
    SafeRelease(g_rt);
}

// The shell image (large) scaled down to px x px with a high-quality filter.
ID2D1Bitmap* BitmapFromHbitmap(HBITMAP hbm, int px) {
    if (!g_wic || !g_rt) {
        return nullptr;
    }
    // Shell images carry premultiplied alpha; a few old icons have none at all
    // (all zero).
    WICBitmapAlphaChannelOption alpha = WICBitmapUsePremultipliedAlpha;
    DIBSECTION ds{};
    if (GetObjectW(hbm, sizeof(ds), &ds) == sizeof(ds) &&
        ds.dsBm.bmBitsPixel == 32 && ds.dsBm.bmBits) {
        const BYTE* bits = static_cast<const BYTE*>(ds.dsBm.bmBits);
        const size_t count =
            static_cast<size_t>(ds.dsBm.bmWidth) * std::abs(ds.dsBm.bmHeight);
        bool any = false;
        for (size_t i = 0; i < count && !any; ++i) {
            any = bits[i * 4 + 3] != 0;
        }
        if (!any) {
            alpha = WICBitmapIgnoreAlpha;
        }
    }
    ID2D1Bitmap* bitmap = nullptr;
    IWICBitmap* wic = nullptr;
    IWICFormatConverter* converter = nullptr;
    IWICBitmapScaler* scaler = nullptr;
    // Premultiplied first, then scaled: the filter then mixes colours without
    // dark fringes.
    if (SUCCEEDED(g_wic->CreateBitmapFromHBITMAP(hbm, nullptr, alpha, &wic)) &&
        SUCCEEDED(g_wic->CreateFormatConverter(&converter)) &&
        SUCCEEDED(converter->Initialize(wic, GUID_WICPixelFormat32bppPBGRA,
                                        WICBitmapDitherTypeNone, nullptr, 0,
                                        WICBitmapPaletteTypeCustom)) &&
        SUCCEEDED(g_wic->CreateBitmapScaler(&scaler)) &&
        SUCCEEDED(scaler->Initialize(converter, px, px,
                                     WICBitmapInterpolationModeFant))) {
        g_rt->CreateBitmapFromWicBitmap(scaler, nullptr, &bitmap);
    }
    SafeRelease(scaler);
    SafeRelease(converter);
    SafeRelease(wic);
    return bitmap;
}

// A Store app's logo straight from its package ("aumid:Family_publisher!App").
// The shell draws these icons with a 64-bit-only handler, so in the 32-bit dock
// process (Windhawk 1.7) it returns the generic file icon instead. The
// package's logo is read on a short-lived MTA thread (the WinRT calls wait, and
// this thread is the UI's STA). Empty if anything fails.
std::vector<BYTE> PackageLogoBytes(const std::wstring& aumid) {
    std::vector<BYTE> bytes;
    const size_t bang = aumid.find(L'!');
    if (bang == std::wstring::npos || bang == 0) {
        return bytes;
    }
    try {
        std::thread([&] {
            struct Apartment {
                bool on =
                    SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED));
                ~Apartment() {
                    if (on)
                        CoUninitialize();
                }
            } apartment;
            try {
                namespace ws = winrt::Windows::Storage::Streams;
                winrt::Windows::Management::Deployment::PackageManager manager;
                for (auto package :
                     manager.FindPackagesForUser(L"", aumid.substr(0, bang))) {
                    for (auto entry : package.GetAppListEntries()) {
                        if (_wcsicmp(entry.AppUserModelId().c_str(),
                                     aumid.c_str()) != 0) {
                            continue;
                        }
                        auto stream =
                            entry.DisplayInfo()
                                .GetLogo(
                                    winrt::Windows::Foundation::Size{256, 256})
                                .OpenReadAsync()
                                .get();
                        const uint64_t size = stream.Size();
                        if (size == 0 || size > 4 * 1024 * 1024) {
                            return;
                        }
                        ws::DataReader reader(stream);
                        reader.LoadAsync(static_cast<uint32_t>(size)).get();
                        bytes.resize(static_cast<size_t>(size));
                        reader.ReadBytes(bytes);
                        return;
                    }
                }
            } catch (winrt::hresult_error const& e) {
                Wh_Log(L"Apps: no package logo for %s (0x%08lX)", aumid.c_str(),
                       static_cast<unsigned long>(e.code()));
                bytes.clear();
            } catch (...) {
                bytes.clear();
            }
        }).join();
    } catch (const std::exception&) {
        Wh_Log(L"Apps: no thread to read the logo of %s", aumid.c_str());
    }
    return bytes;
}

// Image bytes (PNG and the like) as a px x px bitmap, fitted inside the square.
ID2D1Bitmap* BitmapFromBytes(std::vector<BYTE>& bytes, int px) {
    if (bytes.empty() || !g_wic || !g_rt) {
        return nullptr;
    }
    ID2D1Bitmap* bitmap = nullptr;
    IWICStream* stream = nullptr;
    IWICBitmapDecoder* decoder = nullptr;
    IWICBitmapFrameDecode* frame = nullptr;
    IWICFormatConverter* converter = nullptr;
    IWICBitmapScaler* scaler = nullptr;
    UINT w = 0, h = 0;
    if (SUCCEEDED(g_wic->CreateStream(&stream)) &&
        SUCCEEDED(stream->InitializeFromMemory(
            bytes.data(), static_cast<DWORD>(bytes.size()))) &&
        SUCCEEDED(g_wic->CreateDecoderFromStream(
            stream, nullptr, WICDecodeMetadataCacheOnDemand, &decoder)) &&
        SUCCEEDED(decoder->GetFrame(0, &frame)) &&
        SUCCEEDED(frame->GetSize(&w, &h)) && w > 0 && h > 0 &&
        SUCCEEDED(g_wic->CreateFormatConverter(&converter)) &&
        SUCCEEDED(converter->Initialize(frame, GUID_WICPixelFormat32bppPBGRA,
                                        WICBitmapDitherTypeNone, nullptr, 0,
                                        WICBitmapPaletteTypeCustom))) {
        // Store logos sit in a lot of empty margin (sized for tiles): keep only
        // what is drawn, so they fill the slot like the other apps' icons.
        std::vector<BYTE> pixels(static_cast<size_t>(w) * h * 4);
        WICRect crop{0, 0, INT(w), INT(h)};
        if (SUCCEEDED(converter->CopyPixels(nullptr, w * 4,
                                            static_cast<UINT>(pixels.size()),
                                            pixels.data()))) {
            int left = INT(w), top = INT(h), right = -1, bottom = -1;
            for (UINT y = 0; y < h; ++y) {
                const BYTE* row = &pixels[static_cast<size_t>(y) * w * 4];
                for (UINT x = 0; x < w; ++x) {
                    if (row[x * 4 + 3] >
                        24) {  // ignore faint glow and anti-aliasing dust
                        left = std::min(left, INT(x));
                        right = std::max(right, INT(x));
                        top = std::min(top, INT(y));
                        bottom = std::max(bottom, INT(y));
                    }
                }
            }
            if (right >= left && bottom >= top) {
                // Square around the drawn part, so the logo keeps its
                // proportions, with the small margin desktop icons have inside
                // their own image (about 6% each side).
                const int side = int(std::lround(
                    std::max(right - left + 1, bottom - top + 1) * 1.12));
                const int cx = (left + right + 1) / 2,
                          cy = (top + bottom + 1) / 2;
                crop.X =
                    std::clamp(cx - side / 2, 0, std::max(0, INT(w) - side));
                crop.Y =
                    std::clamp(cy - side / 2, 0, std::max(0, INT(h) - side));
                crop.Width = std::min(side, INT(w));
                crop.Height = std::min(side, INT(h));
            }
        }
        IWICBitmapClipper* clipper = nullptr;
        IWICBitmapSource* source = converter;
        if (SUCCEEDED(g_wic->CreateBitmapClipper(&clipper)) &&
            SUCCEEDED(clipper->Initialize(converter, &crop))) {
            source = clipper;
        }
        const UINT cw = source == clipper ? UINT(crop.Width) : w;
        const UINT ch = source == clipper ? UINT(crop.Height) : h;
        const double k = static_cast<double>(px) / std::max(cw, ch);
        const UINT tw =
            std::max<UINT>(1, static_cast<UINT>(std::lround(cw * k)));
        const UINT th =
            std::max<UINT>(1, static_cast<UINT>(std::lround(ch * k)));
        if (SUCCEEDED(g_wic->CreateBitmapScaler(&scaler)) &&
            SUCCEEDED(scaler->Initialize(source, tw, th,
                                         WICBitmapInterpolationModeFant))) {
            g_rt->CreateBitmapFromWicBitmap(scaler, nullptr, &bitmap);
        }
        SafeRelease(clipper);
    }
    SafeRelease(scaler);
    SafeRelease(converter);
    SafeRelease(frame);
    SafeRelease(decoder);
    SafeRelease(stream);
    return bitmap;
}

// True when the shell gives a program only the generic program icon (a plain
// square window): its file is being replaced (Spotify updating itself) or
// cannot be read right now.
bool GenericProgramIcon(const std::wstring& path) {
    if (!EndsWithText(path, L".exe"))
        return false;
    SHFILEINFOW own{}, generic{};
    if (!SHGetFileInfoW(path.c_str(), 0, &own, sizeof(own),
                        SHGFI_SYSICONINDEX) ||
        !SHGetFileInfoW(L"lumen.exe", FILE_ATTRIBUTE_NORMAL, &generic,
                        sizeof(generic),
                        SHGFI_SYSICONINDEX | SHGFI_USEFILEATTRIBUTES))
        return false;
    return own.iIcon == generic.iIcon;
}

// The icon an open window shows (what the Windows taskbar draws), as a
// px x px bitmap. Null if it has none.
ID2D1Bitmap* WindowIconBitmap(HWND hwnd, int px) {
    if (!hwnd || !g_wic || !g_rt)
        return nullptr;
    DWORD_PTR result = 0;
    if (!SendMessageTimeoutW(hwnd, WM_GETICON, ICON_BIG, 0,
                             SMTO_ABORTIFHUNG | SMTO_BLOCK, 200, &result) ||
        !result) {
        result = GetClassLongPtrW(hwnd, GCLP_HICON);
    }
    if (!result)
        return nullptr;
    ID2D1Bitmap* bitmap = nullptr;
    IWICBitmap* wic = nullptr;
    IWICFormatConverter* converter = nullptr;
    IWICBitmapScaler* scaler = nullptr;
    if (SUCCEEDED(g_wic->CreateBitmapFromHICON(reinterpret_cast<HICON>(result),
                                               &wic)) &&
        SUCCEEDED(g_wic->CreateFormatConverter(&converter)) &&
        SUCCEEDED(converter->Initialize(wic, GUID_WICPixelFormat32bppPBGRA,
                                        WICBitmapDitherTypeNone, nullptr, 0,
                                        WICBitmapPaletteTypeCustom)) &&
        SUCCEEDED(g_wic->CreateBitmapScaler(&scaler)) &&
        SUCCEEDED(scaler->Initialize(converter, px, px,
                                     WICBitmapInterpolationModeFant))) {
        g_rt->CreateBitmapFromWicBitmap(scaler, nullptr, &bitmap);
    }
    SafeRelease(scaler);
    SafeRelease(converter);
    SafeRelease(wic);
    return bitmap;
}

// "aumid:<id>" -> the Start menu's app; anything else -> a file.
ID2D1Bitmap* LoadShellIcon(const std::wstring& source, int px) {
    if (source.empty()) {
        return nullptr;
    }
    if (source.rfind(L"aumid:", 0) == 0) {
        auto logo = PackageLogoBytes(
            source.substr(6));  // Store apps (see PackageLogoBytes)
        if (ID2D1Bitmap* bitmap = BitmapFromBytes(logo, px)) {
            return bitmap;
        }
    }
    IShellItem* item = nullptr;
    HRESULT hr =
        source.rfind(L"aumid:", 0) == 0
            ? SHCreateItemInKnownFolder(kAppsFolder, 0, source.c_str() + 6,
                                        IID_PPV_ARGS(&item))
            : SHCreateItemFromParsingName(source.c_str(), nullptr,
                                          IID_PPV_ARGS(&item));
    if (FAILED(hr)) {
        return nullptr;
    }
    ID2D1Bitmap* bitmap = nullptr;
    IShellItemImageFactory* factory = nullptr;
    if (SUCCEEDED(item->QueryInterface(IID_PPV_ARGS(&factory)))) {
        HBITMAP hbm = nullptr;
        // Asked at its largest size: the shell's own scaling to small sizes is
        // blurry, so the icon is brought down to the slot here instead.
        if (SUCCEEDED(factory->GetImage(SIZE{kIconSourcePx, kIconSourcePx},
                                        SIIGBF_ICONONLY, &hbm)) &&
            hbm) {
            bitmap = BitmapFromHbitmap(hbm, px);
            DeleteObject(hbm);
        }
        factory->Release();
    }
    item->Release();
    return bitmap;
}

ID2D1Bitmap* IconFor(const DockApp& app, int px) {
    for (auto it = g_icons.begin(); it != g_icons.end(); ++it) {
        if (it->px == px && it->source == app.icon) {
            if (!it->retryAt || GetTickCount64() < it->retryAt)
                return it->bitmap;  // null = this app has no icon we can read
            SafeRelease(it->bitmap);  // a stand-in: try the real icon again
            g_icons.erase(it);
            break;
        }
    }
    if (g_icons.size() > 160) {
        DropIcons();  // DPI changes and many apps over a long day: start the
                      // cache again
    }
    AppIconCache icon;
    icon.source = app.icon;
    icon.px = px;
    // The program's file gives only the generic icon (it is being updated):
    // the open window's icon meanwhile, and the file again in a minute.
    const std::wstring& file =
        app.icon.rfind(L"aumid:", 0) == 0 ? app.iconAlt : app.icon;
    if (GenericProgramIcon(file)) {
        Wh_Log(L"Apps: %s gives the generic icon for now", file.c_str());
        icon.retryAt = GetTickCount64() + 60 * 1000;
        if (!app.windows.empty())
            icon.bitmap = WindowIconBitmap(app.windows.front(), px);
    }
    if (!icon.bitmap)
        icon.bitmap = LoadShellIcon(app.icon, px);
    if (!icon.bitmap && app.iconAlt != app.icon) {
        icon.bitmap = LoadShellIcon(app.iconAlt, px);
    }
    if (!icon.bitmap) {
        Wh_Log(L"Apps: no icon for %s", app.name.c_str());
    }
    g_icons.push_back(icon);
    return icon.bitmap;
}

// ---- App slots in the bar ----

D2D1_COLOR_F AccentColour() {
    const COLORREF c = g_settings.accent;
    return Rgba(GetRValue(c), GetGValue(c), GetBValue(c));
}

// The palette of the current theme (ApplyTheme). Kept under the old constant
// names.
D2D1_COLOR_F kFg = kDarkInk.fg, kDim = kDarkInk.dim, kFaint = kDarkInk.faint;
D2D1_COLOR_F kTrack = kDarkInk.track, kInput = kDarkInk.input,
             kHoverFill = kDarkInk.hover;
D2D1_COLOR_F kCard = kDarkInk.card, kCardLine = kDarkInk.cardLine,
             kOnAccent = kDarkInk.onAccent;

void ApplyTheme() {
    static const Theme* themes[] = {&kBlack,      &kWhite,      &kGlassDark,
                                    &kGlassClear, &kClearLight, &kClearDark};
    static const Palette* inks[] = {&kDarkInk,       &kLightInk, &kGlassDarkInk,
                                    &kGlassClearInk, &kLightInk, &kDarkInk};
    int id = std::clamp(g_settings.theme, 0, int(ARRAYSIZE(themes)) - 1);
    g_theme = *themes[id];
    const Palette& p = *inks[id];
    kFg = p.fg;
    kDim = p.dim;
    kFaint = p.faint;
    kTrack = p.track;
    kInput = p.input;
    kHoverFill = p.hover;
    kCard = p.card;
    kCardLine = p.cardLine;
    kOnAccent = p.onAccent;
}

int StartSlots() {
    return g_settings.showStart ? 1 : 0;
}

D2D1_COLOR_F Mix(const D2D1_COLOR_F& a, const D2D1_COLOR_F& b, float t);

// The Start button's mark: four panes in the accent colour, lit as one piece
// of glass: one gradient across all four, light at the top left and deep at
// the bottom right, each pane with a fine light edge along its top.
void DrawStartMark(D2D1_POINT_2F c, float size) {
    const float gap = std::max(1.0f, std::round(size * 0.07f));
    const float t = (size - gap) / 2;
    const float left = std::round(c.x - size / 2);
    const float top = std::round(c.y - size / 2);
    const D2D1_COLOR_F accent = AccentColour();
    const D2D1_GRADIENT_STOP stops[] = {
        {0, Mix(Rgba(255, 255, 255), accent, .45f)},
        {.5f, accent},
        {1, Mix(Rgba(0, 0, 0), accent, .28f)}};
    winrt::com_ptr<ID2D1GradientStopCollection> collection;
    winrt::com_ptr<ID2D1LinearGradientBrush> brush;
    const bool shaded = SUCCEEDED(g_rt->CreateGradientStopCollection(
                            stops, 3, collection.put())) &&
                        SUCCEEDED(g_rt->CreateLinearGradientBrush(
                            D2D1::LinearGradientBrushProperties(
                                D2D1::Point2F(left, top),
                                D2D1::Point2F(left + size, top + size)),
                            collection.get(), brush.put()));
    const float radius = t * 0.2f;
    for (int row = 0; row < 2; ++row) {
        for (int col = 0; col < 2; ++col) {
            const float x = left + col * (t + gap);
            const float y = top + row * (t + gap);
            const D2D1_RECT_F pane = D2D1::RectF(x, y, x + t, y + t);
            if (shaded)
                g_rt->FillRoundedRectangle(
                    D2D1::RoundedRect(pane, radius, radius), brush.get());
            else
                FillRounded(pane, radius, accent);
            g_brush->SetColor(Rgba(255, 255, 255, .35f));
            g_rt->DrawLine(D2D1::Point2F(x + radius, y + .75f),
                           D2D1::Point2F(x + t - radius, y + .75f), g_brush,
                           1.0f);
        }
    }
}

// An app with no readable icon: a soft square with a small window drawn on it.
void DrawIconPlaceholder(const D2D1_RECT_F& r) {
    const float w = r.right - r.left;
    D2D1_COLOR_F soft = kFg;
    soft.a = 0.10f;
    FillRounded(r, w * 0.24f, soft);
    D2D1_RECT_F inner = D2D1::RectF(r.left + w * 0.24f, r.top + w * 0.28f,
                                    r.right - w * 0.24f, r.bottom - w * 0.28f);
    StrokeRounded(inner, w * 0.06f, kDim);
    g_brush->SetColor(kDim);
    g_rt->DrawLine(D2D1::Point2F(inner.left, inner.top + w * 0.12f),
                   D2D1::Point2F(inner.right, inner.top + w * 0.12f), g_brush,
                   1.0f);
}

struct NoticeId {
    UINT id;
    int64_t created;
    std::wstring key, name;
    bool operator==(const NoticeId&) const = default;
};
std::vector<NoticeId> g_notices;
bool HasBadge(const DockApp& app) {
    for (auto& n : g_notices) {
        if (SameText(n.key, app.appId))
            return true;
        if (!app.appId.empty() && !n.key.empty() &&
            app.appId.find(L'!') != std::wstring::npos &&
            n.key.find(L'!') != std::wstring::npos)
            continue;
        if (SameText(n.name, app.name) ||
            (!app.exe.empty() && SameText(n.name, FileStem(app.exe))))
            return true;
    }
    return false;
}

// Glass themes: a tile like an app icon on glass - a little lighter at the top,
// with a fine bright rim that fades towards the bottom.
void DrawGlassTile(const D2D1_RECT_F& r,
                   const D2D1_COLOR_F& fill,
                   const D2D1_COLOR_F& line) {
    const float radius = Geo().tileRadius;
    auto withAlpha = [](D2D1_COLOR_F c, float a) {
        c.a = std::clamp(a, 0.0f, 1.0f);
        return c;
    };
    const D2D1_COLOR_F top{fill.r * 0.9f + 0.1f, fill.g * 0.9f + 0.1f,
                           fill.b * 0.9f + 0.1f,
                           std::fmin(1.0f, fill.a + 0.06f)};
    const D2D1_GRADIENT_STOP fillStops[] = {{0.0f, top}, {1.0f, fill}};
    const D2D1_GRADIENT_STOP rimStops[] = {
        {0.0f, withAlpha(line, line.a * 2.2f)},
        {0.55f, line},
        {1.0f, withAlpha(line, line.a * 0.45f)}};
    const auto props = D2D1::LinearGradientBrushProperties(
        D2D1::Point2F(r.left, r.top), D2D1::Point2F(r.left, r.bottom));
    ID2D1GradientStopCollection* stops = nullptr;
    ID2D1LinearGradientBrush* brush = nullptr;
    if (SUCCEEDED(g_rt->CreateGradientStopCollection(fillStops, 2, &stops)) &&
        SUCCEEDED(g_rt->CreateLinearGradientBrush(props, stops, &brush))) {
        g_rt->FillRoundedRectangle(D2D1::RoundedRect(r, radius, radius), brush);
    } else {
        FillRounded(r, radius, fill);
    }
    SafeRelease(brush);
    SafeRelease(stops);
    const D2D1_RECT_F in{r.left + 0.5f, r.top + 0.5f, r.right - 0.5f,
                         r.bottom - 0.5f};
    const float rr = std::fmax(0.0f, radius - 0.5f);
    if (SUCCEEDED(g_rt->CreateGradientStopCollection(rimStops, 3, &stops)) &&
        SUCCEEDED(g_rt->CreateLinearGradientBrush(props, stops, &brush))) {
        g_rt->DrawRoundedRectangle(D2D1::RoundedRect(in, rr, rr), brush, 1.0f);
    } else {
        StrokeRounded(r, radius, line);
    }
    SafeRelease(brush);
    SafeRelease(stops);
}

void DrawTileShadow(const D2D1_RECT_F& tile, const Theme& t);
// Glass themes: the tile behind an app's icon or a widget, macOS style.
// Glass dark: a dark tile, lighter at the top, as if lit from above, with a
// fine highlight along the top, soft shading along the bottom and a small
// shadow under it. Glass clear ("light"): a pane of see-through glass, a
// little darker towards the bottom, with a bright rim, lit from the top left.
// Under the pointer it turns a little lighter.
void DrawIconPlate(const D2D1_RECT_F& p, float radius, bool light, bool hover) {
    const float s = Geo().scale;
    for (int i = 0; i < 3 && !light; ++i) {
        const float grow = (i + 1) * .8f * s;
        FillRounded({p.left - grow * .5f, p.top + 1.5f * s - grow * .2f,
                     p.right + grow * .5f, p.bottom + 1.5f * s + grow},
                    radius + grow,
                    Rgba(0, 0, 0, (light ? .07f : .12f) / (i + 1)));
    }
    const float lift = hover ? .08f : 0;
    const D2D1_GRADIENT_STOP fill[] = {
        {0, light   ? Rgba(255, 255, 255, .17f + lift)
            : hover ? Rgba(78, 78, 84)
                    : Rgba(62, 62, 67)},
        {1, light   ? Rgba(24, 24, 32, .14f + lift)
            : hover ? Rgba(42, 42, 46)
                    : Rgba(30, 30, 33)}};
    const D2D1_GRADIENT_STOP rim[] = {
        {0, Rgba(255, 255, 255, light ? .75f : .30f)},
        {.45f, Rgba(255, 255, 255, light ? .18f : .05f)},
        {1, light ? Rgba(255, 255, 255, .40f) : Rgba(0, 0, 0, .30f)}};
    const auto props = D2D1::LinearGradientBrushProperties(
        D2D1::Point2F(p.left, p.top), D2D1::Point2F(p.left, p.bottom));
    // The clear glass's rim catches the light from the top left.
    const auto rimProps = light ? D2D1::LinearGradientBrushProperties(
                                      D2D1::Point2F(p.left, p.top),
                                      D2D1::Point2F(p.right, p.bottom))
                                : props;
    winrt::com_ptr<ID2D1GradientStopCollection> stops;
    winrt::com_ptr<ID2D1LinearGradientBrush> brush;
    if (SUCCEEDED(g_rt->CreateGradientStopCollection(fill, 2, stops.put())) &&
        SUCCEEDED(
            g_rt->CreateLinearGradientBrush(props, stops.get(), brush.put())))
        g_rt->FillRoundedRectangle(D2D1::RoundedRect(p, radius, radius),
                                   brush.get());
    else
        FillRounded(p, radius, fill[1].color);
    stops = nullptr;
    brush = nullptr;
    const D2D1_RECT_F in{p.left + .5f, p.top + .5f, p.right - .5f,
                         p.bottom - .5f};
    if (SUCCEEDED(g_rt->CreateGradientStopCollection(rim, 3, stops.put())) &&
        SUCCEEDED(g_rt->CreateLinearGradientBrush(rimProps, stops.get(),
                                                  brush.put())))
        g_rt->DrawRoundedRectangle(
            D2D1::RoundedRect(in, radius - .5f, radius - .5f), brush.get(),
            1.0f);
}

void DrawAppSlots(const Theme& t) {
    const float s = Geo().scale;
    for (size_t i = 0; i < Geo().apps.size(); ++i) {
        const D2D1_RECT_F& r = Geo().apps[i];
        const float h = r.bottom - r.top;
        const bool over = static_cast<int>(i) == g_hoverApp;
        // Under the pointer: the tile lights up, or the icon grows, or nothing.
        const bool hovered =
            over && g_settings.hover == Settings::HoverHighlight;
        const float grow =
            over && g_settings.hover == Settings::HoverGrow ? 1.14f : 1.0f;
        DrawTileShadow(r, t);
        if (t.glass) {
            DrawIconPlate(r, Geo().tileRadius, t.lightPlates, hovered);
        } else {
            FillRounded(r, Geo().tileRadius, hovered ? t.tileHover : t.tile);
            StrokeRounded(r, Geo().tileRadius, t.tileLine);
            g_brush->SetColor(t.tileHighlight);
            g_rt->DrawLine(
                D2D1::Point2F(r.left + Geo().tileRadius, r.top + 1.5f),
                D2D1::Point2F(r.right - Geo().tileRadius, r.top + 1.5f),
                g_brush, 1.0f);
        }

        const D2D1_POINT_2F c =
            D2D1::Point2F((r.left + r.right) / 2, (r.top + r.bottom) / 2);
        const float icon = std::round((t.glass ? 0.56f : 0.5f) * h);
        const int start = StartSlots();
        if (static_cast<int>(i) < start) {
            DrawStartMark(c, std::round(icon * 0.82f * grow));
            continue;
        }
        const size_t index = i - start;
        if (index >= g_apps.size()) {
            continue;
        }
        const DockApp& app = g_apps[index];
        const bool running = !app.windows.empty();
        const bool marked = running && g_settings.marker != Settings::MarkerNone;
        const float lift = marked ? std::round(h * 0.035f) : 0.0f;
        const float shown = std::round(icon * grow);
        const float x = std::round(c.x - shown / 2);
        const float y = std::round(c.y - shown / 2 - lift);
        const D2D1_RECT_F iconRect = D2D1::RectF(x, y, x + shown, y + shown);
        if (ID2D1Bitmap* bitmap = IconFor(app, static_cast<int>(shown))) {
            g_rt->DrawBitmap(bitmap, iconRect, 1.0f,
                             D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        } else {
            DrawIconPlaceholder(iconRect);
        }
        if (HasBadge(app)) {
            const float d = std::round(h * .095f), x = r.right - h * .16f,
                        y = r.top + h * .16f;
            FillRounded({x - d - s, y - d - s, x + d + s, y + d + s}, d + s,
                        g_theme.noBar || g_theme.glass ? kCard : t.bar);
            FillRounded({x - d, y - d, x + d, y + d}, d, Rgba(255, 69, 58));
        }
        if (marked && g_settings.marker == Settings::MarkerBar) {
            // One short line under the icon, in the accent colour while the
            // app is in front.
            const float d = std::max(3 * s, std::round(h * .07f));
            const float bar = std::round(h * .3f);
            const float bottom =
                r.bottom - std::max(2 * s, std::round(h * .06f));
            FillRounded({c.x - bar / 2, bottom - d, c.x + bar / 2, bottom},
                        d / 2, app.active ? AccentColour() : kDim);
        } else if (marked) {
            const int count = int(app.display.size());
            const float d = std::max(3 * s, std::round(h * .075f));
            const float bar = std::round(h * .26f);
            const float gap = std::max(2 * s, std::round(h * .06f));
            const float natural =
                count * d + (count - 1) * gap + (app.active ? bar - d : 0);
            const float fit = std::min(1.f, h * .82f / std::max(1.f, natural));
            const float bottom =
                r.bottom - std::max(2 * s, std::round(h * .06f));
            float left = c.x - natural * fit / 2;
            for (auto window : app.display) {
                bool active = window == app.active;
                float width = (active ? bar : d) * fit;
                float height = std::min(d, width);
                float mid = bottom - d / 2;
                FillRounded(
                    {left, mid - height / 2, left + width, mid + height / 2},
                    height / 2, active ? AccentColour() : kDim);
                left += width + gap * fit;
            }
        }
    }
    if (Geo().dividerX >= 0 && !Geo().apps.empty()) {
        const D2D1_RECT_F& r = Geo().apps.front();
        const float mid = (r.top + r.bottom) / 2;
        const float half = (r.bottom - r.top) * 0.25f;
        g_brush->SetColor(t.barLine);
        g_rt->DrawLine(D2D1::Point2F(Geo().dividerX, mid - half),
                       D2D1::Point2F(Geo().dividerX, mid + half), g_brush,
                       std::fmax(1.0f, s));
    }
}

bool DockShown();
bool CursorOverDock();
void RefreshApps();
void ScheduleAppsRefresh();

// ---- Colours of the widgets and panels ----

// (kFg, kFaint, kTrack, kInput, kHoverFill, kCard, kCardLine, kOnAccent: see
// ApplyTheme)

D2D1_COLOR_F Alpha(D2D1_COLOR_F c, float a) {
    c.a *= a;
    return c;
}

// CSS color-mix(in srgb, a t, b).
D2D1_COLOR_F Mix(const D2D1_COLOR_F& a, const D2D1_COLOR_F& b, float t) {
    return D2D1_COLOR_F{a.r * t + b.r * (1 - t), a.g * t + b.g * (1 - t),
                        a.b * t + b.b * (1 - t), a.a * t + b.a * (1 - t)};
}

constexpr int kTileClock = 0;
constexpr int kTileControls = 1;
constexpr int kTileMusic = 2;
constexpr int kTileCalendar = 3;
constexpr int kTileWeather = 4;
constexpr int kTileTimer = 5;
constexpr int kWidgets = 6;

// The few words on screen follow the language of Windows (Portuguese or
// English).
bool g_pt = false;

PCWSTR Tr(PCWSTR en, PCWSTR pt) {
    return g_pt ? pt : en;
}

// ---- Text (DirectWrite) ----

IDWriteFactory* g_dwrite = nullptr;
WCHAR g_fontFamily[64] = L"Segoe UI Variable Text";

struct FormatEntry {
    int key;
    IDWriteTextFormat* format;
};
std::vector<FormatEntry> g_formats;

void DropFormats() {
    for (FormatEntry& f : g_formats) {
        SafeRelease(f.format);
    }
    g_formats.clear();
}

void PickFont() {
    IDWriteFontCollection* fonts = nullptr;
    UINT32 index = 0;
    BOOL exists = FALSE;
    if (g_dwrite &&
        SUCCEEDED(g_dwrite->GetSystemFontCollection(&fonts, FALSE)) && fonts) {
        fonts->FindFamilyName(g_fontFamily, &index, &exists);
        fonts->Release();
    }
    if (!exists) {
        Wh_Log(L"Dock: %s not installed; using Segoe UI", g_fontFamily);
        wcscpy_s(g_fontFamily, L"Segoe UI");
    }
}

// One format per size and weight, kept for the life of the dock.
IDWriteTextFormat* Format(float px, int weight) {
    const int key = static_cast<int>(std::lround(px * 8)) * 1000 + weight;
    for (const FormatEntry& f : g_formats) {
        if (f.key == key) {
            return f.format;
        }
    }
    if (!g_dwrite) {
        return nullptr;
    }
    if (g_formats.size() > 64) {
        DropFormats();  // DPI changes over a long day: start again
    }
    IDWriteTextFormat* format = nullptr;
    HRESULT hr = g_dwrite->CreateTextFormat(
        g_fontFamily, nullptr, static_cast<DWRITE_FONT_WEIGHT>(weight),
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, px, L"", &format);
    if (FAILED(hr)) {
        Wh_Log(L"Dock: CreateTextFormat failed (0x%08lX)", hr);
        return nullptr;
    }
    format->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    // Segoe UI Variable is a variable font: ask for the exact weight (500 has
    // no named style).
    IDWriteTextFormat3* format3 = nullptr;
    if (SUCCEEDED(format->QueryInterface(IID_PPV_ARGS(&format3)))) {
        DWRITE_FONT_AXIS_VALUE axis{DWRITE_FONT_AXIS_TAG_WEIGHT,
                                    static_cast<float>(weight)};
        format3->SetFontAxisValues(&axis, 1);
        format3->Release();
    }
    g_formats.push_back({key, format});
    return format;
}

// A laid-out piece of text. `width` and `height` are the ink box DirectWrite
// reports.
struct Text {
    IDWriteTextLayout* layout = nullptr;
    float width = 0;
    float height = 0;
    float baseline = 0;
    Text() = default;
    Text(const Text&) = delete;
    Text& operator=(const Text&) = delete;
    ~Text() { SafeRelease(layout); }
};

enum TextFlags : unsigned {
    kTabular = 1,  // digits of equal width
    kWrap = 2,  // several lines (else one line, cut with an ellipsis at maxW)
    kCentered = 4,  // lines centred inside maxW (with kWrap)
};

bool MakeText(Text& out,
              const std::wstring& text,
              float px,
              int weight,
              float maxW,
              unsigned flags = 0) {
    SafeRelease(out.layout);
    out.width = out.height = out.baseline = 0;
    IDWriteTextFormat* format = Format(px, weight);
    if (!format) {
        return false;
    }
    const float width = maxW > 0 ? maxW : 100000.0f;
    if (FAILED(g_dwrite->CreateTextLayout(
            text.c_str(), static_cast<UINT32>(text.size()), format, width,
            100000.0f, &out.layout))) {
        return false;
    }
    const DWRITE_TEXT_RANGE all{0, static_cast<UINT32>(text.size())};
    if (flags & kWrap) {
        out.layout->SetWordWrapping(DWRITE_WORD_WRAPPING_WRAP);
        if (flags & kCentered) {
            out.layout->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        }
    } else if (maxW > 0) {
        DWRITE_TRIMMING trimming{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
        IDWriteInlineObject* ellipsis = nullptr;
        if (SUCCEEDED(
                g_dwrite->CreateEllipsisTrimmingSign(format, &ellipsis))) {
            out.layout->SetTrimming(&trimming, ellipsis);
            ellipsis->Release();
        }
    }
    if (flags & kTabular) {
        IDWriteTypography* typography = nullptr;
        if (SUCCEEDED(g_dwrite->CreateTypography(&typography))) {
            typography->AddFontFeature(DWRITE_FONT_FEATURE{
                DWRITE_FONT_FEATURE_TAG_TABULAR_FIGURES, 1});
            out.layout->SetTypography(typography, all);
            typography->Release();
        }
    }
    DWRITE_TEXT_METRICS metrics{};
    if (SUCCEEDED(out.layout->GetMetrics(&metrics))) {
        out.width = std::fmin(metrics.width, width);
        out.height = metrics.height;
    }
    DWRITE_LINE_METRICS line{};
    UINT32 lines = 0;
    if (SUCCEEDED(out.layout->GetLineMetrics(&line, 1, &lines)) || lines > 0) {
        out.baseline = line.baseline;
    }
    return true;
}

void PaintText(const Text& text, float x, float y, const D2D1_COLOR_F& color) {
    if (!text.layout) {
        return;
    }
    g_brush->SetColor(color);
    g_rt->DrawTextLayout(D2D1::Point2F(x, y), text.layout, g_brush,
                         D2D1_DRAW_TEXT_OPTIONS_NONE);
}

// Top of the layout that centres it in a CSS line box (the glyphs sit in the
// middle of it).
float InLine(float lineTop, float lineHeight, const Text& text) {
    return lineTop + (lineHeight - text.height) / 2;
}

// ---- Icons (Lucide shapes, 24-unit boxes, stroke 2 with round ends) ----

enum IconId {
    kIconPlay,
    kIconPause,
    kIconPrev,
    kIconNext,
    kIconMusic,
    kIconCalendar,
    kIconChevronLeft,
    kIconChevronRight,
    kIconCount
};

struct IconPart {
    ID2D1Geometry* geometry;
    bool fill;
    bool stroke;
};
std::vector<IconPart> g_glyphs[kIconCount];
ID2D1StrokeStyle* g_round = nullptr;

ID2D1Geometry* PathOf(std::initializer_list<D2D1_POINT_2F> points,
                      bool closed) {
    ID2D1PathGeometry* path = nullptr;
    ID2D1GeometrySink* sink = nullptr;
    if (points.size() < 2 || FAILED(g_d2d->CreatePathGeometry(&path))) {
        return nullptr;
    }
    if (FAILED(path->Open(&sink))) {
        path->Release();
        return nullptr;
    }
    auto it = points.begin();
    sink->BeginFigure(
        *it, closed ? D2D1_FIGURE_BEGIN_FILLED : D2D1_FIGURE_BEGIN_HOLLOW);
    for (++it; it != points.end(); ++it) {
        sink->AddLine(*it);
    }
    sink->EndFigure(closed ? D2D1_FIGURE_END_CLOSED : D2D1_FIGURE_END_OPEN);
    HRESULT hr = sink->Close();
    sink->Release();
    if (FAILED(hr)) {
        path->Release();
        return nullptr;
    }
    return path;
}

ID2D1Geometry* RoundRectOf(float x, float y, float w, float h, float r) {
    ID2D1RoundedRectangleGeometry* geometry = nullptr;
    g_d2d->CreateRoundedRectangleGeometry(
        D2D1::RoundedRect(D2D1::RectF(x, y, x + w, y + h), r, r), &geometry);
    return geometry;
}

ID2D1Geometry* CircleOf(float cx, float cy, float r) {
    ID2D1EllipseGeometry* geometry = nullptr;
    g_d2d->CreateEllipseGeometry(D2D1::Ellipse(D2D1::Point2F(cx, cy), r, r),
                                 &geometry);
    return geometry;
}

void AddPart(IconId id,
             ID2D1Geometry* geometry,
             bool fill,
             bool stroke = true) {
    if (geometry) {
        g_glyphs[id].push_back({geometry, fill, stroke});
    }
}

void CreateGlyphs() {
    using D2D1::Point2F;
    D2D1_STROKE_STYLE_PROPERTIES props =
        D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND,
                                    D2D1_CAP_STYLE_ROUND, D2D1_LINE_JOIN_ROUND);
    if (FAILED(g_d2d->CreateStrokeStyle(props, nullptr, 0, &g_round))) {
        Wh_Log(L"Dock: CreateStrokeStyle failed; lines get square ends");
    }
    AddPart(kIconPlay,
            PathOf({Point2F(6, 3), Point2F(20, 12), Point2F(6, 21)}, true),
            true);
    AddPart(kIconPause, RoundRectOf(6, 4, 4, 16, 1), true);
    AddPart(kIconPause, RoundRectOf(14, 4, 4, 16, 1), true);
    AddPart(kIconPrev,
            PathOf({Point2F(19, 20), Point2F(9, 12), Point2F(19, 4)}, true),
            true);
    AddPart(kIconPrev, PathOf({Point2F(5, 19), Point2F(5, 5)}, false), false);
    AddPart(kIconNext,
            PathOf({Point2F(5, 4), Point2F(15, 12), Point2F(5, 20)}, true),
            true);
    AddPart(kIconNext, PathOf({Point2F(19, 5), Point2F(19, 19)}, false), false);
    AddPart(
        kIconMusic,
        PathOf({Point2F(9, 18), Point2F(9, 5), Point2F(21, 3), Point2F(21, 16)},
               false),
        false);
    AddPart(kIconMusic, CircleOf(6, 18, 3), false);
    AddPart(kIconMusic, CircleOf(18, 16, 3), false);
    AddPart(kIconCalendar, RoundRectOf(3, 4, 18, 18, 2), false);
    AddPart(kIconCalendar, PathOf({Point2F(8, 2), Point2F(8, 6)}, false),
            false);
    AddPart(kIconCalendar, PathOf({Point2F(16, 2), Point2F(16, 6)}, false),
            false);
    AddPart(kIconCalendar, PathOf({Point2F(3, 10), Point2F(21, 10)}, false),
            false);
    for (float y : {14.0f, 18.0f}) {
        for (float x : {8.0f, 12.0f, 16.0f}) {
            AddPart(kIconCalendar, CircleOf(x, y, 1.1f), true, false);
        }
    }
    AddPart(kIconChevronLeft,
            PathOf({Point2F(15, 18), Point2F(9, 12), Point2F(15, 6)}, false),
            false);
    AddPart(kIconChevronRight,
            PathOf({Point2F(9, 18), Point2F(15, 12), Point2F(9, 6)}, false),
            false);
}

void ReleaseGlyphs() {
    for (std::vector<IconPart>& parts : g_glyphs) {
        for (IconPart& part : parts) {
            SafeRelease(part.geometry);
        }
        parts.clear();
    }
    SafeRelease(g_round);
}

void DrawGlyph(IconId id,
               D2D1_POINT_2F center,
               float size,
               const D2D1_COLOR_F& color) {
    if (g_glyphs[id].empty()) {
        return;
    }
    D2D1_MATRIX_3X2_F old;
    g_rt->GetTransform(&old);
    const float k = size / 24.0f;
    g_rt->SetTransform(D2D1::Matrix3x2F::Scale(k, k) *
                       D2D1::Matrix3x2F::Translation(center.x - size / 2,
                                                     center.y - size / 2) *
                       old);
    g_brush->SetColor(color);
    for (const IconPart& part : g_glyphs[id]) {
        if (part.fill) {
            g_rt->FillGeometry(part.geometry, g_brush);
        }
        if (part.stroke) {
            g_rt->DrawGeometry(part.geometry, g_brush, 2.0f, g_round);
        }
    }
    g_rt->SetTransform(old);
}

// ---- Dates (in the language and format of Windows) ----

SYSTEMTIME g_now{};    // what the clock shows; set before each drawing
bool g_hour24 = true;  // from the Windows time format

void ReadTimeFormat() {
    WCHAR format[80] = L"";
    if (GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_STIMEFORMAT, format,
                        ARRAYSIZE(format))) {
        g_hour24 = wcschr(format, L'H') != nullptr;
    }
}

bool IsLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
}

int DaysInMonth(int y, int m) {  // m = 1..12
    static constexpr int kDays[12] = {31, 28, 31, 30, 31, 30,
                                      31, 31, 30, 31, 30, 31};
    return m == 2 && IsLeap(y) ? 29 : kDays[(m - 1) % 12];
}

int DayOfYear(const SYSTEMTIME& st) {
    int day = st.wDay;
    for (int m = 1; m < st.wMonth; ++m) {
        day += DaysInMonth(st.wYear, m);
    }
    return day;
}

// 0 = Sunday ... 6 = Saturday.
int WeekdayOf(int y, int m, int d) {
    SYSTEMTIME st{};
    st.wYear = static_cast<WORD>(y);
    st.wMonth = static_cast<WORD>(m);
    st.wDay = static_cast<WORD>(d);
    FILETIME ft;
    if (!SystemTimeToFileTime(&st, &ft) || !FileTimeToSystemTime(&ft, &st)) {
        return 0;
    }
    return st.wDayOfWeek;
}

int IsoWeeksInYear(int y) {
    auto p = [](int year) {
        return (year + year / 4 - year / 100 + year / 400) % 7;
    };
    return p(y) == 4 || p(y - 1) == 3 ? 53 : 52;
}

int IsoWeek(const SYSTEMTIME& st) {
    const int weekday = st.wDayOfWeek == 0 ? 7 : st.wDayOfWeek;  // Monday = 1
    const int week = (DayOfYear(st) - weekday + 10) / 7;
    if (week < 1) {
        return IsoWeeksInYear(st.wYear - 1);
    }
    if (week > IsoWeeksInYear(st.wYear)) {
        return 1;
    }
    return week;
}

std::wstring LocaleText(LCTYPE type) {
    WCHAR text[80] = L"";
    GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, type, text, ARRAYSIZE(text));
    return text;
}

std::wstring DateText(const SYSTEMTIME& st, DWORD flags) {
    WCHAR text[128] = L"";
    GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, flags, &st, nullptr, text,
                    ARRAYSIZE(text), nullptr);
    return text;
}

std::wstring Upper(std::wstring s) {
    if (!s.empty()) {
        CharUpperBuffW(s.data(), static_cast<DWORD>(s.size()));
    }
    return s;
}

std::wstring TwoDigits(int value) {
    WCHAR text[8];
    swprintf_s(text, L"%02d", value);
    return text;
}

// "14:05" (or "2:05" with the period apart when Windows uses 12 hours).
std::wstring HourMinute(const SYSTEMTIME& st, std::wstring* period) {
    int hour = st.wHour;
    std::wstring hh;
    if (g_hour24) {
        hh = TwoDigits(hour);
    } else {
        hh = std::to_wstring(hour % 12 ? hour % 12 : 12);
        if (period) {
            *period = LocaleText(hour < 12 ? LOCALE_S1159 : LOCALE_S2359);
        }
    }
    return hh + L":" + TwoDigits(st.wMinute);
}

// ---- Clock tile (day clock with a seconds ring) ----

struct Tick {
    D2D1_POINT_2F from;
    D2D1_POINT_2F to;
};

// 60 ticks along a rounded rectangle (inset m, corner radius r), clockwise from
// the top centre like a watch's seconds, each pointing inwards len px.
std::vector<Tick> RingTicks(float width,
                            float height,
                            float m,
                            float r,
                            float len,
                            int count = 60) {
    std::vector<Tick> ticks;
    const float w = width - 2 * m;
    const float h = height - 2 * m;
    if (w <= 0 || h <= 0) {
        return ticks;
    }
    const float rr = std::fmax(0.0f, std::fmin(r, std::fmin(w / 2, h / 2)));
    const float quarter = 3.14159265f * rr / 2;
    const float pi = 3.14159265f;
    struct Seg {
        float len;
        bool arc;
        float x, y, dx, dy, nx,
            ny;  // a line from (x, y) along (dx, dy), inward normal (nx, ny)
        float cx, cy, from;  // an arc around (cx, cy) from the angle `from`
    };
    const float L = m, T = m, R = m + w, B = m + h;
    const Seg segs[9] = {
        {w / 2 - rr, false, width / 2, T, 1, 0, 0, 1, 0, 0, 0},
        {quarter, true, 0, 0, 0, 0, 0, 0, R - rr, T + rr, -pi / 2},
        {h - 2 * rr, false, R, T + rr, 0, 1, -1, 0, 0, 0, 0},
        {quarter, true, 0, 0, 0, 0, 0, 0, R - rr, B - rr, 0},
        {w - 2 * rr, false, R - rr, B, -1, 0, 0, -1, 0, 0, 0},
        {quarter, true, 0, 0, 0, 0, 0, 0, L + rr, B - rr, pi / 2},
        {h - 2 * rr, false, L, B - rr, 0, -1, 1, 0, 0, 0, 0},
        {quarter, true, 0, 0, 0, 0, 0, 0, L + rr, T + rr, pi},
        {w / 2 - rr, false, L + rr, T, 1, 0, 0, 1, 0, 0, 0},
    };
    float total = 0;
    for (const Seg& seg : segs) {
        total += seg.len;
    }
    for (int i = 0; i < count; ++i) {
        float d = i * total / count;
        int k = 0;
        while (k < 8 && d > segs[k].len) {
            d -= segs[k++].len;
        }
        const Seg& seg = segs[k];
        float x, y, nx, ny;
        if (seg.arc) {
            const float a = seg.from + (rr > 0 ? d / rr : 0);
            const float c = std::cos(a);
            const float sn = std::sin(a);
            x = seg.cx + rr * c;
            y = seg.cy + rr * sn;
            nx = -c;
            ny = -sn;
        } else {
            x = seg.x + seg.dx * d;
            y = seg.y + seg.dy * d;
            nx = seg.nx;
            ny = seg.ny;
        }
        ticks.push_back(
            {D2D1::Point2F(x, y), D2D1::Point2F(x + nx * len, y + ny * len)});
    }
    return ticks;
}

// The "Flip" style: one card per digit, like the control buttons (same inset
// and colour), always 24 h. With the seconds on, two more cards show them
// instead of the ring.
void DrawFlipClock(const D2D1_RECT_F& r) {
    const float s = Geo().scale;
    const FlipLayout f = FlipLayoutDip(static_cast<float>(g_settings.tileSize));
    const int count = g_settings.secondsRing ? 6 : 4;
    const float cardW = f.cardW * s, cardH = f.cardH * s, gap = f.gap * s,
                middle = f.middle * s;
    const float total =
        count * cardW + (count / 2) * gap + (count / 2 - 1) * middle;
    float x = std::round((r.left + r.right - total) / 2);
    const float top = std::round((r.top + r.bottom - cardH) / 2);
    const float radius =
        std::round(f.cardW * 0.3f) * s;  // from the card's own width
    wchar_t digits[7];
    swprintf_s(digits, L"%02u%02u%02u", unsigned(g_now.wHour),
               unsigned(g_now.wMinute), unsigned(g_now.wSecond));
    Text digit;
    for (int i = 0; i < count; ++i) {
        FillRounded(D2D1::RectF(x, top, x + cardW, top + cardH), radius,
                    kInput);
        // The clock's own font (500). Centred on the digit's ink, not its line:
        // digits stand on the baseline and reach the cap height (0.7 of the
        // size in Segoe UI).
        const float px = std::round(cardH * 0.56f);
        MakeText(digit, std::wstring(1, digits[i]), px, 500, 0, kTabular);
        const float baseline = top + cardH / 2 + 0.35f * px;
        PaintText(digit, std::round(x + (cardW - digit.width) / 2),
                  std::round(baseline - digit.baseline), kFg);
        if (i % 2 && i + 1 < count) {
            // ":" between hours and minutes, and minutes and seconds: two dots
            // on the digits' middle (their ink is centred on the card), nothing
            // around them.
            const float cx = x + cardW + middle / 2, cy = top + cardH / 2;
            const float dot =
                std::fmax(1.0f, std::round(cardH * 0.045f * 2) / 2);
            const float apart = px * 0.2f;
            for (float dy : {-apart, apart})
                FillRounded(D2D1::RectF(cx - dot, cy + dy - dot, cx + dot,
                                        cy + dy + dot),
                            dot, kDim);
        }
        x += cardW + (i % 2 ? middle : gap);
    }
}

void DrawClockTile(const D2D1_RECT_F& r) {
    if (g_settings.flipClock) {
        DrawFlipClock(r);  // no ring: the seconds are cards of their own
        return;
    }
    const float s = Geo().scale;
    const float size =
        static_cast<float>(g_settings.tileSize);  // the tile height in DIPs
    const D2D1_COLOR_F accent = AccentColour();
    if (g_settings.secondsRing) {
        // Inside the tile's 1 px border, as an absolutely placed ring.
        const D2D1_RECT_F box =
            D2D1::RectF(r.left + s, r.top + s, r.right - s, r.bottom - s);
        const float m = std::fmax(3.0f, size * 0.07f) * s;
        const float len = std::fmax(2.5f, size * 0.065f) * s;
        const float width = std::fmax(1.2f, size * 0.022f) * s;
        const float radius = std::fmax(4.0f, size * 0.2f) * s;
        const std::vector<Tick> ticks = RingTicks(
            box.right - box.left, box.bottom - box.top, m, radius, len);
        const int second = g_now.wSecond;
        for (size_t i = 0; i < ticks.size(); ++i) {
            const int n = static_cast<int>(i);
            const bool lit = n <= second;
            // The newest tick is brightest; a minute's trail fades out behind
            // it.
            g_brush->SetColor(
                lit ? Alpha(accent,
                            std::fmax(0.28f, 1.0f - (second - n) / 48.0f))
                    : kTrack);
            g_rt->DrawLine(D2D1::Point2F(box.left + ticks[i].from.x,
                                         box.top + ticks[i].from.y),
                           D2D1::Point2F(box.left + ticks[i].to.x,
                                         box.top + ticks[i].to.y),
                           g_brush, width, g_round);
        }
    }

    // The digits are sized from the tile's width when it is fixed (75 px here).
    const float clockW = TileWidthsDip(size)[0];
    const float scale = std::fmin(size, clockW / (g_hour24 ? 1.95f : 2.45f));
    const bool day = g_settings.showDay;
    const float big = std::round(scale * (day ? 0.34f : 0.42f)) * s;
    const float small = std::fmax(9.0f, std::round(scale * 0.16f)) * s;

    std::wstring period;
    Text time, ampm;
    MakeText(time, HourMinute(g_now, &period), big, 500, 0, kTabular);
    float groupW = time.width;
    if (!period.empty()) {
        MakeText(ampm, period, std::round(big * 0.4f), 500, 0);
        groupW += 0.2f * big + ampm.width;
    }
    Text weekday, date;
    float dayW = 0;
    if (day) {
        const int index =
            (g_now.wDayOfWeek + 6) % 7;  // Monday first in the locale tables
        MakeText(weekday, Upper(LocaleText(LOCALE_SABBREVDAYNAME1 + index)),
                 small, 500, 0);
        MakeText(date,
                 std::to_wstring(g_now.wDay) + L" " +
                     LocaleText(LOCALE_SABBREVMONTHNAME1 + g_now.wMonth - 1),
                 small, 500, 0);
        dayW = weekday.width + 0.35f * small + date.width;
    }
    const float cx = (r.left + r.right) / 2;
    const float gap = day ? std::round(size * 0.04f) * s : 0;
    const float groupH = big + (day ? small + gap : 0);
    float y = std::round((r.top + r.bottom) / 2 - groupH / 2);
    if (day) {
        const float x = std::round(cx - dayW / 2);
        PaintText(weekday, x, InLine(y, small, weekday), accent);
        PaintText(date, x + weekday.width + 0.35f * small,
                  InLine(y, small, date), kDim);
        y += small + gap;
    }
    const float x = std::round(cx - groupW / 2);
    const float timeY = InLine(y, big, time);
    PaintText(time, x, timeY, kFg);
    if (!period.empty()) {
        PaintText(ampm, x + time.width + 0.2f * big,
                  timeY + time.baseline - ampm.baseline, kDim);
    }
}

// ---- Music: state (filled by the music thread, drawn by the dock) ----

enum class PlayStatus { Closed, Stopped, Paused, Playing, Changing };

struct OtherPlayer {
    std::wstring appId;
    std::wstring title;
    bool playing = false;
    bool operator==(const OtherPlayer&) const = default;
};

struct MusicState {
    bool known = false;   // the music thread has reported at least once
    bool active = false;  // there is a media session
    std::wstring appId;
    std::wstring title;
    std::wstring artist;
    std::wstring album;
    PlayStatus status = PlayStatus::Closed;
    int64_t positionMs = 0;
    int64_t durationMs = 0;
    int64_t updatedAt = 0;  // FILETIME ticks at which positionMs was true
    double rate = 1.0;
    bool canPlayPause = false;
    bool canNext = false;
    bool canPrevious = false;
    bool canSeek = false;
    UINT coverId = 0;  // a new number for each new cover
    std::shared_ptr<const std::vector<BYTE>> cover;  // premultiplied BGRA
    UINT coverW = 0;
    UINT coverH = 0;
    bool hasAccent = false;
    COLORREF accent = 0;  // the cover's dominant colour
    std::vector<OtherPlayer> others;
};

bool SameMusic(const MusicState& a, const MusicState& b) {
    return a.known == b.known && a.active == b.active && a.appId == b.appId &&
           a.title == b.title && a.artist == b.artist && a.album == b.album &&
           a.status == b.status && a.positionMs == b.positionMs &&
           a.durationMs == b.durationMs && a.updatedAt == b.updatedAt &&
           a.rate == b.rate && a.canPlayPause == b.canPlayPause &&
           a.canNext == b.canNext && a.canPrevious == b.canPrevious &&
           a.canSeek == b.canSeek && a.coverId == b.coverId &&
           a.others == b.others;
}

MusicState g_music;

bool HasTrack() {
    return g_music.active &&
           (!g_music.title.empty() || g_music.status == PlayStatus::Playing ||
            g_music.status == PlayStatus::Paused);
}

bool MusicPlaying() {
    return g_music.status == PlayStatus::Playing;
}

// The progress bar moves by itself only while something with a length plays.
bool ProgressMoving() {
    return HasTrack() && MusicPlaying() && g_music.durationMs > 0;
}

int64_t FileTimeNow() {
    FILETIME ft;
    GetSystemTimeAsFileTime(&ft);
    return static_cast<int64_t>(
        (static_cast<uint64_t>(ft.dwHighDateTime) << 32) | ft.dwLowDateTime);
}

// Where playback is now: the session reports the position only when it changes.
int64_t MusicPositionMs() {
    const int64_t duration = g_music.durationMs;
    if (duration <= 0) {
        return 0;
    }
    double position = static_cast<double>(g_music.positionMs);
    if (MusicPlaying() && g_music.updatedAt > 0) {
        position +=
            (FileTimeNow() - g_music.updatedAt) / 10000.0 * g_music.rate;
    }
    return std::clamp(static_cast<int64_t>(position), int64_t{0}, duration);
}

// The album colour, when the tile is tinted with it.
bool AlbumColour(D2D1_COLOR_F* out, bool popup = false) {
    if (!(popup ? g_settings.popupAccent : g_settings.albumAccent) ||
        !HasTrack() || !g_music.hasAccent) {
        return false;
    }
    *out = Rgba(GetRValue(g_music.accent), GetGValue(g_music.accent),
                GetBValue(g_music.accent));
    return true;
}

// "3:07" / "1:02:03"
std::wstring Duration(int64_t ms) {
    const int64_t total = std::max<int64_t>(0, ms / 1000);
    WCHAR text[32];
    if (total >= 3600) {
        swprintf_s(text, L"%lld:%02lld:%02lld", total / 3600,
                   (total % 3600) / 60, total % 60);
    } else {
        swprintf_s(text, L"%lld:%02lld", total / 60, total % 60);
    }
    return text;
}

// The app's name and icon: an app in the bar with the same ID or program, else
// the Start menu.
DockApp PlayerApp(const std::wstring& appId) {
    for (const DockApp& app : g_apps) {
        if (SameText(app.appId, appId) ||
            (!app.exe.empty() &&
             EndsWithText(app.exe, (L"\\" + appId).c_str()))) {
            return app;
        }
    }
    DockApp app;
    app.appId = appId;
    WindowIdent ident;
    ident.appId = appId;
    app.name = AppName(ident);
    app.icon = L"aumid:" + appId;
    app.iconAlt = app.icon;
    return app;
}

// ---- Music: cover bitmaps (scaled from the cover's pixels to the exact size
// drawn) ----

struct CoverBitmap {
    UINT coverId = 0;
    int px = 0;
    ID2D1Bitmap* bitmap = nullptr;
};
CoverBitmap g_coverBitmaps[2];  // the tile's and the panel's
int g_coverNext = 0;

void DropCovers() {
    for (CoverBitmap& c : g_coverBitmaps) {
        SafeRelease(c.bitmap);
        c = CoverBitmap{};
    }
}

ID2D1Bitmap* CoverAt(int px) {
    const std::vector<BYTE>* pixels = g_music.cover.get();
    if (!pixels || !g_wic || !g_rt || px <= 0 || g_music.coverW == 0 ||
        g_music.coverH == 0) {
        return nullptr;
    }
    for (const CoverBitmap& c : g_coverBitmaps) {
        if (c.coverId == g_music.coverId && c.px == px) {
            return c.bitmap;
        }
    }
    CoverBitmap& slot = g_coverBitmaps[g_coverNext];
    g_coverNext = (g_coverNext + 1) % 2;
    SafeRelease(slot.bitmap);
    slot.coverId = g_music.coverId;
    slot.px = px;
    IWICBitmap* source = nullptr;
    IWICBitmapClipper* clipper = nullptr;
    IWICBitmapScaler* scaler = nullptr;
    const UINT w = g_music.coverW;
    const UINT h = g_music.coverH;
    const UINT side = std::min(w, h);
    // The middle square (object-fit: cover), then the exact size with a good
    // filter.
    const WICRect crop{static_cast<INT>((w - side) / 2),
                       static_cast<INT>((h - side) / 2), static_cast<INT>(side),
                       static_cast<INT>(side)};
    if (SUCCEEDED(g_wic->CreateBitmapFromMemory(
            w, h, GUID_WICPixelFormat32bppPBGRA, w * 4,
            static_cast<UINT>(pixels->size()),
            const_cast<BYTE*>(pixels->data()), &source)) &&
        SUCCEEDED(g_wic->CreateBitmapClipper(&clipper)) &&
        SUCCEEDED(clipper->Initialize(source, &crop)) &&
        SUCCEEDED(g_wic->CreateBitmapScaler(&scaler)) &&
        SUCCEEDED(scaler->Initialize(clipper, px, px,
                                     WICBitmapInterpolationModeFant))) {
        g_rt->CreateBitmapFromWicBitmap(scaler, nullptr, &slot.bitmap);
    }
    SafeRelease(scaler);
    SafeRelease(clipper);
    SafeRelease(source);
    return slot.bitmap;
}

// The cover in a rounded square; else the player's icon (or a note) on a soft
// square.
void DrawCover(const D2D1_RECT_F& rect, float radius, bool showTrack) {
    const float size = rect.right - rect.left;
    ID2D1Bitmap* bitmap =
        showTrack ? CoverAt(static_cast<int>(std::lround(size))) : nullptr;
    if (bitmap) {
        ID2D1BitmapBrush* brush = nullptr;
        if (SUCCEEDED(g_rt->CreateBitmapBrush(bitmap, &brush))) {
            brush->SetTransform(
                D2D1::Matrix3x2F::Translation(rect.left, rect.top));
            g_rt->FillRoundedRectangle(D2D1::RoundedRect(rect, radius, radius),
                                       brush);
            brush->Release();
            return;
        }
    }
    FillRounded(rect, radius, kInput);
    const float glyph = std::round(size * 0.52f);
    const D2D1_POINT_2F c = D2D1::Point2F((rect.left + rect.right) / 2,
                                          (rect.top + rect.bottom) / 2);
    if (showTrack && !g_music.appId.empty()) {
        if (ID2D1Bitmap* icon =
                IconFor(PlayerApp(g_music.appId), static_cast<int>(glyph))) {
            const float x = std::round(c.x - glyph / 2);
            const float y = std::round(c.y - glyph / 2);
            g_rt->DrawBitmap(icon, D2D1::RectF(x, y, x + glyph, y + glyph),
                             1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            return;
        }
    }
    DrawGlyph(kIconMusic, c, glyph, kDim);
}

// Three bars; they stand still.
float EqualizerWidth(float height) {
    const float bar = std::fmax(2.0f, std::round(height / 5));
    return bar * 3 + 2 * std::fmax(1.0f, bar / 2);
}

void DrawEqualizer(float x,
                   float bottom,
                   float height,
                   bool playing,
                   const D2D1_COLOR_F& color) {
    const float bar = std::fmax(2.0f, std::round(height / 5));
    const float gap = std::fmax(1.0f, bar / 2);
    static constexpr float kPlaying[3] = {0.45f, 1.0f, 0.7f};
    for (int i = 0; i < 3; ++i) {
        const float h = std::round(height * (playing ? kPlaying[i] : 0.28f));
        const float left = x + i * (bar + gap);
        FillRounded(
            D2D1::RectF(left, bottom - std::fmax(h, bar), left + bar, bottom),
            1.0f, color);
    }
}

// ---- Music tile (now playing, "normal" format) ----

enum MusicPart {
    kPartNone = -1,
    kPartBody = 0,
    kPartPrev,
    kPartPlay,
    kPartNext
};

struct MusicTileLayout {
    D2D1_RECT_F cover{};
    float textLeft = 0;
    float textRight = 0;
    bool buttons = false;
    bool roomy = false;
    D2D1_RECT_F prev{};
    D2D1_RECT_F play{};
    D2D1_RECT_F next{};
    D2D1_RECT_F progress{};
};

MusicTileLayout LayoutMusicTile(const D2D1_RECT_F& r) {
    const float s = Geo().scale;
    const float size = static_cast<float>(g_settings.tileSize);
    MusicTileLayout l{};
    if (g_settings.format != Settings::Normal) {
        const float h = r.bottom - r.top, cy = (r.top + r.bottom) / 2;
        const float d = std::round(h * .66f);
        const float right = g_settings.format == Settings::Mini
                                ? (r.left + r.right + d) / 2
                                : r.right - .12f * h;
        l.play = D2D1::RectF(right - d, cy - d / 2, right, cy + d / 2);
        l.textLeft = r.left + h * .18f;
        l.buttons = HasTrack();
        l.textRight = (l.buttons ? l.play.left : r.right) - h * .1f;
        return l;
    }
    // The cover sits the same distance from the top, bottom and left edge
    // (inside the border).
    const float inset = std::fmax(3.0f, std::round(size * 0.13f));
    const float cover = size - 2 - inset * 2;
    const float gap = std::round(size * 0.16f) * s;
    const float right = std::round(size * 0.1f);
    const float btn = std::round(size * 0.56f) * s;
    const float left = r.left + std::round((1 + inset) * s);
    const float top = std::round((r.top + r.bottom) / 2 - cover * s / 2);
    l.cover = D2D1::RectF(left, top, left + std::round(cover * s),
                          top + std::round(cover * s));
    l.textLeft = l.cover.right + gap;
    // Nothing playing: no greyed-out buttons, so the words get the room.
    const bool idle = !HasTrack() && g_music.known;
    l.buttons = !idle;
    l.roomy = size >= 40;
    float x = r.right - (1 + right) * s;
    if (l.buttons) {
        const float cy = (r.top + r.bottom) / 2;
        auto place = [&](float w) {
            D2D1_RECT_F b = D2D1::RectF(x - w, cy - btn / 2, x, cy + btn / 2);
            x -= w;
            return b;
        };
        l.next = place(btn * 0.85f);
        l.play = place(btn);
        if (l.roomy) {
            l.prev = place(btn * 0.85f);
        }
        x -= gap;
    }
    l.textRight = x;
    // Under the words and buttons, clear of the cover, halfway between the
    // cover and the edge.
    const float bottom =
        r.bottom - (1 + std::fmax(2.0f, std::round(inset / 2))) * s;
    l.progress = D2D1::RectF(l.textLeft, bottom - 2 * s,
                             r.right - (1 + right + 2) * s, bottom);
    return l;
}

int MusicPartAt(int x, int y) {
    if (Geo().tiles.size() <= kTileMusic) {
        return kPartNone;
    }
    const D2D1_RECT_F& r = Geo().tiles[kTileMusic];
    if (x < r.left || x >= r.right || y < r.top || y >= r.bottom) {
        return kPartNone;
    }
    const MusicTileLayout l = LayoutMusicTile(r);
    auto in = [&](const D2D1_RECT_F& b) {
        return b.right > b.left && x >= b.left && x < b.right && y >= b.top &&
               y < b.bottom;
    };
    if (l.buttons) {
        if (l.roomy && in(l.prev)) {
            return kPartPrev;
        }
        if (in(l.play)) {
            return kPartPlay;
        }
        if (in(l.next)) {
            return kPartNext;
        }
    }
    return kPartBody;
}

bool MusicPartEnabled(int part) {
    if (!HasTrack()) {
        return false;
    }
    switch (part) {
        case kPartPrev:
            return g_music.canPrevious;
        case kPartPlay:
            return g_music.canPlayPause;
        case kPartNext:
            return g_music.canNext;
    }
    return false;
}

int g_hoverPart = kPartNone;  // the music tile's button under the pointer

void ProgressOutline(D2D1_RECT_F r,
                     float radius,
                     float fraction,
                     D2D1_COLOR_F colour) {
    const float weight = std::max(1.0f, 1.7f * Geo().scale);
    StrokeRounded(r, radius, kTrack);
    if (!(fraction > 0))
        return;
    auto ticks =
        RingTicks(r.right - r.left, r.bottom - r.top, 0, radius, 0, 100);
    if (ticks.empty())
        return;
    g_brush->SetColor(colour);
    for (int i = 0; i < std::min(100L, std::lround(100 * fraction)); ++i) {
        auto a = ticks[i].from, b = ticks[(i + 1) % 100].from;
        g_rt->DrawLine({r.left + a.x, r.top + a.y}, {r.left + b.x, r.top + b.y},
                       g_brush, weight);
    }
}

void DrawMusicTile(const D2D1_RECT_F& r, const D2D1_COLOR_F& accent) {
    const float s = Geo().scale;
    const float size = static_cast<float>(g_settings.tileSize);
    const MusicTileLayout l = LayoutMusicTile(r);
    const bool track = HasTrack();
    const float inset = std::fmax(3.0f, std::round(size * 0.13f));
    const float coverRadius =
        std::fmax(3 * s, Geo().tileRadius - (inset + 1) * s);
    if (g_settings.format == Settings::Mini) {
        const float h = r.bottom - r.top, cx = (r.left + r.right) / 2,
                    cy = (r.top + r.bottom) / 2;
        auto circle = [&](float d) {
            return D2D1::RectF(cx - d, cy - d, cx + d, cy + d);
        };
        DrawCover(circle(.35f * h), .35f * h, track);
        if (track) {
            FillRounded(circle(.22f * h), .22f * h,
                        Rgba(0, 0, 0, g_hoverPart == kPartPlay ? .65f : .45f));
            DrawGlyph(MusicPlaying() ? kIconPause : kIconPlay, {cx, cy},
                      .24f * h, kFg);
        }
        ProgressOutline(circle(.408f * h), .408f * h,
                        track && g_music.durationMs > 0
                            ? float(MusicPositionMs()) / g_music.durationMs
                            : 0,
                        accent);
        return;
    }
    if (g_settings.format == Settings::Normal)
        DrawCover(l.cover, coverRadius, track);

    // Title (with the equaliser) over the artist, the two lines centred as a
    // block.
    const float titlePx = std::fmax(10.0f, std::round(size * 0.27f)) * s;
    const float artistPx = std::fmax(9.0f, std::round(size * 0.22f)) * s;
    const float titleLine = titlePx * 1.25f;  // leading-tight
    const float artistLine = artistPx * 1.25f;
    const float top = (r.top + r.bottom) / 2 - (titleLine + artistLine) / 2;
    float x = l.textLeft;
    const float textW = std::fmax(0.0f, l.textRight - l.textLeft);
    if (track && g_settings.format == Settings::Normal) {
        const float eqH = std::round(size * 0.2f) * s;
        const float eqW = EqualizerWidth(eqH);
        DrawEqualizer(x, std::round(top + titleLine / 2 + eqH / 2), eqH,
                      MusicPlaying(), accent);
        x += eqW + 4 * s;
    }
    std::wstring title, artist;
    if (track) {
        title = !g_music.title.empty() ? g_music.title
                                       : PlayerApp(g_music.appId).name;
        artist = !g_music.artist.empty()  ? g_music.artist
                 : !g_music.album.empty() ? g_music.album
                                          : PlayerApp(g_music.appId).name;
    } else if (g_music.known) {
        title = Tr(L"Nothing playing", L"Nada a tocar");
        artist = Tr(L"Start a song or video", L"Põe música ou vídeo");
    } else {
        title = Tr(L"Connecting…", L"A ligar…");
        artist = Tr(L"Songs and videos", L"Músicas e vídeos");
    }
    Text t, a;
    MakeText(t, title, titlePx, 600, std::fmax(1.0f, l.textRight - x));
    MakeText(a, artist, artistPx, 400, std::fmax(1.0f, textW));
    PaintText(t, x, InLine(top, titleLine, t), kFg);
    PaintText(a, l.textLeft, InLine(top + titleLine, artistLine, a), kDim);

    if (l.buttons) {
        const float icon = std::round(size * 0.3f) * s;
        auto button = [&](int part, const D2D1_RECT_F& b, IconId glyph,
                          float iconSize) {
            const bool enabled = MusicPartEnabled(part);
            if (g_settings.format == Settings::Compact) {
                FillRounded(b, (b.bottom - b.top) / 2,
                            Alpha(accent, enabled ? 1.0f : .45f));
            }
            if (enabled && g_hoverPart == part) {
                const float rr =
                    std::fmin(b.right - b.left, b.bottom - b.top) / 2;
                FillRounded(b, rr, kHoverFill);
            }
            DrawGlyph(
                glyph,
                D2D1::Point2F((b.left + b.right) / 2, (b.top + b.bottom) / 2),
                iconSize, Alpha(kFg, enabled ? 1.0f : 0.35f));
        };
        if (l.roomy) {
            button(kPartPrev, l.prev, kIconPrev, icon * 0.85f);
        }
        button(kPartPlay, l.play, MusicPlaying() ? kIconPause : kIconPlay,
               icon);
        if (g_settings.format == Settings::Normal)
            button(kPartNext, l.next, kIconNext, icon * 0.85f);
    }

    // The progress bar: the only part that changes every second.
    if (track && g_music.durationMs > 0 && l.progress.right > l.progress.left) {
        const float h = l.progress.bottom - l.progress.top;
        FillRounded(l.progress, h / 2, kTrack);
        const float frac =
            static_cast<float>(MusicPositionMs()) / g_music.durationMs;
        if (frac > 0) {
            D2D1_RECT_F fill = l.progress;
            fill.right =
                fill.left + (l.progress.right - l.progress.left) * frac;
            FillRounded(fill, h / 2, accent);
        }
    }
}

// ---- The dock ----

// Clear themes: each tile casts its own small shadow ("0 6px 18px" in CSS,
// lighter).
void DrawTileShadow(const D2D1_RECT_F& tile, const Theme& t) {
    if (!t.noBar || t.shadowStrength <= 0)
        return;
    const float s = Geo().scale;
    constexpr int kLayers = 4;
    for (int i = 0; i < kLayers; ++i) {
        float grow = (i + 1) * 1.5f * s;
        D2D1_COLOR_F c = t.shadow;
        c.a =
            0.10f * t.shadowStrength * (1.0f - static_cast<float>(i) / kLayers);
        FillRounded({tile.left - grow * 0.5f, tile.top + 2 * s - grow * 0.3f,
                     tile.right + grow * 0.5f, tile.bottom + 2 * s + grow},
                    Geo().tileRadius + grow, c);
    }
}

// A rounded shape filled or outlined with a gradient from top to bottom.
// Falls back to the last colour if Direct2D refuses the brush.
void GradientRounded(const D2D1_RECT_F& rect,
                     float radius,
                     const D2D1_GRADIENT_STOP* stops,
                     UINT count,
                     bool outline) {
    winrt::com_ptr<ID2D1GradientStopCollection> collection;
    winrt::com_ptr<ID2D1LinearGradientBrush> brush;
    const auto props = D2D1::LinearGradientBrushProperties(
        D2D1::Point2F(rect.left, rect.top),
        D2D1::Point2F(rect.left, rect.bottom));
    if (FAILED(g_rt->CreateGradientStopCollection(stops, count,
                                                  collection.put())) ||
        FAILED(g_rt->CreateLinearGradientBrush(props, collection.get(),
                                               brush.put()))) {
        if (outline)
            StrokeRounded(rect, radius, stops[count - 1].color);
        else
            FillRounded(rect, radius, stops[count - 1].color);
        return;
    }
    const auto shape = D2D1::RoundedRect(rect, radius, radius);
    if (outline)
        g_rt->DrawRoundedRectangle(shape, brush.get(), 1.0f);
    else
        g_rt->FillRoundedRectangle(shape, brush.get());
}

// The glass bar, macOS style: the tint a little lighter at the top and the
// bottom than in the middle (a soft glow inside both edges), a fine light line
// along the top and the bottom, and only a faint line down the sides.
void DrawGlassBar(const D2D1_RECT_F& bar, float r, const Theme& t) {
    const bool light =
        t.bar.r > .5f;  // a light bar (none of the glass themes now)
    D2D1_COLOR_F mid = t.bar, edge = Mix(Rgba(255, 255, 255), t.bar, .12f);
    edge.a = t.bar.a + (light ? .10f : .06f);
    const D2D1_GRADIENT_STOP fill[] = {
        {0, edge}, {.28f, mid}, {.72f, mid}, {1, edge}};
    GradientRounded(bar, r, fill, 4, false);
    const float top = light ? .75f : .30f, side = light ? .22f : .07f,
                bottom = light ? .45f : .16f;
    const float edgeStop =
        std::clamp(r / std::max(1.f, bar.bottom - bar.top), .05f, .45f);
    const D2D1_GRADIENT_STOP rim[] = {{0, Rgba(255, 255, 255, top)},
                                      {edgeStop, Rgba(255, 255, 255, side)},
                                      {1 - edgeStop, Rgba(255, 255, 255, side)},
                                      {1, Rgba(255, 255, 255, bottom)}};
    GradientRounded(
        {bar.left + .5f, bar.top + .5f, bar.right - .5f, bar.bottom - .5f},
        r - .5f, rim, 4, true);
}

void DrawDockBase(const Theme& t) {
    const float s = Geo().scale;
    const D2D1_RECT_F& bar = Geo().bar;
    const float r = Geo().barRadius;

    // With auto-hide, the gap under the bar belongs to the dock for the mouse
    // (invisible, alpha 1): otherwise a pointer resting there "leaves" the
    // dock, it slides away, catches the pointer on the way down and comes
    // back up, again and again.
    if (g_settings.autoHide)
        g_rt->FillRectangle(D2D1::RectF(bar.left, bar.bottom - r, bar.right,
                                        static_cast<float>(Geo().winH)),
                            [&] {
                                g_brush->SetColor(Rgba(0, 0, 0, 1.0f / 255));
                                return g_brush;
                            }());

    if (t.noBar) {
        // Invisible, but the gaps between the tiles still belong to the dock
        // for the mouse.
        FillRounded(bar, r, Rgba(0, 0, 0, 1.0f / 255));
        return;
    }

    // One bar, or the cards ("Cards" setting). Between cards the gap still
    // belongs to the dock for the mouse, so moving from one card to the next
    // does not count as leaving.
    static const std::vector<D2D1_RECT_F> none;
    const auto& cards = Geo().cards.empty() ? none : Geo().cards;
    const bool several = cards.size() > 1;
    if (several)
        FillRounded(bar, r, Rgba(0, 0, 0, 1.0f / 255));
    const auto each = [&](auto&& draw) {
        if (cards.empty())
            draw(bar);
        else
            for (const auto& card : cards)
                draw(card);
    };

    // Soft shadow under each card ("0 10px 28px" in CSS), built from a few
    // widening layers. Only outside the cards: glass stays as clear as its
    // tint, and one card's shadow does not darken the next one. None on glass
    // (shadowStrength 0): nothing darkens the desktop round or between them.
    if (t.shadowStrength > 0) {
        std::vector<D2D1_RECT_F> shapes =
            cards.empty() ? std::vector<D2D1_RECT_F>{bar} : cards;
        OutsideOnly outside(shapes, r, t.glass || several);
        constexpr int kLayers = 8;
        each([&](const D2D1_RECT_F& card) {
            for (int i = 0; i < kLayers; ++i) {
                float grow = (i + 1) * 2.2f * s;
                D2D1_RECT_F rect = D2D1::RectF(
                    card.left - grow * 0.6f, card.top + 4 * s - grow * 0.3f,
                    card.right + grow * 0.6f, card.bottom + 4 * s + grow);
                D2D1_COLOR_F c = t.shadow;
                c.a = 0.12f * t.shadowStrength *
                      (1.0f - static_cast<float>(i) / kLayers);
                FillRounded(rect, r + grow, c);
            }
        });
    }

    each([&](const D2D1_RECT_F& card) {
        if (t.glass) {
            DrawGlassBar(card, r, t);
            return;
        }
        FillRounded(card, r, t.bar);
        StrokeRounded(card, r, t.barLine);
        // Top sheen, inset by the corner radius.
        g_brush->SetColor(t.barHighlight);
        g_rt->DrawLine(D2D1::Point2F(card.left + r, card.top + 1.5f),
                       D2D1::Point2F(card.right - r, card.top + 1.5f), g_brush,
                       1.0f);
    });
}

// Controls. COM callbacks only post messages. The dock thread owns all UI and
// audio state.
constexpr UINT kWmAudio = WM_APP + 13;
constexpr int kControlBase = 20;
struct AudioEvents final : IMMNotificationClient, IAudioEndpointVolumeCallback {
    std::atomic<ULONG> refs{1};
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void** out) override {
        if (!out)
            return E_POINTER;
        *out = nullptr;
        if (id == __uuidof(IUnknown) || id == __uuidof(IMMNotificationClient))
            *out = static_cast<IMMNotificationClient*>(this);
        else if (id == __uuidof(IAudioEndpointVolumeCallback))
            *out = static_cast<IAudioEndpointVolumeCallback*>(this);
        else
            return E_NOINTERFACE;
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG left = --refs;
        if (!left)
            delete this;
        return left;
    }
    HRESULT STDMETHODCALLTYPE
    OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA) override {
        if (auto wnd = g_wnd.load())
            PostMessageW(wnd, kWmAudio, 0, 0);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(EDataFlow flow,
                                                     ERole role,
                                                     LPCWSTR) override {
        if (flow == eRender && role == eMultimedia)
            if (auto wnd = g_wnd.load())
                PostMessageW(wnd, kWmAudio, 1, 0);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR, DWORD) override {
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE
    OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) override {
        return S_OK;
    }
};
AudioEvents* g_events = nullptr;
IMMDeviceEnumerator* g_outputs = nullptr;
IAudioEndpointVolume* g_volume = nullptr;
float g_level = 0;
BOOL g_muted = FALSE;
bool g_audioReady = false;
// Volume keys (see VolumeKeyProc).
HANDLE g_keyThread = nullptr;
DWORD g_keyThreadId = 0;
std::atomic<bool> g_eatVolumeKeys{
    false};  // the dock can change the volume itself
std::wstring g_outputName;
SYSTEM_POWER_STATUS g_power{};
bool g_powerValid = false;
HPOWERNOTIFY g_chargeNotify = nullptr, g_lightNotify = nullptr;
constexpr GUID kDisplayLight = {
    0x8ffee2c6,
    0x2d01,
    0x46be,
    {0xad, 0xb9, 0x39, 0x8a, 0xdd, 0xc5, 0xb4, 0xff}};
enum class Feedback { Volume, Light, Bluetooth };
void ShowFeedback(Feedback, int, const std::wstring& device = {});
void StopFeedback();
int g_lastLight = -1, g_lastLevel = -1;
bool g_lastMuted = false;
void VolumeFeedback(bool baseline = false) {
    if (!g_audioReady)
        return;
    int level = int(std::lround(100 * g_level));
    if (!baseline && (level != g_lastLevel || bool(g_muted) != g_lastMuted))
        ShowFeedback(Feedback::Volume, level);
    g_lastLevel = level;
    g_lastMuted = g_muted;
}

void ReadVolume() {
    g_audioReady = g_volume &&
                   SUCCEEDED(g_volume->GetMasterVolumeLevelScalar(&g_level)) &&
                   SUCCEEDED(g_volume->GetMute(&g_muted));
    g_eatVolumeKeys = g_audioReady && g_keyThread;
}
void BindOutput() {
    if (g_volume) {
        g_volume->UnregisterControlChangeNotify(g_events);
        SafeRelease(g_volume);
    }
    g_outputName.clear();
    g_audioReady = false;
    g_eatVolumeKeys = false;
    if (!g_outputs)
        return;
    winrt::com_ptr<IMMDevice> device;
    HRESULT hr =
        g_outputs->GetDefaultAudioEndpoint(eRender, eMultimedia, device.put());
    if (SUCCEEDED(hr)) {
        winrt::com_ptr<IPropertyStore> props;
        PROPVARIANT value{};
        constexpr PROPERTYKEY friendly = {
            {0xa45c254e,
             0xdf1c,
             0x4efd,
             {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}},
            14};
        if (SUCCEEDED(device->OpenPropertyStore(STGM_READ, props.put())) &&
            SUCCEEDED(props->GetValue(friendly, &value)) &&
            value.vt == VT_LPWSTR && value.pwszVal)
            g_outputName = value.pwszVal;
        PropVariantClear(&value);
        hr = device->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL,
                              nullptr, reinterpret_cast<void**>(&g_volume));
    }
    if (FAILED(hr)) {
        Wh_Log(L"Controls: audio unavailable (0x%08lX)", hr);
        return;
    }
    hr = g_volume->RegisterControlChangeNotify(g_events);
    if (FAILED(hr))
        Wh_Log(L"Controls: audio events unavailable (0x%08lX)", hr);
    ReadVolume();
}
void ReadPower() {
    g_powerValid =
        GetSystemPowerStatus(&g_power) != FALSE && g_power.BatteryFlag != 255;
}
bool HasBattery() {
    return g_powerValid && !(g_power.BatteryFlag & 128);
}
bool ChargeKnown() {
    return HasBattery() && g_power.BatteryLifePercent <= 100;
}
void HookVolumeKeys(bool on);
void RedrawTiles(bool clock,
                 bool music,
                 bool controls = false,
                 bool calendar = false,
                 bool timer = false);
void StartControls() {
    g_lastLight = -1;
    g_lightNotify = RegisterPowerSettingNotification(
        g_wnd.load(), &kDisplayLight, DEVICE_NOTIFY_WINDOW_HANDLE);
    ReadPower();
    constexpr GUID percent = {0xa7ad8041,
                              0xb45a,
                              0x4cae,
                              {0x87, 0xa3, 0xee, 0xcb, 0xb4, 0x68, 0xa9, 0xe1}};
    g_chargeNotify = RegisterPowerSettingNotification(
        g_wnd.load(), &percent, DEVICE_NOTIFY_WINDOW_HANDLE);
    if (!g_chargeNotify)
        Wh_Log(L"Controls: no battery events (%lu)", GetLastError());
    HRESULT hr =
        CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                         CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&g_outputs));
    if (FAILED(hr)) {
        Wh_Log(L"Controls: audio devices unavailable (0x%08lX)", hr);
        return;
    }
    g_events = new AudioEvents;
    hr = g_outputs->RegisterEndpointNotificationCallback(g_events);
    if (FAILED(hr))
        Wh_Log(L"Controls: no device events (0x%08lX)", hr);
    BindOutput();
    VolumeFeedback(true);
    HookVolumeKeys(g_settings.hideWindowsPopup);
}
// Volume keys: Lumen changes the volume itself and eats the key, so Windows
// never hears it and shows no OSD of its own next to Lumen's. Only while the
// controls run and with hideWindowsPopup on; if the dock dies, the hook goes
// with it and the keys are Windows' again.
constexpr UINT kWmVolumeKey = WM_APP + 16;
// The hook lives on a thread of its own that only pumps messages: Windows waits
// for a low-level hook on every key press, so it must never sit behind the
// dock's busy UI thread.
LRESULT CALLBACK VolumeKeyProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION && g_eatVolumeKeys) {
        auto* key = reinterpret_cast<const KBDLLHOOKSTRUCT*>(lParam);
        if (key->vkCode == VK_VOLUME_UP || key->vkCode == VK_VOLUME_DOWN ||
            key->vkCode == VK_VOLUME_MUTE) {
            // Only post: a low-level hook that takes long is dropped by
            // Windows.
            if ((wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN))
                if (auto wnd = g_wnd.load())
                    PostMessageW(wnd, kWmVolumeKey, key->vkCode, 0);
            return 1;
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}
void VolumeKey(UINT vk) {
    if (!g_audioReady)
        return;
    HRESULT hr;
    if (vk == VK_VOLUME_MUTE) {
        hr = g_volume->SetMute(!g_muted, nullptr);
    } else {
        hr = vk == VK_VOLUME_UP ? g_volume->VolumeStepUp(nullptr)
                                : g_volume->VolumeStepDown(nullptr);
        if (SUCCEEDED(hr) && g_muted)
            hr = g_volume->SetMute(FALSE, nullptr);  // as Windows does
    }
    if (FAILED(hr))
        Wh_Log(L"Controls: volume key failed (0x%08lX)", hr);
    ReadVolume();
    // Shown even at 0 or 100 %, where the level does not change: the key was
    // still pressed.
    g_lastLevel = int(std::lround(100 * g_level));
    g_lastMuted = g_muted;
    ShowFeedback(Feedback::Volume, g_lastLevel);
    RedrawTiles(false, false, true);
}
DWORD WINAPI VolumeKeyThread(void*) {
    HHOOK hook =
        SetWindowsHookExW(WH_KEYBOARD_LL, VolumeKeyProc, ThisModule(), 0);
    if (!hook) {
        Wh_Log(
            L"Controls: volume keys stay with Windows (%lu); its OSD will show "
            L"too",
            GetLastError());
        return 1;
    }
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        DispatchMessageW(&msg);
    }
    UnhookWindowsHookEx(hook);
    return 0;
}
void HookVolumeKeys(bool on) {
    g_eatVolumeKeys = on && g_audioReady;
    if (!on) {
        if (g_keyThread) {
            // It only pumps messages, so it ends at once. Asked again while it
            // has no queue yet.
            DWORD wait = WAIT_TIMEOUT;
            for (int i = 0; i < 20 && wait == WAIT_TIMEOUT; ++i) {
                PostThreadMessageW(g_keyThreadId, WM_QUIT, 0, 0);
                wait = WaitForSingleObject(g_keyThread, 50);
            }
            if (wait != WAIT_OBJECT_0)
                Wh_Log(L"Controls: the volume key thread did not stop in time");
            CloseHandle(g_keyThread);
            g_keyThread = nullptr;
            g_keyThreadId = 0;
        }
        return;
    }
    if (g_keyThread)
        return;
    g_keyThread =
        CreateThread(nullptr, 0, VolumeKeyThread, nullptr, 0, &g_keyThreadId);
    if (!g_keyThread)
        Wh_Log(
            L"Controls: volume keys stay with Windows (%lu); its OSD will show "
            L"too",
            GetLastError());
}

void StopControls() {
    HookVolumeKeys(false);
    StopFeedback();
    if (g_lightNotify)
        UnregisterPowerSettingNotification(g_lightNotify);
    g_lightNotify = nullptr;
    if (g_chargeNotify)
        UnregisterPowerSettingNotification(g_chargeNotify);
    g_chargeNotify = nullptr;
    g_audioReady = false;
    if (g_volume)
        g_volume->UnregisterControlChangeNotify(g_events);
    if (g_outputs)
        g_outputs->UnregisterEndpointNotificationCallback(g_events);
    SafeRelease(g_volume);
    SafeRelease(g_outputs);
    SafeRelease(g_events);
}
void SetLevel(float level) {
    if (!g_volume)
        return;
    level = std::clamp(level, 0.0f, 1.0f);
    HRESULT hr = g_volume->SetMasterVolumeLevelScalar(level, nullptr);
    if (SUCCEEDED(hr) && g_muted && level > 0)
        hr = g_volume->SetMute(FALSE, nullptr);
    if (FAILED(hr))
        Wh_Log(L"Controls: volume change failed (0x%08lX)", hr);
    ReadVolume();
    VolumeFeedback();
}
int g_wheel = 0;
void VolumeWheel(WPARAM keys) {
    g_wheel += GET_WHEEL_DELTA_WPARAM(keys);
    int steps = g_wheel / WHEEL_DELTA;
    g_wheel %= WHEEL_DELTA;
    if (steps && g_audioReady)
        SetLevel(g_level + steps * ((keys & MK_SHIFT) ? .01f : .02f));
}

D2D1_RECT_F ControlRect(int slot) {
    const auto& r = Geo().tiles[kTileControls];
    float h = float(g_settings.tileSize), s = Geo().scale;
    float pad = std::round(.12f * h) * s, side = h * s - 2 * pad;
    float x = r.left + pad + slot * (side + std::round(.08f * h) * s);
    float y = (r.top + r.bottom - side) / 2;
    return {x, y, x + side, y + side};
}
int WidgetPartAt(int x, int y) {
    if (!g_settings.hidden[kTileControls] &&
        Geo().tiles.size() > kTileControls) {
        int slot = 0;
        for (int id : g_settings.controls) {
            auto r = ControlRect(slot++);
            if (x >= r.left && x < r.right && y >= r.top && y < r.bottom)
                return kControlBase + id;
        }
    }
    return MusicPartAt(x, y);
}

void ControlGlyph(int id, D2D1_POINT_2F c, float size, D2D1_COLOR_F colour) {
    auto point = [&](float x, float y) {
        return D2D1::Point2F(c.x + x * size, c.y + y * size);
    };
    auto box = [&](float x, float y, float w, float h) {
        auto p = point(x, y);
        return D2D1::RectF(p.x, p.y, p.x + w * size, p.y + h * size);
    };
    float stroke = std::max(1.0f, size * .084f);
    auto line = [&](float x, float y, float u, float v) {
        g_brush->SetColor(colour);
        g_rt->DrawLine(point(x, y), point(u, v), g_brush, stroke);
    };
    auto outline = [&](D2D1_RECT_F r, float radius) {
        g_brush->SetColor(colour);
        g_rt->DrawRoundedRectangle(
            D2D1::RoundedRect(r, radius * size, radius * size), g_brush,
            stroke);
    };
    switch (id) {
        case CenterButton:
            for (float y : {-.22f, .22f}) {
                outline(box(-.46f, y - .14f, .92f, .28f), .14f);
                FillRounded(box(y - .085f, y - .085f, .17f, .17f), size * .085f,
                            colour);
            }
            break;
        case TrayButton:
            for (float x : {-.4f, .07f})
                for (float y : {-.4f, .07f})
                    outline(box(x, y, .33f, .33f), .07f);
            break;
        case VolumeButton:
            outline(box(-.44f, -.15f, .2f, .3f), .03f);
            line(-.24f, -.15f, 0, -.37f);
            line(0, -.37f, 0, .37f);
            line(0, .37f, -.24f, .15f);
            if (!g_audioReady || g_muted || g_level < .001f) {
                line(.16f, -.13f, .43f, .13f);
                line(.16f, .13f, .43f, -.13f);
            } else
                for (float d : {.2f, .38f}) {
                    if (d > .3f && g_level < .5f)
                        break;
                    line(d * .7f, -d * .76f, d, 0);
                    line(d, 0, d * .7f, d * .76f);
                }
            break;
        case BatteryButton:
            if (HasBattery()) {
                outline(box(-.46f, -.24f, .78f, .48f), .08f);
                line(.46f, -.09f, .46f, .09f);
                if (ChargeKnown())
                    FillRounded(box(-.37f, -.15f,
                                    .006f * g_power.BatteryLifePercent, .3f),
                                1, colour);
            } else {
                line(-.16f, -.44f, -.16f, -.16f);
                line(.16f, -.44f, .16f, -.16f);
                outline(box(-.29f, -.16f, .58f, .39f), .12f);
                line(0, .23f, 0, .45f);
            }
            break;
        case NoticesButton:
            line(-.38f, .25f, .38f, .25f);
            for (float sign : {-1.f, 1.f}) {
                line(0, -.39f, sign * .18f, -.33f);
                line(sign * .18f, -.33f, sign * .27f, -.16f);
                line(sign * .27f, -.16f, sign * .28f, .12f);
                line(sign * .28f, .12f, sign * .38f, .25f);
            }
            line(-.1f, .4f, .1f, .4f);
            break;
    }
}
// The battery button: its icon, or the percentage (with a bolt while charging),
// both inside the button's usual outline that fills with the charge.
enum BatteryLook { BatteryIcon, BatteryNumber };
int g_batteryLook = BatteryIcon;

// The battery as its percentage in place of the icon, with a bolt in front
// while it charges.
void DrawBatteryNumber(const D2D1_RECT_F& r, const D2D1_COLOR_F& colour) {
    const int p = g_power.BatteryLifePercent;
    const float cx = (r.left + r.right) / 2, cy = (r.top + r.bottom) / 2;
    const float d = std::min(r.right - r.left, r.bottom - r.top) * .4f;
    const bool charging =
        (g_power.BatteryFlag & 8) || g_power.ACLineStatus == 1;
    Text number;
    MakeText(number, std::to_wstring(p),
             std::round(d * (p >= 100 ? .62f : .74f)), 700, 0, kTabular);
    const float bolt = charging ? d * .42f : 0;
    const float x = cx - (number.width + bolt) / 2;
    if (charging) {
        winrt::com_ptr<ID2D1PathGeometry> path;
        winrt::com_ptr<ID2D1GeometrySink> sink;
        if (SUCCEEDED(g_d2d->CreatePathGeometry(path.put())) &&
            SUCCEEDED(path->Open(sink.put()))) {
            const float h = d * .62f, top = cy - h / 2;
            auto pt = [&](float u, float v) {
                return D2D1::Point2F(x + u * bolt, top + v * h);
            };
            sink->BeginFigure(pt(.62f, 0), D2D1_FIGURE_BEGIN_FILLED);
            const D2D1_POINT_2F points[] = {pt(.05f, .58f), pt(.45f, .58f),
                                            pt(.32f, 1), pt(.92f, .4f),
                                            pt(.52f, .4f)};
            sink->AddLines(points, ARRAYSIZE(points));
            sink->EndFigure(D2D1_FIGURE_END_CLOSED);
            if (SUCCEEDED(sink->Close())) {
                g_brush->SetColor(kFg);
                g_rt->FillGeometry(path.get(), g_brush);
            }
        }
    }
    PaintText(number, x + bolt, InLine(cy - d, 2 * d, number), kFg);
}

bool g_hasNotices = false;
void DrawControls(D2D1_COLOR_F accent) {
    float h = g_settings.tileSize * Geo().scale;
    float radius = std::round(g_settings.tileSize * .18f) * Geo().scale;
    int slot = 0;
    for (int id : g_settings.controls) {
        auto r = ControlRect(slot++);
        FillRounded(
            r, radius,
            g_hoverPart == kControlBase + id ? Alpha(kFg, .15f) : kInput);
        auto fg = kFg;
        if (id == VolumeButton && g_audioReady) {
            if (g_muted)
                fg = Rgba(255, 69, 58);
            ProgressOutline(r, radius, g_level, g_muted ? fg : accent);
        } else if (id == BatteryButton && ChargeKnown()) {
            int p = g_power.BatteryLifePercent;
            auto colour = g_power.ACLineStatus == 1 || p > 30
                              ? Rgba(48, 209, 88)
                          : p > 15 ? Rgba(255, 159, 10)
                                   : Rgba(255, 69, 58);
            ProgressOutline(r, radius, p * .01f, colour);
            if (g_batteryLook == BatteryNumber) {
                DrawBatteryNumber(r, colour);
                continue;
            }
        }
        ControlGlyph(id, {(r.left + r.right) / 2, (r.top + r.bottom) / 2},
                     .36f * h, fg);
        if (id == NoticesButton && g_hasNotices) {
            float x = r.right - h * .125f, y = r.top + h * .125f, d = h * .075f;
            FillRounded({x - d, y - d, x + d, y + d}, d, Rgba(255, 69, 58));
        }
    }
}

namespace cal {
void DrawTile(const D2D1_RECT_F&);
}
namespace wx {
void DrawTile(const D2D1_RECT_F&);
}
namespace tmr {
void DrawTile(const D2D1_RECT_F&);
}

void DrawTileBody(int i, const Theme& t) {
    const D2D1_RECT_F& tile = Geo().tiles[i];
    D2D1_COLOR_F fill = i == g_hoverTile ? t.tileHover : t.tile;
    D2D1_COLOR_F line = t.tileLine;
    D2D1_COLOR_F accent = AccentColour();
    D2D1_COLOR_F album;
    if (i == kTileMusic && AlbumColour(&album)) {
        // The album colour tints the tile and becomes its accent.
        fill = Mix(album, t.tile, 0.26f);
        line = Alpha(album, 0.30f);
        accent = album;
    }
    DrawTileShadow(tile, t);
    if (t.glass && !(i == kTileMusic && AlbumColour(&album))) {
        // The same tile as the apps' (the album colour keeps its tinted one).
        DrawIconPlate(tile, Geo().tileRadius, t.lightPlates, i == g_hoverTile);
    } else if (t.glass) {
        DrawGlassTile(tile, fill, line);
    } else {
        FillRounded(tile, Geo().tileRadius, fill);
        StrokeRounded(tile, Geo().tileRadius, line);
        g_brush->SetColor(t.tileHighlight);
        g_rt->DrawLine(
            D2D1::Point2F(tile.left + Geo().tileRadius, tile.top + 1.5f),
            D2D1::Point2F(tile.right - Geo().tileRadius, tile.top + 1.5f),
            g_brush, 1.0f);
    }
    switch (i) {
        case kTileControls:
            DrawControls(accent);
            break;
        case kTileClock:
            DrawClockTile(tile);
            break;
        case kTileMusic:
            DrawMusicTile(tile, accent);
            break;
        case kTileCalendar:
            cal::DrawTile(tile);
            break;
        case kTileWeather:
            wx::DrawTile(tile);
            break;
        case kTileTimer:
            tmr::DrawTile(tile);
            break;
    }
}

// While Customize is open the widgets jiggle a little, as on an iPhone being
// arranged: each turns back and forth round its centre (at most about two
// pixels at its ends), out of step with the others. The one being dragged
// follows the pointer, a little bigger and raised.
bool Editing();
int g_dockDrag = -1;  // the widget dragged on the dock, while editing
float g_dragX = 0, g_dragGrab = 0;  // the pointer, and where it holds the tile
void DrawTile(int i, const Theme& t) {
    if (g_settings.hidden[i])
        return;
    if (!Editing()) {
        DrawTileBody(i, t);
        return;
    }
    const D2D1_RECT_F& r = Geo().tiles[i];
    const D2D1_POINT_2F c{(r.left + r.right) / 2, (r.top + r.bottom) / 2};
    D2D1_MATRIX_3X2_F old;
    g_rt->GetTransform(&old);
    D2D1_MATRIX_3X2_F turn;
    if (i == g_dockDrag) {
        turn = D2D1::Matrix3x2F::Scale(1.06f, 1.06f, c) *
               D2D1::Matrix3x2F::Translation(g_dragX - g_dragGrab - r.left,
                                             -3 * Geo().scale);
    } else {
        const float half = std::max(1.0f, (r.right - r.left) / 2);
        const float most =
            std::asin(std::min(1.0f, 2.2f * Geo().scale / half)) * 57.2958f;
        const float seconds = float(GetTickCount64() % 100000) / 1000.0f;
        turn = D2D1::Matrix3x2F::Rotation(
            std::min(1.4f, most) *
                std::sin(seconds * 2 * 3.14159265f * 2.6f + i * 1.7f),
            c);
    }
    g_rt->SetTransform(turn * old);
    DrawTileBody(i, t);
    g_rt->SetTransform(old);
}

void DrawDock() {
    const Theme& t = g_theme;
    DrawDockBase(t);
    DrawAppSlots(t);
    for (size_t i = 0; i < Geo().tiles.size(); ++i) {
        if (static_cast<int>(i) != g_dockDrag)
            DrawTile(static_cast<int>(i), t);
    }
    if (g_dockDrag >= 0 && g_dockDrag < static_cast<int>(Geo().tiles.size()))
        DrawTile(g_dockDrag, t);  // on top of the others
}

// Crop the layered window itself, including its hit area, at the work-area
// edge.
int SlideOffset(const Geometry& g) {
    return std::clamp(int(std::lround(g_slide * g.winH)), 0,
                      std::max(0, g.winH - 1));
}
POINT CurrentWindowPos() {
    return {Geo().shown.x, Geo().shown.y + SlideOffset(Geo())};
}

// Drawing is serialized on the UI thread. Only the screen under the mouse has
// hover styling.
struct DrawingScreen {
    DockScreen* previous = g_view;
    int tile = g_hoverTile, app = g_hoverApp, part = g_hoverPart;
    explicit DrawingScreen(DockScreen& screen) {
        g_view = &screen;
        if (previous != g_view) {
            g_hoverTile = g_hoverApp = -1;
            g_hoverPart = kPartNone;
        }
    }
    ~DrawingScreen() {
        g_view = previous;
        g_hoverTile = tile;
        g_hoverApp = app;
        g_hoverPart = part;
    }
};

// Draws the whole dock into the DIB. `dirty` = only that part (the tiles
// listed), else all.
bool PaintDockSurface(const RECT* dirty, const std::vector<int>& tiles) {
    for (int attempt = 0; attempt < 2; ++attempt) {
        if (!EnsureSurface(g_view->image, Geo().winW, Geo().winH) ||
            !EnsureRenderTarget()) {
            return false;
        }
        RECT full{0, 0, Geo().winW, Geo().winH};
        const RECT& area = dirty ? *dirty : full;
        // Bound to just that part of the DIB: the rest keeps its pixels.
        HRESULT hr = g_rt->BindDC(g_view->image.dc, &area);
        if (FAILED(hr)) {
            Wh_Log(L"Dock: BindDC failed (0x%08lX)", hr);
            DropRenderTarget();
            continue;
        }
        g_rt->BeginDraw();
        g_rt->SetTransform(D2D1::Matrix3x2F::Translation(
            static_cast<float>(-area.left), static_cast<float>(-area.top)));
        if (!dirty) {
            g_rt->Clear(D2D1::ColorF(0, 0, 0, 0));
            DrawDock();
        } else {
            const Theme& t = g_theme;
            for (int i : tiles) {
                if (i < 0 || i >= static_cast<int>(Geo().tiles.size())) {
                    continue;
                }
                const D2D1_RECT_F& r = Geo().tiles[i];
                g_rt->PushAxisAlignedClip(
                    D2D1::RectF(r.left - 1, r.top - 1, r.right + 1,
                                r.bottom + 1),
                    D2D1_ANTIALIAS_MODE_ALIASED);
                g_rt->Clear(D2D1::ColorF(0, 0, 0, 0));
                DrawDockBase(t);  // what shows round the tile's corners
                DrawTile(i, t);
                g_rt->PopAxisAlignedClip();
            }
        }
        hr = g_rt->EndDraw();
        if (hr == D2DERR_RECREATE_TARGET) {
            DropRenderTarget();
            continue;
        }
        if (FAILED(hr)) {
            Wh_Log(L"Dock: EndDraw failed (0x%08lX)", hr);
            return false;
        }
        return true;
    }
    return false;
}

// Glass themes: the desktop shows blurred through the bar, or through each
// card ("Cards" setting): the blur's window is cut to their rounded shapes,
// under the dock. Follows the slide.
void ApplyGlass(DockScreen& screen) {
    const Geometry& g = screen.geo;
    const int slide = std::clamp(int(std::lround(g_slide * g.winH)), 0,
                                 std::max(0, g.winH - 1));
    const POINT at{g.shown.x, g.shown.y + slide};
    std::vector<RECT> parts;  // separate cards: the glass only under each one
    if (g.cards.size() > 1)
        for (const auto& card : g.cards)
            parts.push_back(GlassRect(card));
    SetGlass(screen.wnd, screen.glass,
             g_theme.glass && screen.visible && IsWindowVisible(screen.wnd),
             GlassRect(g.bar), int(std::lround(g.barRadius)), &at, 1,
             g.winH - slide, parts);
}
void PresentDock() {
    POINT src{};
    POINT pos = CurrentWindowPos();
    SIZE size{Geo().winW, Geo().winH - SlideOffset(Geo())};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    if (!UpdateLayeredWindow(g_view->wnd, nullptr, &pos, &size,
                             g_view->image.dc, &src, 0, &blend, ULW_ALPHA))
        Wh_Log(L"Dock: UpdateLayeredWindow failed (%lu)", GetLastError());
    ApplyGlass(*g_view);
}

// Draws the whole dock and hands it to the layered window. Only called when
// something visible changed (size, DPI, hover, settings, apps) - never on a
// timer. Waits while the dock is hidden.
void RedrawOne() {
    HWND wnd = g_view->wnd;
    if (!wnd || !g_haveGeo || Geo().winW <= 0 || Geo().winH <= 0) {
        return;
    }
    if (!DockShown() || !g_view->visible) {
        g_view->dirty = true;
        return;
    }
    g_view->dirty = false;
    GetLocalTime(&g_now);
    if (!PaintDockSurface(nullptr, {})) {
        return;
    }
    PresentDock();
}

void Redraw() {
    ForScreens([](DockScreen& screen) {
        DrawingScreen bind(screen);
        RedrawOne();
    });
}

// Redraw the clock/music on a tick, or just the controls for audio, power and
// hover events.
void RedrawTilesOnScreen(bool clock,
                         bool music,
                         bool controls,
                         bool calendar,
                         bool timer = false) {
    calendar &=
        !g_settings.hidden[kTileCalendar] && Geo().tiles.size() > kTileCalendar;
    timer &= !g_settings.hidden[kTileTimer] && Geo().tiles.size() > kTileTimer;
    controls &= !g_settings.hidden[kTileControls];
    clock &= !g_settings.hidden[kTileClock];
    music &= !g_settings.hidden[kTileMusic];
    HWND wnd = g_view->wnd;
    if (!g_view->visible) {
        g_view->dirty = true;
        return;
    }
    if ((!clock && !music && !controls && !calendar && !timer) || !wnd ||
        !g_haveGeo ||
        Geo().tiles.size() <= kTileMusic) {
        return;
    }
    if (!DockShown() || g_view->dirty || !g_view->image.dib ||
        g_view->image.w != Geo().winW || g_view->image.h != Geo().winH) {
        RedrawOne();
        return;
    }
    RECT dirty{LONG_MAX, LONG_MAX, LONG_MIN, LONG_MIN};
    std::vector<int> tiles;
    if (controls)
        tiles.push_back(kTileControls);
    if (clock)
        tiles.push_back(kTileClock);
    if (music)
        tiles.push_back(kTileMusic);
    if (calendar)
        tiles.push_back(kTileCalendar);
    if (timer)
        tiles.push_back(kTileTimer);
    for (int i : tiles) {
        const D2D1_RECT_F& r = Geo().tiles[i];
        dirty.left =
            std::min(dirty.left, static_cast<LONG>(std::floor(r.left)) - 1);
        dirty.top =
            std::min(dirty.top, static_cast<LONG>(std::floor(r.top)) - 1);
        dirty.right =
            std::max(dirty.right, static_cast<LONG>(std::ceil(r.right)) + 1);
        dirty.bottom =
            std::max(dirty.bottom, static_cast<LONG>(std::ceil(r.bottom)) + 1);
    }
    dirty.left = std::max<LONG>(dirty.left, 0);
    dirty.top = std::max<LONG>(dirty.top, 0);
    dirty.right = std::min<LONG>(dirty.right, Geo().winW);
    dirty.bottom = std::min<LONG>(dirty.bottom, Geo().winH);
    if (dirty.right <= dirty.left || dirty.bottom <= dirty.top) {
        return;
    }
    if (!PaintDockSurface(&dirty, tiles)) {
        return;
    }
    POINT src{0, 0};
    if (SlideOffset(Geo())) {
        PresentDock();
        return;
    }
    SIZE size{Geo().winW, Geo().winH};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UPDATELAYEREDWINDOWINFO info{};
    info.cbSize = sizeof(info);
    info.psize = &size;
    info.hdcSrc = g_view->image.dc;
    info.pptSrc = &src;
    info.pblend = &blend;
    info.dwFlags = ULW_ALPHA;
    info.prcDirty = &dirty;
    if (!UpdateLayeredWindowIndirect(wnd, &info)) {
        Wh_Log(L"Dock: UpdateLayeredWindowIndirect failed (%lu)",
               GetLastError());
        RedrawOne();
    }
}
void RedrawTiles(bool clock,
                 bool music,
                 bool controls,
                 bool calendar,
                 bool timer) {
    ForScreens([&](DockScreen& screen) {
        DrawingScreen bind(screen);
        RedrawTilesOnScreen(clock, music, controls, calendar, timer);
    });
}

// ---- Music thread ----
//
// Windows' media sessions (GlobalSystemMediaTransportControlsSessionManager)
// are read on a thread of their own (multi-threaded apartment): their calls can
// block, and their events come on pool threads. Events only wake the thread; it
// reads the session to show and posts a complete MusicState to the dock window
// (kWmMusic, lParam = MusicState*, the dock frees it), only when something
// changed. The dock asks for play/pause, skip and seek the same way back.

constexpr UINT kWmMusic = WM_APP + 12;
constexpr UINT kCoverMaxPx =
    400;  // the cover is decoded at most this big (the panel's is 196)

namespace wmc = winrt::Windows::Media::Control;
using MediaManager = wmc::GlobalSystemMediaTransportControlsSessionManager;
using MediaSession = wmc::GlobalSystemMediaTransportControlsSession;

enum class MusicAction { PlayPause, Next, Previous, Seek, Select };

struct MusicCommand {
    MusicAction action;
    int64_t positionMs = 0;
    std::wstring appId;
};

HANDLE g_musicThread = nullptr;
HANDLE g_musicWake = nullptr;  // auto-reset: an event came, or a command
HANDLE g_musicStop = nullptr;  // manual-reset
SRWLOCK g_musicLock = SRWLOCK_INIT;
std::vector<MusicCommand> g_musicCommands;  // under g_musicLock
std::atomic<bool> g_musicRewatch{false};    // the list of sessions changed

void SendMusicCommand(MusicCommand command) {
    if (!g_musicWake) {
        return;
    }
    AcquireSRWLockExclusive(&g_musicLock);
    g_musicCommands.push_back(std::move(command));
    ReleaseSRWLockExclusive(&g_musicLock);
    SetEvent(g_musicWake);
}

std::wstring AppIdOf(const MediaSession& session) {
    try {
        return std::wstring(session.SourceAppUserModelId());
    } catch (...) {
        return {};
    }
}

bool SessionPlaying(const MediaSession& session) {
    try {
        return session.GetPlaybackInfo().PlaybackStatus() ==
               wmc::GlobalSystemMediaTransportControlsSessionPlaybackStatus::
                   Playing;
    } catch (...) {
        return false;
    }
}

// Which session to show: the one shown if it plays, else the current one if it
// plays, else any that plays, else the one shown, else the current one, else
// the first.
int ChooseSession(const std::vector<std::pair<std::wstring, bool>>& infos,
                  const std::wstring& shown,
                  const std::wstring& current) {
    if (infos.empty()) {
        return -1;
    }
    auto find = [&](const std::wstring& id, bool playing) {
        if (id.empty()) {
            return -1;
        }
        for (size_t i = 0; i < infos.size(); ++i) {
            if (infos[i].first == id && (!playing || infos[i].second)) {
                return static_cast<int>(i);
            }
        }
        return -1;
    };
    int index = find(shown, true);
    if (index < 0) {
        index = find(current, true);
    }
    for (size_t i = 0; index < 0 && i < infos.size(); ++i) {
        if (infos[i].second) {
            index = static_cast<int>(i);
        }
    }
    if (index < 0) {
        index = find(shown, false);
    }
    if (index < 0) {
        index = find(current, false);
    }
    return index < 0 ? 0 : index;
}

// The most colourful mid-bright tone of a small image; false for a grey one.
bool AccentOf(const BYTE* bgra, UINT count, COLORREF* out) {
    double r = 0, g = 0, b = 0, weight = 0;
    for (UINT i = 0; i < count; ++i) {
        const BYTE* px = bgra + i * 4;
        if (px[3] < 128) {
            continue;
        }
        const double a = px[3] / 255.0;
        const double fr = px[2] / 255.0 / a, fg = px[1] / 255.0 / a,
                     fb = px[0] / 255.0 / a;
        const double max = std::max({fr, fg, fb});
        const double min = std::min({fr, fg, fb});
        const double sat = max > 0 ? (max - min) / max : 0;
        // Favour saturated, mid-bright pixels; ignore near-black and
        // near-white.
        if (max < 0.18 || max > 0.97) {
            continue;
        }
        const double w = sat * sat + 0.02;
        r += fr * w;
        g += fg * w;
        b += fb * w;
        weight += w;
    }
    if (weight < 0.5) {
        return false;
    }
    r /= weight;
    g /= weight;
    b /= weight;
    // Lift dark results so the colour reads as an accent.
    const double max = std::max({r, g, b});
    if (max > 0 && max < 0.55) {
        const double k = 0.55 / max;
        r *= k;
        g *= k;
        b *= k;
    }
    auto to = [](double v) {
        return static_cast<BYTE>(std::lround(std::clamp(v, 0.0, 1.0) * 255));
    };
    *out = RGB(to(r), to(g), to(b));
    return true;
}

struct DecodedCover {
    std::vector<BYTE> pixels;  // premultiplied BGRA
    UINT w = 0;
    UINT h = 0;
    bool hasAccent = false;
    COLORREF accent = 0;
};

// Any image WIC reads, at most kCoverMaxPx, plus its dominant colour.
bool DecodeCover(IWICImagingFactory* wic,
                 std::vector<BYTE>& bytes,
                 DecodedCover& out) {
    IWICStream* stream = nullptr;
    IWICBitmapDecoder* decoder = nullptr;
    IWICBitmapFrameDecode* frame = nullptr;
    IWICBitmapScaler* scaler = nullptr;
    IWICFormatConverter* converter = nullptr;
    IWICBitmapScaler* tiny = nullptr;
    bool ok = false;
    UINT w = 0, h = 0;
    if (SUCCEEDED(wic->CreateStream(&stream)) &&
        SUCCEEDED(stream->InitializeFromMemory(
            bytes.data(), static_cast<DWORD>(bytes.size()))) &&
        SUCCEEDED(wic->CreateDecoderFromStream(
            stream, nullptr, WICDecodeMetadataCacheOnDemand, &decoder)) &&
        SUCCEEDED(decoder->GetFrame(0, &frame)) &&
        SUCCEEDED(frame->GetSize(&w, &h)) && w > 0 && h > 0) {
        IWICBitmapSource* source = frame;
        UINT tw = w, th = h;
        if (std::max(w, h) > kCoverMaxPx) {
            const double k = static_cast<double>(kCoverMaxPx) / std::max(w, h);
            tw = std::max<UINT>(1, static_cast<UINT>(std::lround(w * k)));
            th = std::max<UINT>(1, static_cast<UINT>(std::lround(h * k)));
            if (SUCCEEDED(wic->CreateBitmapScaler(&scaler)) &&
                SUCCEEDED(scaler->Initialize(frame, tw, th,
                                             WICBitmapInterpolationModeFant))) {
                source = scaler;
            } else {
                tw = w;
                th = h;
            }
        }
        if (SUCCEEDED(wic->CreateFormatConverter(&converter)) &&
            SUCCEEDED(converter->Initialize(
                source, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone,
                nullptr, 0, WICBitmapPaletteTypeCustom))) {
            out.pixels.resize(static_cast<size_t>(tw) * th * 4);
            if (SUCCEEDED(converter->CopyPixels(
                    nullptr, tw * 4, static_cast<UINT>(out.pixels.size()),
                    out.pixels.data()))) {
                out.w = tw;
                out.h = th;
                ok = true;
                BYTE small[24 * 24 * 4];
                if (SUCCEEDED(wic->CreateBitmapScaler(&tiny)) &&
                    SUCCEEDED(tiny->Initialize(
                        converter, 24, 24, WICBitmapInterpolationModeFant)) &&
                    SUCCEEDED(tiny->CopyPixels(nullptr, 24 * 4, sizeof(small),
                                               small))) {
                    out.hasAccent = AccentOf(small, 24 * 24, &out.accent);
                }
            }
        }
    }
    SafeRelease(tiny);
    SafeRelease(converter);
    SafeRelease(scaler);
    SafeRelease(frame);
    SafeRelease(decoder);
    SafeRelease(stream);
    return ok;
}

struct MusicReader {
    IWICImagingFactory* wic = nullptr;
    std::wstring shown;      // the session on screen
    bool hasPinned = false;  // the user picked a player in the panel
    std::wstring pinned;
    std::vector<std::wstring> pinnedPlaying;  // what played when it was picked
    std::wstring coverKey;                    // the track the cover belongs to
    std::wstring failedKey;  // a cover that could not be read (not retried)
    UINT coverId = 0;
    std::shared_ptr<const std::vector<BYTE>> cover;
    UINT coverW = 0;
    UINT coverH = 0;
    bool hasAccent = false;
    COLORREF accent = 0;
    MusicState last;
    bool posted = false;
};

std::vector<BYTE> ReadThumbnail(
    const winrt::Windows::Storage::Streams::IRandomAccessStreamReference& ref) {
    std::vector<BYTE> bytes;
    auto stream = ref.OpenReadAsync().get();
    const uint64_t size = stream.Size();
    if (size == 0 || size > 16 * 1024 * 1024) {
        return bytes;
    }
    winrt::Windows::Storage::Streams::DataReader reader(stream);
    const uint32_t loaded = reader.LoadAsync(static_cast<uint32_t>(size)).get();
    bytes.resize(loaded);
    if (loaded > 0) {
        reader.ReadBytes(bytes);
    }
    return bytes;
}

void ReadSession(MusicReader& rd, const MediaSession& session, MusicState& st) {
    st.active = true;
    st.appId = AppIdOf(session);
    try {
        auto props = session.TryGetMediaPropertiesAsync().get();
        if (props) {
            st.title = props.Title();
            st.artist = props.Artist();
            st.album = props.AlbumTitle();
            const std::wstring key = st.appId + L"\n" + st.title + L"\n" +
                                     st.artist + L"\n" + st.album;
            auto thumbnail = props.Thumbnail();
            if (thumbnail && key != rd.coverKey && key != rd.failedKey &&
                rd.wic) {
                // Read once per track: a new cover is a new coverId for the
                // dock.
                std::vector<BYTE> bytes;
                try {
                    bytes = ReadThumbnail(thumbnail);
                } catch (const winrt::hresult_error& e) {
                    Wh_Log(L"Music: cover not readable (0x%08X)",
                           static_cast<unsigned>(e.code()));
                }
                DecodedCover decoded;
                if (!bytes.empty() && DecodeCover(rd.wic, bytes, decoded)) {
                    rd.coverKey = key;
                    rd.cover = std::make_shared<const std::vector<BYTE>>(
                        std::move(decoded.pixels));
                    rd.coverW = decoded.w;
                    rd.coverH = decoded.h;
                    rd.hasAccent = decoded.hasAccent;
                    rd.accent = decoded.accent;
                    ++rd.coverId;
                } else {
                    rd.failedKey = key;
                }
            }
            if (key == rd.coverKey) {
                st.coverId = rd.coverId;
                st.cover = rd.cover;
                st.coverW = rd.coverW;
                st.coverH = rd.coverH;
                st.hasAccent = rd.hasAccent;
                st.accent = rd.accent;
            }
        }
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"Music: no track details (0x%08X)",
               static_cast<unsigned>(e.code()));
    }
    bool canSeek = false;
    try {
        auto info = session.GetPlaybackInfo();
        using Status =
            wmc::GlobalSystemMediaTransportControlsSessionPlaybackStatus;
        switch (info.PlaybackStatus()) {
            case Status::Playing:
                st.status = PlayStatus::Playing;
                break;
            case Status::Paused:
                st.status = PlayStatus::Paused;
                break;
            case Status::Stopped:
                st.status = PlayStatus::Stopped;
                break;
            case Status::Changing:
                st.status = PlayStatus::Changing;
                break;
            default:
                st.status = PlayStatus::Closed;
                break;
        }
        if (auto rate = info.PlaybackRate()) {
            if (rate.Value() > 0) {
                st.rate = rate.Value();
            }
        }
        auto controls = info.Controls();
        st.canPlayPause = controls.IsPlayPauseToggleEnabled() ||
                          controls.IsPlayEnabled() || controls.IsPauseEnabled();
        st.canNext = controls.IsNextEnabled();
        st.canPrevious = controls.IsPreviousEnabled();
        canSeek = controls.IsPlaybackPositionEnabled();
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"Music: no playback info (0x%08X)",
               static_cast<unsigned>(e.code()));
    }
    try {
        auto timeline = session.GetTimelineProperties();
        const int64_t start = timeline.StartTime().count();
        const int64_t end = timeline.EndTime().count();
        const int64_t position = timeline.Position().count();
        const int64_t duration = (end - start) / 10000;
        if (duration > 0) {
            st.durationMs = duration;
            st.positionMs =
                std::clamp<int64_t>((position - start) / 10000, 0, duration);
            const int64_t now = FileTimeNow();
            const int64_t updated =
                timeline.LastUpdatedTime().time_since_epoch().count();
            st.updatedAt = updated > 0 ? std::min(updated, now) : now;
        }
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"Music: no timeline (0x%08X)", static_cast<unsigned>(e.code()));
    }
    st.canSeek = canSeek && st.durationMs > 0;
}

// Reads the session to show and posts it to the dock if anything changed.
void PublishMusic(MusicReader& rd, const MediaManager& manager) {
    auto st = std::make_unique<MusicState>();
    st->known = true;
    std::vector<MediaSession> list;
    try {
        for (const MediaSession& session : manager.GetSessions()) {
            list.push_back(session);
        }
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"Music: cannot list the sessions (0x%08X)",
               static_cast<unsigned>(e.code()));
    }
    std::vector<std::pair<std::wstring, bool>> infos;
    for (const MediaSession& session : list) {
        infos.push_back({AppIdOf(session), SessionPlaying(session)});
    }
    std::wstring current;
    try {
        if (auto session = manager.GetCurrentSession()) {
            current = AppIdOf(session);
        }
    } catch (...) {
    }
    int index = -1;
    if (rd.hasPinned) {
        // A player picked in the panel stays until another one starts playing.
        bool newlyPlaying = false;
        for (const auto& [id, playing] : infos) {
            if (playing && id != rd.pinned &&
                std::find(rd.pinnedPlaying.begin(), rd.pinnedPlaying.end(),
                          id) == rd.pinnedPlaying.end()) {
                newlyPlaying = true;
            }
        }
        for (size_t i = 0; !newlyPlaying && i < infos.size(); ++i) {
            if (infos[i].first == rd.pinned) {
                index = static_cast<int>(i);
                break;
            }
        }
        if (index < 0) {
            rd.hasPinned = false;
        }
    }
    if (index < 0) {
        index = ChooseSession(infos, rd.shown, current);
    }
    if (index >= 0) {
        rd.shown = infos[index].first;
        ReadSession(rd, list[index], *st);
        for (size_t i = 0; i < list.size(); ++i) {
            if (static_cast<int>(i) == index ||
                infos[i].first == infos[index].first) {
                continue;
            }
            OtherPlayer other;
            other.appId = infos[i].first;
            other.playing = infos[i].second;
            try {
                if (auto props = list[i].TryGetMediaPropertiesAsync().get()) {
                    other.title = props.Title();
                }
            } catch (...) {
            }
            st->others.push_back(std::move(other));
        }
    }
    if (rd.posted && SameMusic(rd.last, *st)) {
        return;
    }
    rd.last = *st;
    rd.posted = true;
    HWND wnd = g_wnd.load();
    if (wnd &&
        PostMessageW(wnd, kWmMusic, 0, reinterpret_cast<LPARAM>(st.get()))) {
        st.release();  // the dock owns it now
    }
}

void RunMusicCommands(MusicReader& rd, const MediaManager& manager) {
    std::vector<MusicCommand> commands;
    AcquireSRWLockExclusive(&g_musicLock);
    commands.swap(g_musicCommands);
    ReleaseSRWLockExclusive(&g_musicLock);
    for (const MusicCommand& command : commands) {
        try {
            std::vector<MediaSession> list;
            for (const MediaSession& session : manager.GetSessions()) {
                list.push_back(session);
            }
            if (command.action == MusicAction::Select) {
                rd.hasPinned = true;
                rd.pinned = command.appId;
                rd.shown = command.appId;
                rd.pinnedPlaying.clear();
                for (const MediaSession& session : list) {
                    if (SessionPlaying(session)) {
                        rd.pinnedPlaying.push_back(AppIdOf(session));
                    }
                }
                continue;
            }
            MediaSession target{nullptr};
            for (const MediaSession& session : list) {
                if (AppIdOf(session) == rd.shown) {
                    target = session;
                    break;
                }
            }
            if (!target) {
                target = manager.GetCurrentSession();
            }
            if (!target && !list.empty()) {
                target = list.front();
            }
            if (!target) {
                continue;
            }
            switch (command.action) {
                case MusicAction::PlayPause:
                    target.TryTogglePlayPauseAsync().get();
                    break;
                case MusicAction::Next:
                    target.TrySkipNextAsync().get();
                    break;
                case MusicAction::Previous:
                    target.TrySkipPreviousAsync().get();
                    break;
                case MusicAction::Seek: {
                    const int64_t start =
                        target.GetTimelineProperties().StartTime().count();
                    target
                        .TryChangePlaybackPositionAsync(
                            start +
                            std::max<int64_t>(0, command.positionMs) * 10000)
                        .get();
                    break;
                }
                case MusicAction::Select:
                    break;
            }
        } catch (const winrt::hresult_error& e) {
            Wh_Log(L"Music: the player refused the command (0x%08X)",
                   static_cast<unsigned>(e.code()));
        }
    }
}

struct MusicWatch {
    MediaSession session{nullptr};
    winrt::event_token tokens[3]{};
};

void UnwatchSessions(std::vector<MusicWatch>& watches) {
    for (MusicWatch& w : watches) {
        try {
            if (w.tokens[0].value) {
                w.session.MediaPropertiesChanged(w.tokens[0]);
            }
            if (w.tokens[1].value) {
                w.session.PlaybackInfoChanged(w.tokens[1]);
            }
            if (w.tokens[2].value) {
                w.session.TimelinePropertiesChanged(w.tokens[2]);
            }
        } catch (...) {
        }
    }
    watches.clear();
}

void WatchSessions(const MediaManager& manager,
                   std::vector<MusicWatch>& watches) {
    UnwatchSessions(watches);
    try {
        for (const MediaSession& session : manager.GetSessions()) {
            MusicWatch w;
            w.session = session;
            try {
                w.tokens[0] = session.MediaPropertiesChanged(
                    [](const auto&, const auto&) { SetEvent(g_musicWake); });
                w.tokens[1] = session.PlaybackInfoChanged(
                    [](const auto&, const auto&) { SetEvent(g_musicWake); });
                w.tokens[2] = session.TimelinePropertiesChanged(
                    [](const auto&, const auto&) { SetEvent(g_musicWake); });
            } catch (...) {
            }
            watches.push_back(std::move(w));
        }
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"Music: cannot watch the sessions (0x%08X)",
               static_cast<unsigned>(e.code()));
    }
}

DWORD WINAPI MusicThread(void*) {
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"Music: no Windows Runtime on this thread (0x%08X); no music",
               static_cast<unsigned>(e.code()));
        return 1;
    }
    MusicReader reader;
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                                CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(&reader.wic)))) {
        Wh_Log(L"Music: no WIC; music without covers");
    }
    {
        MediaManager manager{nullptr};
        try {
            manager = MediaManager::RequestAsync().get();
        } catch (const winrt::hresult_error& e) {
            Wh_Log(L"Music: the media sessions are not available (0x%08X)",
                   static_cast<unsigned>(e.code()));
        }
        if (manager) {
            winrt::event_token sessionsToken{}, currentToken{};
            try {
                sessionsToken =
                    manager.SessionsChanged([](const auto&, const auto&) {
                        g_musicRewatch = true;
                        SetEvent(g_musicWake);
                    });
                currentToken = manager.CurrentSessionChanged(
                    [](const auto&, const auto&) { SetEvent(g_musicWake); });
            } catch (const winrt::hresult_error& e) {
                Wh_Log(L"Music: no session events (0x%08X)",
                       static_cast<unsigned>(e.code()));
            }
            std::vector<MusicWatch> watches;
            WatchSessions(manager, watches);
            PublishMusic(reader, manager);
            Wh_Log(L"Music: watching %zu media session(s)", watches.size());
            HANDLE handles[2] = {g_musicStop, g_musicWake};
            while (WaitForMultipleObjects(2, handles, FALSE, INFINITE) ==
                   WAIT_OBJECT_0 + 1) {
                RunMusicCommands(reader, manager);
                // A new track changes its details, timeline and state at once:
                // read once.
                if (WaitForSingleObject(g_musicStop, 60) == WAIT_OBJECT_0) {
                    break;
                }
                RunMusicCommands(reader, manager);
                if (g_musicRewatch.exchange(false)) {
                    WatchSessions(manager, watches);
                }
                PublishMusic(reader, manager);
            }
            UnwatchSessions(watches);
            try {
                if (sessionsToken.value) {
                    manager.SessionsChanged(sessionsToken);
                }
                if (currentToken.value) {
                    manager.CurrentSessionChanged(currentToken);
                }
            } catch (...) {
            }
        }
    }
    reader.cover.reset();
    reader.last = MusicState{};
    SafeRelease(reader.wic);
    winrt::uninit_apartment();
    return 0;
}

void StartMusic() {
    g_musicWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_musicStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_musicThread =
        g_musicWake && g_musicStop
            ? CreateThread(nullptr, 0, MusicThread, nullptr, 0, nullptr)
            : nullptr;
    if (!g_musicThread) {
        Wh_Log(L"Music: could not start its thread (%lu); the tile stays empty",
               GetLastError());
    }
}

void StopMusic() {
    if (g_musicStop) {
        SetEvent(g_musicStop);
    }
    if (g_musicThread) {
        // A player that hangs a call must not keep the dock from closing.
        if (WaitForSingleObject(g_musicThread, 3000) != WAIT_OBJECT_0) {
            Wh_Log(L"Music: its thread did not stop in time");
            return;  // it may still use the handles
        }
        CloseHandle(g_musicThread);
        g_musicThread = nullptr;
    }
    if (g_musicWake) {
        CloseHandle(g_musicWake);
        g_musicWake = nullptr;
    }
    if (g_musicStop) {
        CloseHandle(g_musicStop);
        g_musicStop = nullptr;
    }
}

// ---- Panels (one at a time, above its tile; closes when something else comes
// to the front) ----

enum class PanelKind {
    None,
    Clock,
    Music,
    Controls,
    Calendar,
    Weather,
    Timer
};

constexpr wchar_t kPanelClass[] = L"Lumen.Panel";
constexpr UINT_PTR kTimerTick = 6;

enum PanelHit {
    kHitNone = -1,
    kHitPrevMonth = 1,
    kHitNextMonth,
    kHitMonthLabel,
    kHitPrev,
    kHitPlay,
    kHitNext,
    kHitSeek,
    kHitClockSettings,
    kHitOther = 100,  // + index in g_music.others
};

struct PanelHitRect {
    D2D1_RECT_F rect;
    int id;
};

PanelKind g_panel = PanelKind::None;
HWND g_panelWnd = nullptr;
POINT g_panelPos{};
int g_panelHover = kHitNone;
int g_panelPress = kHitNone;
bool g_panelTracking = false;
int g_monthOffset = 0;
bool g_seeking = false;
float g_seekFrac = 0;
D2D1_RECT_F
g_seekTrack{};  // where the seek bar's thumb travels (window coordinates)
std::vector<PanelHitRect> g_panelHits;

void AddHit(const D2D1_RECT_F& rect, int id) {
    g_panelHits.push_back({rect, id});
}

int PanelHitAt(int x, int y) {
    for (const PanelHitRect& hit : g_panelHits) {
        if (x >= hit.rect.left && x < hit.rect.right && y >= hit.rect.top &&
            y < hit.rect.bottom) {
            return hit.id;
        }
    }
    return kHitNone;
}

// Header of every card: icon in a soft accent square, title, subtitle. Returns
// its height.
float PaintHeader(bool draw,
                  float left,
                  float top,
                  float width,
                  IconId icon,
                  const std::wstring& title,
                  const std::wstring& subtitle) {
    const float s = Geo().scale;
    const float y = top + 14 * s;
    const float box = 28 * s;
    const float textLeft = left + 16 * s + box + 10 * s;
    const float textW = std::fmax(1.0f, left + width - 16 * s - textLeft);
    Text t, sub;
    MakeText(t, title, 14 * s, 600, textW);
    if (!subtitle.empty()) {
        MakeText(sub, subtitle, 11.5f * s, 400, textW);
    }
    const float titleLine = 20 * s;
    const float subLine = subtitle.empty() ? 0 : 16 * s;
    const float row = std::fmax(box, titleLine + subLine);
    if (draw) {
        auto accent = AccentColour();
        if (g_panel == PanelKind::Music)
            AlbumColour(&accent, true);
        const float iconTop = std::round(y + (row - box) / 2);
        const float iconLeft = std::round(left + 16 * s);
        FillRounded(
            D2D1::RectF(iconLeft, iconTop, iconLeft + box, iconTop + box),
            8 * s, Alpha(accent, 0.15f));
        DrawGlyph(icon, D2D1::Point2F(iconLeft + box / 2, iconTop + box / 2),
                  15 * s, accent);
        const float textTop = y + (row - titleLine - subLine) / 2;
        PaintText(t, textLeft, InLine(textTop, titleLine, t), kFg);
        if (!subtitle.empty()) {
            PaintText(sub, textLeft, InLine(textTop + titleLine, subLine, sub),
                      kDim);
        }
    }
    return 14 * s + row + 10 * s;
}

// The clock's and the calendar's popup, in the Command Center's style: the
// time with seconds and the date, a round button for Windows' date and time
// settings, then one month or two side by side, then the events to come.
float PaintClockPanel(bool draw, float left, float top, float width) {
    const float s = Geo().scale;
    const D2D1_COLOR_F accent = AccentColour();
    const float x0 = left + 16 * s;
    const float innerW = width - 32 * s;
    float y = top + 16 * s;

    // 14:05:09 - the seconds smaller and dimmer, on the same baseline.
    std::wstring period;
    Text main, seconds, ampm;
    MakeText(main, HourMinute(g_now, &period), 34 * s, 600, 0, kTabular);
    MakeText(seconds, L":" + TwoDigits(g_now.wSecond), 18 * s, 600, 0,
             kTabular);
    if (!period.empty()) {
        MakeText(ampm, period, 14 * s, 600, 0);
    }
    const D2D1_RECT_F settings =
        D2D1::RectF(x0 + innerW - 30 * s, y + 4 * s, x0 + innerW, y + 34 * s);
    AddHit(settings, kHitClockSettings);
    if (draw) {
        const float mainY = InLine(y, 38 * s, main);
        const float baseline = mainY + main.baseline;
        float x = x0 + 2 * s;
        PaintText(main, x, mainY, kFg);
        x += main.width + 4 * s;
        PaintText(seconds, x, baseline - seconds.baseline, kDim);
        x += seconds.width + 4 * s;
        if (!period.empty()) {
            PaintText(ampm, x, baseline - ampm.baseline, kDim);
        }
        FillRounded(
            settings, 15 * s,
            g_panelHover == kHitClockSettings ? Alpha(kFg, .13f) : kInput);
        WCHAR gear = 0xE713;
        winrt::com_ptr<IDWriteTextFormat> symbols;
        if (g_dwrite &&
            SUCCEEDED(g_dwrite->CreateTextFormat(
                L"Segoe Fluent Icons", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
                DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 15 * s,
                L"", symbols.put()))) {
            symbols->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            symbols->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            g_brush->SetColor(kFg);
            g_rt->DrawText(&gear, 1, symbols.get(), settings, g_brush);
        }
    }
    y += 38 * s;
    // The date, then the week and the day of the year.
    std::wstring date = DateText(g_now, DATE_LONGDATE);
    if (!date.empty())
        date[0] = towupper(date[0]);
    WCHAR week[64];
    swprintf_s(week, Tr(L"Week %d · Day %d", L"Semana %d · Dia %d"),
               IsoWeek(g_now), DayOfYear(g_now));
    Text dateText, weekText;
    MakeText(dateText, date, 12.5f * s, 600, innerW - 4 * s);
    MakeText(weekText, week, 11.5f * s, 400, innerW - 4 * s);
    if (draw) {
        PaintText(dateText, x0 + 2 * s, InLine(y, 20 * s, dateText), kFg);
        PaintText(weekText, x0 + 2 * s, InLine(y + 20 * s, 18 * s, weekText),
                  kDim);
    }
    y += 38 * s + 12 * s;

    // The months: Monday first, today marked, a dot under the days with
    // events. One card, or two side by side (Calendar › Months); the round
    // arrows move between months and a click on a month's name comes back to
    // this one.
    const float pad = 12 * s;
    const float button = 28 * s;
    const float cell = 30 * s;
    const float weekdayRow = 22 * s;
    const int shown = g_settings.twoMonths ? 2 : 1;
    const float boxGap = 12 * s;
    const float boxW = (innerW - (shown - 1) * boxGap) / shown;
    struct MonthOf {
        int year, month, lead, days, rows;
    } months[2];
    int rows = 0;
    for (int m = 0; m < shown; ++m) {
        int year = g_now.wYear;
        int month = g_now.wMonth - 1 + g_monthOffset + m;  // 0-based, may run
        year += month >= 0 ? month / 12 : -((11 - month) / 12);
        month = ((month % 12) + 12) % 12 + 1;
        const int lead = (WeekdayOf(year, month, 1) + 6) % 7;
        const int days = DaysInMonth(year, month);
        months[m] = {year, month, lead, days, (lead + days + 6) / 7};
        rows = std::max(rows, months[m].rows);
    }
    const float boxH =
        pad + button + 8 * s + weekdayRow + rows * cell + pad - 4 * s;
    for (int m = 0; m < shown; ++m) {
        const auto [year, month, lead, days, ownRows] = months[m];
        const bool thisMonth = year == g_now.wYear && month == g_now.wMonth;
        const float bl = x0 + m * (boxW + boxGap);
        const D2D1_RECT_F box = D2D1::RectF(bl, y, bl + boxW, y + boxH);
        // The arrows on the last card.
        const bool arrows = m == shown - 1;
        const D2D1_RECT_F next = D2D1::RectF(box.right - pad - button, y + pad,
                                             box.right - pad, y + pad + button);
        const D2D1_RECT_F prev =
            D2D1::RectF(next.left - 6 * s - button, next.top, next.left - 6 * s,
                        next.bottom);
        const D2D1_RECT_F label = D2D1::RectF(
            box.left + pad, prev.top, arrows ? prev.left - 8 * s : box.right - pad,
            prev.bottom);
        if (arrows) {
            AddHit(prev, kHitPrevMonth);
            AddHit(next, kHitNextMonth);
        }
        AddHit(label, kHitMonthLabel);
        if (!draw)
            continue;
        FillRounded(box, 14 * s, kInput);
        if (arrows)
            for (const auto& [rect, id, glyph] :
                 {std::tuple{prev, static_cast<int>(kHitPrevMonth),
                             kIconChevronLeft},
                  std::tuple{next, static_cast<int>(kHitNextMonth),
                             kIconChevronRight}}) {
                const bool hover = g_panelHover == id;
                FillRounded(rect, button / 2, Alpha(kFg, hover ? .13f : .06f));
                DrawGlyph(glyph,
                          D2D1::Point2F((rect.left + rect.right) / 2,
                                        (rect.top + rect.bottom) / 2),
                          14 * s, hover ? kFg : kDim);
            }
        SYSTEMTIME first{};
        first.wYear = static_cast<WORD>(year);
        first.wMonth = static_cast<WORD>(month);
        first.wDay = 1;
        std::wstring name = DateText(first, DATE_YEARMONTH);
        if (!name.empty())
            name[0] = towupper(name[0]);
        Text monthText;
        MakeText(monthText, name, 13 * s, 600, label.right - label.left);
        PaintText(monthText, label.left + 2 * s,
                  InLine(label.top, button, monthText),
                  g_panelHover == kHitMonthLabel && g_monthOffset ? accent
                                                                  : kFg);

        const float colW = (boxW - 2 * pad) / 7;
        float rowTop = y + pad + button + 8 * s;
        for (int i = 0; i < 7; ++i) {
            Text d;
            MakeText(d, LocaleText(LOCALE_SSHORTESTDAYNAME1 + i), 10.5f * s,
                     600, colW);
            const float cx = box.left + pad + colW * i + colW / 2;
            PaintText(d, std::round(cx - d.width / 2),
                      InLine(rowTop, weekdayRow - 4 * s, d),
                      i >= 5 ? kFaint : kDim);
        }
        rowTop += weekdayRow;
        for (int day = 1; day <= days; ++day) {
            const int index = lead + day - 1;
            const float cx = box.left + pad + colW * (index % 7) + colW / 2;
            const float cy = rowTop + (index / 7) * cell + cell / 2;
            const bool today = thisMonth && day == g_now.wDay;
            if (today) {
                g_brush->SetColor(accent);
                g_rt->FillEllipse(
                    D2D1::Ellipse(D2D1::Point2F(cx, cy), 13 * s, 13 * s),
                    g_brush);
            }
            Text d;
            MakeText(d, std::to_wstring(day), 12 * s, today ? 600 : 400, 0,
                     kTabular);
            PaintText(d, std::round(cx - d.width / 2),
                      InLine(cy - 12 * s, 24 * s, d),
                      today            ? kOnAccent
                      : index % 7 >= 5 ? kDim
                                       : kFg);
            if (cal::HasEventOn(year, month, day)) {
                g_brush->SetColor(today ? kOnAccent : accent);
                g_rt->FillEllipse(
                    D2D1::Ellipse(D2D1::Point2F(cx, cy + 8.5f * s), 1.6f * s,
                                  1.6f * s),
                    g_brush);
            }
        }
    }
    y += boxH + 16 * s;
    // Under the months, the events still to come, when there is a calendar
    // (or its widget is on, to paste the link).
    if (!g_settings.hidden[kTileCalendar]) {  // only with the calendar widget on
        const float t = y - 16 * s;
        y = t + cal::PaintPanel(draw, left, t, width);
    }
    return y - top;
}

// The music's card: big cover, title, seek bar, controls, other players.
float PaintMusicPanel(bool draw, float left, float top, float width) {
    const float s = Geo().scale;
    auto accent = AccentColour();
    AlbumColour(&accent, true);
    const bool track = HasTrack();
    const DockApp player = track ? PlayerApp(g_music.appId) : DockApp{};
    const std::wstring subtitle =
        track ? std::wstring(Tr(L"From ", L"De ")) + player.name
              : std::wstring(Tr(L"Media from any app Windows can control",
                                L"Multimédia de qualquer app do Windows"));
    float y = top + PaintHeader(draw, left, top, width, kIconMusic,
                                Tr(L"Now Playing", L"A tocar"), subtitle);
    const float x0 = left + 16 * s;
    const float innerW = width - 32 * s;
    const float cx = left + width / 2;

    if (!track) {
        y += 24 * s;
        if (draw) {
            DrawGlyph(kIconMusic, D2D1::Point2F(cx, y + 11 * s), 22 * s,
                      kFaint);
        }
        y += 22 * s + 4 * s + 6 * s;
        Text title, message;
        MakeText(title,
                 g_music.known ? Tr(L"No media playing", L"Nada a tocar")
                               : Tr(L"Searching for media apps…",
                                    L"À procura de apps de música…"),
                 13 * s, 500, innerW);
        MakeText(message,
                 Tr(L"When an app shows playback controls in the Windows media "
                    L"flyout, its track "
                    L"appears here. Start something to see it.",
                    L"Quando uma app mostra controlos no painel de multimédia "
                    L"do Windows, a "
                    L"música aparece aqui. Põe algo a tocar para a veres."),
                 12 * s, 400, std::fmin(innerW, 260 * s), kWrap | kCentered);
        if (draw) {
            PaintText(title, std::round(cx - title.width / 2),
                      InLine(y, 19.5f * s, title), kFg);
        }
        y += 19.5f * s + 6 * s;
        if (draw) {
            PaintText(message, std::round(cx - std::fmin(innerW, 260 * s) / 2),
                      y, kDim);
        }
        y += message.height + 24 * s + 14 * s;
        return y - top;
    }

    // Cover as wide as the card, with a soft shadow, and the player's logo in
    // its corner.
    y += 4 * s;
    const float coverPx = std::round(innerW);
    const float coverLeft = std::round(x0);
    const D2D1_RECT_F cover = D2D1::RectF(
        coverLeft, std::round(y), coverLeft + coverPx, std::round(y) + coverPx);
    if (draw) {
        for (int i = 0; i < 6; ++i) {
            const float grow = (i + 1) * 3 * s;
            FillRounded(D2D1::RectF(cover.left - grow * 0.5f,
                                    cover.top + 6 * s - grow * 0.3f,
                                    cover.right + grow * 0.5f,
                                    cover.bottom + 6 * s + grow * 0.7f),
                        18 * s + grow, Rgba(0, 0, 0, 0.07f * (1 - i / 6.0f)));
        }
        DrawCover(cover, 18 * s, true);
        if (g_music.cover) {
            const float badge = 28 * s;
            const D2D1_POINT_2F c =
                D2D1::Point2F(cover.right - 8 * s - badge / 2,
                              cover.bottom - 8 * s - badge / 2);
            const int iconPx = static_cast<int>(std::lround(15 * s));
            if (ID2D1Bitmap* icon = IconFor(player, iconPx)) {
                g_brush->SetColor(Rgba(0, 0, 0, 0.45f));
                g_rt->FillEllipse(D2D1::Ellipse(c, badge / 2, badge / 2),
                                  g_brush);
                const float x = std::round(c.x - iconPx / 2.0f);
                const float iy = std::round(c.y - iconPx / 2.0f);
                g_rt->DrawBitmap(icon,
                                 D2D1::RectF(x, iy, x + iconPx, iy + iconPx),
                                 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            }
        }
    }
    y += coverPx + 12 * s;

    // Title with the equaliser, then artist · album.
    const float eqH = 12 * s;
    const float eqW = EqualizerWidth(eqH);
    Text title, artist;
    MakeText(title,
             !g_music.title.empty() ? g_music.title
                                    : Tr(L"Unknown title", L"Sem título"),
             15 * s, 600, std::fmax(1.0f, innerW - eqW - 8 * s));
    std::wstring line = !g_music.artist.empty()  ? g_music.artist
                        : !g_music.album.empty() ? g_music.album
                                                 : player.name;
    if (!g_music.album.empty() && g_music.album != line) {
        line += L" · " + g_music.album;
    }
    MakeText(artist, line, 12.5f * s, 400, innerW);
    if (draw) {
        const float groupW = eqW + 8 * s + title.width;
        const float x = std::round(cx - groupW / 2);
        const float lineH = 22.5f * s;
        DrawEqualizer(x, std::round(y + lineH / 2 + eqH / 2), eqH,
                      MusicPlaying(), accent);
        PaintText(title, x + eqW + 8 * s, InLine(y, lineH, title), kFg);
        PaintText(artist, std::round(cx - artist.width / 2),
                  InLine(y + lineH, 18.75f * s, artist), kDim);
    }
    y += 22.5f * s + 18.75f * s;

    // Seek bar: drag it (or click) to jump; the times under it.
    if (g_music.durationMs > 0) {
        y += 10 * s;
        const float sliderH = 22 * s;
        const float thumb = 18 * s;
        const D2D1_RECT_F slider = D2D1::RectF(x0, y, x0 + innerW, y + sliderH);
        g_seekTrack = D2D1::RectF(x0 + thumb / 2, y, x0 + innerW - thumb / 2,
                                  y + sliderH);
        if (g_music.canSeek) {
            AddHit(slider, kHitSeek);
        }
        const int64_t position =
            g_seeking ? static_cast<int64_t>(g_seekFrac * g_music.durationMs)
                      : MusicPositionMs();
        const float frac = static_cast<float>(position) / g_music.durationMs;
        if (draw) {
            const float opacity = g_music.canSeek ? 1.0f : 0.7f;
            const float trackH = 5 * s;
            const float cy = y + sliderH / 2;
            const D2D1_RECT_F bar =
                D2D1::RectF(x0, cy - trackH / 2, x0 + innerW, cy + trackH / 2);
            const float thumbX = g_seekTrack.left +
                                 (g_seekTrack.right - g_seekTrack.left) * frac;
            FillRounded(bar, trackH / 2, Alpha(kTrack, opacity));
            FillRounded(D2D1::RectF(bar.left, bar.top, thumbX, bar.bottom),
                        trackH / 2, Alpha(accent, opacity));
            g_brush->SetColor(Rgba(0, 0, 0, 0.18f * opacity));
            g_rt->FillEllipse(
                D2D1::Ellipse(D2D1::Point2F(thumbX, cy + 1.5f * s),
                              thumb / 2 + s, thumb / 2 + s),
                g_brush);
            g_brush->SetColor(Rgba(255, 255, 255, opacity));
            g_rt->FillEllipse(
                D2D1::Ellipse(D2D1::Point2F(thumbX, cy), thumb / 2, thumb / 2),
                g_brush);
        }
        y += sliderH - 2 * s;
        Text elapsed, left2;
        MakeText(elapsed, Duration(position), 11 * s, 400, 0, kTabular);
        MakeText(left2, L"-" + Duration(g_music.durationMs - position), 11 * s,
                 400, 0, kTabular);
        if (draw) {
            PaintText(elapsed, x0, InLine(y, 16.5f * s, elapsed), kFaint);
            PaintText(left2, x0 + innerW - left2.width,
                      InLine(y, 16.5f * s, left2), kFaint);
        }
        y += 16.5f * s;
    }

    // Previous, play/pause (the big accent one), next.
    y += 6 * s;
    {
        const float small = 40 * s;
        const float big = 48 * s;
        const float gap = 20 * s;
        const float rowH = big;
        float x = cx - (small * 2 + big + gap * 2) / 2;
        struct Button {
            int id;
            float size;
            bool enabled;
            IconId glyph;
        };
        const Button buttons[3] = {
            {kHitPrev, small, g_music.canPrevious, kIconPrev},
            {kHitPlay, big, g_music.canPlayPause,
             MusicPlaying() ? kIconPause : kIconPlay},
            {kHitNext, small, g_music.canNext, kIconNext},
        };
        for (const Button& b : buttons) {
            const D2D1_RECT_F rect =
                D2D1::RectF(x, y + (rowH - b.size) / 2, x + b.size,
                            y + (rowH + b.size) / 2);
            if (b.enabled) {
                AddHit(rect, b.id);
            }
            if (draw) {
                const D2D1_POINT_2F c = D2D1::Point2F(
                    (rect.left + rect.right) / 2, (rect.top + rect.bottom) / 2);
                const bool hover = b.enabled && g_panelHover == b.id;
                if (b.id == kHitPlay) {
                    D2D1_COLOR_F fill = accent;
                    if (hover) {
                        fill = Mix(Rgba(255, 255, 255), accent, 0.1f);
                    }
                    g_brush->SetColor(Alpha(fill, b.enabled ? 1.0f : 0.4f));
                    g_rt->FillEllipse(D2D1::Ellipse(c, b.size / 2, b.size / 2),
                                      g_brush);
                    // The triangle's weight sits left of its box: nudge it.
                    const float nudge = b.glyph == kIconPlay ? s : 0;
                    DrawGlyph(b.glyph, D2D1::Point2F(c.x + nudge, c.y), 22 * s,
                              Alpha(kOnAccent, b.enabled ? 1.0f : 0.4f));
                } else {
                    if (hover) {
                        g_brush->SetColor(kHoverFill);
                        g_rt->FillEllipse(
                            D2D1::Ellipse(c, b.size / 2, b.size / 2), g_brush);
                    }
                    DrawGlyph(b.glyph, c, 20 * s,
                              Alpha(kFg, b.enabled ? 1.0f : 0.3f));
                }
            }
            x += b.size + gap;
        }
        y += rowH + 12 * s;
    }

    // Other players: click one to show it instead.
    if (!g_music.others.empty()) {
        Text heading;
        MakeText(heading, Upper(Tr(L"Other players", L"Outros players")),
                 11 * s, 500, innerW);
        if (draw) {
            PaintText(heading, x0 + 4 * s, InLine(y, 16.5f * s, heading),
                      kFaint);
        }
        y += 16.5f * s + 6 * s;
        const float rowH = 48 * s;
        const float boxH = 8 * s + rowH * g_music.others.size();
        if (draw) {
            FillRounded(D2D1::RectF(x0, y, x0 + innerW, y + boxH), 12 * s,
                        kInput);
        }
        float rowTop = y + 4 * s;
        for (size_t i = 0; i < g_music.others.size(); ++i) {
            const OtherPlayer& other = g_music.others[i];
            const D2D1_RECT_F row = D2D1::RectF(
                x0 + 6 * s, rowTop, x0 + innerW - 6 * s, rowTop + rowH);
            const int id = kHitOther + static_cast<int>(i);
            AddHit(row, id);
            if (draw) {
                if (g_panelHover == id) {
                    FillRounded(row, 8 * s, kHoverFill);
                }
                const DockApp app = PlayerApp(other.appId);
                const float iconPx = std::round(16 * s);
                const float ix = row.left + 8 * s;
                const float iy =
                    std::round((row.top + row.bottom - iconPx) / 2);
                if (ID2D1Bitmap* icon =
                        IconFor(app, static_cast<int>(iconPx))) {
                    g_rt->DrawBitmap(
                        icon, D2D1::RectF(ix, iy, ix + iconPx, iy + iconPx),
                        1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
                } else {
                    DrawGlyph(kIconMusic,
                              D2D1::Point2F(ix + iconPx / 2, iy + iconPx / 2),
                              iconPx, kDim);
                }
                // Right side: a moving equaliser while it plays, else "Show".
                float rightW;
                Text show;
                if (other.playing) {
                    rightW = EqualizerWidth(10 * s);
                    DrawEqualizer(
                        row.right - 8 * s - rightW,
                        std::round((row.top + row.bottom) / 2 + 5 * s), 10 * s,
                        true, accent);
                } else {
                    MakeText(show, Tr(L"Show", L"Mostrar"), 12 * s, 400, 0);
                    rightW = show.width;
                    PaintText(show, row.right - 8 * s - show.width,
                              InLine(row.top, rowH, show), kDim);
                }
                const float textLeft = ix + iconPx + 10 * s;
                const float textW = std::fmax(
                    1.0f, row.right - 8 * s - rightW - 10 * s - textLeft);
                Text name, sub;
                MakeText(name, app.name, 13 * s, 400, textW);
                MakeText(sub,
                         !other.title.empty() ? other.title
                         : other.playing      ? Tr(L"Playing", L"A tocar")
                                              : Tr(L"Paused", L"Em pausa"),
                         11.5f * s, 400, textW);
                const float block = 19.5f * s + 17.25f * s;
                const float textTop = (row.top + row.bottom - block) / 2;
                PaintText(name, textLeft, InLine(textTop, 19.5f * s, name),
                          kFg);
                PaintText(sub, textLeft,
                          InLine(textTop + 19.5f * s, 17.25f * s, sub), kDim);
            }
            rowTop += rowH;
        }
        y += boxH + 12 * s;
    }
    y +=
        14 * s -
        12 * s;  // the card's bottom padding, after the last block's own margin
    return y - top;
}

// Device queries run in an MTA. Only the dock thread changes the model shown by
// Direct2D.
namespace radios = winrt::Windows::Devices::Radios;
namespace alerts = winrt::Windows::UI::Notifications;
using Listener = alerts::Management::UserNotificationListener;
using Access = alerts::Management::UserNotificationListenerAccessStatus;
using String = std::wstring;
enum class Page {
    Home,
    Wifi,
    Bluetooth,
    Outputs,
    Power,
    Notices,
    Tray,
    Editor,
    Session
};
Page g_page = Page::Home;
constexpr int EditorButton = 5;
constexpr UINT kWmWork = WM_APP + 14, kWmAlerts = WM_APP + 15;
struct Entry {
    String name, detail, key;
    bool active = false;
    UINT id = 0;
    GUID adapter{};
    GUID icon{};  // tray: the icon's GUID, or GUID_NULL with owner + uid
    HWND owner = nullptr;
    UINT uid = 0;
    int64_t created = 0;
    std::vector<BYTE> pixels;
    int signal = 0;  // Wi-Fi: 0-100
};
struct Model {
    std::vector<Entry> rows;
    String info;
    int wifi = -1, bluetooth = -1, brightness = -1;
    int wired = -1;  // cable: -1 no wired adapter, 0 unplugged, 1 connected
    bool wiredRoute = false;  // the internet goes through the cable (Wi-Fi, if
                              // on, is a backup)
    bool consent = false, noticesReady = false, external = false;
    int quiet = -1;
};
Model g_model;
unsigned g_epoch = 0;
int g_offset = 0;
bool g_pending = false;
bool g_dragLight = false;
D2D1_RECT_F g_lightTrack{};
void RedrawPanel();
void ClosePanel();
void OpenPanel(PanelKind);
void Relayout(PCWSTR);
void ApplySettings(bool keepPanel = false);
void LaunchApp(const DockApp&);
using Task = std::function<void()>;
std::mutex g_jobsLock;
std::condition_variable g_ready;
std::deque<Task> g_jobs, g_results;
bool g_exitWorker = false;
HANDLE g_worker = nullptr;
void ReturnResult(Task result) {
    std::lock_guard lock(g_jobsLock);
    if (g_exitWorker)
        return;
    g_results.push_back(std::move(result));
    if (!PostMessageW(g_wnd.load(), kWmWork, 0, 0))
        g_results.pop_back();
}
void RunResults() {
    std::deque<Task> batch;
    {
        std::lock_guard lock(g_jobsLock);
        batch.swap(g_results);
    }
    for (auto& f : batch)
        f();
}
DWORD WINAPI DeviceWorker(void*) {
    HRESULT hr = RoInitialize(RO_INIT_MULTITHREADED);
    if (FAILED(hr))
        Wh_Log(L"Device worker COM: 0x%08lX", hr);
    for (;;) {
        Task f;
        {
            std::unique_lock lock(g_jobsLock);
            g_ready.wait(lock, [] { return g_exitWorker || !g_jobs.empty(); });
            if (g_exitWorker)
                break;
            f = std::move(g_jobs.front());
            g_jobs.pop_front();
        }
        try {
            f();
        } catch (...) {
            Wh_Log(L"Device task failed");
        }
    }
    if (SUCCEEDED(hr))
        RoUninitialize();
    return 0;
}
bool Enqueue(Task task) {
    std::lock_guard lock(g_jobsLock);
    if (g_exitWorker)
        return false;
    if (!g_worker)
        g_worker = CreateThread(nullptr, 0, DeviceWorker, nullptr, 0, nullptr);
    if (!g_worker)
        return false;
    g_jobs.push_back(std::move(task));
    g_ready.notify_one();
    return true;
}
void StopWorker() {
    {
        std::lock_guard lock(g_jobsLock);
        g_exitWorker = true;
        g_jobs.clear();
        g_results.clear();
    }
    g_ready.notify_one();
    if (g_worker) {
        if (WaitForSingleObject(g_worker, 2500) != WAIT_OBJECT_0)
            Wh_Log(L"Device worker still finishing");
        CloseHandle(g_worker);
        g_worker = nullptr;
    }
}

// Change the default playback device, leaving the communications role alone.
struct AudioPolicy : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetMixFormat() = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDeviceFormat() = 0;
    virtual HRESULT STDMETHODCALLTYPE ResetDeviceFormat() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDeviceFormat() = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProcessingPeriod() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetProcessingPeriod() = 0;
    virtual HRESULT STDMETHODCALLTYPE GetShareMode() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetShareMode() = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyValue() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetPropertyValue() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDefaultEndpoint(PCWSTR, ERole) = 0;
};
String DeviceKey(IMMDevice* device) {
    LPWSTR raw = nullptr;
    if (!device || FAILED(device->GetId(&raw)) || !raw)
        return {};
    String key = raw;
    CoTaskMemFree(raw);
    return key;
}
void Outputs(Model& m, const String& requested) {
    winrt::com_ptr<IMMDeviceEnumerator> devices;
    winrt::check_hresult(CoCreateInstance(
        __uuidof(MMDeviceEnumerator), nullptr, CLSCTX_INPROC_SERVER,
        __uuidof(IMMDeviceEnumerator), devices.put_void()));
    auto current = [&](ERole role) {
        winrt::com_ptr<IMMDevice> dev;
        devices->GetDefaultAudioEndpoint(eRender, role, dev.put());
        return DeviceKey(dev.get());
    };
    if (!requested.empty()) {
        constexpr GUID cls = {0x870af99c,
                              0x171d,
                              0x4f9e,
                              {0xaf, 0x0d, 0xe6, 0x3d, 0xf4, 0x0c, 0x2b, 0xc9}};
        constexpr GUID iid = {0xf8679f50,
                              0x850a,
                              0x41cf,
                              {0x9c, 0x72, 0x43, 0x0f, 0x29, 0x02, 0x90, 0xc8}};
        winrt::com_ptr<AudioPolicy> policy;
        auto oldMedia = current(eMultimedia), oldConsole = current(eConsole);
        if (FAILED(CoCreateInstance(cls, nullptr, CLSCTX_ALL, iid,
                                    policy.put_void())) ||
            FAILED(
                policy->SetDefaultEndpoint(requested.c_str(), eMultimedia)) ||
            FAILED(policy->SetDefaultEndpoint(requested.c_str(), eConsole)) ||
            current(eMultimedia) != requested ||
            current(eConsole) != requested) {
            if (policy && !oldMedia.empty() &&
                current(eMultimedia) == requested)
                policy->SetDefaultEndpoint(oldMedia.c_str(), eMultimedia);
            if (policy && !oldConsole.empty() && current(eConsole) == requested)
                policy->SetDefaultEndpoint(oldConsole.c_str(), eConsole);
            m.info =
                Tr(L"Output change failed", L"Não foi possível mudar a saída");
        }
    }
    auto selected = current(eMultimedia);
    winrt::com_ptr<IMMDeviceCollection> all;
    winrt::check_hresult(
        devices->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, all.put()));
    UINT count = 0;
    winrt::check_hresult(all->GetCount(&count));
    for (UINT i = 0; i < count; ++i) {
        winrt::com_ptr<IMMDevice> d;
        if (FAILED(all->Item(i, d.put())))
            continue;
        auto key = DeviceKey(d.get());
        if (key.empty())
            continue;
        String name = Tr(L"Output ", L"Saída ") + std::to_wstring(i + 1);
        winrt::com_ptr<IPropertyStore> props;
        PROPVARIANT v{};
        constexpr PROPERTYKEY friendly = {
            {0xa45c254e,
             0xdf1c,
             0x4efd,
             {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}},
            14};
        if (SUCCEEDED(d->OpenPropertyStore(STGM_READ, props.put())) &&
            SUCCEEDED(props->GetValue(friendly, &v)) && v.vt == VT_LPWSTR &&
            v.pwszVal)
            name = v.pwszVal;
        PropVariantClear(&v);
        m.rows.push_back(
            {name, key == selected ? Tr(L"Default", L"Predefinida") : L"", key,
             key == selected});
    }
    std::stable_sort(m.rows.begin(), m.rows.end(),
                     [](auto& a, auto& b) { return a.active > b.active; });
}

struct AutoBstr {
    BSTR b;
    explicit AutoBstr(PCWSTR s) : b(SysAllocString(s)) {}
    ~AutoBstr() { SysFreeString(b); }
    operator BSTR() const { return b; }
};
// The laptop panel's brightness through the active power plan, like the
// Settings slider: Windows then changes the panel without showing its own
// brightness indicator. Only the value for the current power source (mains or
// battery) is written. False if it fails.
bool SchemeLight(int value) {
    static constexpr GUID kVideoGroup = {
        0x7516b95f,
        0xf776,
        0x4464,
        {0x8c, 0x53, 0x06, 0x16, 0x7f, 0x40, 0xcc, 0x99}};
    static constexpr GUID kVideoLevel = {
        0xaded5e82,
        0xb909,
        0x4619,
        {0x99, 0x49, 0xf5, 0xd7, 0x1d, 0xac, 0x0b, 0xcb}};
    GUID* scheme = nullptr;
    if (PowerGetActiveScheme(nullptr, &scheme) != ERROR_SUCCESS || !scheme)
        return false;
    SYSTEM_POWER_STATUS power{};
    const bool battery =
        GetSystemPowerStatus(&power) && power.ACLineStatus == 0;
    DWORD err = battery ? PowerWriteDCValueIndex(nullptr, scheme, &kVideoGroup,
                                                 &kVideoLevel, DWORD(value))
                        : PowerWriteACValueIndex(nullptr, scheme, &kVideoGroup,
                                                 &kVideoLevel, DWORD(value));
    if (err == ERROR_SUCCESS)
        err = PowerSetActiveScheme(nullptr, scheme);
    LocalFree(scheme);
    if (err != ERROR_SUCCESS)
        Wh_Log(L"Controls: brightness through the power plan failed (%lu)",
               err);
    return err == ERROR_SUCCESS;
}
// Use the laptop panel if present. A write never silently switches to another
// display.
int LaptopLight(int value) {
    winrt::com_ptr<IWbemLocator> locator;
    winrt::com_ptr<IWbemServices> svc;
    if (FAILED(CoCreateInstance(CLSID_WbemLocator, nullptr,
                                CLSCTX_INPROC_SERVER, IID_IWbemLocator,
                                locator.put_void())) ||
        FAILED(locator->ConnectServer(AutoBstr(L"ROOT\\WMI"), nullptr, nullptr,
                                      nullptr, 0, nullptr, nullptr,
                                      svc.put())) ||
        FAILED(CoSetProxyBlanket(svc.get(), RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE,
                                 nullptr, RPC_C_AUTHN_LEVEL_CALL,
                                 RPC_C_IMP_LEVEL_IMPERSONATE, nullptr,
                                 EOAC_NONE)))
        return -1;
    winrt::com_ptr<IEnumWbemClassObject> items;
    PCWSTR q =
        value < 0
            ? L"SELECT * FROM WmiMonitorBrightness WHERE Active=TRUE"
            : L"SELECT * FROM WmiMonitorBrightnessMethods WHERE Active=TRUE";
    if (FAILED(svc->ExecQuery(
            AutoBstr(L"WQL"), AutoBstr(q),
            WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY, nullptr,
            items.put())))
        return -1;
    winrt::com_ptr<IWbemClassObject> obj;
    ULONG n = 0;
    if (FAILED(items->Next(1500, 1, obj.put(), &n)) || !n)
        return -1;
    VARIANT v{};
    if (value < 0) {
        if (FAILED(obj->Get(L"CurrentBrightness", 0, &v, nullptr, nullptr)))
            return -1;
        int result = v.vt == VT_UI1 ? v.bVal : v.vt == VT_I4 ? v.lVal : -1;
        VariantClear(&v);
        return result;
    }
    // A panel WMI knows: change it the quiet way first (see SchemeLight).
    if (SchemeLight(value))
        return value;
    winrt::com_ptr<IWbemClassObject> cls, method, args;
    if (FAILED(svc->GetObject(AutoBstr(L"WmiMonitorBrightnessMethods"), 0,
                              nullptr, cls.put(), nullptr)) ||
        FAILED(cls->GetMethod(L"WmiSetBrightness", 0, method.put(), nullptr)) ||
        !method || FAILED(method->SpawnInstance(0, args.put())))
        return -1;
    v.vt = VT_I4;
    v.lVal = 0;
    if (FAILED(args->Put(L"Timeout", 0, &v, 0)))
        return -1;
    v.vt = VT_UI1;
    v.bVal = static_cast<BYTE>(value);
    if (FAILED(args->Put(L"Brightness", 0, &v, 0)))
        return -1;
    v = {};
    if (FAILED(obj->Get(L"__PATH", 0, &v, nullptr, nullptr)))
        return -1;
    winrt::com_ptr<IWbemClassObject> result;
    HRESULT hr =
        v.vt == VT_BSTR
            ? svc->ExecMethod(v.bstrVal, AutoBstr(L"WmiSetBrightness"), 0,
                              nullptr, args.get(), result.put(), nullptr)
            : E_FAIL;
    VariantClear(&v);
    if (FAILED(hr) || !result)
        return -1;
    // WmiSetBrightness has no return value on most panels: only a reported
    // non-zero code fails.
    VARIANT code{};
    hr = result->Get(L"ReturnValue", 0, &code, nullptr, nullptr);
    bool ok = FAILED(hr) || code.vt != VT_I4 || code.lVal == 0;
    VariantClear(&code);
    return ok ? value : -1;
}

int ExternalLight(HMONITOR monitor, int value) {
    DWORD count = 0;
    if (!monitor || !GetNumberOfPhysicalMonitorsFromHMONITOR(monitor, &count) ||
        !count || count > 16)
        return -1;
    std::vector<PHYSICAL_MONITOR> screens(count);
    if (!GetPhysicalMonitorsFromHMONITOR(monitor, count, screens.data()))
        return -1;
    int result = -1;
    for (auto& screen : screens) {
        DWORD now = 0, limit = 0;
        if (GetVCPFeatureAndVCPFeatureReply(screen.hPhysicalMonitor, 0x10,
                                            nullptr, &now, &limit) &&
            limit) {
            if (value < 0)
                result = int(std::lround(100.0 * now / limit));
            else if (SetVCPFeature(screen.hPhysicalMonitor, 0x10,
                                   DWORD(std::lround(value * .01 * limit))))
                result = value;
            break;
        }
    }
    DestroyPhysicalMonitors(count, screens.data());
    return result;
}
// Wi-Fi through the WLAN API: a 32-bit process (Windhawk 1.7.3) does not get
// the Wi-Fi radio from Radio::GetRadiosAsync, only the Bluetooth one.
void ReadWifi(Model& m, bool change, bool enable) {
    HANDLE handle = nullptr;
    DWORD version = 0;
    if (WlanOpenHandle(2, nullptr, &version, &handle))
        return;  // no Wi-Fi service on this PC
    std::unique_ptr<void, void (*)(void*)> closeHandle(
        handle, [](void* h) { WlanCloseHandle(h, nullptr); });
    WLAN_INTERFACE_INFO_LIST* cards = nullptr;
    if (WlanEnumInterfaces(handle, nullptr, &cards))
        return;
    std::unique_ptr<void, void (*)(void*)> freeCards(
        cards, [](void* p) { WlanFreeMemory(p); });
    for (DWORD i = 0; i < cards->dwNumberOfItems; ++i) {
        const GUID& id = cards->InterfaceInfo[i].InterfaceGuid;
        DWORD size = 0;
        WLAN_RADIO_STATE* radio = nullptr;
        if (WlanQueryInterface(handle, &id, wlan_intf_opcode_radio_state,
                               nullptr, &size, reinterpret_cast<void**>(&radio),
                               nullptr))
            continue;
        std::unique_ptr<void, void (*)(void*)> freeRadio(
            radio, [](void* p) { WlanFreeMemory(p); });
        bool on = false;
        for (DWORD k = 0;
             k < std::min<DWORD>(radio->dwNumberOfPhys, WLAN_MAX_PHY_INDEX);
             ++k) {
            WLAN_PHY_RADIO_STATE phy = radio->PhyRadioState[k];
            if (change) {
                phy.dot11SoftwareRadioState =
                    enable ? dot11_radio_state_on : dot11_radio_state_off;
                if (DWORD error = WlanSetInterface(
                        handle, &id, wlan_intf_opcode_radio_state, sizeof(phy),
                        &phy, nullptr)) {
                    Wh_Log(L"Controls: Wi-Fi radio change failed (%lu)", error);
                    m.info = Tr(L"Windows did not change Wi-Fi",
                                L"O Windows não alterou o Wi-Fi");
                    phy = radio->PhyRadioState[k];
                }
            }
            on |= phy.dot11SoftwareRadioState == dot11_radio_state_on &&
                  phy.dot11HardwareRadioState == dot11_radio_state_on;
        }
        m.wifi = std::max(m.wifi, int(on));
    }
}
// The cable: real wired adapters only (not virtual switches, filters or
// Bluetooth), and whether Windows sends internet traffic through a cable right
// now. With both plugged in, Windows prefers the cable and Wi-Fi stays
// connected as a backup. Asking for the route to 1.1.1.1 sends nothing over the
// network.
void ReadWired(Model& m) {
    MIB_IF_TABLE2* table = nullptr;
    if (DWORD error = GetIfTable2(&table)) {
        Wh_Log(L"Controls: GetIfTable2 failed (%lu); no cable status", error);
        return;
    }
    std::unique_ptr<MIB_IF_TABLE2, void (*)(MIB_IF_TABLE2*)> hold(
        table, [](MIB_IF_TABLE2* t) { FreeMibTable(t); });
    DWORD route = 0;
    const bool routed = GetBestInterface(0x01010101, &route) == NO_ERROR;
    bool routeWired = false;
    for (ULONG i = 0; i < table->NumEntries; ++i) {
        const MIB_IF_ROW2& row = table->Table[i];
        // A Hyper-V switch puts a virtual adapter on top of the cable: it
        // carries the route then.
        if (routed && row.InterfaceIndex == route)
            routeWired = row.Type == IF_TYPE_ETHERNET_CSMACD;
        if (row.Type != IF_TYPE_ETHERNET_CSMACD ||
            !row.InterfaceAndOperStatusFlags.HardwareInterface ||
            row.InterfaceAndOperStatusFlags.FilterInterface ||
            row.PhysicalMediumType != NdisPhysicalMedium802_3)
            continue;
        const bool up = row.OperStatus == IfOperStatusUp &&
                        row.MediaConnectState == MediaConnectStateConnected;
        m.wired = std::max(m.wired, int(up));
    }
    m.wiredRoute = m.wired == 1 && routeWired;
}
void ReadRadios(Model& m, int change = -1, bool enable = false) {
    ReadWired(m);
    ReadWifi(m, change == 0, enable);
    using namespace radios;
    for (auto r : Radio::GetRadiosAsync().get()) {
        auto type = r.Kind();
        if (type != RadioKind::Bluetooth)
            continue;
        if (change == 1 &&
            r.SetStateAsync(enable ? RadioState::On : RadioState::Off).get() !=
                RadioAccessStatus::Allowed)
            m.info = Tr(L"Radio access denied",
                        L"Sem permissão para alterar o rádio");
        m.bluetooth = std::max(m.bluetooth, int(r.State() == RadioState::On));
    }
}
void BluetoothList(Model& m) {
    namespace bt = winrt::Windows::Devices::Bluetooth;
    namespace en = winrt::Windows::Devices::Enumeration;
    auto props = winrt::single_threaded_vector<winrt::hstring>(
        {L"System.Devices.Aep.IsConnected"});
    for (auto selector :
         {bt::BluetoothDevice::GetDeviceSelectorFromPairingState(true),
          bt::BluetoothLEDevice::GetDeviceSelectorFromPairingState(true)}) {
        auto found =
            en::DeviceInformation::FindAllAsync(
                selector, props, en::DeviceInformationKind::AssociationEndpoint)
                .get();
        for (auto device : found) {
            String name = device.Name().c_str();
            if (name.empty())
                continue;
            bool on = winrt::unbox_value_or<bool>(
                device.Properties().TryLookup(
                    L"System.Devices.Aep.IsConnected"),
                false);
            auto it = std::find_if(m.rows.begin(), m.rows.end(),
                                   [&](auto& e) { return e.name == name; });
            Entry row{name, L"", device.Id().c_str(), on};
            if (it == m.rows.end())
                m.rows.push_back(row);
            else if (on)
                *it = row;
        }
    }
    std::stable_sort(m.rows.begin(), m.rows.end(),
                     [](auto& a, auto& b) { return a.active > b.active; });
}
void Networks(Model& m, const Entry& action) {
    struct Session {
        HANDLE handle = nullptr;
        WLAN_INTERFACE_INFO_LIST* cards = nullptr;
        ~Session() {
            if (cards)
                WlanFreeMemory(cards);
            if (handle)
                WlanCloseHandle(handle, nullptr);
        }
    } s;
    DWORD version = 0;
    winrt::check_win32(WlanOpenHandle(2, nullptr, &version, &s.handle));
    winrt::check_win32(WlanEnumInterfaces(s.handle, nullptr, &s.cards));
    for (DWORD i = 0; i < s.cards->dwNumberOfItems; ++i) {
        auto id = s.cards->InterfaceInfo[i].InterfaceGuid;
        if (action.id && IsEqualGUID(action.adapter, id)) {
            if (action.active)
                winrt::check_win32(WlanDisconnect(s.handle, &id, nullptr));
            else if (!action.key.empty()) {
                WLAN_CONNECTION_PARAMETERS p{};
                p.wlanConnectionMode = wlan_connection_mode_profile;
                p.strProfile = action.key.c_str();
                p.dot11BssType = dot11_BSS_type_infrastructure;
                winrt::check_win32(WlanConnect(s.handle, &id, &p, nullptr));
            }
            m.info = Tr(L"Updating connection…", L"A atualizar ligação…");
        }
        WLAN_AVAILABLE_NETWORK_LIST* list = nullptr;
        auto err =
            WlanGetAvailableNetworkList(s.handle, &id, 0, nullptr, &list);
        if (err == ERROR_ACCESS_DENIED) {
            m.info = Tr(L"Location permission required",
                        L"A lista requer acesso à localização");
            continue;
        }
        if (err)
            continue;
        std::unique_ptr<WLAN_AVAILABLE_NETWORK_LIST, decltype(&WlanFreeMemory)>
            hold(list, WlanFreeMemory);
        for (DWORD n = 0; n < list->dwNumberOfItems; ++n) {
            auto& net = list->Network[n];
            auto& ssid = net.dot11Ssid;
            if (!ssid.uSSIDLength || ssid.uSSIDLength > sizeof(ssid.ucSSID))
                continue;
            WCHAR name[64]{};
            MultiByteToWideChar(CP_UTF8, 0,
                                reinterpret_cast<LPCCH>(ssid.ucSSID),
                                ssid.uSSIDLength, name, 63);
            bool active = (net.dwFlags & WLAN_AVAILABLE_NETWORK_CONNECTED) != 0;
            // Windows lists a network once per profile and once without: one
            // row for each name.
            Entry row{name, L"", net.strProfileName, active, 1, id};
            row.signal = int(net.wlanSignalQuality);
            if (active && m.wiredRoute)
                row.detail = Tr(L"Backup: the internet goes through the cable",
                                L"Em reserva: a internet vai pelo cabo");
            auto same = std::find_if(m.rows.begin(), m.rows.end(),
                                     [&](auto& e) { return e.name == name; });
            if (same == m.rows.end())
                m.rows.push_back(std::move(row));
            else if (!same->active &&
                     (active || (same->key.empty() && !row.key.empty())))
                *same = std::move(row);
        }
    }
    std::stable_sort(m.rows.begin(), m.rows.end(), [](auto& a, auto& b) {
        return a.active != b.active ? a.active
                                    : !a.key.empty() && b.key.empty();
    });
}

// Never overwrite an unknown or concurrently changed profile.
int QuietHours(bool toggle) {
    using Query = LONG(NTAPI*)(const UINT64*, const void*, const void*, ULONG*,
                               void*, ULONG*);
    using Update = LONG(NTAPI*)(const UINT64*, const void*, ULONG, const void*,
                                const void*, ULONG, ULONG);
    auto dll = GetModuleHandleW(L"ntdll.dll");
    auto read =
        reinterpret_cast<Query>(GetProcAddress(dll, "NtQueryWnfStateData"));
    auto write =
        reinterpret_cast<Update>(GetProcAddress(dll, "NtUpdateWnfStateData"));
    constexpr UINT64 state = 0x0D83063EA3BF1C75ULL;
    ULONG stamp = 0, data = 0, size = sizeof(data);
    if (!read || !write ||
        read(&state, nullptr, nullptr, &stamp, &data, &size) < 0 || size != 4 ||
        data > 2)
        return -1;
    if (!toggle)
        return data ? 1 : 0;
    ULONG newValue = data ? 0 : 1;
    if (write(&state, &newValue, sizeof(newValue), nullptr, nullptr, stamp, 1) <
        0)
        return -1;
    return QuietHours(false) == int(newValue) ? int(newValue) : -1;
}
// Notification access is requested only by the explicit button, on the window
// thread.
winrt::event_token g_alertToken{};
// Released in StopAlerts; never by a destructor at process exit (it could block
// there).
[[clang::no_destroy]] Listener g_listener{nullptr};
// Some desktop hosts can read the authorized list but cannot subscribe to
// NotificationChanged. Watch only a directory-change signal, never its files.
HANDLE g_alertSignal = nullptr, g_alertWait = nullptr;
void CALLBACK OnAlertSignal(PVOID context, BOOLEAN) {
    if (auto h = g_wnd.load())
        PostMessageW(h, kWmAlerts, 0, 0);
    FindNextChangeNotification(static_cast<HANDLE>(context));
}
void WatchAlerts() {
    if (g_alertToken.value || g_alertSignal)
        return;
    try {
        g_listener = Listener::Current();
        if (g_listener.GetAccessStatus() != Access::Allowed) {
            g_listener = nullptr;
            return;
        }
        g_alertToken =
            g_listener.NotificationChanged([](auto const&, auto const&) {
                if (auto h = g_wnd.load())
                    PostMessageW(h, kWmAlerts, 0, 0);
            });
    } catch (...) {
        if (!g_listener)
            return;
        try {
            if (g_listener.GetAccessStatus() != Access::Allowed)
                return;
        } catch (...) {
            return;
        }
        WCHAR path[MAX_PATH]{};
        DWORD len = ExpandEnvironmentStringsW(
            L"%LOCALAPPDATA%\\Microsoft\\Windows\\Notifications", path,
            MAX_PATH);
        if (!len || len > MAX_PATH)
            return;
        HANDLE signal = FindFirstChangeNotificationW(
            path, FALSE, FILE_NOTIFY_CHANGE_LAST_WRITE);
        if (signal == INVALID_HANDLE_VALUE) {
            Wh_Log(L"Notifications: using periodic refresh");
            return;
        }
        if (!RegisterWaitForSingleObject(&g_alertWait, signal, OnAlertSignal,
                                         signal, INFINITE,
                                         WT_EXECUTEINWAITTHREAD)) {
            FindCloseChangeNotification(signal);
            Wh_Log(L"Notifications: no change signal");
            return;
        }
        g_alertSignal = signal;
    }
}
void StopAlerts() {
    if (g_alertWait)
        UnregisterWaitEx(g_alertWait, INVALID_HANDLE_VALUE);
    if (g_alertSignal)
        FindCloseChangeNotification(g_alertSignal);
    g_alertWait = g_alertSignal = nullptr;
    if (g_listener && g_alertToken.value)
        g_listener.NotificationChanged(g_alertToken);
    g_listener = nullptr;
    g_alertToken = {};
}
void RequestAlerts() {
    try {
        auto operation = Listener::Current().RequestAccessAsync();
        operation.Completed([](auto const&, auto) {
            if (auto h = g_wnd.load())
                PostMessageW(h, kWmAlerts, 1, 0);
        });
    } catch (...) {
        g_model.info = Tr(L"Windows denied notification access",
                          L"Windows não autorizou a leitura");
    }
}
// Windows' notification database, read only: never written or copied.
// winsqlite3 is __stdcall on 32-bit Windows (WINAPI); on 64-bit the attribute
// changes nothing.
namespace wpn {
struct Db;
struct Statement;
struct Sqlite {
    HMODULE module = LoadLibraryExW(L"winsqlite3.dll",
                                    nullptr,
                                    LOAD_LIBRARY_SEARCH_SYSTEM32);
    int(WINAPI* open)(const char*, Db**, int, const char*) = nullptr;
    int(WINAPI* close)(Db*) = nullptr;
    int(WINAPI* prepare)(Db*, const char*, int, Statement**, const char**) =
        nullptr;
    int(WINAPI* bind)(Statement*, int, int64_t) = nullptr;
    int(WINAPI* step)(Statement*) = nullptr;
    const void*(WINAPI* blob)(Statement*, int) = nullptr;
    int(WINAPI* size)(Statement*, int) = nullptr;
    int64_t(WINAPI* integer)(Statement*, int) = nullptr;
    int(WINAPI* done)(Statement*) = nullptr;
    Db* db = nullptr;
    explicit Sqlite(const String& path) {
        if (!module || path.empty())
            return;
        bool ok = true;
        auto get = [&](auto& function, const char* name) {
            function =
                reinterpret_cast<std::remove_reference_t<decltype(function)>>(
                    GetProcAddress(module, name));
            ok = ok && function;
        };
        get(open, "sqlite3_open_v2");
        get(close, "sqlite3_close");
        get(prepare, "sqlite3_prepare_v2");
        get(bind, "sqlite3_bind_int64");
        get(step, "sqlite3_step");
        get(blob, "sqlite3_column_blob");
        get(size, "sqlite3_column_bytes");
        get(integer, "sqlite3_column_int64");
        get(done, "sqlite3_finalize");
        if (!ok)
            return;
        if (open(winrt::to_string(path).c_str(), &db,
                 1 /* SQLITE_OPEN_READONLY */, nullptr) &&
            db) {
            close(db);
            db = nullptr;
        }
    }
    ~Sqlite() {
        if (db)
            close(db);
        if (module)
            FreeLibrary(module);
    }
    Sqlite(const Sqlite&) = delete;
    Sqlite& operator=(const Sqlite&) = delete;
    // Runs one query (with ?1 bound to arg when given) and calls row for each
    // row.
    template <class Row>
    bool Query(const char* sql, const int64_t* arg, Row row) {
        Statement* stmt = nullptr;
        if (!db || prepare(db, sql, -1, &stmt, nullptr) || !stmt)
            return false;
        std::unique_ptr<Statement, decltype(done)> guard(stmt, done);
        if (arg && bind(stmt, 1, *arg))
            return false;
        while (step(stmt) == 100 /* SQLITE_ROW */)
            row(stmt);
        return true;
    }
    String Text(Statement* stmt, int column, int limit = 1024) {
        auto bytes = static_cast<const char*>(blob(stmt, column));
        int n = size(stmt, column);
        return bytes && n > 0 && n <= limit
                   ? String(winrt::to_hstring(std::string_view(bytes, n)))
                   : String();
    }
};
String Path() {
    PWSTR raw = nullptr;
    if (FAILED(SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &raw)))
        return {};
    String path =
        String(raw) + L"\\Microsoft\\Windows\\Notifications\\wpndatabase.db";
    CoTaskMemFree(raw);
    return path;
}
// The sender (AppUserModelID) of one notification, or of all when id is null.
using Senders = std::unordered_map<UINT, String>;
Senders ReadSenders(const UINT* id) {
    Senders senders;
    Sqlite sql(Path());
    const int64_t arg = id ? *id : 0;
    const bool ok =
        sql.Query(id ? "SELECT n.Id,h.PrimaryId FROM Notification n JOIN "
                       "NotificationHandler h "
                       "ON h.RecordId=n.HandlerId WHERE n.Id=?1"
                     : "SELECT n.Id,h.PrimaryId FROM Notification n JOIN "
                       "NotificationHandler h "
                       "ON h.RecordId=n.HandlerId",
                  id ? &arg : nullptr, [&](Statement* stmt) {
                      if (auto app = sql.Text(stmt, 1); !app.empty())
                          senders[UINT(sql.integer(stmt, 0))] = std::move(app);
                  });
    if (!ok)
        Wh_Log(
            L"Notifications: cannot read the senders from Windows' database");
    return senders;
}
// An app's name from its AppUserModelID, as the Start menu shows it. Worker
// threads only.
String SenderName(const String& app) {
    static std::mutex lock;
    static std::unordered_map<String, String> names;
    {
        std::lock_guard guard(lock);
        if (auto known = names.find(app); known != names.end())
            return known->second;
    }
    String name;
    IShellItem* item = nullptr;
    if (SUCCEEDED(SHCreateItemInKnownFolder(kAppsFolder, 0, app.c_str(),
                                            IID_PPV_ARGS(&item)))) {
        PWSTR text = nullptr;
        if (SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &text))) {
            name = text;
            CoTaskMemFree(text);
        }
        item->Release();
    }
    if (name.empty())
        name = FileStem(app);
    std::lock_guard guard(lock);
    return names[app] = name;
}
// Who sent a notification. The listener says it in 64-bit processes; in the
// 32-bit dock (Windhawk 1.7.3) AppInfo fails with E_NOTIMPL, so it comes from
// the database instead. cache holds every sender, read once on the first miss.
bool SenderOf(const alerts::UserNotification& n,
              String& key,
              String* name,
              std::optional<Senders>* cache) {
    try {
        auto info = n.AppInfo();
        key = info.AppUserModelId().c_str();
        if (name)
            *name = info.DisplayInfo().DisplayName().c_str();
        if (!key.empty())
            return true;
    } catch (...) {
    }
    const UINT id = n.Id();
    Senders single;
    const Senders* senders = &single;
    if (cache) {
        if (!*cache)
            *cache = ReadSenders(nullptr);
        senders = &**cache;
    } else
        single = ReadSenders(&id);
    auto found = senders->find(id);
    if (found == senders->end() && cache) {
        // Newer than the cached list, or not committed yet (the change event
        // can come first).
        single = ReadSenders(&id);
        if (single.empty() &&
            FileTimeNow() - n.CreationTime().time_since_epoch().count() <
                100000000) {
            Sleep(220);
            single = ReadSenders(&id);
        }
        senders = &single;
        found = single.find(id);
    }
    if (found == senders->end())
        return false;
    key = found->second;
    if (name)
        *name = SenderName(key);
    return true;
}
}  // namespace wpn

void ReadNotices(Model& m, const std::vector<Entry>& dismiss) {
    auto listener = Listener::Current();
    auto status = listener.GetAccessStatus();
    if (status != Access::Allowed) {
        m.consent = status == Access::Unspecified;
        m.info = m.consent ? Tr(L"Permission required",
                                L"É necessária a tua autorização")
                           : Tr(L"Windows denied access",
                                L"Sem acesso às notificações do Windows");
        return;
    }
    std::optional<wpn::Senders> senders;
    // Only IDs the user has seen; never clear new arrivals during a group
    // dismissal.
    for (auto& e : dismiss) {
        try {
            auto current = listener.GetNotification(e.id);
            String key;
            if (current &&
                current.CreationTime().time_since_epoch().count() ==
                    e.created &&
                wpn::SenderOf(current, key, nullptr, &senders) && e.key == key)
                listener.RemoveNotification(e.id);
        } catch (...) {
            m.info = Tr(L"Some items could not be cleared",
                        L"Alguns avisos não foram removidos");
        }
    }
    auto all =
        listener.GetNotificationsAsync(alerts::NotificationKinds::Toast).get();
    m.noticesReady = true;
    std::vector<alerts::UserNotification> sorted;
    for (auto n : all)
        sorted.push_back(n);
    std::stable_sort(sorted.begin(), sorted.end(), [](auto& a, auto& b) {
        return a.CreationTime() > b.CreationTime();
    });
    for (auto& n : sorted)
        try {
            Entry row;
            row.id = n.Id();
            row.created = n.CreationTime().time_since_epoch().count();
            if (!wpn::SenderOf(n, row.key, &row.name, &senders) ||
                banners::SystemSender(row.key.c_str()))
                continue;
            if (row.name.empty())
                row.name = row.key;
            auto binding = n.Notification().Visual().GetBinding(
                alerts::KnownNotificationBindings::ToastGeneric());
            if (!binding)
                continue;
            for (auto el : binding.GetTextElements()) {
                String text = el.Text().c_str();
                if (text.empty())
                    continue;
                if (!row.detail.empty())
                    row.detail += L" · ";
                row.detail += text.substr(0, 512);
            }
            if (row.detail.empty())
                continue;
            auto last =
                std::find_if(m.rows.rbegin(), m.rows.rend(), [&](auto& r) {
                    return r.key == row.key && r.name == row.name;
                });
            if (last == m.rows.rend())
                m.rows.push_back(std::move(row));
            else
                m.rows.insert(last.base(), std::move(row));
        } catch (...) { /* A toast may disappear during enumeration. */
        }
}

std::vector<BYTE> DecodePixels(std::vector<BYTE>&, IWICImagingFactory*, UINT);
// Decode the icon stored by Windows rather than substituting the program's main
// icon.
std::vector<BYTE> TrayPixels(HKEY key, IWICImagingFactory* factory) {
    DWORD length = 0;
    if (!factory ||
        RegGetValueW(key, nullptr, L"IconSnapshot", RRF_RT_REG_BINARY, nullptr,
                     nullptr, &length) ||
        length < 8 || length > 1024 * 1024)
        return {};
    std::vector<BYTE> bytes(length);
    if (RegGetValueW(key, nullptr, L"IconSnapshot", RRF_RT_REG_BINARY, nullptr,
                     bytes.data(), &length) ||
        length < 8 || memcmp(bytes.data(), "\x89PNG\r\n\x1a\n", 8))
        return {};
    return DecodePixels(bytes, factory, 512);
}
std::vector<BYTE> DecodePixels(std::vector<BYTE>& bytes,
                               IWICImagingFactory* factory,
                               UINT limit) {
    DWORD length = static_cast<DWORD>(bytes.size());
    winrt::com_ptr<IWICStream> stream;
    winrt::com_ptr<IWICBitmapDecoder> decoder;
    winrt::com_ptr<IWICBitmapFrameDecode> frame;
    winrt::com_ptr<IWICFormatConverter> convert;
    winrt::com_ptr<IWICBitmapScaler> scale;
    UINT width = 0, height = 0;
    std::vector<BYTE> pixels(48 * 48 * 4);
    if (FAILED(factory->CreateStream(stream.put())) ||
        FAILED(stream->InitializeFromMemory(bytes.data(), length)) ||
        FAILED(factory->CreateDecoderFromStream(stream.get(), nullptr,
                                                WICDecodeMetadataCacheOnDemand,
                                                decoder.put())) ||
        FAILED(decoder->GetFrame(0, frame.put())) ||
        FAILED(frame->GetSize(&width, &height)) || !width || !height ||
        width > limit || height > limit ||
        FAILED(factory->CreateFormatConverter(convert.put())) ||
        FAILED(convert->Initialize(frame.get(), GUID_WICPixelFormat32bppPBGRA,
                                   WICBitmapDitherTypeNone, nullptr, 0,
                                   WICBitmapPaletteTypeCustom)) ||
        FAILED(factory->CreateBitmapScaler(scale.put())))
        return {};
    winrt::com_ptr<IWICBitmapClipper> crop;
    UINT side = std::min(width, height);
    WICRect box{int((width - side) / 2), int((height - side) / 2), int(side),
                int(side)};
    if (FAILED(factory->CreateBitmapClipper(crop.put())) ||
        FAILED(crop->Initialize(convert.get(), &box)) ||
        FAILED(scale->Initialize(crop.get(), 48, 48,
                                 WICBitmapInterpolationModeFant)) ||
        FAILED(scale->CopyPixels(nullptr, 48 * 4, UINT(pixels.size()),
                                 pixels.data())))
        return {};
    return pixels;
}

namespace photos {
constexpr DWORD kLimit = 512 * 1024;
String LocalRoot() {
    PWSTR raw = nullptr;
    if (FAILED(SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &raw)))
        return {};
    String path(raw);
    CoTaskMemFree(raw);
    return path;
}

// The public listener supplies IDs and text, but omits appLogoOverride.
// Only look up the single visible notification. No writes or database copies.
String Payload(const String& path, UINT id) {
    wpn::Sqlite sql(path);
    String xml;
    const int64_t arg = id;
    sql.Query("SELECT Payload FROM Notification WHERE Id=?1", &arg,
              [&](wpn::Statement* stmt) {
                  if (xml.empty())
                      xml = sql.Text(stmt, 0, int(kLimit));
              });
    return xml;
}

String PhotoPath(const String& uri, const String& app, const String& root) {
    auto lower = Lower(uri);
    String path;
    if (lower.starts_with(L"ms-appdata:///")) {
        auto sep = app.find(L'!');
        if (sep == String::npos || !sep || root.empty())
            return {};
        String family = app.substr(0, sep);
        if (family.find_first_not_of(L"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMN"
                                     L"OPQRSTUVWXYZ0123456789._-") !=
                String::npos ||
            family == L"." || family == L"..")
            return {};
        auto slash = lower.find(L'/', 14);
        if (slash == String::npos)
            return {};
        auto folder = lower.substr(14, slash - 14);
        PCWSTR sub = folder == L"local"     ? L"LocalState"
                     : folder == L"roaming" ? L"RoamingState"
                     : folder == L"temp"    ? L"TempState"
                                            : nullptr;
        if (!sub)
            return {};
        path = root + L"\\Packages\\" + family + L"\\" + sub + L"\\" +
               String(winrt::Windows::Foundation::Uri::UnescapeComponent(
                   uri.substr(slash + 1)));
    } else if (lower.starts_with(L"file:///")) {
        path =
            winrt::Windows::Foundation::Uri::UnescapeComponent(uri.substr(8));
    } else
        path = uri;
    std::replace(path.begin(), path.end(), L'/', L'\\');
    if (path.size() < 4 || path[1] != L':' || path[2] != L'\\' ||
        path.find(L':', 2) != String::npos ||
        path.find(L'\0') != String::npos ||
        path.find(L"\\..") != String::npos ||
        GetDriveTypeW(path.substr(0, 3).c_str()) != DRIVE_FIXED)
        return {};
    return path;
}
std::vector<BYTE> FilePhoto(const String& path) {
    if (path.empty())
        return {};
    winrt::handle file(CreateFileW(
        path.c_str(), GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
        OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OPEN_REPARSE_POINT,
        nullptr));
    LARGE_INTEGER size{};
    if (!file || file.get() == INVALID_HANDLE_VALUE ||
        !GetFileSizeEx(file.get(), &size) || size.QuadPart <= 0 ||
        size.QuadPart > kLimit)
        return {};
    std::vector<BYTE> bytes(size.LowPart);
    DWORD count = 0;
    if (!ReadFile(file.get(), bytes.data(), size.LowPart, &count, nullptr) ||
        count != size.LowPart)
        return {};
    return bytes;
}

// No redirects, cookies or credentials. Signed image URLs stay in memory.
bool WhatsAppHost(const String& app,
                  const String& url,
                  String& host,
                  String& resource) {
    if (!Lower(app).starts_with(L"5319275a.whatsappdesktop_cv1g1gvanyjgm!") ||
        !Lower(url).starts_with(L"https://") || url.size() > 8192 ||
        url.find_first_of(L"\\#\r\n\t ") != String::npos ||
        url.find(L'\0') != String::npos)
        return false;
    auto slash = url.find(L'/', 8);
    if (slash == String::npos)
        return false;
    host = Lower(url.substr(8, slash - 8));
    if (host.empty() || host.front() == L'.' ||
        host.find(L"..") != String::npos || !host.ends_with(L".whatsapp.net") ||
        host.find_first_not_of(L"abcdefghijklmnopqrstuvwxyz0123456789.-") !=
            String::npos)
        return false;
    resource = url.substr(slash);
    return true;
}
std::vector<BYTE> RemotePhoto(const String& app, const String& url) {
    String host, resource;
    if (!g_settings.whatsAppPhotos)
        return {};  // off by default: no network at all
    if (!WhatsAppHost(app, url, host, resource))
        return {};
    using Http = std::unique_ptr<void, decltype(&WinHttpCloseHandle)>;
    Http session(WinHttpOpen(L"Lumen", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                             nullptr, nullptr, 0),
                 WinHttpCloseHandle);
    if (!session || !WinHttpSetTimeouts(session.get(), 600, 700, 700, 900))
        return {};
    Http connection(WinHttpConnect(session.get(), host.c_str(), 443, 0),
                    WinHttpCloseHandle);
    if (!connection)
        return {};
    Http req(WinHttpOpenRequest(
                 connection.get(), L"GET", resource.c_str(), nullptr, nullptr,
                 nullptr, WINHTTP_FLAG_SECURE | WINHTTP_FLAG_ESCAPE_DISABLE),
             WinHttpCloseHandle);
    DWORD disable = WINHTTP_DISABLE_REDIRECTS | WINHTTP_DISABLE_COOKIES |
                    WINHTTP_DISABLE_AUTHENTICATION;
    if (!req ||
        !WinHttpSetOption(req.get(), WINHTTP_OPTION_DISABLE_FEATURE, &disable,
                          sizeof(disable)) ||
        !WinHttpSendRequest(req.get(), nullptr, 0, nullptr, 0, 0, 0) ||
        !WinHttpReceiveResponse(req.get(), nullptr))
        return {};
    DWORD status = 0, len = sizeof(status);
    if (!WinHttpQueryHeaders(
            req.get(), WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
            nullptr, &status, &len, nullptr) ||
        status != 200)
        return {};
    std::vector<BYTE> data;
    auto start = GetTickCount64();
    while (GetTickCount64() - start < 1500) {
        BYTE buf[8192];
        DWORD n = 0;
        if (!WinHttpReadData(req.get(), buf, sizeof(buf), &n) ||
            data.size() + n > kLimit)
            return {};
        if (!n)
            return data;
        data.insert(data.end(), buf, buf + n);
    }
    return {};
}
std::vector<BYTE> Extract(const String& xml,
                          const String& app,
                          const String& root,
                          bool officialWhatsApp) {
    if (xml.empty())
        return {};
    namespace dom = winrt::Windows::Data::Xml::Dom;
    dom::XmlLoadSettings options;
    options.ProhibitDtd(true);
    options.ResolveExternals(false);
    options.MaxElementDepth(32);
    dom::XmlDocument doc;
    doc.LoadXml(xml, options);
    String remote;
    for (auto node : doc.GetElementsByTagName(L"image")) {
        auto element = node.as<dom::XmlElement>();
        if (!SameText(element.GetAttribute(L"placement").c_str(),
                      L"appLogoOverride"))
            continue;
        String uri = element.GetAttribute(L"src").c_str();
        if (uri.empty())
            continue;
        if (Lower(uri).starts_with(L"https://")) {
            if (remote.empty())
                remote = uri;
            continue;
        }
        auto bytes = FilePhoto(PhotoPath(uri, app, root));
        if (!bytes.empty())
            return bytes;
    }
    return officialWhatsApp ? RemotePhoto(app, remote) : std::vector<BYTE>{};
}
std::vector<BYTE> Load(const NoticeId& n) {
    auto listener = Listener::Current();
    if (listener.GetAccessStatus() != Access::Allowed)
        return {};
    auto current = listener.GetNotification(n.id);
    String sender;
    if (!current ||
        current.CreationTime().time_since_epoch().count() != n.created ||
        !wpn::SenderOf(current, sender, nullptr, nullptr) || n.key != sender)
        return {};
    auto root = LocalRoot();
    if (root.empty())
        return {};
    const auto path =
        root + L"\\Microsoft\\Windows\\Notifications\\wpndatabase.db";
    auto xml = Payload(path, n.id);
    // NotificationChanged can arrive before Windows commits the XML.
    if (xml.empty() && FileTimeNow() - n.created < 100000000) {
        Sleep(220);
        if (listener.GetAccessStatus() != Access::Allowed)
            return {};
        xml = Payload(path, n.id);
    }
    if (xml.empty())
        return {};
    // The package family is the AppUserModelID before its '!'.
    const bool officialWhatsApp =
        SameText(sender.substr(0, sender.find(L'!')),
                 L"5319275A.WhatsAppDesktop_cv1g1gvanyjgm");
    auto bytes = Extract(xml, n.key, root, officialWhatsApp);
    if (bytes.size() < 12 || (memcmp(bytes.data(), "\x89PNG\r\n\x1a\n", 8) &&
                              memcmp(bytes.data(), "\xff\xd8", 2) &&
                              (memcmp(bytes.data(), "RIFF", 4) ||
                               memcmp(bytes.data() + 8, "WEBP", 4))))
        return {};
    winrt::com_ptr<IWICImagingFactory> factory;
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                                CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(factory.put()))))
        return {};
    return DecodePixels(bytes, factory.get(), 4096);
}

struct Photo {
    NoticeId key;
    std::vector<BYTE> pixels;
};
std::deque<Photo> cache;
std::mutex lock;
std::condition_variable ready;
std::deque<NoticeId> requests;
bool stopping = false;
HANDLE thread = nullptr;
DWORD WINAPI Worker(void*) {
    HRESULT hr = RoInitialize(RO_INIT_MULTITHREADED);
    for (;;) {
        NoticeId id;
        {
            std::unique_lock guard(lock);
            ready.wait(guard, [] { return stopping || !requests.empty(); });
            if (stopping)
                break;
            id = std::move(requests.front());
            requests.pop_front();
        }
        std::vector<BYTE> pixels;
        if (SUCCEEDED(hr))
            try {
                pixels = Load(id);
            } catch (...) {
            }
        ReturnResult([id, pixels = std::move(pixels)]() mutable {
            for (auto& photo : cache)
                if (photo.key == id) {
                    photo.pixels = std::move(pixels);
                    if (!photo.pixels.empty() &&
                        g_panel == PanelKind::Controls &&
                        g_page == Page::Notices)
                        RedrawPanel();
                    break;
                }
        });
    }
    if (SUCCEEDED(hr))
        RoUninitialize();
    return 0;
}
void Clear(bool shutdown = false) {
    cache.clear();
    {
        std::lock_guard guard(lock);
        requests.clear();
        if (shutdown)
            stopping = true;
    }
    if (shutdown && thread) {
        ready.notify_one();
        if (WaitForSingleObject(thread, 1000) != WAIT_OBJECT_0)
            Wh_Log(L"Photos: the thread did not stop in time");
        CloseHandle(thread);
        thread = nullptr;
    }
}
const std::vector<BYTE>* Get(const Entry& row, bool urgent) {
    NoticeId id{row.id, row.created, row.key, row.name};
    for (auto& p : cache)
        if (p.key == id)
            return p.pixels.empty() ? nullptr : &p.pixels;
    if (std::find(g_notices.begin(), g_notices.end(), id) == g_notices.end())
        return nullptr;
    std::lock_guard guard(lock);
    if (stopping || (!urgent && requests.size() >= 16))
        return nullptr;
    if (!thread)
        thread = CreateThread(nullptr, 0, Worker, nullptr, 0, nullptr);
    if (!thread)
        return nullptr;
    if (cache.size() >= 64)
        cache.pop_front();
    cache.push_back({id});
    if (urgent)
        requests.push_front(id);
    else
        requests.push_back(id);
    ready.notify_one();
    return nullptr;
}
bool Draw(const Entry& row, float x, float y, float side, bool banner) {
    auto pixels = Get(row, banner);
    if (!pixels)
        return false;
    winrt::com_ptr<ID2D1Bitmap> bitmap;
    winrt::com_ptr<ID2D1BitmapBrush> brush;
    if (FAILED(g_rt->CreateBitmap(
            D2D1::SizeU(48, 48), pixels->data(), 48 * 4,
            D2D1::BitmapProperties(D2D1::PixelFormat(
                DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED)),
            bitmap.put())) ||
        FAILED(g_rt->CreateBitmapBrush(bitmap.get(), brush.put())))
        return false;
    brush->SetTransform(D2D1::Matrix3x2F::Scale(side / 48, side / 48) *
                        D2D1::Matrix3x2F::Translation(x, y));
    g_rt->FillEllipse(
        D2D1::Ellipse({x + side / 2, y + side / 2}, side / 2, side / 2),
        brush.get());
    if (banner) {
        float s = side / 48;
        if (auto icon = IconFor(PlayerApp(row.key), int(20 * s))) {
            FillRounded({x + 30 * s, y + 30 * s, x + 54 * s, y + 54 * s}, 7 * s,
                        kCard);
            g_rt->DrawBitmap(icon,
                             {x + 32 * s, y + 32 * s, x + 52 * s, y + 52 * s});
        }
    }
    return true;
}
}  // namespace photos

// Read Windows' per-user icon cache. Never invoke the taskbar or run a command
// from this cache.
String TrayString(HKEY key, PCWSTR name) {
    WCHAR value[2048]{};
    DWORD length = sizeof(value);
    return RegGetValueW(key, nullptr, name, RRF_RT_REG_SZ, nullptr, value,
                        &length) == ERROR_SUCCESS
               ? value
               : L"";
}
String TrayPath(String path) {
    if (path.size() >= 38 && path.front() == L'{' && path[37] == L'}') {
        GUID folder{};
        PWSTR base = nullptr;
        if (SUCCEEDED(CLSIDFromString(path.substr(0, 38).c_str(), &folder))) {
            WCHAR native[MAX_PATH];
            // A 32-bit process cannot ask for the 64-bit Program Files by its
            // known folder.
            if (folder == FOLDERID_ProgramFilesX64 &&
                GetEnvironmentVariableW(L"ProgramW6432", native,
                                        ARRAYSIZE(native))) {
                path = native + path.substr(38);
            } else if (SUCCEEDED(SHGetKnownFolderPath(
                           folder, KF_FLAG_DONT_VERIFY, nullptr, &base))) {
                path = base + path.substr(38);
                CoTaskMemFree(base);
            }
        }
    }
    return Expand(path);
}
String TrayProcess(DWORD pid) {
    DWORD session = 0, ours = 0;
    if (!pid || !ProcessIdToSessionId(pid, &session) ||
        !ProcessIdToSessionId(GetCurrentProcessId(), &ours) || session != ours)
        return {};
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process)
        return {};
    WCHAR path[2048]{};
    DWORD chars = ARRAYSIZE(path);
    BOOL ok = QueryFullProcessImageNameW(process, 0, path, &chars);
    CloseHandle(process);
    return ok ? path : L"";
}
using TrayOwners = std::unordered_map<DWORD, std::vector<HWND>>;
// Resolve registered desktop apps on the existing worker. Never use a tray
// tooltip or an arbitrary registry string as a launch command.
void MatchTrayApps(Model& m) {
    if (m.rows.empty())
        return;
    winrt::com_ptr<IShellItem> folder;
    winrt::com_ptr<IEnumShellItems> apps;
    if (FAILED(SHGetKnownFolderItem(kAppsFolder, KF_FLAG_DEFAULT, nullptr,
                                    IID_PPV_ARGS(folder.put()))) ||
        FAILED(folder->BindToHandler(nullptr, BHID_EnumItems,
                                     IID_PPV_ARGS(apps.put()))))
        return;
    winrt::com_ptr<IShellItem> item;
    while (apps->Next(1, item.put(), nullptr) == S_OK) {
        auto props = item.try_as<IShellItem2>();
        if (props) {
            PWSTR target = nullptr;
            if (SUCCEEDED(props->GetString(kKeyLinkTarget, &target)) &&
                target) {
                String exe = Expand(target);
                CoTaskMemFree(target);
                for (auto& row : m.rows)
                    if (row.detail.empty() && SameText(exe, row.key)) {
                        PWSTR id = nullptr;
                        if (SUCCEEDED(props->GetString(kKeyAppId, &id)) && id) {
                            row.detail = id;
                            CoTaskMemFree(id);
                        }
                    }
            }
        }
        item = nullptr;
    }
}
void ReadTray(Model& m) {
    winrt::com_ptr<IWICImagingFactory> factory;
    CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                     __uuidof(IWICImagingFactory), factory.put_void());
    TrayOwners owners;
    EnumWindows(
        [](HWND window, LPARAM data) CALLBACK -> BOOL {
            DWORD pid = 0;
            GetWindowThreadProcessId(window, &pid);
            if (pid)
                (*reinterpret_cast<TrayOwners*>(data))[pid].push_back(window);
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&owners));
    // Tray-only apps also use message-only windows, which EnumWindows skips.
    HWND previous = nullptr;
    for (int i = 0; i < 4096; ++i) {
        HWND child = FindWindowExW(HWND_MESSAGE, previous, nullptr, nullptr);
        if (!child || child == previous)
            break;
        DWORD pid = 0;
        GetWindowThreadProcessId(child, &pid);
        if (pid)
            owners[pid].push_back(child);
        previous = child;
    }
    std::unordered_map<String, std::vector<DWORD>> running;
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot != INVALID_HANDLE_VALUE) {
        PROCESSENTRY32W p{};
        p.dwSize = sizeof(p);
        if (Process32FirstW(snapshot, &p))
            do {
                running[Upper(p.szExeFile)].push_back(p.th32ProcessID);
            } while (Process32NextW(snapshot, &p));
        CloseHandle(snapshot);
    }
    HKEY root = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Control Panel\\NotifyIconSettings",
                      0, KEY_READ, &root) != ERROR_SUCCESS) {
        m.info = Tr(L"Icon list unavailable", L"Lista de ícones indisponível");
        return;
    }
    std::unique_ptr<std::remove_pointer_t<HKEY>, decltype(&RegCloseKey)>
        closeRoot(root, RegCloseKey);
    std::unordered_map<DWORD, String> paths;
    WCHAR name[256];
    for (DWORD i = 0;
         RegEnumKeyW(root, i, name, ARRAYSIZE(name)) == ERROR_SUCCESS; ++i) {
        HKEY key = nullptr;
        if (RegOpenKeyExW(root, name, 0, KEY_READ, &key) != ERROR_SUCCESS)
            continue;
        std::unique_ptr<std::remove_pointer_t<HKEY>, decltype(&RegCloseKey)>
            closeKey(key, RegCloseKey);
        DWORD promoted = 0, bytes = sizeof(promoted);
        RegGetValueW(key, nullptr, L"IsPromoted", RRF_RT_REG_DWORD, nullptr,
                     &promoted, &bytes);
        if (promoted)
            continue;
        String path = TrayPath(TrayString(key, L"ExecutablePath"));
        String exe = Upper(path.substr(path.find_last_of(L"\\/") + 1));
        if (exe.empty() || !running.count(exe))
            continue;
        GUID guid{};
        bool byGuid = SUCCEEDED(CLSIDFromString(
                          TrayString(key, L"IconGuid").c_str(), &guid)) &&
                      guid != GUID_NULL;
        DWORD uid = 0;
        bytes = sizeof(uid);
        bool hasId = RegGetValueW(key, nullptr, L"UID", RRF_RT_REG_DWORD,
                                  nullptr, &uid, &bytes) == ERROR_SUCCESS;
        DWORD pid = 0;
        RECT rect{};
        NOTIFYICONIDENTIFIER icon{};
        icon.cbSize = sizeof(icon);
        icon.guidItem = guid;
        bool verified = byGuid && Shell_NotifyIconGetRect(&icon, &rect) == S_OK;
        for (auto id : running[exe]) {
            if (!paths.count(id))
                paths[id] = TrayProcess(id);
            if (!SameText(paths[id], path))
                continue;
            if (!pid)
                pid = id;
            if (!byGuid && hasId) {
                for (auto window : owners[id]) {
                    icon.hWnd = window;
                    icon.uID = uid;
                    if (Shell_NotifyIconGetRect(&icon, &rect) == S_OK) {
                        verified = true;
                        pid = id;
                        break;
                    }
                }
            }
            if (verified)
                break;
        }
        // A running app alone is not proof: cached IDs survive a restart and an
        // update.
        if (!pid || !verified)
            continue;
        Entry row;
        row.key = paths[pid];
        row.id = pid;
        row.active = false;
        if (byGuid)
            row.icon = guid;
        else {
            row.owner = icon.hWnd;
            row.uid = uid;
        }
        row.name = TrayString(key, L"InitialTooltip");
        if (row.name.empty())
            row.name = FileStem(path);
        auto newline = row.name.find_first_of(L"\r\n");
        if (newline != String::npos)
            row.name.resize(newline);
        row.pixels = TrayPixels(key, factory.get());
        m.rows.push_back(std::move(row));
    }
    MatchTrayApps(m);
}

void FocusWindow(HWND);
void ShowAppMenu(const DockApp&, POINT, DWORD trayPid = 0);
// Asks the explorer part to replay a right click on the real icon: the app
// opens its own menu (with Exit and the rest), exactly as from the Windows
// tray.
bool OpenOwnTrayMenu(const Entry& row, POINT at) {
    if (row.icon == GUID_NULL && !row.owner)
        return false;
    HWND part = FindTopLevel(kExplorerPartClass);
    if (!part)
        return false;
    TrayMenuRequest req{reinterpret_cast<uint64_t>(row.owner), row.uid,
                        row.icon, at};
    COPYDATASTRUCT cds{kCopyTrayMenu, sizeof(req), &req};
    AllowSetForegroundWindow(
        row.id);  // the app's menu has to come to the front
    DWORD_PTR done = 0;
    if (!SendMessageTimeoutW(
            part, WM_COPYDATA, reinterpret_cast<WPARAM>(g_panelWnd),
            reinterpret_cast<LPARAM>(&cds), SMTO_ABORTIFHUNG, 1000, &done)) {
        Wh_Log(L"Tray: the explorer part did not answer (%lu)", GetLastError());
        return false;
    }
    return done != 0;
}
void TrayClick(Entry row, bool context, POINT at = {}) {
    // Recheck identity on click. Only focus a live window or use an app known
    // to the shell.
    String live = TrayProcess(row.id);
    if (!SameText(live, row.key)) {
        g_model.info = Tr(L"App closed. Refresh the list.",
                          L"Aplicação fechada. Atualiza a lista.");
        RedrawPanel();
        return;
    }
    if (context && OpenOwnTrayMenu(row, at)) {
        ClosePanel();
        return;
    }
    DockApp app;
    for (auto& candidate : g_apps) {
        if (SameText(live, candidate.exe)) {
            app = candidate;
            break;
        }
    }
    app.exe = live;
    if (app.name.empty())
        app.name = FileStem(live);
    if (app.launch.empty()) {
        for (auto& pin : g_pins)
            if (SameText(pin.exe, live)) {
                app.launch = pin.launch;
                break;
            }
    }
    if (app.windows.empty()) {
        EnumWindows(
            [](HWND window, LPARAM data) CALLBACK -> BOOL {
                auto& target = *reinterpret_cast<DockApp*>(data);
                DWORD pid = 0;
                if (ShowsOnTaskbar(window, &pid) &&
                    SameText(TrayProcess(pid), target.exe)) {
                    target.windows.push_back(window);
                    return FALSE;
                }
                return TRUE;
            },
            reinterpret_cast<LPARAM>(&app));
    }
    if (app.launch.empty()) {
        HANDLE process =
            OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, row.id);
        if (process) {
            auto id = PackagedAppId(process);
            CloseHandle(process);
            if (!id.empty())
                app.launch = L"shell:AppsFolder\\" + id;
        }
    }
    if (app.launch.empty() && !row.detail.empty()) {
        auto link = ResolvePin(row.detail);
        if (SameText(link.exe, live))
            app.launch = link.launch;
    }
    if (!context && !app.windows.empty()) {
        ClosePanel();
        FocusWindow(app.windows.front());
        return;
    }
    if (context || app.launch.empty()) {
        // A background app can have a tray icon but no launch target or window.
        // Leave the grid in place until the user actually chooses an action.
        if (!context)
            GetCursorPos(&at);
        ShowAppMenu(app, at, row.id);
        return;
    }
    ClosePanel();
    LaunchApp(app);
}

bool g_banner = false;
constexpr UINT_PTR kExpandTimer = 72;
struct BannerMotion {
    float phase = 0;
    bool opening = false;
    ULONGLONG last = 0;
    float progress() const { return phase * phase * (3 - 2 * phase); }
    float extra(float scale) const {
        return std::round(34 * scale * progress());
    }
    float padding(float scale) const {
        return std::round(34 * scale) - extra(scale);
    }
} g_expansion;
int g_control = CenterButton;
bool g_dragLevel = false;
bool g_keepAwake = false;
D2D1_RECT_F g_levelTrack{};
// An explicit local edit wins over Windhawk defaults until the corresponding
// settings change.
struct LayoutChoice {
    int order[kWidgets], buttons[5], count, mask;
};
struct LayoutRecord {
    LayoutChoice base, chosen;
};
// Kept in the mod's storage. Which widgets are shown, their order and the
// control buttons are chosen only in the editor (Customize).
constexpr PCWSTR kLayoutValue = L"Layout.v5";
// Older records: three widgets (Layout.v1), four (Layout.v2), five (Layout.v3)
// and seven, with the notes that are gone (Layout.v4). Read once into v5: new
// widgets last, shown or hidden as the settings say; widgets that are gone left
// out.
template <int N>
struct OldLayout {
    struct {
        int order[N], buttons[5], count, mask;
    } base, chosen;
};
template <int N>
bool ReadOldLayout(PCWSTR key, LayoutRecord& out) {
    OldLayout<N> old{};
    if (Wh_GetBinaryValue(key, &old, sizeof(old)) != sizeof(old))
        return false;
    Wh_DeleteValue(key);
    auto grow = [](const auto& from) {
        LayoutChoice to{};
        int n = 0;
        for (int i = 0; i < N; ++i)
            if (from.order[i] >= 0 && from.order[i] < kWidgets)
                to.order[n++] = from.order[i];
        for (int i = N; i < kWidgets; ++i)
            to.order[n++] = i;
        std::copy(from.buttons, from.buttons + 5, to.buttons);
        to.count = from.count;
        to.mask = from.mask & ((1 << kWidgets) - 1);
        for (int i = N; i < kWidgets; ++i)
            if (g_settings.hidden[i])
                to.mask |= 1 << i;
        return to;
    };
    out = {grow(old.base), grow(old.chosen)};
    return true;
}
LayoutChoice g_base{}, g_edit{};
int g_dragRow = -1, g_insert = -1;
bool g_dragMoved = false;
LayoutChoice CaptureLayout() {
    LayoutChoice result{};
    for (int i = 0; i < kWidgets; ++i) {
        result.order[i] = g_settings.widgets[i];
        if (g_settings.hidden[i])
            result.mask |= 1 << i;
    }
    for (int id : g_settings.controls)
        result.buttons[result.count++] = id;
    for (int id = 0, n = result.count; id < 5; ++id)
        if (std::find(g_settings.controls.begin(), g_settings.controls.end(),
                      id) == g_settings.controls.end())
            result.buttons[n++] = id;
    return result;
}
bool LayoutValid(LayoutChoice choice) {
    std::sort(choice.order, choice.order + kWidgets);
    std::sort(choice.buttons, choice.buttons + 5);
    for (int i = 0; i < kWidgets; ++i)
        if (choice.order[i] != i)
            return false;
    for (int i = 0; i < 5; ++i)
        if (choice.buttons[i] != i)
            return false;
    return choice.count > 0 && choice.count <= 5 && choice.mask >= 0 &&
           choice.mask < (1 << kWidgets);
}
// The Command Center's round buttons (shown ones in this order) and where its
// power button goes. Chosen in the editor and kept in the mod's storage.
enum CenterItem {
    CenterWifi,
    CenterBluetooth,
    CenterQuiet,
    CenterScreen,
    CenterSnip,
    CenterSettings,
    CenterTasks,
    CenterFiles,
    CenterCable,
    kCenterItems
};
enum CenterPower { PowerSmall, PowerLarge, PowerHidden };
struct CenterChoice {
    int mask = 0b1111, power = PowerSmall;
};
constexpr PCWSTR kCenterValue = L"Center.v1";
CenterChoice g_center;
// The battery button's look (BatteryLook), chosen in the editor.
constexpr PCWSTR kBatteryValue = L"Battery.v1";
void LoadCenter() {
    CenterChoice c;
    if (Wh_GetBinaryValue(kCenterValue, &c, sizeof(c)) == sizeof(c) &&
        c.mask >= 0 && c.mask < (1 << kCenterItems) && c.power >= PowerSmall &&
        c.power <= PowerHidden)
        g_center = c;
    else
        g_center = {};
    int look = BatteryIcon;
    if (Wh_GetBinaryValue(kBatteryValue, &look, sizeof(look)) != sizeof(look) ||
        look < BatteryIcon || look > BatteryNumber)
        look = BatteryIcon;
    g_batteryLook = look;
}
void RestoreLayout() {
    g_base = CaptureLayout();
    LoadCenter();
    LayoutRecord record{};
    if (Wh_GetBinaryValue(kLayoutValue, &record, sizeof(record)) !=
        sizeof(record)) {
        // First run of this version: an older record, else the defaults. The
        // quick note of the notes widget (gone) goes too.
        Wh_DeleteValue(L"Notes.text");
        if (!ReadOldLayout<7>(L"Layout.v4", record) &&
            !ReadOldLayout<5>(L"Layout.v3", record) &&
            !ReadOldLayout<4>(L"Layout.v2", record) &&
            !ReadOldLayout<3>(L"Layout.v1", record))
            record = {g_base, g_base};
        if (!LayoutValid(record.chosen) ||
            !Wh_SetBinaryValue(kLayoutValue, &record, sizeof(record))) {
            Wh_Log(L"Dock: could not keep the widgets' layout");
            return;
        }
    }
    if (!LayoutValid(record.chosen)) {
        Wh_DeleteValue(kLayoutValue);
        return;
    }
    // What is shown is chosen only in the editor: the record's choice stands
    // as it is.
    auto& c = record.chosen;
    g_settings.widgets.assign(c.order, c.order + kWidgets);
    g_settings.controls.assign(c.buttons, c.buttons + c.count);
    for (int i = 0; i < kWidgets; ++i)
        g_settings.hidden[i] = (c.mask & (1 << i)) != 0;
}
void MoveEntry(int* items, int from, int to) {
    if (from < to)
        std::rotate(items + from, items + from + 1, items + to + 1);
    else if (from > to)
        std::rotate(items + to, items + from, items + from + 1);
}
enum ControlAction {
    LevelHit = 30,
    MuteHit,
    SoundHit,
    PowerHit,
    WifiHit,
    BluetoothHit,
    AwakeHit,
    BrightHit,
    QuietHit,
    WifiToggle,
    BtToggle,
    BackHit,
    ReloadHit,
    ConsentHit,
    ClearHit,
    PreviousHit,
    MoreHit,
    ResetHit,
    EditHit,
    NativeNoticesHit,
    SessionHit,
    SnipHit,
    SettingsHit,
    TasksHit,
    FilesHit,
    CableHit,
    WindhawkHit,
    RowBase = 200,
    RemoveBase = 300,
    GroupBase = 400,
    ToggleBase = 500,
    DragBase = 600,
    CenterBase = 700,
    PowerModeBase = 720,
    BatteryLookBase = 730
};
// The Command Center's shortcuts, in CenterItem order from CenterSnip: what
// each opens.
struct CenterShortcut {
    int hit;
    PCWSTR en, pt, launch;
    WCHAR glyph;
};
constexpr CenterShortcut kCenterShortcuts[] = {
    {SnipHit, L"Screenshot", L"Captura", L"ms-screenclip:", 0xE8C6},
    {SettingsHit, L"Settings", L"Definições", L"ms-settings:", 0xE713},
    {TasksHit, L"Tasks", L"Tarefas", L"taskmgr.exe", 0xE9D9},
    {FilesHit, L"Files", L"Ficheiros", L"explorer.exe", 0xE8B7},
    {CableHit, L"Ethernet", L"Cabo", L"ms-settings:network-ethernet", 0xE839}};
static_assert(std::size(kCenterShortcuts) == kCenterItems - CenterSnip);
void PressKeys(std::initializer_list<WORD> keys);
constexpr UINT_PTR kRefreshDevices = 19;
bool g_alertBusy = false, g_alertAgain = false;

constexpr UINT_PTR kAlertDebounce = 20, kAlertPoll = 21;
bool g_polling = false, g_firstRead = true;
int64_t g_watchStart = 0;
std::deque<Entry> g_waiting;
void SetAlertPolling(bool enable) {
    HWND wnd = g_wnd.load();
    if (enable && !g_polling && wnd) {
        g_watchStart = FileTimeNow();
        g_polling = SetTimer(wnd, kAlertPoll, 1500, nullptr) != 0;
    } else if (!enable) {
        if (wnd) {
            KillTimer(wnd, kAlertPoll);
            KillTimer(wnd, kAlertDebounce);
        }
        g_polling = false;
        photos::Clear();
        g_firstRead = true;
        g_notices.clear();
        g_waiting.clear();
        g_hasNotices = false;
    }
}
bool NoticesEnabled() {
    auto& buttons = g_settings.controls;
    return !g_settings.hidden[kTileControls] &&
           std::find(buttons.begin(), buttons.end(), NoticesButton) !=
               buttons.end();
}
// Optional (setting moveWindowsBanners, off by default): while Lumen shows its
// own banner, Windows' banner is moved off the screen from here. It is a
// CoreWindow of ShellExperienceHost that Windows uncloaks for each banner; only
// one uncloaked within a few seconds of a Lumen banner is touched, never one as
// tall as the screen (the notification center). Nothing is saved: Windows puts
// the window back in its place for its next banner, also if the dock dies.
namespace winbanner {
constexpr DWORD kPairMs = 4000;
HWINEVENTHOOK g_cloakHook = nullptr, g_moveHook = nullptr;
DWORD g_hostPid = 0,
      g_otherPid = 0;  // last ShellExperienceHost seen, last other process
HWND g_following =
    nullptr;  // the banner moved off now: kept off while Windows animates it
HWND g_candidate = nullptr;
DWORD g_candidateAt = 0, g_shownAt = 0;
bool g_shown = false, g_logged = false;

bool IsHost(DWORD pid) {
    if (!pid || pid == g_otherPid)
        return false;
    if (pid == g_hostPid)
        return true;
    WCHAR path[MAX_PATH];
    DWORD size = ARRAYSIZE(path);
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    bool host = false;
    if (process) {
        if (QueryFullProcessImageNameW(process, 0, path, &size)) {
            PCWSTR name = wcsrchr(path, L'\\');
            host =
                !_wcsicmp(name ? name + 1 : path, L"ShellExperienceHost.exe");
        }
        CloseHandle(process);
    }
    (host ? g_hostPid : g_otherPid) = pid;
    return host;
}
bool Tall(HWND hwnd, const RECT& r) {
    MONITORINFO info{sizeof(info)};
    if (!GetMonitorInfoW(MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST),
                         &info))
        return true;
    return (r.bottom - r.top) * 5 > (info.rcWork.bottom - info.rcWork.top) *
                                        3;  // over 60% of the screen
}
bool IsBanner(HWND hwnd) {
    WCHAR cls[32];
    DWORD pid = 0;
    RECT r;
    if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) <= 0 ||
        wcscmp(cls, L"Windows.UI.Core.CoreWindow"))
        return false;
    GetWindowThreadProcessId(hwnd, &pid);
    return IsHost(pid) && GetWindowRect(hwnd, &r) && !Tall(hwnd, r);
}
bool Uncloaked(HWND hwnd) {
    DWORD cloaked = 1;
    return IsWindow(hwnd) && IsWindowVisible(hwnd) &&
           SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked,
                                           sizeof(cloaked))) &&
           !cloaked;
}
void MoveOff(HWND hwnd) {
    SetWindowPos(
        hwnd, nullptr, -32000, -32000, 0, 0,
        SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
}
void StopFollowing() {
    g_following = nullptr;
    if (g_moveHook) {
        UnhookWinEvent(g_moveHook);
        g_moveHook = nullptr;
    }
}
void CALLBACK OnEvent(HWINEVENTHOOK,
                      DWORD event,
                      HWND hwnd,
                      LONG idObject,
                      LONG idChild,
                      DWORD,
                      DWORD);
// Windows animates the banner in after uncloaking it: every move it makes is
// undone at once.
void Follow(HWND hwnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    StopFollowing();
    g_moveHook = SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE,
                                 EVENT_OBJECT_LOCATIONCHANGE, nullptr, OnEvent,
                                 pid, 0, WINEVENT_OUTOFCONTEXT);
    if (!g_moveHook) {
        Wh_Log(
            L"Notifications: cannot follow Windows' banner (%lu); it stays on "
            L"the screen",
            GetLastError());
        return;
    }
    g_following = hwnd;
    MoveOff(hwnd);
    if (!g_logged) {
        Wh_Log(
            L"Notifications: Windows' banner moved off the screen while Lumen "
            L"shows its own");
        g_logged = true;
    }
}
void CALLBACK OnEvent(HWINEVENTHOOK,
                      DWORD event,
                      HWND hwnd,
                      LONG idObject,
                      LONG idChild,
                      DWORD,
                      DWORD) {
    if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF || !hwnd)
        return;
    if (event == kEventCloaked) {
        if (hwnd == g_following)
            StopFollowing();  // Windows hid it: its next banner starts in place
        if (hwnd == g_candidate)
            g_candidate = nullptr;
        return;
    }
    if (event == EVENT_OBJECT_LOCATIONCHANGE) {
        RECT r;
        if (hwnd != g_following || !GetWindowRect(hwnd, &r) || r.left <= -30000)
            return;
        if (Tall(hwnd, r))
            StopFollowing();  // not a banner after all: left where Windows puts
                              // it
        else
            MoveOff(hwnd);
        return;
    }
    if (event != kEventUncloaked || !IsBanner(hwnd))
        return;
    if (g_shown && GetTickCount() - g_shownAt < kPairMs)
        Follow(hwnd);
    else {
        g_candidate = hwnd;
        g_candidateAt = GetTickCount();
    }
}
// Lumen just showed a banner: Windows' one for the same notification comes
// close to it in time.
void LumenShown() {
    if (!g_cloakHook)
        return;
    g_shown = true;
    g_shownAt = GetTickCount();
    HWND candidate = std::exchange(g_candidate, nullptr);
    if (candidate && GetTickCount() - g_candidateAt < kPairMs &&
        Uncloaked(candidate) && IsBanner(candidate))
        Follow(candidate);
}
void Enable(bool on) {
    if (on == (g_cloakHook != nullptr))
        return;
    if (on) {
        g_cloakHook =
            SetWinEventHook(kEventCloaked, kEventUncloaked, nullptr, OnEvent, 0,
                            0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
        if (!g_cloakHook)
            Wh_Log(
                L"Notifications: SetWinEventHook failed (%lu); Windows' "
                L"banners stay",
                GetLastError());
        return;
    }
    StopFollowing();
    UnhookWinEvent(g_cloakHook);
    g_cloakHook = nullptr;
    g_candidate = nullptr;
    g_shown = false;
}
}  // namespace winbanner

void SyncBanners(bool ready) {
    // While Lumen shows its own banner, Windows' banner for the same
    // notification moves off the screen (moveWindowsBanners, on by default).
    bool active = ready && g_settings.showBanners && NoticesEnabled() &&
                  g_settings.moveWindowsBanners &&
                  (g_polling || g_alertToken.value || g_alertSignal) &&
                  !g_exitWorker;
    if (active) {
        try {
            active =
                g_listener && g_listener.GetAccessStatus() == Access::Allowed;
        } catch (...) {
            active = false;
        }
    }
    winbanner::Enable(active);
}

bool CanShowBanner() {
    if (!g_settings.showBanners || !NoticesEnabled() || g_fullscreen ||
        (g_panel != PanelKind::None && !g_banner) || QuietHours(false) > 0)
        return false;
    QUERY_USER_NOTIFICATION_STATE state{};
    if (FAILED(SHQueryUserNotificationState(&state)))
        return false;
    if (state == QUNS_ACCEPTS_NOTIFICATIONS)
        return true;
    // Some desktop sessions return S_OK with an unset state. Never override
    // an explicit busy, presentation, away or quiet state, or a locked desktop.
    if (state != 0 || !GetForegroundWindow() || QuietHours(false) != 0)
        return false;
    HDESK desktop = OpenInputDesktop(0, FALSE, DESKTOP_READOBJECTS);
    if (!desktop)
        return false;
    WCHAR name[64]{};
    DWORD size = 0;
    bool interactive = GetUserObjectInformationW(desktop, UOI_NAME, name,
                                                 sizeof(name), &size) &&
                       !_wcsicmp(name, L"Default");
    CloseDesktop(desktop);
    return interactive;
}
bool KnownNotice(const std::vector<NoticeId>& items, const Entry& row) {
    return std::any_of(items.begin(), items.end(), [&](auto& n) {
        return n.id == row.id && n.created == row.created && n.key == row.key;
    });
}
bool HistoryOpen() {
    return g_page == Page::Notices && !g_banner &&
           g_panel == PanelKind::Controls;
}
void ShowNextNotice() {
    if (g_waiting.empty() || g_panel != PanelKind::None || !CanShowBanner())
        return;
    g_banner = true;
    g_panelTracking = false;
    g_control = NoticesButton;
    g_page = Page::Notices;
    g_model = {};
    g_offset = 0;
    g_model.rows.push_back(std::move(g_waiting.front()));
    g_waiting.pop_front();
    OpenPanel(PanelKind::Controls);
    if (g_panel != PanelKind::Controls) {
        g_banner = false;
        g_model = {};
        g_page = Page::Home;
    } else
        winbanner::LumenShown();
}
bool UpdateNotices(const Model& data, bool history) {
    if (!NoticesEnabled())
        return false;
    if (!data.noticesReady) {
        photos::Clear();
        SyncBanners(false);
        g_waiting.clear();
        if (g_banner)
            ClosePanel();
        if (!g_notices.empty()) {
            g_notices.clear();
            g_hasNotices = false;
            Redraw();
        }
        g_firstRead = true;
        g_watchStart = FileTimeNow();
        return false;
    }
    std::vector<NoticeId> current;
    int64_t now = FileTimeNow();
    int added = 0;
    for (auto& row : data.rows) {
        current.push_back({row.id, row.created, row.key, row.name});
        if (!history && g_settings.showBanners && !g_fullscreen && added < 2 &&
            (!g_firstRead || row.created >= g_watchStart) &&
            row.created >= now - 1200000000LL && !KnownNotice(g_notices, row)) {
            if (g_waiting.size() >= 4)
                g_waiting.pop_front();
            g_waiting.push_back(row);
            ++added;
        }
    }
    g_firstRead = false;
    bool changed = current != g_notices;
    if (changed) {
        g_notices = std::move(current);
        std::erase_if(photos::cache, [](const auto& p) {
            return std::find(g_notices.begin(), g_notices.end(), p.key) ==
                   g_notices.end();
        });
        g_hasNotices = !g_notices.empty();
        Redraw();
    }
    SyncBanners(true);
    if (history || !g_settings.showBanners || g_fullscreen)
        g_waiting.clear();
    std::erase_if(g_waiting, [&](auto& r) {
        return !KnownNotice(g_notices, r) || now - r.created > 1200000000LL;
    });
    if (g_banner && !g_model.rows.empty() &&
        !KnownNotice(g_notices, g_model.rows.front()))
        ClosePanel();
    if (!history)
        ShowNextNotice();
    return changed;
}
void RefreshBadge() {
    if (!NoticesEnabled())
        return;
    if (g_alertBusy) {
        g_alertAgain = true;
        return;
    }
    g_alertBusy = Enqueue([] {
        Model data;
        try {
            ReadNotices(data, {});
        } catch (...) {
            data.noticesReady = false;
        }
        ReturnResult([data = std::move(data)]() mutable {
            g_alertBusy = false;
            bool history = HistoryOpen();
            if (data.noticesReady && !g_listener)
                WatchAlerts();
            if (UpdateNotices(data, history) && history && !g_pending) {
                g_model = std::move(data);
                if (g_offset >= int(g_model.rows.size()))
                    g_offset = 0;
                RedrawPanel();
            }
            if (g_alertAgain) {
                g_alertAgain = false;
                RefreshBadge();
            }
        });
    });
}

void Plans(Model& m, const Entry& action) {
    if (action.id &&
        PowerSetActiveScheme(nullptr, &action.adapter) != ERROR_SUCCESS)
        m.info = Tr(L"Plan unavailable", L"Plano indisponível");
    GUID* active = nullptr;
    if (PowerGetActiveScheme(nullptr, &active) != ERROR_SUCCESS)
        return;
    GUID selected = *active;
    LocalFree(active);
    for (ULONG i = 0; i < 32; ++i) {
        GUID plan{};
        DWORD bytes = sizeof(plan);
        if (PowerEnumerate(nullptr, nullptr, nullptr, ACCESS_SCHEME, i,
                           reinterpret_cast<BYTE*>(&plan),
                           &bytes) != ERROR_SUCCESS)
            break;
        WCHAR name[256]{};
        bytes = sizeof(name);
        if (PowerReadFriendlyName(nullptr, &plan, nullptr, nullptr,
                                  reinterpret_cast<BYTE*>(name),
                                  &bytes) == ERROR_SUCCESS)
            m.rows.push_back(
                {name, L"", L"", IsEqualGUID(selected, plan) != 0, 1, plan});
    }
}
// The power button's list: what the Start menu's power button offers, plus lock
// and sign out.
enum SessionKind : UINT {
    SessionLock = 1,
    SessionSleep,
    SessionSignOut,
    SessionRestart,
    SessionShutDown
};
void SessionRows(Model& m) {
    const std::pair<SessionKind, PCWSTR> items[] = {
        {SessionLock, Tr(L"Lock", L"Bloquear")},
        {SessionSleep, Tr(L"Sleep", L"Suspender")},
        {SessionSignOut, Tr(L"Sign out", L"Terminar sessão")},
        {SessionRestart, Tr(L"Restart", L"Reiniciar")},
        {SessionShutDown, Tr(L"Shut down", L"Encerrar")}};
    for (auto& [kind, name] : items) {
        Entry e;
        e.name = name;
        e.id = kind;
        m.rows.push_back(std::move(e));
    }
}
bool EnableShutdownPrivilege() {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(),
                          TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &token))
        return false;
    TOKEN_PRIVILEGES privileges{};
    privileges.PrivilegeCount = 1;
    privileges.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
    bool ok =
        LookupPrivilegeValueW(nullptr, SE_SHUTDOWN_NAME,
                              &privileges.Privileges[0].Luid) &&
        AdjustTokenPrivileges(token, FALSE, &privileges, 0, nullptr, nullptr) &&
        GetLastError() == ERROR_SUCCESS;  // ERROR_NOT_ALL_ASSIGNED: the account
                                          // may not shut down
    CloseHandle(token);
    return ok;
}
// On the worker thread: sleep only returns after the PC wakes up.
void RunSession(UINT kind) {
    constexpr DWORD reason = SHTDN_REASON_MAJOR_OTHER |
                             SHTDN_REASON_MINOR_OTHER |
                             SHTDN_REASON_FLAG_PLANNED;
    BOOL ok = FALSE;
    switch (kind) {
        case SessionLock:
            ok = LockWorkStation();
            break;
        case SessionSleep:
            ok = SetSuspendState(FALSE, FALSE, FALSE);
            break;
        case SessionSignOut:
            ok = ExitWindowsEx(EWX_LOGOFF, reason);
            break;
        case SessionRestart:
            ok = EnableShutdownPrivilege() && ExitWindowsEx(EWX_REBOOT, reason);
            break;
        // Hybrid: with fast startup on, like the Start menu's "Shut down".
        case SessionShutDown:
            ok = EnableShutdownPrivilege() &&
                 ExitWindowsEx(
                     EWX_SHUTDOWN | EWX_POWEROFF | EWX_HYBRID_SHUTDOWN, reason);
            break;
    }
    if (!ok)
        Wh_Log(L"Power: action %u failed (%lu)", kind, GetLastError());
}
int PageSize(Page p) {
    if (p == Page::Tray)
        return 20;
    return p == Page::Notices ? 4 : p == Page::Outputs ? 4 : 6;
}
void LoadPage(Page page,
              Entry action = {},
              int change = -1,
              int target = -1,
              std::vector<Entry> dismiss = {}) {
    if (g_page != page) {
        g_offset = 0;
        g_model = {};
    }
    g_page = page;
    unsigned epoch = ++g_epoch;
    g_pending = page != Page::Editor;
    bool external = g_model.external;
    int wifi = g_model.wifi, bluetooth = g_model.bluetooth,
        wired = g_model.wired;
    bool wiredRoute = g_model.wiredRoute;
    HMONITOR monitor = Geo().monitorHandle;
    if (!g_pending)
        return;
    g_model.info.clear();
    g_pending = Enqueue([=] {
        Model m;
        try {
            if ((page == Page::Home && change != 2) || page == Page::Wifi ||
                page == Page::Bluetooth) {
                try {
                    ReadRadios(m, change, target == 1);
                } catch (...) {
                    m.info = Tr(L"Radio access unavailable",
                                L"Sem acesso aos rádios");
                }
            }
            switch (page) {
                case Page::Home:
                    m.quiet = QuietHours(false);
                    if (change == 2) {
                        m.wifi = wifi;
                        m.bluetooth = bluetooth;
                        m.wired = wired;
                        m.wiredRoute = wiredRoute;
                        int actual = external ? ExternalLight(monitor, target)
                                              : LaptopLight(target);
                        if (actual >= 0)
                            ReturnResult([target] {
                                ShowFeedback(Feedback::Light, target);
                            });
                        if (actual < 0)
                            m.info = Tr(L"Brightness change failed",
                                        L"Não foi possível alterar o brilho");
                    }
                    m.brightness = LaptopLight(-1);
                    if (m.brightness < 0) {
                        m.external = true;
                        m.brightness = ExternalLight(monitor, -1);
                    }
                    break;
                case Page::Wifi:
                    if (m.wifi != 0)
                        Networks(m, action);
                    break;
                case Page::Bluetooth:
                    if (m.bluetooth != 0)
                        BluetoothList(m);
                    break;
                case Page::Outputs:
                    Outputs(m, action.key);
                    break;
                case Page::Notices:
                    ReadNotices(m, dismiss);
                    break;
                case Page::Tray:
                    ReadTray(m);
                    break;
                case Page::Power:
                    Plans(m, action);
                    break;
                case Page::Session:
                    SessionRows(m);
                    break;
                default:
                    break;
            }
        } catch (const winrt::hresult_error& e) {
            Wh_Log(L"Panel %d: 0x%08lX", int(page), long(e.code()));
            m.info = page == Page::Notices
                         ? Tr(L"Windows did not grant notification access",
                              L"Windows não disponibilizou as notificações")
                         : Tr(L"Unavailable on this device",
                              L"Indisponível neste dispositivo");
        } catch (...) {
            m.info = Tr(L"Could not load data",
                        L"Não foi possível carregar os dados");
        }
        ReturnResult([epoch, page,
                      again = page == Page::Wifi &&
                              (action.id != 0 || (change == 0 && target == 1)),
                      m = std::move(m)]() mutable {
            if (epoch != g_epoch || g_panel != PanelKind::Controls)
                return;
            g_pending = false;
            g_model = std::move(m);
            if (page == Page::Notices) {
                if (g_alertAgain) {
                    g_alertAgain = false;
                    SetTimer(g_wnd.load(), kAlertDebounce, 350, nullptr);
                }
                WatchAlerts();
                UpdateNotices(g_model, true);
            }
            if (page == Page::Outputs) {
                BindOutput();
                RedrawTiles(false, false, true);
            }
            if (again)
                SetTimer(g_wnd.load(), kRefreshDevices, 1800, nullptr);
            if (g_offset >= int(g_model.rows.size()))
                g_offset = 0;
            g_panelPress = kHitNone;
            RedrawPanel();
        });
    });
    if (!g_pending)
        g_model.info = Tr(L"Worker unavailable", L"Serviço indisponível");
}
void Go(Page page) {
    g_offset = 0;
    LoadPage(page);
    RedrawPanel();
}
// Applies and saves the order and what is shown, with the editor still open.
void SaveLayout(const LayoutChoice& choice) {
    LayoutRecord record{g_base, choice};
    if (LayoutValid(choice) &&
        Wh_SetBinaryValue(kLayoutValue, &record, sizeof(record)))
        ApplySettings(true);
    else
        g_model.info =
            Tr(L"Could not save layout", L"Não foi possível guardar a ordem");
    g_edit = CaptureLayout();
    RedrawPanel();
}
void ToggleEntry(int row) {
    if (row < kWidgets)
        g_edit.mask ^= 1 << g_edit.order[row];
    else if (row - kWidgets >= g_edit.count)
        MoveEntry(g_edit.buttons, row - kWidgets, g_edit.count++);
    else if (g_edit.count > 1)
        MoveEntry(g_edit.buttons, row - kWidgets, --g_edit.count);
    else {
        g_model.info = Tr(L"Keep one button or hide Controls",
                          L"Mantém um botão ou esconde os controlos");
        RedrawPanel();
        return;
    }
    SaveLayout(g_edit);
}
// Customize is open: the widgets on the dock jiggle and can be dragged.
bool Editing() {
    return g_panel == PanelKind::Controls && g_page == Page::Editor;
}
// The jiggle's frames: only while Customize is open (25 a second), then one
// last drawing at rest.
constexpr UINT_PTR kTimerJiggle = 33;
void OnJiggle() {
    if (!Editing()) {
        KillTimer(g_wnd.load(), kTimerJiggle);
        if (g_dockDrag >= 0) {
            g_dockDrag = -1;
            if (GetCapture() == g_view->wnd)
                ReleaseCapture();
        }
    }
    Redraw();
}
void ShowEditor() {
    ClosePanel();
    g_edit = CaptureLayout();
    g_control = EditorButton;
    LoadPage(Page::Editor);
    OpenPanel(PanelKind::Controls);
    if (Editing() && !SetTimer(g_wnd.load(), kTimerJiggle, 40, nullptr))
        Wh_Log(L"Dock: no jiggle timer (%lu)", GetLastError());
}

// A widget dragged on the dock: when its middle passes a neighbour's, the two
// change places (in memory and on screen; kept when it is let go).
void DragDockTile(int x) {
    g_dragX = float(x);
    const int id = g_dockDrag;
    if (id < 0 || id >= int(Geo().tiles.size())) {
        Redraw();
        return;
    }
    std::vector<int> shown;
    for (int w : g_settings.widgets)
        if (!g_settings.hidden[w])
            shown.push_back(w);
    const auto at = std::find(shown.begin(), shown.end(), id);
    if (at == shown.end()) {
        Redraw();
        return;
    }
    const D2D1_RECT_F& r = Geo().tiles[id];
    const float mid = g_dragX - g_dragGrab + (r.right - r.left) / 2;
    auto middle = [](int w) {
        return (Geo().tiles[w].left + Geo().tiles[w].right) / 2;
    };
    int other = -1;
    if (at != shown.begin() && mid < middle(*(at - 1)))
        other = *(at - 1);
    else if (at + 1 != shown.end() && mid > middle(*(at + 1)))
        other = *(at + 1);
    if (other < 0) {
        Redraw();
        return;
    }
    int* a = std::find(g_edit.order, g_edit.order + kWidgets, id);
    int* b = std::find(g_edit.order, g_edit.order + kWidgets, other);
    if (a == g_edit.order + kWidgets || b == g_edit.order + kWidgets)
        return;
    std::iter_swap(a, b);
    g_settings.widgets.assign(g_edit.order, g_edit.order + kWidgets);
    g_haveGeo = false;
    Relayout(L"widget dragged");
    RedrawPanel();
}
void DropDockTile() {
    if (g_dockDrag < 0)
        return;
    g_dockDrag = -1;
    SaveLayout(g_edit);
    Redraw();
}
void RadioChange(int radio) {
    int current = radio ? g_model.bluetooth : g_model.wifi;
    if (current < 0 || g_pending)
        return;
    if (!radio) {
        LoadPage(g_page, {}, 0, !current);
        RedrawPanel();
        return;
    }  // needs no radio access
    auto epoch = g_epoch;
    try {
        auto operation = radios::Radio::RequestAccessAsync();
        g_pending = true;
        operation.Completed([epoch, radio, current](auto const& op, auto) {
            bool allowed = false;
            try {
                allowed = op.GetResults() == radios::RadioAccessStatus::Allowed;
            } catch (...) {
            }
            ReturnResult([=] {
                if (epoch != g_epoch)
                    return;
                g_pending = false;
                if (allowed)
                    LoadPage(g_page, {}, radio, !current);
                else
                    g_model.info = Tr(L"Radio access denied",
                                      L"Sem autorização para alterar o rádio");
                RedrawPanel();
            });
        });
    } catch (...) {
        g_pending = false;
        g_model.info = Tr(L"Radio unavailable", L"Rádio indisponível");
    }
    RedrawPanel();
}

std::wstring BatteryText() {
    if (!g_powerValid)
        return Tr(L"Power status unavailable",
                  L"Estado da energia indisponível");
    if (!HasBattery())
        return Tr(L"Plugged in", L"Ligado à corrente");
    std::wstring text =
        ChargeKnown() ? std::to_wstring(g_power.BatteryLifePercent) + L"%  ·  "
                      : L"";
    if (g_power.BatteryFlag & 8)
        return text + Tr(L"Charging", L"A carregar");
    if (g_power.ACLineStatus == 1)
        return text + Tr(L"Plugged in", L"Ligado à corrente");
    if (g_power.BatteryLifeTime != DWORD(-1)) {
        auto minutes = g_power.BatteryLifeTime / 60;
        return text + std::to_wstring(minutes / 60) + L"h " +
               TwoDigits(minutes % 60) + L" min";
    }
    return text + Tr(L"On battery", L"Em bateria");
}

// ---- Reading a small file from the internet (calendar, weather) ----
namespace net {

// One GET of a whole small file over HTTPS or HTTP, through the system proxy,
// redirects followed. The open request sits in slot so whoever stops the dock
// can cut a slow read short; error gets a short reason for a panel. what names
// the feature in the log; the address itself is never logged.
bool Get(const String& url,
         PCWSTR headers,
         std::string& body,
         String& error,
         std::atomic<HINTERNET>& slot,
         const std::atomic<bool>& stop,
         size_t limit,
         PCWSTR what) {
    std::vector<wchar_t> host(256), path(4096), extra(4096);
    URL_COMPONENTS parts{};
    parts.dwStructSize = sizeof(parts);
    parts.lpszHostName = host.data();
    parts.dwHostNameLength = DWORD(host.size());
    parts.lpszUrlPath = path.data();
    parts.dwUrlPathLength = DWORD(path.size());
    parts.lpszExtraInfo = extra.data();
    parts.dwExtraInfoLength = DWORD(extra.size());
    if (!WinHttpCrackUrl(url.c_str(), 0, 0, &parts) ||
        (parts.nScheme != INTERNET_SCHEME_HTTPS &&
         parts.nScheme != INTERNET_SCHEME_HTTP)) {
        error = Tr(L"The link is not valid", L"O link não é válido");
        return false;
    }
    const String resource =
        String(parts.lpszUrlPath, parts.dwUrlPathLength) +
        String(parts.lpszExtraInfo, parts.dwExtraInfoLength);
    using Http = std::unique_ptr<void, decltype(&WinHttpCloseHandle)>;
    Http session(WinHttpOpen(L"Lumen", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                             nullptr, nullptr, 0),
                 WinHttpCloseHandle);
    if (!session ||
        !WinHttpSetTimeouts(session.get(), 5000, 8000, 10000, 20000)) {
        Wh_Log(L"%s: WinHttpOpen failed (%lu)", what, GetLastError());
        error = Tr(L"No connection", L"Sem ligação");
        return false;
    }
    Http connection(
        WinHttpConnect(
            session.get(),
            String(parts.lpszHostName, parts.dwHostNameLength).c_str(),
            parts.nPort, 0),
        WinHttpCloseHandle);
    HINTERNET request =
        connection
            ? WinHttpOpenRequest(
                  connection.get(), L"GET", resource.c_str(), nullptr,
                  WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
                  parts.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE
                                                         : 0)
            : nullptr;
    if (!request) {
        Wh_Log(L"%s: could not open the request (%lu)", what, GetLastError());
        error = Tr(L"No connection", L"Sem ligação");
        return false;
    }
    slot = request;
    // Whoever takes the handle back closes it: this thread, or a stop that cuts
    // the read short.
    auto release = [&] {
        if (slot.exchange(nullptr))
            WinHttpCloseHandle(request);
    };
    DWORD status = 0, size = sizeof(status);
    if (stop ||
        !WinHttpSendRequest(request, headers, DWORD(-1), nullptr, 0, 0, 0) ||
        !WinHttpReceiveResponse(request, nullptr) ||
        !WinHttpQueryHeaders(
            request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
            nullptr, &status, &size, nullptr)) {
        Wh_Log(L"%s: the request failed (%lu)", what, GetLastError());
        release();
        error = Tr(L"No connection", L"Sem ligação");
        return false;
    }
    if (status != 200) {
        Wh_Log(L"%s: the server answered %lu", what, status);
        release();
        wchar_t text[64];
        swprintf_s(text,
                   Tr(L"The server answered %lu", L"O servidor respondeu %lu"),
                   status);
        error = text;
        return false;
    }
    body.clear();
    for (;;) {
        char buffer[16384];
        DWORD n = 0;
        if (stop || !WinHttpReadData(request, buffer, sizeof(buffer), &n)) {
            Wh_Log(L"%s: reading stopped (%lu)", what, GetLastError());
            release();
            error = Tr(L"No connection", L"Sem ligação");
            return false;
        }
        if (!n)
            break;
        if (body.size() + n > limit) {
            Wh_Log(L"%s: the answer is larger than %u KB", what,
                   unsigned(limit >> 10));
            release();
            error =
                Tr(L"The answer is too large", L"A resposta é grande demais");
            return false;
        }
        body.append(buffer, n);
    }
    release();
    return true;
}

// Percent-encodes text as UTF-8 for a query string.
String Escape(const String& text) {
    std::string utf8;
    const int n =
        WideCharToMultiByte(CP_UTF8, 0, text.c_str(), int(text.size()), nullptr,
                            0, nullptr, nullptr);
    if (n > 0) {
        utf8.resize(n);
        WideCharToMultiByte(CP_UTF8, 0, text.c_str(), int(text.size()),
                            utf8.data(), n, nullptr, nullptr);
    }
    String out;
    for (unsigned char c : utf8) {
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~')
            out += wchar_t(c);
        else {
            wchar_t hex[4];
            swprintf_s(hex, L"%%%02X", c);
            out += hex;
        }
    }
    return out;
}

}  // namespace net

// ---- Calendar: today's events from an iCal link ----
//
// The link is a secret address: it stays in the mod's storage and never goes to
// the log. It is read on a thread of its own when the dock starts, when the
// panel opens (after 5 minutes), at most every 30 minutes on the minute tick
// and again at midnight. Only today's events are kept; the countdown follows
// the clock's minute tick, so nothing runs on a timer of its own.
namespace cal {

struct Event {
    int64_t start = 0, end = 0;
    String title;
    bool allDay = false;
};

enum CalendarHit { kHitReload = 900, kHitPaste, kHitRemove };
constexpr PCWSTR kUrlValue = L"Calendar.url";
constexpr ULONGLONG kRefreshMs = 30 * 60 * 1000, kRetryMs = 5 * 60 * 1000,
                    kOpenMs = 5 * 60 * 1000;
constexpr size_t kMaxBytes = 16u << 20;
constexpr size_t kMaxEvents = 200;
constexpr int kDays = 14;  // the panel lists what comes in these days

String g_url;
bool g_loaded = false;  // g_url read from storage
bool g_loading = false;
bool g_have = false;  // g_events come from a calendar read
String g_error, g_info;
std::vector<Event> g_events;  // today's, by start
std::string g_body;  // the last calendar read: a new day needs no network
SYSTEMTIME g_updated{};
ULONGLONG g_tried = 0;  // GetTickCount64 of the last read, 0 = never
bool g_wide = false;    // the tile shows an event beside the day
HANDLE g_thread = nullptr;
bool g_again = false;
std::atomic<HINTERNET> g_request{nullptr};
std::atomic<bool> g_stop{false};

// Days since 1970-01-01 for a date of the proleptic Gregorian calendar, and
// back.
int64_t DaysFromCivil(int64_t y, int m, int d) {
    y -= m <= 2;
    const int64_t era = (y >= 0 ? y : y - 399) / 400;
    const int64_t yoe = y - era * 400;
    const int64_t doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    const int64_t doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}
void CivilFromDays(int64_t z, int& y, int& m, int& d) {
    z += 719468;
    const int64_t era = (z >= 0 ? z : z - 146096) / 146097;
    const int64_t doe = z - era * 146097;
    const int64_t yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    const int64_t doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    const int64_t mp = (5 * doy + 2) / 153;
    d = int(doy - (153 * mp + 2) / 5 + 1);
    m = int(mp < 10 ? mp + 3 : mp - 9);
    y = int(yoe + era * 400 + (m <= 2));
}
int Weekday(int64_t days) {
    return int(((days % 7) + 10) % 7);
}  // 0 = Monday
int DaysInMonth(int y, int m) {
    return int(DaysFromCivil(m == 12 ? y + 1 : y, m == 12 ? 1 : m + 1, 1) -
               DaysFromCivil(y, m, 1));
}
int64_t FloorDiv(int64_t a, int64_t b) {
    return a / b - ((a % b) < 0);
}

int64_t NowSeconds() {
    return (FileTimeNow() - 116444736000000000LL) / 10000000;
}

// Local wall time (this PC's time zone) to UTC seconds.
int64_t LocalToUtc(int64_t day, int sec) {
    int y, m, d;
    CivilFromDays(day, y, m, d);
    SYSTEMTIME local{}, utc{};
    if (y < 1601 || y > 30000)
        return day * 86400 + sec;
    local.wYear = WORD(y);
    local.wMonth = WORD(m);
    local.wDay = WORD(d);
    local.wHour = WORD(sec / 3600);
    local.wMinute = WORD(sec / 60 % 60);
    local.wSecond = WORD(sec % 60);
    if (!TzSpecificLocalTimeToSystemTime(nullptr, &local, &utc))
        return day * 86400 + sec;
    return DaysFromCivil(utc.wYear, utc.wMonth, utc.wDay) * 86400 +
           utc.wHour * 3600 + utc.wMinute * 60 + utc.wSecond;
}
SYSTEMTIME ToLocal(int64_t utc) {
    int y, m, d;
    const int64_t day = FloorDiv(utc, 86400);
    const int sec = int(utc - day * 86400);
    CivilFromDays(day, y, m, d);
    SYSTEMTIME u{}, local{};
    u.wYear = WORD(std::clamp(y, 1601, 30000));
    u.wMonth = WORD(m);
    u.wDay = WORD(d);
    u.wHour = WORD(sec / 3600);
    u.wMinute = WORD(sec / 60 % 60);
    u.wSecond = WORD(sec % 60);
    if (!SystemTimeToTzSpecificLocalTime(nullptr, &u, &local))
        return u;
    return local;
}

// Named time zones (TZID) through the ICU that comes with Windows 10 1903 and
// later. Without it, or for a zone it does not know, the time is read as this
// PC's local time.
class Zones {
    using Open =
        void*(__cdecl*)(const wchar_t*, int32_t, const char*, int, int*);
    using Close = void(__cdecl*)(void*);
    using Clear = void(__cdecl*)(void*);
    using SetDateTime = void(__cdecl*)(void*,
                                       int32_t,
                                       int32_t,
                                       int32_t,
                                       int32_t,
                                       int32_t,
                                       int32_t,
                                       int*);
    using GetMillis = double(__cdecl*)(const void*, int*);
    using FromWindows = int32_t(__cdecl*)(const wchar_t*,
                                          int32_t,
                                          const char*,
                                          wchar_t*,
                                          int32_t,
                                          int*);
    using Canonical = int32_t(
        __cdecl*)(const wchar_t*, int32_t, wchar_t*, int32_t, int8_t*, int*);
    HMODULE icu_ = nullptr;
    Open open_ = nullptr;
    Close close_ = nullptr;
    Clear clear_ = nullptr;
    SetDateTime set_ = nullptr;
    GetMillis millis_ = nullptr;
    FromWindows windows_ = nullptr;
    Canonical canonical_ = nullptr;
    std::map<String, void*>
        calendars_;  // nullptr: not known, read as local time

    void* Calendar(const String& tz) {
        if (auto it = calendars_.find(tz); it != calendars_.end())
            return it->second;
        void* calendar = nullptr;
        if (icu_ && tz.size() < 100) {
            String id = tz;
            wchar_t buffer[128];
            int status = 0;
            // Outlook names zones the Windows way ("GMT Standard Time").
            int32_t n = windows_(id.c_str(), int32_t(id.size()), nullptr,
                                 buffer, 128, &status);
            if (status <= 0 && n > 0 && n < 128)
                id.assign(buffer, n);
            status = 0;
            int8_t system = 0;
            n = canonical_(id.c_str(), int32_t(id.size()), buffer, 128, &system,
                           &status);
            if (status <= 0 && n > 0 && n < 128) {
                status = 0;
                calendar = open_(buffer, n, "", 1, &status);  // 1 = Gregorian
                if (status > 0 && calendar) {
                    close_(calendar);
                    calendar = nullptr;
                }
            }
        }
        calendars_[tz] = calendar;
        return calendar;
    }

   public:
    Zones() {
        icu_ =
            LoadLibraryExW(L"icu.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!icu_)
            return;
        open_ = reinterpret_cast<Open>(GetProcAddress(icu_, "ucal_open"));
        close_ = reinterpret_cast<Close>(GetProcAddress(icu_, "ucal_close"));
        clear_ = reinterpret_cast<Clear>(GetProcAddress(icu_, "ucal_clear"));
        set_ = reinterpret_cast<SetDateTime>(
            GetProcAddress(icu_, "ucal_setDateTime"));
        millis_ =
            reinterpret_cast<GetMillis>(GetProcAddress(icu_, "ucal_getMillis"));
        windows_ = reinterpret_cast<FromWindows>(
            GetProcAddress(icu_, "ucal_getTimeZoneIDForWindowsID"));
        canonical_ = reinterpret_cast<Canonical>(
            GetProcAddress(icu_, "ucal_getCanonicalTimeZoneID"));
        if (!open_ || !close_ || !clear_ || !set_ || !millis_ || !windows_ ||
            !canonical_) {
            Wh_Log(
                L"Calendar: ICU is incomplete; time zones are read as local "
                L"time");
            FreeLibrary(icu_);
            icu_ = nullptr;
        }
    }
    ~Zones() {
        for (auto& [name, calendar] : calendars_)
            if (calendar)
                close_(calendar);
        if (icu_)
            FreeLibrary(icu_);
    }
    Zones(const Zones&) = delete;
    Zones& operator=(const Zones&) = delete;
    int64_t ToUtc(int64_t day, int sec, const String& tz) {
        void* calendar = tz.empty() ? nullptr : Calendar(tz);
        if (!calendar)
            return LocalToUtc(day, sec);
        int y, m, d, status = 0;
        CivilFromDays(day, y, m, d);
        clear_(calendar);
        set_(calendar, y, m - 1, d, sec / 3600, sec / 60 % 60, sec % 60,
             &status);
        const double ms = millis_(calendar, &status);
        if (status > 0)
            return LocalToUtc(day, sec);
        return int64_t(std::floor(ms / 1000));
    }
};

// A DATE or DATE-TIME value: a day, and (not for a date) the seconds into it.
struct When {
    int64_t day = 0;
    int sec = 0;
    bool date = false, utc = false, ok = false;
    String tz;
};
When ParseWhen(const String& value, const String& tz) {
    When w;
    auto digits = [&](size_t at, size_t n, int& out) {
        if (at + n > value.size())
            return false;
        out = 0;
        for (size_t i = at; i < at + n; ++i) {
            if (value[i] < L'0' || value[i] > L'9')
                return false;
            out = out * 10 + (value[i] - L'0');
        }
        return true;
    };
    int y, m, d, hh, mm, ss;
    if (!digits(0, 4, y) || !digits(4, 2, m) || !digits(6, 2, d) || m < 1 ||
        m > 12 || d < 1 || d > 31)
        return w;
    w.day = DaysFromCivil(y, m, d);
    if (value.size() >= 15 && (value[8] == L'T' || value[8] == L't') &&
        digits(9, 2, hh) && digits(11, 2, mm) && digits(13, 2, ss)) {
        w.sec =
            std::min(hh, 23) * 3600 + std::min(mm, 59) * 60 + std::min(ss, 59);
        w.utc = value.size() > 15 && (value[15] == L'Z' || value[15] == L'z');
        if (!w.utc)
            w.tz = tz;
    } else
        w.date = true;
    w.ok = true;
    return w;
}
// "PT1H30M", "P1D", "-P1W": seconds, or -1 when it is not a duration.
int64_t ParseDuration(const String& value) {
    int64_t total = 0, n = 0;
    bool negative = false, any = false;
    for (wchar_t c : value) {
        if (c >= L'0' && c <= L'9') {
            n = n * 10 + (c - L'0');
            continue;
        }
        switch (towupper(c)) {
            case L'-':
                negative = true;
                break;
            case L'W':
                total += n * 604800;
                any = true;
                break;
            case L'D':
                total += n * 86400;
                any = true;
                break;
            case L'H':
                total += n * 3600;
                any = true;
                break;
            case L'M':
                total += n * 60;
                any = true;
                break;
            case L'S':
                total += n;
                any = true;
                break;
            default:
                break;
        }
        n = 0;
    }
    return any ? (negative ? -total : total) : -1;
}

std::vector<String> Split(const String& value, wchar_t sep) {
    std::vector<String> parts;
    size_t pos = 0;
    for (;;) {
        size_t end = value.find(sep, pos);
        parts.push_back(
            value.substr(pos, end == String::npos ? String::npos : end - pos));
        if (end == String::npos)
            return parts;
        pos = end + 1;
    }
}
bool Is(const String& a, PCWSTR b) {
    return !_wcsicmp(a.c_str(), b);
}

// The repeating rules calendars use: daily, weekly (on days), monthly and
// yearly (on a day of the month, or the n-th weekday), with INTERVAL, COUNT,
// UNTIL, BYMONTH and BYSETPOS.
struct Rule {
    enum { None, Daily, Weekly, Monthly, Yearly, Other } freq = None;
    int interval = 1, count = 0, wkst = 0;
    bool hasUntil = false;
    When until;
    std::vector<std::pair<int, int>>
        byDay;  // ordinal (0 = every), weekday (0 = Monday)
    std::vector<int> byMonthDay, byMonth, bySetPos;
};
int DayCode(const String& code) {
    static constexpr PCWSTR kCodes[] = {L"MO", L"TU", L"WE", L"TH",
                                        L"FR", L"SA", L"SU"};
    for (int i = 0; i < 7; ++i)
        if (Is(code, kCodes[i]))
            return i;
    return -1;
}
Rule ParseRule(const String& value) {
    Rule r;
    auto numbers = [](const String& list) {
        std::vector<int> out;
        for (auto& item : Split(list, L','))
            if (!item.empty())
                out.push_back(_wtoi(item.c_str()));
        return out;
    };
    for (auto& part : Split(value, L';')) {
        const size_t eq = part.find(L'=');
        if (eq == String::npos)
            continue;
        const String key = part.substr(0, eq), v = part.substr(eq + 1);
        if (Is(key, L"FREQ")) {
            r.freq = Is(v, L"DAILY")     ? Rule::Daily
                     : Is(v, L"WEEKLY")  ? Rule::Weekly
                     : Is(v, L"MONTHLY") ? Rule::Monthly
                     : Is(v, L"YEARLY")  ? Rule::Yearly
                                         : Rule::Other;
        } else if (Is(key, L"INTERVAL"))
            r.interval = std::clamp(_wtoi(v.c_str()), 1, 10000);
        else if (Is(key, L"COUNT"))
            r.count = std::max(0, _wtoi(v.c_str()));
        else if (Is(key, L"UNTIL")) {
            r.until = ParseWhen(v, L"");
            r.hasUntil = r.until.ok;
        } else if (Is(key, L"WKST"))
            r.wkst = std::max(0, DayCode(v));
        else if (Is(key, L"BYMONTHDAY"))
            r.byMonthDay = numbers(v);
        else if (Is(key, L"BYMONTH"))
            r.byMonth = numbers(v);
        else if (Is(key, L"BYSETPOS"))
            r.bySetPos = numbers(v);
        else if (Is(key, L"BYDAY")) {
            for (auto& item : Split(v, L',')) {
                if (item.size() < 2)
                    continue;
                const int day = DayCode(item.substr(item.size() - 2));
                if (day >= 0)
                    r.byDay.push_back(
                        {_wtoi(item.substr(0, item.size() - 2).c_str()), day});
            }
        }
    }
    return r;
}

// The days of one month a monthly or yearly rule allows, in order.
void MonthDays(const Rule& r,
               int y,
               int m,
               int day0,
               std::vector<int64_t>& out) {
    const int n = DaysInMonth(y, m);
    const int64_t first = DaysFromCivil(y, m, 1);
    std::vector<int64_t> days;
    if (!r.byMonthDay.empty()) {
        for (int md : r.byMonthDay) {
            const int dd = md > 0 ? md : n + md + 1;
            if (dd < 1 || dd > n)
                continue;
            const int64_t day = first + dd - 1;
            bool weekday = r.byDay.empty();
            for (auto [ord, wd] : r.byDay)
                weekday |= Weekday(day) == wd;
            if (weekday)
                days.push_back(day);
        }
    } else if (!r.byDay.empty()) {
        for (auto [ord, wd] : r.byDay) {
            std::vector<int64_t> all;
            for (int i = 0; i < n; ++i)
                if (Weekday(first + i) == wd)
                    all.push_back(first + i);
            const int size = int(all.size());
            if (!ord)
                days.insert(days.end(), all.begin(), all.end());
            else if (ord > 0 && ord <= size)
                days.push_back(all[ord - 1]);
            else if (ord < 0 && -ord <= size)
                days.push_back(all[size + ord]);
        }
    } else if (day0 <= n)
        days.push_back(first + day0 - 1);
    std::sort(days.begin(), days.end());
    days.erase(std::unique(days.begin(), days.end()), days.end());
    out.insert(out.end(), days.begin(), days.end());
}
void SetPos(const Rule& r, std::vector<int64_t>& days) {
    if (r.bySetPos.empty() || days.empty())
        return;
    std::sort(days.begin(), days.end());
    std::vector<int64_t> picked;
    const int size = int(days.size());
    for (int pos : r.bySetPos) {
        if (pos > 0 && pos <= size)
            picked.push_back(days[pos - 1]);
        else if (pos < 0 && -pos <= size)
            picked.push_back(days[size + pos]);
    }
    std::sort(picked.begin(), picked.end());
    picked.erase(std::unique(picked.begin(), picked.end()), picked.end());
    days.swap(picked);
}
// Period k of a rule that starts on day0: the days it allows (in order).
// Returns the first day the period covers, to know when to stop.
int64_t Candidates(const Rule& r,
                   int64_t day0,
                   int64_t k,
                   std::vector<int64_t>& out) {
    int y0, m0, d0;
    CivilFromDays(day0, y0, m0, d0);
    auto inMonth = [&](int64_t day) {
        if (r.byMonth.empty())
            return true;
        int y, m, d;
        CivilFromDays(day, y, m, d);
        return std::find(r.byMonth.begin(), r.byMonth.end(), m) !=
               r.byMonth.end();
    };
    auto onWeekday = [&](int64_t day) {
        if (r.byDay.empty())
            return true;
        for (auto [ord, wd] : r.byDay)
            if (Weekday(day) == wd)
                return true;
        return false;
    };
    auto onMonthDay = [&](int64_t day) {
        if (r.byMonthDay.empty())
            return true;
        int y, m, d;
        CivilFromDays(day, y, m, d);
        const int n = DaysInMonth(y, m);
        for (int md : r.byMonthDay)
            if (md == d || n + md + 1 == d)
                return true;
        return false;
    };
    switch (r.freq) {
        case Rule::Daily: {
            const int64_t day = day0 + k * r.interval;
            if (inMonth(day) && onWeekday(day) && onMonthDay(day))
                out.push_back(day);
            return day;
        }
        case Rule::Weekly: {
            const int64_t start =
                day0 - (Weekday(day0) - r.wkst + 7) % 7 + k * 7 * r.interval;
            for (int i = 0; i < 7; ++i) {
                const int64_t day = start + i;
                const bool on = r.byDay.empty() ? Weekday(day) == Weekday(day0)
                                                : onWeekday(day);
                if (on && inMonth(day))
                    out.push_back(day);
            }
            std::sort(out.begin(), out.end());
            return start;
        }
        case Rule::Monthly: {
            const int64_t index = int64_t(y0) * 12 + (m0 - 1) + k * r.interval;
            const int y = int(index / 12), m = int(index % 12) + 1;
            const int64_t first = DaysFromCivil(y, m, 1);
            if (inMonth(first))
                MonthDays(r, y, m, d0, out);
            SetPos(r, out);
            return first;
        }
        case Rule::Yearly: {
            const int y = int(y0 + k * r.interval);
            if (r.byMonth.empty())
                MonthDays(r, y, m0, d0, out);
            else {
                auto months = r.byMonth;
                std::sort(months.begin(), months.end());
                for (int m : months)
                    if (m >= 1 && m <= 12)
                        MonthDays(r, y, m, d0, out);
            }
            SetPos(r, out);
            return DaysFromCivil(y, 1, 1);
        }
        default:
            return INT64_MAX;
    }
}

struct Raw {
    String uid, title;
    When start, end, recurrence;
    int64_t duration = -1;
    Rule rule;
    std::vector<When> exdates;
    bool cancelled = false;
};

String Unescape(const String& value) {
    String out;
    out.reserve(value.size());
    for (size_t i = 0; i < value.size(); ++i) {
        if (value[i] != L'\\' || i + 1 == value.size()) {
            out += value[i];
            continue;
        }
        const wchar_t next = value[++i];
        out += next == L'n' || next == L'N' ? L' ' : next;
    }
    const size_t a = out.find_first_not_of(L" \t"),
                 b = out.find_last_not_of(L" \t");
    return a == String::npos ? String() : out.substr(a, b - a + 1);
}

// Today's events (those that overlap [t0,t1), UTC seconds) of an iCalendar
// file.
std::vector<Event> Expand(const std::string& body, int64_t t0, int64_t t1) {
    String text;
    if (!body.empty()) {
        const int n = MultiByteToWideChar(CP_UTF8, 0, body.data(),
                                          int(body.size()), nullptr, 0);
        if (n > 0) {
            text.resize(n);
            MultiByteToWideChar(CP_UTF8, 0, body.data(), int(body.size()),
                                text.data(), n);
        }
    }
    if (!text.empty() && text[0] == 0xFEFF)
        text.erase(0, 1);
    // Long lines go on in lines that start with a space or a tab.
    std::vector<String> lines;
    for (size_t pos = 0; pos < text.size();) {
        size_t end = text.find(L'\n', pos);
        if (end == String::npos)
            end = text.size();
        String line = text.substr(pos, end - pos);
        if (!line.empty() && line.back() == L'\r')
            line.pop_back();
        if (!line.empty() && (line[0] == L' ' || line[0] == L'\t') &&
            !lines.empty())
            lines.back() += line.substr(1);
        else
            lines.push_back(std::move(line));
        pos = end + 1;
    }
    std::vector<Raw> raws;
    Raw current;
    int depth = 0;  // 1 inside a VEVENT, more inside an alarm of one
    for (const String& line : lines) {
        // NAME;PARAM=a;PARAM="b:c":value
        size_t colon = String::npos;
        bool quoted = false;
        for (size_t i = 0; i < line.size(); ++i) {
            if (line[i] == L'"')
                quoted = !quoted;
            else if (line[i] == L':' && !quoted) {
                colon = i;
                break;
            }
        }
        if (colon == String::npos)
            continue;
        const String head = line.substr(0, colon),
                     value = line.substr(colon + 1);
        const auto fields = Split(head, L';');
        const String& name = fields[0];
        String tzid;
        bool dateOnly = false;
        for (size_t i = 1; i < fields.size(); ++i) {
            const size_t eq = fields[i].find(L'=');
            if (eq == String::npos)
                continue;
            String key = fields[i].substr(0, eq), v = fields[i].substr(eq + 1);
            if (v.size() >= 2 && v.front() == L'"' && v.back() == L'"')
                v = v.substr(1, v.size() - 2);
            if (Is(key, L"TZID"))
                tzid = v;
            else if (Is(key, L"VALUE"))
                dateOnly = Is(v, L"DATE");
        }
        if (Is(name, L"BEGIN")) {
            if (depth)
                ++depth;
            else if (Is(value, L"VEVENT")) {
                depth = 1;
                current = Raw();
            }
            continue;
        }
        if (Is(name, L"END")) {
            if (depth == 1 && Is(value, L"VEVENT")) {
                depth = 0;
                if (raws.size() < 100000)
                    raws.push_back(std::move(current));
            } else if (depth > 1)
                --depth;
            continue;
        }
        if (depth != 1)
            continue;
        auto when = [&]() {
            When w = ParseWhen(value, tzid);
            if (dateOnly && w.ok) {
                w.date = true;
                w.sec = 0;
                w.utc = false;
            }
            return w;
        };
        if (Is(name, L"UID"))
            current.uid = value;
        else if (Is(name, L"SUMMARY"))
            current.title = Unescape(value);
        else if (Is(name, L"DTSTART"))
            current.start = when();
        else if (Is(name, L"DTEND"))
            current.end = when();
        else if (Is(name, L"DURATION"))
            current.duration = ParseDuration(value);
        else if (Is(name, L"RRULE"))
            current.rule = ParseRule(value);
        else if (Is(name, L"RECURRENCE-ID"))
            current.recurrence = when();
        else if (Is(name, L"STATUS"))
            current.cancelled = Is(value, L"CANCELLED");
        else if (Is(name, L"EXDATE")) {
            for (auto& item : Split(value, L',')) {
                When w = ParseWhen(item, tzid);
                if (dateOnly && w.ok)
                    w.date = true;
                if (w.ok)
                    current.exdates.push_back(w);
            }
        }
    }

    Zones zones;
    auto startUtc = [&](const When& w, int64_t day) {
        if (w.date)
            return LocalToUtc(day, 0);
        if (w.utc)
            return day * 86400 + w.sec;
        return zones.ToUtc(day, w.sec, w.tz);
    };
    // A changed or cancelled occurrence of a repeating event comes as an event
    // of its own.
    std::map<String, std::set<int64_t>> moved;
    for (auto& e : raws)
        if (e.recurrence.ok)
            moved[e.uid].insert(startUtc(e.recurrence, e.recurrence.day));

    std::vector<Event> out;
    std::vector<int64_t> days;
    for (const Raw& e : raws) {
        if (!e.start.ok || out.size() >= kMaxEvents)
            continue;
        const bool allDay = e.start.date;
        const int64_t base = startUtc(e.start, e.start.day);
        int64_t lengthSec = 0, lengthDays = 1;
        if (allDay) {
            if (e.end.ok && e.end.day > e.start.day)
                lengthDays = e.end.day - e.start.day;
            else if (e.duration >= 86400)
                lengthDays = e.duration / 86400;
        } else if (e.end.ok)
            lengthSec = std::max<int64_t>(0, startUtc(e.end, e.end.day) - base);
        else if (e.duration > 0)
            lengthSec = e.duration;
        auto occurrence = [&](int64_t day, int64_t& s, int64_t& f) {
            if (allDay) {
                s = LocalToUtc(day, 0);
                f = LocalToUtc(day + lengthDays, 0);
            } else {
                s = startUtc(e.start, day);
                f = s + lengthSec;
            }
        };
        auto add = [&](int64_t s, int64_t f) {
            if (e.cancelled || (f > s ? s >= t1 || f <= t0 : s < t0 || s >= t1))
                return;
            out.push_back(
                {s, f,
                 e.title.empty() ? String(Tr(L"Busy", L"Ocupado")) : e.title,
                 allDay});
        };
        const Rule& r = e.rule;
        if (r.freq == Rule::None || r.freq == Rule::Other || e.recurrence.ok) {
            int64_t s, f;
            occurrence(e.start.day, s, f);
            add(s, f);
            continue;
        }
        std::set<int64_t> skip, skipDays;
        if (auto it = moved.find(e.uid); it != moved.end())
            skip = it->second;
        for (auto& x : e.exdates) {
            if (x.date)
                skipDays.insert(x.day);
            else
                skip.insert(startUtc(x, x.day));
        }
        int64_t untilDay = INT64_MAX, untilUtc = INT64_MAX;
        if (r.hasUntil) {
            When u = r.until;
            if (!u.utc && !u.date)
                u.tz = e.start.tz;
            untilDay = u.day + 1;
            untilUtc =
                u.date ? LocalToUtc(u.day + 1, 0) - 1 : startUtc(u, u.day);
        }
        const int64_t firstDay =
            FloorDiv(t0, 86400) - 2 - lengthDays - lengthSec / 86400;
        const int64_t lastDay = FloorDiv(t1, 86400) + 2;
        int counted = 0;
        bool done = false;
        for (int64_t k = 0; k < 400000 && !done; ++k) {
            days.clear();
            const int64_t period = Candidates(r, e.start.day, k, days);
            if (period > lastDay || period > untilDay)
                break;
            // The first occurrence is DTSTART itself, even when the rule would
            // not pick it.
            if (!k &&
                !std::binary_search(days.begin(), days.end(), e.start.day))
                days.insert(
                    std::lower_bound(days.begin(), days.end(), e.start.day),
                    e.start.day);
            for (int64_t day : days) {
                if (day < e.start.day)
                    continue;
                if (day > lastDay || day > untilDay ||
                    (r.count && ++counted > r.count)) {
                    done = true;
                    break;
                }
                if (day < firstDay)
                    continue;
                int64_t s, f;
                occurrence(day, s, f);
                if (s > untilUtc) {
                    done = true;
                    break;
                }
                if (!skip.count(s) && !skipDays.count(day))
                    add(s, f);
            }
        }
    }
    std::sort(out.begin(), out.end(), [](const Event& a, const Event& b) {
        if (a.start != b.start)
            return a.start < b.start;  // an all-day event starts at midnight
        if (a.allDay != b.allDay)
            return a.allDay;
        return a.title < b.title;
    });
    out.erase(std::unique(out.begin(), out.end(),
                          [](const Event& a, const Event& b) {
                              return a.start == b.start && a.end == b.end &&
                                     a.title == b.title;
                          }),
              out.end());
    return out;
}

// Reads the link (webcal:// is https://). Fills error with a short reason for
// the panel.
bool Download(const String& link, std::string& body, String& error) {
    String url = link;
    if (!_wcsnicmp(url.c_str(), L"webcals://", 10))
        url = L"https://" + url.substr(10);
    else if (!_wcsnicmp(url.c_str(), L"webcal://", 9))
        url = L"https://" + url.substr(9);
    if (!net::Get(url, L"Accept: text/calendar, */*\r\n", body, error,
                  g_request, g_stop, kMaxBytes, L"Calendar"))
        return false;
    if (body.find("BEGIN:VCALENDAR") == std::string::npos) {
        Wh_Log(L"Calendar: the link did not give a calendar");
        error = Tr(L"The link is not an iCal calendar",
                   L"O link não é um calendário iCal");
        return false;
    }
    return true;
}

struct Job {
    String url;
    std::string body;
    int64_t t0 = 0, t1 = 0;
    bool download = false;
};
struct Result {
    String url, error;
    std::string body;
    std::vector<Event> events;
    bool ok = false, download = false;
};
void Done(Result& result);

DWORD WINAPI Fetch(void* param) {
    std::unique_ptr<Job> job(static_cast<Job*>(param));
    auto result = std::make_shared<Result>();
    result->url = job->url;
    result->download = job->download;
    if (job->download)
        result->ok = Download(job->url, result->body, result->error);
    else {
        result->body = std::move(job->body);
        result->ok = true;
    }
    if (result->ok) {
        try {
            result->events = Expand(result->body, job->t0, job->t1);
        } catch (...) {
            Wh_Log(L"Calendar: the calendar could not be read");
            result->ok = false;
            result->error = Tr(L"The calendar could not be read",
                               L"Não foi possível ler o calendário");
        }
    }
    if (!g_stop)
        ReturnResult([result] { Done(*result); });
    return 0;
}

void TodayWindow(int64_t& t0, int64_t& t1, int days = 1) {
    SYSTEMTIME st;
    GetLocalTime(&st);
    const int64_t day = DaysFromCivil(st.wYear, st.wMonth, st.wDay);
    t0 = LocalToUtc(day, 0);
    t1 = LocalToUtc(day + days, 0);
}

// Reads the calendar again (download) or works out today's events from the last
// read.
void Start(bool download) {
    if (g_thread) {
        if (WaitForSingleObject(g_thread, 0) != WAIT_OBJECT_0) {
            g_again |= download;
            return;
        }
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_url.empty() || g_stop)
        return;
    auto job = std::make_unique<Job>();
    job->url = g_url;
    job->download = download || g_body.empty();
    if (!job->download)
        job->body = g_body;
    TodayWindow(job->t0, job->t1, kDays);
    if (job->download) {
        g_tried = GetTickCount64();
        g_loading = true;
    }
    g_thread = CreateThread(nullptr, 0, Fetch, job.get(), 0, nullptr);
    if (!g_thread) {
        Wh_Log(L"Calendar: CreateThread failed (%lu)", GetLastError());
        g_loading = false;
        return;
    }
    job.release();
}

void Load() {
    if (g_loaded)
        return;
    g_loaded = true;
    g_stop = false;
    wchar_t buffer[2048] = L"";
    Wh_GetStringValue(kUrlValue, buffer, ARRAYSIZE(buffer));
    g_url = buffer;
}

void Refresh(bool force) {
    if (g_settings.hidden[kTileCalendar])
        return;
    Load();
    if (g_url.empty())
        return;
    const ULONGLONG now = GetTickCount64();
    if (!force && g_tried &&
        now - g_tried < (g_error.empty() ? kRefreshMs : kRetryMs))
        return;
    Start(true);
}

// The event the tile shows: today's first timed one not over yet, else one that
// lasts all day.
const Event* Next(int64_t now) {
    int64_t t0, t1;
    TodayWindow(t0, t1);
    const Event* allDay = nullptr;
    for (const Event& e : g_events) {
        if (e.start >= t1)
            break;  // by start: the rest is another day
        if (e.allDay) {
            if (!allDay && e.end > now)
                allDay = &e;
            continue;
        }
        if (e.end > now || (e.end == e.start && e.start + 60 > now))
            return &e;
    }
    return allDay;
}

// Wider when there is an event to show; then the dock is measured again.
void Update(bool redraw) {
    const bool wide =
        !g_settings.hidden[kTileCalendar] && Next(NowSeconds()) != nullptr;
    if (wide != g_wide) {
        g_wide = wide;
        Relayout(L"calendar");
        return;
    }
    if (redraw && !g_settings.hidden[kTileCalendar])
        RedrawTiles(false, false, false, true);
}

void Done(Result& result) {
    if (g_thread && WaitForSingleObject(g_thread, 1000) == WAIT_OBJECT_0) {
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (result.download)
        g_loading = false;
    if (result.url == g_url) {
        if (result.ok) {
            g_events = std::move(result.events);
            g_have = true;
            g_error.clear();
            if (result.download) {
                g_body = std::move(result.body);
                GetLocalTime(&g_updated);
            }
        } else
            g_error = result.error;
        Update(true);
    }
    if (g_panel == PanelKind::Calendar || g_panel == PanelKind::Clock)
        RedrawPanel();
    if (g_again) {
        g_again = false;
        Start(true);
    }
}

// Each minute while the dock shows: the countdown, a new day, and a read now
// and then.
void OnMinute(bool newDay) {
    if (g_settings.hidden[kTileCalendar])
        return;
    if (newDay && !g_body.empty())
        Start(false);
    Refresh(false);
    Update(g_wide || newDay);
}

void Stop() {
    g_stop = true;
    if (HINTERNET request = g_request.exchange(nullptr))
        WinHttpCloseHandle(request);
    if (g_thread) {
        if (WaitForSingleObject(g_thread, 4000) != WAIT_OBJECT_0)
            Wh_Log(L"Calendar: the read is still finishing");
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    g_loaded = false;
}

// After the mod's settings change: the tile may have been turned on or off.
void OnSettings() {
    if (g_settings.hidden[kTileCalendar]) {
        g_wide = false;
        return;
    }
    Refresh(false);
    g_wide = Next(NowSeconds()) != nullptr;
}

String ClockText(int64_t utc) {
    const SYSTEMTIME local = ToLocal(utc);
    std::wstring period;
    String text = HourMinute(local, &period);
    if (!period.empty())
        text += L" " + period;
    return text;
}
String WhenText(const Event& e, int64_t now) {
    if (e.allDay)
        return Tr(L"All day", L"Todo o dia");
    if (e.start <= now)
        return String(Tr(L"Now · until ", L"Agora · até ")) + ClockText(e.end);
    const int64_t minutes = (e.start - now + 59) / 60;
    String in =
        minutes < 60
            ? std::to_wstring(minutes) + L" min"
            : std::to_wstring(minutes / 60) + L" h" +
                  (minutes % 60 ? L" " + std::to_wstring(minutes % 60) + L" min"
                                : L"");
    return ClockText(e.start) + L" · " + Tr(L"in ", L"daqui a ") + in;
}

void Symbol(WCHAR glyph,
            float cx,
            float cy,
            float px,
            const D2D1_COLOR_F& colour) {
    winrt::com_ptr<IDWriteTextFormat> format;
    if (!g_dwrite || FAILED(g_dwrite->CreateTextFormat(
                         L"Segoe Fluent Icons", nullptr,
                         DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
                         DWRITE_FONT_STRETCH_NORMAL, px, L"", format.put())))
        return;
    format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
    format->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    g_brush->SetColor(colour);
    g_rt->DrawText(&glyph, 1, format.get(),
                   D2D1::RectF(cx - px, cy - px, cx + px, cy + px), g_brush);
}

// The tile: the weekday in red over the day's number; beside it, when there is
// one, the next event of today and when it starts.
void DrawTile(const D2D1_RECT_F& r) {
    const float h = r.bottom - r.top;
    const int64_t now = NowSeconds();
    const Event* next = g_wide ? Next(now) : nullptr;
    D2D1_RECT_F box = r;
    if (next) {
        const float inset = std::round(h * 0.1f);
        box = D2D1::RectF(r.left + inset, r.top + inset, r.left + h - inset,
                          r.bottom - inset);
        FillRounded(box, std::fmax(2.0f, Geo().tileRadius - inset),
                    Alpha(kFg, 0.07f));
    }
    const float bh = box.bottom - box.top, cx = (box.left + box.right) / 2;
    WCHAR name[16] = L"";
    GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &g_now, L"ddd", name,
                    ARRAYSIZE(name), nullptr);
    String weekday = Upper(name);
    weekday.erase(std::remove(weekday.begin(), weekday.end(), L'.'),
                  weekday.end());
    if (weekday.size() > 3)
        weekday.resize(3);
    Text top, day;
    MakeText(top, weekday, std::round(bh * 0.2f), 700, 0);
    MakeText(day, std::to_wstring(g_now.wDay), std::round(bh * 0.42f), 600, 0,
             kTabular);
    PaintText(top, cx - top.width / 2,
              InLine(box.top + bh * 0.1f, bh * 0.3f, top), Rgba(255, 69, 58));
    PaintText(day, cx - day.width / 2,
              InLine(box.top + bh * 0.36f, bh * 0.54f, day), kFg);
    if (!next)
        return;
    const float x = box.right + std::round(h * 0.16f),
                right = r.right - std::round(h * 0.16f);
    const float icon = std::round(h * 0.24f);
    Symbol(0xE787, x + icon / 2, r.top + h * 0.36f, icon, kDim);
    Text title, when;
    MakeText(title, next->title, std::round(h * 0.26f), 600,
             std::fmax(1.0f, right - x - icon - h * 0.1f));
    PaintText(title, x + icon + h * 0.1f,
              InLine(r.top + h * 0.2f, h * 0.32f, title), kFg);
    MakeText(when, WhenText(*next, now), std::round(h * 0.21f), 500,
             std::fmax(1.0f, right - x));
    PaintText(when, x, InLine(r.top + h * 0.52f, h * 0.28f, when), kDim);
}

// Clicking the tile: the coming events, and the link (paste, change, remove).
float PaintPanel(bool draw, float left, float top, float width) {
    const float s = Geo().scale;
    const float x = left + 16 * s, w = width - 32 * s;
    float y = top + 16 * s;
    const D2D1_COLOR_F accent = AccentColour();
    auto label = [&](const String& text, float l, float t, float maxW,
                     float lineH, float px, D2D1_COLOR_F colour,
                     int weight = 400) {
        if (!draw)
            return;
        Text layout;
        MakeText(layout, text, px * s, weight, maxW);
        PaintText(layout, l, InLine(t, lineH, layout), colour);
    };
    auto button = [&](int id, const String& text, float l, float t, float bw,
                      bool primary) {
        if (!draw)
            return;
        auto rect = D2D1::RectF(l, t, l + bw, t + 34 * s);
        AddHit(rect, id);
        const bool hover = g_panelHover == id;
        FillRounded(rect, 12 * s,
                    primary ? (hover ? Mix(accent, kFg, 0.15f) : accent)
                    : hover ? Alpha(kFg, .13f)
                            : kInput);
        Text layout;
        MakeText(layout, text, 12 * s, 600, bw - 16 * s);
        PaintText(layout, l + (bw - layout.width) / 2,
                  InLine(t, 34 * s, layout), primary ? kOnAccent : kFg);
    };
    // Under the clock's months: a heading (the date is above) and the round
    // button that reads the calendar again.
    label(Tr(L"Upcoming", L"Próximos eventos"), x + 2 * s, y + 9 * s,
          w - 44 * s, 22 * s, 13, kFg, 600);
    if (!g_url.empty() && draw) {
        auto rect = D2D1::RectF(x + w - 30 * s, y + 5 * s, x + w, y + 35 * s);
        AddHit(rect, kHitReload);
        FillRounded(rect, 15 * s,
                    g_panelHover == kHitReload ? Alpha(kFg, .13f) : kInput);
        Symbol(0xE72C, x + w - 15 * s, y + 20 * s, 14 * s,
               g_loading ? kDim : kFg);
    }
    y += 44 * s;
    auto status = [&](const String& text, D2D1_COLOR_F colour) {
        if (text.empty())
            return;
        label(text, x + 2 * s, y, w - 4 * s, 20 * s, 11.5f, colour);
        y += 26 * s;
    };
    if (g_url.empty()) {
        Text help;
        MakeText(help,
                 Tr(L"Copy your calendar's iCal link (Google, Outlook or "
                    L"iCloud) and paste it here to see today's events.",
                    L"Copia o link iCal do teu calendário (Google, Outlook ou "
                    L"iCloud) e cola-o aqui para veres os eventos de hoje."),
                 12 * s, 400, w - 32 * s, kWrap | kCentered);
        const float cardH = 48 * s + help.height + 16 * s;
        if (draw) {
            FillRounded({x, y, x + w, y + cardH}, 14 * s, kInput);
            Symbol(0xE787, x + w / 2, y + 26 * s, 20 * s, accent);
            PaintText(help, x + 16 * s, y + 48 * s, kDim);
        }
        y += cardH + 10 * s;
        status(g_info, Rgba(255, 105, 97));
        button(kHitPaste, Tr(L"Paste iCal link", L"Colar link iCal"), x, y, w,
               true);
        y += 34 * s;
        return y + 16 * s - top;
    }
    const int64_t now = NowSeconds();
    // What is going on or still to come, by day: a heading and a card for each
    // day.
    std::vector<const Event*> next;
    for (const Event& e : g_events)
        if (e.end > now || (e.end == e.start && e.start + 60 > now))
            next.push_back(&e);
    constexpr size_t kShown = 5;  // under the months: the popup stays short
    const float rowH = 46 * s;
    if (next.empty()) {
        if (draw)
            FillRounded({x, y, x + w, y + 56 * s}, 14 * s, kInput);
        label(!g_have && g_loading
                  ? Tr(L"Reading the calendar…", L"A ler o calendário…")
                  : Tr(L"Nothing in the next 14 days",
                       L"Nada nos próximos 14 dias"),
              x + 16 * s, y, w - 32 * s, 56 * s, 12.5f, kDim);
        y += 66 * s;
    }
    int64_t today0, today1;
    TodayWindow(today0, today1);
    auto localDay = [](int64_t utc, SYSTEMTIME* out = nullptr) {
        const SYSTEMTIME st = ToLocal(utc);
        if (out)
            *out = st;
        return DaysFromCivil(st.wYear, st.wMonth, st.wDay);
    };
    const int64_t today = localDay(today0);
    auto dayOf = [&](const Event* e) {
        return localDay(std::max(e->start, today0));
    };  // begun before today: today
    for (size_t i = 0; i < next.size() && i < kShown;) {
        SYSTEMTIME st;
        const int64_t day = localDay(std::max(next[i]->start, today0), &st);
        size_t last = i + 1;
        while (last < next.size() && last < kShown && dayOf(next[last]) == day)
            ++last;
        String heading;
        if (day == today)
            heading = Tr(L"Today", L"Hoje");
        else if (day == today + 1)
            heading = Tr(L"Tomorrow", L"Amanhã");
        else {
            WCHAR weekday[32] = L"";
            GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, L"dddd", weekday,
                            ARRAYSIZE(weekday), nullptr);
            // The language's own "29 de dezembro" (LOCALE_SMONTHDAY).
            WCHAR format[80] = L"", monthDay[80] = L"";
            GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, 0x78, format,
                            ARRAYSIZE(format));
            GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st,
                            format[0] ? format : nullptr, monthDay,
                            ARRAYSIZE(monthDay), nullptr);
            heading = String(weekday) + L", " + monthDay;
            if (!heading.empty())
                heading[0] = towupper(heading[0]);
        }
        label(heading, x + 2 * s, y, w - 4 * s, 20 * s, 12, kDim, 600);
        y += 26 * s;
        const float cardH = (last - i) * rowH;
        if (draw)
            FillRounded({x, y, x + w, y + cardH}, 14 * s, kInput);
        for (size_t k = i; k < last; ++k) {
            const Event& e = *next[k];
            const float ry = y + (k - i) * rowH;
            const bool live = e.start <= now;
            if (k > i && draw)
                FillRounded(
                    {x + 12 * s, ry, x + w - 12 * s, ry + std::fmax(1.0f, s)},
                    0, Alpha(kFg, .07f));
            if (draw)
                FillRounded(
                    {x + 12 * s, ry + 11 * s, x + 15 * s, ry + rowH - 11 * s},
                    1.5f * s, live ? accent : Alpha(accent, .45f));
            label(e.title, x + 26 * s, ry + 5 * s, w - 40 * s, 20 * s, 12.5f,
                  kFg, 600);
            String when = e.allDay ? String(Tr(L"All day", L"Todo o dia"))
                          : e.end > e.start
                              ? ClockText(e.start) + L" – " + ClockText(e.end)
                              : ClockText(e.start);
            if (live && !e.allDay)
                when = String(Tr(L"Now · until ", L"Agora · até ")) +
                       ClockText(e.end);
            label(when, x + 26 * s, ry + 24 * s, w - 40 * s, 17 * s, 11,
                  live ? accent : kDim);
        }
        y += cardH + 10 * s;
        i = last;
    }
    if (next.size() > kShown) {
        label(L"+" + std::to_wstring(next.size() - kShown) +
                  Tr(L" more", L" mais"),
              x + 2 * s, y, w - 4 * s, 20 * s, 11.5f, kDim);
        y += 26 * s;
    }
    if (!g_info.empty())
        status(g_info, Rgba(255, 105, 97));
    else if (!g_error.empty())
        status(g_error, Rgba(255, 105, 97));
    else if (g_loading)
        status(Tr(L"Updating…", L"A atualizar…"), kDim);
    else if (g_have) {
        std::wstring period;
        String at = HourMinute(g_updated, &period);
        if (!period.empty())
            at += L" " + period;
        status(String(Tr(L"Updated at ", L"Atualizado às ")) + at, kDim);
    }
    const float half = (w - 8 * s) / 2;
    button(kHitPaste, Tr(L"Change link", L"Trocar link"), x, y, half, false);
    button(kHitRemove, Tr(L"Remove", L"Remover"), x + half + 8 * s, y, half,
           false);
    y += 34 * s;
    return y + 16 * s - top;
}

// The link from the clipboard: an http(s) or webcal address, nothing else.
void Paste() {
    String text;
    if (OpenClipboard(g_panelWnd)) {
        if (HANDLE data = GetClipboardData(CF_UNICODETEXT)) {
            if (auto p = static_cast<PCWSTR>(GlobalLock(data))) {
                text.assign(p, wcsnlen(p, 4096));
                GlobalUnlock(data);
            }
        }
        CloseClipboard();
    }
    const size_t a = text.find_first_not_of(L" \t\r\n\"'<"),
                 b = text.find_last_not_of(L" \t\r\n\"'>");
    text = a == String::npos ? String() : text.substr(a, b - a + 1);
    const bool scheme = !_wcsnicmp(text.c_str(), L"https://", 8) ||
                        !_wcsnicmp(text.c_str(), L"http://", 7) ||
                        !_wcsnicmp(text.c_str(), L"webcal://", 9) ||
                        !_wcsnicmp(text.c_str(), L"webcals://", 10);
    const bool clean = std::none_of(text.begin(), text.end(),
                                    [](wchar_t c) { return c <= L' '; });
    if (!scheme || !clean || text.size() > 2000) {
        g_info = Tr(L"Copy the iCal link first (https:// or webcal://)",
                    L"Copia primeiro o link iCal (https:// ou webcal://)");
        RedrawPanel();
        return;
    }
    if (!Wh_SetStringValue(kUrlValue, text.c_str())) {
        Wh_Log(L"Calendar: could not save the link");
        g_info =
            Tr(L"Could not save the link", L"Não foi possível guardar o link");
        RedrawPanel();
        return;
    }
    g_url = text;
    g_loaded = true;
    g_body.clear();
    g_events.clear();
    g_have = false;
    g_error.clear();
    g_info.clear();
    Start(true);
    Update(true);
    RedrawPanel();
}

void OnAction(int id) {
    switch (id) {
        case kHitReload:
            g_info.clear();
            Refresh(true);
            RedrawPanel();
            break;
        case kHitPaste:
            Paste();
            break;
        case kHitRemove:
            Wh_DeleteValue(kUrlValue);
            g_url.clear();
            g_body.clear();
            g_events.clear();
            g_have = g_loading = false;
            g_error.clear();
            g_info.clear();
            g_tried = 0;
            Update(true);
            RedrawPanel();
            break;
    }
}

// Opening the panel reads the calendar again when the last read is a few
// minutes old.
void OnOpen() {
    g_info.clear();
    Load();
    if (!g_url.empty() && (!g_tried || GetTickCount64() - g_tried > kOpenMs))
        Start(true);
}

bool Linked() {
    return !g_url.empty();
}

// True when an event read from the calendar takes part of that local day.
bool HasEventOn(int year, int month, int day) {
    if (g_events.empty() || g_settings.hidden[kTileCalendar])
        return false;
    const int64_t target = DaysFromCivil(year, month, day);
    for (const Event& e : g_events) {
        const SYSTEMTIME a = ToLocal(e.start);
        const SYSTEMTIME b = ToLocal(e.end > e.start ? e.end - 1 : e.start);
        if (target >= DaysFromCivil(a.wYear, a.wMonth, a.wDay) &&
            target <= DaysFromCivil(b.wYear, b.wMonth, b.wDay))
            return true;
    }
    return false;
}

bool Wide() {
    return g_wide && !g_settings.hidden[kTileCalendar];
}

}  // namespace cal

// ---- Weather: the city chosen in the mod's settings, from Open-Meteo ----
//
// The city is looked up once (its coordinates are kept in the mod's storage),
// then the weather is read on a thread of its own when the dock starts, when
// the panel opens (after 10 minutes) and at most every 30 minutes on the
// clock's minute tick. Nothing is read while the widget is hidden.
namespace wx {

namespace json = winrt::Windows::Data::Json;

struct Place {
    String query, name;
    double lat = 0, lon = 0;
    bool ok = false;
};
struct Day {
    int64_t day = 0;
    int code = -1;
    double max = 0, min = 0;
};
struct Data {
    double temp = 0;
    int code = -1;
    bool isDay = true;
    std::vector<Day> days;
};

enum WeatherHit { kHitReload = 950 };
constexpr PCWSTR kPlaceValue = L"Weather.place";
constexpr ULONGLONG kRefreshMs = 30 * 60 * 1000, kRetryMs = 5 * 60 * 1000,
                    kOpenMs = 10 * 60 * 1000;
constexpr size_t kMaxBytes = 256u << 10;

Place g_place;  // the city's coordinates, for g_settings.weatherCity
Data g_data;
bool g_have = false, g_loading = false, g_again = false;
String g_error;
SYSTEMTIME g_updated{};
ULONGLONG g_tried = 0;
HANDLE g_thread = nullptr;
std::atomic<HINTERNET> g_request{nullptr};
std::atomic<bool> g_stop{false};

bool Hidden() {
    return g_settings.hidden[kTileWeather];
}

// What the sky is doing, from the WMO code Open-Meteo gives.
enum Kind { Clear, Partly, Cloudy, Fog, Drizzle, Rain, Snow, Storm };
Kind KindOf(int code) {
    if (code <= 1)
        return Clear;
    if (code == 2)
        return Partly;
    if (code == 45 || code == 48)
        return Fog;
    if (code >= 51 && code <= 57)
        return Drizzle;
    if ((code >= 61 && code <= 67) || (code >= 80 && code <= 82))
        return Rain;
    if ((code >= 71 && code <= 77) || code == 85 || code == 86)
        return Snow;
    if (code >= 95)
        return Storm;
    return Cloudy;
}
PCWSTR Describe(int code) {
    switch (code) {
        case 0:
            return Tr(L"Clear sky", L"Céu limpo");
        case 1:
            return Tr(L"Mainly clear", L"Pouco nublado");
        case 2:
            return Tr(L"Partly cloudy", L"Parcialmente nublado");
        case 3:
            return Tr(L"Overcast", L"Nublado");
        case 45:
        case 48:
            return Tr(L"Fog", L"Nevoeiro");
        case 66:
        case 67:
            return Tr(L"Freezing rain", L"Chuva gelada");
        case 80:
        case 81:
        case 82:
            return Tr(L"Showers", L"Aguaceiros");
        case 96:
        case 99:
            return Tr(L"Thunderstorm with hail", L"Trovoada com granizo");
    }
    switch (KindOf(code)) {
        case Drizzle:
            return Tr(L"Drizzle", L"Chuvisco");
        case Rain:
            return Tr(L"Rain", L"Chuva");
        case Snow:
            return Tr(L"Snow", L"Neve");
        case Storm:
            return Tr(L"Thunderstorm", L"Trovoada");
        default:
            return Tr(L"Cloudy", L"Nublado");
    }
}
String Degrees(double value) {
    return std::to_wstring(std::lround(value)) + L"°";
}

// ---- Reading (on its own thread) ----

String Utf8(const std::string& text) {
    String out;
    const int n = MultiByteToWideChar(CP_UTF8, 0, text.data(), int(text.size()),
                                      nullptr, 0);
    if (n > 0) {
        out.resize(n);
        MultiByteToWideChar(CP_UTF8, 0, text.data(), int(text.size()),
                            out.data(), n);
    }
    return out;
}

bool FindPlace(Place& place, String& error) {
    std::string body;
    const String url = String(
                           L"https://geocoding-api.open-meteo.com/v1/"
                           L"search?count=1&format=json&language=") +
                       Tr(L"en", L"pt") + L"&name=" + net::Escape(place.query);
    if (!net::Get(url, WINHTTP_NO_ADDITIONAL_HEADERS, body, error, g_request,
                  g_stop, kMaxBytes, L"Weather"))
        return false;
    try {
        auto root = json::JsonObject::Parse(Utf8(body));
        if (root.HasKey(L"results")) {
            auto results = root.GetNamedArray(L"results");
            if (results.Size()) {
                auto first = results.GetObjectAt(0);
                place.name = first.GetNamedString(L"name", L"").c_str();
                place.lat = first.GetNamedNumber(L"latitude");
                place.lon = first.GetNamedNumber(L"longitude");
                place.ok = !place.name.empty();
            }
        }
    } catch (...) {
        Wh_Log(
            L"Weather: the city search gave an answer that could not be read");
    }
    if (!place.ok)
        error = Tr(L"City not found", L"Cidade não encontrada");
    return place.ok;
}

bool ReadWeather(const Place& place,
                 bool fahrenheit,
                 Data& data,
                 String& error) {
    wchar_t query[256];
    swprintf_s(query, L"latitude=%.4f&longitude=%.4f", place.lat, place.lon);
    std::string body;
    const String url = String(L"https://api.open-meteo.com/v1/forecast?") +
                       query +
                       L"&current=temperature_2m,weather_code,is_day&daily="
                       L"weather_code,temperature_2m_max,temperature_2m_min"
                       L"&timezone=auto&forecast_days=6" +
                       (fahrenheit ? L"&temperature_unit=fahrenheit" : L"");
    if (!net::Get(url, WINHTTP_NO_ADDITIONAL_HEADERS, body, error, g_request,
                  g_stop, kMaxBytes, L"Weather"))
        return false;
    try {
        auto root = json::JsonObject::Parse(Utf8(body));
        auto current = root.GetNamedObject(L"current");
        data.temp = current.GetNamedNumber(L"temperature_2m");
        data.code = int(current.GetNamedNumber(L"weather_code"));
        data.isDay = current.GetNamedNumber(L"is_day", 1) != 0;
        auto daily = root.GetNamedObject(L"daily");
        auto time = daily.GetNamedArray(L"time");
        auto codes = daily.GetNamedArray(L"weather_code");
        auto max = daily.GetNamedArray(L"temperature_2m_max");
        auto min = daily.GetNamedArray(L"temperature_2m_min");
        const uint32_t n =
            std::min({time.Size(), codes.Size(), max.Size(), min.Size()});
        for (uint32_t i = 0; i < n; ++i) {
            const String date = time.GetStringAt(i).c_str();
            int y = 0, m = 0, d = 0;
            if (swscanf_s(date.c_str(), L"%d-%d-%d", &y, &m, &d) != 3)
                continue;
            Day day;
            day.day = cal::DaysFromCivil(y, m, d);
            day.code = int(codes.GetNumberAt(i));
            day.max = max.GetNumberAt(i);
            day.min = min.GetNumberAt(i);
            data.days.push_back(day);
        }
    } catch (...) {
        Wh_Log(L"Weather: the forecast could not be read");
        error = Tr(L"The forecast could not be read",
                   L"Não foi possível ler a previsão");
        return false;
    }
    return true;
}

struct Job {
    Place place;
    bool fahrenheit = false;
};
struct Result {
    Place place;
    Data data;
    String error;
    bool ok = false;
};
void Done(Result& result);

DWORD WINAPI Fetch(void* param) {
    std::unique_ptr<Job> job(static_cast<Job*>(param));
    const HRESULT hr = RoInitialize(RO_INIT_MULTITHREADED);
    auto result = std::make_shared<Result>();
    result->place = job->place;
    result->ok =
        (result->place.ok || FindPlace(result->place, result->error)) &&
        ReadWeather(result->place, job->fahrenheit, result->data,
                    result->error);
    if (SUCCEEDED(hr))
        RoUninitialize();
    if (!g_stop)
        ReturnResult([result] { Done(*result); });
    return 0;
}

void Start() {
    if (g_thread) {
        if (WaitForSingleObject(g_thread, 0) != WAIT_OBJECT_0) {
            g_again = true;
            return;
        }
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_settings.weatherCity.empty() || g_stop)
        return;
    auto job = std::make_unique<Job>();
    job->place = g_place;
    job->place.query = g_settings.weatherCity;
    job->fahrenheit = g_settings.fahrenheit;
    g_tried = GetTickCount64();
    g_loading = true;
    g_thread = CreateThread(nullptr, 0, Fetch, job.get(), 0, nullptr);
    if (!g_thread) {
        Wh_Log(L"Weather: CreateThread failed (%lu)", GetLastError());
        g_loading = false;
        return;
    }
    job.release();
}

// The city's coordinates from the last search: city, name, latitude and
// longitude, split by U+001F (portable Windhawk keeps its storage in an INI
// file, which can't hold line breaks). 0.0.1 split them by line breaks: still
// read, so a place kept then isn't looked up again.
constexpr wchar_t kPlaceSep = L'\x1f';
void LoadPlace() {
    wchar_t buffer[1024] = L"";
    Wh_GetStringValue(kPlaceValue, buffer, ARRAYSIZE(buffer));
    auto parts = cal::Split(buffer, kPlaceSep);
    if (parts.size() != 4)
        parts = cal::Split(buffer, L'\n');
    g_place = {};
    if (parts.size() == 4 && parts[0] == g_settings.weatherCity &&
        !parts[1].empty()) {
        g_place.query = parts[0];
        g_place.name = parts[1];
        g_place.lat = _wtof(parts[2].c_str());
        g_place.lon = _wtof(parts[3].c_str());
        g_place.ok = true;
    }
}
void SavePlace() {
    wchar_t lat[32], lon[32];
    swprintf_s(lat, L"%.5f", g_place.lat);
    swprintf_s(lon, L"%.5f", g_place.lon);
    std::wstring text = g_place.query + kPlaceSep + g_place.name + kPlaceSep +
                        lat + kPlaceSep + lon;
    if (!Wh_SetStringValue(kPlaceValue, text.c_str()))
        Wh_Log(L"Weather: could not keep the city's coordinates");
}

void Done(Result& result) {
    if (g_thread && WaitForSingleObject(g_thread, 1000) == WAIT_OBJECT_0) {
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    g_loading = false;
    if (result.place.query == g_settings.weatherCity) {
        if (result.place.ok && !g_place.ok) {
            g_place = result.place;
            SavePlace();
        }
        if (result.ok) {
            g_data = std::move(result.data);
            g_have = true;
            g_error.clear();
            GetLocalTime(&g_updated);
        } else
            g_error = result.error;
        if (!Hidden())
            Redraw();
    }
    if (g_panel == PanelKind::Weather)
        RedrawPanel();
    if (g_again) {
        g_again = false;
        Start();
    }
}

void Refresh(bool force) {
    if (Hidden() || g_settings.weatherCity.empty())
        return;
    const ULONGLONG now = GetTickCount64();
    if (!force && g_tried &&
        now - g_tried < (g_error.empty() ? kRefreshMs : kRetryMs))
        return;
    Start();
}

// After the settings change: a new city (or unit) starts again from nothing.
String g_lastCity;
bool g_lastFahrenheit = false;
void OnSettings() {
    g_stop = false;
    if (g_settings.weatherCity != g_lastCity ||
        g_settings.fahrenheit != g_lastFahrenheit) {
        g_lastCity = g_settings.weatherCity;
        g_lastFahrenheit = g_settings.fahrenheit;
        LoadPlace();
        g_data = {};
        g_have = false;
        g_error.clear();
        g_tried = 0;
    }
    Refresh(false);
}
void OnMinute() {
    Refresh(false);
}
void OnOpen() {
    if (!g_tried || GetTickCount64() - g_tried > kOpenMs)
        Refresh(true);
}

void Stop() {
    g_stop = true;
    if (HINTERNET request = g_request.exchange(nullptr))
        WinHttpCloseHandle(request);
    if (g_thread) {
        if (WaitForSingleObject(g_thread, 4000) != WAIT_OBJECT_0)
            Wh_Log(L"Weather: the read is still finishing");
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
}

// ---- Drawing ----

const D2D1_COLOR_F kSun = Rgba(255, 200, 40), kRain = Rgba(90, 200, 250),
                   kBolt = Rgba(255, 214, 10);

void Circle(float x, float y, float r, const D2D1_COLOR_F& colour) {
    g_brush->SetColor(colour);
    g_rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x, y), r, r), g_brush);
}
void Sun(float x, float y, float r) {
    g_brush->SetColor(kSun);
    for (int i = 0; i < 8; ++i) {
        const float a = i * 3.14159265f / 4, c = std::cos(a), s = std::sin(a);
        g_rt->DrawLine(D2D1::Point2F(x + c * r * 1.4f, y + s * r * 1.4f),
                       D2D1::Point2F(x + c * r * 1.8f, y + s * r * 1.8f),
                       g_brush, std::fmax(1.0f, r * .22f), g_round);
    }
    Circle(x, y, r, kSun);
}
void Moon(float x, float y, float r) {
    winrt::com_ptr<ID2D1EllipseGeometry> whole, bite;
    winrt::com_ptr<ID2D1PathGeometry> path;
    winrt::com_ptr<ID2D1GeometrySink> sink;
    if (FAILED(g_d2d->CreateEllipseGeometry(
            D2D1::Ellipse(D2D1::Point2F(x, y), r, r), whole.put())) ||
        FAILED(g_d2d->CreateEllipseGeometry(
            D2D1::Ellipse(D2D1::Point2F(x + r * .55f, y - r * .4f), r * .85f,
                          r * .85f),
            bite.put())) ||
        FAILED(g_d2d->CreatePathGeometry(path.put())) ||
        FAILED(path->Open(sink.put())) ||
        FAILED(whole->CombineWithGeometry(bite.get(), D2D1_COMBINE_MODE_EXCLUDE,
                                          nullptr, sink.get())) ||
        FAILED(sink->Close())) {
        Circle(x, y, r, Rgba(245, 230, 170));
        return;
    }
    g_brush->SetColor(Rgba(245, 230, 170));
    g_rt->FillGeometry(path.get(), g_brush);
}
// A cloud w wide, centred on (x, y).
void Cloud(float x, float y, float w, const D2D1_COLOR_F& colour) {
    y -= w * .03f;
    FillRounded(
        D2D1::RectF(x - w * .46f, y - w * .02f, x + w * .46f, y + w * .22f),
        w * .12f, colour);
    Circle(x - w * .21f, y + w * .02f, w * .2f, colour);
    Circle(x + w * .05f, y - w * .08f, w * .27f, colour);
    Circle(x + w * .3f, y + w * .04f, w * .17f, colour);
}
bool LightTheme() {
    return kFg.r + kFg.g + kFg.b < 1.5f;
}
// The sky for a code in a box of side size, centred on (x, y).
void Icon(int code,
          bool day,
          float x,
          float y,
          float size,
          bool onColour = false) {
    const D2D1_COLOR_F white =
        !onColour && LightTheme() ? Rgba(200, 210, 224) : Rgba(242, 246, 252);
    const D2D1_COLOR_F grey =
        !onColour && LightTheme() ? Rgba(160, 172, 190) : Rgba(205, 214, 228);
    switch (const Kind kind = KindOf(code)) {
        case Clear:
            if (day)
                Sun(x, y, size * .24f);
            else
                Moon(x, y, size * .32f);
            return;
        case Partly:
            if (day)
                Sun(x + size * .16f, y - size * .14f, size * .18f);
            else
                Moon(x + size * .16f, y - size * .14f, size * .22f);
            Cloud(x - size * .06f, y + size * .12f, size * .72f, white);
            return;
        case Cloudy:
            Cloud(x + size * .12f, y - size * .1f, size * .55f, grey);
            Cloud(x - size * .04f, y + size * .08f, size * .8f, white);
            return;
        case Fog:
            Cloud(x, y - size * .12f, size * .72f, white);
            for (float dy : {.2f, .33f})
                FillRounded(
                    D2D1::RectF(x - size * .36f, y + size * (dy - .03f),
                                x + size * .36f, y + size * (dy + .03f)),
                    size * .03f, grey);
            return;
        default: {
            Cloud(x, y - size * .14f, size * .76f,
                  kind == Storm ? grey : white);
            const float top = y + size * .14f;
            g_brush->SetColor(kind == Snow ? white : kRain);
            for (int i = -1; i <= 1; ++i) {
                const float lx = x + i * size * .2f;
                if (kind == Snow)
                    Circle(lx, top + size * .1f, size * .05f, white);
                else if (kind == Drizzle)
                    Circle(lx, top + size * .1f, size * .035f, kRain);
                else if (kind == Rain)
                    g_rt->DrawLine(
                        D2D1::Point2F(lx + size * .05f, top),
                        D2D1::Point2F(lx - size * .03f, top + size * .2f),
                        g_brush, std::fmax(1.0f, size * .06f), g_round);
            }
            if (kind == Storm) {
                winrt::com_ptr<ID2D1PathGeometry> bolt;
                winrt::com_ptr<ID2D1GeometrySink> sink;
                if (SUCCEEDED(g_d2d->CreatePathGeometry(bolt.put())) &&
                    SUCCEEDED(bolt->Open(sink.put()))) {
                    auto p = [&](float u, float v) {
                        return D2D1::Point2F(x + u * size, top + v * size);
                    };
                    sink->BeginFigure(p(.04f, -.04f), D2D1_FIGURE_BEGIN_FILLED);
                    const D2D1_POINT_2F points[] = {
                        p(-.1f, .16f), p(0, .16f),    p(-.06f, .32f),
                        p(.12f, .08f), p(.02f, .08f), p(.08f, -.04f)};
                    sink->AddLines(points, ARRAYSIZE(points));
                    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                    if (SUCCEEDED(sink->Close())) {
                        g_brush->SetColor(kBolt);
                        g_rt->FillGeometry(bolt.get(), g_brush);
                    }
                }
            }
        }
    }
}

String PlaceName() {
    return g_place.ok ? g_place.name : g_settings.weatherCity;
}

// The sky behind the tile (the "Sky background" setting): a gradient for day,
// night and clouds.
void Sky(const D2D1_RECT_F& r, bool have) {
    const Kind kind = have ? KindOf(g_data.code) : Cloudy;
    const bool night = have && !g_data.isDay;
    D2D1_COLOR_F top, bottom;
    switch (kind) {
        case Clear:
        case Partly:
            if (night) {
                top = Rgba(12, 22, 48);
                bottom = Rgba(44, 60, 100);
            } else {
                top = Rgba(36, 118, 214);
                bottom = Rgba(108, 170, 236);
            }
            break;
        case Storm:
            top = Rgba(38, 43, 56);
            bottom = Rgba(76, 85, 104);
            break;
        case Drizzle:
        case Rain:
            if (night) {
                top = Rgba(24, 30, 42);
                bottom = Rgba(52, 62, 80);
            } else {
                top = Rgba(68, 82, 100);
                bottom = Rgba(112, 128, 148);
            }
            break;
        default:
            if (night) {
                top = Rgba(28, 36, 50);
                bottom = Rgba(58, 69, 88);
            } else {
                top = Rgba(96, 116, 140);
                bottom = Rgba(146, 162, 182);
            }
    }
    const float radius = Geo().tileRadius;
    winrt::com_ptr<ID2D1GradientStopCollection> stops;
    winrt::com_ptr<ID2D1LinearGradientBrush> brush;
    const D2D1_GRADIENT_STOP points[] = {{0, top}, {1, bottom}};
    if (SUCCEEDED(g_rt->CreateGradientStopCollection(points, 2, stops.put())) &&
        SUCCEEDED(g_rt->CreateLinearGradientBrush(
            D2D1::LinearGradientBrushProperties(
                D2D1::Point2F(r.left, r.top), D2D1::Point2F(r.left, r.bottom)),
            stops.get(), brush.put()))) {
        g_rt->FillRoundedRectangle(D2D1::RoundedRect(r, radius, radius),
                                   brush.get());
    } else
        FillRounded(r, radius, bottom);
    if (g_hoverTile == kTileWeather)
        FillRounded(r, radius, Alpha(Rgba(255, 255, 255), .08f));
}

// The range's colour at t (0 = today's low, 1 = the high): cool to warm, dark
// blue, light blue, yellow, orange and red.
D2D1_COLOR_F RangeColour(float t) {
    const D2D1_COLOR_F stops[] = {Rgba(30, 90, 230), Rgba(94, 177, 255),
                                  Rgba(255, 214, 10), Rgba(255, 149, 0),
                                  Rgba(255, 69, 58)};
    const float f = std::clamp(t, 0.f, 1.f) * (std::size(stops) - 1);
    const int i = std::min(int(f), int(std::size(stops)) - 2);
    const float k = f - i;
    const auto &a = stops[i], &b = stops[i + 1];
    return D2D1::ColorF(a.r + (b.r - a.r) * k, a.g + (b.g - a.g) * k,
                        a.b + (b.b - a.b) * k, 1);
}

// The dot that marks the temperature now on the range: white, in a thin ring
// of the range's colour there, so the end of the range shows whether it is at
// the high yet.
void RangeDot(D2D1_POINT_2F at, float radius, float t) {
    const auto dot = D2D1::Ellipse(at, radius, radius);
    g_brush->SetColor(Rgba(255, 255, 255));
    g_rt->FillEllipse(dot, g_brush);
    g_brush->SetColor(RangeColour(t));
    g_rt->DrawEllipse(dot, g_brush, std::fmax(1.0f, radius * .4f));
}

// Today's range as a gauge open at the bottom (270°): from the low on the left
// to the high on the right, coloured cool to warm up to `at` (the temperature
// now), with a dot there, and grey after it.
void Gauge(float cx, float cy, float radius, float thick, float at, bool sky) {
    constexpr float kPi = 3.14159265f, kFrom = .75f * kPi, kSweep = 1.5f * kPi;
    constexpr int kSteps = 54;  // short pieces, each in its own colour
                                // (Direct2D has no conic gradient)
    auto colourAt = [](float t) { return RangeColour(t); };
    auto point = [&](float t) {
        const float angle = kFrom + kSweep * t;
        return D2D1::Point2F(cx + radius * std::cos(angle),
                             cy + radius * std::sin(angle));
    };
    const int lit = std::lround(std::clamp(at, 0.f, 1.f) * kSteps);
    // The grey rest as one arc: its colour is see-through, so pieces would show
    // where they overlap.
    if (lit < kSteps) {
        winrt::com_ptr<ID2D1PathGeometry> rest;
        winrt::com_ptr<ID2D1GeometrySink> sink;
        const float from = float(lit) / kSteps;
        if (SUCCEEDED(g_d2d->CreatePathGeometry(rest.put())) &&
            SUCCEEDED(rest->Open(sink.put()))) {
            sink->BeginFigure(point(from), D2D1_FIGURE_BEGIN_HOLLOW);
            sink->AddArc(D2D1::ArcSegment(point(1), D2D1::SizeF(radius, radius),
                                          0, D2D1_SWEEP_DIRECTION_CLOCKWISE,
                                          kSweep * (1 - from) > kPi
                                              ? D2D1_ARC_SIZE_LARGE
                                              : D2D1_ARC_SIZE_SMALL));
            sink->EndFigure(D2D1_FIGURE_END_OPEN);
            if (SUCCEEDED(sink->Close())) {
                g_brush->SetColor(sky ? Alpha(Rgba(255, 255, 255), .28f)
                                      : kTrack);
                g_rt->DrawGeometry(rest.get(), g_brush, thick, g_round);
            }
        }
    }
    for (int i = 0; i < lit; ++i) {
        g_brush->SetColor(colourAt((i + .5f) / kSteps));
        g_rt->DrawLine(point(float(i) / kSteps), point(float(i + 1) / kSteps),
                       g_brush, thick, g_round);
    }
    const float t = std::clamp(at, 0.f, 1.f);
    RangeDot(point(t), thick * .95f, t);
}

// Today's range on a rounded square inside the tile, like the volume and
// battery buttons' outline, and open at the bottom like the round gauge: it
// starts left of the number (which sits in the gap, where the line would pass)
// and goes clockwise up, across and down to the right of it. Coloured cool to
// warm up to `at`, with a dot there, and grey after it.
void SquareGauge(const D2D1_RECT_F& box,
                 float radius,
                 float thick,
                 float gap,  // half the opening at the bottom centre
                 float at,
                 bool sky) {
    constexpr int kSteps = 240;
    const float side = box.right - box.left;
    const auto ticks =
        RingTicks(side, box.bottom - box.top, 0, radius, 0, kSteps);
    if (ticks.empty())
        return;
    // RingTicks starts at the top centre, so the bottom centre is halfway.
    const float rr = std::fmin(radius, side / 2);
    const float total = 4 * (side - 2 * rr) + 2 * 3.14159265f * rr;
    const int skip =
        std::clamp(int(std::ceil(gap / total * kSteps)), 0, kSteps / 2 - 1);
    const int first = kSteps / 2 + skip, count = kSteps - 2 * skip;
    auto point = [&](int i) {
        const auto p = ticks[(first + i) % kSteps].from;
        return D2D1::Point2F(box.left + p.x, box.top + p.y);
    };
    const float t = std::clamp(at, 0.f, 1.f);
    const int lit = std::lround(t * count);
    // The grey rest as one path: its colour is see-through, so pieces would
    // show where they overlap.
    if (lit < count) {
        winrt::com_ptr<ID2D1PathGeometry> rest;
        winrt::com_ptr<ID2D1GeometrySink> sink;
        if (SUCCEEDED(g_d2d->CreatePathGeometry(rest.put())) &&
            SUCCEEDED(rest->Open(sink.put()))) {
            sink->BeginFigure(point(lit), D2D1_FIGURE_BEGIN_HOLLOW);
            for (int i = lit + 1; i <= count; ++i)
                sink->AddLine(point(i));
            sink->EndFigure(D2D1_FIGURE_END_OPEN);
            if (SUCCEEDED(sink->Close())) {
                g_brush->SetColor(sky ? Alpha(Rgba(255, 255, 255), .28f)
                                      : kTrack);
                g_rt->DrawGeometry(rest.get(), g_brush, thick, g_round);
            }
        }
    }
    for (int i = 0; i < lit; ++i) {
        g_brush->SetColor(RangeColour((i + .5f) / count));
        g_rt->DrawLine(point(i), point(i + 1), g_brush, thick, g_round);
    }
    RangeDot(point(lit), std::fmax(2.5f * Geo().scale, thick * 1.7f), t);
}

// Two formats, each with or without the sky behind it:
// Mini (square, like the music's): the gauge of today's range with the icon and
// the temperature inside. Large: the city over a big temperature on the left;
// the icon and today's low, a cool-to-warm bar and the high on the right.
void DrawTile(const D2D1_RECT_F& r) {
    const float h = r.bottom - r.top, w = r.right - r.left;
    const bool have = g_have && g_data.code >= 0;
    const bool sky = g_settings.weatherBackground;
    if (sky)
        Sky(r, have);
    const D2D1_COLOR_F ink = sky ? Rgba(255, 255, 255) : kFg;
    const D2D1_COLOR_F soft = sky ? Alpha(Rgba(255, 255, 255), .78f) : kDim;
    const int code = have ? g_data.code : 3;
    const bool day = !have || g_data.isDay;
    const String temp = have ? Degrees(g_data.temp) : L"--°";
    const String place = g_settings.weatherCity.empty()
                             ? String(Tr(L"Choose a city", L"Escolhe a cidade"))
                             : PlaceName();
    const bool range = have && !g_data.days.empty() &&
                       g_data.days[0].max - g_data.days[0].min >= 1;
    const float at =
        range ? float(std::clamp((g_data.temp - g_data.days[0].min) /
                                     (g_data.days[0].max - g_data.days[0].min),
                                 0.0, 1.0))
              : 0;
    const float thick = std::fmax(2.0f, h * .065f);
    if (g_settings.weatherFormat == Settings::WeatherMini) {
        // Square: a rounded square inside the tile (as wide as the round
        // gauge), open at the bottom where the number sits; the icon in the
        // middle of what is left above it.
        if (range && g_settings.weatherSquare) {
            const float side = h * .74f, cx = r.left + w / 2;
            const D2D1_RECT_F box{cx - side / 2, r.top + (h - side) / 2,
                                  cx + side / 2, r.top + (h + side) / 2};
            Text degrees;
            MakeText(degrees, temp, std::round(h * .19f), 600,
                     std::fmax(1.0f, side * .8f), kTabular);
            // As thin as the volume button's outline.
            const float line = std::max(1.0f, 1.7f * Geo().scale);
            SquareGauge(box, side * .24f, line,
                        degrees.width / 2 + thick * 1.2f, at, sky);
            Icon(code, day, cx, box.top + (side - h * .11f) / 2, h * .3f, sky);
            PaintText(degrees, cx - degrees.width / 2,
                      InLine(box.bottom - h * .11f, h * .22f, degrees), ink);
            return;
        }
        // Without today's range, the icon and the number alone (the first
        // Mini).
        if (!range) {
            Icon(code, day, r.left + w / 2, r.top + h * .36f, h * .5f, sky);
            Text degrees;
            MakeText(degrees, temp, std::round(h * .27f), 600,
                     std::fmax(1.0f, w - h * .1f), kTabular);
            PaintText(degrees, r.left + (w - degrees.width) / 2,
                      InLine(r.top + h * .6f, h * .32f, degrees), ink);
            return;
        }
        // The gauge round the inside of the tile; inside, the icon and the
        // number. The arc is open at the bottom, so it reaches only
        // radius·sin 45° under its centre: the centre goes down by half the
        // difference, so the arc sits in the middle of the tile.
        const float radius = h * .37f, cx = r.left + w / 2,
                    cy = r.top + h * .5f + radius * (1 - .7071f) / 2;
        Gauge(cx, cy, radius, thick, at, sky);
        Icon(code, day, cx, cy - h * .05f, h * .3f, sky);
        Text degrees;
        MakeText(degrees, temp, std::round(h * .19f), 600,
                 std::fmax(1.0f, radius * 1.6f), kTabular);
        PaintText(degrees, cx - degrees.width / 2,
                  InLine(cy + h * .13f, h * .22f, degrees), ink);
        return;
    }
    // Large (after a reference picture, 23 Dec 2026): the city over a big thin
    // temperature on the left; the icon at the top right and, under it, today's
    // low, a cool-to-warm bar and the high.
    const float pad = h * .2f, right = r.right - pad;
    const float iconSize = h * .38f;
    Icon(code, day, right - iconSize / 2, r.top + h * .3f, iconSize, sky);
    float column = iconSize;
    if (range) {
        Text low, high;
        MakeText(low, Degrees(g_data.days[0].min), std::round(h * .16f), 600, 0,
                 kTabular);
        MakeText(high, Degrees(g_data.days[0].max), std::round(h * .16f), 600,
                 0, kTabular);
        const float mid = r.top + h * .74f,
                    line = std::fmax(2.0f, std::round(h * .06f)),
                    barW = std::round(h * .5f);
        const float gapX = h * .08f, hx = right - high.width,
                    bl = hx - gapX - barW, lx = bl - gapX - low.width;
        PaintText(high, hx, InLine(mid - h * .13f, h * .26f, high), ink);
        PaintText(low, lx, InLine(mid - h * .13f, h * .26f, low), ink);
        const D2D1_RECT_F bar{bl, mid - line / 2, bl + barW, mid + line / 2};
        winrt::com_ptr<ID2D1GradientStopCollection> stops;
        winrt::com_ptr<ID2D1LinearGradientBrush> warm;
        const D2D1_GRADIENT_STOP points[] = {{0, RangeColour(0)},
                                             {.25f, RangeColour(.25f)},
                                             {.5f, RangeColour(.5f)},
                                             {.75f, RangeColour(.75f)},
                                             {1, RangeColour(1)}};
        if (SUCCEEDED(
                g_rt->CreateGradientStopCollection(points, 5, stops.put())) &&
            SUCCEEDED(g_rt->CreateLinearGradientBrush(
                D2D1::LinearGradientBrushProperties(
                    D2D1::Point2F(bar.left, mid),
                    D2D1::Point2F(bar.right, mid)),
                stops.get(), warm.put()))) {
            g_rt->FillRoundedRectangle(
                D2D1::RoundedRect(bar, line / 2, line / 2), warm.get());
        } else
            FillRounded(bar, line / 2, soft);
        column = std::fmax(column, right - lx);
    }
    const float x = r.left + pad,
                maxW = std::fmax(1.0f, right - column - h * .12f - x);
    Text city, degrees;
    MakeText(city, place, std::round(h * .19f), 500, maxW);
    MakeText(degrees, temp, std::round(h * .46f), 300, maxW, kTabular);
    PaintText(city, x, InLine(r.top + h * .08f, h * .3f, city), ink);
    PaintText(degrees, x, InLine(r.top + h * .36f, h * .58f, degrees), ink);
}

// The panel: now, and the coming days.
float PaintPanel(bool draw, float left, float top, float width) {
    const float s = Geo().scale;
    const float x = left + 16 * s, w = width - 32 * s;
    float y = top + 16 * s;
    auto label = [&](const String& text, float l, float t, float maxW,
                     float lineH, float px, const D2D1_COLOR_F& colour,
                     int weight = 400, bool right = false) {
        if (!draw)
            return;
        Text layout;
        MakeText(layout, text, px * s, weight, std::fmax(1.0f, maxW), kTabular);
        PaintText(layout, right ? l + maxW - layout.width : l,
                  InLine(t, lineH, layout), colour);
    };
    const bool city = !g_settings.weatherCity.empty();
    label(city ? PlaceName() : String(Tr(L"Weather", L"Tempo")), x + 2 * s, y,
          w - 44 * s, 22 * s, 15, kFg, 600);
    String sub;
    if (!g_error.empty())
        sub = g_error;
    else if (g_loading)
        sub = Tr(L"Updating…", L"A atualizar…");
    else if (g_have) {
        std::wstring period;
        sub = String(Tr(L"Updated at ", L"Atualizado às ")) +
              HourMinute(g_updated, &period);
        if (!period.empty())
            sub += L" " + period;
    }
    label(sub, x + 2 * s, y + 22 * s, w - 44 * s, 18 * s, 11.5f,
          g_error.empty() ? kDim : Rgba(255, 105, 97));
    if (city && draw) {
        auto rect = D2D1::RectF(x + w - 30 * s, y + 5 * s, x + w, y + 35 * s);
        AddHit(rect, kHitReload);
        FillRounded(rect, 15 * s,
                    g_panelHover == kHitReload ? Alpha(kFg, .13f) : kInput);
        cal::Symbol(0xE72C, x + w - 15 * s, y + 20 * s, 14 * s,
                    g_loading ? kDim : kFg);
    }
    y += 52 * s;
    if (!city || !g_have) {
        Text help;
        MakeText(
            help,
            !city ? Tr(L"Type your city in the mod's settings in Windhawk: "
                       L"Weather › City.",
                       L"Escreve a tua cidade nas definições do mod no "
                       L"Windhawk: Tempo › Cidade.")
            : g_loading
                ? Tr(L"Reading the weather…", L"A ler o tempo…")
                : Tr(L"No weather yet. Try again with the round button.",
                     L"Ainda sem tempo. Tenta de novo com o botão redondo."),
            12 * s, 400, w - 32 * s, kWrap | kCentered);
        const float cardH = help.height + 36 * s;
        if (draw) {
            FillRounded({x, y, x + w, y + cardH}, 14 * s, kInput);
            PaintText(help, x + 16 * s, y + 18 * s, kDim);
        }
        return y + cardH + 16 * s - top;
    }
    // Now: the icon, the temperature, the sky in words, today's high and low.
    const float nowH = 84 * s;
    if (draw) {
        FillRounded({x, y, x + w, y + nowH}, 14 * s, kInput);
        Icon(g_data.code, g_data.isDay, x + 44 * s, y + nowH / 2, 58 * s);
        Text degrees;
        MakeText(degrees, Degrees(g_data.temp), 34 * s, 300, 0, kTabular);
        PaintText(degrees, x + 84 * s, InLine(y, nowH, degrees), kFg);
        const float tx = x + 92 * s + degrees.width, tw = x + w - 14 * s - tx;
        label(Describe(g_data.code), tx, y + 20 * s, tw, 22 * s, 12.5f, kFg,
              600);
        if (!g_data.days.empty()) {
            label(String(Tr(L"High ", L"Máx. ")) + Degrees(g_data.days[0].max) +
                      L" · " + Tr(L"Low ", L"Mín. ") +
                      Degrees(g_data.days[0].min),
                  tx, y + 42 * s, tw, 20 * s, 11.5f, kDim);
        }
    }
    y += nowH + 10 * s;
    if (g_data.days.empty())
        return y + 6 * s - top;
    label(Tr(L"Next days", L"Próximos dias"), x + 2 * s, y, w, 20 * s, 12, kDim,
          600);
    y += 26 * s;
    const float rowH = 40 * s;
    const float cardH = rowH * g_data.days.size();
    if (draw)
        FillRounded({x, y, x + w, y + cardH}, 14 * s, kInput);
    SYSTEMTIME now;
    GetLocalTime(&now);
    const int64_t today = cal::DaysFromCivil(now.wYear, now.wMonth, now.wDay);
    for (size_t i = 0; i < g_data.days.size(); ++i) {
        const Day& d = g_data.days[i];
        const float ry = y + i * rowH;
        if (i && draw)
            FillRounded(
                {x + 12 * s, ry, x + w - 12 * s, ry + std::fmax(1.0f, s)}, 0,
                Alpha(kFg, .07f));
        String name;
        if (d.day == today)
            name = Tr(L"Today", L"Hoje");
        else if (d.day == today + 1)
            name = Tr(L"Tomorrow", L"Amanhã");
        else {
            int yy, mm, dd;
            cal::CivilFromDays(d.day, yy, mm, dd);
            SYSTEMTIME st{};
            st.wYear = WORD(yy);
            st.wMonth = WORD(mm);
            st.wDay = WORD(dd);
            WCHAR weekday[32] = L"";
            GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, L"dddd", weekday,
                            ARRAYSIZE(weekday), nullptr);
            name = weekday;
            if (!name.empty())
                name[0] = towupper(name[0]);
        }
        label(name, x + 14 * s, ry, w * .45f, rowH, 12.5f, kFg,
              d.day == today ? 600 : 400);
        if (draw)
            Icon(d.code, true, x + w * .55f, ry + rowH / 2, 24 * s);
        label(Degrees(d.min), x + w - 96 * s, ry, 40 * s, rowH, 12, kDim, 400,
              true);
        label(Degrees(d.max), x + w - 52 * s, ry, 38 * s, rowH, 12, kFg, 600,
              true);
    }
    y += cardH;
    return y + 16 * s - top;
}

void OnAction(int id) {
    if (id == kHitReload) {
        Refresh(true);
        RedrawPanel();
    }
}

}  // namespace wx

void ScheduleTick();
void Reveal();

// ---- Timer: a countdown on the dock ----
//
// One timer of the dock's window for the end (no polling); the tile and the
// panel count down on the clock's second tick only while they are seen. The
// end is put half a second off the tick, so each tick shows the next second.
namespace tmr {

constexpr UINT_PTR kTimerEnd = 30, kTimerBlink = 32;
enum TimerHit {
    kHitStart = 1000,
    kHitStop,
    kHitMinus,
    kHitPlus,
    kHitPreset = 1010  // + index in kPresets
};
constexpr int kPresets[] = {1, 3, 5, 10, 15, 25, 45, 60};  // minutes
constexpr PCWSTR kValue = L"Timer.v1";  // the last length, in minutes
constexpr int64_t kMinute = 60 * 1000, kMaxMs = 24 * 60 * kMinute - kMinute;

enum State { Idle, Running, Paused, Done };
State g_state = Idle;
int64_t g_total = 5 * kMinute;  // what a new countdown counts down
int64_t g_span = 0;             // the length of the one going on (the ring)
int64_t g_left = 0;             // left while paused
ULONGLONG g_end = 0;            // GetTickCount64 at the end, while running
ULONGLONG g_rangAt = 0;         // when it rang
bool g_blinkOn = false;         // the alarm's blink: lit now
bool g_loaded = false;

void Load() {
    if (g_loaded)
        return;
    g_loaded = true;
    int minutes = 0;
    if (Wh_GetBinaryValue(kValue, &minutes, sizeof(minutes)) ==
            sizeof(minutes) &&
        minutes >= 1 && minutes * kMinute <= kMaxMs)
        g_total = minutes * kMinute;
}
void SaveTotal() {
    const int minutes = int(g_total / kMinute);
    if (!Wh_SetBinaryValue(kValue, &minutes, sizeof(minutes)))
        Wh_Log(L"Timer: could not keep the length");
}

bool Ticking() {
    return g_state == Running;
}
int64_t Left() {
    switch (g_state) {
        case Running: {
            const ULONGLONG now = GetTickCount64();
            return g_end > now ? int64_t(g_end - now) : 0;
        }
        case Paused:
            return g_left;
        case Done:
            return 0;
        default:
            return g_total;
    }
}

// 4:05, 12:00 or 1:02:03, rounded up to the second.
String Clock(int64_t ms) {
    const int64_t all = (ms + 999) / 1000;
    WCHAR text[32];
    if (all >= 3600)
        swprintf_s(text, L"%d:%02d:%02d", int(all / 3600), int(all / 60 % 60),
                   int(all % 60));
    else
        swprintf_s(text, L"%d:%02d", int(all / 60), int(all % 60));
    return text;
}
String Minutes(int64_t ms) {
    const int m = int(ms / kMinute);
    return m >= 60 && m % 60 == 0 ? std::to_wstring(m / 60) + L" h"
                                  : std::to_wstring(m) + L" min";
}

void Arm() {
    HWND wnd = g_wnd.load();
    if (!wnd)
        return;
    if (g_state != Running) {
        KillTimer(wnd, kTimerEnd);
        return;
    }
    const int64_t ms = Left();
    if (!SetTimer(wnd, kTimerEnd, UINT(std::min<int64_t>(ms, 0x7FFFFFFF)) + 1,
                  nullptr))
        Wh_Log(L"Timer: SetTimer failed (%lu)", GetLastError());
}

void Changed() {
    RedrawTiles(false, false, false, false, true);
    if (g_panel == PanelKind::Timer)
        RedrawPanel();
    ScheduleTick();
}

// Counts ms down from now. The clock ticks just after each second: the end
// lands half a second away from it (at most half a second more or less).
void Start(int64_t ms, bool fresh) {
    SYSTEMTIME st;
    GetLocalTime(&st);
    const int64_t phase = (st.wMilliseconds + ms) % 1000;
    int64_t shift = (515 - phase + 1000) % 1000;
    if (shift > 500)
        shift -= 1000;
    ms = std::max<int64_t>(1000, ms + shift);
    if (fresh)
        g_span = ms;
    g_end = GetTickCount64() + ms;
    g_state = Running;
    Arm();
    Changed();
}
void Pause() {
    g_left = Left();
    g_state = Paused;
    Arm();
    Changed();
}
bool Ringing() {
    return g_state == Done;
}
void Stop() {
    const bool rang = g_state == Done;
    g_state = Idle;
    g_blinkOn = false;
    Arm();
    Changed();
    // The dock was kept up for the alarm: it may go again.
    HWND wnd = g_wnd.load();
    if (rang && wnd) {
        KillTimer(wnd, kTimerBlink);
        if (g_settings.autoHide && !CursorOverDock())
            SetTimer(wnd, kTimerHide, kHideDelayMs, nullptr);
    }
}
// Its widget was hidden: whatever it was doing stops, quietly.
void Cancel() {
    if (g_state != Idle)
        Stop();
}
// A click on the tile while it rings: back to the start.
bool Dismiss() {
    if (g_state != Done)
        return false;
    Stop();
    return true;
}

// While it rings the tile pulses (every 0.7 s), for at most ten minutes
// (then it stays lit until it is clicked).
void OnBlink() {
    HWND wnd = g_wnd.load();
    if (g_state != Done || GetTickCount64() - g_rangAt > 10 * kMinute) {
        if (wnd)
            KillTimer(wnd, kTimerBlink);
        g_blinkOn = g_state == Done;
    } else
        g_blinkOn = !g_blinkOn;
    RedrawTiles(false, false, false, false, true);
}

void OnEnd() {
    HWND wnd = g_wnd.load();
    if (wnd)
        KillTimer(wnd, kTimerEnd);
    if (g_state != Running)
        return;
    if (Left() > 0) {  // woke up early
        Arm();
        return;
    }
    g_state = Done;
    g_rangAt = GetTickCount64();
    g_blinkOn = true;
    Wh_Log(L"Timer: done");
    MessageBeep(MB_ICONASTERISK);
    // A hidden dock comes up and stays until the alarm is clicked away
    // (OnHideTimer); the tile blinks meanwhile.
    if (wnd && !g_settings.hidden[kTileTimer]) {
        if (g_settings.autoHide)
            Reveal();
        SetTimer(wnd, kTimerBlink, 700, nullptr);
    }
    Changed();
}

void Adjust(int64_t delta) {
    switch (g_state) {
        case Running: {
            const int64_t left = std::clamp<int64_t>(Left() + delta, 1000, kMaxMs);
            g_end = GetTickCount64() + left;
            g_span = std::max(g_span, left);
            Arm();
            break;
        }
        case Paused:
            g_left = std::clamp<int64_t>(g_left + delta, 1000, kMaxMs);
            g_span = std::max(g_span, g_left);
            break;
        default:
            g_state = Idle;
            g_total = std::clamp<int64_t>(g_total + delta, kMinute, kMaxMs);
            SaveTotal();
            break;
    }
    Changed();
}

void Arc(float cx, float cy, float r, float frac, float thick,
         const D2D1_COLOR_F& colour) {
    g_brush->SetColor(colour);
    if (frac >= .999f) {
        g_rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), r, r), g_brush,
                          thick);
        return;
    }
    if (frac <= 0)
        return;
    winrt::com_ptr<ID2D1PathGeometry> path;
    winrt::com_ptr<ID2D1GeometrySink> sink;
    if (FAILED(g_d2d->CreatePathGeometry(path.put())) ||
        FAILED(path->Open(sink.put())))
        return;
    const float a = frac * 2 * 3.14159265f;
    sink->BeginFigure(D2D1::Point2F(cx, cy - r), D2D1_FIGURE_BEGIN_HOLLOW);
    sink->AddArc(D2D1::ArcSegment(
        D2D1::Point2F(cx + r * std::sin(a), cy - r * std::cos(a)),
        D2D1::SizeF(r, r), 0, D2D1_SWEEP_DIRECTION_CLOCKWISE,
        frac > .5f ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL));
    sink->EndFigure(D2D1_FIGURE_END_OPEN);
    if (SUCCEEDED(sink->Close()))
        g_rt->DrawGeometry(path.get(), g_brush, thick, g_round);
}

// What is left as a share of the countdown (1 when idle: the dial is full).
float Share() {
    if (g_state == Idle)
        return 1;
    if (g_state == Done || g_span <= 0)
        return 0;
    return std::clamp(float(Left()) / float(g_span), 0.f, 1.f);
}
// The clock time it ends at, "14:32" (while it counts down).
String EndsAt() {
    SYSTEMTIME now, then;
    FILETIME ft;
    GetLocalTime(&now);
    if (!SystemTimeToFileTime(&now, &ft))
        return L"";
    ULARGE_INTEGER t{{ft.dwLowDateTime, ft.dwHighDateTime}};
    t.QuadPart += ULONGLONG(Left() + 999) / 1000 * 10000000ULL;
    ft = {t.LowPart, t.HighPart};
    if (!FileTimeToSystemTime(&ft, &then))
        return L"";
    WCHAR text[16];
    swprintf_s(text, L"%d:%02d", then.wHour, then.wMinute);
    return text;
}

// The dial: a faint track, the time left as an arc from the top (round ends)
// and a small bright dot at its tip, where it is going.
void Dial(float cx, float cy, float r, float frac, float thick,
          const D2D1_COLOR_F& colour, bool tip) {
    Arc(cx, cy, r, 1, thick, Alpha(kFg, .10f));
    if (frac <= 0)
        return;
    Arc(cx, cy, r, frac, thick, colour);
    if (!tip || frac >= .999f)
        return;
    const float a = frac * 2 * 3.14159265f;
    const D2D1_POINT_2F p{cx + r * std::sin(a), cy - r * std::cos(a)};
    g_brush->SetColor(Alpha(colour, .28f));
    g_rt->FillEllipse(D2D1::Ellipse(p, thick * 1.35f, thick * 1.35f), g_brush);
    g_brush->SetColor(Rgba(255, 255, 255));
    g_rt->FillEllipse(D2D1::Ellipse(p, thick * .42f, thick * .42f), g_brush);
}

// Square, like a small watch face. Idle: the length in the middle of a full,
// quiet ring. Counting: the ring empties round the time left (grey while
// paused). At the end: a bell that pulses softly in red until it is clicked.
void DrawTile(const D2D1_RECT_F& r) {
    Load();
    const float h = r.bottom - r.top, cx = (r.left + r.right) / 2,
                cy = (r.top + r.bottom) / 2;
    const D2D1_COLOR_F accent = AccentColour();
    const float thick = std::fmax(2.0f, std::round(h * .055f)),
                radius = h * .36f;
    if (g_state == Done) {
        const D2D1_COLOR_F alarm = Rgba(255, 69, 58);
        // Two steps of the same red, not on and off: it breathes.
        FillRounded(r, Geo().tileRadius, Alpha(alarm, g_blinkOn ? .9f : .22f));
        Arc(cx, cy, radius, 1, thick,
            g_blinkOn ? Alpha(Rgba(255, 255, 255), .45f) : alarm);
        cal::Symbol(0xEA8F, cx, cy, h * .3f,
                    g_blinkOn ? Rgba(255, 255, 255) : alarm);
        return;
    }
    if (g_state == Idle) {
        Dial(cx, cy, radius, 1, thick, Alpha(kFg, .18f), false);
        // The 12 o'clock mark, in the accent: where it starts.
        g_brush->SetColor(accent);
        g_rt->FillEllipse(
            D2D1::Ellipse(D2D1::Point2F(cx, cy - radius), thick * .75f,
                          thick * .75f),
            g_brush);
        const int m = int(g_total / kMinute);
        const bool hours = m >= 60 && m % 60 == 0;
        Text big, unit;
        MakeText(big, std::to_wstring(hours ? m / 60 : m),
                 std::round(h * .24f), 600, radius * 1.6f, kTabular);
        MakeText(unit, hours ? L"H" : L"MIN", std::round(h * .11f), 700,
                 radius * 1.6f);
        const float total = big.height + unit.height * .8f,
                    t = cy - total / 2;
        PaintText(big, cx - big.width / 2, t, kFg);
        PaintText(unit, cx - unit.width / 2, t + big.height * .92f, kDim);
        return;
    }
    const bool paused = g_state == Paused;
    Dial(cx, cy, radius, Share(), thick, paused ? kDim : accent, !paused);
    const String text = Clock(Left());
    Text label;
    MakeText(label, text, std::round(h * (text.size() <= 4 ? .2f : .145f)),
             600, std::fmax(1.0f, radius * 1.7f), kTabular);
    PaintText(label, cx - label.width / 2, cy - label.height / 2,
              paused ? kDim : kFg);
}

// The panel, like a watch: a big dial with a mark for every minute round the
// time left (thin and large), when it ends under it; round buttons (a minute
// less, stop, start or pause, a minute more); then quick lengths as pills.
float PaintPanel(bool draw, float left, float top, float width) {
    Load();
    const float s = Geo().scale;
    const float x = left + 16 * s, w = width - 32 * s;
    const D2D1_COLOR_F accent = AccentColour(), alarm = Rgba(255, 69, 58);
    float y = top + 16 * s;
    auto label = [&](const String& text, float l, float t, float maxW,
                     float lineH, float px, const D2D1_COLOR_F& colour,
                     int weight = 400, bool centred = false) {
        if (!draw)
            return;
        Text layout;
        MakeText(layout, text, px * s, weight, std::fmax(1.0f, maxW), kTabular);
        PaintText(layout, centred ? l + (maxW - layout.width) / 2 : l,
                  InLine(t, lineH, layout), colour);
    };
    label(Tr(L"Timer", L"Temporizador"), x + 2 * s, y, w, 30 * s, 15, kFg, 600);
    // The state, as a small pill on the right with a coloured dot.
    if (draw) {
        const String state = g_state == Running  ? Tr(L"Running", L"A contar")
                             : g_state == Paused ? Tr(L"Paused", L"Em pausa")
                             : g_state == Done   ? Tr(L"Time's up", L"Terminou")
                                                 : Tr(L"Ready", L"Pronto");
        const D2D1_COLOR_F dot = g_state == Running  ? accent
                                 : g_state == Done   ? alarm
                                 : g_state == Paused ? kDim
                                                     : kFaint;
        Text text;
        MakeText(text, state, 11 * s, 600, w / 2);
        const float pw = text.width + 30 * s, pl = x + w - pw;
        FillRounded({pl, y + 3 * s, pl + pw, y + 27 * s}, 12 * s, kInput);
        g_brush->SetColor(dot);
        g_rt->FillEllipse(
            D2D1::Ellipse(D2D1::Point2F(pl + 13 * s, y + 15 * s), 3.5f * s,
                          3.5f * s),
            g_brush);
        PaintText(text, pl + 22 * s, InLine(y + 3 * s, 24 * s, text), kFg);
    }
    y += 44 * s;
    // The dial.
    const float R = 92 * s, cx = x + w / 2, cy = y + R + 6 * s;
    const float frac = Share();
    if (draw) {
        const bool paused = g_state == Paused, done = g_state == Done;
        const D2D1_COLOR_F ink = done ? alarm : paused ? kDim : accent;
        // A mark for every minute of the hour, longer every five; the ones
        // still to go are brighter.
        for (int i = 0; i < 60; ++i) {
            const float a = i * 6 * 3.14159265f / 180, sn = std::sin(a),
                        cs = std::cos(a);
            const bool major = i % 5 == 0;
            const float r1 = R - 14 * s, r0 = r1 - (major ? 7 : 4) * s;
            const bool lit = g_state == Idle || float(i) / 60 < frac;
            g_brush->SetColor(lit ? Alpha(kFg, major ? .55f : .30f)
                                  : Alpha(kFg, .10f));
            g_rt->DrawLine({cx + r0 * sn, cy - r0 * cs},
                           {cx + r1 * sn, cy - r1 * cs}, g_brush,
                           (major ? 1.6f : 1.1f) * s, g_round);
        }
        Dial(cx, cy, R, done ? 1 : frac, 7 * s,
             g_state == Idle ? Alpha(kFg, .22f) : ink,
             g_state == Running);
        // The time, thin and large, and a line under it.
        label(Clock(Left()), cx - R, cy - 34 * s, 2 * R, 52 * s,
              Left() >= 3600 * 1000 ? 30.f : 40.f, done ? alarm : kFg, 300,
              true);
        const String under =
            g_state == Running
                ? String(Tr(L"Ends at ", L"Termina às ")) + EndsAt()
            : g_state == Paused ? String(Tr(L"Paused", L"Em pausa"))
            : g_state == Done
                ? String(Tr(L"Click to stop", L"Clica para parar"))
                : Minutes(g_total);
        if (g_state == Running) {  // a small bell before the end time
            Text text;
            MakeText(text, under, 12 * s, 500, 2 * R);
            const float tw = text.width + 18 * s, l = cx - tw / 2;
            cal::Symbol(0xEA8F, l + 6 * s, cy + 30 * s, 11 * s, kDim);
            PaintText(text, l + 18 * s, InLine(cy + 20 * s, 20 * s, text),
                      kDim);
        } else
            label(under, cx - R, cy + 20 * s, 2 * R, 20 * s, 12,
                  done ? alarm : kDim, 500, true);
        if (done)  // the whole dial stops it, as the tile does
            AddHit({cx - R, cy - R, cx + R, cy + R}, kHitStop);
    }
    y = cy + R + 18 * s;
    // − 1 · stop · start/pause · + 1: round, the middle two larger.
    struct Button {
        int id;
        float size;
        WCHAR glyph;
        PCWSTR text;
    } buttons[] = {
        {kHitMinus, 40, 0, L"−1"},
        {kHitStop, 52, 0xE711, nullptr},
        {kHitStart, 52, WCHAR(g_state == Running ? 0xE769 : 0xE768), nullptr},
        {kHitPlus, 40, 0, L"+1"}};
    const float slot = w / 4, mid = y + 26 * s;
    for (int i = 0; i < 4; ++i) {
        const Button& b = buttons[i];
        const float bx = x + slot * (i + .5f), half = b.size / 2 * s;
        const D2D1_RECT_F rect{bx - half, mid - half, bx + half, mid + half};
        if (!draw)
            continue;
        AddHit(rect, b.id);
        const bool hover = g_panelHover == b.id;
        const bool main = b.id == kHitStart;
        const bool off = b.id == kHitStop && g_state == Idle;
        if (main) {
            if (hover) {  // a soft halo
                g_brush->SetColor(Alpha(accent, .22f));
                g_rt->FillEllipse(
                    D2D1::Ellipse(D2D1::Point2F(bx, mid), half + 4 * s,
                                  half + 4 * s),
                    g_brush);
            }
            FillRounded(rect, half, accent);
        } else {
            FillRounded(rect, half,
                        hover && !off ? Alpha(kFg, .14f) : kInput);
        }
        const D2D1_COLOR_F ink = main ? kOnAccent : off ? kFaint : kFg;
        if (b.glyph)
            cal::Symbol(b.glyph, bx, mid, (main ? 17 : 14) * s, ink);
        else {
            label(b.text, rect.left, mid - 13 * s, rect.right - rect.left,
                  18 * s, 13, ink, 600, true);
            label(L"min", rect.left, mid + 1 * s, rect.right - rect.left,
                  12 * s, 8.5f, kDim, 600, true);
        }
    }
    y += 52 * s + 18 * s;
    // Quick lengths: pills, the last one chosen ringed in the accent.
    label(Tr(L"Quick start", L"Começar já"), x + 2 * s, y, w, 20 * s, 12, kDim,
          600);
    y += 26 * s;
    const float gap = 8 * s, cw = (w - 3 * gap) / 4, ch = 32 * s;
    for (int i = 0; i < int(std::size(kPresets)); ++i) {
        const float l = x + (i % 4) * (cw + gap), t = y + (i / 4) * (ch + gap);
        const D2D1_RECT_F rect{l, t, l + cw, t + ch};
        if (!draw)
            continue;
        const int id = kHitPreset + i;
        AddHit(rect, id);
        const bool chosen = g_total == kPresets[i] * kMinute;
        const bool hover = g_panelHover == id;
        FillRounded(rect, ch / 2,
                    chosen  ? Alpha(accent, hover ? .26f : .16f)
                    : hover ? Alpha(kFg, .13f)
                            : kInput);
        if (chosen)
            StrokeRounded(rect, ch / 2, Alpha(accent, .7f));
        label(Minutes(kPresets[i] * kMinute), l, t, cw, ch, 12,
              chosen ? accent : kFg, 600, true);
    }
    y += 2 * ch + gap;
    return y + 16 * s - top;
}

void OnAction(int id) {
    if (id >= kHitPreset && id < kHitPreset + int(std::size(kPresets))) {
        g_total = kPresets[id - kHitPreset] * kMinute;
        SaveTotal();
        Start(g_total, true);
        return;
    }
    switch (id) {
        case kHitStart:
            if (g_state == Running)
                Pause();
            else if (g_state == Paused)
                Start(g_left, false);
            else
                Start(g_total, true);
            break;
        case kHitStop:
            if (g_state != Idle)
                Stop();
            break;
        case kHitMinus:
            Adjust(-kMinute);
            break;
        case kHitPlus:
            Adjust(kMinute);
            break;
    }
}

}  // namespace tmr

// How long ago a notification came, short: "now", "5 min", "2 h", "3 d".
String NoticeAge(int64_t created) {
    const int64_t minutes = (FileTimeNow() - created) / 600000000LL;
    if (minutes < 1)
        return Tr(L"now", L"agora");
    if (minutes < 60)
        return std::to_wstring(minutes) + L" min";
    if (minutes < 24 * 60)
        return std::to_wstring(minutes / 60) + L" h";
    return std::to_wstring(minutes / (24 * 60)) + L" d";
}
// A panel can be two cards side by side (Customize): its content says how wide
// the first is (g_splitAt) and the room between them. 0 = one card.
float g_splitAt = 0, g_splitGap = 0;
constexpr float kEditorLeftDip = 400, kEditorGapDip = 12, kEditorDip = 700;
float PaintControls(bool draw, float left, float top, float width) {
    const float s = Geo().scale, x = left + 16 * s, w = width - 32 * s;
    float y = top + 14 * s;
    auto accent = AccentColour();
    auto label = [&](const std::wstring& str, float l, float t, float maxW,
                     float h, float px, D2D1_COLOR_F colour, int weight = 500) {
        if (!draw)
            return;
        Text text;
        MakeText(text, str, px * s, weight, maxW);
        PaintText(text, l, InLine(t, h, text), colour);
    };
    winrt::com_ptr<IDWriteTextFormat> symbols;
    auto symbol = [&](WCHAR glyph, float cx, float cy, float size,
                      D2D1_COLOR_F colour) {
        if (!draw || !g_dwrite)
            return;
        if (!symbols) {
            if (FAILED(g_dwrite->CreateTextFormat(
                    L"Segoe Fluent Icons", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
                    DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                    size * s, L"", symbols.put())))
                return;
            symbols->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            symbols->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
        g_brush->SetColor(colour);
        g_rt->DrawText(
            &glyph, 1, symbols.get(),
            D2D1::RectF(cx - 14 * s, cy - 14 * s, cx + 14 * s, cy + 14 * s),
            g_brush);
    };
    auto button = [&](int id, PCWSTR name, float l, float t, float bw) {
        if (!draw)
            return;
        auto r = D2D1::RectF(l, t, l + bw, t + 36 * s);
        AddHit(r, id);
        FillRounded(r, 10 * s, g_panelHover == id ? Alpha(kFg, .13f) : kInput);
        label(name, l + 12 * s, t, bw - 22 * s, 36 * s, 12, kFg);
    };
    if (g_banner && !g_model.rows.empty()) {
        const auto& row = g_model.rows.front();
        auto split = row.detail.find(L" · ");
        const String title =
            split == String::npos ? row.name : row.detail.substr(0, split);
        const String body =
            split == String::npos ? row.detail : row.detail.substr(split + 3);
        float tx = left + 74 * s, tw = width - 88 * s;
        Text message;
        MakeText(message, body, 14 * s, 500, tw, kWrap);
        float bodyH = std::min(message.height, 36 * s);
        float reveal = g_expansion.progress();
        float mainH = std::max(76 * s, 48 * s + bodyH);
        float h = mainH + g_expansion.extra(s);
        if (!draw)
            return h;
        float cy = top + mainH / 2;
        auto app = PlayerApp(row.key);
        if (photos::Draw(row, left + 14 * s, cy - 24 * s, 48 * s, true)) {
            // The sender's photo already includes the app badge.
        } else if (auto icon = IconFor(app, int(48 * s))) {
            g_rt->DrawBitmap(
                icon, {left + 14 * s, cy - 24 * s, left + 62 * s, cy + 24 * s});
        } else {
            FillRounded(
                {left + 14 * s, cy - 24 * s, left + 62 * s, cy + 24 * s},
                14 * s, Alpha(accent, .15f));
            String initial = row.name.empty() ? L"?" : row.name.substr(0, 1);
            CharUpperBuffW(initial.data(), 1);
            Text letter;
            MakeText(letter, initial, 18 * s, 600, 48 * s);
            PaintText(letter, left + 38 * s - letter.width / 2,
                      cy - letter.height / 2, accent);
        }
        float close = left + width - 26 * s;
        label(title, tx, y, tw - 76 * s, 19 * s, 15, kFg, 600);
        label(Tr(L"now", L"agora"), close - 50 * s, y, 38 * s, 19 * s, 12,
              kFaint);
        if (g_panelHover == BackHit)
            FillRounded({close - 12 * s, y - 2 * s, close + 12 * s, y + 22 * s},
                        12 * s, kHoverFill);
        label(L"×", close - 5 * s, y, 16 * s, 19 * s, 16, kDim);
        g_rt->PushAxisAlignedClip({tx, y + 21 * s, tx + tw, y + 21 * s + bodyH},
                                  D2D1_ANTIALIAS_MODE_ALIASED);
        PaintText(message, tx, y + 21 * s, kDim);
        g_rt->PopAxisAlignedClip();
        AddHit({close - 12 * s, y - 2 * s, close + 12 * s, y + 22 * s},
               BackHit);
        if (reveal > .12f) {
            float alpha = std::clamp((reveal - .12f) / .88f, 0.f, 1.f);
            float actionY = top + h - 40 * s + 6 * s * (1 - reveal);
            g_rt->PushAxisAlignedClip(
                {tx, top + mainH - 6 * s, left + width, top + h},
                D2D1_ANTIALIAS_MODE_ALIASED);
            FillRounded({tx, actionY, tx + 70 * s, actionY + 28 * s}, 14 * s,
                        Alpha(accent, .13f * alpha));
            label(Tr(L"Open", L"Abrir"), tx + 19 * s, actionY, 49 * s, 28 * s,
                  12, Alpha(accent, alpha), 600);
            label(Tr(L"Clear", L"Limpar"), tx + 86 * s, actionY, 76 * s, 28 * s,
                  12, Alpha(kDim, alpha), 600);
            g_rt->PopAxisAlignedClip();
            if (reveal >= .9f)
                AddHit({tx + 74 * s, actionY, tx + 145 * s, actionY + 28 * s},
                       RemoveBase);
        }
        AddHit({left, top, left + width, top + h}, RowBase);
        return h;
    }
    if (g_page == Page::Tray) {
        const int slots = PageSize(Page::Tray);
        const int total = int(g_model.rows.size()),
                  shown = std::min(slots, total - g_offset);
        // The same header as the Command Center's: the title, and a round
        // button to read them again.
        if (draw) {
            auto refresh = D2D1::RectF(x + w - 30 * s, y, x + w, y + 30 * s);
            AddHit(refresh, ReloadHit);
            FillRounded(refresh, 15 * s,
                        g_panelHover == ReloadHit ? Alpha(kFg, .13f) : kInput);
            symbol(0xE72C, x + w - 15 * s, y + 15 * s, 16, kFg);
        }
        label(Tr(L"Tray icons", L"Ícones ocultos"), x + 2 * s, y, w - 40 * s,
              30 * s, 15, kFg, 600);
        y += 42 * s;
        float cell = w / 5;
        if (draw && shown > 0)
            FillRounded({x, y, x + w, y + ((shown + 4) / 5) * cell}, 14 * s,
                        kInput);
        for (int j = 0; j < shown && draw; j++) {
            auto& item = g_model.rows[g_offset + j];
            float cx = x + (j % 5 + .5f) * cell, cy = y + (j / 5 + .5f) * cell;
            float hit = cell * .46f;
            auto rect = D2D1::RectF(cx - hit, cy - hit, cx + hit, cy + hit);
            AddHit(rect, RowBase + j);
            if (g_panelHover == RowBase + j)
                FillRounded(rect, 10 * s, kHoverFill);
            float d = 10 * s;
            auto target = D2D1::RectF(cx - d, cy - d, cx + d, cy + d);
            winrt::com_ptr<ID2D1Bitmap> bitmap;
            if (item.pixels.size() == 48 * 48 * 4)
                g_rt->CreateBitmap(D2D1::SizeU(48, 48), item.pixels.data(),
                                   48 * 4,
                                   D2D1::BitmapProperties(D2D1::PixelFormat(
                                       DXGI_FORMAT_B8G8R8A8_UNORM,
                                       D2D1_ALPHA_MODE_PREMULTIPLIED)),
                                   bitmap.put());
            if (bitmap)
                g_rt->DrawBitmap(bitmap.get(), target);
            else {
                DockApp app;
                app.icon = app.iconAlt = item.key;
                if (auto icon = IconFor(app, int(20 * s)))
                    g_rt->DrawBitmap(icon, target);
                else
                    DrawIconPlaceholder(target);
            }
        }
        y += ((shown + 4) / 5) * cell + 5 * s;
        int hover = g_panelHover - RowBase;
        String hint =
            g_pending               ? Tr(L"Updating…", L"A atualizar…")
            : !g_model.info.empty() ? g_model.info
            : hover >= 0 && hover < shown ? g_model.rows[g_offset + hover].name
            : !total ? Tr(L"No icons available", L"Sem ícones disponíveis")
                     : std::to_wstring(total) + Tr(L" apps", L" aplicações");
        label(hint, x + 3 * s, y, w - 6 * s, 20 * s, 11.5f, kDim);
        y += 20 * s;
        if (total > slots) {
            if (g_offset)
                button(PreviousHit, L"‹", x, y, 48 * s);
            if (g_offset + slots < total)
                button(MoreHit, L"›", x + w - 48 * s, y, 48 * s);
            y += 38 * s;
        }
        return y + 12 * s - top;
    }
    bool home = g_page == Page::Home, editor = g_page == Page::Editor,
         notes = g_page == Page::Notices;
    bool sub = g_control == CenterButton && !home;
    PCWSTR title = editor  ? Tr(L"Customize", L"Personalizar")
                   : notes ? Tr(L"Notifications", L"Notificações")
                   : g_page == Page::Wifi      ? L"Wi-Fi"
                   : g_page == Page::Bluetooth ? L"Bluetooth"
                   : g_page == Page::Power
                       ? Tr(L"Battery & power", L"Bateria e energia")
                   : g_page == Page::Session
                       ? Tr(L"Shut down or restart", L"Desligar ou reiniciar")
                   : g_page == Page::Outputs
                       ? Tr(L"Audio output", L"Saída de som")
                       : Tr(L"Command Center", L"Centro de Controlo");
    auto round = [&](int id, float l,
                     WCHAR glyph) {  // a small round button in the header
        if (!draw)
            return;
        AddHit({l, y, l + 30 * s, y + 30 * s}, id);
        FillRounded({l, y, l + 30 * s, y + 30 * s}, 15 * s,
                    g_panelHover == id ? Alpha(kFg, .13f) : kInput);
        symbol(glyph, l + 15 * s, y + 15 * s, 16, kFg);
    };
    auto toggle = [&](float right, float mid, bool on) {
        FillRounded({right - 36 * s, mid - 10 * s, right, mid + 10 * s}, 10 * s,
                    on ? accent : kTrack);
        const float thumb = right - (on ? 10 : 26) * s;
        FillRounded({thumb - 7 * s, mid - 7 * s, thumb + 7 * s, mid + 7 * s},
                    7 * s, on ? kOnAccent : kFg);
    };
    const bool radioPage = g_page == Page::Wifi || g_page == Page::Bluetooth;
    const int radio = g_page == Page::Wifi ? g_model.wifi : g_model.bluetooth;
    if (sub && draw) {
        AddHit({x, y, x + 30 * s, y + 30 * s}, BackHit);
        FillRounded({x, y, x + 30 * s, y + 30 * s}, 15 * s,
                    g_panelHover == BackHit ? Alpha(kFg, .13f) : kInput);
        label(L"‹", x + 10 * s, y, 19 * s, 27 * s, 21, kFg);
    }
    // Home's header: the title, then the battery, the power button and Edit on
    // the right.
    const bool percent = HasBattery() && ChargeKnown();
    const float power = g_center.power == PowerSmall
                            ? 36
                            : 0;  // the small power button, beside Edit
    const float reserved =
        home  ? 42 + power + (g_powerValid ? (percent ? 76 : 36) : 0)
        : sub ? 90
              : 110;
    label(title, x + (sub ? 40 : 2) * s, y, w - reserved * s, 30 * s, 15, kFg,
          600);
    if (home) {
        round(EditHit, x + w - 30 * s, 0xE70F);
        if (power)
            round(SessionHit, x + w - 66 * s, 0xE7E8);
        if (draw && g_powerValid) {
            auto r = D2D1::RectF(x + w - (power + (percent ? 106 : 66)) * s, y,
                                 x + w - (power + 36) * s, y + 30 * s);
            AddHit(r, PowerHit);
            FillRounded(r, 15 * s,
                        g_panelHover == PowerHit ? Alpha(kFg, .13f) : kInput);
            ControlGlyph(BatteryButton, {r.left + 17 * s, y + 15 * s}, 15 * s,
                         HasBattery() && (g_power.BatteryFlag & 8)
                             ? Rgba(48, 209, 88)
                             : kFg);
            if (percent)
                label(std::to_wstring(g_power.BatteryLifePercent) + L"%",
                      r.left + 31 * s, y, 38 * s, 30 * s, 12, kFg);
        }
    } else if (editor)  // at the top right of the left card
        round(ResetHit, left + (kEditorLeftDip - 16 - 30) * s, 0xE7A7);
    else if (notes) {  // Windows' own panel, and clearing every notification
        round(NativeNoticesHit, x + w - 30 * s, 0xE8A7);
        if (!g_model.rows.empty())
            round(ClearHit, x + w - 66 * s, 0xE74D);
    } else if (radioPage && radio >= 0 && draw) {
        AddHit({x + w - 44 * s, y, x + w, y + 30 * s},
               g_page == Page::Wifi ? WifiToggle : BtToggle);
        toggle(x + w - 2 * s, y + 15 * s, radio == 1);
    }
    y += 42 * s;
    if (editor) {
        // Two cards side by side, as tall as each other. On the left the
        // dock: its widgets (two columns of pills, each with its icon, its name
        // and a small switch) and the control buttons. On the right the
        // Command Center: its round buttons, the power button, the battery.
        // Every change is applied and saved at once.
        const float leftW = kEditorLeftDip * s, gapW = kEditorGapDip * s;
        g_splitAt = std::round(leftW);
        g_splitGap = std::round(gapW);
        const float wl = leftW - 32 * s;
        PCWSTR widgets[] = {
            Tr(L"Clock", L"Relógio"), Tr(L"Controls", L"Controlos"),
            Tr(L"Music", L"Música"), Tr(L"Calendar", L"Calendário"),
            Tr(L"Weather", L"Tempo"), Tr(L"Timer", L"Temporizador")};
        PCWSTR controls[] = {Tr(L"Command Center", L"Centro de Controlo"),
                             L"Volume", Tr(L"Battery", L"Bateria"),
                             Tr(L"Notifications", L"Notificações"),
                             Tr(L"Tray icons", L"Ícones ocultos")};
        auto section = [&](const String& text, float l, float sw, float& at) {
            label(text, l + 2 * s, at, sw, 18 * s, 11.5f, kDim, 600);
            at += 24 * s;
        };
        // A small switch, the size of the text beside it.
        auto mini = [&](float right, float mid, bool on) {
            FillRounded({right - 26 * s, mid - 8 * s, right, mid + 8 * s},
                        8 * s, on ? accent : kTrack);
            const float knob = right - (on ? 8 : 18) * s;
            FillRounded({knob - 6 * s, mid - 6 * s, knob + 6 * s, mid + 6 * s},
                        6 * s, on ? kOnAccent : kFg);
        };

        // ---- Left: the dock ----
        String hint = Tr(L"Drag the widgets on the dock to move them",
                         L"Arrasta os widgets na dock para os mudar de sítio");
        if (g_panelHover == ResetHit)
            hint = Tr(L"Back to the defaults", L"Repor de origem");
        float yl = y;
        section(L"Widgets", x, wl, yl);
        constexpr WCHAR icons[kWidgets] = {0xE121, 0xE9E9, 0xE8D6,
                                           0xE787, 0xE753, 0xE916};
        const float gap = 8 * s, cw = (wl - gap) / 2, ch = 42 * s;
        for (int i = 0; i < kWidgets; i++) {
            const int key = g_edit.order[i];
            const bool on = !(g_edit.mask & (1 << key));
            const int id = DragBase + i;
            const bool hover = g_panelHover == id;
            if (hover)
                hint = String(widgets[key]) +
                       (on ? Tr(L" · click to hide", L" · clica para esconder")
                           : Tr(L" · click to show", L" · clica para mostrar"));
            if (!draw)
                continue;
            const float l = x + (i % 2) * (cw + gap),
                        t = yl + (i / 2) * (ch + gap);
            const auto r = D2D1::RectF(l, t, l + cw, t + ch);
            AddHit(r, id);
            const bool target = g_dragRow >= 0 && g_insert == i;
            FillRounded(r, 12 * s,
                        target  ? Alpha(accent, .28f)
                        : hover ? kHoverFill
                                : kInput);
            if (target)
                StrokeRounded(r, 12 * s, accent);
            const float box = 26 * s, bx = l + 8 * s, by = t + (ch - box) / 2;
            FillRounded({bx, by, bx + box, by + box}, 8 * s,
                        on ? Alpha(accent, .20f) : Alpha(kFg, .06f));
            symbol(icons[key], bx + box / 2, by + box / 2, 13,
                   on ? accent : kFaint);
            label(widgets[key], bx + box + 9 * s, t, cw - box - 58 * s, ch,
                  12, on ? kFg : kDim, 600);
            mini(r.right - 10 * s, t + ch / 2, on);
        }
        yl += ((kWidgets + 1) / 2) * (ch + gap) + 8 * s;
        section(Tr(L"Control buttons", L"Botões dos controlos"), x, wl, yl);
        const float cell = (wl - 4 * 8 * s) / 5;
        for (int i = 0; i < 5; i++) {
            const int key = g_edit.buttons[i];
            const bool on = i < g_edit.count;
            const int id = (on ? DragBase : ToggleBase) + kWidgets + i;
            if (g_panelHover == id)
                hint = controls[key];
            if (!draw)
                continue;
            const float l = x + i * (cell + 8 * s);
            auto r = D2D1::RectF(l, yl, l + cell, yl + 40 * s);
            AddHit(r, id);
            if (g_dragRow >= 0 && g_insert == kWidgets + i)
                FillRounded(r, 12 * s, Alpha(accent, .40f));
            else if (on)
                FillRounded(r, 12 * s,
                            Alpha(accent, g_panelHover == id ? .28f : .16f));
            else {
                FillRounded(r, 12 * s,
                            g_panelHover == id ? kHoverFill : kInput);
                StrokeRounded(r, 12 * s, kTrack);
            }
            ControlGlyph(key, {l + cell / 2, yl + 20 * s}, 15 * s,
                         on ? kFg : kFaint);
        }
        yl += 52 * s;
        if (!g_model.info.empty())
            hint = g_model.info;
        if (draw) {
            Text text;
            MakeText(text, hint, 11 * s, 500, wl);
            PaintText(text, x + (wl - text.width) / 2,
                      InLine(yl, 20 * s, text), kDim);
        }
        yl += 20 * s;

        // ---- Right: the Command Center ----
        const float x2 = left + leftW + gapW + 16 * s,
                    w2 = width - leftW - gapW - 32 * s;
        float yr = top + 14 * s;
        String hint2 = Tr(L"Click a button to show or hide it",
                          L"Clica num botão para o mostrar ou esconder");
        label(Tr(L"Command Center", L"Centro de Controlo"), x2 + 2 * s, yr, w2,
              30 * s, 15, kFg, 600);
        yr += 42 * s;
        constexpr WCHAR glyphs[kCenterItems] = {0xE701, 0xE702, 0xE708,
                                                0xE7F4, 0xE8C6, 0xE713,
                                                0xE9D9, 0xE8B7, 0xE839};
        PCWSTR names[kCenterItems] = {
            L"Wi-Fi",
            L"Bluetooth",
            Tr(L"Quiet", L"Silêncio"),
            Tr(L"Screen on", L"Ecrã ligado"),
            Tr(L"Screenshot", L"Captura de ecrã"),
            Tr(L"Settings", L"Definições"),
            Tr(L"Task Manager", L"Gestor de Tarefas"),
            Tr(L"File Explorer", L"Explorador de Ficheiros"),
            Tr(L"Ethernet cable (only on PCs with one)",
               L"Cabo de rede (só em PCs com cabo)")};
        constexpr int kPerRow = 5;
        const float col = w2 / kPerRow;
        for (int i = 0; i < kCenterItems; i++) {
            const int id = CenterBase + i;
            const bool on = (g_center.mask & (1 << i)) != 0;
            if (g_panelHover == id)
                hint2 = names[i];
            if (!draw)
                continue;
            const float cx = x2 + col * (i % kPerRow + .5f),
                        cy = yr + (i / kPerRow) * 46 * s + 19 * s;
            const auto r =
                D2D1::RectF(cx - 19 * s, cy - 19 * s, cx + 19 * s, cy + 19 * s);
            AddHit(r, id);
            const bool hover = g_panelHover == id;
            if (on)
                FillRounded(r, 19 * s, Alpha(accent, hover ? .85f : 1.f));
            else {
                FillRounded(r, 19 * s, hover ? kHoverFill : kInput);
                StrokeRounded(r, 19 * s, kTrack);
            }
            symbol(glyphs[i], cx, cy, 14, on ? kOnAccent : kFaint);
        }
        yr += ((kCenterItems + kPerRow - 1) / kPerRow) * 46 * s + 8 * s;
        // A choice of a few: the chosen one in the accent.
        auto segments = [&](int base, std::initializer_list<PCWSTR> options,
                            int chosen) {
            const float seg = w2 / options.size();
            if (draw)
                FillRounded({x2, yr, x2 + w2, yr + 30 * s}, 15 * s, kInput);
            int m = 0;
            for (PCWSTR name : options) {
                const int id = base + m;
                const float l = x2 + m * seg;
                if (draw) {
                    auto r = D2D1::RectF(l + 3 * s, yr + 3 * s,
                                         l + seg - 3 * s, yr + 27 * s);
                    AddHit(r, id);
                    if (chosen == m)
                        FillRounded(r, 12 * s, accent);
                    else if (g_panelHover == id)
                        FillRounded(r, 12 * s, kHoverFill);
                    Text text;
                    MakeText(text, name, 11 * s, 600, seg - 8 * s);
                    PaintText(text, l + (seg - text.width) / 2,
                              InLine(yr, 30 * s, text),
                              chosen == m ? kOnAccent : kFg);
                }
                ++m;
            }
            yr += 40 * s;
        };
        section(Tr(L"Power button", L"Botão de energia"), x2, w2, yr);
        segments(PowerModeBase,
                 {Tr(L"At the top", L"No topo"), Tr(L"Large", L"Grande"),
                  Tr(L"Hidden", L"Escondido")},
                 g_center.power);
        section(Tr(L"Battery", L"Bateria"), x2, w2, yr);
        segments(BatteryLookBase,
                 {Tr(L"Icon", L"Ícone"), Tr(L"Percentage", L"Percentagem")},
                 g_batteryLook);
        // The hint and the way to the rest of the settings, at the bottom of
        // both cards alike.
        const float bottom = std::max(yl, yr + 22 * s);
        if (draw) {
            Text text;
            MakeText(text, hint2, 11 * s, 500, w2);
            PaintText(text, x2 + (w2 - text.width) / 2,
                      InLine(bottom - 20 * s, 20 * s, text), kDim);
        }
        y = bottom;
        if (draw) {
            // The rest of the settings live in Windhawk: a text link at the
            // top right, underlined on hover.
            const bool hover = g_panelHover == WindhawkHit;
            Text link;
            MakeText(link, Tr(L"Open Windhawk", L"Abrir Windhawk"), 11.5f * s,
                     600, w2);
            const float l = x2 + w2 - link.width - 2 * s,
                        t = InLine(top + 14 * s, 30 * s, link);
            AddHit({l - 6 * s, top + 14 * s, l + link.width + 6 * s,
                    top + 44 * s},
                   WindhawkHit);
            PaintText(link, l, t, hover ? kFg : kDim);
            if (hover)
                FillRounded({l, t + link.height + 1 * s, l + link.width,
                             t + link.height + 2 * s},
                            .5f * s, kFg);
        }
        return y + 18 * s - top;
    }
    if ((g_pending && !home && g_model.rows.empty()) || !g_model.info.empty()) {
        label(g_pending ? Tr(L"Updating…", L"A atualizar…") : g_model.info, x,
              y, w, 18 * s, 11.5f, kDim);
        y += 23 * s;
    }
    if (home) {
        const float col = w / 4, top0 = y;
        // A round switch with its name under it. detail: what the name opens (0
        // = same as the circle). Four to a row, in the order the editor lists
        // them.
        auto round4 = [&](int i, int id, int detail, const String& name,
                          int state, WCHAR glyph) {
            if (!draw)
                return;
            const float cx = x + col * (i % 4 + .5f),
                        y = top0 + (i / 4) * 80 * s;
            const bool on = state == 1;
            if (state >= 0 || detail)
                AddHit({cx - 23 * s, y, cx + 23 * s, y + 46 * s},
                       state >= 0 ? id : detail);
            AddHit({cx - col / 2, y + 46 * s, cx + col / 2, y + 70 * s},
                   detail ? detail : id);
            const bool hover = g_panelHover == id;
            FillRounded({cx - 22 * s, y, cx + 22 * s, y + 44 * s}, 22 * s,
                        on      ? Alpha(accent, hover ? .85f : 1)
                        : hover ? Alpha(kFg, .13f)
                                : kInput);
            symbol(glyph, cx, y + 22 * s, 16,
                   on          ? kOnAccent
                   : state < 0 ? kFaint
                               : kFg);
            Text text;
            MakeText(text, name, 11 * s, 500, col - (detail ? 14 : 2) * s);
            auto colour = detail && g_panelHover == detail ? kFg : kDim;
            const float l = cx - (text.width + (detail ? 8 * s : 0)) / 2;
            PaintText(text, l, InLine(y + 48 * s, 20 * s, text), colour);
            if (detail)
                label(L"›", l + text.width + 3 * s, y + 47 * s, 9 * s, 19 * s,
                      13, colour);
        };
        int shown = 0;
        for (int item = 0; item < kCenterItems; ++item) {
            if (!(g_center.mask & (1 << item)))
                continue;
            switch (item) {
                case CenterWifi:
                    round4(shown++, WifiToggle, WifiHit, L"Wi-Fi", g_model.wifi,
                           0xE701);
                    break;
                case CenterBluetooth:
                    round4(shown++, BtToggle, BluetoothHit, L"Bluetooth",
                           g_model.bluetooth, 0xE702);
                    break;
                case CenterQuiet:
                    round4(shown++, QuietHit, 0, Tr(L"Quiet", L"Silêncio"),
                           g_model.quiet, 0xE708);
                    break;
                case CenterScreen:
                    round4(shown++, AwakeHit, 0,
                           Tr(L"Screen on", L"Ecrã ligado"), g_keepAwake,
                           0xE7F4);
                    break;
                case CenterCable:  // lit while plugged in; not shown on PCs
                                   // without a wired adapter
                    if (g_model.wired < 0 && !g_pending)
                        break;
                    round4(shown++, CableHit, 0, Tr(L"Ethernet", L"Cabo"),
                           std::max(0, g_model.wired), 0xE839);
                    break;
                default: {
                    const auto& cut = kCenterShortcuts[item - CenterSnip];
                    round4(shown++, cut.hit, 0, Tr(cut.en, cut.pt), 0,
                           cut.glyph);
                }
            }
        }
        if (g_center.power == PowerLarge)
            round4(shown++, SessionHit, 0, Tr(L"Power", L"Energia"), 0, 0xE7E8);
        y += ((shown + 3) / 4) * 80 * s;
        // Volume and brightness: one card, one line each. No brightness line
        // when it cannot change.
        const int b = g_model.brightness;
        const bool light = b >= 0 || g_pending;
        const float row = 40 * s;
        if (draw)
            FillRounded({x, y, x + w, y + row * (light ? 2 : 1)}, 14 * s,
                        kInput);
        auto slider = [&](float level, D2D1_RECT_F& track, int id,
                          D2D1_COLOR_F fill) {
            float l = x + 48 * s, r = x + w - 38 * s, mid = y + row / 2,
                  thumb = l + (r - l) * level;
            track = {l, y + 4 * s, r, y + row - 4 * s};
            AddHit({l - 7 * s, y + 4 * s, r + 7 * s, y + row - 4 * s}, id);
            FillRounded({l, mid - 2 * s, r, mid + 2 * s}, 2 * s, kTrack);
            FillRounded({l, mid - 2 * s, thumb, mid + 2 * s}, 2 * s, fill);
            FillRounded(
                {thumb - 6 * s, mid - 6 * s, thumb + 6 * s, mid + 6 * s}, 6 * s,
                kFg);
        };
        if (draw) {
            AddHit({x + w - 30 * s, y, x + w, y + row}, SoundHit);
            label(L"›", x + w - 20 * s, y, 15 * s, row - 2 * s, 18,
                  g_panelHover == SoundHit ? kFg : kDim);
            if (g_audioReady) {
                auto mute =
                    D2D1::RectF(x + 6 * s, y + 4 * s, x + 38 * s, y + 36 * s);
                AddHit(mute, MuteHit);
                if (g_panelHover == MuteHit)
                    FillRounded(mute, 16 * s, kHoverFill);
                ControlGlyph(VolumeButton, {x + 22 * s, y + row / 2}, 16 * s,
                             g_muted ? Rgba(255, 69, 58) : kFg);
                slider(g_level, g_levelTrack, LevelHit,
                       g_muted ? kDim : accent);
            } else
                label(Tr(L"No audio output", L"Sem saída de áudio"), x + 14 * s,
                      y, w - 50 * s, row, 12, kDim);
        }
        y += row;
        if (light) {
            if (draw) {
                symbol(0xE706, x + 22 * s, y + row / 2, 16, b < 0 ? kDim : kFg);
                if (b >= 0)
                    slider(b / 100.0f, g_lightTrack, BrightHit, accent);
            }
            y += row;
        }
        return y + 16 * s - top;
    }
    if (g_page == Page::Outputs) {
        if (draw)
            FillRounded({x, y, x + w, y + (g_audioReady ? 65 : 34) * s}, 14 * s,
                        kInput);
        y += 7 * s;
        label(g_audioReady ? g_outputName
                           : Tr(L"No audio output", L"Sem saída de áudio"),
              x + 12 * s, y, w - 78 * s, 20 * s, 12, kFg);
        if (g_audioReady) {
            label(std::to_wstring(std::lround(100 * g_level)) + L"%",
                  x + w - 56 * s, y, 50 * s, 20 * s, 12, kDim);
            y += 21 * s;
            if (draw) {
                auto mute = D2D1::RectF(x + 5 * s, y, x + 37 * s, y + 32 * s);
                AddHit(mute, MuteHit);
                if (g_panelHover == MuteHit)
                    FillRounded(mute, 9 * s, kHoverFill);
                ControlGlyph(VolumeButton, {x + 21 * s, y + 16 * s}, 16 * s,
                             g_muted ? Rgba(255, 69, 58) : kFg);
                float l = x + 46 * s, r = x + w - 18 * s, mid = y + 16 * s,
                      thumb = l + (r - l) * g_level;
                g_levelTrack = {l, y, r, y + 32 * s};
                AddHit({l - 7 * s, y, r + 7 * s, y + 32 * s}, LevelHit);
                FillRounded({l, mid - 2 * s, r, mid + 2 * s}, 2 * s, kTrack);
                FillRounded({l, mid - 2 * s, thumb, mid + 2 * s}, 2 * s,
                            g_muted ? kDim : accent);
                FillRounded(
                    {thumb - 6 * s, mid - 6 * s, thumb + 6 * s, mid + 6 * s},
                    6 * s, kFg);
            }
            y += 10 * s;
        }
        y += 35 * s;
    }
    if (g_page == Page::Power) {
        if (draw) {
            FillRounded({x, y, x + w, y + 40 * s}, 14 * s, kInput);
            ControlGlyph(BatteryButton, {x + 22 * s, y + 20 * s}, 16 * s,
                         HasBattery() && (g_power.BatteryFlag & 8)
                             ? Rgba(48, 209, 88)
                             : kFg);
        }
        label(BatteryText(), x + 44 * s, y, w - 56 * s, 40 * s, 12.5f, kFg);
        y += 50 * s;
        label(Tr(L"Power plans", L"Planos de energia"), x + 2 * s, y, w, 20 * s,
              12, kDim, 600);
        y += 26 * s;
    }
    int total = int(g_model.rows.size());
    if (notes && g_model.consent) {
        button(ConsentHit, Tr(L"Allow access", L"Autorizar"), x, y, w);
        y += 46 * s;
    }
    if (!total && !g_pending && g_model.info.empty()) {
        if (draw)
            FillRounded({x, y, x + w, y + (notes ? 64 : 40) * s}, 14 * s,
                        kInput);
        if (notes)
            symbol(0xEA8F, x + w / 2, y + 20 * s, 16, kFaint);
        Text text;
        MakeText(text,
                 notes
                     ? Tr(L"You're all caught up", L"Não há notificações novas")
                 : radioPage && radio == 0 ? Tr(L"Turned off", L"Desligado")
                                           : Tr(L"No items", L"Sem elementos"),
                 12 * s, 500, w - 24 * s);
        if (draw)
            PaintText(
                text, x + (w - text.width) / 2,
                InLine(y + (notes ? 32 : 0) * s, (notes ? 28 : 40) * s, text),
                kDim);
        y += (notes ? 74 : 50) * s;
    }
    const int pageSize = PageSize(g_page),
              end = std::min(total, g_offset + pageSize);
    auto separator = [&](float at) {
        if (draw)
            FillRounded(
                {x + 12 * s, at, x + w - 12 * s, at + std::max(1.0f, s)}, 0,
                Alpha(kFg, .07f));
    };
    if (notes) {
        // One card per app: its icon, name and "Clear", then its notifications
        // (newest first).
        auto sameGroup = [&](int a, int b) {
            return g_model.rows[a].key == g_model.rows[b].key &&
                   g_model.rows[a].name == g_model.rows[b].name;
        };
        const float head = 34 * s, itemH = 56 * s;
        for (int i = g_offset; i < end;) {
            int last = i + 1;
            while (last < end && sameGroup(i, last))
                ++last;
            const auto& first = g_model.rows[i];
            const int j0 = i - g_offset;
            const float cardH = head + (last - i) * itemH + 4 * s;
            if (draw) {
                FillRounded({x, y, x + w, y + cardH}, 14 * s, kInput);
                auto app = PlayerApp(first.key);
                if (auto icon = IconFor(app, int(16 * s)))
                    g_rt->DrawBitmap(
                        icon, {x + 12 * s, y + 9 * s, x + 28 * s, y + 25 * s});
                else
                    ControlGlyph(NoticesButton, {x + 20 * s, y + 17 * s},
                                 14 * s, accent);
                AddHit({x + w - 64 * s, y, x + w, y + head}, GroupBase + j0);
            }
            label(first.name, x + 36 * s, y + 2 * s, w - 110 * s, head - 2 * s,
                  12, kFg, 600);
            label(Tr(L"Clear", L"Limpar"), x + w - 56 * s, y + 2 * s, 48 * s,
                  head - 2 * s, 11.5f,
                  g_panelHover == GroupBase + j0 ? kFg : kDim);
            float iy = y + head;
            for (int k = i; k < last; ++k, iy += itemH) {
                const auto& item = g_model.rows[k];
                const int j = k - g_offset;
                const bool hover = g_panelHover == RowBase + j ||
                                   g_panelHover == RemoveBase + j;
                separator(iy);
                if (!draw)
                    continue;
                auto r = D2D1::RectF(x + 4 * s, iy + 3 * s, x + w - 4 * s,
                                     iy + itemH - 1 * s);
                if (hover)
                    FillRounded(r, 10 * s, kHoverFill);
                AddHit(r, RowBase + j);
                const float inset =
                    photos::Draw(item, x + 12 * s, iy + 11 * s, 34 * s, false)
                        ? 42 * s
                        : 0;
                auto split = item.detail.find(L" · ");
                const float tx = x + 12 * s + inset, tw = w - 70 * s - inset;
                label(item.detail.substr(0, split), tx, iy + 6 * s, tw, 22 * s,
                      12.5f, kFg, 600);
                if (split != String::npos)
                    label(item.detail.substr(split + 3), tx, iy + 28 * s,
                          w - 24 * s - inset, 20 * s, 11.5f, kDim);
                if (hover) {
                    auto close = D2D1::RectF(x + w - 36 * s, iy + 6 * s,
                                             x + w - 12 * s, iy + 30 * s);
                    AddHit(close, RemoveBase + j);
                    FillRounded(close, 12 * s,
                                g_panelHover == RemoveBase + j
                                    ? Alpha(kFg, .13f)
                                    : kInput);
                    label(L"×", close.left + 7 * s, close.top, 14 * s, 24 * s,
                          15, kFg);
                } else {
                    Text when;
                    MakeText(when, NoticeAge(item.created), 11 * s, 500,
                             60 * s);
                    PaintText(when, x + w - 12 * s - when.width,
                              InLine(iy + 6 * s, 22 * s, when), kFaint);
                }
            }
            y += cardH + 8 * s;
            i = last;
        }
    } else if (end > g_offset) {
        // One card, a line per item, like the Command Center's.
        float cardH = 0;
        for (int i = g_offset; i < end; ++i)
            cardH += g_model.rows[i].detail.empty() ? 40 * s : 48 * s;
        if (draw)
            FillRounded({x, y, x + w, y + cardH}, 14 * s, kInput);
        for (int i = g_offset; i < end; ++i) {
            auto& item = g_model.rows[i];
            const int j = i - g_offset;
            const float h = item.detail.empty() ? 40 * s : 48 * s;
            if (j)
                separator(y);
            if (draw) {
                auto r = D2D1::RectF(x + 4 * s, y + 3 * s, x + w - 4 * s,
                                     y + h - 3 * s);
                if (item.active)
                    FillRounded(r, 10 * s, Alpha(accent, .2f));
                else if (g_panelHover == RowBase + j)
                    FillRounded(r, 10 * s, kHoverFill);
                AddHit(r, RowBase + j);
                // The network in use disconnects on click, one without a
                // profile opens Settings.
                const bool wifi = g_page == Page::Wifi,
                           hover = g_panelHover == RowBase + j;
                PCWSTR action = !wifi || !hover ? nullptr
                                : item.active   ? Tr(L"Disconnect", L"Desligar")
                                : item.key.empty()
                                    ? Tr(L"Settings", L"Definições")
                                    : nullptr;
                if (wifi)
                    symbol(item.signal >= 75   ? 0xE701
                           : item.signal >= 50 ? 0xE874
                           : item.signal >= 25 ? 0xE873
                                               : 0xE872,
                           x + 22 * s, y + h / 2, 16,
                           item.active ? accent : kFg);
                if (action) {
                    Text text;
                    MakeText(text, action, 11.5f * s, 500, 76 * s);
                    PaintText(text, x + w - 14 * s - text.width,
                              InLine(y, h, text), kDim);
                } else if (item.active)
                    label(L"✓", x + w - 28 * s, y, 22 * s, h, 14, accent);
                const float tx = x + (wifi ? 42 : 14) * s;
                label(item.name, tx, item.detail.empty() ? y : y + 4 * s,
                      w - (wifi ? 122 : 46) * s,
                      item.detail.empty() ? h : 22 * s, 12.5f, kFg);
                if (!item.detail.empty())
                    label(item.detail, tx, y + 25 * s, w - (wifi ? 82 : 42) * s,
                          18 * s, 11, kDim);
            }
            y += h;
        }
        y += 10 * s;
    }
    if (total > pageSize) {
        if (g_offset)
            round(PreviousHit, x, 0xE76B);
        label(std::to_wstring(g_offset + 1) + L" – " + std::to_wstring(end) +
                  L" / " + std::to_wstring(total),
              x + w / 2 - 47 * s, y, 95 * s, 30 * s, 12, kDim);
        if (end < total)
            round(MoreHit, x + w - 30 * s, 0xE76C);
        y += 38 * s;
    }
    return y + 8 * s - top;
}

void DragLevel(int x) {
    float width = g_levelTrack.right - g_levelTrack.left;
    if (width > 0)
        SetLevel((x - g_levelTrack.left) / width);
}

float PaintPanelContent(bool draw, float left, float top, float width) {
    g_panelHits.clear();
    g_splitAt = 0;
    if (g_panel == PanelKind::Controls)
        return PaintControls(draw, left, top, width);
    if (g_panel == PanelKind::Calendar)  // the clock's popup, from its tile
        return PaintClockPanel(draw, left, top, width);
    if (g_panel == PanelKind::Weather)
        return wx::PaintPanel(draw, left, top, width);
    if (g_panel == PanelKind::Timer)
        return tmr::PaintPanel(draw, left, top, width);
    return g_panel == PanelKind::Clock
               ? PaintClockPanel(draw, left, top, width)
               : PaintMusicPanel(draw, left, top, width);
}

struct PanelFrame {
    float cardW = 0;
    float cardH = 0;
    float side = 0;  // room for the shadow round the card
    float above = 0;
    float below = 0;
    int winW = 0;
    int winH = 0;
};

PanelFrame MeasurePanel() {
    const float s = Geo().scale;
    PanelFrame f;
    const bool datePopup =
        g_panel == PanelKind::Clock || g_panel == PanelKind::Calendar;
    int width = datePopup && g_settings.twoMonths ? 560
                : datePopup || g_panel == PanelKind::Weather ||
                        g_panel == PanelKind::Timer
                    ? 300
                : g_panel == PanelKind::Music
                    ? 280
                    : 320;  // the music's: the cover fills it
    if (g_panel == PanelKind::Controls)
        width = g_page == Page::Tray        ? 242
                : g_page == Page::Notices   ? 360
                : g_page == Page::Editor    ? kEditorDip
                : g_control == VolumeButton ? 330
                                            : 320;
    if (g_banner)
        width = 380;
    f.cardW = std::round(width * s);
    f.side = std::round(22 * s);
    f.above = std::round(12 * s);
    f.below = std::round(30 * s);
    f.cardH = std::ceil(PaintPanelContent(false, f.side, f.above, f.cardW));
    // Reserve the entire animation in one bitmap and keep the bottom edge
    // anchored.
    if (g_banner)
        f.above += g_expansion.padding(s);
    f.winW = static_cast<int>(f.cardW + 2 * f.side);
    f.winH = static_cast<int>(f.cardH + f.above + f.below);
    return f;
}

// Draws the open panel into its DIB. The card's corners follow the dock's
// radius setting.
D2D1_RECT_F g_panelCard{};  // the card inside the panel window (for the glass)
std::vector<RECT> g_panelParts;  // its two cards, when it is two (the glass)
float g_panelRadius = 0;
GlassShape g_panelGlass;
bool PaintPanelSurface(const PanelFrame& f) {
    const float s = Geo().scale;
    const D2D1_RECT_F card =
        D2D1::RectF(f.side, f.above, f.side + f.cardW, f.above + f.cardH);
    const float radius =
        g_banner
            ? 16 * s
            : std::fmin(16.0f * (g_settings.radius / 18.0f) * s, f.cardW / 2);
    // One card, or two side by side (g_splitAt: the first one's width), as
    // tall as each other.
    std::vector<D2D1_RECT_F> cards{card};
    if (g_splitAt > 0 && g_splitAt + g_splitGap < f.cardW)
        cards = {D2D1::RectF(f.side, f.above, f.side + g_splitAt,
                             f.above + f.cardH),
                 D2D1::RectF(f.side + g_splitAt + g_splitGap, f.above,
                             f.side + f.cardW, f.above + f.cardH)};
    g_panelParts.clear();
    if (cards.size() > 1)
        for (const auto& c : cards)
            g_panelParts.push_back(GlassRect(c));
    for (int attempt = 0; attempt < 2; ++attempt) {
        g_panelCard = card;
        g_panelRadius = radius;
        if (!EnsureSurface(g_panelSurface, f.winW, f.winH) ||
            !EnsureRenderTarget()) {
            return false;
        }
        RECT rc{0, 0, f.winW, f.winH};
        HRESULT hr = g_rt->BindDC(g_panelSurface.dc, &rc);
        if (FAILED(hr)) {
            Wh_Log(L"Panel: BindDC failed (0x%08lX)", hr);
            DropRenderTarget();
            continue;
        }
        g_rt->BeginDraw();
        g_rt->SetTransform(D2D1::Matrix3x2F::Identity());
        g_rt->Clear(D2D1::ColorF(0, 0, 0, 0));
        // A soft shadow round the card, except on Glass dark: there, as on the
        // dock's tiles, nothing darkens the desktop round it.
        if (!g_theme.glass || g_theme.shadowStrength > 0) {
            for (const auto& c : cards) {
                OutsideOnly outside(c, radius, false);
                constexpr int kLayers = 8;
                for (int i = 0; i < kLayers; ++i) {
                    const float grow = (i + 1) * 2.4f * s;
                    FillRounded(
                        D2D1::RectF(c.left - grow * 0.6f,
                                    c.top + 6 * s - grow * 0.3f,
                                    c.right + grow * 0.6f,
                                    c.bottom + 6 * s + grow),
                        radius + grow,
                        Rgba(0, 0, 0,
                             0.11f * (1.0f - static_cast<float>(i) / kLayers)));
                }
            }
        }
        D2D1_COLOR_F album{};
        bool tint = g_panel == PanelKind::Music && AlbumColour(&album, true);
        for (const auto& c : cards) {
            FillRounded(c, radius, tint ? Mix(album, kCard, .18f) : kCard);
            StrokeRounded(c, radius, tint ? Alpha(album, .38f) : kCardLine);
        }
        PaintPanelContent(true, f.side, f.above, f.cardW);
        hr = g_rt->EndDraw();
        if (hr == D2DERR_RECREATE_TARGET) {
            DropRenderTarget();
            continue;
        }
        if (FAILED(hr)) {
            Wh_Log(L"Panel: EndDraw failed (0x%08lX)", hr);
            return false;
        }
        return true;
    }
    return false;
}

// Animate the existing layered-window bitmap. No extra drawing and no timer
// when idle.
constexpr UINT_PTR kFadeTimer = 70, kBannerTimer = 71;
struct Fade {
    ULONGLONG start = 0;
    float opacity = 1, initial = 0, travel = 0;
    bool out = false;
};
Fade g_fade;
bool AnimationEnabled() {
    BOOL enabled = TRUE;
    return g_settings.animations &&
           SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &enabled, 0) &&
           enabled;
}
void ExpandBanner(bool open) {
    auto& motion = g_expansion;
    if (!g_banner || motion.opening == open)
        return;
    motion.opening = open;
    motion.last = GetTickCount64();
    if (!AnimationEnabled() ||
        !SetTimer(g_panelWnd, kExpandTimer, 15, nullptr)) {
        KillTimer(g_panelWnd, kExpandTimer);
        motion.phase = open ? 1.f : 0.f;
    }
}
void ExpansionTick(ULONGLONG now) {
    if (!g_banner)
        return;
    auto& motion = g_expansion;
    float dt = float(now - motion.last);
    motion.last = now;
    motion.phase = std::clamp(
        motion.phase + dt / (motion.opening ? 210.f : -165.f), 0.f, 1.f);
    if (motion.phase == (motion.opening ? 1.f : 0.f))
        KillTimer(g_panelWnd, kExpandTimer);
    RedrawPanel();
}
void PresentPanel() {
    if (!g_panelWnd || !g_panelSurface.dib)
        return;
    POINT src{}, pos = g_panelPos;
    pos.y += LONG(std::lround((1 - g_fade.opacity) * g_fade.travel));
    SIZE size{g_panelSurface.w, g_panelSurface.h};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, BYTE(std::lround(255 * g_fade.opacity)),
                        AC_SRC_ALPHA};
    if (!UpdateLayeredWindow(g_panelWnd, nullptr, &pos, &size,
                             g_panelSurface.dc, &src, 0, &blend, ULW_ALPHA))
        Wh_Log(L"Panel: UpdateLayeredWindow failed (%lu)", GetLastError());
    SetGlass(g_panelWnd, g_panelGlass, g_theme.glass, GlassRect(g_panelCard),
             int(std::lround(g_panelRadius)), &pos, g_fade.opacity, INT_MAX,
             g_panelParts);
}
float Ease(float t, bool out, float initial) {
    t = std::clamp(t, 0.f, 1.f);
    return out ? initial * (1 - t * t) : 1 - (1 - t) * (1 - t) * (1 - t);
}
void FadeTick() {
    if (!g_fade.start)
        return;
    float elapsed = float(GetTickCount64() - g_fade.start);
    float t = elapsed / (g_fade.out          ? 135.f
                         : g_fade.travel > 0 ? 215.f
                                             : 155.f);
    g_fade.opacity = Ease(t, g_fade.out, g_fade.initial);
    PresentPanel();
    if (t >= 1) {
        KillTimer(g_panelWnd, kFadeTimer);
        g_fade.start = 0;
        if (g_fade.out) {
            ShowWindow(g_panelWnd, SW_HIDE);
            HideGlass(g_panelGlass);
        }
    }
}
void BeginFade(bool out, bool slide) {
    KillTimer(g_panelWnd, kFadeTimer);
    g_fade.out = out;
    g_fade.initial = out ? g_fade.opacity : 0;
    g_fade.travel = slide ? 18 * Geo().scale : 0;
    if (AnimationEnabled() && (!out || g_fade.initial > 0) &&
        SetTimer(g_panelWnd, kFadeTimer, 15, nullptr)) {
        g_fade.start = GetTickCount64();
        g_fade.opacity = g_fade.initial;
    } else {
        g_fade.start = 0;
        g_fade.opacity = out ? 0 : 1;
        if (out) {
            ShowWindow(g_panelWnd, SW_HIDE);
            HideGlass(g_panelGlass);
        }
    }
}

// Measures, places (centred over its tile, inside the screen) and draws the
// open panel.
LONG ToastCenter() {
    return Geo().shown.x +
           std::lround((Geo().bar.left + Geo().bar.right) * .5f);
}
LONG ToastBottom() {
    return Geo().shown.y + std::lround(Geo().bar.top - 16 * Geo().scale);
}
// A separate click-through window keeps sliders usable while their values
// change.
constexpr UINT_PTR kFeedbackFrame = 22, kFeedbackEnd = 23, kBluetoothPoll = 24;
struct FeedbackState {
    HWND wnd = nullptr;
    Surface image;
    ULONGLONG start = 0;
    bool leaving = false;
    float opacity = 0, from = 0;
    GlassShape glass;  // the pill's own glass (Glass themes)
    D2D1_RECT_F pill{};
} g_feedback;

void PlaceFeedback() {
    auto& h = g_feedback;
    if (!h.wnd || !h.image.dib)
        return;
    float s = Geo().scale;
    LONG x = ToastCenter() - h.image.w / 2, bottom = ToastBottom();
    if (g_panel != PanelKind::None && g_panelSurface.dib &&
        x < g_panelPos.x + g_panelSurface.w && x + h.image.w > g_panelPos.x)
        bottom = std::min(
            bottom,
            g_panelPos.y +
                std::lround(2 * s + (g_banner ? g_expansion.padding(s) : 0)));
    POINT pos{x, bottom - std::lround(64 * s) +
                     std::lround((1 - h.opacity) * 14 * s)},
        src{};
    SIZE size{h.image.w, h.image.h};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, BYTE(std::lround(255 * h.opacity)),
                        AC_SRC_ALPHA};
    UpdateLayeredWindow(h.wnd, nullptr, &pos, &size, h.image.dc, &src, 0,
                        &blend, ULW_ALPHA);
    SetGlass(h.wnd, h.glass, g_theme.glass, GlassRect(h.pill),
             int(std::lround(22 * s)), &pos, h.opacity);
}
void FeedbackFrame() {
    auto& h = g_feedback;
    float t = AnimationEnabled() ? float(GetTickCount64() - h.start) /
                                       (h.leaving ? 135.f : 190.f)
                                 : 1;
    h.opacity = h.leaving ? Ease(t, true, h.from)
                          : h.from + (1 - h.from) * Ease(t, false, 0);
    PlaceFeedback();
    if (t >= 1) {
        KillTimer(g_wnd.load(), kFeedbackFrame);
        if (h.leaving && h.wnd) {
            ShowWindow(h.wnd, SW_HIDE);
            HideGlass(h.glass);
        }
    }
}
void StopFeedback() {
    if (auto wnd = g_wnd.load()) {
        KillTimer(wnd, kFeedbackFrame);
        KillTimer(wnd, kFeedbackEnd);
    }
    DropGlass(g_feedback.glass);
    if (g_feedback.wnd)
        DestroyWindow(g_feedback.wnd);
    ReleaseSurface(g_feedback.image);
    g_feedback = {};
}
void ShowFeedback(Feedback kind, int value, const String& device) {
    if (!g_haveGeo || g_fullscreen || g_settings.hidden[kTileControls] ||
        !g_wnd.load())
        return;
    bool bt = kind == Feedback::Bluetooth;
    if (bt && (!g_settings.showBanners || QuietHours(false) > 0))
        return;
    auto& h = g_feedback;
    if (!h.wnd)
        h.wnd =
            CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST |
                                WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
                            L"STATIC", L"", WS_POPUP, 0, 0, 1, 1, nullptr,
                            nullptr, ThisModule(), nullptr);
    if (!h.wnd)
        return;
    float s = Geo().scale;
    Text title, detail;
    bool mute = kind == Feedback::Volume && g_muted;
    if (bt) {
        MakeText(title, Tr(L"Connected", L"Ligado"), 13 * s, 600, 100 * s);
        MakeText(detail, device, 13 * s, 500, 340 * s);  // every device
    } else
        MakeText(detail,
                 mute ? Tr(L"Muted", L"Mudo") : std::to_wstring(value) + L"%",
                 13 * s, 600, 52 * s, kTabular);
    float w = bt ? std::ceil(73 * s + title.width + detail.width) : 262 * s;
    int iw = int(std::ceil(w + 32 * s)), ih = int(std::ceil(76 * s));
    if (!EnsureSurface(h.image, iw, ih) || !EnsureRenderTarget())
        return;
    RECT bounds{0, 0, iw, ih};
    if (FAILED(g_rt->BindDC(h.image.dc, &bounds)))
        return;
    g_rt->BeginDraw();
    g_rt->SetTransform(D2D1::Matrix3x2F::Identity());
    g_rt->Clear(D2D1::ColorF(0, 0, 0, 0));
    float l = 16 * s, t = 12 * s, cy = t + 22 * s, cx = l + 26 * s;
    h.pill = {l, t, l + w, t + 44 * s};
    // A soft shadow round the pill, except on Glass dark (as on its dock).
    if (!g_theme.glass || g_theme.shadowStrength > 0) {
        OutsideOnly outside(h.pill, 22 * s, false);
        for (int i = 1; i <= 7; ++i) {
            float d = i * 1.6f * s;
            FillRounded({l - d, t + 4 * s - d, l + w + d, t + 48 * s + d},
                        22 * s + d, Rgba(0, 0, 0, .065f));
        }
    }
    FillRounded({l, t, l + w, t + 44 * s}, 22 * s, kCard);
    StrokeRounded({l, t, l + w, t + 44 * s}, 22 * s, kCardLine);
    auto accent = AccentColour();
    if (bt) {
        auto line = [&](float x, float y, float a, float b) {
            g_rt->DrawLine({cx + x * s, cy + y * s}, {cx + a * s, cy + b * s},
                           g_brush, 1.8f * s);
        };
        g_brush->SetColor(accent);
        line(-6, -5, 5, 5);
        line(5, 5, 0, 10);
        line(0, 10, 0, -10);
        line(0, -10, 5, -5);
        line(5, -5, -6, 5);
        PaintText(title, l + 47 * s, cy - title.height / 2, kFg);
        PaintText(detail, l + 57 * s + title.width, cy - detail.height / 2,
                  kDim);
    } else {
        if (kind == Feedback::Volume)
            ControlGlyph(VolumeButton, {cx, cy}, 20 * s, mute ? kDim : accent);
        else {
            g_brush->SetColor(accent);
            g_rt->DrawEllipse(D2D1::Ellipse({cx, cy}, 4.6f * s, 4.6f * s),
                              g_brush, 1.8f * s);
            for (int i = 0; i < 8; i++) {
                float dx = s * std::cos(i * .785398f),
                      dy = s * std::sin(i * .785398f);
                g_rt->DrawLine({cx + 7 * dx, cy + 7 * dy},
                               {cx + 10 * dx, cy + 10 * dy}, g_brush, 1.7f * s);
            }
        }
        float a = l + 47 * s, b = l + w - 64 * s;
        FillRounded({a, cy - 3 * s, b, cy + 3 * s}, 3 * s, kTrack);
        if (!mute && value > 0)
            FillRounded({a, cy - 3 * s, a + (b - a) * value / 100, cy + 3 * s},
                        3 * s, accent);
        PaintText(detail, l + w - 16 * s - detail.width, cy - detail.height / 2,
                  kFg);
    }
    if (FAILED(g_rt->EndDraw())) {
        DropRenderTarget();
        return;
    }
    HWND wnd = g_wnd.load();
    if (!IsWindowVisible(h.wnd) || h.leaving) {
        h.start = GetTickCount64();
        h.from = h.opacity;
        h.leaving = false;
        SetTimer(wnd, kFeedbackFrame, 15, nullptr);
    }
    FeedbackFrame();
    SetWindowPos(h.wnd, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
    PlaceFeedback();  // the glass goes back under the indicator
    SetTimer(wnd, kFeedbackEnd, bt ? 3500 : 1500, nullptr);
}
// Compare paired devices on the worker, using the same merged classic/LE list
// as the panel.
bool g_btBusy = false, g_btReady = false, g_btAgain = false;
unsigned g_btEpoch = 0;
std::vector<String> g_connected;
std::vector<String> g_connections;  // connected since the last banner
// One banner for every device connected now: the ones just connected first,
// then the ones that already were ("AirPods, Keyboard, Mouse").
void NextConnection() {
    if (g_connections.empty() ||
        (g_feedback.wnd && IsWindowVisible(g_feedback.wnd)))
        return;
    String all;
    auto add = [&](const String& name) {
        if (!all.empty())
            all += L", ";
        all += name;
    };
    for (const auto& name : g_connections)
        add(name);
    for (const auto& name : g_connected)
        if (std::find(g_connections.begin(), g_connections.end(), name) ==
            g_connections.end())
            add(name);
    g_connections.clear();
    ShowFeedback(Feedback::Bluetooth, 0, all);
}
void CheckConnections() {
    if (g_settings.hidden[kTileControls] || !g_settings.showBanners)
        return;
    if (g_btBusy) {
        g_btAgain = true;
        return;
    }  // read once more when this one ends
    g_btAgain = false;
    g_btBusy = Enqueue([epoch = g_btEpoch] {
        Model devices;
        bool ok = false;
        try {
            BluetoothList(devices);
            ok = true;
        } catch (...) {
        }
        ReturnResult([epoch, ok, devices = std::move(devices)]() mutable {
            if (epoch != g_btEpoch)
                return;
            g_btBusy = false;
            const bool again = std::exchange(g_btAgain, false);
            if (!ok) {
                if (again)
                    CheckConnections();
                return;
            }
            std::vector<String> names;
            for (auto& row : devices.rows)
                if (row.active)
                    names.push_back(row.name);
            if (g_btReady && !g_fullscreen)
                for (auto& name : names) {
                    if (std::find(g_connected.begin(), g_connected.end(),
                                  name) == g_connected.end() &&
                        std::find(g_connections.begin(), g_connections.end(),
                                  name) == g_connections.end())
                        g_connections.push_back(name);
                }
            std::erase_if(g_connections, [&](auto& n) {
                return std::find(names.begin(), names.end(), n) == names.end();
            });
            g_btReady = true;
            g_connected = std::move(names);
            if (g_panel == PanelKind::Controls && g_page == Page::Bluetooth &&
                !g_pending && g_model.bluetooth == 1 &&
                g_panelPress == kHitNone) {
                g_model.rows = std::move(devices.rows);
                if (g_offset >= int(g_model.rows.size()))
                    g_offset = 0;
                RedrawPanel();
            }
            NextConnection();
            if (again)
                CheckConnections();
        });
    });
}
// Windows tells us when a paired device connects or disconnects (a
// DeviceWatcher per list, asking for IsConnected so its changes raise Updated);
// then the list is read once, 300 ms after the last change. Nothing runs while
// nothing changes.
constexpr UINT kWmBluetooth = WM_APP + 17;
struct BtWatch {
    winrt::Windows::Devices::Enumeration::DeviceWatcher watcher{nullptr};
    winrt::event_token added{}, updated{}, removed{};
};
[[clang::no_destroy]] std::vector<BtWatch> g_btWatches;
void StopBluetoothWatch() {
    for (auto& w : g_btWatches) {
        try {
            w.watcher.Added(w.added);
            w.watcher.Updated(w.updated);
            w.watcher.Removed(w.removed);
            auto status = w.watcher.Status();
            using St =
                winrt::Windows::Devices::Enumeration::DeviceWatcherStatus;
            if (status == St::Started || status == St::EnumerationCompleted)
                w.watcher.Stop();
        } catch (...) {
        }
    }
    g_btWatches.clear();
}
bool StartBluetoothWatch() {
    namespace bt = winrt::Windows::Devices::Bluetooth;
    namespace en = winrt::Windows::Devices::Enumeration;
    auto changed = [](auto const&, auto const&) {
        if (auto h = g_wnd.load())
            PostMessageW(h, kWmBluetooth, 0, 0);
    };
    try {
        auto props = winrt::single_threaded_vector<winrt::hstring>(
            {L"System.Devices.Aep.IsConnected"});
        for (auto selector :
             {bt::BluetoothDevice::GetDeviceSelectorFromPairingState(true),
              bt::BluetoothLEDevice::GetDeviceSelectorFromPairingState(true)}) {
            BtWatch w;
            w.watcher = en::DeviceInformation::CreateWatcher(
                selector, props,
                en::DeviceInformationKind::AssociationEndpoint);
            w.added = w.watcher.Added(changed);
            w.updated = w.watcher.Updated(changed);
            w.removed = w.watcher.Removed(changed);
            w.watcher.Start();
            g_btWatches.push_back(std::move(w));
        }
        return true;
    } catch (winrt::hresult_error const& e) {
        Wh_Log(
            L"Bluetooth: no device watcher (0x%08lX); connection banners need "
            L"a look every 3 s",
            static_cast<unsigned long>(e.code()));
    } catch (...) {
        Wh_Log(
            L"Bluetooth: no device watcher; connection banners need a look "
            L"every 3 s");
    }
    StopBluetoothWatch();
    return false;
}
void WatchConnections(bool enable) {
    ++g_btEpoch;
    g_btReady = g_btBusy = g_btAgain = false;
    g_connected.clear();
    g_connections.clear();
    StopBluetoothWatch();
    if (auto wnd = g_wnd.load()) {
        KillTimer(wnd, kBluetoothPoll);
        if (enable && !g_settings.hidden[kTileControls] &&
            g_settings.showBanners) {
            // Only if Windows cannot tell us: then a look every 3 s.
            if (!StartBluetoothWatch())
                SetTimer(wnd, kBluetoothPoll, 3000, nullptr);
            CheckConnections();
        }
    }
}
void RedrawPanel() {
    if (g_panel == PanelKind::None || !g_panelWnd || !g_haveGeo ||
        Geo().tiles.size() <= kTileMusic) {
        return;
    }
    const float s = Geo().scale;
    const PanelFrame f = MeasurePanel();
    auto tile = Geo().tiles[g_panel == PanelKind::Clock      ? kTileClock
                            : g_panel == PanelKind::Calendar ? kTileCalendar
                            : g_panel == PanelKind::Weather  ? kTileWeather
                            : g_panel == PanelKind::Timer    ? kTileTimer
                                                             : kTileMusic];
    if (g_panel == PanelKind::Controls && g_page == Page::Editor)
        tile = Geo().bar;
    else if (g_panel == PanelKind::Controls) {
        auto& order = g_settings.controls;
        auto found = std::find(order.begin(), order.end(), g_control);
        if (found == order.end())
            return;
        tile = ControlRect(static_cast<int>(found - order.begin()));
    }
    const LONG margin = static_cast<LONG>(std::lround(8 * s));
    LONG cardLeft =
        Geo().shown.x +
        static_cast<LONG>((tile.left + tile.right) / 2 - f.cardW / 2);
    if (g_banner)
        cardLeft = ToastCenter() - std::lround(f.cardW / 2);
    cardLeft = std::clamp(
        cardLeft, Geo().monitor.left + margin,
        std::max(Geo().monitor.left + margin,
                 Geo().monitor.right - margin - static_cast<LONG>(f.cardW)));
    const LONG cardBottom =
        g_banner ? ToastBottom()
                 : Geo().shown.y + static_cast<LONG>(Geo().bar.top) - margin;
    g_panelPos = POINT{
        cardLeft - static_cast<LONG>(f.side),
        cardBottom - static_cast<LONG>(f.cardH) - static_cast<LONG>(f.above)};
    if (!PaintPanelSurface(f)) {
        return;
    }
    PresentPanel();
    if (g_feedback.wnd && IsWindowVisible(g_feedback.wnd))
        PlaceFeedback();
}

// ---- The clock's second ----
//
// One timer, set each time for the next whole second (or the next minute when
// nothing on screen shows seconds). Off while the dock is hidden and no panel
// is open.

bool WantsSeconds() {
    if (g_panel == PanelKind::Clock || g_panel == PanelKind::Calendar) {
        return true;
    }
    const bool shown = DockShown();
    // The timer counts down on screen only while it is seen.
    if (tmr::Ticking() &&
        ((shown && !g_settings.hidden[kTileTimer]) || g_panel == PanelKind::Timer))
        return true;
    if (shown && !g_settings.hidden[kTileClock] && g_settings.secondsRing) {
        return true;
    }
    return ProgressMoving() && ((shown && !g_settings.hidden[kTileMusic] &&
                                 g_settings.format != Settings::Compact) ||
                                g_panel == PanelKind::Music);
}

void ScheduleTick() {
    HWND wnd = g_wnd.load();
    if (!wnd) {
        return;
    }
    if (g_panel != PanelKind::Clock && g_panel != PanelKind::Calendar &&
        g_panel != PanelKind::Music && g_panel != PanelKind::Timer &&
        (!DockShown() ||
         (g_settings.hidden[kTileClock] && g_settings.hidden[kTileCalendar] &&
          g_settings.hidden[kTileWeather] && !WantsSeconds()))) {
        KillTimer(wnd, kTimerTick);
        return;
    }
    SYSTEMTIME st;
    GetLocalTime(&st);
    UINT ms = 1000 - st.wMilliseconds;
    if (!WantsSeconds()) {
        ms += (59 - st.wSecond) * 1000;
    }
    SetTimer(wnd, kTimerTick, ms + 15,
             nullptr);  // just after the boundary, never before
}

void OnTick() {
    const SYSTEMTIME before = g_now;
    GetLocalTime(&g_now);
    const bool minute = before.wMinute != g_now.wMinute ||
                        before.wHour != g_now.wHour ||
                        before.wDay != g_now.wDay;
    if (DockShown()) {
        RedrawTiles(g_settings.secondsRing || minute,
                    ProgressMoving() && g_settings.format != Settings::Compact,
                    false, false, tmr::Ticking());
    }
    if (minute)
        cal::OnMinute(before.wDay != g_now.wDay);
    if (minute && !g_settings.hidden[kTileWeather])
        wx::OnMinute();
    if (minute && g_panel == PanelKind::Calendar)
        RedrawPanel();
    if (g_panel == PanelKind::Clock || g_panel == PanelKind::Calendar ||
        (g_panel == PanelKind::Music && (ProgressMoving() || minute)) ||
        (g_panel == PanelKind::Timer && tmr::Ticking())) {
        RedrawPanel();
    }
    ScheduleTick();
}

// ---- Panel window ----

void ClosePanel() {
    if (g_panel == PanelKind::None) {
        return;
    }
    const bool slide =
        g_panel == PanelKind::Controls && g_page == Page::Notices;
    KillTimer(g_panelWnd, kBannerTimer);
    KillTimer(g_panelWnd, kExpandTimer);
    g_expansion = {};
    g_banner = false;
    ++g_epoch;
    g_model = {};
    g_page = Page::Home;
    g_pending = false;
    g_offset = 0;
    KillTimer(g_wnd.load(), kRefreshDevices);
    if (g_dragRow >= 0 || g_dragLight) {
        g_dragRow = g_insert = -1;
        g_dragLight = false;
        if (GetCapture() == g_panelWnd)
            ReleaseCapture();
    }
    g_panel = PanelKind::None;  // first: hiding it deactivates it, which calls
                                // us again
    if (g_feedback.wnd && IsWindowVisible(g_feedback.wnd))
        PlaceFeedback();
    if (g_seeking || g_dragLevel) {
        g_seeking = g_dragLevel = false;
        ReleaseCapture();
    }
    if (g_panelWnd)
        BeginFade(true, slide);
    ScheduleTick();
    HWND wnd = g_wnd.load();
    if (wnd && g_settings.autoHide && !CursorOverDock()) {
        SetTimer(wnd, kTimerHide, kHideDelayMs, nullptr);
    }
}

void OnPanelAction(int id) {
    // The clock and the calendar share their popup: the calendar's own
    // buttons there, the months' below with the clock's.
    if ((g_panel == PanelKind::Calendar || g_panel == PanelKind::Clock) &&
        id >= 900 && id < 950) {
        cal::OnAction(id);
        return;
    }
    if (g_panel == PanelKind::Weather) {
        wx::OnAction(id);
        return;
    }
    if (g_panel == PanelKind::Timer) {
        tmr::OnAction(id);
        return;
    }
    if (g_panel == PanelKind::Controls) {
        if (g_banner && (id == RemoveBase || id == BackHit) &&
            !g_model.rows.empty()) {
            Entry item = g_model.rows.front();
            ClosePanel();
            Enqueue([item] {
                Model ignored;
                try {
                    ReadNotices(ignored, {item});
                } catch (...) {
                }
                ReturnResult([] { RefreshBadge(); });
            });
            return;
        }
        if (g_banner && id != RowBase)
            return;
        if (id == BackHit) {
            Go(Page::Home);
            return;
        }
        if (id == EditHit) {
            ShowEditor();
            return;
        }
        if (id == NativeNoticesHit) {
            ClosePanel();
            PressKeys({VK_LWIN, 'N'});
            return;
        }
        if (id == MuteHit) {
            if (g_audioReady && FAILED(g_volume->SetMute(!g_muted, nullptr)))
                Wh_Log(L"Controls: mute failed");
            return;
        }
        if (id == WindhawkHit) {
            // Start windhawk.exe again to show its window. On 1.x the dock runs
            // inside it; on 2.0 in a helper (windhawk-mod.exe), so look for
            // windhawk.exe beside the host and in the folders above it.
            WCHAR host[MAX_PATH]{};
            const DWORD n = GetModuleFileNameW(nullptr, host, ARRAYSIZE(host));
            ClosePanel();
            if (!n || n >= ARRAYSIZE(host)) {
                Wh_Log(L"Editor: Windhawk's path unavailable (%lu)",
                       GetLastError());
                return;
            }
            String path, dir = host;
            for (int up = 0; up < 3 && path.empty(); ++up) {
                const size_t cut = dir.find_last_of(L"\\/");
                if (cut == String::npos)
                    break;
                dir.resize(cut);  // one folder up
                const String exe = dir + L"\\windhawk.exe";
                if (GetFileAttributesW(exe.c_str()) != INVALID_FILE_ATTRIBUTES)
                    path = exe;
            }
            if (path.empty()) {
                Wh_Log(L"Editor: windhawk.exe not found near %s", host);
                return;
            }
            auto done = reinterpret_cast<INT_PTR>(ShellExecuteW(
                nullptr, L"open", path.c_str(), nullptr, nullptr, SW_SHOWNORMAL));
            if (done <= 32)
                Wh_Log(L"Editor: could not open Windhawk (%ld)", long(done));
            return;
        }
        if (id >= SnipHit &&
            id <= CableHit) {  // a shortcut: opens its app and closes the panel
            DockApp app;
            app.launch = kCenterShortcuts[id - SnipHit].launch;
            ClosePanel();
            LaunchApp(app);
            return;
        }
        if (g_pending && id != SoundHit && id != PowerHit && id != SessionHit &&
            id != WifiHit && id != BluetoothHit)
            return;
        if (g_page == Page::Editor) {
            g_model.info.clear();
            if (id == ResetHit) {
                g_center = {};
                Wh_DeleteValue(kCenterValue);
                g_batteryLook = BatteryIcon;
                Wh_DeleteValue(kBatteryValue);
                SaveLayout(LayoutChoice(g_base));
                return;
            }
            if ((id >= CenterBase && id < CenterBase + int(kCenterItems)) ||
                (id >= PowerModeBase && id < PowerModeBase + 3)) {
                CenterChoice choice = g_center;
                if (id < PowerModeBase)
                    choice.mask ^= 1 << (id - CenterBase);
                else
                    choice.power = id - PowerModeBase;
                if (!Wh_SetBinaryValue(kCenterValue, &choice, sizeof(choice))) {
                    g_model.info = Tr(L"Could not save the change",
                                      L"Não foi possível guardar a alteração");
                    RedrawPanel();
                    return;
                }
                g_center = choice;
                // "Screen on" ends with its button, as it does when the Command
                // Center goes.
                if (g_keepAwake && !(g_center.mask & (1 << CenterScreen)) &&
                    SetThreadExecutionState(ES_CONTINUOUS))
                    g_keepAwake = false;
                RedrawPanel();
                return;
            }
            if (id >= BatteryLookBase &&
                id <= BatteryLookBase + int(BatteryNumber)) {
                const int look = id - BatteryLookBase;
                if (!Wh_SetBinaryValue(kBatteryValue, &look, sizeof(look))) {
                    g_model.info = Tr(L"Could not save the change",
                                      L"Não foi possível guardar a alteração");
                } else {
                    g_batteryLook = look;
                    RedrawTiles(false, false, true);
                }
                RedrawPanel();
                return;
            }
            if (id >= ToggleBase && id < ToggleBase + kWidgets + 5) {
                ToggleEntry(id - ToggleBase);
                return;
            }
            RedrawPanel();
            return;
        }
        int total = int(g_model.rows.size()), step = PageSize(g_page);
        if (id == MoreHit || id == PreviousHit) {
            int offset = g_offset + (id == MoreHit ? step : -step);
            if (offset >= 0 && offset < total)
                g_offset = offset;
            RedrawPanel();
            return;
        }
        if (id >= RowBase && id < GroupBase + step) {
            int index = g_offset + (id % 100);
            if (index >= total)
                return;
            Entry e = g_model.rows[index];
            if (g_page == Page::Tray) {
                TrayClick(e, false);
                return;
            }
            if (g_page == Page::Session) {
                ClosePanel();
                if (!Enqueue([kind = e.id] { RunSession(kind); }))
                    Wh_Log(L"Power: worker unavailable");
                return;
            }
            if (g_page == Page::Notices) {
                if (id >= RemoveBase) {
                    std::vector<Entry> remove;
                    if (id >= GroupBase) {
                        for (auto& r : g_model.rows)
                            if (r.key == e.key && r.name == e.name)
                                remove.push_back(r);
                    } else
                        remove.push_back(e);
                    LoadPage(Page::Notices, {}, -1, -1, remove);
                } else {
                    if (!e.key.empty() &&
                        e.key.find_first_of(L"/\\:") == String::npos) {
                        auto app = PlayerApp(e.key);
                        app.launch = L"shell:AppsFolder\\" + e.key;
                        ClosePanel();
                        LaunchApp(app);
                        return;
                    }
                    g_model.info = Tr(L"Cannot open this app",
                                      L"Não foi possível abrir esta aplicação");
                }
            } else if (g_page == Page::Wifi && !e.active && e.key.empty()) {
                DockApp settings;  // a new network needs its password: Windows
                                   // asks for it there
                settings.launch = L"ms-settings:network-wifi";
                ClosePanel();
                LaunchApp(settings);
                return;
            } else if (g_page != Page::Bluetooth &&
                       (!e.active || g_page == Page::Wifi))
                LoadPage(g_page, e);
            RedrawPanel();
            return;
        }
        switch (id) {
            case WifiHit:
                Go(Page::Wifi);
                return;
            case BluetoothHit:
                Go(Page::Bluetooth);
                return;
            case WifiToggle:
                RadioChange(0);
                return;
            case BtToggle:
                RadioChange(1);
                return;
            case PowerHit:
                Go(Page::Power);
                return;
            case SessionHit:
                Go(Page::Session);
                return;
            case SoundHit:
                Go(Page::Outputs);
                return;
            case ReloadHit:
                LoadPage(g_page);
                break;
            case ClearHit:
                LoadPage(Page::Notices, {}, -1, -1, g_model.rows);
                break;
            case ConsentHit:
                RequestAlerts();
                break;
            case AwakeHit:
                if (SetThreadExecutionState(
                        !g_keepAwake ? ES_CONTINUOUS | ES_SYSTEM_REQUIRED |
                                           ES_DISPLAY_REQUIRED
                                     : ES_CONTINUOUS))
                    g_keepAwake = !g_keepAwake;
                else {
                    g_model.info = Tr(L"Screen on unavailable",
                                      L"Ecrã ligado indisponível");
                    break;
                }
                // Said once in words: the round button alone does not tell what
                // it keeps on.
                g_model.info = g_keepAwake ? Tr(L"The PC and the screen stay "
                                                L"on until you turn this off",
                                                L"O PC e o ecrã não se "
                                                L"desligam até desligares isto")
                                           : L"";
                break;
            case QuietHit:
                g_model.quiet = QuietHours(true);
                g_model.info = g_model.quiet < 0
                                   ? Tr(L"Do not disturb unavailable",
                                        L"Não incomodar indisponível")
                                   : L"";
                break;
        }
        RedrawPanel();
        return;
    }
    switch (id) {
        case kHitPrevMonth:
            --g_monthOffset;
            RedrawPanel();
            return;
        case kHitNextMonth:
            ++g_monthOffset;
            RedrawPanel();
            return;
        case kHitMonthLabel:
            g_monthOffset = 0;
            RedrawPanel();
            return;
        case kHitClockSettings: {  // Windows' date and time settings
            DockApp settings;
            settings.launch = L"ms-settings:dateandtime";
            ClosePanel();
            LaunchApp(settings);
            return;
        }
        case kHitPrev:
            SendMusicCommand({MusicAction::Previous});
            return;
        case kHitPlay:
            SendMusicCommand({MusicAction::PlayPause});
            return;
        case kHitNext:
            SendMusicCommand({MusicAction::Next});
            return;
    }
    if (id >= kHitOther &&
        id - kHitOther < static_cast<int>(g_music.others.size())) {
        SendMusicCommand(
            {MusicAction::Select, 0, g_music.others[id - kHitOther].appId});
    }
}

void UpdateSeek(int x) {
    const float w = g_seekTrack.right - g_seekTrack.left;
    g_seekFrac =
        w > 0 ? std::clamp((x - g_seekTrack.left) / w, 0.0f, 1.0f) : 0.0f;
    RedrawPanel();
}

void DragLight(int x) {
    auto& t = g_lightTrack;
    if (t.right <= t.left)
        return;
    // Steps of 10%: laptop panels only have a few levels, so anything finer
    // jumped back.
    const float frac = std::clamp((x - t.left) / (t.right - t.left), 0.f, 1.f);
    g_model.brightness = int(std::lround(frac * 10)) * 10;
    ShowFeedback(Feedback::Light, g_model.brightness);
    RedrawPanel();
}
namespace lmenu {
bool IsMenu(HWND);
bool Open();
}  // namespace lmenu
LRESULT CALLBACK PanelWndProc(HWND hwnd,
                              UINT msg,
                              WPARAM wParam,
                              LPARAM lParam) {
    if (msg == WM_TIMER && wParam == kExpandTimer) {
        ExpansionTick(GetTickCount64());
        return 0;
    }
    if (msg == WM_TIMER && wParam == kFadeTimer) {
        FadeTick();
        return 0;
    }
    if (msg == WM_TIMER && wParam == kBannerTimer) {
        KillTimer(hwnd, kBannerTimer);
        if (g_banner) {
            ClosePanel();
            ShowNextNotice();
        }
        return 0;
    }
    if (g_panel == PanelKind::None) {
        if (msg == WM_NCHITTEST)
            return HTTRANSPARENT;
        if (msg == WM_MOUSEACTIVATE)
            return MA_NOACTIVATE;
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
    switch (msg) {
        case WM_MOUSEMOVE: {
            const int x = GET_X_LPARAM(lParam);
            if (g_banner && !g_panelTracking)
                SetTimer(hwnd, kBannerTimer, 5000, nullptr);
            if (!g_panelTracking) {
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                g_panelTracking = TrackMouseEvent(&tme) != FALSE;
                if (g_banner && g_panelTracking)
                    KillTimer(hwnd, kBannerTimer);
            }
            if (g_dragRow >= 0) {
                int row = PanelHitAt(x, GET_Y_LPARAM(lParam));
                row -= row >= DragBase ? DragBase : ToggleBase;
                if (row >= 0 && row < kWidgets + g_edit.count &&
                    (row < kWidgets) == (g_dragRow < kWidgets) &&
                    row != g_insert) {
                    g_insert = row;
                    g_dragMoved = true;
                    RedrawPanel();
                }
                return 0;
            }
            if (g_dragLight) {
                DragLight(x);
                return 0;
            }
            if (g_dragLevel) {
                DragLevel(x);
                return 0;
            }
            if (g_seeking) {
                UpdateSeek(x);
                return 0;
            }
            const int hover = PanelHitAt(x, GET_Y_LPARAM(lParam));
            if (hover != g_panelHover) {
                g_panelHover = hover;
                if (g_banner)
                    ExpandBanner(hover != kHitNone);
                RedrawPanel();
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            if (g_banner) {
                ExpandBanner(false);
                SetTimer(hwnd, kBannerTimer, 5000, nullptr);
            }
            g_panelTracking = false;
            if (g_panelHover != kHitNone && !g_seeking) {
                g_panelHover = kHitNone;
                RedrawPanel();
            }
            return 0;
        case WM_CONTEXTMENU:
        case WM_RBUTTONUP: {
            if (g_panel == PanelKind::Controls && g_page == Page::Tray &&
                !g_pending) {
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                if (msg == WM_CONTEXTMENU) {
                    if (lParam == -1)
                        GetCursorPos(&pt);
                    if (!ScreenToClient(hwnd, &pt))
                        return 0;
                }
                int i = PanelHitAt(pt.x, pt.y) - RowBase;
                if (i >= 0 && i < PageSize(Page::Tray) &&
                    g_offset + i < int(g_model.rows.size()) &&
                    ClientToScreen(hwnd, &pt))
                    TrayClick(g_model.rows[g_offset + i], true, pt);
            }
            return 0;
        }
        case WM_LBUTTONDOWN: {
            const int id =
                PanelHitAt(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            if (g_panel == PanelKind::Controls && g_page == Page::Editor &&
                id >= DragBase && id < DragBase + kWidgets + 5) {
                g_insert = g_dragRow = id - DragBase;
                g_dragMoved = false;
                g_model.info.clear();
                SetCapture(hwnd);
                RedrawPanel();
                return 0;
            }
            if (id == BrightHit && !g_pending) {
                g_dragLight = true;
                SetCapture(hwnd);
                DragLight(GET_X_LPARAM(lParam));
                return 0;
            }
            if (id == LevelHit && g_audioReady) {
                g_dragLevel = true;
                SetCapture(hwnd);
                DragLevel(GET_X_LPARAM(lParam));
                return 0;
            }
            if (id == kHitSeek && g_music.canSeek) {
                g_seeking = true;
                SetCapture(hwnd);
                UpdateSeek(GET_X_LPARAM(lParam));
                return 0;
            }
            g_panelPress = id;
            return 0;
        }
        case WM_MOUSEWHEEL:
            if (g_panel == PanelKind::Controls) {
                POINT p{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                ScreenToClient(hwnd, &p);
                int zone = PanelHitAt(p.x, p.y);
                if (zone == BrightHit && !g_pending) {
                    int now = int(std::lround(g_model.brightness / 10.0)) * 10;
                    int next = std::clamp(
                        now + (GET_WHEEL_DELTA_WPARAM(wParam) > 0 ? 10 : -10),
                        0, 100);
                    LoadPage(Page::Home, {}, 2, next);
                } else if (zone == LevelHit || zone == MuteHit ||
                           g_page == Page::Home ||
                           (g_page == Page::Outputs &&
                            g_model.rows.size() <= 4))
                    VolumeWheel(wParam);
                else if (g_page != Page::Editor)
                    OnPanelAction(GET_WHEEL_DELTA_WPARAM(wParam) > 0
                                      ? PreviousHit
                                      : MoreHit);
            }
            return 0;
        case WM_LBUTTONUP: {
            if (g_dragRow >= 0) {
                int from = g_dragRow, to = g_insert;
                g_dragRow = g_insert = -1;
                ReleaseCapture();
                if (!g_dragMoved)
                    ToggleEntry(from);
                else {
                    if (from < kWidgets)
                        MoveEntry(g_edit.order, from, to);
                    else
                        MoveEntry(g_edit.buttons, from - kWidgets,
                                  to - kWidgets);
                    SaveLayout(g_edit);
                }
                return 0;
            }
            if (g_dragLight) {
                DragLight(GET_X_LPARAM(lParam));
                g_dragLight = false;
                ReleaseCapture();
                LoadPage(Page::Home, {}, 2, g_model.brightness);
                RedrawPanel();
                return 0;
            }
            if (g_dragLevel) {
                g_dragLevel = false;
                ReleaseCapture();
                DragLevel(GET_X_LPARAM(lParam));
                return 0;
            }
            if (g_seeking) {
                g_seeking = false;
                ReleaseCapture();
                const int64_t target =
                    static_cast<int64_t>(g_seekFrac * g_music.durationMs);
                SendMusicCommand({MusicAction::Seek, target});
                // Show the new place at once; the player's own report follows.
                g_music.positionMs = target;
                g_music.updatedAt = FileTimeNow();
                RedrawPanel();
                RedrawTiles(false, true);
                return 0;
            }
            const int id =
                PanelHitAt(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            const int pressed = g_panelPress;
            g_panelPress = kHitNone;
            if (id != kHitNone && id == pressed) {
                OnPanelAction(id);
            }
            return 0;
        }
        case WM_CAPTURECHANGED:
            g_dragRow = g_insert = -1;
            if (g_dragLight) {
                g_dragLight = false;
                if (g_panel == PanelKind::Controls)
                    Go(Page::Home);
            }
            g_dragLevel = false;
            if (g_seeking && reinterpret_cast<HWND>(lParam) != hwnd) {
                g_seeking = false;
                RedrawPanel();
            }
            return 0;
        case WM_KEYDOWN:
            if (wParam == VK_ESCAPE) {
                ClosePanel();
            }
            return 0;
        case WM_ACTIVATE:
            // The Lumen menu opened from the panel takes the focus for a
            // moment.
            if (LOWORD(wParam) == WA_INACTIVE &&
                !lmenu::IsMenu(reinterpret_cast<HWND>(lParam))) {
                ClosePanel();
            }
            return 0;
        case WM_NCHITTEST:
            return HTCLIENT;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

bool EnsurePanelWindow() {
    if (g_panelWnd) {
        return true;
    }
    g_panelWnd =
        CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST,
                        kPanelClass, L"Lumen panel", WS_POPUP, 0, 0, 1, 1,
                        nullptr, nullptr, ThisModule(), nullptr);
    if (!g_panelWnd) {
        Wh_Log(L"Panel: CreateWindowEx failed (%lu)", GetLastError());
        return false;
    }
    return true;
}

int AppAt(int, int);
// Window picker. DWM composites the live previews directly onto an opaque
// popup. No snapshots, no per-frame copying, and no activation until the user
// picks a window.
namespace picker {
constexpr WCHAR kClass[] = L"Lumen.WindowPicker";
constexpr UINT_PTR kOpen = 26, kLeave = 27, kRetry = 28;
constexpr int kPrev = -2, kNext = -3;
struct Item {
    HWND window = nullptr;
    DWORD pid = 0;
    HTHUMBNAIL thumb = nullptr;
    bool minimized = false, retrying = false;
    RECT rect{};
    String title;
};
HWND popup = nullptr;
GlassShape glass;
Surface surface;
std::vector<Item> items;
int slot = -1, pending = -1, offset = 0, capacity = 0, hover = -1, pressed = -1;
int width = 0, height = 0;
RECT prev{}, next{};
bool tracking = false;
const DockApp* App(int i) {
    int index = i - StartSlots();
    if (index < 0 || index >= int(g_apps.size()) || i >= int(Geo().apps.size()))
        return nullptr;
    auto& app = g_apps[index];
    return app.display.empty() ? nullptr : &app;
}
void ReleaseItems() {
    if (popup)
        KillTimer(popup, kRetry);
    for (auto& i : items)
        if (i.thumb)
            DwmUnregisterThumbnail(i.thumb);
    items.clear();
    hover = pressed = -1;
}
void Hide() {
    if (auto wnd = g_wnd.load()) {
        KillTimer(wnd, kOpen);
        KillTimer(wnd, kLeave);
        if (slot >= 0 && g_settings.autoHide && !CursorOverDock())
            SetTimer(wnd, kTimerHide, kHideDelayMs, nullptr);
    }
    slot = pending = -1;
    tracking = false;
    if (popup && IsWindowVisible(popup))
        ShowWindow(popup, SW_HIDE);
    HideGlass(glass);
    ReleaseItems();
}
void Shutdown() {
    Hide();
    if (popup)
        DestroyWindow(popup);
    popup = nullptr;
    DropGlass(glass);
    ReleaseSurface(surface);
}
int Hit(POINT pt) {
    if (PtInRect(&prev, pt))
        return kPrev;
    if (PtInRect(&next, pt))
        return kNext;
    for (int i = 0; i < int(items.size()); ++i)
        if (PtInRect(&items[i].rect, pt))
            return i;
    return -1;
}
bool Paint(HDC dc) {
    auto app = App(slot);
    if (!app || !EnsureSurface(surface, width, height) || !EnsureRenderTarget())
        return false;
    RECT bounds{0, 0, width, height};
    if (FAILED(g_rt->BindDC(surface.dc, &bounds)))
        return false;
    g_rt->BeginDraw();
    g_rt->SetTransform(D2D1::Matrix3x2F::Identity());
    g_rt->Clear(kCard);
    float s = Geo().scale;
    auto accent = AccentColour();
    auto label = [&](const String& str, float x, float cy, float w, float size,
                     int weight, D2D1_COLOR_F colour, bool center = false) {
        Text t;
        MakeText(t, str, size * s, weight, w);
        PaintText(t, x + (center ? (w - t.width) / 2 : 0), cy - t.height / 2,
                  colour);
    };
    auto icon = IconFor(*app, int(20 * s));
    if (icon)
        g_rt->DrawBitmap(icon, {14 * s, 11 * s, 34 * s, 31 * s});
    bool pages = int(app->display.size()) > capacity;
    float right = width - (pages ? 96 : 14) * s;
    String count = app->display.size() == 1
                       ? Tr(L"1 window", L"1 janela")
                       : std::to_wstring(app->display.size()) +
                             Tr(L" windows", L" janelas");
    label(app->name, icon ? 43 * s : 14 * s, 21 * s,
          std::max(10 * s, right - 136 * s), 14, 600, kFg);
    label(count, right - 82 * s, 21 * s, 82 * s, 12, 500, kDim, true);
    if (pages) {
        for (auto id : {kPrev, kNext}) {
            RECT r = id == kPrev ? prev : next;
            FillRounded(
                {float(r.left), float(r.top), float(r.right), float(r.bottom)},
                8 * s, hover == id ? kHoverFill : kInput);
            label(id == kPrev ? L"‹" : L"›", r.left, 20 * s, r.right - r.left,
                  19, 600, kFg, true);
        }
    }
    for (int j = 0; j < int(items.size()); j++) {
        const auto& it = items[j];
        const RECT& r = it.rect;
        D2D1_RECT_F box{float(r.left), float(r.top), float(r.right),
                        float(r.bottom)};
        bool active = app->active == it.window;
        FillRounded(box, 11 * s,
                    hover == j ? kHoverFill
                    : active   ? Alpha(accent, .11f)
                               : kInput);
        StrokeRounded(box, 11 * s,
                      active       ? accent
                      : hover == j ? Alpha(accent, .64f)
                                   : kCardLine);
        if (!it.thumb) {
            float cx = (r.left + r.right) / 2.f,
                  cy = (r.top + r.bottom) / 2.f - 25 * s;
            auto large = IconFor(*app, int(38 * s));
            if (large)
                g_rt->DrawBitmap(large, {cx - 19 * s, cy - 19 * s, cx + 19 * s,
                                         cy + 19 * s});
            else
                DrawIconPlaceholder(
                    {cx - 17 * s, cy - 17 * s, cx + 17 * s, cy + 17 * s});
            PCWSTR state =
                it.minimized  ? Tr(L"App minimized", L"App minimizada")
                : it.retrying ? Tr(L"Rendering…", L"A renderizar…")
                              : Tr(L"No preview", L"Sem pré-visualização");
            label(state, r.left + 6 * s, cy + 34 * s, r.right - r.left - 12 * s,
                  12, 500, kDim, true);
        }
        float tx = r.left + 11 * s, cy = r.bottom - 16 * s;
        if (active) {
            FillRounded({tx, cy - 2 * s, tx + 13 * s, cy + 2 * s}, 2 * s,
                        accent);
            tx += 20 * s;
        }
        label(it.title, tx, cy, r.right - tx - 9 * s, 12, active ? 600 : 500,
              kFg);
    }
    StrokeRounded({.5f, .5f, width - .5f, height - .5f}, 16 * s, kCardLine);
    if (FAILED(g_rt->EndDraw())) {
        DropRenderTarget();
        return false;
    }
    return BitBlt(dc, 0, 0, width, height, surface.dc, 0, 0, SRCCOPY) != FALSE;
}
void Attach(Item& it, int pad, int caption) {
    it.minimized = IsIconic(it.window) != FALSE;
    if (it.minimized)
        return;
    if (FAILED(DwmRegisterThumbnail(popup, it.window, &it.thumb))) {
        it.thumb = nullptr;
        return;
    }
    SIZE size{};
    if (SUCCEEDED(DwmQueryThumbnailSourceSize(it.thumb, &size)) &&
        size.cx > 0 && size.cy > 0) {
        int w = it.rect.right - it.rect.left - pad * 2,
            h = it.rect.bottom - it.rect.top - pad - caption;
        double scale = std::min(double(w) / size.cx, double(h) / size.cy);
        int tw = std::max(1, int(std::round(scale * size.cx))),
            th = std::max(1, int(std::round(scale * size.cy)));
        int x = it.rect.left + pad + (w - tw) / 2,
            y = it.rect.top + pad + (h - th) / 2;
        DWM_THUMBNAIL_PROPERTIES p{};
        p.dwFlags = DWM_TNP_RECTDESTINATION | DWM_TNP_VISIBLE | DWM_TNP_OPACITY;
        p.rcDestination = {x, y, x + tw, y + th};
        p.fVisible = TRUE;
        p.opacity = 255;
        if (SUCCEEDED(DwmUpdateThumbnailProperties(it.thumb, &p)))
            return;
    }
    DwmUnregisterThumbnail(it.thumb);
    it.thumb = nullptr;
}
void Show(int i, int pageOffset) {
    auto app = App(i);
    if (!app || !DockShown() || g_panel != PanelKind::None || g_animating) {
        Hide();
        return;
    }
    if (!popup)
        popup =
            CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE,
                            kClass, L"Lumen", WS_POPUP, 0, 0, 1, 1, nullptr,
                            nullptr, ThisModule(), nullptr);
    if (!popup) {
        Hide();
        return;
    }
    const float s = Geo().scale;
    auto px = [s](int n) { return int(std::lround(s * n)); };
    const RECT& m = Geo().monitor;
    int pad = px(10), gap = px(8), available = m.right - m.left - 4 * pad;
    int total = int(app->display.size());
    capacity = std::clamp((available + gap) / (px(190) + gap), 1, 4);
    int visible = std::min(total, capacity);
    int cell = std::min(px(236), (available - gap * (visible - 1)) / visible);
    int bottom = Geo().shown.y + std::lround(Geo().bar.top) - px(10);
    height = std::min(px(204), bottom - int(m.top) - pad);
    if (cell < px(130) || height < px(112)) {
        Hide();
        return;
    }
    width = pad * 2 + cell * visible + gap * (visible - 1);
    auto tile = Geo().apps[i];
    int x = Geo().shown.x + std::lround((tile.left + tile.right - width) / 2);
    x = std::clamp(x, int(m.left) + pad, int(m.right) - pad - width);
    ReleaseItems();
    slot = i;
    int last = (total - 1) / capacity * capacity;
    offset = pageOffset < 0 ? last : pageOffset > last ? 0 : pageOffset;
    prev = next = {};
    if (total > capacity) {
        prev = {width - px(78), px(6), width - px(48), px(35)};
        next = {width - px(41), px(6), width - px(11), px(35)};
    }
    int count = std::min(visible, total - offset);
    int start = pad + (visible - count) * (cell + gap) / 2;
    for (int j = 0; j < count; ++j) {
        Item it;
        it.window = app->display[offset + j];
        auto found = g_idents.find(it.window);
        if (found == g_idents.end()) {
            Hide();
            return;
        }
        it.pid = found->second.pid;
        WCHAR title[512]{};
        GetWindowTextW(it.window, title, ARRAYSIZE(title));
        it.title = *title ? String(title) : app->name;
        int left = start + j * (cell + gap);
        it.rect = {left, px(42), left + cell, height - pad};
        items.push_back(std::move(it));
    }
    if (!SetWindowPos(popup, HWND_TOPMOST, x, bottom - height, width, height,
                      SWP_NOACTIVATE | SWP_NOOWNERZORDER)) {
        Hide();
        return;
    }
    HRGN region =
        CreateRoundRectRgn(0, 0, width + 1, height + 1, px(32), px(32));
    if (region && !SetWindowRgn(popup, region, FALSE))
        DeleteObject(region);
    // The card stays selectable while DWM is starting, or if it cannot supply a
    // preview.
    bool retry = false;
    for (auto& it : items) {
        Attach(it, px(8), px(32));
        it.retrying = !it.thumb && !it.minimized;
        retry |= it.retrying;
    }
    if (retry && !SetTimer(popup, kRetry, 450, nullptr))
        for (auto& it : items)
            it.retrying = false;
    KillTimer(g_wnd.load(), kTimerHide);
    InvalidateRect(popup, nullptr, FALSE);
    ShowWindow(popup, SW_SHOWNOACTIVATE);
    SetGlass(popup, glass, g_theme.glass, {0, 0, width, height}, px(16));
    UpdateWindow(popup);
}
void DelayHide() {
    HWND wnd = g_wnd.load();
    KillTimer(wnd, kOpen);
    pending = -1;
    if (slot >= 0 && !SetTimer(wnd, kLeave, 280, nullptr))
        Hide();
}
void Hover(int i) {
    HWND wnd = g_wnd.load();
    if (!App(i) || g_panel != PanelKind::None) {
        DelayHide();
        return;
    }
    KillTimer(wnd, kLeave);
    if (slot == i || pending == i)
        return;
    bool switching = slot >= 0;
    Hide();
    pending = i;
    if (!SetTimer(wnd, kOpen, switching ? 60 : 520, nullptr))
        pending = -1;
}
void Timer(UINT_PTR id) {
    HWND wnd = g_wnd.load();
    KillTimer(wnd, id);
    POINT p{};
    if (!GetCursorPos(&p)) {
        Hide();
        return;
    }
    if (id == kOpen) {
        int i = pending;
        pending = -1;
        if (i >= 0 && WindowFromPoint(p) == g_view->wnd &&
            ScreenToClient(g_view->wnd, &p) && AppAt(p.x, p.y) == i)
            Show(i, 0);
    } else if (slot >= 0 && WindowFromPoint(p) != popup) {
        if (WindowFromPoint(p) == g_view->wnd &&
            ScreenToClient(g_view->wnd, &p) && AppAt(p.x, p.y) == slot)
            return;
        Hide();
    }
}
void UpdateTitle(HWND window) {
    for (auto& item : items)
        if (item.window == window) {
            WCHAR title[512]{};
            if (GetWindowTextW(window, title, ARRAYSIZE(title)) &&
                item.title != title) {
                item.title = title;
                InvalidateRect(popup, &item.rect, FALSE);
            }
            break;
        }
}
void Refresh() {
    if (slot < 0)
        return;
    auto app = App(slot);
    if (!app || items.empty() ||
        std::none_of(items.begin(), items.end(), [&](const Item& item) {
            return std::find(app->display.begin(), app->display.end(),
                             item.window) != app->display.end();
        })) {
        Hide();
        return;
    }
    if ((int(app->display.size()) > capacity) == (prev.right > prev.left) &&
        offset + int(items.size()) <= int(app->display.size()) &&
        int(items.size()) ==
            std::min(capacity, int(app->display.size()) - offset) &&
        std::equal(items.begin(), items.end(), app->display.begin() + offset,
                   [](const Item& item, HWND window) {
                       return item.window == window;
                   })) {
        InvalidateRect(popup, nullptr, FALSE);
        return;
    }
    Show(slot, offset);
}
LRESULT CALLBACK Proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_TIMER:
            if (wp == kRetry) {
                KillTimer(hwnd, kRetry);
                for (auto& it : items)
                    if (it.retrying) {
                        it.retrying = false;
                        DWORD pid = 0;
                        if (GetWindowThreadProcessId(it.window, &pid) &&
                            pid == it.pid)
                            Attach(it, int(std::lround(8 * Geo().scale)),
                                   int(std::lround(32 * Geo().scale)));
                    }
                InvalidateRect(hwnd, nullptr, FALSE);
                return 0;
            }
            break;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC dc = BeginPaint(hwnd, &ps);
            if (!Paint(dc))
                FillRect(dc, &ps.rcPaint, (HBRUSH)GetStockObject(BLACK_BRUSH));
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_MOUSEMOVE: {
            KillTimer(g_wnd.load(), kLeave);
            if (!tracking) {
                TRACKMOUSEEVENT t{sizeof(t), TME_LEAVE, hwnd, 0};
                tracking = TrackMouseEvent(&t) != FALSE;
            }
            int nextHit = Hit({GET_X_LPARAM(lp), GET_Y_LPARAM(lp)});
            if (nextHit != hover) {
                hover = nextHit;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            tracking = false;
            hover = pressed = -1;
            if (slot >= 0) {
                InvalidateRect(hwnd, nullptr, FALSE);
                DelayHide();
            }
            return 0;
        case WM_MOUSEWHEEL:
            if (App(slot) && int(App(slot)->display.size()) > capacity)
                Show(slot,
                     offset + (GET_WHEEL_DELTA_WPARAM(wp) > 0 ? -capacity
                                                              : capacity));
            return 0;
        case WM_LBUTTONDOWN:
            pressed = Hit({GET_X_LPARAM(lp), GET_Y_LPARAM(lp)});
            return 0;
        case WM_LBUTTONUP: {
            int hit = Hit({GET_X_LPARAM(lp), GET_Y_LPARAM(lp)});
            int down = pressed;
            pressed = -1;
            if (hit != down || hit == -1)
                return 0;
            if (hit == kNext || hit == kPrev) {
                Show(slot, offset + (hit == kNext ? capacity : -capacity));
                return 0;
            }
            HWND target = items[hit].window;
            DWORD pid = items[hit].pid, current = 0;
            Hide();
            if (ShowsOnTaskbar(target, &current) && current == pid)
                FocusWindow(target);
            return 0;
        }
        case WM_CLOSE:
            Hide();
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}
}  // namespace picker

void OpenPanel(PanelKind kind) {
    picker::Hide();
    if (!g_haveGeo || !EnsurePanelWindow()) {
        return;
    }
    if (g_panel != PanelKind::None && g_panel != kind)
        ClosePanel();
    g_panel = kind;
    BeginFade(false, kind == PanelKind::Controls && g_page == Page::Notices);
    g_monthOffset = 0;
    g_panelHover = kHitNone;
    g_panelPress = kHitNone;
    g_seeking = false;
    GetLocalTime(&g_now);
    if (HWND wnd = g_wnd.load()) {
        KillTimer(wnd, kTimerHide);  // the dock stays while its panel is open
    }
    RedrawPanel();
    SetWindowPos(g_panelWnd, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW | SWP_NOOWNERZORDER |
                     (g_banner ? SWP_NOACTIVATE : 0));
    PresentPanel();  // the glass goes back under the panel
    if (g_banner) {
        if (!SetTimer(g_panelWnd, kBannerTimer, 5000, nullptr))
            ClosePanel();
        return;
    }
    // The click on the dock is this process's input, so Windows lets the panel
    // take the focus; it then closes when anything else comes to the front.
    if (!SetForegroundWindow(g_panelWnd)) {
        Wh_Log(
            L"Panel: could not take the focus; it closes when another window "
            L"comes forward");
    }
    ScheduleTick();
}

void TogglePanel(PanelKind kind) {
    if (g_panel == kind) {
        ClosePanel();
    } else {
        OpenPanel(kind);
    }
}

void OnTileClick(int tile, int part) {
    if (tile == kTileControls) {
        int id = part - kControlBase;
        if (id < CenterButton || id > TrayButton)
            return;
        bool same =
            !g_banner && g_panel == PanelKind::Controls && g_control == id;
        ClosePanel();
        if (same)
            return;
        g_control = id;
        LoadPage(id == NoticesButton   ? Page::Notices
                 : id == TrayButton    ? Page::Tray
                 : id == BatteryButton ? Page::Power
                 : id == VolumeButton  ? Page::Outputs
                                       : Page::Home);
        ReadPower();
        ReadVolume();
        OpenPanel(PanelKind::Controls);
        return;
    }
    if (tile == kTileWeather) {
        if (g_panel != PanelKind::Weather)
            wx::OnOpen();
        TogglePanel(PanelKind::Weather);
        return;
    }
    if (tile == kTileTimer) {
        if (tmr::Dismiss())
            return;  // the click stops the alarm
        TogglePanel(PanelKind::Timer);
        return;
    }
    if (tile == kTileCalendar) {
        if (g_panel != PanelKind::Calendar)
            cal::OnOpen();
        TogglePanel(PanelKind::Calendar);
        return;
    }
    if (tile == kTileClock) {
        if (g_panel != PanelKind::Clock)
            if (!g_settings.hidden[kTileCalendar])
                cal::OnOpen();  // its popup shows the events too
        TogglePanel(PanelKind::Clock);
    } else if (tile == kTileMusic) {
        if (part == kPartPrev || part == kPartPlay || part == kPartNext) {
            if (MusicPartEnabled(part)) {
                SendMusicCommand({part == kPartPrev   ? MusicAction::Previous
                                  : part == kPartPlay ? MusicAction::PlayPause
                                                      : MusicAction::Next});
            }
            return;  // a button never opens the card
        }
        TogglePanel(PanelKind::Music);
    }
}

void OnMusicState(MusicState&& state) {
    const bool newCover = state.coverId != g_music.coverId;
    g_music = std::move(state);
    if (newCover) {
        DropCovers();
    }
    RedrawTiles(false, true);
    if (g_panel == PanelKind::Music) {
        RedrawPanel();
    }
    ScheduleTick();
}

// ---- Placement and visibility ----

void UpdateScreen(DockScreen& screen) {
    const bool selected = !g_settings.autoHide || &screen == g_view;
    DrawingScreen bind(screen);
    HWND wnd = screen.wnd;
    if (!wnd || !g_haveGeo) {
        return;
    }
    screen.visible = selected && !screen.fullscreen && g_slide < 0.999f;
    const bool edgeVisible =
        !screen.fullscreen && g_settings.autoHide && !screen.visible;
    if (screen.visible) {
        if (screen.dirty)
            RedrawOne();
        else
            PresentDock();
    } else
        screen.dirty = true;
    // UpdateLayeredWindow sets position and cropped size together.
    SetWindowPos(wnd, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER |
                     (screen.visible ? SWP_SHOWWINDOW : SWP_HIDEWINDOW));
    ApplyGlass(screen);  // shown, hidden and kept just under the dock with it
    if (screen.edge) {
        const RECT& e = Geo().edge;
        SetWindowPos(screen.edge, HWND_TOPMOST, e.left, e.top, e.right - e.left,
                     e.bottom - e.top,
                     SWP_NOACTIVATE | SWP_NOOWNERZORDER |
                         (edgeVisible ? SWP_SHOWWINDOW : SWP_HIDEWINDOW));
    }
    // The shell wants to know when an AppBar moves (not mid-slide: that is just
    // animation).
    if (screen.registered && !g_animating) {
        APPBARDATA abd{};
        abd.cbSize = sizeof(abd);
        abd.hWnd = wnd;
        SHAppBarMessage(ABM_WINDOWPOSCHANGED, &abd);
    }
}
void UpdateWindows() {
    HWND wnd = g_wnd.load();
    if (!wnd || !g_haveGeo)
        return;
    ForScreens(UpdateScreen);
    // Shown again after being hidden: catch up with the windows that changed
    // meanwhile.
    const bool shown = DockShown();
    if (shown != g_wasShown) {
        g_wasShown = shown;
        if (shown && g_appsDirty) {
            SetTimer(wnd, kTimerApps, 1, nullptr);
        }
        ScheduleTick();
    }
}

bool CursorOverDock() {
    POINT pt{};
    return GetCursorPos(&pt) && WindowFromPoint(pt) == g_view->wnd;
}

void SlideTo(float target) {
    HWND wnd = g_wnd.load();
    if (!wnd) {
        return;
    }
    if (!g_animating && std::fabs(g_slide - target) < 0.001f) {
        UpdateWindows();
        return;
    }
    if (g_animating && std::fabs(g_slideTo - target) < 0.001f) {
        return;
    }
    g_slideFrom = g_slide;
    g_slideTo = target;
    g_slideStart = GetTickCount64();
    g_animating = true;
    SetTimer(wnd, kTimerAnim, 10, nullptr);
    UpdateWindows();
}

void OnAnimationFrame() {
    HWND wnd = g_wnd.load();
    float t = static_cast<float>(GetTickCount64() - g_slideStart) / kSlideMs;
    if (t >= 1.0f) {
        t = 1.0f;
    }
    float eased =
        1.0f - (1.0f - t) * (1.0f - t) * (1.0f - t);  // ease-out cubic
    g_slide = g_slideFrom + (g_slideTo - g_slideFrom) * eased;
    if (t >= 1.0f) {
        g_slide = g_slideTo;
        g_animating = false;
        KillTimer(wnd, kTimerAnim);
    }
    UpdateWindows();
    // Revealed but the pointer never came in: slide away again after the usual
    // delay.
    if (!g_animating && g_slide < 0.001f && g_settings.autoHide &&
        !CursorOverDock()) {
        SetTimer(wnd, kTimerHide, kHideDelayMs, nullptr);
    }
}

bool KeepShown();
void OnHideTimer() {
    HWND wnd = g_wnd.load();
    KillTimer(wnd, kTimerHide);
    if (!g_settings.autoHide || g_fullscreen || g_panel != PanelKind::None ||
        picker::slot >= 0 || lmenu::Open()) {
        return;  // a panel or menu open: closing it sets the timer again
    }
    if (KeepShown())
        return;  // the auto-hide mode: nothing on this screen to make room for
    if (tmr::Ringing() && !g_settings.hidden[kTileTimer])
        return;  // up until the timer's alarm is clicked away (tmr::Stop)
    ULONGLONG now = GetTickCount64();
    if (now < g_heldUntil) {
        // Shown by the shortcut: come back when the hold ends.
        SetTimer(wnd, kTimerHide, static_cast<UINT>(g_heldUntil - now),
                 nullptr);
        return;
    }
    if (CursorOverDock()) {
        // The pointer is on the dock but has not moved: ask for WM_MOUSELEAVE
        // now.
        if (!g_tracking) {
            TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, g_view->wnd, 0};
            g_tracking = TrackMouseEvent(&tme) != FALSE;
        }
        g_hover = true;
        return;
    }
    SlideTo(1.0f);
}

void Reveal() {
    if (!g_settings.autoHide || g_fullscreen) {
        return;
    }
    KillTimer(g_wnd.load(), kTimerHide);
    if (g_appsDirty) {
        RefreshApps();  // before it slides in, so it comes up with the right
                        // apps
    }
    SlideTo(0.0f);
}

// ---- Auto-hide modes ----
// "Show while the desktop is in view" and "only with a maximised window": the
// dock stays up while its screen has nothing to make room for. Looked at after
// window events (settled for a moment), never on a timer of its own.
constexpr UINT_PTR kTimerKeep = 7;
constexpr UINT kKeepSettleMs = 150;
HWINEVENTHOOK g_keepHooks[3]{};

bool KeepShown() {
    if (!g_settings.autoHide || g_settings.hideMode == Settings::HideAlways ||
        g_fullscreen || !g_haveGeo) {
        return false;
    }
    struct Look {
        HMONITOR monitor;
        bool any = false, maximized = false;
    } look{g_view->geo.monitorHandle};
    EnumWindows(
        [](HWND window, LPARAM data) CALLBACK -> BOOL {
            auto& l = *reinterpret_cast<Look*>(data);
            if (IsIconic(window) || !ShowsOnTaskbar(window, nullptr) ||
                MonitorFromWindow(window, MONITOR_DEFAULTTONULL) != l.monitor) {
                return TRUE;
            }
            l.any = true;
            l.maximized = IsZoomed(window) != FALSE;
            return !l.maximized;
        },
        reinterpret_cast<LPARAM>(&look));
    if (g_settings.hideMode == Settings::HideMaximized)
        return !look.maximized;
    if (!look.any)
        return true;  // every window on this screen is minimised or closed
    // The desktop itself clicked (it spans every screen: the pointer says which
    // one).
    HWND front = GetForegroundWindow();
    WCHAR cls[16]{};
    POINT pt{};
    return front && GetClassNameW(front, cls, ARRAYSIZE(cls)) &&
           (!wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW")) &&
           GetCursorPos(&pt) &&
           MonitorFromPoint(pt, MONITOR_DEFAULTTONULL) == look.monitor;
}

// Up when there is nothing to make room for; otherwise away after the usual
// delay (unless the pointer, a panel or the shortcut holds it).
void CheckKeepShown() {
    HWND wnd = g_wnd.load();
    KillTimer(wnd, kTimerKeep);
    if (!wnd || !g_settings.autoHide ||
        g_settings.hideMode == Settings::HideAlways)
        return;
    if (KeepShown()) {
        if (g_slide > 0.001f || (g_animating && g_slideTo > 0.5f))
            Reveal();
    } else if (g_slide < 0.999f && !(g_animating && g_slideTo > 0.5f) &&
               !CursorOverDock()) {
        SetTimer(wnd, kTimerHide, kHideDelayMs, nullptr);
    }
}

void CALLBACK OnKeepEvent(HWINEVENTHOOK,
                          DWORD event,
                          HWND hwnd,
                          LONG idObject,
                          LONG idChild,
                          DWORD,
                          DWORD) {
    // Location changes come for the pointer too: only whole top-level windows
    // count.
    if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF || !hwnd)
        return;
    if (event != EVENT_OBJECT_DESTROY && GetAncestor(hwnd, GA_ROOT) != hwnd)
        return;
    if (HWND wnd = g_wnd.load())
        SetTimer(wnd, kTimerKeep, kKeepSettleMs, nullptr);
}

void UnhookKeepEvents() {
    for (auto& hook : g_keepHooks) {
        if (hook)
            UnhookWinEvent(hook);
        hook = nullptr;
    }
}

// Only with a mode that needs them: maximise and restore show up only as
// location changes.
void HookKeepEvents() {
    UnhookKeepEvents();
    if (!g_settings.autoHide || g_settings.hideMode == Settings::HideAlways)
        return;
    const DWORD ranges[3][2] = {
        {EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND},
        {EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE},
        {EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE}};
    for (int i = 0; i < 3; ++i) {
        g_keepHooks[i] =
            SetWinEventHook(ranges[i][0], ranges[i][1], nullptr, OnKeepEvent, 0,
                            0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
        if (!g_keepHooks[i]) {
            Wh_Log(
                L"Dock: SetWinEventHook %d failed (%lu); the auto-hide mode "
                L"reacts late",
                i, GetLastError());
        }
    }
}

bool RouteDockInput(HWND hwnd, UINT msg);

DockScreen* CursorScreen() {
    POINT pt{};
    if (!GetCursorPos(&pt))
        return nullptr;
    auto monitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONULL);
    DockScreen* found = nullptr;
    ForScreens([&](DockScreen& s) {
        if (s.geo.monitorHandle == monitor)
            found = &s;
    });
    return found;
}

// A single animation belongs to the interactive dock. Retire the previous
// window before starting a fresh slide on another monitor.
bool SelectRevealScreen(DockScreen* screen) {
    if (!screen || screen->fullscreen || !g_haveGeo)
        return false;
    if (screen == g_view)
        return true;
    if (!RouteDockInput(screen->edge, WM_MOUSEMOVE))
        return false;
    KillTimer(g_wnd.load(), kTimerAnim);
    g_animating = false;
    g_heldUntil = 0;
    g_slide = 1;
    g_hover = false;
    UpdateWindows();
    return true;
}

// ---- Shortcut ----

void RegisterRevealHotkey() {
    HWND wnd = g_wnd.load();
    if (!wnd) {
        return;
    }
    if (g_hotkeyRegistered) {
        UnregisterHotKey(wnd, kHotkeyId);
        g_hotkeyRegistered = false;
    }
    Hotkey hotkey;
    PCWSTR error = nullptr;
    if (!ParseHotkey(g_settings.revealHotkey, &hotkey, &error)) {
        if (g_settings.revealHotkey[0]) {
            Wh_Log(L"Dock: shortcut \"%s\" not understood (%s); no shortcut",
                   g_settings.revealHotkey, error);
        }
        return;
    }
    if (!RegisterHotKey(wnd, kHotkeyId, hotkey.modifiers | MOD_NOREPEAT,
                        hotkey.vk)) {
        Wh_Log(L"Dock: shortcut \"%s\" is taken by another app (error %lu)",
               g_settings.revealHotkey, GetLastError());
        return;
    }
    g_hotkeyRegistered = true;
    Wh_Log(L"Dock: shortcut \"%s\" shows the dock", g_settings.revealHotkey);
}

// The shortcut: with auto-hide, slide up and stay a moment; pressed again while
// held, slide away at once. Without auto-hide, just bring the dock back on top.
void OnRevealHotkey() {
    HWND wnd = g_wnd.load();
    if (!wnd || g_fullscreen) {
        return;
    }
    if (!g_settings.autoHide) {
        UpdateWindows();
        return;
    }
    ULONGLONG now = GetTickCount64();
    if (!SelectRevealScreen(g_more.empty() ? &g_primary : CursorScreen()))
        return;
    bool slidingAway = g_animating && g_slideTo > 0.5f;
    bool shownByUs = now < g_heldUntil && g_slide < 0.5f && !slidingAway;
    if (shownByUs && !CursorOverDock()) {
        g_heldUntil = 0;
        KillTimer(wnd, kTimerHide);
        SlideTo(1.0f);
        return;
    }
    g_heldUntil = now + kRevealHoldMs;
    Reveal();
    SetTimer(wnd, kTimerHide, kRevealHoldMs, nullptr);
}

// A window that covers the whole dock monitor without a caption (games, videos,
// F11).
bool ForegroundIsFullscreen(const Geometry& layout) {
    HWND fg = GetForegroundWindow();
    if (!fg || fg == g_wnd.load() || fg == g_edge || fg == GetShellWindow() ||
        fg == GetDesktopWindow()) {
        return false;
    }
    WCHAR cls[64];
    if (GetClassNameW(fg, cls, ARRAYSIZE(cls)) > 0 &&
        (wcscmp(cls, L"Progman") == 0 || wcscmp(cls, L"WorkerW") == 0 ||
         wcscmp(cls, L"Shell_TrayWnd") == 0 ||
         wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0)) {
        return false;
    }
    if (!g_haveGeo ||
        MonitorFromWindow(fg, MONITOR_DEFAULTTONULL) != layout.monitorHandle) {
        return false;
    }
    // Maximised windows cover the monitor too when nothing is reserved: they
    // keep a caption.
    LONG style = GetWindowLongW(fg, GWL_STYLE);
    if ((style & WS_CAPTION) == WS_CAPTION) {
        return false;
    }
    RECT r;
    if (!GetWindowRect(fg, &r)) {
        return false;
    }
    const RECT& m = layout.monitor;
    return r.left <= m.left && r.top <= m.top && r.right >= m.right &&
           r.bottom >= m.bottom;
}

// Tells the explorer part whether ShowFeedback would show Lumen's indicator
// now.
void MarkIndicator() {
    HWND wnd = g_wnd.load();
    if (!wnd)
        return;
    const bool on = g_settings.hideWindowsPopup && !g_fullscreen &&
                    !g_settings.hidden[kTileControls];
    if (on == (GetPropW(wnd, kPropIndicator) != nullptr))
        return;
    if (!on)
        RemovePropW(wnd, kPropIndicator);
    else if (!SetPropW(wnd, kPropIndicator, reinterpret_cast<HANDLE>(1)))
        Wh_Log(L"Dock: SetProp failed (%lu); Windows' popup shows too",
               GetLastError());
}

bool ReadFullscreen() {
    bool changed = false;
    DockScreen* available = nullptr;
    ForScreens([&](DockScreen& screen) {
        bool full = ForegroundIsFullscreen(screen.geo);
        if (full != screen.fullscreen) {
            screen.dirty = true;
            changed = true;
        }
        screen.fullscreen = full;
        if (!full && !available)
            available = &screen;
    });
    g_fullscreen = !available;
    MarkIndicator();
    if (g_view->fullscreen) {
        picker::Hide();
        ClosePanel();
        StopFeedback();
        g_connections.clear();
        if (g_settings.autoHide) {
            KillTimer(g_wnd.load(), kTimerAnim);
            g_animating = false;
            g_slide = 1;
            g_heldUntil = 0;
        }
        if (available)
            g_view = available;
        g_hoverApp = g_hoverTile = -1;
        g_hoverPart = kPartNone;
        g_tracking = false;
    }
    return changed;
}
void CheckFullscreen() {
    if (g_haveGeo && ReadFullscreen())
        UpdateWindows();
}

// Only dismiss the snapshot that existed when the user switched to this app.
constexpr UINT_PTR kSeenTimer = 25;
std::vector<Entry> g_seenNotices;
WindowIdent g_front;
WindowIdent FrontIdentity(HWND hwnd) {
    DWORD pid = 0;
    if (!hwnd || !GetWindowThreadProcessId(hwnd, &pid) ||
        pid == GetCurrentProcessId())
        return {};
    WCHAR cls[64]{};
    GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
    return Identify(hwnd, pid, wcscmp(cls, L"ApplicationFrameWindow") == 0);
}
bool SameFront(const WindowIdent& a, const WindowIdent& b) {
    if (!a.appId.empty() || !b.appId.empty())
        return SameText(a.appId, b.appId);
    return SameText(a.exe, b.exe);
}
void OnNoticeFocus(const WindowIdent& app) {
    if (SameFront(g_front, app))
        return;
    g_front = app;
    KillTimer(g_wnd.load(), kSeenTimer);
    g_seenNotices.clear();
    if (!NoticesEnabled() || g_notices.empty() ||
        (app.exe.empty() && app.appId.empty()))
        return;
    auto matches = [&](const auto& n) {
        if (!app.appId.empty())
            return SameText(app.appId, n.key);
        if (app.exe.empty() || n.key.find(L'!') != String::npos)
            return false;
        return SameText(FileStem(app.exe), n.name);
    };
    if (g_banner && !g_model.rows.empty() && matches(g_model.rows.front()))
        ClosePanel();
    std::erase_if(g_waiting, matches);
    for (auto& n : g_notices)
        if (matches(n)) {
            Entry e;
            e.id = n.id;
            e.key = n.key;
            e.created = n.created;
            g_seenNotices.push_back(std::move(e));
        }
    if (!g_seenNotices.empty() &&
        !SetTimer(g_wnd.load(), kSeenTimer, 1500, nullptr))
        g_seenNotices.clear();
}
void FinishSeen() {
    KillTimer(g_wnd.load(), kSeenTimer);
    std::vector<Entry> seen;
    seen.swap(g_seenNotices);
    if (!NoticesEnabled() || seen.empty() ||
        !SameFront(g_front, FrontIdentity(GetForegroundWindow())))
        return;
    Enqueue([seen = std::move(seen)] {
        Model data;
        try {
            ReadNotices(data, seen);
        } catch (...) {
        }
        ReturnResult([] { RefreshBadge(); });
    });
}

// Watchdog, by events only: after every foreground change the dock checks full
// screen and puts itself back on top (another topmost window may have gone over
// it).
void CALLBACK
OnForegroundChanged(HWINEVENTHOOK, DWORD, HWND, LONG, LONG, DWORD, DWORD) {
    picker::Hide();
    if (!g_banner)
        ClosePanel();
    CheckFullscreen();
    if (g_settings.autoHide && g_settings.hideMode != Settings::HideAlways)
        SetTimer(g_wnd.load(), kTimerKeep, kKeepSettleMs, nullptr);
    if (NoticesEnabled()) {
        auto hwnd = GetForegroundWindow();
        OnNoticeFocus(FrontIdentity(hwnd));
    }
    ScheduleAppsRefresh();  // the app in front has the wide dot
    ForScreens([](DockScreen& screen) {
        for (auto wnd : {screen.wnd, screen.edge})
            if (wnd && IsWindowVisible(wnd))
                SetWindowPos(wnd, HWND_TOPMOST, 0, 0, 0, 0,
                             SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                                 SWP_NOOWNERZORDER);
    });
}

void Relayout(PCWSTR reason);
// ---- Apps: events and clicks ----

bool DockShown() {
    return g_haveGeo && !g_fullscreen && g_slide < 0.999f;
}

// Brings the bar in line with the open windows. Nothing happens while the dock
// is hidden: the list is rebuilt when it shows again.
void RefreshApps() {
    KillTimer(g_wnd.load(), kTimerApps);
    auto change = RebuildApps();
    if (change == AppsChange::Redraw)
        picker::Refresh();
    switch (change) {
        case AppsChange::Relayout:
            Relayout(L"apps");
            break;
        case AppsChange::Redraw:
            Redraw();
            break;
        case AppsChange::None:
            break;
    }
}

void ScheduleAppsRefresh() {
    g_appsDirty = true;
    HWND wnd = g_wnd.load();
    if (wnd && DockShown()) {
        SetTimer(wnd, kTimerApps, kAppsSettleMs, nullptr);
    }
}

void CALLBACK OnWindowEvent(HWINEVENTHOOK,
                            DWORD event,
                            HWND hwnd,
                            LONG idObject,
                            LONG idChild,
                            DWORD,
                            DWORD) {
    if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF || !hwnd) {
        return;
    }
    if (!DockShown()) {
        g_appsDirty = true;  // looked at when the dock shows again
        return;
    }
    const bool listed = g_idents.count(hwnd) != 0;
    if (listed && event == EVENT_OBJECT_NAMECHANGE && picker::slot >= 0)
        picker::UpdateTitle(hwnd);
    switch (event) {
        case EVENT_OBJECT_DESTROY:
        case EVENT_OBJECT_HIDE:
        case kEventCloaked:
            if (listed) {
                ScheduleAppsRefresh();
            }
            break;
        case EVENT_OBJECT_SHOW:
        case EVENT_OBJECT_NAMECHANGE:  // a window that only now got its title
        case kEventUncloaked:
            if (!listed && ShowsOnTaskbar(hwnd, nullptr)) {
                ScheduleAppsRefresh();
            }
            break;
    }
}

void HookWindowEvents() {
    const DWORD ranges[3][2] = {
        {EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE},
        {EVENT_OBJECT_NAMECHANGE, EVENT_OBJECT_NAMECHANGE},
        {kEventCloaked, kEventUncloaked}};
    for (int i = 0; i < 3; ++i) {
        g_windowHooks[i] = SetWinEventHook(
            ranges[i][0], ranges[i][1], nullptr, OnWindowEvent, 0, 0,
            WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
        if (!g_windowHooks[i]) {
            Wh_Log(
                L"Apps: SetWinEventHook %d failed; the bar may miss some "
                L"windows",
                i);
        }
    }
}

void UnhookWindowEvents() {
    for (HWINEVENTHOOK& hook : g_windowHooks) {
        if (hook) {
            UnhookWinEvent(hook);
            hook = nullptr;
        }
    }
}

// The shell ignores a Windows key whose press and release arrive in the same
// instant.
void PressKeys(std::initializer_list<WORD> keys) {
    INPUT down[4] = {};
    INPUT up[4] = {};
    const UINT n = static_cast<UINT>(std::min(keys.size(), ARRAYSIZE(down)));
    for (UINT i = 0; i < n; ++i) {
        const WORD key = keys.begin()[i];
        down[i].type = INPUT_KEYBOARD;
        down[i].ki.wVk = key;
        INPUT& release = up[n - 1 - i];
        release.type = INPUT_KEYBOARD;
        release.ki.wVk = key;
        release.ki.dwFlags = KEYEVENTF_KEYUP;
    }
    SendInput(n, down, sizeof(INPUT));
    Sleep(30);
    SendInput(n, up, sizeof(INPUT));
}

// Asks Explorer (through its desktop, a documented COM route) to open
// something, as if it had been opened from the desktop. The dock can be a
// 32-bit process, where Windows looks for "C:\Program Files" shortcuts in
// "Program Files (x86)" and fails (Chrome, Brave).
HRESULT OpenFromExplorer(const std::wstring& target) {
    winrt::com_ptr<IShellWindows> windows;
    HRESULT hr =
        CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_LOCAL_SERVER,
                         IID_PPV_ARGS(windows.put()));
    if (FAILED(hr))
        return hr;
    VARIANT desktop{}, none{};
    desktop.vt = VT_I4;
    desktop.lVal = CSIDL_DESKTOP;
    long handle = 0;
    winrt::com_ptr<IDispatch> found;
    hr = windows->FindWindowSW(&desktop, &none, SWC_DESKTOP, &handle,
                               SWFO_NEEDDISPATCH, found.put());
    if (hr != S_OK || !found)
        return FAILED(hr) ? hr : E_FAIL;
    winrt::com_ptr<IServiceProvider> services;
    winrt::com_ptr<IShellBrowser> browser;
    winrt::com_ptr<IShellView> view;
    winrt::com_ptr<IDispatch> background, application;
    winrt::com_ptr<IShellFolderViewDual> folder;
    winrt::com_ptr<IShellDispatch2> shell;
    if (FAILED(hr = found->QueryInterface(IID_PPV_ARGS(services.put()))) ||
        FAILED(hr = services->QueryService(SID_STopLevelBrowser,
                                           IID_PPV_ARGS(browser.put()))) ||
        FAILED(hr = browser->QueryActiveShellView(view.put())) ||
        FAILED(hr = view->GetItemObject(SVGIO_BACKGROUND,
                                        IID_PPV_ARGS(background.put()))) ||
        FAILED(hr = background->QueryInterface(IID_PPV_ARGS(folder.put()))) ||
        FAILED(hr = folder->get_Application(application.put())) ||
        FAILED(hr = application->QueryInterface(IID_PPV_ARGS(shell.put())))) {
        return hr;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(GetShellWindow(), &pid);
    if (pid)
        AllowSetForegroundWindow(pid);  // so the app opens in front
    BSTR file = SysAllocString(target.c_str());
    if (!file)
        return E_OUTOFMEMORY;
    VARIANT show{};
    show.vt = VT_I4;
    show.lVal = SW_SHOWNORMAL;
    hr = shell->ShellExecute(file, none, none, none, show);
    SysFreeString(file);
    return hr;
}

void LaunchApp(const DockApp& app) {
    if (app.launch.empty()) {
        return;
    }
    const HRESULT hr = OpenFromExplorer(app.launch);
    if (SUCCEEDED(hr)) {
        return;
    }
    Wh_Log(L"Apps: Explorer did not open %s (0x%08lX); opening it from here",
           app.launch.c_str(), hr);
    SHELLEXECUTEINFOW sei{};
    sei.cbSize = sizeof(sei);
    sei.lpFile = app.launch.c_str();
    sei.nShow = SW_SHOWNORMAL;
    if (!ShellExecuteExW(&sei)) {
        Wh_Log(L"Apps: could not open %s (%lu)", app.launch.c_str(),
               GetLastError());
    }
}

// The click on the dock is this process's input, so Windows lets it pick the
// front window.
void FocusWindow(HWND hwnd) {
    const bool iconic = IsIconic(hwnd) != FALSE;
    RECT rect{};
    GetWindowRect(hwnd, &rect);
    // A window left outside every screen (a monitor that was unplugged) comes
    // back to the dock's screen, keeping its size.
    bool moved = false;
    if (!iconic && !MonitorFromRect(&rect, MONITOR_DEFAULTTONULL)) {
        HMONITOR monitor =
            MonitorFromWindow(g_wnd.load(), MONITOR_DEFAULTTOPRIMARY);
        MONITORINFO info{sizeof(info)};
        if (GetMonitorInfoW(monitor, &info)) {
            const RECT& work = info.rcWork;
            const int w =
                std::min<int>(rect.right - rect.left, work.right - work.left);
            const int h =
                std::min<int>(rect.bottom - rect.top, work.bottom - work.top);
            moved =
                SetWindowPos(
                    hwnd, nullptr, work.left + (work.right - work.left - w) / 2,
                    work.top + (work.bottom - work.top - h) / 2, w, h,
                    SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS) !=
                FALSE;
        }
    }
    // The app may come forward by itself too (it gets our click's right to do
    // so). Then the window is brought to the front first and only then told to
    // restore, with its own Restore command: restoring first and activating at
    // the same time sometimes left Chromium/Electron apps active but still
    // minimized.
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid)
        AllowSetForegroundWindow(pid);
    bool front = SetForegroundWindow(hwnd) != FALSE;
    // Refused (the foreground lock): an empty input makes this the process with
    // the last input, which Windows lets choose the front window.
    const WCHAR* how = L"";
    if (!front) {
        INPUT input{};
        SendInput(1, &input, sizeof(input));
        front = SetForegroundWindow(hwnd) != FALSE;
        how = L"; came to the front after an empty input";
    }
    if (iconic && !PostMessageW(hwnd, WM_SYSCOMMAND, SC_RESTORE, 0)) {
        ShowWindowAsync(hwnd, SW_RESTORE);
    }
    // One line per click, to find windows that come to the front but cannot be
    // seen.
    WCHAR cls[64] = L"";
    GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
    BYTE alpha = 255;
    DWORD flags = 0;
    const bool layered =
        (GetWindowLongW(hwnd, GWL_EXSTYLE) & WS_EX_LAYERED) != 0;
    if (layered && !GetLayeredWindowAttributes(hwnd, nullptr, &alpha, &flags))
        flags = 0;
    Wh_Log(L"Apps: focus %p class %s rect %ld,%ld,%ld,%ld%s%s%s%s alpha %u%s",
           hwnd, cls, rect.left, rect.top, rect.right, rect.bottom,
           iconic ? L" minimized" : L"", IsCloaked(hwnd) ? L" cloaked" : L"",
           moved ? L" moved on screen" : L"", layered ? L" layered" : L"",
           (flags & LWA_ALPHA) ? alpha : 255u,
           front ? how : L"; Windows did not let it come to the front");
}

// Context menu in the Lumen style (card, hover pill, theme colours). Modal like
// TrackPopupMenu: Track returns the chosen id, or 0. Painted only on change.
namespace lmenu {
constexpr WCHAR kClass[] = L"Lumen.Menu";
struct Item {
    UINT id = 0;  // 0 with text: not selectable
    String text;
    bool separator = false, danger = false;
};
HWND wnd = nullptr;
GlassShape glass;
Surface surface;
std::vector<Item> items;
std::vector<RECT> rects;
const DockApp* app = nullptr;
int hover = -1, width = 0, height = 0, headerH = 0;
UINT result = 0;
bool done = true;
bool Open() {
    return !done;
}
void Finish(UINT id) {
    if (done)
        return;
    result = id;
    done = true;
}
int Hit(POINT p) {
    for (int i = 0; i < int(items.size()); ++i)
        if (items[i].id && PtInRect(&rects[i], p))
            return i;
    return -1;
}
void Step(int dir) {
    int n = int(items.size());
    for (int k = 1; k <= n; ++k) {
        int i =
            ((hover < 0 ? (dir > 0 ? -1 : 0) : hover) + dir * k % n + n * 2) %
            n;
        if (items[i].id) {
            hover = i;
            InvalidateRect(wnd, nullptr, FALSE);
            return;
        }
    }
}
bool Paint(HDC dc) {
    if (!EnsureSurface(surface, width, height) || !EnsureRenderTarget())
        return false;
    RECT bounds{0, 0, width, height};
    if (FAILED(g_rt->BindDC(surface.dc, &bounds)))
        return false;
    const float s = Geo().scale;
    g_rt->BeginDraw();
    g_rt->SetTransform(D2D1::Matrix3x2F::Identity());
    g_rt->Clear(kCard);
    if (app && headerH) {
        float x = 14 * s, cy = headerH / 2.f + 3 * s;
        if (auto icon = IconFor(*app, int(18 * s))) {
            g_rt->DrawBitmap(icon, {x, cy - 9 * s, x + 18 * s, cy + 9 * s});
            x += 27 * s;
        }
        Text t;
        MakeText(t, app->name, 12.5f * s, 600, width - x - 14 * s);
        PaintText(t, x, cy - t.height / 2, kDim);
    }
    const auto danger = Rgba(0xff, 0x6b, 0x6b);
    for (int i = 0; i < int(items.size()); ++i) {
        const RECT& r = rects[i];
        if (items[i].separator) {
            float y = (r.top + r.bottom) / 2.f;
            FillRounded({10 * s, y - .5f, width - 10 * s, y + .5f}, .5f,
                        kCardLine);
            continue;
        }
        if (i == hover)
            FillRounded(
                {float(r.left), float(r.top), float(r.right), float(r.bottom)},
                9 * s, items[i].danger ? Alpha(danger, .14f) : kHoverFill);
        Text t;
        MakeText(t, items[i].text, 13 * s, 500, r.right - r.left - 24 * s);
        PaintText(t, r.left + 12 * s, (r.top + r.bottom) / 2.f - t.height / 2,
                  items[i].danger ? danger
                  : items[i].id   ? kFg
                                  : kFaint);
    }
    StrokeRounded({.5f, .5f, width - .5f, height - .5f}, 14 * s, kCardLine);
    if (FAILED(g_rt->EndDraw())) {
        DropRenderTarget();
        return false;
    }
    return BitBlt(dc, 0, 0, width, height, surface.dc, 0, 0, SRCCOPY) != FALSE;
}
LRESULT CALLBACK Proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC dc = BeginPaint(hwnd, &ps);
            if (!Paint(dc))
                FillRect(dc, &ps.rcPaint, (HBRUSH)GetStockObject(BLACK_BRUSH));
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_MOUSEMOVE: {
            int h = Hit({GET_X_LPARAM(lp), GET_Y_LPARAM(lp)});
            if (h != hover) {
                hover = h;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        }
        case WM_LBUTTONDOWN:
        case WM_RBUTTONDOWN: {
            POINT p{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            RECT client{0, 0, width, height};
            if (!PtInRect(&client, p))
                Finish(0);  // a click outside closes it, like a menu
            return 0;
        }
        case WM_LBUTTONUP:
        case WM_RBUTTONUP: {
            int h = Hit({GET_X_LPARAM(lp), GET_Y_LPARAM(lp)});
            if (h >= 0)
                Finish(items[h].id);
            return 0;
        }
        case WM_KEYDOWN:
            if (wp == VK_ESCAPE)
                Finish(0);
            else if (wp == VK_DOWN || wp == VK_TAB)
                Step(1);
            else if (wp == VK_UP)
                Step(-1);
            else if ((wp == VK_RETURN || wp == VK_SPACE) && hover >= 0)
                Finish(items[hover].id);
            return 0;
        case WM_ACTIVATE:
            if (LOWORD(wp) == WA_INACTIVE)
                Finish(0);
            return 0;
        case WM_CAPTURECHANGED:
            if (reinterpret_cast<HWND>(lp) != hwnd)
                Finish(0);
            return 0;
        case WM_CLOSE:
            Finish(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}
// above: the menu sits centred over `at` (dock tiles); else it opens at `at`
// (the cursor).
UINT Track(const DockApp* forApp,
           std::vector<Item> list,
           POINT at,
           bool above) {
    if (!done || list.empty() || !EnsureRenderTarget())
        return 0;
    if (!wnd)
        wnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST, kClass,
                              L"Lumen menu", WS_POPUP, 0, 0, 1, 1, nullptr,
                              nullptr, ThisModule(), nullptr);
    if (!wnd) {
        Wh_Log(L"Menu: CreateWindowEx failed (%lu)", GetLastError());
        return 0;
    }
    const float s = Geo().scale;
    auto px = [s](float n) { return int(std::lround(s * n)); };
    items = std::move(list);
    app = forApp;
    float widest = 0;
    for (auto& it : items)
        if (!it.separator) {
            Text t;
            if (MakeText(t, it.text, 13 * s, 500, 0))
                widest = std::max(widest, t.width);
        }
    if (app) {
        Text t;
        if (MakeText(t, app->name, 12.5f * s, 600, 0))
            widest = std::max(widest, t.width + 27 * s);
    }
    width = std::clamp(int(widest) + px(50), px(200), px(340));
    headerH = app ? px(34) : 0;
    int pad = px(6), y = pad + headerH;
    rects.assign(items.size(), {});
    for (size_t i = 0; i < items.size(); ++i) {
        int h = items[i].separator ? px(9) : px(34);
        rects[i] = {pad, y, width - pad, y + h};
        y += h;
    }
    height = y + pad;
    RECT area{};
    MONITORINFO mi{sizeof(mi)};
    if (GetMonitorInfoW(MonitorFromPoint(at, MONITOR_DEFAULTTONEAREST), &mi))
        area = mi.rcMonitor;
    int x = above ? at.x - width / 2 : at.x, top = above ? at.y - height : at.y;
    if (!above && top + height > area.bottom)
        top = at.y - height;
    if (!above && x + width > area.right)
        x = at.x - width;
    x = std::clamp(x, int(area.left) + px(4),
                   std::max(int(area.left), int(area.right) - width - px(4)));
    top =
        std::clamp(top, int(area.top) + px(4),
                   std::max(int(area.top), int(area.bottom) - height - px(4)));
    if (!SetWindowPos(wnd, HWND_TOPMOST, x, top, width, height, SWP_NOACTIVATE))
        return 0;
    HRGN region =
        CreateRoundRectRgn(0, 0, width + 1, height + 1, px(28), px(28));
    if (region && !SetWindowRgn(wnd, region, FALSE))
        DeleteObject(region);
    hover = -1;
    result = 0;
    done = false;
    ShowWindow(wnd, SW_SHOW);
    SetGlass(wnd, glass, g_theme.glass, {0, 0, width, height}, px(14));
    SetForegroundWindow(
        wnd);  // the click on the dock was ours, so Windows allows it
    SetCapture(wnd);
    MSG msg;
    while (!done) {
        BOOL got = GetMessageW(&msg, nullptr, 0, 0);
        if (got <= 0) {
            if (got == 0)
                PostQuitMessage(int(msg.wParam));
            break;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    done = true;
    if (GetCapture() == wnd)
        ReleaseCapture();
    ShowWindow(wnd, SW_HIDE);
    HideGlass(glass);
    app = nullptr;
    return result;
}
bool IsMenu(HWND h) {
    return h && h == wnd;
}
void Shutdown() {
    if (wnd)
        DestroyWindow(wnd);
    wnd = nullptr;
    DropGlass(glass);
    ReleaseSurface(surface);
}
}  // namespace lmenu

enum AppCommand {
    AppOpen = 1,
    AppClose,
    AppShow,
    AppLocation,
    AppProperties,
    TrayRefresh,
    AppPin,
    AppUnpin
};
std::vector<lmenu::Item> AppMenu(const DockApp& app, bool tray) {
    std::vector<lmenu::Item> menu;
    auto add = [&](UINT id, PCWSTR name, bool danger = false) {
        menu.push_back({id, name, false, danger});
    };
    auto line = [&] { menu.push_back({0, L"", true}); };
    bool running = !app.windows.empty();
    if (tray && running)
        add(AppShow, Tr(L"Show window", L"Mostrar janela"));
    if (!app.launch.empty())
        add(AppOpen, running ? Tr(L"New window", L"Nova janela")
                             : Tr(L"Open", L"Abrir"));
    if (tray) {
        if (!menu.empty())
            line();
        add(AppLocation,
            Tr(L"Open file location", L"Abrir localização do ficheiro"));
        add(AppProperties, Tr(L"Properties", L"Propriedades"));
        line();
        add(TrayRefresh, Tr(L"Refresh icons", L"Atualizar ícones"));
    } else if (app.pin >= 0 || (g_pins.size() < kMaxPins &&
                                !PinText(app.appId, app.exe).empty())) {
        if (!menu.empty())
            line();
        if (app.pin >= 0)
            add(AppUnpin, Tr(L"Unpin from the dock", L"Desafixar da barra"));
        else
            add(AppPin, Tr(L"Pin to the dock", L"Afixar na barra"));
    }
    if (running) {
        if (!menu.empty())
            line();
        add(AppClose,
            app.windows.size() == 1
                ? Tr(L"Close window", L"Fechar janela")
                : Tr(L"Close all windows", L"Fechar todas as janelas"),
            true);
    }
    return menu;
}
// Pins an open app (after the other pins) or removes a pin, and shows the
// result.
void ChangePin(const std::wstring& text, bool pin) {
    std::vector<std::wstring> list;
    bool found = false;
    for (auto& p : g_pins) {
        if (SameText(p.text, text)) {
            found = true;
            if (!pin)
                continue;
        }
        list.push_back(p.text);
    }
    if (text.empty() || found == pin)
        return;  // the settings changed while the menu was open
    if (pin)
        list.push_back(text);
    if (!SavePins(list))
        return;
    LoadPins();
    RebuildApps();
    g_haveGeo = false;  // the same number of apps can still move the thin line
    Relayout(L"pins");
}
void ShowAppMenu(const DockApp& app, POINT at, DWORD trayPid) {
    const bool tray = trayPid != 0;
    const std::wstring pinText = tray          ? L""
                                 : app.pin < 0 ? PinText(app.appId, app.exe)
                                 : size_t(app.pin) < g_pins.size()
                                     ? g_pins[app.pin].text
                                     : L"";
    auto items = AppMenu(app, tray);
    UINT command = lmenu::Track(&app, std::move(items), at, !tray);
    if (g_settings.autoHide)
        SetTimer(g_wnd.load(), kTimerHide, kHideDelayMs, nullptr);
    if (tray && g_panelWnd && IsWindowVisible(g_panelWnd)) {
        // The menu had the focus instead of the panel: give it back, or close
        // the panel if the user went to another window.
        HWND front = GetForegroundWindow();
        if (!command && front && front != g_panelWnd)
            ClosePanel();
        else if (!command)
            SetForegroundWindow(g_panelWnd);
    }
    if (!command)
        return;
    if (tray) {
        if (g_panel != PanelKind::Controls || g_page != Page::Tray)
            return;
        if (command == TrayRefresh ||
            !SameText(TrayProcess(trayPid), app.exe)) {
            LoadPage(Page::Tray);
            RedrawPanel();
            return;
        }
        ClosePanel();
    }
    switch (command) {
        case AppOpen:
            LaunchApp(app);
            break;
        case AppPin:
            ChangePin(pinText, true);
            break;
        case AppUnpin:
            ChangePin(pinText, false);
            break;
        case AppShow:
        case AppClose:
            for (auto target : app.windows) {
                DWORD pid = 0;
                if (!ShowsOnTaskbar(target, &pid) ||
                    (tray && !SameText(TrayProcess(pid), app.exe)))
                    continue;
                if (command == AppShow) {
                    FocusWindow(target);
                    break;
                }
                PostMessageW(target, WM_CLOSE, 0, 0);
            }
            break;
        case AppLocation: {
            auto path = ILCreateFromPathW(app.exe.c_str());
            if (path) {
                SHOpenFolderAndSelectItems(path, 0, nullptr, 0);
                ILFree(path);
            }
            break;
        }
        case AppProperties: {
            SHELLEXECUTEINFOW info{sizeof(info)};
            info.fMask = SEE_MASK_INVOKEIDLIST;
            info.lpVerb = L"properties";
            info.lpFile = app.exe.c_str();
            info.nShow = SW_SHOWNORMAL;
            ShellExecuteExW(&info);
            break;
        }
    }
}

// The Start button's right-click menu: the main entries of Windows' own
// (Win+X), in the dock's menu, opening above the button.
struct StartEntry {
    PCWSTR en, pt;
    PCWSTR target;  // opened with the shell; null: keys or a session action
    WORD keys[2];   // with the Windows key
    UINT session;   // SessionKind
    bool lineAfter, danger;
};
constexpr StartEntry kStartMenu[] = {
    {L"Installed apps", L"Aplicações instaladas", L"ms-settings:appsfeatures"},
    {L"Power options", L"Opções de energia", L"ms-settings:powersleep"},
    {L"System", L"Sistema", L"ms-settings:about"},
    {L"Device Manager", L"Gestor de dispositivos", L"devmgmt.msc"},
    {L"Network connections", L"Ligações de rede", L"ms-settings:network"},
    {L"Disk Management", L"Gestão de discos", L"diskmgmt.msc", {}, 0, true},
    {L"Terminal", L"Terminal", L"wt.exe"},
    {L"Task Manager", L"Gestor de tarefas", L"taskmgr.exe"},
    {L"Settings", L"Definições", L"ms-settings:"},
    {L"File Explorer", L"Explorador de ficheiros", L"explorer.exe"},
    {L"Search", L"Pesquisar", nullptr, {'S'}},
    {L"Run", L"Executar", nullptr, {'R'}, 0, true},
    {L"Lock", L"Bloquear", nullptr, {}, 1},
    {L"Sign out", L"Terminar sessão", nullptr, {}, 3},
    {L"Restart", L"Reiniciar", nullptr, {}, 4, false, true},
    {L"Shut down", L"Encerrar", nullptr, {}, 5, false, true},
};
void RunSession(UINT kind);
void ShowStartMenu(POINT at) {
    std::vector<lmenu::Item> menu;
    for (UINT i = 0; i < ARRAYSIZE(kStartMenu); ++i) {
        const StartEntry& e = kStartMenu[i];
        menu.push_back({i + 1, Tr(e.en, e.pt), false, e.danger});
        if (e.lineAfter)
            menu.push_back({0, L"", true});
    }
    const UINT command = lmenu::Track(nullptr, std::move(menu), at, true);
    if (g_settings.autoHide)
        SetTimer(g_wnd.load(), kTimerHide, kHideDelayMs, nullptr);
    if (!command || command > ARRAYSIZE(kStartMenu))
        return;
    const StartEntry& e = kStartMenu[command - 1];
    if (e.session) {
        RunSession(e.session);
    } else if (e.keys[0]) {
        PressKeys({VK_LWIN, e.keys[0]});
    } else if (e.target) {
        const auto done = reinterpret_cast<INT_PTR>(ShellExecuteW(
            nullptr, L"open", e.target, nullptr, nullptr, SW_SHOWNORMAL));
        if (done <= 32 && !wcscmp(e.target, L"wt.exe"))
            ShellExecuteW(nullptr, L"open", L"powershell.exe", nullptr, nullptr,
                          SW_SHOWNORMAL);  // no Windows Terminal
        else if (done <= 32)
            Wh_Log(L"Start menu: could not open %s (%d)", e.target, int(done));
    }
}

int AppAt(int x, int y) {
    for (size_t i = 0; i < Geo().apps.size(); ++i) {
        const D2D1_RECT_F& r = Geo().apps[i];
        if (x >= r.left && x < r.right && y >= r.top && y < r.bottom) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void OnAppClick(int slot, UINT button) {
    if (slot < 0 || slot >= static_cast<int>(Geo().apps.size())) {
        return;
    }
    if (slot < StartSlots()) {
        if (button == WM_LBUTTONUP) {
            PressKeys({VK_LWIN});
        } else if (button == WM_RBUTTONUP) {
            const D2D1_RECT_F& r = Geo().apps[slot];
            const POINT pos = CurrentWindowPos();
            ShowStartMenu(
                POINT{pos.x + static_cast<LONG>((r.left + r.right) / 2),
                      pos.y + static_cast<LONG>(Geo().bar.top) - 4});
        }
        return;
    }
    const size_t index = slot - StartSlots();
    if (index >= g_apps.size()) {
        return;
    }
    const DockApp app =
        g_apps[index];  // a copy: the menu below can change g_apps
    if (button == WM_MBUTTONUP) {
        LaunchApp(app);
        return;
    }
    if (button == WM_RBUTTONUP) {
        const D2D1_RECT_F& r = Geo().apps[slot];
        POINT pos = CurrentWindowPos();
        ShowAppMenu(app,
                    POINT{pos.x + static_cast<LONG>((r.left + r.right) / 2),
                          pos.y + static_cast<LONG>(Geo().bar.top) - 4});
        return;
    }
    if (app.windows.empty()) {
        LaunchApp(app);
        return;
    }
    const HWND front = GetForegroundWindow();
    const bool inFront = std::find(app.windows.begin(), app.windows.end(),
                                   front) != app.windows.end();
    if (!inFront) {
        FocusWindow(app.windows.front());
    } else if (app.windows.size() == 1) {
        ShowWindowAsync(front, SW_MINIMIZE);
    } else {
        FocusWindow(
            app.windows
                .back());  // the one used longest ago: clicks go round them all
    }
}

constexpr WCHAR kMirrorClass[] = L"Lumen.MonitorDock";
void DestroyMirror(DockScreen& screen) {
    if (g_view == &screen) {
        ClosePanel();
        StopFeedback();
        g_view = &g_primary;
        g_tracking = false;
        g_hoverApp = g_hoverTile = -1;
        g_hoverPart = kPartNone;
    }
    DropGlass(screen.glass);
    RemoveAppBar(screen);
    if (screen.edge)
        DestroyWindow(screen.edge);
    if (screen.wnd)
        DestroyWindow(screen.wnd);
    ReleaseSurface(screen.image);
}
bool CreateMirror() {
    auto s = std::make_unique<DockScreen>();
    constexpr DWORD style =
        WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE;
    s->wnd = CreateWindowExW(style, kMirrorClass, L"Lumen", WS_POPUP, 0, 0, 1,
                             1, nullptr, nullptr, ThisModule(), nullptr);
    s->edge = CreateWindowExW(style, kEdgeClass, L"Lumen edge", WS_POPUP, 0, 0,
                              1, 1, nullptr, nullptr, ThisModule(), nullptr);
    if (!s->wnd || !s->edge ||
        !SetLayeredWindowAttributes(s->edge, 0, 1, LWA_ALPHA)) {
        Wh_Log(L"Dock: could not create monitor windows (%lu)", GetLastError());
        DestroyMirror(*s);
        return false;
    }
    g_more.push_back(std::move(s));
    return true;
}
void LayoutScreen(DockScreen& screen, Geometry g, PCWSTR reason) {
    MeasureDock(g);

    const bool wantReserve = g_settings.reserveSpace && !g_settings.autoHide;
    EnsureAppBar(screen);
    LONG bottom = g.work.bottom;
    if (wantReserve && screen.registered) {
        RECT strip = Reserve(screen, g.monitor, g.winH);
        bottom = strip.bottom;
    } else {
        Unreserve(screen);
        // Re-read: giving the strip back changed the work area.
        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        if (GetMonitorInfoW(g.monitorHandle, &mi)) {
            g.work = mi.rcWork;
        }
        bottom = g.work.bottom;
    }
    const LONG monitorW = g.monitor.right - g.monitor.left;
    g.shown.x = g.monitor.left + (monitorW - g.winW) / 2;
    g.shown.y = bottom - g.winH;
    const LONG side = static_cast<LONG>(g.bar.left);
    g.edge = RECT{g.shown.x + side, bottom - kEdgePx,
                  g.shown.x + side + (LONG)(g.bar.right - g.bar.left), bottom};

    const auto& old = screen.geo;
    const bool changed = !g_haveGeo || old.monitorHandle != g.monitorHandle ||
                         old.winW != g.winW || old.winH != g.winH ||
                         old.scale != g.scale || old.dpi != g.dpi ||
                         old.apps.size() != g.apps.size() ||
                         old.dividerX != g.dividerX;
    if (changed) {
        Wh_Log(L"Dock: %s on %s, %u dpi, %dx%d px (%s)",
               wantReserve ? L"reserved" : L"floating", g.device, g.dpi, g.winW,
               g.winH, reason);
        screen.dirty = true;
    }
    screen.geo = std::move(g);
}

void Relayout(PCWSTR reason) {
    MarkIndicator();
    auto list = ListMonitors();
    auto preferred = ChooseMonitor(list);
    std::vector<Geometry> layouts(1);
    if (!ReadMonitor(layouts.front(), preferred))
        return;
    if (g_settings.allMonitors)
        for (auto& m : list) {
            if (m.handle == preferred)
                continue;
            Geometry g;
            if (ReadMonitor(g, m.handle))
                layouts.push_back(std::move(g));
        }
    // A shell work-area callback can occur during the hover delay. Keep the
    // pending timer and the current cards when the dock hasn't moved.
    auto oldMonitor = Geo().monitorHandle;
    auto oldPosition = Geo().shown;
    float oldScale = Geo().scale;
    auto oldSlots = Geo().apps.size();
    g_primary.wnd = g_wnd.load();
    g_primary.edge = g_edge;
    while (g_more.size() + 1 > layouts.size()) {
        DestroyMirror(*g_more.back());
        g_more.pop_back();
    }
    while (g_more.size() + 1 < layouts.size())
        if (!CreateMirror())
            break;
    // Release old strips before moving either window, including primary-screen
    // swaps.
    size_t index = 0;
    ForScreens([&](DockScreen& s) {
        const auto& next = layouts[index++];
        if (s.geo.monitorHandle &&
            (s.geo.monitorHandle != next.monitorHandle ||
             wcscmp(s.geo.device, next.device) != 0 ||
             !EqualRect(&s.geo.monitor, &next.monitor))) {
            RemoveAppBar(s);
            s.dirty = true;
            if (&s == g_view) {
                ClosePanel();
                StopFeedback();
            }
            SetTimer(g_wnd.load(), kTimerRefit, kRefitMs, nullptr);
        }
    });
    index = 0;
    ForScreens([&](DockScreen& s) {
        LayoutScreen(s, std::move(layouts[index++]), reason);
    });
    if (!g_haveGeo && g_settings.autoHide) {
        if (auto* underMouse = CursorScreen())
            g_view = underMouse;
    }
    g_haveGeo = true;
    ReadFullscreen();
    if (oldMonitor != Geo().monitorHandle || oldPosition.x != Geo().shown.x ||
        oldPosition.y != Geo().shown.y || oldScale != Geo().scale ||
        oldSlots != Geo().apps.size() || wcscmp(reason, L"settings") == 0)
        picker::Hide();
    else
        picker::Refresh();
    UpdateWindows();
    RedrawPanel();
}

void ScheduleRelayout() {
    if (HWND wnd = g_wnd.load()) {
        SetTimer(wnd, kTimerRelayout, kRelayoutMs, nullptr);
    }
}

void SayHelloToExplorer() {
    if (HWND part = FindTopLevel(kExplorerPartClass)) {
        PostMessageW(part, g_msgHello, GetCurrentProcessId(), 0);
    } else {
        Wh_Log(
            L"Dock: the explorer part is not running yet; it will find the "
            L"dock itself");
    }
}

void SayGoodbyeToExplorer() {
    if (HWND part = FindTopLevel(kExplorerPartClass)) {
        DWORD_PTR result;
        SendMessageTimeoutW(part, g_msgBye, GetCurrentProcessId(), 0,
                            SMTO_ABORTIFHUNG, 2000, &result);
    }
}

void SetHover(int tile, int app, int part) {
    if (tile == g_hoverTile && app == g_hoverApp) {
        if (part != g_hoverPart) {
            g_hoverPart = part;
            RedrawTiles(false, tile == kTileMusic, tile == kTileControls);
        }
        return;
    }
    g_hoverTile = tile;
    g_hoverApp = app;
    g_hoverPart = part;
    Redraw();
}

int TileAt(int x, int y) {
    for (size_t i = 0; i < Geo().tiles.size(); ++i) {
        const D2D1_RECT_F& r = Geo().tiles[i];
        if (x >= r.left && x < r.right && y >= r.top && y < r.bottom) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void ApplySettings(bool keepPanel) {
    if (!keepPanel)
        ClosePanel();
    const bool controlsHidden = g_settings.hidden[kTileControls];
    LoadSettings();
    ApplyTheme();
    RestoreLayout();
    // A hidden timer can't be seen nor clicked away: it stops.
    if (g_settings.hidden[kTileTimer])
        tmr::Cancel();
    cal::OnSettings();
    wx::OnSettings();
    g_wheel = 0;
    KillTimer(g_wnd.load(), kSeenTimer);
    g_seenNotices.clear();
    WatchConnections(true);
    if (!NoticesEnabled() || !g_settings.showBanners)
        SyncBanners(false);
    if (NoticesEnabled()) {
        SetAlertPolling(true);
        WatchAlerts();
        RefreshBadge();
    } else {
        SetAlertPolling(false);
        StopAlerts();
        Redraw();
    }
    if (controlsHidden != g_settings.hidden[kTileControls]) {
        if (controlsHidden)
            StartControls();
        else
            StopControls();
    } else if (!controlsHidden)
        HookVolumeKeys(g_settings.hideWindowsPopup);
    g_hoverPart = kPartNone;
    g_hoverTile = -1;
    if (g_keepAwake &&
        (g_settings.hidden[kTileControls] ||
         std::find(g_settings.controls.begin(), g_settings.controls.end(),
                   CenterButton) == g_settings.controls.end())) {
        SetThreadExecutionState(ES_CONTINUOUS);
        g_keepAwake = false;
    }
    Wh_Log(L"Dock: settings changed (tile %d, auto-hide %d, reserve %d)",
           g_settings.tileSize, g_settings.autoHide, g_settings.reserveSpace);
    LoadPins();
    RebuildApps();
    HWND wnd = g_wnd.load();
    KillTimer(wnd, kTimerHide);
    KillTimer(wnd, kTimerAnim);
    g_animating = false;
    g_slide = 0.0f;     // show the result
    g_haveGeo = false;  // forces a redraw
    g_heldUntil = 0;
    Relayout(L"settings");
    RegisterRevealHotkey();
    HookKeepEvents();
    ScheduleTick();  // the seconds ring may have been turned on or off
    if (g_settings.autoHide) {
        SetTimer(wnd, kTimerHide, kFirstHideMs, nullptr);
    }
}

LRESULT CALLBACK EdgeWndProc(HWND hwnd,
                             UINT msg,
                             WPARAM wParam,
                             LPARAM lParam) {
    switch (msg) {
        case WM_MOUSEMOVE: {
            auto* screen = FindScreen(hwnd);
            if (g_settings.autoHide && screen && screen == CursorScreen() &&
                SelectRevealScreen(screen))
                Reveal();
            return 0;
        }
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_NCHITTEST:
            return HTCLIENT;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void Shutdown();

int g_pressTile = -1;
int g_pressPart = kPartNone;

// Worker callbacks always target the controller. Only pointer input changes
// which display owns the interactive panel and the preview picker.
bool RouteDockInput(HWND hwnd, UINT msg) {
    auto* screen = FindScreen(hwnd);
    if (!screen || screen->fullscreen || !g_haveGeo)
        return false;
    if (g_settings.autoHide && hwnd == screen->wnd && !screen->visible)
        return false;
    if (screen == g_view)
        return true;
    if (msg == WM_MOUSELEAVE ||
        (msg == WM_MOUSEMOVE && g_panel != PanelKind::None))
        return false;
    picker::Hide();
    ClosePanel();
    StopFeedback();
    g_tracking = false;
    g_pressApp = g_pressTile = g_hoverTile = g_hoverApp = -1;
    g_pressPart = g_hoverPart = kPartNone;
    RedrawOne();
    g_view = screen;
    return true;
}
LRESULT CALLBACK DockWndProc(HWND hwnd,
                             UINT msg,
                             WPARAM wParam,
                             LPARAM lParam) {
    if (((msg >= WM_MOUSEFIRST && msg <= WM_MOUSELAST) ||
         msg == WM_MOUSELEAVE) &&
        !RouteDockInput(hwnd, msg))
        return 0;
    if (msg != 0 && msg == g_msgTaskbarCreated) {
        // Explorer restarted: its AppBar list is new, and its explorer part is
        // new.
        Wh_Log(L"Dock: Explorer restarted");
        ForScreens([](DockScreen& s) {
            s.registered = s.reserving = false;
            s.reserved = {};
        });
        Relayout(L"Explorer restarted");
        SayHelloToExplorer();
        return 0;
    }
    if (msg != 0 && msg == g_msgAppBar) {
        switch (wParam) {
            case ABN_POSCHANGED:
                ScheduleRelayout();
                break;
            case ABN_FULLSCREENAPP:
                CheckFullscreen();
                break;
        }
        return 0;
    }
    switch (msg) {
        case WM_MOUSEMOVE: {
            if (!g_tracking) {
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                g_tracking = TrackMouseEvent(&tme) != FALSE;
            }
            g_hover = true;
            KillTimer(g_wnd.load(), kTimerHide);
            if (g_animating && g_slideTo > 0.5f) {
                SlideTo(0.0f);  // came back while it was sliding away
            }
            const int x = GET_X_LPARAM(lParam);
            const int y = GET_Y_LPARAM(lParam);
            if (g_dockDrag >= 0) {
                DragDockTile(x);
                return 0;
            }
            int slot = AppAt(x, y);
            if (slot != g_hoverApp ||
                (slot >= 0 && picker::slot < 0 && picker::pending < 0))
                picker::Hover(slot);
            SetHover(TileAt(x, y), slot, WidgetPartAt(x, y));
            return 0;
        }
        case WM_LBUTTONDOWN:
        case WM_MBUTTONDOWN:
        case WM_RBUTTONDOWN: {
            const int x = GET_X_LPARAM(lParam);
            const int y = GET_Y_LPARAM(lParam);
            picker::Hide();
            // Customize open: a widget is picked up to be moved, not clicked.
            if (msg == WM_LBUTTONDOWN && Editing()) {
                const int tile = TileAt(x, y);
                if (tile >= 0) {
                    g_dockDrag = tile;
                    g_dragX = float(x);
                    g_dragGrab = x - Geo().tiles[tile].left;
                    SetCapture(hwnd);
                    Redraw();
                    return 0;
                }
            }
            g_pressApp = AppAt(x, y);
            g_pressTile = msg == WM_LBUTTONDOWN ? TileAt(x, y) : -1;
            g_pressPart =
                msg == WM_LBUTTONDOWN ? WidgetPartAt(x, y) : kPartNone;
            return 0;
        }
        case WM_LBUTTONUP:
        case WM_MBUTTONUP:
        case WM_RBUTTONUP: {
            const int x = GET_X_LPARAM(lParam);
            const int y = GET_Y_LPARAM(lParam);
            if (msg == WM_LBUTTONUP && g_dockDrag >= 0) {
                ReleaseCapture();  // WM_CAPTURECHANGED keeps the new order
                DropDockTile();
                return 0;
            }
            const int app = AppAt(x, y);
            const int pressed = g_pressApp;
            g_pressApp = -1;
            if (msg == WM_RBUTTONUP && (wParam & MK_CONTROL)) {
                ShowEditor();
                return 0;
            }
            if (app >= 0 && app == pressed) {
                OnAppClick(app, msg);
            }
            const int tile = TileAt(x, y);
            if (msg == WM_RBUTTONUP && app < 0 && pressed < 0) {
                ShowEditor();
                return 0;
            }
            const int pressedTile = g_pressTile;
            const int part = WidgetPartAt(x, y);
            const int pressedPart = g_pressPart;
            g_pressTile = -1;
            g_pressPart = kPartNone;
            if (msg == WM_LBUTTONUP && tile >= 0 && tile == pressedTile) {
                OnTileClick(tile, part == pressedPart ? part : kPartBody);
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            picker::DelayHide();
            g_tracking = false;
            g_hover = false;
            SetHover(-1, -1, kPartNone);
            if (g_settings.autoHide) {
                SetTimer(g_wnd.load(), kTimerHide, kHideDelayMs, nullptr);
            }
            return 0;
        case WM_CAPTURECHANGED:
            DropDockTile();  // the drag ended some other way: keep what it did
            return 0;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_ACTIVATE:
            if (auto* view = FindScreen(hwnd); view && view->registered) {
                APPBARDATA abd{};
                abd.cbSize = sizeof(abd);
                abd.hWnd = hwnd;
                SHAppBarMessage(ABM_ACTIVATE, &abd);
            }
            break;
        case WM_WINDOWPOSCHANGED: {
            // Someone else moved the dock (not us, not mid-slide): put it back.
            const WINDOWPOS* wp = reinterpret_cast<const WINDOWPOS*>(lParam);
            if (g_haveGeo && !g_animating && !(wp->flags & SWP_NOMOVE)) {
                auto* screen = FindScreen(hwnd);
                if (!screen)
                    break;
                POINT want = screen->geo.shown;
                if (!screen->visible)
                    break;
                want.y += SlideOffset(screen->geo);
                if (wp->x != want.x || wp->y != want.y) {
                    ScheduleRelayout();
                }
            }
            break;
        }
        case WM_TIMER:
            switch (wParam) {
                case kTimerRelayout:
                    KillTimer(hwnd, kTimerRelayout);
                    Relayout(L"screen change");
                    return 0;
                case kTimerHide:
                    OnHideTimer();
                    return 0;
                case tmr::kTimerEnd:
                    tmr::OnEnd();
                    return 0;
                case tmr::kTimerBlink:
                    tmr::OnBlink();
                    return 0;
                case kTimerJiggle:
                    OnJiggle();
                    return 0;
                case kTimerKeep:
                    CheckKeepShown();
                    return 0;
                case kTimerAnim:
                    OnAnimationFrame();
                    return 0;
                case kTimerRefit:
                    KillTimer(hwnd, kTimerRefit);
                    ForScreens(RefitMaximized);
                    return 0;
                case picker::kOpen:
                case picker::kLeave:
                    picker::Timer(wParam);
                    return 0;
                case kTimerApps:
                    RefreshApps();
                    return 0;
                case kSeenTimer:
                    FinishSeen();
                    return 0;
                case kBluetoothPoll:
                    if (!g_btWatches.empty())
                        KillTimer(hwnd,
                                  kBluetoothPoll);  // one-shot after a change
                    CheckConnections();
                    return 0;
                case kFeedbackFrame:
                    FeedbackFrame();
                    NextConnection();
                    return 0;
                case kFeedbackEnd:
                    KillTimer(hwnd, kFeedbackEnd);
                    g_feedback.leaving = true;
                    g_feedback.from = g_feedback.opacity;
                    g_feedback.start = GetTickCount64();
                    SetTimer(hwnd, kFeedbackFrame, 15, nullptr);
                    FeedbackFrame();
                    NextConnection();
                    return 0;
                case kAlertPoll:
                    // Only a fallback: NotificationChanged or the change signal
                    // bring the news, and without access there is nothing to
                    // read. Then the timer stops for good.
                    if (g_alertToken.value || g_alertSignal || !g_listener) {
                        KillTimer(hwnd, kAlertPoll);
                        return 0;
                    }
                    if (!g_alertBusy && !(HistoryOpen() && g_pending))
                        RefreshBadge();
                    return 0;
                case kAlertDebounce:
                    KillTimer(hwnd, kAlertDebounce);
                    if (g_panel == PanelKind::Controls &&
                        g_page == Page::Notices && !g_banner) {
                        if (!g_pending)
                            LoadPage(Page::Notices);
                        else
                            g_alertAgain = true;
                    } else
                        RefreshBadge();
                    return 0;
                case kRefreshDevices:
                    KillTimer(hwnd, kRefreshDevices);
                    if (g_panel == PanelKind::Controls &&
                        g_page == Page::Wifi && !g_pending)
                        LoadPage(Page::Wifi);
                    return 0;
                case kTimerTick:
                    OnTick();
                    return 0;
            }
            break;
        case kWmMusic: {
            std::unique_ptr<MusicState> state(
                reinterpret_cast<MusicState*>(lParam));
            if (state) {
                OnMusicState(std::move(*state));
            }
            return 0;
        }
        case WM_DISPLAYCHANGE:
        case WM_DPICHANGED:
            ScheduleRelayout();
            return 0;
        case WM_SETTINGCHANGE:
            if (wParam == SPI_SETWORKAREA || wParam == 0) {
                ScheduleRelayout();
            }
            if (wParam == 0) {  // also the 12/24-hour clock
                const bool before = g_hour24;
                ReadTimeFormat();
                if (g_hour24 != before) {
                    Redraw();
                    RedrawPanel();
                }
            }
            return 0;
        case WM_MOUSEWHEEL: {
            POINT p{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            if (ScreenToClient(hwnd, &p) &&
                WidgetPartAt(p.x, p.y) == kControlBase + VolumeButton)
                VolumeWheel(wParam);
            return 0;
        }
        case WM_ENDSESSION:
            if (wParam)
                SyncBanners(false);
            return 0;
        case kWmWork:
            RunResults();
            return 0;
        case kWmAlerts:
            if (NoticesEnabled()) {
                if (wParam) {
                    WatchAlerts();
                    // Access granted but no events from Windows: look every 1.5
                    // s instead.
                    if (g_polling && g_listener && !g_alertToken.value &&
                        !g_alertSignal)
                        SetTimer(hwnd, kAlertPoll, 1500, nullptr);
                }
                SetTimer(hwnd, kAlertDebounce, 100, nullptr);
            }
            return 0;
        case kWmBluetooth:  // a paired device changed: read the list once
                            // things settle
            if (!g_btWatches.empty())
                SetTimer(hwnd, kBluetoothPoll, 300, nullptr);
            return 0;
        case kWmVolumeKey:
            if (!g_settings.hidden[kTileControls])
                VolumeKey(static_cast<UINT>(wParam));
            return 0;
        case kWmAudio:
            if (g_settings.hidden[kTileControls])
                return 0;
            if (wParam) {
                BindOutput();
                CheckConnections();
            } else
                ReadVolume();
            VolumeFeedback(wParam != 0);
            if (wParam && !g_pending && g_panel == PanelKind::Controls &&
                g_page == Page::Outputs)
                LoadPage(Page::Outputs);
            RedrawTiles(false, false, true);
            if (g_panel == PanelKind::Controls)
                RedrawPanel();
            return 0;
        case WM_POWERBROADCAST:
            if (wParam == PBT_POWERSETTINGCHANGE && lParam && g_lightNotify) {
                auto p = reinterpret_cast<POWERBROADCAST_SETTING*>(lParam);
                if (IsEqualGUID(p->PowerSetting, kDisplayLight) &&
                    p->DataLength >= 1 && p->Data[0] <= 100) {
                    int level = p->Data[0];
                    if (g_lastLight >= 0 && g_lastLight != level)
                        ShowFeedback(Feedback::Light, level);
                    g_lastLight = level;
                    if (g_panel == PanelKind::Controls &&
                        g_page == Page::Home && !g_dragLight &&
                        !g_model.external)
                        g_model.brightness = level;
                }
            }
            if (wParam == PBT_APMRESUMEAUTOMATIC && g_outputs) {
                BindOutput();
                VolumeFeedback(true);
            }
            ReadPower();
            RedrawTiles(false, false, true);
            if (g_panel == PanelKind::Controls)
                RedrawPanel();
            if (wParam == PBT_APMRESUMEAUTOMATIC) {
                ScheduleRelayout();
                SayHelloToExplorer();
            }
            return TRUE;
        case WM_HOTKEY:
            if (wParam == kHotkeyId) {
                OnRevealHotkey();
            }
            return 0;
        case kWmSettings:
            ApplySettings();
            return 0;
        case kWmQuit:
            Shutdown();
            return 0;
        case WM_DESTROY:
            g_wnd = nullptr;
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

LRESULT CALLBACK MirrorWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    // No duplicate settings, audio, hotkey, timers or shutdown handling.
    if ((msg >= WM_MOUSEFIRST && msg <= WM_MOUSELAST) || msg == WM_MOUSELEAVE ||
        msg == WM_MOUSEACTIVATE || msg == WM_ACTIVATE ||
        msg == WM_WINDOWPOSCHANGED || msg == WM_DPICHANGED ||
        (msg && msg == g_msgAppBar))
        return DockWndProc(hwnd, msg, wp, lp);
    if (msg == WM_CLOSE)
        return 0;
    return DefWindowProcW(hwnd, msg, wp, lp);
}

void ReleaseDrawing() {
    DropRenderTarget();
    ReleaseSurface(g_primary.image);
    ReleaseSurface(g_panelSurface);
    DropFormats();
    ReleaseGlyphs();
    SafeRelease(g_dwrite);
    SafeRelease(g_wic);
    SafeRelease(g_d2d);
}

void Shutdown() {
    HWND wnd = g_wnd.load();
    picker::Shutdown();
    lmenu::Shutdown();
    if (g_keepAwake)
        SetThreadExecutionState(ES_CONTINUOUS);
    ClosePanel();
    // First what other programs notice; the waits below can use up the time to
    // close.
    SayGoodbyeToExplorer();
    if (g_hotkeyRegistered && wnd) {
        UnregisterHotKey(wnd, kHotkeyId);
        g_hotkeyRegistered = false;
    }
    if (g_foregroundHook) {
        UnhookWinEvent(g_foregroundHook);
        g_foregroundHook = nullptr;
    }
    UnhookWindowEvents();
    UnhookKeepEvents();
    g_view = &g_primary;
    for (auto& s : g_more)
        DestroyMirror(*s);
    g_more.clear();
    RemoveAppBar(g_primary);
    SyncBanners(false);
    SetAlertPolling(false);
    StopAlerts();
    WatchConnections(false);
    photos::Clear(true);
    cal::Stop();
    wx::Stop();
    StopWorker();
    StopControls();
    StopMusic();
    if (g_panelWnd) {
        DestroyWindow(g_panelWnd);
        g_panelWnd = nullptr;
        DropGlass(g_panelGlass);
    }
    if (wnd) {
        KillTimer(wnd, kTimerTick);
    }
    DropGlass(g_primary.glass);
    if (g_edge) {
        DestroyWindow(g_edge);
        g_edge = nullptr;
    }
    if (wnd) {
        DestroyWindow(wnd);  // WM_DESTROY ends the message loop
    } else {
        PostQuitMessage(0);
    }
}

bool CreateDock() {
    RestoreLayout();
    HINSTANCE instance = ThisModule();
    g_msgTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    g_msgHello = RegisterWindowMessageW(kMsgHello);
    g_msgBye = RegisterWindowMessageW(kMsgBye);
    g_msgAppBar = RegisterWindowMessageW(kMsgAppBar);

    HRESULT hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &g_d2d);
    if (FAILED(hr)) {
        Wh_Log(L"Dock: D2D1CreateFactory failed (0x%08lX)", hr);
        return false;
    }
    hr = DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,
                             __uuidof(IDWriteFactory),
                             reinterpret_cast<IUnknown**>(&g_dwrite));
    if (FAILED(hr)) {
        Wh_Log(
            L"Dock: DWriteCreateFactory failed (0x%08lX); the widgets show no "
            L"text",
            hr);
        g_dwrite = nullptr;
    }
    PickFont();
    CreateGlyphs();
    ReadTimeFormat();
    g_pt = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_PORTUGUESE;
    GetLocalTime(&g_now);

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = DockWndProc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kDockClass;
    if (!RegisterClassExW(&wc)) {
        Wh_Log(L"Dock: RegisterClassEx failed (%lu)", GetLastError());
        return false;
    }
    wc.lpszClassName = kMirrorClass;
    wc.lpfnWndProc = MirrorWndProc;
    if (!RegisterClassExW(&wc))
        Wh_Log(L"Dock: secondary displays unavailable (%lu)", GetLastError());
    WNDCLASSEXW ec{};
    ec.cbSize = sizeof(ec);
    ec.lpfnWndProc = EdgeWndProc;
    ec.hInstance = instance;
    ec.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    ec.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
    ec.lpszClassName = kEdgeClass;
    if (!RegisterClassExW(&ec)) {
        Wh_Log(L"Dock: RegisterClassEx (edge) failed (%lu)", GetLastError());
        return false;
    }
    WNDCLASSEXW pc{};
    pc.cbSize = sizeof(pc);
    pc.lpfnWndProc = PanelWndProc;
    pc.hInstance = instance;
    pc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    pc.lpszClassName = kPanelClass;
    if (!RegisterClassExW(&pc)) {
        Wh_Log(L"Dock: RegisterClassEx (panel) failed (%lu); no panels",
               GetLastError());
    }

    pc.lpfnWndProc = picker::Proc;
    pc.lpszClassName = picker::kClass;
    if (!RegisterClassExW(&pc))
        Wh_Log(L"Dock: window previews unavailable (%lu)", GetLastError());

    pc.lpfnWndProc = lmenu::Proc;
    pc.lpszClassName = lmenu::kClass;
    if (!RegisterClassExW(&pc))
        Wh_Log(L"Dock: Lumen menus unavailable (%lu)", GetLastError());
    WNDCLASSEXW gc{};
    gc.cbSize = sizeof(gc);
    gc.lpfnWndProc = GlassWndProc;
    gc.hInstance = instance;
    gc.hbrBackground = static_cast<HBRUSH>(
        GetStockObject(BLACK_BRUSH));  // black = clear glass
    gc.lpszClassName = kGlassClass;
    if (!RegisterClassExW(&gc))
        Wh_Log(L"Dock: glass unavailable (%lu)", GetLastError());

    const DWORD exStyle =
        WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE;
    HWND wnd = CreateWindowExW(exStyle, kDockClass, L"Lumen", WS_POPUP, 0, 0, 1,
                               1, nullptr, nullptr, instance, nullptr);
    if (!wnd) {
        Wh_Log(L"Dock: CreateWindowEx failed (%lu)", GetLastError());
        return false;
    }
    g_wnd = wnd;
    g_edge = CreateWindowExW(exStyle, kEdgeClass, L"Lumen edge", WS_POPUP, 0, 0,
                             1, 1, nullptr, nullptr, instance, nullptr);
    if (g_edge) {
        // Alpha 1 of 255: invisible, but it still gets the mouse.
        SetLayeredWindowAttributes(g_edge, 0, 1, LWA_ALPHA);
    } else {
        Wh_Log(
            L"Dock: the reveal strip could not be created (%lu); auto-hide is "
            L"off",
            GetLastError());
        g_settings.autoHide = false;
    }

    // If Windhawk runs elevated, Explorer (not elevated) must still reach the
    // dock.
    for (UINT m : {g_msgTaskbarCreated, g_msgAppBar}) {
        ChangeWindowMessageFilterEx(wnd, m, MSGFLT_ALLOW, nullptr);
    }

    g_foregroundHook =
        SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND,
                        nullptr, OnForegroundChanged, 0, 0,
                        WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    if (!g_foregroundHook) {
        Wh_Log(
            L"Dock: SetWinEventHook failed; full screen is only seen through "
            L"the AppBar");
    }

    hr = CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                          CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&g_wic));
    if (FAILED(hr)) {
        Wh_Log(L"Dock: no WIC (0x%08lX); apps show without icons", hr);
    }
    LoadPins();
    RebuildApps();
    HookWindowEvents();

    if (!g_settings.hidden[kTileControls])
        StartControls();
    banners::Restore();
    cal::Refresh(false);
    cal::g_wide = false;
    wx::OnSettings();
    if (NoticesEnabled()) {
        SetAlertPolling(true);
        WatchAlerts();
        RefreshBadge();
    }
    Relayout(L"start");
    WatchConnections(true);
    if (NoticesEnabled())
        g_front = FrontIdentity(GetForegroundWindow());
    RegisterRevealHotkey();
    HookKeepEvents();
    CheckFullscreen();
    SayHelloToExplorer();
    StartMusic();
    ScheduleTick();
    if (g_settings.autoHide) {
        SetTimer(wnd, kTimerHide, kFirstHideMs, nullptr);
    }
    return true;
}

DWORD WINAPI DockThread(void*) {
    // Physical pixels everywhere: the dock draws for each monitor's own DPI.
    UsePerMonitorDpiOnThisThread();
    // The shell (shortcuts, app icons) and WIC need COM on this thread.
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    // Keeps COM up until the process ends (never given back). Otherwise the
    // last CoUninitialize unloads Windows' notification library (wpnapps.dll),
    // which crashes in its own cleanup. Looked up at run time: Windhawk's
    // 32-bit ole32 import library does not have it.
    void* cookie =
        nullptr;  // CO_MTA_USAGE_COOKIE, only declared for Windows 8 and later
    auto* keep = reinterpret_cast<HRESULT(WINAPI*)(void**)>(GetProcAddress(
        GetModuleHandleW(L"combase.dll"), "CoIncrementMTAUsage"));
    if (HRESULT hr = keep ? keep(&cookie) : E_NOTIMPL; FAILED(hr)) {
        Wh_Log(L"Dock: CoIncrementMTAUsage failed (0x%08lX)", hr);
    }

    if (CreateDock()) {
        MSG msg;
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    } else {
        Wh_Log(L"Dock: could not start; nothing was changed");
        Shutdown();
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
        }
    }
    ReleaseDrawing();
    ReleaseCompositor();
    HINSTANCE instance = ThisModule();
    UnregisterClassW(kMirrorClass, instance);
    UnregisterClassW(kDockClass, instance);
    UnregisterClassW(kEdgeClass, instance);
    UnregisterClassW(picker::kClass, instance);
    UnregisterClassW(lmenu::kClass, instance);
    UnregisterClassW(kGlassClass, instance);
    UnregisterClassW(kPanelClass, instance);
    if (SUCCEEDED(com)) {
        CoUninitialize();
    }
    Wh_Log(L"Dock: closed");
    return 0;
}

BOOL Init() {
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_thread = g_stop
                   ? CreateThread(nullptr, 0, DockThread, nullptr, 0, nullptr)
                   : nullptr;
    if (!g_thread) {
        Wh_Log(L"Dock: CreateThread failed (%lu)", GetLastError());
        ExitProcess(1);
    }
    return TRUE;
}

void SettingsChanged() {
    if (HWND wnd = g_wnd.load()) {
        PostMessageW(wnd, kWmSettings, 0, 0);
    }
}

void Uninit() {
    if (g_stop) {
        SetEvent(g_stop);
    }
    if (HWND wnd = g_wnd.load()) {
        PostMessageW(wnd, kWmQuit, 0, 0);
    }
    if (g_thread) {
        WaitForSingleObject(g_thread, 5000);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    // The tool-mod code below ends this process (it only exists for the dock).
}

}  // namespace dock

// ---------------------------------------------------------------------------------------------
// Which process is this?
// ---------------------------------------------------------------------------------------------

// explorer.exe: the explorer part. windhawk.exe: the tool-mod code below starts
// a dedicated windhawk.exe process for this mod, and the dock runs there.

}  // namespace

// Windows 11 check and settings, for both parts.
bool LumenPrepare(PCWSTR part) {
    DWORD build = 0;
    if (!IsSupportedWindows(&build)) {
        Wh_Log(
            L"Lumen needs Windows 11 (this is build %lu); doing nothing here",
            build);
        return false;
    }
    if (!IsKnownBuild(build)) {
        Wh_Log(
            L"Windows build %lu was not tested with Lumen; it only uses public "
            L"APIs, so it "
            L"carries on",
            build);
    }
    LoadSettings();
    Wh_Log(L"Lumen: %s, build %lu", part, build);
    return true;
}

// The dock's own process (see the tool-mod code below).
BOOL WhTool_ModInit() {
    g_role = Role::Dock;
    if (!LumenPrepare(L"dock process")) {
        return FALSE;
    }
    dock::ApplyTheme();
    return dock::Init();
}

void WhTool_ModSettingsChanged() {
    dock::SettingsChanged();
}

void WhTool_ModUninit() {
    dock::Uninit();
    // Everything is closed and put back. End here instead of in the ExitProcess
    // below, which would still run wpnapps.dll's cleanup, the one that crashes
    // (see DockThread).
    TerminateProcess(GetCurrentProcess(), 0);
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
// Lumen also targets explorer.exe: the snippet's Wh_Mod* functions are renamed
// WhToolSnippet_* and called from the Wh_Mod* functions at the very end only in
// windhawk.exe.

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL WhToolSnippet_ModInit() {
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

void WhToolSnippet_ModAfterInit() {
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

void WhToolSnippet_ModSettingsChanged() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void WhToolSnippet_ModUninit() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk entry points: explorer.exe runs the explorer part, windhawk.exe the
// code above.

bool IsExplorerProcess() {
    WCHAR path[MAX_PATH];
    PCWSTR exe = ExeName(path, ARRAYSIZE(path));
    return exe && _wcsicmp(exe, L"explorer.exe") == 0;
}

BOOL Wh_ModInit() {
    if (!IsExplorerProcess()) {
        return WhToolSnippet_ModInit();
    }
    g_role = Role::Explorer;
    if (!LumenPrepare(L"explorer part")) {
        return FALSE;
    }
    return ex::Init();
}

void Wh_ModAfterInit() {
    if (g_role == Role::Explorer) {
        ex::AfterInit();
    } else {
        WhToolSnippet_ModAfterInit();
    }
}

void Wh_ModBeforeUninit() {
    if (g_role == Role::Explorer) {
        ex::BeforeUninit();
    }
}

void Wh_ModUninit() {
    if (g_role == Role::Explorer) {
        ex::Uninit();
    } else {
        WhToolSnippet_ModUninit();
    }
}

void Wh_ModSettingsChanged() {
    if (g_role != Role::Explorer) {
        WhToolSnippet_ModSettingsChanged();
    }
}
