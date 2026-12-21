// ==WindhawkMod==
// @id              lumen-dock
// @name            Lumen Dock
// @description     Swap the Windows taskbar for a light, floating dock with your apps, music, quick controls and messages in one place.
// @description:pt  Troca a barra de tarefas do Windows por uma dock flutuante e leve, com as tuas apps, a música, os controlos rápidos e as mensagens num só sítio.
// @version         0.0.1
// @author          strikerRx
// @github          https://github.com/JohnnyCSilva
// @include         explorer.exe
// @include         windhawk.exe
// @compilerOptions -ld2d1 -ldwrite -ldwmapi -lshell32 -lole32 -loleaut32 -lgdi32 -luser32 -lwindowscodecs -luuid -lruntimeobject -ladvapi32 -lwbemuuid -lwlanapi -ldxva2 -lpowrprof -lwinhttp
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Lumen

A calm, floating dock that takes the place of the Windows taskbar. Your apps, your music, quick settings and new messages, all one glance away, drawn natively with Direct2D and idle when nothing changes.

![The dock](https://i.imgur.com/8oxYX1I.png)

![Volume indicator above the dock](https://i.imgur.com/EtG4pWR.png)

![Music panel](https://i.imgur.com/ziWv9dc.png)

- **Switch windows.** Hover over a running app to see live previews of its windows, then click one to bring it forward, even when minimized. Each dot is a window; the active one becomes a short bar.
- **Right-click, the Lumen way.** App menus match the dock's style and work with the keyboard too.
- **Hidden icons, without the taskbar.** Open background apps from a tidy grid. Right-click an icon for the app's own menu, with Exit and everything else, just like the Windows tray. For apps that added their icon before Lumen was turned on, the app's own menu works once the app updates its icon or after Explorer restarts; until then Lumen shows its own menu.
- **Stay in control.** Change volume and brightness, switch audio outputs, check Wi-Fi, Bluetooth and battery. Volume and brightness keys show only Lumen's indicator, never two at once.
- **See who's writing.** New messages appear above the dock. Hover to open the app or clear the notification. When you bring an app to the front, its notifications are cleared from the Windows notification center too, as if you had read them.
- **Keep the music close.** Choose a compact player or click the cover for full playback controls.
- **Make it yours.** Six themes (dark, light, two glass styles and two without a bar), every monitor or just one, pinned apps, auto-hide, and right-click a widget to hide it or drag it into place.

The Windows taskbar stays out of sight, even when the Start menu opens, and comes back as soon as you turn the mod off. Lumen does not change your taskbar settings: while it runs, Explorer is told the taskbar auto-hides so the space is free (if that hook cannot be set up, auto-hide itself is switched on and put back when the dock closes). Disable other taskbar replacements before enabling Lumen.

The dock runs in its own Windhawk tool process, so a problem there never affects Explorer: the taskbar simply comes back.

## How Lumen differs from Mac Island & Dock

Lumen was inspired by Mac Island & Dock, but it is a different idea. Mac Island & Dock recreates the macOS island at the top of the screen. Lumen is only a taskbar replacement: one bar at the bottom with your apps and, for now, three widgets (clock, quick controls and music), with more widget types and customisation planned in future updates. There is no island and nothing at the top of the screen.

## Privacy and what Lumen changes

- **Notifications.** Sender photos and banners require notification access, which you grant from the dock. Lumen reads the picture reference for displayed notifications from the local Windows notification database in read-only mode. Pictures load locally; if none is available, Lumen shows the app icon or initial.
- **WhatsApp photos (off by default).** With "Load WhatsApp contact photos from the internet" on, the photo of a notification from the official WhatsApp app is requested over HTTPS from *.whatsapp.net (the address WhatsApp put in the notification), through your system proxy, each time that notification is drawn.
- **Windows banners (off by default).** With "Hide Windows' own banners for apps" on, Lumen turns off "Show notification banners" for non-system apps in Windows Settings, so only Lumen's banner shows. The original values are kept in the mod's storage and put back when the option is turned off, the dock closes or the mod is disabled. If both Lumen processes are killed, or the mod is removed while Explorer is not running, the banners may stay off: turn them on again in Settings > System > Notifications.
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
- hideWindowsBanners: false
  $name: Hide Windows' own banners for apps
  $name:pt: Esconder as faixas do Windows das apps
  $description: >-
    Off by default. When on, Lumen turns off "Show notification banners" for every non-system
    app in Windows Settings (HKCU\Software\Microsoft\Windows\CurrentVersion\Notifications\Settings),
    so only Lumen's banner shows. The originals are saved in the mod's storage and put back when
    this is turned off, the dock closes or the mod is disabled. If both Lumen processes are
    killed, or the mod is removed while Explorer is not running, the banners may stay off: turn
    them on again in Settings > System > Notifications.
  $description:pt: >-
    Desligado por defeito. Ligado, a Lumen desliga "Mostrar faixas de notificação" em todas as
    apps que não são do sistema, nas Definições do Windows, para só aparecer o aviso da Lumen. Os
    valores originais ficam guardados no mod e são repostos quando isto se desliga, quando a dock
    fecha ou quando o mod é desativado. Se os dois processos da Lumen forem terminados à força,
    ou o mod for removido com o Explorer fechado, as faixas podem ficar desligadas: volta a ligá-las
    em Definições > Sistema > Notificações.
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
- hideClock: false
  $name: Hide the clock
  $name:pt: Esconder relógio
- hideControls: false
  $name: Hide the controls
  $name:pt: Esconder controlos
- hideMusic: false
  $name: Hide the music
  $name:pt: Esconder música
- widgetOrder: clock,controls,music
  $name: Widget order
  $name:pt: Ordem dos widgets
  $options:
  - clock,controls,music: Clock · Controls · Music
  - clock,music,controls: Clock · Music · Controls
  - controls,clock,music: Controls · Clock · Music
  - controls,music,clock: Controls · Music · Clock
  - music,clock,controls: Music · Clock · Controls
  - music,controls,clock: Music · Controls · Clock
  $options:pt:
  - clock,controls,music: Relógio · Controlos · Música
  - clock,music,controls: Relógio · Música · Controlos
  - controls,clock,music: Controlos · Relógio · Música
  - controls,music,clock: Controlos · Música · Relógio
  - music,clock,controls: Música · Relógio · Controlos
  - music,controls,clock: Música · Controlos · Relógio
- controlOrder: commandCenter,volume,battery,notifications,tray
  $name: Control buttons
  $name:pt: Botões dos controlos
  $description: >-
    The buttons in the order you want, separated by commas. Leave out the ones you don't want:
    commandCenter, volume, battery, notifications, tray
  $description:pt: >-
    Escreve os botões pela ordem desejada, separados por vírgulas. Omite os que não queres:
    commandCenter, volume, battery, notifications, tray
- clock:
  - secondsRing: true
    $name: Seconds ring
  - showDay: false
    $name: Show the day
  $name: Clock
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
*/
// ==/WindhawkModSettings==

// How it works
// ------------
// The same file runs in two processes:
//
// * explorer.exe (the "explorer part"): hooks ShowWindow / ShowWindowAsync / SetWindowPos so
//   Explorer itself can never show its taskbars while the dock is up, sets the taskbar to
//   auto-hide so it gives its space back, and puts everything back when the dock goes away. It
//   never depends on the dock: it waits on the dock's process and restores the taskbar when that
//   process ends, however it ends.
// * windhawk.exe (a "tool mod" process, see the end of the file): the dock (window, drawing,
//   AppBar, auto-hide). Windhawk starts it and owns its lifetime. A crash there only ends that
//   process: Explorer restores its taskbar.
//
// The two talk with registered window messages: the dock says hello (wParam = its process id)
// and goodbye; Explorer's TaskbarCreated tells the dock that Explorer restarted.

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
#include <memory>
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>

// Music: Windows' media sessions (the list the media flyout shows), read with C++/WinRT.
#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Storage.Streams.h>
// Logos of Store apps (the shell cannot draw them in a 32-bit process).
#include <winrt/Windows.Management.Deployment.h>
#include <winrt/Windows.ApplicationModel.Core.h>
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
constexpr wchar_t kMsgHello[] = L"Lumen.DockHello";      // dock -> explorer, wParam = dock pid
constexpr wchar_t kMsgBye[] = L"Lumen.DockBye";          // dock -> explorer, wParam = dock pid
// Window property on the dock: it shows its own volume/brightness indicator right now, so the
// explorer part keeps Windows' popup away. Gone with the dock's window, whatever ends it.
constexpr wchar_t kPropIndicator[] = L"Lumen.ShowsIndicator";
constexpr wchar_t kMsgAppBar[] = L"Lumen.DockAppBar";    // shell -> dock (AppBar callback)
constexpr wchar_t kSavedTaskbarState[] = L"savedTaskbarState";
constexpr wchar_t kExplorerStarts[] = L"explorerStarts";

// dock -> explorer (WM_COPYDATA): open a tray icon's own menu, as a right click on it would.
constexpr ULONG_PTR kCopyTrayMenu = 0x4C4D4E31;
struct TrayMenuRequest {
    uint64_t hwnd;  // the icon's owner window (unused when guid is set)
    UINT uid;
    GUID guid;      // GUID_NULL: the icon is known by hwnd + uid
    POINT at;       // where the menu goes, in screen pixels
};
// Sent from the 32-bit dock (Windhawk 1.7) to the 64-bit Explorer: same layout in both.
static_assert(sizeof(TrayMenuRequest) == 40);

struct Settings {
    int tileSize;
    int padding;
    int spacing;
    int distance;
    int radius;
    bool autoHide;
    bool reserveSpace;
    bool allMonitors;
    bool secondsRing;
    bool showDay;
    bool animations,showBanners,hideWindowsPopup,hideWindowsBanners,whatsAppPhotos;
    bool albumAccent;
    bool popupAccent;
    bool hidden[3];
    enum Format { Normal, Compact, Mini } format;
    std::vector<int> widgets;
    std::vector<int> controls;
    COLORREF accent;
    int theme;                // ThemeId
    int monitor;            // 0 = primary, n = \\.\DISPLAYn
    WCHAR revealHotkey[64];   // as typed in the settings; parsed by the dock
    bool showStart;
    bool showRunning;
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

enum ControlId { CenterButton, VolumeButton, BatteryButton, NoticesButton, TrayButton };

std::vector<int> ReadOrder(PCWSTR key, std::initializer_list<PCWSTR> names, bool required) {
    PCWSTR raw = Wh_GetStringSetting(key);
    std::wstring input = raw ? raw : L"";
    Wh_FreeStringSetting(raw);
    std::vector<int> order;
    auto append = [&](int id) {
        if (std::find(order.begin(), order.end(), id) == order.end()) order.push_back(id);
    };
    constexpr PCWSTR sep = L",; \t";
    size_t pos = input.find_first_not_of(sep);
    while (pos != std::wstring::npos) {
        size_t end = input.find_first_of(sep, pos);
        auto token = input.substr(pos, end - pos);
        int i = 0;
        for (auto name : names) {
            if (!_wcsicmp(name, token.c_str())) append(i);
            ++i;
        }
        pos = input.find_first_not_of(sep, end);
    }
    if (required || order.empty()) {
        for (int i = 0; i < static_cast<int>(names.size()); ++i) append(i);
    }
    return order;
}

void LoadSettings() {
    g_settings.widgets = ReadOrder(L"widgetOrder", {L"clock", L"controls", L"music"}, true);
    g_settings.controls = ReadOrder(L"controlOrder",
        {L"commandCenter", L"volume", L"battery", L"notifications", L"tray"}, false);
    g_settings.tileSize = ClampInt(Wh_GetIntSetting(L"tileSize"), 24, 120);
    g_settings.padding = ClampInt(Wh_GetIntSetting(L"padding"), 0, 30);
    g_settings.spacing = ClampInt(Wh_GetIntSetting(L"spacing"), 0, 30);
    g_settings.distance = ClampInt(Wh_GetIntSetting(L"distance"), 0, 60);
    g_settings.radius = ClampInt(Wh_GetIntSetting(L"radius"), 0, 40);
    g_settings.autoHide = Wh_GetIntSetting(L"autoHide") != 0;
    g_settings.reserveSpace = Wh_GetIntSetting(L"reserveSpace") != 0;
    g_settings.secondsRing = Wh_GetIntSetting(L"clock.secondsRing") != 0;
    g_settings.showDay = Wh_GetIntSetting(L"clock.showDay") != 0;
    g_settings.animations=Wh_GetIntSetting(L"animations")!=0;
    g_settings.showBanners=Wh_GetIntSetting(L"showBanners")!=0;
    g_settings.hideWindowsPopup=Wh_GetIntSetting(L"hideWindowsPopup")!=0;
    g_settings.hideWindowsBanners=Wh_GetIntSetting(L"hideWindowsBanners")!=0;
    g_settings.whatsAppPhotos=Wh_GetIntSetting(L"whatsAppPhotos")!=0;
    g_settings.hidden[0] = Wh_GetIntSetting(L"hideClock") != 0;
    g_settings.hidden[1] = Wh_GetIntSetting(L"hideControls") != 0;
    g_settings.hidden[2] = Wh_GetIntSetting(L"hideMusic") != 0;
    g_settings.popupAccent = Wh_GetIntSetting(L"music.popupAccent") != 0;
    PCWSTR format = Wh_GetStringSetting(L"music.format");
    g_settings.format = format && !_wcsicmp(format, L"compact") ? Settings::Compact :
                        format && !_wcsicmp(format, L"mini") ? Settings::Mini : Settings::Normal;
    Wh_FreeStringSetting(format);
    g_settings.albumAccent = Wh_GetIntSetting(L"music.albumAccent") != 0;
    PCWSTR accent = Wh_GetStringSetting(L"accent");
    g_settings.accent = ParseColor(accent, RGB(0x0a, 0x84, 0xff));
    Wh_FreeStringSetting(accent);
    PCWSTR theme = Wh_GetStringSetting(L"theme");
    g_settings.theme = 0;  // dark, also for anything unknown
    if (theme) {
        PCWSTR names[] = {L"dark", L"light", L"glassDark", L"glassClear", L"clearLight", L"clearDark"};
        for (int i = 0; i < int(ARRAYSIZE(names)); ++i)
            if (!_wcsicmp(theme, names[i])) g_settings.theme = i;
        if (!_wcsicmp(theme, L"glass")) g_settings.theme = 2;  // the earlier single Glass
    }
    Wh_FreeStringSetting(theme);
    g_settings.allMonitors = Wh_GetIntSetting(L"allMonitors") != 0;
    g_settings.monitor = ClampInt(Wh_GetIntSetting(L"monitor"), 0, 32);
    PCWSTR hotkey = Wh_GetStringSetting(L"revealHotkey");
    wcsncpy_s(g_settings.revealHotkey, hotkey ? hotkey : L"", _TRUNCATE);
    Wh_FreeStringSetting(hotkey);
    g_settings.showStart = Wh_GetIntSetting(L"showStart") != 0;
    g_settings.showRunning = Wh_GetIntSetting(L"showRunning") != 0;
    g_settings.pinnedApps.clear();
    for (int i = 0; i < 64; ++i) {
        PCWSTR pin = Wh_GetStringSetting(L"pinnedApps[%d]", i);
        if (pin && *pin) {
            g_settings.pinnedApps.push_back(pin);
        }
        Wh_FreeStringSetting(pin);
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
            return static_cast<UINT>(c);  // VK_A.. and VK_0.. are the ASCII codes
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

// Parses "Ctrl+Alt+D". At least one modifier and exactly one key; spaces around '+' are fine.
// Returns false for empty text or anything it does not understand (`*error` says what).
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
        } else if (TokenIs(start, len, L"Win") || TokenIs(start, len, L"Windows")) {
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

// Finds a top-level window by class name. FindWindow did not see the explorer part's window
// from another process on the test machine, so this walks the windows and compares names.
struct ClassSearch {
    PCWSTR cls;
    HWND found;
};

BOOL CALLBACK MatchClass(HWND hwnd, LPARAM param) {
    auto* search = reinterpret_cast<ClassSearch*>(param);
    WCHAR name[64];
    if (GetClassNameW(hwnd, name, ARRAYSIZE(name)) > 0 && wcscmp(name, search->cls) == 0) {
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

// Windows 11 starts at build 22000. The builds below are the ones Lumen was checked on; the
// explorer part only uses public APIs, so other Windows 11 builds run too, with a log line.
bool IsSupportedWindows(DWORD* buildOut) {
    using RtlGetVersionFn = LONG(WINAPI*)(PRTL_OSVERSIONINFOW);
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    if (!ntdll) {
        return false;
    }
    auto rtlGetVersion =
        reinterpret_cast<RtlGetVersionFn>(GetProcAddress(ntdll, "RtlGetVersion"));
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

// windhawk_api.h includes <windows.h> with an older target version, so these two (Windows 10
// 1607 / 8.1 and up, always there on Windows 11) are looked up at run time.
UINT DpiForMonitor(HMONITOR monitor) {
    using Fn = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static Fn fn = [] {
        HMODULE shcore = LoadLibraryExW(L"shcore.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        return shcore ? reinterpret_cast<Fn>(GetProcAddress(shcore, "GetDpiForMonitor")) : nullptr;
    }();
    UINT x = 96, y = 96;
    if (!fn || FAILED(fn(monitor, 0 /* MDT_EFFECTIVE_DPI */, &x, &y)) || x == 0) {
        return 96;
    }
    return x;
}

void UsePerMonitorDpiOnThisThread() {
    using Fn = HANDLE(WINAPI*)(HANDLE);
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    auto fn = user32 ? reinterpret_cast<Fn>(GetProcAddress(user32, "SetThreadDpiAwarenessContext"))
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

// Optional (setting hideWindowsBanners, off by default): turn off Windows' own banners for
// non-system apps while Lumen shows its own. The original value (including absence) is kept in
// the mod's Windhawk storage, one numbered slot per app, across a crash or mod upgrade.
namespace banners {
constexpr PCWSTR kSettings=L"Software\\Microsoft\\Windows\\CurrentVersion\\Notifications\\Settings";
constexpr PCWSTR kOldBackup=L"Software\\Lumen\\BannerBackup.v1";  // earlier versions only
constexpr PCWSTR kCount=L"BannerBackupCount";
struct Key {
    HKEY handle=nullptr;
    ~Key(){if (handle) RegCloseKey(handle);}
    Key()=default;
    Key(const Key&)=delete;
};
bool SystemSender(PCWSTR name) {
    if (!name || !*name || wcschr(name,L'\\')) return true;
    for (auto prefix:{L"Windows.",L"Microsoft.Windows.",L"Microsoft.AAD.",L"Microsoft.SecHealthUI",
                      L"Microsoft.WindowsStore",L"Microsoft.WindowsFeedbackHub",L"Microsoft.WindowsDefender",
                      L"MicrosoftCorporationII.WindowsSecurity",L"Microsoft.SystemSettings",L"Microsoft.Windows_",L"MicrosoftWindows."})
        if (!_wcsnicmp(name,prefix,wcslen(prefix))) return true;
    return false;
}
struct Original { DWORD present=0,value=0; };
struct Saved { Original old; WCHAR app[256]{}; };  // one storage slot
LONG Read(HKEY key,PCWSTR name,DWORD& value) {
    DWORD bytes=sizeof(value);
    return RegGetValueW(key,nullptr,name,RRF_RT_REG_DWORD,nullptr,&value,&bytes);
}
std::wstring SlotName(int i) { return L"BannerBackup" + std::to_wstring(i); }
std::vector<Saved> LoadSaved() {
    std::vector<Saved> all;
    int count=std::clamp(Wh_GetIntValue(kCount,0),0,4096);
    for (int i=0;i<count;++i) {
        Saved s{};
        if (Wh_GetBinaryValue(SlotName(i).c_str(),&s,sizeof(s))==sizeof(s) && s.old.present<=1) {
            s.app[ARRAYSIZE(s.app)-1]=0;
            all.push_back(s);
        }
    }
    return all;
}
bool StoreSaved(const std::vector<Saved>& all) {
    int before=std::clamp(Wh_GetIntValue(kCount,0),0,4096);
    bool ok=true;
    for (int i=0;i<int(all.size());++i)
        ok&=Wh_SetBinaryValue(SlotName(i).c_str(),&all[i],sizeof(Saved))!=FALSE;
    for (int i=int(all.size());i<before;++i) Wh_DeleteValue(SlotName(i).c_str());
    if (all.empty()) Wh_DeleteValue(kCount);
    else ok&=Wh_SetIntValue(kCount,int(all.size()))!=FALSE;
    return ok;
}
// Puts one app's value back. False if it must be tried again later.
bool PutBack(HKEY settings,PCWSTR app,const Original& old) {
    if (SystemSender(app)) return true;
    Key key;
    LONG err=RegOpenKeyExW(settings,app,0,KEY_QUERY_VALUE|KEY_SET_VALUE,&key.handle);
    if (err==ERROR_SUCCESS) {
        DWORD now=0;
        err=Read(key.handle,L"ShowBanner",now);
        // Do not undo a change the user made in Windows while Lumen was running.
        if (err==ERROR_SUCCESS && now==0) {
            err=old.present ? RegSetValueExW(key.handle,L"ShowBanner",0,REG_DWORD,
                 reinterpret_cast<const BYTE*>(&old.value),sizeof(old.value)) :
                 RegDeleteValueW(key.handle,L"ShowBanner");
        }
    }
    if (err==ERROR_SUCCESS || err==ERROR_FILE_NOT_FOUND) return true;
    Wh_Log(L"Notifications: restore deferred (%ld)",err);
    return false;
}
// Earlier versions kept the backup under HKCU\Software\Lumen: put it back, then remove the key.
void RestoreOldBackup(HKEY settings) {
    Key backup;
    if (RegOpenKeyExW(HKEY_CURRENT_USER,kOldBackup,0,KEY_QUERY_VALUE|KEY_SET_VALUE,&backup.handle)!=ERROR_SUCCESS)
        return;
    DWORD count=0;
    if (RegQueryInfoKeyW(backup.handle,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,&count,
                         nullptr,nullptr,nullptr,nullptr)!=ERROR_SUCCESS) return;
    bool all=true;
    while (count) {
        WCHAR name[256]{};
        Original old{};
        DWORD chars=ARRAYSIZE(name),type=0,size=sizeof(old);
        if (RegEnumValueW(backup.handle,--count,name,&chars,nullptr,&type,reinterpret_cast<BYTE*>(&old),&size)!=ERROR_SUCCESS ||
            type!=REG_BINARY || size!=sizeof(old) || old.present>1) continue;
        if (PutBack(settings,name,old)) RegDeleteValueW(backup.handle,name);
        else all=false;
    }
    if (all) {
        RegCloseKey(backup.handle);
        backup.handle=nullptr;
        RegDeleteKeyW(HKEY_CURRENT_USER,kOldBackup);
        RegDeleteKeyW(HKEY_CURRENT_USER,L"Software\\Lumen");  // only if nothing else is in it
    }
}
void Restore() {
    Key settings;
    if (RegOpenKeyExW(HKEY_CURRENT_USER,kSettings,0,KEY_ENUMERATE_SUB_KEYS,&settings.handle)!=ERROR_SUCCESS) return;
    RestoreOldBackup(settings.handle);
    auto saved=LoadSaved();
    if (saved.empty()) return;
    std::vector<Saved> left;
    for (const auto& s:saved)
        if (!PutBack(settings.handle,s.app,s.old)) left.push_back(s);
    StoreSaved(left);
}
void HideKnown() {
    Key settings;
    if (RegOpenKeyExW(HKEY_CURRENT_USER,kSettings,0,KEY_ENUMERATE_SUB_KEYS,&settings.handle)!=ERROR_SUCCESS) {
        Wh_Log(L"Notifications: cannot read banner settings; leaving Windows banners on");
        return;
    }
    auto saved=LoadSaved();
    auto known=[&](PCWSTR app){
        return std::any_of(saved.begin(),saved.end(),[&](const Saved& s){return !_wcsicmp(s.app,app);});
    };
    WCHAR name[256];
    for (DWORD i=0;RegEnumKeyW(settings.handle,i,name,ARRAYSIZE(name))==ERROR_SUCCESS;++i) {
        if (SystemSender(name) || known(name)) continue;
        Key app;
        if (RegOpenKeyExW(settings.handle,name,0,KEY_QUERY_VALUE|KEY_SET_VALUE,&app.handle)!=ERROR_SUCCESS) continue;
        DWORD enabled=1;
        if (Read(app.handle,L"Enabled",enabled)==ERROR_SUCCESS && enabled==0) continue;
        Saved s{};
        LONG status=Read(app.handle,L"ShowBanner",s.old.value);
        if (status==ERROR_SUCCESS) {
            if (!s.old.value) continue;
            s.old.present=1;
        } else if (status!=ERROR_FILE_NOT_FOUND) continue;
        wcsncpy_s(s.app,name,_TRUNCATE);
        // Saved first: a value is only changed once its original is safe in storage.
        saved.push_back(s);
        if (!Wh_SetBinaryValue(SlotName(int(saved.size())-1).c_str(),&s,sizeof(s)) ||
            !Wh_SetIntValue(kCount,int(saved.size()))) {
            saved.pop_back();
            StoreSaved(saved);
            Wh_Log(L"Notifications: cannot save banner settings; leaving Windows banners on");
            return;
        }
        DWORD off=0;
        if (RegSetValueExW(app.handle,L"ShowBanner",0,REG_DWORD,reinterpret_cast<const BYTE*>(&off),sizeof(off))!=ERROR_SUCCESS) {
            saved.pop_back();
            StoreSaved(saved);
            Wh_Log(L"Notifications: Windows kept an app banner enabled");
        }
    }
}
} // namespace banners

namespace ex {

constexpr UINT kWmDockGone = WM_APP + 1;
constexpr UINT kWmStop = WM_APP + 2;
constexpr UINT_PTR kTimerReapply = 1;

std::atomic<bool> g_hideBars{false};   // read by the hooks on Explorer's threads
std::atomic<bool> g_stopping{false};
bool g_disabled = false;               // set in Wh_ModInit, read-only afterwards
HANDLE g_thread = nullptr;
HANDLE g_hooksReady = nullptr;         // set in Wh_ModAfterInit, when the hooks are live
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
    return wcscmp(name, L"Shell_TrayWnd") == 0 || wcscmp(name, L"Shell_SecondaryTrayWnd") == 0;
}

bool IsOwnTaskbar(HWND hwnd) {
    if (!hwnd || !IsTaskbarClass(hwnd)) {
        return false;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    return pid == GetCurrentProcessId();
}

// Windows' volume/brightness popup is a XAML window of this Explorer. Other panels (the task
// switcher, for one) use the same class; its thread is the one Windows names "HardwareConfirmator".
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
    HANDLE thread = tid && pid == GetCurrentProcessId()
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

// True while the dock shows its own indicator (it says so with a property on its window).
bool ShouldHidePopup(HWND hwnd) {
    const HWND dock = g_dockWnd.load(std::memory_order_relaxed);
    return dock && !g_stopping && IsWindowsPopup(hwnd) && GetPropW(dock, kPropIndicator);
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

BOOL WINAPI SetWindowPos_Hook(HWND hwnd, HWND after, int x, int y, int cx, int cy, UINT flags) {
    if ((flags & SWP_SHOWWINDOW) && ShouldKeepHidden(hwnd)) {
        flags &= ~SWP_SHOWWINDOW;
    }
    return SetWindowPos_Original(hwnd, after, x, y, cx, cy, flags);
}

// DWM cloak: even when Explorer shows a bar by a path the hooks do not see (the Start menu
// unhides the auto-hide bar), DWM does not draw it and it gets no clicks.
constexpr DWORD kDwmCloak = 13;  // DWMWA_CLOAK
void CloakBar(HWND bar, BOOL on) {
    HRESULT hr = DwmSetWindowAttribute(bar, kDwmCloak, &on, sizeof(on));
    if (FAILED(hr)) {
        Wh_Log(L"Explorer: DWMWA_CLOAK %d failed (0x%08X)", on, static_cast<unsigned>(hr));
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
        while ((h = FindWindowExW(nullptr, h, cls, nullptr)) != nullptr && bars.all.size() < 32) {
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
// Explorer leaves the taskbar's strip out of the work area only when the taskbar auto-hides.
// While Lumen hides the bars, TrayUI::GetAutoHideFlags (Taskbar.dll) reports auto-hide on, and
// the work area is recomputed by switching auto-hide over and straight back. The stored setting
// ends exactly as it was. If the symbol cannot be found, the older way below is used: the
// setting itself is switched on, saved in the mod's storage and put back on Restore.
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
        {{L"public: virtual unsigned int __cdecl TrayUI::GetAutoHideFlags(void)"},
         &GetAutoHideFlags_Original, GetAutoHideFlags_Hook},
    };
    if (!WindhawkUtils::HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks))) {
        Wh_Log(L"Explorer: TrayUI::GetAutoHideFlags not found; the taskbar's auto-hide setting "
               L"is switched on while the dock is up instead");
        return false;
    }
    g_autoHideHooked = true;
    return true;
}
// Taskbar.dll was not loaded yet when the mod started (Explorer starting): hook it when it is.
decltype(&LoadLibraryExW) LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR name, HANDLE file, DWORD flags) {
    HMODULE module = LoadLibraryExW_Original(name, file, flags);
    if (module && name && !g_autoHideHooked) {
        size_t len = wcslen(name);
        constexpr size_t kLen = 11;  // "taskbar.dll"
        if (len >= kLen && !_wcsicmp(name + len - kLen, L"taskbar.dll") &&
            (len == kLen || name[len - kLen - 1] == L'\\' || name[len - kLen - 1] == L'/') &&
            !g_taskbarDllSeen.exchange(true) && HookTaskbarDll(module)) {
            Wh_ApplyHookOperations();
        }
    }
    return module;
}
// Explorer recomputes the work area when auto-hide changes: switch it over and back.
void RecomputeWorkArea(HWND tray, UINT real) {
    SetTaskbarState(tray, real ^ ABS_AUTOHIDE);
    SetTaskbarState(tray, real);
}

// Other taskbar replacements loaded in this Explorer: Lumen steps aside instead of fighting.
PCWSTR FindConflictingShellMod() {
    if (GetModuleHandleW(L"StartAllBackX64.dll") || GetModuleHandleW(L"StartAllBackARM64.dll")) {
        return L"StartAllBack";
    }
    if (GetModuleHandleW(L"ExplorerPatcher.amd64.dll") ||
        GetModuleHandleW(L"ExplorerPatcher.arm64.dll")) {
        return L"ExplorerPatcher";
    }
    // ExplorerPatcher also loads itself as %WINDIR%\dxgi.dll (the real one is in System32).
    if (HMODULE dxgi = GetModuleHandleW(L"dxgi.dll")) {
        WCHAR path[MAX_PATH];
        WCHAR windir[MAX_PATH];
        WCHAR expected[MAX_PATH + 16];
        if (GetModuleFileNameW(dxgi, path, MAX_PATH) && GetWindowsDirectoryW(windir, MAX_PATH)) {
            swprintf_s(expected, L"%s\\dxgi.dll", windir);
            if (_wcsicmp(path, expected) == 0) {
                return L"ExplorerPatcher";
            }
        }
    }
    return nullptr;
}

// Puts the taskbar back exactly as it was. Safe to call any number of times, from any thread.
void Restore() {
    if (HWND popup = g_cloakedPopup.exchange(nullptr); popup && IsWindow(popup)) {
        CloakBar(popup, FALSE);
    }
    bool wasHiding = g_hideBars.exchange(false);
    int saved = Wh_GetIntValue(kSavedTaskbarState, -1);
    if (!wasHiding && saved < 0) {
        return;
    }
    Bars bars = FindBars();
    if (bars.all.empty()) {
        // Explorer has no taskbar yet (or is closing): keep the saved state for the next try.
        Wh_Log(L"Explorer: no taskbar to restore yet; keeping the saved state");
        return;
    }
    g_reportAutoHide = false;
    if (saved >= 0 && bars.primary) {
        SetTaskbarState(bars.primary, static_cast<UINT>(saved));  // the older way (or an earlier version)
    } else if (g_workAreaGiven && bars.primary) {
        RecomputeWorkArea(bars.primary, GetTaskbarState(bars.primary));
    }
    g_workAreaGiven = false;
    for (HWND bar : bars.all) {
        CloakBar(bar, FALSE);
        ShowWindowAsync(bar, SW_SHOWNA);  // g_hideBars is off: the hook lets it through
    }
    Wh_DeleteValue(kSavedTaskbarState);
    g_loggedHidden = false;
    Wh_Log(L"Explorer: taskbar restored (%zu bar(s), state %d)", bars.all.size(), saved);
}

// Hides every taskbar of this Explorer. Idempotent and quiet when nothing changes, because
// it also runs after WM_SETTINGCHANGE (which our own ABM_SETSTATE causes).
void ApplyHide() {
    if (g_disabled || g_stopping || !ShowWindow_Original) {
        return;
    }
    if (PCWSTR other = FindConflictingShellMod()) {
        Wh_Log(L"Explorer: %s is loaded; Lumen leaves the taskbar alone", other);
        Restore();
        return;
    }
    // On first: from now on Explorer cannot show a bar, even one it is still creating.
    g_hideBars = true;
    Bars bars = FindBars();
    if (bars.all.empty()) {
        return;  // TaskbarCreated brings us back here
    }
    if (bars.primary && g_autoHideHooked) {
        // A setting switched on the older way (an earlier version): put it back first.
        int old = Wh_GetIntValue(kSavedTaskbarState, -1);
        if (old >= 0) {
            SetTaskbarState(bars.primary, static_cast<UINT>(old));
            Wh_DeleteValue(kSavedTaskbarState);
            g_workAreaGiven = false;
        }
        if (!g_workAreaGiven) {
            UINT real = GetTaskbarState(bars.primary);  // read before the hook reports auto-hide
            g_reportAutoHide = true;
            RecomputeWorkArea(bars.primary, real);
            g_workAreaGiven = true;
        }
    } else if (bars.primary) {
        int saved = Wh_GetIntValue(kSavedTaskbarState, -1);
        UINT now = GetTaskbarState(bars.primary);
        if (saved < 0) {
            saved = static_cast<int>(now);
            Wh_SetIntValue(kSavedTaskbarState, saved);
        }
        // Auto-hide makes the taskbar give its strip back to the work area.
        UINT want = ABS_AUTOHIDE | (static_cast<UINT>(saved) & ABS_ALWAYSONTOP);
        if (now != want) {
            SetTaskbarState(bars.primary, want);
        }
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
        Wh_Log(L"Explorer: taskbar hidden (%d of %zu bar(s) were showing)", hidden,
               bars.all.size());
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
            !RegisterWaitForSingleObject(&g_dockWait, g_dockProcess, DockProcessEnded,
                                         reinterpret_cast<PVOID>(static_cast<DWORD_PTR>(pid)),
                                         INFINITE, WT_EXECUTEONLYONCE)) {
            Wh_Log(L"Explorer: cannot watch the dock process (error %lu); the taskbar comes "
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

// Tray icons as apps register them: Shell_NotifyIcon sends WM_COPYDATA (dwData 1) to
// Shell_TrayWnd. Only what a right click needs is kept: the owner, its id and the message the
// app wants its clicks in. The shell's own table cannot be read.
struct TrayNid32 {  // handles as 32-bit values, so 32- and 64-bit apps send the same layout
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
std::vector<TrayIcon> g_trayIcons;  // under g_trayLock: written on the taskbar's thread
HHOOK g_trayHook = nullptr;         // helper-thread only
DWORD g_trayThread = 0;
std::atomic<bool> g_trayLayoutLogged{false};

void NoteTrayIcon(DWORD message, HWND hwnd, UINT uid, UINT flags, UINT callback, UINT version,
                  const GUID& guid) {
    const bool byGuid = (flags & NIF_GUID) && guid != GUID_NULL;
    AcquireSRWLockExclusive(&g_trayLock);
    auto it = std::find_if(g_trayIcons.begin(), g_trayIcons.end(), [&](const TrayIcon& t) {
        return byGuid ? t.guid == guid : t.guid == GUID_NULL && t.hwnd == hwnd && t.uid == uid;
    });
    if (message == NIM_DELETE) {
        if (it != g_trayIcons.end()) g_trayIcons.erase(it);
    } else if (message == NIM_ADD || message == NIM_MODIFY || message == NIM_SETVERSION) {
        if (it == g_trayIcons.end() && g_trayIcons.size() < 512) {
            g_trayIcons.push_back({});
            it = g_trayIcons.end() - 1;
            it->guid = byGuid ? guid : GUID_NULL;
        }
        if (it != g_trayIcons.end()) {
            it->hwnd = hwnd;
            it->uid = uid;
            if (flags & NIF_MESSAGE) it->callback = callback;
            if (message == NIM_SETVERSION) it->version = version;
        }
    }
    ReleaseSRWLockExclusive(&g_trayLock);
}

LRESULT CALLBACK TrayCallWndProc(int code, WPARAM wParam, LPARAM lParam) {
    auto* call = reinterpret_cast<const CWPSTRUCT*>(lParam);
    if (code == HC_ACTION && call && call->message == WM_COPYDATA && call->lParam) {
        auto* cds = reinterpret_cast<const COPYDATASTRUCT*>(call->lParam);
        if (cds->dwData == 1 && cds->lpData && cds->cbData >= 2 * sizeof(DWORD) &&
            *static_cast<const DWORD*>(cds->lpData) == kTraySignature) {
            if (!g_trayLayoutLogged.exchange(true)) {
                Wh_Log(L"Explorer: tray data is %lu bytes (32-bit layout %zu, native %zu)",
                       cds->cbData, sizeof(TrayCopy32), sizeof(TrayCopyNative));
            }
            if (cds->cbData == sizeof(TrayCopyNative)) {
                auto* d = static_cast<const TrayCopyNative*>(cds->lpData);
                NoteTrayIcon(d->message, d->nid.hWnd, d->nid.uID, d->nid.uFlags,
                             d->nid.uCallbackMessage, d->nid.uVersion, d->nid.guidItem);
            } else if (cds->cbData >= sizeof(TrayCopy32)) {
                auto* d = static_cast<const TrayCopy32*>(cds->lpData);
                NoteTrayIcon(d->message, reinterpret_cast<HWND>(static_cast<ULONG_PTR>(d->nid.hWnd)),
                             d->nid.uID, d->nid.uFlags, d->nid.uCallbackMessage, d->nid.uVersion,
                             d->nid.guidItem);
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

// Watches the taskbar's thread. Again after TaskbarCreated: a new taskbar may be a new thread.
void HookTray() {
    if (g_disabled) return;
    HWND tray = FindBars().primary;
    DWORD thread = tray ? GetWindowThreadProcessId(tray, nullptr) : 0;
    if (!thread || thread == g_trayThread) return;
    UnhookTray();
    AcquireSRWLockExclusive(&g_trayLock);
    g_trayIcons.clear();
    ReleaseSRWLockExclusive(&g_trayLock);
    g_trayHook = SetWindowsHookExW(WH_CALLWNDPROC, TrayCallWndProc, nullptr, thread);
    if (!g_trayHook) {
        Wh_Log(L"Explorer: SetWindowsHookEx failed (%lu); tray app menus unavailable",
               GetLastError());
        return;
    }
    g_trayThread = thread;
}

// Replays a right click on a tray icon, as the shell does, so the app opens its own menu.
bool OpenTrayMenu(const TrayMenuRequest& req) {
    TrayIcon icon;
    bool found = false;
    AcquireSRWLockShared(&g_trayLock);
    for (const auto& t : g_trayIcons) {
        if (req.guid != GUID_NULL ? t.guid == req.guid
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
            PostMessageW(icon.hwnd, icon.callback, MAKEWPARAM(req.at.x, req.at.y),
                         MAKELPARAM(step, icon.uid));
        } else if (step != WM_CONTEXTMENU || icon.version >= NOTIFYICON_VERSION) {
            PostMessageW(icon.hwnd, icon.callback, icon.uid, step);
        }
    }
    return true;
}

// Explorer showed a bar anyway (the hooks missed the path): hide it again at once.
void CALLBACK OnBarShown(HWINEVENTHOOK, DWORD, HWND hwnd, LONG idObject, LONG idChild, DWORD,
                         DWORD) {
    static bool s_logged = false;
    if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF || g_stopping) {
        return;
    }
    // Windows' popup, shown past the hooks: DWM stops drawing it (it hides by itself later),
    // until it shows again at a time when the dock has no indicator of its own.
    if (IsWindowsPopup(hwnd)) {
        const bool hide = ShouldHidePopup(hwnd);
        if (hide != (g_cloakedPopup == hwnd)) {
            CloakBar(hwnd, hide);
            g_cloakedPopup = hide ? hwnd : nullptr;
            if (hide) Wh_Log(L"Explorer: Windows' popup was shown past the hooks; cloaked");
        }
        return;
    }
    if (!ShouldKeepHidden(hwnd)) {
        return;
    }
    CloakBar(hwnd, TRUE);
    ShowWindowAsync_Original(hwnd, SW_HIDE);  // async: the bar's thread may be busy
    if (!s_logged) {
        Wh_Log(L"Explorer: a bar was shown past the hooks; hidden again");
        s_logged = true;
    }
}

LRESULT CALLBACK PartWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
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
            if (cds && cds->dwData == kCopyTrayMenu && cds->cbData == sizeof(TrayMenuRequest) &&
                cds->lpData) {
                return OpenTrayMenu(*static_cast<const TrayMenuRequest*>(cds->lpData));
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
    // The hooks go live after Wh_ModInit returns; hiding a bar needs ShowWindow_Original.
    if (g_hooksReady && WaitForSingleObject(g_hooksReady, 5000) != WAIT_OBJECT_0) {
        Wh_Log(L"Explorer: Wh_ModAfterInit did not come; carrying on");
    }
    Wh_Log(L"Explorer: helper thread running%s", g_disabled ? L" (taskbar part off)" : L"");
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
    // A hidden top-level window (not message-only): it must receive the TaskbarCreated
    // broadcast, and the dock finds it with FindWindow.
    HWND hwnd = CreateWindowExW(WS_EX_TOOLWINDOW, kExplorerPartClass, L"Lumen", WS_POPUP, 0, 0,
                                0, 0, nullptr, nullptr, instance, nullptr);
    if (!hwnd) {
        Wh_Log(L"Explorer: CreateWindowEx failed (%lu)", GetLastError());
        UnregisterClassW(kExplorerPartClass, instance);
        return 1;
    }
    g_wnd = hwnd;
    if (g_stopping) {  // Uninit came before the window existed: it posted nothing to us
        DestroyWindow(hwnd);
    }
    ChangeWindowMessageFilterEx(hwnd, g_msgHello, MSGFLT_ALLOW, nullptr);
    ChangeWindowMessageFilterEx(hwnd, g_msgBye, MSGFLT_ALLOW, nullptr);
    ChangeWindowMessageFilterEx(hwnd, WM_COPYDATA, MSGFLT_ALLOW, nullptr);
    Wh_Log(L"Explorer: helper window ready");

    // Icons added before the mod was on are learnt when their app next updates them (or after
    // an Explorer restart); until then the dock shows its own menu for them.
    HookTray();

    // Is a dock already up? If not, a taskbar left hidden by an earlier run comes back. Windhawk
    // starts the dock (its tool process), which then says hello.
    if (DWORD pid = g_disabled ? 0 : FindDockPid()) {
        OnDockHello(pid);
    } else {
        Restore();
    }

    HWINEVENTHOOK showHook = nullptr;
    if (!g_disabled) {
        showHook = SetWinEventHook(EVENT_OBJECT_SHOW, EVENT_OBJECT_SHOW, nullptr, OnBarShown,
                                   GetCurrentProcessId(), 0, WINEVENT_OUTOFCONTEXT);
        if (!showHook) {
            Wh_Log(L"Explorer: SetWinEventHook failed (%lu); only the hooks keep the bar hidden",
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

// Only the shell Explorer: folder windows in their own process carry "/factory" or "-Embedding".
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

// True on the third Explorer start in less than a minute (two restarts): the explorer part
// then does nothing in this Explorer, in case it is the reason.
bool IsRestartLoop() {
    FILETIME created, exited, kernel, user, now;
    if (!GetProcessTimes(GetCurrentProcess(), &created, &exited, &kernel, &user)) {
        return false;
    }
    GetSystemTimeAsFileTime(&now);
    LONGLONG nowSec = FileTimeSeconds(now);
    if (nowSec - FileTimeSeconds(created) > 30) {
        return false;  // the mod was turned on in an Explorer that was already running
    }
    LONGLONG starts[2] = {0, 0};
    if (Wh_GetBinaryValue(kExplorerStarts, starts, sizeof(starts)) != sizeof(starts)) {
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
        Wh_Log(L"Explorer: restarted twice in under a minute; the explorer part stays off in "
               L"this Explorer and the taskbar stays");
    }
    if (!g_disabled) {
        if (!WindhawkUtils::SetFunctionHook(ShowWindow, ShowWindow_Hook, &ShowWindow_Original) ||
            !WindhawkUtils::SetFunctionHook(ShowWindowAsync, ShowWindowAsync_Hook,
                                            &ShowWindowAsync_Original) ||
            !WindhawkUtils::SetFunctionHook(SetWindowPos, SetWindowPos_Hook,
                                            &SetWindowPos_Original)) {
            Wh_Log(L"Explorer: could not hook the window functions; the taskbar stays");
            g_disabled = true;
        }
        if (!g_disabled) {
            if (HMODULE taskbar = GetModuleHandleW(L"taskbar.dll")) {
                g_taskbarDllSeen = true;
                HookTaskbarDll(taskbar);
            } else if (HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll")) {
                auto* load = reinterpret_cast<decltype(&LoadLibraryExW)>(
                    GetProcAddress(kernelBase, "LoadLibraryExW"));
                if (!load || !WindhawkUtils::SetFunctionHook(load, LoadLibraryExW_Hook,
                                                             &LoadLibraryExW_Original))
                    Wh_Log(L"Explorer: cannot watch for Taskbar.dll; auto-hide is switched on instead");
            }
        }
    }
    // The helper thread starts here (it waits for g_hooksReady before touching any bar), so it
    // runs even if Wh_ModAfterInit never comes.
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
        SetEvent(g_hooksReady);  // a thread still waiting for it must not wait any longer
    }
    if (g_thread) {
        // Its code is in this module: it must be gone before Windhawk unloads us. Nothing it does
        // blocks for long, and it sees the stop request at any point (see PartThread).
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
constexpr UINT kHideDelayMs = 650;     // pointer away this long -> slide away
constexpr UINT kFirstHideMs = 1500;    // after start, so the dock is seen once
constexpr UINT kSlideMs = 230;
constexpr UINT kRelayoutMs = 120;
constexpr UINT kRefitMs = 400;
constexpr UINT kRevealHoldMs = 2500;   // the shortcut keeps the dock up at least this long
constexpr int kHotkeyId = 1;
constexpr int kEdgePx = 2;             // physical px at the bottom that reveal a hidden dock

HANDLE g_stop = nullptr;
HANDLE g_thread = nullptr;
DWORD g_threadId = 0;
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
    bool glass;            // the desktop shows blurred through the bar
};

// Text, panels, menus and controls.
struct Palette {
    D2D1_COLOR_F fg, dim, faint, track, input, hover, card, cardLine, onAccent;
};

constexpr Theme kBlack = {
    Rgba(9, 9, 10, 0.97f),         // --g-bar
    Rgba(255, 255, 255, 0.08f),    // --g-bar-line
    Rgba(255, 255, 255, 0.05f),    // --g-bar-highlight
    Rgba(0x18, 0x18, 0x1a),        // --g-tile
    Rgba(0x21, 0x21, 0x24),        // --g-tile-hover
    Rgba(255, 255, 255, 0.05f),    // --g-tile-line
    Rgba(255, 255, 255, 0.04f),    // --g-tile-highlight
    Rgba(0, 0, 0, 0.5f),           // --g-bar-shadow colour
    1.0f, false, false,
};
constexpr Theme kWhite = {
    Rgba(250, 250, 252, 0.97f), Rgba(0, 0, 0, 0.09f), Rgba(255, 255, 255, 0.9f),
    Rgba(0, 0, 0, 0.038f), Rgba(0, 0, 0, 0.065f), Rgba(0, 0, 0, 0.05f),
    Rgba(255, 255, 255, 0.7f), Rgba(16, 18, 40), 0.45f, false, false,
};
// Glass: DWM blurs the desktop behind the bar and the panels; they only add a light tint and
// a fine border. Dark: near-black icon tiles. Clear: milky, see-through tiles.
constexpr Theme kGlassDark = {
    Rgba(16, 18, 24, 0.36f), Rgba(255, 255, 255, 0.16f), Rgba(255, 255, 255, 0.16f),
    Rgba(8, 8, 10, 0.58f), Rgba(34, 36, 42, 0.62f), Rgba(255, 255, 255, 0.12f),
    Rgba(255, 255, 255, 0.08f), Rgba(0, 0, 0), 0.7f, false, true,
};
constexpr Theme kGlassClear = {
    Rgba(40, 44, 52, 0.16f), Rgba(255, 255, 255, 0.28f), Rgba(255, 255, 255, 0.32f),
    Rgba(255, 255, 255, 0.12f), Rgba(255, 255, 255, 0.22f), Rgba(255, 255, 255, 0.30f),
    Rgba(255, 255, 255, 0.30f), Rgba(0, 0, 0), 0.5f, false, true,
};
constexpr Theme kClearDark = {  // clear + widget style black
    Rgba(0, 0, 0, 0), Rgba(0, 0, 0, 0), Rgba(0, 0, 0, 0),
    Rgba(12, 12, 15, 0.86f), Rgba(24, 24, 28, 0.9f), Rgba(255, 255, 255, 0.08f),
    Rgba(255, 255, 255, 0.06f), Rgba(0, 0, 0), 0.6f, true, false,
};
constexpr Theme kClearLight = {  // clear + widget style white
    Rgba(0, 0, 0, 0), Rgba(0, 0, 0, 0), Rgba(0, 0, 0, 0),
    Rgba(252, 252, 254, 0.9f), Rgba(255, 255, 255, 0.97f), Rgba(0, 0, 0, 0.06f),
    Rgba(255, 255, 255, 1.0f), Rgba(10, 12, 30), 0.45f, true, false,
};

constexpr Palette kDarkInk = {
    Rgba(0xf5, 0xf5, 0xf7), Rgba(0xf5, 0xf5, 0xf7, 0.62f), Rgba(0xf5, 0xf5, 0xf7, 0.38f),
    Rgba(255, 255, 255, 0.11f), Rgba(255, 255, 255, 0.06f), Rgba(255, 255, 255, 0.07f),
    Rgba(0x12, 0x12, 0x14), Rgba(255, 255, 255, 0.09f), Rgba(255, 255, 255),
};
constexpr Palette kLightInk = {
    Rgba(0x15, 0x15, 0x1a), Rgba(21, 21, 26, 0.62f), Rgba(21, 21, 26, 0.4f),
    Rgba(0, 0, 0, 0.085f), Rgba(0, 0, 0, 0.045f), Rgba(0, 0, 0, 0.05f),
    Rgba(255, 255, 255), Rgba(0, 0, 0, 0.09f), Rgba(255, 255, 255),
};
// Glass panels are blurred too, so their card is only a tint.
constexpr Palette kGlassDarkInk = {
    Rgba(255, 255, 255), Rgba(255, 255, 255, 0.72f), Rgba(255, 255, 255, 0.48f),
    Rgba(255, 255, 255, 0.16f), Rgba(255, 255, 255, 0.08f), Rgba(255, 255, 255, 0.10f),
    Rgba(16, 18, 24, 0.48f), Rgba(255, 255, 255, 0.14f), Rgba(255, 255, 255),
};
constexpr Palette kGlassClearInk = {
    Rgba(255, 255, 255), Rgba(255, 255, 255, 0.8f), Rgba(255, 255, 255, 0.56f),
    Rgba(255, 255, 255, 0.22f), Rgba(255, 255, 255, 0.12f), Rgba(255, 255, 255, 0.14f),
    Rgba(40, 44, 52, 0.26f), Rgba(255, 255, 255, 0.26f), Rgba(255, 255, 255),
};

enum ThemeId { ThemeDark, ThemeLight, ThemeGlassDark, ThemeGlassClear, ThemeClearLight,
               ThemeClearDark };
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
    POINT shown{};               // window top-left when fully shown
    D2D1_RECT_F bar{};           // in window coordinates
    float barRadius = 0;
    float tileRadius = 0;
    std::vector<D2D1_RECT_F> tiles;  // the widget tiles, in window coordinates
    std::vector<D2D1_RECT_F> apps;   // Start and the app slots, in window coordinates
    float dividerX = -1;             // the line between pinned and other open apps (-1 = none)
    RECT edge{};                 // the reveal strip, screen coordinates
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
ULONGLONG g_heldUntil = 0;   // GetTickCount64() until which the shortcut keeps the dock up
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
// The original window still owns timers, subscriptions and the Explorer connection.
// Each output has its own layout, backing bitmap and shell work-area registration.
// ---- Glass (Glass themes) ----
// The blur lives in its own small window, exactly the size of the glass shape (the bar or a
// popup's card), cut to its rounded corners and kept just under its owner. Windows' blur
// fills a whole window and ignores any shape inside it; the owner's window is bigger than the
// glass (room for the shadow), so blurring the owner itself showed a second, square pane.
// Moved only when its owner moves; nothing runs while nothing changes.
constexpr wchar_t kGlassClass[] = L"Lumen.Glass";
struct GlassShape {
    HWND back = nullptr;
    SIZE size{};    // the full shape (the window may be cropped while the dock slides)
    int radius = 0;
    BYTE alpha = 255;
};
bool SetAccentBlur(HWND wnd, bool on) {
    struct AccentPolicy { DWORD state, flags, gradient, animation; };
    struct CompositionData { DWORD attribute; void* data; SIZE_T size; };
    using SetAttribute = BOOL(WINAPI*)(HWND, CompositionData*);
    static auto set = reinterpret_cast<SetAttribute>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetWindowCompositionAttribute"));
    if (!set) return false;
    AccentPolicy accent{on ? 3u : 0u, 0, 0, 0};       // 3 = ACCENT_ENABLE_BLURBEHIND
    CompositionData data{19, &accent, sizeof(accent)};  // 19 = WCA_ACCENT_POLICY
    return set(wnd, &data) != FALSE;
}
void HideGlass(GlassShape& glass) {
    if (glass.back && IsWindowVisible(glass.back)) ShowWindow(glass.back, SW_HIDE);
}
void DropGlass(GlassShape& glass) {
    if (glass.back) DestroyWindow(glass.back);
    glass = {};
}
// Puts the glass under `owner`: `rect` is in the owner's window pixels, the owner's top-left is
// at `origin` on screen (its window position if left out), and `visibleH` crops the glass to
// the owner's visible height (the dock while it slides). Hides it when `on` is false.
void SetGlass(HWND owner, GlassShape& glass, bool on, RECT rect = {}, int radius = 0,
              const POINT* origin = nullptr, float opacity = 1, int visibleH = INT_MAX) {
    if (!owner || !on || IsRectEmpty(&rect) || opacity <= 0) {
        HideGlass(glass);
        return;
    }
    POINT at{};
    if (origin) at = *origin;
    else {
        RECT wr{};
        if (!GetWindowRect(owner, &wr)) return;
        at = {wr.left, wr.top};
    }
    if (!glass.back) {
        glass.back = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST |
                                         WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
                                     kGlassClass, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr,
                                     ThisModule(), nullptr);
        if (!glass.back) {
            Wh_Log(L"Glass: CreateWindowEx failed (%lu); no glass", GetLastError());
            return;
        }
        SetLayeredWindowAttributes(glass.back, 0, 255, LWA_ALPHA);
        if (!SetAccentBlur(glass.back, true)) {
            Wh_Log(L"Glass: Windows refused the blur; the glass stays clear");
        }
    }
    const int w = rect.right - rect.left, h = rect.bottom - rect.top;
    if (w != glass.size.cx || h != glass.size.cy || radius != glass.radius) {
        // One pixel inside the shape: the owner's anti-aliased edge covers the region's steps.
        const int r = std::max(0, radius - 1);
        HRGN region = CreateRoundRectRgn(1, 1, w, h, 2 * r, 2 * r);
        if (!region || !SetWindowRgn(glass.back, region, FALSE)) {
            if (region) DeleteObject(region);
            Wh_Log(L"Glass: SetWindowRgn failed (%lu)", GetLastError());
            HideGlass(glass);
            return;
        }
        glass.size = {w, h};
        glass.radius = radius;
    }
    const BYTE alpha = BYTE(std::lround(255 * std::clamp(opacity, 0.f, 1.f)));
    if (alpha != glass.alpha) {
        SetLayeredWindowAttributes(glass.back, 0, alpha, LWA_ALPHA);
        glass.alpha = alpha;
    }
    const int shownH = std::min(h, visibleH - int(rect.top));
    if (shownH <= 0) {
        HideGlass(glass);
        return;
    }
    SetWindowPos(glass.back, owner, at.x + rect.left, at.y + rect.top, w, shownH,
                 SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW);
}
LRESULT CALLBACK GlassWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_NCHITTEST) return HTTRANSPARENT;
    return DefWindowProcW(hwnd, msg, wp, lp);
}
RECT GlassRect(const D2D1_RECT_F& r) {
    return {LONG(std::floor(r.left)), LONG(std::floor(r.top)), LONG(std::ceil(r.right)),
            LONG(std::ceil(r.bottom))};
}

struct DockScreen {
    HWND wnd=nullptr,edge=nullptr;
    Geometry geo;
    Surface image;
    RECT reserved{};
    bool registered=false,reserving=false,dirty=true,fullscreen=false;
    bool visible=false;
    GlassShape glass;        // DWM blur behind the bar (Glass themes)
};
DockScreen g_primary;
std::vector<std::unique_ptr<DockScreen>> g_more;
DockScreen* g_view=&g_primary;
Geometry& Geo() { return g_view->geo; }
template<class F> void ForScreens(F fn) {
    fn(g_primary);
    for (auto& screen:g_more) fn(*screen);
}
DockScreen* FindScreen(HWND wnd) {
    if (!wnd) return nullptr;
    if (wnd==g_primary.wnd || wnd==g_primary.edge) return &g_primary;
    for (auto& s:g_more) if (wnd==s->wnd || wnd==s->edge) return s.get();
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

// Widths of the three tiles in DIPs for a tile height h (docs/widgets.md).
std::vector<float> TileWidthsDip(float h) {
    float clock = std::round(1.5f * h);  // 75 px at h = 50
    float inset = std::round(0.12f * h);
    float button = h - 2 * inset;
    float gap = std::round(0.08f * h);
    float controls = h + (g_settings.controls.size() - 1) * (button + gap);
    float music = (g_settings.format == Settings::Mini ? 1 :
                   g_settings.format == Settings::Compact ? 3 : 4) * h;
    return {clock, controls, music};
}

// ---- Apps (part of the bar itself: Start, pinned apps, open apps) ----

constexpr UINT_PTR kTimerApps = 5;
constexpr UINT kAppsSettleMs = 60;  // window events come in bursts: look once they settle
constexpr DWORD kDwmCloaked = 14;   // DWMWA_CLOAKED
constexpr DWORD kEventCloaked = 0x8017;    // EVENT_OBJECT_CLOAKED
constexpr DWORD kEventUncloaked = 0x8018;  // EVENT_OBJECT_UNCLOAKED

// Spelled out here so no extra import library is needed.
const PROPERTYKEY kKeyAppId = {
    {0x9F4C2855, 0x9F79, 0x4B39, {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}}, 5};
const PROPERTYKEY kKeyLinkTarget = {
    {0xB9B4B3FC, 0x2B51, 0x4A42, {0xB5, 0xD8, 0x32, 0x41, 0x46, 0xAF, 0xCF, 0x25}}, 2};
const GUID kAppsFolder = {0x1e87508d, 0x89c2, 0x42f0, {0x8a, 0x7e, 0x64, 0x5a, 0x0f, 0x50, 0xca, 0x58}};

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
    int pin = -1;             // index in g_pins, or -1 for an open app that is not pinned
    std::wstring key;         // groups the windows of an app that is not pinned
    std::wstring appId;
    std::wstring exe;
    std::wstring name;
    std::wstring icon;        // first choice for the icon
    std::wstring iconAlt;     // second choice
    std::wstring launch;
    std::vector<HWND> windows;  // front-most first
    std::vector<HWND> display; // stable preview order, independent of click cycling
    HWND active = nullptr;
    UINT order = 0;             // when it was first seen (open apps that are not pinned)
};

std::vector<Pin> g_pins;
std::vector<DockApp> g_apps;
std::unordered_map<HWND, WindowIdent> g_idents;
std::unordered_map<std::wstring, UINT> g_seen;
UINT g_seenCounter = 0;
bool g_appsDirty = true;    // something changed while the dock was hidden
HWINEVENTHOOK g_windowHooks[3] = {};

std::wstring Lower(std::wstring s) {
    if (!s.empty()) {
        CharLowerBuffW(s.data(), static_cast<DWORD>(s.size()));
    }
    return s;
}

bool SameText(const std::wstring& a, const std::wstring& b) {
    return !a.empty() && a.size() == b.size() &&
           CompareStringOrdinal(a.c_str(), static_cast<int>(a.size()), b.c_str(),
                                static_cast<int>(b.size()), TRUE) == CSTR_EQUAL;
}

bool EndsWithText(const std::wstring& s, PCWSTR end) {
    size_t n = wcslen(end);
    return s.size() >= n && _wcsicmp(s.c_str() + s.size() - n, end) == 0;
}

// In a 32-bit process (Windhawk 1.7.3) Windows turns "C:\Program Files" into "C:\Program Files
// (x86)", in %ProgramFiles% and in shortcut targets. Undone when only the real one exists.
std::wstring RealProgramPath(const std::wstring& path) {
    WCHAR x86[MAX_PATH], real[MAX_PATH];
    const DWORD n = GetEnvironmentVariableW(L"ProgramFiles(x86)", x86, ARRAYSIZE(x86));
    const DWORD m = GetEnvironmentVariableW(L"ProgramW6432", real, ARRAYSIZE(real));
    if (!n || n >= ARRAYSIZE(x86) || !m || m >= ARRAYSIZE(real) || path.size() <= n ||
        path[n] != L'\\' || _wcsnicmp(path.c_str(), x86, n) != 0 ||
        GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES) {
        return path;
    }
    std::wstring other = real + path.substr(n);
    return GetFileAttributesW(other.c_str()) != INVALID_FILE_ATTRIBUTES ? other : path;
}

std::wstring Expand(const std::wstring& s) {
    WCHAR buffer[MAX_PATH * 2];
    DWORD n = ExpandEnvironmentStringsW(s.c_str(), buffer, ARRAYSIZE(buffer));
    return RealProgramPath(n > 0 && n <= ARRAYSIZE(buffer) ? std::wstring(buffer) : s);
}

// "C:\...\Spotify.exe" -> "Spotify"
std::wstring FileStem(const std::wstring& path) {
    size_t slash = path.find_last_of(L"\\/");
    std::wstring name = slash == std::wstring::npos ? path : path.substr(slash + 1);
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
    if (SUCCEEDED(store->GetValue(key, &value)) && value.vt == VT_LPWSTR && value.pwszVal) {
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
            if (link->GetPath(target, ARRAYSIZE(target), nullptr, 0) == S_OK && *target) {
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

// A pin is an app ID from the Start menu ("Chrome", "MSTeams_8wekyb3d8bbwe!MSTeams") or the path
// of a program or shortcut (environment variables allowed).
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
                Wh_Log(L"Apps: pinned shortcut not readable: %s", value.c_str());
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
    if (SUCCEEDED(SHCreateItemInKnownFolder(kAppsFolder, 0, value.c_str(), IID_PPV_ARGS(&item)))) {
        PWSTR text2 = nullptr;
        if (SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &text2))) {
            pin.name = text2;
            CoTaskMemFree(text2);
        }
        // Desktop apps listed by app ID: their program, so their windows find the pin.
        if (SUCCEEDED(item->GetString(kKeyLinkTarget, &text2))) {
            pin.exe = Expand(text2);
            CoTaskMemFree(text2);
        }
        item->Release();
    } else {
        Wh_Log(L"Apps: pinned app \"%s\" is not in the Start menu's app list", value.c_str());
    }
    return pin;
}

// Pins changed from the right-click menu. A mod cannot write its own settings, so the list is
// kept in the mod's storage, with the settings list it started from: once that one is edited
// in Windhawk, the settings win again.
constexpr WCHAR kPinsValue[] = L"Pins";
constexpr WCHAR kPinsSplit = L'\x1e';
constexpr size_t kMaxPins = 64;

std::wstring JoinLines(const std::vector<std::wstring>& list) {
    std::wstring out;
    for (const std::wstring& text : list) {
        out += text + L'\n';
    }
    return out;
}

std::vector<std::wstring> EffectivePins() {
    std::vector<WCHAR> buffer(32768);
    const size_t n = Wh_GetStringValue(kPinsValue, buffer.data(), buffer.size());
    const std::wstring saved(buffer.data(), std::min(n, buffer.size()));
    const size_t split = saved.find(kPinsSplit);
    if (split == std::wstring::npos || saved.substr(0, split) != JoinLines(g_settings.pinnedApps)) {
        return g_settings.pinnedApps;
    }
    std::vector<std::wstring> list;
    for (size_t at = split + 1; at < saved.size() && list.size() < kMaxPins;) {
        const size_t end = saved.find(L'\n', at);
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
    const std::wstring value = JoinLines(g_settings.pinnedApps) + kPinsSplit + JoinLines(list);
    if (value.size() >= 32768 || !Wh_SetStringValue(kPinsValue, value.c_str())) {
        Wh_Log(L"Apps: could not save the pinned apps");
        return false;
    }
    return true;
}

// How to write an open app as a pin: its app ID when the Start menu knows it, else its program.
// (An ID with a backslash would read as a path.) Empty = it cannot be pinned.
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
    static auto fn = reinterpret_cast<GetAppIdFn>(
        GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "GetApplicationUserModelId"));
    WCHAR id[256];
    UINT32 len = ARRAYSIZE(id);
    return fn && fn(process, &len, id) == ERROR_SUCCESS ? std::wstring(id) : std::wstring();
}

std::wstring WindowAppId(HWND hwnd) {
    std::wstring id;
    IPropertyStore* store = nullptr;
    if (SUCCEEDED(SHGetPropertyStoreForWindow(hwnd, IID_PPV_ARGS(&store)))) {
        id = PropString(store, kKeyAppId);
        store->Release();
    }
    return id;
}

// Store apps live in an ApplicationFrameHost window; the app's own process owns a child of it.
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
    id.appId = WindowAppId(hwnd);
    DWORD realPid = pid;
    if (frame) {
        DWORD pids[2] = {0, pid};
        EnumChildWindows(hwnd, FindHostedChild, reinterpret_cast<LPARAM>(pids));
        if (pids[0]) {
            realPid = pids[0];
        }
    }
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, realPid);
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
    return id;
}

bool IsCloaked(HWND hwnd) {
    DWORD cloaked = 0;
    return SUCCEEDED(DwmGetWindowAttribute(hwnd, kDwmCloaked, &cloaked, sizeof(cloaked))) &&
           cloaked != 0;
}

// True when the window would get a button on the Windows taskbar.
bool ShowsOnTaskbar(HWND hwnd, DWORD* pidOut) {
    if (!IsWindowVisible(hwnd) || GetWindowTextLengthW(hwnd) == 0) {
        return false;
    }
    const LONG ex = GetWindowLongW(hwnd, GWL_EXSTYLE);
    const bool appWindow = (ex & WS_EX_APPWINDOW) != 0;
    if (!appWindow && ((ex & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) || GetWindow(hwnd, GW_OWNER))) {
        return false;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!pid || pid == GetCurrentProcessId() || IsCloaked(hwnd)) {
        return false;
    }
    // Windows that cannot be seen: no size at all, or fully transparent (some apps keep one
    // like that for themselves). Clicking them would bring nothing to the front.
    RECT rect{};
    if (!GetWindowRect(hwnd, &rect) || rect.right <= rect.left || rect.bottom <= rect.top) {
        return false;
    }
    if (ex & WS_EX_LAYERED) {
        BYTE alpha = 255;
        DWORD flags = 0;
        if (GetLayeredWindowAttributes(hwnd, nullptr, &alpha, &flags) && (flags & LWA_ALPHA) &&
            alpha == 0) {
            return false;
        }
    }
    WCHAR cls[64];
    if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) > 0) {
        for (PCWSTR skip : {L"Progman", L"WorkerW", L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd",
                            L"Windows.UI.Core.CoreWindow"}) {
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
        reinterpret_cast<std::vector<std::pair<HWND, DWORD>>*>(param)->push_back({hwnd, pid});
    }
    return TRUE;
}

// A window belongs to a pin with the same app ID, or (when one of them has no app ID) with the
// same program. Different app IDs on the same program stay apart (a browser's web apps).
bool PinMatches(const Pin& pin, const WindowIdent& id) {
    if (!pin.appId.empty() && !id.appId.empty()) {
        return SameText(pin.appId, id.appId);
    }
    return SameText(pin.exe, id.exe);
}

// The name the Start menu gives the app, else the program's; looked up once per app.
std::wstring AppName(const WindowIdent& id) {
    static std::unordered_map<std::wstring, std::wstring> s_names;
    const std::wstring key = Lower(!id.appId.empty() ? id.appId : id.exe);
    auto known = s_names.find(key);
    if (known != s_names.end()) {
        return known->second;
    }
    std::wstring name;
    IShellItem* item = nullptr;
    if (!id.appId.empty() && SUCCEEDED(SHCreateItemInKnownFolder(kAppsFolder, 0, id.appId.c_str(),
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

// Rebuilds g_apps from the pins and the open windows. Cheap (one EnumWindows; each window is
// identified once). Says what the dock has to do about it.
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
        static uint64_t nextPosition=0;
        if (!id.position) id.position=++nextPosition;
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
                // Store apps only start through their app ID; programs through their file.
                app.launch = id.appId.find(L'!') != std::wstring::npos || id.exe.empty()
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
    for (auto& app:apps) {
        app.display=app.windows;
        std::sort(app.display.begin(),app.display.end(),[&](HWND a,HWND b){
            return idents.at(a).position<idents.at(b).position;
        });
    }
    g_idents.swap(idents);
    g_seen.swap(seen);  // an app that closes goes to the end when it opens again
    std::stable_sort(apps.begin() + g_pins.size(), apps.end(),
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
    EnumDisplayMonitors(nullptr, nullptr, CollectMonitor, reinterpret_cast<LPARAM>(&list));
    return list;
}

// "\\.\DISPLAY2" -> 2; anything else -> 0.
int DisplayNumber(PCWSTR device) {
    PCWSTR digits = device + wcslen(device);
    while (digits > device && digits[-1] >= L'0' && digits[-1] <= L'9') {
        --digits;
    }
    if (*digits == 0 || digits - device < 7 || _wcsnicmp(digits - 7, L"DISPLAY", 7) != 0) {
        return 0;
    }
    return _wtoi(digits);
}

// The screens as last logged: "\\.\DISPLAY1*,\\.\DISPLAY2" (* = primary). Logged on change only.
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

// The screen from the "Screen" setting, by device name (handles change when screens come and
// go; names do not). Falls back to the primary screen, which also follows a new primary.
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
            Wh_Log(L"Dock: DISPLAY%d is not connected; using the main screen until it is",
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

bool ReadMonitor(Geometry& g,HMONITOR monitor) {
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

    // The apps come first: Start, the pins, a thin line, then open apps that are not pinned.
    const int slots = (g_settings.showStart ? 1 : 0) + static_cast<int>(g_apps.size());
    const int firstOpen = (g_settings.showStart ? 1 : 0) + static_cast<int>(g_pins.size());
    const bool divider = !g_pins.empty() && g_apps.size() > g_pins.size();
    float appsWDip = 0;
    const int visible = std::count(std::begin(g_settings.hidden), std::end(g_settings.hidden), false);
    if (slots > 0) {
        appsWDip = slots * h + slots * gap + (divider ? 1 + gap : 0);  // gap before the widgets
    }

    if (!visible && slots) appsWDip -= gap;
    float barWDip = 2 * pad + appsWDip + gap * std::max(0, visible - 1);
    for (int id : g_settings.widgets) {
        if (!g_settings.hidden[id]) barWDip += widths[id];
    }
    barWDip = std::max(barWDip, h);
    // Fit narrow displays without clipping the outermost app or widget.
    LONG available=g.monitor.right-g.monitor.left;
    if (available>0) g.scale=std::min(g.scale,float(available)/(barWDip+36.f));
    const float s=g.scale;
    const float barHDip = h + 2 * pad;
    const int barW = static_cast<int>(std::lround(barWDip * s));
    const int barH = static_cast<int>(std::lround(barHDip * s));
    const int side = static_cast<int>(std::lround(18 * s));    // room for the soft shadow
    const int top = static_cast<int>(std::lround(2 * s));
    const int bottom = static_cast<int>(std::lround(g_settings.distance * s));

    g.winW = barW + 2 * side;
    g.winH = top + barH + bottom;
    g.bar = D2D1::RectF(static_cast<float>(side), static_cast<float>(top),
                        static_cast<float>(side + barW), static_cast<float>(top + barH));
    g.barRadius = std::fmin(g_settings.radius * s, barH / 2.0f);
    // Tile 12 / bar 18: the tile radius follows the bar's.
    g.tileRadius = std::fmin(12.0f * (g_settings.radius / 18.0f) * s, h * s / 2.0f);

    g.tiles.clear();
    g.apps.clear();
    g.dividerX = -1;
    float x = g.bar.left + pad * s;
    const float y = g.bar.top + pad * s;
    for (int i = 0; i < slots; ++i) {
        if (divider && i == firstOpen) {
            g.dividerX = std::round(x) + 0.5f * s;
            x += (1 + gap) * s;
        }
        g.apps.push_back(D2D1::RectF(std::round(x), std::round(y), std::round(x + h * s),
                                     std::round(y + h * s)));
        x += (h + gap) * s;
    }
    // Keep stable IDs for hit testing, panel placement and partial repaints.
    g.tiles.resize(widths.size());
    for (int id : g_settings.widgets) {
        if (g_settings.hidden[id]) continue;
        const float w = widths[id];
        g.tiles[id] = D2D1::RectF(std::round(x), std::round(y), std::round(x + w * s),
                                  std::round(y + h * s));
        x += (w + gap) * s;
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
        Wh_Log(L"Dock: the shell refused the AppBar; maximised windows may cover the dock");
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

// ABM_QUERYPOS + ABM_SETPOS for a strip `thickness` px tall at the bottom of `monitor`.
// Skips ABM_SETPOS when nothing changed (our own SETPOS causes WM_SETTINGCHANGE -> relayout).
RECT Reserve(DockScreen& screen,const RECT& monitor, int thickness) {
    APPBARDATA abd{};
    abd.cbSize = sizeof(abd);
    abd.hWnd = screen.wnd;
    abd.uEdge = ABE_BOTTOM;
    abd.rc = monitor;
    if (!SHAppBarMessage(ABM_QUERYPOS,&abd) || abd.rc.bottom<=monitor.top || abd.rc.bottom>monitor.bottom) {
        Wh_Log(L"Dock: cannot query the monitor work area");
        return monitor;
    }
    abd.rc.top = abd.rc.bottom - thickness;
    if (screen.reserving && EqualRect(&abd.rc, &screen.reserved)) {
        return screen.reserved;
    }
    if (!SHAppBarMessage(ABM_SETPOS,&abd)) {
        Wh_Log(L"Dock: could not reserve space on this monitor");
        return monitor;
    }
    abd.rc.top = abd.rc.bottom - thickness;
    bool first = !screen.reserving;
    screen.reserving = true;
    screen.reserved = abd.rc;
    Wh_Log(L"Dock: space reserved, %d px at the bottom (y %ld..%ld)", thickness, abd.rc.top,
           abd.rc.bottom);
    if (first) {
        SetTimer(g_wnd.load(), kTimerRefit, kRefitMs, nullptr);
    }
    return abd.rc;
}

// Gives the strip back; stays registered for the shell's notifications (full screen, etc.).
void Unreserve(DockScreen& screen) {
    if (!screen.reserving) {
        return;
    }
    RemoveAppBar(screen);
    EnsureAppBar(screen);
    Wh_Log(L"Dock: reserved space given back");
    SetTimer(g_wnd.load(), kTimerRefit, kRefitMs, nullptr);
}

// Windows leaves already-maximised windows at their old size when the work area changes:
// stretch the ones on the dock's monitor to the new work area (same frame overhang).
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
        if (pid == me || MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST) != screen.geo.monitorHandle) {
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
        RECT target{work.left - overhang, r.top, work.right + overhang, work.bottom + overhang};
        if (EqualRect(&target, &r)) {
            continue;
        }
        if (SetWindowPos(h, nullptr, target.left, target.top, target.right - target.left,
                         target.bottom - target.top,
                         SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS)) {
            ++moved;
        }
    }
    if (moved > 0) {
        Wh_Log(L"Dock: %d maximised window(s) fitted to the new work area", moved);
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
    surface.dib = CreateDIBSection(surface.dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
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
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96.0f,
        96.0f);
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

void FillRounded(const D2D1_RECT_F& r, float radius, const D2D1_COLOR_F& color) {
    g_brush->SetColor(color);
    g_rt->FillRoundedRectangle(D2D1::RoundedRect(r, radius, radius), g_brush);
}

// A 1 px line just inside the shape's edge.
void StrokeRounded(const D2D1_RECT_F& r, float radius, const D2D1_COLOR_F& color) {
    g_brush->SetColor(color);
    D2D1_RECT_F inner = D2D1::RectF(r.left + 0.5f, r.top + 0.5f, r.right - 0.5f, r.bottom - 0.5f);
    float rr = std::fmax(0.0f, radius - 0.5f);
    g_rt->DrawRoundedRectangle(D2D1::RoundedRect(inner, rr, rr), g_brush, 1.0f);
}

// While alive, drawing lands only outside a rounded shape: a shadow round a glass card must
// not darken the glass itself. Does nothing when `active` is false (or if the mask fails).
struct OutsideOnly {
    ID2D1PathGeometry* mask = nullptr;
    bool pushed = false;
    OutsideOnly(const D2D1_RECT_F& r, float radius, bool active) {
        if (!active || !g_d2d) return;
        ID2D1RectangleGeometry* all = nullptr;
        ID2D1RoundedRectangleGeometry* shape = nullptr;
        ID2D1GeometrySink* sink = nullptr;
        const D2D1_RECT_F big{r.left - 2000, r.top - 2000, r.right + 2000, r.bottom + 2000};
        if (SUCCEEDED(g_d2d->CreateRectangleGeometry(big, &all)) &&
            SUCCEEDED(g_d2d->CreateRoundedRectangleGeometry(D2D1::RoundedRect(r, radius, radius),
                                                            &shape)) &&
            SUCCEEDED(g_d2d->CreatePathGeometry(&mask)) && SUCCEEDED(mask->Open(&sink)) &&
            SUCCEEDED(all->CombineWithGeometry(shape, D2D1_COMBINE_MODE_EXCLUDE, nullptr, sink)) &&
            SUCCEEDED(sink->Close())) {
            g_rt->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), mask), nullptr);
            pushed = true;
        }
        if (sink) sink->Release();
        if (shape) shape->Release();
        if (all) all->Release();
    }
    ~OutsideOnly() {
        if (pushed) g_rt->PopLayer();
        if (mask) mask->Release();
    }
    OutsideOnly(const OutsideOnly&) = delete;
    OutsideOnly& operator=(const OutsideOnly&) = delete;
};

// ---- App icons (from the shell, kept per source and size) ----

struct AppIconCache {
    std::wstring source;
    int px = 0;
    ID2D1Bitmap* bitmap = nullptr;  // belongs to g_rt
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
    // Shell images carry premultiplied alpha; a few old icons have none at all (all zero).
    WICBitmapAlphaChannelOption alpha = WICBitmapUsePremultipliedAlpha;
    DIBSECTION ds{};
    if (GetObjectW(hbm, sizeof(ds), &ds) == sizeof(ds) && ds.dsBm.bmBitsPixel == 32 &&
        ds.dsBm.bmBits) {
        const BYTE* bits = static_cast<const BYTE*>(ds.dsBm.bmBits);
        const size_t count = static_cast<size_t>(ds.dsBm.bmWidth) * std::abs(ds.dsBm.bmHeight);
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
    // Premultiplied first, then scaled: the filter then mixes colours without dark fringes.
    if (SUCCEEDED(g_wic->CreateBitmapFromHBITMAP(hbm, nullptr, alpha, &wic)) &&
        SUCCEEDED(g_wic->CreateFormatConverter(&converter)) &&
        SUCCEEDED(converter->Initialize(wic, GUID_WICPixelFormat32bppPBGRA,
                                        WICBitmapDitherTypeNone, nullptr, 0,
                                        WICBitmapPaletteTypeCustom)) &&
        SUCCEEDED(g_wic->CreateBitmapScaler(&scaler)) &&
        SUCCEEDED(scaler->Initialize(converter, px, px, WICBitmapInterpolationModeFant))) {
        g_rt->CreateBitmapFromWicBitmap(scaler, nullptr, &bitmap);
    }
    SafeRelease(scaler);
    SafeRelease(converter);
    SafeRelease(wic);
    return bitmap;
}

// A Store app's logo straight from its package ("aumid:Family_publisher!App"). The shell draws
// these icons with a 64-bit-only handler, so in the 32-bit dock process (Windhawk 1.7) it
// returns the generic file icon instead. The package's logo is read on a short-lived MTA thread
// (the WinRT calls wait, and this thread is the UI's STA). Empty if anything fails.
std::vector<BYTE> PackageLogoBytes(const std::wstring& aumid) {
    std::vector<BYTE> bytes;
    const size_t bang = aumid.find(L'!');
    if (bang == std::wstring::npos || bang == 0) {
        return bytes;
    }
    std::thread([&] {
        struct Apartment {
            bool on = SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED));
            ~Apartment() { if (on) CoUninitialize(); }
        } apartment;
        try {
            namespace ws = winrt::Windows::Storage::Streams;
            winrt::Windows::Management::Deployment::PackageManager manager;
            for (auto package : manager.FindPackagesForUser(L"", aumid.substr(0, bang))) {
                for (auto entry : package.GetAppListEntries()) {
                    if (_wcsicmp(entry.AppUserModelId().c_str(), aumid.c_str()) != 0) {
                        continue;
                    }
                    auto stream = entry.DisplayInfo()
                                      .GetLogo(winrt::Windows::Foundation::Size{256, 256})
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
        SUCCEEDED(stream->InitializeFromMemory(bytes.data(), static_cast<DWORD>(bytes.size()))) &&
        SUCCEEDED(g_wic->CreateDecoderFromStream(stream, nullptr, WICDecodeMetadataCacheOnDemand,
                                                 &decoder)) &&
        SUCCEEDED(decoder->GetFrame(0, &frame)) && SUCCEEDED(frame->GetSize(&w, &h)) && w > 0 &&
        h > 0 && SUCCEEDED(g_wic->CreateFormatConverter(&converter)) &&
        SUCCEEDED(converter->Initialize(frame, GUID_WICPixelFormat32bppPBGRA,
                                        WICBitmapDitherTypeNone, nullptr, 0,
                                        WICBitmapPaletteTypeCustom))) {
        // Store logos sit in a lot of empty margin (sized for tiles): keep only what is drawn,
        // so they fill the slot like the other apps' icons.
        std::vector<BYTE> pixels(static_cast<size_t>(w) * h * 4);
        WICRect crop{0, 0, INT(w), INT(h)};
        if (SUCCEEDED(converter->CopyPixels(nullptr, w * 4, static_cast<UINT>(pixels.size()),
                                            pixels.data()))) {
            int left = INT(w), top = INT(h), right = -1, bottom = -1;
            for (UINT y = 0; y < h; ++y) {
                const BYTE* row = &pixels[static_cast<size_t>(y) * w * 4];
                for (UINT x = 0; x < w; ++x) {
                    if (row[x * 4 + 3] > 24) {  // ignore faint glow and anti-aliasing dust
                        left = std::min(left, INT(x));
                        right = std::max(right, INT(x));
                        top = std::min(top, INT(y));
                        bottom = std::max(bottom, INT(y));
                    }
                }
            }
            if (right >= left && bottom >= top) {
                // Square around the drawn part, so the logo keeps its proportions, with the small
                // margin desktop icons have inside their own image (about 6% each side).
                const int side = int(std::lround(std::max(right - left + 1, bottom - top + 1) * 1.12));
                const int cx = (left + right + 1) / 2, cy = (top + bottom + 1) / 2;
                crop.X = std::clamp(cx - side / 2, 0, std::max(0, INT(w) - side));
                crop.Y = std::clamp(cy - side / 2, 0, std::max(0, INT(h) - side));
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
        const UINT tw = std::max<UINT>(1, static_cast<UINT>(std::lround(cw * k)));
        const UINT th = std::max<UINT>(1, static_cast<UINT>(std::lround(ch * k)));
        if (SUCCEEDED(g_wic->CreateBitmapScaler(&scaler)) &&
            SUCCEEDED(scaler->Initialize(source, tw, th, WICBitmapInterpolationModeFant))) {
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

// "aumid:<id>" -> the Start menu's app; anything else -> a file.
ID2D1Bitmap* LoadShellIcon(const std::wstring& source, int px) {
    if (source.empty()) {
        return nullptr;
    }
    if (source.rfind(L"aumid:", 0) == 0) {
        auto logo = PackageLogoBytes(source.substr(6));  // Store apps (see PackageLogoBytes)
        if (ID2D1Bitmap* bitmap = BitmapFromBytes(logo, px)) {
            return bitmap;
        }
    }
    IShellItem* item = nullptr;
    HRESULT hr = source.rfind(L"aumid:", 0) == 0
                     ? SHCreateItemInKnownFolder(kAppsFolder, 0, source.c_str() + 6,
                                                 IID_PPV_ARGS(&item))
                     : SHCreateItemFromParsingName(source.c_str(), nullptr, IID_PPV_ARGS(&item));
    if (FAILED(hr)) {
        return nullptr;
    }
    ID2D1Bitmap* bitmap = nullptr;
    IShellItemImageFactory* factory = nullptr;
    if (SUCCEEDED(item->QueryInterface(IID_PPV_ARGS(&factory)))) {
        HBITMAP hbm = nullptr;
        // Asked at its largest size: the shell's own scaling to small sizes is blurry, so the
        // icon is brought down to the slot here instead.
        if (SUCCEEDED(factory->GetImage(SIZE{kIconSourcePx, kIconSourcePx}, SIIGBF_ICONONLY,
                                        &hbm)) &&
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
    for (const AppIconCache& icon : g_icons) {
        if (icon.px == px && icon.source == app.icon) {
            return icon.bitmap;  // null = this app has no icon we can read
        }
    }
    if (g_icons.size() > 160) {
        DropIcons();  // DPI changes and many apps over a long day: start the cache again
    }
    AppIconCache icon;
    icon.source = app.icon;
    icon.px = px;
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

// The palette of the current theme (ApplyTheme). Kept under the old constant names.
D2D1_COLOR_F kFg = kDarkInk.fg, kDim = kDarkInk.dim, kFaint = kDarkInk.faint;
D2D1_COLOR_F kTrack = kDarkInk.track, kInput = kDarkInk.input, kHoverFill = kDarkInk.hover;
D2D1_COLOR_F kCard = kDarkInk.card, kCardLine = kDarkInk.cardLine, kOnAccent = kDarkInk.onAccent;

void ApplyTheme() {
    static const Theme* themes[] = {&kBlack, &kWhite, &kGlassDark, &kGlassClear, &kClearLight, &kClearDark};
    static const Palette* inks[] = {&kDarkInk, &kLightInk, &kGlassDarkInk, &kGlassClearInk, &kLightInk, &kDarkInk};
    int id = std::clamp(g_settings.theme, 0, int(ARRAYSIZE(themes)) - 1);
    g_theme = *themes[id];
    const Palette& p = *inks[id];
    kFg = p.fg; kDim = p.dim; kFaint = p.faint;
    kTrack = p.track; kInput = p.input; kHoverFill = p.hover;
    kCard = p.card; kCardLine = p.cardLine; kOnAccent = p.onAccent;
}

int StartSlots() {
    return g_settings.showStart ? 1 : 0;
}

// The Start button's mark: four rounded squares in the accent colour, fading to the corner.
void DrawStartMark(D2D1_POINT_2F c, float size) {
    const float gap = size * 0.08f;
    const float t = (size - gap) / 2;
    const float left = std::round(c.x - size / 2);
    const float top = std::round(c.y - size / 2);
    const float fade[2][2] = {{1.0f, 0.81f}, {0.81f, 0.62f}};
    D2D1_COLOR_F accent = AccentColour();
    for (int row = 0; row < 2; ++row) {
        for (int col = 0; col < 2; ++col) {
            D2D1_COLOR_F colour = accent;
            colour.a = fade[row][col];
            float x = left + col * (t + gap);
            float y = top + row * (t + gap);
            FillRounded(D2D1::RectF(x, y, x + t, y + t), t * 0.28f, colour);
        }
    }
}

// An app with no readable icon: a soft square with a small window drawn on it.
void DrawIconPlaceholder(const D2D1_RECT_F& r) {
    const float w = r.right - r.left;
    D2D1_COLOR_F soft = kFg;
    soft.a = 0.10f;
    FillRounded(r, w * 0.24f, soft);
    D2D1_RECT_F inner = D2D1::RectF(r.left + w * 0.24f, r.top + w * 0.28f, r.right - w * 0.24f,
                                    r.bottom - w * 0.28f);
    StrokeRounded(inner, w * 0.06f, kDim);
    g_brush->SetColor(kDim);
    g_rt->DrawLine(D2D1::Point2F(inner.left, inner.top + w * 0.12f),
                   D2D1::Point2F(inner.right, inner.top + w * 0.12f), g_brush, 1.0f);
}

struct NoticeId {
    UINT id;
    int64_t created;
    std::wstring key,name;
    bool operator==(const NoticeId&) const = default;
};
std::vector<NoticeId> g_notices;
bool HasBadge(const DockApp& app) {
    for (auto& n:g_notices) {
        if (SameText(n.key,app.appId)) return true;
        if (!app.appId.empty() && !n.key.empty() && app.appId.find(L'!')!=std::wstring::npos &&
            n.key.find(L'!')!=std::wstring::npos) continue;
        if (SameText(n.name,app.name) || (!app.exe.empty() && SameText(n.name,FileStem(app.exe)))) return true;
    }
    return false;
}

// Glass themes: a tile like an app icon on glass - a little lighter at the top, with a fine
// bright rim that fades towards the bottom.
void DrawGlassTile(const D2D1_RECT_F& r, const D2D1_COLOR_F& fill, const D2D1_COLOR_F& line) {
    const float radius = Geo().tileRadius;
    auto withAlpha = [](D2D1_COLOR_F c, float a) { c.a = std::clamp(a, 0.0f, 1.0f); return c; };
    const D2D1_COLOR_F top{fill.r * 0.9f + 0.1f, fill.g * 0.9f + 0.1f, fill.b * 0.9f + 0.1f,
                           std::fmin(1.0f, fill.a + 0.06f)};
    const D2D1_GRADIENT_STOP fillStops[] = {{0.0f, top}, {1.0f, fill}};
    const D2D1_GRADIENT_STOP rimStops[] = {{0.0f, withAlpha(line, line.a * 2.2f)},
                                           {0.55f, line},
                                           {1.0f, withAlpha(line, line.a * 0.45f)}};
    const auto props = D2D1::LinearGradientBrushProperties(D2D1::Point2F(r.left, r.top),
                                                           D2D1::Point2F(r.left, r.bottom));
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
    const D2D1_RECT_F in{r.left + 0.5f, r.top + 0.5f, r.right - 0.5f, r.bottom - 0.5f};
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
void DrawAppSlots(const Theme& t) {
    const float s = Geo().scale;
    for (size_t i = 0; i < Geo().apps.size(); ++i) {
        const D2D1_RECT_F& r = Geo().apps[i];
        const float h = r.bottom - r.top;
        const bool hovered = static_cast<int>(i) == g_hoverApp;
        DrawTileShadow(r, t);
        if (t.glass) {
            DrawGlassTile(r, hovered ? t.tileHover : t.tile, t.tileLine);
        } else {
            FillRounded(r, Geo().tileRadius, hovered ? t.tileHover : t.tile);
            StrokeRounded(r, Geo().tileRadius, t.tileLine);
            g_brush->SetColor(t.tileHighlight);
            g_rt->DrawLine(D2D1::Point2F(r.left + Geo().tileRadius, r.top + 1.5f),
                           D2D1::Point2F(r.right - Geo().tileRadius, r.top + 1.5f), g_brush, 1.0f);
        }

        const D2D1_POINT_2F c = D2D1::Point2F((r.left + r.right) / 2, (r.top + r.bottom) / 2);
        const float icon = std::round((t.glass ? 0.56f : 0.5f) * h);
        const int start = StartSlots();
        if (static_cast<int>(i) < start) {
            DrawStartMark(c, std::round(icon * 0.82f));
            continue;
        }
        const size_t index = i - start;
        if (index >= g_apps.size()) {
            continue;
        }
        const DockApp& app = g_apps[index];
        const bool running = !app.windows.empty();
        const float lift = running ? std::round(h * 0.035f) : 0.0f;
        const float x = std::round(c.x - icon / 2);
        const float y = std::round(c.y - icon / 2 - lift);
        const D2D1_RECT_F iconRect = D2D1::RectF(x, y, x + icon, y + icon);
        if (ID2D1Bitmap* bitmap = IconFor(app, static_cast<int>(icon))) {
            g_rt->DrawBitmap(bitmap, iconRect, 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        } else {
            DrawIconPlaceholder(iconRect);
        }
        if (HasBadge(app)) {
            const float d=std::round(h*.095f), x=r.right-h*.16f, y=r.top+h*.16f;
            FillRounded({x-d-s,y-d-s,x+d+s,y+d+s},d+s,g_theme.noBar||g_theme.glass?kCard:t.bar);
            FillRounded({x-d,y-d,x+d,y+d},d,Rgba(255,69,58));
        }
        if (running) {
            const int count=int(app.display.size());
            const float d=std::max(3*s,std::round(h*.075f));
            const float bar=std::round(h*.26f);
            const float gap=std::max(2*s,std::round(h*.06f));
            const float natural=count*d+(count-1)*gap+(app.active?bar-d:0);
            const float fit=std::min(1.f,h*.82f/std::max(1.f,natural));
            const float bottom=r.bottom-std::max(2*s,std::round(h*.06f));
            float left=c.x-natural*fit/2;
            for (auto window:app.display) {
                bool active=window==app.active;
                float width=(active?bar:d)*fit;
                float height=std::min(d,width);
                float mid=bottom-d/2;
                FillRounded({left,mid-height/2,left+width,mid+height/2},height/2,
                            active?AccentColour():kDim);
                left+=width+gap*fit;
            }
        }
    }
    if (Geo().dividerX >= 0 && !Geo().apps.empty()) {
        const D2D1_RECT_F& r = Geo().apps.front();
        const float mid = (r.top + r.bottom) / 2;
        const float half = (r.bottom - r.top) * 0.25f;
        g_brush->SetColor(t.barLine);
        g_rt->DrawLine(D2D1::Point2F(Geo().dividerX, mid - half),
                       D2D1::Point2F(Geo().dividerX, mid + half), g_brush, std::fmax(1.0f, s));
    }
}

bool DockShown();
bool CursorOverDock();
void RefreshApps();
void ScheduleAppsRefresh();

// ---- Colours of the widgets and panels (Black theme, docs/widgets.md) ----

// (kFg, kFaint, kTrack, kInput, kHoverFill, kCard, kCardLine, kOnAccent: see ApplyTheme)

D2D1_COLOR_F Alpha(D2D1_COLOR_F c, float a) {
    c.a *= a;
    return c;
}

// CSS color-mix(in srgb, a t, b).
D2D1_COLOR_F Mix(const D2D1_COLOR_F& a, const D2D1_COLOR_F& b, float t) {
    return D2D1_COLOR_F{a.r * t + b.r * (1 - t), a.g * t + b.g * (1 - t), a.b * t + b.b * (1 - t),
                        a.a * t + b.a * (1 - t)};
}

constexpr int kTileClock = 0;
constexpr int kTileControls = 1;
constexpr int kTileMusic = 2;

// The few words on screen follow the language of Windows (Portuguese or English).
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
    if (g_dwrite && SUCCEEDED(g_dwrite->GetSystemFontCollection(&fonts, FALSE)) && fonts) {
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
        g_fontFamily, nullptr, static_cast<DWRITE_FONT_WEIGHT>(weight), DWRITE_FONT_STYLE_NORMAL,
        DWRITE_FONT_STRETCH_NORMAL, px, L"", &format);
    if (FAILED(hr)) {
        Wh_Log(L"Dock: CreateTextFormat failed (0x%08lX)", hr);
        return nullptr;
    }
    format->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    // Segoe UI Variable is a variable font: ask for the exact weight (500 has no named style).
    IDWriteTextFormat3* format3 = nullptr;
    if (SUCCEEDED(format->QueryInterface(IID_PPV_ARGS(&format3)))) {
        DWRITE_FONT_AXIS_VALUE axis{DWRITE_FONT_AXIS_TAG_WEIGHT, static_cast<float>(weight)};
        format3->SetFontAxisValues(&axis, 1);
        format3->Release();
    }
    g_formats.push_back({key, format});
    return format;
}

// A laid-out piece of text. `width` and `height` are the ink box DirectWrite reports.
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
    kTabular = 1,   // digits of equal width
    kWrap = 2,      // several lines (else one line, cut with an ellipsis at maxW)
    kCentered = 4,  // lines centred inside maxW (with kWrap)
};

bool MakeText(Text& out, const std::wstring& text, float px, int weight, float maxW,
              unsigned flags = 0) {
    SafeRelease(out.layout);
    out.width = out.height = out.baseline = 0;
    IDWriteTextFormat* format = Format(px, weight);
    if (!format) {
        return false;
    }
    const float width = maxW > 0 ? maxW : 100000.0f;
    if (FAILED(g_dwrite->CreateTextLayout(text.c_str(), static_cast<UINT32>(text.size()), format,
                                          width, 100000.0f, &out.layout))) {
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
        if (SUCCEEDED(g_dwrite->CreateEllipsisTrimmingSign(format, &ellipsis))) {
            out.layout->SetTrimming(&trimming, ellipsis);
            ellipsis->Release();
        }
    }
    if (flags & kTabular) {
        IDWriteTypography* typography = nullptr;
        if (SUCCEEDED(g_dwrite->CreateTypography(&typography))) {
            typography->AddFontFeature(
                DWRITE_FONT_FEATURE{DWRITE_FONT_FEATURE_TAG_TABULAR_FIGURES, 1});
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
    g_rt->DrawTextLayout(D2D1::Point2F(x, y), text.layout, g_brush, D2D1_DRAW_TEXT_OPTIONS_NONE);
}

// Top of the layout that centres it in a CSS line box (the glyphs sit in the middle of it).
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

ID2D1Geometry* PathOf(std::initializer_list<D2D1_POINT_2F> points, bool closed) {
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
    sink->BeginFigure(*it, closed ? D2D1_FIGURE_BEGIN_FILLED : D2D1_FIGURE_BEGIN_HOLLOW);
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
    g_d2d->CreateRoundedRectangleGeometry(D2D1::RoundedRect(D2D1::RectF(x, y, x + w, y + h), r, r),
                                          &geometry);
    return geometry;
}

ID2D1Geometry* CircleOf(float cx, float cy, float r) {
    ID2D1EllipseGeometry* geometry = nullptr;
    g_d2d->CreateEllipseGeometry(D2D1::Ellipse(D2D1::Point2F(cx, cy), r, r), &geometry);
    return geometry;
}

void AddPart(IconId id, ID2D1Geometry* geometry, bool fill, bool stroke = true) {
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
    AddPart(kIconPlay, PathOf({Point2F(6, 3), Point2F(20, 12), Point2F(6, 21)}, true), true);
    AddPart(kIconPause, RoundRectOf(6, 4, 4, 16, 1), true);
    AddPart(kIconPause, RoundRectOf(14, 4, 4, 16, 1), true);
    AddPart(kIconPrev, PathOf({Point2F(19, 20), Point2F(9, 12), Point2F(19, 4)}, true), true);
    AddPart(kIconPrev, PathOf({Point2F(5, 19), Point2F(5, 5)}, false), false);
    AddPart(kIconNext, PathOf({Point2F(5, 4), Point2F(15, 12), Point2F(5, 20)}, true), true);
    AddPart(kIconNext, PathOf({Point2F(19, 5), Point2F(19, 19)}, false), false);
    AddPart(kIconMusic,
            PathOf({Point2F(9, 18), Point2F(9, 5), Point2F(21, 3), Point2F(21, 16)}, false), false);
    AddPart(kIconMusic, CircleOf(6, 18, 3), false);
    AddPart(kIconMusic, CircleOf(18, 16, 3), false);
    AddPart(kIconCalendar, RoundRectOf(3, 4, 18, 18, 2), false);
    AddPart(kIconCalendar, PathOf({Point2F(8, 2), Point2F(8, 6)}, false), false);
    AddPart(kIconCalendar, PathOf({Point2F(16, 2), Point2F(16, 6)}, false), false);
    AddPart(kIconCalendar, PathOf({Point2F(3, 10), Point2F(21, 10)}, false), false);
    for (float y : {14.0f, 18.0f}) {
        for (float x : {8.0f, 12.0f, 16.0f}) {
            AddPart(kIconCalendar, CircleOf(x, y, 1.1f), true, false);
        }
    }
    AddPart(kIconChevronLeft, PathOf({Point2F(15, 18), Point2F(9, 12), Point2F(15, 6)}, false),
            false);
    AddPart(kIconChevronRight, PathOf({Point2F(9, 18), Point2F(15, 12), Point2F(9, 6)}, false),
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

void DrawGlyph(IconId id, D2D1_POINT_2F center, float size, const D2D1_COLOR_F& color) {
    if (g_glyphs[id].empty()) {
        return;
    }
    D2D1_MATRIX_3X2_F old;
    g_rt->GetTransform(&old);
    const float k = size / 24.0f;
    g_rt->SetTransform(D2D1::Matrix3x2F::Scale(k, k) *
                       D2D1::Matrix3x2F::Translation(center.x - size / 2, center.y - size / 2) *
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
    if (GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_STIMEFORMAT, format, ARRAYSIZE(format))) {
        g_hour24 = wcschr(format, L'H') != nullptr;
    }
}

bool IsLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
}

int DaysInMonth(int y, int m) {  // m = 1..12
    static constexpr int kDays[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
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
    auto p = [](int year) { return (year + year / 4 - year / 100 + year / 400) % 7; };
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
    GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, flags, &st, nullptr, text, ARRAYSIZE(text), nullptr);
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

// 60 ticks along a rounded rectangle (inset m, corner radius r), clockwise from the top centre
// like a watch's seconds, each pointing inwards len px.
std::vector<Tick> RingTicks(float width, float height, float m, float r, float len, int count = 60) {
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
        float x, y, dx, dy, nx, ny;  // a line from (x, y) along (dx, dy), inward normal (nx, ny)
        float cx, cy, from;          // an arc around (cx, cy) from the angle `from`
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
        ticks.push_back({D2D1::Point2F(x, y), D2D1::Point2F(x + nx * len, y + ny * len)});
    }
    return ticks;
}

void DrawClockTile(const D2D1_RECT_F& r) {
    const float s = Geo().scale;
    const float size = static_cast<float>(g_settings.tileSize);  // the tile height in DIPs
    const D2D1_COLOR_F accent = AccentColour();
    if (g_settings.secondsRing) {
        // Inside the tile's 1 px border, as an absolutely placed ring.
        const D2D1_RECT_F box = D2D1::RectF(r.left + s, r.top + s, r.right - s, r.bottom - s);
        const float m = std::fmax(3.0f, size * 0.07f) * s;
        const float len = std::fmax(2.5f, size * 0.065f) * s;
        const float width = std::fmax(1.2f, size * 0.022f) * s;
        const float radius = std::fmax(4.0f, size * 0.2f) * s;
        const std::vector<Tick> ticks =
            RingTicks(box.right - box.left, box.bottom - box.top, m, radius, len);
        const int second = g_now.wSecond;
        for (size_t i = 0; i < ticks.size(); ++i) {
            const int n = static_cast<int>(i);
            const bool lit = n <= second;
            // The newest tick is brightest; a minute's trail fades out behind it.
            g_brush->SetColor(lit ? Alpha(accent, std::fmax(0.28f, 1.0f - (second - n) / 48.0f))
                                  : kTrack);
            g_rt->DrawLine(D2D1::Point2F(box.left + ticks[i].from.x, box.top + ticks[i].from.y),
                           D2D1::Point2F(box.left + ticks[i].to.x, box.top + ticks[i].to.y),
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
        const int index = (g_now.wDayOfWeek + 6) % 7;  // Monday first in the locale tables
        MakeText(weekday, Upper(LocaleText(LOCALE_SABBREVDAYNAME1 + index)), small, 500, 0);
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
        PaintText(date, x + weekday.width + 0.35f * small, InLine(y, small, date), kDim);
        y += small + gap;
    }
    const float x = std::round(cx - groupW / 2);
    const float timeY = InLine(y, big, time);
    PaintText(time, x, timeY, kFg);
    if (!period.empty()) {
        PaintText(ampm, x + time.width + 0.2f * big, timeY + time.baseline - ampm.baseline, kDim);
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
           a.durationMs == b.durationMs && a.updatedAt == b.updatedAt && a.rate == b.rate &&
           a.canPlayPause == b.canPlayPause && a.canNext == b.canNext &&
           a.canPrevious == b.canPrevious && a.canSeek == b.canSeek && a.coverId == b.coverId &&
           a.others == b.others;
}

MusicState g_music;

bool HasTrack() {
    return g_music.active && (!g_music.title.empty() || g_music.status == PlayStatus::Playing ||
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
    return static_cast<int64_t>((static_cast<uint64_t>(ft.dwHighDateTime) << 32) |
                                ft.dwLowDateTime);
}

// Where playback is now: the session reports the position only when it changes.
int64_t MusicPositionMs() {
    const int64_t duration = g_music.durationMs;
    if (duration <= 0) {
        return 0;
    }
    double position = static_cast<double>(g_music.positionMs);
    if (MusicPlaying() && g_music.updatedAt > 0) {
        position += (FileTimeNow() - g_music.updatedAt) / 10000.0 * g_music.rate;
    }
    return std::clamp(static_cast<int64_t>(position), int64_t{0}, duration);
}

// The album colour, when the tile is tinted with it.
bool AlbumColour(D2D1_COLOR_F* out, bool popup = false) {
    if (!(popup ? g_settings.popupAccent : g_settings.albumAccent) || !HasTrack() || !g_music.hasAccent) {
        return false;
    }
    *out = Rgba(GetRValue(g_music.accent), GetGValue(g_music.accent), GetBValue(g_music.accent));
    return true;
}

// "3:07" / "1:02:03"
std::wstring Duration(int64_t ms) {
    const int64_t total = std::max<int64_t>(0, ms / 1000);
    WCHAR text[32];
    if (total >= 3600) {
        swprintf_s(text, L"%lld:%02lld:%02lld", total / 3600, (total % 3600) / 60, total % 60);
    } else {
        swprintf_s(text, L"%lld:%02lld", total / 60, total % 60);
    }
    return text;
}

// The app's name and icon: an app in the bar with the same ID or program, else the Start menu.
DockApp PlayerApp(const std::wstring& appId) {
    for (const DockApp& app : g_apps) {
        if (SameText(app.appId, appId) ||
            (!app.exe.empty() && EndsWithText(app.exe, (L"\\" + appId).c_str()))) {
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

// ---- Music: cover bitmaps (scaled from the cover's pixels to the exact size drawn) ----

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
    if (!pixels || !g_wic || !g_rt || px <= 0 || g_music.coverW == 0 || g_music.coverH == 0) {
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
    // The middle square (object-fit: cover), then the exact size with a good filter.
    const WICRect crop{static_cast<INT>((w - side) / 2), static_cast<INT>((h - side) / 2),
                       static_cast<INT>(side), static_cast<INT>(side)};
    if (SUCCEEDED(g_wic->CreateBitmapFromMemory(w, h, GUID_WICPixelFormat32bppPBGRA, w * 4,
                                                static_cast<UINT>(pixels->size()),
                                                const_cast<BYTE*>(pixels->data()), &source)) &&
        SUCCEEDED(g_wic->CreateBitmapClipper(&clipper)) &&
        SUCCEEDED(clipper->Initialize(source, &crop)) &&
        SUCCEEDED(g_wic->CreateBitmapScaler(&scaler)) &&
        SUCCEEDED(scaler->Initialize(clipper, px, px, WICBitmapInterpolationModeFant))) {
        g_rt->CreateBitmapFromWicBitmap(scaler, nullptr, &slot.bitmap);
    }
    SafeRelease(scaler);
    SafeRelease(clipper);
    SafeRelease(source);
    return slot.bitmap;
}

// The cover in a rounded square; else the player's icon (or a note) on a soft square.
void DrawCover(const D2D1_RECT_F& rect, float radius, bool showTrack) {
    const float size = rect.right - rect.left;
    ID2D1Bitmap* bitmap = showTrack ? CoverAt(static_cast<int>(std::lround(size))) : nullptr;
    if (bitmap) {
        ID2D1BitmapBrush* brush = nullptr;
        if (SUCCEEDED(g_rt->CreateBitmapBrush(bitmap, &brush))) {
            brush->SetTransform(D2D1::Matrix3x2F::Translation(rect.left, rect.top));
            g_rt->FillRoundedRectangle(D2D1::RoundedRect(rect, radius, radius), brush);
            brush->Release();
            return;
        }
    }
    FillRounded(rect, radius, kInput);
    const float glyph = std::round(size * 0.52f);
    const D2D1_POINT_2F c = D2D1::Point2F((rect.left + rect.right) / 2, (rect.top + rect.bottom) / 2);
    if (showTrack && !g_music.appId.empty()) {
        if (ID2D1Bitmap* icon = IconFor(PlayerApp(g_music.appId), static_cast<int>(glyph))) {
            const float x = std::round(c.x - glyph / 2);
            const float y = std::round(c.y - glyph / 2);
            g_rt->DrawBitmap(icon, D2D1::RectF(x, y, x + glyph, y + glyph), 1.0f,
                             D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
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

void DrawEqualizer(float x, float bottom, float height, bool playing, const D2D1_COLOR_F& color) {
    const float bar = std::fmax(2.0f, std::round(height / 5));
    const float gap = std::fmax(1.0f, bar / 2);
    static constexpr float kPlaying[3] = {0.45f, 1.0f, 0.7f};
    for (int i = 0; i < 3; ++i) {
        const float h = std::round(height * (playing ? kPlaying[i] : 0.28f));
        const float left = x + i * (bar + gap);
        FillRounded(D2D1::RectF(left, bottom - std::fmax(h, bar), left + bar, bottom), 1.0f, color);
    }
}

// ---- Music tile (now playing, "normal" format) ----

enum MusicPart { kPartNone = -1, kPartBody = 0, kPartPrev, kPartPlay, kPartNext };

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
        const float right = g_settings.format == Settings::Mini ? (r.left + r.right + d)/2 : r.right - .12f*h;
        l.play = D2D1::RectF(right - d, cy - d/2, right, cy + d/2);
        l.textLeft = r.left + h*.18f;
        l.buttons = HasTrack();
        l.textRight = (l.buttons ? l.play.left : r.right) - h*.1f;
        return l;
    }
    // The cover sits the same distance from the top, bottom and left edge (inside the border).
    const float inset = std::fmax(3.0f, std::round(size * 0.13f));
    const float cover = size - 2 - inset * 2;
    const float gap = std::round(size * 0.16f) * s;
    const float right = std::round(size * 0.1f);
    const float btn = std::round(size * 0.56f) * s;
    const float left = r.left + std::round((1 + inset) * s);
    const float top = std::round((r.top + r.bottom) / 2 - cover * s / 2);
    l.cover = D2D1::RectF(left, top, left + std::round(cover * s), top + std::round(cover * s));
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
    // Under the words and buttons, clear of the cover, halfway between the cover and the edge.
    const float bottom = r.bottom - (1 + std::fmax(2.0f, std::round(inset / 2))) * s;
    l.progress = D2D1::RectF(l.textLeft, bottom - 2 * s, r.right - (1 + right + 2) * s, bottom);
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
        return b.right > b.left && x >= b.left && x < b.right && y >= b.top && y < b.bottom;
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

void ProgressOutline(D2D1_RECT_F r, float radius, float fraction, D2D1_COLOR_F colour) {
    const float weight = std::max(1.0f, 1.7f * Geo().scale);
    StrokeRounded(r, radius, kTrack);
    if (!(fraction > 0)) return;
    auto ticks = RingTicks(r.right-r.left, r.bottom-r.top, 0, radius, 0, 100);
    if (ticks.empty()) return;
    g_brush->SetColor(colour);
    for (int i=0; i < std::min(100L, std::lround(100*fraction)); ++i) {
        auto a=ticks[i].from, b=ticks[(i+1)%100].from;
        g_rt->DrawLine({r.left+a.x,r.top+a.y}, {r.left+b.x,r.top+b.y}, g_brush, weight);
    }
}

void DrawMusicTile(const D2D1_RECT_F& r, const D2D1_COLOR_F& accent) {
    const float s = Geo().scale;
    const float size = static_cast<float>(g_settings.tileSize);
    const MusicTileLayout l = LayoutMusicTile(r);
    const bool track = HasTrack();
    const float inset = std::fmax(3.0f, std::round(size * 0.13f));
    const float coverRadius = std::fmax(3 * s, Geo().tileRadius - (inset + 1) * s);
    if (g_settings.format == Settings::Mini) {
        const float h = r.bottom-r.top, cx=(r.left+r.right)/2, cy=(r.top+r.bottom)/2;
        auto circle = [&](float d) { return D2D1::RectF(cx-d,cy-d,cx+d,cy+d); };
        DrawCover(circle(.35f*h), .35f*h, track);
        if (track) {
            FillRounded(circle(.22f*h), .22f*h, Rgba(0,0,0,g_hoverPart==kPartPlay?.65f:.45f));
            DrawGlyph(MusicPlaying()?kIconPause:kIconPlay,{cx,cy},.24f*h,kFg);
        }
        ProgressOutline(circle(.408f*h),.408f*h,
            track && g_music.durationMs>0 ? float(MusicPositionMs())/g_music.durationMs : 0,accent);
        return;
    }
    if (g_settings.format == Settings::Normal) DrawCover(l.cover, coverRadius, track);

    // Title (with the equaliser) over the artist, the two lines centred as a block.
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
        DrawEqualizer(x, std::round(top + titleLine / 2 + eqH / 2), eqH, MusicPlaying(), accent);
        x += eqW + 4 * s;
    }
    std::wstring title, artist;
    if (track) {
        title = !g_music.title.empty() ? g_music.title : PlayerApp(g_music.appId).name;
        artist = !g_music.artist.empty() ? g_music.artist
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
        auto button = [&](int part, const D2D1_RECT_F& b, IconId glyph, float iconSize) {
            const bool enabled = MusicPartEnabled(part);
            if (g_settings.format == Settings::Compact) {
                FillRounded(b,(b.bottom-b.top)/2,Alpha(accent,enabled ? 1.0f : .45f));
            }
            if (enabled && g_hoverPart == part) {
                const float rr = std::fmin(b.right - b.left, b.bottom - b.top) / 2;
                FillRounded(b, rr, kHoverFill);
            }
            DrawGlyph(glyph, D2D1::Point2F((b.left + b.right) / 2, (b.top + b.bottom) / 2),
                      iconSize, Alpha(kFg, enabled ? 1.0f : 0.35f));
        };
        if (l.roomy) {
            button(kPartPrev, l.prev, kIconPrev, icon * 0.85f);
        }
        button(kPartPlay, l.play, MusicPlaying() ? kIconPause : kIconPlay, icon);
        if (g_settings.format == Settings::Normal) button(kPartNext, l.next, kIconNext, icon * 0.85f);
    }

    // The progress bar: the only part that changes every second.
    if (track && g_music.durationMs > 0 && l.progress.right > l.progress.left) {
        const float h = l.progress.bottom - l.progress.top;
        FillRounded(l.progress, h / 2, kTrack);
        const float frac = static_cast<float>(MusicPositionMs()) / g_music.durationMs;
        if (frac > 0) {
            D2D1_RECT_F fill = l.progress;
            fill.right = fill.left + (l.progress.right - l.progress.left) * frac;
            FillRounded(fill, h / 2, accent);
        }
    }
}

// ---- The dock ----

// Clear themes: each tile casts its own small shadow ("0 6px 18px" in CSS, lighter).
void DrawTileShadow(const D2D1_RECT_F& tile, const Theme& t) {
    if (!t.noBar) return;
    const float s = Geo().scale;
    constexpr int kLayers = 4;
    for (int i = 0; i < kLayers; ++i) {
        float grow = (i + 1) * 1.5f * s;
        D2D1_COLOR_F c = t.shadow;
        c.a = 0.10f * t.shadowStrength * (1.0f - static_cast<float>(i) / kLayers);
        FillRounded({tile.left - grow * 0.5f, tile.top + 2 * s - grow * 0.3f,
                     tile.right + grow * 0.5f, tile.bottom + 2 * s + grow},
                    Geo().tileRadius + grow, c);
    }
}

void DrawDockBase(const Theme& t) {
    const float s = Geo().scale;
    const D2D1_RECT_F& bar = Geo().bar;
    const float r = Geo().barRadius;

    if (t.noBar) {
        // Invisible, but the gaps between the tiles still belong to the dock for the mouse.
        FillRounded(bar, r, Rgba(0, 0, 0, 1.0f / 255));
        return;
    }

    // Soft shadow under the bar ("0 10px 28px" in CSS), built from a few widening layers.
    // Glass: only outside the bar, so the glass stays as clear as its tint.
    {
        OutsideOnly outside(bar, r, t.glass);
        constexpr int kLayers = 8;
        for (int i = 0; i < kLayers; ++i) {
            float grow = (i + 1) * 2.2f * s;
            D2D1_RECT_F rect = D2D1::RectF(bar.left - grow * 0.6f, bar.top + 4 * s - grow * 0.3f,
                                           bar.right + grow * 0.6f, bar.bottom + 4 * s + grow);
            D2D1_COLOR_F c = t.shadow;
            c.a = 0.12f * t.shadowStrength * (1.0f - static_cast<float>(i) / kLayers);
            FillRounded(rect, r + grow, c);
        }
    }

    FillRounded(bar, r, t.bar);
    StrokeRounded(bar, r, t.barLine);
    // Top sheen, inset by the corner radius.
    g_brush->SetColor(t.barHighlight);
    g_rt->DrawLine(D2D1::Point2F(bar.left + r, bar.top + 1.5f),
                   D2D1::Point2F(bar.right - r, bar.top + 1.5f), g_brush, 1.0f);
}

// Controls. COM callbacks only post messages. The dock thread owns all UI and audio state.
constexpr UINT kWmAudio = WM_APP + 13;
constexpr int kControlBase = 20;
struct AudioEvents final : IMMNotificationClient, IAudioEndpointVolumeCallback {
    std::atomic<ULONG> refs{1};
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void** out) override {
        if (!out) return E_POINTER;
        *out = nullptr;
        if (id == __uuidof(IUnknown) || id == __uuidof(IMMNotificationClient))
            *out = static_cast<IMMNotificationClient*>(this);
        else if (id == __uuidof(IAudioEndpointVolumeCallback))
            *out = static_cast<IAudioEndpointVolumeCallback*>(this);
        else return E_NOINTERFACE;
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG left = --refs;
        if (!left) delete this;
        return left;
    }
    HRESULT STDMETHODCALLTYPE OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA) override {
        if (auto wnd = g_wnd.load()) PostMessageW(wnd,kWmAudio,0,0);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(EDataFlow flow, ERole role, LPCWSTR) override {
        if (flow == eRender && role == eMultimedia)
            if (auto wnd = g_wnd.load()) PostMessageW(wnd,kWmAudio,1,0);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR,DWORD) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(LPCWSTR,const PROPERTYKEY) override { return S_OK; }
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
std::atomic<bool> g_eatVolumeKeys{false};  // the dock can change the volume itself
std::wstring g_outputName;
SYSTEM_POWER_STATUS g_power{};
bool g_powerValid = false;
HPOWERNOTIFY g_chargeNotify = nullptr,g_lightNotify=nullptr;
constexpr GUID kDisplayLight={0x8ffee2c6,0x2d01,0x46be,{0xad,0xb9,0x39,0x8a,0xdd,0xc5,0xb4,0xff}};
enum class Feedback { Volume, Light, Bluetooth };
void ShowFeedback(Feedback,int,const std::wstring& device={});
void StopFeedback();
int g_lastLight=-1,g_lastLevel=-1;
bool g_lastMuted=false;
void VolumeFeedback(bool baseline=false) {
    if (!g_audioReady) return;
    int level=int(std::lround(100*g_level));
    if (!baseline && (level!=g_lastLevel || bool(g_muted)!=g_lastMuted))
        ShowFeedback(Feedback::Volume,level);
    g_lastLevel=level;
    g_lastMuted=g_muted;
}

void ReadVolume() {
    g_audioReady = g_volume && SUCCEEDED(g_volume->GetMasterVolumeLevelScalar(&g_level)) &&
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
    if (!g_outputs) return;
    winrt::com_ptr<IMMDevice> device;
    HRESULT hr = g_outputs->GetDefaultAudioEndpoint(eRender,eMultimedia,device.put());
    if (SUCCEEDED(hr)) {
        winrt::com_ptr<IPropertyStore> props;
        PROPVARIANT value{};
        constexpr PROPERTYKEY friendly = {{0xa45c254e,0xdf1c,0x4efd,{0x80,0x20,0x67,0xd1,0x46,0xa8,0x50,0xe0}},14};
        if (SUCCEEDED(device->OpenPropertyStore(STGM_READ,props.put())) &&
            SUCCEEDED(props->GetValue(friendly,&value)) && value.vt == VT_LPWSTR && value.pwszVal)
            g_outputName = value.pwszVal;
        PropVariantClear(&value);
        hr = device->Activate(__uuidof(IAudioEndpointVolume),CLSCTX_ALL,nullptr,
                              reinterpret_cast<void**>(&g_volume));
    }
    if (FAILED(hr)) { Wh_Log(L"Controls: audio unavailable (0x%08lX)",hr); return; }
    hr = g_volume->RegisterControlChangeNotify(g_events);
    if (FAILED(hr)) Wh_Log(L"Controls: audio events unavailable (0x%08lX)",hr);
    ReadVolume();
}
void ReadPower() {
    g_powerValid = GetSystemPowerStatus(&g_power) != FALSE && g_power.BatteryFlag != 255;
}
bool HasBattery() { return g_powerValid && !(g_power.BatteryFlag & 128); }
bool ChargeKnown() { return HasBattery() && g_power.BatteryLifePercent <= 100; }
void HookVolumeKeys(bool on);
void RedrawTiles(bool clock,bool music,bool controls);
void StartControls() {
    g_lastLight=-1;
    g_lightNotify=RegisterPowerSettingNotification(g_wnd.load(),&kDisplayLight,DEVICE_NOTIFY_WINDOW_HANDLE);
    ReadPower();
    constexpr GUID percent = {0xa7ad8041,0xb45a,0x4cae,{0x87,0xa3,0xee,0xcb,0xb4,0x68,0xa9,0xe1}};
    g_chargeNotify = RegisterPowerSettingNotification(g_wnd.load(),&percent,DEVICE_NOTIFY_WINDOW_HANDLE);
    if (!g_chargeNotify) Wh_Log(L"Controls: no battery events (%lu)",GetLastError());
    HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator),nullptr,CLSCTX_INPROC_SERVER,
                                  IID_PPV_ARGS(&g_outputs));
    if (FAILED(hr)) { Wh_Log(L"Controls: audio devices unavailable (0x%08lX)",hr); return; }
    g_events = new AudioEvents;
    hr = g_outputs->RegisterEndpointNotificationCallback(g_events);
    if (FAILED(hr)) Wh_Log(L"Controls: no device events (0x%08lX)",hr);
    BindOutput();
    VolumeFeedback(true);
    HookVolumeKeys(true);
}
// Volume keys: Lumen changes the volume itself and eats the key, so Windows never hears it
// and shows no OSD of its own next to Lumen's. Only while the controls run; if the dock
// dies, the hook goes with it and the keys are Windows' again.
constexpr UINT kWmVolumeKey = WM_APP + 16;
// The hook lives on a thread of its own that only pumps messages: Windows waits for a
// low-level hook on every key press, so it must never sit behind the dock's busy UI thread.
LRESULT CALLBACK VolumeKeyProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION && g_eatVolumeKeys) {
        auto* key = reinterpret_cast<const KBDLLHOOKSTRUCT*>(lParam);
        if (key->vkCode == VK_VOLUME_UP || key->vkCode == VK_VOLUME_DOWN ||
            key->vkCode == VK_VOLUME_MUTE) {
            // Only post: a low-level hook that takes long is dropped by Windows.
            if ((wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN))
                if (auto wnd = g_wnd.load()) PostMessageW(wnd, kWmVolumeKey, key->vkCode, 0);
            return 1;
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}
void VolumeKey(UINT vk) {
    if (!g_audioReady) return;
    HRESULT hr;
    if (vk == VK_VOLUME_MUTE) {
        hr = g_volume->SetMute(!g_muted, nullptr);
    } else {
        hr = vk == VK_VOLUME_UP ? g_volume->VolumeStepUp(nullptr) : g_volume->VolumeStepDown(nullptr);
        if (SUCCEEDED(hr) && g_muted) hr = g_volume->SetMute(FALSE, nullptr);  // as Windows does
    }
    if (FAILED(hr)) Wh_Log(L"Controls: volume key failed (0x%08lX)", hr);
    ReadVolume();
    // Shown even at 0 or 100 %, where the level does not change: the key was still pressed.
    g_lastLevel = int(std::lround(100 * g_level));
    g_lastMuted = g_muted;
    ShowFeedback(Feedback::Volume, g_lastLevel);
    RedrawTiles(false, false, true);
}
DWORD WINAPI VolumeKeyThread(void*) {
    HHOOK hook = SetWindowsHookExW(WH_KEYBOARD_LL, VolumeKeyProc, ThisModule(), 0);
    if (!hook) {
        Wh_Log(L"Controls: volume keys stay with Windows (%lu); its OSD will show too",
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
            PostThreadMessageW(g_keyThreadId, WM_QUIT, 0, 0);
            WaitForSingleObject(g_keyThread, INFINITE);  // it only pumps messages: quick
            CloseHandle(g_keyThread);
            g_keyThread = nullptr;
            g_keyThreadId = 0;
        }
        return;
    }
    if (g_keyThread) return;
    g_keyThread = CreateThread(nullptr, 0, VolumeKeyThread, nullptr, 0, &g_keyThreadId);
    if (!g_keyThread)
        Wh_Log(L"Controls: volume keys stay with Windows (%lu); its OSD will show too", GetLastError());
}

void StopControls() {
    HookVolumeKeys(false);
    StopFeedback();
    if (g_lightNotify) UnregisterPowerSettingNotification(g_lightNotify);
    g_lightNotify=nullptr;
    if (g_chargeNotify) UnregisterPowerSettingNotification(g_chargeNotify);
    g_chargeNotify = nullptr;
    g_audioReady = false;
    if (g_volume) g_volume->UnregisterControlChangeNotify(g_events);
    if (g_outputs) g_outputs->UnregisterEndpointNotificationCallback(g_events);
    SafeRelease(g_volume);
    SafeRelease(g_outputs);
    SafeRelease(g_events);
}
void SetLevel(float level) {
    if (!g_volume) return;
    level = std::clamp(level,0.0f,1.0f);
    HRESULT hr = g_volume->SetMasterVolumeLevelScalar(level,nullptr);
    if (SUCCEEDED(hr) && g_muted && level>0) hr = g_volume->SetMute(FALSE,nullptr);
    if (FAILED(hr)) Wh_Log(L"Controls: volume change failed (0x%08lX)",hr);
    ReadVolume();
    VolumeFeedback();
}
int g_wheel = 0;
void VolumeWheel(WPARAM keys) {
    g_wheel += GET_WHEEL_DELTA_WPARAM(keys);
    int steps = g_wheel / WHEEL_DELTA;
    g_wheel %= WHEEL_DELTA;
    if (steps && g_audioReady) SetLevel(g_level + steps * ((keys & MK_SHIFT) ? .01f : .02f));
}

D2D1_RECT_F ControlRect(int slot) {
    const auto& r = Geo().tiles[kTileControls];
    float h = float(g_settings.tileSize), s = Geo().scale;
    float pad = std::round(.12f*h)*s, side = h*s - 2*pad;
    float x = r.left + pad + slot*(side + std::round(.08f*h)*s);
    float y = (r.top+r.bottom-side)/2;
    return {x,y,x+side,y+side};
}
int WidgetPartAt(int x,int y) {
    if (!g_settings.hidden[kTileControls] && Geo().tiles.size()>kTileControls) {
        int slot=0;
        for (int id : g_settings.controls) {
            auto r = ControlRect(slot++);
            if (x>=r.left && x<r.right && y>=r.top && y<r.bottom) return kControlBase+id;
        }
    }
    return MusicPartAt(x,y);
}

void ControlGlyph(int id, D2D1_POINT_2F c, float size, D2D1_COLOR_F colour) {
    auto point = [&](float x,float y) { return D2D1::Point2F(c.x+x*size,c.y+y*size); };
    auto box = [&](float x,float y,float w,float h) {
        auto p=point(x,y);
        return D2D1::RectF(p.x,p.y,p.x+w*size,p.y+h*size);
    };
    float stroke = std::max(1.0f,size*.084f);
    auto line = [&](float x,float y,float u,float v) {
        g_brush->SetColor(colour);
        g_rt->DrawLine(point(x,y),point(u,v),g_brush,stroke);
    };
    auto outline = [&](D2D1_RECT_F r,float radius) {
        g_brush->SetColor(colour);
        g_rt->DrawRoundedRectangle(D2D1::RoundedRect(r,radius*size,radius*size),g_brush,stroke);
    };
    switch(id) {
        case CenterButton:
            for (float y : {-.22f,.22f}) {
                outline(box(-.46f,y-.14f,.92f,.28f),.14f);
                FillRounded(box(y-.085f,y-.085f,.17f,.17f),size*.085f,colour);
            }
            break;
        case TrayButton:
            for (float x : {-.4f,.07f}) for (float y : {-.4f,.07f})
                outline(box(x,y,.33f,.33f),.07f);
            break;
        case VolumeButton:
            outline(box(-.44f,-.15f,.2f,.3f),.03f);
            line(-.24f,-.15f,0,-.37f); line(0,-.37f,0,.37f); line(0,.37f,-.24f,.15f);
            if (!g_audioReady || g_muted || g_level<.001f) {
                line(.16f,-.13f,.43f,.13f); line(.16f,.13f,.43f,-.13f);
            } else for (float d : {.2f,.38f}) {
                if (d>.3f && g_level<.5f) break;
                line(d*.7f,-d*.76f,d,0); line(d,0,d*.7f,d*.76f);
            }
            break;
        case BatteryButton:
            if (HasBattery()) {
                outline(box(-.46f,-.24f,.78f,.48f),.08f);
                line(.46f,-.09f,.46f,.09f);
                if (ChargeKnown()) FillRounded(box(-.37f,-.15f,.006f*g_power.BatteryLifePercent,.3f),1,colour);
            } else {
                line(-.16f,-.44f,-.16f,-.16f); line(.16f,-.44f,.16f,-.16f);
                outline(box(-.29f,-.16f,.58f,.39f),.12f); line(0,.23f,0,.45f);
            }
            break;
        case NoticesButton:
            line(-.38f,.25f,.38f,.25f);
            for (float sign : {-1.f,1.f}) {
                line(0,-.39f,sign*.18f,-.33f); line(sign*.18f,-.33f,sign*.27f,-.16f);
                line(sign*.27f,-.16f,sign*.28f,.12f); line(sign*.28f,.12f,sign*.38f,.25f);
            }
            line(-.1f,.4f,.1f,.4f);
            break;
    }
}
bool g_hasNotices=false;
void DrawControls(D2D1_COLOR_F accent) {
    float h = g_settings.tileSize * Geo().scale;
    float radius = std::round(g_settings.tileSize*.18f)*Geo().scale;
    int slot=0;
    for (int id : g_settings.controls) {
        auto r=ControlRect(slot++);
        FillRounded(r,radius,g_hoverPart==kControlBase+id ? Alpha(kFg,.15f) : kInput);
        auto fg=kFg;
        if (id==VolumeButton && g_audioReady) {
            if (g_muted) fg=Rgba(255,69,58);
            ProgressOutline(r,radius,g_level,g_muted ? fg : accent);
        } else if (id==BatteryButton && ChargeKnown()) {
            int p=g_power.BatteryLifePercent;
            auto colour=g_power.ACLineStatus==1 || p>30 ? Rgba(48,209,88) :
                        p>15 ? Rgba(255,159,10) : Rgba(255,69,58);
            ProgressOutline(r,radius,p*.01f,colour);
        }
        ControlGlyph(id,{(r.left+r.right)/2,(r.top+r.bottom)/2},.36f*h,fg);
        if (id==NoticesButton && g_hasNotices) {
            float x=r.right-h*.125f,y=r.top+h*.125f,d=h*.075f;
            FillRounded({x-d,y-d,x+d,y+d},d,Rgba(255,69,58));
        }
    }
}

void DrawTile(int i, const Theme& t) {
    if (g_settings.hidden[i]) return;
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
    if (t.glass) {
        DrawGlassTile(tile, fill, line);
    } else {
        FillRounded(tile, Geo().tileRadius, fill);
        StrokeRounded(tile, Geo().tileRadius, line);
        g_brush->SetColor(t.tileHighlight);
        g_rt->DrawLine(D2D1::Point2F(tile.left + Geo().tileRadius, tile.top + 1.5f),
                       D2D1::Point2F(tile.right - Geo().tileRadius, tile.top + 1.5f), g_brush, 1.0f);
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
    }
}

void DrawDock() {
    const Theme& t = g_theme;
    DrawDockBase(t);
    DrawAppSlots(t);
    for (size_t i = 0; i < Geo().tiles.size(); ++i) {
        DrawTile(static_cast<int>(i), t);
    }
}

// Crop the layered window itself, including its hit area, at the work-area edge.
int SlideOffset(const Geometry& g) {
    return std::clamp(int(std::lround(g_slide*g.winH)),0,std::max(0,g.winH-1));
}
POINT CurrentWindowPos() {
    return {Geo().shown.x,Geo().shown.y+SlideOffset(Geo())};
}

// Drawing is serialized on the UI thread. Only the screen under the mouse has hover styling.
struct DrawingScreen {
    DockScreen* previous=g_view;
    int tile=g_hoverTile,app=g_hoverApp,part=g_hoverPart;
    explicit DrawingScreen(DockScreen& screen) {
        g_view=&screen;
        if (previous!=g_view) {g_hoverTile=g_hoverApp=-1;g_hoverPart=kPartNone;}
    }
    ~DrawingScreen() {
        g_view=previous;
        g_hoverTile=tile;g_hoverApp=app;g_hoverPart=part;
    }
};

// Draws the whole dock into the DIB. `dirty` = only that part (the tiles listed), else all.
bool PaintDockSurface(const RECT* dirty, std::initializer_list<int> tiles) {
    for (int attempt = 0; attempt < 2; ++attempt) {
        if (!EnsureSurface(g_view->image, Geo().winW, Geo().winH) || !EnsureRenderTarget()) {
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
        g_rt->SetTransform(D2D1::Matrix3x2F::Translation(static_cast<float>(-area.left),
                                                         static_cast<float>(-area.top)));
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
                    D2D1::RectF(r.left - 1, r.top - 1, r.right + 1, r.bottom + 1),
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

// Glass themes: the desktop shows blurred through the bar (see SetGlass). Follows the slide.
void ApplyGlass(DockScreen& screen) {
    const Geometry& g = screen.geo;
    const int slide = std::clamp(int(std::lround(g_slide * g.winH)), 0, std::max(0, g.winH - 1));
    const POINT at{g.shown.x, g.shown.y + slide};
    SetGlass(screen.wnd, screen.glass, g_theme.glass && screen.visible && IsWindowVisible(screen.wnd),
             GlassRect(g.bar), int(std::lround(g.barRadius)), &at, 1, g.winH - slide);
}
void PresentDock() {
    POINT src{};
    POINT pos=CurrentWindowPos();
    SIZE size{Geo().winW,Geo().winH-SlideOffset(Geo())};
    BLENDFUNCTION blend{AC_SRC_OVER,0,255,AC_SRC_ALPHA};
    if (!UpdateLayeredWindow(g_view->wnd,nullptr,&pos,&size,g_view->image.dc,&src,0,&blend,ULW_ALPHA))
        Wh_Log(L"Dock: UpdateLayeredWindow failed (%lu)",GetLastError());
    ApplyGlass(*g_view);
}


// Draws the whole dock and hands it to the layered window. Only called when something visible
// changed (size, DPI, hover, settings, apps) - never on a timer. Waits while the dock is hidden.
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
    ForScreens([](DockScreen& screen){DrawingScreen bind(screen);RedrawOne();});
}

// Redraw the clock/music on a tick, or just the controls for audio, power and hover events.
void RedrawTilesOnScreen(bool clock, bool music, bool controls) {
    controls &= !g_settings.hidden[kTileControls];
    clock &= !g_settings.hidden[kTileClock];
    music &= !g_settings.hidden[kTileMusic];
    HWND wnd = g_view->wnd;
    if (!g_view->visible) {g_view->dirty=true;return;}
    if ((!clock && !music && !controls) || !wnd || !g_haveGeo || Geo().tiles.size() <= kTileMusic) {
        return;
    }
    if (!DockShown() || g_view->dirty || !g_view->image.dib || g_view->image.w != Geo().winW ||
        g_view->image.h != Geo().winH) {
        RedrawOne();
        return;
    }
    RECT dirty{LONG_MAX, LONG_MAX, LONG_MIN, LONG_MIN};
    for (int i : {kTileClock, kTileMusic, kTileControls}) {
        if ((i == kTileClock && !clock) || (i == kTileMusic && !music) || (i == kTileControls && !controls)) {
            continue;
        }
        const D2D1_RECT_F& r = Geo().tiles[i];
        dirty.left = std::min(dirty.left, static_cast<LONG>(std::floor(r.left)) - 1);
        dirty.top = std::min(dirty.top, static_cast<LONG>(std::floor(r.top)) - 1);
        dirty.right = std::max(dirty.right, static_cast<LONG>(std::ceil(r.right)) + 1);
        dirty.bottom = std::max(dirty.bottom, static_cast<LONG>(std::ceil(r.bottom)) + 1);
    }
    dirty.left = std::max<LONG>(dirty.left, 0);
    dirty.top = std::max<LONG>(dirty.top, 0);
    dirty.right = std::min<LONG>(dirty.right, Geo().winW);
    dirty.bottom = std::min<LONG>(dirty.bottom, Geo().winH);
    if (dirty.right <= dirty.left || dirty.bottom <= dirty.top) {
        return;
    }
    const bool ok = controls ? PaintDockSurface(&dirty, {kTileControls})
                    : clock && music ? PaintDockSurface(&dirty, {kTileClock, kTileMusic})
                    : clock        ? PaintDockSurface(&dirty, {kTileClock})
                                   : PaintDockSurface(&dirty, {kTileMusic});
    if (!ok) {
        return;
    }
    POINT src{0, 0};
    if (SlideOffset(Geo())) { PresentDock(); return; }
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
        Wh_Log(L"Dock: UpdateLayeredWindowIndirect failed (%lu)", GetLastError());
        RedrawOne();
    }
}
void RedrawTiles(bool clock,bool music,bool controls=false) {
    ForScreens([&](DockScreen& screen){
        DrawingScreen bind(screen);
        RedrawTilesOnScreen(clock,music,controls);
    });
}

// ---- Music thread ----
//
// Windows' media sessions (GlobalSystemMediaTransportControlsSessionManager) are read on a
// thread of their own (multi-threaded apartment): their calls can block, and their events come
// on pool threads. Events only wake the thread; it reads the session to show and posts a
// complete MusicState to the dock window (kWmMusic, lParam = MusicState*, the dock frees it),
// only when something changed. The dock asks for play/pause, skip and seek the same way back.

constexpr UINT kWmMusic = WM_APP + 12;
constexpr UINT kCoverMaxPx = 400;  // the cover is decoded at most this big (the panel's is 196)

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
               wmc::GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
    } catch (...) {
        return false;
    }
}

// Which session to show: the one shown if it plays, else the current one if it plays, else any
// that plays, else the one shown, else the current one, else the first.
int ChooseSession(const std::vector<std::pair<std::wstring, bool>>& infos, const std::wstring& shown,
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
        const double fr = px[2] / 255.0 / a, fg = px[1] / 255.0 / a, fb = px[0] / 255.0 / a;
        const double max = std::max({fr, fg, fb});
        const double min = std::min({fr, fg, fb});
        const double sat = max > 0 ? (max - min) / max : 0;
        // Favour saturated, mid-bright pixels; ignore near-black and near-white.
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
    auto to = [](double v) { return static_cast<BYTE>(std::lround(std::clamp(v, 0.0, 1.0) * 255)); };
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
bool DecodeCover(IWICImagingFactory* wic, std::vector<BYTE>& bytes, DecodedCover& out) {
    IWICStream* stream = nullptr;
    IWICBitmapDecoder* decoder = nullptr;
    IWICBitmapFrameDecode* frame = nullptr;
    IWICBitmapScaler* scaler = nullptr;
    IWICFormatConverter* converter = nullptr;
    IWICBitmapScaler* tiny = nullptr;
    bool ok = false;
    UINT w = 0, h = 0;
    if (SUCCEEDED(wic->CreateStream(&stream)) &&
        SUCCEEDED(stream->InitializeFromMemory(bytes.data(), static_cast<DWORD>(bytes.size()))) &&
        SUCCEEDED(wic->CreateDecoderFromStream(stream, nullptr, WICDecodeMetadataCacheOnDemand,
                                               &decoder)) &&
        SUCCEEDED(decoder->GetFrame(0, &frame)) && SUCCEEDED(frame->GetSize(&w, &h)) && w > 0 &&
        h > 0) {
        IWICBitmapSource* source = frame;
        UINT tw = w, th = h;
        if (std::max(w, h) > kCoverMaxPx) {
            const double k = static_cast<double>(kCoverMaxPx) / std::max(w, h);
            tw = std::max<UINT>(1, static_cast<UINT>(std::lround(w * k)));
            th = std::max<UINT>(1, static_cast<UINT>(std::lround(h * k)));
            if (SUCCEEDED(wic->CreateBitmapScaler(&scaler)) &&
                SUCCEEDED(scaler->Initialize(frame, tw, th, WICBitmapInterpolationModeFant))) {
                source = scaler;
            } else {
                tw = w;
                th = h;
            }
        }
        if (SUCCEEDED(wic->CreateFormatConverter(&converter)) &&
            SUCCEEDED(converter->Initialize(source, GUID_WICPixelFormat32bppPBGRA,
                                            WICBitmapDitherTypeNone, nullptr, 0,
                                            WICBitmapPaletteTypeCustom))) {
            out.pixels.resize(static_cast<size_t>(tw) * th * 4);
            if (SUCCEEDED(converter->CopyPixels(nullptr, tw * 4,
                                                static_cast<UINT>(out.pixels.size()),
                                                out.pixels.data()))) {
                out.w = tw;
                out.h = th;
                ok = true;
                BYTE small[24 * 24 * 4];
                if (SUCCEEDED(wic->CreateBitmapScaler(&tiny)) &&
                    SUCCEEDED(tiny->Initialize(converter, 24, 24, WICBitmapInterpolationModeFant)) &&
                    SUCCEEDED(tiny->CopyPixels(nullptr, 24 * 4, sizeof(small), small))) {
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
    std::wstring shown;                      // the session on screen
    bool hasPinned = false;                  // the user picked a player in the panel
    std::wstring pinned;
    std::vector<std::wstring> pinnedPlaying;  // what played when it was picked
    std::wstring coverKey;                   // the track the cover belongs to
    std::wstring failedKey;                  // a cover that could not be read (not retried)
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
            const std::wstring key =
                st.appId + L"\n" + st.title + L"\n" + st.artist + L"\n" + st.album;
            auto thumbnail = props.Thumbnail();
            if (thumbnail && key != rd.coverKey && key != rd.failedKey && rd.wic) {
                // Read once per track: a new cover is a new coverId for the dock.
                std::vector<BYTE> bytes;
                try {
                    bytes = ReadThumbnail(thumbnail);
                } catch (const winrt::hresult_error& e) {
                    Wh_Log(L"Music: cover not readable (0x%08X)", static_cast<unsigned>(e.code()));
                }
                DecodedCover decoded;
                if (!bytes.empty() && DecodeCover(rd.wic, bytes, decoded)) {
                    rd.coverKey = key;
                    rd.cover = std::make_shared<const std::vector<BYTE>>(std::move(decoded.pixels));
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
        Wh_Log(L"Music: no track details (0x%08X)", static_cast<unsigned>(e.code()));
    }
    bool canSeek = false;
    try {
        auto info = session.GetPlaybackInfo();
        using Status = wmc::GlobalSystemMediaTransportControlsSessionPlaybackStatus;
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
        st.canPlayPause = controls.IsPlayPauseToggleEnabled() || controls.IsPlayEnabled() ||
                          controls.IsPauseEnabled();
        st.canNext = controls.IsNextEnabled();
        st.canPrevious = controls.IsPreviousEnabled();
        canSeek = controls.IsPlaybackPositionEnabled();
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"Music: no playback info (0x%08X)", static_cast<unsigned>(e.code()));
    }
    try {
        auto timeline = session.GetTimelineProperties();
        const int64_t start = timeline.StartTime().count();
        const int64_t end = timeline.EndTime().count();
        const int64_t position = timeline.Position().count();
        const int64_t duration = (end - start) / 10000;
        if (duration > 0) {
            st.durationMs = duration;
            st.positionMs = std::clamp<int64_t>((position - start) / 10000, 0, duration);
            const int64_t now = FileTimeNow();
            const int64_t updated = timeline.LastUpdatedTime().time_since_epoch().count();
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
        Wh_Log(L"Music: cannot list the sessions (0x%08X)", static_cast<unsigned>(e.code()));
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
                std::find(rd.pinnedPlaying.begin(), rd.pinnedPlaying.end(), id) ==
                    rd.pinnedPlaying.end()) {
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
            if (static_cast<int>(i) == index || infos[i].first == infos[index].first) {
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
    if (wnd && PostMessageW(wnd, kWmMusic, 0, reinterpret_cast<LPARAM>(st.get()))) {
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
                    const int64_t start = target.GetTimelineProperties().StartTime().count();
                    target.TryChangePlaybackPositionAsync(start +
                                                          std::max<int64_t>(0, command.positionMs) *
                                                              10000)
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

void WatchSessions(const MediaManager& manager, std::vector<MusicWatch>& watches) {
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
        Wh_Log(L"Music: cannot watch the sessions (0x%08X)", static_cast<unsigned>(e.code()));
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
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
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
                sessionsToken = manager.SessionsChanged([](const auto&, const auto&) {
                    g_musicRewatch = true;
                    SetEvent(g_musicWake);
                });
                currentToken = manager.CurrentSessionChanged(
                    [](const auto&, const auto&) { SetEvent(g_musicWake); });
            } catch (const winrt::hresult_error& e) {
                Wh_Log(L"Music: no session events (0x%08X)", static_cast<unsigned>(e.code()));
            }
            std::vector<MusicWatch> watches;
            WatchSessions(manager, watches);
            PublishMusic(reader, manager);
            Wh_Log(L"Music: watching %zu media session(s)", watches.size());
            HANDLE handles[2] = {g_musicStop, g_musicWake};
            while (WaitForMultipleObjects(2, handles, FALSE, INFINITE) == WAIT_OBJECT_0 + 1) {
                RunMusicCommands(reader, manager);
                // A new track changes its details, timeline and state at once: read once.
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
    g_musicThread = g_musicWake && g_musicStop
                        ? CreateThread(nullptr, 0, MusicThread, nullptr, 0, nullptr)
                        : nullptr;
    if (!g_musicThread) {
        Wh_Log(L"Music: could not start its thread (%lu); the tile stays empty", GetLastError());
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
        }
        CloseHandle(g_musicThread);
        g_musicThread = nullptr;
    }
    // The handles stay open if the thread is still running: it may still use them.
    if (g_musicWake && !g_musicThread) {
        CloseHandle(g_musicWake);
        g_musicWake = nullptr;
    }
    if (g_musicStop && !g_musicThread) {
        CloseHandle(g_musicStop);
        g_musicStop = nullptr;
    }
}

// ---- Panels (one at a time, above its tile; closes when something else comes to the front) ----

enum class PanelKind { None, Clock, Music, Controls };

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
D2D1_RECT_F g_seekTrack{};  // where the seek bar's thumb travels (window coordinates)
std::vector<PanelHitRect> g_panelHits;

void AddHit(const D2D1_RECT_F& rect, int id) {
    g_panelHits.push_back({rect, id});
}

int PanelHitAt(int x, int y) {
    for (const PanelHitRect& hit : g_panelHits) {
        if (x >= hit.rect.left && x < hit.rect.right && y >= hit.rect.top && y < hit.rect.bottom) {
            return hit.id;
        }
    }
    return kHitNone;
}

// Header of every card: icon in a soft accent square, title, subtitle. Returns its height.
float PaintHeader(bool draw, float left, float top, float width, IconId icon,
                  const std::wstring& title, const std::wstring& subtitle) {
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
        if (g_panel == PanelKind::Music) AlbumColour(&accent, true);
        const float iconTop = std::round(y + (row - box) / 2);
        const float iconLeft = std::round(left + 16 * s);
        FillRounded(D2D1::RectF(iconLeft, iconTop, iconLeft + box, iconTop + box), 8 * s,
                    Alpha(accent, 0.15f));
        DrawGlyph(icon, D2D1::Point2F(iconLeft + box / 2, iconTop + box / 2), 15 * s, accent);
        const float textTop = y + (row - titleLine - subLine) / 2;
        PaintText(t, textLeft, InLine(textTop, titleLine, t), kFg);
        if (!subtitle.empty()) {
            PaintText(sub, textLeft, InLine(textTop + titleLine, subLine, sub), kDim);
        }
    }
    return 14 * s + row + 10 * s;
}

// The clock's card: time with seconds, date, week and day of the year, the month.
float PaintClockPanel(bool draw, float left, float top, float width) {
    const float s = Geo().scale;
    const D2D1_COLOR_F accent = AccentColour();
    float y = top + PaintHeader(draw, left, top, width, kIconCalendar,
                                Tr(L"Day Clock", L"Relógio"), DateText(g_now, DATE_LONGDATE));
    const float x0 = left + 16 * s;
    const float innerW = width - 32 * s;

    // 14:05:09 - the seconds smaller and dimmer, on the same baseline.
    std::wstring period;
    Text main, seconds, ampm;
    MakeText(main, HourMinute(g_now, &period), 34 * s, 600, 0, kTabular);
    MakeText(seconds, L":" + TwoDigits(g_now.wSecond), 18 * s, 600, 0, kTabular);
    if (!period.empty()) {
        MakeText(ampm, period, 14 * s, 600, 0);
    }
    if (draw) {
        const float mainY = InLine(y, 34 * s, main);
        const float baseline = mainY + main.baseline;
        float x = x0;
        PaintText(main, x, mainY, kFg);
        x += main.width + 4 * s;
        PaintText(seconds, x, baseline - seconds.baseline, kDim);
        x += seconds.width + 4 * s;
        if (!period.empty()) {
            PaintText(ampm, x, baseline - ampm.baseline, kDim);
        }
    }
    y += 34 * s + 4 * s;
    WCHAR week[64];
    swprintf_s(week, Tr(L"Week %d · Day %d", L"Semana %d · Dia %d"), IsoWeek(g_now),
               DayOfYear(g_now));
    Text weekText;
    MakeText(weekText, week, 12 * s, 400, innerW);
    if (draw) {
        PaintText(weekText, x0, InLine(y, 18 * s, weekText), kDim);
    }
    y += 18 * s + 12 * s;

    // The month: Monday first, today marked, arrows move between months.
    int year = g_now.wYear;
    int month = g_now.wMonth - 1 + g_monthOffset;  // 0-based, may run over
    year += month >= 0 ? month / 12 : -((11 - month) / 12);
    month = ((month % 12) + 12) % 12 + 1;
    const int lead = (WeekdayOf(year, month, 1) + 6) % 7;
    const int days = DaysInMonth(year, month);
    const int rows = (lead + days + 6) / 7;
    const bool thisMonth = year == g_now.wYear && month == g_now.wMonth;
    const float pad = 10 * s;
    const float button = 28 * s;
    const float cell = 28 * s;
    const float rowGap = 2 * s;
    const float weekdayRow = 20 * s;
    const float boxH = pad + button + 6 * s + weekdayRow + rows * (cell + rowGap) + pad;
    const D2D1_RECT_F box = D2D1::RectF(x0, y, x0 + innerW, y + boxH);
    const D2D1_RECT_F prev = D2D1::RectF(box.left + pad, y + pad, box.left + pad + button,
                                         y + pad + button);
    const D2D1_RECT_F next = D2D1::RectF(box.right - pad - button, y + pad, box.right - pad,
                                         y + pad + button);
    const D2D1_RECT_F label = D2D1::RectF(prev.right + 4 * s, prev.top, next.left - 4 * s,
                                          prev.bottom);
    AddHit(prev, kHitPrevMonth);
    AddHit(next, kHitNextMonth);
    AddHit(label, kHitMonthLabel);
    if (draw) {
        FillRounded(box, 12 * s, kInput);
        for (const auto& [rect, id, glyph] :
             {std::tuple{prev, static_cast<int>(kHitPrevMonth), kIconChevronLeft},
              std::tuple{next, static_cast<int>(kHitNextMonth), kIconChevronRight}}) {
            const bool hover = g_panelHover == id;
            if (hover) {
                FillRounded(rect, 8 * s, kHoverFill);
            }
            DrawGlyph(glyph, D2D1::Point2F((rect.left + rect.right) / 2, (rect.top + rect.bottom) / 2),
                      16 * s, hover ? kFg : kDim);
        }
        SYSTEMTIME first{};
        first.wYear = static_cast<WORD>(year);
        first.wMonth = static_cast<WORD>(month);
        first.wDay = 1;
        Text monthText;
        MakeText(monthText, DateText(first, DATE_YEARMONTH), 13 * s, 500, label.right - label.left);
        PaintText(monthText, std::round((label.left + label.right - monthText.width) / 2),
                  InLine(label.top, button, monthText), kFg);

        const float colW = (innerW - 2 * pad) / 7;
        float rowTop = y + pad + button + 6 * s;
        for (int i = 0; i < 7; ++i) {
            Text d;
            MakeText(d, LocaleText(LOCALE_SSHORTESTDAYNAME1 + i), 10.5f * s, 400, colW);
            const float cx = box.left + pad + colW * i + colW / 2;
            PaintText(d, std::round(cx - d.width / 2), InLine(rowTop, weekdayRow - 4 * s, d),
                      kFaint);
        }
        rowTop += weekdayRow + rowGap;
        for (int day = 1; day <= days; ++day) {
            const int index = lead + day - 1;
            const float cx = box.left + pad + colW * (index % 7) + colW / 2;
            const float cy = rowTop + (index / 7) * (cell + rowGap) + cell / 2;
            const bool today = thisMonth && day == g_now.wDay;
            if (today) {
                g_brush->SetColor(accent);
                g_rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), 12 * s, 12 * s), g_brush);
            }
            Text d;
            MakeText(d, std::to_wstring(day), 11.5f * s, today ? 600 : 400, 0, kTabular);
            PaintText(d, std::round(cx - d.width / 2), InLine(cy - 12 * s, 24 * s, d),
                      today ? kOnAccent : kFg);
        }
    }
    y += boxH + 14 * s;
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
            DrawGlyph(kIconMusic, D2D1::Point2F(cx, y + 11 * s), 22 * s, kFaint);
        }
        y += 22 * s + 4 * s + 6 * s;
        Text title, message;
        MakeText(title,
                 g_music.known ? Tr(L"No media playing", L"Nada a tocar")
                               : Tr(L"Searching for media apps…", L"À procura de apps de música…"),
                 13 * s, 500, innerW);
        MakeText(message,
                 Tr(L"When an app shows playback controls in the Windows media flyout, its track "
                    L"appears here. Start something to see it.",
                    L"Quando uma app mostra controlos no painel de multimédia do Windows, a "
                    L"música aparece aqui. Põe algo a tocar para a veres."),
                 12 * s, 400, std::fmin(innerW, 260 * s), kWrap | kCentered);
        if (draw) {
            PaintText(title, std::round(cx - title.width / 2), InLine(y, 19.5f * s, title), kFg);
        }
        y += 19.5f * s + 6 * s;
        if (draw) {
            PaintText(message, std::round(cx - std::fmin(innerW, 260 * s) / 2), y, kDim);
        }
        y += message.height + 24 * s + 14 * s;
        return y - top;
    }

    // Cover with a soft shadow, and the player's logo in its corner.
    y += 4 * s;
    const float coverPx = std::round(196 * s);
    const float coverLeft = std::round(cx - coverPx / 2);
    const D2D1_RECT_F cover = D2D1::RectF(coverLeft, std::round(y), coverLeft + coverPx,
                                          std::round(y) + coverPx);
    if (draw) {
        for (int i = 0; i < 6; ++i) {
            const float grow = (i + 1) * 3 * s;
            FillRounded(D2D1::RectF(cover.left - grow * 0.5f, cover.top + 6 * s - grow * 0.3f,
                                    cover.right + grow * 0.5f, cover.bottom + 6 * s + grow * 0.7f),
                        18 * s + grow, Rgba(0, 0, 0, 0.07f * (1 - i / 6.0f)));
        }
        DrawCover(cover, 18 * s, true);
        if (g_music.cover) {
            const float badge = 28 * s;
            const D2D1_POINT_2F c =
                D2D1::Point2F(cover.right - 8 * s - badge / 2, cover.bottom - 8 * s - badge / 2);
            const int iconPx = static_cast<int>(std::lround(15 * s));
            if (ID2D1Bitmap* icon = IconFor(player, iconPx)) {
                g_brush->SetColor(Rgba(0, 0, 0, 0.45f));
                g_rt->FillEllipse(D2D1::Ellipse(c, badge / 2, badge / 2), g_brush);
                const float x = std::round(c.x - iconPx / 2.0f);
                const float iy = std::round(c.y - iconPx / 2.0f);
                g_rt->DrawBitmap(icon, D2D1::RectF(x, iy, x + iconPx, iy + iconPx), 1.0f,
                                 D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            }
        }
    }
    y += coverPx + 12 * s;

    // Title with the equaliser, then artist · album.
    const float eqH = 12 * s;
    const float eqW = EqualizerWidth(eqH);
    Text title, artist;
    MakeText(title, !g_music.title.empty() ? g_music.title : Tr(L"Unknown title", L"Sem título"),
             15 * s, 600, std::fmax(1.0f, innerW - eqW - 8 * s));
    std::wstring line = !g_music.artist.empty() ? g_music.artist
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
        DrawEqualizer(x, std::round(y + lineH / 2 + eqH / 2), eqH, MusicPlaying(), accent);
        PaintText(title, x + eqW + 8 * s, InLine(y, lineH, title), kFg);
        PaintText(artist, std::round(cx - artist.width / 2), InLine(y + lineH, 18.75f * s, artist),
                  kDim);
    }
    y += 22.5f * s + 18.75f * s;

    // Seek bar: drag it (or click) to jump; the times under it.
    if (g_music.durationMs > 0) {
        y += 10 * s;
        const float sliderH = 22 * s;
        const float thumb = 18 * s;
        const D2D1_RECT_F slider = D2D1::RectF(x0, y, x0 + innerW, y + sliderH);
        g_seekTrack = D2D1::RectF(x0 + thumb / 2, y, x0 + innerW - thumb / 2, y + sliderH);
        if (g_music.canSeek) {
            AddHit(slider, kHitSeek);
        }
        const int64_t position =
            g_seeking ? static_cast<int64_t>(g_seekFrac * g_music.durationMs) : MusicPositionMs();
        const float frac = static_cast<float>(position) / g_music.durationMs;
        if (draw) {
            const float opacity = g_music.canSeek ? 1.0f : 0.7f;
            const float trackH = 5 * s;
            const float cy = y + sliderH / 2;
            const D2D1_RECT_F bar = D2D1::RectF(x0, cy - trackH / 2, x0 + innerW, cy + trackH / 2);
            const float thumbX = g_seekTrack.left + (g_seekTrack.right - g_seekTrack.left) * frac;
            FillRounded(bar, trackH / 2, Alpha(kTrack, opacity));
            FillRounded(D2D1::RectF(bar.left, bar.top, thumbX, bar.bottom), trackH / 2,
                        Alpha(accent, opacity));
            g_brush->SetColor(Rgba(0, 0, 0, 0.18f * opacity));
            g_rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(thumbX, cy + 1.5f * s), thumb / 2 + s,
                                            thumb / 2 + s),
                              g_brush);
            g_brush->SetColor(Rgba(255, 255, 255, opacity));
            g_rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(thumbX, cy), thumb / 2, thumb / 2),
                              g_brush);
        }
        y += sliderH - 2 * s;
        Text elapsed, left2;
        MakeText(elapsed, Duration(position), 11 * s, 400, 0, kTabular);
        MakeText(left2, L"-" + Duration(g_music.durationMs - position), 11 * s, 400, 0, kTabular);
        if (draw) {
            PaintText(elapsed, x0, InLine(y, 16.5f * s, elapsed), kFaint);
            PaintText(left2, x0 + innerW - left2.width, InLine(y, 16.5f * s, left2), kFaint);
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
            {kHitPlay, big, g_music.canPlayPause, MusicPlaying() ? kIconPause : kIconPlay},
            {kHitNext, small, g_music.canNext, kIconNext},
        };
        for (const Button& b : buttons) {
            const D2D1_RECT_F rect =
                D2D1::RectF(x, y + (rowH - b.size) / 2, x + b.size, y + (rowH + b.size) / 2);
            if (b.enabled) {
                AddHit(rect, b.id);
            }
            if (draw) {
                const D2D1_POINT_2F c =
                    D2D1::Point2F((rect.left + rect.right) / 2, (rect.top + rect.bottom) / 2);
                const bool hover = b.enabled && g_panelHover == b.id;
                if (b.id == kHitPlay) {
                    D2D1_COLOR_F fill = accent;
                    if (hover) {
                        fill = Mix(Rgba(255, 255, 255), accent, 0.1f);
                    }
                    g_brush->SetColor(Alpha(fill, b.enabled ? 1.0f : 0.4f));
                    g_rt->FillEllipse(D2D1::Ellipse(c, b.size / 2, b.size / 2), g_brush);
                    // The triangle's weight sits left of its box: nudge it.
                    const float nudge = b.glyph == kIconPlay ? s : 0;
                    DrawGlyph(b.glyph, D2D1::Point2F(c.x + nudge, c.y), 22 * s,
                              Alpha(kOnAccent, b.enabled ? 1.0f : 0.4f));
                } else {
                    if (hover) {
                        g_brush->SetColor(kHoverFill);
                        g_rt->FillEllipse(D2D1::Ellipse(c, b.size / 2, b.size / 2), g_brush);
                    }
                    DrawGlyph(b.glyph, c, 20 * s, Alpha(kFg, b.enabled ? 1.0f : 0.3f));
                }
            }
            x += b.size + gap;
        }
        y += rowH + 12 * s;
    }

    // Other players: click one to show it instead.
    if (!g_music.others.empty()) {
        Text heading;
        MakeText(heading, Upper(Tr(L"Other players", L"Outros players")), 11 * s, 500, innerW);
        if (draw) {
            PaintText(heading, x0 + 4 * s, InLine(y, 16.5f * s, heading), kFaint);
        }
        y += 16.5f * s + 6 * s;
        const float rowH = 48 * s;
        const float boxH = 8 * s + rowH * g_music.others.size();
        if (draw) {
            FillRounded(D2D1::RectF(x0, y, x0 + innerW, y + boxH), 12 * s, kInput);
        }
        float rowTop = y + 4 * s;
        for (size_t i = 0; i < g_music.others.size(); ++i) {
            const OtherPlayer& other = g_music.others[i];
            const D2D1_RECT_F row =
                D2D1::RectF(x0 + 6 * s, rowTop, x0 + innerW - 6 * s, rowTop + rowH);
            const int id = kHitOther + static_cast<int>(i);
            AddHit(row, id);
            if (draw) {
                if (g_panelHover == id) {
                    FillRounded(row, 8 * s, kHoverFill);
                }
                const DockApp app = PlayerApp(other.appId);
                const float iconPx = std::round(16 * s);
                const float ix = row.left + 8 * s;
                const float iy = std::round((row.top + row.bottom - iconPx) / 2);
                if (ID2D1Bitmap* icon = IconFor(app, static_cast<int>(iconPx))) {
                    g_rt->DrawBitmap(icon, D2D1::RectF(ix, iy, ix + iconPx, iy + iconPx), 1.0f,
                                     D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
                } else {
                    DrawGlyph(kIconMusic, D2D1::Point2F(ix + iconPx / 2, iy + iconPx / 2), iconPx,
                              kDim);
                }
                // Right side: a moving equaliser while it plays, else "Show".
                float rightW;
                Text show;
                if (other.playing) {
                    rightW = EqualizerWidth(10 * s);
                    DrawEqualizer(row.right - 8 * s - rightW,
                                  std::round((row.top + row.bottom) / 2 + 5 * s), 10 * s, true,
                                  accent);
                } else {
                    MakeText(show, Tr(L"Show", L"Mostrar"), 12 * s, 400, 0);
                    rightW = show.width;
                    PaintText(show, row.right - 8 * s - show.width,
                              InLine(row.top, rowH, show), kDim);
                }
                const float textLeft = ix + iconPx + 10 * s;
                const float textW = std::fmax(1.0f, row.right - 8 * s - rightW - 10 * s - textLeft);
                Text name, sub;
                MakeText(name, app.name, 13 * s, 400, textW);
                MakeText(sub,
                         !other.title.empty() ? other.title
                         : other.playing      ? Tr(L"Playing", L"A tocar")
                                              : Tr(L"Paused", L"Em pausa"),
                         11.5f * s, 400, textW);
                const float block = 19.5f * s + 17.25f * s;
                const float textTop = (row.top + row.bottom - block) / 2;
                PaintText(name, textLeft, InLine(textTop, 19.5f * s, name), kFg);
                PaintText(sub, textLeft, InLine(textTop + 19.5f * s, 17.25f * s, sub), kDim);
            }
            rowTop += rowH;
        }
        y += boxH + 12 * s;
    }
    y += 14 * s - 12 * s;  // the card's bottom padding, after the last block's own margin
    return y - top;
}

// Device queries run in an MTA. Only the dock thread changes the model shown by Direct2D.
namespace radios = winrt::Windows::Devices::Radios;
namespace alerts = winrt::Windows::UI::Notifications;
using Listener = alerts::Management::UserNotificationListener;
using Access = alerts::Management::UserNotificationListenerAccessStatus;
using String = std::wstring;
enum class Page { Home, Wifi, Bluetooth, Outputs, Power, Notices, Tray, Editor };
Page g_page = Page::Home;
constexpr int EditorButton=5;
constexpr UINT kWmWork=WM_APP+14, kWmAlerts=WM_APP+15;
struct Entry {
    String name, detail, key;
    bool active=false;
    UINT id=0;
    GUID adapter{};
    GUID icon{};          // tray: the icon's GUID, or GUID_NULL with owner + uid
    HWND owner=nullptr;
    UINT uid=0;
    int64_t created=0;
    std::vector<BYTE> pixels;
    int signal=0;         // Wi-Fi: 0-100
};
struct Model {
    std::vector<Entry> rows;
    String info;
    int wifi=-1, bluetooth=-1, brightness=-1;
    bool consent=false,noticesReady=false,external=false;
    int quiet=-1;
};
Model g_model;
unsigned g_epoch=0;
int g_offset=0;
bool g_pending=false;
bool g_dragLight=false;
D2D1_RECT_F g_lightTrack{};
void RedrawPanel();
void ClosePanel();
void OpenPanel(PanelKind);
void Relayout(PCWSTR);
void ApplySettings(bool keepPanel=false);
void LaunchApp(const DockApp&);
using Task=std::function<void()>;
std::mutex g_jobsLock;
std::condition_variable g_ready;
std::deque<Task> g_jobs,g_results;
bool g_exitWorker=false;
HANDLE g_worker=nullptr;
void ReturnResult(Task result) {
    std::lock_guard lock(g_jobsLock);
    if (g_exitWorker) return;
    g_results.push_back(std::move(result));
    if (!PostMessageW(g_wnd.load(),kWmWork,0,0)) g_results.pop_back();
}
void RunResults() {
    std::deque<Task> batch;
    { std::lock_guard lock(g_jobsLock); batch.swap(g_results); }
    for (auto& f:batch) f();
}
DWORD WINAPI DeviceWorker(void*) {
    HRESULT hr=RoInitialize(RO_INIT_MULTITHREADED);
    if (FAILED(hr)) Wh_Log(L"Device worker COM: 0x%08lX",hr);
    for (;;) {
        Task f;
        {
            std::unique_lock lock(g_jobsLock);
            g_ready.wait(lock,[]{return g_exitWorker || !g_jobs.empty();});
            if (g_exitWorker) break;
            f=std::move(g_jobs.front());
            g_jobs.pop_front();
        }
        try { f(); } catch (...) { Wh_Log(L"Device task failed"); }
    }
    if (SUCCEEDED(hr)) RoUninitialize();
    return 0;
}
bool Enqueue(Task task) {
    std::lock_guard lock(g_jobsLock);
    if (g_exitWorker) return false;
    if (!g_worker) g_worker=CreateThread(nullptr,0,DeviceWorker,nullptr,0,nullptr);
    if (!g_worker) return false;
    g_jobs.push_back(std::move(task));
    g_ready.notify_one();
    return true;
}
void StopWorker() {
    { std::lock_guard lock(g_jobsLock); g_exitWorker=true; g_jobs.clear(); g_results.clear(); }
    g_ready.notify_one();
    if (g_worker) {
        if (WaitForSingleObject(g_worker,2500)!=WAIT_OBJECT_0) Wh_Log(L"Device worker still finishing");
        CloseHandle(g_worker);
        g_worker=nullptr;
    }
}

// Change the default playback device, leaving the communications role alone.
struct AudioPolicy : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetMixFormat()=0;
    virtual HRESULT STDMETHODCALLTYPE GetDeviceFormat()=0;
    virtual HRESULT STDMETHODCALLTYPE ResetDeviceFormat()=0;
    virtual HRESULT STDMETHODCALLTYPE SetDeviceFormat()=0;
    virtual HRESULT STDMETHODCALLTYPE GetProcessingPeriod()=0;
    virtual HRESULT STDMETHODCALLTYPE SetProcessingPeriod()=0;
    virtual HRESULT STDMETHODCALLTYPE GetShareMode()=0;
    virtual HRESULT STDMETHODCALLTYPE SetShareMode()=0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyValue()=0;
    virtual HRESULT STDMETHODCALLTYPE SetPropertyValue()=0;
    virtual HRESULT STDMETHODCALLTYPE SetDefaultEndpoint(PCWSTR,ERole)=0;
};
String DeviceKey(IMMDevice* device) {
    LPWSTR raw=nullptr;
    if (!device || FAILED(device->GetId(&raw)) || !raw) return {};
    String key=raw;
    CoTaskMemFree(raw);
    return key;
}
void Outputs(Model& m, const String& requested) {
    winrt::com_ptr<IMMDeviceEnumerator> devices;
    winrt::check_hresult(CoCreateInstance(__uuidof(MMDeviceEnumerator),nullptr,CLSCTX_INPROC_SERVER,
        __uuidof(IMMDeviceEnumerator),devices.put_void()));
    auto current=[&](ERole role) {
        winrt::com_ptr<IMMDevice> dev;
        devices->GetDefaultAudioEndpoint(eRender,role,dev.put());
        return DeviceKey(dev.get());
    };
    if (!requested.empty()) {
        constexpr GUID cls={0x870af99c,0x171d,0x4f9e,{0xaf,0x0d,0xe6,0x3d,0xf4,0x0c,0x2b,0xc9}};
        constexpr GUID iid={0xf8679f50,0x850a,0x41cf,{0x9c,0x72,0x43,0x0f,0x29,0x02,0x90,0xc8}};
        winrt::com_ptr<AudioPolicy> policy;
        auto oldMedia=current(eMultimedia), oldConsole=current(eConsole);
        if (FAILED(CoCreateInstance(cls,nullptr,CLSCTX_ALL,iid,policy.put_void())) ||
            FAILED(policy->SetDefaultEndpoint(requested.c_str(),eMultimedia)) ||
            FAILED(policy->SetDefaultEndpoint(requested.c_str(),eConsole)) ||
            current(eMultimedia)!=requested || current(eConsole)!=requested) {
            if (policy && !oldMedia.empty() && current(eMultimedia)==requested)
                policy->SetDefaultEndpoint(oldMedia.c_str(),eMultimedia);
            if (policy && !oldConsole.empty() && current(eConsole)==requested)
                policy->SetDefaultEndpoint(oldConsole.c_str(),eConsole);
            m.info=Tr(L"Output change failed",L"Não foi possível mudar a saída");
        }
    }
    auto selected=current(eMultimedia);
    winrt::com_ptr<IMMDeviceCollection> all;
    winrt::check_hresult(devices->EnumAudioEndpoints(eRender,DEVICE_STATE_ACTIVE,all.put()));
    UINT count=0;
    winrt::check_hresult(all->GetCount(&count));
    for (UINT i=0;i<count;++i) {
        winrt::com_ptr<IMMDevice> d;
        if (FAILED(all->Item(i,d.put()))) continue;
        auto key=DeviceKey(d.get());
        if (key.empty()) continue;
        String name=Tr(L"Output ",L"Saída ")+std::to_wstring(i+1);
        winrt::com_ptr<IPropertyStore> props;
        PROPVARIANT v{};
        constexpr PROPERTYKEY friendly={{0xa45c254e,0xdf1c,0x4efd,{0x80,0x20,0x67,0xd1,0x46,0xa8,0x50,0xe0}},14};
        if (SUCCEEDED(d->OpenPropertyStore(STGM_READ,props.put())) &&
            SUCCEEDED(props->GetValue(friendly,&v)) && v.vt==VT_LPWSTR && v.pwszVal) name=v.pwszVal;
        PropVariantClear(&v);
        m.rows.push_back({name,key==selected?Tr(L"Default",L"Predefinida"):L"",key,key==selected});
    }
    std::stable_sort(m.rows.begin(),m.rows.end(),[](auto& a,auto& b){return a.active>b.active;});
}

struct AutoBstr {
    BSTR b;
    explicit AutoBstr(PCWSTR s):b(SysAllocString(s)) {}
    ~AutoBstr(){SysFreeString(b);}
    operator BSTR() const{return b;}
};
// The laptop panel's brightness through the active power plan, like the Settings slider:
// Windows then changes the panel without showing its own brightness indicator. Only the
// value for the current power source (mains or battery) is written. False if it fails.
bool SchemeLight(int value) {
    static constexpr GUID kVideoGroup={0x7516b95f,0xf776,0x4464,{0x8c,0x53,0x06,0x16,0x7f,0x40,0xcc,0x99}};
    static constexpr GUID kVideoLevel={0xaded5e82,0xb909,0x4619,{0x99,0x49,0xf5,0xd7,0x1d,0xac,0x0b,0xcb}};
    GUID* scheme=nullptr;
    if (PowerGetActiveScheme(nullptr,&scheme)!=ERROR_SUCCESS || !scheme) return false;
    SYSTEM_POWER_STATUS power{};
    const bool battery=GetSystemPowerStatus(&power) && power.ACLineStatus==0;
    DWORD err=battery ? PowerWriteDCValueIndex(nullptr,scheme,&kVideoGroup,&kVideoLevel,DWORD(value)) :
                        PowerWriteACValueIndex(nullptr,scheme,&kVideoGroup,&kVideoLevel,DWORD(value));
    if (err==ERROR_SUCCESS) err=PowerSetActiveScheme(nullptr,scheme);
    LocalFree(scheme);
    if (err!=ERROR_SUCCESS) Wh_Log(L"Controls: brightness through the power plan failed (%lu)",err);
    return err==ERROR_SUCCESS;
}
// Use the laptop panel if present. A write never silently switches to another display.
int LaptopLight(int value) {
    winrt::com_ptr<IWbemLocator> locator;
    winrt::com_ptr<IWbemServices> svc;
    if (FAILED(CoCreateInstance(CLSID_WbemLocator,nullptr,CLSCTX_INPROC_SERVER,IID_IWbemLocator,locator.put_void())) ||
        FAILED(locator->ConnectServer(AutoBstr(L"ROOT\\WMI"),nullptr,nullptr,nullptr,0,nullptr,nullptr,svc.put())) ||
        FAILED(CoSetProxyBlanket(svc.get(),RPC_C_AUTHN_WINNT,RPC_C_AUTHZ_NONE,nullptr,
            RPC_C_AUTHN_LEVEL_CALL,RPC_C_IMP_LEVEL_IMPERSONATE,nullptr,EOAC_NONE))) return -1;
    winrt::com_ptr<IEnumWbemClassObject> items;
    PCWSTR q=value<0 ? L"SELECT * FROM WmiMonitorBrightness WHERE Active=TRUE" :
                       L"SELECT * FROM WmiMonitorBrightnessMethods WHERE Active=TRUE";
    if (FAILED(svc->ExecQuery(AutoBstr(L"WQL"),AutoBstr(q),WBEM_FLAG_FORWARD_ONLY|WBEM_FLAG_RETURN_IMMEDIATELY,
        nullptr,items.put()))) return -1;
    winrt::com_ptr<IWbemClassObject> obj;
    ULONG n=0;
    if (FAILED(items->Next(1500,1,obj.put(),&n)) || !n) return -1;
    VARIANT v{};
    if (value<0) {
        if (FAILED(obj->Get(L"CurrentBrightness",0,&v,nullptr,nullptr))) return -1;
        int result=v.vt==VT_UI1?v.bVal:v.vt==VT_I4?v.lVal:-1;
        VariantClear(&v);
        return result;
    }
    // A panel WMI knows: change it the quiet way first (see SchemeLight).
    if (SchemeLight(value)) return value;
    winrt::com_ptr<IWbemClassObject> cls,method,args;
    if (FAILED(svc->GetObject(AutoBstr(L"WmiMonitorBrightnessMethods"),0,nullptr,cls.put(),nullptr)) ||
        FAILED(cls->GetMethod(L"WmiSetBrightness",0,method.put(),nullptr)) || !method ||
        FAILED(method->SpawnInstance(0,args.put()))) return -1;
    v.vt=VT_I4; v.lVal=0;
    if (FAILED(args->Put(L"Timeout",0,&v,0))) return -1;
    v.vt=VT_UI1; v.bVal=static_cast<BYTE>(value);
    if (FAILED(args->Put(L"Brightness",0,&v,0))) return -1;
    v={};
    if (FAILED(obj->Get(L"__PATH",0,&v,nullptr,nullptr))) return -1;
    winrt::com_ptr<IWbemClassObject> result;
    HRESULT hr=v.vt==VT_BSTR ? svc->ExecMethod(v.bstrVal,AutoBstr(L"WmiSetBrightness"),0,
        nullptr,args.get(),result.put(),nullptr) : E_FAIL;
    VariantClear(&v);
    if (FAILED(hr) || !result) return -1;
    // WmiSetBrightness has no return value on most panels: only a reported non-zero code fails.
    VARIANT code{};
    hr=result->Get(L"ReturnValue",0,&code,nullptr,nullptr);
    bool ok=FAILED(hr) || code.vt!=VT_I4 || code.lVal==0;
    VariantClear(&code);
    return ok ? value : -1;
}

int ExternalLight(HMONITOR monitor,int value) {
    DWORD count=0;
    if (!monitor || !GetNumberOfPhysicalMonitorsFromHMONITOR(monitor,&count) || !count || count>16) return -1;
    std::vector<PHYSICAL_MONITOR> screens(count);
    if (!GetPhysicalMonitorsFromHMONITOR(monitor,count,screens.data())) return -1;
    int result=-1;
    for (auto& screen:screens) {
        DWORD now=0,limit=0;
        if (GetVCPFeatureAndVCPFeatureReply(screen.hPhysicalMonitor,0x10,nullptr,&now,&limit) && limit) {
            if (value<0) result=int(std::lround(100.0*now/limit));
            else if (SetVCPFeature(screen.hPhysicalMonitor,0x10,DWORD(std::lround(value*.01*limit))))
                result=value;
            break;
        }
    }
    DestroyPhysicalMonitors(count,screens.data());
    return result;
}
// Wi-Fi through the WLAN API: a 32-bit process (Windhawk 1.7.3) does not get the Wi-Fi radio from
// Radio::GetRadiosAsync, only the Bluetooth one.
void ReadWifi(Model& m, bool change, bool enable) {
    HANDLE handle=nullptr;
    DWORD version=0;
    if (WlanOpenHandle(2,nullptr,&version,&handle)) return;  // no Wi-Fi service on this PC
    std::unique_ptr<void,void(*)(void*)> closeHandle(handle,[](void* h){WlanCloseHandle(h,nullptr);});
    WLAN_INTERFACE_INFO_LIST* cards=nullptr;
    if (WlanEnumInterfaces(handle,nullptr,&cards)) return;
    std::unique_ptr<void,void(*)(void*)> freeCards(cards,[](void* p){WlanFreeMemory(p);});
    for (DWORD i=0;i<cards->dwNumberOfItems;++i) {
        const GUID& id=cards->InterfaceInfo[i].InterfaceGuid;
        DWORD size=0;
        WLAN_RADIO_STATE* radio=nullptr;
        if (WlanQueryInterface(handle,&id,wlan_intf_opcode_radio_state,nullptr,&size,
                               reinterpret_cast<void**>(&radio),nullptr)) continue;
        std::unique_ptr<void,void(*)(void*)> freeRadio(radio,[](void* p){WlanFreeMemory(p);});
        bool on=false;
        for (DWORD k=0;k<std::min<DWORD>(radio->dwNumberOfPhys,WLAN_MAX_PHY_INDEX);++k) {
            WLAN_PHY_RADIO_STATE phy=radio->PhyRadioState[k];
            if (change) {
                phy.dot11SoftwareRadioState=enable?dot11_radio_state_on:dot11_radio_state_off;
                if (DWORD error=WlanSetInterface(handle,&id,wlan_intf_opcode_radio_state,sizeof(phy),&phy,nullptr)) {
                    Wh_Log(L"Controls: Wi-Fi radio change failed (%lu)",error);
                    m.info=Tr(L"Windows did not change Wi-Fi",L"O Windows não alterou o Wi-Fi");
                    phy=radio->PhyRadioState[k];
                }
            }
            on|=phy.dot11SoftwareRadioState==dot11_radio_state_on && phy.dot11HardwareRadioState==dot11_radio_state_on;
        }
        m.wifi=std::max(m.wifi,int(on));
    }
}
void ReadRadios(Model& m, int change=-1, bool enable=false) {
    ReadWifi(m,change==0,enable);
    using namespace radios;
    for (auto r:Radio::GetRadiosAsync().get()) {
        auto type=r.Kind();
        if (type!=RadioKind::Bluetooth) continue;
        if (change==1 && r.SetStateAsync(enable?RadioState::On:RadioState::Off).get()!=RadioAccessStatus::Allowed)
            m.info=Tr(L"Radio access denied",L"Sem permissão para alterar o rádio");
        m.bluetooth=std::max(m.bluetooth,int(r.State()==RadioState::On));
    }
}
void BluetoothList(Model& m) {
    namespace bt=winrt::Windows::Devices::Bluetooth;
    namespace en=winrt::Windows::Devices::Enumeration;
    auto props=winrt::single_threaded_vector<winrt::hstring>({L"System.Devices.Aep.IsConnected"});
    for (auto selector:{bt::BluetoothDevice::GetDeviceSelectorFromPairingState(true),
                        bt::BluetoothLEDevice::GetDeviceSelectorFromPairingState(true)}) {
        auto found=en::DeviceInformation::FindAllAsync(selector,props,en::DeviceInformationKind::AssociationEndpoint).get();
        for (auto device:found) {
            String name=device.Name().c_str();
            if (name.empty()) continue;
            bool on=winrt::unbox_value_or<bool>(device.Properties().TryLookup(L"System.Devices.Aep.IsConnected"),false);
            auto it=std::find_if(m.rows.begin(),m.rows.end(),[&](auto& e){return e.name==name;});
            Entry row{name,L"",device.Id().c_str(),on};
            if (it==m.rows.end()) m.rows.push_back(row);
            else if (on) *it=row;
        }
    }
    std::stable_sort(m.rows.begin(),m.rows.end(),[](auto& a,auto& b){return a.active>b.active;});
}
void Networks(Model& m,const Entry& action) {
    struct Session {
        HANDLE handle=nullptr;
        WLAN_INTERFACE_INFO_LIST* cards=nullptr;
        ~Session(){ if (cards) WlanFreeMemory(cards); if (handle) WlanCloseHandle(handle,nullptr); }
    } s;
    DWORD version=0;
    winrt::check_win32(WlanOpenHandle(2,nullptr,&version,&s.handle));
    winrt::check_win32(WlanEnumInterfaces(s.handle,nullptr,&s.cards));
    for (DWORD i=0;i<s.cards->dwNumberOfItems;++i) {
        auto id=s.cards->InterfaceInfo[i].InterfaceGuid;
        if (action.id && IsEqualGUID(action.adapter,id)) {
            if (action.active) winrt::check_win32(WlanDisconnect(s.handle,&id,nullptr));
            else if (!action.key.empty()) {
                WLAN_CONNECTION_PARAMETERS p{};
                p.wlanConnectionMode=wlan_connection_mode_profile;
                p.strProfile=action.key.c_str();
                p.dot11BssType=dot11_BSS_type_infrastructure;
                winrt::check_win32(WlanConnect(s.handle,&id,&p,nullptr));
            }
            m.info=Tr(L"Updating connection…",L"A atualizar ligação…");
        }
        WLAN_AVAILABLE_NETWORK_LIST* list=nullptr;
        auto err=WlanGetAvailableNetworkList(s.handle,&id,0,nullptr,&list);
        if (err==ERROR_ACCESS_DENIED) {
            m.info=Tr(L"Location permission required",L"A lista requer acesso à localização");
            continue;
        }
        if (err) continue;
        std::unique_ptr<WLAN_AVAILABLE_NETWORK_LIST,decltype(&WlanFreeMemory)> hold(list,WlanFreeMemory);
        for (DWORD n=0;n<list->dwNumberOfItems;++n) {
            auto& net=list->Network[n];
            auto& ssid=net.dot11Ssid;
            if (!ssid.uSSIDLength || ssid.uSSIDLength>sizeof(ssid.ucSSID)) continue;
            WCHAR name[64]{};
            MultiByteToWideChar(CP_UTF8,0,reinterpret_cast<LPCCH>(ssid.ucSSID),ssid.uSSIDLength,name,63);
            bool active=(net.dwFlags&WLAN_AVAILABLE_NETWORK_CONNECTED)!=0;
            // Windows lists a network once per profile and once without: one row for each name.
            Entry row{name,L"",net.strProfileName,active,1,id};
            row.signal=int(net.wlanSignalQuality);
            auto same=std::find_if(m.rows.begin(),m.rows.end(),[&](auto& e){return e.name==name;});
            if (same==m.rows.end()) m.rows.push_back(std::move(row));
            else if (!same->active && (active || (same->key.empty() && !row.key.empty()))) *same=std::move(row);
        }
    }
    std::stable_sort(m.rows.begin(),m.rows.end(),[](auto& a,auto& b){
        return a.active!=b.active?a.active:!a.key.empty() && b.key.empty();
    });
}

// Never overwrite an unknown or concurrently changed profile.
int QuietHours(bool toggle) {
    using Query=LONG(NTAPI*)(const UINT64*,const void*,const void*,ULONG*,void*,ULONG*);
    using Update=LONG(NTAPI*)(const UINT64*,const void*,ULONG,const void*,const void*,ULONG,ULONG);
    auto dll=GetModuleHandleW(L"ntdll.dll");
    auto read=reinterpret_cast<Query>(GetProcAddress(dll,"NtQueryWnfStateData"));
    auto write=reinterpret_cast<Update>(GetProcAddress(dll,"NtUpdateWnfStateData"));
    constexpr UINT64 state=0x0D83063EA3BF1C75ULL;
    ULONG stamp=0,data=0,size=sizeof(data);
    if (!read || !write || read(&state,nullptr,nullptr,&stamp,&data,&size)<0 || size!=4 || data>2) return -1;
    if (!toggle) return data?1:0;
    ULONG newValue=data?0:1;
    if (write(&state,&newValue,sizeof(newValue),nullptr,nullptr,stamp,1)<0) return -1;
    return QuietHours(false)==int(newValue)?int(newValue):-1;
}
// Notification access is requested only by the explicit button, on the window thread.
winrt::event_token g_alertToken{};
// Released in StopAlerts; never by a destructor at process exit (it could block there).
[[clang::no_destroy]] Listener g_listener{nullptr};
// Some desktop hosts can read the authorized list but cannot subscribe to
// NotificationChanged. Watch only a directory-change signal, never its files.
HANDLE g_alertSignal=nullptr,g_alertWait=nullptr;
void CALLBACK OnAlertSignal(PVOID context,BOOLEAN) {
    if (auto h=g_wnd.load()) PostMessageW(h,kWmAlerts,0,0);
    FindNextChangeNotification(static_cast<HANDLE>(context));
}
void WatchAlerts() {
    if (g_alertToken.value || g_alertSignal) return;
    try {
        g_listener=Listener::Current();
        if (g_listener.GetAccessStatus()!=Access::Allowed) {g_listener=nullptr;return;}
        g_alertToken=g_listener.NotificationChanged([](auto const&,auto const&) {
            if (auto h=g_wnd.load()) PostMessageW(h,kWmAlerts,0,0);
        });
    } catch (...) {
        if (!g_listener) return;
        try { if (g_listener.GetAccessStatus()!=Access::Allowed) return; } catch (...) {return;}
        WCHAR path[MAX_PATH]{};
        DWORD len=ExpandEnvironmentStringsW(L"%LOCALAPPDATA%\\Microsoft\\Windows\\Notifications",path,MAX_PATH);
        if (!len || len>MAX_PATH) return;
        HANDLE signal=FindFirstChangeNotificationW(path,FALSE,FILE_NOTIFY_CHANGE_LAST_WRITE);
        if (signal==INVALID_HANDLE_VALUE) {Wh_Log(L"Notifications: using periodic refresh");return;}
        if (!RegisterWaitForSingleObject(&g_alertWait,signal,OnAlertSignal,signal,INFINITE,WT_EXECUTEINWAITTHREAD)) {
            FindCloseChangeNotification(signal);
            Wh_Log(L"Notifications: no change signal");
            return;
        }
        g_alertSignal=signal;
    }
}
void StopAlerts() {
    if (g_alertWait) UnregisterWaitEx(g_alertWait,INVALID_HANDLE_VALUE);
    if (g_alertSignal) FindCloseChangeNotification(g_alertSignal);
    g_alertWait=g_alertSignal=nullptr;
    if (g_listener && g_alertToken.value) g_listener.NotificationChanged(g_alertToken);
    g_listener=nullptr;
    g_alertToken={};
}
void RequestAlerts() {
    try {
        auto operation=Listener::Current().RequestAccessAsync();
        operation.Completed([](auto const&, auto) {
            if (auto h=g_wnd.load()) PostMessageW(h,kWmAlerts,1,0);
        });
    } catch (...) {
        g_model.info=Tr(L"Windows denied notification access",L"Windows não autorizou a leitura");
    }
}
void ReadNotices(Model& m,const std::vector<Entry>& dismiss) {
    auto listener=Listener::Current();
    auto status=listener.GetAccessStatus();
    if (status!=Access::Allowed) {
        m.consent=status==Access::Unspecified;
        m.info=m.consent?Tr(L"Permission required",L"É necessária a tua autorização"):
                         Tr(L"Windows denied access",L"Sem acesso às notificações do Windows");
        return;
    }
    // Only IDs the user has seen; never clear new arrivals during a group dismissal.
    for (auto& e:dismiss) {
        try {
            auto current=listener.GetNotification(e.id);
            if (current && current.CreationTime().time_since_epoch().count()==e.created &&
                e.key==current.AppInfo().AppUserModelId().c_str()) listener.RemoveNotification(e.id);
        } catch (...) { m.info=Tr(L"Some items could not be cleared",L"Alguns avisos não foram removidos"); }
    }
    auto all=listener.GetNotificationsAsync(alerts::NotificationKinds::Toast).get();
    m.noticesReady=true;
    std::vector<alerts::UserNotification> sorted;
    for (auto n:all) sorted.push_back(n);
    std::stable_sort(sorted.begin(),sorted.end(),[](auto& a,auto& b){return a.CreationTime()>b.CreationTime();});
    for (auto& n:sorted) try {
        Entry row;
        row.id=n.Id();
        row.created=n.CreationTime().time_since_epoch().count();
        row.key=n.AppInfo().AppUserModelId().c_str();
        row.name=n.AppInfo().DisplayInfo().DisplayName().c_str();
        if (banners::SystemSender(row.key.c_str())) continue;
        if (row.name.empty()) row.name=row.key;
        auto binding=n.Notification().Visual().GetBinding(alerts::KnownNotificationBindings::ToastGeneric());
        if (!binding) continue;
        for (auto el:binding.GetTextElements()) {
            String text=el.Text().c_str();
            if (text.empty()) continue;
            if (!row.detail.empty()) row.detail+=L" · ";
            row.detail+=text.substr(0,512);
        }
        if (row.detail.empty()) continue;
        auto last=std::find_if(m.rows.rbegin(),m.rows.rend(),[&](auto& r){return r.key==row.key && r.name==row.name;});
        if (last==m.rows.rend()) m.rows.push_back(std::move(row));
        else m.rows.insert(last.base(),std::move(row));
    } catch (...) { /* A toast may disappear during enumeration. */ }
}

std::vector<BYTE> DecodePixels(std::vector<BYTE>&,IWICImagingFactory*,UINT);
// Decode the icon stored by Windows rather than substituting the program's main icon.
std::vector<BYTE> TrayPixels(HKEY key,IWICImagingFactory* factory) {
    DWORD length=0;
    if (!factory || RegGetValueW(key,nullptr,L"IconSnapshot",RRF_RT_REG_BINARY,nullptr,nullptr,&length) ||
        length<8 || length>1024*1024) return {};
    std::vector<BYTE> bytes(length);
    if (RegGetValueW(key,nullptr,L"IconSnapshot",RRF_RT_REG_BINARY,nullptr,bytes.data(),&length) ||
        length<8 || memcmp(bytes.data(),"\x89PNG\r\n\x1a\n",8)) return {};
    return DecodePixels(bytes,factory,512);
}
std::vector<BYTE> DecodePixels(std::vector<BYTE>& bytes,IWICImagingFactory* factory,UINT limit) {
    DWORD length=static_cast<DWORD>(bytes.size());
    winrt::com_ptr<IWICStream> stream;
    winrt::com_ptr<IWICBitmapDecoder> decoder;
    winrt::com_ptr<IWICBitmapFrameDecode> frame;
    winrt::com_ptr<IWICFormatConverter> convert;
    winrt::com_ptr<IWICBitmapScaler> scale;
    UINT width=0,height=0;
    std::vector<BYTE> pixels(48*48*4);
    if (FAILED(factory->CreateStream(stream.put())) ||
        FAILED(stream->InitializeFromMemory(bytes.data(),length)) ||
        FAILED(factory->CreateDecoderFromStream(stream.get(),nullptr,WICDecodeMetadataCacheOnDemand,decoder.put())) ||
        FAILED(decoder->GetFrame(0,frame.put())) || FAILED(frame->GetSize(&width,&height)) ||
        !width || !height || width>limit || height>limit ||
        FAILED(factory->CreateFormatConverter(convert.put())) ||
        FAILED(convert->Initialize(frame.get(),GUID_WICPixelFormat32bppPBGRA,WICBitmapDitherTypeNone,
                                   nullptr,0,WICBitmapPaletteTypeCustom)) ||
        FAILED(factory->CreateBitmapScaler(scale.put()))) return {};
    winrt::com_ptr<IWICBitmapClipper> crop;
    UINT side=std::min(width,height);
    WICRect box{int((width-side)/2),int((height-side)/2),int(side),int(side)};
    if (FAILED(factory->CreateBitmapClipper(crop.put())) || FAILED(crop->Initialize(convert.get(),&box)) ||
        FAILED(scale->Initialize(crop.get(),48,48,WICBitmapInterpolationModeFant)) ||
        FAILED(scale->CopyPixels(nullptr,48*4,UINT(pixels.size()),pixels.data()))) return {};
    return pixels;
}

namespace photos {
constexpr DWORD kLimit=512*1024;
String LocalRoot() {
    PWSTR raw=nullptr;
    if (FAILED(SHGetKnownFolderPath(FOLDERID_LocalAppData,0,nullptr,&raw))) return {};
    String path(raw);
    CoTaskMemFree(raw);
    return path;
}

// The public listener supplies IDs and text, but omits appLogoOverride.
// Only look up the single visible notification. No writes or database copies.
String Payload(const String& path,UINT id) {
    if (path.empty()) return {};
    struct Library {
        HMODULE module=LoadLibraryExW(L"winsqlite3.dll",nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);
        ~Library(){if (module) FreeLibrary(module);}
    } lib;
    if (!lib.module) return {};
    struct Db;
    struct Statement;
    auto address=[&](const char* name){return GetProcAddress(lib.module,name);};
    auto open=reinterpret_cast<int(*)(const char*,Db**,int,const char*)>(address("sqlite3_open_v2"));
    auto close=reinterpret_cast<int(*)(Db*)>(address("sqlite3_close"));
    auto prepare=reinterpret_cast<int(*)(Db*,const char*,int,Statement**,const char**)>(address("sqlite3_prepare_v2"));
    auto bind=reinterpret_cast<int(*)(Statement*,int,int64_t)>(address("sqlite3_bind_int64"));
    auto step=reinterpret_cast<int(*)(Statement*)>(address("sqlite3_step"));
    auto blob=reinterpret_cast<const void*(*)(Statement*,int)>(address("sqlite3_column_blob"));
    auto size=reinterpret_cast<int(*)(Statement*,int)>(address("sqlite3_column_bytes"));
    auto done=reinterpret_cast<int(*)(Statement*)>(address("sqlite3_finalize"));
    if (!open || !close || !prepare || !bind || !step || !blob || !size || !done) return {};
    Db* db=nullptr;
    int status=open(winrt::to_string(path).c_str(),&db,1 /* SQLITE_OPEN_READONLY */,nullptr);
    if (!db) return {};
    std::unique_ptr<Db,decltype(close)> guard(db,close);
    Statement* stmt=nullptr;
    if (status || prepare(db,"SELECT Payload FROM Notification WHERE Id=?1",-1,&stmt,nullptr)) return {};
    std::unique_ptr<Statement,decltype(done)> query(stmt,done);
    if (bind(stmt,1,id) || step(stmt)!=100) return {};
    auto bytes=static_cast<const char*>(blob(stmt,0));
    int n=size(stmt,0);
    if (!bytes || n<=0 || n>int(kLimit)) return {};
    return String(winrt::to_hstring(std::string_view(bytes,n)));
}

String PhotoPath(const String& uri,const String& app,const String& root) {
    auto lower=Lower(uri);
    String path;
    if (lower.starts_with(L"ms-appdata:///")) {
        auto sep=app.find(L'!');
        if (sep==String::npos || !sep || root.empty()) return {};
        String family=app.substr(0,sep);
        if (family.find_first_not_of(L"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-")!=String::npos ||
            family==L"." || family==L"..") return {};
        auto slash=lower.find(L'/',14);
        if (slash==String::npos) return {};
        auto folder=lower.substr(14,slash-14);
        PCWSTR sub=folder==L"local"?L"LocalState":folder==L"roaming"?L"RoamingState":folder==L"temp"?L"TempState":nullptr;
        if (!sub) return {};
        path=root+L"\\Packages\\"+family+L"\\"+sub+L"\\"+
            String(winrt::Windows::Foundation::Uri::UnescapeComponent(uri.substr(slash+1)));
    } else if (lower.starts_with(L"file:///")) {
        path=winrt::Windows::Foundation::Uri::UnescapeComponent(uri.substr(8));
    } else path=uri;
    std::replace(path.begin(),path.end(),L'/',L'\\');
    if (path.size()<4 || path[1]!=L':' || path[2]!=L'\\' || path.find(L':',2)!=String::npos ||
        path.find(L'\0')!=String::npos || path.find(L"\\..")!=String::npos ||
        GetDriveTypeW(path.substr(0,3).c_str())!=DRIVE_FIXED) return {};
    return path;
}
std::vector<BYTE> FilePhoto(const String& path) {
    if (path.empty()) return {};
    winrt::handle file(CreateFileW(path.c_str(),GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
        nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_OPEN_REPARSE_POINT,nullptr));
    LARGE_INTEGER size{};
    if (!file || file.get()==INVALID_HANDLE_VALUE || !GetFileSizeEx(file.get(),&size) || size.QuadPart<=0 || size.QuadPart>kLimit) return {};
    std::vector<BYTE> bytes(size.LowPart);
    DWORD count=0;
    if (!ReadFile(file.get(),bytes.data(),size.LowPart,&count,nullptr) || count!=size.LowPart) return {};
    return bytes;
}

// No redirects, cookies or credentials. Signed image URLs stay in memory.
bool WhatsAppHost(const String& app,const String& url,String& host,String& resource) {
    if (!Lower(app).starts_with(L"5319275a.whatsappdesktop_cv1g1gvanyjgm!") ||
        !Lower(url).starts_with(L"https://") || url.size()>8192 ||
        url.find_first_of(L"\\#\r\n\t ")!=String::npos || url.find(L'\0')!=String::npos) return false;
    auto slash=url.find(L'/',8);
    if (slash==String::npos) return false;
    host=Lower(url.substr(8,slash-8));
    if (host.empty() || host.front()==L'.' || host.find(L"..")!=String::npos ||
        !host.ends_with(L".whatsapp.net") || host.find_first_not_of(L"abcdefghijklmnopqrstuvwxyz0123456789.-")!=String::npos)
        return false;
    resource=url.substr(slash);
    return true;
}
std::vector<BYTE> RemotePhoto(const String& app,const String& url) {
    String host,resource;
    if (!g_settings.whatsAppPhotos) return {};  // off by default: no network at all
    if (!WhatsAppHost(app,url,host,resource)) return {};
    using Http=std::unique_ptr<void,decltype(&WinHttpCloseHandle)>;
    Http session(WinHttpOpen(L"Lumen",WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,nullptr,nullptr,0),WinHttpCloseHandle);
    if (!session || !WinHttpSetTimeouts(session.get(),600,700,700,900)) return {};
    Http connection(WinHttpConnect(session.get(),host.c_str(),443,0),WinHttpCloseHandle);
    if (!connection) return {};
    Http req(WinHttpOpenRequest(connection.get(),L"GET",resource.c_str(),nullptr,nullptr,nullptr,
        WINHTTP_FLAG_SECURE|WINHTTP_FLAG_ESCAPE_DISABLE),WinHttpCloseHandle);
    DWORD disable=WINHTTP_DISABLE_REDIRECTS|WINHTTP_DISABLE_COOKIES|WINHTTP_DISABLE_AUTHENTICATION;
    if (!req || !WinHttpSetOption(req.get(),WINHTTP_OPTION_DISABLE_FEATURE,&disable,sizeof(disable)) ||
        !WinHttpSendRequest(req.get(),nullptr,0,nullptr,0,0,0) || !WinHttpReceiveResponse(req.get(),nullptr)) return {};
    DWORD status=0,len=sizeof(status);
    if (!WinHttpQueryHeaders(req.get(),WINHTTP_QUERY_STATUS_CODE|WINHTTP_QUERY_FLAG_NUMBER,nullptr,&status,&len,nullptr)
        || status!=200) return {};
    std::vector<BYTE> data;
    auto start=GetTickCount64();
    while (GetTickCount64()-start<1500) {
        BYTE buf[8192];DWORD n=0;
        if (!WinHttpReadData(req.get(),buf,sizeof(buf),&n) || data.size()+n>kLimit) return {};
        if (!n) return data;
        data.insert(data.end(),buf,buf+n);
    }
    return {};
}
std::vector<BYTE> Extract(const String& xml,const String& app,const String& root,bool officialWhatsApp) {
    if (xml.empty()) return {};
    namespace dom=winrt::Windows::Data::Xml::Dom;
    dom::XmlLoadSettings options;
    options.ProhibitDtd(true);
    options.ResolveExternals(false);
    options.MaxElementDepth(32);
    dom::XmlDocument doc;
    doc.LoadXml(xml,options);
    String remote;
    for (auto node:doc.GetElementsByTagName(L"image")) {
        auto element=node.as<dom::XmlElement>();
        if (!SameText(element.GetAttribute(L"placement").c_str(),L"appLogoOverride")) continue;
        String uri=element.GetAttribute(L"src").c_str();
        if (uri.empty()) continue;
        if (Lower(uri).starts_with(L"https://")) {
            if (remote.empty()) remote=uri;
            continue;
        }
        auto bytes=FilePhoto(PhotoPath(uri,app,root));
        if (!bytes.empty()) return bytes;
    }
    return officialWhatsApp ? RemotePhoto(app,remote) : std::vector<BYTE>{};
}
std::vector<BYTE> Load(const NoticeId& n) {
    auto listener=Listener::Current();
    if (listener.GetAccessStatus()!=Access::Allowed) return {};
    auto current=listener.GetNotification(n.id);
    if (!current || current.CreationTime().time_since_epoch().count()!=n.created ||
        n.key!=current.AppInfo().AppUserModelId().c_str()) return {};
    auto root=LocalRoot();
    if (root.empty()) return {};
    const auto path=root+L"\\Microsoft\\Windows\\Notifications\\wpndatabase.db";
    auto xml=Payload(path,n.id);
    // NotificationChanged can arrive before Windows commits the XML.
    if (xml.empty() && FileTimeNow()-n.created<100000000) {
        Sleep(220);
        if (listener.GetAccessStatus()!=Access::Allowed) return {};
        xml=Payload(path,n.id);
    }
    if (xml.empty()) return {};
    bool officialWhatsApp=false;
    try { officialWhatsApp=SameText(current.AppInfo().PackageFamilyName().c_str(),L"5319275A.WhatsAppDesktop_cv1g1gvanyjgm"); }
    catch (...) {}
    auto bytes=Extract(xml,n.key,root,officialWhatsApp);
    if (bytes.size()<12 || (memcmp(bytes.data(),"\x89PNG\r\n\x1a\n",8) &&
        memcmp(bytes.data(),"\xff\xd8",2) &&
        (memcmp(bytes.data(),"RIFF",4) || memcmp(bytes.data()+8,"WEBP",4)))) return {};
    winrt::com_ptr<IWICImagingFactory> factory;
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(factory.put())))) return {};
    return DecodePixels(bytes,factory.get(),4096);
}

struct Photo { NoticeId key; std::vector<BYTE> pixels; };
std::deque<Photo> cache;
std::mutex lock;
std::condition_variable ready;
std::deque<NoticeId> requests;
bool stopping=false;
HANDLE thread=nullptr;
DWORD WINAPI Worker(void*) {
    HRESULT hr=RoInitialize(RO_INIT_MULTITHREADED);
    for (;;) {
        NoticeId id;
        {
            std::unique_lock guard(lock);
            ready.wait(guard,[]{return stopping || !requests.empty();});
            if (stopping) break;
            id=std::move(requests.front());
            requests.pop_front();
        }
        std::vector<BYTE> pixels;
        if (SUCCEEDED(hr)) try { pixels=Load(id); } catch (...) {}
        ReturnResult([id,pixels=std::move(pixels)]() mutable {
            for (auto& photo:cache) if (photo.key==id) {
                photo.pixels=std::move(pixels);
                if (!photo.pixels.empty() && g_panel==PanelKind::Controls && g_page==Page::Notices)
                    RedrawPanel();
                break;
            }
        });
    }
    if (SUCCEEDED(hr)) RoUninitialize();
    return 0;
}
void Clear(bool shutdown=false) {
    cache.clear();
    {
        std::lock_guard guard(lock);
        requests.clear();
        if (shutdown) stopping=true;
    }
    if (shutdown && thread) {
        ready.notify_one();
        WaitForSingleObject(thread,INFINITE);
        CloseHandle(thread);
        thread=nullptr;
    }
}
const std::vector<BYTE>* Get(const Entry& row,bool urgent) {
    NoticeId id{row.id,row.created,row.key,row.name};
    for (auto& p:cache) if (p.key==id) return p.pixels.empty()?nullptr:&p.pixels;
    if (std::find(g_notices.begin(),g_notices.end(),id)==g_notices.end()) return nullptr;
    std::lock_guard guard(lock);
    if (stopping || (!urgent && requests.size()>=16)) return nullptr;
    if (!thread) thread=CreateThread(nullptr,0,Worker,nullptr,0,nullptr);
    if (!thread) return nullptr;
    if (cache.size()>=64) cache.pop_front();
    cache.push_back({id});
    if (urgent) requests.push_front(id); else requests.push_back(id);
    ready.notify_one();
    return nullptr;
}
bool Draw(const Entry& row,float x,float y,float side,bool banner) {
    auto pixels=Get(row,banner);
    if (!pixels) return false;
    winrt::com_ptr<ID2D1Bitmap> bitmap;
    winrt::com_ptr<ID2D1BitmapBrush> brush;
    if (FAILED(g_rt->CreateBitmap(D2D1::SizeU(48,48),pixels->data(),48*4,
        D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_PREMULTIPLIED)),
        bitmap.put())) || FAILED(g_rt->CreateBitmapBrush(bitmap.get(),brush.put()))) return false;
    brush->SetTransform(D2D1::Matrix3x2F::Scale(side/48,side/48)*D2D1::Matrix3x2F::Translation(x,y));
    g_rt->FillEllipse(D2D1::Ellipse({x+side/2,y+side/2},side/2,side/2),brush.get());
    if (banner) {
        float s=side/48;
        if (auto icon=IconFor(PlayerApp(row.key),int(20*s))) {
            FillRounded({x+30*s,y+30*s,x+54*s,y+54*s},7*s,kCard);
            g_rt->DrawBitmap(icon,{x+32*s,y+32*s,x+52*s,y+52*s});
        }
    }
    return true;
}
} // namespace photos

// Read Windows' per-user icon cache. Never invoke the taskbar or run a command from this cache.
String TrayString(HKEY key, PCWSTR name) {
    WCHAR value[2048]{};
    DWORD length=sizeof(value);
    return RegGetValueW(key,nullptr,name,RRF_RT_REG_SZ,nullptr,value,&length)==ERROR_SUCCESS?value:L"";
}
String TrayPath(String path) {
    if (path.size()>=38 && path.front()==L'{' && path[37]==L'}') {
        GUID folder{};
        PWSTR base=nullptr;
        if (SUCCEEDED(CLSIDFromString(path.substr(0,38).c_str(),&folder)) &&
            SUCCEEDED(SHGetKnownFolderPath(folder,KF_FLAG_DONT_VERIFY,nullptr,&base))) {
            path=String(base)+path.substr(38);
            CoTaskMemFree(base);
        }
    }
    return Expand(path);
}
String TrayProcess(DWORD pid) {
    DWORD session=0,ours=0;
    if (!pid || !ProcessIdToSessionId(pid,&session) || !ProcessIdToSessionId(GetCurrentProcessId(),&ours) ||
        session!=ours) return {};
    HANDLE process=OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,FALSE,pid);
    if (!process) return {};
    WCHAR path[2048]{};
    DWORD chars=ARRAYSIZE(path);
    BOOL ok=QueryFullProcessImageNameW(process,0,path,&chars);
    CloseHandle(process);
    return ok?path:L"";
}
using TrayOwners=std::unordered_map<DWORD,std::vector<HWND>>;
// Resolve registered desktop apps on the existing worker. Never use a tray
// tooltip or an arbitrary registry string as a launch command.
void MatchTrayApps(Model& m) {
    if (m.rows.empty()) return;
    winrt::com_ptr<IShellItem> folder;
    winrt::com_ptr<IEnumShellItems> apps;
    if (FAILED(SHGetKnownFolderItem(kAppsFolder,KF_FLAG_DEFAULT,nullptr,IID_PPV_ARGS(folder.put()))) ||
        FAILED(folder->BindToHandler(nullptr,BHID_EnumItems,IID_PPV_ARGS(apps.put())))) return;
    winrt::com_ptr<IShellItem> item;
    while (apps->Next(1,item.put(),nullptr)==S_OK) {
        auto props=item.try_as<IShellItem2>();
        if (props) {
            PWSTR target=nullptr;
            if (SUCCEEDED(props->GetString(kKeyLinkTarget,&target)) && target) {
                String exe=Expand(target);
                CoTaskMemFree(target);
                for (auto& row:m.rows) if (row.detail.empty() && SameText(exe,row.key)) {
                    PWSTR id=nullptr;
                    if (SUCCEEDED(props->GetString(kKeyAppId,&id)) && id) {
                        row.detail=id;
                        CoTaskMemFree(id);
                    }
                }
            }
        }
        item=nullptr;
    }
}
void ReadTray(Model& m) {
    winrt::com_ptr<IWICImagingFactory> factory;
    CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,
                     __uuidof(IWICImagingFactory),factory.put_void());
    TrayOwners owners;
    EnumWindows([](HWND window,LPARAM data) CALLBACK->BOOL {
        DWORD pid=0;
        GetWindowThreadProcessId(window,&pid);
        if (pid) (*reinterpret_cast<TrayOwners*>(data))[pid].push_back(window);
        return TRUE;
    },reinterpret_cast<LPARAM>(&owners));
    // Tray-only apps also use message-only windows, which EnumWindows skips.
    HWND previous=nullptr;
    for (int i=0;i<4096;++i) {
        HWND child=FindWindowExW(HWND_MESSAGE,previous,nullptr,nullptr);
        if (!child || child==previous) break;
        DWORD pid=0;
        GetWindowThreadProcessId(child,&pid);
        if (pid) owners[pid].push_back(child);
        previous=child;
    }
    std::unordered_map<String,std::vector<DWORD>> running;
    HANDLE snapshot=CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS,0);
    if (snapshot!=INVALID_HANDLE_VALUE) {
        PROCESSENTRY32W p{};
        p.dwSize=sizeof(p);
        if (Process32FirstW(snapshot,&p)) do {
            running[Upper(p.szExeFile)].push_back(p.th32ProcessID);
        } while (Process32NextW(snapshot,&p));
        CloseHandle(snapshot);
    }
    HKEY root=nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER,L"Control Panel\\NotifyIconSettings",0,KEY_READ,&root)!=ERROR_SUCCESS) {
        m.info=Tr(L"Icon list unavailable",L"Lista de ícones indisponível");return;
    }
    std::unique_ptr<std::remove_pointer_t<HKEY>,decltype(&RegCloseKey)> closeRoot(root,RegCloseKey);
    std::unordered_map<DWORD,String> paths;
    WCHAR name[256];
    for (DWORD i=0;RegEnumKeyW(root,i,name,ARRAYSIZE(name))==ERROR_SUCCESS;++i) {
        HKEY key=nullptr;
        if (RegOpenKeyExW(root,name,0,KEY_READ,&key)!=ERROR_SUCCESS) continue;
        std::unique_ptr<std::remove_pointer_t<HKEY>,decltype(&RegCloseKey)> closeKey(key,RegCloseKey);
        DWORD promoted=0,bytes=sizeof(promoted);
        RegGetValueW(key,nullptr,L"IsPromoted",RRF_RT_REG_DWORD,nullptr,&promoted,&bytes);
        if (promoted) continue;
        String path=TrayPath(TrayString(key,L"ExecutablePath"));
        String exe=Upper(path.substr(path.find_last_of(L"\\/")+1));
        if (exe.empty() || !running.count(exe)) continue;
        GUID guid{};
        bool byGuid=SUCCEEDED(CLSIDFromString(TrayString(key,L"IconGuid").c_str(),&guid)) && guid!=GUID_NULL;
        DWORD uid=0;
        bytes=sizeof(uid);
        bool hasId=RegGetValueW(key,nullptr,L"UID",RRF_RT_REG_DWORD,nullptr,&uid,&bytes)==ERROR_SUCCESS;
        DWORD pid=0;
        RECT rect{};
        NOTIFYICONIDENTIFIER icon{};
        icon.cbSize=sizeof(icon);
        icon.guidItem=guid;
        bool verified=byGuid && Shell_NotifyIconGetRect(&icon,&rect)==S_OK;
        for (auto id:running[exe]) {
            if (!paths.count(id)) paths[id]=TrayProcess(id);
            if (!SameText(paths[id],path)) continue;
            if (!pid) pid=id;
            if (!byGuid && hasId) {
                for (auto window:owners[id]) {
                    icon.hWnd=window; icon.uID=uid;
                    if (Shell_NotifyIconGetRect(&icon,&rect)==S_OK) {
                        verified=true;pid=id;break;
                    }
                }
            }
            if (verified) break;
        }
        // A running app alone is not proof: cached IDs survive a restart and an update.
        if (!pid || !verified) continue;
        Entry row;
        row.key=paths[pid];
        row.id=pid;
        row.active=false;
        if (byGuid) row.icon=guid;
        else {row.owner=icon.hWnd;row.uid=uid;}
        row.name=TrayString(key,L"InitialTooltip");
        if (row.name.empty()) row.name=FileStem(path);
        auto newline=row.name.find_first_of(L"\r\n");
        if (newline!=String::npos) row.name.resize(newline);
        row.pixels=TrayPixels(key,factory.get());
        m.rows.push_back(std::move(row));
    }
    MatchTrayApps(m);
}

void FocusWindow(HWND);
void ShowAppMenu(const DockApp&,POINT,DWORD trayPid=0);
// Asks the explorer part to replay a right click on the real icon: the app opens its own menu
// (with Exit and the rest), exactly as from the Windows tray.
bool OpenOwnTrayMenu(const Entry& row,POINT at) {
    if (row.icon==GUID_NULL && !row.owner) return false;
    HWND part=FindTopLevel(kExplorerPartClass);
    if (!part) return false;
    TrayMenuRequest req{reinterpret_cast<uint64_t>(row.owner),row.uid,row.icon,at};
    COPYDATASTRUCT cds{kCopyTrayMenu,sizeof(req),&req};
    AllowSetForegroundWindow(row.id);  // the app's menu has to come to the front
    DWORD_PTR done=0;
    if (!SendMessageTimeoutW(part,WM_COPYDATA,reinterpret_cast<WPARAM>(g_panelWnd),
                             reinterpret_cast<LPARAM>(&cds),SMTO_ABORTIFHUNG,1000,&done)) {
        Wh_Log(L"Tray: the explorer part did not answer (%lu)",GetLastError());
        return false;
    }
    return done!=0;
}
void TrayClick(Entry row,bool context,POINT at={}) {
    // Recheck identity on click. Only focus a live window or use an app known to the shell.
    String live=TrayProcess(row.id);
    if (!SameText(live,row.key)) {
        g_model.info=Tr(L"App closed. Refresh the list.",L"Aplicação fechada. Atualiza a lista.");
        RedrawPanel();
        return;
    }
    if (context && OpenOwnTrayMenu(row,at)) {
        ClosePanel();
        return;
    }
    DockApp app;
    for (auto& candidate:g_apps) {
        if (SameText(live,candidate.exe)) {app=candidate;break;}
    }
    app.exe=live;
    if (app.name.empty()) app.name=FileStem(live);
    if (app.launch.empty()) {
        for (auto& pin:g_pins) if (SameText(pin.exe,live)) {app.launch=pin.launch;break;}
    }
    if (app.windows.empty()) {
        EnumWindows([](HWND window,LPARAM data) CALLBACK->BOOL {
            auto& target=*reinterpret_cast<DockApp*>(data);
            DWORD pid=0;
            if (ShowsOnTaskbar(window,&pid) && SameText(TrayProcess(pid),target.exe)) {
                target.windows.push_back(window);
                return FALSE;
            }
            return TRUE;
        },reinterpret_cast<LPARAM>(&app));
    }
    if (app.launch.empty()) {
        HANDLE process=OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,FALSE,row.id);
        if (process) {
            auto id=PackagedAppId(process);
            CloseHandle(process);
            if (!id.empty()) app.launch=L"shell:AppsFolder\\"+id;
        }
    }
    if (app.launch.empty() && !row.detail.empty()) {
        auto link=ResolvePin(row.detail);
        if (SameText(link.exe,live)) app.launch=link.launch;
    }
    if (!context && !app.windows.empty()) {
        ClosePanel();
        FocusWindow(app.windows.front());
        return;
    }
    if (context || app.launch.empty()) {
        // A background app can have a tray icon but no launch target or window.
        // Leave the grid in place until the user actually chooses an action.
        if (!context) GetCursorPos(&at);
        ShowAppMenu(app,at,row.id);
        return;
    }
    ClosePanel();
    LaunchApp(app);
}

bool g_banner=false;
constexpr UINT_PTR kExpandTimer=72;
struct BannerMotion {
    float phase=0;
    bool opening=false;
    ULONGLONG last=0;
    float progress() const { return phase*phase*(3-2*phase); }
    float extra(float scale) const { return std::round(34*scale*progress()); }
    float padding(float scale) const { return std::round(34*scale)-extra(scale); }
} g_expansion;
int g_control = CenterButton;
bool g_dragLevel = false;
bool g_keepAwake = false;
D2D1_RECT_F g_levelTrack{};
// An explicit local edit wins over Windhawk defaults until the corresponding settings change.
struct LayoutChoice {
    int order[3], buttons[5], count, mask;
};
struct LayoutRecord { LayoutChoice base,chosen; };
constexpr PCWSTR kLayoutValue=L"Layout.v1";
LayoutChoice g_base{},g_edit{};
int g_dragRow=-1,g_insert=-1;
bool g_dragMoved=false;
LayoutChoice CaptureLayout() {
    LayoutChoice result{};
    for (int i=0;i<3;++i) {
        result.order[i]=g_settings.widgets[i];
        if (g_settings.hidden[i]) result.mask|=1<<i;
    }
    for (int id:g_settings.controls) result.buttons[result.count++]=id;
    for (int id=0,n=result.count;id<5;++id)
        if (std::find(g_settings.controls.begin(),g_settings.controls.end(),id)==g_settings.controls.end())
            result.buttons[n++]=id;
    return result;
}
bool LayoutValid(LayoutChoice choice) {
    std::sort(choice.order,choice.order+3);
    std::sort(choice.buttons,choice.buttons+5);
    for (int i=0;i<3;++i) if (choice.order[i]!=i) return false;
    for (int i=0;i<5;++i) if (choice.buttons[i]!=i) return false;
    return choice.count>0 && choice.count<=5 && choice.mask>=0 && choice.mask<=7;
}
void RestoreLayout() {
    g_base=CaptureLayout();
    LayoutRecord record{};
    if (Wh_GetBinaryValue(kLayoutValue,&record,sizeof(record))!=sizeof(record)) return;
    if (memcmp(&record.base,&g_base,sizeof(g_base)) || !LayoutValid(record.chosen)) {
        Wh_DeleteValue(kLayoutValue);
        return;
    }
    auto& c=record.chosen;
    g_settings.widgets.assign(c.order,c.order+3);
    g_settings.controls.assign(c.buttons,c.buttons+c.count);
    for (int i=0;i<3;++i) g_settings.hidden[i]=(c.mask&(1<<i))!=0;
}
void MoveEntry(int* items,int from,int to) {
    if (from<to) std::rotate(items+from,items+from+1,items+to+1);
    else if (from>to) std::rotate(items+to,items+from,items+from+1);
}
enum ControlAction {
    LevelHit=30,MuteHit,SoundHit,PowerHit,WifiHit,BluetoothHit,AwakeHit,
    BrightHit,QuietHit,WifiToggle,BtToggle,BackHit,ReloadHit,ConsentHit,ClearHit,
    PreviousHit,MoreHit,ResetHit,EditHit,NativeNoticesHit,
    RowBase=200,RemoveBase=300,GroupBase=400,ToggleBase=500,DragBase=600
};
void PressKeys(std::initializer_list<WORD> keys);
constexpr UINT_PTR kRefreshDevices=19;
bool g_alertBusy=false,g_alertAgain=false;

constexpr UINT_PTR kAlertDebounce=20,kAlertPoll=21;
bool g_polling=false,g_firstRead=true;
int64_t g_watchStart=0;
std::deque<Entry> g_waiting;
void SetAlertPolling(bool enable) {
    HWND wnd=g_wnd.load();
    if (enable && !g_polling && wnd) {
        g_watchStart=FileTimeNow();
        g_polling=SetTimer(wnd,kAlertPoll,1500,nullptr)!=0;
    } else if (!enable) {
        if (wnd) { KillTimer(wnd,kAlertPoll); KillTimer(wnd,kAlertDebounce); }
        g_polling=false;
        photos::Clear();
        g_firstRead=true;
        g_notices.clear();
        g_waiting.clear();
        g_hasNotices=false;
    }
}
bool NoticesEnabled() {
    auto& buttons=g_settings.controls;
    return !g_settings.hidden[kTileControls] && std::find(buttons.begin(),buttons.end(),NoticesButton)!=buttons.end();
}
bool g_replacingBanners=false;
void SyncBanners(bool ready,bool changed=false) {
    // Windows' own banners go off only when the user asked for it (hideWindowsBanners).
    bool active=ready && g_settings.showBanners && g_settings.hideWindowsBanners && NoticesEnabled() &&
                (g_polling || g_alertToken.value || g_alertSignal) && !g_exitWorker;
    if (active) {
        try {active=g_listener && g_listener.GetAccessStatus()==Access::Allowed;}
        catch (...) {active=false;}
    }
    if (active) { if (!g_replacingBanners || changed) banners::HideKnown(); }
    else if (g_replacingBanners) banners::Restore();
    g_replacingBanners=active;
}

bool CanShowBanner() {
    if (!g_settings.showBanners || !NoticesEnabled() || g_fullscreen ||
        (g_panel!=PanelKind::None && !g_banner) || QuietHours(false)>0) return false;
    QUERY_USER_NOTIFICATION_STATE state{};
    if (FAILED(SHQueryUserNotificationState(&state))) return false;
    if (state==QUNS_ACCEPTS_NOTIFICATIONS) return true;
    // Some desktop sessions return S_OK with an unset state. Never override
    // an explicit busy, presentation, away or quiet state, or a locked desktop.
    if (state!=0 || !GetForegroundWindow() || QuietHours(false)!=0) return false;
    HDESK desktop=OpenInputDesktop(0,FALSE,DESKTOP_READOBJECTS);
    if (!desktop) return false;
    WCHAR name[64]{};
    DWORD size=0;
    bool interactive=GetUserObjectInformationW(desktop,UOI_NAME,name,sizeof(name),&size) &&
                     !_wcsicmp(name,L"Default");
    CloseDesktop(desktop);
    return interactive;
}
bool KnownNotice(const std::vector<NoticeId>& items,const Entry& row) {
    return std::any_of(items.begin(),items.end(),[&](auto& n){
        return n.id==row.id && n.created==row.created && n.key==row.key;
    });
}
bool HistoryOpen() {
    return g_page==Page::Notices && !g_banner && g_panel==PanelKind::Controls;
}
void ShowNextNotice() {
    if (g_waiting.empty() || g_panel!=PanelKind::None || !CanShowBanner()) return;
    g_banner=true;
    g_panelTracking=false;
    g_control=NoticesButton;
    g_page=Page::Notices;
    g_model={};
    g_offset=0;
    g_model.rows.push_back(std::move(g_waiting.front()));
    g_waiting.pop_front();
    OpenPanel(PanelKind::Controls);
    if (g_panel!=PanelKind::Controls) {g_banner=false; g_model={};g_page=Page::Home;}
}
bool UpdateNotices(const Model& data,bool history) {
    if (!NoticesEnabled()) return false;
    if (!data.noticesReady) {
        photos::Clear();
        SyncBanners(false);
        g_waiting.clear();
        if (g_banner) ClosePanel();
        if (!g_notices.empty()) {g_notices.clear();g_hasNotices=false;Redraw();}
        g_firstRead=true;
        g_watchStart=FileTimeNow();
        return false;
    }
    std::vector<NoticeId> current;
    int64_t now=FileTimeNow();
    int added=0;
    for (auto& row:data.rows) {
        current.push_back({row.id,row.created,row.key,row.name});
        if (!history && g_settings.showBanners && !g_fullscreen && added<2 &&
            (!g_firstRead || row.created>=g_watchStart) && row.created>=now-1200000000LL &&
            !KnownNotice(g_notices,row)) {
            if (g_waiting.size()>=4) g_waiting.pop_front();
            g_waiting.push_back(row);
            ++added;
        }
    }
    g_firstRead=false;
    bool changed=current!=g_notices;
    if (changed) {
        g_notices=std::move(current);
        std::erase_if(photos::cache,[](const auto& p){
            return std::find(g_notices.begin(),g_notices.end(),p.key)==g_notices.end();
        });
        g_hasNotices=!g_notices.empty();
        Redraw();
    }
    SyncBanners(true,changed);
    if (history || !g_settings.showBanners || g_fullscreen) g_waiting.clear();
    std::erase_if(g_waiting,[&](auto& r){return !KnownNotice(g_notices,r) || now-r.created>1200000000LL;});
    if (g_banner && !g_model.rows.empty() && !KnownNotice(g_notices,g_model.rows.front())) ClosePanel();
    if (!history) ShowNextNotice();
    return changed;
}
void RefreshBadge() {
    if (!NoticesEnabled()) return;
    if (g_alertBusy) { g_alertAgain=true; return; }
    g_alertBusy=Enqueue([]{
        Model data;
        try { ReadNotices(data,{}); } catch (...) { data.noticesReady=false; }
        ReturnResult([data=std::move(data)]() mutable {
            g_alertBusy=false;
            bool history=HistoryOpen();
            if (data.noticesReady && !g_listener) WatchAlerts();
            if (UpdateNotices(data,history) && history && !g_pending) {
                g_model=std::move(data);
                if (g_offset>=int(g_model.rows.size())) g_offset=0;
                RedrawPanel();
            }
            if (g_alertAgain) {g_alertAgain=false; RefreshBadge();}
        });
    });
}

void Plans(Model& m,const Entry& action) {
    if (action.id && PowerSetActiveScheme(nullptr,&action.adapter)!=ERROR_SUCCESS)
        m.info=Tr(L"Plan unavailable",L"Plano indisponível");
    GUID* active=nullptr;
    if (PowerGetActiveScheme(nullptr,&active)!=ERROR_SUCCESS) return;
    GUID selected=*active;
    LocalFree(active);
    for (ULONG i=0;i<32;++i) {
        GUID plan{};
        DWORD bytes=sizeof(plan);
        if (PowerEnumerate(nullptr,nullptr,nullptr,ACCESS_SCHEME,i,
            reinterpret_cast<BYTE*>(&plan),&bytes)!=ERROR_SUCCESS) break;
        WCHAR name[256]{};
        bytes=sizeof(name);
        if (PowerReadFriendlyName(nullptr,&plan,nullptr,nullptr,reinterpret_cast<BYTE*>(name),&bytes)==ERROR_SUCCESS)
            m.rows.push_back({name,L"",L"",IsEqualGUID(selected,plan)!=0,1,plan});
    }
}
int PageSize(Page p) {
    if (p==Page::Tray) return 20;
    return p==Page::Notices?4:p==Page::Outputs?4:6;
}
void LoadPage(Page page,Entry action={},int change=-1,int target=-1,
              std::vector<Entry> dismiss={}) {
    if (g_page!=page) {g_offset=0;g_model={};}
    g_page=page;
    unsigned epoch=++g_epoch;
    g_pending=page!=Page::Editor;
    bool external=g_model.external;
    int wifi=g_model.wifi,bluetooth=g_model.bluetooth;
    HMONITOR monitor=Geo().monitorHandle;
    if (!g_pending) return;
    g_model.info.clear();
    g_pending=Enqueue([=]{
        Model m;
        try {
            if ((page==Page::Home && change!=2) || page==Page::Wifi || page==Page::Bluetooth) {
                try { ReadRadios(m,change,target==1); }
                catch (...) { m.info=Tr(L"Radio access unavailable",L"Sem acesso aos rádios"); }
            }
            switch(page) {
                case Page::Home:
                    m.quiet=QuietHours(false);
                    if (change==2) {
                        m.wifi=wifi;
                        m.bluetooth=bluetooth;
                        int actual=external?ExternalLight(monitor,target):LaptopLight(target);
                        if (actual>=0) ReturnResult([target]{ShowFeedback(Feedback::Light,target);});
                        if (actual<0) m.info=Tr(L"Brightness change failed",L"Não foi possível alterar o brilho");
                    }
                    m.brightness=LaptopLight(-1);
                    if (m.brightness<0) {
                        m.external=true;
                        m.brightness=ExternalLight(monitor,-1);
                    }
                    break;
                case Page::Wifi: if (m.wifi!=0) Networks(m,action); break;
                case Page::Bluetooth: if (m.bluetooth!=0) BluetoothList(m); break;
                case Page::Outputs: Outputs(m,action.key); break;
                case Page::Notices: ReadNotices(m,dismiss); break;
                case Page::Tray: ReadTray(m); break;
                case Page::Power: Plans(m,action); break;
                default:break;
            }
        } catch (const winrt::hresult_error& e) {
            Wh_Log(L"Panel %d: 0x%08lX",int(page),long(e.code()));
            m.info=page==Page::Notices ? Tr(L"Windows did not grant notification access",L"Windows não disponibilizou as notificações") :
                   Tr(L"Unavailable on this device",L"Indisponível neste dispositivo");
        } catch (...) { m.info=Tr(L"Could not load data",L"Não foi possível carregar os dados"); }
        ReturnResult([epoch,page,again=page==Page::Wifi && (action.id!=0 || (change==0 && target==1)),m=std::move(m)]() mutable {
            if (epoch!=g_epoch || g_panel!=PanelKind::Controls) return;
            g_pending=false;
            g_model=std::move(m);
            if (page==Page::Notices) {
                if (g_alertAgain) {g_alertAgain=false;SetTimer(g_wnd.load(),kAlertDebounce,350,nullptr);}
                WatchAlerts();
                UpdateNotices(g_model,true);
            }
            if (page==Page::Outputs) {
                BindOutput();
                RedrawTiles(false,false,true);
            }
            if (again) SetTimer(g_wnd.load(),kRefreshDevices,1800,nullptr);
            if (g_offset>=int(g_model.rows.size())) g_offset=0;
            g_panelPress=kHitNone;
            RedrawPanel();
        });
    });
    if (!g_pending) g_model.info=Tr(L"Worker unavailable",L"Serviço indisponível");
}
void Go(Page page) {
    g_offset=0;
    LoadPage(page);
    RedrawPanel();
}
// Applies and saves the order and what is shown, with the editor still open.
void SaveLayout(const LayoutChoice& choice) {
    LayoutRecord record{g_base,choice};
    if (LayoutValid(choice) && Wh_SetBinaryValue(kLayoutValue,&record,sizeof(record))) ApplySettings(true);
    else g_model.info=Tr(L"Could not save layout",L"Não foi possível guardar a ordem");
    g_edit=CaptureLayout();
    RedrawPanel();
}
void ToggleEntry(int row) {
    if (row<3) g_edit.mask^=1<<g_edit.order[row];
    else if (row-3>=g_edit.count) MoveEntry(g_edit.buttons,row-3,g_edit.count++);
    else if (g_edit.count>1) MoveEntry(g_edit.buttons,row-3,--g_edit.count);
    else {
        g_model.info=Tr(L"Keep one button or hide Controls",L"Mantém um botão ou esconde os controlos");
        RedrawPanel();
        return;
    }
    SaveLayout(g_edit);
}
void ShowEditor() {
    ClosePanel();
    g_edit=CaptureLayout();
    g_control=EditorButton;
    LoadPage(Page::Editor);
    OpenPanel(PanelKind::Controls);
}
void RadioChange(int radio) {
    int current=radio?g_model.bluetooth:g_model.wifi;
    if (current<0 || g_pending) return;
    if (!radio) {LoadPage(g_page,{},0,!current);RedrawPanel();return;}  // needs no radio access
    auto epoch=g_epoch;
    try {
        auto operation=radios::Radio::RequestAccessAsync();
        g_pending=true;
        operation.Completed([epoch,radio,current](auto const& op,auto) {
            bool allowed=false;
            try {allowed=op.GetResults()==radios::RadioAccessStatus::Allowed;} catch (...) {}
            ReturnResult([=] {
                if (epoch!=g_epoch) return;
                g_pending=false;
                if (allowed) LoadPage(g_page,{},radio,!current);
                else g_model.info=Tr(L"Radio access denied",L"Sem autorização para alterar o rádio");
                RedrawPanel();
            });
        });
    } catch (...) {g_pending=false;g_model.info=Tr(L"Radio unavailable",L"Rádio indisponível");}
    RedrawPanel();
}

std::wstring BatteryText() {
    if (!g_powerValid) return Tr(L"Power status unavailable", L"Estado da energia indisponível");
    if (!HasBattery()) return Tr(L"Plugged in",L"Ligado à corrente");
    std::wstring text = ChargeKnown() ? std::to_wstring(g_power.BatteryLifePercent)+L"%  ·  " : L"";
    if (g_power.BatteryFlag & 8) return text + Tr(L"Charging",L"A carregar");
    if (g_power.ACLineStatus==1) return text + Tr(L"Plugged in",L"Ligado à corrente");
    if (g_power.BatteryLifeTime != DWORD(-1)) {
        auto minutes = g_power.BatteryLifeTime/60;
        return text + std::to_wstring(minutes/60) + L"h " + TwoDigits(minutes%60) + L" min";
    }
    return text + Tr(L"On battery",L"Em bateria");
}

float PaintControls(bool draw,float left,float top,float width) {
    const float s=Geo().scale, x=left+16*s, w=width-32*s;
    float y=top+14*s;
    auto accent=AccentColour();
    auto label=[&](const std::wstring& str,float l,float t,float maxW,float h,float px,
                   D2D1_COLOR_F colour,int weight=500) {
        if (!draw) return;
        Text text;
        MakeText(text,str,px*s,weight,maxW);
        PaintText(text,l,InLine(t,h,text),colour);
    };
    winrt::com_ptr<IDWriteTextFormat> symbols;
    auto symbol=[&](WCHAR glyph,float cx,float cy,float size,D2D1_COLOR_F colour) {
        if (!draw || !g_dwrite) return;
        if (!symbols) {
            if (FAILED(g_dwrite->CreateTextFormat(L"Segoe Fluent Icons",nullptr,DWRITE_FONT_WEIGHT_NORMAL,
                DWRITE_FONT_STYLE_NORMAL,DWRITE_FONT_STRETCH_NORMAL,size*s,L"",symbols.put()))) return;
            symbols->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            symbols->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
        g_brush->SetColor(colour);
        g_rt->DrawText(&glyph,1,symbols.get(),D2D1::RectF(cx-14*s,cy-14*s,cx+14*s,cy+14*s),g_brush);
    };
    auto button=[&](int id,PCWSTR name,float l,float t,float bw,bool active=false) {
        if (!draw) return;
        auto r=D2D1::RectF(l,t,l+bw,t+36*s);
        AddHit(r,id);
        FillRounded(r,10*s,active?Alpha(accent,.24f):g_panelHover==id?Alpha(kFg,.13f):kInput);
        label(name,l+12*s,t,bw-22*s,36*s,12,kFg);
        if (active) FillRounded({l+bw/2-9*s,t+32*s,l+bw/2+9*s,t+34*s},s,accent);
    };
    if (g_banner && !g_model.rows.empty()) {
        const auto& row=g_model.rows.front();
        auto split=row.detail.find(L" · ");
        const String title=split==String::npos?row.name:row.detail.substr(0,split);
        const String body=split==String::npos?row.detail:row.detail.substr(split+3);
        float tx=left+74*s,tw=width-88*s;
        Text message;
        MakeText(message,body,14*s,500,tw,kWrap);
        float bodyH=std::min(message.height,36*s);
        float reveal=g_expansion.progress();
        float mainH=std::max(76*s,48*s+bodyH);
        float h=mainH+g_expansion.extra(s);
        if (!draw) return h;
        float cy=top+mainH/2;
        auto app=PlayerApp(row.key);
        if (photos::Draw(row,left+14*s,cy-24*s,48*s,true)) {
            // The sender's photo already includes the app badge.
        } else if (auto icon=IconFor(app,int(48*s))) {
            g_rt->DrawBitmap(icon,{left+14*s,cy-24*s,left+62*s,cy+24*s});
        } else {
            FillRounded({left+14*s,cy-24*s,left+62*s,cy+24*s},14*s,Alpha(accent,.15f));
            String initial=row.name.empty()?L"?":row.name.substr(0,1);
            CharUpperBuffW(initial.data(),1);
            Text letter;
            MakeText(letter,initial,18*s,600,48*s);
            PaintText(letter,left+38*s-letter.width/2,cy-letter.height/2,accent);
        }
        float close=left+width-26*s;
        label(title,tx,y,tw-76*s,19*s,15,kFg,600);
        label(Tr(L"now",L"agora"),close-50*s,y,38*s,19*s,12,kFaint);
        if (g_panelHover==BackHit) FillRounded({close-12*s,y-2*s,close+12*s,y+22*s},12*s,kHoverFill);
        label(L"×",close-5*s,y,16*s,19*s,16,kDim);
        g_rt->PushAxisAlignedClip({tx,y+21*s,tx+tw,y+21*s+bodyH},D2D1_ANTIALIAS_MODE_ALIASED);
        PaintText(message,tx,y+21*s,kDim);
        g_rt->PopAxisAlignedClip();
        AddHit({close-12*s,y-2*s,close+12*s,y+22*s},BackHit);
        if (reveal>.12f) {
            float alpha=std::clamp((reveal-.12f)/.88f,0.f,1.f);
            float actionY=top+h-40*s+6*s*(1-reveal);
            g_rt->PushAxisAlignedClip({tx,top+mainH-6*s,left+width,top+h},D2D1_ANTIALIAS_MODE_ALIASED);
            FillRounded({tx,actionY,tx+70*s,actionY+28*s},14*s,Alpha(accent,.13f*alpha));
            label(Tr(L"Open",L"Abrir"),tx+19*s,actionY,49*s,28*s,12,Alpha(accent,alpha),600);
            label(Tr(L"Clear",L"Limpar"),tx+86*s,actionY,76*s,28*s,12,Alpha(kDim,alpha),600);
            g_rt->PopAxisAlignedClip();
            if (reveal>=.9f) AddHit({tx+74*s,actionY,tx+145*s,actionY+28*s},RemoveBase);
        }
        AddHit({left,top,left+width,top+h},RowBase);
        return h;
    }
    if (g_page==Page::Tray) {
        const int slots=PageSize(Page::Tray);
        const int total=int(g_model.rows.size()),shown=std::min(slots,total-g_offset);
        if (draw) {
            FillRounded({x,y,x+28*s,y+28*s},8*s,Alpha(accent,.16f));
            ControlGlyph(TrayButton,{x+14*s,y+14*s},15*s,accent);
            auto refresh=D2D1::RectF(x+w-28*s,y,x+w,y+28*s);
            AddHit(refresh,ReloadHit);
            FillRounded(refresh,8*s,g_panelHover==ReloadHit?kHoverFill:kInput);
            symbol(0xE72C,x+w-14*s,y+14*s,14,kFg);
        }
        label(Tr(L"Tray icons",L"Ícones ocultos"),x+36*s,y,w-68*s,28*s,13,kFg,600);
        y+=38*s;
        float cell=w/5;
        for (int j=0;j<shown && draw;j++) {
            auto& item=g_model.rows[g_offset+j];
            float cx=x+(j%5+.5f)*cell,cy=y+(j/5+.5f)*cell;
            float hit=cell*.46f;
            auto rect=D2D1::RectF(cx-hit,cy-hit,cx+hit,cy+hit);
            AddHit(rect,RowBase+j);
            if (g_panelHover==RowBase+j) FillRounded(rect,10*s,kHoverFill);
            float d=10*s;
            auto target=D2D1::RectF(cx-d,cy-d,cx+d,cy+d);
            winrt::com_ptr<ID2D1Bitmap> bitmap;
            if (item.pixels.size()==48*48*4)
                g_rt->CreateBitmap(D2D1::SizeU(48,48),item.pixels.data(),48*4,
                    D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                                            D2D1_ALPHA_MODE_PREMULTIPLIED)),bitmap.put());
            if (bitmap) g_rt->DrawBitmap(bitmap.get(),target);
            else {
                DockApp app;
                app.icon=app.iconAlt=item.key;
                if (auto icon=IconFor(app,int(20*s))) g_rt->DrawBitmap(icon,target);
                else DrawIconPlaceholder(target);
            }
        }
        y+=((shown+4)/5)*cell+5*s;
        int hover=g_panelHover-RowBase;
        String hint=g_pending?Tr(L"Updating…",L"A atualizar…"):!g_model.info.empty()?g_model.info:
            hover>=0 && hover<shown?g_model.rows[g_offset+hover].name:
            !total?Tr(L"No icons available",L"Sem ícones disponíveis"):
            std::to_wstring(total)+Tr(L" apps",L" aplicações");
        label(hint,x+3*s,y,w-6*s,20*s,11.5f,kDim);
        y+=20*s;
        if (total>slots) {
            if (g_offset) button(PreviousHit,L"‹",x,y,48*s);
            if (g_offset+slots<total) button(MoreHit,L"›",x+w-48*s,y,48*s);
            y+=38*s;
        }
        return y+12*s-top;
    }
    bool home=g_page==Page::Home, editor=g_page==Page::Editor, notes=g_page==Page::Notices;
    bool sub=g_control==CenterButton && !home;
    PCWSTR title=editor?Tr(L"Widgets",L"Widgets"):notes?Tr(L"Notifications",L"Notificações"):
        g_page==Page::Wifi?L"Wi-Fi":g_page==Page::Bluetooth?L"Bluetooth":
        g_page==Page::Power?Tr(L"Battery & power",L"Bateria e energia"):
        g_page==Page::Outputs?Tr(L"Audio output",L"Saída de som"):Tr(L"Command Center",L"Centro de Controlo");
    auto round=[&](int id,float l,WCHAR glyph) {  // a small round button in the header
        if (!draw) return;
        AddHit({l,y,l+30*s,y+30*s},id);
        FillRounded({l,y,l+30*s,y+30*s},15*s,g_panelHover==id?Alpha(kFg,.13f):kInput);
        symbol(glyph,l+15*s,y+15*s,16,kFg);
    };
    auto toggle=[&](float right,float mid,bool on) {
        FillRounded({right-36*s,mid-10*s,right,mid+10*s},10*s,on?accent:kTrack);
        const float thumb=right-(on?10:26)*s;
        FillRounded({thumb-7*s,mid-7*s,thumb+7*s,mid+7*s},7*s,on?kOnAccent:kFg);
    };
    const bool radioPage=g_page==Page::Wifi || g_page==Page::Bluetooth;
    const int radio=g_page==Page::Wifi?g_model.wifi:g_model.bluetooth;
    if (sub && draw) {
        AddHit({x,y,x+30*s,y+30*s},BackHit);
        FillRounded({x,y,x+30*s,y+30*s},15*s,g_panelHover==BackHit?Alpha(kFg,.13f):kInput);
        label(L"‹",x+10*s,y,19*s,27*s,21,kFg);
    }
    label(title,x+(sub?40:2)*s,y,w-(sub?90:110)*s,30*s,15,kFg,600);
    if (home) {
        round(EditHit,x+w-30*s,0xE70F);
        if (draw && g_powerValid) {
            const bool percent=HasBattery() && ChargeKnown();
            auto r=D2D1::RectF(x+w-(percent?106:66)*s,y,x+w-36*s,y+30*s);
            AddHit(r,PowerHit);
            FillRounded(r,15*s,g_panelHover==PowerHit?Alpha(kFg,.13f):kInput);
            ControlGlyph(BatteryButton,{r.left+17*s,y+15*s},15*s,
                         HasBattery() && (g_power.BatteryFlag&8)?Rgba(48,209,88):kFg);
            if (percent) label(std::to_wstring(g_power.BatteryLifePercent)+L"%",r.left+31*s,y,38*s,30*s,12,kFg);
        }
    } else if (editor) round(ResetHit,x+w-30*s,0xE7A7);
    else if (radioPage && radio>=0 && draw) {
        AddHit({x+w-44*s,y,x+w,y+30*s},g_page==Page::Wifi?WifiToggle:BtToggle);
        toggle(x+w-2*s,y+15*s,radio==1);
    }
    y+=42*s;
    if (editor) {
        // Click shows or hides, dragging reorders; every change is applied and saved at once.
        PCWSTR widgets[]={Tr(L"Clock",L"Relógio"),Tr(L"Controls",L"Controlos"),Tr(L"Music",L"Música")};
        PCWSTR controls[]={Tr(L"Command Center",L"Centro de Controlo"),L"Volume",Tr(L"Battery",L"Bateria"),
            Tr(L"Notifications",L"Notificações"),Tr(L"Tray icons",L"Ícones ocultos")};
        for (int i=0;i<3;i++) {
            const int key=g_edit.order[i];
            const bool on=!(g_edit.mask&(1<<key));
            if (draw) {
                auto r=D2D1::RectF(x,y,x+w,y+38*s);
                FillRounded(r,11*s,g_dragRow>=0 && g_insert==i?Alpha(accent,.28f):
                            g_panelHover==DragBase+i?kHoverFill:kInput);
                AddHit(r,DragBase+i);
                label(widgets[key],x+14*s,y,w-70*s,38*s,12.5f,on?kFg:kDim);
                toggle(x+w-12*s,y+19*s,on);
            }
            y+=43*s;
        }
        y+=5*s;
        const float cell=(w-32*s)/5;
        String hint=Tr(L"Click to show or hide · drag to reorder",L"Clica para mostrar · arrasta para ordenar");
        if (g_panelHover==ResetHit) hint=Tr(L"Back to the mod's settings",L"Voltar às opções do mod");
        for (int i=0;i<5;i++) {
            const int key=g_edit.buttons[i];
            const bool on=i<g_edit.count;
            const int id=(on?DragBase:ToggleBase)+3+i;
            if (g_panelHover==id) hint=controls[key];
            if (!draw) continue;
            const float l=x+i*(cell+8*s);
            auto r=D2D1::RectF(l,y,l+cell,y+44*s);
            AddHit(r,id);
            if (g_dragRow>=0 && g_insert==3+i) FillRounded(r,12*s,Alpha(accent,.45f));
            else if (on) FillRounded(r,12*s,Alpha(accent,g_panelHover==id?.34f:.24f));
            else {
                if (g_panelHover==id) FillRounded(r,12*s,kInput);
                StrokeRounded(r,12*s,kTrack);
            }
            ControlGlyph(key,{l+cell/2,y+22*s},18*s,on?kFg:kFaint);
        }
        y+=50*s;
        if (!g_model.info.empty()) hint=g_model.info;
        if (draw) {
            Text text;
            MakeText(text,hint,11.5f*s,500,w);
            PaintText(text,x+(w-text.width)/2,InLine(y,20*s,text),kDim);
        }
        return y+30*s-top;
    }
    if ((g_pending && !home && g_model.rows.empty()) || !g_model.info.empty()) {
        label(g_pending?Tr(L"Updating…",L"A atualizar…"):g_model.info,x,y,w,18*s,11.5f,kDim);
        y+=23*s;
    }
    if (home) {
        const float col=w/4;
        // A round switch with its name under it. detail: what the name opens (0 = same as the circle).
        auto round4=[&](int i,int id,int detail,const String& name,int state,WCHAR glyph) {
            if (!draw) return;
            const float cx=x+col*(i+.5f);
            const bool on=state==1;
            if (state>=0 || detail) AddHit({cx-23*s,y,cx+23*s,y+46*s},state>=0?id:detail);
            AddHit({cx-col/2,y+46*s,cx+col/2,y+70*s},detail?detail:id);
            const bool hover=g_panelHover==id;
            FillRounded({cx-22*s,y,cx+22*s,y+44*s},22*s,on?Alpha(accent,hover?.85f:1):hover?Alpha(kFg,.13f):kInput);
            symbol(glyph,cx,y+22*s,16,on?kOnAccent:state<0?kFaint:kFg);
            Text text;
            MakeText(text,name,11*s,500,col-(detail?14:2)*s);
            auto colour=detail && g_panelHover==detail?kFg:kDim;
            const float l=cx-(text.width+(detail?8*s:0))/2;
            PaintText(text,l,InLine(y+48*s,20*s,text),colour);
            if (detail) label(L"›",l+text.width+3*s,y+47*s,9*s,19*s,13,colour);
        };
        round4(0,WifiToggle,WifiHit,L"Wi-Fi",g_model.wifi,0xE701);
        round4(1,BtToggle,BluetoothHit,L"Bluetooth",g_model.bluetooth,0xE702);
        round4(2,QuietHit,0,Tr(L"Quiet",L"Silêncio"),g_model.quiet,0xE708);
        round4(3,AwakeHit,0,Tr(L"Awake",L"Acordado"),g_keepAwake,0xE7E8);
        y+=80*s;
        // Volume and brightness: one card, one line each. No brightness line when it cannot change.
        const int b=g_model.brightness;
        const bool light=b>=0 || g_pending;
        const float row=40*s;
        if (draw) FillRounded({x,y,x+w,y+row*(light?2:1)},14*s,kInput);
        auto slider=[&](float level,D2D1_RECT_F& track,int id,D2D1_COLOR_F fill) {
            float l=x+48*s,r=x+w-38*s,mid=y+row/2,thumb=l+(r-l)*level;
            track={l,y+4*s,r,y+row-4*s};
            AddHit({l-7*s,y+4*s,r+7*s,y+row-4*s},id);
            FillRounded({l,mid-2*s,r,mid+2*s},2*s,kTrack);
            FillRounded({l,mid-2*s,thumb,mid+2*s},2*s,fill);
            FillRounded({thumb-6*s,mid-6*s,thumb+6*s,mid+6*s},6*s,kFg);
        };
        if (draw) {
            AddHit({x+w-30*s,y,x+w,y+row},SoundHit);
            label(L"›",x+w-20*s,y,15*s,row-2*s,18,g_panelHover==SoundHit?kFg:kDim);
            if (g_audioReady) {
                auto mute=D2D1::RectF(x+6*s,y+4*s,x+38*s,y+36*s);
                AddHit(mute,MuteHit);
                if (g_panelHover==MuteHit) FillRounded(mute,16*s,kHoverFill);
                ControlGlyph(VolumeButton,{x+22*s,y+row/2},16*s,g_muted?Rgba(255,69,58):kFg);
                slider(g_level,g_levelTrack,LevelHit,g_muted?kDim:accent);
            } else label(Tr(L"No audio output",L"Sem saída de áudio"),x+14*s,y,w-50*s,row,12,kDim);
        }
        y+=row;
        if (light) {
            if (draw) {
                symbol(0xE706,x+22*s,y+row/2,16,b<0?kDim:kFg);
                if (b>=0) slider(b/100.0f,g_lightTrack,BrightHit,accent);
            }
            y+=row;
        }
        return y+16*s-top;
    }
    if (g_page==Page::Outputs) {
        if (draw) FillRounded({x,y,x+w,y+(g_audioReady?65:34)*s},12*s,kInput);
        y+=7*s;
        label(g_audioReady?g_outputName:Tr(L"No audio output",L"Sem saída de áudio"),x+12*s,y,w-78*s,20*s,12,kFg);
        if (g_audioReady) {
            label(std::to_wstring(std::lround(100*g_level))+L"%",x+w-56*s,y,50*s,20*s,12,kDim);
            y+=21*s;
            if (draw) {
                auto mute=D2D1::RectF(x+5*s,y,x+37*s,y+32*s);
                AddHit(mute,MuteHit);
                if (g_panelHover==MuteHit) FillRounded(mute,9*s,kHoverFill);
                ControlGlyph(VolumeButton,{x+21*s,y+16*s},16*s,g_muted?Rgba(255,69,58):kFg);
                float l=x+46*s,r=x+w-18*s,mid=y+16*s,thumb=l+(r-l)*g_level;
                g_levelTrack={l,y,r,y+32*s};
                AddHit({l-7*s,y,r+7*s,y+32*s},LevelHit);
                FillRounded({l,mid-2*s,r,mid+2*s},2*s,kTrack);
                FillRounded({l,mid-2*s,thumb,mid+2*s},2*s,g_muted?kDim:accent);
                FillRounded({thumb-6*s,mid-6*s,thumb+6*s,mid+6*s},6*s,kFg);
            }
            y+=10*s;
        }
        y+=35*s;
    }
    if (g_page==Page::Power) {
        label(BatteryText(),x,y,w,22*s,13,kFg);
        y+=27*s;
        label(Tr(L"Power plans",L"Planos de energia"),x,y,w,22*s,12,kDim);
        y+=26*s;
    }
    int total=int(g_model.rows.size());
    if (notes) {
        bool dual=total || g_model.consent;
        float half=(w-8*s)/2;
        button(NativeNoticesHit,Tr(L"Windows panel",L"Painel do Windows"),x,y,dual?half:w);
        if (dual) button(total?ClearHit:ConsentHit,total?Tr(L"Clear all",L"Limpar tudo"):
            Tr(L"Allow access",L"Autorizar"),x+half+8*s,y,half);
        y+=46*s;
    }
    if (!total && !g_pending && g_model.info.empty()) {
        label(notes?Tr(L"You're all caught up",L"Não há notificações novas"):
              radioPage && radio==0?Tr(L"Turned off",L"Desligado"):
              Tr(L"No items",L"Sem elementos"),x,y,w,28*s,13,kDim);
        y+=32*s;
    }
    int pageSize=PageSize(g_page);
    for (int i=g_offset;i<std::min(total,g_offset+pageSize);++i) {
        auto& item=g_model.rows[i];
        int j=i-g_offset;
        if (notes && (!j || item.key!=g_model.rows[i-1].key || item.name!=g_model.rows[i-1].name)) {
            if (draw) {
                auto app=PlayerApp(item.key);
                if (auto icon=IconFor(app,int(18*s)))
                    g_rt->DrawBitmap(icon,{x,y+5*s,x+18*s,y+23*s});
                else ControlGlyph(NoticesButton,{x+9*s,y+14*s},15*s,accent);
                AddHit({x+w-54*s,y,x+w,y+28*s},GroupBase+j);
            }
            label(item.name,x+24*s,y,w-80*s,28*s,12,kFg,600);
            label(Tr(L"Clear",L"Limpar"),x+w-50*s,y,50*s,28*s,11,kDim);
            y+=29*s;
        }
        float h=notes?54*s:item.detail.empty()?36*s:46*s;
        if (draw) {
            auto r=D2D1::RectF(x,y,x+w,y+h);
            FillRounded(r,10*s,item.active?Alpha(accent,.2f):g_panelHover==RowBase+j?kHoverFill:kInput);
            if (notes) {
                AddHit({r.right-35*s,y,r.right,r.bottom},RemoveBase+j);
                label(L"×",r.right-25*s,y,22*s,h,16,kDim);
            }
            AddHit(r,RowBase+j);
            if (notes) {
                auto split=item.detail.find(L" · ");
                float inset=photos::Draw(item,x+9*s,y+10*s,34*s,false)?43*s:0;
                label(item.detail.substr(0,split),x+11*s+inset,y+4*s,w-49*s-inset,22*s,12,kFg,600);
                if (split!=String::npos) label(item.detail.substr(split+3),x+11*s+inset,y+25*s,w-49*s-inset,21*s,11.5f,kDim);
            } else {
                // The network in use disconnects on click, one without a profile opens Settings.
                const bool wifi=g_page==Page::Wifi,hover=g_panelHover==RowBase+j;
                PCWSTR action=!wifi || !hover?nullptr:item.active?Tr(L"Disconnect",L"Desligar"):
                    item.key.empty()?Tr(L"Settings",L"Definições"):nullptr;
                if (wifi) symbol(item.signal>=75?0xE701:item.signal>=50?0xE874:item.signal>=25?0xE873:0xE872,
                                 x+20*s,y+h/2,16,item.active?accent:kFg);
                if (action) {
                    Text text;
                    MakeText(text,action,11.5f*s,500,76*s);
                    PaintText(text,x+w-12*s-text.width,InLine(y,h,text),kDim);
                }
                else if (item.active) label(L"✓",x+w-26*s,y,22*s,h,14,accent);
                label(item.name,x+(wifi?38:12)*s,item.detail.empty()?y:y+3*s,w-(wifi?118:42)*s,item.detail.empty()?h:22*s,12.5f,kFg);
                if (!item.detail.empty()) label(item.detail,x+11*s,y+24*s,w-40*s,18*s,11,kDim);
            }
        }
        y+=h+5*s;
    }
    if (total>pageSize) {
        if (g_offset) button(PreviousHit,L"‹",x,y,48*s);
        label(std::to_wstring(g_offset+1)+L" – "+std::to_wstring(std::min(total,g_offset+pageSize))+
              L" / "+std::to_wstring(total),x+w/2-39*s,y,95*s,36*s,12,kDim);
        if (g_offset+pageSize<total) button(MoreHit,L"›",x+w-48*s,y,48*s);
        y+=39*s;
    }
    return y+12*s-top;
}

void DragLevel(int x) {
    float width=g_levelTrack.right-g_levelTrack.left;
    if (width>0) SetLevel((x-g_levelTrack.left)/width);
}

float PaintPanelContent(bool draw, float left, float top, float width) {
    g_panelHits.clear();
    if (g_panel == PanelKind::Controls) return PaintControls(draw,left,top,width);
    return g_panel == PanelKind::Clock ? PaintClockPanel(draw, left, top, width)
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
    int width = g_panel==PanelKind::Clock ? 300 : 320;
    if (g_panel==PanelKind::Controls)
        width = g_page==Page::Tray ? 242 : g_page==Page::Notices ? 360 : g_control==VolumeButton ? 330 : 320;
    if (g_banner) width=380;
    f.cardW = std::round(width*s);
    f.side = std::round(22 * s);
    f.above = std::round(12 * s);
    f.below = std::round(30 * s);
    f.cardH = std::ceil(PaintPanelContent(false, f.side, f.above, f.cardW));
    // Reserve the entire animation in one bitmap and keep the bottom edge anchored.
    if (g_banner) f.above+=g_expansion.padding(s);
    f.winW = static_cast<int>(f.cardW + 2 * f.side);
    f.winH = static_cast<int>(f.cardH + f.above + f.below);
    return f;
}

// Draws the open panel into its DIB. The card's corners follow the dock's radius setting.
D2D1_RECT_F g_panelCard{};  // the card inside the panel window (for the glass)
float g_panelRadius = 0;
GlassShape g_panelGlass;
bool PaintPanelSurface(const PanelFrame& f) {
    const float s = Geo().scale;
    const D2D1_RECT_F card = D2D1::RectF(f.side, f.above, f.side + f.cardW, f.above + f.cardH);
    const float radius = g_banner ? 16*s : std::fmin(16.0f * (g_settings.radius / 18.0f) * s, f.cardW / 2);
    g_panelCard = card;
    g_panelRadius = radius;
    for (int attempt = 0; attempt < 2; ++attempt) {
        if (!EnsureSurface(g_panelSurface, f.winW, f.winH) || !EnsureRenderTarget()) {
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
        {
            OutsideOnly outside(card, radius, g_theme.glass);
            constexpr int kLayers = 8;
            for (int i = 0; i < kLayers; ++i) {
                const float grow = (i + 1) * 2.4f * s;
                FillRounded(D2D1::RectF(card.left - grow * 0.6f, card.top + 6 * s - grow * 0.3f,
                                        card.right + grow * 0.6f, card.bottom + 6 * s + grow),
                            radius + grow, Rgba(0, 0, 0, 0.11f * (1.0f - static_cast<float>(i) / kLayers)));
            }
        }
        D2D1_COLOR_F album{};
        bool tint = g_panel == PanelKind::Music && AlbumColour(&album, true);
        FillRounded(card, radius, tint ? Mix(album, kCard, .18f) : kCard);
        StrokeRounded(card, radius, tint ? Alpha(album,.38f) : kCardLine);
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

// Animate the existing layered-window bitmap. No extra drawing and no timer when idle.
constexpr UINT_PTR kFadeTimer=70,kBannerTimer=71;
struct Fade {
    ULONGLONG start=0;
    float opacity=1, initial=0, travel=0;
    bool out=false;
};
Fade g_fade;
bool AnimationEnabled() {
    BOOL enabled=TRUE;
    return g_settings.animations && SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION,0,&enabled,0) && enabled;
}
void ExpandBanner(bool open) {
    auto& motion=g_expansion;
    if (!g_banner || motion.opening==open) return;
    motion.opening=open;
    motion.last=GetTickCount64();
    if (!AnimationEnabled() || !SetTimer(g_panelWnd,kExpandTimer,15,nullptr)) {
        KillTimer(g_panelWnd,kExpandTimer);
        motion.phase=open?1.f:0.f;
    }
}
void ExpansionTick(ULONGLONG now) {
    if (!g_banner) return;
    auto& motion=g_expansion;
    float dt=float(now-motion.last);
    motion.last=now;
    motion.phase=std::clamp(motion.phase+dt/(motion.opening?210.f:-165.f),0.f,1.f);
    if (motion.phase==(motion.opening?1.f:0.f)) KillTimer(g_panelWnd,kExpandTimer);
    RedrawPanel();
}
void PresentPanel() {
    if (!g_panelWnd || !g_panelSurface.dib) return;
    POINT src{},pos=g_panelPos;
    pos.y+=LONG(std::lround((1-g_fade.opacity)*g_fade.travel));
    SIZE size{g_panelSurface.w,g_panelSurface.h};
    BLENDFUNCTION blend{AC_SRC_OVER,0,BYTE(std::lround(255*g_fade.opacity)),AC_SRC_ALPHA};
    if (!UpdateLayeredWindow(g_panelWnd,nullptr,&pos,&size,g_panelSurface.dc,&src,0,&blend,ULW_ALPHA))
        Wh_Log(L"Panel: UpdateLayeredWindow failed (%lu)",GetLastError());
    SetGlass(g_panelWnd,g_panelGlass,g_theme.glass,GlassRect(g_panelCard),int(std::lround(g_panelRadius)),
             &pos,g_fade.opacity);
}
float Ease(float t,bool out,float initial) {
    t=std::clamp(t,0.f,1.f);
    return out ? initial*(1-t*t) : 1-(1-t)*(1-t)*(1-t);
}
void FadeTick() {
    if (!g_fade.start) return;
    float elapsed=float(GetTickCount64()-g_fade.start);
    float t=elapsed/(g_fade.out?135.f:g_fade.travel>0?215.f:155.f);
    g_fade.opacity=Ease(t,g_fade.out,g_fade.initial);
    PresentPanel();
    if (t>=1) {
        KillTimer(g_panelWnd,kFadeTimer);
        g_fade.start=0;
        if (g_fade.out) {ShowWindow(g_panelWnd,SW_HIDE); HideGlass(g_panelGlass);}
    }
}
void BeginFade(bool out,bool slide) {
    KillTimer(g_panelWnd,kFadeTimer);
    g_fade.out=out;
    g_fade.initial=out?g_fade.opacity:0;
    g_fade.travel=slide?18*Geo().scale:0;
    if (AnimationEnabled() && (!out || g_fade.initial>0) && SetTimer(g_panelWnd,kFadeTimer,15,nullptr)) {
        g_fade.start=GetTickCount64();
        g_fade.opacity=g_fade.initial;
    } else {
        g_fade.start=0;
        g_fade.opacity=out?0:1;
        if (out) {ShowWindow(g_panelWnd,SW_HIDE); HideGlass(g_panelGlass);}
    }
}

// Measures, places (centred over its tile, inside the screen) and draws the open panel.
LONG ToastCenter() {
    return Geo().shown.x+std::lround((Geo().bar.left+Geo().bar.right)*.5f);
}
LONG ToastBottom() {
    return Geo().shown.y+std::lround(Geo().bar.top-16*Geo().scale);
}
// A separate click-through window keeps sliders usable while their values change.
constexpr UINT_PTR kFeedbackFrame=22,kFeedbackEnd=23,kBluetoothPoll=24;
struct FeedbackState {
    HWND wnd=nullptr;
    Surface image;
    ULONGLONG start=0;
    bool leaving=false;
    float opacity=0,from=0;
    GlassShape glass;  // the pill's own glass (Glass themes)
    D2D1_RECT_F pill{};
} g_feedback;

void PlaceFeedback() {
    auto& h=g_feedback;
    if (!h.wnd || !h.image.dib) return;
    float s=Geo().scale;
    LONG x=ToastCenter()-h.image.w/2,bottom=ToastBottom();
    if (g_panel!=PanelKind::None && g_panelSurface.dib &&
        x<g_panelPos.x+g_panelSurface.w && x+h.image.w>g_panelPos.x)
        bottom=std::min(bottom,g_panelPos.y+std::lround(2*s+(g_banner?g_expansion.padding(s):0)));
    POINT pos{x,bottom-std::lround(64*s)+std::lround((1-h.opacity)*14*s)},src{};
    SIZE size{h.image.w,h.image.h};
    BLENDFUNCTION blend{AC_SRC_OVER,0,BYTE(std::lround(255*h.opacity)),AC_SRC_ALPHA};
    UpdateLayeredWindow(h.wnd,nullptr,&pos,&size,h.image.dc,&src,0,&blend,ULW_ALPHA);
    SetGlass(h.wnd,h.glass,g_theme.glass,GlassRect(h.pill),int(std::lround(22*s)),&pos,h.opacity);
}
void FeedbackFrame() {
    auto& h=g_feedback;
    float t=AnimationEnabled()?float(GetTickCount64()-h.start)/(h.leaving?135.f:190.f):1;
    h.opacity=h.leaving?Ease(t,true,h.from):h.from+(1-h.from)*Ease(t,false,0);
    PlaceFeedback();
    if (t>=1) {
        KillTimer(g_wnd.load(),kFeedbackFrame);
        if (h.leaving && h.wnd) {ShowWindow(h.wnd,SW_HIDE); HideGlass(h.glass);}
    }
}
void StopFeedback() {
    if (auto wnd=g_wnd.load()) {
        KillTimer(wnd,kFeedbackFrame);
        KillTimer(wnd,kFeedbackEnd);
    }
    DropGlass(g_feedback.glass);
    if (g_feedback.wnd) DestroyWindow(g_feedback.wnd);
    ReleaseSurface(g_feedback.image);
    g_feedback={};
}
void ShowFeedback(Feedback kind,int value,const String& device) {
    if (!g_haveGeo || g_fullscreen || g_settings.hidden[kTileControls] || !g_wnd.load()) return;
    bool bt=kind==Feedback::Bluetooth;
    if (bt && (!g_settings.showBanners || QuietHours(false)>0)) return;
    auto& h=g_feedback;
    if (!h.wnd) h.wnd=CreateWindowExW(WS_EX_LAYERED|WS_EX_TOOLWINDOW|WS_EX_TOPMOST|
        WS_EX_NOACTIVATE|WS_EX_TRANSPARENT,L"STATIC",L"",WS_POPUP,0,0,1,1,nullptr,nullptr,ThisModule(),nullptr);
    if (!h.wnd) return;
    float s=Geo().scale;
    Text title,detail;
    bool mute=kind==Feedback::Volume && g_muted;
    if (bt) {
        MakeText(title,Tr(L"Connected",L"Ligado"),13*s,600,100*s);
        MakeText(detail,device,13*s,500,200*s);
    } else MakeText(detail,mute?Tr(L"Muted",L"Mudo"):std::to_wstring(value)+L"%",13*s,600,52*s,kTabular);
    float w=bt?std::ceil(73*s+title.width+detail.width):262*s;
    int iw=int(std::ceil(w+32*s)),ih=int(std::ceil(76*s));
    if (!EnsureSurface(h.image,iw,ih) || !EnsureRenderTarget()) return;
    RECT bounds{0,0,iw,ih};
    if (FAILED(g_rt->BindDC(h.image.dc,&bounds))) return;
    g_rt->BeginDraw();
    g_rt->SetTransform(D2D1::Matrix3x2F::Identity());
    g_rt->Clear(D2D1::ColorF(0,0,0,0));
    float l=16*s,t=12*s,cy=t+22*s,cx=l+26*s;
    h.pill={l,t,l+w,t+44*s};
    {
        OutsideOnly outside(h.pill,22*s,g_theme.glass);
        for (int i=1;i<=7;++i) {
            float d=i*1.6f*s;
            FillRounded({l-d,t+4*s-d,l+w+d,t+48*s+d},22*s+d,Rgba(0,0,0,.065f));
        }
    }
    FillRounded({l,t,l+w,t+44*s},22*s,kCard);
    StrokeRounded({l,t,l+w,t+44*s},22*s,kCardLine);
    auto accent=AccentColour();
    if (bt) {
        auto line=[&](float x,float y,float a,float b){
            g_rt->DrawLine({cx+x*s,cy+y*s},{cx+a*s,cy+b*s},g_brush,1.8f*s);
        };
        g_brush->SetColor(accent);
        line(-6,-5,5,5);line(5,5,0,10);line(0,10,0,-10);line(0,-10,5,-5);line(5,-5,-6,5);
        PaintText(title,l+47*s,cy-title.height/2,kFg);
        PaintText(detail,l+57*s+title.width,cy-detail.height/2,kDim);
    } else {
        if (kind==Feedback::Volume) ControlGlyph(VolumeButton,{cx,cy},20*s,mute?kDim:accent);
        else {
            g_brush->SetColor(accent);
            g_rt->DrawEllipse(D2D1::Ellipse({cx,cy},4.6f*s,4.6f*s),g_brush,1.8f*s);
            for (int i=0;i<8;i++) {
                float dx=s*std::cos(i*.785398f),dy=s*std::sin(i*.785398f);
                g_rt->DrawLine({cx+7*dx,cy+7*dy},{cx+10*dx,cy+10*dy},g_brush,1.7f*s);
            }
        }
        float a=l+47*s,b=l+w-64*s;
        FillRounded({a,cy-3*s,b,cy+3*s},3*s,kTrack);
        if (!mute && value>0) FillRounded({a,cy-3*s,a+(b-a)*value/100,cy+3*s},3*s,accent);
        PaintText(detail,l+w-16*s-detail.width,cy-detail.height/2,kFg);
    }
    if (FAILED(g_rt->EndDraw())) { DropRenderTarget(); return; }
    HWND wnd=g_wnd.load();
    if (!IsWindowVisible(h.wnd) || h.leaving) {
        h.start=GetTickCount64(); h.from=h.opacity; h.leaving=false;
        SetTimer(wnd,kFeedbackFrame,15,nullptr);
    }
    FeedbackFrame();
    SetWindowPos(h.wnd,HWND_TOPMOST,0,0,0,0,SWP_NOACTIVATE|SWP_NOMOVE|SWP_NOSIZE|SWP_SHOWWINDOW);
    PlaceFeedback();  // the glass goes back under the indicator
    SetTimer(wnd,kFeedbackEnd,bt?3500:1500,nullptr);
}
// Compare paired devices on the worker, using the same merged classic/LE list as the panel.
bool g_btBusy=false,g_btReady=false;
unsigned g_btEpoch=0;
std::vector<String> g_connected;
std::deque<String> g_connections;
void NextConnection() {
    if (g_connections.empty() || (g_feedback.wnd && IsWindowVisible(g_feedback.wnd))) return;
    auto name=std::move(g_connections.front());
    g_connections.pop_front();
    ShowFeedback(Feedback::Bluetooth,0,name);
}
void CheckConnections() {
    if (g_btBusy || g_settings.hidden[kTileControls] || !g_settings.showBanners) return;
    g_btBusy=Enqueue([epoch=g_btEpoch]{
        Model devices;
        bool ok=false;
        try { BluetoothList(devices); ok=true; } catch (...) {}
        ReturnResult([epoch,ok,devices=std::move(devices)]() mutable {
            if (epoch!=g_btEpoch) return;
            g_btBusy=false;
            if (!ok) return;
            std::vector<String> names;
            for (auto& row:devices.rows) if (row.active) names.push_back(row.name);
            if (g_btReady && !g_fullscreen) for (auto& name:names) {
                if (std::find(g_connected.begin(),g_connected.end(),name)==g_connected.end())
                    g_connections.push_back(name);
            }
            std::erase_if(g_connections,[&](auto& n){return std::find(names.begin(),names.end(),n)==names.end();});
            g_btReady=true;
            g_connected=std::move(names);
            if (g_panel==PanelKind::Controls && g_page==Page::Bluetooth && !g_pending &&
                g_model.bluetooth==1 && g_panelPress==kHitNone) {
                g_model.rows=std::move(devices.rows);
                if (g_offset>=int(g_model.rows.size())) g_offset=0;
                RedrawPanel();
            }
            NextConnection();
        });
    });
}
// Windows tells us when a paired device connects or disconnects (a DeviceWatcher per list,
// asking for IsConnected so its changes raise Updated); then the list is read once, 300 ms
// after the last change. Nothing runs while nothing changes.
constexpr UINT kWmBluetooth = WM_APP + 17;
struct BtWatch {
    winrt::Windows::Devices::Enumeration::DeviceWatcher watcher{nullptr};
    winrt::event_token added{},updated{},removed{};
};
[[clang::no_destroy]] std::vector<BtWatch> g_btWatches;
void StopBluetoothWatch() {
    for (auto& w:g_btWatches) {
        try {
            w.watcher.Added(w.added);
            w.watcher.Updated(w.updated);
            w.watcher.Removed(w.removed);
            auto status=w.watcher.Status();
            using St=winrt::Windows::Devices::Enumeration::DeviceWatcherStatus;
            if (status==St::Started || status==St::EnumerationCompleted) w.watcher.Stop();
        } catch (...) {}
    }
    g_btWatches.clear();
}
bool StartBluetoothWatch() {
    namespace bt=winrt::Windows::Devices::Bluetooth;
    namespace en=winrt::Windows::Devices::Enumeration;
    auto changed=[](auto const&,auto const&) {
        if (auto h=g_wnd.load()) PostMessageW(h,kWmBluetooth,0,0);
    };
    try {
        auto props=winrt::single_threaded_vector<winrt::hstring>({L"System.Devices.Aep.IsConnected"});
        for (auto selector:{bt::BluetoothDevice::GetDeviceSelectorFromPairingState(true),
                            bt::BluetoothLEDevice::GetDeviceSelectorFromPairingState(true)}) {
            BtWatch w;
            w.watcher=en::DeviceInformation::CreateWatcher(selector,props,en::DeviceInformationKind::AssociationEndpoint);
            w.added=w.watcher.Added(changed);
            w.updated=w.watcher.Updated(changed);
            w.removed=w.watcher.Removed(changed);
            w.watcher.Start();
            g_btWatches.push_back(std::move(w));
        }
        return true;
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"Bluetooth: no device watcher (0x%08lX); connection banners need a look every 3 s",
               static_cast<unsigned long>(e.code()));
    } catch (...) {
        Wh_Log(L"Bluetooth: no device watcher; connection banners need a look every 3 s");
    }
    StopBluetoothWatch();
    return false;
}
void WatchConnections(bool enable) {
    ++g_btEpoch;
    g_btReady=g_btBusy=false;
    g_connected.clear();
    g_connections.clear();
    StopBluetoothWatch();
    if (auto wnd=g_wnd.load()) {
        KillTimer(wnd,kBluetoothPoll);
        if (enable && !g_settings.hidden[kTileControls] && g_settings.showBanners) {
            // Only if Windows cannot tell us: then a look every 3 s.
            if (!StartBluetoothWatch()) SetTimer(wnd,kBluetoothPoll,3000,nullptr);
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
    auto tile = Geo().tiles[g_panel == PanelKind::Clock ? kTileClock : kTileMusic];
    if (g_panel==PanelKind::Controls && g_page==Page::Editor) tile=Geo().bar;
    else if (g_panel==PanelKind::Controls) {
        auto& order=g_settings.controls;
        auto found=std::find(order.begin(),order.end(),g_control);
        if (found==order.end()) return;
        tile=ControlRect(static_cast<int>(found-order.begin()));
    }
    const LONG margin = static_cast<LONG>(std::lround(8 * s));
    LONG cardLeft = Geo().shown.x + static_cast<LONG>((tile.left + tile.right) / 2 - f.cardW / 2);
    if (g_banner) cardLeft=ToastCenter()-std::lround(f.cardW/2);
    cardLeft = std::clamp(cardLeft, Geo().monitor.left + margin,
                          std::max(Geo().monitor.left + margin,
                                   Geo().monitor.right - margin - static_cast<LONG>(f.cardW)));
    const LONG cardBottom = g_banner ? ToastBottom() : Geo().shown.y + static_cast<LONG>(Geo().bar.top) - margin;
    g_panelPos = POINT{cardLeft - static_cast<LONG>(f.side),
                       cardBottom - static_cast<LONG>(f.cardH) - static_cast<LONG>(f.above)};
    if (!PaintPanelSurface(f)) {
        return;
    }
    PresentPanel();
    if (g_feedback.wnd && IsWindowVisible(g_feedback.wnd)) PlaceFeedback();
}

// ---- The clock's second ----
//
// One timer, set each time for the next whole second (or the next minute when nothing on screen
// shows seconds). Off while the dock is hidden and no panel is open.

bool WantsSeconds() {
    if (g_panel == PanelKind::Clock) {
        return true;
    }
    const bool shown = DockShown();
    if (shown && !g_settings.hidden[kTileClock] && g_settings.secondsRing) {
        return true;
    }
    return ProgressMoving() && ((shown && !g_settings.hidden[kTileMusic] &&
        g_settings.format != Settings::Compact) || g_panel == PanelKind::Music);
}

void ScheduleTick() {
    HWND wnd = g_wnd.load();
    if (!wnd) {
        return;
    }
    if (g_panel != PanelKind::Clock && g_panel != PanelKind::Music &&
        (!DockShown() || (g_settings.hidden[kTileClock] && !WantsSeconds()))) {
        KillTimer(wnd, kTimerTick);
        return;
    }
    SYSTEMTIME st;
    GetLocalTime(&st);
    UINT ms = 1000 - st.wMilliseconds;
    if (!WantsSeconds()) {
        ms += (59 - st.wSecond) * 1000;
    }
    SetTimer(wnd, kTimerTick, ms + 15, nullptr);  // just after the boundary, never before
}

void OnTick() {
    const SYSTEMTIME before = g_now;
    GetLocalTime(&g_now);
    const bool minute = before.wMinute != g_now.wMinute || before.wHour != g_now.wHour ||
                        before.wDay != g_now.wDay;
    if (DockShown()) {
        RedrawTiles(g_settings.secondsRing || minute, ProgressMoving() && g_settings.format != Settings::Compact);
    }
    if (g_panel == PanelKind::Clock || (g_panel == PanelKind::Music && (ProgressMoving() || minute))) {
        RedrawPanel();
    }
    ScheduleTick();
}

// ---- Panel window ----

void ClosePanel() {
    if (g_panel == PanelKind::None) {
        return;
    }
    const bool slide=g_panel==PanelKind::Controls && g_page==Page::Notices;
    KillTimer(g_panelWnd,kBannerTimer);
    KillTimer(g_panelWnd,kExpandTimer);
    g_expansion={};
    g_banner=false;
    ++g_epoch;
    g_model={};
    g_page=Page::Home;
    g_pending=false;
    g_offset=0;
    KillTimer(g_wnd.load(),kRefreshDevices);
    if (g_dragRow>=0 || g_dragLight) {
        g_dragRow=g_insert=-1;
        g_dragLight=false;
        if (GetCapture()==g_panelWnd) ReleaseCapture();
    }
    g_panel = PanelKind::None;  // first: hiding it deactivates it, which calls us again
    if (g_feedback.wnd && IsWindowVisible(g_feedback.wnd)) PlaceFeedback();
    if (g_seeking || g_dragLevel) {
        g_seeking = g_dragLevel = false;
        ReleaseCapture();
    }
    if (g_panelWnd) BeginFade(true,slide);
    ScheduleTick();
    HWND wnd = g_wnd.load();
    if (wnd && g_settings.autoHide && !CursorOverDock()) {
        SetTimer(wnd, kTimerHide, kHideDelayMs, nullptr);
    }
}

void OnPanelAction(int id) {
    if (g_panel==PanelKind::Controls) {
        if (g_banner && (id==RemoveBase || id==BackHit) && !g_model.rows.empty()) {
            Entry item=g_model.rows.front();
            ClosePanel();
            Enqueue([item]{
                Model ignored;
                try { ReadNotices(ignored,{item}); } catch (...) {}
                ReturnResult([]{ RefreshBadge(); });
            });
            return;
        }
        if (g_banner && id!=RowBase) return;
        if (id==BackHit) { Go(Page::Home); return; }
        if (id==EditHit) { ShowEditor(); return; }
        if (id==NativeNoticesHit) {ClosePanel(); PressKeys({VK_LWIN,'N'}); return;}
        if (id==MuteHit) {
            if (g_audioReady && FAILED(g_volume->SetMute(!g_muted,nullptr))) Wh_Log(L"Controls: mute failed");
            return;
        }
        if (g_pending && id!=SoundHit && id!=PowerHit && id!=WifiHit && id!=BluetoothHit) return;
        if (g_page==Page::Editor) {
            g_model.info.clear();
            if (id==ResetHit) {SaveLayout(LayoutChoice(g_base));return;}
            if (id>=ToggleBase && id<ToggleBase+8) {ToggleEntry(id-ToggleBase);return;}
            RedrawPanel();
            return;
        }
        int total=int(g_model.rows.size()),step=PageSize(g_page);
        if (id==MoreHit || id==PreviousHit) {
            int offset=g_offset+(id==MoreHit?step:-step);
            if (offset>=0 && offset<total) g_offset=offset;
            RedrawPanel();
            return;
        }
        if (id>=RowBase && id<GroupBase+step) {
            int index=g_offset+(id%100);
            if (index>=total) return;
            Entry e=g_model.rows[index];
            if (g_page==Page::Tray) { TrayClick(e,false); return; }
            if (g_page==Page::Notices) {
                if (id>=RemoveBase) {
                    std::vector<Entry> remove;
                    if (id>=GroupBase) {
                        for (auto& r:g_model.rows) if (r.key==e.key && r.name==e.name) remove.push_back(r);
                    } else remove.push_back(e);
                    LoadPage(Page::Notices,{},-1,-1,remove);
                } else {
                    if (!e.key.empty() && e.key.find_first_of(L"/\\:")==String::npos) {
                        auto app=PlayerApp(e.key);
                        app.launch=L"shell:AppsFolder\\"+e.key;
                        ClosePanel();
                        LaunchApp(app);
                        return;
                    }
                    g_model.info=Tr(L"Cannot open this app",L"Não foi possível abrir esta aplicação");
                }
            } else if (g_page==Page::Wifi && !e.active && e.key.empty()) {
                DockApp settings;  // a new network needs its password: Windows asks for it there
                settings.launch=L"ms-settings:network-wifi";
                ClosePanel();
                LaunchApp(settings);
                return;
            } else if (g_page!=Page::Bluetooth && (!e.active || g_page==Page::Wifi)) LoadPage(g_page,e);
            RedrawPanel();
            return;
        }
        switch(id) {
            case WifiHit: Go(Page::Wifi);return;
            case BluetoothHit: Go(Page::Bluetooth);return;
            case WifiToggle: RadioChange(0);return;
            case BtToggle: RadioChange(1);return;
            case PowerHit: Go(Page::Power);return;
            case SoundHit: Go(Page::Outputs);return;
            case ReloadHit: LoadPage(g_page);break;
            case ClearHit: LoadPage(Page::Notices,{},-1,-1,g_model.rows);break;
            case ConsentHit: RequestAlerts();break;
            case AwakeHit:
                if (SetThreadExecutionState(!g_keepAwake?ES_CONTINUOUS|ES_SYSTEM_REQUIRED|ES_DISPLAY_REQUIRED:ES_CONTINUOUS))
                    g_keepAwake=!g_keepAwake;
                else g_model.info=Tr(L"Keep awake unavailable",L"Manter acordado indisponível");
                break;
            case QuietHit:
                g_model.quiet=QuietHours(true);
                g_model.info=g_model.quiet<0?Tr(L"Do not disturb unavailable",L"Não incomodar indisponível"):L"";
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
    if (id >= kHitOther && id - kHitOther < static_cast<int>(g_music.others.size())) {
        SendMusicCommand({MusicAction::Select, 0, g_music.others[id - kHitOther].appId});
    }
}

void UpdateSeek(int x) {
    const float w = g_seekTrack.right - g_seekTrack.left;
    g_seekFrac = w > 0 ? std::clamp((x - g_seekTrack.left) / w, 0.0f, 1.0f) : 0.0f;
    RedrawPanel();
}

void DragLight(int x) {
    auto& t=g_lightTrack;
    if (t.right<=t.left) return;
    // Steps of 10%: laptop panels only have a few levels, so anything finer jumped back.
    const float frac=std::clamp((x-t.left)/(t.right-t.left),0.f,1.f);
    g_model.brightness=int(std::lround(frac*10))*10;
    ShowFeedback(Feedback::Light,g_model.brightness);
    RedrawPanel();
}
namespace lmenu { bool IsMenu(HWND); }
LRESULT CALLBACK PanelWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg==WM_TIMER && wParam==kExpandTimer) { ExpansionTick(GetTickCount64()); return 0; }
    if (msg==WM_TIMER && wParam==kFadeTimer) { FadeTick(); return 0; }
    if (msg==WM_TIMER && wParam==kBannerTimer) {
        KillTimer(hwnd,kBannerTimer);
        if (g_banner) { ClosePanel(); ShowNextNotice(); }
        return 0;
    }
    if (g_panel==PanelKind::None) {
        if (msg==WM_NCHITTEST) return HTTRANSPARENT;
        if (msg==WM_MOUSEACTIVATE) return MA_NOACTIVATE;
        return DefWindowProcW(hwnd,msg,wParam,lParam);
    }
    switch (msg) {
        case WM_MOUSEMOVE: {
            const int x = GET_X_LPARAM(lParam);
            if (g_banner && !g_panelTracking) SetTimer(hwnd,kBannerTimer,5000,nullptr);
            if (!g_panelTracking) {
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                g_panelTracking = TrackMouseEvent(&tme) != FALSE;
                if (g_banner && g_panelTracking) KillTimer(hwnd,kBannerTimer);
            }
            if (g_dragRow>=0) {
                int row=PanelHitAt(x,GET_Y_LPARAM(lParam));
                row-=row>=DragBase?DragBase:ToggleBase;
                if (row>=0 && row<3+g_edit.count && (row<3)==(g_dragRow<3) && row!=g_insert) {
                    g_insert=row;
                    g_dragMoved=true;
                    RedrawPanel();
                }
                return 0;
            }
            if (g_dragLight) {DragLight(x);return 0;}
            if (g_dragLevel) { DragLevel(x); return 0; }
            if (g_seeking) {
                UpdateSeek(x);
                return 0;
            }
            const int hover = PanelHitAt(x, GET_Y_LPARAM(lParam));
            if (hover != g_panelHover) {
                g_panelHover = hover;
                if (g_banner) ExpandBanner(hover!=kHitNone);
                RedrawPanel();
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            if (g_banner) {
                ExpandBanner(false);
                SetTimer(hwnd,kBannerTimer,5000,nullptr);
            }
            g_panelTracking = false;
            if (g_panelHover != kHitNone && !g_seeking) {
                g_panelHover = kHitNone;
                RedrawPanel();
            }
            return 0;
        case WM_CONTEXTMENU:
        case WM_RBUTTONUP: {
            if (g_panel==PanelKind::Controls && g_page==Page::Tray && !g_pending) {
                POINT pt{GET_X_LPARAM(lParam),GET_Y_LPARAM(lParam)};
                if (msg==WM_CONTEXTMENU) {
                    if (lParam==-1) GetCursorPos(&pt);
                    if (!ScreenToClient(hwnd,&pt)) return 0;
                }
                int i=PanelHitAt(pt.x,pt.y)-RowBase;
                if (i>=0 && i<PageSize(Page::Tray) && g_offset+i<int(g_model.rows.size()) &&
                    ClientToScreen(hwnd,&pt)) TrayClick(g_model.rows[g_offset+i],true,pt);
            }
            return 0;
        }
        case WM_LBUTTONDOWN: {
            const int id = PanelHitAt(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            if (g_panel==PanelKind::Controls && g_page==Page::Editor && id>=DragBase && id<DragBase+8) {
                g_insert=g_dragRow=id-DragBase;
                g_dragMoved=false;
                g_model.info.clear();
                SetCapture(hwnd);
                RedrawPanel();
                return 0;
            }
            if (id==BrightHit && !g_pending) {
                g_dragLight=true;
                SetCapture(hwnd);
                DragLight(GET_X_LPARAM(lParam));
                return 0;
            }
            if (id==LevelHit && g_audioReady) {
                g_dragLevel=true;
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
            if (g_panel==PanelKind::Controls) {
                POINT p{GET_X_LPARAM(lParam),GET_Y_LPARAM(lParam)};
                ScreenToClient(hwnd,&p);
                int zone=PanelHitAt(p.x,p.y);
                if (zone==BrightHit && !g_pending) {
                    int now=int(std::lround(g_model.brightness/10.0))*10;
                    int next=std::clamp(now+(GET_WHEEL_DELTA_WPARAM(wParam)>0?10:-10),0,100);
                    LoadPage(Page::Home,{},2,next);
                } else if (zone==LevelHit || zone==MuteHit || g_page==Page::Home ||
                           (g_page==Page::Outputs && g_model.rows.size()<=4)) VolumeWheel(wParam);
                else if (g_page!=Page::Editor)
                    OnPanelAction(GET_WHEEL_DELTA_WPARAM(wParam)>0?PreviousHit:MoreHit);
            }
            return 0;
        case WM_LBUTTONUP: {
            if (g_dragRow>=0) {
                int from=g_dragRow,to=g_insert;
                g_dragRow=g_insert=-1;
                ReleaseCapture();
                if (!g_dragMoved) ToggleEntry(from);
                else {
                    if (from<3) MoveEntry(g_edit.order,from,to);
                    else MoveEntry(g_edit.buttons,from-3,to-3);
                    SaveLayout(g_edit);
                }
                return 0;
            }
            if (g_dragLight) {
                DragLight(GET_X_LPARAM(lParam));
                g_dragLight=false;
                ReleaseCapture();
                LoadPage(Page::Home,{},2,g_model.brightness);
                RedrawPanel();
                return 0;
            }
            if (g_dragLevel) {
                g_dragLevel=false;
                ReleaseCapture();
                DragLevel(GET_X_LPARAM(lParam));
                return 0;
            }
            if (g_seeking) {
                g_seeking = false;
                ReleaseCapture();
                const int64_t target = static_cast<int64_t>(g_seekFrac * g_music.durationMs);
                SendMusicCommand({MusicAction::Seek, target});
                // Show the new place at once; the player's own report follows.
                g_music.positionMs = target;
                g_music.updatedAt = FileTimeNow();
                RedrawPanel();
                RedrawTiles(false, true);
                return 0;
            }
            const int id = PanelHitAt(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            const int pressed = g_panelPress;
            g_panelPress = kHitNone;
            if (id != kHitNone && id == pressed) {
                OnPanelAction(id);
            }
            return 0;
        }
        case WM_CAPTURECHANGED:
            g_dragRow=g_insert=-1;
            if (g_dragLight) {
                g_dragLight=false;
                if (g_panel==PanelKind::Controls) Go(Page::Home);
            }
            g_dragLevel=false;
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
            // The Lumen menu opened from the panel takes the focus for a moment.
            if (LOWORD(wParam) == WA_INACTIVE && !lmenu::IsMenu(reinterpret_cast<HWND>(lParam))) {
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
    g_panelWnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST, kPanelClass,
                                 L"Lumen panel", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr,
                                 ThisModule(), nullptr);
    if (!g_panelWnd) {
        Wh_Log(L"Panel: CreateWindowEx failed (%lu)", GetLastError());
        return false;
    }
    return true;
}

int AppAt(int,int);
// Window picker. DWM composites the live previews directly onto an opaque popup.
// No snapshots, no per-frame copying, and no activation until the user picks a window.
namespace picker {
constexpr WCHAR kClass[]=L"Lumen.WindowPicker";
constexpr UINT_PTR kOpen=26,kLeave=27,kRetry=28;
constexpr int kPrev=-2,kNext=-3;
struct Item {
    HWND window=nullptr;
    DWORD pid=0;
    HTHUMBNAIL thumb=nullptr;
    bool minimized=false,retrying=false;
    RECT rect{};
    String title;
};
HWND popup=nullptr;
GlassShape glass;
Surface surface;
std::vector<Item> items;
int slot=-1,pending=-1,offset=0,capacity=0,hover=-1,pressed=-1;
int width=0,height=0;
RECT prev{},next{};
bool tracking=false;
const DockApp* App(int i) {
    int index=i-StartSlots();
    if (index<0 || index>=int(g_apps.size()) || i>=int(Geo().apps.size())) return nullptr;
    auto& app=g_apps[index];
    return app.display.empty()?nullptr:&app;
}
void ReleaseItems() {
    if (popup) KillTimer(popup,kRetry);
    for (auto& i:items) if (i.thumb) DwmUnregisterThumbnail(i.thumb);
    items.clear();
    hover=pressed=-1;
}
void Hide() {
    if (auto wnd=g_wnd.load()) {
        KillTimer(wnd,kOpen);
        KillTimer(wnd,kLeave);
        if (slot>=0 && g_settings.autoHide && !CursorOverDock())
            SetTimer(wnd,kTimerHide,kHideDelayMs,nullptr);
    }
    slot=pending=-1;
    tracking=false;
    if (popup && IsWindowVisible(popup)) ShowWindow(popup,SW_HIDE);
    HideGlass(glass);
    ReleaseItems();
}
void Shutdown() {
    Hide();
    if (popup) DestroyWindow(popup);
    popup=nullptr;
    DropGlass(glass);
    ReleaseSurface(surface);
}
int Hit(POINT pt) {
    if (PtInRect(&prev,pt)) return kPrev;
    if (PtInRect(&next,pt)) return kNext;
    for (int i=0;i<int(items.size());++i) if (PtInRect(&items[i].rect,pt)) return i;
    return -1;
}
bool Paint(HDC dc) {
    auto app=App(slot);
    if (!app || !EnsureSurface(surface,width,height) || !EnsureRenderTarget()) return false;
    RECT bounds{0,0,width,height};
    if (FAILED(g_rt->BindDC(surface.dc,&bounds))) return false;
    g_rt->BeginDraw();
    g_rt->SetTransform(D2D1::Matrix3x2F::Identity());
    g_rt->Clear(kCard);
    float s=Geo().scale;
    auto accent=AccentColour();
    auto label=[&](const String& str,float x,float cy,float w,float size,int weight,D2D1_COLOR_F colour,bool center=false) {
        Text t;
        MakeText(t,str,size*s,weight,w);
        PaintText(t,x+(center?(w-t.width)/2:0),cy-t.height/2,colour);
    };
    auto icon=IconFor(*app,int(20*s));
    if (icon) g_rt->DrawBitmap(icon,{14*s,11*s,34*s,31*s});
    bool pages=int(app->display.size())>capacity;
    float right=width-(pages?96:14)*s;
    String count=app->display.size()==1?Tr(L"1 window",L"1 janela"):
        std::to_wstring(app->display.size())+Tr(L" windows",L" janelas");
    label(app->name,icon?43*s:14*s,21*s,std::max(10*s,right-136*s),14,600,kFg);
    label(count,right-82*s,21*s,82*s,12,500,kDim,true);
    if (pages) {
        for (auto id:{kPrev,kNext}) {
            RECT r=id==kPrev?prev:next;
            FillRounded({float(r.left),float(r.top),float(r.right),float(r.bottom)},8*s,
                        hover==id?kHoverFill:kInput);
            label(id==kPrev?L"‹":L"›",r.left,20*s,r.right-r.left,19,600,kFg,true);
        }
    }
    for (int j=0;j<int(items.size());j++) {
        const auto& it=items[j];
        const RECT& r=it.rect;
        D2D1_RECT_F box{float(r.left),float(r.top),float(r.right),float(r.bottom)};
        bool active=app->active==it.window;
        FillRounded(box,11*s,hover==j?kHoverFill:active?Alpha(accent,.11f):kInput);
        StrokeRounded(box,11*s,active?accent:hover==j?Alpha(accent,.64f):kCardLine);
        if (!it.thumb) {
            float cx=(r.left+r.right)/2.f,cy=(r.top+r.bottom)/2.f-25*s;
            auto large=IconFor(*app,int(38*s));
            if (large) g_rt->DrawBitmap(large,{cx-19*s,cy-19*s,cx+19*s,cy+19*s});
            else DrawIconPlaceholder({cx-17*s,cy-17*s,cx+17*s,cy+17*s});
            PCWSTR state=it.minimized?Tr(L"App minimized",L"App minimizada"):
                it.retrying?Tr(L"Rendering…",L"A renderizar…"):Tr(L"No preview",L"Sem pré-visualização");
            label(state,r.left+6*s,cy+34*s,r.right-r.left-12*s,12,500,kDim,true);
        }
        float tx=r.left+11*s,cy=r.bottom-16*s;
        if (active) {
            FillRounded({tx,cy-2*s,tx+13*s,cy+2*s},2*s,accent);
            tx+=20*s;
        }
        label(it.title,tx,cy,r.right-tx-9*s,12,active?600:500,kFg);
    }
    StrokeRounded({.5f,.5f,width-.5f,height-.5f},16*s,kCardLine);
    if (FAILED(g_rt->EndDraw())) {DropRenderTarget();return false;}
    return BitBlt(dc,0,0,width,height,surface.dc,0,0,SRCCOPY)!=FALSE;
}
void Attach(Item& it,int pad,int caption) {
    it.minimized=IsIconic(it.window)!=FALSE;
    if (it.minimized) return;
    if (FAILED(DwmRegisterThumbnail(popup,it.window,&it.thumb))) {it.thumb=nullptr;return;}
    SIZE size{};
    if (SUCCEEDED(DwmQueryThumbnailSourceSize(it.thumb,&size)) && size.cx>0 && size.cy>0) {
        int w=it.rect.right-it.rect.left-pad*2,h=it.rect.bottom-it.rect.top-pad-caption;
        double scale=std::min(double(w)/size.cx,double(h)/size.cy);
        int tw=std::max(1,int(std::round(scale*size.cx))),th=std::max(1,int(std::round(scale*size.cy)));
        int x=it.rect.left+pad+(w-tw)/2,y=it.rect.top+pad+(h-th)/2;
        DWM_THUMBNAIL_PROPERTIES p{};
        p.dwFlags=DWM_TNP_RECTDESTINATION|DWM_TNP_VISIBLE|DWM_TNP_OPACITY;
        p.rcDestination={x,y,x+tw,y+th};
        p.fVisible=TRUE;
        p.opacity=255;
        if (SUCCEEDED(DwmUpdateThumbnailProperties(it.thumb,&p))) return;
    }
    DwmUnregisterThumbnail(it.thumb);
    it.thumb=nullptr;
}
void Show(int i,int pageOffset) {
    auto app=App(i);
    if (!app || !DockShown() || g_panel!=PanelKind::None || g_animating) { Hide();return; }
    if (!popup) popup=CreateWindowExW(WS_EX_TOOLWINDOW|WS_EX_TOPMOST|WS_EX_NOACTIVATE,
        kClass,L"Lumen",WS_POPUP,0,0,1,1,nullptr,nullptr,ThisModule(),nullptr);
    if (!popup) { Hide();return; }
    const float s=Geo().scale;
    auto px=[s](int n){return int(std::lround(s*n));};
    const RECT& m=Geo().monitor;
    int pad=px(10),gap=px(8),available=m.right-m.left-4*pad;
    int total=int(app->display.size());
    capacity=std::clamp((available+gap)/(px(190)+gap),1,4);
    int visible=std::min(total,capacity);
    int cell=std::min(px(236),(available-gap*(visible-1))/visible);
    int bottom=Geo().shown.y+std::lround(Geo().bar.top)-px(10);
    height=std::min(px(204),bottom-int(m.top)-pad);
    if (cell<px(130) || height<px(112)) {Hide();return;}
    width=pad*2+cell*visible+gap*(visible-1);
    auto tile=Geo().apps[i];
    int x=Geo().shown.x+std::lround((tile.left+tile.right-width)/2);
    x=std::clamp(x,int(m.left)+pad,int(m.right)-pad-width);
    ReleaseItems();
    slot=i;
    int last=(total-1)/capacity*capacity;
    offset=pageOffset<0?last:pageOffset>last?0:pageOffset;
    prev=next={};
    if (total>capacity) {
        prev={width-px(78),px(6),width-px(48),px(35)};
        next={width-px(41),px(6),width-px(11),px(35)};
    }
    int count=std::min(visible,total-offset);
    int start=pad+(visible-count)*(cell+gap)/2;
    for (int j=0;j<count;++j) {
        Item it;
        it.window=app->display[offset+j];
        auto found=g_idents.find(it.window);
        if (found==g_idents.end()) {Hide();return;}
        it.pid=found->second.pid;
        WCHAR title[512]{};
        GetWindowTextW(it.window,title,ARRAYSIZE(title));
        it.title=*title?String(title):app->name;
        int left=start+j*(cell+gap);
        it.rect={left,px(42),left+cell,height-pad};
        items.push_back(std::move(it));
    }
    if (!SetWindowPos(popup,HWND_TOPMOST,x,bottom-height,width,height,SWP_NOACTIVATE|SWP_NOOWNERZORDER)) {
        Hide();return;
    }
    HRGN region=CreateRoundRectRgn(0,0,width+1,height+1,px(32),px(32));
    if (region && !SetWindowRgn(popup,region,FALSE)) DeleteObject(region);
    // The card stays selectable while DWM is starting, or if it cannot supply a preview.
    bool retry=false;
    for (auto& it:items) {
        Attach(it,px(8),px(32));
        it.retrying=!it.thumb && !it.minimized;
        retry|=it.retrying;
    }
    if (retry && !SetTimer(popup,kRetry,450,nullptr))
        for (auto& it:items) it.retrying=false;
    KillTimer(g_wnd.load(),kTimerHide);
    InvalidateRect(popup,nullptr,FALSE);
    ShowWindow(popup,SW_SHOWNOACTIVATE);
    SetGlass(popup,glass,g_theme.glass,{0,0,width,height},px(16));
    UpdateWindow(popup);
}
void DelayHide() {
    HWND wnd=g_wnd.load();
    KillTimer(wnd,kOpen);
    pending=-1;
    if (slot>=0 && !SetTimer(wnd,kLeave,280,nullptr)) Hide();
}
void Hover(int i) {
    HWND wnd=g_wnd.load();
    if (!App(i) || g_panel!=PanelKind::None) {DelayHide();return;}
    KillTimer(wnd,kLeave);
    if (slot==i || pending==i) return;
    bool switching=slot>=0;
    Hide();
    pending=i;
    if (!SetTimer(wnd,kOpen,switching?60:520,nullptr)) pending=-1;
}
void Timer(UINT_PTR id) {
    HWND wnd=g_wnd.load();
    KillTimer(wnd,id);
    POINT p{};
    if (!GetCursorPos(&p)) {Hide();return;}
    if (id==kOpen) {
        int i=pending;
        pending=-1;
        if (i>=0 && WindowFromPoint(p)==g_view->wnd && ScreenToClient(g_view->wnd,&p) && AppAt(p.x,p.y)==i)
            Show(i,0);
    } else if (slot>=0 && WindowFromPoint(p)!=popup) {
        if (WindowFromPoint(p)==g_view->wnd && ScreenToClient(g_view->wnd,&p) && AppAt(p.x,p.y)==slot) return;
        Hide();
    }
}
void UpdateTitle(HWND window) {
    for (auto& item:items) if (item.window==window) {
        WCHAR title[512]{};
        if (GetWindowTextW(window,title,ARRAYSIZE(title)) && item.title!=title) {
            item.title=title;
            InvalidateRect(popup,&item.rect,FALSE);
        }
        break;
    }
}
void Refresh() {
    if (slot<0) return;
    auto app=App(slot);
    if (!app || items.empty() || std::none_of(items.begin(),items.end(),[&](const Item& item){
        return std::find(app->display.begin(),app->display.end(),item.window)!=app->display.end();
    })) { Hide();return; }
    if ((int(app->display.size())>capacity)==(prev.right>prev.left) &&
        offset+int(items.size())<=int(app->display.size()) &&
        int(items.size())==std::min(capacity,int(app->display.size())-offset) &&
        std::equal(items.begin(),items.end(),app->display.begin()+offset,
            [](const Item& item,HWND window){return item.window==window;})) {
        InvalidateRect(popup,nullptr,FALSE);
        return;
    }
    Show(slot,offset);
}
LRESULT CALLBACK Proc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp) {
    switch (msg) {
        case WM_TIMER:
            if (wp==kRetry) {
                KillTimer(hwnd,kRetry);
                for (auto& it:items) if (it.retrying) {
                    it.retrying=false;
                    DWORD pid=0;
                    if (GetWindowThreadProcessId(it.window,&pid) && pid==it.pid)
                        Attach(it,int(std::lround(8*Geo().scale)),int(std::lround(32*Geo().scale)));
                }
                InvalidateRect(hwnd,nullptr,FALSE);
                return 0;
            }
            break;
        case WM_MOUSEACTIVATE:return MA_NOACTIVATE;
        case WM_ERASEBKGND:return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC dc=BeginPaint(hwnd,&ps);
            if (!Paint(dc)) FillRect(dc,&ps.rcPaint,(HBRUSH)GetStockObject(BLACK_BRUSH));
            EndPaint(hwnd,&ps);
            return 0;
        }
        case WM_MOUSEMOVE: {
            KillTimer(g_wnd.load(),kLeave);
            if (!tracking) {
                TRACKMOUSEEVENT t{sizeof(t),TME_LEAVE,hwnd,0};
                tracking=TrackMouseEvent(&t)!=FALSE;
            }
            int nextHit=Hit({GET_X_LPARAM(lp),GET_Y_LPARAM(lp)});
            if (nextHit!=hover) {hover=nextHit;InvalidateRect(hwnd,nullptr,FALSE);}
            return 0;
        }
        case WM_MOUSELEAVE:
            tracking=false;
            hover=pressed=-1;
            if (slot>=0) {InvalidateRect(hwnd,nullptr,FALSE);DelayHide();}
            return 0;
        case WM_MOUSEWHEEL:
            if (App(slot) && int(App(slot)->display.size())>capacity)
                Show(slot,offset+(GET_WHEEL_DELTA_WPARAM(wp)>0?-capacity:capacity));
            return 0;
        case WM_LBUTTONDOWN:
            pressed=Hit({GET_X_LPARAM(lp),GET_Y_LPARAM(lp)});
            return 0;
        case WM_LBUTTONUP: {
            int hit=Hit({GET_X_LPARAM(lp),GET_Y_LPARAM(lp)});
            int down=pressed; pressed=-1;
            if (hit!=down || hit==-1) return 0;
            if (hit==kNext || hit==kPrev) {Show(slot,offset+(hit==kNext?capacity:-capacity));return 0;}
            HWND target=items[hit].window;
            DWORD pid=items[hit].pid,current=0;
            Hide();
            if (ShowsOnTaskbar(target,&current) && current==pid) FocusWindow(target);
            return 0;
        }
        case WM_CLOSE:Hide();return 0;
    }
    return DefWindowProcW(hwnd,msg,wp,lp);
}
} // namespace picker

void OpenPanel(PanelKind kind) {
    picker::Hide();
    if (!g_haveGeo || !EnsurePanelWindow()) {
        return;
    }
    if (g_panel!=PanelKind::None && g_panel!=kind) ClosePanel();
    g_panel = kind;
    BeginFade(false,kind==PanelKind::Controls && g_page==Page::Notices);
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
        if (!SetTimer(g_panelWnd,kBannerTimer,5000,nullptr)) ClosePanel();
        return;
    }
    // The click on the dock is this process's input, so Windows lets the panel take the focus;
    // it then closes when anything else comes to the front.
    if (!SetForegroundWindow(g_panelWnd)) {
        Wh_Log(L"Panel: could not take the focus; it closes when another window comes forward");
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
    if (tile==kTileControls) {
        int id=part-kControlBase;
        if (id<CenterButton || id>TrayButton) return;
        bool same=!g_banner && g_panel==PanelKind::Controls && g_control==id;
        ClosePanel();
        if (same) return;
        g_control=id;
        LoadPage(id==NoticesButton?Page::Notices:id==TrayButton?Page::Tray:id==BatteryButton?Page::Power:
            id==VolumeButton?Page::Outputs:Page::Home);
        ReadPower();
        ReadVolume();
        OpenPanel(PanelKind::Controls);
        return;
    }
    if (tile == kTileClock) {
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
    const bool selected=!g_settings.autoHide || &screen==g_view;
    DrawingScreen bind(screen);
    HWND wnd = screen.wnd;
    if (!wnd || !g_haveGeo) {
        return;
    }
    screen.visible = selected && !screen.fullscreen && g_slide < 0.999f;
    const bool edgeVisible = !screen.fullscreen && g_settings.autoHide && !screen.visible;
    if (screen.visible) {
        if (screen.dirty) RedrawOne();
        else PresentDock();
    } else screen.dirty=true;
    // UpdateLayeredWindow sets position and cropped size together.
    SetWindowPos(wnd, HWND_TOPMOST, 0,0,0,0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER |
                     (screen.visible ? SWP_SHOWWINDOW : SWP_HIDEWINDOW));
    ApplyGlass(screen);  // shown, hidden and kept just under the dock with it
    if (screen.edge) {
        const RECT& e = Geo().edge;
        SetWindowPos(screen.edge, HWND_TOPMOST, e.left, e.top, e.right - e.left, e.bottom - e.top,
                     SWP_NOACTIVATE | SWP_NOOWNERZORDER |
                         (edgeVisible ? SWP_SHOWWINDOW : SWP_HIDEWINDOW));
    }
    // The shell wants to know when an AppBar moves (not mid-slide: that is just animation).
    if (screen.registered && !g_animating) {
        APPBARDATA abd{};
        abd.cbSize = sizeof(abd);
        abd.hWnd = wnd;
        SHAppBarMessage(ABM_WINDOWPOSCHANGED, &abd);
    }
}
void UpdateWindows() {
    HWND wnd=g_wnd.load();
    if (!wnd || !g_haveGeo) return;
    ForScreens(UpdateScreen);
    // Shown again after being hidden: catch up with the windows that changed meanwhile.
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
    return GetCursorPos(&pt) && WindowFromPoint(pt)==g_view->wnd;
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
    float eased = 1.0f - (1.0f - t) * (1.0f - t) * (1.0f - t);  // ease-out cubic
    g_slide = g_slideFrom + (g_slideTo - g_slideFrom) * eased;
    if (t >= 1.0f) {
        g_slide = g_slideTo;
        g_animating = false;
        KillTimer(wnd, kTimerAnim);
    }
    UpdateWindows();
    // Revealed but the pointer never came in: slide away again after the usual delay.
    if (!g_animating && g_slide < 0.001f && g_settings.autoHide && !CursorOverDock()) {
        SetTimer(wnd, kTimerHide, kHideDelayMs, nullptr);
    }
}

void OnHideTimer() {
    HWND wnd = g_wnd.load();
    KillTimer(wnd, kTimerHide);
    if (!g_settings.autoHide || g_fullscreen || g_panel != PanelKind::None || picker::slot>=0) {
        return;  // a panel open: closing it sets the timer again
    }
    ULONGLONG now = GetTickCount64();
    if (now < g_heldUntil) {
        // Shown by the shortcut: come back when the hold ends.
        SetTimer(wnd, kTimerHide, static_cast<UINT>(g_heldUntil - now), nullptr);
        return;
    }
    if (CursorOverDock()) {
        // The pointer is on the dock but has not moved: ask for WM_MOUSELEAVE now.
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
        RefreshApps();  // before it slides in, so it comes up with the right apps
    }
    SlideTo(0.0f);
}

bool RouteDockInput(HWND hwnd,UINT msg);

DockScreen* CursorScreen() {
    POINT pt{};
    if (!GetCursorPos(&pt)) return nullptr;
    auto monitor=MonitorFromPoint(pt,MONITOR_DEFAULTTONULL);
    DockScreen* found=nullptr;
    ForScreens([&](DockScreen& s){if (s.geo.monitorHandle==monitor) found=&s;});
    return found;
}

// A single animation belongs to the interactive dock. Retire the previous
// window before starting a fresh slide on another monitor.
bool SelectRevealScreen(DockScreen* screen) {
    if (!screen || screen->fullscreen || !g_haveGeo) return false;
    if (screen==g_view) return true;
    if (!RouteDockInput(screen->edge,WM_MOUSEMOVE)) return false;
    KillTimer(g_wnd.load(),kTimerAnim);
    g_animating=false;
    g_heldUntil=0;
    g_slide=1;
    g_hover=false;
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
    if (!RegisterHotKey(wnd, kHotkeyId, hotkey.modifiers | MOD_NOREPEAT, hotkey.vk)) {
        Wh_Log(L"Dock: shortcut \"%s\" is taken by another app (error %lu)",
               g_settings.revealHotkey, GetLastError());
        return;
    }
    g_hotkeyRegistered = true;
    Wh_Log(L"Dock: shortcut \"%s\" shows the dock", g_settings.revealHotkey);
}

// The shortcut: with auto-hide, slide up and stay a moment; pressed again while held, slide
// away at once. Without auto-hide, just bring the dock back on top.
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
    if (!SelectRevealScreen(g_more.empty()?&g_primary:CursorScreen())) return;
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

// A window that covers the whole dock monitor without a caption (games, videos, F11).
bool ForegroundIsFullscreen(const Geometry& layout) {
    HWND fg = GetForegroundWindow();
    if (!fg || fg == g_wnd.load() || fg == g_edge || fg == GetShellWindow() ||
        fg == GetDesktopWindow()) {
        return false;
    }
    WCHAR cls[64];
    if (GetClassNameW(fg, cls, ARRAYSIZE(cls)) > 0 &&
        (wcscmp(cls, L"Progman") == 0 || wcscmp(cls, L"WorkerW") == 0 ||
         wcscmp(cls, L"Shell_TrayWnd") == 0 || wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0)) {
        return false;
    }
    if (!g_haveGeo || MonitorFromWindow(fg, MONITOR_DEFAULTTONULL) != layout.monitorHandle) {
        return false;
    }
    // Maximised windows cover the monitor too when nothing is reserved: they keep a caption.
    LONG style = GetWindowLongW(fg, GWL_STYLE);
    if ((style & WS_CAPTION) == WS_CAPTION) {
        return false;
    }
    RECT r;
    if (!GetWindowRect(fg, &r)) {
        return false;
    }
    const RECT& m = layout.monitor;
    return r.left <= m.left && r.top <= m.top && r.right >= m.right && r.bottom >= m.bottom;
}

// Tells the explorer part whether ShowFeedback would show Lumen's indicator now.
void MarkIndicator() {
    HWND wnd=g_wnd.load();
    if (!wnd) return;
    const bool on=g_settings.hideWindowsPopup && !g_fullscreen && !g_settings.hidden[kTileControls];
    if (on==(GetPropW(wnd,kPropIndicator)!=nullptr)) return;
    if (!on) RemovePropW(wnd,kPropIndicator);
    else if (!SetPropW(wnd,kPropIndicator,reinterpret_cast<HANDLE>(1)))
        Wh_Log(L"Dock: SetProp failed (%lu); Windows' popup shows too",GetLastError());
}

bool ReadFullscreen() {
    bool changed=false;
    DockScreen* available=nullptr;
    ForScreens([&](DockScreen& screen){
        bool full=ForegroundIsFullscreen(screen.geo);
        if (full!=screen.fullscreen) {screen.dirty=true;changed=true;}
        screen.fullscreen=full;
        if (!full && !available) available=&screen;
    });
    g_fullscreen=!available;
    MarkIndicator();
    if (g_view->fullscreen) {
        picker::Hide();
        ClosePanel();
        StopFeedback();
        g_connections.clear();
        if (g_settings.autoHide) {
            KillTimer(g_wnd.load(),kTimerAnim);
            g_animating=false;
            g_slide=1;
            g_heldUntil=0;
        }
        if (available) g_view=available;
        g_hoverApp=g_hoverTile=-1;g_hoverPart=kPartNone;g_tracking=false;
    }
    return changed;
}
void CheckFullscreen() {
    if (g_haveGeo && ReadFullscreen()) UpdateWindows();
}

// Only dismiss the snapshot that existed when the user switched to this app.
constexpr UINT_PTR kSeenTimer=25;
std::vector<Entry> g_seenNotices;
WindowIdent g_front;
WindowIdent FrontIdentity(HWND hwnd) {
    DWORD pid=0;
    if (!hwnd || !GetWindowThreadProcessId(hwnd,&pid) || pid==GetCurrentProcessId()) return {};
    WCHAR cls[64]{};
    GetClassNameW(hwnd,cls,ARRAYSIZE(cls));
    return Identify(hwnd,pid,wcscmp(cls,L"ApplicationFrameWindow")==0);
}
bool SameFront(const WindowIdent& a,const WindowIdent& b) {
    if (!a.appId.empty() || !b.appId.empty()) return SameText(a.appId,b.appId);
    return SameText(a.exe,b.exe);
}
void OnNoticeFocus(const WindowIdent& app) {
    if (SameFront(g_front,app)) return;
    g_front=app;
    KillTimer(g_wnd.load(),kSeenTimer);
    g_seenNotices.clear();
    if (!NoticesEnabled() || g_notices.empty() || (app.exe.empty() && app.appId.empty())) return;
    auto matches=[&](const auto& n) {
        if (!app.appId.empty()) return SameText(app.appId,n.key);
        if (app.exe.empty() || n.key.find(L'!')!=String::npos) return false;
        return SameText(FileStem(app.exe),n.name);
    };
    if (g_banner && !g_model.rows.empty() && matches(g_model.rows.front())) ClosePanel();
    std::erase_if(g_waiting,matches);
    for (auto& n:g_notices) if (matches(n)) {
        Entry e;
        e.id=n.id; e.key=n.key; e.created=n.created;
        g_seenNotices.push_back(std::move(e));
    }
    if (!g_seenNotices.empty() && !SetTimer(g_wnd.load(),kSeenTimer,1500,nullptr)) g_seenNotices.clear();
}
void FinishSeen() {
    KillTimer(g_wnd.load(),kSeenTimer);
    std::vector<Entry> seen;
    seen.swap(g_seenNotices);
    if (!NoticesEnabled() || seen.empty() || !SameFront(g_front,FrontIdentity(GetForegroundWindow()))) return;
    Enqueue([seen=std::move(seen)]{
        Model data;
        try { ReadNotices(data,seen); } catch (...) {}
        ReturnResult([]{RefreshBadge();});
    });
}

// Watchdog, by events only: after every foreground change the dock checks full screen and
// puts itself back on top (another topmost window may have gone over it).
void CALLBACK OnForegroundChanged(HWINEVENTHOOK, DWORD, HWND, LONG, LONG, DWORD, DWORD) {
    picker::Hide();
    if (!g_banner) ClosePanel();
    CheckFullscreen();
    if (NoticesEnabled()) {
        auto hwnd=GetForegroundWindow();
        OnNoticeFocus(FrontIdentity(hwnd));
    }
    ScheduleAppsRefresh();  // the app in front has the wide dot
    ForScreens([](DockScreen& screen){
        for (auto wnd:{screen.wnd,screen.edge}) if (wnd && IsWindowVisible(wnd))
            SetWindowPos(wnd,HWND_TOPMOST,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE|SWP_NOOWNERZORDER);
    });
}

void Relayout(PCWSTR reason);
// ---- Apps: events and clicks ----

bool DockShown() {
    return g_haveGeo && !g_fullscreen && g_slide < 0.999f;
}

// Brings the bar in line with the open windows. Nothing happens while the dock is hidden: the
// list is rebuilt when it shows again.
void RefreshApps() {
    KillTimer(g_wnd.load(), kTimerApps);
    auto change=RebuildApps();
    if (change==AppsChange::Redraw) picker::Refresh();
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

void CALLBACK OnWindowEvent(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG idObject, LONG idChild,
                            DWORD, DWORD) {
    if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF || !hwnd) {
        return;
    }
    if (!DockShown()) {
        g_appsDirty = true;  // looked at when the dock shows again
        return;
    }
    const bool listed = g_idents.count(hwnd) != 0;
    if (listed && event==EVENT_OBJECT_NAMECHANGE && picker::slot>=0) picker::UpdateTitle(hwnd);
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
    const DWORD ranges[3][2] = {{EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE},
                                {EVENT_OBJECT_NAMECHANGE, EVENT_OBJECT_NAMECHANGE},
                                {kEventCloaked, kEventUncloaked}};
    for (int i = 0; i < 3; ++i) {
        g_windowHooks[i] = SetWinEventHook(ranges[i][0], ranges[i][1], nullptr, OnWindowEvent, 0, 0,
                                           WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
        if (!g_windowHooks[i]) {
            Wh_Log(L"Apps: SetWinEventHook %d failed; the bar may miss some windows", i);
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

// The shell ignores a Windows key whose press and release arrive in the same instant.
void PressKeys(std::initializer_list<WORD> keys) {
    INPUT down[4] = {};
    INPUT up[4] = {};
    UINT n = 0;
    for (WORD key : keys) {
        if (n == 4) {
            break;
        }
        down[n].type = INPUT_KEYBOARD;
        down[n].ki.wVk = key;
        up[keys.size() - 1 - n].type = INPUT_KEYBOARD;
        up[keys.size() - 1 - n].ki.wVk = key;
        up[keys.size() - 1 - n].ki.dwFlags = KEYEVENTF_KEYUP;
        ++n;
    }
    SendInput(n, down, sizeof(INPUT));
    Sleep(30);
    SendInput(n, up, sizeof(INPUT));
}

// Asks Explorer (through its desktop, a documented COM route) to open something, as if it had
// been opened from the desktop. The dock can be a 32-bit process, where Windows looks for
// "C:\Program Files" shortcuts in "Program Files (x86)" and fails (Chrome, Brave).
HRESULT OpenFromExplorer(const std::wstring& target) {
    winrt::com_ptr<IShellWindows> windows;
    HRESULT hr = CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_LOCAL_SERVER,
                                  IID_PPV_ARGS(windows.put()));
    if (FAILED(hr)) return hr;
    VARIANT desktop{}, none{};
    desktop.vt = VT_I4;
    desktop.lVal = CSIDL_DESKTOP;
    long handle = 0;
    winrt::com_ptr<IDispatch> found;
    hr = windows->FindWindowSW(&desktop, &none, SWC_DESKTOP, &handle, SWFO_NEEDDISPATCH,
                               found.put());
    if (hr != S_OK || !found) return FAILED(hr) ? hr : E_FAIL;
    winrt::com_ptr<IServiceProvider> services;
    winrt::com_ptr<IShellBrowser> browser;
    winrt::com_ptr<IShellView> view;
    winrt::com_ptr<IDispatch> background, application;
    winrt::com_ptr<IShellFolderViewDual> folder;
    winrt::com_ptr<IShellDispatch2> shell;
    if (FAILED(hr = found->QueryInterface(IID_PPV_ARGS(services.put()))) ||
        FAILED(hr = services->QueryService(SID_STopLevelBrowser, IID_PPV_ARGS(browser.put()))) ||
        FAILED(hr = browser->QueryActiveShellView(view.put())) ||
        FAILED(hr = view->GetItemObject(SVGIO_BACKGROUND, IID_PPV_ARGS(background.put()))) ||
        FAILED(hr = background->QueryInterface(IID_PPV_ARGS(folder.put()))) ||
        FAILED(hr = folder->get_Application(application.put())) ||
        FAILED(hr = application->QueryInterface(IID_PPV_ARGS(shell.put())))) {
        return hr;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(GetShellWindow(), &pid);
    if (pid) AllowSetForegroundWindow(pid);  // so the app opens in front
    BSTR file = SysAllocString(target.c_str());
    if (!file) return E_OUTOFMEMORY;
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
    Wh_Log(L"Apps: Explorer did not open %s (0x%08lX); opening it from here", app.launch.c_str(),
           hr);
    SHELLEXECUTEINFOW sei{};
    sei.cbSize = sizeof(sei);
    sei.lpFile = app.launch.c_str();
    sei.nShow = SW_SHOWNORMAL;
    if (!ShellExecuteExW(&sei)) {
        Wh_Log(L"Apps: could not open %s (%lu)", app.launch.c_str(), GetLastError());
    }
}

// The click on the dock is this process's input, so Windows lets it pick the front window.
void FocusWindow(HWND hwnd) {
    const bool iconic = IsIconic(hwnd) != FALSE;
    RECT rect{};
    GetWindowRect(hwnd, &rect);
    // A window left outside every screen (a monitor that was unplugged) comes back to the
    // dock's screen, keeping its size.
    bool moved = false;
    if (!iconic && !MonitorFromRect(&rect, MONITOR_DEFAULTTONULL)) {
        HMONITOR monitor = MonitorFromWindow(g_wnd.load(), MONITOR_DEFAULTTOPRIMARY);
        MONITORINFO info{sizeof(info)};
        if (GetMonitorInfoW(monitor, &info)) {
            const RECT& work = info.rcWork;
            const int w = std::min<int>(rect.right - rect.left, work.right - work.left);
            const int h = std::min<int>(rect.bottom - rect.top, work.bottom - work.top);
            moved = SetWindowPos(hwnd, nullptr, work.left + (work.right - work.left - w) / 2,
                                 work.top + (work.bottom - work.top - h) / 2, w, h,
                                 SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS) != FALSE;
        }
    }
    // The app may come forward by itself too (it gets our click's right to do so). Then the
    // window is brought to the front first and only then told to restore, with its own
    // Restore command: restoring first and activating at the same time sometimes left
    // Chromium/Electron apps active but still minimized.
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid) AllowSetForegroundWindow(pid);
    bool front = SetForegroundWindow(hwnd) != FALSE;
    // Refused (the foreground lock: the dock never takes the focus itself). Join the input of
    // the window in front for a moment, which lifts the lock; then Alt+Tab's own switch.
    const WCHAR* how = L"";
    if (!front) {
        const HWND fg = GetForegroundWindow();
        const DWORD fgThread = fg ? GetWindowThreadProcessId(fg, nullptr) : 0;
        const DWORD me = GetCurrentThreadId();
        const bool joined = fgThread && fgThread != me && AttachThreadInput(me, fgThread, TRUE);
        BringWindowToTop(hwnd);
        front = SetForegroundWindow(hwnd) != FALSE;
        if (joined) AttachThreadInput(me, fgThread, FALSE);
        how = L"; came to the front with joined input";
        if (!front) {
            SwitchToThisWindow(hwnd, TRUE);
            front = GetForegroundWindow() == hwnd;
            how = L"; came to the front with SwitchToThisWindow";
        }
    }
    if (iconic && !PostMessageW(hwnd, WM_SYSCOMMAND, SC_RESTORE, 0)) {
        ShowWindowAsync(hwnd, SW_RESTORE);
    }
    // One line per click, to find windows that come to the front but cannot be seen.
    WCHAR cls[64] = L"";
    GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
    BYTE alpha = 255;
    DWORD flags = 0;
    const bool layered = (GetWindowLongW(hwnd, GWL_EXSTYLE) & WS_EX_LAYERED) != 0;
    if (layered && !GetLayeredWindowAttributes(hwnd, nullptr, &alpha, &flags)) flags = 0;
    Wh_Log(L"Apps: focus %p class %s rect %ld,%ld,%ld,%ld%s%s%s%s alpha %u%s", hwnd, cls,
           rect.left, rect.top, rect.right, rect.bottom, iconic ? L" minimized" : L"",
           IsCloaked(hwnd) ? L" cloaked" : L"", moved ? L" moved on screen" : L"",
           layered ? L" layered" : L"", (flags & LWA_ALPHA) ? alpha : 255u,
           front ? how : L"; Windows did not let it come to the front");
}

// Context menu in the Lumen style (card, hover pill, theme colours). Modal like
// TrackPopupMenu: Track returns the chosen id, or 0. Painted only on change.
namespace lmenu {
constexpr WCHAR kClass[]=L"Lumen.Menu";
struct Item {
    UINT id=0;          // 0 with text: not selectable
    String text;
    bool separator=false,danger=false;
};
HWND wnd=nullptr;
GlassShape glass;
Surface surface;
std::vector<Item> items;
std::vector<RECT> rects;
const DockApp* app=nullptr;
int hover=-1,width=0,height=0,headerH=0;
UINT result=0;
bool done=true;
void Finish(UINT id) {
    if (done) return;
    result=id;
    done=true;
}
int Hit(POINT p) {
    for (int i=0;i<int(items.size());++i)
        if (items[i].id && PtInRect(&rects[i],p)) return i;
    return -1;
}
void Step(int dir) {
    int n=int(items.size());
    for (int k=1;k<=n;++k) {
        int i=((hover<0?(dir>0?-1:0):hover)+dir*k%n+n*2)%n;
        if (items[i].id) {hover=i;InvalidateRect(wnd,nullptr,FALSE);return;}
    }
}
bool Paint(HDC dc) {
    if (!EnsureSurface(surface,width,height) || !EnsureRenderTarget()) return false;
    RECT bounds{0,0,width,height};
    if (FAILED(g_rt->BindDC(surface.dc,&bounds))) return false;
    const float s=Geo().scale;
    g_rt->BeginDraw();
    g_rt->SetTransform(D2D1::Matrix3x2F::Identity());
    g_rt->Clear(kCard);
    if (app && headerH) {
        float x=14*s,cy=headerH/2.f+3*s;
        if (auto icon=IconFor(*app,int(18*s))) {
            g_rt->DrawBitmap(icon,{x,cy-9*s,x+18*s,cy+9*s});
            x+=27*s;
        }
        Text t;
        MakeText(t,app->name,12.5f*s,600,width-x-14*s);
        PaintText(t,x,cy-t.height/2,kDim);
    }
    const auto danger=Rgba(0xff,0x6b,0x6b);
    for (int i=0;i<int(items.size());++i) {
        const RECT& r=rects[i];
        if (items[i].separator) {
            float y=(r.top+r.bottom)/2.f;
            FillRounded({10*s,y-.5f,width-10*s,y+.5f},.5f,kCardLine);
            continue;
        }
        if (i==hover) FillRounded({float(r.left),float(r.top),float(r.right),float(r.bottom)},9*s,
                                  items[i].danger?Alpha(danger,.14f):kHoverFill);
        Text t;
        MakeText(t,items[i].text,13*s,500,r.right-r.left-24*s);
        PaintText(t,r.left+12*s,(r.top+r.bottom)/2.f-t.height/2,
                  items[i].danger?danger:items[i].id?kFg:kFaint);
    }
    StrokeRounded({.5f,.5f,width-.5f,height-.5f},14*s,kCardLine);
    if (FAILED(g_rt->EndDraw())) {DropRenderTarget();return false;}
    return BitBlt(dc,0,0,width,height,surface.dc,0,0,SRCCOPY)!=FALSE;
}
LRESULT CALLBACK Proc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp) {
    switch (msg) {
        case WM_ERASEBKGND:return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC dc=BeginPaint(hwnd,&ps);
            if (!Paint(dc)) FillRect(dc,&ps.rcPaint,(HBRUSH)GetStockObject(BLACK_BRUSH));
            EndPaint(hwnd,&ps);
            return 0;
        }
        case WM_MOUSEMOVE: {
            int h=Hit({GET_X_LPARAM(lp),GET_Y_LPARAM(lp)});
            if (h!=hover) {hover=h;InvalidateRect(hwnd,nullptr,FALSE);}
            return 0;
        }
        case WM_LBUTTONDOWN:
        case WM_RBUTTONDOWN: {
            POINT p{GET_X_LPARAM(lp),GET_Y_LPARAM(lp)};
            RECT client{0,0,width,height};
            if (!PtInRect(&client,p)) Finish(0);  // a click outside closes it, like a menu
            return 0;
        }
        case WM_LBUTTONUP:
        case WM_RBUTTONUP: {
            int h=Hit({GET_X_LPARAM(lp),GET_Y_LPARAM(lp)});
            if (h>=0) Finish(items[h].id);
            return 0;
        }
        case WM_KEYDOWN:
            if (wp==VK_ESCAPE) Finish(0);
            else if (wp==VK_DOWN || wp==VK_TAB) Step(1);
            else if (wp==VK_UP) Step(-1);
            else if ((wp==VK_RETURN || wp==VK_SPACE) && hover>=0) Finish(items[hover].id);
            return 0;
        case WM_ACTIVATE:
            if (LOWORD(wp)==WA_INACTIVE) Finish(0);
            return 0;
        case WM_CAPTURECHANGED:
            if (reinterpret_cast<HWND>(lp)!=hwnd) Finish(0);
            return 0;
        case WM_CLOSE:Finish(0);return 0;
    }
    return DefWindowProcW(hwnd,msg,wp,lp);
}
// above: the menu sits centred over `at` (dock tiles); else it opens at `at` (the cursor).
UINT Track(const DockApp* forApp,std::vector<Item> list,POINT at,bool above) {
    if (!done || list.empty() || !EnsureRenderTarget()) return 0;
    if (!wnd) wnd=CreateWindowExW(WS_EX_TOOLWINDOW|WS_EX_TOPMOST,kClass,L"Lumen menu",WS_POPUP,
                                  0,0,1,1,nullptr,nullptr,ThisModule(),nullptr);
    if (!wnd) {Wh_Log(L"Menu: CreateWindowEx failed (%lu)",GetLastError());return 0;}
    const float s=Geo().scale;
    auto px=[s](float n){return int(std::lround(s*n));};
    items=std::move(list);
    app=forApp;
    float widest=0;
    for (auto& it:items) if (!it.separator) {
        Text t;
        if (MakeText(t,it.text,13*s,500,0)) widest=std::max(widest,t.width);
    }
    if (app) {
        Text t;
        if (MakeText(t,app->name,12.5f*s,600,0)) widest=std::max(widest,t.width+27*s);
    }
    width=std::clamp(int(widest)+px(50),px(200),px(340));
    headerH=app?px(34):0;
    int pad=px(6),y=pad+headerH;
    rects.assign(items.size(),{});
    for (size_t i=0;i<items.size();++i) {
        int h=items[i].separator?px(9):px(34);
        rects[i]={pad,y,width-pad,y+h};
        y+=h;
    }
    height=y+pad;
    RECT area{};
    MONITORINFO mi{sizeof(mi)};
    if (GetMonitorInfoW(MonitorFromPoint(at,MONITOR_DEFAULTTONEAREST),&mi)) area=mi.rcMonitor;
    int x=above?at.x-width/2:at.x,top=above?at.y-height:at.y;
    if (!above && top+height>area.bottom) top=at.y-height;
    if (!above && x+width>area.right) x=at.x-width;
    x=std::clamp(x,int(area.left)+px(4),std::max(int(area.left),int(area.right)-width-px(4)));
    top=std::clamp(top,int(area.top)+px(4),std::max(int(area.top),int(area.bottom)-height-px(4)));
    if (!SetWindowPos(wnd,HWND_TOPMOST,x,top,width,height,SWP_NOACTIVATE)) return 0;
    HRGN region=CreateRoundRectRgn(0,0,width+1,height+1,px(28),px(28));
    if (region && !SetWindowRgn(wnd,region,FALSE)) DeleteObject(region);
    hover=-1;
    result=0;
    done=false;
    ShowWindow(wnd,SW_SHOW);
    SetGlass(wnd,glass,g_theme.glass,{0,0,width,height},px(14));
    SetForegroundWindow(wnd);  // the click on the dock was ours, so Windows allows it
    SetCapture(wnd);
    MSG msg;
    while (!done) {
        BOOL got=GetMessageW(&msg,nullptr,0,0);
        if (got<=0) {
            if (got==0) PostQuitMessage(int(msg.wParam));
            break;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    done=true;
    if (GetCapture()==wnd) ReleaseCapture();
    ShowWindow(wnd,SW_HIDE);
    HideGlass(glass);
    app=nullptr;
    return result;
}
bool IsMenu(HWND h) {return h && h==wnd;}
void Shutdown() {
    if (wnd) DestroyWindow(wnd);
    wnd=nullptr;
    DropGlass(glass);
    ReleaseSurface(surface);
}
} // namespace lmenu

enum AppCommand { AppOpen=1,AppClose,AppShow,AppLocation,AppProperties,TrayRefresh,AppPin,AppUnpin };
std::vector<lmenu::Item> AppMenu(const DockApp& app,bool tray) {
    std::vector<lmenu::Item> menu;
    auto add=[&](UINT id,PCWSTR name,bool danger=false) {menu.push_back({id,name,false,danger});};
    auto line=[&]{menu.push_back({0,L"",true});};
    bool running=!app.windows.empty();
    if (tray && running) add(AppShow,Tr(L"Show window",L"Mostrar janela"));
    if (!app.launch.empty()) add(AppOpen,running?Tr(L"New window",L"Nova janela"):Tr(L"Open",L"Abrir"));
    if (tray) {
        if (!menu.empty()) line();
        add(AppLocation,Tr(L"Open file location",L"Abrir localização do ficheiro"));
        add(AppProperties,Tr(L"Properties",L"Propriedades"));
        line();
        add(TrayRefresh,Tr(L"Refresh icons",L"Atualizar ícones"));
    } else if (app.pin>=0 || (g_pins.size()<kMaxPins && !PinText(app.appId,app.exe).empty())) {
        if (!menu.empty()) line();
        if (app.pin>=0) add(AppUnpin,Tr(L"Unpin from the dock",L"Desafixar da barra"));
        else add(AppPin,Tr(L"Pin to the dock",L"Afixar na barra"));
    }
    if (running) {
        if (!menu.empty()) line();
        add(AppClose,app.windows.size()==1?Tr(L"Close window",L"Fechar janela"):
            Tr(L"Close all windows",L"Fechar todas as janelas"),true);
    }
    return menu;
}
// Pins an open app (after the other pins) or removes a pin, and shows the result.
void ChangePin(const std::wstring& text,bool pin) {
    std::vector<std::wstring> list;
    bool found=false;
    for (auto& p:g_pins) {
        if (SameText(p.text,text)) {
            found=true;
            if (!pin) continue;
        }
        list.push_back(p.text);
    }
    if (text.empty() || found==pin) return;  // the settings changed while the menu was open
    if (pin) list.push_back(text);
    if (!SavePins(list)) return;
    LoadPins();
    RebuildApps();
    g_haveGeo=false;  // the same number of apps can still move the thin line
    Relayout(L"pins");
}
void ShowAppMenu(const DockApp& app,POINT at,DWORD trayPid) {
    const bool tray=trayPid!=0;
    const std::wstring pinText=tray ? L"" : app.pin<0 ? PinText(app.appId,app.exe) :
        size_t(app.pin)<g_pins.size() ? g_pins[app.pin].text : L"";
    auto items=AppMenu(app,tray);
    UINT command=lmenu::Track(&app,std::move(items),at,!tray);
    if (tray && g_panelWnd && IsWindowVisible(g_panelWnd)) {
        // The menu had the focus instead of the panel: give it back, or close the panel if
        // the user went to another window.
        HWND front=GetForegroundWindow();
        if (!command && front && front!=g_panelWnd) ClosePanel();
        else if (!command) SetForegroundWindow(g_panelWnd);
    }
    if (!command) return;
    if (tray) {
        if (g_panel!=PanelKind::Controls || g_page!=Page::Tray) return;
        if (command==TrayRefresh || !SameText(TrayProcess(trayPid),app.exe)) {
            LoadPage(Page::Tray);
            RedrawPanel();
            return;
        }
        ClosePanel();
    }
    switch (command) {
        case AppOpen: LaunchApp(app); break;
        case AppPin: ChangePin(pinText,true); break;
        case AppUnpin: ChangePin(pinText,false); break;
        case AppShow:
        case AppClose:
            for (auto target:app.windows) {
                DWORD pid=0;
                if (!ShowsOnTaskbar(target,&pid) || (tray && !SameText(TrayProcess(pid),app.exe))) continue;
                if (command==AppShow) {FocusWindow(target);break;}
                PostMessageW(target,WM_CLOSE,0,0);
            }
            break;
        case AppLocation: {
            auto path=ILCreateFromPathW(app.exe.c_str());
            if (path) {
                SHOpenFolderAndSelectItems(path,0,nullptr,0);
                ILFree(path);
            }
            break;
        }
        case AppProperties: {
            SHELLEXECUTEINFOW info{sizeof(info)};
            info.fMask=SEE_MASK_INVOKEIDLIST;
            info.lpVerb=L"properties";
            info.lpFile=app.exe.c_str();
            info.nShow=SW_SHOWNORMAL;
            ShellExecuteExW(&info);
            break;
        }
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
            PressKeys({VK_LWIN, 'X'});  // Windows' own quick menu
        }
        return;
    }
    const size_t index = slot - StartSlots();
    if (index >= g_apps.size()) {
        return;
    }
    const DockApp app = g_apps[index];  // a copy: the menu below can change g_apps
    if (button == WM_MBUTTONUP) {
        LaunchApp(app);
        return;
    }
    if (button == WM_RBUTTONUP) {
        const D2D1_RECT_F& r = Geo().apps[slot];
        POINT pos = CurrentWindowPos();
        ShowAppMenu(app, POINT{pos.x + static_cast<LONG>((r.left + r.right) / 2),
                               pos.y + static_cast<LONG>(Geo().bar.top) - 4});
        return;
    }
    if (app.windows.empty()) {
        LaunchApp(app);
        return;
    }
    const HWND front = GetForegroundWindow();
    const bool inFront =
        std::find(app.windows.begin(), app.windows.end(), front) != app.windows.end();
    if (!inFront) {
        FocusWindow(app.windows.front());
    } else if (app.windows.size() == 1) {
        ShowWindowAsync(front, SW_MINIMIZE);
    } else {
        FocusWindow(app.windows.back());  // the one used longest ago: clicks go round them all
    }
}

constexpr WCHAR kMirrorClass[]=L"Lumen.MonitorDock";
void DestroyMirror(DockScreen& screen) {
    if (g_view==&screen) {
        ClosePanel();
        StopFeedback();
        g_view=&g_primary;
        g_tracking=false;
        g_hoverApp=g_hoverTile=-1;
        g_hoverPart=kPartNone;
    }
    DropGlass(screen.glass);
    RemoveAppBar(screen);
    if (screen.edge) DestroyWindow(screen.edge);
    if (screen.wnd) DestroyWindow(screen.wnd);
    ReleaseSurface(screen.image);
}
bool CreateMirror() {
    auto s=std::make_unique<DockScreen>();
    constexpr DWORD style=WS_EX_LAYERED|WS_EX_TOOLWINDOW|WS_EX_TOPMOST|WS_EX_NOACTIVATE;
    s->wnd=CreateWindowExW(style,kMirrorClass,L"Lumen",WS_POPUP,0,0,1,1,nullptr,nullptr,ThisModule(),nullptr);
    s->edge=CreateWindowExW(style,kEdgeClass,L"Lumen edge",WS_POPUP,0,0,1,1,nullptr,nullptr,ThisModule(),nullptr);
    if (!s->wnd || !s->edge || !SetLayeredWindowAttributes(s->edge,0,1,LWA_ALPHA)) {
        Wh_Log(L"Dock: could not create monitor windows (%lu)",GetLastError());
        DestroyMirror(*s);
        return false;
    }
    g_more.push_back(std::move(s));
    return true;
}
void LayoutScreen(DockScreen& screen,Geometry g,PCWSTR reason) {
    MeasureDock(g);

    const bool wantReserve = g_settings.reserveSpace && !g_settings.autoHide;
    EnsureAppBar(screen);
    LONG bottom=g.work.bottom;
    if (wantReserve && screen.registered) {
        RECT strip = Reserve(screen,g.monitor, g.winH);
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
    g.edge = RECT{g.shown.x + side, bottom - kEdgePx, g.shown.x + side + (LONG)(g.bar.right - g.bar.left),
                  bottom};

    const auto& old=screen.geo;
    const bool changed=!g_haveGeo || old.monitorHandle!=g.monitorHandle ||
        old.winW!=g.winW || old.winH!=g.winH || old.scale!=g.scale || old.dpi!=g.dpi ||
        old.apps.size()!=g.apps.size() || old.dividerX!=g.dividerX;
    if (changed) {
        Wh_Log(L"Dock: %s on %s, %u dpi, %dx%d px (%s)",wantReserve?L"reserved":L"floating",
               g.device,g.dpi,g.winW,g.winH,reason);
        screen.dirty=true;
    }
    screen.geo=std::move(g);
}

void Relayout(PCWSTR reason) {
    MarkIndicator();
    auto list=ListMonitors();
    auto preferred=ChooseMonitor(list);
    std::vector<Geometry> layouts(1);
    if (!ReadMonitor(layouts.front(),preferred)) return;
    if (g_settings.allMonitors) for (auto& m:list) {
        if (m.handle==preferred) continue;
        Geometry g;
        if (ReadMonitor(g,m.handle)) layouts.push_back(std::move(g));
    }
    // A shell work-area callback can occur during the hover delay. Keep the
    // pending timer and the current cards when the dock hasn't moved.
    auto oldMonitor=Geo().monitorHandle;
    auto oldPosition=Geo().shown;
    float oldScale=Geo().scale;
    auto oldSlots=Geo().apps.size();
    g_primary.wnd=g_wnd.load();
    g_primary.edge=g_edge;
    while (g_more.size()+1>layouts.size()) {
        DestroyMirror(*g_more.back());
        g_more.pop_back();
    }
    while (g_more.size()+1<layouts.size()) if (!CreateMirror()) break;
    // Release old strips before moving either window, including primary-screen swaps.
    size_t index=0;
    ForScreens([&](DockScreen& s){
        const auto& next=layouts[index++];
        if (s.geo.monitorHandle && (s.geo.monitorHandle!=next.monitorHandle ||
            wcscmp(s.geo.device,next.device)!=0 || !EqualRect(&s.geo.monitor,&next.monitor))) {
            RemoveAppBar(s);
            s.dirty=true;
            if (&s==g_view) {ClosePanel();StopFeedback();}
            SetTimer(g_wnd.load(),kTimerRefit,kRefitMs,nullptr);
        }
    });
    index=0;
    ForScreens([&](DockScreen& s){LayoutScreen(s,std::move(layouts[index++]),reason);});
    if (!g_haveGeo && g_settings.autoHide) {
        if (auto* underMouse=CursorScreen()) g_view=underMouse;
    }
    g_haveGeo=true;
    ReadFullscreen();
    if (oldMonitor!=Geo().monitorHandle || oldPosition.x!=Geo().shown.x ||
        oldPosition.y!=Geo().shown.y || oldScale!=Geo().scale ||
        oldSlots!=Geo().apps.size() || wcscmp(reason,L"settings")==0) picker::Hide();
    else picker::Refresh();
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
        Wh_Log(L"Dock: the explorer part is not running yet; it will find the dock itself");
    }
}

void SayGoodbyeToExplorer() {
    if (HWND part = FindTopLevel(kExplorerPartClass)) {
        DWORD_PTR result;
        SendMessageTimeoutW(part, g_msgBye, GetCurrentProcessId(), 0, SMTO_ABORTIFHUNG, 2000,
                            &result);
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
    if (!keepPanel) ClosePanel();
    const bool controlsHidden = g_settings.hidden[kTileControls];
    LoadSettings();
    ApplyTheme();
    RestoreLayout();
    g_wheel = 0;
    KillTimer(g_wnd.load(),kSeenTimer);
    g_seenNotices.clear();
    WatchConnections(true);
    if (!NoticesEnabled() || !g_settings.showBanners) SyncBanners(false);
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
        if (controlsHidden) StartControls();
        else StopControls();
    }
    g_hoverPart = kPartNone;
    g_hoverTile = -1;
    if (g_keepAwake && (g_settings.hidden[kTileControls] ||
        std::find(g_settings.controls.begin(),g_settings.controls.end(),CenterButton)==g_settings.controls.end())) {
        SetThreadExecutionState(ES_CONTINUOUS);
        g_keepAwake=false;
    }
    Wh_Log(L"Dock: settings changed (tile %d, auto-hide %d, reserve %d)", g_settings.tileSize,
           g_settings.autoHide, g_settings.reserveSpace);
    LoadPins();
    RebuildApps();
    HWND wnd = g_wnd.load();
    KillTimer(wnd, kTimerHide);
    KillTimer(wnd, kTimerAnim);
    g_animating = false;
    g_slide = 0.0f;  // show the result
    g_haveGeo = false;  // forces a redraw
    g_heldUntil = 0;
    Relayout(L"settings");
    RegisterRevealHotkey();
    ScheduleTick();  // the seconds ring may have been turned on or off
    if (g_settings.autoHide) {
        SetTimer(wnd, kTimerHide, kFirstHideMs, nullptr);
    }
}

LRESULT CALLBACK EdgeWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_MOUSEMOVE: {
            auto* screen=FindScreen(hwnd);
            if (g_settings.autoHide && screen && screen==CursorScreen() && SelectRevealScreen(screen))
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
bool RouteDockInput(HWND hwnd,UINT msg) {
    auto* screen=FindScreen(hwnd);
    if (!screen || screen->fullscreen || !g_haveGeo) return false;
    if (g_settings.autoHide && hwnd==screen->wnd && !screen->visible) return false;
    if (screen==g_view) return true;
    if (msg==WM_MOUSELEAVE || (msg==WM_MOUSEMOVE && g_panel!=PanelKind::None)) return false;
    picker::Hide();
    ClosePanel();
    StopFeedback();
    g_tracking=false;
    g_pressApp=g_pressTile=g_hoverTile=g_hoverApp=-1;
    g_pressPart=g_hoverPart=kPartNone;
    RedrawOne();
    g_view=screen;
    return true;
}
LRESULT CALLBACK DockWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (((msg>=WM_MOUSEFIRST && msg<=WM_MOUSELAST) || msg==WM_MOUSELEAVE) &&
        !RouteDockInput(hwnd,msg)) return 0;
    if (msg != 0 && msg == g_msgTaskbarCreated) {
        // Explorer restarted: its AppBar list is new, and its explorer part is new.
        Wh_Log(L"Dock: Explorer restarted");
        ForScreens([](DockScreen& s){s.registered=s.reserving=false;s.reserved={};});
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
            int slot=AppAt(x,y);
            if (slot!=g_hoverApp || (slot>=0 && picker::slot<0 && picker::pending<0))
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
            g_pressApp = AppAt(x, y);
            g_pressTile = msg == WM_LBUTTONDOWN ? TileAt(x, y) : -1;
            g_pressPart = msg == WM_LBUTTONDOWN ? WidgetPartAt(x, y) : kPartNone;
            return 0;
        }
        case WM_LBUTTONUP:
        case WM_MBUTTONUP:
        case WM_RBUTTONUP: {
            const int x = GET_X_LPARAM(lParam);
            const int y = GET_Y_LPARAM(lParam);
            const int app = AppAt(x, y);
            const int pressed = g_pressApp;
            g_pressApp = -1;
            if (msg==WM_RBUTTONUP && (wParam&MK_CONTROL)) {
                ShowEditor();
                return 0;
            }
            if (app >= 0 && app == pressed) {
                OnAppClick(app, msg);
            }
            const int tile = TileAt(x, y);
            if (msg==WM_RBUTTONUP && app<0 && pressed<0) {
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
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_ACTIVATE:
            if (auto* view=FindScreen(hwnd); view && view->registered) {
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
                auto* screen=FindScreen(hwnd);
                if (!screen) break;
                POINT want=screen->geo.shown;
                if (!screen->visible) break;
                want.y+=SlideOffset(screen->geo);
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
                case kSeenTimer: FinishSeen();return 0;
                case kBluetoothPoll:
                    if (!g_btWatches.empty()) KillTimer(hwnd,kBluetoothPoll);  // one-shot after a change
                    CheckConnections();
                    return 0;
                case kFeedbackFrame: FeedbackFrame();NextConnection();return 0;
                case kFeedbackEnd:
                    KillTimer(hwnd,kFeedbackEnd);
                    g_feedback.leaving=true;
                    g_feedback.from=g_feedback.opacity;
                    g_feedback.start=GetTickCount64();
                    SetTimer(hwnd,kFeedbackFrame,15,nullptr);
                    FeedbackFrame();
                    NextConnection();
                    return 0;
                case kAlertPoll:
                    // Only a fallback: NotificationChanged or the change signal bring the news, and
                    // without access there is nothing to read. Then the timer stops for good.
                    if (g_alertToken.value || g_alertSignal || !g_listener) {
                        KillTimer(hwnd,kAlertPoll);
                        return 0;
                    }
                    if (!g_alertBusy && !(HistoryOpen() && g_pending)) RefreshBadge();
                    return 0;
                case kAlertDebounce:
                    KillTimer(hwnd,kAlertDebounce);
                    if (g_panel==PanelKind::Controls && g_page==Page::Notices && !g_banner) {
                        if (!g_pending) LoadPage(Page::Notices);
                        else g_alertAgain=true;
                    } else RefreshBadge();
                    return 0;
                case kRefreshDevices:
                    KillTimer(hwnd,kRefreshDevices);
                    if (g_panel==PanelKind::Controls && g_page==Page::Wifi && !g_pending) LoadPage(Page::Wifi);
                    return 0;
                case kTimerTick:
                    OnTick();
                    return 0;
            }
            break;
        case kWmMusic: {
            std::unique_ptr<MusicState> state(reinterpret_cast<MusicState*>(lParam));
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
            return 0;
        case WM_MOUSEWHEEL: {
            POINT p{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            if (ScreenToClient(hwnd,&p) && WidgetPartAt(p.x,p.y)==kControlBase+VolumeButton)
                VolumeWheel(wParam);
            return 0;
        }
        case WM_ENDSESSION:
            if (wParam) SyncBanners(false);
            return 0;
        case kWmWork:
            RunResults();
            return 0;
        case kWmAlerts:
            if (NoticesEnabled()) {
                if (wParam) {
                    WatchAlerts();
                    // Access granted but no events from Windows: look every 1.5 s instead.
                    if (g_polling && g_listener && !g_alertToken.value && !g_alertSignal)
                        SetTimer(hwnd,kAlertPoll,1500,nullptr);
                }
                SetTimer(hwnd,kAlertDebounce,100,nullptr);
            }
            return 0;
        case kWmBluetooth:  // a paired device changed: read the list once things settle
            if (!g_btWatches.empty()) SetTimer(hwnd,kBluetoothPoll,300,nullptr);
            return 0;
        case kWmVolumeKey:
            if (!g_settings.hidden[kTileControls]) VolumeKey(static_cast<UINT>(wParam));
            return 0;
        case kWmAudio:
            if (g_settings.hidden[kTileControls]) return 0;
            if (wParam) { BindOutput(); CheckConnections(); } else ReadVolume();
            VolumeFeedback(wParam!=0);
            if (wParam && !g_pending && g_panel==PanelKind::Controls && g_page==Page::Outputs)
                LoadPage(Page::Outputs);
            RedrawTiles(false,false,true);
            if (g_panel == PanelKind::Controls) RedrawPanel();
            return 0;
        case WM_POWERBROADCAST:
            if (wParam==PBT_POWERSETTINGCHANGE && lParam && g_lightNotify) {
                auto p=reinterpret_cast<POWERBROADCAST_SETTING*>(lParam);
                if (IsEqualGUID(p->PowerSetting,kDisplayLight) && p->DataLength>=1 && p->Data[0]<=100) {
                    int level=p->Data[0];
                    if (g_lastLight>=0 && g_lastLight!=level) ShowFeedback(Feedback::Light,level);
                    g_lastLight=level;
                    if (g_panel==PanelKind::Controls && g_page==Page::Home && !g_dragLight && !g_model.external)
                        g_model.brightness=level;
                }
            }
            if (wParam == PBT_APMRESUMEAUTOMATIC && g_outputs) {BindOutput();VolumeFeedback(true);}
            ReadPower();
            RedrawTiles(false,false,true);
            if (g_panel == PanelKind::Controls) RedrawPanel();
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

LRESULT CALLBACK MirrorWndProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp) {
    // No duplicate settings, audio, hotkey, timers or shutdown handling.
    if ((msg>=WM_MOUSEFIRST && msg<=WM_MOUSELAST) || msg==WM_MOUSELEAVE ||
        msg==WM_MOUSEACTIVATE || msg==WM_ACTIVATE || msg==WM_WINDOWPOSCHANGED ||
        msg==WM_DPICHANGED || (msg && msg==g_msgAppBar))
        return DockWndProc(hwnd,msg,wp,lp);
    if (msg==WM_CLOSE) return 0;
    return DefWindowProcW(hwnd,msg,wp,lp);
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
    if (g_keepAwake) SetThreadExecutionState(ES_CONTINUOUS);
    SyncBanners(false);
    SetAlertPolling(false);
    StopAlerts();
    WatchConnections(false);
    photos::Clear(true);
    StopWorker();
    StopControls();
    StopMusic();
    ClosePanel();
    if (g_panelWnd) {
        DestroyWindow(g_panelWnd);
        g_panelWnd = nullptr;
        DropGlass(g_panelGlass);
    }
    if (wnd) {
        KillTimer(wnd, kTimerTick);
    }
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
    g_view=&g_primary;
    for (auto& s:g_more) DestroyMirror(*s);
    g_more.clear();
    RemoveAppBar(g_primary);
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
    hr = DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                             reinterpret_cast<IUnknown**>(&g_dwrite));
    if (FAILED(hr)) {
        Wh_Log(L"Dock: DWriteCreateFactory failed (0x%08lX); the widgets show no text", hr);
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
    wc.lpszClassName=kMirrorClass;
    wc.lpfnWndProc=MirrorWndProc;
    if (!RegisterClassExW(&wc)) Wh_Log(L"Dock: secondary displays unavailable (%lu)",GetLastError());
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
        Wh_Log(L"Dock: RegisterClassEx (panel) failed (%lu); no panels", GetLastError());
    }

    pc.lpfnWndProc = picker::Proc;
    pc.lpszClassName = picker::kClass;
    if (!RegisterClassExW(&pc)) Wh_Log(L"Dock: window previews unavailable (%lu)",GetLastError());

    pc.lpfnWndProc = lmenu::Proc;
    pc.lpszClassName = lmenu::kClass;
    if (!RegisterClassExW(&pc)) Wh_Log(L"Dock: Lumen menus unavailable (%lu)",GetLastError());
    WNDCLASSEXW gc{};
    gc.cbSize = sizeof(gc);
    gc.lpfnWndProc = GlassWndProc;
    gc.hInstance = instance;
    gc.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));  // black = clear glass
    gc.lpszClassName = kGlassClass;
    if (!RegisterClassExW(&gc)) Wh_Log(L"Dock: glass unavailable (%lu)",GetLastError());

    const DWORD exStyle = WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE;
    HWND wnd = CreateWindowExW(exStyle, kDockClass, L"Lumen", WS_POPUP, 0, 0, 1, 1, nullptr,
                               nullptr, instance, nullptr);
    if (!wnd) {
        Wh_Log(L"Dock: CreateWindowEx failed (%lu)", GetLastError());
        return false;
    }
    g_wnd = wnd;
    g_edge = CreateWindowExW(exStyle, kEdgeClass, L"Lumen edge", WS_POPUP, 0, 0, 1, 1, nullptr,
                             nullptr, instance, nullptr);
    if (g_edge) {
        // Alpha 1 of 255: invisible, but it still gets the mouse.
        SetLayeredWindowAttributes(g_edge, 0, 1, LWA_ALPHA);
    } else {
        Wh_Log(L"Dock: the reveal strip could not be created (%lu); auto-hide is off",
               GetLastError());
        g_settings.autoHide = false;
    }

    // If Windhawk runs elevated, Explorer (not elevated) must still reach the dock.
    for (UINT m : {g_msgTaskbarCreated, g_msgAppBar}) {
        ChangeWindowMessageFilterEx(wnd, m, MSGFLT_ALLOW, nullptr);
    }

    g_foregroundHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
                                       OnForegroundChanged, 0, 0,
                                       WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    if (!g_foregroundHook) {
        Wh_Log(L"Dock: SetWinEventHook failed; full screen is only seen through the AppBar");
    }

    hr = CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                          IID_PPV_ARGS(&g_wic));
    if (FAILED(hr)) {
        Wh_Log(L"Dock: no WIC (0x%08lX); apps show without icons", hr);
    }
    LoadPins();
    RebuildApps();
    HookWindowEvents();

    if (!g_settings.hidden[kTileControls]) StartControls();
    banners::Restore();
    if (NoticesEnabled()) {
        SetAlertPolling(true);
        WatchAlerts();
        RefreshBadge();
    }
    Relayout(L"start");
    WatchConnections(true);
    if (NoticesEnabled()) g_front=FrontIdentity(GetForegroundWindow());
    RegisterRevealHotkey();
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
    // Keeps COM up until the process ends (never given back). Otherwise the last CoUninitialize
    // unloads Windows' notification library (wpnapps.dll), which crashes in its own cleanup.
    // Looked up at run time: Windhawk's 32-bit ole32 import library does not have it.
    void* cookie = nullptr;  // CO_MTA_USAGE_COOKIE, only declared for Windows 8 and later
    auto* keep = reinterpret_cast<HRESULT(WINAPI*)(void**)>(
        GetProcAddress(GetModuleHandleW(L"combase.dll"), "CoIncrementMTAUsage"));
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
    g_thread = g_stop ? CreateThread(nullptr, 0, DockThread, nullptr, 0, &g_threadId) : nullptr;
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

// explorer.exe: the explorer part. windhawk.exe: the tool-mod code below starts a dedicated
// windhawk.exe process for this mod, and the dock runs there.

}  // namespace

// Windows 11 check and settings, for both parts.
bool LumenPrepare(PCWSTR part) {
    DWORD build = 0;
    if (!IsSupportedWindows(&build)) {
        Wh_Log(L"Lumen needs Windows 11 (this is build %lu); doing nothing here", build);
        return false;
    }
    if (!IsKnownBuild(build)) {
        Wh_Log(L"Windows build %lu was not tested with Lumen; it only uses public APIs, so it "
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
    // Everything is closed and put back. End here instead of in the ExitProcess below, which
    // would still run wpnapps.dll's cleanup, the one that crashes (see DockThread).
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
// Lumen also targets explorer.exe: the snippet's Wh_Mod* functions are renamed WhToolSnippet_*
// and called from the Wh_Mod* functions at the very end only in windhawk.exe.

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
// Windhawk entry points: explorer.exe runs the explorer part, windhawk.exe the code above.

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
