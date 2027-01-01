// ==WindhawkMod==
// @id             win7-action-center-recreation
// @name           Windows 7/8.1 Action Center Restorer
// @description    This mod restores the classic Action Center flag and flyout and includes a custom Windows 7/8.1 recreation
// @version        3.1.0
// @author         babamohammed
// @github         https://github.com/babamohammed2022
// @include        explorer.exe
// @include        control.exe
// @architecture   x86-64
// @compilerOptions -lgdi32 -luser32 -lshell32 -lwscapi -ldwmapi -lole32 -ladvapi32 -lshlwapi -lpropsys -lwinhttp -lbcrypt -lcrypt32 -lcomctl32
// ==/WindhawkMod==
// ==WindhawkModReadme==
/*
# Windows 7/8.1 Action Center Restorer

This mod restores the classic Action Center tray icon and flyout using the original Windows 8.1 component, and includes a custom Windows 7/8.1 recreation too. It runs on 64-bit Windows 10 and Windows 11 without replacing system files.

## Screenshot

![Classic Action Center restored by the mod](https://raw.githubusercontent.com/babamohammed2022/babamohammed2022/main/win7actioncenterreal.PNG)

## Choose an implementation

### Original component

The original Windows 8.1 component provides the historical flag and flyout layout. The Windows 7 flag option changes the flyout's header artwork; it does not turn the component into the original Windows 7 implementation.

Click the tray flag to open the flyout and click it again to close it. The mod handles the tray callback directly and samples clicks on the icon before Windows dismisses an open flyout. If the shell cannot provide the icon's rectangle, it falls back to the visibility observed at callback time; click-to-close behavior can then depend on shell focus handling.

The component uses the security and maintenance providers available on your system. Some legacy providers are unavailable on modern Windows. An optional modern status supplement checks the firewall and antivirus through Windows Security Center and reports detected problems or unavailable status in the tray tooltip. It does not insert artificial messages into the original flyout. An unavailable check is not treated as proof that the computer is healthy.

### Custom recreation

This mod recreates the Windows 7/8.1 Action Center tray/flyout and restores the classic Security and Maintenance CPL links.

The independent recreation includes security and maintenance checks, issue links, balloon notifications, privacy mode, configurable colors and rounded corners. It can use light, dark or system appearance and respects High Contrast. Some checks require information that an unelevated Explorer process cannot access; unavailable results are skipped rather than invented.

Appearance, privacy, refresh interval and test-notification options apply to the recreation only. The original component keeps its own layout and behavior. Classic Control Panel links can be enabled independently of the tray implementation. Clicking issue links can open Windows settings, Control Panel pages or system tools. Changes made through those tools remain in effect after the mod is disabled.

## Settings and languages

The default is now **Original Windows 8.1 component**. Updating from the recreation-only version switches to this mode unless you select **Custom Windows 7/8.1 recreation**. Choose that recreation explicitly to avoid downloading or running the legacy DLL. Choose **Action Center implementation** to switch between the original component and the recreation. Use **Language** to follow Windows automatically or choose English, Italian, Spanish, French, Russian, Portuguese, German, Dutch, Polish, Romanian or Turkish. Changing settings reloads the mod.

The original mode generates resource-only language files locally from embedded translations. These are community, machine-assisted translations, not official Microsoft language packs. Core labels are reviewed, but wording and text wrapping can differ from the historical interface. Messages supplied by Windows or external providers may follow the system language.

The selected translation is stored in a private `en-US` fallback resource container. Resource-loading hooks apply only to the loaded legacy module. No online translation service is used while the mod runs.

## Downloads and storage

Original mode downloads `ActionCenter.dll` from `msdl.microsoft.com` over HTTPS when its verified cached copy is missing. WinHTTP follows its normal HTTPS redirect policy; the downloaded bytes must match the pinned SHA-256 hash before loading. No user documents, security results or other user data are uploaded.

The DLL and generated language resources are stored in Windhawk's per-mod storage. The verified DLL download cache is separate for each Windows user, but independent of the display language, generated MUI hash and mod version folder. A hash-verified cached copy is reused and copied next to each language-specific MUI; changing language does not require another download. A missing or invalid shared cache may require a new download. No system files are replaced, no legacy CPL is downloaded, and the helper COM class is registered in memory without persistent registry registration. Select **Custom Windows 7/8.1 recreation** to avoid downloading or running the legacy DLL.

## Original-mode input and launch recovery

Original mode never installs a global low-level mouse hook. A process-filtered window event hook tracks when its flyout is shown or hidden. Mouse-button state is sampled every 25 ms only while the flyout is visible, alongside foreground events. Very short clicks and pre-focus toggle samples can still be missed. If window-event tracking is unavailable, sampling is disabled and dismissal falls back to native behavior and foreground events. The former standard/recovery input-path setting has been removed; old saved values no longer restore the unsafe hook path.

For the exact `control.exe /name Microsoft.ActionCenter` request on the legacy worker, the mod creates the system control.exe process directly and does not wait for it. Success means only that the process was created, not that the page opened. Other commands and unsupported execution flags retain native behavior and may still block. This is preventive recovery, not a watchdog: it cannot interrupt an already hung component. A stop event wakes an idle worker immediately; it cannot cancel arbitrary synchronous COM calls already in progress. For tray recovery, `TaskbarCreated` triggers an immediate retry. If the first native `NIM_ADD` fails, a one-shot retry runs after 1 second and then every 5 seconds until the first success. As a fallback for taskbar replacements that do not deliver a usable broadcast, the Action Center worker rechecks its icon every 3 seconds and the private-tray watcher searches for a replacement host every 1 second; both also wake immediately for relevant events. These checks stay in this mod because the missed recovery is its responsibility, and do not require changing another mod. When Windows 8.1 Taskbar Recreation is running, original mode also copies the Action Center icon into its private notification area. Outside the visible flyout, the worker's tray-recovery check runs every 3 seconds; the optional modern health supplement adds its 30-second check if enabled.

## Compatibility and cleanup

The downloaded legacy DLL is AMD64-only. In a native ARM64 or other non-AMD64 process, the mod selects the recreation instead, before installing any original-mode hooks or downloading the DLL, and logs the fallback. This guard is not a claim that the recreation has been validated on ARM64. Legacy Windows components rely on private interfaces and are not guaranteed to work on every Windows build or with every shell customization. Keep a way to disable the mod. The recreation provides an alternative when the original component is incompatible or its providers are unavailable.

Disabling the mod stops its worker, removes its callbacks and releases its session. The legacy DLL and mapped language resources can remain loaded until Explorer exits because the component may retain references. The mod waits for its worker to finish rather than unloading code underneath it. If Explorer retains old resources after changing language, restart Explorer.

The original flyout and the custom recreation do not have identical monitoring coverage. Neither replaces Windows Security or guarantees a complete security assessment.

## Credits

- babamohammed — mod and custom recreation.
- Contributors credited in the existing recreation: Yvor, TheWolf, cips_35, pyrates999, m417z and Holly / NURO — testing, translation, reports, review and screenshots.
- Microsoft — Windows components downloaded from the public symbol server; their respective rights remain with Microsoft.

Generated by AI using Arena.ai’s Agent Mode.
*/
// ==/WindhawkModReadme==
// ==WindhawkModSettings==
/*
- implementation: original
  $name: Action Center implementation
  $description: This setting chooses the original Windows 8.1 component or the independent Windows 7/8.1 recreation. The original component uses legacy interfaces and may not work on every Windows build.
  $options:
    - original: Original Windows 8.1 component
    - recreation: Custom Windows 7/8.1 recreation
- iconStyle: windows7
  $name: Original flyout header flag
  $description: This setting selects the blue Windows 7 flag or the white flag for the original component's flyout header. The tray icon remains a white flag.
  $options:
    - windows7: Windows 7 blue flag
    - windows81: White flag
- modernHealthStatus: true
  $name: Supplement original mode with modern security status
  $description: This setting checks the firewall and antivirus through Windows Security Center in original mode and adds detected problems or unavailable status to the tray tooltip. It does not change the original flyout's messages or treat an unavailable provider as healthy.
- useRoundedCorners: true
  $name: Rounded corners (recreation)
  $description: This setting enables rounded edges on the recreated flyout for a Windows 7 appearance. Turn it off for a classic or square-cornered style.
- refreshInterval: 5000
  $name: Status check interval in milliseconds (recreation)
  $description: This setting controls how often the recreation checks security and maintenance status. Use at least 1000 milliseconds, or use 0 to check only when Windows reports a change.
- enableHotkey: false
  $name: Enable hotkeys (recreation)
  $description: This setting enables the recreation's optional notification-testing keyboard shortcuts.
- enableNotificationSimulation: true
  $name: Test notifications (recreation)
  $description: This setting allows Ctrl+N to show a sample notification and Ctrl+Shift+N to clear notifications when recreation hotkeys are enabled. It does not simulate real security problems.
- privacyMode: false
  $name: Privacy mode (recreation)
  $description: This setting keeps the recreated tray icon neutral and hides detected problems in the recreated flyout for use on a shared screen. It does not change the system's security settings.
- language: auto
  $name: Language
  $description: This setting selects the language of the mod's interface and generated original-component resources. Automatic follows the Windows display language, but messages supplied by Windows providers may keep their own language.
  $options:
    - auto: Automatic (follow Windows)
    - en: English
    - it: Italiano
    - es: Español
    - fr: Français
    - ru: Русский
    - pt: Português
    - de: Deutsch
    - nl: Nederlands
    - pl: Polski
    - ro: Română
    - tr: Türkçe
- restoreCplHubLinks: true
  $name: Classic Control Panel links
  $description: This setting adds the classic Troubleshooting and Recovery links to the Security and Maintenance Control Panel page. It is independent of the selected tray implementation.
- useEmbeddedUifile: false
  $name: Alternate Control Panel layout
  $description: This setting enables an alternate embedded layout for the classic Control Panel links. Leave it off unless those links do not appear with the normal layout.
- theme: auto
  $name: Theme (recreation)
  $description: This setting selects the recreated flyout and notification theme. Automatic follows Windows, while Light and Dark force the selected appearance.
  $options:
    - auto: Automatic (follow Windows)
    - light: Light
    - dark: Dark
*/
// ==/WindhawkModSettings==
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#include <windows.h>
#include <sddl.h>
#include <winsvc.h>
#include <windowsx.h>
#include <windhawk_api.h>
#include <windhawk_utils.h>
#include <wscapi.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <strsafe.h>
#include <shlwapi.h>
#include <winioctl.h>
#include <string>
#include <propsys.h>
#include <propkey.h>
#include <propvarutil.h>
#include <shobjidl.h>
#include <shlguid.h>
#include <winhttp.h>
#include <shlobj.h>
#include <bcrypt.h>
#include <wincrypt.h>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <vector>
#include <commctrl.h>
#include <exception>
#include <algorithm>
#include <iterator>
#include <cwctype>
static unsigned AC3LocaleIndex() {
    const wchar_t *codes[] = {L"en", L"it", L"es", L"fr", L"ru", L"pt",
                              L"de", L"nl", L"pl", L"ro", L"tr"};
    PCWSTR value = Wh_GetStringSetting(L"language");
    unsigned index = 0;
    bool automatic = !value || !wcscmp(value, L"auto");
    if (!automatic)
        for (unsigned i = 0; i < 11; i++)
            if (!wcscmp(value, codes[i]))
                index = i;
    if (value)
        Wh_FreeStringSetting(value);
    if (automatic) {
        switch (PRIMARYLANGID(GetUserDefaultUILanguage())) {
        case LANG_ITALIAN:
            index = 1;
            break;
        case LANG_SPANISH:
            index = 2;
            break;
        case LANG_FRENCH:
            index = 3;
            break;
        case LANG_RUSSIAN:
            index = 4;
            break;
        case LANG_PORTUGUESE:
            index = 5;
            break;
        case LANG_GERMAN:
            index = 6;
            break;
        case LANG_DUTCH:
            index = 7;
            break;
        case LANG_POLISH:
            index = 8;
            break;
        case LANG_ROMANIAN:
            index = 9;
            break;
        case LANG_TURKISH:
            index = 10;
            break;
        }
    }
    return index;
}
static const wchar_t *AC3LanguageCode(unsigned i) {
    static const wchar_t *codes[] = {L"en", L"it", L"es", L"fr", L"ru", L"pt",
                                     L"de", L"nl", L"pl", L"ro", L"tr"};
    return codes[i < 11 ? i : 0];
}
struct LocalizedText {
    unsigned id;
    const wchar_t *text[11];
};
// Single source of truth for text shared by the original MUI resources and
// the recreation. Share only equivalent messages, not superficially similar
// strings with different placeholders or UI roles. Language order is unchanged.
struct AC3SharedText {
    const wchar_t *title, *open, *noIssues, *description, *oneImportant;
    const wchar_t *noIssuesBody;
};
#define AC3_SHARED_ROW(title, open, noIssues, description, oneImportant) \
    {title, open, noIssues, description, oneImportant, noIssues L"\n" description}
static constexpr AC3SharedText kAC3SharedText[] = {
    // en
    AC3_SHARED_ROW(L"Action Center",
        L"Open Action Center",
        L"No current issues detected",
        L"You can use Action Center to review recent messages about your computer's status and find solutions to problems.",
        L"1 important message"),
    // it
    AC3_SHARED_ROW(L"Centro operativo",
        L"Apri Centro operativo",
        L"Nessun problema rilevato",
        L"È possibile utilizzare il Centro operativo per rivedere i messaggi recenti sullo stato del computer e trovare soluzioni ai problemi.",
        L"1 messaggio importante"),
    // es
    AC3_SHARED_ROW(L"Centro de actividades",
        L"Abrir Centro de actividades",
        L"No se han detectado problemas",
        L"Puede utilizar el Centro de actividades para revisar los mensajes recientes sobre el estado del equipo y encontrar soluciones a los problemas.",
        L"1 mensaje importante"),
    // fr
    AC3_SHARED_ROW(L"Centre de maintenance",
        L"Ouvrir le Centre de maintenance",
        L"Aucun problème détecté",
        L"Le Centre de maintenance permet de consulter les messages récents sur l’état de l’ordinateur et de trouver des solutions aux problèmes.",
        L"1 message important"),
    // ru
    AC3_SHARED_ROW(L"Центр поддержки",
        L"Открыть центр поддержки",
        L"Проблем не обнаружено",
        L"В Центре поддержки можно просмотреть последние сообщения о состоянии компьютера и найти решения проблем.",
        L"1 важное сообщение"),
    // pt
    AC3_SHARED_ROW(L"Centro de Ação",
        L"Abrir o Centro de Ação",
        L"Não foram detetados problemas",
        L"Pode utilizar o Centro de Ação para consultar mensagens recentes sobre o estado do computador e encontrar soluções para os problemas.",
        L"1 mensagem importante"),
    // de
    AC3_SHARED_ROW(L"Wartungscenter",
        L"Wartungscenter öffnen",
        L"Keine Probleme festgestellt",
        L"Im Wartungscenter können Sie aktuelle Meldungen zum Status des Computers überprüfen und Lösungen für Probleme finden.",
        L"1 wichtige Meldung"),
    // nl
    AC3_SHARED_ROW(L"Onderhoudscentrum",
        L"Onderhoudscentrum openen",
        L"Geen problemen gevonden",
        L"In het Onderhoudscentrum kunt u recente berichten over de status van uw computer bekijken en oplossingen voor problemen vinden.",
        L"1 belangrijk bericht"),
    // pl
    AC3_SHARED_ROW(L"Centrum akcji",
        L"Otwórz Centrum akcji",
        L"Nie wykryto problemów",
        L"Centrum akcji umożliwia przeglądanie najnowszych komunikatów o stanie komputera i znajdowanie rozwiązań problemów.",
        L"1 ważny komunikat"),
    // ro
    AC3_SHARED_ROW(L"Centrul de acțiune",
        L"Deschide Centrul de acțiune",
        L"Nu s-au detectat probleme",
        L"Puteți utiliza Centrul de acțiune pentru a consulta mesajele recente despre starea computerului și pentru a găsi soluții la probleme.",
        L"1 mesaj important"),
    // tr
    AC3_SHARED_ROW(L"İşlem Merkezi",
        L"İşlem Merkezi’ni aç",
        L"Sorun algılanmadı",
        L"Bilgisayarınızın durumuyla ilgili son iletileri incelemek ve sorunlara çözüm bulmak için İşlem Merkezi’ni kullanabilirsiniz.",
        L"1 önemli ileti"),
};
#undef AC3_SHARED_ROW
static_assert(std::size(kAC3SharedText) == 11);

// Additional semantically shared messages. These are immutable pointers with
// static lifetime. Keep resource IDs and consumers independent; only wording
// is shared. Do not merge Off/On across grammatical contexts, menu accelerators,
// printf vs FormatMessage insertions, or warnings with different conditions.
static constexpr const wchar_t *kAC3TextSpacer = L" ";

static constexpr const wchar_t *kAC3TextBackupFiles[11] = {
    L"Back up your files",
    L"Esegui il backup dei file",
    L"Hacer una copia de seguridad de los archivos",
    L"Sauvegarder les fichiers",
    L"Создать резервную копию файлов",
    L"Criar cópias de segurança dos ficheiros",
    L"Dateien sichern",
    L"Een back-up van bestanden maken",
    L"Utwórz kopię zapasową plików",
    L"Creați copii de rezervă ale fișierelor",
    L"Dosyaları yedekle"
};

static constexpr const wchar_t *kAC3TextCheckBackupSettings[11] = {
    L"Check backup settings",
    L"Controlla le impostazioni di backup",
    L"Comprobar la configuración de la copia de seguridad",
    L"Vérifier les paramètres de sauvegarde",
    L"Проверить параметры резервного копирования",
    L"Verificar as definições da cópia de segurança",
    L"Sicherungseinstellungen überprüfen",
    L"Back-upinstellingen controleren",
    L"Sprawdź ustawienia kopii zapasowej",
    L"Verificați setările copierii de rezervă",
    L"Yedekleme ayarlarını denetle"
};

static constexpr const wchar_t *kAC3TextActionNeeded[11] = {
    L"Action needed",
    L"Azione necessaria",
    L"Acción necesaria",
    L"Action nécessaire",
    L"Требуется действие",
    L"Ação necessária",
    L"Handlungsbedarf",
    L"Actie nodig",
    L"Konieczne działanie",
    L"Este nevoie de acțiune",
    L"İşlem gerekli"
};

static constexpr const wchar_t *kAC3TextNoActionNeeded[11] = {
    L"No action needed",
    L"Nessuna azione necessaria",
    L"No se necesita ninguna acción",
    L"Aucune action nécessaire",
    L"Никаких действий не требуется.",
    L"Nenhuma ação necessária",
    L"Es sind keine Maßnahmen erforderlich",
    L"Geen actie nodig",
    L"Żadne działanie nie jest potrzebne",
    L"Nu este necesară nicio acțiune",
    L"Hiçbir eyleme gerek yok"
};

static constexpr const wchar_t *kAC3TextNetworkAccessProtection[11] = {
    L"Network Access Protection",
    L"Protezione dell'accesso alla rete",
    L"Protección de acceso a la red",
    L"Protection d'accès au réseau",
    L"Защита доступа к сети",
    L"Proteção de acesso à rede",
    L"Netzwerkzugriffsschutz",
    L"Netwerktoegangsbescherming",
    L"Ochrona dostępu do sieci",
    L"Protecția accesului la rețea",
    L"Ağ Erişim Koruması"
};

static constexpr const wchar_t *kAC3TextUpdateForNetworkAccess[11] = {
    L"Your network access might be limited unless you update your computer",
    L"L'accesso alla rete potrebbe essere limitato a meno che non si aggiorni il computer",
    L"Su acceso a la red puede ser limitado a menos que actualice su computadora",
    L"Votre accès au réseau peut être limité à moins que vous ne mettiez à jour votre ordinateur",
    L"Ваш доступ к сети может быть ограничен, если вы не обновите свой компьютер.",
    L"Seu acesso à rede pode ser limitado, a menos que você atualize seu computador",
    L"Ihr Netzwerkzugriff könnte eingeschränkt sein, es sei denn, Sie aktualisieren Ihren Computer",
    L"Uw netwerktoegang kan beperkt zijn, tenzij u uw computer bijwerkt",
    L"Twój dostęp do sieci może być ograniczony, chyba że zaktualizujesz swój komputer",
    L"Accesul la rețea poate fi limitat dacă nu vă actualizați computerul",
    L"Bilgisayarınızı güncellemediğiniz sürece ağ erişiminiz sınırlı olabilir"
};

static constexpr const wchar_t *kAC3TextLimitedNetworkAccess[11] = {
    L"Network access might be limited",
    L"L'accesso alla rete potrebbe essere limitato",
    L"El acceso a la red puede estar limitado",
    L"L'accès au réseau peut être limité",
    L"Доступ к сети может быть ограничен.",
    L"O acesso à rede pode ser limitado",
    L"Der Netzwerkzugriff könnte eingeschränkt sein",
    L"Netwerktoegang kan beperkt zijn",
    L"Dostęp do sieci może być ograniczony",
    L"Accesul la rețea poate fi limitat",
    L"Ağ erişimi sınırlı olabilir"
};

static constexpr const wchar_t *kAC3TextEnabledStatus[11] = {
    L"On",
    L"Attivata",
    L"En",
    L"Sur",
    L"Вкл.",
    L"Ligado",
    L"Ein",
    L"Aan",
    L"Włączone",
    L"Pe",
    L"Açık"
};

static constexpr const wchar_t *kAC3TextNetworkSecurityStandards[11] = {
    L"This computer doesn't meet security standards defined by your network administrator.",
    L"Questo computer non soddisfa gli standard di sicurezza definiti dall'amministratore di rete.",
    L"Esta computadora no cumple con los estándares de seguridad definidos por su administrador de red.",
    L"Cet ordinateur ne répond pas aux normes de sécurité définies par votre administrateur réseau.",
    L"Этот компьютер не соответствует стандартам безопасности, определенным вашим сетевым администратором.",
    L"Este computador não atende aos padrões de segurança definidos pelo seu administrador de rede.",
    L"Dieser Computer entspricht nicht den von Ihrem Netzwerkadministrator festgelegten Sicherheitsstandards.",
    L"Deze computer voldoet niet aan de beveiligingsnormen die zijn gedefinieerd door uw netwerkbeheerder.",
    L"Ten komputer nie spełnia standardów bezpieczeństwa określonych przez administratora sieci.",
    L"Acest computer nu îndeplinește standardele de securitate definite de administratorul de rețea.",
    L"Bu bilgisayar, ağ yöneticiniz tarafından tanımlanan güvenlik standartlarını karşılamıyor."
};

static constexpr const wchar_t *kAC3TextViewSolution[11] = {
    L"Vie&w solution",
    L"&Visualizza soluzione",
    L"&Ver solución",
    L"&Afficher la solution",
    L"&Просмотреть решение",
    L"&Ver solução",
    L"&Lösung anzeigen",
    L"&Oplossing weergeven",
    L"&Wyświetl rozwiązanie",
    L"&Vizualizați soluția",
    L"&Çözümü görüntüle"
};

static constexpr const wchar_t *kAC3TextViewDetails[11] = {
    L"View det&ails",
    L"Visualizza i dettagli",
    L"Ver detalles",
    L"Afficher les détails",
    L"Посмотреть детали",
    L"Ver detalhes",
    L"Details anzeigen",
    L"Bekijk details",
    L"Wyświetl szczegóły",
    L"Vedeți detalii",
    L"Ayrıntıları görüntüle"
};

static constexpr const wchar_t *kAC3TextHarmfulSoftwareDetected[11] = {
    L"Potentially harmful software detected",
    L"Rilevato software potenzialmente dannoso",
    L"Se ha detectado software potencialmente dañino",
    L"Logiciel potentiellement dangereux détecté",
    L"Обнаружено потенциально вредоносное программное обеспечение",
    L"Software potencialmente prejudicial detectado",
    L"Potenziell schädliche Software erkannt",
    L"Potentieel schadelijke software gedetecteerd",
    L"Wykryto potencjalnie szkodliwe oprogramowanie",
    L"S-a detectat software potențial dăunător",
    L"Potansiyel olarak zararlı yazılım algılandı"
};

static constexpr const wchar_t *kAC3TextScanNow[11] = {
    L"Sc&an now",
    L"Avvia analisi ora",
    L"Examinar ahora",
    L"Analyser maintenant",
    L"Проверить сейчас",
    L"Analisar agora",
    L"Jetzt überprüfen",
    L"Nu scannen",
    L"Skanuj teraz",
    L"Scanați acum",
    L"Şimdi tara"
};

static constexpr const wchar_t *kAC3TextFullScanRequired[11] = {
    L"Full scan required",
    L"È richiesta la scansione completa",
    L"Se requiere escaneo completo",
    L"Analyse complète requise",
    L"Требуется полное сканирование",
    L"Varredura completa necessária",
    L"Vollständiger Scan erforderlich",
    L"Volledige scan vereist",
    L"Wymagane pełne skanowanie",
    L"Este necesară scanarea completă",
    L"Tam tarama gerekli"
};

static constexpr const wchar_t *kAC3TextAdditionalCleaningRequired[11] = {
    L"Additional cleaning required",
    L"È necessaria un’ulteriore pulizia",
    L"Se requiere limpieza adicional",
    L"Nettoyage supplémentaire requis",
    L"Требуется дополнительная очистка",
    L"Limpeza adicional necessária",
    L"Zusätzliche Reinigung erforderlich",
    L"Extra reiniging vereist",
    L"Wymagane jest dodatkowe czyszczenie",
    L"Este necesară o curățenie suplimentară",
    L"Ek temizlik gerekli"
};

static constexpr const wchar_t *kAC3TextDefenderNeedsAttention[11] = {
    L"Windows Defender requires your attention",
    L"Windows Defender richiede la tua attenzione",
    L"Windows Defender requiere su atención",
    L"Windows Defender requiert votre attention",
    L"Защитник Windows требует вашего внимания",
    L"O Windows Defender requer sua atenção",
    L"Windows Defender erfordert Ihre Aufmerksamkeit",
    L"Windows Defender vereist uw aandacht",
    L"Windows Defender wymaga Twojej uwagi",
    L"Windows Defender necesită atenția dvs",
    L"Windows Defender'la ilgilenmeniz gerekiyor"
};

static constexpr const wchar_t *kAC3TextViewHomeGroupSettings[11] = {
    L"View homegroup settings",
    L"Visualizza le impostazioni del Gruppo Home",
    L"Ver la configuración de Grupo Hogar",
    L"Afficher les paramètres du Groupe résidentiel",
    L"Просмотреть параметры домашней группы",
    L"Ver as definições do Grupo Doméstico",
    L"Heimnetzgruppeneinstellungen anzeigen",
    L"Instellingen voor de thuisgroep weergeven",
    L"Wyświetl ustawienia grupy domowej",
    L"Vizualizați setările grupului de domiciliu",
    L"Ev Grubu ayarlarını görüntüle"
};

static constexpr const wchar_t *kAC3TextShareFilesAndPrinters[11] = {
    L"Share your files and printers with other people on your network.",
    L"Condividi i tuoi file e le tue stampanti con altre persone sulla tua rete.",
    L"Comparta sus archivos e impresoras con otras personas en su red.",
    L"Partagez vos fichiers et imprimantes avec d'autres personnes sur votre réseau.",
    L"Делитесь своими файлами и принтерами с другими людьми в вашей сети.",
    L"Compartilhe seus arquivos e impressoras com outras pessoas em sua rede.",
    L"Geben Sie Ihre Dateien und Drucker für andere Personen in Ihrem Netzwerk frei.",
    L"Deel uw bestanden en printers met andere mensen in uw netwerk.",
    L"Udostępnij swoje pliki i drukarki innym osobom w Twojej sieci.",
    L"Partajați fișierele și imprimantele cu alte persoane din rețeaua dvs.",
    L"Dosyalarınızı ve yazıcılarınızı ağınızdaki diğer kişilerle paylaşın."
};

static constexpr const wchar_t *kAC3TextRunMaintenance[11] = {
    L"Run maintenance",
    L"Esegui la manutenzione",
    L"Ejecutar mantenimiento",
    L"Exécuter la maintenance",
    L"Выполнить обслуживание",
    L"Executar a manutenção",
    L"Wartung ausführen",
    L"Onderhoud uitvoeren",
    L"Uruchom konserwację",
    L"Efectuați întreținerea",
    L"Bakımı çalıştır"
};

static constexpr const wchar_t *kAC3TextStatusOK[11] = {
    L"OK",
    L"OK",
    L"Correcto",
    L"OK",
    L"ОК",
    L"OK",
    L"OK",
    L"OK",
    L"OK",
    L"OK",
    L"Tamam"
};

static constexpr const wchar_t *kAC3TextDriveScanExplanation[11] = {
    L"We found potential errors on a drive, and need to scan it. You can keep using the drive during the scan.",
    L"Abbiamo rilevato potenziali errori su un'unità ed è necessario scansionarla. È possibile continuare a utilizzare l'unità durante la scansione.",
    L"Encontramos errores potenciales en una unidad y necesitamos escanearla. Puede seguir usando la unidad durante el escaneo.",
    L"Nous avons trouvé des erreurs potentielles sur un disque et devons l'analyser. Vous pouvez continuer à utiliser le lecteur pendant l'analyse.",
    L"Мы обнаружили потенциальные ошибки на диске, и нам необходимо его просканировать. Вы можете продолжать использовать диск во время сканирования.",
    L"Encontramos possíveis erros em uma unidade e precisamos verificá-la. Você pode continuar usando a unidade durante a verificação.",
    L"Wir haben potenzielle Fehler auf einem Laufwerk gefunden und müssen es scannen. Sie können das Laufwerk während des Scans weiterhin verwenden.",
    L"We hebben potentiële fouten op een schijf gevonden en moeten deze scannen. U kunt de schijf blijven gebruiken tijdens de scan.",
    L"Znaleźliśmy potencjalne błędy na dysku i musimy go przeskanować. Podczas skanowania możesz nadal korzystać z dysku.",
    L"Am găsit erori potențiale pe o unitate și trebuie să o scanăm. Puteți continua să utilizați unitatea în timpul scanării.",
    L"Bir sürücüde potansiyel hatalar bulduk ve onu taramamız gerekiyor. Tarama sırasında sürücüyü kullanmaya devam edebilirsiniz."
};

static constexpr const wchar_t *kAC3TextRunDriveScan[11] = {
    L"Run scan",
    L"Esegui la scansione",
    L"Ejecutar escaneo",
    L"Exécuter une analyse",
    L"Запустить сканирование",
    L"Executar varredura",
    L"Scan ausführen",
    L"Voer een scan uit",
    L"Uruchom skanowanie",
    L"Rulați scanarea",
    L"Taramayı çalıştır"
};

static constexpr const wchar_t *kAC3TextScanDriveForErrors[11] = {
    L"Scan drive for errors",
    L"Cerca errori nell’unità",
    L"Escanear la unidad en busca de errores",
    L"Analyser le lecteur pour détecter les erreurs",
    L"Сканировать диск на наличие ошибок",
    L"Verificar a unidade em busca de erros",
    L"Laufwerk nach Fehlern durchsuchen",
    L"Drive scannen op fouten",
    L"Przeskanuj dysk pod kątem błędów",
    L"Scanați unitatea pentru erori",
    L"Sürücüyü hatalara karşı tarayın"
};

static constexpr const wchar_t *kAC3TextRestartRequired[11] = {
    L"Restart required",
    L"Riavvio richiesto",
    L"Se requiere reinicio",
    L"Redémarrage requis",
    L"Требуется перезагрузка",
    L"Reinicialização necessária",
    L"Neustart erforderlich",
    L"Opnieuw opstarten vereist",
    L"Wymagane ponowne uruchomienie",
    L"Este necesară repornirea",
    L"Yeniden başlatma gerekli"
};

static constexpr const wchar_t *kAC3TextRestartToRepairExplanation[11] = {
    L"We found errors on a drive. To repair these errors and prevent loss of data, restart your PC now.",
    L"Abbiamo trovato errori su un'unità. Per riparare questi errori e prevenire la perdita di dati, riavvia subito il PC.",
    L"Encontramos errores en una unidad. Para reparar estos errores y evitar la pérdida de datos, reinicie su PC ahora.",
    L"Nous avons trouvé des erreurs sur un lecteur. Pour réparer ces erreurs et éviter la perte de données, redémarrez votre PC maintenant.",
    L"Мы обнаружили ошибки на диске. Чтобы исправить эти ошибки и предотвратить потерю данных, перезагрузите компьютер сейчас.",
    L"Encontramos erros em uma unidade. Para reparar esses erros e evitar perda de dados, reinicie o seu PC agora.",
    L"Wir haben Fehler auf einem Laufwerk gefunden. Um diese Fehler zu beheben und Datenverlust zu verhindern, starten Sie Ihren PC jetzt neu.",
    L"We hebben fouten gevonden op een schijf. Start uw pc nu opnieuw op om deze fouten te herstellen en gegevensverlies te voorkomen.",
    L"Znaleźliśmy błędy na dysku. Aby naprawić te błędy i zapobiec utracie danych, uruchom ponownie komputer.",
    L"Am găsit erori pe o unitate. Pentru a repara aceste erori și a preveni pierderea datelor, reporniți computerul acum.",
    L"Bir sürücüde hatalar bulduk. Bu hataları onarmak ve veri kaybını önlemek için bilgisayarınızı şimdi yeniden başlatın."
};

static constexpr const wchar_t *kAC3TextRestart[11] = {
    L"Restart",
    L"Riavvia",
    L"Reiniciar",
    L"Redémarrer",
    L"Перезагрузить",
    L"Reiniciar",
    L"Neu starten",
    L"Opnieuw opstarten",
    L"Uruchom ponownie",
    L"Reporniți",
    L"Yeniden başlat"
};

static constexpr const wchar_t *kAC3TextRestartToRepairDrive[11] = {
    L"Restart to repair drive errors",
    L"Riavviare per riparare gli errori dell'unità",
    L"Reiniciar para reparar errores de la unidad",
    L"Redémarrer pour réparer les erreurs de lecteur",
    L"Перезапуск для устранения ошибок привода",
    L"Reinicie para reparar erros da unidade",
    L"Neustart zur Behebung von Laufwerksfehlern",
    L"Opnieuw opstarten om schijffouten te herstellen",
    L"Uruchom ponownie, aby naprawić błędy napędu",
    L"Reporniți pentru a repara erorile de unitate",
    L"Sürücü hatalarını onarmak için yeniden başlatın"
};

static constexpr const wchar_t *kAC3TextClickToRestart[11] = {
    L"Click to restart your PC",
    L"Fare clic per riavviare il PC",
    L"Haga clic para reiniciar su PC",
    L"Cliquez pour redémarrer votre PC",
    L"Нажмите, чтобы перезагрузить компьютер.",
    L"Clique para reiniciar seu PC",
    L"Klicken Sie hier, um Ihren PC neu zu starten",
    L"Klik om uw pc opnieuw op te starten",
    L"Kliknij, aby ponownie uruchomić komputer",
    L"Faceți clic pentru a reporni computerul",
    L"Bilgisayarınızı yeniden başlatmak için tıklayın"
};

static constexpr const wchar_t *kAC3TextLongRepairExplanation[11] = {
    L"We found errors on a drive. To repair these errors and prevent loss of data, restart your PC now. The repair could take a while to complete.",
    L"Abbiamo trovato errori su un'unità. Per riparare questi errori e prevenire la perdita di dati, riavvia subito il PC. Il completamento della riparazione potrebbe richiedere del tempo.",
    L"Encontramos errores en una unidad. Para reparar estos errores y evitar la pérdida de datos, reinicie su PC ahora. La reparación podría tardar un poco en completarse.",
    L"Nous avons trouvé des erreurs sur un lecteur. Pour réparer ces erreurs et éviter la perte de données, redémarrez votre PC maintenant. La réparation pourrait prendre un certain temps.",
    L"Мы обнаружили ошибки на диске. Чтобы исправить эти ошибки и предотвратить потерю данных, перезагрузите компьютер сейчас. Ремонт может занять некоторое время.",
    L"Encontramos erros em uma unidade. Para reparar esses erros e evitar perda de dados, reinicie o seu PC agora. O reparo pode demorar um pouco para ser concluído.",
    L"Wir haben Fehler auf einem Laufwerk gefunden. Um diese Fehler zu beheben und Datenverlust zu verhindern, starten Sie Ihren PC jetzt neu. Die Reparatur kann eine Weile dauern.",
    L"We hebben fouten gevonden op een schijf. Start uw pc nu opnieuw op om deze fouten te herstellen en gegevensverlies te voorkomen. Het kan enige tijd duren voordat de reparatie is voltooid.",
    L"Znaleźliśmy błędy na dysku. Aby naprawić te błędy i zapobiec utracie danych, uruchom ponownie komputer. Naprawa może zająć trochę czasu.",
    L"Am găsit erori pe o unitate. Pentru a repara aceste erori și a preveni pierderea datelor, reporniți computerul acum. Reparația ar putea dura ceva timp.",
    L"Bir sürücüde hatalar bulduk. Bu hataları onarmak ve veri kaybını önlemek için bilgisayarınızı şimdi yeniden başlatın. Onarımın tamamlanması biraz zaman alabilir."
};

static constexpr const wchar_t *kAC3TextEmailAddressChanged[11] = {
    L"Your email address has changed. Sign in again with your new email address to update your Microsoft account on this PC.",
    L"Il tuo indirizzo email è cambiato. Accedi di nuovo con il tuo nuovo indirizzo email per aggiornare il tuo account Microsoft su questo PC.",
    L"Su dirección de correo electrónico ha cambiado. Inicie sesión nuevamente con su nueva dirección de correo electrónico para actualizar su cuenta de Microsoft en esta PC.",
    L"Votre adresse email a changé. Connectez-vous à nouveau avec votre nouvelle adresse e-mail pour mettre à jour votre compte Microsoft sur ce PC.",
    L"Ваш адрес электронной почты изменился. Войдите еще раз, используя новый адрес электронной почты, чтобы обновить свою учетную запись Microsoft на этом компьютере.",
    L"Seu endereço de e-mail foi alterado. Faça login novamente com seu novo endereço de e-mail para atualizar sua conta da Microsoft neste PC.",
    L"Ihre E-Mail-Adresse hat sich geändert. Melden Sie sich erneut mit Ihrer neuen E-Mail-Adresse an, um Ihr Microsoft-Konto auf diesem PC zu aktualisieren.",
    L"Uw e-mailadres is gewijzigd. Meld u opnieuw aan met uw nieuwe e-mailadres om uw Microsoft-account op deze pc bij te werken.",
    L"Twój adres e-mail uległ zmianie. Zaloguj się ponownie przy użyciu nowego adresu e-mail, aby zaktualizować swoje konto Microsoft na tym komputerze.",
    L"Adresa dvs. de e-mail s-a schimbat. Conectați-vă din nou cu noua adresă de e-mail pentru a vă actualiza contul Microsoft pe acest computer.",
    L"E-posta adresiniz değişti. Bu bilgisayardaki Microsoft hesabınızı güncellemek için yeni e-posta adresinizle tekrar oturum açın."
};

static constexpr const wchar_t *kAC3TextParentPermissionRequired[11] = {
    L"To finish setting up this Microsoft account, you need a parent's permission.",
    L"Per completare la configurazione di questo account Microsoft, è necessaria l'autorizzazione di un genitore.",
    L"Para terminar de configurar esta cuenta de Microsoft, necesita el permiso de los padres.",
    L"Pour terminer la configuration de ce compte Microsoft, vous avez besoin de l'autorisation d'un parent.",
    L"Чтобы завершить настройку этой учетной записи Microsoft, вам необходимо разрешение родителя.",
    L"Para concluir a configuração desta conta da Microsoft, você precisa da permissão dos pais.",
    L"Um die Einrichtung dieses Microsoft-Kontos abzuschließen, benötigen Sie die Erlaubnis eines Elternteils.",
    L"Om het instellen van dit Microsoft-account te voltooien, heb je toestemming van een ouder nodig.",
    L"Aby dokończyć konfigurowanie tego konta Microsoft, potrzebujesz zgody rodzica.",
    L"Pentru a finaliza configurarea acestui cont Microsoft, aveți nevoie de permisiunea unui părinte.",
    L"Bu Microsoft hesabının kurulumunu tamamlamak için bir ebeveynin iznine ihtiyacınız var."
};

static constexpr const wchar_t *kAC3TextAskPermission[11] = {
    L"Ask for permission",
    L"Chiedere il permesso",
    L"Pide permiso",
    L"Demander la permission",
    L"Спросить разрешения",
    L"Peça permissão",
    L"Bitten Sie um Erlaubnis",
    L"Vraag om toestemming",
    L"Zapytaj o pozwolenie",
    L"Cereți permisiunea",
    L"İzin iste"
};

static constexpr const wchar_t *kAC3TextUpdateAccount[11] = {
    L"Update your account",
    L"Aggiorna il tuo account",
    L"Actualiza tu cuenta",
    L"Mettez à jour votre compte",
    L"Обновите свою учетную запись",
    L"Atualize sua conta",
    L"Aktualisieren Sie Ihr Konto",
    L"Update uw account",
    L"Zaktualizuj swoje konto",
    L"Actualizați-vă contul",
    L"Hesabınızı güncelleyin"
};

static constexpr const wchar_t *kAC3TextVerifyAccountOwnership[11] = {
    L"To help keep this account secure, we need to verify that it's yours.",
    L"Per contribuire a mantenere sicuro questo account, dobbiamo verificare che sia tuo.",
    L"Para ayudar a mantener esta cuenta segura, necesitamos verificar que sea suya.",
    L"Pour garantir la sécurité de ce compte, nous devons vérifier qu'il s'agit bien du vôtre.",
    L"Чтобы обеспечить безопасность этой учетной записи, нам необходимо убедиться, что она принадлежит вам.",
    L"Para ajudar a manter esta conta segura, precisamos verificar se ela é sua.",
    L"Um die Sicherheit dieses Kontos zu gewährleisten, müssen wir überprüfen, ob es Ihnen gehört.",
    L"Om dit account veilig te houden, moeten we verifiëren dat het van jou is.",
    L"Aby zapewnić bezpieczeństwo tego konta, musimy zweryfikować, czy należy do Ciebie.",
    L"Pentru a menține acest cont în siguranță, trebuie să verificăm că este al tău.",
    L"Bu hesabı güvende tutmaya yardımcı olmak için hesabın size ait olduğunu doğrulamamız gerekiyor."
};

static constexpr const wchar_t *kAC3TextVerifyIdentity[11] = {
    L"Verify",
    L"Verifica",
    L"Verificar",
    L"Vérifier",
    L"Проверка",
    L"Verificar",
    L"Überprüfen",
    L"Verifieer",
    L"Sprawdź",
    L"Verificaţi",
    L"Doğrula"
};

static constexpr const wchar_t *kAC3TextVerifyEmailAddress[11] = {
    L"We need to verify that this email address is yours. Check your email for the message from the Microsoft account team.",
    L"Dobbiamo verificare che questo indirizzo email sia il tuo. Controlla se nella tua posta elettronica è presente il messaggio del team dell'account Microsoft.",
    L"Necesitamos verificar que esta dirección de correo electrónico sea suya. Revise su correo electrónico para ver el mensaje del equipo de cuentas de Microsoft.",
    L"Nous devons vérifier que cette adresse e-mail est la vôtre. Vérifiez votre courrier électronique pour le message de l'équipe du compte Microsoft.",
    L"Нам необходимо убедиться, что этот адрес электронной почты принадлежит вам. Проверьте свою электронную почту на наличие сообщения от команды по работе с учетными записями Microsoft.",
    L"Precisamos verificar se este endereço de e-mail é seu. Verifique em seu e-mail a mensagem da equipe de contas da Microsoft.",
    L"Wir müssen überprüfen, ob diese E-Mail-Adresse Ihnen gehört. Überprüfen Sie Ihre E-Mails auf die Nachricht vom Microsoft-Kontoteam.",
    L"We moeten verifiëren dat dit e-mailadres van jou is. Controleer uw e-mail op het bericht van het Microsoft-accountteam.",
    L"Musimy zweryfikować, czy ten adres e-mail należy do Ciebie. Sprawdź, czy w skrzynce e-mail nie ma wiadomości od zespołu ds. kont Microsoft.",
    L"Trebuie să verificăm că această adresă de e-mail este a ta. Verificați-vă e-mailul pentru mesajul de la echipa de cont Microsoft.",
    L"Bu e-posta adresinin size ait olduğunu doğrulamamız gerekiyor. Microsoft hesap ekibinden gelen mesaj için e-postanızı kontrol edin."
};

static constexpr const wchar_t *kAC3TextUpdateAccountInformation[11] = {
    L"You need to update some info for your Microsoft account.",
    L"Devi aggiornare alcune informazioni per il tuo account Microsoft.",
    L"Necesita actualizar cierta información de su cuenta de Microsoft.",
    L"Vous devez mettre à jour certaines informations pour votre compte Microsoft.",
    L"Вам необходимо обновить некоторую информацию для вашей учетной записи Microsoft.",
    L"Você precisa atualizar algumas informações da sua conta da Microsoft.",
    L"Sie müssen einige Informationen für Ihr Microsoft-Konto aktualisieren.",
    L"U moet enkele gegevens voor uw Microsoft-account bijwerken.",
    L"Musisz zaktualizować niektóre informacje o swoim koncie Microsoft.",
    L"Trebuie să actualizați câteva informații pentru contul dvs. Microsoft.",
    L"Microsoft hesabınız için bazı bilgileri güncellemeniz gerekiyor."
};

static constexpr const wchar_t *kAC3TextAccountSetupIncomplete[11] = {
    L"Not complete",
    L"Non completo",
    L"No completo",
    L"Incomplet",
    L"Не завершено",
    L"Não completo",
    L"Nicht vollständig",
    L"Niet compleet",
    L"Niekompletny",
    L"Nu este complet",
    L"Tamamlanmadı"
};

static constexpr const wchar_t *kAC3TextVerifyAccountChanges[11] = {
    L"You need to verify changes to your Microsoft account.",
    L"Devi verificare le modifiche al tuo account Microsoft.",
    L"Debe verificar los cambios en su cuenta de Microsoft.",
    L"Vous devez vérifier les modifications apportées à votre compte Microsoft.",
    L"Вам необходимо подтвердить изменения в вашей учетной записи Microsoft.",
    L"Você precisa verificar as alterações em sua conta da Microsoft.",
    L"Sie müssen Änderungen an Ihrem Microsoft-Konto überprüfen.",
    L"U moet de wijzigingen in uw Microsoft-account verifiëren.",
    L"Musisz zweryfikować zmiany na swoim koncie Microsoft.",
    L"Trebuie să verificați modificările aduse contului dvs. Microsoft.",
    L"Microsoft hesabınızdaki değişiklikleri doğrulamanız gerekir."
};

static constexpr const wchar_t *kAC3TextVerifyToSyncPasswords[11] = {
    L"Your saved passwords for apps, websites, and networks won't sync until you verify your identity on this PC.",
    L"Le password salvate per app, siti Web e reti non verranno sincronizzate finché non verificherai la tua identità su questo PC.",
    L"Sus contraseñas guardadas para aplicaciones, sitios web y redes no se sincronizarán hasta que verifique su identidad en esta PC.",
    L"Vos mots de passe enregistrés pour les applications, les sites Web et les réseaux ne seront pas synchronisés tant que vous n'aurez pas vérifié votre identité sur ce PC.",
    L"Ваши сохраненные пароли для приложений, веб-сайтов и сетей не будут синхронизироваться, пока вы не подтвердите свою личность на этом компьютере.",
    L"Suas senhas salvas para aplicativos, sites e redes não serão sincronizadas até que você verifique sua identidade neste PC.",
    L"Ihre gespeicherten Passwörter für Apps, Websites und Netzwerke werden erst synchronisiert, wenn Sie Ihre Identität auf diesem PC überprüfen.",
    L"Je opgeslagen wachtwoorden voor apps, websites en netwerken worden pas gesynchroniseerd nadat je je identiteit op deze pc hebt geverifieerd.",
    L"Twoje zapisane hasła do aplikacji, stron internetowych i sieci nie zostaną zsynchronizowane, dopóki nie zweryfikujesz swojej tożsamości na tym komputerze.",
    L"Parolele salvate pentru aplicații, site-uri web și rețele nu se vor sincroniza până când nu vă verificați identitatea pe acest computer.",
    L"Uygulamalar, web siteleri ve ağlar için kayıtlı şifreleriniz, siz bu bilgisayarda kimliğinizi doğrulayana kadar senkronize edilmeyecektir."
};

static constexpr const wchar_t *kAC3TextPasswordRequiredForSync[11] = {
    L"You need to enter your most recent Microsoft account password to stay in sync.",
    L"È necessario inserire la password dell'account Microsoft più recente per rimanere sincronizzati.",
    L"Debe ingresar la contraseña de su cuenta de Microsoft más reciente para permanecer sincronizado.",
    L"Vous devez saisir le mot de passe de votre compte Microsoft le plus récent pour rester synchronisé.",
    L"Чтобы обеспечить синхронизацию, вам необходимо ввести последний пароль учетной записи Microsoft.",
    L"Você precisa inserir a senha mais recente da sua conta da Microsoft para permanecer sincronizado.",
    L"Sie müssen Ihr aktuelles Microsoft-Kontokennwort eingeben, um synchron zu bleiben.",
    L"U moet uw meest recente Microsoft-accountwachtwoord invoeren om gesynchroniseerd te blijven.",
    L"Aby zachować synchronizację, musisz wprowadzić najnowsze hasło do konta Microsoft.",
    L"Trebuie să introduceți cea mai recentă parolă a contului Microsoft pentru a rămâne sincronizat.",
    L"Senkronize kalmak için en yeni Microsoft hesabınızın şifresini girmeniz gerekir."
};

static constexpr const wchar_t *kAC3TextEnterMicrosoftAccountPassword[11] = {
    L"Enter your Microsoft account password",
    L"Inserisci la password del tuo account Microsoft",
    L"Ingrese la contraseña de su cuenta de Microsoft",
    L"Entrez le mot de passe de votre compte Microsoft",
    L"Введите пароль своей учетной записи Microsoft.",
    L"Digite a senha da sua conta Microsoft",
    L"Geben Sie Ihr Microsoft-Kontokennwort ein",
    L"Voer het wachtwoord van uw Microsoft-account in",
    L"Wprowadź hasło do swojego konta Microsoft",
    L"Introduceți parola contului Microsoft",
    L"Microsoft hesabınızın şifresini girin"
};

static constexpr const wchar_t *kAC3TextDeviceSoftwareRequired[11] = {
    L"One or more devices connected to your PC needs additional software to work properly.",
    L"Uno o più dispositivi collegati al PC necessitano di software aggiuntivo per funzionare correttamente.",
    L"Uno o más dispositivos conectados a su PC necesitan software adicional para funcionar correctamente.",
    L"Un ou plusieurs appareils connectés à votre PC nécessitent un logiciel supplémentaire pour fonctionner correctement.",
    L"Для правильной работы одного или нескольких устройств, подключенных к вашему ПК, требуется дополнительное программное обеспечение.",
    L"Um ou mais dispositivos conectados ao seu PC precisam de software adicional para funcionar corretamente.",
    L"Ein oder mehrere an Ihren PC angeschlossene Geräte benötigen zusätzliche Software, um ordnungsgemäß zu funktionieren.",
    L"Een of meer apparaten die op uw pc zijn aangesloten, hebben aanvullende software nodig om goed te kunnen werken.",
    L"Jedno lub więcej urządzeń podłączonych do komputera PC wymaga dodatkowego oprogramowania do prawidłowego działania.",
    L"Unul sau mai multe dispozitive conectate la computer au nevoie de software suplimentar pentru a funcționa corect.",
    L"Bilgisayarınıza bağlı bir veya daha fazla cihazın düzgün çalışması için ek yazılıma ihtiyaç vardır."
};

static constexpr const wchar_t *kAC3TextRemoveWorkFolderFiles[11] = {
    L"To fix this problem, remove the files from Work Folders. Open Work Folders for more information.",
    L"Per risolvere questo problema, rimuovere i file dalle cartelle di lavoro. Apri Cartelle di lavoro per ulteriori informazioni.",
    L"Para solucionar este problema, elimine los archivos de las carpetas de trabajo. Abra Carpetas de trabajo para obtener más información.",
    L"Pour résoudre ce problème, supprimez les fichiers des dossiers de travail. Ouvrez les dossiers de travail pour plus d'informations.",
    L"Чтобы решить эту проблему, удалите файлы из рабочих папок. Откройте рабочие папки для получения дополнительной информации.",
    L"Para corrigir esse problema, remova os arquivos das Pastas de Trabalho. Abra Pastas de Trabalho para obter mais informações.",
    L"Um dieses Problem zu beheben, entfernen Sie die Dateien aus den Arbeitsordnern. Weitere Informationen finden Sie in den Arbeitsordnern.",
    L"Om dit probleem op te lossen, verwijdert u de bestanden uit Werkmappen. Open Werkmappen voor meer informatie.",
    L"Aby rozwiązać ten problem, usuń pliki z folderów roboczych. Otwórz foldery robocze, aby uzyskać więcej informacji.",
    L"Pentru a remedia această problemă, eliminați fișierele din folderele de lucru. Deschideți Foldere de lucru pentru mai multe informații.",
    L"Bu sorunu çözmek için dosyaları Çalışma Klasörlerinden kaldırın. Daha fazla bilgi için Çalışma Klasörlerini açın."
};

static constexpr const wchar_t *kAC3TextCheckWorkFolders[11] = {
    L"Check Work Folders for problems",
    L"Controlla eventuali problemi di Cartelle di lavoro",
    L"Verifique las Carpetas de Trabajo en busca de problemas",
    L"Vérifiez les dossiers de travail pour détecter les problèmes.",
    L"Проверка рабочих папок на наличие проблем",
    L"Verifique se há problemas nas pastas de trabalho",
    L"Überprüfen Sie die Arbeitsordner auf Probleme",
    L"Controleer werkmappen op problemen",
    L"Sprawdź foldery robocze pod kątem problemów",
    L"Verificați folderele de lucru pentru probleme",
    L"Sorunlar için Çalışma Klasörlerini kontrol edin"
};

static constexpr const wchar_t *kAC3TextTwoLineInsertions = L"%1\n%2";

static constexpr const wchar_t *kAC3TextAdjacentInsertions = L"%1%2";

static constexpr const wchar_t *kAC3TextSecondInsertion = L"%2";

static constexpr const wchar_t *kAC3TextHealthCenterProviderName = L"Microsoft-Windows-HealthCenter\r\n";

static constexpr const wchar_t *kAC3TextTroubleshooting[11] = {
    L"Troubleshooting",
    L"Risoluzione dei problemi",
    L"Soluci\u00f3n de problemas",
    L"R\u00e9solution des probl\u00e8mes",
    L"\u0423\u0441\u0442\u0440\u0430\u043d\u0435\u043d\u0438\u0435 \u043d\u0435\u043f\u043e\u043b\u0430\u0434\u043e\u043a",
    L"Resolu\u00E7\u00E3o de Problemas",
    L"Problembehandlung",
    L"Probleemoplossing",
    L"Rozwi\u0105zywanie problem\u00F3w",
    L"Depanare",
    L"Sorun Giderme"
};

static const LocalizedText kStrings[] =
    {
        {1,
         {L"Status not available", L"Stato non disponibile", L"Estado no disponible",
          L"Statut non disponible", L"Статус недоступен", L"Estado não disponível",
          L"Status nicht verfügbar", L"Status niet beschikbaar", L"Stan niedostępny",
          L"Starea nu este disponibilă", L"Durum mevcut değil"}},
        {10,
     {kAC3SharedText[0].title,
      kAC3SharedText[1].title,
      kAC3SharedText[2].title,
      kAC3SharedText[3].title,
      kAC3SharedText[4].title,
      kAC3SharedText[5].title,
      kAC3SharedText[6].title,
      kAC3SharedText[7].title,
      kAC3SharedText[8].title,
      kAC3SharedText[9].title,
      kAC3SharedText[10].title}},
        {11,
         {L"New messages are available", L"Sono disponibili nuovi messaggi",
          L"Hay nuevos mensajes disponibles", L"De nouveaux messages sont disponibles",
          L"Доступны новые сообщения", L"Novas mensagens estão disponíveis",
          L"Neue Nachrichten sind verfügbar", L"Er zijn nieuwe berichten beschikbaar",
          L"Dostępne są nowe wiadomości", L"Sunt disponibile mesaje noi", L"Yeni mesajlar mevcut"}},
        {12,
     {L"Click to view messages about your computer.",
      L"Fare clic per visualizzare i messaggi relativi al computer.",
      L"Haga clic para ver los mensajes sobre el equipo.",
      L"Cliquez pour afficher les messages concernant votre ordinateur.",
      L"Щёлкните, чтобы просмотреть сообщения о состоянии компьютера.",
      L"Clique para ver as mensagens sobre o computador.",
      L"Klicken Sie hier, um Meldungen zu Ihrem Computer anzuzeigen.",
      L"Klik om berichten over uw computer te bekijken.",
      L"Kliknij, aby wyświetlić komunikaty dotyczące komputera.",
      L"Faceți clic pentru a vedea mesajele despre computer.",
      L"Bilgisayarınızla ilgili iletileri görüntülemek için tıklayın."}},
        {13,
         {L"View messages in Action Center", L"Visualizza i messaggi nel Centro operativo",
          L"Ver mensajes en el Centro de actividades",
          L"Afficher les messages dans le Centre de maintenance",
          L"Просмотреть сообщения в Центре поддержки", L"Ver mensagens no Centro de Ação",
          L"Meldungen im Wartungscenter anzeigen", L"Berichten in het Onderhoudscentrum weergeven",
          L"Wyświetl komunikaty w Centrum akcji", L"Vizualizați mesajele în Centrul de acțiune",
          L"İşlem Merkezi’ndeki iletileri görüntüle"}},
        {200,
     {L"Action Center flyout",
      L"Riquadro del Centro operativo",
      L"Panel del Centro de actividades",
      L"Volet du Centre de maintenance",
      L"Панель Центра поддержки",
      L"Painel do Centro de Ação",
      L"Wartungscenter-Fenster",
      L"Venster van het Onderhoudscentrum",
      L"Panel Centrum akcji",
      L"Panoul Centrului de acțiune",
      L"İşlem Merkezi açılır penceresi"}},
        {205,
         {L"Windows User Account Control Settings",
          L"Impostazioni di controllo dell'account utente di Windows",
          L"Configuración de control de cuentas de usuario de Windows",
          L"Paramètres de contrôle de compte d'utilisateur Windows",
          L"Настройки контроля учетных записей пользователей Windows",
          L"Configurações de controle de conta de usuário do Windows",
          L"Windows-Benutzerkontensteuerungseinstellungen",
          L"Instellingen voor Windows-gebruikersaccountbeheer",
          L"Ustawienia kontroli konta użytkownika systemu Windows",
          L"Setări de control al contului de utilizator Windows",
          L"Windows Kullanıcı Hesabı Denetimi Ayarları"}},
        {210,
     {kAC3SharedText[0].title,
      kAC3SharedText[1].title,
      kAC3SharedText[2].title,
      kAC3SharedText[3].title,
      kAC3SharedText[4].title,
      kAC3SharedText[5].title,
      kAC3SharedText[6].title,
      kAC3SharedText[7].title,
      kAC3SharedText[8].title,
      kAC3SharedText[9].title,
      kAC3SharedText[10].title}},
        {211,
     {kAC3SharedText[0].noIssues,
      kAC3SharedText[1].noIssues,
      kAC3SharedText[2].noIssues,
      kAC3SharedText[3].noIssues,
      kAC3SharedText[4].noIssues,
      kAC3SharedText[5].noIssues,
      kAC3SharedText[6].noIssues,
      kAC3SharedText[7].noIssues,
      kAC3SharedText[8].noIssues,
      kAC3SharedText[9].noIssues,
      kAC3SharedText[10].noIssues}},
        {212,
         {L"Solve PC issues: %1", L"Risolvi i problemi del PC: %1",
          L"Resolver problemas del equipo: %1", L"Résoudre les problèmes du PC : %1",
          L"Устранить проблемы с компьютером: %1", L"Resolver problemas do PC: %1",
          L"PC-Probleme beheben: %1", L"Problemen met de pc oplossen: %1",
          L"Rozwiąż problemy z komputerem: %1", L"Rezolvați problemele computerului: %1",
          L"Bilgisayar sorunlarını çözün: %1"}},
        {213,
     {kAC3TextSpacer,
      kAC3TextSpacer,
      kAC3TextSpacer,
      kAC3TextSpacer,
      kAC3TextSpacer,
      kAC3TextSpacer,
      kAC3TextSpacer,
      kAC3TextSpacer,
      kAC3TextSpacer,
      kAC3TextSpacer,
      kAC3TextSpacer}},
        {214,
     {kAC3SharedText[0].oneImportant,
      kAC3SharedText[1].oneImportant,
      kAC3SharedText[2].oneImportant,
      kAC3SharedText[3].oneImportant,
      kAC3SharedText[4].oneImportant,
      kAC3SharedText[5].oneImportant,
      kAC3SharedText[6].oneImportant,
      kAC3SharedText[7].oneImportant,
      kAC3SharedText[8].oneImportant,
      kAC3SharedText[9].oneImportant,
      kAC3SharedText[10].oneImportant}},
        {215,
         {L"%u important messages", L"%u messaggi importanti", L"%u mensajes importantes",
          L"%u messages importants", L"Важных сообщений: %u", L"%u mensagens importantes",
          L"%u wichtige Meldungen", L"%u belangrijke berichten", L"Ważne komunikaty: %u",
          L"%u mesaje importante", L"%u önemli ileti"}},
        {216,
     {kAC3TextSpacer,
      kAC3TextSpacer,
      kAC3TextSpacer,
      kAC3TextSpacer,
      kAC3TextSpacer,
      kAC3TextSpacer,
      kAC3TextSpacer,
      kAC3TextSpacer,
      kAC3TextSpacer,
      kAC3TextSpacer,
      kAC3TextSpacer}},
        {217,
         {L"1 message", L"1 messaggio", L"1 mensaje", L"1 message", L"1 сообщение", L"1 mensagem",
          L"1 Meldung", L"1 bericht", L"1 komunikat", L"1 mesaj", L"1 ileti"}},
        {218,
         {L"%u messages", L"%u messaggi", L"%u mensajes", L"%u messages", L"Сообщений: %u",
          L"%u mensagens", L"%u Meldungen", L"%u berichten", L"Komunikaty: %u", L"%u mesaje",
          L"%u ileti"}},
        {219,
         {L"%u total messages", L"%u messaggi in totale", L"%u mensajes en total",
          L"%u messages au total", L"Всего сообщений: %u", L"%u mensagens no total",
          L"Insgesamt %u Meldungen", L"%u berichten in totaal", L"Łącznie komunikatów: %u",
          L"%u mesaje în total", L"Toplam %u ileti"}},
        {220,
     {kAC3SharedText[0].open,
      kAC3SharedText[1].open,
      kAC3SharedText[2].open,
      kAC3SharedText[3].open,
      kAC3SharedText[4].open,
      kAC3SharedText[5].open,
      kAC3SharedText[6].open,
      kAC3SharedText[7].open,
      kAC3SharedText[8].open,
      kAC3SharedText[9].open,
      kAC3SharedText[10].open}},
        {230,
     {kAC3SharedText[0].description,
      kAC3SharedText[1].description,
      kAC3SharedText[2].description,
      kAC3SharedText[3].description,
      kAC3SharedText[4].description,
      kAC3SharedText[5].description,
      kAC3SharedText[6].description,
      kAC3SharedText[7].description,
      kAC3SharedText[8].description,
      kAC3SharedText[9].description,
      kAC3SharedText[10].description}},
        {240,
     {kAC3TextSpacer,
      kAC3TextSpacer,
      kAC3TextSpacer,
      kAC3TextSpacer,
      kAC3TextSpacer,
      kAC3TextSpacer,
      kAC3TextSpacer,
      kAC3TextSpacer,
      kAC3TextSpacer,
      kAC3TextSpacer,
      kAC3TextSpacer}},
        {241,
     {L" (Important)",
      L" (Importante)",
      L" (Importante)",
      L" (Important)",
      L" (Важно)",
      L" (Importante)",
      L" (Wichtig)",
      L" (Belangrijk)",
      L" (Ważne)",
      L" (Important)",
      L" (Önemli)"}},
        {242,
         {L"Good", L"Buono", L"Bueno", L"Bien", L"Хорошо", L"Bom", L"Gut", L"Goed", L"Dobrze",
          L"Bun", L"İyi"}},
        {243,
     {kAC3TextTwoLineInsertions,
      kAC3TextTwoLineInsertions,
      kAC3TextTwoLineInsertions,
      kAC3TextTwoLineInsertions,
      kAC3TextTwoLineInsertions,
      kAC3TextTwoLineInsertions,
      kAC3TextTwoLineInsertions,
      kAC3TextTwoLineInsertions,
      kAC3TextTwoLineInsertions,
      kAC3TextTwoLineInsertions,
      kAC3TextTwoLineInsertions}},
        {244,
     {kAC3TextAdjacentInsertions,
      kAC3TextAdjacentInsertions,
      kAC3TextAdjacentInsertions,
      kAC3TextAdjacentInsertions,
      kAC3TextAdjacentInsertions,
      kAC3TextAdjacentInsertions,
      kAC3TextAdjacentInsertions,
      kAC3TextAdjacentInsertions,
      kAC3TextAdjacentInsertions,
      kAC3TextAdjacentInsertions,
      kAC3TextAdjacentInsertions}},
        {245,
         {L"Action Center is working", L"Il Centro operativo funziona correttamente",
          L"El Centro de actividades funciona correctamente",
          L"Le Centre de maintenance fonctionne correctement",
          L"Центр поддержки работает правильно", L"O Centro de Ação está a funcionar corretamente",
          L"Das Wartungscenter funktioniert ordnungsgemäß", L"Het Onderhoudscentrum werkt correct",
          L"Centrum akcji działa prawidłowo", L"Centrul de acțiune funcționează corect",
          L"İşlem Merkezi düzgün çalışıyor"}},
        {1000,
         {L"Backup", L"Backup", L"Copia de seguridad", L"Sauvegarde", L"Резервное копирование",
          L"Cópia de segurança", L"Sicherung", L"Back-up", L"Kopia zapasowa", L"Copiere de rezervă",
          L"Yedekleme"}},
        {1001,
         {L"Not set up", L"Non configurato", L"Sin configurar", L"Non configuré", L"Не настроено",
          L"Não configurado", L"Nicht eingerichtet", L"Niet ingesteld", L"Nie skonfigurowano",
          L"Neconfigurat", L"Yapılandırılmadı"}},
        {1002,
         {L"Check your network credentials", L"Controlla le credenziali di rete",
          L"Verifique sus credenciales de red",
          L"Vérifiez vos informations d'identification réseau",
          L"Проверьте свои сетевые учетные данные", L"Verifique suas credenciais de rede",
          L"Überprüfen Sie Ihre Netzwerkanmeldeinformationen", L"Controleer uw netwerkgegevens",
          L"Sprawdź poświadczenia sieciowe", L"Verificați acreditările de rețea",
          L"Ağ kimlik bilgilerinizi kontrol edin"}},
        {1003,
     {kAC3TextBackupFiles[0],
      kAC3TextBackupFiles[1],
      kAC3TextBackupFiles[2],
      kAC3TextBackupFiles[3],
      kAC3TextBackupFiles[4],
      kAC3TextBackupFiles[5],
      kAC3TextBackupFiles[6],
      kAC3TextBackupFiles[7],
      kAC3TextBackupFiles[8],
      kAC3TextBackupFiles[9],
      kAC3TextBackupFiles[10]}},
        {1004,
         {L"Check your backup", L"Controlla il backup", L"Comprobar la copia de seguridad",
          L"Vérifiez votre sauvegarde", L"Проверьте свою резервную копию",
          L"Verificar a cópia de segurança", L"Überprüfen Sie Ihr Backup", L"Controleer uw back-up",
          L"Sprawdź kopię zapasową", L"Verificați copia de rezervă",
          L"Yedeklemenizi kontrol edin"}},
        {1005,
     {L"Create a new, full backup",
      L"Crea un nuovo backup completo",
      L"Crear una nueva copia de seguridad completa",
      L"Créer une nouvelle sauvegarde complète",
      L"Создать новую полную резервную копию",
      L"Criar uma nova cópia de segurança completa",
      L"Neue vollständige Sicherung erstellen",
      L"Een nieuwe volledige back-up maken",
      L"Utwórz nową pełną kopię zapasową",
      L"Creați o copie de rezervă completă nouă",
      L"Yeni bir tam yedekleme oluştur"}},
        {1006,
         {L"Backup succeeded", L"Il backup è riuscito", L"Copia de seguridad exitosa",
          L"Sauvegarde réussie", L"Резервное копирование выполнено успешно",
          L"Cópia de segurança concluída com êxito", L"Die Sicherung war erfolgreich",
          L"Back-up gelukt", L"Tworzenie kopii zapasowej powiodło się",
          L"Copierea de rezervă a reușit", L"Yedekleme başarılı oldu"}},
        {1007,
     {L"Change backup location",
      L"Cambia il percorso del backup",
      L"Cambiar la ubicación de la copia de seguridad",
      L"Modifier l’emplacement de sauvegarde",
      L"Изменить расположение резервной копии",
      L"Alterar a localização da cópia de segurança",
      L"Sicherungsort ändern",
      L"Back-uplocatie wijzigen",
      L"Zmień lokalizację kopii zapasowej",
      L"Schimbați locația copiei de rezervă",
      L"Yedekleme konumunu değiştir"}},
        {1008,
         {L"Check backup disk space", L"Controlla lo spazio sul disco di backup",
          L"Comprobar el espacio disponible en el disco de copia de seguridad",
          L"Vérifier l’espace disponible sur le disque de sauvegarde",
          L"Проверить свободное место на диске для резервных копий",
          L"Verificar o espaço disponível no disco da cópia de segurança",
          L"Verfügbaren Speicherplatz auf dem Sicherungslaufwerk überprüfen",
          L"Beschikbare ruimte op het back-upstation controleren",
          L"Sprawdź wolne miejsce na dysku kopii zapasowej",
          L"Verificați spațiul disponibil pe discul destinat copiilor de rezervă",
          L"Yedekleme diskindeki kullanılabilir alanı denetleyin"}},
        {1009,
     {kAC3TextCheckBackupSettings[0],
      kAC3TextCheckBackupSettings[1],
      kAC3TextCheckBackupSettings[2],
      kAC3TextCheckBackupSettings[3],
      kAC3TextCheckBackupSettings[4],
      kAC3TextCheckBackupSettings[5],
      kAC3TextCheckBackupSettings[6],
      kAC3TextCheckBackupSettings[7],
      kAC3TextCheckBackupSettings[8],
      kAC3TextCheckBackupSettings[9],
      kAC3TextCheckBackupSettings[10]}},
        {1010,
         {L"Backup in progress", L"Backup in corso", L"Copia de seguridad en curso",
          L"Sauvegarde en cours", L"Выполняется резервное копирование",
          L"Cópia de segurança em curso", L"Sicherung läuft", L"Back-up wordt uitgevoerd",
          L"Tworzenie kopii zapasowej w toku", L"Copiere de rezervă în curs",
          L"Yedekleme devam ediyor"}},
        {1011,
     {kAC3TextBackupFiles[0],
      kAC3TextBackupFiles[1],
      kAC3TextBackupFiles[2],
      kAC3TextBackupFiles[3],
      kAC3TextBackupFiles[4],
      kAC3TextBackupFiles[5],
      kAC3TextBackupFiles[6],
      kAC3TextBackupFiles[7],
      kAC3TextBackupFiles[8],
      kAC3TextBackupFiles[9],
      kAC3TextBackupFiles[10]}},
        {1012,
     {kAC3TextBackupFiles[0],
      kAC3TextBackupFiles[1],
      kAC3TextBackupFiles[2],
      kAC3TextBackupFiles[3],
      kAC3TextBackupFiles[4],
      kAC3TextBackupFiles[5],
      kAC3TextBackupFiles[6],
      kAC3TextBackupFiles[7],
      kAC3TextBackupFiles[8],
      kAC3TextBackupFiles[9],
      kAC3TextBackupFiles[10]}},
        {1013,
     {kAC3TextCheckBackupSettings[0],
      kAC3TextCheckBackupSettings[1],
      kAC3TextCheckBackupSettings[2],
      kAC3TextCheckBackupSettings[3],
      kAC3TextCheckBackupSettings[4],
      kAC3TextCheckBackupSettings[5],
      kAC3TextCheckBackupSettings[6],
      kAC3TextCheckBackupSettings[7],
      kAC3TextCheckBackupSettings[8],
      kAC3TextCheckBackupSettings[9],
      kAC3TextCheckBackupSettings[10]}},
        {1014,
     {kAC3TextBackupFiles[0],
      kAC3TextBackupFiles[1],
      kAC3TextBackupFiles[2],
      kAC3TextBackupFiles[3],
      kAC3TextBackupFiles[4],
      kAC3TextBackupFiles[5],
      kAC3TextBackupFiles[6],
      kAC3TextBackupFiles[7],
      kAC3TextBackupFiles[8],
      kAC3TextBackupFiles[9],
      kAC3TextBackupFiles[10]}},
        {1015,
         {L"Backup is not being monitored", L"Il backup non viene monitorato",
          L"La copia de seguridad no está siendo monitoreada",
          L"La sauvegarde n'est pas surveillée", L"Резервное копирование не отслеживается.",
          L"A cópia de segurança não está a ser monitorizada",
          L"Die Sicherung wird nicht überwacht", L"Back-up wordt niet bewaakt",
          L"Kopia zapasowa nie jest monitorowana", L"Copierea de rezervă nu este monitorizată",
          L"Yedekleme izlenmiyor"}},
        {1016,
     {kAC3TextCheckBackupSettings[0],
      kAC3TextCheckBackupSettings[1],
      kAC3TextCheckBackupSettings[2],
      kAC3TextCheckBackupSettings[3],
      kAC3TextCheckBackupSettings[4],
      kAC3TextCheckBackupSettings[5],
      kAC3TextCheckBackupSettings[6],
      kAC3TextCheckBackupSettings[7],
      kAC3TextCheckBackupSettings[8],
      kAC3TextCheckBackupSettings[9],
      kAC3TextCheckBackupSettings[10]}},
        {1017,
         {L"Insert removable media", L"Inserire il supporto rimovibile",
          L"Insertar medios extraíbles", L"Insérer un support amovible",
          L"Вставьте съемный носитель", L"Inserir suporte de dados amovível",
          L"Wechseldatenträger einlegen", L"Plaats verwijderbare media", L"Włóż nośnik wymienny",
          L"Introduceți suporturi detașabile", L"Çıkarılabilir medyayı takın"}},
        {1018,
     {kAC3TextCheckBackupSettings[0],
      kAC3TextCheckBackupSettings[1],
      kAC3TextCheckBackupSettings[2],
      kAC3TextCheckBackupSettings[3],
      kAC3TextCheckBackupSettings[4],
      kAC3TextCheckBackupSettings[5],
      kAC3TextCheckBackupSettings[6],
      kAC3TextCheckBackupSettings[7],
      kAC3TextCheckBackupSettings[8],
      kAC3TextCheckBackupSettings[9],
      kAC3TextCheckBackupSettings[10]}},
        {1019,
         {L"Check your backup results", L"Controlla i risultati del backup",
          L"Verifique los resultados de su copia de seguridad",
          L"Vérifiez les résultats de votre sauvegarde",
          L"Проверьте результаты резервного копирования.",
          L"Verificar os resultados da cópia de segurança",
          L"Überprüfen Sie Ihre Sicherungsergebnisse", L"Controleer uw back-upresultaten",
          L"Sprawdź wyniki tworzenia kopii zapasowych", L"Verificați rezultatele copiei de rezervă",
          L"Yedekleme sonuçlarınızı kontrol edin"}},
        {1031,
         {L"Your files are not being backed up.", L"Non viene eseguito il backup dei file.",
          L"No se están realizando copias de seguridad de sus archivos.",
          L"Vos fichiers ne sont pas sauvegardés.",
          L"Резервное копирование ваших файлов не выполняется.",
          L"Seus arquivos não estão sendo copiados.", L"Ihre Dateien werden nicht gesichert.",
          L"Er wordt geen back-up gemaakt van uw bestanden.",
          L"Kopia zapasowa Twoich plików nie jest tworzona.",
          L"Nu se face backup pentru fișierele dvs.", L"Dosyalarınız yedeklenmiyor."}},
        {1032,
         {L"Your network user name or password has expired.\nBackup date: %2",
          L"Il nome utente o la password della rete sono scaduti.\nData del backup: %2",
          L"Su nombre de usuario o contraseña de red ha caducado.\nFecha de copia de seguridad:%2",
          L"Votre nom d'utilisateur ou mot de passe réseau a expiré.\nDate de sauvegarde :%2",
          L"Срок действия вашего сетевого имени пользователя или пароля истек.\nДата резервного копирования:%2",
          L"Seu nome de usuário ou senha de rede expirou.\nData de backup:%2",
          L"Ihr Netzwerkbenutzername oder Ihr Netzwerkkennwort ist abgelaufen.\nSicherungsdatum:%2",
          L"Uw netwerkgebruikersnaam of wachtwoord is verlopen.\nBack-updatum:%2",
          L"Twoja nazwa użytkownika sieci lub hasło wygasło.\nData kopii zapasowej:%2",
          L"Numele de utilizator sau parola dvs. de rețea a expirat.\nData copiei de rezervă:%2",
          L"Ağ kullanıcı adınızın veya şifrenizin süresi doldu.\nYedekleme tarihi:%2"}},
        {1033,
         {L"The last scheduled backup did not run.",
          L"L'ultimo backup pianificato non è stato eseguito.",
          L"La última copia de seguridad programada no se ejecutó.",
          L"La dernière sauvegarde planifiée n'a pas été exécutée.",
          L"Последнее запланированное резервное копирование не было выполнено.",
          L"O último backup agendado não foi executado.",
          L"Die letzte geplante Sicherung wurde nicht ausgeführt.",
          L"De laatste geplande back-up is niet uitgevoerd.",
          L"Ostatnia zaplanowana kopia zapasowa nie została uruchomiona.",
          L"Ultima copie de rezervă programată nu a rulat.",
          L"Son zamanlanmış yedekleme çalışmadı."}},
        {1034,
         {L"The last backup did not complete successfully.\nBackup date: %2",
          L"L'ultimo backup non è stato completato con successo.\nData del backup: %2",
          L"La última copia de seguridad no se completó correctamente.\nFecha de copia de seguridad:%2",
          L"La dernière sauvegarde ne s'est pas terminée correctement.\nDate de sauvegarde :%2",
          L"Последнее резервное копирование не завершилось успешно.\nДата резервного копирования:%2",
          L"O último backup não foi concluído com sucesso.\nData de backup:%2",
          L"Die letzte Sicherung wurde nicht erfolgreich abgeschlossen.\nSicherungsdatum:%2",
          L"De laatste back-up is niet succesvol voltooid.\nBack-updatum:%2",
          L"Ostatnia kopia zapasowa nie została ukończona pomyślnie.\nData kopii zapasowej:%2",
          L"Ultima copie de rezervă nu s-a finalizat cu succes.\nData copiei de rezervă:%2",
          L"Son yedekleme başarıyla tamamlanmadı.\nYedekleme tarihi:%2"}},
        {1035,
         {L"To save disk space, only files that are new or have changed since the last backup are backed up. You should create a new, full backup from time to time in case your old backups are lost or corrupted.",
          L"Per risparmiare spazio su disco, viene eseguito il backup solo dei file nuovi o modificati dopo l’ultimo backup. È consigliabile creare periodicamente un nuovo backup completo, nel caso in cui i backup precedenti vengano persi o danneggiati.",
          L"Para ahorrar espacio en disco, sólo se realiza una copia de seguridad de los archivos que son nuevos o que han cambiado desde la última copia de seguridad. Debe crear una copia de seguridad nueva y completa de vez en cuando en caso de que sus copias de seguridad anteriores se pierdan o se dañen.", L"Pour économiser de l'espace disque, seuls les fichiers nouveaux ou modifiés depuis la dernière sauvegarde sont sauvegardés. Vous devez créer une nouvelle sauvegarde complète de temps en temps au cas où vos anciennes sauvegardes seraient perdues ou corrompues.", L"Для экономии дискового пространства копируются только файлы, которые являются новыми или изменились с момента последнего резервного копирования. Время от времени вам следует создавать новую полную резервную копию на случай, если ваши старые резервные копии будут потеряны или повреждены.", L"Para economizar espaço em disco, apenas os arquivos novos ou que foram alterados desde o último backup são copiados. Você deve criar um backup novo e completo de tempos em tempos, caso seus backups antigos sejam perdidos ou corrompidos.", L"Um Speicherplatz zu sparen, werden nur Dateien gesichert, die neu sind oder seit der letzten Sicherung geändert wurden. Sie sollten von Zeit zu Zeit ein neues, vollständiges Backup erstellen, für den Fall, dass Ihre alten Backups verloren gehen oder beschädigt werden.", L"Om schijfruimte te besparen wordt alleen een back-up gemaakt van bestanden die nieuw zijn of zijn gewijzigd sinds de laatste back-up. U moet van tijd tot tijd een nieuwe, volledige back-up maken voor het geval uw oude back-ups verloren gaan of beschadigd raken.", L"Aby zaoszczędzić miejsce na dysku, tworzone są kopie zapasowe tylko plików, które są nowe lub uległy zmianie od czasu utworzenia ostatniej kopii zapasowej. Od czasu do czasu należy utworzyć nową, pełną kopię zapasową na wypadek utraty lub uszkodzenia starych kopii zapasowych.", L"Pentru a economisi spațiu pe disc, numai fișierele care sunt noi sau care s-au modificat de la ultima copie de rezervă sunt salvate. Ar trebui să creați o copie de rezervă nouă, completă din când în când, în cazul în care vechile copii de siguranță sunt pierdute sau corupte.",
          L"Disk alanından tasarruf etmek için yalnızca yeni olan veya son yedeklemeden bu yana değişen dosyalar yedeklenir. Eski yedeklerinizin kaybolması veya bozulması ihtimaline karşı zaman zaman yeni, tam bir yedek oluşturmalısınız."}},
        {1036,
         {L"Backup date: %2", L"Data del backup: %2", L"Fecha de copia de seguridad:%2",
          L"Date de sauvegarde :%2", L"Дата резервного копирования:%2", L"Data de backup:%2",
          L"Backup-Datum:%2", L"Back-updatum:%2", L"Data kopii zapasowej:%2",
          L"Data copiei de rezervă:%2", L"Yedekleme tarihi:%2"}},
        {1037,
         {L"The disk that your backup is saved on is about to fail.",
          L"Il disco su cui è salvato il backup sta per guastarsi.",
          L"El disco en el que se guarda su copia de seguridad está a punto de fallar.",
          L"Le disque sur lequel votre sauvegarde est enregistrée est sur le point de tomber en panne.",
          L"Диск, на котором сохранена ваша резервная копия, скоро выйдет из строя.",
          L"O disco em que seu backup está salvo está prestes a falhar.",
          L"Die Festplatte, auf der Ihr Backup gespeichert ist, steht kurz vor dem Ausfall.",
          L"De schijf waarop uw back-up is opgeslagen, staat op het punt defect te raken.",
          L"Dysk, na którym zapisana jest kopia zapasowa, wkrótce ulegnie awarii.",
          L"Discul pe care este salvat backup-ul este pe cale să eșueze.",
          L"Yedeklemenizin kayıtlı olduğu disk arızalanmak üzere."}},
        {1038,
         {L"The disk that your backup is saved on doesn't have enough free space.\nBackup date: %2",
          L"Il disco su cui è salvato il backup non ha abbastanza spazio libero.\nData del backup: %2",
          L"El disco en el que se guarda la copia de seguridad no tiene suficiente espacio libre.\nFecha de copia de seguridad:%2",
          L"Le disque sur lequel votre sauvegarde est enregistrée ne dispose pas de suffisamment d'espace libre.\nDate de sauvegarde :%2",
          L"На диске, на котором сохранена резервная копия, недостаточно свободного места.\nДата резервного копирования:%2",
          L"O disco onde seu backup está salvo não tem espaço livre suficiente.\nData de backup:%2",
          L"Auf der Festplatte, auf der Ihr Backup gespeichert ist, ist nicht genügend freier Speicherplatz vorhanden.\nSicherungsdatum:%2",
          L"De schijf waarop uw back-up is opgeslagen, heeft niet voldoende vrije ruimte.\nBack-updatum:%2",
          L"Na dysku, na którym zapisana jest kopia zapasowa, nie ma wystarczającej ilości wolnego miejsca.\nData kopii zapasowej:%2",
          L"Discul pe care este salvată copia de rezervă nu are suficient spațiu liber.\nData copiei de rezervă:%2",
          L"Yedeklemenizin kaydedildiği diskte yeterli boş alan yok.\nYedekleme tarihi:%2"}},
        {1039,
         {L"Backup completed but one of the drives was skipped.\nBackup date: %2",
          L"Backup completato ma una delle unità è stata saltata.\nData del backup: %2",
          L"La copia de seguridad se completó pero se omitió una de las unidades.\nFecha de copia de seguridad:%2",
          L"Sauvegarde terminée mais l'un des lecteurs a été ignoré.\nDate de sauvegarde :%2",
          L"Резервное копирование завершено, но один из дисков был пропущен.\nДата резервного копирования:%2",
          L"Backup concluído, mas uma das unidades foi ignorada.\nData de backup:%2",
          L"Sicherung abgeschlossen, aber eines der Laufwerke wurde übersprungen.\nSicherungsdatum:%2",
          L"De back-up is voltooid, maar een van de schijven is overgeslagen.\nBack-updatum:%2",
          L"Kopia zapasowa została ukończona, ale jeden z dysków został pominięty.\nData kopii zapasowej:%2",
          L"Backup finalizat, dar una dintre unități a fost omisă.\nData copiei de rezervă:%2",
          L"Yedekleme tamamlandı ancak sürücülerden biri atlandı.\nYedekleme tarihi:%2"}},
        {1040,
         {L"Windows Backup is running", L"Il backup di Windows è in esecuzione",
          L"La copia de seguridad de Windows se está ejecutando",
          L"La sauvegarde Windows est en cours d'exécution",
          L"Резервное копирование Windows запущено.", L"O Backup do Windows está em execução",
          L"Windows Backup läuft", L"Windows Backup is actief",
          L"Kopia zapasowa systemu Windows jest uruchomiona", L"Windows Backup rulează",
          L"Windows Yedekleme çalışıyor"}},
        {1041,
         {L"The last backup was cancelled.\nBackup date: %2",
          L"L'ultimo backup è stato annullato.\nData del backup: %2",
          L"La última copia de seguridad fue cancelada.\nFecha de copia de seguridad:%2",
          L"La dernière sauvegarde a été annulée.\nDate de sauvegarde :%2",
          L"Последнее резервное копирование было отменено.\nДата резервного копирования:%2",
          L"O último backup foi cancelado.\nData de backup:%2",
          L"Die letzte Sicherung wurde abgebrochen.\nSicherungsdatum:%2",
          L"De laatste back-up is geannuleerd.\nBack-updatum:%2",
          L"Ostatnia kopia zapasowa została anulowana.\nData kopii zapasowej:%2",
          L"Ultima copie de rezervă a fost anulată.\nData copiei de rezervă:%2",
          L"Son yedekleme iptal edildi.\nYedekleme tarihi:%2"}},
        {1042,
         {L"At least %2 days have passed since your last backup.",
          L"Sono trascorsi almeno %2 giorni dall'ultimo backup.",
          L"Han pasado al menos%2días desde su última copia de seguridad.",
          L"Au moins%2jours se sont écoulés depuis votre dernière sauvegarde.",
          L"С момента вашего последнего резервного копирования прошло не менее%2дней.",
          L"Pelo menos%2dias se passaram desde seu último backup.",
          L"Seit Ihrem letzten Backup sind mindestens%2Tage vergangen.",
          L"Er zijn ten minste%2dagen verstreken sinds uw laatste back-up.",
          L"Od ostatniej kopii zapasowej minęło co najmniej dni%2.",
          L"Au trecut cel puțin%2zile de la ultima copie de rezervă.",
          L"Son yedeklemenizden bu yana en az%2gün geçti."}},
        {1043,
         {L"Windows cannot find the disk or network location where your backups are being saved.\nBackup date: %2", L"Windows non riesce a trovare il disco o il percorso di rete in cui vengono salvati i backup.\nData del backup: %2", L"Windows no puede encontrar el disco o la ubicación de red donde se guardan sus copias de seguridad.\nFecha de copia de seguridad:%2", L"Windows ne parvient pas à trouver l'emplacement disque ou réseau où vos sauvegardes sont enregistrées.\nDate de sauvegarde :%2", L"Windows не может найти диск или сетевое местоположение, где сохраняются ваши резервные копии.\nДата резервного копирования:%2",
          L"O Windows não consegue encontrar o disco ou local de rede onde seus backups estão sendo salvos.\nData de backup:%2",
          L"Windows kann die Festplatte oder den Netzwerkspeicherort, auf dem Ihre Backups gespeichert werden, nicht finden.\nSicherungsdatum:%2",
          L"Windows kan de schijf of netwerklocatie niet vinden waar uw back-ups worden opgeslagen.\nBack-updatum:%2",
          L"System Windows nie może znaleźć dysku ani lokalizacji sieciowej, w której zapisywane są kopie zapasowe.\nData kopii zapasowej:%2",
          L"Windows nu poate găsi discul sau locația de rețea în care sunt salvate copiile de rezervă.\nData copiei de rezervă:%2",
          L"Windows, yedeklemelerinizin kaydedildiği diski veya ağ konumunu bulamıyor.\nYedekleme tarihi:%2"}},
        {1044,
         {L"Your last backup did not complete successfully. Your files have not been backed up.\nBackup date: %2",
          L"L’ultimo backup non è stato completato correttamente. Non è stato eseguito il backup dei file.\nData del backup: %2",
          L"Su última copia de seguridad no se completó correctamente. No se ha realizado una copia de seguridad de sus archivos.\nFecha de copia de seguridad:%2",
          L"Votre dernière sauvegarde ne s'est pas terminée avec succès. Vos fichiers n'ont pas été sauvegardés.\nDate de sauvegarde :%2",
          L"Ваше последнее резервное копирование не удалось завершить. Резервные копии ваших файлов не были сохранены.\nДата резервного копирования:%2",
          L"Seu último backup não foi concluído com sucesso. Seus arquivos não foram copiados.\nData de backup:%2",
          L"Ihre letzte Sicherung wurde nicht erfolgreich abgeschlossen. Ihre Dateien wurden nicht gesichert.\nSicherungsdatum:%2",
          L"Uw laatste back-up is niet succesvol voltooid. Er is geen back-up gemaakt van uw bestanden.\nBack-updatum:%2",
          L"Ostatnia kopia zapasowa nie została ukończona pomyślnie. Kopia zapasowa Twoich plików nie została utworzona.\nData kopii zapasowej:%2",
          L"Ultima dvs. copie de rezervă nu s-a finalizat cu succes. Nu s-a făcut backup pentru fișierele dvs.\nData copiei de rezervă:%2",
          L"Son yedeklemeniz başarıyla tamamlanmadı. Dosyalarınız yedeklenmedi.\nYedekleme tarihi:%2"}},
        {1045,
         {L"Monitoring Windows Backup through Action Center has been turned off by an administrator or another program.",
          L"Il monitoraggio di Backup di Windows tramite il Centro operativo è stato disattivato da un amministratore o da un altro programma.",
          L"Un administrador u otro programa ha desactivado la supervisión de la copia de seguridad de Windows a través del Centro de actividades.",
          L"La surveillance de la sauvegarde Windows via le Centre d'action a été désactivée par un administrateur ou un autre programme.",
          L"Мониторинг резервного копирования Windows через Центр действий был отключен администратором или другой программой.",
          L"O monitoramento do Backup do Windows através do Action Center foi desativado por um administrador ou outro programa.",
          L"Die Überwachung der Windows-Sicherung über das Action Center wurde von einem Administrator oder einem anderen Programm deaktiviert.",
          L"Het monitoren van Windows Backup via Action Center is uitgeschakeld door een beheerder of een ander programma.",
          L"Monitorowanie kopii zapasowej systemu Windows za pośrednictwem Centrum akcji zostało wyłączone przez administratora lub inny program.",
          L"Monitorizarea Windows Backup prin Centrul de acțiuni a fost dezactivată de un administrator sau de un alt program.",
          L"Windows Yedekleme'nin Eylem Merkezi aracılığıyla izlenmesi bir yönetici veya başka bir program tarafından kapatıldı."}},
        {1046,
         {L"Your system settings have been restored to an earlier point in time. We recommend that you review your backup settings.",
          L"Le impostazioni di sistema sono state ripristinate a un momento precedente. È consigliabile controllare le impostazioni di backup.", L"La configuración de su sistema se ha restaurado a un momento anterior. Le recomendamos que revise la configuración de su copia de seguridad.",
          L"Les paramètres de votre système ont été restaurés à un moment antérieur. Nous vous recommandons de revoir vos paramètres de sauvegarde.",
          L"Настройки вашей системы были восстановлены на более ранний момент времени. Мы рекомендуем вам просмотреть настройки резервного копирования.",
          L"As configurações do seu sistema foram restauradas para um momento anterior. Recomendamos que você revise suas configurações de backup.",
          L"Ihre Systemeinstellungen wurden auf einen früheren Zeitpunkt zurückgesetzt. Wir empfehlen Ihnen, Ihre Backup-Einstellungen zu überprüfen.",
          L"Uw systeeminstellingen zijn hersteld naar een eerder tijdstip. We raden u aan uw back-upinstellingen te controleren.",
          L"Ustawienia systemu zostały przywrócone do wcześniejszego stanu. Zalecamy sprawdzenie ustawień kopii zapasowych.",
          L"Setările sistemului dvs. au fost restaurate la un moment anterior. Vă recomandăm să verificați setările de backup.",
          L"Sistem ayarlarınız daha önceki bir zamana geri yüklendi. Yedekleme ayarlarınızı gözden geçirmenizi öneririz."}},
        {1047,
         {L"Windows backup needs a CD\\DVD or USB drive to continue.",
          L"Per continuare, Backup di Windows richiede un CD/DVD o un’unità USB.",
          L"La copia de seguridad de Windows necesita un CD\\DVD o una unidad USB para continuar.",
          L"La sauvegarde Windows nécessite un CD\\DVD ou une clé USB pour continuer.",
          L"Для продолжения резервного копирования Windows требуется CD\\DVD или USB-накопитель.",
          L"O backup do Windows precisa de um CD\\DVD ou unidade USB para continuar.",
          L"Die Windows-Sicherung benötigt zum Fortfahren eine CD/DVD oder ein USB-Laufwerk.",
          L"Windows-back-up heeft een cd\\dvd- of USB-station nodig om door te gaan.",
          L"Do kontynuowania tworzenia kopii zapasowej systemu Windows potrzebny jest napęd CD\\DVD lub USB.",
          L"Backup-ul Windows necesită un CD\\DVD sau o unitate USB pentru a continua.",
          L"Windows yedeklemesinin devam etmesi için bir CD\\DVD veya USB sürücüsü gerekir."}},
        {1048,
         {L"Your computer has been restored to an earlier point in time. As a result, your backup settings might be out of date.",
          L"Il computer è stato ripristinato a un momento precedente. Le impostazioni di backup potrebbero quindi non essere aggiornate.",
          L"Su computadora ha sido restaurada a un momento anterior. Como resultado, es posible que la configuración de su copia de seguridad no esté actualizada.",
          L"Votre ordinateur a été restauré à un moment antérieur. Par conséquent, vos paramètres de sauvegarde peuvent être obsolètes.",
          L"Ваш компьютер был восстановлен до более раннего момента времени. В результате настройки резервного копирования могут устареть.",
          L"Seu computador foi restaurado para um momento anterior. Como resultado, suas configurações de backup podem estar desatualizadas.",
          L"Ihr Computer wurde auf einen früheren Zeitpunkt zurückgesetzt. Daher sind Ihre Sicherungseinstellungen möglicherweise veraltet.",
          L"Uw computer is hersteld naar een eerder tijdstip. Als gevolg hiervan zijn uw back-upinstellingen mogelijk verouderd.",
          L"Twój komputer został przywrócony do wcześniejszego stanu. W rezultacie ustawienia kopii zapasowej mogą być nieaktualne.",
          L"Computerul dvs. a fost restaurat la un moment anterior. Ca urmare, setările dvs. de rezervă ar putea fi învechite.",
          L"Bilgisayarınız daha önceki bir zamana geri yüklendi. Sonuç olarak yedekleme ayarlarınız güncel olmayabilir."}},
        {1049,
         {L"Your computer has been upgraded to a new version of Windows. As a result you need to re-configure your backup settings.",
          L"Il computer è stato aggiornato a una nuova versione di Windows. È quindi necessario riconfigurare le impostazioni di backup.",
          L"Su computadora se ha actualizado a una nueva versión de Windows. Como resultado, necesita volver a configurar sus ajustes de copia de seguridad.",
          L"Votre ordinateur a été mis à niveau vers une nouvelle version de Windows. En conséquence, vous devez reconfigurer vos paramètres de sauvegarde.",
          L"Ваш компьютер обновлен до новой версии Windows. В результате вам необходимо заново настроить параметры резервного копирования.",
          L"Seu computador foi atualizado para uma nova versão do Windows. Como resultado, você precisa reconfigurar suas configurações de backup.",
          L"Ihr Computer wurde auf eine neue Version von Windows aktualisiert. Daher müssen Sie Ihre Backup-Einstellungen neu konfigurieren.",
          L"Uw computer is geüpgraded naar een nieuwe versie van Windows. Als gevolg hiervan moet u uw back-upinstellingen opnieuw configureren.",
          L"Twój komputer został zaktualizowany do nowej wersji systemu Windows. W rezultacie musisz ponownie skonfigurować ustawienia kopii zapasowej.",
          L"Computerul dvs. a fost actualizat la o nouă versiune de Windows. Ca rezultat, trebuie să reconfigurați setările de backup.",
          L"Bilgisayarınız Windows'un yeni bir sürümüne yükseltildi. Sonuç olarak yedekleme ayarlarınızı yeniden yapılandırmanız gerekir."}},
        {1050,
         {L"The backup completed but some files were skipped.",
          L"Il backup è stato completato ma alcuni file sono stati saltati.",
          L"La copia de seguridad se completó pero se omitieron algunos archivos.",
          L"La sauvegarde est terminée mais certains fichiers ont été ignorés.",
          L"Резервное копирование завершено, но некоторые файлы были пропущены.",
          L"O backup foi concluído, mas alguns arquivos foram ignorados.",
          L"Die Sicherung wurde abgeschlossen, aber einige Dateien wurden übersprungen.",
          L"De back-up is voltooid, maar sommige bestanden zijn overgeslagen.",
          L"Tworzenie kopii zapasowej zostało ukończone, ale niektóre pliki zostały pominięte.",
          L"Copierea de rezervă a fost finalizată, dar unele fișiere au fost omise.",
          L"Yedekleme tamamlandı ancak bazı dosyalar atlandı."}},
        {1051,
         {L"The last backup did not complete because the backup location is locked by BitLocker.",
          L"L'ultimo backup non è stato completato perché la posizione del backup è bloccata da BitLocker.",
          L"La última copia de seguridad no se completó porque BitLocker bloqueó la ubicación de la copia de seguridad.",
          L"La dernière sauvegarde n'a pas été terminée car l'emplacement de sauvegarde est verrouillé par BitLocker.",
          L"Последнее резервное копирование не было завершено, поскольку местоположение резервной копии заблокировано BitLocker.",
          L"O último backup não foi concluído porque o local do backup está bloqueado pelo BitLocker.",
          L"Die letzte Sicherung wurde nicht abgeschlossen, da der Sicherungsspeicherort durch BitLocker gesperrt ist.",
          L"De laatste back-up is niet voltooid omdat de back-uplocatie is vergrendeld door BitLocker.",
          L"Ostatnia kopia zapasowa nie została ukończona, ponieważ lokalizacja kopii zapasowej jest zablokowana przez funkcję BitLocker.",
          L"Ultima copie de rezervă nu s-a finalizat deoarece locația copiei de rezervă este blocată de BitLocker.",
          L"Yedekleme konumu BitLocker tarafından kilitlendiğinden son yedekleme tamamlanmadı."}},
        {1061,
         {L"Your network user name or password has expired. Click to change credentials.",
          L"Il nome utente o la password della rete sono scaduti. Fare clic per modificare le credenziali.",
          L"Su nombre de usuario o contraseña de red ha caducado. Haga clic para cambiar las credenciales.",
          L"Votre nom d'utilisateur ou mot de passe réseau a expiré. Cliquez pour modifier les informations d'identification.",
          L"Срок действия вашего сетевого имени пользователя или пароля истек. Нажмите, чтобы изменить учетные данные.",
          L"Seu nome de usuário ou senha de rede expirou. Clique para alterar as credenciais.",
          L"Ihr Netzwerkbenutzername oder Ihr Netzwerkkennwort ist abgelaufen. Klicken Sie hier, um die Anmeldeinformationen zu ändern.",
          L"Uw netwerkgebruikersnaam of wachtwoord is verlopen. Klik om de inloggegevens te wijzigen.",
          L"Twoja nazwa użytkownika sieci lub hasło wygasło. Kliknij, aby zmienić dane uwierzytelniające.",
          L"Numele de utilizator sau parola dvs. de rețea a expirat. Faceți clic pentru a schimba acreditările.",
          L"Ağ kullanıcı adınızın veya şifrenizin süresi doldu. Kimlik bilgilerini değiştirmek için tıklayın."}},
        {1062,
         {L"The last backup did not complete successfully. Click to troubleshoot.",
          L"L'ultimo backup non è stato completato con successo. Fare clic per risolvere il problema.",
          L"La última copia de seguridad no se completó correctamente. Haga clic para solucionar el problema.",
          L"La dernière sauvegarde ne s'est pas terminée avec succès. Cliquez pour dépanner.",
          L"Последнее резервное копирование не завершилось успешно. Нажмите, чтобы устранить неполадки.",
          L"O último backup não foi concluído com êxito. Clique para solucionar problemas.",
          L"Die letzte Sicherung wurde nicht erfolgreich abgeschlossen. Klicken Sie hier, um den Fehler zu beheben.",
          L"De laatste back-up is niet succesvol voltooid. Klik om het probleem op te lossen.",
          L"Ostatnia kopia zapasowa nie została ukończona pomyślnie. Kliknij, aby rozwiązać problem.",
          L"Ultima copie de rezervă nu s-a finalizat cu succes. Faceți clic pentru a depana.",
          L"Son yedekleme başarıyla tamamlanmadı. Sorunu gidermek için tıklayın."}},
        {1063,
         {L"The disk that your backup is saved on doesn't have enough free space. Click to manage backup disk space.", L"Il disco su cui è salvato il backup non ha abbastanza spazio libero. Fare clic per gestire lo spazio su disco di backup.", L"El disco en el que se guarda la copia de seguridad no tiene suficiente espacio libre. Haga clic para administrar el espacio en disco de respaldo.", L"Le disque sur lequel votre sauvegarde est enregistrée ne dispose pas de suffisamment d'espace libre. Cliquez pour gérer l'espace disque de sauvegarde.", L"На диске, на котором сохранена резервная копия, недостаточно свободного места. Нажмите, чтобы управлять резервным дисковым пространством.", L"O disco onde seu backup está salvo não tem espaço livre suficiente. Clique para gerenciar o espaço em disco de backup.", L"Auf der Festplatte, auf der Ihr Backup gespeichert ist, ist nicht genügend freier Speicherplatz vorhanden. Klicken Sie hier, um den Backup-Festplattenspeicher zu verwalten.",
          L"De schijf waarop uw back-up is opgeslagen, heeft niet voldoende vrije ruimte. Klik om de back-upschijfruimte te beheren.",
          L"Na dysku, na którym zapisana jest kopia zapasowa, nie ma wystarczającej ilości wolnego miejsca. Kliknij, aby zarządzać miejscem na dysku kopii zapasowej.",
          L"Discul pe care este salvată copia de rezervă nu are suficient spațiu liber. Faceți clic pentru a gestiona spațiul de rezervă pe disc.",
          L"Yedeklemenizin kaydedildiği diskte yeterli boş alan yok. Yedekleme disk alanını yönetmek için tıklayın."}},
        {1064,
         {L"Backup completed but one of the drives was skipped. Click to check backup settings.",
          L"Backup completato ma una delle unità è stata saltata. Fare clic per verificare le impostazioni di backup.",
          L"La copia de seguridad se completó pero se omitió una de las unidades. Haga clic para verificar la configuración de la copia de seguridad.",
          L"Sauvegarde terminée mais l'un des lecteurs a été ignoré. Cliquez pour vérifier les paramètres de sauvegarde.",
          L"Резервное копирование завершено, но один из дисков был пропущен. Нажмите, чтобы проверить настройки резервного копирования.",
          L"Backup concluído, mas uma das unidades foi ignorada. Clique para verificar as configurações de backup.",
          L"Sicherung abgeschlossen, aber eines der Laufwerke wurde übersprungen. Klicken Sie hier, um die Sicherungseinstellungen zu überprüfen.",
          L"De back-up is voltooid, maar een van de schijven is overgeslagen. Klik om de back-upinstellingen te controleren.",
          L"Kopia zapasowa została ukończona, ale jeden z dysków został pominięty. Kliknij, aby sprawdzić ustawienia kopii zapasowej.",
          L"Backup finalizat, dar una dintre unități a fost omisă. Faceți clic pentru a verifica setările de rezervă.",
          L"Yedekleme tamamlandı ancak sürücülerden biri atlandı. Yedekleme ayarlarını kontrol etmek için tıklayın."}},
        {1065,
         {L"At least %2 days have passed since your last backup. Click to run backup now.",
          L"Sono trascorsi almeno %2 giorni dall'ultimo backup. Fare clic per eseguire il backup adesso.",
          L"Han pasado al menos%2días desde su última copia de seguridad. Haga clic para ejecutar la copia de seguridad ahora.",
          L"Au moins%2jours se sont écoulés depuis votre dernière sauvegarde. Cliquez pour exécuter la sauvegarde maintenant.",
          L"С момента вашего последнего резервного копирования прошло не менее%2дней. Нажмите, чтобы запустить резервное копирование сейчас.",
          L"Pelo menos%2dias se passaram desde seu último backup. Clique para executar o backup agora.",
          L"Seit Ihrem letzten Backup sind mindestens%2Tage vergangen. Klicken Sie hier, um die Sicherung jetzt auszuführen.",
          L"Er zijn ten minste%2dagen verstreken sinds uw laatste back-up. Klik om nu een back-up uit te voeren.",
          L"Od ostatniej kopii zapasowej minęło co najmniej%2dni. Kliknij, aby teraz uruchomić kopię zapasową.",
          L"Au trecut cel puțin%2zile de la ultima copie de rezervă. Faceți clic pentru a rula backup acum.",
          L"Son yedeklemenizden bu yana en az%2gün geçti. Yedeklemeyi şimdi çalıştırmak için tıklayın."}},
        {1066,
         {L"Windows cannot find the disk or network location where your backups are being saved. Click to check backup settings.",
          L"Windows non riesce a trovare il disco o il percorso di rete in cui vengono salvati i backup. Fare clic per verificare le impostazioni di backup.",
          L"Windows no puede encontrar el disco o la ubicación de red donde se guardan sus copias de seguridad. Haga clic para verificar la configuración de la copia de seguridad.",
          L"Windows ne parvient pas à trouver l'emplacement disque ou réseau où vos sauvegardes sont enregistrées. Cliquez pour vérifier les paramètres de sauvegarde.",
          L"Windows не может найти диск или сетевое местоположение, где сохраняются ваши резервные копии. Нажмите, чтобы проверить настройки резервного копирования.",
          L"O Windows não consegue encontrar o disco ou local de rede onde seus backups estão sendo salvos. Clique para verificar as configurações de backup.",
          L"Windows kann die Festplatte oder den Netzwerkspeicherort, auf dem Ihre Backups gespeichert werden, nicht finden. Klicken Sie hier, um die Sicherungseinstellungen zu überprüfen.",
          L"Windows kan de schijf of netwerklocatie niet vinden waar uw back-ups worden opgeslagen. Klik om de back-upinstellingen te controleren.",
          L"System Windows nie może znaleźć dysku ani lokalizacji sieciowej, w której zapisywane są kopie zapasowe. Kliknij, aby sprawdzić ustawienia kopii zapasowej.",
          L"Windows nu poate găsi discul sau locația de rețea în care sunt salvate copiile de rezervă. Faceți clic pentru a verifica setările de rezervă.",
          L"Windows, yedeklemelerinizin kaydedildiği diski veya ağ konumunu bulamıyor. Yedekleme ayarlarını kontrol etmek için tıklayın."}},
        {1067,
         {L"Windows backup needs a CD\\DVD or USB drive to continue. Insert the required one.",
          L"Per continuare, Backup di Windows richiede un CD/DVD o un’unità USB. Inserire il supporto richiesto.",
          L"La copia de seguridad de Windows necesita un CD\\DVD o una unidad USB para continuar. Inserte el requerido.",
          L"La sauvegarde Windows nécessite un CD\\DVD ou une clé USB pour continuer. Insérez celui requis.",
          L"Для продолжения резервного копирования Windows требуется CD\\DVD или USB-накопитель. Вставьте нужный.", L"O backup do Windows precisa de um CD\\DVD ou unidade USB para continuar. Insira o necessário.", L"Zum Fortfahren der Windows-Sicherung ist eine CD/DVD oder ein USB-Laufwerk erforderlich. Fügen Sie das erforderliche ein.", L"Windows-back-up heeft een cd\\dvd- of USB-station nodig om door te gaan. Voer de gewenste in.", L"Do kontynuowania tworzenia kopii zapasowej systemu Windows potrzebny jest napęd CD\\DVD lub USB. Włóż wymagany.", L"Backup-ul Windows necesită un CD\\DVD sau o unitate USB pentru a continua. Introduceți cel necesar.", L"Windows yedeklemesinin devam etmesi için bir CD\\DVD veya USB sürücüsü gerekir. Gerekli olanı ekleyin."}},
        {1068,
         {L"Your files are not being backed up. Click to set up backup.",
          L"Non viene eseguito il backup dei file. Fare clic per impostare il backup.",
          L"No se están realizando copias de seguridad de sus archivos. Haga clic para configurar la copia de seguridad.",
          L"Vos fichiers ne sont pas sauvegardés. Cliquez pour configurer la sauvegarde.",
          L"Резервное копирование ваших файлов не выполняется. Нажмите, чтобы настроить резервное копирование.",
          L"Seus arquivos não estão sendo copiados. Clique para configurar o backup.",
          L"Ihre Dateien werden nicht gesichert. Klicken Sie hier, um die Sicherung einzurichten.",
          L"Er wordt geen back-up gemaakt van uw bestanden. Klik om een back-up in te stellen.",
          L"Kopia zapasowa Twoich plików nie jest tworzona. Kliknij, aby skonfigurować kopię zapasową.",
          L"Nu se face backup pentru fișierele dvs. Faceți clic pentru a configura backup.",
          L"Dosyalarınız yedeklenmiyor. Yedeklemeyi ayarlamak için tıklayın."}},
        {1081,
         {L"Set up backup", L"Configurare il backup", L"Configurar copia de seguridad",
          L"Configurer la sauvegarde", L"Настройка резервного копирования", L"Configurar backup",
          L"Backup einrichten", L"Back-up instellen", L"Skonfiguruj kopię zapasową",
          L"Configurați backup", L"Yedeklemeyi ayarla"}},
        {1082,
         {L"Optio&ns", L"Opzioni", L"Opciones", L"Options", L"Варианты", L"Opções", L"Optionen",
          L"Opties", L"Opcje", L"Opțiuni", L"Seçenekler"}},
        {1083,
         {L"R&un backup now", L"Eseg&ui backup ora", L"&Ejecutar copia de seguridad ahora",
          L"&Exécuter la sauvegarde maintenant", L"&Создать резервную копию сейчас",
          L"&Executar cópia de segurança agora", L"&Sicherung jetzt ausführen",
          L"&Nu een back-up maken", L"&Wykonaj kopię zapasową teraz",
          L"&Executați acum copierea de rezervă", L"&Şimdi yedekle"}},
        {1084,
         {L"Chan&ge location", L"Cambia &percorso", L"&Cambiar ubicación",
          L"&Modifier l’emplacement", L"&Изменить расположение", L"&Alterar localização",
          L"&Speicherort ändern", L"&Locatie wijzigen", L"&Zmień lokalizację",
          L"&Schimbați locația", L"&Konumu değiştir"}},
        {1086,
         {L"Check settings", L"Controllare le impostazioni", L"Comprobar configuración",
          L"Vérifier les paramètres", L"Проверьте настройки", L"Verificar configurações",
          L"Einstellungen prüfen", L"Controleer instellingen", L"Sprawdź ustawienia",
          L"Verificați setările", L"Ayarları kontrol edin"}},
        {1087,
         {L"Details", L"Dettagli", L"Detalles", L"Détails", L"Подробности", L"Detalhes",
          L"Einzelheiten", L"Details", L"Szczegóły", L"Detalii", L"Detaylar"}},
        {1089,
         {L"Chan&ge credentials", L"Cambia &credenziali", L"&Cambiar credenciales",
          L"&Modifier les informations d’identification", L"&Изменить учётные данные",
          L"&Alterar credenciais", L"&Anmeldeinformationen ändern", L"&Referenties wijzigen",
          L"&Zmień poświadczenia", L"&Modificați acreditările", L"&Kimlik bilgilerini değiştir"}},
        {1090,
         {L"Set &up backup", L"Config&ura backup", L"&Configurar copia de seguridad",
          L"&Configurer la sauvegarde", L"&Настроить резервное копирование",
          L"&Configurar cópia de segurança", L"&Sicherung einrichten", L"&Back-up instellen",
          L"&Skonfiguruj kopię zapasową", L"&Configurați copierea de rezervă",
          L"&Yedeklemeyi ayarla"}},
        {1092,
         {L"Det&ails", L"Dettagli", L"Detalles", L"Détails", L"Детали", L"Detalhes",
          L"Einzelheiten", L"Details", L"Szczegóły", L"Detalii", L"Detaylar"}},
        {1093,
         {L"Create &new backup", L"Crea un &nuovo backup", L"Crear una nueva copia de seguridad",
          L"Créer une &nouvelle sauvegarde", L"Создать &новую резервную копию",
          L"Criar um novo backup", L"Erstellen Sie ein neues Backup", L"&nieuwe back-up maken",
          L"Utwórz &nową kopię zapasową", L"Creați o copie de rezervă nouă",
          L"&Yeni yedekleme oluştur"}},
        {1094,
         {L"M&ore information", L"Maggiori informazioni", L"Más información",
          L"Plus d'informations", L"Дополнительная информация", L"Maiores informações",
          L"Weitere Informationen", L"Meer informatie", L"Więcej informacji",
          L"M&mai multe informații", L"Daha fazla bilgi"}},
        {1100,
         {L"Troubleshooting: System Maintenance",
          L"Risoluzione dei problemi: Manutenzione del sistema",
          L"Resolución de problemas: Mantenimiento del sistema",
          L"Dépannage : maintenance du système", L"Устранение неполадок: Обслуживание системы",
          L"Solução de problemas: Manutenção do sistema", L"Fehlerbehebung: Systemwartung",
          L"Probleemoplossing: Systeemonderhoud", L"Rozwiązywanie problemów: konserwacja systemu",
          L"Depanare: Întreținerea sistemului", L"Sorun Giderme: Sistem Bakımı"}},
        {1101,
     {kAC3TextActionNeeded[0],
      kAC3TextActionNeeded[1],
      kAC3TextActionNeeded[2],
      kAC3TextActionNeeded[3],
      kAC3TextActionNeeded[4],
      kAC3TextActionNeeded[5],
      kAC3TextActionNeeded[6],
      kAC3TextActionNeeded[7],
      kAC3TextActionNeeded[8],
      kAC3TextActionNeeded[9],
      kAC3TextActionNeeded[10]}},
        {1102,
     {kAC3TextNoActionNeeded[0],
      kAC3TextNoActionNeeded[1],
      kAC3TextNoActionNeeded[2],
      kAC3TextNoActionNeeded[3],
      kAC3TextNoActionNeeded[4],
      kAC3TextNoActionNeeded[5],
      kAC3TextNoActionNeeded[6],
      kAC3TextNoActionNeeded[7],
      kAC3TextNoActionNeeded[8],
      kAC3TextNoActionNeeded[9],
      kAC3TextNoActionNeeded[10]}},
        {1103,
         {L"Windows found issues requiring your attention.",
          L"Windows ha rilevato problemi che richiedono la tua attenzione.",
          L"Windows encontró problemas que requieren su atención.",
          L"Windows a détecté des problèmes nécessitant votre attention.",
          L"Windows обнаружила проблемы, требующие вашего внимания.",
          L"O Windows encontrou problemas que exigem sua atenção.",
          L"Windows hat Probleme gefunden, die Ihre Aufmerksamkeit erfordern.",
          L"Windows heeft problemen gevonden die uw aandacht vereisen.",
          L"System Windows znalazł problemy wymagające Twojej uwagi.",
          L"Windows a găsit probleme care necesită atenția dvs.",
          L"Windows ilgilenmenizi gerektiren sorunlar buldu."}},
        {1104,
         {L"Windows is actively checking your system for maintenance problems.",
          L"Windows controlla attivamente il sistema per individuare eventuali problemi di manutenzione.",
          L"Windows está comprobando activamente su sistema en busca de problemas de mantenimiento.",
          L"Windows vérifie activement votre système pour déceler des problèmes de maintenance.",
          L"Windows активно проверяет вашу систему на наличие проблем с обслуживанием.",
          L"O Windows está verificando ativamente seu sistema em busca de problemas de manutenção.",
          L"Windows überprüft Ihr System aktiv auf Wartungsprobleme.",
          L"Windows controleert uw systeem actief op onderhoudsproblemen.",
          L"System Windows aktywnie sprawdza system pod kątem problemów konserwacyjnych.",
          L"Windows verifică în mod activ sistemul dumneavoastră pentru probleme de întreținere.",
          L"Windows sisteminizi bakım sorunlarına karşı aktif olarak kontrol ediyor."}},
        {1105,
         {L"System Maintenance", L"Manutenzione del sistema", L"Mantenimiento del sistema",
          L"Maintenance du système", L"Обслуживание системы", L"Manutenção do Sistema",
          L"Systemwartung", L"Systeemonderhoud", L"Konserwacja systemu", L"Întreținerea sistemului",
          L"Sistem Bakımı"}},
        {1106,
         {L"Clean up disk space, fix broken shortcuts and perform other maintenance tasks.",
          L"Libera spazio su disco, correggi i collegamenti interrotti ed esegui altre attività di manutenzione.",
          L"Liberar espacio en disco, corregir accesos directos dañados y realizar otras tareas de mantenimiento.",
          L"Libérer de l’espace disque, réparer les raccourcis défectueux et effectuer d’autres tâches de maintenance.",
          L"Освободите место на диске, исправьте неработающие ярлыки и выполните другие задачи по обслуживанию.",
          L"Libertar espaço em disco, corrigir atalhos danificados e executar outras tarefas de manutenção.",
          L"Speicherplatz freigeben, fehlerhafte Verknüpfungen reparieren und andere Wartungsaufgaben ausführen.",
          L"Schijfruimte vrijmaken, defecte snelkoppelingen herstellen en andere onderhoudstaken uitvoeren.",
          L"Zwolnij miejsce na dysku, napraw uszkodzone skróty i wykonaj inne zadania konserwacyjne.",
          L"Eliberați spațiu pe disc, reparați comenzile rapide nefuncționale și efectuați alte activități de întreținere.",
          L"Disk alanını boşaltın, bozuk kısayolları düzeltin ve diğer bakım görevlerini gerçekleştirin."}},
        {1107,
         {L"Perform system mai&ntenance", L"Eseguire la manutenzione del sistema",
          L"Realizar mantenimiento del sistema", L"Effectuer la maintenance du système",
          L"Выполнить обслуживание системы", L"Realizar manutenção do sistema",
          L"Systemwartung durchführen", L"Voer systeemonderhoud uit",
          L"Wykonaj konserwację systemu", L"Efectuați întreținerea sistemului",
          L"Sistem bakımını gerçekleştirin"}},
        {1108,
     {L"Change troubleshooting settings",
      L"Modifica le impostazioni di risoluzione dei problemi",
      L"Cambiar la configuración de solución de problemas",
      L"Modifier les paramètres de résolution des problèmes",
      L"Изменить параметры устранения неполадок",
      L"Alterar as definições de resolução de problemas",
      L"Problembehandlungseinstellungen ändern",
      L"Instellingen voor probleemoplossing wijzigen",
      L"Zmień ustawienia rozwiązywania problemów",
      L"Modificați setările de depanare",
      L"Sorun giderme ayarlarını değiştir"}},
        {1109,
         {L"Off", L"Disattivata", L"Desactivado", L"Désactivé", L"Выкл.",
          L"Desativada", L"Aus", L"Uit", L"Wyłączone", L"Oprit", L"Kapalı"}},
        {1110,
         {L"Windows is not checking your system for maintenance problems.",
          L"Windows non controlla il sistema per eventuali problemi di manutenzione.",
          L"Windows no está comprobando su sistema en busca de problemas de mantenimiento.",
          L"Windows ne vérifie pas votre système pour détecter des problèmes de maintenance.",
          L"Windows не проверяет вашу систему на наличие проблем с обслуживанием.",
          L"O Windows não está verificando se há problemas de manutenção em seu sistema.",
          L"Windows überprüft Ihr System nicht auf Wartungsprobleme.",
          L"Windows controleert uw systeem niet op onderhoudsproblemen.",
          L"System Windows nie sprawdza systemu pod kątem problemów konserwacyjnych.",
          L"Windows nu vă verifică sistemul pentru probleme de întreținere.",
          L"Windows sisteminizde bakım sorunları olup olmadığını kontrol etmiyor."}},
        {1200,
     {kAC3TextNetworkAccessProtection[0],
      kAC3TextNetworkAccessProtection[1],
      kAC3TextNetworkAccessProtection[2],
      kAC3TextNetworkAccessProtection[3],
      kAC3TextNetworkAccessProtection[4],
      kAC3TextNetworkAccessProtection[5],
      kAC3TextNetworkAccessProtection[6],
      kAC3TextNetworkAccessProtection[7],
      kAC3TextNetworkAccessProtection[8],
      kAC3TextNetworkAccessProtection[9],
      kAC3TextNetworkAccessProtection[10]}},
        {1201,
         {L"Network Access Protection Agent service is not running",
          L"Il servizio Network Access Protection Agent non è in esecuzione",
          L"El servicio del Agente de protección de acceso a la red no se está ejecutando",
          L"Le service Network Access Protection Agent ne fonctionne pas",
          L"Служба агента защиты доступа к сети не запущена.",
          L"O serviço Agente de Proteção de Acesso à Rede não está em execução",
          L"Der Network Access Protection Agent-Dienst wird nicht ausgeführt",
          L"De Network Access Protection Agent-service is niet actief",
          L"Usługa Agenta ochrony dostępu do sieci nie jest uruchomiona",
          L"Serviciul Network Access Protection Agent nu rulează",
          L"Ağ Erişimi Koruma Aracısı hizmeti çalışmıyor"}},
        {1202,
         {L"Network Access Protection is active", L"La protezione dell'accesso alla rete è attiva",
          L"La protección de acceso a la red está activa",
          L"La protection d'accès au réseau est active", L"Защита доступа к сети активна.",
          L"A proteção de acesso à rede está ativa", L"Der Netzwerkzugriffsschutz ist aktiv",
          L"Netwerktoegangsbeveiliging is actief", L"Ochrona dostępu do sieci jest aktywna",
          L"Protecția accesului la rețea este activă", L"Ağ Erişim Koruması etkin"}},
        {1203,
     {kAC3TextUpdateForNetworkAccess[0],
      kAC3TextUpdateForNetworkAccess[1],
      kAC3TextUpdateForNetworkAccess[2],
      kAC3TextUpdateForNetworkAccess[3],
      kAC3TextUpdateForNetworkAccess[4],
      kAC3TextUpdateForNetworkAccess[5],
      kAC3TextUpdateForNetworkAccess[6],
      kAC3TextUpdateForNetworkAccess[7],
      kAC3TextUpdateForNetworkAccess[8],
      kAC3TextUpdateForNetworkAccess[9],
      kAC3TextUpdateForNetworkAccess[10]}},
        {1204,
     {kAC3TextLimitedNetworkAccess[0],
      kAC3TextLimitedNetworkAccess[1],
      kAC3TextLimitedNetworkAccess[2],
      kAC3TextLimitedNetworkAccess[3],
      kAC3TextLimitedNetworkAccess[4],
      kAC3TextLimitedNetworkAccess[5],
      kAC3TextLimitedNetworkAccess[6],
      kAC3TextLimitedNetworkAccess[7],
      kAC3TextLimitedNetworkAccess[8],
      kAC3TextLimitedNetworkAccess[9],
      kAC3TextLimitedNetworkAccess[10]}},
        {1205,
         {L"Off", L"Disattivata", L"Desactivado", L"Désactivé", L"Выкл.",
          L"Desligado", L"Aus", L"Uit", L"Wyłączone", L"Oprit", L"Kapalı"}},
        {1206,
     {kAC3TextEnabledStatus[0],
      kAC3TextEnabledStatus[1],
      kAC3TextEnabledStatus[2],
      kAC3TextEnabledStatus[3],
      kAC3TextEnabledStatus[4],
      kAC3TextEnabledStatus[5],
      kAC3TextEnabledStatus[6],
      kAC3TextEnabledStatus[7],
      kAC3TextEnabledStatus[8],
      kAC3TextEnabledStatus[9],
      kAC3TextEnabledStatus[10]}},
        {1207,
     {kAC3TextNetworkAccessProtection[0],
      kAC3TextNetworkAccessProtection[1],
      kAC3TextNetworkAccessProtection[2],
      kAC3TextNetworkAccessProtection[3],
      kAC3TextNetworkAccessProtection[4],
      kAC3TextNetworkAccessProtection[5],
      kAC3TextNetworkAccessProtection[6],
      kAC3TextNetworkAccessProtection[7],
      kAC3TextNetworkAccessProtection[8],
      kAC3TextNetworkAccessProtection[9],
      kAC3TextNetworkAccessProtection[10]}},
        {1208,
     {kAC3TextNetworkAccessProtection[0],
      kAC3TextNetworkAccessProtection[1],
      kAC3TextNetworkAccessProtection[2],
      kAC3TextNetworkAccessProtection[3],
      kAC3TextNetworkAccessProtection[4],
      kAC3TextNetworkAccessProtection[5],
      kAC3TextNetworkAccessProtection[6],
      kAC3TextNetworkAccessProtection[7],
      kAC3TextNetworkAccessProtection[8],
      kAC3TextNetworkAccessProtection[9],
      kAC3TextNetworkAccessProtection[10]}},
        {1213,
     {kAC3TextUpdateForNetworkAccess[0],
      kAC3TextUpdateForNetworkAccess[1],
      kAC3TextUpdateForNetworkAccess[2],
      kAC3TextUpdateForNetworkAccess[3],
      kAC3TextUpdateForNetworkAccess[4],
      kAC3TextUpdateForNetworkAccess[5],
      kAC3TextUpdateForNetworkAccess[6],
      kAC3TextUpdateForNetworkAccess[7],
      kAC3TextUpdateForNetworkAccess[8],
      kAC3TextUpdateForNetworkAccess[9],
      kAC3TextUpdateForNetworkAccess[10]}},
        {1214,
     {kAC3TextLimitedNetworkAccess[0],
      kAC3TextLimitedNetworkAccess[1],
      kAC3TextLimitedNetworkAccess[2],
      kAC3TextLimitedNetworkAccess[3],
      kAC3TextLimitedNetworkAccess[4],
      kAC3TextLimitedNetworkAccess[5],
      kAC3TextLimitedNetworkAccess[6],
      kAC3TextLimitedNetworkAccess[7],
      kAC3TextLimitedNetworkAccess[8],
      kAC3TextLimitedNetworkAccess[9],
      kAC3TextLimitedNetworkAccess[10]}},
        {1215,
     {kAC3TextNetworkSecurityStandards[0],
      kAC3TextNetworkSecurityStandards[1],
      kAC3TextNetworkSecurityStandards[2],
      kAC3TextNetworkSecurityStandards[3],
      kAC3TextNetworkSecurityStandards[4],
      kAC3TextNetworkSecurityStandards[5],
      kAC3TextNetworkSecurityStandards[6],
      kAC3TextNetworkSecurityStandards[7],
      kAC3TextNetworkSecurityStandards[8],
      kAC3TextNetworkSecurityStandards[9],
      kAC3TextNetworkSecurityStandards[10]}},
        {1216,
     {kAC3TextNetworkSecurityStandards[0],
      kAC3TextNetworkSecurityStandards[1],
      kAC3TextNetworkSecurityStandards[2],
      kAC3TextNetworkSecurityStandards[3],
      kAC3TextNetworkSecurityStandards[4],
      kAC3TextNetworkSecurityStandards[5],
      kAC3TextNetworkSecurityStandards[6],
      kAC3TextNetworkSecurityStandards[7],
      kAC3TextNetworkSecurityStandards[8],
      kAC3TextNetworkSecurityStandards[9],
      kAC3TextNetworkSecurityStandards[10]}},
        {1217,
     {kAC3TextViewSolution[0],
      kAC3TextViewSolution[1],
      kAC3TextViewSolution[2],
      kAC3TextViewSolution[3],
      kAC3TextViewSolution[4],
      kAC3TextViewSolution[5],
      kAC3TextViewSolution[6],
      kAC3TextViewSolution[7],
      kAC3TextViewSolution[8],
      kAC3TextViewSolution[9],
      kAC3TextViewSolution[10]}},
        {1218,
     {kAC3TextViewSolution[0],
      kAC3TextViewSolution[1],
      kAC3TextViewSolution[2],
      kAC3TextViewSolution[3],
      kAC3TextViewSolution[4],
      kAC3TextViewSolution[5],
      kAC3TextViewSolution[6],
      kAC3TextViewSolution[7],
      kAC3TextViewSolution[8],
      kAC3TextViewSolution[9],
      kAC3TextViewSolution[10]}},
        {1300,
         {L"Windows Defender", L"Windows Defender", L"Defensor de Windows", L"Windows Défenseur",
          L"Защитник Windows", L"Windows Defender", L"Windows Defender", L"Windows Defender",
          L"Obrońca systemu Windows", L"Windows Defender", L"Windows Defender'ı"}},
        {1301,
         {L"Not available", L"Non disponibile", L"No disponible", L"Non disponible", L"Недоступно",
          L"Não disponível", L"Nicht verfügbar", L"Niet beschikbaar", L"Niedostępne",
          L"Nu este disponibil", L"Müsait değil"}},
        {1302,
         {L"View", L"Visualizza", L"Ver", L"Vue", L"Просмотр", L"Ver", L"Ansicht", L"Bekijken",
          L"Widok", L"Vedere", L"Görüş"}},
        {1303,
         {L"Disabled", L"Disabilitato", L"Deshabilitado", L"Désactivé", L"Отключено",
          L"Desabilitado", L"Deaktiviert", L"Uitgeschakeld", L"Wyłączone", L"Dezactivat",
          L"Engelli"}},
        {1304,
         {L"Windows Defender has items that need your attention.",
          L"Windows Defender contiene elementi che richiedono la tua attenzione.",
          L"Windows Defender tiene elementos que necesitan su atención.",
          L"Windows Defender contient des éléments qui nécessitent votre attention.",
          L"В Защитнике Windows есть элементы, требующие вашего внимания.",
          L"O Windows Defender possui itens que precisam de sua atenção.",
          L"Windows Defender enthält Elemente, die Ihre Aufmerksamkeit erfordern.",
          L"Windows Defender heeft items die uw aandacht vereisen.",
          L"Windows Defender zawiera elementy wymagające Twojej uwagi.",
          L"Windows Defender are elemente care necesită atenția ta.",
          L"Windows Defender'da ilgilenmeniz gereken öğeler var."}},
        {1305,
         {L"Windows Defender is not actively protecting your computer.",
          L"Windows Defender non protegge attivamente il tuo computer.",
          L"Windows Defender no protege activamente su computadora.",
          L"Windows Defender ne protège pas activement votre ordinateur.",
          L"Защитник Windows не защищает ваш компьютер активно.",
          L"O Windows Defender não está protegendo ativamente o seu computador.",
          L"Windows Defender schützt Ihren Computer nicht aktiv.",
          L"Windows Defender beschermt uw computer niet actief.",
          L"Windows Defender nie chroni aktywnie Twojego komputera.",
          L"Windows Defender nu vă protejează în mod activ computerul.",
          L"Windows Defender bilgisayarınızı etkin bir şekilde korumuyor."}},
        {1306,
         {L"Service stopped", L"Servizio arrestato", L"Servicio detenido", L"Service arrêté",
          L"Служба остановлена", L"Serviço interrompido", L"Dienst gestoppt", L"Dienst gestopt",
          L"Usługa zatrzymana", L"Serviciul s-a oprit", L"Hizmet durduruldu"}},
        {1307,
         {L"To help protect your computer, Windows Defender is running its scheduled scan.",
          L"Per proteggere il computer, Windows Defender sta eseguendo la scansione pianificata.",
          L"Para ayudar a proteger su computadora, Windows Defender está ejecutando su análisis programado.",
          L"Pour vous aider à protéger votre ordinateur, Windows Defender exécute son analyse programmée.",
          L"Чтобы защитить ваш компьютер, Защитник Windows запускает запланированное сканирование.",
          L"Para ajudar a proteger seu computador, o Windows Defender está executando sua verificação agendada.",
          L"Um Ihren Computer zu schützen, führt Windows Defender seinen geplanten Scan durch.",
          L"Om uw computer te helpen beschermen, voert Windows Defender een geplande scan uit.",
          L"Aby pomóc chronić Twój komputer, Windows Defender przeprowadza zaplanowane skanowanie.",
          L"Pentru a vă proteja computerul, Windows Defender execută scanarea programată.",
          L"Bilgisayarınızın korunmasına yardımcı olmak için Windows Defender zamanlanmış taramasını çalıştırıyor."}},
        {1308,
         {L"On", L"Attivato", L"En", L"Sur", L"Вкл.", L"Ligado", L"Ein", L"Aan", L"Włączone", L"Pe",
          L"Açık"}},
        {1309,
         {L"Windows Defender service stopped", L"Il servizio Windows Defender è stato arrestato",
          L"Servicio de Windows Defender detenido", L"Le service Windows Defender s'est arrêté",
          L"Служба Защитника Windows остановлена", L"Serviço Windows Defender interrompido",
          L"Der Windows Defender-Dienst wurde gestoppt", L"Windows Defender-service gestopt",
          L"Usługa Windows Defender została zatrzymana", L"Serviciul Windows Defender sa oprit",
          L"Windows Defender hizmeti durduruldu"}},
        {1310,
         {L"Windows Defender service needs to run to help protect your computer.",
          L"Il servizio Windows Defender deve essere eseguito per proteggere il computer.",
          L"El servicio Windows Defender debe ejecutarse para ayudar a proteger su computadora.",
          L"Le service Windows Defender doit être exécuté pour aider à protéger votre ordinateur.",
          L"Необходимо запустить службу Защитника Windows, чтобы защитить ваш компьютер.",
          L"O serviço Windows Defender precisa ser executado para ajudar a proteger seu computador.",
          L"Der Windows Defender-Dienst muss ausgeführt werden, um zum Schutz Ihres Computers beizutragen.",
          L"De Windows Defender-service moet worden uitgevoerd om uw computer te helpen beschermen.",
          L"Usługa Windows Defender musi być uruchomiona, aby pomóc chronić komputer.",
          L"Serviciul Windows Defender trebuie să ruleze pentru a vă proteja computerul.",
          L"Bilgisayarınızın korunmasına yardımcı olmak için Windows Defender hizmetinin çalıştırılması gerekiyor."}},
        {1311,
     {kAC3TextViewDetails[0],
      kAC3TextViewDetails[1],
      kAC3TextViewDetails[2],
      kAC3TextViewDetails[3],
      kAC3TextViewDetails[4],
      kAC3TextViewDetails[5],
      kAC3TextViewDetails[6],
      kAC3TextViewDetails[7],
      kAC3TextViewDetails[8],
      kAC3TextViewDetails[9],
      kAC3TextViewDetails[10]}},
        {1312,
         {L"Scheduled Scan", L"Scansione pianificata", L"Exploración programada",
          L"Analyse programmée", L"Сканирование по расписанию", L"Varredura Programada",
          L"Geplanter Scan", L"Geplande scan", L"Skanowanie zaplanowane", L"Scanare programată",
          L"Zamanlanmış Tarama"}},
        {1313,
         {L"Scheduled Scan in progress.", L"Scansione pianificata in corso.",
          L"Exploración programada en curso.", L"Analyse programmée en cours.",
          L"Выполняется запланированное сканирование.", L"Verificação agendada em andamento.",
          L"Geplanter Scan läuft.", L"Geplande scan wordt uitgevoerd.",
          L"Trwa zaplanowane skanowanie.", L"Scanare programată în curs.",
          L"Zamanlanmış Tarama devam ediyor."}},
        {1314,
         {L"View &progress", L"Visualizza &avanzamento", L"Ver y progreso", L"Afficher etprogrès",
          L"Просмотр и прогресс", L"Visualizar e progredir", L"&Fortschritt anzeigen",
          L"Bekijk &voortgang", L"Wyświetlanie &postępu", L"Vizualizați și progresul",
          L"Görüntüle ve ilerleme"}},
        {1315,
     {kAC3TextHarmfulSoftwareDetected[0],
      kAC3TextHarmfulSoftwareDetected[1],
      kAC3TextHarmfulSoftwareDetected[2],
      kAC3TextHarmfulSoftwareDetected[3],
      kAC3TextHarmfulSoftwareDetected[4],
      kAC3TextHarmfulSoftwareDetected[5],
      kAC3TextHarmfulSoftwareDetected[6],
      kAC3TextHarmfulSoftwareDetected[7],
      kAC3TextHarmfulSoftwareDetected[8],
      kAC3TextHarmfulSoftwareDetected[9],
      kAC3TextHarmfulSoftwareDetected[10]}},
        {1316,
         {L"Click Clean system to remove the items or View details for more information.",
          L"Fare clic su Pulisci sistema per rimuovere gli elementi oppure su Visualizza dettagli per ulteriori informazioni.",
          L"Haga clic en Limpiar sistema para eliminar los elementos o en Ver detalles para obtener más información.",
          L"Cliquez sur Nettoyer le système pour supprimer les éléments ou sur Afficher les détails pour plus d'informations.",
          L"Нажмите «Очистить систему», чтобы удалить элементы, или «Просмотреть подробности» для получения дополнительной информации.",
          L"Clique em Limpar sistema para remover os itens ou Ver detalhes para obter mais informações.",
          L"Klicken Sie auf „System bereinigen“, um die Elemente zu entfernen, oder auf „Details anzeigen“, um weitere Informationen zu erhalten.",
          L"Klik op Systeem opschonen om de items te verwijderen of op Details bekijken voor meer informatie.",
          L"Kliknij opcję Wyczyść system, aby usunąć elementy lub Wyświetl szczegóły, aby uzyskać więcej informacji.",
          L"Faceți clic pe Curățare sistem pentru a elimina elementele sau pe Vizualizare detalii pentru mai multe informații.",
          L"Öğeleri kaldırmak için Sistemi temizle'ye veya daha fazla bilgi için Ayrıntıları görüntüle'ye tıklayın."}},
        {1317,
     {kAC3TextHarmfulSoftwareDetected[0],
      kAC3TextHarmfulSoftwareDetected[1],
      kAC3TextHarmfulSoftwareDetected[2],
      kAC3TextHarmfulSoftwareDetected[3],
      kAC3TextHarmfulSoftwareDetected[4],
      kAC3TextHarmfulSoftwareDetected[5],
      kAC3TextHarmfulSoftwareDetected[6],
      kAC3TextHarmfulSoftwareDetected[7],
      kAC3TextHarmfulSoftwareDetected[8],
      kAC3TextHarmfulSoftwareDetected[9],
      kAC3TextHarmfulSoftwareDetected[10]}},
        {1318,
         {L"Click to review and take action", L"Fare clic per esaminare gli elementi e intervenire",
          L"Haga clic para revisar y tomar medidas", L"Cliquez pour examiner et agir",
          L"Нажмите, чтобы просмотреть и принять меры.", L"Clique para revisar e agir",
          L"Klicken Sie hier, um zu überprüfen und Maßnahmen zu ergreifen",
          L"Klik om te bekijken en actie te ondernemen",
          L"Kliknij, aby przejrzeć i podjąć działanie",
          L"Faceți clic pentru a examina și a lua măsuri",
          L"İncelemek ve harekete geçmek için tıklayın"}},
        {1319,
     {kAC3TextViewDetails[0],
      kAC3TextViewDetails[1],
      kAC3TextViewDetails[2],
      kAC3TextViewDetails[3],
      kAC3TextViewDetails[4],
      kAC3TextViewDetails[5],
      kAC3TextViewDetails[6],
      kAC3TextViewDetails[7],
      kAC3TextViewDetails[8],
      kAC3TextViewDetails[9],
      kAC3TextViewDetails[10]}},
        {1320,
     {L"Clean System",
      L"Pulisci il sistema",
      L"Limpiar el sistema",
      L"Nettoyer le système",
      L"Очистить систему",
      L"Limpar o sistema",
      L"System bereinigen",
      L"Systeem opschonen",
      L"Oczyść system",
      L"Curățați sistemul",
      L"Sistemi temizle"}},
        {1324,
         {L"Windows Defender needs to scan your computer",
          L"Windows Defender deve eseguire la scansione del computer",
          L"Windows Defender necesita escanear su computadora",
          L"Windows Defender doit analyser votre ordinateur",
          L"Защитнику Windows необходимо просканировать ваш компьютер",
          L"O Windows Defender precisa verificar seu computador",
          L"Windows Defender muss Ihren Computer scannen",
          L"Windows Defender moet uw computer scannen",
          L"Windows Defender musi przeskanować Twój komputer",
          L"Windows Defender trebuie să vă scaneze computerul",
          L"Windows Defender'ın bilgisayarınızı taraması gerekiyor"}},
        {1325,
         {L"Scanning on a regular basis helps improve the security of your computer.",
          L"La scansione regolare aiuta a migliorare la sicurezza del computer.",
          L"El escaneo regular ayuda a mejorar la seguridad de su computadora.",
          L"Une analyse régulière contribue à améliorer la sécurité de votre ordinateur.",
          L"Регулярное сканирование помогает повысить безопасность вашего компьютера.",
          L"A verificação regular ajuda a melhorar a segurança do seu computador.",
          L"Regelmäßiges Scannen trägt dazu bei, die Sicherheit Ihres Computers zu verbessern.",
          L"Regelmatig scannen helpt de beveiliging van uw computer te verbeteren.",
          L"Regularne skanowanie pomaga poprawić bezpieczeństwo komputera.",
          L"Scanarea în mod regulat ajută la îmbunătățirea securității computerului dvs.",
          L"Düzenli olarak tarama yapmak bilgisayarınızın güvenliğini artırmanıza yardımcı olur."}},
        {1326,
     {kAC3TextScanNow[0],
      kAC3TextScanNow[1],
      kAC3TextScanNow[2],
      kAC3TextScanNow[3],
      kAC3TextScanNow[4],
      kAC3TextScanNow[5],
      kAC3TextScanNow[6],
      kAC3TextScanNow[7],
      kAC3TextScanNow[8],
      kAC3TextScanNow[9],
      kAC3TextScanNow[10]}},
        {1327,
         {L"Microsoft needs more information about this software",
          L"Microsoft ha bisogno di ulteriori informazioni su questo software",
          L"Microsoft necesita más información sobre este software",
          L"Microsoft a besoin de plus d'informations sur ce logiciel",
          L"Microsoft необходимо больше информации об этом программном обеспечении.",
          L"A Microsoft precisa de mais informações sobre este software",
          L"Microsoft benötigt weitere Informationen zu dieser Software",
          L"Microsoft heeft meer informatie nodig over deze software",
          L"Firma Microsoft potrzebuje więcej informacji na temat tego oprogramowania",
          L"Microsoft are nevoie de mai multe informații despre acest software",
          L"Microsoft'un bu yazılım hakkında daha fazla bilgiye ihtiyacı var"}},
        {1328,
         {L"Sending this information can improve how Windows Defender protects the security of your computer.",
          L"L'invio di queste informazioni può migliorare il modo in cui Windows Defender protegge la sicurezza del tuo computer.",
          L"El envío de esta información puede mejorar la forma en que Windows Defender protege la seguridad de su computadora.",
          L"L'envoi de ces informations peut améliorer la façon dont Windows Defender protège la sécurité de votre ordinateur.",
          L"Отправка этой информации может улучшить то, как Защитник Windows защищает безопасность вашего компьютера.",
          L"O envio dessas informações pode melhorar a forma como o Windows Defender protege a segurança do seu computador.",
          L"Das Senden dieser Informationen kann die Art und Weise verbessern, wie Windows Defender die Sicherheit Ihres Computers schützt.",
          L"Het verzenden van deze informatie kan de manier verbeteren waarop Windows Defender de beveiliging van uw computer beschermt.",
          L"Wysłanie tych informacji może poprawić sposób, w jaki Windows Defender chroni bezpieczeństwo Twojego komputera.",
          L"Trimiterea acestor informații poate îmbunătăți modul în care Windows Defender protejează securitatea computerului dvs.",
          L"Bu bilgilerin gönderilmesi, Windows Defender'ın bilgisayarınızın güvenliğini koruma biçimini iyileştirebilir."}},
        {1329,
     {kAC3TextViewDetails[0],
      kAC3TextViewDetails[1],
      kAC3TextViewDetails[2],
      kAC3TextViewDetails[3],
      kAC3TextViewDetails[4],
      kAC3TextViewDetails[5],
      kAC3TextViewDetails[6],
      kAC3TextViewDetails[7],
      kAC3TextViewDetails[8],
      kAC3TextViewDetails[9],
      kAC3TextViewDetails[10]}},
        {1330,
         {L"Send information", L"Invia informazioni", L"Enviar información",
          L"Envoyer des informations", L"Отправить информацию", L"Enviar informações",
          L"Informationen senden", L"Informatie verzenden", L"Wyślij informację",
          L"Trimiteți informații", L"Bilgi gönder"}},
        {1331,
     {kAC3TextRestartRequired[0],
      kAC3TextRestartRequired[1],
      kAC3TextRestartRequired[2],
      kAC3TextRestartRequired[3],
      kAC3TextRestartRequired[4],
      kAC3TextRestartRequired[5],
      kAC3TextRestartRequired[6],
      kAC3TextRestartRequired[7],
      kAC3TextRestartRequired[8],
      kAC3TextRestartRequired[9],
      kAC3TextRestartRequired[10]}},
        {1332,
         {L"To complete the cleaning process you need to restart your computer.",
          L"Per completare il processo di pulizia è necessario riavviare il computer.",
          L"Para completar el proceso de limpieza necesita reiniciar su computadora.",
          L"Pour terminer le processus de nettoyage, vous devez redémarrer votre ordinateur.",
          L"Для завершения процесса очистки необходимо перезагрузить компьютер.",
          L"Para concluir o processo de limpeza é necessário reiniciar o computador.",
          L"Um den Reinigungsvorgang abzuschließen, müssen Sie Ihren Computer neu starten.",
          L"Om het schoonmaakproces te voltooien, moet u uw computer opnieuw opstarten.",
          L"Aby zakończyć proces czyszczenia, należy ponownie uruchomić komputer.",
          L"Pentru a finaliza procesul de curățare, trebuie să reporniți computerul.",
          L"Temizleme işlemini tamamlamak için bilgisayarınızı yeniden başlatmanız gerekir."}},
        {1333,
         {L"Rest&art", L"Ri&avvia", L"&Reiniciar", L"&Redémarrer", L"&Перезагрузить", L"&Reiniciar",
          L"&Neu starten", L"&Opnieuw opstarten", L"&Uruchom ponownie", L"&Reporniți",
          L"&Yeniden başlat"}},
        {1334,
         {L"Review files that Windows Defender will send to Microsoft",
          L"Esaminare i file che Windows Defender invierà a Microsoft",
          L"Revisar archivos que Windows Defender enviará a Microsoft",
          L"Examinez les fichiers que Windows Defender enverra à Microsoft",
          L"Просмотрите файлы, которые Защитник Windows отправит в Microsoft.",
          L"Revise os arquivos que o Windows Defender enviará para a Microsoft",
          L"Überprüfen Sie die Dateien, die Windows Defender an Microsoft sendet",
          L"Bestanden beoordelen die Windows Defender naar Microsoft verzendt",
          L"Przejrzyj pliki, które program Windows Defender wyśle do firmy Microsoft",
          L"Examinați fișierele pe care Windows Defender le va trimite la Microsoft",
          L"Windows Defender'ın Microsoft'a göndereceği dosyaları inceleyin"}},
        {1335,
         {L"Sending this information can improve how Windows Defender protects the security of your computer. Click to view details.",
          L"L'invio di queste informazioni può migliorare il modo in cui Windows Defender protegge la sicurezza del tuo computer. Fare clic per visualizzare i dettagli.", L"El envío de esta información puede mejorar la forma en que Windows Defender protege la seguridad de su computadora. Haga clic para ver los detalles.", L"L'envoi de ces informations peut améliorer la façon dont Windows Defender protège la sécurité de votre ordinateur. Cliquez pour voir les détails.", L"Отправка этой информации может улучшить то, как Защитник Windows защищает безопасность вашего компьютера. Нажмите, чтобы просмотреть подробности.", L"O envio dessas informações pode melhorar a forma como o Windows Defender protege a segurança do seu computador. Clique para ver detalhes.",
          L"Das Senden dieser Informationen kann die Art und Weise verbessern, wie Windows Defender die Sicherheit Ihres Computers schützt. Klicken Sie hier, um Details anzuzeigen.",
          L"Het verzenden van deze informatie kan de manier verbeteren waarop Windows Defender de beveiliging van uw computer beschermt. Klik om details te bekijken.",
          L"Wysłanie tych informacji może poprawić sposób, w jaki Windows Defender chroni bezpieczeństwo Twojego komputera. Kliknij, aby zobaczyć szczegóły.",
          L"Trimiterea acestor informații poate îmbunătăți modul în care Windows Defender protejează securitatea computerului dvs. Faceți clic pentru a vedea detalii.",
          L"Bu bilgilerin gönderilmesi, Windows Defender'ın bilgisayarınızın güvenliğini koruma biçimini iyileştirebilir. Ayrıntıları görüntülemek için tıklayın."}},
        {1336,
     {kAC3TextFullScanRequired[0],
      kAC3TextFullScanRequired[1],
      kAC3TextFullScanRequired[2],
      kAC3TextFullScanRequired[3],
      kAC3TextFullScanRequired[4],
      kAC3TextFullScanRequired[5],
      kAC3TextFullScanRequired[6],
      kAC3TextFullScanRequired[7],
      kAC3TextFullScanRequired[8],
      kAC3TextFullScanRequired[9],
      kAC3TextFullScanRequired[10]}},
        {1337,
         {L"To complete the cleaning process you need to run a full scan to check for any remains of this threat.",
          L"Per completare la pulizia è necessario eseguire un’analisi completa e verificare che non rimangano tracce della minaccia.", L"Para completar el proceso de limpieza, debe ejecutar un análisis completo para comprobar si hay restos de esta amenaza.", L"Pour terminer le processus de nettoyage, vous devez exécuter une analyse complète pour rechercher tout reste de cette menace.", L"Для завершения процесса очистки необходимо запустить полное сканирование на наличие остатков этой угрозы.", L"Para concluir o processo de limpeza é necessário executar uma verificação completa para verificar se há vestígios desta ameaça.", L"Um den Säuberungsprozess abzuschließen, müssen Sie einen vollständigen Scan durchführen, um nach Überresten dieser Bedrohung zu suchen.", L"Om het opschoonproces te voltooien, moet u een volledige scan uitvoeren om te controleren op eventuele overblijfselen van deze bedreiging.",
          L"Aby zakończyć proces czyszczenia, należy przeprowadzić pełne skanowanie w celu sprawdzenia wszelkich pozostałości tego zagrożenia.",
          L"Pentru a finaliza procesul de curățare, trebuie să rulați o scanare completă pentru a verifica dacă există rămășițe ale acestei amenințări.",
          L"Temizleme işlemini tamamlamak için, bu tehdidin kalıntılarını kontrol etmek üzere tam bir tarama yapmanız gerekir."}},
        {1338,
     {kAC3TextFullScanRequired[0],
      kAC3TextFullScanRequired[1],
      kAC3TextFullScanRequired[2],
      kAC3TextFullScanRequired[3],
      kAC3TextFullScanRequired[4],
      kAC3TextFullScanRequired[5],
      kAC3TextFullScanRequired[6],
      kAC3TextFullScanRequired[7],
      kAC3TextFullScanRequired[8],
      kAC3TextFullScanRequired[9],
      kAC3TextFullScanRequired[10]}},
        {1339,
         {L"You should run a full scan to check for any remains of this threat.  Until you run a full scan, your PC might be at risk.",
          L"È necessario eseguire un’analisi completa per verificare che non rimangano tracce della minaccia. Fino al completamento dell’analisi, il PC potrebbe essere a rischio.",
          L"Debe ejecutar un análisis completo para comprobar si hay restos de esta amenaza.  Hasta que ejecute un análisis completo, su PC podría estar en riesgo.",
          L"Vous devez exécuter une analyse complète pour rechercher tout reste de cette menace.  Jusqu'à ce que vous exécutiez une analyse complète, votre PC pourrait être en danger.",
          L"Вам следует запустить полное сканирование, чтобы проверить наличие остатков этой угрозы.  Пока вы не запустите полное сканирование, ваш компьютер может оказаться под угрозой.",
          L"Você deve executar uma verificação completa para verificar se há vestígios desta ameaça.  Até que você execute uma verificação completa, seu PC pode estar em risco.",
          L"Sie sollten einen vollständigen Scan durchführen, um nach Überresten dieser Bedrohung zu suchen.  Bis Sie einen vollständigen Scan durchführen, ist Ihr PC möglicherweise gefährdet.",
          L"U moet een volledige scan uitvoeren om te controleren of er nog resten van deze dreiging zijn.  Totdat u een volledige scan uitvoert, loopt uw pc mogelijk risico.",
          L"Powinieneś przeprowadzić pełne skanowanie, aby sprawdzić, czy nie ma pozostałości tego zagrożenia.  Dopóki nie uruchomisz pełnego skanowania, Twój komputer może być zagrożony.",
          L"Ar trebui să executați o scanare completă pentru a verifica dacă există rămășițe ale acestei amenințări.  Până când executați o scanare completă, computerul dumneavoastră ar putea fi în pericol.",
          L"Bu tehdidin kalıntılarını kontrol etmek için tam bir tarama yapmalısınız.  Tam tarama yapana kadar bilgisayarınız risk altında olabilir."}},
        {1340,
     {kAC3TextScanNow[0],
      kAC3TextScanNow[1],
      kAC3TextScanNow[2],
      kAC3TextScanNow[3],
      kAC3TextScanNow[4],
      kAC3TextScanNow[5],
      kAC3TextScanNow[6],
      kAC3TextScanNow[7],
      kAC3TextScanNow[8],
      kAC3TextScanNow[9],
      kAC3TextScanNow[10]}},
        {1341,
     {kAC3TextAdditionalCleaningRequired[0],
      kAC3TextAdditionalCleaningRequired[1],
      kAC3TextAdditionalCleaningRequired[2],
      kAC3TextAdditionalCleaningRequired[3],
      kAC3TextAdditionalCleaningRequired[4],
      kAC3TextAdditionalCleaningRequired[5],
      kAC3TextAdditionalCleaningRequired[6],
      kAC3TextAdditionalCleaningRequired[7],
      kAC3TextAdditionalCleaningRequired[8],
      kAC3TextAdditionalCleaningRequired[9],
      kAC3TextAdditionalCleaningRequired[10]}},
        {1342,
         {L"Detected threats could not be cleaned. To complete the cleaning process you need to download and run Windows Defender Offline on your PC.",
          L"Non è stato possibile pulire le minacce rilevate. Per completare il processo di pulizia devi scaricare ed eseguire Windows Defender Offline sul tuo PC.",
          L"Las amenazas detectadas no se pudieron limpiar. Para completar el proceso de limpieza, debe descargar y ejecutar Windows Defender sin conexión en su PC.",
          L"Les menaces détectées n'ont pas pu être nettoyées. Pour terminer le processus de nettoyage, vous devez télécharger et exécuter Windows Defender hors ligne sur votre PC.", L"Обнаруженные угрозы не удалось очистить. Чтобы завершить процесс очистки, вам необходимо загрузить и запустить Автономный Защитник Windows на своем компьютере.", L"As ameaças detectadas não puderam ser limpas. Para concluir o processo de limpeza, você precisa baixar e executar o Windows Defender Offline em seu PC.", L"Erkannte Bedrohungen konnten nicht bereinigt werden. Um den Reinigungsvorgang abzuschließen, müssen Sie Windows Defender Offline herunterladen und auf Ihrem PC ausführen.",
          L"Gedetecteerde bedreigingen konden niet worden opgeschoond. Om het opschoonproces te voltooien, moet u Windows Defender Offline downloaden en uitvoeren op uw pc.",
          L"Nie można było usunąć wykrytych zagrożeń. Aby zakończyć proces czyszczenia, musisz pobrać i uruchomić program Windows Defender Offline na swoim komputerze.",
          L"Amenințările detectate nu au putut fi curățate. Pentru a finaliza procesul de curățare, trebuie să descărcați și să rulați Windows Defender Offline pe computer.",
          L"Algılanan tehditler temizlenemedi. Temizleme işlemini tamamlamak için bilgisayarınıza Windows Defender Çevrimdışı indirip çalıştırmanız gerekir."}},
        {1343,
     {kAC3TextAdditionalCleaningRequired[0],
      kAC3TextAdditionalCleaningRequired[1],
      kAC3TextAdditionalCleaningRequired[2],
      kAC3TextAdditionalCleaningRequired[3],
      kAC3TextAdditionalCleaningRequired[4],
      kAC3TextAdditionalCleaningRequired[5],
      kAC3TextAdditionalCleaningRequired[6],
      kAC3TextAdditionalCleaningRequired[7],
      kAC3TextAdditionalCleaningRequired[8],
      kAC3TextAdditionalCleaningRequired[9],
      kAC3TextAdditionalCleaningRequired[10]}},
        {1344,
         {L"Download and run Windows Defender Offline on your PC.",
          L"Scarica ed esegui Windows Defender Offline sul tuo PC.",
          L"Descargue y ejecute Windows Defender sin conexión en su PC.",
          L"Téléchargez et exécutez Windows Defender hors ligne sur votre PC.",
          L"Загрузите и запустите Автономный Защитник Windows на своем ПК.",
          L"Baixe e execute o Windows Defender Offline em seu PC.",
          L"Laden Sie Windows Defender Offline herunter und führen Sie es auf Ihrem PC aus.",
          L"Download Windows Defender Offline en voer het uit op uw pc.",
          L"Pobierz i uruchom Windows Defender Offline na swoim komputerze.",
          L"Descărcați și rulați Windows Defender Offline pe computer.",
          L"Windows Defender Çevrimdışı'nı bilgisayarınıza indirip çalıştırın."}},
        {1345,
         {L"Download", L"Scarica", L"Descargar", L"Télécharger", L"Скачать", L"Baixar",
          L"Herunterladen", L"Downloaden", L"Pobierz", L"Descărcați", L"İndirmek"}},
        {1346,
     {kAC3TextDefenderNeedsAttention[0],
      kAC3TextDefenderNeedsAttention[1],
      kAC3TextDefenderNeedsAttention[2],
      kAC3TextDefenderNeedsAttention[3],
      kAC3TextDefenderNeedsAttention[4],
      kAC3TextDefenderNeedsAttention[5],
      kAC3TextDefenderNeedsAttention[6],
      kAC3TextDefenderNeedsAttention[7],
      kAC3TextDefenderNeedsAttention[8],
      kAC3TextDefenderNeedsAttention[9],
      kAC3TextDefenderNeedsAttention[10]}},
        {1347,
         {L"Windows Defender requires your attention to protect your PC.",
          L"Windows Defender richiede la tua attenzione per proteggere il tuo PC.",
          L"Windows Defender requiere su atención para proteger su PC.",
          L"Windows Defender requiert votre attention pour protéger votre PC.",
          L"Защитник Windows требует вашего внимания для защиты вашего компьютера.",
          L"O Windows Defender requer sua atenção para proteger seu PC.",
          L"Windows Defender erfordert Ihre Aufmerksamkeit, um Ihren PC zu schützen.",
          L"Windows Defender vereist uw aandacht om uw pc te beschermen.",
          L"Windows Defender wymaga Twojej uwagi, aby chronić Twój komputer.",
          L"Windows Defender necesită atenția dvs. pentru a vă proteja computerul.",
          L"Windows Defender, bilgisayarınızı korumak için dikkatinizi gerektirir."}},
        {1348,
     {kAC3TextDefenderNeedsAttention[0],
      kAC3TextDefenderNeedsAttention[1],
      kAC3TextDefenderNeedsAttention[2],
      kAC3TextDefenderNeedsAttention[3],
      kAC3TextDefenderNeedsAttention[4],
      kAC3TextDefenderNeedsAttention[5],
      kAC3TextDefenderNeedsAttention[6],
      kAC3TextDefenderNeedsAttention[7],
      kAC3TextDefenderNeedsAttention[8],
      kAC3TextDefenderNeedsAttention[9],
      kAC3TextDefenderNeedsAttention[10]}},
        {1349,
         {L"Windows Defender requires your attention. Click to view details.",
          L"Windows Defender richiede la tua attenzione. Fare clic per visualizzare i dettagli.",
          L"Windows Defender requiere su atención. Haga clic para ver los detalles.",
          L"Windows Defender requiert votre attention. Cliquez pour voir les détails.",
          L"Защитник Windows требует вашего внимания. Нажмите, чтобы просмотреть подробности.",
          L"O Windows Defender requer sua atenção. Clique para ver detalhes.",
          L"Windows Defender erfordert Ihre Aufmerksamkeit. Klicken Sie hier, um Details anzuzeigen.",
          L"Windows Defender vereist uw aandacht. Klik om details te bekijken.",
          L"Windows Defender wymaga Twojej uwagi. Kliknij, aby zobaczyć szczegóły.",
          L"Windows Defender necesită atenția dvs. Faceți clic pentru a vedea detalii.",
          L"Windows Defender dikkatinizi gerektiriyor. Ayrıntıları görüntülemek için tıklayın."}},
        {1350,
     {kAC3TextViewDetails[0],
      kAC3TextViewDetails[1],
      kAC3TextViewDetails[2],
      kAC3TextViewDetails[3],
      kAC3TextViewDetails[4],
      kAC3TextViewDetails[5],
      kAC3TextViewDetails[6],
      kAC3TextViewDetails[7],
      kAC3TextViewDetails[8],
      kAC3TextViewDetails[9],
      kAC3TextViewDetails[10]}},
        {1500,
     {L"HomeGroup",
      L"Gruppo Home",
      L"Grupo Hogar",
      L"Groupe résidentiel",
      L"Домашняя группа",
      L"Grupo Doméstico",
      L"Heimnetzgruppe",
      L"Thuisgroep",
      L"Grupa domowa",
      L"Grup de domiciliu",
      L"Ev Grubu"}},
        {1501,
     {L"Homegroup password was reset",
      L"La password del Gruppo Home è stata reimpostata",
      L"Se restableció la contraseña del grupo en el hogar",
      L"Le mot de passe du groupe résidentiel a été réinitialisé",
      L"Пароль домашней группы был сброшен",
      L"A senha do grupo doméstico foi redefinida",
      L"Das Passwort der Heimnetzgruppe wurde zurückgesetzt",
      L"Wachtwoord voor thuisgroep is gereset",
      L"Hasło grupy domowej zostało zresetowane",
      L"Parola grupului de domiciliu a fost resetată",
      L"Ev grubu şifresi sıfırlandı"}},
        {1502,
     {L"To reconnect to the homegroup, type the new password.",
      L"Per riconnettersi al Gruppo Home, digitare la nuova password.",
      L"Para volver a conectarse al grupo en el hogar, escriba la nueva contraseña.",
      L"Pour vous reconnecter au groupe résidentiel, saisissez le nouveau mot de passe.",
      L"Чтобы повторно подключиться к домашней группе, введите новый пароль.",
      L"Para reconectar-se ao grupo doméstico, digite a nova senha.",
      L"Um die Verbindung zur Heimnetzgruppe wiederherzustellen, geben Sie das neue Passwort ein.",
      L"Om opnieuw verbinding te maken met de thuisgroep, typt u het nieuwe wachtwoord.",
      L"Aby ponownie połączyć się z grupą domową, wpisz nowe hasło.",
      L"Pentru a vă reconecta la grupul de acasă, introduceți noua parolă.",
      L"Ev grubuna yeniden bağlanmak için yeni şifreyi yazın."}},
        {1503,
         {L"Type the password", L"Digitare la password", L"Escriba la contraseña",
          L"Tapez le mot de passe", L"Введите пароль", L"Digite a senha",
          L"Geben Sie das Passwort ein", L"Typ het wachtwoord", L"Wpisz hasło",
          L"Introduceți parola", L"Şifreyi yazın"}},
        {1504,
         {L"HomeGroup is sharing files", L"Il Gruppo Home sta condividendo file",
          L"Grupo Hogar está compartiendo archivos", L"HomeGroup partage des fichiers",
          L"Домашняя группа обменивается файлами",
          L"O grupo doméstico está compartilhando arquivos", L"HomeGroup teilt Dateien",
          L"Thuisgroep deelt bestanden", L"Grupa domowa udostępnia pliki",
          L"HomeGroup partajează fișiere", L"Ev Grubu dosya paylaşıyor"}},
        {1505,
     {L"Sharing settings are being applied to your homegroup files and folders.",
      L"Le impostazioni di condivisione vengono applicate ai file e alle cartelle del Gruppo Home.",
      L"La configuración de uso compartido se está aplicando a los archivos y carpetas de su grupo en el hogar.",
      L"Les paramètres de partage sont appliqués aux fichiers et dossiers de votre groupe résidentiel.",
      L"Настройки общего доступа применяются к файлам и папкам вашей домашней группы.",
      L"As configurações de compartilhamento estão sendo aplicadas aos arquivos e pastas do seu grupo doméstico.",
      L"Freigabeeinstellungen werden auf Ihre Heimnetzgruppendateien und -ordner angewendet.",
      L"De instellingen voor delen worden toegepast op uw thuisgroepbestanden en -mappen.",
      L"Ustawienia udostępniania są stosowane do plików i folderów grupy domowej.",
      L"Setările de partajare sunt aplicate fișierelor și folderelor din grupul dvs. de domiciliu.",
      L"Paylaşım ayarları ev grubu dosyalarınıza ve klasörlerinize uygulanıyor."}},
        {1506,
     {kAC3TextViewHomeGroupSettings[0],
      kAC3TextViewHomeGroupSettings[1],
      kAC3TextViewHomeGroupSettings[2],
      kAC3TextViewHomeGroupSettings[3],
      kAC3TextViewHomeGroupSettings[4],
      kAC3TextViewHomeGroupSettings[5],
      kAC3TextViewHomeGroupSettings[6],
      kAC3TextViewHomeGroupSettings[7],
      kAC3TextViewHomeGroupSettings[8],
      kAC3TextViewHomeGroupSettings[9],
      kAC3TextViewHomeGroupSettings[10]}},
        {1507,
     {L"You belong to a homegroup",
      L"Il computer appartiene a un Gruppo Home",
      L"Perteneces a un grupo en el hogar",
      L"Vous appartenez à un groupe résidentiel",
      L"Вы принадлежите к домашней группе",
      L"Você pertence a um grupo doméstico",
      L"Sie gehören zu einer Heimnetzgruppe",
      L"Je behoort tot een thuisgroep",
      L"Należysz do grupy domowej",
      L"Faceți parte dintr-un grup de domiciliu",
      L"Bir ev grubuna aitsiniz"}},
        {1508,
     {L"This computer belongs to a homegroup.",
      L"Questo computer appartiene a un Gruppo Home.",
      L"Esta computadora pertenece a un grupo en el hogar.",
      L"Cet ordinateur appartient à un groupe résidentiel.",
      L"Этот компьютер принадлежит к домашней группе.",
      L"Este computador pertence a um grupo doméstico.",
      L"Dieser Computer gehört zu einer Heimnetzgruppe.",
      L"Deze computer behoort tot een thuisgroep.",
      L"Ten komputer należy do grupy domowej.",
      L"Acest computer aparține unui grup de domiciliu.",
      L"Bu bilgisayar bir ev grubuna ait."}},
        {1509,
     {kAC3TextViewHomeGroupSettings[0],
      kAC3TextViewHomeGroupSettings[1],
      kAC3TextViewHomeGroupSettings[2],
      kAC3TextViewHomeGroupSettings[3],
      kAC3TextViewHomeGroupSettings[4],
      kAC3TextViewHomeGroupSettings[5],
      kAC3TextViewHomeGroupSettings[6],
      kAC3TextViewHomeGroupSettings[7],
      kAC3TextViewHomeGroupSettings[8],
      kAC3TextViewHomeGroupSettings[9],
      kAC3TextViewHomeGroupSettings[10]}},
        {1510,
     {L"A homegroup is available",
      L"È disponibile un Gruppo Home",
      L"Hay un grupo en el hogar disponible",
      L"Un groupe résidentiel est disponible",
      L"Доступна домашняя группа.",
      L"Um grupo doméstico está disponível",
      L"Eine Heimnetzgruppe ist verfügbar",
      L"Er is een thuisgroep beschikbaar",
      L"Dostępna jest grupa domowa",
      L"Este disponibil un grup de domiciliu",
      L"Bir ev grubu mevcut"}},
        {1511,
     {kAC3TextShareFilesAndPrinters[0],
      kAC3TextShareFilesAndPrinters[1],
      kAC3TextShareFilesAndPrinters[2],
      kAC3TextShareFilesAndPrinters[3],
      kAC3TextShareFilesAndPrinters[4],
      kAC3TextShareFilesAndPrinters[5],
      kAC3TextShareFilesAndPrinters[6],
      kAC3TextShareFilesAndPrinters[7],
      kAC3TextShareFilesAndPrinters[8],
      kAC3TextShareFilesAndPrinters[9],
      kAC3TextShareFilesAndPrinters[10]}},
        {1512,
         {L"Join now", L"Partecipa ora", L"Únete ahora", L"Inscrivez-vous maintenant",
          L"Присоединяйтесь сейчас", L"Cadastre-se agora", L"Jetzt anmelden", L"Meld je nu aan",
          L"Dołącz teraz", L"Alăturați-vă acum", L"Şimdi katıl"}},
        {1513,
     {L"A homegroup can be created",
      L"È possibile creare un Gruppo Home",
      L"Se puede crear un grupo en el hogar",
      L"Un groupe résidentiel peut être créé",
      L"Домашнюю группу можно создать",
      L"Um grupo doméstico pode ser criado",
      L"Eine Heimnetzgruppe kann erstellt werden",
      L"Er kan een thuisgroep worden aangemaakt",
      L"Można utworzyć grupę domową",
      L"Se poate crea un grup de domiciliu",
      L"Ev grubu oluşturulabilir"}},
        {1514,
     {kAC3TextShareFilesAndPrinters[0],
      kAC3TextShareFilesAndPrinters[1],
      kAC3TextShareFilesAndPrinters[2],
      kAC3TextShareFilesAndPrinters[3],
      kAC3TextShareFilesAndPrinters[4],
      kAC3TextShareFilesAndPrinters[5],
      kAC3TextShareFilesAndPrinters[6],
      kAC3TextShareFilesAndPrinters[7],
      kAC3TextShareFilesAndPrinters[8],
      kAC3TextShareFilesAndPrinters[9],
      kAC3TextShareFilesAndPrinters[10]}},
        {1515,
     {L"Create a homegroup",
      L"Crea un Gruppo Home",
      L"Crear un grupo en el hogar",
      L"Créer un groupe résidentiel",
      L"Создать домашнюю группу",
      L"Criar um grupo doméstico",
      L"Heimnetzgruppe erstellen",
      L"Een thuisgroep maken",
      L"Utwórz grupę domową",
      L"Creați un grup de domiciliu",
      L"Ev grubu oluştur"}},
        {1516,
     {L"HomeGroup isn't available",
      L"Il Gruppo Home non è disponibile",
      L"El Grupo Hogar no está disponible",
      L"Le groupe résidentiel n'est pas disponible",
      L"Домашняя группа недоступна",
      L"O grupo doméstico não está disponível",
      L"HomeGroup ist nicht verfügbar",
      L"Thuisgroep is niet beschikbaar",
      L"Grupa domowa nie jest dostępna",
      L"Grup de domiciliu nu este disponibil",
      L"Ev Grubu kullanılamıyor"}},
        {1517,
     {L"You can't access or create a homegroup right now.",
      L"Al momento non è possibile accedere a un Gruppo Home o crearne uno.",
      L"No puede acceder ni crear un grupo en el hogar en este momento.",
      L"Vous ne pouvez pas accéder ou créer un groupe résidentiel pour le moment.",
      L"Вы не можете получить доступ к домашней группе или создать ее прямо сейчас.",
      L"Você não pode acessar ou criar um grupo doméstico no momento.",
      L"Sie können derzeit nicht auf eine Heimnetzgruppe zugreifen oder eine solche erstellen.",
      L"Je kunt momenteel geen thuisgroep openen of aanmaken.",
      L"Nie możesz teraz uzyskać dostępu do grupy domowej ani jej utworzyć.",
      L"Nu puteți accesa sau crea un grup de domiciliu în acest moment.",
      L"Şu anda bir ev grubuna erişemez veya bir ev grubu oluşturamazsınız."}},
        {1518,
     {kAC3TextViewHomeGroupSettings[0],
      kAC3TextViewHomeGroupSettings[1],
      kAC3TextViewHomeGroupSettings[2],
      kAC3TextViewHomeGroupSettings[3],
      kAC3TextViewHomeGroupSettings[4],
      kAC3TextViewHomeGroupSettings[5],
      kAC3TextViewHomeGroupSettings[6],
      kAC3TextViewHomeGroupSettings[7],
      kAC3TextViewHomeGroupSettings[8],
      kAC3TextViewHomeGroupSettings[9],
      kAC3TextViewHomeGroupSettings[10]}},
        {1519,
         {L"Untrusted printer", L"Stampante non attendibile", L"Impresora no confiable",
          L"Imprimante non fiable", L"Недоверенный принтер", L"Impressora não confiável",
          L"Nicht vertrauenswürdiger Drucker", L"Niet-vertrouwde printer", L"Niezaufana drukarka",
          L"Imprimantă neîncrezătoare", L"Güvenilmeyen yazıcı"}},
        {1520,
         {L"An untrusted printer can't be shared through HomeGroup.",
          L"Una stampante non attendibile non può essere condivisa tramite Gruppo Home.",
          L"Una impresora que no es de confianza no se puede compartir a través del Grupo Hogar.",
          L"Une imprimante non fiable ne peut pas être partagée via HomeGroup.",
          L"Ненадежный принтер не может быть доступен через HomeGroup.",
          L"Uma impressora não confiável não pode ser compartilhada através do HomeGroup.",
          L"Ein nicht vertrauenswürdiger Drucker kann nicht über die Heimnetzgruppe freigegeben werden.",
          L"Een niet-vertrouwde printer kan niet worden gedeeld via Thuisgroep.",
          L"Niezaufana drukarka nie może być udostępniana poprzez HomeGroup.",
          L"O imprimantă care nu este de încredere nu poate fi partajată prin HomeGroup.",
          L"Güvenilmeyen bir yazıcı Ev Grubu aracılığıyla paylaşılamaz."}},
        {1521,
     {kAC3TextViewHomeGroupSettings[0],
      kAC3TextViewHomeGroupSettings[1],
      kAC3TextViewHomeGroupSettings[2],
      kAC3TextViewHomeGroupSettings[3],
      kAC3TextViewHomeGroupSettings[4],
      kAC3TextViewHomeGroupSettings[5],
      kAC3TextViewHomeGroupSettings[6],
      kAC3TextViewHomeGroupSettings[7],
      kAC3TextViewHomeGroupSettings[8],
      kAC3TextViewHomeGroupSettings[9],
      kAC3TextViewHomeGroupSettings[10]}},
        {1700,
         {L"File History", L"Cronologia file", L"Historial de archivos", L"Historique des fichiers",
          L"История файлов", L"Histórico de Arquivos", L"Dateiverlauf", L"Bestandsgeschiedenis",
          L"Historia pliku", L"Istoricul fișierelor", L"Dosya Geçmişi"}},
        {1702,
         {L"Off", L"Disattivata", L"Desactivado", L"Désactivé", L"Выкл.", L"Desligado", L"Aus",
          L"Uit", L"Wyłączone", L"Oprit", L"Kapalı"}},
        {1703,
         {L"Disabled by Group Policy", L"Disabilitato da Criteri di gruppo",
          L"Deshabilitado por la Política de Grupo", L"Désactivé par la stratégie de groupe",
          L"Отключено групповой политикой", L"Desabilitado pela Política de Grupo",
          L"Durch Gruppenrichtlinie deaktiviert", L"Uitgeschakeld door groepsbeleid",
          L"Wyłączone przez zasady grupy", L"Dezactivat de politica de grup",
          L"Grup İlkesi tarafından devre dışı bırakıldı"}},
        {1704,
     {kAC3TextActionNeeded[0],
      kAC3TextActionNeeded[1],
      kAC3TextActionNeeded[2],
      kAC3TextActionNeeded[3],
      kAC3TextActionNeeded[4],
      kAC3TextActionNeeded[5],
      kAC3TextActionNeeded[6],
      kAC3TextActionNeeded[7],
      kAC3TextActionNeeded[8],
      kAC3TextActionNeeded[9],
      kAC3TextActionNeeded[10]}},
        {1705,
     {kAC3TextEnabledStatus[0],
      kAC3TextEnabledStatus[1],
      kAC3TextEnabledStatus[2],
      kAC3TextEnabledStatus[3],
      kAC3TextEnabledStatus[4],
      kAC3TextEnabledStatus[5],
      kAC3TextEnabledStatus[6],
      kAC3TextEnabledStatus[7],
      kAC3TextEnabledStatus[8],
      kAC3TextEnabledStatus[9],
      kAC3TextEnabledStatus[10]}},
        {1706,
         {L"Running", L"In esecuzione", L"En ejecución", L"En cours d’exécution", L"Выполняется",
          L"Em execução", L"Wird ausgeführt", L"Wordt uitgevoerd", L"W trakcie działania",
          L"În curs de execuție", L"Çalışıyor"}},
        {1710,
         {L"File History is off.", L"La Cronologia file è disattivata.",
          L"El historial de archivos está desactivado.",
          L"L'historique des fichiers est désactivé.", L"История файлов отключена.",
          L"O histórico de arquivos está desativado.", L"Der Dateiverlauf ist deaktiviert.",
          L"Bestandsgeschiedenis is uitgeschakeld.", L"Historia plików jest wyłączona.",
          L"Istoricul fișierelor este dezactivat.", L"Dosya Geçmişi kapalı."}},
        {1711,
         {L"Reselect your File History drive", L"Riselezionare l'unità Cronologia file",
          L"Vuelva a seleccionar su unidad de Historial de archivos",
          L"Resélectionnez votre lecteur d’historique des fichiers",
          L"Повторно выберите диск с историей файлов.",
          L"Selecione novamente sua unidade de histórico de arquivos",
          L"Wählen Sie Ihr Dateiversionslaufwerk erneut aus",
          L"Selecteer uw bestandsgeschiedenisstation opnieuw",
          L"Wybierz ponownie dysk Historii plików", L"Reselectați unitatea Istoricul fișierelor",
          L"Dosya Geçmişi sürücünüzü yeniden seçin"}},
        {1712,
         {L"We found errors in your File History settings. Reselect your drive.",
          L"Abbiamo rilevato errori nelle impostazioni della Cronologia file. Riseleziona l'unità.",
          L"Encontramos errores en la configuración de su Historial de archivos. Vuelva a seleccionar su unidad.",
          L"Nous avons trouvé des erreurs dans les paramètres de votre historique des fichiers. Resélectionnez votre lecteur.",
          L"Мы обнаружили ошибки в настройках истории файлов. Повторно выберите свой диск.",
          L"Encontramos erros nas configurações do histórico de arquivos. Selecione novamente sua unidade.",
          L"Wir haben Fehler in Ihren Dateiversionseinstellungen gefunden. Wählen Sie Ihr Laufwerk erneut aus.",
          L"We hebben fouten gevonden in de instellingen voor Bestandsgeschiedenis. Selecteer uw schijf opnieuw.",
          L"Znaleźliśmy błędy w ustawieniach Historii plików. Wybierz ponownie dysk.",
          L"Am găsit erori în setările pentru Istoricul fișierelor. Reselectați unitatea dvs.",
          L"Dosya Geçmişi ayarlarınızda hatalar bulduk. Sürücünüzü yeniden seçin."}},
        {1713,
         {L"Select a different File History drive",
          L"Selezionare un'unità diversa di Cronologia file",
          L"Seleccione una unidad de Historial de archivos diferente",
          L"Sélectionnez un autre lecteur d'historique des fichiers",
          L"Выбор другого диска с историей файлов",
          L"Selecione uma unidade de histórico de arquivos diferente",
          L"Wählen Sie ein anderes Dateiversionslaufwerk aus",
          L"Selecteer een ander station voor bestandsgeschiedenis",
          L"Wybierz inny dysk Historii plików",
          L"Selectați o altă unitate pentru Istoricul fișierelor",
          L"Farklı bir Dosya Geçmişi sürücüsü seçin"}},
        {1714,
         {L"Your File History drive is full. Select a different drive to keep saving copies of your files.",
          L"L'unità Cronologia file è piena. Seleziona un'unità diversa per continuare a salvare copie dei tuoi file.",
          L"Su unidad de Historial de archivos está llena. Seleccione una unidad diferente para seguir guardando copias de sus archivos.",
          L"Votre lecteur d'historique des fichiers est plein. Sélectionnez un autre lecteur pour continuer à enregistrer des copies de vos fichiers.",
          L"Ваш диск с историей файлов заполнен. Выберите другой диск, чтобы продолжать сохранять копии файлов.",
          L"Sua unidade de histórico de arquivos está cheia. Selecione uma unidade diferente para continuar salvando cópias de seus arquivos.",
          L"Ihr Dateiversionslaufwerk ist voll. Wählen Sie ein anderes Laufwerk aus, um weiterhin Kopien Ihrer Dateien zu speichern.",
          L"Uw schijf met bestandsgeschiedenis is vol. Selecteer een ander station om kopieën van uw bestanden te blijven opslaan.",
          L"Twój dysk Historii plików jest pełny. Wybierz inny dysk, aby nadal zapisywać kopie plików.",
          L"Unitatea dvs. Istoricul fișierelor este plină. Selectați o altă unitate pentru a continua să salvați copii ale fișierelor dvs.",
          L"Dosya Geçmişi sürücünüz dolu. Dosyalarınızın kopyalarını kaydetmeye devam etmek için farklı bir sürücü seçin."}},
        {1716,
         {L"Files last copied on: %2\nYour File History drive is full. Select a different drive to keep saving copies of your files.",
          L"Ultima copia dei file in data: %2\nL'unità Cronologia file è piena. Seleziona un'unità diversa per continuare a salvare copie dei tuoi file.", L"Los archivos copiados por última vez en:%2\nSu unidad de Historial de archivos está llena. Seleccione una unidad diferente para seguir guardando copias de sus archivos.", L"Fichiers copiés pour la dernière fois sur :%2\nVotre lecteur d'historique des fichiers est plein. Sélectionnez un autre lecteur pour continuer à enregistrer des copies de vos fichiers.", L"Последнее копирование файлов:%2\nВаш диск с историей файлов заполнен. Выберите другой диск, чтобы продолжать сохранять копии файлов.",
          L"Últimos arquivos copiados em:%2\nSua unidade de histórico de arquivos está cheia. Selecione uma unidade diferente para continuar salvando cópias de seus arquivos.",
          L"Zuletzt kopierte Dateien:%2\nIhr Dateiversionslaufwerk ist voll. Wählen Sie ein anderes Laufwerk aus, um weiterhin Kopien Ihrer Dateien zu speichern.",
          L"Bestanden laatst gekopieerd op:%2\nUw schijf voor bestandsgeschiedenis is vol. Selecteer een ander station om kopieën van uw bestanden te blijven opslaan.",
          L"Pliki ostatnio skopiowane:%2\nTwój dysk Historii plików jest pełny. Wybierz inny dysk, aby nadal zapisywać kopie plików.",
          L"Ultima copie a fișierelor pe:%2\nUnitatea dvs. Istoricul fișierelor este plină. Selectați o altă unitate pentru a continua să salvați copii ale fișierelor dvs.",
          L"En son kopyalanan dosyalar:%2\nDosya Geçmişi sürücünüz dolu. Dosyalarınızın kopyalarını kaydetmeye devam etmek için farklı bir sürücü seçin."}},
        {1717,
         {L"Change how long File History keeps files",
          L"Modifica la durata della conservazione dei file nella Cronologia file",
          L"Cambiar cuánto tiempo el Historial de archivos conserva los archivos",
          L"Modifier la durée pendant laquelle l'historique des fichiers conserve les fichiers",
          L"Изменение срока хранения файлов в истории файлов.",
          L"Alterar por quanto tempo o Histórico de Arquivos mantém os arquivos",
          L"Ändern Sie, wie lange der Dateiverlauf Dateien speichert",
          L"Wijzig hoe lang Bestandsgeschiedenis bestanden bewaart",
          L"Zmień czas przechowywania plików w Historii plików",
          L"Modificați cât timp se păstrează fișierele în Istoricul fișierelor",
          L"Dosya Geçmişi'nin dosyaları ne kadar süre saklayacağını değiştirme"}},
        {1718,
         {L"Your File History drive is almost full. Select a different drive to keep saving copies of your files.",
          L"L'unità Cronologia file è quasi piena. Seleziona un'unità diversa per continuare a salvare copie dei tuoi file.",
          L"Su unidad de Historial de archivos está casi llena. Seleccione una unidad diferente para seguir guardando copias de sus archivos.",
          L"Votre lecteur d'historique des fichiers est presque plein. Sélectionnez un autre lecteur pour continuer à enregistrer des copies de vos fichiers.",
          L"Ваш диск с историей файлов почти заполнен. Выберите другой диск, чтобы продолжать сохранять копии файлов.",
          L"Sua unidade de Histórico de Arquivos está quase cheia. Selecione uma unidade diferente para continuar salvando cópias de seus arquivos.",
          L"Ihr Dateiversionslaufwerk ist fast voll. Wählen Sie ein anderes Laufwerk aus, um weiterhin Kopien Ihrer Dateien zu speichern.",
          L"Uw schijf met bestandsgeschiedenis is bijna vol. Selecteer een ander station om kopieën van uw bestanden te blijven opslaan.",
          L"Twój dysk Historii plików jest prawie pełny. Wybierz inny dysk, aby nadal zapisywać kopie plików.",
          L"Unitatea dvs. Istoricul fișierelor este aproape plină. Selectați o altă unitate pentru a continua să salvați copii ale fișierelor dvs.",
          L"Dosya Geçmişi sürücünüz neredeyse dolu. Dosyalarınızın kopyalarını kaydetmeye devam etmek için farklı bir sürücü seçin."}},
        {1720,
         {L"Files last copied on: %2\nYour File History drive is almost full. Select a different drive to keep saving copies of your files.",
          L"Ultima copia dei file in data: %2\nL'unità Cronologia file è quasi piena. Seleziona un'unità diversa per continuare a salvare copie dei tuoi file.", L"Los archivos copiados por última vez en:%2\nSu unidad de Historial de archivos está casi llena. Seleccione una unidad diferente para seguir guardando copias de sus archivos.", L"Fichiers copiés pour la dernière fois sur :%2\nVotre lecteur d'historique des fichiers est presque plein. Sélectionnez un autre lecteur pour continuer à enregistrer des copies de vos fichiers.", L"Последнее копирование файлов:%2\nВаш диск с историей файлов почти заполнен. Выберите другой диск, чтобы продолжать сохранять копии файлов.",
          L"Últimos arquivos copiados em:%2\nSua unidade de histórico de arquivos está quase cheia. Selecione uma unidade diferente para continuar salvando cópias de seus arquivos.",
          L"Dateien zuletzt kopiert am:%2\nIhr Dateiversionslaufwerk ist fast voll. Wählen Sie ein anderes Laufwerk aus, um weiterhin Kopien Ihrer Dateien zu speichern.",
          L"Bestanden laatst gekopieerd op:%2\nUw schijf voor bestandsgeschiedenis is bijna vol. Selecteer een ander station om kopieën van uw bestanden te blijven opslaan.",
          L"Pliki ostatnio kopiowane:%2\nTwój dysk Historii plików jest prawie pełny. Wybierz inny dysk, aby nadal zapisywać kopie plików.",
          L"Fișierele copiate ultima dată pe:%2\nUnitatea dvs. Istoricul fișierelor este aproape plină. Selectați o altă unitate pentru a continua să salvați copii ale fișierelor dvs.",
          L"En son kopyalanan dosyalar:%2\nDosya Geçmişi sürücünüz neredeyse dolu. Dosyalarınızın kopyalarını kaydetmeye devam etmek için farklı bir sürücü seçin."}},
        {1721,
         {L"Reconnect your drive", L"Ricollegare l'unità", L"Vuelva a conectar su unidad",
          L"Reconnectez votre lecteur", L"Переподключите накопитель", L"Reconecte sua unidade",
          L"Schließen Sie Ihr Laufwerk wieder an", L"Sluit uw schijf opnieuw aan",
          L"Podłącz ponownie dysk", L"Reconectați-vă unitatea", L"Sürücünüzü yeniden bağlayın"}},
        {1722,
         {L"Your File History drive was disconnected for too long. To keep saving copies of your files, reconnect your drive and then run a backup.",
          L"L'unità Cronologia file è stata disconnessa per troppo tempo. Per continuare a salvare copie dei tuoi file, ricollega l'unità ed esegui un backup.",
          L"Su unidad de Historial de archivos estuvo desconectada durante demasiado tiempo. Para seguir guardando copias de sus archivos, vuelva a conectar su disco y luego ejecute una copia de seguridad.",
          L"Votre lecteur d'historique des fichiers a été déconnecté pendant trop longtemps. Pour continuer à enregistrer des copies de vos fichiers, reconnectez votre lecteur, puis exécutez une sauvegarde.",
          L"Ваш диск с историей файлов был отключен слишком долго. Чтобы продолжить сохранение копий файлов, повторно подключите диск, а затем запустите резервное копирование.", L"Sua unidade de histórico de arquivos ficou desconectada por muito tempo. Para continuar salvando cópias de seus arquivos, reconecte sua unidade e execute um backup.", L"Die Verbindung zu Ihrem Dateiversionslaufwerk war zu lange unterbrochen. Um weiterhin Kopien Ihrer Dateien zu speichern, schließen Sie Ihr Laufwerk erneut an und führen Sie dann eine Sicherung durch.", L"Uw schijf voor bestandsgeschiedenis is te lang losgekoppeld. Om kopieën van uw bestanden te blijven opslaan, sluit u uw schijf opnieuw aan en voert u vervolgens een back-up uit.",
          L"Dysk Historii plików został odłączony zbyt długo. Aby nadal zapisywać kopie plików, podłącz ponownie dysk, a następnie uruchom kopię zapasową.",
          L"Unitatea dvs. Istoricul fișierelor a fost deconectată de prea mult timp. Pentru a salva în continuare copii ale fișierelor, reconectați unitatea și apoi executați o copie de rezervă.",
          L"Dosya Geçmişi sürücünüzün bağlantısı çok uzun süre kesildi. Dosyalarınızın kopyalarını kaydetmeye devam etmek için sürücünüzü yeniden bağlayın ve ardından bir yedekleme çalıştırın."}},
        {1724,
         {L"Files last copied on: %2\nYour File History drive was disconnected for too long. To keep saving copies of your files, reconnect your drive and then run a backup.",
          L"File copiati l'ultima volta il: %2\nL'unità Cronologia file è stata disconnessa per troppo tempo. Per continuare a salvare copie dei tuoi file, ricollega l'unità ed esegui un backup.",
          L"Los archivos copiados por última vez en:%2\nSu unidad de Historial de archivos estuvo desconectada durante demasiado tiempo. Para seguir guardando copias de sus archivos, vuelva a conectar su disco y luego ejecute una copia de seguridad.", L"Fichiers copiés pour la dernière fois sur :%2\nVotre lecteur d'historique de fichiers a été déconnecté trop longtemps. Pour continuer à enregistrer des copies de vos fichiers, reconnectez votre lecteur, puis exécutez une sauvegarde.", L"Последнее копирование файлов:%2\nВаш диск истории файлов был отключен слишком долго. Чтобы продолжить сохранение копий файлов, повторно подключите диск, а затем запустите резервное копирование.", L"Últimos arquivos copiados em:%2\nSua unidade de histórico de arquivos ficou desconectada por muito tempo. Para continuar salvando cópias de seus arquivos, reconecte sua unidade e execute um backup.",
          L"Zuletzt kopierte Dateien:%2\nIhr Dateiversionslaufwerk war zu lange nicht verbunden. Um weiterhin Kopien Ihrer Dateien zu speichern, schließen Sie Ihr Laufwerk erneut an und führen Sie dann eine Sicherung durch.",
          L"Bestanden voor het laatst gekopieerd op:%2\nDe verbinding met uw bestandsgeschiedenisstation is te lang verbroken. Om kopieën van uw bestanden te blijven opslaan, sluit u uw schijf opnieuw aan en voert u vervolgens een back-up uit.",
          L"Pliki ostatnio kopiowane:%2\nTwój dysk Historii plików został odłączony na zbyt długo. Aby nadal zapisywać kopie plików, podłącz ponownie dysk, a następnie uruchom kopię zapasową.",
          L"Fișierele copiate ultima dată pe:%2\nUnitatea dvs. Istoricul fișierelor a fost deconectată prea mult timp. Pentru a salva în continuare copii ale fișierelor, reconectați unitatea și apoi executați o copie de rezervă.",
          L"En son kopyalanan dosyalar:%2\nDosya Geçmişi sürücünüzün bağlantısı çok uzun süre kesilmiş. Dosyalarınızın kopyalarını kaydetmeye devam etmek için sürücünüzü yeniden bağlayın ve ardından bir yedekleme çalıştırın."}},
        {1726,
         {L"Files last copied on: %2", L"Ultima copia dei file su: %2",
          L"Archivos copiados por última vez el:%2", L"Fichiers copiés pour la dernière fois :%2",
          L"Файлы, скопированные в последний раз:%2", L"Últimos arquivos copiados em:%2",
          L"Zuletzt kopierte Dateien:%2", L"Bestanden laatst gekopieerd op:%2",
          L"Pliki ostatnio skopiowane:%2", L"Fișierele copiate ultima dată pe:%2",
          L"Son kopyalanan dosyalar:%2"}},
        {1727,
         {L"Your File History drive is full. Reduce the time File History keeps copies of your files.",
          L"L'unità Cronologia file è piena. Riduci il tempo in cui Cronologia file conserva le copie dei tuoi file.", L"Su unidad de Historial de archivos está llena. Reduzca el tiempo que el Historial de archivos guarda copias de sus archivos.", L"Votre lecteur d'historique des fichiers est plein. Réduisez le temps pendant lequel l'historique des fichiers conserve des copies de vos fichiers.", L"Ваш диск с историей файлов заполнен. Сократите время, в течение которого История файлов сохраняет копии ваших файлов.", L"Sua unidade de Histórico de Arquivos está cheia. Reduza o tempo que o Histórico de Arquivos mantém cópias de seus arquivos.",
          L"Ihr Dateiversionslaufwerk ist voll. Reduzieren Sie die Zeit, die der Dateiversionsverlauf zum Speichern von Kopien Ihrer Dateien benötigt.",
          L"Uw schijf met bestandsgeschiedenis is vol. Verkort de tijd dat Bestandsgeschiedenis kopieën van uw bestanden bewaart.",
          L"Twój dysk Historii plików jest pełny. Skróć czas, w którym Historia plików przechowuje kopie Twoich plików.",
          L"Unitatea dvs. Istoricul fișierelor este plină. Reduceți timpul în care Istoricul fișierelor păstrează copii ale fișierelor dvs.",
          L"Dosya Geçmişi sürücünüz dolu. Dosya Geçmişi'nin dosyalarınızın kopyalarını sakladığı süreyi azaltın."}},
        {1729,
         {L"Files last copied on: %2\nYour File History drive is full. Reduce the time File History keeps copies of your files.", L"Ultima copia dei file in data: %2\nL'unità Cronologia file è piena. Riduci il tempo in cui Cronologia file conserva le copie dei tuoi file.", L"Los archivos copiados por última vez en:%2\nSu unidad de Historial de archivos está llena. Reduzca el tiempo que el Historial de archivos guarda copias de sus archivos.", L"Fichiers copiés pour la dernière fois sur :%2\nVotre lecteur d'historique des fichiers est plein. Réduisez le temps pendant lequel l'historique des fichiers conserve des copies de vos fichiers.", L"Последнее копирование файлов:%2\nВаш диск с историей файлов заполнен. Сократите время, в течение которого История файлов сохраняет копии ваших файлов.", L"Últimos arquivos copiados em:%2\nSua unidade de histórico de arquivos está cheia. Reduza o tempo que o Histórico de Arquivos mantém cópias de seus arquivos.", L"Dateien zuletzt kopiert am:%2\nIhr Dateiversionslaufwerk ist voll. Reduzieren Sie die Zeit, die der Dateiversionsverlauf zum Speichern von Kopien Ihrer Dateien benötigt.", L"Bestanden laatst gekopieerd op:%2\nUw schijf voor bestandsgeschiedenis is vol. Verkort de tijd dat Bestandsgeschiedenis kopieën van uw bestanden bewaart.", L"Pliki ostatnio skopiowane:%2\nTwój dysk Historii plików jest pełny. Skróć czas, w którym Historia plików przechowuje kopie Twoich plików.",
          L"Ultima copie a fișierelor pe:%2\nUnitatea dvs. Istoricul fișierelor este plină. Reduceți timpul în care Istoricul fișierelor păstrează copii ale fișierelor dvs.",
          L"En son kopyalanan dosyalar:%2\nDosya Geçmişi sürücünüz dolu. Dosya Geçmişi'nin dosyalarınızın kopyalarını sakladığı süreyi azaltın."}},
        {1730,
         {L"Your File History drive is almost full. Reduce the time File History keeps copies of your files.",
          L"L'unità Cronologia file è quasi piena. Riduci il tempo in cui Cronologia file conserva le copie dei tuoi file.",
          L"Su unidad de Historial de archivos está casi llena. Reduzca el tiempo que el Historial de archivos guarda copias de sus archivos.",
          L"Votre lecteur d'historique de fichiers est presque plein. Réduisez le temps pendant lequel l'historique des fichiers conserve des copies de vos fichiers.",
          L"Ваш диск с историей файлов почти заполнен. Сократите время, в течение которого История файлов сохраняет копии ваших файлов.",
          L"Sua unidade de Histórico de Arquivos está quase cheia. Reduza o tempo que o Histórico de Arquivos mantém cópias de seus arquivos.",
          L"Ihr Dateiversionslaufwerk ist fast voll. Reduzieren Sie die Zeit, die der Dateiversionsverlauf zum Speichern von Kopien Ihrer Dateien benötigt.",
          L"Uw schijf met bestandsgeschiedenis is bijna vol. Verkort de tijd dat Bestandsgeschiedenis kopieën van uw bestanden bewaart.",
          L"Dysk Historii plików jest prawie pełny. Skróć czas, w którym Historia plików przechowuje kopie Twoich plików.",
          L"Unitatea dvs. Istoricul fișierelor este aproape plină. Reduceți timpul în care Istoricul fișierelor păstrează copii ale fișierelor dvs.",
          L"Dosya Geçmişi sürücünüz neredeyse dolu. Dosya Geçmişi'nin dosyalarınızın kopyalarını sakladığı süreyi azaltın."}},
        {1732,
         {L"Files last copied on: %2\nYour File History drive is almost full. Reduce the time File History keeps copies of your files.",
          L"Ultima copia dei file in data: %2\nL'unità Cronologia file è quasi piena. Riduci il tempo in cui Cronologia file conserva le copie dei tuoi file.",
          L"Los archivos copiados por última vez en:%2\nSu unidad de Historial de archivos está casi llena. Reduzca el tiempo que el Historial de archivos guarda copias de sus archivos.", L"Derniers fichiers copiés sur :%2\nVotre lecteur d'historique de fichiers est presque plein. Réduisez le temps pendant lequel l'historique des fichiers conserve des copies de vos fichiers.", L"Последнее копирование файлов:%2\nВаш диск с историей файлов почти заполнен. Сократите время, в течение которого История файлов сохраняет копии ваших файлов.",
          L"Últimos arquivos copiados em:%2\nSua unidade de histórico de arquivos está quase cheia. Reduza o tempo que o Histórico de Arquivos mantém cópias de seus arquivos.",
          L"Zuletzt kopierte Dateien:%2\nIhr Dateiversionslaufwerk ist fast voll. Reduzieren Sie die Zeit, die der Dateiversionsverlauf zum Speichern von Kopien Ihrer Dateien benötigt.",
          L"Bestanden laatst gekopieerd op:%2\nUw schijf voor bestandsgeschiedenis is bijna vol. Verkort de tijd dat Bestandsgeschiedenis kopieën van uw bestanden bewaart.",
          L"Pliki ostatnio kopiowane:%2\nTwój dysk Historii plików jest prawie pełny. Skróć czas, w którym Historia plików przechowuje kopie Twoich plików.",
          L"Fișierele copiate ultima dată pe:%2\nUnitatea dvs. Istoricul fișierelor este aproape plină. Reduceți timpul în care Istoricul fișierelor păstrează copii ale fișierelor dvs.",
          L"En son kopyalanan dosyalar:%2\nDosya Geçmişi sürücünüz neredeyse dolu. Dosya Geçmişi'nin dosyalarınızın kopyalarını sakladığı süreyi azaltın."}},
        {1735,
         {L"Check your File History drive for errors",
          L"Controllare la presenza di errori nell'unità Cronologia file",
          L"Compruebe si hay errores en la unidad de Historial de archivos",
          L"Vérifiez votre lecteur d'historique de fichiers pour les erreurs",
          L"Проверьте диск с историей файлов на наличие ошибок.",
          L"Verifique se há erros na unidade do Histórico de arquivos",
          L"Überprüfen Sie Ihr Dateiversionslaufwerk auf Fehler",
          L"Controleer uw bestandsgeschiedenisstation op fouten",
          L"Sprawdź dysk Historii plików pod kątem błędów",
          L"Verificați unitatea Istoricul fișierelor pentru erori",
          L"Hatalar için Dosya Geçmişi sürücünüzü kontrol edin"}},
        {1736,
         {L"We found errors on your File History drive, and can't save copies of your files. Repair your drive.",
          L"Sono stati rilevati errori nell'unità Cronologia file e non è possibile salvare copie dei file. Ripara la tua unità.",
          L"Encontramos errores en su unidad de Historial de archivos y no podemos guardar copias de sus archivos. Repare su disco.",
          L"Nous avons trouvé des erreurs sur votre lecteur d'historique de fichiers et nous ne pouvons pas enregistrer de copies de vos fichiers. Réparez votre disque.",
          L"Мы обнаружили ошибки на вашем диске с историей файлов и не можем сохранить копии ваших файлов. Отремонтируйте свой привод.",
          L"Encontramos erros em sua unidade de histórico de arquivos e não podemos salvar cópias de seus arquivos. Repare sua unidade.",
          L"Wir haben Fehler auf Ihrem Dateiversionslaufwerk gefunden und können keine Kopien Ihrer Dateien speichern. Reparieren Sie Ihr Laufwerk.",
          L"We hebben fouten gevonden op uw Bestandsgeschiedenis-station en kunnen geen kopieën van uw bestanden opslaan. Repareer uw schijf.",
          L"Znaleźliśmy błędy na dysku Historii plików i nie możemy zapisać kopii Twoich plików. Napraw swój dysk.",
          L"Am găsit erori pe unitatea dvs. Istoricul fișierelor și nu putem salva copii ale fișierelor dvs. Reparați-vă unitatea.",
          L"Dosya Geçmişi sürücünüzde hatalar bulduk ve dosyalarınızın kopyalarını kaydedemiyoruz. Sürücünüzü onarın."}},
        {1738, {L"Files last copied on: %2\nWe found errors on your File History drive, and can't save copies of your files. Repair your drive.", L"Ultima copia dei file in data: %2\nSono stati rilevati errori nell'unità Cronologia file e non è possibile salvare copie dei file. Ripara la tua unità.", L"Los archivos se copiaron por última vez en:%2\nEncontramos errores en su unidad de Historial de archivos y no podemos guardar copias de sus archivos. Repare su disco.", L"Derniers fichiers copiés sur :%2\nNous avons trouvé des erreurs sur votre lecteur d'historique de fichiers et nous ne pouvons pas enregistrer de copies de vos fichiers. Réparez votre disque.", L"Файлы, скопированные в последний раз:%2\nМы обнаружили ошибки на вашем диске с историей файлов и не можем сохранять копии ваших файлов. Отремонтируйте свой привод.", L"Últimos arquivos copiados em:%2\nEncontramos erros em sua unidade de histórico de arquivos e não é possível salvar cópias de seus arquivos. Repare sua unidade.", L"Zuletzt kopierte Dateien:%2\nWir haben Fehler auf Ihrem Dateiversionslaufwerk gefunden und können keine Kopien Ihrer Dateien speichern. Reparieren Sie Ihr Laufwerk.", L"Bestanden laatst gekopieerd op:%2\nWe hebben fouten gevonden op uw bestandsgeschiedenisstation en kunnen geen kopieën van uw bestanden opslaan. Repareer uw schijf.", L"Pliki ostatnio kopiowane:%2\nZnaleźliśmy błędy na dysku Historii plików i nie możemy zapisać kopii Twoich plików. Napraw swój dysk.", L"Fișierele copiate ultima dată pe:%2\nAm găsit erori pe unitatea dvs. Istoricul fișierelor și nu putem salva copii ale fișierelor dvs. Reparați-vă unitatea.", L"En son kopyalanan dosyalar:%2\nDosya Geçmişi sürücünüzde hatalar bulduk ve dosyalarınızın kopyalarını kaydedemiyoruz. Sürücünüzü onarın."}},
        {1740,
         {L"Reenter your network credentials", L"Reinserire le credenziali di rete",
          L"Vuelva a ingresar sus credenciales de red",
          L"Ressaisissez vos informations d'identification réseau",
          L"Повторно введите свои сетевые учетные данные.",
          L"Insira novamente suas credenciais de rede",
          L"Geben Sie Ihre Netzwerkanmeldeinformationen erneut ein",
          L"Voer uw netwerkgegevens opnieuw in",
          L"Wprowadź ponownie dane uwierzytelniające swoją sieć",
          L"Reintroduceți acreditările de rețea", L"Ağ kimlik bilgilerinizi yeniden girin"}},
        {1741,
         {L"The credentials used to access your network location aren't valid, and we can't save copies of your files. Reenter your credentials.",
          L"Le credenziali utilizzate per accedere al percorso di rete non sono valide e non possiamo salvare copie dei tuoi file. Reinserisci le tue credenziali.", L"Las credenciales utilizadas para acceder a su ubicación de red no son válidas y no podemos guardar copias de sus archivos. Vuelva a ingresar sus credenciales.",
          L"Les informations d'identification utilisées pour accéder à votre emplacement réseau ne sont pas valides et nous ne pouvons pas enregistrer de copies de vos fichiers. Entrez à nouveau vos informations d'identification.",
          L"Учетные данные, используемые для доступа к вашему сетевому расположению, недействительны, и мы не можем сохранять копии ваших файлов. Повторно введите свои учетные данные.",
          L"As credenciais usadas para acessar seu local de rede não são válidas e não podemos salvar cópias de seus arquivos. Insira novamente suas credenciais.",
          L"Die Anmeldeinformationen, die für den Zugriff auf Ihren Netzwerkstandort verwendet werden, sind ungültig und wir können keine Kopien Ihrer Dateien speichern. Geben Sie Ihre Anmeldedaten erneut ein.",
          L"De inloggegevens die worden gebruikt om toegang te krijgen tot uw netwerklocatie zijn niet geldig en we kunnen geen kopieën van uw bestanden opslaan. Voer uw inloggegevens opnieuw in.",
          L"Poświadczenia użyte do uzyskania dostępu do Twojej lokalizacji sieciowej są nieprawidłowe i nie możemy zapisać kopii Twoich plików. Wprowadź ponownie swoje dane uwierzytelniające.",
          L"Acreditările folosite pentru a accesa locația dvs. în rețea nu sunt valide și nu putem salva copii ale fișierelor dvs. Introduceți din nou acreditările.",
          L"Ağ konumunuza erişmek için kullanılan kimlik bilgileri geçerli değil ve dosyalarınızın kopyalarını kaydedemiyoruz. Kimlik bilgilerinizi yeniden girin."}},
        {1743,
         {L"Files last copied on: %2\nThe credentials used to access your network location aren't valid, and we can't save copies of your files. Reenter your credentials.",
          L"Ultima copia dei file il: %2\nLe credenziali utilizzate per accedere al percorso di rete non sono valide e non possiamo salvare copie dei tuoi file. Reinserisci le tue credenziali.",
          L"Archivos copiados por última vez en:%2\nLas credenciales utilizadas para acceder a su ubicación de red no son válidas y no podemos guardar copias de sus archivos. Vuelva a ingresar sus credenciales.",
          L"Derniers fichiers copiés sur :%2\nLes informations d'identification utilisées pour accéder à votre emplacement réseau ne sont pas valides et nous ne pouvons pas enregistrer de copies de vos fichiers. Entrez à nouveau vos informations d'identification.",
          L"Последнее копирование файлов:%2\nУчетные данные, используемые для доступа к вашему сетевому расположению, недействительны, и мы не можем сохранять копии ваших файлов. Повторно введите свои учетные данные.",
          L"Últimos arquivos copiados em:%2\nAs credenciais usadas para acessar seu local de rede não são válidas e não podemos salvar cópias de seus arquivos. Insira novamente suas credenciais.", L"Zuletzt kopierte Dateien am:%2\nDie für den Zugriff auf Ihren Netzwerkstandort verwendeten Anmeldeinformationen sind ungültig und wir können keine Kopien Ihrer Dateien speichern. Geben Sie Ihre Anmeldedaten erneut ein.", L"Bestanden laatst gekopieerd op:%2\nDe inloggegevens die worden gebruikt om toegang te krijgen tot uw netwerklocatie zijn niet geldig en we kunnen geen kopieën van uw bestanden opslaan. Voer uw inloggegevens opnieuw in.",
          L"Pliki skopiowane ostatnio:%2\nDane uwierzytelniające użyte do uzyskania dostępu do Twojej lokalizacji sieciowej są nieprawidłowe i nie możemy zapisać kopii Twoich plików. Wprowadź ponownie swoje dane uwierzytelniające.",
          L"Fișierele copiate ultima dată pe:%2\nAcreditările folosite pentru a accesa locația dvs. în rețea nu sunt valide și nu putem salva copii ale fișierelor dvs. Introduceți din nou acreditările.",
          L"En son kopyalanan dosyalar:%2\nAğ konumunuza erişmek için kullanılan kimlik bilgileri geçerli değil ve dosyalarınızın kopyalarını kaydedemiyoruz. Kimlik bilgilerinizi yeniden girin."}},
        {1744,
         {L"Moving your files...", L"Spostamento dei file...", L"Moviendo sus archivos...",
          L"Déplacement de vos fichiers...", L"Перемещение файлов...", L"Movendo seus arquivos...",
          L"Verschieben Ihrer Dateien...", L"Uw bestanden verplaatsen...",
          L"Przenoszenie plików...", L"Se mută fișierele...", L"Dosyalarınız taşınıyor..."}},
        {1745,
         {L"File History can't save copies of all of your files because of limitations with your File History drive's file system. We recommend you select a different drive.",
          L"Cronologia file non può salvare copie di tutti i file a causa delle limitazioni del file system dell'unità Cronologia file. Ti consigliamo di selezionare un'unità diversa.",
          L"El Historial de archivos no puede guardar copias de todos sus archivos debido a limitaciones con el sistema de archivos de la unidad del Historial de archivos. Le recomendamos que seleccione una unidad diferente.",
          L"L'Historique des fichiers ne peut pas enregistrer des copies de tous vos fichiers en raison des limitations du système de fichiers de votre lecteur Historique des fichiers. Nous vous recommandons de sélectionner un autre lecteur.",
          L"История файлов не может сохранять копии всех ваших файлов из-за ограничений файловой системы вашего диска истории файлов. Мы рекомендуем вам выбрать другой диск.",
          L"O Histórico de Arquivos não pode salvar cópias de todos os seus arquivos devido a limitações do sistema de arquivos da sua unidade de Histórico de Arquivos. Recomendamos que você selecione uma unidade diferente.",
          L"Der Dateiversionsverlauf kann aufgrund von Einschränkungen im Dateisystem Ihres Dateiversionslaufwerks keine Kopien aller Ihrer Dateien speichern. Wir empfehlen Ihnen, ein anderes Laufwerk auszuwählen.",
          L"Bestandsgeschiedenis kan geen kopieën van al uw bestanden opslaan vanwege beperkingen met het bestandssysteem van uw Bestandsgeschiedenis-station. Wij raden u aan een andere schijf te selecteren.",
          L"Historia plików nie może zapisać kopii wszystkich plików z powodu ograniczeń systemu plików dysku Historii plików. Zalecamy wybranie innego dysku.",
          L"Istoricul fișierelor nu poate salva copii ale tuturor fișierelor dvs. din cauza limitărilor legate de sistemul de fișiere al unității dvs. de fișiere. Vă recomandăm să selectați o altă unitate.",
          L"Dosya Geçmişi, Dosya Geçmişi sürücünüzün dosya sistemindeki sınırlamalar nedeniyle tüm dosyalarınızın kopyalarını kaydedemez. Farklı bir sürücü seçmenizi öneririz."}},
        {1746,
         {L"Files last copied on: %2\nFile History can't save copies of all of your files because of limitations with your File History drive's file system. We recommend you select a different drive.", L"L'ultima volta che i file sono stati copiati il: %2\nCronologia file non può salvare copie di tutti i file a causa delle limitazioni del file system dell'unità Cronologia file. Ti consigliamo di selezionare un'unità diversa.",
          L"Los archivos copiados por última vez en:%2\nEl Historial de archivos no puede guardar copias de todos sus archivos debido a limitaciones con el sistema de archivos de su unidad de Historial de archivos. Le recomendamos que seleccione una unidad diferente.",
          L"Derniers fichiers copiés sur :%2\nL'historique des fichiers ne peut pas enregistrer des copies de tous vos fichiers en raison des limitations du système de fichiers de votre lecteur d'historique des fichiers. Nous vous recommandons de sélectionner un autre lecteur.",
          L"Файлы, скопированные в последний раз:%2\nИстория файлов не может сохранять копии всех ваших файлов из-за ограничений файловой системы вашего диска истории файлов. Мы рекомендуем вам выбрать другой диск.",
          L"Últimos arquivos copiados em:%2\nO Histórico de arquivos não pode salvar cópias de todos os seus arquivos devido a limitações do sistema de arquivos da unidade do Histórico de arquivos. Recomendamos que você selecione uma unidade diferente.",
          L"Zuletzt kopierte Dateien:%2\nDer Dateiversionsverlauf kann aufgrund von Einschränkungen im Dateisystem Ihres Dateiversionslaufwerks keine Kopien aller Ihrer Dateien speichern. Wir empfehlen Ihnen, ein anderes Laufwerk auszuwählen.",
          L"Bestanden die het laatst zijn gekopieerd op:%2\nBestandsgeschiedenis kan geen kopieën van al uw bestanden opslaan vanwege beperkingen met het bestandssysteem van uw Bestandsgeschiedenis-station. Wij raden u aan een andere schijf te selecteren.",
          L"Pliki ostatnio skopiowane:%2\nFile History nie może zapisać kopii wszystkich plików z powodu ograniczeń systemu plików dysku File History. Zalecamy wybranie innego dysku.",
          L"Fișierele copiate ultima dată pe:%2\nIstoricul fișierelor nu poate salva copii ale tuturor fișierelor dvs. din cauza limitărilor cu sistemul de fișiere al unității dvs. Istoricul fișierelor. Vă recomandăm să selectați o altă unitate.",
          L"En son kopyalanan dosyalar:%2\nDosya Geçmişi, Dosya Geçmişi sürücünüzün dosya sistemindeki sınırlamalar nedeniyle tüm dosyalarınızın kopyalarını kaydedemiyor. Farklı bir sürücü seçmenizi öneririz."}},
        {1747,
         {L"File History is restoring your files. (%2%%)",
          L"La Cronologia file sta ripristinando i file. (%2%%)",
          L"El Historial de archivos está restaurando sus archivos. (%2%%)",
          L"L'historique des fichiers restaure vos fichiers. (%2%%)",
          L"История файлов восстанавливает ваши файлы. (%2%%)",
          L"O Histórico de Arquivos está restaurando seus arquivos. (%2%%)",
          L"Der Dateiverlauf stellt Ihre Dateien wieder her. (%2%%)",
          L"Bestandsgeschiedenis herstelt uw bestanden. (%2%%)",
          L"Historia plików przywraca Twoje pliki. (%2%%)",
          L"Istoricul fișierelor vă restaurează fișierele. (%2%%)",
          L"Dosya Geçmişi dosyalarınızı geri yüklüyor. (%2%%)"}},
        {1748,
         {L"Restoring your libraries and folders is currently suspended and will resume as soon as your File History drive is available.\n%2%% restored. Restore will continue when the drive becomes available.", L"Il ripristino delle librerie e delle cartelle è attualmente sospeso e riprenderà non appena l'unità Cronologia file sarà disponibile.\n%2%% ripristinato. Il ripristino continuerà quando l'unità sarà disponibile.", L"La restauración de sus bibliotecas y carpetas está actualmente suspendida y se reanudará tan pronto como su unidad de Historial de archivos esté disponible.\n%2%% restaurado. La restauración continuará cuando la unidad esté disponible.",
          L"La restauration de vos bibliothèques et dossiers est actuellement suspendue et reprendra dès que votre lecteur d'historique de fichiers sera disponible.\n%2%% restauré. La restauration se poursuivra lorsque le lecteur sera disponible.",
          L"Восстановление ваших библиотек и папок в настоящее время приостановлено и возобновится, как только ваш диск истории файлов станет доступен.\n%2%% восстановлено. Восстановление продолжится, когда диск станет доступным.",
          L"A restauração de suas bibliotecas e pastas está atualmente suspensa e será retomada assim que sua unidade de histórico de arquivos estiver disponível.\n%2%% restaurado. A restauração continuará quando a unidade estiver disponível.",
          L"Die Wiederherstellung Ihrer Bibliotheken und Ordner ist derzeit ausgesetzt und wird fortgesetzt, sobald Ihr Dateiversionslaufwerk verfügbar ist.\n%2%% wiederhergestellt. Die Wiederherstellung wird fortgesetzt, sobald das Laufwerk verfügbar ist.",
          L"Het herstellen van uw bibliotheken en mappen is momenteel opgeschort en wordt hervat zodra uw bestandsgeschiedenisstation beschikbaar is.\n%2%% hersteld. Het herstel wordt voortgezet zodra de schijf beschikbaar komt.",
          L"Przywracanie bibliotek i folderów jest obecnie zawieszone i zostanie wznowione, gdy tylko dysk Historii plików będzie dostępny.\n%2%% przywrócono. Przywracanie będzie kontynuowane, gdy dysk stanie się dostępny.",
          L"Restaurarea bibliotecilor și folderelor dvs. este în prezent suspendată și va relua imediat ce unitatea dvs. Istoricul fișierelor este disponibilă.\n%2%% restaurat. Restaurarea va continua când unitatea devine disponibilă.",
          L"Kitaplıklarınızı ve klasörlerinizi geri yükleme işlemi şu anda askıya alındı ve Dosya Geçmişi sürücünüz kullanılabilir duruma gelir gelmez devam edecek.\n%2%% geri yüklendi. Sürücü kullanılabilir olduğunda geri yükleme devam edecek."}},
        {1749,
         {L"Connect File History", L"Collega l’unità di Cronologia file",
          L"Historial de archivos de conexión", L"Historique des fichiers de connexion",
          L"Подключить историю файлов", L"Conectar histórico de arquivos",
          L"Dateiverlauf verbinden", L"Bestandsgeschiedenis verbinden", L"Połącz historię pliku",
          L"Conectează istoricul fișierelor", L"Dosya Geçmişini Bağla"}},
        {1750,
         {L"Turn on", L"Attiva", L"Activar", L"Activer", L"Включить", L"Ativar", L"Aktivieren",
          L"Inschakelen", L"Włącz", L"Activați", L"Etkinleştir"}},
        {1751,
         {L"Repair", L"Ripara", L"Reparar", L"Réparer", L"Исправить", L"Reparar", L"Reparieren",
          L"Herstellen", L"Napraw", L"Reparați", L"Onar"}},
        {1752,
         {L"Change drive", L"Cambia unità", L"Cambiar unidad", L"Changer de lecteur",
          L"Сменить привод", L"Alterar unidade", L"Laufwerk wechseln", L"Wijzig aandrijving",
          L"Zmień napęd", L"Schimbați unitatea", L"Sürücüyü değiştir"}},
        {1753,
         {L"File History is scheduled to automatically restore your files. If your drive is connected, you can start restoring files now.",
          L"La Cronologia file è programmata per ripristinare automaticamente i file. Se l'unità è connessa, puoi iniziare a ripristinare i file adesso.", L"El Historial de archivos está programado para restaurar automáticamente sus archivos. Si su unidad está conectada, puede comenzar a restaurar archivos ahora.", L"L'historique des fichiers est programmé pour restaurer automatiquement vos fichiers. Si votre lecteur est connecté, vous pouvez commencer à restaurer les fichiers maintenant.", L"История файлов запланирована для автоматического восстановления ваших файлов. Если ваш диск подключен, вы можете начать восстановление файлов прямо сейчас.",
          L"O Histórico de Arquivos está programado para restaurar automaticamente seus arquivos. Se sua unidade estiver conectada, você poderá começar a restaurar arquivos agora.",
          L"Der Dateiverlauf ist so geplant, dass er Ihre Dateien automatisch wiederherstellt. Wenn Ihr Laufwerk angeschlossen ist, können Sie jetzt mit der Wiederherstellung der Dateien beginnen.",
          L"Bestandsgeschiedenis is gepland om uw bestanden automatisch te herstellen. Als uw schijf is aangesloten, kunt u nu beginnen met het herstellen van bestanden.",
          L"Historia plików ma zaplanowane automatyczne przywracanie plików. Jeśli dysk jest podłączony, możesz teraz rozpocząć przywracanie plików.",
          L"Istoricul fișierelor este programat să vă restaureze automat fișierele. Dacă unitatea dvs. este conectată, puteți începe să restaurați fișierele acum.",
          L"Dosya Geçmişi, dosyalarınızı otomatik olarak geri yükleyecek şekilde planlanmıştır. Sürücünüz bağlıysa şimdi dosyaları geri yüklemeye başlayabilirsiniz."}},
        {1754,
         {L"Run now", L"Esegui ora", L"Ejecutar ahora", L"Exécuter maintenant", L"Выполнить сейчас",
          L"Executar agora", L"Jetzt ausführen", L"Nu uitvoeren", L"Uruchom teraz",
          L"Executați acum", L"Şimdi çalıştır"}},
        {1755,
         {L"Change settings", L"Modificare le impostazioni", L"Cambiar configuración",
          L"Modifier les paramètres", L"Изменение настроек", L"Alterar configurações",
          L"Einstellungen ändern", L"Instellingen wijzigen", L"Zmień ustawienia",
          L"Modificați setările", L"Ayarları değiştir"}},
        {1756,
         {L"Restore personal files", L"Ripristinare i file personali",
          L"Restaurar archivos personales", L"Restaurer des fichiers personnels",
          L"Восстановление личных файлов", L"Restaurar arquivos pessoais",
          L"Persönliche Dateien wiederherstellen", L"Persoonlijke bestanden herstellen",
          L"Przywróć pliki osobiste", L"Restaurați fișierele personale",
          L"Kişisel dosyaları geri yükle"}},
        {1757,
         {L"Stop", L"Interrompi", L"Detener", L"Arrêter", L"Остановить", L"Parar", L"Beenden",
          L"Stoppen", L"Zatrzymaj", L"Opriți", L"Durdur"}},
        {1758,
         {L"Enter credentials", L"Immettere le credenziali", L"Ingresar credenciales",
          L"Saisir les informations d'identification", L"Введите учетные данные",
          L"Insira as credenciais", L"Geben Sie Ihre Anmeldeinformationen ein",
          L"Voer referenties in", L"Wprowadź dane uwierzytelniające", L"Introduceți acreditările",
          L"Kimlik bilgilerini girin"}},
        {1759,
         {L"Reselect drive", L"Seleziona di nuovo l’unità", L"Volver a seleccionar la unidad",
          L"Sélectionner à nouveau le lecteur", L"Повторно выбрать диск",
          L"Selecionar novamente a unidade", L"Laufwerk erneut auswählen",
          L"Station opnieuw selecteren", L"Wybierz ponownie dysk", L"Selectați din nou unitatea",
          L"Sürücüyü yeniden seç"}},
        {1760,
         {L"Restore now", L"Ripristina ora", L"Restaurar ahora", L"Restaurer maintenant",
          L"Восстановить сейчас", L"Restaurar agora", L"Jetzt wiederherstellen", L"Nu herstellen",
          L"Przywróć teraz", L"Restaurați acum", L"Şimdi geri yükle"}},
        {1770,
         {L"We found errors in your File History settings. Tap or click to reselect your drive.",
          L"Abbiamo rilevato errori nelle impostazioni della Cronologia file. Tocca o fai clic per riselezionare l'unità.",
          L"Encontramos errores en la configuración de su Historial de archivos. Toque o haga clic para volver a seleccionar su unidad.",
          L"Nous avons trouvé des erreurs dans les paramètres de votre historique des fichiers. Appuyez ou cliquez pour resélectionner votre lecteur.",
          L"Мы обнаружили ошибки в настройках истории файлов. Коснитесь или щелкните, чтобы повторно выбрать диск.",
          L"Encontramos erros nas configurações do histórico de arquivos. Toque ou clique para selecionar novamente sua unidade.",
          L"Wir haben Fehler in Ihren Dateiversionseinstellungen gefunden. Tippen oder klicken Sie, um Ihr Laufwerk erneut auszuwählen.",
          L"We hebben fouten gevonden in de instellingen voor Bestandsgeschiedenis. Tik of klik om uw schijf opnieuw te selecteren.",
          L"Znaleźliśmy błędy w ustawieniach Historii plików. Stuknij lub kliknij, aby ponownie wybrać dysk.",
          L"Am găsit erori în setările pentru Istoricul fișierelor. Atingeți sau faceți clic pentru a reselecta unitatea.",
          L"Dosya Geçmişi ayarlarınızda hatalar bulduk. Sürücünüzü yeniden seçmek için dokunun veya tıklayın."}},
        {1771,
         {L"The credentials used to access your network location aren't valid, and we can't save copies of your files. Tap or click to reenter your credentials.",
          L"Le credenziali utilizzate per accedere al percorso di rete non sono valide e non possiamo salvare copie dei tuoi file. Tocca o fai clic per inserire nuovamente le credenziali.",
          L"Las credenciales utilizadas para acceder a su ubicación de red no son válidas y no podemos guardar copias de sus archivos. Toque o haga clic para volver a ingresar sus credenciales.",
          L"Les informations d'identification utilisées pour accéder à votre emplacement réseau ne sont pas valides et nous ne pouvons pas enregistrer de copies de vos fichiers. Appuyez ou cliquez pour saisir à nouveau vos informations d'identification.", L"Учетные данные, используемые для доступа к вашему сетевому расположению, недействительны, и мы не можем сохранять копии ваших файлов. Коснитесь или щелкните, чтобы повторно ввести свои учетные данные.",
          L"As credenciais usadas para acessar seu local de rede não são válidas e não podemos salvar cópias de seus arquivos. Toque ou clique para inserir novamente suas credenciais.",
          L"Die Anmeldeinformationen, die für den Zugriff auf Ihren Netzwerkstandort verwendet werden, sind ungültig und wir können keine Kopien Ihrer Dateien speichern. Tippen oder klicken Sie, um Ihre Anmeldeinformationen erneut einzugeben.",
          L"De inloggegevens die worden gebruikt om toegang te krijgen tot uw netwerklocatie zijn niet geldig en we kunnen geen kopieën van uw bestanden opslaan. Tik of klik om uw gegevens opnieuw in te voeren.",
          L"Poświadczenia użyte do uzyskania dostępu do Twojej lokalizacji sieciowej są nieprawidłowe i nie możemy zapisać kopii Twoich plików. Stuknij lub kliknij, aby ponownie wprowadzić dane uwierzytelniające.",
          L"Acreditările folosite pentru a accesa locația dvs. din rețea nu sunt valide și nu putem salva copii ale fișierelor dvs. Atingeți sau faceți clic pentru a vă reintroduce acreditările.",
          L"Ağ konumunuza erişmek için kullanılan kimlik bilgileri geçerli değil ve dosyalarınızın kopyalarını kaydedemiyoruz. Kimlik bilgilerinizi yeniden girmek için dokunun veya tıklayın."}},
        {1772,
         {L"We found errors on your File History drive, and can't save copies of your files. Tap or click to repair your drive.",
          L"Sono stati rilevati errori nell'unità Cronologia file e non è possibile salvare copie dei file. Tocca o fai clic per riparare l'unità.",
          L"Encontramos errores en su unidad de Historial de archivos y no podemos guardar copias de sus archivos. Toque o haga clic para reparar su unidad.",
          L"Nous avons trouvé des erreurs sur votre lecteur d'historique des fichiers et ne pouvons pas enregistrer de copies de vos fichiers. Appuyez ou cliquez pour réparer votre lecteur.",
          L"Мы обнаружили ошибки на вашем диске с историей файлов и не можем сохранить копии ваших файлов. Коснитесь или щелкните, чтобы восстановить диск.",
          L"Encontramos erros em sua unidade de histórico de arquivos e não podemos salvar cópias de seus arquivos. Toque ou clique para reparar sua unidade.",
          L"Wir haben Fehler auf Ihrem Dateiversionslaufwerk gefunden und können keine Kopien Ihrer Dateien speichern. Tippen oder klicken Sie, um Ihr Laufwerk zu reparieren.",
          L"We hebben fouten gevonden op uw Bestandsgeschiedenis-station en kunnen geen kopieën van uw bestanden opslaan. Tik of klik om uw schijf te repareren.",
          L"Znaleźliśmy błędy na dysku Historii plików i nie możemy zapisać kopii Twoich plików. Stuknij lub kliknij, aby naprawić dysk.",
          L"Am găsit erori pe unitatea dvs. Istoricul fișierelor și nu putem salva copii ale fișierelor dvs. Atingeți sau faceți clic pentru a vă repara unitatea.",
          L"Dosya Geçmişi sürücünüzde hatalar bulduk ve dosyalarınızın kopyalarını kaydedemiyoruz. Sürücünüzü onarmak için dokunun veya tıklayın."}},
        {1773,
         {L"Your File History drive is full. Tap or click to select a different drive to keep saving copies of your files.",
          L"L'unità Cronologia file è piena. Tocca o fai clic per selezionare un'unità diversa per continuare a salvare copie dei tuoi file.",
          L"Su unidad de Historial de archivos está llena. Toque o haga clic para seleccionar una unidad diferente y seguir guardando copias de sus archivos.",
          L"Votre lecteur d'historique des fichiers est plein. Appuyez ou cliquez pour sélectionner un autre lecteur pour continuer à enregistrer des copies de vos fichiers.", L"Ваш диск с историей файлов заполнен. Коснитесь или щелкните, чтобы выбрать другой диск, чтобы продолжать сохранять копии файлов.", L"Sua unidade de Histórico de Arquivos está cheia. Toque ou clique para selecionar uma unidade diferente para continuar salvando cópias de seus arquivos.", L"Ihr Dateiversionslaufwerk ist voll. Tippen oder klicken Sie, um ein anderes Laufwerk auszuwählen und weiterhin Kopien Ihrer Dateien zu speichern.", L"Uw schijf met bestandsgeschiedenis is vol. Tik of klik om een ander station te selecteren om kopieën van uw bestanden te blijven opslaan.",
          L"Twój dysk Historii plików jest pełny. Stuknij lub kliknij, aby wybrać inny dysk, na którym chcesz dalej zapisywać kopie plików.",
          L"Unitatea dvs. Istoricul fișierelor este plină. Atingeți sau faceți clic pentru a selecta o altă unitate pentru a salva în continuare copii ale fișierelor dvs.",
          L"Dosya Geçmişi sürücünüz dolu. Dosyalarınızın kopyalarını kaydetmeye devam etmek amacıyla farklı bir sürücü seçmek için dokunun veya tıklayın."}},
        {1774,
         {L"Your File History drive is full. Tap or click to reduce the time File History keeps copies of your files.",
          L"L'unità Cronologia file è piena. Tocca o fai clic per ridurre il tempo in cui Cronologia file conserva le copie dei tuoi file.",
          L"Su unidad de Historial de archivos está llena. Toque o haga clic para reducir el tiempo que el Historial de archivos guarda copias de sus archivos.", L"Votre lecteur d'historique des fichiers est plein. Appuyez ou cliquez pour réduire la durée pendant laquelle l'historique des fichiers conserve des copies de vos fichiers.", L"Ваш диск с историей файлов заполнен. Коснитесь или щелкните, чтобы сократить время хранения копий ваших файлов в истории файлов.", L"Sua unidade de histórico de arquivos está cheia. Toque ou clique para reduzir o tempo que o Histórico de arquivos mantém cópias de seus arquivos.", L"Ihr Dateiversionslaufwerk ist voll. Tippen oder klicken Sie, um die Zeit zu verkürzen, in der der Dateiversionsverlauf Kopien Ihrer Dateien speichert.",
          L"Uw schijf met bestandsgeschiedenis is vol. Tik of klik om de tijd te verkorten waarin Bestandsgeschiedenis kopieën van uw bestanden bewaart.",
          L"Twój dysk Historii plików jest pełny. Stuknij lub kliknij, aby skrócić czas, przez który Historia plików przechowuje kopie plików.",
          L"Unitatea dvs. Istoricul fișierelor este plină. Atingeți sau faceți clic pentru a reduce timpul în care Istoricul fișierelor păstrează copiile fișierelor dvs.",
          L"Dosya Geçmişi sürücünüz dolu. Dosya Geçmişi'nin dosyalarınızın kopyalarını sakladığı süreyi azaltmak için dokunun veya tıklayın."}},
        {1775,
         {L"Your File History drive is almost full. Tap or click to select a different drive to keep saving copies of your files.", L"L'unità Cronologia file è quasi piena. Tocca o fai clic per selezionare un'unità diversa per continuare a salvare copie dei tuoi file.", L"Su unidad de Historial de archivos está casi llena. Toque o haga clic para seleccionar una unidad diferente y seguir guardando copias de sus archivos.", L"Votre lecteur d'historique des fichiers est presque plein. Appuyez ou cliquez pour sélectionner un autre lecteur pour continuer à enregistrer des copies de vos fichiers.", L"Ваш диск с историей файлов почти заполнен. Коснитесь или щелкните, чтобы выбрать другой диск, чтобы продолжать сохранять копии файлов.", L"Sua unidade de Histórico de Arquivos está quase cheia. Toque ou clique para selecionar uma unidade diferente para continuar salvando cópias de seus arquivos.", L"Ihr Dateiversionslaufwerk ist fast voll. Tippen oder klicken Sie, um ein anderes Laufwerk auszuwählen und weiterhin Kopien Ihrer Dateien zu speichern.",
          L"Uw schijf met bestandsgeschiedenis is bijna vol. Tik of klik om een ander station te selecteren om kopieën van uw bestanden te blijven opslaan.",
          L"Twój dysk Historii plików jest prawie pełny. Stuknij lub kliknij, aby wybrać inny dysk, na którym chcesz dalej zapisywać kopie plików.",
          L"Unitatea dvs. Istoricul fișierelor este aproape plină. Atingeți sau faceți clic pentru a selecta o altă unitate pentru a salva în continuare copii ale fișierelor dvs.",
          L"Dosya Geçmişi sürücünüz neredeyse dolu. Dosyalarınızın kopyalarını kaydetmeye devam etmek amacıyla farklı bir sürücü seçmek için dokunun veya tıklayın."}},
        {1776,
         {L"Your File History drive is almost full. Tap or click to reduce the time File History keeps copies of your files.",
          L"L'unità Cronologia file è quasi piena. Tocca o fai clic per ridurre il tempo in cui Cronologia file conserva le copie dei tuoi file.",
          L"Su unidad de Historial de archivos está casi llena. Toque o haga clic para reducir el tiempo que el Historial de archivos guarda copias de sus archivos.",
          L"Votre lecteur d'historique des fichiers est presque plein. Appuyez ou cliquez pour réduire la durée pendant laquelle l'historique des fichiers conserve des copies de vos fichiers.",
          L"Ваш диск с историей файлов почти заполнен. Коснитесь или щелкните, чтобы сократить время хранения копий ваших файлов в истории файлов.",
          L"Sua unidade de Histórico de Arquivos está quase cheia. Toque ou clique para reduzir o tempo que o Histórico de arquivos mantém cópias de seus arquivos.",
          L"Ihr Dateiversionslaufwerk ist fast voll. Tippen oder klicken Sie, um die Zeit zu verkürzen, in der der Dateiversionsverlauf Kopien Ihrer Dateien speichert.",
          L"Uw schijf met bestandsgeschiedenis is bijna vol. Tik of klik om de tijd te verkorten waarin Bestandsgeschiedenis kopieën van uw bestanden bewaart.",
          L"Twój dysk Historii plików jest prawie pełny. Stuknij lub kliknij, aby skrócić czas, przez który Historia plików przechowuje kopie plików.",
          L"Unitatea dvs. Istoricul fișierelor este aproape plină. Atingeți sau faceți clic pentru a reduce timpul în care Istoricul fișierelor păstrează copiile fișierelor dvs.",
          L"Dosya Geçmişi sürücünüz neredeyse dolu. Dosya Geçmişi'nin dosyalarınızın kopyalarını sakladığı süreyi azaltmak için dokunun veya tıklayın."}},
        {1777,
         {L"Your File History drive was disconnected for too long. Reconnect it and then tap or click to keep saving copies of your files.", L"L’unità di Cronologia file è rimasta scollegata troppo a lungo. Ricollegarla, quindi toccare o fare clic per continuare a salvare copie dei file.", L"Su unidad de Historial de archivos estuvo desconectada durante demasiado tiempo. Vuelva a conectarlo y luego toque o haga clic para seguir guardando copias de sus archivos.", L"Votre lecteur d'historique des fichiers a été déconnecté pendant trop longtemps. Reconnectez-le, puis appuyez ou cliquez pour continuer à enregistrer des copies de vos fichiers.",
          L"Ваш диск с историей файлов был отключен слишком долго. Подключите его повторно, а затем коснитесь или щелкните, чтобы продолжить сохранение копий файлов.",
          L"Sua unidade de histórico de arquivos ficou desconectada por muito tempo. Reconecte-o e toque ou clique para continuar salvando cópias de seus arquivos.",
          L"Die Verbindung zu Ihrem Dateiversionslaufwerk war zu lange unterbrochen. Schließen Sie es erneut an und tippen oder klicken Sie dann, um weiterhin Kopien Ihrer Dateien zu speichern.",
          L"Uw schijf voor bestandsgeschiedenis is te lang losgekoppeld. Sluit het opnieuw aan en tik of klik vervolgens om kopieën van uw bestanden op te slaan.",
          L"Twój dysk Historii plików został odłączony na zbyt długo. Podłącz go ponownie, a następnie dotknij lub kliknij, aby kontynuować zapisywanie kopii plików.",
          L"Unitatea dvs. Istoricul fișierelor a fost deconectată de prea mult timp. Reconectați-l și apoi atingeți sau faceți clic pentru a salva în continuare copii ale fișierelor dvs.",
          L"Dosya Geçmişi sürücünüzün bağlantısı çok uzun süre kesildi. Yeniden bağlayın ve ardından dosyalarınızın kopyalarını kaydetmeye devam etmek için dokunun veya tıklayın."}},
        {1778,
         {L"File History can't save copies of all of your files because of limitations with your File History drive's file system. Tap or click to select a different drive.", L"Cronologia file non può salvare copie di tutti i file a causa delle limitazioni del file system dell'unità Cronologia file. Tocca o fai clic per selezionare un'unità diversa.", L"El Historial de archivos no puede guardar copias de todos sus archivos debido a limitaciones con el sistema de archivos de su unidad Historial de archivos. Toque o haga clic para seleccionar una unidad diferente.", L"L'Historique des fichiers ne peut pas enregistrer des copies de tous vos fichiers en raison des limitations du système de fichiers de votre lecteur Historique des fichiers. Appuyez ou cliquez pour sélectionner un autre lecteur.", L"История файлов не может сохранять копии всех ваших файлов из-за ограничений файловой системы вашего диска истории файлов. Коснитесь или щелкните, чтобы выбрать другой диск.", L"O Histórico de Arquivos não pode salvar cópias de todos os seus arquivos devido a limitações do sistema de arquivos da sua unidade de Histórico de Arquivos. Toque ou clique para selecionar uma unidade diferente.",
          L"Der Dateiversionsverlauf kann aufgrund von Einschränkungen im Dateisystem Ihres Dateiversionslaufwerks keine Kopien aller Ihrer Dateien speichern. Tippen oder klicken Sie, um ein anderes Laufwerk auszuwählen.",
          L"Bestandsgeschiedenis kan geen kopieën van al uw bestanden opslaan vanwege beperkingen met het bestandssysteem van uw Bestandsgeschiedenis-station. Tik of klik om een ander station te selecteren.",
          L"Historia plików nie może zapisać kopii wszystkich plików z powodu ograniczeń systemu plików dysku Historii plików. Stuknij lub kliknij, aby wybrać inny dysk.",
          L"Istoricul fișierelor nu poate salva copii ale tuturor fișierelor dvs. din cauza limitărilor sistemului de fișiere al unității dvs. Istoricul fișierelor. Atingeți sau faceți clic pentru a selecta o altă unitate.",
          L"Dosya Geçmişi, Dosya Geçmişi sürücünüzün dosya sistemindeki sınırlamalar nedeniyle tüm dosyalarınızın kopyalarını kaydedemez. Farklı bir sürücü seçmek için dokunun veya tıklayın."}},
        {1779,
         {L"Restoring your files has been suspended for a while because your File History drive isn’t connected.",
          L"Il ripristino dei file è stato sospeso per un po' perché l'unità Cronologia file non è connessa.",
          L"La restauración de sus archivos se ha suspendido por un tiempo porque su unidad de Historial de archivos no está conectada.",
          L"La restauration de vos fichiers a été suspendue pendant un certain temps car votre lecteur d'historique des fichiers n'est pas connecté.",
          L"Восстановление ваших файлов было приостановлено на некоторое время, поскольку ваш диск истории файлов не подключен.",
          L"A restauração de seus arquivos foi suspensa por um tempo porque sua unidade de histórico de arquivos não está conectada.",
          L"Die Wiederherstellung Ihrer Dateien wurde für eine Weile ausgesetzt, da Ihr Dateiversionslaufwerk nicht verbunden ist.",
          L"Het herstellen van uw bestanden is een tijdje opgeschort omdat uw bestandsgeschiedenisstation niet is aangesloten.",
          L"Przywracanie plików zostało na jakiś czas wstrzymane, ponieważ dysk Historii plików nie jest podłączony.",
          L"Restaurarea fișierelor dvs. a fost suspendată pentru o perioadă, deoarece unitatea dvs. Istoricul fișierelor nu este conectată.",
          L"Dosya Geçmişi sürücünüz bağlı olmadığından dosyalarınızın geri yüklenmesi bir süreliğine askıya alındı."}},
        {1780,
         {L"Restoring your libraries and folders is currently suspended and will resume as soon as your File History drive is available.",
          L"Il ripristino delle librerie e delle cartelle è attualmente sospeso e riprenderà non appena l'unità Cronologia file sarà disponibile.",
          L"La restauración de sus bibliotecas y carpetas está actualmente suspendida y se reanudará tan pronto como su unidad de Historial de archivos esté disponible.",
          L"La restauration de vos bibliothèques et dossiers est actuellement suspendue et reprendra dès que votre lecteur d'historique des fichiers sera disponible.",
          L"Восстановление ваших библиотек и папок в настоящее время приостановлено и возобновится, как только ваш диск истории файлов станет доступен.", L"A restauração de suas bibliotecas e pastas está atualmente suspensa e será retomada assim que sua unidade de histórico de arquivos estiver disponível.", L"Die Wiederherstellung Ihrer Bibliotheken und Ordner ist derzeit ausgesetzt und wird fortgesetzt, sobald Ihr Dateiversionslaufwerk verfügbar ist.", L"Het herstellen van uw bibliotheken en mappen is momenteel opgeschort en wordt hervat zodra uw bestandsgeschiedenisstation beschikbaar is.", L"Przywracanie bibliotek i folderów jest obecnie zawieszone i zostanie wznowione, gdy tylko dysk Historii plików będzie dostępny.",
          L"Restaurarea bibliotecilor și folderelor este în prezent suspendată și va relua imediat ce unitatea dvs. Istoricul fișierelor este disponibilă.",
          L"Kitaplıklarınızı ve klasörlerinizi geri yükleme işlemi şu anda askıya alındı ve Dosya Geçmişi sürücünüz kullanılabilir duruma gelir gelmez devam edecek."}},
        {1800,
         {L"Automatic Maintenance", L"Manutenzione automatica", L"Mantenimiento Automático",
          L"Entretien automatique", L"Автоматическое обслуживание", L"Manutenção Automática",
          L"Automatische Wartung", L"Automatisch onderhoud", L"Automatyczna konserwacja",
          L"Întreținere automată", L"Otomatik Bakım"}},
        {1801,
     {kAC3TextNoActionNeeded[0],
      kAC3TextNoActionNeeded[1],
      kAC3TextNoActionNeeded[2],
      kAC3TextNoActionNeeded[3],
      kAC3TextNoActionNeeded[4],
      kAC3TextNoActionNeeded[5],
      kAC3TextNoActionNeeded[6],
      kAC3TextNoActionNeeded[7],
      kAC3TextNoActionNeeded[8],
      kAC3TextNoActionNeeded[9],
      kAC3TextNoActionNeeded[10]}},
        {1802,
     {kAC3TextActionNeeded[0],
      kAC3TextActionNeeded[1],
      kAC3TextActionNeeded[2],
      kAC3TextActionNeeded[3],
      kAC3TextActionNeeded[4],
      kAC3TextActionNeeded[5],
      kAC3TextActionNeeded[6],
      kAC3TextActionNeeded[7],
      kAC3TextActionNeeded[8],
      kAC3TextActionNeeded[9],
      kAC3TextActionNeeded[10]}},
        {1803,
         {L"Maintenance in progress", L"Manutenzione in corso", L"Mantenimiento en curso",
          L"Entretien en cours", L"Выполняется техническое обслуживание",
          L"Manutenção em andamento", L"Wartung läuft", L"Onderhoud bezig", L"Konserwacja w toku",
          L"Întreținere în curs", L"Bakım devam ediyor"}},
        {1804,
         {L"Maintenance is stopping", L"La manutenzione si sta arrestando",
          L"El mantenimiento se está deteniendo", L"La maintenance s'arrête",
          L"Техническое обслуживание остановлено", L"A manutenção está parando",
          L"Die Wartung wird beendet", L"Het onderhoud stopt", L"Konserwacja zostaje zatrzymana",
          L"Întreținerea se oprește", L"Bakım durduruluyor"}},
        {1805,
         {L"Last run date: Unknown\nWindows was unable to determine the last date maintenance was run.",
          L"Data dell’ultima esecuzione: sconosciuta\nWindows non è riuscito a determinare la data dell’ultima esecuzione della manutenzione.",
          L"Última fecha de ejecución: Desconocida\nWindows no pudo determinar la última fecha en que se ejecutó el mantenimiento.",
          L"Date de la dernière exécution : Inconnue\nWindows n'a pas pu déterminer la dernière date d'exécution de la maintenance.",
          L"Дата последнего запуска: Неизвестно\nWindows не удалось определить дату последнего запуска обслуживания.",
          L"Data da última execução:\ndesconhecido O Windows não conseguiu determinar a última data em que a manutenção foi executada.",
          L"Datum der letzten Ausführung: Unbekannt\nWindows konnte das letzte Datum, an dem die Wartung ausgeführt wurde, nicht ermitteln.",
          L"Datum laatste uitvoering: Onbekend\nWindows kan de laatste datum waarop onderhoud is uitgevoerd niet vaststellen.",
          L"Data ostatniego uruchomienia: nieznana\nSystem Windows nie był w stanie określić daty ostatniego uruchomienia konserwacji.",
          L"Data ultimei rulări: necunoscută\nWindows nu a putut determina ultima dată la care a fost executată întreținerea.",
          L"Son çalıştırma tarihi: Bilinmiyor\nWindows, bakımın çalıştırıldığı son tarihi belirleyemedi."}},
        {1806,
         {L"Last run date: %2\nWindows automatically schedules maintenance activities to run on your computer.", L"Data dell'ultima esecuzione: %2\nWindows pianifica automaticamente le attività di manutenzione da eseguire sul computer.", L"Fecha de la última ejecución:%2\nWindows programa automáticamente las actividades de mantenimiento para ejecutarse en su computadora.", L"Date de la dernière exécution :%2\nWindows planifie automatiquement les activités de maintenance à exécuter sur votre ordinateur.",
          L"Дата последнего запуска:%2\nWindows автоматически планирует выполнение операций по техническому обслуживанию на вашем компьютере.",
          L"Data da última execução:%2\nO Windows agenda automaticamente atividades de manutenção para serem executadas em seu computador.",
          L"Datum der letzten Ausführung:%2\nWindows plant automatisch die Ausführung von Wartungsaktivitäten auf Ihrem Computer.",
          L"Datum laatste uitvoering:%2\nWindows plant automatisch onderhoudsactiviteiten voor uw computer.",
          L"Data ostatniego uruchomienia:%2\nSystem Windows automatycznie planuje wykonanie czynności konserwacyjnych na Twoim komputerze.",
          L"Data ultimei rulări:%2\nWindows programează automat activitățile de întreținere pentru a rula pe computerul dvs.",
          L"Son çalıştırma tarihi:%2\nWindows, bakım etkinliklerini bilgisayarınızda çalışacak şekilde otomatik olarak zamanlar."}},
        {1807,
         {L"Last run date: %2", L"Data dell'ultima esecuzione: %2",
          L"Fecha de la última ejecución:%2", L"Date de la dernière exécution :%2",
          L"Дата последнего запуска:%2", L"Data da última execução:%2",
          L"Datum der letzten Ausführung:%2", L"Datum laatste run:%2",
          L"Data ostatniego uruchomienia:%2", L"Data ultimei rulări:%2",
          L"Son çalıştırma tarihi:%2"}},
        {1809,
     {L"Start maintenance",
      L"Avvia la manutenzione",
      L"Iniciar mantenimiento",
      L"Démarrer la maintenance",
      L"Начать обслуживание",
      L"Iniciar a manutenção",
      L"Wartung starten",
      L"Onderhoud starten",
      L"Rozpocznij konserwację",
      L"Porniți întreținerea",
      L"Bakımı başlat"}},
        {1810,
     {L"Change maintenance settings",
      L"Modifica le impostazioni di manutenzione",
      L"Cambiar la configuración de mantenimiento",
      L"Modifier les paramètres de maintenance",
      L"Изменить параметры обслуживания",
      L"Alterar as definições de manutenção",
      L"Wartungseinstellungen ändern",
      L"Onderhoudsinstellingen wijzigen",
      L"Zmień ustawienia konserwacji",
      L"Modificați setările de întreținere",
      L"Bakım ayarlarını değiştir"}},
        {1811,
     {L"Stop maintenance",
      L"Interrompi la manutenzione",
      L"Detener mantenimiento",
      L"Arrêter la maintenance",
      L"Остановить обслуживание",
      L"Parar a manutenção",
      L"Wartung beenden",
      L"Onderhoud stoppen",
      L"Zatrzymaj konserwację",
      L"Opriți întreținerea",
      L"Bakımı durdur"}},
        {1813,
         {L"Automatic Maintenance was delayed. Maintenance tasks will run at the next scheduled time, or you can start maintenance now.",
          L"La Manutenzione automatica è stata ritardata. Le attività di manutenzione verranno eseguite all'orario pianificato successivo oppure puoi iniziare la manutenzione adesso.",
          L"El mantenimiento automático se retrasó. Las tareas de mantenimiento se ejecutarán en el próximo horario programado o puede iniciar el mantenimiento ahora.",
          L"La maintenance automatique a été retardée. Les tâches de maintenance s'exécuteront à la prochaine heure planifiée, ou vous pouvez démarrer la maintenance maintenant.",
          L"Автоматическое обслуживание было отложено. Задачи обслуживания будут запущены в следующее запланированное время, или вы можете начать обслуживание сейчас.",
          L"A Manutenção Automática foi atrasada. As tarefas de manutenção serão executadas no próximo horário agendado ou você poderá iniciar a manutenção agora.",
          L"Die automatische Wartung wurde verzögert. Wartungsaufgaben werden zum nächsten geplanten Zeitpunkt ausgeführt, oder Sie können die Wartung jetzt starten.",
          L"Automatisch onderhoud is uitgesteld. Onderhoudstaken worden op de eerstvolgende geplande tijd uitgevoerd, maar u kunt ook nu met het onderhoud beginnen.",
          L"Konserwacja automatyczna została opóźniona. Zadania konserwacyjne zostaną uruchomione w następnym zaplanowanym terminie. Możesz też rozpocząć konserwację teraz.",
          L"Întreținerea automată a fost întârziată. Activitățile de întreținere vor rula la următoarea oră programată sau puteți începe întreținerea acum.",
          L"Otomatik Bakım ertelendi. Bakım görevleri bir sonraki programlanan saatte çalıştırılacak veya bakıma şimdi başlayabilirsiniz."}},
        {1814,
         {L"Run Automatic Maintenance now to optimize your computer",
          L"Esegui subito la Manutenzione automatica per ottimizzare il tuo computer",
          L"Ejecute el mantenimiento automático ahora para optimizar su computadora",
          L"Exécutez la maintenance automatique maintenant pour optimiser votre ordinateur",
          L"Запустите автоматическое обслуживание сейчас, чтобы оптимизировать ваш компьютер.",
          L"Execute agora a Manutenção Automática para otimizar seu computador",
          L"Führen Sie jetzt die automatische Wartung aus, um Ihren Computer zu optimieren",
          L"Voer nu Automatisch onderhoud uit om uw computer te optimaliseren",
          L"Uruchom teraz automatyczną konserwację, aby zoptymalizować swój komputer",
          L"Rulați întreținere automată acum pentru a vă optimiza computerul",
          L"Bilgisayarınızı optimize etmek için Otomatik Bakımı şimdi çalıştırın"}},
        {1815,
     {kAC3TextRunMaintenance[0],
      kAC3TextRunMaintenance[1],
      kAC3TextRunMaintenance[2],
      kAC3TextRunMaintenance[3],
      kAC3TextRunMaintenance[4],
      kAC3TextRunMaintenance[5],
      kAC3TextRunMaintenance[6],
      kAC3TextRunMaintenance[7],
      kAC3TextRunMaintenance[8],
      kAC3TextRunMaintenance[9],
      kAC3TextRunMaintenance[10]}},
        {1816,
     {kAC3TextRunMaintenance[0],
      kAC3TextRunMaintenance[1],
      kAC3TextRunMaintenance[2],
      kAC3TextRunMaintenance[3],
      kAC3TextRunMaintenance[4],
      kAC3TextRunMaintenance[5],
      kAC3TextRunMaintenance[6],
      kAC3TextRunMaintenance[7],
      kAC3TextRunMaintenance[8],
      kAC3TextRunMaintenance[9],
      kAC3TextRunMaintenance[10]}},
        {1900,
         {L"Drive status", L"Stato delle unità", L"Estado de la unidad", L"État du lecteur",
          L"Состояние диска", L"Estado da unidade", L"Laufwerkstatus", L"Stationsstatus",
          L"Stan dysku", L"Starea unității", L"Sürücü durumu"}},
        {1901,
     {kAC3TextStatusOK[0],
      kAC3TextStatusOK[1],
      kAC3TextStatusOK[2],
      kAC3TextStatusOK[3],
      kAC3TextStatusOK[4],
      kAC3TextStatusOK[5],
      kAC3TextStatusOK[6],
      kAC3TextStatusOK[7],
      kAC3TextStatusOK[8],
      kAC3TextStatusOK[9],
      kAC3TextStatusOK[10]}},
        {1902,
         {L"All drives are working properly.", L"Tutte le unità funzionano correttamente.",
          L"Todas las unidades funcionan correctamente.",
          L"Tous les lecteurs fonctionnent correctement.", L"Все приводы работают правильно.",
          L"Todas as unidades estão funcionando corretamente.",
          L"Alle Laufwerke funktionieren ordnungsgemäß.", L"Alle schijven werken naar behoren.",
          L"Wszystkie dyski działają prawidłowo.", L"Toate unitățile funcționează corect.",
          L"Tüm sürücüler düzgün çalışıyor."}},
        {1903,
         {L"Online Scan Needed", L"È necessaria una scansione online",
          L"Se necesita escaneo en línea", L"Analyse en ligne nécessaire",
          L"Требуется онлайн-сканирование", L"Necessária verificação on-line",
          L"Online-Scan erforderlich", L"Onlinescan nodig", L"Potrzebne skanowanie online",
          L"Este necesară scanarea online", L"Çevrimiçi Tarama Gerekli"}},
        {1904,
     {kAC3TextDriveScanExplanation[0],
      kAC3TextDriveScanExplanation[1],
      kAC3TextDriveScanExplanation[2],
      kAC3TextDriveScanExplanation[3],
      kAC3TextDriveScanExplanation[4],
      kAC3TextDriveScanExplanation[5],
      kAC3TextDriveScanExplanation[6],
      kAC3TextDriveScanExplanation[7],
      kAC3TextDriveScanExplanation[8],
      kAC3TextDriveScanExplanation[9],
      kAC3TextDriveScanExplanation[10]}},
        {1905,
     {kAC3TextRunDriveScan[0],
      kAC3TextRunDriveScan[1],
      kAC3TextRunDriveScan[2],
      kAC3TextRunDriveScan[3],
      kAC3TextRunDriveScan[4],
      kAC3TextRunDriveScan[5],
      kAC3TextRunDriveScan[6],
      kAC3TextRunDriveScan[7],
      kAC3TextRunDriveScan[8],
      kAC3TextRunDriveScan[9],
      kAC3TextRunDriveScan[10]}},
        {1906,
     {kAC3TextDriveScanExplanation[0],
      kAC3TextDriveScanExplanation[1],
      kAC3TextDriveScanExplanation[2],
      kAC3TextDriveScanExplanation[3],
      kAC3TextDriveScanExplanation[4],
      kAC3TextDriveScanExplanation[5],
      kAC3TextDriveScanExplanation[6],
      kAC3TextDriveScanExplanation[7],
      kAC3TextDriveScanExplanation[8],
      kAC3TextDriveScanExplanation[9],
      kAC3TextDriveScanExplanation[10]}},
        {1907,
     {kAC3TextScanDriveForErrors[0],
      kAC3TextScanDriveForErrors[1],
      kAC3TextScanDriveForErrors[2],
      kAC3TextScanDriveForErrors[3],
      kAC3TextScanDriveForErrors[4],
      kAC3TextScanDriveForErrors[5],
      kAC3TextScanDriveForErrors[6],
      kAC3TextScanDriveForErrors[7],
      kAC3TextScanDriveForErrors[8],
      kAC3TextScanDriveForErrors[9],
      kAC3TextScanDriveForErrors[10]}},
        {1908,
     {kAC3TextScanDriveForErrors[0],
      kAC3TextScanDriveForErrors[1],
      kAC3TextScanDriveForErrors[2],
      kAC3TextScanDriveForErrors[3],
      kAC3TextScanDriveForErrors[4],
      kAC3TextScanDriveForErrors[5],
      kAC3TextScanDriveForErrors[6],
      kAC3TextScanDriveForErrors[7],
      kAC3TextScanDriveForErrors[8],
      kAC3TextScanDriveForErrors[9],
      kAC3TextScanDriveForErrors[10]}},
        {1909,
         {L"Click to start scan", L"Fare clic per avviare la scansione",
          L"Haga clic para iniciar el escaneo", L"Cliquez pour lancer l'analyse",
          L"Нажмите, чтобы начать сканирование.", L"Clique para iniciar a digitalização",
          L"Klicken Sie, um den Scan zu starten", L"Klik om het scannen te starten",
          L"Kliknij, aby rozpocząć skanowanie", L"Faceți clic pentru a începe scanarea",
          L"Taramayı başlatmak için tıklayın"}},
        {1910,
     {kAC3TextRestartRequired[0],
      kAC3TextRestartRequired[1],
      kAC3TextRestartRequired[2],
      kAC3TextRestartRequired[3],
      kAC3TextRestartRequired[4],
      kAC3TextRestartRequired[5],
      kAC3TextRestartRequired[6],
      kAC3TextRestartRequired[7],
      kAC3TextRestartRequired[8],
      kAC3TextRestartRequired[9],
      kAC3TextRestartRequired[10]}},
        {1911,
     {kAC3TextRestartToRepairExplanation[0],
      kAC3TextRestartToRepairExplanation[1],
      kAC3TextRestartToRepairExplanation[2],
      kAC3TextRestartToRepairExplanation[3],
      kAC3TextRestartToRepairExplanation[4],
      kAC3TextRestartToRepairExplanation[5],
      kAC3TextRestartToRepairExplanation[6],
      kAC3TextRestartToRepairExplanation[7],
      kAC3TextRestartToRepairExplanation[8],
      kAC3TextRestartToRepairExplanation[9],
      kAC3TextRestartToRepairExplanation[10]}},
        {1912,
     {kAC3TextRestart[0],
      kAC3TextRestart[1],
      kAC3TextRestart[2],
      kAC3TextRestart[3],
      kAC3TextRestart[4],
      kAC3TextRestart[5],
      kAC3TextRestart[6],
      kAC3TextRestart[7],
      kAC3TextRestart[8],
      kAC3TextRestart[9],
      kAC3TextRestart[10]}},
        {1913,
     {kAC3TextRestartToRepairExplanation[0],
      kAC3TextRestartToRepairExplanation[1],
      kAC3TextRestartToRepairExplanation[2],
      kAC3TextRestartToRepairExplanation[3],
      kAC3TextRestartToRepairExplanation[4],
      kAC3TextRestartToRepairExplanation[5],
      kAC3TextRestartToRepairExplanation[6],
      kAC3TextRestartToRepairExplanation[7],
      kAC3TextRestartToRepairExplanation[8],
      kAC3TextRestartToRepairExplanation[9],
      kAC3TextRestartToRepairExplanation[10]}},
        {1914,
     {kAC3TextRestartToRepairDrive[0],
      kAC3TextRestartToRepairDrive[1],
      kAC3TextRestartToRepairDrive[2],
      kAC3TextRestartToRepairDrive[3],
      kAC3TextRestartToRepairDrive[4],
      kAC3TextRestartToRepairDrive[5],
      kAC3TextRestartToRepairDrive[6],
      kAC3TextRestartToRepairDrive[7],
      kAC3TextRestartToRepairDrive[8],
      kAC3TextRestartToRepairDrive[9],
      kAC3TextRestartToRepairDrive[10]}},
        {1915,
     {kAC3TextRestartToRepairDrive[0],
      kAC3TextRestartToRepairDrive[1],
      kAC3TextRestartToRepairDrive[2],
      kAC3TextRestartToRepairDrive[3],
      kAC3TextRestartToRepairDrive[4],
      kAC3TextRestartToRepairDrive[5],
      kAC3TextRestartToRepairDrive[6],
      kAC3TextRestartToRepairDrive[7],
      kAC3TextRestartToRepairDrive[8],
      kAC3TextRestartToRepairDrive[9],
      kAC3TextRestartToRepairDrive[10]}},
        {1916,
     {kAC3TextClickToRestart[0],
      kAC3TextClickToRestart[1],
      kAC3TextClickToRestart[2],
      kAC3TextClickToRestart[3],
      kAC3TextClickToRestart[4],
      kAC3TextClickToRestart[5],
      kAC3TextClickToRestart[6],
      kAC3TextClickToRestart[7],
      kAC3TextClickToRestart[8],
      kAC3TextClickToRestart[9],
      kAC3TextClickToRestart[10]}},
        {1917,
     {kAC3TextRestartRequired[0],
      kAC3TextRestartRequired[1],
      kAC3TextRestartRequired[2],
      kAC3TextRestartRequired[3],
      kAC3TextRestartRequired[4],
      kAC3TextRestartRequired[5],
      kAC3TextRestartRequired[6],
      kAC3TextRestartRequired[7],
      kAC3TextRestartRequired[8],
      kAC3TextRestartRequired[9],
      kAC3TextRestartRequired[10]}},
        {1918,
     {kAC3TextLongRepairExplanation[0],
      kAC3TextLongRepairExplanation[1],
      kAC3TextLongRepairExplanation[2],
      kAC3TextLongRepairExplanation[3],
      kAC3TextLongRepairExplanation[4],
      kAC3TextLongRepairExplanation[5],
      kAC3TextLongRepairExplanation[6],
      kAC3TextLongRepairExplanation[7],
      kAC3TextLongRepairExplanation[8],
      kAC3TextLongRepairExplanation[9],
      kAC3TextLongRepairExplanation[10]}},
        {1919,
     {kAC3TextRestart[0],
      kAC3TextRestart[1],
      kAC3TextRestart[2],
      kAC3TextRestart[3],
      kAC3TextRestart[4],
      kAC3TextRestart[5],
      kAC3TextRestart[6],
      kAC3TextRestart[7],
      kAC3TextRestart[8],
      kAC3TextRestart[9],
      kAC3TextRestart[10]}},
        {1920,
     {kAC3TextLongRepairExplanation[0],
      kAC3TextLongRepairExplanation[1],
      kAC3TextLongRepairExplanation[2],
      kAC3TextLongRepairExplanation[3],
      kAC3TextLongRepairExplanation[4],
      kAC3TextLongRepairExplanation[5],
      kAC3TextLongRepairExplanation[6],
      kAC3TextLongRepairExplanation[7],
      kAC3TextLongRepairExplanation[8],
      kAC3TextLongRepairExplanation[9],
      kAC3TextLongRepairExplanation[10]}},
        {1921,
     {kAC3TextRestartToRepairDrive[0],
      kAC3TextRestartToRepairDrive[1],
      kAC3TextRestartToRepairDrive[2],
      kAC3TextRestartToRepairDrive[3],
      kAC3TextRestartToRepairDrive[4],
      kAC3TextRestartToRepairDrive[5],
      kAC3TextRestartToRepairDrive[6],
      kAC3TextRestartToRepairDrive[7],
      kAC3TextRestartToRepairDrive[8],
      kAC3TextRestartToRepairDrive[9],
      kAC3TextRestartToRepairDrive[10]}},
        {1922,
     {kAC3TextRestartToRepairDrive[0],
      kAC3TextRestartToRepairDrive[1],
      kAC3TextRestartToRepairDrive[2],
      kAC3TextRestartToRepairDrive[3],
      kAC3TextRestartToRepairDrive[4],
      kAC3TextRestartToRepairDrive[5],
      kAC3TextRestartToRepairDrive[6],
      kAC3TextRestartToRepairDrive[7],
      kAC3TextRestartToRepairDrive[8],
      kAC3TextRestartToRepairDrive[9],
      kAC3TextRestartToRepairDrive[10]}},
        {1923,
     {kAC3TextClickToRestart[0],
      kAC3TextClickToRestart[1],
      kAC3TextClickToRestart[2],
      kAC3TextClickToRestart[3],
      kAC3TextClickToRestart[4],
      kAC3TextClickToRestart[5],
      kAC3TextClickToRestart[6],
      kAC3TextClickToRestart[7],
      kAC3TextClickToRestart[8],
      kAC3TextClickToRestart[9],
      kAC3TextClickToRestart[10]}},
        {1924,
         {L"Scanning drive", L"Scansione dell'unità", L"Unidad de escaneo",
          L"Lecteur de numérisation", L"Сканирующий привод", L"Unidade de digitalização",
          L"Laufwerk scannen", L"Scanstation", L"Dysk skanujący", L"Unitate de scanare",
          L"Tarama sürücüsü"}},
        {1925,
         {L"You can keep using the drive during the scan.",
          L"È possibile continuare a utilizzare l'unità durante la scansione.",
          L"Puede seguir usando la unidad durante el escaneo.",
          L"Vous pouvez continuer à utiliser le lecteur pendant l'analyse.",
          L"Вы можете продолжать использовать накопитель во время сканирования.",
          L"Você pode continuar usando a unidade durante a varredura.",
          L"Sie können das Laufwerk während des Scans weiter verwenden.",
          L"U kunt de schijf blijven gebruiken tijdens de scan.",
          L"Podczas skanowania możesz nadal korzystać z napędu.",
          L"Puteți continua să utilizați unitatea în timpul scanării.",
          L"Tarama sırasında sürücüyü kullanmaya devam edebilirsiniz."}},
        {1926,
     {kAC3TextRunDriveScan[0],
      kAC3TextRunDriveScan[1],
      kAC3TextRunDriveScan[2],
      kAC3TextRunDriveScan[3],
      kAC3TextRunDriveScan[4],
      kAC3TextRunDriveScan[5],
      kAC3TextRunDriveScan[6],
      kAC3TextRunDriveScan[7],
      kAC3TextRunDriveScan[8],
      kAC3TextRunDriveScan[9],
      kAC3TextRunDriveScan[10]}},
        {2000,
         {L"Microsoft account", L"Account Microsoft", L"Cuenta de Microsoft", L"Compte Microsoft",
          L"Учетная запись Microsoft", L"Conta Microsoft", L"Microsoft-Konto", L"Microsoft-account",
          L"Konto Microsoft", L"Cont Microsoft", L"Microsoft hesabı"}},
        {2001,
     {kAC3TextActionNeeded[0],
      kAC3TextActionNeeded[1],
      kAC3TextActionNeeded[2],
      kAC3TextActionNeeded[3],
      kAC3TextActionNeeded[4],
      kAC3TextActionNeeded[5],
      kAC3TextActionNeeded[6],
      kAC3TextActionNeeded[7],
      kAC3TextActionNeeded[8],
      kAC3TextActionNeeded[9],
      kAC3TextActionNeeded[10]}},
        {2002,
     {L"Sign in with your most recent Microsoft account password.",
      L"Accedi con la password più recente del tuo account Microsoft.",
      L"Inicie sesión con la contraseña más reciente de su cuenta Microsoft.",
      L"Connectez-vous avec le mot de passe le plus récent de votre compte Microsoft.",
      L"Войдите, используя последний пароль своей учётной записи Microsoft.",
      L"Inicie sessão com a palavra-passe mais recente da sua conta Microsoft.",
      L"Melden Sie sich mit dem aktuellen Kennwort Ihres Microsoft-Kontos an.",
      L"Meld u aan met het meest recente wachtwoord van uw Microsoft-account.",
      L"Zaloguj się przy użyciu najnowszego hasła do konta Microsoft.",
      L"Conectați-vă cu cea mai recentă parolă a contului Microsoft.",
      L"Microsoft hesabınızın en son parolasıyla oturum açın."}},
        {2003,
         {L"Sign in", L"Accedi", L"Iniciar sesión", L"Se connecter", L"Войти", L"Entrar",
          L"Anmelden", L"Log in", L"Zaloguj się", L"Conectați-vă", L"Oturum aç"}},
        {2004,
         {L"Click here to enter your most recent password",
          L"Fare clic qui per inserire la password più recente",
          L"Haga clic aquí para ingresar su contraseña más reciente",
          L"Cliquez ici pour saisir votre mot de passe le plus récent",
          L"Нажмите здесь, чтобы ввести последний пароль.",
          L"Clique aqui para inserir sua senha mais recente",
          L"Klicken Sie hier, um Ihr aktuelles Passwort einzugeben",
          L"Klik hier om uw meest recente wachtwoord in te voeren",
          L"Kliknij tutaj, aby wprowadzić swoje najnowsze hasło",
          L"Faceți clic aici pentru a introduce cea mai recentă parolă",
          L"En güncel şifrenizi girmek için burayı tıklayın"}},
        {2005,
         {L"You need to sign in with your most recent Microsoft account password.",
          L"È necessario accedere con la password dell'account Microsoft più recente.",
          L"Debe iniciar sesión con la contraseña de su cuenta de Microsoft más reciente.",
          L"Vous devez vous connecter avec le mot de passe de votre compte Microsoft le plus récent.",
          L"Вам необходимо войти в систему, используя последний пароль учетной записи Microsoft.",
          L"Você precisa entrar com a senha mais recente da sua conta da Microsoft.",
          L"Sie müssen sich mit Ihrem neuesten Microsoft-Kontokennwort anmelden.",
          L"U moet zich aanmelden met uw meest recente Microsoft-accountwachtwoord.",
          L"Musisz zalogować się przy użyciu najnowszego hasła do konta Microsoft.",
          L"Trebuie să vă conectați cu cea mai recentă parolă a contului Microsoft.",
          L"En güncel Microsoft hesabınızın parolasıyla oturum açmanız gerekiyor."}},
        {2006,
     {kAC3TextActionNeeded[0],
      kAC3TextActionNeeded[1],
      kAC3TextActionNeeded[2],
      kAC3TextActionNeeded[3],
      kAC3TextActionNeeded[4],
      kAC3TextActionNeeded[5],
      kAC3TextActionNeeded[6],
      kAC3TextActionNeeded[7],
      kAC3TextActionNeeded[8],
      kAC3TextActionNeeded[9],
      kAC3TextActionNeeded[10]}},
        {2007,
     {kAC3TextEmailAddressChanged[0],
      kAC3TextEmailAddressChanged[1],
      kAC3TextEmailAddressChanged[2],
      kAC3TextEmailAddressChanged[3],
      kAC3TextEmailAddressChanged[4],
      kAC3TextEmailAddressChanged[5],
      kAC3TextEmailAddressChanged[6],
      kAC3TextEmailAddressChanged[7],
      kAC3TextEmailAddressChanged[8],
      kAC3TextEmailAddressChanged[9],
      kAC3TextEmailAddressChanged[10]}},
        {2008,
         {L"Sign out", L"Esci", L"Cerrar sesión", L"se déconnecter", L"Выход", L"Sair", L"Abmelden",
          L"Afmelden", L"Wyloguj się", L"Deconectați-vă", L"Oturumu kapat"}},
        {2009,
         {L"Sign in with your new email address", L"Accedi con il tuo nuovo indirizzo email",
          L"Inicie sesión con su nueva dirección de correo electrónico",
          L"Connectez-vous avec votre nouvelle adresse e-mail",
          L"Войдите в систему, используя новый адрес электронной почты.",
          L"Faça login com seu novo endereço de e-mail",
          L"Melden Sie sich mit Ihrer neuen E-Mail-Adresse an",
          L"Meld u aan met uw nieuwe e-mailadres", L"Zaloguj się swoim nowym adresem e-mail",
          L"Conectați-vă cu noua adresă de e-mail", L"Yeni e-posta adresinizle oturum açın"}},
        {2010,
     {kAC3TextEmailAddressChanged[0],
      kAC3TextEmailAddressChanged[1],
      kAC3TextEmailAddressChanged[2],
      kAC3TextEmailAddressChanged[3],
      kAC3TextEmailAddressChanged[4],
      kAC3TextEmailAddressChanged[5],
      kAC3TextEmailAddressChanged[6],
      kAC3TextEmailAddressChanged[7],
      kAC3TextEmailAddressChanged[8],
      kAC3TextEmailAddressChanged[9],
      kAC3TextEmailAddressChanged[10]}},
        {2011,
     {kAC3TextActionNeeded[0],
      kAC3TextActionNeeded[1],
      kAC3TextActionNeeded[2],
      kAC3TextActionNeeded[3],
      kAC3TextActionNeeded[4],
      kAC3TextActionNeeded[5],
      kAC3TextActionNeeded[6],
      kAC3TextActionNeeded[7],
      kAC3TextActionNeeded[8],
      kAC3TextActionNeeded[9],
      kAC3TextActionNeeded[10]}},
        {2012,
     {kAC3TextParentPermissionRequired[0],
      kAC3TextParentPermissionRequired[1],
      kAC3TextParentPermissionRequired[2],
      kAC3TextParentPermissionRequired[3],
      kAC3TextParentPermissionRequired[4],
      kAC3TextParentPermissionRequired[5],
      kAC3TextParentPermissionRequired[6],
      kAC3TextParentPermissionRequired[7],
      kAC3TextParentPermissionRequired[8],
      kAC3TextParentPermissionRequired[9],
      kAC3TextParentPermissionRequired[10]}},
        {2013,
         {L"Ask a parent", L"Chiedere a un genitore", L"Pregúntale a un padre",
          L"Demandez à un parent", L"Спросите родителя", L"Pergunte a um dos pais",
          L"Fragen Sie einen Elternteil", L"Vraag het aan een ouder", L"Zapytaj rodzica",
          L"Întrebați un părinte", L"Bir ebeveyne sorun"}},
        {2014,
     {kAC3TextAskPermission[0],
      kAC3TextAskPermission[1],
      kAC3TextAskPermission[2],
      kAC3TextAskPermission[3],
      kAC3TextAskPermission[4],
      kAC3TextAskPermission[5],
      kAC3TextAskPermission[6],
      kAC3TextAskPermission[7],
      kAC3TextAskPermission[8],
      kAC3TextAskPermission[9],
      kAC3TextAskPermission[10]}},
        {2015,
     {kAC3TextParentPermissionRequired[0],
      kAC3TextParentPermissionRequired[1],
      kAC3TextParentPermissionRequired[2],
      kAC3TextParentPermissionRequired[3],
      kAC3TextParentPermissionRequired[4],
      kAC3TextParentPermissionRequired[5],
      kAC3TextParentPermissionRequired[6],
      kAC3TextParentPermissionRequired[7],
      kAC3TextParentPermissionRequired[8],
      kAC3TextParentPermissionRequired[9],
      kAC3TextParentPermissionRequired[10]}},
        {2016,
     {kAC3TextActionNeeded[0],
      kAC3TextActionNeeded[1],
      kAC3TextActionNeeded[2],
      kAC3TextActionNeeded[3],
      kAC3TextActionNeeded[4],
      kAC3TextActionNeeded[5],
      kAC3TextActionNeeded[6],
      kAC3TextActionNeeded[7],
      kAC3TextActionNeeded[8],
      kAC3TextActionNeeded[9],
      kAC3TextActionNeeded[10]}},
        {2017,
         {L"You didn't use your Microsoft account for a while, so it expired. Sign in with a different Microsoft account-you can make a new one-or create an account only for this PC.",
          L"Non hai utilizzato il tuo account Microsoft per un po', quindi è scaduto. Accedi con un account Microsoft diverso: puoi crearne uno nuovo oppure creare un account solo per questo PC.", L"No usó su cuenta de Microsoft por un tiempo, por lo que expiró. Inicie sesión con una cuenta de Microsoft diferente (puede crear una nueva) o crear una cuenta solo para esta PC.",
          L"Vous n'avez pas utilisé votre compte Microsoft pendant un certain temps, il a donc expiré. Connectez-vous avec un autre compte Microsoft (vous pouvez en créer un nouveau) ou créez un compte uniquement pour ce PC.",
          L"Вы какое-то время не использовали свою учетную запись Microsoft, поэтому срок ее действия истек. Войдите в систему с другой учетной записью Microsoft (вы можете создать новую) или создайте учетную запись только для этого компьютера.",
          L"Você não usou sua conta da Microsoft por um tempo, então ela expirou. Faça login com uma conta Microsoft diferente – você pode criar uma nova – ou crie uma conta apenas para este PC.",
          L"Sie haben Ihr Microsoft-Konto eine Zeit lang nicht verwendet, daher ist es abgelaufen. Melden Sie sich mit einem anderen Microsoft-Konto an – Sie können ein neues erstellen – oder erstellen Sie ein Konto nur für diesen PC.",
          L"U heeft uw Microsoft-account een tijdje niet gebruikt, waardoor deze is verlopen. Meld u aan met een ander Microsoft-account (u kunt een nieuw account maken) of maak alleen een account voor deze pc.",
          L"Nie korzystałeś ze swojego konta Microsoft przez jakiś czas, więc wygasło ono. Zaloguj się przy użyciu innego konta Microsoft — możesz utworzyć nowe — lub utwórz konto tylko dla tego komputera.",
          L"Nu v-ați folosit contul Microsoft o perioadă, așa că a expirat. Conectați-vă cu un alt cont Microsoft - puteți crea unul nou - sau creați un cont numai pentru acest computer.",
          L"Microsoft hesabınızı bir süre kullanmadınız, dolayısıyla süresi doldu. Farklı bir Microsoft hesabıyla oturum açın; yeni bir hesap oluşturabilir veya yalnızca bu bilgisayar için bir hesap oluşturabilirsiniz."}},
        {2018,
     {kAC3TextUpdateAccount[0],
      kAC3TextUpdateAccount[1],
      kAC3TextUpdateAccount[2],
      kAC3TextUpdateAccount[3],
      kAC3TextUpdateAccount[4],
      kAC3TextUpdateAccount[5],
      kAC3TextUpdateAccount[6],
      kAC3TextUpdateAccount[7],
      kAC3TextUpdateAccount[8],
      kAC3TextUpdateAccount[9],
      kAC3TextUpdateAccount[10]}},
        {2019,
     {kAC3TextUpdateAccount[0],
      kAC3TextUpdateAccount[1],
      kAC3TextUpdateAccount[2],
      kAC3TextUpdateAccount[3],
      kAC3TextUpdateAccount[4],
      kAC3TextUpdateAccount[5],
      kAC3TextUpdateAccount[6],
      kAC3TextUpdateAccount[7],
      kAC3TextUpdateAccount[8],
      kAC3TextUpdateAccount[9],
      kAC3TextUpdateAccount[10]}},
        {2020,
         {L"You didn't use your Microsoft account for a while, so it expired.",
          L"Non hai utilizzato il tuo account Microsoft per un po', quindi è scaduto.",
          L"No usó su cuenta de Microsoft por un tiempo, por lo que expiró.",
          L"Vous n'avez pas utilisé votre compte Microsoft pendant un certain temps, il a donc expiré.",
          L"Вы какое-то время не использовали свою учетную запись Microsoft, поэтому срок ее действия истек.",
          L"Você não usou sua conta da Microsoft por um tempo, então ela expirou.",
          L"Sie haben Ihr Microsoft-Konto eine Zeit lang nicht verwendet, daher ist es abgelaufen.",
          L"U heeft uw Microsoft-account een tijdje niet gebruikt, waardoor deze is verlopen.",
          L"Nie korzystałeś z konta Microsoft przez jakiś czas, więc wygasło ono.",
          L"Nu v-ați folosit contul Microsoft o perioadă, așa că a expirat.",
          L"Microsoft hesabınızı bir süre kullanmadınız, dolayısıyla süresi doldu."}},
        {2021,
     {kAC3TextActionNeeded[0],
      kAC3TextActionNeeded[1],
      kAC3TextActionNeeded[2],
      kAC3TextActionNeeded[3],
      kAC3TextActionNeeded[4],
      kAC3TextActionNeeded[5],
      kAC3TextActionNeeded[6],
      kAC3TextActionNeeded[7],
      kAC3TextActionNeeded[8],
      kAC3TextActionNeeded[9],
      kAC3TextActionNeeded[10]}},
        {2022,
     {kAC3TextVerifyAccountOwnership[0],
      kAC3TextVerifyAccountOwnership[1],
      kAC3TextVerifyAccountOwnership[2],
      kAC3TextVerifyAccountOwnership[3],
      kAC3TextVerifyAccountOwnership[4],
      kAC3TextVerifyAccountOwnership[5],
      kAC3TextVerifyAccountOwnership[6],
      kAC3TextVerifyAccountOwnership[7],
      kAC3TextVerifyAccountOwnership[8],
      kAC3TextVerifyAccountOwnership[9],
      kAC3TextVerifyAccountOwnership[10]}},
        {2023,
     {kAC3TextVerifyIdentity[0],
      kAC3TextVerifyIdentity[1],
      kAC3TextVerifyIdentity[2],
      kAC3TextVerifyIdentity[3],
      kAC3TextVerifyIdentity[4],
      kAC3TextVerifyIdentity[5],
      kAC3TextVerifyIdentity[6],
      kAC3TextVerifyIdentity[7],
      kAC3TextVerifyIdentity[8],
      kAC3TextVerifyIdentity[9],
      kAC3TextVerifyIdentity[10]}},
        {2024,
         {L"Get back into your Microsoft account", L"Torna al tuo account Microsoft",
          L"Vuelva a ingresar a su cuenta de Microsoft", L"Revenez à votre compte Microsoft",
          L"Вернитесь в свою учетную запись Microsoft.", L"Volte para sua conta da Microsoft",
          L"Gehen Sie zurück zu Ihrem Microsoft-Konto", L"Ga terug naar uw Microsoft-account",
          L"Wróć do swojego konta Microsoft", L"Reveniți în contul dvs. Microsoft",
          L"Microsoft hesabınıza geri dönün"}},
        {2025,
     {kAC3TextVerifyAccountOwnership[0],
      kAC3TextVerifyAccountOwnership[1],
      kAC3TextVerifyAccountOwnership[2],
      kAC3TextVerifyAccountOwnership[3],
      kAC3TextVerifyAccountOwnership[4],
      kAC3TextVerifyAccountOwnership[5],
      kAC3TextVerifyAccountOwnership[6],
      kAC3TextVerifyAccountOwnership[7],
      kAC3TextVerifyAccountOwnership[8],
      kAC3TextVerifyAccountOwnership[9],
      kAC3TextVerifyAccountOwnership[10]}},
        {2026,
     {kAC3TextActionNeeded[0],
      kAC3TextActionNeeded[1],
      kAC3TextActionNeeded[2],
      kAC3TextActionNeeded[3],
      kAC3TextActionNeeded[4],
      kAC3TextActionNeeded[5],
      kAC3TextActionNeeded[6],
      kAC3TextActionNeeded[7],
      kAC3TextActionNeeded[8],
      kAC3TextActionNeeded[9],
      kAC3TextActionNeeded[10]}},
        {2027,
     {kAC3TextVerifyEmailAddress[0],
      kAC3TextVerifyEmailAddress[1],
      kAC3TextVerifyEmailAddress[2],
      kAC3TextVerifyEmailAddress[3],
      kAC3TextVerifyEmailAddress[4],
      kAC3TextVerifyEmailAddress[5],
      kAC3TextVerifyEmailAddress[6],
      kAC3TextVerifyEmailAddress[7],
      kAC3TextVerifyEmailAddress[8],
      kAC3TextVerifyEmailAddress[9],
      kAC3TextVerifyEmailAddress[10]}},
        {2028,
         {L"More info", L"Maggiori informazioni", L"Más información", L"Plus d'informations",
          L"Дополнительная информация", L"Mais informações", L"Weitere Informationen",
          L"Meer informatie", L"Więcej informacji", L"Mai multe informații", L"Daha fazla bilgi"}},
        {2029,
         {L"Finish setting up your account", L"Completa la configurazione del tuo account",
          L"Termine de configurar su cuenta", L"Terminez la configuration de votre compte",
          L"Завершите настройку учетной записи.", L"Conclua a configuração da sua conta",
          L"Schließen Sie die Einrichtung Ihres Kontos ab", L"Voltooi het instellen van uw account",
          L"Zakończ konfigurowanie swojego konta", L"Finalizați configurarea contului",
          L"Hesabınızın kurulumunu tamamlayın"}},
        {2030,
     {kAC3TextVerifyEmailAddress[0],
      kAC3TextVerifyEmailAddress[1],
      kAC3TextVerifyEmailAddress[2],
      kAC3TextVerifyEmailAddress[3],
      kAC3TextVerifyEmailAddress[4],
      kAC3TextVerifyEmailAddress[5],
      kAC3TextVerifyEmailAddress[6],
      kAC3TextVerifyEmailAddress[7],
      kAC3TextVerifyEmailAddress[8],
      kAC3TextVerifyEmailAddress[9],
      kAC3TextVerifyEmailAddress[10]}},
        {2031,
     {kAC3TextActionNeeded[0],
      kAC3TextActionNeeded[1],
      kAC3TextActionNeeded[2],
      kAC3TextActionNeeded[3],
      kAC3TextActionNeeded[4],
      kAC3TextActionNeeded[5],
      kAC3TextActionNeeded[6],
      kAC3TextActionNeeded[7],
      kAC3TextActionNeeded[8],
      kAC3TextActionNeeded[9],
      kAC3TextActionNeeded[10]}},
        {2032,
     {kAC3TextUpdateAccountInformation[0],
      kAC3TextUpdateAccountInformation[1],
      kAC3TextUpdateAccountInformation[2],
      kAC3TextUpdateAccountInformation[3],
      kAC3TextUpdateAccountInformation[4],
      kAC3TextUpdateAccountInformation[5],
      kAC3TextUpdateAccountInformation[6],
      kAC3TextUpdateAccountInformation[7],
      kAC3TextUpdateAccountInformation[8],
      kAC3TextUpdateAccountInformation[9],
      kAC3TextUpdateAccountInformation[10]}},
        {2033,
         {L"Update info", L"Aggiorna informazioni", L"Información de actualización",
          L"Mettre à jour les informations", L"Обновление информации", L"Atualizar informações",
          L"Informationen aktualisieren", L"Update-informatie", L"Aktualizacja informacji",
          L"Actualizați informațiile", L"Bilgileri güncelle"}},
        {2034,
         {L"Add missing Microsoft account info",
          L"Aggiungi le informazioni mancanti all’account Microsoft",
          L"Agregar información faltante de la cuenta de Microsoft",
          L"Ajouter les informations de compte Microsoft manquantes",
          L"Добавление недостающей информации об учетной записи Microsoft",
          L"Adicionar informações ausentes da conta da Microsoft",
          L"Fehlende Microsoft-Kontoinformationen hinzufügen",
          L"Ontbrekende Microsoft-accountgegevens toevoegen",
          L"Dodaj brakujące informacje o koncie Microsoft",
          L"Adăugați informațiile lipsă ale contului Microsoft",
          L"Eksik Microsoft hesabı bilgilerini ekleyin"}},
        {2035,
     {kAC3TextUpdateAccountInformation[0],
      kAC3TextUpdateAccountInformation[1],
      kAC3TextUpdateAccountInformation[2],
      kAC3TextUpdateAccountInformation[3],
      kAC3TextUpdateAccountInformation[4],
      kAC3TextUpdateAccountInformation[5],
      kAC3TextUpdateAccountInformation[6],
      kAC3TextUpdateAccountInformation[7],
      kAC3TextUpdateAccountInformation[8],
      kAC3TextUpdateAccountInformation[9],
      kAC3TextUpdateAccountInformation[10]}},
        {2036,
     {kAC3TextAccountSetupIncomplete[0],
      kAC3TextAccountSetupIncomplete[1],
      kAC3TextAccountSetupIncomplete[2],
      kAC3TextAccountSetupIncomplete[3],
      kAC3TextAccountSetupIncomplete[4],
      kAC3TextAccountSetupIncomplete[5],
      kAC3TextAccountSetupIncomplete[6],
      kAC3TextAccountSetupIncomplete[7],
      kAC3TextAccountSetupIncomplete[8],
      kAC3TextAccountSetupIncomplete[9],
      kAC3TextAccountSetupIncomplete[10]}},
        {2037,
     {kAC3TextVerifyAccountChanges[0],
      kAC3TextVerifyAccountChanges[1],
      kAC3TextVerifyAccountChanges[2],
      kAC3TextVerifyAccountChanges[3],
      kAC3TextVerifyAccountChanges[4],
      kAC3TextVerifyAccountChanges[5],
      kAC3TextVerifyAccountChanges[6],
      kAC3TextVerifyAccountChanges[7],
      kAC3TextVerifyAccountChanges[8],
      kAC3TextVerifyAccountChanges[9],
      kAC3TextVerifyAccountChanges[10]}},
        {2038,
     {kAC3TextVerifyIdentity[0],
      kAC3TextVerifyIdentity[1],
      kAC3TextVerifyIdentity[2],
      kAC3TextVerifyIdentity[3],
      kAC3TextVerifyIdentity[4],
      kAC3TextVerifyIdentity[5],
      kAC3TextVerifyIdentity[6],
      kAC3TextVerifyIdentity[7],
      kAC3TextVerifyIdentity[8],
      kAC3TextVerifyIdentity[9],
      kAC3TextVerifyIdentity[10]}},
        {2039,
         {L"Verify that you changed your account", L"Verifica le modifiche all’account Microsoft",
          L"Verifique que cambió su cuenta", L"Vérifiez que vous avez modifié votre compte",
          L"Убедитесь, что вы изменили свою учетную запись.",
          L"Verifique se você alterou sua conta",
          L"Stellen Sie sicher, dass Sie Ihr Konto geändert haben",
          L"Controleer of u uw account heeft gewijzigd", L"Sprawdź, czy zmieniłeś swoje konto",
          L"Verificați că v-ați schimbat contul", L"Hesabınızı değiştirdiğinizi doğrulayın"}},
        {2040,
     {kAC3TextVerifyAccountChanges[0],
      kAC3TextVerifyAccountChanges[1],
      kAC3TextVerifyAccountChanges[2],
      kAC3TextVerifyAccountChanges[3],
      kAC3TextVerifyAccountChanges[4],
      kAC3TextVerifyAccountChanges[5],
      kAC3TextVerifyAccountChanges[6],
      kAC3TextVerifyAccountChanges[7],
      kAC3TextVerifyAccountChanges[8],
      kAC3TextVerifyAccountChanges[9],
      kAC3TextVerifyAccountChanges[10]}},
        {2041,
     {kAC3TextAccountSetupIncomplete[0],
      kAC3TextAccountSetupIncomplete[1],
      kAC3TextAccountSetupIncomplete[2],
      kAC3TextAccountSetupIncomplete[3],
      kAC3TextAccountSetupIncomplete[4],
      kAC3TextAccountSetupIncomplete[5],
      kAC3TextAccountSetupIncomplete[6],
      kAC3TextAccountSetupIncomplete[7],
      kAC3TextAccountSetupIncomplete[8],
      kAC3TextAccountSetupIncomplete[9],
      kAC3TextAccountSetupIncomplete[10]}},
        {2042,
         {L"You need to add security info to help you get back into your Microsoft account.",
          L"È necessario aggiungere informazioni di sicurezza per aiutarti a recuperare l'accesso al tuo account Microsoft.",
          L"Debe agregar información de seguridad para ayudarlo a regresar a su cuenta de Microsoft.",
          L"Vous devez ajouter des informations de sécurité pour vous aider à revenir à votre compte Microsoft.",
          L"Вам необходимо добавить информацию безопасности, которая поможет вам вернуться в свою учетную запись Microsoft.",
          L"Você precisa adicionar informações de segurança para ajudá-lo a recuperar sua conta da Microsoft.",
          L"Sie müssen Sicherheitsinformationen hinzufügen, um den Zugriff auf Ihr Microsoft-Konto zu erleichtern.",
          L"U moet beveiligingsinformatie toevoegen om u te helpen weer toegang te krijgen tot uw Microsoft-account.",
          L"Musisz dodać informacje zabezpieczające, które pomogą Ci odzyskać dostęp do konta Microsoft.",
          L"Trebuie să adăugați informații de securitate pentru a vă ajuta să reveniți în contul Microsoft.",
          L"Microsoft hesabınıza tekrar erişmenize yardımcı olacak güvenlik bilgilerini eklemeniz gerekir."}},
        {2043,
         {L"Add info", L"Aggiungi informazioni", L"Agregar información",
          L"Ajouter des informations", L"Добавить информацию", L"Adicionar informações",
          L"Informationen hinzufügen", L"Info toevoegen", L"Dodaj informację",
          L"Adăugați informații", L"Bilgi ekle"}},
        {2044,
         {L"Add security info", L"Aggiungi informazioni di sicurezza",
          L"Agregar información de seguridad", L"Ajouter des informations de sécurité",
          L"Добавить информацию о безопасности", L"Adicionar informações de segurança",
          L"Sicherheitsinformationen hinzufügen", L"Beveiligingsinformatie toevoegen",
          L"Dodaj informacje zabezpieczające", L"Adăugați informații de securitate",
          L"Güvenlik bilgisi ekleyin"}},
        {2045,
         {L"Adding some more info to your account can help you get it back if you forget your password or lose access some other way.",
          L"L'aggiunta di ulteriori informazioni al tuo account può aiutarti a recuperarlo se dimentichi la password o perdi l'accesso in qualche altro modo.", L"Agregar más información a su cuenta puede ayudarlo a recuperarla si olvida su contraseña o pierde el acceso de alguna otra manera.", L"L'ajout d'informations supplémentaires à votre compte peut vous aider à le récupérer si vous oubliez votre mot de passe ou si vous perdez l'accès d'une autre manière.", L"Добавление дополнительной информации в вашу учетную запись может помочь вам вернуть ее, если вы забудете свой пароль или потеряете доступ каким-либо другим способом.", L"Adicionar mais informações à sua conta pode ajudá-lo a recuperá-la caso esqueça sua senha ou perca o acesso de alguma outra forma.", L"Das Hinzufügen weiterer Informationen zu Ihrem Konto kann Ihnen dabei helfen, Ihr Konto wiederherzustellen, wenn Sie Ihr Passwort vergessen oder auf andere Weise den Zugriff verlieren.", L"Door wat meer informatie aan uw account toe te voegen, kunt u deze terugkrijgen als u uw wachtwoord vergeet of op een andere manier de toegang verliest.", L"Dodanie większej ilości informacji do konta może pomóc Ci je odzyskać, jeśli zapomnisz hasła lub utracisz dostęp w inny sposób.", L"Adăugarea unor informații suplimentare în contul dvs. vă poate ajuta să le recuperați dacă uitați parola sau pierdeți accesul în alt mod.", L"Hesabınıza biraz daha bilgi eklemek, şifrenizi unutmanız veya başka bir şekilde erişiminizi kaybetmeniz durumunda hesabınızı geri almanıza yardımcı olabilir."}},
        {2046,
     {kAC3TextAccountSetupIncomplete[0],
      kAC3TextAccountSetupIncomplete[1],
      kAC3TextAccountSetupIncomplete[2],
      kAC3TextAccountSetupIncomplete[3],
      kAC3TextAccountSetupIncomplete[4],
      kAC3TextAccountSetupIncomplete[5],
      kAC3TextAccountSetupIncomplete[6],
      kAC3TextAccountSetupIncomplete[7],
      kAC3TextAccountSetupIncomplete[8],
      kAC3TextAccountSetupIncomplete[9],
      kAC3TextAccountSetupIncomplete[10]}},
        {2047,
     {kAC3TextVerifyToSyncPasswords[0],
      kAC3TextVerifyToSyncPasswords[1],
      kAC3TextVerifyToSyncPasswords[2],
      kAC3TextVerifyToSyncPasswords[3],
      kAC3TextVerifyToSyncPasswords[4],
      kAC3TextVerifyToSyncPasswords[5],
      kAC3TextVerifyToSyncPasswords[6],
      kAC3TextVerifyToSyncPasswords[7],
      kAC3TextVerifyToSyncPasswords[8],
      kAC3TextVerifyToSyncPasswords[9],
      kAC3TextVerifyToSyncPasswords[10]}},
        {2048,
     {kAC3TextVerifyIdentity[0],
      kAC3TextVerifyIdentity[1],
      kAC3TextVerifyIdentity[2],
      kAC3TextVerifyIdentity[3],
      kAC3TextVerifyIdentity[4],
      kAC3TextVerifyIdentity[5],
      kAC3TextVerifyIdentity[6],
      kAC3TextVerifyIdentity[7],
      kAC3TextVerifyIdentity[8],
      kAC3TextVerifyIdentity[9],
      kAC3TextVerifyIdentity[10]}},
        {2049,
         {L"Verify your identity on this PC", L"Verifica la tua identità su questo PC",
          L"Verifique su identidad en esta PC", L"Vérifiez votre identité sur ce PC",
          L"Подтвердите свою личность на этом ПК", L"Verifique sua identidade neste PC",
          L"Überprüfen Sie Ihre Identität auf diesem PC", L"Controleer uw identiteit op deze pc",
          L"Zweryfikuj swoją tożsamość na tym komputerze",
          L"Verificați-vă identitatea pe acest computer",
          L"Bu bilgisayardaki kimliğinizi doğrulayın"}},
        {2050,
     {kAC3TextVerifyToSyncPasswords[0],
      kAC3TextVerifyToSyncPasswords[1],
      kAC3TextVerifyToSyncPasswords[2],
      kAC3TextVerifyToSyncPasswords[3],
      kAC3TextVerifyToSyncPasswords[4],
      kAC3TextVerifyToSyncPasswords[5],
      kAC3TextVerifyToSyncPasswords[6],
      kAC3TextVerifyToSyncPasswords[7],
      kAC3TextVerifyToSyncPasswords[8],
      kAC3TextVerifyToSyncPasswords[9],
      kAC3TextVerifyToSyncPasswords[10]}},
        {2051,
     {kAC3TextActionNeeded[0],
      kAC3TextActionNeeded[1],
      kAC3TextActionNeeded[2],
      kAC3TextActionNeeded[3],
      kAC3TextActionNeeded[4],
      kAC3TextActionNeeded[5],
      kAC3TextActionNeeded[6],
      kAC3TextActionNeeded[7],
      kAC3TextActionNeeded[8],
      kAC3TextActionNeeded[9],
      kAC3TextActionNeeded[10]}},
        {2052,
     {kAC3TextPasswordRequiredForSync[0],
      kAC3TextPasswordRequiredForSync[1],
      kAC3TextPasswordRequiredForSync[2],
      kAC3TextPasswordRequiredForSync[3],
      kAC3TextPasswordRequiredForSync[4],
      kAC3TextPasswordRequiredForSync[5],
      kAC3TextPasswordRequiredForSync[6],
      kAC3TextPasswordRequiredForSync[7],
      kAC3TextPasswordRequiredForSync[8],
      kAC3TextPasswordRequiredForSync[9],
      kAC3TextPasswordRequiredForSync[10]}},
        {2053,
         {L"Enter password", L"Immettere la password", L"Ingresar contraseña",
          L"Saisir le mot de passe", L"Введите пароль", L"Digite a senha", L"Passwort eingeben",
          L"Voer het wachtwoord in", L"Wprowadź hasło", L"Introduceți parola", L"Şifreyi girin"}},
        {2054,
     {kAC3TextEnterMicrosoftAccountPassword[0],
      kAC3TextEnterMicrosoftAccountPassword[1],
      kAC3TextEnterMicrosoftAccountPassword[2],
      kAC3TextEnterMicrosoftAccountPassword[3],
      kAC3TextEnterMicrosoftAccountPassword[4],
      kAC3TextEnterMicrosoftAccountPassword[5],
      kAC3TextEnterMicrosoftAccountPassword[6],
      kAC3TextEnterMicrosoftAccountPassword[7],
      kAC3TextEnterMicrosoftAccountPassword[8],
      kAC3TextEnterMicrosoftAccountPassword[9],
      kAC3TextEnterMicrosoftAccountPassword[10]}},
        {2055,
     {kAC3TextPasswordRequiredForSync[0],
      kAC3TextPasswordRequiredForSync[1],
      kAC3TextPasswordRequiredForSync[2],
      kAC3TextPasswordRequiredForSync[3],
      kAC3TextPasswordRequiredForSync[4],
      kAC3TextPasswordRequiredForSync[5],
      kAC3TextPasswordRequiredForSync[6],
      kAC3TextPasswordRequiredForSync[7],
      kAC3TextPasswordRequiredForSync[8],
      kAC3TextPasswordRequiredForSync[9],
      kAC3TextPasswordRequiredForSync[10]}},
        {2056,
     {kAC3TextStatusOK[0],
      kAC3TextStatusOK[1],
      kAC3TextStatusOK[2],
      kAC3TextStatusOK[3],
      kAC3TextStatusOK[4],
      kAC3TextStatusOK[5],
      kAC3TextStatusOK[6],
      kAC3TextStatusOK[7],
      kAC3TextStatusOK[8],
      kAC3TextStatusOK[9],
      kAC3TextStatusOK[10]}},
        {2057,
         {L"Your Microsoft account is working properly.",
          L"Il tuo account Microsoft funziona correttamente.",
          L"Su cuenta de Microsoft está funcionando correctamente.",
          L"Votre compte Microsoft fonctionne correctement.",
          L"Ваша учетная запись Microsoft работает правильно.",
          L"Sua conta da Microsoft está funcionando corretamente.",
          L"Ihr Microsoft-Konto funktioniert ordnungsgemäß.",
          L"Uw Microsoft-account werkt correct.", L"Twoje konto Microsoft działa poprawnie.",
          L"Contul dvs. Microsoft funcționează corect.", L"Microsoft hesabınız düzgün çalışıyor."}},
        {2097,
     {kAC3TextEnterMicrosoftAccountPassword[0],
      kAC3TextEnterMicrosoftAccountPassword[1],
      kAC3TextEnterMicrosoftAccountPassword[2],
      kAC3TextEnterMicrosoftAccountPassword[3],
      kAC3TextEnterMicrosoftAccountPassword[4],
      kAC3TextEnterMicrosoftAccountPassword[5],
      kAC3TextEnterMicrosoftAccountPassword[6],
      kAC3TextEnterMicrosoftAccountPassword[7],
      kAC3TextEnterMicrosoftAccountPassword[8],
      kAC3TextEnterMicrosoftAccountPassword[9],
      kAC3TextEnterMicrosoftAccountPassword[10]}},
        {2098,
     {kAC3TextAskPermission[0],
      kAC3TextAskPermission[1],
      kAC3TextAskPermission[2],
      kAC3TextAskPermission[3],
      kAC3TextAskPermission[4],
      kAC3TextAskPermission[5],
      kAC3TextAskPermission[6],
      kAC3TextAskPermission[7],
      kAC3TextAskPermission[8],
      kAC3TextAskPermission[9],
      kAC3TextAskPermission[10]}},
        {2099,
         {L"View Microsoft account settings", L"Visualizza le impostazioni dell'account Microsoft",
          L"Ver la configuración de la cuenta de Microsoft",
          L"Afficher les paramètres du compte Microsoft",
          L"Просмотр настроек учетной записи Microsoft", L"Ver configurações da conta Microsoft",
          L"Microsoft-Kontoeinstellungen anzeigen", L"Bekijk de Microsoft-accountinstellingen",
          L"Wyświetl ustawienia konta Microsoft", L"Vedeți setările contului Microsoft",
          L"Microsoft hesap ayarlarını görüntüleyin"}},
        {2100,
         {L"Device software", L"Software del dispositivo", L"Software del dispositivo",
          L"Logiciel du dispositif", L"Программное обеспечение устройства",
          L"Software do dispositivo", L"Gerätesoftware", L"Apparaatsoftware",
          L"Oprogramowanie urządzenia", L"Software-ul dispozitivului", L"Cihaz yazılımı"}},
        {2101,
     {kAC3TextNoActionNeeded[0],
      kAC3TextNoActionNeeded[1],
      kAC3TextNoActionNeeded[2],
      kAC3TextNoActionNeeded[3],
      kAC3TextNoActionNeeded[4],
      kAC3TextNoActionNeeded[5],
      kAC3TextNoActionNeeded[6],
      kAC3TextNoActionNeeded[7],
      kAC3TextNoActionNeeded[8],
      kAC3TextNoActionNeeded[9],
      kAC3TextNoActionNeeded[10]}},
        {2102,
         {L"No devices connected to your PC need additional software to work properly.",
          L"Nessun dispositivo collegato al PC necessita di software aggiuntivo per funzionare correttamente.",
          L"Ningún dispositivo conectado a su PC necesita software adicional para funcionar correctamente.",
          L"Aucun appareil connecté à votre PC n'a besoin de logiciel supplémentaire pour fonctionner correctement.",
          L"Ни одному устройству, подключенному к вашему ПК, для правильной работы не требуется дополнительное программное обеспечение.",
          L"Nenhum dispositivo conectado ao seu PC precisa de software adicional para funcionar corretamente.",
          L"Keine an Ihren PC angeschlossenen Geräte benötigen zusätzliche Software, um ordnungsgemäß zu funktionieren.",
          L"Geen enkel apparaat dat op uw pc is aangesloten, heeft extra software nodig om goed te kunnen werken.",
          L"Żadne urządzenia podłączone do komputera nie wymagają dodatkowego oprogramowania do prawidłowego działania.",
          L"Niciun dispozitiv conectat la computer nu are nevoie de software suplimentar pentru a funcționa corect.",
          L"Bilgisayarınıza bağlı hiçbir cihazın düzgün çalışması için ek yazılıma ihtiyacı yoktur."}},
        {2103,
     {kAC3TextActionNeeded[0],
      kAC3TextActionNeeded[1],
      kAC3TextActionNeeded[2],
      kAC3TextActionNeeded[3],
      kAC3TextActionNeeded[4],
      kAC3TextActionNeeded[5],
      kAC3TextActionNeeded[6],
      kAC3TextActionNeeded[7],
      kAC3TextActionNeeded[8],
      kAC3TextActionNeeded[9],
      kAC3TextActionNeeded[10]}},
        {2104,
     {kAC3TextDeviceSoftwareRequired[0],
      kAC3TextDeviceSoftwareRequired[1],
      kAC3TextDeviceSoftwareRequired[2],
      kAC3TextDeviceSoftwareRequired[3],
      kAC3TextDeviceSoftwareRequired[4],
      kAC3TextDeviceSoftwareRequired[5],
      kAC3TextDeviceSoftwareRequired[6],
      kAC3TextDeviceSoftwareRequired[7],
      kAC3TextDeviceSoftwareRequired[8],
      kAC3TextDeviceSoftwareRequired[9],
      kAC3TextDeviceSoftwareRequired[10]}},
        {2105,
         {L"Finish installing device software",
          L"Completare l'installazione del software del dispositivo",
          L"Finalizar la instalación del software del dispositivo",
          L"Terminer l'installation du logiciel du périphérique",
          L"Завершите установку программного обеспечения устройства.",
          L"Concluir a instalação do software do dispositivo",
          L"Beenden Sie die Installation der Gerätesoftware",
          L"Voltooi het installeren van de apparaatsoftware",
          L"Zakończ instalację oprogramowania urządzenia",
          L"Finalizați instalarea software-ului dispozitivului",
          L"Cihaz yazılımını yüklemeyi tamamlayın"}},
        {2106,
     {kAC3TextDeviceSoftwareRequired[0],
      kAC3TextDeviceSoftwareRequired[1],
      kAC3TextDeviceSoftwareRequired[2],
      kAC3TextDeviceSoftwareRequired[3],
      kAC3TextDeviceSoftwareRequired[4],
      kAC3TextDeviceSoftwareRequired[5],
      kAC3TextDeviceSoftwareRequired[6],
      kAC3TextDeviceSoftwareRequired[7],
      kAC3TextDeviceSoftwareRequired[8],
      kAC3TextDeviceSoftwareRequired[9],
      kAC3TextDeviceSoftwareRequired[10]}},
        {2107,
         {L"Install", L"Installa", L"Instalar", L"Installer", L"Установить", L"Instalar",
          L"Installieren", L"Installeren", L"Zainstaluj", L"Instala", L"Düzenlemek"}},
        {2108,
         {L"Install device software", L"Installare il software del dispositivo",
          L"Instalar el software del dispositivo", L"Installer le logiciel du périphérique",
          L"Установите программное обеспечение устройства.", L"Instalar software do dispositivo",
          L"Gerätesoftware installieren", L"Apparaatsoftware installeren",
          L"Zainstaluj oprogramowanie urządzenia", L"Instalați software-ul dispozitivului",
          L"Cihaz yazılımını yükleyin"}},
        {2200,
         {L"Storage Spaces", L"Spazi di archiviazione", L"Espacios de almacenamiento",
          L"Espaces de stockage", L"Места хранения", L"Espaços de armazenamento", L"Speicherplätze",
          L"Opslagruimten", L"Przestrzenie do przechowywania", L"Spații de depozitare",
          L"Depolama Alanları"}},
        {2201,
         {L"Check Storage Spaces for issues",
          L"Controlla eventuali problemi di Spazi di archiviazione",
          L"Verifique los espacios de almacenamiento para detectar problemas",
          L"Vérifiez les espaces de stockage pour les problèmes",
          L"Проверка дискового пространства на наличие проблем",
          L"Verifique se há problemas nos espaços de armazenamento",
          L"Überprüfen Sie die Speicherplätze auf Probleme",
          L"Controleer opslagruimten op problemen",
          L"Sprawdź miejsca do przechowywania pod kątem problemów",
          L"Verificați Spațiile de stocare pentru probleme",
          L"Sorunlar için Depolama Alanlarını kontrol edin"}},
        {2202,
         {L"There are one or more issues with your storage. Open Storage Spaces to address these issues.",
          L"Sono presenti uno o più problemi con l'archiviazione. Apri Spazi di archiviazione per risolvere questi problemi.",
          L"Hay uno o más problemas con su almacenamiento. Abrir espacios de almacenamiento para abordar estos problemas.",
          L"Il y a un ou plusieurs problèmes avec votre stockage. Ouvrez des espaces de stockage pour résoudre ces problèmes.",
          L"С вашим хранилищем возникла одна или несколько проблем. Открытые места хранения для решения этих проблем.",
          L"Há um ou mais problemas com seu armazenamento. Espaços de armazenamento abertos para resolver esses problemas.",
          L"Es gibt ein oder mehrere Probleme mit Ihrem Speicher. Öffnen Sie Speicherbereiche, um diese Probleme zu beheben.",
          L"Er zijn een of meer problemen met je opslag. Open opslagruimten om deze problemen aan te pakken.",
          L"Wystąpił jeden lub więcej problemów z przechowywaniem. Otwórz miejsca do przechowywania, aby rozwiązać te problemy.",
          L"Există una sau mai multe probleme cu stocarea dvs. Deschideți spații de stocare pentru a rezolva aceste probleme.",
          L"Depolama alanınızla ilgili bir veya daha fazla sorun var. Bu sorunları çözmek için Depolama Alanlarını açın."}},
        {2203,
         {L"Check Storage Spaces for problems",
          L"Controlla eventuali problemi di Spazi di archiviazione",
          L"Verificar espacios de almacenamiento en busca de problemas",
          L"Vérifiez les espaces de stockage pour les problèmes",
          L"Проверка дискового пространства на наличие проблем",
          L"Verifique se há problemas nos espaços de armazenamento",
          L"Überprüfen Sie die Speicherplätze auf Probleme",
          L"Controleer opslagruimten op problemen",
          L"Sprawdź miejsca do przechowywania pod kątem problemów",
          L"Verificați Spațiile de stocare pentru probleme",
          L"Sorunlar için Depolama Alanlarını kontrol edin"}},
        {2204,
         {L"There are one or more problems with your storage. You might need to add or replace one or more drives. Open Storage Spaces to see which drives have problems.",
          L"Ci sono uno o più problemi con la tua archiviazione. Potrebbe essere necessario aggiungere o sostituire una o più unità. Apri Spazi di archiviazione per vedere quali unità hanno problemi.", L"Hay uno o más problemas con su almacenamiento. Es posible que deba agregar o reemplazar una o más unidades. Abra Espacios de almacenamiento para ver qué unidades tienen problemas.", L"Il y a un ou plusieurs problèmes avec votre stockage. Vous devrez peut-être ajouter ou remplacer un ou plusieurs lecteurs. Ouvrez les espaces de stockage pour voir quels lecteurs ont des problèmes.", L"Возникла одна или несколько проблем с вашим хранилищем. Возможно, вам придется добавить или заменить один или несколько дисков. Откройте дисковые пространства, чтобы увидеть, на каких дисках возникли проблемы.", L"Há um ou mais problemas com seu armazenamento. Talvez seja necessário adicionar ou substituir uma ou mais unidades. Abra Espaços de armazenamento para ver quais unidades apresentam problemas.", L"Es liegen ein oder mehrere Probleme mit Ihrem Speicher vor. Möglicherweise müssen Sie ein oder mehrere Laufwerke hinzufügen oder ersetzen. Öffnen Sie „Speicherplätze“, um zu sehen, bei welchen Laufwerken Probleme auftreten.", L"Er zijn een of meer problemen met uw opslag. Mogelijk moet u een of meer schijven toevoegen of vervangen. Open Opslagruimten om te zien welke schijven problemen hebben.", L"Wystąpił jeden lub więcej problemów z przechowywaniem. Może być konieczne dodanie lub wymiana jednego lub większej liczby dysków. Otwórz opcję Miejsca do przechowywania, aby zobaczyć, które dyski mają problemy.",
          L"Există una sau mai multe probleme cu stocarea dvs. Poate fi necesar să adăugați sau să înlocuiți una sau mai multe unități. Deschideți Spații de stocare pentru a vedea ce unități au probleme.",
          L"Depolama alanınızla ilgili bir veya daha fazla sorun var. Bir veya daha fazla sürücüyü eklemeniz veya değiştirmeniz gerekebilir. Hangi sürücülerde sorun olduğunu görmek için Depolama Alanlarını açın."}},
        {2205,
         {L"Open Storage Spaces", L"Apri Spazi di archiviazione",
          L"Espacios de almacenamiento abiertos", L"Espaces de stockage ouverts",
          L"Открытые складские помещения", L"Espaços de armazenamento abertos",
          L"Offene Lagerräume", L"Open opslagruimtes", L"Otwarte przestrzenie do przechowywania",
          L"Spații de stocare deschise", L"Açık Depolama Alanları"}},
        {2206,
         {L"Open Server Manager", L"Apri Server Manager", L"Abrir Administrador del Servidor",
          L"Ouvrir le gestionnaire de serveur", L"Открыть диспетчер серверов",
          L"Abrir Gerenciador de Servidor", L"Öffnen Sie den Server-Manager", L"Open Serverbeheer",
          L"Otwórz Menedżera serwera", L"Deschide Server Manager", L"Sunucu Yöneticisini Aç"}},
        {2300,
         {L"Work Folders", L"Cartelle di lavoro", L"Carpetas de trabajo", L"Dossiers de travail",
          L"Рабочие папки", L"Pastas de Trabalho", L"Arbeitsordner", L"Werkmappen",
          L"Foldery robocze", L"Foldere de lucru", L"Çalışma Klasörleri"}},
        {2301,
     {L"Your Work Folders sign-in info didn't work",
      L"Le credenziali di accesso a Cartelle di lavoro non sono valide",
      L"La información de inicio de sesión de sus Carpetas de Trabajo no funcionó",
      L"Les informations de connexion à vos dossiers de travail n'ont pas fonctionné",
      L"Данные для входа в ваши рабочие папки не работали",
      L"As informações de login das suas pastas de trabalho não funcionaram",
      L"Die Anmeldeinformationen für Ihre Arbeitsordner funktionierten nicht",
      L"De aanmeldingsgegevens voor uw werkmappen werkten niet",
      L"Dane logowania do folderów roboczych nie zadziałały",
      L"Informațiile dvs. de conectare la Folderele de lucru nu au funcționat",
      L"Çalışma Klasörleri oturum açma bilgileriniz işe yaramadı"}},
        {2302,
     {L"Try entering your latest password. Open Work Folders to address this issue.",
      L"Prova a inserire la tua ultima password. Apri Cartelle di lavoro per risolvere questo problema.",
      L"Intente ingresar su última contraseña. Abra Carpetas de trabajo para solucionar este problema.",
      L"Essayez de saisir votre dernier mot de passe. Ouvrez les dossiers de travail pour résoudre ce problème.",
      L"Попробуйте ввести последний пароль. Откройте рабочие папки, чтобы решить эту проблему.",
      L"Tente inserir sua senha mais recente. Abra pastas de trabalho para resolver esse problema.",
      L"Versuchen Sie, Ihr aktuelles Passwort einzugeben. Öffnen Sie Arbeitsordner, um dieses Problem zu beheben.",
      L"Probeer uw nieuwste wachtwoord in te voeren. Open Werkmappen om dit probleem op te lossen.",
      L"Spróbuj wpisać swoje najnowsze hasło. Otwórz foldery robocze, aby rozwiązać ten problem.",
      L"Încercați să introduceți cea mai recentă parolă. Deschideți Folderele de lucru pentru a rezolva această problemă.",
      L"En son şifrenizi girmeyi deneyin. Bu sorunu çözmek için Çalışma Klasörlerini açın."}},
        {2303,
         {L"Your Work Folders is out of drive space",
          L"Le cartelle di lavoro hanno esaurito lo spazio su disco",
          L"Sus Carpetas de Trabajo no tienen espacio en el disco",
          L"Vos dossiers de travail manquent d'espace disque",
          L"В ваших рабочих папках недостаточно места на диске",
          L"Suas pastas de trabalho estão sem espaço em disco",
          L"In Ihren Arbeitsordnern ist nicht mehr genügend Speicherplatz vorhanden",
          L"Er is onvoldoende schijfruimte in uw werkmappen",
          L"W folderach roboczych zabrakło miejsca na dysku",
          L"Dosarele dvs. de lucru nu mai are spațiu pe unitate",
          L"Çalışma Klasörlerinizde sürücü alanı yetersiz"}},
        {2304,
     {L"Work Folders is no longer syncing your files because it's out of drive space.  Open Work Folders for more information.",
      L"Cartelle di lavoro non può più sincronizzare i file perché lo spazio disponibile è esaurito. Apri Cartelle di lavoro per ulteriori informazioni.",
      L"Carpetas de trabajo ya no sincroniza sus archivos porque no tiene espacio en el disco.  Abra Carpetas de trabajo para obtener más información.",
      L"Dossiers de travail ne synchronise plus vos fichiers car il manque d'espace disque.  Ouvrez les dossiers de travail pour plus d'informations.",
      L"Рабочие папки больше не синхронизируют ваши файлы, поскольку на диске недостаточно места.  Откройте рабочие папки для получения дополнительной информации.",
      L"As Pastas de Trabalho não estão mais sincronizando seus arquivos porque estão sem espaço na unidade.  Abra Pastas de Trabalho para obter mais informações.",
      L"Arbeitsordner synchronisiert Ihre Dateien nicht mehr, da nicht mehr genügend Speicherplatz vorhanden ist.  Weitere Informationen finden Sie in den Arbeitsordnern.",
      L"Werkmappen synchroniseert uw bestanden niet meer omdat er onvoldoende schijfruimte is.  Open Werkmappen voor meer informatie.",
      L"Foldery robocze nie synchronizują już plików, ponieważ zabrakło miejsca na dysku.  Otwórz foldery robocze, aby uzyskać więcej informacji.",
      L"Foldere de lucru nu mai sincronizează fișierele dvs. deoarece nu mai are spațiu pe unitate.  Deschideți Foldere de lucru pentru mai multe informații.",
      L"Çalışma Klasörleri, sürücü alanı yetersiz olduğundan artık dosyalarınızı senkronize etmiyor.  Daha fazla bilgi için Çalışma Klasörlerini açın."}},
        {2305,
     {L"You're out of space on the Work Folders server.",
      L"Hai esaurito lo spazio sul server Cartelle di lavoro.",
      L"Se ha quedado sin espacio en el servidor de Carpetas de trabajo.",
      L"Vous manquez d'espace sur le serveur Dossiers de travail.",
      L"Недостаточно места на сервере рабочих папок.",
      L"Você está sem espaço no servidor de Pastas de Trabalho.",
      L"Auf dem Arbeitsordner-Server ist nicht mehr genügend Speicherplatz vorhanden.",
      L"Er is geen ruimte meer op de Work Folders-server.",
      L"Brakuje Ci miejsca na serwerze Work Folders.",
      L"Nu aveți spațiu pe serverul Foldere de lucru.",
      L"Çalışma Klasörleri sunucusunda yeriniz kalmadı."}},
        {2306,
     {L"To fix this problem, remove some files from Work Folders or ask your organization for more space. Open Work Folders for more information.",
      L"Per risolvere questo problema, rimuovere alcuni file dalle cartelle di lavoro o chiedere più spazio alla propria organizzazione. Apri Cartelle di lavoro per ulteriori informazioni.",
      L"Para solucionar este problema, elimine algunos archivos de las Carpetas de trabajo o solicite más espacio a su organización. Abra Carpetas de trabajo para obtener más información.",
      L"Pour résoudre ce problème, supprimez certains fichiers des dossiers de travail ou demandez plus d'espace à votre organisation. Ouvrez les dossiers de travail pour plus d'informations.",
      L"Чтобы решить эту проблему, удалите некоторые файлы из рабочих папок или попросите в своей организации больше места. Откройте рабочие папки для получения дополнительной информации.",
      L"Para corrigir esse problema, remova alguns arquivos das Pastas de Trabalho ou peça mais espaço à sua organização. Abra Pastas de Trabalho para obter mais informações.",
      L"Um dieses Problem zu beheben, entfernen Sie einige Dateien aus Arbeitsordnern oder bitten Sie Ihre Organisation um mehr Speicherplatz. Weitere Informationen finden Sie in den Arbeitsordnern.",
      L"Om dit probleem op te lossen, verwijdert u enkele bestanden uit werkmappen of vraagt u uw organisatie om meer ruimte. Open Werkmappen voor meer informatie.",
      L"Aby rozwiązać ten problem, usuń niektóre pliki z folderów roboczych lub poproś swoją organizację o więcej miejsca. Otwórz foldery robocze, aby uzyskać więcej informacji.",
      L"Pentru a remedia această problemă, eliminați unele fișiere din Folderele de lucru sau solicitați organizației dvs. mai mult spațiu. Deschideți Foldere de lucru pentru mai multe informații.",
      L"Bu sorunu çözmek için Çalışma Klasörlerinden bazı dosyaları kaldırın veya kuruluşunuzdan daha fazla alan isteyin. Daha fazla bilgi için Çalışma Klasörlerini açın."}},
        {2307,
     {L"Some of your files are too big to sync with Work Folders.",
      L"Alcuni file sono troppo grandi per essere sincronizzati con Cartelle di lavoro.",
      L"Algunos de sus archivos son demasiado grandes para sincronizarlos con las carpetas de trabajo.",
      L"Certains de vos fichiers sont trop volumineux pour être synchronisés avec les dossiers de travail.",
      L"Некоторые из ваших файлов слишком велики для синхронизации с рабочими папками.",
      L"Alguns de seus arquivos são grandes demais para serem sincronizados com Pastas de Trabalho.",
      L"Einige Ihrer Dateien sind zu groß, um sie mit Arbeitsordnern zu synchronisieren.",
      L"Sommige van uw bestanden zijn te groot om te synchroniseren met werkmappen.",
      L"Niektóre z Twoich plików są zbyt duże, aby można je było zsynchronizować z folderami roboczymi.",
      L"Unele dintre fișierele dvs. sunt prea mari pentru a fi sincronizate cu Folderele de lucru.",
      L"Dosyalarınızdan bazıları Çalışma Klasörleri ile senkronize edilemeyecek kadar büyük."}},
        {2308,
     {kAC3TextRemoveWorkFolderFiles[0],
      kAC3TextRemoveWorkFolderFiles[1],
      kAC3TextRemoveWorkFolderFiles[2],
      kAC3TextRemoveWorkFolderFiles[3],
      kAC3TextRemoveWorkFolderFiles[4],
      kAC3TextRemoveWorkFolderFiles[5],
      kAC3TextRemoveWorkFolderFiles[6],
      kAC3TextRemoveWorkFolderFiles[7],
      kAC3TextRemoveWorkFolderFiles[8],
      kAC3TextRemoveWorkFolderFiles[9],
      kAC3TextRemoveWorkFolderFiles[10]}},
        {2309,
         {L"Some types of files aren't allowed in your Work Folders and will not be synced.",
          L"Alcuni tipi di file non sono consentiti nelle cartelle di lavoro e non verranno sincronizzati.",
          L"Algunos tipos de archivos no están permitidos en sus Carpetas de Trabajo y no se sincronizarán.",
          L"Certains types de fichiers ne sont pas autorisés dans vos dossiers de travail et ne seront pas synchronisés.",
          L"Некоторые типы файлов не допускаются в ваши рабочие папки и не будут синхронизироваться.",
          L"Alguns tipos de arquivos não são permitidos em suas pastas de trabalho e não serão sincronizados.",
          L"Einige Dateitypen sind in Ihren Arbeitsordnern nicht zulässig und werden nicht synchronisiert.",
          L"Sommige bestandstypen zijn niet toegestaan in uw werkmappen en worden niet gesynchroniseerd.",
          L"Niektóre typy plików nie są dozwolone w folderach roboczych i nie będą synchronizowane.",
          L"Unele tipuri de fișiere nu sunt permise în folderele de lucru și nu vor fi sincronizate.",
          L"Çalışma Klasörlerinizde bazı dosya türlerine izin verilmez ve senkronize edilmeyecektir."}},
        {2310,
     {kAC3TextRemoveWorkFolderFiles[0],
      kAC3TextRemoveWorkFolderFiles[1],
      kAC3TextRemoveWorkFolderFiles[2],
      kAC3TextRemoveWorkFolderFiles[3],
      kAC3TextRemoveWorkFolderFiles[4],
      kAC3TextRemoveWorkFolderFiles[5],
      kAC3TextRemoveWorkFolderFiles[6],
      kAC3TextRemoveWorkFolderFiles[7],
      kAC3TextRemoveWorkFolderFiles[8],
      kAC3TextRemoveWorkFolderFiles[9],
      kAC3TextRemoveWorkFolderFiles[10]}},
        {2311,
     {L"%2 can't connect to your organization's Work Folders server.",
      L"%2 non riesce a connettersi al server Cartelle di lavoro della tua organizzazione.",
      L"%2no puede conectarse al servidor de Carpetas de trabajo de su organización.",
      L"%2ne parvient pas à se connecter au serveur de dossiers de travail de votre organisation.",
      L"%2не может подключиться к серверу рабочих папок вашей организации.",
      L"%2não pode se conectar ao servidor de pastas de trabalho da sua organização.",
      L"%2kann keine Verbindung zum Arbeitsordnerserver Ihrer Organisation herstellen.",
      L"%2kan geen verbinding maken met de werkmappenserver van uw organisatie.",
      L"%2nie może połączyć się z serwerem folderów roboczych w Twojej organizacji.",
      L"%2nu se poate conecta la serverul Foldere de lucru al organizației dvs.",
      L"%2kuruluşunuzun Çalışma Klasörleri sunucusuna bağlanamıyor."}},
        {2312,
         {L"Open Work Folders", L"Apri Cartelle di lavoro", L"Abrir Carpetas de Trabajo",
          L"Ouvrir des dossiers de travail", L"Открытие рабочих папок", L"Abrir pastas de trabalho",
          L"Arbeitsordner öffnen", L"Werkmappen openen", L"Otwórz foldery robocze",
          L"Deschide folderele de lucru", L"Çalışma Klasörlerini Açma"}},
        {2313,
     {kAC3TextSecondInsertion,
      kAC3TextSecondInsertion,
      kAC3TextSecondInsertion,
      kAC3TextSecondInsertion,
      kAC3TextSecondInsertion,
      kAC3TextSecondInsertion,
      kAC3TextSecondInsertion,
      kAC3TextSecondInsertion,
      kAC3TextSecondInsertion,
      kAC3TextSecondInsertion,
      kAC3TextSecondInsertion}},
        {2314,
     {kAC3TextCheckWorkFolders[0],
      kAC3TextCheckWorkFolders[1],
      kAC3TextCheckWorkFolders[2],
      kAC3TextCheckWorkFolders[3],
      kAC3TextCheckWorkFolders[4],
      kAC3TextCheckWorkFolders[5],
      kAC3TextCheckWorkFolders[6],
      kAC3TextCheckWorkFolders[7],
      kAC3TextCheckWorkFolders[8],
      kAC3TextCheckWorkFolders[9],
      kAC3TextCheckWorkFolders[10]}},
        {2315,
     {L"Your PC doesn't comply with your organization's security policies. Open Work Folders to learn more.",
      L"Il tuo PC non è conforme ai criteri di sicurezza della tua organizzazione. Apri Cartelle di lavoro per saperne di più.",
      L"Su PC no cumple con las políticas de seguridad de su organización. Abra Carpetas de trabajo para obtener más información.",
      L"Votre PC n'est pas conforme aux politiques de sécurité de votre organisation. Ouvrez les dossiers de travail pour en savoir plus.",
      L"Ваш компьютер не соответствует политике безопасности вашей организации. Откройте рабочие папки, чтобы узнать больше.",
      L"Seu PC não está em conformidade com as políticas de segurança da sua organização. Abra Pastas de Trabalho para saber mais.",
      L"Ihr PC entspricht nicht den Sicherheitsrichtlinien Ihres Unternehmens. Öffnen Sie Arbeitsordner, um mehr zu erfahren.",
      L"Uw pc voldoet niet aan het beveiligingsbeleid van uw organisatie. Open Werkmappen voor meer informatie.",
      L"Twój komputer nie jest zgodny z polityką bezpieczeństwa Twojej organizacji. Otwórz foldery robocze, aby dowiedzieć się więcej.",
      L"PC-ul dvs. nu respectă politicile de securitate ale organizației dvs. Deschide Folderele de lucru pentru a afla mai multe.",
      L"Bilgisayarınız kuruluşunuzun güvenlik politikalarına uymuyor. Daha fazla bilgi edinmek için Çalışma Klasörlerini açın."}},
        {2316,
     {L"Work Folders deleted",
      L"Cartelle di lavoro eliminate",
      L"Carpetas de Trabajo eliminadas",
      L"Dossiers de travail supprimés",
      L"Рабочие папки удалены",
      L"Pastas de trabalho excluídas",
      L"Arbeitsordner gelöscht",
      L"Werkmappen verwijderd",
      L"Usunięto foldery robocze",
      L"Folderele de lucru au fost șterse",
      L"Çalışma Klasörleri silindi"}},
        {2317,
         {L"Your organization remotely deleted your Work Folders on this PC.",
          L"La tua organizzazione ha eliminato da remoto le tue cartelle di lavoro su questo PC.",
          L"Su organización eliminó de forma remota sus carpetas de trabajo en esta PC.",
          L"Votre organisation a supprimé à distance vos dossiers de travail sur ce PC.",
          L"Ваша организация удаленно удалила ваши рабочие папки на этом ПК.",
          L"Sua organização excluiu remotamente suas pastas de trabalho neste PC.",
          L"Ihre Organisation hat Ihre Arbeitsordner auf diesem PC per Fernzugriff gelöscht.",
          L"Uw organisatie heeft uw werkmappen op afstand op deze pc verwijderd.",
          L"Twoja organizacja zdalnie usunęła Twoje foldery robocze na tym komputerze.",
          L"Organizația dvs. v-a șters de la distanță folderele de lucru de pe acest computer.",
          L"Kuruluşunuz bu bilgisayardaki Çalışma Klasörlerinizi uzaktan sildi."}},
        {2318,
     {kAC3TextCheckWorkFolders[0],
      kAC3TextCheckWorkFolders[1],
      kAC3TextCheckWorkFolders[2],
      kAC3TextCheckWorkFolders[3],
      kAC3TextCheckWorkFolders[4],
      kAC3TextCheckWorkFolders[5],
      kAC3TextCheckWorkFolders[6],
      kAC3TextCheckWorkFolders[7],
      kAC3TextCheckWorkFolders[8],
      kAC3TextCheckWorkFolders[9],
      kAC3TextCheckWorkFolders[10]}},
        {2319,
     {L"Your PC doesn't comply with your organization's security policies. Open Work Folders to address these issues.",
      L"Il tuo PC non è conforme alle politiche di sicurezza della tua organizzazione. Apri Cartelle di lavoro per risolvere questi problemi.",
      L"Su PC no cumple con las políticas de seguridad de su organización. Abra Carpetas de trabajo para abordar estos problemas.",
      L"Votre PC n'est pas conforme aux politiques de sécurité de votre organisation. Ouvrez les dossiers de travail pour résoudre ces problèmes.",
      L"Ваш компьютер не соответствует политике безопасности вашей организации. Откройте рабочие папки, чтобы решить эти проблемы.",
      L"Seu PC não está em conformidade com as políticas de segurança da sua organização. Abra pastas de trabalho para resolver esses problemas.",
      L"Ihr PC entspricht nicht den Sicherheitsrichtlinien Ihres Unternehmens. Öffnen Sie Arbeitsordner, um diese Probleme zu beheben.",
      L"Uw pc voldoet niet aan het beveiligingsbeleid van uw organisatie. Open werkmappen om deze problemen op te lossen.",
      L"Twój komputer nie jest zgodny z polityką bezpieczeństwa Twojej organizacji. Otwórz foldery robocze, aby rozwiązać te problemy.",
      L"PC-ul dvs. nu respectă politicile de securitate ale organizației dvs. Deschideți Folderele de lucru pentru a rezolva aceste probleme.",
      L"Bilgisayarınız kuruluşunuzun güvenlik politikalarına uymuyor. Bu sorunları çözmek için Çalışma Klasörlerini açın."}},
        {2320,
     {kAC3TextCheckWorkFolders[0],
      kAC3TextCheckWorkFolders[1],
      kAC3TextCheckWorkFolders[2],
      kAC3TextCheckWorkFolders[3],
      kAC3TextCheckWorkFolders[4],
      kAC3TextCheckWorkFolders[5],
      kAC3TextCheckWorkFolders[6],
      kAC3TextCheckWorkFolders[7],
      kAC3TextCheckWorkFolders[8],
      kAC3TextCheckWorkFolders[9],
      kAC3TextCheckWorkFolders[10]}},
        {2321,
     {L"Open Work Folders to address these issues.",
      L"Aprire Cartelle di lavoro per risolvere questi problemi.",
      L"Abrir carpetas de trabajo para abordar estos problemas.",
      L"Ouvrez les dossiers de travail pour résoudre ces problèmes.",
      L"Откройте рабочие папки для решения этих проблем.",
      L"Abra Pastas de Trabalho para resolver esses problemas.",
      L"Öffnen Sie Arbeitsordner, um diese Probleme zu beheben.",
      L"Open werkmappen om deze problemen aan te pakken.",
      L"Otwórz foldery robocze, aby rozwiązać te problemy.",
      L"Deschideți Folderele de lucru pentru a rezolva aceste probleme.",
      L"Bu sorunları çözmek için Çalışma Klasörlerini açın."}},
};
static const LocalizedText kMenus[] = {
    {3001,
     {kAC3SharedText[0].open,
      kAC3SharedText[1].open,
      kAC3SharedText[2].open,
      kAC3SharedText[3].open,
      kAC3SharedText[4].open,
      kAC3SharedText[5].open,
      kAC3SharedText[6].open,
      kAC3SharedText[7].open,
      kAC3SharedText[8].open,
      kAC3SharedText[9].open,
      kAC3SharedText[10].open}},
    {3002,
     {L"&Troubleshoot a problem", L"&Risolvi un problema", L"&Solucionar un problema",
      L"&Résoudre un problème", L"&Устранение неполадок", L"&Resolver um problema",
      L"&Problembehandlung", L"&Een probleem oplossen", L"&Rozwiąż problem",
      L"&Depanează o problemă", L"&Sorun gider"}},
    {3003,
     {L"Open &Windows Update", L"Apri &Windows Update", L"Abrir &Windows Update",
      L"Ouvrir &Windows Update", L"Открыть Центр &обновления Windows", L"Abrir o &Windows Update",
      L"&Windows Update öffnen", L"&Windows Update openen", L"Otwórz usługę &Windows Update",
      L"Deschide &Windows Update", L"&Windows Update’i aç"}},
};
static const LocalizedText kMessages[] = {
    {268435505,
     {L"Response Time\r\n", L"Tempo di risposta\r\n", L"Tiempo de respuesta\r\n",
      L"Temps de réponse\r\n", L"Время отклика\r\n", L"Tempo de Resposta\r\n", L"Reaktionszeit\r\n",
      L"Reactietijd\r\n", L"Czas odpowiedzi\r\n", L"Timp de răspuns\r\n", L"Tepki Süresi\r\n"}},
    {805306368,
     {L"Info\r\n", L"Informazioni\r\n", L"Información\r\n", L"Infos\r\n", L"Информация\r\n",
      L"Informações\r\n", L"Info\r\n", L"Info\r\n", L"Informacje\r\n", L"Informații\r\n",
      L"Bilgi\r\n"}},
    {805306369,
     {L"Start\r\n",
      L"Avvia\r\n",
      L"Iniciar\r\n",
      L"Démarrer\r\n",
      L"Запуск\r\n",
      L"Iniciar\r\n",
      L"Starten\r\n",
      L"Starten\r\n",
      L"Uruchom\r\n",
      L"Pornire\r\n",
      L"Başlat\r\n"}},
    {805306370,
     {L"Stop\r\n",
      L"Arresta\r\n",
      L"Detener\r\n",
      L"Arrêter\r\n",
      L"Остановка\r\n",
      L"Parar\r\n",
      L"Beenden\r\n",
      L"Stoppen\r\n",
      L"Zatrzymaj\r\n",
      L"Oprire\r\n",
      L"Durdur\r\n"}},
    {1342177282,
     {L"Error\r\n", L"Errore\r\n", L"Error\r\n", L"Erreur\r\n", L"Ошибка\r\n", L"Erro\r\n",
      L"Fehler\r\n", L"Fout\r\n", L"Błąd\r\n", L"Eroare\r\n", L"Hata\r\n"}},
    {1342177283,
     {L"Warning\r\n", L"Avviso\r\n", L"Advertencia\r\n", L"Avertissement\r\n",
      L"Предупреждение\r\n", L"Aviso\r\n", L"Warnung\r\n", L"Waarschuwing\r\n", L"Ostrzeżenie\r\n",
      L"Avertisment\r\n", L"Uyarı\r\n"}},
    {1342177284,
     {L"Information\r\n", L"Informazioni\r\n", L"Información\r\n", L"Informations\r\n",
      L"Информация\r\n", L"Informação\r\n", L"Informationen\r\n", L"Informatie\r\n",
      L"Informacje\r\n", L"Informații\r\n", L"Bilgi\r\n"}},
    {1342177285,
     {L"Verbose\r\n",
      L"Dettagliato\r\n",
      L"Detallado\r\n",
      L"Détaillé\r\n",
      L"Подробно\r\n",
      L"Detalhado\r\n",
      L"Ausführlich\r\n",
      L"Uitgebreid\r\n",
      L"Szczegółowe\r\n",
      L"Detaliat\r\n",
      L"Ayrıntılı\r\n"}},
    {2415919105,
     {kAC3TextHealthCenterProviderName,
      kAC3TextHealthCenterProviderName,
      kAC3TextHealthCenterProviderName,
      kAC3TextHealthCenterProviderName,
      kAC3TextHealthCenterProviderName,
      kAC3TextHealthCenterProviderName,
      kAC3TextHealthCenterProviderName,
      kAC3TextHealthCenterProviderName,
      kAC3TextHealthCenterProviderName,
      kAC3TextHealthCenterProviderName,
      kAC3TextHealthCenterProviderName}},
    {2952790017,
     {L"The check provider %1 has been disabled.  HRESULT=%2.\r\n",
      L"Il provider di controllo %1 è stato disabilitato. HRESULT= %2.\r\n",
      L"Se ha deshabilitado el proveedor de comprobaciones %1. HRESULT= %2.\r\n",
      L"Le fournisseur de vérifications %1 a été désactivé. HRESULT= %2.\r\n",
      L"Поставщик проверок %1 отключён. HRESULT= %2.\r\n",
      L"O fornecedor de verificações %1 foi desativado. HRESULT= %2.\r\n",
      L"Der Prüfanbieter %1 wurde deaktiviert. HRESULT= %2.\r\n",
      L"De controleprovider %1 is uitgeschakeld. HRESULT= %2.\r\n",
      L"Dostawca testów %1 został wyłączony. HRESULT= %2.\r\n",
      L"Furnizorul de verificări %1 a fost dezactivat. HRESULT= %2.\r\n",
      L"Denetim sağlayıcısı %1 devre dışı bırakıldı. HRESULT= %2.\r\n"}},
    {2952790018,
     {L"Icon message received: %1.\r\n",
      L"Messaggio icona ricevuto: %1.\r\n",
      L"Mensaje de icono recibido: %1.\r\n",
      L"Message d'icône reçu : %1.\r\n",
      L"Получено пиктограммное сообщение: %1.\r\n",
      L"Mensagem de ícone recebida: %1.\r\n",
      L"Symbolnachricht empfangen: %1.\r\n",
      L"Pictogrambericht ontvangen: %1.\r\n",
      L"Odebrano wiadomość zawierającą ikonę: %1.\r\n",
      L"Mesajul pictogramă primit: %1.\r\n",
      L"Alınan simge mesajı: %1.\r\n"}},
    {2952790019,
     {L"Notification already exists: %1.\r\n",
      L"La notifica esiste già: %1.\r\n",
      L"La notificación ya existe: %1.\r\n",
      L"Une notification existe déjà : %1.\r\n",
      L"Уведомление уже существует: %1.\r\n",
      L"Notificação já existe: %1.\r\n",
      L"Benachrichtigung existiert bereits: %1.\r\n",
      L"Melding bestaat al: %1.\r\n",
      L"Powiadomienie już istnieje: %1.\r\n",
      L"Notificarea există deja: %1.\r\n",
      L"Bildirim zaten mevcut: %1.\r\n"}},
    {2952790020,
     {L"An event specifying unknown check %1 (version %2) was found in the channel %3\r\n",
      L"Nel canale %3 è stato rilevato un evento che specifica il controllo sconosciuto %1 (versione %2).\r\n",
      L"Se ha encontrado en el canal %3 un evento que especifica la comprobación desconocida %1 (versión %2).\r\n",
      L"Un événement indiquant la vérification inconnue %1 (version %2) a été trouvé dans le canal %3.\r\n",
      L"В канале %3 обнаружено событие с неизвестной проверкой %1 (версия %2).\r\n",
      L"Foi encontrado no canal %3 um evento que indica a verificação desconhecida %1 (versão %2).\r\n",
      L"Im Kanal %3 wurde ein Ereignis mit der unbekannten Prüfung %1 (Version %2) gefunden.\r\n",
      L"In kanaal %3 is een gebeurtenis gevonden die de onbekende controle %1 (versie %2) aangeeft.\r\n",
      L"W kanale %3 znaleziono zdarzenie wskazujące nieznany test %1 (wersja %2).\r\n",
      L"În canalul %3 a fost găsit un eveniment care indică verificarea necunoscută %1 (versiunea %2).\r\n",
      L"%3 kanalında bilinmeyen %1 denetimini (sürüm %2) belirten bir olay bulundu.\r\n"}},
    {2952790021,
     {L"An event specifying unknown state %1 for check with canonical name %2 was found\r\n",
      L"È stato rilevato un evento che specifica lo stato sconosciuto %1 per il controllo con nome canonico %2.\r\n",
      L"Se ha encontrado un evento que especifica el estado desconocido %1 para la comprobación con nombre canónico %2.\r\n",
      L"Un événement indiquant l’état inconnu %1 pour la vérification de nom canonique %2 a été trouvé.\r\n",
      L"Обнаружено событие с неизвестным состоянием %1 для проверки с каноническим именем %2.\r\n",
      L"Foi encontrado um evento que indica o estado desconhecido %1 para a verificação com o nome canónico %2.\r\n",
      L"Es wurde ein Ereignis mit dem unbekannten Status %1 für die Prüfung mit dem kanonischen Namen %2 gefunden.\r\n",
      L"Er is een gebeurtenis gevonden die de onbekende status %1 aangeeft voor de controle met de canonieke naam %2.\r\n",
      L"Znaleziono zdarzenie wskazujące nieznany stan %1 dla testu o nazwie kanonicznej %2.\r\n",
      L"A fost găsit un eveniment care indică starea necunoscută %1 pentru verificarea cu numele canonic %2.\r\n",
      L"Kurallı adı %2 olan denetim için bilinmeyen %1 durumunu belirten bir olay bulundu.\r\n"}},
    {2952790022,
     {L"Failed to set state (%1) for check with canonical name %2: HRESULT = %3.\r\n",
      L"Impossibile impostare lo stato (%1) per il controllo con nome canonico %2: HRESULT = %3.\r\n",
      L"No se pudo establecer el estado (%1) para la verificación con el nombre canónico %2: HRESULT = %3.\r\n",
      L"Échec de la définition de l'état (%1) pour la vérification avec le nom canonique %2: HRESULT = %3.\r\n",
      L"Не удалось установить состояние (%1) для проверки с каноническим именем %2: HRESULT = %3.\r\n",
      L"Falha ao configurar o estado (%1) para verificação com nome canônico %2: HRESULT = %3.\r\n",
      L"Der Status (%1) für die Prüfung mit dem kanonischen Namen %2 konnte nicht festgelegt werden: HRESULT = %3.\r\n",
      L"Kan status (%1) niet instellen voor controle met canonieke naam %2: HRESULT = %3.\r\n",
      L"Nie udało się ustawić stanu (%1) do sprawdzenia z nazwą kanoniczną %2: HRESULT = %3.\r\n",
      L"Nu s-a putut seta starea (%1) pentru verificarea cu numele canonic %2: HRESULT = %3.\r\n",
      L"%2 kanonik adıyla kontrol için durum (%1) ayarlanamadı: HRESULT = %3.\r\n"}},
    {2952790023,
     {L"Worker thread failure during initialization: HRESULT=%1.\r\n",
      L"Errore del thread di lavoro durante l'inizializzazione: HRESULT= %1.\r\n",
      L"Fallo del subproceso de trabajo durante la inicialización: HRESULT= %1.\r\n",
      L"Échec du thread de travail lors de l'initialisation : HRESULT= %1.\r\n",
      L"Сбой рабочего потока во время инициализации: HRESULT= %1.\r\n",
      L"Falha no encadeamento de trabalho durante a inicialização: HRESULT= %1.\r\n",
      L"Worker-Thread-Fehler während der Initialisierung: HRESULT= %1.\r\n",
      L"Workerthreadfout tijdens initialisatie: HRESULT= %1.\r\n",
      L"Awaria wątku roboczego podczas inicjalizacji: HRESULT= %1.\r\n",
      L"Eșec firul de lucru în timpul inițializării: HRESULT= %1.\r\n",
      L"Başlatma sırasında çalışan iş parçacığı hatası: HRESULT= %1.\r\n"}},
    {2952790024,
     {L"Failed to set icon state when adding new notification: HRESULT=%1.\r\n",
      L"Impossibile impostare lo stato dell'icona quando si aggiunge una nuova notifica: HRESULT= %1.\r\n",
      L"No se pudo establecer el estado del icono al agregar una nueva notificación: HRESULT= %1.\r\n",
      L"Échec de la définition de l'état de l'icône lors de l'ajout d'une nouvelle notification : HRESULT= %1.\r\n",
      L"Не удалось установить состояние значка при добавлении нового уведомления: HRESULT= %1.\r\n",
      L"Falha ao definir o estado do ícone ao adicionar nova notificação: HRESULT= %1.\r\n",
      L"Beim Hinzufügen einer neuen Benachrichtigung konnte der Symbolstatus nicht festgelegt werden: HRESULT= %1.\r\n",
      L"Kan de pictogramstatus niet instellen bij het toevoegen van een nieuwe melding: HRESULT= %1.\r\n",
      L"Nie udało się ustawić stanu ikony podczas dodawania nowego powiadomienia: HRESULT= %1.\r\n",
      L"Nu s-a putut seta starea pictogramei la adăugarea unei noi notificări: HRESULT= %1.\r\n",
      L"Yeni bildirim eklenirken simge durumu ayarlanamadı: HRESULT= %1.\r\n"}},
    {2952790025,
     {L"Icon processing of new notification failed: HRESULT=%1.\r\n",
      L"Elaborazione dell'icona della nuova notifica non riuscita: HRESULT= %1.\r\n",
      L"Falló el procesamiento del icono de nueva notificación: HRESULT= %1.\r\n",
      L"Le traitement de l'icône d'une nouvelle notification a échoué : HRESULT= %1.\r\n",
      L"Не удалось обработать значок нового уведомления: HRESULT= %1.\r\n",
      L"Falha no processamento do ícone da nova notificação: HRESULT= %1.\r\n",
      L"Symbolverarbeitung der neuen Benachrichtigung fehlgeschlagen: HRESULT= %1.\r\n",
      L"Pictogramverwerking van nieuwe melding mislukt: HRESULT= %1.\r\n",
      L"Przetwarzanie ikony nowego powiadomienia nie powiodło się: HRESULT= %1.\r\n",
      L"Procesarea pictogramei noii notificări a eșuat: HRESULT= %1.\r\n",
      L"Yeni bildirimin simge işlenmesi başarısız oldu: HRESULT= %1.\r\n"}},
    {2952790026,
     {L"Icon processing of notification removal failed: HRESULT=%1.\r\n",
      L"L'elaborazione dell'icona per la rimozione della notifica non è riuscita: HRESULT= %1.\r\n",
      L"Falló el procesamiento del icono de eliminación de notificación: HRESULT= %1.\r\n",
      L"Le traitement de l'icône de suppression de notification a échoué : HRESULT= %1.\r\n",
      L"Не удалось обработать значок удаления уведомления: HRESULT= %1.\r\n",
      L"Falha no processamento do ícone de remoção de notificação: HRESULT= %1.\r\n",
      L"Die Symbolverarbeitung zum Entfernen der Benachrichtigung ist fehlgeschlagen: HRESULT= %1.\r\n",
      L"Pictogramverwerking van verwijdering van meldingen mislukt: HRESULT= %1.\r\n",
      L"Przetwarzanie ikony usunięcia powiadomienia nie powiodło się: HRESULT= %1.\r\n",
      L"Procesarea pictogramei pentru eliminarea notificărilor a eșuat: HRESULT= %1.\r\n",
      L"Bildirim kaldırmanın simge işlemesi başarısız oldu: HRESULT= %1.\r\n"}},
    {2952790027,
     {L"Cache read for check provider %1: HRESULT=%2.\r\n",
      L"Lettura della cache per il provider di controllo %1: HRESULT= %2.\r\n",
      L"Lectura de caché para el proveedor de cheques %1: HRESULT= %2.\r\n",
      L"Lecture du cache pour le fournisseur de contrôle %1: HRESULT= %2.\r\n",
      L"Чтение кэша для провайдера проверок %1: HRESULT= %2.\r\n",
      L"Leitura de cache para provedor de verificação %1: HRESULT= %2.\r\n",
      L"Cache-Lesevorgang für Prüfanbieter %1: HRESULT= %2.\r\n",
      L"Cache lezen voor cheque-aanbieder %1: HRESULT= %2.\r\n",
      L"Odczyt pamięci podręcznej dla dostawcy czeków %1: HRESULT= %2.\r\n",
      L"Citire cache pentru furnizorul de verificare %1: HRESULT= %2.\r\n",
      L"Çek sağlayıcısı %1 için önbellek okundu: HRESULT= %2.\r\n"}},
    {2952790028,
     {L"Cache written for check provider %1: HRESULT=%2.\r\n",
      L"Scrittura della cache per il provider di controllo %1: HRESULT= %2.\r\n",
      L"Caché escrita para el proveedor de cheques %1: HRESULT= %2.\r\n",
      L"Cache écrit pour le fournisseur de chèque %1: HRESULT= %2.\r\n",
      L"Кэш записан для провайдера проверок %1: HRESULT= %2.\r\n",
      L"Cache gravado para provedor de cheques %1: HRESULT= %2.\r\n",
      L"Cache für Prüfanbieter %1 geschrieben: HRESULT= %2.\r\n",
      L"Cache geschreven voor cheque-aanbieder %1: HRESULT= %2.\r\n",
      L"Pamięć podręczna zapisana dla dostawcy czeków %1: HRESULT= %2.\r\n",
      L"Cache-ul scris pentru furnizorul de verificare %1: HRESULT= %2.\r\n",
      L"Çek sağlayıcısı %1 için yazılmış önbellek: HRESULT= %2.\r\n"}},
    {2952790029,
     {L"Failed to process new crimson event from channel %1: HRESULT=%2.\r\n",
      L"Impossibile elaborare il nuovo evento dal canale %1: HRESULT= %2.\r\n",
      L"No se pudo procesar el nuevo evento carmesí del canal %1: HRESULT= %2.\r\n",
      L"Échec du traitement du nouvel événement cramoisi du canal %1 : HRESULT= %2.\r\n",
      L"Не удалось обработать новое событие Crimson из канала %1: HRESULT= %2.\r\n",
      L"Falha ao processar novo evento carmesim do canal %1: HRESULT= %2.\r\n",
      L"Neues Crimson-Ereignis vom Kanal %1 konnte nicht verarbeitet werden: HRESULT= %2.\r\n",
      L"Kan nieuwe crimson-gebeurtenis van kanaal %1 niet verwerken: HRESULT= %2.\r\n",
      L"Nie udało się przetworzyć nowego zdarzenia szkarłatnego z kanału %1: HRESULT= %2.\r\n",
      L"Nu s-a procesat noul eveniment crimson de pe canalul %1: HRESULT= %2.\r\n",
      L"%1 kanalından yeni kızıl olayı işlenemedi: HRESULT= %2.\r\n"}},
    {2952790030,
     {L"Failed to set bookmark for channel %1: HRESULT=%2.\r\n",
      L"Impossibile impostare il segnalibro per il canale %1: HRESULT= %2.\r\n",
      L"No se pudo establecer el marcador para el canal %1: HRESULT= %2.\r\n",
      L"Échec de la définition du signet pour le canal %1: HRESULT= %2.\r\n",
      L"Не удалось установить закладку для канала %1: HRESULT= %2.\r\n",
      L"Falha ao definir marcador para o canal %1: HRESULT= %2.\r\n",
      L"Lesezeichen für Kanal %1 konnte nicht gesetzt werden: HRESULT= %2.\r\n",
      L"Kan bladwijzer niet instellen voor kanaal %1: HRESULT= %2.\r\n",
      L"Nie udało się ustawić zakładki dla kanału %1: HRESULT= %2.\r\n",
      L"Nu s-a putut seta marcajul pentru canalul %1: HRESULT= %2.\r\n",
      L"%1 kanalı için yer işareti ayarlanamadı: HRESULT= %2.\r\n"}},
    {2952790031,
     {L"Error event in channel %1.\r\n",
      L"Evento di errore nel canale %1.\r\n",
      L"Evento de error en el canal %1.\r\n",
      L"Événement d'erreur dans le canal %1.\r\n",
      L"Событие ошибки в канале %1.\r\n",
      L"Evento de erro no canal %1.\r\n",
      L"Fehlerereignis im Kanal %1.\r\n",
      L"Foutgebeurtenis in kanaal %1.\r\n",
      L"Zdarzenie błędu w kanale %1.\r\n",
      L"Eveniment de eroare pe canalul %1.\r\n",
      L"%1 kanalındaki hata olayı.\r\n"}},
    {2952790032,
     {L"Failed to process an existing event for channel %1: HRESULT=%2.\r\n",
      L"Impossibile elaborare un evento esistente per il canale %1: HRESULT= %2.\r\n",
      L"No se pudo procesar un evento existente para el canal %1: HRESULT= %2.\r\n",
      L"Échec du traitement d'un événement existant pour le canal %1 : HRESULT= %2.\r\n",
      L"Не удалось обработать существующее событие для канала %1: HRESULT= %2.\r\n",
      L"Falha ao processar um evento existente para o canal %1: HRESULT= %2.\r\n",
      L"Ein vorhandenes Ereignis für Kanal %1 konnte nicht verarbeitet werden: HRESULT= %2.\r\n",
      L"Kan een bestaande gebeurtenis voor kanaal %1 niet verwerken: HRESULT= %2.\r\n",
      L"Nie udało się przetworzyć istniejącego zdarzenia dla kanału %1: HRESULT= %2.\r\n",
      L"Nu s-a procesat un eveniment existent pentru canalul %1: HRESULT= %2.\r\n",
      L"%1 kanalı için mevcut bir olay işlenemedi: HRESULT= %2.\r\n"}},
    {2952790033,
     {L"Failed while reading existing events for channel %1: HRESULT=%2.\r\n",
      L"Errore durante la lettura degli eventi esistenti per il canale %1: HRESULT= %2.\r\n",
      L"Error al leer los eventos existentes del canal %1: HRESULT= %2.\r\n",
      L"Échec de la lecture des événements existants du canal %1 : HRESULT= %2.\r\n",
      L"Ошибка при чтении существующих событий канала %1: HRESULT= %2.\r\n",
      L"Falha ao ler os eventos existentes do canal %1: HRESULT= %2.\r\n",
      L"Fehler beim Lesen vorhandener Ereignisse für Kanal %1: HRESULT= %2.\r\n",
      L"Het lezen van bestaande gebeurtenissen voor kanaal %1 is mislukt: HRESULT= %2.\r\n",
      L"Nie udało się odczytać istniejących zdarzeń kanału %1: HRESULT= %2.\r\n",
      L"Citirea evenimentelor existente pentru canalul %1 a eșuat: HRESULT= %2.\r\n",
      L"%1 kanalındaki mevcut olaylar okunamadı: HRESULT= %2.\r\n"}},
    {2952790034,
     {L"Failed to resolve %1: HRESULT=%2.\r\n",
      L"Impossibile risolvere %1: HRESULT= %2.\r\n",
      L"No se pudo resolver %1: HRESULT= %2.\r\n",
      L"Échec de la résolution de %1: HRESULT= %2.\r\n",
      L"Не удалось разрешить %1: HRESULT= %2.\r\n",
      L"Falha ao resolver %1: HRESULT= %2.\r\n",
      L"%1 konnte nicht aufgelöst werden: HRESULT= %2.\r\n",
      L"Kan %1 niet oplossen: HRESULT= %2.\r\n",
      L"Nie udało się rozwiązać %1: HRESULT= %2.\r\n",
      L"Nu s-a rezolvat %1: HRESULT= %2.\r\n",
      L"%1 çözümlenemedi: HRESULT= %2.\r\n"}},
    {2952790035,
     {L"Failed to load settings for check with canonical name %1: HRESULT=%2.\r\n",
      L"Impossibile caricare le impostazioni per il controllo con nome canonico %1: HRESULT= %2.\r\n",
      L"Error al cargar la configuración para la verificación con el nombre canónico %1: HRESULT= %2.\r\n",
      L"Échec du chargement des paramètres de vérification avec le nom canonique %1: HRESULT= %2.\r\n",
      L"Не удалось загрузить настройки для проверки с каноническим именем %1: HRESULT= %2.\r\n",
      L"Falha ao carregar configurações para verificação com nome canônico %1: HRESULT= %2.\r\n",
      L"Die Einstellungen für die Prüfung mit dem kanonischen Namen %1 konnten nicht geladen werden: HRESULT= %2.\r\n",
      L"Kan instellingen voor controle met canonieke naam %1 niet laden: HRESULT= %2.\r\n",
      L"Nie udało się załadować ustawień do sprawdzenia o nazwie kanonicznej %1: HRESULT= %2.\r\n",
      L"Nu s-au încărcat setările pentru verificare cu numele canonic %1: HRESULT= %2.\r\n",
      L"%1 standart adıyla kontrol için ayarlar yüklenemedi: HRESULT= %2.\r\n"}},
    {2952790036,
     {L"Added notification with canonical name %1.\r\n",
      L"Aggiunta notifica con nome canonico %1.\r\n",
      L"Notificación agregada con nombre canónico %1.\r\n",
      L"Ajout d'une notification avec le nom canonique %1.\r\n",
      L"Добавлено уведомление с каноническим именем %1.\r\n",
      L"Adicionada notificação com nome canônico %1.\r\n",
      L"Benachrichtigung mit kanonischem Namen %1 hinzugefügt.\r\n",
      L"Melding met canonieke naam %1 toegevoegd.\r\n",
      L"Dodano powiadomienie o nazwie kanonicznej %1.\r\n",
      L"Notificare adăugată cu numele canonic %1.\r\n",
      L"%1 standart adıyla bildirim eklendi.\r\n"}},
    {2952790037,
     {L"Removed notification with canonical name %1.\r\n",
      L"Rimossa notifica con nome canonico %1.\r\n",
      L"Se eliminó la notificación con el nombre canónico %1.\r\n",
      L"Suppression de la notification avec le nom canonique %1.\r\n",
      L"Удалено уведомление с каноническим именем %1.\r\n",
      L"Notificação removida com nome canônico %1.\r\n",
      L"Benachrichtigung mit kanonischem Namen %1 entfernt.\r\n",
      L"Melding met canonieke naam %1 verwijderd.\r\n",
      L"Usunięto powiadomienie o nazwie kanonicznej %1.\r\n",
      L"Notificare eliminată cu numele canonic %1.\r\n",
      L"Standart adı %1 olan bildirim kaldırıldı.\r\n"}},
};
static const WORD kStringBlocks[] = {1,   13,  14,  15,  16,  63,  64,  65,  66,  67,  68,
                                     69,  70,  76,  77,  82,  83,  84,  85,  94,  95,  96,
                                     107, 108, 109, 110, 111, 112, 113, 114, 119, 120, 121,
                                     126, 127, 128, 129, 132, 138, 144, 145, 146};
struct MessageBlock {
    DWORD low, high;
};
static const MessageBlock kMessageBlocks[] = {{268435505, 268435505},
                                              {805306368, 805306370},
                                              {1342177282, 1342177285},
                                              {2415919105, 2415919105},
                                              {2952790017, 2952790037}};
static const BYTE kMuiPairing[] = {
    205, 254, 205, 254, 184, 0,   0,   0,   0,   0,   1,   0,   0,   0,   0,   0,   18,  0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   247, 141, 229, 247, 107, 233, 147, 55,  84,  155,
    211, 148, 98,  25,  169, 161, 186, 155, 162, 54,  150, 71,  208, 18,  75,  154, 43,  193, 166,
    183, 40,  24,  0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   136, 0,   0,   0,   14,  0,   0,   0,   152, 0,   0,
    0,   16,  0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   168, 0,   0,   0,   12,  0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   77,  0,   85,  0,   73,  0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    4,   0,   0,   0,   6,   0,   0,   0,   11,  0,   0,   0,   16,  0,   0,   0,   101, 0,   110,
    0,   45,  0,   85,  0,   83,  0,   0,   0,   0,   0,   0,   0};
static const BYTE kOwnVersion[] = {
    92, 0,  52, 0,  0, 0,  86, 0,  83, 0,  95, 0,  86, 0, 69, 0, 82, 0,   83, 0,   73,  0, 79,
    0,  78, 0,  95, 0, 73, 0,  78, 0,  70, 0,  79, 0,  0, 0,  0, 0,  189, 4,  239, 254, 0, 0,
    1,  0,  0,  0,  3, 0,  0,  0,  0,  0,  0,  0,  3,  0, 0,  0, 0,  0,   63, 0,   0,   0, 0,
    0,  0,  0,  4,  0, 4,  0,  2,  0,  0,  0,  0,  0,  0, 0,  0, 0,  0,   0,  0,   0,   0, 0};
// Resource-only PE generator: UTF-16 strings, MENU and MESSAGE_TABLE data.
// The original full MUI images/base64 are not embedded. Only the LN/MUI pairing
// configuration is retained; all user-facing resources are serialized anew.
namespace GeneratedMui {
static void W16(std::vector<BYTE> &b, WORD n) {
    b.push_back((BYTE)n);
    b.push_back((BYTE)(n >> 8));
}
static void W32(std::vector<BYTE> &b, DWORD n) {
    for (int i = 0; i < 4; i++)
        b.push_back((BYTE)(n >> (8 * i)));
}
static void At32(std::vector<BYTE> &b, size_t o, DWORD n) {
    for (int i = 0; i < 4; i++)
        b[o + i] = (BYTE)(n >> (8 * i));
}
static void Text(std::vector<BYTE> &b, const wchar_t *s, bool length) {
    size_t n = wcslen(s);
    if (length)
        W16(b, (WORD)n);
    for (size_t i = 0; i < n; i++)
        W16(b, s[i]);
    if (!length)
        W16(b, 0);
}
static DWORD Align(DWORD n, DWORD a) { return (n + a - 1) & ~(a - 1); }
static const wchar_t *Lookup(unsigned id, unsigned lang) {
    for (auto &s : kStrings)
        if (s.id == id)
            return s.text[lang];
    return L"";
}
static std::vector<BYTE> Build(unsigned lang) {
    struct R {
        DWORD type, id;
        std::vector<BYTE> data;
        DWORD nameDir = 0, entry = 0, offset = 0;
    };
    std::vector<R> resources;
    resources.push_back(
        {0x10000, 1, std::vector<BYTE>(std::begin(kMuiPairing), std::end(kMuiPairing))});
    resources.push_back({16, 1, std::vector<BYTE>(std::begin(kOwnVersion), std::end(kOwnVersion))});
    for (WORD block : kStringBlocks) {
        std::vector<BYTE> b;
        for (unsigned i = 0; i < 16; i++)
            Text(b, Lookup((block - 1) * 16 + i, lang), true);
        resources.push_back({6, block, std::move(b)});
    }
    // A single empty popup containing the three original command IDs.
    std::vector<BYTE> menu;
    W16(menu, 0);
    W16(menu, 0);
    W16(menu, 0x90);
    W16(menu, 0);
    for (unsigned i = 0; i < 3; i++) {
        W16(menu, i == 2 ? 0x80 : 0);
        W16(menu, 3001 + i);
        Text(menu, kMenus[i].text[lang], false);
    }
    resources.push_back({4, 300, std::move(menu)});
    std::vector<BYTE> messages;
    W32(messages, (DWORD)std::size(kMessageBlocks));
    for (auto &block : kMessageBlocks) {
        W32(messages, block.low);
        W32(messages, block.high);
        W32(messages, 0);
    }
    for (size_t i = 0; i < std::size(kMessageBlocks); i++) {
        At32(messages, 4 + (DWORD)i * 12 + 8, (DWORD)messages.size());
        auto &block = kMessageBlocks[i];
        for (DWORD id = block.low; id <= block.high; id++) {
            const wchar_t *v = L"";
            for (auto &s : kMessages)
                if (s.id == id) {
                    v = s.text[lang];
                    break;
                }
            DWORD size = Align(4 + (DWORD)(wcslen(v) + 1) * 2, 4);
            size_t start = messages.size();
            W16(messages, (WORD)size);
            W16(messages, 1);
            Text(messages, v, false);
            messages.resize(start + size);
        }
    }
    resources.push_back({11, 1, std::move(messages)});
    std::sort(resources.begin(), resources.end(), [](const R &a, const R &b) {
        if (a.type == b.type)
            return a.id < b.id;
        if (a.type == 0x10000)
            return true;
        if (b.type == 0x10000)
            return false;
        return a.type < b.type;
    });
    struct T {
        DWORD type, dir;
        std::vector<size_t> items;
    };
    std::vector<T> types;
    for (size_t i = 0; i < resources.size(); i++) {
        if (types.empty() || types.back().type != resources[i].type)
            types.push_back({resources[i].type, 0, {}});
        types.back().items.push_back(i);
    }
    DWORD next = 16 + 8 * (DWORD)types.size();
    for (auto &t : types) {
        t.dir = next;
        next += 16 + 8 * (DWORD)t.items.size();
        for (auto i : t.items) {
            resources[i].nameDir = next;
            next += 24;
            resources[i].entry = next;
            next += 16;
        }
    }
    DWORD muiName = next;
    next += 8;
    next = Align(next, 4);
    std::vector<BYTE> rsrc(next, 0);
    // IMAGE_RESOURCE_DIRECTORY counts: one named root type, all others numeric.
    rsrc[12] = 1;
    rsrc[14] = (BYTE)(types.size() - 1);
    rsrc[muiName] = 3;
    rsrc[muiName + 2] = 'M';
    rsrc[muiName + 4] = 'U';
    rsrc[muiName + 6] = 'I';
    for (size_t j = 0; j < types.size(); j++) {
        auto &t = types[j];
        At32(rsrc, 16 + 8 * j, t.type == 0x10000 ? 0x80000000 | muiName : t.type);
        At32(rsrc, 20 + 8 * j, 0x80000000 | t.dir);
        rsrc[t.dir + 14] = (BYTE)t.items.size();
        for (size_t k = 0; k < t.items.size(); k++) {
            auto &r = resources[t.items[k]];
            At32(rsrc, t.dir + 16 + 8 * k, r.id);
            At32(rsrc, t.dir + 20 + 8 * k, 0x80000000 | r.nameDir);
            rsrc[r.nameDir + 14] = 1;
            At32(rsrc, r.nameDir + 16, 0x409);
            At32(rsrc, r.nameDir + 20, r.entry);
            r.offset = (DWORD)rsrc.size();
            At32(rsrc, r.entry, 0x1000 + r.offset);
            At32(rsrc, r.entry + 4, (DWORD)r.data.size());
            At32(rsrc, r.entry + 8, 1200);
            rsrc.insert(rsrc.end(), r.data.begin(), r.data.end());
            rsrc.resize(Align((DWORD)rsrc.size(), 4));
        }
    }
    std::vector<BYTE> file(0x200 + Align((DWORD)rsrc.size(), 0x200), 0);
    IMAGE_DOS_HEADER dos{};
    dos.e_magic = IMAGE_DOS_SIGNATURE;
    dos.e_lfanew = 0x80;
    memcpy(file.data(), &dos, sizeof(dos));
    IMAGE_NT_HEADERS64 nt{};
    nt.Signature = IMAGE_NT_SIGNATURE;
    nt.FileHeader.Machine = IMAGE_FILE_MACHINE_AMD64;
    nt.FileHeader.NumberOfSections = 1;
    nt.FileHeader.SizeOfOptionalHeader = sizeof(IMAGE_OPTIONAL_HEADER64);
    nt.FileHeader.Characteristics =
        IMAGE_FILE_DLL | IMAGE_FILE_EXECUTABLE_IMAGE | IMAGE_FILE_LARGE_ADDRESS_AWARE;
    auto &o = nt.OptionalHeader;
    o.Magic = IMAGE_NT_OPTIONAL_HDR64_MAGIC;
    o.ImageBase = 0x180000000ULL;
    o.SectionAlignment = 0x1000;
    o.FileAlignment = 0x200;
    o.MajorOperatingSystemVersion = 6;
    o.MajorSubsystemVersion = 6;
    o.Subsystem = IMAGE_SUBSYSTEM_WINDOWS_CUI;
    o.SizeOfImage = Align(0x1000 + (DWORD)rsrc.size(), 0x1000);
    o.SizeOfHeaders = 0x200;
    o.SizeOfInitializedData = Align((DWORD)rsrc.size(), 0x200);
    o.NumberOfRvaAndSizes = IMAGE_NUMBEROF_DIRECTORY_ENTRIES;
    o.DataDirectory[IMAGE_DIRECTORY_ENTRY_RESOURCE] = {0x1000, (DWORD)rsrc.size()};
    memcpy(file.data() + 0x80, &nt, sizeof(nt));
    IMAGE_SECTION_HEADER section{};
    memcpy(section.Name, ".rsrc", 5);
    section.Misc.VirtualSize = (DWORD)rsrc.size();
    section.VirtualAddress = 0x1000;
    section.SizeOfRawData = Align((DWORD)rsrc.size(), 0x200);
    section.PointerToRawData = 0x200;
    section.Characteristics = IMAGE_SCN_CNT_INITIALIZED_DATA | IMAGE_SCN_MEM_READ;
    memcpy(file.data() + 0x80 + sizeof(nt), &section, sizeof(section));
    memcpy(file.data() + 0x200, rsrc.data(), rsrc.size());
    return file;
}
} // namespace GeneratedMui

namespace Recreation {

#ifndef UNICODE
#define UNICODE
#endif

// Note: wbemidl.h was previously needed for the BitLocker WMI query, but the
// implementation now uses SHCreateItemFromParsingName + IShellItem2::GetProperty
// (no WMI symbols are referenced anywhere). The include was removed so the
// build does not pull in IWbem* types that are never used.

#define FLYOUT_OFFSET 8

static UINT GetWindowDpi(HWND hwnd) {
    typedef UINT(WINAPI * GetDpiForWindow_t)(HWND);
    static auto pfn =
        (GetDpiForWindow_t)GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow");
    if (pfn && hwnd && IsWindow(hwnd)) {
        UINT dpi = pfn(hwnd);
        if (dpi >= 96)
            return dpi;
    }
    HDC hDC = GetDC(hwnd);
    UINT dpi = hDC ? (UINT)GetDeviceCaps(hDC, LOGPIXELSX) : 96;
    if (hDC)
        ReleaseDC(hwnd, hDC);
    return dpi ? dpi : 96;
}

/* Adjust a window's position to be pushed away from the taskbar (Aero Flyout Fix style).
   Usa GetDpiForWindow invece di GetDeviceCaps per gestire correttamente DPI non standard
   (es. 150% su Win11 25H2 con ExplorerPatcher).
   Risolto: ora usa il monitor della taskbar per consistentenza multimonitor. */
POINT AdjustWindowPosForTaskbar(HWND hWnd) {
    UINT dpi = GetWindowDpi(hWnd);
    int offset = MulDiv(FLYOUT_OFFSET, (int)dpi, 96);

    RECT rc;
    GetWindowRect(hWnd, &rc);

    // Ottieni il monitor della taskbar per consistentenza multimonitor
    // Non usare MonitorFromWindow(hWnd) perche la finestra potrebbe essere a (0,0)
    HMONITOR hm = NULL;
    HWND hTrayWnd = FindWindowW(L"Shell_TrayWnd", NULL);
    if (hTrayWnd) {
        hm = MonitorFromWindow(hTrayWnd, MONITOR_DEFAULTTONEAREST);
    }
    if (!hm) {
        hm = MonitorFromPoint({rc.left, rc.top}, MONITOR_DEFAULTTONEAREST);
    }

    MONITORINFO mi = {sizeof(MONITORINFO)};
    if (!GetMonitorInfoW(hm, &mi)) {
        // Fallback: ritorna posizione originale
        return {rc.left, rc.top};
    }

    int dx = 0, dy = 0;
    long *plrc = (long *)&rc;
    long *plwrc = (long *)&mi.rcWork;
    for (int i = 0; i < 4; i++) {
        int curOffset = plwrc[i] - plrc[i];
        curOffset = (curOffset < 0) ? -curOffset : curOffset;

        if (curOffset < offset) {
            int *set = (i % 2 == 0) ? &dx : &dy;
            if (i > 1)
                *set -= offset - curOffset;
            else
                *set += offset - curOffset;
        }
    }
    Wh_Log(L"AdjustWindowPosForTaskbar: original={%d,%d} adjusted={%d,%d} monitor={%d,%d,%d,%d}",
           rc.left, rc.top, rc.left + dx, rc.top + dy, mi.rcWork.left, mi.rcWork.top,
           mi.rcWork.right, mi.rcWork.bottom);
    return {rc.left + dx, rc.top + dy};
}
// ============================================================================
// Constants
// ============================================================================
#define FLYOUT_CLASS_NAME L"Win7ActionCenterFlyoutClass"
#define TRAY_MESSAGE_CLASS_NAME L"Win7ActionCenterTrayMsgClass"
#define NOTIFY_WINDOW_CLASS_NAME L"Win7ActionCenterNotifyClass"
#define WM_TRAY_ICON_MSG (WM_USER + 300)
#define WM_TRIGGER_FLYOUT (WM_USER + 400)
#define WM_SIMULATE_NOTIFICATION (WM_USER + 401)
#define WM_CLEAR_NOTIFICATIONS (WM_USER + 402)
#define WM_SAFE_CLOSE (WM_USER + 500)
#define WM_REFRESH_DATA (WM_USER + 600)
#define WM_SECURITY_CHANGED (WM_USER + 601)
#define TRAY_ICON_ID 3003
// Bound on consecutive destructive recoveries (NIM_DELETE + NIM_ADD) driven
// by the background health timer. A genuine taskbar rebuild is handled by the
// TaskbarCreated handler, so if the icon still appears unreachable after this
// many consecutive recovery cycles the shell is in an unexpected state and
// further delete/re-add cycles would only churn the notification area. The
// counter resets when the reachability probe succeeds again, and on
// TaskbarCreated.
#define TRAY_HEALTH_MAX_RECOVERIES 3
// Number of consecutive failed reachability probes (one probe every 15 s)
// required before a destructive recovery is triggered. Probing is
// non-destructive; only the recovery itself reflows the notification area.
#define TRAY_HEALTH_PROBE_STRIKES 3
#define AUTOHIDE_TIMER_ID 2001
#define NOTIFY_TIMER_ID 2002
#define REFRESH_TIMER_ID 1001
#define TRAY_RETRY_TIMER_ID 1002
#define TRAY_HEALTH_TIMER_ID 1003
#define PROBLEM_BALLOON_TIMER_ID 2003
#define STARTUP_NOTIFY_TIMER_ID 1004
// Ritardo dopo l'avvio (tray icon aggiunta) prima di controllare ed
// eventualmente inviare la notifica "problemi presenti all'avvio".
// Disaccoppiato da refreshInterval: con un intervallo molto corto il primo
// controllo potrebbe scattare prima che l'area notifiche di Windows sia
// pronta subito dopo il boot/riavvio di Explorer, con il rischio che il
// balloon venga perso. Un ritardo fisso garantisce l'invio "dopo un po'".
#define STARTUP_NOTIFY_DELAY_MS 12000
#define PROBLEM_BALLOON_FALLBACK_MS 30000
#define PROBLEM_BALLOON_COOLDOWN_MS 30000
#define WM_TRAY_SHUTDOWN (WM_USER + 602)
#define WM_SETTINGS_CHANGED (WM_USER + 603)

// Compatibilita' con SDK che non espongono ancora questi flag.
#ifndef NIF_REALTIME
#define NIF_REALTIME 0x00000040
#endif
#ifndef NIIF_RESPECT_QUIET_TIME
#define NIIF_RESPECT_QUIET_TIME 0x00000080
#endif
#ifndef NIN_BALLOONSHOW
#define NIN_BALLOONSHOW (WM_USER + 2)
#define NIN_BALLOONHIDE (WM_USER + 3)
#define NIN_BALLOONTIMEOUT (WM_USER + 4)
#define NIN_BALLOONUSERCLICK (WM_USER + 5)
#endif
#define HOTKEY_ID_SIMULATE 9001
#define HOTKEY_ID_CLEAR 9002
#define ID_MENU_OPEN_AC 4001
#define ID_MENU_TROUBLESHOOT 4002

// {7D5A4B2F-1C8E-4A3B-9D2E-6F8A1B3C5D7E}
static const GUID TRAY_ICON_GUID = {
    0x7d5a4b2f, 0x1c8e, 0x4a3b, {0x9d, 0x2e, 0x6f, 0x8a, 0x1b, 0x3c, 0x5d, 0x7e}};

// Dimensioni base
#define BASE_WINDOW_WIDTH 291
#define BASE_WINDOW_HEIGHT 160
#define BASE_FOOTER_HEIGHT 48
#define BASE_NOTIFY_WIDTH 280
#define BASE_NOTIFY_HEIGHT 72
#define BASE_ICON_SIZE 20
#define BASE_HEADER_HEIGHT 44

// Dimensioni per altezza dinamica
#define BASE_LINE_HEIGHT 22         // Altezza di una riga di problema
#define BASE_DESCRIPTION_HEIGHT 42  // Altezza per la descrizione quando non ci sono problemi
#define BASE_MIN_PROBLEMS_HEIGHT 75 // Altezza minima per i problemi (2 righe)

// Limiti e timeout
#define MAX_PROBLEMS 8
#define MAX_DISPLAY_PROBLEMS 40
#define WM_CLOSE_FLYOUT_DELAY_MS 500
#define AUTOHIDE_INACTIVITY_MS 120000
#define THREAD_WAIT_TIMEOUT 500

// Colors - Light theme
#define COLOR_BG RGB(255, 255, 255)
#define COLOR_TITLE RGB(30, 57, 91)
#define COLOR_TEXT_DARK RGB(32, 32, 32)
#define COLOR_LINK RGB(0, 120, 215)
#define COLOR_LINK_HOVER RGB(0, 80, 180)
#define COLOR_FOOTER_BG RGB(240, 245, 252)
#define COLOR_BORDER_LINE1 RGB(204, 217, 234)
#define COLOR_BORDER_LINE2 RGB(255, 255, 255)
#define COLOR_NOTIFY_BG RGB(255, 255, 255)
#define COLOR_NOTIFY_BORDER RGB(185, 209, 234)
#define COLOR_NOTIFY_TITLE_BG RGB(233, 240, 248)
#define COLOR_HEADER_BG RGB(255, 255, 255)
#define COLOR_OK_TEXT RGB(0, 120, 215)
#define COLOR_WARNING_TEXT RGB(180, 140, 0)

// Colors - Dark theme
#define COLOR_DARK_BG RGB(32, 32, 32)
#define COLOR_DARK_TITLE RGB(240, 240, 240)
#define COLOR_DARK_TEXT RGB(220, 220, 220)
#define COLOR_DARK_LINK RGB(100, 170, 230)
#define COLOR_DARK_LINK_HOVER RGB(130, 190, 250)
#define COLOR_DARK_FOOTER_BG RGB(45, 45, 45)
#define COLOR_DARK_BORDER_LINE1 RGB(60, 60, 60)
#define COLOR_DARK_BORDER_LINE2 RGB(70, 70, 70)
#define COLOR_DARK_NOTIFY_BG RGB(40, 40, 40)
#define COLOR_DARK_NOTIFY_BORDER RGB(80, 80, 80)
#define COLOR_DARK_NOTIFY_TITLE_BG RGB(50, 50, 50)
#define COLOR_DARK_HEADER_BG RGB(38, 38, 38)
#define COLOR_DARK_OK_TEXT RGB(100, 200, 100)

// ----------------------------------------------------------------------------
// High Contrast support
// When a High Contrast theme is active, the flyout and the notification
// popup abandon their custom palettes and follow the system colors, like
// the original Windows 7 UI did. The state is cached with a short TTL so
// the paint path does not pay a SystemParametersInfo call on every redraw.
// A dedicated WM_SETTINGCHANGE/SPI_SETHIGHCONTRAST handler (TrayMsgHandlerProc)
// force-refreshes the cache and invalidates any open flyout/notify window,
// so switching into/out of High Contrast is immediate rather than waiting
// on the TTL to expire on some unrelated repaint (review issue).
// ----------------------------------------------------------------------------
static bool g_cachedHighContrast = false;
static DWORD g_lastHCCheckTick = 0;
static bool IsHighContrastActive() {
    DWORD now = GetTickCount();
    if (now - g_lastHCCheckTick > 2000) {
        HIGHCONTRASTW hc = {sizeof(hc)};
        g_cachedHighContrast = (SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0) &&
                                (hc.dwFlags & HCF_HIGHCONTRASTON)) != 0;
        g_lastHCCheckTick = now;
    }
    return g_cachedHighContrast;
}
// Forces an immediate, non-cached re-check of High Contrast state. Used by
// the WM_SETTINGCHANGE/SPI_SETHIGHCONTRAST handler so an open flyout/notify
// window can be invalidated right away instead of waiting up to 2s for the
// paint-time TTL above to expire on its own (review issue).
static void RefreshHighContrastNow() {
    HIGHCONTRASTW hc = {sizeof(hc)};
    g_cachedHighContrast = (SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0) &&
                            (hc.dwFlags & HCF_HIGHCONTRASTON)) != 0;
    g_lastHCCheckTick = GetTickCount();
}

// Base64 decoder table
static const WCHAR kBase64Tbl[] =
    L"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
// ============================================================================
// GDI+ Rendering Subsystem (dynamic loading, from win7-network-flyout)
// ============================================================================
typedef int(WINAPI *GdipCreateBitmapFromHICON_t)(HICON, void **);
typedef int(WINAPI *GdipCreateFromHDC_t)(HDC, void **);
typedef int(WINAPI *GdipSetInterpolationMode_t)(void *, int);
typedef int(WINAPI *GdipSetSmoothingMode_t)(void *, int);
typedef int(WINAPI *GdipSetCompositingQuality_t)(void *, int);
typedef int(WINAPI *GdipDrawImageRectI_t)(void *, void *, int, int, int, int);
typedef int(WINAPI *GdipDeleteGraphics_t)(void *);
typedef int(WINAPI *GdipCreateBitmapFromScan0_t)(int, int, int, int, const void *, void **);
typedef int(WINAPI *GdipGetImageGraphicsContext_t)(void *, void **);
typedef int(WINAPI *GdipSetPixelOffsetMode_t)(void *, int);
typedef int(WINAPI *GdipGraphicsClear_t)(void *, unsigned int);
typedef int(WINAPI *GdipCreateHBITMAPFromBitmap_t)(void *, HBITMAP *, unsigned int);
typedef int(WINAPI *GdipDisposeImage_t)(void *);
typedef int(WINAPI *GdiplusStartup_t)(ULONG_PTR *, const void *, void *);
typedef void(WINAPI *GdiplusShutdown_t)(ULONG_PTR);

static HMODULE g_hGdiPlus = NULL;
static ULONG_PTR g_gdiplusToken = 0;
static GdipCreateBitmapFromHICON_t pGdipCreateBitmapFromHICON = NULL;
static GdipCreateFromHDC_t pGdipCreateFromHDC = NULL;
static GdipSetInterpolationMode_t pGdipSetInterpolationMode = NULL;
static GdipSetSmoothingMode_t pGdipSetSmoothingMode = NULL;
static GdipSetCompositingQuality_t pGdipSetCompositingQuality = NULL;
static GdipDrawImageRectI_t pGdipDrawImageRectI = NULL;
static GdipDeleteGraphics_t pGdipDeleteGraphics = NULL;
static GdipCreateBitmapFromScan0_t pGdipCreateBitmapFromScan0 = NULL;
static GdipGetImageGraphicsContext_t pGdipGetImageGraphicsContext = NULL;
static GdipSetPixelOffsetMode_t pGdipSetPixelOffsetMode = NULL;
static GdipGraphicsClear_t pGdipGraphicsClear = NULL;
static GdipCreateHBITMAPFromBitmap_t pGdipCreateHBITMAPFromBitmap = NULL;
typedef int(WINAPI *GdipCreateBitmapFromStream_t)(IStream *, void **);
typedef int(WINAPI *GdipCreateHICONFromBitmap_t)(void *, HICON *);
typedef int(WINAPI *GdipGetImageWidth_t)(void *, unsigned int *);
typedef int(WINAPI *GdipGetImageHeight_t)(void *, unsigned int *);
static GdipCreateBitmapFromStream_t pGdipCreateBitmapFromStream = NULL;
static GdipCreateHICONFromBitmap_t pGdipCreateHICON = NULL;
static GdipDisposeImage_t pGdipDisposeImage = NULL;
static GdiplusShutdown_t pGdiplusShutdown = NULL;
// AlphaBlend from msimg32.dll

// Cached GDI+ bitmaps for flyout icons
static void *g_pBmpFlyoutGood = NULL;
static void *g_pBmpFlyoutWarning = NULL;
static void *g_pBmpFlyoutAlert = NULL;
static IStream *g_pStreamFlyoutGood = NULL;
static IStream *g_pStreamFlyoutWarning = NULL;
static IStream *g_pStreamFlyoutAlert = NULL;
static void *g_pBmpShield16 = NULL; // native 16x16, used when drawing at <=16 px
static void *g_pBmpShield64 = NULL; // 64x64 source, downscaled above 16 px
static IStream *g_pStreamShield16 = NULL;
static IStream *g_pStreamShield64 = NULL;

static BOOL InitGdiPlusRendering() {
    if (g_hGdiPlus)
        return TRUE;
    g_hGdiPlus = LoadLibraryExW(L"gdiplus.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!g_hGdiPlus) {
        Wh_Log(L"GDI+: failed to load gdiplus.dll");
        return FALSE;
    }
    pGdipCreateBitmapFromHICON =
        (GdipCreateBitmapFromHICON_t)GetProcAddress(g_hGdiPlus, "GdipCreateBitmapFromHICON");
    pGdipCreateFromHDC = (GdipCreateFromHDC_t)GetProcAddress(g_hGdiPlus, "GdipCreateFromHDC");
    pGdipSetInterpolationMode =
        (GdipSetInterpolationMode_t)GetProcAddress(g_hGdiPlus, "GdipSetInterpolationMode");
    pGdipSetSmoothingMode =
        (GdipSetSmoothingMode_t)GetProcAddress(g_hGdiPlus, "GdipSetSmoothingMode");
    pGdipSetCompositingQuality =
        (GdipSetCompositingQuality_t)GetProcAddress(g_hGdiPlus, "GdipSetCompositingQuality");
    pGdipDrawImageRectI = (GdipDrawImageRectI_t)GetProcAddress(g_hGdiPlus, "GdipDrawImageRectI");
    pGdipDeleteGraphics = (GdipDeleteGraphics_t)GetProcAddress(g_hGdiPlus, "GdipDeleteGraphics");
    pGdipCreateBitmapFromScan0 =
        (GdipCreateBitmapFromScan0_t)GetProcAddress(g_hGdiPlus, "GdipCreateBitmapFromScan0");
    pGdipGetImageGraphicsContext =
        (GdipGetImageGraphicsContext_t)GetProcAddress(g_hGdiPlus, "GdipGetImageGraphicsContext");
    pGdipSetPixelOffsetMode =
        (GdipSetPixelOffsetMode_t)GetProcAddress(g_hGdiPlus, "GdipSetPixelOffsetMode");
    pGdipGraphicsClear = (GdipGraphicsClear_t)GetProcAddress(g_hGdiPlus, "GdipGraphicsClear");
    pGdipCreateHBITMAPFromBitmap =
        (GdipCreateHBITMAPFromBitmap_t)GetProcAddress(g_hGdiPlus, "GdipCreateHBITMAPFromBitmap");
    pGdipDisposeImage = (GdipDisposeImage_t)GetProcAddress(g_hGdiPlus, "GdipDisposeImage");
    pGdipCreateBitmapFromStream =
        (GdipCreateBitmapFromStream_t)GetProcAddress(g_hGdiPlus, "GdipCreateBitmapFromStream");
    auto pStartup = (GdiplusStartup_t)GetProcAddress(g_hGdiPlus, "GdiplusStartup");
    pGdiplusShutdown = (GdiplusShutdown_t)GetProcAddress(g_hGdiPlus, "GdiplusShutdown");
    if (!pGdipCreateBitmapFromHICON || !pGdipCreateFromHDC || !pGdipSetInterpolationMode ||
        !pGdipDrawImageRectI || !pGdipDeleteGraphics || !pGdipCreateBitmapFromScan0 ||
        !pGdipGetImageGraphicsContext || !pGdipSetPixelOffsetMode || !pGdipGraphicsClear ||
        !pGdipCreateHBITMAPFromBitmap || !pGdipDisposeImage || !pStartup || !pGdiplusShutdown ||
        !pGdipSetSmoothingMode || !pGdipSetCompositingQuality) {
        Wh_Log(L"GDI+: missing function pointers");
        FreeLibrary(g_hGdiPlus);
        g_hGdiPlus = NULL;
        return FALSE;
    }
    struct {
        DWORD Version;
        void *Callback;
        BOOL Suppress;
    } si = {1, NULL, FALSE};
    if (pStartup(&g_gdiplusToken, &si, NULL) != 0) {
        Wh_Log(L"GDI+: GdiplusStartup failed");
        FreeLibrary(g_hGdiPlus);
        g_hGdiPlus = NULL;
        return FALSE;
    }
    return TRUE;
}

// Disegna direttamente i PNG ARGB nel DC con ricampionamento di alta qualita'.
// Evita il doppio passaggio PNG -> HICON -> DrawIconEx per le bandiere
// ID 0, 1 e 2, soprattutto con fattori DPI non interi.
static BOOL DrawGdipBitmapHighQuality(HDC hdc, void *bitmap, int x, int y, int width, int height) {
    if (!hdc || !bitmap || width <= 0 || height <= 0 || !pGdipCreateFromHDC ||
        !pGdipDrawImageRectI || !pGdipDeleteGraphics)
        return FALSE;

    void *graphics = NULL;
    if (pGdipCreateFromHDC(hdc, &graphics) != 0 || !graphics)
        return FALSE;

    // InterpolationModeHighQualityBicubic = 7
    // SmoothingModeHighQuality = 2
    // CompositingQualityHighQuality = 2
    // PixelOffsetModeHighQuality = 2
    if (pGdipSetInterpolationMode)
        pGdipSetInterpolationMode(graphics, 7);
    if (pGdipSetSmoothingMode)
        pGdipSetSmoothingMode(graphics, 2);
    if (pGdipSetCompositingQuality)
        pGdipSetCompositingQuality(graphics, 2);
    if (pGdipSetPixelOffsetMode)
        pGdipSetPixelOffsetMode(graphics, 2);

    int status = pGdipDrawImageRectI(graphics, bitmap, x, y, width, height);
    pGdipDeleteGraphics(graphics);
    return status == 0;
}

static BYTE B64Val(WCHAR c) {
    const WCHAR *p = wcschr(kBase64Tbl, c);
    return p ? (BYTE)(p - kBase64Tbl) : 0xFF;
}

static void ShutdownGdiPlus() {
    // Dispose cached GDI+ bitmaps BEFORE shutting down the runtime
    if (g_pBmpFlyoutGood) {
        if (pGdipDisposeImage)
            pGdipDisposeImage(g_pBmpFlyoutGood);
        g_pBmpFlyoutGood = NULL;
    }
    if (g_pStreamFlyoutGood) {
        g_pStreamFlyoutGood->Release();
        g_pStreamFlyoutGood = NULL;
    }
    if (g_pBmpFlyoutWarning) {
        if (pGdipDisposeImage)
            pGdipDisposeImage(g_pBmpFlyoutWarning);
        g_pBmpFlyoutWarning = NULL;
    }
    if (g_pStreamFlyoutWarning) {
        g_pStreamFlyoutWarning->Release();
        g_pStreamFlyoutWarning = NULL;
    }
    if (g_pBmpFlyoutAlert) {
        if (pGdipDisposeImage)
            pGdipDisposeImage(g_pBmpFlyoutAlert);
        g_pBmpFlyoutAlert = NULL;
    }
    if (g_pStreamFlyoutAlert) {
        g_pStreamFlyoutAlert->Release();
        g_pStreamFlyoutAlert = NULL;
    }
    if (g_pBmpShield16) {
        if (pGdipDisposeImage)
            pGdipDisposeImage(g_pBmpShield16);
        g_pBmpShield16 = NULL;
    }
    if (g_pStreamShield16) {
        g_pStreamShield16->Release();
        g_pStreamShield16 = NULL;
    }
    if (g_pBmpShield64) {
        if (pGdipDisposeImage)
            pGdipDisposeImage(g_pBmpShield64);
        g_pBmpShield64 = NULL;
    }
    if (g_pStreamShield64) {
        g_pStreamShield64->Release();
        g_pStreamShield64 = NULL;
    }

    // Shutdown GDI+ runtime
    if (g_hGdiPlus) {
        if (pGdiplusShutdown && g_gdiplusToken)
            pGdiplusShutdown(g_gdiplusToken);
        g_gdiplusToken = 0;
        FreeLibrary(g_hGdiPlus);
        g_hGdiPlus = NULL;
    }

    // Reset ALL function pointers to prevent dangling pointers after FreeLibrary.
    // This is critical: after FreeLibrary the code segment is unmapped, so any
    // call through these pointers would be undefined behaviour / access violation.
    pGdipCreateBitmapFromHICON = NULL;
    pGdipCreateFromHDC = NULL;
    pGdipSetInterpolationMode = NULL;
    pGdipSetSmoothingMode = NULL;
    pGdipSetCompositingQuality = NULL;
    pGdipDrawImageRectI = NULL;
    pGdipDeleteGraphics = NULL;
    pGdipCreateBitmapFromScan0 = NULL;
    pGdipGetImageGraphicsContext = NULL;
    pGdipSetPixelOffsetMode = NULL;
    pGdipGraphicsClear = NULL;
    pGdipCreateHBITMAPFromBitmap = NULL;
    pGdipDisposeImage = NULL;
    pGdipCreateBitmapFromStream = NULL;
    pGdipCreateHICON = NULL;
    pGdiplusShutdown = NULL;
}

// ============================================================================
// RAII Guard Classes
// ============================================================================
class SRWGuard {
    SRWLOCK &m_lock;
    bool m_exclusive;
    bool m_released;

  public:
    SRWGuard(SRWLOCK &lock, bool exclusive)
        : m_lock(lock), m_exclusive(exclusive), m_released(false) {
        if (m_exclusive)
            AcquireSRWLockExclusive(&m_lock);
        else
            AcquireSRWLockShared(&m_lock);
    }
    ~SRWGuard() {
        if (!m_released)
            release();
    }
    void release() {
        if (m_released)
            return;
        if (m_exclusive)
            ReleaseSRWLockExclusive(&m_lock);
        else
            ReleaseSRWLockShared(&m_lock);
        m_released = true;
    }
    SRWGuard(const SRWGuard &) = delete;
    SRWGuard &operator=(const SRWGuard &) = delete;
};
class GdiObj {
    HGDIOBJ m_obj;
    bool m_owning;

  public:
    explicit GdiObj(HGDIOBJ obj = NULL, bool owning = true) : m_obj(obj), m_owning(owning) {}
    ~GdiObj() {
        if (m_owning && m_obj)
            DeleteObject(m_obj);
    }
    HGDIOBJ get() const { return m_obj; }
    operator HGDIOBJ() const { return m_obj; }
    GdiObj &operator=(HGDIOBJ obj) {
        if (m_owning && m_obj)
            DeleteObject(m_obj);
        m_obj = obj;
        return *this;
    }
    HGDIOBJ detach() {
        HGDIOBJ o = m_obj;
        m_obj = NULL;
        return o;
    }
    GdiObj(const GdiObj &) = delete;
    GdiObj &operator=(const GdiObj &) = delete;
};
class RegKey {
    HKEY m_key;

  public:
    RegKey() : m_key(NULL) {}
    ~RegKey() { close(); }
    void close() {
        if (m_key) {
            RegCloseKey(m_key);
            m_key = NULL;
        }
    }
    HKEY *operator&() { return &m_key; }
    operator HKEY() const { return m_key; }
    bool valid() const { return m_key != NULL; }
    RegKey(const RegKey &) = delete;
    RegKey &operator=(const RegKey &) = delete;
};
class ScopedHandle {
    HANDLE m_handle;

  public:
    ScopedHandle() : m_handle(NULL) {}
    explicit ScopedHandle(HANDLE h) : m_handle(h) {}
    ~ScopedHandle() { close(); }
    void close() {
        if (m_handle && m_handle != INVALID_HANDLE_VALUE) {
            CloseHandle(m_handle);
            m_handle = NULL;
        }
    }
    HANDLE get() const { return m_handle; }
    operator bool() const { return m_handle != NULL && m_handle != INVALID_HANDLE_VALUE; }
    ScopedHandle &operator=(HANDLE h) {
        close();
        m_handle = h;
        return *this;
    }
    HANDLE *operator&() {
        close();
        return &m_handle;
    }
    ScopedHandle(const ScopedHandle &) = delete;
    ScopedHandle &operator=(const ScopedHandle &) = delete;
};
class SelectGuard {
    HDC m_hdc;
    HGDIOBJ m_old;

  public:
    SelectGuard(HDC hdc, HGDIOBJ obj) : m_hdc(hdc), m_old(SelectObject(hdc, obj)) {}
    ~SelectGuard() {
        if (m_hdc && m_old)
            SelectObject(m_hdc, m_old);
    }
    SelectGuard(const SelectGuard &) = delete;
    SelectGuard &operator=(const SelectGuard &) = delete;
};
class DcStateGuard {
    HDC m_hdc;
    int m_saved;

  public:
    explicit DcStateGuard(HDC hdc) : m_hdc(hdc), m_saved(SaveDC(hdc)) {}
    ~DcStateGuard() {
        if (m_hdc && m_saved)
            RestoreDC(m_hdc, m_saved);
    }
    DcStateGuard(const DcStateGuard &) = delete;
    DcStateGuard &operator=(const DcStateGuard &) = delete;
};

class MemDcGuard {
    HDC m_hdc;
    HBITMAP m_hbm;
    HGDIOBJ m_old;

  public:
    MemDcGuard(HDC hdc, int width, int height) {
        m_hdc = CreateCompatibleDC(hdc);
        m_hbm = m_hdc ? CreateCompatibleBitmap(hdc, width, height) : NULL;
        m_old = (m_hdc && m_hbm) ? SelectObject(m_hdc, m_hbm) : NULL;
    }
    ~MemDcGuard() {
        if (m_hdc) {
            if (m_old)
                SelectObject(m_hdc, m_old);
            if (m_hbm)
                DeleteObject(m_hbm);
            DeleteDC(m_hdc);
        }
    }
    bool valid() const { return m_hdc != NULL && m_hbm != NULL && m_old != NULL; }
    HDC get() const { return m_hdc; }
    MemDcGuard(const MemDcGuard &) = delete;
    MemDcGuard &operator=(const MemDcGuard &) = delete;
};

// ============================================================================
// Forward Declarations (for functions used before definition)
// ============================================================================
static int CalculateFlyoutHeight(int activeProblems);
static void ShowProblemBalloon(void);
static void RemoveProblemBalloon(void);
static void UpdateTrayIcon(void);
static void AddTrayIcon(void);
static void ScheduleTrayIconRecovery(void);
static void PositionWindowNearTray(HWND hwnd);
static void InstallClickOutsideHook(void);
static void RemoveClickOutsideHook(void);
static void UpdateCachedTrayIconRect(void);
static void CreateFlyoutWindow(void);
static void CloseFlyout(HWND hwnd);
static void HideFlyout(HWND hwnd);
LRESULT CALLBACK ClickOutsideMouseHookProc(int nCode, WPARAM wParam, LPARAM lParam);
static void CleanupModResources(void);
static void EnsureTrayTooltip(void);
static void OpenProblemAction(int problemType);

// Wait until the taskbar exists so Shell_NotifyIcon can succeed.
// Defined after GlobalContext so it can observe g_Ctx.isUninitializing.
static BOOL WaitForTaskbarReady(DWORD timeoutMs);

// ============================================================================
// Process Check
// ============================================================================
// True when this explorer.exe is (or will become) the main shell process.
// IMPORTANT: at boot / right after explorer restart, Shell_TrayWnd may not
// exist yet, so we must NOT require it here.
static BOOL IsMainExplorerProcess() {
    WCHAR exePath[MAX_PATH] = {};
    GetModuleFileNameW(NULL, exePath, MAX_PATH);
    WCHAR *name = wcsrchr(exePath, L'\\');
    name = name ? name + 1 : exePath;

    if (_wcsicmp(name, L"explorer.exe") != 0)
        return FALSE;

    // Prefer the process that owns the desktop shell window when available.
    HWND hShell = GetShellWindow();
    if (hShell) {
        DWORD shellPid = 0;
        GetWindowThreadProcessId(hShell, &shellPid);
        if (shellPid != 0 && shellPid != GetCurrentProcessId()) {
            // Another explorer instance already owns the desktop shell.
            return FALSE;
        }
    }

    // If the tray is not ready yet (boot / restart), still allow init so the
    // tray thread can wait for TaskbarCreated / Shell_TrayWnd.
    return TRUE;
}

// ============================================================================
// Settings
// ============================================================================
struct ModSettings {
    BOOL useRoundedCorners;
    BOOL enableNotificationSimulation;
    BOOL privacyMode;
    int refreshInterval;
    BOOL enableHotkey;
    int language;
    int theme; // 0=auto, 1=light, 2=dark
} g_Settings = {TRUE, TRUE, FALSE, 5000, FALSE, 0, 0};

void LoadSettings() {
    g_Settings.useRoundedCorners = Wh_GetIntSetting(L"useRoundedCorners");
    g_Settings.enableNotificationSimulation = Wh_GetIntSetting(L"enableNotificationSimulation");
    g_Settings.privacyMode = Wh_GetIntSetting(L"privacyMode");
    g_Settings.refreshInterval = Wh_GetIntSetting(L"refreshInterval");
    g_Settings.enableHotkey = Wh_GetIntSetting(L"enableHotkey");
    // Wh_GetStringSetting returns L"" (never NULL) when the setting doesn't exist
    LPCWSTR lang = Wh_GetStringSetting(L"language");
    if (lang && *lang) {
        if (_wcsicmp(lang, L"en") == 0)
            g_Settings.language = 1;
        else if (_wcsicmp(lang, L"it") == 0)
            g_Settings.language = 2;
        else if (_wcsicmp(lang, L"es") == 0)
            g_Settings.language = 3;
        else if (_wcsicmp(lang, L"fr") == 0)
            g_Settings.language = 4;
        else if (_wcsicmp(lang, L"ru") == 0)
            g_Settings.language = 5;
        else if (_wcsicmp(lang, L"pt") == 0)
            g_Settings.language = 6;
        else if (_wcsicmp(lang, L"de") == 0)
            g_Settings.language = 7;
        else if (_wcsicmp(lang, L"nl") == 0)
            g_Settings.language = 8;
        else if (_wcsicmp(lang, L"pl") == 0)
            g_Settings.language = 9;
        else if (_wcsicmp(lang, L"ro") == 0)
            g_Settings.language = 10;
        else if (_wcsicmp(lang, L"tr") == 0)
            g_Settings.language = 11;
        else
            g_Settings.language = 0;
    } else {
        g_Settings.language = 0; // auto-detect
    }
    Wh_FreeStringSetting(lang);

    // Theme setting: 0=auto, 1=light, 2=dark
    LPCWSTR themeStr = Wh_GetStringSetting(L"theme");
    if (themeStr && *themeStr) {
        if (_wcsicmp(themeStr, L"light") == 0)
            g_Settings.theme = 1;
        else if (_wcsicmp(themeStr, L"dark") == 0)
            g_Settings.theme = 2;
        else
            g_Settings.theme = 0; // auto
    } else {
        g_Settings.theme = 0; // auto
    }
    Wh_FreeStringSetting(themeStr);

    if (g_Settings.refreshInterval > 0 && g_Settings.refreshInterval < 1000)
        g_Settings.refreshInterval = 1000;
}

// ============================================================================
// DPI Scaling
// ============================================================================
static UINT g_dpi = 96;
static int g_ScaledWidth = BASE_WINDOW_WIDTH;
static int g_ScaledHeight = BASE_WINDOW_HEIGHT;
static int g_ScaledFooterHeight = BASE_FOOTER_HEIGHT;
static int g_ScaledNotifyWidth = BASE_NOTIFY_WIDTH;
static int g_ScaledNotifyHeight = BASE_NOTIFY_HEIGHT;
static int g_ScaledIconSize = BASE_ICON_SIZE;
static int g_ScaledHeaderHeight = BASE_HEADER_HEIGHT;
static int g_BorderPenWidth = 1;

static inline int ScaleDpi(int v) { return MulDiv(v, (int)g_dpi, 96); }
static inline int MaxInt(int a, int b) { return (a > b) ? a : b; }
void RecalcDpiMetrics(UINT dpi, int activeProblems = -1) {
    g_dpi = dpi ? dpi : 96;
    g_ScaledWidth = ScaleDpi(BASE_WINDOW_WIDTH);

    // Calcola altezza in base ai problemi (delega a CalculateFlyoutHeight per coerenza)
    if (activeProblems < 0) {
        // Default: nessun problema
        g_ScaledHeight = CalculateFlyoutHeight(0);
    } else {
        g_ScaledHeight = CalculateFlyoutHeight(activeProblems);
    }

    // Footer +5.5% vs original base height (more breathing room for the link text).
    g_ScaledFooterHeight = MulDiv(ScaleDpi(BASE_FOOTER_HEIGHT), 1055, 1000);
    g_ScaledNotifyWidth = ScaleDpi(BASE_NOTIFY_WIDTH);
    g_ScaledNotifyHeight = ScaleDpi(BASE_NOTIFY_HEIGHT);
    g_ScaledIconSize = ScaleDpi(BASE_ICON_SIZE);
    g_ScaledHeaderHeight = ScaleDpi(BASE_HEADER_HEIGHT);
    g_BorderPenWidth = MaxInt(1, ScaleDpi(1));
}
int CalculateFlyoutHeight(int activeProblems) {

    // Keep footer height in sync with RecalcDpiMetrics (+3.5%).
    int footerH = MulDiv(ScaleDpi(BASE_FOOTER_HEIGHT), 1055, 1000);

    // Riduzione globale dell'altezza della finestra del flyout: -13%.
    // Applicata al valore finale e anche alle altezze minime, cosi' ogni
    // percorso (0 problemi / N problemi) resta proporzionato.
    const int kFlyoutHeightPctNum = 87; // 87% dell'altezza originale
    const int kFlyoutHeightPctDen = 100;

    // Altezza minima di base (con o senza rounded corners)
    int minBaseHeight = ScaleDpi(160);
    if (g_Settings.useRoundedCorners) {
        minBaseHeight = ScaleDpi(205);
    }
    minBaseHeight = MulDiv(minBaseHeight, kFlyoutHeightPctNum, kFlyoutHeightPctDen);

    if (activeProblems == 0) {

        // Nessun problema: altezza fissa con descrizione
        int height = ScaleDpi(BASE_HEADER_HEIGHT + BASE_DESCRIPTION_HEIGHT + 10) + footerH;
        height = MulDiv(height, kFlyoutHeightPctNum, kFlyoutHeightPctDen);
        if (height < minBaseHeight)
            height = minBaseHeight;
        return height;

    } else {

        int displayCount =
            (activeProblems < MAX_DISPLAY_PROBLEMS) ? activeProblems : MAX_DISPLAY_PROBLEMS;

        int lineH = ScaleDpi(22);

        int maxRowsPerProblem = 3;

        // Calcoliamo l'altezza basandoci su quante righe effettivamente useremo
        // In mancanza di info sul wrapping qui, usiamo il caso peggiore (3 righe per problema)
        int totalRows = displayCount * maxRowsPerProblem;

        if (activeProblems > MAX_DISPLAY_PROBLEMS) {
            totalRows += 1; // riga extra per "...e altri"
        }

        // Spaziatura tra problemi: 8% in più di lineH tra un problema e l'altro
        int gapBetween = lineH / 12; // ~8% di lineH
        int problemsHeight = totalRows * lineH + (displayCount - 1) * gapBetween;

        int extraHeight = (activeProblems > MAX_DISPLAY_PROBLEMS) ? ScaleDpi(16) : 0;

        // Padding sopra e sotto la zona problemi
        int topPadding = ScaleDpi(12);
        int bottomPadding = ScaleDpi(8);

        int height = ScaleDpi(BASE_HEADER_HEIGHT) + topPadding + problemsHeight + extraHeight +
                     bottomPadding + footerH;

        int minHeight = ScaleDpi(BASE_HEADER_HEIGHT + BASE_MIN_PROBLEMS_HEIGHT) + footerH;
        if (height < minHeight)
            height = minHeight;

        // Riduzione del 13% applicata al risultato finale
        height = MulDiv(height, kFlyoutHeightPctNum, kFlyoutHeightPctDen);

        // Assicura che l'altezza sia almeno quella minima di base
        if (height < minBaseHeight)
            height = minBaseHeight;

        return height;
    }
}

// ============================================================================
// Dark Mode
// ============================================================================
BOOL IsDarkModeEnabled() {
    RegKey hKey;
    DWORD dwValue = 1, dwSize = sizeof(DWORD);
    if (RegOpenKeyExW(HKEY_CURRENT_USER,
                      L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize", 0,
                      KEY_READ, &hKey) == ERROR_SUCCESS) {
        RegQueryValueExW(hKey, L"AppsUseLightTheme", NULL, NULL, (LPBYTE)&dwValue, &dwSize);
    }
    return (dwValue == 0);
}

// Restituisce il dark mode EFFETTIVO combinando l'impostazione "theme" con
// l'auto-rilevamento di Windows: 0=auto (segue Windows), 1=light forzato,
// 2=dark forzato. Prima di questa funzione l'opzione "theme" veniva letta
// dalle impostazioni ma mai applicata ai colori del flyout/notifiche.
static BOOL GetEffectiveDarkMode(void) {
    if (g_Settings.theme == 1)
        return FALSE; // Tema chiaro forzato
    if (g_Settings.theme == 2)
        return TRUE;            // Tema scuro forzato
    return IsDarkModeEnabled(); // Auto: segue Windows
}
// ============================================================================
// Localization
// ============================================================================
typedef enum {
    STR_ACTION_CENTER_TITLE,
    STR_LINK_OPEN_AC,
    STR_NOTIFY_TITLE,
    STR_MENU_TROUBLESHOOT,
    STR_MENU_UPDATE,
    STR_SUBTITLE_ALERT2,
    STR_SUBTITLE_ALERT1,
    STR_NO_PROBLEMS,
    STR_TIP_OK,
    STR_TIP_WARNING,
    STR_TIP_ALERT,
    STR_MSG_FIREWALL,
    STR_MSG_ANTIVIRUS,
    STR_MSG_UPDATE,
    STR_MSG_UAC,
    STR_NOTIFY_MESSAGE,
    STR_NOTIFY_SIMULATED,
    STR_MSG_AUTOUPDATE,
    STR_MSG_ANTISPYWARE,
    STR_MSG_INTERNET,
    STR_MSG_SERVICE,
    STR_MSG_DEFENDER,
    STR_AND_MORE,
    STR_TIP_NO_ISSUES,
    STR_TIP_ISSUES,
    STR_NOTIFY_PROBLEM,
    STR_MSG_SMARTSCREEN,
    STR_MSG_BACKUP,
    STR_MSG_WER,
    STR_MSG_DISK_HEALTH,
    STR_NOTIFY_ACTION,
    STR_TIP_RECOMMENDATION,
    STR_MSG_BATTERY,
    STR_MSG_UPDATE_PENDING,
    STR_MSG_RDP_NLA,
    STR_MSG_BITLOCKER,
    STR_NOTIFY_ACTION_NEW,
    STR_NOTIFY_ACTION_NEW_CRITICAL,
    STR_NOTIFY_ACTION_CRITICAL,
    STR_COUNT
} LocaleStringId;
typedef struct {
    LANGID langId;
    const WCHAR *strings[STR_COUNT];
} LocalePack;
static const LocalePack g_Locales[] = {
    // Inglese (0x0409) - COMPLETO E NATURALE
    {0x0409,
     {::kAC3SharedText[0].title,
      ::kAC3SharedText[0].open,
      ::kAC3SharedText[0].title,
      ::kAC3TextTroubleshooting[0],
      L"Windows Update",
      L"2 important messages",
      ::kAC3SharedText[0].oneImportant,
      ::kAC3SharedText[0].noIssuesBody,
      ::kAC3SharedText[0].title,
      ::kAC3SharedText[0].title,
      ::kAC3SharedText[0].title,
      L"Windows Firewall is turned off.",
      L"Virus protection is off.",
      L"Windows Update is not configured.",
      L"User Account Control is off.",
      L"Click to open Action Center.",
      L"Action Center has detected new issues.",
      L"Windows Update is not set to update automatically.",
      L"Antispyware protection is off.",
      L"Internet security settings need attention.",
      L"Security Center service is not running.",
      L"Windows Defender real-time protection is off.",
      L"...and more",
      ::kAC3SharedText[0].noIssues,
      L"%d issues detected.",
      L"A problem has been detected. Please review your security status.",
      L"SmartScreen is turned off. Apps from the web won't be checked.",
      L"System backup is not configured or not running.",
      L"Windows Error Reporting service is disabled.",
      L"Disk health check recommended.",
      L"Open Action Center to review and fix issues.",
      L"Review your system status",
      L"Battery is low. Connect your device to a power source.",
      L"Windows updates are waiting. Restart your computer to apply them.",
      L"Remote Desktop is enabled without Network Level Authentication.",
      L"The system drive isn't protected by BitLocker.",
      L"Click to see what's new.",
      L"New critical issue detected. Click to review now.",
      L"Critical issue still present. Click to fix it."}},
    // Italiano (0x0410)
    {0x0410,
     {::kAC3SharedText[1].title,
      ::kAC3SharedText[1].open,
      ::kAC3SharedText[1].title,
      ::kAC3TextTroubleshooting[1],
      L"Windows Update",
      L"2 messaggi importanti",
      ::kAC3SharedText[1].oneImportant,
      ::kAC3SharedText[1].noIssuesBody,
      ::kAC3SharedText[1].title,
      ::kAC3SharedText[1].title,
      ::kAC3SharedText[1].title,
      L"Windows Firewall \u00E8 disattivato.",
      L"La protezione antivirus non \u00E8 attiva.",
      L"Windows Update non \u00E8 configurato.",
      L"Il controllo dell'account utente \u00E8 disattivato.",
      L"Fare clic per aprire il Centro operativo.",
      L"Il Centro operativo ha rilevato nuovi problemi.",
      L"Windows Update non \u00E8 impostato per l'aggiornamento automatico.",
      L"La protezione antispyware non \u00E8 attiva.",
      L"Le impostazioni di sicurezza di Internet richiedono attenzione.",
      L"Il servizio Centro sicurezza non \u00E8 in esecuzione.",
      L"La protezione in tempo reale di Windows Defender non \u00E8 attiva.",
      L"...e altri",
      ::kAC3SharedText[1].noIssues,
      L"%d problemi rilevati.",
      L"\u00C8 stato rilevato un problema. Si prega di verificare lo stato di sicurezza del sistema.",
      L"SmartScreen \u00E8 disattivato. Le app dal web non verranno controllate.",
      L"Il backup del sistema non \u00E8 configurato o non \u00E8 in esecuzione.",
      L"Il servizio Segnalazione errori Windows \u00E8 disabilitato.",
      L"Controllo integrit\u00E0 disco consigliato.",
      L"Aprire il Centro operativo per verificare e risolvere i problemi.",
      L"Verifica lo stato del sistema",
      L"Batteria scarica. Collegare il dispositivo all\u2019alimentazione.",
      L"Aggiornamenti Windows in attesa. Riavviare il computer per applicarli.",
      L"Desktop remoto attivo senza Network Level Authentication.",
      L"L'unit\u00E0 di sistema non \u00E8 protetta da BitLocker.",
      L"Fare clic per vedere le novit\u00E0.",
      L"Nuovo problema critico rilevato. Fare clic per verificare subito.",
      L"Problema critico ancora presente. Fare clic per risolverlo."}},
    // Spagnolo (0x040A) - COMPLETO
    {0x040A,
     {::kAC3SharedText[2].title,
      ::kAC3SharedText[2].open,
      ::kAC3SharedText[2].title,
      ::kAC3TextTroubleshooting[2],
      L"Windows Update",
      L"2 mensajes importantes",
      ::kAC3SharedText[2].oneImportant,
      ::kAC3SharedText[2].noIssuesBody,
      ::kAC3SharedText[2].title,
      ::kAC3SharedText[2].title,
      ::kAC3SharedText[2].title,
      L"El Firewall de Windows est\u00E1 desactivado.",
      L"La protecci\u00F3n antivirus est\u00E1 desactivada.",
      L"Windows Update no est\u00E1 configurado.",
      L"El Control de cuentas de usuario est\u00E1 desactivado.",
      L"Haga clic para abrir el Centro de actividades.",
      L"El Centro de actividades ha detectado nuevos problemas.",
      L"Windows Update no est\u00E1 configurado para actualizarse autom\u00E1ticamente.",
      L"La protecci\u00F3n antispyware est\u00E1 desactivada.",
      L"La configuraci\u00F3n de seguridad de Internet necesita atenci\u00F3n.",
      L"El servicio Centro de seguridad no se est\u00E1 ejecutando.",
      L"La protecci\u00F3n en tiempo real de Windows Defender est\u00E1 desactivada.",
      L"...y m\u00E1s",
      ::kAC3SharedText[2].noIssues,
      L"%d problemas detectados.",
      L"Se ha detectado un problema. Revise el estado de seguridad del sistema.",
      L"SmartScreen est\u00E1 desactivado. No se comprobar\u00E1n las aplicaciones de la web.",
      L"La copia de seguridad del sistema no est\u00E1 configurada o no se est\u00E1 ejecutando.",
      L"El servicio de Informe de errores de Windows est\u00E1 deshabilitado.",
      L"Se recomienda comprobar el estado del disco.",
      L"Abra el Centro de actividades para revisar y solucionar los problemas.",
      L"Revise el estado del sistema",
      L"Bater\u00eda baja. Conecte el dispositivo a una fuente de alimentaci\u00f3n.",
      L"Actualizaciones de Windows pendientes. Reinicie el equipo para aplicarlas.",
      L"Escritorio remoto habilitado sin autenticaci\u00F3n de nivel de red.",
      L"La unidad del sistema no est\u00E1 protegida con BitLocker.",
      L"Haga clic para ver las novedades.",
      L"Nuevo problema cr\u00EDtico detectado. Haga clic para revisarlo ahora.",
      L"Problema cr\u00EDtico persistente. Haga clic para solucionarlo."}},
    // Francese (0x040C) - COMPLETO
    {0x040C,
     {::kAC3SharedText[3].title,
      ::kAC3SharedText[3].open,
      ::kAC3SharedText[3].title,
      ::kAC3TextTroubleshooting[3],
      L"Windows Update",
      L"2 messages importants",
      ::kAC3SharedText[3].oneImportant,
      ::kAC3SharedText[3].noIssuesBody,
      ::kAC3SharedText[3].title,
      ::kAC3SharedText[3].title,
      ::kAC3SharedText[3].title,
      L"Le Pare-feu Windows est d\u00E9sactiv\u00E9.",
      L"La protection antivirus est d\u00E9sactiv\u00E9e.",
      L"Windows Update n'est pas configur\u00E9.",
      L"Le Contr\u00F4le de compte d'utilisateur est d\u00E9sactiv\u00E9.",
      L"Cliquez pour ouvrir le Centre d'actions.",
      L"Le Centre d'actions a d\u00E9tect\u00E9 de nouveaux probl\u00E8mes.",
      L"Windows Update n'est pas configur\u00E9 pour les mises \u00E0 jour automatiques.",
      L"La protection anti-logiciels espions est d\u00E9sactiv\u00E9e.",
      L"Les param\u00E8tres de s\u00E9curit\u00E9 Internet n\u00E9cessitent une attention.",
      L"Le service Centre de s\u00E9curit\u00E9 n'est pas en cours d'ex\u00E9cution.",
      L"La protection en temps r\u00E9el de Windows Defender est d\u00E9sactiv\u00E9e.",
      L"...et plus",
      ::kAC3SharedText[3].noIssues,
      L"%d probl\u00E8mes d\u00E9tect\u00E9s.",
      L"Un probl\u00E8me a \u00E9t\u00E9 d\u00E9tect\u00E9. Veuillez v\u00E9rifier l'\u00E9tat de s\u00E9curit\u00E9.",
      L"SmartScreen est d\u00E9sactiv\u00E9. Les applications web ne seront pas v\u00E9rifi\u00E9es.",
      L"La sauvegarde du syst\u00E8me n'est pas configur\u00E9e ou n'est pas en cours d'ex\u00E9cution.",
      L"Le service Rapport d'erreurs Windows est d\u00E9sactiv\u00E9.",
      L"V\u00E9rification de l'int\u00E9grit\u00E9 du disque recommand\u00E9e.",
      L"Ouvrez le Centre d'actions pour v\u00E9rifier et r\u00E9soudre les probl\u00E8mes.",
      L"V\u00E9rifiez l'\u00E9tat du syst\u00E8me",
      L"Batterie faible. Branchez l\u2019appareil \u00E0 une source d\u2019alimentation.",
      L"Des mises \u00E0 jour Windows sont en attente. Red\u00E9marrez pour les appliquer.",
      L"Le Bureau \u00E0 distance est activ\u00E9 sans authentification au niveau du r\u00E9seau.",
      L"Le lecteur syst\u00E8me n'est pas prot\u00E9g\u00E9 par BitLocker.",
      L"Cliquez pour voir les nouveaut\u00E9s.",
      L"Nouveau probl\u00E8me critique d\u00E9tect\u00E9. Cliquez pour v\u00E9rifier maintenant.",
      L"Probl\u00E8me critique toujours pr\u00E9sent. Cliquez pour le r\u00E9soudre."}},
    // Russo (0x0419) - COMPLETO
    {0x0419,
     {::kAC3SharedText[4].title,
      ::kAC3SharedText[4].open,
      ::kAC3SharedText[4].title,
      ::kAC3TextTroubleshooting[4],
      L"\u0426\u0435\u043D\u0442\u0440 \u043E\u0431\u043D\u043E\u0432\u043B\u0435\u043D\u0438\u0439",
      L"2 \u0432\u0430\u0436\u043D\u044B\u0445 \u0441\u043E\u043E\u0431\u0449\u0435\u043D\u0438\u044F",
      ::kAC3SharedText[4].oneImportant,
      ::kAC3SharedText[4].noIssuesBody,
      ::kAC3SharedText[4].title,
      ::kAC3SharedText[4].title,
      ::kAC3SharedText[4].title,
      L"\u0411\u0440\u0435\u043D\u0434\u043C\u0430\u0443\u044D\u0440 Windows \u043E\u0442\u043A\u043B\u044E\u0447\u0435\u043D.",
      L"\u0410\u043D\u0442\u0438\u0432\u0438\u0440\u0443\u0441\u043D\u0430\u044F \u0437\u0430\u0449\u0438\u0442\u0430 \u043E\u0442\u043A\u043B\u044E\u0447\u0435\u043D\u0430.",
      L"Windows Update \u043D\u0435 \u043D\u0430\u0441\u0442\u0440\u043E\u0435\u043D.",
      L"\u041A\u043E\u043D\u0442\u0440\u043E\u043B\u044C \u0443\u0447\u0435\u0442\u043D\u044B\u0445 \u0437\u0430\u043F\u0438\u0441\u0435\u0439 \u043E\u0442\u043A\u043B\u044E\u0447\u0435\u043D.",
      L"\u041D\u0430\u0436\u043C\u0438\u0442\u0435, \u0447\u0442\u043E\u0431\u044B \u043E\u0442\u043A\u0440\u044B\u0442\u044C \u0426\u0435\u043D\u0442\u0440 \u0434\u0435\u0439\u0441\u0442\u0432\u0438\u0439.",
      L"\u0426\u0435\u043D\u0442\u0440 \u0434\u0435\u0439\u0441\u0442\u0432\u0438\u0439 \u043E\u0431\u043D\u0430\u0440\u0443\u0436\u0438\u043B \u043D\u043E\u0432\u044B\u0435 \u043F\u0440\u043E\u0431\u043B\u0435\u043C\u044B.",
      L"Windows Update \u043D\u0435 \u043D\u0430\u0441\u0442\u0440\u043E\u0435\u043D \u043D\u0430 \u0430\u0432\u0442\u043E\u043C\u0430\u0442\u0438\u0447\u0435\u0441\u043A\u043E\u0435 \u043E\u0431\u043D\u043E\u0432\u043B\u0435\u043D\u0438\u0435.",
      L"\u0410\u043D\u0442\u0438\u0448\u043F\u0438\u043E\u043D\u0441\u043A\u0430\u044F \u0437\u0430\u0449\u0438\u0442\u0430 \u043E\u0442\u043A\u043B\u044E\u0447\u0435\u043D\u0430.",
      L"\u041D\u0430\u0441\u0442\u0440\u043E\u0439\u043A\u0438 \u0431\u0435\u0437\u043E\u043F\u0430\u0441\u043D\u043E\u0441\u0442\u0438 \u0418\u043D\u0442\u0435\u0440\u043D\u0435\u0442\u0430 \u0442\u0440\u0435\u0431\u0443\u044E\u0442 \u0432\u043D\u0438\u043C\u0430\u043D\u0438\u044F.",
      L"\u0421\u043B\u0443\u0436\u0431\u0430 \u0426\u0435\u043D\u0442\u0440\u0430 \u0431\u0435\u0437\u043E\u043F\u0430\u0441\u043D\u043E\u0441\u0442\u0438 \u043D\u0435 \u0437\u0430\u043F\u0443\u0449\u0435\u043D\u0430.",
      L"\u0417\u0430\u0449\u0438\u0442\u0430 \u0432 \u0440\u0435\u0430\u043B\u044C\u043D\u043E\u043C \u0432\u0440\u0435\u043C\u0435\u043D\u0438 Windows Defender \u043E\u0442\u043A\u043B\u044E\u0447\u0435\u043D\u0430.",
      L"... \u0438 \u0434\u0440\u0443\u0433\u0438\u0435",
      ::kAC3SharedText[4].noIssues,
      L"\u041E\u0431\u043D\u0430\u0440\u0443\u0436\u0435\u043D\u043E %d \u043F\u0440\u043E\u0431\u043B\u0435\u043C",
      L"\u041E\u0431\u043D\u0430\u0440\u0443\u0436\u0435\u043D\u0430 \u043F\u0440\u043E\u0431\u043B\u0435\u043C\u0430. \u041F\u0440\u043E\u0432\u0435\u0440\u044C\u0442\u0435 \u0441\u043E\u0441\u0442\u043E\u044F\u043D\u0438\u0435 \u0431\u0435\u0437\u043E\u043F\u0430\u0441\u043D\u043E\u0441\u0442\u0438 \u0441\u0438\u0441\u0442\u0435\u043C\u044B.",
      L"SmartScreen \u043E\u0442\u043A\u043B\u044E\u0447\u0451\u043D. \u041F\u0440\u0438\u043B\u043E\u0436\u0435\u043D\u0438\u044F \u0438\u0437 \u0438\u043D\u0442\u0435\u0440\u043D\u0435\u0442\u0430 \u043D\u0435 \u0431\u0443\u0434\u0443\u0442 \u043F\u0440\u043E\u0432\u0435\u0440\u044F\u0442\u044C\u0441\u044F.",
      L"\u0420\u0435\u0437\u0435\u0440\u0432\u043D\u043E\u0435 \u043A\u043E\u043F\u0438\u0440\u043E\u0432\u0430\u043D\u0438\u0435 \u0441\u0438\u0441\u0442\u0435\u043C\u044B \u043D\u0435 \u043D\u0430\u0441\u0442\u0440\u043E\u0435\u043D\u043E \u0438\u043B\u0438 \u043D\u0435 \u0432\u044B\u043F\u043E\u043B\u043D\u044F\u0435\u0442\u0441\u044F.",
      L"\u0421\u043B\u0443\u0436\u0431\u0430 \u043E\u0442\u0447\u0451\u0442\u0430\u043F\u0430 \u043E\u0431 \u043E\u0448\u0438\u0431\u043A\u0430\u0445 Windows \u043E\u0442\u043A\u043B\u044E\u0447\u0435\u043D\u0430.",
      L"\u0420\u0435\u043A\u043E\u043C\u0435\u043D\u0434\u0443\u0435\u0442\u0441\u044F \u043F\u0440\u043E\u0432\u0435\u0440\u0438\u0442\u044C \u0441\u043E\u0441\u0442\u043E\u044F\u043D\u0438\u0435 \u0434\u0438\u0441\u043A\u0430.",
      L"\u041E\u0442\u043A\u0440\u043E\u0439\u0442\u0435 \u0426\u0435\u043D\u0442\u0440 \u0434\u0435\u0439\u0441\u0442\u0432\u0438\u0439 \u0434\u043B\u044F \u043F\u0440\u043E\u0432\u0435\u0440\u043A\u0438 \u0438 \u0443\u0441\u0442\u0440\u0430\u043D\u0435\u043D\u0438\u044F \u043F\u0440\u043E\u0431\u043B\u0435\u043C.",
      L"\u041F\u0440\u043E\u0432\u0435\u0440\u044C\u0442\u0435 \u0441\u043E\u0441\u0442\u043E\u044F\u043D\u0438\u0435 \u0441\u0438\u0441\u0442\u0435\u043C\u044B",
      L"\u0417\u0430\u0440\u044F\u0434 \u0431\u0430\u0442\u0430\u0440\u0435\u0438 \u043D\u0438\u0437\u043A\u0438\u0439. \u041F\u043E\u0434\u043A\u043B\u044E\u0447\u0438\u0442\u0435 \u0443\u0441\u0442\u0440\u043E\u0439\u0441\u0442\u0432\u043E \u043A \u0438\u0441\u0442\u043E\u0447\u043D\u0438\u043A\u0443 \u043F\u0438\u0442\u0430\u043D\u0438\u044F.",
      L"\u041E\u0436\u0438\u0434\u0430\u044E\u0442\u0441\u044F \u043E\u0431\u043D\u043E\u0432\u043B\u0435\u043D\u0438\u044F Windows. \u041F\u0435\u0440\u0435\u0437\u0430\u0433\u0440\u0443\u0437\u0438\u0442\u0435 \u043A\u043E\u043C\u043F\u044C\u044E\u0442\u0435\u0440 \u0434\u043B\u044F \u0438\u0445 \u043F\u0440\u0438\u043C\u0435\u043D\u0435\u043D\u0438\u044F.",
      L"\u0423\u0434\u0430\u043B\u0451\u043D\u043D\u044B\u0439 \u0440\u0430\u0431\u043E\u0447\u0438\u0439 \u0441\u0442\u043E\u043B \u0432\u043A\u043B\u044E\u0447\u0451\u043D \u0431\u0435\u0437 \u043F\u0440\u043E\u0432\u0435\u0440\u043A\u0438 \u043F\u043E\u0434\u043B\u0438\u043D\u043D\u043E\u0441\u0442\u0438 \u043D\u0430 \u0443\u0440\u043E\u0432\u043D\u0435 \u0441\u0435\u0442\u0438 (NLA).",
      L"\u0421\u0438\u0441\u0442\u0435\u043C\u043D\u044B\u0439 \u0434\u0438\u0441\u043A \u043D\u0435 \u0437\u0430\u0449\u0438\u0449\u0451\u043D \u0448\u0438\u0444\u0440\u043E\u0432\u0430\u043D\u0438\u0435\u043C BitLocker.",
      L"\u041D\u0430\u0436\u043C\u0438\u0442\u0435, \u0447\u0442\u043E\u0431\u044B \u0443\u0437\u043D\u0430\u0442\u044C \u043F\u043E\u0434\u0440\u043E\u0431\u043D\u043E\u0441\u0442\u0438.",
      L"\u041E\u0431\u043D\u0430\u0440\u0443\u0436\u0435\u043D\u0430 \u043D\u043E\u0432\u0430\u044F \u043A\u0440\u0438\u0442\u0438\u0447\u0435\u0441\u043A\u0430\u044F \u043F\u0440\u043E\u0431\u043B\u0435\u043C\u0430. \u041D\u0430\u0436\u043C\u0438\u0442\u0435, \u0447\u0442\u043E\u0431\u044B \u043F\u0440\u043E\u0432\u0435\u0440\u0438\u0442\u044C \u0441\u0435\u0439\u0447\u0430\u0441.",
      L"\u041A\u0440\u0438\u0442\u0438\u0447\u0435\u0441\u043A\u0430\u044F \u043F\u0440\u043E\u0431\u043B\u0435\u043C\u0430 \u0432\u0441\u0451 \u0435\u0449\u0451 \u0430\u043A\u0442\u0443\u0430\u043B\u044C\u043D\u0430. \u041D\u0430\u0436\u043C\u0438\u0442\u0435, \u0447\u0442\u043E\u0431\u044B \u0438\u0441\u043F\u0440\u0430\u0432\u0438\u0442\u044C."}},
    {0x0816,
     {::kAC3SharedText[5].title,
      ::kAC3SharedText[5].open,
      ::kAC3SharedText[5].title,
      ::kAC3TextTroubleshooting[5],
      L"Windows Update",
      L"2 mensagens importantes",
      ::kAC3SharedText[5].oneImportant,
      ::kAC3SharedText[5].noIssuesBody,
      ::kAC3SharedText[5].title,
      ::kAC3SharedText[5].title,
      ::kAC3SharedText[5].title,
      L"A Firewall do Windows est\u00E1 desativada.",
      L"A prote\u00E7\u00E3o antiv\u00EDrus est\u00E1 desativada.",
      L"O Windows Update n\u00E3o est\u00E1 configurado.",
      L"O Controlo de Conta de Utilizador est\u00E1 desativado.",
      L"Clique para abrir o Centro de A\u00E7\u00E3o.",
      L"O Centro de A\u00E7\u00E3o detetou novos problemas.",
      L"O Windows Update n\u00E3o est\u00E1 configurado para atualizar automaticamente.",
      L"A prote\u00E7\u00E3o antisspyware est\u00E1 desativada.",
      L"As defini\u00E7\u00F5es de seguran\u00E7a da Internet precisam de aten\u00E7\u00E3o.",
      L"O servi\u00E7o Centro de Seguran\u00E7a n\u00E3o est\u00E1 em execu\u00E7\u00E3o.",
      L"A prote\u00E7\u00E3o em tempo real do Windows Defender est\u00E1 desativada.",
      L"...e mais",
      ::kAC3SharedText[5].noIssues,
      L"%d problemas detetados.",
      L"Foi detetado um problema. Reveja o estado de seguran\u00E7a do sistema.",
      L"O SmartScreen est\u00E1 desativado. As aplica\u00E7\u00F5es da Web n\u00E3o ser\u00E3o verificadas.",
      L"A c\u00F3pia de seguran\u00E7a do sistema n\u00E3o est\u00E1 configurada ou n\u00E3o est\u00E1 em execu\u00E7\u00E3o.",
      L"O servi\u00E7o de Relato de Erros do Windows est\u00E1 desativado.",
      L"Recomenda-se a verifica\u00E7\u00E3o do estado do disco.",
      L"Abra o Centro de A\u00E7\u00E3o para rever e corrigir problemas.",
      L"Reveja o estado do sistema",
      L"Bateria fraca. Ligue o dispositivo a uma fonte de alimenta\u00E7\u00E3o.",
      L"Atualiza\u00E7\u00F5es do Windows pendentes. Reinicie o computador para as aplicar.",
      L"O Ambiente de Trabalho Remoto est\u00E1 ativado sem Autentica\u00E7\u00E3o ao N\u00EDvel de Rede.",
      L"A unidade de sistema n\u00E3o est\u00E1 protegida com BitLocker.",
      L"Clique para ver as novidades.",
      L"Novo problema cr\u00EDtico detetado. Clique para rever agora.",
      L"Problema cr\u00EDtico ainda presente. Clique para o resolver."}},
    {0x0407,
     {::kAC3SharedText[6].title,
      ::kAC3SharedText[6].open,
      ::kAC3SharedText[6].title,
      ::kAC3TextTroubleshooting[6],
      L"Windows Update",
      L"2 wichtige Meldungen",
      ::kAC3SharedText[6].oneImportant,
      ::kAC3SharedText[6].noIssuesBody,
      ::kAC3SharedText[6].title,
      ::kAC3SharedText[6].title,
      ::kAC3SharedText[6].title,
      L"Die Windows-Firewall ist deaktiviert.",
      L"Der Virenschutz ist deaktiviert.",
      L"Windows Update ist nicht konfiguriert.",
      L"Die Benutzerkontensteuerung ist deaktiviert.",
      L"Klicken Sie, um das Aktionscenter zu \u00F6ffnen.",
      L"Das Aktionscenter hat neue Probleme erkannt.",
      L"Windows Update ist nicht f\u00FCr die automatische Aktualisierung festgelegt.",
      L"Der Antispywareschutz ist deaktiviert.",
      L"Die Internetsicherheitseinstellungen erfordern Aufmerksamkeit.",
      L"Der Dienst Sicherheitscenter wird nicht ausgef\u00FChrt.",
      L"Der Echtzeitschutz von Windows Defender ist deaktiviert.",
      L"...und mehr",
      ::kAC3SharedText[6].noIssues,
      L"%d Probleme erkannt.",
      L"Es wurde ein Problem erkannt. Bitte \u00FCberpr\u00FCfen Sie den Sicherheitsstatus.",
      L"Der SmartScreen ist deaktiviert. Apps aus dem Web werden nicht \u00FCberpr\u00FCft.",
      L"Die Systemssicherung ist nicht konfiguriert oder nicht aktiv.",
      L"Der Dienst Windows-Fehlerberichterstattung ist deaktiviert.",
      L"\u00DCberpr\u00FCfung der Festplattenintegrit\u00E4t empfohlen.",
      L"\u00D6ffnen Sie das Aktionscenter, um Probleme zu \u00FCberpr\u00FCfen und zu beheben.",
      L"\u00DCberpr\u00FCfen Sie den Systemstatus",
      L"Der Akku ist schwach. Schlie\u00DFen Sie das Ger\u00E4t an eine Stromquelle an.",
      L"Windows-Updates stehen aus. Starten Sie den Computer neu, um sie anzuwenden.",
      L"Remotedesktop ist ohne Authentifizierung auf Netzwerkebene aktiviert.",
      L"Das Systemlaufwerk ist nicht durch BitLocker gesch\u00FCtzt.",
      L"Klicken Sie, um zu sehen, was neu ist.",
      L"Neues kritisches Problem erkannt. Klicken Sie, um es jetzt zu \u00FCberpr\u00FCfen.",
      L"Kritisches Problem besteht weiterhin. Klicken Sie, um es zu beheben."}},
    // Olandese (0x0413) - COMPLETO
    {0x0413,
     {::kAC3SharedText[7].title,
      ::kAC3SharedText[7].open,
      ::kAC3SharedText[7].title,
      ::kAC3TextTroubleshooting[7],
      L"Windows Update",
      L"2 belangrijke berichten",
      ::kAC3SharedText[7].oneImportant,
      ::kAC3SharedText[7].noIssuesBody,
      ::kAC3SharedText[7].title,
      ::kAC3SharedText[7].title,
      ::kAC3SharedText[7].title,
      L"Windows Firewall is uitgeschakeld.",
      L"Virusbeveiliging is uitgeschakeld.",
      L"Windows Update is niet geconfigureerd.",
      L"Gebruikersaccountbeheer is uitgeschakeld.",
      L"Klik om het Actiecentrum te openen.",
      L"Het Actiecentrum heeft nieuwe problemen gedetecteerd.",
      L"Windows Update is niet ingesteld op automatisch bijwerken.",
      L"Anti-spywarebeveiliging is uitgeschakeld.",
      L"De internetbeveiligingsinstellingen vragen uw aandacht.",
      L"De service Beveiligingscentrum wordt niet uitgevoerd.",
      L"De real-timebeveiliging van Windows Defender is uitgeschakeld.",
      L"...en meer",
      ::kAC3SharedText[7].noIssues,
      L"%d problemen gedetecteerd.",
      L"Er is een probleem gedetecteerd. Controleer de beveiligingsstatus van uw systeem.",
      L"SmartScreen is uitgeschakeld. Apps van internet worden niet gecontroleerd.",
      L"Systeemback-up is niet geconfigureerd of wordt niet uitgevoerd.",
      L"De service Windows Foutrapportage is uitgeschakeld.",
      L"Controle van de schijfstatus aanbevolen.",
      L"Open het Actiecentrum om problemen te bekijken en op te lossen.",
      L"Controleer de systeemstatus",
      L"De batterij is bijna leeg. Sluit het apparaat aan op een voedingsbron.",
      L"Windows-updates wachten. Start de computer opnieuw op om ze toe te passen.",
      L"Extern bureaublad is ingeschakeld zonder verificatie op netwerkniveau.",
      L"Het systeemstation is niet beveiligd met BitLocker.",
      L"Klik om te zien wat er nieuw is.",
      L"Nieuw kritiek probleem gedetecteerd. Klik om het nu te bekijken.",
      L"Kritiek probleem nog steeds aanwezig. Klik om het op te lossen."}},
    // Polacco (0x0415) - COMPLETO
    {0x0415,
     {::kAC3SharedText[8].title,
      ::kAC3SharedText[8].open,
      ::kAC3SharedText[8].title,
      ::kAC3TextTroubleshooting[8],
      L"Aktualizacje Windows",
      L"2 wa\u017Cne komunikaty",
      ::kAC3SharedText[8].oneImportant,
      ::kAC3SharedText[8].noIssuesBody,
      ::kAC3SharedText[8].title,
      ::kAC3SharedText[8].title,
      ::kAC3SharedText[8].title,
      L"Zapora systemu Windows jest wy\u0142\u0105czona.",
      L"Ochrona antywirusowa jest wy\u0142\u0105czona.",
      L"Aktualizacje Windows nie s\u0105 skonfigurowane.",
      L"Kontrola konta u\u017Cytkownika jest wy\u0142\u0105czona.",
      L"Kliknij, aby otworzy\u0107 Centrum akcji.",
      L"Centrum akcji wykry\u0142o nowe problemy.",
      L"Aktualizacje Windows nie s\u0105 ustawione na automatyczne aktualizowanie.",
      L"Ochrona antyspyware jest wy\u0142\u0105czona.",
      L"Ustawienia zabezpiecze\u0144 internetowych wymagaj\u0105 uwagi.",
      L"Us\u0142uga Centrum zabezpiecze\u0144 nie jest uruchomiona.",
      L"Ochrona w czasie rzeczywistym w programie Windows Defender jest wy\u0142\u0105czona.",
      L"...i wi\u0119cej",
      ::kAC3SharedText[8].noIssues,
      L"Wykryto %d problem\u00F3w.",
      L"Wykryto problem. Sprawd\u017A stan zabezpiecze\u0144 systemu.",
      L"Funkcja SmartScreen jest wy\u0142\u0105czona. Aplikacje z sieci nie b\u0119d\u0105 sprawdzane.",
      L"Kopia zapasowa systemu nie jest skonfigurowana lub nie jest uruchomiona.",
      L"Us\u0142uga Raportowanie b\u0142\u0119d\u00F3w systemu Windows jest wy\u0142\u0105czona.",
      L"Zalecane sprawdzenie stanu dysku.",
      L"Otw\u00F3rz Centrum akcji, aby przejrze\u0107 i rozwi\u0105za\u0107 problemy.",
      L"Sprawd\u017A stan systemu",
      L"Poziom baterii jest niski. Pod\u0142\u0105cz urz\u0105dzenie do \u017Ar\u00F3d\u0142a zasilania.",
      L"Aktualizacje systemu Windows oczekuj\u0105. Uruchom ponownie komputer, aby je zastosowa\u0107.",
      L"Pulpit zdalny jest w\u0142\u0105czony bez uwierzytelniania na poziomie sieci.",
      L"Dysk systemowy nie jest chroniony przez funkcj\u0119 BitLocker.",
      L"Kliknij, aby zobaczy\u0107 nowo\u015Bci.",
      L"Wykryto nowy problem krytyczny. Kliknij, aby sprawdzi\u0107 teraz.",
      L"Krytyczny problem nadal wyst\u0119puje. Kliknij, aby go naprawi\u0107."}},
    // Rumeno (0x0418) - COMPLETO
    {0x0418,
     {::kAC3SharedText[9].title,
      ::kAC3SharedText[9].open,
      ::kAC3SharedText[9].title,
      ::kAC3TextTroubleshooting[9],
      L"Windows Update",
      L"2 mesaje importante",
      ::kAC3SharedText[9].oneImportant,
      ::kAC3SharedText[9].noIssuesBody,
      ::kAC3SharedText[9].title,
      ::kAC3SharedText[9].title,
      ::kAC3SharedText[9].title,
      L"Paravanul de protec\u021Bie Windows este dezactivat.",
      L"Protec\u021Bia antivirus este dezactivat\u0103.",
      L"Windows Update nu este configurat.",
      L"Controlul conturilor de utilizator este dezactivat.",
      L"Face\u021Bi clic pentru a deschide Centrul de ac\u021Biune.",
      L"Centrul de ac\u021Biune a detectat probleme noi.",
      L"Windows Update nu este setat s\u0103 se actualizeze automat.",
      L"Protec\u021Bia anti-spyware este dezactivat\u0103.",
      L"Set\u0103rile de securitate pentru internet necesit\u0103 aten\u021Bie.",
      L"Serviciul Centru de securitate nu ruleaz\u0103.",
      L"Protec\u021Bia \u00EEn timp real din Windows Defender este dezactivat\u0103.",
      L"...\u0219i altele",
      ::kAC3SharedText[9].noIssues,
      L"S-au detectat %d probleme.",
      L"A fost detectat\u0103 o problem\u0103. Verifica\u021Bi starea de securitate a sistemului.",
      L"SmartScreen este dezactivat. Aplica\u021Biile de pe internet nu vor fi verificate.",
      L"Copierea de rezerv\u0103 a sistemului nu este configurat\u0103 sau nu ruleaz\u0103.",
      L"Serviciul Raportare erori Windows este dezactivat.",
      L"Se recomand\u0103 verificarea st\u0103rii discului.",
      L"Deschide\u021Bi Centrul de ac\u021Biune pentru a verifica \u0219i remedia problemele.",
      L"Verifica\u021Bi starea sistemului",
      L"Bateria este sc\u0103zut\u0103. Conecta\u021Bi dispozitivul la o surs\u0103 de alimentare.",
      L"Actualiz\u0103ri Windows \u00EEn a\u0219teptare. Reporni\u021Bi computerul pentru a le aplica.",
      L"Desktopul la distan\u021B\u0103 este activat f\u0103r\u0103 autentificare la nivel de re\u021Bea.",
      L"Unitatea de sistem nu este protejat\u0103 de BitLocker.",
      L"Face\u021Bi clic pentru a vedea nout\u0103\u021Bile.",
      L"A fost detectat\u0103 o nou\u0103 problem\u0103 critic\u0103. Face\u021Bi clic pentru a o examina acum.",
      L"Problema critic\u0103 este \u00EEnc\u0103 prezent\u0103. Face\u021Bi clic pentru a o remedia."}},
    // Turco (0x041F) - COMPLETO - autentico Windows 7/8.1 turco
    {0x041F,
     {::kAC3SharedText[10].title,
      ::kAC3SharedText[10].open,
      ::kAC3SharedText[10].title,
      ::kAC3TextTroubleshooting[10],
      L"Windows Update",
      L"2 \u00F6nemli ileti",
      ::kAC3SharedText[10].oneImportant,
      ::kAC3SharedText[10].noIssuesBody,
      ::kAC3SharedText[10].title,
      ::kAC3SharedText[10].title,
      ::kAC3SharedText[10].title,
      L"Windows G\u00FCvenlik Duvar\u0131 kapat\u0131ld\u0131.",
      L"Vir\u00FCsten koruma kapat\u0131ld\u0131.",
      L"Windows Update yap\u0131land\u0131r\u0131lmad\u0131.",
      L"Kullan\u0131c\u0131 Hesab\u0131 Denetimi kapat\u0131ld\u0131.",
      L"Eylem Merkezi'ni a\u00E7mak i\u00E7in t\u0131klay\u0131n.",
      L"Eylem Merkezi yeni sorunlar alg\u0131lad\u0131.",
      L"Windows Update otomatik g\u00FCncelle\u015Ftirme olarak ayarlanmad\u0131.",
      L"Casus yaz\u0131l\u0131mdan koruma kapat\u0131ld\u0131.",
      L"\u0130nternet g\u00FCvenli\u011Fi ayarlar\u0131nda dikkat edilmesi gerekenler var.",
      L"G\u00FCvenlik Merkezi hizmeti \u00E7al\u0131\u015Fm\u0131yor.",
      L"Windows Defender ger\u00E7ek zamanl\u0131 korumas\u0131 kapat\u0131ld\u0131.",
      L"...ve daha fazlas\u0131",
      ::kAC3SharedText[10].noIssues,
      L"%d sorun alg\u0131land\u0131.",
      L"Bir sorun alg\u0131land\u0131. L\u00FCtfen g\u00FCvenlik durumunuzu g\u00F6zden ge\u00E7irin.",
      L"SmartScreen kapat\u0131ld\u0131. Web'den al\u0131nan uygulamalar denetlenmeyecek.",
      L"Sistem yedeklemesi yap\u0131land\u0131r\u0131lmad\u0131 veya \u00E7al\u0131\u015Fm\u0131yor.",
      L"Windows Hata Bildirimi hizmeti devre d\u0131\u015F\u0131 b\u0131rak\u0131ld\u0131.",
      L"Disk durumu denetimi \u00F6nerilir.",
      L"Sorunlar\u0131 incelemek ve d\u00FCzeltmek i\u00E7in Eylem Merkezi'ni a\u00E7\u0131n.",
      L"Sistem durumunuzu g\u00F6zden ge\u00E7irin",
      L"Pil zay\u0131f. Cihaz\u0131n\u0131z\u0131 bir g\u00FC\u00E7 kayna\u011F\u0131na ba\u011Flay\u0131n.",
      L"Windows g\u00FCncelle\u015Ftirmeleri bekliyor. Bunlar\u0131 uygulamak i\u00E7in bilgisayar\u0131n\u0131z\u0131 yeniden ba\u015Flat\u0131n.",
      L"Uzak Masa\u00FCst\u00FC, A\u011F D\u00FCzeyi Kimlik Do\u011Frulamas\u0131 olmadan etkinle\u015Ftirildi.",
      L"Sistem s\u00FCr\u00FCc\u00FCs\u00FC BitLocker ile korunmuyor.",
      L"Yenilikleri g\u00F6rmek i\u00E7in t\u0131klay\u0131n.",
      L"Yeni kritik sorun alg\u0131land\u0131. \u015Eimdi incelemek i\u00E7in t\u0131klay\u0131n.",
      L"Kritik sorun h\u00E2l\u00E2 mevcut. D\u00FCzeltmek i\u00E7in t\u0131klay\u0131n."}},
};
static const LocalePack *g_CurrentLocalePack = &g_Locales[0];
#define LOC(id) (g_CurrentLocalePack->strings[id])
static const LocalePack *FindLocalePack(LANGID langId) {
    LANGID primaryLang = PRIMARYLANGID(langId);
    for (size_t i = 0; i < ARRAYSIZE(g_Locales); ++i) {
        if (g_Locales[i].langId == langId)
            return &g_Locales[i];
    }
    for (size_t i = 0; i < ARRAYSIZE(g_Locales); ++i) {
        if (PRIMARYLANGID(g_Locales[i].langId) == primaryLang)
            return &g_Locales[i];
    }
    return &g_Locales[0];
}

// ============================================================================
// Problem Types
// ============================================================================
enum ProblemType {
    PROB_NONE = 0,
    PROB_FIREWALL = 1,
    PROB_AUTOUPDATE,
    PROB_ANTIVIRUS,
    PROB_ANTISPYWARE,
    PROB_INTERNET,
    PROB_UAC,
    PROB_SERVICE,
    PROB_DEFENDER_RT,
    PROB_SMARTSCREEN,
    PROB_BACKUP,
    PROB_WER,
    PROB_DISK_HEALTH,
    PROB_BATTERY,
    PROB_UPDATE_PENDING,
    PROB_RDP_NLA,
    PROB_BITLOCKER
};

// ============================================================================
// MSDT Diagnostic Packs (with fallback to generic troubleshooter)
// ============================================================================

// Verifica se un diagnostic pack MSDT esiste sul sistema corrente prima di
// invocarlo. I pack vivono in %SystemRoot%\diagnostics\system\<PackId>.
// Se il pack non c'e' (rimosso in build piu' recenti, o SKU diverso),
// OpenMsdtDiagnostic ricade sullo shell folder generico dei troubleshooter,
// esattamente come fa gia' OpenProblemAction per i problemi non mappati.
static BOOL IsMsdtPackAvailable(const WCHAR *packId) {
    WCHAR path[MAX_PATH];
    WCHAR sysRoot[MAX_PATH];
    if (!GetEnvironmentVariableW(L"SystemRoot", sysRoot, MAX_PATH)) {
        StringCchCopyW(sysRoot, MAX_PATH, L"C:\\Windows");
    }
    StringCchPrintfW(path, MAX_PATH, L"%s\\diagnostics\\system\\%s", sysRoot, packId);
    DWORD attrs = GetFileAttributesW(path);
    return (attrs != INVALID_FILE_ATTRIBUTES) && (attrs & FILE_ATTRIBUTE_DIRECTORY);
}

static void OpenGenericTroubleshooter(void) {
    SHELLEXECUTEINFOW sei = {sizeof(sei)};
    sei.fMask = SEE_MASK_FLAG_NO_UI | SEE_MASK_INVOKEIDLIST;
    sei.lpVerb = L"open";
    sei.lpFile = L"explorer.exe";
    sei.lpParameters = L"shell:::{C58C4893-3BE0-4B45-ABB5-A63E4B8C8651}";
    sei.nShow = SW_SHOWNORMAL;

    if (!ShellExecuteExW(&sei)) {
        Wh_Log(L"Troubleshooting shell command failed, using fallback");
        ShellExecuteW(NULL, L"open", L"control.exe", L"/name Microsoft.Troubleshooting", NULL,
                      SW_SHOWNORMAL);
    }
}

// Lancia un diagnostic pack MSDT specifico se disponibile, altrimenti ricade
// sull'elenco troubleshooter generico (stesso comportamento del ramo
// "ALL OTHER PROBLEMS" gia' presente in OpenProblemAction).
static void OpenMsdtDiagnostic(const WCHAR *packId) {
    if (IsMsdtPackAvailable(packId)) {
        WCHAR sysDir[MAX_PATH];
        WCHAR msdtPath[MAX_PATH];
        WCHAR params[64];
        UINT len = GetSystemDirectoryW(sysDir, MAX_PATH);
        if (len > 0 && len < MAX_PATH) {
            StringCchCopyW(msdtPath, MAX_PATH, sysDir);
            StringCchCatW(msdtPath, MAX_PATH, L"\\msdt.exe");
        } else {
            StringCchCopyW(msdtPath, MAX_PATH, L"msdt.exe");
        }
        StringCchPrintfW(params, ARRAYSIZE(params), L"-id %s", packId);

        SHELLEXECUTEINFOW sei = {sizeof(sei)};
        sei.fMask = SEE_MASK_FLAG_NO_UI;
        sei.lpVerb = L"open";
        sei.lpFile = msdtPath;
        sei.lpParameters = params;
        sei.nShow = SW_SHOWNORMAL;

        if (ShellExecuteExW(&sei)) {
            return; // successo
        }
        Wh_Log(L"msdt.exe -id %s failed to launch, falling back to generic troubleshooter", packId);
    } else {
        Wh_Log(L"MSDT pack %s not available on this system, falling back", packId);
    }
    OpenGenericTroubleshooter();
}

// ============================================================================
// Open Problem Action (Firewall or Troubleshooting)
// ============================================================================
void OpenProblemAction(int problemType) {

    // ONLY firewall opens directly the settings
    if (problemType == PROB_FIREWALL) {
        SHELLEXECUTEINFOW sei = {sizeof(sei)};
        sei.fMask = SEE_MASK_FLAG_NO_UI | SEE_MASK_INVOKEIDLIST;
        sei.lpVerb = L"open";
        sei.lpFile = L"explorer.exe";
        sei.lpParameters = L"shell:::{4026492F-2F69-46B8-B9BF-5654FC07E423}";
        sei.nShow = SW_SHOWNORMAL;

        if (!ShellExecuteExW(&sei)) {
            Wh_Log(L"Firewall shell command failed, using fallback");
            ShellExecuteW(NULL, L"open", L"control.exe", L"/name Microsoft.WindowsFirewall", NULL,
                          SW_SHOWNORMAL);
        }
        return;
    }

    // SmartScreen -> Windows Security App & Browser control
    if (problemType == PROB_SMARTSCREEN) {
        // Try Windows Security > App & browser control (ms-settings URI on Win10/11)
        if (ShellExecuteW(NULL, L"open", L"ms-settings:windowsdefender-appbrowser", NULL, NULL,
                          SW_SHOWNORMAL) > (HINSTANCE)32) {
            return;
        }
        // Fallback: open Windows Security app
        SHELLEXECUTEINFOW sei = {sizeof(sei)};
        sei.fMask = SEE_MASK_FLAG_NO_UI;
        sei.lpVerb = L"open";
        sei.lpFile = L"explorer.exe";
        sei.lpParameters = L"shell:::{4026492F-2F69-46B8-B9BF-5654FC07E423}";
        sei.nShow = SW_SHOWNORMAL;
        ShellExecuteExW(&sei);
        return;
    }

    // Problemi con un diagnostic pack MSDT pertinente: prova quello, con
    // fallback automatico al troubleshooter generico se il pack manca o
    // il lancio fallisce.
    if (problemType == PROB_INTERNET) {
        OpenMsdtDiagnostic(L"NetworkDiagnosticsWeb");
        return;
    }
    if (problemType == PROB_DEFENDER_RT || problemType == PROB_ANTIVIRUS ||
        problemType == PROB_ANTISPYWARE) {
        // Antivirus/antispyware in Windows moderno sono la stessa componente
        // Defender: riusano lo stesso pack di diagnostica di sicurezza.
        OpenMsdtDiagnostic(L"WindowsSecurityDiagnostic");
        return;
    }
    if (problemType == PROB_AUTOUPDATE || problemType == PROB_UPDATE_PENDING) {
        OpenMsdtDiagnostic(L"WindowsUpdateDiagnostic");
        return;
    }
    if (problemType == PROB_BATTERY) {
        OpenMsdtDiagnostic(L"PowerDiagnostic");
        return;
    }

    // ALL OTHER PROBLEMS -> Troubleshooting generico (comportamento invariato)
    OpenGenericTroubleshooter();
}
static LANGID g_LastDetectedUILang = 0;

void DetermineLocale() {
    switch (g_Settings.language) {
    case 1:
        g_CurrentLocalePack = FindLocalePack(0x0409);
        g_LastDetectedUILang = 0x0409;
        break;
    case 2:
        g_CurrentLocalePack = FindLocalePack(0x0410);
        g_LastDetectedUILang = 0x0410;
        break;
    case 3:
        g_CurrentLocalePack = FindLocalePack(0x040A);
        g_LastDetectedUILang = 0x040A;
        break;
    case 4:
        g_CurrentLocalePack = FindLocalePack(0x040C);
        g_LastDetectedUILang = 0x040C;
        break;
    case 5:
        g_CurrentLocalePack = FindLocalePack(0x0419);
        g_LastDetectedUILang = 0x0419;
        break;
    case 6:
        g_CurrentLocalePack = FindLocalePack(0x0816);
        g_LastDetectedUILang = 0x0816;
        break;
    case 7:
        g_CurrentLocalePack = FindLocalePack(0x0407);
        g_LastDetectedUILang = 0x0407;
        break;
    case 8:
        g_CurrentLocalePack = FindLocalePack(0x0413);
        g_LastDetectedUILang = 0x0413;
        break;
    case 9:
        g_CurrentLocalePack = FindLocalePack(0x0415);
        g_LastDetectedUILang = 0x0415;
        break;
    case 10:
        g_CurrentLocalePack = FindLocalePack(0x0418);
        g_LastDetectedUILang = 0x0418;
        break;
    case 11:
        g_CurrentLocalePack = FindLocalePack(0x041F);
        g_LastDetectedUILang = 0x041F;
        break;
    default: {
        LANGID ui = GetUserDefaultUILanguage();
        g_CurrentLocalePack = FindLocalePack(ui);
        g_LastDetectedUILang = ui;
        break;
    }
    }
}

// ============================================================================
// Global State
// ============================================================================
enum SecurityState { STATE_GOOD = 0, STATE_WARNING = 1, STATE_ALERT = 2 };
struct GlobalContext {
    HWND hWndFlyout;
    HWND hWndMsgHandler;
    HWND hWndNotify;
    HANDLE hTrayThread;
    HANDLE hTrayReadyEvent;
    DWORD trayThreadId;
    UINT taskbarCreatedMessage;
    UINT trayRetryAttempt;
    BOOL trayIconAdded;
    volatile LONG refCount;
    volatile LONG isUninitializing;
    SRWLOCK srwLock;
    UINT_PTR refreshTimer;
    BOOL flyoutClassRegistered;
    BOOL trayMsgClassRegistered;
    BOOL notifyClassRegistered;
    BOOL darkMode;
    HANDLE hWscRegistration;
    HANDLE hRegMonitorThread;
    HANDLE hRegShutdownEvent;
    HANDLE hRegChangeEvent;
    volatile LONG regMonitorRunning;
} g_Ctx = {0};

// Handle reale del modulo Windhawk. Usare explorer.exe come hInstance lascia
// le classi finestra associate al processo host e rende il hot-reload fragile.
static HINSTANCE g_hModInstance = NULL;
static volatile LONG g_WscCallbacksInFlight = 0;

static HINSTANCE GetModInstance(void) {
    return g_hModInstance ? g_hModInstance : (HINSTANCE)GetModuleHandleW(NULL);
}

// Applica il tema corrente alle finestre della mod: aggiorna il flag globale
// usato dalla paint routine, riapplica l'attributo DWM per la dark title bar e
// forza il repaint immediato. Da chiamare sul thread proprietario delle
// finestre (tray thread), ad es. da WM_SETTINGS_CHANGED o WM_SETTINGCHANGE.
// Re-paint all currently visible localized UI after a locale switch.
// Strings already shown in a balloon are refreshed the next time it appears.
static void RefreshLocalizedUI(void) {
    if (g_Ctx.isUninitializing)
        return;
    EnsureTrayTooltip();
    if (g_Ctx.hWndFlyout && IsWindow(g_Ctx.hWndFlyout) && IsWindowVisible(g_Ctx.hWndFlyout)) {
        InvalidateRect(g_Ctx.hWndFlyout, NULL, TRUE);
    }
    if (g_Ctx.hWndNotify && IsWindow(g_Ctx.hWndNotify) && IsWindowVisible(g_Ctx.hWndNotify)) {
        InvalidateRect(g_Ctx.hWndNotify, NULL, TRUE);
    }
}

static void ApplyThemeToWindows(void) {
    BOOL dark = GetEffectiveDarkMode();
    g_Ctx.darkMode = dark;
    if (g_Ctx.isUninitializing)
        return;

    BOOL useDark = dark;
    if (g_Ctx.hWndFlyout && IsWindow(g_Ctx.hWndFlyout)) {
        DwmSetWindowAttribute(g_Ctx.hWndFlyout, DWMWA_USE_IMMERSIVE_DARK_MODE, &useDark,
                              sizeof(useDark));
        InvalidateRect(g_Ctx.hWndFlyout, NULL, TRUE);
    }
    if (g_Ctx.hWndNotify && IsWindow(g_Ctx.hWndNotify)) {
        DwmSetWindowAttribute(g_Ctx.hWndNotify, DWMWA_USE_IMMERSIVE_DARK_MODE, &useDark,
                              sizeof(useDark));
        InvalidateRect(g_Ctx.hWndNotify, NULL, TRUE);
    }
}

// Wait until the taskbar exists so Shell_NotifyIcon can succeed.
// Returns TRUE if Shell_TrayWnd is available, FALSE on timeout / uninit.
static BOOL WaitForTaskbarReady(DWORD timeoutMs) {
    const DWORD step = 200;
    DWORD waited = 0;
    while (TRUE) {
        // Abort promptly if the mod is being unloaded (avoids UAF on late exit).
        if (g_Ctx.isUninitializing)
            return FALSE;
        HWND hTray = FindWindowW(L"Shell_TrayWnd", NULL);
        if (hTray && IsWindow(hTray)) {
            // Give the notification area a brief moment to finish init.
            Sleep(150);
            return TRUE;
        }
        if (timeoutMs != INFINITE && waited >= timeoutMs)
            return FALSE;
        Sleep(step);
        waited += step;
    }
}
static NOTIFYICONDATAW g_nid = {0};
static int g_SecurityState = STATE_GOOD;
static BOOL g_IsHoveringLink = FALSE;
static BOOL g_FlyoutClosing = FALSE;
static BOOL g_NotifyShowing = FALSE;
static int g_SimulatedNotificationType = 0; // protected by srwLock
static int g_ActiveProblems = 0;            // protected by srwLock
static int g_CriticalProblems =
    0; // protected by srwLock - subset of g_ActiveProblems that is "important"
// Stato del backoff del refresh periodico (vedi REFRESH_TIMER_ID in TrayMsgHandlerProc).
// Solo scrittura/lettura dal tray thread (proprietario del timer), niente lock necessario.
static DWORD g_RefreshNoChangeCount = 0;
static UINT_PTR g_RefreshCurrentInterval = 0;
static int g_ProblemTypes[MAX_PROBLEMS] = {0}; // protected by srwLock
static RECT g_rcFooterLink = {0};
static BOOL g_IsHoveringNoProblems = FALSE; // hover state for the no-problems area

// Clickable problem links state
static int g_DisplayProblemCount = 0;
static int g_ProblemTypesDisplay[MAX_DISPLAY_PROBLEMS];
static RECT g_ProblemLinkRects[MAX_DISPLAY_PROBLEMS];
static int g_HoveredProblemIndex = -1;

// Windows version detection

// Flyout icons (GDI+ enhanced)
static HICON g_hFlyoutIconGood = NULL;
static HICON g_hFlyoutIconWarning = NULL;
static HICON g_hFlyoutIconAlert = NULL;
static HICON g_hShieldIcon = NULL;
static HICON g_hProblemBalloonIcon = NULL;
static BOOL g_ProblemBalloonShowing = FALSE;
static RECT g_CachedTrayIconRect = {0}; // Cached tray icon rect for mouse hook
// Latches TRUE the instant a button-down lands on the tray icon while the
// flyout is visible - i.e. before WM_ACTIVATE/WA_INACTIVE can hide the
// window on the same click. Without this, ToggleFlyout() runs on the later
// button-up and sees the flyout as already hidden (auto-hidden by the
// activation change), so it just re-shows it instead of closing it: the
// flyout blinks and clicking the icon can only ever open it (review issue #1).
static BOOL g_TrayClickWhileFlyoutOpen = FALSE;
// Tick count captured when the latch above is set. A genuine tray-click
// gesture delivers ToggleFlyout() on the button-up of the SAME gesture,
// milliseconds after the button-down. If the latch is older than
// TRAY_CLICK_LATCH_MAX_AGE_MS it cannot belong to the current click: it was
// set by some earlier, misread click (e.g. a hit against a stale cached icon
// rect) and must not be allowed to swallow the current one. The latch is
// deliberately NOT cleared in HideFlyout(): on a genuine icon click the
// WA_INACTIVE-induced hide arrives between button-down and button-up, so
// clearing it there would reintroduce the "icon can only ever open" bug.
static DWORD g_TrayClickLatchTick = 0;
#define TRAY_CLICK_LATCH_MAX_AGE_MS 1000UL
static DWORD g_LastProblemBalloonTick = 0;
// Require repeated failed reachability probes before destructive tray recovery.
static UINT g_TrayHealthFailureCount = 0;
// Number of consecutive destructive recovery cycles (NIM_DELETE + NIM_ADD)
// performed while the reachability probe keeps failing. Capped at
// TRAY_HEALTH_MAX_RECOVERIES so a probe that never succeeds on some
// configuration cannot make the mod churn the notification area forever.
// Reset to 0 when the reachability probe succeeds again and on TaskbarCreated
// (deliberately NOT on recovery success, otherwise the cap would never fire).
static UINT g_TrayRecoveryCycleCount = 0;
static DWORD g_LastProblemBalloonSignature = 0;
static int g_LastProblemBalloonState = STATE_GOOD;
static HHOOK g_hMouseHook = NULL;
static BOOL g_Initialized = FALSE;
// TRUE for the very first RefreshSecurityState() call after mod startup.
// Forces a balloon notification even if the cooldown has not elapsed yet,
// so the user always gets a summary of existing problems on every boot.
static BOOL g_isStartupCheck = TRUE;

// Fonts managed with RAII via GdiObj wrappers
static HFONT g_hFontTitle = NULL;
static HFONT g_hFontNormal = NULL;
static HFONT g_hFontBold = NULL;
static HFONT g_hFontLink = NULL;
static HFONT g_hFontSmall = NULL;

// ============================================================================
// Font Management
// ============================================================================
void FreeGlobalFonts() {
    if (g_hFontTitle) {
        DeleteObject(g_hFontTitle);
        g_hFontTitle = NULL;
    }
    if (g_hFontNormal) {
        DeleteObject(g_hFontNormal);
        g_hFontNormal = NULL;
    }
    if (g_hFontBold) {
        DeleteObject(g_hFontBold);
        g_hFontBold = NULL;
    }
    if (g_hFontLink) {
        DeleteObject(g_hFontLink);
        g_hFontLink = NULL;
    }
    if (g_hFontSmall) {
        DeleteObject(g_hFontSmall);
        g_hFontSmall = NULL;
    }
}
void InitGlobalFonts() {
    FreeGlobalFonts();
    int szTitle = -ScaleDpi(14);  // was 12, +13% -> 14
    int szNormal = -ScaleDpi(12); // was 11, +13% -> 12
    int szSmall = -ScaleDpi(10);  // was  9, +13% -> 10
    g_hFontTitle = CreateFontW(szTitle, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET,
                               OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                               DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    g_hFontNormal = CreateFontW(szNormal, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET,
                                OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                                DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    g_hFontBold = CreateFontW(szNormal, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET,
                              OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                              DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    g_hFontLink = CreateFontW(szNormal, 0, 0, 0, FW_NORMAL, 0, 1, 0, DEFAULT_CHARSET,
                              OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                              DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    g_hFontSmall = CreateFontW(szSmall, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET,
                               OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                               DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
}
// ============================================================================
// Icon Management - Embedded Base64 Icons from ActionCenter.dll Win8.1
// ============================================================================

// Embedded icons as base64 strings
// ID 0/1/2 sono PNG RGBA validi e completi: le precedenti risorse ID 1 e 2
// contenevano dati IDAT corrotti, quindi la sgranatura non dipendeva dal resize.
// ID 1 usa un badge giallo di avviso; ID 2 un badge rosso con X.
static const WCHAR icon_id0_b64[] =
    L"iVBORw0KGgoAAAANSUhEUgAAACAAAAAgCAYAAABzenr0AAAG60lEQVR42uWWW2xUxxnH/zNzztlz1rtee722MXbicjELGNtgCMEtgbYGAxVNglIqLg9tyi0NVNTxC0htkPpUCZWESG2ubdOmKZfgUqlAgEDUAAHXQHFxBDYX28Gs7bX34l3v5dxmTh9SEEkgKS31S7/H7xvN/PTNN//5A//vQV559fUdicTw07bNrxcUFLzwzIZ1b48mgJRIDD+9eNGivEuXO2Z2dnY2AfhSgDcOpic6XGwejqeWhfvipX2hWKi7K9J05tCTe+4bAAAud3TiZm8IwnEqv2jxthfaNZ/ft0XY9hYmSUqgwA1bMAwmaKlhDe+uWXCg7B/Hlv7ifgCoz5f321AoBO4IGIbR8syzP3LfbeFzz59caFvWRdu0nq+ZICtL5qjI88rIZgW0HA2lU6dAcP6zeSvOeO6rA+lUcmcgEKgvf/jh6ubm5lzbyN4url5zUHG56OOyi23SM9b8QLGKr9eNwfWbaew/ZcAWBMNRE4OhCEbiKag5brdlmM3zVrY8dWLXnNS/BSCE6M1kMr198YKqs1enTVcJ37tsxZJBWXJVctuZnRE2XFTFpCkT4fMyvPxmO2yqoWDsGCiaBlVzQcvRkEqmwc0sbMNqYBK7MH9ly+oPds1p/dJXAAA7d+5cdSO94Hfvn+yTkr09jqYpJK84AG+gCIGxhSgsciPU2YGPu/rhyfMiv7AAgbHF8PrzYVscsaFhhG8OIT4UR3okC6/fDyYxUEk+Qxl7jUqsnUqs/b3Xq80lmzrGUcYmUkZnEsbWSADAOT/mEX8LLZiRLD+d+kv0Sk/NnwOVa9Ym0hkMnr+MRLgPikKg5bhg6iYMXUc2lYHb6wGTZahuFW6PikzKhWxaByUOhC0A2HUA6kAAQgga1rfD4QLFhS6kdAdZQ8QYABw5ciS9pKGu8pEZk2r1bFqV6PW32s/LFbG+fn8mkQABQCjAGAWTKCRZguyS4dJUuFQVAGAZNoysAcs04fXlonb2BJSUeDC+3IeaqX7MrvWjOujDrGm5mFXlxekLCTgONki37kKW5X0g5Nv19fXFetac2daJrQD2OgLgwoHgDmybwzZtmLoBI6tDz2Sh5eRAViSoOeptoHBvPwzdhMejIS9fxdXrDuAADiFYu2oCmg/3wzL5qcO/mvQWvWMe3o9EIr3BYBDeXN+yZYs6WgC0CeFAcIBzB9wWsC0bpmF+ApDKwDJNUEahai7keDUoqgJJYUgNpxAdSqC7K4qBvgSSSQNPLHoILeej6Po4ZQrOnwUAduv0o0ePioaGhjGBwsBc03K0m6Hw1c6uwHsAvkPIJ1dAKQFlBIwxSDKDrChwqS64NBV5XgklRW4onnwYXMFINArKJIAARUUePLm0At03kjjREgYh2Hrs1zX7byvhrTBN8+2+/v4fBoMVJW1tHSsAfJMQhOCg9HNd+Ncw2kYWDbOK4PfJOHx6BMPRGHg2Ac3nRfm4EpSV5SLgd+Ho8W4MDKZBJWn/X//wyPbbSngnQGNjY9dA/8CFosIC+P3+6qX1N2ZQSvYRQuA4t+ZAwLY4LNOCP1fBxlVlgMPR/EEW4bi4AdAXM4m0EKaOob4ILrRcw/53/o6bvXEImx8Wtr36U1L8WWEwTGtvPB7PBidNzGOMLaaU7GMSAQX91DBOq3oIK5dPxZ/e7cXuQwMwTb5NVqSKXdsnN45ER47rIwaiAzEMx1IQXJjC5j8XnC899c7c7Oc+ozvDtoz9PT09P51WWTXh9JmLy+tqB186e3FMggvhczhAqITHGh7F+K/k4qVffgiHuRL+osDq7dvyD97awxFircPJFgBBwfl5AC+fO7K4+55K+Nl45dXX3qyb89XvHThwEl09fXNPtI77iW2Jxb6SEsycPx1WMoL2sxehuJRL3nzvE8f2fOvaf+oH2N2SCxcujLjd2nJfXoHr2rUbTmS4sKNsZt38sRPH40prGzrbOkDg7GGMPv7hgacG/itDcrekbVunQ6H+HpNNqzrX4f+uruud3W3tSEVjoNQxFYVuvdT6gx0PwhHRuyWbmppEOGIe+qjHg5he6o3GrBnJoSFdCLHHEajsubR+xwOzZPcs0JHfaNbZjd+Y3u0533ruo47LF1ZZRs+lB+0J6b0KTc/9+OqY/MGLC+ZNQHXl2OCs2iD5X5hS+gU1xwHeKCwssL8291F18pSa+tEGAIHzx2QyEamsDEJVpWXr1jWRUQVobGw0YrHYu7leFUVFubWUiVmjCgAAQohdQ0OD+uTg+Fw4vGHUATjnx8PhcHdFxXioqrRy/boN5aMKsGnTRmEY+kHbtjF9elUlZeSxUQUAgHQ6/WJXV3eitLQUsix/f9QBNm/eHBoY6P/9lStXDErI7gcJ8E8ZfjuCPNKFdAAAAABJRU5ErkJggg==";
static const WCHAR icon_id1_b64[] =
    L"iVBORw0KGgoAAAANSUhEUgAAACAAAAAgCAYAAABzenr0AAAJBUlEQVR42uWXaXRV1RXHf/fc+8bkZXxJgARQyAAJJJIwiCJiwSCKQ5YGBdvVWiYFlUK+IO0yYr+0yxbBZbWt1modkGBKJxEQcUJAhIJggZSSROBlnl7y8t6707n9AKGIDLpWV7/0fD173/v77/0/e50D/+9L+fVvXlgTDvc8YFn2ifT09KcfXLzw9f8lgBYO9zxwy8yZKUeOHiurq6urAq4I8OLb/bmOLZf1dEcqWpu6s5tCXaGG+o6q3Zvv2vCtAQCOHqvj9KkQ0nGKLhdc/fRhX3Ja8kppWStVTXMH0/1YUqUtLLJ1s+fNkhl/y/l8++xffhsAkZyc8vtQKITtSHRd3/Pgkkf8Fwtc8fjHN1umecgyzMdLRrrcs671khJwEYtJfAk+sgtHI237yan37U78VhXoj/SuCwaD04cPG1ZcW1ubZOmxc5v3z3/b7fGIO1we9eF41LwxmOVl2uRBnDjdz6adOpZU6Ok0aAt10NcdwZvg95u6UTt17p67P1p/beQbAUgpT0Wj0VNN3eljPzs+5hqvYtdU3DerzaV5imzLmRiVFh7hJX90LskBledfPowlfKQPGYTb58Pr8+BL8BHp7cc2Yli6Wa5q6oEb5+65/8P11+694ikAWLdu3byT/TNe2fFxk9Z7qtHx+dxKSlaQQDCT4JAMMjL9hOqO8WV9M4kpAVIz0gkOySKQlopl2nS199B6up3u9m76+2IE0tJQNRWhuXYLVf2t0NTDQlMPv/tCsTHr4WNXC1XNFaooU1R1vgZg2/b2RPlpaMa43uG7In/t/GdjyZ+CRfMXhPujtO0/Sri1CbdbwZfgwYgb6PE4sUgUfyAR1eXC6/fiT/QSjXiI9ccRioO0JGBNBiajgKIolC86jGNLsjI8ROIOMV12qQBbt27tn1U+uWjCuPzSeKzfq4kTrx7e78rrampOi4bDKIAiQFUFqibQXBoujwuPz4vH6wXA1C30mI5pGASSkyidOJLBgxMZMTyZksI0JpamUVyQzPgxSYwfG2DXgTCOw2JtoBcul+stFOX26dOnZ8VjRtnBOh4DahwJtnSQtoNl2ViGhRHX0WNx4tEYvoQEXG4Nb4L3HFDrqWb0uEFioo+UVC/HTzjggKMoLJg3ktotzZiGvXPLc/mvivP8sKOjo+NUQUEBgaTkioqZx/YAB6V0kDbYtoNtSSzTwtCNMwCRKKZhIFSB1+chIeDD7XWjuVUiPRE628M01HfQ0hSmt1fnzplD2bO/k/ovI4a07SUA6sDft23bJsvLywcFM4JTDNPxnQ61Hq+rD74L3KMoZ1oghIJQFVRVRXOpuNxuPF4PHp+XlIDG4Ew/7sRUdNtNX2cnQtVAUcjMTOSu2Xk0nOzloz2tKAqPbf9dyaZzk3BgGYbxelNz80MFBXmDDx48dh/wHUUhhEP216pw1oyWHqN8fCZpyS627Oqjp7MLOxbGl5zI8KuHkJOTRDDNw7b3Gmhp60do2qYPXpvw1LlJeD7A8uXL61uaWw5kZqSTlpZWPHv6yXFCKG8pioLjDPhAYpk2pmGSluRm6bwccGxqP4zR2i1PglgbC0ekNHRSW1ah/v1m/ly7l9DpLhzL2iIt6/6vjOILB4NumDXd3d2xgvzcFFVVbxFCeUvVFATiK2YcM3YocysL+eM7p3hzcwuGYVe73FreG/5RVb2dfe8pkQZGJ/2FsuFHSJc7LNuUP5uovHTnzo1TYpcFsEx9U2NjY9OYonxUVaucXNp2SAgl7HDGjIrQuKF8EnmjcnjmV5+w70BzOB6Jzn5qSeqTv1iSYmw8guJIZ8Eo9/N1N0ywuel6xRnjXXtyVsbNq9fU/sF0zg6/SwKsWLGity/St1PVYGhOVnFykjHW7VZ3u1wqGcNymFpRTjRqsv6V9+lo6ztixPXxrz1V8jZANYg5G5G3B+doxcO/uKowHydjmGOPL7JG9LRToSg4T1T/x/gXBQDQ4/EX29pa+gqL8hCK8kBigmtv7vVTyJ1QxqFPPmfn1r3oMXODZVqTtm+49V8DeUU1KIATlXz/mtF4VA92fxilKB/H42bR2TD5tfvA19pgmbtCoeZGQx0zdt+xtDnxeLyu4eBhIp1dCOEYbrd47MjeH645P8cBRZmDXHkX6X4/SyaV4fz8BdQdn6I8sxJZnM+0xdOZtno1H9RUos7ZiH3JClRVVcnWDmPzF42JdMWzA51d5rje9va4lHKDIylqPLJozYU5G2sQgKObPDKphGDCIGS4D6WrF9xunKkTIeCn2qlG/KMQ57IVANBE30s+87OlN13TkLh/774vjh09MM/UG49cLHZAfdV3SQjYPFhWjIOJUAW4XaDrqHljkCOGMm35XkrXvsP+gSqISwFUrfjR8UGpbYdmTB1JcdGQgvGlBcqlYjdWnlFvdXJ34Uiy0jOQWChCgFBASsCHM64IFJWlZ5gvY8IBYQ68mJGRbl0/ZZJ31OiS6ZdSX1mDrK7Enehn1XVlgHLmqOkGRKJnPoSOGFuIk5PFvGV3UDBnI7ZTjRCXv604b/T2hjuKigrwerWKhQurlIupVxScvjjzxhVSkD0M2zEQmLDkXnj5pzByKDhRlIRU5A0TcLsdVgE88cEVAJYvX653dXW9kxTwkpmZVCpUOf7CmAFDuVSWTijBQT2rWIERuVBWCokpZ4tuIIoKcNJSuaeqgszVH17GAwNLSrm+vb0tPqpgRBKOXX7+Xk0l6urVyGUzmXZ1DqWDBuPYUVQJGBKq18D3VkBbG0gVTB3Fn4QcV4jfirIIcK4IYNv2e62trQ15eSPwerW5ixYuHn6hep+fH996E9Kdian6sbQAltuL1d6D1daFpSpYagDLFcDCjz19CuagLB6aX06aeiWAzZs3O7fddutVwWDwOk0TmU1Nof379u07VFOJ+vBzyOp7mZ0d5CcJfkTLSbSmECJ0EtHSgrgqE1GSi1BAhOoRTSFEUyNqSyeqEScQ10nWvsndvb+/f219fcPC7OzsZJfL9QPgtcoaJAqgUd8TYVXNZlTbQRHnWgd+L2gavL+Lr7hNSgimgMfD/m/8glmzZs0zzz77bHzZo48u+G8+Tv8NTu4OxreiPpsAAAAASUVORK5CYII=";
static const WCHAR icon_id2_b64[] =
    L"iVBORw0KGgoAAAANSUhEUgAAACAAAAAgCAYAAABzenr0AAAJzklEQVR42uWXW3BV1RnH/2utvffZ5+RckpOTE0K4SLhEDIQQEEQFq4EAM9hCC8hNp4CAFToa0zrqg2j7okUj2BlthVodFeUmOhbkJiJYQC4SCEICkgTCSXKSk3Pj3PZtrT5AGFoQ9MWXfk979vpm1m+v77+//7eA//cgf/v76ppYLDrfNK1zubm5rz22ZNEHPyeAFItF50+aODH71On6EQ0NDdUAbgmwZktygLD4E9FIYlqwNVLYGggHmhpD1Qe2Tl33kwEA4HR9Ay62BMCFKLlZ8vLX6uwer+cZbprPMElSfLkOmJyhI0YLNSP60bDx/+p1fNeUV38KAPV4sv8ZCARgCQ5N0w4+9vjvHTdKfOr5fRNMwzhh6sbzw/rLyuS7VGS7ZKTTHPYsOwrvGAxuWX8aN+uA8yedQDIRX+Xz+Sr69ulTumnTJreppa8uzl24RbHZ6C9lG1uWSRn3+fJV/GJMD5y7mMTmrzWYnCDapaMjEMKlSAJqlsNhaPqmcbMP/mbvh3clfhQA57wllUq1tEZyhx4+O6RMJdb6abMmd8iSrcQyxagUN2GjKgYNHgCPi+HNd+pgUjtye/aAYrdDtdtgz7IjEU/C0tMwNaOSSezYfbMPzv3qw7sO3fIvAIBVq1bNuZAc/+7ufa1SvKVZ2O0Kyc73weXzw9czD3l+BwIN9Tjf2AZntgs5ebnw9cyHy5sD07AQ7owieLETkc4IkpfScHm9YBIDleQDlLG3qMTqqMTqdq4u1Scvq+9HGRtAGR1BGFsoAYBlWbuc/JvA+OHxvvsTn3WdaR72ia9k4aOxZAodR08jFmyFohDYs2zQMzq0TAbpRAoOlxNMlqE6VDicKlIJG9LJDCgR4CYHYI4BMAYEIISgcnEdhMWRn2dDIiOQ1niYAcD27duTkyvHlNw5fFB5Jp1UJXruvbqj8sBwa5s3FYuBACAUYIyCSRSSLEG2ybDZVdhUFQBgaCa0tAZD1+HyuFE+qj8KCpwo6uvBsDu8GFXuRWmxByOHuDFyqAv7j8UgBJZI3bWQZXkjCHmwoqIiP5PWR9Q24FkA6wUHLC7ALQHTtGDqJvSMBi2dQSaVhj0rC7IiQc1SrwIFW9qgZXQ4nXZk56g4e04AAhCE4NE5/bFpWxsM3fp62xuD3qPX6GF3KBRqKS4uhsvtmTZtYv1BALWcC3ALsCwBy+QwDRO6pl8GSKRg6Dooo1DtNmS57FBUBZLCkIgm0NUZQ1NjF9pbY4jHNfxqYm8cPNqFxvMJnVvW4wDAunffsWMHr6ys7OHL892rG8J+MRA829Do2wlgOiGXS0ApAWUEjDFIMoOsKLCpNtjsKrJdEgr8DijOHGiWgktdITDGQAiQ53dh6pSBaLoQx96DQRCCZ3f9Y9jmq52wO3Rd/6C1re13xcUDC2pr62cBeIAQBCBQeN0pXBGjqaVROdIPr0fGtv2XEAt1gqcisHvc6NuvAL16ueHLkbFz5/doD6VBJHnznvfvXHG1E14LUFVV1dje1n7Mn5cLr9dbOqXiwnBKyUZCCITo1gGHaVgwdANet4Klc3oBwsLHe1IIhq0Lgsgrk/E0RzqO8PlmHN93HJs31qIlEIdl8m2OUP3D13nBtaHpxvpIJHJ/8aAB2R0d306ilGyklDwBTv5LjEOG9sb0aYPx8ectaI0y5Pj9y2Wb/FLhipLJTveQOX497Fd5Biah6MjqzaOefjt8nafn/jVxMrkeYDMB62ojujZqamrc+fkF3w6+fWj/t9ZsPBEKs7GHT/S4YJncIwA4nAoqHhyNotvc+Gr3CQgqx7z5/rl5K8YecCC9dqDdObHIkQWfIoMRAgEgqhto0TScTsTPxIQ571WYh7sh2P8CbN++XaucOLG8T5/eZcH2rvx0OrrlYru3iIAM8PYqxJhJ90BLJPDF1m+ga+YpwlAxePWUsw5o2x7w5o0rU1XTqyiCKQoIAEYpshWZ9zIMK99u93ca5vShQnxZDX5xOUDZjfrzhAkTQg6HfYYnO9f2/fcXRCiaV99rxJj7eg4owplDtWiorQeBWOfSO6Yu3zG/8xzEJxVe/9hBXBhkZLlsUkbNjg5CHA4iDIOYuk6df3iSuYMdli+RdLTo+tS7hfL+n2EkpBsBmKaxPxBoa9bZkKFH6r0zM5lMQ1NtHRJdYVAqdEWhz75waMGqmYD1KdiDZXbn+H6MmtaI4XLvbZ9C/+4UAtMeAo9EAQH4V/4FnofnIHnP3Sx/+mxjtCs7b1esq4oAT9MbAVRXV/NgSN96stmJcKbQ1RU2hsc7OzOc83WCo6T51OKaDVdyFdAFRQ6HYLJMrK4u6Ce/g21ICQo/Xgea6726uRUOI/LKShiEssIsh3AS+lA1kCX9oE/TS2/bjcNL7y9rch49dORk/eljcwyt+RQACIAQwFoAuFyE3elTFGLKMjWbzyPw69ko3PABbGWl6HtgD5jXCyvUhbZHFiK192uw3Fzq5Fz4ZVthp26V0h8CqH7qybM9cjpOjB/XH6UlPYtHlheTG3i5LBPipIRAmCaYxwMrHEZg1sOw2oNgOTkQuo7gsiokd30JqaAAwrJACIGNECZBZNObzApCAGvy8nLNe+4drd4+eFjFdVoBuAD0yy2NgmcyAADfc0+D5ecDhIAoCnKeWAq5qB94NAqwy7q3AG4BGr35tCLWxuOxUElJMVRVmrZoUTW58uViOUDfBWJxbp2OGoaQAQ5JRv6qV+B+ZC544hJaZ85D5shR2MeMRs+174DmekENU6Q5R6ehRxRYJ24KUFVVpYXD4c/dLhV+v7ucMj7y2oEWgMiAr21JZ4hIp4Q6agTc82aDR2NonTkPiU8/Q9u8BcgcPQa1vAz5q9+AbFlWZyZD4tzaXgOE6K1mNs75h52dHZnbi4vcEFZl9/sXAEsARIHro7pErClIJYnv2Wu1//E5tC16HKm9/4bUpw/MrjBa587HpZ27kXzjLZ4wDXooFgMgXrnOjG4UlmV9EQwGmwYOLIKqSrMXL1rSt7sMLwDkZURiafCZX4Y6IiFJYubb7xraV/sEy/OBp9MgDgcQj4vYIwvN0I4vyL5EggZMbfHLMI7NANgtAZYtW8o1LbPFNE2UlQ0toYyM7V57EeDrAbYC5pF2bkzaGmxv/04IOSXLhHEOmVEhCyF0SkmTYUjb4jF+Rk8veQ3G6uWAtAGwpB8zuyeTyZWNjU2LCgsLPbIs/xbA+91rMwHrsrGYh56DUr4n0vGkPSLPyFWU21RCiQWBsK4HE8L63AB/81WYh5YD0ouAeUM3/KGoqal5XVGUxWfPnFm26vXX11x3bQPoiwC/8uyIA6UEzKXDspzA8ZeALgCYAbANV6wYAP4DGqandm5eBd4AAAAASUVORK5CYII=";
static const WCHAR icon_id4_b64[] =
    L"iVBORw0KGgoAAAANSUhEUgAAACAAAAAgCAYAAABzenr0AAAAAXNSR0IArs4c6QAAAARnQU1BAACxjwv8YQUAAAAJcEhZcwAADsMAAA7DAcdvqGQAAAKISURBVFhH7ZdPiBJRHMc9hB208pAZaYcOHoSgW5duoQihIWwe6mJ0MQg6SGARwmTZQoSX2JHFw9qpMIJOsyCI0C2IREhYL0J4EPyDmqKrqdPv9/a9bdh0ndHZ2ct+4YPv6Xu/33fG995vRge6ADwAOAq28TvNJE0uh0fAXeAmcBU4C6wkElikYn2F3AMuA0uJBKH5RZvNtk6bM1WtVmv5fH4nnU5/jUQin6xW6zqLAXgBxVJkYDqdiuPxWBwOh2K/3xfr9fpuIpHI6PX6FzTWdQyqRCsZ6Ha7YqfTEbPZ7E8aC9eUIqlioNVqiWaz+TWNdxoDy5VqBlgswADI1lEYeAJcBGRJVQOhUOgjiwngrrgEHNR54NReU2UDsCum8XhcYHEXcBvY69D4KxtoNpukXS6Xa7A9t91u9wbLwXA6ne+MRuNL2j8aA71ej4yZTCZ05j81Go0mzfsY0N5AMpncpnl9gLYG2u32b4vFws4LskA1NRCLxT7TnHcAopkGBoPBbiaT+RYOhz/4/f5Nr9fLs7Eej4cPBoPvU6lUFhZbQ66BQqGwQ2M8Bc4BRP8ZyOVy3/GT/XYYdrv9TSAQ2IIK+Qv78wyUSqWyZOXfAPZFApFRINanYJ3Hhw78rywAE7avAJzL5doQBOFHNBr9grVglgG4SxXJBZG9L9U8A9eARboPcCaT6RUePsVisSo1UKlUajzPC5JSvYaTDmqeAbnCrcTmcA6H463P59s0GAzsdjPmPqyQATT/MgZQWHhuAQ8BNh/B50dMfGhhIoNp/mUNSHUGwDWzX2wWSW0DinVi4MTAc4AbjUZ/jsvAM4DD4nNcBvC8Z0kZil8uVhGWRTRB7gSg4eu5TvcXhIRVJI4SYh0AAAAASUVORK5CYII=";
static const WCHAR icon_id5_b64[] =
    L"iVBORw0KGgoAAAANSUhEUgAAACAAAAAgCAYAAABzenr0AAAAAXNSR0IArs4c6QAAAARnQU1BAACxjwv8YQUAAAAJcEhZcwAADsMAAA7DAcdvqGQAAAQMSURBVFhHvZdtTFNXGMdNZjDTZhLsC7O4pWZlvqAze/GL21wWGhRBtymJug+YfUGyxESyBJeFpEMZyeL4YpQQPqxLlgg4dcsSjCykDhS0WBgqatfIpsDYSjvubW9b2gLPnuf0nNqgzpZe+Se/9N7ec/7P/5x7zz3tIpQe+QSxcuiYvlswJRdPhU+Rfcj7SAHyApKRmDFwifM02Y+sQuYlZsLrQ15eXj0/fKzGx8c9AwMDd9va2rpqamrOGI3GeuGBlCJpK60As7OzMD09DZFIBEKhEExMTEw1NjZ2ZGVlfcm9NpNpOsooQCAQAFmWobOz8xb3omcqLakSYHJyEnQ63VfcbwkZpyrVAggvZBmSsp5FgM+QXCQlqRqgqqqqRXgitCpWInOlRRbHD1UOgKtitqGhoV34PoWdSPyE+2ccwOfzsePh4WEPLs8LRUVFJ0UNQWFh4QmNRnOUnz+bAIqisDYzMzO850N5vV4fr3sIWfgAzc3NF3jdD5CFDSBJkt9gMIj3BXtAFzRAXV3dWV5zD8L02ADhcHiqo6PjWnV19emysrKm0tLSU6JtSUnJqYqKiu9sNlsnPmzeVAMMDg7e5R5HkOUI0yMB7Hb7dfoU1/4Ps9n8dXl5+be4Q96ncxFgYqQL+s/lQ//5fAh4HeByuYaTnvwtSELMiNdno0iC9nn60UH3yoAI0bEJsVoslpPt7e39tbW1P9JeIAL89vNbMHTRBPd6CsB5flMsaUBs7SfrSQFeQ56mA4g1Ozv7GL18hoaGxinAmPsncLRoQR6zQNC7A/padbCv+Pnvse1u1muOnhQgVdFSEn2sBevXfmO3rZRu//IKxIIfMWgWLtlWjGKo56jDXGUagEQbTzFysHLv0rOOVi0E/t6WCBDyxWcBA9AtfURqBGDCAllXT2vdLns+xEIfkxcjPgsbKICL2rDGSVIzQCWNVPFsh5jyYSJA1L8LQp5tYhYqWeMkqRIAjTU0QnfXWogFdkFU3vkwwGQx44+e9WIWNKwTl1oBjvS16XGkRRCVdkDk3+2JABGPhREcew+oDbVlnbgyDoCGOTQyGuHUX1shPPouhEfegcMH8xjhB1vijLwNf/auE7OQw7urEqDe+YMBFPebEHRtguCdDaDcLmAE72yMf0e4X4fA72+IWaAXE9MXiDUajcbmEwCNjDSi0R585Q7mg99pAn/fy+B3vJS4BQHnanZNufEqKDfXwMgVs5gFI3l8jlhp85lngKaBc7lYeDXIV40gX8kF+bIepG59IoDc8yK7RqEI+boJnGfYLDSRB70cRFFByn8uaCT/XDOzIlKXDqRfV4B0KSf+mUAbv9ZN6DGgAUa7TWwWyIO2RQrBZgJJ6+85mvS2Hl8O88HRou39D0aewSDtJRCqAAAAAElFTkSuQmCC"; // Tray: Bianca + Triangolo
static const WCHAR icon_id6_b64[] =
    L"iVBORw0KGgoAAAANSUhEUgAAACAAAAAgCAYAAABzenr0AAAAAXNSR0IArs4c6QAAAARnQU1BAACxjwv8YQUAAAAJcEhZcwAADsMAAA7DAcdvqGQAAARLSURBVFhHvZd/SJx1HMcf2fxRuttynid3mjk7XWLLVcoG7o/ixAVa/pFBgzCKMPr1hxQWJl00GxQIJZuEf2QQFEYkBbOkS7AoEtO2GW1e2rEs5+6cZ5qPP+/d+/Pc97HLtna3c77hxfN9Hp/7vN/P9/n+eNSoTPIYcSukLde2TJHm0fA0eZjcS4qJhcQlozCUzPMYOUJyyDXJKKL8kZ2dfUw1L6vJycmLw8PDZ7u6uvqbm5s/cjgcx8wapJrErJgChEIhrK6uYmlpCQsLC/D7/Yvt7e29SUlJr6paZVI0FsUVYG5uDrOzs/B4PCOqloypmLQpAWZmZmC1Wl9X9ZKlcLTatABmLZJKotb1CPA8ySJRaVMDNDQ0fGjWJDIr7GSjMsj2cHOTA3BWhFpbW0+ada/C/SR8ourHHWB6etpoj4+PX+T07KmsrDxuepi4XK62tLS019T59QkwPz9v3LO2tqZ++Y8CgcC08n2ObH2Ajo6OHuVbQ7Y2QDAY/NNms5nrhTFAtzRAS0vLx8rzQWLosgF0XV/s7e39vrGx8YPa2tp3qqurT5j3VlVVnaivr3+vs7PTw8EWiAxwaeQM9BY3psoPQC9wYDYnAxMHS7B49ChGPvt0TNV4kewkhv4ToK+vb1CO5t/+D6fT+UZdXd27P3Z/8sebO5K7cXchUOwADh8CDu4D7iwASouAjETMp6fgZU3rfiIz/RH+dl1GIeVvPEUEss/LR4e8KxsxJe084q6oqDj+VdtbZydvsYaQvxu4zQ7kWICiHKCQ7fwsII/XUzUDXdMwtl1b+Wm/c33XvFKAO8jV9Chxv23P6IF9J3A7n3xfLlCyRwoBWamA7YZw+y4ncE8pkKAhwPNRTXsqXOLKAaLSrUmJR1CSD6TRZD+NTZXtNZ52Xswfuk9dBFZKC+FPS8F4OITxORdXAF++owm5fPr0bcCBYmBpUVWiXngWeObxcFtd/4LmZxQ/52Y2SY24Alwo4lPnZwJ21dU5u/4dQqTOOarxLY2HyAj5ja9IasQVYMpC04xkYHcijynwW3dgRoJsCMHvNXSTczQ+TaQHThGpEVeACTGjeYjmQZr7yFzlIeiqnhlErzkc7nbiJWObFcCXx+633YhLNJ5y3AT9gQpVidr4Kp6sw680nSDnGdxr2RZ/gFEOJB8L/sIA+l5OQ5EyfoUm70sPRQapqUCQ9w/z+imnI/5BKFNpkMV+YNEphjDNuOJhgNeGePRFhOD9YgJ5dUMJ4WkoKdzLy8srcoO0FVHrNBcVGd1fEwnSxuJyLgNOutw0NY/cEPBdxEL0EnHL5nOtAc4VOMoGE7QVbnP4RgzZEzLVZMCdJxeUsfA7GUhPWRl1la8vxbLem6YmMf9z4S28ufhLLs39NOinqRzl1YjhX8RL+BkED+/xusplf1mXbIsSwugJEte/533cpBikyZuejM9pyDZ8WRbp8qaB8AYWIU37G1xt2pFGvWvBAAAAAElFTkSuQmCC"; // Tray: Bianca + X Rossa

static const WCHAR icon_shield_b64[] =
    L"iVBORw0KGgoAAAANSUhEUgAAAEAAAABACAYAAACqaXHeAAAisUlEQVR4nL17S69k13Xet9be+zyr6r5v9+VDoijKctgOYINSBslABCwECBDAo+bM1sSWkYn+"
    L"Qndrnok9kuwMHGRi9iwB5ACekIAAG7AVwTbZepEUH+rnfVWdOs/9WCuDut1qspuUpQDZQKHurVv3nL2+vR7f/tY+hI8PUlW89tpr/PLLLxMABsCLxYKapqG2"
    L"bWk2m+nu7m761re+5YlI8Snjla9/feuV33r532aZ+yqz+T0QvUjEByCURGCCEkPYkBIjKUFABFGRXpXuKeQnPvp/6Pvu77/znf/xT592HwBQVbp586Z7++23"
    L"LQAsFgttmkZ3d3f17OxMAcitW7f09ddfFyICgEfztp+8FhGRqsr169fp1q1b+vLLL0vTNHjmmWfozp07dPfuXX38Ak8bL730Uv7vf/d39+dZuUOG58RcEMER"
    L"yIDIAGCoEBOICERQJchDYxiqTkBlHtOiqrZ3vvnNb+5/97vfPXnavS4MAoB0MbdHBh4dHen3v/99vPzyy/r666/rJ40HAML/26Br1665xWJh3n33XRPj3Jyf"
    L"P8gOD3d29vfnz9Rl+SXnzBVr7ZcIeJaJtkFaKIhVQACRkIECChAEUFUdoHqmIh9KklsphX/puvVP1uv1naKYRtUkRWFT25Y6m83SrVu3ws2bN9NvasAnPeDX"
    L"Gt/4xrX8zPt5e9bPxG7VlFO1k+/XWVXsujy/NJtVn5uVxTNVnu1YSxUz5QQ4BVEUJlEmgUMEq8BAFKqqmUiqROJO8tOz49SOQHQW02GMqQ+gMY15XxTUZ5lv"
    L"n3vuuQbA8P8dgG9+85tuscA2stmhtXxYSrmfSHdJ7E5Z5Lt5Xu0WZX2wWFSH24t6p3B25iwXTGRFiYIQJThEtYiwKjBIQqoqkBRn3nc69mvmNtTRmyOJ2TlY"
    L"1yzSWMPnZIsT5/j+Xkl89erVdPPmTf+b2PG0ECD8ihj/xje+URweHu7u7l46Ims+b519fpr8cwq9rCIHmXM7dVXMd7bm9e7WVrW9Nc9mZWGyzBljiEWZkoJE"
    L"GQKjSRkKQhKoakoxhth3bWzXq2m1PO2b5rybxqGNITTMdMrG3s9c/guBfjiO4f2+7++8//77Z3/1V381/ivs/ZhtT/MAunr1Ku/s7HBd1/byZWv7vjLvnZyY"
    L"drUyU9+XxpRza+1eWdKzi6p8scizF1Sq5xXpmZjkkIkX7PKiKCtoVmKgEkELdZLDGgdjiJgEFhFGgzr1YCQAopLETBpztRMHp8iyDFk+F+JqEsXaWHPirL1r"
    L"DO2kFGeqq6JpmllZmpM/+IP/uMqyrXF/fz8uFgvZ39+Pb731VnrhhRfirVu39ObNm/JJYz8JAL3yyismz/Msz0NljFm052Y7Uj/bZi5R1LlDVoo1MzFmK2Nz"
    L"eXtWPre9qJ8rHV9m4EChW2QzeMowaIYOOc4nh2G0JCaDyTIUVlGbCXMeMMM51VghxwCjnkQIIg45ZahzB13M4PItDsmUMUlprc2d5Rw6lePQVdMwbBlDR5l1"
    L"Z/s7+w1ZMzhHQwg63L9/1s7n8/XJyUmT5/n4ta99bXrzzTcTPq0MXr16lQHkWZYtrC33MuZn2PKzlsx+XvB2BVMblxeFc4VzWWnzfKsoq/3txWJ3Z5YtCsuV"
    L"MYxJCGcj0HbAcQvc7iMeTAY9RbCzmGWCPdfjsn2Ay/QRDug2tugMOU2AGgjNoboL6B4c76IsZijMHGQyOEeFY9kO09qQxrJ1tOes+XyeZa3WVccm6/Osakzu"
    L"lhA6FSnvi4R7VVWdXblyuH711WvjjRs3HoHwCIBr167xD37wg3xra2teVdWBpex5k+cvWue+QEzPkEn71rpZVMmdsbYuS2tcnsOVFfK64KLMssIRk6ifhMIU"
    L"sQ4BD7qE9xvFRx3jXDKIiZi7iMtZi849AMx7KMzPUJi7cKYHOIOYPQgdQfl5EBGcrQTZHHlZSO4MGL6YQG5yqLMs2yuKakyz6LO8Gom4t1m+ZLanqukeWLei"
    L"R55lmfV+B3fv3pWrV69OD0vn4x7AOzs7ZZ7nu9ba5zjPv2it+7LL8y9kzh3V0D2VNGeoM8ZwUc80ryqeTGFOYsGTL1HBqWFJ/RRwOrGeBeUmAuuovIqMk8A0"
    L"gFBxgjcjSrfEvruPyX0IZB+A8xZkM1jeh+NRhCHMuaipErGjjABHTCw+SzRwZrUuiiLV821hW0hKKRBRbw2tADlLKW4RUd2nlBORcc5J3/cRQATwcQDef/99"
    L"q6qLLMsuM/OLxph/Y/P8S3k1e6Yu8r0qN4vacl5lDGMYwRQY7RytXeDBVCF6BxVSBkQjyxQYbXA6GYOsIq2ppHwsMHiLIXqsk6ATj4AOZJbI+RyVm0Al4DJR"
    L"ww6MHF4cJAmJNIDUpIaNAMYqUekcFovamGwBH4EUI1RCRRoKCUM9+amC6iyEUGVZRr33U1EUXdu27RM5oO97O5vNFsx8xMxfNNZ+2bn8haqebW3NZ9XuPM8O"
    L"ZzkWuYGCcB4NPvIFHgw1ft46HPeEfkpEMXBBiSqnKAuDLHPYLRzRrCLtS2ANDP0ECgQoYEhQOEVdKmZzgGZAyj1ZtDDhAZsRNA0dez+jqBkpWzY2B+wc1hyg"
    L"Lg+RVbtQrgAQJA5WY1eN3TLrunURQlgYM8yIKFLCapz0eD6fHz8BQFVVlkVmAA4APG/ZfC7P3eVZXdut7S0+3FukvcqZWWZoSoplR1gHxi8mhx8vgfeXCU0X"
    L"wSnSlhW6PGc8Zy0uzzMs6gIlKqQ8R9CE82SQKcMRI7MGZe5QVQXqeQS2DCTLNzx56AnpAWRokIJF9IQEC7E1KDsA8gSX15rluzBFBesKNbyIYWjQOi0Aybpu"
    L"nDNzycxLZv0A8PNxHO3TPIDrus5FZAGiXWbaq8uiWMxrbM3nMl9sx7IuYwRMMwgdI+FeULo3Ee4NSg96oWZIcKJATrRQA7EOtshQVTkYGWbJocyAzhAcEywR"
    L"nDXIXIY8r2AKA5Q5TF4j1wICgvgOOjbQMQIqiNGqpAUYkxDl6txCMt7SLJshK0u1tkiTE9Y0mBCSqarRMZ/tA9gTkQUR5cYYfgKAoggUAZOUMlUUlrmcVwW2"
    L"6wKzKmeTlbRCqcuR8FEb8W6T8G6b9GQCIiWUucKQUg7GbsG6NXdUlhls5iBsEBLDJyCKQnVDyZgAwwRjLdiWgC0BngFmDkMZMp2AuAanHqw9DCX4ySEqVMWB"
    L"Yqk8OrBRGDMhsx7W7QKWKS9qFFVCXnaw1jlACyLNmMWWZUlPALBeA8U2EEUgADGBSseY5wZV7uCVzf2e9Wcr4h+fGvr5SvCgZ/RRUWdMi8zCEaM0oFlusF1b"
    L"bNUWZBhdJJwNgvM+YT0IfBAUoiCjYAKIGUQ5gByQXUB3AXawroOpFZYmODshKxRDzzRNCj8NJPEeiR81Tg2MXyLqIIQXSOwOs3VgW4JMBjCDACVNKiJqzC9L"
    L"3yMAnHOqqpIUSYFgCNGRutICjglNBN1pFW8dK//wWOijRjUkxaIAHdYGB6XBIgdKx3DOwFoDYwhRBesx4aQlnK4F6z4i+QSIgJ2AGSAyUMoBrYG0A0n7UJOD"
    L"bQtjEpyNcBngyghbGtjOEq89pvUp+WEJ358DvgeRIbIzlaqCagEhC1GCioqqBlWJqirDMDydCaoaEdEEIDJRsKyZJSWGkE+q54Pqh6uEd88S7rQRuQXqnDHP"
    L"GZcXjL2KkDmGkkEAYYqK0SuaUXDeAU3HGMcIEwSbvcBGcgIxFBaKDEABRQ1QBTYOTAGwEWwZnE0gpyCToGlE6jv4GBCnDpAMnB/C1itoHiRJpqqkAlYQeYIG"
    L"QKMxKiE8xQMAABGgfCNzEZESkRpmMBFEFGMUtEG0GROCFwVtpp9ZRpkxsoxhmOCVMEag84pmEDR9QtsrhoERpwQTE4wRGFEYAEQAWAEWwCSQETAziAuAF4AG"
    L"EAjOdFAeAQwQ7xHWAybyCImRwogUPJKIsiqIWIlZaaNyKaAKCCISAPM0ABZQTiQXOiCgvJmWXgh/SqQClkhGE0EjDAyYGUoEr4w+EhKAPgjaoOimhG6IWPcJ"
    L"w8gIE0O8gJKAVcCiIFUQEkAB4AFkWhC3ADkADpAc0DmABDIKmwdAEqQKmIqIIVPQaKDkoBufIhAroHQhNBEUDBCpEtnNOj/dA1iZiDYynSpYFSwgKDZZ27Gi"
    L"YEFpEjIjyDfJBUGBLgIewBQFrVe0k2D0EX4MGMaEMBrIZEBeQZLAELAIGAKiBCIPogTQEkABKENTDRGAxG2SpMlgDIMyRcoVriCYPANnJYRLqCmglIGIiBQb"
    L"qVEFDxeTiEiEP6aBfKYiJABENi9AYSHIWVDy5t2QQFUwRcHaEyjSZvXHhH4SBB+hU0SYEtKogNcNABDAyGObUgEQAHioWiDlSGogKoA4kCYYAjgjEDPYMIwz"
    L"MM6CnAVsDnAOsAPIfMKCzx5PB4CgClIoVC9cibApWZYUlgQGAmhESIQhAGtvAdoA0E2CaRKoD6DJQ6cE4xk2WCAqDAWwpg0QvHHWBEFMERpGJOkQkSGpgtSB"
    L"FTBmgqEIQwCphWgGoQRlhrKBMm1eD9f3oXatqqpKGzv4CVMfA6CBUK1KqqpQIlX95aU2gQElJoBIISpISTB6oJsUzAlgxhAVU1CEIOAQYUOACREmMGwQaALY"
    L"xI3xmwwFYUICISaFTBGBRnhtIRrBsGAA1kZYihAIoBY+ZIgxIQkgRJtMRbJJpnjkXI/eFBep7BP68ZMe8JjX0MM3IpDSplyRgYARhBAVaCdFMQhEAWLBlIDg"
    L"AfUCGwTsBeQFGgAJihgJEYSkF7mFFcwCpgiWAARAxGwM0wHY3BYqCiECbbRzpIkhkQFNMEgAR7BJYJKLiRNUiXSDzEZ5f0pIfGYOuLj3L2s1GSQAXhVDYkAU"
    L"S9rE5RQ3XY6QgBQV5IEsEqInkDcYR4t2yjEGRhLBEHNEZRhOKM2EmengeADUQVOCxgBRgmGFMQILArMFq4EIw3gPFz1yTRCeAPZwHGE54RNR8Jm9jycAkEe5"
    L"aQMckV4UaoKQQVDCKAREA0RFFMYShBAAhiIkhUQFBSCLjCIaUGD0Y4ZmLJGihVdgNxSIYmApojY9nF0DJgBpQKkJpBEiBENpwxcIoGgBdZDI0BCQpxGFCogs"
    L"lCcYjrAkSKSb9b4oAqpIRJoAESHRT+EBQBLWTQYQASCq+jERWRVIShQSgERAIEAZgQk+KViBkAQSBBTT5jJJQREYIiOJBcTBS4agFgIGQ2Hpggc8ulGCFUFS"
    L"hkmAgWyWURMQAY0MTB4UPExSNZIIENBDznMxeRGhJAIFRYhGiCSRpFlWPkmFe+fUqQppirLhCiHJJrY32VDAGmAlIBMPSLgAx6CCwQwKA0FA2mRnirAU4EwE"
    L"QEgZEGEQbUKZTSiyAGOACIs+FoCvARmA6BD8DF2oIGrAJGAjD8MaAkaKijAyxhHoJ0WMBdjmMOLAaggXpUtFSFIEkU4KeAgCgPTpewHvRQsOEJ0ENCWhFITY"
    L"KQAkZPCYocEu1mhoABlFnjnsFRkWGcFAkFJEigkiESwJRgUQwpQKDLFEVIvSehyVS5R5Qi81bg+XkWBR8QSfLIZQY0w5RA2INkny4R5aQZAoiJOH70ZMvUBl"
    L"jpz3UMUZZikjA1ZsyrSqRgUwqWKKghBjTE8NgSkEyYQCxI7Q1AHURjVjEOuSkiH1qFJDB3QPnzf3kLsVsixhVmc4mJVYlAaOgKQRKSWICEjlYSqBqEWCQyJG"
    L"xoKSR8zdhHPZxb80Dj9tP49cE6IwvDgk3TSRAd2kINWHrWQgCdLkEfsBOkW1WtCCL2Fv2gdCRXViYogwRbDGAGgvQn1QnUQ4xhjkCQCqaRJlDki2A6RJyk1U"
    L"13qxdUzkSCdTyyk/Q+/D2/dwubiPygXdWeQ43Klpq8qROYJSQhKFqG4SEAikCssKYxTKAqMGXchxMtS43x/gR+sX0E45OPHm/0hgWB7rY22SsGGCIQKrQL2H"
    L"DoPyOKFi0ktmQWG6RC5UZCOIEMTCR8epJ8haVNuUaPAqoVt3T4bAarXS7cp5qk1PEtcKXgW4dkzGlQJGmkyt53REv4CzP4XPf4F5OWJ/UeLSzgKLeYUsNyCj"
    L"SCobOUs3Rx8MFIXxKN0E2AjEDL9o9/FPJy/gx+vP4a3mBXzY7EFDDkWEsRNK68EkUDAUDCKGMwxrGBYCBA/pe9ipx4ID2iKDm+ZYTAXNE2lpJFp4bzl1BFlH"
    L"0W5IOo6TCU3TPAnAfD6XMDYRKYyaUidKbVLTB+FZSMiMeJTaYo9OUJjbUPchFvmIg2qGg1mP+WKGrHAgu+FdQoSkvMnkEGSuB7IesB7wJYQNfto8i14q3B4v"
    L"4177LOArgOLme9kI+wgACzaMzG1UJwuBiEeSFhxbbNEATIRdb3EUHUIULSkmo9EbSM+qfUwYYuApxhTrun4yBE5OTnSRI2gII6CdKLqoNAQhH1MqEQM5mTCj"
    L"HrnpQLbF3HrsOMbCVchcDmQPu/8KQwSDh3GcAOcBNwLGAyCUNsCwIqrFkAogzoCYbb4uFpAckWUzRbIQZoixSI7BJIjkEbwD2FBQh4UknCegj9ApJkkUIyRO"
    L"BtID0olq71Un7zk2Z/mTHpDnudK4jFEXo2rqVHSdRHof4+QDEolXJ4KMDKxxYJsjNwSmAkkzqGQgyTZs01yQJ2IAZrOqHADKLhhphiAGIgSGwFIETARMtpmR"
    L"I8AxNnqZBdjCOgNXMGwOZWZSzwhiCGI0JgNvBZMmDFHUhxQjvNcYBkmpg8haVTvRNE4UonMnTwJw+/Zt/dx+HRBkUMFaVZsYQxv8OI6jjapRSSwsz2GyA7Dx"
    L"qnaCR44+zBB8CccOVhlkCWQJQoxEDKKA/FE70gM+Rx9ypEQXTHAAXLtJdpaALCLLEzJDIN7wAOsULmdwpgAlON5wkqAJdUooigTmCJEowac4iZ/Ex06iNCq6"
    L"UlCDJP0UYzi5+xQP2NraEj+uvMatjkhXKcVVjGMzjl2fsQngkFhzS/aAbPkCkHKIbeFJgGjgRwuHzYthwWQgzEgEENmN8sMCqAFChjE4JCEYRJRmQuaGjaJj"
    L"DcgJKifIHYOtgG2CtYAx2Ow6NSDniDIbAQTUmrCXR8yyABavkw+p94PXwXcxxnOBnirkXEjWQxBf14dP5oAfvPii/LsPfjglCo0knImEkzD2p0O/OmC1u+pk"
    L"TjZ3xh4xGweHLWE6JaUlpdRDfQJRABkDawxgHVQZAgWpQIhBD5U24Q1Px2b/wCQwD/k7ACaCMQzjGCZjGAsY0o2GED04eeQS4TggL0W3LemhE97OolqMMg1j"
    L"bGXqZRxWg/cnkuJ9AT1IbJcObtw+eCDA5oSZJSKoKuHmTd196aVpykxjSE80+QdDvzpmhMsyZZ1W5Uh1mWX13ObZHpgO1MhHgP8Amiao7wEiUGZgNAMrQcAw"
    L"m+NgYFIwZLNnp40qTKQbZqd8oQBZiBo4vWBPhgFrAAuoRKQQQZMHh0kLTrSdJ92rSfcr0r2MZVuTFinEMPR+6Ydexu58GPz9FNNdMXo/62W5xHL8pzdfFeBN"
    L"EhGwiNC1a9cIgPzvd94JPz8760zpzqdpOm3XZ+ft6sF6vVqO7eDDJIVEdwidfQE8f0m5fF6VF5AEyDRBfA+ECSQCA4IhBoPAShtVhxSWFOYh0Xm06gxRg0gG"
    L"QhYwFmQ3chc5BgxBVBF9ROgmSDsiGybsasTnStIvbRl9ccF6qVItyMs0DLFZt8PJqm2a9XDSx+GYiU7b9vb6gzdf9cANvbCZ7M2bNxm/3PPJrVu3/O///u93"
    L"Iu0qBF2LzyYJIi6f05SsSXabTTUXY2ugP4e05cX2dwIhwZXFxWaSwGDwhsNdvDa/0ZPK1EXBIJBj2Fzh8k3SMxkBSEheEL2H9CPM1MOUwBwWzxQWLywsFrlF"
    L"7AjLPqH1ozZtG9t1NyQ/rqNOS9m9tH7zzTcj8OajW77xxhtsz8/P+cqVKx+TSqbpdwZj/r4N4zBIWUSC03LynARsXEE2n8FlJOprGmHUeyH1HsqCLKbNvoUY"
    L"YAtSAWkCkQXIbFjdhUahqlDd6M7Mm36cLQl5TchrRVEasAEkClQVEiL8NMFOE9QRcmN0p2I9nFvdyhM6MdqzaIqTdF0fl007TkPfaRHb/379xoQbv7TxypUr"
    L"dHx8zHznzh3z9ttvf0w1+e53vxmbZjmMox/6aZp8CCGEkCRFIY3iDJLZCPqalNUn1ikYTJER0kO56+KoMRkA9gIAu2F29EivfCTbMG9ogi0IeQUUFVDkQG6B"
    L"DIAVAaUIpADVQEQBmVUtM2BeGpllJhWOoyH1KcRxHKex64ahafrhdt+MF+r+o/H222/T3bt3iZumeYpkROq9nfwUhxRlLTE1qrFRmboUOh/HtYSxpRAiJ3WU"
    L"eEbJLDTRDFEdYgJCSIgxQpJsVCbZyL9PPZhIm04xGcA5Re4EGSdYDTAxgL0Hx4AMSSsrmBWqswooCiFrhVQiiUgSkVFF1kllGWM8D8E3fRiH9fEYnnJbnJ2d"
    L"0RPH5DbuC12v13G7ztYp4ViUbkuSOk69Hdanu00WquCCo5CM2m2Y6lmwZWXXqUDYTwLwAA4RaiwsK8QJ2Oij+GemTfvLbBgfMW9kdxXYFGCmCFVB9ILYB9A4"
    L"oqaIfGZkN8vomS2i3Rmx0ZH7bqCoY+zafpimcKYidxW4m5KchJi6rf39hIuT8E+cFo8xyq1btx59cP36NQJuYBgu+aJ4cO5S8QEYLsYgfdfo2RmzhHVWl7aY"
    L"lQbOXYabG3W6E40eQ/TEjkPH3q/BhkFZgTy3yDXBMi6YB8Eww1gL4xyMsxvZXAEXElzvQTQgeo9xCEg+IteIrSzJpS2TnpsXeG6h9miu7HTA6rw1aerj0K1X"
    L"6677hQ/xXVL8LKRwOw2++fDkJF67do1ee+01woU0/PAkvJ2mSV5++eVHAFy5coUA6OFhH0Lwp2NUYqbOez+ulmfwviv6dTmbzRazg4Nd7CwOUVV7UpjLEf5D"
    L"ih3R0I+k0hKxwBQKKQvkKigeqtOJADVgNjDGXGxxAU2CbIpwaQDHNfzQIwwTNEVkJenhzMmXD8r40r7BQRkp155jv8Tp2Yl0Xdv3XfcgDON7o/c/Sqw/ndJ0"
    L"b4lx+c78MF6/fl1v3rxJN2/eBABc2Cz26Ogo3bhx42MJ4sJV5JVXXmmOjsphschX5+dd6ttV6XK729X13tZWmnNWl1m5i2JWK+fbABFkWFOIS0TfAwiwiUAK"
    L"jKSoIHAxISVCHAXidSOaioBSAocAEzwM9TCxgxtaZNMEwwk7laVnK8KLW0Ivbludu6TjusP99SlOT4770/PVWdt2tzXF98DpnXp3973xn/+52QYibt5M169f"
    L"5ytXrjyy8caNG3rt2jWx3/72tzdF+7Fx/fp1AiA/+MEPAoDwve99r/+jP/ojJ6HbdUV2FPz2gSKv87rbr2qfZ8WcmSvndIcSXzaUrQmJVGRASAY8KfUYkYeI"
    L"yk4YYkDbD+hXA6b1iNCPSMO00Vl5ApkemQ7I2WudR5Q58MwC9Ows2YPC84KTmNhxHJrUrlfjarU8OT5d3Vk264/Ex4+qyt7+b//1z44/64kWAPj2t78t9qIB"
    L"9rEv3rp162OAiAhu3/4/Z3W2dzufbb3nTLbd571brdeSn57vqaKOW4Wb5RmcvQRTidpsO8bYagijmcKaEQIREkaM6LzirG+wOm/QnzXwqxZxaCESkOwEKntU"
    L"uZdFTlJnhWxVjMM53HNbRBWNZuwm48e1LM/Pu3a9Pum64YO+H95ZN93Pm3a4Eyqc/SrjN46uT+8MPZ4THo6//dt/Hv7z1//DcVXLe6pUTsHTujlTUmAa186P"
    L"W/n+To1FvY16VqXMPBuib5DWZxib2xSHAckzuSDopoizdkSzbDE1a2jfwMQ5iDzYeGR20O1F0ud2snS0VcS92mLhApU8OfUdTrolVqtlWK/X56um/cAH/2Mi"
    L"/JjYvOdTPP67/9n9qx+geAKAt99+W69fv643btz45J9079mXmqqqbldV5mIM1K3OTBi6bOiqwo87e9Aja+w+8moHRWXVuIY4zKG9IEiH5FfgcUA/jOi7DGlg"
    L"WJ8wkwBvJqgFFmXA9jxhf4fw7CWHF/YKHJZWOUSM7YSz5hz37j9I56tm1fX9nRj9O6L043pW/owzc3tWoPk7fO+JJuD169f1+vXrvxqAj1msSq+99hoDwOuv"
    L"v65vvPHG+N57750cH6/4wYP3Tdsu87HXYprKnDQhz4vtrKgzVywsmYwYC4KNbIsB8AMgCao5ICNsKDAr93DIMyTJsG0MkDHqmcXlHaWjPTKHCzI7ZbSVTRr9"
    L"YPyw1uVyGU6XzfL4rLndD+PPGfJONSvffe5w+8ODg2dPXnyRhy996UvARUvzIsF/ajh8kphtGjC06ZFfu3aN7969awDgO9/5TgRA7wPZP9z8m/n3v/+/jprz"
    L"By+p4EpRz1/e2tr/4v7hM8/uHRztX7r0TLazs42qsGBM0OkM0t8HxgfQ6QzTOGHZW5yMOzgOR7rEZRrsNpBlKMqE7VnEwUJwUBG2rMCGCX2zxPH9Y3/nwenp"
    L"nQdnt4/P1++243TLGby1v6jf+cpXfvveH/7hf2mwOaiir776qgFexauvQm7cuCGPtv0Xa/tpHqC4YEwPx9fPz+UmfnloSkSm9w9KeK/kU2THhqCIPkTfrFtR"
    L"OnYxxoPgR+zubGFWZyiKbZg8B6V9IA7Ig4edCGUodU/mGGmu0VRE1sDYpM4GKkyA0wlT2+G8WeL85ASrZbNq2+7DGMNPiPATUv1J8Ok97/2951PZAJiYWVUV"
    L"V69eVeAWgJcfevPjNn6qB3wcDVW6KIm4ceOGPP75t771nzK0Rwup3OXcFJ+PMF82hn8ny7LfKcrqi9vb2ztHly/h4GAf21tz1FWRnGVVSZxSpJSgSRkCq8oO"
    L"CiI2RlRFvR94HDrTNissz05w/OAB1k1zPg7juz6Gt0KUtxLRT9KkH/Qc790Fmr/5sz/72IOc165dY2AT+59VEX6dp8YegXVxwekf//Eflz/84Xvp7t0fx9PT"
    L"09T3rQwD0jQVvcp4ZDltG4PMWAtyuVpYC7VWNTNKAqJEhkSZRmxEMk6iGiSMEruWVqdnev/BiT8+OV+1XXt3HKefMeitPLc/2d/be/+3j47uv/h7v7f+yle+"
    L"EujP//xXLuhvBMBF9nzqhb/61a8GEWn+8i//Eqenp9J160iSBonlqTX8bF/Xh+t1u2Pd+cwHLYxzpYILVbXQxIaELUUYikoqwkReFeM4xaFd90Pfte3QD+dd"
    L"PzxYr/s73Tj93DK9u8gXHx0d1cdX//iPV8z8qQ9NXr9+/VdxgV9xQmSz0g9bdI//DGATV8wc//qv/7r13mvfr4MxrnUhP04xPTsM4/Or1eq5mPTSctXuEttN"
    L"B19VGWIZAsMJhkRYJQLqoRhC1PNpDGdN293z0/ALifEXPvg7Q9/fhdX7OC6WW1tNx8zp8Xz1+Bxv3LiBi1L+mSD8ui5DDyvEJz//2te+ZqZpci+9dDSv68P9"
    L"uq6P8jx/Mc/Ll6w1X2BjngF4n5hmUOTM5KBijQGgIioaVGRUUKMiD5LKbR/Ce2H073Tj+P56vb67Xq/PPvoIbZ4/CJ98+usTNv3Klf+NAbgQEx+NxzZSD4/Y"
    L"4i/+4i/mH3300VHTNC8BuALV32bC54lwiQ3PAS7YUAawVSUWUFSREEUGVVmqyB1V/FwhP2LVHznn3vmt35rd/9M/vdF/cu6Pz+exFf9XA/AUefKzAbhy5Qq9"
    L"8cYbDIAv3p8Iiz/5kz9ZX7p06XhYr8+a5rxZrc771eosrNer2K6X0rVLaddrXTcN2rbVdbPWZdPJatWm5Wodz8/X/ny57M9Xq9Vp05zOZrPjTxj/0NCPzeXq"
    L"1auEX3NR/y9b9M+RMpkKZgAAAABJRU5ErkJggg==";

// Smaller variant of the shield asset, used on lower-resolution displays
// (e.g. ~1366x768 and similar common laptop panels) to keep the icon crisp
// without downscaling a larger source image.
static const WCHAR icon_shield_small_b64[] =
    L"iVBORw0KGgoAAAANSUhEUgAAABAAAAAQCAYAAAAf8/9hAAAC9klEQVR4nG2TTWgcdRjGf//5yM7sxP2o2aRGa5rDVgUjEgpV0UOFzUG9RBGhohfxIAiFTXPTi0IRY2YuoifFU1i9LEgMIhK9iEKMhZWUYmqaQJqEWdPsrNmZnZ2Pv4fYmMa+l/fyPD/e93l5BXeparU6Ojg4+LkQ4hFASdO00Ww2X7Fte/e4Vhwzni6Xy9NCiJfGx8dP5HI5VUop2+12vLS0dEtV1a9XV1c/sG17/Q7A1NTUC6VS6V1FUUYmJiaKQgjt0o++0sLgo+Kb5PIFvPw7vf7+/nRxcdFL03Sl2Ww6s7Oz8xqAaZqXK5XKw5Zlac9/qwo96HDh/Bm+/HmL+/Mup8abXLtysa+zM0ylcllN0/SZer0+AswrAIqiWIVCQat8lxPnRi0uPPsgV3clcRDRly0h9JcZO6dzcnidcOktPZvNKqqqZgCU26tIKens74Ou88vNHldXW+itAEUN0NQNpHyckbJPTHJHiNq/PRXiIM9fNzyinsDa9oiDGEXvcmv9CqqmoWYstEwKgJTyP4CU0hdCyDj4W4SxDt0OfhSj6DoyhtBTSBH0ejEiUgFSKeXeISBJkmXf9898cuL1zPkn+skWMwd7CcnoF/OEsaBPE+QzCqf2b/Dx2TBJkuT3wwziOP7Ndd3wsYESGjpG9h6MooEQCgiFxBzCGBhB3jdIsziA67qtOI6XjwK+aTQaW/rZT6O224PIgOhgCkWAmTUxCymFtXXef7ovWllZ2Y6i6KtDgG3ba67rbgoh0r/CIfwgQaZZEKBpguEHUiy/w70Zj0dLauK67jXHcTaPnpEgCF6bm5vbKox92LtxXefmnz7hXkoGyDX+YGBjGefFfFir1Ta73W71tu8Q4DjOju/7b9dqtZb10Hu9be8pfvo+Ymj7OmOnd3FePRnW6/W27/sXHcfZueszAUxPTz9nmuZnk5OTRcMwNEB6npcsLCzsBUHwxszMzMJR/f8AANVqtWwYhq3r+pOAGkXRD91u95Jt22vHtf8AU4dOukbuXlEAAAAASUVORK5CYII=";

static HICON Base64ToIcon(const WCHAR *b64) {
    if (!b64 || !*b64)
        return NULL;

    int len = lstrlenW(b64);
    while (len > 0 && b64[len - 1] == L'=')
        len--;

    DWORD outLen = (len * 3) / 4;
    BYTE *data = (BYTE *)malloc(outLen);
    if (!data)
        return NULL;

    DWORD val = 0;
    int bits = -8, pos = 0;
    for (int i = 0; i < len; i++) {
        BYTE v = B64Val(b64[i]);
        if (v == 0xFF)
            continue;
        val = (val << 6) | v;
        bits += 6;
        if (bits >= 0) {
            data[pos++] = (val >> bits) & 0xFF;
            bits -= 8;
        }
    }

    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, outLen);
    if (!hMem) {
        free(data);
        return NULL;
    }
    memcpy(GlobalLock(hMem), data, outLen);
    GlobalUnlock(hMem);
    free(data);

    IStream *stream = NULL;
    if (FAILED(CreateStreamOnHGlobal(hMem, TRUE, &stream))) {
        GlobalFree(hMem);
        return NULL;
    }

    HICON hIcon = NULL;
    if (g_hGdiPlus && pGdipCreateBitmapFromStream) {
        void *bmp = NULL;
        if (pGdipCreateBitmapFromStream(stream, &bmp) == 0 && bmp) {
            if (!pGdipCreateHICON) {
                pGdipCreateHICON = (GdipCreateHICONFromBitmap_t)GetProcAddress(
                    g_hGdiPlus, "GdipCreateHICONFromBitmap");
            }
            if (pGdipCreateHICON)
                pGdipCreateHICON(bmp, &hIcon);
            pGdipDisposeImage(bmp);
        }
    }
    stream->Release();
    return hIcon;
}

// Decode Base64 PNG into a GDI+ Bitmap* (caller must pGdipDisposeImage).
static void *Base64ToGdipBitmap(const WCHAR *b64, IStream **retainedStream = NULL) {
    if (retainedStream)
        *retainedStream = NULL;
    if (!b64 || !*b64 || !g_hGdiPlus || !pGdipCreateBitmapFromStream)
        return NULL;

    int len = lstrlenW(b64);
    while (len > 0 && b64[len - 1] == L'=')
        len--;

    DWORD outLen = (len * 3) / 4;
    BYTE *data = (BYTE *)malloc(outLen);
    if (!data)
        return NULL;

    DWORD val = 0;
    int bits = -8, pos = 0;
    for (int i = 0; i < len; i++) {
        BYTE v = B64Val(b64[i]);
        if (v == 0xFF)
            continue;
        val = (val << 6) | v;
        bits += 6;
        if (bits >= 0) {
            data[pos++] = (val >> bits) & 0xFF;
            bits -= 8;
        }
    }

    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, outLen);
    if (!hMem) {
        free(data);
        return NULL;
    }
    memcpy(GlobalLock(hMem), data, outLen);
    GlobalUnlock(hMem);
    free(data);

    IStream *stream = NULL;
    if (FAILED(CreateStreamOnHGlobal(hMem, TRUE, &stream))) {
        GlobalFree(hMem);
        return NULL;
    }

    void *bmp = NULL;
    if (pGdipCreateBitmapFromStream(stream, &bmp) != 0)
        bmp = NULL;

    if (bmp && retainedStream) {
        // Il chiamante rilascera' lo stream solo dopo GdipDisposeImage.
        *retainedStream = stream;
    } else {
        stream->Release();
    }
    return bmp;
}

// Scale a GDI+ bitmap to size x size with high-quality interpolation.
// Pixel format 32bpp ARGB = 2498570 (PixelFormat32bppARGB).
// Scale a GDI+ bitmap to size x size with high-quality interpolation.
// PixelFormat32bppARGB = 0x26200A
static void *ScaleGdipBitmapHQ(void *src, int size) {
    if (!src || size <= 0 || !pGdipCreateBitmapFromScan0 || !pGdipGetImageGraphicsContext ||
        !pGdipDrawImageRectI || !pGdipDeleteGraphics || !pGdipDisposeImage)
        return NULL;
    void *dst = NULL;
    if (pGdipCreateBitmapFromScan0(size, size, 0, 0x26200A, NULL, &dst) != 0 || !dst)
        return NULL;
    void *gfx = NULL;
    if (pGdipGetImageGraphicsContext(dst, &gfx) != 0 || !gfx) {
        pGdipDisposeImage(dst);
        return NULL;
    }
    // InterpolationModeHighQualityBicubic = 7
    // SmoothingModeHighQuality = 2
    // CompositingQualityHighQuality = 2
    // PixelOffsetModeHighQuality = 2
    if (pGdipSetInterpolationMode)
        pGdipSetInterpolationMode(gfx, 7);
    if (pGdipSetSmoothingMode)
        pGdipSetSmoothingMode(gfx, 2);
    if (pGdipSetCompositingQuality)
        pGdipSetCompositingQuality(gfx, 2);
    if (pGdipSetPixelOffsetMode)
        pGdipSetPixelOffsetMode(gfx, 2);
    if (pGdipGraphicsClear)
        pGdipGraphicsClear(gfx, 0x00000000);
    pGdipDrawImageRectI(gfx, src, 0, 0, size, size);
    pGdipDeleteGraphics(gfx);
    return dst;
}

// Create a single-size 32bpp-ARGB HICON from a GDI+ bitmap (already sized).
static HICON CreateHiconFromGdipBitmapSized(void *bmp, int size) {
    if (!bmp || !pGdipCreateHBITMAPFromBitmap)
        return NULL;

    HBITMAP hbmColor = NULL;
    if (pGdipCreateHBITMAPFromBitmap(bmp, &hbmColor, 0x00000000) != 0 || !hbmColor)
        return NULL;

    // 1-bit AND mask (zeros = opaque; modern shells use the 32bpp alpha channel)
    HBITMAP hbmMask = CreateBitmap(size, size, 1, 1, NULL);
    if (!hbmMask) {
        DeleteObject(hbmColor);
        return NULL;
    }
    HDC hdc = GetDC(NULL);
    HDC hdcMem = CreateCompatibleDC(hdc);
    HGDIOBJ old = SelectObject(hdcMem, hbmMask);
    PatBlt(hdcMem, 0, 0, size, size, BLACKNESS);
    SelectObject(hdcMem, old);
    DeleteDC(hdcMem);
    ReleaseDC(NULL, hdc);

    ICONINFO ii = {};
    ii.fIcon = TRUE;
    ii.hbmColor = hbmColor;
    ii.hbmMask = hbmMask;
    HICON hIcon = CreateIconIndirect(&ii);
    DeleteObject(hbmColor);
    DeleteObject(hbmMask);
    return hIcon;
}

// Build an in-memory multi-image .ICO (16 + 32 + 48) and extract the size that
// the Control Panel "Notification Area Icons" list uses (typically 32).
// The system tray continues to receive a dedicated SM_CXSMICON-sized handle
// from Base64ToTrayIcon, so tray pixels stay unchanged.
static BOOL BuildMultiSizeIcoBuffer(void *srcBmp, BYTE **outBuf, DWORD *outSize) {
    if (!srcBmp || !outBuf || !outSize || !pGdipCreateHBITMAPFromBitmap)
        return FALSE;
    *outBuf = NULL;
    *outSize = 0;

    const int kSizes[] = {16, 32, 48};
    const int kCount = 3;

#pragma pack(push, 1)
    struct IconDir {
        WORD idReserved;
        WORD idType;
        WORD idCount;
    };
    struct IconDirEntry {
        BYTE bWidth;
        BYTE bHeight;
        BYTE bColorCount;
        BYTE bReserved;
        WORD wPlanes;
        WORD wBitCount;
        DWORD dwBytesInRes;
        DWORD dwImageOffset;
    };
#pragma pack(pop)

    BYTE *dibBits[3] = {NULL, NULL, NULL};
    DWORD dibSize[3] = {0, 0, 0};
    BOOL ok = TRUE;

    for (int i = 0; i < kCount; i++) {
        int w = kSizes[i];
        int h = kSizes[i];
        void *scaled = ScaleGdipBitmapHQ(srcBmp, w);
        if (!scaled) {
            ok = FALSE;
            break;
        }

        HBITMAP hbm = NULL;
        if (pGdipCreateHBITMAPFromBitmap(scaled, &hbm, 0x00000000) != 0 || !hbm) {
            pGdipDisposeImage(scaled);
            ok = FALSE;
            break;
        }
        pGdipDisposeImage(scaled);

        DWORD xorStride = (DWORD)(w * 4);
        DWORD xorBytes = xorStride * (DWORD)h;
        DWORD andStride = (DWORD)(((w + 31) / 32) * 4);
        DWORD andBytes = andStride * (DWORD)h;
        dibSize[i] = sizeof(BITMAPINFOHEADER) + xorBytes + andBytes;
        dibBits[i] = (BYTE *)calloc(1, dibSize[i]);
        if (!dibBits[i]) {
            DeleteObject(hbm);
            ok = FALSE;
            break;
        }

        BITMAPINFOHEADER *bih = (BITMAPINFOHEADER *)dibBits[i];
        bih->biSize = sizeof(BITMAPINFOHEADER);
        bih->biWidth = w;
        bih->biHeight = h * 2; // XOR + AND
        bih->biPlanes = 1;
        bih->biBitCount = 32;
        bih->biCompression = BI_RGB;

        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = w;
        bmi.bmiHeader.biHeight = -h; // top-down read
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        BYTE *tmp = (BYTE *)malloc(xorBytes);
        if (!tmp) {
            DeleteObject(hbm);
            ok = FALSE;
            break;
        }
        HDC hdc = GetDC(NULL);
        int got = GetDIBits(hdc, hbm, 0, h, tmp, &bmi, DIB_RGB_COLORS);
        ReleaseDC(NULL, hdc);
        DeleteObject(hbm);
        if (got == 0) {
            free(tmp);
            ok = FALSE;
            break;
        }

        BYTE *xorDst = dibBits[i] + sizeof(BITMAPINFOHEADER);
        for (int y = 0; y < h; y++) {
            memcpy(xorDst + (SIZE_T)(h - 1 - y) * xorStride, tmp + (SIZE_T)y * xorStride,
                   xorStride);
        }
        free(tmp);
        // AND mask left zeroed (opaque); alpha lives in XOR
    }

    if (!ok) {
        for (int i = 0; i < kCount; i++)
            if (dibBits[i])
                free(dibBits[i]);
        return FALSE;
    }

    DWORD offset = (DWORD)(sizeof(IconDir) + kCount * sizeof(IconDirEntry));
    DWORD total = offset;
    for (int i = 0; i < kCount; i++)
        total += dibSize[i];

    BYTE *ico = (BYTE *)malloc(total);
    if (!ico) {
        for (int i = 0; i < kCount; i++)
            free(dibBits[i]);
        return FALSE;
    }

    IconDir *dir = (IconDir *)ico;
    dir->idReserved = 0;
    dir->idType = 1;
    dir->idCount = (WORD)kCount;

    IconDirEntry *entries = (IconDirEntry *)(ico + sizeof(IconDir));
    DWORD cur = offset;
    for (int i = 0; i < kCount; i++) {
        entries[i].bWidth = (BYTE)kSizes[i];
        entries[i].bHeight = (BYTE)kSizes[i];
        entries[i].bColorCount = 0;
        entries[i].bReserved = 0;
        entries[i].wPlanes = 1;
        entries[i].wBitCount = 32;
        entries[i].dwBytesInRes = dibSize[i];
        entries[i].dwImageOffset = cur;
        memcpy(ico + cur, dibBits[i], dibSize[i]);
        free(dibBits[i]);
        cur += dibSize[i];
    }

    *outBuf = ico;
    *outSize = total;
    return TRUE;
}

// Pick the best matching image from an in-memory .ICO and create an HICON of
// the requested size. Parses ICONDIRENTRY so CreateIconFromResourceEx gets the
// correct per-image byte length (not "rest of file").
static HICON ExtractIconSizeFromIcoBuffer(BYTE *ico, DWORD icoSize, int cx, int cy) {
    if (!ico || icoSize < 6)
        return NULL;

#pragma pack(push, 1)
    struct IconDir {
        WORD idReserved;
        WORD idType;
        WORD idCount;
    };
    struct IconDirEntry {
        BYTE bWidth;
        BYTE bHeight;
        BYTE bColorCount;
        BYTE bReserved;
        WORD wPlanes;
        WORD wBitCount;
        DWORD dwBytesInRes;
        DWORD dwImageOffset;
    };
#pragma pack(pop)

    if (icoSize < sizeof(IconDir))
        return NULL;
    IconDir *dir = (IconDir *)ico;
    if (dir->idType != 1 || dir->idCount == 0)
        return NULL;
    if (icoSize < sizeof(IconDir) + dir->idCount * sizeof(IconDirEntry))
        return NULL;

    IconDirEntry *entries = (IconDirEntry *)(ico + sizeof(IconDir));

    // Prefer exact size match; else nearest larger; else largest available.
    int best = -1;
    int bestDiff = 0x7fffffff;
    for (WORD n = 0; n < dir->idCount; n++) {
        int w = entries[n].bWidth ? entries[n].bWidth : 256;
        int h = entries[n].bHeight ? entries[n].bHeight : 256;
        if (entries[n].dwImageOffset >= icoSize)
            continue;
        if (entries[n].dwBytesInRes == 0)
            continue;
        if (entries[n].dwImageOffset + entries[n].dwBytesInRes > icoSize)
            continue;
        if (w == cx && h == cy) {
            best = (int)n;
            break;
        }
        int diff = (w - cx) * (w - cx) + (h - cy) * (h - cy);
        // Prefer not-smaller-than-requested when possible
        if (w >= cx && h >= cy)
            diff -= 100000;
        if (diff < bestDiff) {
            bestDiff = diff;
            best = (int)n;
        }
    }
    if (best < 0)
        return NULL;

    return CreateIconFromResourceEx(ico + entries[best].dwImageOffset, entries[best].dwBytesInRes,
                                    TRUE, 0x00030000, cx, cy, LR_DEFAULTCOLOR);
}

// High-quality icon for Shell_NotifyIcon.
// Source PNGs are 32x32. We rebuild a multi-size ICO (16/32/48) with bicubic
// scaling, then materialize a sharp 32x32 HICON for the shell.
//
// Why 32x32 (not SM_CXSMICON):
//  - System tray scales 32 -> 16 cleanly (same as before; tray look preserved).
//  - Control Panel "Icone area di notifica" list uses ~32px and was showing a
//    soft/sgranata glyph when the only available image was poorly converted.
static HICON Base64ToTrayIcon(const WCHAR *b64) {
    void *bmp = Base64ToGdipBitmap(b64);
    if (!bmp)
        return Base64ToIcon(b64);

    HICON hIcon = NULL;
    BYTE *icoBuf = NULL;
    DWORD icoSize = 0;

    if (BuildMultiSizeIcoBuffer(bmp, &icoBuf, &icoSize) && icoBuf) {
        // 32x32 is what the CPL list needs; tray will downscale for the area.
        hIcon = ExtractIconSizeFromIcoBuffer(icoBuf, icoSize, 32, 32);
        if (!hIcon)
            hIcon = ExtractIconSizeFromIcoBuffer(icoBuf, icoSize, 16, 16);
        free(icoBuf);
    }

    if (!hIcon) {
        void *scaled = ScaleGdipBitmapHQ(bmp, 32);
        if (scaled) {
            hIcon = CreateHiconFromGdipBitmapSized(scaled, 32);
            pGdipDisposeImage(scaled);
        }
    }

    pGdipDisposeImage(bmp);

    if (!hIcon)
        hIcon = Base64ToIcon(b64);
    return hIcon;
}

static BOOL FileExistsW(const WCHAR *path) {
    return GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES;
}

static BOOL LoadActionCenterIconFromDll(const WCHAR *dllName, int index, HICON *outIcon) {
    WCHAR fullPath[MAX_PATH];
    if (wcschr(dllName, L'\\') || wcschr(dllName, L'/')) {
        if (!FileExistsW(dllName))
            return FALSE;
        StringCchCopyW(fullPath, MAX_PATH, dllName);
    } else {
        UINT len = GetSystemDirectoryW(fullPath, MAX_PATH);
        if (len == 0 || len >= MAX_PATH)
            return FALSE;
        StringCchCatW(fullPath, MAX_PATH, L"\\");
        StringCchCatW(fullPath, MAX_PATH, dllName);
        if (!FileExistsW(fullPath))
            return FALSE;
    }
    HICON hSmall = NULL;
    int count = ExtractIconExW(fullPath, index, outIcon, &hSmall, 1);
    if (hSmall)
        DestroyIcon(hSmall);
    return (count > 0 && *outIcon != NULL);
}

HICON LoadActionCenterIcon(int index) {
    HICON hIcon = NULL;
    if (LoadActionCenterIconFromDll(L"ActionCenterCPL.dll", index, &hIcon))
        return hIcon;
    if (LoadActionCenterIconFromDll(L"actioncenter.dll", index, &hIcon))
        return hIcon;
    if (LoadActionCenterIconFromDll(L"shell32.dll", 56 + index, &hIcon))
        return hIcon;
    return NULL;
}

void InitFlyoutIcons() {
    // Clean up existing flyout flag bitmaps
    if (g_pBmpFlyoutGood && pGdipDisposeImage) {
        pGdipDisposeImage(g_pBmpFlyoutGood);
        g_pBmpFlyoutGood = NULL;
    }
    if (g_pStreamFlyoutGood) {
        g_pStreamFlyoutGood->Release();
        g_pStreamFlyoutGood = NULL;
    }
    if (g_pBmpFlyoutWarning && pGdipDisposeImage) {
        pGdipDisposeImage(g_pBmpFlyoutWarning);
        g_pBmpFlyoutWarning = NULL;
    }
    if (g_pStreamFlyoutWarning) {
        g_pStreamFlyoutWarning->Release();
        g_pStreamFlyoutWarning = NULL;
    }
    if (g_pBmpFlyoutAlert && pGdipDisposeImage) {
        pGdipDisposeImage(g_pBmpFlyoutAlert);
        g_pBmpFlyoutAlert = NULL;
    }
    if (g_pStreamFlyoutAlert) {
        g_pStreamFlyoutAlert->Release();
        g_pStreamFlyoutAlert = NULL;
    }

    // Clean up existing shield bitmaps
    if (g_pBmpShield16 && pGdipDisposeImage) {
        pGdipDisposeImage(g_pBmpShield16);
        g_pBmpShield16 = NULL;
    }
    if (g_pStreamShield16) {
        g_pStreamShield16->Release();
        g_pStreamShield16 = NULL;
    }
    if (g_pBmpShield64 && pGdipDisposeImage) {
        pGdipDisposeImage(g_pBmpShield64);
        g_pBmpShield64 = NULL;
    }
    if (g_pStreamShield64) {
        g_pStreamShield64->Release();
        g_pStreamShield64 = NULL;
    }

    // Load flyout flag GDI+ bitmaps for high-quality rendering
    g_pBmpFlyoutGood = Base64ToGdipBitmap(icon_id0_b64, &g_pStreamFlyoutGood);
    g_pBmpFlyoutWarning = Base64ToGdipBitmap(icon_id1_b64, &g_pStreamFlyoutWarning);
    g_pBmpFlyoutAlert = Base64ToGdipBitmap(icon_id2_b64, &g_pStreamFlyoutAlert);

    // Load flyout flag HICON fallbacks
    g_hFlyoutIconGood = Base64ToIcon(icon_id0_b64);
    g_hFlyoutIconWarning = Base64ToIcon(icon_id1_b64);
    g_hFlyoutIconAlert = Base64ToIcon(icon_id2_b64);

    // Load SHIELD GDI+ bitmaps for high-quality rendering.
    // Both the native 16x16 and the 64x64 source are decoded once;
    // the paint site picks between them based on the actual DPI-scaled
    // draw size, since resolution and DPI are independent.
    g_pBmpShield16 = Base64ToGdipBitmap(icon_shield_small_b64, &g_pStreamShield16);
    g_pBmpShield64 = Base64ToGdipBitmap(icon_shield_b64, &g_pStreamShield64);

    // Load shield HICON as fallback (always from the 64x64 source)
    g_hShieldIcon = Base64ToIcon(icon_shield_b64);

    // --- FALLBACK CHAIN FOR SHIELD ICON ---
    // If the embedded shield icon failed to decode, try system DLLs
    if (!g_hShieldIcon) {
        // First try imageres.dll (Windows 10/11 native shield)
        ExtractIconExW(L"imageres.dll", 73, NULL, &g_hShieldIcon, 1);

        // If still not found, try shell32.dll (fallback for older Windows)
        if (!g_hShieldIcon) {
            ExtractIconExW(L"shell32.dll", 77, NULL, &g_hShieldIcon, 1);
        }
    }

    // Also ensure the GDI+ shield bitmaps have a fallback
    // If GDI+ failed, we'll still have the HICON from above
    if (!g_pBmpShield16 && !g_pBmpShield64 && g_hShieldIcon) {
        // GDI+ bitmaps not available, but we have the HICON - that's fine
        // The paint code will fall back to DrawIconEx
    }

    // Fallbacks for flyout flag icons if Base64 decode fails
    if (!g_hFlyoutIconGood)
        g_hFlyoutIconGood = LoadActionCenterIcon(0);
    if (!g_hFlyoutIconWarning)
        g_hFlyoutIconWarning = LoadActionCenterIcon(1);
    if (!g_hFlyoutIconAlert)
        g_hFlyoutIconAlert = LoadActionCenterIcon(2);
}
void FreeAllIcons() {
    if (g_hProblemBalloonIcon) {
        DestroyIcon(g_hProblemBalloonIcon);
        g_hProblemBalloonIcon = NULL;
    }
    if (g_hFlyoutIconGood) {
        DestroyIcon(g_hFlyoutIconGood);
        g_hFlyoutIconGood = NULL;
    }
    if (g_hFlyoutIconWarning) {
        DestroyIcon(g_hFlyoutIconWarning);
        g_hFlyoutIconWarning = NULL;
    }
    if (g_hFlyoutIconAlert) {
        DestroyIcon(g_hFlyoutIconAlert);
        g_hFlyoutIconAlert = NULL;
    }
    if (g_hShieldIcon) {
        DestroyIcon(g_hShieldIcon);
        g_hShieldIcon = NULL;
    }
}
// ============================================================================
// Security State
// ============================================================================
static BOOL IsProblemTypeAlreadyDetected(const int *problemTypes, int count, int type) {
    for (int i = 0; i < count && i < MAX_PROBLEMS; i++) {
        if (problemTypes[i] == type)
            return TRUE;
    }
    return FALSE;
}
static BOOL IsProblemTypeCritical(int type) {
    // Single source of truth for "critical" problems. RDP-without-NLA is
    // counted as critical too (it was previously the only check that bumped
    // criticalCount manually, which could desync from this table).
    return (type == PROB_FIREWALL || type == PROB_AUTOUPDATE || type == PROB_ANTIVIRUS ||
            type == PROB_RDP_NLA);
}
// All Check*() functions below build their results into a caller-owned local
// array/idx/criticalCount instead of touching g_ProblemTypes directly (review
// issue #3): CheckSecurityProviders() only takes the exclusive srwLock for the
// final publish, not for the whole battery of slow checks.
static BOOL AddProblem(int *problemTypes, int type, int *idx, int *criticalCount) {
    if (*idx >= MAX_PROBLEMS)
        return FALSE;
    if (IsProblemTypeAlreadyDetected(problemTypes, *idx, type))
        return FALSE;
    problemTypes[(*idx)++] = type;
    if (IsProblemTypeCritical(type))
        (*criticalCount)++;
    return TRUE;
}
static void CheckWscProvider(DWORD provider, int problemType, int *problemTypes, int *idx,
                             int *criticalCount) {
    WSC_SECURITY_PROVIDER_HEALTH health;
    if (WscGetSecurityProviderHealth(provider, &health) == S_OK) {
        if (health == WSC_SECURITY_PROVIDER_HEALTH_POOR)
            AddProblem(problemTypes, problemType, idx, criticalCount);
    }
}
static void CheckDefenderRealtime(int *problemTypes, int *idx, int *criticalCount) {
    RegKey hKey;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE,
                      L"SOFTWARE\\Microsoft\\Windows Defender\\Real-Time Protection", 0, KEY_READ,
                      &hKey) == ERROR_SUCCESS) {
        DWORD dwDisabled = 0, dwSize = sizeof(DWORD);
        if (RegQueryValueExW(hKey, L"DisableRealtimeMonitoring", NULL, NULL, (LPBYTE)&dwDisabled,
                             &dwSize) == ERROR_SUCCESS) {
            if (dwDisabled != 0)
                AddProblem(problemTypes, PROB_DEFENDER_RT, idx, criticalCount);
        }
    }
}
static void CheckUACRegistry(int *problemTypes, int *idx, int *criticalCount) {
    RegKey hKey;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE,
                      L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Policies\\System", 0,
                      KEY_READ, &hKey) == ERROR_SUCCESS) {
        DWORD dwEnableLUA = 1, dwSize = sizeof(DWORD);
        if (RegQueryValueExW(hKey, L"EnableLUA", NULL, NULL, (LPBYTE)&dwEnableLUA, &dwSize) ==
            ERROR_SUCCESS) {
            if (dwEnableLUA == 0)
                AddProblem(problemTypes, PROB_UAC, idx, criticalCount);
        }
    }
}
static BOOL IsServiceStartDisabled(const WCHAR *serviceName) {
    // TRUE only when start type is SERVICE_DISABLED.
    // Any failure (no rights / missing service) returns FALSE so other checks continue.
    //
    // Service start type rarely changes (review issue #6). Cache the answer
    // for a few minutes per service so the periodic refresh tick doesn't
    // open the SCM + service + issue two QueryServiceConfigW calls per
    // service on every cycle. Three SCM calls + three QueryServiceConfigW
    // pairs add up to noticeable CPU use over time, for no benefit.
    static const DWORD kCacheMs = 3 * 60 * 1000; // 3 minutes
    struct CacheEntry {
        const WCHAR *name;
        DWORD tick;
        BOOL result;
        BOOL valid;
    };
    static CacheEntry s_cache[8] = {};

    DWORD now = GetTickCount();
    for (size_t i = 0; i < ARRAYSIZE(s_cache); ++i) {
        if (s_cache[i].valid && s_cache[i].name == serviceName) {
            if ((now - s_cache[i].tick) < kCacheMs) {
                return s_cache[i].result;
            }
            s_cache[i].valid = FALSE; // expire
            break;
        }
    }

    SC_HANDLE hSCM = OpenSCManagerW(NULL, NULL, SC_MANAGER_CONNECT);
    if (!hSCM) {
        Wh_Log(L"OpenSCManagerW failed for %s: %lu", serviceName, GetLastError());
        return FALSE;
    }
    SC_HANDLE hSvc = OpenServiceW(hSCM, serviceName, SERVICE_QUERY_CONFIG);
    if (!hSvc) {
        CloseServiceHandle(hSCM);
        return FALSE;
    }
    BOOL disabled = FALSE;
    DWORD needed = 0;
    QueryServiceConfigW(hSvc, NULL, 0, &needed);
    if (needed > 0 && needed < 64 * 1024) {
        BYTE *buf = (BYTE *)malloc(needed);
        if (buf) {
            QUERY_SERVICE_CONFIGW *cfg = (QUERY_SERVICE_CONFIGW *)buf;
            if (QueryServiceConfigW(hSvc, cfg, needed, &needed)) {
                disabled = (cfg->dwStartType == SERVICE_DISABLED);
            }
            free(buf);
        }
    }
    CloseServiceHandle(hSvc);
    CloseServiceHandle(hSCM);

    // Store the result in the first free (or matching) cache slot.
    int slot = -1;
    for (size_t i = 0; i < ARRAYSIZE(s_cache); ++i) {
        if (!s_cache[i].valid) {
            slot = (int)i;
            break;
        }
    }
    if (slot < 0) {
        // Cache full: evict the oldest entry.
        slot = 0;
        for (size_t i = 1; i < ARRAYSIZE(s_cache); ++i) {
            if (s_cache[i].tick < s_cache[slot].tick)
                slot = (int)i;
        }
    }
    s_cache[slot].name = serviceName;
    s_cache[slot].tick = now;
    s_cache[slot].result = disabled;
    s_cache[slot].valid = TRUE;
    return disabled;
}

static void CheckAutoUpdateRegistry(int *problemTypes, int *idx, int *criticalCount) {
    // 1) Modern GPO: NoAutoUpdate (managed / enterprise environments)
    {
        RegKey hKey;
        if (RegOpenKeyExW(HKEY_LOCAL_MACHINE,
                          L"SOFTWARE\\Policies\\Microsoft\\Windows\\WindowsUpdate\\AU", 0, KEY_READ,
                          &hKey) == ERROR_SUCCESS) {
            DWORD dwNoAuto = 0, dwSize = sizeof(DWORD);
            if (RegQueryValueExW(hKey, L"NoAutoUpdate", NULL, NULL, (LPBYTE)&dwNoAuto, &dwSize) ==
                ERROR_SUCCESS) {
                if (dwNoAuto != 0) {
                    AddProblem(problemTypes, PROB_AUTOUPDATE, idx, criticalCount);
                    return;
                }
            }
        }
    }

    // 2) Service start type: Update Orchestrator (UsoSvc) and legacy WU (wuauserv).
    // Only SERVICE_DISABLED counts as "updates off"; stopped-but-auto is normal.
    if (IsServiceStartDisabled(L"UsoSvc") || IsServiceStartDisabled(L"wuauserv")) {
        AddProblem(problemTypes, PROB_AUTOUPDATE, idx, criticalCount);
        return;
    }

    // 3) Legacy AUOptions (Windows 7 / early 8 style). Silent fallback when absent.
    RegKey hKey;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE,
                      L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\WindowsUpdate\\Auto Update",
                      0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        DWORD dwAUOptions = 0, dwSize = sizeof(DWORD);
        if (RegQueryValueExW(hKey, L"AUOptions", NULL, NULL, (LPBYTE)&dwAUOptions, &dwSize) ==
            ERROR_SUCCESS) {
            if (dwAUOptions == 1) {
                AddProblem(problemTypes, PROB_AUTOUPDATE, idx, criticalCount);
            }
        }
    }
}

const WCHAR *GetProblemText(int problemType) {
    switch (problemType) {
    case PROB_FIREWALL:
        return LOC(STR_MSG_FIREWALL);
    case PROB_AUTOUPDATE:
        return LOC(STR_MSG_AUTOUPDATE);
    case PROB_ANTIVIRUS:
        return LOC(STR_MSG_ANTIVIRUS);
    case PROB_ANTISPYWARE:
        return LOC(STR_MSG_ANTISPYWARE);
    case PROB_INTERNET:
        return LOC(STR_MSG_INTERNET);
    case PROB_UAC:
        return LOC(STR_MSG_UAC);
    case PROB_SERVICE:
        return LOC(STR_MSG_SERVICE);
    case PROB_DEFENDER_RT:
        return LOC(STR_MSG_DEFENDER);
    case PROB_SMARTSCREEN:
        return LOC(STR_MSG_SMARTSCREEN);
    case PROB_BACKUP:
        return LOC(STR_MSG_BACKUP);
    case PROB_WER:
        return LOC(STR_MSG_WER);
    case PROB_DISK_HEALTH:
        return LOC(STR_MSG_DISK_HEALTH);
    case PROB_BATTERY:
        return LOC(STR_MSG_BATTERY);
    case PROB_UPDATE_PENDING:
        return LOC(STR_MSG_UPDATE_PENDING);
    case PROB_RDP_NLA:
        return LOC(STR_MSG_RDP_NLA);
    case PROB_BITLOCKER:
        return LOC(STR_MSG_BITLOCKER);
    default:
        return L"";
    }
}

// ============================================================================
// SmartScreen Check
// ============================================================================
static void CheckSmartScreen(int *problemTypes, int *idx, int *criticalCount) {
    // Check Windows Defender SmartScreen status via registry
    // HKLM\SOFTWARE\Microsoft\Windows\CurrentVersion\Explorer -> SmartScreenEnabled
    RegKey hKey;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Explorer",
                      0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        WCHAR szValue[32] = {0};
        DWORD dwSize = sizeof(szValue);
        DWORD dwType = 0;
        if (RegQueryValueExW(hKey, L"SmartScreenEnabled", NULL, &dwType, (LPBYTE)szValue,
                             &dwSize) == ERROR_SUCCESS) {
            // Value can be "On" or "Off" (REG_SZ)
            if (dwType == REG_SZ && _wcsicmp(szValue, L"Off") == 0) {
                AddProblem(problemTypes, PROB_SMARTSCREEN, idx, criticalCount);
                return;
            }
        }
        // Also check DWORD variant (some Windows versions)
        DWORD dwVal = 1;
        dwSize = sizeof(DWORD);
        if (RegQueryValueExW(hKey, L"SmartScreenEnabled", NULL, &dwType, (LPBYTE)&dwVal, &dwSize) ==
            ERROR_SUCCESS) {
            if (dwType == REG_DWORD && dwVal == 0) {
                AddProblem(problemTypes, PROB_SMARTSCREEN, idx, criticalCount);
                return;
            }
        }
    }

    // Edge/Defender SmartScreen: HKCU\SOFTWARE\Microsoft\Edge\SmartScreenEnabled
    RegKey hKeyEdge;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"SOFTWARE\\Microsoft\\Edge", 0, KEY_READ, &hKeyEdge) ==
        ERROR_SUCCESS) {
        DWORD dwVal = 1, dwSize = sizeof(DWORD);
        if (RegQueryValueExW(hKeyEdge, L"SmartScreenEnabled", NULL, NULL, (LPBYTE)&dwVal,
                             &dwSize) == ERROR_SUCCESS) {
            if (dwVal == 0) {
                AddProblem(problemTypes, PROB_SMARTSCREEN, idx, criticalCount);
            }
        }
    }
}

// ============================================================================
// Maintenance Checks (non-critical, warning-level)
// ============================================================================

// Service start-type lookup with a TTL cache, shared by CheckBackupStatus()
// and CheckWerStatus() (review issue #2). Unlike IsServiceStartDisabled(),
// this distinguishes "service missing" from "service exists and enabled"
// from "service exists and disabled", because CheckBackupStatus needs that
// distinction (missing SDRSVC falls back to checking wbengine) while
// IsServiceStartDisabled's callers only ever cared about the disabled case.
// Kept as its own cache (separate from IsServiceStartDisabled's) rather than
// changing that helper's return contract for its existing callers.
enum { SVC_STATE_MISSING = 0, SVC_STATE_ENABLED = 1, SVC_STATE_DISABLED = 2 };
static int GetServiceStartStateCached(const WCHAR *serviceName) {
    static const DWORD kCacheMs = 3 * 60 * 1000; // 3 minutes - matches IsServiceStartDisabled
    struct CacheEntry {
        const WCHAR *name;
        DWORD tick;
        int state;
        BOOL valid;
    };
    static CacheEntry s_cache[8] = {};

    DWORD now = GetTickCount();
    for (size_t i = 0; i < ARRAYSIZE(s_cache); ++i) {
        if (s_cache[i].valid && s_cache[i].name == serviceName) {
            if ((now - s_cache[i].tick) < kCacheMs) {
                return s_cache[i].state;
            }
            s_cache[i].valid = FALSE; // expire
            break;
        }
    }

    int state = SVC_STATE_MISSING;
    SC_HANDLE hSCM = OpenSCManagerW(NULL, NULL, SC_MANAGER_CONNECT);
    if (hSCM) {
        SC_HANDLE hSvc = OpenServiceW(hSCM, serviceName, SERVICE_QUERY_CONFIG);
        if (hSvc) {
            state = SVC_STATE_ENABLED; // service exists; refine below
            DWORD needed = 0;
            QueryServiceConfigW(hSvc, NULL, 0, &needed);
            if (needed > 0 && needed < 64 * 1024) {
                BYTE *buf = (BYTE *)malloc(needed);
                if (buf) {
                    QUERY_SERVICE_CONFIGW *cfg = (QUERY_SERVICE_CONFIGW *)buf;
                    if (QueryServiceConfigW(hSvc, cfg, needed, &needed)) {
                        state = (cfg->dwStartType == SERVICE_DISABLED) ? SVC_STATE_DISABLED
                                                                       : SVC_STATE_ENABLED;
                    }
                    free(buf);
                }
            }
            CloseServiceHandle(hSvc);
        }
        CloseServiceHandle(hSCM);
    } else {
        Wh_Log(L"OpenSCManagerW failed for %s: %lu", serviceName, GetLastError());
    }

    int slot = -1;
    for (size_t i = 0; i < ARRAYSIZE(s_cache); ++i) {
        if (!s_cache[i].valid) {
            slot = (int)i;
            break;
        }
    }
    if (slot < 0) {
        // Cache full: evict the oldest entry.
        slot = 0;
        for (size_t i = 1; i < ARRAYSIZE(s_cache); ++i) {
            if (s_cache[i].tick < s_cache[slot].tick)
                slot = (int)i;
        }
    }
    s_cache[slot].name = serviceName;
    s_cache[slot].tick = now;
    s_cache[slot].state = state;
    s_cache[slot].valid = TRUE;
    return state;
}

// Check if system backup is configured and running
static void CheckBackupStatus(int *problemTypes, int *idx, int *criticalCount) {
    // Windows Backup service (SDRSVC) or wbengine
    BOOL backupOk = (GetServiceStartStateCached(L"SDRSVC") == SVC_STATE_ENABLED);
    if (!backupOk) {
        // Also check wbengine (Windows Backup Engine)
        backupOk = (GetServiceStartStateCached(L"wbengine") == SVC_STATE_ENABLED);
    }
    if (!backupOk) {
        AddProblem(problemTypes, PROB_BACKUP, idx, criticalCount);
    }
}

// Check Windows Error Reporting service status
static void CheckWerStatus(int *problemTypes, int *idx, int *criticalCount) {
    if (GetServiceStartStateCached(L"WerSvc") == SVC_STATE_DISABLED) {
        AddProblem(problemTypes, PROB_WER, idx, criticalCount);
    }
}

// Battery check: warns when on battery power and charge is critically low.
// Only fires on laptops (ACLineStatus == 0); desktops and VMs are skipped
// (BATTERY_FLAG_NO_SYSTEM_BATTERY). Thresholds: <=10% = critical (STATE_ALERT),
// <=20% = warning (STATE_WARNING). Does not count as a criticalCount hit to
// avoid overriding genuine security alerts.
static void CheckBatteryStatus(int *problemTypes, int *idx, int *criticalCount) {
    SYSTEM_POWER_STATUS sps;
    if (!GetSystemPowerStatus(&sps))
        return;
    // Skip desktops, VMs without battery, or unknown state
    if (sps.ACLineStatus == 255)
        return; // unknown
    if (sps.BatteryFlag == 128)
        return; // no battery
    if (sps.BatteryFlag == 255)
        return; // unknown flag
    if (sps.ACLineStatus == 1)
        return; // plugged in - all good
    // On battery
    BYTE pct = sps.BatteryLifePercent;
    if (pct == 255)
        return; // unknown percentage
    if (pct <= 20) {
        AddProblem(problemTypes, PROB_BATTERY, idx, criticalCount);
    }
}

// Windows Update pending-reboot check.
// Checks the two well-known registry keys that Windows sets when a reboot
// is required to finish installing updates. This is maintenance-level
// (warning only) and never bumps criticalCount.
static void CheckWindowsUpdatePending(int *problemTypes, int *idx, int *criticalCount) {
    // Key 1: CBS / component-based servicing reboot pending
    {
        HKEY hKey = NULL;
        if (RegOpenKeyExW(
                HKEY_LOCAL_MACHINE,
                L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Component Based Servicing\\RebootPending",
                0, KEY_READ, &hKey) == ERROR_SUCCESS) {
            RegCloseKey(hKey);
            AddProblem(problemTypes, PROB_UPDATE_PENDING, idx, criticalCount);
            return;
        }
    }
    // Key 2: Windows Update reboot required
    {
        HKEY hKey = NULL;
        if (RegOpenKeyExW(
                HKEY_LOCAL_MACHINE,
                L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\WindowsUpdate\\Auto Update\\RebootRequired",
                0, KEY_READ, &hKey) == ERROR_SUCCESS) {
            RegCloseKey(hKey);
            AddProblem(problemTypes, PROB_UPDATE_PENDING, idx, criticalCount);
            return;
        }
    }
}

// Remote Desktop enabled but without Network Level Authentication: a real
// network-exposure risk, readable from the registry without elevation.
// This is treated as critical, same weight as firewall/antivirus/updates.
static void CheckRdpNla(int *problemTypes, int *idx, int *criticalCount) {
    RegKey hKeyRdp;
    DWORD dwDenyConnections = 1, dwSize = sizeof(DWORD);
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Control\\Terminal Server", 0,
                      KEY_READ, &hKeyRdp) != ERROR_SUCCESS)
        return;
    if (RegQueryValueExW(hKeyRdp, L"fDenyTSConnections", NULL, NULL, (LPBYTE)&dwDenyConnections,
                         &dwSize) != ERROR_SUCCESS)
        return;
    if (dwDenyConnections != 0)
        return; // RDP disabled: nothing to flag

    RegKey hKeyWinstations;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE,
                      L"SYSTEM\\CurrentControlSet\\Control\\Terminal Server\\WinStations\\RDP-Tcp",
                      0, KEY_READ, &hKeyWinstations) == ERROR_SUCCESS) {
        DWORD dwNla = 1;
        dwSize = sizeof(DWORD);
        if (RegQueryValueExW(hKeyWinstations, L"UserAuthentication", NULL, NULL, (LPBYTE)&dwNla,
                             &dwSize) == ERROR_SUCCESS &&
            dwNla == 0) {
            // RDP without NLA is a direct network attack surface. Critical
            // counting is handled by AddProblem() via IsProblemTypeCritical(),
            // which now lists PROB_RDP_NLA alongside firewall/autoupdate/
            // antivirus (review issue #4 round 2). Don't bump the counter
            // manually: doing so used to desync from the rest of the
            // "important" list when AddProblem returned FALSE because the
            // array was full (*idx >= MAX_PROBLEMS).
            AddProblem(problemTypes, PROB_RDP_NLA, idx, criticalCount);
        }
    }
}

// BitLocker check on the system drive via the shell property
// System.Volume.BitLockerProtection (SHCreateItemFromParsingName +
// IShellItem2::GetProperty). This is what Explorer itself uses for the drive
// padlock overlays and is queryable unelevated, unlike WMI
// Win32_EncryptableVolume which requires admin rights.
// Result is cached (10 min) to avoid hitting the property store on every
// refresh tick (tray UI thread).
static void CheckBitLocker(int *problemTypes, int *idx, int *criticalCount) {
    // Cache: encryption status doesn't change minute-to-minute
    static DWORD s_lastTick = 0;
    static bool s_hasCache = false;
    static bool s_isUnprotected = false;
    static bool s_checkedOnce = false;

    DWORD now = GetTickCount();
    const DWORD kCacheMs = 10 * 60 * 1000; // 10 minutes

    if (s_hasCache && s_checkedOnce && (now - s_lastTick < kCacheMs)) {
        if (s_isUnprotected) {
            AddProblem(problemTypes, PROB_BITLOCKER, idx, criticalCount);
        }
        return;
    }

    bool unprotected = false;
    bool gotResult = false;

    // Get system drive, e.g. "C:"
    WCHAR sysDrive[8] = {0};
    if (!GetEnvironmentVariableW(L"SystemDrive", sysDrive, ARRAYSIZE(sysDrive))) {
        // Fallback to C:
        StringCchCopyW(sysDrive, ARRAYSIZE(sysDrive), L"C:");
    }
    // Ensure trailing backslash for SHCreateItemFromParsingName
    WCHAR parsingName[MAX_PATH] = {0};
    StringCchCopyW(parsingName, ARRAYSIZE(parsingName), sysDrive);
    size_t len = wcslen(parsingName);
    if (len > 0 && parsingName[len - 1] != L'\\') {
        if (len + 1 < ARRAYSIZE(parsingName)) {
            parsingName[len] = L'\\';
            parsingName[len + 1] = L'\0';
        }
    }

    BOOL didCoInit = FALSE;
    HRESULT hrCo = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    if (SUCCEEDED(hrCo) || hrCo == S_FALSE || hrCo == RPC_E_CHANGED_MODE) {
        didCoInit = SUCCEEDED(hrCo);
    }

    IShellItem2 *pItem = NULL;
    HRESULT hr = SHCreateItemFromParsingName(parsingName, NULL, IID_PPV_ARGS(&pItem));
    if (SUCCEEDED(hr) && pItem) {
        PROPERTYKEY pk = {{0}};
        hr = PSGetPropertyKeyFromName(L"System.Volume.BitLockerProtection", &pk);
        if (SUCCEEDED(hr)) {
            PROPVARIANT var;
            PropVariantInit(&var);
            hr = pItem->GetProperty(pk, &var);
            if (SUCCEEDED(hr)) {
                if (var.vt == VT_I4 || var.vt == VT_UI4 || var.vt == VT_INT) {
                    int status = 0;
                    if (var.vt == VT_I4)
                        status = var.lVal;
                    else if (var.vt == VT_UI4)
                        status = (int)var.ulVal;
                    else if (var.vt == VT_INT)
                        status = var.intVal;
                    else
                        status = var.intVal;
                    gotResult = true;
                    if (!(status == 1 || status == 3 || status == 5)) {
                        if (status == 0) {
                            unprotected = true;
                        }
                    }
                } else if (var.vt == VT_EMPTY || var.vt == VT_NULL) {
                } else {
                    int status = var.intVal;
                    gotResult = true;
                    if (status == 0)
                        unprotected = true;
                }
            }
            PropVariantClear(&var);
        }
        pItem->Release();
    }

    if (didCoInit)
        CoUninitialize();

    if (gotResult || !s_hasCache) {
        s_isUnprotected = unprotected;
        s_hasCache = true;
        s_lastTick = now;
        s_checkedOnce = true;
    }

    if (unprotected) {
        AddProblem(problemTypes, PROB_BITLOCKER, idx, criticalCount);
    }
}

// Best-effort disk health check via IOCTL_STORAGE_PREDICT_FAILURE (SMART).
// Deliberately kept ultra-simple: we ask each physical drive whether it is
// predicting its own failure. Running inside explorer.exe (no elevation), the
// IOCTL frequently returns ERROR_ACCESS_DENIED / is unsupported; in that case
// we simply skip the drive and report nothing. This never produces a false
// positive - it only flags a disk when Windows itself reports a predicted
// failure. See the README ("best-effort") note.
//
// The result is cached for a few minutes (review issue #6): probing
// \\.\PhysicalDrive0..7 every refresh tick burns CPU and produces the same
// value 99% of the time. The cache TTL is 5 minutes, and the first probe
// always runs so the very first refresh reports the real state.
static void CheckDiskHealth(int *problemTypes, int *idx, int *criticalCount) {
    static DWORD s_lastTick = 0;
    static BOOL s_cached = FALSE;
    static BOOL s_diskIssue = FALSE;

    const DWORD kCacheMs = 5 * 60 * 1000; // 5 minutes
    DWORD now = GetTickCount();
    if (s_cached && (now - s_lastTick) < kCacheMs) {
        if (s_diskIssue)
            AddProblem(problemTypes, PROB_DISK_HEALTH, idx, criticalCount);
        return;
    }

    BOOL diskIssue = FALSE;

    // Probe a handful of physical drives (\\.\PhysicalDrive0..7).
    for (int drive = 0; drive < 8 && !diskIssue; drive++) {
        WCHAR path[64];
        StringCchPrintfW(path, ARRAYSIZE(path), L"\\\\.\\PhysicalDrive%d", drive);

        HANDLE hDisk =
            CreateFileW(path, 0, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
        if (hDisk == INVALID_HANDLE_VALUE) {
            // No such drive (or access denied): stop scanning higher indices
            // only when there is clearly no drive there.
            if (GetLastError() == ERROR_FILE_NOT_FOUND) {
                break;
            }
            continue;
        }

        STORAGE_PREDICT_FAILURE predict = {0};
        DWORD bytes = 0;
        if (DeviceIoControl(hDisk, IOCTL_STORAGE_PREDICT_FAILURE, NULL, 0, &predict,
                            sizeof(predict), &bytes, NULL)) {
            if (predict.PredictFailure != 0) {
                diskIssue = TRUE;
            }
        }
        CloseHandle(hDisk);
    }

    s_diskIssue = diskIssue;
    s_cached = TRUE;
    s_lastTick = now;

    if (diskIssue) {
        AddProblem(problemTypes, PROB_DISK_HEALTH, idx, criticalCount);
    }
}

void CheckSecurityProviders() {
    // Review issue #3: run the whole (slow) battery of checks into locals
    // first, and only take the exclusive srwLock at the very end to publish
    // the results. Previously the lock was held across seven WSC RPCs, the
    // SCM/service queries, disk IOCTLs, and a COM property-store call - all
    // on the tray thread's STA, which pumps messages during outgoing COM
    // calls. Several window procs on that same thread (WM_PAINT, the
    // WM_SETTINGCHANGE-driven tooltip rebuild) take a shared lock, and
    // SRWLOCK is not recursive, so a message arriving mid-COM-call could
    // deadlock the thread permanently (and hang CleanupModResources(), which
    // waits on it). Shrinking the lock to just the final assignment removes
    // both that hang and the flyout-open latency of doing the full scan
    // before the window is ever positioned/shown.
    int localProblemTypes[MAX_PROBLEMS] = {0};
    int idx = 0, criticalCount = 0;
    int localState;

    BOOL simulated = FALSE;
    int simulatedType;
    {
        SRWGuard guard(g_Ctx.srwLock, false);
        simulated = (g_SimulatedNotificationType > 0);
        simulatedType = g_SimulatedNotificationType;
    }

    if (simulated) {
        localState = STATE_ALERT;
        switch (simulatedType) {
        case 1:
            localProblemTypes[0] = PROB_FIREWALL;
            localProblemTypes[1] = PROB_ANTIVIRUS;
            idx = 2;
            break;
        case 2:
            localProblemTypes[0] = PROB_AUTOUPDATE;
            localProblemTypes[1] = PROB_FIREWALL;
            idx = 2;
            break;
        case 3:
            localProblemTypes[0] = PROB_ANTISPYWARE;
            localProblemTypes[1] = PROB_UAC;
            idx = 2;
            break;
        case 4:
            localProblemTypes[0] = PROB_DEFENDER_RT;
            localProblemTypes[1] = PROB_AUTOUPDATE;
            idx = 2;
            break;
        }
        for (int i = 0; i < idx; i++) {
            if (IsProblemTypeCritical(localProblemTypes[i]))
                criticalCount++;
        }
        SRWGuard guard(g_Ctx.srwLock, true); // exclusive write - publish only
        memcpy(g_ProblemTypes, localProblemTypes, sizeof(g_ProblemTypes));
        g_ActiveProblems = idx;
        g_CriticalProblems = criticalCount;
        g_SecurityState = localState;
        return;
    }

    BOOL privacyMode;
    {
        SRWGuard guard(g_Ctx.srwLock, false);
        privacyMode = g_Settings.privacyMode;
    }
    if (privacyMode) {
        SRWGuard guard(g_Ctx.srwLock, true);
        g_ActiveProblems = 0;
        g_CriticalProblems = 0;
        ZeroMemory(g_ProblemTypes, sizeof(g_ProblemTypes));
        g_SecurityState = STATE_GOOD;
        return;
    }

    CheckWscProvider(WSC_SECURITY_PROVIDER_FIREWALL, PROB_FIREWALL, localProblemTypes, &idx,
                     &criticalCount);
    CheckWscProvider(WSC_SECURITY_PROVIDER_AUTOUPDATE_SETTINGS, PROB_AUTOUPDATE, localProblemTypes,
                     &idx, &criticalCount);
    CheckWscProvider(WSC_SECURITY_PROVIDER_ANTIVIRUS, PROB_ANTIVIRUS, localProblemTypes, &idx,
                     &criticalCount);
    CheckWscProvider(WSC_SECURITY_PROVIDER_ANTISPYWARE, PROB_ANTISPYWARE, localProblemTypes, &idx,
                     &criticalCount);
    CheckWscProvider(WSC_SECURITY_PROVIDER_INTERNET_SETTINGS, PROB_INTERNET, localProblemTypes,
                     &idx, &criticalCount);
    CheckWscProvider(WSC_SECURITY_PROVIDER_USER_ACCOUNT_CONTROL, PROB_UAC, localProblemTypes, &idx,
                     &criticalCount);
    CheckWscProvider(WSC_SECURITY_PROVIDER_SERVICE, PROB_SERVICE, localProblemTypes, &idx,
                     &criticalCount);
    CheckDefenderRealtime(localProblemTypes, &idx, &criticalCount);
    CheckUACRegistry(localProblemTypes, &idx, &criticalCount);
    CheckAutoUpdateRegistry(localProblemTypes, &idx, &criticalCount);
    CheckSmartScreen(localProblemTypes, &idx, &criticalCount);
    // Maintenance checks (non-critical, warning-level)
    CheckBackupStatus(localProblemTypes, &idx, &criticalCount);
    CheckWerStatus(localProblemTypes, &idx, &criticalCount);
    CheckDiskHealth(localProblemTypes, &idx, &criticalCount);
    CheckBatteryStatus(localProblemTypes, &idx, &criticalCount);
    CheckWindowsUpdatePending(localProblemTypes, &idx, &criticalCount);
    CheckRdpNla(localProblemTypes, &idx, &criticalCount);
    CheckBitLocker(localProblemTypes, &idx, &criticalCount);
    // Action Center Checks registry
    RegKey hKeyChecks;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE,
                      L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Action Center\\Checks", 0,
                      KEY_READ, &hKeyChecks) == ERROR_SUCCESS) {
        DWORD dwIdx = 0;
        WCHAR szSubKeyName[256];
        DWORD dwSubKeySize = 256;
        while (RegEnumKeyExW(hKeyChecks, dwIdx, szSubKeyName, &dwSubKeySize, NULL, NULL, NULL,
                             NULL) == ERROR_SUCCESS &&
               idx < MAX_PROBLEMS) {
            RegKey hKeySub;
            if (RegOpenKeyExW(hKeyChecks, szSubKeyName, 0, KEY_READ, &hKeySub) == ERROR_SUCCESS) {
                DWORD dwSilent = 0, dwSize = sizeof(DWORD), dwState = 0;
                BOOL isSilent = (RegQueryValueExW(hKeySub, L"Silent", NULL, NULL, (LPBYTE)&dwSilent,
                                                  &dwSize) == ERROR_SUCCESS &&
                                 dwSilent != 0);
                dwSize = sizeof(DWORD);
                if (!isSilent &&
                    RegQueryValueExW(hKeySub, L"State", NULL, NULL, (LPBYTE)&dwState, &dwSize) ==
                        ERROR_SUCCESS &&
                    dwState != 0 && idx < MAX_PROBLEMS) {
                    // Language-agnostic identity: subkey name + optional Id/ProviderId/CheckId,
                    // then fall back to localized DisplayName substring matching (unchanged).
                    WCHAR szIdentity[512] = {0};
                    StringCchCopyW(szIdentity, 512, szSubKeyName);

                    WCHAR szExtra[256] = {0};
                    dwSize = sizeof(szExtra);
                    if (RegQueryValueExW(hKeySub, L"ProviderId", NULL, NULL, (LPBYTE)szExtra,
                                         &dwSize) == ERROR_SUCCESS &&
                        szExtra[0]) {
                        StringCchCatW(szIdentity, 512, L"|");
                        StringCchCatW(szIdentity, 512, szExtra);
                    }
                    dwSize = sizeof(szExtra);
                    ZeroMemory(szExtra, sizeof(szExtra));
                    if (RegQueryValueExW(hKeySub, L"Id", NULL, NULL, (LPBYTE)szExtra, &dwSize) ==
                            ERROR_SUCCESS &&
                        szExtra[0]) {
                        StringCchCatW(szIdentity, 512, L"|");
                        StringCchCatW(szIdentity, 512, szExtra);
                    }
                    dwSize = sizeof(szExtra);
                    ZeroMemory(szExtra, sizeof(szExtra));
                    if (RegQueryValueExW(hKeySub, L"CheckId", NULL, NULL, (LPBYTE)szExtra,
                                         &dwSize) == ERROR_SUCCESS &&
                        szExtra[0]) {
                        StringCchCatW(szIdentity, 512, L"|");
                        StringCchCatW(szIdentity, 512, szExtra);
                    }

                    CharLowerW(szIdentity);

                    // Well-known / locale-independent identity patterns (subkey often "{GUID}.check.N").
                    int mappedType = PROB_NONE;
                    if (wcsstr(szIdentity, L"e8433b72-5842-4d43-8645-bc2c35960837") ||
                        wcsstr(szIdentity, L"windowsupdate") || wcsstr(szIdentity, L"autoupdate")) {
                        mappedType = PROB_AUTOUPDATE;
                    } else if (wcsstr(szIdentity, L"b54924aa-401d-4e90-a50f-78ad0e4d4f6f") ||
                               wcsstr(szIdentity, L"62f80045-1321-4d7a-8522-0d2e1d3494e3") ||
                               wcsstr(szIdentity, L"firewall") || wcsstr(szIdentity, L"mpssvc")) {
                        mappedType = PROB_FIREWALL;
                    } else if (wcsstr(szIdentity, L"antivirus") ||
                               wcsstr(szIdentity, L"antimalware") ||
                               wcsstr(szIdentity, L"virusprotection")) {
                        mappedType = PROB_ANTIVIRUS;
                    } else if (wcsstr(szIdentity, L"antispyware") ||
                               wcsstr(szIdentity, L"spyware")) {
                        mappedType = PROB_ANTISPYWARE;
                    } else if (wcsstr(szIdentity, L"useraccountcontrol") ||
                               wcsstr(szIdentity, L"enablelua") || wcsstr(szIdentity, L"uac")) {
                        mappedType = PROB_UAC;
                    } else if (wcsstr(szIdentity, L"internetsettings") ||
                               wcsstr(szIdentity, L"inetsettings") ||
                               wcsstr(szIdentity, L"zonesecurity")) {
                        mappedType = PROB_INTERNET;
                    } else if (wcsstr(szIdentity, L"smartscreen") ||
                               wcsstr(szIdentity, L"appcontrol")) {
                        mappedType = PROB_SMARTSCREEN;
                    }

                    if (mappedType != PROB_NONE &&
                        !IsProblemTypeAlreadyDetected(localProblemTypes, idx, mappedType)) {
                        AddProblem(localProblemTypes, mappedType, &idx, &criticalCount);
                    } else if (mappedType == PROB_NONE) {
                        // Last fallback: localized DisplayName substring matching (existing behavior)
                        WCHAR szLower[256] = {0};
                        dwSize = sizeof(szLower);
                        RegQueryValueExW(hKeySub, L"DisplayName", NULL, NULL, (LPBYTE)szLower,
                                         &dwSize);
                        if (!szLower[0])
                            StringCchCopyW(szLower, 256, szSubKeyName);
                        CharLowerW(szLower);
                        if ((wcsstr(szLower, L"firewall") || wcsstr(szLower, L"fw")) &&
                            !IsProblemTypeAlreadyDetected(localProblemTypes, idx, PROB_FIREWALL))
                            AddProblem(localProblemTypes, PROB_FIREWALL, &idx, &criticalCount);
                        else if ((wcsstr(szLower, L"antivirus") || wcsstr(szLower, L"virus")) &&
                                 !IsProblemTypeAlreadyDetected(localProblemTypes, idx,
                                                               PROB_ANTIVIRUS))
                            AddProblem(localProblemTypes, PROB_ANTIVIRUS, &idx, &criticalCount);
                        else if ((wcsstr(szLower, L"spyware") || wcsstr(szLower, L"malware")) &&
                                 !IsProblemTypeAlreadyDetected(localProblemTypes, idx,
                                                               PROB_ANTISPYWARE))
                            AddProblem(localProblemTypes, PROB_ANTISPYWARE, &idx, &criticalCount);
                        else if ((wcsstr(szLower, L"uac") || wcsstr(szLower, L"account")) &&
                                 !IsProblemTypeAlreadyDetected(localProblemTypes, idx, PROB_UAC))
                            AddProblem(localProblemTypes, PROB_UAC, &idx, &criticalCount);
                        else if ((wcsstr(szLower, L"internet") || wcsstr(szLower, L"network")) &&
                                 !IsProblemTypeAlreadyDetected(localProblemTypes, idx,
                                                               PROB_INTERNET))
                            AddProblem(localProblemTypes, PROB_INTERNET, &idx, &criticalCount);
                        else if ((wcsstr(szLower, L"update") || wcsstr(szLower, L"autoupdate")) &&
                                 !IsProblemTypeAlreadyDetected(localProblemTypes, idx,
                                                               PROB_AUTOUPDATE))
                            AddProblem(localProblemTypes, PROB_AUTOUPDATE, &idx, &criticalCount);
                    }
                }
            }
            dwIdx++;
            dwSubKeySize = 256;
        }
    }

    localState = (criticalCount > 0) ? STATE_ALERT : ((idx > 0) ? STATE_WARNING : STATE_GOOD);

    // Publish: exclusive lock held only for this final assignment.
    SRWGuard guard(g_Ctx.srwLock, true);
    memcpy(g_ProblemTypes, localProblemTypes, sizeof(g_ProblemTypes));
    g_ActiveProblems = idx;
    g_CriticalProblems = criticalCount;
    g_SecurityState = localState;
}

void RefreshSecurityState() {
    int prevState;
    int prevProblems;
    int prevProblemTypes[MAX_PROBLEMS];
    {
        SRWGuard g(g_Ctx.srwLock, false);
        prevState = g_SecurityState;
        prevProblems = g_ActiveProblems;
        memcpy(prevProblemTypes, g_ProblemTypes, sizeof(g_ProblemTypes));
    }
    CheckSecurityProviders();
    int newState;
    int newProblems;
    int newProblemTypes[MAX_PROBLEMS];
    {
        SRWGuard g(g_Ctx.srwLock, false);
        newState = g_SecurityState;
        newProblems = g_ActiveProblems;
        memcpy(newProblemTypes, g_ProblemTypes, sizeof(g_ProblemTypes));
    }

    // Se il numero di problemi è cambiato, aggiorna l'altezza del flyout
    if (prevProblems != newProblems && g_Ctx.hWndFlyout && IsWindow(g_Ctx.hWndFlyout) &&
        IsWindowVisible(g_Ctx.hWndFlyout)) {
        int newHeight = CalculateFlyoutHeight(newProblems);
        RecalcDpiMetrics(g_dpi, newProblems);
        if ((newHeight > g_ScaledHeight ? newHeight - g_ScaledHeight : g_ScaledHeight - newHeight) >
            1) {
            SetWindowPos(g_Ctx.hWndFlyout, NULL, 0, 0, g_ScaledWidth, newHeight,
                         SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
            g_ScaledHeight = newHeight;
        }
        InvalidateRect(g_Ctx.hWndFlyout, NULL, TRUE);
    }

    // Detect if problems actually changed (not just state level)
    BOOL problemsChanged = FALSE;
    if (prevProblems != newProblems) {
        problemsChanged = TRUE;
    } else {
        // Compare problem types even if count is the same
        for (int i = 0; i < newProblems && i < MAX_PROBLEMS; i++) {
            if (newProblemTypes[i] != prevProblemTypes[i]) {
                problemsChanged = TRUE;
                break;
            }
        }
    }

    if ((prevState != newState || problemsChanged) && !g_Ctx.isUninitializing) {
        // Aggiorna icona tray quando lo stato O i problemi cambiano
        UpdateTrayIcon();
        EnsureTrayTooltip();

        // Show balloon when state worsens OR when new problems appear
        if (newState > prevState || (newProblems > prevProblems && newState > STATE_GOOD)) {
            ShowProblemBalloon();
        } else if (newState < prevState) {
            RemoveProblemBalloon();
        }

        if (g_Ctx.hWndFlyout && IsWindow(g_Ctx.hWndFlyout) && IsWindowVisible(g_Ctx.hWndFlyout)) {
            InvalidateRect(g_Ctx.hWndFlyout, NULL, TRUE);
        }
    }

    // La notifica "di avvio" non parte piu' qui al primo check: e' gestita da
    // CheckStartupNotification(), invocata da un timer dedicato con un
    // ritardo fisso dopo l'avvio (vedi STARTUP_NOTIFY_TIMER_ID), cosi' non
    // dipende dal refreshInterval configurato e arriva sempre "dopo un po'"
    // invece che potenzialmente troppo presto o troppo tardi.
}

// Controllo eseguito una sola volta, STARTUP_NOTIFY_DELAY_MS dopo l'avvio del
// thread tray: se a quel punto risultano problemi attivi, mostra il balloon
// bypassando il cooldown, cosi' l'utente non manca mai la notifica dopo un
// riavvio/accesso, anche se nel frattempo il balloon normale e' gia' stato
// soppresso dal cooldown o non e' ancora scattato nessun refresh.
// ComputeProblemBalloonSignature is defined further down (after this point) so
// we need a forward declaration to use it from CheckStartupNotification().
static DWORD ComputeProblemBalloonSignature(int secState, int activeProblems,
                                            const int *problemTypes);

// Bound on the number of times we re-arm STARTUP_NOTIFY_TIMER_ID while
// waiting for the tray icon to appear. RunTrayIconRecoveryAttempt() itself
// gives up after 40 retries; 40 here would mean ~2 minutes of waiting, which
// is already a worst case. Pick the same number so the two bounded loops
// stay in sync and the startup notification can't outlive recovery.
#define STARTUP_NOTIFY_MAX_ATTEMPTS 40
void CheckStartupNotification() {
    if (!g_isStartupCheck || g_Ctx.isUninitializing)
        return;

    // Issue #2: the periodic REFRESH_TIMER_ID can fire a balloon a few seconds
    // before the STARTUP_NOTIFY_TIMER_ID does. The first refresh after the
    // tray icon is added usually shows a balloon (prevState = STATE_GOOD,
    // prevProblems = 0, so newState > prevState is TRUE), and a few seconds
    // later this function would clear the cooldown and show the same balloon
    // again. Bail out if a balloon has already been shown this session.
    if (g_LastProblemBalloonTick != 0) {
        g_isStartupCheck = FALSE;
        return;
    }

    // Issue #3: the tray icon is added asynchronously after WaitForTaskbarReady
    // returns, and the notification area can take an additional few hundred
    // ms to settle. If AddTrayIcon() failed (still in ScheduleTrayIconRecovery)
    // and the icon is not yet present, ShowProblemBalloon() returns without
    // doing anything and the user never sees the startup notification.
    // Re-arm the timer for 3 s and try again, but only up to
    // STARTUP_NOTIFY_MAX_ATTEMPTS times; after that, clear g_isStartupCheck
    // so we stop spinning on a condition that the recovery loop has also
    // given up on (review issue #3 round 2).
    static int s_startupNotifyAttempts = 0;
    if (!g_Ctx.trayIconAdded) {
        if (s_startupNotifyAttempts >= STARTUP_NOTIFY_MAX_ATTEMPTS) {
            // Recovery has effectively given up; don't loop the timer on
            // an icon that will never be added this session.
            g_isStartupCheck = FALSE;
            s_startupNotifyAttempts = 0;
            return;
        }
        ++s_startupNotifyAttempts;
        if (g_Ctx.hWndMsgHandler && IsWindow(g_Ctx.hWndMsgHandler)) {
            SetTimer(g_Ctx.hWndMsgHandler, STARTUP_NOTIFY_TIMER_ID, 3000, NULL);
        }
        return;
    }
    // Icon is up: the bound no longer applies; reset the counter so a
    // future session (e.g. explorer restart) starts fresh.
    s_startupNotifyAttempts = 0;

    g_isStartupCheck = FALSE;

    // Aggiorna lo stato prima di decidere, cosi' riflette la situazione reale
    // al momento del controllo e non un valore potenzialmente ancora a zero.
    RefreshSecurityState();

    int state, problems;
    int problemSnapshot[MAX_PROBLEMS] = {0};
    {
        SRWGuard g(g_Ctx.srwLock, false);
        state = g_SecurityState;
        problems = g_ActiveProblems;
        memcpy(problemSnapshot, g_ProblemTypes, sizeof(problemSnapshot));
    }

    if (state > STATE_GOOD && problems > 0) {
        // Azzera il cooldown cosi' ShowProblemBalloon non sopprime l'alert
        // di avvio, ma SOLO se il set corrente di problemi e' davvero
        // diverso da quello che il refresh periodico ha gia' notificato.
        DWORD curSig = ComputeProblemBalloonSignature(state, problems, problemSnapshot);
        if (curSig != g_LastProblemBalloonSignature) {
            g_LastProblemBalloonSignature = 0;
            g_LastProblemBalloonTick = 0;
        }
        ShowProblemBalloon();
    }
}

static DWORD ComputeProblemBalloonSignature(int secState, int activeProblems,
                                            const int *problemTypes) {
    // FNV-1a: sufficiente per riconoscere rapidamente notifiche identiche.
    DWORD hash = 2166136261u;
    hash ^= (DWORD)secState;
    hash *= 16777619u;
    hash ^= (DWORD)activeProblems;
    hash *= 16777619u;
    for (int i = 0; i < activeProblems && i < MAX_PROBLEMS; i++) {
        hash ^= (DWORD)problemTypes[i];
        hash *= 16777619u;
    }
    return hash;
}

static void BuildProblemBalloonText(WCHAR *text, size_t textCount, int activeProblems,
                                    const int *problemTypes, BOOL isNewSinceLastBalloon) {
    if (!text || textCount == 0)
        return;
    text[0] = L'\0';
    if (activeProblems <= 0) {
        StringCchCopyW(text, textCount, LOC(STR_NOTIFY_PROBLEM));
        return;
    }

    int criticalShown = 0;
    for (int i = 0; i < activeProblems && i < MAX_PROBLEMS; i++) {
        if (IsProblemTypeCritical(problemTypes[i]))
            criticalShown++;
    }

    // List up to 3 concrete problems (not just the first one) so the balloon
    // actually says what's wrong instead of a generic "N issues detected".
    const int kMaxShown = 3;
    int shown = (activeProblems < kMaxShown) ? activeProblems : kMaxShown;
    WCHAR body[512] = {0};
    for (int i = 0; i < shown; i++) {
        const WCHAR *line = GetProblemText(problemTypes[i]);
        if (!line || !line[0])
            continue;
        if (body[0])
            StringCchCatW(body, ARRAYSIZE(body), L"\n");
        StringCchCatW(body, ARRAYSIZE(body), line);
    }
    if (!body[0]) {
        // Defensive fallback: none of the mapped strings resolved (shouldn't
        // normally happen), keep the balloon meaningful instead of blank.
        StringCchCopyW(body, ARRAYSIZE(body), LOC(STR_NOTIFY_PROBLEM));
    }
    if (activeProblems > shown) {
        StringCchCatW(body, ARRAYSIZE(body), L"\n");
        StringCchCatW(body, ARRAYSIZE(body), LOC(STR_AND_MORE));
    }

    // Contextual closing line: brand-new problem vs. one that was already
    // showing at the last balloon, and whether anything critical is involved,
    // instead of always the same generic call-to-action.
    const WCHAR *tail;
    if (isNewSinceLastBalloon && criticalShown > 0)
        tail = LOC(STR_NOTIFY_ACTION_NEW_CRITICAL);
    else if (isNewSinceLastBalloon)
        tail = LOC(STR_NOTIFY_ACTION_NEW);
    else if (criticalShown > 0)
        tail = LOC(STR_NOTIFY_ACTION_CRITICAL);
    else
        tail = LOC(STR_NOTIFY_ACTION);

    StringCchPrintfW(text, textCount, L"%s\n%s", body, tail);
}

// Rilascia soltanto le risorse locali. Usata quando Windows comunica che il
// balloon e' gia' scomparso, quindi non serve un ulteriore NIM_MODIFY.
static void ReleaseProblemBalloonResources(void) {
    HWND hMsg = g_Ctx.hWndMsgHandler;
    if (hMsg && IsWindow(hMsg))
        KillTimer(hMsg, PROBLEM_BALLOON_TIMER_ID);

    g_ProblemBalloonShowing = FALSE;
    if (g_hProblemBalloonIcon) {
        DestroyIcon(g_hProblemBalloonIcon);
        g_hProblemBalloonIcon = NULL;
    }
}

static void RemoveProblemBalloon(void) {
    HWND hMsg = g_Ctx.hWndMsgHandler;
    if (hMsg && IsWindow(hMsg)) {
        KillTimer(hMsg, PROBLEM_BALLOON_TIMER_ID);

        // Chiede prima alla shell di chiudere il balloon, mantenendo valida
        // l'icona personalizzata fino al completamento di NIM_MODIFY.
        if (g_Ctx.trayIconAdded) {
            NOTIFYICONDATAW nid = g_nid;
            nid.cbSize = sizeof(NOTIFYICONDATAW);
            nid.uFlags |= NIF_INFO;
            nid.szInfo[0] = L'\0';
            nid.szInfoTitle[0] = L'\0';
            nid.dwInfoFlags = NIIF_NONE;
            nid.hBalloonIcon = NULL;
            Shell_NotifyIconW(NIM_MODIFY, &nid);
        }
    }

    ReleaseProblemBalloonResources();
}

void ShowProblemBalloon(void) {
    if (!g_Ctx.hWndMsgHandler || !IsWindow(g_Ctx.hWndMsgHandler))
        return;
    if (!g_Ctx.trayIconAdded || g_Ctx.isUninitializing)
        return;

    // Snapshot coerente dello stato e dei problemi.
    int secState, activeProblems, problemTypes[MAX_PROBLEMS];
    {
        SRWGuard guard(g_Ctx.srwLock, false);
        secState = g_SecurityState;
        activeProblems = g_ActiveProblems;
        memcpy(problemTypes, g_ProblemTypes, sizeof(problemTypes));
    }
    if (secState <= STATE_GOOD || activeProblems <= 0)
        return;

    // Non accodare ripetutamente lo stesso avviso. NIF_REALTIME impedisce
    // inoltre a Windows di mostrare molto piu' tardi un balloon ormai vecchio.
    DWORD signature = ComputeProblemBalloonSignature(secState, activeProblems, problemTypes);
    DWORD now = GetTickCount();
    if (signature == g_LastProblemBalloonSignature && secState == g_LastProblemBalloonState &&
        now - g_LastProblemBalloonTick < PROBLEM_BALLOON_COOLDOWN_MS) {
        return;
    }

    if (g_ProblemBalloonShowing || g_hProblemBalloonIcon)
        RemoveProblemBalloon();

    // Stessa bandiera del flyout: ID 1 per avviso, ID 2 per problema critico.
    HICON sourceIcon = g_hFlyoutIconGood;
    const WCHAR *sourceB64 = icon_id0_b64;
    if (secState >= STATE_ALERT) {
        sourceIcon = g_hFlyoutIconAlert;
        sourceB64 = icon_id2_b64;
    } else if (secState >= STATE_WARNING) {
        sourceIcon = g_hFlyoutIconWarning;
        sourceB64 = icon_id1_b64;
    }

    if (sourceIcon)
        g_hProblemBalloonIcon = CopyIcon(sourceIcon);
    if (!g_hProblemBalloonIcon)
        g_hProblemBalloonIcon = Base64ToIcon(sourceB64);

    NOTIFYICONDATAW nid = g_nid;
    nid.cbSize = sizeof(NOTIFYICONDATAW);
    nid.uFlags |= NIF_INFO | NIF_REALTIME;
    nid.uTimeout = 10000; // Windows recenti possono scegliere autonomamente.

    if (g_hProblemBalloonIcon) {
        nid.hBalloonIcon = g_hProblemBalloonIcon;
        nid.dwInfoFlags = NIIF_USER | NIIF_LARGE_ICON | NIIF_RESPECT_QUIET_TIME;
    } else {
        nid.hBalloonIcon = g_nid.hIcon;
        nid.dwInfoFlags = NIIF_USER | NIIF_LARGE_ICON | NIIF_RESPECT_QUIET_TIME;
    }

    // "New" means the exact set of active problems differs from whatever the
    // last balloon showed - covers both a brand-new issue appearing and a
    // previously-resolved one reappearing, not just a raw count change.
    BOOL isNewSinceLastBalloon = (signature != g_LastProblemBalloonSignature);

    StringCchCopyW(nid.szInfoTitle, ARRAYSIZE(nid.szInfoTitle), LOC(STR_NOTIFY_TITLE));
    BuildProblemBalloonText(nid.szInfo, ARRAYSIZE(nid.szInfo), activeProblems, problemTypes,
                            isNewSinceLastBalloon);

    if (Shell_NotifyIconW(NIM_MODIFY, &nid)) {
        g_ProblemBalloonShowing = TRUE;
        g_LastProblemBalloonTick = now;
        g_LastProblemBalloonSignature = signature;
        g_LastProblemBalloonState = secState;

        // Fallback di sicurezza: normalmente Windows invia NIN_BALLOONHIDE o
        // NIN_BALLOONTIMEOUT e le risorse vengono rilasciate prima.
        SetTimer(g_Ctx.hWndMsgHandler, PROBLEM_BALLOON_TIMER_ID, PROBLEM_BALLOON_FALLBACK_MS, NULL);
    } else {

        ReleaseProblemBalloonResources();
    }
}

// ============================================================================
// WSC Notifications
// ============================================================================
DWORD WINAPI WscChangeCallback(LPVOID lpParam) {
    InterlockedIncrement(&g_WscCallbacksInFlight);

    // Incrementiamo prima del controllo: il cleanup puo' attendere anche una
    // callback entrata nello stesso istante dell'unregister.
    if (!InterlockedCompareExchange(&g_Ctx.isUninitializing, 0, 0)) {
        HWND hMsg = g_Ctx.hWndMsgHandler;
        if (hMsg && IsWindow(hMsg))
            PostMessageW(hMsg, WM_SECURITY_CHANGED, 0, 0);
    }

    InterlockedDecrement(&g_WscCallbacksInFlight);
    return 0;
}

void RegisterWscNotifications() {
    HANDLE hLateRegistration = NULL;
    HRESULT hr = E_ABORT;

    {
        // Serializza la registrazione con Wh_ModUninit. L'handle viene prima
        // creato localmente, evitando che l'unregister possa perderlo.
        SRWGuard guard(g_Ctx.srwLock, true);
        if (g_Ctx.isUninitializing || g_Ctx.hWscRegistration)
            return;

        HANDLE hNew = NULL;
        hr = WscRegisterForChanges(NULL, &hNew, WscChangeCallback, NULL);
        if (SUCCEEDED(hr) && hNew) {
            if (g_Ctx.isUninitializing)
                hLateRegistration = hNew;
            else
                g_Ctx.hWscRegistration = hNew;
        }
    }

    if (hLateRegistration) {
        WscUnRegisterChanges(hLateRegistration);
        return;
    }
    if (FAILED(hr))
        Wh_Log(L"WscRegisterForChanges failed: 0x%08X", hr);
}

void UnregisterWscNotifications() {
    HANDLE hReg = NULL;
    {
        SRWGuard guard(g_Ctx.srwLock, true);
        hReg = g_Ctx.hWscRegistration;
        g_Ctx.hWscRegistration = NULL;
    }
    if (hReg) {
        WscUnRegisterChanges(hReg);
    }
}

static void WaitForWscCallbacksToDrain(void) {
    DWORD start = GetTickCount();
    BOOL logged = FALSE;
    while (InterlockedCompareExchange(&g_WscCallbacksInFlight, 0, 0) != 0) {
        if (!logged && GetTickCount() - start >= 2000) {
            logged = TRUE;
        }
        Sleep(1);
    }
}

// ============================================================================
// Registry Monitor Thread
// ============================================================================
DWORD WINAPI RegistryMonitorThread(LPVOID lpParam) {
    InterlockedExchange(&g_Ctx.regMonitorRunning, 1);
    HANDLE hEvents[2] = {g_Ctx.hRegShutdownEvent, g_Ctx.hRegChangeEvent};
    // Progressive backoff when Action Center\Checks is missing (common on some SKUs).
    // Starts at 200ms and doubles up to 5s so we don't spin forever at 5 Hz.
    DWORD missingKeyBackoffMs = 200;
    while (!g_Ctx.isUninitializing) {
        RegKey hKey;
        if (RegOpenKeyExW(HKEY_LOCAL_MACHINE,
                          L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Action Center\\Checks", 0,
                          KEY_READ | KEY_NOTIFY, &hKey) != ERROR_SUCCESS) {
            // Interruptible sleep: wake early on shutdown.
            if (g_Ctx.hRegShutdownEvent) {
                DWORD wr = WaitForSingleObject(g_Ctx.hRegShutdownEvent, missingKeyBackoffMs);
                if (wr == WAIT_OBJECT_0 || g_Ctx.isUninitializing)
                    break;
            } else {
                Sleep(missingKeyBackoffMs);
            }
            if (missingKeyBackoffMs < 5000) {
                DWORD next = missingKeyBackoffMs * 2;
                missingKeyBackoffMs = (next > 5000) ? 5000 : next;
            }
            continue;
        }
        // Key is available again - reset backoff for future disappearances.
        missingKeyBackoffMs = 200;
        ResetEvent(g_Ctx.hRegChangeEvent);
        LONG lr = RegNotifyChangeKeyValue(hKey, TRUE,
                                          REG_NOTIFY_CHANGE_NAME | REG_NOTIFY_CHANGE_LAST_SET |
                                              REG_NOTIFY_CHANGE_ATTRIBUTES,
                                          g_Ctx.hRegChangeEvent, TRUE);
        if (lr != ERROR_SUCCESS) {
            if (g_Ctx.hRegShutdownEvent)
                WaitForSingleObject(g_Ctx.hRegShutdownEvent, 100);
            else
                Sleep(100);
            continue;
        }
        if (g_Ctx.isUninitializing)
            break;
        DWORD wr = WaitForMultipleObjects(2, hEvents, FALSE, INFINITE);
        if (g_Ctx.isUninitializing)
            break;
        if (wr == WAIT_OBJECT_0 + 1 && g_Ctx.hWndMsgHandler && IsWindow(g_Ctx.hWndMsgHandler)) {
            PostMessageW(g_Ctx.hWndMsgHandler, WM_SECURITY_CHANGED, 0, 0);
        }
    }
    InterlockedExchange(&g_Ctx.regMonitorRunning, 0);
    return 0;
}
void StartRegistryMonitor() {
    // Impedisce una creazione tardiva dopo StopRegistryMonitor durante reload.
    SRWGuard lifecycleGuard(g_Ctx.srwLock, true);
    if (g_Ctx.isUninitializing || g_Ctx.hRegMonitorThread)
        return;
    g_Ctx.hRegShutdownEvent = CreateEventW(NULL, TRUE, FALSE, NULL);
    g_Ctx.hRegChangeEvent = CreateEventW(NULL, FALSE, FALSE, NULL);
    if (!g_Ctx.hRegShutdownEvent || !g_Ctx.hRegChangeEvent) {
        Wh_Log(L"Failed to create registry monitor events");
        return;
    }
    g_Ctx.hRegMonitorThread = CreateThread(NULL, 0, RegistryMonitorThread, NULL, 0, NULL);
    if (!g_Ctx.hRegMonitorThread) {
        Wh_Log(L"Failed to create registry monitor thread");
        CloseHandle(g_Ctx.hRegShutdownEvent);
        g_Ctx.hRegShutdownEvent = NULL;
        CloseHandle(g_Ctx.hRegChangeEvent);
        g_Ctx.hRegChangeEvent = NULL;
    }
}
void StopRegistryMonitor() {
    // Si accoppia al lock di StartRegistryMonitor: gli handle sono ormai
    // completamente pubblicati oppure la creazione e' stata saltata.
    SRWGuard lifecycleGuard(g_Ctx.srwLock, true);
    if (g_Ctx.hRegShutdownEvent)
        SetEvent(g_Ctx.hRegShutdownEvent);
    if (g_Ctx.hRegMonitorThread) {
        DWORD wr = WaitForSingleObject(g_Ctx.hRegMonitorThread, 5000);
        if (wr == WAIT_TIMEOUT) {
            // Non chiudere eventi/handle mentre il thread li usa: durante
            // l'unload sarebbe un use-after-close. Il thread è event-driven e
            // deve terminare prima che il codice del mod venga scaricato.
            WaitForSingleObject(g_Ctx.hRegMonitorThread, INFINITE);
        }
        CloseHandle(g_Ctx.hRegMonitorThread);
        g_Ctx.hRegMonitorThread = NULL;
    }
    if (g_Ctx.hRegShutdownEvent) {
        CloseHandle(g_Ctx.hRegShutdownEvent);
        g_Ctx.hRegShutdownEvent = NULL;
    }
    if (g_Ctx.hRegChangeEvent) {
        CloseHandle(g_Ctx.hRegChangeEvent);
        g_Ctx.hRegChangeEvent = NULL;
    }
}
HICON LoadTrayIcon(BOOL alert) {
    int secState = g_SecurityState;
    int id;
    const WCHAR *b64;

    if (secState >= STATE_ALERT) {
        id = 6;
        b64 = icon_id6_b64;
    } // Bianca + X Rossa
    else if (secState >= STATE_WARNING) {
        id = 5;
        b64 = icon_id5_b64;
    } // Bianca + Triangolo
    else {
        id = 4;
        b64 = icon_id4_b64;
    } // Bianca OK

    HICON hIcon = Base64ToTrayIcon(b64);
    if (hIcon)
        return hIcon;

    // Fallbacks from system DLLs (large icon only; free the unused small handle).
    if (LoadActionCenterIconFromDll(L"actioncenter.dll", id, &hIcon) && hIcon)
        return hIcon;
    if (LoadActionCenterIconFromDll(L"ActionCenterCPL.dll", id, &hIcon) && hIcon)
        return hIcon;

    HICON hLarge = NULL, hSmall = NULL;
    ExtractIconExW(L"shell32.dll", 56 + id, &hLarge, &hSmall, 1);
    if (hSmall)
        DestroyIcon(hSmall);
    return hLarge;
}
// ============================================================================
// Hook per rilevare il riavvio di Explorer e reinizializzare l'icona
// ============================================================================

static void BuildTrayTooltip(WCHAR *buf, size_t bufSize) {
    if (!buf || bufSize == 0)
        return;
    int activeProblems = 0;
    {
        SRWGuard guard(g_Ctx.srwLock, false);
        activeProblems = g_ActiveProblems;
    }
    const WCHAR *title = LOC(STR_ACTION_CENTER_TITLE);
    if (activeProblems <= 0) {
        StringCchPrintfW(buf, bufSize, L"%s - %s", title, LOC(STR_TIP_NO_ISSUES));
    } else {
        // Localized "something is wrong" message (same as the problem balloon).
        StringCchPrintfW(buf, bufSize, L"%s - %s", title, LOC(STR_NOTIFY_PROBLEM));
    }
}

static BOOL PublishTrayIcon(BOOL preferAdd) {
    if (g_Ctx.isUninitializing || !g_Ctx.hWndMsgHandler || !IsWindow(g_Ctx.hWndMsgHandler))
        return FALSE;

    // Shell_NotifyIcon fails until the notification area exists.
    if (!FindWindowW(L"Shell_TrayWnd", NULL)) {
        Wh_Log(L"PublishTrayIcon: Shell_TrayWnd not ready");
        return FALSE;
    }

    int secState;
    {
        SRWGuard g(g_Ctx.srwLock, false);
        secState = g_SecurityState;
    }

    HICON hNewIcon = LoadTrayIcon(secState >= STATE_ALERT);
    if (!hNewIcon) {
        Wh_Log(L"Unable to create tray icon");
        return FALSE;
    }

    NOTIFYICONDATAW nid = {0};
    nid.cbSize = sizeof(nid);
    nid.hWnd = g_Ctx.hWndMsgHandler;
    nid.uID = TRAY_ICON_ID;
    nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP | NIF_GUID | NIF_SHOWTIP;
    nid.uCallbackMessage = WM_TRAY_ICON_MSG;
    nid.guidItem = TRAY_ICON_GUID;
    nid.hIcon = hNewIcon;
    WCHAR tipBuf[256] = {0};
    BuildTrayTooltip(tipBuf, ARRAYSIZE(tipBuf));
    StringCchCopyW(nid.szTip, ARRAYSIZE(nid.szTip), tipBuf);

    // One stable GUID for all attempts. MODIFY first is idempotent and
    // avoids deleting an icon which the shell has already accepted.
    (void)preferAdd;
    BOOL ok = Shell_NotifyIconW(NIM_MODIFY, &nid);
    if (!ok) {
        ok = Shell_NotifyIconW(NIM_ADD, &nid);
        if (!ok) ok = Shell_NotifyIconW(NIM_MODIFY, &nid);
    }

    if (!ok) {
        DestroyIcon(hNewIcon);
        g_Ctx.trayIconAdded = FALSE;
        Wh_Log(L"Shell_NotifyIcon failed: %lu", GetLastError());
        return FALSE;
    }

    // Imposta la versione dopo ogni ADD/MODIFY riuscito
    NOTIFYICONDATAW versionNid = {0};
    versionNid.cbSize = sizeof(versionNid);
    versionNid.hWnd = nid.hWnd;
    versionNid.uID = nid.uID;
    versionNid.uFlags = (nid.uFlags & NIF_GUID) ? NIF_GUID : 0;
    versionNid.guidItem = nid.guidItem;
    versionNid.uVersion = NOTIFYICON_VERSION_4;
    Shell_NotifyIconW(NIM_SETVERSION, &versionNid);

    HICON hOldIcon = g_nid.hIcon;
    g_nid = nid;
    g_Ctx.trayIconAdded = TRUE;
    g_TrayHealthFailureCount = 0;
    if (hOldIcon && hOldIcon != hNewIcon)
        DestroyIcon(hOldIcon);
    return TRUE;
}

void UpdateTrayIcon() {
    if (!PublishTrayIcon(FALSE))
        ScheduleTrayIconRecovery();
}

void AddTrayIcon() {
    if (g_Ctx.isUninitializing)
        return;
    CheckSecurityProviders();
    if (!PublishTrayIcon(TRUE))
        ScheduleTrayIconRecovery();
}

static BOOL IsTrayIconReachable() {
    if (!g_Ctx.trayIconAdded || !g_Ctx.hWndMsgHandler || !IsWindow(g_Ctx.hWndMsgHandler))
        return FALSE;

    // Reachability is probed with a non-destructive NIM_MODIFY, not with
    // Shell_NotifyIconGetRect:
    //  - Shell_NotifyIconGetRect returns S_FALSE (not a failure) together
    //    with the rect of the notification-overflow button when the icon is
    //    hidden in the overflow. The old "!= S_OK means the icon is gone"
    //    test misread that completely normal state as "icon lost".
    //  - A failing rect query is not proof the shell lost the icon, while a
    //    failing NIM_MODIFY is exactly the "the shell no longer knows about
    //    our icon" signal.
    // NIM_MODIFY only re-applies the current (unchanged) icon/tooltip, so it
    // never reflows the notification area the way a recovery NIM_DELETE +
    // NIM_ADD does. g_nid mirrors the last successful publish, including the
    // no-GUID fallback variant, so the MODIFY matches how the icon is
    // actually registered.
    NOTIFYICONDATAW nid = g_nid;
    nid.hWnd = g_Ctx.hWndMsgHandler;
    return Shell_NotifyIconW(NIM_MODIFY, &nid) != FALSE;
}
static void ScheduleTrayIconRecovery() {
    if (g_Ctx.isUninitializing || !g_Ctx.hWndMsgHandler || !IsWindow(g_Ctx.hWndMsgHandler))
        return;

    // Reset completo dello stato
    g_Ctx.trayIconAdded = FALSE;
    g_Ctx.trayRetryAttempt = 0;

    // Cancella e reimposta entrambi i timer
    KillTimer(g_Ctx.hWndMsgHandler, TRAY_RETRY_TIMER_ID);
    KillTimer(g_Ctx.hWndMsgHandler, TRAY_HEALTH_TIMER_ID);

    // First attempt soon; health check keeps retrying if explorer restarts.
    SetTimer(g_Ctx.hWndMsgHandler, TRAY_RETRY_TIMER_ID, 250, NULL);
    SetTimer(g_Ctx.hWndMsgHandler, TRAY_HEALTH_TIMER_ID, 15000, NULL);
}

static void RunTrayIconRecoveryAttempt() {
    if (g_Ctx.isUninitializing)
        return;
    KillTimer(g_Ctx.hWndMsgHandler, TRAY_RETRY_TIMER_ID);

    // Do not stop retrying during a slow logon. All operations use the
    // same GUID, on this owner thread; never switch to a second identity.
    if (IsTrayIconReachable() ||
        (FindWindowW(L"Shell_TrayWnd", NULL) && PublishTrayIcon(FALSE))) {
        g_Ctx.trayRetryAttempt = 0;
        Wh_Log(L"Action Center tray registration confirmed");
        return;
    }
    if (g_Ctx.trayRetryAttempt < 1000) ++g_Ctx.trayRetryAttempt;
    UINT attempt = g_Ctx.trayRetryAttempt;
    UINT delay = attempt < 10 ? 1000 : 5000;
    SetTimer(g_Ctx.hWndMsgHandler, TRAY_RETRY_TIMER_ID, delay, NULL);
    if (attempt == 1 || attempt % 12 == 0)
        Wh_Log(L"Action Center icon absent; retry %u in %ums", attempt, delay);

}

// ============================================================================
// Notifications
// ============================================================================
void ClearNotifications() {
    RemoveProblemBalloon();
    g_LastProblemBalloonTick = 0;
    g_LastProblemBalloonSignature = 0;
    g_LastProblemBalloonState = STATE_GOOD;

    {
        SRWGuard g(g_Ctx.srwLock, true);
        g_SimulatedNotificationType = 0;
    }
    CheckSecurityProviders();
    if (g_Ctx.hWndNotify && IsWindow(g_Ctx.hWndNotify) && !g_Ctx.isUninitializing) {
        ShowWindow(g_Ctx.hWndNotify, SW_HIDE);
        KillTimer(g_Ctx.hWndNotify, NOTIFY_TIMER_ID);
        g_NotifyShowing = FALSE;
    }
    if (!g_Ctx.isUninitializing)
        UpdateTrayIcon();
    if (g_Ctx.hWndFlyout && IsWindow(g_Ctx.hWndFlyout) && IsWindowVisible(g_Ctx.hWndFlyout) &&
        !g_Ctx.isUninitializing) {
        InvalidateRect(g_Ctx.hWndFlyout, NULL, TRUE);
    }
}
void SimulateNotification(int type) {
    if (g_Ctx.isUninitializing)
        return;
    {
        SRWGuard g(g_Ctx.srwLock, true);
        g_SimulatedNotificationType = type;
    }
    CheckSecurityProviders();
    UpdateTrayIcon();

    // Close notify popup if showing
    if (g_Ctx.hWndNotify && IsWindow(g_Ctx.hWndNotify) && g_NotifyShowing) {
        ShowWindow(g_Ctx.hWndNotify, SW_HIDE);
        KillTimer(g_Ctx.hWndNotify, NOTIFY_TIMER_ID);
        g_NotifyShowing = FALSE;
    }

    // Show balloon notification for the simulated problem
    ShowProblemBalloon();

    // Update flyout if open
    if (g_Ctx.hWndFlyout && IsWindow(g_Ctx.hWndFlyout) && IsWindowVisible(g_Ctx.hWndFlyout) &&
        !g_Ctx.isUninitializing) {
        InvalidateRect(g_Ctx.hWndFlyout, NULL, TRUE);
    }
}

// ============================================================================
// Window Positioning
// ============================================================================

/* Restituisce il bordo della taskbar (ABE_BOTTOM/TOP/LEFT/RIGHT) tramite
   SHAppBarMessage. Se fallisce, cade su ABE_BOTTOM come default sicuro.
   outRect (opzionale) riceve il RECT fisico della taskbar.
   Risolto: ora restituisce anche l'hMonitor per supporto multimonitor corretto. */
static UINT GetTaskbarEdge(RECT *outRect = nullptr, HMONITOR *outMonitor = nullptr) {
    APPBARDATA abd = {};
    abd.cbSize = sizeof(APPBARDATA);
    abd.hWnd = FindWindowW(L"Shell_TrayWnd", NULL);
    if (abd.hWnd) {
        // Ottieni l'hMonitor dalla finestra della taskbar (non dalla finestra del flyout)
        if (outMonitor) {
            *outMonitor = MonitorFromWindow(abd.hWnd, MONITOR_DEFAULTTONEAREST);
        }
        if (SHAppBarMessage(ABM_GETTASKBARPOS, &abd)) {
            if (outRect)
                *outRect = abd.rc;
            Wh_Log(L"GetTaskbarEdge: edge=%u taskbarRect={%d,%d,%d,%d}", abd.uEdge, abd.rc.left,
                   abd.rc.top, abd.rc.right, abd.rc.bottom);
            return abd.uEdge;
        }
    }
    Wh_Log(L"GetTaskbarEdge: SHAppBarMessage failed, defaulting to ABE_BOTTOM");

    // Fallback: usa il monitor primario per multimonitor
    if (outMonitor) {
        *outMonitor = MonitorFromWindow(NULL, MONITOR_DEFAULTTOPRIMARY);
    }
    if (outRect)
        SystemParametersInfoW(SPI_GETWORKAREA, 0, outRect, 0);
    return ABE_BOTTOM;
}

/* Ottiene l'area di lavoro (work area) dal monitor specificato, non da quello 
   del processo chiamante. Fondamentale per il supporto multimonitor. */
static BOOL GetWorkAreaFromMonitor(HMONITOR hMonitor, RECT *outWorkArea) {
    if (!hMonitor || !outWorkArea)
        return FALSE;

    MONITORINFO mi = {sizeof(MONITORINFO)};
    if (GetMonitorInfoW(hMonitor, &mi)) {
        *outWorkArea = mi.rcWork;
        Wh_Log(L"GetWorkAreaFromMonitor: monitor work area={%d,%d,%d,%d}", outWorkArea->left,
               outWorkArea->top, outWorkArea->right, outWorkArea->bottom);
        return TRUE;
    }

    // Fallback a SystemParametersInfo
    SystemParametersInfoW(SPI_GETWORKAREA, 0, outWorkArea, 0);
    return FALSE;
}

/* Restituisce il rettangolo a schermo dell'icona tray del Centro Operativo.
   Fonte primaria: Shell_NotifyIconGetRect (per GUID) con fallback senza GUID.

   allowStale distingue i due casi d'uso:
   - TRUE (posizionamento del flyout): se il rettangolo "live" non e'
     disponibile, riusa l'ultimo rettangolo valido in cache, cosi' il flyout
     resta ancorato vicino all'icona anche quando questa e' nascosta
     nell'overflow o momentaneamente non raggiungibile. Un rettangolo stantio
     come ancora di posizionamento e' innocuo.
   - FALSE (hit-test del mouse hook): un rettangolo stantio e' invece
     pericoloso, perche' i pixel dove prima stava l'icona possono ora
     appartenere a un'altra icona. Se la risoluzione live fallisce, la cache
     viene svuotata (SetRectEmpty) e la funzione restituisce FALSE, cosi'
     PtInRect() nell'hook fallisce in modo sicuro.

   Nota su Shell_NotifyIconGetRect: S_OK = icona visibile (rc = rettangolo
   dell'icona); S_FALSE = icona esistente ma nascosta nell'overflow (rc =
   rettangolo del pulsante overflow, NON la posizione dell'icona); FAILED =
   errore reale. S_FALSE e' uno stato normale e non va trattato come "icona
   persa": in quel caso si ricade sulla cache (se allowStale) senza pero'
   considerare valido il rettangolo del pulsante overflow. */
static BOOL GetTrayIconScreenRect(RECT *outRect, BOOL allowStale) {
    if (!outRect)
        return FALSE;
    SetRectEmpty(outRect);

    if (g_Ctx.hWndMsgHandler && g_Ctx.trayIconAdded) {
        NOTIFYICONIDENTIFIER nidIcon = {sizeof(NOTIFYICONIDENTIFIER)};
        nidIcon.hWnd = g_Ctx.hWndMsgHandler;
        nidIcon.uID = TRAY_ICON_ID;
        nidIcon.guidItem = TRAY_ICON_GUID;
        RECT rc = {0};
        HRESULT hr = Shell_NotifyIconGetRect(&nidIcon, &rc);
        if (hr == S_OK && !IsRectEmpty(&rc)) {
            *outRect = rc;
            g_CachedTrayIconRect = rc;
            return TRUE;
        }
        // S_FALSE qui significa "icona nascosta nell'overflow": rc contiene
        // il rettangolo del pulsante overflow, non dell'icona; non usarlo e
        // non riprovare senza GUID (la shell ha gia' trovato l'icona per GUID).
        if (hr != S_FALSE) {
            // Fallback senza GUID (usato quando NIM_ADD e' riuscito solo senza GUID)
            ZeroMemory(&nidIcon.guidItem, sizeof(nidIcon.guidItem));
            hr = Shell_NotifyIconGetRect(&nidIcon, &rc);
            if (hr == S_OK && !IsRectEmpty(&rc)) {
                *outRect = rc;
                g_CachedTrayIconRect = rc;
                return TRUE;
            }
        }
        // S_FALSE o FAILED da entrambe le query: nessun rettangolo live.
    }

    if (!allowStale) {
        // Hit-test: mai operare su un rettangolo stantio. Svuota la cache
        // cosi' l'hook non scambia un click su un'altra icona per un click
        // sulla nostra.
        SetRectEmpty(&g_CachedTrayIconRect);
        return FALSE;
    }

    // Posizionamento: riusa l'ultimo rettangolo noto invece di tornare ad
    // ancorare il flyout al bordo della taskbar.
    if (!IsRectEmpty(&g_CachedTrayIconRect)) {
        *outRect = g_CachedTrayIconRect;
        return TRUE;
    }
    return FALSE;
}

void PositionWindowNearTray(HWND hwnd) {
    // Rileva il DPI effettivo della finestra (non il globale g_dpi che potrebbe
    // essere stantio) e ricalcola le metriche prima di posizionare.
    // Fondamentale a DPI non standard (es. 150% su Win11 25H2 + ExplorerPatcher).
    UINT dpi = GetWindowDpi(hwnd);
    int activeProblems;
    {
        SRWGuard guard(g_Ctx.srwLock, false);
        activeProblems = g_ActiveProblems;
    }
    RecalcDpiMetrics(dpi, activeProblems);

    int winW = g_ScaledWidth;
    int winH = g_ScaledHeight;

    // Bordo della taskbar + monitor (solo come fallback, vedi sotto).
    RECT taskbarRect = {};
    HMONITOR hTaskbarMonitor = NULL;
    UINT edge = GetTaskbarEdge(&taskbarRect, &hTaskbarMonitor);

    // Rettangolo dell'icona: e' la fonte primaria, cosi' il flyout si adatta
    // alla posizione dell'icona e la segue su qualunque bordo (stesso approccio
    // della mod del flyout di connessione: il flyout e' centrato sull'icona).
    // allowStale=TRUE: per il posizionamento l'ultimo rettangolo noto e'
    // un'ancora accettabile anche se non piu' attuale (icona nell'overflow).
    RECT rcIcon = {};
    BOOL haveIcon = GetTrayIconScreenRect(&rcIcon, TRUE);

    // Monitor: preferisci quello dell'icona, altrimenti quello della taskbar.
    HMONITOR hMon = NULL;
    if (haveIcon)
        hMon = MonitorFromRect(&rcIcon, MONITOR_DEFAULTTONEAREST);
    if (!hMon)
        hMon = hTaskbarMonitor;
    if (!hMon)
        hMon = MonitorFromWindow(NULL, MONITOR_DEFAULTTOPRIMARY);

    RECT rcWork = {};
    if (!GetWorkAreaFromMonitor(hMon, &rcWork))
        SystemParametersInfoW(SPI_GETWORKAREA, 0, &rcWork, 0);

    // Preferisci la geometria dell'icona ad ABM_GETTASKBARPOS: cosi' il flyout
    // finisce sul lato corretto dell'icona anche con taskbar auto-hide o DPI
    // misti (identico a quanto fa la mod del flyout di connessione).
    if (haveIcon) {
        if (rcIcon.top >= rcWork.bottom - 2)
            edge = ABE_BOTTOM;
        else if (rcIcon.bottom <= rcWork.top + 2)
            edge = ABE_TOP;
        else if (rcIcon.left >= rcWork.right - 2)
            edge = ABE_RIGHT;
        else if (rcIcon.right <= rcWork.left + 2)
            edge = ABE_LEFT;
    }

    const int gap = MulDiv(8, (int)dpi, 96);

    int x = 0, y = 0;
    if (haveIcon) {
        // Centra il flyout sull'icona: orizzontalmente con taskbar in alto/basso,
        // verticalmente con taskbar laterale (come il flyout di rete).
        int iconCx = rcIcon.left + (rcIcon.right - rcIcon.left) / 2;
        int iconCy = rcIcon.top + (rcIcon.bottom - rcIcon.top) / 2;
        switch (edge) {
        case ABE_TOP:
            x = iconCx - winW / 2;
            y = rcIcon.bottom + gap;
            break;
        case ABE_LEFT:
            x = rcIcon.right + gap;
            y = iconCy - winH / 2;
            break;
        case ABE_RIGHT:
            x = rcIcon.left - winW - gap;
            y = iconCy - winH / 2;
            break;
        case ABE_BOTTOM:
        default:
            x = iconCx - winW / 2;
            y = rcIcon.top - winH - gap;
            break;
        }

        // Clamp dentro l'area di lavoro del monitor dell'icona, preservando il margine
        if (x + winW > rcWork.right - gap)
            x = rcWork.right - winW - gap;
        if (y + winH > rcWork.bottom - gap)
            y = rcWork.bottom - winH - gap;
        if (x < rcWork.left + gap)
            x = rcWork.left + gap;
        if (y < rcWork.top + gap)
            y = rcWork.top + gap;

    } else {
        // Fallback senza icona: ancora al bordo della taskbar (come prima).
        int offsetX = MulDiv(10, (int)dpi, 96);
        int offsetY = MulDiv(6, (int)dpi, 96);
        switch (edge) {
        case ABE_TOP:
            x = rcWork.right - winW - offsetX;
            y = taskbarRect.bottom + offsetY;
            break;
        case ABE_LEFT:
            x = taskbarRect.right + offsetY;
            y = rcWork.bottom - winH - offsetX;
            break;
        case ABE_RIGHT:
            x = taskbarRect.left - winW - offsetY;
            y = rcWork.bottom - winH - offsetX;
            break;
        default: // ABE_BOTTOM
            x = rcWork.right - winW - offsetX;
            y = taskbarRect.top - winH - offsetY;
            break;
        }
    }

    Wh_Log(L"PositionWindowNearTray: dpi=%u size=%dx%d edge=%u icon={%d,%d,%d,%d} pos={%d,%d}", dpi,
           winW, winH, edge, rcIcon.left, rcIcon.top, rcIcon.right, rcIcon.bottom, x, y);

    SetWindowPos(hwnd, HWND_TOPMOST, x, y, winW, winH, SWP_NOACTIVATE);

    // Solo nel percorso di fallback (senza icona) mantieni la spinta lontano
    // dalla taskbar; con l'icona il gap e' gia' calcolato sopra.
    if (!haveIcon) {
        POINT pt = AdjustWindowPosForTaskbar(hwnd);
        SetWindowPos(hwnd, NULL, pt.x, pt.y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
}
void ToggleFlyout() {
    if (g_Ctx.isUninitializing)
        return;

    // If the tray icon was clicked while the flyout was visible, the click
    // itself deactivated Shell_TrayWnd's owner and WM_ACTIVATE/WA_INACTIVE
    // already hid the flyout before this (button-up-driven) call. Treat that
    // as the user closing it, instead of falling into the "was auto-hidden:
    // re-show" branch below, which would make the icon only ever reopen the
    // flyout (review issue #1).
    if (g_TrayClickWhileFlyoutOpen) {
        g_TrayClickWhileFlyoutOpen = FALSE;
        // A genuine gesture delivers this call on the button-up of the same
        // click that set the latch, i.e. within milliseconds. An older latch
        // is stale - set by a click that was misread as landing on our icon
        // (stale hit-test rect) and never consumed because the click actually
        // went to some other tray icon. Dropping it here prevents it from
        // swallowing this (real) open request and forcing a double click.
        if ((DWORD)(GetTickCount() - g_TrayClickLatchTick) <= TRAY_CLICK_LATCH_MAX_AGE_MS) {
            if (g_Ctx.hWndFlyout && IsWindow(g_Ctx.hWndFlyout)) {
                CloseFlyout(g_Ctx.hWndFlyout);
            }
            return;
        }
        // Stale latch: fall through to the normal toggle logic below so this
        // click opens/re-shows the flyout as the user expects.
    }

    // Dismiss notification popup if showing (Win7 behavior)
    if (g_NotifyShowing && g_Ctx.hWndNotify && IsWindow(g_Ctx.hWndNotify)) {
        ShowWindow(g_Ctx.hWndNotify, SW_HIDE);
        KillTimer(g_Ctx.hWndNotify, NOTIFY_TIMER_ID);
        g_NotifyShowing = FALSE;
    }

    // Ricalcola altezza in base ai problemi correnti
    int activeProblems;
    {
        SRWGuard guard(g_Ctx.srwLock, false);
        activeProblems = g_ActiveProblems;
    }
    RecalcDpiMetrics(g_dpi, activeProblems);

    // Toggle: if visible -> close; if hidden (autohide) -> re-show; else create.
    if (g_Ctx.hWndFlyout && IsWindow(g_Ctx.hWndFlyout) && !g_FlyoutClosing) {
        if (IsWindowVisible(g_Ctx.hWndFlyout)) {
            CloseFlyout(g_Ctx.hWndFlyout);
            return;
        }
        // Was auto-hidden: re-show without recreating.
        // (review issue #4): no longer captures the previous foreground
        // window. The flyout dismisses on WA_INACTIVE (see WM_ACTIVATE handler)
        // and lets Windows pick the next foreground window, instead of
        // restoring a captured handle that almost always points at the
        // taskbar (because clicking the notification area activates it).
        CheckSecurityProviders();
        PositionWindowNearTray(g_Ctx.hWndFlyout);
        // Actually activate the flyout, like the network flyout recreation's
        // ToggleFlyoutWindow() does (ShowWindow(SW_SHOW) + SetForegroundWindow()),
        // instead of SW_SHOWNOACTIVATE. Without this the window never becomes
        // the active/foreground window, so DWM/OpenGlass keeps it painted with
        // the inactive glass color and skips the shadow/highlight.
        ShowWindow(g_Ctx.hWndFlyout, SW_SHOW);
        SetForegroundWindow(g_Ctx.hWndFlyout);
        UpdateWindow(g_Ctx.hWndFlyout);
        InvalidateRect(g_Ctx.hWndFlyout, NULL, TRUE);
        KillTimer(g_Ctx.hWndFlyout, AUTOHIDE_TIMER_ID);
        SetTimer(g_Ctx.hWndFlyout, AUTOHIDE_TIMER_ID, AUTOHIDE_INACTIVITY_MS, NULL);
        UpdateCachedTrayIconRect();
        InstallClickOutsideHook();
        return;
    }
    CreateFlyoutWindow();
    if (g_Ctx.hWndFlyout) {
        CheckSecurityProviders();
        PositionWindowNearTray(g_Ctx.hWndFlyout);
        ShowWindow(g_Ctx.hWndFlyout, SW_SHOW);
        SetForegroundWindow(g_Ctx.hWndFlyout);
        UpdateWindow(g_Ctx.hWndFlyout);
        AnimateWindow(g_Ctx.hWndFlyout, 180, AW_SLIDE | AW_VER_NEGATIVE);
        InvalidateRect(g_Ctx.hWndFlyout, NULL, TRUE);

        // Reset inactivity autohide timer every time the flyout is shown.
        KillTimer(g_Ctx.hWndFlyout, AUTOHIDE_TIMER_ID);
        SetTimer(g_Ctx.hWndFlyout, AUTOHIDE_TIMER_ID, AUTOHIDE_INACTIVITY_MS, NULL);

        UpdateCachedTrayIconRect();
        InstallClickOutsideHook();
    }
}

// ============================================================================
// Mouse Hook (Click Outside) - Versione semplificata
// ============================================================================
// Refresh the tray icon rect used by the mouse hook hit-test. This MUST use
// the non-stale variant: the cached rect feeds PtInRect() in the low-level
// mouse hook, and a stale rect (icon moved into the overflow, tray reflowed
// because another icon appeared/disappeared) would make the hook misread a
// click on whatever icon now occupies those coordinates as a click on our
// icon - latching g_TrayClickWhileFlyoutOpen and eating a later open. If the
// shell cannot resolve the live rect, GetTrayIconScreenRect() empties the
// cache so the hit-test fails safe (click closes the flyout).
static void UpdateCachedTrayIconRect() {
    RECT rc;
    GetTrayIconScreenRect(&rc, FALSE); // clears g_CachedTrayIconRect on failure
}

void InstallClickOutsideHook() {
    if (g_hMouseHook)
        return;

    // Usa WH_MOUSE_LL globale
    g_hMouseHook = SetWindowsHookExW(WH_MOUSE_LL, ClickOutsideMouseHookProc, GetModInstance(), 0);
    if (!g_hMouseHook) {
        Wh_Log(L"Failed to install mouse hook (error: %lu)", GetLastError());
    } else {
    }
}

void RemoveClickOutsideHook() {
    if (g_hMouseHook) {
        UnhookWindowsHookEx(g_hMouseHook);
        g_hMouseHook = NULL;
    }
}

LRESULT CALLBACK ClickOutsideMouseHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    try {
        if (g_Ctx.isUninitializing)
            return CallNextHookEx(g_hMouseHook, nCode, wParam, lParam);

        if (nCode == HC_ACTION &&
            (wParam == WM_LBUTTONDOWN || wParam == WM_RBUTTONDOWN || wParam == WM_MBUTTONDOWN ||
             wParam == WM_NCLBUTTONDOWN || wParam == WM_NCRBUTTONDOWN)) {
            if (g_Ctx.hWndFlyout && IsWindow(g_Ctx.hWndFlyout) &&
                IsWindowVisible(g_Ctx.hWndFlyout) && !g_FlyoutClosing) {
                MSLLHOOKSTRUCT *pMouse = (MSLLHOOKSTRUCT *)lParam;
                RECT rcFlyout;
                GetWindowRect(g_Ctx.hWndFlyout, &rcFlyout);
                if (!PtInRect(&rcFlyout, pMouse->pt)) {
                    // Use cached tray icon rect (updated when flyout opens)
                    // Avoids expensive cross-process Shell_NotifyIconGetRect call in WH_MOUSE_LL
                    BOOL overTrayIcon = PtInRect(&g_CachedTrayIconRect, pMouse->pt);

                    if (overTrayIcon) {
                        // Latch now, at button-down, before WM_ACTIVATE can hide
                        // the flyout on this same click (review issue #1). The
                        // timestamp lets ToggleFlyout() drop the latch if it is
                        // not consumed by the button-up of this same gesture.
                        if (wParam == WM_LBUTTONDOWN) {
                            g_TrayClickWhileFlyoutOpen = TRUE;
                            g_TrayClickLatchTick = GetTickCount();
                        }
                    } else {
                        // Click outside flyout, not on AC icon, and (either not on taskbar
                        // or exception occurred during taskbar check) -> close flyout
                        PostMessageW(g_Ctx.hWndFlyout, WM_SAFE_CLOSE, 0, 0);
                    }
                }
            }
        }
        return CallNextHookEx(g_hMouseHook, nCode, wParam, lParam);

    } catch (const std::exception &error) {
        Wh_Log(L"C++ exception in ClickOutsideMouseHookProc: %S", error.what());
    } catch (...) {
        Wh_Log(L"C++ exception in ClickOutsideMouseHookProc");
    }
    return CallNextHookEx(g_hMouseHook, nCode, wParam, lParam);
}
void HideFlyout(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd))
        return;
    RemoveClickOutsideHook();
    ShowWindow(hwnd, SW_HIDE);
}

void CloseFlyout(HWND hwnd) {
    if (g_FlyoutClosing || !hwnd || !IsWindow(hwnd))
        return;
    g_FlyoutClosing = TRUE;
    RemoveClickOutsideHook();
    AnimateWindow(hwnd, 150, AW_HIDE);
    // DestroyWindow posts WM_DESTROY, which clears g_Ctx.hWndFlyout if hwnd matches.
    DestroyWindow(hwnd);
}

LRESULT CALLBACK FlyoutWndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    try {
        switch (uMsg) {
        case WM_NCHITTEST: {
            LRESULT lr = DefWindowProcW(hwnd, uMsg, wParam, lParam);
            switch (lr) {
            case HTTOP:
            case HTTOPRIGHT:
            case HTRIGHT:
            case HTBOTTOMRIGHT:
            case HTBOTTOM:
            case HTBOTTOMLEFT:
            case HTLEFT:
            case HTTOPLEFT:
                return HTBORDER;
            default:
                return lr;
            }
        }

        case WM_CREATE: {
            InterlockedIncrement(&g_Ctx.refCount);
            SetTimer(hwnd, AUTOHIDE_TIMER_ID, AUTOHIDE_INACTIVITY_MS, NULL);
            if (g_Ctx.darkMode) {
                BOOL useDark = TRUE;
                DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &useDark,
                                      sizeof(useDark));
            }

            HMENU hSysMenu = GetSystemMenu(hwnd, FALSE);
            if (hSysMenu)
                RemoveMenu(hSysMenu, SC_CLOSE, MF_BYCOMMAND);

            {
                BOOL pfEnabled = FALSE;
                if (DwmIsCompositionEnabled(&pfEnabled) == S_OK && pfEnabled) {
                    DWMNCRENDERINGPOLICY pol = DWMNCRP_ENABLED;
                    DwmSetWindowAttribute(hwnd, DWMWA_NCRENDERING_POLICY, &pol, sizeof(pol));
                    if (g_Settings.useRoundedCorners) {
                        DWM_WINDOW_CORNER_PREFERENCE cornerPref = DWMWCP_ROUND;
                        DwmSetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &cornerPref,
                                              sizeof(cornerPref));
                    }
                    MARGINS margins = {0, 0, 0, 1};
                    DwmExtendFrameIntoClientArea(hwnd, &margins);
                }
            }
            break;
        }
        case WM_DPICHANGED: {
            RecalcDpiMetrics(HIWORD(wParam));
            InitGlobalFonts();
            RECT *prcNew = (RECT *)lParam;
            SetWindowPos(hwnd, NULL, prcNew->left, prcNew->top, prcNew->right - prcNew->left,
                         prcNew->bottom - prcNew->top, SWP_NOZORDER | SWP_NOACTIVATE);
            InvalidateRect(hwnd, NULL, TRUE);
            break;
        }
        case WM_TIMER:
            if (wParam == AUTOHIDE_TIMER_ID) {
                // Inactivity timeout: hide instead of destroy (keeps window ready).
                // Route through HideFlyout so both hooks are torn down
                // (review issue #1).
                HideFlyout(hwnd);
                return 0;
            }
            break;
        case WM_ERASEBKGND:
            return 1;
        case WM_MOUSEACTIVATE:
            // Let the flyout actually become the active window, same as the
            // Windows 7 network flyout recreation mod's FlyoutWndProc. This is
            // required for DWM/OpenGlass to draw the *active* glass frame
            // (shadow + tint + caption highlighting); with MA_NOACTIVATE the
            // window is permanently treated as inactive by the compositor.
            return MA_ACTIVATE;
        case WM_SAFE_CLOSE:
            CloseFlyout(hwnd);
            return 0;
        case WM_CLOSE:
            // Come network flyout: nascondi invece di distruggere.
            // Funnel through HideFlyout so hooks are released (review issue #1).
            HideFlyout(hwnd);
            return 0;
        case WM_ACTIVATE:
            // Hide the flyout on deactivation. This is the standard Aero flyout
            // pattern (matches the Windows 7 network flyout recreation mod): the
            // user clicks the tray icon, the flyout activates, and as soon as
            // focus moves to another window the flyout closes itself, leaving
            // Windows to choose the next foreground window. We do NOT capture
            // and restore the previous foreground window ourselves: the captured
            // HWND almost always points at Shell_TrayWnd (because clicking the
            // notification area activates it), so a manual restore would push
            // focus back at the taskbar and steal it from the app the user
            // actually switched to (review issue #1).
            if (LOWORD(wParam) == WA_INACTIVE) {
                HideFlyout(hwnd);
            } else {
                // Re-arming the autohide timer here is harmless now that WA_INACTIVE
                // closes the flyout directly, but it keeps the timer valid for the
                // case where someone sets WA_ACTIVE again on the same window
                // (e.g. tooltip-style behaviour) and matches the previous reset on
                // mouse move.
                KillTimer(hwnd, AUTOHIDE_TIMER_ID);
                SetTimer(hwnd, AUTOHIDE_TIMER_ID, AUTOHIDE_INACTIVITY_MS, NULL);
            }
            break;
        case WM_KEYDOWN:
            if (wParam == VK_ESCAPE) {
                HideFlyout(hwnd);
                return 0;
            }
            if (wParam == VK_RETURN || wParam == VK_SPACE) {
                // Open Action Center. Shell execution may perform synchronous work.
                ShellExecuteW(NULL, L"open", L"control.exe", L"/name Microsoft.ActionCenter", NULL,
                              SW_SHOWNORMAL);
                HideFlyout(hwnd);
                return 0;
            }
            break;
        case WM_SETCURSOR:
            SetCursor(LoadCursor(
                NULL, (g_IsHoveringLink || g_HoveredProblemIndex >= 0) ? IDC_HAND : IDC_ARROW));
            return TRUE;
        case WM_LBUTTONDOWN: {
            POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};

            // Check click on problem links
            for (int i = 0; i < g_DisplayProblemCount; i++) {
                if (PtInRect(&g_ProblemLinkRects[i], pt)) {

                    // Open appropriate action
                    OpenProblemAction(g_ProblemTypesDisplay[i]);

                    // Close flyout (funnel through HideFlyout to also drop
                    // the low-level hooks).
                    HideFlyout(hwnd);
                    return 0;
                }
            }

            // "You can use Action Center..." text is intentionally non-clickable.

            // Check the footer link. Shell execution may perform synchronous work.
            if (PtInRect(&g_rcFooterLink, pt)) {
                ShellExecuteW(NULL, L"open", L"control.exe", L"/name Microsoft.ActionCenter", NULL,
                              SW_SHOWNORMAL);
                HideFlyout(hwnd);
                return 0;
            }
            break;
        }
        case WM_MOUSEMOVE: {
            POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};

            // Keep the flyout open while the user is interacting with it.
            KillTimer(hwnd, AUTOHIDE_TIMER_ID);
            SetTimer(hwnd, AUTOHIDE_TIMER_ID, AUTOHIDE_INACTIVITY_MS, NULL);
            // Check hover on problem links
            int newHover = -1;
            for (int i = 0; i < g_DisplayProblemCount; i++) {
                if (PtInRect(&g_ProblemLinkRects[i], pt)) {
                    newHover = i;
                    break;
                }
            }

            // Update hover state if changed
            if (newHover != g_HoveredProblemIndex) {
                g_HoveredProblemIndex = newHover;
                InvalidateRect(hwnd, NULL, FALSE);

                // Change cursor
                SetCursor(LoadCursor(NULL, (newHover != -1) ? IDC_HAND : IDC_ARROW));
            }

            // Check hover on footer link (existing)
            RECT rcFooter = {0, g_ScaledHeight - g_ScaledFooterHeight, g_ScaledWidth,
                             g_ScaledHeight};
            BOOL was = g_IsHoveringLink;
            g_IsHoveringLink = PtInRect(&rcFooter, pt) != 0;

            // "You can use Action Center..." text has no hover effect.
            g_IsHoveringNoProblems = FALSE;

            if (was != g_IsHoveringLink) {
                InvalidateRect(hwnd, NULL, FALSE);
                BOOL anyHover = g_IsHoveringLink || (g_HoveredProblemIndex >= 0);
                SetCursor(LoadCursor(NULL, anyHover ? IDC_HAND : IDC_ARROW));
                TRACKMOUSEEVENT tme = {sizeof(TRACKMOUSEEVENT), TME_LEAVE, hwnd, 0};
                TrackMouseEvent(&tme);
            }
            break;
        }
        case WM_MOUSELEAVE:
            g_IsHoveringLink = FALSE;
            g_IsHoveringNoProblems = FALSE;
            g_HoveredProblemIndex = -1;
            SetCursor(LoadCursor(NULL, IDC_ARROW));
            InvalidateRect(hwnd, NULL, FALSE);
            break;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            if (!hdc) {
                EndPaint(hwnd, &ps);
                break;
            }
            MemDcGuard dcMem(hdc, g_ScaledWidth, g_ScaledHeight);
            if (!dcMem.valid()) {
                EndPaint(hwnd, &ps);
                break;
            }
            HDC hdcMem = dcMem.get();
            int borderW = g_BorderPenWidth;
            BOOL dark = g_Ctx.darkMode;
            COLORREF clrBg = dark ? COLOR_DARK_BG : COLOR_BG;
            COLORREF clrHeaderBg = dark ? COLOR_DARK_HEADER_BG : COLOR_HEADER_BG;
            COLORREF clrFooterBg = dark ? COLOR_DARK_FOOTER_BG : COLOR_FOOTER_BG;
            COLORREF clrBorderLine1 = dark ? COLOR_DARK_BORDER_LINE1 : COLOR_BORDER_LINE1;
            COLORREF clrTitle = dark ? COLOR_DARK_TITLE : COLOR_TITLE;
            COLORREF clrLink = dark ? COLOR_DARK_LINK : COLOR_LINK;
            COLORREF clrLinkHover = dark ? COLOR_DARK_LINK_HOVER : COLOR_LINK_HOVER;

            // High Contrast themes override the custom palette with system colors.
            const bool highContrast = IsHighContrastActive();
            if (highContrast) {
                clrBg = clrHeaderBg = GetSysColor(COLOR_WINDOW);
                clrFooterBg = GetSysColor(COLOR_BTNFACE);
                clrBorderLine1 = GetSysColor(COLOR_GRAYTEXT);
                clrTitle = GetSysColor(COLOR_WINDOWTEXT);
                clrLink = clrLinkHover = GetSysColor(COLOR_HOTLIGHT);
            }

            int padL = ScaleDpi(12), padR = ScaleDpi(12);
            int hdrH = g_ScaledHeaderHeight, ftrH = g_ScaledFooterHeight;

            // Sfondo
            RECT rc = {0, 0, g_ScaledWidth, g_ScaledHeight};
            GdiObj hBrBg(CreateSolidBrush(clrBg));
            FillRect(hdcMem, &rc, (HBRUSH)hBrBg.get());

            // Header
            RECT rcHdr = {0, 0, g_ScaledWidth, hdrH};
            GdiObj hBrHdr(CreateSolidBrush(clrHeaderBg));
            FillRect(hdcMem, &rcHdr, (HBRUSH)hBrHdr.get());
            {
                GdiObj hPen(CreatePen(PS_SOLID, borderW, clrBorderLine1));
                SelectGuard sg(hdcMem, hPen);
                MoveToEx(hdcMem, 0, hdrH, NULL);
                LineTo(hdcMem, g_ScaledWidth, hdrH);
            }

            // Footer
            RECT rcFtr = {0, g_ScaledHeight - ftrH, g_ScaledWidth, g_ScaledHeight};
            GdiObj hBrFtr(CreateSolidBrush(clrFooterBg));
            FillRect(hdcMem, &rcFtr, (HBRUSH)hBrFtr.get());
            {
                GdiObj hPen1(CreatePen(PS_SOLID, borderW, clrBorderLine1));
                SelectGuard sg(hdcMem, hPen1);
                MoveToEx(hdcMem, 0, g_ScaledHeight - ftrH, NULL);
                LineTo(hdcMem, g_ScaledWidth, g_ScaledHeight - ftrH);
            }

            SetBkMode(hdcMem, TRANSPARENT);

            // Leggi problemi e stato in un unico snapshot coerente.
            int activeProblems, criticalProblems, secState, problemTypesCopy[MAX_PROBLEMS];
            {
                SRWGuard guard(g_Ctx.srwLock, false);
                activeProblems = g_ActiveProblems;
                criticalProblems = g_CriticalProblems;
                secState = g_SecurityState;
                memcpy(problemTypesCopy, g_ProblemTypes, sizeof(g_ProblemTypes));
            }

            // Selezione dinamica della bandiera senza modificare la system tray:
            // ID 0 = buono, ID 1 = avviso, ID 2 = allarme.
            void *flagBitmap = g_pBmpFlyoutGood;
            HICON flagFallback = g_hFlyoutIconGood;
            if (secState >= STATE_ALERT) {
                flagBitmap = g_pBmpFlyoutAlert;
                flagFallback = g_hFlyoutIconAlert;
            } else if (secState >= STATE_WARNING) {
                flagBitmap = g_pBmpFlyoutWarning;
                flagFallback = g_hFlyoutIconWarning;
            }

            // Tutti e tre i PNG sono 32x32 e usano la stessa pipeline GDI+ HQ.
            int flagSize = ScaleDpi(32);
            int flagY = (hdrH - flagSize) / 2;
            if (!DrawGdipBitmapHighQuality(hdcMem, flagBitmap, padL, flagY, flagSize, flagSize)) {
                // Fallback HICON dello stesso stato se GDI+ non è disponibile.
                DrawIconEx(hdcMem, padL, flagY, flagFallback, flagSize, flagSize, 0, NULL,
                           DI_NORMAL);
            }

            int txL = padL + flagSize + ScaleDpi(8);

            if (activeProblems > 0) {
                // Come nell'originale Windows 7/8.1: la prima riga conta solo i problemi
                // "importanti" (critici), non il totale. La riga "N total messages" va
                // mostrata SOLO se il totale differisce dagli importanti (es. ci sono
                // anche avvisi non critici) - altrimenti l'originale mostra una riga sola.
                int importantCount = (criticalProblems > 0) ? criticalProblems : activeProblems;
                BOOL showTotalLine = (importantCount != activeProblems);

                // "N important messages" in blu e bold (prima riga)
                WCHAR headerBuf[64] = {0};
                const WCHAR *singular = LOC(STR_SUBTITLE_ALERT1);
                const WCHAR *wordPart = wcschr(singular, L' ');
                if (wordPart) {
                    const WCHAR *base = (importantCount == 1) ? singular : LOC(STR_SUBTITLE_ALERT2);
                    const WCHAR *wp = wcschr(base, L' ');
                    if (wp) {
                        StringCchPrintfW(headerBuf, ARRAYSIZE(headerBuf), L"%d%s", importantCount,
                                         wp);
                    } else {
                        StringCchPrintfW(headerBuf, ARRAYSIZE(headerBuf), L"%d %s", importantCount,
                                         base);
                    }
                } else {
                    StringCchPrintfW(headerBuf, ARRAYSIZE(headerBuf), L"%d %s", importantCount,
                                     singular);
                }

                // Prima riga: "N important messages" in blu e bold.
                // Se non c'e' una seconda riga, va centrata sull'intera altezza header
                // (come "Action Center" nello stato senza problemi), non ancorata in alto.
                SelectGuard sg(hdcMem, g_hFontBold);
                SetTextColor(hdcMem, clrLink); // BLU
                RECT rcT = showTotalLine
                               ? RECT{txL, ScaleDpi(5), g_ScaledWidth - padR, ScaleDpi(25)}
                               : RECT{txL, 0, g_ScaledWidth - padR, hdrH};
                DrawTextW(hdcMem, headerBuf, -1, &rcT, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

                if (showTotalLine) {
                    // Seconda riga: "N total messages" in blu (non bold)
                    SelectGuard sg2(hdcMem, g_hFontNormal);
                    SetTextColor(hdcMem, clrLink); // BLU (stesso colore dei link)
                    WCHAR totalBuf[64] = {0};
                    const WCHAR *totalText;
                    switch (g_CurrentLocalePack->langId) {
                    case 0x0410: // Italiano
                        totalText =
                            (activeProblems == 1) ? L"messaggio totale" : L"messaggi totali";
                        break;
                    case 0x040A: // Español
                        totalText = (activeProblems == 1) ? L"mensaje total" : L"mensajes totales";
                        break;
                    case 0x040C: // Français
                        totalText = (activeProblems == 1) ? L"message total" : L"messages totaux";
                        break;
                    case 0x0419: // Русский
                        if (activeProblems % 10 == 1 && activeProblems % 100 != 11)
                            totalText =
                                L"\u0432\u0441\u0435\u0433\u043E \u0441\u043E\u043E\u0431\u0449\u0435\u043D\u0438\u0435"; // ????? Русский??
                        else if (activeProblems % 10 >= 2 && activeProblems % 10 <= 4 &&
                                 (activeProblems % 100 < 10 || activeProblems % 100 >= 20))
                            totalText =
                                L"\u0432\u0441\u0435\u0433\u043E \u0441\u043E\u043E\u0431\u0449\u0435\u043D\u0438\u044F"; // ????? Русский??
                        else
                            totalText =
                                L"\u0432\u0441\u0435\u0433\u043E \u0441\u043E\u043E\u0431\u0449\u0435\u043D\u0438\u0439"; // ????? Русский??
                        break;
                    case 0x0816: // Portuguese
                        totalText = (activeProblems == 1) ? L"mensagem total" : L"mensagens totais";
                        break;
                    case 0x0407: // German
                        totalText =
                            (activeProblems == 1) ? L"gesamte Meldung" : L"gesamte Meldungen";
                        break;
                    case 0x0413: // Nederlands
                        totalText = (activeProblems == 1) ? L"totaalbericht" : L"totaalberichten";
                        break;
                    case 0x0415: // Polski
                        // Flessione polacca: 1 -> "wiadomość" (singolare); tutto il resto
                        // -> "wiadomości" (le forme 2-4 e 5+ coincidono in questa stringa,
                        // quindi non serve un ramo separato per il plurale "poche").
                        totalText = (activeProblems == 1) ? L"\u0142\u0105cznie wiadomo\u015B\u0107"
                                                          : L"\u0142\u0105cznie wiadomo\u015Bci";
                        break;
                    case 0x0418: // Română
                        totalText = (activeProblems == 1) ? L"mesaj total" : L"mesaje totale";
                        break;
                    case 0x041F: // Türkçe
                        totalText = L"toplam ileti";
                        break;
                    default: // English
                        totalText = (activeProblems == 1) ? L"total message" : L"total messages";
                        break;
                    }
                    StringCchPrintfW(totalBuf, ARRAYSIZE(totalBuf), L"%d %s", activeProblems,
                                     totalText);

                    // Riduci lo spazio tra le righe del 5% (da ScaleDpi(22) a ScaleDpi(21))
                    RECT rcTotal = {txL, ScaleDpi(24), g_ScaledWidth - padR, ScaleDpi(44)};
                    DrawTextW(hdcMem, totalBuf, -1, &rcTotal, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
                }
            } else {
                // "Action Center" in blu e bold
                SelectGuard sg(hdcMem, g_hFontBold);
                SetTextColor(hdcMem, clrLink);
                RECT rcTitleLine = {txL, ScaleDpi(5), g_ScaledWidth - padR, ScaleDpi(24)};
                DrawTextW(hdcMem, LOC(STR_ACTION_CENTER_TITLE), -1, &rcTitleLine,
                          DT_LEFT | DT_VCENTER | DT_SINGLELINE);

                // "No current issues detected." in blu (non bold)
                SelectGuard sg2(hdcMem, g_hFontNormal);
                SetTextColor(hdcMem, clrLink);
                RECT rcSubLine = {txL, ScaleDpi(24), g_ScaledWidth - padR, ScaleDpi(44)};
                const WCHAR *npText = LOC(STR_NO_PROBLEMS);
                const WCHAR *npNewline = wcschr(npText, L'\n');
                if (npNewline) {
                    WCHAR npLine1[128] = {0};
                    int npLen = (int)(npNewline - npText);
                    if (npLen > 127)
                        npLen = 127;
                    StringCchCopyNW(npLine1, ARRAYSIZE(npLine1), npText, npLen);
                    DrawTextW(hdcMem, npLine1, -1, &rcSubLine,
                              DT_LEFT | DT_VCENTER | DT_SINGLELINE);
                } else {
                    DrawTextW(hdcMem, npText, -1, &rcSubLine, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
                }
            }

            // ============================================================
            // MESSAGGI / PROBLEMI CON WRAPPING E ALTEZZA DINAMICA
            // ============================================================
            int msgY = hdrH + ScaleDpi(12);
            int shieldX = padL + ScaleDpi(4);
            int shieldW = ScaleDpi(16);
            int msgL = shieldX + shieldW + ScaleDpi(8);
            int msgR = g_ScaledWidth - padR;
            // Testo dei messaggi: un po' di respiro extra rispetto al bordo destro,
            // cosi' l'ultima riga del wrap non tocca mai il frame del flyout.
            int msgTextR = msgR - ScaleDpi(6);
            g_DisplayProblemCount = 0;

            if (activeProblems == 0) {
                // Descrizione statica (non cliccabile)
                const WCHAR *fullText = LOC(STR_NO_PROBLEMS);
                const WCHAR *newline = wcschr(fullText, L'\n');
                if (newline) {
                    const WCHAR *line2 = newline + 1;
                    SelectObject(hdcMem, g_hFontNormal);
                    // In High Contrast, body text must be COLOR_WINDOWTEXT so the
                    // user can actually read it; COLOR_GRAYTEXT (the previous
                    // choice) is reserved for disabled labels and gets dropped to
                    // a near-invisible gray on most HC schemes.
                    SetTextColor(hdcMem, highContrast ? GetSysColor(COLOR_WINDOWTEXT)
                                                      : (dark ? clrTitle : RGB(80, 80, 80)));
                    RECT rcLine2 = {padL, msgY, msgR,
                                    g_ScaledHeight - g_ScaledFooterHeight - ScaleDpi(4)};
                    DrawTextW(hdcMem, line2, -1, &rcLine2, DT_LEFT | DT_WORDBREAK);
                }
            } else {
                int displayCount =
                    (activeProblems < MAX_DISPLAY_PROBLEMS) ? activeProblems : MAX_DISPLAY_PROBLEMS;
                int lineH = ScaleDpi(22);
                int maxWidth = msgTextR - msgL;
                int rowHeights[MAX_DISPLAY_PROBLEMS] = {0};

                // Prima passata: calcola quante righe servono per ogni problema.
                for (int i = 0; i < displayCount; i++) {
                    const wchar_t *msgText = GetProblemText(problemTypesCopy[i]);
                    if (!msgText || !msgText[0])
                        continue;

                    SIZE textSize;
                    SelectObject(hdcMem, g_hFontNormal);
                    GetTextExtentExPointW(hdcMem, msgText, lstrlenW(msgText), maxWidth, NULL, NULL,
                                          &textSize);

                    int neededRows = 1;
                    if (textSize.cx > maxWidth && maxWidth > 0) {
                        neededRows = (textSize.cx + maxWidth - 1) / maxWidth;
                        if (neededRows > 3)
                            neededRows = 3;
                    }
                    rowHeights[i] = neededRows * lineH + ScaleDpi(4);
                }

                // Spaziatura 8% tra un problema e l'altro (in aggiunta al padding interno di ScaleDpi(4))
                int gapBetweenProblems = lineH / 12; // ~8% di lineH (22 * 0.08 = 1.76)

                // Disegna i problemi con wrapping
                int currentY = msgY;
                for (int i = 0; i < displayCount; i++) {
                    const wchar_t *msgText = GetProblemText(problemTypesCopy[i]);
                    if (!msgText || !msgText[0])
                        continue;
                    int rowHeight = rowHeights[i];
                    int rowTop = currentY;
                    int rowBottom = rowTop + rowHeight;

                    RECT rcRowFull = {0, rowTop, g_ScaledWidth, rowBottom};
                    RECT rcLink = {msgL, rowTop, msgTextR, rowBottom};

                    g_ProblemLinkRects[i] = rcRowFull;
                    g_ProblemTypesDisplay[i] = problemTypesCopy[i];
                    g_DisplayProblemCount = i + 1;
                    BOOL isHovering = (g_HoveredProblemIndex == i);
                    COLORREF rowTextColor = clrLink;
                    if (isHovering) {
                        // In High Contrast the pastel "selected" colors are
                        // unreadable on most schemes; use the system
                        // selection colors so the hovered row actually stands out.
                        COLORREF hoverBg;
                        COLORREF hoverBorder;
                        if (highContrast) {
                            hoverBg = GetSysColor(COLOR_HIGHLIGHT);
                            hoverBorder = GetSysColor(COLOR_WINDOWFRAME);
                            rowTextColor = GetSysColor(COLOR_HIGHLIGHTTEXT);
                        } else {
                            hoverBg = dark ? RGB(40, 40, 50) : RGB(228, 241, 252);
                            hoverBorder = dark ? RGB(60, 80, 120) : RGB(174, 212, 243);
                        }

                        // Hover a larghezza intera e 1.5% piu' alto per coprire
                        // meglio tutta l'area cliccabile della riga.
                        int hovH = rowBottom - rowTop;
                        int extraV = MulDiv(hovH, 15, 1000); // +1.5%
                        RECT rcHover = {0, rowTop - extraV, g_ScaledWidth, rowBottom + extraV};

                        GdiObj hBrHov(CreateSolidBrush(hoverBg));
                        GdiObj hPenHov(CreatePen(PS_SOLID, 1, hoverBorder));
                        SelectGuard sgPen(hdcMem, hPenHov);
                        SelectGuard sgBr(hdcMem, hBrHov);
                        RoundRect(hdcMem, rcHover.left, rcHover.top, rcHover.right, rcHover.bottom,
                                  3, 3);
                        SetCursor(LoadCursor(NULL, IDC_HAND));
                    }
                    if (g_pBmpShield16 || g_pBmpShield64 || g_hShieldIcon) {
                        int iconSize = ScaleDpi(16);
                        int shieldY = rowTop;
                        void *bmpShield =
                            (iconSize <= 16 && g_pBmpShield16) ? g_pBmpShield16 : g_pBmpShield64;
                        if (!DrawGdipBitmapHighQuality(hdcMem, bmpShield, shieldX, shieldY,
                                                       iconSize, iconSize)) {
                            // Fallback
                            DrawIconEx(hdcMem, shieldX, shieldY, g_hShieldIcon, iconSize, iconSize,
                                       0, NULL, DI_NORMAL);
                        }
                    }
                    SelectObject(hdcMem, g_hFontNormal);
                    SetTextColor(hdcMem, rowTextColor);
                    DrawTextW(hdcMem, msgText, -1, &rcLink,
                              DT_LEFT | DT_TOP | DT_WORDBREAK | DT_EDITCONTROL | DT_NOPREFIX |
                                  DT_END_ELLIPSIS);

                    currentY += rowHeight + gapBetweenProblems;
                }

                if (activeProblems > MAX_DISPLAY_PROBLEMS) {
                    SelectGuard sg(hdcMem, g_hFontSmall);
                    SetTextColor(hdcMem, clrLink);
                    RECT rcMore = {msgL, currentY, msgTextR, currentY + ScaleDpi(16)};
                    DrawTextW(hdcMem, LOC(STR_AND_MORE), -1, &rcMore, DT_LEFT | DT_SINGLELINE);
                }
            }
            // ============================================================
            // FOOTER LINK - Spostato 4% più in basso
            // ============================================================
            {
                SelectGuard sg(hdcMem, g_IsHoveringLink ? g_hFontLink : g_hFontNormal);
                SetTextColor(hdcMem, g_IsHoveringLink ? clrLinkHover : clrLink);

                RECT rcClient;
                GetClientRect(hwnd, &rcClient);
                int currentFtrH = g_ScaledFooterHeight;

                // Calcola l'inset per il rounded corners (se attivo)
                int topInset = g_Settings.useRoundedCorners ? (currentFtrH * 12) / 100 : 0;

                int offsetPercent = 13;
                int offsetPixels = (currentFtrH * offsetPercent) / 87;

                // Applica l'offset: aumenta topInset per spostare il testo verso il basso
                int adjustedTopInset = topInset + offsetPixels;

                RECT rcFtrDynamic = {0, rcClient.bottom - currentFtrH + adjustedTopInset,
                                     rcClient.right, rcClient.bottom};

                g_rcFooterLink = rcFtrDynamic;
                DrawTextW(hdcMem, LOC(STR_LINK_OPEN_AC), -1, &rcFtrDynamic,
                          DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
            }

            // ============================================================
            // BORDI (rimossi per look nativo Windows)
            // ============================================================
            // Il bordo è ora gestito interamente da DWM (DropShadow + Round Corners)

            BitBlt(hdc, 0, 0, g_ScaledWidth, g_ScaledHeight, hdcMem, 0, 0, SRCCOPY);
            EndPaint(hwnd, &ps);
            break;
        }
        case WM_DESTROY:
            // Both hooks must be removed here, not just the click-outside mouse
            // hook. CloseFlyout() / HideFlyout() already call them, but a stray
            // DestroyWindow from the cleanup path (e.g. WM_TRAY_SHUTDOWN) used
            // to leak the keyboard hook.
            RemoveClickOutsideHook();
            // Drop any pending click latch together with the window: a latch that
            // outlives the flyout can never belong to an in-flight gesture and
            // would otherwise risk eating a later open request.
            g_TrayClickWhileFlyoutOpen = FALSE;
            g_FlyoutClosing = FALSE;
            g_IsHoveringLink = FALSE;
            if (g_Ctx.hWndFlyout == hwnd)
                g_Ctx.hWndFlyout = NULL;
            KillTimer(hwnd, AUTOHIDE_TIMER_ID);
            InterlockedDecrement(&g_Ctx.refCount);
            break;
        }
        return DefWindowProcW(hwnd, uMsg, wParam, lParam);

    } catch (const std::exception &error) {
        Wh_Log(L"C++ exception in FlyoutWndProc: %S", error.what());
    } catch (...) {
        Wh_Log(L"C++ exception in FlyoutWndProc");
    }
    if (uMsg == WM_CREATE)
        return -1;
    if (uMsg == WM_NCCREATE)
        return FALSE;
    return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}
void CreateFlyoutWindow() {
    if (g_Ctx.hWndFlyout && IsWindow(g_Ctx.hWndFlyout))
        return;
    if (!g_Ctx.flyoutClassRegistered) {
        WNDCLASSEXW wc = {sizeof(WNDCLASSEXW)};
        wc.lpfnWndProc = FlyoutWndProc;
        wc.hInstance = GetModInstance();
        wc.lpszClassName = FLYOUT_CLASS_NAME;
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
        if (RegisterClassExW(&wc)) {
            g_Ctx.flyoutClassRegistered = TRUE;
        } else {
            Wh_Log(L"Flyout class registration failed: %lu", GetLastError());
            return; // non usare una classe residua con una vecchia WndProc
        }
    }

    // Calcola altezza dinamica in base ai problemi attivi
    int activeProblems;
    {
        SRWGuard guard(g_Ctx.srwLock, false);
        activeProblems = g_ActiveProblems;
    }

    // Aggiorna le metriche con l'altezza calcolata
    RecalcDpiMetrics(g_dpi, activeProblems);

    int flyoutHeight = g_ScaledHeight;
    int flyoutWidth = g_ScaledWidth;

    // NOTE: unlike the notify/toast popup below, the flyout is a window the
    // user explicitly opens by clicking the tray icon, exactly like the
    // Windows 7 network flyout recreation. That mod does NOT use
    // WS_EX_NOACTIVATE on its flyout and instead lets it become the
    // foreground/active window (see its ToggleFlyoutWindow(), which calls
    // ShowWindow(..., SW_SHOW) followed by SetForegroundWindow()). Keeping
    // WS_EX_NOACTIVATE here is what causes DWM to always treat this flyout
    // as an unfocused/inactive window, so with OpenGlass it never gets a
    // drop shadow or the active glass tint/highlight and instead is stuck
    // showing the inactive glass color. Dropping WS_EX_NOACTIVATE (and
    // activating it for real in CreateFlyoutWindow/ToggleFlyout below)
    // fixes that inconsistency with the rest of the Aero tray flyouts.
    DWORD dwExStyle = WS_EX_TOPMOST | WS_EX_TOOLWINDOW;
    DWORD dwStyle = g_Settings.useRoundedCorners ? (WS_POPUP | WS_THICKFRAME) : WS_POPUP;

    if (g_Settings.useRoundedCorners) {
        RECT rcWin = {0, 0, flyoutWidth, flyoutHeight};
        AdjustWindowRectEx(&rcWin, dwStyle, FALSE, dwExStyle);
        int w = rcWin.right - rcWin.left;
        int h = rcWin.bottom - rcWin.top;
        g_Ctx.hWndFlyout = CreateWindowExW(dwExStyle, FLYOUT_CLASS_NAME, L"Win7 AC", dwStyle, 0, 0,
                                           w, h, NULL, NULL, GetModInstance(), NULL);
    } else {
        g_Ctx.hWndFlyout =
            CreateWindowExW(dwExStyle, FLYOUT_CLASS_NAME, L"Win7 AC", dwStyle, 0, 0, flyoutWidth,
                            flyoutHeight, NULL, NULL, GetModInstance(), NULL);
    }
    if (!g_Ctx.hWndFlyout) {
        Wh_Log(L"Flyout creation failed: %lu", GetLastError());
        return;
    }

    // Posiziona SUBITO il flyout accanto all'icona tray, prima di mostrarlo.
    // Questo evita che appaia in (0,0) per un frame e poi salti.
    PositionWindowNearTray(g_Ctx.hWndFlyout);
}

// ============================================================================
// Notify Popup Window
// ============================================================================
LRESULT CALLBACK NotifyWndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    try {
        switch (uMsg) {
        case WM_NCHITTEST: {
            LRESULT lr = DefWindowProcW(hwnd, uMsg, wParam, lParam);
            switch (lr) {
            case HTTOP:
            case HTTOPRIGHT:
            case HTRIGHT:
            case HTBOTTOMRIGHT:
            case HTBOTTOM:
            case HTBOTTOMLEFT:
            case HTLEFT:
            case HTTOPLEFT:
                return HTBORDER;
            default:
                return lr;
            }
        }

        case WM_CREATE:
            InterlockedIncrement(&g_Ctx.refCount);
            RecalcDpiMetrics(GetDpiForWindow(hwnd));
            if (g_Ctx.darkMode) {
                BOOL useDark = TRUE;
                DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &useDark,
                                      sizeof(useDark));
            }
            break;
        case WM_DPICHANGED: {
            RecalcDpiMetrics(HIWORD(wParam));
            InitGlobalFonts();
            RECT *prcNew = (RECT *)lParam;
            SetWindowPos(hwnd, NULL, prcNew->left, prcNew->top, prcNew->right - prcNew->left,
                         prcNew->bottom - prcNew->top, SWP_NOZORDER | SWP_NOACTIVATE);
            InvalidateRect(hwnd, NULL, TRUE);
            break;
        }
        case WM_TIMER:
            if (wParam == NOTIFY_TIMER_ID) {
                KillTimer(hwnd, NOTIFY_TIMER_ID);
                ShowWindow(hwnd, SW_HIDE);
                g_NotifyShowing = FALSE;
            }
            break;
        case WM_ERASEBKGND:
            return 1;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_SETCURSOR:
            SetCursor(LoadCursor(NULL, IDC_HAND));
            return TRUE;
        case WM_LBUTTONDOWN:
            ShellExecuteW(NULL, L"open", L"control.exe", L"/name Microsoft.ActionCenter", NULL,
                          SW_SHOWNORMAL);
            ShowWindow(hwnd, SW_HIDE);
            KillTimer(hwnd, NOTIFY_TIMER_ID);
            g_NotifyShowing = FALSE;
            break;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            if (!hdc) {
                EndPaint(hwnd, &ps);
                break;
            }
            MemDcGuard dcMem(hdc, g_ScaledNotifyWidth, g_ScaledNotifyHeight);
            if (!dcMem.valid()) {
                EndPaint(hwnd, &ps);
                break;
            }
            HDC hdcMem = dcMem.get();
            int iconSize = g_ScaledIconSize, borderW = g_BorderPenWidth;
            BOOL dark = g_Ctx.darkMode;
            COLORREF clrNotifyBg = dark ? COLOR_DARK_NOTIFY_BG : COLOR_NOTIFY_BG;
            COLORREF clrNotifyBorder = dark ? COLOR_DARK_NOTIFY_BORDER : COLOR_NOTIFY_BORDER;
            COLORREF clrNotifyTitleBg = dark ? COLOR_DARK_NOTIFY_TITLE_BG : COLOR_NOTIFY_TITLE_BG;
            COLORREF clrTitle = dark ? COLOR_DARK_TITLE : COLOR_TITLE;
            COLORREF clrText = dark ? COLOR_DARK_TEXT : COLOR_TEXT_DARK;
            COLORREF clrLink = dark ? COLOR_DARK_LINK : COLOR_LINK;

            // High Contrast themes override the custom palette with system colors.
            if (IsHighContrastActive()) {
                clrNotifyBg = GetSysColor(COLOR_WINDOW);
                clrNotifyBorder = GetSysColor(COLOR_WINDOWFRAME);
                clrNotifyTitleBg = GetSysColor(COLOR_BTNFACE);
                clrTitle = GetSysColor(COLOR_WINDOWTEXT);
                clrText = GetSysColor(COLOR_WINDOWTEXT);
                clrLink = GetSysColor(COLOR_HOTLIGHT);
            }
            RECT rc = {0, 0, g_ScaledNotifyWidth, g_ScaledNotifyHeight};
            GdiObj hBrBg(CreateSolidBrush(clrNotifyBg));
            FillRect(hdcMem, &rc, (HBRUSH)hBrBg.get());
            {
                GdiObj hPen(CreatePen(PS_SOLID, borderW, clrNotifyBorder));
                SelectGuard sgPen(hdcMem, hPen);
                GdiObj hBrNull(GetStockObject(NULL_BRUSH), false);
                SelectGuard sgBr(hdcMem, hBrNull);
                Rectangle(hdcMem, 0, 0, g_ScaledNotifyWidth, g_ScaledNotifyHeight);
            }
            {
                GdiObj hBrTitle(CreateSolidBrush(clrNotifyTitleBg));
                SelectGuard sg(hdcMem, hBrTitle);
                Rectangle(hdcMem, borderW, borderW, g_ScaledNotifyWidth - borderW, ScaleDpi(22));
            }
            SetBkMode(hdcMem, TRANSPARENT);
            {
                SelectGuard sg(hdcMem, g_hFontBold);
                SetTextColor(hdcMem, clrTitle);
                RECT rcT = {ScaleDpi(8), ScaleDpi(2), g_ScaledNotifyWidth - ScaleDpi(8),
                            ScaleDpi(20)};
                DrawTextW(hdcMem, LOC(STR_NOTIFY_TITLE), -1, &rcT, DT_LEFT | DT_SINGLELINE);
            }
            int secState;
            {
                SRWGuard guard(g_Ctx.srwLock, false);
                secState = g_SecurityState;
            }
            void *notifyBitmap = g_pBmpFlyoutGood;
            HICON notifyFallback = g_hFlyoutIconGood;
            if (secState >= STATE_ALERT) {
                notifyBitmap = g_pBmpFlyoutAlert;
                notifyFallback = g_hFlyoutIconAlert;
            } else if (secState >= STATE_WARNING) {
                notifyBitmap = g_pBmpFlyoutWarning;
                notifyFallback = g_hFlyoutIconWarning;
            }
            if (!DrawGdipBitmapHighQuality(hdcMem, notifyBitmap, ScaleDpi(10), ScaleDpi(26),
                                           iconSize, iconSize)) {
                DrawIconEx(hdcMem, ScaleDpi(10), ScaleDpi(26), notifyFallback, iconSize, iconSize,
                           0, NULL, DI_NORMAL);
            }
            int txL = ScaleDpi(10) + iconSize + ScaleDpi(6);
            {
                SelectGuard sg(hdcMem, g_hFontSmall);
                SetTextColor(hdcMem, clrText);
                RECT rcM = {txL, ScaleDpi(26), g_ScaledNotifyWidth - ScaleDpi(8), ScaleDpi(44)};
                DrawTextW(hdcMem,
                          (secState > STATE_GOOD) ? LOC(STR_NOTIFY_SIMULATED)
                                                  : LOC(STR_NOTIFY_MESSAGE),
                          -1, &rcM, DT_LEFT | DT_WORDBREAK);
            }
            {
                SelectGuard sg(hdcMem, g_hFontLink);
                SetTextColor(hdcMem, clrLink);
                RECT rcL = {txL, ScaleDpi(44), g_ScaledNotifyWidth - ScaleDpi(8), ScaleDpi(58)};
                DrawTextW(hdcMem, LOC(STR_LINK_OPEN_AC), -1, &rcL, DT_LEFT | DT_SINGLELINE);
            }
            BitBlt(hdc, 0, 0, g_ScaledNotifyWidth, g_ScaledNotifyHeight, hdcMem, 0, 0, SRCCOPY);
            EndPaint(hwnd, &ps);
            break;
        }
        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE) {
                KillTimer(hwnd, NOTIFY_TIMER_ID);
                SetTimer(hwnd, NOTIFY_TIMER_ID, 1500, NULL);
            }
            break;
        case WM_DESTROY:
            KillTimer(hwnd, NOTIFY_TIMER_ID);
            if (g_Ctx.hWndNotify == hwnd)
                g_Ctx.hWndNotify = NULL;
            g_NotifyShowing = FALSE;
            InterlockedDecrement(&g_Ctx.refCount);
            break;
        }
        return DefWindowProcW(hwnd, uMsg, wParam, lParam);

    } catch (const std::exception &error) {
        Wh_Log(L"C++ exception in NotifyWndProc: %S", error.what());
    } catch (...) {
        Wh_Log(L"C++ exception in NotifyWndProc");
    }
    if (uMsg == WM_CREATE)
        return -1;
    if (uMsg == WM_NCCREATE)
        return FALSE;
    return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}

void CreateNotifyWindow() {
    if (g_Ctx.hWndNotify && IsWindow(g_Ctx.hWndNotify))
        return;
    if (g_Ctx.isUninitializing)
        return;
    if (g_Ctx.trayThreadId && GetCurrentThreadId() != g_Ctx.trayThreadId) {
        Wh_Log(L"CreateNotifyWindow rejected on non-tray thread");
        return;
    }
    if (!g_Ctx.notifyClassRegistered) {
        WNDCLASSEXW wc = {sizeof(WNDCLASSEXW)};
        wc.lpfnWndProc = NotifyWndProc;
        wc.hInstance = GetModInstance();
        wc.lpszClassName = NOTIFY_WINDOW_CLASS_NAME;
        wc.hCursor = LoadCursor(NULL, IDC_HAND);
        if (RegisterClassExW(&wc)) {
            g_Ctx.notifyClassRegistered = TRUE;
        } else {
            Wh_Log(L"Notify class registration failed: %lu", GetLastError());
            return; // evita una WndProc residua appartenente alla vecchia build
        }
    }
    g_Ctx.hWndNotify =
        CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                        NOTIFY_WINDOW_CLASS_NAME, L"", WS_POPUP, 0, 0, g_ScaledNotifyWidth,
                        g_ScaledNotifyHeight, NULL, NULL, GetModInstance(), NULL);
    if (!g_Ctx.hWndNotify)
        Wh_Log(L"Notify window creation failed: %lu", GetLastError());
}

// ============================================================================
// Tray Message Handler
// ============================================================================
// ============================================================================
// Tray Message Handler
// ============================================================================
static std::atomic<bool> g_privateTrayReplayRequested{false};

LRESULT CALLBACK TrayMsgHandlerProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    try {
        if (g_Ctx.taskbarCreatedMessage && uMsg == g_Ctx.taskbarCreatedMessage) {
            Wh_Log(L"TaskbarCreated received; scheduling tray icon re-creation");
            g_privateTrayReplayRequested.store(true, std::memory_order_release);

            // After explorer restart the old balloon no longer belongs to a valid
            // tray icon. Release its local HICON before scheduling recovery.
            ReleaseProblemBalloonResources();

            // Schedule a short delayed recovery instead of racing Shell_NotifyIcon.
            // The taskbar was rebuilt, so this is a brand-new situation: give the
            // capped recovery budget back.
            g_Ctx.trayIconAdded = FALSE;
            g_Ctx.trayRetryAttempt = 0;
            g_TrayRecoveryCycleCount = 0;
            g_TrayHealthFailureCount = 0;
            KillTimer(hwnd, TRAY_RETRY_TIMER_ID);
            KillTimer(hwnd, TRAY_HEALTH_TIMER_ID);
            SetTimer(hwnd, TRAY_RETRY_TIMER_ID, 300, NULL);
            SetTimer(hwnd, TRAY_HEALTH_TIMER_ID, 15000, NULL);
            return 0;
        }
        if (uMsg == WM_TIMER) {
            if (wParam == PROBLEM_BALLOON_TIMER_ID) {
                RemoveProblemBalloon();
                return 0;
            }
            if (wParam == REFRESH_TIMER_ID) {
                if (!g_Ctx.isUninitializing) {
                    int prevStateBk, prevProblemsBk;
                    {
                        SRWGuard g(g_Ctx.srwLock, false);
                        prevStateBk = g_SecurityState;
                        prevProblemsBk = g_ActiveProblems;
                    }

                    RefreshSecurityState();

                    int newStateBk, newProblemsBk;
                    {
                        SRWGuard g(g_Ctx.srwLock, false);
                        newStateBk = g_SecurityState;
                        newProblemsBk = g_ActiveProblems;
                    }

                    // Backoff del refresh periodico: se lo stato resta invariato per
                    // diversi controlli consecutivi, allunga gradualmente l'intervallo
                    // (fino a 4x, cap 30s) per ridurre il carico CPU quando tutto e'
                    // stabile. Alla prima variazione si torna subito all'intervallo base.
                    // Non modifica alcun percorso di notifica/balloon: agisce solo sul
                    // periodo del timer REFRESH_TIMER_ID.
                    if (g_Settings.refreshInterval > 0 && hwnd && IsWindow(hwnd)) {
                        if (prevStateBk == newStateBk && prevProblemsBk == newProblemsBk) {
                            if (g_RefreshNoChangeCount < 0x7FFFFFFF)
                                g_RefreshNoChangeCount++;
                        } else {
                            g_RefreshNoChangeCount = 0;
                        }

                        UINT_PTR baseInterval = (UINT_PTR)g_Settings.refreshInterval;
                        UINT_PTR desiredInterval = baseInterval;
                        if (g_RefreshNoChangeCount >= 12) {
                            UINT_PTR mul = 1 + (g_RefreshNoChangeCount - 12) / 12;
                            if (mul > 4)
                                mul = 4;
                            desiredInterval = baseInterval * mul;
                            if (desiredInterval > 30000)
                                desiredInterval = 30000;
                        }

                        if (desiredInterval != g_RefreshCurrentInterval) {
                            KillTimer(hwnd, REFRESH_TIMER_ID);
                            g_Ctx.refreshTimer =
                                SetTimer(hwnd, REFRESH_TIMER_ID, (UINT)desiredInterval, NULL);
                            g_RefreshCurrentInterval = desiredInterval;
                        }
                    }
                }
                return 0;
            }
            if (wParam == STARTUP_NOTIFY_TIMER_ID) {
                KillTimer(hwnd, STARTUP_NOTIFY_TIMER_ID);
                if (!g_Ctx.isUninitializing)
                    CheckStartupNotification();
                return 0;
            }
            if (wParam == TRAY_RETRY_TIMER_ID) {
                RunTrayIconRecoveryAttempt();
                return 0;
            }
            if (wParam == TRAY_HEALTH_TIMER_ID) {
                if (!g_Ctx.isUninitializing) {
                    if (IsTrayIconReachable()) {
                        g_TrayHealthFailureCount = 0;
                        // Reachability restored: allow a fresh set of recoveries
                        // if the icon ever gets lost again.
                        g_TrayRecoveryCycleCount = 0;
                    } else if (++g_TrayHealthFailureCount >= TRAY_HEALTH_PROBE_STRIKES) {
                        UINT failedProbes = g_TrayHealthFailureCount;
                        g_TrayHealthFailureCount = 0;
                        Wh_Log(L"Tray probe failed %u times; scheduling idempotent recovery", failedProbes);
                        ScheduleTrayIconRecovery();
                    }
                }
                return 0;
            }
        }
        if (uMsg == WM_TRAY_SHUTDOWN) {
            // Tutto cio' che possiede una WndProc della mod viene distrutto qui,
            // sul thread proprietario, prima che Windhawk scarichi il codice.
            InterlockedExchange(&g_Ctx.isUninitializing, 1L);
            RemoveClickOutsideHook();

            KillTimer(hwnd, PROBLEM_BALLOON_TIMER_ID);
            KillTimer(hwnd, REFRESH_TIMER_ID);
            KillTimer(hwnd, TRAY_RETRY_TIMER_ID);
            KillTimer(hwnd, TRAY_HEALTH_TIMER_ID);
            KillTimer(hwnd, STARTUP_NOTIFY_TIMER_ID);
            RemoveProblemBalloon();

            HWND hFly = g_Ctx.hWndFlyout;
            if (hFly && IsWindow(hFly)) {
                // Nessuna AnimateWindow durante l'unload: distruzione sincrona.
                KillTimer(hFly, AUTOHIDE_TIMER_ID);
                DestroyWindow(hFly);
            }

            HWND hNotify = g_Ctx.hWndNotify;
            if (hNotify && IsWindow(hNotify)) {
                KillTimer(hNotify, NOTIFY_TIMER_ID);
                DestroyWindow(hNotify);
            }

            PostQuitMessage(0);
            return 0;
        }
        if (uMsg == WM_TRAY_ICON_MSG) {
            UINT trayEvent = LOWORD(lParam);

            if (trayEvent == NIN_BALLOONSHOW) {
                g_ProblemBalloonShowing = TRUE;
                return 0;
            }
            if (trayEvent == NIN_BALLOONHIDE || trayEvent == NIN_BALLOONTIMEOUT) {
                ReleaseProblemBalloonResources();
                return 0;
            }
            if (trayEvent == NIN_BALLOONUSERCLICK) {
                try {
                    RemoveProblemBalloon();
                    // A balloon click must open the flyout. The low-level mouse hook can
                    // have queued WM_SAFE_CLOSE before this notification reaches the tray
                    // window, so do not let the visibility check suppress the open request.
                    // If it is still visible, queue the close first; the subsequent trigger
                    // then re-opens it through the normal ToggleFlyout path.
                    if (g_Ctx.hWndFlyout && IsWindow(g_Ctx.hWndFlyout) &&
                        IsWindowVisible(g_Ctx.hWndFlyout)) {
                        PostMessageW(g_Ctx.hWndFlyout, WM_SAFE_CLOSE, 0, 0);
                    }
                    PostMessageW(hwnd, WM_TRIGGER_FLYOUT, 0, 0);
                } catch (...) {
                    Wh_Log(L"Exception in NIN_BALLOONUSERCLICK");
                }
                return 0;
            }
            if (trayEvent == WM_LBUTTONUP) {
                if (g_ProblemBalloonShowing)
                    RemoveProblemBalloon();
                PostMessageW(hwnd, WM_TRIGGER_FLYOUT, 0, 0);
                return 0;
            }
            if (trayEvent == WM_RBUTTONUP) {
                if (g_ProblemBalloonShowing)
                    RemoveProblemBalloon();
                static DWORD lastMenuTime = 0;
                if (GetTickCount() - lastMenuTime < 500)
                    return 0;
                lastMenuTime = GetTickCount();

                if (g_Ctx.hWndFlyout && IsWindow(g_Ctx.hWndFlyout) &&
                    IsWindowVisible(g_Ctx.hWndFlyout)) {
                    PostMessageW(g_Ctx.hWndFlyout, WM_SAFE_CLOSE, 0, 0);
                }
                if (g_Ctx.isUninitializing)
                    return 0;
                POINT pt;
                GetCursorPos(&pt);
                HMENU hMenu = CreatePopupMenu();
                if (hMenu) {
                    InsertMenuW(hMenu, 0, MF_BYPOSITION | MF_STRING, ID_MENU_OPEN_AC,
                                LOC(STR_LINK_OPEN_AC));
                    InsertMenuW(hMenu, 1, MF_BYPOSITION | MF_STRING, ID_MENU_TROUBLESHOOT,
                                LOC(STR_MENU_TROUBLESHOOT));
                    SetForegroundWindow(hwnd);
                    TrackPopupMenu(hMenu, TPM_LEFTALIGN | TPM_RIGHTBUTTON, pt.x, pt.y, 0, hwnd,
                                   NULL);
                    PostMessageW(hwnd, WM_NULL, 0, 0);
                    DestroyMenu(hMenu);
                }
                return 0;
            }
            return 0;
        }
        if (uMsg == WM_TRIGGER_FLYOUT) {

            ToggleFlyout();
            return 0;
        }
        if (uMsg == WM_REFRESH_DATA) {
            if (!g_Ctx.isUninitializing)
                RefreshSecurityState();
            return 0;
        }
        if (uMsg == WM_SECURITY_CHANGED) {
            if (!g_Ctx.isUninitializing) {
                RefreshSecurityState();
            }
            return 0;
        }
        if (uMsg == WM_SIMULATE_NOTIFICATION) {
            if (g_Settings.enableNotificationSimulation && !g_Ctx.isUninitializing) {
                SimulateNotification((int)wParam);
            }
            return 0;
        }
        if (uMsg == WM_CLEAR_NOTIFICATIONS) {
            if (!g_Ctx.isUninitializing)
                ClearNotifications();
            return 0;
        }
        if (uMsg == WM_SETTINGS_CHANGED) {
            // Handle hotkey and timer updates from the tray thread (correct thread affinity)
            if (!g_Ctx.isUninitializing) {
                // Rebuild the tray tooltip here, on the tray thread, instead of
                // calling it directly from Wh_ModSettingsChanged() (which can run
                // on an arbitrary thread). EnsureTrayTooltip() can reach
                // AddTrayIcon() -> CheckSecurityProviders() + Shell_NotifyIconW +
                // SetTimer on windows/timers owned by this thread, so calling it
                // off-thread would race with the tray thread's own timers
                // (review issue - optional item).
                EnsureTrayTooltip();
                // Applica subito l'opzione theme (auto/light/dark) e forza il
                // repaint di flyout e popup di notifica con i nuovi colori.
                ApplyThemeToWindows();
                if (g_Settings.enableHotkey) {
                    RegisterHotKey(hwnd, HOTKEY_ID_SIMULATE, MOD_CONTROL, 'N');
                    RegisterHotKey(hwnd, HOTKEY_ID_CLEAR, MOD_CONTROL | MOD_SHIFT, 'N');
                } else {
                    UnregisterHotKey(hwnd, HOTKEY_ID_SIMULATE);
                    UnregisterHotKey(hwnd, HOTKEY_ID_CLEAR);
                }
                if (g_Settings.refreshInterval > 0) {
                    if (g_Ctx.refreshTimer)
                        KillTimer(hwnd, g_Ctx.refreshTimer);
                    g_Ctx.refreshTimer =
                        SetTimer(hwnd, REFRESH_TIMER_ID, g_Settings.refreshInterval, NULL);
                    // L'utente ha (ri)applicato le impostazioni: riparti dall'intervallo
                    // base invece di restare su un intervallo "rallentato" da un backoff
                    // precedente.
                    g_RefreshNoChangeCount = 0;
                    g_RefreshCurrentInterval = (UINT_PTR)g_Settings.refreshInterval;
                } else if (g_Ctx.refreshTimer) {
                    KillTimer(hwnd, g_Ctx.refreshTimer);
                    g_Ctx.refreshTimer = 0;
                    g_RefreshNoChangeCount = 0;
                    g_RefreshCurrentInterval = 0;
                }
            }
            return 0;
        }
        if (uMsg == WM_SETTINGCHANGE) {
            // Il tema chiaro/scuro di Windows e' cambiato mentre la mod e' in
            // esecuzione (broadcast "ImmersiveColorSet"). In modalita' "auto" il
            // flyout segue subito il sistema, senza dover riaprire le impostazioni.
            if (!g_Ctx.isUninitializing && g_Settings.theme == 0 && lParam &&
                wcsstr((LPCWSTR)lParam, L"ImmersiveColorSet") &&
                GetEffectiveDarkMode() != g_Ctx.darkMode) {
                ApplyThemeToWindows();
            }
            // Live Windows display-language detection: when the mod language is
            // set to "Auto (match Windows)", follow the Windows display language
            // live without restarting the mod or reopening the settings.
            if (g_Settings.language == 0) {
                LANGID ui = GetUserDefaultUILanguage();
                if (ui != g_LastDetectedUILang) {
                    DetermineLocale();
                    RefreshLocalizedUI();
                }
            }
            // High Contrast toggled while the mod is running (SPI_SETHIGHCONTRAST
            // broadcast, e.g. Left Alt+Left Shift+Print Screen). IsHighContrastActive()
            // is normally cached with a 2s TTL to keep the paint path cheap, but
            // that means an already-open flyout/notify window wouldn't pick up
            // the change until its next unrelated repaint. Force the cache fresh
            // now and invalidate both windows so the system-color swap is
            // immediate (review issue).
            if (wParam == SPI_SETHIGHCONTRAST) {
                RefreshHighContrastNow();
                if (!g_Ctx.isUninitializing) {
                    if (g_Ctx.hWndFlyout && IsWindow(g_Ctx.hWndFlyout) &&
                        IsWindowVisible(g_Ctx.hWndFlyout)) {
                        InvalidateRect(g_Ctx.hWndFlyout, NULL, TRUE);
                    }
                    if (g_Ctx.hWndNotify && IsWindow(g_Ctx.hWndNotify) &&
                        IsWindowVisible(g_Ctx.hWndNotify)) {
                        InvalidateRect(g_Ctx.hWndNotify, NULL, TRUE);
                    }
                }
            }
            return 0;
        }
        if (uMsg == WM_COMMAND) {
            if (LOWORD(wParam) == ID_MENU_OPEN_AC)
                ShellExecuteW(NULL, L"open", L"control.exe", L"/name Microsoft.ActionCenter", NULL,
                              SW_SHOWNORMAL);
            else if (LOWORD(wParam) == ID_MENU_TROUBLESHOOT)
                ShellExecuteW(NULL, L"open", L"explorer.exe",
                              L"shell:::{C58C4893-3BE0-4B45-ABB5-A63E4B8C8651}", NULL,
                              SW_SHOWNORMAL);
            return 0;
        }
        if (uMsg == WM_HOTKEY) {
            if (g_Ctx.isUninitializing)
                return 0;
            if (wParam == HOTKEY_ID_SIMULATE && g_Settings.enableNotificationSimulation) {
                static int c = 0;
                c = (c % 4) + 1;
                // Il relativo handler aggiorna prima lo stato e mostra poi il
                // balloon, evitando che venga usata l'icona dello stato precedente.
                PostMessageW(hwnd, WM_SIMULATE_NOTIFICATION, c, 0);
                return 0;
            }
            if (wParam == HOTKEY_ID_CLEAR) {
                PostMessageW(hwnd, WM_CLEAR_NOTIFICATIONS, 0, 0);
                return 0;
            }
        }
        return DefWindowProcW(hwnd, uMsg, wParam, lParam);

    } catch (const std::exception &error) {
        Wh_Log(L"C++ exception in TrayMsgHandlerProc: %S", error.what());
    } catch (...) {
        Wh_Log(L"C++ exception in TrayMsgHandlerProc");
    }
    if (uMsg == WM_CREATE)
        return -1;
    if (uMsg == WM_NCCREATE)
        return FALSE;
    return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}
void EnsureTrayTooltip() {
    if (!g_Ctx.hWndMsgHandler || !IsWindow(g_Ctx.hWndMsgHandler))
        return;
    if (!g_Ctx.trayIconAdded) {
        AddTrayIcon();
        return;
    }

    WCHAR tipBuf[256] = {0};
    BuildTrayTooltip(tipBuf, ARRAYSIZE(tipBuf));
    const wchar_t *tip = tipBuf;

    // Usa NIM_MODIFY con NIF_TIP e NIF_SHOWTIP per aggiornare il tooltip
    NOTIFYICONDATAW nid = {0};
    nid.cbSize = sizeof(NOTIFYICONDATAW);
    nid.hWnd = g_Ctx.hWndMsgHandler;
    nid.uID = TRAY_ICON_ID;
    nid.uFlags = NIF_TIP | NIF_GUID | NIF_SHOWTIP;
    nid.guidItem = TRAY_ICON_GUID;
    StringCchCopyW(nid.szTip, ARRAYSIZE(nid.szTip), tip);

    Shell_NotifyIconW(NIM_MODIFY, &nid);
}
// ============================================================================
// Tray Thread
// ============================================================================
DWORD WINAPI TrayThreadProc(LPVOID lpParam) {
    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    if (!g_Ctx.trayMsgClassRegistered) {
        WNDCLASSEXW mwc = {sizeof(WNDCLASSEXW)};
        mwc.lpfnWndProc = TrayMsgHandlerProc;
        mwc.hInstance = GetModInstance();
        mwc.lpszClassName = TRAY_MESSAGE_CLASS_NAME;
        if (RegisterClassExW(&mwc)) {
            g_Ctx.trayMsgClassRegistered = TRUE;
        } else {
            Wh_Log(L"Tray message class registration failed: %lu", GetLastError());
            if (g_Ctx.hTrayReadyEvent)
                SetEvent(g_Ctx.hTrayReadyEvent);
            CoUninitialize();
            return 1; // non usare la WndProc appartenente alla build precedente
        }
    }

    // TaskbarCreated è un broadcast inviato alle finestre top-level.
    // Usiamo WS_POPUP per riceverlo e ripristinare l'icona dopo il riavvio di Explorer.
    g_Ctx.taskbarCreatedMessage = RegisterWindowMessageW(L"TaskbarCreated");
    g_Ctx.hWndMsgHandler =
        CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, TRAY_MESSAGE_CLASS_NAME, L"", WS_POPUP,
                        0, 0, 0, 0, NULL, NULL, GetModInstance(), NULL);

    if (!g_Ctx.hWndMsgHandler) {
        if (g_Ctx.hTrayReadyEvent)
            SetEvent(g_Ctx.hTrayReadyEvent);
        CoUninitialize();
        return 1;
    }

    // La notify window appartiene ora allo stesso thread/message loop del
    // flyout e del tray handler, quindi puo' essere distrutta sincronicamente.
    CreateNotifyWindow();

    if (g_Ctx.hTrayReadyEvent)
        SetEvent(g_Ctx.hTrayReadyEvent);

    // At Windows startup / explorer restart the tray may not exist yet.
    // Wait a bit, then add; recovery timers cover the rest.
    if (!WaitForTaskbarReady(15000)) {
        Wh_Log(L"Shell_TrayWnd not ready within 15s - scheduling recovery");
    }
    // Se Wh_ModUninit e' arrivato durante l'attesa della taskbar, non
    // registrare nuove sorgenti asincrone dopo che il cleanup le ha fermate.
    if (!g_Ctx.isUninitializing) {
        AddTrayIcon();
        if (!g_Ctx.trayIconAdded)
            ScheduleTrayIconRecovery();
        EnsureTrayTooltip();
        RegisterWscNotifications();
        StartRegistryMonitor();

        if (g_Settings.refreshInterval > 0) {
            g_Ctx.refreshTimer =
                SetTimer(g_Ctx.hWndMsgHandler, REFRESH_TIMER_ID, g_Settings.refreshInterval, NULL);
            g_RefreshNoChangeCount = 0;
            g_RefreshCurrentInterval = (UINT_PTR)g_Settings.refreshInterval;
        }

        SetTimer(g_Ctx.hWndMsgHandler, TRAY_HEALTH_TIMER_ID, 15000, NULL);

        // Notifica di avvio: controlla "dopo un po'" (non subito) se ci sono
        // problemi, cosi' l'area notifiche di Windows e' gia' pronta e il
        // balloon non viene perso appena dopo il boot/riavvio di Explorer.
        if (g_isStartupCheck) {
            SetTimer(g_Ctx.hWndMsgHandler, STARTUP_NOTIFY_TIMER_ID, STARTUP_NOTIFY_DELAY_MS, NULL);
        }

        if (g_Settings.enableHotkey) {
            RegisterHotKey(g_Ctx.hWndMsgHandler, HOTKEY_ID_SIMULATE, MOD_CONTROL, 'N');
            RegisterHotKey(g_Ctx.hWndMsgHandler, HOTKEY_ID_CLEAR, MOD_CONTROL | MOD_SHIFT, 'N');
        }
    }

    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    // Thread cleanup. Fallback anche per un WM_QUIT che non sia passato
    // attraverso WM_TRAY_SHUTDOWN.
    RemoveClickOutsideHook();
    if (g_Ctx.hWndFlyout && IsWindow(g_Ctx.hWndFlyout))
        DestroyWindow(g_Ctx.hWndFlyout);
    if (g_Ctx.hWndNotify && IsWindow(g_Ctx.hWndNotify))
        DestroyWindow(g_Ctx.hWndNotify);

    if (g_Settings.enableHotkey) {
        UnregisterHotKey(g_Ctx.hWndMsgHandler, HOTKEY_ID_SIMULATE);
        UnregisterHotKey(g_Ctx.hWndMsgHandler, HOTKEY_ID_CLEAR);
    }
    if (g_Ctx.refreshTimer) {
        KillTimer(g_Ctx.hWndMsgHandler, REFRESH_TIMER_ID);
        g_Ctx.refreshTimer = 0;
    }
    KillTimer(g_Ctx.hWndMsgHandler, TRAY_RETRY_TIMER_ID);
    KillTimer(g_Ctx.hWndMsgHandler, TRAY_HEALTH_TIMER_ID);
    UnregisterWscNotifications();
    Shell_NotifyIconW(NIM_DELETE, &g_nid);
    if (g_nid.hIcon) {
        DestroyIcon(g_nid.hIcon);
        g_nid.hIcon = NULL;
    }
    DestroyWindow(g_Ctx.hWndMsgHandler);
    g_Ctx.hWndMsgHandler = NULL;
    CoUninitialize();
    return 0;
}

// ============================================================================
void CleanupModResources() {

    // 1. Blocca immediatamente nuove operazioni e nuove registrazioni.
    InterlockedExchange(&g_Ctx.isUninitializing, 1L);

    UnregisterWscNotifications();
    WaitForWscCallbacksToDrain();
    StopRegistryMonitor();
    if (g_Ctx.hTrayThread && g_Ctx.hTrayReadyEvent &&
        (!g_Ctx.hWndMsgHandler || !IsWindow(g_Ctx.hWndMsgHandler))) {
        WaitForSingleObject(g_Ctx.hTrayReadyEvent, 5000);
    }

    // 3. Chiedi al thread proprietario di distruggere TUTTE le sue finestre.
    // Non chiamiamo mai DestroyWindow da questo thread.
    BOOL shutdownPosted = FALSE;
    HWND hMsg = g_Ctx.hWndMsgHandler;
    if (hMsg && IsWindow(hMsg))
        shutdownPosted = PostMessageW(hMsg, WM_TRAY_SHUTDOWN, 0, 0);

    if (!shutdownPosted && g_Ctx.hTrayThread &&
        WaitForSingleObject(g_Ctx.hTrayThread, 0) == WAIT_TIMEOUT && g_Ctx.trayThreadId) {
        Wh_Log(L"Tray message window unavailable; posting WM_QUIT to owner thread");
        PostThreadMessageW(g_Ctx.trayThreadId, WM_QUIT, 0, 0);
    }

    // 4. La fine del thread e' la barriera: dopo non esistono WndProc, timer
    // o low-level mouse hook della mod ancora in esecuzione.
    if (g_Ctx.hTrayThread) {
        DWORD wr = WaitForSingleObject(g_Ctx.hTrayThread, 5000);
        if (wr == WAIT_TIMEOUT) {
            Wh_Log(L"Waiting for tray thread to finish owner-thread cleanup");
            WaitForSingleObject(g_Ctx.hTrayThread, INFINITE);
        }
        CloseHandle(g_Ctx.hTrayThread);
        g_Ctx.hTrayThread = NULL;
    }

    // Il tray thread potrebbe aver completato una registrazione WSC tardiva
    // mentre il cleanup attendeva il lock. Dopo la sua uscita non possono più
    // nascere nuove registrazioni; eseguiamo quindi una seconda barriera.
    WaitForWscCallbacksToDrain();

    if (g_Ctx.hTrayReadyEvent) {
        CloseHandle(g_Ctx.hTrayReadyEvent);
        g_Ctx.hTrayReadyEvent = NULL;
    }

    // Nessun DestroyWindow cross-thread. Questi controlli sono diagnostici:
    // normalmente il thread terminato ha gia' invalidato tutti gli HWND.
    if ((g_Ctx.hWndFlyout && IsWindow(g_Ctx.hWndFlyout)) ||
        (g_Ctx.hWndNotify && IsWindow(g_Ctx.hWndNotify)) ||
        (g_Ctx.hWndMsgHandler && IsWindow(g_Ctx.hWndMsgHandler))) {
        Wh_Log(L"WARNING: a mod window survived tray-thread shutdown");
    }

    g_Ctx.hWndFlyout = NULL;
    g_Ctx.hWndNotify = NULL;
    g_Ctx.hWndMsgHandler = NULL;

    // 5. Solo dopo la barriera del thread e' sicuro liberare il rendering.
    ShutdownGdiPlus();
    FreeAllIcons();
    FreeGlobalFonts();

    // 6. Le classi appartengono al modulo della mod, non a explorer.exe.
    HINSTANCE hInst = GetModInstance();
    if (g_Ctx.flyoutClassRegistered) {
        if (!UnregisterClassW(FLYOUT_CLASS_NAME, hInst) &&
            GetLastError() != ERROR_CLASS_DOES_NOT_EXIST)
            Wh_Log(L"Unregister flyout class failed: %lu", GetLastError());
        g_Ctx.flyoutClassRegistered = FALSE;
    }
    if (g_Ctx.notifyClassRegistered) {
        if (!UnregisterClassW(NOTIFY_WINDOW_CLASS_NAME, hInst) &&
            GetLastError() != ERROR_CLASS_DOES_NOT_EXIST)
            Wh_Log(L"Unregister notify class failed: %lu", GetLastError());
        g_Ctx.notifyClassRegistered = FALSE;
    }
    if (g_Ctx.trayMsgClassRegistered) {
        if (!UnregisterClassW(TRAY_MESSAGE_CLASS_NAME, hInst) &&
            GetLastError() != ERROR_CLASS_DOES_NOT_EXIST)
            Wh_Log(L"Unregister tray class failed: %lu", GetLastError());
        g_Ctx.trayMsgClassRegistered = FALSE;
    }

    // 7. Ora non esistono piu' thread o finestre che possano leggere g_Ctx.
    ZeroMemory(&g_Ctx, sizeof(g_Ctx));
    g_Initialized = FALSE;
}

// ===========================================================================
// Security and Maintenance Control Panel hub links (DirectUI UIFILE patch)
// Restores Troubleshooting + Recovery on the classic Action Center CPL page.
// Keeps original atom IDs for stability when expanding Security/Maintenance.
// ===========================================================================

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------
bool g_useEmbeddedUifile = false;

bool g_cplRestoreHubLinks = true;

void CplLoadSettings() {
    // GetLangPack() picks the hub-link language from g_LastDetectedUILang
    // (set by DetermineLocale(), which honors the mod's Language setting),
    // not from GetUserDefaultUILanguage() directly - otherwise the CPL links
    // would always follow Windows' UI language even when the user picked a
    // different one in the mod settings, out of step with the tray/flyout
    // strings (review issue). In control.exe, Wh_ModInit() returns right
    // after CplInit() and never reaches the LoadSettings()/DetermineLocale()
    // calls that the explorer.exe tray-UI path makes, so this is the only
    // place those run for that process - call them here too. Both are cheap
    // and idempotent, so the redundant call from the explorer.exe path is
    // harmless.
    LoadSettings();
    DetermineLocale();
    g_cplRestoreHubLinks = Wh_GetIntSetting(L"restoreCplHubLinks") != 0;
    g_useEmbeddedUifile = Wh_GetIntSetting(L"useEmbeddedUifile") != 0;
}

// ---------------------------------------------------------------------------
// Localization
// ---------------------------------------------------------------------------
struct LangPack {
    WORD primaryLang;
    const wchar_t *heading;
    const wchar_t *tsTitle;
    const wchar_t *tsDesc;
    const wchar_t *recTitle;
    const wchar_t *recDesc;
};

static const LangPack g_langPacks[] = {
    // English (0x09)
    {0x09, L"If the problem isn't listed, try one of these:", ::kAC3TextTroubleshooting[0],
     L"Find and fix problems with your computer.", L"Recovery", L"Refresh your PC without affecting your files, or reset it and start over."},

    // Italian (0x10)
    {0x10, L"Se il problema non \u00e8 incluso nell'elenco, provare uno dei metodi seguenti:", ::kAC3TextTroubleshooting[1],
     L"Trovare e risolvere i problemi del computer.", L"Ripristino", L"Aggiorna il PC mantenendo i file o reimpostalo e ricomincia dall'inizio."},

    // French (0x0c)
    {0x0c, L"Si le probl\u00e8me n'est pas r\u00e9pertori\u00e9, essayez l'une des m\u00e9thodes suivantes :", ::kAC3TextTroubleshooting[3],
     L"Rechercher et r\u00e9soudre les probl\u00e8mes de l'ordinateur.", L"R\u00e9cup\u00e9ration", L"Actualisez le PC sans affecter vos fichiers, ou r\u00e9initialisez-le et recommencez."},

    // Spanish (0x0a)
    {0x0a, L"Si el problema no est\u00e1 en la lista, pruebe uno de estos m\u00e9todos:", ::kAC3TextTroubleshooting[2],
     L"Buscar y solucionar problemas del equipo.", L"Recuperaci\u00f3n", L"Actualiza el PC sin afectar a los archivos o restabl\u00e9celo y empieza de nuevo."},

    // Russian (0x19)
    {0x19, L"\u0415\u0441\u043b\u0438 \u043f\u0440\u043e\u0431\u043b\u0435\u043c\u0430 \u043d\u0435 \u0443\u043a\u0430\u0437\u0430\u043d\u0430 \u0432 \u0441\u043f\u0438\u0441\u043a\u0435, \u043f\u043e\u043f\u0440\u043e\u0431\u0443\u0439\u0442\u0435 \u043e\u0434\u0438\u043d \u0438\u0437 \u0441\u043b\u0435\u0434\u0443\u044e\u0449\u0438\u0445 \u0441\u043f\u043e\u0441\u043e\u0431\u043e\u0432:", ::kAC3TextTroubleshooting[4],
     L"\u041f\u043e\u0438\u0441\u043a \u0438 \u0443\u0441\u0442\u0440\u0430\u043d\u0435\u043d\u0438\u0435 \u043f\u0440\u043e\u0431\u043b\u0435\u043c \u0441 \u043a\u043e\u043c\u043f\u044c\u044e\u0442\u0435\u0440\u043e\u043c.", L"\u0412\u043e\u0441\u0441\u0442\u0430\u043d\u043e\u0432\u043b\u0435\u043d\u0438\u0435", L"\u041e\u0431\u043d\u043e\u0432\u0438\u0442\u0435 \u041f\u041a, \u0441\u043e\u0445\u0440\u0430\u043d\u0438\u0432 \u0444\u0430\u0439\u043b\u044b, \u0438\u043b\u0438 \u0441\u0431\u0440\u043e\u0441\u044c\u0442\u0435 \u0435\u0433\u043e \u0438 \u043d\u0430\u0447\u043d\u0438\u0442\u0435 \u0441\u043d\u0430\u0447\u0430\u043b\u0430."},

    // Portuguese (0x16)
    {0x16, L"Se o problema n\u00E3o estiver na lista, experimente um destes m\u00E9todos:", ::kAC3TextTroubleshooting[5],
     L"Encontrar e corrigir problemas do computador.", L"Recupera\u00E7\u00E3o", L"Atualize o PC sem afetar os ficheiros ou restaure-o e recomece do in\u00EDcio."},

    // German (0x07)
    {0x07, L"Falls das Problem nicht aufgef\u00FChrt ist, versuchen Sie eine der folgenden Methoden:", ::kAC3TextTroubleshooting[6],
     L"Suchen und Beheben von Problemen mit dem Computer.", L"Wiederherstellung", L"Aktualisieren Sie den PC, ohne Ihre Dateien zu beeintr\u00E4chtigen, oder setzen Sie ihn zur\u00FCck und fangen Sie von vorn an."},

    // Dutch (primary lang 0x13)
    {0x13, L"Als het probleem niet in de lijst staat, probeer dan een van deze methoden:", ::kAC3TextTroubleshooting[7],
     L"Zoek naar en los problemen met uw computer op.", L"Herstel", L"Werk uw pc bij zonder uw bestanden te verliezen, of stel deze opnieuw in en begin opnieuw."},

    // Polish (primary lang 0x15)
    {0x15, L"Je\u015Bli problemu nie ma na li\u015Bcie, wypr\u00F3buj jedn\u0105 z tych metod:", ::kAC3TextTroubleshooting[8],
     L"Znajd\u017A i rozwi\u0105\u017C problemy z komputerem.", L"Odzyskiwanie", L"Od\u015Bwie\u017C komputer bez utraty plik\u00F3w lub zresetuj go i zacznij od nowa."},

    // Romanian (primary lang 0x18)
    {0x18, L"Dac\u0103 problema nu este listat\u0103, \u00Eencerca\u021Bi una dintre aceste metode:", ::kAC3TextTroubleshooting[9],
     L"G\u0103si\u021Bi \u0219i remedia\u021Bi problemele computerului.", L"Recuperare", L"Re\u00EEmprosp\u0103ta\u021Bi PC-ul f\u0103r\u0103 a afecta fi\u0219ierele sau reseta\u021Bi-l \u0219i \u00Eencepe\u021Bi din nou."},

    // Turkish (primary lang 0x1f) - NUOVO
    {0x1f, L"Sorun listede yoksa a\u015Fa\u011F\u0131daki y\u00F6ntemlerden birini deneyin:", ::kAC3TextTroubleshooting[10],
     L"Bilgisayar\u0131n\u0131zla ilgili sorunlar\u0131 bulur ve d\u00FCzeltir.", L"Kurtarma", L"Bilgisayar\u0131n\u0131z\u0131 dosyalar\u0131n\u0131z\u0131 etkilemeden yenileyin veya s\u0131f\u0131rlay\u0131p yeniden ba\u015Flay\u0131n."}};

static const LangPack *GetLangPack() {
    // Match the mod's effective UI language (g_Settings.language, resolved by
    // DetermineLocale() into g_LastDetectedUILang) instead of always following
    // GetUserDefaultUILanguage() directly - otherwise setting e.g. Italiano on
    // an English Windows would give an Italian flyout but English
    // "Troubleshooting"/"Recovery" CPL links (review issue).
    WORD ui = PRIMARYLANGID(g_LastDetectedUILang);
    for (const auto &p : g_langPacks) {
        if (p.primaryLang == ui) {
            return &p;
        }
    }
    for (const auto &p : g_langPacks) {
        if (p.primaryLang == 0x09) {
            return &p;
        }
    }
    return &g_langPacks[0];
}

static const char g_uifile201[] =
    "<duixml>\r\n"
    "<stylesheets>\r\n"
    "<style resid=\"cp_style\">\r\n"
    "<Button accessible=\"true\" contentalign=\"wrapleft\"/>\r\n"
    "<Element overhang=\"false\" background=\"argb(0,0,0,0)\"/>\r\n"
    "<NavigateButton overhang=\"false\" background=\"argb(0,0,0,0)\"/>\r\n"
    "<CCPushButton transparent=\"true\" accessible=\"true\" minsize=\"size(76rp,23rp)\" "
    "font=\"gtf(CONTROLPANELSTYLE,14,0)\" margin=\"rect(6rp,0rp,0rp,0rp)\"/>\r\n"
    "<CCCheckBox transparent=\"true\" accessible=\"true\" font=\"gtf(CONTROLPANELSTYLE,6,0)\" "
    "foreground=\"gtc(CONTROLPANELSTYLE,6,0,3803)\" "
    "background=\"themeable(dtb(CONTROLPANEL,2,0),window)\"/>\r\n"
    "<ComboBox transparent=\"true\" accessible=\"true\" font=\"gtf(CONTROLPANELSTYLE,14,0)\"/>\r\n"
    "<CCRadioButton transparent=\"true\" accessible=\"true\" font=\"gtf(CONTROLPANELSTYLE,6,0)\" "
    "foreground=\"gtc(CONTROLPANELSTYLE,6,0,3803)\" "
    "background=\"themeable(dtb(CONTROLPANEL,2,0),window)\"/>\r\n"
    "<CCSysLink transparent=\"true\" accessible=\"true\" font=\"gtf(CONTROLPANELSTYLE,6,0)\" "
    "foreground=\"gtc(CONTROLPANELSTYLE,6,0,3803)\" background=\"themeable(dtb(CONTROLPANEL,2,0), "
    "window)\"/>\r\n"
    "<Edit transparent=\"true\" themedborder=\"true\" width=\"120rp\" accessible=\"true\" "
    "accrole=\"text\" height=\"20rp\" font=\"gtf(CONTROLPANELSTYLE,6,0)\" "
    "foreground=\"gtc(CONTROLPANELSTYLE,6,0,3803)\"/>\r\n"
    "<if class=\"cp_topbox\">\r\n"
    "<Element accessible=\"true\" accrole=\"client\" "
    "background=\"themeable(dtb(CONTROLPANEL,2,0),window)\"/>\r\n"
    "</if>\r\n"
    "<if class=\"cp_hub_frame\">\r\n"
    "<Element padding=\"rect(13rp,1rp,1rp,10rp)\"/>\r\n"
    "</if>\r\n"
    "<if class=\"cp_spoke_frame\">\r\n"
    "<Element padding=\"rect(0rp,19rp,0rp,10rp)\"/>\r\n"
    "</if>\r\n"
    "<if class=\"cp_help_glyph\">\r\n"
    "<Button height=\"18rp\" width=\"18rp\" "
    "content=\"icon(99,sysmetric(49),sysmetric(50),library(imageres.dll))\" "
    "padding=\"rect(1rp,1rp,1rp,1rp)\" cursor=\"hand\" accRole=\"link\" accdefaction=\"click\" "
    "accState=\"0x00100000\" tooltip=\"true\"/>\r\n"
    "<if keyfocused=\"true\">\r\n"
    "<Button contentalign=\"focusrect\"/>\r\n"
    "</if>\r\n"
    "</if>\r\n"
    "<if class=\"cp_content_pane\">\r\n"
    "<Element width=\"600rp\" padding=\"rect(10rp,0rp,10rp,0rp)\" "
    "background=\"themeable(dtb(CONTROLPANEL,2,0),window)\"/>\r\n"
    "</if>\r\n"
    "<if class=\"cp_content_instruction\">\r\n"
    "<Element contentalign=\"wrapleft\" foreground=\"gtc(CONTROLPANELSTYLE,5,0,3803)\" "
    "font=\"gtf(CONTROLPANELSTYLE, 5, 0)\" accessible=\"true\" accRole=\"statictext\"/>\r\n"
    "</if>\r\n"
    "<if class=\"cp_content_v_spacer\">\r\n"
    "<Element height=\"7rp\"/>\r\n"
    "</if>\r\n"
    "<if class=\"cp_content_text\">\r\n"
    "<Element font=\"gtf(CONTROLPANELSTYLE, 6, 0)\" foreground=\"gtc(CONTROLPANELSTYLE,6,0,3803)\" "
    "contentalign=\"wrapleft\" accessible=\"true\" accRole=\"statictext\"/>\r\n"
    "<PText font=\"gtf(CONTROLPANELSTYLE, 6, 0)\" foreground=\"gtc(CONTROLPANELSTYLE,6,0,3803)\" "
    "contentalign=\"wrapleft\" accessible=\"true\" accRole=\"statictext\"/>\r\n"
    "</if>\r\n"
    "<if class=\"cp_content_title_text\">\r\n"
    "<Element font=\"gtf(CONTROLPANELSTYLE, 19, 0)\" "
    "foreground=\"gtc(CONTROLPANELSTYLE,19,0,3803)\" contentalign=\"wrapleft\" accessible=\"true\" "
    "accRole=\"statictext\"/>\r\n"
    "</if>\r\n"
    "<if class=\"cp_help_link\">\r\n"
    "<Button accessible=\"true\" accRole=\"link\" accdefaction=\"click\" "
    "foreground=\"gtc(CONTROLPANELSTYLE,7,1,3803)\" font=\"gtf(CONTROLPANELSTYLE,7,1)\" "
    "overhang=\"false\"/>\r\n"
    "<Element accessible=\"true\" accRole=\"link\" accdefaction=\"click\" "
    "foreground=\"gtc(CONTROLPANELSTYLE,7,1,3803)\" font=\"gtf(CONTROLPANELSTYLE,7,1)\" "
    "overhang=\"false\"/>\r\n"
    "<if keyfocused=\"true\">\r\n"
    "<Button contentalign=\"wrapleft | focusrect\"/>\r\n"
    "<Element contentalign=\"wrapleft | focusrect\"/>\r\n"
    "</if>\r\n"
    "<if enabled=\"false\">\r\n"
    "<Button foreground=\"gtc(CONTROLPANELSTYLE,7,4,3803)\" "
    "font=\"gtf(CONTROLPANELSTYLE,7,4)\"/>\r\n"
    "<Element foreground=\"gtc(CONTROLPANELSTYLE,7,4,3803)\" "
    "font=\"gtf(CONTROLPANELSTYLE,7,4)\"/>\r\n"
    "</if>\r\n"
    "<if mousefocused=\"true\">\r\n"
    "<Button cursor=\"hand\" foreground=\"gtc(CONTROLPANELSTYLE,7,2,3803)\" "
    "font=\"gtf(CONTROLPANELSTYLE,7,2)\"/>\r\n"
    "<Element cursor=\"hand\" foreground=\"gtc(CONTROLPANELSTYLE,7,2,3803)\" "
    "font=\"gtf(CONTROLPANELSTYLE,7,2)\"/>\r\n"
    "</if>\r\n"
    "</if>\r\n"
    "<if class=\"cp_content_link\">\r\n"
    "<Button accessible=\"true\" accRole=\"link\" accdefaction=\"click\" "
    "foreground=\"gtc(CONTROLPANELSTYLE,10,1,3803)\" font=\"gtf(CONTROLPANELSTYLE,10,1)\" "
    "overhang=\"false\"/>\r\n"
    "<Element accessible=\"true\" accRole=\"link\" accdefaction=\"click\" "
    "foreground=\"gtc(CONTROLPANELSTYLE,10,1,3803)\" font=\"gtf(CONTROLPANELSTYLE,10,1)\" "
    "overhang=\"false\"/>\r\n"
    "<if keyfocused=\"true\">\r\n"
    "<Button contentalign=\"wrapleft | focusrect\"/>\r\n"
    "<Element contentalign=\"wrapleft | focusrect\"/>\r\n"
    "</if>\r\n"
    "<if enabled=\"false\">\r\n"
    "<Button foreground=\"gtc(CONTROLPANELSTYLE,10,4,3803)\" "
    "font=\"gtf(CONTROLPANELSTYLE,10,4)\"/>\r\n"
    "<Element foreground=\"gtc(CONTROLPANELSTYLE,10,4,3803)\" "
    "font=\"gtf(CONTROLPANELSTYLE,10,4)\"/>\r\n"
    "</if>\r\n"
    "<if mousefocused=\"true\">\r\n"
    "<Button cursor=\"hand\" foreground=\"gtc(CONTROLPANELSTYLE,10,2,3803)\" "
    "font=\"gtf(CONTROLPANELSTYLE,10,2)\"/>\r\n"
    "<Element cursor=\"hand\" foreground=\"gtc(CONTROLPANELSTYLE,10,2,3803)\" "
    "font=\"gtf(CONTROLPANELSTYLE,10,2)\"/>\r\n"
    "</if>\r\n"
    "</if>\r\n"
    "<if class=\"cp_content_divider_header\">\r\n"
    "<Element background=\"themeable(dtb(CONTROLPANEL,2,0),window)\" "
    "foreground=\"gtc(CONTROLPANELSTYLE,9,0,3803)\" font=\"gtf(CONTROLPANELSTYLE, 9, 0)\" "
    "padding=\"rect(0rp,0rp,2rp,0rp)\" contentalign=\"wrapleft\" accessible=\"true\" "
    "accRole=\"statictext\"/>\r\n"
    "</if>\r\n"
    "<if class=\"cp_content_divider_line\">\r\n"
    "<Element height=\"1rp\" width=\"565rp\" "
    "background=\"themeable(dtb(CONTROLPANEL,17,0),buttonshadow)\"/>\r\n"
    "</if>\r\n"
    "<if class=\"cp_content_banner_box\">\r\n"
    "<Element padding=\"rect(7rp,7rp,7rp,7rp)\" "
    "background=\"themeable(dtb(CONTROLPANEL,18,0),window)\" "
    "borderthickness=\"rect(1rp,1rp,1rp,1rp)\" "
    "bordercolor=\"gtc(CONTROLPANELSTYLE,17,0,3821)\"/>\r\n"
    "</if>\r\n"
    "<if class=\"cp_command_sink\">\r\n"
    "<Element layoutpos=\"bottom\" background=\"themeable(dtb(CONTROLPANEL,12,0),window)\"/>\r\n"
    "</if>\r\n"
    "<if class=\"cp_command_float\">\r\n"
    "<Element layoutpos=\"top\" background=\"themeable(dtb(CONTROLPANEL,13,0),window)\"/>\r\n"
    "</if>\r\n"
    "<if class=\"cp_command_button_box\">\r\n"
    "<Element padding=\"rect(0rp,10rp,10rp,10rp)\" width=\"600rp\"/> \r\n"
    "</if>\r\n"
    "</style>\r\n"
    "#pragma once\r\n"
    "<style resid=\"healthcenter_style\">\r\n"
    "<if class=\"hc_content_box\">\r\n"
    "<Element padding=\"rect(12rp,5rp,12rp,5rp)\" borderthickness=\"rect(1rp,1rp,1rp,1rp)\" "
    "bordercolor=\"gtc(CONTROLPANELSTYLE,17,0,3821)\"/>\r\n"
    "</if>\r\n"
    "<if class=\"hc_highcontrast_content_box\">\r\n"
    "<Element padding=\"rect(12rp,5rp,12rp,5rp)\" borderthickness=\"rect(1rp,1rp,1rp,1rp)\" "
    "bordercolor=\"activecaption\"/>\r\n"
    "</if>\r\n"
    "<if class=\"hc_red_content_banner_box\">\r\n"
    "<Element background=\"gradient(RGB(172,1,0),RGB(222,1,0),1)\" width=\"20rp\"/>\r\n"
    "</if>\r\n"
    "<if class=\"hc_yellow_content_banner_box\">\r\n"
    "<Element background=\"gradient(RGB(242,177,0),RGB(255,206,73),1)\" width=\"20rp\"/>\r\n"
    "</if>\r\n"
    "<if class=\"hc_highcontrast_content_banner_box\">\r\n"
    "<Element background=\"activecaption\" width=\"20rp\"/>\r\n"
    "</if>\r\n"
    "<if class=\"cp_content_v_spacer\">\r\n"
    "<Element height=\"7rp\"/>\r\n"
    "</if>\r\n"
    "<if class=\"ExpandoButtonText\">\r\n"
    "<Element font=\"gtf(CONTROLPANELSTYLE, 5, 0)\" foreground=\"gtc(CONTROLPANELSTYLE,7,1,3803)\" "
    "contentalign=\"wrapleft\" layoutpos=\"top\"/>\r\n"
    "<if keyfocused=\"true\">\r\n"
    "<Element contentalign=\"wrapleft | focusrect\"/>\r\n"
    "</if>\r\n"
    "<if id=\"atom(ExpandoTextExpanded)\" selected=\"false\">\r\n"
    "<Element layoutpos=\"none\" enabled=\"false\"/>\r\n"
    "</if>\r\n"
    "<if id=\"atom(ExpandoTextCollapsed)\" selected=\"true\">\r\n"
    "<Element layoutpos=\"none\" enabled=\"false\"/>\r\n"
    "</if>\r\n"
    "</if>\r\n"
    "<if class=\"ExpandoStatusText\">\r\n"
    "<Element font=\"gtf(CONTROLPANELSTYLE, 5, 0)\" foreground=\"gtc(CONTROLPANELSTYLE,6,0,3803)\" "
    "contentalign=\"wrapleft\" layoutpos=\"top\"/>\r\n"
    "</if>\r\n"
    "<if class=\"GroupHeader\">\r\n"
    "<if mousewithin=\"true\">\r\n"
    "<Element background=\"themeable(dtb(Explorer::ListView,1,2), threedlightshadow)\"/>\r\n"
    "</if>\r\n"
    "</if>\r\n"
    "<if class=\"ExpandButtonNormal\">\r\n"
    "<Button height=\"themeable(gtmet(TaskDialog, 13, 0, 2417), '21rp')\" "
    "width=\"themeable(gtmet(TaskDialog, 13, 0, 2416), '19rp')\" "
    "background=\"themeable(dtb(TaskDialog, 13, 1), dfc(3, 0x0001))\" "
    "margin=\"themeable(gtmar(TaskDialog, 20, 0, 3602), rect(0rp,0rp,10rp,0rp))\"/>\r\n"
    "<if keyfocused=\"true\">\r\n"
    "<Button contentalign=\"focusrect\"/>\r\n"
    "</if>\r\n"
    "<if selected=\"true\">\r\n"
    "<Button background=\"themeable(dtb(TaskDialog, 13, 4),dfc(3, 0x0000))\"/>\r\n"
    "</if>\r\n"
    "</if>\r\n"
    "<if class=\"ExpandButtonHover\">\r\n"
    "<Button height=\"themeable(gtmet(TaskDialog, 13, 0, 2417), '21rp')\" "
    "width=\"themeable(gtmet(TaskDialog, 13, 0, 2416), '19rp')\" "
    "background=\"themeable(dtb(TaskDialog, 13, 2), dfc(3, 0x0001 | 0x1000))\" "
    "margin=\"themeable(gtmar(TaskDialog, 20, 0, 3602), rect(0rp,0rp,10rp,0rp))\"/>\r\n"
    "<if keyfocused=\"true\">\r\n"
    "<Button contentalign=\"focusrect\"/>\r\n"
    "</if>\r\n"
    "<if selected=\"true\">\r\n"
    "<Button background=\"themeable(dtb(TaskDialog, 13, 5), dfc(3, 0x0000 | 0x1000))\"/>\r\n"
    "</if>\r\n"
    "</if>\r\n"
    "<if class=\"ExpandButtonPressed\">\r\n"
    "<Button height=\"themeable(gtmet(TaskDialog, 13, 0, 2417), '21rp')\" "
    "width=\"themeable(gtmet(TaskDialog, 13, 0, 2416), '19rp')\" "
    "background=\"themeable(dtb(TaskDialog, 13, 3), dfc(3, 0x0001 | 0x0200) )\" "
    "margin=\"themeable(gtmar(TaskDialog, 20, 0, 3602), rect(0rp,0rp,10rp,0rp))\"/>\r\n"
    "<if keyfocused=\"true\">\r\n"
    "<Button contentalign=\"focusrect\"/>\r\n"
    "</if>\r\n"
    "<if selected=\"true\">\r\n"
    "<Button background=\"themeable(dtb(TaskDialog, 13, 6), dfc(3, 0x0000| 0x0200))\"/>\r\n"
    "</if>\r\n"
    "</if>\r\n"
    "</style>\r\n"
    "</stylesheets>\r\n"
    "<Element resid=\"RedModule\" layoutpos=\"top\" class=\"hc_content_box\" "
    "layout=\"borderlayout()\" accessible=\"true\" accrole=\"pane\" accname=\"Important message\" "
    "padding=\"rect(0,0,0,0)\">\r\n"
    "<Element layoutpos=\"client\" id=\"atom(redNotificationBox)\" class=\"hc_content_box\" "
    "layout=\"borderlayout()\" padding=\"rect(0,0,0,0)\">\r\n"
    "<Element id=\"atom(redBanner)\" class=\"hc_red_content_banner_box\" layoutpos=\"left\"/>\r\n"
    "<Element layoutpos=\"client\" layout=\"borderlayout()\" "
    "padding=\"rect(12rp,14rp,14rp,7rp)\">\r\n"
    "<Element layoutpos=\"top\" layout=\"borderlayout()\">\r\n"
    "<Element layoutpos=\"bottom\" class=\"cp_content_v_spacer\"/>\r\n"
    "<Element layoutpos=\"right\" layout=\"flowlayout(0,2,1,3)\" sheet=\"cp_style\" "
    "contentalign=\"middleright\">\r\n"
    "<viewer>\r\n"
    "<NavigateButton id=\"atom(ActionButton)\" layout=\"borderlayout()\" layoutpos=\"right\">\r\n"
    "<CCPushButton id=\"atom(ButtonData)\" layoutpos=\"right\" active=\"mouse | keyboard\" "
    "accessible=\"true\" accrole=\"pushbutton\"/>\r\n"
    "</NavigateButton>\r\n"
    "</viewer>\r\n"
    "</Element>\r\n"
    "<Element layoutpos=\"left\" layout=\"borderlayout()\" sheet=\"cp_style\">\r\n"
    "<Element layoutpos=\"top\" layout=\"borderlayout()\">\r\n"
    "<Element layoutpos=\"top\" layout=\"flowlayout(1,0,0,0)\">\r\n"
    "<Element class=\"cp_content_title_text\" layoutpos=\"left\" id=\"atom(TitleData)\" "
    "accessible=\"true\" accrole=\"text\" padding=\"rect(0,0,5rp,0)\"/>\r\n"
    "<Element class=\"cp_content_title_text\" layoutpos=\"right\" id=\"atom(NotificationType)\" "
    "accessible=\"true\" accrole=\"text\"/>\r\n"
    "</Element>\r\n"
    "<Element layoutpos=\"top\" class=\"cp_content_v_spacer\"/>\r\n"
    "<Element layoutpos=\"top\" layout=\"flowlayout(0,0,0,0)\">\r\n"
    "<Element id=\"atom(DetailIcon)\" layoutpos=\"left\" accessible=\"true\" accrole=\"graphic\" "
    "margin=\"rect(0rp,0rp,5rp,0rp)\"/>\r\n"
    "<Element class=\"cp_content_text\" layoutpos=\"right\" id=\"atom(DetailData)\" "
    "contentalign=\"wrapleft\" accessible=\"true\" accrole=\"text\"/>\r\n"
    "</Element>\r\n"
    "</Element>\r\n"
    "</Element>\r\n"
    "</Element>\r\n"
    "<Element layoutpos=\"top\" layout=\"tablelayout(0,0,0,0,-60,1,0,-40)\" sheet=\"cp_style\">\r\n"
    "<NavigateButton layout=\"borderlayout()\">\r\n"
    "<Button class=\"cp_content_link\" id=\"atom(TurnOffWarning)\" layoutpos=\"left\" "
    "content=\"resstr(501)\" accessible=\"true\" accrole=\"link\"/>\r\n"
    "</NavigateButton>\r\n"
    "<Element layout=\"verticalflowlayout(1,1,1,2)\" layoutpos=\"right\">\r\n"
    "<NavigateButton layout=\"borderlayout()\">\r\n"
    "<Button class=\"cp_content_link\" id=\"atom(SecondaryLink)\" contentalign=\"wrapright\" "
    "accessible=\"true\" accrole=\"link\"/>\r\n"
    "</NavigateButton>\r\n"
    "<NavigateButton layout=\"borderlayout()\" layoutpos=\"right\">\r\n"
    "<Button class=\"cp_content_link\" id=\"atom(HelpNotification)\" contentalign=\"wrapright\" "
    "accessible=\"true\" accrole=\"link\"/>\r\n"
    "</NavigateButton>\r\n"
    "</Element>\r\n"
    "</Element>\r\n"
    "</Element>\r\n"
    "</Element>\r\n"
    "<Element layoutpos=\"bottom\" class=\"cp_content_v_spacer\"/>\r\n"
    "</Element>\r\n"
    "<Element resid=\"YellowModule\" layoutpos=\"top\" class=\"hc_content_box\" "
    "layout=\"borderlayout()\" accessible=\"true\" accrole=\"pane\" accname=\"Message\" "
    "padding=\"rect(0,0,0,0)\">\r\n"
    "<Element layoutpos=\"client\" id=\"atom(yellowNotificationBox)\" class=\"hc_content_box\" "
    "layout=\"borderlayout()\" padding=\"rect(0,0,0,0)\">\r\n"
    "<Element id=\"atom(yellowBanner)\" class=\"hc_red_content_banner_box\" "
    "layoutpos=\"left\"/>\r\n"
    "<Element layoutpos=\"client\" layout=\"borderlayout()\" "
    "padding=\"rect(12rp,14rp,14rp,7rp)\">\r\n"
    "<Element layoutpos=\"top\" layout=\"borderlayout()\">\r\n"
    "<Element layoutpos=\"bottom\" class=\"cp_content_v_spacer\"/>\r\n"
    "<Element layoutpos=\"right\" layout=\"flowlayout(0,2,1,3)\" sheet=\"cp_style\" "
    "contentalign=\"middleright\">\r\n"
    "<viewer>\r\n"
    "<NavigateButton id=\"atom(ActionButton)\" layout=\"borderlayout()\" layoutpos=\"right\">\r\n"
    "<CCPushButton id=\"atom(ButtonData)\" layoutpos=\"right\" active=\"mouse | keyboard\" "
    "accessible=\"true\" accrole=\"pushbutton\"/>\r\n"
    "</NavigateButton>\r\n"
    "</viewer>\r\n"
    "</Element>\r\n"
    "<Element layoutpos=\"left\" layout=\"borderlayout()\" sheet=\"cp_style\">\r\n"
    "<Element layoutpos=\"top\" layout=\"borderlayout()\">\r\n"
    "<Element class=\"cp_content_title_text\" layoutpos=\"top\" id=\"atom(TitleData)\" "
    "accessible=\"true\" accrole=\"text\"/>\r\n"
    "<Element layoutpos=\"top\" class=\"cp_content_v_spacer\"/>\r\n"
    "<Element layoutpos=\"top\" layout=\"flowlayout(0,0,0,0)\">\r\n"
    "<Element id=\"atom(DetailIcon)\" layoutpos=\"left\" accessible=\"true\" accrole=\"graphic\" "
    "margin=\"rect(0rp,0rp,5rp,0rp)\"/>\r\n"
    "<Element class=\"cp_content_text\" layoutpos=\"right\" id=\"atom(DetailData)\" "
    "contentalign=\"wrapleft\" accessible=\"true\" accrole=\"text\"/>\r\n"
    "</Element>\r\n"
    "</Element>\r\n"
    "</Element>\r\n"
    "</Element>\r\n"
    "<Element layoutpos=\"top\" layout=\"tablelayout(0,0,0,0,-60,1,0,-40)\" sheet=\"cp_style\">\r\n"
    "<NavigateButton layout=\"borderlayout()\">\r\n"
    "<Button class=\"cp_content_link\" id=\"atom(TurnOffWarning)\" layoutpos=\"left\" "
    "content=\"resstr(501)\" accessible=\"true\" accrole=\"link\"/>\r\n"
    "</NavigateButton>\r\n"
    "<Element layout=\"verticalflowlayout(1,1,1,2)\">\r\n"
    "<NavigateButton layout=\"borderlayout()\" layoutpos=\"right\">\r\n"
    "<Button class=\"cp_content_link\" id=\"atom(SecondaryLink)\" contentalign=\"wrapright\" "
    "accessible=\"true\" accrole=\"link\"/>\r\n"
    "</NavigateButton>\r\n"
    "<NavigateButton layout=\"borderlayout()\" layoutpos=\"right\">\r\n"
    "<Button class=\"cp_content_link\" id=\"atom(HelpNotification)\" contentalign=\"wrapright\" "
    "accessible=\"true\" accrole=\"link\"/>\r\n"
    "</NavigateButton>\r\n"
    "</Element>\r\n"
    "</Element>\r\n"
    "</Element>\r\n"
    "</Element>\r\n"
    "<Element layoutpos=\"bottom\" class=\"cp_content_v_spacer\"/>\r\n"
    "</Element>\r\n"
    "<Element resid=\"CheckModule\" layoutpos=\"top\" layout=\"borderlayout()\" "
    "accessible=\"true\" accrole=\"pane\" accname=\"Check\" sheet=\"cp_style\" "
    "padding=\"rect(0,0,0,20rp)\">\r\n"
    "<Element layoutpos=\"top\" layout=\"tablelayout(0,0,3,0,-70)\">\r\n"
    "<Element layoutpos=\"top\" layout=\"flowlayout(0,0,3,0)\" margin=\"rect(0,7rp,0,0)\">\r\n"
    "<Element class=\"cp_content_text\" id=\"atom(CheckTitle)\" contentalign=\"wrapleft\" "
    "padding=\"rect(0,0,7rp,0)\" accessible=\"true\" accrole=\"text\"/>\r\n"
    "<Element class=\"cp_content_text\" id=\"atom(CheckStatus)\" contentalign=\"wrapright\" "
    "accessible=\"true\" accrole=\"text\"/>\r\n"
    "</Element>\r\n"
    "</Element>\r\n"
    "<Element layoutpos=\"top\" layout=\"borderlayout()\" padding=\"rect(20rp,7rp,0,0)\">\r\n"
    "<Element layoutpos=\"top\" layout=\"flowlayout(0,2,0,0)\" "
    "margin=\"rect(20rp,7rp,0rp,0rp)\">\r\n"
    "<Element id=\"atom(CheckIcon)\" layoutpos=\"left\" accessible=\"true\" accrole=\"graphic\" "
    "margin=\"rect(0rp,0rp,5rp,0rp)\"/>\r\n"
    "<Element class=\"cp_content_text\" id=\"atom(CheckDescription)\" layoutpos=\"left\" "
    "accessible=\"true\" accrole=\"text\"/>\r\n"
    "</Element>\r\n"
    "<Element layoutpos=\"top\" layout=\"flowlayout()\" margin=\"rect(20rp,7rp,0rp,0rp)\">\r\n"
    "<NavigateButton layout=\"flowlayout(0,2,0,2)\">\r\n"
    "<Element layoutPos=\"left\" id=\"atom(CheckLinkIcon1)\" "
    "content=\"icon(78,sysmetric(49),sysmetric(50),library(imageres.dll))\" "
    "contentalign=\"middleleft\" accessible=\"true\" accrole=\"graphic\" accname=\"resstr(6)\" "
    "margin=\"rect(0rp,0rp,5rp,0rp)\"/>\r\n"
    "<Button layoutPos=\"left\" class=\"cp_content_link\" id=\"atom(CheckLink1)\" "
    "layoutpos=\"right\" accessible=\"true\" accrole=\"link\"/>\r\n"
    "</NavigateButton>\r\n"
    "<NavigateButton layout=\"flowlayout(0,2,0,2)\">\r\n"
    "<Element class=\"cp_content_text\" padding=\"rect(5rp,0rp,5rp,0rp)\" layoutpos=\"left\" "
    "accessible=\"false\" content=\"resstr(539)\"/>\r\n"
    "<Element layoutPos=\"left\" id=\"atom(CheckLinkIcon2)\" "
    "content=\"icon(78,sysmetric(49),sysmetric(50),library(imageres.dll))\" "
    "contentalign=\"middleleft\" accessible=\"true\" accrole=\"graphic\" accname=\"resstr(6)\" "
    "margin=\"rect(0rp,0rp,5rp,0rp)\"/>\r\n"
    "<Button layoutPos=\"left\" class=\"cp_content_link\" id=\"atom(CheckLink2)\" "
    "layoutpos=\"top\" accessible=\"true\" accrole=\"link\"/>\r\n"
    "</NavigateButton>\r\n"
    "<NavigateButton layout=\"flowlayout(0,2,0,2)\">\r\n"
    "<Element class=\"cp_content_text\" padding=\"rect(5rp,0rp,5rp,0rp)\" layoutpos=\"left\" "
    "accessible=\"false\" content=\"resstr(539)\"/>\r\n"
    "<Element layoutPos=\"left\" id=\"atom(CheckLinkIcon3)\" "
    "content=\"icon(78,sysmetric(49),sysmetric(50),library(imageres.dll))\" "
    "contentalign=\"middleleft\" accessible=\"true\" accrole=\"graphic\" accname=\"resstr(6)\" "
    "margin=\"rect(0rp,0rp,5rp,0rp)\"/>\r\n"
    "<Button layoutPos=\"left\" class=\"cp_content_link\" id=\"atom(CheckLink3)\" "
    "layoutpos=\"top\" accessible=\"true\" accrole=\"link\"/>\r\n"
    "</NavigateButton>\r\n"
    "<NavigateButton layout=\"flowlayout(0,2,0,2)\">\r\n"
    "<Element class=\"cp_content_text\" padding=\"rect(5rp,0rp,5rp,0rp)\" layoutpos=\"left\" "
    "accessible=\"false\" content=\"resstr(539)\"/>\r\n"
    "<Element layoutPos=\"left\" id=\"atom(CheckLinkIcon4)\" "
    "content=\"icon(78,sysmetric(49),sysmetric(50),library(imageres.dll))\" "
    "contentalign=\"middleleft\" accessible=\"true\" accrole=\"graphic\" accname=\"resstr(6)\" "
    "margin=\"rect(0rp,0rp,5rp,0rp)\"/>\r\n"
    "<Button layoutPos=\"left\" class=\"cp_content_link\" id=\"atom(CheckLink4)\" "
    "layoutpos=\"top\" accessible=\"true\" accrole=\"link\"/>\r\n"
    "</NavigateButton>\r\n"
    "</Element>\r\n"
    "<NavigateButton layout=\"borderlayout()\" layoutpos=\"top\" "
    "margin=\"rect(12rp,7rp,0rp,0rp)\">\r\n"
    "<Button class=\"cp_content_link\" id=\"atom(CheckHelp)\" layoutpos=\"left\" "
    "accessible=\"true\" accrole=\"link\"/>\r\n"
    "</NavigateButton>\r\n"
    "</Element>\r\n"
    "</Element>\r\n"
    "<HealthCenterCPLPage resid=\"main\" id=\"atom(Hub)\" layout=\"borderlayout()\">\r\n"
    "<Element sheet=\"cp_style\" class=\"cp_topbox\" layout=\"borderlayout()\" "
    "layoutpos=\"client\">\r\n"
    "<ScrollViewer xscrollable=\"false\" layoutpos=\"client\" sheet=\"common\">\r\n"
    "<Element layout=\"borderlayout()\" sheet=\"cp_style\" class=\"cp_hub_frame\" width=\"652rp\" "
    "padding=\"rect(0,0,0,0)\">\r\n"
    "<Element layoutpos=\"top\" layout=\"borderlayout()\">\r\n"
    "<Viewer layoutpos=\"right\">\r\n"
    "<Button class=\"cp_help_glyph\" id=\"atom(helpHub)\" accessible=\"true\" accrole=\"graphic\" "
    "accname=\"resstr(7)\"/>\r\n"
    "</Viewer>\r\n"
    "</Element>\r\n"
    "<FocusIndicator id=\"atom(FocusIndicator)\" firsttabtarget=\"atom(startLinks)\"/>\r\n"
    "<Element id=\"atom(startLinks)\" class=\"cp_cotent_pane\" layoutpos=\"left\" "
    "layout=\"borderlayout()\" padding=\"rect(26rp,0,26rp,20rp)\" accessible=\"true\" "
    "accname=\"Action Center panel\" accrole=\"pane\">\r\n"
    "<Element layoutpos=\"top\" layout=\"flowlayout()\">\r\n"
    "<Element class=\"cp_content_instruction\" accessible=\"true\" accrole=\"text\" "
    "content=\"resstr(4)\"/>\r\n"
    "</Element>\r\n"
    "<Element layoutpos=\"top\" class=\"cp_content_v_spacer\"/>\r\n"
    "<Element id=\"atom(NotInitialized)\" layoutpos=\"top\" layout=\"flowlayout()\">\r\n"
    "<Element class=\"cp_content_text\" content=\"resstr(500)\"/>\r\n"
    "</Element>\r\n"
    "<Element id=\"atom(NoActions)\" layoutpos=\"top\" layout=\"flowlayout()\">\r\n"
    "<Element class=\"cp_content_text\" content=\"resstr(502)\"/>\r\n"
    "</Element>\r\n"
    "<Element id=\"atom(AtRisk)\" layoutpos=\"top\" layout=\"flowlayout()\">\r\n"
    "<Element class=\"cp_content_text\" content=\"resstr(503)\"/>\r\n"
    "</Element>\r\n"
    "<Element layoutpos=\"top\" class=\"cp_content_v_spacer\"/>\r\n"
    "<Element layoutpos=\"top\" class=\"cp_content_v_spacer\"/>\r\n"
    "<Element layoutpos=\"top\" class=\"cp_content_v_spacer\"/>\r\n"
    "<Element layoutpos=\"top\" contentalign=\"middlecenter\" layout=\"borderlayout()\" "
    "accessible=\"true\" accrole=\"pane\" accname=\"Security section\">\r\n"
    "<Element layoutpos=\"top\" class=\"cp_content_divider_line\" width=\"700rp\"/>\r\n"
    "<WHCExpando id=\"atom(SecurityGroupExpando)\" sheet=\"healthcenter_style\" "
    "layout=\"borderlayout()\" layoutpos=\"top\">\r\n"
    "<Element id=\"atom(HeaderButton)\" class=\"GroupHeader\" layout=\"borderlayout()\" "
    "layoutpos=\"top\" padding=\"rect(0,7rp,0,7rp)\">\r\n"
    "<Accessiblebutton id=\"atom(SecurityGroupHeading)\" layout=\"borderlayout()\" "
    "layoutpos=\"top\" background=\"argb(0,0,0,0)\" accessible=\"true\" accname=\"resstr(564)\" "
    "accrole=\"pushbutton\">\r\n"
    "<Element layout=\"flowlayout(0,2,0,2)\" layoutpos=\"left\" "
    "padding=\"rect(10rp,0rp,0rp,0rp)\">\r\n"
    "<Element class=\"ExpandoButtonText\" content=\"resstr(509)\" shortcut=\"auto\"/>\r\n"
    "</Element>\r\n"
    "<Accessiblebutton id=\"atom(arrow)\" layoutpos=\"right\" layout=\"flowlayout()\" "
    "padding=\"rect(12rp,0,12rp,0)\" accessible=\"true\" accrole=\"pushbutton\" "
    "accname=\"resstr(511)\" accdesc=\"resstr(512)\">\r\n"
    "<Button id=\"atom(ExpandoButtonImage)\" class=\"ExpandButtonNormal\" layoutpos=\"top\" "
    "active=\"inactive\"/>\r\n"
    "</Accessiblebutton>\r\n"
    "</Accessiblebutton>\r\n"
    "</Element>\r\n"
    "<WHCRepeater id=\"atom(RedSecurityList)\" expand=\"RedModule\" layout=\"borderlayout()\" "
    "layoutpos=\"top\">\r\n"
    "<bind connect=\"ButtonData\" property=\"ButtonData\"/>\r\n"
    "<bind connect=\"TitleData\" property=\"TitleData\"/>\r\n"
    "<bind connect=\"NotificationType\" property=\"NotificationType\"/>\r\n"
    "<bind connect=\"DetailData\" property=\"DetailData\"/>\r\n"
    "<bind connect=\"SecondaryLink\" property=\"SecondaryLink\"/>\r\n"
    "<bind connect=\"DetailIcon\" property=\"DetailIcon\"/>\r\n"
    "<bind connect=\"HelpNotification\" property=\"HelpNotification\"/>\r\n"
    "<bind connect=\"TurnOffWarning\" property=\"TurnOffWarning\"/>\r\n"
    "</WHCRepeater>\r\n"
    "<Element id=\"atom(SecurityYellowExpanded)\" layoutpos=\"top\" layout=\"borderlayout()\">\r\n"
    "<WHCRepeater id=\"atom(YellowSecurityList)\" expand=\"YellowModule\" "
    "layout=\"borderlayout()\" layoutpos=\"top\">\r\n"
    "<bind connect=\"ButtonData\" property=\"ButtonData\"/>\r\n"
    "<bind connect=\"TitleData\" property=\"TitleData\"/>\r\n"
    "<bind connect=\"DetailData\" property=\"DetailData\"/>\r\n"
    "<bind connect=\"SecondaryLink\" property=\"SecondaryLink\"/>\r\n"
    "<bind connect=\"DetailIcon\" property=\"DetailIcon\"/>\r\n"
    "<bind connect=\"HelpNotification\" property=\"HelpNotification\"/>\r\n"
    "<bind connect=\"TurnOffWarning\" property=\"TurnOffWarning\"/>\r\n"
    "</WHCRepeater>\r\n"
    "</Element>\r\n"
    "<Element id=\"atom(SecurityOverflow)\" layoutpos=\"top\" layout=\"borderlayout()\" "
    "padding=\"rect(0,0,0,0)\" accessible=\"true\" accname=\"Overflow Notifications\" "
    "accrole=\"pane\">\r\n"
    "<Element id=\"atom(SecurityOverflowBox)\" class=\"hc_content_box\" layoutpos=\"top\" "
    "padding=\"rect(0,0,0,0)\" layout=\"borderlayout()\">\r\n"
    "<Element id=\"atom(SecurityOverflowBanner)\" class=\"hc_yellow_content_banner_box\" "
    "layoutpos=\"left\"/>\r\n"
    "<Element layoutpos=\"client\" layout=\"borderlayout()\" "
    "padding=\"rect(12rp,14rp,12rp,14rp)\">\r\n"
    "<Element layoutpos=\"right\" layout=\"borderlayout()\" sheet=\"cp_style\">\r\n"
    "<Element layoutpos=\"top\" layout=\"flowlayout(0,2,1,2)\">\r\n"
    "<viewer>\r\n"
    "<NavigateButton layout=\"borderlayout()\" layoutpos=\"left\">\r\n"
    "<CCPushButton id=\"atom(SecurityExpandOverflow)\" content=\"resstr(513)\" layoutpos=\"right\" "
    "active=\"mouse | keyboard\"/>\r\n"
    "</NavigateButton>\r\n"
    "</viewer>\r\n"
    "</Element>\r\n"
    "</Element>\r\n"
    "<Element layoutpos=\"left\" layout=\"borderlayout()\" sheet=\"cp_style\">\r\n"
    "<Element class=\"cp_content_text\" layoutpos=\"top\" id=\"atom(SecurityOverflowText)\"/>\r\n"
    "</Element>\r\n"
    "</Element>\r\n"
    "</Element>\r\n"
    "<Element layoutpos=\"bottom\" class=\"cp_content_v_spacer\"/>\r\n"
    "</Element>\r\n"
    "<Element id=\"atom(clipper)\" sheet=\"cp_style\" class=\"cp_content_pane\" "
    "layoutpos=\"bottom\" layout=\"borderlayout()\" padding=\"rect(12rp,10rp,0,7rp)\" "
    "animation=\"rectangleV | s | fast\">\r\n"
    "<WHCRepeater id=\"atom(SecurityCheckModule)\" expand=\"CheckModule\" "
    "layout=\"borderlayout()\" layoutpos=\"top\">\r\n"
    "<bind connect=\"CheckTitle\" property=\"CheckTitle\"/>\r\n"
    "<bind connect=\"CheckStatus\" property=\"CheckStatus\"/>\r\n"
    "<bind connect=\"CheckDescription\" property=\"CheckDescription\"/>\r\n"
    "<bind connect=\"CheckLink1\" property=\"CheckLink1\"/>\r\n"
    "<bind connect=\"CheckLinkIcon1\" property=\"CheckLinkIcon1\"/>\r\n"
    "<bind connect=\"CheckLink2\" property=\"CheckLink2\"/>\r\n"
    "<bind connect=\"CheckLinkIcon2\" property=\"CheckLinkIcon2\"/>\r\n"
    "<bind connect=\"CheckLink3\" property=\"CheckLink3\"/>\r\n"
    "<bind connect=\"CheckLinkIcon3\" property=\"CheckLinkIcon3\"/>\r\n"
    "<bind connect=\"CheckLink4\" property=\"CheckLink4\"/>\r\n"
    "<bind connect=\"CheckLinkIcon4\" property=\"CheckLinkIcon4\"/>\r\n"
    "<bind connect=\"CheckIcon\" property=\"CheckIcon\"/>\r\n"
    "<bind connect=\"CheckHelp\" property=\"CheckHelp\"/>\r\n"
    "</WHCRepeater>\r\n"
    "<CCSysLink id=\"atom(securityHelpLink)\" class=\"cp_content_text\" layoutpos=\"top\" "
    "content=\"resstr(37)\" accessible=\"true\" accname=\"resstr(555)\" accrole=\"link\" "
    "margin=\"rect(0,7rp,0,7rp)\"/>\r\n"
    "</Element>\r\n"
    "</WHCExpando>\r\n"
    "<Element id=\"atom(SecurityBottomLine)\" layoutpos=\"top\" class=\"cp_content_divider_line\" "
    "width=\"700rp\" animation=\"position | s | fast\"/>\r\n"
    "</Element>\r\n"
    "<Element id=\"atom(SectionBelow)\" layoutpos=\"top\" "
    "background=\"themeable(dtb(CONTROLPANEL,2,0),window)\" contentalign=\"middlecenter\" "
    "layout=\"borderlayout()\" accessible=\"true\" accrole=\"pane\" accname=\"Maintenance "
    "section\" animation=\"position | s | fast\">\r\n"
    "<WHCExpando id=\"atom(MaintenanceGroupExpando)\" sheet=\"healthcenter_style\" "
    "layout=\"borderlayout()\" layoutpos=\"top\">\r\n"
    "<Element id=\"atom(HeaderButton)\" class=\"GroupHeader\" layout=\"borderlayout()\" "
    "layoutpos=\"top\" padding=\"rect(0,7rp,0,7rp)\">\r\n"
    "<Accessiblebutton id=\"atom(MaintenanceGroupHeading)\" layout=\"borderlayout()\" "
    "layoutpos=\"top\" background=\"argb(0,0,0,0)\" accessible=\"true\" accname=\"resstr(565)\" "
    "accrole=\"pushbutton\">\r\n"
    "<Element layout=\"flowlayout(0,2,0,2)\" layoutpos=\"left\" "
    "padding=\"rect(10rp,0rp,0,0rp)\">\r\n"
    "<Element class=\"ExpandoButtonText\" content=\"resstr(504)\" shortcut=\"auto\"/>\r\n"
    "</Element>\r\n"
    "<Accessiblebutton id=\"atom(arrow)\" layoutpos=\"right\" layout=\"flowlayout()\" "
    "padding=\"rect(12rp,0,12rp,0)\" accessible=\"true\" accrole=\"pushbutton\" "
    "accname=\"resstr(506)\" accdesc=\"resstr(507)\">\r\n"
    "<Button id=\"atom(ExpandoButtonImage)\" class=\"ExpandButtonNormal\" layoutpos=\"top\" "
    "active=\"inactive\"/>\r\n"
    "</Accessiblebutton>\r\n"
    "</Accessiblebutton>\r\n"
    "</Element>\r\n"
    "<WHCRepeater id=\"atom(RedMaintenanceList)\" expand=\"RedModule\" layout=\"borderlayout()\" "
    "layoutpos=\"top\">\r\n"
    "<bind connect=\"ButtonData\" property=\"ButtonData\"/>\r\n"
    "<bind connect=\"TitleData\" property=\"TitleData\"/>\r\n"
    "<bind connect=\"NotificationType\" property=\"NotificationType\"/>\r\n"
    "<bind connect=\"DetailData\" property=\"DetailData\"/>\r\n"
    "<bind connect=\"SecondaryLink\" property=\"SecondaryLink\"/>\r\n"
    "<bind connect=\"DetailIcon\" property=\"DetailIcon\"/>\r\n"
    "<bind connect=\"HelpNotification\" property=\"HelpNotification\"/>\r\n"
    "<bind connect=\"TurnOffWarning\" property=\"TurnOffWarning\"/>\r\n"
    "</WHCRepeater>\r\n"
    "<Element id=\"atom(MaintenanceYellowExpanded)\" layoutpos=\"top\" "
    "layout=\"borderlayout()\">\r\n"
    "<WHCRepeater id=\"atom(YellowMaintenanceList)\" expand=\"YellowModule\" "
    "layout=\"borderlayout()\" layoutpos=\"top\">\r\n"
    "<bind connect=\"ButtonData\" property=\"ButtonData\"/>\r\n"
    "<bind connect=\"TitleData\" property=\"TitleData\"/>\r\n"
    "<bind connect=\"DetailData\" property=\"DetailData\"/>\r\n"
    "<bind connect=\"SecondaryLink\" property=\"SecondaryLink\"/>\r\n"
    "<bind connect=\"DetailIcon\" property=\"DetailIcon\"/>\r\n"
    "<bind connect=\"HelpNotification\" property=\"HelpNotification\"/>\r\n"
    "<bind connect=\"TurnOffWarning\" property=\"TurnOffWarning\"/>\r\n"
    "</WHCRepeater>\r\n"
    "</Element>\r\n"
    "<Element id=\"atom(MaintenanceOverflow)\" layoutpos=\"top\" layout=\"borderlayout()\" "
    "padding=\"rect(0,0,0,0)\" accessible=\"true\" accname=\"Overflow Notifications\" "
    "accrole=\"pane\">\r\n"
    "<Element id=\"atom(MaintenanceOverflowBox)\" class=\"hc_content_box\" layoutpos=\"top\" "
    "padding=\"rect(0,0,0,0)\" layout=\"borderlayout()\">\r\n"
    "<Element id=\"atom(MaintenanceOverflowBanner)\" class=\"hc_yellow_content_banner_box\" "
    "layoutpos=\"left\"/>\r\n"
    "<Element layoutpos=\"client\" layout=\"borderlayout()\" "
    "padding=\"rect(12rp,14rp,12rp,14rp)\">\r\n"
    "<Element layoutpos=\"right\" layout=\"borderlayout()\" sheet=\"cp_style\">\r\n"
    "<Element layoutpos=\"top\" layout=\"flowlayout(0,2,1,2)\">\r\n"
    "<viewer>\r\n"
    "<NavigateButton layout=\"borderlayout()\" layoutpos=\"left\">\r\n"
    "<CCPushButton id=\"atom(MaintenanceExpandOverflow)\" content=\"resstr(508)\" "
    "layoutpos=\"right\" active=\"mouse | keyboard\"/>\r\n"
    "</NavigateButton>\r\n"
    "</viewer>\r\n"
    "</Element>\r\n"
    "</Element>\r\n"
    "<Element layoutpos=\"left\" layout=\"borderlayout()\" sheet=\"cp_style\">\r\n"
    "<Element class=\"cp_content_text\" layoutpos=\"top\" "
    "id=\"atom(MaintenanceOverflowText)\"/>\r\n"
    "</Element>\r\n"
    "</Element>\r\n"
    "</Element>\r\n"
    "<Element layoutpos=\"bottom\" class=\"cp_content_v_spacer\"/>\r\n"
    "</Element>\r\n"
    "<Element id=\"atom(clipper)\" sheet=\"cp_style\" class=\"cp_content_pane\" "
    "layoutpos=\"bottom\" layout=\"borderlayout()\" padding=\"rect(12rp,10rp,0,7rp)\" "
    "animation=\"rectangleV | s | fast\">\r\n"
    "<WHCRepeater id=\"atom(MaintenanceCheckModule)\" expand=\"CheckModule\" "
    "layout=\"borderlayout()\" layoutpos=\"top\">\r\n"
    "<bind connect=\"CheckTitle\" property=\"CheckTitle\"/>\r\n"
    "<bind connect=\"CheckStatus\" property=\"CheckStatus\"/>\r\n"
    "<bind connect=\"CheckDescription\" property=\"CheckDescription\"/>\r\n"
    "<bind connect=\"CheckLink1\" property=\"CheckLink1\"/>\r\n"
    "<bind connect=\"CheckLinkIcon1\" property=\"CheckLinkIcon1\"/>\r\n"
    "<bind connect=\"CheckLink2\" property=\"CheckLink2\"/>\r\n"
    "<bind connect=\"CheckLinkIcon2\" property=\"CheckLinkIcon2\"/>\r\n"
    "<bind connect=\"CheckLink3\" property=\"CheckLink3\"/>\r\n"
    "<bind connect=\"CheckLinkIcon3\" property=\"CheckLinkIcon3\"/>\r\n"
    "<bind connect=\"CheckLink4\" property=\"CheckLink4\"/>\r\n"
    "<bind connect=\"CheckLinkIcon4\" property=\"CheckLinkIcon4\"/>\r\n"
    "<bind connect=\"CheckIcon\" property=\"CheckIcon\"/>\r\n"
    "<bind connect=\"CheckHelp\" property=\"CheckHelp\"/>\r\n"
    "</WHCRepeater>\r\n"
    "</Element>\r\n"
    "</WHCExpando>\r\n"
    "<Element id=\"atom(MaintenanceBottomLine)\" layoutpos=\"top\" "
    "class=\"cp_content_divider_line\" width=\"700rp\" animation=\"position | s | fast\"/>\r\n"
    "</Element>\r\n"
    "<Element id=\"atom(HavingAProblem)\" background=\"themeable(dtb(CONTROLPANEL,2,0),window)\" "
    "layoutpos=\"top\" layout=\"borderlayout()\" accessible=\"true\" accrole=\"pane\" "
    "accname=\"Solution box\" animation=\"position | s | fast\">\r\n"
    "<Element layoutpos=\"top\" class=\"cp_content_v_spacer\"/>\r\n"
    "<Element layoutpos=\"top\" class=\"cp_content_v_spacer\"/>\r\n"
    "<Element layoutpos=\"top\" class=\"cp_content_v_spacer\"/>\r\n"
    "<Element id=\"atom(SolutonBoxHeading)\" class=\"cp_content_text\" layoutpos=\"top\" "
    "content=\"If the problem isn't listed, try one of these:\"/>\r\n"
    "<Element id=\"atom(WhStaticPatched)\" layoutpos=\"none\" width=\"0\" height=\"0\"/>\r\n"
    "<Element layout=\"gridlayout(1,2)\" layoutpos=\"top\" padding=\"rect(0,21rp,0,0)\" "
    "background=\"themeable(dtb(CONTROLPANEL,2,0),window)\">\r\n"
    "<Element layout=\"flowlayout(0,0,0,0)\" padding=\"rect(12rp,0,12rp,0)\">\r\n"
    "<NavigateButton layout=\"borderlayout()\" layoutpos=\"left\" "
    "shellexecute=\"%SystemRoot%\\\\explorer.exe\" "
    "shellexecuteparams=\"shell:::{C58C4893-3BE0-4B45-ABB5-A63E4B8C8651}\">\r\n"
    "<Button class=\"cp_content_link\" id=\"atom(RunTroubleshooting)\" layoutpos=\"left\" "
    "content=\"icon(1021, 48rp, 48rp, library(imageres.dll))\" accessible=\"true\" "
    "accname=\"Troubleshooting\" accrole=\"pushbutton\"/>\r\n"
    "</NavigateButton>\r\n"
    "<Element layout=\"borderlayout()\" layoutpos=\"right\" padding=\"rect(12rp,7rp,0,0)\">\r\n"
    "<NavigateButton layout=\"borderlayout()\" layoutpos=\"top\" "
    "shellexecute=\"%SystemRoot%\\\\explorer.exe\" "
    "shellexecuteparams=\"shell:::{C58C4893-3BE0-4B45-ABB5-A63E4B8C8651}\">\r\n"
    "<Button class=\"cp_content_link\" id=\"atom(RunTroubleshooting)\" layoutpos=\"left\" "
    "content=\"Troubleshooting\" shortcut=\"auto\" accessible=\"true\" accrole=\"link\"/>\r\n"
    "</NavigateButton>\r\n"
    "<Element class=\"cp_content_text\" layoutpos=\"top\" content=\"Find and fix problems with "
    "your computer.\" padding=\"rect(0,5rp,0,0)\"/>\r\n"
    "</Element>\r\n"
    "</Element>\r\n"
    "<Element id=\"atom(SolutonBoxRecovery)\" layout=\"flowlayout(0,0,0,0)\" "
    "padding=\"rect(12rp,0,12rp,0)\">\r\n"
    "<NavigateButton layout=\"borderlayout()\" layoutpos=\"left\" "
    "shellexecute=\"%SystemRoot%\\\\System32\\\\control.exe\" shellexecuteparams=\"/name "
    "Microsoft.Recovery\">\r\n"
    "<Button class=\"cp_content_link\" id=\"atom(RestoreYourPC)\" layoutpos=\"left\" "
    "content=\"icon(1022, 48rp, 48rp, library(imageres.dll))\" accessible=\"true\" "
    "accname=\"Recovery\" accrole=\"pushbutton\"/>\r\n"
    "</NavigateButton>\r\n"
    "<Element layout=\"borderlayout()\" layoutpos=\"right\" padding=\"rect(12rp,7rp,25rp,0)\">\r\n"
    "<NavigateButton layout=\"borderlayout()\" layoutpos=\"top\" "
    "shellexecute=\"%SystemRoot%\\\\System32\\\\control.exe\" shellexecuteparams=\"/name "
    "Microsoft.Recovery\">\r\n"
    "<Button class=\"cp_content_link\" id=\"atom(RestoreYourPC)\" layoutpos=\"left\" "
    "content=\"Recovery\" shortcut=\"auto\" accessible=\"true\" accrole=\"link\"/>\r\n"
    "</NavigateButton>\r\n"
    "<Element class=\"cp_content_text\" layoutpos=\"top\" content=\"Refresh your PC without "
    "affecting your files, or reset it and start over.\" padding=\"rect(0,5rp,0,0)\"/>\r\n"
    "</Element>\r\n"
    "</Element>\r\n"
    "</Element>\r\n"
    "</Element>\r\n"
    "\r\n"
    "</Element>\r\n"
    "</Element>\r\n"
    "</ScrollViewer>\r\n"
    "</Element>\r\n"
    "</HealthCenterCPLPage>\r\n"
    "</duixml>\r\n";

static const char g_solutionBlock[] =
    "<Element id=\"atom(HavingAProblem)\" background=\"themeable(dtb(CONTROLPANEL,2,0),window)\" "
    "layoutpos=\"top\" layout=\"borderlayout()\" accessible=\"true\" accrole=\"pane\" "
    "accname=\"Solution box\" animation=\"position | s | fast\">\r\n"
    "<Element layoutpos=\"top\" class=\"cp_content_v_spacer\"/>\r\n"
    "<Element layoutpos=\"top\" class=\"cp_content_v_spacer\"/>\r\n"
    "<Element layoutpos=\"top\" class=\"cp_content_v_spacer\"/>\r\n"
    "<Element id=\"atom(SolutonBoxHeading)\" class=\"cp_content_text\" layoutpos=\"top\" "
    "content=\"@@WH_HEADING@@\"/>\r\n"
    "<Element id=\"atom(WhStaticPatched)\" layoutpos=\"none\" width=\"0\" height=\"0\"/>\r\n"
    "<Element layout=\"gridlayout(1,2)\" layoutpos=\"top\" padding=\"rect(0,21rp,0,0)\" "
    "background=\"themeable(dtb(CONTROLPANEL,2,0),window)\">\r\n"
    "<Element layout=\"flowlayout(0,0,0,0)\" padding=\"rect(12rp,0,12rp,0)\">\r\n"
    "<NavigateButton layout=\"borderlayout()\" layoutpos=\"left\" "
    "shellexecute=\"%SystemRoot%\\\\explorer.exe\" "
    "shellexecuteparams=\"shell:::{C58C4893-3BE0-4B45-ABB5-A63E4B8C8651}\">\r\n"
    "<Button class=\"cp_content_link\" id=\"atom(RunTroubleshooting)\" layoutpos=\"left\" "
    "content=\"icon(1021, 48rp, 48rp, library(imageres.dll))\" accessible=\"true\" "
    "accname=\"@@WH_TS_TITLE@@\" accrole=\"pushbutton\"/>\r\n"
    "</NavigateButton>\r\n"
    "<Element layout=\"borderlayout()\" layoutpos=\"right\" padding=\"rect(12rp,7rp,0,0)\">\r\n"
    "<NavigateButton layout=\"borderlayout()\" layoutpos=\"top\" "
    "shellexecute=\"%SystemRoot%\\\\explorer.exe\" "
    "shellexecuteparams=\"shell:::{C58C4893-3BE0-4B45-ABB5-A63E4B8C8651}\">\r\n"
    "<Button class=\"cp_content_link\" id=\"atom(RunTroubleshooting)\" layoutpos=\"left\" "
    "content=\"@@WH_TS_TITLE@@\" shortcut=\"auto\" accessible=\"true\" accrole=\"link\"/>\r\n"
    "</NavigateButton>\r\n"
    "<Element class=\"cp_content_text\" layoutpos=\"top\" content=\"@@WH_TS_DESC@@\" "
    "padding=\"rect(0,5rp,0,0)\"/>\r\n"
    "</Element>\r\n"
    "</Element>\r\n"
    "<Element id=\"atom(SolutonBoxRecovery)\" layout=\"flowlayout(0,0,0,0)\" "
    "padding=\"rect(12rp,0,12rp,0)\">\r\n"
    "<NavigateButton layout=\"borderlayout()\" layoutpos=\"left\" "
    "shellexecute=\"%SystemRoot%\\\\System32\\\\control.exe\" shellexecuteparams=\"/name "
    "Microsoft.Recovery\">\r\n"
    "<Button class=\"cp_content_link\" id=\"atom(RestoreYourPC)\" layoutpos=\"left\" "
    "content=\"icon(1022, 48rp, 48rp, library(imageres.dll))\" accessible=\"true\" "
    "accname=\"@@WH_REC_TITLE@@\" accrole=\"pushbutton\"/>\r\n"
    "</NavigateButton>\r\n"
    "<Element layout=\"borderlayout()\" layoutpos=\"right\" padding=\"rect(12rp,7rp,25rp,0)\">\r\n"
    "<NavigateButton layout=\"borderlayout()\" layoutpos=\"top\" "
    "shellexecute=\"%SystemRoot%\\\\System32\\\\control.exe\" shellexecuteparams=\"/name "
    "Microsoft.Recovery\">\r\n"
    "<Button class=\"cp_content_link\" id=\"atom(RestoreYourPC)\" layoutpos=\"left\" "
    "content=\"@@WH_REC_TITLE@@\" shortcut=\"auto\" accessible=\"true\" accrole=\"link\"/>\r\n"
    "</NavigateButton>\r\n"
    "<Element class=\"cp_content_text\" layoutpos=\"top\" content=\"@@WH_REC_DESC@@\" "
    "padding=\"rect(0,5rp,0,0)\"/>\r\n"
    "</Element>\r\n"
    "</Element>\r\n"
    "</Element>\r\n"
    "</Element>\r\n";

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------
static std::wstring BytesToWide(const std::string &bytes) {
    std::wstring out;
    if (bytes.empty()) {
        return out;
    }
    int n = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, bytes.data(), (int)bytes.size(),
                                nullptr, 0);
    UINT cp = CP_UTF8;
    if (n <= 0) {
        cp = CP_ACP;
        n = MultiByteToWideChar(cp, 0, bytes.data(), (int)bytes.size(), nullptr, 0);
        if (n <= 0) {
            return out;
        }
    }
    out.resize((size_t)n);
    MultiByteToWideChar(cp, 0, bytes.data(), (int)bytes.size(), out.data(), n);
    return out;
}

static std::wstring XmlEscape(const wchar_t *s) {
    std::wstring out;
    if (!s) {
        return out;
    }
    for (const wchar_t *p = s; *p; ++p) {
        switch (*p) {
        case L'&':
            out += L"&amp;";
            break;
        case L'"':
            out += L"&quot;";
            break;
        case L'<':
            out += L"&lt;";
            break;
        case L'>':
            out += L"&gt;";
            break;
        // Strip control chars that could break DirectUI XML
        default:
            if (*p == L'\t' || *p == L'\n' || *p == L'\r' || *p >= 32) {
                out.push_back(*p);
            }
            break;
        }
    }
    return out;
}

static void ReplaceAll(std::wstring &s, const std::wstring &from, const std::wstring &to) {
    if (from.empty() || s.empty()) {
        return;
    }
    size_t pos = 0;
    while ((pos = s.find(from, pos)) != std::wstring::npos) {
        s.replace(pos, from.size(), to);
        pos += to.size();
        // safety: avoid infinite loop if to contains from
        if (to.find(from) != std::wstring::npos) {
            break;
        }
    }
}

// ---------------------------------------------------------------------------
// Embedded resources (lazy)
// ---------------------------------------------------------------------------
std::wstring g_embeddedUifileW;
std::wstring g_solutionTemplateW;
bool g_embeddedReady = false;
bool g_templateReady = false;

bool EnsureEmbeddedUifile() {
    if (g_embeddedReady) {
        return !g_embeddedUifileW.empty();
    }
    g_embeddedReady = true;
    std::string raw = g_uifile201;
    if (raw.empty()) {
        Wh_Log(L"Empty embedded UIFILE");
        return false;
    }
    g_embeddedUifileW = BytesToWide(raw);
    return !g_embeddedUifileW.empty();
}

bool EnsureSolutionTemplate() {
    if (g_templateReady) {
        return !g_solutionTemplateW.empty();
    }
    g_templateReady = true;
    std::string raw = g_solutionBlock;
    if (raw.empty()) {
        Wh_Log(L"Empty solution template");
        return false;
    }
    g_solutionTemplateW = BytesToWide(raw);
    return !g_solutionTemplateW.empty();
}

std::wstring BuildLocalizedSolutionBlock() {
    if (!EnsureSolutionTemplate()) {
        return {};
    }
    const LangPack *pack = GetLangPack();
    if (!pack || !pack->heading || !pack->tsTitle || !pack->tsDesc || !pack->recTitle ||
        !pack->recDesc) {
        Wh_Log(L"Invalid lang pack");
        return {};
    }

    std::wstring block = g_solutionTemplateW;
    ReplaceAll(block, L"@@WH_HEADING@@", XmlEscape(pack->heading));
    ReplaceAll(block, L"@@WH_TS_TITLE@@", XmlEscape(pack->tsTitle));
    ReplaceAll(block, L"@@WH_TS_DESC@@", XmlEscape(pack->tsDesc));
    ReplaceAll(block, L"@@WH_REC_TITLE@@", XmlEscape(pack->recTitle));
    ReplaceAll(block, L"@@WH_REC_DESC@@", XmlEscape(pack->recDesc));

    // Refuse to return a block that still has unresolved tokens
    if (block.find(L"@@WH_") != std::wstring::npos) {
        Wh_Log(L"Unresolved localization tokens - abort block");
        return {};
    }
    // Must keep native atoms
    if (block.find(L"atom(HavingAProblem)") == std::wstring::npos ||
        block.find(L"atom(RunTroubleshooting)") == std::wstring::npos ||
        block.find(L"atom(RestoreYourPC)") == std::wstring::npos) {
        Wh_Log(L"Solution block missing required native atoms - abort");
        return {};
    }
    return block;
}

// ---------------------------------------------------------------------------
// Hub detection / validation
// ---------------------------------------------------------------------------
bool LooksLikeActionCenterHub(const std::wstring &xml) {
    // Check reasonable bounds for full or partial DirectUI hub page XML
    if (xml.size() < 600 || xml.size() > 4 * 1024 * 1024) {
        return false;
    }
    // HavingAProblem is the target element we replace; it must be present
    if (xml.find(L"atom(HavingAProblem)") == std::wstring::npos) {
        return false;
    }
    // Check if this XML is part of the Action Center hub page or solution box
    bool hasPage = xml.find(L"HealthCenterCPLPage") != std::wstring::npos;
    bool hasSec = xml.find(L"atom(SecurityGroupExpando)") != std::wstring::npos;
    bool hasMain = xml.find(L"atom(MaintenanceGroupExpando)") != std::wstring::npos;
    bool hasPatched = xml.find(L"WhStaticPatched") != std::wstring::npos;
    bool hasRed = xml.find(L"resid=\"RedModule\"") != std::wstring::npos;
    bool hasYellow = xml.find(L"resid=\"YellowModule\"") != std::wstring::npos;
    bool hasTs = xml.find(L"atom(RunTroubleshooting)") != std::wstring::npos;

    if (!hasPage && !hasSec && !hasMain && !hasPatched && !hasRed && !hasYellow && !hasTs) {
        return false;
    }
    return true;
}

static bool IsSelfClosingTag(const std::wstring &s, size_t gtPos) {
    if (gtPos == std::wstring::npos || gtPos == 0 || gtPos > s.size())
        return false;
    // gtPos points at '>', check char(s) before it skipping whitespace
    size_t p = gtPos;
    if (p == 0)
        return false;
    --p; // char before '>'
    while (p > 0 && (s[p] == L' ' || s[p] == L'\t' || s[p] == L'\r' || s[p] == L'\n')) {
        if (p == 0)
            break;
        --p;
    }
    return s[p] == L'/';
}

bool ValidateHubXml(const std::wstring &xml, const std::wstring &originalInput = std::wstring()) {
    // 1. Check that our injected markers are present in the patched XML
    static const wchar_t *kPatchedRequired[] = {
        L"atom(HavingAProblem)",
        L"atom(RunTroubleshooting)",
        L"atom(RestoreYourPC)",
    };
    for (const wchar_t *m : kPatchedRequired) {
        if (xml.find(m) == std::wstring::npos) {
            Wh_Log(L"ValidateHubXml FAIL missing injected marker: %s", m);
            return false;
        }
    }

    // 2. Any structural section that was present in originalInput MUST STILL be present in xml
    static const wchar_t *kPreserved[] = {
        L"HealthCenterCPLPage",
        L"atom(SecurityGroupExpando)",
        L"atom(MaintenanceGroupExpando)",
        L"resid=\"RedModule\"",
        L"resid=\"YellowModule\"",
        L"resid=\"CheckModule\"",
        L"atom(RedSecurityList)",
        L"atom(YellowSecurityList)",
        L"atom(RedMaintenanceList)",
        L"atom(YellowMaintenanceList)",
        L"atom(SecurityCheckModule)",
        L"atom(MaintenanceCheckModule)",
        L"</duixml>",
    };
    for (const wchar_t *m : kPreserved) {
        if (!originalInput.empty() && originalInput.find(m) != std::wstring::npos &&
            xml.find(m) == std::wstring::npos) {
            Wh_Log(L"ValidateHubXml FAIL accidentally removed section: %s", m);
            return false;
        } else if (originalInput.empty() && xml.find(m) == std::wstring::npos) {
            // If called without originalInput (or empty), only require core structure to avoid rejecting valid collapsed states
            if (_wcsicmp(m, L"HealthCenterCPLPage") == 0 || _wcsicmp(m, L"</duixml>") == 0) {
                Wh_Log(L"ValidateHubXml FAIL missing core structure: %s", m);
                return false;
            }
        }
    }

    // 3. Rough well-formedness: balanced Element open/close counts (robust self-close)
    size_t opens = 0, closes = 0;
    for (size_t i = 0; i + 8 < xml.size(); ++i) {
        if (xml[i] != L'<') {
            continue;
        }
        if (xml.compare(i, 8, L"<Element") == 0) {
            size_t gt = xml.find(L'>', i);
            if (gt != std::wstring::npos && IsSelfClosingTag(xml, gt)) {
                continue;
            }
            ++opens;
        } else if (xml.compare(i, 9, L"</Element") == 0) {
            ++closes;
        }
    }
    if (opens != closes) {
        Wh_Log(L"ValidateHubXml FAIL Element open=%zu close=%zu", opens, closes);
        return false;
    }

    // 4. Ordering check: if both Security and Maintenance are present, ensure order
    size_t sec = xml.find(L"atom(SecurityGroupExpando)");
    size_t man = xml.find(L"atom(MaintenanceGroupExpando)");
    size_t hav = xml.find(L"atom(HavingAProblem)");
    if (sec != std::wstring::npos && man != std::wstring::npos) {
        if (!(sec < man && man < hav)) {
            Wh_Log(L"ValidateHubXml FAIL order sec=%zu man=%zu hav=%zu", sec, man, hav);
            return false;
        }
    } else if (sec != std::wstring::npos) {
        if (sec >= hav) {
            Wh_Log(L"ValidateHubXml FAIL order sec=%zu hav=%zu", sec, hav);
            return false;
        }
    } else if (man != std::wstring::npos) {
        if (man >= hav) {
            Wh_Log(L"ValidateHubXml FAIL order man=%zu hav=%zu", man, hav);
            return false;
        }
    }

    return true;
}

size_t FindBalancedElementEnd(const std::wstring &s, size_t start) {
    if (start >= s.size() || s[start] != L'<') {
        return std::wstring::npos;
    }
    if (s.compare(start, 8, L"<Element") != 0) {
        return std::wstring::npos;
    }

    size_t i = start;
    int depth = 0;
    const size_t n = s.size();
    size_t steps = 0;
    const size_t kMaxSteps = n * 2;

    while (i < n && steps++ < kMaxSteps) {
        if (s[i] != L'<') {
            ++i;
            continue;
        }

        if (i + 1 < n && (s[i + 1] == L'!' || s[i + 1] == L'?')) {
            size_t gt = s.find(L'>', i);
            if (gt == std::wstring::npos)
                return std::wstring::npos;
            i = gt + 1;
            continue;
        }

        size_t gt = s.find(L'>', i);
        if (gt == std::wstring::npos)
            return std::wstring::npos;

        bool isClosing = (i + 1 < n && s[i + 1] == L'/');
        bool selfClose = false;
        if (!isClosing) {
            selfClose = IsSelfClosingTag(s, gt);
        }

        if (isClosing) {
            if (depth > 0)
                --depth;
            else
                depth = 0;
            i = gt + 1;
            if (depth == 0)
                return i;
            continue;
        } else {
            // opening
            if (!selfClose)
                ++depth;
            i = gt + 1;
            // edge: self-closing start element that is the target itself
            if (selfClose && depth == 0 && i > start)
                return i;
            continue;
        }
    }
    return std::wstring::npos;
}

// ---------------------------------------------------------------------------
// Patch
// ---------------------------------------------------------------------------
std::wstring PatchHubXml(const std::wstring &input) {
    std::wstring block = BuildLocalizedSolutionBlock();
    if (block.empty()) {
        Wh_Log(L"Empty localized block - no patch");
        return input;
    }

    const std::wstring marker = L"id=\"atom(HavingAProblem)\"";
    size_t secPos = input.find(L"atom(SecurityGroupExpando)");
    size_t manPos = input.find(L"atom(MaintenanceGroupExpando)");

    // Search for all id="atom(HavingAProblem)" occurrences and pick the correct target
    size_t bestStart = std::wstring::npos;
    size_t bestEnd = std::wstring::npos;

    size_t searchPos = 0;
    while ((searchPos = input.find(marker, searchPos)) != std::wstring::npos) {
        size_t start = input.rfind(L'<', searchPos);
        if (start != std::wstring::npos && input.compare(start, 8, L"<Element") == 0) {
            size_t end = FindBalancedElementEnd(input, start);
            if (end != std::wstring::npos && end > start && end <= input.size()) {
                // Ensure this block does not swallow Security or Maintenance sections
                bool swallowsSec =
                    (secPos != std::wstring::npos && secPos >= start && secPos < end);
                bool swallowsMan =
                    (manPos != std::wstring::npos && manPos >= start && manPos < end);
                if (!swallowsSec && !swallowsMan) {
                    // Prefer the occurrence that comes after Maintenance section if present
                    if (manPos != std::wstring::npos) {
                        if (start >= manPos) {
                            bestStart = start;
                            bestEnd = end;
                        } else if (bestStart == std::wstring::npos) {
                            bestStart = start;
                            bestEnd = end;
                        }
                    } else {
                        bestStart = start;
                        bestEnd = end;
                    }
                }
            }
        }
        searchPos += marker.size();
    }

    if (bestStart == std::wstring::npos || bestEnd == std::wstring::npos ||
        bestEnd - bestStart > 32 * 1024) {
        Wh_Log(L"Could not find suitable HavingAProblem Element - no patch");
        return input;
    }

    std::wstring xml = input;
    xml.replace(bestStart, bestEnd - bestStart, block);

    if (!ValidateHubXml(xml, input)) {
        Wh_Log(L"Patched XML failed validation - keeping original");
        return input;
    }

    return xml;
}

// ---------------------------------------------------------------------------
// Hooks
// ---------------------------------------------------------------------------
#ifdef _WIN64
#define THISCALL __cdecl
#else
#define THISCALL __thiscall
#endif

using SetXML_t = HRESULT(THISCALL *)(void *pThis, const WCHAR *pszXML, HINSTANCE hRes,
                                     HINSTANCE hResTheme);
SetXML_t SetXML_Original = nullptr;

// Reentrancy: DirectUI may call SetXML nested; never patch re-entrantly.
static thread_local int g_inSetXmlHook = 0;

static HRESULT CallOriginalSetXML(void *pThis, const WCHAR *pszXML, HINSTANCE hRes,
                                  HINSTANCE hResTheme) {
    if (!SetXML_Original) {
        return E_FAIL;
    }
    return SetXML_Original(pThis, pszXML, hRes, hResTheme);
}

HRESULT THISCALL SetXML_Hook(void *pThis, const WCHAR *pszXML, HINSTANCE hRes,
                             HINSTANCE hResTheme) {
    try {
        if (!pszXML || !SetXML_Original || !g_cplRestoreHubLinks) {
            return CallOriginalSetXML(pThis, pszXML, hRes, hResTheme);
        }

        // Reentrancy guard: DirectUI can call SetXML nested (templates, includes)
        if (g_inSetXmlHook != 0) {
            return CallOriginalSetXML(pThis, pszXML, hRes, hResTheme);
        }

        // Fast pre-filter: avoid building std::wstring work for irrelevant fragments
        // using raw pointer search before any allocation.
        if (!wcsstr(pszXML, L"atom(HavingAProblem)")) {
            return CallOriginalSetXML(pThis, pszXML, hRes, hResTheme);
        }

        std::wstring xml(pszXML);

        if (!LooksLikeActionCenterHub(xml)) {
            return CallOriginalSetXML(pThis, pszXML, hRes, hResTheme);
        }

        struct XmlReentryScope {
            XmlReentryScope() noexcept { ++g_inSetXmlHook; }
            ~XmlReentryScope() noexcept { --g_inSetXmlHook; }
        } xmlReentryScope;

        // Applica la patch DIRETTAMENTE - sempre, anche se già contiene WhStaticPatched,
        // così la lingua viene ri-applicata ad ogni navigazione.
        std::wstring patched = PatchHubXml(xml);

        HRESULT hr;
        if (patched.empty() || patched == xml) {
            // Even if PatchHubXml returned original (already optimal), still call original
            hr = CallOriginalSetXML(pThis, pszXML, hRes, hResTheme);
        } else {
            hr = CallOriginalSetXML(pThis, patched.c_str(), hRes, hResTheme);
            if (FAILED(hr)) {
                Wh_Log(L"SetXML(patched) failed 0x%08X - retry original", (unsigned)hr);
                hr = CallOriginalSetXML(pThis, pszXML, hRes, hResTheme);
            } else {
                Wh_Log(L"SetXML patched HavingAProblem OK (in=%zu out=%zu)", xml.size(),
                       patched.size());
            }
        }

        // XmlReentryScope restores the counter on every exit, including exceptions.
        return hr;

    } catch (const std::exception &error) {
        Wh_Log(L"C++ exception in SetXML_Hook: %S", error.what());
    } catch (...) {
        Wh_Log(L"C++ exception in SetXML_Hook");
    }
    return E_FAIL; // Do not replay an original call which might already have run.
}

using SetXMLFromResource_t = HRESULT(THISCALL *)(void *pThis, PCWSTR lpName, PCWSTR lpType,
                                                 HMODULE hModule, HINSTANCE p4, HINSTANCE p5);
SetXMLFromResource_t SetXMLFromResource_Original = nullptr;

bool ModuleIsActionCenterCpl(HMODULE hModule) {
    if (!hModule) {
        return false;
    }
    wchar_t path[MAX_PATH];
    DWORD n = GetModuleFileNameW(hModule, path, MAX_PATH);
    if (n == 0 || n >= MAX_PATH) {
        return false;
    }
    PCWSTR name = PathFindFileNameW(path);
    return name && _wcsicmp(name, L"ActionCenterCPL.dll") == 0;
}

bool ResourceNameIs201(PCWSTR lpName) {
    if (!lpName) {
        return false;
    }
    if (IS_INTRESOURCE(lpName)) {
        return (UINT_PTR)lpName == 201;
    }
    // Defensive: only short numeric names
    return lpName[0] != L'\0' && _wcsicmp(lpName, L"201") == 0;
}

static HRESULT SetXMLFromResource_EmbeddedBody(void *pThis, HMODULE hModule, HINSTANCE p4) {
    std::wstring source = g_embeddedUifileW;
    std::wstring patched = PatchHubXml(source);
    const std::wstring *use = &source;
    if (!patched.empty() && ValidateHubXml(patched, source)) {
        use = &patched;
    } else if (!ValidateHubXml(source, source)) {
        return E_FAIL;
    }
    return SetXML_Original(pThis, use->c_str(), hModule, p4);
}

static HRESULT SetXMLFromResource_ResourceBody(void *pThis, PCWSTR lpName, PCWSTR lpType,
                                               HMODULE hModule, HINSTANCE p4, HINSTANCE p5) {
    HRSRC hRsrc = FindResourceW(hModule, lpName, lpType);
    if (!hRsrc)
        return SetXMLFromResource_Original(pThis, lpName, lpType, hModule, p4, p5);
    HGLOBAL hGlobal = LoadResource(hModule, hRsrc);
    if (!hGlobal)
        return SetXMLFromResource_Original(pThis, lpName, lpType, hModule, p4, p5);
    const char *pData = (const char *)LockResource(hGlobal);
    DWORD dwSize = SizeofResource(hModule, hRsrc);
    if (!pData || dwSize == 0)
        return SetXMLFromResource_Original(pThis, lpName, lpType, hModule, p4, p5);

    std::string raw(pData, dwSize);
    std::wstring source = BytesToWide(raw);
    if (source.empty())
        return SetXMLFromResource_Original(pThis, lpName, lpType, hModule, p4, p5);

    std::wstring patched = PatchHubXml(source);
    const std::wstring *use = &source;
    if (!patched.empty() && ValidateHubXml(patched, source)) {
        use = &patched;
    } else if (!ValidateHubXml(source, source)) {
        return SetXMLFromResource_Original(pThis, lpName, lpType, hModule, p4, p5);
    }
    return SetXML_Original(pThis, use->c_str(), hModule, p4);
}

HRESULT THISCALL SetXMLFromResource_Hook(void *pThis, PCWSTR lpName, PCWSTR lpType, HMODULE hModule,
                                         HINSTANCE p4, HINSTANCE p5) {
    try {
        if (!SetXMLFromResource_Original) {
            return E_FAIL;
        }

        if (!g_cplRestoreHubLinks || g_inSetXmlHook != 0 || !lpType || !SetXML_Original) {
            return SetXMLFromResource_Original(pThis, lpName, lpType, hModule, p4, p5);
        }

        if (_wcsicmp(lpType, L"UIFILE") != 0 || !ResourceNameIs201(lpName) ||
            !ModuleIsActionCenterCpl(hModule)) {
            return SetXMLFromResource_Original(pThis, lpName, lpType, hModule, p4, p5);
        }

        struct XmlReentryScope {
            XmlReentryScope() noexcept { ++g_inSetXmlHook; }
            ~XmlReentryScope() noexcept { --g_inSetXmlHook; }
        } xmlReentryScope;
        HRESULT hr = E_FAIL;
        if (g_useEmbeddedUifile && EnsureEmbeddedUifile()) {
            hr = SetXMLFromResource_EmbeddedBody(pThis, hModule, p4);
        } else {
            hr = SetXMLFromResource_ResourceBody(pThis, lpName, lpType, hModule, p4, p5);
        }
        if (FAILED(hr)) {
            Wh_Log(L"SetXMLFromResource path failed 0x%08X - stock resource load", (unsigned)hr);
            hr = SetXMLFromResource_Original(pThis, lpName, lpType, hModule, p4, p5);
        }
        // XmlReentryScope restores the counter on every exit, including exceptions.
        return hr;

    } catch (const std::exception &error) {
        Wh_Log(L"C++ exception in SetXMLFromResource_Hook: %S", error.what());
    } catch (...) {
        Wh_Log(L"C++ exception in SetXMLFromResource_Hook");
    }
    return E_FAIL; // Do not replay an original call which might already have run.
}

static bool g_cplHooksInstalled = false;

bool CplHookDui() {
    if (g_cplHooksInstalled && SetXML_Original) {
        return true;
    }

    HMODULE dui = GetModuleHandleW(L"dui70.dll");
    if (!dui) {
        dui = LoadLibraryExW(L"dui70.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    if (!dui) {
        Wh_Log(L"Failed to load dui70.dll");
        return false;
    }

    const char *setXmlNames[] = {
        "?SetXML@DUIXmlParser@DirectUI@@QEAAJPEBGPEAUHINSTANCE__@@1@Z",
        "?SetXML@DUIXmlParser@DirectUI@@QAAJPBGPAUHINSTANCE__@@1@Z",
    };
    bool hookedSetXml = (SetXML_Original != nullptr);
    if (!hookedSetXml) {
        for (const char *name : setXmlNames) {
            if (FARPROC p = GetProcAddress(dui, name)) {
                hookedSetXml =
                    Wh_SetFunctionHook((void *)p, (void *)SetXML_Hook, (void **)&SetXML_Original);
                Wh_Log(L"CPL SetXML hook %s: %S", hookedSetXml ? L"accepted" : L"FAILED", name);
                if (!hookedSetXml)
                    return false;
                break;
            }
        }
    } else {
        hookedSetXml = true;
    }

    if (!hookedSetXml) {
        Wh_Log(L"Could not find DUIXmlParser::SetXML");
        return false;
    }

    // Hook _SetXMLFromResource as well - needed for both fallback modes and also
    // as safety net when Control Panel loads hub via resource path.
    const char *setFromResNames[] = {
#ifdef _WIN64
        "?_SetXMLFromResource@DUIXmlParser@DirectUI@@IEAAJPEBG0PEAUHINSTANCE__@@11@Z",
#endif
        "?_SetXMLFromResource@DUIXmlParser@DirectUI@@IAEJPBG0PAUHINSTANCE__@@11@Z",
    };
    if (!SetXMLFromResource_Original) {
        for (const char *name : setFromResNames) {
            if (FARPROC p = GetProcAddress(dui, name)) {
                bool accepted = Wh_SetFunctionHook((void *)p, (void *)SetXMLFromResource_Hook,
                                                   (void **)&SetXMLFromResource_Original);
                Wh_Log(L"CPL resource hook %s: %S", accepted ? L"accepted" : L"FAILED", name);
                if (!accepted)
                    return false;
                break;
            }
        }
    }

    g_cplHooksInstalled = (SetXML_Original != nullptr && SetXMLFromResource_Original != nullptr);
    if (!g_cplHooksInstalled)
        Wh_Log(L"CPL hooks incomplete: XML=%p resource=%p", SetXML_Original,
               SetXMLFromResource_Original);
    return g_cplHooksInstalled;
}

static void CplInit(void) {
    CplLoadSettings();
    if (!g_cplRestoreHubLinks) {
        Wh_Log(L"CPL hub links: disabled in settings");
        return;
    }
    // Lazy decoding: EnsureSolutionTemplate / EnsureEmbeddedUifile are now decoded
    // on demand inside the hook path to avoid paying the conversion in processes
    // that never open the Security and Maintenance page.
    if (CplHookDui()) {
        Wh_Log(L"CPL hub links: hooks installed");
    } else {
        Wh_Log(L"CPL hub links: initial hook failed");
    }
}
static void CplSettingsChanged(void) { CplLoadSettings(); }

BOOL Wh_ModInit(void) {
    Wh_Log(L"Win7 Action Center - Initializing...");

    // Ricava l'HINSTANCE della DLL della mod usando un indirizzo nei suoi dati.
    HMODULE hThisModule = NULL;
    if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           (LPCWSTR)(const void *)&g_hModInstance, &hThisModule)) {
        g_hModInstance = (HINSTANCE)hThisModule;
    } else {
        g_hModInstance = (HINSTANCE)GetModuleHandleW(NULL);
        Wh_Log(L"Unable to resolve mod HINSTANCE; using process fallback");
    }
    InterlockedExchange(&g_WscCallbacksInFlight, 0);
    g_ProblemBalloonShowing = FALSE;
    g_LastProblemBalloonTick = 0;
    g_LastProblemBalloonSignature = 0;
    g_LastProblemBalloonState = STATE_GOOD;

    // Security and Maintenance CPL hub links (DirectUI) - independent of tray UI.
    // Initialize across all Explorer and Control Panel instances for stable navigation patching.
    // CPL initialization is performed by the common entry point before mode selection.

    // Allow init even if Shell_TrayWnd is not ready yet (boot / explorer restart).
    if (!IsMainExplorerProcess()) {
        Wh_Log(L"Not shell explorer.exe, skipping tray UI initialization");
        return TRUE;
    }

    ZeroMemory(&g_Ctx, sizeof(g_Ctx));
    LoadSettings();
    DetermineLocale();
    InitializeSRWLock(&g_Ctx.srwLock);
    g_Ctx.darkMode = GetEffectiveDarkMode(); // rispetta l'opzione theme (auto/light/dark)
    HDC hScreenDC = GetDC(NULL);
    UINT dpi = hScreenDC ? (UINT)GetDeviceCaps(hScreenDC, LOGPIXELSX) : 96;
    if (hScreenDC)
        ReleaseDC(NULL, hScreenDC);

    // Inizializza con 0 problemi (stato iniziale)
    RecalcDpiMetrics(dpi, 0);
    InitGlobalFonts();

    // GDI+ deve essere inizializzato prima di decodificare le PNG Base64.
    if (!InitGdiPlusRendering()) {
        Wh_Log(L"GDI+ init failed - will use DrawIconEx fallback");
    }
    InitFlyoutIcons();

    // Il ready event chiude la race tra CreateThread e un unload immediato.
    g_Ctx.hTrayReadyEvent = CreateEventW(NULL, TRUE, FALSE, NULL);
    if (!g_Ctx.hTrayReadyEvent)
        Wh_Log(L"Failed to create tray-ready event: %lu", GetLastError());

    // Tutte le finestre vengono create dal TrayThreadProc.
    g_Ctx.hTrayThread = CreateThread(NULL, 0, TrayThreadProc, NULL, 0, &g_Ctx.trayThreadId);
    if (!g_Ctx.hTrayThread) {
        Wh_Log(L"Failed to create tray thread - cleaning up");
        CleanupModResources();
        return FALSE;
    }
    if (g_Ctx.hTrayReadyEvent) {
        DWORD ready = WaitForSingleObject(g_Ctx.hTrayReadyEvent, 5000);
        if (ready == WAIT_OBJECT_0 && (!g_Ctx.hWndMsgHandler || !IsWindow(g_Ctx.hWndMsgHandler))) {
            Wh_Log(L"Tray thread failed before creating its message window");
            CleanupModResources();
            return FALSE;
        }
    }

    g_Initialized = TRUE;
    Wh_Log(L"Initialization complete");
    return TRUE;
}

void Wh_ModSettingsChanged(void) {
    LoadSettings();
    DetermineLocale();
    CplSettingsChanged();
    // EnsureTrayTooltip() is deferred to the WM_SETTINGS_CHANGED handler on
    // the tray thread instead of being called directly here: this callback
    // can run on a thread other than the tray thread, and EnsureTrayTooltip()
    // can reach AddTrayIcon() -> CheckSecurityProviders() + Shell_NotifyIconW
    // + SetTimer on windows/timers owned by the tray thread (review issue -
    // optional item).
    if (g_Ctx.hWndMsgHandler && IsWindow(g_Ctx.hWndMsgHandler) && !g_Ctx.isUninitializing) {
        PostMessageW(g_Ctx.hWndMsgHandler, WM_SETTINGS_CHANGED, 0, 0);
    }
}

void Wh_ModUninit(void) {
    Wh_Log(L"Wh_ModUninit called");
    CleanupModResources();
    Wh_Log(L"Uninitialization complete");
}

} // namespace Recreation
namespace Original {

// ---------------------------------------------------------------------------
// Constants taken from the Windows 8.1 (6.3.9600.17415) binaries
// ---------------------------------------------------------------------------

// Tray / flyout host object and its private interface.
static const GUID CLSID_ActionCenterTray = {
    0xF56F6FDD, 0xAA9D, 0x4618, {0xA9, 0x49, 0xC1, 0xB9, 0x1A, 0xF4, 0x3B, 0x1A}};
static const GUID IID_ActionCenterTrayHost = {
    0x8E282AAE, 0xACE9, 0x4821, {0x83, 0xAD, 0x84, 0x9C, 0x1D, 0x08, 0x93, 0x9D}};

// Defined here so that no import library (uuid) is needed at link time.
static const GUID kIidClassFactory = {
    0x00000001, 0x0000, 0x0000, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};

// Helper object that ActionCenter.dll creates with CoCreateInstance on its own.

// Private interface: slot 3 starts the icon and flyout, slot 4 stops them.
struct IActionCenterTrayHost : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Start(void *reserved1, void *reserved2, DWORD *result) = 0;
    virtual HRESULT STDMETHODCALLTYPE Stop() = 0;
};

struct Asset {
    const wchar_t *relativePath;
    const wchar_t *sha256;     // lowercase hex
    const wchar_t *symbolName; // nullptr for embedded files
    DWORD timeDateStamp;
    DWORD sizeOfImage;
    const char *embeddedBase64; // nullptr for downloaded files
    bool required;
};

static const Asset kAssets[] = {
    {L"ActionCenter.dll", L"ef8df1b8b01d5cd056c2b7683ceb8917f5b861688dc04502d43d15b48da24bab",
     L"ActionCenter.dll", 0x545049B7, 0xDF000, nullptr, true},
};

// ---------------------------------------------------------------------------
// State
// ---------------------------------------------------------------------------

static std::atomic<bool> g_stop{false};
static std::atomic<DWORD> g_noDelayThreadId{0};
static HANDLE g_worker = nullptr;
static HANDLE g_stopEvent = nullptr; // closed only after the worker has exited
static std::atomic<bool> g_useWin7Icons{true};
static std::atomic<DWORD> g_workerThreadId{0};
static std::atomic<bool> g_restartOriginalSession{false};
// The private tray recovery runs independently of the COM/session worker: the
// companion tray may publish its bridge after Explorer has replaced a taskbar.
static CRITICAL_SECTION g_privateTrayStateLock{};
static bool g_privateTrayStateLockReady = false;
static HANDLE g_privateTrayRecoveryWakeEvent = nullptr;
static HANDLE g_privateTrayRecoveryThread = nullptr;
static std::atomic<bool> g_privateTrayRecoveryStop{false};
static DWORD WINAPI PrivateTrayRecoveryProc(LPVOID) noexcept;
static void EnsurePrivateTrayRecoveryWatcher() noexcept;
static void WakePrivateTrayRecovery() noexcept {
    if (g_privateTrayRecoveryWakeEvent)
        SetEvent(g_privateTrayRecoveryWakeEvent);
}
class PrivateTrayStateLock final {
  public:
    PrivateTrayStateLock() noexcept {
        if (g_privateTrayStateLockReady)
            EnterCriticalSection(&g_privateTrayStateLock);
    }
    ~PrivateTrayStateLock() noexcept {
        if (g_privateTrayStateLockReady)
            LeaveCriticalSection(&g_privateTrayStateLock);
    }
    PrivateTrayStateLock(const PrivateTrayStateLock&) = delete;
    PrivateTrayStateLock& operator=(const PrivateTrayStateLock&) = delete;
};
// Recovery avoids synchronous ShellExecute extension/DDE work on the legacy
// flyout thread for the exact Action Center command only.
static decltype(&ShellExecuteExW) g_nativeShellExecuteEx = nullptr;
static bool IsActionCenterLaunch(const SHELLEXECUTEINFOW *info) noexcept {
    if (!info || info->cbSize < sizeof(*info) || !info->lpFile ||
        (info->lpVerb && _wcsicmp(info->lpVerb, L"open")))
        return false;
    const wchar_t *leaf = wcsrchr(info->lpFile, L'\\');
    leaf = leaf ? leaf + 1 : info->lpFile;
    return !_wcsicmp(leaf, L"control.exe") && info->lpParameters &&
           !_wcsicmp(info->lpParameters, L"/name Microsoft.ActionCenter");
}
static BOOL WINAPI RecoveryShellExecuteEx(SHELLEXECUTEINFOW *info) {
    if (GetCurrentThreadId() != g_workerThreadId.load())
        return g_nativeShellExecuteEx(info);
    Wh_Log(L"Legacy launch request: file=%s parameters=%s mask=0x%08lX",
           info && info->lpFile ? info->lpFile : L"(null)",
           info && info->lpParameters ? info->lpParameters : L"(null)", info ? info->fMask : 0);
    if (!IsActionCenterLaunch(info))
        return g_nativeShellExecuteEx(info);
    // Do not emulate IDLIST/site/class/process-synchronization semantics.
    const ULONG allowed = SEE_MASK_NOCLOSEPROCESS | SEE_MASK_FLAG_NO_UI | SEE_MASK_NOASYNC |
                          SEE_MASK_ASYNCOK | SEE_MASK_NOZONECHECKS | SEE_MASK_UNICODE;
    if (info->fMask & ~allowed) {
        Wh_Log(L"Recovery: unsupported launch flags, preserving native execution");
        return g_nativeShellExecuteEx(info);
    }
    try {
        wchar_t system[MAX_PATH];
        UINT n = GetSystemDirectoryW(system, ARRAYSIZE(system));
        if (!n || n >= ARRAYSIZE(system)) {
            SetLastError(ERROR_INSUFFICIENT_BUFFER);
            return FALSE;
        }
        std::wstring executable = std::wstring(system) + L"\\control.exe";
        std::wstring command = L"\"" + executable + L"\" /name Microsoft.ActionCenter";
        STARTUPINFOW startup = {sizeof(startup)};
        startup.dwFlags = STARTF_USESHOWWINDOW;
        startup.wShowWindow = SW_SHOWNORMAL;
        PROCESS_INFORMATION process = {};
        BOOL launched = CreateProcessW(executable.c_str(), command.data(), nullptr, nullptr, FALSE,
                                       0, nullptr, nullptr, &startup, &process);
        if (!launched) {
            DWORD error = GetLastError();
            info->hInstApp = reinterpret_cast<HINSTANCE>(SE_ERR_ACCESSDENIED);
            info->hProcess = nullptr;
            Wh_Log(L"Recovery applet launch failed: error=%lu", error);
            SetLastError(error);
            return FALSE;
        }
        CloseHandle(process.hThread);
        if (info->fMask & SEE_MASK_NOCLOSEPROCESS)
            info->hProcess = process.hProcess;
        else {
            CloseHandle(process.hProcess);
            info->hProcess = nullptr;
        }
        info->hInstApp = reinterpret_cast<HINSTANCE>(33); // documented success marker, not a module
        Wh_Log(L"Recovery: control.exe launched pid=%lu; no wait; page readiness not confirmed",
               process.dwProcessId);
        return TRUE;
    } catch (...) {
        Wh_Log(L"Recovery applet launch C++ exception");
        info->hProcess = nullptr;
        info->hInstApp = reinterpret_cast<HINSTANCE>(SE_ERR_OOM);
        SetLastError(ERROR_NOT_ENOUGH_MEMORY);
        return FALSE;
    }
}

struct FixedPath {
    wchar_t value[32768] = {};
    FixedPath &operator=(const std::wstring &path) noexcept {
        if (path.size() < ARRAYSIZE(value))
            wcscpy_s(value, path.c_str());
        else {
            value[0] = 0;
            Wh_Log(L"Legacy module path is too long");
        }
        return *this;
    }
    bool empty() const noexcept { return !value[0]; }
    const wchar_t *c_str() const noexcept { return value; }
};
static FixedPath g_actionCenterPath; // set once, before the hook is installed

static std::atomic<HMODULE> g_actionCenterModule{nullptr};
static std::atomic<HMODULE> g_generatedResources{nullptr};

using LoadLibraryExW_t = HMODULE(WINAPI *)(LPCWSTR, HANDLE, DWORD);
static LoadLibraryExW_t g_origLoadLibraryExW = nullptr;

using SHRegGetValueW_t = LSTATUS(WINAPI *)(HKEY, LPCWSTR, LPCWSTR, DWORD, LPDWORD, LPVOID, LPDWORD);
static SHRegGetValueW_t g_origSHRegGetValueW = nullptr;

// ---------------------------------------------------------------------------
// RAII helpers
// ---------------------------------------------------------------------------

class WinHttpHandle {
  public:
    explicit WinHttpHandle(HINTERNET h = nullptr) : h_(h) {}
    ~WinHttpHandle() {
        if (h_)
            WinHttpCloseHandle(h_);
    }
    WinHttpHandle(const WinHttpHandle &) = delete;
    WinHttpHandle &operator=(const WinHttpHandle &) = delete;
    operator HINTERNET() const { return h_; }

  private:
    HINTERNET h_;
};

class FileHandle {
  public:
    explicit FileHandle(HANDLE h = INVALID_HANDLE_VALUE) : h_(h) {}
    ~FileHandle() {
        if (h_ != INVALID_HANDLE_VALUE)
            CloseHandle(h_);
    }
    FileHandle(const FileHandle &) = delete;
    FileHandle &operator=(const FileHandle &) = delete;
    bool valid() const { return h_ != INVALID_HANDLE_VALUE; }
    operator HANDLE() const { return h_; }

  private:
    HANDLE h_;
};

template <typename T> class ComPtr {
  public:
    ComPtr() = default;
    ~ComPtr() { reset(); }
    ComPtr(const ComPtr &) = delete;
    ComPtr &operator=(const ComPtr &) = delete;
    T **put() {
        reset();
        return &p_;
    }
    T *get() const { return p_; }
    T *operator->() const { return p_; }
    explicit operator bool() const { return p_ != nullptr; }
    void reset() {
        if (p_) {
            p_->Release();
            p_ = nullptr;
        }
    }

  private:
    T *p_ = nullptr;
};

// Apartment-local COM factory registration; no persistent registry writes.
class ScopedHelperRegistration {
    DWORD cookie_ = 0;
    HMODULE module_ = nullptr;

  public:
    ~ScopedHelperRegistration() {
        if (cookie_)
            CoRevokeClassObject(cookie_);
        if (module_)
            FreeLibrary(module_);
    }
    bool Register(const std::wstring &path) {
        module_ = LoadLibraryExW(path.c_str(), nullptr,
                                 LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!module_)
            return false;
        using Get = HRESULT(WINAPI *)(REFCLSID, REFIID, void **);
        auto get = (Get)GetProcAddress(module_, "DllGetClassObject");
        if (!get)
            return false;
        CLSID helper = {
            0xA3B3C46C, 0x05D8, 0x429B, {0xBF, 0x66, 0x87, 0x06, 0x8B, 0x4C, 0xE5, 0x63}};
        IClassFactory *f = nullptr;
        HRESULT hr = get(helper, kIidClassFactory, (void **)&f);
        if (FAILED(hr))
            return false;
        hr = CoRegisterClassObject(helper, f, CLSCTX_INPROC_SERVER, REGCLS_MULTIPLEUSE, &cookie_);
        f->Release();
        return SUCCEEDED(hr);
    }
};

// ---------------------------------------------------------------------------
// Files, hashing, download
// ---------------------------------------------------------------------------

static std::wstring Sha256Hex(const std::vector<BYTE> &data) {
    BCRYPT_ALG_HANDLE alg = nullptr;
    BCRYPT_HASH_HANDLE hash = nullptr;
    std::wstring result;
    if (BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, nullptr, 0) < 0)
        return result;
    BYTE digest[32] = {};
    if (BCryptCreateHash(alg, &hash, nullptr, 0, nullptr, 0, 0) >= 0) {
        if (BCryptHashData(hash, const_cast<PUCHAR>(data.data()), static_cast<ULONG>(data.size()),
                           0) >= 0 &&
            BCryptFinishHash(hash, digest, sizeof(digest), 0) >= 0) {
            static const wchar_t hex[] = L"0123456789abcdef";
            for (BYTE b : digest) {
                result.push_back(hex[b >> 4]);
                result.push_back(hex[b & 0xF]);
            }
        }
        BCryptDestroyHash(hash);
    }
    BCryptCloseAlgorithmProvider(alg, 0);
    return result;
}

// File I/O must not depend on the host's longPathAware manifest.
static std::wstring ExtendedFilePath(const std::wstring &path) {
    if (path.compare(0, 4, L"\\\\?\\") == 0)
        return path;
    if (path.compare(0, 2, L"\\\\") == 0)
        return L"\\\\?\\UNC\\" + path.substr(2);
    if (path.size() >= 3 && path[1] == L':' && path[2] == L'\\')
        return L"\\\\?\\" + path;
    return path;
}

static bool ReadWholeFile(const std::wstring &path, std::vector<BYTE> &out) {
    FileHandle f(CreateFileW(ExtendedFilePath(path).c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
                             OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr));
    if (!f.valid())
        return false;
    LARGE_INTEGER size{};
    if (!GetFileSizeEx(f, &size) || size.QuadPart <= 0 || size.QuadPart > (64 << 20))
        return false;
    out.resize(static_cast<size_t>(size.QuadPart));
    DWORD read = 0;
    return ReadFile(f, out.data(), static_cast<DWORD>(out.size()), &read, nullptr) &&
           read == out.size();
}

static bool WriteFileAtomic(const std::wstring &path, const std::vector<BYTE> &data) {
    std::vector<BYTE> existing;
    if (ReadWholeFile(path, existing) && existing == data)
        return true;
    static std::atomic<unsigned> sequence{0};
    const size_t slash = path.find_last_of(L"\\/");
    if (slash == std::wstring::npos) {
        SetLastError(ERROR_INVALID_NAME);
        return false;
    }
    wchar_t leaf[64];
    swprintf_s(leaf, ARRAYSIZE(leaf), L"~%08lX%08lX%08X.tmp", GetCurrentProcessId(),
               GetCurrentThreadId(), sequence.fetch_add(1));
    std::wstring tmp = path.substr(0, slash + 1) + leaf;
    std::wstring ioTmp = ExtendedFilePath(tmp);
    std::wstring ioPath = ExtendedFilePath(path);
    const wchar_t *phase = L"create-temp";
    DWORD error = ERROR_SUCCESS;
    {
        FileHandle f(CreateFileW(ioTmp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW,
                                 FILE_ATTRIBUTE_NORMAL, nullptr));
        if (!f.valid())
            error = GetLastError();
        else {
            DWORD written = 0;
            phase = L"write-or-flush";
            if (!WriteFile(f, data.data(), static_cast<DWORD>(data.size()), &written, nullptr))
                error = GetLastError();
            else if (written != data.size())
                error = ERROR_WRITE_FAULT;
            else if (!FlushFileBuffers(f))
                error = GetLastError();
        }
    }
    if (!error) {
        phase = L"rename-temp";
        if (!MoveFileExW(ioTmp.c_str(), ioPath.c_str(),
                         MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
            error = GetLastError();
    }
    if (error) {
        DeleteFileW(ioTmp.c_str());
        // Another process may have completed the same immutable resource.
        if (ReadWholeFile(path, existing) && existing == data)
            return true;
        Wh_Log(L"Resource install failed: phase=%s path=%s chars=%zu tempChars=%zu error=%lu",
               phase, path.c_str(), path.size(), tmp.size(), error);
        SetLastError(error);
        return false;
    }
    return true;
}

static bool HttpGet(const wchar_t *host, const std::wstring &urlPath, std::vector<BYTE> &body) {
    WinHttpHandle session(WinHttpOpen(L"Microsoft-Symbol-Server/10.0.0.0",
                                      WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, WINHTTP_NO_PROXY_NAME,
                                      WINHTTP_NO_PROXY_BYPASS, 0));
    if (!session)
        return false;
    DWORD protocols = WINHTTP_FLAG_SECURE_PROTOCOL_TLS1_2;
    if (!WinHttpSetOption(session, WINHTTP_OPTION_SECURE_PROTOCOLS, &protocols, sizeof(protocols)))
        return false;
    WinHttpSetTimeouts(session, 10000, 10000, 15000, 30000);
    WinHttpHandle connection(WinHttpConnect(session, host, INTERNET_DEFAULT_HTTPS_PORT, 0));
    if (!connection)
        return false;
    WinHttpHandle request(WinHttpOpenRequest(connection, L"GET", urlPath.c_str(), nullptr,
                                             WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
                                             WINHTTP_FLAG_SECURE));
    if (!request)
        return false;
    if (!WinHttpSendRequest(request, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0,
                            0, 0) ||
        !WinHttpReceiveResponse(request, nullptr)) {
        return false;
    }
    DWORD status = 0, statusSize = sizeof(status);
    if (!WinHttpQueryHeaders(request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                             WINHTTP_HEADER_NAME_BY_INDEX, &status, &statusSize,
                             WINHTTP_NO_HEADER_INDEX) ||
        status != 200) {
        Wh_Log(L"HTTP status %lu for %s", status, urlPath.c_str());
        return false;
    }
    constexpr size_t kMaxSize = 16u << 20;
    for (;;) {
        if (g_stop)
            return false;
        DWORD available = 0;
        if (!WinHttpQueryDataAvailable(request, &available))
            return false;
        if (available == 0)
            break;
        if (body.size() + available > kMaxSize)
            return false;
        size_t offset = body.size();
        body.resize(offset + available);
        DWORD read = 0;
        if (!WinHttpReadData(request, body.data() + offset, available, &read))
            return false;
        body.resize(offset + read);
    }
    return !body.empty();
}

static bool DownloadFromSymbolServer(const Asset &asset, std::vector<BYTE> &out) {
    // Standard symbol-server layout: <name>/<TimeDateStamp:08X><SizeOfImage:X>/<name>
    wchar_t path[256];
    swprintf(path, ARRAYSIZE(path), L"/download/symbols/%s/%08X%X/%s", asset.symbolName,
             asset.timeDateStamp, asset.sizeOfImage, asset.symbolName);
    return HttpGet(L"msdl.microsoft.com", path, out);
}

static std::wstring GetStorageUserSid() {
    HANDLE rawToken = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &rawToken))
        return {};
    FileHandle token(rawToken);
    DWORD size = 0;
    GetTokenInformation(token, TokenUser, nullptr, 0, &size);
    if (!size)
        return {};
    std::vector<BYTE> user(size);
    if (!GetTokenInformation(token, TokenUser, user.data(), size, &size))
        return {};
    LPWSTR sid = nullptr;
    if (!ConvertSidToStringSidW(reinterpret_cast<TOKEN_USER *>(user.data())->User.Sid, &sid))
        return {};
    std::wstring sidText;
    try {
        sidText = sid;
    } catch (...) {
        LocalFree(sid);
        throw;
    }
    LocalFree(sid);
    return sidText;
}

static std::wstring GetDataDir() {
    wchar_t base[32768];
    if (!Wh_GetModStoragePath(base, ARRAYSIZE(base))) return {};
    const std::wstring sid = GetStorageUserSid();
    if (sid.empty()) return {};
    // Immutable per-language generations may remain mapped until Explorer exits.
    auto hash = Sha256Hex(::GeneratedMui::Build(::AC3LocaleIndex()));
    if (hash.empty()) return {};
    return std::wstring(base) + L"\\restorer-3.0.0\\" + sid + L"\\" +
        ::AC3LanguageCode(::AC3LocaleIndex()) + L"\\" + std::wstring(hash.begin(), hash.end());
}

static std::wstring GetAssetCacheDir(const Asset &asset) {
    wchar_t base[32768];
    if (!Wh_GetModStoragePath(base, ARRAYSIZE(base))) return {};
    const std::wstring sid = GetStorageUserSid();
    if (sid.empty()) return {};
    // No mod-version, locale or generated-resource hash in this path.
    // Per-user isolation is retained; only the pinned asset hash versions it.
    return std::wstring(base) + L"\\assets\\" + sid + L"\\amd64\\" + asset.sha256;
}

class StorageSetupLock {
    HANDLE handle_ = nullptr;
    bool owned_ = false;

  public:
    explicit StorageSetupLock(const std::wstring &dir) {
        std::vector<BYTE> bytes(dir.size() * sizeof(wchar_t));
        memcpy(bytes.data(), dir.data(), bytes.size());
        auto hash = Sha256Hex(bytes);
        if (hash.empty())
            return;
        std::wstring name = L"Local\\WhActionCenterSetup-" + std::wstring(hash.begin(), hash.end());
        handle_ = CreateMutexW(nullptr, FALSE, name.c_str());
        if (!handle_) {
            Wh_Log(L"Storage setup mutex creation failed: error=%lu", GetLastError());
            return;
        }
        DWORD result = WaitForSingleObject(handle_, 30000);
        owned_ = result == WAIT_OBJECT_0 || result == WAIT_ABANDONED;
        if (!owned_)
            Wh_Log(L"Storage setup lock failed: result=%lu error=%lu", result, GetLastError());
    }
    ~StorageSetupLock() {
        if (owned_)
            ReleaseMutex(handle_);
        if (handle_)
            CloseHandle(handle_);
    }
    StorageSetupLock(const StorageSetupLock &) = delete;
    StorageSetupLock &operator=(const StorageSetupLock &) = delete;
    void release() {
        if (owned_) {
            ReleaseMutex(handle_);
            owned_ = false;
        }
    }
    bool valid() const { return owned_; }
};

// All writers acquire the language lock first, then this shared asset lock.
// Verify even an existing cache before reuse. Never execute the cache file:
// the original loader still opens its private DLL beside the matching MUI.
static bool EnsureAsset(const std::wstring &dir, const Asset &asset) {
    const std::wstring cacheDir = GetAssetCacheDir(asset);
    if (cacheDir.empty() || g_stop) return false;
    StorageSetupLock cacheLock(cacheDir);
    if (!cacheLock.valid() || g_stop) return false;
    const int made = SHCreateDirectoryExW(nullptr, cacheDir.c_str(), nullptr);
    if (made != ERROR_SUCCESS && made != ERROR_ALREADY_EXISTS) {
        Wh_Log(L"Shared DLL cache directory failed: %d", made);
        return false;
    }
    const std::wstring fullPath = dir + L"\\" + asset.relativePath;
    const std::wstring cachePath = cacheDir + L"\\" + asset.relativePath;
    std::vector<BYTE> data;
    if (!ReadWholeFile(cachePath, data) || Sha256Hex(data) != asset.sha256) {
        // Migrate an already verified per-language copy without another GET.
        data.clear();
        if (!ReadWholeFile(fullPath, data) || Sha256Hex(data) != asset.sha256) {
            data.clear();
            if (g_stop || !DownloadFromSymbolServer(asset, data)) {
                Wh_Log(L"Could not obtain %s", asset.relativePath);
                return false;
            }
        }
        if (g_stop || Sha256Hex(data) != asset.sha256) {
            Wh_Log(L"Shared DLL cache hash mismatch or stop requested; discarding bytes");
            return false;
        }
        if (!WriteFileAtomic(cachePath, data)) {
            Wh_Log(L"Could not write shared DLL cache: %lu", GetLastError());
            return false;
        }
    }
    // A prior generation may still be mapped: never replace an already valid DLL.
    std::vector<BYTE> existing;
    if (ReadWholeFile(fullPath, existing) && Sha256Hex(existing) == asset.sha256)
        return true;
    if (g_stop || !WriteFileAtomic(fullPath, data)) return false;
    Wh_Log(L"Ready: %s (verified language-independent cache)", asset.relativePath);
    return true;
}

// ---------------------------------------------------------------------------
// Shell detection
// ---------------------------------------------------------------------------

// Returns true when this process owns the taskbar. Returns false when another
// explorer.exe process owns it (e.g. a separate file-browser process).
static bool IsThisTheShellProcess(bool *taskbarExists) {
    // Prefer the desktop shell owner: a replacement taskbar can change the
    // taskbar window hierarchy without changing the desktop shell process.
    HWND shell = GetShellWindow();
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD shellPid = 0, trayPid = 0;
    if (shell)
        GetWindowThreadProcessId(shell, &shellPid);
    if (tray)
        GetWindowThreadProcessId(tray, &trayPid);
    *taskbarExists = shellPid != 0 || trayPid != 0;
    DWORD owner = shellPid ? shellPid : trayPid;
    return !owner || owner == GetCurrentProcessId();
}

static bool WaitForShell() {
    for (int i = 0; i < 600 && !g_stop; ++i) { // up to ~150 s
        bool exists = false;
        bool mine = IsThisTheShellProcess(&exists);
        if (exists)
            return mine;
        if (WaitForSingleObject(g_stopEvent, 250) != WAIT_TIMEOUT) return false;
    }
    return false;
}

// ---------------------------------------------------------------------------
// Hook: documented SHRegGetValueW. The original component reads
// HKLM\...\Action Center\InitDelay and waits that long (default 120 s) before
// it creates the icon. Only that read, on our own thread, is answered with 0.
// ---------------------------------------------------------------------------

static LSTATUS WINAPI SHRegGetValueW_Hook(HKEY hkey, LPCWSTR subKey, LPCWSTR value, DWORD flags,
                                          LPDWORD type, LPVOID data, LPDWORD dataSize) {
    if (g_noDelayThreadId.load() == GetCurrentThreadId() && value && subKey &&
        _wcsicmp(value, L"InitDelay") == 0 && StrStrIW(subKey, L"\\Action Center") && data &&
        dataSize && *dataSize >= sizeof(DWORD)) {
        *static_cast<DWORD *>(data) = 0;
        *dataSize = sizeof(DWORD);
        if (type)
            *type = REG_DWORD;
        return ERROR_SUCCESS;
    }
    return g_origSHRegGetValueW(hkey, subKey, value, flags, type, data, dataSize);
}

// ---------------------------------------------------------------------------
// Hook for the flyout header flag. Logs confirm that the DirectUI loader
// requests actioncenter.dll through LoadLibraryExW. LoadImageW is not called
// for this path, so it is deliberately not hooked.
// ---------------------------------------------------------------------------

static HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR name, HANDLE file, DWORD flags) {
    if (name && _wcsicmp(name, L"actioncenter.dll") == 0 && !g_actionCenterPath.empty()) {
        static std::atomic<int> logged{0};
        if (logged.fetch_add(1) < 4)
            Wh_Log(L"LoadLibraryExW(actioncenter.dll, flags=0x%lX) redirected", flags);
        return g_origLoadLibraryExW(g_actionCenterPath.c_str(), file, flags);
    }
    return g_origLoadLibraryExW(name, file, flags);
}

static bool InstallFlyoutIconHooks() {
    HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
    void *loadLibrary = kernelBase
                            ? reinterpret_cast<void *>(GetProcAddress(kernelBase, "LoadLibraryExW"))
                            : nullptr;
    if (!loadLibrary) {
        Wh_Log(L"LoadLibraryExW export not found; Windows 8.1 flag redirection unavailable");
        return false;
    }
    if (!Wh_SetFunctionHook(loadLibrary, reinterpret_cast<void *>(LoadLibraryExW_Hook),
                            reinterpret_cast<void **>(&g_origLoadLibraryExW))) {
        Wh_Log(L"Could not hook LoadLibraryExW");
        return false;
    }
    return true;
}

// The DLL remains responsible for opening/rendering its flyout. Close clicks
// are consumed at the tray callback instead of inferring duplicate windows.
static constexpr wchar_t kFlyoutWindowClass[] = L"WHCFlyoutWindow";
static constexpr UINT_PTR kTraySubclassId = 0x41433330;
static const GUID kFlagGuid = {
    0x7820AE76, 0x23E3, 0x4229, {0x82, 0xC1, 0xE4, 0x1C, 0xB6, 0x7D, 0x5B, 0x9C}};
static HWND g_trayCallbackWindow = nullptr; // worker-thread owned
static UINT g_trayCallbackMessage = 0;
static UINT g_trayVersion = 0;
static void RetryOriginalFlag() noexcept;
static void CancelOriginalFlagRetry(HWND owner = nullptr) noexcept;
static void ScheduleOriginalFlagRetry(HWND owner) noexcept;
static wchar_t g_nativeTooltip[128] = {};
static bool g_writingHealthTooltip = false;

// Kept POD so the same click policy can be unit-tested independently of Explorer.
struct TogglePolicy {
    ULONGLONG pressSerial = 0;
    ULONGLONG handledSerial = 0;
    ULONGLONG pressTick = 0;
    ULONGLONG lastActivationTick = 0;
    UINT lastActivationEvent = 0;
    bool closeAtPress = false;

    void Press(bool visible, ULONGLONG now) noexcept {
        ++pressSerial;
        pressTick = now;
        closeAtPress = visible;
    }

    // 0 = forward/open, 1 = consume/close, 2 = duplicate notification.
    int Activate(UINT event, bool visible, ULONGLONG now, bool keyboard) noexcept {
        bool capturedPress = !keyboard && pressSerial && now - pressTick < 2000;
        if (capturedPress && handledSerial == pressSerial) {
            if (lastActivationEvent != event && lastActivationTick && now - lastActivationTick < 80)
                return 2;
            // A later activation without a fresh sample can be a real click
            // after the icon moved into overflow. Do not suppress it for the
            // lifetime of the old low-level sample.
            capturedPress = false;
        }
        // Without a low-level sample, only deduplicate different event kinds
        // from the same activation; do not debounce two rapid genuine clicks.
        if (!capturedPress && !keyboard && lastActivationEvent != event && lastActivationTick &&
            now - lastActivationTick < 80)
            return 2;
        if (capturedPress)
            handledSerial = pressSerial;
        lastActivationTick = now;
        lastActivationEvent = event;
        return (capturedPress ? closeAtPress : visible) ? 1 : 0;
    }
};
static TogglePolicy g_toggle;

static bool IsFlyoutWindow(HWND hwnd) noexcept {
    if (!hwnd || !IsWindow(hwnd))
        return false;
    wchar_t name[128] = {};
    if (!GetClassNameW(hwnd, name, ARRAYSIZE(name)) || _wcsicmp(name, kFlyoutWindowClass))
        return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    return pid == GetCurrentProcessId();
}

struct FlyoutSearch {
    bool visible = false;
    bool close = false;
};
static BOOL CALLBACK VisitFlyout(HWND hwnd, LPARAM parameter) noexcept {
    auto &state = *reinterpret_cast<FlyoutSearch *>(parameter);
    if (IsFlyoutWindow(hwnd) && IsWindowVisible(hwnd)) {
        state.visible = true;
        if (state.close) {
            // Let the owning UI thread run the component's normal close path.
            // Never destroy another thread's window or retain a suppressed HWND.
            if (GetWindowThreadProcessId(hwnd, nullptr) == GetCurrentThreadId()) {
                SendMessageW(hwnd, WM_CLOSE, 0, 0);
                if (IsWindow(hwnd))
                    ShowWindow(hwnd, SW_HIDE);
            } else {
                PostMessageW(hwnd, WM_CLOSE, 0, 0);
                ShowWindowAsync(hwnd, SW_HIDE);
            }
        }
    }
    return TRUE;
}
static bool FlyoutVisible() noexcept {
    FlyoutSearch state;
    EnumWindows(VisitFlyout, reinterpret_cast<LPARAM>(&state));
    return state.visible;
}
static void CloseFlyouts() noexcept {
    FlyoutSearch state;
    state.close = true;
    EnumWindows(VisitFlyout, reinterpret_cast<LPARAM>(&state));
}

static UINT g_outsideDismissMessage = 0;
static bool WindowBelongsToFlyout(HWND hit) noexcept {
    HWND root = hit ? GetAncestor(hit, GA_ROOT) : nullptr;
    // Include owned popup menus/dialogs. Never dismiss a flyout because its
    // own child or owned popup receives the click.
    for (unsigned depth = 0; root && depth < 16; ++depth) {
        if (IsFlyoutWindow(root))
            return true;
        root = GetWindow(root, GW_OWNER);
    }
    return false;
}
static bool PointBelongsToFlyout(POINT point) noexcept {
    return WindowBelongsToFlyout(WindowFromPoint(point));
}
static HWINEVENTHOOK g_foregroundDismissHook = nullptr;
static HWINEVENTHOOK g_visibilityHook = nullptr;
static HWND g_visibleFlyout = nullptr; // worker-owned; never used without validation
static bool g_previousButtons[5] = {};

static bool TrackedFlyoutVisible() noexcept {
    if (g_visibleFlyout && IsWindow(g_visibleFlyout) && IsWindowVisible(g_visibleFlyout))
        return true;
    g_visibleFlyout = nullptr;
    return false;
}
static void ResetMouseSamples() noexcept {
    const int keys[] = {VK_LBUTTON, VK_RBUTTON, VK_MBUTTON, VK_XBUTTON1, VK_XBUTTON2};
    for (unsigned i = 0; i < ARRAYSIZE(keys); ++i)
        g_previousButtons[i] = (GetAsyncKeyState(keys[i]) & 0x8000) != 0;
}
static void CALLBACK FlyoutVisibilityProc(HWINEVENTHOOK, DWORD event, HWND hwnd,
                                         LONG object, LONG child, DWORD, DWORD) noexcept {
    // The legacy component can create its flyout on another Explorer thread.
    // Process filtering belongs to SetWinEventHook; delivery stays on our worker.
    if (g_stop || !hwnd || object != OBJID_WINDOW || child != CHILDID_SELF) return;
    if (event == EVENT_OBJECT_SHOW && IsFlyoutWindow(hwnd) && IsWindowVisible(hwnd)) {
        g_visibleFlyout = hwnd;
        ResetMouseSamples(); // do not misread the held opening click as a new press
    } else if ((event == EVENT_OBJECT_HIDE || event == EVENT_OBJECT_DESTROY) &&
               hwnd == g_visibleFlyout) {
        // Best-effort pre-focus close sample, even if native focus handling hid
        // the window before the next 25 ms sample. This is not an input hook.
        if (!g_previousButtons[0] && (GetAsyncKeyState(VK_LBUTTON) & 0x8000))
            g_toggle.Press(true, GetTickCount64());
        g_visibleFlyout = nullptr;
    }
}
static BOOL CALLBACK SeedFlyoutVisibility(HWND hwnd, LPARAM) noexcept {
    if (IsFlyoutWindow(hwnd) && IsWindowVisible(hwnd)) {
        g_visibleFlyout = hwnd;
        ResetMouseSamples();
    }
    return TRUE;
}
static void CALLBACK ForegroundDismissProc(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG, LONG,
                                           DWORD, DWORD) noexcept {
    if (event != EVENT_SYSTEM_FOREGROUND || g_stop || !hwnd || !g_trayCallbackWindow ||
        !g_outsideDismissMessage || hwnd == g_trayCallbackWindow ||
        hwnd != GetForegroundWindow() || WindowBelongsToFlyout(hwnd) ||
        !FlyoutVisible())
        return;
    if (!PostMessageW(g_trayCallbackWindow, g_outsideDismissMessage, 1,
                      reinterpret_cast<LPARAM>(hwnd)))
        Wh_Log(L"Foreground dismissal post failed: %lu", GetLastError());
}
// Runs only on the worker, and only while an event-tracked flyout is visible.
// No function in this path participates in the global mouse-input hook chain.
static void HandleVisibleFlyoutPress(UINT message, POINT point) noexcept {
    if (!g_trayCallbackWindow || !TrackedFlyoutVisible()) return;
    if (message == WM_LBUTTONDOWN) g_toggle.Press(true, GetTickCount64());
    if (g_outsideDismissMessage && !PointBelongsToFlyout(point)) {
        NOTIFYICONIDENTIFIER id = {sizeof(id)};
        id.hWnd = g_trayCallbackWindow;
        id.uID = 0x7B;
        id.guidItem = kFlagGuid;
        RECT rect = {};
        const bool overIcon = Shell_NotifyIconGetRect(&id, &rect) == S_OK && PtInRect(&rect, point);
        if (!overIcon && !PostMessageW(g_trayCallbackWindow, g_outsideDismissMessage, 0, 0))
            Wh_Log(L"Outside-click dismissal post failed: %lu", GetLastError());
    }
}
static void PollVisibleFlyoutMouse() noexcept {
    if (!g_visibilityHook || !TrackedFlyoutVisible()) return;
    const int keys[] = {VK_LBUTTON, VK_RBUTTON, VK_MBUTTON, VK_XBUTTON1, VK_XBUTTON2};
    const UINT events[] = {WM_LBUTTONDOWN, WM_RBUTTONDOWN, WM_MBUTTONDOWN,
                           WM_XBUTTONDOWN, WM_XBUTTONDOWN};
    for (unsigned i = 0; i < ARRAYSIZE(keys); ++i) {
        const bool down = (GetAsyncKeyState(keys[i]) & 0x8000) != 0;
        if (down && !g_previousButtons[i]) {
            POINT point = {};
            if (GetCursorPos(&point)) HandleVisibleFlyoutPress(events[i], point);
        }
        g_previousButtons[i] = down;
    }
}
// Pure scheduling policy, independently testable. No 25/250 ms idle wake-up.
static DWORD WorkerWaitMilliseconds(bool visible, bool healthEnabled,
                                     ULONGLONG now, ULONGLONG nextHealth) noexcept {
    DWORD wait = INFINITE;
    if (healthEnabled)
        wait = now >= nextHealth ? 0 : static_cast<DWORD>((std::min)(
            nextHealth - now, static_cast<ULONGLONG>(INFINITE - 1)));
    return visible ? (std::min)(wait, static_cast<DWORD>(25)) : wait;
}

// One physical click may produce DOWN, UP and NIN_SELECT. Consume the
// complete close gesture, not only the first activation notification.
static bool g_callbackGesture = false;
static bool g_callbackClose = false;
static bool g_callbackForwarded = false;
static ULONGLONG g_callbackTick = 0;
static LRESULT CALLBACK TraySubclass(HWND hwnd, UINT message, WPARAM wp, LPARAM lp, UINT_PTR,
                                     DWORD_PTR) noexcept {
    try {
        static const UINT taskbarCreatedMessage =
            RegisterWindowMessageW(L"TaskbarCreated");
        if (taskbarCreatedMessage && message == taskbarCreatedMessage) {
            Recreation::g_privateTrayReplayRequested.store(
                true, std::memory_order_release);
            WakePrivateTrayRecovery();
            RetryOriginalFlag();
            Wh_Log(L"TaskbarCreated received by Action Center owner; original and private tray replay queued");
            return DefSubclassProc(hwnd, message, wp, lp);
        }
        if (g_outsideDismissMessage && message == g_outsideDismissMessage) {
            if (wp == 1) {
                HWND foreground = GetForegroundWindow();
                // Queued WinEvents can arrive after another activation. Do
                // not dismiss a newly focused flyout using a stale event.
                if (foreground != reinterpret_cast<HWND>(lp) ||
                    foreground == g_trayCallbackWindow || WindowBelongsToFlyout(foreground))
                    return 0;
            }
            CloseFlyouts();
            Wh_Log(L"Original flyout: outside click dismissal");
            return 0;
        }
        if (message == WM_NCDESTROY) {
            RemoveWindowSubclass(hwnd, TraySubclass, kTraySubclassId);
            if (g_trayCallbackWindow == hwnd) {
                g_trayCallbackWindow = nullptr;
                CancelOriginalFlagRetry(hwnd);
                if (!g_stop)
                    g_restartOriginalSession.store(true, std::memory_order_release);
            }
        } else if (!g_stop && message == g_trayCallbackMessage) {
            UINT event = g_trayVersion >= NOTIFYICON_VERSION_4 ? LOWORD(lp) : (UINT)lp;
            UINT id = g_trayVersion >= NOTIFYICON_VERSION_4 ? HIWORD(lp) : (UINT)wp;
            if (id == 0x7B) {
                ULONGLONG now = GetTickCount64();
                if (event == WM_LBUTTONDOWN || event == WM_LBUTTONDBLCLK) {
                    // Prefer the physical sample taken before focus dismissal.
                    if (!g_toggle.pressSerial || g_toggle.handledSerial == g_toggle.pressSerial ||
                        now - g_toggle.pressTick > 250)
                        g_toggle.Press(FlyoutVisible(), now);
                    g_toggle.handledSerial = g_toggle.pressSerial;
                    g_callbackGesture = true;
                    g_callbackClose = g_toggle.closeAtPress;
                    g_callbackForwarded = false;
                    g_callbackTick = now;
                    Wh_Log(L"Tray gesture begin: close=%d event=0x%X", g_callbackClose, event);
                    if (g_callbackClose)
                        return 0;
                    // Preserve the original component's mouse handshake. The
                    // real legacy server did not open on NIN_SELECT alone.
                    Wh_Log(L"Tray gesture: open mouse-down forwarded event=0x%X", event);
                    return DefSubclassProc(hwnd, message, wp, lp);
                }
                if (event == NIN_KEYSELECT) {
                    g_callbackGesture = false;
                } else if (event == WM_LBUTTONUP || event == NIN_SELECT) {
                    if (g_callbackGesture && now - g_callbackTick < 2000) {
                        if (g_callbackForwarded)
                            return 0;
                        if (g_callbackClose) {
                            g_callbackForwarded = true;
                            CloseFlyouts();
                            Wh_Log(L"Tray gesture: close; all mouse/select events consumed");
                            return 0;
                        }
                        // DOWN and UP are the legacy server's working input
                        // path. Suppress only the extra SELECT in this gesture.
                        if (event == NIN_SELECT)
                            return 0;
                        g_callbackForwarded = true;
                        Wh_Log(
                            L"Tray gesture: open mouse-up forwarded; trailing SELECT suppressed");
                        return DefSubclassProc(hwnd, message, wp, lp);
                    }
                    g_callbackGesture = false;
                }
                if (event == NIN_SELECT || event == NIN_KEYSELECT || event == WM_LBUTTONUP) {
                    int action =
                        g_toggle.Activate(event, FlyoutVisible(), now, event == NIN_KEYSELECT);
                    if (action == 1) {
                        CloseFlyouts();
                        Wh_Log(L"Tray activation: close");
                        return 0;
                    }
                    if (action == 2)
                        return 0;
                    Wh_Log(L"Tray activation: open (single event fallback)");
                }
            }
        }
    } catch (const std::exception &error) {
        Wh_Log(L"Tray callback exception: %S", error.what());
        return 0; // Do not replay a partially handled activation.
    } catch (...) {
        Wh_Log(L"Tray callback exception");
        return 0;
    }
    return DefSubclassProc(hwnd, message, wp, lp);
}

static bool InstallFlyoutLifecycleHook() noexcept {
    g_toggle = {};
    g_callbackGesture = false;
    g_outsideDismissMessage = RegisterWindowMessageW(L"Windhawk.ActionCenter3.OutsideDismiss");
    if (!g_outsideDismissMessage)
        Wh_Log(L"Outside-dismiss message registration failed: %lu", GetLastError());
    g_foregroundDismissHook =
        SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
                        ForegroundDismissProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    if (!g_foregroundDismissHook)
        Wh_Log(L"Foreground dismissal hook unavailable: %lu", GetLastError());
    // Watch every thread in this process, not only the legacy startup worker.
    // WINEVENT_OUTOFCONTEXT still delivers on this message-pumping worker.
    // Include DESTROY so cached HWNDs are invalidated without querying a dead window.
    g_visibilityHook = SetWinEventHook(EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE, nullptr,
        FlyoutVisibilityProc, GetCurrentProcessId(), 0, WINEVENT_OUTOFCONTEXT);
    if (!g_visibilityHook)
        Wh_Log(L"Flyout visibility events unavailable: %lu; mouse sampling disabled", GetLastError());
    else
        EnumWindows(SeedFlyoutVisibility, 0); // one startup snapshot, not an idle poll
    return true;
}

static void UninstallFlyoutLifecycleHook() noexcept {
    PrivateTrayStateLock stateLock;
    if (g_foregroundDismissHook) {
        UnhookWinEvent(g_foregroundDismissHook);
        g_foregroundDismissHook = nullptr;
    }
    if (g_visibilityHook) {
        UnhookWinEvent(g_visibilityHook);
        g_visibilityHook = nullptr;
    }
    g_visibleFlyout = nullptr;
    if (g_trayCallbackWindow && IsWindow(g_trayCallbackWindow)) {
        RemoveWindowSubclass(g_trayCallbackWindow, TraySubclass, kTraySubclassId);
    }
    g_trayCallbackWindow = nullptr;
    g_trayCallbackMessage = 0;
    g_outsideDismissMessage = 0;
    g_trayVersion = 0;
    g_toggle = {};
    g_callbackGesture = false;
}

static NOTIFYICONDATAW g_retryFlag = {};
static HICON g_retryFlagIcon = nullptr;
static bool g_retryFlagValid = false;
static constexpr UINT_PTR kOriginalFlagRetryTimerId = 0xAC3101;
static HWND g_originalFlagRetryTimerWindow = nullptr;
static UINT g_originalFlagRetryDelay = 1000;
static void CALLBACK OriginalFlagRetryTimerProc(HWND hwnd, UINT, UINT_PTR timerId, DWORD) noexcept {
    if (timerId != kOriginalFlagRetryTimerId || hwnd != g_originalFlagRetryTimerWindow)
        return;
    KillTimer(hwnd, timerId);
    g_originalFlagRetryTimerWindow = nullptr;
    g_originalFlagRetryDelay = 5000;
    if (!g_stop) {
        RetryOriginalFlag();
        if (g_retryFlagValid && g_retryFlag.hWnd == hwnd &&
            g_originalFlagRetryDelay >= 5000 && !g_originalFlagRetryTimerWindow)
            ScheduleOriginalFlagRetry(hwnd);
    }
}
static void CancelOriginalFlagRetry(HWND owner) noexcept {
    if (g_originalFlagRetryTimerWindow && owner &&
        owner != g_originalFlagRetryTimerWindow)
        return;
    if (g_originalFlagRetryTimerWindow)
        KillTimer(g_originalFlagRetryTimerWindow, kOriginalFlagRetryTimerId);
    g_originalFlagRetryTimerWindow = nullptr;
    g_originalFlagRetryDelay = 1000;
}
static void ScheduleOriginalFlagRetry(HWND owner) noexcept {
    if (g_stop || !owner || !IsWindow(owner) ||
        GetWindowThreadProcessId(owner, nullptr) != g_workerThreadId.load())
        return;
    if (g_originalFlagRetryTimerWindow == owner)
        return;
    if (g_originalFlagRetryTimerWindow) {
        KillTimer(g_originalFlagRetryTimerWindow, kOriginalFlagRetryTimerId);
        g_originalFlagRetryTimerWindow = nullptr;
    }
    if (SetTimer(owner, kOriginalFlagRetryTimerId, g_originalFlagRetryDelay,
                 OriginalFlagRetryTimerProc)) {
        g_originalFlagRetryTimerWindow = owner;
        Wh_Log(L"Original Action Center tray retry scheduled in %u ms hwnd=%p",
               g_originalFlagRetryDelay, owner);
    } else {
        Wh_Log(L"Original Action Center tray retry timer failed: %lu", GetLastError());
    }
}
static void ClearRetryFlag() noexcept {
    PrivateTrayStateLock stateLock;
    g_retryFlagValid = false;
    if (g_retryFlagIcon) DestroyIcon(g_retryFlagIcon);
    g_retryFlagIcon = nullptr;
    g_retryFlag = {};
}
// Optional interoperability with Windows 8.1 Taskbar Recreation's private
// notification area. Shell_NotifyIcon alone updates Explorer's native tray,
// which that mod hides during integrated takeover. Its private host accepts
// the same pointer-free ManagedShell wire packet used by Shell_NotifyIcon.
// This is deliberately best-effort: if the companion mod isn't active, the
// original Shell_NotifyIcon path remains unchanged.
#pragma pack(push, 4)
struct ACPrivateTrayWireIcon {
    DWORD cbSize, hwnd32, id, flags, callback, icon32;
    WCHAR tip[128];
    DWORD state, stateMask;
    WCHAR info[256];
    DWORD version;
    WCHAR title[64];
    DWORD infoFlags;
    GUID guid;
    DWORD balloonIcon;
};
struct ACPrivateTrayWireData {
    DWORD magic, message;
    ACPrivateTrayWireIcon icon;
};
#pragma pack(pop)
static_assert(offsetof(ACPrivateTrayWireData, icon) == 8,
              "Taskbar Recreation tray wire header");
static_assert(sizeof(ACPrivateTrayWireIcon) == 956,
              "Taskbar Recreation tray wire ABI");

struct ACPrivateTrayBridgeState {
    volatile LONG ready, autoTray, pid;
};
// Windhawk prefixes locally installed mod IDs with "local@". Check both
// that runtime ID and the published ID used by a store-installed copy.
static constexpr PCWSTR kACPrivateTrayBridgeNames[] = {
    L"Local\\windhawk-t81-cni-local@win81-taskbar-recreation",
    L"Local\\windhawk-t81-cni-win81-taskbar-recreation",
};
static HWND g_privateTrayHost = nullptr;
static DWORD g_privateTrayHostPid = 0;
static HWND g_privateTrayOwner = nullptr;
static UINT g_privateTrayIconId = 0;
static bool g_privateTrayRegistered = false;
static DWORD g_privateTrayLastFindFailure = MAXDWORD;
static ULONGLONG g_privateTrayLastFindLogAt = 0;
static HWND g_privateTrayLastFailedHost = nullptr;
static ULONGLONG g_privateTrayVerifyAt = 0;

enum : DWORD {
    AC_PRIVATE_TRAY_FIND_OK = 0,
    AC_PRIVATE_TRAY_FIND_OPEN_MAPPING = 1,
    AC_PRIVATE_TRAY_FIND_MAP_VIEW = 2,
    AC_PRIVATE_TRAY_FIND_NOT_READY = 3,
    AC_PRIVATE_TRAY_FIND_NO_PID = 4,
    AC_PRIVATE_TRAY_FIND_OPEN_PROCESS = 5,
    AC_PRIVATE_TRAY_FIND_PROCESS_EXITED = 6,
    AC_PRIVATE_TRAY_FIND_NO_WINDOW = 7,
};

struct ACPrivateTrayWindowSearch {
    DWORD pid;
    HWND hwnd;
};
static BOOL CALLBACK FindACPrivateTrayWindow(HWND hwnd, LPARAM parameter) {
    auto* search = reinterpret_cast<ACPrivateTrayWindowSearch*>(parameter);
    DWORD pid = 0;
    wchar_t className[64] = {};
    if (GetWindowThreadProcessId(hwnd, &pid) == 0 || pid != search->pid ||
        !GetClassNameW(hwnd, className, ARRAYSIZE(className)) ||
        lstrcmpW(className, L"Shell_TrayWnd") != 0)
        return TRUE;
    search->hwnd = hwnd;
    return FALSE;
}

static HWND FindACPrivateTrayHost(DWORD* hostPid,
                                 DWORD* failureStatus) noexcept {
    if (hostPid)
        *hostPid = 0;
    if (failureStatus)
        *failureStatus = AC_PRIVATE_TRAY_FIND_OK;
    HANDLE mapping = nullptr;
    for (PCWSTR name : kACPrivateTrayBridgeNames) {
        mapping = OpenFileMappingW(FILE_MAP_WRITE, FALSE, name);
        if (mapping)
            break;
    }
    if (!mapping) {
        if (failureStatus)
            *failureStatus = AC_PRIVATE_TRAY_FIND_OPEN_MAPPING;
        return nullptr;
    }
    auto* bridge = static_cast<const ACPrivateTrayBridgeState*>(
        MapViewOfFile(mapping, FILE_MAP_WRITE, 0, 0,
                      sizeof(ACPrivateTrayBridgeState)));
    if (!bridge) {
        if (failureStatus)
            *failureStatus = AC_PRIVATE_TRAY_FIND_MAP_VIEW;
        CloseHandle(mapping);
        return nullptr;
    }
    bool ready = InterlockedCompareExchange(
                     const_cast<volatile LONG*>(&bridge->ready), 0, 0) == 1;
    DWORD pid = (DWORD)InterlockedCompareExchange(
        const_cast<volatile LONG*>(&bridge->pid), 0, 0);
    UnmapViewOfFile(bridge);
    CloseHandle(mapping);
    if (!ready || !pid) {
        if (failureStatus)
            *failureStatus = ready ? AC_PRIVATE_TRAY_FIND_NO_PID
                                   : AC_PRIVATE_TRAY_FIND_NOT_READY;
        return nullptr;
    }
    HANDLE process = OpenProcess(SYNCHRONIZE, FALSE, pid);
    if (!process) {
        if (failureStatus)
            *failureStatus = AC_PRIVATE_TRAY_FIND_OPEN_PROCESS;
        return nullptr;
    }
    bool alive = WaitForSingleObject(process, 0) == WAIT_TIMEOUT;
    CloseHandle(process);
    if (!alive) {
        if (failureStatus)
            *failureStatus = AC_PRIVATE_TRAY_FIND_PROCESS_EXITED;
        return nullptr;
    }
    ACPrivateTrayWindowSearch search{pid, nullptr};
    EnumWindows(FindACPrivateTrayWindow, (LPARAM)&search);
    if (!search.hwnd) {
        if (failureStatus)
            *failureStatus = AC_PRIVATE_TRAY_FIND_NO_WINDOW;
        return nullptr;
    }
    if (hostPid)
        *hostPid = pid;
    return search.hwnd;
}
static const wchar_t* ACPrivateTrayFindFailureName(DWORD status) {
    switch (status) {
        case AC_PRIVATE_TRAY_FIND_OPEN_MAPPING: return L"open-mapping";
        case AC_PRIVATE_TRAY_FIND_MAP_VIEW: return L"map-view";
        case AC_PRIVATE_TRAY_FIND_NOT_READY: return L"bridge-not-ready";
        case AC_PRIVATE_TRAY_FIND_NO_PID: return L"bridge-no-pid";
        case AC_PRIVATE_TRAY_FIND_OPEN_PROCESS: return L"open-process";
        case AC_PRIVATE_TRAY_FIND_PROCESS_EXITED: return L"process-exited";
        case AC_PRIVATE_TRAY_FIND_NO_WINDOW: return L"tray-window-not-found";
        default: return L"unknown";
    }
}

static bool SendACPrivateTrayMessage(HWND host, DWORD operation,
                                     const NOTIFYICONDATAW& source) noexcept {
    if (!host || !IsWindow(host) ||
        (ULONG_PTR)source.hWnd > MAXDWORD ||
        (ULONG_PTR)source.hIcon > MAXDWORD)
        return false;
    ACPrivateTrayWireData wire{};
    wire.magic = 0;
    wire.message = operation;
    auto& icon = wire.icon;
    icon.cbSize = sizeof(icon);
    icon.hwnd32 = (DWORD)(ULONG_PTR)source.hWnd;
    icon.id = source.uID;
    icon.flags = source.uFlags;
    icon.callback = source.uCallbackMessage;
    icon.icon32 = (DWORD)(ULONG_PTR)source.hIcon;
    icon.state = source.dwState;
    icon.stateMask = source.dwStateMask;
    icon.version = source.uVersion;
    icon.infoFlags = source.dwInfoFlags;
    icon.balloonIcon = (DWORD)(ULONG_PTR)source.hBalloonIcon;
    if (source.uFlags & NIF_TIP)
        StringCchCopyW(icon.tip, ARRAYSIZE(icon.tip), source.szTip);
    if (source.uFlags & NIF_INFO) {
        StringCchCopyW(icon.info, ARRAYSIZE(icon.info), source.szInfo);
        StringCchCopyW(icon.title, ARRAYSIZE(icon.title), source.szInfoTitle);
    }
    if (source.uFlags & NIF_GUID)
        icon.guid = source.guidItem;
    COPYDATASTRUCT copy{};
    copy.dwData = 1;
    copy.cbData = sizeof(wire);
    copy.lpData = &wire;
    DWORD_PTR response = 0;
    return SendMessageTimeoutW(host, WM_COPYDATA, 0, (LPARAM)&copy,
                               SMTO_ABORTIFHUNG | SMTO_BLOCK, 500,
                               &response) != 0 && response != 0;
}

static NOTIFYICONDATAW PrivateTrayFlagData() noexcept {
    NOTIFYICONDATAW data{};
    data.cbSize = sizeof(data);
    data.hWnd = g_retryFlag.hWnd;
    data.uID = g_retryFlag.uID;
    data.uFlags = NIF_GUID | NIF_ICON | NIF_MESSAGE | NIF_TIP;
    data.guidItem = kFlagGuid;
    data.hIcon = g_retryFlagIcon;
    data.uCallbackMessage = g_retryFlag.uCallbackMessage;
    StringCchCopyW(data.szTip, ARRAYSIZE(data.szTip), g_retryFlag.szTip);
    return data;
}

static void EnsurePrivateTrayFlag() noexcept {
    PrivateTrayStateLock stateLock;
    if (!g_retryFlagValid || !IsWindow(g_retryFlag.hWnd) || !g_retryFlagIcon)
        return;
    DWORD pid = 0, findFailure = AC_PRIVATE_TRAY_FIND_OK;
    HWND host = FindACPrivateTrayHost(&pid, &findFailure);
    if (!host) {
        const ULONGLONG now = GetTickCount64();
        if (g_privateTrayLastFindFailure != findFailure ||
            now - g_privateTrayLastFindLogAt >= 5000) {
            Wh_Log(L"Action Center private tray discovery failed stage=%ls (%lu); retrying pid=%lu owner=%p",
                   ACPrivateTrayFindFailureName(findFailure), findFailure,
                   GetCurrentProcessId(), g_retryFlag.hWnd);
            g_privateTrayLastFindFailure = findFailure;
            g_privateTrayLastFindLogAt = now;
        }
        return;
    }
    if (g_privateTrayLastFindFailure != AC_PRIVATE_TRAY_FIND_OK) {
        Wh_Log(L"Action Center private tray bridge ready pid=%lu host=%p",
               pid, host);
        g_privateTrayLastFindFailure = AC_PRIVATE_TRAY_FIND_OK;
        g_privateTrayLastFindLogAt = 0;
    }
    const bool sameHost = host == g_privateTrayHost &&
                          pid == g_privateTrayHostPid &&
                          g_privateTrayRegistered;
    const bool forcedReplay = Recreation::g_privateTrayReplayRequested.exchange(
        false, std::memory_order_acq_rel);
    NOTIFYICONDATAW data = PrivateTrayFlagData();
    if (sameHost && !forcedReplay) {
        if (!g_privateTrayVerifyAt || GetTickCount64() < g_privateTrayVerifyAt)
            return;
        // Match the referenced recovery mod's post-replay verification: a
        // NIM_MODIFY accepted by the private host proves that its icon model
        // still contains this GUID. If not, fall through to an idempotent ADD.
        if (SendACPrivateTrayMessage(host, NIM_MODIFY, data)) {
            g_privateTrayVerifyAt = 0;
            Wh_Log(L"Action Center icon verified in recreated notification area host=%p",
                   host);
            return;
        }
        Wh_Log(L"Action Center icon missing from recreated notification area; replaying ADD");
        g_privateTrayRegistered = false;
    }
    if (sameHost)
        g_privateTrayRegistered = false;
    if (!SendACPrivateTrayMessage(host, NIM_ADD, data)) {
        if (g_privateTrayLastFailedHost != host) {
            Wh_Log(L"Could not mirror Action Center icon to private tray host=%p error=%lu",
                   host, GetLastError());
            g_privateTrayLastFailedHost = host;
        }
        return;
    }
    g_privateTrayLastFailedHost = nullptr;
    g_privateTrayHost = host;
    g_privateTrayHostPid = pid;
    g_privateTrayOwner = data.hWnd;
    g_privateTrayIconId = data.uID;
    g_privateTrayRegistered = true;
    g_privateTrayVerifyAt = GetTickCount64() + 3000;
    if (g_trayVersion) {
        data.uFlags = NIF_GUID;
        data.uVersion = g_trayVersion;
        SendACPrivateTrayMessage(host, NIM_SETVERSION, data);
    }
    Wh_Log(L"Action Center icon mirrored to recreated notification area host=%p pid=%lu",
           host, pid);
}

static void MirrorPrivateTrayOperation(DWORD operation,
                                       const NOTIFYICONDATAW* source) noexcept {
    PrivateTrayStateLock stateLock;
    if (operation == NIM_DELETE) {
        if (!g_privateTrayRegistered || !g_privateTrayHost)
            return;
        NOTIFYICONDATAW data{};
        data.cbSize = sizeof(data);
        data.hWnd = source ? source->hWnd : g_privateTrayOwner;
        data.uID = source ? source->uID : g_privateTrayIconId;
        data.uFlags = NIF_GUID;
        data.guidItem = kFlagGuid;
        if (SendACPrivateTrayMessage(g_privateTrayHost, NIM_DELETE, data)) {
            g_privateTrayRegistered = false;
            g_privateTrayHost = nullptr;
            g_privateTrayHostPid = 0;
            g_privateTrayOwner = nullptr;
            g_privateTrayIconId = 0;
            g_privateTrayVerifyAt = 0;
        }
        return;
    }
    EnsurePrivateTrayFlag();
    if (!g_privateTrayRegistered || !source ||
        !IsWindow(g_privateTrayHost))
        return;
    if (operation == NIM_ADD || operation == NIM_MODIFY ||
        operation == NIM_SETVERSION) {
        NOTIFYICONDATAW data = *source;
        data.cbSize = sizeof(data);
        data.hWnd = g_retryFlag.hWnd;
        data.uID = g_retryFlag.uID;
        data.uFlags |= NIF_GUID;
        data.guidItem = kFlagGuid;
        SendACPrivateTrayMessage(g_privateTrayHost, operation, data);
        if (operation == NIM_SETVERSION)
            g_trayVersion = source->uVersion;
    }
}

static void RemovePrivateTrayFlag() noexcept {
    PrivateTrayStateLock stateLock;
    if (!g_privateTrayRegistered)
        return;
    NOTIFYICONDATAW data{};
    data.cbSize = sizeof(data);
    data.hWnd = g_privateTrayOwner;
    data.uID = g_privateTrayIconId;
    data.uFlags = NIF_GUID;
    data.guidItem = kFlagGuid;
    MirrorPrivateTrayOperation(NIM_DELETE, &data);
}

static decltype(&Shell_NotifyIconW) g_originalNotify = nullptr;
static BOOL WINAPI TrackTrayIcon(DWORD operation, PNOTIFYICONDATAW data) noexcept {
    // Capture failed ADDs too: the legacy host may not try again after logon.
    if (data && data->cbSize >= sizeof(NOTIFYICONDATAW) &&
        GetCurrentThreadId() == g_workerThreadId.load() && data->uID == 0x7B &&
        (data->uFlags & NIF_GUID) && IsEqualGUID(data->guidItem, kFlagGuid)) {
        PrivateTrayStateLock stateLock;
        if (operation == NIM_ADD) {
            ClearRetryFlag();
            g_retryFlag = *data;
            g_retryFlagIcon = data->hIcon ? CopyIcon(data->hIcon) : nullptr;
            g_retryFlag.hIcon = g_retryFlagIcon;
            g_retryFlagValid = g_retryFlagIcon != nullptr;
            if (g_retryFlagValid)
                g_restartOriginalSession.store(false, std::memory_order_release);
        } else if (operation == NIM_DELETE) {
            Wh_Log(L"Action Center tray icon snapshot deleted by component pid=%lu owner=%p",
                   GetCurrentProcessId(), data->hWnd);
            ClearRetryFlag();
        } else if (operation == NIM_MODIFY && g_retryFlagValid) {
            if ((data->uFlags & NIF_ICON) && data->hIcon) {
                HICON copy = CopyIcon(data->hIcon);
                if (copy) {
                    DestroyIcon(g_retryFlagIcon);
                    g_retryFlag.hIcon = g_retryFlagIcon = copy;
                }
            }
            if (data->uFlags & NIF_TIP)
                wcsncpy_s(g_retryFlag.szTip, data->szTip, _TRUNCATE);
        }
    }
    if (data && data->cbSize >= sizeof(NOTIFYICONDATAW) &&
        GetCurrentThreadId() == g_workerThreadId.load() && data->uID == 0x7B &&
        (data->uFlags & NIF_GUID) && IsEqualGUID(data->guidItem, kFlagGuid))
        EnsurePrivateTrayRecoveryWatcher();
    BOOL result = g_originalNotify(operation, data);
    DWORD error = GetLastError();
    if (data && data->cbSize >= sizeof(NOTIFYICONDATAW) &&
        GetCurrentThreadId() == g_workerThreadId.load() && data->uID == 0x7B &&
        (data->uFlags & NIF_GUID) && IsEqualGUID(data->guidItem, kFlagGuid)) {
        if (result && (operation == NIM_ADD || operation == NIM_MODIFY)) {
            CancelOriginalFlagRetry();
        } else if (operation == NIM_DELETE) {
            CancelOriginalFlagRetry();
        } else if (!result && operation == NIM_ADD && g_retryFlagValid) {
            ScheduleOriginalFlagRetry(data->hWnd);
        }
    }
    if (result && data && data->cbSize >= sizeof(NOTIFYICONDATAW) &&
        GetCurrentThreadId() == g_workerThreadId.load() && data->uID == 0x7B &&
        (data->uFlags & NIF_GUID) && IsEqualGUID(data->guidItem, kFlagGuid)) {
        if (operation == NIM_ADD) {
            if (GetWindowThreadProcessId(data->hWnd, nullptr) == GetCurrentThreadId()) {
                g_trayCallbackWindow = data->hWnd;
                g_trayCallbackMessage = data->uCallbackMessage;
                {
                    PrivateTrayStateLock stateLock;
                    g_trayVersion = 0;
                }
                bool installed =
                    SetWindowSubclass(data->hWnd, TraySubclass, kTraySubclassId, 0) != FALSE;
                Wh_Log(L"Tray callback subclass installed=%d hwnd=%p", installed, data->hWnd);
                if (!installed)
                    g_trayCallbackWindow = nullptr;
            }
        } else if (operation == NIM_SETVERSION) {
            PrivateTrayStateLock stateLock;
            g_trayVersion = data->uVersion;
        } else if (operation == NIM_DELETE) {
            if (g_trayCallbackWindow == data->hWnd) {
                RemoveWindowSubclass(data->hWnd, TraySubclass, kTraySubclassId);
                g_trayCallbackWindow = nullptr;
            }
        }
        if ((operation == NIM_ADD || operation == NIM_MODIFY) && (data->uFlags & NIF_TIP) &&
            !g_writingHealthTooltip) {
            wcsncpy_s(g_nativeTooltip, data->szTip, _TRUNCATE);
        }
    }
    if (data && data->cbSize >= sizeof(NOTIFYICONDATAW) &&
        GetCurrentThreadId() == g_workerThreadId.load() && data->uID == 0x7B &&
        (data->uFlags & NIF_GUID) && IsEqualGUID(data->guidItem, kFlagGuid)) {
        // Mirror even when the native Shell call failed: integrated takeover
        // intentionally hides that native notification area.
        MirrorPrivateTrayOperation(operation, data);
        WakePrivateTrayRecovery();
    }
    SetLastError(error);
    return result;
}

// Called only by the original component owner thread. GUID never changes.
static void RetryOriginalFlag() noexcept {
    PrivateTrayStateLock stateLock;
    if (!g_retryFlagValid || !IsWindow(g_retryFlag.hWnd)) return;
    // The recreated tray can start after this component. Re-publish once per
    // private-host lifetime, independently of native Shell_NotifyIcon status.
    EnsurePrivateTrayFlag();
    NOTIFYICONDATAW probe = {};
    probe.cbSize = sizeof(probe);
    probe.hWnd = g_retryFlag.hWnd;
    probe.uID = g_retryFlag.uID;
    probe.uFlags = NIF_GUID;
    probe.guidItem = kFlagGuid;
    if (g_originalNotify(NIM_MODIFY, &probe)) {
        CancelOriginalFlagRetry(g_retryFlag.hWnd);
        return;
    }
    if (!FindWindowW(L"Shell_TrayWnd", nullptr)) return;
    // Bypass capture while publishing our owned snapshot; TrackTrayIcon must
    // still install the callback subclass on a successful recovered ADD.
    NOTIFYICONDATAW retry = g_retryFlag;
    HICON icon = retry.hIcon ? CopyIcon(retry.hIcon) : nullptr;
    if (!icon) return;
    retry.hIcon = icon;
    BOOL added = TrackTrayIcon(NIM_ADD, &retry);
    DestroyIcon(icon);
    if (added) {
        NOTIFYICONDATAW version = probe;
        version.uVersion = NOTIFYICON_VERSION_4;
        TrackTrayIcon(NIM_SETVERSION, &version);
        Wh_Log(L"Original Action Center icon recovered (same GUID)");
    }
}

// Private-tray recovery uses fast event wake-ups plus a conservative one-second
// fallback poll so a replacement host is found even when no broadcast arrives.
// Technical reason: a taskbar restart can replace the bridge PID/HWND after this
// mod has mirrored to the old host; TaskbarCreated may arrive before the new
// bridge is ready (or not reach this owner). Waiting only on the event would then
// leave the cached private-host registration stale indefinitely. Re-discovering
// at 1 s checks the bridge's published ready/PID and finds the new Shell_TrayWnd;
// the interval bounds the OpenFileMapping/OpenProcess/EnumWindows fallback cost.
static DWORD WINAPI PrivateTrayRecoveryProc(LPVOID) noexcept {
    Wh_Log(L"Action Center private tray recovery watcher started pid=%lu",
           GetCurrentProcessId());
    while (!g_stop && !g_privateTrayRecoveryStop.load(std::memory_order_acquire)) {
        if (!g_privateTrayRecoveryWakeEvent)
            break;
        DWORD wait = WaitForSingleObject(g_privateTrayRecoveryWakeEvent, 1000);
        if (g_stop || g_privateTrayRecoveryStop.load(std::memory_order_acquire))
            break;
        if (wait != WAIT_OBJECT_0 && wait != WAIT_TIMEOUT) {
            Wh_Log(L"Action Center private tray watcher wait failed error=%lu",
                   GetLastError());
            break;
        }
        bool haveSnapshot = false;
        HWND owner = nullptr;
        {
            PrivateTrayStateLock stateLock;
            haveSnapshot = g_retryFlagValid && g_retryFlagIcon;
            owner = g_retryFlag.hWnd;
        }
        if (!haveSnapshot)
            continue;
        if (!IsWindow(owner)) {
            if (!g_restartOriginalSession.exchange(true, std::memory_order_acq_rel)) {
                Wh_Log(L"Action Center tray owner HWND became invalid after a tray event; requesting a fresh original session owner=%p pid=%lu",
                       owner, GetCurrentProcessId());
                DWORD workerTid = g_workerThreadId.load(std::memory_order_acquire);
                if (workerTid)
                    PostThreadMessageW(workerTid, WM_NULL, 0, 0);
            }
            continue;
        }
        EnsurePrivateTrayFlag();
    }
    Wh_Log(L"Action Center private tray recovery watcher stopped pid=%lu",
           GetCurrentProcessId());
    return 0;
}

static void EnsurePrivateTrayRecoveryWatcher() noexcept {
    PrivateTrayStateLock stateLock;
    if (g_stop || !g_retryFlagValid || !g_privateTrayRecoveryWakeEvent ||
        g_privateTrayRecoveryThread)
        return;
    g_privateTrayRecoveryStop.store(false, std::memory_order_release);
    g_privateTrayRecoveryThread = CreateThread(
        nullptr, 0, PrivateTrayRecoveryProc, nullptr, 0, nullptr);
    if (!g_privateTrayRecoveryThread) {
        Wh_Log(L"Private tray recovery watcher creation failed: %lu", GetLastError());
        return;
    }
    Wh_Log(L"Action Center private tray recovery watcher armed pid=%lu",
           GetCurrentProcessId());
}

// RAII closes the original session before its COM references are released.
class TraySession final {
    IActionCenterTrayHost *host_;
    bool started_ = false;

  public:
    explicit TraySession(IActionCenterTrayHost *host) noexcept : host_(host) {}
    TraySession(const TraySession &) = delete;
    TraySession &operator=(const TraySession &) = delete;
    void Started() noexcept { started_ = true; }
    ~TraySession() noexcept {
        if (started_) {
            try {
                host_->Stop();
            } catch (...) {
                Wh_Log(L"Original Action Center Stop raised a C++ exception");
            }
        }
        CancelOriginalFlagRetry();
        RemovePrivateTrayFlag();
        ClearRetryFlag();
        UninstallFlyoutLifecycleHook();
    }
};

class ComApartment final {
    HRESULT result_;

  public:
    ComApartment() noexcept : result_(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED)) {}
    ~ComApartment() noexcept {
        if (SUCCEEDED(result_))
            CoUninitialize();
    }
    ComApartment(const ComApartment &) = delete;
    ComApartment &operator=(const ComApartment &) = delete;
    bool Ready() const noexcept { return SUCCEEDED(result_); }
};

// Documented modern WSC supplement. It does not fabricate legacy provider
// objects, alter security settings, or claim that unknown means healthy.
static bool g_modernHealthStatus = true;
struct ModernHealth {
    unsigned poor = 0;
    unsigned unknown = 0;
};
static int ClassifyHealth(HRESULT hr, WSC_SECURITY_PROVIDER_HEALTH value) noexcept {
    if (hr != S_OK)
        return -1; // S_FALSE is not successful provider evidence.
    if (value == WSC_SECURITY_PROVIDER_HEALTH_POOR)
        return 1;
    if (value == WSC_SECURITY_PROVIDER_HEALTH_GOOD)
        return 0;
    return -1;
}
static ModernHealth ReadModernHealth() noexcept {
    ModernHealth result;
    const DWORD providers[] = {WSC_SECURITY_PROVIDER_FIREWALL, WSC_SECURITY_PROVIDER_ANTIVIRUS};
    static HRESULT previousHr[2] = {E_PENDING, E_PENDING};
    static int previousState[2] = {-2, -2};
    for (unsigned i = 0; i < ARRAYSIZE(providers); ++i) {
        WSC_SECURITY_PROVIDER_HEALTH value = WSC_SECURITY_PROVIDER_HEALTH_NOTMONITORED;
        HRESULT hr = WscGetSecurityProviderHealth(providers[i], &value);
        int state = ClassifyHealth(hr, value);
        if (previousHr[i] != hr || previousState[i] != state) {
            Wh_Log(
                L"WSC provider=%s hr=0x%08lX rawHealth=%d classification=%d (unknown=-1 good=0 problem=1)",
                i ? L"antivirus" : L"firewall", static_cast<unsigned long>(hr),
                static_cast<int>(value), state);
            previousHr[i] = hr;
            previousState[i] = state;
        }
        if (state > 0)
            result.poor |= 1u << i;
        if (state < 0)
            result.unknown |= 1u << i;
    }
    return result;
}
static void PollModernHealth() noexcept {
    if (!g_modernHealthStatus || !g_trayCallbackWindow)
        return;
    ModernHealth state = ReadModernHealth();
    static unsigned previous = ~0u;
    unsigned signature = state.poor | (state.unknown << 8);
    if (signature != previous) {
        Wh_Log(L"Modern security status: poorMask=%u unknownMask=%u (firewall=1 antivirus=2)",
               state.poor, state.unknown);
        previous = signature;
    }
    const LANGID locales[] = {0x409, 0x410, 0x40A, 0x40C, 0x419, 0x816,
                              0x407, 0x413, 0x415, 0x418, 0x41F};
    auto *pack = Recreation::FindLocalePack(locales[::AC3LocaleIndex()]);
    NOTIFYICONDATAW data = {sizeof(data)};
    data.hWnd = g_trayCallbackWindow;
    data.uID = 0x7B;
    data.guidItem = kFlagGuid;
    data.uFlags = NIF_GUID | NIF_TIP;
    if (state.poor || state.unknown) {
        // Keep the original flyout untouched. Modern findings are additional
        // tooltip evidence; unavailable legacy providers are never stubbed.
        const wchar_t *firewall =
            state.poor & 1 ? pack->strings[Recreation::STR_MSG_FIREWALL] : L"";
        const wchar_t *antivirus =
            state.poor & 2 ? pack->strings[Recreation::STR_MSG_ANTIVIRUS] : L"";
        const wchar_t *unknown =
            state.unknown ? ::GeneratedMui::Lookup(1, ::AC3LocaleIndex()) : L"";
        _snwprintf_s(data.szTip, ARRAYSIZE(data.szTip), _TRUNCATE, L"%s\n%s%s%s%s%s",
                     pack->strings[Recreation::STR_ACTION_CENTER_TITLE], firewall,
                     *firewall && *antivirus ? L"\n" : L"", antivirus,
                     (*firewall || *antivirus) && *unknown ? L"\n" : L"", unknown);
    } else {
        // Both modern categories are good; do not infer that all legacy
        // maintenance checks are good. Restore the component's own tooltip.
        wcsncpy_s(data.szTip, g_nativeTooltip, _TRUNCATE);
    }
    struct WritingGuard {
        WritingGuard() noexcept { g_writingHealthTooltip = true; }
        ~WritingGuard() noexcept { g_writingHealthTooltip = false; }
    } guard;
    if (!Shell_NotifyIconW(NIM_MODIFY, &data)) {
        Wh_Log(L"Modern status tooltip update failed: hwnd=%p error=%lu; retry at next poll",
               data.hWnd, GetLastError());
    }
}

// ---------------------------------------------------------------------------
// Worker thread: owns the COM object and its message window
// ---------------------------------------------------------------------------

using DllGetClassObject_t = HRESULT(STDAPICALLTYPE *)(REFCLSID, REFIID, LPVOID *);

static void RunMain() {
    Wh_Log(L"Original startup: worker pid=%lu; checking desktop shell owner",
           GetCurrentProcessId());
    if (!WaitForShell() || g_stop) {
        HWND shell = GetShellWindow();
        HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
        DWORD shellPid = 0, trayPid = 0;
        if (shell)
            GetWindowThreadProcessId(shell, &shellPid);
        if (tray)
            GetWindowThreadProcessId(tray, &trayPid);
        Wh_Log(
            L"Original startup skipped: thisPid=%lu desktopPid=%lu taskbarPid=%lu stop=%d; CPL remains available",
            GetCurrentProcessId(), shellPid, trayPid, static_cast<int>(g_stop.load()));
        return;
    }
    std::wstring dir = GetDataDir();
    if (dir.empty()) {
        Wh_Log(L"Original startup failed: private storage unavailable error=%lu", GetLastError());
        return;
    }
    Wh_Log(L"Original startup: storage=%s", dir.c_str());
    StorageSetupLock setupLock(dir);
    if (!setupLock.valid())
        return;
    int directoryResult = SHCreateDirectoryExW(nullptr, (dir + L"\\en-US").c_str(), nullptr);
    if (directoryResult != ERROR_SUCCESS && directoryResult != ERROR_ALREADY_EXISTS) {
        Wh_Log(L"MUI directory creation failed: path=%s error=%d", dir.c_str(), directoryResult);
        return;
    }

    for (const Asset &asset : kAssets) {
        if (g_stop)
            return;
        if (!EnsureAsset(dir, asset) && asset.required)
            return;
    }

    auto mui = ::GeneratedMui::Build(::AC3LocaleIndex());
    std::wstring muiPath = dir + L"\\en-US\\ActionCenter.dll.mui";
    std::vector<BYTE> existing;
    if (!ReadWholeFile(muiPath, existing) || existing != mui) {
        if (!WriteFileAtomic(muiPath, mui)) {
            Wh_Log(L"Generated MUI write failed: path=%s error=%lu", muiPath.c_str(),
                   GetLastError());
            return;
        }
    }
    HMODULE resources = LoadLibraryExW(muiPath.c_str(), nullptr,
                                       LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE);
    if (!resources) {
        DWORD mappingError = GetLastError();
        resources = LoadLibraryExW(muiPath.c_str(), nullptr, LOAD_LIBRARY_AS_DATAFILE);
        Wh_Log(L"MUI mapping retry: initialError=%lu module=%p retryError=%lu", mappingError,
               resources, resources ? ERROR_SUCCESS : GetLastError());
    }
    if (!resources) {
        Wh_Log(L"Generated resource map failed: %lu", GetLastError());
        return;
    }
    // Resource pointers can be retained by the external server: keep mapping
    // until Explorer exits, just like the deliberately retained legacy server.
    g_generatedResources = resources;
    setupLock.release();
    Wh_Log(L"Generated localized resources ready (%s)", ::AC3LanguageCode(::AC3LocaleIndex()));
    // The selected translation is carried by the pinned en-US MUI fallback.
    ULONG languageCount = 0;
    SetThreadPreferredUILanguages(MUI_LANGUAGE_NAME, L"en-US\0", &languageCount);
    if (!WaitForShell() || g_stop)
        return;

    std::wstring dllPath = dir + L"\\ActionCenter.dll";

    ScopedHelperRegistration registration;
    if (!registration.Register(dllPath)) {
        Wh_Log(L"Could not register the helper COM factory in memory");
        return;
    }

    HMODULE module = LoadLibraryExW(
        dllPath.c_str(), nullptr, LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"LoadLibrary failed (error %lu)", GetLastError());
        return;
    }
    // The module is intentionally not freed: it may still own timers/threads
    // when the mod is disabled, and leaving it mapped is harmless.

    auto getClassObject =
        reinterpret_cast<DllGetClassObject_t>(GetProcAddress(module, "DllGetClassObject"));
    if (!getClassObject)
        return;

    g_actionCenterModule = module;

    ComPtr<IClassFactory> factory;
    HRESULT hr = getClassObject(CLSID_ActionCenterTray, kIidClassFactory,
                                reinterpret_cast<void **>(factory.put()));
    if (FAILED(hr)) {
        Wh_Log(L"DllGetClassObject failed: 0x%08X", static_cast<unsigned>(hr));
        return;
    }

    ComPtr<IActionCenterTrayHost> host;
    hr = factory->CreateInstance(nullptr, IID_ActionCenterTrayHost,
                                 reinterpret_cast<void **>(host.put()));
    if (FAILED(hr)) {
        Wh_Log(L"CreateInstance failed: 0x%08X", static_cast<unsigned>(hr));
        return;
    }

    TraySession session(host.get());

    // Install before Start: ActionCenter may create the first flyout quickly.
    if (!InstallFlyoutLifecycleHook()) {
        Wh_Log(L"Flyout toggle workaround unavailable; normal Action Center behavior remains");
    }

    DWORD result = 0;
    {
        struct DelayReadScope {
            DelayReadScope() noexcept { g_noDelayThreadId = GetCurrentThreadId(); }
            ~DelayReadScope() noexcept { g_noDelayThreadId = 0; }
        } delay;
        hr = host->Start(nullptr, nullptr, &result);
    }
    if (FAILED(hr)) {
        Wh_Log(L"Start failed: 0x%08X", static_cast<unsigned>(hr));
        UninstallFlyoutLifecycleHook();
        return;
    }
    session.Started();
    Wh_Log(L"Original Action Center session started");
    // Keep a slower owner-thread fallback as well as TaskbarCreated: native
    // tray registration can be lost during Explorer recovery without a usable
    // callback, and RetryOriginalFlag checks NIM_MODIFY before re-adding. The
    // 3 s cadence limits redundant Shell calls while bounding recovery latency.
    ULONGLONG nextTrayRetry = 0;
    ULONGLONG nextHealthPoll = GetTickCount64();
    while (!g_stop) {
        if (g_restartOriginalSession.load(std::memory_order_acquire)) {
            Wh_Log(L"Original Action Center owner HWND is gone; rebuilding the original session");
            break;
        }
        const ULONGLONG now = GetTickCount64();
        if (now >= nextTrayRetry) {
            RetryOriginalFlag();
            nextTrayRetry = GetTickCount64() + 3000;
        }
        if (g_modernHealthStatus && now >= nextHealthPoll) {
            if (g_trayCallbackWindow) PollModernHealth();
            nextHealthPoll = GetTickCount64() + 30000;
        }
        const bool visible = g_visibilityHook && TrackedFlyoutVisible();
        if (visible) PollVisibleFlyoutMouse();
        DWORD delay = WorkerWaitMilliseconds(visible, g_modernHealthStatus,
                                              GetTickCount64(), nextHealthPoll);
        const ULONGLONG retryNow = GetTickCount64();
        const DWORD retryDelay = nextTrayRetry > retryNow
            ? static_cast<DWORD>(nextTrayRetry - retryNow) : 0;
        if (delay > retryDelay)
            delay = retryDelay;
        const DWORD result = MsgWaitForMultipleObjectsEx(1, &g_stopEvent, delay,
                                                         QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (result == WAIT_OBJECT_0) break;
        if (result == WAIT_FAILED) {
            Wh_Log(L"Original worker message wait failed: %lu", GetLastError());
            break;
        }
        MSG msg;
        while (!g_stop && PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) { g_stop = true; break; }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    // TraySession stops the host and removes callbacks on this owner thread.
    // host, factory and the memory registration are released by their destructors.
}

static DWORD WINAPI WorkerProc(LPVOID) noexcept {
    g_workerThreadId = GetCurrentThreadId();
    ComApartment apartment;
    if (!apartment.Ready()) {
        Wh_Log(L"Original Action Center COM apartment could not be initialized");
        return 1;
    }
    while (!g_stop) {
        try {
            RunMain();
        } catch (const std::exception &error) {
            Wh_Log(L"Original Action Center worker exception: %S", error.what());
        } catch (...) {
            Wh_Log(L"Original Action Center worker exception");
        }
        if (g_stop ||
            !g_restartOriginalSession.exchange(false, std::memory_order_acq_rel))
            break;
        Wh_Log(L"Restarting original Action Center session after owner-window loss");
        if (g_stopEvent && WaitForSingleObject(g_stopEvent, 1000) == WAIT_OBJECT_0)
            break;
    }
    g_workerThreadId = 0;
    return 0;
}

// ---------------------------------------------------------------------------
// Windhawk entry points
// ---------------------------------------------------------------------------

static void LoadSettings() {
    PCWSTR style = Wh_GetStringSetting(L"iconStyle");
    g_useWin7Icons = !(style && wcscmp(style, L"windows81") == 0);
    Wh_FreeStringSetting(style);
}

using LoadStringFn = int(WINAPI *)(HINSTANCE, UINT, LPWSTR, int);
static LoadStringFn originalLoadString = nullptr;
static int WINAPI LocalizedLoadString(HINSTANCE m, UINT id, LPWSTR out, int capacity) {
    HMODULE translated = g_generatedResources.load();
    if (translated && m == g_actionCenterModule.load()) {
        int n = originalLoadString(translated, id, out, capacity);
        if (n)
            return n;
    }
    return originalLoadString(m, id, out, capacity);
}
using LoadMenuFn = HMENU(WINAPI *)(HINSTANCE, LPCWSTR);
static LoadMenuFn originalLoadMenu = nullptr;
static HMENU WINAPI LocalizedLoadMenu(HINSTANCE m, LPCWSTR name) {
    HMODULE translated = g_generatedResources.load();
    if (translated && m == g_actionCenterModule.load() && IS_INTRESOURCE(name) &&
        LOWORD((ULONG_PTR)name) == 300)
        return originalLoadMenu(translated, name);
    return originalLoadMenu(m, name);
}
using FormatMessageFn = DWORD(WINAPI *)(DWORD, LPCVOID, DWORD, DWORD, LPWSTR, DWORD, va_list *);
static FormatMessageFn originalFormatMessage = nullptr;
static DWORD WINAPI LocalizedFormatMessage(DWORD flags, LPCVOID source, DWORD id, DWORD lang,
                                           LPWSTR out, DWORD size, va_list *args) {
    HMODULE translated = g_generatedResources.load();
    if (translated && (flags & FORMAT_MESSAGE_FROM_HMODULE) &&
        source == g_actionCenterModule.load()) {
        for (auto &entry : ::kMessages)
            if (entry.id == id)
                return originalFormatMessage(flags, translated, id, 0x409, out, size, args);
    }
    return originalFormatMessage(flags, source, id, lang, out, size, args);
}
static bool InstallLocalizedResources() {
    return Wh_SetFunctionHook((void *)LoadStringW, (void *)LocalizedLoadString,
                              (void **)&originalLoadString) &&
           Wh_SetFunctionHook((void *)LoadMenuW, (void *)LocalizedLoadMenu,
                              (void **)&originalLoadMenu) &&
           Wh_SetFunctionHook((void *)FormatMessageW, (void *)LocalizedFormatMessage,
                              (void **)&originalFormatMessage);
}

BOOL Wh_ModInit() {
    Wh_Log(L"Original input: event-tracked visibility; no global low-level mouse hook");
    if (!Wh_SetFunctionHook(reinterpret_cast<void *>(ShellExecuteExW),
                            reinterpret_cast<void *>(RecoveryShellExecuteEx),
                            reinterpret_cast<void **>(&g_nativeShellExecuteEx)))
        return FALSE;
    Wh_Log(L"Original startup: installing resource hooks");
    if (!InstallLocalizedResources()) {
        Wh_Log(L"Original startup: resource hook installation FAILED");
        return FALSE;
    }
    Wh_Log(L"Original startup: installing notification hook");
    if (!Wh_SetFunctionHook(reinterpret_cast<void *>(Shell_NotifyIconW),
                            reinterpret_cast<void *>(TrackTrayIcon),
                            reinterpret_cast<void **>(&g_originalNotify)))
        return FALSE;
    Wh_Log(L"Original startup: notification hook ready; loading settings and storage path");
    g_modernHealthStatus = Wh_GetIntSetting(L"modernHealthStatus") != 0;
    LoadSettings();
    std::wstring dir = GetDataDir();
    if (!dir.empty())
        g_actionCenterPath = dir + L"\\ActionCenter.dll";
    if (g_useWin7Icons && !InstallFlyoutIconHooks()) {
        Wh_Log(L"Could not install the flyout icon hooks; the flyout keeps the white flag");
    }
    HMODULE shlwapi = GetModuleHandleW(L"shlwapi.dll");
    void *target =
        shlwapi ? reinterpret_cast<void *>(GetProcAddress(shlwapi, "SHRegGetValueW")) : nullptr;
    if (!target || !Wh_SetFunctionHook(target, reinterpret_cast<void *>(SHRegGetValueW_Hook),
                                       reinterpret_cast<void **>(&g_origSHRegGetValueW))) {
        Wh_Log(L"Could not hook SHRegGetValueW");
        return FALSE;
    }
    if (!InitializeCriticalSectionEx(&g_privateTrayStateLock, 0, 0)) {
        Wh_Log(L"Private tray recovery lock initialization failed: %lu", GetLastError());
        return FALSE;
    }
    g_privateTrayStateLockReady = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    g_stop = false;
    g_originalFlagRetryTimerWindow = nullptr;
    g_originalFlagRetryDelay = 1000;
    g_restartOriginalSession.store(false, std::memory_order_release);
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) {
        Wh_Log(L"Original worker stop-event creation failed: %lu", GetLastError());
        return;
    }
    g_privateTrayRecoveryStop = false;
    g_privateTrayRecoveryWakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_privateTrayRecoveryWakeEvent)
        Wh_Log(L"Private tray recovery wake-event creation failed: %lu", GetLastError());
    Wh_Log(L"Original startup: creating worker pid=%lu", GetCurrentProcessId());
    g_worker = CreateThread(nullptr, 0, WorkerProc, nullptr, 0, nullptr);
    if (!g_worker)
        Wh_Log(L"Original Action Center worker creation failed: %lu", GetLastError());
}

BOOL Wh_ModSettingsChanged(BOOL *bReload) {
    *bReload = TRUE; // the icon is created once, so reload the mod
    return TRUE;
}

void Wh_ModUninit() {
    g_stop = true;
    HANDLE recoveryThread = nullptr;
    {
        PrivateTrayStateLock stateLock;
        g_privateTrayRecoveryStop = true;
        WakePrivateTrayRecovery();
        recoveryThread = g_privateTrayRecoveryThread;
        g_privateTrayRecoveryThread = nullptr;
    }
    if (g_stopEvent) SetEvent(g_stopEvent);
    if (recoveryThread) {
        WaitForSingleObject(recoveryThread, INFINITE);
        CloseHandle(recoveryThread);
    }
    if (g_worker) {
        WaitForSingleObject(g_worker, INFINITE);
        CloseHandle(g_worker);
        g_worker = nullptr;
    }
    if (g_privateTrayRecoveryWakeEvent) {
        CloseHandle(g_privateTrayRecoveryWakeEvent);
        g_privateTrayRecoveryWakeEvent = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
    if (g_privateTrayStateLockReady) {
        DeleteCriticalSection(&g_privateTrayStateLock);
        g_privateTrayStateLockReady = false;
    }
}
} // namespace Original

// Check the PROCESS architecture: native ARM64 Explorer cannot load the
// downloaded AMD64 DLL. Unknown detection fails closed to the recreation.
static bool IsAmd64Machine(USHORT process, USHORT native) noexcept {
    return process == IMAGE_FILE_MACHINE_AMD64 ||
        (process == IMAGE_FILE_MACHINE_UNKNOWN && native == IMAGE_FILE_MACHINE_AMD64);
}
static bool IsRunningAsAmd64() noexcept {
    using IsWow64Process2Fn = BOOL (WINAPI *)(HANDLE, USHORT *, USHORT *);
    HMODULE kernel = GetModuleHandleW(L"kernel32.dll");
    auto query = kernel ? reinterpret_cast<IsWow64Process2Fn>(
        GetProcAddress(kernel, "IsWow64Process2")) : nullptr;
    if (query) {
        USHORT process = 0, native = 0;
        return query(GetCurrentProcess(), &process, &native) && IsAmd64Machine(process, native);
    }
    SYSTEM_INFO info = {};
    GetNativeSystemInfo(&info);
    return sizeof(void *) == 8 && info.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_AMD64;
}

static bool ac3Original = true, ac3LegacyInitialized = false;
static BOOL InitializeImplementation() {
    PCWSTR mode = Wh_GetStringSetting(L"implementation");
    ac3Original = !mode || wcscmp(mode, L"recreation") != 0;
    if (mode)
        Wh_FreeStringSetting(mode);
    if (ac3Original && !IsRunningAsAmd64()) {
        ac3Original = false;
        Wh_Log(L"Original mode requires an AMD64 process; using recreation before legacy hooks/download");
    }
    Wh_Log(L"Action Center startup: mode=%s pid=%lu", ac3Original ? L"original" : L"recreation",
           GetCurrentProcessId());
    Recreation::CplInit();
    if (!ac3Original) {
        BOOL trayReady = FALSE;
        try {
            trayReady = Recreation::Wh_ModInit();
        } catch (const std::exception &error) {
            Wh_Log(L"Recreation initialization exception: %S", error.what());
        } catch (...) {
            Wh_Log(L"Recreation initialization exception");
        }
        if (!trayReady && Recreation::g_cplHooksInstalled) {
            Wh_Log(L"Recreation tray initialization failed; preserving independent CPL hooks");
            return TRUE;
        }
        return trayReady;
    }
    wchar_t path[MAX_PATH] = {};
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    const wchar_t *name = wcsrchr(path, L'\\');
    name = name ? name + 1 : path;
    if (_wcsicmp(name, L"explorer.exe"))
        return TRUE;
    try {
        ac3LegacyInitialized = Original::Wh_ModInit();
    } catch (const std::exception &error) {
        Wh_Log(L"Original tray initialization exception; CPL remains independent: %S",
               error.what());
        ac3LegacyInitialized = false;
    } catch (...) {
        Wh_Log(L"Original tray initialization exception; CPL remains independent");
        ac3LegacyInitialized = false;
    }
    if (!ac3LegacyInitialized && Recreation::g_cplHooksInstalled) {
        Wh_Log(L"Original tray unavailable; preserving independent CPL hooks");
        return TRUE;
    }
    return ac3LegacyInitialized;
}
void Wh_ModAfterInit() {
    Wh_Log(L"Action Center after-init: original=%d initialized=%d pid=%lu", ac3Original,
           ac3LegacyInitialized, GetCurrentProcessId());
    if (ac3Original && ac3LegacyInitialized)
        Original::Wh_ModAfterInit();
}
BOOL Wh_ModSettingsChanged(BOOL *reload) {
    *reload = TRUE;
    return TRUE;
}
static void StopImplementation() {
    if (ac3Original) {
        if (ac3LegacyInitialized)
            Original::Wh_ModUninit();
        Recreation::CleanupModResources();
    } else
        Recreation::Wh_ModUninit();
}
void Wh_ModBeforeUninit() {
    try {
        StopImplementation();
    } catch (...) {
        Wh_Log(L"Action Center cleanup exception; external server may remain mapped");
    }
}
void Wh_ModUninit() {}

BOOL Wh_ModInit() {
    try {
        return InitializeImplementation();
    } catch (const std::exception &error) {
        Wh_Log(L"Action Center initialization exception: %S", error.what());
    } catch (...) {
        Wh_Log(L"Action Center initialization exception");
    }
    // Best effort rollback only after all initialization stack guards unwind.
    try {
        Wh_ModBeforeUninit();
    } catch (...) {
        Wh_Log(L"Initialization rollback exception");
    }
    return FALSE;
}
