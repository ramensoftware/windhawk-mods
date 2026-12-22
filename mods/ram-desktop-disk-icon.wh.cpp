// ==WindhawkMod==
// @id              ram-desktop-disk-icon
// @name            Ram Desktop Disk Icon Fix
// @name:it-IT      Icone disco sul desktop (versione corretta)
// @description     Displays external storage devices as native desktop icons; fork fixing double-click activation from other Explorer processes
// @description:it-IT Mostra i dispositivi di archiviazione esterni come icone native del desktop; la versione corretta copia la definizione CLSID in HKCU e risolve il doppio clic quando il disco si apre in un altro processo Explorer
// @version         1.0.2
// @author          Ram ByteStoreTech
// @github          https://github.com/RamByteStoreTech
// @license         GPL-3.0
// @include         explorer.exe
// @compilerOptions -lole32 -lshell32 -luuid -ladvapi32
// ==/WindhawkMod==

// Source code is published under The GNU General Public License v3.0.
//
// This is a Ram ByteStoreTech fork of Desktop Disk Icon by Raku Inkyetta
// (original project: https://github.com/AomiRaku/desktop-disk-icon).
// The original author retains credit for the original mod; this fork only
// adds the HKCU CLSID mirror described in the README.
//
// Bug reports and pull requests for THIS fork:
// https://github.com/RamByteStoreTech/windhawk-mods/issues
//
// Bug reports for the original mod (without this fork's HKCU mirror):
// https://github.com/AomiRaku/desktop-disk-icon/issues

// ==WindhawkModReadme==
/*
# Ram Desktop Disk Icon Fix / Icone disco sul desktop (versione corretta)

> La descrizione in italiano è più sotto, continuate a scorrere.
> English first; the Italian section is at the bottom.

Renders external storage devices as native Windows desktop icons, in a manner comparable to how
mounted volumes appear on the macOS desktop.

This is a fork of **Desktop Disk Icon** by **Raku Inkyetta**
(<https://github.com/AomiRaku/desktop-disk-icon>), with one fix: double-clicking a desktop drive
icon also works when Windows opens the drive in a different Explorer process (for example with
folder windows in a separate process / `SeparateProcess`), instead of failing with a "no app
associated" error or doing nothing.

> **Do not enable this fork and the original Desktop Disk Icon mod at the same time.** They use
> the same CLSID range, redirect the same registry reads and clean up the same
> `Shell Extensions\Cached` values, so they interfere with each other. Enable only one of them.

## Features

- Covers USB flash drives, external hard disks and SSDs, optical media (CD/DVD/Blu-ray and
  mounted ISO images), floppy disks and memory cards.
- Only volumes are shown, matching macOS: phones (MTP/PTP, iPhone) are not mounted as volumes
  and therefore never appear on the desktop.
- Icons are taken from the volume itself. The shell derives them from the volume label,
  `autorun.inf` or the device description; the mod never substitutes its own icons.
- Icon names combine the volume label with the drive letter. When the label is empty, the
  device type name reported by the shell is used, for example `USB Drive (F)` or `CD-ROM (H)`.
  
![Desktop icons](https://i.imgur.com/oTo4VIr.png)

## How it works

By default the mod registers a shell namespace item for each drive. Such an item belongs to the
same category of desktop objects as "This PC" and "Recycle Bin": no `.lnk` file is created on
the desktop and no shortcut arrow is drawn. The item is registered through the shell's built-in
delegated folder (`InProcServer32` is `shell32.dll`, `Instance\InitPropertyBag\TargetFolderPath`
is the volume), so the shell uses its own folder object: no mod code is loaded by the shell or by
any other process, and the item behaves exactly like a built-in folder.

The mod runs inside `explorer.exe`, listens for the shell's drive and media change
notifications, and additionally polls at a configurable interval. Every synchronization pass
brings the desktop icons in line with the devices that are currently attached.

## Registry writes and cleanup behaviour

- The desktop namespace item definitions live in a private hive (`RegLoadAppKey`) inside the
  mod's storage, and four registry read hooks redirect the desktop Explorer process's reads of
  `Desktop\NameSpace` and `Software\Classes\CLSID` to that hive.
- **This fork also writes to the real per-user registry.** For each shown drive it mirrors only
  that drive's CLSID definition into
  `HKCU\Software\Classes\CLSID\{D3F0A1B2-C3D4-4E5F-8A9B-0C1D2E3F4Axx}` (`xx` encodes the drive
  letter). The mirrored key contains exactly: the default value and `DisplayName` (the icon
  name), `InProcServer32` (default `%SystemRoot%\system32\shell32.dll`, `ThreadingModel` =
  `Apartment`), `Instance\CLSID` (the shell delegated-folder CLSID),
  `Instance\InitPropertyBag` (`Attributes`, `TargetFolderPath` = the volume root),
  `DefaultIcon` (when the shell reports an icon location) and `ShellFolder`
  (`FolderValueFlags`, `Attributes`). The `Desktop\NameSpace` node is **not** mirrored, so no
  duplicate desktop icon is created. This mirror is what lets COM activation find the delegated
  folder when Windows opens the drive in another Explorer process, where this mod and its hooks
  intentionally do not run. Values are only rewritten when they are missing or have changed.
- The mirror is enabled by default because it is the fix this fork exists for; turning it off in
  the settings brings back the original double-click failure in separate Explorer processes.
  Turning it off removes the mirrored keys on the next synchronization.
- Mirrored CLSID keys are removed when a drive is disconnected, when the mod unloads normally,
  and stale leftovers for all drive letters are removed at the next start, before the worker
  recreates the current items.
- **Possible leftovers:** `Wh_ModUninit` does not run when Explorer terminates, which includes
  sign-out, shutdown, Explorer restart and crashes. In those cases a mirrored CLSID key for an
  attached drive can remain in `HKCU\Software\Classes\CLSID` after the reboot, until this mod
  next starts in the desktop Explorer process and cleans it up. If the mod is never started
  again (for example it is disabled or uninstalled while Explorer is not running), those keys
  can remain indefinitely; they can be deleted manually under
  `HKCU\Software\Classes\CLSID` (keys starting with `{D3F0A1B2-C3D4-4E5F-8A9B-0C1D2E3F4A`).
  The same applies to the bookkeeping values the shell writes under
  `HKCU\Software\Microsoft\Windows\CurrentVersion\Shell Extensions\Cached` for these CLSIDs:
  they are removed on normal unload and at the next start, but can remain if the mod never
  starts again.
- Unplugging a device deletes the corresponding item; disabling or uninstalling the mod while
  Explorer is running deletes every item created by it.
- The mod only acts in the Explorer process that owns the desktop window; other `explorer.exe`
  instances (folder windows in a separate process, `explorer.exe /select,` and similar
  short-lived processes) are skipped, so the hooks never run there. The HKCU mirror is what
  makes double-click activation work in those processes anyway.
- Updating the mod takes effect immediately; no Explorer restart is required, because the item is
  served by the shell itself.

## Bug reports

- Problems with this fork (including the HKCU mirror): report them to the Ram ByteStoreTech
  fork, <https://github.com/RamByteStoreTech/windhawk-mods/issues>.
- Problems with the original mod, without this fork: report them to the original author,
  <https://github.com/AomiRaku/desktop-disk-icon/issues>. Please do not report fork-specific
  behaviour to the original author.

## Known limitations

- External hard disks are recognised by bus type (USB, IEEE 1394, SD/MMC, virtual). Disks attached
  through Thunderbolt or eSATA that report an internal bus may not be recognised; internal disks are
  never shown.
- Portable devices (MTP/PTP, and phones in general) are not shown, because they are not volumes.
- Removing a device deletes its icon immediately; there is no eject command. Use the system tray
  safe-removal function before unplugging.
- If plugging or unplugging a disk does not update the desktop, set the polling interval to about
  10 seconds in the settings.

## Links

- Original author: Raku Inkyetta (GPL-3.0) — all credit for the original mod
- Original project: <https://github.com/AomiRaku/desktop-disk-icon>
- Ram ByteStoreTech fork (this mod): <https://github.com/RamByteStoreTech/windhawk-mods>

---

# Sezione in italiano

Questa è una versione corretta (fork) di **Desktop Disk Icon** di **Raku Inkyetta**
(<https://github.com/AomiRaku/desktop-disk-icon>): il doppio clic sull'icona di un disco sul
desktop funziona anche quando Windows apre il disco in un altro processo Explorer (ad esempio
con le finestre delle cartelle in un processo separato / `SeparateProcess`), invece di dare
l'errore "nessuna app associata" o di non fare nulla.

> **Non attivate insieme questa versione corretta e la mod originale Desktop Disk Icon.**
> Usano lo stesso intervallo di CLSID, reindirizzano le stesse letture del registro e puliscono
> gli stessi valori `Shell Extensions\Cached`, quindi si disturbano a vicenda. Attivatene una
> sola.

## Funzioni

- Copre chiavette USB, dischi rigidi e SSD esterni, supporti ottici (CD/DVD/Blu-ray e immagini
  ISO montate), floppy e schede di memoria.
- Mostra solo i volumi, come macOS: i telefoni (MTP/PTP, iPhone) non sono montati come volumi
  e quindi non compaiono mai sul desktop.
- Le icone vengono dal volume stesso. La shell le ricava dall'etichetta del volume,
  da `autorun.inf` o dalla descrizione del dispositivo; la mod non le sostituisce mai.
- I nomi combinano l'etichetta del volume con la lettera di unità. Se l'etichetta è vuota si
  usa il nome del tipo di dispositivo riportato dalla shell, ad esempio `Unità USB (F)` o
  `CD-ROM (H)`.

## Come funziona

Per impostazione predefinita la mod registra un elemento dello spazio dei nomi della shell per
ogni disco. Un elemento del genere appartiene alla stessa categoria di oggetti del desktop di
"Questo PC" e "Cestino": sul desktop non viene creato nessun file `.lnk` e non viene disegnata
nessuna freccia di collegamento. L'elemento è registrato tramite la cartella delegata integrata
della shell (`InProcServer32` è `shell32.dll`,
`Instance\InitPropertyBag\TargetFolderPath` è il volume), quindi la shell usa il proprio
oggetto cartella: nessun codice della mod viene caricato dalla shell o da altri processi, e
l'elemento si comporta esattamente come una cartella integrata.

La mod gira dentro `explorer.exe`, ascolta le notifiche della shell sui cambiamenti di dischi
e supporti e in più controlla a un intervallo configurabile. Ogni sincronizzazione allinea le
icone del desktop ai dispositivi collegati in quel momento.

## Scritture nel registro e pulizia

- Le definizioni degli elementi dello spazio dei nomi del desktop vivono in un hive privato
  (`RegLoadAppKey`) nell'archiviazione della mod, e quattro hook di lettura del registro
  reindirizzano le letture di `Desktop\NameSpace` e `Software\Classes\CLSID` del processo
  Explorer del desktop verso quell'hive.
- **Questa versione corretta scrive anche nel vero registro dell'utente corrente.** Per ogni
  disco mostrato copia solo la definizione CLSID di quel disco in
  `HKCU\Software\Classes\CLSID\{D3F0A1B2-C3D4-4E5F-8A9B-0C1D2E3F4Axx}` (`xx` codifica la
  lettera di unità). La chiave copiata contiene esattamente: il valore predefinito e
  `DisplayName` (il nome dell'icona), `InProcServer32` (predefinito
  `%SystemRoot%\system32\shell32.dll`, `ThreadingModel` = `Apartment`), `Instance\CLSID`
  (il CLSID della cartella delegata della shell), `Instance\InitPropertyBag` (`Attributes`,
  `TargetFolderPath` = la radice del volume), `DefaultIcon` (quando la shell riporta una
  posizione dell'icona) e `ShellFolder` (`FolderValueFlags`, `Attributes`). Il nodo
  `Desktop\NameSpace` **non** viene copiato, quindi non si crea nessuna icona duplicata sul
  desktop. È questa copia che permette all'attivazione COM di trovare la cartella delegata
  quando Windows apre il disco in un altro processo Explorer, dove questa mod e i suoi hook
  volutamente non girano. I valori vengono riscritti solo quando mancano o sono cambiati.
- La copia è attiva per impostazione predefinita perché è la correzione per cui esiste questa
  versione; disattivarla nelle impostazioni fa tornare il doppio clic non funzionante nei
  processi Explorer separati. Disattivandola, le chiavi copiate vengono rimosse alla
  sincronizzazione successiva.
- Le chiavi CLSID copiate vengono rimosse quando un disco viene scollegato, quando la mod
  viene scaricata normalmente, e i residui di tutte le lettere di unità vengono rimossi
  all'avvio successivo, prima che il thread di lavoro ricrei gli elementi correnti.
- **Possibili residui:** `Wh_ModUninit` non viene eseguita quando Explorer termina, il che
  include disconnessione, arresto, riavvio di Explorer e crash. In quei casi una chiave CLSID
  copiata per un disco collegato può restare in `HKCU\Software\Classes\CLSID` dopo il riavvio,
  finché questa mod non si avvia di nuovo nel processo Explorer del desktop e la pulisce. Se
  la mod non si avvia mai più (ad esempio viene disattivata o disinstallata mentre Explorer
  non è in esecuzione), quelle chiavi possono restare indefinitamente; si possono eliminare
  manualmente in `HKCU\Software\Classes\CLSID` (chiavi che iniziano con
  `{D3F0A1B2-C3D4-4E5F-8A9B-0C1D2E3F4A`). Lo stesso vale per i valori di servizio che la shell
  scrive in
  `HKCU\Software\Microsoft\Windows\CurrentVersion\Shell Extensions\Cached` per questi CLSID:
  vengono rimossi allo scaricamento normale e all'avvio successivo, ma possono restare se la
  mod non si avvia mai più.
- Scollegare un dispositivo elimina l'elemento corrispondente; disattivare o disinstallare la
  mod mentre Explorer è in esecuzione elimina ogni elemento creato da essa.
- La mod agisce solo nel processo Explorer che possiede la finestra del desktop; le altre
  istanze di `explorer.exe` (finestre cartella in un processo separato,
  `explorer.exe /select,` e processi brevi simili) vengono saltate, quindi gli hook non girano
  mai lì. È la copia in HKCU che fa funzionare comunque l'attivazione con doppio clic in quei
  processi.
- L'aggiornamento della mod ha effetto immediato; non serve riavviare Explorer, perché
  l'elemento è servito dalla shell stessa.

## Segnalazione problemi

- Problemi con questa versione corretta (inclusa la copia in HKCU): segnalateli al fork
  Ram ByteStoreTech, <https://github.com/RamByteStoreTech/windhawk-mods/issues>.
- Problemi con la mod originale, senza questa versione corretta: segnalateli all'autore
  originale, <https://github.com/AomiRaku/desktop-disk-icon/issues>. Non segnalate
  all'autore originale comportamenti specifici di questa versione corretta.

## Limitazioni note

- I dischi rigidi esterni sono riconosciuti dal tipo di bus (USB, IEEE 1394, SD/MMC, virtuale).
  I dischi collegati via Thunderbolt o eSATA che riportano un bus interno potrebbero non
  essere riconosciuti; i dischi interni non vengono mai mostrati.
- I dispositivi portatili (MTP/PTP e telefoni in generale) non vengono mostrati, perché non
  sono volumi.
- Rimuovere un dispositivo elimina subito la sua icona; non c'è un comando di espulsione.
  Usate la rimozione sicura dalla barra di sistema prima di scollegare.
- Se collegare o scollegare un disco non aggiorna il desktop, impostate l'intervallo di
  controllo a circa 10 secondi nelle impostazioni.

## Collegamenti

- Autore originale: Raku Inkyetta (GPL-3.0) — tutto il merito della mod originale è suo
- Progetto originale: <https://github.com/AomiRaku/desktop-disk-icon>
- Fork Ram ByteStoreTech (questa mod): <https://github.com/RamByteStoreTech/windhawk-mods>

*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- includeRemovable: true
  $name: Removable drives
  $name:it-IT: Dischi rimovibili
  $description: Shows drives that Windows reports as removable, including USB flash drives, floppy disks and card readers. Slots without media are shown only if the option below is enabled.
  $description:it-IT: Mostra i dischi che Windows riporta come rimovibili, incluse chiavette USB, floppy e lettori di schede. Gli slot senza supporto vengono mostrati solo se è attiva l'opzione qui sotto.
- includeExternalFixed: true
  $name: External fixed disks
  $name:it-IT: Dischi fissi esterni
  $description: Shows fixed-type disks attached through an external bus (USB, IEEE 1394, SD/MMC, virtual). Disks attached through the internal bus are never shown.
  $description:it-IT: Mostra i dischi di tipo fisso collegati tramite un bus esterno (USB, IEEE 1394, SD/MMC, virtuale). I dischi collegati tramite il bus interno non vengono mai mostrati.
- includeOptical: true
  $name: Optical drives
  $name:it-IT: Unità ottiche
  $description: Shows optical drives and mounted ISO images.
  $description:it-IT: Mostra le unità ottiche e le immagini ISO montate.
- showEmptyDrives: false
  $name: Show drives without media
  $name:it-IT: Mostra dischi senza supporto
  $description: Also shows empty card reader slots and optical drives without a disc.
  $description:it-IT: Mostra anche gli slot vuoti dei lettori di schede e le unità ottiche senza disco.

- mirrorClsidToHkcu: true
  $name: Mirror CLSID to HKCU (double-click fix)
  $name:it-IT: Copia CLSID in HKCU (correzione doppio clic)
  $description: Writes each drive item's CLSID definition to HKCU\Software\Classes\CLSID so double-click works when the drive opens in another Explorer process. Enabled by default because it is this fork's fix; turning it off removes the mirrored keys and brings back the original double-click failure in separate Explorer processes.
  $description:it-IT: Scrive la definizione CLSID di ogni elemento disco in HKCU\Software\Classes\CLSID, così il doppio clic funziona quando il disco si apre in un altro processo Explorer. Attiva per impostazione predefinita perché è la correzione di questa versione; disattivandola le chiavi copiate vengono rimosse e il doppio clic nei processi Explorer separati torna a non funzionare.

- pollSeconds: 0
  $name: Polling interval (seconds)
  $name:it-IT: Intervallo di controllo (secondi)
  $description: Interval of the periodic synchronization, which covers device changes that raise no shell notification. 0 relies on shell events only; set it to around 10 if plugging or unplugging a disk does not update the desktop.
  $description:it-IT: Intervallo della sincronizzazione periodica, che copre i cambiamenti dei dispositivi che non generano notifiche della shell. 0 si affida solo agli eventi della shell; impostatelo a circa 10 se collegare o scollegare un disco non aggiorna il desktop.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dbt.h>
#include <shlobj.h>
#include <sddl.h>
#include <winioctl.h>

#include <atomic>
#include <mutex>
#include <set>
#include <string>
#include <utility>
#include <vector>

// ---------------------------------------------------------------------------
// Costanti
// ---------------------------------------------------------------------------


constexpr UINT kMsgShellChange = WM_APP + 1;      // notifica di cambiamento della shell ricevuta
constexpr UINT kMsgSettingsChanged = WM_APP + 2;  // impostazioni cambiate

// Sincronizza solo quando cambiano dischi e supporti; gli altri eventi li copre il controllo periodico, così trascinare file non provoca ricostruzioni.
constexpr LONG kShellEvents =
    SHCNE_DRIVEADD | SHCNE_DRIVEREMOVED | SHCNE_MEDIAINSERTED |
    SHCNE_MEDIAREMOVED | SHCNE_NETSHARE | SHCNE_NETUNSHARE;

// ---------------------------------------------------------------------------
// Impostazioni
// ---------------------------------------------------------------------------

struct Settings {
    bool includeRemovable = true;
    bool includeExternalFixed = true;
    bool includeOptical = true;
    bool showEmptyDrives = false;
    bool mirrorClsidToHkcu = true;
    int pollSeconds = 0;
};

Settings g_settings;
std::mutex g_settingsMutex;

std::atomic<bool> g_unloading{false};
HANDLE g_thread = nullptr;
HANDLE g_stopEvent = nullptr;       // chiede al thread di lavoro di uscire (reset manuale)
HANDLE g_reconcileEvent = nullptr;  // chiede una sincronizzazione immediata (reset automatico)
DWORD g_threadId = 0;
PIDLIST_ABSOLUTE g_shellNotifyPidl = nullptr;

// Chiede al thread di lavoro di sincronizzare subito. Qui si usano solo eventi, senza dipendere dai messaggi finestra.
void RequestReconcile() {
    if (g_reconcileEvent) {
        SetEvent(g_reconcileEvent);
    }
}

Settings GetSettings() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

void LoadSettings() {
    Settings s;

    s.includeRemovable = Wh_GetIntSetting(L"includeRemovable") != 0;
    s.includeExternalFixed = Wh_GetIntSetting(L"includeExternalFixed") != 0;
    s.includeOptical = Wh_GetIntSetting(L"includeOptical") != 0;
    s.showEmptyDrives = Wh_GetIntSetting(L"showEmptyDrives") != 0;
    s.mirrorClsidToHkcu = Wh_GetIntSetting(L"mirrorClsidToHkcu") != 0;


    int pollSeconds = Wh_GetIntSetting(L"pollSeconds");
    if (pollSeconds < 0) {
        pollSeconds = 0;
    } else if (pollSeconds > 3600) {
        pollSeconds = 3600;
    }
    s.pollSeconds = pollSeconds;

    std::lock_guard<std::mutex> lock(g_settingsMutex);
    g_settings = s;
}

// ---------------------------------------------------------------------------
// Piccole utilità
// ---------------------------------------------------------------------------

// Rimuove i caratteri non ammessi nei nomi file e limita la lunghezza.
void SanitizeFileName(std::wstring& name) {
    constexpr PCWSTR kInvalid = L"<>:\"/\\|?*";
    for (auto& c : name) {
        if (c < 32 || wcschr(kInvalid, c)) {
            c = L'_';
        }
    }
    while (!name.empty() && (name.back() == L' ' || name.back() == L'.')) {
        name.pop_back();
    }
    if (name.size() > 96) {
        name.resize(96);
    }
}


// Se nel volume è inserito un supporto (slot lettore vuoto e unità ottica senza disco danno false).
bool HasMedia(PCWSTR root) {
    WCHAR label[MAX_PATH + 1];
    return GetVolumeInformationW(root, label, ARRAYSIZE(label), nullptr, nullptr,
                                 nullptr, nullptr, 0) != FALSE;
}

// Se il disco è collegato a un bus esterno. I dischi SATA/NVMe interni danno false.
bool IsExternalBus(WCHAR driveLetter) {
    WCHAR devicePath[8] = {L'\\', L'\\', L'.', L'\\', driveLetter, L':', 0};
    HANDLE handle =
        CreateFileW(devicePath, 0, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                    OPEN_EXISTING, 0, nullptr);
    if (handle == INVALID_HANDLE_VALUE) {
        return false;
    }

    STORAGE_PROPERTY_QUERY query = {};
    query.PropertyId = StorageDeviceProperty;
    query.QueryType = PropertyStandardQuery;

    BYTE buffer[1024] = {};
    DWORD bytesReturned = 0;
    BOOL ok = DeviceIoControl(handle, IOCTL_STORAGE_QUERY_PROPERTY, &query,
                              sizeof(query), buffer, sizeof(buffer),
                              &bytesReturned, nullptr);
    CloseHandle(handle);
    if (!ok || bytesReturned < sizeof(STORAGE_DEVICE_DESCRIPTOR)) {
        return false;
    }

    auto* descriptor = (const STORAGE_DEVICE_DESCRIPTOR*)buffer;
    switch (descriptor->BusType) {
        case BusType1394:
        case BusTypeUsb:
        case BusTypeSd:
        case BusTypeMmc:
        case BusTypeVirtual:
        case BusTypeFileBackedVirtual:
            return true;
        default:
            return false;
    }
}


// ---------------------------------------------------------------------------
// Enumerazione dispositivi
// ---------------------------------------------------------------------------

struct Device {
    std::wstring name;        // nome mostrato sul desktop
    std::wstring targetPath;  // percorso con lettera di unità, ad esempio "F:\\"
};

void AddDriveDevices(const Settings& settings, std::vector<Device>& out) {
    DWORD mask = GetLogicalDrives();

    for (int i = 0; i < 26; i++) {
        if (!(mask & (1u << i))) {
            continue;
        }

        WCHAR root[4] = {(WCHAR)(L'A' + i), L':', L'\\', 0};
        UINT driveType = GetDriveTypeW(root);

        bool include = false;
        switch (driveType) {
            case DRIVE_REMOVABLE:
                include = settings.includeRemovable;
                break;
            case DRIVE_FIXED:
                include = settings.includeExternalFixed &&
                          IsExternalBus(root[0]);
                break;
            case DRIVE_CDROM:
                include = settings.includeOptical;
                break;
            default:
                break;  // unità di rete, RAM disk ecc.: ignorati tutti
        }
        if (!include) {
            continue;
        }

        if (!settings.showEmptyDrives && !HasMedia(root)) {
            continue;
        }

        // Nome: prima l'etichetta del volume, altrimenti il nome del tipo dato dal sistema ("Unità USB", "Unità CD"...)
        WCHAR label[MAX_PATH + 1] = {};
        GetVolumeInformationW(root, label, ARRAYSIZE(label), nullptr, nullptr,
                              nullptr, nullptr, 0);

        std::wstring base = label;
        SHFILEINFOW fileInfo = {};
        if (base.empty() &&
            SHGetFileInfoW(root, 0, &fileInfo, sizeof(fileInfo),
                           SHGFI_TYPENAME)) {
            base = fileInfo.szTypeName;
        }
        if (base.empty()) {
            base = L"Disk";
        }

        Device device;
        device.name = base + L" (" + root[0] + L")";
        device.targetPath = root;
        out.push_back(std::move(device));
    }
}


// Dichiarazione anticipata: definita più sotto (vedi "notifiche shell: sempre asincrone").
void NotifyShell(LONG event, PCWSTR path = nullptr);

// ---------------------------------------------------------------------------
// Notifiche shell: inviate direttamente sul thread chiamante
//
// SHCNF_FLUSHNOWAIT significa non aspettare che gli ascoltatori finiscano, quindi il thread chiamante non si blocca e non serve un
// thread di lavoro extra. La vecchia implementazione apriva un thread per notifica senza aspettarlo: quei thread sopravvivevano a
// Wh_ModUninit e continuavano a eseguire dopo lo scaricamento della DLL da parte di Windhawk, causando crash.
// ---------------------------------------------------------------------------
void NotifyShell(LONG event, PCWSTR path) {
    if (path) {
        SHChangeNotify(event, SHCNF_PATHW | SHCNF_FLUSHNOWAIT, path, nullptr);
    } else {
        SHChangeNotify(event, SHCNF_IDLIST | SHCNF_FLUSHNOWAIT, nullptr, nullptr);
    }
}


// ---------------------------------------------------------------------------
// Elementi dello spazio dei nomi: icone del desktop come "Questo PC / Cestino" (senza freccia di collegamento)
//
// Un CLSID per lettera di unità: definizione nell'hive privato (Classes\CLSID e Desktop\NameSpace),
// questa versione corretta copia inoltre la definizione CLSID nel vero HKCU\Software\Classes\CLSID (vedi Ram fork più sotto).
// L'elemento stesso è realizzato dalla cartella delegata integrata della shell: InProcServer32 punta a shell32.dll,
// Instance\InitPropertyBag\TargetFolderPath punta alla radice del volume.
// Quindi enumerazione, apertura, menu contestuale e icona coincidono con una cartella vera, e sul desktop non c'è nessun file .lnk.
//
// Punti verificati sul campo (Windows 11 26H1):
//   * Instance\InitPropertyBag\Attributes deve essere 0x11, altrimenti l'elemento non si vede.
//   * ShellFolder\Attributes usa 0xF080004D + FolderValueFlags 0x28.
// ---------------------------------------------------------------------------

// Modello CLSID: i primi 10 caratteri dell'ultimo segmento sono fissi, gli ultimi 2 codificano il numero della lettera di unità, per poter cercare e pulire i propri residui.
constexpr PCWSTR kNamespaceClsidPrefix = L"{D3F0A1B2-C3D4-4E5F-8A9B-0C1D2E3F4A";

// Cartella delegata integrata della shell (Delegated Folder): affida l'elemento dello spazio dei nomi al sistema,
// punta a una vera cartella del file system, senza che la mod debba fornire un server COM.
constexpr PCWSTR kDelegateFolderClsid =
    L"{0E5AAE11-A475-4c5b-AB00-C66DE400274E}";
constexpr PCWSTR kValueDisplayName = L"DisplayName";
// La shell annota in Shell Extensions\Cached che "un CLSID implementa IShellFolder({000214E6-...})"
// È una chiave collaterale dei nostri elementi (valore 0xFFFF = non più valido) e va pulita insieme,
// altrimenti resta nel sistema e al riuso potrebbe essere trattata come "già nota come non valida".
constexpr PCWSTR kShellExtCachedPrefix = L"{D3F0A1B2-C3D4-4E5F-8A9B-0C1D2E3F4A";
constexpr PCWSTR kShellExtCachedKey =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\Shell Extensions\\Cached";




std::wstring NamespaceClsidForDriveIndex(int index) {
    WCHAR buffer[64];
    swprintf(buffer, ARRAYSIZE(buffer), L"%s%02X}", kNamespaceClsidPrefix, index);
    return buffer;
}

// Ricava il numero della lettera di unità dal CLSID; se non è un nostro CLSID restituisce -1.
int DriveIndexFromNamespaceClsid(const std::wstring& clsid) {
    size_t prefixLength = wcslen(kNamespaceClsidPrefix);
    if (clsid.size() != prefixLength + 3 ||
        _wcsnicmp(clsid.c_str(), kNamespaceClsidPrefix, prefixLength) != 0) {
        return -1;
    }
    WCHAR hex[3] = {clsid[prefixLength], clsid[prefixLength + 1], 0};
    WCHAR* end = nullptr;
    long value = wcstol(hex, &end, 16);
    if (!end || *end || value < 0 || value > 25) {
        return -1;
    }
    return (int)value;
}

// ---------------------------------------------------------------------------
// Hive privato: le definizioni degli elementi del desktop stanno nell'hive privato, la definizione CLSID viene inoltre copiata nel vero HKCU
//
// La definizione sta in <utente>-shell.hiv nella cartella di archiviazione della mod (caricato con RegLoadAppKeyW). Quattro hook di lettura del registro
// reindirizzano le letture di questi percorsi da parte dell'Explorer del desktop verso l'hive. Questa versione corretta copia inoltre ogni definizione CLSID
// nel vero HKCU\Software\Classes\CLSID (vedi Ram fork più sotto), così anche gli altri processi Explorer
// possono attivare l'elemento; il nodo Desktop\NameSpace non viene copiato.
//   Software\Classes\CLSID\{…}            -> hive Classes\CLSID\{…}
//   …\Desktop\NameSpace\{…}               -> hive NameSpaceNodes\{…}
//   ...\Desktop\NameSpace (il contenitore stesso) -> chiave vera + elementi aggiunti dall'hive
// Gli elementi del desktop sono visibili solo al processo Explorer del desktop; le chiavi copiate si puliscono allo scollegamento, allo scaricamento normale e all'avvio successivo,
// ma se Explorer termina in modo anomalo (disconnessione/arresto/crash) possono restare fino all'avvio successivo, vedi README.
// ---------------------------------------------------------------------------

HKEY g_hive = nullptr;
// Tramite NtQueryKey prende il percorso vero dell'handle e giudica con precisione se è "il contenitore NameSpace del desktop".
// Confrontare solo il nome della sottochiave colpirebbe chiavi omonime di altre cartelle (Questo PC, Pannello di controllo...), e seguire un insieme di handle
// sarebbe ingannato dai valori di handle riusati; prendere il percorso sul momento è la cosa più affidabile.
constexpr ULONG kKeyNameInformation = 3;
constexpr PCWSTR kDesktopNameSpaceSuffix =
    L"\\software\\microsoft\\windows\\currentversion\\explorer\\desktop\\namespace";

struct KeyNameInfo {
    ULONG nameLength;
    WCHAR name[1];
};

using NtQueryKey_t = NTSTATUS(WINAPI*)(HANDLE, ULONG, PVOID, ULONG, PULONG);

bool IsDesktopNameSpace(HKEY key) {
    // Gli handle predefiniti (HKEY_CURRENT_USER / HKEY_CLASSES_ROOT / HKEY_USERS ...) sono tutti
    // pseudo-handle da 0x80000000 in su e non si possono passare a NtQueryKey.
    if (((ULONG_PTR)key & 0x80000000) != 0) {
        return false;
    }
    static NtQueryKey_t ntQueryKey = (NtQueryKey_t)GetProcAddress(
        GetModuleHandleW(L"ntdll.dll"), "NtQueryKey");
    if (!ntQueryKey) {
        return false;
    }
    alignas(8) BYTE buffer[1024] = {};
    ULONG size = 0;
    if (ntQueryKey(key, kKeyNameInformation, buffer, sizeof(buffer), &size) < 0) {
        return false;
    }
    auto* info = reinterpret_cast<KeyNameInfo*>(buffer);
    if (info->nameLength < sizeof(WCHAR)) {
        return false;
    }
    std::wstring path(info->name, info->nameLength / sizeof(WCHAR));
    CharLowerBuffW(path.data(), (DWORD)path.size());
    // Il desktop enumera sia il contenitore HKLM sia quello HKCU. Quello HKCU potrebbe non esistere (se nel profilo
    // non ci sono client come OneDrive / Dropbox non viene creato), quello HKLM c'è in ogni installazione;
    // quindi si confronta solo quello HKLM: non si perdono elementi e non si duplicano.
    if (path.rfind(L"\\registry\\machine\\", 0) != 0) {
        return false;
    }
    const size_t suffixLength = wcslen(kDesktopNameSpaceSuffix);
    return path.size() >= suffixLength &&
           path.compare(path.size() - suffixLength, suffixLength,
                        kDesktopNameSpaceSuffix) == 0;
}

constexpr PCWSTR kHiveClassesPrefix = L"Classes\\CLSID\\";
constexpr PCWSTR kHiveNodesKey = L"NameSpaceNodes";
constexpr PCWSTR kHiveNodesPrefix = L"NameSpaceNodes\\";
constexpr PCWSTR kNameSpaceRel =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Desktop\\NameSpace";
constexpr PCWSTR kClassesRel = L"Software\\Classes\\CLSID\\";

std::wstring CurrentUserSid() {
    std::wstring result;
    HANDLE token = nullptr;
    if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        BYTE buffer[sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE] = {};
        DWORD size = 0;
        if (GetTokenInformation(token, TokenUser, buffer, sizeof(buffer), &size)) {
            PWSTR sid = nullptr;
            if (ConvertSidToStringSidW(
                    static_cast<TOKEN_USER*>(static_cast<void*>(buffer))->User.Sid,
                    &sid)) {
                result = sid;
                LocalFree(sid);
            }
        }
        CloseHandle(token);
    }
    return result;
}

bool OpenHive() {
    WCHAR storage[MAX_PATH] = {};
    if (!Wh_GetModStoragePath(storage, ARRAYSIZE(storage))) {
        Wh_Log(L"Wh_GetModStoragePath failed");
        return false;
    }
    SHCreateDirectoryExW(nullptr, storage, nullptr);
    // Usa il SID e non il nome utente: l'archiviazione della mod è condivisa da tutti gli account, e account con lo stesso nome (locale / dominio)
    // otterrebbero lo stesso nome file e si sovrascriverebbero a vicenda.
    std::wstring sid = CurrentUserSid();
    if (sid.empty()) {
        Wh_Log(L"CurrentUserSid failed");
        return false;
    }
    std::wstring file = std::wstring(storage) + L"\\" + sid + L"-shell.hiv";
    LSTATUS status = RegLoadAppKeyW(file.c_str(), &g_hive, KEY_ALL_ACCESS, 0, 0);
    if (status != ERROR_SUCCESS) {
        Wh_Log(L"RegLoadAppKeyW failed: %d", status);
        g_hive = nullptr;
        return false;
    }
    return true;
}

bool HiveSetString(const std::wstring& subKey, PCWSTR valueName, PCWSTR value) {
    if (!g_hive) {
        return false;
    }
    HKEY key = nullptr;
    if (RegCreateKeyExW(g_hive, subKey.c_str(), 0, nullptr,
                        REG_OPTION_NON_VOLATILE, KEY_WRITE, nullptr, &key,
                        nullptr) != ERROR_SUCCESS) {
        return false;
    }
    LSTATUS status = RegSetValueExW(
        key, valueName, 0, REG_SZ, (const BYTE*)value,
        (DWORD)((wcslen(value) + 1) * sizeof(WCHAR)));
    RegCloseKey(key);
    return status == ERROR_SUCCESS;
}

bool HiveSetDword(const std::wstring& subKey, PCWSTR valueName, DWORD value) {
    if (!g_hive) {
        return false;
    }
    HKEY key = nullptr;
    if (RegCreateKeyExW(g_hive, subKey.c_str(), 0, nullptr,
                        REG_OPTION_NON_VOLATILE, KEY_WRITE, nullptr, &key,
                        nullptr) != ERROR_SUCCESS) {
        return false;
    }
    LSTATUS status =
        RegSetValueExW(key, valueName, 0, REG_DWORD, (const BYTE*)&value,
                       sizeof(value));
    RegCloseKey(key);
    return status == ERROR_SUCCESS;
}

bool HiveReadString(const std::wstring& subKey,
                    PCWSTR valueName,
                    std::wstring* out) {
    if (!g_hive) {
        return false;
    }
    HKEY key = nullptr;
    if (RegOpenKeyExW(g_hive, subKey.c_str(), 0, KEY_READ, &key) !=
        ERROR_SUCCESS) {
        return false;
    }
    WCHAR buffer[1024] = {};
    DWORD size = sizeof(buffer) - sizeof(WCHAR);
    DWORD type = 0;
    LSTATUS status =
        RegQueryValueExW(key, valueName, nullptr, &type, (BYTE*)buffer, &size);
    RegCloseKey(key);
    if (status != ERROR_SUCCESS || (type != REG_SZ && type != REG_EXPAND_SZ)) {
        return false;
    }
    *out = buffer;
    return true;
}

// La shell registra in Shell Extensions\Cached dei segnalibri per CLSID (nomi valore del tipo
// "{CLSID} {IID} 0xFFFF"). Questi valori li scrive la shell nel vero HKCU e allo scaricamento vanno puliti.
void RemoveCachedShellExtensions() {
    HKEY key = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kShellExtCachedKey, 0,
                      KEY_READ | KEY_SET_VALUE, &key) != ERROR_SUCCESS) {
        return;
    }
    const size_t prefixLength = wcslen(kShellExtCachedPrefix);
    std::vector<std::wstring> stale;
    for (DWORD index = 0;; index++) {
        WCHAR name[512] = {};
        DWORD nameLength = ARRAYSIZE(name) - 1;
        if (RegEnumValueW(key, index, name, &nameLength, nullptr, nullptr,
                          nullptr, nullptr) != ERROR_SUCCESS) {
            break;
        }
        if (_wcsnicmp(name, kShellExtCachedPrefix, prefixLength) == 0) {
            stale.emplace_back(name);
        }
    }
    for (const auto& name : stale) {
        RegDeleteValueW(key, name.c_str());
    }
    RegCloseKey(key);
}


// Ram fork: mirror only the CLSID definition into real HKCU Classes.
// The desktop item still comes from the private hive, but COM activation can
// now succeed in a separate Explorer process where this mod/hooks are absent
// (SeparateProcess / folder windows). The NameSpace node is NOT mirrored, so
// no duplicate desktop icon is created. Mirrored CLSIDs are removed on sweep,
// on normal unload, and stale leftovers are removed at the next start
// (Wh_ModAfterInit -> RemoveAllNamespaceItems). If Explorer terminates without
// Wh_ModUninit (sign-out, shutdown, restart, crash), a mirrored key can remain
// until that next start; see the README.
//
// All mirror access goes through a handle to Software\Classes\CLSID with
// paths relative to that handle ("{CLSID}", "{CLSID}\InProcServer32", ...).
// A full "Software\Classes\CLSID\{CLSID}" path relative to
// HKEY_CURRENT_USER is exactly what MapToHive redirects to the private hive,
// so reading/comparing/deleting through the full path while the hooks are
// installed could touch the hive copy instead of the real HKCU key. The
// parent path itself does not match the redirect, and a bare "{CLSID}"
// relative to the parent handle does not match it either.
bool RamOpenClsidRoot(bool create, HKEY* root) {
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Classes\\CLSID", 0,
                      KEY_READ | KEY_WRITE, root) == ERROR_SUCCESS) {
        return true;
    }
    if (!create) {
        return false;
    }
    return RegCreateKeyExW(HKEY_CURRENT_USER, L"Software\\Classes\\CLSID", 0,
                           nullptr, REG_OPTION_NON_VOLATILE,
                           KEY_READ | KEY_WRITE, nullptr, root,
                           nullptr) == ERROR_SUCCESS;
}

bool RamOpenOrCreateRelative(HKEY root, const std::wstring& subKey, HKEY* key) {
    if (RegOpenKeyExW(root, subKey.c_str(), 0, KEY_READ | KEY_WRITE, key) ==
        ERROR_SUCCESS) {
        return true;
    }
    return RegCreateKeyExW(root, subKey.c_str(), 0, nullptr,
                           REG_OPTION_NON_VOLATILE, KEY_READ | KEY_WRITE,
                           nullptr, key, nullptr) == ERROR_SUCCESS;
}

// Write only when the existing value is missing, has the wrong type, or
// differs, so repeated sync/poll passes do not rewrite the real HKCU hive.
bool RamEnsureRegString(HKEY root, const std::wstring& subKey,
                        PCWSTR valueName, PCWSTR value) {
    HKEY key = nullptr;
    if (!RamOpenOrCreateRelative(root, subKey, &key)) {
        return false;
    }
    const DWORD expectedSize = (DWORD)((wcslen(value) + 1) * sizeof(WCHAR));
    DWORD type = 0;
    DWORD size = 0;
    bool unchanged =
        RegQueryValueExW(key, valueName, nullptr, &type, nullptr, &size) ==
            ERROR_SUCCESS &&
        type == REG_SZ && size == expectedSize;
    if (unchanged) {
        std::vector<WCHAR> existing(expectedSize / sizeof(WCHAR));
        DWORD readSize = expectedSize;
        unchanged =
            RegQueryValueExW(key, valueName, nullptr, &type,
                             (BYTE*)existing.data(), &readSize) ==
                ERROR_SUCCESS &&
            wcscmp(existing.data(), value) == 0;
    }
    LSTATUS status = ERROR_SUCCESS;
    if (!unchanged) {
        status = RegSetValueExW(key, valueName, 0, REG_SZ,
                                (const BYTE*)value, expectedSize);
    }
    RegCloseKey(key);
    return status == ERROR_SUCCESS;
}

bool RamEnsureRegDword(HKEY root, const std::wstring& subKey,
                       PCWSTR valueName, DWORD value) {
    HKEY key = nullptr;
    if (!RamOpenOrCreateRelative(root, subKey, &key)) {
        return false;
    }
    DWORD type = 0;
    DWORD existing = 0;
    DWORD size = sizeof(existing);
    bool unchanged =
        RegQueryValueExW(key, valueName, nullptr, &type, (BYTE*)&existing,
                         &size) == ERROR_SUCCESS &&
        type == REG_DWORD && size == sizeof(existing) && existing == value;
    LSTATUS status = ERROR_SUCCESS;
    if (!unchanged) {
        status = RegSetValueExW(key, valueName, 0, REG_DWORD,
                                (const BYTE*)&value, sizeof(value));
    }
    RegCloseKey(key);
    return status == ERROR_SUCCESS;
}

void RamMirrorClsidToHkcu(const Device& device, const std::wstring& clsid,
                          const std::wstring& iconLocation) {
    HKEY root = nullptr;
    if (!RamOpenClsidRoot(true, &root)) {
        Wh_Log(L"Ram fork: cannot open HKCU CLSID root for %s", clsid.c_str());
        return;
    }
    bool ok = true;
    ok &= RamEnsureRegString(root, clsid, nullptr, device.name.c_str());
    ok &= RamEnsureRegString(root, clsid, kValueDisplayName,
                             device.name.c_str());
    ok &= RamEnsureRegString(root, clsid + L"\\InProcServer32", nullptr,
                             L"%SystemRoot%\\system32\\shell32.dll");
    ok &= RamEnsureRegString(root, clsid + L"\\InProcServer32",
                             L"ThreadingModel", L"Apartment");
    ok &= RamEnsureRegString(root, clsid + L"\\Instance", L"CLSID",
                             kDelegateFolderClsid);
    ok &= RamEnsureRegDword(root, clsid + L"\\Instance\\InitPropertyBag",
                            L"Attributes", 0x11);
    ok &= RamEnsureRegString(root, clsid + L"\\Instance\\InitPropertyBag",
                             L"TargetFolderPath", device.targetPath.c_str());
    if (!iconLocation.empty()) {
        ok &= RamEnsureRegString(root, clsid + L"\\DefaultIcon", nullptr,
                                 iconLocation.c_str());
    } else {
        // No icon location reported now: drop any stale mirrored DefaultIcon
        // instead of leaving an outdated one behind. Missing key is fine.
        RegDeleteTreeW(root, (clsid + L"\\DefaultIcon").c_str());
    }
    ok &= RamEnsureRegDword(root, clsid + L"\\ShellFolder",
                            L"FolderValueFlags", 0x28);
    ok &= RamEnsureRegDword(root, clsid + L"\\ShellFolder", L"Attributes",
                            0xF080004D);
    RegCloseKey(root);
    if (!ok) {
        Wh_Log(L"Ram fork: HKCU CLSID mirror failed for %s", clsid.c_str());
    }
}

void RamRemoveMirroredClsid(const std::wstring& clsid) {
    HKEY root = nullptr;
    if (!RamOpenClsidRoot(false, &root)) {
        return;
    }
    // Relative to the CLSID root handle, so the read hooks cannot redirect
    // the deletion into the private hive (see the Ram fork note above).
    RegDeleteTreeW(root, clsid.c_str());
    RegCloseKey(root);
}

// ---- Hook di lettura del registro ------------------------------------------

using RegOpenKeyExW_t = LSTATUS(WINAPI*)(HKEY, LPCWSTR, DWORD, REGSAM, PHKEY);
using RegEnumKeyExW_t = LSTATUS(WINAPI*)(HKEY,
                                        DWORD,
                                        LPWSTR,
                                        LPDWORD,
                                        LPDWORD,
                                        LPWSTR,
                                        LPDWORD,
                                        PFILETIME);
using RegQueryInfoKeyW_t = LSTATUS(WINAPI*)(HKEY,
                                            LPWSTR,
                                            LPDWORD,
                                            LPDWORD,
                                            LPDWORD,
                                            LPDWORD,
                                            LPDWORD,
                                            LPDWORD,
                                            LPDWORD,
                                            LPDWORD,
                                            LPDWORD,
                                            PFILETIME);

RegOpenKeyExW_t RegOpenKeyExW_Original;
RegEnumKeyExW_t RegEnumKeyExW_Original;
RegQueryInfoKeyW_t RegQueryInfoKeyW_Original;

bool MightBeOurs(PCWSTR subKey) {
    if (!subKey) {
        return false;
    }
    return wcsstr(subKey, L"D3F0A1B2") || wcsstr(subKey, L"d3f0a1b2") ||
           wcsstr(subKey, L"NameSpace") || wcsstr(subKey, L"namespace");
}

bool StartsWithNoCase(const std::wstring& value, PCWSTR prefix) {
    size_t length = wcslen(prefix);
    return value.size() >= length &&
           _wcsnicmp(value.c_str(), prefix, length) == 0;
}

// Se la stringa inizia con un CLSID di questa mod, ne restituisce la lunghezza (graffa chiusa inclusa), altrimenti 0.
size_t OurClsidLength(const std::wstring& text) {
    const size_t prefixLength = wcslen(kNamespaceClsidPrefix);
    if (text.size() < prefixLength + 3) {
        return 0;
    }
    if (_wcsnicmp(text.c_str(), kNamespaceClsidPrefix, prefixLength) != 0) {
        return 0;
    }
    if (text[prefixLength + 2] != L'}') {
        return 0;
    }
    return prefixLength + 3;
}


// Mappa un percorso di lettura del vero registro sul percorso nell'hive.
bool MapToHive(HKEY hKey, const std::wstring& subKey, std::wstring& out) {
    if (!g_hive || subKey.empty()) {
        return false;
    }
    // Apertura relativa all'handle del contenitore NameSpace: "{CLSID}" o "{CLSID}\..."
    if (IsDesktopNameSpace(hKey)) {
        if (OurClsidLength(subKey)) {
            out = std::wstring(kHiveNodesPrefix) + subKey;
            return true;
        }
        return false;
    }
    if (StartsWithNoCase(subKey, kNameSpaceRel)) {
        std::wstring rest = subKey.substr(wcslen(kNameSpaceRel));
        if (!rest.empty() && rest[0] == L'\\') {
            rest.erase(0, 1);
        }
        if (OurClsidLength(rest)) {
            out = std::wstring(kHiveNodesPrefix) + rest;
            return true;
        }
        return false;
    }
    if (StartsWithNoCase(subKey, kClassesRel)) {
        std::wstring rest = subKey.substr(wcslen(kClassesRel));
        if (OurClsidLength(rest)) {
            out = std::wstring(kHiveClassesPrefix) + rest;
            return true;
        }
        return false;
    }
    // Attivazione COM tramite HKCR: HKEY_CLASSES_ROOT\CLSID\{...}
    if (hKey == HKEY_CLASSES_ROOT && StartsWithNoCase(subKey, L"CLSID\\")) {
        std::wstring rest = subKey.substr(6);
        if (OurClsidLength(rest)) {
            out = std::wstring(kHiveClassesPrefix) + rest;
            return true;
        }
    }
    return false;
}

LSTATUS WINAPI RegOpenKeyExW_Hook(HKEY hKey,
                                  LPCWSTR subKey,
                                  DWORD options,
                                  REGSAM samDesired,
                                  PHKEY result) {
    if (subKey && result && MightBeOurs(subKey)) {
        std::wstring hivePath;
        std::wstring sub = subKey;
        if (MapToHive(hKey, sub, hivePath)) {
            static int loggedMatches = 0;
            if (loggedMatches < 10) {
                loggedMatches++;
                Wh_Log(L"Mapped %s -> %s", sub.c_str(), hivePath.c_str());
            }
            return RegOpenKeyExW_Original(g_hive, hivePath.c_str(), 0,
                                          samDesired, result);
        }
    }
    LSTATUS status =
        RegOpenKeyExW_Original(hKey, subKey, options, samDesired, result);

    return status;
}

LSTATUS WINAPI RegEnumKeyExW_Hook(HKEY hKey,
                                  DWORD index,
                                  LPWSTR name,
                                  LPDWORD nameLength,
                                  LPDWORD reserved,
                                  LPWSTR className,
                                  LPDWORD classNameLength,
                                  PFILETIME lastWriteTime) {
    LSTATUS status = RegEnumKeyExW_Original(hKey, index, name, nameLength,
                                            reserved, className,
                                            classNameLength, lastWriteTime);
    if (status != ERROR_NO_MORE_ITEMS || !g_hive ||
        !IsDesktopNameSpace(hKey)) {
        return status;
    }
    DWORD realCount = 0;
    if (RegQueryInfoKeyW_Original(hKey, nullptr, nullptr, nullptr, &realCount,
                                  nullptr, nullptr, nullptr, nullptr, nullptr,
                                  nullptr, nullptr) != ERROR_SUCCESS) {
        return status;
    }
    if (index < realCount) {
        return status;
    }
    HKEY nodes = nullptr;
    if (RegOpenKeyExW_Original(g_hive, kHiveNodesKey, 0, KEY_READ, &nodes) !=
        ERROR_SUCCESS) {
        return status;
    }
    status = RegEnumKeyExW_Original(nodes, index - realCount, name, nameLength,
                                    reserved, className, classNameLength,
                                    lastWriteTime);
    RegCloseKey(nodes);
    return status;
}

LSTATUS WINAPI RegQueryInfoKeyW_Hook(HKEY hKey,
                                     LPWSTR className,
                                     LPDWORD classNameLength,
                                     LPDWORD reserved,
                                     LPDWORD subKeys,
                                     LPDWORD maxSubKeyLength,
                                     LPDWORD maxClassLength,
                                     LPDWORD values,
                                     LPDWORD maxValueNameLength,
                                     LPDWORD maxValueLength,
                                     LPDWORD securityDescriptor,
                                     PFILETIME lastWriteTime) {
    LSTATUS status = RegQueryInfoKeyW_Original(
        hKey, className, classNameLength, reserved, subKeys, maxSubKeyLength,
        maxClassLength, values, maxValueNameLength, maxValueLength,
        securityDescriptor, lastWriteTime);
    if (status == ERROR_SUCCESS && subKeys && g_hive &&
        IsDesktopNameSpace(hKey)) {
        HKEY nodes = nullptr;
        if (RegOpenKeyExW_Original(g_hive, kHiveNodesKey, 0, KEY_READ,
                                   &nodes) == ERROR_SUCCESS) {
            DWORD ourCount = 0;
            RegQueryInfoKeyW_Original(nodes, nullptr, nullptr, nullptr,
                                      &ourCount, nullptr, nullptr, nullptr,
                                      nullptr, nullptr, nullptr, nullptr);
            RegCloseKey(nodes);
            *subKeys += ourCount;
        }
    }
    return status;
}

using RegGetValueW_t = LSTATUS(WINAPI*)(HKEY,
                                        LPCWSTR,
                                        LPCWSTR,
                                        DWORD,
                                        LPDWORD,
                                        PVOID,
                                        LPDWORD);
RegGetValueW_t RegGetValueW_Original;

// COM potrebbe leggere un valore con una sola chiamata: RegGetValueW(HKEY_CLASSES_ROOT, L"CLSID\\{...}\\...", ...)
LSTATUS WINAPI RegGetValueW_Hook(HKEY hKey,
                                 LPCWSTR subKey,
                                 LPCWSTR value,
                                 DWORD flags,
                                 LPDWORD type,
                                 PVOID data,
                                 LPDWORD dataSize) {
    if (subKey && *subKey && MightBeOurs(subKey)) {
        std::wstring hivePath;
        std::wstring sub = subKey;
        if (MapToHive(hKey, sub, hivePath)) {
            return RegGetValueW_Original(g_hive, hivePath.c_str(), value, flags,
                                         type, data, dataSize);
        }
    }
    return RegGetValueW_Original(hKey, subKey, value, flags, type, data,
                                 dataSize);
}

// Queste esportazioni di advapi32 sono solo trampolini di inoltro, la vera implementazione è in kernelbase.dll,
// quindi bisogna agganciare le funzioni in kernelbase: agganciare advapi32 non intercetta le chiamate.
FARPROC KernelBaseFunction(const char* name) {
    HMODULE module = GetModuleHandleW(L"kernelbase.dll");
    FARPROC proc = module ? GetProcAddress(module, name) : nullptr;
    if (!proc) {
        module = GetModuleHandleW(L"kernel32.dll");
        if (module) {
            proc = GetProcAddress(module, name);
        }
    }
    return proc;
}

template <typename T>
bool HookKernelBase(const char* name, T hook, T* original) {
    T target = (T)(void*)KernelBaseFunction(name);
    if (!target) {
        Wh_Log(L"Hook target not found");
        return false;
    }
    if (!Wh_SetFunctionHook((void*)target, (void*)hook, (void**)original)) {
        Wh_Log(L"Wh_SetFunctionHook failed");
        return false;
    }
    return true;
}

bool InstallHooks() {
    bool ok = true;
    ok &= HookKernelBase("RegOpenKeyExW", RegOpenKeyExW_Hook,
                         &RegOpenKeyExW_Original);
    ok &= HookKernelBase("RegEnumKeyExW", RegEnumKeyExW_Hook,
                         &RegEnumKeyExW_Original);
    ok &= HookKernelBase("RegQueryInfoKeyW", RegQueryInfoKeyW_Hook,
                         &RegQueryInfoKeyW_Original);

    ok &= HookKernelBase("RegGetValueW", RegGetValueW_Hook,
                         &RegGetValueW_Original);
    Wh_Log(L"Registry hooks installed: %d", ok ? 1 : 0);
    return ok;
}
std::wstring GetDriveIconLocation(PCWSTR root) {
    SHFILEINFOW fileInfo = {};
    if (!SHGetFileInfoW(root, 0, &fileInfo, sizeof(fileInfo),
                        SHGFI_ICONLOCATION) ||
        !fileInfo.szDisplayName[0]) {
        return std::wstring();
    }
    WCHAR buffer[MAX_PATH + 16];
    swprintf(buffer, ARRAYSIZE(buffer), L"%s,%d", fileInfo.szDisplayName,
             fileInfo.iIcon);
    return buffer;
}

// ---- Sincronizzazione del registro -----------------------------------------

// Restituisce true se il registro è cambiato (nuovo o valori diversi): un cambiamento del genere deve accompagnarsi a una
// SHChangeNotify(SHCNE_ASSOCCHANGED), altrimenti il desktop non rielenca e collegare/scollegare non ha effetto.
bool SyncNamespaceItem(const Device& device, bool mirrorClsidToHkcu) {
    if (!g_hive) {
        return false;
    }
    int index = towupper(device.targetPath[0]) - L'A';
    if (index < 0 || index > 25) {
        return false;
    }

    std::wstring clsid = NamespaceClsidForDriveIndex(index);
    std::wstring clsidKey = std::wstring(kHiveClassesPrefix) + clsid;
    std::wstring nodeKey = std::wstring(kHiveNodesPrefix) + clsid;

    std::wstring existingName;
    std::wstring existingTarget;
    bool existed =
        HiveReadString(clsidKey, kValueDisplayName, &existingName) &&
        !existingName.empty();
    HiveReadString(clsidKey + L"\\Instance\\InitPropertyBag", L"TargetFolderPath",
                   &existingTarget);
    bool changed = !existed || existingName != device.name ||
                   existingTarget != device.targetPath;

    HiveSetString(clsidKey, nullptr, device.name.c_str());
    HiveSetString(clsidKey, kValueDisplayName, device.name.c_str());

    // L'elemento resta realizzato dalla cartella delegata integrata della shell:
    //   InProcServer32 = shell32.dll
    //   Instance\CLSID = {0E5AAE11-A475-4c5b-AB00-C66DE400274E}
    //   Instance\InitPropertyBag\{Attributes=0x11, TargetFolderPath=<radice del volume>}
    HiveSetString(clsidKey + L"\\InProcServer32", nullptr,
                  L"%SystemRoot%\\system32\\shell32.dll");
    HiveSetString(clsidKey + L"\\InProcServer32", L"ThreadingModel",
                  L"Apartment");
    HiveSetString(clsidKey + L"\\Instance", L"CLSID", kDelegateFolderClsid);
    HiveSetDword(clsidKey + L"\\Instance\\InitPropertyBag", L"Attributes", 0x11);
    HiveSetString(clsidKey + L"\\Instance\\InitPropertyBag", L"TargetFolderPath",
                  device.targetPath.c_str());
    std::wstring iconLocation = GetDriveIconLocation(device.targetPath.c_str());
    if (!iconLocation.empty()) {
        HiveSetString(clsidKey + L"\\DefaultIcon", nullptr,
                      iconLocation.c_str());
    }
    if (mirrorClsidToHkcu) {
        RamMirrorClsidToHkcu(device, clsid, iconLocation);
    } else {
        // Mirror disabled in settings: make sure no mirrored key is left
        // behind from when it was enabled.
        RamRemoveMirroredClsid(clsid);
    }
    HiveSetDword(clsidKey + L"\\ShellFolder", L"FolderValueFlags", 0x28);
    HiveSetDword(clsidKey + L"\\ShellFolder", L"Attributes", 0xF080004D);
    HiveSetString(nodeKey, nullptr, device.name.c_str());

    if (changed) {
        Wh_Log(L"Namespace item %s: %s (%s)",
               existed ? L"updated" : L"created", device.name.c_str(),
               clsid.c_str());
    }
    return changed;
}

void RemoveNamespaceItemByIndex(int index) {
    std::wstring clsid = NamespaceClsidForDriveIndex(index);
    RamRemoveMirroredClsid(clsid);
    if (!g_hive) {
        return;
    }
    RegDeleteTreeW(g_hive, (std::wstring(kHiveClassesPrefix) + clsid).c_str());
    RegDeleteTreeW(g_hive, (std::wstring(kHiveNodesPrefix) + clsid).c_str());
}

// Pulisce tutti gli elementi dello spazio dei nomi non più necessari (dischi scollegati, residui di cambio stile, orfani dopo una chiusura forzata).
bool SweepNamespaceItems(const std::set<int>& presentIndexes) {
    if (!g_hive) {
        return false;
    }
    bool removed = false;
    HKEY nodes = nullptr;
    if (RegOpenKeyExW(g_hive, kHiveNodesKey, 0, KEY_READ, &nodes) !=
        ERROR_SUCCESS) {
        return false;
    }
    std::vector<std::wstring> stale;
    for (DWORD index = 0;; index++) {
        WCHAR name[128] = {};
        DWORD nameLength = ARRAYSIZE(name);
        if (RegEnumKeyExW(nodes, index, name, &nameLength, nullptr, nullptr,
                          nullptr, nullptr) != ERROR_SUCCESS) {
            break;
        }
        int driveIndex = DriveIndexFromNamespaceClsid(name);
        if (driveIndex >= 0 && !presentIndexes.contains(driveIndex)) {
            stale.emplace_back(name);
        }
    }
    RegCloseKey(nodes);
    for (const auto& clsid : stale) {
        Wh_Log(L"Namespace item removed: %s", clsid.c_str());
        RamRemoveMirroredClsid(clsid);
        RegDeleteTreeW(g_hive, (std::wstring(kHiveClassesPrefix) + clsid).c_str());
        RegDeleteTreeW(g_hive, (std::wstring(kHiveNodesPrefix) + clsid).c_str());
        removed = true;
    }
    return removed;
}

bool RemoveAllNamespaceItems() {
    for (int index = 0; index < 26; index++) {
        RamRemoveMirroredClsid(NamespaceClsidForDriveIndex(index));
    }
    if (!g_hive) {
        return false;
    }
    bool removed = false;
    for (int index = 0; index < 26; index++) {
        std::wstring clsid = NamespaceClsidForDriveIndex(index);
        HKEY key = nullptr;
        if (RegOpenKeyExW(g_hive,
                          (std::wstring(kHiveNodesPrefix) + clsid).c_str(), 0,
                          KEY_READ, &key) != ERROR_SUCCESS) {
            continue;
        }
        RegCloseKey(key);
        RemoveNamespaceItemByIndex(index);
        removed = true;
    }
    return removed;
}

// Alla prima sincronizzazione nel processo forza un aggiornamento dello spazio dei nomi del desktop (subentra agli elementi esistenti e pulisce i residui).
bool g_namespaceRefreshDone = false;
// Limitazione delle notifiche: aggiornare il desktop è pesante, al massimo una volta al secondo (normalmente solo a inserimento/rimozione).
constexpr DWORD kNamespaceNotifyIntervalMs = 1000;

DWORD g_lastNamespaceNotifyTick = 0;
bool g_namespaceNotifyPending = false;  // c'è un cambiamento in attesa di notifica (da reinviare a fine finestra di limitazione)
// ---------------------------------------------------------------------------
// Logica principale di sincronizzazione: allinea le icone del desktop allo stato dei dispositivi
// ---------------------------------------------------------------------------

void Reconcile() {
    if (g_unloading) {
        return;
    }

    DWORD reconcileStart = GetTickCount();

    Settings settings = GetSettings();

    std::vector<Device> devices;
    AddDriveDevices(settings, devices);

    // Per diagnosi: attivando il log di debug di Windhawk si può confermare se controllo periodico/eventi stanno funzionando.
    Wh_Log(L"Reconcile: %zu drive(s)", devices.size());

    for (auto& device : devices) {
        SanitizeFileName(device.name);
        if (device.name.empty()) {
            device.name = L"Disk";
        }
    }

    // Un elemento dello spazio dei nomi per lettera di unità; gli elementi dei dispositivi scollegati li pulisce lo sweep.
    std::set<int> namespaceIndexes;
    bool namespaceChanged = false;

    for (const auto& device : devices) {
        if (device.targetPath.empty()) {
            continue;
        }
        int index = towupper(device.targetPath[0]) - L'A';
        if (index < 0 || index > 25) {
            continue;
        }
        namespaceIndexes.insert(index);
        namespaceChanged |= SyncNamespaceItem(device, settings.mirrorClsidToHkcu);
    }
    namespaceChanged |= SweepNamespaceItems(namespaceIndexes);

    // Essenziale: gli elementi dello spazio dei nomi sono guidati dal registro, aggiunte e rimozioni devono avvisare la shell di rielencare,
    // altrimenti collegare o scollegare una chiavetta USB non aggiunge/rimuove l'icona sul desktop (viene letto solo all'avvio di Explorer).
    //
    // Le notifiche vanno limitate (ASSOCCHANGED aggiorna tutta la shell), ma quella limitata non deve perdersi:
    // si segna un flag di invio in attesa e il ciclo principale la reinvia a fine finestra di limitazione. Altrimenti, inserendo due dischi di fila,
    // la notifica del secondo cambiamento si perde, e i giri successivi trovano il registro già aggiornato (changed == false),
    // così il desktop non si aggiorna mai più.
    DWORD nowTick = GetTickCount();
    if (namespaceChanged || !g_namespaceRefreshDone) {
        g_namespaceNotifyPending = true;
    }
    if (g_namespaceNotifyPending &&
        nowTick - g_lastNamespaceNotifyTick >= kNamespaceNotifyIntervalMs) {
        g_lastNamespaceNotifyTick = nowTick;
        g_namespaceNotifyPending = false;
        g_namespaceRefreshDone = true;
        NotifyShell(SHCNE_ASSOCCHANGED);
    }

    Wh_Log(L"Reconcile took %lu ms", GetTickCount() - reconcileStart);
}

// ---------------------------------------------------------------------------
// Ciclo dei messaggi
// ---------------------------------------------------------------------------


LRESULT CALLBACK WndProc(HWND hwnd, UINT message, WPARAM wParam,
                         LPARAM lParam) {
    switch (message) {
        case kMsgShellChange:
            Wh_Log(L"Shell change notification received (wParam=%zu lParam=%zu)",
                   wParam, lParam);
            RequestReconcile();
            return 0;

        case WM_DEVICECHANGE:
            // Inserimento/rimozione di un volume arriva in broadcast alla finestra di primo livello: è il segnale dispositivo più diretto.
            if (wParam == DBT_DEVICEARRIVAL ||
                wParam == DBT_DEVICEREMOVECOMPLETE) {
                Wh_Log(L"WM_DEVICECHANGE: wParam=0x%zX", wParam);
                RequestReconcile();
            }
            return TRUE;

        case WM_CLOSE:
            PostQuitMessage(0);
            return 0;
    }

    return DefWindowProcW(hwnd, message, wParam, lParam);
}

ULONG RegisterShellChangeNotifications(HWND hwnd) {
    PIDLIST_ABSOLUTE desktopPidl = nullptr;
    if (FAILED(SHGetKnownFolderIDList(FOLDERID_Desktop, 0, nullptr,
                                      &desktopPidl))) {
        return 0;
    }

    SHChangeNotifyEntry entry = {};
    entry.pidl = desktopPidl;
    entry.fRecursive = TRUE;

    // Questo pidl lo conserviamo noi e lo liberiamo alla cancellazione della registrazione.
    ULONG registration = SHChangeNotifyRegister(
        hwnd, SHCNRF_ShellLevel, kShellEvents, kMsgShellChange, 1, &entry);
    if (!registration) {
        Wh_Log(L"SHChangeNotifyRegister failed: %u", GetLastError());
        CoTaskMemFree(desktopPidl);
        return 0;
    }

    g_shellNotifyPidl = desktopPidl;
    return registration;
}

DWORD WINAPI WorkerThread(LPVOID) {
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    // Attenzione: il nome della classe finestra deve essere diverso a ogni caricamento.
    // Se si riusa un nome fisso, quando Windhawk ricarica la mod RegisterClassExW fallisce con "la classe esiste già" e la
    // finestra finisce agganciata alla WndProc della vecchia istanza DLL, già scaricata (g_unloading=true):
    // la sua Reconcile() restituisce subito, e timer, broadcast dispositivi e notifiche shell vengono tutti ingoiati.
    WCHAR className[64];
    swprintf(className, ARRAYSIZE(className),
             L"WindhawkDesktopExternalDrives_%llu", GetTickCount64());
    WNDCLASSEXW windowClass = {};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = WndProc;
    windowClass.hInstance = GetModuleHandleW(nullptr);
    windowClass.lpszClassName = className;
    if (!RegisterClassExW(&windowClass)) {
        Wh_Log(L"RegisterClassExW failed: %u", GetLastError());
    }

    // Attenzione: deve essere una finestra di primo livello per ricevere il broadcast WM_DEVICECHANGE di inserimento/rimozione volume
    // (le finestre solo-messaggi non ricevono broadcast). Qui si crea una finestra popup nascosta e senza attivazione, che non mostra nulla.
    HWND hwnd = CreateWindowExW(
        WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, className, L"", WS_POPUP, 0, 0,
        0, 0, nullptr, nullptr, windowClass.hInstance, nullptr);
    if (hwnd) {
        ShowWindow(hwnd, SW_HIDE);
        Wh_Log(L"Worker window created (class=%s, hwnd=%p)", className,
               (void*)hwnd);
    }
    if (!hwnd) {
        Wh_Log(L"CreateWindowExW failed: %u", GetLastError());
        if (SUCCEEDED(hr)) {
            CoUninitialize();
        }
        return 0;
    }

    ULONG shellRegistration = RegisterShellChangeNotifications(hwnd);

    Reconcile();

    // Ciclo principale: attesa su eventi invece di WM_TIMER, il controllo periodico non dipende dai messaggi finestra;
    // cambiamenti dispositivi / notifiche shell / cambiamenti impostazioni si limitano a impostare g_reconcileEvent.
    HANDLE waitHandles[2] = {g_stopEvent, g_reconcileEvent};
    for (;;) {
        int pollSeconds = GetSettings().pollSeconds;
        DWORD pollMs = pollSeconds > 0 ? (DWORD)pollSeconds * 1000 : INFINITE;

        // Quando c'è una notifica in attesa, limita l'attesa al tempo restante della finestra di limitazione, garantendo il reinvio
        // (con pollSeconds a 0 altrimenti si aspetterebbe all'infinito).
        if (g_namespaceNotifyPending) {
            DWORD elapsed = GetTickCount() - g_lastNamespaceNotifyTick;
            DWORD remaining = elapsed >= kNamespaceNotifyIntervalMs
                                  ? 50
                                  : kNamespaceNotifyIntervalMs - elapsed;
            if (remaining < pollMs) {
                pollMs = remaining;
            }
        }

        DWORD waitResult = MsgWaitForMultipleObjects(2, waitHandles, FALSE,
                                                    pollMs, QS_ALLINPUT);
        if (waitResult == WAIT_OBJECT_0) {
            Wh_Log(L"Stop event signalled");
            break;
        }

        bool settingsChanged = false;
        bool quitRequested = false;
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                Wh_Log(L"WM_QUIT received");
                quitRequested = true;
                break;
            }
            if (!msg.hwnd && msg.message == kMsgSettingsChanged) {
                settingsChanged = true;
                continue;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (quitRequested) {
            break;
        }

        bool isPoll = waitResult == WAIT_TIMEOUT;
        bool isRequested = waitResult == WAIT_OBJECT_0 + 1;
        if (isPoll || isRequested || settingsChanged) {
            if (isPoll) {
                Wh_Log(L"Poll tick (%d s)", pollSeconds);
            }
            Reconcile();
        }
    }

    if (shellRegistration) {
        SHChangeNotifyDeregister(shellRegistration);
    }
    if (g_shellNotifyPidl) {
        CoTaskMemFree(g_shellNotifyPidl);
        g_shellNotifyPidl = nullptr;
    }

    DestroyWindow(hwnd);
    UnregisterClassW(className, windowClass.hInstance);

    if (g_unloading) {
        // Percorso di scaricamento: tutta la pulizia e l'ultima notifica si completano in questo thread. Wh_ModUninit si limita ad
        // aspettare che questo thread finisca: appena restituisce, Windhawk chiama subito FreeLibrary e dopo non deve restare codice della mod
        // in esecuzione.
        if (RemoveAllNamespaceItems()) {
            NotifyShell(SHCNE_ASSOCCHANGED);
        }
    }

    Wh_Log(L"WorkerThread exiting (unloading=%d)", g_unloading ? 1 : 0);

    if (SUCCEEDED(hr)) {
        CoUninitialize();
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Punti di ingresso Windhawk
// ---------------------------------------------------------------------------

void ReleaseModResources() {
    if (g_hive) {
        RegCloseKey(g_hive);
        g_hive = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
    if (g_reconcileEvent) {
        CloseHandle(g_reconcileEvent);
        g_reconcileEvent = nullptr;
    }
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    // Sincronizza solo il processo che possiede la finestra del desktop. explorer.exe può avviarsi anche in altre forme:
    // /factory, -Embedding, `explorer.exe <folder>`, `explorer.exe /select,<file>`
    // e altri processi brevi. Condividono gli stessi elementi del registro: se anche lì si facesse pulizia e ricostruzione, si cancellerebbero gli elementi del processo desktop;
    // e se quel processo esce presto, quegli elementi restano mancanti. Lavora solo il processo a cui appartiene la finestra del desktop,
    // qualunque esso sia.
    DWORD shellPid = 0;
    if (HWND shellWindow = GetShellWindow()) {
        GetWindowThreadProcessId(shellWindow, &shellPid);
    }
    if (shellPid && shellPid != GetCurrentProcessId()) {
        Wh_Log(L"Not the shell process (shell pid=%lu), skipping", shellPid);
        return FALSE;
    }

    // Il modulo potrebbe essere riattivato nello stesso processo: qui bisogna azzerare lo stato.
    g_unloading = false;
    g_namespaceRefreshDone = false;

    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
    }
    if (g_reconcileEvent) {
        CloseHandle(g_reconcileEvent);
    }
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_reconcileEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_stopEvent || !g_reconcileEvent) {
        Wh_Log(L"CreateEvent failed: %u", GetLastError());
        return FALSE;
    }

    LoadSettings();

    // Hive privato: le definizioni degli elementi del desktop stanno nell'archiviazione della mod; questa versione corretta copia inoltre la definizione CLSID
    // nel vero HKCU (vedi Ram fork e README), così gli altri processi Explorer possono attivarla.
    if (!OpenHive()) {
        Wh_Log(L"Private hive is not available");
        ReleaseModResources();
        return FALSE;
    }
    if (!InstallHooks()) {
        Wh_Log(L"Registry hooks failed");
        ReleaseModResources();
        return FALSE;
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    // Gli hook diventano davvero attivi solo dopo che Wh_ModInit restituisce, e la prima sincronizzazione del thread di lavoro invia subito
    // SHCNE_ASSOCCHANGED. Avviare il thread qui garantisce che, quando il desktop rielenca, gli hook siano già al loro posto.
    // Clean stale leftovers from a previous run that ended without
    // Wh_ModUninit (sign-out, shutdown, Explorer restart, crash): mirrored
    // HKCU CLSID keys for all drive letters, hive items, and the shell's
    // Shell Extensions\Cached bookkeeping values. The worker then recreates
    // the items for currently attached drives.
    RemoveAllNamespaceItems();
    RemoveCachedShellExtensions();

    g_thread = CreateThread(nullptr, 0, WorkerThread, nullptr, 0, &g_threadId);
    if (!g_thread) {
        Wh_Log(L"CreateThread failed: %u", GetLastError());
    }
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");

    LoadSettings();

    // Avvisa sia con messaggio al thread sia con evento: basta che uno dei due canali funzioni.
    if (g_threadId) {
        PostThreadMessageW(g_threadId, kMsgSettingsChanged, 0, 0);
    }
    RequestReconcile();
}

void Wh_ModUninit() {
    Wh_Log(L">");

    g_unloading = true;

    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }
    if (g_thread) {
        // Attesa senza limite di tempo. Wh_ModUninit gira sul thread motore di Windhawk, non sul thread del desktop,
        // quindi aspettare qui non crea deadlock; ma dopo la restituzione la DLL viene scaricata subito, e non deve restare codice della mod in esecuzione
        // (pulizia e ultima notifica le completa il thread di lavoro stesso).
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    } else {
        // Il thread di lavoro non è mai partito, nessuna concorrenza: pulisci direttamente qui.
        if (RemoveAllNamespaceItems()) {
            NotifyShell(SHCNE_ASSOCCHANGED);
        }
    }

    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
    if (g_reconcileEvent) {
        CloseHandle(g_reconcileEvent);
        g_reconcileEvent = nullptr;
    }

    // La shell riscrive nel vero HKCU i segnalibri di questi CLSID: allo scaricamento vanno puliti insieme.
    RemoveCachedShellExtensions();

    // Chiudi l'handle dell'hive (il file resta nell'archiviazione della mod e si riusa alla prossima attivazione).
    if (g_hive) {
        RegCloseKey(g_hive);
        g_hive = nullptr;
    }


}
