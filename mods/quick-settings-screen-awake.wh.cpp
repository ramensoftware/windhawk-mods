// ==WindhawkMod==
// @id              quick-settings-screen-awake
// @name            Keep Awake in Quick Settings
// @name:it-IT      Tieni acceso il PC da Win+A
// @name:de-DE      PC wach halten in den Schnelleinstellungen
// @name:es-ES      Mantener el PC activo desde la configuración rápida
// @name:fr-FR      Garder le PC actif depuis les paramètres rapides
// @name:pt-BR      Manter o PC ativo nas configurações rápidas
// @description     PC goes to sleep during a download or video export? Use Win+A to keep it awake with a timer, even when locked.
// @description:it-IT Il PC va in standby durante un download o un’esportazione? Con Win+A puoi scegliere per quanto tempo tenerlo acceso, anche a PC bloccato.
// @description:de-DE Der Bildschirm geht aus, der PC wechselt beim Download in den Standby? Mit Win+A kannst du den PC wach halten und den Energiesparmodus verhindern, mit oder ohne Timer.
// @description:es-ES ¿La pantalla se apaga y el PC entra en suspensión a mitad de una descarga? Pulsa Win+A para mantener la pantalla encendida y evitar la suspensión, con o sin temporizador.
// @description:fr-FR L’écran s’éteint et le PC se met en veille en plein téléchargement ? Appuyez sur Win+A pour éviter la mise en veille et garder l’écran allumé, avec ou sans minuterie.
// @description:pt-BR A tela apaga e o PC entra em suspensão no meio de um download? Pressione Win+A para manter a tela ligada e evitar a suspensão, com ou sem temporizador.
// @version         1.0.0
// @author          mamt104
// @github          https://github.com/mamt104
// @license         MIT
// @include         ShellHost.exe
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -luuid -luser32 -lwtsapi32 -ladvapi32 -lshell32 -ld2d1
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Keep Awake in Quick Settings

Windows goes to sleep halfway through a download or a video export?
Press **Win+A** and select the **moon** to keep your PC and screen awake.
You can close Quick Settings. Select the **sun** to stop.

![Keep Awake turned off in Quick Settings](https://raw.githubusercontent.com/mamt104/windhawk-mods/eb4d0a14e634a1e120ae136be423a2b122fcb1e8/screenshots/keep-awake/release-en-off.png)

Use the **arrow** to start a timer for **15 or 30 minutes**, **1, 2 or 4 hours**,
or **Until I turn it off**. Changing the duration restarts the timer.
The mod does not track when a download or export finishes.

Choose one position in the mod settings.

* **Below the sliders** shows the time left in a row.
* **In the grid** adds a tile you can drag. If the arrow is missing,
  right-click the tile for the timer.

## Leaving your PC unattended

By default **Win+L** ends the session. Enable **Keep the PC awake when
locked** to let your work continue on the original timer. Windows still
locks normally and can turn the screen off. Unlocking before the timer
ends requests the display again. Signing out, disconnecting, suspending
or disabling the mod ends the session.

The sun means Windows accepted the requests. Keep Awake makes temporary
requests in Explorer. It never sets your power plan to **Never**.
The screen may stay on if another app or your settings keep it awake.
Manual sleep, lid actions and power policies can still take priority.
On battery, [Modern Standby](https://learn.microsoft.com/windows/win32/api/winbase/nf-winbase-powersetrequest)
can end the system request five minutes after the Windows sleep timeout
expires. Plug in for long jobs.

Requires Windows 11 with ShellHost. If the private grid interface isn't
available or the first render was interrupted, the mod uses the row.
To try the grid again, select the row, open Win+A, then select the grid.

[Caffeine](https://windhawk.net/mods/caffeine) offers similar timers in
the notification area. Keep Awake integrates the timer into Quick Settings
and can keep just the PC awake while Windows is locked.

## Credits

The Quick Settings integration builds on DoubleCrunch's
[Extra Dim in Quick Settings](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/quick-settings-extra-dim.wh.cpp)
(MIT).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- placement: "row"
  $name: "Button position"
  $name:it-IT: "Posizione del pulsante"
  $name:de-DE: "Position der Schaltfläche"
  $name:es-ES: "Posición del botón"
  $name:fr-FR: "Position du bouton"
  $name:pt-BR: "Posição do botão"
  $description: "In the grid you can drag the tile. Use the arrow to set a timer."
  $description:it-IT: "Nella griglia puoi spostare il tasto trascinandolo. Apri il timer con la freccia."
  $description:de-DE: "In der Übersicht lässt sich die Kachel verschieben. Der Pfeil öffnet den Timer."
  $description:es-ES: "Puedes arrastrar el botón en la cuadrícula. La flecha abre el temporizador."
  $description:fr-FR: "Dans la grille, déplacez la vignette en la faisant glisser. La flèche ouvre la minuterie."
  $description:pt-BR: "Na grade, arraste o botão para movê-lo. A seta abre o temporizador."
  $options:
    - "row": "Below the brightness and volume sliders"
    - "grid": "In the Quick Settings grid"
  $options:it-IT:
    - "row": "Sotto i cursori di luminosità e volume"
    - "grid": "Nella griglia delle Impostazioni rapide"
  $options:de-DE:
    - "row": "Unter den Reglern für Helligkeit und Lautstärke"
    - "grid": "Als Kachel in den Schnelleinstellungen"
  $options:es-ES:
    - "row": "Debajo de los controles de brillo y volumen"
    - "grid": "En la cuadrícula de configuración rápida"
  $options:fr-FR:
    - "row": "Sous les curseurs de luminosité et de volume"
    - "grid": "Dans la grille des paramètres rapides"
  $options:pt-BR:
    - "row": "Abaixo dos controles de brilho e volume"
    - "grid": "Na grade das configurações rápidas"
- duration: "0"
  $name: "Default duration"
  $name:it-IT: "Durata predefinita"
  $name:de-DE: "Standarddauer"
  $name:es-ES: "Duración predeterminada"
  $name:fr-FR: "Durée par défaut"
  $name:pt-BR: "Duração padrão"
  $description: "Use the arrow to choose a different duration for this session."
  $description:it-IT: "Usa la freccia per scegliere un’altra durata solo per questa volta."
  $description:de-DE: "Mit dem Pfeil kannst du für diese Sitzung eine andere Dauer wählen."
  $description:es-ES: "Usa la flecha para elegir otra duración solo para esta sesión."
  $description:fr-FR: "Utilisez la flèche pour choisir une autre durée uniquement pour cette session."
  $description:pt-BR: "Use a seta para escolher outra duração apenas para esta sessão."
  $options:
    - "0": "Until I turn it off"
    - "15": "15 minutes"
    - "30": "30 minutes"
    - "60": "1 hour"
    - "120": "2 hours"
    - "240": "4 hours"
  $options:it-IT:
    - "0": "Finché non lo disattivo"
    - "15": "15 minuti"
    - "30": "30 minuti"
    - "60": "1 ora"
    - "120": "2 ore"
    - "240": "4 ore"
  $options:de-DE:
    - "0": "Bis zum Ausschalten der Funktion"
    - "15": "15 Minuten"
    - "30": "30 Minuten"
    - "60": "1 Stunde"
    - "120": "2 Stunden"
    - "240": "4 Stunden"
  $options:es-ES:
    - "0": "Hasta que lo desactive"
    - "15": "15 minutos"
    - "30": "30 minutos"
    - "60": "1 hora"
    - "120": "2 horas"
    - "240": "4 horas"
  $options:fr-FR:
    - "0": "Jusqu’à désactivation"
    - "15": "15 minutes"
    - "30": "30 minutes"
    - "60": "1 heure"
    - "120": "2 heures"
    - "240": "4 heures"
  $options:pt-BR:
    - "0": "Até eu desativar"
    - "15": "15 minutos"
    - "30": "30 minutos"
    - "60": "1 hora"
    - "120": "2 horas"
    - "240": "4 horas"
- keepOnLock: false
  $name: "Keep the PC awake when locked"
  $name:it-IT: "Tieni il PC attivo anche quando lo blocco"
  $name:de-DE: "PC bei gesperrtem Windows wach halten"
  $name:es-ES: "Mantener el PC activo al bloquearlo"
  $name:fr-FR: "Garder le PC actif une fois verrouillé"
  $name:pt-BR: "Manter o PC ativo quando bloqueado"
  $description: "Win+L keeps the timer running and lets the screen turn off. When disabled, locking ends the session."
  $description:it-IT: "Con Win+L il timer continua e lo schermo può spegnersi. Se disattivi questa opzione, il blocco interrompe la sessione."
  $description:de-DE: "Bei Win+L läuft der Timer weiter und der Bildschirm darf ausgehen. Ohne diese Option endet die Sitzung beim Sperren."
  $description:es-ES: "Con Win+L el temporizador sigue en marcha y la pantalla puede apagarse. Sin esta opción, el bloqueo termina la sesión."
  $description:fr-FR: "Avec Win+L, le minuteur continue et l’écran peut s’éteindre. Sans cette option, le verrouillage met fin à la session."
  $description:pt-BR: "Com Win+L, o temporizador continua e a tela pode se apagar. Sem essa opção, o bloqueio encerra a sessão."
- animations: true
  $name: "Animate the moon and sun"
  $name:it-IT: "Anima la luna e il sole"
  $name:de-DE: "Mond und Sonne animieren"
  $name:es-ES: "Animar la luna y el sol"
  $name:fr-FR: "Animer la lune et le soleil"
  $name:pt-BR: "Animar a lua e o sol"
  $description: "Follows Windows animation and contrast settings in both layouts."
  $description:it-IT: "Rispetta le impostazioni di Windows per le animazioni e il contrasto in entrambe le posizioni."
  $description:de-DE: "Berücksichtigt in beiden Ansichten die Windows-Einstellungen für Animationen und Kontrast."
  $description:es-ES: "Respeta la configuración de animaciones y contraste de Windows en ambas posiciones."
  $description:fr-FR: "Respecte les paramètres d’animation et de contraste de Windows dans les deux positions."
  $description:pt-BR: "Respeita as configurações de animação e contraste do Windows nas duas posições."
*/
// ==/WindhawkModSettings==

/*
 * MIT License
 * Copyright (c) 2026 mamt104
 * Portions of the Quick Settings integration (c) DoubleCrunch, MIT.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#include <windows.h>
#include <inspectable.h>
#include <winstring.h>
#include <string_view>
#include <wtsapi32.h>
#include <shellapi.h>
#include <cstring>
#include <windhawk_utils.h>
#undef GetCurrentTime
#define WH_WINRT_WINUI2
#include <d2d1.h>
#include <winrt/Windows.Graphics.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cwchar>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

// windows.graphics.interop.h isn't shipped with this Windhawk toolchain.
// This is the Windows interop contract used by CompositionPath.
struct AwakeGeometryInterop : ::IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetGeometry(ID2D1Geometry**) = 0;
    virtual HRESULT STDMETHODCALLTYPE TryGetGeometryUsingFactory(ID2D1Factory*, ID2D1Geometry**) = 0;
};
template<> inline constexpr winrt::guid winrt::impl::guid_v<AwakeGeometryInterop>
    {L"0657af73-53fd-47cf-84ff-c8492d2a80a3"};

// Private contract used by ControlCenter on Windows 11. Never register a
// system action, edit the QuickActions registry, or replace a built-in action.
struct AwakeQuickAction : ::IInspectable {
    virtual HRESULT STDMETHODCALLTYPE ActionType(INT32*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Id(HSTRING*) = 0;
    virtual HRESULT STDMETHODCALLTYPE FriendlyName(HSTRING*) = 0;
    virtual HRESULT STDMETHODCALLTYPE IsApplicable(bool*) = 0;
    virtual HRESULT STDMETHODCALLTYPE IsEnabled(bool*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Title(HSTRING*) = 0;
    virtual HRESULT STDMETHODCALLTYPE StatusText(HSTRING*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Icon(HSTRING*) = 0;
    virtual HRESULT STDMETHODCALLTYPE IsActive(bool*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Attention(bool*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Blinking(bool*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Invoke() = 0;
    virtual HRESULT STDMETHODCALLTYPE SecondaryInvoke() = 0;
    virtual HRESULT STDMETHODCALLTYPE Subscribe(void*, winrt::event_token*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Unsubscribe(winrt::event_token) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetValue(HSTRING, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetValue(HSTRING, void*) = 0;
};
template<> inline constexpr winrt::guid winrt::impl::guid_v<AwakeQuickAction>
    {L"1089de08-4584-4386-8583-3edaf365700d"};

namespace {
namespace x = winrt::Windows::UI::Xaml;
namespace c = x::Controls;
namespace p = c::Primitives;
namespace media = x::Media;
namespace anim = media::Animation;
namespace vm = winrt::Windows::UI::ViewManagement;
using AP = x::Automation::AutomationProperties;
using winrt::Windows::UI::Color;
using winrt::Windows::Foundation::IInspectable;

constexpr wchar_t kClass[] = L"Windhawk.ScreenAwake." WH_MOD_ID;
constexpr UINT kDetach = WM_APP + 17;
constexpr UINT kRemove = WM_APP + 18;
constexpr UINT kRefresh = WM_APP + 19;
constexpr UINT kOrderChanged = WM_APP + 20;
constexpr UINT kInvoke = WM_APP + 22;
constexpr UINT kMenu = WM_APP + 23;
constexpr UINT kRebuild = WM_APP + 21;
constexpr UINT_PTR kMinute = 1;
constexpr int kAutomatic = -1;
constexpr int kUnlimited = 0;
constexpr std::array<int, 7> kChoices = {kAutomatic, kUnlimited, 15, 30, 60, 120, 240};

std::atomic<bool> stopping{};
std::atomic<HWND> controller{};
std::atomic<int> defaultMinutes{};
std::atomic<bool> animateIcon{true};
std::atomic<bool> gridRequested{};
std::atomic<bool> keepOnLock{};
std::atomic<HWND> agentWindow{};
HINSTANCE instance;
namespace ui {
WORD language = LANG_ENGLISH;

constexpr WORD LanguageFor(LANGID id) noexcept {
    if (PRIMARYLANGID(id) == LANG_PORTUGUESE &&
        id != MAKELANGID(LANG_PORTUGUESE, SUBLANG_PORTUGUESE_BRAZILIAN))
        return LANG_ENGLISH;
    return PRIMARYLANGID(id);
}

struct Phrase {
    PCWSTR en, it, de, es, fr, pt;
    PCWSTR operator()() const noexcept {
        switch (language) {
            case LANG_ITALIAN:    return it;
            case LANG_GERMAN:     return de;
            case LANG_SPANISH:    return es;
            case LANG_FRENCH:     return fr;
            case LANG_PORTUGUESE: return pt;
            default:              return en;
        }
    }
};

// English, Italian, German, Spanish, French, Brazilian Portuguese.
constexpr Phrase tile{
    L"Keep awake", L"Tieni acceso", L"Wach halten",
    L"Mantener activo", L"Garder actif", L"Manter ativo"};
constexpr Phrase rowTitle{
    L"Keep screen and PC on", L"Tieni accesi schermo e PC",
    L"Bildschirm und PC anlassen", L"Mantener pantalla y PC activos",
    L"Garder l’écran et le PC allumés", L"Manter a tela e o PC ligados"};
constexpr Phrase screen{
    L"Keep screen on", L"Mantieni lo schermo acceso",
    L"Bildschirm anlassen", L"Mantener la pantalla encendida",
    L"Garder l’écran allumé", L"Manter a tela ligada"};
constexpr Phrase enable{
    L"Keep the display and PC awake", L"Tieni accesi schermo e PC",
    L"Bildschirm und PC eingeschaltet lassen", L"Mantener la pantalla y el PC encendidos",
    L"Garder l’écran et le PC allumés", L"Manter a tela e o PC ligados"};
constexpr Phrase disable{
    L"Turn off", L"Disattiva", L"Ausschalten",
    L"Desactivar", L"Désactiver", L"Desativar"};
constexpr Phrase timer{
    L"Timer and settings", L"Durata e impostazioni",
    L"Timer und Einstellungen", L"Temporizador y configuración",
    L"Minuteur et paramètres", L"Temporizador e configurações"};
constexpr Phrase openPower{
    L"Open Power settings", L"Apri impostazioni di alimentazione",
    L"Energieeinstellungen öffnen", L"Abrir configuración de energía",
    L"Ouvrir les paramètres d’alimentation", L"Abrir configurações de energia"};
constexpr Phrase unlimited{
    L"Until I turn it off", L"Finché non lo disattivo",
    L"Bis zum Ausschalten", L"Hasta que lo desactive",
    L"Jusqu’à désactivation", L"Até eu desativar"};
constexpr Phrase oneHour{
    L"1 hour", L"1 ora", L"1 Stunde", L"1 hora", L"1 heure", L"1 hora"};
constexpr Phrase hours{
    L" hours", L" ore", L" Stunden", L" horas", L" heures", L" horas"};
constexpr Phrase minutes{
    L" minutes", L" minuti", L" Minuten", L" minutos", L" minutes", L" minutos"};
constexpr Phrase updating{
    L"Updating…", L"Un attimo…", L"Wird aktualisiert…",
    L"Actualizando…", L"Mise à jour…", L"Atualizando…"};
constexpr Phrase unavailable{
    L"Unavailable", L"Non disponibile", L"Nicht verfügbar",
    L"No disponible", L"Indisponible", L"Indisponível"};
constexpr Phrase explorerError{
    L"Explorer unavailable. Try again.", L"Explorer non risponde. Riprova.",
    L"Explorer nicht verfügbar. Erneut versuchen.", L"Explorador no disponible. Inténtalo de nuevo.",
    L"Explorateur indisponible. Réessayez.", L"Explorer indisponível. Tente de novo."};
constexpr Phrase unknown{
    L"Status unknown. Try again.", L"Stato sconosciuto. Riprova.",
    L"Status unbekannt. Erneut versuchen.", L"Estado desconocido. Inténtalo de nuevo.",
    L"État inconnu. Réessayez.", L"Estado desconhecido. Tente de novo."};
constexpr Phrase denied{
    L"Access denied", L"Accesso negato", L"Zugriff verweigert",
    L"Acceso denegado", L"Accès refusé", L"Acesso negado"};
constexpr Phrase windowsDenied{
    L"Windows denied access", L"Windows ha negato l’accesso",
    L"Windows hat den Zugriff verweigert", L"Windows ha denegado el acceso",
    L"Windows a refusé l’accès", L"O Windows negou o acesso"};
constexpr Phrase blocked{
    L"Blocked", L"Bloccato", L"Blockiert", L"Bloqueado", L"Bloqué", L"Bloqueado"};
constexpr Phrase policy{
    L"Blocked by Windows policy", L"Bloccato dai criteri di Windows",
    L"Durch Windows-Richtlinie blockiert", L"Bloqueado por directiva de Windows",
    L"Bloqué par une stratégie Windows", L"Bloqueado pela política do Windows"};
constexpr Phrase error{
    L"Error ", L"Errore ", L"Fehler ", L"Error ", L"Erreur ", L"Erro "};
constexpr Phrase expired{
    L"Timer ended", L"Timer finito", L"Timer abgelaufen",
    L"Tiempo agotado", L"Minuteur terminé", L"Tempo esgotado"};
constexpr Phrase off{
    L"Off", L"Disattivato", L"Aus", L"Desactivado", L"Désactivé", L"Desativado"};
constexpr Phrase on{
    L"On", L"Attivo", L"Ein", L"Activado", L"Activé", L"Ativado"};
constexpr Phrase automatic{
    L"Off · Windows timeouts", L"Disattivato · Tempi di Windows",
    L"Aus · Windows-Zeitlimits", L"Desactivado · Tiempos de Windows",
    L"Désactivé · Délais de Windows", L"Desativado · Tempos do Windows"};
constexpr Phrase noTimer{
    L"On · No timer", L"Attivo · Senza timer",
    L"Ein · Ohne Timer", L"Activado · Sin temporizador",
    L"Activé · Sans minuteur", L"Ativado · Sem temporizador"};
constexpr Phrase lastMinute{
    L"On · Last minute", L"Attivo · Ultimo minuto",
    L"Ein · Letzte Minute", L"Activado · Último minuto",
    L"Activé · Dernière minute", L"Ativado · Último minuto"};
constexpr Phrase beforeTime{
    L"On · ", L"Attivo · Ancora ", L"Ein · Noch ",
    L"Activado · Fin en ", L"Activé · Encore ", L"Ativado · Fim em "};
constexpr Phrase afterTime{
    L" left", L"", L"", L"", L"", L""};
}  // namespace ui

void ReadSettings() {
    WindhawkUtils::StringSetting placement(Wh_GetStringSetting(L"placement"));
    WindhawkUtils::StringSetting duration(Wh_GetStringSetting(L"duration"));
    gridRequested = std::wcscmp(placement, L"grid") == 0;
    int n = _wtoi(duration);
    defaultMinutes = std::find(kChoices.begin() + 1, kChoices.end(), n) != kChoices.end() ? n : 0;
    animateIcon = Wh_GetIntSetting(L"animations") != 0;
}

void LogException(PCWSTR where) noexcept {
    Wh_Log(L"%s (HRESULT 0x%08X)", where, static_cast<unsigned>(winrt::to_hresult()));
}

// Windhawk storage is shared. Never read or overwrite another account's keys.
wchar_t kPosition[200] = L"AwakeGridIndex_";
wchar_t kPendingRender[200] = L"GridFirstRender_";
bool gridStorageReady{};

bool InitGridStorage() noexcept {
    alignas(TOKEN_USER) BYTE storage[sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE]{};
    DWORD used = 0;
    HANDLE token;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) return false;
    bool ok = GetTokenInformation(token, TokenUser, storage, sizeof(storage), &used) != FALSE;
    CloseHandle(token);
    if (!ok) return false;
    auto sid = reinterpret_cast<TOKEN_USER*>(storage)->User.Sid;
    if (!IsValidSid(sid)) return false;
    const DWORD length = GetLengthSid(sid);
    if (length > SECURITY_MAX_SID_SIZE) return false;
    constexpr wchar_t hex[] = L"0123456789ABCDEF";
    auto append = [&](auto& key, size_t i) {
        auto bytes = static_cast<const BYTE*>(sid);
        for (DWORD j = 0; j < length; ++j) {
            key[i++] = hex[bytes[j] >> 4];
            key[i++] = hex[bytes[j] & 15];
        }
        key[i] = 0;
    };
    static_assert(ARRAYSIZE(kPosition) >= 20 + 2 * SECURITY_MAX_SID_SIZE);
    static_assert(ARRAYSIZE(kPendingRender) >= 20 + 2 * SECURITY_MAX_SID_SIZE);
    append(kPosition, ARRAYSIZE(L"AwakeGridIndex_") - 1);
    append(kPendingRender, ARRAYSIZE(L"GridFirstRender_") - 1);
    gridStorageReady = true;
    return true;
}

// Version the window and message contract so an older local worker cannot
// receive an activation during a rolling update of the two processes.
constexpr wchar_t kAgentClass[] = L"Windhawk.ScreenAwake.Agent.2." WH_MOD_ID;
constexpr UINT kCommand = WM_APP + 174;
constexpr UINT kPolicy = WM_APP + 175;
constexpr WPARAM kProtocol = 0x51410102;
constexpr int kRead = -2;
constexpr WPARAM kToggle = kProtocol + 1;
enum class Status : unsigned {
    Normal, Expired, Locked, Suspended, Disconnected,
    Applying, Unavailable, Failed
};
bool IsChoice(int n) noexcept {
    return std::find(kChoices.begin(), kChoices.end(), n) != kChoices.end();
}
struct Snapshot {
    int mode = kAutomatic;
    ULONGLONG deadline = 0;
    Status status = Status::Normal;
    DWORD detail = 0;  // Windows error code on failure.
    bool active() const { return mode >= 0; }
    ULONGLONG remaining(ULONGLONG now) const { return deadline > now ? deadline - now : 0; }
};

// Both processes are x64. No pointers or shared memory cross process boundaries.
// 16-bit signature, 8-bit status, 8-bit mode + 1 and 32-bit milliseconds/detail.
constexpr uint64_t kSignature = 0x5341;
static_assert(sizeof(LRESULT) == sizeof(uint64_t));
LRESULT Pack(const Snapshot& s, ULONGLONG now) noexcept {
    const auto value = s.active() ? DWORD(s.remaining(now)) : s.detail;
    return LRESULT((kSignature << 48) | (uint64_t(s.status) << 40) |
                   (uint64_t(s.mode + 1) << 32) | value);
}
bool Decode(uint64_t raw, ULONGLONG now, Snapshot& result) noexcept {
    if ((raw >> 48) != kSignature) return false;
    const unsigned status = (raw >> 40) & 255;
    const int mode = int((raw >> 32) & 255) - 1;
    const DWORD value = DWORD(raw);
    if (!IsChoice(mode) || status > unsigned(Status::Failed)) return false;
    if (mode >= 0 && (status != 0 || value > 60000ULL * mode ||
                     (mode > 0 && !value))) return false;
    result = {mode, mode > 0 ? now + value : 0, Status(status),
              mode < 0 ? value : ERROR_SUCCESS};
    return true;
}

// The worker owns a separate, non-inheritable kernel object for each need.
// Releasing the display at lock never touches the system request. No plan,
// registry or recovery file to restore after process loss.
struct PowerRequests {
    HANDLE system{};
    HANDLE display{};

    static DWORD acquire(HANDLE& slot, POWER_REQUEST_TYPE kind) noexcept {
        if (slot) return ERROR_SUCCESS;
        REASON_CONTEXT reason{};
        reason.Version = POWER_REQUEST_CONTEXT_VERSION;
        reason.Flags = POWER_REQUEST_CONTEXT_SIMPLE_STRING;
        wchar_t label[] = L"Keep Awake in Quick Settings (Windhawk)";
        reason.Reason.SimpleReasonString = label;
        auto h = PowerCreateRequest(&reason);
        if (!h || h == INVALID_HANDLE_VALUE) {
            DWORD error = GetLastError();
            return error ? error : ERROR_GEN_FAILURE;
        }
        if (!PowerSetRequest(h, kind)) {
            DWORD error = GetLastError();
            if (!CloseHandle(h))
                Wh_Log(L"Closing rejected power request failed (%lu)", GetLastError());
            return error ? error : ERROR_GEN_FAILURE;
        }
        slot = h;
        return ERROR_SUCCESS;
    }

    static void release(HANDLE& slot, POWER_REQUEST_TYPE kind) noexcept {
        auto h = std::exchange(slot, nullptr);
        if (!h) return;
        // A sleep transition can already have cancelled a request. Always
        // close its handle, including on a failed clear.
        if (!PowerClearRequest(h, kind))
            Wh_Log(L"PowerClearRequest(%u) failed (%lu)", unsigned(kind), GetLastError());
        if (!CloseHandle(h))
            Wh_Log(L"Closing power request failed (%lu)", GetLastError());
    }

    void reset() noexcept {
        release(display, PowerRequestDisplayRequired);
        release(system, PowerRequestSystemRequired);
    }

    DWORD apply(bool needDisplay) noexcept {
        if (DWORD error = acquire(system, PowerRequestSystemRequired)) return error;
        if (!needDisplay) {
            release(display, PowerRequestDisplayRequired);
        } else if (DWORD error = acquire(display, PowerRequestDisplayRequired)) {
            reset();
            return error;
        }
        return ERROR_SUCCESS;
    }
};

bool explorer{};
HANDLE workerStop{}, workerThread{};

DWORD DesktopPid() noexcept {
    DWORD pid = 0;
    HWND desktop = GetShellWindow();
    if (!desktop) desktop = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (desktop) GetWindowThreadProcessId(desktop, &pid);
    return pid;
}

// WTS lock and unlock are distinct from a monitor going dark. Never use a
// display notification as a reason to cancel work running in the background.
struct Subscriptions {
    bool sessions{};
    DWORD ensure(HWND hwnd) noexcept {
        if (sessions) return ERROR_SUCCESS;
        if (WTSRegisterSessionNotification(hwnd, NOTIFY_FOR_THIS_SESSION)) {
            sessions = true;
            return ERROR_SUCCESS;
        }
        DWORD error = GetLastError();
        return error ? error : ERROR_GEN_FAILURE;
    }
    void close(HWND hwnd) noexcept {
        if (sessions) WTSUnRegisterSessionNotification(hwnd);
        sessions = false;
    }
} subscriptions;

void NotifyPanel() noexcept {
    if (!stopping) {
        if (HWND client = FindWindowW(kClass, nullptr))
            PostMessageW(client, kRefresh, 0, 0);
    }
}

struct PowerOwner {
    Snapshot state;
    PowerRequests requests;
    int command = kRead;
    bool toggle{}, locked{}, checking{}, busy{};
    // Keep commands in order even if a notification re-enters AgentProc.
    struct Request { int mode; bool flip; };
    std::array<Request, 7> queued{};
    size_t count{};
    bool enqueue(int mode, bool flip) noexcept {
        if (command == kRead) {
            command = mode;
            toggle = flip;
        } else {
            if (count == queued.size()) return false;
            queued[count++] = {mode, flip};
        }
        return true;
    }
    Status interruption = Status::Normal;
    void finish(Status reason, DWORD detail = 0) noexcept {
        requests.reset();
        state = {kAutomatic, 0, reason, detail};
    }

    void interrupted(Status reason) noexcept {
        // A disconnect or suspend always wins over a lock notification.
        if (interruption == Status::Normal || interruption == Status::Locked)
            interruption = reason;
        command = kRead;
        toggle = false;
        count = 0;
    }

    void lockChanged(bool value) noexcept {
        locked = value;
        checking = true;
        if (!locked) return;
        if (!keepOnLock.load()) {
            interrupted(Status::Locked);
        } else if (!state.active() && !busy) {
            // Drop unstarted sessions, but finish processing any stop or
            // duration changes already accepted for an active session.
            command = kRead;
            toggle = false;
            count = 0;
        }
    }

    bool apply(bool needDisplay) noexcept {
        DWORD error = requests.apply(needDisplay);
        if (error) {
            finish(Status::Failed, error);
            Wh_Log(L"Windows refused the power request (%lu)", error);
            return false;
        }
        return true;
    }

    void select(int minutes) noexcept {
        if (minutes == kAutomatic) { finish(Status::Normal); return; }
        // A queued timer edit can shorten an existing session on lock.
        // Never start a new one, or re-enable the display while locked.
        if (locked && !state.active()) return;
        if (!apply(!locked)) return;
        const auto now = GetTickCount64();
        state = {minutes, minutes ? now + 60000ULL * minutes : 0, Status::Normal, 0};
        Wh_Log(L"Power requests accepted on worker %lu (display %d)",
               GetCurrentThreadId(), requests.display != nullptr);
    }

    void run(HWND hwnd) noexcept {
        const auto now = GetTickCount64();
        const bool expired = state.mode > 0 && now >= state.deadline;
        if (busy || (!expired && !checking && command == kRead &&
                     interruption == Status::Normal)) return;
        busy = true;
        const auto reason = std::exchange(interruption, Status::Normal);
        const bool check = std::exchange(checking, false);
        bool notify = false;
        if (reason != Status::Normal) {
            command = kRead;
            toggle = false;
            count = 0;
            finish(reason);
            notify = true;
        } else {
            if (expired) { finish(Status::Expired); notify = true; }
            if (check && state.active()) {
                // Keep the original deadline. Unlock must not renew a timer.
                if (locked && !keepOnLock.load()) finish(Status::Locked);
                else apply(!locked);
                notify = true;
            }
            if (command != kRead) {
                int requested = command;
                if (toggle && state.active()) requested = kAutomatic;
                if (count) {
                    command = queued[0].mode;
                    toggle = queued[0].flip;
                    --count;
                    for (size_t i = 0; i < count; ++i) queued[i] = queued[i + 1];
                } else {
                    command = kRead;
                    toggle = false;
                }
                DWORD error = requested < 0 ? ERROR_SUCCESS : subscriptions.ensure(hwnd);
                if (error) finish(Status::Failed, error);
                else select(requested);
                notify = true;
            }
        }
        busy = false;
        if (notify) NotifyPanel();
    }

    DWORD waitTime(ULONGLONG now) const noexcept {
        if (command != kRead || checking || interruption != Status::Normal) return 0;
        if (!state.deadline) return INFINITE;
        return state.deadline > now ? DWORD(state.deadline - now) : 0;
    }
} owner;

LRESULT CALLBACK AgentProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case kCommand: {
            if ((wp != kProtocol && wp != kToggle) || stopping ||
                lp < kRead || lp > 240 || (lp != kRead && !IsChoice(int(lp))) ||
                (wp == kToggle && lp < 0)) return 0;
            const auto now = GetTickCount64();
            if (owner.locked && lp >= 0)
                return Pack({kAutomatic, 0, Status::Locked, 0}, now);
            if (lp != kRead && !owner.enqueue(int(lp), wp == kToggle))
                return Pack({kAutomatic, 0, Status::Failed, ERROR_BUSY}, now);
            if (owner.busy || owner.checking || owner.interruption != Status::Normal ||
                owner.command != kRead ||
                (owner.state.mode > 0 && now >= owner.state.deadline))
                return Pack({kAutomatic, 0, Status::Applying, 0}, now);
            return Pack(owner.state, now);
        }
        case kPolicy:
            owner.checking = true;
            return 0;
        case WM_WTSSESSION_CHANGE:
            switch (wp) {
                case WTS_SESSION_LOCK:
                    owner.lockChanged(true);
                    break;
                case WTS_SESSION_LOGOFF:
                case WTS_CONSOLE_DISCONNECT:
                case WTS_REMOTE_DISCONNECT:
                    owner.locked = true;
                    owner.interrupted(Status::Disconnected);
                    break;
                case WTS_SESSION_UNLOCK:
                case WTS_SESSION_LOGON:
                case WTS_CONSOLE_CONNECT:
                case WTS_REMOTE_CONNECT:
                    owner.lockChanged(false);
                    break;
            }
            return 0;
        case WM_POWERBROADCAST:
            if (wp == PBT_APMSUSPEND || wp == PBT_APMRESUMEAUTOMATIC ||
                wp == PBT_APMRESUMESUSPEND) {
                owner.interrupted(Status::Suspended);
            }
            return TRUE;
        case WM_ENDSESSION:
            if (wp) {
                owner.interrupted(Status::Disconnected);
                if (!owner.busy) owner.run(hwnd);
            }
            return 0;
        case WM_CLOSE:
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

DWORD WINAPI AgentThread(void*) {
    // At sign-in Windhawk may load before Explorer has created its desktop.
    // Only the desktop Explorer may host the session worker.
    DWORD shell;
    while (!(shell = DesktopPid())) {
        if (stopping || WaitForSingleObject(workerStop, 500) != WAIT_TIMEOUT) return 0;
    }
    if (shell != GetCurrentProcessId() || stopping) return 0;
    WNDCLASSW cls{};
    cls.hInstance = instance;
    cls.lpszClassName = kAgentClass;
    cls.lpfnWndProc = AgentProc;
    if (!RegisterClassW(&cls)) {
        Wh_Log(L"agent class failed (%lu)", GetLastError());
        return 1;
    }
    owner = {};
    HWND hwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                               kAgentClass, L"", WS_POPUP, 0,0,0,0,
                               nullptr, nullptr, instance, nullptr);
    if (hwnd) {
        agentWindow = hwnd;
        if (DWORD error = subscriptions.ensure(hwnd))
            Wh_Log(L"Session notifications pending (%lu)", error);
        for (;;) {
            if (stopping) break;
            owner.run(hwnd);
            DWORD rc = MsgWaitForMultipleObjectsEx(1, &workerStop, owner.waitTime(GetTickCount64()),
                                                  QS_ALLINPUT, MWMO_INPUTAVAILABLE);
            if (rc == WAIT_OBJECT_0 || rc == WAIT_FAILED || stopping) break;
            MSG message{};
            for (int i = 0; i < 32 && PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE); ++i) {
                if (message.message == WM_QUIT) { SetEvent(workerStop); break; }
                TranslateMessage(&message);
                DispatchMessageW(&message);
            }
        }
        agentWindow = nullptr;
        owner.busy = true;
        owner.finish(Status::Normal);
        subscriptions.close(hwnd);
        DestroyWindow(hwnd);
    } else {
        Wh_Log(L"agent window failed (%lu)", GetLastError());
    }
    UnregisterClassW(kAgentClass, instance);
    return 0;
}

BOOL StartAgent() noexcept {
    const DWORD shell = DesktopPid();
    if (shell && shell != GetCurrentProcessId()) return FALSE;
    workerStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!workerStop) return FALSE;
    workerThread = CreateThread(nullptr, 0, AgentThread, nullptr, 0, nullptr);
    if (!workerThread) {
        CloseHandle(workerStop);
        workerStop = nullptr;
        return FALSE;
    }
    return TRUE;
}
void StopAgent() noexcept {
    if (workerStop) SetEvent(workerStop);
    if (workerThread) {
        WaitForSingleObject(workerThread, INFINITE);
        CloseHandle(workerThread);
        workerThread = nullptr;
    }
    if (workerStop) { CloseHandle(workerStop); workerStop = nullptr; }
}

// Win+A owns no power settings. Asynchronous changes are confirmed by the worker.
struct Session : Snapshot {
    unsigned retries = 0;
    void contact(HWND hwnd, int command = kRead, bool toggle = false) noexcept {
        if (hwnd) KillTimer(hwnd, kMinute);
        const auto pid = DesktopPid();
        HWND agent = nullptr;
        while (pid && (agent = FindWindowExW(nullptr, agent, kAgentClass, nullptr))) {
            DWORD candidate = 0;
            GetWindowThreadProcessId(agent, &candidate);
            if (candidate == pid) break;
        }
        DWORD_PTR reply = 0;
        SetLastError(ERROR_SUCCESS);
        if (!agent || !SendMessageTimeoutW(agent, kCommand, toggle ? kToggle : kProtocol, command,
                SMTO_BLOCK | SMTO_ABORTIFHUNG | SMTO_ERRORONEXIT, 150, &reply) ||
                !Decode(reply, GetTickCount64(), *this)) {
            const auto code = GetLastError();
            static_cast<Snapshot&>(*this) = {kAutomatic,0,Status::Unavailable,code};
            Wh_Log(L"no acknowledgement from desktop Explorer (%lu)", code);
            // A timed-out command may have arrived. Re-read only, never replay.
            if (command != kRead) retries = 0;
            if (hwnd && retries < 4) {
                SetTimer(hwnd, kMinute, 500U << retries, nullptr);
                ++retries;
            }
            return;
        }
        retries = 0;
        if (hwnd && status == Status::Applying) {
            SetTimer(hwnd, kMinute, 250, nullptr);
        } else if (hwnd && active()) {
            // This timer only updates the label. The power worker owns expiry.
            const auto left = remaining(GetTickCount64());
            const auto delay = !mode ? 60000ULL : (left ? (left - 1) % 60000 + 1 : 1);
            SetTimer(hwnd, kMinute, UINT(delay), nullptr);
        }
    }
} session;

std::wstring DurationName(int n) {
    switch (n) {
        case kAutomatic: return ui::disable();
        case kUnlimited: return ui::unlimited();
        case 60: return ui::oneHour();
        case 120:
        case 240: return std::to_wstring(n / 60) + ui::hours();
        default: return std::to_wstring(n) + ui::minutes();
    }
}

std::wstring Subtitle(bool compact = false) {
    switch (session.status) {
        case Status::Applying: return ui::updating();
        case Status::Unavailable:
            return compact ? ui::unavailable() :
                   ui::explorerError();
        case Status::Failed:
            if (session.detail == ERROR_ACCESS_DENIED)
                return compact ? ui::denied() :
                       ui::windowsDenied();
            if (session.detail == ERROR_ACCESS_DISABLED_BY_POLICY)
                return compact ? ui::blocked() :
                       ui::policy();
            return std::wstring(ui::error()) + std::to_wstring(session.detail);
        case Status::Expired: return ui::expired();
        default: break;
    }
    if (session.mode == kAutomatic)
        return compact ? ui::off() :
            ui::automatic();
    if (session.mode == kUnlimited)
        return compact ? ui::on() :
            ui::noTimer();
    const auto min = (session.remaining(GetTickCount64()) + 59999) / 60000;
    if (min <= 1) return compact ? L"< 1 min" : ui::lastMinute();
    std::wstring time;
    if (min >= 60) time = std::to_wstring(min / 60) + L" h";
    if (min % 60) {
        if (!time.empty()) time += L" ";
        time += std::to_wstring(min % 60) + L" min";
    }
    if (compact) return time;
    return ui::beforeTime() + time + ui::afterTime();
}

constexpr wchar_t kActionName[] = L"WindhawkScreenAwake";
constexpr winrt::guid kModelId{L"ca79615d-bfba-58dc-8d55-741963985c48"};
constexpr winrt::guid kGroupId{L"b0323d75-b014-57b7-80c9-ba6793146b03"};
constexpr winrt::guid kPagerId{L"2d70156b-11b8-579a-9b32-d587c5ad0cec"};
constexpr winrt::guid kWeakSource{L"00000038-0000-0000-c000-000000000046"};
using ActionList = winrt::Windows::Foundation::Collections::IVector<IInspectable>;
using ChangeHandler = winrt::Windows::Foundation::TypedEventHandler<IInspectable, winrt::hstring>;

// Use the actual action provider as the backing object. The ControlCenter
// wrapper supplies the standard command, accessibility, styles and drag logic.
struct AwakeProvider : winrt::implements<AwakeProvider,
        winrt::Windows::Foundation::IStringable, AwakeQuickAction> {
    winrt::event<ChangeHandler> changed;
    std::atomic<bool> enabled{true}, active{}, unknown{};
    winrt::slim_mutex lock;
    winrt::hstring label;
    winrt::hstring ToString() const { return kActionName; }
    winrt::hstring GetRuntimeClassName() const override { return L"Windhawk.ScreenAwakeAction"; }

    static HRESULT string(PCWSTR text, HSTRING* result) noexcept {
        return WindowsCreateString(text, static_cast<UINT32>(std::wcslen(text)), result);
    }
    HRESULT STDMETHODCALLTYPE ActionType(INT32* v) noexcept override { *v = 0; return S_OK; }
    HRESULT STDMETHODCALLTYPE Id(HSTRING* v) noexcept override { return string(kActionName, v); }
    HRESULT STDMETHODCALLTYPE FriendlyName(HSTRING* v) noexcept override { return string(kActionName, v); }
    HRESULT STDMETHODCALLTYPE IsApplicable(bool* v) noexcept override { *v = true; return S_OK; }
    HRESULT STDMETHODCALLTYPE IsEnabled(bool* v) noexcept override { *v = enabled && !stopping; return S_OK; }
    HRESULT STDMETHODCALLTYPE Title(HSTRING* v) noexcept override {
        return string(ui::tile(), v);
    }
    HRESULT STDMETHODCALLTYPE StatusText(HSTRING* v) noexcept override {
        winrt::slim_lock_guard guard(lock);
        return string(label.c_str(), v);
    }
    HRESULT STDMETHODCALLTYPE Icon(HSTRING* v) noexcept override {
        return string(unknown ? L"\uE897" : active ? L"\uE706" : L"\uE708", v);
    }
    HRESULT STDMETHODCALLTYPE IsActive(bool* v) noexcept override { *v = active; return S_OK; }
    HRESULT STDMETHODCALLTYPE Attention(bool* v) noexcept override { *v = false; return S_OK; }
    HRESULT STDMETHODCALLTYPE Blinking(bool* v) noexcept override { *v = false; return S_OK; }
    HRESULT send(UINT msg) noexcept {
        auto hwnd = controller.load();
        if (stopping || !enabled || !hwnd) return S_OK;
        return PostMessageW(hwnd, msg, reinterpret_cast<WPARAM>(this), 0) ? S_OK : E_FAIL;
    }
    HRESULT STDMETHODCALLTYPE Invoke() noexcept override { return send(kInvoke); }
    HRESULT STDMETHODCALLTYPE SecondaryInvoke() noexcept override { return send(kMenu); }
    HRESULT STDMETHODCALLTYPE Subscribe(void* ptr, winrt::event_token* token) noexcept override try {
        ChangeHandler listener{nullptr};
        winrt::copy_from_abi(listener, ptr);
        *token = changed.add(listener);
        return S_OK;
    } catch (...) { return winrt::to_hresult(); }
    HRESULT STDMETHODCALLTYPE Unsubscribe(winrt::event_token token) noexcept override {
        changed.remove(token);
        return S_OK;
    }
    // The projected getters and XAML's ICustomPropertyProvider are distinct
    // paths. Both must expose the same confirmed state to the stock template.
    HRESULT STDMETHODCALLTYPE GetValue(HSTRING key, void** value) noexcept override try {
        *value = nullptr;
        std::wstring_view property{WindowsGetStringRawBuffer(key, nullptr)};
        IInspectable boxed{nullptr};
        if (property == L"QuickActionIsActive") boxed = winrt::box_value(active.load());
        else if (property == L"QuickActionIcon")
            boxed = winrt::box_value(winrt::hstring{unknown ? L"\uE897" : active ? L"\uE706" : L"\uE708"});
        else if (property == L"QuickActionTitle")
            boxed = winrt::box_value(winrt::hstring{ui::tile()});
        else if (property == L"QuickActionStatus") {
            winrt::hstring copy;
            { winrt::slim_lock_guard guard(lock); copy = label; }
            boxed = winrt::box_value(copy);
        } else if (property == L"IsEnabled") boxed = winrt::box_value(enabled && !stopping);
        else if (property == L"IsApplicable" || property == L"IsToggleable") boxed = winrt::box_value(true);
        else if (property == L"QuickActionIsAttentionRequired" || property == L"QuickActionIsBlinking")
            boxed = winrt::box_value(false);
        else if (property == L"ActionType") boxed = winrt::box_value(int32_t{0});
        else if (property == L"Id" || property == L"FriendlyName")
            boxed = winrt::box_value(winrt::hstring{kActionName});
        *value = winrt::detach_abi(boxed);
        return S_OK;
    } catch (...) { return winrt::to_hresult(); }
    HRESULT STDMETHODCALLTYPE SetValue(HSTRING, void*) noexcept override { return S_OK; }

    // A denied or timed-out change must also undo a native optimistic toggle.
    void update(bool confirm = false) {
        bool waiting = session.status == Status::Applying;
        bool unclear = session.status == Status::Unavailable;
        bool isOn = !unclear && session.active();
        bool onChanged = !waiting && active.exchange(isOn) != isOn;
        bool errorChanged = !waiting && unknown.exchange(unclear) != unclear;
        bool enabledChanged = enabled.exchange(!waiting) != !waiting;
        winrt::hstring text{Subtitle(true)};
        bool textChanged;
        {
            winrt::slim_lock_guard guard(lock);
            textChanged = label != text;
            label = std::move(text);
        }
        auto self = this->get_strong().as<IInspectable>();
        if (confirm || onChanged || enabledChanged || errorChanged) changed(self, L"QuickActionIsActive");
        if (confirm || onChanged || errorChanged) changed(self, L"QuickActionIcon");
        if (textChanged) changed(self, L"QuickActionStatus");
        if (enabledChanged) changed(self, L"IsEnabled");
    }
};

IInspectable Query(const IInspectable& object, winrt::guid const& id) noexcept {
    IInspectable result{nullptr};
    if (object) winrt::get_unknown(object)->QueryInterface(id, winrt::put_abi(result));
    return result;
}

// Only use a private interface after checking its exact IID. All these
// getters return an owned WinRT interface pointer.
IInspectable ObjectAt(const IInspectable& object, unsigned slot) {
    IInspectable result{nullptr};
    if (object) {
        auto raw = winrt::get_abi(object);
        using Fn = HRESULT (STDMETHODCALLTYPE*)(void*, void**);
        auto fn = (*reinterpret_cast<Fn**>(raw))[slot];
        winrt::check_hresult(fn(raw, winrt::put_abi(result)));
    }
    return result;
}

// QuickActionTemplateSelector fails fast if both the custom and default
// template keys are missing. C++ exception handlers cannot catch that failure.
// Only publish a complete model for the same toggle template that
// this instance of the paginated group already uses.
constexpr wchar_t kToggleTemplate[] = L"ToggleButtonPaginatedTemplate";
constexpr wchar_t kSplitTemplate[] = L"SplitTogglePaginatedTemplate";
constexpr wchar_t kToggleGroup[] = L"Toggles";

winrt::hstring ReadText(const IInspectable& object, unsigned slot) {
    auto raw = winrt::get_abi(object);
    using Getter = HRESULT (STDMETHODCALLTYPE*)(void*, void**);
    winrt::hstring result;
    winrt::check_hresult((*reinterpret_cast<Getter**>(raw))[slot](raw, winrt::put_abi(result)));
    return result;
}

void SetText(const IInspectable& object, unsigned slot, const winrt::hstring& value) {
    auto raw = winrt::get_abi(object);
    using Setter = HRESULT (STDMETHODCALLTYPE*)(void*, void*);
    winrt::check_hresult((*reinterpret_cast<Setter**>(raw))[slot](raw, winrt::get_abi(value)));
}

bool ConfigureTemplate(const IInspectable& model, const winrt::hstring& templateKey,
                       const winrt::hstring& groupName) {
    if ((templateKey != kToggleTemplate && templateKey != kSplitTemplate) ||
        groupName != kToggleGroup) return false;
    auto vm = Query(model, kModelId);
    if (!vm) return false;
    SetText(vm, 14, templateKey);  // put_CustomTemplateKey
    SetText(vm, 10, groupName);    // put_ContainingGroupName
    return ReadText(vm, 13) == templateKey && ReadText(vm, 9) == groupName;
}

// MSVC x64 passes the return buffer first and consumes both projected
// arguments by value. Windhawk resolves the function by its full signature.
using WrapFn = void* (__cdecl*)(void**, void**, void**);
WrapFn wrapAction;

IInspectable MakeModel(const winrt::com_ptr<AwakeProvider>& provider) {
    if (!wrapAction) return nullptr;
    winrt::com_ptr<::IUnknown> weakSource;
    if (FAILED(provider->QueryInterface(kWeakSource, weakSource.put_void()))) return nullptr;
    auto action = provider.as<AwakeQuickAction>();
    void* argument = action.detach();
    void* parent = nullptr;
    IInspectable model{nullptr};
    wrapAction(winrt::put_abi(model), &argument, &parent);
    auto vm = Query(model, kModelId);
    if (!vm || !model.try_as<AwakeQuickAction>()) return nullptr;
    auto raw = winrt::get_abi(vm);
    using Setter = HRESULT (STDMETHODCALLTYPE*)(void*, void*);
    auto setName = (*reinterpret_cast<Setter**>(raw))[7]; // put_FriendlyName
    winrt::hstring name{kActionName};
    auto hr = setName(raw, winrt::get_abi(name));
    if (FAILED(hr) && hr != RPC_E_WRONG_THREAD) winrt::check_hresult(hr);
    winrt::hstring actual;
    if (FAILED(model.as<AwakeQuickAction>()->FriendlyName(
            reinterpret_cast<HSTRING*>(winrt::put_abi(actual)))) || actual != name) return nullptr;
    return model;
}

// The two 48-DIP targets keep the native keyboard, touch and automation behavior.
// The labels are outside the colored tile, so a long countdown cannot stretch it.
constexpr wchar_t kMarkup[] = LR"XAML(
<Grid xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
      xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
      x:Name="WhScreenAwakeRow" Margin="24,2,24,14" MinHeight="48">
    <Grid.Resources>
        <ControlTemplate x:Key="Half" TargetType="ContentControl">
            <Grid Background="Transparent">
                <VisualStateManager.VisualStateGroups>
                    <VisualStateGroup x:Name="CommonStates">
                        <VisualState x:Name="Normal"/>
                        <VisualState x:Name="Checked"/>
                        <VisualState x:Name="PointerOver">
                            <VisualState.Setters>
                                <Setter Target="Paint.Opacity" Value="0.055"/>
                            </VisualState.Setters>
                        </VisualState>
                        <VisualState x:Name="CheckedPointerOver">
                            <VisualState.Setters>
                                <Setter Target="Paint.Opacity" Value="0.065"/>
                            </VisualState.Setters>
                        </VisualState>
                        <VisualState x:Name="PointerOverChecked">
                            <VisualState.Setters>
                                <Setter Target="Paint.Opacity" Value="0.065"/>
                            </VisualState.Setters>
                        </VisualState>
                        <VisualState x:Name="Pressed">
                            <VisualState.Setters>
                                <Setter Target="Paint.Opacity" Value="0.12"/>
                                <Setter Target="Glyph.Opacity" Value="0.74"/>
                            </VisualState.Setters>
                        </VisualState>
                        <VisualState x:Name="CheckedPressed">
                            <VisualState.Setters>
                                <Setter Target="Paint.Opacity" Value="0.12"/>
                                <Setter Target="Glyph.Opacity" Value="0.74"/>
                            </VisualState.Setters>
                        </VisualState>
                        <VisualState x:Name="PressedChecked">
                            <VisualState.Setters>
                                <Setter Target="Paint.Opacity" Value="0.12"/>
                                <Setter Target="Glyph.Opacity" Value="0.74"/>
                            </VisualState.Setters>
                        </VisualState>
                    </VisualStateGroup>
                </VisualStateManager.VisualStateGroups>
                <Border x:Name="Paint" Background="{TemplateBinding Foreground}"
                        CornerRadius="{TemplateBinding CornerRadius}" Opacity="0"/>
                <ContentPresenter x:Name="Glyph" Content="{TemplateBinding Content}"
                                  HorizontalAlignment="Center" VerticalAlignment="Center"/>
            </Grid>
        </ControlTemplate>
    </Grid.Resources>
    <Grid.ColumnDefinitions>
        <ColumnDefinition Width="96"/>
        <ColumnDefinition Width="*"/>
    </Grid.ColumnDefinitions>
    <Grid Height="48" VerticalAlignment="Center">
        <Grid.ColumnDefinitions>
            <ColumnDefinition Width="48"/>
            <ColumnDefinition Width="48"/>
        </Grid.ColumnDefinitions>
        <Border x:Name="Base" Grid.ColumnSpan="2" CornerRadius="5"
                BorderThickness="1" IsHitTestVisible="False"/>
        <Border x:Name="Active" Grid.ColumnSpan="2" CornerRadius="5"
                Opacity="0" IsHitTestVisible="False"/>
        <ToggleButton x:Name="Switch" Template="{StaticResource Half}" Width="48"
                      Height="48" MinWidth="0" Padding="0" CornerRadius="5,0,0,5"
                      UseSystemFocusVisuals="True">
            <Grid Width="24" Height="24">
                <FontIcon x:Name="Moon" FontFamily="Segoe Fluent Icons" FontSize="16"
                          Glyph="&#xE708;" RenderTransformOrigin="0.5,0.5"
                          IsTextScaleFactorEnabled="False">
                    <FontIcon.RenderTransform><CompositeTransform/></FontIcon.RenderTransform>
                </FontIcon>
                <FontIcon x:Name="Sun" FontFamily="Segoe Fluent Icons" FontSize="16"
                          Glyph="&#xE706;" Opacity="0" RenderTransformOrigin="0.5,0.5"
                          IsTextScaleFactorEnabled="False">
                    <FontIcon.RenderTransform><CompositeTransform/></FontIcon.RenderTransform>
                </FontIcon>
            </Grid>
        </ToggleButton>
        <Button x:Name="Arrow" Grid.Column="1" Width="48" Height="48"
                MinWidth="0" Padding="0" Template="{StaticResource Half}"
                CornerRadius="0,5,5,0" UseSystemFocusVisuals="True">
            <FontIcon x:Name="Chevron" FontFamily="Segoe Fluent Icons" FontSize="12"
                      Glyph="&#xE76C;" IsTextScaleFactorEnabled="False"/>
        </Button>
        <Border x:Name="Divider" Grid.Column="1" Width="1" Margin="0,1,0,1"
                HorizontalAlignment="Left" IsHitTestVisible="False"/>
    </Grid>
    <StackPanel x:Name="Labels" Grid.Column="1" Margin="14,0,0,0"
                VerticalAlignment="Center" Background="Transparent">
        <TextBlock x:Name="Title" FontSize="14" TextTrimming="CharacterEllipsis"/>
        <TextBlock x:Name="Status" FontSize="12" Margin="0,1,0,0"
                   TextTrimming="CharacterEllipsis"/>
    </StackPanel>
</Grid>)XAML";

template <class T>
T Find(c::Grid const& root, PCWSTR name) {
    auto item = root.FindName(name);
    if (!item) throw winrt::hresult_error(E_FAIL, winrt::hstring{name});
    return item.as<T>();
}

media::SolidColorBrush Brush(Color value) {
    return media::SolidColorBrush(value);
}

Color SysColor(int index) {
    COLORREF col = GetSysColor(index);
    return {255, GetRValue(col), GetGValue(col), GetBValue(col)};
}

bool ContrastMode() {
    HIGHCONTRASTW hc{};
    hc.cbSize = sizeof(hc);
    return SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0) &&
           (hc.dwFlags & HCF_HIGHCONTRASTON);
}

bool AnimationsAllowed() {
    BOOL enabled = FALSE;
    return animateIcon.load() &&
           SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &enabled, 0) && enabled &&
           !ContrastMode();
}

// The standard paginated button owns its pointer, keyboard, touch, drag,
// focus and checked states. AnimatedIcon selects one segment of our vector
// timeline using those states. No pointer hooks, replacement XAML or timers.
namespace glyph {
namespace wf = winrt::Windows::Foundation;
namespace mux = winrt::Microsoft::UI::Xaml::Controls;
namespace comp = winrt::Windows::UI::Composition;
using wf::Numerics::float2;
using wf::Numerics::float3;
using MarkerMap = wf::Collections::IMapView<winrt::hstring, double>;
using GeometrySource = winrt::Windows::Graphics::IGeometrySource2D;

struct PathSource : winrt::implements<PathSource, GeometrySource, AwakeGeometryInterop> {
    winrt::com_ptr<ID2D1Geometry> geometry;
    HRESULT STDMETHODCALLTYPE GetGeometry(ID2D1Geometry** out) noexcept override {
        geometry.copy_to(out);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE TryGetGeometryUsingFactory(ID2D1Factory*, ID2D1Geometry** out) noexcept override {
        *out = nullptr;
        return E_NOTIMPL;
    }
};

// Both outlines have the same topology. Four cubic segments form the
// outer arc. The last two unfold from the inner crescent to a full circle.
comp::CompositionPath Outline(ID2D1Factory* factory, bool sun) {
    winrt::com_ptr<ID2D1PathGeometry> path;
    winrt::check_hresult(factory->CreatePathGeometry(path.put()));
    winrt::com_ptr<ID2D1GeometrySink> sink;
    winrt::check_hresult(path->Open(sink.put()));
    constexpr float pi = 3.14159265359f;
    const float r = sun ? 3.42f : 6.32f;
    const float angle = pi / 12;
    auto point = [](float cx, float cy, float radius, float a) {
        return D2D1_POINT_2F{cx + radius * std::cos(a), cy + radius * std::sin(a)};
    };
    auto arc = [&](float cx, float cy, float radius, float a, float step, int count) {
        float handle = (4.f / 3.f) * radius * std::tan(step * .25f);
        for (int i = 0; i < count; ++i) {
            float b = a + step;
            auto p = point(cx, cy, radius, a), q = point(cx, cy, radius, b);
            D2D1_BEZIER_SEGMENT segment{
                {p.x - handle * std::sin(a), p.y + handle * std::cos(a)},
                {q.x + handle * std::sin(b), q.y - handle * std::cos(b)}, q};
            sink->AddBezier(&segment);
            a = b;
        }
    };
    sink->BeginFigure(point(8, 8, r, angle), D2D1_FIGURE_BEGIN_HOLLOW);
    arc(8, 8, r, angle, pi / 3, 4);
    if (sun) {
        arc(8, 8, r, angle + 4 * pi / 3, pi / 3, 2);
    } else {
        const float cx = 11.35f, cy = 4.65f;
        auto tip = point(8, 8, r, angle);
        float start = std::atan2(tip.y - cy, tip.x - cx);
        float end = 1.5f * pi - start;
        arc(cx, cy, std::hypot(tip.x - cx, tip.y - cy), end, (start - end) / 2, 2);
    }
    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
    winrt::check_hresult(sink->Close());
    auto src = winrt::make_self<PathSource>();
    src->geometry = path.as<ID2D1Geometry>();
    return comp::CompositionPath(src.as<GeometrySource>());
}

// A concave four-point glint fits inside the hollow side of the moon.
comp::CompositionPath Glint(ID2D1Factory* factory) {
    winrt::com_ptr<ID2D1PathGeometry> path;
    winrt::check_hresult(factory->CreatePathGeometry(path.put()));
    winrt::com_ptr<ID2D1GeometrySink> sink;
    winrt::check_hresult(path->Open(sink.put()));
    sink->BeginFigure({11.50f,1.87f},D2D1_FIGURE_BEGIN_FILLED);
    const D2D1_BEZIER_SEGMENT arcs[] = {
        {{11.82f,3.54f}, {12.06f,3.88f}, {13.52f,4.20f}},
        {{12.06f,4.52f}, {11.82f,4.86f}, {11.50f,6.53f}},
        {{11.18f,4.86f}, {10.94f,4.52f}, { 9.48f,4.20f}},
        {{10.94f,3.88f}, {11.18f,3.54f}, {11.50f,1.87f}},
    };
    sink->AddBeziers(arcs,ARRAYSIZE(arcs));
    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
    winrt::check_hresult(sink->Close());
    auto src = winrt::make_self<PathSource>();
    src->geometry = path.as<ID2D1Geometry>();
    return comp::CompositionPath(src.as<GeometrySource>());
}

struct Pose {
    PCWSTR name;
    bool on;
    int interaction; // 0 rest, 1 hover, 2 pressed
    float scale, tilt, rays;
};
constexpr Pose poses[] = {
    {L"NormalOff",      false,0,1.00f, 0,0},
    {L"PointerOverOff", false,1,1.04f,-9,0},
    {L"PressedOff",     false,2,0.89f, 3,0},
    {L"NormalOn",        true,0,1.00f, 0,1},
    {L"PointerOverOn",   true,1,1.02f,12,1},
    {L"PressedOn",       true,2,0.89f, 5,.88f},
};

struct Segment {
    unsigned from, to;
    int begin, end;
};
struct Track {
    std::array<Segment, 30> parts{};
    int frames{};
    constexpr Track() {
        int n = 0;
        for (unsigned a = 0; a < 6; ++a) {
            for (unsigned b = 0; b < 6; ++b) {
                if (a == b) continue;
                // At 60 fps the shell uses 9 frames on hover, 19 on
                // release and 29 for a change from the resting state.
                const bool toggle = poses[a].on != poses[b].on;
                const int duration = toggle ? (poses[a].interaction == 2 ? 19 : 29) : 9;
                parts[n++] = {a, b, frames, frames + duration};
                frames += duration + 1;
            }
        }
    }
    float at(int frame) const { return float(frame) / float(frames); }
    wf::TimeSpan duration() const { return wf::TimeSpan{frames * 10000000LL / 60}; }
    MarkerMap markers() const {
        auto map = winrt::single_threaded_map<winrt::hstring, double>();
        for (auto s : parts) {
            auto a = poses[s.from].name;
            winrt::hstring prefix{std::wstring(a) + L"To" + poses[s.to].name};
            map.Insert(prefix + L"_Start", at(s.begin));
            map.Insert(prefix + L"_End", at(s.end));
            if (!map.HasKey(a)) map.Insert(a, at(s.begin));
        }
        return map.GetView();
    }
};
constexpr Track track{};

struct Visual : winrt::implements<Visual, mux::IAnimatedVisual, wf::IClosable> {
    comp::ContainerVisual root{nullptr};
    comp::AnimationController clock{nullptr};

    comp::Visual RootVisual() const { return root; }
    float2 Size() const { return {16,16}; }
    wf::TimeSpan Duration() const { return track.duration(); }
    void Close() noexcept {
        try {
            if (clock) clock.StopAnimation(L"Progress");
            if (root) root.Children().RemoveAll();
        } catch (...) {}
        clock = nullptr;
        root = nullptr;
    }
    void build(const comp::Compositor& compositor, const comp::CompositionColorBrush& brush) {
        root = compositor.CreateContainerVisual();
        root.Size({16,16});
        root.Properties().InsertScalar(L"Progress",0);
        auto layer = compositor.CreateContainerVisual();
        layer.Size({16,16});
        layer.CenterPoint({8,8,0});
        root.Children().InsertAtTop(layer);

        auto makeLayer = [&]() {
            auto visual = compositor.CreateShapeVisual();
            visual.Size({16,16});
            visual.CenterPoint({8,8,0});
            layer.Children().InsertAtTop(visual);
            return visual;
        };
        auto body = makeLayer(), rays = makeLayer(), star = makeLayer();
        auto stroke = [&](const comp::ShapeVisual& visual, const comp::CompositionGeometry& geometry, float width) {
            auto shape = compositor.CreateSpriteShape(geometry);
            shape.StrokeBrush(brush);
            shape.StrokeThickness(width);
            shape.StrokeStartCap(comp::CompositionStrokeCap::Round);
            shape.StrokeEndCap(comp::CompositionStrokeCap::Round);
            shape.StrokeLineJoin(comp::CompositionStrokeLineJoin::Round);
            visual.Shapes().Append(shape);
        };
        winrt::com_ptr<ID2D1Factory> factory;
        winrt::check_hresult(D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED,
            __uuidof(ID2D1Factory), nullptr, factory.put_void()));
        auto moon = Outline(factory.get(), false), sun = Outline(factory.get(), true);
        auto contour = compositor.CreatePathGeometry(moon);
        stroke(body, contour, 1.06f);
        auto line = [&](const comp::ShapeVisual& target, float2 start, float2 end, float width) {
            auto g = compositor.CreateLineGeometry();
            g.Start(start);
            g.End(end);
            stroke(target, g, width);
        };
        for (int i = 0; i < 8; ++i) {
            const float a = i * .7853981634f;
            float dx = std::cos(a), dy = std::sin(a);
            line(rays, {8 + 5.57f*dx, 8 + 5.57f*dy}, {8 + 7.21f*dx, 8 + 7.21f*dy}, 1.04f);
        }
        auto sparkle = compositor.CreateSpriteShape(compositor.CreatePathGeometry(Glint(factory.get())));
        sparkle.FillBrush(brush);
        star.Shapes().Append(sparkle);
        star.CenterPoint({11.5f,4.2f,0});
        rays.Opacity(0);
        star.Opacity(0);
        auto scale = compositor.CreateVector3KeyFrameAnimation();
        auto tilt = compositor.CreateScalarKeyFrameAnimation();
        auto shape = compositor.CreatePathKeyFrameAnimation();
        auto rayAlpha = compositor.CreateScalarKeyFrameAnimation();
        auto rayScale = compositor.CreateVector3KeyFrameAnimation();
        auto spin = compositor.CreateScalarKeyFrameAnimation();
        auto glint = compositor.CreateScalarKeyFrameAnimation();
        auto glintTurn = compositor.CreateScalarKeyFrameAnimation();
        auto glintScale = compositor.CreateVector3KeyFrameAnimation();
        auto ease = compositor.CreateCubicBezierEasingFunction({.20f,0},{.10f,1});
        auto soften = compositor.CreateCubicBezierEasingFunction({.34f,0},{.19f,1});
        auto unit = [](float k) -> float3 { return {k,k,1}; };
        constexpr float degrees = .01745329252f;
        for (auto part : track.parts) {
            auto a = poses[part.from], b = poses[part.to];
            float t = track.at(part.begin), end = track.at(part.end);
            auto at = [&](float k){ return t + k * (end - t); };
            auto key = [&](float time, const Pose& pose) {
                bool sparkle = !pose.on && pose.interaction == 1;
                scale.InsertKeyFrame(time,unit(pose.scale),ease);
                tilt.InsertKeyFrame(time,pose.tilt*degrees,ease);
                shape.InsertKeyFrame(time,pose.on ? sun : moon,soften);
                rayAlpha.InsertKeyFrame(time,pose.on ? 1.f : 0.f,ease);
                rayScale.InsertKeyFrame(time,unit(pose.on ? pose.rays : .54f),ease);
                spin.InsertKeyFrame(time,pose.on ? 0.f : -36*degrees,soften);
                glint.InsertKeyFrame(time,sparkle ? 1.f : 0.f,ease);
                glintTurn.InsertKeyFrame(time,(sparkle ? 9.f : -25.f)*degrees,soften);
                glintScale.InsertKeyFrame(time,unit(sparkle ? 1.f : .25f),soften);
            };
            key(t,a);
            if (a.on != b.on) {
                // Fold the crescent into the solar disc before the rays fan out.
                float sign = b.on ? 1.f : -1.f;
                tilt.InsertKeyFrame(at(.35f),sign*15*degrees,soften);
                scale.InsertKeyFrame(at(.38f),unit(.92f),ease);
                if (b.interaction != 2) scale.InsertKeyFrame(at(.76f),unit(1.045f),ease);
                if (b.on) {
                    glint.InsertKeyFrame(at(.20f),0,ease);
                    rayAlpha.InsertKeyFrame(at(.29f),0,ease);
                    rayScale.InsertKeyFrame(at(.29f),unit(.59f),soften);
                    rayAlpha.InsertKeyFrame(at(.72f),1,ease);
                    shape.InsertKeyFrame(at(.78f),sun,soften);
                } else {
                    rayAlpha.InsertKeyFrame(at(.48f),0,ease);
                    rayScale.InsertKeyFrame(at(.52f),unit(.55f),soften);
                    shape.InsertKeyFrame(at(.12f),sun,ease);
                    glint.InsertKeyFrame(at(.67f),0,ease);
                }
            }
            key(end,b);
        }
        // WinUI drives just one progress value. All curves are evaluated
        // together by the compositor, including reversals and cancellations.
        clock = compositor.CreateAnimationController();
        clock.Pause();
        auto play = [&](const comp::CompositionObject& target, PCWSTR prop,
                        const comp::KeyFrameAnimation& timeline) {
            timeline.Duration(Duration());
            target.StartAnimation(prop,timeline,clock);
        };
        play(layer,L"Scale",scale);
        play(layer,L"RotationAngle",tilt);
        play(contour,L"Path",shape);
        play(rays,L"Opacity",rayAlpha);
        play(rays,L"Scale",rayScale);
        play(rays,L"RotationAngle",spin);
        play(star,L"Opacity",glint);
        play(star,L"Scale",glintScale);
        play(star,L"RotationAngle",glintTurn);
        auto link = compositor.CreateExpressionAnimation(L"timeline.Progress");
        link.SetReferenceParameter(L"timeline",root.Properties());
        clock.StartAnimation(L"Progress",link);
    }
};

struct Source : winrt::implements<Source, mux::IAnimatedVisualSource, mux::IAnimatedVisualSource2> {
    MarkerMap states{track.markers()};
    Color foreground{255,24,24,24};
    comp::CompositionColorBrush ink{nullptr};
    MarkerMap Markers() const { return states; }
    void SetColorProperty(winrt::hstring const& property, Color color) noexcept {
        if (property != L"Foreground") return;
        foreground = color;
        try { if (ink) ink.Color(color); } catch (...) { ink = nullptr; }
    }
    mux::IAnimatedVisual TryCreateAnimatedVisual(const comp::Compositor& compositor,
                                               IInspectable& diagnostics) noexcept {
        diagnostics = nullptr;
        try {
            if (!ink || ink.Compositor() != compositor)
                ink = compositor.CreateColorBrush(foreground);
            auto visual = winrt::make_self<Visual>();
            visual->build(compositor, ink);
            return visual.as<mux::IAnimatedVisual>();
        } catch (...) {
            return nullptr; // AnimatedIcon uses the original FontIconSource.
        }
    }
};
} // namespace glyph

// The separate row uses a short XAML storyboard.
void Tween(anim::Storyboard const& timeline, x::DependencyObject const& target,
           PCWSTR property, double from, double to, int ms) {
    if (std::abs(to - from) < 0.0001) return;
    anim::DoubleAnimation a;
    a.From(winrt::box_value(from).as<winrt::Windows::Foundation::IReference<double>>());
    a.To(winrt::box_value(to).as<winrt::Windows::Foundation::IReference<double>>());
    x::Duration d{};
    d.Type = x::DurationType::TimeSpan;
    d.TimeSpan = winrt::Windows::Foundation::TimeSpan{static_cast<int64_t>(ms) * 10000};
    a.Duration(d);
    anim::CubicEase ease;
    ease.EasingMode(anim::EasingMode::EaseOut);
    a.EasingFunction(ease);
    a.FillBehavior(anim::FillBehavior::Stop);
    anim::Storyboard::SetTarget(a, target);
    anim::Storyboard::SetTargetProperty(a, property);
    timeline.Children().Append(a);
}

x::FrameworkElement Descendant(x::DependencyObject const& node, PCWSTR name,
                                int depth) {
    if (!node || depth < 0) return nullptr;
    if (auto fe = node.try_as<x::FrameworkElement>()) {
        if (fe.Name() == name) return fe;
    }
    for (int i = 0, n = media::VisualTreeHelper::GetChildrenCount(node); i < n; ++i) {
        auto child = media::VisualTreeHelper::GetChild(node, i);
        if (auto hit = Descendant(child, name, depth - 1)) return hit;
    }
    return nullptr;
}

struct Moved {
    x::FrameworkElement element;
    int row, span, newRow, newSpan;
};

struct Panel {
    c::Grid host{nullptr}, row{nullptr};
    c::RowDefinition slot{nullptr};
    std::vector<Moved> moved;
    c::Border base{nullptr}, active{nullptr}, divider{nullptr};
    p::ToggleButton toggle{nullptr};
    c::Button arrow{nullptr};
    c::FontIcon moon{nullptr}, sun{nullptr}, chevron{nullptr};
    c::StackPanel labels{nullptr};
    c::TextBlock title{nullptr}, status{nullptr};
    c::MenuFlyout menu{nullptr};
    std::vector<c::ToggleMenuFlyoutItem> options;
    anim::Storyboard motion{nullptr};
    int lastState = -1;
    bool animateOnCommit = false;
    bool requestedGrid = false;
    bool dragging{}, orderPosted{};
    c::GridView tiles{nullptr};
    ActionList displayed{nullptr}, userOrder{nullptr};
    winrt::com_ptr<AwakeProvider> provider;
    IInspectable model{nullptr};
    c::ListViewBase::DragItemsStarting_revoker dragStart;
    c::ListViewBase::DragItemsCompleted_revoker dragEnd;
    c::MenuFlyoutItem::Click_revoker settingsClick;
    using Changes = winrt::Windows::Foundation::Collections::IObservableVector<IInspectable>;
    Changes::VectorChanged_revoker orderChange;
    using ContextHandler = winrt::Windows::Foundation::TypedEventHandler<
        x::UIElement, x::Input::ContextRequestedEventArgs>;
    IInspectable context{nullptr};
    x::UIElement::ContextRequested_revoker simpleContext;
    bool checkingRender{}, renderDelayPassed{};
    x::FrameworkElement::LayoutUpdated_revoker renderLayout;
    c::ListViewBase::ContainerContentChanging_revoker containerChanged;
    std::vector<winrt::weak_ref<x::FrameworkElement>> ownedContainers;
    void rememberContainer(x::DependencyObject const& value) noexcept;
    void unlinkContainer(x::FrameworkElement const& item) noexcept;
    void checkRender(bool timerElapsed = false) noexcept;
    void finishRenderCheck() noexcept;
    glyph::mux::IAnimatedVisualSource2 iconSource{nullptr};
    glyph::mux::AnimatedIcon rowIcon{nullptr};
    glyph::mux::IAnimatedIconStatics rowStates{nullptr};
    glyph::mux::FontIconSource rowFallback{nullptr};
    std::optional<int64_t> overToken, pressedToken;
    void removeRowIcon() noexcept;
    void refreshRowState() noexcept;
    void syncRowIcon(bool known) noexcept;
    void syncGlyph() noexcept;
    void buildMenu();
    bool insertAction(x::FrameworkElement const& toggles);
    // The grid owns both parts of the split control. Only replace the
    // secondary command on the arrow belonging to this specific item.
    x::Input::ICommand timerCommand{nullptr}, previousCommand{nullptr};
    x::FrameworkElement splitButton{nullptr};
    IInspectable savedTip{nullptr}, timerTip{nullptr};
    winrt::hstring savedName;
    x::FrameworkElement::LayoutUpdated_revoker arrowLayout;
    x::FrameworkElement::Loaded_revoker arrowLoaded;
    x::FrameworkElement::Unloaded_revoker arrowUnloaded;
    x::FrameworkElement::DataContextChanged_revoker arrowContext;
    bool bindingArrow{};
    void bindArrow() noexcept;
    void releaseArrow() noexcept;
    void waitForArrow() noexcept;
    void showMenu();
    void observe();
    void saveIndex() noexcept;
    bool present() const;
    void removeAction() noexcept;

    p::ButtonBase::Click_revoker click;
    x::UIElement::Tapped_revoker labelTap;
    x::FrameworkElement::ActualThemeChanged_revoker theme;
    std::vector<c::MenuFlyoutItem::Click_revoker> optionClicks;

    void paint(bool on) {
        const bool dark = row.ActualTheme() == x::ElementTheme::Dark;
        const bool high = ContrastMode();
        constexpr Color black{255,0,0,0}, white{255,255,255,255};
        Color accent = dark ? Color{255,76,194,255} : Color{255,0,95,184};
        try {
            vm::UISettings settings;
            accent = settings.GetColorValue(dark ? vm::UIColorType::AccentLight2
                                                  : vm::UIColorType::AccentDark1);
        } catch (...) {}
        if (high) accent = SysColor(COLOR_HIGHLIGHT);
        auto lin = [](double n) {
            n /= 255;
            return n <= 0.04045 ? n / 12.92 : std::pow((n + 0.055) / 1.055, 2.4);
        };
        double y = 0.2126*lin(accent.R) + 0.7152*lin(accent.G) + 0.0722*lin(accent.B);
        Color ink = high ? SysColor(COLOR_WINDOWTEXT) : (dark ? white : black);
        Color strong = high ? SysColor(COLOR_HIGHLIGHTTEXT) : (y > 0.179 ? black : white);
        Color surface = high ? SysColor(COLOR_WINDOW) :
                        (dark ? Color{16,255,255,255} : Color{185,255,255,255});
        Color edge = high ? ink : (dark ? Color{25,255,255,255} : Color{27,0,0,0});
        Color line = on ? strong : ink;
        if (!high) line.A = on ? 26 : 20;
        base.Background(Brush(surface));
        base.BorderBrush(Brush(edge));
        active.Background(Brush(accent));
        divider.Background(Brush(line));
        title.Foreground(Brush(ink));
        status.Foreground(Brush(ink));
        status.Opacity(high ? 1 : .73);
        moon.Foreground(Brush(ink));
        sun.Foreground(Brush(strong));
        auto targetInk = Brush(on ? strong : ink);
        chevron.Foreground(targetInk);
        toggle.Foreground(targetInk);
        arrow.Foreground(targetInk);
    }

    void updateIcon(bool on, bool animate) {
        // Read the in-flight values before replacing a running transition.
        double start = std::clamp(active.Opacity(), 0.0, 1.0);
        auto sunTx = sun.RenderTransform().as<media::CompositeTransform>();
        auto moonTx = moon.RenderTransform().as<media::CompositeTransform>();
        double oldSun = sun.Opacity(), oldMoon = moon.Opacity();
        double oldAngle = sunTx.Rotation(), oldRise = sunTx.TranslateY();
        double oldTilt = moonTx.Rotation(), oldDrop = moonTx.TranslateY();
        if (motion) { motion.Stop(); motion = nullptr; }
        double t = on ? 1.0 : 0.0;
        active.Opacity(t);
        sun.Opacity(t);
        moon.Opacity(1 - t);
        sunTx.Rotation(-45 * (1 - t));
        sunTx.TranslateY(6 * (1 - t));
        moonTx.Rotation(25 * t);
        moonTx.TranslateY(6 * t);
        if (!animate || !AnimationsAllowed()) return;
        try {
            motion = anim::Storyboard();
            Tween(motion, active, L"Opacity", start, t, 155);
            Tween(motion, sun, L"Opacity", oldSun, t, 145);
            Tween(motion, moon, L"Opacity", oldMoon, 1 - t, 145);
            Tween(motion, sunTx, L"Rotation", oldAngle, -45 * (1 - t), 235);
            Tween(motion, sunTx, L"TranslateY", oldRise, 6 * (1 - t), 190);
            Tween(motion, moonTx, L"Rotation", oldTilt, 25 * t, 200);
            Tween(motion, moonTx, L"TranslateY", oldDrop, 6 * t, 190);
            motion.Begin();
        } catch (...) {
            LogException(L"Using static icons");
            motion = nullptr;
        }
    }

    void sync(bool animate) {
        if (provider) {
            provider->update(animate);
            syncGlyph();
            for (size_t i = 0; i < options.size(); ++i)
                options[i].IsChecked(!provider->unknown && kChoices[i] == session.mode);
            return;
        }
        if (session.status == Status::Applying) {
            // The ToggleButton checks itself before Click. Keep the last
            // confirmed state until the worker has both requests.
            auto previous = lastState == 1;
            auto checked = toggle.IsChecked();
            if (!checked || checked.Value() != previous)
                toggle.IsChecked(winrt::box_value(previous).as<winrt::Windows::Foundation::IReference<bool>>());
            animateOnCommit = animateOnCommit || animate;
            const auto text = Subtitle();
            status.Text(text);
            AP::SetItemStatus(toggle, text);
            return;
        }
        animate = animate || animateOnCommit;
        animateOnCommit = false;
        const bool known = session.status != Status::Unavailable;
        const bool on = session.active();
        auto checked = toggle.IsChecked();
        if (!known) toggle.IsChecked(nullptr);
        else if (!checked || checked.Value() != on)
            toggle.IsChecked(winrt::box_value(on).as<winrt::Windows::Foundation::IReference<bool>>());
        for (size_t i = 0; i < options.size(); ++i)
            options[i].IsChecked(known && kChoices[i] == session.mode);
        std::wstring text = Subtitle();
        status.Text(text);
        AP::SetItemStatus(toggle, text);
        AP::SetName(toggle, on ? ui::disable() : ui::enable());
        c::ToolTipService::SetToolTip(status, winrt::box_value(winrt::hstring(text)));
        toggle.Opacity(known ? 1.0 : 0.55);
        c::ToolTipService::SetToolTip(toggle, winrt::box_value(!known ?
            ui::unknown() : on ? ui::disable() : ui::enable()));
        paint(on);
        const int nextState = known ? int(on) : -2;
        if (lastState != nextState) {
            updateIcon(on, known && animate && lastState >= 0);
            moon.Glyph(known ? L"\uE708" : L"\uE897");
            lastState = nextState;
        }
        syncRowIcon(known);
    }

    void build();
    void buildSimple();
    void remove() noexcept;
};

[[clang::no_destroy]] std::unique_ptr<Panel> panel;

// Use the very same WinUI 2 animation in the optional row. Borrow the
// shell's loaded XAML runtime; never load another XAML version into it.
template<class T>
T RowFactory(PCWSTR name) {
    auto module = GetModuleHandleW(L"Microsoft.UI.Xaml.dll");
    if (!module) return nullptr;
    using FactoryFn = HRESULT (WINAPI*)(void*,void**);
    auto factory = reinterpret_cast<FactoryFn>(GetProcAddress(module, "DllGetActivationFactory"));
    winrt::Windows::Foundation::IActivationFactory activation{nullptr};
    winrt::hstring cls{name};
    if (!factory || FAILED(factory(winrt::get_abi(cls),winrt::put_abi(activation)))) return nullptr;
    return activation.try_as<T>();
}

void Panel::removeRowIcon() noexcept {
    if (!rowIcon && !overToken && !pressedToken) return;
    try {
        if (overToken) toggle.UnregisterPropertyChangedCallback(
            p::ButtonBase::IsPointerOverProperty(), *overToken);
    } catch (...) {}
    try {
        if (pressedToken) toggle.UnregisterPropertyChangedCallback(
            p::ButtonBase::IsPressedProperty(), *pressedToken);
    } catch (...) {}
    overToken.reset();
    pressedToken.reset();
    try {
        auto icons = toggle.Content().try_as<c::Grid>();
        uint32_t i{};
        if (icons && rowIcon && icons.Children().IndexOf(rowIcon,i))
            icons.Children().RemoveAt(i);
        if (rowIcon) rowIcon.Source(nullptr);
    } catch (...) {}
    rowIcon = nullptr;
    rowStates = nullptr;
    rowFallback = nullptr;
    try {
        moon.Visibility(x::Visibility::Visible);
        sun.Visibility(x::Visibility::Visible);
    } catch (...) {}
}

void Panel::refreshRowState() noexcept {
    if (!rowIcon || !rowStates || stopping) return;
    try {
        unsigned index = lastState == 1 ? 3 : 0;
        if (toggle.IsPressed()) index += 2;
        else if (toggle.IsPointerOver()) index += 1;
        auto state = glyph::poses[index].name;
        if (rowStates.GetState(rowIcon) != state) rowStates.SetState(rowIcon,state);
    } catch (...) { removeRowIcon(); }
}

void Panel::syncRowIcon(bool known) noexcept {
    if (!known || !AnimationsAllowed() || stopping) {
        removeRowIcon();
        return;
    }
    try {
        if (!rowIcon) {
            auto icons = toggle.Content().try_as<c::Grid>();
            if (!icons) return;
            auto factory = RowFactory<glyph::mux::IAnimatedIconFactory>(
                L"Microsoft.UI.Xaml.Controls.AnimatedIcon");
            auto fallbackFactory = RowFactory<glyph::mux::IFontIconSourceFactory>(
                L"Microsoft.UI.Xaml.Controls.FontIconSource");
            if (!factory || !fallbackFactory) return;
            rowStates = factory.as<glyph::mux::IAnimatedIconStatics>();
            IInspectable inner{nullptr};
            rowIcon = factory.CreateInstance(nullptr,inner);
            inner = nullptr;
            rowFallback = fallbackFactory.CreateInstance(nullptr,inner);
            rowFallback.FontFamily(moon.FontFamily());
            rowFallback.FontSize(16);
            rowFallback.Glyph(lastState == 1 ? sun.Glyph() : moon.Glyph());
            rowIcon.FallbackIconSource(rowFallback);
            rowIcon.Width(16);
            rowIcon.Height(16);
            rowIcon.IsHitTestVisible(false);
            rowIcon.Foreground(toggle.Foreground());
            rowIcon.Source(winrt::make_self<glyph::Source>().as<glyph::mux::IAnimatedVisualSource2>());
            auto stateChanged = [](x::DependencyObject const& obj, x::DependencyProperty const&) noexcept {
                if (panel && panel->toggle == obj && !stopping) panel->refreshRowState();
            };
            overToken = toggle.RegisterPropertyChangedCallback(
                p::ButtonBase::IsPointerOverProperty(),stateChanged);
            pressedToken = toggle.RegisterPropertyChangedCallback(
                p::ButtonBase::IsPressedProperty(),stateChanged);
            icons.Children().Append(rowIcon);
            moon.Visibility(x::Visibility::Collapsed);
            sun.Visibility(x::Visibility::Collapsed);
        }
        rowIcon.Foreground(toggle.Foreground());
        rowFallback.Glyph(lastState == 1 ? sun.Glyph() : moon.Glyph());
        refreshRowState();
    } catch (...) {
        removeRowIcon();
        LogException(L"Using the standard row animation");
    }
}

// The pager owns the ordered action list. Depending on the
// template its group is also exposed as the presenter's content or context.
IInspectable FindGroup(c::GridView const& tiles, x::FrameworkElement const& toggles) {
    x::DependencyObject node = tiles;
    for (int i = 0; node && i < 18; ++i) {
        if (auto pager = Query(node, kPagerId)) {
            if (auto group = Query(ObjectAt(pager, 6), kGroupId)) return group;
        }
        if (auto fe = node.try_as<x::FrameworkElement>()) {
            if (auto group = Query(fe.DataContext(), kGroupId)) return group;
        }
        if (node == toggles) break;
        node = media::VisualTreeHelper::GetParent(node);
    }
    if (auto cc = toggles.try_as<c::ContentControl>())
        return Query(cc.Content(), kGroupId);
    return nullptr;
}

bool FindIndex(const ActionList& list, const IInspectable& item, uint32_t& index) {
    if (!list || !item) return false;
    if (list.IndexOf(item, index) && index < list.Size() && list.GetAt(index) == item)
        return true;
    // A projected vector may store another interface on the same COM object.
    for (uint32_t i = 0, n = list.Size(); i < n; ++i) {
        if (list.GetAt(i) == item) {
            index = i;
            return true;
        }
    }
    return false;
}

int lastIndex = -1;  // Also keep the last drag if ShellHost cannot write mod storage.

bool Panel::present() const {
    uint32_t i{};
    if (!model) return row && host.Children().IndexOf(row, i);
    return tiles && (dragging || (FindIndex(displayed, model, i) &&
                                   tiles.Items().IndexOf(model, i)));
}

void Panel::saveIndex() noexcept {
    if (!model || dragging) return;
    try {
        uint32_t index{};
        if (FindIndex(displayed, model, index) && lastIndex != static_cast<int>(index)) {
            lastIndex = static_cast<int>(index);
            if (!Wh_SetIntValue(kPosition, lastIndex))
                Wh_Log(L"Quick action order available for this session only");
        }
    } catch (...) { LogException(L"Saving the quick action position"); }
}

void ScheduleOrderCheck() noexcept {
    if (!panel || !panel->model || panel->orderPosted || stopping) return;
    if (auto hwnd = controller.load())
        panel->orderPosted = !!PostMessageW(hwnd, kOrderChanged, 0, 0);
}

constexpr winrt::guid kPaginatedButtonId{L"98549cf2-3b04-5ecf-b06d-bdd8fa6532be"};

PCWSTR TimerLabel() {
    return ui::timer();
}

// The native SplitL2Button normally navigates to a Windows subpage.
// Keep all its input, focus and pressed states, but invoke this action’s
// secondary command instead. No changes to the shared template or resources.
void SetButtonCommand(const IInspectable& button, const x::Input::ICommand& command) {
    auto raw = winrt::get_abi(button);
    using Setter = HRESULT (STDMETHODCALLTYPE*)(void*,void*);
    auto set = (*reinterpret_cast<Setter**>(raw))[18]; // IPaginatedToggleButton::put_Command
    winrt::check_hresult(set(raw,winrt::get_abi(command)));
}

void Panel::releaseArrow() noexcept {
    arrowLoaded.revoke();
    arrowUnloaded.revoke();
    arrowContext.revoke();
    if (!splitButton) return;
    auto button = std::exchange(splitButton, nullptr);
    try {
        auto api = Query(button,kPaginatedButtonId);
        if (api && ObjectAt(api,17) == timerCommand) {
            auto current = ObjectAt(api,15);
            // Never install the old command on a recycled Windows action.
            SetButtonCommand(api, current == model ? previousCommand : nullptr);
        }
    } catch (...) { LogException(L"Restoring Quick Settings arrow"); }
    try {
        if (AP::GetName(button) == TimerLabel()) AP::SetName(button,savedName);
        if (timerTip && c::ToolTipService::GetToolTip(button) == timerTip)
            c::ToolTipService::SetToolTip(button,savedTip);
    } catch (...) {}
    savedName = {};
    savedTip = timerTip = nullptr;
    previousCommand = nullptr;
}

// Watch only until the template is realized. A new container is created
// on some page changes and drags. Do not retain our command on a recycled tile.
void Panel::waitForArrow() noexcept {
    if (!timerCommand || !tiles || stopping || splitButton || arrowLayout) return;
    try {
        arrowLayout = tiles.LayoutUpdated(winrt::auto_revoke, [](auto const&, auto const&) noexcept {
            if (panel && !stopping) panel->bindArrow();
        });
    } catch (...) { LogException(L"Waiting for the timer arrow"); }
}

void Panel::bindArrow() noexcept {
    if (!timerCommand || !tiles || !model || bindingArrow || dragging || stopping) return;
    bindingArrow = true;
    struct Reset { bool& flag; ~Reset(){flag=false;} } reset{bindingArrow};
    try {
        auto container = tiles.ContainerFromItem(model);
        if (!container || tiles.ItemFromContainer(container) != model) {
            releaseArrow();
            waitForArrow();
            return;
        }
        rememberContainer(container);
        auto button = Descendant(container,L"SplitL2Button",16);
        auto api = Query(button,kPaginatedButtonId);
        if (!api) {
            releaseArrow();
            waitForArrow();
            return;
        }
        auto owner = ObjectAt(api,15); // ViewModel, not necessarily set before Loaded
        if (owner && owner != model) {
            releaseArrow();
            waitForArrow();
            return;
        }
        if (splitButton == button && ObjectAt(api,17) == timerCommand) {
            arrowLayout.revoke();
            return;
        }
        releaseArrow();
        previousCommand = ObjectAt(api,17).try_as<x::Input::ICommand>();
        savedName = AP::GetName(button);
        savedTip = c::ToolTipService::GetToolTip(button);
        timerTip = winrt::box_value(winrt::hstring{TimerLabel()});
        splitButton = button;
        SetButtonCommand(api,timerCommand);
        if (ObjectAt(api,17) != timerCommand) {
            releaseArrow();
            return;
        }
        // LayoutUpdated can precede Loaded. Wire during layout and recheck
        // after shell bindings run, even if no second layout pass follows.
        if (!button.IsLoaded()) {
            arrowLoaded = button.Loaded(winrt::auto_revoke,
                [](IInspectable const& sender, x::RoutedEventArgs const&) noexcept {
                    if (panel && sender == panel->splitButton && !stopping) {
                        panel->arrowLoaded.revoke();
                        panel->bindArrow();
                    }
                });
        }
        arrowUnloaded = button.Unloaded(winrt::auto_revoke,
            [](IInspectable const& sender, x::RoutedEventArgs const&) noexcept {
                if (panel && sender == panel->splitButton && !stopping) {
                    panel->releaseArrow();
                    panel->waitForArrow();
                }
            });
        arrowContext = button.DataContextChanged(winrt::auto_revoke,
            [](x::FrameworkElement const& sender,x::DataContextChangedEventArgs const& args) noexcept {
                if (!panel || sender != panel->splitButton || stopping) return;
                try {
                    if (args.NewValue() == panel->model) return;
                    panel->releaseArrow();
                    panel->waitForArrow();
                } catch (...) {}
            });
        arrowLayout.revoke();
        try {
            AP::SetName(button,TimerLabel());
            c::ToolTipService::SetToolTip(button,timerTip);
        } catch (...) { LogException(L"Labeling the timer arrow"); }
    } catch (...) {
        releaseArrow();
        arrowLayout.revoke();
        LogException(L"Binding timer arrow");
    }
}

void Panel::showMenu() {
    if (!model || !menu || dragging || stopping) return;
    auto item = tiles.ContainerFromItem(model).try_as<x::FrameworkElement>();
    if (!item || tiles.ItemFromContainer(item) != model || menu.IsOpen()) return;
    if (timerCommand) bindArrow();
    menu.ShowAt(splitButton ? splitButton : item);
}

void Panel::observe() {
    dragStart = tiles.DragItemsStarting(winrt::auto_revoke, [](auto const&, auto const&) noexcept {
        if (panel && panel->model) panel->dragging = true;
    });
    dragEnd = tiles.DragItemsCompleted(winrt::auto_revoke, [](auto const&, auto const&) noexcept {
        if (panel) panel->dragging = false;
        ScheduleOrderCheck();
    });
    if (auto changes = displayed.try_as<Changes>()) {
        orderChange = changes.VectorChanged(winrt::auto_revoke,
            [](auto const&, auto const&) noexcept { ScheduleOrderCheck(); });
    }
    // A context request also covers touch hold and the keyboard menu key.
    // Always check the current item, since GridView recycles its containers.
    ContextHandler handler = [](x::UIElement const&, x::Input::ContextRequestedEventArgs const& args) noexcept {
        if (stopping || !panel || !panel->model || panel->dragging) return;
        try {
            auto source = args.OriginalSource().try_as<x::DependencyObject>();
            auto target = panel->tiles.ContainerFromItem(panel->model);
            for (int i = 0; source && target && i < 18; ++i) {
                if (source == target) {
                    args.Handled(true);
                    panel->showMenu();
                    break;
                }
                source = media::VisualTreeHelper::GetParent(source);
            }
        } catch (...) { LogException(L"Opening quick action menu"); }
    };
    // AddHandler takes an untyped delegate. A C++/WinRT delegate exposes
    // IUnknown and its delegate IID, so preserve that exact ABI pointer.
    try {
        winrt::copy_from_abi(context, winrt::get_abi(handler));
        tiles.AddHandler(x::UIElement::ContextRequestedEvent(), context, true);
    } catch (...) {
        context = nullptr;
        simpleContext = tiles.ContextRequested(winrt::auto_revoke, handler);
    }
}

// A fail-fast inside the Windows template selector ends the whole process.
// On restart a pending first render means: stay on the row until the user
// explicitly selects the row, then the grid again. Keep no power state here.
constexpr UINT_PTR kRenderTimer = 2;

void ResetRenderCheck() noexcept {
    if (gridStorageReady && Wh_GetIntValue(kPendingRender, 0) != 0 && !Wh_SetIntValue(kPendingRender, 0))
        Wh_Log(L"Could not clear the Quick Settings first-render marker");
}

// The pager may only realize this item when the user reaches a later page.
// Remember a successful layout even if its container is recycled before the
// timer fires. If the timer fires first, keep watching until that layout.
void Panel::checkRender(bool timerElapsed) noexcept {
    if (!checkingRender || stopping) return;
    if (timerElapsed) renderDelayPassed = true;
    if (renderLayout) {
        try {
            auto item = tiles.ContainerFromItem(model).try_as<x::FrameworkElement>();
            if (!item || tiles.ItemFromContainer(item) != model || !item.IsLoaded() ||
                item.ActualWidth() <= 0 || item.ActualHeight() <= 0 ||
                !media::VisualTreeHelper::GetChildrenCount(item)) return;
            rememberContainer(item);
            renderLayout.revoke();
        } catch (...) { return; } // A container can disappear during a drag.
    }
    if (renderDelayPassed) finishRenderCheck();
}

void Panel::finishRenderCheck() noexcept {
    renderLayout.revoke();
    if (!checkingRender) return;
    if (auto hwnd = controller.load()) KillTimer(hwnd, kRenderTimer);
    ResetRenderCheck();
    checkingRender = false;
}

// IQuickActionViewModel::LottieIconSource is a WinUI 2 source reference.
// The shell keeps its normal fallback glyph, title and state bindings.
void Panel::syncGlyph() noexcept {
    if (!model || !provider || stopping) return;
    try {
        bool enabled = AnimationsAllowed() && !provider->unknown;
        if (enabled == static_cast<bool>(iconSource)) return;
        auto vm = Query(model,kModelId);
        if (!vm) return;
        glyph::mux::IAnimatedVisualSource2 next{nullptr};
        if (enabled) {
            auto source = winrt::make_self<glyph::Source>();
            next = source.as<glyph::mux::IAnimatedVisualSource2>();
        }
        auto raw = winrt::get_abi(vm);
        using Setter = HRESULT (STDMETHODCALLTYPE*)(void*,void*);
        auto putSource = (*reinterpret_cast<Setter**>(raw))[12];
        winrt::check_hresult(putSource(raw,winrt::get_abi(next)));
        iconSource = next;
    } catch (...) {
        LogException(L"Animated icon unavailable, using the system glyph");
    }
}

bool IsAwakeAction(const IInspectable& item) {
    auto action = item.try_as<AwakeQuickAction>();
    winrt::hstring name;
    return action && SUCCEEDED(action->FriendlyName(
        reinterpret_cast<HSTRING*>(winrt::put_abi(name)))) && name == kActionName;
}

bool Panel::insertAction(x::FrameworkElement const& toggles) {
    if (!wrapAction || !toggles || toggles.Visibility() != x::Visibility::Visible) return false;
    auto root = Descendant(toggles, L"RootGridView", 18);
    if (!root || !(tiles = root.try_as<c::GridView>())) return false;
    // Arm the per-user fallback before FindGroup calls the private pager ABI.
    // A previous interrupted attempt must not touch the ABI again until reset.
    if (!gridStorageReady) return false;
    if (Wh_GetIntValue(kPendingRender, 0)) {
        Wh_Log(L"Previous grid initialization was interrupted. Using the row.");
        return false;
    }
    renderLayout = tiles.LayoutUpdated(winrt::auto_revoke, [](auto const&, auto const&) noexcept {
        if (panel) panel->checkRender();
    });
    auto hwnd = controller.load();
    if (!hwnd || !SetTimer(hwnd, kRenderTimer, 3000, nullptr)) {
        Wh_Log(L"Could not start the Quick Settings first-render timer. Using the row.");
        return false;
    }
    checkingRender = Wh_SetIntValue(kPendingRender, 1) != FALSE;
    if (!checkingRender || Wh_GetIntValue(kPendingRender, 0) != 1) {
        KillTimer(hwnd, kRenderTimer);
        Wh_Log(L"Could not save the Quick Settings first-render marker. Using the row.");
        return false;
    }

    auto group = FindGroup(tiles, toggles);
    if (!group) return false;
    userOrder = ObjectAt(group, 19).try_as<ActionList>(); // UserQuickActions
    displayed = ObjectAt(group, 20).try_as<ActionList>(); // DisplayedQuickActions
    if (!userOrder || !displayed || !displayed.Size()) return false;
    const auto groupName = ReadText(group, 7); // IQuickActionGroup::Name
    if (groupName != kToggleGroup) return false;
    winrt::hstring templateKey;
    for (auto const& item : displayed) {
        auto vm = Query(item, kModelId);
        if (!vm) return false;
        if (templateKey != kSplitTemplate) {
            auto key = ReadText(vm,13);
            if (key == kSplitTemplate || key == kToggleTemplate) templateKey = key;
        }
        if (IsAwakeAction(item)) return false;
    }
    // Hidden or partially detached actions can remain in UserQuickActions alone.
    for (auto const& item : userOrder) {
        if (IsAwakeAction(item)) return false;
    }
    // Bluetooth and Wi-Fi may be temporarily hidden or on another page.
    // Only select split when this build has a matching Windows definition.
    if (templateKey != kSplitTemplate) {
        auto checkList = [&](const ActionList& list) {
            if (!list) return;
            for (auto const& item : list) {
                auto peer = Query(item,kModelId);
                if (peer && ReadText(peer,13) == kSplitTemplate) {
                    templateKey = kSplitTemplate;
                    return;
                }
            }
        };
        try {
            checkList(userOrder);
            if (templateKey != kSplitTemplate) checkList(ObjectAt(group,18).try_as<ActionList>());
        } catch (...) { LogException(L"Reading optional split button templates"); }
    }
    if (templateKey.empty()) {
        Wh_Log(L"No compatible paginated toggle found in this Quick Settings group");
        return false;
    }
    provider = winrt::make_self<AwakeProvider>();
    provider->update();
    model = MakeModel(provider);
    if (!model || !ConfigureTemplate(model, templateKey, groupName)) return false;
    if (templateKey == kSplitTemplate) {
        // SecondaryInvokeCommand calls AwakeProvider::SecondaryInvoke, which
        // posts kMenu and never sends an on/off command to Explorer.
        timerCommand = ObjectAt(Query(model,kModelId),38).try_as<x::Input::ICommand>();
        if (!timerCommand) return false;
    }
    syncGlyph();
    buildMenu();

    auto count = displayed.Size();
    if (lastIndex < 0) lastIndex = Wh_GetIntValue(kPosition, -1);
    uint32_t index = lastIndex < 0 ? count : std::min(count, static_cast<uint32_t>(lastIndex));
    // The displayed vector drives paging. The separate user vector includes
    // hidden actions and needs the same predecessor for Windows' native reorder.
    uint32_t userIndex = userOrder.Size(), neighbour{};
    if (index && FindIndex(userOrder, displayed.GetAt(index - 1), neighbour))
        userIndex = neighbour + 1;
    else if (index < count && FindIndex(userOrder, displayed.GetAt(index), neighbour))
        userIndex = neighbour;

    // Do not write to the shell's persisted layout. Track our generated
    // containers even after the pager no longer maps them to this item.
    containerChanged = tiles.ContainerContentChanging(winrt::auto_revoke,
        [](auto const& sender, c::ContainerContentChangingEventArgs const& args) noexcept {
            try {
                if (panel && !stopping && panel->tiles == sender &&
                    panel->model && args.Item() == panel->model)
                    panel->rememberContainer(args.ItemContainer());
            } catch (...) { LogException(L"Tracking Quick Settings container"); }
        });
    displayed.InsertAt(index, model);
    if (!FindIndex(userOrder, model, neighbour))
        userOrder.InsertAt(std::min(userIndex, userOrder.Size()), model);
    if (!present() || !FindIndex(userOrder, model, neighbour)) return false;
    rememberContainer(tiles.ContainerFromItem(model));
    observe();
    bindArrow();
    Wh_Log(L"Added native Keep awake action at %u of %u", index + 1, displayed.Size());
    return true;
}

// The pager virtualizes and recycles GridViewItems. Remember every shell
// container used for this model without keeping a removed container alive.
void Panel::rememberContainer(x::DependencyObject const& value) noexcept {
    try {
        auto item = value.try_as<x::FrameworkElement>();
        if (!item || !Query(item,kWeakSource)) return;
        for (auto it = ownedContainers.begin(); it != ownedContainers.end();) {
            auto live = it->get();
            if (live == item) return;
            if (!live) it = ownedContainers.erase(it);
            else ++it;
        }
        ownedContainers.push_back(winrt::make_weak(item));
    } catch (...) { LogException(L"Recording a tile container"); }
}

// An off-page or recycled container can retain the VM even when
// ContainerFromItem returns null. Do not clear an inherited value, binding,
// replacement action or template. Only remove local references to this VM.
void Panel::unlinkContainer(x::FrameworkElement const& item) noexcept {
    if (!item || !model) return;
    auto clear = [&](x::DependencyObject const& node, x::DependencyProperty const& prop) {
        if (node.ReadLocalValue(prop) != model || node.GetValue(prop) != model) return;
        // A detached GridViewItem can cache its last non-null Content even
        // after ClearValue. Evict only our own cached value. Setting Content
        // can re-enter XAML, so check ownership again before removing it.
        if (prop == c::ContentControl::ContentProperty() && node.try_as<c::GridViewItem>()) {
            // A boxed empty string is reboxed by XAML, losing identity.
            winrt::Windows::Foundation::Collections::PropertySet empty;
            node.SetValue(prop, empty);
            if (node.ReadLocalValue(prop) != empty || node.GetValue(prop) != empty) return;
        }
        node.ClearValue(prop);
    };
    auto visit = [&](auto&& self, x::DependencyObject const& node, int depth) -> void {
        if (!node || depth > 24) return;
        try {
            // Visit children first: clearing Content can tear down the template.
            for (int i = media::VisualTreeHelper::GetChildrenCount(node); i > 0; --i)
                self(self, media::VisualTreeHelper::GetChild(node, i - 1), depth + 1);
        } catch (...) { LogException(L"Reading the Quick Settings container"); }
        try {
            if (iconSource) {
                auto icon = node.try_as<glyph::mux::AnimatedIcon>();
                if (icon && icon.Source() == iconSource) icon.Source(nullptr);
            }
        } catch (...) { LogException(L"Detaching the animated tile"); }
        try {
            auto button = Query(node, kPaginatedButtonId);
            if (button) {
                if (timerCommand && ObjectAt(button, 17) == timerCommand)
                    SetButtonCommand(button, nullptr);
                if (ObjectAt(button, 15) == model) {
                    auto raw = winrt::get_abi(button);
                    using Setter = HRESULT (STDMETHODCALLTYPE*)(void*,void*);
                    // IPaginatedToggleButton::put_ViewModel
                    winrt::check_hresult((*reinterpret_cast<Setter**>(raw))[16](raw, nullptr));
                }
            }
        } catch (...) { LogException(L"Detaching the quick action button"); }
        try {
            if (node.try_as<c::ContentControl>())
                clear(node, c::ContentControl::ContentProperty());
            else if (node.try_as<c::ContentPresenter>())
                clear(node, c::ContentPresenter::ContentProperty());
        } catch (...) { LogException(L"Detaching tile content"); }
        try {
            if (node.try_as<x::FrameworkElement>())
                clear(node, x::FrameworkElement::DataContextProperty());
        } catch (...) { LogException(L"Detaching tile data context"); }
    };
    visit(visit, item, 0);
}

void Panel::removeAction() noexcept {
    containerChanged.revoke();
    renderLayout.revoke();
    arrowLayout.revoke();
    releaseArrow();
    dragStart.revoke();
    dragEnd.revoke();
    orderChange.revoke();
    simpleContext.revoke();
    try {
        if (tiles && context) tiles.RemoveHandler(x::UIElement::ContextRequestedEvent(), context);
    } catch (...) { LogException(L"Removing context handler"); }
    context = nullptr;
    if (provider) {
        provider->enabled = false;
        provider->changed.clear();
    }
    // A recycled container can retain the model while detached. Release the
    // animated source before taking the action out of the view.
    if (iconSource && model) {
        try {
            auto vm = Query(model, kModelId);
            if (vm) {
                auto raw = winrt::get_abi(vm);
                using Setter = HRESULT (STDMETHODCALLTYPE*)(void*,void*);
                winrt::check_hresult((*reinterpret_cast<Setter**>(raw))[12](raw, nullptr));
            }
        } catch (...) { LogException(L"Releasing the animated icon"); }
    }
    if (tiles && model) {
        try {
            rememberContainer(tiles.ContainerFromItem(model));
        } catch (...) { LogException(L"Locating the outgoing tile"); }
        for (auto const& weak : ownedContainers)
            unlinkContainer(weak.get());
    }
    ownedContainers.clear();
    timerCommand = nullptr;
    // Remove by identity only. A drag may have changed both indices.
    for (auto const& list : {displayed, userOrder}) {
        try {
            uint32_t index{};
            if (FindIndex(list, model, index)) list.RemoveAt(index);
        } catch (...) { LogException(L"Removing the native quick action"); }
    }
    finishRenderCheck();
    model = nullptr;
    iconSource = nullptr;
    displayed = userOrder = nullptr;
    tiles = nullptr;
    provider = nullptr;
}

void Refresh(bool animate = false) noexcept {
    if (!panel || stopping) return;
    try {
        panel->sync(animate);
    } catch (...) {
        LogException(L"Could not refresh screen toggle");
    }
}

void Choose(int mode) noexcept {
    if (stopping || !panel) return;
    session.contact(controller.load(), mode);
    Refresh(true);
}

void Toggle() noexcept {
    if (stopping || !panel) return;
    session.contact(controller.load(), defaultMinutes.load(), true);
    Refresh(true);
}

// If a build rejects runtime XAML, use stock UWP controls with the same commands.
void Panel::buildSimple() {
    row = c::Grid();
    row.Name(L"WhScreenAwakeRow");
    row.Margin(x::Thickness{24, 2, 24, 14});
    row.MinHeight(48);
    auto column = [this](double width, x::GridUnitType unit) {
        c::ColumnDefinition col;
        col.Width(x::GridLength{width, unit});
        row.ColumnDefinitions().Append(col);
    };
    column(48, x::GridUnitType::Pixel);
    column(48, x::GridUnitType::Pixel);
    column(1, x::GridUnitType::Star);
    base = c::Border();
    active = c::Border();
    divider = c::Border();
    for (auto bg : {base, active}) {
        c::Grid::SetColumnSpan(bg, 2);
        bg.CornerRadius(x::CornerRadius{5,5,5,5});
        bg.Height(48);
        bg.IsHitTestVisible(false);
        row.Children().Append(bg);
    }
    auto icon = [](PCWSTR glyph, double size) {
        c::FontIcon i;
        i.FontFamily(media::FontFamily(L"Segoe Fluent Icons"));
        i.Glyph(glyph);
        i.FontSize(size);
        i.RenderTransformOrigin({.5f,.5f});
        i.RenderTransform(media::CompositeTransform{});
        return i;
    };
    moon = icon(L"\uE708", 16);
    sun = icon(L"\uE706", 16);
    chevron = icon(L"\uE76C", 12);
    c::Grid icons;
    icons.Children().Append(moon);
    icons.Children().Append(sun);
    toggle = p::ToggleButton();
    arrow = c::Button();
    toggle.Content(icons);
    arrow.Content(chevron);
    c::Grid::SetColumn(arrow, 1);
    for (auto button : {toggle.as<c::Control>(), arrow.as<c::Control>()}) {
        button.MinWidth(0);
        button.Width(48);
        button.Height(48);
        button.Padding(x::Thickness{0,0,0,0});
        button.Background(Brush(Color{0,0,0,0}));
        row.Children().Append(button);
    }
    title = c::TextBlock();
    status = c::TextBlock();
    title.FontSize(14);
    status.FontSize(12);
    labels = c::StackPanel();
    labels.Margin(x::Thickness{14,0,0,0});
    labels.VerticalAlignment(x::VerticalAlignment::Center);
    labels.Children().Append(title);
    labels.Children().Append(status);
    c::Grid::SetColumn(labels, 2);
    row.Children().Append(labels);
}

void Panel::buildMenu() {
    menu = c::MenuFlyout();
    for (int value : kChoices) {
        if (value == 15) menu.Items().Append(c::MenuFlyoutSeparator{});
        c::ToggleMenuFlyoutItem item;
        item.Text(DurationName(value));
        optionClicks.emplace_back(item.Click(winrt::auto_revoke,
            [value](IInspectable const&, x::RoutedEventArgs const&) noexcept {
                Choose(value);
            }));
        options.push_back(item);
        menu.Items().Append(item);
    }
    menu.Items().Append(c::MenuFlyoutSeparator{});
    c::MenuFlyoutItem settings;
    settings.Text(ui::openPower());
    settingsClick = settings.Click(winrt::auto_revoke,
        [](IInspectable const&, x::RoutedEventArgs const&) noexcept {
            if (!stopping) {
                auto result = ShellExecuteW(nullptr, L"open", L"ms-settings:powersleep",
                                            nullptr, nullptr, SW_SHOWNORMAL);
                if (reinterpret_cast<INT_PTR>(result) <= 32)
                    Wh_Log(L"Unable to open the Power settings page");
            }
        });
    menu.Items().Append(settings);
}

void Panel::build() {
    try {
        row = x::Markup::XamlReader::Load(kMarkup).as<c::Grid>();
        base = Find<c::Border>(row, L"Base");
        active = Find<c::Border>(row, L"Active");
        divider = Find<c::Border>(row, L"Divider");
        toggle = Find<p::ToggleButton>(row, L"Switch");
        arrow = Find<c::Button>(row, L"Arrow");
        moon = Find<c::FontIcon>(row, L"Moon");
        sun = Find<c::FontIcon>(row, L"Sun");
        chevron = Find<c::FontIcon>(row, L"Chevron");
        title = Find<c::TextBlock>(row, L"Title");
        status = Find<c::TextBlock>(row, L"Status");
        labels = Find<c::StackPanel>(row, L"Labels");
    } catch (...) {
        LogException(L"Using the standard button template");
        buildSimple();
    }
    title.Text(ui::rowTitle());
    title.TextTrimming(x::TextTrimming::CharacterEllipsis);
    status.TextTrimming(x::TextTrimming::CharacterEllipsis);
    AP::SetName(toggle, ui::screen());
    AP::SetName(arrow, ui::timer());
    c::ToolTipService::SetToolTip(arrow, winrt::box_value(
        ui::timer()));
    buildMenu();
    arrow.Flyout(menu);
    click = toggle.Click(winrt::auto_revoke,
        [](IInspectable const&, x::RoutedEventArgs const&) noexcept { Toggle(); });
    labelTap = labels.Tapped(winrt::auto_revoke,
        [](IInspectable const&, x::Input::TappedRoutedEventArgs const& args) noexcept {
            try { args.Handled(true); } catch (...) {}
            Toggle();
        });
    theme = row.ActualThemeChanged(winrt::auto_revoke,
        [](x::FrameworkElement const&, IInspectable const&) noexcept {
            if (HWND hwnd = controller.load(); hwnd && !stopping) PostMessageW(hwnd, kRefresh, 0, 0);
        });
    sync(false);
}

// Restore only placements that still have our values. A later customization
// or a page rebuild may have changed a row after the injection.
void Panel::remove() noexcept {
    settingsClick.revoke();
    theme.revoke();
    click.revoke();
    labelTap.revoke();
    optionClicks.clear();
    try { if (menu) menu.Hide(); } catch (...) {}
    try { if (motion) motion.Stop(); } catch (...) {}
    try { if (arrow && menu && arrow.Flyout() == menu) arrow.Flyout(nullptr); } catch (...) {}
    menu = nullptr;
    options.clear();
    removeRowIcon();
    removeAction();
    if (!host) return;
    try {
        uint32_t i = 0;
        auto children = host.Children();
        if (row && children.IndexOf(row, i)) children.RemoveAt(i);
    } catch (...) { LogException(L"Removing the screen button"); }
    for (const auto& m : moved) {
        try {
            if (m.row != m.newRow && c::Grid::GetRow(m.element) == m.newRow)
                c::Grid::SetRow(m.element, m.row);
            if (m.span != m.newSpan && c::Grid::GetRowSpan(m.element) == m.newSpan)
                c::Grid::SetRowSpan(m.element, m.span);
        } catch (...) { LogException(L"Restoring Quick Settings layout"); }
    }
    try {
        if (slot) {
            auto rows = host.RowDefinitions();
            for (uint32_t i = 0; i < rows.Size(); ++i) {
                if (rows.GetAt(i) == slot) {
                    rows.RemoveAt(i);
                    break;
                }
            }
        }
    } catch (...) { LogException(L"Removing the screen button row"); }
}

void Detach() noexcept {
    auto old = std::move(panel);
    if (old) old->remove();
}

c::Grid Locate(x::DependencyObject const& node, int depth) {
    if (!node || depth < 0) return nullptr;
    auto grid = node.try_as<c::Grid>();
    if (grid && grid.Name() == L"L1Grid") return grid;
    int count = media::VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < count; ++i) {
        auto child = media::VisualTreeHelper::GetChild(node, i);
        if (auto result = Locate(child, depth - 1)) return result;
    }
    return nullptr;
}

void Attach(x::FrameworkElement const& view) {
    auto grid = Locate(view, 10);
    if (!grid) return;
    auto children = grid.Children();
    static thread_local bool attaching = false;
    if (attaching || stopping) return;
    attaching = true;
    struct Reset { bool& flag; ~Reset() { flag = false; } } reset{attaching};
    const bool requested = gridRequested.load();
    if (panel && grid == panel->host && panel->requestedGrid == requested &&
        panel->present()) {
        panel->bindArrow();
        session.contact(controller.load());
        Refresh();
        return;
    }
    Detach();
    if (!requested) ResetRenderCheck();
    x::FrameworkElement sliders{nullptr}, toggles{nullptr};
    for (auto const& child : children) {
        if (auto e = child.try_as<x::FrameworkElement>()) {
            if (e.Name() == L"WhScreenAwakeRow") return;
            if (e.Name() == L"TogglesGroup") toggles = e;
            if (e.Name() == L"SlidersGroup") sliders = e;
        }
    }
    session.contact(controller.load());
    if (requested) {
        auto action = std::make_unique<Panel>();
        action->requestedGrid = true;
        action->host = grid;
        try {
            if (action->insertAction(toggles)) {
                action->sync(false);
                panel = std::move(action);
                return;
            }
        } catch (...) { LogException(L"Adding native quick action"); }
        action->remove();
        Wh_Log(L"Native Quick Actions unavailable, falling back to the row");
    }
    if (!sliders) {
        Wh_Log(L"SlidersGroup not found, leaving the page intact");
        return;
    }
    auto rows = grid.RowDefinitions();
    auto anchor = sliders;
    int start = c::Grid::GetRow(anchor);
    int position = start + c::Grid::GetRowSpan(anchor);
    if (start < 0 || position <= start || position > static_cast<int>(rows.Size())) return;

    auto next = std::make_unique<Panel>();
    try {
        next->requestedGrid = requested;
        next->build();
        next->host = grid;
        next->slot = c::RowDefinition();
        next->slot.Height(x::GridLength{1, x::GridUnitType::Auto});
        auto root = next->row;
        c::Grid::SetRow(root, position);
        c::Grid::SetColumn(root, c::Grid::GetColumn(anchor));
        c::Grid::SetColumnSpan(root, c::Grid::GetColumnSpan(anchor));
        for (auto const& child : children) {
            auto e = child.try_as<x::FrameworkElement>();
            if (!e) continue;
            const int r = c::Grid::GetRow(e);
            const int s = c::Grid::GetRowSpan(e);
            if (r >= position) {
                next->moved.push_back({e, r, s, r + 1, s});
            } else if (r + s > position ||
                       (r < start && r + s == position && e.try_as<c::Border>())) {
                next->moved.push_back({e, r, s, r, s + 1});
            }
        }
        rows.InsertAt(static_cast<uint32_t>(position), next->slot);
        for (const auto& m : next->moved) {
            if (m.newRow != m.row) c::Grid::SetRow(m.element, m.newRow);
            if (m.newSpan != m.span) c::Grid::SetRowSpan(m.element, m.newSpan);
        }
        children.Append(root);
        next->sync(false);
    } catch (...) {
        next->remove();
        throw;
    }
    panel = std::move(next);
}

// This UI window owns labels and animations only. Rebuilding the flyout
// must never shorten, renew or release an active power request.
LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (stopping && msg >= WM_APP && msg != kRemove && msg != kDetach) return 0;
    if (stopping && (msg == WM_TIMER || msg == WM_SETTINGCHANGE ||
                     msg == WM_THEMECHANGED || msg == WM_SYSCOLORCHANGE)) return 0;
    switch (msg) {
        case kInvoke:
        case kMenu:
            if (panel && panel->provider && !stopping &&
                wp == reinterpret_cast<WPARAM>(panel->provider.get())) {
                if (msg == kInvoke) Toggle();
                else try { panel->showMenu(); } catch (...) { LogException(L"Opening timer"); }
            }
            return 0;
        case kOrderChanged:
            if (panel && panel->model && !stopping) {
                panel->orderPosted = false;
                try {
                    if (!panel->dragging && !panel->present() && panel->host.IsLoaded()) {
                        auto grid = panel->host;
                        Attach(grid);
                    } else {
                        panel->saveIndex();
                        panel->bindArrow();
                    }
                } catch (...) { LogException(L"Updating the quick action order"); }
            }
            return 0;
        case kRebuild:
            if (panel && !stopping) {
                try {
                    auto grid = panel->host;
                    Attach(grid);
                } catch (...) { LogException(L"Switching Keep awake placement"); }
            }
            return 0;
        case kDetach:
            KillTimer(hwnd, kMinute);
            KillTimer(hwnd, kRenderTimer);
            Detach();
            return 0;
        case kRemove:
            DestroyWindow(hwnd);
            return 0;
        case WM_CLOSE:
            return 0;
        case WM_DESTROY: {
            HWND expected = hwnd;
            if (controller.compare_exchange_strong(expected, nullptr)) {
                KillTimer(hwnd, kMinute);
                Detach();
            }
            return 0;
        }
        case WM_TIMER:
            if (wp == kRenderTimer) {
                KillTimer(hwnd, kRenderTimer);
                if (panel) panel->checkRender(true);
                return 0;
            }
            if (wp == kMinute) {
                session.contact(hwnd);
                Refresh();
            }
            return 0;
        case WM_POWERBROADCAST:
            if (wp == PBT_APMRESUMEAUTOMATIC || wp == PBT_APMRESUMESUSPEND)
                PostMessageW(hwnd, kRefresh, 0, 0);
            return TRUE;
        case WM_THEMECHANGED:
        case WM_SETTINGCHANGE:
        case WM_SYSCOLORCHANGE:
        case kRefresh:
            session.contact(hwnd);
            Refresh();
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

bool EnsureController() {
    if (HWND existing = controller.load())
        return GetWindowThreadProcessId(existing, nullptr) == GetCurrentThreadId();
    HWND hwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                                kClass, L"", WS_POPUP, 0, 0, 0, 0,
                                nullptr, nullptr, instance, nullptr);
    if (!hwnd) {
        Wh_Log(L"Controller unavailable (Win32 %lu)", GetLastError());
        return false;
    }
    HWND empty = nullptr;
    if (!controller.compare_exchange_strong(empty, hwnd)) {
        DestroyWindow(hwnd);
        return false;
    }
    if (stopping) {
        DestroyWindow(hwnd);
        return false;
    }
    return true;
}

using GotFocus = HRESULT(WINAPI*)(void*, void*);
GotFocus originalFocus;
using LoadFn = decltype(&LoadLibraryExW);
LoadFn originalLoad;
std::atomic<bool> hookStarted{};

HRESULT WINAPI OnFocus(void* self, void* args) {
    HRESULT hr = originalFocus(self, args);
    static thread_local bool inside = false;
    if (inside || stopping || FAILED(hr)) return hr;
    inside = true;
    try {
        x::FrameworkElement view{nullptr};
        auto unknown = static_cast<::IUnknown*>(self);
        if (SUCCEEDED(unknown->QueryInterface(winrt::guid_of<x::FrameworkElement>(),
                                              winrt::put_abi(view))) &&
            view && EnsureController()) {
            Attach(view);
        }
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"Quick Settings (0x%08X): %s", static_cast<unsigned>(e.code()), e.message().c_str());
    } catch (...) {
        LogException(L"Quick Settings initialization");
    }
    inside = false;
    return hr;
}

bool InstallFocus(HMODULE module, bool now) {
    if (stopping || hookStarted.exchange(true)) return true;
    const WindhawkUtils::SYMBOL_HOOK controlCenterDllHooks[] = {
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::ControlCenter::implementation::ControlCenterView,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnGotFocus(void *))"},
         &originalFocus, OnFocus},
        {{LR"(public: static struct winrt::ControlCenter::QuickActionViewModel __cdecl winrt::ControlCenter::implementation::QuickActionViewModel::WrapAsQuickActionViewModel(struct winrt::Windows::Internal::QuickActions::IQuickAction,struct winrt::ControlCenter::QuickActionViewModel))"},
         &wrapAction, nullptr, true},
    };
    if (!WindhawkUtils::HookSymbols(module, controlCenterDllHooks, ARRAYSIZE(controlCenterDllHooks)) ||
        (now && !Wh_ApplyHookOperations())) {
        Wh_Log(L"ControlCenterView symbols unavailable for this Windows build");
        return false;
    }
    return true;
}

HMODULE WINAPI OnLoad(PCWSTR path, HANDLE file, DWORD flags) {
    HMODULE loaded = originalLoad(path, file, flags);
    DWORD savedError = GetLastError();
    if (loaded && !hookStarted.load() && !stopping &&
        loaded == GetModuleHandleW(L"ControlCenter.dll")) {
        try { InstallFocus(loaded, true); } catch (...) { LogException(L"Loading ControlCenter"); }
    }
    SetLastError(savedError);
    return loaded;
}
}  // namespace

BOOL Wh_ModInit() {
    ui::language = ui::LanguageFor(GetUserDefaultUILanguage());
    wchar_t file[MAX_PATH]{};
    const DWORD length = GetModuleFileNameW(nullptr, file, ARRAYSIZE(file));
    if (!length || length >= ARRAYSIZE(file)) return FALSE;
    auto leaf = std::wcsrchr(file, L'\\');
    auto name = leaf ? leaf + 1 : file;
    explorer = _wcsicmp(name, L"explorer.exe") == 0;
    if (!explorer && _wcsicmp(name, L"ShellHost.exe") != 0) return FALSE;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                            GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<PCWSTR>(&WindowProc), &instance)) return FALSE;
    stopping = false;
    if (explorer) {
        keepOnLock = Wh_GetIntSetting(L"keepOnLock") != 0;
        return StartAgent();
    }
    gridStorageReady = InitGridStorage();
    hookStarted = false;
    wrapAction = nullptr;
    ReadSettings();
    WNDCLASSW cls{};
    cls.hInstance = instance;
    cls.lpszClassName = kClass;
    cls.lpfnWndProc = WindowProc;
    if (!RegisterClassW(&cls)) return FALSE;
    bool ok = false;
    try {
        if (auto module = GetModuleHandleW(L"ControlCenter.dll")) {
            ok = InstallFocus(module, false);
        } else if (auto base = GetModuleHandleW(L"kernelbase.dll")) {
            auto fn = reinterpret_cast<LoadFn>(GetProcAddress(base, "LoadLibraryExW"));
            if (fn) ok = WindhawkUtils::SetFunctionHook(fn, OnLoad, &originalLoad);
        }
    } catch (...) { LogException(L"Initializing Screen Awake"); }
    if (!ok) UnregisterClassW(kClass, instance);
    return ok;
}

void Wh_ModAfterInit() {
    if (explorer) return;
    if (auto module = GetModuleHandleW(L"ControlCenter.dll")) {
        try { InstallFocus(module, true); } catch (...) { LogException(L"Activating Screen Awake"); }
    }
}

void Wh_ModSettingsChanged() {
    if (stopping) return;
    if (explorer) {
        keepOnLock = Wh_GetIntSetting(L"keepOnLock") != 0;
        if (auto hwnd = agentWindow.load()) PostMessageW(hwnd, kPolicy, 0, 0);
        return;
    }
    const bool previous = gridRequested.load();
    ReadSettings();
    if (auto hwnd = controller.load())
        PostMessageW(hwnd, previous != gridRequested.load() ? kRebuild : kRefresh, 0, 0);
}

void Wh_ModBeforeUninit() {
    stopping = true;
    if (explorer && workerStop) SetEvent(workerStop);
}

void Wh_ModUninit() {
    stopping = true;
    if (explorer) {
        StopAgent();
        return;
    }
    const auto start = GetTickCount64();
    if (auto hwnd = controller.load()) SendMessageW(hwnd, kDetach, 0, 0);
    // Keep the dispatcher window alive while deferred UI releases drain.
    // A timeout cannot make it safe to unload a DLL with live WinRT vtables.
    Wh_Log(L"UI detached after %llu ms, %u references",
           GetTickCount64() - start, unsigned(uint32_t(winrt::get_module_lock())));
    auto nextLog = GetTickCount64() + 5000;
    while (winrt::get_module_lock() != 0) {
        if (GetTickCount64() >= nextLog) {
            Wh_Log(L"Waiting for %u Quick Settings references to be released",
                   unsigned(uint32_t(winrt::get_module_lock())));
            nextLog = GetTickCount64() + 30000;
        }
        Sleep(5);
    }
    // Final synchronous UI barrier after the last delegate destructor.
    if (auto hwnd = controller.load()) SendMessageW(hwnd, kRemove, 0, 0);
    UnregisterClassW(kClass, instance);
    Wh_Log(L"UI references released in %llu ms", GetTickCount64() - start);
}
