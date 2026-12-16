// ==WindhawkMod==
// @id              win7-style-task-manager-restorer
// @name            Windows 7 Task Manager Restorer
// @description     This mod restores the Windows 7 Task Manager on Windows 10 and Windows 11
// @version         1.0.0
// @author          babamohammed
// @github          https://github.com/babamohammed2022
// @include         explorer.exe
// @exclude         winlogon.exe
// @include         launchtm.exe
// @include         cmd.exe
// @include         powershell.exe
// @include         taskmgr.exe
// @architecture    x86-64
// @compilerOptions -lbcrypt -lshlwapi -lshell32 -luser32 -ladvapi32 -lole32 -lgdi32 -lcomctl32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
This mod restores the Windows 7 Task Manager on Windows 10 and Windows 11. It downloads the executable (Microsoft build 10.0.22621) from the Microsoft
symbol server, verifies its SHA-256 and generates the language files (`.mui`).
No system file is modified.

The mod has been tested on Windows 10 21H2, Windows Server 2022,
Windows 11 24H2 and Windows Server 2025.

### Windows 10 21H2

![Classic Task Manager on Windows 10 21H2](https://raw.githubusercontent.com/babamohammed2022/windhawk-ai-lab/ci-results/user-evidence/windows-10-21h2.png)

### Windows Server 2022

![Classic Task Manager on Windows Server 2022](https://raw.githubusercontent.com/babamohammed2022/windhawk-ai-lab/ci-results/runs/48800646734/attempt-1/windhawk-test-results-windows-2022/taskmgr-launchtm.png)

### Windows Server 2025

![Classic Task Manager on Windows Server 2025](https://raw.githubusercontent.com/babamohammed2022/windhawk-ai-lab/ci-results/runs/48800646734/attempt-1/windhawk-test-results-windows-2025/taskmgr-launchtm.png)

## Features
* **Languages:** English, Italian, Spanish, French, Portuguese, German, Polish,
  Russian, Ukrainian and Simplified Chinese. Translation coverage varies by
  language; some text may appear in English or the system language.
* **Emergency hotkey:** Ctrl+Alt+Shift+T (configurable) closes classic Task
  Manager instances and opens the system Task Manager.
* **Windows XP style:** optionally hides the Services tab.
* **Launch interception:** handles Task Manager requests made by Explorer,
  the Windows Task Manager launcher (`LaunchTM.exe`), Command Prompt and
  Windows PowerShell. Keyboard-shortcut coverage depends on the Windows
  launch path and whether Windhawk loads the mod into the relevant process.

## Downloads and fallback
* The executable is downloaded from `msdl.microsoft.com` and cached in a
  private per-user folder inside Windhawk mod storage. Language resources are generated
  locally. Download is automatic; there is no setting to disable it.
  If private storage cannot be validated, Windows keeps its system Task Manager.
* Launch hooks never download files. Missing or invalid resources use the
  system Task Manager. Failed preparation is cached per host process until
  mod reload or completion of background setup.
* Download and preparation run in Explorer's background worker, with one retry
  after five seconds if setup fails. Waiting between attempts is cancellable
  during unload. After both attempts fail, reload the mod to retry setup.
* A failed classic launch falls back to the system Task Manager. Cancelling
  a UAC prompt does not trigger another launch.
* Prepared executables are revalidated before redirection; cached preparation
  does not bypass source SHA-256 or compatibility-copy checks.

## Diagnostics
Enable Windhawk logging to inspect resource preparation and Task Manager launches.
* `[Taskmgr][LAUNCH]` records the requesting host process and PID, launch API,
  selected executable, decision and result. Command-line arguments are not logged.
* `classic-process-created` confirms that CreateProcess reported success and
  includes the child PID when available. It does not prove UI initialization.
* `classic-request-accepted` means ShellExecute accepted the request; it does
  not by itself confirm that the classic process initialized successfully.
* `[Taskmgr][INSTANCE] kind=mod-classic` is emitted when the mod initializes
  inside its own classic Task Manager executable, with its PID and full path.
  This is the confirmation that the mod's executable actually started, not
  just that a launch request was accepted. It does not prove the UI is ready.
* `kind=non-mod-taskmgr` identifies a Task Manager executable outside the mod's
  two supported executable paths. No interface hooks are installed there.
* `system-fallback`, `system-request-accepted`, `system-process-created`,
  launch failures and cancellation are logged separately. A fallback uses
  the system executable, whose interface depends on the Windows version.
* Instance confirmation requires Windhawk to load this mod into `taskmgr.exe`.
  Its absence alone is not proof of a failed launch.

## Compatibility
* Compatibility and shortcut routing vary by Windows build and Windhawk setup.
  Linux/Wine testbench results are not a substitute for Windows runtime testing.
* If `GetTempPath2W` is unavailable, a private compatibility copy is created.
  The original downloaded executable is kept unchanged; the patched copy's
  digital signature is no longer valid.
* Translated menu captions have access keys and retain the original accelerator
  table. Visual layout, access-key conflicts and keyboard navigation should be
  checked on the target Windows installation.
*/
// ==/WindhawkModReadme==

// Reviewer note: detailed validation evidence and limits are recorded in
// docs/taskmgr-validation.md in the windhawk-ai-lab repository. Server 2025 probes verify private-image PID + visible-window ownership,
// not only launch-request acceptance. Win10 21H2 evidence is user-reported.
// Server 2022 and 2025 passed 3 launch probes each in workflow run 48800646734.
// Windows 11 24H2: user-confirmed working in a separate manual test.
// The Italian screenshot is Windows 10 21H2, not Windows 11 24H2.
// Do not infer desktop-Windows coverage from a shared Server build family.

// Real-Windows navigation smoke test (runtime source: 4a1ab004d47d4136b2246ffaee56d7f5cfcb7809).
// Evidence: https://github.com/babamohammed2022/windhawk-ai-lab/actions/runs/48816360290
// Server 2022 10.0.20348.5870 and Server 2025 10.0.26100.33828, x64, English,
// xpStyle=false, hotkeyEnabled=false. On EACH OS, the private Task Manager
// executable and its PID-owned visible window were verified before navigation.
// Keyboard Ctrl+Tab traversed all six tabs (Applications, Processes, Services,
// Performance, Networking, Users) and returned to the initial tab. Expected
// selection indexes matched at each step; the window remained responsive.
// File, Options and View menus each opened and closed; GUI-thread menu flags
// confirmed both states. Result: 9/9 navigation checks passed on each OS.
// No application crash/hang events (1000/1001/1002) were detected during these
// sessions; both builds reported zero compiler warnings. Screenshots and
// navigation.json are stored with the run artifacts and in ci-results under
// runs/48816360290/attempt-1/windhawk-test-results-windows-{2022,2025}/.
// These results predate the per-user-storage hardening; see the newer test
// result comment before treating them as validation of the security changes.
// Limits: short read-only smoke test, not an exhaustive error/stability test.
// No process termination, service changes, UAC, XP-style UI, localized UI,
// context-menu actions, reboot/unload restoration or stress tests were asserted.
// The Services-caption fix has separate fixture coverage for all 10 languages;
// it was compiled here, but xpStyle=false means this run does NOT exercise it.

// ==WindhawkModSettings==
/*
- hotkeyEnabled: true
  $name: Emergency hotkey
  $description: This setting enables the hotkey that opens the modern Task Manager.
- hotkeyKey: T
  $name: Hotkey letter
  $description: This setting chooses the letter used together with Ctrl+Alt+Shift.
- xpStyle: false
  $name: Windows XP style
  $description: This setting hides the Services tab of the classic Task Manager. Reopen it to apply.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <windows.h>
#include <commctrl.h>
#include <bcrypt.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <tlhelp32.h>
#include <aclapi.h>
#include <sddl.h>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <map>
#include <mutex>
#include <string>
#include <utility>
#include <vector>

// ---- MUI generation (portable code) ----
using Bytes = std::vector<uint8_t>;

// Columns: 0 Italian, 1 Spanish, 2 French, 3 Portuguese. -1 means English.
struct Translation { const char16_t* en; const char16_t* tr[4]; };
static const Translation kTranslations[] = {
    {u"&File",
     {u"&File", u"&Archivo", u"&Fichier", u"&Arquivo"}},
    {u"&New Task (Run...)",
     {u"&Nuova attività (Esegui...)", u"&Nueva tarea (Ejecutar...)", u"&Nouvelle tâche (Exécuter...)", u"&Nova tarefa (Executar...)"}},
    {u"E&xit Task Manager",
     {u"E&sci da Gestione attività", u"&Salir del Administrador de tareas", u"&Quitter le Gestionnaire des tâches", u"&Sair do Gerenciador de Tarefas"}},
    {u"&Options",
     {u"&Opzioni", u"&Opciones", u"&Options", u"&Opções"}},
    {u"&Always On Top",
     {u"Sempre in &primo piano", u"Siempre &visible", u"Toujours &visible", u"Sempre &visível"}},
    {u"&Always on Top",
     {u"Sempre in &primo piano", u"Siempre &visible", u"Toujours &visible", u"Sempre &visível"}},
    {u"&Minimize On Use",
     {u"Riduci a &icona dopo l'uso", u"&Minimizar al usar", u"&Réduire après utilisation", u"&Minimizar ao usar"}},
    {u"&Hide When Minimized",
     {u"&Nascondi se ridotto a icona", u"&Ocultar al minimizar", u"&Masquer si réduit", u"&Ocultar quando minimizado"}},
    {u"&View",
     {u"&Visualizza", u"&Ver", u"&Affichage", u"E&xibir"}},
    {u"&Refresh Now\tF5",
     {u"&Aggiorna ora\tF5", u"&Actualizar ahora\tF5", u"&Actualiser maintenant\tF5", u"&Atualizar agora\tF5"}},
    {u"&Update Speed",
     {u"&Velocità di aggiornamento", u"&Velocidad de actualización", u"&Vitesse d'actualisation", u"&Velocidade de atualização"}},
    {u"&High",
     {u"&Alta", u"&Alta", u"&Haute", u"&Alta"}},
    {u"&Normal",
     {u"&Normale", u"&Normal", u"&Normale", u"&Normal"}},
    {u"&Low",
     {u"&Bassa", u"&Baja", u"&Basse", u"&Baixa"}},
    {u"&Paused",
     {u"In &pausa", u"En &pausa", u"En &pause", u"&Pausada"}},
    {u"&Windows",
     {u"&Finestre", u"Ve&ntanas", u"Fe&nêtres", u"&Janelas"}},
    {u"Tile &Horizontally",
     {u"Affianca &orizzontalmente", u"Mosaico &horizontal", u"Mosaïque &horizontale", u"Lado a lado &horizontalmente"}},
    {u"Tile &Vertically",
     {u"Affianca &verticalmente", u"Mosaico &vertical", u"Mosaïque &verticale", u"Lado a lado &verticalmente"}},
    {u"&Minimize",
     {u"&Riduci a icona", u"&Minimizar", u"&Réduire", u"&Minimizar"}},
    {u"Ma&ximize",
     {u"&Ingrandisci", u"Ma&ximizar", u"A&grandir", u"Ma&ximizar"}},
    {u"&Cascade",
     {u"&Sovrapponi", u"&Cascada", u"&Cascade", u"&Cascata"}},
    {u"&Bring To Front",
     {u"&Porta in primo piano", u"&Traer al frente", u"&Mettre au premier plan", u"&Trazer para frente"}},
    {u"&Help",
     {u"&?", u"Ay&uda", u"&?", u"Aj&uda"}},
    {u"Task Manager &Help Topics\tF1",
     {u"&Guida di Gestione attività\tF1", u"Temas de &Ayuda\tF1", u"Rubriques d'&aide\tF1", u"Tópicos da &Ajuda\tF1"}},
    {u"&About Task Manager",
     {u"&Informazioni su Gestione attività", u"A&cerca del Administrador de tareas", u"À &propos du Gestionnaire des tâches", u"&Sobre o Gerenciador de Tarefas"}},
    {u"&Open File Location",
     {u"Apri &percorso file", u"Abrir la &ubicación del archivo", u"Ouvrir l'&emplacement du fichier", u"Abrir &local do arquivo"}},
    {u"&End Process",
     {u"&Termina processo", u"&Terminar proceso", u"Ar&rêter le processus", u"&Finalizar processo"}},
    {u"End Process &Tree",
     {u"Termina &albero processi", u"Terminar el á&rbol de procesos", u"Arrêter l'&arborescence de processus", u"Finalizar ár&vore de processos"}},
    {u"&Debug",
     {u"&Debug", u"&Depurar", u"&Déboguer", u"&Depurar"}},
    {u"UAC &Virtualization",
     {u"&Virtualizzazione UAC", u"&Virtualización de UAC", u"&Virtualisation UAC", u"&Virtualização do UAC"}},
    {u"&Create Dump File",
     {u"&Crea file di dump", u"&Crear archivo de volcado", u"&Créer un fichier de vidage", u"&Criar arquivo de despejo"}},
    {u"Create &Dump File",
     {u"Crea file di &dump", u"Crear archivo de &volcado", u"Créer un fichier de &vidage", u"Criar arquivo de &despejo"}},
    {u"Set &Priority",
     {u"Imposta p&riorità", u"Establecer &prioridad", u"Définir la &priorité", u"Definir &prioridade"}},
    {u"&Realtime",
     {u"&Tempo reale", u"Tiempo &real", u"Temps &réel", u"Tempo &real"}},
    {u"&Above Normal",
     {u"Superiore al &normale", u"Por &encima de lo normal", u"Supérieure à la &normale", u"&Acima do normal"}},
    {u"&Below Normal",
     {u"In&feriore al normale", u"Por &debajo de lo normal", u"&Inférieure à la normale", u"A&baixo do normal"}},
    {u"Set &Affinity...",
     {u"Imposta a&ffinità...", u"Establecer a&finidad...", u"Définir l'a&ffinité...", u"Definir a&finidade..."}},
    {u"P&roperties",
     {u"Propr&ietà", u"P&ropiedades", u"P&ropriétés", u"P&ropriedades"}},
    {u"Go to &Service(s)",
     {u"Vai ai &servizi", u"Ir a &servicios", u"Accéder aux &services", u"Ir para &serviço(s)"}},
    {u"&Switch To",
     {u"&Passa a", u"&Pasar a", u"&Basculer vers", u"&Alternar para"}},
    {u"&End Task",
     {u"&Termina attività", u"&Finalizar tarea", u"&Fin de tâche", u"&Finalizar tarefa"}},
    {u"&Go To Process",
     {u"&Vai al processo", u"&Ir al proceso", u"&Aller dans le processus", u"&Ir para o processo"}},
    {u"New Task (&Run...)",
     {u"Nuova attività (&Esegui...)", u"Nueva tarea (&Ejecutar...)", u"Nouvelle tâche (&Exécuter...)", u"Nova tarefa (&Executar...)"}},
    {u"&CPU History",
     {u"Cronologia &CPU", u"Historial de &CPU", u"Historique de l'&UC", u"Histórico da &CPU"}},
    {u"&One Graph, All CPUs",
     {u"&Un grafico per tutte le CPU", u"&Un gráfico, todas las CPU", u"&Un graphique, tous les UC", u"&Um gráfico, todas as CPUs"}},
    {u"One Graph &Per CPU",
     {u"Un grafico per &CPU", u"Un gráfico &por CPU", u"Un graphique &par UC", u"Um gráfico &por CPU"}},
    {u"One Graph Per &NUMA Node",
     {u"Un grafico per nodo &NUMA", u"Un gráfico por nodo &NUMA", u"Un graphique par nœud &NUMA", u"Um gráfico por nó &NUMA"}},
    {u"&Show Kernel Times",
     {u"Mostra tempi &kernel", u"&Mostrar tiempos de kernel", u"Afficher les temps du &noyau", u"&Mostrar tempos do kernel"}},
    {u"&Show 16-bit tasks",
     {u"Mostra attività a &16 bit", u"&Mostrar tareas de 16 bits", u"&Afficher les tâches 16 bits", u"&Mostrar tarefas de 16 bits"}},
    {u"&Select Columns...",
     {u"&Seleziona colonne...", u"&Seleccionar columnas...", u"&Sélectionner les colonnes...", u"&Selecionar colunas..."}},
    {u"&Restore",
     {u"&Ripristina", u"&Restaurar", u"&Restaurer", u"&Restaurar"}},
    {u"&Close",
     {u"&Chiudi", u"&Cerrar", u"&Fermer", u"&Fechar"}},
    {u"&Network Adapter History",
     {u"Cronologia scheda di &rete", u"Historial del adaptador de &red", u"Historique de la carte &réseau", u"Histórico do adaptador de &rede"}},
    {u"&Show Full Account Name",
     {u"Mostra &nome account completo", u"&Mostrar nombre de cuenta completo", u"&Afficher le nom complet du compte", u"&Mostrar nome completo da conta"}},
    {u"&Send Message...",
     {u"&Invia messaggio...", u"&Enviar mensaje...", u"&Envoyer un message...", u"&Enviar mensagem..."}},
    {u"&Connect",
     {u"&Connetti", u"&Conectar", u"&Connecter", u"&Conectar"}},
    {u"&Disconnect",
     {u"&Disconnetti", u"&Desconectar", u"&Déconnecter", u"&Desconectar"}},
    {u"&Log Off",
     {u"Disco&nnetti utente", u"Cerrar &sesión", u"&Fermer la session", u"Fazer &logoff"}},
    {u"&Logoff",
     {u"Disco&nnetti utente", u"Cerrar &sesión", u"&Fermer la session", u"Fazer &logoff"}},
    {u"&Remote Control",
     {u"Controllo &remoto", u"Control &remoto", u"Contrôle à &distance", u"Controle &remoto"}},
    {u"&Start Service",
     {u"&Avvia servizio", u"&Iniciar servicio", u"&Démarrer le service", u"&Iniciar serviço"}},
    {u"S&top Service",
     {u"A&rresta servizio", u"&Detener servicio", u"A&rrêter le service", u"&Parar serviço"}},
    {u"Go to &Process",
     {u"Vai al &processo", u"Ir a &proceso", u"Accéder au &processus", u"Ir para &processo"}},
    {u"Performance",
     {u"Prestazioni", u"Rendimiento", u"Performance", u"Desempenho"}},
    {u"CPU Usage",
     {u"Uso CPU", u"Uso de CPU", u"Utilisation UC", u"Uso de CPU"}},
    {u"CPU Usage Display",
     {u"Indicatore uso CPU", u"Indicador de uso de CPU", u"Affichage de l'utilisation UC", u"Exibição do uso de CPU"}},
    {u"Memory Usage Display",
     {u"Indicatore memoria", u"Indicador de memoria", u"Affichage de la mémoire", u"Exibição da memória"}},
    {u"Memory Usage History",
     {u"Cronologia memoria", u"Historial de memoria", u"Historique de la mémoire", u"Histórico de memória"}},
    {u"CPU Usage History",
     {u"Cronologia uso CPU", u"Historial de uso de CPU", u"Historique d'utilisation UC", u"Histórico de uso de CPU"}},
    {u"Memory",
     {u"Memoria", u"Memoria", u"Mémoire", u"Memória"}},
    {u"Physical Memory Usage History",
     {u"Cronologia uso memoria fisica", u"Historial de uso de memoria física", u"Historique de la mémoire physique", u"Histórico da memória física"}},
    {u"System",
     {u"Sistema", u"Sistema", u"Système", u"Sistema"}},
    {u"Handles",
     {u"Handle", u"Identificadores", u"Handles", u"Identificadores"}},
    {u"Threads",
     {u"Thread", u"Subprocesos", u"Threads", u"Threads"}},
    {u"Processes",
     {u"Processi", u"Procesos", u"Processus", u"Processos"}},
    {u"Up Time",
     {u"Tempo attività", u"Tiempo activo", u"Temps d'activité", u"Tempo ativo"}},
    {u"Commit (MB)",
     {u"Commit (MB)", u"Confirmada (MB)", u"Validation (Mo)", u"Confirmação (MB)"}},
    {u"Commit (GB)",
     {u"Commit (GB)", u"Confirmada (GB)", u"Validation (Go)", u"Confirmação (GB)"}},
    {u"Total",
     {u"Totale", u"Total", u"Total", u"Total"}},
    {u"Cached",
     {u"Cache", u"En caché", u"En cache", u"Em cache"}},
    {u"Available",
     {u"Disponibile", u"Disponible", u"Disponible", u"Disponível"}},
    {u"Free",
     {u"Libera", u"Libre", u"Libre", u"Livre"}},
    {u"Paged",
     {u"Di paging", u"Paginado", u"Paginée", u"Paginado"}},
    {u"Nonpaged",
     {u"Non di paging", u"No paginado", u"Non paginée", u"Não paginado"}},
    {u"Physical Memory (MB)",
     {u"Memoria fisica (MB)", u"Memoria física (MB)", u"Mémoire physique (Mo)", u"Memória física (MB)"}},
    {u"Kernel Memory (MB)",
     {u"Memoria kernel (MB)", u"Memoria de kernel (MB)", u"Mémoire du noyau (Mo)", u"Memória do kernel (MB)"}},
    {u"&Resource Monitor...",
     {u"Monitoraggio &risorse...", u"Monitor de &recursos...", u"Moniteur de &ressources...", u"Monitor de &Recursos..."}},
    {u"Networking",
     {u"Rete", u"Funciones de red", u"Mise en réseau", u"Rede"}},
    {u"Totals",
     {u"Totali", u"Totales", u"Totaux", u"Totais"}},
    {u"No Active Network Adapters Found.",
     {u"Nessuna scheda di rete attiva.", u"No se encontraron adaptadores de red activos.", u"Aucune carte réseau active.", u"Nenhum adaptador de rede ativo."}},
    {u"&Show processes from all users",
     {u"&Mostra i processi di tutti gli utenti", u"&Mostrar procesos de todos los usuarios", u"&Afficher les processus de tous les utilisateurs", u"&Mostrar processos de todos os usuários"}},
    {u"Applications",
     {u"Applicazioni", u"Aplicaciones", u"Applications", u"Aplicativos"}},
    {u"Tasks",
     {u"Attività", u"Tareas", u"Tâches", u"Tarefas"}},
    {u"Task",
     {u"Attività", u"Tarea", u"Tâche", u"Tarefa"}},
    {u"&New Task...",
     {u"&Nuova attività...", u"&Nueva tarea...", u"&Nouvelle tâche...", u"&Nova tarefa..."}},
    {u"Select Process Page Columns",
     {u"Seleziona colonne dei processi", u"Seleccionar columnas de procesos", u"Colonnes de la page Processus", u"Selecionar colunas de processos"}},
    {u"OK",
     {u"OK", u"Aceptar", u"OK", u"OK"}},
    {u"Cancel",
     {u"Annulla", u"Cancelar", u"Annuler", u"Cancelar"}},
    {u"Select the columns that will appear on the Process page of Task Manager.",
     {u"Selezionare le colonne della scheda Processi.", u"Seleccione las columnas de la ficha Procesos.", u"Sélectionnez les colonnes de l'onglet Processus.", u"Selecione as colunas da guia Processos."}},
    {u"Select the columns that will appear on the Users page of Task Manager.",
     {u"Selezionare le colonne della scheda Utenti.", u"Seleccione las columnas de la ficha Usuarios.", u"Sélectionnez les colonnes de l'onglet Utilisateurs.", u"Selecione as colunas da guia Usuários."}},
    {u"Select the columns that will appear on the Networking page of Task Manager.",
     {u"Selezionare le colonne della scheda Rete.", u"Seleccione las columnas de la ficha Funciones de red.", u"Sélectionnez les colonnes de l'onglet Mise en réseau.", u"Selecione as colunas da guia Rede."}},
    {u"Select User Page Columns",
     {u"Seleziona colonne degli utenti", u"Seleccionar columnas de usuarios", u"Colonnes de la page Utilisateurs", u"Selecionar colunas de usuários"}},
    {u"Select Networking Page Columns",
     {u"Seleziona colonne di rete", u"Seleccionar columnas de red", u"Colonnes de la page réseau", u"Selecionar colunas de rede"}},
    {u"Columns",
     {u"Colonne", u"Columnas", u"Colonnes", u"Colunas"}},
    {u"Processor Affinity",
     {u"Affinità processori", u"Afinidad del procesador", u"Affinité du processeur", u"Afinidade do processador"}},
    {u"Which processors are allowed to run \"%s\"?",
     {u"Quali processori possono eseguire \"%s\"?", u"¿Qué procesadores pueden ejecutar \"%s\"?", u"Quels processeurs peuvent exécuter \"%s\" ?", u"Quais processadores podem executar \"%s\"?"}},
    {u"Processors",
     {u"Processori", u"Procesadores", u"Processeurs", u"Processadores"}},
    {u"Processor Group:",
     {u"Gruppo di processori:", u"Grupo de procesadores:", u"Groupe de processeurs :", u"Grupo de processadores:"}},
    {u"User Name",
     {u"Nome utente", u"Nombre de usuario", u"Nom d'utilisateur", u"Nome de usuário"}},
    {u"&Status",
     {u"&Stato", u"E&stado", u"&Statut", u"&Status"}},
    {u"&Client Name",
     {u"Nome &client", u"Nombre de &cliente", u"Nom du &client", u"Nome do &cliente"}},
    {u"S&ession",
     {u"S&essione", u"Se&sión", u"S&ession", u"Se&ssão"}},
    {u"Remote Control",
     {u"Controllo remoto", u"Control remoto", u"Contrôle à distance", u"Controle remoto"}},
    {u"Hot key",
     {u"Tasto di scelta rapida", u"Tecla de acceso rápido", u"Touche d'accès rapide", u"Tecla de atalho"}},
    {u"Send Message",
     {u"Invia messaggio", u"Enviar mensaje", u"Envoyer un message", u"Enviar mensagem"}},
    {u"&Message title:",
     {u"&Titolo del messaggio:", u"&Título del mensaje:", u"&Titre du message :", u"&Título da mensagem:"}},
    {u"Me&ssage:",
     {u"Me&ssaggio:", u"&Mensaje:", u"Me&ssage :", u"Me&nsagem:"}},
    {u"Connect Password Required",
     {u"Password richiesta", u"Se requiere contraseña", u"Mot de passe requis", u"Senha necessária"}},
    {u"Enter the selected User's password:",
     {u"Password dell'utente selezionato:", u"Contraseña del usuario seleccionado:", u"Mot de passe de l'utilisateur :", u"Senha do usuário selecionado:"}},
    {u"Enter the selected User's password.",
     {u"Immettere la password dell'utente selezionato.", u"Escriba la contraseña del usuario seleccionado.", u"Entrez le mot de passe de l'utilisateur sélectionné.", u"Digite a senha do usuário selecionado."}},
    {u"Dumping Process",
     {u"Creazione dump", u"Volcando proceso", u"Vidage du processus", u"Despejando processo"}},
    {u"Please wait while the process is written to the file...",
     {u"Scrittura del processo su file in corso...", u"Espere mientras el proceso se escribe en el archivo...", u"Écriture du processus dans le fichier...", u"Aguarde a gravação do processo no arquivo..."}},
    {u"The file has been successfully created.\n\nThe file is located at:",
     {u"File creato correttamente.\n\nIl file si trova in:", u"El archivo se creó correctamente.\n\nEl archivo se encuentra en:", u"Le fichier a été créé.\n\nEmplacement du fichier :", u"O arquivo foi criado.\n\nO arquivo está em:"}},
    {u"Users",
     {u"Utenti", u"Usuarios", u"Utilisateurs", u"Usuários"}},
    {u"Services",
     {u"Servizi", u"Servicios", u"Services", u"Serviços"}},
    {u"Loading...",
     {u"Caricamento...", u"Cargando...", u"Chargement...", u"Carregando..."}},
    {u"&Services...",
     {u"&Servizi...", u"&Servicios...", u"&Services...", u"&Serviços..."}},
    {u"Active",
     {u"Attivo", u"Activo", u"Actif", u"Ativo"}},
    {u"Disconnected",
     {u"Disconnesso", u"Desconectado", u"Déconnecté", u"Desconectado"}},
    {u"Unknown",
     {u"Sconosciuto", u"Desconocido", u"Inconnu", u"Desconhecido"}},
    {u"User",
     {u"Utente", u"Usuario", u"Utilisateur", u"Usuário"}},
    {u"Status",
     {u"Stato", u"Estado", u"Statut", u"Status"}},
    {u"State",
     {u"Stato", u"Estado", u"État", u"Estado"}},
    {u"Client Name",
     {u"Nome client", u"Nombre de cliente", u"Nom du client", u"Nome do cliente"}},
    {u"Session",
     {u"Sessione", u"Sesión", u"Session", u"Sessão"}},
    {u"Session ID",
     {u"ID sessione", u"Id. de sesión", u"ID de session", u"ID da sessão"}},
    {u"If you log off a user, their unsaved data might be lost.",
     {u"Disconnettendo un utente, i dati non salvati potrebbero andare persi.", u"Si cierra la sesión de un usuario, podrían perderse datos no guardados.", u"La fermeture de session peut entraîner la perte de données non enregistrées.", u"Ao fazer logoff de um usuário, dados não salvos podem ser perdidos."}},
    {u"Do you want to continue?",
     {u"Continuare?", u"¿Desea continuar?", u"Voulez-vous continuer ?", u"Deseja continuar?"}},
    {u"Log off user",
     {u"Disconnetti utente", u"Cerrar sesión de usuario", u"Fermer la session", u"Fazer logoff do usuário"}},
    {u"Are you sure you want to disconnect the selected user(s)?",
     {u"Disconnettere gli utenti selezionati?", u"¿Desconectar los usuarios seleccionados?", u"Déconnecter les utilisateurs sélectionnés ?", u"Desconectar os usuários selecionados?"}},
    {u"Disconnect user",
     {u"Disconnetti utente", u"Desconectar usuario", u"Déconnecter l'utilisateur", u"Desconectar usuário"}},
    {u"Continuing",
     {u"Ripresa in corso", u"Continuando", u"Reprise", u"Continuando"}},
    {u"Pausing",
     {u"Sospensione", u"Pausando", u"Suspension", u"Pausando"}},
    {u"Paused",
     {u"In pausa", u"En pausa", u"Suspendu", u"Pausado"}},
    {u"Running",
     {u"In esecuzione", u"En ejecución", u"En cours d'exécution", u"Em execução"}},
    {u"Starting",
     {u"Avvio", u"Iniciando", u"Démarrage", u"Iniciando"}},
    {u"Stopping",
     {u"Arresto", u"Deteniendo", u"Arrêt en cours", u"Parando"}},
    {u"Stopped",
     {u"Arrestato", u"Detenido", u"Arrêté", u"Parado"}},
    {u"Name",
     {u"Nome", u"Nombre", u"Nom", u"Nome"}},
    {u"Description",
     {u"Descrizione", u"Descripción", u"Description", u"Descrição"}},
    {u"Group",
     {u"Gruppo", u"Grupo", u"Groupe", u"Grupo"}},
    {u"Unable to Start Service",
     {u"Impossibile avviare il servizio", u"No se puede iniciar el servicio", u"Impossible de démarrer le service", u"Não é possível iniciar o serviço"}},
    {u"Unable to Stop Service",
     {u"Impossibile arrestare il servizio", u"No se puede detener el servicio", u"Impossible d'arrêter le service", u"Não é possível parar o serviço"}},
    {u"N/A",
     {u"N/D", u"N/D", u"N/D", u"N/D"}},
    {u"Create New Task",
     {u"Crea nuova attività", u"Crear nueva tarea", u"Créer une tâche", u"Criar nova tarefa"}},
    {u"Type the name of a program, folder, document, or Internet resource, and Windows will open it for you.",
     {u"Digitare il nome di un programma, cartella, documento o risorsa Internet da aprire.", u"Escriba el nombre del programa, carpeta, documento o recurso de Internet que desea abrir.", u"Entrez le nom d'un programme, dossier, document ou ressource Internet à ouvrir.", u"Digite o nome de um programa, pasta, documento ou recurso da Internet a abrir."}},
    {u"Windows Task Manager",
     {u"Gestione attività Windows", u"Administrador de tareas de Windows", u"Gestionnaire des tâches de Windows", u"Gerenciador de Tarefas do Windows"}},
    {u"Task Manager",
     {u"Gestione attività", u"Administrador de tareas", u"Gestionnaire des tâches", u"Gerenciador de Tarefas"}},
    {u"System Idle Process",
     {u"Processo di inattività del sistema", u"Proceso inactivo del sistema", u"Processus inactif du système", u"Processo ocioso do sistema"}},
    {u"Task Manager Warning",
     {u"Avviso di Gestione attività", u"Advertencia del Administrador de tareas", u"Avertissement du Gestionnaire des tâches", u"Aviso do Gerenciador de Tarefas"}},
    {u"Low",
     {u"Bassa", u"Baja", u"Basse", u"Baixa"}},
    {u"High",
     {u"Alta", u"Alta", u"Haute", u"Alta"}},
    {u"Realtime",
     {u"Tempo reale", u"Tiempo real", u"Temps réel", u"Tempo real"}},
    {u"Normal",
     {u"Normale", u"Normal", u"Normale", u"Normal"}},
    {u"Above Normal",
     {u"Superiore al normale", u"Por encima de lo normal", u"Supérieure à la normale", u"Acima do normal"}},
    {u"Below Normal",
     {u"Inferiore al normale", u"Por debajo de lo normal", u"Inférieure à la normale", u"Abaixo do normal"}},
    {u"The operation could not be completed.%n%n%1",
     {u"Impossibile completare l'operazione.%n%n%1", u"No se pudo completar la operación.%n%n%1", u"Impossible de terminer l'opération.%n%n%1", u"Não foi possível concluir a operação.%n%n%1"}},
    {u"Unable to Terminate Process",
     {u"Impossibile terminare il processo", u"No se puede terminar el proceso", u"Impossible d'arrêter le processus", u"Não é possível finalizar o processo"}},
    {u"Unable to Attach Debugger",
     {u"Impossibile connettere il debugger", u"No se puede adjuntar el depurador", u"Impossible d'attacher le débogueur", u"Não é possível anexar o depurador"}},
    {u"Unable to Change Priority",
     {u"Impossibile cambiare la priorità", u"No se puede cambiar la prioridad", u"Impossible de modifier la priorité", u"Não é possível alterar a prioridade"}},
    {u"The operation is not valid for this process.",
     {u"Operazione non valida per questo processo.", u"La operación no es válida para este proceso.", u"Opération non valide pour ce processus.", u"A operação não é válida para este processo."}},
    {u"Not Responding",
     {u"Non risponde", u"No responde", u"Pas de réponse", u"Não respondendo"}},
    {u"Task Manager has been disabled by your administrator.",
     {u"Gestione attività è stato disabilitato dall'amministratore.", u"El administrador ha deshabilitado el Administrador de tareas.", u"Le Gestionnaire des tâches a été désactivé par votre administrateur.", u"O Gerenciador de Tarefas foi desabilitado pelo administrador."}},
    {u"Do you want to end '%s'?",
     {u"Terminare '%s'?", u"¿Desea terminar '%s'?", u"Voulez-vous arrêter '%s' ?", u"Deseja finalizar '%s'?"}},
    {u"If an open program is associated with this process, it will close and you will lose any unsaved data. If you end a system process, it might result in an unstable system. Are you sure you want to continue?",
     {u"I programmi associati verranno chiusi e i dati non salvati andranno persi. Terminare un processo di sistema può rendere instabile il computer. Continuare?", u"Los programas asociados se cerrarán y se perderán los datos no guardados. Terminar un proceso del sistema puede causar inestabilidad. ¿Desea continuar?", u"Les programmes associés seront fermés et les données non enregistrées perdues. L'arrêt d'un processus système peut rendre le système instable. Continuer ?", u"Os programas associados serão fechados e dados não salvos serão perdidos. Finalizar um processo do sistema pode causar instabilidade. Deseja continuar?"}},
    {u"End process",
     {u"Termina processo", u"Terminar proceso", u"Arrêter le processus", u"Finalizar processo"}},
    {u"Do you want to change the priority of '%s'?",
     {u"Cambiare la priorità di '%s'?", u"¿Desea cambiar la prioridad de '%s'?", u"Modifier la priorité de '%s' ?", u"Deseja alterar a prioridade de '%s'?"}},
    {u"Changing the priority of certain processes could cause system instability.",
     {u"La modifica della priorità di alcuni processi può rendere instabile il sistema.", u"Cambiar la prioridad de algunos procesos puede causar inestabilidad.", u"La modification de la priorité de certains processus peut rendre le système instable.", u"Alterar a prioridade de certos processos pode causar instabilidade."}},
    {u"Change priority",
     {u"Cambia priorità", u"Cambiar prioridad", u"Modifier la priorité", u"Alterar prioridade"}},
    {u"Do you want to end the system process '%s'?",
     {u"Terminare il processo di sistema '%s'?", u"¿Desea terminar el proceso del sistema '%s'?", u"Arrêter le processus système '%s' ?", u"Deseja finalizar o processo do sistema '%s'?"}},
    {u"Shut down",
     {u"Arresta", u"Apagar", u"Arrêter", u"Desligar"}},
    {u"Abandon unsaved data and shut down.",
     {u"Ignora i dati non salvati e arresta.", u"Abandonar los datos no guardados y apagar.", u"Abandonner les données non enregistrées et arrêter.", u"Descartar dados não salvos e desligar."}},
    {u"Ending this process will shut down the operating system immediately.  You will lose all unsaved data.  Are you sure you want to continue?",
     {u"La chiusura di questo processo arresterà subito il sistema. I dati non salvati andranno persi. Continuare?", u"Al terminar este proceso se apagará el sistema inmediatamente. Perderá los datos no guardados. ¿Desea continuar?", u"L'arrêt de ce processus arrêtera immédiatement le système. Les données non enregistrées seront perdues. Continuer ?", u"Finalizar este processo desligará o sistema imediatamente. Dados não salvos serão perdidos. Deseja continuar?"}},
    {u"Do you want to end the process tree of '%s'?",
     {u"Terminare l'albero dei processi di '%s'?", u"¿Desea terminar el árbol de procesos de '%s'?", u"Arrêter l'arborescence de processus de '%s' ?", u"Deseja finalizar a árvore de processos de '%s'?"}},
    {u"If open programs or processes are associated with this process tree, they will close and you will lose any unsaved data. If you end a system process, it might result in an unstable system. Are you sure you want to continue?",
     {u"I programmi e processi dell'albero verranno chiusi e i dati non salvati andranno persi. Terminare un processo di sistema può rendere instabile il computer. Continuare?", u"Los programas y procesos del árbol se cerrarán y se perderán los datos no guardados. Terminar un proceso del sistema puede causar inestabilidad. ¿Desea continuar?", u"Les programmes et processus de l'arborescence seront fermés et les données non enregistrées perdues. L'arrêt d'un processus système peut rendre le système instable. Continuer ?", u"Os programas e processos da árvore serão fechados e dados não salvos serão perdidos. Finalizar um processo do sistema pode causar instabilidade. Deseja continuar?"}},
    {u"End process tree",
     {u"Termina albero processi", u"Terminar árbol de procesos", u"Arrêter l'arborescence", u"Finalizar árvore de processos"}},
    {u"Image Name",
     {u"Nome immagine", u"Nombre de imagen", u"Nom de l'image", u"Nome da imagem"}},
    {u"CPU Time",
     {u"Tempo CPU", u"Tiempo de CPU", u"Temps UC", u"Tempo de CPU"}},
    {u"Working Set (Memory)",
     {u"Working set (memoria)", u"Espacio de trabajo (memoria)", u"Plage de travail (mémoire)", u"Conjunto de trabalho (memória)"}},
    {u"Memory (Private Working Set)",
     {u"Memoria (working set privato)", u"Memoria (espacio de trabajo privado)", u"Mémoire (plage de travail privée)", u"Memória (conjunto de trabalho privativo)"}},
    {u"Page Faults",
     {u"Errori di pagina", u"Errores de página", u"Défauts de page", u"Falhas de página"}},
    {u"Commit Size",
     {u"Dimensione commit", u"Tamaño de asignación", u"Taille de validation", u"Tamanho de confirmação"}},
    {u"Command Line",
     {u"Riga di comando", u"Línea de comandos", u"Ligne de commande", u"Linha de comando"}},
    {u"Image Path Name",
     {u"Percorso immagine", u"Ruta de acceso de la imagen", u"Chemin d'accès de l'image", u"Caminho da imagem"}},
    {u"UAC Virtualization",
     {u"Virtualizzazione UAC", u"Virtualización de UAC", u"Virtualisation UAC", u"Virtualização do UAC"}},
    {u"USER Objects",
     {u"Oggetti USER", u"Objetos USER", u"Objets USER", u"Objetos USER"}},
    {u"GDI Objects",
     {u"Oggetti GDI", u"Objetos GDI", u"Objets GDI", u"Objetos GDI"}},
    {u"Adapter Name",
     {u"Nome scheda", u"Nombre del adaptador", u"Nom de la carte", u"Nome do adaptador"}},
    {u"Network Utilization",
     {u"Utilizzo rete", u"Uso de la red", u"Utilisation du réseau", u"Utilização da rede"}},
    {u"Link Speed",
     {u"Velocità collegamento", u"Velocidad de vínculo", u"Vitesse de liaison", u"Velocidade do link"}},
    {u"Bytes Sent",
     {u"Byte inviati", u"Bytes enviados", u"Octets envoyés", u"Bytes enviados"}},
    {u"Bytes Received",
     {u"Byte ricevuti", u"Bytes recibidos", u"Octets reçus", u"Bytes recebidos"}},
    {u"Connected",
     {u"Connesso", u"Conectado", u"Connecté", u"Conectado"}},
    {u"Connecting",
     {u"Connessione", u"Conectando", u"Connexion", u"Conectando"}},
    {u"Tasks: %d",
     {u"Attività: %d", u"Tareas: %d", u"Tâches : %d", u"Tarefas: %d"}},
    {u"Processes: %d",
     {u"Processi: %d", u"Procesos: %d", u"Processus : %d", u"Processos: %d"}},
    {u"CPU Usage: %d%%",
     {u"Uso CPU: %d%%", u"Uso de CPU: %d%%", u"UC utilisée : %d%%", u"Uso de CPU: %d%%"}},
    {u"Physical Memory: %d%%",
     {u"Memoria fisica: %d%%", u"Memoria física: %d%%", u"Mémoire physique : %d%%", u"Memória física: %d%%"}},
    {u"Not Allowed",
     {u"Non consentita", u"No permitido", u"Non autorisé", u"Não permitido"}},
    {u"Disabled",
     {u"Disabilitato", u"Deshabilitado", u"Désactivé", u"Desabilitado"}},
    {u"Enabled",
     {u"Abilitato", u"Habilitado", u"Activé", u"Habilitado"}},
    {u"Dump Process",
     {u"Dump del processo", u"Volcar proceso", u"Vidage du processus", u"Despejar processo"}},
    {u"<All Processors>",
     {u"<Tutti i processori>", u"<Todos los procesadores>", u"<Tous les processeurs>", u"<Todos os processadores>"}},
    {u"Restart Task Manager",
     {u"Riavvia Gestione attività", u"Reiniciar el Administrador de tareas", u"Redémarrer le Gestionnaire des tâches", u"Reiniciar o Gerenciador de Tarefas"}},
    {u"Close Task Manager",
     {u"Chiudi Gestione attività", u"Cerrar el Administrador de tareas", u"Fermer le Gestionnaire des tâches", u"Fechar o Gerenciador de Tarefas"}},
    {u"PID (Process Identifier)",
     {u"PID (identificatore di processo)", u"PID (identificador de proceso)", u"PID (identificateur de processus)", u"PID (identificador de processo)"}},
    {u"Working Set Delta (Memory)",
     {u"Delta working set (memoria)", u"Diferencia de espacio de trabajo (memoria)", u"Delta de plage de travail (mémoire)", u"Delta do conjunto de trabalho (memória)"}},
    {u"Peak Working Set (Memory)",
     {u"Picco working set (memoria)", u"Espacio de trabajo máximo (memoria)", u"Plage de travail maximale (mémoire)", u"Pico do conjunto de trabalho (memória)"}},
    {u"PF Delta",
     {u"Delta errori pagina", u"Diferencia de errores de página", u"Delta défauts de page", u"Delta de falhas de página"}},
    {u"Page Fault Delta",
     {u"Delta errori di pagina", u"Diferencia de errores de página", u"Delta des défauts de page", u"Delta de falhas de página"}},
    {u"Paged Pool",
     {u"Pool di paging", u"Bloque paginado", u"Réserve paginée", u"Pool paginado"}},
    {u"NP Pool",
     {u"Pool non di paging", u"Bloque no paginado", u"Réserve non paginée", u"Pool não paginado"}},
    {u"Base Pri",
     {u"Priorità base", u"Prioridad base", u"Priorité de base", u"Prioridade base"}},
    {u"Base Priority",
     {u"Priorità di base", u"Prioridad base", u"Priorité de base", u"Prioridade base"}},
    {u"I/O Reads",
     {u"Letture I/O", u"Lecturas de E/S", u"Lectures E/S", u"Leituras de E/S"}},
    {u"I/O Writes",
     {u"Scritture I/O", u"Escrituras de E/S", u"Écritures E/S", u"Gravações de E/S"}},
    {u"I/O Other",
     {u"Altro I/O", u"Otras E/S", u"Autres E/S", u"Outras E/S"}},
    {u"I/O Read Bytes",
     {u"Byte letti I/O", u"Bytes de lectura de E/S", u"Octets de lecture E/S", u"Bytes de leitura de E/S"}},
    {u"I/O Write Bytes",
     {u"Byte scritti I/O", u"Bytes de escritura de E/S", u"Octets d'écriture E/S", u"Bytes de gravação de E/S"}},
    {u"I/O Other Bytes",
     {u"Altri byte I/O", u"Otros bytes de E/S", u"Autres octets E/S", u"Outros bytes de E/S"}},
    {u"Memory - Working Set",
     {u"Memoria - Working set", u"Memoria: espacio de trabajo", u"Mémoire - Plage de travail", u"Memória - Conjunto de trabalho"}},
    {u"Memory - Working Set Delta",
     {u"Memoria - Delta working set", u"Memoria: diferencia de espacio de trabajo", u"Mémoire - Delta de plage de travail", u"Memória - Delta do conjunto de trabalho"}},
    {u"Memory - Private Working Set",
     {u"Memoria - Working set privato", u"Memoria: espacio de trabajo privado", u"Mémoire - Plage de travail privée", u"Memória - Conjunto de trabalho privativo"}},
    {u"Memory - Peak Working Set",
     {u"Memoria - Picco working set", u"Memoria: espacio de trabajo máximo", u"Mémoire - Plage de travail maximale", u"Memória - Pico do conjunto de trabalho"}},
    {u"Memory - Commit Size",
     {u"Memoria - Dimensione commit", u"Memoria: tamaño de asignación", u"Mémoire - Taille de validation", u"Memória - Tamanho de confirmação"}},
    {u"Memory - Paged Pool",
     {u"Memoria - Pool di paging", u"Memoria: bloque paginado", u"Mémoire - Réserve paginée", u"Memória - Pool paginado"}},
    {u"Memory - Non-paged Pool",
     {u"Memoria - Pool non di paging", u"Memoria: bloque no paginado", u"Mémoire - Réserve non paginée", u"Memória - Pool não paginado"}},
    {u"User Account Control (UAC) Virtualization",
     {u"Virtualizzazione Controllo account utente", u"Virtualización del Control de cuentas de usuario", u"Virtualisation du contrôle de compte d'utilisateur", u"Virtualização do Controle de Conta de Usuário"}},
    {u"Adapter Description",
     {u"Descrizione scheda", u"Descripción del adaptador", u"Description de la carte", u"Descrição do adaptador"}},
    {u"Bytes",
     {u"Byte", u"Bytes", u"Octets", u"Bytes"}},
    {u"Operational",
     {u"Operativa", u"Operativo", u"Opérationnel", u"Operacional"}},
    {u"Non Operational",
     {u"Non operativa", u"No operativo", u"Non opérationnel", u"Não operacional"}},
    {u"Unreachable",
     {u"Non raggiungibile", u"Inaccesible", u"Inaccessible", u"Inacessível"}},
    {u"Percentage of time the processor is idle",
     {u"Percentuale di tempo di inattività del processore", u"Porcentaje de tiempo que el procesador está inactivo", u"Pourcentage de temps d'inactivité du processeur", u"Porcentagem de tempo ocioso do processador"}},
    {u"Runs a new program",
     {u"Esegue un nuovo programma", u"Ejecuta un nuevo programa", u"Exécute un nouveau programme", u"Executa um novo programa"}},
    {u"Exits Task Manager",
     {u"Chiude Gestione attività", u"Cierra el Administrador de tareas", u"Quitte le Gestionnaire des tâches", u"Fecha o Gerenciador de Tarefas"}},
    {u"Total CPU",
     {u"CPU totale", u"CPU total", u"UC totale", u"CPU total"}},
    {u"Kernel CPU",
     {u"CPU kernel", u"CPU de kernel", u"UC du noyau", u"CPU do kernel"}},
    {u"Shadowing",
     {u"Controllo in corso", u"Remedando", u"Observation", u"Sombreamento"}},
};

struct ExtraTranslation { const char16_t* en; const char16_t* tr[5]; };
static const ExtraTranslation kExtraTranslations[] = {
    {u"&File", {u"&Datei", u"&Plik", u"&Файл", u"&Файл", u"文件(&F)"}},
    {u"&New Task (Run...)", {u"&Neuer Task (Ausführen...)", u"&Nowe zadanie (Uruchom...)", u"&Новая задача (Выполнить...)", u"&Нове завдання (Виконати...)", u"新建任务(运行...)(&N)"}},
    {u"E&xit Task Manager", {u"Task-Manager &beenden", u"&Zakończ Menedżera zadań", u"Вы&ход из диспетчера задач", u"Ви&йти з диспетчера завдань", u"退出任务管理器(&X)"}},
    {u"&Options", {u"&Optionen", u"&Opcje", u"&Параметры", u"&Параметри", u"选项(&O)"}},
    {u"&Always On Top", {u"Immer im &Vordergrund", u"Zawsze na &wierzchu", u"&Поверх остальных окон", u"&Поверх інших вікон", u"置于顶层(&A)"}},
    {u"&Always on Top", {u"Immer im &Vordergrund", u"Zawsze na &wierzchu", u"&Поверх остальных окон", u"&Поверх інших вікон", u"置于顶层(&A)"}},
    {u"&Minimize On Use", {u"Nach &Verwendung minimieren", u"&Minimalizuj przy użyciu", u"&Сворачивать после использования", u"&Згортати після використання", u"使用时最小化(&M)"}},
    {u"&Hide When Minimized", {u"Ausgeblendet wenn &minimiert", u"&Ukryj po zminimalizowaniu", u"&Скрывать свернутое", u"&Приховувати згорнуте", u"最小化时隐藏(&H)"}},
    {u"&View", {u"&Ansicht", u"&Widok", u"&Вид", u"&Вигляд", u"查看(&V)"}},
    {u"&Refresh Now\tF5", {u"Jetzt &aktualisieren\tF5", u"&Odśwież teraz\tF5", u"&Обновить\tF5", u"&Оновити\tF5", u"立即刷新(&R)\tF5"}},
    {u"&Update Speed", {u"&Aktualisierungsgeschwindigkeit", u"Szybkość &aktualizacji", u"&Скорость обновления", u"&Швидкість оновлення", u"更新速度(&U)"}},
    {u"&High", {u"&Hoch", u"&Wysoka", u"&Высокая", u"&Висока", u"高(&H)"}},
    {u"&Normal", {u"&Normal", u"&Normalna", u"&Обычная", u"&Звичайна", u"正常(&N)"}},
    {u"&Low", {u"&Niedrig", u"&Niska", u"&Низкая", u"&Низька", u"低(&L)"}},
    {u"&Paused", {u"&Angehalten", u"&Wstrzymana", u"&Приостановлено", u"&Призупинено", u"已暂停(&P)"}},
    {u"&Windows", {u"&Fenster", u"&Okna", u"&Окна", u"&Вікна", u"窗口(&W)"}},
    {u"Tile &Horizontally", {u"&Horizontal anordnen", u"Sąsiadująco w po&ziomie", u"Сверху &вниз", u"Згори &вниз", u"横向平铺(&H)"}},
    {u"Tile &Vertically", {u"&Vertikal anordnen", u"Sąsiadująco w &pionie", u"Слева &направо", u"Зліва &направо", u"纵向平铺(&V)"}},
    {u"&Minimize", {u"&Minimieren", u"&Minimalizuj", u"&Свернуть", u"&Згорнути", u"最小化(&M)"}},
    {u"Ma&ximize", {u"Ma&ximieren", u"Ma&ksymalizuj", u"&Развернуть", u"&Розгорнути", u"最大化(&X)"}},
    {u"&Cascade", {u"Über&lappend", u"&Kaskadowo", u"&Каскадом", u"&Каскадом", u"层叠(&C)"}},
    {u"&Bring To Front", {u"In den &Vordergrund", u"Przenieś na &wierzch", u"На &передний план", u"На &передній план", u"前置(&B)"}},
    {u"&Help", {u"&Hilfe", u"Pomo&c", u"&Справка", u"&Довідка", u"帮助(&H)"}},
    {u"Task Manager &Help Topics\tF1", {u"Task-Manager-&Hilfethemen\tF1", u"&Tematy Pomocy Menedżera zadań\tF1", u"&Вызов справки\tF1", u"&Виклик довідки\tF1", u"任务管理器帮助主题(&H)\tF1"}},
    {u"&About Task Manager", {u"&Info zum Task-Manager", u"Menedżer zadań — i&nformacje", u"&О диспетчере задач", u"&Про диспетчер завдань", u"关于任务管理器(&A)"}},
    {u"&Open File Location", {u"&Dateipfad öffnen", u"&Otwórz lokalizację pliku", u"&Открыть расположение файла", u"&Відкрити розташування файлу", u"打开文件位置(&O)"}},
    {u"&End Process", {u"Prozess &beenden", u"&Zakończ proces", u"&Завершить процесс", u"&Завершити процес", u"结束进程(&E)"}},
    {u"End Process &Tree", {u"Prozess&struktur beenden", u"Zakończ &drzewo procesów", u"Завершить &дерево процессов", u"Завершити &дерево процесів", u"结束进程树(&T)"}},
    {u"&Debug", {u"&Debuggen", u"&Debuguj", u"&Отладка", u"&Налагодження", u"调试(&D)"}},
    {u"UAC &Virtualization", {u"UAC-&Virtualisierung", u"&Wirtualizacja UAC", u"&Виртуализация UAC", u"&Віртуалізація UAC", u"UAC 虚拟化(&V)"}},
    {u"&Create Dump File", {u"&Abbilddatei erstellen", u"&Utwórz plik zrzutu", u"&Создать файл дампа", u"&Створити файл дампа", u"创建转储文件(&C)"}},
    {u"Create &Dump File", {u"Abbild&datei erstellen", u"Utwórz plik &zrzutu", u"Создать файл &дампа", u"Створити файл &дампа", u"创建转储文件(&D)"}},
    {u"Set &Priority", {u"&Priorität festlegen", u"Ustaw &priorytet", u"Задать &приоритет", u"Задати &пріоритет", u"设置优先级(&P)"}},
    {u"&Realtime", {u"&Echtzeit", u"Czas &rzeczywisty", u"&Реального времени", u"&Реального часу", u"实时(&R)"}},
    {u"&Above Normal", {u"&Höher als normal", u"Powyżej &normalnego", u"&Выше среднего", u"&Вище звичайного", u"高于正常(&A)"}},
    {u"&Below Normal", {u"&Niedriger als normal", u"Poniżej n&ormalnego", u"Н&иже среднего", u"Н&ижче звичайного", u"低于正常(&B)"}},
    {u"Set &Affinity...", {u"&Zugehörigkeit festlegen...", u"Ustaw &koligację...", u"Задать &сходство...", u"Задати &спорідненість...", u"设置相关性(&A)..."}},
    {u"P&roperties", {u"&Eigenschaften", u"&Właściwości", u"&Свойства", u"&Властивості", u"属性(&R)"}},
    {u"Go to &Service(s)", {u"Zu &Diensten wechseln", u"Przejdź do &usług", u"Перейти к &службам", u"Перейти до &служб", u"转到服务(&S)"}},
    {u"&Switch To", {u"&Wechseln zu", u"&Przełącz na", u"&Переключиться", u"&Переключитися", u"切换至(&S)"}},
    {u"&End Task", {u"Task &beenden", u"&Zakończ zadanie", u"&Снять задачу", u"&Зняти завдання", u"结束任务(&E)"}},
    {u"&Go To Process", {u"Zum &Prozess wechseln", u"Przejdź do &procesu", u"Перейти к &процессу", u"Перейти до &процесу", u"转到进程(&G)"}},
    {u"New Task (&Run...)", {u"Neuer Task (&Ausführen...)", u"Nowe zadanie (&Uruchom...)", u"Новая задача (&Выполнить...)", u"Нове завдання (&Виконати...)", u"新建任务(运行...)(&R)"}},
    {u"&CPU History", {u"&CPU-Verlauf", u"Historia &procesora", u"Хронология загрузки &ЦП", u"Історія використання &ЦП", u"CPU 记录(&C)"}},
    {u"&One Graph, All CPUs", {u"&Ein Diagramm für alle CPUs", u"&Jeden wykres dla wszystkich procesorów", u"&Один график для всех ЦП", u"&Один графік для всіх ЦП", u"所有 CPU 使用一个图形(&O)"}},
    {u"One Graph &Per CPU", {u"Ein Diagramm &pro CPU", u"Jeden wykres &na procesor", u"По графику на &каждый ЦП", u"По графіку на &кожен ЦП", u"每个 CPU 一个图形(&P)"}},
    {u"One Graph Per &NUMA Node", {u"Ein Diagramm pro &NUMA-Knoten", u"Jeden wykres na węzeł &NUMA", u"По графику на узел &NUMA", u"По графіку на вузол &NUMA", u"每个 NUMA 节点一个图形(&N)"}},
    {u"&Show Kernel Times", {u"&Kernel-Zeiten anzeigen", u"Pokaż czasy &jądra", u"Показать время &ядра", u"Показати час &ядра", u"显示内核时间(&S)"}},
    {u"&Show 16-bit tasks", {u"&16-Bit-Tasks anzeigen", u"Pokaż zadania &16-bitowe", u"Показать &16-разрядные задачи", u"Показати &16-розрядні завдання", u"显示 16 位任务(&S)"}},
    {u"&Select Columns...", {u"&Spalten auswählen...", u"Wybierz &kolumny...", u"Выбрать &столбцы...", u"Вибрати &стовпці...", u"选择列(&S)..."}},
    {u"&Restore", {u"&Wiederherstellen", u"&Przywróć", u"&Восстановить", u"&Відновити", u"还原(&R)"}},
    {u"&Close", {u"S&chließen", u"&Zamknij", u"&Закрыть", u"&Закрити", u"关闭(&C)"}},
    {u"&Network Adapter History", {u"&Netzwerkadapterverlauf", u"Historia karty &sieciowej", u"История сетевого &адаптера", u"Історія мережевого &адаптера", u"网络适配器记录(&N)"}},
    {u"&Show Full Account Name", {u"&Vollständigen Kontonamen anzeigen", u"Pokaż &pełną nazwę konta", u"Показать &полное имя учетной записи", u"Показати &повне ім'я облікового запису", u"显示完整帐户名(&S)"}},
    {u"&Send Message...", {u"&Nachricht senden...", u"&Wyślij wiadomość...", u"&Отправить сообщение...", u"&Надіслати повідомлення...", u"发送消息(&S)..."}},
    {u"&Connect", {u"&Verbinden", u"&Połącz", u"&Подключиться", u"&Підключитися", u"连接(&C)"}},
    {u"&Disconnect", {u"&Trennen", u"&Rozłącz", u"&Отключить", u"&Відключити", u"断开连接(&D)"}},
    {u"&Log Off", {u"&Abmelden", u"Wy&loguj", u"&Выйти из системы", u"&Вийти із системи", u"注销(&L)"}},
    {u"&Logoff", {u"&Abmelden", u"Wy&loguj", u"&Выйти из системы", u"&Вийти із системи", u"注销(&L)"}},
    {u"&Remote Control", {u"&Remotesteuerung", u"&Zdalne sterowanie", u"&Удаленное управление", u"&Віддалене керування", u"远程控制(&R)"}},
    {u"&Start Service", {u"Dienst &starten", u"&Uruchom usługę", u"&Запустить службу", u"&Запустити службу", u"启动服务(&S)"}},
    {u"S&top Service", {u"Dienst &beenden", u"&Zatrzymaj usługę", u"&Остановить службу", u"&Зупинити службу", u"停止服务(&T)"}},
    {u"Go to &Process", {u"Zum &Prozess wechseln", u"Przejdź do &procesu", u"Перейти к &процессу", u"Перейти до &процесу", u"转到进程(&P)"}},
    {u"Performance", {u"Leistung", u"Wydajność", u"Быстродействие", u"Продуктивність", u"性能"}},
    {u"CPU Usage", {u"CPU-Auslastung", u"Użycie procesora", u"Загрузка ЦП", u"Використання ЦП", u"CPU 使用率"}},
    {u"CPU Usage Display", {u"Anzeige der CPU-Auslastung", u"Wyświetlanie użycia procesora", u"Отображение загрузки ЦП", u"Відображення використання ЦП", u"CPU 使用率显示"}},
    {u"Memory Usage Display", {u"Anzeige der Speicherauslastung", u"Wyświetlanie użycia pamięci", u"Отображение использования памяти", u"Відображення використання пам'яті", u"内存使用量显示"}},
    {u"Memory Usage History", {u"Verlauf der Speicherauslastung", u"Historia użycia pamięci", u"Хронология использования памяти", u"Історія використання пам'яті", u"内存使用记录"}},
    {u"CPU Usage History", {u"Verlauf der CPU-Auslastung", u"Historia użycia procesora", u"Хронология загрузки ЦП", u"Історія використання ЦП", u"CPU 使用记录"}},
    {u"Memory", {u"Arbeitsspeicher", u"Pamięć", u"Память", u"Пам'ять", u"内存"}},
    {u"Physical Memory Usage History", {u"Verlauf der physikalischen Speicherauslastung", u"Historia użycia pamięci fizycznej", u"Хронология использования физической памяти", u"Історія використання фізичної пам'яті", u"物理内存使用记录"}},
    {u"System", {u"System", u"System", u"Система", u"Система", u"系统"}},
    {u"Handles", {u"Handles", u"Dojścia", u"Дескрипторы", u"Дескриптори", u"句柄数"}},
    {u"Threads", {u"Threads", u"Wątki", u"Потоки", u"Потоки", u"线程数"}},
    {u"Processes", {u"Prozesse", u"Procesy", u"Процессы", u"Процеси", u"进程"}},
    {u"Up Time", {u"Betriebszeit", u"Czas pracy", u"Время работы", u"Час роботи", u"运行时间"}},
    {u"Commit (MB)", {u"Zugesichert (MB)", u"Zadeklarowana (MB)", u"Выделено (МБ)", u"Виділено (МБ)", u"提交(MB)"}},
    {u"Commit (GB)", {u"Zugesichert (GB)", u"Zadeklarowana (GB)", u"Выделено (ГБ)", u"Виділено (ГБ)", u"提交(GB)"}},
    {u"Total", {u"Insgesamt", u"Razem", u"Всего", u"Усього", u"总计"}},
    {u"Cached", {u"Im Cache", u"Buforowana", u"Кэшировано", u"Кешовано", u"已缓存"}},
    {u"Available", {u"Verfügbar", u"Dostępna", u"Доступно", u"Доступно", u"可用"}},
    {u"Free", {u"Frei", u"Wolna", u"Свободно", u"Вільно", u"空闲"}},
    {u"Paged", {u"Ausgelagert", u"Stronicowana", u"Выгружаемая", u"Вивантажувана", u"分页"}},
    {u"Nonpaged", {u"Nicht ausgelagert", u"Niestronicowana", u"Невыгружаемая", u"Невивантажувана", u"非分页"}},
    {u"Physical Memory (MB)", {u"Physikalischer Speicher (MB)", u"Pamięć fizyczna (MB)", u"Физическая память (МБ)", u"Фізична пам'ять (МБ)", u"物理内存(MB)"}},
    {u"Kernel Memory (MB)", {u"Kernelspeicher (MB)", u"Pamięć jądra (MB)", u"Память ядра (МБ)", u"Пам'ять ядра (МБ)", u"核心内存(MB)"}},
    {u"&Resource Monitor...", {u"&Ressourcenmonitor...", u"&Monitor zasobów...", u"&Монитор ресурсов...", u"&Монітор ресурсів...", u"资源监视器(&R)..."}},
    {u"Networking", {u"Netzwerk", u"Sieć", u"Сеть", u"Мережа", u"联网"}},
    {u"Totals", {u"Summen", u"Sumy", u"Итого", u"Разом", u"总数"}},
    {u"No Active Network Adapters Found.", {u"Keine aktiven Netzwerkadapter gefunden.", u"Nie znaleziono aktywnych kart sieciowych.", u"Активные сетевые адаптеры не найдены.", u"Активних мережевих адаптерів не знайдено.", u"找不到活动的网络适配器。"}},
    {u"&Show processes from all users", {u"Prozesse aller &Benutzer anzeigen", u"Pokaż procesy &wszystkich użytkowników", u"Отображать процессы &всех пользователей", u"Показувати процеси &всіх користувачів", u"显示所有用户的进程(&S)"}},
    {u"Applications", {u"Anwendungen", u"Aplikacje", u"Приложения", u"Програми", u"应用程序"}},
    {u"Tasks", {u"Tasks", u"Zadania", u"Задачи", u"Завдання", u"任务"}},
    {u"Task", {u"Task", u"Zadanie", u"Задача", u"Завдання", u"任务"}},
    {u"&New Task...", {u"&Neuer Task...", u"&Nowe zadanie...", u"&Новая задача...", u"&Нове завдання...", u"新建任务(&N)..."}},
    {u"Select Process Page Columns", {u"Spalten für die Prozessseite auswählen", u"Wybierz kolumny strony Procesy", u"Выбор столбцов страницы процессов", u"Вибір стовпців сторінки процесів", u"选择进程页列"}},
    {u"OK", {u"OK", u"OK", u"ОК", u"ОК", u"确定"}},
    {u"Cancel", {u"Abbrechen", u"Anuluj", u"Отмена", u"Скасувати", u"取消"}},
    {u"Select the columns that will appear on the Process page of Task Manager.", {u"Wählen Sie die Spalten für die Prozessseite des Task-Managers aus.", u"Wybierz kolumny wyświetlane na stronie Procesy Menedżera zadań.", u"Выберите столбцы для страницы процессов диспетчера задач.", u"Виберіть стовпці для сторінки процесів диспетчера завдань.", u"选择要在任务管理器的进程页中显示的列。"}},
    {u"Select the columns that will appear on the Users page of Task Manager.", {u"Wählen Sie die Spalten für die Benutzerseite des Task-Managers aus.", u"Wybierz kolumny wyświetlane na stronie Użytkownicy Menedżera zadań.", u"Выберите столбцы для страницы пользователей диспетчера задач.", u"Виберіть стовпці для сторінки користувачів диспетчера завдань.", u"选择要在任务管理器的用户页中显示的列。"}},
    {u"Select the columns that will appear on the Networking page of Task Manager.", {u"Wählen Sie die Spalten für die Netzwerkseite des Task-Managers aus.", u"Wybierz kolumny wyświetlane na stronie Sieć Menedżera zadań.", u"Выберите столбцы для страницы сети диспетчера задач.", u"Виберіть стовпці для сторінки мережі диспетчера завдань.", u"选择要在任务管理器的联网页中显示的列。"}},
    {u"Select User Page Columns", {u"Spalten für die Benutzerseite auswählen", u"Wybierz kolumny strony Użytkownicy", u"Выбор столбцов страницы пользователей", u"Вибір стовпців сторінки користувачів", u"选择用户页列"}},
    {u"Select Networking Page Columns", {u"Spalten für die Netzwerkseite auswählen", u"Wybierz kolumny strony Sieć", u"Выбор столбцов страницы сети", u"Вибір стовпців сторінки мережі", u"选择联网页列"}},
    {u"Columns", {u"Spalten", u"Kolumny", u"Столбцы", u"Стовпці", u"列"}},
    {u"Processor Affinity", {u"Prozessorzugehörigkeit", u"Koligacja procesora", u"Сходство процессора", u"Спорідненість процесора", u"处理器相关性"}},
    {u"Which processors are allowed to run \"%s\"?", {u"Welche Prozessoren dürfen \"%s\" ausführen?", u"Które procesory mogą uruchamiać \"%s\"?", u"Какие процессоры могут выполнять \"%s\"?", u"Які процесори можуть виконувати \"%s\"?", u"允许哪些处理器运行 \"%s\"？"}},
    {u"Processors", {u"Prozessoren", u"Procesory", u"Процессоры", u"Процесори", u"处理器"}},
    {u"Processor Group:", {u"Prozessorgruppe:", u"Grupa procesorów:", u"Группа процессоров:", u"Група процесорів:", u"处理器组:"}},
    {u"User Name", {u"Benutzername", u"Nazwa użytkownika", u"Имя пользователя", u"Ім'я користувача", u"用户名"}},
    {u"&Status", {u"&Status", u"&Stan", u"&Состояние", u"&Стан", u"状态(&S)"}},
    {u"&Client Name", {u"&Clientname", u"Nazwa &klienta", u"Имя &клиента", u"Ім'я &клієнта", u"客户端名称(&C)"}},
    {u"S&ession", {u"S&itzung", u"S&esja", u"С&еанс", u"С&еанс", u"会话(&E)"}},
    {u"Remote Control", {u"Remotesteuerung", u"Zdalne sterowanie", u"Удаленное управление", u"Віддалене керування", u"远程控制"}},
    {u"Hot key", {u"Tastenkombination", u"Klawisz skrótu", u"Горячая клавиша", u"Сполучення клавіш", u"热键"}},
    {u"Send Message", {u"Nachricht senden", u"Wyślij wiadomość", u"Отправка сообщения", u"Надсилання повідомлення", u"发送消息"}},
    {u"&Message title:", {u"Nachrichten&titel:", u"&Tytuł wiadomości:", u"&Заголовок сообщения:", u"&Заголовок повідомлення:", u"消息标题(&M):"}},
    {u"Me&ssage:", {u"&Nachricht:", u"&Wiadomość:", u"&Сообщение:", u"&Повідомлення:", u"消息(&S):"}},
    {u"Connect Password Required", {u"Verbindungskennwort erforderlich", u"Wymagane hasło połączenia", u"Требуется пароль для подключения", u"Потрібен пароль для підключення", u"连接需要密码"}},
    {u"Enter the selected User's password:", {u"Geben Sie das Kennwort des ausgewählten Benutzers ein:", u"Wprowadź hasło wybranego użytkownika:", u"Введите пароль выбранного пользователя:", u"Введіть пароль вибраного користувача:", u"输入所选用户的密码:"}},
    {u"Enter the selected User's password.", {u"Geben Sie das Kennwort des ausgewählten Benutzers ein.", u"Wprowadź hasło wybranego użytkownika.", u"Введите пароль выбранного пользователя.", u"Введіть пароль вибраного користувача.", u"输入所选用户的密码。"}},
    {u"Dumping Process", {u"Prozessabbild wird erstellt", u"Tworzenie zrzutu procesu", u"Создание дампа процесса", u"Створення дампа процесу", u"正在转储进程"}},
    {u"Please wait while the process is written to the file...", {u"Bitte warten Sie, während der Prozess in die Datei geschrieben wird...", u"Czekaj na zapisanie procesu do pliku...", u"Подождите, пока процесс записывается в файл...", u"Зачекайте, доки процес буде записано у файл...", u"正在将进程写入文件，请稍候..."}},
    {u"The file has been successfully created.\n\nThe file is located at:", {u"Die Datei wurde erfolgreich erstellt.\n\nSpeicherort der Datei:", u"Plik został pomyślnie utworzony.\n\nLokalizacja pliku:", u"Файл успешно создан.\n\nРасположение файла:", u"Файл успішно створено.\n\nРозташування файлу:", u"已成功创建文件。\n\n文件位于:"}},
    {u"Users", {u"Benutzer", u"Użytkownicy", u"Пользователи", u"Користувачі", u"用户"}},
    {u"Services", {u"Dienste", u"Usługi", u"Службы", u"Служби", u"服务"}},
    {u"Loading...", {u"Wird geladen...", u"Ładowanie...", u"Загрузка...", u"Завантаження...", u"正在加载..."}},
    {u"&Services...", {u"&Dienste...", u"&Usługi...", u"&Службы...", u"&Служби...", u"服务(&S)..."}},
    {u"Active", {u"Aktiv", u"Aktywny", u"Активен", u"Активний", u"活动"}},
    {u"Disconnected", {u"Getrennt", u"Rozłączono", u"Отключено", u"Відключено", u"已断开"}},
    {u"Unknown", {u"Unbekannt", u"Nieznany", u"Неизвестно", u"Невідомо", u"未知"}},
    {u"User", {u"Benutzer", u"Użytkownik", u"Пользователь", u"Користувач", u"用户"}},
    {u"Status", {u"Status", u"Stan", u"Состояние", u"Стан", u"状态"}},
    {u"State", {u"Status", u"Stan", u"Состояние", u"Стан", u"状态"}},
    {u"Client Name", {u"Clientname", u"Nazwa klienta", u"Имя клиента", u"Ім'я клієнта", u"客户端名称"}},
    {u"Session", {u"Sitzung", u"Sesja", u"Сеанс", u"Сеанс", u"会话"}},
    {u"Session ID", {u"Sitzungs-ID", u"Identyfikator sesji", u"Код сеанса", u"Код сеансу", u"会话 ID"}},
    {u"If you log off a user, their unsaved data might be lost.", {u"Wenn Sie einen Benutzer abmelden, können dessen nicht gespeicherte Daten verloren gehen.", u"Wylogowanie użytkownika może spowodować utratę jego niezapisanych danych.", u"При выходе пользователя из системы его несохраненные данные могут быть потеряны.", u"Після виходу користувача із системи його незбережені дані може бути втрачено.", u"如果注销用户，其未保存的数据可能会丢失。"}},
    {u"Do you want to continue?", {u"Möchten Sie fortfahren?", u"Czy chcesz kontynuować?", u"Продолжить?", u"Продовжити?", u"是否继续？"}},
    {u"Log off user", {u"Benutzer abmelden", u"Wyloguj użytkownika", u"Выход пользователя из системы", u"Вихід користувача із системи", u"注销用户"}},
    {u"Are you sure you want to disconnect the selected user(s)?", {u"Möchten Sie die ausgewählten Benutzer wirklich trennen?", u"Czy na pewno chcesz rozłączyć wybranych użytkowników?", u"Отключить выбранных пользователей?", u"Відключити вибраних користувачів?", u"确实要断开所选用户的连接吗？"}},
    {u"Disconnect user", {u"Benutzer trennen", u"Rozłącz użytkownika", u"Отключение пользователя", u"Відключення користувача", u"断开用户连接"}},
    {u"Continuing", {u"Wird fortgesetzt", u"Wznawianie", u"Продолжается", u"Продовжується", u"正在继续"}},
    {u"Pausing", {u"Wird angehalten", u"Wstrzymywanie", u"Приостанавливается", u"Призупиняється", u"正在暂停"}},
    {u"Paused", {u"Angehalten", u"Wstrzymano", u"Приостановлено", u"Призупинено", u"已暂停"}},
    {u"Running", {u"Wird ausgeführt", u"Uruchomiono", u"Работает", u"Виконується", u"正在运行"}},
    {u"Starting", {u"Wird gestartet", u"Uruchamianie", u"Запускается", u"Запускається", u"正在启动"}},
    {u"Stopping", {u"Wird beendet", u"Zatrzymywanie", u"Останавливается", u"Зупиняється", u"正在停止"}},
    {u"Stopped", {u"Beendet", u"Zatrzymano", u"Остановлено", u"Зупинено", u"已停止"}},
    {u"Name", {u"Name", u"Nazwa", u"Имя", u"Ім'я", u"名称"}},
    {u"Description", {u"Beschreibung", u"Opis", u"Описание", u"Опис", u"描述"}},
    {u"Group", {u"Gruppe", u"Grupa", u"Группа", u"Група", u"组"}},
    {u"Unable to Start Service", {u"Dienst kann nicht gestartet werden", u"Nie można uruchomić usługi", u"Не удалось запустить службу", u"Не вдалося запустити службу", u"无法启动服务"}},
    {u"Unable to Stop Service", {u"Dienst kann nicht beendet werden", u"Nie można zatrzymać usługi", u"Не удалось остановить службу", u"Не вдалося зупинити службу", u"无法停止服务"}},
    {u"N/A", {u"Nicht zutreffend", u"Nie dotyczy", u"Нет данных", u"Немає даних", u"不适用"}},
    {u"Create New Task", {u"Neuen Task erstellen", u"Tworzenie nowego zadania", u"Создание новой задачи", u"Створення нового завдання", u"创建新任务"}},
    {u"Type the name of a program, folder, document, or Internet resource, and Windows will open it for you.", {u"Geben Sie den Namen eines Programms, Ordners, Dokuments oder einer Internetressource ein, und Windows öffnet das Element.", u"Wpisz nazwę programu, folderu, dokumentu lub zasobu internetowego, a system Windows go otworzy.", u"Введите имя программы, папки, документа или ресурса Интернета, и Windows откроет их.", u"Введіть ім'я програми, папки, документа або інтернет-ресурсу, і Windows відкриє їх.", u"键入程序、文件夹、文档或 Internet 资源的名称，Windows 将为你打开它。"}},
    {u"Windows Task Manager", {u"Windows Task-Manager", u"Menedżer zadań Windows", u"Диспетчер задач Windows", u"Диспетчер завдань Windows", u"Windows 任务管理器"}},
    {u"Task Manager", {u"Task-Manager", u"Menedżer zadań", u"Диспетчер задач", u"Диспетчер завдань", u"任务管理器"}},
    {u"System Idle Process", {u"Systemleerlaufprozess", u"Proces bezczynności systemu", u"Бездействие системы", u"Бездіяльність системи", u"系统空闲进程"}},
    {u"Task Manager Warning", {u"Task-Manager-Warnung", u"Ostrzeżenie Menedżera zadań", u"Предупреждение диспетчера задач", u"Попередження диспетчера завдань", u"任务管理器警告"}},
    {u"Low", {u"Niedrig", u"Niski", u"Низкий", u"Низький", u"低"}},
    {u"High", {u"Hoch", u"Wysoki", u"Высокий", u"Високий", u"高"}},
    {u"Realtime", {u"Echtzeit", u"Czas rzeczywisty", u"Реального времени", u"Реального часу", u"实时"}},
    {u"Normal", {u"Normal", u"Normalny", u"Обычный", u"Звичайний", u"正常"}},
    {u"Above Normal", {u"Höher als normal", u"Powyżej normalnego", u"Выше среднего", u"Вище звичайного", u"高于正常"}},
    {u"Below Normal", {u"Niedriger als normal", u"Poniżej normalnego", u"Ниже среднего", u"Нижче звичайного", u"低于正常"}},
    {u"The operation could not be completed.%n%n%1", {u"Der Vorgang konnte nicht abgeschlossen werden.%n%n%1", u"Nie można ukończyć operacji.%n%n%1", u"Не удалось завершить операцию.%n%n%1", u"Не вдалося завершити операцію.%n%n%1", u"无法完成操作。%n%n%1"}},
    {u"Unable to Terminate Process", {u"Prozess kann nicht beendet werden", u"Nie można zakończyć procesu", u"Не удалось завершить процесс", u"Не вдалося завершити процес", u"无法终止进程"}},
    {u"Unable to Attach Debugger", {u"Debugger kann nicht angefügt werden", u"Nie można dołączyć debugera", u"Не удалось подключить отладчик", u"Не вдалося підключити налагоджувач", u"无法附加调试器"}},
    {u"Unable to Change Priority", {u"Priorität kann nicht geändert werden", u"Nie można zmienić priorytetu", u"Не удалось изменить приоритет", u"Не вдалося змінити пріоритет", u"无法更改优先级"}},
    {u"The operation is not valid for this process.", {u"Dieser Vorgang ist für diesen Prozess nicht gültig.", u"Ta operacja nie jest prawidłowa dla tego procesu.", u"Эта операция недопустима для данного процесса.", u"Ця операція неприпустима для цього процесу.", u"此操作对此进程无效。"}},
    {u"Not Responding", {u"Keine Rückmeldung", u"Brak odpowiedzi", u"Не отвечает", u"Не відповідає", u"未响应"}},
    {u"Task Manager has been disabled by your administrator.", {u"Der Task-Manager wurde durch den Administrator deaktiviert.", u"Menedżer zadań został wyłączony przez administratora.", u"Диспетчер задач отключен администратором.", u"Диспетчер завдань вимкнуто адміністратором.", u"任务管理器已被管理员禁用。"}},
    {u"Do you want to end '%s'?", {u"Möchten Sie '%s' beenden?", u"Czy chcesz zakończyć '%s'?", u"Завершить '%s'?", u"Завершити '%s'?", u"是否结束“%s”？"}},
    {u"If an open program is associated with this process, it will close and you will lose any unsaved data. If you end a system process, it might result in an unstable system. Are you sure you want to continue?", {u"Wenn diesem Prozess ein geöffnetes Programm zugeordnet ist, wird es geschlossen und nicht gespeicherte Daten gehen verloren. Das Beenden eines Systemprozesses kann das System instabil machen. Möchten Sie wirklich fortfahren?", u"Jeśli z tym procesem jest powiązany otwarty program, zostanie on zamknięty, a niezapisane dane zostaną utracone. Zakończenie procesu systemowego może spowodować niestabilność systemu. Czy na pewno chcesz kontynuować?", u"Связанная с процессом программа будет закрыта, а несохраненные данные потеряны. Завершение системного процесса может привести к нестабильной работе системы. Продолжить?", u"Пов'язану з процесом програму буде закрито, а незбережені дані втрачено. Завершення системного процесу може спричинити нестабільну роботу системи. Продовжити?", u"如果有打开的程序与此进程关联，该程序将关闭，未保存的数据将丢失。结束系统进程可能导致系统不稳定。确实要继续吗？"}},
    {u"End process", {u"Prozess beenden", u"Zakończ proces", u"Завершить процесс", u"Завершити процес", u"结束进程"}},
    {u"Do you want to change the priority of '%s'?", {u"Möchten Sie die Priorität von '%s' ändern?", u"Czy chcesz zmienić priorytet procesu '%s'?", u"Изменить приоритет '%s'?", u"Змінити пріоритет '%s'?", u"是否更改“%s”的优先级？"}},
    {u"Changing the priority of certain processes could cause system instability.", {u"Das Ändern der Priorität bestimmter Prozesse kann das System instabil machen.", u"Zmiana priorytetu niektórych procesów może spowodować niestabilność systemu.", u"Изменение приоритета некоторых процессов может привести к нестабильной работе системы.", u"Зміна пріоритету деяких процесів може спричинити нестабільну роботу системи.", u"更改某些进程的优先级可能导致系统不稳定。"}},
    {u"Change priority", {u"Priorität ändern", u"Zmień priorytet", u"Изменить приоритет", u"Змінити пріоритет", u"更改优先级"}},
    {u"Do you want to end the system process '%s'?", {u"Möchten Sie den Systemprozess '%s' beenden?", u"Czy chcesz zakończyć proces systemowy '%s'?", u"Завершить системный процесс '%s'?", u"Завершити системний процес '%s'?", u"是否结束系统进程“%s”？"}},
    {u"Shut down", {u"Herunterfahren", u"Zamknij system", u"Завершить работу", u"Завершити роботу", u"关机"}},
    {u"Abandon unsaved data and shut down.", {u"Nicht gespeicherte Daten verwerfen und herunterfahren.", u"Porzuć niezapisane dane i zamknij system.", u"Не сохранять данные и завершить работу.", u"Не зберігати дані та завершити роботу.", u"放弃未保存的数据并关机。"}},
    {u"Ending this process will shut down the operating system immediately.  You will lose all unsaved data.  Are you sure you want to continue?", {u"Das Beenden dieses Prozesses fährt das Betriebssystem sofort herunter.  Alle nicht gespeicherten Daten gehen verloren.  Möchten Sie wirklich fortfahren?", u"Zakończenie tego procesu spowoduje natychmiastowe zamknięcie systemu operacyjnego.  Wszystkie niezapisane dane zostaną utracone.  Czy na pewno chcesz kontynuować?", u"Завершение этого процесса немедленно завершит работу операционной системы.  Все несохраненные данные будут потеряны.  Продолжить?", u"Завершення цього процесу негайно завершить роботу операційної системи.  Усі незбережені дані буде втрачено.  Продовжити?", u"结束此进程将立即关闭操作系统。所有未保存的数据都将丢失。确实要继续吗？"}},
    {u"Do you want to end the process tree of '%s'?", {u"Möchten Sie die Prozessstruktur von '%s' beenden?", u"Czy chcesz zakończyć drzewo procesu '%s'?", u"Завершить дерево процессов '%s'?", u"Завершити дерево процесів '%s'?", u"是否结束“%s”的进程树？"}},
    {u"If open programs or processes are associated with this process tree, they will close and you will lose any unsaved data. If you end a system process, it might result in an unstable system. Are you sure you want to continue?", {u"Mit dieser Prozessstruktur verknüpfte Programme und Prozesse werden geschlossen und nicht gespeicherte Daten gehen verloren. Das Beenden eines Systemprozesses kann das System instabil machen. Möchten Sie wirklich fortfahren?", u"Programy lub procesy powiązane z tym drzewem zostaną zamknięte, a niezapisane dane zostaną utracone. Zakończenie procesu systemowego może spowodować niestabilność systemu. Czy na pewno chcesz kontynuować?", u"Связанные с этим деревом программы и процессы будут закрыты, а несохраненные данные потеряны. Завершение системного процесса может привести к нестабильной работе системы. Продолжить?", u"Пов'язані з цим деревом програми та процеси буде закрито, а незбережені дані втрачено. Завершення системного процесу може спричинити нестабільну роботу системи. Продовжити?", u"与此进程树关联的程序或进程将关闭，未保存的数据将丢失。结束系统进程可能导致系统不稳定。确实要继续吗？"}},
    {u"End process tree", {u"Prozessstruktur beenden", u"Zakończ drzewo procesów", u"Завершить дерево процессов", u"Завершити дерево процесів", u"结束进程树"}},
    {u"Image Name", {u"Abbildname", u"Nazwa obrazu", u"Имя образа", u"Ім'я образу", u"映像名称"}},
    {u"CPU Time", {u"CPU-Zeit", u"Czas procesora", u"Время ЦП", u"Час ЦП", u"CPU 时间"}},
    {u"Working Set (Memory)", {u"Arbeitssatz (Speicher)", u"Zestaw roboczy (pamięć)", u"Рабочий набор (память)", u"Робочий набір (пам'ять)", u"工作集(内存)"}},
    {u"Memory (Private Working Set)", {u"Arbeitsspeicher (privater Arbeitssatz)", u"Pamięć (prywatny zestaw roboczy)", u"Память (частный рабочий набор)", u"Пам'ять (приватний робочий набір)", u"内存(专用工作集)"}},
    {u"Page Faults", {u"Seitenfehler", u"Błędy stron", u"Ошибки страниц", u"Помилки сторінок", u"页面错误"}},
    {u"Commit Size", {u"Zugesicherte Größe", u"Rozmiar zadeklarowany", u"Размер выделенной памяти", u"Розмір виділеної пам'яті", u"提交大小"}},
    {u"Command Line", {u"Befehlszeile", u"Wiersz polecenia", u"Командная строка", u"Командний рядок", u"命令行"}},
    {u"Image Path Name", {u"Abbildpfadname", u"Ścieżka nazwy obrazu", u"Путь к образу", u"Шлях до образу", u"映像路径名称"}},
    {u"UAC Virtualization", {u"UAC-Virtualisierung", u"Wirtualizacja UAC", u"Виртуализация UAC", u"Віртуалізація UAC", u"UAC 虚拟化"}},
    {u"USER Objects", {u"USER-Objekte", u"Obiekty USER", u"Объекты USER", u"Об'єкти USER", u"USER 对象"}},
    {u"GDI Objects", {u"GDI-Objekte", u"Obiekty GDI", u"Объекты GDI", u"Об'єкти GDI", u"GDI 对象"}},
    {u"Adapter Name", {u"Adaptername", u"Nazwa karty", u"Имя адаптера", u"Ім'я адаптера", u"适配器名称"}},
    {u"Network Utilization", {u"Netzwerkauslastung", u"Wykorzystanie sieci", u"Использование сети", u"Використання мережі", u"网络使用率"}},
    {u"Link Speed", {u"Übertragungsrate", u"Szybkość łącza", u"Скорость линии", u"Швидкість з'єднання", u"链接速度"}},
    {u"Bytes Sent", {u"Gesendete Bytes", u"Bajty wysłane", u"Отправлено байт", u"Надіслано байтів", u"发送的字节数"}},
    {u"Bytes Received", {u"Empfangene Bytes", u"Bajty odebrane", u"Получено байт", u"Отримано байтів", u"接收的字节数"}},
    {u"Connected", {u"Verbunden", u"Połączono", u"Подключено", u"Підключено", u"已连接"}},
    {u"Connecting", {u"Verbindung wird hergestellt", u"Łączenie", u"Подключение", u"Підключення", u"正在连接"}},
    {u"Tasks: %d", {u"Tasks: %d", u"Zadania: %d", u"Задачи: %d", u"Завдання: %d", u"任务: %d"}},
    {u"Processes: %d", {u"Prozesse: %d", u"Procesy: %d", u"Процессы: %d", u"Процеси: %d", u"进程: %d"}},
    {u"CPU Usage: %d%%", {u"CPU-Auslastung: %d%%", u"Użycie procesora: %d%%", u"Загрузка ЦП: %d%%", u"Використання ЦП: %d%%", u"CPU 使用率: %d%%"}},
    {u"Physical Memory: %d%%", {u"Physikalischer Speicher: %d%%", u"Pamięć fizyczna: %d%%", u"Физическая память: %d%%", u"Фізична пам'ять: %d%%", u"物理内存: %d%%"}},
    {u"Not Allowed", {u"Nicht zulässig", u"Niedozwolone", u"Не разрешено", u"Не дозволено", u"不允许"}},
    {u"Disabled", {u"Deaktiviert", u"Wyłączone", u"Отключено", u"Вимкнено", u"已禁用"}},
    {u"Enabled", {u"Aktiviert", u"Włączone", u"Включено", u"Увімкнено", u"已启用"}},
    {u"Dump Process", {u"Prozessabbild erstellen", u"Utwórz zrzut procesu", u"Создать дамп процесса", u"Створити дамп процесу", u"转储进程"}},
    {u"<All Processors>", {u"<Alle Prozessoren>", u"<Wszystkie procesory>", u"<Все процессоры>", u"<Усі процесори>", u"<所有处理器>"}},
    {u"Restart Task Manager", {u"Task-Manager neu starten", u"Uruchom ponownie Menedżera zadań", u"Перезапустить диспетчер задач", u"Перезапустити диспетчер завдань", u"重新启动任务管理器"}},
    {u"Close Task Manager", {u"Task-Manager schließen", u"Zamknij Menedżera zadań", u"Закрыть диспетчер задач", u"Закрити диспетчер завдань", u"关闭任务管理器"}},
    {u"PID (Process Identifier)", {u"PID (Prozess-ID)", u"PID (identyfikator procesu)", u"PID (идентификатор процесса)", u"PID (ідентифікатор процесу)", u"PID(进程标识符)"}},
    {u"Working Set Delta (Memory)", {u"Arbeitssatzdifferenz (Speicher)", u"Różnica zestawu roboczego (pamięć)", u"Изменение рабочего набора (память)", u"Зміна робочого набору (пам'ять)", u"工作集增量(内存)"}},
    {u"Peak Working Set (Memory)", {u"Maximaler Arbeitssatz (Speicher)", u"Szczytowy zestaw roboczy (pamięć)", u"Пиковый рабочий набор (память)", u"Піковий робочий набір (пам'ять)", u"峰值工作集(内存)"}},
    {u"PF Delta", {u"Seitenfehlerdifferenz", u"Różnica błędów stron", u"Изменение ошибок страниц", u"Зміна помилок сторінок", u"页面错误增量"}},
    {u"Page Fault Delta", {u"Seitenfehlerdifferenz", u"Różnica błędów stron", u"Изменение ошибок страниц", u"Зміна помилок сторінок", u"页面错误增量"}},
    {u"Paged Pool", {u"Ausgelagerter Pool", u"Pula stronicowana", u"Выгружаемый пул", u"Вивантажуваний пул", u"分页池"}},
    {u"NP Pool", {u"Nicht ausgelagerter Pool", u"Pula niestronicowana", u"Невыгружаемый пул", u"Невивантажуваний пул", u"非分页池"}},
    {u"Base Pri", {u"Basispriorität", u"Priorytet bazowy", u"Базовый приоритет", u"Базовий пріоритет", u"基本优先级"}},
    {u"Base Priority", {u"Basispriorität", u"Priorytet bazowy", u"Базовый приоритет", u"Базовий пріоритет", u"基本优先级"}},
    {u"I/O Reads", {u"E/A-Lesevorgänge", u"Odczyty We/Wy", u"Операции чтения", u"Операції читання", u"I/O 读取"}},
    {u"I/O Writes", {u"E/A-Schreibvorgänge", u"Zapisy We/Wy", u"Операции записи", u"Операції записування", u"I/O 写入"}},
    {u"I/O Other", {u"E/A-Weitere", u"Inne operacje We/Wy", u"Прочие операции ввода-вывода", u"Інші операції введення-виведення", u"I/O 其他"}},
    {u"I/O Read Bytes", {u"E/A-Bytes gelesen", u"Odczytane bajty We/Wy", u"Прочитано байт", u"Прочитано байтів", u"I/O 读取字节"}},
    {u"I/O Write Bytes", {u"E/A-Bytes geschrieben", u"Zapisane bajty We/Wy", u"Записано байт", u"Записано байтів", u"I/O 写入字节"}},
    {u"I/O Other Bytes", {u"E/A-Weitere Bytes", u"Inne bajty We/Wy", u"Прочие байты ввода-вывода", u"Інші байти введення-виведення", u"I/O 其他字节"}},
    {u"Memory - Working Set", {u"Speicher – Arbeitssatz", u"Pamięć — zestaw roboczy", u"Память — рабочий набор", u"Пам'ять — робочий набір", u"内存 - 工作集"}},
    {u"Memory - Working Set Delta", {u"Speicher – Arbeitssatzdifferenz", u"Pamięć — różnica zestawu roboczego", u"Память — изменение рабочего набора", u"Пам'ять — зміна робочого набору", u"内存 - 工作集增量"}},
    {u"Memory - Private Working Set", {u"Speicher – privater Arbeitssatz", u"Pamięć — prywatny zestaw roboczy", u"Память — частный рабочий набор", u"Пам'ять — приватний робочий набір", u"内存 - 专用工作集"}},
    {u"Memory - Peak Working Set", {u"Speicher – maximaler Arbeitssatz", u"Pamięć — szczytowy zestaw roboczy", u"Память — пиковый рабочий набор", u"Пам'ять — піковий робочий набір", u"内存 - 峰值工作集"}},
    {u"Memory - Commit Size", {u"Speicher – zugesicherte Größe", u"Pamięć — rozmiar zadeklarowany", u"Память — размер выделения", u"Пам'ять — розмір виділення", u"内存 - 提交大小"}},
    {u"Memory - Paged Pool", {u"Speicher – ausgelagerter Pool", u"Pamięć — pula stronicowana", u"Память — выгружаемый пул", u"Пам'ять — вивантажуваний пул", u"内存 - 分页池"}},
    {u"Memory - Non-paged Pool", {u"Speicher – nicht ausgelagerter Pool", u"Pamięć — pula niestronicowana", u"Память — невыгружаемый пул", u"Пам'ять — невивантажуваний пул", u"内存 - 非分页池"}},
    {u"User Account Control (UAC) Virtualization", {u"Benutzerkontensteuerung (UAC) – Virtualisierung", u"Wirtualizacja kontroli konta użytkownika (UAC)", u"Виртуализация контроля учетных записей (UAC)", u"Віртуалізація контролю облікових записів (UAC)", u"用户帐户控制(UAC)虚拟化"}},
    {u"Adapter Description", {u"Adapterbeschreibung", u"Opis karty", u"Описание адаптера", u"Опис адаптера", u"适配器描述"}},
    {u"Bytes", {u"Bytes", u"Bajty", u"Байты", u"Байти", u"字节"}},
    {u"Operational", {u"Betriebsbereit", u"Działa", u"Работает", u"Працює", u"可运行"}},
    {u"Non Operational", {u"Nicht betriebsbereit", u"Nie działa", u"Не работает", u"Не працює", u"不可运行"}},
    {u"Unreachable", {u"Nicht erreichbar", u"Nieosiągalny", u"Недоступен", u"Недоступний", u"无法访问"}},
    {u"Percentage of time the processor is idle", {u"Prozentualer Anteil der Prozessorleerlaufzeit", u"Procent czasu bezczynności procesora", u"Процент времени бездействия процессора", u"Відсоток часу бездіяльності процесора", u"处理器空闲时间百分比"}},
    {u"Runs a new program", {u"Führt ein neues Programm aus", u"Uruchamia nowy program", u"Запускает новую программу", u"Запускає нову програму", u"运行新程序"}},
    {u"Exits Task Manager", {u"Beendet den Task-Manager", u"Zamyka Menedżera zadań", u"Закрывает диспетчер задач", u"Закриває диспетчер завдань", u"退出任务管理器"}},
    {u"Total CPU", {u"CPU insgesamt", u"Łączne użycie procesora", u"Общая загрузка ЦП", u"Загальне використання ЦП", u"CPU 总计"}},
    {u"Kernel CPU", {u"Kernel-CPU", u"Procesor jądra", u"Загрузка ЦП ядром", u"Використання ЦП ядром", u"内核 CPU"}},
    {u"Shadowing", {u"Spiegelung", u"Obserwowanie", u"Теневое управление", u"Тіньове керування", u"监视"}},
    {u"&Alt", {u"&Alt", u"&Alt", u"&Alt", u"&Alt", u"Alt(&A)"}},
    {u"&Ctrl", {u"&Strg", u"&Ctrl", u"&Ctrl", u"&Ctrl", u"Ctrl(&C)"}},
    {u"&ID", {u"&ID", u"&ID", u"&Код", u"&Код", u"ID(&I)"}},
    {u"&Reset", {u"&Zurücksetzen", u"&Resetuj", u"&Сбросить", u"&Скинути", u"重置(&R)"}},
    {u"&Shift", {u"&Umschalt", u"&Shift", u"&Shift", u"&Shift", u"Shift(&S)"}},
    {u"&Show Scale", {u"&Skala anzeigen", u"Pokaż &skalę", u"Показать &шкалу", u"Показати &шкалу", u"显示刻度(&S)"}},
    {u"&Tab Always Active", {u"&Registerkarte immer aktiv", u"&Karta zawsze aktywna", u"&Вкладка всегда активна", u"&Вкладка завжди активна", u"选项卡始终活动(&T)"}},
    {u"&To end a remote control session, press this key on the numeric keypad, plus the keys selected below:", {u"&Zum Beenden der Remotesteuerung drücken Sie diese Taste auf dem Ziffernblock zusammen mit den unten ausgewählten Tasten:", u"&Aby zakończyć sesję zdalnego sterowania, naciśnij ten klawisz na klawiaturze numerycznej wraz z klawiszami wybranymi poniżej:", u"&Чтобы завершить сеанс удаленного управления, нажмите эту клавишу на цифровой клавиатуре вместе с выбранными ниже клавишами:", u"&Щоб завершити сеанс віддаленого керування, натисніть цю клавішу на цифровій клавіатурі разом із вибраними нижче клавішами:", u"要结束远程控制会话，请按数字键盘上的此键及下列选定的键(&T):"}},
    {u"&To end a remote control session, press this key, plus the keys selected below:", {u"&Zum Beenden der Remotesteuerung drücken Sie diese Taste zusammen mit den unten ausgewählten Tasten:", u"&Aby zakończyć sesję zdalnego sterowania, naciśnij ten klawisz wraz z klawiszami wybranymi poniżej:", u"&Чтобы завершить сеанс удаленного управления, нажмите эту клавишу вместе с выбранными ниже клавишами:", u"&Щоб завершити сеанс віддаленого керування, натисніть цю клавішу разом із вибраними нижче клавішами:", u"要结束远程控制会话，请按此键及下列选定的键(&T):"}},
    {u"A single history graph shows total CPU usage", {u"Ein Verlaufsdiagramm zeigt die gesamte CPU-Auslastung", u"Jeden wykres historii pokazuje łączne użycie procesora", u"Один график показывает общую загрузку ЦП", u"Один графік показує загальне використання ЦП", u"用一个历史图形显示 CPU 总使用率"}},
    {u"A&uto Scale", {u"A&utomatisch skalieren", u"Skala a&utomatyczna", u"&Автомасштаб", u"&Автомасштаб", u"自动缩放(&U)"}},
    {u"Adjusts the scale of the graphs.", {u"Passt die Skalierung der Diagramme an.", u"Dostosowuje skalę wykresów.", u"Изменяет масштаб графиков.", u"Змінює масштаб графіків.", u"调整图形的刻度。"}},
    {u"Apple", {u"Apfel", u"Jabłko", u"Яблоко", u"Яблуко", u"苹果"}},
    {u"Attach debugger", {u"Debugger anfügen", u"Dołącz debuger", u"Подключить отладчик", u"Підключити налагоджувач", u"附加调试器"}},
    {u"Attaches the debugger to this process", {u"Fügt den Debugger an diesen Prozess an", u"Dołącza debuger do tego procesu", u"Подключает отладчик к этому процессу", u"Підключає налагоджувач до цього процесу", u"将调试器附加到此进程"}},
    {u"Banana", {u"Banane", u"Banan", u"Банан", u"Банан", u"香蕉"}},
    {u"Brings the window to the front, but does not switch to it", {u"Bringt das Fenster in den Vordergrund, ohne zu ihm zu wechseln", u"Przenosi okno na wierzch, ale nie przełącza do niego", u"Выводит окно на передний план, не переключаясь на него", u"Виводить вікно на передній план, не перемикаючись на нього", u"将窗口置于前台，但不切换到该窗口"}},
    {u"Bytes &Received\t(Yellow)", {u"Bytes &empfangen\t(Gelb)", u"Bajty &odebrane\t(żółty)", u"&Получено байт\t(желтый)", u"&Отримано байтів\t(жовтий)", u"接收的字节(&R)\t(黄色)"}},
    {u"Bytes &Sent\t(Red)", {u"Bytes &gesendet\t(Rot)", u"Bajty &wysłane\t(czerwony)", u"&Отправлено байт\t(красный)", u"&Надіслано байтів\t(червоний)", u"发送的字节(&S)\t(红色)"}},
    {u"Bytes &Total\t(Green)", {u"Bytes &insgesamt\t(Grün)", u"Bajty &razem\t(zielony)", u"Байт &всего\t(зеленый)", u"Байтів &усього\t(зелений)", u"字节总数(&T)\t(绿色)"}},
    {u"Bytes Per Interval", {u"Bytes pro Intervall", u"Bajty na interwał", u"Байт за интервал", u"Байтів за інтервал", u"每间隔字节数"}},
    {u"Bytes Received Per Interval", {u"Empfangene Bytes pro Intervall", u"Bajty odebrane na interwał", u"Получено байт за интервал", u"Отримано байтів за інтервал", u"每间隔接收字节数"}},
    {u"Bytes Received Throughput", {u"Empfangsdurchsatz in Bytes", u"Przepływność odebranych bajtów", u"Скорость приема байт", u"Швидкість отримання байтів", u"接收字节吞吐量"}},
    {u"Bytes Sent Per Interval", {u"Gesendete Bytes pro Intervall", u"Bajty wysłane na interwał", u"Отправлено байт за интервал", u"Надіслано байтів за інтервал", u"每间隔发送字节数"}},
    {u"Bytes Sent Throughput", {u"Sendedurchsatz in Bytes", u"Przepływność wysłanych bajtów", u"Скорость отправки байт", u"Швидкість надсилання байтів", u"发送字节吞吐量"}},
    {u"Bytes Throughput", {u"Bytedurchsatz", u"Przepływność bajtów", u"Скорость передачи байт", u"Швидкість передавання байтів", u"字节吞吐量"}},
    {u"CPU %2!u! (Node %1!d!)", {u"CPU %2!u! (Knoten %1!d!)", u"CPU %2!u! (węzeł %1!d!)", u"ЦП %2!u! (узел %1!d!)", u"ЦП %2!u! (вузол %1!d!)", u"CPU %2!u! (节点 %1!d!)"}},
    {u"CPU %d", {u"CPU %d", u"CPU %d", u"ЦП %d", u"ЦП %d", u"CPU %d"}},
    {u"CPU %u", {u"CPU %u", u"CPU %u", u"ЦП %u", u"ЦП %u", u"CPU %u"}},
    {u"CPU Usage: %d%% Kernel Time: %d%%", {u"CPU-Auslastung: %d%% Kernel-Zeit: %d%%", u"Użycie procesora: %d%% Czas jądra: %d%%", u"Загрузка ЦП: %d%% Время ядра: %d%%", u"Використання ЦП: %d%% Час ядра: %d%%", u"CPU 使用率: %d%% 内核时间: %d%%"}},
    {u"Can't remote control Session (ID %lu) because Remote control is disabled on that Session.", {u"Sitzung (ID %lu) kann nicht ferngesteuert werden, da die Remotesteuerung dort deaktiviert ist.", u"Nie można zdalnie sterować sesją (ID %lu), ponieważ zdalne sterowanie jest w niej wyłączone.", u"Невозможно управлять сеансом (код %lu), так как удаленное управление в нем отключено.", u"Неможливо керувати сеансом (код %lu), оскільки віддалене керування в ньому вимкнуто.", u"无法远程控制会话(ID %lu)，因为该会话已禁用远程控制。"}},
    {u"Can't remote control Session (ID %lu) because it is disconnected with user's required permission enabled.", {u"Sitzung (ID %lu) kann nicht ferngesteuert werden, da sie getrennt ist und die Zustimmung des Benutzers erfordert.", u"Nie można zdalnie sterować sesją (ID %lu), ponieważ jest rozłączona i wymaga zgody użytkownika.", u"Невозможно управлять сеансом (код %lu), так как он отключен и требует разрешения пользователя.", u"Неможливо керувати сеансом (код %lu), оскільки його відключено й потрібен дозвіл користувача.", u"无法远程控制会话(ID %lu)，因为会话已断开且要求用户许可。"}},
    {u"Cascades the windows diagonally on the desktop", {u"Ordnet die Fenster überlappend auf dem Desktop an", u"Rozmieszcza okna kaskadowo na pulpicie", u"Располагает окна каскадом на рабочем столе", u"Розташовує вікна каскадом на робочому столі", u"在桌面上层叠排列窗口"}},
    {u"Change virtualization", {u"Virtualisierung ändern", u"Zmień wirtualizację", u"Изменить виртуализацию", u"Змінити віртуалізацію", u"更改虚拟化"}},
    {u"Changing virtualization on a process may lead to undesired results including loss of data. You should do this only for debugging.", {u"Das Ändern der Virtualisierung eines Prozesses kann unerwünschte Ergebnisse einschließlich Datenverlust verursachen. Tun Sie dies nur zum Debuggen.", u"Zmiana wirtualizacji procesu może mieć niepożądane skutki, w tym utratę danych. Należy to robić wyłącznie w celu debugowania.", u"Изменение виртуализации процесса может привести к нежелательным последствиям, включая потерю данных. Делайте это только для отладки.", u"Зміна віртуалізації процесу може мати небажані наслідки, зокрема втрату даних. Робіть це лише для налагодження.", u"更改进程的虚拟化可能产生不良结果，包括数据丢失。仅应在调试时执行此操作。"}},
    {u"Controls which processors the process will be allowed to run on", {u"Legt fest, auf welchen Prozessoren der Prozess ausgeführt werden darf", u"Określa, na których procesorach może działać proces", u"Определяет, на каких процессорах может выполняться процесс", u"Визначає, на яких процесорах може виконуватися процес", u"控制允许此进程使用的处理器"}},
    {u"Data Execution Prevention", {u"Datenausführungsverhinderung", u"Zapobieganie wykonywaniu danych", u"Предотвращение выполнения данных", u"Запобігання виконанню даних", u"数据执行保护"}},
    {u"Debugging a process may result in loss of data.", {u"Das Debuggen eines Prozesses kann zu Datenverlust führen.", u"Debugowanie procesu może spowodować utratę danych.", u"Отладка процесса может привести к потере данных.", u"Налагодження процесу може спричинити втрату даних.", u"调试进程可能导致数据丢失。"}},
    {u"Display does not automatically update", {u"Die Anzeige wird nicht automatisch aktualisiert", u"Ekran nie jest odświeżany automatycznie", u"Отображение не обновляется автоматически", u"Відображення не оновлюється автоматично", u"不自动更新显示"}},
    {u"Displays Task Manager help topics", {u"Zeigt die Task-Manager-Hilfethemen an", u"Wyświetla tematy Pomocy Menedżera zadań", u"Открывает справку диспетчера задач", u"Відкриває довідку диспетчера завдань", u"显示任务管理器帮助主题"}},
    {u"Displays kernel time in the performance graphs", {u"Zeigt Kernel-Zeiten in den Leistungsdiagrammen an", u"Wyświetla czas jądra na wykresach wydajności", u"Показывает время ядра на графиках быстродействия", u"Показує час ядра на графіках продуктивності", u"在性能图形中显示内核时间"}},
    {u"Displays program information, version number, and copyright", {u"Zeigt Programminformationen, Versionsnummer und Copyright an", u"Wyświetla informacje o programie, numer wersji i prawa autorskie", u"Показывает сведения о программе, номер версии и авторские права", u"Показує відомості про програму, номер версії та авторські права", u"显示程序信息、版本号和版权"}},
    {u"Do you want to attach the debugger to '%s'?", {u"Möchten Sie den Debugger an '%s' anfügen?", u"Czy chcesz dołączyć debuger do '%s'?", u"Подключить отладчик к '%s'?", u"Підключити налагоджувач до '%s'?", u"是否将调试器附加到“%s”？"}},
    {u"Do you want to change virtualization for '%s'?", {u"Möchten Sie die Virtualisierung für '%s' ändern?", u"Czy chcesz zmienić wirtualizację dla '%s'?", u"Изменить виртуализацию для '%s'?", u"Змінити віртуалізацію для '%s'?", u"是否更改“%s”的虚拟化？"}},
    {u"Each CPU has its own history graph", {u"Jede CPU hat ein eigenes Verlaufsdiagramm", u"Każdy procesor ma własny wykres historii", u"Для каждого ЦП отображается отдельный график", u"Для кожного ЦП відображається окремий графік", u"每个 CPU 都有独立的历史图形"}},
    {u"Each CPU in the NUMA node has its own history graph", {u"Jede CPU im NUMA-Knoten hat ein eigenes Verlaufsdiagramm", u"Każdy procesor w węźle NUMA ma własny wykres historii", u"Для каждого ЦП в узле NUMA отображается отдельный график", u"Для кожного ЦП у вузлі NUMA відображається окремий графік", u"NUMA 节点中的每个 CPU 都有独立的历史图形"}},
    {u"Each NUMA node has its own history graph", {u"Jeder NUMA-Knoten hat ein eigenes Verlaufsdiagramm", u"Każdy węzeł NUMA ma własny wykres historii", u"Для каждого узла NUMA отображается отдельный график", u"Для кожного вузла NUMA відображається окремий графік", u"每个 NUMA 节点都有独立的历史图形"}},
    {u"Force Task Manager to update now, regardless of Update Speed setting", {u"Aktualisiert den Task-Manager sofort, unabhängig von der Aktualisierungsgeschwindigkeit", u"Wymusza natychmiastowe odświeżenie Menedżera zadań niezależnie od ustawionej szybkości", u"Немедленно обновляет диспетчер задач независимо от скорости обновления", u"Негайно оновлює диспетчер завдань незалежно від швидкості оновлення", u"立即强制更新任务管理器，不受更新速度设置影响"}},
    {u"Graph bytes received.", {u"Zeigt empfangene Bytes als Diagramm an.", u"Pokazuje wykres odebranych bajtów.", u"Показывает график полученных байт.", u"Показує графік отриманих байтів.", u"绘制接收字节图形。"}},
    {u"Graph bytes sent.", {u"Zeigt gesendete Bytes als Diagramm an.", u"Pokazuje wykres wysłanych bajtów.", u"Показывает график отправленных байт.", u"Показує графік надісланих байтів.", u"绘制发送字节图形。"}},
    {u"Graph the sum of the bytes sent and received.", {u"Zeigt die Summe gesendeter und empfangener Bytes als Diagramm an.", u"Pokazuje wykres sumy wysłanych i odebranych bajtów.", u"Показывает график суммы отправленных и полученных байт.", u"Показує графік суми надісланих та отриманих байтів.", u"绘制发送和接收字节总和的图形。"}},
    {u"Group %d", {u"Gruppe %d", u"Grupa %d", u"Группа %d", u"Група %d", u"组 %d"}},
    {u"Hide Task Manager when it is minimized", {u"Blendet den Task-Manager beim Minimieren aus", u"Ukrywa Menedżera zadań po zminimalizowaniu", u"Скрывает диспетчер задач при сворачивании", u"Приховує диспетчер завдань під час згортання", u"最小化时隐藏任务管理器"}},
    {u"Hides the title and menu bars", {u"Blendet Titel- und Menüleiste aus", u"Ukrywa pasek tytułu i menu", u"Скрывает заголовок и строку меню", u"Приховує заголовок і рядок меню", u"隐藏标题栏和菜单栏"}},
    {u"Maximizes the windows", {u"Maximiert die Fenster", u"Maksymalizuje okna", u"Разворачивает окна", u"Розгортає вікна", u"最大化窗口"}},
    {u"Message from %s - %s", {u"Nachricht von %s - %s", u"Wiadomość od %s - %s", u"Сообщение от %s - %s", u"Повідомлення від %s - %s", u"来自 %s 的消息 - %s"}},
    {u"Minimizes the windows", {u"Minimiert die Fenster", u"Minimalizuje okna", u"Сворачивает окна", u"Згортає вікна", u"最小化窗口"}},
    {u"Nonunicasts", {u"Nicht-Unicast-Pakete", u"Pakiety inne niż unicast", u"Неодноадресные пакеты", u"Неодноадресні пакети", u"非单播数"}},
    {u"Nonunicasts Per Interval", {u"Nicht-Unicast-Pakete pro Intervall", u"Pakiety inne niż unicast na interwał", u"Неодноадресные пакеты за интервал", u"Неодноадресні пакети за інтервал", u"每间隔非单播数"}},
    {u"Nonunicasts Received", {u"Empfangene Nicht-Unicast-Pakete", u"Odebrane pakiety inne niż unicast", u"Получено неодноадресных пакетов", u"Отримано неодноадресних пакетів", u"接收的非单播数"}},
    {u"Nonunicasts Received Per Interval", {u"Empfangene Nicht-Unicast-Pakete pro Intervall", u"Odebrane pakiety inne niż unicast na interwał", u"Получено неодноадресных пакетов за интервал", u"Отримано неодноадресних пакетів за інтервал", u"每间隔接收非单播数"}},
    {u"Nonunicasts Sent", {u"Gesendete Nicht-Unicast-Pakete", u"Wysłane pakiety inne niż unicast", u"Отправлено неодноадресных пакетов", u"Надіслано неодноадресних пакетів", u"发送的非单播数"}},
    {u"Nonunicasts Sent Per Interval", {u"Gesendete Nicht-Unicast-Pakete pro Intervall", u"Wysłane pakiety inne niż unicast na interwał", u"Отправлено неодноадресных пакетов за интервал", u"Надіслано неодноадресних пакетів за інтервал", u"每间隔发送非单播数"}},
    {u"Numa Node %d CPU Usage History", {u"CPU-Auslastungsverlauf für NUMA-Knoten %d", u"Historia użycia procesora węzła NUMA %d", u"Хронология загрузки ЦП узла NUMA %d", u"Історія використання ЦП вузла NUMA %d", u"NUMA 节点 %d CPU 使用记录"}},
    {u"Numa Node CPU Usage History", {u"CPU-Auslastungsverlauf des NUMA-Knotens", u"Historia użycia procesora węzła NUMA", u"Хронология загрузки ЦП узла NUMA", u"Історія використання ЦП вузла NUMA", u"NUMA 节点 CPU 使用记录"}},
    {u"One Graph Per CPU in NUMA Node %d", {u"Ein Diagramm pro CPU in NUMA-Knoten %d", u"Jeden wykres na procesor w węźle NUMA %d", u"По графику на ЦП в узле NUMA %d", u"По графіку на ЦП у вузлі NUMA %d", u"NUMA 节点 %d 中的每个 CPU 一个图形"}},
    {u"One or more of the processes in this process tree could not\nbe ended.  The operation was not fully successful.", {u"Mindestens ein Prozess dieser Prozessstruktur konnte nicht\nbeendet werden.  Der Vorgang war nicht vollständig erfolgreich.", u"Nie można zakończyć co najmniej jednego procesu w tym drzewie.\nOperacja nie powiodła się w pełni.", u"Не удалось завершить один или несколько процессов в этом дереве.\nОперация выполнена не полностью.", u"Не вдалося завершити один або кілька процесів у цьому дереві.\nОперацію виконано не повністю.", u"无法结束此进程树中的一个或多个进程。\n操作未完全成功。"}},
    {u"Opens the folder containing the process executable", {u"Öffnet den Ordner mit der ausführbaren Prozessdatei", u"Otwiera folder zawierający plik wykonywalny procesu", u"Открывает папку с исполняемым файлом процесса", u"Відкриває папку з виконуваним файлом процесу", u"打开包含进程可执行文件的文件夹"}},
    {u"Peach", {u"Pfirsich", u"Brzoskwinia", u"Персик", u"Персик", u"桃"}},
    {u"Pear", {u"Birne", u"Gruszka", u"Груша", u"Груша", u"梨"}},
    {u"Removes the process from the system", {u"Entfernt den Prozess aus dem System", u"Usuwa proces z systemu", u"Удаляет процесс из системы", u"Видаляє процес із системи", u"从系统中移除此进程"}},
    {u"Removes this process and all descendants from the system.", {u"Entfernt diesen Prozess und alle untergeordneten Prozesse aus dem System.", u"Usuwa ten proces i wszystkie procesy potomne z systemu.", u"Удаляет этот процесс и все дочерние процессы из системы.", u"Видаляє цей процес і всі дочірні процеси із системи.", u"从系统中移除此进程及其所有后代进程。"}},
    {u"Reset all adapter history.", {u"Setzt den gesamten Adapterverlauf zurück.", u"Resetuje całą historię kart.", u"Сбрасывает всю историю адаптеров.", u"Скидає всю історію адаптерів.", u"重置所有适配器记录。"}},
    {u"Restores Task Manager from its hidden state", {u"Stellt den ausgeblendeten Task-Manager wieder her", u"Przywraca ukrytego Menedżera zadań", u"Восстанавливает скрытый диспетчер задач", u"Відновлює прихований диспетчер завдань", u"还原隐藏的任务管理器"}},
    {u"Select which columns will be visible on the Networking page.", {u"Wählt die sichtbaren Spalten auf der Netzwerkseite aus.", u"Wybiera kolumny widoczne na stronie Sieć.", u"Выбирает видимые столбцы на странице сети.", u"Вибирає видимі стовпці на сторінці мережі.", u"选择联网页上可见的列。"}},
    {u"Select which columns will be visible on the Process page", {u"Wählt die sichtbaren Spalten auf der Prozessseite aus", u"Wybiera kolumny widoczne na stronie Procesy", u"Выбирает видимые столбцы на странице процессов", u"Вибирає видимі стовпці на сторінці процесів", u"选择进程页上可见的列"}},
    {u"Select which columns will be visible on the Users page", {u"Wählt die sichtbaren Spalten auf der Benutzerseite aus", u"Wybiera kolumny widoczne na stronie Użytkownicy", u"Выбирает видимые столбцы на странице пользователей", u"Вибирає видимі стовпці на сторінці користувачів", u"选择用户页上可见的列"}},
    {u"Session (ID %lu) remote control failed.", {u"Remotesteuerung der Sitzung (ID %lu) fehlgeschlagen.", u"Zdalne sterowanie sesją (ID %lu) nie powiodło się.", u"Не удалось управлять сеансом (код %lu).", u"Не вдалося керувати сеансом (код %lu).", u"远程控制会话(ID %lu)失败。"}},
    {u"Sets process to the ABOVE NORMAL priority class", {u"Setzt die Prozesspriorität auf HÖHER ALS NORMAL", u"Ustawia priorytet procesu POWYŻEJ NORMALNEGO", u"Задает процессу приоритет ВЫШЕ СРЕДНЕГО", u"Задає процесу пріоритет ВИЩЕ ЗВИЧАЙНОГО", u"将进程优先级设为高于正常"}},
    {u"Sets process to the BELOW NORMAL priority class", {u"Setzt die Prozesspriorität auf NIEDRIGER ALS NORMAL", u"Ustawia priorytet procesu PONIŻEJ NORMALNEGO", u"Задает процессу приоритет НИЖЕ СРЕДНЕГО", u"Задає процесу пріоритет НИЖЧЕ ЗВИЧАЙНОГО", u"将进程优先级设为低于正常"}},
    {u"Sets process to the HIGH priority class", {u"Setzt die Prozesspriorität auf HOCH", u"Ustawia priorytet procesu WYSOKI", u"Задает процессу ВЫСОКИЙ приоритет", u"Задає процесу ВИСОКИЙ пріоритет", u"将进程优先级设为高"}},
    {u"Sets process to the LOW priority class", {u"Setzt die Prozesspriorität auf NIEDRIG", u"Ustawia priorytet procesu NISKI", u"Задает процессу НИЗКИЙ приоритет", u"Задає процесу НИЗЬКИЙ пріоритет", u"将进程优先级设为低"}},
    {u"Sets process to the NORMAL priority class", {u"Setzt die Prozesspriorität auf NORMAL", u"Ustawia priorytet procesu NORMALNY", u"Задает процессу ОБЫЧНЫЙ приоритет", u"Задає процесу ЗВИЧАЙНИЙ пріоритет", u"将进程优先级设为正常"}},
    {u"Sets process to the REALTIME priority class", {u"Setzt die Prozesspriorität auf ECHTZEIT", u"Ustawia priorytet procesu CZASU RZECZYWISTEGO", u"Задает процессу приоритет РЕАЛЬНОГО ВРЕМЕНИ", u"Задає процесу пріоритет РЕАЛЬНОГО ЧАСУ", u"将进程优先级设为实时"}},
    {u"Show &Cumulative Data", {u"&Kumulierte Daten anzeigen", u"Pokaż dane &skumulowane", u"Показать &суммарные данные", u"Показати &сукупні дані", u"显示累积数据(&C)"}},
    {u"Show the scale.", {u"Zeigt die Skala an.", u"Pokazuje skalę.", u"Показывает шкалу.", u"Показує шкалу.", u"显示刻度。"}},
    {u"Shows 16-bit Windows tasks under the associated ntvdm.exe", {u"Zeigt 16-Bit-Windows-Tasks unter dem zugehörigen ntvdm.exe an", u"Pokazuje 16-bitowe zadania Windows pod odpowiednim ntvdm.exe", u"Показывает 16-разрядные задачи Windows под соответствующим ntvdm.exe", u"Показує 16-розрядні завдання Windows під відповідним ntvdm.exe", u"在关联的 ntvdm.exe 下显示 16 位 Windows 任务"}},
    {u"Shows all of the data that passed through the network adapter.", {u"Zeigt alle durch den Netzwerkadapter übertragenen Daten an.", u"Pokazuje wszystkie dane przesłane przez kartę sieciową.", u"Показывает все данные, прошедшие через сетевой адаптер.", u"Показує всі дані, що пройшли через мережевий адаптер.", u"显示通过网络适配器的所有数据。"}},
    {u"Shows the domain to which each user account belongs", {u"Zeigt die Domäne jedes Benutzerkontos an", u"Pokazuje domenę, do której należy każde konto użytkownika", u"Показывает домен каждой учетной записи пользователя", u"Показує домен кожного облікового запису користувача", u"显示每个用户帐户所属的域"}},
    {u"Task Manager is minimized when a SwitchTo operation is performed", {u"Minimiert den Task-Manager beim Wechseln zu einer Anwendung", u"Minimalizuje Menedżera zadań po przełączeniu do aplikacji", u"Сворачивает диспетчер задач при переключении на приложение", u"Згортає диспетчер завдань під час перемикання до програми", u"切换到应用程序时最小化任务管理器"}},
    {u"Task Manager remains in front of all other windows unless minimized", {u"Der Task-Manager bleibt vor allen anderen Fenstern, sofern er nicht minimiert ist", u"Menedżer zadań pozostaje nad innymi oknami, dopóki nie zostanie zminimalizowany", u"Диспетчер задач остается поверх всех окон, пока не свернут", u"Диспетчер завдань залишається поверх усіх вікон, доки його не згорнуто", u"除非最小化，否则任务管理器保持在所有其他窗口前面"}},
    {u"The Networking tab collects data even if it is not selected.", {u"Die Netzwerkregisterkarte erfasst Daten, auch wenn sie nicht ausgewählt ist.", u"Karta Sieć zbiera dane nawet wtedy, gdy nie jest wybrana.", u"Вкладка сети собирает данные, даже если она не выбрана.", u"Вкладка мережі збирає дані, навіть якщо її не вибрано.", u"即使未选中联网页，也会收集数据。"}},
    {u"The number of installed processors has changed.\n\nThe data displayed is invalid.", {u"Die Anzahl der installierten Prozessoren hat sich geändert.\n\nDie angezeigten Daten sind ungültig.", u"Liczba zainstalowanych procesorów uległa zmianie.\n\nWyświetlane dane są nieprawidłowe.", u"Количество установленных процессоров изменилось.\n\nОтображаемые данные недействительны.", u"Кількість установлених процесорів змінилася.\n\nВідображені дані недійсні.", u"已安装的处理器数量已更改。\n\n显示的数据无效。"}},
    {u"The password was incorrect. Try again.", {u"Das Kennwort war falsch. Versuchen Sie es erneut.", u"Hasło było nieprawidłowe. Spróbuj ponownie.", u"Неверный пароль. Повторите попытку.", u"Неправильний пароль. Спробуйте ще раз.", u"密码不正确，请重试。"}},
    {u"Tiles the windows horizontally on the desktop", {u"Ordnet die Fenster horizontal auf dem Desktop an", u"Rozmieszcza okna poziomo na pulpicie", u"Располагает окна на рабочем столе сверху вниз", u"Розташовує вікна на робочому столі згори вниз", u"在桌面上横向平铺窗口"}},
    {u"Tiles the windows vertically on the desktop", {u"Ordnet die Fenster vertikal auf dem Desktop an", u"Rozmieszcza okna pionowo na pulpicie", u"Располагает окна на рабочем столе слева направо", u"Розташовує вікна на робочому столі зліва направо", u"在桌面上纵向平铺窗口"}},
    {u"Unable to Access or Set Process Affinity", {u"Prozesszugehörigkeit kann nicht gelesen oder festgelegt werden", u"Nie można odczytać ani ustawić koligacji procesu", u"Не удалось получить или задать сходство процесса", u"Не вдалося отримати або задати спорідненість процесу", u"无法访问或设置进程相关性"}},
    {u"Unable to Completely End the Process Tree ", {u"Prozessstruktur kann nicht vollständig beendet werden ", u"Nie można całkowicie zakończyć drzewa procesów ", u"Не удалось полностью завершить дерево процессов ", u"Не вдалося повністю завершити дерево процесів ", u"无法完全结束进程树 "}},
    {u"Unable to Set Virtualization", {u"Virtualisierung kann nicht festgelegt werden", u"Nie można ustawić wirtualizacji", u"Не удалось задать виртуализацию", u"Не вдалося задати віртуалізацію", u"无法设置虚拟化"}},
    {u"Unable to set priority to Realtime.  The priority was set to High instead.", {u"Echtzeitpriorität kann nicht festgelegt werden.  Stattdessen wurde Hoch eingestellt.", u"Nie można ustawić priorytetu czasu rzeczywistego.  Zamiast tego ustawiono priorytet wysoki.", u"Не удалось задать приоритет реального времени.  Вместо него задан высокий приоритет.", u"Не вдалося задати пріоритет реального часу.  Натомість задано високий пріоритет.", u"无法设置实时优先级，已改为高优先级。"}},
    {u"Unhandled error occurred while connecting.\n\n#%u %s", {u"Beim Verbinden ist ein unbehandelter Fehler aufgetreten.\n\n#%u %s", u"Podczas łączenia wystąpił nieobsłużony błąd.\n\n#%u %s", u"При подключении произошла необработанная ошибка.\n\n#%u %s", u"Під час підключення сталася необроблена помилка.\n\n#%u %s", u"连接时发生未处理的错误。\n\n#%u %s"}},
    {u"Unicasts", {u"Unicast-Pakete", u"Pakiety unicast", u"Одноадресные пакеты", u"Одноадресні пакети", u"单播数"}},
    {u"Unicasts Per Interval", {u"Unicast-Pakete pro Intervall", u"Pakiety unicast na interwał", u"Одноадресные пакеты за интервал", u"Одноадресні пакети за інтервал", u"每间隔单播数"}},
    {u"Unicasts Received", {u"Empfangene Unicast-Pakete", u"Odebrane pakiety unicast", u"Получено одноадресных пакетов", u"Отримано одноадресних пакетів", u"接收的单播数"}},
    {u"Unicasts Received Per Interval", {u"Empfangene Unicast-Pakete pro Intervall", u"Odebrane pakiety unicast na interwał", u"Получено одноадресных пакетов за интервал", u"Отримано одноадресних пакетів за інтервал", u"每间隔接收单播数"}},
    {u"Unicasts Sent", {u"Gesendete Unicast-Pakete", u"Wysłane pakiety unicast", u"Отправлено одноадресных пакетов", u"Надіслано одноадресних пакетів", u"发送的单播数"}},
    {u"Unicasts Sent Per Interval", {u"Gesendete Unicast-Pakete pro Intervall", u"Wysłane pakiety unicast na interwał", u"Отправлено одноадресных пакетов за интервал", u"Надіслано одноадресних пакетів за інтервал", u"每间隔发送单播数"}},
    {u"Updates the display every four seconds", {u"Aktualisiert die Anzeige alle vier Sekunden", u"Odświeża ekran co cztery sekundy", u"Обновляет отображение каждые четыре секунды", u"Оновлює відображення кожні чотири секунди", u"每四秒更新显示"}},
    {u"Updates the display every one second", {u"Aktualisiert die Anzeige jede Sekunde", u"Odświeża ekran co sekundę", u"Обновляет отображение каждую секунду", u"Оновлює відображення щосекунди", u"每秒更新显示"}},
    {u"Updates the display twice per second", {u"Aktualisiert die Anzeige zweimal pro Sekunde", u"Odświeża ekran dwa razy na sekundę", u"Обновляет отображение дважды в секунду", u"Оновлює відображення двічі на секунду", u"每秒更新显示两次"}},
    {u"User %s (SessionId=%d) could not be disconnected.\n", {u"Benutzer %s (SessionId=%d) konnte nicht getrennt werden.\n", u"Nie można rozłączyć użytkownika %s (SessionId=%d).\n", u"Не удалось отключить пользователя %s (SessionId=%d).\n", u"Не вдалося відключити користувача %s (SessionId=%d).\n", u"无法断开用户 %s (SessionId=%d) 的连接。\n"}},
    {u"User %s (SessionId=%d) could not be logged off.\n", {u"Benutzer %s (SessionId=%d) konnte nicht abgemeldet werden.\n", u"Nie można wylogować użytkownika %s (SessionId=%d).\n", u"Не удалось завершить сеанс пользователя %s (SessionId=%d).\n", u"Не вдалося завершити сеанс користувача %s (SessionId=%d).\n", u"无法注销用户 %s (SessionId=%d)。\n"}},
    {u"Your message to user %s (SessionId=%d) could not be sent.  ", {u"Ihre Nachricht an Benutzer %s (SessionId=%d) konnte nicht gesendet werden.  ", u"Nie można wysłać wiadomości do użytkownika %s (SessionId=%d).  ", u"Не удалось отправить сообщение пользователю %s (SessionId=%d).  ", u"Не вдалося надіслати повідомлення користувачеві %s (SessionId=%d).  ", u"无法向用户 %s (SessionId=%d) 发送消息。  "}},
};
static std::u16string Tr(const std::u16string& s, int lang) {
    if (lang < 0 || lang > 8) return s;
    if (lang >= 4) {
        for (const auto& t : kExtraTranslations)
            if (s == t.en) return t.tr[lang - 4];
        return s;
    }
    for (const auto& t : kTranslations)
        if (s == t.en) return t.tr[lang];
    return s;
}

static void Put(Bytes& o, uint32_t v, int n) {
    for (int i = 0; i < n; i++) o.push_back(static_cast<uint8_t>(v >> (8 * i)));
}
static void PutStr(Bytes& o, const std::u16string& s) {
    for (char16_t c : s) Put(o, c, 2);
    Put(o, 0, 2);
}
static void Align(Bytes& o, size_t a) {
    while (o.size() % a) o.push_back(0);
}
struct StringRes { uint16_t id; const char16_t* text; };
static const StringRes kStrings[] = {
    {2401, u"Graph bytes sent."},
    {2402, u"Graph bytes received."},
    {2403, u"Graph the sum of the bytes sent and received."},
    {2404, u"Select which columns will be visible on the Networking page."},
    {2405, u"Shows all of the data that passed through the network adapter."},
    {2406, u"Reset all adapter history."},
    {2407, u"Adjusts the scale of the graphs."},
    {2408, u"Show the scale."},
    {2410, u"The Networking tab collects data even if it is not selected."},
    {3001, u"Users"},
    {3020, u"Active"},
    {3021, u"Disconnected"},
    {3022, u"Shadowing"},
    {3023, u"Unknown"},
    {3100, u"User"},
    {3101, u"ID"},
    {3102, u"Status"},
    {3103, u"Client Name"},
    {3104, u"Session"},
    {3220, u"Shows the domain to which each user account belongs"},
    {3300, u"Your message to user %s (SessionId=%d) could not be sent.  "},
    {3301, u"User %s (SessionId=%d) could not be logged off.\n"},
    {3302, u"User %s (SessionId=%d) could not be disconnected.\n"},
    {3306, u"If you log off a user, their unsaved data might be lost."},
    {3307, u"Do you want to continue?"},
    {3308, u"Log off user"},
    {3309, u"Are you sure you want to disconnect the selected user(s)?"},
    {3311, u"Disconnect user"},
    {3512, u"Services"},
    {3513, u"Continuing"},
    {3514, u"Pausing"},
    {3515, u"Paused"},
    {3516, u"Running"},
    {3517, u"Starting"},
    {3518, u"Stopping"},
    {3519, u"Stopped"},
    {3520, u"Unknown"},
    {3521, u"Name"},
    {3522, u"Description"},
    {3523, u"Status"},
    {3524, u"Group"},
    {3525, u"Unable to Start Service"},
    {3526, u"Unable to Stop Service"},
    {3527, u"PID"},
    {3528, u"N/A"},
    {10000, u"Performance"},
    {10001, u"Create New Task"},
    {10002, u"Type the name of a program, folder, document, or Internet resource, and Windows will open it for you."},
    {10003, u"Windows Task Manager"},
    {10004, u"Processes"},
    {10005, u"System Idle Process"},
    {10006, u"K"},
    {10007, u"Task Manager Warning"},
    {10011, u"Low"},
    {10012, u"High"},
    {10013, u"Realtime"},
    {10014, u"Normal"},
    {10015, u"N/A"},
    {10016, u"The operation could not be completed.%n%n%1"},
    {10017, u"Unable to Terminate Process"},
    {10018, u"Unable to Attach Debugger"},
    {10019, u"Unable to Change Priority"},
    {10020, u"The operation is not valid for this process."},
    {10021, u"Applications"},
    {10022, u"Not Responding"},
    {10023, u"Running"},
    {10025, u"Task Manager"},
    {10026, u"Task Manager has been disabled by your administrator."},
    {10027, u"Above Normal"},
    {10028, u"Below Normal"},
    {10030, u"Networking"},
    {10031, u"Do you want to end '%s'?"},
    {10032, u"If an open program is associated with this process, it will close and you will lose any unsaved data. If you end a system process, it might result in an unstable system. Are you sure you want to continue?"},
    {10033, u"End process"},
    {10034, u"Do you want to change the priority of '%s'?"},
    {10035, u"Changing the priority of certain processes could cause system instability."},
    {10036, u"Change priority"},
    {10037, u"Percentage of time the processor is idle"},
    {10038, u"Unable to set priority to Realtime.  The priority was set to High instead."},
    {10039, u"Do you want to attach the debugger to '%s'?"},
    {10040, u"Debugging a process may result in loss of data."},
    {10041, u"Attach debugger"},
    {10042, u"Ending this process will shut down the operating system immediately.  You will lose all unsaved data.  Are you sure you want to continue?"},
    {10043, u"Abandon unsaved data and shut down."},
    {10044, u"Do you want to end the system process '%s'?"},
    {10045, u"Shut down"},
    {20001, u"Image Name"},
    {20002, u"PID"},
    {20003, u"User Name"},
    {20004, u"Session ID"},
    {20005, u"CPU"},
    {20006, u"CPU Time"},
    {20007, u"Working Set (Memory)"},
    {20008, u"Working Set Delta (Memory)"},
    {20010, u"Page Faults"},
    {20011, u"PF Delta"},
    {20012, u"Commit Size"},
    {20013, u"Paged Pool"},
    {20014, u"NP Pool"},
    {20015, u"Base Pri"},
    {20016, u"Handles"},
    {20017, u"Threads"},
    {20018, u"USER Objects"},
    {20019, u"GDI Objects"},
    {20020, u"I/O Reads"},
    {20021, u"I/O Writes"},
    {20022, u"I/O Other"},
    {20023, u"I/O Read Bytes"},
    {20024, u"I/O Write Bytes"},
    {20025, u"I/O Other Bytes"},
    {20026, u"Image Path Name"},
    {20027, u"Command Line"},
    {20028, u"UAC Virtualization"},
    {20029, u"Description"},
    {20030, u"Memory (Private Working Set)"},
    {20500, u"PID (Process Identifier)"},
    {20501, u"CPU Usage"},
    {20502, u"Page Fault Delta"},
    {20503, u"Base Priority"},
    {20504, u"Memory - Working Set"},
    {20505, u"Memory - Working Set Delta"},
    {20506, u"Memory - Private Working Set"},
    {20507, u"Memory - Peak Working Set"},
    {20508, u"Memory - Commit Size"},
    {20509, u"Memory - Paged Pool"},
    {20510, u"Memory - Non-paged Pool"},
    {20511, u"User Account Control (UAC) Virtualization"},
    {21000, u"Task"},
    {21001, u"Status"},
    {21008, u"Peak Working Set (Memory)"},
    {21100, u"Adapter Name"},
    {21101, u"Adapter Description"},
    {21102, u"Network Utilization"},
    {21103, u"Link Speed"},
    {21104, u"State"},
    {21105, u"Bytes Sent Throughput"},
    {21106, u"Bytes Received Throughput"},
    {21107, u"Bytes Throughput"},
    {21108, u"Bytes Sent"},
    {21109, u"Bytes Received"},
    {21110, u"Bytes"},
    {21111, u"Bytes Sent Per Interval"},
    {21112, u"Bytes Received Per Interval"},
    {21113, u"Bytes Per Interval"},
    {21114, u"Unicasts Sent"},
    {21115, u"Unicasts Received"},
    {21116, u"Unicasts"},
    {21117, u"Unicasts Sent Per Interval"},
    {21118, u"Unicasts Received Per Interval"},
    {21119, u"Unicasts Per Interval"},
    {21120, u"Nonunicasts Sent"},
    {21121, u"Nonunicasts Received"},
    {21122, u"Nonunicasts"},
    {21123, u"Nonunicasts Sent Per Interval"},
    {21124, u"Nonunicasts Received Per Interval"},
    {21125, u"Nonunicasts Per Interval"},
    {21200, u"G"},
    {21201, u"M"},
    {21202, u"0"},
    {21203, u"bps"},
    {21204, u"Arial"},
    {21205, u"%"},
    {21206, u"Non Operational"},
    {21207, u"Unreachable"},
    {21208, u"Disconnected"},
    {21209, u"Connecting"},
    {21210, u"Connected"},
    {21211, u"Operational"},
    {21212, u"Unknown"},
    {21213, u"-"},
    {21214, u"Commit (MB)"},
    {21215, u"Commit (GB)"},
    {30038, u"Tasks: %d"},
    {30039, u"Processes: %d"},
    {30041, u"CPU Usage: %d%%"},
    {30042, u"CPU Usage: %d%% Kernel Time: %d%%"},
    {30043, u"Tiles the windows vertically on the desktop"},
    {30044, u"%I64d / %I64d"},
    {30056, u"Unable to Access or Set Process Affinity"},
    {30057, u"Physical Memory: %d%%"},
    {40001, u"Runs a new program"},
    {40002, u"Exits Task Manager"},
    {40006, u"Task Manager remains in front of all other windows unless minimized"},
    {40007, u"Task Manager is minimized when a SwitchTo operation is performed"},
    {40021, u"Displays program information, version number, and copyright"},
    {40022, u"Updates the display twice per second"},
    {40023, u"Updates the display every one second"},
    {40024, u"Updates the display every four seconds"},
    {40025, u"Display does not automatically update"},
    {40027, u"Attaches the debugger to this process"},
    {40028, u"Removes the process from the system"},
    {40029, u"Sets process to the REALTIME priority class"},
    {40030, u"Sets process to the ABOVE NORMAL priority class"},
    {40031, u"Sets process to the HIGH priority class"},
    {40032, u"Sets process to the NORMAL priority class"},
    {40033, u"Sets process to the BELOW NORMAL priority class"},
    {40034, u"Sets process to the LOW priority class"},
    {40039, u"Minimizes the windows"},
    {40040, u"Maximizes the windows"},
    {40041, u"Cascades the windows diagonally on the desktop"},
    {40042, u"Tiles the windows horizontally on the desktop"},
    {40045, u"Brings the window to the front, but does not switch to it"},
    {40049, u"Displays Task Manager help topics"},
    {40052, u"Select which columns will be visible on the Process page"},
    {40053, u"Force Task Manager to update now, regardless of Update Speed setting"},
    {40055, u"Controls which processors the process will be allowed to run on"},
    {40056, u"Displays kernel time in the performance graphs"},
    {40059, u"CPU %d"},
    {40060, u"Total CPU"},
    {40061, u"Kernel CPU"},
    {40062, u"Working Set (Memory)"},
    {40064, u"Restores Task Manager from its hidden state"},
    {40065, u"Hide Task Manager when it is minimized"},
    {40072, u"Not Allowed"},
    {40073, u"Disabled"},
    {40074, u"Enabled"},
    {40075, u"Unable to Set Virtualization"},
    {40076, u"Data Execution Prevention"},
    {40077, u"Do you want to change virtualization for '%s'?"},
    {40078, u"Changing virtualization on a process may lead to undesired results including loss of data. You should do this only for debugging."},
    {40079, u"Change virtualization"},
    {40098, u"Shows 16-bit Windows tasks under the associated ntvdm.exe"},
    {40099, u"Hides the title and menu bars"},
    {40102, u"Removes this process and all descendants from the system."},
    {40104, u"Do you want to end the process tree of '%s'?"},
    {40105, u"If open programs or processes are associated with this process tree, they will close and you will lose any unsaved data. If you end a system process, it might result in an unstable system. Are you sure you want to continue?"},
    {40106, u"End process tree"},
    {40107, u"Unable to Completely End the Process Tree "},
    {40108, u"One or more of the processes in this process tree could not\nbe ended.  The operation was not fully successful."},
    {40109, u"Select which columns will be visible on the Users page"},
    {40122, u"Message from %s - %s"},
    {40123, u"Unhandled error occurred while connecting.\n\n#%u %s"},
    {40124, u"Enter the selected User's password."},
    {40125, u"Session (ID %lu) remote control failed."},
    {40126, u"Can't remote control Session (ID %lu) because Remote control is disabled on that Session."},
    {40127, u"Can't remote control Session (ID %lu) because it is disconnected with user's required permission enabled."},
    {40128, u"The password was incorrect. Try again."},
    {40129, u"Dump Process"},
    {40132, u"CPU %u"},
    {40133, u"<All Processors>"},
    {40200, u"One Graph Per CPU in NUMA Node %d"},
    {40201, u"CPU Usage History"},
    {40202, u"CPU Usage History"},
    {40203, u"Numa Node CPU Usage History"},
    {40204, u"Numa Node %d CPU Usage History"},
    {40205, u"Group %d"},
    {40206, u"CPU %2!u! (Node %1!d!)"},
    {50127, u"Opens the folder containing the process executable"},
    {50400, u"The number of installed processors has changed.\n\nThe data displayed is invalid."},
    {50401, u"Restart Task Manager"},
    {50402, u"Restart Task Manager"},
    {50403, u"Close Task Manager"},
    {60000, u"A single history graph shows total CPU usage"},
    {60001, u"Each CPU has its own history graph"},
    {60002, u"Each NUMA node has its own history graph"},
    {60003, u"Each CPU in the NUMA node has its own history graph"},
};

struct MenuItem { uint16_t flags, id; const char16_t* text; };
struct MenuRes { uint16_t id; std::vector<MenuItem> items; };
static const MenuRes kMenus[] = {
    {106, {
        {0x10, 0, u"&File"},
        {0x00, 40001, u"&New Task (Run...)"},
        {0x00, 0, u""},
        {0x80, 40002, u"E&xit Task Manager"},
        {0x10, 0, u"&Options"},
        {0x00, 40006, u"&Always On Top"},
        {0x08, 40007, u"&Minimize On Use"},
        {0x88, 40065, u"&Hide When Minimized"},
        {0x10, 0, u"&View"},
        {0x00, 40053, u"&Refresh Now\tF5"},
        {0x90, 0, u"&Update Speed"},
        {0x00, 40022, u"&High"},
        {0x00, 40023, u"&Normal"},
        {0x00, 40024, u"&Low"},
        {0x80, 40025, u"&Paused"},
        {0x10, 0, u"&Windows"},
        {0x00, 40042, u"Tile &Horizontally"},
        {0x00, 30043, u"Tile &Vertically"},
        {0x00, 40039, u"&Minimize"},
        {0x00, 40040, u"Ma&ximize"},
        {0x00, 40041, u"&Cascade"},
        {0x80, 40045, u"&Bring To Front"},
        {0x90, 0, u"&Help"},
        {0x00, 40049, u"Task Manager &Help Topics\tF1"},
        {0x00, 0, u""},
        {0x80, 40021, u"&About Task Manager"},
    }},
    {111, {
        {0x90, 0, u"Banana"},
        {0x00, 50127, u"&Open File Location"},
        {0x00, 0, u""},
        {0x00, 40028, u"&End Process"},
        {0x00, 40102, u"End Process &Tree"},
        {0x00, 40027, u"&Debug"},
        {0x00, 40070, u"UAC &Virtualization"},
        {0x00, 40131, u"&Create Dump File"},
        {0x00, 0, u""},
        {0x10, 0, u"Set &Priority"},
        {0x00, 40029, u"&Realtime"},
        {0x00, 40031, u"&High"},
        {0x00, 40030, u"&Above Normal"},
        {0x00, 40032, u"&Normal"},
        {0x00, 40033, u"&Below Normal"},
        {0x80, 40034, u"&Low"},
        {0x00, 40055, u"Set &Affinity..."},
        {0x00, 0, u""},
        {0x00, 40066, u"P&roperties"},
        {0x80, 3507, u"Go to &Service(s)"},
    }},
    {117, {
        {0x90, 0, u"Apple"},
        {0x00, 40044, u"&Switch To"},
        {0x00, 40045, u"&Bring To Front"},
        {0x00, 0, u""},
        {0x00, 40039, u"&Minimize"},
        {0x00, 40040, u"Ma&ximize"},
        {0x00, 40041, u"&Cascade"},
        {0x00, 40042, u"Tile &Horizontally"},
        {0x00, 30043, u"Tile &Vertically"},
        {0x00, 0, u""},
        {0x00, 40046, u"&End Task"},
        {0x00, 40131, u"Create &Dump File"},
        {0x80, 40047, u"&Go To Process"},
    }},
    {119, {
        {0x90, 0, u"Peach"},
        {0x80, 40001, u"New Task (&Run...)"},
    }},
    {120, {
        {0x10, 0, u"&File"},
        {0x00, 40001, u"&New Task (Run...)"},
        {0x00, 0, u""},
        {0x80, 40002, u"E&xit Task Manager"},
        {0x10, 0, u"&Options"},
        {0x00, 40006, u"&Always On Top"},
        {0x08, 40007, u"&Minimize On Use"},
        {0x88, 40065, u"&Hide When Minimized"},
        {0x10, 0, u"&View"},
        {0x00, 40053, u"&Refresh Now\tF5"},
        {0x10, 0, u"&Update Speed"},
        {0x00, 40022, u"&High"},
        {0x00, 40023, u"&Normal"},
        {0x00, 40024, u"&Low"},
        {0x80, 40025, u"&Paused"},
        {0x00, 0, u""},
        {0x10, 0, u"&CPU History"},
        {0x00, 60000, u"&One Graph, All CPUs"},
        {0x00, 60001, u"One Graph &Per CPU"},
        {0x80, 60002, u"One Graph Per &NUMA Node"},
        {0x80, 40056, u"&Show Kernel Times"},
        {0x90, 0, u"&Help"},
        {0x00, 40049, u"Task Manager &Help Topics\tF1"},
        {0x00, 0, u""},
        {0x80, 40021, u"&About Task Manager"},
    }},
    {121, {
        {0x10, 0, u"&File"},
        {0x00, 40001, u"&New Task (Run...)"},
        {0x00, 0, u""},
        {0x80, 40002, u"E&xit Task Manager"},
        {0x10, 0, u"&Options"},
        {0x00, 40006, u"&Always On Top"},
        {0x08, 40007, u"&Minimize On Use"},
        {0x08, 40065, u"&Hide When Minimized"},
        {0x88, 40098, u"&Show 16-bit tasks"},
        {0x10, 0, u"&View"},
        {0x00, 40053, u"&Refresh Now\tF5"},
        {0x10, 0, u"&Update Speed"},
        {0x00, 40022, u"&High"},
        {0x00, 40023, u"&Normal"},
        {0x00, 40024, u"&Low"},
        {0x80, 40025, u"&Paused"},
        {0x00, 0, u""},
        {0x80, 40052, u"&Select Columns..."},
        {0x90, 0, u"&Help"},
        {0x00, 40049, u"Task Manager &Help Topics\tF1"},
        {0x00, 0, u""},
        {0x80, 40021, u"&About Task Manager"},
    }},
    {128, {
        {0x90, 0, u"Pear"},
        {0x00, 40064, u"&Restore"},
        {0x00, 40002, u"&Close"},
        {0x00, 0, u""},
        {0x80, 40006, u"&Always on Top"},
    }},
    {2400, {
        {0x10, 0, u"&File"},
        {0x00, 40001, u"&New Task (Run...)"},
        {0x00, 0, u""},
        {0x80, 40002, u"E&xit Task Manager"},
        {0x10, 0, u"&Options"},
        {0x00, 40006, u"&Always On Top"},
        {0x08, 40007, u"&Minimize On Use"},
        {0x08, 40065, u"&Hide When Minimized"},
        {0x00, 0, u""},
        {0x08, 2410, u"&Tab Always Active"},
        {0x08, 2405, u"Show &Cumulative Data"},
        {0x08, 2407, u"A&uto Scale"},
        {0x00, 2406, u"&Reset"},
        {0x88, 2408, u"&Show Scale"},
        {0x10, 0, u"&View"},
        {0x00, 40053, u"&Refresh Now\tF5"},
        {0x10, 0, u"&Update Speed"},
        {0x00, 40022, u"&High"},
        {0x00, 40023, u"&Normal"},
        {0x00, 40024, u"&Low"},
        {0x80, 40025, u"&Paused"},
        {0x00, 0, u""},
        {0x10, 0, u"&Network Adapter History"},
        {0x00, 2401, u"Bytes &Sent\t(Red)"},
        {0x00, 2402, u"Bytes &Received\t(Yellow)"},
        {0x80, 2403, u"Bytes &Total\t(Green)"},
        {0x00, 0, u""},
        {0x80, 2404, u"&Select Columns..."},
        {0x90, 0, u"&Help"},
        {0x00, 40049, u"Task Manager &Help Topics\tF1"},
        {0x00, 0, u""},
        {0x80, 40021, u"&About Task Manager"},
    }},
    {3200, {
        {0x10, 0, u"&File"},
        {0x00, 40001, u"&New Task (Run...)"},
        {0x00, 0, u""},
        {0x80, 40002, u"E&xit Task Manager"},
        {0x10, 0, u"&Options"},
        {0x00, 40006, u"&Always On Top"},
        {0x08, 40007, u"&Minimize On Use"},
        {0x08, 40065, u"&Hide When Minimized"},
        {0x00, 0, u""},
        {0x80, 3220, u"&Show Full Account Name"},
        {0x10, 0, u"&View"},
        {0x00, 40053, u"&Refresh Now\tF5"},
        {0x10, 0, u"&Update Speed"},
        {0x00, 40022, u"&High"},
        {0x00, 40023, u"&Normal"},
        {0x00, 40024, u"&Low"},
        {0x80, 40025, u"&Paused"},
        {0x00, 0, u""},
        {0x80, 40109, u"&Select Columns..."},
        {0x90, 0, u"&Help"},
        {0x00, 40049, u"Task Manager &Help Topics\tF1"},
        {0x00, 0, u""},
        {0x80, 40021, u"&About Task Manager"},
    }},
    {3201, {
        {0x90, 0, u"Hydra"},
        {0x00, 3210, u"&Send Message..."},
        {0x00, 0, u""},
        {0x00, 3211, u"&Connect"},
        {0x00, 3212, u"&Disconnect"},
        {0x00, 3215, u"&Log Off"},
        {0x80, 3213, u"&Remote Control"},
    }},
    {3501, {
        {0x90, 0, u"Banana"},
        {0x00, 3509, u"&Start Service"},
        {0x00, 3510, u"S&top Service"},
        {0x00, 0, u""},
        {0x80, 3511, u"Go to &Process"},
    }},
    {3502, {
        {0x10, 0, u"&File"},
        {0x00, 40001, u"&New Task (Run...)"},
        {0x00, 0, u""},
        {0x80, 40002, u"E&xit Task Manager"},
        {0x10, 0, u"&Options"},
        {0x00, 40006, u"&Always On Top"},
        {0x08, 40007, u"&Minimize On Use"},
        {0x88, 40065, u"&Hide When Minimized"},
        {0x10, 0, u"&View"},
        {0x80, 3508, u"&Refresh Now\tF5"},
        {0x90, 0, u"&Help"},
        {0x00, 40049, u"Task Manager &Help Topics\tF1"},
        {0x00, 0, u""},
        {0x80, 40021, u"&About Task Manager"},
    }},
};

struct Name { uint16_t ordinal; const char16_t* text; };
struct Control { uint32_t help, exStyle, style; int16_t x, y, cx, cy; uint32_t id; Name cls, title; };
struct DialogRes {
    uint16_t id; uint32_t help, exStyle, style; int16_t x, y, cx, cy; Name menu, cls, title;
    uint16_t pointSize, weight; uint8_t italic, charset; const char16_t* font;
    std::vector<Control> controls;
};
static const DialogRes kDialogs[] = {
    {105, 0, 0x0, 0x82c4004c, 0, 0, 264, 247, {106, nullptr}, {0, u""}, {0, u""},
     8, 0, 0, 0, u"MS Shell Dlg", {
        {0, 0x0, 0x50010000, 3, 3, 91, 116, 0x3e8, {0, u"SysTabControl32"}, {0, u"Tab1"}},
    }},
    {108, 0, 0x0, 0x40c00448, 0, 0, 438, 303, {0, u""}, {0, u""}, {0, u"Performance"},
     8, 0, 0, 0, u"MS Shell Dlg", {
        {0, 0x200, 0x5800000b, 14, 17, 48, 44, 0x3ec, {128, nullptr}, {0, u"CPU Usage Display"}},
        {0, 0x200, 0x5800000b, 14, 77, 48, 44, 0x3ed, {128, nullptr}, {0, u"Memory Usage Display"}},
        {0, 0x200, 0x5800000b, 82, 77, 48, 44, 0x3ee, {128, nullptr}, {0, u"Memory Usage History"}},
        {0, 0x0, 0x50020000, 136, 139, 32, 8, 0x409, {130, nullptr}, {0, u"Handles"}},
        {0, 0x0, 0x50000882, 182, 139, 57, 8, 0x40a, {129, nullptr}, {0, u""}},
        {0, 0x0, 0x50020000, 136, 148, 32, 8, 0x40b, {130, nullptr}, {0, u"Threads"}},
        {0, 0x0, 0x50000882, 182, 148, 57, 8, 0x40c, {129, nullptr}, {0, u""}},
        {0, 0x0, 0x50020000, 136, 157, 68, 8, 0x40d, {130, nullptr}, {0, u"Processes"}},
        {0, 0x0, 0x50000882, 182, 157, 57, 8, 0x40e, {129, nullptr}, {0, u""}},
        {0, 0x0, 0x50020000, 136, 166, 68, 8, 0x7fc, {130, nullptr}, {0, u"Up Time"}},
        {0, 0x0, 0x50000882, 182, 166, 57, 8, 0x7fe, {129, nullptr}, {0, u""}},
        {0, 0x0, 0x50020000, 136, 175, 56, 8, 0x7fb, {130, nullptr}, {0, u"Commit (MB)"}},
        {0, 0x0, 0x50000882, 192, 175, 47, 8, 0x7fd, {129, nullptr}, {0, u""}},
        {0, 0x0, 0x50020000, 14, 139, 32, 8, 0x3fd, {130, nullptr}, {0, u"Total"}},
        {0, 0x0, 0x50000882, 59, 139, 57, 8, 0x3f4, {129, nullptr}, {0, u""}},
        {0, 0x0, 0x50020000, 14, 148, 32, 8, 0x3fe, {130, nullptr}, {0, u"Cached"}},
        {0, 0x0, 0x50000882, 59, 148, 57, 8, 0x3f5, {129, nullptr}, {0, u""}},
        {0, 0x0, 0x50020000, 14, 157, 54, 8, 0x43e, {130, nullptr}, {0, u"Available"}},
        {0, 0x0, 0x50000882, 59, 157, 57, 8, 0x43d, {129, nullptr}, {0, u""}},
        {0, 0x0, 0x50020000, 14, 166, 54, 8, 0x3ff, {130, nullptr}, {0, u"Free"}},
        {0, 0x0, 0x50000882, 59, 166, 57, 8, 0x3f7, {129, nullptr}, {0, u""}},
        {0, 0x0, 0x50020000, 14, 192, 60, 8, 0x407, {130, nullptr}, {0, u"Paged"}},
        {0, 0x0, 0x50000882, 74, 192, 42, 8, 0x402, {129, nullptr}, {0, u""}},
        {0, 0x0, 0x50020000, 14, 201, 60, 8, 0x40f, {130, nullptr}, {0, u"Nonpaged"}},
        {0, 0x0, 0x50000882, 74, 201, 42, 8, 0x410, {129, nullptr}, {0, u""}},
        {0, 0x4, 0x50000007, 8, 5, 60, 60, 0x43f, {0, u"DavesFrameClass"}, {0, u"CPU Usage"}},
        {0, 0x4, 0x50000007, 8, 67, 60, 60, 0x428, {0, u"DavesFrameClass"}, {0, u"Memory"}},
        {0, 0x4, 0x50000007, 78, 67, 60, 60, 0x3ea, {0, u"DavesFrameClass"}, {0, u"Physical Memory Usage History"}},
        {0, 0x4, 0x50000007, 130, 129, 114, 59, 0x408, {0, u"DavesFrameClass"}, {0, u"System"}},
        {0, 0x200, 0x5800000b, 82, 15, 6, 44, 0x1388, {128, nullptr}, {0, u"CPU Usage History"}},
        {0, 0x4, 0x50000007, 78, 5, 8, 60, 0x3e9, {0, u"DavesFrameClass"}, {0, u"CPU Usage History"}},
        {0, 0x4, 0x50000007, 8, 129, 113, 48, 0x3fc, {0, u"DavesFrameClass"}, {0, u"Physical Memory (MB)"}},
        {0, 0x4, 0x50000007, 8, 182, 113, 30, 0x405, {0, u"DavesFrameClass"}, {0, u"Kernel Memory (MB)"}},
        {0, 0x0, 0x50010000, 130, 197, 114, 14, 0xdb2, {128, nullptr}, {0, u"&Resource Monitor..."}},
    }},
    {109, 0, 0x0, 0x40c00448, 0, 0, 438, 303, {0, u""}, {0, u""}, {0, u"Networking"},
     8, 0, 0, 0, u"MS Shell Dlg", {
        {0, 0x0, 0x50810005, 9, 9, 376, 131, 0xa28, {0, u"SysListView32"}, {0, u"Totals"}},
        {0, 0x0, 0x50020001, 14, 139, 32, 8, 0xa2b, {130, nullptr}, {0, u"No Active Network Adapters Found."}},
        {0, 0x0, 0x50010001, 290, 5, 10, 136, 0xa2e, {132, nullptr}, {0, u""}},
    }},
    {110, 0, 0x0, 0x42c0044c, 0, 0, 393, 197, {0, u""}, {0, u""}, {0, u"Processes"},
     8, 0, 0, 0, u"MS Shell Dlg", {
        {0, 0x0, 0x50810005, 9, 9, 376, 131, 0x3f1, {0, u"SysListView32"}, {0, u"Processes"}},
        {0, 0x0, 0x50010000, 10, 144, 120, 14, 0x7f8, {128, nullptr}, {0, u"&Show processes from all users"}},
        {0, 0x0, 0x50010003, 10, 144, 120, 10, 0x3f0, {128, nullptr}, {0, u"&Show processes from all users"}},
        {0, 0x0, 0x50010000, 320, 144, 66, 14, 0x3f2, {128, nullptr}, {0, u"&End Process"}},
    }},
    {112, 0, 0x0, 0x42c0044c, 0, 0, 393, 177, {0, u""}, {0, u""}, {0, u"Applications"},
     8, 0, 0, 0, u"MS Shell Dlg", {
        {0, 0x0, 0x50810009, 9, 9, 378, 139, 0x41d, {0, u"SysListView32"}, {0, u"Tasks"}},
        {0, 0x0, 0x50010000, 224, 152, 53, 14, 0x41a, {128, nullptr}, {0, u"&End Task"}},
        {0, 0x0, 0x50010001, 280, 152, 53, 14, 0x418, {128, nullptr}, {0, u"&Switch To"}},
        {0, 0x0, 0x50010000, 336, 152, 53, 14, 0x9c41, {128, nullptr}, {0, u"&New Task..."}},
    }},
    {121, 0, 0x0, 0x80c800c8, 0, 0, 252, 218, {0, u""}, {0, u""}, {0, u"Select Process Page Columns"},
     8, 0, 0, 0, u"MS Shell Dlg", {
        {0, 0x0, 0x50010001, 140, 197, 50, 14, 0x1, {128, nullptr}, {0, u"OK"}},
        {0, 0x0, 0x50010000, 195, 197, 50, 14, 0x2, {128, nullptr}, {0, u"Cancel"}},
        {0, 0x0, 0x50020000, 7, 7, 238, 19, 0xffffffff, {130, nullptr}, {0, u"Select the columns that will appear on the Process page of Task Manager."}},
        {0, 0x0, 0x5081c08d, 7, 28, 238, 160, 0xf5, {0, u"SysListView32"}, {0, u"Columns"}},
    }},
    {124, 0, 0x0, 0x80c800c8, 0, 0, 202, 178, {0, u""}, {0, u""}, {0, u"Processor Affinity"},
     8, 0, 0, 0, u"MS Shell Dlg", {
        {0, 0x0, 0x50020000, 7, 4, 188, 19, 0x43c, {130, nullptr}, {0, u"Which processors are allowed to run \"%s\"?"}},
        {0, 0x0, 0x5081c08d, 7, 28, 188, 120, 0x43b, {0, u"SysListView32"}, {0, u"Processors"}},
        {0, 0x0, 0x50010001, 90, 157, 50, 14, 0x1, {128, nullptr}, {0, u"OK"}},
        {0, 0x0, 0x50010000, 145, 157, 50, 14, 0x2, {128, nullptr}, {0, u"Cancel"}},
    }},
    {129, 0, 0x0, 0x80c800c8, 0, 0, 252, 218, {0, u""}, {0, u""}, {0, u"Select User Page Columns"},
     8, 0, 0, 0, u"MS Shell Dlg", {
        {0, 0x0, 0x50010001, 140, 197, 50, 14, 0x1, {128, nullptr}, {0, u"OK"}},
        {0, 0x0, 0x50010000, 195, 197, 50, 14, 0x2, {128, nullptr}, {0, u"Cancel"}},
        {0, 0x0, 0x50020000, 7, 4, 238, 19, 0xffffffff, {130, nullptr}, {0, u"Select the columns that will appear on the Users page of Task Manager."}},
        {0, 0x0, 0x58010003, 7, 26, 87, 10, 0x434, {128, nullptr}, {0, u"User Name"}},
        {0, 0x0, 0x50010003, 7, 38, 87, 10, 0x435, {128, nullptr}, {0, u"&ID"}},
        {0, 0x0, 0x50010003, 7, 50, 87, 10, 0x436, {128, nullptr}, {0, u"&Status"}},
        {0, 0x0, 0x50010003, 7, 62, 87, 10, 0x439, {128, nullptr}, {0, u"&Client Name"}},
        {0, 0x0, 0x50010003, 7, 74, 87, 10, 0x437, {128, nullptr}, {0, u"S&ession"}},
    }},
    {139, 0, 0x0, 0x80c800c8, 0, 0, 202, 178, {0, u""}, {0, u""}, {0, u"Processor Affinity"},
     8, 0, 0, 0, u"MS Shell Dlg", {
        {0, 0x0, 0x50020000, 7, 4, 188, 19, 0x43c, {130, nullptr}, {0, u"Which processors are allowed to run \"%s\"?"}},
        {0, 0x0, 0x50020000, 7, 19, 188, 19, 0xffffffff, {130, nullptr}, {0, u"Processor Group:"}},
        {0, 0x0, 0x50210003, 7, 30, 80, 46, 0x1bd, {133, nullptr}, {0, u""}},
        {0, 0x0, 0x5081c08d, 7, 49, 188, 99, 0x43b, {0, u"SysListView32"}, {0, u"Processors"}},
        {0, 0x0, 0x50010001, 90, 157, 50, 14, 0x1, {128, nullptr}, {0, u"OK"}},
        {0, 0x0, 0x50010000, 145, 157, 50, 14, 0x2, {128, nullptr}, {0, u"Cancel"}},
    }},
    {240, 0, 0x0, 0x90c800c0, 50, 50, 221, 108, {0, u""}, {0, u""}, {0, u"Remote Control"},
     8, 0, 0, 0, u"MS Shell Dlg", {
        {0, 0x0, 0x50020007, 7, 7, 207, 69, 0xffffffff, {128, nullptr}, {0, u"Hot key"}},
        {0, 0x0, 0x50020000, 16, 20, 135, 24, 0x18d, {130, nullptr}, {0, u"&To end a remote control session, press this key, plus the keys selected below:"}},
        {0, 0x0, 0x50020000, 16, 20, 135, 32, 0x18c, {130, nullptr}, {0, u"&To end a remote control session, press this key on the numeric keypad, plus the keys selected below:"}},
        {0, 0x0, 0x50210003, 157, 19, 48, 46, 0xf1, {133, nullptr}, {0, u""}},
        {0, 0x0, 0x50030003, 17, 58, 26, 10, 0xf2, {128, nullptr}, {0, u"&Shift"}},
        {0, 0x0, 0x50010003, 65, 58, 30, 10, 0xf3, {128, nullptr}, {0, u"&Ctrl"}},
        {0, 0x0, 0x50010003, 114, 58, 26, 10, 0xf4, {128, nullptr}, {0, u"&Alt"}},
        {0, 0x0, 0x50030001, 110, 86, 50, 14, 0x1, {128, nullptr}, {0, u"OK"}},
        {0, 0x0, 0x50010000, 164, 86, 50, 14, 0x2, {128, nullptr}, {0, u"Cancel"}},
    }},
    {250, 0, 0x0, 0x90c800c0, 50, 50, 214, 116, {0, u""}, {0, u""}, {0, u"Send Message"},
     8, 0, 0, 0, u"MS Shell Dlg", {
        {0, 0x0, 0x50020000, 7, 7, 200, 8, 0xffffffff, {130, nullptr}, {0, u"&Message title:"}},
        {0, 0x0, 0x50810044, 7, 17, 200, 25, 0xfb, {129, nullptr}, {0, u""}},
        {0, 0x0, 0x50020000, 7, 50, 200, 8, 0xffffffff, {130, nullptr}, {0, u"Me&ssage:"}},
        {0, 0x0, 0x50810044, 7, 60, 200, 25, 0xfc, {129, nullptr}, {0, u""}},
        {0, 0x0, 0x50030001, 103, 95, 50, 14, 0x1, {128, nullptr}, {0, u"OK"}},
        {0, 0x0, 0x50010000, 157, 95, 50, 14, 0x2, {128, nullptr}, {0, u"Cancel"}},
    }},
    {440, 0, 0x0, 0x90c800c0, 50, 50, 185, 68, {0, u""}, {0, u""}, {0, u"Connect Password Required"},
     8, 0, 0, 0, u"MS Shell Dlg", {
        {0, 0x0, 0x50020001, 5, 10, 175, 8, 0x1b9, {130, nullptr}, {0, u"Enter the selected User's password:"}},
        {0, 0x0, 0x508100a0, 58, 25, 68, 12, 0x1ba, {129, nullptr}, {0, u""}},
        {0, 0x0, 0x50030001, 30, 50, 50, 14, 0x1, {128, nullptr}, {0, u"OK"}},
        {0, 0x0, 0x50010000, 101, 50, 50, 14, 0x2, {128, nullptr}, {0, u"Cancel"}},
    }},
    {443, 0, 0x0, 0x90c800c0, 50, 50, 214, 50, {0, u""}, {0, u""}, {0, u"Dumping Process"},
     8, 0, 0, 0, u"MS Shell Dlg", {
        {0, 0x0, 0x50020000, 7, 7, 200, 8, 0xffffffff, {130, nullptr}, {0, u"Please wait while the process is written to the file..."}},
        {0, 0x0, 0x50010000, 157, 25, 50, 14, 0x2, {128, nullptr}, {0, u"Cancel"}},
    }},
    {444, 0, 0x0, 0x90c800c0, 50, 50, 214, 80, {0, u""}, {0, u""}, {0, u"Dumping Process"},
     8, 0, 0, 0, u"MS Shell Dlg", {
        {0, 0x0, 0x50020000, 7, 7, 200, 25, 0xffffffff, {130, nullptr}, {0, u"The file has been successfully created.\n\nThe file is located at:"}},
        {0, 0x0, 0x50010000, 157, 60, 50, 15, 0x1, {128, nullptr}, {0, u"OK"}},
        {0, 0x0, 0x50010844, 7, 34, 200, 25, 0xc3ce, {129, nullptr}, {0, u""}},
    }},
    {2409, 0, 0x0, 0x80c800c8, 0, 0, 252, 218, {0, u""}, {0, u""}, {0, u"Select Networking Page Columns"},
     8, 0, 0, 0, u"MS Shell Dlg", {
        {0, 0x0, 0x50010001, 140, 197, 50, 14, 0x1, {128, nullptr}, {0, u"OK"}},
        {0, 0x0, 0x50010000, 195, 197, 50, 14, 0x2, {128, nullptr}, {0, u"Cancel"}},
        {0, 0x0, 0x50020000, 7, 4, 238, 19, 0xffffffff, {130, nullptr}, {0, u"Select the columns that will appear on the Networking page of Task Manager."}},
        {0, 0x0, 0x5081c08d, 7, 28, 238, 160, 0xf5, {0, u"SysListView32"}, {0, u"Columns"}},
    }},
    {3000, 0, 0x0, 0x42c0044c, 0, 0, 393, 197, {0, u""}, {0, u""}, {0, u"Users"},
     8, 0, 0, 0, u"MS Shell Dlg", {
        {0, 0x0, 0x50810001, 9, 9, 376, 131, 0xbba, {0, u"SysListView32"}, {0, u"Users"}},
        {0, 0x0, 0x50010000, 203, 144, 55, 14, 0xc8c, {128, nullptr}, {0, u"&Disconnect"}},
        {0, 0x0, 0x50010000, 263, 144, 52, 14, 0xc8f, {128, nullptr}, {0, u"&Logoff"}},
        {0, 0x0, 0x50010001, 320, 144, 66, 14, 0xc8a, {128, nullptr}, {0, u"&Send Message..."}},
    }},
    {3500, 0, 0x0, 0x42c0044c, 0, 0, 393, 197, {0, u""}, {0, u""}, {0, u"Services"},
     8, 0, 0, 0, u"MS Shell Dlg", {
        {0, 0x0, 0x50810009, 9, 9, 376, 131, 0xdb0, {0, u"SysListView32"}, {0, u""}},
        {0, 0x0, 0x50020000, 9, 9, 376, 8, 0x43a, {130, nullptr}, {0, u"Loading..."}},
        {0, 0x0, 0x50010000, 320, 144, 66, 14, 0xdaf, {128, nullptr}, {0, u"&Services..."}},
    }},
};

static const uint16_t kAcceleratorId = 120;
static const uint16_t kAccelerators[] = {
    0x0003, 0x002e, 0x041a, 0x0000, 0x0007, 0x001b, 0x9c7f, 0x0000, 0x0003, 0x0070, 0x9c71, 0x0000, 0x0003, 0x0074, 0x9c75, 0x0000, 0x0003, 0x000d, 0x0418, 0x0000, 0x0007, 0x000d, 0x0419, 0x0000, 0x000b, 0x0009, 0x9ca4, 0x0000, 0x000f, 0x0009, 0x9ca5, 0x0000, 0x000b, 0x0021, 0x9ca5, 0x0000, 0x008b, 0x0022, 0x9ca4, 0x0000};

static void PutName(Bytes& o, const Name& n) {
    if (n.text) { PutStr(o, n.text); return; }
    Put(o, 0xFFFF, 2);
    Put(o, n.ordinal, 2);
}

static Bytes MakeMenu(const MenuRes& m, int lang) {
    Bytes o;
    Put(o, 0, 4);
    for (const auto& i : m.items) {
        Put(o, i.flags, 2);
        if (!(i.flags & 0x10)) Put(o, i.id, 2);  // popups have no ID
        PutStr(o, Tr(i.text, lang));
    }
    return o;
}

static Bytes MakeDialog(const DialogRes& d, int lang) {
    std::u16string held;  // local: several threads may build at the same time
    auto name = [lang, &held](const Name& n) {
        Name r = n;
        if (n.text) { held = Tr(n.text, lang); r.text = held.c_str(); }
        return r;
    };
    Bytes o;
    Put(o, 1, 2); Put(o, 0xFFFF, 2);
    Put(o, d.help, 4); Put(o, d.exStyle, 4); Put(o, d.style, 4);
    Put(o, static_cast<uint32_t>(d.controls.size()), 2);
    for (int16_t v : {d.x, d.y, d.cx, d.cy}) Put(o, static_cast<uint16_t>(v), 2);
    PutName(o, d.menu); PutName(o, d.cls); PutName(o, name(d.title));
    if (d.style & 0x40) {  // DS_SETFONT
        Put(o, d.pointSize, 2); Put(o, d.weight, 2); Put(o, d.italic, 1); Put(o, d.charset, 1);
        PutStr(o, d.font);
    }
    for (const auto& c : d.controls) {
        Align(o, 4);
        Put(o, c.help, 4); Put(o, c.exStyle, 4); Put(o, c.style, 4);
        for (int16_t v : {c.x, c.y, c.cx, c.cy}) Put(o, static_cast<uint16_t>(v), 2);
        Put(o, c.id, 4);
        PutName(o, c.cls); PutName(o, name(c.title));
        Put(o, 0, 2);
    }
    return o;
}

static void Wr16(Bytes& b, size_t p, uint16_t v) { memcpy(&b[p], &v, 2); }
static void Wr32(Bytes& b, size_t p, uint32_t v) { memcpy(&b[p], &v, 4); }

// MUI configuration resource. The two checksums are taken from the executable,
// which is what pairs the generated file with it.
static bool MakeConfig(const Bytes& exe, const char16_t* lang, Bytes& o) {
    size_t found = 0;
    for (size_t p = 0; p + 264 <= exe.size() && !found; p += 8) {
        uint32_t h[5];
        memcpy(h, &exe[p], sizeof(h));
        if (h[0] == 0xFECDFECD && h[2] == 0x10000 && h[4] == 0x11) found = p;
    }
    if (!found) return false;
    o.assign(0xC0, 0);
    Wr32(o, 0, 0xFECDFECD);
    Wr32(o, 4, 0xC0);
    Wr32(o, 8, 0x10000);
    Wr32(o, 16, 0x12);  // language-specific file
    memcpy(&o[0x1C], &exe[found + 0x1C], 32);
    Wr32(o, 0x54, 0x88); Wr32(o, 0x58, 0x0E);  // named types: "MUI"
    Wr32(o, 0x5C, 0x98); Wr32(o, 0x60, 0x10);  // numeric types: 4, 5, 6, 9
    Wr32(o, 0x74, 0xB0); Wr32(o, 0x78, 0x0C);  // language
    memcpy(&o[0x88], u"MUI", 8);
    const uint32_t types[] = {4, 5, 6, 9};
    memcpy(&o[0x98], types, sizeof(types));
    memcpy(&o[0xB0], lang, 12);
    return true;
}

// Writes a resource-only DLL. type 0 stands for the named type "MUI" and has to
// come first; the other entries must be sorted by type and ID.
struct Resource { uint16_t type, id; Bytes data; };

static Bytes MakeDll(const std::vector<Resource>& res, uint16_t langId) {
    std::vector<std::pair<uint16_t, std::vector<size_t>>> types;
    for (size_t i = 0; i < res.size(); i++) {
        if (types.empty() || types.back().first != res[i].type) types.push_back({res[i].type, {}});
        types.back().second.push_back(i);
    }
    const size_t rootSize = 16 + 8 * types.size();
    size_t typeDirs = 0;
    for (auto& t : types) typeDirs += 16 + 8 * t.second.size();
    const size_t langStart = rootSize + typeDirs;
    const size_t entryStart = langStart + 24 * res.size();
    const size_t nameStart = entryStart + 16 * res.size();

    Bytes s(nameStart, 0);
    Put(s, 3, 2);
    for (char16_t c : {u'M', u'U', u'I'}) Put(s, c, 2);

    bool named = !types.empty() && types[0].first == 0;
    Wr16(s, 12, named ? 1 : 0);
    Wr16(s, 14, static_cast<uint16_t>(types.size() - (named ? 1 : 0)));
    size_t dir = rootSize;
    for (size_t t = 0; t < types.size(); t++) {
        Wr32(s, 16 + 8 * t, types[t].first ? types[t].first : 0x80000000u | static_cast<uint32_t>(nameStart));
        Wr32(s, 20 + 8 * t, 0x80000000u | static_cast<uint32_t>(dir));
        Wr16(s, dir + 14, static_cast<uint16_t>(types[t].second.size()));
        for (size_t k = 0; k < types[t].second.size(); k++) {
            size_t i = types[t].second[k], lang = langStart + 24 * i;
            Wr32(s, dir + 16 + 8 * k, res[i].id);
            Wr32(s, dir + 20 + 8 * k, 0x80000000u | static_cast<uint32_t>(lang));
            Wr16(s, lang + 14, 1);
            Wr32(s, lang + 16, langId);
            Wr32(s, lang + 20, static_cast<uint32_t>(entryStart + 16 * i));
        }
        dir += 16 + 8 * types[t].second.size();
    }
    const uint32_t va = 0x1000;
    for (size_t i = 0; i < res.size(); i++) {
        Align(s, 8);
        Wr32(s, entryStart + 16 * i, va + static_cast<uint32_t>(s.size()));
        Wr32(s, entryStart + 16 * i + 4, static_cast<uint32_t>(res[i].data.size()));
        s.insert(s.end(), res[i].data.begin(), res[i].data.end());
    }
    uint32_t virtualSize = static_cast<uint32_t>(s.size());
    Align(s, 0x200);

    Bytes o(0x200, 0);
    const size_t pe = 0x40, opt = pe + 24, sec = opt + 0xE0;
    o[0] = 'M'; o[1] = 'Z';
    Wr32(o, 0x3C, pe);
    Wr32(o, pe, 0x4550);
    Wr16(o, pe + 4, 0x14C);
    Wr16(o, pe + 6, 1);
    Wr16(o, pe + 20, 0xE0);
    Wr16(o, pe + 22, 0x2102);
    Wr16(o, opt, 0x10B);
    Wr32(o, opt + 8, static_cast<uint32_t>(s.size()));
    Wr32(o, opt + 28, 0x10000000);
    Wr32(o, opt + 32, 0x1000);
    Wr32(o, opt + 36, 0x200);
    Wr16(o, opt + 40, 6);
    Wr16(o, opt + 48, 6);
    Wr32(o, opt + 56, va + ((virtualSize + 0xFFF) & ~0xFFFu));
    Wr32(o, opt + 60, 0x200);
    Wr16(o, opt + 68, 2);
    Wr16(o, opt + 70, 0x540);
    Wr32(o, opt + 92, 16);
    Wr32(o, opt + 112, va);
    Wr32(o, opt + 116, virtualSize);
    memcpy(&o[sec], ".rsrc", 5);
    Wr32(o, sec + 8, virtualSize);
    Wr32(o, sec + 12, va);
    Wr32(o, sec + 16, static_cast<uint32_t>(s.size()));
    Wr32(o, sec + 20, 0x200);
    Wr32(o, sec + 36, 0x40000040);
    o.insert(o.end(), s.begin(), s.end());
    return o;
}

// locale is a five character name such as "fr-CA".
static bool BuildMui(const Bytes& exe, int lang, const char16_t* locale, uint16_t langId,
                     Bytes& out) {
    std::vector<Resource> res;
    Bytes config;
    if (!MakeConfig(exe, locale, config)) return false;
    res.push_back({0, 1, config});
    for (const auto& m : kMenus) res.push_back({4, m.id, MakeMenu(m, lang)});
    for (const auto& d : kDialogs) res.push_back({5, d.id, MakeDialog(d, lang)});
    // String tables hold 16 strings each.
    std::map<uint16_t, std::vector<std::u16string>> blocks;
    for (const auto& s : kStrings) {
        auto& b = blocks[s.id / 16 + 1];
        b.resize(16);
        b[s.id % 16] = Tr(s.text, lang);
    }
    for (const auto& [id, strings] : blocks) {
        Bytes o;
        for (const auto& s : strings) {
            Put(o, static_cast<uint32_t>(s.size()), 2);
            for (char16_t c : s) Put(o, c, 2);
        }
        res.push_back({6, id, o});
    }
    Bytes acc;
    for (uint16_t v : kAccelerators) Put(acc, v, 2);
    res.push_back({9, kAcceleratorId, acc});
    out = MakeDll(res, langId);
    return true;
}
// ---- end of portable code ----

#define SYM L"https://msdl.microsoft.com/download/symbols/"
// The pinned bytes are PE32+ / Machine 0x8664 (AMD64); SizeOfImage 0x48000
// is not evidence of an x86 executable. Keep x86-64 architecture deliberately;
// SysWOW64 CMD/PowerShell interception is not claimed. The external download
// still requires maintainer acceptance; tests cannot grant that approval.
static const wchar_t* kExeUrl = SYM L"taskmgr.exe/2775284348000/taskmgr.exe";
static const char* kExeSha = "87f0ec6d295c69068bb1a226729438a7be1b21fc557b357181fb2820e9a3902f";

static std::wstring g_dir;
static std::atomic<bool> g_bypass{false};
static HANDLE g_downloadThread, g_hotkeyThread, g_stop;
static DWORD g_hotkeyThreadId;

// Security model: protected per-user SID child INSIDE Windhawk mod storage;
// never execute directly from its shared root. Existing objects are verified,
// never silently re-ACL'd. Windhawk owns the storage lifecycle/removal.
// Initialization only resolves identity/path; resource setup or a launch lazily
// creates the SID child. Built-in SYSTEM/LocalService/NetworkService are skipped.
// Older experimental LocalAppData caches are not executed, migrated or deleted
// automatically: do not recursively delete untrusted/reparse legacy paths.
// Microsoft references:
// https://learn.microsoft.com/windows/win32/api/fileapi/nf-fileapi-createfilew
// https://learn.microsoft.com/windows/win32/api/aclapi/nf-aclapi-getsecurityinfo
// https://learn.microsoft.com/windows/win32/secauthz/security-descriptor-string-format
// https://learn.microsoft.com/windows/win32/api/shlobj_core/nf-shlobj_core-shgetknownfolderpath
// Real-Windows regression evidence (runtime source unchanged by this comment):
// https://github.com/babamohammed2022/windhawk-ai-lab/actions/runs/48838394942
// Tested runtime source: 80c43167627bfe81ffbdd35bcaa72a9c99359005.
// Server 2022 20348.5870 and Server 2025 26100.33828, each normal + XP mode:
// - Actual private EXE path + PID-owned visible window: 3 launch probes passed.
// - Normal UI: 6 tab transitions + 3 open/close menu checks passed per OS.
// - XP UI: 5 tab transitions + 3 open/close menu checks passed per OS; Services
//   absent. This confirms XP hooks execute in the AMD64 classic process.
// - Storage fixture: 19 checks passed per job (35 combined with resource tests).
//   Existing unprotected directories, reparse points and hardlinked files were
//   refused. Pinned files could not be overwritten/deleted. A real second local
//   non-admin account could neither plant an adjacent DLL nor modify a private
//   file; the temporary test account was removed afterwards.
// - Resource fixture: 16 checks passed per job, using this source's actual
//   storage/PrepareExe/PreparedLaunchPin code in an independent fixture directory.
//   Tampered EXE, MUI and compatibility copy were rejected; original resources
//   and the exact compatibility transform were accepted. EXE/MUI writes were
//   blocked while launch pins were held. Fixture Windhawk service entry points
//   abort if called; this is not a simulated successful injection test.
// - All four mod compilations: zero reported warnings; no application crash/hang
//   events were reported during the sessions. Full artifacts include screenshots,
//   navigation.json, security-fixture.txt and resource-security-fixture.txt.
// Limits: not a security audit against a malicious same-user process/admin;
// does not assert UAC/cross-credential shell launches, localized UI in all ten
// languages, reboot/unload behavior, network-profile support or long-term stress.
// The simple caption matcher has separate 10-language fixture coverage.
// An earlier test setup could not create its second user; run 48838394942 uses
// NetUserAdd and its cross-user checks passed. Use this run's actual verdicts,
// not the old lab workflow's green status (assertion failures are now enforced).
struct PrivateHandle {
    HANDLE h = INVALID_HANDLE_VALUE;
    PrivateHandle() = default;
    explicit PrivateHandle(HANDLE value) : h(value) {}
    PrivateHandle(const PrivateHandle&) = delete;
    PrivateHandle& operator=(const PrivateHandle&) = delete;
    PrivateHandle(PrivateHandle&& other) noexcept : h(other.h) { other.h = INVALID_HANDLE_VALUE; }
    ~PrivateHandle() { if (h != INVALID_HANDLE_VALUE && h) CloseHandle(h); }
    explicit operator bool() const { return h && h != INVALID_HANDLE_VALUE; }
};
struct LocalDescriptor {
    PSECURITY_DESCRIPTOR p = nullptr;
    ~LocalDescriptor() { if (p) LocalFree(p); }
};
// Managed-storage regression evidence: runtime revision
// 85355183bf4745249cb13118b0c69acb8bdb31df, workflow run 48848919221.
// https://github.com/babamohammed2022/windhawk-ai-lab/actions/runs/48848919221
// Server 2022/2025, each normal + XP: all four jobs passed. Each job verified
// actual launches from <mod-storage>/<mod-id>/<user-SID>/taskmgr.exe, navigation
// and live layout. Storage fixture: 23/23 checks (including no SID directory
// after initialization, exact containment, rejection of an unprotected
// precreated SID root, lazy creation, reparse/hardlink rejection, pinning and
// a real second user's denied writes). Resource fixture: 16/16; Italian layout
// fixture: 27/27. Zero compiler warnings and no session crash/hang events.
// The standalone fixture emulates Wh_GetModStoragePath in an isolated temporary
// root; the actual mod launch probes use Windhawk's real managed-storage API.
// No full Windhawk uninstall, service-account process or UAC test is claimed.
// Disabling does not delete a shared cache while another host is using it;
// deletion belongs to Windhawk's managed mod-storage removal lifecycle.
static std::wstring g_storageRoot;
static Bytes g_userSid;
static std::wstring g_userSidText;
static LocalDescriptor g_privateSd;
static std::mutex g_directoryLock;
static std::map<std::wstring, PrivateHandle> g_directoryPins;

static bool PrivateObject(HANDLE handle, bool directory) {
    BY_HANDLE_FILE_INFORMATION info{};
    if (!GetFileInformationByHandle(handle, &info) ||
        (info.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) ||
        bool(info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != directory ||
        (!directory && info.nNumberOfLinks != 1)) return false;
    LocalDescriptor sd;
    PSID owner = nullptr;
    PACL acl = nullptr;
    if (GetSecurityInfo(handle, SE_FILE_OBJECT, OWNER_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION,
                        &owner, nullptr, &acl, nullptr, &sd.p) != ERROR_SUCCESS ||
        !owner || !EqualSid(owner, g_userSid.data()) || !acl || !IsValidAcl(acl)) return false;
    SECURITY_DESCRIPTOR_CONTROL control{};
    DWORD revision = 0;
    if (!GetSecurityDescriptorControl(sd.p, &control, &revision) ||
        !(control & SE_DACL_PROTECTED) || acl->AceCount != 3) return false;
    bool seen[3]{};
    for (DWORD i = 0; i < acl->AceCount; ++i) {
        void* raw = nullptr;
        if (!GetAce(acl, i, &raw)) return false;
        const auto* ace = static_cast<const ACCESS_ALLOWED_ACE*>(raw);
        const BYTE flags = directory ? OBJECT_INHERIT_ACE | CONTAINER_INHERIT_ACE : 0;
        if (ace->Header.AceType != ACCESS_ALLOWED_ACE_TYPE || ace->Header.AceFlags != flags ||
            ace->Mask != FILE_ALL_ACCESS) return false;
        PSID sid = const_cast<DWORD*>(&ace->SidStart);
        if (!IsValidSid(sid)) return false;
        int slot = EqualSid(sid, g_userSid.data()) ? 0 :
                   IsWellKnownSid(sid, WinLocalSystemSid) ? 1 :
                   IsWellKnownSid(sid, WinBuiltinAdministratorsSid) ? 2 : -1;
        if (slot < 0 || seen[slot]) return false;
        seen[slot] = true;
    }
    return seen[0] && seen[1] && seen[2];
}
static bool PinDirectory(const std::wstring& path, bool privateDirectory) {
    std::lock_guard<std::mutex> lock(g_directoryLock);
    if (g_directoryPins.count(path))
        return !privateDirectory || PrivateObject(g_directoryPins.at(path).h, true);
    PrivateHandle handle(CreateFileW(path.c_str(), FILE_READ_ATTRIBUTES | READ_CONTROL,
        FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING,
        FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT, nullptr));
    if (!handle) return false;
    BY_HANDLE_FILE_INFORMATION info{};
    if (!GetFileInformationByHandle(handle.h, &info) ||
        !(info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ||
        (info.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) ||
        (privateDirectory && !PrivateObject(handle.h, true))) return false;
    g_directoryPins.emplace(path, std::move(handle));
    return true;
}
static bool EnsurePrivateDirectory(const std::wstring& path) {
    // Pin the shared mod-storage parent before creating/opening its SID child.
    // Never trust its ACL as authorization to execute: the child and every
    // runtime file must independently pass PrivateObject's owner/DACL checks.
    if (g_storageRoot.empty() || (path == g_dir && !PinDirectory(g_storageRoot, false))) return false;
    SECURITY_ATTRIBUTES sa{sizeof(sa), g_privateSd.p, FALSE};
    if (!CreateDirectoryW(path.c_str(), &sa) && GetLastError() != ERROR_ALREADY_EXISTS) return false;
    return PinDirectory(path, true);
}
static bool InitializePrivateStorage() {
    PrivateHandle token;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token.h)) return false;
    DWORD size = 0;
    GetTokenInformation(token.h, TokenUser, nullptr, 0, &size);
    Bytes buffer(size);
    if (!size || !GetTokenInformation(token.h, TokenUser, buffer.data(), size, &size)) return false;
    PSID sid = reinterpret_cast<TOKEN_USER*>(buffer.data())->User.Sid;
    // No resource preparation or directories for built-in service identities.
    if (IsWellKnownSid(sid, WinLocalSystemSid) || IsWellKnownSid(sid, WinLocalServiceSid) ||
        IsWellKnownSid(sid, WinNetworkServiceSid)) return false;
    g_userSid.resize(GetLengthSid(sid));
    if (!CopySid(static_cast<DWORD>(g_userSid.size()), g_userSid.data(), sid)) return false;
    LPWSTR text = nullptr;
    if (!ConvertSidToStringSidW(sid, &text)) return false;
    try { g_userSidText = text; } catch (...) { LocalFree(text); throw; }
    LocalFree(text);
    std::wstring sddl = L"O:" + g_userSidText +
        L"D:P(A;OICI;FA;;;SY)(A;OICI;FA;;;BA)(A;OICI;FA;;;" + g_userSidText + L")";
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(sddl.c_str(), SDDL_REVISION_1,
                                                             &g_privateSd.p, nullptr)) return false;
    WCHAR storage[MAX_PATH]{};
    if (!Wh_GetModStoragePath(storage, ARRAYSIZE(storage))) return false;
    g_storageRoot = storage;
    while (g_storageRoot.size() > 3 && g_storageRoot.back() == L'\\') g_storageRoot.pop_back();
    if (g_storageRoot.empty() || g_storageRoot.size() + g_userSidText.size() + 40 >= MAX_PATH) return false;
    g_dir = g_storageRoot + L"\\" + g_userSidText;
    // Path/identity setup only: no SID-directory creation or ancestor pinning
    // in Wh_ModInit. Windhawk's API may create its own managed storage root.
    // The SID directory is created/verified lazily by setup or a launch.
    return true;
}
static bool ReadHandleBytes(HANDLE file, Bytes& out) {
    LARGE_INTEGER size{}, start{};
    if (!GetFileSizeEx(file, &size) || size.QuadPart <= 0 || size.QuadPart >= 4 * 1024 * 1024 ||
        !SetFilePointerEx(file, start, nullptr, FILE_BEGIN)) return false;
    out.resize(static_cast<size_t>(size.QuadPart));
    DWORD read = 0;
    return ReadFile(file, out.data(), static_cast<DWORD>(out.size()), &read, nullptr) && read == out.size();
}
static PrivateHandle OpenPinnedPrivateFile(const std::wstring& path) {
    PrivateHandle handle(CreateFileW(path.c_str(), GENERIC_READ | READ_CONTROL, FILE_SHARE_READ,
        nullptr, OPEN_EXISTING, FILE_FLAG_OPEN_REPARSE_POINT, nullptr));
    if (handle && PrivateObject(handle.h, false)) return handle;
    return PrivateHandle();
}

static bool ReadAll(const std::wstring& path, Bytes& out) {
    HANDLE f = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE,
                           nullptr, OPEN_EXISTING, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    try {
    DWORD size = GetFileSize(f, nullptr), read = 0;
    bool ok = size > 0 && size < 4 * 1024 * 1024;
    if (ok) {
        out.resize(size);
        ok = ReadFile(f, out.data(), size, &read, nullptr) && read == size;
    }
    CloseHandle(f);
    return ok;
    } catch (...) {
        CloseHandle(f);
        Wh_Log(L"[Taskmgr] File read/allocation exception; refusing resource");
        SetLastError(ERROR_NOT_ENOUGH_MEMORY);
        return false;
    }
}

static bool WriteAll(const std::wstring& path, const Bytes& data) {
    { // Identical validated files need no write (a running image may be pinned).
        PrivateHandle existing = OpenPinnedPrivateFile(path);
        Bytes old;
        if (existing && ReadHandleBytes(existing.h, old) && old == data) return true;
    }
    // Explicit protected ACL and user owner for files too. Never truncate an
    // existing object before verifying its security, link count and file type.
    std::wstring sddl = L"O:" + g_userSidText +
        L"D:P(A;;FA;;;SY)(A;;FA;;;BA)(A;;FA;;;" + g_userSidText + L")";
    LocalDescriptor sd;
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(sddl.c_str(), SDDL_REVISION_1,
                                                             &sd.p, nullptr)) return false;
    SECURITY_ATTRIBUTES sa{sizeof(sa), sd.p, FALSE};
    PrivateHandle file(CreateFileW(path.c_str(), GENERIC_READ | GENERIC_WRITE | READ_CONTROL,
        0, &sa, OPEN_ALWAYS, FILE_FLAG_OPEN_REPARSE_POINT, nullptr));
    if (!file || !PrivateObject(file.h, false)) return false;
    LARGE_INTEGER start{};
    if (!SetFilePointerEx(file.h, start, nullptr, FILE_BEGIN) || !SetEndOfFile(file.h)) return false;
    DWORD written = 0;
    return WriteFile(file.h, data.data(), static_cast<DWORD>(data.size()), &written, nullptr) &&
        written == data.size() && FlushFileBuffers(file.h);
}

static bool HashOk(const Bytes& d, const char* expected) {
    BCRYPT_ALG_HANDLE alg;
    if (BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, nullptr, 0)) return false;
    BYTE h[32];
    NTSTATUS st = BCryptHash(alg, nullptr, 0, (PUCHAR)d.data(), (ULONG)d.size(), h, 32);
    BCryptCloseAlgorithmProvider(alg, 0);
    if (st) return false;
    char hex[65];
    for (int i = 0; i < 32; i++) wsprintfA(hex + 2 * i, "%02x", h[i]);
    return strcmp(hex, expected) == 0;
}

// Detect the API conservatively. If the OS modules cannot be inspected, fail
// closed instead of assuming that the legacy fallback is required.
enum class TempPath2Support { Available, Missing, Unknown };

static FARPROC FindSystemExport(HMODULE kernelbase, HMODULE kernel32, const char* name) {
    FARPROC proc = kernelbase ? GetProcAddress(kernelbase, name) : nullptr;
    return proc ? proc : (kernel32 ? GetProcAddress(kernel32, name) : nullptr);
}

static TempPath2Support GetTempPath2Support() {
    HMODULE kernelbase = GetModuleHandleW(L"kernelbase.dll");
    HMODULE kernel32 = GetModuleHandleW(L"kernel32.dll");
    if (!kernelbase && !kernel32) return TempPath2Support::Unknown;

    if (FindSystemExport(kernelbase, kernel32, "GetTempPath2W"))
        return TempPath2Support::Available;

    // GetTempPathW is the only fallback used by this compatibility patch.
    if (!FindSystemExport(kernelbase, kernel32, "GetTempPathW"))
        return TempPath2Support::Unknown;

    return TempPath2Support::Missing;
}

// Replace a PE string only when it occurs exactly once. This avoids silently
// patching an unexpected executable layout or changing unrelated data.
static bool ReplaceUnique(Bytes& data, const char* from, const char* to) {
    const size_t fromSize = strlen(from) + 1;
    const size_t toSize = strlen(to) + 1;
    if (toSize > fromSize || fromSize > data.size()) return false;

    size_t match = std::string::npos;
    size_t count = 0;
    for (size_t pos = 0; pos + fromSize <= data.size(); ++pos) {
        if (memcmp(data.data() + pos, from, fromSize) == 0) {
            match = pos;
            if (++count > 1) return false;
            pos += fromSize - 1;
        }
    }
    if (count != 1) return false;

    memset(data.data() + match, 0, fromSize);
    memcpy(data.data() + match, to, toSize);
    return true;
}

static bool WriteMui(const std::wstring& dir, const Bytes& exe, int lang, const wchar_t* locale,
                     LANGID id) {
    std::wstring sub = dir + L"\\" + locale;
    if (!EnsurePrivateDirectory(sub)) {
        Wh_Log(L"[Taskmgr] MUI directory creation failed: %s error=%lu", sub.c_str(), GetLastError());
        return false;
    }
    Bytes mui;
    if (!BuildMui(exe, lang, reinterpret_cast<const char16_t*>(locale), id, mui)) {
        Wh_Log(L"[Taskmgr] MUI resource generation failed: %s", locale);
        return false;
    }
    if (!WriteAll(sub + L"\\taskmgr.exe.mui", mui)) {
        Wh_Log(L"[Taskmgr] MUI write failed: %s error=%lu", locale, GetLastError());
        return false;
    }
    return true;
}

static bool UserMuiLocale(LANGID& id, int& lang, WCHAR (&locale)[LOCALE_NAME_MAX_LENGTH]) {
    id = GetUserDefaultUILanguage();
    lang = -1;
    switch (PRIMARYLANGID(id)) {
        case LANG_ITALIAN: lang = 0; break;
        case LANG_SPANISH: lang = 1; break;
        case LANG_FRENCH: lang = 2; break;
        case LANG_PORTUGUESE: lang = 3; break;
        case LANG_GERMAN: lang = 4; break;
        case LANG_POLISH: lang = 5; break;
        case LANG_RUSSIAN: lang = 6; break;
        case LANG_UKRAINIAN: lang = 7; break;
        case LANG_CHINESE:
            // Simplified Chinese only; do not label it as Traditional Chinese.
            if (SUBLANGID(id) == SUBLANG_CHINESE_SIMPLIFIED ||
                SUBLANGID(id) == SUBLANG_CHINESE_SINGAPORE) lang = 8;
            break;
    }
    if (lang < 0 || !LCIDToLocaleName(MAKELCID(id, SORT_DEFAULT), locale, LOCALE_NAME_MAX_LENGTH, 0) ||
        wcslen(locale) != 5)
        return false;
    return true;
}

// Generates the language files next to the executable: English, plus the user's
// language if it is a supported one (any regional variant).
static bool WriteMuis(const std::wstring& dir, const Bytes& exe) {
    if (!WriteMui(dir, exe, -1, L"en-US", 0x0409)) return false;
    LANGID id = 0;
    int lang = -1;
    WCHAR locale[LOCALE_NAME_MAX_LENGTH]{};
    if (!UserMuiLocale(id, lang, locale)) return true;
    Wh_Log(L"[Taskmgr] Preparing UI locale=%s translation=%d", locale, lang);
    return WriteMui(dir, exe, lang, locale, id);
}

// Returns the path of a verified executable, or an empty string.
static std::wstring PrepareExe() {
    if (!EnsurePrivateDirectory(g_dir)) {
        Wh_Log(L"[Taskmgr][SECURITY] Private SID storage unavailable; using system Task Manager");
        return L"";
    }
    Bytes exe;
    if (!ReadAll(g_dir + L"\\taskmgr.exe", exe)) {
        Wh_Log(L"[Taskmgr] Cached executable missing/unreadable, error=%lu", GetLastError());
        return L"";
    }
    if (!HashOk(exe, kExeSha)) {
        Wh_Log(L"[Taskmgr] SHA-256 verification failed; refusing classic executable");
        return L"";
    }
    Wh_Log(L"[Taskmgr] SHA-256 verified; pinned Microsoft build 10.0.22621");
    std::wstring dir = g_dir;
    Bytes run = exe;
    switch (GetTempPath2Support()) {
        case TempPath2Support::Available:
            // Native API support: keep the downloaded executable byte-for-byte.
            break;
        case TempPath2Support::Missing:
            // Patch only the private copy, never the downloaded source file.
            if (!ReplaceUnique(run, "GetTempPath2W", "GetTempPathW") ||
                !ReplaceUnique(run, "api-ms-win-core-file-l1-2-4.dll",
                               "api-ms-win-core-file-l1-1-0.dll")) {
                Wh_Log(L"Legacy API fallback refused: expected PE strings were not unique");
                return L"";
            }
            // Same file name in a subfolder, so that the MUI loader finds the resources.
            dir += L"\\win10";
            if (!EnsurePrivateDirectory(dir)) {
                Wh_Log(L"[Taskmgr] Compatibility directory creation failed, error=%lu", GetLastError());
                return L"";
            }
            if (!WriteAll(dir + L"\\taskmgr.exe", run)) {
                Wh_Log(L"[Taskmgr] Compatibility executable write failed, error=%lu", GetLastError());
                return L"";
            }
            Wh_Log(L"GetTempPath2W is unavailable; using the private legacy-compatible copy");
            break;
        case TempPath2Support::Unknown:
        default:
            Wh_Log(L"Cannot determine GetTempPath2W support; refusing compatibility patch");
            return L"";
    }
    if (!WriteMuis(dir, exe)) {
        Wh_Log(L"[Taskmgr] MUI generation/write failed, error=%lu", GetLastError());
        return L"";
    }
    Wh_Log(L"[Taskmgr] Classic executable ready: %s", (dir + L"\\taskmgr.exe").c_str());
    return dir + L"\\taskmgr.exe";
}

// Launch hooks never download or repeatedly prepare resources. A busy
// preparation is not waited for: let Windows open its system Task Manager.
static std::mutex g_readyLock;
static bool g_readyAttempted = false;
static std::wstring g_readyPath;
static thread_local bool g_modernLaunch = false;
// Cache the preparation result, not authorization to execute arbitrary bytes.
// Revalidate the pinned source and the exact compatibility transform on launch.
static bool ValidatePreparedExe(const std::wstring& path) {
    Bytes expected;
    if (!ReadAll(g_dir + L"\\taskmgr.exe", expected) || !HashOk(expected, kExeSha)) {
        Wh_Log(L"[Taskmgr] Cached source missing or SHA-256 mismatch; opening modern");
        return false;
    }
    if (path != g_dir + L"\\taskmgr.exe") {
        if (!ReplaceUnique(expected, "GetTempPath2W", "GetTempPathW") ||
            !ReplaceUnique(expected, "api-ms-win-core-file-l1-2-4.dll",
                           "api-ms-win-core-file-l1-1-0.dll")) {
            Wh_Log(L"[Taskmgr] Compatibility validation failed; opening modern");
            return false;
        }
        Bytes actual;
        if (!ReadAll(path, actual) || actual != expected) {
            Wh_Log(L"[Taskmgr] Compatibility executable missing or modified; opening modern");
            return false;
        }
    }
    return true;
}
static std::wstring ReadyExe() {
    std::unique_lock<std::mutex> lock(g_readyLock, std::try_to_lock);
    if (!lock.owns_lock()) return L"";
    if (!g_readyAttempted) {
        g_readyAttempted = true;
        try { g_readyPath = PrepareExe(); }
        catch (...) { Wh_Log(L"[Taskmgr] Resource preparation threw; using modern Task Manager"); }
        if (g_readyPath.empty())
            Wh_Log(L"[Taskmgr] Preparation failed; using modern Task Manager; no repeated preparation on launch until reload or background setup completes");
    }
    if (!g_readyPath.empty()) {
        try {
            if (!ValidatePreparedExe(g_readyPath)) g_readyPath.clear();
        } catch (...) {
            g_readyPath.clear();
            Wh_Log(L"[Taskmgr] Launch-time validation threw; opening modern");
        }
    }
    return g_readyPath;
}
// Hash/read through the same no-write/no-delete-sharing handles kept alive
// until the launch API returns. Directory handles remain pinned for mod life.
struct PreparedLaunchPin {
    std::vector<PrivateHandle> files;
    bool AddMui(const std::wstring& dir, const Bytes& source, int lang,
                const wchar_t* locale, LANGID id) {
        if (!EnsurePrivateDirectory(dir + L"\\" + locale)) return false;
        auto file = OpenPinnedPrivateFile(dir + L"\\" + locale + L"\\taskmgr.exe.mui");
        Bytes actual, expected;
        if (!file || !ReadHandleBytes(file.h, actual) ||
            !BuildMui(source, lang, reinterpret_cast<const char16_t*>(locale), id, expected) ||
            actual != expected) return false;
        files.push_back(std::move(file));
        return true;
    }
    bool Acquire(const std::wstring& path) {
        if (path.empty() || !EnsurePrivateDirectory(g_dir)) return false;
        auto sourceFile = OpenPinnedPrivateFile(g_dir + L"\\taskmgr.exe");
        Bytes source;
        if (!sourceFile || !ReadHandleBytes(sourceFile.h, source) || !HashOk(source, kExeSha)) return false;
        std::wstring dir = g_dir;
        if (path != g_dir + L"\\taskmgr.exe") {
            if (path != g_dir + L"\\win10\\taskmgr.exe") return false;
            dir += L"\\win10";
            if (!EnsurePrivateDirectory(dir)) return false;
            auto runFile = OpenPinnedPrivateFile(path);
            Bytes actual, expected = source;
            if (!runFile || !ReadHandleBytes(runFile.h, actual) ||
                !ReplaceUnique(expected, "GetTempPath2W", "GetTempPathW") ||
                !ReplaceUnique(expected, "api-ms-win-core-file-l1-2-4.dll", "api-ms-win-core-file-l1-1-0.dll") ||
                actual != expected) return false;
            files.push_back(std::move(runFile));
        }
        files.push_back(std::move(sourceFile));
        if (!AddMui(dir, source, -1, L"en-US", 0x0409)) return false;
        LANGID id = 0;
        int lang = -1;
        WCHAR locale[LOCALE_NAME_MAX_LENGTH]{};
        if (UserMuiLocale(id, lang, locale) && !AddMui(dir, source, lang, locale, id)) return false;
        return true;
    }
};
struct ModernLaunchScope {
    bool previous = g_modernLaunch;
    ModernLaunchScope() { g_modernLaunch = true; }
    ~ModernLaunchScope() { g_modernLaunch = previous; }
};

static bool Fetch(const wchar_t* url, const std::wstring& path, const char* sha) {
    Bytes data;
    if (ReadAll(path, data) && HashOk(data, sha)) return true;
    std::wstring tmp = path + L".tmp";
    // Remove stale temporary entries rather than following a pre-existing link.
    if (!DeleteFileW(tmp.c_str()) && GetLastError() != ERROR_FILE_NOT_FOUND) return false;
    WH_GET_URL_CONTENT_OPTIONS opt = {sizeof(opt)};
    opt.targetFilePath = tmp.c_str();
    const WH_URL_CONTENT* c = Wh_GetUrlContent(url, &opt);
    int status = c ? c->statusCode : 0;
    if (c) Wh_FreeUrlContent(c);
    bool ok = false;
    if (status != 200) Wh_Log(L"[Taskmgr] Download HTTP failure: %d", status);
    else if (!ReadAll(tmp, data)) Wh_Log(L"[Taskmgr] Downloaded file unreadable, error=%lu", GetLastError());
    else if (!HashOk(data, sha)) Wh_Log(L"[Taskmgr] Download SHA-256 mismatch; file rejected");
    else if (!WriteAll(path, data))
        Wh_Log(L"[Taskmgr] Cannot install verified download, error=%lu", GetLastError());
    else { ok = true; Wh_Log(L"[Taskmgr] Download verified and cached: %s", path.c_str()); }
    DeleteFileW(tmp.c_str());
    return ok;
}

static DWORD WINAPI DownloadThread(void*) {
    try {
    HANDLE mutex = CreateMutexW(nullptr, FALSE, (L"Local\\Wh_Win7TaskmgrDownload-" + g_userSidText).c_str());
    if (!mutex) {
        Wh_Log(L"[Taskmgr] Background setup mutex creation failed, error=%lu", GetLastError());
        return 0;
    }
    struct MutexCleanup {
        HANDLE handle;
        bool owned = false;
        ~MutexCleanup() {
            if (owned) ReleaseMutex(handle);
            CloseHandle(handle);
        }
    } cleanup{mutex};
    HANDLE waits[] = {g_stop, mutex};
    DWORD w = WaitForMultipleObjects(2, waits, FALSE, INFINITE);
    if (w == WAIT_OBJECT_0 + 1 || w == WAIT_ABANDONED_0 + 1) {
        cleanup.owned = true;
        bool ok = false;
        for (unsigned attempt = 1; attempt <= 2; ++attempt) {
            if (WaitForSingleObject(g_stop, 0) == WAIT_OBJECT_0) break;
            Wh_Log(L"[Taskmgr] Background resource setup attempt %u/2", attempt);
            try {
                const bool fetched = EnsurePrivateDirectory(g_dir) &&
                    Fetch(kExeUrl, g_dir + L"\\taskmgr.exe", kExeSha);
                std::lock_guard<std::mutex> lock(g_readyLock);
                g_readyAttempted = true;
                g_readyPath = fetched ? PrepareExe() : L"";
                ok = !g_readyPath.empty();
            } catch (...) {
                std::lock_guard<std::mutex> lock(g_readyLock);
                g_readyAttempted = true;
                g_readyPath.clear();
                Wh_Log(L"[Taskmgr] Background resource setup threw; using modern Task Manager");
            }
            if (ok) break;
            if (attempt == 1) {
                Wh_Log(L"[Taskmgr] Retrying setup once in 5 seconds; launches continue using modern Task Manager");
                if (WaitForSingleObject(g_stop, 5000) != WAIT_TIMEOUT) break;
            }
        }
        Wh_Log(L"Files %s in %s", ok ? L"ready" : L"NOT ready", g_dir.c_str());
    }
    return 0;
    } catch (...) {
        Wh_Log(L"[Taskmgr] C++ exception at download worker boundary; worker stopped");
        return 0;
    }
}

// True if the launch targets the system Task Manager; args receives the rest.
static bool IsSystemTaskmgr(LPCWSTR app, LPCWSTR cmd, std::wstring& args) {
    std::wstring target, c = cmd ? cmd : L"";
    size_t end = 0;
    if (!c.empty()) {
        if (c[0] == L'"') {
            end = c.find(L'"', 1);
            end = end == std::wstring::npos ? c.size() : end + 1;
        } else {
            end = c.find(L' ');
            if (end == std::wstring::npos) end = c.size();
        }
        args = c.substr(end);
    }
    if (app) target = app;
    else if (end) target = c.substr(0, end);
    if (target.size() >= 2 && target.front() == L'"') target = target.substr(1, target.size() - 2);
    if (target.rfind(L"\\??\\", 0) == 0) target = target.substr(4);

    WCHAR expanded[MAX_PATH], sys[MAX_PATH];
    DWORD n = ExpandEnvironmentStringsW(target.c_str(), expanded, MAX_PATH);
    if (!n || n > MAX_PATH || !GetSystemDirectoryW(sys, MAX_PATH)) return false;
    if (!_wcsicmp(expanded, L"taskmgr") || !_wcsicmp(expanded, L"taskmgr.exe")) return true;
    std::wstring full = std::wstring(sys) + L"\\taskmgr.exe";
    return !_wcsicmp(expanded, full.c_str());
}

// Keep diagnostics observational: preserve the caller's last-error value and
// never request extra ShellExecute handles or log potentially sensitive args.
static void LogTaskmgrLaunch(const wchar_t* api, const wchar_t* status,
                             const wchar_t* target, DWORD childPid = 0,
                             DWORD error = ERROR_SUCCESS) {
    const DWORD saved = GetLastError();
    wchar_t host[1024]{};
    const DWORD length = GetModuleFileNameW(nullptr, host, 1024);
    if (!length || length >= 1024) lstrcpyW(host, L"<unavailable>");
    Wh_Log(L"[Taskmgr][LAUNCH] host=%s hostPid=%lu api=%s status=%s target=%s childPid=%lu error=%lu",
           host, GetCurrentProcessId(), api, status, target ? target : L"",
           childPid, error);
    SetLastError(saved);
}

using CreateProcessInternalW_t = BOOL(WINAPI*)(HANDLE, LPCWSTR, LPWSTR, LPSECURITY_ATTRIBUTES,
    LPSECURITY_ATTRIBUTES, BOOL, DWORD, LPVOID, LPCWSTR, LPSTARTUPINFOW,
    LPPROCESS_INFORMATION, PHANDLE);
static CreateProcessInternalW_t CreateProcessInternalW_Original;

static BOOL WINAPI CreateProcessInternalW_Hook(HANDLE token, LPCWSTR app, LPWSTR cmd,
    LPSECURITY_ATTRIBUTES pa, LPSECURITY_ATTRIBUTES ta, BOOL inherit, DWORD flags,
    LPVOID env, LPCWSTR cwd, LPSTARTUPINFOW si, LPPROCESS_INFORMATION pi, PHANDLE newToken) {
    bool forwarded = false;
    try {
    std::wstring args;
    if (!g_bypass && !g_modernLaunch && IsSystemTaskmgr(app, cmd, args)) {
        LogTaskmgrLaunch(L"CreateProcessInternalW", L"intercepted", app ? app : L"taskmgr.exe");
        std::wstring exe = ReadyExe();
        PreparedLaunchPin launchPin;
        if (!exe.empty() && !launchPin.Acquire(exe)) {
            Wh_Log(L"[Taskmgr][SECURITY] Executable/MUI pin validation failed; using system Task Manager");
            exe.clear();
        }
        if (!exe.empty()) {
            LogTaskmgrLaunch(L"CreateProcessInternalW", L"classic-selected", exe.c_str());
            std::wstring line = L"\"" + exe + L"\"" + args;
            forwarded = true;
            const BOOL result = CreateProcessInternalW_Original(token, exe.c_str(), &line[0], pa, ta, inherit,
                                                flags, env, cwd, si, pi, newToken);
            const DWORD error = GetLastError();
            if (result) {
                LogTaskmgrLaunch(L"CreateProcessInternalW", L"classic-process-created",
                                 exe.c_str(), pi ? pi->dwProcessId : 0);
                SetLastError(error);
                return TRUE;
            }
            LogTaskmgrLaunch(L"CreateProcessInternalW",
                             error == ERROR_CANCELLED ? L"cancelled" : L"classic-launch-failed",
                             exe.c_str(), 0, error);
            if (error == ERROR_CANCELLED) { SetLastError(error); return FALSE; }
        }
        LogTaskmgrLaunch(L"CreateProcessInternalW", L"system-fallback", app ? app : L"taskmgr.exe");
        forwarded = true;
            const BOOL result = CreateProcessInternalW_Original(token, app, cmd, pa, ta, inherit,
                                            flags, env, cwd, si, pi, newToken);
        const DWORD error = GetLastError();
        LogTaskmgrLaunch(L"CreateProcessInternalW",
                         result ? L"system-process-created" : L"system-launch-failed",
                         app ? app : L"taskmgr.exe", result && pi ? pi->dwProcessId : 0,
                         result ? ERROR_SUCCESS : error);
        SetLastError(error);
        return result;
    }
    forwarded = true;
    return CreateProcessInternalW_Original(token, app, cmd, pa, ta, inherit, flags, env, cwd,
                                           si, pi, newToken);

    } catch (...) {
        Wh_Log(L"[Taskmgr] C++ exception in CreateProcess interception; forwarded=%d", forwarded);
        // Do not duplicate a request that may already have reached Windows.
        if (forwarded) { SetLastError(ERROR_UNHANDLED_EXCEPTION); return FALSE; }
        ModernLaunchScope bypass;
        return CreateProcessInternalW_Original(token, app, cmd, pa, ta, inherit,
                                               flags, env, cwd, si, pi, newToken);
    }
}

// Covers launches through the shell, including elevated ones, which are created
// by the AppInfo service and never reach CreateProcess in this process.
using ShellExecuteExW_t = decltype(&ShellExecuteExW);
static ShellExecuteExW_t ShellExecuteExW_Original;

static BOOL CallSystemTaskmgrShell(SHELLEXECUTEINFOW* info) {
    ModernLaunchScope bypass;
    LogTaskmgrLaunch(L"ShellExecuteExW", L"system-fallback", info->lpFile);
    const BOOL result = ShellExecuteExW_Original(info);
    const DWORD error = GetLastError();
    LogTaskmgrLaunch(L"ShellExecuteExW",
                     result ? L"system-request-accepted" :
                     error == ERROR_CANCELLED ? L"cancelled" : L"system-launch-failed",
                     info->lpFile, 0, result ? ERROR_SUCCESS : error);
    SetLastError(error);
    return result;
}
// SHELLEXECUTEINFO may identify the file by PIDL, not lpFile. Never
// reinterpret virtual namespace objects, shortcuts, or explicit class requests.
static bool ShellTaskmgrTarget(const SHELLEXECUTEINFOW* info, std::wstring& target) {
    if (!info || info->cbSize != sizeof(*info) ||
        (info->fMask & (SEE_MASK_CLASSNAME | SEE_MASK_CLASSKEY))) return false;
    if (info->lpVerb && info->lpVerb[0] && _wcsicmp(info->lpVerb, L"open") &&
        _wcsicmp(info->lpVerb, L"runas")) return false;
    if ((info->fMask & SEE_MASK_IDLIST) && info->lpIDList) {
        wchar_t path[MAX_PATH]{};
        if (!SHGetPathFromIDListW(static_cast<PCIDLIST_ABSOLUTE>(info->lpIDList), path))
            return false;
        target = path;
    } else {
        if ((info->fMask & SEE_MASK_IDLIST) &&
            (info->fMask & SEE_MASK_INVOKEIDLIST) != SEE_MASK_INVOKEIDLIST)
            return false; // IDLIST-only requests require a PIDL.
        if (!info->lpFile) return false;
        target = info->lpFile;
    }
    std::wstring unused;
    return IsSystemTaskmgr(target.c_str(), nullptr, unused);
}

static BOOL WINAPI ShellExecuteExW_Hook(SHELLEXECUTEINFOW* info) {
    bool forwarded = false;
    try {
    if (!g_bypass && !g_modernLaunch) {
        std::wstring target;
        if (ShellTaskmgrTarget(info, target)) {
            LogTaskmgrLaunch(L"ShellExecuteExW", L"intercepted", target.c_str());
            Wh_Log(L"[Taskmgr][SHELL] mask=0x%08lX pidl=%d verb=%s",
                   info->fMask, info->lpIDList != nullptr,
                   info->lpVerb ? info->lpVerb : L"<default>");
            std::wstring exe = ReadyExe();
        PreparedLaunchPin launchPin;
        if (!exe.empty() && !launchPin.Acquire(exe)) {
            Wh_Log(L"[Taskmgr][SECURITY] Executable/MUI pin validation failed; using system Task Manager");
            exe.clear();
        }
            if (!exe.empty()) {
                LogTaskmgrLaunch(L"ShellExecuteExW", L"classic-selected", exe.c_str());
                LPCWSTR original = info->lpFile;
                struct RestoreShellFile {
                    SHELLEXECUTEINFOW* info;
                    LPCWSTR file;
                    ULONG mask;
                    void* pidl;
                    ~RestoreShellFile() {
                        info->lpFile = file;
                        info->fMask = mask;
                        info->lpIDList = pidl;
                    }
                } restore{info, original, info->fMask, info->lpIDList};
                info->lpFile = exe.c_str();
                info->lpIDList = nullptr;
                info->fMask &= ~(SEE_MASK_IDLIST | SEE_MASK_INVOKEIDLIST);
                forwarded = true;
                const BOOL result = ShellExecuteExW_Original(info);
                const DWORD error = GetLastError();
                info->lpFile = original;
                info->fMask = restore.mask;
                info->lpIDList = restore.pidl;
                LogTaskmgrLaunch(L"ShellExecuteExW",
                                 result ? L"classic-request-accepted" :
                                 error == ERROR_CANCELLED ? L"cancelled" : L"classic-launch-failed",
                                 exe.c_str(), 0, result ? ERROR_SUCCESS : error);
                if (result || error == ERROR_CANCELLED) {
                    SetLastError(error);
                    return result;
                }
            }
            forwarded = true;
            return CallSystemTaskmgrShell(info);
        }
    }
    ModernLaunchScope bypass;
    forwarded = true;
    return ShellExecuteExW_Original(info);

    } catch (...) {
        Wh_Log(L"[Taskmgr] C++ exception in ShellExecute interception; forwarded=%d", forwarded);
        if (forwarded) { SetLastError(ERROR_UNHANDLED_EXCEPTION); return FALSE; }
        ModernLaunchScope bypass;
        return ShellExecuteExW_Original(info);
    }
}

// ShellExecuteW is a distinct public entry point; forwarding internally to
// ShellExecuteExW is not an API guarantee. Preserve its native HINSTANCE result.
using ShellExecuteW_t = decltype(&ShellExecuteW);
static ShellExecuteW_t ShellExecuteW_Original;
static HINSTANCE WINAPI ShellExecuteW_Hook(HWND owner, LPCWSTR verb, LPCWSTR file,
                                           LPCWSTR parameters, LPCWSTR directory, int show) {
    bool forwarded = false;
    try {
        std::wstring unused;
        if (!g_bypass && !g_modernLaunch &&
            (!verb || !verb[0] || !_wcsicmp(verb, L"open") || !_wcsicmp(verb, L"runas")) &&
            IsSystemTaskmgr(file, nullptr, unused)) {
            LogTaskmgrLaunch(L"ShellExecuteW", L"intercepted", file);
            std::wstring exe = ReadyExe();
        PreparedLaunchPin launchPin;
        if (!exe.empty() && !launchPin.Acquire(exe)) {
            Wh_Log(L"[Taskmgr][SECURITY] Executable/MUI pin validation failed; using system Task Manager");
            exe.clear();
        }
            if (!exe.empty()) {
                LogTaskmgrLaunch(L"ShellExecuteW", L"classic-selected", exe.c_str());
                forwarded = true;
                ModernLaunchScope bypass;
                HINSTANCE result = ShellExecuteW_Original(owner, verb, exe.c_str(), parameters, directory, show);
                const DWORD error = GetLastError();
                const bool success = reinterpret_cast<INT_PTR>(result) > 32;
                LogTaskmgrLaunch(L"ShellExecuteW",
                                 success ? L"classic-request-accepted" :
                                 error == ERROR_CANCELLED ? L"cancelled" : L"classic-launch-failed",
                                 exe.c_str(), 0, success ? ERROR_SUCCESS : error);
                if (success || error == ERROR_CANCELLED) { SetLastError(error); return result; }
            }
            LogTaskmgrLaunch(L"ShellExecuteW", L"system-fallback", file);
            forwarded = true;
            ModernLaunchScope bypass;
            HINSTANCE result = ShellExecuteW_Original(owner, verb, file, parameters, directory, show);
            const DWORD error = GetLastError();
            LogTaskmgrLaunch(L"ShellExecuteW",
                             reinterpret_cast<INT_PTR>(result) > 32 ? L"system-request-accepted" : L"system-launch-failed",
                             file, 0, reinterpret_cast<INT_PTR>(result) > 32 ? ERROR_SUCCESS : error);
            SetLastError(error);
            return result;
        }
        forwarded = true;
        return ShellExecuteW_Original(owner, verb, file, parameters, directory, show);
    } catch (...) {
        Wh_Log(L"[Taskmgr] C++ exception in ShellExecuteW interception; forwarded=%d", forwarded);
        if (forwarded) { SetLastError(ERROR_UNHANDLED_EXCEPTION); return nullptr; }
        ModernLaunchScope bypass;
        return ShellExecuteW_Original(owner, verb, file, parameters, directory, show);
    }
}

// ---- Windows XP style: hide the Services tab (classic process only) ----
// The program maps tab indexes to its own pages, so the tab is hidden by
// translating indexes instead of simply deleting it.
static HWND g_tabs;
static int g_hidden = -1;  // program index of the hidden tab
static UINT g_goToServiceId;

using SendMessageW_t = decltype(&SendMessageW);
static SendMessageW_t SendMessageW_Original;

// Makes the program read the selection again and show the matching page.
static void CALLBACK ResyncPage(HWND parent, UINT, UINT_PTR timer, DWORD) {
    KillTimer(parent, timer);
    if (!IsWindow(g_tabs)) return;
    NMHDR n = {g_tabs, (UINT_PTR)GetDlgCtrlID(g_tabs), (UINT)TCN_SELCHANGE};
    SendMessageW_Original(parent, WM_NOTIFY, n.idFrom, (LPARAM)&n);
}

// Use the resource translation tables as the single source of tab captions.
// No allocation or locale-dependent comparison is needed inside the hook.
static bool IsServicesTabCaption(const wchar_t* text) noexcept {
    if (!text || text == LPSTR_TEXTCALLBACKW) return false;
    const auto matches = [text](const char16_t* caption) noexcept {
        if (!caption) return false;
        const wchar_t* current = text;
        while (*current && *caption && *current == *caption) {
            ++current;
            ++caption;
        }
        return !*current && !*caption;
    };
    if (matches(u"Services")) return true;
    for (const auto& entry : kTranslations) {
        if (std::char_traits<char16_t>::length(entry.en) != 8 ||
            std::char_traits<char16_t>::compare(entry.en, u"Services", 8) != 0) continue;
        for (const auto* caption : entry.tr)
            if (matches(caption)) return true;
    }
    for (const auto& entry : kExtraTranslations) {
        if (std::char_traits<char16_t>::length(entry.en) != 8 ||
            std::char_traits<char16_t>::compare(entry.en, u"Services", 8) != 0) continue;
        for (const auto* caption : entry.tr)
            if (matches(caption)) return true;
    }
    return false;
}

static LRESULT WINAPI SendMessageW_Hook(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == TCM_INSERTITEMW && lp) {
        const TCITEMW* item = (const TCITEMW*)lp;
        if ((item->mask & TCIF_TEXT) && IsServicesTabCaption(item->pszText)) {
            g_tabs = hwnd;
            g_hidden = (int)wp;
            return g_hidden;  // pretend it was inserted
        }
    }
    if (g_hidden < 0 || hwnd != g_tabs)
        return SendMessageW_Original(hwnd, msg, wp, lp);

    int index = (int)wp;
    switch (msg) {
        case TCM_INSERTITEMW: {
            LRESULT r = SendMessageW_Original(hwnd, msg, index > g_hidden ? index - 1 : index, lp);
            return r >= g_hidden ? r + 1 : r;
        }
        case TCM_GETITEMW:
        case TCM_SETITEMW:
            if (index == g_hidden) return FALSE;
            return SendMessageW_Original(hwnd, msg, index > g_hidden ? index - 1 : index, lp);
        case TCM_GETITEMCOUNT:
            return SendMessageW_Original(hwnd, msg, wp, lp) + 1;
        case TCM_GETCURSEL: {
            LRESULT r = SendMessageW_Original(hwnd, msg, wp, lp);
            return r >= g_hidden ? r + 1 : r;
        }
        case TCM_SETCURSEL: {
            if (index == g_hidden) SetTimer(GetParent(hwnd), 0x5850, 10, ResyncPage);
            LRESULT r = SendMessageW_Original(hwnd, msg, index > g_hidden ? index - 1 : index, lp);
            return r >= g_hidden ? r + 1 : r;
        }
    }
    return SendMessageW_Original(hwnd, msg, wp, lp);
}

using TrackPopupMenuEx_t = decltype(&TrackPopupMenuEx);
static TrackPopupMenuEx_t TrackPopupMenuEx_Original;

static BOOL WINAPI TrackPopupMenuEx_Hook(HMENU menu, UINT flags, int x, int y, HWND hwnd,
                                         LPTPMPARAMS params) {
    DeleteMenu(menu, g_goToServiceId, MF_BYCOMMAND);  // leads to the hidden tab
    return TrackPopupMenuEx_Original(menu, flags, x, y, hwnd, params);
}

static void InstallXpStyle() {
    for (const auto& m : kMenus)
        for (const auto& i : m.items)
            if (std::u16string(i.text) == u"Go to &Service(s)") g_goToServiceId = i.id;
    WindhawkUtils::SetFunctionHook(SendMessageW, SendMessageW_Hook, &SendMessageW_Original);
    if (g_goToServiceId)
        WindhawkUtils::SetFunctionHook(TrackPopupMenuEx, TrackPopupMenuEx_Hook,
                                       &TrackPopupMenuEx_Original);
}

// ---- Localized Applications-page layout (classic process only) ----
// Layout regression evidence: workflow run 48844399001, tested revision
// 780e79714b1ea3e7c88d4ac5ea771a42f54b04e0 (before the tracking-allocation
// ordering safeguard below; allocation-failure injection is not claimed).
// https://github.com/babamohammed2022/windhawk-ai-lab/actions/runs/48844399001
// Server 2022/2025, normal and XP: actual Task Manager navigation and two live
// layout checks passed per job. The live test narrowed a button deliberately,
// verified the registered page subclass restored its width, and verified that
// the row remained in bounds without overlaps after resizing the main window.
// Native Italian Applications-dialog fixture: 27/27 checks per job, covering
// full button-caption widths + padding, non-overlap, status text + padding,
// both columns inside the viewport, and responsiveness at 96/144/192 font
// scales. These are simulated font scales, not actual monitor-DPI transitions.
// The fixture is NOT a separately localized full Task Manager session.
// All four builds: zero reported warnings; no session crash/hang events.
// Follow-up safeguard: tracking allocation precedes subclass installation so
// exceptions cannot leave an installed callback untracked during mod unload.
// Keep MUI bytes deterministic: measure controls at runtime, using their real
// fonts, rather than embedding machine/DPI-dependent metrics in generated MUI.
// https://learn.microsoft.com/windows/win32/controls/bcm-getidealsize
// https://learn.microsoft.com/windows/win32/api/winuser/nf-winuser-mapdialogrect
// https://learn.microsoft.com/windows/win32/controls/lvm-getstringwidth
// https://learn.microsoft.com/windows/win32/api/commctrl/nf-commctrl-setwindowsubclass
static std::atomic<bool> g_layoutUnloading{false};
static std::mutex g_layoutWindowsLock;
static std::map<HWND, bool> g_layoutWindows; // true: Applications page; false: root
static LONG g_layoutMinWidth;
static UINT g_layoutMessage;
static thread_local bool g_layoutBusy;

static int ControlTextWidth(HWND control) {
    WCHAR text[512]{};
    GetWindowTextW(control, text, ARRAYSIZE(text));
    HDC dc = GetDC(control);
    if (!dc) return 0;
    HFONT font = reinterpret_cast<HFONT>(SendMessageW(control, WM_GETFONT, 0, 0));
    HGDIOBJ previous = font ? SelectObject(dc, font) : nullptr;
    RECT measured{};
    DrawTextW(dc, text, -1, &measured, DT_CALCRECT | DT_SINGLELINE);
    if (previous && previous != HGDI_ERROR) SelectObject(dc, previous);
    ReleaseDC(control, dc);
    return measured.right - measured.left;
}

static void FitApplicationsPage(HWND page) {
    if (g_layoutUnloading || g_layoutBusy) return;
    g_layoutBusy = true;
    struct BusyReset { ~BusyReset() { g_layoutBusy = false; } } busyReset;
    const int ids[] = {0x41a, 0x418, 0x9c41};
    HWND buttons[3]{};
    RECT positions[3]{};
    RECT units{0, 0, 12, 4}, client{};
    if (!MapDialogRect(page, &units) || !GetClientRect(page, &client)) return;
    int gap = units.right / 3;
    if (gap < 1) gap = 1;
    int width = 0;
    for (int i = 0; i < 3; ++i) {
        buttons[i] = GetDlgItem(page, ids[i]);
        if (!buttons[i] || !GetWindowRect(buttons[i], &positions[i])) return;
        MapWindowPoints(HWND_DESKTOP, page, reinterpret_cast<POINT*>(&positions[i]), 2);
        SIZE ideal{};  // zero requests unconstrained width and height
        const bool hasIdeal = SendMessageW(buttons[i], BCM_GETIDEALSIZE, 0,
                                            reinterpret_cast<LPARAM>(&ideal)) != 0;
        int needed = ControlTextWidth(buttons[i]) + units.right;
        if (hasIdeal && ideal.cx > needed) needed = ideal.cx;
        if (positions[i].right - positions[i].left > needed)
            needed = positions[i].right - positions[i].left;
        if (needed > width) width = needed;
    }
    const int rowWidth = 3 * width + 2 * gap;
    HWND root = GetAncestor(page, GA_ROOT);
    RECT outer{};
    if (!root || !GetWindowRect(root, &outer)) return;
    const LONG required = outer.right - outer.left + rowWidth + 2 * gap - client.right;
    InterlockedExchange(&g_layoutMinWidth, required);
    if (rowWidth + 2 * gap > client.right) {
        MONITORINFO monitor{sizeof(monitor)};
        if (GetMonitorInfoW(MonitorFromWindow(root, MONITOR_DEFAULTTONEAREST), &monitor) &&
            required <= monitor.rcWork.right - monitor.rcWork.left) {
            SetWindowPos(root, nullptr, 0, 0, required, outer.bottom - outer.top,
                         SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
            // The nested resize notification was suppressed by the guard.
            PostMessageW(page, g_layoutMessage, 0, 0);
        }
        return;
    }
    int x = client.right - gap - rowWidth;
    for (int i = 0; i < 3; ++i) {
        if (positions[i].left != x || positions[i].right - positions[i].left != width)
            SetWindowPos(buttons[i], nullptr, x, positions[i].top, width,
                         positions[i].bottom - positions[i].top, SWP_NOZORDER | SWP_NOACTIVATE);
        x += width + gap;
    }
    HWND list = GetDlgItem(page, 0x41d);
    if (!list || Header_GetItemCount(ListView_GetHeader(list)) != 2) return;
    // LVM_GETSTRINGWIDTH excludes the padding required by the column: add it.
    int statusWidth = 0;
    const auto measure = [&](const wchar_t* text) {
        const int value = static_cast<int>(SendMessageW(list, LVM_GETSTRINGWIDTHW, 0,
                                                        reinterpret_cast<LPARAM>(text)));
        if (value > statusWidth) statusWidth = value;
    };
    WCHAR header[256]{};
    LVCOLUMNW column{};
    column.mask = LVCF_TEXT; column.pszText = header; column.cchTextMax = ARRAYSIZE(header);
    if (SendMessageW(list, LVM_GETCOLUMNW, 1, reinterpret_cast<LPARAM>(&column))) measure(header);
    LANGID id = 0;
    int lang = -1;
    WCHAR locale[LOCALE_NAME_MAX_LENGTH]{};
    UserMuiLocale(id, lang, locale);
    for (const char16_t* caption : {u"Running", u"Not Responding"}) {
        const auto translated = Tr(caption, lang);
        measure(reinterpret_cast<const wchar_t*>(translated.c_str()));
    }
    // Also account for the actual displayed status strings, including a UI
    // language selected independently of the user's default language.
    const int count = ListView_GetItemCount(list);
    for (int row = 0; row < count && row < 64; ++row) {
        WCHAR value[256]{};
        LVITEMW item{}; item.iSubItem = 1; item.pszText = value; item.cchTextMax = ARRAYSIZE(value);
        SendMessageW(list, LVM_GETITEMTEXTW, row, reinterpret_cast<LPARAM>(&item));
        measure(value);
    }
    statusWidth += units.right;
    const int current = ListView_GetColumnWidth(list, 1);
    RECT listClient{};
    if (GetClientRect(list, &listClient) && statusWidth < listClient.right / 2) {
        if (statusWidth < current) statusWidth = current;
        if (statusWidth < listClient.right) {
            if (current != statusWidth) ListView_SetColumnWidth(list, 1, statusWidth);
            // The page is initially created larger and then resized by Task
            // Manager. Refit the name column even if Status already fits, or
            // its cached initial width can push Status outside the viewport.
            const int nameWidth = listClient.right - statusWidth;
            if (ListView_GetColumnWidth(list, 0) != nameWidth)
                ListView_SetColumnWidth(list, 0, nameWidth);
        }
    }
}

static LRESULT CALLBACK TranslationLayoutSubclass(HWND hwnd, UINT msg, WPARAM wp,
                                                   LPARAM lp, DWORD_PTR isPage) {
    // Do not call DefSubclassProc twice if our own optional layout work fails.
    const LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
    try {
        if (msg == WM_NCDESTROY) {
            std::lock_guard<std::mutex> lock(g_layoutWindowsLock);
            g_layoutWindows.erase(hwnd);
        } else if (!g_layoutUnloading) {
            if (!isPage && msg == WM_GETMINMAXINFO && lp) {
                auto* info = reinterpret_cast<MINMAXINFO*>(lp);
                const LONG needed = InterlockedCompareExchange(&g_layoutMinWidth, 0, 0);
                if (needed > info->ptMinTrackSize.x) info->ptMinTrackSize.x = needed;
            } else if (isPage && (msg == WM_SIZE || msg == WM_SHOWWINDOW ||
                                  msg == WM_SETFONT || msg == WM_DPICHANGED_AFTERPARENT ||
                                  msg == WM_THEMECHANGED || msg == g_layoutMessage)) {
                FitApplicationsPage(hwnd);
            }
        }
    } catch (...) {
        Wh_Log(L"[Taskmgr][LAYOUT] Optional localized layout failed; native dialog remains active");
    }
    return result;
}

using CreateDialogParamW_t = decltype(&CreateDialogParamW);
static CreateDialogParamW_t CreateDialogParamW_Original;
static HWND WINAPI CreateDialogParamW_Hook(HINSTANCE instance, LPCWSTR resource,
                                          HWND parent, DLGPROC procedure, LPARAM parameter) {
    HWND window = CreateDialogParamW_Original(instance, resource, parent, procedure, parameter);
    if (!window || !IS_INTRESOURCE(resource) || reinterpret_cast<ULONG_PTR>(resource) != 112 ||
        g_layoutUnloading) return window;
    try {
        if (!GetDlgItem(window, 0x41d) || !GetDlgItem(window, 0x9c41)) return window;
        {
            // The creation hook runs on the window's GUI thread. The Windhawk
            // wrapper also allows safe cross-thread removal during mod unload.
            std::lock_guard<std::mutex> lock(g_layoutWindowsLock);
            if (g_layoutUnloading) return window;
            for (const auto& entry : {std::pair<HWND, bool>{GetAncestor(window, GA_ROOT), false},
                                       std::pair<HWND, bool>{window, true}}) {
                if (!entry.first) continue;
                // Allocate tracking before installing a callback: an allocation
                // failure must not leave an untracked subclass during unload.
                auto inserted = g_layoutWindows.emplace(entry.first, entry.second);
                if (inserted.second && !WindhawkUtils::SetWindowSubclassFromAnyThread(
                        entry.first, TranslationLayoutSubclass, entry.second))
                    g_layoutWindows.erase(inserted.first);
            }
        }
        FitApplicationsPage(window);
        PostMessageW(window, g_layoutMessage, 0, 0);
    } catch (...) {
        Wh_Log(L"[Taskmgr][LAYOUT] Optional dialog adaptation failed; keeping native dialog");
    }
    return window;
}

static void InstallTranslationLayout() {
    g_layoutMessage = RegisterWindowMessageW(L"Windhawk_TaskmgrTranslationLayout_v1");
    if (!g_layoutMessage || !WindhawkUtils::SetFunctionHook(
            CreateDialogParamW, CreateDialogParamW_Hook, &CreateDialogParamW_Original))
        Wh_Log(L"[Taskmgr][LAYOUT] Could not install optional Applications-page layout hook");
}
static void RemoveTranslationLayout() {
    g_layoutUnloading = true;
    std::map<HWND, bool> windows;
    {
        std::lock_guard<std::mutex> lock(g_layoutWindowsLock);
        windows.swap(g_layoutWindows);
    }
    for (const auto& entry : windows)
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(entry.first, TranslationLayoutSubclass);
}

// Closes classic instances (they would otherwise take over the single instance).
static void CloseClassic() {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return;
    PROCESSENTRY32W e = {sizeof(e)};
    for (BOOL ok = Process32FirstW(snap, &e); ok; ok = Process32NextW(snap, &e)) {
        if (_wcsicmp(e.szExeFile, L"taskmgr.exe")) continue;
        HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION | PROCESS_TERMINATE | SYNCHRONIZE,
                               FALSE, e.th32ProcessID);
        if (!p) continue;
        WCHAR path[MAX_PATH];
        DWORD n = MAX_PATH;
        if (QueryFullProcessImageNameW(p, 0, path, &n) &&
            !_wcsnicmp(path, g_dir.c_str(), g_dir.size())) {
            TerminateProcess(p, 0);
            WaitForSingleObject(p, 2000);
        }
        CloseHandle(p);
    }
    CloseHandle(snap);
}

static DWORD WINAPI HotkeyThread(void* ready) {
    try {
    MSG msg;
    PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE);
    SetEvent((HANDLE)ready);
    PCWSTR key = Wh_GetStringSetting(L"hotkeyKey");
    UINT vk = (UINT)(uintptr_t)CharUpperW((LPWSTR)(uintptr_t)(key[0] ? key[0] : L'T'));
    Wh_FreeStringSetting(key);
    if (!RegisterHotKey(nullptr, 1, MOD_CONTROL | MOD_ALT | MOD_SHIFT | MOD_NOREPEAT, vk)) {
        Wh_Log(L"RegisterHotKey failed: %u", GetLastError());
        return 0;
    }
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message != WM_HOTKEY) continue;
        CloseClassic();
        WCHAR path[MAX_PATH];
        if (!GetSystemDirectoryW(path, MAX_PATH)) continue;
        wcscat_s(path, L"\\taskmgr.exe");
        SHELLEXECUTEINFOW sei = {sizeof(sei)};
        sei.fMask = SEE_MASK_NOASYNC;
        sei.lpFile = path;
        sei.nShow = SW_SHOWNORMAL;
        LogTaskmgrLaunch(L"EmergencyHotkey", L"system-selected", path);
        g_bypass = true;
        const BOOL result = ShellExecuteExW(&sei);
        const DWORD error = GetLastError();
        g_bypass = false;
        LogTaskmgrLaunch(L"EmergencyHotkey",
                         result ? L"system-request-accepted" :
                         error == ERROR_CANCELLED ? L"cancelled" : L"system-launch-failed",
                         path, 0, result ? ERROR_SUCCESS : error);
        SetLastError(error);
    }
    UnregisterHotKey(nullptr, 1);
    return 0;
    } catch (...) {
        g_bypass = false;
        UnregisterHotKey(nullptr, 1);
        Wh_Log(L"[Taskmgr] C++ exception at hotkey worker boundary; worker stopped");
        return 0;
    }
}

static void StartHotkey() {
    WCHAR self[MAX_PATH];
    if (!Wh_GetIntSetting(L"hotkeyEnabled") || !GetModuleFileNameW(nullptr, self, MAX_PATH) ||
        _wcsicmp(PathFindFileNameW(self), L"explorer.exe"))
        return;
    HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!ready) return;
    g_hotkeyThread = CreateThread(nullptr, 0, HotkeyThread, ready, 0, &g_hotkeyThreadId);
    if (g_hotkeyThread) WaitForSingleObject(ready, INFINITE);
    CloseHandle(ready);
}

static void StopHotkey() {
    if (!g_hotkeyThread) return;
    PostThreadMessageW(g_hotkeyThreadId, WM_QUIT, 0, 0);
    WaitForSingleObject(g_hotkeyThread, INFINITE);
    CloseHandle(g_hotkeyThread);
    g_hotkeyThread = nullptr;
}

BOOL Wh_ModInit() {
    try {
    if (!InitializePrivateStorage()) {
        Wh_Log(L"[Taskmgr][SECURITY] Private storage validation failed; mod disabled in this process");
        return FALSE;
    }

    WCHAR self[MAX_PATH];
    if (!GetModuleFileNameW(nullptr, self, MAX_PATH)) return FALSE;
    if (!_wcsicmp(PathFindFileNameW(self), L"taskmgr.exe")) {
        // Exact paths, not a directory prefix: a similarly named directory
        // must never be mistaken for the mod's private executable.
        const bool ours = !_wcsicmp(self, (g_dir + L"\\taskmgr.exe").c_str()) ||
                          !_wcsicmp(self, (g_dir + L"\\win10\\taskmgr.exe").c_str());
        Wh_Log(L"[Taskmgr][INSTANCE] kind=%s pid=%lu path=%s",
               ours ? L"mod-classic" : L"non-mod-taskmgr", GetCurrentProcessId(), self);
        if (!ours) return FALSE;
        // Validate existing storage before enabling any classic-interface hooks;
        // this check opens/pins only, never creates a directory in this branch.
        if (!PinDirectory(g_storageRoot, false) || !PinDirectory(g_dir, true)) return FALSE;
        InstallTranslationLayout();
        if (Wh_GetIntSetting(L"xpStyle")) InstallXpStyle();
        return TRUE;
    }

    HMODULE kb = GetModuleHandleW(L"kernelbase.dll");
    auto target = kb ? (CreateProcessInternalW_t)GetProcAddress(kb, "CreateProcessInternalW") : nullptr;
    if (!target || !WindhawkUtils::SetFunctionHook(target, CreateProcessInternalW_Hook,
                                                   &CreateProcessInternalW_Original))
        return FALSE;
    if (!WindhawkUtils::SetFunctionHook(ShellExecuteExW, ShellExecuteExW_Hook,
                                        &ShellExecuteExW_Original))
        Wh_Log(L"ShellExecuteExW hook failed");
    if (!WindhawkUtils::SetFunctionHook(ShellExecuteW, ShellExecuteW_Hook,
                                        &ShellExecuteW_Original))
        Wh_Log(L"ShellExecuteW hook failed");
    return TRUE;
    } catch (...) {
        Wh_Log(L"[Taskmgr] C++ exception during initialization; initialization refused");
        return FALSE;
    }
}

void Wh_ModAfterInit() {
    WCHAR self[MAX_PATH];
    if (GetModuleFileNameW(nullptr, self, MAX_PATH) &&
        !_wcsicmp(PathFindFileNameW(self), L"explorer.exe")) {
        g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (g_stop) g_downloadThread = CreateThread(nullptr, 0, DownloadThread, nullptr, 0, nullptr);
    }
    StartHotkey();
}

void Wh_ModSettingsChanged() {
    StopHotkey();
    StartHotkey();
}

void Wh_ModUninit() {
    RemoveTranslationLayout();
    StopHotkey();
    if (g_stop) SetEvent(g_stop);
    if (g_downloadThread) {
        WaitForSingleObject(g_downloadThread, INFINITE);
        CloseHandle(g_downloadThread);
    }
    if (g_stop) CloseHandle(g_stop);
}
