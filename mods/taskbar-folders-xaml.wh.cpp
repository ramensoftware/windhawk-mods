// ==WindhawkMod==
// @id              taskbar-folders-xaml
// @name            Taskbar Stacks – App Folders
// @name:it-IT      Taskbar Stacks – Cartelle per le app
// @name:es-ES      Taskbar Stacks – Carpetas de aplicaciones
// @name:fr-FR      Taskbar Stacks – Dossiers d’applications
// @name:de-DE      Taskbar Stacks – App-Ordner
// @description     Keep apps together in a folder on your Windows 11 taskbar. Drag the folder between app buttons or keep your folders beside Start.
// @description:it-IT Riunisci le app in una cartella sulla barra di Windows 11. Trascinala tra le icone delle app o tieni le tue cartelle accanto a Start.
// @description:es-ES Agrupa tus aplicaciones en carpetas en la barra de Windows 11. Arrastra una carpeta entre las aplicaciones o coloca tus carpetas junto a Inicio.
// @description:fr-FR Regroupez vos applications dans la barre des tâches de Windows 11. Glissez un dossier entre les applications ou placez vos dossiers à côté de Démarrer.
// @description:de-DE Gruppiere Apps in Ordnern auf der Windows-11-Taskleiste. Ziehe einen Ordner zwischen die App-Symbole oder platziere deine Ordner neben Start.
// @version         1.0.41
// @author          mamt104
// @github          https://github.com/mamt104
// @license         MIT
// @include         explorer.exe
// @include         ShellExperienceHost.exe
// @include         ShellHost.exe
// @include         ShellAppRuntime.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -loleacc -lruntimeobject -lshell32 -lshlwapi -luuid -lgdi32 -lcomctl32 -ldwmapi -lmsimg32 -ladvapi32 -luxtheme
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Stacks – App Folders

![Office opens above the Windows taskbar and shows Word, Excel, photocraft and PowerPoint](https://raw.githubusercontent.com/mamt104/windhawk-mods/7fd7de3934585ca2095bc4442e52b0db85fd1740/guides/taskbar-folders/media/office-opens.gif)

Click a folder on the main Windows 11 taskbar to see its apps. Click a tile to launch an app or switch to an open window, depending on your settings.

On supported Windows 11 tablet layouts, the main taskbar stays expanded while a folder is open, including Add apps and search. Closing the folder restores normal taskbar behavior. This works automatically and leaves the Windows settings unchanged.

## Native Windows background

Choose **Folder design → Windows** and set **Windows background** to **Acrylic** for live blur or **Mica** for a subtle wallpaper tint. Acrylic uses the shell theme. Its background opacity defaults to 80%. Lower this value to see more through the panel. The folder menu can override the design. Both materials follow the system setting for transparency on Windows 11 build 22621 and later. Windows can switch to a solid surface in high contrast, battery saver or a remote session.

## Put the folder where you want it

![The Windhawk position menu and the taskbar preview changing together](https://raw.githubusercontent.com/mamt104/windhawk-mods/7fd7de3934585ca2095bc4442e52b0db85fd1740/guides/taskbar-folders/media/placement-feedback.gif)

This example illustrates the three positions with icons from the project and the recording. To apply a position to your own taskbar, open the mod’s **Settings**, choose **Folder position on the taskbar** and select **Save settings**.

| Setting | What happens on the main taskbar |
| --- | --- |
| **Normal taskbar order** | Drag the folder onto the left half of an app button to place it before the app, or the right half to place it after. Release when the buttons make room. |
| **Immediately left of Start** | All your folders sit together immediately before Start. |
| **Immediately right of Start** | The same group sits immediately after Start. |

![Dragging Office along the taskbar in normal taskbar order](https://raw.githubusercontent.com/mamt104/windhawk-mods/7fd7de3934585ca2095bc4442e52b0db85fd1740/guides/taskbar-folders/media/office-reorder.gif)

## Create a folder and add apps

1. Right-click **empty space on the main taskbar**. Select **Create folder…**. In **Create a taskbar folder**, enter a name such as **Office** and choose **Save**.

   ![Create folder… in the taskbar context menu](https://raw.githubusercontent.com/mamt104/windhawk-mods/7fd7de3934585ca2095bc4442e52b0db85fd1740/guides/taskbar-folders/media/create-command.png)

   *The command added to the taskbar menu, reconstructed from the mod’s English menu entry.*

2. Open the folder and click **+**. Search for an installed app and select it. **Choose from file** also accepts one or more shortcuts or executables (`.lnk`, `.url`, `.appref-ms`, `.exe`).
3. To add an app already on the taskbar, right-click **that app’s button** and choose **Move to “Office”**. The command uses your own folder name. Dragging an app button along the taskbar reorders it. Running apps keep their own taskbar buttons.

## Move shortcuts between the desktop and a folder

**From the desktop into a folder.** Drag a shortcut from the desktop or File Explorer onto the taskbar folder. You can release on its icon or pause for the panel to open and release inside. The desktop shortcut stays in place. The folder stores a copy of the shortcut.

**From a folder onto the desktop.** Open the folder and drag an app tile to an empty spot on the desktop. Release when **Place shortcut on desktop** appears. After Windows creates the shortcut, the tile leaves the folder. The app stays installed.

## Find the right command

![The English commands in the context menu of an empty taskbar folder](https://raw.githubusercontent.com/mamt104/windhawk-mods/7fd7de3934585ca2095bc4442e52b0db85fd1740/guides/taskbar-folders/media/folder-context.png)

*Right-click menu for an empty folder, reconstructed from the mod’s English menu entries. When you add apps, their names appear below Open folder.*

| Where you click | What you can do |
| --- | --- |
| Right-click the folder’s taskbar icon | **Open folder**, launch a member by name, **Add apps…**, **Rename folder…** or **Delete folder…**. The XAML menu places members after the first five under **More apps**. |
| Open the folder and click **…** | **Add apps…**, **Rename folder…**, **Appearance**, **Create folder…**, **Delete folder…** or **Search this folder**. **Undo move** appears when the last change to the apps can be undone. |
| Right-click a tile inside the folder | **Remove from folder** removes that entry. Use **Ctrl+click** to select or deselect tiles, or hold the first tile and click others. Right-click a selected tile to remove the group, or drag the selection together. |

The taskbar app menu omits its current folder from the move destinations. Drag an app to its new position. The other tiles slide out of the way and stay in order. Hold **Shift** to swap two apps instead. With the folder open, **Ctrl+F** searches inside it, **F2** renames it and **Ctrl+Z** undoes the last eligible change to its apps. With a tile focused, **Space** toggles its selection.

## Choose a design and click behavior

| Windhawk setting | Options |
| --- | --- |
| **Click on an already open app** | **Launch the app as usual** follows the shortcut. **Switch to its foremost window** looks for a matching open window when you click a tile or choose the app from the folder icon’s menu. If the matching windows are all minimized, it restores one. If it finds no match, it launches the app. |
| **Folder design** | **Windows**, **Prism**, **Nord**, **Mocha**, **Midnight OLED** or **Paper**. Change one folder under **… → Appearance**. **Use Windhawk setting** makes it follow the global choice again. |
| **Accent color** | Leave it blank for the Windows selection color and the design’s detail colors, or enter a color such as `#76B5F5` to override both. |

The folder panel keeps its animated transitions. Use the back arrow, Esc, Alt+Left or your mouse back button to return from Add apps. Click the ellipsis again to dismiss its menu. Independent folders add no placeholder to the taskbar row.

Each Windows account keeps its own folders and shortcut copies. Disabling the mod preserves their contents. For a launcher that follows a directory’s contents, see [Taskbar Mini Folders](https://windhawk.net/mods/taskbar-mini-folders). [Installation guide](https://github.com/mamt104/windhawk-mods/tree/taskbar-folders-xaml-preview/guides/taskbar-folders)

When you delete a folder, Stacks asks Windows to remove its old pin only if the shortcut identifies that folder uniquely. If its icon remains, hold Shift, right-click it and choose **Unpin from taskbar**. Updating or disabling Stacks preserves your folders and leaves Windows pins in place.

Developed together by mamt104 and ChatGPT (Codex). mamt104 designed the interactions, tested on Windows and reported the bugs that guided the fixes.

### Italiano

Riunisci le app che usi insieme sotto una sola icona. Fai clic destro su uno spazio vuoto della barra e scegli **Crea cartella…**. Trascinaci i collegamenti dal desktop o da Esplora file. Per un’app già sulla barra, fai clic destro sulla sua icona e scegli **Sposta in** con il nome della cartella. Apri la cartella e fai clic su un’app per avviarla.

Il menu dell’app sulla barra propone solo le altre cartelle come destinazioni. Trascina l’app nella posizione desiderata. Le altre scorrono mantenendo il loro ordine. Tieni premuto **Maiusc** per scambiare direttamente due app. **Ctrl+Z** annulla l’ultimo spostamento. Usa **Ctrl+clic** per selezionare o deselezionare le app e trascinale insieme. Puoi anche tenere premuta la prima e fare clic sulle altre. Trascina un’app sul desktop per crearvi un collegamento. Nelle impostazioni puoi scegliere lo stile e mettere le cartelle a sinistra o a destra di Start. Le app aperte mantengono il proprio pulsante sulla barra e hanno un puntino nella cartella.

Sulla barra principale, una cartella può prendere il posto di una delle sue app o stare accanto a Start. Con «Ordine normale», trascina la cartella sulla metà sinistra o destra dell’icona di un’app per metterla prima o dopo. Ogni account Windows conserva le proprie cartelle e copie dei collegamenti.

Dal menu **…** della cartella puoi scegliere **Aspetto**, cercare al suo interno o annullare l’ultimo spostamento disponibile. **Ctrl+F** avvia la ricerca e **F2** rinomina la cartella. Per togliere una singola app, fai clic destro sulla sua tessera e scegli **Rimuovi dalla cartella**.

In Windhawk, **Clic su un’app già aperta** permette di scegliere tra il normale avvio e il ritorno alla finestra dell’app. L’opzione vale sia per le tessere sia per le app elencate facendo clic destro sulla cartella. Un collegamento trascinato dal desktop resta anche sul desktop. Trascinando una tessera fuori dalla cartella, Windows crea il collegamento e la mod rimuove la tessera dopo l’esportazione. [Guida all’installazione e ai comandi in inglese](https://github.com/mamt104/windhawk-mods/tree/taskbar-folders-xaml-preview/guides/taskbar-folders)

Per lo sfondo nativo imposta **Design delle cartelle → Windows** e scegli **Sfondo Windows → Acrilico**. L’opacità dello sfondo acrilico parte dall’80%. Prova il 65% per vedere più colori dietro il pannello. Testo e icone mantengono la loro opacità. Mica riprende il colore del desktop. Con **… → Aspetto → Windows** puoi ripristinare lo stile della singola cartella. Servono Windows 11 22H2 o successivo e gli effetti di trasparenza attivi. In risparmio energetico, con un tema a contrasto o in una sessione remota il pannello può restare opaco.

In modalità tablet, la barra principale resta espansa mentre usi una cartella, anche in **Aggiungi app** e nella ricerca. Alla chiusura torna a seguire Windows. La funzione è automatica sulle versioni compatibili e lascia invariate le impostazioni di sistema.

Il pannello della cartella mantiene le transizioni animate. Per tornare da Aggiungi app usa la freccia in alto a sinistra, Esc, Alt+Sinistra o il tasto Indietro del mouse. Premi di nuovo i tre puntini per chiudere il menu. Le cartelle indipendenti non aggiungono segnaposti alla barra.

Quando elimini una cartella, Stacks chiede a Windows di rimuovere il suo vecchio pin solo se il collegamento identifica quella cartella in modo univoco. Se resta l’icona, tieni premuto Maiusc, fai clic destro e scegli **Rimuovi dalla barra delle applicazioni**. Quando aggiorni o disattivi Stacks, le cartelle e i pin di Windows restano al loro posto.

Progetto sviluppato insieme da mamt104 e ChatGPT (Codex). mamt104 ha progettato le interazioni, provato la mod su Windows e segnalato i bug che hanno guidato le correzioni.

### Español

Reúne las aplicaciones que usas juntas en un solo icono. Haz clic derecho en un espacio vacío de la barra y elige **Crear carpeta…**. Arrastra accesos directos desde el escritorio o el Explorador de archivos. Para una aplicación que ya está en la barra, haz clic derecho en su icono y elige **Mover a** con el nombre de la carpeta. Abre la carpeta y haz clic en una aplicación para iniciarla.

Arrastra las aplicaciones para ordenarlas. Para mover varias, mantén pulsada la primera y haz clic en las demás. Arrastra una al escritorio para crear un acceso directo. En los ajustes puedes elegir el diseño y colocar las carpetas a la izquierda o a la derecha de Inicio. Las aplicaciones abiertas mantienen su botón en la barra y muestran un punto en la carpeta.

En la barra de tareas principal, una carpeta puede ocupar el lugar de una de sus aplicaciones o situarse junto a Inicio. En el orden normal, arrastra la carpeta a la mitad izquierda o derecha del icono de una aplicación para colocarla antes o después. Cada cuenta de Windows conserva sus propias carpetas y copias de los accesos directos.

Al eliminar una carpeta, Stacks pide a Windows que retire su antiguo icono anclado solo si el acceso directo identifica esa carpeta de forma inequívoca. Si el icono permanece, mantén pulsada Mayús, haz clic derecho y elige **Desanclar de la barra de tareas**. Al actualizar o desactivar Stacks se conservan las carpetas y los iconos anclados de Windows.

Proyecto desarrollado por mamt104 y ChatGPT (Codex). mamt104 diseñó las interacciones, probó la mod en Windows y comunicó los fallos que guiaron las correcciones.

### Français

Regroupez les applications que vous utilisez ensemble sous une seule icône. Faites un clic droit sur un espace vide de la barre des tâches et choisissez **Créer un dossier…**. Glissez-y des raccourcis depuis le bureau ou l’Explorateur de fichiers. Pour une application déjà dans la barre, faites un clic droit sur son icône et choisissez **Déplacer vers** avec le nom du dossier. Ouvrez le dossier et cliquez sur une application pour la lancer.

Faites glisser les applications pour les réorganiser. Pour en déplacer plusieurs, maintenez le bouton enfoncé sur la première, puis cliquez sur les autres. Glissez une application sur le bureau pour y placer un raccourci. Les paramètres permettent de choisir l’apparence des dossiers et de les placer de part et d’autre de Démarrer. Une application ouverte conserve son bouton dans la barre et porte un point dans le dossier.

Dans la barre des tâches principale, un dossier peut prendre la place de l’une de ses applications ou se placer à côté de Démarrer. En ordre normal, faites glisser le dossier sur la moitié gauche ou droite de l’icône d’une application pour le placer avant ou après. Chaque compte Windows conserve ses propres dossiers et copies des raccourcis.

Quand vous supprimez un dossier, Stacks demande à Windows de retirer son ancienne icône épinglée uniquement si le raccourci identifie ce dossier sans ambiguïté. Si l’icône reste épinglée, maintenez Maj enfoncée, faites un clic droit et choisissez **Désépingler de la barre des tâches**. Les mises à jour et la désactivation de Stacks préservent vos dossiers et les icônes épinglées de Windows.

Projet développé par mamt104 et ChatGPT (Codex). mamt104 a conçu les interactions, testé le mod sous Windows et signalé les bugs qui ont guidé les corrections.

### Deutsch

Fassen Sie häufig gemeinsam genutzte Apps unter einem Symbol zusammen. Klicken Sie mit der rechten Maustaste auf eine freie Stelle der Taskleiste und wählen Sie **Ordner erstellen…**. Ziehen Sie Verknüpfungen vom Desktop oder aus dem Datei-Explorer auf den Ordner. Ist eine App bereits in der Taskleiste, klicken Sie mit der rechten Maustaste auf ihr Symbol und wählen Sie den Eintrag mit dem gewünschten Ordnernamen. Öffnen Sie den Ordner und klicken Sie auf eine App, um sie zu starten.

Ziehen Sie Apps, um sie zu sortieren. Um mehrere zu verschieben, halten Sie die erste kurz gedrückt und klicken Sie dann auf die weiteren Apps. Ziehen Sie eine App auf den Desktop, um dort eine Verknüpfung anzulegen. In den Einstellungen wählen Sie das Design und die Position links oder rechts von Start. Geöffnete Apps behalten ihre Schaltfläche in der Taskleiste und sind im Ordner mit einem Punkt markiert.

Auf der Haupttaskleiste kann ein Ordner den Platz einer seiner Apps einnehmen oder neben Start stehen. Ziehen Sie den Ordner in der normalen Reihenfolge auf die linke oder rechte Hälfte eines App-Symbols, um ihn davor oder dahinter zu platzieren. Jedes Windows-Konto behält seine eigenen Ordner und Kopien der Verknüpfungen.

Beim Löschen eines Ordners bittet Stacks Windows nur dann, dessen früher angeheftetes Symbol zu lösen, wenn die Verknüpfung den Ordner eindeutig identifiziert. Bleibt das Symbol angeheftet, halten Sie die Umschalttaste gedrückt, klicken Sie mit der rechten Maustaste darauf und wählen Sie **Von Taskleiste lösen**. Beim Aktualisieren oder Deaktivieren von Stacks bleiben Ihre Ordner und die angehefteten Windows-Symbole erhalten.

Gemeinsam entwickelt von mamt104 und ChatGPT (Codex). mamt104 hat die Bedienung entworfen, die Mod unter Windows getestet und Fehler gemeldet, die anschließend behoben wurden.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- runningAppClick: launch
  $name: Click on an already open app
  $options:
  - launch: Launch the app as usual
  - activate: Switch to its foremost window
  $name:it-IT: Clic su un’app già aperta
  $options:it-IT:
  - launch: Avvia l’app come al solito
  - activate: Porta in primo piano la sua finestra più recente
  $name:es-ES: Clic en una aplicación abierta
  $options:es-ES:
  - launch: Iniciar la aplicación como siempre
  - activate: Mostrar su ventana en primer plano
  $name:fr-FR: Clic sur une application ouverte
  $options:fr-FR:
  - launch: Lancer l’application comme d’habitude
  - activate: Afficher sa fenêtre de premier plan
  $name:de-DE: Klick auf eine bereits geöffnete App
  $options:de-DE:
  - launch: App wie gewohnt starten
  - activate: Zum vordersten Fenster der App wechseln
- folderPlacement: normal
  $name: Folder position on the taskbar
  $description: "In normal order, drag the folder to the left or right half of an app button to place it on that side."
  $options:
  - normal: Normal taskbar order
  - left: Immediately left of Start
  - right: Immediately right of Start
  $name:it-IT: Posizione delle cartelle sulla barra
  $description:it-IT: "Nell’ordine normale, trascina la cartella sulla metà sinistra o destra dell’icona di un’app per metterla da quel lato."
  $options:it-IT:
  - normal: Ordine normale della barra
  - left: Subito a sinistra di Start
  - right: Subito a destra di Start
  $name:es-ES: Posición de las carpetas en la barra
  $description:es-ES: "En el orden normal, arrastra la carpeta a la mitad izquierda o derecha del botón de una aplicación para colocarla en ese lado."
  $options:es-ES:
  - normal: Orden normal de la barra
  - left: A la izquierda de Inicio
  - right: A la derecha de Inicio
  $name:fr-FR: Position des dossiers dans la barre
  $description:fr-FR: "Dans l’ordre habituel, déposez le dossier sur la moitié gauche ou droite du bouton d’une application pour le placer de ce côté."
  $options:fr-FR:
  - normal: Ordre habituel de la barre
  - left: À gauche de Démarrer
  - right: À droite de Démarrer
  $name:de-DE: Ordnerposition auf der Taskleiste
  $description:de-DE: "Ziehen Sie den Ordner in der normalen Reihenfolge auf die linke oder rechte Hälfte einer App-Schaltfläche, um ihn auf dieser Seite zu platzieren."
  $options:de-DE:
  - normal: Normale Reihenfolge der Taskleiste
  - left: Links neben Start
  - right: Rechts neben Start
- panelPreset: windows
  $name: Folder design
  $description: "The Windows design follows Transparency effects in Windows. Choose Appearance in a folder's menu to change its design."
  $options:
  - windows: Windows
  - prism: Prism
  - nord: Nord
  - mocha: Mocha
  - oled: Midnight OLED
  - paper: Paper
  $name:it-IT: Design delle cartelle
  $description:it-IT: "Lo stile Windows segue gli effetti di trasparenza del sistema. Puoi cambiare stile dal menu Aspetto di ogni cartella."
  $options:it-IT:
  - windows: Windows
  - prism: Prisma
  - nord: Nord
  - mocha: Mocha
  - oled: Mezzanotte OLED
  - paper: Carta
  $name:es-ES: Diseño de las carpetas
  $description:es-ES: "El diseño Windows sigue los efectos de transparencia del sistema. Puedes cambiar el diseño en el menú Apariencia de cada carpeta."
  $options:es-ES:
  - windows: Windows
  - prism: Prisma
  - nord: Nord
  - mocha: Mocha
  - oled: Medianoche OLED
  - paper: Papel
  $name:fr-FR: Style des dossiers
  $description:fr-FR: "Le style Windows suit les effets de transparence du système. Le menu Apparence de chaque dossier permet de changer de style."
  $options:fr-FR:
  - windows: Windows
  - prism: Prisme
  - nord: Nord
  - mocha: Mocha
  - oled: Minuit OLED
  - paper: Papier
  $name:de-DE: Ordnerdesign
  $description:de-DE: "Das Windows-Design übernimmt die Transparenzeffekte des Systems. Im Menü Darstellung lässt sich das Design jedes Ordners ändern."
  $options:de-DE:
  - windows: Windows
  - prism: Prisma
  - nord: Nord
  - mocha: Mocha
  - oled: Mitternacht OLED
  - paper: Papier
- windowsMaterial: acrylic
  $name: Windows background
  $description: "For the Windows design on Windows 11 22H2 or later. Acrylic blurs what is behind the panel. Mica uses the desktop wallpaper. Both respect Transparency effects."
  $options:
  - acrylic: Acrylic
  - mica: Mica
  - solid: Solid
  $name:it-IT: Sfondo Windows
  $description:it-IT: "Con lo stile Windows, Acrilico sfoca quello che c’è dietro la cartella. Mica usa lo sfondo del desktop. Entrambi seguono gli effetti di trasparenza da Windows 11 22H2."
  $options:it-IT:
  - acrylic: Acrilico
  - mica: Mica
  - solid: Opaco
  $name:es-ES: Fondo de Windows
  $description:es-ES: "Con el diseño Windows, Acrílico desenfoca el contenido detrás de la carpeta y Mica usa el fondo del escritorio. Requiere Windows 11 22H2 o posterior."
  $options:es-ES:
  - acrylic: Acrílico
  - mica: Mica
  - solid: Opaco
  $name:fr-FR: Arrière-plan Windows
  $description:fr-FR: "Avec le style Windows, Acrylique floute le contenu derrière le dossier et Mica utilise le fond d’écran. Nécessite Windows 11 22H2 ou une version ultérieure."
  $options:fr-FR:
  - acrylic: Acrylique
  - mica: Mica
  - solid: Opaque
  $name:de-DE: Windows-Hintergrund
  $description:de-DE: "Im Windows-Design zeichnet Acryl den Hintergrund des Ordners weich. Mica nutzt das Desktopbild. Erfordert Windows 11 22H2 oder neuer."
  $options:de-DE:
  - acrylic: Acryl
  - mica: Mica
  - solid: Deckend
- acrylicOpacity: 80
  $name: Acrylic background opacity (%)
  $description: "20 to 95. At 80 the tint follows the Windows acrylic window preset. Lower values show more of the blurred background. Text and icons are unaffected."
  $name:it-IT: Opacità dello sfondo acrilico (%)
  $description:it-IT: "Da 20 a 95. Il valore di partenza è 80. Abbassalo per vedere di più lo sfondo sfocato. Testo e icone restano nitidi."
  $name:es-ES: Opacidad del fondo acrílico (%)
  $description:es-ES: "De 20 a 95. El valor inicial es 80. Redúcelo para ver más del fondo desenfocado. El texto y los iconos conservan su opacidad."
  $name:fr-FR: Opacité du fond acrylique (%)
  $description:fr-FR: "De 20 à 95. La valeur initiale est 80. Réduisez-la pour voir davantage l’arrière-plan flouté. Le texte et les icônes restent nets."
  $name:de-DE: Deckkraft des Acryl-Hintergrunds (%)
  $description:de-DE: "20 bis 95. Standardwert 80. Niedrigere Werte lassen mehr vom unscharfen Hintergrund durchscheinen. Text und Symbole bleiben unverändert."
- panelAccent: ""
  $name: Accent color
  $description: "Selection follows the Windows accent. Other details use the folder design. Enter a color such as #76B5F5 to override both."
  $name:it-IT: Colore di accento
  $description:it-IT: "La selezione segue il colore di Windows. Gli altri dettagli usano il colore del design. Inserisci un colore come #76B5F5 per personalizzare entrambi."
  $name:es-ES: Color de énfasis
  $description:es-ES: "La selección usa el color de Windows. Los demás detalles usan el color del diseño. Introduce un color como #76B5F5 para personalizar ambos."
  $name:fr-FR: Couleur d’accentuation
  $description:fr-FR: "La sélection suit la couleur de Windows. Les autres détails utilisent celle du style. Saisissez une couleur comme #76B5F5 pour personnaliser les deux."
  $name:de-DE: Akzentfarbe
  $description:de-DE: "Die Auswahl verwendet die Windows-Akzentfarbe. Andere Details folgen dem Ordnerdesign. Mit einer Farbe wie #76B5F5 lassen sich beide anpassen."
*/
// ==/WindhawkModSettings==

#include <appmodel.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <exdisp.h>
#include <ole2.h>
#include <oleacc.h>
#include <propkey.h>
#include <robuffer.h>
#include <sddl.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <shobjidl.h>
#include <uiautomation.h>
#include <uiviewsettingsinterop.h>
#include <windhawk_utils.h>
#include <windowsx.h>
#include <array>
#include <bit>
#include <chrono>
#include <cmath>

// Composited grid painting. Bit 0 caches the pixels, bit 1 limits alpha work to dirty areas.
#ifndef TSAC_MODE
#define TSAC_MODE 3
#endif
#ifndef TSAC_LOG
#define TSAC_LOG 0
#endif
#ifndef TSAC_VERIFY
#define TSAC_VERIFY 0
#endif
static_assert(TSAC_MODE >= 0 && TSAC_MODE <= 3);
#include <condition_variable>
#include <thread>
#undef GetCurrentTime
#include <strsafe.h>
#define WH_WINRT_WINUI2
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Windows.ApplicationModel.DataTransfer.h>
#include <winrt/Windows.Data.Json.h>
#include <winrt/Windows.Devices.Input.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.Storage.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Data.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.h>
#include <algorithm>
#include <atomic>
#include <deque>
#include <filesystem>
#include <fstream>
#include <functional>
#include <limits>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace fs = std::filesystem;
namespace W = winrt::Windows;
namespace X = W::UI::Xaml;
namespace C = X::Controls;
namespace M = X::Media;
namespace I = X::Input;
namespace F = W::Foundation;
namespace J = W::Data::Json;
namespace Data = W::ApplicationModel::DataTransfer;
using C::Button;
using C::TextBlock;
using std::wstring;
using winrt::com_ptr;
using winrt::hstring;
using X::FrameworkElement;

enum class UiLanguage : size_t { English, Italian, Spanish, French, German };
static std::optional<UiLanguage> languageForTag(std::wstring_view tag) {
    auto base = tag.substr(0, tag.find_first_of(L"-_"));
    if (base.size() != 2)
        return {};
    auto lower = [](wchar_t c) {
        return c >= L'A' && c <= L'Z' ? wchar_t(c + (L'a' - L'A')) : c;
    };
    const wchar_t a = lower(base[0]), b = lower(base[1]);
    if (a == L'e' && b == L'n')
        return UiLanguage::English;
    if (a == L'i' && b == L't')
        return UiLanguage::Italian;
    if (a == L'e' && b == L's')
        return UiLanguage::Spanish;
    if (a == L'f' && b == L'r')
        return UiLanguage::French;
    if (a == L'd' && b == L'e')
        return UiLanguage::German;
    return {};
}
static UiLanguage userLanguage() {
    ULONG count = 0, size = 0;
    if (GetUserPreferredUILanguages(MUI_LANGUAGE_NAME, &count, nullptr,
                                    &size) &&
        size) {
        std::vector<wchar_t> names(size);
        if (GetUserPreferredUILanguages(MUI_LANGUAGE_NAME, &count, names.data(),
                                        &size)) {
            for (PCWSTR p = names.data(); *p; p += wcslen(p) + 1)
                if (auto lang = languageForTag(p))
                    return *lang;
        }
    }
    wchar_t tag[LOCALE_NAME_MAX_LENGTH]{};
    if (LCIDToLocaleName(MAKELCID(GetUserDefaultUILanguage(), SORT_DEFAULT),
                         tag, ARRAYSIZE(tag), 0))
        if (auto lang = languageForTag(tag))
            return *lang;
    return UiLanguage::English;
}

enum class UiString : size_t {
    Title,
    ConfigUnreadable,
    RestoreBackupPrompt,
    RestoreBackupFailed,
    StorageUnavailable,
    SaveFailed,
    FoldersChanged,
    StorageBusy,
    Save,
    Cancel,
    CreateTitle,
    FromFile,
    AddAppsMenu,
    RenameMenu,
    CreateMenu,
    RemoveMenu,
    MoveNamed,
    RenameTitle,
    RemovePrompt,
    RemoveApp,
    RemoveSelected,
    SearchInstalled,
    SearchHint,
    PreviousPage,
    NextPage,
    PageOf,
    AddTo,
    Back,
    Options,
    AddApps,
    Empty,
    TypeOrBrowse,
    Searching,
    NoCatalog,
    NoResults,
    SearchFailed,
    NoUsableFile,
    PickerFailed,
    BrokenShortcut,
    Apps,
    UnpinManually,
    AppMissing,
    Appearance,
    FindInFolder,
    UndoMove,
    OpenFolder,
    MoreApps,
    DropDesktop,
    DropDirectory,
    ExportFailed,
    Count
};
static constexpr PCWSTR
    strings[]
           [5] = {
               {L"Taskbar Folders", L"Cartelle nella taskbar",
                L"Carpetas en la barra de tareas",
                L"Dossiers dans la barre des tâches",
                L"Ordner in der Taskleiste"},  // Title
               {L"Couldn’t read the folder configuration. Check these files "
                L"before changing your folders.\n\n{0}\n{0}.bak",
                L"Impossibile leggere la configurazione delle cartelle. "
                L"Controlla questi file prima di modificare le "
                L"cartelle.\n\n{0}\n{0}.bak",
                L"No se pudo leer la configuración de las carpetas. Revisa "
                L"estos archivos antes de modificar las "
                L"carpetas.\n\n{0}\n{0}.bak",
                L"Impossible de lire la configuration des dossiers. Vérifiez "
                L"ces fichiers avant de modifier vos dossiers.\n\n{0}\n{0}.bak",
                L"Die Ordnerkonfiguration konnte nicht gelesen werden. Prüfen "
                L"Sie diese Dateien, bevor Sie Ihre Ordner "
                L"ändern.\n\n{0}\n{0}.bak"},  // ConfigUnreadable
               {L"folders.json is damaged. Restore your folders from the valid backup? The damaged file will be kept as folders.corrupt-*.json.",
                L"folders.json è danneggiato. Ripristinare le cartelle dal backup valido? Il file danneggiato sarà conservato come folders.corrupt-*.json.",
                L"folders.json está dañado. ¿Restaurar las carpetas desde la copia válida? El archivo dañado se guardará como folders.corrupt-*.json.",
                L"folders.json est endommagé. Restaurer les dossiers depuis la sauvegarde valide ? Le fichier endommagé sera conservé sous le nom folders.corrupt-*.json.",
                L"folders.json ist beschädigt. Ordner aus der gültigen Sicherung wiederherstellen? Die beschädigte Datei bleibt als folders.corrupt-*.json erhalten."},
               {L"Couldn’t restore the folder configuration. Check the files and try again.",
                L"Impossibile ripristinare le cartelle. Controlla i file e riprova.",
                L"No se pudieron restaurar las carpetas. Revisa los archivos e inténtalo de nuevo.",
                L"Impossible de restaurer les dossiers. Vérifiez les fichiers et réessayez.",
                L"Die Ordner konnten nicht wiederhergestellt werden. Prüfen Sie die Dateien und versuchen Sie es erneut."},
               {L"Windhawk’s mod storage is unavailable. Folder changes are "
                L"disabled.",
                L"L’archivio della mod di Windhawk non è disponibile. Le "
                L"modifiche alle cartelle sono disattivate.",
                L"El almacenamiento de la mod en Windhawk no está disponible. "
                L"Los cambios en las carpetas están desactivados.",
                L"Le stockage du mod dans Windhawk est indisponible. La "
                L"modification des dossiers est désactivée.",
                L"Der Mod-Speicher von Windhawk ist nicht verfügbar. "
                L"Ordneränderungen sind deaktiviert."},  // StorageUnavailable
               {L"Windows couldn’t save the change. Your previous folders are "
                L"still active.",
                L"Windows non ha salvato la modifica. Le cartelle precedenti "
                L"sono ancora attive.",
                L"Windows no ha podido guardar el cambio. Se conservan las "
                L"carpetas anteriores.",
                L"Windows n’a pas pu enregistrer la modification. Vos dossiers "
                L"précédents sont toujours disponibles.",
                L"Windows konnte die Änderung nicht speichern. Ihre bisherigen "
                L"Ordner sind weiterhin verfügbar."},  // SaveFailed
               {L"The saved folders changed. Review the updated folders and try again.",
                L"Le cartelle salvate sono cambiate. Controlla le cartelle aggiornate e riprova.",
                L"Las carpetas guardadas han cambiado. Revisa las carpetas actualizadas y vuelve a intentarlo.",
                L"Les dossiers enregistrés ont changé. Vérifiez les dossiers actualisés et réessayez.",
                L"Die gespeicherten Ordner wurden geändert. Prüfen Sie die aktualisierten Ordner und versuchen Sie es erneut."},
               {L"Another session is saving your folders. Try again shortly.",
                L"Un’altra sessione sta salvando le cartelle. Riprova tra poco.",
                L"Otra sesión está guardando tus carpetas. Vuelve a intentarlo en un momento.",
                L"Une autre session enregistre les dossiers. Réessayez dans un instant.",
                L"Eine andere Sitzung speichert die Ordner. Versuchen Sie es gleich noch einmal."},
               {L"Save", L"Salva", L"Guardar", L"Enregistrer",
                L"Speichern"},  // Save
               {L"Cancel", L"Annulla", L"Cancelar", L"Annuler",
                L"Abbrechen"},  // Cancel
               {L"Create a taskbar folder", L"Crea cartella nella taskbar",
                L"Crear una carpeta en la barra de tareas",
                L"Créer un dossier dans la barre des tâches",
                L"Taskleistenordner erstellen"},  // CreateTitle
               {L"Choose from file", L"Scegli da file", L"Elegir un archivo",
                L"Choisir un fichier", L"Datei auswählen"},  // FromFile
               {L"Add apps…", L"Aggiungi app…", L"Añadir aplicaciones…",
                L"Ajouter des applications…",
                L"Apps hinzufügen…"},  // AddAppsMenu
               {L"Rename folder…", L"Rinomina cartella…",
                L"Cambiar nombre de carpeta…", L"Renommer le dossier…",
                L"Ordner umbenennen…"},  // RenameMenu
               {L"Create folder…", L"Crea cartella…", L"Crear carpeta…",
                L"Créer un dossier…", L"Ordner erstellen…"},  // CreateMenu
               {L"Delete folder…", L"Elimina cartella…", L"Eliminar carpeta…",
                L"Supprimer le dossier…", L"Ordner löschen…"},  // RemoveMenu
               {L"Move to “{0}”", L"Sposta in «{0}»", L"Mover a «{0}»",
                L"Déplacer vers «\u00A0{0}\u00A0»",
                L"Nach „{0}“ verschieben"},  // MoveNamed
               {L"Rename folder", L"Rinomina cartella",
                L"Cambiar nombre de carpeta", L"Renommer le dossier",
                L"Ordner umbenennen"},  // RenameTitle
               {L"Delete this folder? Its apps and their original shortcuts "
                L"will remain available.",
                L"Eliminare questa cartella? Le app e i loro collegamenti "
                L"originali resteranno disponibili.",
                L"¿Eliminar esta carpeta? Sus aplicaciones y sus accesos "
                L"directos originales seguirán disponibles.",
                L"Supprimer ce dossier\u00A0? Ses applications et leurs raccourcis "
                L"d’origine resteront disponibles.",
                L"Diesen Ordner löschen? Seine Apps und ihre ursprünglichen "
                L"Verknüpfungen bleiben verfügbar."},  // RemovePrompt
               {L"Remove from folder", L"Rimuovi dalla cartella",
                L"Quitar de la carpeta", L"Retirer du dossier",
                L"Aus Ordner entfernen"},  // RemoveApp
               {L"Remove {0} apps from folder",
                L"Rimuovi {0} app dalla cartella",
                L"Quitar {0} aplicaciones de la carpeta",
                L"Retirer {0} applications du dossier",
                L"{0} Apps aus dem Ordner entfernen"},
               {L"Search installed apps", L"Cerca app installate",
                L"Buscar aplicaciones instaladas",
                L"Rechercher des applications installées",
                L"Installierte Apps suchen"},  // SearchInstalled
               {L"Search for an installed app", L"Cerca un’app installata",
                L"Busca una aplicación instalada",
                L"Rechercher une application installée",
                L"Eine installierte App suchen"},  // SearchHint
               {L"Previous page", L"Pagina precedente", L"Página anterior",
                L"Page précédente", L"Vorherige Seite"},  // PreviousPage
               {L"Next page", L"Pagina successiva", L"Página siguiente",
                L"Page suivante", L"Nächste Seite"},  // NextPage
               {L"Page {0} of {1}", L"Pagina {0} di {1}", L"Página {0} de {1}",
                L"Page {0} sur {1}", L"Seite {0} von {1}"},  // PageOf
               {L"Add to {0}", L"Aggiungi a {0}", L"Añadir a {0}",
                L"Ajouter à {0}", L"Zu „{0}“ hinzufügen"},              // AddTo
               {L"Back", L"Indietro", L"Atrás", L"Retour", L"Zurück"},  // Back
               {L"More options", L"Altre opzioni", L"Más opciones",
                L"Autres options", L"Weitere Optionen"},  // Options
               {L"Add apps", L"Aggiungi app", L"Añadir aplicaciones",
                L"Ajouter des applications", L"Apps hinzufügen"},  // AddApps
               {L"Empty folder", L"Cartella vuota", L"Carpeta vacía",
                L"Dossier vide", L"Leerer Ordner"},  // Empty
               {L"Search for an app or choose a file",
                L"Cerca un’app o scegli un file",
                L"Busca una aplicación o elige un archivo",
                L"Recherchez une application ou choisissez un fichier",
                L"App suchen oder Datei auswählen"},  // TypeOrBrowse
               {L"Searching installed apps…", L"Ricerca delle app installate…",
                L"Buscando aplicaciones instaladas…",
                L"Recherche des applications installées…",
                L"Installierte Apps werden gesucht…"},  // Searching
               {L"App list unavailable. You can still choose a file.",
                L"Catalogo non disponibile. Puoi scegliere un file.",
                L"La lista de aplicaciones no está disponible. Puedes elegir "
                L"un archivo.",
                L"La liste des applications est indisponible. Vous pouvez "
                L"choisir un fichier.",
                L"Die App-Liste ist nicht verfügbar. Sie können eine Datei "
                L"auswählen."},  // NoCatalog
               {L"No apps found", L"Nessuna app trovata",
                L"No se han encontrado aplicaciones",
                L"Aucune application trouvée",
                L"Keine Apps gefunden"},  // NoResults
               {L"Couldn’t open app search.",
                L"Impossibile aprire la ricerca delle app.",
                L"No se ha podido abrir la búsqueda de aplicaciones.",
                L"Impossible d’ouvrir la recherche d’applications.",
                L"Die App-Suche konnte nicht geöffnet werden."},  // SearchFailed
               {
                   L"The selection contains no usable app or shortcut.",
                   L"La selezione non contiene un’app o un collegamento "
                   L"utilizzabile.",
                   L"La selección no contiene aplicaciones ni accesos directos "
                   L"válidos.",
                   L"La sélection ne contient aucune application ni aucun "
                   L"raccourci utilisable.",
                   L"Die Auswahl enthält keine verwendbare App oder "
                   L"Verknüpfung."},  // NoUsableFile
               {L"Windows couldn’t open the file picker.",
                L"Windows non ha potuto creare la finestra dei file.",
                L"Windows no ha podido abrir el selector de archivos.",
                L"Windows n’a pas pu ouvrir le sélecteur de fichiers.",
                L"Windows konnte die Dateiauswahl nicht öffnen."},  // PickerFailed
               {L"Shortcut unavailable. Check that the app is still installed.",
                L"Collegamento non disponibile. Controlla che l’app sia ancora "
                L"installata.",
                L"Acceso directo no disponible. Comprueba que la aplicación "
                L"sigue instalada.",
                L"Raccourci indisponible. Vérifiez que l’application est "
                L"toujours installée.",
                L"Verknüpfung nicht verfügbar. Prüfen Sie, ob die App noch "
                L"installiert ist."},  // BrokenShortcut
               {L"Applications", L"Applicazioni", L"Aplicaciones",
                L"Applications", L"Anwendungen"},  // Apps
               {L"If the old icon remains, hold Shift, right-click it and choose “Unpin from taskbar”.",
                L"Se resta la vecchia icona, tieni premuto Maiusc, fai clic destro e scegli «Rimuovi dalla barra delle applicazioni».",
                L"Si queda el icono anterior, mantén pulsada Mayús, haz clic derecho y elige «Desanclar de la barra de tareas».",
                L"Si l’ancienne icône reste épinglée, maintenez Maj enfoncée, faites un clic droit et choisissez «Désépingler de la barre des tâches».",
                L"Bleibt das alte Symbol angeheftet, halten Sie die Umschalttaste gedrückt, klicken Sie mit der rechten Maustaste darauf und wählen Sie „Von Taskleiste lösen“."},  // UnpinManually
               {
                   L"Windows couldn’t find the shortcut for this app.",
                   L"Windows non ha trovato il collegamento di questa app.",
                   L"Windows no ha encontrado el acceso directo de esta "
                   L"aplicación.",
                   L"Windows n’a pas trouvé le raccourci de cette application.",
                   L"Windows konnte die Verknüpfung für diese App nicht "
                   L"finden."},  // AppMissing
               {L"Appearance", L"Aspetto", L"Apariencia", L"Apparence",
                L"Darstellung"},
               {L"Search this folder", L"Cerca in questa cartella",
                L"Buscar en esta carpeta", L"Rechercher dans ce dossier",
                L"Diesen Ordner durchsuchen"},
               {L"Undo move", L"Annulla spostamento", L"Deshacer movimiento",
                L"Annuler le déplacement", L"Verschieben rückgängig machen"},
               {L"Open folder", L"Apri cartella", L"Abrir carpeta",
                L"Ouvrir le dossier", L"Ordner öffnen"},
               {L"More apps", L"Altre app", L"Más aplicaciones",
                L"Autres applications", L"Weitere Apps"},
               {L"Place shortcut on desktop",
                L"Metti il collegamento sul desktop",
                L"Colocar acceso directo en el escritorio",
                L"Placer le raccourci sur le bureau",
                L"Verknüpfung auf dem Desktop ablegen"},
               {L"Place shortcut in this folder",
                L"Metti il collegamento in questa cartella",
                L"Colocar acceso directo en esta carpeta",
                L"Placer le raccourci dans ce dossier",
                L"Verknüpfung in diesem Ordner ablegen"},
               {L"Windows couldn’t place every shortcut here. The remaining "
                L"apps are still in your taskbar folder.",
                L"Windows non ha potuto salvare tutti i collegamenti qui. Le "
                L"app rimaste sono ancora nella cartella della barra.",
                L"Windows no pudo guardar todos los accesos directos aquí. Las "
                L"aplicaciones restantes siguen en la carpeta de la barra.",
                L"Windows n’a pas pu enregistrer tous les raccourcis ici. Les "
                L"applications restantes sont dans le dossier de la barre.",
                L"Windows konnte hier nicht alle Verknüpfungen ablegen. Die "
                L"übrigen Apps befinden sich weiterhin im Taskleistenordner."},
};
static_assert(std::size(strings) == static_cast<size_t>(UiString::Count));
static PCWSTR uiText(UiString id) {
    static const auto language = userLanguage();
    return strings[static_cast<size_t>(id)][static_cast<size_t>(language)];
}
static wstring formatUi(UiString id,
                        std::wstring_view first,
                        std::wstring_view second = {}) {
    std::wstring_view text = uiText(id);
    wstring out;
    out.reserve(text.size() + first.size() + second.size());
    for (size_t i = 0; i < text.size();) {
        if (text[i] == L'{' && i + 2 < text.size() && text[i + 2] == L'}' &&
            (text[i + 1] == L'0' || text[i + 1] == L'1')) {
            out.append(text[i + 1] == L'0' ? first : second);
            i += 3;
        } else
            out.push_back(text[i++]);
    }
    return out;
}

static bool equal(const wstring& a, const wstring& b) {
    return !_wcsicmp(a.c_str(), b.c_str());
}
static bool prefix(const wstring& s, const wchar_t* p) {
    return !_wcsnicmp(s.c_str(), p, wcslen(p));
}
static wstring guid() {
    GUID id{};
    winrt::check_hresult(CoCreateGuid(&id));
    wchar_t s[40];
    StringFromGUID2(id, s, 40);
    return s;
}
struct App {
    wstring id, name, target;
    bool groupTaskbarButton = true;
    wstring savedShortcut{};
    bool operator==(const App&) const = default;
};
enum class FolderStyle : uint32_t {
    Inherit,
    Windows,
    Prism,
    Nord,
    Mocha,
    Oled,
    Paper,
    Count
};
struct StyleLabel {
    PCWSTR key;
    std::array<PCWSTR, 5> names;
};
static constexpr StyleLabel styleLabels[] = {
    {L"inherit",
     {L"Use Windhawk setting", L"Usa le impostazioni di Windhawk",
      L"Usar el ajuste de Windhawk", L"Utiliser le réglage de Windhawk",
      L"Windhawk-Einstellung verwenden"}},
    {L"windows", {L"Windows", L"Windows", L"Windows", L"Windows", L"Windows"}},
    {L"prism", {L"Prism", L"Prisma", L"Prisma", L"Prisme", L"Prisma"}},
    {L"nord", {L"Nord", L"Nord", L"Nord", L"Nord", L"Nord"}},
    {L"mocha", {L"Mocha", L"Mocha", L"Mocha", L"Mocha", L"Mocha"}},
    {L"oled",
     {L"Midnight OLED", L"Mezzanotte OLED", L"Medianoche OLED", L"Minuit OLED",
      L"Mitternacht OLED"}},
    {L"paper", {L"Paper", L"Carta", L"Papel", L"Papier", L"Papier"}},
};
static_assert(std::size(styleLabels) ==
              static_cast<size_t>(FolderStyle::Count));
static FolderStyle parseStyle(std::wstring_view key, FolderStyle fallback) {
    for (size_t i = 0; i < std::size(styleLabels); ++i)
        if (key == styleLabels[i].key)
            return static_cast<FolderStyle>(i);
    return fallback;
}
static COLORREF parseAccent(std::wstring_view text) {
    if (text.starts_with(L'#'))
        text.remove_prefix(1);
    if (text.size() != 6)
        return CLR_INVALID;
    unsigned value = 0;
    for (wchar_t c : text) {
        unsigned digit;
        if (c >= L'0' && c <= L'9')
            digit = c - L'0';
        else if (c >= L'a' && c <= L'f')
            digit = c - L'a' + 10;
        else if (c >= L'A' && c <= L'F')
            digit = c - L'A' + 10;
        else
            return CLR_INVALID;
        value = (value << 4) | digit;
    }
    return RGB(value >> 16, (value >> 8) & 255, value & 255);
}
struct AppearanceSettings {
    FolderStyle preset = FolderStyle::Windows;
    COLORREF accent = CLR_INVALID;
    bool operator==(const AppearanceSettings&) const = default;
};
// These are local preferences. Never pass them directly to DWM. Its
// transient-window material chooses the brightest variant of acrylic.
enum class PanelMaterial { Solid, Mica, Acrylic };
static constexpr BYTE normalizeTintOpacity(int value) {
    return static_cast<BYTE>(value <= 0 ? 80 : std::clamp(value, 20, 95));
}
static std::atomic<PanelMaterial> windowsMaterial{PanelMaterial::Acrylic};
static std::atomic<BYTE> acrylicOpacity{80};
static std::atomic<AppearanceSettings> appearanceSettings{AppearanceSettings{}};
enum class FolderPlacement { Normal, LeftOfStart, RightOfStart };
static std::atomic<FolderPlacement> folderPlacement = FolderPlacement::Normal;
static std::atomic<bool> preferOpenWindow = false;
static void readAppearanceSettings() {
    auto position = WindhawkUtils::StringSetting::make(L"folderPlacement");
    folderPlacement.store(position.get() && equal(position.get(), L"left")
                              ? FolderPlacement::LeftOfStart
                          : position.get() && equal(position.get(), L"right")
                              ? FolderPlacement::RightOfStart
                              : FolderPlacement::Normal);
    auto click = WindhawkUtils::StringSetting::make(L"runningAppClick");
    preferOpenWindow.store(click.get() && equal(click.get(), L"activate"));
    acrylicOpacity.store(normalizeTintOpacity(Wh_GetIntSetting(L"acrylicOpacity")));
    auto material = WindhawkUtils::StringSetting::make(L"windowsMaterial");
    windowsMaterial.store(material.get() && equal(material.get(), L"solid") ? PanelMaterial::Solid :
                          material.get() && equal(material.get(), L"mica") ? PanelMaterial::Mica :
                          PanelMaterial::Acrylic);
    auto preset = WindhawkUtils::StringSetting::make(L"panelPreset");
    auto accent = WindhawkUtils::StringSetting::make(L"panelAccent");
    FolderStyle style =
        parseStyle(preset.get() ? preset.get() : L"", FolderStyle::Windows);
    appearanceSettings.store(
        {style == FolderStyle::Inherit ? FolderStyle::Windows : style,
         parseAccent(accent.get() ? accent.get() : L"")});
}
struct NormalPosition {
    int index = -1;
    wstring previous, next;
    int peer = -1;
    bool operator==(const NormalPosition&) const = default;
};
struct AppFolder {
    wstring id, name;
    std::vector<App> apps;
    FolderStyle style = FolderStyle::Inherit;
    NormalPosition normal{};
    bool operator==(const AppFolder&) const = default;
};
using Model = std::vector<AppFolder>;
static Model groups;
static fs::path config, failedReadPath;
static bool loaded = false, locked = false;
static bool backupAvailable = false;
static std::atomic<bool> stopping = false;
static void note(const wchar_t* s);
static AppFolder* lookup(Model& m, const wstring& id) {
    auto i =
        std::find_if(m.begin(), m.end(), [&](auto& f) { return f.id == id; });
    return i == m.end() ? nullptr : &*i;
}
static bool shortcutExtension(const wstring& ext) {
    return equal(ext, L".lnk") || equal(ext, L".url") ||
           equal(ext, L".appref-ms");
}
// A file shortcut is a launch entry in its own right. Its Shell app ID can
// also be used by other shortcuts with different arguments or profiles.
static bool usesAppIdForMembership(const App& app) {
    if (app.id.empty())
        return false;
    fs::path target(app.target);
    return !target.is_absolute() || !shortcutExtension(target.extension().wstring());
}
static bool sameApp(const App& a, const App& b) {
    return equal(a.target, b.target) ||
           (equal(a.id, b.id) && usesAppIdForMembership(a) && usesAppIdForMembership(b));
}
static bool sharesShortcutId(const App& app) {
    if (app.id.empty() || usesAppIdForMembership(app))
        return false;
    for (const auto& folder : groups)
        for (const auto& member : folder.apps)
            if (equal(member.id, app.id) && !equal(member.target, app.target))
                return true;
    return false;
}
static void transfer(Model& m, const wstring& dest, const App& a) {
    if (!lookup(m, dest) || a.target.empty())
        return;
    for (auto& f : m)
        if (f.id != dest)
            std::erase_if(f.apps, [&](auto& old) { return sameApp(old, a); });
    auto& items = lookup(m, dest)->apps;
    auto i = std::find_if(items.begin(), items.end(),
                          [&](auto& old) { return sameApp(old, a); });
    if (i == items.end())
        items.push_back(a);
    else if ((i->id.empty() && !a.id.empty()) ||
             (!i->groupTaskbarButton && a.groupTaskbarButton)) {
        bool grouped = i->groupTaskbarButton || a.groupTaskbarButton;
        *i = a;
        i->groupTaskbarButton = grouped;
    }
}
static void removeApp(Model& model, const wstring& folder, const App& app) {
    if (auto f = lookup(model, folder))
        std::erase_if(f->apps,
                      [&](const auto& entry) { return sameApp(entry, app); });
}
static fs::path knownPath(REFKNOWNFOLDERID);
static bool validFolderId(const wstring&);

static fs::path savedShortcutPath(const App& app, const fs::path& directory) {
    return directory / L"Shortcuts" /
           (app.savedShortcut + fs::path(app.target).extension().wstring());
}

static fs::path savedShortcutPath(const App& app) {
    return savedShortcutPath(app, config.parent_path());
}
static wstring launchTarget(const App& app, const fs::path& directory) {
    if (!app.savedShortcut.empty()) {
        auto saved = savedShortcutPath(app, directory);
        std::error_code ec;
        if (fs::is_regular_file(saved, ec))
            return saved.wstring();
    }
    return app.target;
}

static wstring launchTarget(const App& app) {
    return app.savedShortcut.empty() ? app.target : launchTarget(app, config.parent_path());
}

static bool legacyGroupedShortcut(const wstring& target) {
    fs::path path(target);
    if (!path.is_absolute() || !equal(path.extension().wstring(), L".lnk"))
        return true;
    try {
        const auto directory = path.parent_path().lexically_normal().wstring();
        return !equal(
                   directory,
                   knownPath(FOLDERID_Desktop).lexically_normal().wstring()) &&
               !equal(directory, knownPath(FOLDERID_PublicDesktop)
                                     .lexically_normal()
                                     .wstring());
    } catch (...) {
        return true;
    }
}
static std::string encode(const Model& m) {
    J::JsonArray xs;
    for (auto& f : m) {
        J::JsonObject x;
        J::JsonArray items;
        x.SetNamedValue(L"id", J::JsonValue::CreateStringValue(f.id));
        x.SetNamedValue(L"name", J::JsonValue::CreateStringValue(f.name));
        if (f.normal.peer >= 0)
            x.SetNamedValue(L"normalPeer", J::JsonValue::CreateNumberValue(f.normal.peer));
        if (f.normal.index >= 0) {
            x.SetNamedValue(L"normalIndex", J::JsonValue::CreateNumberValue(f.normal.index));
            if (!f.normal.previous.empty())
                x.SetNamedValue(L"normalPrevious", J::JsonValue::CreateStringValue(f.normal.previous));
            if (!f.normal.next.empty())
                x.SetNamedValue(L"normalNext", J::JsonValue::CreateStringValue(f.normal.next));
        }
        if (f.style != FolderStyle::Inherit)
            x.SetNamedValue(L"panelStyle",
                            J::JsonValue::CreateStringValue(
                                styleLabels[static_cast<size_t>(f.style)].key));
        for (auto& a : f.apps) {
            J::JsonObject v;
            v.SetNamedValue(L"id", J::JsonValue::CreateStringValue(a.id));
            v.SetNamedValue(L"name", J::JsonValue::CreateStringValue(a.name));
            v.SetNamedValue(L"target",
                            J::JsonValue::CreateStringValue(a.target));
            v.SetNamedValue(
                L"groupTaskbarButton",
                J::JsonValue::CreateBooleanValue(a.groupTaskbarButton));
            if (!a.savedShortcut.empty())
                v.SetNamedValue(
                    L"savedShortcut",
                    J::JsonValue::CreateStringValue(a.savedShortcut));
            items.Append(v);
        }
        x.SetNamedValue(L"apps", items);
        xs.Append(x);
    }
    J::JsonObject doc;
    doc.SetNamedValue(L"version", J::JsonValue::CreateNumberValue(1));
    doc.SetNamedValue(L"folders", xs);
    return winrt::to_string(doc.Stringify());
}
struct UnsupportedConfigVersion : std::runtime_error {
    UnsupportedConfigVersion() : std::runtime_error("unsupported folder configuration version") {}
};
static Model decode(const std::string& raw) {
    auto doc = J::JsonObject::Parse(winrt::to_hstring(raw));
    if (doc.GetNamedNumber(L"version") != 1)
        throw UnsupportedConfigVersion{};
    Model out;
    std::set<wstring> ids;
    for (auto entry : doc.GetNamedArray(L"folders")) {
        auto v = entry.GetObject();
        AppFolder f{wstring(v.GetNamedString(L"id")),
                    wstring(v.GetNamedString(L"name")),
                    {}};
        if (auto style = v.TryLookup(L"panelStyle");
            style && style.ValueType() == J::JsonValueType::String)
            f.style = parseStyle(std::wstring_view(style.GetString()),
                                 FolderStyle::Inherit);
        if (f.id.empty() || f.name.empty() || !ids.insert(f.id).second)
            throw std::runtime_error("folder");
        auto readRank = [&](const wchar_t* key) {
            const double n = v.GetNamedNumber(key, -1.);
            return n >= 0 && n <= std::numeric_limits<int>::max() && n == std::trunc(n)
                ? static_cast<int>(n) : -1;
        };
        f.normal.index = readRank(L"normalIndex");
        f.normal.peer = readRank(L"normalPeer");
        if (f.normal.index >= 0) {
            f.normal.previous = v.GetNamedString(L"normalPrevious", L"");
            f.normal.next = v.GetNamedString(L"normalNext", L"");
        }
        for (auto item : v.GetNamedArray(L"apps")) {
            auto a = item.GetObject();
            App app{wstring(a.GetNamedString(L"id")),
                    wstring(a.GetNamedString(L"name")),
                    wstring(a.GetNamedString(L"target"))};
            if (app.target.empty() || app.name.empty())
                throw std::runtime_error("item");
            app.groupTaskbarButton =
                a.HasKey(L"groupTaskbarButton")
                    ? a.GetNamedBoolean(L"groupTaskbarButton")
                    : legacyGroupedShortcut(app.target);
            if (auto saved = a.GetNamedString(L"savedShortcut", L"");
                !saved.empty()) {
                if (!validFolderId(wstring(saved)) ||
                    !shortcutExtension(
                        fs::path(app.target).extension().wstring()))
                    throw std::runtime_error("shortcut reference");
                app.savedShortcut = saved;
            }
            f.apps.push_back(app);
        }
        out.push_back(std::move(f));
    }
    return out;
}
static std::string bytes(const fs::path& path) {
    std::ifstream in(path, std::ios::binary | std::ios::ate);
    const auto length = in.tellg();
    if (length < 0)
        throw std::runtime_error("open");
    std::string data(static_cast<size_t>(length), '\0');
    if (!in.seekg(0) || !in.read(data.data(), static_cast<std::streamsize>(data.size())))
        throw std::runtime_error("read");
    return data;
}
struct IgnoreCase {
    bool operator()(const wstring& a, const wstring& b) const {
        return _wcsicmp(a.c_str(), b.c_str()) < 0;
    }
};
struct AppIdentitySet {
    std::set<wstring, IgnoreCase> targets, ids;
    bool contains(const App& app) const {
        return targets.contains(app.target) ||
               (usesAppIdForMembership(app) && ids.contains(app.id));
    }
    void add(const App& app) {
        targets.insert(app.target);
        if (usesAppIdForMembership(app))
            ids.insert(app.id);
    }
};
using PinNames = std::map<wstring, wstring, IgnoreCase>;
static std::mutex pinNameLock;
static PinNames pinNames;
static PinNames indexPinNames(const Model&);
static void publishPinNames(PinNames next) {
    std::lock_guard lock(pinNameLock);
    pinNames.swap(next);
}
static wstring userSid() {
    winrt::handle token;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, token.put()))
        winrt::throw_last_error();

    DWORD size = 0;
    GetTokenInformation(token.get(), TokenUser, nullptr, 0, &size);
    if (GetLastError() != ERROR_INSUFFICIENT_BUFFER ||
        size < sizeof(TOKEN_USER))
        winrt::throw_last_error();

    std::vector<std::byte> data(size);
    if (!GetTokenInformation(token.get(), TokenUser, data.data(), size, &size))
        winrt::throw_last_error();
    auto user = reinterpret_cast<const TOKEN_USER*>(data.data());
    PWSTR sid = nullptr;
    if (!ConvertSidToStringSidW(user->User.Sid, &sid))
        winrt::throw_last_error();

    std::unique_ptr<wchar_t, decltype(&LocalFree)> sidText(sid, LocalFree);
    return sidText.get();
}

static void persist(const Model&, const fs::path& recoveryArchive = {});
static bool confirmBackupRestore();

// Taskbars in different Windows sessions can share the same user's storage.
// Serialize reads that also prune files and the compare-and-replace on edits.
struct FolderStoreBusy {};
struct FolderStoreLock {
    winrt::handle mutex;
    FolderStoreLock() {
        static const wstring name = L"Global\\Windhawk.TaskbarFolders.Storage." + userSid();
        mutex.attach(CreateMutexExW(nullptr, name.c_str(), 0, SYNCHRONIZE | MUTEX_MODIFY_STATE));
        if (!mutex)
            winrt::throw_last_error();
        // The owner can be suspended while reading a network shortcut.
        auto wait = WaitForSingleObject(mutex.get(), 250);
        if (wait == WAIT_TIMEOUT)
            throw FolderStoreBusy{};
        if (wait != WAIT_OBJECT_0 && wait != WAIT_ABANDONED)
            winrt::throw_last_error();
    }
    ~FolderStoreLock() { ReleaseMutex(mutex.get()); }
};
static fs::path observedConfig;
static std::optional<std::string> observedContents;

// Capture shortcuts only when committing an import or upgrading an old layout.
// Keeping the original Shell file also retains browser profiles, icons and
// PIDLs.
struct ShortcutCopies {
    std::vector<fs::path> created;
    bool committed = false;
    ~ShortcutCopies() {
        if (!committed)
            for (const auto& path : created) {
                std::error_code ec;
                fs::remove(path, ec);
            }
    }
    void capture(Model& model, const Model* previous = nullptr) {
        std::optional<std::map<wstring, const App*, IgnoreCase>> existing;
        for (auto& folder : model)
            for (auto& app : folder.apps) {
                // On startup an original shortcut can restore a missing private copy.
                const bool repair = !app.savedShortcut.empty();
                if (repair && previous)
                    continue;
                fs::path source(app.target);
                if (!source.is_absolute() ||
                    !shortcutExtension(source.extension().wstring()))
                    continue;
                if (previous) {
                    if (!existing) {
                        existing.emplace();
                        for (const auto& f : *previous)
                            for (const auto& old : f.apps)
                                existing->try_emplace(old.target, &old);
                    }
                    if (auto it = existing->find(app.target);
                        it != existing->end() &&
                        !it->second->savedShortcut.empty()) {
                        app.savedShortcut = it->second->savedShortcut;
                        continue;
                    }
                }
                std::error_code ec;
                if (repair && (fs::exists(savedShortcutPath(app), ec) || ec))
                    continue;
                if (!fs::is_regular_file(source, ec))
                    continue;
                try {
                    auto id = repair ? app.savedShortcut : guid();
                    auto directory = config.parent_path() / L"Shortcuts";
                    fs::create_directories(directory);
                    auto dest = directory / (id + source.extension().wstring());
                    if (!CopyFileW(source.c_str(), dest.c_str(), TRUE))
                        winrt::throw_last_error();
                    // The private copy is owned by the mod even if the source
                    // was read-only.
                    auto attrs = GetFileAttributesW(dest.c_str());
                    if (attrs != INVALID_FILE_ATTRIBUTES &&
                        (attrs & FILE_ATTRIBUTE_READONLY))
                        SetFileAttributesW(dest.c_str(),
                                           attrs & ~FILE_ATTRIBUTE_READONLY);
                    // A repaired copy already belongs to the on-disk layout.
                    if (!repair) {
                        created.push_back(std::move(dest));
                        app.savedShortcut = std::move(id);
                    }
                } catch (...) {
                    if (previous)
                        throw;
                }
            }
    }
};

static void pruneSavedShortcuts() {
    // Keep the previous on-disk revision recoverable. Only run at cold start,
    // before undo records, previews or export workers can reference older
    // files.
    try {
        auto dir = config.parent_path() / L"Shortcuts";
        if (!fs::is_directory(dir))
            return;
        // A damaged revision may still refer to private shortcuts that the
        // restored backup doesn't contain. Keep them available for recovery.
        for (const auto& entry : fs::directory_iterator(config.parent_path()))
            if (entry.path().filename().wstring().starts_with(L"folders.corrupt-") &&
                entry.path().extension() == L".json")
                return;
        std::set<wstring, IgnoreCase> used;
        auto retain = [&](const Model& model) {
            for (const auto& f : model)
                for (const auto& a : f.apps)
                    if (!a.savedShortcut.empty())
                        used.insert(savedShortcutPath(a).filename().wstring());
        };
        retain(groups);
        auto backup = config;
        backup += L".bak";
        if (fs::exists(backup))
            retain(decode(bytes(backup)));
        for (const auto& item : fs::directory_iterator(dir)) {
            const auto& path = item.path();
            if (!validFolderId(path.stem().wstring()) ||
                !shortcutExtension(path.extension().wstring()) ||
                used.contains(path.filename().wstring()) ||
                !fs::is_regular_file(item.symlink_status()))
                continue;
            std::error_code ec;
            fs::remove(path, ec);
        }
    } catch (...) {
        // If a backup cannot be inspected, leave the recovery files in place.
    }
}

static void cleanUnusedPins();

// A pre-release layout can already contain private shortcuts, including a
// shortcut whose original was deleted. Migrate those files before the layout.
static void loadUserFolders(const fs::path& directory, const fs::path& legacy,
                            bool (*confirmRestore)() = nullptr, bool coldStart = true) {
    config = directory / L"folders.json";
    std::optional<FolderStoreLock> guard;
    try {
        guard.emplace();
    } catch (const FolderStoreBusy&) {
        if (confirmRestore)
            throw;
        // Already-published JSON is replaced atomically. Show that revision
        // without pruning files or migrating anything while another writer runs.
        loaded = false;  // Retry normal initialization before the next edit.
        if (fs::is_regular_file(config)) {
            auto current = decode(bytes(config));
            auto names = indexPinNames(current);
            groups = std::move(current);
            publishPinNames(std::move(names));
        }
        return;
    }
    fs::create_directories(directory);
    auto backup = config;
    backup += L".bak";
    const bool missing = !fs::exists(config);
    const bool recover = missing && fs::is_regular_file(backup);
    if (confirmRestore && missing)
        throw std::runtime_error("configuration changed before recovery");
    const bool migrate = missing && !recover && !legacy.empty() && fs::is_regular_file(legacy);
    auto source = recover ? backup : migrate ? legacy : config;
    Model upgraded;
    fs::path archive;
    std::optional<std::string> observed;
    const bool foundLayout = fs::exists(source);
    if (foundLayout) {
        failedReadPath = migrate ? legacy : config;
        auto raw = bytes(source);
        try {
            upgraded = decode(raw);
        } catch (const UnsupportedConfigVersion&) {
            throw;
        } catch (const std::bad_alloc&) {
            throw;
        } catch (...) {
            if (source != config || !fs::is_regular_file(backup))
                throw;
            const auto saved = bytes(backup);
            upgraded = decode(saved);
            locked = true;
            backupAvailable = true;
            if (!confirmRestore)
                return;
            guard.reset();
            if (!confirmRestore())
                return;
            guard.emplace();
            // The dialog runs a message loop and the files can be repaired externally.
            if (bytes(config) != raw || bytes(backup) != saved)
                throw std::runtime_error("configuration changed during recovery");
            archive = directory / (L"folders.corrupt-" + guid() + L".json");
        }
        if (source == config)
            observed = std::move(raw);
    }
    ShortcutCopies copies;
    if (migrate) {
        for (auto& folder : upgraded)
            for (auto& app : folder.apps) {
                if (app.savedShortcut.empty())
                    continue;
                auto dest = savedShortcutPath(app);
                auto from =
                    legacy.parent_path() / L"Shortcuts" / dest.filename();
                if (fs::is_regular_file(dest))
                    continue;
                if (!fs::is_regular_file(from)) {
                    app.savedShortcut.clear();
                    continue;
                }
                fs::create_directories(dest.parent_path());
                if (!CopyFileW(from.c_str(), dest.c_str(), TRUE))
                    winrt::throw_last_error();
                copies.created.push_back(dest);
            }
    }
    copies.capture(upgraded);
    auto names = indexPinNames(upgraded);
    if (recover || migrate || !archive.empty() || !copies.created.empty()) {
        persist(upgraded, archive);
        copies.committed = true;
    } else {
        observedConfig = config;
        observedContents = std::move(observed);
    }
    groups = std::move(upgraded);
    publishPinNames(std::move(names));
    failedReadPath.clear();
    backupAvailable = false;
    locked = false;
    if (foundLayout && coldStart) {
        pruneSavedShortcuts();
        cleanUnusedPins();
    }
}

static void loadModel() {
    if (loaded)
        return;
    loaded = true;
    try {
        wstring storage(32768, L'\0');
        auto length = Wh_GetModStoragePath(storage.data(), storage.size());
        if (!length)
            throw std::runtime_error("Windhawk storage");
        storage.resize(length);
        auto directory = fs::path(storage) / userSid();
        auto legacy = knownPath(FOLDERID_LocalAppData) / L"TaskbarFolders" /
                      L"Xaml" / L"cartelle.json";
        loadUserFolders(directory, legacy);
    } catch (...) {
        locked = true;
        Wh_Log(L"Could not read the folder configuration; saving is disabled.");
    }
}
static void persist(const Model& m, const fs::path& recoveryArchive) {
    auto data = encode(m);
    auto path = config;
    auto backup = recoveryArchive;
    if (backup.empty() && fs::exists(config)) {
        backup = config;
        backup += L".bak";
    }
    auto tmp = config.parent_path() / guid();
    HANDLE h = CreateFileW(tmp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE)
        winrt::throw_last_error();
    DWORD n = 0;
    bool ok = data.size() <= MAXDWORD &&
              WriteFile(h, data.data(), (DWORD)data.size(), &n, nullptr) &&
              n == data.size() && FlushFileBuffers(h);
    CloseHandle(h);
    if (ok && !backup.empty()) {
        ok = ReplaceFileW(config.c_str(), tmp.c_str(), backup.c_str(), 0,
                          nullptr, nullptr);
    } else if (ok)
        ok = MoveFileExW(tmp.c_str(), config.c_str(), MOVEFILE_WRITE_THROUGH);
    if (!ok) {
        DeleteFileW(tmp.c_str());
        throw std::runtime_error("save");
    }
    observedConfig = std::move(path);
    observedContents = std::move(data);
}
static unsigned revision = 0;
static void requestLayout();
static bool refreshChangedFolders() {
    if (observedConfig != config)
        return false;
    std::optional<std::string> current;
    if (fs::exists(config))
        current = bytes(config);
    if (current == observedContents)
        return false;
    // A gesture or menu command can refer to an old index or a removed folder.
    locked = true;
    backupAvailable = false;
    loadUserFolders(config.parent_path(), {}, nullptr, false);
    ++revision;
    requestLayout();
    return true;
}
static bool offerFolderRecovery() {
    static bool inProgress = false;
    if (!locked || !backupAvailable || inProgress || stopping)
        return false;
    inProgress = true;
    struct Reset {
        bool& flag;
        ~Reset() { flag = false; }
    } reset{inProgress};
    try {
        loadUserFolders(config.parent_path(), {}, confirmBackupRestore);
    } catch (const FolderStoreBusy&) {
        note(uiText(UiString::StorageBusy));
        return false;
    } catch (...) {
        Wh_Log(L"Folder backup recovery failed: %08X", winrt::to_hresult());
        note(uiText(UiString::RestoreBackupFailed));
        return false;
    }
    if (locked)
        return false;
    ++revision;
    requestLayout();
    return true;
}
template <typename T>
static bool edit(T change) {
    loadModel();
    if (!loaded) {
        note(uiText(UiString::StorageBusy));
        return false;
    }
    if (locked && backupAvailable) {
        if (!offerFolderRecovery())
            return false;
    } else if (locked) {
        const auto& path = failedReadPath.empty() ? config : failedReadPath;
        if (path.empty())
            note(uiText(UiString::StorageUnavailable));
        else
            note(formatUi(UiString::ConfigUnreadable, path.wstring()).c_str());
        return false;
    }
    try {
        std::optional<FolderStoreLock> guard(std::in_place);
        if (refreshChangedFolders()) {
            guard.reset();
            if (locked)
                note(formatUi(UiString::ConfigUnreadable, config.wstring()).c_str());
            else
                note(uiText(UiString::FoldersChanged));
            return false;
        }
        auto next = groups;
        change(next);
        ShortcutCopies copies;
        copies.capture(next, &groups);
        if (next == groups)
            return true;
        auto names = indexPinNames(next);
        persist(next);
        copies.committed = true;
        groups = std::move(next);
        ++revision;
        publishPinNames(std::move(names));
        requestLayout();
        return true;
    } catch (const FolderStoreBusy&) {
        note(uiText(UiString::StorageBusy));
        return false;
    } catch (...) {
        note(uiText(UiString::SaveFailed));
        return false;
    }
}
// An undo record covers only the app lists changed by the last move.
struct FolderOrder {
    wstring id;
    std::vector<App> before, after;
};
static std::vector<FolderOrder> lastMove;
template <class Change>
static bool editMove(Change change) {
    std::vector<FolderOrder> record;
    // These edits only move apps. Capture the affected folders before
    // committing to disk.
    if (!edit([&](Model& next) {
            change(next);
            for (size_t i = 0; i < groups.size(); ++i)
                if (groups[i].apps != next[i].apps)
                    record.push_back({groups[i].id, groups[i].apps, {}});
        }))
        return false;
    if (!record.empty()) {
        for (auto& order : record)
            order.after = lookup(groups, order.id)->apps;
        lastMove = std::move(record);
    }
    return true;
}
static bool canUndoMove() {
    if (lastMove.empty())
        return false;
    for (const auto& order : lastMove) {
        auto folder = lookup(groups, order.id);
        if (!folder || folder->apps != order.after)
            return false;
    }
    // Respect a later move of a removed item into a folder outside this undo
    // record.
    AppIdentitySet otherApps;
    for (const auto& folder : groups) {
        if (std::any_of(lastMove.begin(), lastMove.end(),
                        [&](const FolderOrder& order) {
                            return order.id == folder.id;
                        }))
            continue;
        for (const auto& app : folder.apps)
            otherApps.add(app);
    }
    for (const auto& order : lastMove)
        for (const auto& app : order.before)
            if (otherApps.contains(app))
                return false;
    return true;
}
static bool undoMove() {
    if (!canUndoMove())
        return false;
    if (!edit([&](Model& m) {
            for (const auto& item : lastMove)
                lookup(m, item.id)->apps = item.before;
        }))
        return false;
    lastMove.clear();
    return true;
}
static com_ptr<IShellItem> shellItem(const wstring& target) {
    com_ptr<IShellItem> item;
    if (!target.empty())
        SHCreateItemFromParsingName(target.c_str(), nullptr,
                                    IID_PPV_ARGS(item.put()));
    return item;
}
static wstring display(IShellItem* item, SIGDN mode) {
    PWSTR name = nullptr;
    if (!item || FAILED(item->GetDisplayName(mode, &name)))
        return {};
    wstring text = name;
    CoTaskMemFree(name);
    return text;
}
static wstring appKeyFromAutomationId(std::wstring_view id) {
    constexpr std::wstring_view prefix = L"Appid: ";
    return id.size() > prefix.size() && !_wcsnicmp(id.data(), prefix.data(), prefix.size())
               ? wstring(id.substr(prefix.size())) : wstring{};
}
static wstring appKey(FrameworkElement const& e) {
    return appKeyFromAutomationId(X::Automation::AutomationProperties::GetAutomationId(e));
}
static std::optional<App> byId(const wstring& id) {
    if (id.empty())
        return {};
    wstring target = L"shell:AppsFolder\\" + id;
    auto item = shellItem(target);
    if (!item) {
        PWSTR expanded = nullptr;
        if (id.front() == L'{') {
            auto end = id.find(L"}\\");
            GUID folder{};
            if (end != wstring::npos &&
                SUCCEEDED(
                    CLSIDFromString(id.substr(0, end + 1).c_str(), &folder)) &&
                SUCCEEDED(
                    SHGetKnownFolderPath(folder, 0, nullptr, &expanded))) {
                target = (fs::path(expanded) / id.substr(end + 2)).wstring();
                CoTaskMemFree(expanded);
                item = shellItem(target);
            }
        } else if (fs::path(id).is_absolute()) {
            target = id;
            item = shellItem(target);
        }
    }
    if (!item)
        return {};
    auto name = display(item.get(), SIGDN_NORMALDISPLAY);
    return App{id, name.empty() ? id : name, target};
}
static bool launch(const App& app) {
    PIDLIST_ABSOLUTE pidl = nullptr;
    auto target = launchTarget(app);
    fs::path path(target);
    std::error_code ec;
    if (path.is_absolute() && shortcutExtension(path.extension().wstring()) &&
        !fs::is_regular_file(path, ec)) {
        if (app.id.empty() || sharesShortcutId(app))
            return false;
        auto installed = byId(app.id);
        if (!installed || equal(installed->target, target))
            return false;
        target = installed->target;
    }
    if (FAILED(SHParseDisplayName(target.c_str(), nullptr, &pidl, 0, nullptr)))
        return false;
    SHELLEXECUTEINFOW s{sizeof(s)};
    s.fMask = SEE_MASK_IDLIST | SEE_MASK_FLAG_NO_UI;
    s.lpIDList = pidl;
    s.nShow = SW_SHOWNORMAL;
    bool ok = ShellExecuteExW(&s);
    CoTaskMemFree(pidl);
    return ok;
}
template <class Fn>
static void visit(X::DependencyObject const& root, Fn&& fn, int level = 0) {
    if (!root || level > 40)
        return;
    auto e = root.try_as<FrameworkElement>();
    if (e && !fn(e))
        return;
    int n = M::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < n; ++i)
        visit(M::VisualTreeHelper::GetChild(root, i), fn, level + 1);
}

using Drops =
    F::IAsyncOperation<F::Collections::IVectorView<W::Storage::IStorageItem>>;
struct DropJob {
    wstring folder;
    Drops storage{nullptr};
    std::vector<wstring> paths;
    std::vector<App> apps;
    std::optional<App> before;
    uint64_t previewToken{};
};
struct Hidden {
    winrt::weak_ref<FrameworkElement> item;
    F::IInspectable old{nullptr};
    X::Data::BindingBase binding{nullptr};
};
struct Tile {
    Button button{nullptr};
    wstring id;
    FrameworkElement motionHost{nullptr};
    FrameworkElement plateHost{nullptr}, nativePlate{nullptr};
    C::Border plate{nullptr};
    M::Brush idleFill{nullptr}, activeFill{nullptr};
    X::ElementTheme plateTheme = X::ElementTheme::Default;
    FrameworkElement peerGlyph{nullptr};
    FrameworkElement tipOwner{nullptr};
    C::ToolTip tooltip{nullptr}, peerTip{nullptr};
    double desktopGlyph{};
    unsigned templatePasses{};
    bool plateSearched = false;
    std::vector<std::function<void()>> handlers;
};
using TaskbarPopups = std::vector<C::Primitives::Popup>;
struct PendingBackgroundMenu {
    FrameworkElement source;
    TaskbarPopups before;
    WPARAM request;
    ULONGLONG started;
    FrameworkElement nativeTarget{nullptr};
    X::XamlRoot nativeRoot{nullptr};
    C::MenuFlyoutItem first{nullptr};
    wstring folder;
};
namespace Comp = W::UI::Composition;
struct ShellOffset {
    FrameworkElement element;
    Comp::Visual visual;
    hstring key;
    F::Numerics::float3 layout;
    bool slot{}, content{}, mirrored{}, flipsX{}, translation{}, matrixX{}, matrixY{};
    Comp::CompositionClip clip{nullptr};
    bool inset{};
};
struct ShellMotion {
    FrameworkElement anchor{nullptr};
    Comp::Visual output{nullptr};
    Comp::CompositionPropertySet bases{nullptr};
    std::vector<ShellOffset> offsets;
    std::vector<std::function<void()>> off;
    Comp::InsetClip crop{nullptr};
    float anchorY{};
    bool besideStart{}, visible = true;
};
// LayoutUpdated is raised for the whole XAML tree, including unrelated
// animations. Let a burst settle, but bound the delay for a shell that never
// stops arranging. Explicit changes keep their original 65 ms deadline.
struct RowLayoutSchedule {
    ULONGLONG due{}, armed{}, limit{};

    void notice(ULONGLONG now, bool layoutOnly) {
        if (!layoutOnly) {
            due = due ? std::min(due, now + 65) : now + 65;
            limit = 0;
        } else if (limit || !due) {
            if (!limit)
                limit = now + 400;
            due = std::min(now + 120, limit);
        }
    }
};
struct RowLayoutBounds {
    F::Numerics::float3 offset;
    F::Numerics::float2 size;
    int children;
    X::FlowDirection flow;
    X::Visibility visibility;
    bool operator==(const RowLayoutBounds&) const = default;
};
using NativeItemsRepeater = winrt::Microsoft::UI::Xaml::Controls::IItemsRepeater;
struct RowEvents {
    X::XamlRoot::Changed_revoker root;
    NativeItemsRepeater::ElementPrepared_revoker prepared;
    NativeItemsRepeater::ElementClearing_revoker clearing;
    NativeItemsRepeater::ElementIndexChanged_revoker moved;
};
struct View {
    ShellMotion shell;
    HWND primary{};
    HMONITOR monitor{};
    FrameworkElement frame{nullptr}, repeater{nullptr};
    winrt::weak_ref<FrameworkElement> startupFrame;
    C::Grid root{nullptr};
    C::Canvas overlay{nullptr};
    C::ControlTemplate tileTemplate{nullptr};
    M::SolidColorBrush transparentPlateBrush{nullptr};
    M::Imaging::WriteableBitmap emptyPreview{nullptr};
    bool previewsPending = false;
    RowLayoutSchedule layoutSchedule;
    std::optional<bool> measuredSlate;
    double measuredScale{};
    std::optional<RowLayoutBounds> rowBounds;
    RowEvents rowEvents;
    bool rootDetached = false;
    std::vector<std::function<void()>> frameOff;
    std::vector<Tile> tiles;
    std::vector<Hidden> hidden;
    std::vector<DropJob> drops;
    std::vector<std::function<void()>> menuOff;
    std::optional<PendingBackgroundMenu> backgroundMenu;
    unsigned painted = ~0u;
    X::Thickness baseMargin{}, appliedMargin{};
    F::IInspectable localMargin{nullptr};
    X::Data::BindingBase marginBinding{nullptr};
    bool marginSet = false;
    double reserved = 0;
    std::map<wstring, wstring, IgnoreCase> groupByApp;
};
[[clang::no_destroy]] static std::optional<View> ui;
static HWND controller = nullptr;
static std::atomic<HWND> published = nullptr;
static DWORD uiThread = 0;
static std::atomic<bool> discoverFrameFromInput{};
static void ensureFrame(FrameworkElement frame, X::XamlRoot const& confirmedRoot = nullptr,
                        bool verifyTemplate = false);
static constexpr wchar_t kController[] = L"TaskbarFoldersXaml.Controller.065";
static constexpr wchar_t kHost[] = L"TaskbarFoldersXaml.JumpView.065";
static const UINT actionMsg =
    RegisterWindowMessageW(L"TaskbarFoldersXaml.Action.065");
static const UINT refreshMsg =
    RegisterWindowMessageW(L"TaskbarFoldersXaml.Refresh.065");
static const UINT discoverFrameMsg =
    RegisterWindowMessageW(L"TaskbarFoldersXaml.DiscoverPrimaryFrame");
static constexpr UINT kAttachStartupFrame = WM_APP + 333, kPreviewReady = WM_APP + 334,
                      kRunPreviewTick = WM_APP + 335;
static constexpr UINT kStop = WM_APP + 321, kCancelModal = WM_APP + 330,
                      kModalDrained = WM_APP + 331;
enum : UINT_PTR {
    kLayoutTimer = 0x7466,
    kDropTimer,
    kIconHoverTimer,
    kExitTimer,
    kFileSurfaceTimer,
    kModalDrainTimer,
    kBackgroundMenuTimer,
    kPreviewTimer,
    kTabletTouchTimer
};
static constexpr UINT kExportReady = WM_APP + 326;
static constexpr UINT kCheckBackgroundMenu = WM_APP + 332;
static std::atomic<bool> nativeBackgroundMenu{}, nativeAppMenu{};
static WPARAM backgroundMenuSerial = 0;
static void cancelBackgroundMenu() {
    ++backgroundMenuSerial;
    if (ui->backgroundMenu) {
        KillTimer(controller, kBackgroundMenuTimer);
        ui->backgroundMenu.reset();
    }
}
static void checkBackgroundMenu(WPARAM request);
static constexpr UINT kRestoreFolderBackup = WM_APP + 328;
static constexpr UINT kButtonRunningChanged = WM_APP + 325;
static constexpr UINT kAppearanceChanged = WM_APP + 323,
                      kExitFrame = WM_APP + 324;
static bool queueDrop(DropJob job) {
    if (stopping || !controller || !lookup(groups, job.folder))
        return false;
    ui->drops.push_back(std::move(job));
    if (SetTimer(controller, kDropTimer, 45, nullptr))
        return true;
    ui->drops.pop_back();
    return false;
}
static bool armLayoutTimer(ULONGLONG now) {
    auto& schedule = ui->layoutSchedule;
    if (schedule.armed && schedule.armed <= schedule.due)
        return true;
    const auto delay = schedule.due > now ? UINT(schedule.due - now) : USER_TIMER_MINIMUM;
    if (!SetTimer(controller, kLayoutTimer, delay, nullptr))
        return false;
    schedule.armed = schedule.due;
    return true;
}
static void scheduleRowLayout(bool layoutOnly) {
    if (stopping || !controller)
        return;
    const auto now = GetTickCount64();
    auto& schedule = ui->layoutSchedule;
    schedule.notice(now, layoutOnly);
    if (!armLayoutTimer(now) && !schedule.armed &&
        PostMessageW(controller, WM_TIMER, kLayoutTimer, 0))
        schedule.armed = schedule.due;
}
static void requestLayout() {
    scheduleRowLayout(false);
}
template <typename Callback>
static void duringCleanup(Callback&& action) noexcept {
    try {
        action();
    } catch (...) {
        Wh_Log(L"Taskbar cleanup: %08X", winrt::to_hresult());
    }
}
static void off(std::vector<std::function<void()>>& v) {
    for (auto& f : v)
        try {
            f();
        } catch (...) {
        }
    v.clear();
}
static HWND tray() {
    return FindWindowW(L"Shell_TrayWnd", nullptr);
}
static bool isPrimaryRoot(FrameworkElement const& element) {
    if (!ui->root || ui->rootDetached || !element || ui->primary != tray() ||
        ui->monitor != MonitorFromWindow(ui->primary, MONITOR_DEFAULTTONULL))
        return false;
    auto root = ui->root.XamlRoot();
    return root && element.XamlRoot() == root;
}

static void closePanel();
static HINSTANCE moduleInstance();

static wstring folderName(wstring value) {
    auto first = value.find_first_not_of(L" \r\n\t");
    return first == wstring::npos
               ? wstring{}
               : value.substr(first,
                              value.find_last_not_of(L" \r\n\t") - first + 1);
}
enum class ModalKind { Dialog, Menu };
static std::optional<ModalKind> activeModal;
static HWND modalDialog = nullptr;
static bool drainModal = false;
static HANDLE modalDrained = nullptr;

class ModalScope {
   public:
    explicit ModalScope(ModalKind kind) : entered(!stopping && !activeModal) {
        if (entered)
            activeModal = kind;
    }
    ~ModalScope() {
        if (!entered)
            return;
        modalDialog = nullptr;
        activeModal.reset();
        // Let the enclosing XAML/Win32 handler return before unloading.
        if (drainModal && !PostMessageW(controller, kModalDrained, 0, 0) &&
            !SetTimer(controller, kModalDrainTimer, 1, nullptr)) {
            // The worker still synchronizes with this thread through kStop.
            SetEvent(modalDrained);
        }
    }
    explicit operator bool() const { return entered; }
    ModalScope(const ModalScope&) = delete;
    ModalScope& operator=(const ModalScope&) = delete;

   private:
    bool entered;
};

struct DialogInput {
    const wchar_t* title;
    const wchar_t* text = nullptr;
    bool confirm = false;
    wstring initial, result;
};
static INT_PTR CALLBACK dialogProc(HWND w, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_INITDIALOG) {
        modalDialog = w;
        if (stopping) {
            EndDialog(w, IDCANCEL);
            return TRUE;
        }
        auto input = reinterpret_cast<DialogInput*>(lp);
        SetWindowLongPtrW(w, DWLP_USER, lp);
        SetWindowTextW(w, input->title);
        RECT r{};
        GetClientRect(w, &r);
        const int dpi = GetDpiForWindow(w);
        auto scaled = [&](int value) {
            return MulDiv(value, dpi ? dpi : 96, 96);
        };
        const int pad = scaled(12), height = scaled(28), button = scaled(78);
        auto addButton = [&](int id, const wchar_t* label, int x, DWORD style) {
            return CreateWindowW(
                L"BUTTON", label, WS_CHILD | WS_VISIBLE | WS_TABSTOP | style, x,
                r.bottom - pad - height, button, height, w,
                reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), nullptr,
                nullptr);
        };
        HWND content = nullptr;
        if (input->text) {
            content = CreateWindowW(
                L"STATIC", input->text,
                WS_CHILD | WS_VISIBLE | SS_LEFT | SS_NOPREFIX, pad, pad,
                r.right - 2 * pad, r.bottom - height - 3 * pad, w, nullptr,
                nullptr, nullptr);
        } else {
            content = CreateWindowExW(
                WS_EX_CLIENTEDGE, L"EDIT", input->initial.c_str(),
                WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL, pad, pad,
                r.right - 2 * pad, height, w, (HMENU)100, nullptr, nullptr);
        }
        const bool hasCancel = !input->text || input->confirm;
        int right = r.right - pad - button;
        HWND cancel =
            hasCancel ? addButton(IDCANCEL, uiText(UiString::Cancel), right, 0)
                      : nullptr;
        HWND ok = addButton(IDOK, input->text ? L"OK" : uiText(UiString::Save),
                            hasCancel ? right - button - scaled(8) : right,
                            BS_DEFPUSHBUTTON);
        for (auto child : {content, ok, cancel})
            if (child)
                SendMessageW(child, WM_SETFONT,
                             (WPARAM)GetStockObject(DEFAULT_GUI_FONT), TRUE);
        if (!input->text) {
            SendMessageW(content, EM_SETLIMITTEXT, 80, 0);
            SendMessageW(content, EM_SETSEL, 0, -1);
        }
        SendMessageW(w, DM_SETDEFID, IDOK, 0);
        SetFocus(input->text ? ok : content);
        return FALSE;
    }
    if (msg == WM_COMMAND && LOWORD(wp) == IDOK) {
        auto input =
            reinterpret_cast<DialogInput*>(GetWindowLongPtrW(w, DWLP_USER));
        if (!input)
            return FALSE;
        if (!input->text) {
            wchar_t buf[82]{};
            GetDlgItemTextW(w, 100, buf, ARRAYSIZE(buf));
            wstring value = buf;
            auto first = value.find_first_not_of(L" \r\n\t");
            if (first == wstring::npos) {
                SetFocus(GetDlgItem(w, 100));
                return TRUE;
            }
            input->result = value.substr(
                first, value.find_last_not_of(L" \r\n\t") - first + 1);
        }
        EndDialog(w, IDOK);
        return TRUE;
    }
    if (msg == WM_CLOSE || (msg == WM_COMMAND && LOWORD(wp) == IDCANCEL)) {
        EndDialog(w, IDCANCEL);
        return TRUE;
    }
    if (msg == WM_NCDESTROY && modalDialog == w)
        modalDialog = nullptr;
    return FALSE;
}

static INT_PTR showDialog(DialogInput& input) {
    ModalScope modal(ModalKind::Dialog);
    if (!modal)
        return IDCANCEL;
    struct alignas(DWORD) Template {
        DLGTEMPLATE d;
        WORD menu, cls, title;
    } t{};
    t.d.style = WS_POPUP | WS_CAPTION | WS_SYSMENU | DS_MODALFRAME | DS_CENTER;
    t.d.cx = input.text ? 240 : 200;
    t.d.cy = input.text ? 90 : 64;
    auto result =
        DialogBoxIndirectParamW(moduleInstance(), &t.d, tray(), dialogProc,
                                reinterpret_cast<LPARAM>(&input));
    return stopping ? IDCANCEL : result;
}

static wstring nameDialog(wstring initial, const wchar_t* title) {
    DialogInput input{.title = title, .initial = std::move(initial)};
    if (showDialog(input) == IDOK)
        return std::move(input.result);
    return {};
}

static void note(const wchar_t* text) {
    DialogInput input{.title = uiText(UiString::Title), .text = text};
    showDialog(input);
}

static bool confirmBackupRestore() {
    DialogInput input{.title = uiText(UiString::Title),
                      .text = uiText(UiString::RestoreBackupPrompt),
                      .confirm = true};
    return showDialog(input) == IDOK;
}

static bool confirmRemove(const wstring& name) {
    DialogInput input{.title = name.c_str(),
                      .text = uiText(UiString::RemovePrompt),
                      .confirm = true};
    return showDialog(input) == IDOK;
}
// Native shortcuts have their own AppUserModelID. Windows owns the button,
// its drag gesture, ordering, shell visual states and transitions.
static constexpr wchar_t kPinPrefix[] = L"TaskbarFolders.Xaml.";
static std::atomic<bool> nativeReady = false;
static bool validFolderId(const wstring& id) {
    GUID g{};
    return id.size() == 38 && id.front() == L'{' && id.back() == L'}' &&
           SUCCEEDED(CLSIDFromString(id.c_str(), &g));
}
static wstring pinId(const wstring& id) {
    return validFolderId(id) ? wstring(kPinPrefix) + id.substr(1, 36) : L"";
}
static const AppFolder* folderForPin(const wstring& id) {
    if (!prefix(id, kPinPrefix))
        return nullptr;
    for (const auto& f : groups)
        if (equal(pinId(f.id), id))
            return &f;
    return nullptr;
}
// Shell name queries can arrive off the UI thread. They see only committed
// names.
static PinNames indexPinNames(const Model& model) {
    PinNames next;
    for (const auto& f : model) {
        auto id = pinId(f.id);
        if (!id.empty())
            next.emplace(std::move(id), f.name);
    }
    return next;
}
static fs::path knownPath(REFKNOWNFOLDERID k) {
    PWSTR p = nullptr;
    winrt::check_hresult(SHGetKnownFolderPath(k, 0, nullptr, &p));
    fs::path path(p);
    CoTaskMemFree(p);
    return path;
}
static constexpr PROPERTYKEY kModelId = {
    {0x9f4c2855,
     0x9f79,
     0x4b39,
     {0xa8, 0xd0, 0xe1, 0xd4, 0x2d, 0xe1, 0xd5, 0xf3}},
    5};
static constexpr PROPERTYKEY kPinTitle = {
    {0xf29f85e0,
     0x4ff9,
     0x1068,
     {0xab, 0x91, 0x08, 0x00, 0x2b, 0x27, 0xb3, 0xd9}},
    2};
static wstring shortcutId(const fs::path& p, com_ptr<IShellLinkW>* loadedLink = nullptr) {
    if (!equal(p.extension().wstring(), L".lnk"))
        return {};
    com_ptr<IShellLinkW> link;
    if (FAILED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(link.put()))) ||
        FAILED(link.as<IPersistFile>()->Load(p.c_str(), STGM_READ)))
        return {};
    auto props = link.as<IPropertyStore>();
    PROPVARIANT v{};
    if (FAILED(props->GetValue(kModelId, &v)))
        return {};
    wstring id = v.vt == VT_LPWSTR && v.pwszVal ? v.pwszVal : L"";
    PropVariantClear(&v);
    if (loadedLink)
        *loadedLink = std::move(link);
    return id;
}
static wstring linkTitle(wstring name) {
    for (auto& c : name)
        if (c < 32 || wcschr(L"<>:\"/\\|?*", c))
            c = L'_';
    while (!name.empty() && (name.back() == L' ' || name.back() == L'.'))
        name.pop_back();
    if (name.empty())
        return uiText(UiString::Title);
    auto stem = name.substr(0, name.find(L'.'));
    if (equal(stem, L"CON") || equal(stem, L"PRN") || equal(stem, L"AUX") ||
        equal(stem, L"NUL") ||
        (stem.size() == 4 && (prefix(stem, L"COM") || prefix(stem, L"LPT")) &&
         iswdigit(stem[3])))
        name = L"_" + name;
    return name;
}
struct PinPaths {
    fs::path art, links, link, fallback;
};
static PinPaths pinPaths(const AppFolder& f, const fs::path& directory) {
    if (!validFolderId(f.id))
        throw std::runtime_error("folder id");
    auto dir = directory / L"Pin" / f.id;
    auto links = dir / L"Links";
    return {dir / L"preview.ico", links, links / (linkTitle(f.name) + L".lnk"),
            dir / L"Folder"};
}
static PinPaths pinPaths(const AppFolder& f) {
    return pinPaths(f, config.parent_path());
}
static fs::path pinnedLinks() {
    return knownPath(FOLDERID_RoamingAppData) /
           L"Microsoft\\Internet Explorer\\Quick Launch\\User Pinned\\TaskBar";
}
static bool isRealDirectory(const fs::path& directory) {
    DWORD attr = GetFileAttributesW(directory.c_str());
    return attr != INVALID_FILE_ATTRIBUTES &&
           (attr & FILE_ATTRIBUTE_DIRECTORY) &&
           !(attr & FILE_ATTRIBUTE_REPARSE_POINT);
}

static bool missingPinFile(const fs::path& path) {
    if (GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES)
        return false;
    const auto error = GetLastError();
    return error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND;
}

static bool isFolderPinTarget(IShellLinkW* link, const wstring& folderId,
                              const fs::path& explorer, const fs::path& legacyPins) {
    wstring value(32768, L'\0');
    if (FAILED(link->GetPath(value.data(), value.size(), nullptr, 0)) ||
        !equal(value.c_str(), explorer.native()))
        return false;
    value[0] = L'\0';
    if (FAILED(link->GetArguments(value.data(), value.size())))
        return false;
    value.resize(wcslen(value.c_str()));
    const auto current = config.parent_path() / L"Pin" / folderId / L"Folder";
    const auto legacy = legacyPins / folderId / L"Cartella";
    return equal(value, L"\"" + current.native() + L"\"") ||
           equal(value, L"\"" + legacy.native() + L"\"");
}

static bool requestShellUnpin(const fs::path& path) {
    com_ptr<IShellItem> item;
    if (FAILED(SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(item.put()))))
        return false;
    com_ptr<IStartMenuPinnedList> pins;
    if (SUCCEEDED(CoCreateInstance(CLSID_StartMenuPin, nullptr, CLSCTX_INPROC_SERVER,
                                   IID_PPV_ARGS(pins.put())))) {
        // The shell can complete asynchronously. Never send a second request
        // to the same filename after the first handler has had control.
        return SUCCEEDED(pins->RemoveFromList(item.get())) && missingPinFile(path);
    }
    // Some Explorer versions expose unpinning through the shortcut's context menu.
    SHELLEXECUTEINFOW command{sizeof(command)};
    command.fMask = SEE_MASK_INVOKEIDLIST | SEE_MASK_FLAG_NO_UI | SEE_MASK_NOASYNC;
    command.lpVerb = L"taskbarunpin";
    command.lpFile = path.c_str();
    command.nShow = SW_SHOWNORMAL;
    ShellExecuteExW(&command);
    return missingPinFile(path);
}

// Only a unique legacy shortcut with both the saved ID and the original
// Explorer command line belongs to the folder the user just deleted.
static bool unpinFolderLinks(const fs::path& directory, const fs::path& legacyPins,
                             const wstring& folderId, bool visiblePin,
                             bool (*removePin)(const fs::path&) = requestShellUnpin) {
    const auto expected = pinId(folderId);
    if (expected.empty())
        return false;
    if (!isRealDirectory(directory))
        return !visiblePin && missingPinFile(directory);
    const auto explorer = knownPath(FOLDERID_Windows) / L"explorer.exe";
    auto readId = [&](const fs::path& path, com_ptr<IShellLinkW>& link) {
        const auto attr = GetFileAttributesW(path.c_str());
        if (attr == INVALID_FILE_ATTRIBUTES ||
            (attr & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)))
            return wstring{};
        return shortcutId(path, &link);
    };
    fs::path candidate;
    std::error_code error;
    for (fs::directory_iterator it(directory, error), end; !error && it != end; it.increment(error)) {
        const auto& path = it->path();
        if (!equal(path.extension().wstring(), L".lnk"))
            continue;
        com_ptr<IShellLinkW> link;
        if (!equal(readId(path, link), expected))
            continue;
        if (!candidate.empty() || !isFolderPinTarget(link.get(), folderId, explorer, legacyPins))
            return false;
        candidate = path;
    }
    if (error || candidate.empty())
        return !error && !visiblePin;
    // Explorer owns these links and can replace one during enumeration.
    com_ptr<IShellLinkW> link;
    return equal(readId(candidate, link), expected) &&
           isFolderPinTarget(link.get(), folderId, explorer, legacyPins) && removePin(candidate);
}

using Pixel = std::array<BYTE, 4>;
struct Pixels {
    int w = 0, h = 0;
    std::vector<Pixel> data;
};
static HICON shellIcon(const App&);
static HICON resourceIcon(const fs::path& location,
                          int index = 0,
                          int size = 0) {
    if (!location.is_absolute())
        return nullptr;
    HICON icon = nullptr;
    if (size > 0 &&
        SUCCEEDED(SHDefExtractIconW(location.c_str(), index, 0, &icon, nullptr,
                                    MAKELONG(size, size))) &&
        icon)
        return icon;
    auto count = ExtractIconExW(location.c_str(), index, &icon, nullptr, 1);
    return count == 1 ? icon : nullptr;
}
static HICON shortcutIcon(const fs::path& path, int size = 0) {
    com_ptr<IShellLinkW> link;
    if (FAILED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(link.put()))) ||
        FAILED(link.as<IPersistFile>()->Load(path.c_str(), STGM_READ)))
        return nullptr;
    constexpr int pathCapacity = 32768;
    auto file = std::make_unique_for_overwrite<wchar_t[]>(pathCapacity);
    file[0] = L'\0';
    int index = 0;
    if (SUCCEEDED(link->GetIconLocation(file.get(), pathCapacity, &index)) &&
        file[0]) {
        if (!wcschr(file.get(), L'%')) {
            if (auto icon = resourceIcon(file.get(), index, size))
                return icon;
        } else {
            DWORD length = ExpandEnvironmentStringsW(file.get(), nullptr, 0);
            if (length && length <= pathCapacity) {
                auto expanded = std::make_unique_for_overwrite<wchar_t[]>(length);
                DWORD written = ExpandEnvironmentStringsW(file.get(), expanded.get(), length);
                if (written && written <= length)
                    if (auto icon = resourceIcon(expanded.get(), index, size))
                        return icon;
            }
        }
    }
    file[0] = L'\0';
    if (SUCCEEDED(link->GetPath(file.get(), pathCapacity, nullptr, SLGP_RAWPATH)) &&
        file[0] && equal(fs::path(file.get()).extension().wstring(), L".exe"))
        return resourceIcon(file.get(), 0, size);
    return nullptr;
}
// Share one lazy directory snapshot for a taskbar refresh or an open popup.
using PinnedIconLinks = std::map<wstring, std::vector<fs::path>, IgnoreCase>;
static PinnedIconLinks readPinnedIconLinks(const fs::path& dir) {
    PinnedIconLinks links;
    std::error_code ec;
    for (fs::directory_iterator i(dir, ec), end; !ec && i != end;
         i.increment(ec)) {
        if (!equal(i->path().extension().wstring(), L".lnk"))
            continue;
        auto id = shortcutId(i->path());
        if (!id.empty())
            links[id].push_back(i->path());
    }
    return links;
}
static HICON desktopIcon(const App& app,
                         int size,
                         std::optional<PinnedIconLinks>& pins) {
    auto path = fs::path(launchTarget(app));
    if (equal(path.extension().wstring(), L".lnk"))
        return shortcutIcon(path, size);
    if (equal(path.extension().wstring(), L".exe") && path.is_absolute())
        return resourceIcon(path, 0, size);
    if (!prefix(app.target, L"shell:AppsFolder\\"))
        return nullptr;
    auto id = app.id.empty() ? app.target.substr(wcslen(L"shell:AppsFolder\\"))
                             : app.id;
    if (!pins)
        pins.emplace(readPinnedIconLinks(pinnedLinks()));
    if (auto links = pins->find(id); links != pins->end())
        for (const auto& link : links->second)
            if (auto h = shortcutIcon(link, size))
                return h;
    auto item = shellItem(app.target);
    auto details = item ? item.try_as<IShellItem2>() : nullptr;
    static constexpr PROPERTYKEY targetKey = {
        {0xb9b4b3fc,
         0x2b51,
         0x4a42,
         {0xb5, 0xd8, 0x32, 0x41, 0x46, 0xaf, 0xcf, 0x25}},
        2};
    PWSTR raw = nullptr;
    if (details && SUCCEEDED(details->GetString(targetKey, &raw)) && raw) {
        fs::path file(raw);
        CoTaskMemFree(raw);
        if (equal(file.extension().wstring(), L".exe"))
            return resourceIcon(file, 0, size);
    }
    return nullptr;
}
static Pixels shellBitmap(const App& a) {
    auto item = shellItem(launchTarget(a));
    if (!item)
        return {};
    auto factory = item.try_as<IShellItemImageFactory>();
    HBITMAP image = nullptr;
    if (!factory ||
        FAILED(factory->GetImage(
            {48, 48}, SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK, &image)))
        return {};
    struct Guard {
        HBITMAP h;
        ~Guard() { DeleteObject(h); }
    } guard{image};
    BITMAP bm{};
    if (!GetObjectW(image, sizeof(bm), &bm) || bm.bmWidth < 1 ||
        bm.bmHeight < 1 || bm.bmWidth > 512 || bm.bmHeight > 512)
        return {};
    Pixels result{(int)bm.bmWidth, (int)bm.bmHeight, {}};
    result.data.resize(result.w * result.h);
    BITMAPINFO info{};
    info.bmiHeader = {
        sizeof(BITMAPINFOHEADER), bm.bmWidth, -bm.bmHeight, 1, 32, BI_RGB};
    auto dc = GetDC(nullptr);
    if (!dc)
        return {};
    int rows = GetDIBits(dc, image, 0, bm.bmHeight, result.data.data(), &info,
                         DIB_RGB_COLORS);
    ReleaseDC(nullptr, dc);
    if (rows != bm.bmHeight ||
        std::none_of(result.data.begin(), result.data.end(),
                     [](const Pixel& p) { return p[3] > 0; }))
        return {};
    return result;
}
static Pixels iconPixels(const App& a, std::optional<PinnedIconLinks>& pins) {
    constexpr int n = 48;
    Pixels result;
    HICON ico = desktopIcon(a, 0, pins);
    if (!ico) {
        auto bitmap = shellBitmap(a);
        if (!bitmap.data.empty())
            return bitmap;
        ico = shellIcon(a);
    }
    if (!ico)
        return result;
    struct IconGuard {
        HICON h;
        ~IconGuard() { DestroyIcon(h); }
    } iconGuard{ico};
    BITMAPINFO bi{};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), n, -n, 1, 32, BI_RGB};
    HDC dc = CreateCompatibleDC(nullptr);
    if (!dc)
        return result;
    BYTE* bits = nullptr;
    HBITMAP dib =
        CreateDIBSection(dc, &bi, DIB_RGB_COLORS, (void**)&bits, nullptr, 0);
    if (!dib) {
        DeleteDC(dc);
        return result;
    }
    auto old = SelectObject(dc, dib);
    struct CanvasGuard {
        HDC dc;
        HGDIOBJ old;
        HBITMAP dib;
        ~CanvasGuard() {
            SelectObject(dc, old);
            DeleteObject(dib);
            DeleteDC(dc);
        }
    } guard{dc, old, dib};
    std::vector<Pixel> dark(n * n);
    memset(bits, 0, n * n * 4);
    if (!DrawIconEx(dc, 0, 0, ico, n, n, 0, nullptr, DI_NORMAL))
        return result;
    GdiFlush();
    memcpy(dark.data(), bits, n * n * 4);
    memset(bits, 255, n * n * 4);
    if (!DrawIconEx(dc, 0, 0, ico, n, n, 0, nullptr, DI_NORMAL))
        return result;
    GdiFlush();
    // Two backgrounds also preserve transparency for classic AND-mask icons.
    for (int i = 0; i < n * n; i++) {
        auto& px = dark[i];
        int delta = 0;
        for (int ch = 0; ch < 3; ch++)
            delta += std::max(0, (int)bits[i * 4 + ch] - px[ch]);
        px[3] = static_cast<BYTE>(255 - std::min(255, (delta + 1) / 3));
        for (int ch = 0; ch < 3; ch++)
            px[ch] = std::min(px[ch], px[3]);
    }
    result.w = n;
    result.h = n;
    result.data = std::move(dark);
    return result;
}
static std::vector<Pixel> mosaicPixels(int n, const std::vector<Pixels>& apps) {
    std::vector<Pixel> pixels(n * n);
    for (int y = 0; y < n; y++)
        for (int x = 0; x < n; x++) {
            double u = (x + .5) / n, v = (y + .5) / n;
            double edge =
                .20 - std::hypot(std::max(std::abs(u - .5) - .26, 0.),
                                 std::max(std::abs(v - .5) - .26, 0.));
            if (edge <= 0)
                continue;
            Pixel& p = pixels[y * n + x];
            // Single anti-aliased neutral fill. The shell supplies the only stroke.
            p = Pixel{128, 128, 128, BYTE(apps.empty() ? 128 : 64)};
            p[3] = (BYTE)std::lround(p[3] * std::min(1., edge * n));
            size_t count = std::min<size_t>(apps.size(), 4);
            for (size_t i = 0; i < count; i++) {
                double side = count == 1 ? .80 : .425;
                double cx = count == 1 || (count == 3 && i == 2)
                                ? .5
                                : (i % 2 ? .715 : .285);
                double cy = count <= 2 ? .5 : (i / 2 ? .715 : .285);
                double sx = (u - cx) / side + .5, sy = (v - cy) / side + .5;
                if (sx < 0 || sx >= 1 || sy < 0 || sy >= 1)
                    continue;
                const auto& im = apps[i];
                if (im.data.empty()) {
                    if (sx > .16 && sx < .84 && sy > .16 && sy < .84)
                        p = {215, 198, 180, 255};
                    break;
                }
                const auto& q =
                    im.data[(int)(sy * im.h) * im.w + (int)(sx * im.w)];
                double alpha = q[3] / 255., back = (1 - alpha) * p[3] / 255.,
                       total = alpha + back;
                if (total > 0)
                    for (int ch = 0; ch < 3; ch++)
                        p[ch] = (BYTE)std::clamp(
                            std::lround((q[ch] + p[ch] * back) / total), 0L,
                            255L);
                p[3] = (BYTE)std::lround(total * 255);
                break;
            }
        }
    return pixels;
}
// An executable contains its own icon. Shortcuts and shell items may delegate
// to other files, so resolve them again when the visible membership changes.
struct ExeStamp {
    ULONGLONG written, size;
    bool operator==(const ExeStamp&) const = default;
};
static std::optional<ExeStamp> executableStamp(const wstring& target) {
    if (target.size() < 5 ||
        _wcsicmp(target.c_str() + target.size() - 4, L".exe") ||
        !fs::path(target).is_absolute())
        return {};
    WIN32_FILE_ATTRIBUTE_DATA info{};
    if (!GetFileAttributesExW(target.c_str(), GetFileExInfoStandard, &info))
        return {};
    const auto written =
        (ULONGLONG(info.ftLastWriteTime.dwHighDateTime) << 32) |
        info.ftLastWriteTime.dwLowDateTime;
    const auto size = (ULONGLONG(info.nFileSizeHigh) << 32) | info.nFileSizeLow;
    return ExeStamp{written, size};
}
struct PreviewIconSource {
    wstring target, savedShortcut, id;
    bool matches(const App& app) const {
        return equal(target, app.target) && equal(savedShortcut, app.savedShortcut) &&
               equal(id, app.id);
    }
    bool operator==(const PreviewIconSource&) const = default;
};
// Shell providers run on a worker. XAML bitmaps belong to the taskbar thread.
struct Preview {
    std::array<std::optional<ExeStamp>, 4> stamps{};
    std::vector<PreviewIconSource> sources;
    std::vector<Pixels> icons;
};
struct PaintedPreview {
    std::shared_ptr<const Preview> pixels;
    M::Imaging::WriteableBitmap image{nullptr};
};
[[clang::no_destroy]] static std::optional<std::map<wstring, PaintedPreview>> previews;
static std::shared_ptr<const Preview> previewFor(
    const AppFolder& folder, const std::shared_ptr<const Preview>& cached,
    std::optional<PinnedIconLinks>& pins, const fs::path& directory,
    const std::atomic<bool>& cancelled) {
    const size_t count = std::min<size_t>(4, folder.apps.size());
    if (cached && cached->sources.size() == count &&
        std::equal(cached->sources.begin(), cached->sources.end(), folder.apps.begin(),
                   [](const auto& source, const App& app) { return source.matches(app); }))
        return cached;
    auto next = std::make_shared<Preview>();
    next->sources.reserve(count);
    next->icons.reserve(count);
    for (size_t i = 0; i < count; ++i) {
        if (stopping || cancelled)
            return {};
        const auto& app = folder.apps[i];
        next->sources.push_back({app.target, app.savedShortcut, app.id});
        auto& stamp = next->stamps[i];
        stamp = executableStamp(app.target);
        if (cached && stamp) {
            auto old = std::find_if(cached->sources.begin(), cached->sources.end(),
                                    [&](const auto& source) { return source.matches(app); });
            const auto slot = static_cast<size_t>(old - cached->sources.begin());
            if (old != cached->sources.end() && cached->stamps[slot] == stamp &&
                !cached->icons[slot].data.empty()) {
                next->icons.push_back(cached->icons[slot]);
                continue;
            }
        }
        if (app.savedShortcut.empty()) {
            next->icons.push_back(iconPixels(app, pins));
        } else {
            // Keep the original identity in sources and resolve the private link against
            // this pass's directory. The store can be reloaded while a provider is busy.
            auto resolved = app;
            resolved.target = launchTarget(app, directory);
            resolved.savedShortcut.clear();
            next->icons.push_back(iconPixels(resolved, pins));
        }
    }
    return next;
}
static constexpr int kPreviewSize = 112;
static std::vector<Pixel> previewFrame(const std::vector<Pixels>& icons) {
    auto frame = mosaicPixels(kPreviewSize, icons);
    for (auto& px : frame)
        for (int c = 0; c < 3; c++)
            px[c] = (BYTE)((px[c] * px[3] + 127) / 255);
    return frame;
}
static M::Imaging::WriteableBitmap previewBitmap(const std::vector<Pixel>& frame) {
    M::Imaging::WriteableBitmap image(kPreviewSize, kPreviewSize);
    auto buf = image.PixelBuffer().as<::Windows::Storage::Streams::IBufferByteAccess>();
    BYTE* dest = nullptr;
    winrt::check_hresult(buf->Buffer(&dest));
    memcpy(dest, frame.data(), frame.size() * sizeof(Pixel));
    image.Invalidate();
    return image;
}
struct FolderPreviewJob {
    AppFolder folder;
    std::shared_ptr<const Preview> pixels;
    std::vector<Pixel> frame;
    bool legacyPin{};
};
struct FolderPreviewPass {
    unsigned revision{};
    fs::path directory;
    std::vector<FolderPreviewJob> jobs;
    std::atomic<bool> cancelled{}, notified{}, finished{};
    std::atomic<size_t> completed{};
    size_t delivered{};  // UI thread only
};
[[clang::no_destroy]] static std::shared_ptr<FolderPreviewPass> previewPass;
[[clang::no_destroy]] static std::optional<std::thread> previewThread;
static void cancelPreviews() {
    if (previewPass)
        previewPass->cancelled = true;
}
static void stopPreviewThread() {
    cancelPreviews();
    if (previewThread) {
        previewThread->join();
        previewThread.reset();
    }
    previewPass.reset();
}
static void loadFolderPreviews(const std::shared_ptr<FolderPreviewPass>& pass, HWND notify) {
    auto wake = [&] {
        if (!stopping && !pass->notified.exchange(true) &&
            !PostMessageW(notify, kPreviewReady, 0, 0) &&
            !SendNotifyMessageW(notify, kPreviewReady, 0, 0))
            pass->notified = false;
    };
    const auto hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    if (SUCCEEDED(hr)) {
        std::optional<PinnedIconLinks> pins;
        for (auto& job : pass->jobs) {
            if (stopping || pass->cancelled)
                break;
            bool changed = false;
            try {
                auto pixels = previewFor(job.folder, job.pixels, pins, pass->directory, pass->cancelled);
                if (!pixels || stopping || pass->cancelled)
                    break;
                changed = pixels != job.pixels;
                if (changed && !pixels->icons.empty())
                    job.frame = previewFrame(pixels->icons);
                job.pixels = std::move(pixels);
                if (validFolderId(job.folder.id)) {
                    std::error_code ec;
                    job.legacyPin = fs::exists(pinPaths(job.folder, pass->directory).art, ec);
                }
            } catch (...) {
                job.pixels.reset();
                Wh_Log(L"Folder preview unavailable: %08X", winrt::to_hresult());
            }
            // Publish only fully written slots. The worker never touches them again.
            ++pass->completed;
            if (changed || job.legacyPin)
                wake();
        }
        CoUninitialize();
    }
    pass->finished = true;
    wake();
}
static bool previewTimerPending{};
static void requestPreviewTick() {
    if (!stopping && controller && !previewTimerPending)
        previewTimerPending = SetTimer(controller, kPreviewTimer, USER_TIMER_MINIMUM, nullptr) ||
                              PostMessageW(controller, kRunPreviewTick, 0, 0);
}
static void startPreviewPass() {
    if (previewThread || !ui->previewsPending || ui->rootDetached || ui->painted != revision ||
        stopping)
        return;
    auto pass = std::make_shared<FolderPreviewPass>();
    pass->revision = revision;
    pass->directory = config.parent_path();
    pass->jobs.reserve(groups.size());
    for (const auto& folder : groups) {
        auto& job = pass->jobs.emplace_back();
        job.folder.id = folder.id;
        job.folder.name = folder.name;
        const auto count = std::min<size_t>(4, folder.apps.size());
        job.folder.apps.assign(folder.apps.begin(), folder.apps.begin() + count);
        job.pixels = previews->at(folder.id).pixels;
    }
    previewThread.emplace(loadFolderPreviews, pass, controller);
    previewPass = std::move(pass);
    ui->previewsPending = false;
}
#pragma pack(push, 1)
struct IcoHeader {
    WORD reserved, type, count;
};
struct IcoEntry {
    BYTE w, h, colors, reserved;
    WORD planes, depth;
    DWORD size, offset;
};
#pragma pack(pop)
static void writeMosaic(const std::vector<Pixels>& apps, const fs::path& target) {
    constexpr int sizes[] = {24, 32, 48, 64};
    std::vector<IcoEntry> entries;
    DWORD off = sizeof(IcoHeader) + ARRAYSIZE(sizes) * sizeof(IcoEntry);
    for (int n : sizes) {
        DWORD len =
            sizeof(BITMAPINFOHEADER) + n * n * 4 + ((n + 31) / 32) * 4 * n;
        entries.push_back({(BYTE)n, (BYTE)n, 0, 0, 1, 32, len, off});
        off += len;
    }
    auto temp = target.parent_path() / (guid() + L".tmp");
    try {
        std::ofstream os(temp, std::ios::binary);
        os.exceptions(std::ios::badbit | std::ios::failbit);
        auto put = [&](const void* p, size_t size) {
            os.write((const char*)p, size);
        };
        IcoHeader head{0, 1, ARRAYSIZE(sizes)};
        put(&head, sizeof(head));
        put(entries.data(), entries.size() * sizeof(IcoEntry));
        for (int n : sizes) {
            auto px = mosaicPixels(n, apps);
            BITMAPINFOHEADER hdr{sizeof(hdr), n, 2 * n, 1, 32, BI_RGB};
            put(&hdr, sizeof(hdr));
            for (int y = n - 1; y >= 0; y--)
                put(px.data() + y * n, 4 * n);
            int stride = ((n + 31) / 32) * 4;
            std::vector<BYTE> mask(stride * n);
            for (int y = 0; y < n; y++)
                for (int x = 0; x < n; x++)
                    if (!px[(n - y - 1) * n + x][3])
                        mask[y * stride + x / 8] |= (BYTE)(128 >> (x % 8));
            put(mask.data(), mask.size());
        }
        os.close();
        if (!MoveFileExW(temp.c_str(), target.c_str(),
                         MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
            winrt::throw_last_error();
    } catch (...) {
        DeleteFileW(temp.c_str());
        throw;
    }
}
static void notifyLink(const fs::path& p, LONG what = SHCNE_UPDATEITEM) {
    SHChangeNotify(what, SHCNF_PATHW | SHCNF_FLUSHNOWAIT, p.c_str(), nullptr);
}
static void writePinLink(const AppFolder& f,
                         const PinPaths& p,
                         const fs::path& dest) {
    com_ptr<IShellLinkW> link;
    winrt::check_hresult(CoCreateInstance(CLSID_ShellLink, nullptr,
                                          CLSCTX_INPROC_SERVER,
                                          IID_PPV_ARGS(link.put())));
    winrt::check_hresult(
        link->SetPath((knownPath(FOLDERID_Windows) / L"explorer.exe").c_str()));
    winrt::check_hresult(
        link->SetArguments((L"\"" + p.fallback.wstring() + L"\"").c_str()));
    winrt::check_hresult(link->SetDescription(f.name.c_str()));
    winrt::check_hresult(link->SetIconLocation(p.art.c_str(), 0));
    auto props = link.as<IPropertyStore>();
    auto setText = [&](REFPROPERTYKEY k, const wstring& s) {
        PROPVARIANT v{};
        v.vt = VT_LPWSTR;
        v.pwszVal = const_cast<PWSTR>(s.c_str());
        winrt::check_hresult(props->SetValue(k, v));
    };
    setText(kModelId, pinId(f.id));
    setText(kPinTitle, f.name);
    winrt::check_hresult(props->Commit());
    auto temp = dest.parent_path() / (guid() + L".lnk");
    try {
        winrt::check_hresult(link.as<IPersistFile>()->Save(temp.c_str(), TRUE));
        if (!MoveFileExW(temp.c_str(), dest.c_str(),
                         MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
            winrt::throw_last_error();
    } catch (...) {
        DeleteFileW(temp.c_str());
        throw;
    }
}

struct PinStamp {
    wstring name;
    std::vector<PreviewIconSource> sources;
};
static std::map<wstring, PinStamp> pinStamps;

// Only clean files generated by this mod, inside its own private directory.
static void cleanPinFiles(const AppFolder& folder, bool removeFolder) {
    auto p = pinPaths(folder);
    auto dir = p.art.parent_path();
    if (!isRealDirectory(dir.parent_path()) || !isRealDirectory(dir))
        return;
    std::error_code ec;
    auto cleanTemporary = [&](const fs::path& directory, PCWSTR extension) {
        for (fs::directory_iterator it(directory, ec), end; !ec && it != end;
             it.increment(ec)) {
            auto path = it->path();
            if (validFolderId(path.stem().wstring()) &&
                equal(path.extension().wstring(), extension) &&
                fs::is_regular_file(it->symlink_status(ec)))
                fs::remove(path, ec);
        }
        ec.clear();
    };
    cleanTemporary(dir, L".tmp");
    if (isRealDirectory(p.links)) {
        // A user is allowed to give the folder a GUID as its display name.
        for (fs::directory_iterator it(p.links, ec), end; !ec && it != end;
             it.increment(ec)) {
            auto path = it->path();
            if (!equal(path.extension().wstring(), L".lnk") ||
                !fs::is_regular_file(it->symlink_status(ec)))
                continue;
            if (!removeFolder && equal(path.wstring(), p.link.wstring()))
                continue;
            auto id = shortcutId(path);
            if (equal(id, pinId(folder.id)) ||
                (id.empty() && validFolderId(path.stem().wstring())))
                fs::remove(path, ec);
        }
    }
    if (removeFolder) {
        if (isRealDirectory(p.links))
            fs::remove(p.links, ec);
        if (isRealDirectory(p.fallback))
            fs::remove(p.fallback, ec);
        fs::remove(p.art, ec);
        fs::remove(dir, ec);
    }
}

static void cleanUnusedPins() {
    try {
        auto directory = config.parent_path() / L"Pin";
        if (!isRealDirectory(directory))
            return;
        for (const auto& entry : fs::directory_iterator(directory)) {
            auto id = entry.path().filename().wstring();
            if (!validFolderId(id) || !isRealDirectory(entry.path()))
                continue;
            if (auto folder = lookup(groups, id))
                cleanPinFiles(*folder, false);
            else {
                AppFolder removed{id, uiText(UiString::Title), {}};
                cleanPinFiles(removed, true);
            }
        }
    } catch (...) {
        Wh_Log(L"Folder shortcut cleanup deferred.");
    }
}

static void refreshExistingPin(const AppFolder& folder, const Preview& preview) {
    const auto p = pinPaths(folder);
    // Earlier versions created this preview only for explicitly prepared pins.
    if (!fs::exists(p.art))
        return;
    const bool priorLink = fs::exists(p.link);
    auto previous = pinStamps.find(folder.id);
    const bool sameName =
        previous != pinStamps.end() && previous->second.name == folder.name;
    const bool sameIcons =
        previous != pinStamps.end() && previous->second.sources == preview.sources;
    if (sameName && sameIcons && priorLink)
        return;
    fs::create_directories(p.links);
    fs::create_directories(p.fallback);
    const bool updateArt = !sameIcons &&
        std::none_of(preview.icons.begin(), preview.icons.end(),
                     [](const Pixels& icon) { return icon.data.empty(); });
    if (updateArt) {
        writeMosaic(preview.icons, p.art);
        notifyLink(p.art);
    }
    if (!priorLink || !sameName) {
        writePinLink(folder, p, p.link);
        notifyLink(p.link, priorLink ? SHCNE_UPDATEITEM : SHCNE_CREATE);
        cleanPinFiles(folder, false);
    }
    auto& stamp = pinStamps[folder.id];
    stamp.name = folder.name;
    if (updateArt)
        stamp.sources = preview.sources;
}
static void createFolder() {
    loadModel();
    auto n = nameDialog(L"", uiText(UiString::CreateTitle));
    if (n.empty())
        return;
    auto id = guid();
    edit([&](Model& m) { m.push_back({id, n, {}}); });
}
struct Menu {
    HMENU h = CreatePopupMenu();
    ~Menu() {
        if (h)
            DestroyMenu(h);
    }
    void item(UINT id, const wstring& s) {
        wstring escaped;
        for (auto c : s) {
            escaped += c;
            if (c == L'&')
                escaped += c;
        }
        AppendMenuW(h, MF_STRING, id, escaped.c_str());
    }
    void sep() { AppendMenuW(h, MF_SEPARATOR, 0, nullptr); }
    UINT show(HWND owner = nullptr,
              TPMPARAMS* placement = nullptr,
              const POINT* position = nullptr) {
        ModalScope modal(ModalKind::Menu);
        if (!modal)
            return 0;
        POINT pt{};
        if (position)
            pt = *position;
        else if (placement)
            pt = {placement->rcExclude.right, placement->rcExclude.top};
        else
            GetCursorPos(&pt);
        if (!owner)
            owner = tray();
        SetForegroundWindow(owner);
        UINT flags = TPM_RETURNCMD | TPM_RIGHTBUTTON;
        if (!placement)
            flags |= TPM_NONOTIFY;
        if (placement || GetSystemMetrics(SM_MENUDROPALIGNMENT))
            flags |= TPM_RIGHTALIGN;
        const auto result =
            TrackPopupMenuEx(h, flags, pt.x, pt.y, owner, placement);
        return stopping ? 0 : result;
    }
};
static void moveTo(const wstring& dest, const App& a) {
    editMove([&](Model& m) { transfer(m, dest, a); });
}
static bool appFile(const fs::path&);
static std::optional<App> fromPath(wstring path) {
    path = fs::path(path).make_preferred().wstring();
    auto ext = fs::path(path).extension().wstring();
    if (!appFile(path))
        return {};
    wstring id = equal(ext, L".lnk") ? shortcutId(path) : L"";
    if (prefix(id, kPinPrefix))
        return {};
    auto item = shellItem(path);
    if (!item)
        return {};
    wstring name = display(item.get(), SIGDN_NORMALDISPLAY);
    return App{id, name.empty() ? fs::path(path).stem().wstring() : name, path};
}
enum : UINT { kFilesDone = WM_APP + 540, kCatalogDone, kScanChoices, kChoicesDone };
[[clang::no_destroy]] static std::optional<std::thread> fileThread, catalogThread, choicesThread;
static std::atomic<HWND> fileWindow{};
static std::atomic<bool> filesReady = false, catalogReady = false;
static std::vector<App> selectedApps;
static wstring fileDestination;
static std::vector<App> installedApps, incomingApps;
static ULONGLONG catalogTime = 0;
static uint64_t catalogGeneration = 0;
static bool catalogFailed = false, incomingFailed = false;
static bool appFile(const fs::path& file) {
    auto ext = file.extension().wstring();
    return equal(ext, L".lnk") || equal(ext, L".exe") || equal(ext, L".url") ||
           equal(ext, L".appref-ms");
}
static wstring windowText(HWND w) {
    wstring s(GetWindowTextLengthW(w) + 1, L'\0');
    int n = GetWindowTextW(w, s.data(), (int)s.size());
    s.resize(n);
    return s;
}
// The system picker runs its modal loop on a dedicated STA. Its invisible
// owner lets the same thread dismiss Show during mod unload.
static constexpr HRESULT kPickerCancelled = HRESULT_FROM_WIN32(ERROR_CANCELLED);
static LRESULT CALLBACK pickerOwnerProc(HWND w, UINT msg, WPARAM wp, LPARAM lp,
                                        UINT_PTR id, DWORD_PTR data) {
    if (msg == WM_CLOSE || (msg == WM_TIMER && wp == id)) {
        if (msg == WM_CLOSE)
            SetTimer(w, id, 50, nullptr);
        reinterpret_cast<IFileOpenDialog*>(data)->Close(kPickerCancelled);
        return 0;
    }
    return DefSubclassProc(w, msg, wp, lp);
}
static HRESULT chooseAppFiles(RECT anchor, std::vector<App>& apps) {
    com_ptr<IFileOpenDialog> dialog;
    winrt::check_hresult(CoCreateInstance(CLSID_FileOpenDialog, nullptr,
                                          CLSCTX_INPROC_SERVER, IID_PPV_ARGS(dialog.put())));
    constexpr GUID client = {0x64cfcb1e, 0xcbc9, 0x451e,
                             {0x86, 0xee, 0x6e, 0x39, 0xcc, 0x50, 0x1a, 0xdf}};
    dialog->SetClientGuid(client);
    FILEOPENDIALOGOPTIONS options{};
    winrt::check_hresult(dialog->GetOptions(&options));
    winrt::check_hresult(dialog->SetOptions(options | FOS_FORCEFILESYSTEM | FOS_ALLOWMULTISELECT |
        FOS_NOCHANGEDIR | FOS_PATHMUSTEXIST | FOS_FILEMUSTEXIST |
        FOS_NODEREFERENCELINKS | FOS_DONTADDTORECENT));
    COMDLG_FILTERSPEC filter{uiText(UiString::Apps), L"*.lnk;*.url;*.exe;*.appref-ms"};
    winrt::check_hresult(dialog->SetFileTypes(1, &filter));
    com_ptr<IShellItem> desktop;
    if (SUCCEEDED(SHGetKnownFolderItem(FOLDERID_Desktop, KF_FLAG_DEFAULT, nullptr,
                                       IID_PPV_ARGS(desktop.put()))))
        dialog->SetDefaultFolder(desktop.get());

    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(MonitorFromRect(&anchor, MONITOR_DEFAULTTONEAREST), &mi);
    const auto& area = mi.rcWork;
    HWND owner = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, L"STATIC", L"",
                                 WS_POPUP, (area.left + area.right) / 2,
                                 (area.top + area.bottom) / 2, 1, 1, nullptr, nullptr,
                                 moduleInstance(), nullptr);
    if (!owner)
        winrt::throw_last_error();
    struct Owner {
        HWND w;
        ~Owner() {
            fileWindow.store(nullptr);
            DestroyWindow(w);
        }
    } lifetime{owner};
    if (!SetWindowSubclass(owner, pickerOwnerProc, 1, reinterpret_cast<DWORD_PTR>(dialog.get())))
        return E_FAIL;
    fileWindow.store(owner);
    if (stopping)
        return kPickerCancelled;
    HRESULT hr = dialog->Show(owner);
    if (FAILED(hr) || stopping)
        return hr;
    com_ptr<IShellItemArray> items;
    winrt::check_hresult(dialog->GetResults(items.put()));
    DWORD count = 0;
    winrt::check_hresult(items->GetCount(&count));
    for (DWORD i = 0; i < count && !stopping; ++i) {
        com_ptr<IShellItem> item;
        winrt::check_hresult(items->GetItemAt(i, item.put()));
        if (auto app = fromPath(display(item.get(), SIGDN_FILESYSPATH)))
            apps.push_back(std::move(*app));
    }
    return apps.empty() ? S_FALSE : S_OK;
}
static HRESULT filesStatus = S_OK;
static bool browse(const wstring& dest, HWND notify, RECT anchor) {
    if (stopping || !notify)
        return false;
    if (fileThread) {
        if (HWND owner = fileWindow.load()) {
            HWND dialog = GetLastActivePopup(owner);
            if (dialog != owner && IsWindowVisible(dialog))
                SetForegroundWindow(dialog);
        }
        return false;
    }
    fileDestination = dest;
    filesReady = false;
    fileThread.emplace([notify, anchor] {
        std::vector<App> apps;
        HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
        if (SUCCEEDED(hr)) {
            try {
                hr = stopping ? kPickerCancelled : chooseAppFiles(anchor, apps);
            } catch (...) {
                hr = winrt::to_hresult();
            }
            CoUninitialize();
        }
        if (FAILED(hr))
            apps.clear();
        selectedApps = std::move(apps);
        filesStatus = hr;
        filesReady = true;
        if (!stopping)
            PostMessageW(notify, kFilesDone, 0, 0);
    });
    return true;
}

static std::vector<App> readAppCatalog() {
    std::vector<App> result;
    com_ptr<IShellItem> folder;
    com_ptr<IEnumShellItems> items;
    if (SUCCEEDED(SHGetKnownFolderItem(FOLDERID_AppsFolder, KF_FLAG_DEFAULT,
                                       nullptr, IID_PPV_ARGS(folder.put()))) &&
        SUCCEEDED(folder->BindToHandler(nullptr, BHID_EnumItems,
                                        IID_PPV_ARGS(items.put())))) {
        while (!stopping) {
            com_ptr<IShellItem> entry;
            ULONG count = 0;
            if (items->Next(1, entry.put(), &count) != S_OK || !count)
                break;
            auto id = display(entry.get(), SIGDN_PARENTRELATIVEPARSING);
            if (id.empty() || prefix(id, kPinPrefix))
                continue;
            auto name = display(entry.get(), SIGDN_NORMALDISPLAY);
            if (!name.empty())
                result.push_back({id, name, L"shell:AppsFolder\\" + id});
        }
    }
    if (result.empty() && !stopping) {
        for (const auto& root : {FOLDERID_Programs, FOLDERID_CommonPrograms}) {
            PWSTR raw = nullptr;
            if (FAILED(SHGetKnownFolderPath(root, 0, nullptr, &raw)))
                continue;
            fs::path path(raw);
            CoTaskMemFree(raw);
            std::error_code ec;
            for (fs::recursive_directory_iterator it(
                     path, fs::directory_options::skip_permission_denied, ec),
                 end;
                 !ec && it != end && !stopping; it.increment(ec)) {
                if (!equal(it->path().extension().wstring(), L".lnk"))
                    continue;
                if (auto a = fromPath(it->path().wstring()))
                    result.push_back(std::move(*a));
            }
        }
    }
    std::sort(result.begin(), result.end(), [](const App& a, const App& b) {
        return _wcsicmp(a.name.c_str(), b.name.c_str()) < 0;
    });
    return result;
}
static bool collectCatalog() {
    if (!catalogThread.has_value() || !catalogReady.load())
        return false;
    catalogThread->join();
    catalogThread.reset();
    ++catalogGeneration;
    installedApps = std::move(incomingApps);
    catalogFailed = incomingFailed;
    catalogReady = false;
    catalogTime = GetTickCount64();
    return true;
}
static void wantCatalog(HWND notify) {
    collectCatalog();
    if (stopping || !notify || catalogThread.has_value() ||
        (catalogTime &&
         GetTickCount64() - catalogTime < (catalogFailed ? 10000 : 120000)))
        return;
    catalogThread.emplace([notify] {
        auto init = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        std::vector<App> apps;
        try {
            if (SUCCEEDED(init) && !stopping)
                apps = readAppCatalog();
        } catch (...) {
        }
        if (SUCCEEDED(init))
            CoUninitialize();
        incomingFailed = apps.empty();
        incomingApps = std::move(apps);
        catalogReady = true;
        if (!stopping)
            PostMessageW(notify, kCatalogDone, 0, 0);
    });
}
using TermList = std::vector<std::wstring_view>;
static TermList searchTerms(const wstring& query) {
    TermList terms;
    for (size_t i = query.find_first_not_of(L" \t"); i != wstring::npos;) {
        auto end = query.find_first_of(L" \t", i);
        terms.emplace_back(query.data() + i,
                           (end == wstring::npos ? query.size() : end) - i);
        i = end == wstring::npos ? end : query.find_first_not_of(L" \t", end);
    }
    return terms;
}
static bool matchName(const wstring& name, const TermList& terms) {
    for (auto term : terms)
        if (FindNLSStringEx(
                LOCALE_NAME_USER_DEFAULT,
                FIND_FROMSTART | NORM_IGNORECASE | NORM_IGNORENONSPACE,
                name.data(), (int)name.size(), term.data(), (int)term.size(),
                nullptr, nullptr, nullptr, 0) < 0)
            return false;
    return true;
}
struct AppSearch {
    struct Entry {
        const App* app;
        size_t id, path;
    };
    std::vector<Entry> entries;
    std::vector<BYTE> used;
    std::optional<uint64_t> generation;

    void build(const std::vector<App>& members,
               const std::vector<App>& pins,
               const std::vector<App>& catalog,
               uint64_t version) {
        generation.reset();
        entries.clear();
        std::map<wstring, size_t, IgnoreCase> ids, paths;
        size_t count = 1;  // Key zero matches this launch entry only by path.
        auto key = [&](auto& map, const wstring& value) {
            auto [pos, inserted] = map.try_emplace(value, count);
            if (inserted)
                ++count;
            return pos->second;
        };
        auto identify = [&](const App& a) {
            return Entry{&a, usesAppIdForMembership(a) ? key(ids, a.id) : 0,
                         key(paths, a.target)};
        };
        for (const auto& a : members)
            identify(a);
        size_t firstFree = count;
        auto add = [&](const std::vector<App>& apps) {
            for (const auto& a : apps) {
                auto e = identify(a);
                if ((!e.id || e.id >= firstFree) && e.path >= firstFree)
                    entries.push_back(e);
            }
        };
        add(pins);
        add(catalog);
        used.resize(count);
        generation = version;
    }
    void filter(const TermList& terms, std::vector<App>& result) {
        result.clear();
        std::fill(used.begin(), used.end(), 0);
        for (const auto& e : entries) {
            if (used[e.path] || (e.id && used[e.id]) ||
                !matchName(e.app->name, terms))
                continue;
            result.push_back(*e.app);
            used[e.path] = 1;
            if (e.id)
                used[e.id] = 1;
        }
    }
};

static void stopRunningWorker();
static void stopWorkers() {
    stopPreviewThread();
    stopRunningWorker();
    if (HWND w = fileWindow.load())
        PostMessageW(w, WM_CLOSE, 0, 0);
    if (fileThread) {
        fileThread->join();
        fileThread.reset();
    }
    if (catalogThread) {
        catalogThread->join();
        catalogThread.reset();
    }
    if (choicesThread) {
        choicesThread->join();
        choicesThread.reset();
    }
}

static void beginAdding(const wstring&);
static void removeFolderPin(wstring);
// Explorer sends these values to the shell host. Keep them stable across updates.
enum class FolderAction {
    Add = 1,
    Rename,
    Create,
    Remove,
    Move = 6,
    Open,
    Launch
};
struct MenuAction {
    FolderAction kind;
    wstring folder;
    wstring label;
    wstring target{};
};
static C::Symbol menuSymbol(FolderAction action) {
    using S = C::Symbol;
    switch (action) {
        case FolderAction::Add:
            return S::Add;
        case FolderAction::Rename:
            return S::Rename;
        case FolderAction::Create:
            return S::NewFolder;
        case FolderAction::Remove:
            return S::Delete;
        case FolderAction::Move:
            return S::MoveToFolder;
        case FolderAction::Open:
            return S::Folder;
        case FolderAction::Launch:
            return S::OpenFile;
    }
    return S::Folder;
}
static std::vector<MenuAction> taskbarFolderActions(const AppFolder& folder) {
    std::vector<MenuAction> result;
    result.reserve(folder.apps.size() + 4);
    result.push_back(
        {FolderAction::Open, folder.id, uiText(UiString::OpenFolder)});
    for (const auto& app : folder.apps)
        result.push_back(
            {FolderAction::Launch, folder.id, app.name, app.target});
    result.push_back(
        {FolderAction::Add, folder.id, uiText(UiString::AddAppsMenu)});
    result.push_back(
        {FolderAction::Rename, folder.id, uiText(UiString::RenameMenu)});
    result.push_back(
        {FolderAction::Remove, folder.id, uiText(UiString::RemoveMenu)});
    return result;
}
static const App* menuMember(const MenuAction& action) {
    const auto* folder = lookup(groups, action.folder);
    if (!folder)
        return nullptr;
    auto it = std::find_if(
        folder->apps.begin(), folder->apps.end(),
        [&](const App& a) { return equal(a.target, action.target); });
    return it != folder->apps.end() ? &*it : nullptr;
}
static void openMenuFolder(const wstring&);
static void launchMenuMember(const MenuAction&);
static std::vector<MenuAction> folderActions(const wstring& dest) {
    return {
        {FolderAction::Add, dest, uiText(UiString::AddAppsMenu)},
        {FolderAction::Rename, dest, uiText(UiString::RenameMenu)},
        {FolderAction::Create, {}, uiText(UiString::CreateMenu)},
        {FolderAction::Remove, dest, uiText(UiString::RemoveMenu)}};
}
// Jump Lists can identify a shortcut only after the XAML context event.
// A path identifies a particular profile. An app ID alone is safe only when
// it identifies a single destination, even if several folders share a name.
static const AppFolder* appMenuOwner(const Model& folders, const wstring& id,
                                     const wstring& path) {
    const auto shellTarget = id.empty() ? wstring{} : L"shell:AppsFolder\\" + id;
    const AppFolder* candidate = nullptr;
    bool ambiguous = false;
    for (const auto& folder : folders) {
        for (const auto& app : folder.apps) {
            if (!path.empty() &&
                (equal(path, app.target) ||
                 (!app.savedShortcut.empty() && equal(path, savedShortcutPath(app).wstring()))))
                return &folder;
            if (id.empty() || !(equal(id, app.id) || equal(id, app.target) ||
                                equal(shellTarget, app.target)))
                continue;
            if (candidate && candidate != &folder)
                ambiguous = true;
            candidate = &folder;
        }
    }
    return ambiguous ? nullptr : candidate;
}
static std::vector<MenuAction> appActions(const Model& folders, const AppFolder* owner) {
    std::vector<MenuAction> result;
    result.reserve(folders.size());
    for (const auto& f : folders) {
        if (&f == owner)
            continue;
        result.push_back(
            {FolderAction::Move, f.id, formatUi(UiString::MoveNamed, f.name)});
    }
    if (folders.empty())
        result.push_back(
            {FolderAction::Create, {}, uiText(UiString::CreateMenu)});
    return result;
}
static void runFolderAction(MenuAction action) {
    if (action.kind == FolderAction::Create) {
        closePanel();
        createFolder();
        return;
    }
    auto f = lookup(groups, action.folder);
    if (!f)
        return;
    if (action.kind == FolderAction::Add) {
        beginAdding(action.folder);
        return;
    }
    if (action.kind == FolderAction::Open) {
        openMenuFolder(action.folder);
        return;
    }
    if (action.kind == FolderAction::Launch) {
        launchMenuMember(action);
        return;
    }
    wstring name = f->name;
    closePanel();
    switch (action.kind) {
        case FolderAction::Rename: {
            auto n = nameDialog(name, uiText(UiString::RenameTitle));
            if (!n.empty())
                edit([&](Model& m) {
                    if (auto g = lookup(m, action.folder))
                        g->name = n;
                });
            break;
        }
        case FolderAction::Remove:
            if (confirmRemove(name))
                removeFolderPin(action.folder);
            break;
        default:
            break;
    }
}
// This menu belongs to the three-dot button inside our own folder panel.
static void manage(wstring dest);

static void click(Button const& b,
                  std::vector<std::function<void()>>& bag,
                  std::function<void()> fn) {
    auto t = b.Click([fn](auto&&, auto&&) {
        try {
            if (!stopping)
                fn();
        } catch (...) {
            Wh_Log(L"Folder action failed.");
        }
    });
    bag.push_back([w = winrt::make_weak(b), t]() {
        if (auto v = w.get())
            v.Click(t);
    });
}
static void showFolder(const wstring&, FrameworkElement const&);
// The taskbar's XAML island can be only as tall as the taskbar itself.
static constexpr wchar_t kPanelClass[] = L"TaskbarFoldersXaml.AppPanel.04";
enum : UINT {
    kApps = 101,
    kAdd,
    kMore,
    kFilter,
    kLens,
    kPrev,
    kNext,
    kPager,
    kTitle,
    kNameEdit,
    kBack,
    kOpenApp = WM_APP + 501,
    kClosePanel,
    kCheckActivation,
    kPanelFrame,
    kRunningReady,
    kMenuLaunchReady,
    kPanelEffectsChanged
};
static double motionTime() {
    using namespace std::chrono;
    return duration<double, std::milli>(steady_clock::now().time_since_epoch())
        .count();
}
struct Ease {
    double start{}, end{};
    double since{};
    unsigned duration{};
    bool active(double now) const { return duration && now - since < duration; }
    double value(double now) const {
        if (!active(now))
            return end;
        double left = 1.0 - std::max(0., now - since) / duration;
        return end + (start - end) * left * left * left;
    }
    bool damage(double now, bool& active) {
        if (!duration)
            return false;
        if (this->active(now))
            active = true;
        else
            set(end);
        return true;
    }
    void set(double v) {
        start = end = v;
        duration = 0;
    }
    void to(double v, unsigned ms, double now) {
        if (v == end)
            return;
        start = value(now);
        end = v;
        since = now;
        duration = start == end ? 0 : ms;
    }
};
// A critically damped spring carries both position and signed velocity across
// reversals.
struct Slide : Ease {
    double speed{};
    static constexpr unsigned settleMs = 165;
    static constexpr double damping = .052;
    double value(double now) const {
        if (!active(now))
            return end;
        double t = std::max(0., now - since), offset = start - end;
        return end + (offset + (speed + damping * offset) * t) *
                         std::exp(-damping * t);
    }
    double velocity(double now) const {
        if (!active(now))
            return 0;
        double t = std::max(0., now - since);
        return (speed - damping * (speed + damping * (start - end)) * t) *
               std::exp(-damping * t);
    }
    void from(double position, double rate, double destination, double now) {
        start = position;
        speed = rate;
        end = destination;
        since = now;
        duration = start != end || std::abs(speed) > .001 ? settleMs : 0;
    }
    void to(double v, unsigned, double now) {
        if (v == end)
            return;
        from(value(now), velocity(now), v, now);
    }
};
struct TileMotion {
    Ease hover, press;
    Slide dx, dy;
    POINT lastOffset{};
};
struct IncomingPreview {
    uint64_t token{};
    std::vector<App> apps;
    int slot = -1;
    int originalPage = 0, lastPage = -1;
    POINT lastPoint{};
};
struct DragIcon {
    HWND window{};
    HDC dc{};
    HBITMAP bitmap{};
    HGDIOBJ stock{};
    DWORD* pixels{};
    int side{};
    POINT position{}, samplePosition{};
    double sampledAt{}, vx{}, vy{};
    static constexpr BYTE dragOpacity = 245;
    BYTE opacity = dragOpacity;
    ~DragIcon() {
        if (window)
            DestroyWindow(window);
        if (stock)
            SelectObject(dc, stock);
        if (bitmap)
            DeleteObject(bitmap);
        if (dc)
            DeleteDC(dc);
    }
};
struct ExitEffect {
    std::unique_ptr<DragIcon> icon;
    std::unique_ptr<DWORD[]> original;
    POINT origin{};
    int sourceSide{}, padding{};
    COLORREF accent{};
    double since{}, dx{}, dy{}, frameInterval{}, nextFrame{};
    static constexpr double duration = 360;
};
enum : UINT_PTR {
    kFrameTimer = 87,
    kDragPageTimer,
    kPanelActivationTimer,
    kPeerTimer,
    kRunningTimer,
    kSelectHoldTimer
};
static bool allowMotion() {
    BOOL effects = TRUE;
    HIGHCONTRASTW hc{sizeof(hc)};
    SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0);
    return !(hc.dwFlags & HCF_HIGHCONTRASTON) &&
           SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &effects, 0) &&
           effects;
}
static constexpr int kFolderColumns = 4;
static constexpr int kChooserColumns = 6;
static constexpr int kMaxGridRows = 4;
struct PopupIcon {
    HICON handle{};
    PreviewIconSource source;
    uint64_t use{};
};
enum class TileFinish { Plain, Prism, Soft, Line };
struct FolderPalette {
    COLORREF surface{}, foreground{}, buttonFace{}, rim{}, field{}, accent{};
    COLORREF headerLeft{}, headerRight{}, tile{}, tileEdge{};
    COLORREF selectionMark{}, selectionFace{}, selectionHot{};
    TileFinish finish = TileFinish::Plain;
    int radius = 8;
    bool dark = false, highContrast = false;
};
struct AppWindow {
    HWND window;
    DWORD pid;
    bool operator==(const AppWindow&) const = default;
};
using WindowMatches = std::map<wstring, std::vector<AppWindow>, IgnoreCase>;
struct PanelMorphSurface {
    HWND window{};
    HDC dc{};
    HBITMAP bitmap{};
    HGDIOBJ stock{};
    DWORD* pixels{};
    int stride{}, height{}, border{};
    COLORREF borderColor{};
    RECT canvas{}, presented{};
    HRGN savedRegion{};
    bool dirty = true, nativeClipped = false;
    ~PanelMorphSurface() {
        if (window) DestroyWindow(window);
        if (savedRegion) DeleteObject(savedRegion);
        if (stock && stock != HGDI_ERROR) SelectObject(dc, stock);
        if (bitmap) DeleteObject(bitmap);
        if (dc) DeleteDC(dc);
    }
};
// Exact key, not a hash. Cache is panel-owned and does not own GDI handles.
struct TsacKey {
    std::vector<uint64_t> fields;
    std::vector<wstring> labels;
    bool operator==(const TsacKey&) const = default;
};
struct TsacEntry {
    TsacKey key;
    std::vector<RGBQUAD> pixels; // unscaled, original premultiplied BGRA
    ULONGLONG born{};
};
struct TsacSample {
    uint64_t us{}, bbox{}, alpha{}, copied{};
    unsigned passes{}, hit{}, partial{}, aborted{}, failed{}, mismatch{};
};
struct FolderPanel : FolderPalette {
    std::shared_ptr<const TsacEntry> tsacCache;
    uint64_t tsacIconGeneration{};
    bool tsacCacheDisabled = false;
    std::array<TsacSample, 8> tsacSamples{};
    unsigned tsacCount{};
    HWINEVENTHOOK windowHook{};
    std::shared_ptr<const std::vector<App>> windowMembers;
    unsigned windowRevision = ~0u, clickSerial{};
    uint64_t windowRequest{};
    bool runningDirty = true, windowTimer = false;
    wstring windowFolder;
    WindowMatches openWindows;
    std::optional<App> pendingClick;
    bool appearanceReady = false, systemDark = false;
    bool systemBackdrop = false, bufferedPaint = false, canComposite = true;
    PanelMaterial appliedMaterial = PanelMaterial::Solid;
    PanelMaterial activeMaterial = PanelMaterial::Solid;
    BYTE tintOpacity = 80;
    W::UI::ViewManagement::UISettings effects{nullptr};
    W::UI::ViewManagement::UISettings::AdvancedEffectsEnabledChanged_revoker effectsChanged;
    FolderStyle shownStyle = FolderStyle::Inherit,
                requestedStyle = FolderStyle::Inherit;
    AppearanceSettings appliedSettings{};
    HMENU designMenu{};
    // window addresses the current interaction. A parked popup keeps its child
    // controls and paint resources but takes no input or animation callbacks.
    HWND window{}, parkedWindow{}, list{}, title{}, empty{}, add{}, more{}, hover{}, tips{},
        filter{}, lens{};
    HFONT normalFont{}, titleFont{}, paperFont{};
    HWND back{};
    HFONT symbolFont{}, captionFont{};
    bool optionsOpen{}, searchLayout{};
    std::optional<DWORD> menuDismissed;
    struct ReturnPage {
        int page{};
        bool filtering{};
        wstring query;
        wstring focused;
    } returnPage;
    HBRUSH background{};
    HIMAGELIST icons{};
    std::map<wstring, int, IgnoreCase> imageSlots;
    UINT dpi = 96;
    RECT anchor{}, bar{}, layoutWork{};
    wstring folder, choicesFolder;
    std::vector<App> apps;
    unsigned rendered = ~0u, viewSerial = 0, choicesRevision = ~0u;
    std::vector<App> pins;
    std::vector<wstring> choiceIds;
    ULONGLONG choicesUpdated = 0;
    AppSearch search;
    int cellWidth = 0, cellHeight = 0, iconSize = 0, lineHeight = 0;
    bool browsing = false, chooserLayout = false;
    com_ptr<IDropTarget> registeredDropTarget;
    bool dropHover = false, waitForDrag = false;
    int pressed = -1, dropTarget = -1, contextItem = -1;
    bool swapPreview = false, ctrlPressed = false;
    POINT start{};
    bool dragging = false, choosing = false, autoScroll = false,
         filtering = false, toggleOnRelease = false;
    ULONGLONG holdDue = 0;
    bool selectedOnHold = false;
    int searchOrigin = 0;
    std::set<wstring, IgnoreCase> selection;
    std::vector<int> dragIndices;
    std::vector<App> dragApps;
    std::unique_ptr<DragIcon> dragImage;
    POINT dragGrip{};
    int exportHint = 0;
    HWND prev{}, next{}, pager{}, nameEdit{};
    bool renaming = false;
    IncomingPreview incoming;
    struct TransferDrag {
        wstring source;
        std::vector<App> apps;
        RECT anchor;
        int page;
        uint64_t token{};
    };
    std::optional<TransferDrag> transfer;
    wstring hoverFolder;
    POINT dragPoint{};
    HBRUSH searchBrush{};
    HWND contentCover{};
    unsigned contentFrames = 0;
    HWND contentShade{};
    HDC shadeDC{};
    HGDIOBJ shadeStock{};
    POINT shadeSource{};
    BYTE shadeOpacity{};
    BYTE foregroundOpacity = 255;
    bool departingPage = false, alphaShade = false;
    HBRUSH printMatte{};
    Ease shade;
    std::unique_ptr<PanelMorphSurface> morphSurface;
    RECT rest{}, morphFrom{}, searchRect{};
    int heldRevealShift = 0;
    SIZE windowSize{};
    bool motion = false, frame = false, layered = false, closing = false;
    Ease reveal, arrival, morph;
    int slide = 0, hot = -1, columns = 1, capacity = 1, page = 0, wheel = 0,
        edgeDir = 0;
    std::vector<TileMotion> tiles;
    std::map<HWND, Ease> controls;
    std::vector<PopupIcon> glyphs;
    uint64_t iconClock = 0;
    ULONGLONG timingReadAt = 0;
    HMONITOR frameMonitor{};
    double displayPhase = 0;
    double frameInterval = 1000. / 60, frameDue = 0, frameSample = 0;
    HANDLE frameTimer{};
    PTP_WAIT frameWait{};
    bool fallbackTimer = false;
    std::vector<PreviewIconSource> failedIcons;
    std::shared_ptr<std::optional<PinnedIconLinks>> pinnedIcons;
    HDC previousPage{};
    HBITMAP previousBitmap{};
    HGDIOBJ previousStock{};
    int previousWidth = 0, previousHeight = 0;
    HRGN paintRegion{};
    HDC buffer{};
    HBITMAP bitmap{};
    HGDIOBJ stockBitmap{};
    int bufferWidth = 0, bufferHeight = 0;
};
[[clang::no_destroy]] static std::optional<FolderPanel> panel;
// Windows 11 can collapse the touch taskbar as soon as the folder's Win32
// popup takes focus. Keep only the primary bar expanded for this interaction.
// The XAML state lives on the controller thread. TrayUI can run separately
// and only needs the published HWND, never the panel or a XAML object.
using BarExpansionQuery = bool(WINAPI*)(void*, HWND, bool);
using BarExpansionUpdate = void(WINAPI*)(void*, HWND, int);
using TrayAction = void(WINAPI*)(void*);
static BarExpansionQuery oldBarExpansionQuery{};
static BarExpansionUpdate updateBarExpansion{};
static TrayAction oldTrayHide{}, scheduleTrayHide{};
static std::atomic<HWND> folderBar{};
static bool slatePosture();

struct TabletFolderState {
    unsigned opening{};
    bool touchPending{};
    // Only the coordinator which actually tried to collapse this live view.
    // Invalidate it on XAML detach, even if the tray HWND survives.
    void* deferred{};
};
static TabletFolderState tabletFolder;

static bool WINAPI folderExpansionQuery(void* self, HWND window, bool expanded) {
    const bool native = oldBarExpansionQuery(self, window, expanded);
    if (!window || folderBar.load() != window || stopping ||
        GetCurrentThreadId() != uiThread || !updateBarExpansion)
        return native;
    if (native) {
        if (tabletFolder.deferred && tabletFolder.deferred != self)
            tabletFolder.deferred = nullptr;
        return true;
    }
    tabletFolder.deferred = self;
    return true;
}
static void WINAPI folderTrayHide(void* self) {
    // The primary tray also has a direct hide path independent of XAML.
    // Let Explorer reschedule its own check without changing system settings.
    const HWND owner = folderBar.load();
    if (owner && !stopping && scheduleTrayHide &&
        GetWindowThreadProcessId(owner, nullptr) == GetCurrentThreadId()) {
        scheduleTrayHide(self);
        return;
    }
    oldTrayHide(self);
}
static void cancelTabletTouch() noexcept {
    if (std::exchange(tabletFolder.touchPending, false) && controller)
        KillTimer(controller, kTabletTouchTimer);
}
static void releaseFolderBar(bool recheck = true) noexcept {
    cancelTabletTouch();
    const auto owner = folderBar.exchange(nullptr);
    auto self = std::exchange(tabletFolder.deferred, nullptr);
    if (!owner || !recheck || !self || !updateBarExpansion ||
        GetCurrentThreadId() != uiThread || !ui || ui->rootDetached ||
        ui->primary != owner || !ui->frame || !IsWindow(owner) || tray() != owner)
        return;
    duringCleanup([&] {
        // Re-evaluate the real focus, flyouts and pointer position. A different
        // open shell surface may still need the expanded bar.
        constexpr int pointerOverFrameChanged = 7;
        if (ui->frame.IsLoaded())
            updateBarExpansion(self, owner, pointerOverFrameChanged);
    });
}
static bool folderOnTablet() noexcept {
    if (stopping || !ui || !ui->primary || ui->rootDetached ||
        GetCurrentThreadId() != uiThread)
        return false;
    bool slate = false;
    duringCleanup([&] {
        slate = slatePosture();
        // On some convertibles the rotation sensor isn't exposed to Explorer.
        // The stock expanded tablet frame measures 72 DIPs. Require touch and
        // a folded keyboard as well, so a tall desktop bar alone never opts in.
        if (!slate && GetSystemMetrics(SM_MAXIMUMTOUCHES) > 0 &&
            GetSystemMetrics(SM_CONVERTIBLESLATEMODE) == 0 && ui->frame &&
            std::abs(ui->frame.ActualHeight() - 72.) <= 1.) {
            slate = true;
        }
    });
    return slate;
}
static void syncFolderBar(bool slate) noexcept {
    if (!slate || stopping || !ui || ui->rootDetached || !ui->primary) {
        releaseFolderBar();
        return;
    }
    if (tabletFolder.opening || tabletFolder.touchPending ||
        (panel && panel->window && IsWindowVisible(panel->window))) {
        if (folderBar.exchange(ui->primary) != ui->primary)
            tabletFolder.deferred = nullptr;
    } else {
        releaseFolderBar();
    }
}
// Touch release can reach the shell before Button.Click. A single bounded
// timeout covers a lost capture or a long press that opens a menu instead.
static void primeTabletTouch() noexcept {
    if (folderBar.load() || !controller || !folderOnTablet())
        return;
    if (SetTimer(controller, kTabletTouchTimer, 700, nullptr)) {
        tabletFolder.touchPending = true;
        syncFolderBar(true);
    }
}
static void finishTabletTouch(bool expectClick = false) noexcept {
    if (!tabletFolder.touchPending) return;
    if (expectClick && controller && SetTimer(controller, kTabletTouchTimer, 65, nullptr))
        return;
    cancelTabletTouch();
    syncFolderBar(true);
}
// Switching folders parks the first popup, and may even destroy and recreate
// its HWND. Treat the whole operation as one transition, including failures.
struct OpeningFolderBar {
    OpeningFolderBar() noexcept {
        ++tabletFolder.opening;
        cancelTabletTouch();
        const bool slate = folderOnTablet();
        syncFolderBar(slate);
        Wh_Log(L"Folder opening: tablet=%d, keep expanded=%d.", int(slate), !!folderBar.load());
    }
    ~OpeningFolderBar() {
        if (!--tabletFolder.opening && (!panel || !panel->window ||
                                        !IsWindowVisible(panel->window)))
            releaseFolderBar();
    }
};
static void panelLeftTaskbar() noexcept {
    if (!tabletFolder.opening)
        releaseFolderBar();
}

static void syncOpenPlate() noexcept {
    if (!ui || !panel || stopping) return;
    for (auto& t : ui->tiles) duringCleanup([&] {
        const bool active = (panel->window && !panel->closing && panel->folder == t.id);
        auto brush = active && t.activeFill ? t.activeFill : t.idleFill;
        if (brush && t.button.Background() != brush) t.button.Background(brush);
        if (active && t.tooltip && t.tooltip.IsOpen()) t.tooltip.IsOpen(false);
    });
}
static uint64_t nextPreviewToken = 0;
static void refreshPanel();
static bool navigateBack();
static void findInFolder();
static bool requestWindowScan(bool forClick = false);
static void dismissPanel();
static void scheduleWindowScan();
static void endFolderSearch();
static void releasePreviousPage();
static void hideContentShade();
static void positionIncoming(POINT screen);
static bool primaryMouseDown();
static void trackPeer(POINT screen);
static void enterPeer(const wstring& dest, POINT screen);
static void endPeer(std::optional<POINT> drop);
static wstring dropFolderAt(POINT);
static wstring dropFolderAt(POINT, FrameworkElement* anchor);
static void beginRename();
static void endRename(bool save, bool restoreFocus);
static void destroyPanel() {
    HWND w = panel->window ? panel->window : panel->parkedWindow;
    if (w)
        DestroyWindow(w);
}
static int px(int dip) {
    return MulDiv(dip, panel->dpi, 96);
}
static bool isIn(RECT r, POINT p) {
    return PtInRect(&r, p) != FALSE;
}
static bool validIndex(int i, size_t count) {
    return i >= 0 && static_cast<size_t>(i) < count;
}
static bool pastDragThreshold(POINT start, POINT current, UINT dpi) {
    return std::abs(current.x - start.x) >=
               GetSystemMetricsForDpi(SM_CXDRAG, dpi) ||
           std::abs(current.y - start.y) >=
               GetSystemMetricsForDpi(SM_CYDRAG, dpi);
}
static bool shellFileWindow(HWND window, bool includeExplorer) {
    if (!window)
        return false;
    if (window == GetShellWindow())
        return true;
    wchar_t name[32]{};
    GetClassNameW(window, name, ARRAYSIZE(name));
    if (includeExplorer && !wcscmp(name, L"CabinetWClass"))
        return true;
    if (wcscmp(name, L"WorkerW") && wcscmp(name, L"Progman"))
        return false;
    DWORD shellPid{}, windowPid{};
    GetWindowThreadProcessId(GetShellWindow(), &shellPid);
    GetWindowThreadProcessId(window, &windowPid);
    return shellPid && windowPid == shellPid &&
           FindWindowExW(window, nullptr, L"SHELLDLL_DefView", nullptr);
}
static void moveAppOutside(int index, POINT screenPoint);
enum class FileSurface { None, Desktop, Folder };
static bool windowClass(HWND w, PCWSTR expected) {
    wchar_t name[64]{};
    return w && GetClassNameW(w, name, ARRAYSIZE(name)) &&
           !wcscmp(name, expected);
}
static FileSurface fileSurface(HWND hit, HWND root) {
    if (!root)
        return FileSurface::None;
    if (shellFileWindow(root, false))
        return FileSurface::Desktop;
    if (!windowClass(root, L"CabinetWClass"))
        return FileSurface::None;
    for (auto child = hit; child && child != root; child = GetParent(child))
        if (windowClass(child, L"SHELLDLL_DefView"))
            return FileSurface::Folder;
    return FileSurface::None;
}
// Resolve the view under the pointer, including the selected Explorer tab. A
// toolbar or a virtual location such as Home is not a filesystem destination.
static com_ptr<IFolderView> fileView(IDispatch* entry, HWND hit, bool desktop) {
    com_ptr<::IServiceProvider> services;
    com_ptr<IShellBrowser> browser;
    com_ptr<IShellView> view;
    HWND window{};
    if (!entry || FAILED(entry->QueryInterface(IID_PPV_ARGS(services.put()))) ||
        FAILED(services->QueryService(SID_STopLevelBrowser,
                                      IID_PPV_ARGS(browser.put()))) ||
        FAILED(browser->QueryActiveShellView(view.put())) ||
        FAILED(view->GetWindow(&window)) ||
        (!desktop && window != hit && !IsChild(window, hit)))
        return {};
    return view.try_as<IFolderView>();
}
static com_ptr<IFolderView> findFileView(HWND hit, FileSurface surface) {
    com_ptr<IShellWindows> windows;
    if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr,
                                CLSCTX_LOCAL_SERVER,
                                IID_PPV_ARGS(windows.put()))))
        return {};
    VARIANT loc{}, empty{};
    com_ptr<IDispatch> entry;
    if (surface == FileSurface::Desktop) {
        loc.vt = VT_I4;
        loc.lVal = CSIDL_DESKTOP;
        long window{};
        if (windows->FindWindowSW(&loc, &empty, SWC_DESKTOP, &window,
                                  SWFO_NEEDDISPATCH, entry.put()) != S_OK)
            return {};
        return fileView(entry.get(), hit, true);
    }
    long count{};
    if (FAILED(windows->get_Count(&count)))
        return {};
    for (long i = 0; i < count; ++i) {
        VARIANT index{};
        index.vt = VT_I4;
        index.lVal = i;
        entry = nullptr;
        if (windows->Item(index, entry.put()) == S_OK)
            if (auto view = fileView(entry.get(), hit, false))
                return view;
    }
    return {};
}
struct FileDestination {
    fs::path directory;
    com_ptr<IFolderView> desktopView;
    HWND list{};
};
// Modern Explorer's items have no individual HWND. Only hit-test the contents
// pane once on release, and ask its own accessibility provider for the item.
static std::optional<wstring> accessibleItemName(IAccessible* provider,
                                                 VARIANT child) {
    VARIANT role{};
    provider->get_accRole(child, &role);
    bool item = role.vt == VT_I4 && (role.lVal == ROLE_SYSTEM_LISTITEM ||
                                     role.lVal == ROLE_SYSTEM_OUTLINEITEM ||
                                     role.lVal == ROLE_SYSTEM_ROW);
    VariantClear(&role);
    if (!item)
        return {};
    BSTR text{};
    provider->get_accName(child, &text);
    wstring name = text ? wstring(text, SysStringLen(text)) : wstring{};
    SysFreeString(text);
    return name;
}
static std::optional<wstring> explorerItemAt(HWND contents, POINT screen) {
    com_ptr<IAccessible> current;
    if (FAILED(AccessibleObjectFromWindow(contents, OBJID_CLIENT,
                                          IID_PPV_ARGS(current.put()))))
        return {};
    for (int depth = 0; depth < 12; ++depth) {
        VARIANT child{};
        if (FAILED(current->accHitTest(screen.x, screen.y, &child)))
            return {};
        if (child.vt == VT_DISPATCH && child.pdispVal) {
            com_ptr<IAccessible> next;
            auto hr = child.pdispVal->QueryInterface(IID_PPV_ARGS(next.put()));
            VariantClear(&child);
            if (FAILED(hr) || !next)
                return {};
            VARIANT self{};
            self.vt = VT_I4;
            self.lVal = CHILDID_SELF;
            // A row can itself contain a text label, an icon, and several
            // columns.
            if (auto name = accessibleItemName(next.get(), self))
                return name;
            if (next.get() == current.get())
                return {};
            current = std::move(next);
            continue;
        }
        if (child.vt != VT_I4) {
            VariantClear(&child);
            return {};
        }
        return accessibleItemName(current.get(), child);
    }
    return {};
}
static FileDestination childDirectory(IShellItem* item) {
    SFGAOF flags{};
    if (!item ||
        FAILED(item->GetAttributes(
            SFGAO_FOLDER | SFGAO_FILESYSTEM | SFGAO_STREAM, &flags)) ||
        (flags & (SFGAO_FOLDER | SFGAO_FILESYSTEM | SFGAO_STREAM)) !=
            (SFGAO_FOLDER | SFGAO_FILESYSTEM))
        return {};
    return {fs::path(display(item, SIGDN_FILESYSPATH))};
}
static FileDestination dropDirectory(HWND hit, HWND root, POINT screen) {
    auto surface = fileSurface(hit, root);
    if (surface == FileSurface::None)
        return {};
    auto view = findFileView(hit, surface);
    FileDestination destination;
    if (surface == FileSurface::Desktop) {
        destination.directory = knownPath(FOLDERID_Desktop);
        destination.desktopView = view;
    } else {
        com_ptr<IShellFolder> folder;
        com_ptr<IShellItem> item;
        if (!view || FAILED(view->GetFolder(IID_PPV_ARGS(folder.put()))) ||
            FAILED(SHGetItemFromObject(folder.get(), IID_PPV_ARGS(item.put()))))
            return {};
        destination.directory = display(item.get(), SIGDN_FILESYSPATH);
    }
    if (destination.directory.empty())
        return {};
    // Resolve a child under the pointer. Dropping on an ordinary file cancels.
    DWORD pid{};
    GetWindowThreadProcessId(hit, &pid);
    if (view && windowClass(hit, WC_LISTVIEWW) &&
        pid == GetCurrentProcessId()) {
        destination.list = hit;
        LVHITTESTINFO info{};
        info.pt = screen;
        ScreenToClient(hit, &info.pt);
        int index = ListView_HitTest(hit, &info);
        if (index >= 0 && (info.flags & LVHT_ONITEM)) {
            auto version = view.try_as<IFolderView2>();
            com_ptr<IShellItem> item;
            if (!version ||
                FAILED(version->GetItem(index, IID_PPV_ARGS(item.put()))))
                return {};
            return childDirectory(item.get());
        }
    } else if (view) {
        if (auto name = explorerItemAt(hit, screen)) {
            if (name->empty() || *name == L"." || *name == L".." ||
                name->find_first_of(L"\\/:") != wstring::npos)
                return {};
            com_ptr<IShellFolder> folder;
            com_ptr<IShellItem> item;
            PITEMID_CHILD child{};
            if (FAILED(view->GetFolder(IID_PPV_ARGS(folder.put()))) ||
                FAILED(folder->ParseDisplayName(nullptr, nullptr, name->data(),
                                                nullptr, &child, nullptr)))
                return {};
            auto hr = SHCreateItemWithParent(nullptr, folder.get(), child,
                                             IID_PPV_ARGS(item.put()));
            CoTaskMemFree(child);
            if (FAILED(hr))
                return {};
            return childDirectory(item.get());
        }
    }
    return destination;
}
static bool identicalShortcut(const fs::path& a, const fs::path& b) {
    std::error_code ea, eb;
    auto size = fs::file_size(a, ea);
    if (ea || size != fs::file_size(b, eb) || eb)
        return false;
    std::ifstream x(a, std::ios::binary), y(b, std::ios::binary);
    std::array<char, 4096> left{}, right{};
    while (size) {
        auto count = static_cast<std::streamsize>(
            std::min<uintmax_t>(size, left.size()));
        if (!x.read(left.data(), count) || !y.read(right.data(), count) ||
            memcmp(left.data(), right.data(), count))
            return false;
        size -= count;
    }
    return x.is_open() && y.is_open();
}
// Publish a completed shortcut without replacing an existing file. The app
// itself always stays at its original location, including when it is a
// standalone .exe.
static fs::path placeShortcut(const App& app, const fs::path& directory) {
    fs::path source(launchTarget(app));
    auto ext = source.extension().wstring();
    bool copy = shortcutExtension(ext);
    std::error_code ec;
    if (!copy && !prefix(app.target, L"shell:AppsFolder\\") &&
        (!equal(ext, L".exe") || !source.is_absolute() ||
         !fs::is_regular_file(source, ec)))
        return {};
    if (copy && fs::is_regular_file(source, ec) &&
        fs::equivalent(source.parent_path(), directory, ec))
        return source;
    if (!fs::is_directory(directory, ec))
        return {};
    auto temp = directory / (L".TaskbarFolders-" + guid() + L".tmp");
    HANDLE reservation =
        CreateFileW(temp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW,
                    FILE_ATTRIBUTE_NORMAL, nullptr);
    if (reservation == INVALID_HANDLE_VALUE)
        return {};
    CloseHandle(reservation);
    struct Temporary {
        const fs::path& path;
        bool owned = true;
        ~Temporary() {
            if (owned && !DeleteFileW(path.c_str()) &&
                GetLastError() == ERROR_ACCESS_DENIED) {
                SetFileAttributesW(path.c_str(), FILE_ATTRIBUTE_NORMAL);
                DeleteFileW(path.c_str());
            }
        }
    } cleanup{temp};
    if (copy) {
        if (!CopyFileW(source.c_str(), temp.c_str(), FALSE))
            return {};
    } else {
        com_ptr<IShellLinkW> link;
        auto target = shellItem(app.target);
        if (!target || FAILED(CoCreateInstance(CLSID_ShellLink, nullptr,
                                               CLSCTX_INPROC_SERVER,
                                               IID_PPV_ARGS(link.put()))))
            return {};
        PIDLIST_ABSOLUTE id{};
        if (FAILED(SHGetIDListFromObject(target.get(), &id)))
            return {};
        auto hr = link->SetIDList(id);
        CoTaskMemFree(id);
        if (FAILED(hr))
            return {};
        if (source.is_absolute())
            link->SetWorkingDirectory(source.parent_path().c_str());
        if (FAILED(link.as<IPersistFile>()->Save(temp.c_str(), TRUE)))
            return {};
        ext = L".lnk";
    }
    auto name =
        linkTitle(app.name.empty() ? source.stem().wstring() : app.name);
    if (copy && equal(fs::path(name).extension().wstring(), ext) &&
        name.size() > ext.size())
        name.resize(name.size() - ext.size());
    if (name.size() > 190) {
        name.resize(190);
        if (IS_HIGH_SURROGATE(name.back()))
            name.pop_back();
    }
    for (unsigned i = 1; i <= 9999; ++i) {
        auto leaf = name +
                    (i == 1 ? wstring{} : L" (" + std::to_wstring(i) + L")") +
                    ext;
        auto output = directory / leaf;
        if (MoveFileExW(temp.c_str(), output.c_str(), 0)) {
            cleanup.owned = false;
            notifyLink(output, SHCNE_CREATE);
            return output;
        }
        auto error = GetLastError();
        if (error != ERROR_ALREADY_EXISTS && error != ERROR_FILE_EXISTS)
            return {};
        if (identicalShortcut(temp, output))
            return output;
    }
    return {};
}
static void revealDesktopShortcuts(const FileDestination& target,
                                   const std::vector<fs::path>& files,
                                   POINT screen) {
    const auto& view = target.desktopView;
    if (!view || std::none_of(files.begin(), files.end(),
                              [](const auto& path) { return !path.empty(); }))
        return;
    com_ptr<IShellFolder> folder;
    view->GetFolder(IID_PPV_ARGS(folder.put()));
    const bool position = target.list && view->GetAutoArrange() == S_FALSE &&
                          ScreenToClient(target.list, &screen);
    POINT spacing{72, 80};
    if (position)
        view->GetSpacing(&spacing);
    std::vector<std::unique_ptr<ITEMIDLIST, decltype(&CoTaskMemFree)>> owned;
    std::vector<PCUITEMID_CHILD> children;
    std::vector<POINT> points;
    bool missing = false;
    for (const auto& path : files) {
        if (path.empty())
            continue;
        auto leaf = path.filename().wstring();
        PITEMID_CHILD id{};
        auto hr = folder
                      ? folder->ParseDisplayName(nullptr, nullptr, leaf.data(),
                                                 nullptr, &id, nullptr)
                      : E_FAIL;
        owned.emplace_back(id, &CoTaskMemFree);
        if (FAILED(hr) || !id) {
            missing = true;
            continue;
        }
        POINT current{};
        if (!missing && FAILED(view->GetItemPosition(id, &current)))
            missing = true;
        if (position) {
            auto i = static_cast<LONG>(points.size());
            children.push_back(id);
            points.push_back(
                {screen.x + i % 4 * spacing.x, screen.y + i / 4 * spacing.y});
        }
    }
    // Explorer can still have the directory change queued when the worker
    // finishes. Refresh that view once for the whole drop, before asking it to
    // position the icons.
    if (missing) {
        auto shell = view.try_as<IShellView>();
        if (!shell || FAILED(shell->Refresh()))
            notifyLink(target.directory, SHCNE_UPDATEDIR);
    }
    if (!children.empty())
        view->SelectAndPositionItems(static_cast<UINT>(children.size()),
                                     children.data(), points.data(),
                                     SVSI_POSITIONITEM | SVSI_NOSTATECHANGE);
}
static void dragExportHint(FileSurface surface, POINT screen = {}) {
    if (!panel->tips)
        return;
    auto next = static_cast<int>(surface);
    if (!next && !panel->exportHint)
        return;
    TOOLINFOW tool{sizeof(tool)};
    tool.hwnd = panel->window;
    tool.uId = kApps;
    tool.uFlags = TTF_TRACK | TTF_ABSOLUTE | TTF_TRANSPARENT;
    if (panel->exportHint != next) {
        if (panel->exportHint)
            SendMessageW(panel->tips, TTM_TRACKACTIVATE, FALSE, (LPARAM)&tool);
        if (next) {
            tool.lpszText = const_cast<PWSTR>(uiText(
                surface == FileSurface::Desktop ? UiString::DropDesktop
                                                : UiString::DropDirectory));
            if (!panel->exportHint)
                SendMessageW(panel->tips, TTM_ADDTOOLW, 0, (LPARAM)&tool);
            else
                SendMessageW(panel->tips, TTM_UPDATETIPTEXTW, 0, (LPARAM)&tool);
        } else
            SendMessageW(panel->tips, TTM_DELTOOLW, 0, (LPARAM)&tool);
    }
    if (next) {
        SendMessageW(panel->tips, TTM_TRACKPOSITION, 0,
                     MAKELPARAM(screen.x + px(18), screen.y + px(26)));
        if (next != panel->exportHint)
            SendMessageW(panel->tips, TTM_TRACKACTIVATE, TRUE, (LPARAM)&tool);
    }
    panel->exportHint = next;
}
static void updateExportHint(POINT screen) {
    auto hit = WindowFromPoint(screen);
    dragExportHint(fileSurface(hit, GetAncestor(hit, GA_ROOT)), screen);
}
static RECT placePanel(RECT work,
                       RECT bar,
                       RECT anchor,
                       int width,
                       int height,
                       int gap) {
    width = std::clamp<int>(width, 1, std::max(1L, work.right - work.left));
    auto above =
        std::clamp(std::min(anchor.top, bar.top) - gap, work.top, work.bottom);
    auto below = std::clamp(std::max(anchor.bottom, bar.bottom) + gap, work.top,
                            work.bottom);
    auto roomAbove = above - work.top, roomBelow = work.bottom - below;
    bool top = height <= roomAbove || roomAbove >= roomBelow;
    height =
        std::min<int>(height, std::max<LONG>(1, top ? roomAbove : roomBelow));
    auto left = std::clamp((anchor.left + anchor.right - width) / 2, work.left,
                           work.right - width);
    auto y = top ? above - height : below;
    return {left, y, left + width, y + height};
}
struct AppRects {
    RECT cell{}, icon{}, label{};
};
static int firstItem() {
    return panel->page * panel->capacity;
}
static int pageCount() {
    int pages = ((int)panel->apps.size() + panel->capacity - 1) / panel->capacity;
    return std::max(1, pages);
}
static int pageItems() {
    return std::clamp((int)panel->apps.size() - firstItem(), 0, panel->capacity);
}
static bool onPage(int n) {
    return n >= firstItem() && n < firstItem() + pageItems();
}
static int selectedApp() {
    int local = ListView_GetNextItem(panel->list, -1, LVNI_FOCUSED);
    return local < 0 ? -1 : firstItem() + local;
}
static bool appRects(int index, AppRects& out) {
    if (!onPage(index) || !panel->cellWidth)
        return false;
    int local = index - firstItem(),
        x = (local % panel->columns) * panel->cellWidth,
        y = (local / panel->columns) * panel->cellHeight;
    int cx = x + panel->cellWidth / 2;
    out.cell = {x, y, x + panel->cellWidth, y + panel->cellHeight};
    out.icon = {cx - panel->iconSize / 2, y + px(5),
                cx + (panel->iconSize + 1) / 2, y + px(5) + panel->iconSize};
    int top = out.icon.bottom + px(5);
    out.label = {x + px(3), top, x + panel->cellWidth - px(3),
                 top + 2 * panel->lineHeight};
    return true;
}
static int hitApp(POINT p) {
    RECT bounds{};
    GetClientRect(panel->list, &bounds);
    if (!isIn(bounds, p) || !panel->cellWidth || !panel->cellHeight)
        return -1;
    int col = p.x / panel->cellWidth,
        idx = firstItem() + (p.y / panel->cellHeight) * panel->columns + col;
    return col < panel->columns && onPage(idx) ? idx : -1;
}
static int reorderSlot(POINT p) {
    int next = hitApp(p);
    // An empty grid cell isn't an instruction to insert at the end.
    if (next < 0) return -1;
    AppRects previous;
    if (next != panel->dropTarget &&
        appRects(panel->dropTarget, previous)) {
        // Crossing a boundary deliberately changes slots. A few pixels of hand
        // jitter don't swap them back.
        InflateRect(&previous.cell, std::min(px(5), panel->cellWidth / 8),
                    std::min(px(5), panel->cellHeight / 8));
        if (isIn(previous.cell, p))
            return panel->dropTarget;
    }
    return next;
}
struct MonitorTiming {
    double interval = 1000. / 60, phase = 0;
};
static double refreshPeriod(DISPLAYCONFIG_RATIONAL rate) {
    return rate.Numerator && rate.Denominator
               ? 1000. * rate.Denominator / rate.Numerator
               : 0;
}
static MonitorTiming monitorTiming(HMONITOR display) {
    MONITORINFOEXW monitor{};
    monitor.cbSize = sizeof(monitor);
    if (!GetMonitorInfoW(display, &monitor))
        return {};
    DEVMODEW mode{};
    mode.dmSize = sizeof(mode);
    double nominal = 0;
    if (EnumDisplaySettingsW(monitor.szDevice, ENUM_CURRENT_SETTINGS, &mode) &&
        mode.dmDisplayFrequency > 1)
        nominal = 1000. / mode.dmDisplayFrequency;
    DWM_TIMING_INFO timing{};
    timing.cbSize = sizeof(timing);
    LARGE_INTEGER frequency{}, counter{};
    if ((monitor.dwFlags & MONITORINFOF_PRIMARY) &&
        SUCCEEDED(DwmGetCompositionTimingInfo(nullptr, &timing)) &&
        timing.qpcRefreshPeriod && timing.qpcVBlank &&
        QueryPerformanceFrequency(&frequency) &&
        QueryPerformanceCounter(&counter)) {
        double unit = 1000. / frequency.QuadPart,
               period = timing.qpcRefreshPeriod * unit;
        if (!nominal || std::abs(period - nominal) < nominal * .025)
            return {period, motionTime() - (double(counter.QuadPart) -
                                            double(timing.qpcVBlank)) *
                                               unit};
    }
    // A second monitor can have a different (including fractional) refresh
    // rate.
    constexpr UINT32 flags = QDC_ONLY_ACTIVE_PATHS;
    for (int attempt = 0; attempt < 2; ++attempt) {
        UINT32 count{}, modes{};
        if (GetDisplayConfigBufferSizes(flags, &count, &modes) !=
                ERROR_SUCCESS ||
            !count || !modes)
            break;
        std::vector<DISPLAYCONFIG_PATH_INFO> paths(count);
        std::vector<DISPLAYCONFIG_MODE_INFO> modeInfo(modes);
        auto result = QueryDisplayConfig(flags, &count, paths.data(), &modes,
                                         modeInfo.data(), nullptr);
        if (result == ERROR_INSUFFICIENT_BUFFER)
            continue;
        if (result != ERROR_SUCCESS)
            break;
        for (UINT32 i = 0; i < count; ++i) {
            auto& path = paths[i];
            DISPLAYCONFIG_SOURCE_DEVICE_NAME source{};
            source.header = {DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME,
                             sizeof(source), path.sourceInfo.adapterId,
                             path.sourceInfo.id};
            if (DisplayConfigGetDeviceInfo(&source.header) == ERROR_SUCCESS &&
                !_wcsicmp(source.viewGdiDeviceName, monitor.szDevice))
                if (double interval =
                        refreshPeriod(path.targetInfo.refreshRate))
                    return {interval, 0};
        }
        break;
    }
    return nominal ? MonitorTiming{nominal, 0} : MonitorTiming{};
}
static void syncPanelTiming(bool starting) {
    auto coarse = GetTickCount64();
    bool expired = !panel->timingReadAt || coarse - panel->timingReadAt >= 2000;
    if (!starting && !expired)
        return;
    auto display = MonitorFromWindow(panel->window, MONITOR_DEFAULTTONEAREST);
    if (expired || display != panel->frameMonitor) {
        auto timing = monitorTiming(display);
        bool sameCadence = display == panel->frameMonitor &&
                           std::abs(panel->frameInterval - timing.interval) <
                               timing.interval * .0001;
        if (panel->fallbackTimer && panel->frameInterval != timing.interval)
            SetTimer(panel->window, kFrameTimer,
                     std::max(1u, (UINT)std::lround(timing.interval)), nullptr);
        panel->frameInterval = timing.interval;
        panel->displayPhase = timing.phase;
        panel->frameMonitor = display;
        panel->timingReadAt = coarse;
        if (!starting && sameCadence)
            return;
    }
    double now = panel->frameDue = motionTime();
    if (panel->displayPhase) {
        // Reserve a fraction of one refresh for painting, including on
        // high-refresh displays.
        double lead = std::min(1.5, panel->frameInterval * .10);
        panel->frameDue -=
            std::fmod(now - panel->displayPhase + lead, panel->frameInterval);
        if (panel->frameDue > now)
            panel->frameDue -= panel->frameInterval;
    }
}
static void CALLBACK postPanelFrame(PTP_CALLBACK_INSTANCE,
                                    void* window,
                                    PTP_WAIT,
                                    TP_WAIT_RESULT) {
    PostMessageW(static_cast<HWND>(window), kPanelFrame, 0, 0);
}
static bool schedulePanelFrame() {
    syncPanelTiming(false);
    if (panel->fallbackTimer)
        return true;
    if (!panel->frameTimer) {
        panel->frameTimer = CreateWaitableTimerExW(
            nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
            SYNCHRONIZE | TIMER_MODIFY_STATE);
        if (!panel->frameTimer)
            panel->frameTimer = CreateWaitableTimerW(nullptr, FALSE, nullptr);
        if (panel->frameTimer)
            panel->frameWait =
                CreateThreadpoolWait(postPanelFrame, panel->window, nullptr);
    }
    if (panel->frameWait) {
        double now = motionTime();
        panel->frameDue += panel->frameInterval;
        if (panel->frameDue <= now)
            panel->frameDue +=
                (std::floor((now - panel->frameDue) / panel->frameInterval) + 1) *
                panel->frameInterval;
        LARGE_INTEGER relative{};
        relative.QuadPart =
            -std::max(1LL, std::llround((panel->frameDue - now) * 10000));
        SetThreadpoolWait(panel->frameWait, panel->frameTimer, nullptr);
        if (SetWaitableTimer(panel->frameTimer, &relative, 0, nullptr, nullptr,
                             FALSE))
            return true;
        SetThreadpoolWait(panel->frameWait, nullptr, nullptr);
    }
    panel->fallbackTimer =
        SetTimer(panel->window, kFrameTimer,
                 (UINT)std::lround(panel->frameInterval), nullptr) != 0;
    return panel->fallbackTimer;
}
static void stopPanelFrames() {
    if (panel->fallbackTimer) {
        KillTimer(panel->window, kFrameTimer);
        panel->fallbackTimer = false;
    }
    if (panel->frameWait) {
        SetThreadpoolWait(panel->frameWait, nullptr, nullptr);
        CancelWaitableTimer(panel->frameTimer);
        WaitForThreadpoolWaitCallbacks(panel->frameWait, TRUE);
        MSG old{};
        while (PeekMessageW(&old, panel->window, kPanelFrame, kPanelFrame,
                            PM_REMOVE)) {
        }
    }
    panel->frame = false;
}
static void wakeMotion() {
    if (!panel->motion || panel->frame || !panel->window)
        return;
    syncPanelTiming(true);
    panel->frameSample = motionTime();
    panel->frame = schedulePanelFrame();
}
template <class Motion>
static void target(Motion& e,
                   double v,
                   unsigned ms,
                   double now = motionTime()) {
    if (!panel->motion)
        e.set(v);
    else {
        e.to(v, ms, now);
        if (e.active(now)) {
            wakeMotion();
            if (!panel->frame)
                e.set(v);
        }
    }
}
static COLORREF blendColor(COLORREF a, COLORREF b, double f) {
    auto mix = [f](int x, int y) {
        return int(std::lround(x + (y - x) * std::clamp(f, 0.0, 1.0)));
    };
    return RGB(mix(GetRValue(a), GetRValue(b)), mix(GetGValue(a), GetGValue(b)),
               mix(GetBValue(a), GetBValue(b)));
}
static void rounded(HDC dc, RECT r, COLORREF face, int radius) {
    auto pen = SelectObject(dc, GetStockObject(NULL_PEN)),
         brush = SelectObject(dc, GetStockObject(DC_BRUSH));
    auto old = SetDCBrushColor(dc, face);
    RoundRect(dc, r.left, r.top, r.right + 1, r.bottom + 1, radius * 2,
              radius * 2);
    SetDCBrushColor(dc, old);
    SelectObject(dc, pen);
    SelectObject(dc, brush);
}
static constexpr COLORREF swatch(unsigned rgb) {
    return RGB(rgb >> 16, (rgb >> 8) & 255, rgb & 255);
}
static double colorLuminance(COLORREF color) {
    auto linear = [](int channel) {
        double s = channel / 255.;
        return s <= .04045 ? s / 12.92 : std::pow((s + .055) / 1.055, 2.4);
    };
    return .2126 * linear(GetRValue(color)) + .7152 * linear(GetGValue(color)) +
           .0722 * linear(GetBValue(color));
}
static double contrast(COLORREF a, COLORREF b) {
    double x = colorLuminance(a), y = colorLuminance(b);
    return (std::max(x, y) + .05) / (std::min(x, y) + .05);
}
static COLORREF windowsAccent() {
    using namespace W::UI::ViewManagement;
    try {
        auto color = UISettings().GetColorValue(UIColorType::Accent);
        return RGB(color.R, color.G, color.B);
    } catch (const winrt::hresult_error&) {
    }
    DWORD argb{};
    BOOL opaque{};
    if (SUCCEEDED(DwmGetColorizationColor(&argb, &opaque)))
        return swatch(argb & 0xffffff);
    return GetSysColor(COLOR_HIGHLIGHT);
}
static FolderPalette paletteFor(FolderStyle style,
                                bool systemDark,
                                COLORREF accent,
                                bool highContrast,
                                COLORREF selection = CLR_INVALID) {
    FolderPalette p;
    if (highContrast) {
        p.highContrast = true;
        p.surface = p.field = p.tile = p.headerLeft = p.headerRight =
            GetSysColor(COLOR_WINDOW);
        p.foreground = GetSysColor(COLOR_WINDOWTEXT);
        p.buttonFace = GetSysColor(COLOR_BTNFACE);
        p.rim = p.tileEdge = p.accent = GetSysColor(COLOR_HIGHLIGHT);
        p.dark = colorLuminance(p.surface) < .2;
        p.selectionMark = GetSysColor(COLOR_HIGHLIGHTTEXT);
        p.selectionFace = p.selectionHot = p.accent;
        return p;
    }
    // Canvas, text, emphasis, controls and header are tuned together for each
    // material.
    unsigned canvas, ink, focus, control, edge, field, left, right, tile,
        tileEdge;
    switch (style) {
        case FolderStyle::Prism:
            if (systemDark) {
                canvas = 0x202733;
                ink = 0xf3f8ff;
                focus = 0x8ee5f7;
                control = 0x3c5368;
                edge = 0x64768f;
                field = 0x2c3948;
                left = 0x383348;
                right = 0x234653;
                tile = 0x293443;
                tileEdge = 0x49576c;
            } else {
                canvas = 0xeef3fa;
                ink = 0x17273b;
                focus = 0x006e83;
                control = 0xc5ddeb;
                edge = 0x8fa7bf;
                field = 0xe4edf6;
                left = 0xe7dff7;
                right = 0xcceef0;
                tile = 0xf6f9fd;
                tileEdge = 0xb2c3d5;
            }
            p.finish = TileFinish::Prism;
            p.radius = 11;
            break;
        case FolderStyle::Nord:
            canvas = 0x292f3b;
            ink = 0xeceff4;
            focus = 0x8fbcbb;
            control = 0x455368;
            edge = 0x596779;
            field = 0x333d4e;
            left = 0x374355;
            right = 0x2f414a;
            tile = 0x323b4a;
            tileEdge = 0x4a5869;
            p.finish = TileFinish::Soft;
            p.radius = 6;
            break;
        case FolderStyle::Mocha:
            canvas = 0x23222e;
            ink = 0xf0e9fb;
            focus = 0xcba6f7;
            control = 0x504358;
            edge = 0x6d6074;
            field = 0x34303e;
            left = 0x443448;
            right = 0x322d43;
            tile = 0x302b3a;
            tileEdge = 0x433a4e;
            p.finish = TileFinish::Soft;
            p.radius = 13;
            break;
        case FolderStyle::Oled:
            canvas = 0x000000;
            ink = 0xf4f5f7;
            focus = 0x79ddbc;
            control = 0x1b2524;
            edge = 0x495250;
            field = 0x101514;
            left = right = tile = canvas;
            tileEdge = 0x252b2a;
            p.finish = TileFinish::Line;
            p.radius = 5;
            break;
        case FolderStyle::Paper:
            canvas = 0xf7f1e7;
            ink = 0x332b25;
            focus = 0x8b4129;
            control = 0xe7d8c7;
            edge = 0xb5a28d;
            field = 0xf1e8dc;
            left = 0xf1e5d4;
            right = 0xf7f1e7;
            tile = 0xfbf7ef;
            tileEdge = 0xd9cbbb;
            p.finish = TileFinish::Line;
            p.radius = 4;
            break;
        default:
            // Neutral Windows surfaces. Selection and focused fields use
            // the system accent, respecting a per-user override.
            canvas = systemDark ? 0x2c2c2c : 0xf9f9f9;
            ink = systemDark ? 0xffffff : 0x1b1b1b;
            focus = systemDark ? 0x60cdff : 0x005fb8;
            control = systemDark ? 0x3c3c3c : 0xebebeb;
            edge = systemDark ? 0x505050 : 0xd6d6d6;
            field = systemDark ? 0x363636 : 0xffffff;
            p.radius = 4;
            left = right = tile = tileEdge = canvas;
            break;
    }
    p.surface = swatch(canvas);
    p.foreground = swatch(ink);
    p.accent = accent == CLR_INVALID ? (style == FolderStyle::Windows && selection != CLR_INVALID ? selection : swatch(focus)) : accent;
    p.buttonFace = swatch(control);
    p.rim = swatch(edge);
    p.field = swatch(field);
    p.headerLeft = swatch(left);
    p.headerRight = swatch(right);
    p.tile = swatch(tile);
    p.tileEdge = swatch(tileEdge);
    p.dark = colorLuminance(p.surface) < .25;
    COLORREF inkColor = accent != CLR_INVALID
                            ? accent
                            : (selection != CLR_INVALID ? selection : p.accent);
    p.selectionFace = blendColor(p.tile, inkColor, .15);
    p.selectionHot = blendColor(p.buttonFace, inkColor, .12);
    p.selectionMark = inkColor;
    for (int i = 0;
         i < 12 && (contrast(p.selectionMark, p.selectionFace) < 3.0 ||
                    contrast(p.selectionMark, p.selectionHot) < 3.0);
         ++i)
        p.selectionMark = blendColor(p.selectionMark, p.foreground, .20);
    for (int i = 0; i < 8 && (contrast(p.accent, p.surface) < 3.0 ||
                              contrast(p.accent, p.tile) < 3.0);
         ++i)
        p.accent = blendColor(p.accent, p.foreground, .24);
    return p;
}
static void observePanelEffects(HWND w) {
    try {
        panel->effects = W::UI::ViewManagement::UISettings();
        panel->effectsChanged = panel->effects.AdvancedEffectsEnabledChanged(
            winrt::auto_revoke, [w](auto const&, auto const&) noexcept {
                // This notification can arrive off the taskbar thread.
                PostMessageW(w, kPanelEffectsChanged, 0, 0);
            });
    } catch (const winrt::hresult_error&) {
        // WM_SETTINGCHANGE and the next open also refresh the material.
    }
}
static bool panelTransparencyEnabled() {
    try {
        if (panel->effects)
            return panel->effects.AdvancedEffectsEnabled();
    } catch (const winrt::hresult_error&) {
    }
    DWORD enabled = 0, size = sizeof(enabled);
    return RegGetValueW(HKEY_CURRENT_USER,
        LR"(Software\Microsoft\Windows\CurrentVersion\Themes\Personalize)",
        L"EnableTransparency", RRF_RT_REG_DWORD, nullptr, &enabled, &size) ==
        ERROR_SUCCESS && enabled != 0;
}
static bool canUseBackdrop(FolderStyle style, bool highContrast, PanelMaterial material) {
    if (material == PanelMaterial::Solid)
        return false;
    if (style != FolderStyle::Windows || highContrast ||
        !panel->bufferedPaint || !panel->canComposite ||
        GetSystemMetrics(SM_REMOTESESSION) || !panelTransparencyEnabled())
        return false;
    BOOL composing = FALSE;
    SYSTEM_POWER_STATUS power{};
    return SUCCEEDED(DwmIsCompositionEnabled(&composing)) && composing &&
        !(GetSystemPowerStatus(&power) && power.SystemStatusFlag == 1);
}
static void setForegroundOpacity(BYTE opacity);

// A global layered alpha on this HWND interferes with DWM's per-pixel glass.
// Independent drag images and the page transition overlay keep their own alpha.
static bool layered(bool enabled) {
    enabled = enabled && !panel->systemBackdrop;
    const HWND w = panel->window;
    const LONG_PTR style = GetWindowLongPtrW(w, GWL_EXSTYLE);
    panel->layered = (style & WS_EX_LAYERED) != 0;
    if (panel->layered == enabled)
        return true;
    const LONG_PTR flag = WS_EX_LAYERED;
    SetLastError(ERROR_SUCCESS);
    if (!SetWindowLongPtrW(w, GWL_EXSTYLE, enabled ? style | flag : style & ~flag) &&
        GetLastError() != ERROR_SUCCESS)
        return false;
    panel->layered = enabled;
    SetWindowPos(w, nullptr, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOOWNERZORDER |
                 SWP_NOACTIVATE | SWP_FRAMECHANGED);
    return true;
}

// Acrylic on this Win32 popup has two independent parts. DWM samples
// the desktop. The client draws a theme tint UNDER the foreground pixels.
// This keeps the tint stable through focus changes, fades and page transitions.
// The accent policy is private. Treat failure as unsupported and repaint solid.
static HRESULT setGlassSampling(HWND w, bool on) {
    struct Policy { DWORD state, flags, abgr, animation; };
    struct Attribute { DWORD id; void* data; SIZE_T bytes; };
    using SetAttribute = BOOL(WINAPI*)(HWND, Attribute*);
    static const auto set = reinterpret_cast<SetAttribute>(GetProcAddress(
        GetModuleHandleW(L"user32.dll"), "SetWindowCompositionAttribute"));
    if (!set)
        return E_NOTIMPL;
    // ACCENT_ENABLE_ACRYLICBLURBEHIND needs nonzero alpha. The actual
    // tint is composited once per pixel below, never as a whole-window fade.
    Policy policy{on ? 4u : 0u, 0, on ? 0x01000000u : 0u, 0};
    Attribute attribute{19, &policy, sizeof(policy)};  // WCA_ACCENT_POLICY
    SetLastError(ERROR_SUCCESS);
    if (set(w, &attribute))
        return S_OK;
    const DWORD error = GetLastError();
    return error ? HRESULT_FROM_WIN32(error) : E_FAIL;
}
static HRESULT setGlassAlpha(HWND w, bool on) {
    // Let DWM respect the alpha of the client bitmap. On Windows 11 the
    // blur itself comes from the accent above. The OS copies the region.
    DWM_BLURBEHIND bb{};
    bb.dwFlags = DWM_BB_ENABLE;
    bb.fEnable = on ? TRUE : FALSE;
    if (on) {
        bb.hRgnBlur = CreateRectRgn(0, 0, -1, -1);
        if (!bb.hRgnBlur)
            return E_OUTOFMEMORY;
        bb.dwFlags |= DWM_BB_BLURREGION;
    }
    const HRESULT hr = DwmEnableBlurBehindWindow(w, &bb);
    if (bb.hRgnBlur)
        DeleteObject(bb.hRgnBlur);
    return hr;
}
static void clearBackdrop(HWND w, PanelMaterial old) {
    if (old == PanelMaterial::Acrylic) {
        setGlassSampling(w, false);
        setGlassAlpha(w, false);
    } else if (old == PanelMaterial::Mica) {
        const DWORD none = 1; // DWMSBT_NONE
        const MARGINS zero{};
        DwmSetWindowAttribute(w, 38, &none, sizeof(none));
        DwmExtendFrameIntoClientArea(w, &zero);
    }
}
static HRESULT configureBackdrop(HWND w, PanelMaterial old, PanelMaterial next) {
    if (old != next)
        clearBackdrop(w, old);
    HRESULT hr = S_OK;
    if (next == PanelMaterial::Acrylic) {
        hr = setGlassAlpha(w, true);
        if (SUCCEEDED(hr))
            hr = setGlassSampling(w, true);
    } else if (next == PanelMaterial::Mica) {
        // DWMWA_SYSTEMBACKDROP_TYPE and DWMSBT_MAINWINDOW, Windows 11 22H2+.
        const MARGINS full{-1, -1, -1, -1};
        const DWORD mica = 2;
        hr = DwmExtendFrameIntoClientArea(w, &full);
        if (SUCCEEDED(hr))
            hr = DwmSetWindowAttribute(w, 38, &mica, sizeof(mica));
    }
    if (FAILED(hr))
        clearBackdrop(w, next);
    return hr;
}
static void setPanelMaterial(PanelMaterial material) {
    if (material == PanelMaterial::Solid && !panel->systemBackdrop)
        return;
    panel->tsacCache.reset();
    if (material != PanelMaterial::Solid && !layered(false)) {
        Wh_Log(L"Stacks: could not clear WS_EX_LAYERED, using a solid background");
        material = PanelMaterial::Solid;
    }
    const HRESULT hr = configureBackdrop(panel->window, panel->activeMaterial, material);
    panel->activeMaterial = SUCCEEDED(hr) ? material : PanelMaterial::Solid;
    panel->systemBackdrop = panel->activeMaterial != PanelMaterial::Solid;
    if (FAILED(hr)) {
        Wh_Log(L"Stacks: %ls failed (0x%08lX), using solid background",
               material == PanelMaterial::Acrylic ? L"acrylic" : L"mica", (DWORD)hr);
    } else if (panel->activeMaterial == PanelMaterial::Acrylic) {
        Wh_Log(L"Stacks: acrylic, %ls, tint %u%%",
               panel->dark ? L"dark" : L"light", unsigned(panel->tintOpacity));
    }
    if (!panel->systemBackdrop)
        setForegroundOpacity(255);
}
static void fallbackToSolid() {
    panel->canComposite = false;
    if (!panel->systemBackdrop)
        return;
    Wh_Log(L"Stacks: buffered painting failed, retrying on the next open");
    setPanelMaterial(PanelMaterial::Solid);
    RedrawWindow(panel->window, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN);
}
static void applyPanelStyle(FolderStyle choice, bool force = false) {
    if (!panel->window)
        return;
    auto settings = appearanceSettings.load();
    const auto material = windowsMaterial.load();
    const auto opacity = acrylicOpacity.load();
    panel->requestedStyle = choice;
    auto style = choice == FolderStyle::Inherit ? settings.preset : choice;
    if (!force && panel->appearanceReady && panel->shownStyle == style &&
        panel->appliedSettings == settings && panel->appliedMaterial == material &&
        panel->tintOpacity == opacity)
        return;
    panel->tsacCache.reset();
    HIGHCONTRASTW hc{sizeof(hc)};
    SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0);
    bool highContrast = (hc.dwFlags & HCF_HIGHCONTRASTON) != 0;
    COLORREF selection = !highContrast && settings.accent == CLR_INVALID
                             ? windowsAccent()
                             : settings.accent;
    auto next = paletteFor(style, panel->systemDark, settings.accent,
                           highContrast, selection);
    if (style == FolderStyle::Windows && material == PanelMaterial::Acrylic && !highContrast) {
        // WinUI's base acrylic fallback, used if the effect is disabled
        // or the compositor cannot provide the requested blur.
        next.surface = next.tile = next.tileEdge = next.headerLeft = next.headerRight =
            next.dark ? RGB(28, 28, 28) : RGB(238, 238, 238);
    }
    HBRUSH background = CreateSolidBrush(next.surface),
           search = CreateSolidBrush(next.field);
    if (!background || !search) {
        if (background)
            DeleteObject(background);
        if (search)
            DeleteObject(search);
        return;
    }
    auto oldBackground = std::exchange(panel->background, background);
    auto oldSearch = std::exchange(panel->searchBrush, search);
    static_cast<FolderPalette&>(*panel) = next;
    if (panel->morphSurface)
        panel->morphSurface->dirty = true;
    panel->shownStyle = style;
    panel->appearanceReady = true;
    panel->appliedSettings = settings;
    panel->appliedMaterial = material;
    panel->tintOpacity = opacity;
    if (oldBackground)
        DeleteObject(oldBackground);
    if (oldSearch)
        DeleteObject(oldSearch);
    BOOL dark = next.dark;
    DwmSetWindowAttribute(panel->window, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark,
                          sizeof(dark));
    DWORD corners = style == FolderStyle::Oled || style == FolderStyle::Paper
                        ? DWMWCP_ROUNDSMALL
                        : DWMWCP_ROUND;
    DwmSetWindowAttribute(panel->window, DWMWA_WINDOW_CORNER_PREFERENCE,
                          &corners, sizeof(corners));
    const bool hadBackdrop = panel->systemBackdrop;
    const bool allowed = canUseBackdrop(style, highContrast, material);
    setPanelMaterial(allowed ? material : PanelMaterial::Solid);
    if (style == FolderStyle::Windows && !allowed && material != PanelMaterial::Solid)
        Wh_Log(L"Stacks: background disabled (contrast=%d, buffered=%d, paint=%d, remote=%d, effects=%d)",
               int(highContrast), int(panel->bufferedPaint), int(panel->canComposite),
               GetSystemMetrics(SM_REMOTESESSION), int(panelTransparencyEnabled()));
    if (hadBackdrop != panel->systemBackdrop && panel->shade.duration)
        hideContentShade();
    COLORREF border = panel->systemBackdrop || next.finish == TileFinish::Plain
                          ? DWMWA_COLOR_DEFAULT : next.rim;
    DwmSetWindowAttribute(panel->window, DWMWA_BORDER_COLOR, &border,
                          sizeof(border));
    if (panel->list) {
        ListView_SetBkColor(panel->list, next.surface);
        ListView_SetTextColor(panel->list, next.foreground);
        releasePreviousPage();
        RedrawWindow(panel->window, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_ALLCHILDREN);
    }
}
static void restorePanelStyle(bool force = false) {
    if (auto f = lookup(groups, panel->folder))
        applyPanelStyle(f->style, force);
}
static void fillColor(HDC dc, const RECT& r, COLORREF color) {
    auto old = SetDCBrushColor(dc, color);
    FillRect(dc, &r, (HBRUSH)GetStockObject(DC_BRUSH));
    SetDCBrushColor(dc, old);
}
static void paintBackdrop(HDC dc, HWND child, const RECT& bounds, int frameWidth = 0) {
    FillRect(dc, &bounds, panel->background);
    if (panel->finish == TileFinish::Plain || !panel->window)
        return;
    POINT start{};
    if (child != panel->window)
        MapWindowPoints(panel->window, child, &start, 1);
    RECT client{0, 0, frameWidth, 0};
    if (!frameWidth)
        GetClientRect(panel->window, &client);
    RECT header{start.x, start.y, start.x + client.right, start.y + px(48)},
        clip{};
    if (!IntersectRect(&clip, &header, &bounds))
        return;
    int saved = SaveDC(dc);
    IntersectClipRect(dc, clip.left, clip.top, clip.right, clip.bottom);
    auto vertex = [](LONG x, LONG y, COLORREF c) {
        return TRIVERTEX{x,
                         y,
                         (COLOR16)(GetRValue(c) * 257),
                         (COLOR16)(GetGValue(c) * 257),
                         (COLOR16)(GetBValue(c) * 257),
                         0};
    };
    if (panel->headerLeft == panel->headerRight)
        fillColor(dc, header, panel->headerLeft);
    else {
        TRIVERTEX stops[] = {
            vertex(header.left, header.top, panel->headerLeft),
            vertex(header.right, header.bottom, panel->headerRight)};
        GRADIENT_RECT pair{0, 1};
        GradientFill(dc, stops, 2, &pair, 1, GRADIENT_FILL_RECT_H);
    }
    RECT seam{header.left + px(12), header.bottom - px(1),
              header.right - px(12), header.bottom};
    fillColor(dc, seam, panel->tileEdge);
    RestoreDC(dc, saved);
}
// GDI clears alpha when drawing text and shapes. Render the dirty rectangle
// over black and white to recover premultiplied coverage without a color key.
// In particular black text and icons matching the old surface remain visible.
struct PanelMatte {
    HPAINTBUFFER handle{};
    HDC dc{};
    RGBQUAD* bits{};
    int stride{};
    bool begin(HDC target, const RECT& bounds) {
        BP_PAINTPARAMS params{sizeof(params), BPPF_NOCLIP};
        handle = BeginBufferedPaint(target, &bounds, BPBF_TOPDOWNDIB, &params, &dc);
        return handle && dc &&
            SUCCEEDED(GetBufferedPaintBits(handle, &bits, &stride)) && bits &&
            stride >= bounds.right - bounds.left;
    }
    ~PanelMatte() {
        if (handle)
            EndBufferedPaint(handle, FALSE);
    }
};
// Only live grid WM_PAINT supplies this optional work record. Other callers
// (page snapshots, owner-draw commands, face) retain the original path.
struct TsacWork {
    TsacSample sample;
    std::array<RECT, 32> dirty{};
    unsigned dirtyCount{};
    RGBQUAD* capture{}; // local, tightly packed; never a panel-owned pointer
};
static inline void tsacRecover(RGBQUAD& b, const RGBQUAD& w) {
    int through = std::min({w.rgbRed - b.rgbRed, w.rgbGreen - b.rgbGreen,
                            w.rgbBlue - b.rgbBlue});
    b.rgbReserved = BYTE(255 - std::max(0, through));
}
static inline void tsacScale(RGBQUAD& b, BYTE opacity) {
    // Match the existing rounding and alpha-zero behavior exactly.
    if (opacity != 255 && b.rgbReserved) {
        auto scale = [opacity](BYTE c) { return BYTE((c * opacity + 127) / 255); };
        b = {scale(b.rgbBlue), scale(b.rgbGreen), scale(b.rgbRed), scale(b.rgbReserved)};
    }
}
// Theme parameters from Microsoft WinUI, SystemControlAcrylicWindowBrush:
// https://github.com/microsoft/microsoft-ui-xaml/blob/main/controls/dev/Materials/Acrylic/AcrylicBrush_themeresources.xaml
// SystemChromeAltHighColor = #1C1C1C (dark) or #FFFFFF (light), opacity 0.8.
// This is the premultiplied BGRA tint for a Win32 bitmap.
static constexpr RGBQUAD windowTint(bool dark, BYTE percent) {
    const unsigned alpha = (255u * percent + 50u) / 100u;
    const BYTE v = BYTE(((dark ? 28u : 255u) * alpha + 127u) / 255u);
    return {v, v, v, BYTE(alpha)};
}
static RGBQUAD panelTint() {
    return panel->activeMaterial == PanelMaterial::Acrylic
               ? windowTint(panel->dark, panel->tintOpacity) : RGBQUAD{};
}
// Source-over in premultiplied space. Opaque icon and text pixels survive
// unchanged. Scale the animation first so the tint never fades with them.
static inline void composePanelPixel(RGBQUAD& b, BYTE opacity, RGBQUAD tint) {
    tsacScale(b, opacity);
    if (!tint.rgbReserved || b.rgbReserved == 255)
        return;
    if (!b.rgbReserved) {
        b = tint;
        return;
    }
    const unsigned through = 255u - b.rgbReserved;
    const unsigned neutral = (tint.rgbBlue * through + 127u) / 255u;
    b.rgbBlue = BYTE(b.rgbBlue + neutral);
    b.rgbGreen = BYTE(b.rgbGreen + neutral);
    b.rgbRed = BYTE(b.rgbRed + neutral);
    b.rgbReserved = BYTE(b.rgbReserved + (tint.rgbReserved * through + 127u) / 255u);
}
static bool clearPanelSurface(HDC dc, const RECT& r) {
    if (IsRectEmpty(&r))
        return true;
    const RGBQUAD tint = panelTint();
    if (!tint.rgbReserved)
        return FillRect(dc, &r, (HBRUSH)GetStockObject(BLACK_BRUSH)) != 0;
    PanelMatte surface;
    if (!surface.begin(dc, r))
        return false;
    GdiFlush();
    for (LONG y = 0; y < r.bottom - r.top; ++y)
        std::fill_n(surface.bits + size_t(y) * surface.stride, r.right - r.left, tint);
    return SUCCEEDED(EndBufferedPaint(std::exchange(surface.handle, nullptr), TRUE));
}
static uint64_t tsacArea(const RECT& r) {
    return IsRectEmpty(&r) ? 0 : uint64_t(r.right - r.left) * uint64_t(r.bottom - r.top);
}
template<class Draw>
static bool paintAcrylicContent(HDC target, const RECT& r, Draw draw, BYTE opacity = 255,
                               TsacWork* work = nullptr, bool snapshot = false) {
    if (IsRectEmpty(&r))
        return true;
    PanelMatte black, white;
    if (!black.begin(target, r) || !white.begin(target, r))
        return false;
    const auto window = panel->window;
    const auto serial = panel->viewSerial;
    if (work) ++work->sample.passes;
    draw(black.dc, (HBRUSH)GetStockObject(BLACK_BRUSH));
    // Shell icon providers may dispatch messages and invalidate the page.
    if (!panel || panel->window != window || panel->viewSerial != serial) {
        if (work) work->sample.aborted = 1;
        return true;
    }
    if (work) ++work->sample.passes;
    draw(white.dc, (HBRUSH)GetStockObject(WHITE_BRUSH));
    if (!panel || panel->window != window || panel->viewSerial != serial) {
        if (work) work->sample.aborted = 1;
        return true;
    }
    GdiFlush();
    const auto width = size_t(r.right - r.left);
    // Previous-page and outgoing-page snapshots are alpha blended on top
    // of the live panel. Leave their background transparent.
    const RGBQUAD tint = snapshot ? RGBQUAD{} : panelTint();
    // Keep the original draw clip. Only skip CPU reconstruction in holes in
    // the update region. BeginPaint already clips the destination to that region.
    // This deliberately avoids changing tile culling, text or overlap order.
    auto reconstruct = [&]<bool Capture>(const RECT& part) {
        for (LONG y = part.top - r.top; y < part.bottom - r.top; ++y) {
            auto b = black.bits + size_t(y) * black.stride;
            auto w = white.bits + size_t(y) * white.stride;
            for (LONG x = part.left - r.left; x < part.right - r.left; ++x) {
                tsacRecover(b[x], w[x]);
                if constexpr (Capture)
                    work->capture[size_t(y) * width + x] = b[x];
                composePanelPixel(b[x], opacity, tint);
            }
        }
        if (work) work->sample.alpha += tsacArea(part);
    };
    if (work && work->capture) {
        reconstruct.template operator()<true>(r);
    } else if (work && work->dirtyCount) {
        work->sample.partial = 1;
        for (unsigned i = 0; i < work->dirtyCount; ++i)
            reconstruct.template operator()<false>(work->dirty[i]);
    } else {
        reconstruct.template operator()<false>(r);
    }
    return SUCCEEDED(EndBufferedPaint(std::exchange(black.handle, nullptr), TRUE));
}
static void paintPanelFace(HDC dc, const RECT& bounds, HBRUSH matte = nullptr) {
    if (matte)
        FillRect(dc, &bounds, matte);
    else
        paintBackdrop(dc, panel->window, bounds);
    if (panel->choosing || panel->filtering) {
        const int radius = px(panel->finish == TileFinish::Plain ? 4 : 7);
        const bool focused = GetFocus() == panel->filter;
        RECT field = panel->searchRect;
        rounded(dc, field, panel->rim, radius);
        InflateRect(&field, -1, -1);
        rounded(dc, field, panel->field, std::max(1, radius - 1));
        RECT line = panel->searchRect;
        line.left += radius;
        line.right -= radius;
        line.top = line.bottom - std::max(1, px(focused ? 2 : 1));
        fillColor(dc, line, focused ? panel->accent :
            blendColor(panel->rim, panel->foreground, .34));
    }
}
static void outlineTile(HDC dc,
                        RECT r,
                        COLORREF edge,
                        COLORREF fill,
                        int radius) {
    rounded(dc, r, edge, radius);
    InflateRect(&r, -px(1), -px(1));
    if (r.right > r.left && r.bottom > r.top)
        rounded(dc, r, fill, std::max(1, radius - px(1)));
}
static constexpr UINT firstStyleCommand = 300;
static std::optional<FolderStyle> styleCommand(UINT id) {
    if (id < firstStyleCommand ||
        id - firstStyleCommand >= std::size(styleLabels))
        return {};
    return static_cast<FolderStyle>(id - firstStyleCommand);
}
static HBITMAP menuSwatch(const FolderPalette& p, int size) {
    BITMAPINFO info{};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), size, -size, 1, 32, BI_RGB};
    void* memory = nullptr;
    auto bmp =
        CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &memory, nullptr, 0);
    if (!bmp)
        return nullptr;
    auto pixels = static_cast<DWORD*>(memory);
    for (int y = 0; y < size; ++y)
        for (int x = 0; x < size; ++x) {
            double u = (x + .5) / size, v = (y + .5) / size;
            double dx = std::max({.20 - u, u - .80, 0.}),
                   dy = std::max({.20 - v, v - .80, 0.});
            bool in = dx * dx + dy * dy <= .028;
            auto c = (u > .63 && v > .25 && v < .75) ? p.accent
                     : v < .36                       ? p.headerLeft
                                                     : p.tile;
            if (in && (u < .11 || v < .11 || u > .89 || v > .89))
                c = p.rim;
            pixels[y * size + x] = in ? 0xff000000u | (GetRValue(c) << 16) |
                                            (GetGValue(c) << 8) | GetBValue(c)
                                      : 0;
        }
    return bmp;
}
static void previewMenuChoice(HMENU selected, UINT id, UINT flags) {
    if (!panel->designMenu || flags == 0xffff)
        return;
    if (selected == panel->designMenu && !(flags & MF_POPUP)) {
        if (auto style = styleCommand(id)) {
            applyPanelStyle(*style);
            return;
        }
    }
    restorePanelStyle();
}
static void choosePanelStyle(const wstring& dest, FolderStyle selected) {
    const HWND window = panel->window;
    const auto previous = revision;
    if (!edit([&](Model& model) {
            if (auto f = lookup(model, dest))
                f->style = selected;
        }))
        return;
    if (window && panel->window == window && panel->folder == dest &&
        panel->rendered == previous)
        panel->rendered = revision;
}
struct RunIdentity {
    wstring key, id, exe;
    bool allowExplicitPath = false;
};
// The shell can assign a desktop app its taskbar ID even when neither the
// process nor the window publishes one. This interface is optional on each build.
struct TaskbarAppResolver : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetAppIDForShortcut(IShellItem*, PWSTR*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetAppIDForShortcutObject(IShellLinkW*, IShellItem*,
                                                                PWSTR*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetAppIDForWindow(HWND, PWSTR*, BOOL*, BOOL*, BOOL*) = 0;
};
static com_ptr<TaskbarAppResolver> createTaskbarAppResolver() {
    constexpr GUID clsid = {0x660b90c8, 0x73a9, 0x4b58,
                            {0x8c, 0xae, 0x35, 0x5b, 0x7f, 0x55, 0x34, 0x1b}};
    constexpr GUID iid = {0xde25675a, 0x72de, 0x44b4,
                          {0x93, 0x73, 0x05, 0x17, 0x04, 0x50, 0xc1, 0x40}};
    com_ptr<TaskbarAppResolver> resolver;
    CoCreateInstance(clsid, nullptr, CLSCTX_INPROC_SERVER | CLSCTX_INPROC_HANDLER,
                     iid, resolver.put_void());
    return resolver;
}
static wstring takeShellAppId(HRESULT status, PWSTR value) {
    std::unique_ptr<wchar_t, decltype(&CoTaskMemFree)> owned(value, CoTaskMemFree);
    return SUCCEEDED(status) && value ? value : L"";
}
static bool hasAppShortcutTarget(IShellLinkW* link, const wstring& path) {
    if (!path.empty())
        return equal(fs::path(path).extension().wstring(), L".exe");
    // Installer-advertised and AppsFolder shortcuts can have no filesystem path.
    com_ptr<IShellLinkDataList> data;
    DWORD flags = 0;
    if (SUCCEEDED(link->QueryInterface(IID_PPV_ARGS(data.put()))) &&
        SUCCEEDED(data->GetFlags(&flags)) && (flags & SLDF_HAS_DARWINID))
        return true;
    PIDLIST_ABSOLUTE target = nullptr, apps = nullptr;
    bool isApp = SUCCEEDED(link->GetIDList(&target)) && target &&
                 SUCCEEDED(SHGetKnownFolderIDList(FOLDERID_AppsFolder, KF_FLAG_DEFAULT,
                                                  nullptr, &apps)) && apps &&
                 ILIsParent(apps, target, TRUE);
    CoTaskMemFree(apps);
    CoTaskMemFree(target);
    return isApp;
}
static wstring itemString(IShellItem2* item, REFPROPERTYKEY property) {
    PWSTR value = nullptr;
    if (!item || FAILED(item->GetString(property, &value)) || !value)
        return {};
    wstring s(value);
    CoTaskMemFree(value);
    return s;
}
// Resolve a shortcut once per folder snapshot, always off the panel thread.
static RunIdentity runningIdentity(const App& app, TaskbarAppResolver* resolver) {
    RunIdentity key{app.target, app.id};
    auto path = fs::path(launchTarget(app));
    auto ext = path.extension().wstring();
    if (equal(ext, L".lnk")) {
        com_ptr<IShellLinkW> link;
        if (SUCCEEDED(CoCreateInstance(CLSID_ShellLink, nullptr,
                                       CLSCTX_INPROC_SERVER,
                                       IID_PPV_ARGS(link.put()))) &&
            SUCCEEDED(link.as<IPersistFile>()->Load(path.c_str(), STGM_READ))) {
            auto props = link.try_as<IPropertyStore>();
            PROPVARIANT v{};
            if (key.id.empty() && props &&
                SUCCEEDED(props->GetValue(kModelId, &v)) && v.vt == VT_LPWSTR &&
                v.pwszVal)
                key.id = v.pwszVal;
            PropVariantClear(&v);
            wchar_t target[32768]{}, args[2048]{};
            if (SUCCEEDED(link->GetArguments(args, ARRAYSIZE(args))) && !*args) {
                if (SUCCEEDED(link->GetPath(target, ARRAYSIZE(target), nullptr, 0)))
                    key.exe = target;
                // A document or a URL shortcut should still open its own target.
                if (resolver && key.id.empty() && hasAppShortcutTarget(link.get(), key.exe)) {
                    if (auto item = shellItem(path.wstring())) {
                        PWSTR value = nullptr;
                        HRESULT hr = resolver->GetAppIDForShortcutObject(link.get(), item.get(), &value);
                        key.id = takeShellAppId(hr, value);
                    }
                }
            }
        }
    } else if (prefix(app.target, L"shell:AppsFolder\\")) {
        if (key.id.empty())
            key.id = app.target.substr(17);
        auto shell = shellItem(app.target);
        auto item =
            shell ? shell.try_as<IShellItem2>() : com_ptr<IShellItem2>{};
        if (item) {
            auto shellId = itemString(item.get(), kModelId);
            if (!shellId.empty())
                key.id = std::move(shellId);
            key.exe = itemString(item.get(), PKEY_Link_TargetParsingPath);
        }
        if (key.exe.empty() && fs::path(app.id).is_absolute())
            key.exe = app.id;
    } else if (equal(ext, L".exe"))
        key.exe = app.target;
    if (!key.exe.empty()) {
        auto executable = fs::path(key.exe);
        if (!executable.is_absolute() ||
            !equal(executable.extension().wstring(), L".exe"))
            key.exe.clear();
        else {
            // A web app can share its browser executable with many unrelated
            // windows.
            auto file = executable.filename().wstring();
            if (StrStrIW(key.id.c_str(), L"_crx_"))
                key.exe.clear();
            key.allowExplicitPath =
                key.id.empty() && !equal(file, L"chrome.exe") &&
                !equal(file, L"msedge.exe") && !equal(file, L"brave.exe") &&
                !equal(file, L"firefox.exe") && !equal(file, L"opera.exe") &&
                !equal(file, L"vivaldi.exe");
        }
    }
    return key;
}
static bool appWindowVisible(HWND w) {
    if (!IsWindowVisible(w) || w == GetShellWindow())
        return false;
    auto ex = GetWindowLongPtrW(w, GWL_EXSTYLE);
    if ((ex & WS_EX_TOOLWINDOW) ||
        ((ex & WS_EX_NOACTIVATE) && !(ex & WS_EX_APPWINDOW)) ||
        (GetWindow(w, GW_OWNER) && !(ex & WS_EX_APPWINDOW)))
        return false;
    wchar_t name[64]{};
    GetClassNameW(w, name, ARRAYSIZE(name));
    if (!wcscmp(name, L"WorkerW") || !wcscmp(name, L"Progman") ||
        !wcscmp(name, L"Shell_TrayWnd") ||
        !wcscmp(name, L"Shell_SecondaryTrayWnd"))
        return false;
    DWORD cloaked = 0;
    DwmGetWindowAttribute(w, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
    return !cloaked;
}
struct ProcessIdentity {
    wstring id, exe;
};
static ProcessIdentity processIdentity(DWORD pid) {
    ProcessIdentity out;
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process)
        return out;
    wchar_t exe[32768]{}, id[256]{};
    DWORD count = ARRAYSIZE(exe);
    UINT32 length = ARRAYSIZE(id);
    if (QueryFullProcessImageNameW(process, 0, exe, &count))
        out.exe.assign(exe, count);
    if (GetApplicationUserModelId(process, &length, id) == ERROR_SUCCESS)
        out.id = id;
    CloseHandle(process);
    return out;
}
static wstring explicitWindowId(HWND w) {
    com_ptr<IPropertyStore> props;
    if (FAILED(SHGetPropertyStoreForWindow(w, IID_PPV_ARGS(props.put()))))
        return {};
    PROPVARIANT v{};
    wstring id;
    if (SUCCEEDED(props->GetValue(kModelId, &v)) && v.vt == VT_LPWSTR &&
        v.pwszVal)
        id = v.pwszVal;
    PropVariantClear(&v);
    return id;
}
static WindowMatches matchOpenWindows(const std::vector<RunIdentity>& keys,
                                      TaskbarAppResolver* resolver) {
    WindowMatches result;
    if (keys.empty())
        return result;
    struct Enumeration {
        std::vector<HWND> windows;
        bool failed = false;
    } list;
    EnumWindows(
        [](HWND w, LPARAM lp) -> BOOL {
            auto& found = *reinterpret_cast<Enumeration*>(lp);
            try {
                if (appWindowVisible(w))
                    found.windows.push_back(w);
                return TRUE;
            } catch (...) {
                found.failed = true;
                return FALSE;
            }
        },
        reinterpret_cast<LPARAM>(&list));
    if (list.failed)
        return result;
    std::map<wstring, wstring, IgnoreCase> pathOwners;
    std::set<wstring, IgnoreCase> sharedPaths;
    for (const auto& key : keys)
        if (!key.exe.empty() && !key.id.empty()) {
            auto [it, inserted] = pathOwners.try_emplace(key.exe, key.id);
            if (!inserted && !equal(it->second, key.id))
                sharedPaths.insert(key.exe);
        }
    const bool resolveWindowIds = resolver && std::any_of(
        keys.begin(), keys.end(), [](const RunIdentity& key) { return !key.id.empty(); });
    std::map<DWORD, ProcessIdentity> processes;
    auto process = [&](DWORD pid) -> const ProcessIdentity& {
        auto [it, inserted] = processes.try_emplace(pid);
        if (inserted)
            it->second = processIdentity(pid);
        return it->second;
    };
    for (HWND w : list.windows) {
        DWORD pid = 0;
        GetWindowThreadProcessId(w, &pid);
        if (!pid)
            continue;
        const auto& owner = process(pid);
        auto publishedId = explicitWindowId(w);
        if (publishedId.empty())
            if (HWND child = FindWindowExW(
                    w, nullptr, L"Windows.UI.Core.CoreWindow", nullptr)) {
                DWORD childPid = 0;
                GetWindowThreadProcessId(child, &childPid);
                if (childPid)
                    publishedId = process(childPid).id;
            }
        wstring shellId;
        if (publishedId.empty() && resolveWindowIds) {
            PWSTR value = nullptr;
            HRESULT hr = resolver->GetAppIDForWindow(w, &value, nullptr, nullptr, nullptr);
            shellId = takeShellAppId(hr, value);
        }
        if (publishedId.empty())
            publishedId = owner.id;
        const auto& effectiveId = shellId.empty() ? publishedId : shellId;
        for (const auto& key : keys) {
            // A plain executable with no app ID keeps its existing path-matching
            // rules regardless of which other apps are present in this folder.
            const auto& id = key.id.empty() ? publishedId : effectiveId;
            bool idMatch = !id.empty() && !key.id.empty() && equal(id, key.id);
            bool pathMatch =
                !key.exe.empty() && equal(key.exe, owner.exe) &&
                (id.empty() ? key.id.empty() || !sharedPaths.contains(key.exe)
                            : key.allowExplicitPath);
            if (idMatch || pathMatch)
                result[key.key].push_back({w, pid});
        }
    }
    return result;
}
struct WindowScanJob {
    HWND notify{};
    uint64_t request{};
    std::shared_ptr<const std::vector<App>> apps;
    std::optional<MenuAction> click{};
};
struct WindowScanner {
    std::mutex lock;
    std::condition_variable changed;
    std::thread thread;
    bool stopping = false;
    std::optional<WindowScanJob> next;
    std::deque<WindowScanJob> clicks;
    std::deque<std::pair<MenuAction, std::vector<AppWindow>>> readyClicks;
    uint64_t ready = 0;
    WindowMatches result;
};
[[clang::no_destroy]] static std::optional<WindowScanner> windowScanner;
static uint64_t windowSequence = 0;
static void runningWorker() {
    auto& worker = *windowScanner;
    auto init = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    auto resolver = SUCCEEDED(init) ? createTaskbarAppResolver() : com_ptr<TaskbarAppResolver>{};
    std::shared_ptr<const std::vector<App>> cached;
    std::vector<RunIdentity> keys;
    for (;;) {
        WindowScanJob job;
        {
            std::unique_lock guard(worker.lock);
            worker.changed.wait(guard, [&] {
                return worker.stopping || worker.next.has_value() ||
                       !worker.clicks.empty();
            });
            if (worker.stopping)
                break;
            if (!worker.clicks.empty()) {
                job = std::move(worker.clicks.front());
                worker.clicks.pop_front();
            } else {
                job = std::move(*worker.next);
                worker.next.reset();
            }
        }
        WindowMatches result;
        try {
            if (cached != job.apps) {
                keys.clear();
                for (const auto& a : *job.apps)
                    keys.push_back(runningIdentity(a, resolver.get()));
                cached = job.apps;
            }
            result = matchOpenWindows(keys, resolver.get());
        } catch (...) {
            cached.reset();
        }
        std::lock_guard guard(worker.lock);
        if (worker.stopping)
            break;
        if (job.click) {
            auto windows = result.find(job.click->target);
            worker.readyClicks.emplace_back(std::move(*job.click),
                                            windows == result.end()
                                                ? std::vector<AppWindow>{}
                                                : std::move(windows->second));
            if (!PostMessageW(job.notify, kMenuLaunchReady, 0, 0))
                worker.readyClicks.pop_back();
        } else if (!worker.next) {
            worker.ready = job.request;
            worker.result = std::move(result);
            PostMessageW(job.notify, kRunningReady, WPARAM(job.request), 0);
        }
    }
    resolver = nullptr;
    if (SUCCEEDED(init))
        CoUninitialize();
}
static void stopRunningWorker() {
    if (!windowScanner)
        return;
    auto& worker = *windowScanner;
    {
        std::lock_guard guard(worker.lock);
        worker.stopping = true;
        worker.next.reset();
        worker.clicks.clear();
        worker.readyClicks.clear();
    }
    worker.changed.notify_one();
    if (worker.thread.joinable())
        worker.thread.join();
    windowScanner.reset();
}
static bool requestWindowScan(bool forClick) {
    if (!panel->window || panel->closing || panel->choosing || stopping)
        return false;
    // Keep an explicit click's snapshot ahead of refreshes caused by other windows.
    if (!forClick && panel->pendingClick && panel->clickSerial == panel->viewSerial &&
        panel->windowFolder == panel->folder && panel->windowRevision == revision) {
        panel->runningDirty = true;
        return false;
    }
    if (!forClick && (panel->dragging || panel->pressed >= 0 || panel->transfer ||
                      panel->incoming.token)) {
        panel->runningDirty = true;
        return false;
    }
    auto f = lookup(groups, panel->folder);
    if (!f || f->apps.empty())
        return false;
    if (panel->windowFolder != f->id || panel->windowRevision != revision ||
        !panel->windowMembers) {
        panel->windowMembers = std::make_shared<const std::vector<App>>(f->apps);
        panel->windowFolder = f->id;
        panel->windowRevision = revision;
    }
    auto& worker = windowScanner ? *windowScanner : windowScanner.emplace();
    {
        std::lock_guard guard(worker.lock);
        if (worker.stopping)
            return false;
        if (!worker.thread.joinable())
            worker.thread = std::thread(runningWorker);
        panel->windowRequest = ++windowSequence;
        panel->runningDirty = false;
        worker.next.emplace(WindowScanJob{panel->window, panel->windowRequest,
                                          panel->windowMembers});
    }
    worker.changed.notify_one();
    return true;
}
static void scheduleWindowScan() {
    if (!panel->window || panel->closing || panel->choosing)
        return;
    panel->runningDirty = true;
    if (!panel->windowTimer && panel->pressed < 0 && !panel->transfer &&
        !panel->incoming.token)
        panel->windowTimer =
            SetTimer(panel->window, kRunningTimer, 90, nullptr) != 0;
}
static void CALLBACK runningWindowEvent(HWINEVENTHOOK hook,
                                        DWORD event,
                                        HWND window,
                                        LONG object,
                                        LONG child,
                                        DWORD,
                                        DWORD) {
    if (hook != panel->windowHook || !window || window == panel->window ||
        object != OBJID_WINDOW || child != CHILDID_SELF)
        return;
    if (event == EVENT_OBJECT_DESTROY) {
        bool tracked = std::any_of(
            panel->openWindows.begin(), panel->openWindows.end(),
            [&](const auto& entry) {
                return std::any_of(
                    entry.second.begin(), entry.second.end(),
                    [&](const AppWindow& ref) { return ref.window == window; });
            });
        if (!tracked)
            return;
    } else if (GetAncestor(window, GA_ROOT) != window ||
               (GetWindowLongPtrW(window, GWL_EXSTYLE) & WS_EX_TOOLWINDOW))
        return;
    scheduleWindowScan();
}
static void stopWindowTracking(HWND w) {
    if (auto hook = std::exchange(panel->windowHook, nullptr))
        UnhookWinEvent(hook);
    if (std::exchange(panel->windowTimer, false))
        KillTimer(w, kRunningTimer);
    panel->windowRequest = 0;
    panel->runningDirty = false;
    panel->pendingClick.reset();
}
static void updateWindowTracking(bool hasMembers) {
    if (!hasMembers || panel->choosing || panel->closing || stopping) {
        stopWindowTracking(panel->window);
        if (!hasMembers)
            panel->openWindows.clear();
        return;
    }
    const bool starting = !panel->windowHook;
    if (starting)
        panel->windowHook = SetWinEventHook(EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE, nullptr,
                                            runningWindowEvent, 0, 0, WINEVENT_OUTOFCONTEXT);
    if (starting || panel->windowFolder != panel->folder || panel->windowRevision != revision)
        scheduleWindowScan();
}
static bool liveAppWindow(const AppWindow& ref) {
    DWORD pid = 0;
    return GetWindowThreadProcessId(ref.window, &pid) && pid == ref.pid &&
           appWindowVisible(ref.window);
}
static void openFromFolder(const App& app, std::vector<AppWindow> matches) {
    if (GetKeyState(VK_CONTROL) & 0x8000)
        return;
    std::erase_if(matches,
                  [](const AppWindow& ref) { return !liveAppWindow(ref); });
    if (!preferOpenWindow || matches.empty() || sharesShortcutId(app)) {
        dismissPanel();
        if (!launch(app))
            note(uiText(UiString::BrokenShortcut));
        return;
    }
    // EnumWindows supplies Z order. Prefer the foremost visible, unminimized
    // window.
    auto front = std::find_if(
        matches.begin(), matches.end(),
        [](const AppWindow& ref) { return !IsIconic(ref.window); });
    const auto& ref = front == matches.end() ? matches.front() : *front;
    HWND target = GetLastActivePopup(ref.window);
    if (!target || !IsWindowVisible(target))
        target = ref.window;
    if (IsIconic(ref.window))
        ShowWindowAsync(ref.window, SW_RESTORE);
    // A non-animated dismissal hides the foreground panel immediately. Request
    // activation while Explorer still owns the user's click.
    BOOL activated = SetForegroundWindow(target);
    dismissPanel();
    if (!activated) {
        FLASHWINFO flash{sizeof(flash), target, FLASHW_TRAY, 2, 0};
        FlashWindowEx(&flash);
    }
}
static void launchMenuMember(const MenuAction& command) {
    const auto* app = menuMember(command);
    if (!app || !controller || (GetKeyState(VK_CONTROL) & 0x8000))
        return;
    if (!preferOpenWindow) {
        auto chosen = *app;
        openFromFolder(chosen, {});
        return;
    }
    const auto* folder = lookup(groups, command.folder);
    auto members = panel->windowMembers && panel->windowFolder == folder->id &&
                           panel->windowRevision == revision
                       ? panel->windowMembers
                       : std::make_shared<const std::vector<App>>(folder->apps);
    auto& worker = windowScanner ? *windowScanner : windowScanner.emplace();
    {
        std::lock_guard guard(worker.lock);
        if (worker.stopping)
            return;
        if (!worker.thread.joinable())
            worker.thread = std::thread(runningWorker);
        worker.clicks.push_back({controller, 0, std::move(members), command});
    }
    worker.changed.notify_one();
}
static void acceptMenuLaunches() {
    if (!windowScanner)
        return;
    decltype(windowScanner->readyClicks) ready;
    {
        std::lock_guard guard(windowScanner->lock);
        ready.swap(windowScanner->readyClicks);
    }
    for (auto& [command, windows] : ready)
        if (const auto* app = menuMember(command)) {
            auto chosen = *app;
            openFromFolder(chosen, std::move(windows));
        }
}
static void acceptWindowScan(uint64_t serial) {
    if (!windowScanner || !serial || serial != panel->windowRequest || panel->closing)
        return;
    WindowMatches next;
    {
        std::lock_guard guard(windowScanner->lock);
        if (serial != windowScanner->ready)
            return;
        next.swap(windowScanner->result);
        windowScanner->ready = 0;
    }
    if (panel->windowFolder != panel->folder ||
        panel->windowRevision != revision) {
        scheduleWindowScan();
        return;
    }
    for (auto it = next.begin(); it != next.end();) {
        std::erase_if(it->second, [](const AppWindow& ref) {
            DWORD pid = 0;
            return !GetWindowThreadProcessId(ref.window, &pid) ||
                   ref.pid != pid || !IsWindowVisible(ref.window);
        });
        if (it->second.empty())
            it = next.erase(it);
        else
            ++it;
    }
    if (panel->openWindows != next) {
        panel->openWindows = std::move(next);
        if (!panel->dragging && !panel->transfer)
            InvalidateRect(panel->list, nullptr, FALSE);
    }
    if (panel->pendingClick) {
        auto app = std::move(*panel->pendingClick);
        panel->pendingClick.reset();
        if (panel->clickSerial == panel->viewSerial && !panel->choosing &&
            !panel->dragging && !panel->transfer && panel->pressed < 0 &&
            !panel->incoming.token) {
            auto it = panel->openWindows.find(app.target);
            openFromFolder(app, it == panel->openWindows.end()
                                    ? std::vector<AppWindow>{}
                                    : it->second);
        }
    }
    if (panel->runningDirty)
        scheduleWindowScan();
}
// TrackPopupMenuEx can return before the same outside pointer-down is
// dispatched to the opener. Discard just that old event, never a later click.
static bool replayedOpenerDown(DWORD down, DWORD dismissed) {
    return DWORD(dismissed - down) <= 120;
}
static void toggleOptions(wstring dest);

static void manage(wstring dest) {
    auto folder = lookup(groups, dest);
    if (!folder || panel->folder != dest || !panel->window)
        return;
    const HWND window = panel->window;
    const auto active = folder->style;
    const auto actions = folderActions(dest);
    struct Swatches {
        std::array<HBITMAP, std::size(styleLabels)> images{};
        ~Swatches() {
            for (auto bmp : images)
                if (bmp)
                    DeleteObject(bmp);
        }
    } swatches;
    Menu menu, styles;
    if (!menu.h || !styles.h)
        return;
    static const auto language = static_cast<size_t>(userLanguage());
    auto settings = appearanceSettings.load();
    for (size_t i = 0; i < std::size(styleLabels); ++i) {
        if (i == 1)
            styles.sep();
        UINT command = firstStyleCommand + static_cast<UINT>(i);
        styles.item(command, styleLabels[i].names[language]);
        if (i && !panel->highContrast) {
            auto palette = paletteFor(static_cast<FolderStyle>(i),
                                      panel->systemDark, settings.accent, false);
            if (auto bmp = menuSwatch(palette, std::clamp(px(16), 12, 48))) {
                swatches.images[i] = bmp;
                MENUITEMINFOW item{sizeof(item)};
                item.fMask = MIIM_BITMAP;
                item.hbmpItem = bmp;
                SetMenuItemInfoW(styles.h, command, FALSE, &item);
            }
        }
    }
    CheckMenuRadioItem(
        styles.h, firstStyleCommand,
        firstStyleCommand + static_cast<UINT>(std::size(styleLabels)) - 1,
        firstStyleCommand + static_cast<UINT>(active), MF_BYCOMMAND);
    HMENU submenu = styles.h;
    bool linked = false;
    for (size_t i = 0; i < actions.size(); ++i) {
        if (actions[i].kind == FolderAction::Remove)
            menu.sep();
        menu.item(static_cast<UINT>(i + 1), actions[i].label);
        if (actions[i].kind == FolderAction::Rename) {
            linked = AppendMenuW(menu.h, MF_POPUP,
                                 reinterpret_cast<UINT_PTR>(submenu),
                                 uiText(UiString::Appearance)) != FALSE;
            if (linked)
                styles.h = nullptr;  // The parent now owns the submenu.
        }
    }
    constexpr UINT findCommand = 0x5230, undoCommand = 0x5231;
    menu.sep();
    menu.item(findCommand,
              wstring(uiText(UiString::FindInFolder)) + L"\tCtrl+F");
    if (canUndoMove())
        menu.item(undoCommand,
                  wstring(uiText(UiString::UndoMove)) + L"\tCtrl+Z");
    panel->designMenu = linked ? submenu : nullptr;
    TPMPARAMS placement{sizeof(placement)};
    GetWindowRect(panel->more, &placement.rcExclude);
    RECT anchor = placement.rcExclude;
    InflateRect(&placement.rcExclude, 0, px(4));
    POINT origin{anchor.right, placement.rcExclude.bottom};
    panel->optionsOpen = true;
    panel->menuDismissed.reset();
    RedrawWindow(panel->more, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
    auto cmd = menu.show(window, &placement, &origin);
    if (!panel || panel->window != window || panel->folder != dest)
        return;
    panel->designMenu = nullptr;
    panel->optionsOpen = false;
    POINT cursor{};
    if (!cmd && GetCursorPos(&cursor) && PtInRect(&anchor, cursor))
        panel->menuDismissed = GetTickCount();
    InvalidateRect(panel->more, nullptr, FALSE);
    if (auto selected = styleCommand(cmd))
        choosePanelStyle(dest, *selected);
    if (panel->window != window || panel->folder != dest)
        return;
    restorePanelStyle();
    if (cmd == findCommand)
        findInFolder();
    else if (cmd == undoCommand) {
        if (undoMove())
            refreshPanel();
    } else if (cmd > 0 && cmd <= actions.size())
        runFolderAction(actions[cmd - 1]);
}
static void toggleOptions(wstring dest) {
    if (panel->optionsOpen) {
        EndMenu();
        return;
    }
    if (panel->choosing || panel->closing || panel->browsing || activeModal)
        return;
    manage(std::move(dest));
}
static void redrawTile(int n) {
    AppRects r;
    if (appRects(n, r))
        InvalidateRect(panel->list, &r.cell, FALSE);
}
static void highlight(int n) {
    if (panel->hot == n)
        return;
    if (onPage(panel->hot))
        target(panel->tiles[panel->hot - firstItem()].hover, 0, 125);
    redrawTile(panel->hot);
    panel->hot = n;
    if (onPage(n))
        target(panel->tiles[n - firstItem()].hover, 1, 105);
    redrawTile(n);
}
static void clearPanelSelection() {
    if (panel->selection.empty())
        return;
    panel->selection.clear();
    InvalidateRect(panel->list, nullptr, FALSE);
}
static void toggleSelection(int n) {
    const auto& key = panel->apps[n].target;
    if (!panel->selection.erase(key))
        panel->selection.insert(key);
    redrawTile(n);
}
static void cancelSelectionHold() {
    if (panel->holdDue && panel->list)
        KillTimer(panel->list, kSelectHoldTimer);
    panel->holdDue = 0;
}
static void acceptSelectionHold() {
    if (!panel->holdDue || GetTickCount64() < panel->holdDue)
        return;
    cancelSelectionHold();
    if (!onPage(panel->pressed) || panel->dragging ||
        GetCapture() != panel->list || (GetKeyState(VK_CONTROL) & 0x8000))
        return;
    panel->pendingClick.reset();
    panel->selectedOnHold = true;
    toggleSelection(panel->pressed);
}
static void collectDragApps(int pressed) {
    panel->dragIndices.clear();
    panel->dragApps.clear();
    if (!panel->selection.contains(panel->apps[pressed].target)) {
        panel->dragIndices.push_back(pressed);
        panel->dragApps.push_back(panel->apps[pressed]);
        return;
    }
    for (int i = 0; i < (int)panel->apps.size(); ++i)
        if (panel->selection.contains(panel->apps[i].target)) {
            panel->dragIndices.push_back(i);
            panel->dragApps.push_back(panel->apps[i]);
        }
}
static int groupInsertion(const std::vector<int>& selected, int from, int to) {
    const int boundary = to + (to > from);
    return boundary -
           int(std::lower_bound(selected.begin(), selected.end(), boundary) -
               selected.begin());
}
static void arrangeDrag(int dest) {
    auto now = motionTime();
    const int insertion =
        panel->dragIndices.size() > 1 && dest >= 0
            ? groupInsertion(panel->dragIndices, panel->pressed, dest)
            : 0;
    for (int local = 0; local < (int)panel->tiles.size(); ++local) {
        int n = firstItem() + local, slot = n;
        if (panel->dragging && panel->dragIndices.size() > 1) {
            if (dest >= 0 && dest != panel->pressed) {
                const auto& indices = panel->dragIndices;
                auto at = std::lower_bound(indices.begin(), indices.end(), n);
                if (at == indices.end() || *at != n) {
                    int rank = n - int(at - indices.begin());
                    slot = rank + (rank >= insertion ? int(indices.size()) : 0);
                }
            }
        } else if (panel->dragging && !panel->choosing && dest >= 0 &&
                   n != panel->pressed) {
            // Keep potential swap targets still until release. Passing over
            // intermediate tiles must not send each one flying to the origin.
            if (panel->swapPreview)
                slot = n;
            else if (n > panel->pressed && n <= dest)
                slot = n - 1;
            else if (n < panel->pressed && n >= dest)
                slot = n + 1;
        }
        int dx = 0, dy = 0;
        if (onPage(slot)) {
            int t = slot - firstItem();
            dx = ((t % panel->columns) - (local % panel->columns)) *
                 panel->cellWidth;
            dy = ((t / panel->columns) - (local / panel->columns)) *
                 panel->cellHeight;
        } else if (slot != n)
            dy = slot < firstItem() ? -panel->cellHeight : panel->cellHeight;
        target(panel->tiles[local].dx, dx, Slide::settleMs, now);
        target(panel->tiles[local].dy, dy, Slide::settleMs, now);
    }
    if (!panel->motion || !panel->frame)
        InvalidateRect(panel->list, nullptr, FALSE);
}
static int panelGridTop() {
    return px(panel->choosing || panel->filtering ? 96 : 52);
}
static int panelFooter() {
    return px(panel->choosing || pageCount() > 1 ? 40 : 12);
}
static void layoutPanelChildren(int w, int h) {
    const int pad = px(12), side = px(32), gap = px(4);
    const bool childPage = panel->choosing || panel->filtering;
    const int last = w - pad - side;
    int fileWidth = side;
    if (panel->choosing && panel->finish == TileFinish::Plain && w >= px(390)) {
        fileWidth = px(158);
        if (auto dc = GetDC(panel->add)) {
            auto old = SelectObject(dc, panel->normalFont);
            SIZE label{};
            PCWSTR text = uiText(UiString::FromFile);
            if (GetTextExtentPoint32W(dc, text, lstrlenW(text), &label))
                fileWidth = std::clamp(int(label.cx) + px(48), px(100), px(178));
            SelectObject(dc, old);
            ReleaseDC(panel->add, dc);
        }
    }
    const int addX = panel->choosing ? w - pad - fileWidth : last - side - gap;
    const int titleX = childPage ? pad + side + px(8) : pad + px(4);
    MoveWindow(panel->back, pad, px(10), side, side, FALSE);
    MoveWindow(panel->title, titleX, px(10), std::max(1, addX - titleX - gap), side, FALSE);
    MoveWindow(panel->add, addX, px(10), fileWidth, side, FALSE);
    MoveWindow(panel->more, last, px(10), side, side, FALSE);
    ShowWindow(panel->back, childPage ? SW_SHOWNA : SW_HIDE);
    ShowWindow(panel->more, panel->choosing ? SW_HIDE : SW_SHOWNA);
    panel->searchRect = {pad, px(54), w - pad, px(86)};
    if (panel->filter && childPage) {
        MoveWindow(panel->lens, pad + px(4), px(57), px(26), px(26), FALSE);
        MoveWindow(panel->filter, pad + px(32),
                   px(54) + (px(32) - panel->lineHeight) / 2,
                   std::max(1, w - 2 * pad - px(42)), panel->lineHeight + 1, FALSE);
    }
    const int bodyY = panelGridTop();
    const int gridHeight = std::max(1, h - bodyY - panelFooter());
    const int listWidth =
        std::max(1, std::min(w, panel->columns * panel->cellWidth));
    MoveWindow(panel->empty, pad, bodyY, std::max(1, w - 2 * pad), gridHeight, FALSE);
    MoveWindow(panel->list, (w - listWidth) / 2, bodyY, listWidth, gridHeight, FALSE);
    if (panel->pager && (panel->choosing || pageCount() > 1)) {
        const int y = h - px(36), ind = px(76), btn = px(32);
        MoveWindow(panel->prev, (w - ind) / 2 - btn, y, btn, btn, FALSE);
        MoveWindow(panel->pager, (w - ind) / 2, y, ind, btn, FALSE);
        MoveWindow(panel->next, (w + ind) / 2, y, btn, btn, FALSE);
    }
}
static constexpr unsigned kPanelRevealMs = 165;
static constexpr int kPanelSlideDip = 7;

static int panelRevealShift(double now) {
    const int sign = panel->rest.bottom <= panel->anchor.top ? 1 : -1;
    const int shift = int(std::lround(px(kPanelSlideDip) * (1 - panel->reveal.value(now))));
    return sign * std::max(0, shift - panel->heldRevealShift);
}
// Print only this popup's own controls. The old page can finish fading while
// the live search field already has focus and accepts keyboard input.
static void snapshotPage(HDC dc, const RECT& bounds, HBRUSH matte = nullptr) {
    paintPanelFace(dc, bounds, matte);
    HWND first = GetWindow(panel->window, GW_CHILD);
    for (HWND child = first ? GetWindow(first, GW_HWNDLAST) : nullptr; child;
         child = GetWindow(child, GW_HWNDPREV)) {
        if (child == panel->contentCover || !IsWindowVisible(child))
            continue;
        RECT r{};
        GetClientRect(child, &r);
        POINT origin{};
        MapWindowPoints(child, panel->window, &origin, 1);
        int saved = SaveDC(dc);
        if (saved) {
            SetViewportOrgEx(dc, origin.x, origin.y, nullptr);
            IntersectClipRect(dc, 0, 0, r.right, r.bottom);
            auto old = std::exchange(panel->printMatte, matte);
            SendMessageW(child, WM_PRINTCLIENT, (WPARAM)dc, PRF_CLIENT | PRF_ERASEBKGND);
            panel->printMatte = old;
            RestoreDC(dc, saved);
        }
    }
}
static void releaseShadePixels() {
    if (auto dc = std::exchange(panel->shadeDC, nullptr)) {
        if (panel->shadeStock)
            DeleteObject(SelectObject(dc, std::exchange(panel->shadeStock, nullptr)));
        DeleteDC(dc);
    }
}
static void setForegroundOpacity(BYTE opacity) {
    if (std::exchange(panel->foregroundOpacity, opacity) == opacity || !panel->window)
        return;
    if (panel->filter)
        SetLayeredWindowAttributes(panel->filter, 0, opacity, LWA_ALPHA);
    RedrawWindow(panel->window, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN);
}
static void hideContentShade() {
    setForegroundOpacity(255);
    panel->alphaShade = false;
    panel->shade.set(0);
    panel->departingPage = false;
    if (panel->contentShade && IsWindowVisible(panel->contentShade))
        ShowWindow(panel->contentShade, SW_HIDE);
    releaseShadePixels();
}
// Position, pixels and initial alpha are submitted together. In particular a
// reused window must never present the old page at the new page's origin.
static bool startContentShade(bool departing, BYTE opacity = 255) {
    // A rapid reversal keeps the last presented image until its replacement is ready.
    releaseShadePixels();
    if (panel->systemBackdrop && !departing) {
        // Fade in the controls on the live backdrop instead of covering it
        // with an opaque image of the neutral palette.
        hideContentShade();
        panel->shadeOpacity = opacity;
        panel->shade.set(opacity / 255.);
        target(panel->shade, 0, 100);
        if (panel->shade.duration)
            setForegroundOpacity(255 - opacity);
        return panel->shade.duration != 0;
    }
    setForegroundOpacity(255);
    if (!panel->contentShade) {
        panel->contentShade = CreateWindowExW(
            WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW | WS_EX_TOPMOST,
            L"STATIC", L"", WS_POPUP | WS_DISABLED, 0, 0, 1, 1,
            panel->window, nullptr, moduleInstance(), nullptr);
        if (!panel->contentShade)
            return false;
    }
    RECT client{};
    GetClientRect(panel->window, &client);
    RECT r = client;
    MapWindowPoints(panel->window, nullptr, reinterpret_cast<POINT*>(&r), 2);
    const int inset = std::max(1, px(1));
    InflateRect(&r, -inset, -inset);
    if (IsRectEmpty(&r)) return false;
    HWND w = panel->contentShade;
    SIZE size{r.right - r.left, r.bottom - r.top};
    POINT origin{r.left, r.top};
    const int radius = std::max(1, px(panel->shownStyle == FolderStyle::Oled ||
                                     panel->shownStyle == FolderStyle::Paper ? 4 : 8) - inset);
    HRGN clip = CreateRoundRectRgn(0, 0, size.cx + 1, size.cy + 1, 2 * radius, 2 * radius);
    if (!clip || !SetWindowRgn(w, clip, FALSE)) {
        if (clip) DeleteObject(clip);
        return false;
    }
    HDC windowDC = GetDC(panel->window);
    if (!windowDC)
        return false;
    HDC dc = panel->shadeDC = CreateCompatibleDC(windowDC);
    HBITMAP bitmap = dc ? CreateCompatibleBitmap(windowDC, client.right, client.bottom) : nullptr;
    ReleaseDC(panel->window, windowDC);
    auto stock = bitmap ? SelectObject(dc, bitmap) : nullptr;
    if (!stock || stock == HGDI_ERROR) {
        if (bitmap) DeleteObject(bitmap);
        return false;
    }
    panel->shadeStock = stock;
    panel->departingPage = departing;
    panel->alphaShade = panel->systemBackdrop && departing;
    if (panel->alphaShade) {
        if (!paintAcrylicContent(dc, client, [&](HDC dst, HBRUSH matte) {
                snapshotPage(dst, client, matte);
            }, 255, nullptr, true))
            return false;
    } else if (departing)
        snapshotPage(dc, client);
    else
        paintBackdrop(dc, panel->window, client);
    BLENDFUNCTION blend{AC_SRC_OVER, 0, opacity, BYTE(panel->alphaShade ? AC_SRC_ALPHA : 0)};
    panel->shadeSource = {inset, inset};
    if (!UpdateLayeredWindow(w, nullptr, &origin, &size, dc, &panel->shadeSource, 0,
                             &blend, ULW_ALPHA) ||
        !SetWindowPos(w, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE |
                     SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_NOOWNERZORDER))
        return false;
    panel->shadeOpacity = opacity;
    panel->shade.set(opacity / 255.);
    target(panel->shade, 0, departing ? 64 : 100);
    return panel->shade.duration != 0;
}
static void fadeDepartingPage() {
    if (!panel->motion || panel->closing || panel->browsing || panel->contentFrames ||
        panel->reveal.duration || panel->departingPage || !IsWindowVisible(panel->window))
        return;
    BYTE opacity = panel->shade.duration ? 255 - panel->shadeOpacity : 255;
    if (opacity && !startContentShade(true, opacity))
        hideContentShade();
}
// The native controls keep their final layout and focus while the shell moves.
// Paint one unobstructed surface until the display has shown its resting bounds.
static bool coverPanelContent(const RECT& from, const RECT& to) {
    if (!panel->contentCover) {
        panel->contentCover = CreateWindowExW(
            0, L"STATIC", L"", WS_CHILD | WS_CLIPSIBLINGS | SS_OWNERDRAW,
            0, 0, 0, 0, panel->window, nullptr, moduleInstance(), nullptr);
    }
    const int width = std::max(from.right - from.left, to.right - to.left);
    const int height = std::max(from.bottom - from.top, to.bottom - to.top);
    if (!panel->contentCover || !SetWindowPos(panel->contentCover, HWND_TOP, 0, 0,
            width, height, SWP_NOACTIVATE | SWP_SHOWWINDOW))
        return false;
    panel->contentFrames = 2;
    if (IsWindowVisible(panel->window))
        RedrawWindow(panel->contentCover, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
    return true;
}
static void restoreNativeMorphFrame() {
    auto& surface = panel->morphSurface;
    if (surface && surface->nativeClipped &&
        SetWindowRgn(panel->window, surface->savedRegion, TRUE)) {
        surface->savedRegion = nullptr;  // Ownership passed to the window.
        surface->nativeClipped = false;
        if (IsWindowVisible(panel->window))
            RedrawWindow(panel->window, nullptr, nullptr,
                         RDW_INVALIDATE | RDW_FRAME | RDW_ALLCHILDREN | RDW_UPDATENOW);
    }
}
static void releaseMorphSurface() {
    restoreNativeMorphFrame();
    auto& surface = panel->morphSurface;
    if (surface && (!surface->nativeClipped || !IsWindow(panel->window)))
        surface.reset();
}
static void showPanelContent(bool fade = false) {
    if (!fade)
        hideContentShade();
    restoreNativeMorphFrame();
    if (panel->contentFrames) {
        if (IsWindowVisible(panel->window) && !panel->closing)
            layoutPanelChildren(panel->rest.right - panel->rest.left, panel->rest.bottom - panel->rest.top);
        if (fade && !startContentShade(false))
            hideContentShade();
        panel->contentFrames = 0;
        ShowWindow(panel->contentCover, SW_HIDE);
        if (IsWindowVisible(panel->window))
            RedrawWindow(panel->window, nullptr, nullptr,
                         RDW_INVALIDATE | RDW_FRAME | RDW_ALLCHILDREN | RDW_UPDATENOW);
    }
    releaseMorphSurface();
}
// Only the antialiased outer corners may transmit pixels from the desktop.
// The border and the opaque client are pixels of the same premultiplied bitmap.
static void paintMorphFrame(PanelMorphSurface& surface, RECT rect) {
    const int left = rect.left - surface.canvas.left, top = rect.top - surface.canvas.top;
    const int w = rect.right - rect.left, h = rect.bottom - rect.top;
    auto opaque = [](COLORREF color) -> DWORD {
        return 0xff000000u | (DWORD(GetRValue(color)) << 16) |
               (DWORD(GetGValue(color)) << 8) | GetBValue(color);
    };
    if (surface.dirty) {
        UINT thickness{};
        surface.border = SUCCEEDED(DwmGetWindowAttribute(panel->window,
            DWMWA_VISIBLE_FRAME_BORDER_THICKNESS, &thickness, sizeof(thickness))) ? int(thickness) : px(1);
        COLORREF color{};
        if (FAILED(DwmGetWindowAttribute(panel->window, DWMWA_BORDER_COLOR, &color, sizeof(color))))
            color = DWMWA_COLOR_DEFAULT;
        if (color == DWMWA_COLOR_NONE)
            surface.border = 0;
        surface.borderColor = color <= 0xffffff ? color : panel->rim;
    }
    const DWORD body = opaque(panel->surface), rim = opaque(surface.borderColor);
    const int stroke = std::min({surface.border, w / 2, h / 2});
    const int radius = std::min({px(panel->shownStyle == FolderStyle::Oled ||
                                    panel->shownStyle == FolderStyle::Paper ? 4 : 8), w / 2, h / 2});
    const int header = panel->finish == TileFinish::Plain ? 0 : std::min(h, px(41));
    if (header) {
        POINT old{};
        SetViewportOrgEx(surface.dc, left, top, &old);
        paintBackdrop(surface.dc, panel->window, {0, 0, w, header}, w);
        SetViewportOrgEx(surface.dc, old.x, old.y, nullptr);
        GdiFlush();
    }
    // Both endpoints share a stationary canvas. Vacated strips are cleared in
    // the same upload that paints the new edges, including when reversing.
    auto* firstRow = surface.pixels + size_t(top) * surface.stride;
    std::fill(surface.pixels, firstRow, 0u);
    std::fill(firstRow + size_t(h) * surface.stride,
              surface.pixels + size_t(surface.height) * surface.stride, 0u);
    for (int y = 0; y < h; ++y) {
        auto* scan = firstRow + size_t(y) * surface.stride;
        auto* row = scan + left;
        std::fill(scan, row, 0u);
        std::fill(row + w, scan + surface.stride, 0u);
        if (y < stroke || y >= h - stroke) {
            std::fill_n(row, w, rim);
        } else {
            std::fill_n(row, stroke, rim);
            if (y < header) {
                for (int x = stroke; x < w - stroke; ++x)
                    row[x] |= 0xff000000u;
            } else {
                std::fill(row + stroke, row + w - stroke, body);
            }
            std::fill_n(row + w - stroke, stroke, rim);
        }
    }
    for (int y = 0; y < radius; ++y) {
        auto* upper = firstRow + size_t(y) * surface.stride + left;
        auto* bottom = firstRow + size_t(h - 1 - y) * surface.stride + left;
        for (int x = 0; x < radius; ++x) {
            const double coverage = radius + .5 - std::hypot(radius - x - .5, radius - y - .5);
            const double outer = std::clamp(coverage, 0., 1.);
            const double inner = std::clamp(coverage - stroke, 0., 1.);
            if (inner == 1.)
                continue;
            auto corner = [&](DWORD& pixel) {
                auto channel = [&](int shift) {
                    return DWORD(std::lround(((pixel >> shift) & 255) * inner +
                                             ((rim >> shift) & 255) * (outer - inner))) << shift;
                };
                pixel = (DWORD(std::lround(255 * outer)) << 24) |
                        channel(16) | channel(8) | channel(0);
            };
            corner(upper[x]);
            corner(upper[w - 1 - x]);
            corner(bottom[x]);
            corner(bottom[w - 1 - x]);
        }
    }
}
static bool presentMorphFrame(PanelMorphSurface& surface, RECT rect) {
    if (!surface.dirty && EqualRect(&rect, &surface.presented))
        return true;
    if (IsRectEmpty(&rect) || rect.left < surface.canvas.left || rect.top < surface.canvas.top ||
        rect.right > surface.canvas.right || rect.bottom > surface.canvas.bottom)
        return false;
    paintMorphFrame(surface, rect);
    SIZE size{surface.stride, surface.height};
    POINT origin{surface.canvas.left, surface.canvas.top}, zero{};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    if (!UpdateLayeredWindow(surface.window, nullptr, &origin, &size, surface.dc,
                             &zero, 0, &blend, ULW_ALPHA))
        return false;
    surface.presented = rect;
    surface.dirty = false;
    return true;
}
static LRESULT CALLBACK morphWindowInput(HWND w, UINT msg, WPARAM wp, LPARAM lp,
                                        UINT_PTR, DWORD_PTR data) {
    if (msg == WM_NCHITTEST) {
        auto& surface = *reinterpret_cast<PanelMorphSurface*>(data);
        POINT point{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
        if (!PtInRect(&surface.presented, point))
            return HTTRANSPARENT;
        const auto offset = size_t(point.y - surface.canvas.top) * surface.stride +
                            (point.x - surface.canvas.left);
        return surface.pixels[offset] >> 24 ? HTCLIENT : HTTRANSPARENT;
    }
    if (msg == WM_MOUSEACTIVATE) return MA_NOACTIVATEANDEAT;
    return DefSubclassProc(w, msg, wp, lp);
}
static bool beginMorphSurface(const RECT& from, const RECT& to) {
    auto surface = std::make_unique<PanelMorphSurface>();
    if (!UnionRect(&surface->canvas, &from, &to))
        return false;
    surface->stride = surface->canvas.right - surface->canvas.left;
    surface->height = surface->canvas.bottom - surface->canvas.top;
    surface->dc = CreateCompatibleDC(nullptr);
    if (!surface->dc)
        return false;
    BITMAPINFO info{};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), surface->stride, -surface->height, 1, 32, BI_RGB};
    surface->bitmap = CreateDIBSection(surface->dc, &info, DIB_RGB_COLORS,
                                       reinterpret_cast<void**>(&surface->pixels), nullptr, 0);
    if (!surface->bitmap)
        return false;
    surface->stock = SelectObject(surface->dc, surface->bitmap);
    if (!surface->stock || surface->stock == HGDI_ERROR)
        return false;
    surface->window = CreateWindowExW(WS_EX_LAYERED | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW |
                                      WS_EX_TOPMOST, L"STATIC", L"", WS_POPUP, 0, 0, 0, 0,
                                      panel->window, nullptr, moduleInstance(), nullptr);
    if (!surface->window || !SetWindowSubclass(surface->window, morphWindowInput, 1,
                                               reinterpret_cast<DWORD_PTR>(surface.get())))
        return false;
    DWORD corners = DWMWCP_DONOTROUND;
    COLORREF noBorder = DWMWA_COLOR_NONE;
    DwmSetWindowAttribute(surface->window, DWMWA_WINDOW_CORNER_PREFERENCE, &corners, sizeof(corners));
    DwmSetWindowAttribute(surface->window, DWMWA_BORDER_COLOR, &noBorder, sizeof(noBorder));
    if (!presentMorphFrame(*surface, from) ||
        !SetWindowPos(surface->window, panel->departingPage ? panel->contentShade : HWND_TOPMOST,
                      0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW |
                                   SWP_NOOWNERZORDER))
        return false;
    // Keep focus and the live edit control. The underlying HWND takes its final
    // layout once, while its native frame is excluded from composition.
    if (!panel->morphSurface || !panel->morphSurface->nativeClipped) {
        surface->savedRegion = CreateRectRgn(0, 0, 0, 0);
        if (!surface->savedRegion)
            return false;
        if (GetWindowRgn(panel->window, surface->savedRegion) == ERROR)
            DeleteObject(std::exchange(surface->savedRegion, nullptr));
        HRGN empty = CreateRectRgn(0, 0, 0, 0);
        if (!empty || !SetWindowRgn(panel->window, empty, TRUE)) {
            if (empty) DeleteObject(empty);
            return false;
        }
    } else {
        surface->savedRegion = std::exchange(panel->morphSurface->savedRegion, nullptr);
    }
    surface->nativeClipped = true;
    panel->morphSurface = std::move(surface);
    return true;
}

static void panelPosition(double now, bool layout = false) {
    RECT r = panel->rest;
    if (IsRectEmpty(&r))
        return;
    OffsetRect(&r, 0, panelRevealShift(now));
    bool uploadFailed = false;
    RECT visible = r;
    if (panel->morph.active(now)) {
        const double t = panel->morph.value(now);
        auto edge = [t](LONG from, LONG to) { return std::lround(from + (to - from) * t); };
        const auto& from = panel->morphFrom;
        visible = {edge(from.left, r.left), edge(from.top, r.top),
                   edge(from.right, r.right), edge(from.bottom, r.bottom)};
    }
    if (auto& surface = panel->morphSurface) {
        if (!presentMorphFrame(*surface, visible)) {
            uploadFailed = true;
            panel->morph.set(1);
            hideContentShade();
        } else if (panel->morph.duration && !layout) {
            return;
        }
    } else {
        // Acrylic belongs to the HWND. Keep it visible during Add / Back
        // and resize only the covered frame until the content is ready.
        r = visible;
    }
    const int w = r.right - r.left, h = r.bottom - r.top;
    const bool resized = panel->windowSize.cx != w || panel->windowSize.cy != h;
    SetWindowPos(panel->window, nullptr, r.left, r.top, w, h,
                 SWP_NOZORDER | SWP_NOACTIVATE |
                 (resized && layout ? SWP_NOCOPYBITS : 0));
    panel->windowSize = {w, h};
    if (resized && panel->contentFrames)
        SetWindowPos(panel->contentCover, HWND_TOP, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOACTIVATE);
    if (layout || (resized && !panel->contentFrames))
        layoutPanelChildren(panel->rest.right - panel->rest.left,
                            panel->rest.bottom - panel->rest.top);
    if (resized && !layout)
        RedrawWindow(panel->contentFrames ? panel->contentCover : panel->window, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_UPDATENOW);
    if (panel->reveal.duration || layout || !panel->morph.duration) {
        const BYTE alpha = static_cast<BYTE>(std::lround(
            255 * std::clamp(panel->reveal.value(now), 0.0, 1.0)));
        if (panel->systemBackdrop) {
            // DWM owns the glass. Only fade the premultiplied contents. The
            // pager drives its own opacity during the Add / Back transition.
            if (!panel->shade.duration && !panel->departingPage)
                setForegroundOpacity(alpha);
        } else if (panel->layered) {
            SetLayeredWindowAttributes(panel->window, 0, alpha, LWA_ALPHA);
        }
    }
    if (uploadFailed)
        releaseMorphSurface();
    else if (!panel->morph.duration)
        restoreNativeMorphFrame();
}
static void sizePanel(RECT dest, bool modeChanged, bool newPager) {
    RECT from{};
    const bool switching = modeChanged && !panel->closing && !panel->browsing &&
        IsWindowVisible(panel->window) && GetWindowRect(panel->window, &from);
    if (switching && panel->morphSurface)
        from = panel->morphSurface->presented;
    const bool above = dest.bottom <= panel->anchor.top;
    if (switching) {
        // Add or Back can interrupt the entrance between two monitor refreshes.
        // Retain the taskbar-facing edge of the frame actually on screen.
        const LONG shift = above ? from.bottom - dest.bottom : dest.top - from.top;
        panel->heldRevealShift = std::clamp<LONG>(shift, 0, px(kPanelSlideDip));
    }
    OffsetRect(&dest, 0, above ? panel->heldRevealShift : -panel->heldRevealShift);
    const bool sameTarget = EqualRect(&dest, &panel->rest);
    if (sameTarget && !modeChanged && (panel->choosing || panel->morph.duration)) {
        // The chooser reserves its footer even for a single page. Only newly
        // created pager controls need positioning as the results change.
        if (!panel->choosing || newPager)
            layoutPanelChildren(dest.right - dest.left, dest.bottom - dest.top);
        return;
    }
    const auto now = motionTime();
    panel->rest = dest;
    panel->morph.set(1);
    if (switching && panel->motion) {
        const auto distance = std::max({
            std::abs(dest.left - from.left), std::abs(dest.top - from.top),
            std::abs(dest.right - from.right), std::abs(dest.bottom - from.bottom)});
        if (coverPanelContent(from, dest)) {
            // A deliberate page change takes over a still-fading entrance at
            // the edge that was actually on screen.
            panel->reveal.set(1);
            if (distance && ((panel->systemBackdrop && !panel->morphSurface) ||
                             beginMorphSurface(from, dest))) {
                panel->morphFrom = from;
                panel->morph.set(0);
                const double distanceDip = distance * 96. / panel->dpi;
                const auto ms = static_cast<unsigned>(std::lround(
                    std::min(90. + .30 * distanceDip, double(kPanelRevealMs))));
                target(panel->morph, 1, ms, now);
                if (panel->departingPage && panel->morph.duration)
                    panel->morph.since = std::max(now, panel->shade.since + panel->shade.duration);
            } else {
                if (distance)
                    hideContentShade();
                wakeMotion();
            }
            if (!panel->departingPage)
                hideContentShade();
        } else {
            hideContentShade();
        }
    }
    panelPosition(now, true);
    if (!panel->frame)
        showPanelContent();
}
static void revealPanel(bool firstPaintReady = false) {
    panel->closing = false;
    syncOpenPlate();
    if (!panel->motion) {
        panel->reveal.set(1);
        panelPosition(motionTime());
        showPanelContent();
        return;
    }
    layered(true);
    target(panel->reveal, 1, kPanelRevealMs);
    // The click frame already contains the themed panel and its icons. Submit
    // the first visible sample now, at the current display's cadence.
    if (firstPaintReady && panel->reveal.duration)
        panel->reveal.since -= panel->frameInterval;
    panelPosition(motionTime());
    if (!panel->frame)
        showPanelContent();
}
static void dismissPanel() {
    if (!panel->window || panel->closing)
        return;
    if (panel->morphSurface || panel->morph.duration) {
        panel->morph.set(1);
        panelPosition(motionTime());
        releaseMorphSurface();
    }
    hideContentShade();
    if (!panel->motion || panel->browsing ||
        panel->reveal.value(motionTime()) < .028) {
        closePanel();
        return;
    }
    panel->closing = true;
    syncOpenPlate();
    layered(true);
    target(panel->reveal, 0, 110);
    if (!panel->frame)
        closePanel();
}
static void gridEntrance(int dir) {
    panel->arrival.set(panel->motion && !panel->contentFrames ? 1 : 0);
    panel->slide = dir;
    target(panel->arrival, 0, 175);
}
static void releasePreviousPage() {
    if (!panel->previousPage)
        return;
    SelectObject(panel->previousPage, panel->previousStock);
    DeleteObject(panel->previousBitmap);
    DeleteDC(panel->previousPage);
    panel->previousPage = nullptr;
    panel->previousBitmap = nullptr;
    panel->previousStock = nullptr;
}
static void tickPanel() {
    auto now = panel->frameSample = motionTime();
    const bool revealing = panel->reveal.active(now);
    bool active = revealing;
    if (panel->shade.duration) {
        if (panel->shade.active(now)) {
            const double t = std::clamp((now - panel->shade.since) / panel->shade.duration, 0., 1.);
            const BYTE opacity = static_cast<BYTE>(std::lround(255 * panel->shade.start *
                                                              (1 - t * t * (3 - 2 * t))));
            if (!panel->shadeDC) {
                panel->shadeOpacity = opacity;
                setForegroundOpacity(255 - opacity);
            } else if (opacity != panel->shadeOpacity) {
                // The bitmap is immutable. Only the uniform blend factor changes.
                BLENDFUNCTION blend{AC_SRC_OVER, 0, opacity, BYTE(panel->alphaShade ? AC_SRC_ALPHA : 0)};
                RECT dirty{0, 0, 1, 1};
                UPDATELAYEREDWINDOWINFO update{sizeof(update), nullptr, nullptr, nullptr,
                    panel->shadeDC, &panel->shadeSource, 0, &blend, ULW_ALPHA, &dirty};
                if (UpdateLayeredWindowIndirect(panel->contentShade, &update))
                    panel->shadeOpacity = opacity;
                else
                    hideContentShade();
            }
            active = true;
        } else {
            hideContentShade();
        }
    }
    const bool resizing = panel->morph.damage(now, active);
    if (panel->reveal.duration || resizing)
        panelPosition(now);
    if (panel->reveal.duration && !revealing) {
        if (panel->closing) {
            closePanel();
            return;
        }
        // Keep the composited surface for the next reveal. Tile-only
        // animation frames do not reposition or reblend the window.
        panel->reveal.set(1);
    }
    if (panel->contentFrames && !panel->closing && !panel->departingPage &&
        !panel->reveal.duration && !panel->morph.duration) {
        if (panel->contentFrames == 1 || !panel->motion) {
            showPanelContent(panel->motion);
            active |= panel->shade.duration != 0;
        } else {
            --panel->contentFrames;
            active = true;
        }
    }
    bool full = panel->arrival.damage(now, active);
    if (!panel->arrival.active(now))
        releasePreviousPage();
    for (size_t i = 0; i < panel->tiles.size(); ++i) {
        auto& t = panel->tiles[i];
        bool dx = t.dx.damage(now, active), dy = t.dy.damage(now, active);
        bool hover = t.hover.damage(now, active),
             press = t.press.damage(now, active);
        if (dx || dy || hover || press) {
            AppRects r;
            if (!appRects(firstItem() + (int)i, r))
                continue;
            RECT old = r.cell;
            OffsetRect(&old, t.lastOffset.x, t.lastOffset.y);
            t.lastOffset = {(LONG)std::lround(t.dx.value(now)),
                            (LONG)std::lround(t.dy.value(now))};
            OffsetRect(&r.cell, t.lastOffset.x, t.lastOffset.y);
            bool moved = !EqualRect(&old, &r.cell);
            if (!full && (moved || hover || press)) {
                if (moved)
                    InvalidateRect(panel->list, &old, FALSE);
                InvalidateRect(panel->list, &r.cell, FALSE);
            }
        }
    }
    if (full && panel->list)
        InvalidateRect(panel->list, nullptr, FALSE);
    for (auto& pair : panel->controls) {
        if (pair.second.active(now) || pair.second.duration) {
            InvalidateRect(pair.first, nullptr, FALSE);
            if (!pair.second.active(now))
                pair.second.set(pair.second.end);
            else
                active = true;
        }
    }
    if (!active || !schedulePanelFrame()) {
        if (panel->closing) {
            closePanel();
            return;
        }
        if (panel->morph.duration || panel->reveal.duration) {
            panel->morph.set(1);
            panel->reveal.set(1);
            panelPosition(now);
        }
        showPanelContent();
        stopPanelFrames();
    }
}
static int appImage(int);
static void changePage(int, bool = false);
static void startDragImage(POINT screen);
static void moveDragImage(POINT screen) {
    if (!panel->dragImage)
        return;
    auto& icon = *panel->dragImage;
    POINT next{screen.x - panel->dragGrip.x, screen.y - panel->dragGrip.y};
    if (next.x == icon.position.x && next.y == icon.position.y)
        return;
    SetWindowPos(icon.window, nullptr, next.x, next.y, 0, 0,
                 SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    icon.position = next;
    const double now = motionTime(), dt = now - icon.sampledAt;
    if (dt >= 2) {
        double blend = 1 - std::exp(-dt / 28);
        icon.vx += blend * ((next.x - icon.samplePosition.x) / dt - icon.vx);
        icon.vy += blend * ((next.y - icon.samplePosition.y) / dt - icon.vy);
        icon.samplePosition = next;
        icon.sampledAt = now;
    }
}
static void finishDrag(bool returnToSlot = false) {
    dragExportHint(FileSurface::None);
    cancelSelectionHold();
    panel->selectedOnHold = false;
    const int previous = panel->pressed;
    AppRects original{};
    const bool returning = returnToSlot && panel->motion && panel->dragImage &&
                           appRects(previous, original);
    POINT imageOrigin = returning ? panel->dragImage->position : POINT{};
    if (returning)
        ScreenToClient(panel->list, &imageOrigin);
    if (!panel->hoverFolder.empty() && panel->list)
        KillTimer(panel->list, kPeerTimer);
    panel->hoverFolder.clear();
    if (panel->list && panel->autoScroll)
        KillTimer(panel->list, kDragPageTimer);
    panel->autoScroll = false;
    panel->edgeDir = 0;
    panel->contextItem = -1;
    panel->dragImage.reset();
    if (onPage(panel->pressed) &&
        panel->pressed - firstItem() < (int)panel->tiles.size())
        target(panel->tiles[panel->pressed - firstItem()].press, 0, 105);
    bool moved = panel->dragging;
    if (moved)
        InvalidateRect(panel->list, nullptr, FALSE);
    panel->dragIndices.clear();
    panel->dragApps.clear();
    panel->toggleOnRelease = false;
    panel->ctrlPressed = false;
    panel->pressed = -1;
    panel->dragging = false;
    if (panel->swapPreview) redrawTile(panel->dropTarget);
    panel->swapPreview = false;
    panel->dropTarget = -1;
    if (moved)
        arrangeDrag(-1);
    if (returning) {
        auto& tile = panel->tiles[previous - firstItem()];
        auto now = motionTime();
        tile.dx.from(imageOrigin.x - original.icon.left, 0, 0, now);
        tile.dy.from(imageOrigin.y - original.icon.top, 0, 0, now);
        if (tile.dx.duration || tile.dy.duration) {
            wakeMotion();
            if (!panel->frame) {
                tile.dx.set(0);
                tile.dy.set(0);
            }
        }
        tile.lastOffset = {(LONG)std::lround(tile.dx.value(now)),
                           (LONG)std::lround(tile.dy.value(now))};
        OffsetRect(&original.cell, tile.lastOffset.x, tile.lastOffset.y);
        InvalidateRect(panel->list, &original.cell, FALSE);
    }
    if (panel->list)
        redrawTile(previous);
    if (!panel->transfer && panel->list && GetCapture() == panel->list)
        ReleaseCapture();
    if (panel->runningDirty && previous >= 0)
        scheduleWindowScan();
}
static int edgeDirection(POINT pt) {
    RECT r{};
    GetClientRect(panel->list, &r);
    if (!isIn(r, pt))
        return 0;
    if (panel->page > 0 && pt.x < px(14))
        return -1;
    if (panel->page + 1 < pageCount() && pt.x >= r.right - px(14))
        return 1;
    return 0;
}
static void updateDragEdge(POINT p) {
    int edge = edgeDirection(p);
    if (edge == panel->edgeDir)
        return;
    if (panel->autoScroll)
        KillTimer(panel->list, kDragPageTimer);
    panel->edgeDir = edge;
    panel->autoScroll =
        edge && SetTimer(panel->list, kDragPageTimer, 420, nullptr) != 0;
}
static bool inFolderPanel(POINT screen) {
    RECT bounds{};
    return GetWindowRect(panel->window, &bounds) && isIn(bounds, screen);
}
static void dragAt(POINT p, bool shiftDown = (GetKeyState(VK_SHIFT) & 0x8000) != 0) {
    if (panel->pressed < 0 || panel->choosing)
        return;
    POINT screen = p;
    ClientToScreen(panel->list, &screen);
    if (!panel->dragging && pastDragThreshold(panel->start, p, panel->dpi)) {
        cancelSelectionHold();
        // Plain drag outside the selected set starts a fresh gesture.
        if (!panel->selection.contains(panel->apps[panel->pressed].target)) {
            if (panel->ctrlPressed)
                toggleSelection(panel->pressed);
            else
                clearPanelSelection();
        }
        collectDragApps(panel->pressed);
        panel->dragging = true;
        panel->dropTarget = panel->pressed;
        if (panel->dragIndices.size() > 1)
            InvalidateRect(panel->list, nullptr, FALSE);
        startDragImage(screen);
        redrawTile(panel->pressed);
    }
    if (!panel->dragging)
        return;
    panel->dragPoint = p;
    updateDragEdge(p);
    int dest = reorderSlot(p);
    const bool swap = shiftDown && panel->dragApps.size() == 1 && dest >= 0;
    if (dest != panel->dropTarget || panel->swapPreview != swap) {
        redrawTile(panel->dropTarget);
        panel->swapPreview = swap;
        panel->dropTarget = dest;
        highlight(dest);
        redrawTile(dest);
        arrangeDrag(dest);
    }
    if (dest < 0 && !inFolderPanel(screen) && !isIn(panel->bar, screen))
        updateExportHint(screen);
    else
        dragExportHint(FileSurface::None);
    moveDragImage(screen);
    trackPeer(screen);
}
static void advanceDragPage(POINT screen) {
    KillTimer(panel->list, kDragPageTimer);
    panel->autoScroll = false;
    int direction = std::exchange(panel->edgeDir, 0);
    if (!direction || (!panel->dragging && !panel->incoming.token))
        return;
    POINT pt = screen;
    ScreenToClient(panel->list, &pt);
    if (edgeDirection(pt) != direction)
        return;
    changePage(panel->page + direction, true);
    if (panel->incoming.token)
        positionIncoming(screen);
    else
        dragAt(pt);
}
static void refreshPanel();
static void requestTaskbarChoices();
static void collectTaskbarChoices();
struct TilePose {
    wstring key;
    double x, y, vx, vy;
};
using TilePoses = std::vector<TilePose>;
static TilePoses visiblePoses() {
    TilePoses poses;
    if (!panel->motion || !panel->list)
        return poses;
    auto now = motionTime();
    POINT origin{};
    ClientToScreen(panel->list, &origin);
    poses.reserve(panel->tiles.size());
    for (int i = 0; i < (int)panel->tiles.size(); ++i) {
        int n = firstItem() + i;
        AppRects r;
        if (!appRects(n, r))
            continue;
        auto& t = panel->tiles[i];
        poses.push_back({panel->apps[n].target,
                         origin.x + r.cell.left + t.dx.value(now),
                         origin.y + r.cell.top + t.dy.value(now),
                         t.dx.velocity(now), t.dy.velocity(now)});
    }
    return poses;
}
static void settleTiles(const TilePoses& poses, bool swapPair = false) {
    if (poses.empty())
        return;
    POINT origin{};
    ClientToScreen(panel->list, &origin);
    auto now = motionTime();
    for (int i = 0; i < (int)panel->tiles.size(); ++i) {
        int n = firstItem() + i;
        AppRects r;
        if (!appRects(n, r))
            continue;
        auto p = std::find_if(poses.begin(), poses.end(), [&](const auto& v) {
            return v.key == panel->apps[n].target;
        });
        if (p == poses.end())
            continue;
        auto& t = panel->tiles[i];
        double x = p->x - origin.x - r.cell.left,
               y = p->y - origin.y - r.cell.top;
        // Keep long jumps local to the destination, especially during row
        // wraps. Never sweep a moving label through intervening cells.
        const bool longJump = swapPair && (std::abs(x) > panel->cellWidth * 1.05 ||
                         std::abs(y) > panel->cellHeight * 1.05);
        if (longJump) {
            const double scale = px(10) / std::max(std::abs(x), std::abs(y));
            x *= scale;
            y *= scale;
        }
        t.dx.from(x, longJump ? 0 : p->vx, 0, now);
        t.dy.from(y, longJump ? 0 : p->vy, 0, now);
        t.lastOffset = {(LONG)std::lround(x), (LONG)std::lround(y)};
        if (t.dx.duration || t.dy.duration) {
            wakeMotion();
            if (!panel->frame) {
                t.dx.set(0);
                t.dy.set(0);
                t.lastOffset = {};
            }
        }
    }
}
// Slot changes keep the native list, icon cache, window bounds and accessible
// item positions.
static void updatePageRange(int first, int last) {
    int begin = std::max(firstItem(), first),
        end = std::min(firstItem() + pageItems(), last + 1);
    for (int n = begin; n < end; ++n) {
        auto local = n - firstItem();
        ListView_SetItemText(panel->list, local, 0,
                             const_cast<PWSTR>(panel->apps[n].name.c_str()));
        panel->tiles[local] = {};
        redrawTile(n);
    }
}
static void populatePage();
static void moveApp(int from, int to, bool swapPair = false) {
    if (panel->rendered != revision || !validIndex(from, panel->apps.size()) ||
        !validIndex(to, panel->apps.size())) {
        finishDrag();
        return;
    }
    if (from == to) {
        finishDrag(true);
        return;
    }
    if (panel->dragApps.empty())
        collectDragApps(from);
    swapPair = swapPair && panel->dragApps.size() == 1;
    if (panel->dragApps.size() > 1 || (panel->filtering && !swapPair)) {
        auto poses = visiblePoses();
        const int slot = groupInsertion(panel->dragIndices, from, to);
        std::vector<App> order;
        order.reserve(panel->apps.size());
        for (int n = 0; n < (int)panel->apps.size(); ++n)
            if (!std::binary_search(panel->dragIndices.begin(),
                                    panel->dragIndices.end(), n))
                order.push_back(panel->apps[n]);
        order.insert(order.begin() + slot, panel->dragApps.begin(),
                     panel->dragApps.end());
        if (order == panel->apps) {
            finishDrag(true);
            return;
        }
        const auto id = panel->folder;
        const auto lead = panel->apps[from].target;
        if (panel->dragImage && panel->motion && onPage(to)) {
            AppRects rect;
            appRects(to, rect);
            std::erase_if(
                poses, [&](const TilePose& pose) { return pose.key == lead; });
            poses.push_back({lead,
                             double(panel->dragImage->position.x -
                                    (rect.icon.left - rect.cell.left)),
                             double(panel->dragImage->position.y -
                                    (rect.icon.top - rect.cell.top)),
                             0, 0});
        }
        std::set<wstring, IgnoreCase> visible;
        if (panel->filtering)
            for (const auto& item : panel->apps)
                visible.insert(item.target);
        finishDrag();
        if (!editMove([&](Model& m) {
                auto& members = lookup(m, id)->apps;
                if (visible.empty())
                    members = order;
                else {
                    auto next = order.begin();
                    for (auto& a : members)
                        if (visible.contains(a.target))
                            a = *next++;
                }
            }) ||
            !panel->window)
            return;
        panel->apps = std::move(order);
        panel->rendered = revision;
        ++panel->viewSerial;
        int leadIndex =
            int(std::find_if(panel->apps.begin(), panel->apps.end(),
                             [&](const App& a) { return a.target == lead; }) -
                panel->apps.begin());
        if (!onPage(leadIndex)) {
            panel->page = leadIndex / panel->capacity;
            populatePage();
        } else
            updatePageRange(firstItem(), firstItem() + pageItems() - 1);
        settleTiles(poses);
        ListView_SetItemState(panel->list, leadIndex - firstItem(),
                              LVIS_SELECTED | LVIS_FOCUSED,
                              LVIS_SELECTED | LVIS_FOCUSED);
        return;
    }
    auto a = panel->apps[from], b = panel->apps[to];
    wstring id = panel->folder;
    auto poses = visiblePoses();
    if (panel->dragImage && panel->motion && onPage(to)) {
        POINT pointer = panel->dragPoint;
        ClientToScreen(panel->list, &pointer);
        std::erase_if(poses, [&](const auto& v) { return v.key == a.target; });
        AppRects dest;
        appRects(to, dest);
        poses.push_back({a.target,
                         double(pointer.x - panel->dragGrip.x -
                                (dest.icon.left - dest.cell.left)),
                         double(pointer.y - panel->dragGrip.y -
                                (dest.icon.top - dest.cell.top)),
                         0, 0});
    }
    finishDrag();
    // A filtered view has different indices. Apply exactly the same operation
    // to the stored apps and the view, matching the actual shortcut targets.
    auto apply = [swapPair](auto first, auto last) {
        if (swapPair)
            std::iter_swap(first, last);
        else if (first < last)
            std::rotate(first, first + 1, last + 1);
        else
            std::rotate(last, first, first + 1);
    };
    bool changed = false;
    if (!editMove([&](Model& m) {
            auto folder = lookup(m, id);
            if (!folder) return;
            auto& members = folder->apps;
            auto src = std::ranges::find(members, a.target, &App::target);
            auto dst = std::ranges::find(members, b.target, &App::target);
            if (src == members.end() || dst == members.end() || src == dst) return;
            apply(src, dst);
            changed = true;
        }) || !panel->window || panel->folder != id)
        return;
    if (!changed) {
        refreshPanel();
        return;
    }
    apply(panel->apps.begin() + from, panel->apps.begin() + to);
    panel->rendered = revision;
    ++panel->viewSerial;
    if (panel->page != to / panel->capacity) {
        panel->page = to / panel->capacity;
        populatePage();
    } else
        updatePageRange(std::min(from, to), std::max(from, to));
    settleTiles(poses, swapPair);
    ListView_SetItemState(panel->list, to - firstItem(),
                          LVIS_SELECTED | LVIS_FOCUSED,
                          LVIS_SELECTED | LVIS_FOCUSED);
}
static void drawGrid(HDC, HBRUSH = nullptr);
static void paintGrid(HWND);
static bool pageWheel(UINT, WPARAM);
static bool isPanelCommandButton(HWND h) {
    return h && panel &&
        (h == panel->add || h == panel->more || h == panel->back ||
         h == panel->lens || h == panel->prev || h == panel->next);
}
static void paintCommandButton(HWND h, UINT msg, WPARAM wp);
static LRESULT CALLBACK
panelChild(HWND h, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR sub, DWORD_PTR) {
    try {
        if (msg == WM_NCDESTROY) {
            RemoveWindowSubclass(h, panelChild, sub);
            return DefSubclassProc(h, msg, wp, lp);
        }
        // BUTTON can erase the entire client before WM_DRAWITEM. That
        // separate fill can reach the compositor during a fade or resize.
        // Own only painting. BUTTON still handles clicks, capture, keyboard,
        // focus, automation and BN_CLICKED notifications.
        if (msg == WM_ERASEBKGND && isPanelCommandButton(h))
            return TRUE;
        if (!panel->window)
            return DefSubclassProc(h, msg, wp, lp);
        if ((msg == WM_PAINT || msg == WM_PRINTCLIENT) && isPanelCommandButton(h)) {
            paintCommandButton(h, msg, wp);
            return 0;
        }
        if ((msg == WM_MOUSEWHEEL || msg == WM_MOUSEHWHEEL) &&
            pageWheel(msg, wp))
            return 0;
        if (panel->closing && ((msg >= WM_MOUSEFIRST && msg <= WM_MOUSELAST) ||
                              msg == WM_KEYDOWN))
            return 0;
        if (h == panel->filter && (msg == WM_PAINT || msg == WM_PRINTCLIENT) &&
            (panel->choosing || panel->filtering) && GetWindowTextLengthW(h) == 0) {
            // Some EDIT versions omit cue banners from the transition snapshot.
            // Leave all typing, selection, caret and IME handling with EDIT.
            wchar_t cue[256]{};
            const bool snapshot = msg == WM_PRINTCLIENT;
            if (snapshot || !SendMessageW(h, EM_GETCUEBANNER, (WPARAM)cue, ARRAYSIZE(cue))) {
                auto result = DefSubclassProc(h, msg, wp, lp);
                HDC dc = wp ? reinterpret_cast<HDC>(wp) : GetDC(h);
                if (!dc) return result;
                const int saved = SaveDC(dc);
                RECT box{};
                GetClientRect(h, &box);
                if (snapshot) FillRect(dc, &box, panel->searchBrush);
                InflateRect(&box, -px(4), 0);
                SelectObject(dc, panel->normalFont);
                SetBkMode(dc, TRANSPARENT);
                SetTextColor(dc, panel->highContrast ? panel->foreground :
                    blendColor(panel->field, panel->foreground, .68));
                DrawTextW(dc, uiText(panel->choosing ? UiString::SearchHint : UiString::FindInFolder),
                          -1, &box, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
                RestoreDC(dc, saved);
                if (!wp) ReleaseDC(h, dc);
                return result;
            }
        }
        if (h == panel->more && (msg == WM_LBUTTONDOWN || msg == WM_LBUTTONDBLCLK)) {
            const auto closed = std::exchange(panel->menuDismissed, std::nullopt);
            if (panel->optionsOpen) {
                EndMenu();
                return 0;
            }
            if (closed && replayedOpenerDown(static_cast<DWORD>(GetMessageTime()), *closed))
                return 0;
        }
        if (!panel->renaming && !panel->transfer && panel->pressed < 0 &&
            ((msg == WM_SYSKEYDOWN && wp == VK_LEFT && (lp & (1L << 29))) ||
             (msg == WM_KEYDOWN && wp == VK_BROWSER_BACK) ||
             (msg == WM_XBUTTONUP && GET_XBUTTON_WPARAM(wp) == XBUTTON1))) {
            if (navigateBack()) return TRUE;
        }
        if (msg == WM_KEYDOWN && panel->choosing && wp == 'F' &&
            (GetKeyState(VK_CONTROL) & 0x8000)) {
            SetFocus(panel->filter);
            SendMessageW(panel->filter, EM_SETSEL, 0, -1);
            return 0;
        }
        if (h == panel->nameEdit) {
            if (msg == WM_KEYDOWN && (wp == VK_RETURN || wp == VK_ESCAPE)) {
                endRename(wp == VK_RETURN, true);
                return 0;
            }
            if (msg == WM_CHAR &&
                (wp == VK_RETURN || wp == VK_ESCAPE || wp == VK_TAB))
                return 0;
            if (msg == WM_KEYDOWN && wp == VK_TAB) {
                endRename(true, true);
                return 0;
            }
            return DefSubclassProc(h, msg, wp, lp);
        }
        if (!panel->choosing && !panel->renaming && !panel->transfer &&
            panel->pressed < 0 && !panel->incoming.token) {
            if (msg == WM_KEYDOWN && wp == 'F' &&
                (GetKeyState(VK_CONTROL) & 0x8000)) {
                findInFolder();
                return 0;
            }
            if (h != panel->filter && msg == WM_KEYDOWN && wp == 'Z' &&
                (GetKeyState(VK_CONTROL) & 0x8000)) {
                if (undoMove())
                    refreshPanel();
                return 0;
            }
            if (h == panel->list && msg == WM_CHAR && wp == VK_SPACE)
                return 0;
            if (h == panel->list && msg == WM_KEYDOWN && wp == VK_SPACE) {
                int i = selectedApp();
                if (!(lp & (1L << 30)) && validIndex(i, panel->apps.size()))
                    toggleSelection(i);
                return 0;
            }
            if (msg == WM_KEYDOWN && wp == VK_ESCAPE &&
                !panel->selection.empty()) {
                clearPanelSelection();
                return 0;
            }
            if (h == panel->list && msg == WM_CHAR && wp >= 32 && wp != 127 &&
                !(GetKeyState(VK_CONTROL) & 0x8000)) {
                findInFolder();
                if (panel->filtering)
                    SendMessageW(panel->filter, WM_CHAR, wp, lp);
                return 0;
            }
        }
        if (msg == WM_KEYDOWN && wp == VK_F2 && !panel->choosing) {
            beginRename();
            return 0;
        }
        if (msg == WM_KEYDOWN && h == panel->filter) {
            if (wp == VK_RETURN && !pageItems())
                return 0;
            if ((wp == VK_DOWN || wp == VK_RETURN) && pageItems()) {
                if (wp == VK_RETURN)
                    PostMessageW(panel->window, kOpenApp, firstItem(),
                                 panel->viewSerial);
                else {
                    SetFocus(panel->list);
                    ListView_SetItemState(panel->list, 0,
                                          LVIS_SELECTED | LVIS_FOCUSED,
                                          LVIS_SELECTED | LVIS_FOCUSED);
                }
                return 0;
            }
        }
        if (msg == WM_KEYDOWN && wp == VK_ESCAPE) {
            if (panel->transfer) {
                endPeer({});
                return 0;
            }
            if (panel->pressed >= 0)
                finishDrag(true);
            else if (!panel->selection.empty())
                clearPanelSelection();
            else if (navigateBack())
                return 0;
            else
                PostMessageW(panel->window, kClosePanel, 0, 0);
            return 0;
        }
        if (msg == WM_KEYDOWN && wp == VK_TAB) {
            if (HWND next = GetNextDlgTabItem(
                    panel->window, h, (GetKeyState(VK_SHIFT) & 0x8000) != 0))
                SetFocus(next);
            return 0;
        }
        if (msg == WM_KEYDOWN && (wp == VK_PRIOR || wp == VK_NEXT)) {
            changePage(panel->page + (wp == VK_PRIOR ? -1 : 1));
            return 0;
        }
        if (h == panel->filter)
            return DefSubclassProc(h, msg, wp, lp);
        if (h != panel->list) {
            if (msg == WM_MOUSEMOVE && panel->hover != h) {
                panel->hover = h;
                TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, h, 0};
                TrackMouseEvent(&track);
                target(panel->controls[h], 1, 100);
                InvalidateRect(h, nullptr, FALSE);
            } else if (msg == WM_MOUSELEAVE) {
                if (panel->hover == h)
                    panel->hover = nullptr;
                target(panel->controls[h], 0, 125);
                InvalidateRect(h, nullptr, FALSE);
            }
            return DefSubclassProc(h, msg, wp, lp);
        }
        POINT p{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
        if (panel->transfer) {
            if (msg == WM_CAPTURECHANGED || msg == WM_CANCELMODE) {
                endPeer({});
                return 0;
            }
            if (msg == WM_MOUSEMOVE || msg == WM_LBUTTONUP) {
                POINT screen = p;
                ClientToScreen(h, &screen);
                if (GetCapture() != h ||
                    (msg == WM_MOUSEMOVE && !(wp & MK_LBUTTON)))
                    endPeer({});
                else if (msg == WM_LBUTTONUP)
                    endPeer(screen);
                else {
                    moveDragImage(screen);
                    positionIncoming(screen);
                    trackPeer(screen);
                    if (!isIn(panel->bar, screen))
                        updateExportHint(screen);
                    else
                        dragExportHint(FileSurface::None);
                }
                return 0;
            }
        }
        // Update the gap when Shift changes even with the mouse stationary.
        if (panel->dragging && wp == VK_SHIFT &&
            (msg == WM_KEYDOWN || msg == WM_KEYUP)) {
            if (GetCapture() == h && (msg == WM_KEYUP || !(lp & (1L << 30))))
                dragAt(panel->dragPoint, msg == WM_KEYDOWN);
            return 0;
        }
        if (msg == WM_TIMER && wp == kSelectHoldTimer) {
            acceptSelectionHold();
            return 0;
        }
        if (msg == WM_TIMER && wp == kPeerTimer) {
            KillTimer(h, kPeerTimer);
            auto dest = panel->hoverFolder;
            POINT screen{};
            GetCursorPos(&screen);
            if (!dest.empty() && GetCapture() == h && primaryMouseDown() &&
                isIn(panel->bar, screen) && dropFolderAt(screen) == dest)
                enterPeer(dest, screen);
            return 0;
        }
        if (msg == WM_PAINT) {
            paintGrid(h);
            return 0;
        }
        if (msg == WM_PRINTCLIENT && wp) {
            drawGrid((HDC)wp, panel->printMatte);
            return 0;
        }
        if (msg == WM_ERASEBKGND)
            return 1;
        if (msg == WM_MOUSELEAVE) {
            highlight(-1);
            return 0;
        }
        if (msg == WM_LBUTTONDOWN || msg == WM_LBUTTONDBLCLK) {
            panel->pendingClick.reset();
            if (panel->incoming.token)
                return 0;
            finishDrag();
            if (panel->choosing && (wp & MK_CONTROL))
                return 0;
            int n = hitApp(p);
            if (n < 0) {
                clearPanelSelection();
                return 0;
            }
            // Remember Ctrl at press time. The key can be released before the button.
            panel->ctrlPressed = (wp & MK_CONTROL) != 0;
            panel->toggleOnRelease = !panel->choosing &&
                (panel->ctrlPressed || !panel->selection.empty());
            panel->pressed = n;
            panel->start = p;
            highlight(n);
            target(panel->tiles[n - firstItem()].press, 1, 75);
            SetFocus(h);
            ListView_SetItemState(h, n - firstItem(),
                                  LVIS_SELECTED | LVIS_FOCUSED,
                                  LVIS_SELECTED | LVIS_FOCUSED);
            SetCapture(h);
            if (!panel->choosing && !panel->toggleOnRelease &&
                GetCapture() == h) {
                const UINT delay =
                    std::clamp<UINT>(GetDoubleClickTime(), 350, 650);
                if (SetTimer(h, kSelectHoldTimer, delay, nullptr))
                    panel->holdDue = GetTickCount64() + delay;
            }
            return 0;
        }
        if (msg == WM_MOUSEMOVE) {
            if (panel->pressed >= 0 && (!(wp & MK_LBUTTON) || GetCapture() != h))
                finishDrag(true);
            if (panel->pressed >= 0)
                dragAt(p, (wp & MK_SHIFT) != 0);
            else {
                if (panel->hot < 0) {
                    TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, h, 0};
                    TrackMouseEvent(&track);
                }
                highlight(hitApp(p));
            }
            return 0;
        }
        if (msg == WM_LBUTTONUP) {
            if (panel->pressed < 0 || GetCapture() != h) {
                finishDrag(true);
                return 0;
            }
            const int from = panel->pressed;
            const bool moved =
                panel->dragging || pastDragThreshold(panel->start, p, panel->dpi);
            if (moved && !panel->choosing) {
                // A fast release can skip the last mouse move. Resolve it through
                // the same path as the preview, including selection and modifiers.
                dragAt(p, (wp & MK_SHIFT) != 0);
                if (panel->pressed != from || !panel->dragging || GetCapture() != h)
                    return 0;
                const int to = panel->dropTarget;
                if (validIndex(to, panel->apps.size()))
                    moveApp(from, to, panel->swapPreview);
                else if (ClientToScreen(h, &p) && !inFolderPanel(p))
                    moveAppOutside(from, p);
                else
                    finishDrag(true);
            } else {
                if (!moved && !(wp & MK_CONTROL))
                    acceptSelectionHold();
                const bool held = panel->selectedOnHold,
                           toggle = panel->toggleOnRelease;
                finishDrag();
                if (held || moved || from != hitApp(p))
                    return 0;
                const bool ctrl = (wp & MK_CONTROL) || (GetKeyState(VK_CONTROL) & 0x8000);
                if (!panel->choosing && (toggle || ctrl)) {
                    toggleSelection(from);
                    return 0;
                }
                if (!ctrl)
                    PostMessageW(panel->window, kOpenApp, from,
                                 panel->viewSerial);
            }
            return 0;
        }
        if (msg == WM_RBUTTONDOWN || msg == WM_RBUTTONDBLCLK) {
            finishDrag();
            ++panel->viewSerial;
            if (!panel->choosing && (panel->contextItem = hitApp(p)) >= 0)
                SetCapture(h);
            return 0;
        }
        if (msg == WM_RBUTTONUP) {
            int item = std::exchange(panel->contextItem, -1);
            if (GetCapture() != h || panel->pressed >= 0)
                return 0;
            ReleaseCapture();
            if (item >= 0 && item == hitApp(p) && ClientToScreen(h, &p))
                SendMessageW(panel->window, WM_CONTEXTMENU, (WPARAM)h,
                             MAKELPARAM(p.x, p.y));
            return 0;
        }
        if (msg == WM_CAPTURECHANGED || msg == WM_CANCELMODE) {
            if (panel->pressed >= 0 || panel->contextItem >= 0)
                finishDrag(true);
        }
        if (msg == WM_TIMER && wp == kDragPageTimer) {
            POINT screen{};
            if (GetCursorPos(&screen))
                advanceDragPage(screen);
            return 0;
        }
        if (msg == WM_KEYDOWN && wp == VK_RETURN) {
            int i = selectedApp();
            if (i >= 0)
                PostMessageW(panel->window, kOpenApp, i, panel->viewSerial);
            return 0;
        }
        if (msg == WM_KEYDOWN && pageItems() &&
            (wp == VK_HOME || wp == VK_END || wp == VK_UP || wp == VK_DOWN ||
             wp == VK_LEFT || wp == VK_RIGHT)) {
            int i = selectedApp(), step = wp == VK_LEFT    ? -1
                                          : wp == VK_RIGHT ? 1
                                          : wp == VK_UP    ? -panel->columns
                                                           : panel->columns;
            int dest =
                wp == VK_HOME  ? 0
                : wp == VK_END ? (int)panel->apps.size() - 1
                : i < 0 ? firstItem()
                        : std::clamp(i + step, 0, (int)panel->apps.size() - 1);
            if (!panel->choosing && (GetKeyState(VK_CONTROL) & 0x8000) &&
                (wp == VK_LEFT || wp == VK_RIGHT)) {
                moveApp(i, dest);
                return 0;
            }
            changePage(dest / panel->capacity);
            ListView_SetItemState(h, dest - firstItem(),
                                  LVIS_SELECTED | LVIS_FOCUSED,
                                  LVIS_SELECTED | LVIS_FOCUSED);
            InvalidateRect(h, nullptr, FALSE);
            return 0;
        }
    } catch (...) {
        finishDrag();
    }
    return DefSubclassProc(h, msg, wp, lp);
}
static HICON shellIcon(const App& a) {
    PIDLIST_ABSOLUTE id = nullptr;
    SHFILEINFOW info{};
    if (SUCCEEDED(SHParseDisplayName(launchTarget(a).c_str(), nullptr, &id, 0,
                                     nullptr))) {
        SHGetFileInfoW(reinterpret_cast<PCWSTR>(id), 0, &info, sizeof(info),
                       SHGFI_PIDL | SHGFI_ICON | SHGFI_LARGEICON);
        CoTaskMemFree(id);
    }
    if (!info.hIcon)
        info.hIcon = CopyIcon(LoadIconW(nullptr, IDI_APPLICATION));
    return info.hIcon;
}
static HICON panelIcon(const App& app) {
    // Request the device-pixel size once. Keep the original alpha icon for the
    // small hover zoom.
    int size = std::clamp(panel->iconSize + px(2), 16, 160);
    if (app.target.find(L'!') == wstring::npos) {
        // A shell call may re-enter openPanel and start a new pinned-link snapshot.
        if (!panel->pinnedIcons)
            panel->pinnedIcons = std::make_shared<std::optional<PinnedIconLinks>>();
        auto pins = panel->pinnedIcons;
        if (auto h = desktopIcon(app, size, *pins))
            return h;
    }
    auto item = shellItem(launchTarget(app));
    auto factory = item ? item.try_as<IShellItemImageFactory>() : nullptr;
    HBITMAP color = nullptr;
    HICON result = nullptr;
    if (factory &&
        SUCCEEDED(factory->GetImage(
            {size, size}, SIIGBF_ICONONLY | SIIGBF_SCALEUP, &color)) &&
        color) {
        BITMAP bm{};
        if (GetObjectW(color, sizeof(bm), &bm) && bm.bmWidth > 0 &&
            bm.bmHeight > 0 && bm.bmWidth <= 512 && bm.bmHeight <= 512) {
            std::vector<BYTE> bits(((bm.bmWidth + 15) / 16) * 2 * bm.bmHeight,
                                   0);
            if (HBITMAP mask =
                    CreateBitmap(bm.bmWidth, bm.bmHeight, 1, 1, bits.data())) {
                ICONINFO info{TRUE, 0, 0, mask, color};
                result = CreateIconIndirect(&info);
                DeleteObject(mask);
            }
        }
        DeleteObject(color);
    }
    return result ? result : shellIcon(app);
}
static int appImage(int index) {
    if (!panel->icons || !validIndex(index, panel->apps.size()))
        return -1;
    const auto& app = panel->apps[index];
    if (auto found = panel->imageSlots.find(app.target); found != panel->imageSlots.end()) {
        auto& entry = panel->glyphs[found->second];
        if (entry.source.matches(app)) {
            entry.use = ++panel->iconClock;
            return found->second;
        }
    }
    if (std::ranges::any_of(panel->failedIcons, [&](const auto& source) { return source.matches(app); }))
        return -1;
    // Shell icon providers can dispatch messages while extracting the image.
    // Keep the source alive, and only publish it to the view that requested it.
    App requested = app;
    const auto list = panel->icons;
    const auto serial = panel->viewSerial;
    HICON icon = panelIcon(requested);
    if (panel->icons != list || panel->viewSerial != serial) {
        if (icon)
            DestroyIcon(icon);
        return -1;
    }
    PreviewIconSource source{std::move(requested.target), std::move(requested.savedShortcut),
                             std::move(requested.id)};
    // Keep two pages warm. A wider chooser grows the cache only as needed.
    const size_t cacheLimit = 2 * std::max(kFolderColumns * kMaxGridRows, panel->capacity);
    if (!icon) {
        if (panel->failedIcons.size() >= cacheLimit)
            panel->failedIcons.clear();
        panel->failedIcons.push_back(std::move(source));
        return -1;
    }
    int victim = -1;
    if (auto prior = panel->imageSlots.find(source.target); prior != panel->imageSlots.end())
        victim = prior->second;
    else if (panel->glyphs.size() >= cacheLimit) {
        auto oldest = std::min_element(
            panel->glyphs.begin(), panel->glyphs.end(),
            [](const auto& a, const auto& b) { return a.use < b.use; });
        victim = (int)(oldest - panel->glyphs.begin());
    }
    int slot = ImageList_ReplaceIcon(panel->icons, victim, icon);
    if (slot < 0) {
        DestroyIcon(icon);
        return -1;
    }
    if ((size_t)slot >= panel->glyphs.size())
        panel->glyphs.resize(slot + 1);
    auto& entry = panel->glyphs[slot];
    if (entry.handle) {
        panel->imageSlots.erase(entry.source.target);
        DestroyIcon(entry.handle);
    }
    entry = {icon, std::move(source), ++panel->iconClock};
    ++panel->tsacIconGeneration;
    panel->tsacCache.reset();
    panel->imageSlots.emplace(entry.source.target, slot);
    return slot;
}
static void drawGrid(HDC dc, HBRUSH matte) {
    const auto list = panel->list;
    const auto serial = panel->viewSerial;
    RECT client{};
    GetClientRect(panel->list, &client);
    FillRect(dc, &client, matte ? matte : panel->background);
    auto now = panel->frame ? panel->frameSample : motionTime();
    double enter = panel->arrival.value(now);
    bool keyboard =
        GetFocus() == panel->list &&
        !(SendMessageW(panel->list, WM_QUERYUISTATE, 0, 0) & UISF_HIDEFOCUS);
    int focused = keyboard ? selectedApp() : -1;
    RECT clip{};
    int clipType = GetClipBox(dc, &clip);
    int saved = SaveDC(dc);
    SetBkMode(dc, TRANSPARENT);
    SelectObject(dc, panel->captionFont && panel->finish == TileFinish::Plain ? panel->captionFont : panel->normalFont);
    for (int i = 0; i < (int)panel->tiles.size(); ++i) {
        int index = firstItem() + i;
        AppRects r;
        if (!appRects(index, r))
            continue;
        auto& t = panel->tiles[i];
        int dx =
            int(std::lround(t.dx.value(now) + enter * panel->slide * px(15)));
        int dy = int(std::lround(t.dy.value(now)));
        OffsetRect(&r.cell, dx, dy);
        OffsetRect(&r.label, dx, dy);
        OffsetRect(&r.icon, dx, dy);
        RECT visible{};
        if (!IntersectRect(&visible, &clip, &r.cell))
            continue;
        if (clipType == COMPLEXREGION && !RectVisible(dc, &visible))
            continue;
        RECT face = r.cell;
        InflateRect(&face, -px(2), -px(2));
        double hot = t.hover.value(now), press = t.press.value(now);
        bool lifting = panel->dragImage &&
                       (index == panel->pressed ||
                        (panel->dragIndices.size() > 1 &&
                         std::binary_search(panel->dragIndices.begin(),
                                            panel->dragIndices.end(), index)));
        if (lifting)
            continue;
        bool incoming =
            panel->incoming.token && index >= panel->incoming.slot &&
            index - panel->incoming.slot < (int)panel->incoming.apps.size();
        bool selected = !panel->choosing &&
                        panel->selection.contains(panel->apps[index].target);
        bool focusedTile = keyboard && focused == index;
        double shade = std::max({hot * .78, press, focusedTile ? .38 : 0.});
        bool highlighted = panel->highContrast &&
                           (incoming || selected || focusedTile || press > .4);
        if (highlighted) {
            rounded(dc, face, GetSysColor(COLOR_HIGHLIGHT), px(4));
        } else if (panel->finish != TileFinish::Plain) {
            auto base =
                selected ? panel->selectionFace
                         : (incoming ? blendColor(panel->tile, panel->accent, .22)
                                     : panel->tile);
            auto fill = blendColor(
                base, selected ? panel->selectionHot : panel->buttonFace, shade);
            auto edge = selected ? panel->selectionMark
                                 : (incoming || focusedTile
                                        ? panel->accent
                                        : blendColor(panel->tileEdge,
                                                     panel->accent, hot * .38));
            outlineTile(dc, face, edge, fill, px(panel->radius));
            if (panel->finish == TileFinish::Prism) {
                RECT sheen{face.left + px(10), face.top + px(1),
                           face.right - px(10), face.top + px(2)};
                fillColor(dc, sheen, blendColor(fill, panel->foreground, .20));
            }
        } else {
            if (selected)
                rounded(
                    dc, face,
                    blendColor(panel->selectionFace, panel->selectionHot, shade),
                    px(4));
            else if (shade > .005)
                rounded(dc, face,
                        blendColor(panel->surface, panel->buttonFace, shade),
                        px(4));
            else if (incoming)
                rounded(dc, face, blendColor(panel->surface, panel->accent, .22),
                        px(4));
        }
        if (panel->dragging && panel->swapPreview && panel->dropTarget == index &&
            panel->pressed != index) {
            outlineTile(dc, face, panel->highContrast ? GetSysColor(COLOR_HIGHLIGHTTEXT)
                                                       : panel->selectionMark,
                        highlighted ? GetSysColor(COLOR_HIGHLIGHT) : panel->selectionHot,
                        px(panel->radius));
        }
        if (selected) {
            RECT mark{face.left + px(4), face.top + px(5), face.left + px(7),
                      face.bottom - px(5)};
            rounded(dc, mark, panel->selectionMark, px(2));
        }
        if (focusedTile) {
            RECT ring = face;
            InflateRect(&ring, -px(2), -px(2));
            DrawFocusRect(dc, &ring);
        }
        int size = std::max(1, (int)std::lround(panel->iconSize *
                                                (1 + .055 * hot - .125 * press -
                                                 .045 * enter)));
        int image = appImage(index);
        if (panel->list != list || panel->viewSerial != serial)
            break;
        if (image >= 0 && image < (int)panel->glyphs.size() &&
            panel->glyphs[image].handle)
            DrawIconEx(dc, (r.icon.left + r.icon.right - size) / 2,
                       (r.icon.top + r.icon.bottom - size) / 2,
                       panel->glyphs[image].handle, size, size, 0, nullptr,
                       DI_NORMAL);
        if (!panel->choosing && !panel->openWindows.empty() &&
            panel->openWindows.contains(panel->apps[index].target)) {
            int x = (r.icon.left + r.icon.right) / 2, half = std::max(2, px(4));
            RECT dot{x - half, r.icon.bottom + px(1), x + half,
                     r.icon.bottom + px(4)};
            rounded(dc, dot,
                    panel->highContrast
                        ? GetSysColor(highlighted ? COLOR_HIGHLIGHTTEXT
                                                  : COLOR_WINDOWTEXT)
                        : panel->accent,
                    px(2));
        }
        SetTextColor(dc, highlighted ? GetSysColor(COLOR_HIGHLIGHTTEXT)
                                     : panel->foreground);
        const auto& label = panel->apps[index].name;
        int length = (int)label.size();
        if (length > 4 && !_wcsicmp(label.c_str() + length - 4, L".exe"))
            length -= 4;
        DrawTextW(dc, label.c_str(), length, &r.label,
                  DT_CENTER | DT_WORDBREAK | DT_EDITCONTROL | DT_END_ELLIPSIS |
                      DT_NOPREFIX);
    }
    RestoreDC(dc, saved);
    if (panel->previousPage && enter > 0.001 && panel->slide) {
        int x = int(std::lround(-panel->slide * px(18) * (1 - enter)));
        BLENDFUNCTION alpha{AC_SRC_OVER, 0, (BYTE)std::lround(255 * enter),
                            BYTE(panel->systemBackdrop ? AC_SRC_ALPHA : 0)};
        AlphaBlend(dc, x, 0, panel->previousWidth, panel->previousHeight,
                   panel->previousPage, 0, 0, panel->previousWidth,
                   panel->previousHeight, alpha);
    }
}
static HBITMAP iconBitmap32(HDC dc, HICON icon, int side, DWORD*& pixelsOut) {
    if (!icon || side <= 0)
        return nullptr;
    BITMAPINFO info{};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), side, -side, 1, 32, BI_RGB};
    void* pixels = nullptr;
    HBITMAP bmp =
        CreateDIBSection(dc, &info, DIB_RGB_COLORS, &pixels, nullptr, 0);
    if (!bmp)
        return nullptr;
    auto stock = SelectObject(dc, bmp);
    auto bits = static_cast<DWORD*>(pixels);
    std::fill_n(bits, side * side, 0u);
    bool ok =
        DrawIconEx(dc, 0, 0, icon, side, side, 0, nullptr, DI_NORMAL) != FALSE;
    GdiFlush();
    if (ok && std::none_of(bits, bits + side * side,
                           [](DWORD p) { return p >> 24; })) {
        // Classic mask-based icons have no alpha channel. Recover their
        // silhouette on white.
        std::unique_ptr<DWORD[]> black(new (std::nothrow) DWORD[side * side]);
        ok = bool(black);
        if (ok) {
            std::copy_n(bits, side * side, black.get());
            std::fill_n(bits, side * side, 0x00ffffffu);
            ok = DrawIconEx(dc, 0, 0, icon, side, side, 0, nullptr,
                            DI_NORMAL) != FALSE;
            GdiFlush();
            for (int i = 0; i < side * side; ++i) {
                DWORD alpha =
                    255 - std::clamp<int>(
                              int(bits[i] & 255) - int(black[i] & 255), 0, 255);
                bits[i] = (black[i] & 0x00ffffffu) | (alpha << 24);
            }
        }
    }
    SelectObject(dc, stock);
    if (!ok) {
        DeleteObject(bmp);
        return nullptr;
    }
    pixelsOut = bits;
    return bmp;
}
static bool presentIcon(DragIcon& icon, POINT position, BYTE opacity) {
    POINT origin{};
    SIZE size{icon.side, icon.side};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, opacity, AC_SRC_ALPHA};
    if (!UpdateLayeredWindow(icon.window, nullptr, &position, &size, icon.dc,
                             &origin, 0, &blend, ULW_ALPHA))
        return false;
    icon.position = position;
    icon.opacity = opacity;
    return true;
}
// Stamp the count into the existing premultiplied surface once when picking up
// the group.
static void stampDragCount(DragIcon& icon, size_t count) {
    if (count < 2)
        return;
    const auto label = count > 99 ? wstring(L"99+") : std::to_wstring(count);
    int height = std::min(icon.side, px(16)),
        width = std::min(icon.side, height + (int(label.size()) - 1) * px(6));
    int left = icon.side - width, top = icon.side - height;
    double radius = height * .5;
    auto color =
        panel->highContrast ? GetSysColor(COLOR_HIGHLIGHT) : panel->accent;
    auto ink =
        panel->highContrast ? GetSysColor(COLOR_HIGHLIGHTTEXT)
        : contrast(color, RGB(0, 0, 0)) > contrast(color, RGB(255, 255, 255))
            ? RGB(0, 0, 0)
            : RGB(255, 255, 255);
    auto coverage = [&](int x, int y) {
        double cx = std::clamp(x + .5, left + radius, icon.side - radius);
        return std::clamp(
            radius + .5 - std::hypot(x + .5 - cx, y + .5 - (top + radius)), 0.,
            1.);
    };
    for (int y = top; y < icon.side; ++y)
        for (int x = left; x < icon.side; ++x) {
            double a = coverage(x, y);
            DWORD& p = icon.pixels[y * icon.side + x];
            auto mix = [&](BYTE channel, int shift) {
                return DWORD(std::lround(channel * a +
                                         ((p >> shift) & 255) * (1 - a)))
                       << shift;
            };
            p = mix(255, 24) | mix(GetRValue(color), 16) |
                mix(GetGValue(color), 8) | mix(GetBValue(color), 0);
        }
    HFONT font =
        CreateFontW(-px(11), 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0,
                    ANTIALIASED_QUALITY, 0, L"Segoe UI");
    if (!font)
        return;
    auto old = SelectObject(icon.dc, font);
    SetBkMode(icon.dc, TRANSPARENT);
    SetTextColor(icon.dc, ink);
    RECT rect{left, top, icon.side, icon.side};
    DrawTextW(icon.dc, label.c_str(), -1, &rect,
              DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
    GdiFlush();
    SelectObject(icon.dc, old);
    DeleteObject(font);
    for (int y = top; y < icon.side; ++y)
        for (int x = left; x < icon.side; ++x)
            if (coverage(x, y) >= 1.)
                icon.pixels[y * icon.side + x] |= 0xff000000u;
}
static std::unique_ptr<DragIcon> makeDragIcon(int app, POINT position) {
    const int image = appImage(app);
    if (image < 0)
        return {};
    std::unique_ptr<DragIcon> icon(new (std::nothrow) DragIcon);
    if (!icon)
        return {};
    icon->side = panel->iconSize;
    icon->dc = CreateCompatibleDC(nullptr);
    if (!icon->dc)
        return {};
    icon->bitmap = iconBitmap32(icon->dc, panel->glyphs[image].handle,
                                icon->side, icon->pixels);
    if (!icon->bitmap)
        return {};
    icon->stock = SelectObject(icon->dc, icon->bitmap);
    stampDragCount(*icon, panel->dragApps.size());
    icon->window = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW |
            WS_EX_NOACTIVATE | WS_EX_TOPMOST,
        L"STATIC", L"", WS_POPUP | WS_DISABLED, 0, 0, icon->side, icon->side,
        panel->window, nullptr, moduleInstance(), nullptr);
    if (!icon->window || !presentIcon(*icon, position, DragIcon::dragOpacity))
        return {};
    icon->samplePosition = position;
    icon->sampledAt = motionTime();
    ShowWindow(icon->window, SW_SHOWNOACTIVATE);
    return icon;
}
static void startDragImage(POINT screen) {
    AppRects r;
    if (!appRects(panel->pressed, r))
        return;
    const auto& tile = panel->tiles[panel->pressed - firstItem()];
    const auto now = panel->frame ? panel->frameSample : motionTime();
    panel->dragGrip = {
        panel->start.x - r.icon.left - (LONG)std::lround(tile.dx.value(now)),
        panel->start.y - r.icon.top - (LONG)std::lround(tile.dy.value(now))};
    panel->dragImage = makeDragIcon(
        panel->pressed,
        {screen.x - panel->dragGrip.x, screen.y - panel->dragGrip.y});
}
// Interpolate premultiplied BGRA channels in pairs, including alpha at soft
// edges.
static DWORD mixIconPixels(DWORD a, DWORD b, unsigned weight) {
    constexpr DWORD mask = 0x00ff00ff;
    auto pair = [weight](DWORD left, DWORD right) {
        return (
            (((left & mask) * (256 - weight) + (right & mask) * weight) >> 8) &
            mask);
    };
    return pair(a, b) | (pair(a >> 8, b >> 8) << 8);
}
// Expand the existing drag surface around its original pixels so release has no
// visual jump.
static bool prepareExitSurface(ExitEffect& effect) {
    auto& icon = *effect.icon;
    const int source = icon.side, pad = (source + 1) / 2,
              side = source + 2 * pad;
    auto original =
        std::unique_ptr<DWORD[]>(new (std::nothrow) DWORD[source * source]);
    if (!original)
        return false;
    std::copy_n(icon.pixels, source * source, original.get());
    BITMAPINFO info{};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), side, -side, 1, 32, BI_RGB};
    void* bits = nullptr;
    HBITMAP surface =
        CreateDIBSection(icon.dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!surface)
        return false;
    auto previous = SelectObject(icon.dc, surface);
    if (!previous || previous == HGDI_ERROR) {
        DeleteObject(surface);
        return false;
    }
    DeleteObject(icon.bitmap);
    icon.bitmap = surface;
    icon.pixels = static_cast<DWORD*>(bits);
    icon.side = side;
    effect.original = std::move(original);
    effect.padding = pad;
    std::fill_n(icon.pixels, side * side, 0u);
    for (int y = 0; y < source; ++y)
        std::copy_n(effect.original.get() + y * source, source,
                    icon.pixels + (y + pad) * side + pad);
    return true;
}
static double exitEase(double t) {
    t = std::clamp(t, 0., 1.);
    return t * t * (3 - 2 * t);
}
static DWORD pixelOver(DWORD front, DWORD back) {
    unsigned alpha = front >> 24;
    if (!alpha)
        return back;
    if (alpha == 255 || !back)
        return front;
    return front + mixIconPixels(0, back, 256 - (alpha * 256 + 127) / 255);
}
static void drawExit(ExitEffect& effect, double t) {
    auto& icon = *effect.icon;
    const int side = icon.side, source = effect.sourceSide;
    const double center = (side - 1) * .5, dip = source / 36.;
    std::fill_n(icon.pixels, side * side, 0u);
    // A single outlined ripple stays legible on both light and dark
    // backgrounds.
    const double ripple = exitEase(t / .23) * (1 - exitEase((t - .48) / .52));
    if (ripple > 0) {
        const double radius = source * (.28 + .49 * (1 - (1 - t) * (1 - t)));
        const double line = std::max(.9, dip * (1.8 - .55 * t)),
                     rim = line + std::max(.9, 1.1 * dip);
        const double outer = radius + rim + .5,
                     inner = std::max(0., radius - rim - .5);
        const int left = std::max(0, int(std::floor(center - outer))),
                  right = std::min(side - 1, int(std::ceil(center + outer)));
        const DWORD tint = 0xff000000u | (GetRValue(effect.accent) << 16) |
                           (GetGValue(effect.accent) << 8) |
                           GetBValue(effect.accent);
        for (int y = left; y <= right; ++y) {
            const double dy = y - center;
            for (int x = left; x <= right; ++x) {
                double dx = x - center, rr = dx * dx + dy * dy;
                if (rr > outer * outer || rr < inner * inner)
                    continue;
                double dist = std::abs(std::sqrt(rr) - radius);
                unsigned shadow = unsigned(136 * ripple *
                                           std::clamp(rim + .5 - dist, 0., 1.));
                unsigned light = unsigned(231 * ripple *
                                          std::clamp(line + .5 - dist, 0., 1.));
                icon.pixels[y * side + x] =
                    pixelOver(mixIconPixels(0, tint, light),
                              mixIconPixels(0, 0xff17202au, shadow));
            }
        }
    }
    const unsigned opacity =
        unsigned(std::lround(256 * (1 - exitEase((t - .33) / .49))));
    if (!opacity)
        return;
    const double scale = 1 - .82 * exitEase((t - .025) / .80), step = 1 / scale;
    const double low = center - scale * (source + 1) * .5,
                 high = center + scale * (source + 1) * .5;
    const int left = std::max(0, int(std::ceil(low))),
              right = std::min(side - 1, int(std::floor(high)));
    auto pixel = [&](int x, int y) -> DWORD {
        return unsigned(x) < unsigned(source) && unsigned(y) < unsigned(source)
                   ? effect.original[y * source + x]
                   : 0;
    };
    for (int y = left; y <= right; ++y) {
        double sy = (y - center) * step + (source - 1) * .5;
        int iy = int(std::floor(sy));
        unsigned fy = unsigned((sy - iy) * 256);
        for (int x = left; x <= right; ++x) {
            double sx = (x - center) * step + (source - 1) * .5;
            int ix = int(std::floor(sx));
            unsigned fx = unsigned((sx - ix) * 256);
            DWORD top = mixIconPixels(pixel(ix, iy), pixel(ix + 1, iy), fx);
            DWORD bottom =
                mixIconPixels(pixel(ix, iy + 1), pixel(ix + 1, iy + 1), fx);
            DWORD front =
                mixIconPixels(0, mixIconPixels(top, bottom, fy), opacity);
            auto& out = icon.pixels[y * side + x];
            out = pixelOver(front, out);
        }
    }
}
static bool advanceExit(ExitEffect& effect, double now) {
    double t = std::clamp((now - effect.since) / ExitEffect::duration, 0., 1.);
    if (t >= 1)
        return false;
    const double travel = 1 - (1 - t) * (1 - t) * (1 - t);
    POINT position{effect.origin.x - effect.padding +
                       LONG(std::lround(effect.dx * travel)),
                   effect.origin.y - effect.padding +
                       LONG(std::lround(effect.dy * travel))};
    BYTE opacity = DragIcon::dragOpacity;
    if (effect.original)
        drawExit(effect, t);
    else
        opacity = BYTE(std::lround(opacity * (1 - exitEase((t - .28) / .72))));
    return presentIcon(*effect.icon, position, opacity);
}
// The release belongs to the gesture, not the popup. Its window can outlive the
// folder.
struct ExitClock {
    using WaitForFrame = DWORD(WINAPI*)(UINT, const HANDLE*, DWORD);
    std::vector<ExitEffect> effects;
    HWND window{};
    HMODULE dcomp{};
    WaitForFrame waitForFrame{};
    PTP_WORK work{};
    HANDLE cancel{}, timer{};
    std::atomic<bool> posted{false};
    std::atomic<unsigned> fallbackMicros{16667};
    bool windowTimer{}, mixedDisplays{};
};
[[clang::no_destroy]] static std::optional<ExitClock> exitClock;
static void CALLBACK waitForExitFrames(PTP_CALLBACK_INSTANCE,
                                       void* context,
                                       PTP_WORK) {
    auto& clock = *static_cast<ExitClock*>(context);
    auto waitForFrame = clock.waitForFrame;
    double due = motionTime();
    for (;;) {
        if (waitForFrame) {
            DWORD result = waitForFrame(1, &clock.cancel, 80);
            if (result != WAIT_OBJECT_0 + 1) {
                if (WaitForSingleObject(clock.cancel, 0) == WAIT_OBJECT_0)
                    return;
                // Unavailable composition (e.g. a disconnected display). Still
                // finish on time.
                waitForFrame = nullptr;
                due = motionTime();
                continue;
            }
        } else {
            double interval = clock.fallbackMicros.load() / 1000.,
                   now = motionTime();
            due += interval;
            if (due <= now)
                due += (std::floor((now - due) / interval) + 1) * interval;
            LARGE_INTEGER relative{};
            relative.QuadPart =
                -std::max(1LL, std::llround((due - now) * 10000));
            if (clock.timer && SetWaitableTimer(clock.timer, &relative, 0,
                                                nullptr, nullptr, FALSE)) {
                HANDLE waits[] = {clock.cancel, clock.timer};
                if (WaitForMultipleObjects(2, waits, FALSE, INFINITE) !=
                    WAIT_OBJECT_0 + 1)
                    return;
            } else if (WaitForSingleObject(clock.cancel,
                                           DWORD(std::ceil(due - now))) !=
                       WAIT_TIMEOUT)
                return;
        }
        // A busy UI samples the latest time once instead of replaying queued,
        // obsolete frames.
        if (!clock.posted.exchange(true) &&
            !PostMessageW(clock.window, kExitFrame, 0, 0))
            return;
    }
}
static void stopExitFrames() {
    auto& clock = *exitClock;
    if (clock.cancel)
        SetEvent(clock.cancel);
    if (clock.work) {
        WaitForThreadpoolWorkCallbacks(clock.work, TRUE);
        CloseThreadpoolWork(clock.work);
        clock.work = nullptr;
    }
    if (clock.windowTimer) {
        KillTimer(clock.window, kExitTimer);
        clock.windowTimer = false;
    }
    if (clock.window) {
        MSG old{};
        while (PeekMessageW(&old, clock.window, kExitFrame, kExitFrame,
                            PM_REMOVE)) {
        }
        clock.window = nullptr;
    }
    if (clock.timer) {
        CloseHandle(clock.timer);
        clock.timer = nullptr;
    }
    if (clock.cancel) {
        CloseHandle(clock.cancel);
        clock.cancel = nullptr;
    }
    if (clock.dcomp) {
        FreeLibrary(clock.dcomp);
        clock.dcomp = nullptr;
    }
    clock.waitForFrame = nullptr;
    clock.posted = false;
    clock.effects.clear();
}
static bool scheduleExitFrames() {
    auto& clock = *exitClock;
    double interval = clock.effects.front().frameInterval;
    for (const auto& effect : clock.effects)
        interval = std::min(interval, effect.frameInterval);
    clock.fallbackMicros = std::max(1u, unsigned(std::lround(interval * 1000)));
    if (clock.work || clock.windowTimer)
        return true;
    clock.window = controller;
    clock.mixedDisplays = GetSystemMetrics(SM_CMONITORS) > 1;
    clock.dcomp =
        LoadLibraryExW(L"dcomp.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (clock.dcomp)
        clock.waitForFrame = reinterpret_cast<ExitClock::WaitForFrame>(
            GetProcAddress(clock.dcomp, "DCompositionWaitForCompositorClock"));
    clock.cancel = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    clock.timer = CreateWaitableTimerExW(nullptr, nullptr,
                                         CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
                                         SYNCHRONIZE | TIMER_MODIFY_STATE);
    if (clock.cancel)
        clock.work = CreateThreadpoolWork(waitForExitFrames, &clock, nullptr);
    if (clock.work) {
        SubmitThreadpoolWork(clock.work);
        return true;
    }
    clock.windowTimer =
        SetTimer(clock.window, kExitTimer,
                 std::max(1u, unsigned(std::lround(interval))), nullptr) != 0;
    return clock.windowTimer;
}
static void tickExits() {
    auto& clock = *exitClock;
    if (!clock.window)
        return;
    clock.posted = false;
    const double now = motionTime();
    std::erase_if(clock.effects, [&](ExitEffect& effect) {
        if (now - effect.since >= ExitEffect::duration)
            return true;
        // The compositor can wake for another monitor between two refreshes of
        // this one.
        if (clock.mixedDisplays) {
            const double ahead =
                now + effect.frameInterval * .12 - effect.nextFrame;
            if (ahead < 0)
                return false;
            effect.nextFrame += (std::floor(ahead / effect.frameInterval) + 1) *
                                effect.frameInterval;
        }
        return !advanceExit(effect, now);
    });
    if (clock.effects.empty())
        stopExitFrames();
}
static void startExit(std::unique_ptr<DragIcon> icon, POINT release) {
    if (!panel->motion || !controller || !icon)
        return;
    ExitEffect effect;
    effect.origin = icon->position;
    effect.sourceSide = icon->side;
    effect.accent = blendColor(panel->accent, RGB(255, 255, 255), .52);
    const HMONITOR monitor =
        MonitorFromPoint(release, MONITOR_DEFAULTTONEAREST);
    effect.frameInterval = monitorTiming(monitor).interval;
    double carry = 18 * std::exp(-(motionTime() - icon->sampledAt) / 35);
    const double speed = std::hypot(icon->vx, icon->vy);
    if (speed > 0)
        carry = std::min(carry, px(12) / speed);
    effect.dx = icon->vx * carry;
    effect.dy = icon->vy * carry;
    // Bring the shrinking icon gently into view when released at the taskbar or
    // a screen corner.
    MONITORINFO info{sizeof(info)};
    if (GetMonitorInfoW(monitor, &info)) {
        const double half = icon->side * .5, margin = icon->side * .86 + 2;
        auto inside = [&](double start, double offset, LONG low, LONG high) {
            if (high - low < 2 * margin)
                return (low + double(high)) * .5 - start;
            return std::clamp(start + offset, low + margin, high - margin) -
                   start;
        };
        effect.dx = inside(effect.origin.x + half, effect.dx,
                           info.rcMonitor.left, info.rcMonitor.right);
        effect.dy = inside(effect.origin.y + half, effect.dy,
                           info.rcMonitor.top, info.rcMonitor.bottom);
    }
    SetWindowLongPtrW(icon->window, GWLP_HWNDPARENT, 0);
    SetWindowPos(icon->window, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOSIZE | SWP_NOMOVE | SWP_NOACTIVATE);
    effect.icon = std::move(icon);
    if (prepareExitSurface(effect) &&
        !presentIcon(*effect.icon,
                     {effect.origin.x - effect.padding,
                      effect.origin.y - effect.padding},
                     DragIcon::dragOpacity))
        return;
    effect.since = motionTime();
    effect.nextFrame = effect.since;
    exitClock->effects.push_back(std::move(effect));
    if (!scheduleExitFrames())
        stopExitFrames();
}
static void capturePreviousPage() {
    if (!panel->motion || !IsWindowVisible(panel->list)) {
        releasePreviousPage();
        return;
    }
    RECT r{};
    GetClientRect(panel->list, &r);
    if (r.right <= 0 || r.bottom <= 0)
        return;
    HDC screen = GetDC(panel->list), dc = CreateCompatibleDC(screen);
    HBITMAP bmp = CreateCompatibleBitmap(screen, r.right, r.bottom);
    ReleaseDC(panel->list, screen);
    if (!dc || !bmp) {
        if (dc)
            DeleteDC(dc);
        if (bmp)
            DeleteObject(bmp);
        releasePreviousPage();
        return;
    }
    auto stock = SelectObject(dc, bmp);
    if (panel->systemBackdrop) {
        if (!paintAcrylicContent(dc, r, drawGrid, 255, nullptr, true)) {
            SelectObject(dc, stock);
            DeleteObject(bmp);
            DeleteDC(dc);
            releasePreviousPage();
            return;
        }
    } else {
        drawGrid(dc);
    }
    releasePreviousPage();
    panel->previousPage = dc;
    panel->previousBitmap = bmp;
    panel->previousStock = stock;
    panel->previousWidth = r.right;
    panel->previousHeight = r.bottom;
}
// Batch telemetry: compact CSV records, no disk I/O or log formatting in
// the timed interval. Flush at eight samples or when the panel closes.
static void tsacFlush() noexcept {
    if constexpr (!TSAC_LOG) return;
    if (!panel || !panel->tsacCount) return;
    const unsigned n = std::exchange(panel->tsacCount, 0u);
    try {
        wstring line;
        for (unsigned i = 0; i < n; ++i) {
            const auto& s = panel->tsacSamples[i];
            if (i) line += L';';
            const uint64_t values[] = {s.us, s.bbox, s.alpha, s.copied,
                s.passes, s.hit, s.partial, s.aborted, s.failed, s.mismatch};
            for (unsigned j = 0; j < std::size(values); ++j) {
                if (j) line += L',';
                line += std::to_wstring(values[j]);
            }
        }
        Wh_Log(L"TSAC1 mode=%d verify=%d pid=%lu tid=%lu n=%u data=%ls",
               TSAC_MODE, TSAC_VERIFY, GetCurrentProcessId(), GetCurrentThreadId(),
               n, line.c_str());
    } catch (...) {} // benchmark instrumentation must not break Explorer
}
static void tsacRecord(const TsacSample& s) noexcept {
    if constexpr (!TSAC_LOG) return;
    if (!panel) return;
    panel->tsacSamples[panel->tsacCount++] = s;
    if (panel->tsacCount == panel->tsacSamples.size()) tsacFlush();
}
// Snapshot a complex update region before BeginPaint (which validates it).
// Bounded stack storage, no HRGN ownership changes and no extra allocation.
static void tsacDirty(HRGN region, TsacWork& work) {
    struct RegionStorage { RGNDATAHEADER header; RECT rects[32]; };
    RegionStorage storage{};
    auto bytes = GetRegionData(region, sizeof(storage), reinterpret_cast<RGNDATA*>(&storage));
    if (!bytes || bytes < sizeof(RGNDATAHEADER) ||
        storage.header.dwSize != sizeof(RGNDATAHEADER) || storage.header.iType != RDH_RECTANGLES ||
        storage.header.nCount < 2 || storage.header.nCount > std::size(storage.rects) ||
        bytes < sizeof(RGNDATAHEADER) + storage.header.nCount * sizeof(RECT))
        return;
    work.dirtyCount = storage.header.nCount;
    std::copy_n(storage.rects, work.dirtyCount, work.dirty.begin());
}
static void tsacClipDirty(TsacWork& work, HDC target, const RECT& r) {
    uint64_t area = 0;
    unsigned count = 0;
    for (unsigned i = 0; i < work.dirtyCount; ++i) {
        RECT part{};
        if (IntersectRect(&part, &work.dirty[i], &r)) {
            work.dirty[count++] = part;
            area += tsacArea(part);
        }
    }
    // Only worthwhile when at least 25% of the bounding rectangle is a hole.
    work.dirtyCount = count && area * 4 <= tsacArea(r) * 3 ? count : 0;
    if (!work.dirtyCount) return;
    // Defend against an update-region change during BeginPaint. Every skipped
    // rectangle must be invisible on the actual destination DC. RGNDATA is
    // banded and sorted; reject unexpected order instead of guessing.
    auto hidden = [&](LONG l, LONG t, LONG rr, LONG b) {
        RECT gap{l, t, rr, b};
        return IsRectEmpty(&gap) || !RectVisible(target, &gap);
    };
    RECT clip{};
    if (!target || GetClipBox(target, &clip) == ERROR || GetMapMode(target) != MM_TEXT) {
        work.dirtyCount = 0;
        return;
    }
    LONG y = r.top;
    for (unsigned i = 0; i < count;) {
        const auto top = work.dirty[i].top, bottom = work.dirty[i].bottom;
        if (top < y || !hidden(r.left, y, r.right, top)) {
            work.dirtyCount = 0; return;
        }
        LONG x = r.left;
        do {
            const auto& part = work.dirty[i++];
            if (part.bottom != bottom || part.left < x || !hidden(x, top, part.left, bottom)) {
                work.dirtyCount = 0; return;
            }
            x = part.right;
        } while (i < count && work.dirty[i].top == top);
        if (!hidden(x, top, r.right, bottom)) { work.dirtyCount = 0; return; }
        y = bottom;
    }
    if (!hidden(r.left, y, r.right, r.bottom)) work.dirtyCount = 0;
}
// Cache only a settled geometry with no previous-page blend or visible focus
// XOR. Hover/press may animate elsewhere; an intersecting animated tile is
// eligible only at the existing, frozen frameSample. Never quantize motion.
static std::optional<TsacKey> tsacGridKey(HDC dc, const RECT& r, const RECT& client) {
    if (!panel || !panel->window || panel->closing || panel->highContrast ||
        panel->finish != TileFinish::Plain || panel->previousPage || panel->dragging ||
        panel->dragImage || panel->incoming.token || panel->tsacCacheDisabled ||
        !panel->icons || panel->tiles.size() > 512 ||
        !tsacArea(r) || tsacArea(r) > (8u * 1024u * 1024u / sizeof(RGBQUAD)))
        return {};
    const auto window = panel->window;
    const auto serial = panel->viewSerial;
    if (GetFocus() == panel->list &&
        !(SendMessageW(panel->list, WM_QUERYUISTATE, 0, 0) & UISF_HIDEFOCUS))
        return {};
    if (!panel || panel->window != window || panel->viewSerial != serial)
        return {};
    const auto now = panel->frame ? panel->frameSample : motionTime();
    if (panel->arrival.active(now) || panel->arrival.value(now) != 0.) return {};
    TsacKey key;
    auto& f = key.fields;
    f.reserve(40 + panel->tiles.size() * 6);
    auto add = [&](auto v) { f.push_back(static_cast<uint64_t>(v)); };
    auto rect = [&](const RECT& b) { add(b.left); add(b.top); add(b.right); add(b.bottom); };
    rect(r); rect(client);
    add(reinterpret_cast<uintptr_t>(window)); add(reinterpret_cast<uintptr_t>(panel->list));
    add(serial); add(panel->tsacIconGeneration); add(panel->dpi);
    add(panel->columns); add(panel->capacity); add(panel->cellWidth); add(panel->cellHeight);
    add(panel->iconSize); add(panel->lineHeight); add(firstItem()); add(panel->choosing);
    add(panel->surface); add(panel->foreground); add(panel->buttonFace); add(panel->accent);
    add(panel->selectionFace); add(panel->selectionHot); add(panel->selectionMark);
    const auto font = panel->captionFont ? panel->captionFont : panel->normalFont;
    add(reinterpret_cast<uintptr_t>(font));
    add(reinterpret_cast<uintptr_t>(panel->icons));
    add(GetDeviceCaps(dc, BITSPIXEL)); add(GetDeviceCaps(dc, PLANES)); add(GetLayout(dc));
    // System text-rendering settings can change without a different HFONT.
    BOOL smoothing = FALSE; UINT type = 0, contrast = 0, orientation = 0;
    if (!SystemParametersInfoW(SPI_GETFONTSMOOTHING, 0, &smoothing, 0) ||
        !SystemParametersInfoW(SPI_GETFONTSMOOTHINGTYPE, 0, &type, 0) ||
        !SystemParametersInfoW(SPI_GETFONTSMOOTHINGCONTRAST, 0, &contrast, 0) ||
        !SystemParametersInfoW(SPI_GETFONTSMOOTHINGORIENTATION, 0, &orientation, 0))
        return {};
    add(smoothing); add(type); add(contrast); add(orientation);
    for (int i = 0; i < (int)panel->tiles.size(); ++i) {
        const auto& t = panel->tiles[i];
        if (t.dx.active(now) || t.dy.active(now) || t.dx.value(now) != 0. || t.dy.value(now) != 0.)
            return {}; // overlap and moving geometry stay on the original renderer
        const int index = firstItem() + i;
        AppRects a;
        if (!appRects(index, a)) continue;
        RECT visible{};
        if (!IntersectRect(&visible, &a.cell, &r)) continue;
        if (!panel->frame && (t.hover.active(now) || t.press.active(now))) return {};
        const auto& app = panel->apps[index];
        const auto slot = panel->imageSlots.find(app.target);
        if (slot == panel->imageSlots.end() || slot->second < 0 ||
            size_t(slot->second) >= panel->glyphs.size()) return {};
        const auto& icon = panel->glyphs[slot->second];
        if (!icon.handle || !icon.source.matches(app)) return {}; // no shell call in key
        add(index); add(reinterpret_cast<uintptr_t>(icon.handle));
        add(std::bit_cast<uint64_t>(t.hover.value(now)));
        add(std::bit_cast<uint64_t>(t.press.value(now)));
        add(!panel->choosing && panel->selection.contains(app.target));
        add(!panel->choosing && panel->openWindows.contains(app.target));
        key.labels.push_back(app.name);
    }
    return key;
}
static bool tsacPresent(HDC target, const RECT& r, const TsacEntry& entry,
                        BYTE opacity, TsacWork& work) {
    PanelMatte black;
    if (!black.begin(target, r)) return false;
    GdiFlush();
    const auto width = size_t(r.right - r.left);
    const RGBQUAD tint = panelTint();
    for (LONG y = 0; y < r.bottom - r.top; ++y) {
        auto row = black.bits + size_t(y) * black.stride;
        const auto src = entry.pixels.data() + size_t(y) * width;
        if (opacity == 255 && !tint.rgbReserved) {
            std::copy_n(src, width, row);
        } else {
            for (size_t x = 0; x < width; ++x) {
                auto pixel = src[x];
                composePanelPixel(pixel, opacity, tint);
                row[x] = pixel;
            }
        }
    }
    work.sample.copied += tsacArea(r);
    return SUCCEEDED(EndBufferedPaint(std::exchange(black.handle, nullptr), TRUE));
}
static bool tsacPaintGrid(HDC target, const RECT& r, const RECT& client, TsacWork& work) {
    const BYTE opacity = panel->foregroundOpacity;
    const auto window = panel->window;
    const auto serial = panel->viewSerial;
    std::shared_ptr<TsacEntry> candidate;
    if constexpr ((TSAC_MODE & 1) != 0) {
        try {
            // Focus on the foreground fade: no cache overhead on normal settled paints.
            // Last fade frame (opacity 255) can use the same unscaled entry.
            if (opacity != 255 || panel->tsacCache) {
                auto key = tsacGridKey(target, r, client);
                if (!panel || panel->window != window || panel->viewSerial != serial) {
                    work.sample.aborted = 1;
                    return true;
                }
                auto cached = panel->tsacCache;
                if (key && cached && GetTickCount64() - cached->born <= 250 &&
                    cached->key == *key && cached->pixels.size() == tsacArea(r)) {
                    work.sample.hit = 1;
                    if constexpr (TSAC_VERIFY) {
                        // Shadow validation presents fresh baseline pixels, not cached pixels.
                        // The comparison is on the unscaled BGRA, including transparent pixels.
                        candidate = std::make_shared<TsacEntry>();
                        candidate->pixels.resize(size_t(tsacArea(r)));
                        work.capture = candidate->pixels.data();
                        bool ok = paintAcrylicContent(target, r, drawGrid, opacity, &work);
                        work.capture = nullptr;
                        if (ok && !work.sample.aborted && panel && panel->window == window &&
                            panel->viewSerial == serial) {
                            for (size_t i = 0; i < cached->pixels.size(); ++i) {
                                const auto& a = cached->pixels[i]; const auto& b = candidate->pixels[i];
                                if (a.rgbBlue != b.rgbBlue || a.rgbGreen != b.rgbGreen ||
                                    a.rgbRed != b.rgbRed || a.rgbReserved != b.rgbReserved)
                                    ++work.sample.mismatch;
                            }
                            if (work.sample.mismatch) {
                                panel->tsacCacheDisabled = true;
                                panel->tsacCache.reset();
                                Wh_Log(L"TSAC pixel verification mismatch: cache disabled for this panel");
                            }
                        }
                        return ok;
                    }
                    if (tsacPresent(target, r, *cached, opacity, work)) {
                        // Preserve the LRU ordering of warm icon accesses on cache hits.
                        if (panel && panel->window == window && panel->viewSerial == serial) {
                            for (int i = 0; i < (int)panel->tiles.size(); ++i) {
                                AppRects a; RECT visible{};
                                const int index = firstItem() + i;
                                if (!appRects(index, a) || !IntersectRect(&visible, &a.cell, &r)) continue;
                                auto it = panel->imageSlots.find(panel->apps[index].target);
                                if (it != panel->imageSlots.end() && it->second >= 0 &&
                                    size_t(it->second) < panel->glyphs.size())
                                    panel->glyphs[it->second].use = ++panel->iconClock;
                            }
                        }
                        return true;
                    }
                    work.sample.hit = 0; // retry the original renderer on presentation failure
                }
                if (panel && panel->window == window && panel->viewSerial == serial)
                    panel->tsacCache.reset();
                if (key && opacity != 255 && !work.dirtyCount) {
                    candidate = std::make_shared<TsacEntry>();
                    candidate->key = std::move(*key);
                    candidate->pixels.resize(size_t(tsacArea(r)));
                    work.capture = candidate->pixels.data();
                }
            }
        } catch (...) {
            // Cache allocation/key failure must not disable acrylic.
            candidate.reset(); work.capture = nullptr;
        }
    }
    if (!panel || panel->window != window || panel->viewSerial != serial) {
        work.sample.aborted = 1;
        return true;
    }
    const bool ok = paintAcrylicContent(target, r, drawGrid, opacity, &work);
    work.capture = nullptr;
    if (candidate && ok && !work.sample.aborted && panel && panel->window == window &&
        panel->viewSerial == serial) {
        try {
            // Revalidate the whole key after both passes; never publish an invalidated page.
            const auto after = tsacGridKey(target, r, client);
            if (after && panel && panel->window == window && panel->viewSerial == serial &&
                *after == candidate->key) {
                candidate->born = GetTickCount64();
                panel->tsacCache = std::move(candidate);
            }
        } catch (...) {} // still presented the original pixels
    }
    return ok;
}
static void paintGrid(HWND h) {
    // BeginPaint validates the update region. Capture it before taking the
    // paint DC.
    if (!panel->paintRegion)
        panel->paintRegion = CreateRectRgn(0, 0, 0, 0);
    int regionType =
        panel->paintRegion ? GetUpdateRgn(h, panel->paintRegion, FALSE) : ERROR;
    TsacWork work;
    const double tsacStart = TSAC_LOG && panel->systemBackdrop ? motionTime() : 0.;
    if constexpr ((TSAC_MODE & 2) != 0) {
        if (panel->systemBackdrop && regionType == COMPLEXREGION)
            tsacDirty(panel->paintRegion, work);
    }
    PAINTSTRUCT ps{};
    HDC screen = BeginPaint(h, &ps);
    RECT r{};
    GetClientRect(h, &r);
    if (panel->systemBackdrop) {
        work.sample.bbox = tsacArea(ps.rcPaint);
        if constexpr ((TSAC_MODE & 2) != 0) tsacClipDirty(work, screen, ps.rcPaint);
        const bool ok = tsacPaintGrid(screen, ps.rcPaint, r, work);
        work.sample.failed = !ok;
        if constexpr (TSAC_LOG) {
            work.sample.us = uint64_t(std::max(0., (motionTime() - tsacStart) * 1000.));
            if (work.sample.bbox && tsacStart > 0.) tsacRecord(work.sample);
        }
        if (ok) {
            EndPaint(h, &ps);
            return;
        }
        fallbackToSolid();
    }
    if (r.right > 0 && r.bottom > 0) {
        if (!panel->buffer)
            panel->buffer = CreateCompatibleDC(screen);
        // A resize can present a different extent each refresh. Allocate for its
        // destination once and reuse the visible portion of that bitmap.
        if (panel->buffer && (!panel->bitmap || panel->bufferWidth < r.right ||
                             panel->bufferHeight < r.bottom)) {
            LONG w = std::max<LONG>(r.right, panel->bufferWidth);
            LONG h = std::max<LONG>(r.bottom, panel->bufferHeight);
            if (panel->morph.duration) {
                w = std::max(w, std::min<LONG>(panel->rest.right - panel->rest.left,
                                               panel->columns * panel->cellWidth));
                h = std::max(h, panel->rest.bottom - panel->rest.top -
                                    panelGridTop() - panelFooter());
            }
            if (auto bmp = CreateCompatibleBitmap(screen, w, h)) {
                auto old = SelectObject(panel->buffer, bmp);
                if (panel->bitmap)
                    DeleteObject(old);
                else
                    panel->stockBitmap = old;
                panel->bitmap = bmp;
                panel->bufferWidth = w;
                panel->bufferHeight = h;
            }
        }
        if (panel->bitmap && panel->bufferWidth >= r.right &&
            panel->bufferHeight >= r.bottom) {
            int saved = SaveDC(panel->buffer);
            if (saved) {
                if (regionType != COMPLEXREGION ||
                    SelectClipRgn(panel->buffer, panel->paintRegion) == ERROR)
                    IntersectClipRect(panel->buffer, ps.rcPaint.left,
                                      ps.rcPaint.top, ps.rcPaint.right,
                                      ps.rcPaint.bottom);
            }
            drawGrid(panel->buffer);
            if (saved)
                RestoreDC(panel->buffer, saved);
            BitBlt(screen, ps.rcPaint.left, ps.rcPaint.top,
                   ps.rcPaint.right - ps.rcPaint.left,
                   ps.rcPaint.bottom - ps.rcPaint.top, panel->buffer,
                   ps.rcPaint.left, ps.rcPaint.top, SRCCOPY);
        } else
            drawGrid(screen);
    }
    EndPaint(h, &ps);
}
static HWND part(PCWSTR cls,
                 PCWSTR title,
                 DWORD style,
                 int id,
                 bool visible = true) {
    HWND child = CreateWindowExW(
        0, cls, title, WS_CHILD | WS_CLIPSIBLINGS | (visible ? WS_VISIBLE : 0) | style, 0, 0, 1,
        1, panel->window, (HMENU)(INT_PTR)id, moduleInstance(), nullptr);
    if (child && panel->contentFrames)
        SetWindowPos(child, panel->contentCover, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    return child;
}
static bool wirePanelChild(HWND h) {
    if (!h || !SetWindowSubclass(h, panelChild, 1, 0))
        return false;
    // Keep native EDIT painting, IME, selection and the caret on their own
    // opaque surface. Otherwise a dark glyph can disappear on light acrylic.
    if (GetDlgCtrlID(h) == kFilter || GetDlgCtrlID(h) == kNameEdit) {
        auto style = GetWindowLongPtrW(h, GWL_EXSTYLE);
        SetWindowLongPtrW(h, GWL_EXSTYLE, style | WS_EX_LAYERED);
        if (!SetLayeredWindowAttributes(h, 0, 255, LWA_ALPHA)) {
            SetWindowLongPtrW(h, GWL_EXSTYLE, style);
            fallbackToSolid();
        }
    }
    SendMessageW(h, WM_SETFONT, (WPARAM)panel->normalFont, FALSE);
    return true;
}
static void beginRename() {
    if (panel->choosing || panel->renaming || panel->closing || panel->dragging ||
        panel->incoming.token)
        return;
    auto f = lookup(groups, panel->folder);
    if (!f)
        return;
    if (!panel->nameEdit) {
        HWND input =
            part(L"EDIT", L"", WS_TABSTOP | ES_AUTOHSCROLL, kNameEdit, false);
        if (!wirePanelChild(input)) {
            if (input)
                DestroyWindow(input);
            return;
        }
        panel->nameEdit = input;
        SendMessageW(input, WM_SETFONT, (WPARAM)panel->titleFont, FALSE);
        SendMessageW(input, EM_SETLIMITTEXT, 80, 0);
        SendMessageW(input, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN,
                     MAKELPARAM(px(2), px(2)));
        SendMessageW(input, EM_SETCUEBANNER, TRUE,
                     (LPARAM)uiText(UiString::RenameTitle));
    }
    RECT r{};
    GetWindowRect(panel->title, &r);
    MapWindowPoints(nullptr, panel->window, (POINT*)&r, 2);
    MoveWindow(panel->nameEdit, r.left, r.top + px(3), r.right - r.left,
               r.bottom - r.top - px(4), FALSE);
    SetWindowTextW(panel->nameEdit, f->name.c_str());
    panel->renaming = true;
    ShowWindow(panel->title, SW_HIDE);
    ShowWindow(panel->nameEdit, SW_SHOWNA);
    SetFocus(panel->nameEdit);
    SendMessageW(panel->nameEdit, EM_SETSEL, 0, -1);
}
static void endRename(bool save, bool restoreFocus) {
    if (!std::exchange(panel->renaming, false))
        return;
    auto id = panel->folder;
    auto name = save ? folderName(windowText(panel->nameEdit)) : wstring{};
    auto f = lookup(groups, id);
    if (f && !name.empty() && f->name != name) {
        unsigned previous = revision;
        if (edit([&](Model& m) {
                if (auto dest = lookup(m, id))
                    dest->name = name;
            }) &&
            panel->window) {
            SetWindowTextW(panel->title, name.c_str());
            SetWindowTextW(panel->window, name.c_str());
            if (panel->rendered == previous)
                panel->rendered = revision;
        }
    }
    if (!panel->window)
        return;
    ShowWindow(panel->title, SW_SHOWNA);
    ShowWindow(panel->nameEdit, SW_HIDE);
    if (restoreFocus)
        SetFocus(panel->apps.empty() ? panel->add : panel->list);
}
static bool ensureSearchControls() {
    if (panel->filter)
        return true;
    panel->lens = part(L"BUTTON", uiText(UiString::SearchInstalled),
                      WS_TABSTOP | BS_OWNERDRAW, kLens, false);
    panel->filter =
        part(L"EDIT", L"", WS_TABSTOP | ES_AUTOHSCROLL, kFilter, false);
    if (!wirePanelChild(panel->lens) || !wirePanelChild(panel->filter)) {
        if (panel->lens)
            DestroyWindow(panel->lens);
        if (panel->filter)
            DestroyWindow(panel->filter);
        panel->lens = panel->filter = nullptr;
        return false;
    }
    SendMessageW(panel->filter, EM_LIMITTEXT, 160, 0);
    SendMessageW(panel->filter, EM_SETCUEBANNER, TRUE,
                 (LPARAM)uiText(UiString::SearchHint));
    SendMessageW(panel->filter, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN,
                 MAKELPARAM(px(4), px(4)));
    return true;
}
static void findInFolder() {
    if (panel->choosing || panel->closing || panel->renaming || panel->transfer ||
        panel->pressed >= 0 || panel->incoming.token || !ensureSearchControls())
        return;
    if (!panel->filtering) {
        fadeDepartingPage();
        panel->searchOrigin = panel->page;
        clearPanelSelection();
        SetWindowTextW(panel->filter, L"");
        panel->filtering = true;
        panel->page = 0;
        panel->wheel = 0;
        SetWindowTextW(panel->lens, uiText(UiString::FindInFolder));
        SendMessageW(panel->filter, EM_SETCUEBANNER, TRUE,
                     (LPARAM)uiText(UiString::FindInFolder));
        refreshPanel();
    }
    SetFocus(panel->filter);
}
static void endFolderSearch() {
    if (!panel->filtering)
        return;
    fadeDepartingPage();
    panel->filtering = false;
    clearPanelSelection();
    SetWindowTextW(panel->filter, L"");
    panel->page = panel->searchOrigin;
    panel->wheel = 0;
    refreshPanel();
    if (panel->window)
        SetFocus(panel->apps.empty() ? panel->add : panel->list);
}
// Add apps is a child page. Preserve the parent filter, page and keyboard
// position even when the catalog finishes or the user cancels the file picker.
static bool navigateBack() {
    if (!panel || !panel->window || panel->closing || panel->browsing) return false;
    if (panel->optionsOpen) { EndMenu(); return true; }
    if (!panel->choosing) {
        if (!panel->filtering) return false;
        endFolderSearch();
        return true;
    }
    const HWND w = panel->window;
    fadeDepartingPage();
    auto old = std::exchange(panel->returnPage, {});
    panel->choosing = panel->filtering = false;
    panel->wheel = 0;
    panel->arrival.set(0);
    // Keep EN_CHANGE inert until the whole restored state is valid.
    SetWindowTextW(panel->filter, old.query.c_str());
    panel->filtering = old.filtering;
    panel->page = old.page;
    if (old.filtering) {
        SetWindowTextW(panel->lens, uiText(UiString::FindInFolder));
        SendMessageW(panel->filter, EM_SETCUEBANNER, TRUE, (LPARAM)uiText(UiString::FindInFolder));
    }
    refreshPanel();
    if (panel->window != w || panel->closing) return true;
    if (old.filtering) {
        SetFocus(panel->filter);
        SendMessageW(panel->filter, EM_SETSEL, -1, -1);
    } else {
        SetFocus(panel->apps.empty() ? panel->add : panel->list);
        if (!old.focused.empty()) {
            auto it = std::ranges::find(panel->apps, old.focused, &App::target);
            int i = int(it - panel->apps.begin());
            if (it != panel->apps.end() && onPage(i))
                ListView_SetItemState(panel->list, i - firstItem(), LVIS_FOCUSED | LVIS_SELECTED,
                                      LVIS_FOCUSED | LVIS_SELECTED);
        }
    }
    return true;
}
static bool ensurePager() {
    if (panel->pager)
        return true;
    panel->prev = part(L"BUTTON", uiText(UiString::PreviousPage),
                      WS_TABSTOP | BS_OWNERDRAW, kPrev, false);
    panel->next = part(L"BUTTON", uiText(UiString::NextPage),
                      WS_TABSTOP | BS_OWNERDRAW, kNext, false);
    panel->pager = part(L"STATIC", L"", SS_OWNERDRAW, kPager, false);
    if (panel->pager && wirePanelChild(panel->prev) && wirePanelChild(panel->next))
        return true;
    for (HWND h : {panel->prev, panel->next, panel->pager})
        if (h)
            DestroyWindow(h);
    panel->prev = panel->next = panel->pager = nullptr;
    return false;
}

static void populatePage() {
    HWND h = panel->list;
    panel->hot = -1;
    panel->tiles.assign(pageItems(), {});
    SendMessageW(h, WM_SETREDRAW, FALSE, 0);
    ListView_DeleteAllItems(h);
    ListView_SetIconSpacing(h, panel->cellWidth, panel->cellHeight);
    for (int i = 0; i < pageItems(); ++i) {
        int n = firstItem() + i;
        const auto& a = panel->apps[n];
        LVITEMW item{};
        item.mask = LVIF_TEXT | LVIF_IMAGE;
        item.iItem = i;
        item.pszText = const_cast<PWSTR>(a.name.c_str());
        item.iImage = I_IMAGECALLBACK;
        ListView_InsertItem(h, &item);
        // Match the native accessibility and keyboard bounds to the painted
        // grid.
        AppRects r{};
        appRects(n, r);
        POINT old{};
        RECT icon{};
        if (ListView_GetItemPosition(h, i, &old) &&
            ListView_GetItemRect(h, i, &icon, LVIR_ICON)) {
            int x = old.x +
                    (r.icon.left + r.icon.right - icon.left - icon.right) / 2;
            int y = old.y +
                    (r.icon.top + r.icon.bottom - icon.top - icon.bottom) / 2;
            ListView_SetItemPosition32(h, i, x, y);
        }
    }
    SendMessageW(h, WM_SETREDRAW, TRUE, 0);
    ShowWindow(h, pageItems() ? SW_SHOWNA : SW_HIDE);
    int pages = pageCount();
    if (panel->pager) {
        for (HWND control : {panel->prev, panel->pager, panel->next})
            ShowWindow(control, pages > 1 ? SW_SHOWNA : SW_HIDE);
        EnableWindow(panel->prev, panel->page > 0);
        EnableWindow(panel->next, panel->page + 1 < pages);
        wstring desc =
            formatUi(UiString::PageOf, std::to_wstring(panel->page + 1),
                     std::to_wstring(pages));
        SetWindowTextW(panel->pager, desc.c_str());
        InvalidateRect(panel->pager, nullptr, FALSE);
    }
    InvalidateRect(h, nullptr, FALSE);
}
static void changePage(int page, bool keepDrag) {
    page = std::clamp(page, 0, pageCount() - 1);
    if (page == panel->page)
        return;
    int old = panel->page;
    int local = ListView_GetNextItem(panel->list, -1, LVNI_FOCUSED);
    if (!keepDrag)
        finishDrag();
    else
        panel->dropTarget = -1;
    capturePreviousPage();
    panel->page = page;
    ++panel->viewSerial;
    populatePage();
    gridEntrance(page > old ? 1 : -1);
    if (!keepDrag && local >= 0 && pageItems())
        ListView_SetItemState(panel->list, std::min(local, pageItems() - 1),
                              LVIS_SELECTED | LVIS_FOCUSED,
                              LVIS_SELECTED | LVIS_FOCUSED);
}
static bool pageWheel(UINT msg, WPARAM wp) {
    if (pageCount() < 2)
        return false;
    int delta = GET_WHEEL_DELTA_WPARAM(wp);
    panel->wheel += (msg == WM_MOUSEHWHEEL ? delta : -delta);
    int turns = panel->wheel / WHEEL_DELTA;
    if (turns) {
        panel->wheel %= WHEEL_DELTA;
        int old = panel->page;
        const bool incoming = panel->incoming.token != 0;
        changePage(old + turns, panel->dragging || panel->transfer || incoming);
        if (panel->page != old) {
            if (panel->dragging)
                dragAt(panel->dragPoint);
            else if (incoming) {
                POINT pointer{};
                if (GetCursorPos(&pointer))
                    positionIncoming(pointer);
            }
        }
    }
    return true;
}
static void refreshPanel() {
    panel->incoming.lastPage = -1;
    auto f = lookup(groups, panel->folder);
    if (!f) {
        destroyPanel();
        return;
    }
    if (panel->windowFolder != f->id)
        panel->openWindows.clear();
    updateWindowTracking(!f->apps.empty());
    if (!panel->designMenu)
        applyPanelStyle(f->style);
    finishDrag();
    releasePreviousPage();
    ++panel->viewSerial;
    const bool searchField = panel->choosing || panel->filtering;
    const bool modeChanged = panel->chooserLayout != panel->choosing || panel->searchLayout != panel->filtering;
    panel->searchLayout = panel->filtering;
    panel->chooserLayout = panel->choosing;
    wstring query = searchField ? windowText(panel->filter) : L"";
    auto terms = searchTerms(query);
    bool searching = !terms.empty();
    if (!panel->choosing) {
        if (panel->filtering && searching) {
            panel->apps.clear();
            for (const auto& app : f->apps)
                if (matchName(app.name, terms))
                    panel->apps.push_back(app);
        } else
            panel->apps = f->apps;
        if (panel->incoming.token) {
            if (panel->rendered != revision)
                panel->incoming = {};
            else {
                auto& preview = panel->incoming;
                preview.slot =
                    std::clamp(preview.slot, 0, (int)panel->apps.size());
                panel->apps.insert(panel->apps.begin() + preview.slot,
                                  preview.apps.begin(), preview.apps.end());
            }
        }
    } else {
        if (panel->choicesRevision != revision || panel->choicesFolder != f->id) {
            panel->search.generation.reset();
            panel->pins.clear();
            panel->choicesUpdated = 0;
            panel->choicesFolder = f->id;
            panel->choicesRevision = revision;
            PostMessageW(panel->window, kScanChoices, 0, 0);
        }
        if (!searching)
            panel->apps = panel->pins;
        else {
            wantCatalog(controller ? controller : panel->window);
            if (panel->search.generation != catalogGeneration)
                panel->search.build(f->apps, panel->pins, installedApps,
                                   catalogGeneration);
            panel->search.filter(terms, panel->apps);
        }
    }
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(MonitorFromRect(&panel->anchor, MONITOR_DEFAULTTONEAREST),
                    &mi);
    panel->layoutWork = mi.rcWork;
    const bool chooser = panel->choosing;
    const int monitorW = std::max(1L, mi.rcWork.right - mi.rcWork.left);
    const int pad = px(12);
    const int cellW = std::min(px(88), std::max(1, monitorW - 2 * pad));
    const int available = std::clamp((monitorW - 2 * pad) / cellW, 1,
                                     chooser ? kChooserColumns : kFolderColumns);
    const int count = static_cast<int>(panel->apps.size());
    const int cols = searchField ? available : std::clamp(count, 1, available);
    const int width = std::min(monitorW, std::max(px(190), 2 * pad + cols * cellW));
    const int folderRows = (int(f->apps.size()) + cols - 1) / cols;
    int rows = (count + cols - 1) / cols,
        gridTop = panelGridTop();
    int room =
        (int)std::max(
            mi.rcWork.bottom - std::max(panel->bar.bottom, panel->anchor.bottom),
            std::min(panel->bar.top, panel->anchor.top) - mi.rcWork.top) -
        px(7);
    int capRows =
        std::clamp((room - gridTop - px(12)) / panel->cellHeight, 1, kMaxGridRows);
    if (chooser || rows > capRows)
        capRows = std::clamp((room - gridTop - px(40)) / panel->cellHeight, 1,
                             chooser ? std::clamp(folderRows, 3, kMaxGridRows) : kMaxGridRows);
    int shown =
        panel->filtering
            ? std::min(capRows, std::max(1, folderRows))
        : chooser ? capRows : std::min(rows, capRows);
    panel->cellWidth = cellW;
    panel->columns = cols;
    panel->capacity = std::max(1, cols * capRows);
    panel->page = std::clamp(panel->page, 0, pageCount() - 1);
    // Reserve the chooser's grid and pager once so incoming suggestions and
    // typed queries never move the search box or the button under the pointer.
    const int footer = panelFooter();
    int wanted = gridTop + (shown ? shown * panel->cellHeight : px(41)) + footer;
    const bool newPager = pageCount() > 1 && !panel->pager && ensurePager();
    sizePanel(placePanel(mi.rcWork, panel->bar, panel->anchor, width, wanted, px(8)),
              modeChanged, newPager);
    if (panel->filter) {
        ShowWindow(panel->lens, searchField ? SW_SHOWNA : SW_HIDE);
        ShowWindow(panel->filter, searchField ? SW_SHOWNA : SW_HIDE);
    }
    auto heading =
        panel->choosing ? formatUi(UiString::AddTo, f->name) : f->name;
    SetWindowTextW(panel->window, heading.c_str());
    SetWindowTextW(panel->title, heading.c_str());
    SetWindowTextW(panel->more, uiText(UiString::Options));
    SetWindowTextW(panel->add, panel->choosing ? uiText(UiString::FromFile)
                                             : uiText(UiString::AddApps));
    PCWSTR emptyText = uiText(panel->filtering && searching ? UiString::NoResults
                                                           : UiString::Empty);
    if (panel->choosing)
        emptyText = !searching                 ? uiText(UiString::TypeOrBrowse)
                    : catalogThread.has_value() ? uiText(UiString::Searching)
                    : catalogFailed            ? uiText(UiString::NoCatalog)
                                               : uiText(UiString::NoResults);
    SetWindowTextW(panel->empty, emptyText);
    if (panel->tips)
        for (HWND button : {panel->add, panel->more, panel->back}) {
            TOOLINFOW ti{sizeof(ti)};
            ti.uFlags = TTF_IDISHWND | TTF_SUBCLASS;
            ti.hwnd = panel->window;
            ti.uId = (UINT_PTR)button;
            ti.lpszText = const_cast<LPWSTR>(
                button == panel->add
                    ? (panel->choosing ? uiText(UiString::FromFile)
                                      : uiText(UiString::AddApps))
                    : (button == panel->back ? uiText(UiString::Back)
                                      : uiText(UiString::Options)));
            SendMessageW(panel->tips, TTM_UPDATETIPTEXTW, 0, (LPARAM)&ti);
        }

    if (!panel->icons) {
        int size = panel->iconSize;
        panel->icons =
            ImageList_Create(size, size, ILC_COLOR32 | ILC_MASK, 4, 4);
        ListView_SetImageList(panel->list, panel->icons, LVSIL_NORMAL);
    }
    populatePage();
    ShowWindow(panel->empty, rows ? SW_HIDE : SW_SHOWNA);
    panel->rendered = revision;
    RedrawWindow(panel->window, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN |
                 (modeChanged ? RDW_UPDATENOW : 0));
}
static void syncPanel() {
    if (panel->window && panel->rendered != revision)
        refreshPanel();
}
static void dismissOutside(POINT p) {
    if (!panel->window || panel->browsing || isIn(panel->anchor, p) ||
        panel->pressed >= 0 || panel->transfer)
        return;
    RECT bounds{};
    GetWindowRect(panel->window, &bounds);
    if (!isIn(bounds, p))
        dismissPanel();
}
static void drawCommand(const DRAWITEMSTRUCT& di, HBRUSH matte = nullptr) {
    RECT r = di.rcItem;
    bool lens = di.hwndItem == panel->lens;
    if (lens)
        FillRect(di.hDC, &r, panel->searchBrush);
    else if (matte)
        FillRect(di.hDC, &r, matte);
    else
        paintBackdrop(di.hDC, di.hwndItem, r);
    if (di.hwndItem == panel->empty) {
        int saved = SaveDC(di.hDC);
        SelectObject(di.hDC, panel->normalFont);
        SetBkMode(di.hDC, TRANSPARENT);
        SetTextColor(di.hDC, panel->foreground);
        auto text = windowText(di.hwndItem);
        DrawTextW(di.hDC, text.c_str(), (int)text.size(), &r,
                  DT_CENTER | DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX);
        RestoreDC(di.hDC, saved);
        return;
    }
    if (di.hwndItem == panel->title) {
        int saved = SaveDC(di.hDC);
        HFONT font = panel->shownStyle == FolderStyle::Paper &&
                             !panel->highContrast && panel->paperFont
                         ? panel->paperFont
                         : panel->titleFont;
        SelectObject(di.hDC, font);
        SetBkMode(di.hDC, TRANSPARENT);
        SetTextColor(di.hDC, panel->foreground);
        if (panel->finish != TileFinish::Plain) {
            int height = px(panel->shownStyle == FolderStyle::Oled ? 5 : 14),
                top = (r.bottom - height) / 2;
            RECT mark{r.left, top, r.left + px(3), top + height};
            rounded(di.hDC, mark, panel->accent, px(2));
            r.left += px(9);
        }
        auto title = windowText(di.hwndItem);
        DrawTextW(di.hDC, title.c_str(), (int)title.size(), &r,
                  DT_LEFT | DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS |
                      DT_NOPREFIX);
        RestoreDC(di.hDC, saved);
        return;
    }
    if (di.hwndItem == panel->pager) {
        int pages = pageCount(), dots = std::min(7, pages),
            first = std::clamp(panel->page - 3, 0, pages - dots);
        int x = (r.right - (dots - 1) * px(9) - px(14)) / 2, cy = r.bottom / 2;
        for (int i = 0; i < dots; i++) {
            bool current = first + i == panel->page;
            int w = px(current ? 14 : 4), height = px(4);
            RECT dot{x, cy - height / 2, x + w, cy + (height + 1) / 2};
            rounded(di.hDC, dot, current ? panel->accent : panel->rim, px(2));
            x += w + px(5);
        }
        return;
    }
    bool pressed = (di.itemState & ODS_SELECTED) != 0 || (di.hwndItem == panel->more && panel->optionsOpen);
    bool focus =
        (di.itemState & ODS_FOCUS) && !(di.itemState & ODS_NOFOCUSRECT);
    int saved = SaveDC(di.hDC);
    const auto control = panel->controls.find(di.hwndItem);
    const double hover = control == panel->controls.end() ? 0. :
        control->second.value(panel->frame ? panel->frameSample : motionTime());
    const bool fileCommand = panel->finish == TileFinish::Plain &&
        di.hwndItem == panel->add && panel->choosing && r.right > px(90);
    if (fileCommand) {
        COLORREF face = blendColor(panel->field, panel->buttonFace, hover);
        outlineTile(di.hDC, r, focus ? panel->foreground : panel->rim,
                    pressed ? panel->buttonFace : face, px(4));
    } else if ((panel->finish != TileFinish::Plain && !lens) || pressed || focus ||
        hover > .005) {
        auto base = (lens || panel->finish != TileFinish::Plain) ? panel->field
                                                                : panel->surface;
        COLORREF face = blendColor(base, pressed ? panel->rim : panel->buttonFace,
                                   pressed ? 1 : hover);
        HBRUSH fill = CreateSolidBrush(face);
        HPEN pen =
            CreatePen(PS_SOLID, 1,
                      focus                               ? panel->foreground
                      : panel->finish != TileFinish::Plain ? panel->tileEdge
                                                          : face);
        auto before = SelectObject(di.hDC, fill),
             line = SelectObject(di.hDC, pen);
        int diameter =
            px(panel->finish == TileFinish::Plain ? 8 : 2 * panel->radius);
        RoundRect(di.hDC, r.left + 1, r.top + 1, r.right - 1, r.bottom - 1,
                  diameter, diameter);
        SelectObject(di.hDC, before);
        SelectObject(di.hDC, line);
        DeleteObject(fill);
        DeleteObject(pen);
    }
    int x = (r.left + r.right) / 2, y = (r.top + r.bottom) / 2,
        arm = px(pressed ? 4 : 5);
    COLORREF ink = IsWindowEnabled(di.hwndItem) ? panel->foreground : panel->rim;
    if (panel->symbolFont && panel->finish == TileFinish::Plain) {
        // Segoe Fluent Icons, at the display's current rasterization scale.
        wchar_t glyph = di.hwndItem == panel->back ? 0xE72B :
                        di.hwndItem == panel->prev ? 0xE76B :
                        di.hwndItem == panel->next ? 0xE76C :
                        lens ? 0xE721 : di.hwndItem == panel->more ? 0xE712 :
                        panel->choosing ? 0xE8E5 : 0xE710;
        RECT symbol = r;
        if (fileCommand) {
            symbol.left += px(8);
            symbol.right = symbol.left + px(24);
        }
        if (pressed) OffsetRect(&symbol, 0, px(1));
        SetBkMode(di.hDC, TRANSPARENT);
        SetTextColor(di.hDC, ink);
        SelectObject(di.hDC, panel->symbolFont);
        DrawTextW(di.hDC, &glyph, 1, &symbol, DT_CENTER | DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
        if (fileCommand) {
            RECT label = r;
            if (pressed) OffsetRect(&label, 0, px(1));
            label.left = symbol.right + px(4);
            label.right -= px(6);
            SelectObject(di.hDC, panel->normalFont);
            DrawTextW(di.hDC, uiText(UiString::FromFile), -1, &label,
                      DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX | DT_END_ELLIPSIS);
        }
        RestoreDC(di.hDC, saved);
        return;
    }
    HPEN pen = CreatePen(PS_SOLID, std::max(1, px(1)), ink);
    HBRUSH fill = CreateSolidBrush(panel->foreground);
    SelectObject(di.hDC, pen);
    SelectObject(di.hDC, fill);
    auto line = [&](int x1, int y1, int x2, int y2) {
        MoveToEx(di.hDC, x1, y1, nullptr);
        LineTo(di.hDC, x2, y2);
    };
    if (di.hwndItem == panel->prev || di.hwndItem == panel->next) {
        int dir = di.hwndItem == panel->next ? 1 : -1;
        line(x - dir * arm / 2, y - arm, x + dir * arm / 2, y);
        line(x + dir * arm / 2, y, x - dir * arm / 2, y + arm);
    } else if (di.hwndItem == panel->lens) {
        auto b = SelectObject(di.hDC, GetStockObject(NULL_BRUSH));
        Ellipse(di.hDC, x - arm, y - arm, x + arm / 2 + 1, y + arm / 2 + 1);
        SelectObject(di.hDC, b);
        line(x + arm / 2 - 1, y + arm / 2 - 1, x + arm + 2, y + arm + 2);
    } else if (di.hwndItem == panel->add) {
        if (panel->choosing) {
            POINT outline[] = {
                {x - arm - 1, y - arm}, {x - 1, y - arm},
                {x + 1, y - arm / 2},   {x + arm + 1, y - arm / 2},
                {x + arm + 1, y + arm}, {x - arm - 1, y + arm},
                {x - arm - 1, y - arm}};
            Polyline(di.hDC, outline, ARRAYSIZE(outline));
        } else {
            line(x - arm, y, x + arm + 1, y);
            line(x, y - arm, x, y + arm + 1);
        }
    } else if (di.hwndItem == panel->back) {
        line(x + arm / 2, y - arm, x - arm / 2, y);
        line(x - arm / 2, y, x + arm / 2, y + arm);
    } else {
        int dot = std::max(2, px(2));
        for (int i = -1; i <= 1; i++) {
            int left = x + i * px(4) - dot / 2;
            Ellipse(di.hDC, left, y - dot / 2, left + dot, y - dot / 2 + dot);
        }
    }
    RestoreDC(di.hDC, saved);
    DeleteObject(fill);
    DeleteObject(pen);
}

// Render the button as a complete unit. The black pass becomes the output
// buffer. The white coverage pass targets only a memory DC, is discarded
// before presentation and can never be copied to the child window.
static bool bufferCommandButton(const DRAWITEMSTRUCT& item) {
    const auto& r = item.rcItem;
    if (IsRectEmpty(&r))
        return true;
    PanelMatte output;
    if (!panel->bufferedPaint || !output.begin(item.hDC, r))
        return false;
    auto copy = item;
    copy.hDC = output.dc;
    if (panel->systemBackdrop) {
        PanelMatte coverage;
        if (!coverage.begin(output.dc, r))
            return false;
        const BYTE opacity = panel->foregroundOpacity;
        const auto tint = panelTint();
        drawCommand(copy, (HBRUSH)GetStockObject(BLACK_BRUSH));
        copy.hDC = coverage.dc;
        drawCommand(copy, (HBRUSH)GetStockObject(WHITE_BRUSH));
        GdiFlush();
        for (LONG y = 0; y < r.bottom - r.top; ++y) {
            auto row = output.bits + size_t(y) * output.stride;
            const auto white = coverage.bits + size_t(y) * coverage.stride;
            for (LONG x = 0; x < r.right - r.left; ++x) {
                tsacRecover(row[x], white[x]);
                composePanelPixel(row[x], opacity, tint);
            }
        }
    } else {
        drawCommand(copy);
    }
    return SUCCEEDED(EndBufferedPaint(std::exchange(output.handle, nullptr), TRUE));
}

static void presentCommandButton(const DRAWITEMSTRUCT& item) {
    if (!item.hDC || bufferCommandButton(item))
        return;
    if (panel->systemBackdrop)
        fallbackToSolid();
    drawCommand(item);
}

static void paintCommandButton(HWND h, UINT msg, WPARAM wp) {
    const bool printing = msg == WM_PRINTCLIENT;
    if (printing && !wp)
        return;
    // WM_PRINTCLIENT and the explicit-DC form of WM_PAINT borrow the DC.
    // Only the normal WM_PAINT owns a BeginPaint / EndPaint pair.
    struct ButtonPaint {
        HWND h;
        PAINTSTRUCT ps{};
        bool ownsDC;
        ~ButtonPaint() {
            if (ownsDC) EndPaint(h, &ps);
        }
    } paint{h, {}, !wp};
    HDC dc = wp ? reinterpret_cast<HDC>(wp) : BeginPaint(h, &paint.ps);
    if (!dc || (paint.ownsDC && IsRectEmpty(&paint.ps.rcPaint)))
        return;
    DRAWITEMSTRUCT item{};
    item.CtlType = ODT_BUTTON;
    item.CtlID = static_cast<UINT>(GetDlgCtrlID(h));
    item.itemAction = ODA_DRAWENTIRE;
    item.hwndItem = h;
    item.hDC = dc;
    if (!GetClientRect(h, &item.rcItem) || IsRectEmpty(&item.rcItem))
        return;
    const auto state = SendMessageW(h, BM_GETSTATE, 0, 0);
    if (state & BST_PUSHED) item.itemState |= ODS_SELECTED;
    if ((state & BST_FOCUS) || GetFocus() == h) item.itemState |= ODS_FOCUS;
    if (SendMessageW(h, WM_QUERYUISTATE, 0, 0) & UISF_HIDEFOCUS)
        item.itemState |= ODS_NOFOCUSRECT;
    if (!IsWindowEnabled(h)) item.itemState |= ODS_DISABLED;
    if (printing) {
        // The outgoing page is rendered into its own bitmap, in the caller's
        // coordinate system. Apply the page tint and fade only once.
        drawCommand(item, panel->printMatte);
    } else {
        presentCommandButton(item);
    }
}

static void beginAdding(const wstring& dest) {
    if (panel->incoming.token)
        return;
    if (!panel->window || panel->folder != dest || panel->closing)
        openMenuFolder(dest);
    if (!panel->window || panel->folder != dest)
        return;
    if (!ensureSearchControls()) {
        note(uiText(UiString::SearchFailed));
        return;
    }
    if (panel->choosing) {
        SetFocus(panel->filter);
        return;
    }
    const int focused = selectedApp();
    panel->returnPage = {panel->page, panel->filtering,
        panel->filtering ? windowText(panel->filter) : wstring{},
        validIndex(focused, panel->apps.size()) ? panel->apps[focused].target : wstring{}};
    fadeDepartingPage();
    panel->filtering = false;
    clearPanelSelection();
    panel->choosing = false;
    SetWindowTextW(panel->filter, L"");
    SetWindowTextW(panel->lens, uiText(UiString::SearchInstalled));
    SendMessageW(panel->filter, EM_SETCUEBANNER, TRUE,
                 (LPARAM)uiText(UiString::SearchHint));
    panel->page = 0;
    panel->wheel = 0;
    panel->choosing = true;
    panel->arrival.set(0);
    // Revalidate warm suggestions too. A cold refresh queues its own scan.
    if (panel->choicesFolder == dest && panel->choicesRevision == revision)
        PostMessageW(panel->window, kScanChoices, 0, 0);
    refreshPanel();
    SetFocus(panel->filter);
}
static void workerFinished(UINT msg) {
    if (msg == kChoicesDone) {
        collectTaskbarChoices();
        return;
    }
    if (msg == kCatalogDone) {
        if (collectCatalog() && panel->window && panel->choosing &&
            GetWindowTextLengthW(panel->filter))
            refreshPanel();
        return;
    }
    if (!fileThread.has_value() || !filesReady.load())
        return;
    fileThread->join();
    fileThread.reset();
    filesReady = false;
    auto apps = std::move(selectedApps);
    auto dest = std::exchange(fileDestination, wstring{});
    bool added = false;
    if (!stopping && lookup(groups, dest)) {
        if (!apps.empty())
            added = editMove([&](Model& m) {
                for (const auto& a : apps)
                    transfer(m, dest, a);
            });
        else if (filesStatus == S_FALSE)
            note(uiText(UiString::NoUsableFile));
    }
    if (!stopping && panel->window && panel->browsing && panel->folder == dest) {
        panel->browsing = false;
        if (added) {
            panel->returnPage = {};
            panel->choosing = false;
            panel->page = 0;
        }
        if (added || panel->rendered != revision)
            refreshPanel();
        ShowWindow(panel->window, SW_SHOW);
        SetForegroundWindow(panel->window);
        SetFocus(panel->choosing ? panel->filter : panel->list);
    }
    if (FAILED(filesStatus) && filesStatus != kPickerCancelled && !stopping)
        note(uiText(UiString::PickerFailed));
}
static void stopPanelActivationCheck(HWND window) {
    panel->waitForDrag = false;
    KillTimer(window, kPanelActivationTimer);
}
static bool primaryMouseDown() {
    int button = GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON;
    return (GetAsyncKeyState(button) & 0x8000) != 0;
}
static void checkPanelActivation(HWND window, bool fromTimer) {
    if (panel->window != window || panel->browsing || panel->closing ||
        panel->transfer || panel->dragging)
        return;
    HWND foreground = GetForegroundWindow();
    if (!foreground || foreground == window || IsChild(window, foreground) ||
        GetAncestor(foreground, GA_ROOTOWNER) == window) {
        stopPanelActivationCheck(window);
        return;
    }
    if (panel->registeredDropTarget && !panel->choosing &&
        (panel->dropHover ||
         (shellFileWindow(foreground, true) && primaryMouseDown()))) {
        if (fromTimer || SetTimer(window, kPanelActivationTimer, 35, nullptr)) {
            panel->waitForDrag = true;
            return;
        }
    }
    if (panel->waitForDrag) {
        // Give OLE the next turn after button-up to finish the accepted drop.
        panel->waitForDrag = false;
        if (fromTimer)
            return;
    }
    stopPanelActivationCheck(window);
    dismissPanel();
}
static std::optional<App> droppedShortcut(const wstring&);
static void stopIncomingEdge() {
    if (panel->autoScroll && panel->list)
        KillTimer(panel->list, kDragPageTimer);
    panel->autoScroll = false;
    panel->edgeDir = 0;
}
static void clearIncoming(uint64_t token, bool committed = false) {
    if (!token || token != panel->incoming.token)
        return;
    stopIncomingEdge();
    int page = panel->incoming.originalPage;
    auto f = lookup(groups, panel->folder);
    if (committed && f && f->apps == panel->apps) {
        int first = panel->incoming.slot,
            last = first + (int)panel->incoming.apps.size();
        panel->incoming = {};
        panel->rendered = revision;
        scheduleWindowScan();
        for (int n = std::max(first, firstItem());
             n < std::min(last, firstItem() + pageItems()); ++n)
            redrawTile(n);
        return;
    }
    auto poses = visiblePoses();
    panel->incoming = {};
    if (panel->window) {
        if (!committed)
            panel->page = page;
        refreshPanel();
        if (panel->window) {
            settleTiles(poses);
            if (panel->runningDirty)
                scheduleWindowScan();
        }
    }
}
static int incomingSlot(POINT p, int count) {
    RECT grid{};
    GetClientRect(panel->list, &grid);
    if (isIn(grid, p) && panel->cellWidth > 0 && panel->cellHeight > 0) {
        int column = std::min<int>(p.x / panel->cellWidth, panel->columns - 1);
        return std::clamp(firstItem() +
                              (int)(p.y / panel->cellHeight) * panel->columns +
                              column,
                          0, count);
    }
    return panel->incoming.token ? panel->incoming.slot : count;
}
static uint64_t beginIncoming(const std::vector<App>& candidates,
                              POINT screen,
                              bool atEnd = false) {
    if (!panel->window || !panel->list || panel->choosing || panel->closing ||
        panel->browsing || panel->dragging)
        return 0;
    if (panel->filtering)
        endFolderSearch();
    if (panel->rendered != revision)
        refreshPanel();
    auto f = lookup(groups, panel->folder);
    if (!f || !panel->window)
        return 0;
    std::vector<App> fresh;
    if (candidates.size() == 1) {
        const auto& app = candidates.front();
        if (std::none_of(f->apps.begin(), f->apps.end(),
                         [&](const App& old) { return sameApp(old, app); }))
            fresh.push_back(app);
    } else {
        AppIdentitySet present;
        for (const auto& app : f->apps)
            present.add(app);
        fresh.reserve(candidates.size());
        for (const auto& app : candidates)
            if (!present.contains(app)) {
                present.add(app);
                fresh.push_back(app);
            }
    }
    if (panel->incoming.token && !fresh.empty() &&
        fresh == panel->incoming.apps) {
        // The shell button and the popup are separate drop targets for the same
        // gesture. Hand off the live layout and make any pending leave from the
        // old target harmless.
        panel->incoming.token = ++nextPreviewToken;
        if (!atEnd)
            positionIncoming(screen);
        return panel->incoming.token;
    }
    clearIncoming(panel->incoming.token);
    if (fresh.empty())
        return 0;
    auto poses = visiblePoses();
    int count = (int)f->apps.size();
    if (panel->renaming)
        endRename(true, false);
    POINT local = screen;
    ScreenToClient(panel->list, &local);
    int slot = atEnd ? count : incomingSlot(local, count);
    auto token = ++nextPreviewToken;
    panel->incoming = {token, std::move(fresh), slot, panel->page};
    // Full pages keep their capacity when room for the incoming item is
    // reserved.
    if (count >= panel->capacity)
        panel->page = slot / panel->capacity;
    refreshPanel();
    if (panel->window)
        settleTiles(poses);
    return token;
}
static void positionIncoming(POINT screen) {
    auto& preview = panel->incoming;
    if (!preview.token || !panel->list)
        return;
    if (preview.lastPage == panel->page && preview.lastPoint.x == screen.x &&
        preview.lastPoint.y == screen.y)
        return;
    preview.lastPage = panel->page;
    preview.lastPoint = screen;
    POINT p = screen;
    ScreenToClient(panel->list, &p);
    updateDragEdge(p);
    int size = (int)preview.apps.size(), old = preview.slot;
    int slot = incomingSlot(p, (int)panel->apps.size() - size);
    if (slot == old)
        return;
    auto poses = visiblePoses();
    auto it = panel->apps.begin();
    if (slot < old)
        std::rotate(it + slot, it + old, it + old + size);
    else
        std::rotate(it + old, it + old + size, it + slot + size);
    preview.slot = slot;
    updatePageRange(std::min(old, slot), std::max(old, slot) + size - 1);
    settleTiles(poses);
}
static std::optional<App> incomingAnchor(uint64_t token) {
    if (token && token == panel->incoming.token) {
        int after = panel->incoming.slot + (int)panel->incoming.apps.size();
        if (validIndex(after, panel->apps.size()))
            return panel->apps[after];
    }
    return {};
}
static void insertDropped(Model& model,
                          const wstring& folder,
                          const std::vector<App>& incoming,
                          const std::optional<App>& before) {
    auto dest = lookup(model, folder);
    if (!dest)
        return;
    auto& apps = dest->apps;
    auto count = apps.size(), slot = count;
    if (before) {
        auto anchor = std::find_if(apps.begin(), apps.end(), [&](const App& a) {
            return sameApp(a, *before);
        });
        slot = static_cast<size_t>(anchor - apps.begin());
    }
    if (incoming.size() > 1) {
        AppIdentitySet moving;
        bool allNew =
            std::all_of(incoming.begin(), incoming.end(), [&](const App& a) {
                if (a.target.empty() || moving.contains(a))
                    return false;
                moving.add(a);
                return true;
            });
        if (allNew && std::none_of(apps.begin(), apps.end(), [&](const App& a) {
                return moving.contains(a);
            })) {
            for (auto& other : model)
                if (other.id != folder)
                    std::erase_if(other.apps, [&](const App& a) {
                        return moving.contains(a);
                    });
            apps.insert(apps.begin() + slot, incoming.begin(), incoming.end());
            return;
        }
    }
    for (const auto& app : incoming)
        transfer(model, folder, app);
    std::rotate(apps.begin() + slot, apps.begin() + count, apps.end());
}
// Move the selected members in folder order. A batch reads each folder once.
static void moveFolderMembers(Model& model,
                              const wstring& from,
                              const std::optional<wstring>& to,
                              const std::vector<App>& batch,
                              const std::optional<App>& before = {}) {
    auto source = lookup(model, from);
    auto dest = to ? lookup(model, *to) : nullptr;
    if (!source || (to && (!dest || dest == source)) || batch.empty())
        return;
    AppIdentitySet moving;
    for (const auto& a : batch)
        moving.add(a);
    auto member = [&](const App& a) { return moving.contains(a); };
    if (std::count_if(source->apps.begin(), source->apps.end(), member) !=
        static_cast<ptrdiff_t>(batch.size()))
        return;
    if (!dest) {
        std::erase_if(source->apps, member);
        return;
    }
    if (std::any_of(dest->apps.begin(), dest->apps.end(), member)) {
        insertDropped(model, dest->id, batch, before);
        return;
    }
    for (auto& folder : model)
        if (&folder != dest)
            std::erase_if(folder.apps, member);
    auto insertAt = dest->apps.end();
    if (before)
        insertAt =
            std::find_if(dest->apps.begin(), insertAt,
                         [&](const App& a) { return sameApp(a, *before); });
    dest->apps.insert(insertAt, batch.begin(), batch.end());
}
static void appMenu(wstring dest, App app, const POINT* position = nullptr) {
    auto folder = lookup(groups, dest);
    if (!folder)
        return;
    std::vector<App> batch;
    if (panel->selection.contains(app.target)) {
        for (const auto& member : folder->apps)
            if (panel->selection.contains(member.target))
                batch.push_back(member);
    }
    if (batch.empty())
        batch.push_back(app);
    HWND owner = panel->window;
    auto version = revision;
    Menu menu;
    menu.item(1, batch.size() == 1 ? wstring(uiText(UiString::RemoveApp))
                                   : formatUi(UiString::RemoveSelected,
                                              std::to_wstring(batch.size())));
    if (menu.show(owner, nullptr, position) != 1 || owner != panel->window ||
        panel->closing || panel->folder != dest || revision != version)
        return;
    if (editMove([&](Model& model) {
            if (batch.size() == 1)
                removeApp(model, dest, app);
            else
                moveFolderMembers(model, dest, std::nullopt, batch);
        }))
        refreshPanel();
}
// A single desktop gesture can cross several closed tiles and the open panel.
// Resolve shortcut metadata once per data object, only for the life of that
// drag.
static bool nativeAppPointerActive();
static bool fileDragActive = false;
static void finishFileGesture();
[[clang::no_destroy]] static com_ptr<::IUnknown> fileDataIdentity;
static std::vector<App> fileDataApps;
struct PanelDropTarget
    : winrt::implements<PanelDropTarget, IDropTarget, winrt::non_agile> {
    HWND window;
    std::vector<App> items;
    uint64_t token{};

    explicit PanelDropTarget(HWND host) : window(host) {}
    bool open() const {
        return !stopping && panel && panel->window == window && !panel->closing &&
               !panel->browsing && !panel->choosing && !panel->transfer;
    }
    DWORD accept(DWORD offered) const {
        if (!open() || items.empty())
            return DROPEFFECT_NONE;
        if (offered & DROPEFFECT_COPY)
            return DROPEFFECT_COPY;
        if (offered & DROPEFFECT_LINK)
            return DROPEFFECT_LINK;
        return DROPEFFECT_NONE;
    }
    static FORMATETC fileFormat() {
        return {CF_HDROP, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
    }

    static std::vector<App> readItems(IDataObject* data) {
        std::vector<App> apps;
        if (!data)
            return apps;
        com_ptr<::IUnknown> identity;
        if (fileDragActive &&
            SUCCEEDED(data->QueryInterface(IID_PPV_ARGS(identity.put()))) &&
            identity == fileDataIdentity)
            return fileDataApps;
        auto format = fileFormat();
        struct FileMedium {
            STGMEDIUM value{};
            ~FileMedium() { ReleaseStgMedium(&value); }
        } medium;
        if (FAILED(data->GetData(&format, &medium.value)) ||
            medium.value.tymed != TYMED_HGLOBAL)
            return apps;
        auto files = reinterpret_cast<HDROP>(medium.value.hGlobal);
        if (!files)
            return apps;
        UINT count = DragQueryFileW(files, UINT_MAX, nullptr, 0);
        for (UINT i = 0; i < count; ++i) {
            UINT length = DragQueryFileW(files, i, nullptr, 0);
            if (!length)
                continue;
            wstring path(length + 1, L'\0');
            if (DragQueryFileW(files, i, path.data(), length + 1) != length)
                continue;
            path.resize(length);
            if (auto app = droppedShortcut(path))
                apps.push_back(std::move(*app));
        }
        if (fileDragActive && identity) {
            fileDataApps = apps;
            fileDataIdentity = std::move(identity);
        }
        return apps;
    }
    HRESULT STDMETHODCALLTYPE DragEnter(IDataObject* data,
                                        DWORD keys,
                                        POINTL point,
                                        DWORD* effect) noexcept final {
        if (!effect)
            return E_POINTER;
        try {
            DragLeave();
            if (open() && !nativeAppPointerActive() && (*effect & (DROPEFFECT_COPY | DROPEFFECT_LINK))) {
                items = readItems(data);
                if (!items.empty())
                    token = beginIncoming(items, {point.x, point.y});
            }
            return DragOver(keys, point, effect);
        } catch (...) {
            DragLeave();
            *effect = DROPEFFECT_NONE;
            return S_OK;
        }
    }
    HRESULT STDMETHODCALLTYPE DragOver(DWORD,
                                       POINTL point,
                                       DWORD* effect) noexcept final {
        if (!effect)
            return E_POINTER;
        try {
            *effect = accept(*effect);
            if (!stopping && panel && panel->window == window) {
                panel->dropHover = *effect != DROPEFFECT_NONE;
                if (panel->dropHover && token && token == panel->incoming.token)
                    positionIncoming({point.x, point.y});
            }
        } catch (...) {
            DragLeave();
            *effect = DROPEFFECT_NONE;
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE DragLeave() noexcept final {
        items.clear();
        auto previous = std::exchange(token, 0);
        if (!stopping && panel && panel->window == window) {
            panel->dropHover = false;
            try {
                clearIncoming(previous);
            } catch (...) {
            }
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Drop(IDataObject* data,
                                   DWORD,
                                   POINTL point,
                                   DWORD* effect) noexcept final {
        if (!effect)
            return E_POINTER;
        DWORD operation = accept(*effect);
        *effect = DROPEFFECT_NONE;
        try {
            if (operation != DROPEFFECT_NONE && data) {
                if (token && token == panel->incoming.token)
                    positionIncoming({point.x, point.y});
                DropJob job{panel->folder};
                job.before = incomingAnchor(token);
                job.apps = std::move(items);
                job.previewToken = token;
                if (queueDrop(std::move(job))) {
                    token = 0;
                    stopIncomingEdge();
                    stopPanelActivationCheck(window);
                    PostMessageW(window, kCheckActivation, 1, 0);
                    *effect = operation;
                }
            }
        } catch (...) {
            Wh_Log(L"Could not accept the dropped shortcut.");
        }
        DragLeave();
        finishFileGesture();
        return S_OK;
    }
};
static void registerPanelDrop(HWND window) {
    auto target = winrt::make_self<PanelDropTarget>(window);
    if (FAILED(OleInitialize(nullptr)))
        return;
    if (SUCCEEDED(RegisterDragDrop(window, target.get())))
        panel->registeredDropTarget.copy_from(target.get());
    else
        OleUninitialize();
}
static void stopPanelInteraction(HWND w) {
    releaseMorphSurface();
    hideContentShade();
    panel->morph.set(1);
    panel->closing = true;
    panel->motion = false;
    panel->renaming = false;
    panel->transfer.reset();
    panel->incoming = {};
    panel->dropHover = false;
    ++panel->viewSerial;
    panel->tsacCache.reset();
    tsacFlush();
    stopPanelActivationCheck(w);
    stopWindowTracking(w);
    duringCleanup([] { finishDrag(); });
    stopPanelFrames();
    releasePreviousPage();
}
static void closePanel() {
    HWND w = panel->window;
    if (!w)
        return;
    if (panel->filtering || panel->choosing || panel->page || panel->incoming.token)
        panel->rendered = ~0u;
    panel->closing = true;
    syncOpenPlate();
    ShowWindow(w, SW_HIDE);
    stopPanelInteraction(w);
    showPanelContent();
    if (panel->tips)
        SendMessageW(panel->tips, TTM_POP, 0, 0);
    if (panel->registeredDropTarget)
        panel->registeredDropTarget->DragLeave();
    if (panel->nameEdit) {
        ShowWindow(panel->nameEdit, SW_HIDE);
        ShowWindow(panel->title, SW_SHOWNA);
    }
    panel->optionsOpen = false;
    panel->menuDismissed.reset();
    panel->returnPage = {};
    panel->filtering = panel->choosing = panel->browsing = false;
    if (panel->filter && GetWindowTextLengthW(panel->filter))
        SetWindowTextW(panel->filter, L"");
    panel->page = panel->wheel = panel->searchOrigin = 0;
    panel->selection.clear();
    ListView_SetItemState(panel->list, -1, 0, LVIS_SELECTED | LVIS_FOCUSED);
    panel->hot = -1;
    panel->hover = nullptr;
    panel->controls.clear();
    std::fill(panel->tiles.begin(), panel->tiles.end(), TileMotion{});
    panel->arrival.set(0);
    // These messages belong to the interaction that just ended. The HWND can
    // be shown for a different folder before the next message-loop iteration.
    MSG old{};
    while (PeekMessageW(&old, w, kOpenApp, kCheckActivation, PM_REMOVE)) {
    }
    panel->parkedWindow = std::exchange(panel->window, nullptr);
    panelLeftTaskbar();
}
static bool anchorScreenRect(HWND, FrameworkElement const&, RECT&);
static void rescalePanel(HWND w, UINT dpi) {
    if (!dpi || panel->window != w || dpi == panel->dpi) return;
    panel->dpi = dpi;
    panel->timingReadAt = 0;
    panel->rendered = ~0u;
    releasePreviousPage();
    if (panel->morphSurface) {
        panel->morph.set(1);
        releaseMorphSurface();
    }
    auto replace = [](HFONT& font, int size, int weight, PCWSTR face) {
        auto next = CreateFontW(-px(size), 0, 0, 0, weight, 0, 0, 0, DEFAULT_CHARSET, 0, 0,
                                CLEARTYPE_QUALITY, 0, face);
        if (!next) return;
        auto old = std::exchange(font, next);
        for (auto child = GetWindow(panel->window, GW_CHILD); child; child = GetWindow(child, GW_HWNDNEXT))
            if (old && (HFONT)SendMessageW(child, WM_GETFONT, 0, 0) == old)
                SendMessageW(child, WM_SETFONT, (WPARAM)next, FALSE);
        if (old) DeleteObject(old);
    };
    replace(panel->normalFont, 14, FW_NORMAL, L"Segoe UI Variable Text");
    replace(panel->captionFont, 12, FW_NORMAL, L"Segoe UI Variable Text");
    replace(panel->symbolFont, 16, FW_NORMAL, L"Segoe Fluent Icons");
    replace(panel->titleFont, 16, FW_SEMIBOLD, L"Segoe UI Variable Text");
    replace(panel->paperFont, 17, FW_NORMAL, L"Georgia");
    panel->iconSize = px(36);
    panel->lineHeight = px(16);
    if (HDC dc = GetDC(panel->list)) {
        auto old = SelectObject(dc, panel->normalFont);
        TEXTMETRICW tm{};
        if (GetTextMetricsW(dc, &tm))
            panel->lineHeight = std::max<int>(1, tm.tmHeight + tm.tmExternalLeading);
        if (old && old != HGDI_ERROR) SelectObject(dc, old);
        ReleaseDC(panel->list, dc);
    }
    panel->cellHeight = px(5) + panel->iconSize + px(5) + 2 * panel->lineHeight + px(9);
    panel->tsacCache.reset();
    ++panel->tsacIconGeneration;
    ListView_SetImageList(panel->list, nullptr, LVSIL_NORMAL);
    if (auto icons = std::exchange(panel->icons, nullptr)) ImageList_Destroy(icons);
    for (auto& icon : panel->glyphs) if (icon.handle) DestroyIcon(icon.handle);
    panel->glyphs.clear();
    panel->imageSlots.clear();
    panel->failedIcons.clear();
    if (ui && ui->primary) {
        GetWindowRect(ui->primary, &panel->bar);
        for (auto& t : ui->tiles)
            if (t.id == panel->folder && t.button.IsLoaded())
                duringCleanup([&]{ anchorScreenRect(ui->primary, t.button, panel->anchor); });
    }
    refreshPanel();
}
static LRESULT CALLBACK panelProc(HWND w, UINT msg, WPARAM wp, LPARAM lp) {
    try {
        if (panel && panel->parkedWindow == w) {
            if (msg == WM_DESTROY) {
                panel->window = std::exchange(panel->parkedWindow, nullptr);
            } else if (msg != kFilesDone && msg != kCatalogDone && msg != kChoicesDone) {
                if (msg == WM_THEMECHANGED || msg == WM_SYSCOLORCHANGE ||
                    msg == WM_DWMCOLORIZATIONCOLORCHANGED || msg == WM_SETTINGCHANGE ||
                    msg == WM_DISPLAYCHANGE || msg == WM_DPICHANGED ||
                    msg == WM_DWMCOMPOSITIONCHANGED || msg == kPanelEffectsChanged ||
                    msg == WM_POWERBROADCAST) {
                    panel->appearanceReady = false;
                    panel->rendered = ~0u;
                    panel->timingReadAt = 0;
                }
                if (msg == WM_CLOSE)
                    return 0;
                return DefWindowProcW(w, msg, wp, lp);
            }
        }
        switch (msg) {
            case kScanChoices:
                requestTaskbarChoices();
                return 0;
            case kFilesDone:
            case kChoicesDone:
            case kCatalogDone:
                workerFinished(msg);
                return 0;
            case kRunningReady:
                if (w == panel->window)
                    acceptWindowScan(wp);
                return 0;
            case kPanelFrame:
            case WM_TIMER:
                if (msg == kPanelFrame || wp == kFrameTimer) {
                    if (w != panel->window || !panel->frame ||
                        panel->fallbackTimer != (msg == WM_TIMER))
                        return 0;
                    tickPanel();
                    if (panel->window == w && panel->list) {
                        // Flush already dirty children together. Do not mark
                        // the whole window dirty again on a hover-only frame.
                        if (panel->systemBackdrop)
                            RedrawWindow(w, nullptr, nullptr, RDW_UPDATENOW | RDW_ALLCHILDREN);
                        else
                            UpdateWindow(panel->list);
                    }
                    return 0;
                }
                if (wp == kPanelActivationTimer) {
                    checkPanelActivation(w, true);
                    return 0;
                }
                if (wp == kRunningTimer) {
                    if (!panel->windowTimer)
                        return 0;
                    KillTimer(w, kRunningTimer);
                    panel->windowTimer = false;
                    requestWindowScan();
                    return 0;
                }
                break;
            case WM_MOUSEWHEEL:
            case WM_MOUSEHWHEEL:
                if (pageWheel(msg, wp))
                    return 0;
                break;
        case WM_DPICHANGED:
            if (w == panel->window && panel->list && panel->normalFont) {
                rescalePanel(w, HIWORD(wp));
                return 0;
            }
            break;
            case WM_DISPLAYCHANGE:
                panel->timingReadAt = 0;
                if (w == panel->window) syncFolderBar(folderOnTablet());
                PostMessageW(w, kPanelEffectsChanged, 0, 0);
                break;
            case WM_NCCALCSIZE:
                if (wp && lp && w == panel->window) {
                    auto& rects = reinterpret_cast<NCCALCSIZE_PARAMS*>(lp)->rgrc;
                    const RECT old = rects[2];
                    auto result = DefWindowProcW(w, msg, wp, lp);
                    const RECT next = rects[0];
                    RECT kept{};
                    if (next.left == old.left && next.right == old.right &&
                        next.bottom == old.bottom && next.top != old.top &&
                        IntersectRect(&kept, &next, &old)) {
                        // Preserve the already visible background at the same screen
                        // coordinates while the resize exposes pixels above it.
                        rects[1] = rects[2] = kept;
                        return WVR_VALIDRECTS;
                    }
                    return result;
                }
                break;
            case WM_WINDOWPOSCHANGED:
                if (w == panel->window && lp && panel->frameMonitor &&
                    !(reinterpret_cast<WINDOWPOS*>(lp)->flags & SWP_NOMOVE) &&
                    MonitorFromWindow(w, MONITOR_DEFAULTTONEAREST) !=
                        panel->frameMonitor)
                    panel->timingReadAt = 0;
                break;
            case WM_POWERBROADCAST:
                if (wp == PBT_APMPOWERSTATUSCHANGE || wp == PBT_POWERSETTINGCHANGE ||
                    wp == PBT_APMRESUMEAUTOMATIC || wp == PBT_APMRESUMESUSPEND) {
                    panel->timingReadAt = 0;
                    PostMessageW(w, kPanelEffectsChanged, 0, 0);
                }
                break;
            case WM_MENUSELECT:
                previewMenuChoice((HMENU)lp, LOWORD(wp), HIWORD(wp));
                break;
            case kPanelEffectsChanged:
            case WM_DWMCOMPOSITIONCHANGED:
            case WM_THEMECHANGED:
            case WM_SYSCOLORCHANGE:
            case WM_DWMCOLORIZATIONCOLORCHANGED:
            case WM_SETTINGCHANGE:
                if (panel->window == w) {
                    if (msg == WM_SETTINGCHANGE) syncFolderBar(folderOnTablet());
                    panel->canComposite = true;
                    try {
                        if (ui && ui->root)
                            panel->systemDark =
                                ui->root.ActualTheme() == X::ElementTheme::Dark;
                    } catch (...) {
                    }
                    if (panel->designMenu)
                        applyPanelStyle(panel->requestedStyle, true);
                    else
                        restorePanelStyle(true);
                }
                if (msg != WM_SETTINGCHANGE)
                    break;
                panel->timingReadAt = 0;
                if (panel->window == w) {
                    panel->motion = allowMotion();
                    if (!panel->motion)
                        stopExitFrames();
                    if (!panel->motion && panel->frame) {
                        hideContentShade();
                        if (panel->closing) {
                            closePanel();
                            return 0;
                        }
                        panel->reveal.set(1);
                        panel->morph.set(1);
                        panelPosition(motionTime());
                        panel->arrival.set(0);
                        for (auto& t : panel->tiles)
                            for (Ease* e : std::array<Ease*, 4>{
                                     &t.dx, &t.dy, &t.hover, &t.press})
                                e->set(e->end);
                        for (auto& c : panel->controls)
                            c.second.set(c.second.end);
                        InvalidateRect(panel->list, nullptr, FALSE);
                        tickPanel();
                    }
                }
                break;
            case WM_CTLCOLOREDIT: {
                auto dc = (HDC)wp;
                SetTextColor(dc, panel->foreground);
                SetBkColor(dc, panel->field);
                return (LRESULT)panel->searchBrush;
            }
            case WM_NOTIFY: {
                auto head = (NMHDR*)lp;
                if (panel->tips && head->hwndFrom == panel->tips &&
                    head->code == TTN_GETDISPINFOW) {
                    auto& tip = *reinterpret_cast<NMTTDISPINFOW*>(lp);
                    auto button = reinterpret_cast<HWND>(head->idFrom);
                    if (button == panel->back || button == panel->add || button == panel->more) {
                        GetWindowTextW(button, tip.szText,
                                       ARRAYSIZE(tip.szText));
                        tip.lpszText = tip.szText;
                    }
                    return 0;
                }
                if (head->hwndFrom != panel->list)
                    break;
                if (head->code == LVN_GETDISPINFOW) {
                    auto& info = *(NMLVDISPINFOW*)lp;
                    if (info.item.mask & LVIF_IMAGE)
                        info.item.iImage =
                            appImage(firstItem() + info.item.iItem);
                    return 0;
                }
                break;
            }
            case WM_ERASEBKGND:
                return 1;
            case WM_PAINT: {
                PAINTSTRUCT ps{};
                HDC dc = BeginPaint(w, &ps);
                const bool painted = panel->systemBackdrop &&
                    ((!panel->choosing && !panel->filtering)
                        ? clearPanelSurface(dc, ps.rcPaint)
                        : paintAcrylicContent(dc, ps.rcPaint, [&](HDC dst, HBRUSH matte) {
                              paintPanelFace(dst, ps.rcPaint, matte);
                          }, panel->foregroundOpacity));
                if (!painted) {
                    if (panel->systemBackdrop)
                        fallbackToSolid();
                    paintPanelFace(dc, ps.rcPaint);
                }
                EndPaint(w, &ps);
                return 0;
            }
            case WM_CTLCOLORBTN:
                // Changes to the caption (Add apps / From file) and focus
                // can trigger a native background fill outside WM_PAINT.
                if (isPanelCommandButton(reinterpret_cast<HWND>(lp))) {
                    auto dc = reinterpret_cast<HDC>(wp);
                    SetBkMode(dc, TRANSPARENT);
                    SetTextColor(dc, panel->foreground);
                    return reinterpret_cast<LRESULT>(GetStockObject(NULL_BRUSH));
                }
                break;
            case WM_CTLCOLORSTATIC: {
                auto dc = reinterpret_cast<HDC>(wp);
                SetTextColor(dc, panel->foreground);
                SetBkMode(dc, TRANSPARENT);
                return (LRESULT)panel->background;
            }
            case WM_DRAWITEM: {
                const auto& item = *reinterpret_cast<DRAWITEMSTRUCT*>(lp);
                // Immediate redraws on native state changes must use the
                // same final-pixel path as the animation's WM_PAINT.
                if (item.CtlType == ODT_BUTTON && isPanelCommandButton(item.hwndItem)) {
                    presentCommandButton(item);
                    return TRUE;
                }
                if (panel->systemBackdrop && WindowFromDC(item.hDC)) {
                    if (item.hwndItem == panel->contentCover) {
                        if (clearPanelSurface(item.hDC, item.rcItem))
                            return TRUE;
                    } else if (paintAcrylicContent(item.hDC, item.rcItem, [&](HDC dst, HBRUSH matte) {
                            auto copy = item;
                            copy.hDC = dst;
                            drawCommand(copy, matte);
                        }, panel->foregroundOpacity))
                        return TRUE;
                    fallbackToSolid();
                }
                if (item.hwndItem == panel->contentCover)
                    paintBackdrop(item.hDC, item.hwndItem, item.rcItem);
                else
                    drawCommand(item, panel->printMatte);
                return TRUE;
            }
            case WM_ACTIVATE:
                if (panel->window != w)
                    break;
                if (LOWORD(wp) != WA_INACTIVE) {
                    stopPanelActivationCheck(w);
                    break;
                }
                if (!panel->browsing && !panel->closing) {
                    POINT p{};
                    GetCursorPos(&p);
                    if (!(isIn(panel->anchor, p) && primaryMouseDown()))
                        PostMessageW(w, kCheckActivation, 0, 0);
                }
                break;
            case kCheckActivation:
                if (wp && panel->window == w && !panel->closing &&
                    shellFileWindow(GetForegroundWindow(), true))
                    if (SetForegroundWindow(w))
                        SetFocus(panel->apps.empty() ? panel->add : panel->list);
                checkPanelActivation(w, false);
                return 0;
            case kClosePanel:
            case WM_CLOSE:
                dismissPanel();
                return 0;
            case WM_APPCOMMAND:
                if (GET_APPCOMMAND_LPARAM(lp) == APPCOMMAND_BROWSER_BACKWARD && navigateBack())
                    return TRUE;
                break;
            case WM_SYSKEYDOWN:
                if (wp == VK_LEFT && (lp & (1L << 29)) && navigateBack()) return 0;
                break;
            case WM_XBUTTONUP:
                if (GET_XBUTTON_WPARAM(wp) == XBUTTON1 && navigateBack()) return TRUE;
                break;
            case WM_KEYDOWN:
                if ((wp == VK_BROWSER_BACK || wp == VK_ESCAPE) && navigateBack()) return 0;
                if (wp == VK_ESCAPE) {
                    dismissPanel();
                    return 0;
                }
                break;
            case kOpenApp:
                if (GetKeyState(VK_CONTROL) & 0x8000)
                    return 0;
                if (!panel->incoming.token && !panel->closing &&
                    panel->rendered == revision &&
                    static_cast<unsigned>(lp) == panel->viewSerial &&
                    validIndex((int)wp, panel->apps.size())) {
                    auto a = panel->apps[wp];
                    if (panel->choosing) {
                        auto id = panel->folder;
                        if (editMove([&](Model& m) { transfer(m, id, a); }) &&
                            panel->window) {
                            fadeDepartingPage();
                            panel->returnPage = {};
                            panel->choosing = false;
                            panel->page = 0;
                            refreshPanel();
                            if (panel->window == w) SetFocus(panel->list);
                            auto f = std::find_if(
                                panel->apps.begin(), panel->apps.end(),
                                [&](auto& x) { return sameApp(a, x); });
                            if (f != panel->apps.end())
                                changePage(int(f - panel->apps.begin()) /
                                           panel->capacity);
                        }
                        return 0;
                    }
                    if (preferOpenWindow) {
                        if (requestWindowScan(true)) {
                            panel->pendingClick = std::move(a);
                            panel->clickSerial = panel->viewSerial;
                        }
                    } else
                        openFromFolder(a, {});
                }
                return 0;
            case WM_COMMAND:
                if (panel->closing)
                    return 0;
                if (LOWORD(wp) == kTitle && HIWORD(wp) == STN_CLICKED) {
                    beginRename();
                    return 0;
                }
                if (LOWORD(wp) == kNameEdit && HIWORD(wp) == EN_KILLFOCUS) {
                    endRename(true, false);
                    return 0;
                }
                if (HIWORD(wp) == BN_CLICKED &&
                    (LOWORD(wp) == kPrev || LOWORD(wp) == kNext)) {
                    changePage(panel->page + (LOWORD(wp) == kNext ? 1 : -1));
                    return 0;
                }
                if (LOWORD(wp) == kFilter &&
                    (HIWORD(wp) == EN_SETFOCUS || HIWORD(wp) == EN_KILLFOCUS)) {
                    InvalidateRect(w, &panel->searchRect, FALSE);
                    return 0;
                }
                if (LOWORD(wp) == kFilter && HIWORD(wp) == EN_CHANGE &&
                    (panel->choosing || panel->filtering)) {
                    clearPanelSelection();
                    panel->page = 0;
                    panel->wheel = 0;
                    refreshPanel();
                    return 0;
                }
                if (LOWORD(wp) == kLens && HIWORD(wp) == BN_CLICKED) {
                    SetFocus(panel->filter);
                    return 0;
                }
                if (HIWORD(wp) == BN_CLICKED && LOWORD(wp) == kAdd) {
                    if (panel->choosing) {
                        if (browse(panel->folder, controller ? controller : w,
                                   panel->anchor)) {
                            panel->browsing = true;
                            ShowWindow(w, SW_HIDE);
                            showPanelContent();
                            if (panel->reveal.duration || panel->morph.duration) {
                                // Return from the picker to the fully open chooser even
                                // if Browse was clicked during its first resize.
                                panel->reveal.set(1);
                                panel->morph.set(1);
                                panelPosition(motionTime());
                            }
                        }
                    } else
                        beginAdding(panel->folder);
                    return 0;
                }
                if (HIWORD(wp) == BN_CLICKED && LOWORD(wp) == kBack) {
                    navigateBack();
                    return 0;
                }
                if (HIWORD(wp) == BN_CLICKED && LOWORD(wp) == kMore) {
                    toggleOptions(panel->folder);
                    return 0;
                }
                break;
            case WM_CONTEXTMENU:
                if (!panel->choosing &&
                    reinterpret_cast<HWND>(wp) == panel->list) {
                    POINT pt{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
                    int i;
                    if (pt.x == -1 && pt.y == -1) {
                        i = selectedApp();
                        RECT icon{};
                        if (i < 0 ||
                            !ListView_GetItemRect(panel->list, i - firstItem(),
                                                  &icon, LVIR_ICON))
                            return 0;
                        pt = {(icon.left + icon.right) / 2, icon.bottom};
                        ClientToScreen(panel->list, &pt);
                    } else {
                        auto client = pt;
                        ScreenToClient(panel->list, &client);
                        i = hitApp(client);
                    }
                    if (validIndex(i, panel->apps.size()))
                        appMenu(panel->folder, panel->apps[i], &pt);
                    return 0;
                }
                break;
            case WM_DESTROY:
                panelLeftTaskbar();
                panel->effectsChanged.revoke();
                panel->effects = nullptr;
                stopPanelInteraction(w);
                if (auto shade = std::exchange(panel->contentShade, nullptr))
                    DestroyWindow(shade);
                if (panel->registeredDropTarget) {
                    RevokeDragDrop(w);
                    if (stopping)
                        CoDisconnectObject(panel->registeredDropTarget.get(), 0);
                    panel->registeredDropTarget = nullptr;
                    OleUninitialize();
                }
                if (panel->frameWait) {
                    CloseThreadpoolWait(panel->frameWait);
                    panel->frameWait = nullptr;
                }
                if (panel->frameTimer) {
                    CloseHandle(panel->frameTimer);
                    panel->frameTimer = nullptr;
                }
                for (const auto& icon : panel->glyphs)
                    if (icon.handle)
                        DestroyIcon(icon.handle);
                if (panel->paintRegion)
                    DeleteObject(panel->paintRegion);
                if (panel->buffer) {
                    if (panel->stockBitmap)
                        SelectObject(panel->buffer, panel->stockBitmap);
                    if (panel->bitmap)
                        DeleteObject(panel->bitmap);
                    DeleteDC(panel->buffer);
                }
                if (panel->searchBrush)
                    DeleteObject(panel->searchBrush);
                if (panel->list && IsWindow(panel->list))
                    ListView_SetImageList(panel->list, nullptr, LVSIL_NORMAL);
                if (panel->icons) {
                    ImageList_Destroy(panel->icons);
                    panel->icons = nullptr;
                }
                return 0;
            case WM_NCDESTROY:
                if (panel->bufferedPaint)
                    BufferedPaintUnInit();
                if (panel->symbolFont) DeleteObject(panel->symbolFont);
                if (panel->captionFont) DeleteObject(panel->captionFont);
                if (panel->paperFont)
                    DeleteObject(panel->paperFont);
                if (panel->background)
                    DeleteObject(panel->background);
                if (panel->normalFont)
                    DeleteObject(panel->normalFont);
                if (panel->titleFont)
                    DeleteObject(panel->titleFont);
                *panel = FolderPanel{};
                panelLeftTaskbar();
                syncOpenPlate();
                break;
        }
    } catch (...) {
        Wh_Log(L"Folder panel error: %08X", winrt::to_hresult());
    }
    return DefWindowProcW(w, msg, wp, lp);
}
static bool createPanel(HWND owner, RECT anchor) {
    WNDCLASSW wc{};
    wc.lpfnWndProc = panelProc;
    wc.hInstance = moduleInstance();
    wc.lpszClassName = kPanelClass;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    if (!RegisterClassW(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
        return false;
    INITCOMMONCONTROLSEX init{sizeof(init), ICC_LISTVIEW_CLASSES};
    if (!InitCommonControlsEx(&init))
        return false;
    panel->window =
        CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST, kPanelClass, L"",
                        WS_POPUP | WS_CLIPCHILDREN, anchor.left, anchor.top, 1,
                        1, owner, nullptr, moduleInstance(), nullptr);
    if (!panel->window)
        return false;
    panel->dpi = GetDpiForWindow(owner ? owner : panel->window);
    if (!panel->dpi)
        panel->dpi = 96;
    panel->bufferedPaint = SUCCEEDED(BufferedPaintInit());
    observePanelEffects(panel->window);
    restorePanelStyle();
    if (!panel->appearanceReady)
        return false;
    panel->normalFont =
        CreateFontW(-px(14), 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0,
                    CLEARTYPE_QUALITY, 0, L"Segoe UI Variable Text");
    panel->titleFont =
        CreateFontW(-px(16), 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET, 0,
                    0, CLEARTYPE_QUALITY, 0, L"Segoe UI Variable Text");
    panel->paperFont =
        CreateFontW(-px(17), 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0,
                    CLEARTYPE_QUALITY, 0, L"Georgia");
    panel->symbolFont = CreateFontW(-px(16), 0, 0, 0, FW_NORMAL, 0, 0, 0,
        DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe Fluent Icons");
    panel->captionFont = CreateFontW(-px(12), 0, 0, 0, FW_NORMAL, 0, 0, 0,
        DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI Variable Text");
    panel->back = part(L"BUTTON", uiText(UiString::Back), WS_TABSTOP | BS_OWNERDRAW, kBack, false);
    panel->title = part(L"STATIC", L"", SS_OWNERDRAW | SS_NOTIFY, kTitle);
    panel->more = part(L"BUTTON", L"⋯", WS_TABSTOP | BS_OWNERDRAW, kMore);
    panel->empty = part(L"STATIC", uiText(UiString::Empty),
                       SS_OWNERDRAW, 0);
    panel->list =
        part(WC_LISTVIEWW, uiText(UiString::Apps),
             WS_TABSTOP | LVS_ICON | LVS_NOSCROLL | LVS_NOLABELWRAP |
                 LVS_SINGLESEL | LVS_SHOWSELALWAYS | LVS_SHAREIMAGELISTS,
             kApps);
    panel->add = part(L"BUTTON", uiText(UiString::AddAppsMenu),
                     WS_TABSTOP | BS_OWNERDRAW, kAdd);
    if (!panel->back || !panel->list || !panel->title || !panel->add || !panel->more ||
        !panel->empty)
        return false;
    panel->tips =
        CreateWindowExW(WS_EX_TOPMOST, TOOLTIPS_CLASSW, nullptr,
                        WS_POPUP | TTS_ALWAYSTIP | TTS_NOPREFIX, 0, 0, 0, 0,
                        panel->window, nullptr, moduleInstance(), nullptr);
    if (panel->tips)
        for (HWND button : {panel->add, panel->more, panel->back}) {
            TOOLINFOW ti{sizeof(ti)};
            ti.uFlags = TTF_IDISHWND | TTF_SUBCLASS;
            ti.hwnd = panel->window;
            ti.uId = (UINT_PTR)button;
            ti.lpszText = LPSTR_TEXTCALLBACKW;
            SendMessageW(panel->tips, TTM_ADDTOOLW, 0, (LPARAM)&ti);
        }
    for (auto h : {panel->back, panel->add, panel->more, panel->list})
        if (!wirePanelChild(h))
            return false;
    panel->lineHeight = px(16);
    if (HDC dc = GetDC(panel->list)) {
        auto before = SelectObject(dc, panel->normalFont);
        TEXTMETRICW tm{};
        if (GetTextMetricsW(dc, &tm))
            panel->lineHeight = std::max<int>(1, tm.tmHeight + tm.tmExternalLeading);
        if (before && before != HGDI_ERROR)
            SelectObject(dc, before);
        ReleaseDC(panel->list, dc);
    }
    panel->iconSize = px(36);
    panel->cellHeight = px(5) + panel->iconSize + px(5) + 2 * panel->lineHeight + px(9);
    SendMessageW(panel->empty, WM_SETFONT, (WPARAM)panel->normalFont, TRUE);
    SendMessageW(panel->title, WM_SETFONT, (WPARAM)panel->titleFont, TRUE);
    ListView_SetExtendedListViewStyle(panel->list, LVS_EX_DOUBLEBUFFER);
    ListView_SetBkColor(panel->list, panel->surface);
    ListView_SetTextBkColor(panel->list, CLR_NONE);
    ListView_SetTextColor(panel->list, panel->foreground);
    ensureSearchControls();
    registerPanelDrop(panel->window);
    return true;
}
static void openPanel(wstring id,
                      RECT anchor,
                      RECT bar,
                      HWND owner,
                      bool dark,
                      bool forDrop = false) {
    if (stopping || !lookup(groups, id))
        return;
    if (panel->window) {
        if (panel->folder == id) {
            if (panel->closing)
                revealPanel();
            else if (!forDrop)
                dismissPanel();
            return;
        }
        closePanel();
    }
    HWND parked = panel->parkedWindow;
    if (parked && (panel->morphSurface || GetWindow(parked, GW_OWNER) != owner ||
                   GetDpiForWindow(owner ? owner : parked) != panel->dpi))
        destroyPanel();

    MONITORINFO mi{sizeof(mi)};
    const bool sameLayout = panel->parkedWindow && panel->folder == id &&
        panel->rendered == revision &&
        GetMonitorInfoW(MonitorFromRect(&anchor, MONITOR_DEFAULTTONEAREST), &mi) &&
        EqualRect(&mi.rcWork, &panel->layoutWork) &&
        panel->anchor.top == anchor.top && panel->anchor.bottom == anchor.bottom &&
        panel->bar.top == bar.top && panel->bar.bottom == bar.bottom;
    const bool themeChanged = panel->systemDark != dark;
    if (panel->parkedWindow) {
        panel->failedIcons.clear();
        panel->pinnedIcons.reset();
    }
    panel->folder = std::move(id);
    panel->anchor = anchor;
    panel->bar = bar;
    panel->systemDark = dark;
    panel->closing = false;
    panel->motion = allowMotion();
    panel->heldRevealShift = 0;
    panel->reveal.set(panel->motion ? 0 : 1);
    if (panel->parkedWindow) {
        panel->window = std::exchange(panel->parkedWindow, nullptr);
        // Recover from a transient paint failure, including when Explorer
        // reused the same HWND without sending a settings notification.
        panel->canComposite = true;
        restorePanelStyle(themeChanged ||
            panel->systemBackdrop != canUseBackdrop(panel->shownStyle,
                panel->highContrast, windowsMaterial.load()));
    } else if (!createPanel(owner, anchor)) {
        destroyPanel();
        return;
    }
    if (sameLayout) {
        const RECT old = panel->rest;
        panel->rest = placePanel(mi.rcWork, bar, anchor, old.right - old.left,
                                 old.bottom - old.top, px(8));
        updateWindowTracking(!panel->apps.empty());
    } else {
        refreshPanel();
        if (!panel->window)
            return;
    }
    layered(panel->motion);
    // A normal open reveals the tiles with the window. Drag-hover keeps its staged preview.
    if (forDrop && panel->motion && !coverPanelContent(panel->rest, panel->rest))
        panel->reveal.set(1);
    panelPosition(motionTime());
    panel->arrival.set(0);
    panel->slide = 0;
    ShowWindow(panel->window, forDrop ? SW_SHOWNOACTIVATE : SW_SHOW);
    RedrawWindow(panel->window, nullptr, nullptr,
                 RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_UPDATENOW);
    revealPanel(!forDrop);
    if (!forDrop) {
        SetForegroundWindow(panel->window);
        SetFocus(panel->apps.empty() ? panel->add : panel->list);
    }
}
static HWND xamlClient(HWND owner) {
    auto bridge = FindWindowExW(owner, nullptr, L"Windows.UI.Composition.DesktopWindowContentBridge", nullptr);
    return bridge ? bridge : owner;
}
static bool anchorScreenRect(HWND owner,
                             FrameworkElement const& anchor,
                             RECT& rect) {
    if (auto root = anchor ? anchor.XamlRoot() : nullptr) {
        auto host = root.Content().try_as<FrameworkElement>();
        if (host) {
            auto size = anchor.ActualSize();
            auto box = anchor.TransformToVisual(host).TransformBounds(
                {0, 0, size.x, size.y});
            double scale = root.RasterizationScale();
            POINT start{};
            if (ClientToScreen(xamlClient(owner), &start)) {
                rect = {start.x + lround(box.X * scale),
                        start.y + lround(box.Y * scale),
                        start.x + lround((box.X + box.Width) * scale),
                        start.y + lround((box.Y + box.Height) * scale)};
                return !IsRectEmpty(&rect);
            }
        }
    }
    return false;
}
static void displayFolder(const wstring& dest,
                          FrameworkElement const& anchor,
                          bool forDrop) {
    if (!isPrimaryRoot(ui->frame) || (anchor && !isPrimaryRoot(anchor)))
        return;
    HWND owner = ui->primary;
    RECT bar{};
    if (!GetWindowRect(owner, &bar))
        return;
    LONG middle = bar.left + (bar.right - bar.left) / 2;
    RECT rect{middle - 1, bar.top, middle + 1, bar.bottom};
    anchorScreenRect(owner, anchor, rect);
    OpeningFolderBar transition;
    openPanel(dest, rect, bar, owner,
              !anchor || anchor.ActualTheme() == X::ElementTheme::Dark,
              forDrop);
}
static void showFolder(const wstring& dest, FrameworkElement const& anchor) {
    displayFolder(dest, anchor, false);
}
struct IconHover {
    wstring folder;
    FrameworkElement anchor{nullptr};
    Drops storage{nullptr};
    std::vector<App> apps;
    uint64_t token{};
    bool leaving = false, opened = false, ready = false,
         fileTarget = false;
};
[[clang::no_destroy]] static std::optional<IconHover> iconHover;
static void resetIconHover(bool committed = false) {
    if (controller)
        KillTimer(controller, kIconHoverTimer);
    auto hover = std::exchange(*iconHover, IconHover{});
    if (!committed)
        clearIncoming(hover.token);
    if (!committed && hover.opened && panel->window &&
        panel->folder == hover.folder && !panel->dropHover)
        PostMessageW(panel->window, kCheckActivation, 0, 0);
}
static void leaveIcon(const wstring& folder) {
    if (iconHover->folder != folder)
        return;
    if (!iconHover->opened && !iconHover->token) {
        resetIconHover();
        return;
    }
    iconHover->leaving = true;
    // Bridge the small gap between the taskbar button and the popup's OLE
    // target.
    if (!SetTimer(controller, kIconHoverTimer, 140, nullptr))
        resetIconHover();
}
static void previewIconDrop() {
    KillTimer(controller, kIconHoverTimer);
    if (iconHover->leaving) {
        resetIconHover();
        return;
    }
    if (iconHover->ready || iconHover->folder.empty() || !iconHover->anchor)
        return;
    if (!iconHover->fileTarget || iconHover->apps.empty()) {
        if (!iconHover->storage)
            return;
        auto status = iconHover->storage.Status();
        if (status == F::AsyncStatus::Started) {
            if (!SetTimer(controller, kIconHoverTimer, 55, nullptr))
                resetIconHover();
            return;
        }
        if (status != F::AsyncStatus::Completed)
            return;
        for (auto item : iconHover->storage.GetResults()) {
            if (item.IsOfType(W::Storage::StorageItemTypes::File))
                if (auto app = droppedShortcut(wstring(item.Path())))
                    iconHover->apps.push_back(std::move(*app));
        }
    }
    iconHover->ready = true;
    if (iconHover->apps.empty())
        return;
    iconHover->opened = !panel->window || panel->folder != iconHover->folder;
    displayFolder(iconHover->folder, iconHover->anchor, true);
    if (panel->window && panel->folder == iconHover->folder) {
        POINT screen{};
        GetCursorPos(&screen);
        iconHover->token = beginIncoming(iconHover->apps, screen, true);
    }
}
static void hoverShortcut(const wstring& folder,
                          FrameworkElement const& anchor,
                          const Data::DataPackageView& view) {
    if (iconHover->folder != folder) {
        resetIconHover();
        iconHover->folder = folder;
        iconHover->anchor = anchor;
        iconHover->storage = view.GetStorageItemsAsync();
        if (!SetTimer(controller, kIconHoverTimer, 330, nullptr))
            resetIconHover();
    } else if (iconHover->leaving) {
        iconHover->leaving = false;
        KillTimer(controller, kIconHoverTimer);
    }
}
// A folder has its own OLE drop window for this file drag. When the pointer
// crosses onto it Windows ends the previous taskbar target's insertion preview.
static constexpr wchar_t kFileSurfaceClass[] = L"TaskbarFolders.FileDrop";
struct FileDropWindow {
    HWND window;
    wstring folder;
    com_ptr<IDropTarget> target;
    winrt::weak_ref<FrameworkElement> anchor;
    RECT bounds;
};
[[clang::no_destroy]] static std::optional<std::vector<FileDropWindow>> fileWindows;
[[clang::no_destroy]] static Data::DataPackageView filePackage{nullptr};
static double fileLayoutAfter = 0, fileReleasedAt = 0;
static bool fileDropFinished = false;
static void finishFileGesture() {
    // Release the OLE windows on the next message, after Drop returns to
    // Windows.
    if (fileDragActive && !std::exchange(fileDropFinished, true) && controller)
        PostMessageW(controller, WM_TIMER, kFileSurfaceTimer, 0);
}
static void resetFileWindows() {
    if (controller)
        KillTimer(controller, kFileSurfaceTimer);
    auto old = std::exchange(*fileWindows, {});
    filePackage = nullptr;
    fileDropFinished = false;
    fileReleasedAt = 0;
    fileDataIdentity = nullptr;
    std::vector<App>{}.swap(fileDataApps);
    for (auto& entry : old) {
        RevokeDragDrop(entry.window);
        if (stopping)
            CoDisconnectObject(entry.target.get(), 0);
        entry.target = nullptr;
        DestroyWindow(entry.window);
        OleUninitialize();
    }
    if (std::exchange(fileDragActive, false)) {
        fileLayoutAfter = motionTime() + 140;
        requestLayout();
    }
}
static DWORD fileEffect(DWORD offered) {
    if (offered & DROPEFFECT_COPY)
        return DROPEFFECT_COPY;
    return offered & DROPEFFECT_LINK;
}
struct IconFileTarget
    : winrt::implements<IconFileTarget, IDropTarget, winrt::non_agile> {
    wstring folder;
    std::vector<App> items;
    Drops storage{nullptr};
    bool entered = false;
    bool current() const {
        return entered && !stopping && iconHover && iconHover->fileTarget &&
               iconHover->folder == folder;
    }
    bool targetAt(POINTL point) {
        if (!entered || stopping || !ui->root || ui->rootDetached)
            return false;
        FrameworkElement anchor{nullptr};
        auto id = dropFolderAt({point.x, point.y}, &anchor);
        if (id.empty() || !lookup(groups, id)) {
            if (current() && !iconHover->leaving)
                leaveIcon(folder);
            return false;
        }
        if (current() && folder == id && !iconHover->leaving)
            return true;
        resetIconHover();
        folder = std::move(id);
        iconHover->folder = folder;
        iconHover->anchor = anchor;
        iconHover->fileTarget = true;
        iconHover->apps = items;
        iconHover->storage = storage;
        SetTimer(controller, kIconHoverTimer, 330, nullptr);
        return true;
    }
    HRESULT STDMETHODCALLTYPE DragEnter(IDataObject* data,
                                        DWORD,
                                        POINTL point,
                                        DWORD* effect) noexcept final {
        if (!effect)
            return E_POINTER;
        DWORD allowed = fileEffect(*effect);
        *effect = DROPEFFECT_NONE;
        try {
            if (stopping || !allowed || nativeAppPointerActive())
                return S_OK;
            folder.clear();
            items = PanelDropTarget::readItems(data);
            storage = nullptr;
            if (items.empty() && filePackage) {
                auto format = PanelDropTarget::fileFormat();
                if (!data || FAILED(data->QueryGetData(&format)))
                    storage = filePackage.GetStorageItemsAsync();
            }
            if (items.empty() && !storage)
                return S_OK;
            entered = true;
            if (targetAt(point))
                *effect = allowed;
        } catch (...) {
            DragLeave();
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE DragOver(DWORD,
                                       POINTL point,
                                       DWORD* effect) noexcept final {
        if (!effect)
            return E_POINTER;
        const auto allowed = fileEffect(*effect);
        *effect = DROPEFFECT_NONE;
        try {
            if (allowed && targetAt(point))
                *effect = allowed;
        } catch (...) {
            DragLeave();
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE DragLeave() noexcept final {
        try {
            if (current())
                leaveIcon(folder);
        } catch (...) {
        }
        if (entered && !stopping && fileDragActive && controller && !primaryMouseDown())
            PostMessageW(controller, WM_TIMER, kFileSurfaceTimer, 0);
        entered = false;
        items.clear();
        storage = nullptr;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Drop(IDataObject*,
                                   DWORD,
                                   POINTL point,
                                   DWORD* effect) noexcept final {
        if (!effect)
            return E_POINTER;
        DWORD allowed = fileEffect(*effect);
        *effect = DROPEFFECT_NONE;
        try {
            if (allowed && targetAt(point)) {
                DropJob job{folder};
                job.before = incomingAnchor(iconHover->token);
                job.previewToken = iconHover->token;
                if (!iconHover->apps.empty())
                    job.apps = std::move(iconHover->apps);
                else
                    job.storage = iconHover->storage;
                bool queued = (!job.apps.empty() || job.storage) &&
                              queueDrop(std::move(job));
                resetIconHover(queued);
                if (queued)
                    *effect = allowed;
            } else if (current())
                resetIconHover();
        } catch (...) {
            DragLeave();
        }
        entered = false;
        items.clear();
        storage = nullptr;
        finishFileGesture();
        return S_OK;
    }
};
static bool registerFileWindow(HWND owner,
                               const RECT& r,
                               const wstring& id,
                               FrameworkElement const& element) {
    if (std::any_of(fileWindows->begin(), fileWindows->end(),
                    [&](const auto& v) { return v.folder == id; }))
        return true;
    if (IsRectEmpty(&r))
        return false;
    auto target = winrt::make_self<IconFileTarget>();
    WNDCLASSW wc{};
    wc.hInstance = moduleInstance();
    wc.lpszClassName = kFileSurfaceClass;
    wc.lpfnWndProc = DefWindowProcW;
    if (!RegisterClassW(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
        return false;
    FileDropWindow entry{nullptr, id, target.as<IDropTarget>(), winrt::make_weak(element), r};
    fileWindows->reserve(fileWindows->size() + 1);
    if (FAILED(OleInitialize(nullptr)))
        return false;
    auto w = CreateWindowExW(
        WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_LAYERED,
        kFileSurfaceClass, L"", WS_POPUP, r.left, r.top, r.right - r.left,
        r.bottom - r.top, owner, nullptr, wc.hInstance, nullptr);
    if (!w || !SetLayeredWindowAttributes(w, 0, 1, LWA_ALPHA) ||
        FAILED(RegisterDragDrop(w, target.get()))) {
        if (w)
            DestroyWindow(w);
        OleUninitialize();
        return false;
    }
    entry.window = w;
    fileWindows->push_back(std::move(entry));
    ShowWindow(w, SW_SHOWNOACTIVATE);
    return true;
}
static void prepareFileWindows(const Data::DataPackageView& view);
static void checkFileWindows() {
    if (!fileDragActive)
        return;
    if (fileDropFinished) {
        resetFileWindows();
        return;
    }
    POINT p{};
    RECT r{};
    auto bar = tray();
    if (GetCursorPos(&p) && GetWindowRect(bar, &r) && isIn(r, p)) {
        if (primaryMouseDown()) {
            fileReleasedAt = 0;
            // The shell can move or resize buttons after this OLE drag entered.
            for (auto& entry : *fileWindows) {
                RECT visual{}, bounds{};
                auto anchor = entry.anchor.get();
                if (anchor && anchor.IsLoaded() && anchor.Visibility() == X::Visibility::Visible &&
                    anchorScreenRect(bar, anchor, visual))
                    IntersectRect(&bounds, &visual, &r);
                if (EqualRect(&entry.bounds, &bounds))
                    continue;
                const bool hidden = IsRectEmpty(&bounds);
                const UINT flags = SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOOWNERZORDER |
                    (hidden ? SWP_HIDEWINDOW | SWP_NOMOVE | SWP_NOSIZE : SWP_SHOWWINDOW);
                if (SetWindowPos(entry.window, nullptr, bounds.left, bounds.top,
                                 bounds.right - bounds.left, bounds.bottom - bounds.top, flags))
                    entry.bounds = bounds;
            }
            return;
        }
        // A timer may run after the physical release but before OLE dispatches
        // Drop.
        if (iconHover->fileTarget && !iconHover->leaving) {
            auto now = motionTime();
            if (!fileReleasedAt)
                fileReleasedAt = now;
            if (now - fileReleasedAt < 350)
                return;
        }
    }
    if (iconHover->fileTarget && !iconHover->leaving)
        leaveIcon(iconHover->folder);
    resetFileWindows();
}
static void shortcutDrop(const wstring& folder,
                         FrameworkElement const& anchor,
                         X::DragEventArgs const& e,
                         bool received) {
    if (stopping || !lookup(groups, folder))
        return;
    using Operation = Data::DataPackageOperation;
    auto allowed = e.AllowedOperations();
    auto operation = Operation::None;
    if ((allowed & Operation::Copy) != Operation::None)
        operation = Operation::Copy;
    else if ((allowed & Operation::Link) != Operation::None)
        operation = Operation::Link;
    if (operation == Operation::None || !controller || nativeAppPointerActive())
        return;
    auto view = e.DataView();
    if (!view.Contains(Data::StandardDataFormats::StorageItems()))
        return;
    if (!received)
        prepareFileWindows(view);
    e.Handled(true);
    {
        if (!received) {
            if (!iconHover->fileTarget)
                hoverShortcut(folder, anchor, view);
        } else {
            DropJob job{folder};
            if (iconHover->folder == folder) {
                if (iconHover->ready || !iconHover->apps.empty())
                    job.apps = std::move(iconHover->apps);
                else
                    job.storage = iconHover->storage;
                job.before = incomingAnchor(iconHover->token);
                job.previewToken = iconHover->token;
            } else
                job.storage = view.GetStorageItemsAsync();
            bool queued =
                (job.storage || !job.apps.empty()) && queueDrop(std::move(job));
            resetIconHover(queued);
            if (!queued)
                operation = Operation::None;
        }
    }
    e.AcceptedOperation(operation);
    if (received)
        finishFileGesture();
}
static bool suppressFolderClick(const wstring& id);
struct TaskbarFolderMenu {
    C::MenuFlyout flyout{nullptr};
    winrt::event_token closed{};
    std::vector<std::function<void()>> handlers;
};
[[clang::no_destroy]] static std::optional<TaskbarFolderMenu> folderMenu;
static void closeTaskbarFolderMenu(bool hide = true) {
    auto old = std::exchange(*folderMenu, TaskbarFolderMenu{});
    if (!old.flyout)
        return;
    if (old.closed.value)
        try {
            old.flyout.Closed(old.closed);
        } catch (...) {
        }
    off(old.handlers);
    if (hide)
        try {
            old.flyout.Hide();
        } catch (...) {
        }
}
static void fillTaskbarFolderMenu(TaskbarFolderMenu& menu,
                                  const AppFolder& folder) {
    auto items = menu.flyout.Items();
    C::MenuFlyoutSubItem more{nullptr};
    size_t apps = 0;
    for (auto& action : taskbarFolderActions(folder)) {
        auto rows = items;
        if (action.kind == FolderAction::Launch) {
            if (!apps)
                items.Append(C::MenuFlyoutSeparator());
            if (++apps > 5) {
                if (!more) {
                    more = C::MenuFlyoutSubItem();
                    more.Text(uiText(UiString::MoreApps));
                    more.Icon(C::SymbolIcon(C::Symbol::AllApps));
                    items.Append(more);
                }
                rows = more.Items();
            }
        } else if (action.kind == FolderAction::Add ||
                   action.kind == FolderAction::Remove)
            items.Append(C::MenuFlyoutSeparator());
        C::MenuFlyoutItem row;
        row.Text(action.label);
        row.Icon(C::SymbolIcon(menuSymbol(action.kind)));
        auto token = row.Click([action = std::move(action)](auto&&, auto&&) {
            try {
                if (!stopping)
                    runFolderAction(action);
            } catch (...) {
                Wh_Log(L"Folder menu action failed.");
            }
        });
        menu.handlers.push_back([w = winrt::make_weak(row), token] {
            if (auto row = w.get())
                row.Click(token);
        });
        rows.Append(row);
    }
}
static bool showTaskbarFolderMenu(const wstring& id,
                                  FrameworkElement const& anchor) {
    auto* folder = lookup(groups, id);
    if (!folder || !anchor || !anchor.XamlRoot() || stopping)
        return false;
    try {
        closeTaskbarFolderMenu();
        auto flyout = folderMenu->flyout = C::MenuFlyout();
        flyout.ShouldConstrainToRootBounds(false);
        flyout.Placement(C::Primitives::FlyoutPlacementMode::Top);
        folderMenu->closed = flyout.Closed([](auto const& sender, auto&&) {
            try {
                if (sender == folderMenu->flyout)
                    closeTaskbarFolderMenu(false);
            } catch (...) {
            }
        });
        fillTaskbarFolderMenu(*folderMenu, *folder);
        flyout.ShowAt(anchor);
        return true;
    } catch (...) {
        closeTaskbarFolderMenu();
        return false;
    }
}
static C::ControlTemplate folderButtonTemplate() {
    if (!ui->tileTemplate) {
        ui->tileTemplate = X::Markup::XamlReader::Load(
                              LR"(
<ControlTemplate xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
                 xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml" TargetType="Button">
  <Grid Background="Transparent">
    <VisualStateManager.VisualStateGroups>
      <VisualStateGroup x:Name="CommonStates">
        <VisualState x:Name="Normal"/>
        <VisualState x:Name="PointerOver">
          <VisualState.Setters>
            <Setter Target="FolderPlate.Background" Value="{ThemeResource ButtonBackgroundPointerOver}"/>
            <Setter Target="FolderPlate.BorderBrush" Value="{ThemeResource ButtonBorderBrushPointerOver}"/>
          </VisualState.Setters>
        </VisualState>
        <VisualState x:Name="Pressed">
          <VisualState.Setters>
            <Setter Target="FolderPlate.Background" Value="{ThemeResource ButtonBackgroundPressed}"/>
            <Setter Target="FolderPlate.BorderBrush" Value="{ThemeResource ButtonBorderBrushPressed}"/>
          </VisualState.Setters>
        </VisualState>
        <VisualState x:Name="Disabled"/>
      </VisualStateGroup>
    </VisualStateManager.VisualStateGroups>
    <Canvas IsHitTestVisible="False">
      <Border x:Name="FolderPlate" Background="{TemplateBinding Background}" CornerRadius="4" BorderThickness="0"/>
    </Canvas>
    <ContentPresenter Content="{TemplateBinding Content}" HorizontalAlignment="Center"
                      VerticalAlignment="Center" IsHitTestVisible="False"/>
  </Grid>
</ControlTemplate>)")
                              .as<C::ControlTemplate>();
    }
    return ui->tileTemplate;
}
static void positionFolderTip(const Button& button, const C::ToolTip& tip, const Tile* tile = nullptr) {
    if (!ui || !ui->primary || !button || !button.XamlRoot())
        return;
    RECT bar{};
    POINT clientOrigin{};
    auto root = button.XamlRoot();
    auto content = root.Content().try_as<FrameworkElement>();
    const double scale = root.RasterizationScale();
    if (!content || !(scale > 0) || button.ActualWidth() < 2 || !GetWindowRect(ui->primary, &bar) ||
        !ClientToScreen(xamlClient(ui->primary), &clientOrigin))
        return;
    auto toButton = content.TransformToVisual(button);
    const auto center = button.TransformToVisual(content).TransformPoint({float(button.ActualWidth()/2), 0});
    // The HWND edge is in screen pixels. PlacementRect is in the owner's
    // local DIPs, including any shell transform on the expanded tablet row.
    double top = toButton.TransformPoint({center.X, float((bar.top - clientOrigin.y) / scale)}).Y;
    const auto bottom = toButton.TransformPoint({center.X, float((bar.bottom - clientOrigin.y) / scale)}).Y;
    // Use the higher edge of the visible frame and the HWND. Some tablet
    // templates host the icon strip in a translated child window.
    double offset = -4.;
    if (ui->frame && ui->frame.IsLoaded() && ui->frame.ActualHeight() > 0) {
        auto frameEdge = ui->frame.TransformToVisual(button).TransformPoint({0,0});
        if (std::isfinite(frameEdge.Y) && frameEdge.Y > top - 48.)
            top = std::min(top, double(frameEdge.Y));
    }
    if (tile && tile->peerTip && tile->tipOwner &&
        tile->peerTip.Placement() == C::Primitives::PlacementMode::Top) {
        auto target = tile->peerTip.PlacementTarget().try_as<FrameworkElement>();
        if (!target) target = tile->tipOwner;
        if (target.IsLoaded() && target.XamlRoot() == root) {
            if (auto rect = tile->peerTip.PlacementRect()) {
                auto edge = target.TransformToVisual(button).TransformPoint({0, rect.Value().Y});
                if (std::isfinite(edge.Y) && edge.Y > top - 48.)
                    top = std::min(top, double(edge.Y));
            }
            offset = std::clamp(tile->peerTip.VerticalOffset(), -32., 0.);
        }
    }
    if (tip.VerticalOffset() != offset) tip.VerticalOffset(offset);
    if (!std::isfinite(top) || !std::isfinite(bottom) || bottom <= top)
        return;
    F::Rect rect{0, float(std::floor(top * scale) / scale), float(button.ActualWidth()), float(bottom - top)};
    auto previous = tip.PlacementRect();
    if (!previous || previous.Value() != rect)
        tip.PlacementRect(rect);
}
static Tile makeTile(const AppFolder& f, const M::Imaging::WriteableBitmap& preview) {
    Button b;
    Tile tile{b, f.id};
    b.Width(40);
    b.Height(38);
    b.Padding({0, 0, 0, 0});
    b.BorderThickness({0, 0, 0, 0});
    b.Background(M::SolidColorBrush(W::UI::Color{0, 0, 0, 0}));
    tile.idleFill = b.Background();
    try {
        b.Template(folderButtonTemplate());
    } catch (...) {
        b.CornerRadius({4, 4, 4, 4});
    }
    b.UseSystemFocusVisuals(true);
    X::Automation::AutomationProperties::SetName(b, f.name);
    auto tip = tile.tooltip = C::ToolTip();
    tip.Content(winrt::box_value(hstring(f.name)));
    tip.Placement(C::Primitives::PlacementMode::Top);
    C::ToolTipService::SetPlacement(b, C::Primitives::PlacementMode::Top);
    C::ToolTipService::SetToolTip(b, tip);
    auto refreshTip = [weak = winrt::make_weak(b)](auto&&, auto&&) {
        if (auto owner = weak.get(); owner && ui && !stopping) {
            for (const auto& t : ui->tiles)
                if (t.button == owner) {
                    duringCleanup([&] { positionFolderTip(owner, t.tooltip, &t); });
                    break;
                }
        }
    };
    auto entered = b.PointerEntered(refreshTip);
    auto focused = b.GotFocus(refreshTip);
    auto opened = tip.Opened(refreshTip);
    auto resized = b.SizeChanged(refreshTip);
    tile.handlers.push_back([weak = winrt::make_weak(b), tip, entered, focused, opened, resized] {
        tip.Opened(opened);
        if (auto owner = weak.get()) {
            owner.PointerEntered(entered);
            owner.SizeChanged(resized);
            owner.GotFocus(focused);
        }
    });
    C::Image mosaic;
    mosaic.Width(30);
    mosaic.Height(30);
    mosaic.IsHitTestVisible(false);
    X::Automation::AutomationProperties::SetAccessibilityView(mosaic, X::Automation::Peers::AccessibilityView::Raw);
    mosaic.Source(preview);
    b.Content(mosaic);
    auto id = f.id;
    click(b, tile.handlers, [id, w = winrt::make_weak(b)]() {
        if (auto v = w.get(); v && !suppressFolderClick(id))
            showFolder(id, v);
    });
    auto context =
        b.ContextRequested([id](X::UIElement const& sender,
                                I::ContextRequestedEventArgs const& args) {
            try {
                if (!args.Handled() &&
                    showTaskbarFolderMenu(id, sender.as<FrameworkElement>()))
                    args.Handled(true);
            } catch (...) {
            }
        });
    tile.handlers.push_back([w = winrt::make_weak(b), context] {
        if (auto v = w.get())
            v.ContextRequested(context);
    });
    b.AllowDrop(true);
    auto hover = [id](F::IInspectable const& sender,
                      X::DragEventArgs const& e) {
        try {
            shortcutDrop(id, sender.as<FrameworkElement>(), e, false);
        } catch (...) {
        }
    };
    auto enter = b.DragEnter(hover);
    auto over = b.DragOver(hover);
    auto leave =
        b.DragLeave([id](F::IInspectable const&, X::DragEventArgs const&) {
            try {
                if (!iconHover->fileTarget)
                    leaveIcon(id);
            } catch (...) {
            }
        });
    auto drop =
        b.Drop([id](F::IInspectable const& sender, X::DragEventArgs const& e) {
            try {
                shortcutDrop(id, sender.as<FrameworkElement>(), e, true);
            } catch (...) {
            }
        });
    tile.handlers.push_back([w = winrt::make_weak(b), enter, over, leave, drop]() {
        if (auto v = w.get()) {
            v.DragEnter(enter);
            v.DragOver(over);
            v.DragLeave(leave);
            v.Drop(drop);
        }
    });
    return tile;
}

static void detach(C::Panel const& parent, X::UIElement const& child) {
    if (!parent || !child)
        return;
    uint32_t i = 0;
    if (parent.Children().IndexOf(child, i))
        parent.Children().RemoveAt(i);
}
static void restore(Hidden& h) {
    auto e = h.item.get();
    if (!e || e.Visibility() != X::Visibility::Collapsed)
        return;
    if (h.binding)
        e.SetBinding(X::UIElement::VisibilityProperty(), h.binding);
    else if (!h.old || h.old == X::DependencyProperty::UnsetValue())
        e.ClearValue(X::UIElement::VisibilityProperty());
    else
        e.SetValue(X::UIElement::VisibilityProperty(), h.old);
}
static void resetNative();
static void clearFolderPlacement();
static void stopShellMotion();
static void syncOpacity(const std::vector<FrameworkElement>&);
static X::Thickness withoutRowReservation(X::Thickness margin) {
    if (margin.Right == ui->appliedMargin.Right)
        margin.Right = ui->baseMargin.Right;
    return margin;
}
static void restoreRepeaterMargin() {
    if (!std::exchange(ui->marginSet, false) || !ui->repeater)
        return;
    auto property = FrameworkElement::MarginProperty();
    const auto current = ui->repeater.Margin();
    if (current != ui->appliedMargin) {
        const auto clean = withoutRowReservation(current);
        if (clean != current && !ui->repeater.GetBindingExpression(property))
            ui->repeater.Margin(clean);
        return;
    }
    if (ui->marginBinding)
        ui->repeater.SetBinding(property, ui->marginBinding);
    else if (!ui->localMargin || ui->localMargin == X::DependencyProperty::UnsetValue())
        ui->repeater.ClearValue(property);
    else
        ui->repeater.SetValue(property, ui->localMargin);
}
static void detachView(bool keepPreviews) {
    ui->rootDetached = true;
    releaseFolderBar(false);
    cancelPreviews();
    cancelBackgroundMenu();
    off(ui->frameOff);
    ui->rowEvents = {};
    stopShellMotion();
    duringCleanup(destroyPanel);
    duringCleanup([] { closeTaskbarFolderMenu(); });
    duringCleanup(resetFileWindows);
    duringCleanup([] { resetIconHover(); });
    duringCleanup([] { syncOpacity({}); });
    duringCleanup(resetNative);
    duringCleanup(clearFolderPlacement);
    if (controller) {
        KillTimer(controller, kLayoutTimer);
        KillTimer(controller, kDropTimer);
    }
    for (auto& tile : ui->tiles) {
        off(tile.handlers);
        duringCleanup([&] {
            auto parent = M::VisualTreeHelper::GetParent(tile.button).try_as<C::Panel>();
            detach(parent, tile.button);
        });
    }
    off(ui->menuOff);
    for (auto& h : ui->hidden)
        try {
            restore(h);
        } catch (...) {
        }
    duringCleanup(restoreRepeaterMargin);
    duringCleanup([] { detach(ui->root, ui->overlay); });
    *ui = View{};
    if (!keepPreviews)
        previews->clear();
}
static void clearView() {
    detachView(false);
}
struct NativeButton {
    FrameworkElement element;
    wstring id;
    // Set only when an ordinary, closed app button represents a folder.
    // id always remains the app ID actually reported by the shell.
    wstring folderId;
};
static const AppFolder* folderForHost(const NativeButton& button) {
    return button.folderId.empty() ? folderForPin(button.id)
                                   : lookup(groups, button.folderId);
}
[[clang::no_destroy]] static std::optional<std::vector<NativeButton>> buttons;
static bool pinnedFolder(const wstring& id) {
    auto key = pinId(id);
    if (key.empty())
        return false;
    return std::any_of(buttons->begin(), buttons->end(),
                       [&](const auto& b) { return equal(key, b.id); });
}

static void removeFolderPin(wstring dest) {
    auto f = lookup(groups, dest);
    if (!f)
        return;
    const auto old = *f;
    const bool visiblePin = pinnedFolder(dest);
    if (!edit([&](Model& m) {
            std::erase_if(m, [&](const AppFolder& g) { return g.id == dest; });
        }))
        return;
    if (validFolderId(dest)) {
        bool removed = false;
        try {
            const auto legacy = knownPath(FOLDERID_LocalAppData) / L"TaskbarFolders" / L"Xaml" / L"Pin";
            removed = unpinFolderLinks(pinnedLinks(), legacy, dest, visiblePin);
        } catch (...) {
            Wh_Log(L"Could not verify the deleted folder’s legacy pin.");
        }
        cleanPinFiles(old, true);
        if (!removed)
            note(uiText(UiString::UnpinManually));
    }
    pinStamps.erase(dest);
}
[[clang::no_destroy]] static std::optional<std::vector<std::function<void()>>> dropOff;
[[clang::no_destroy]] static std::optional<std::vector<NativeButton>> dropHosts;
static bool canGroupClosedButton(FrameworkElement const& button);
static const NativeButton* activeMemberHost(const wstring& appId,
                                             FrameworkElement const& element = nullptr) {
    if (folderPlacement.load() != FolderPlacement::Normal ||
        !ui->groupByApp.contains(appId))
        return nullptr;
    for (const auto& host : *dropHosts)
        if (!host.folderId.empty() && equal(host.id, appId) &&
            (!element || host.element == element) && host.element.IsLoaded() &&
            equal(appKey(host.element), appId) && canGroupClosedButton(host.element))
            return &host;
    return nullptr;
}
static void prepareFileWindows(const Data::DataPackageView& view) {
    if (fileDragActive || !controller || stopping || nativeAppPointerActive() ||
        ui->tiles.empty())
        return;
    RECT bar{};
    auto owner = tray();
    if (!owner || !GetWindowRect(owner, &bar))
        return;
    fileWindows->reserve(ui->tiles.size() + dropHosts->size());
    if (!SetTimer(controller, kFileSurfaceTimer, 75, nullptr))
        return;
    fileDragActive = true;
    filePackage = view;
    auto add = [&](const wstring& id, FrameworkElement const& e) {
        RECT r{}, clipped{};
        if (e && e.IsLoaded() && e.Visibility() == X::Visibility::Visible &&
            anchorScreenRect(owner, e, r) && IntersectRect(&clipped, &r, &bar))
            registerFileWindow(owner, clipped, id, e);
    };
    for (const auto& t : ui->tiles)
        add(t.id, t.button);
    for (const auto& b : *dropHosts)
        if (auto f = folderForHost(b))
            add(f->id, b.element);
}
struct LiveIcon {
    FrameworkElement host{nullptr};
    C::Image glyph{nullptr};
    wstring id;
    M::ImageSource drawn{nullptr};
    F::IInspectable oldLocal{nullptr};
    X::Data::BindingBase binding{nullptr};
    int64_t token = 0;
};
[[clang::no_destroy]] static std::optional<std::vector<LiveIcon>> liveIcons;
static C::Image pinGlyph(const FrameworkElement& host) {
    C::Image exact{nullptr}, inPanel{nullptr};
    int candidates = 0;
    visit(host, [&](const FrameworkElement& e) {
        if (auto img = e.try_as<C::Image>()) {
            if (e.Name() == L"Icon") {
                exact = img;
                return false;
            }
            auto parent =
                M::VisualTreeHelper::GetParent(e).try_as<FrameworkElement>();
            if (parent && parent.Name() == L"IconPanel") {
                ++candidates;
                inPanel = img;
            }
        }
        return !exact;
    });
    return exact ? exact : (candidates == 1 ? inPanel : nullptr);
}
static void restoreGlyph(LiveIcon& live) {
    auto dp = C::Image::SourceProperty();
    live.glyph.UnregisterPropertyChangedCallback(dp, live.token);
    if (live.glyph.Source() != live.drawn)
        return;
    if (live.binding)
        live.glyph.SetBinding(dp, live.binding);
    else if (live.oldLocal == X::DependencyProperty::UnsetValue())
        live.glyph.ClearValue(dp);
    else
        live.glyph.SetValue(dp, live.oldLocal);
}
static void syncGlyphs(const std::vector<NativeButton>& hosts) {
    struct Target {
        const NativeButton* b;
        C::Image glyph;
    };
    std::vector<Target> targets;
    for (const auto& b : hosts)
        if (auto g = pinGlyph(b.element))
            targets.push_back({&b, g});
    for (auto it = liveIcons->begin(); it != liveIcons->end();) {
        if (std::any_of(targets.begin(), targets.end(), [&](const Target& t) {
                return t.glyph == it->glyph && equal(t.b->id, it->id);
            })) {
            ++it;
            continue;
        }
        duringCleanup([&] { restoreGlyph(*it); });
        it = liveIcons->erase(it);
    }
    for (const auto& t : targets) {
        auto f = folderForHost(*t.b);
        if (!f)
            continue;
        // Leave the native pin artwork in place until the mosaic is ready.
        auto preview = previews->find(f->id);
        if (preview == previews->end() || !preview->second.image)
            continue;
        auto it =
            std::find_if(liveIcons->begin(), liveIcons->end(),
                         [&](const LiveIcon& l) { return l.glyph == t.glyph; });
        auto dp = C::Image::SourceProperty();
        bool fresh = it == liveIcons->end();
        if (fresh) {
            LiveIcon state;
            state.host = t.b->element;
            state.glyph = t.glyph;
            state.id = t.b->id;
            state.token = t.glyph.RegisterPropertyChangedCallback(
                dp, [](auto&&, auto&&) { requestLayout(); });
            liveIcons->push_back(std::move(state));
            it = std::prev(liveIcons->end());
        }
        auto wanted = preview->second.image;
        auto shown = t.glyph.Source();
        if (fresh || shown != it->drawn) {
            auto expression = t.glyph.GetBindingExpression(dp);
            it->binding = expression ? expression.ParentBinding() : nullptr;
            it->oldLocal = t.glyph.ReadLocalValue(dp);
        }
        if (shown != wanted) {
            t.glyph.Source(wanted);
        }
        it->drawn = wanted;
    }
}
// The taskbar can keep the same XAML button and tooltip after its .lnk is
// renamed. Keep the native tooltip container (placement, theme and open/close
// animations).
struct PinCaption {
    FrameworkElement host{nullptr}, owner{nullptr}, target{nullptr};
    C::ToolTip tip{nullptr};
    X::DependencyProperty property{nullptr};
    wstring id, name, folderId;
    bool accessible = false;
    F::IInspectable original{nullptr}, written{nullptr};
    X::Data::BindingBase binding{nullptr};
    int64_t changed{}, replaced{};
    winrt::event_token opened{};
};
struct CaptionTarget {
    FrameworkElement host, owner;
    C::ToolTip tip;
    wstring id, folderId;
    bool accessible = false;
};
[[clang::no_destroy]] static std::optional<std::vector<PinCaption>> pinCaptions;
static bool ownsCaption(const PinCaption& c, const F::IInspectable& value) {
    if (!c.written)
        return false;
    if (c.written == value)
        return true;
    // A string-typed dependency property can rebox its effective value on each
    // read.
    auto text = value.try_as<F::IReference<hstring>>();
    return c.accessible && text && text.Value() == c.name;
}
static void applyCaption(PinCaption& c, const wstring& name) {
    auto current = c.target.GetValue(c.property);
    bool ours = ownsCaption(c, current);
    if (ours && name == c.name)
        return;
    if (!ours) {
        auto expr = c.target.GetBindingExpression(c.property);
        c.binding = expr ? expr.ParentBinding() : nullptr;
        c.original = c.target.ReadLocalValue(c.property);
        c.written = nullptr;
        if (auto str = current.try_as<F::IReference<hstring>>();
            str && str.Value() == name)
            return;
    }
    c.name = name;
    c.written = winrt::box_value(hstring(name));
    c.target.SetValue(c.property, c.written);
}
static void restoreCaption(PinCaption& c) {
    c.target.UnregisterPropertyChangedCallback(c.property, c.changed);
    if (c.tip) {
        c.tip.Opened(c.opened);
        c.owner.UnregisterPropertyChangedCallback(
            C::ToolTipService::ToolTipProperty(), c.replaced);
    }
    if (!ownsCaption(c, c.target.GetValue(c.property)))
        return;
    if (c.binding)
        c.target.SetBinding(c.property, c.binding);
    else if (c.original == X::DependencyProperty::UnsetValue())
        c.target.ClearValue(c.property);
    else
        c.target.SetValue(c.property, c.original);
}
static void syncPinCaptions(const std::vector<NativeButton>& hosts) {
    std::vector<CaptionTarget> targets;
    for (const auto& b : hosts) {
        const auto* folder = folderForHost(b);
        if (!folder)
            continue;
        size_t before = targets.size();
        visit(b.element, [&](const FrameworkElement& owner) {
            auto value = C::ToolTipService::GetToolTip(owner);
            if (value) {
                // If the template acquired an inner tooltip, retire our
                // synthetic root label.
                bool synthetic = std::any_of(
                    pinCaptions->begin(), pinCaptions->end(), [&](const auto& c) {
                        return !c.accessible && c.owner == owner && !c.tip &&
                               c.written == value &&
                               (!c.original ||
                                c.original ==
                                    X::DependencyProperty::UnsetValue());
                    });
                if (!synthetic)
                    targets.push_back(
                        {b.element, owner, value.try_as<C::ToolTip>(), b.id, folder->id});
            }
            return true;
        });
        if (targets.size() == before)
            targets.push_back({b.element, b.element, nullptr, b.id, folder->id});
        targets.push_back({b.element, b.element, nullptr, b.id, folder->id, true});
    }
    auto matches = [](const PinCaption& c, const CaptionTarget& t) {
        return c.host == t.host && c.owner == t.owner && c.tip == t.tip &&
               c.accessible == t.accessible && equal(c.id, t.id) && c.folderId == t.folderId;
    };
    for (auto i = pinCaptions->begin(); i != pinCaptions->end();) {
        if (std::any_of(targets.begin(), targets.end(),
                        [&](const auto& t) { return matches(*i, t); })) {
            ++i;
            continue;
        }
        duringCleanup([&] { restoreCaption(*i); });
        i = pinCaptions->erase(i);
    }
    for (auto& t : targets) {
        auto f = lookup(groups, t.folderId);
        if (!f)
            continue;
        auto i = std::find_if(pinCaptions->begin(), pinCaptions->end(),
                              [&](const auto& c) { return matches(c, t); });
        if (i == pinCaptions->end()) {
            PinCaption c;
            c.host = t.host;
            c.owner = t.owner;
            c.tip = t.tip;
            c.id = t.id;
            c.folderId = t.folderId;
            c.accessible = t.accessible;
            c.target = t.tip ? t.tip.as<FrameworkElement>() : t.owner;
            if (t.accessible)
                c.property =
                    X::Automation::AutomationProperties::NameProperty();
            else
                c.property = t.tip ? C::ContentControl::ContentProperty()
                                   : C::ToolTipService::ToolTipProperty();
            auto changed = [](auto&&, auto&&) { requestLayout(); };
            c.changed =
                c.target.RegisterPropertyChangedCallback(c.property, changed);
            if (t.tip) {
                c.replaced = t.owner.RegisterPropertyChangedCallback(
                    C::ToolTipService::ToolTipProperty(), changed);
                c.opened =
                    t.tip.Opened([](const F::IInspectable& sender, auto&&) {
                        if (stopping)
                            return;
                        try {
                            for (auto& entry : *pinCaptions)
                                if (entry.tip == sender &&
                                    equal(appKey(entry.host), entry.id)) {
                                    if (auto folder = lookup(groups, entry.folderId))
                                        applyCaption(entry, folder->name);
                                }
                        } catch (...) {
                        }
                    });
            }
            pinCaptions->push_back(std::move(c));
            i = std::prev(pinCaptions->end());
        }
        applyCaption(*i, f->name);
    }
}

static void resetNative() {
    duringCleanup([] { syncPinCaptions({}); });
    duringCleanup([] { syncGlyphs({}); });
    off(*dropOff);
    dropHosts->clear();
    buttons->clear();
}
static void setNativeDrops(const std::vector<NativeButton>& hosts) {
    if (hosts.size() == dropHosts->size() &&
        std::equal(hosts.begin(), hosts.end(), dropHosts->begin(),
                   [](const auto& a, const auto& b) {
                       return a.element == b.element && a.id == b.id && a.folderId == b.folderId;
                   }))
        return;
    off(*dropOff);
    *dropHosts = hosts;
    for (const auto& b : hosts) {
        auto e = b.element;
        auto f = folderForHost(b);
        if (!f)
            continue;
        auto old = e.ReadLocalValue(X::UIElement::AllowDropProperty());
        auto over = winrt::box_value(
            X::DragEventHandler([id = f->id](F::IInspectable const& sender,
                                             X::DragEventArgs const& e) {
                try {
                    shortcutDrop(id, sender.as<FrameworkElement>(), e, false);
                } catch (...) {
                }
            }));
        auto leave = winrt::box_value(X::DragEventHandler(
            [id = f->id](F::IInspectable const&, X::DragEventArgs const&) {
                try {
                    if (!iconHover->fileTarget)
                        leaveIcon(id);
                } catch (...) {
                }
            }));
        auto drop = winrt::box_value(
            X::DragEventHandler([id = f->id](F::IInspectable const& sender,
                                             X::DragEventArgs const& e) {
                try {
                    shortcutDrop(id, sender.as<FrameworkElement>(), e, true);
                } catch (...) {
                }
            }));
        e.AllowDrop(true);
        e.AddHandler(X::UIElement::DragEnterEvent(), over, true);
        e.AddHandler(X::UIElement::DragOverEvent(), over, true);
        e.AddHandler(X::UIElement::DragLeaveEvent(), leave, true);
        e.AddHandler(X::UIElement::DropEvent(), drop, true);
        dropOff->push_back([e, old, over, leave, drop] {
            e.RemoveHandler(X::UIElement::DragEnterEvent(), over);
            e.RemoveHandler(X::UIElement::DragOverEvent(), over);
            e.RemoveHandler(X::UIElement::DragLeaveEvent(), leave);
            e.RemoveHandler(X::UIElement::DropEvent(), drop);
            if (e.AllowDrop()) {
                if (old == X::DependencyProperty::UnsetValue())
                    e.ClearValue(X::UIElement::AllowDropProperty());
                else
                    e.SetValue(X::UIElement::AllowDropProperty(), old);
            }
        });
    }
}
// A process can have a taskbar button without being pinned (for example a
// one-off file picker). Keep ordinary executable windows out of suggestions
// unless a pinned shortcut actually points there.
static std::set<wstring> pinnedExecutables(const fs::path& directory) {
    std::set<wstring> paths;
    std::error_code ec;
    for (fs::directory_iterator i(directory, ec), end; !ec && i != end;
         i.increment(ec)) {
        if (!equal(i->path().extension().wstring(), L".lnk"))
            continue;
        com_ptr<IShellLinkW> l;
        if (FAILED(CoCreateInstance(CLSID_ShellLink, nullptr,
                                    CLSCTX_INPROC_SERVER,
                                    IID_PPV_ARGS(l.put()))) ||
            FAILED(l.as<IPersistFile>()->Load(i->path().c_str(), STGM_READ)))
            continue;
        wchar_t target[MAX_PATH]{};
        if (SUCCEEDED(l->GetPath(target, ARRAYSIZE(target), nullptr, 0)) &&
            *target)
            paths.insert(target);
    }
    return paths;
}
static bool suggestWindow(const App& app,
                          std::optional<std::set<wstring>>& pins,
                          const fs::path& directory) {
    fs::path dest(app.target);
    bool rawExe =
        dest.is_absolute() && equal(dest.extension().wstring(), L".exe");
    bool rawLabel = equal(fs::path(app.name).extension().wstring(), L".exe");
    if (!rawExe && !rawLabel)
        return true;
    if (!rawExe) {
        if (auto item = shellItem(app.target))
            dest = display(item.get(), SIGDN_FILESYSPATH);
    }
    if (!pins)
        pins = pinnedExecutables(directory);
    auto target = dest.lexically_normal().wstring();
    return std::any_of(pins->begin(), pins->end(),
                       [&](const wstring& p) { return equal(p, target); });
}
// XAML elements stay on the taskbar thread. Only plain app IDs and a copy
// of the folder members go to the shell worker.
static std::vector<wstring> taskbarChoiceIds() {
    std::vector<wstring> ids;
    std::set<wstring> seen;
    if (ui->repeater)
        visit(ui->repeater, [&](FrameworkElement const& e) {
            if (winrt::get_class_name(e) != L"Taskbar.TaskListButton")
                return true;
            auto id = appKey(e);
            if (!id.empty() && !prefix(id, kPinPrefix) && seen.insert(id).second)
                ids.push_back(std::move(id));
            return false;
        });
    return ids;
}
static std::vector<App> resolveTaskbarChoices(const std::vector<wstring>& ids,
                                              const std::vector<App>& members) {
    std::vector<App> choices;
    auto add = [&](const App& app) {
        auto matches = [&](const App& x) { return sameApp(x, app); };
        if (std::none_of(members.begin(), members.end(), matches) &&
            std::none_of(choices.begin(), choices.end(), matches))
            choices.push_back(app);
    };
    auto directory = pinnedLinks();
    std::optional<std::set<wstring>> binaries;
    for (const auto& id : ids) {
        if (stopping)
            break;
        if (auto app = byId(id); app && suggestWindow(*app, binaries, directory))
            add(*app);
    }
    if (choices.empty() && !stopping) {
        std::error_code ec;
        for (fs::directory_iterator it(directory, ec), end;
             !ec && it != end && !stopping; it.increment(ec)) {
            if (equal(it->path().extension().wstring(), L".lnk"))
                if (auto app = fromPath(it->path().wstring()))
                    add(*app);
        }
    }
    return choices;
}
struct ChoiceScan {
    wstring folder;
    unsigned revision{};
    std::vector<wstring> ids;
    std::vector<App> apps;
    bool succeeded{};
};
static ChoiceScan choiceScan;
static std::atomic<bool> choicesReady{};
static void requestTaskbarChoices() {
    if (stopping || !panel->window || !panel->choosing)
        return;
    if (choicesThread && choicesReady.load())
        collectTaskbarChoices();
    auto f = lookup(groups, panel->folder);
    if (!f)
        return;
    auto ids = taskbarChoiceIds();
    if (ids != panel->choiceIds) {
        panel->choiceIds = std::move(ids);
        panel->choicesUpdated = 0;
    }
    if (choicesThread || (panel->choicesUpdated &&
                          GetTickCount64() - panel->choicesUpdated < 2000))
        return;
    choiceScan = {f->id, revision, panel->choiceIds};
    choicesThread.emplace([members = f->apps, notify = controller ? controller : panel->window] {
        auto hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
        if (SUCCEEDED(hr)) {
            try {
                if (!stopping) {
                    choiceScan.apps = resolveTaskbarChoices(choiceScan.ids, members);
                    choiceScan.succeeded = true;
                }
            } catch (...) {
            }
            CoUninitialize();
        }
        choicesReady = true;
        if (!stopping)
            PostMessageW(notify, kChoicesDone, 0, 0);
    });
}
static void collectTaskbarChoices() {
    if (!choicesThread || !choicesReady.load())
        return;
    choicesThread->join();
    choicesThread.reset();
    choicesReady = false;
    if (stopping)
        return;
    if (choiceScan.folder != panel->choicesFolder || choiceScan.revision != revision ||
        choiceScan.ids != panel->choiceIds) {
        requestTaskbarChoices();
        return;
    }
    if (!choiceScan.succeeded)
        return;
    panel->choicesUpdated = GetTickCount64();
    if (choiceScan.apps == panel->pins)
        return;
    panel->pins = std::move(choiceScan.apps);
    panel->search.generation.reset();
    if (panel->window && panel->choosing) {
        if (panel->browsing)
            panel->rendered = ~0u;
        else
            refreshPanel();
    }
}
static bool under(FrameworkElement const& e, POINT pt) {
    if (!e || !ui->root || e.Visibility() == X::Visibility::Collapsed)
        return false;
    RECT rect{};
    return e.XamlRoot() == ui->root.XamlRoot() &&
           anchorScreenRect(tray(), e, rect) && isIn(rect, pt);
}
static Button projectedButton(const wstring& id);
static wstring dropFolderAt(POINT point, FrameworkElement* anchor) {
    struct Hit { wstring id; FrameworkElement element; };
    std::vector<Hit> hits;
    for (const auto& tile : ui->tiles)
        if (M::VisualTreeHelper::GetParent(tile.button) && under(tile.button, point))
            hits.push_back({tile.id, tile.button});
    for (const auto& b : *dropHosts)
        if (auto folder = folderForHost(b);
            folder && !projectedButton(folder->id) && under(b.element, point))
            hits.push_back({folder->id, b.element});
    if (hits.empty())
        return {};
    if (hits.size() > 1) {
        // Magnified folders can overlap. Use XAML's visual stacking order,
        // including the raised layer of a folder being dragged.
        try {
            const double scale = ui->root.XamlRoot().RasterizationScale();
            if (scale > 0 && ScreenToClient(xamlClient(tray()), &point)) {
                F::Point at{float(point.x / scale), float(point.y / scale)};
                for (auto hit : M::VisualTreeHelper::FindElementsInHostCoordinates(at, ui->root)) {
                    for (auto node = hit.as<X::DependencyObject>(); node && node != ui->root;
                         node = M::VisualTreeHelper::GetParent(node)) {
                        auto candidate = std::ranges::find_if(hits, [&](const Hit& h) { return h.element == node; });
                        if (candidate != hits.end()) {
                            if (anchor)
                                *anchor = candidate->element;
                            return candidate->id;
                        }
                    }
                }
            }
        } catch (const winrt::hresult_error&) {
            // Explorer may replace the root between the two geometry queries.
        }
    }
    if (anchor)
        *anchor = hits.front().element;
    return hits.front().id;
}
static wstring dropFolderAt(POINT point) {
    return dropFolderAt(point, nullptr);
}
static void trackPeer(POINT screen) {
    wstring dest;
    if (isIn(panel->bar, screen))
        dest = dropFolderAt(screen);
    if (dest == panel->folder)
        dest.clear();
    if (dest == panel->hoverFolder)
        return;
    KillTimer(panel->list, kPeerTimer);
    panel->hoverFolder = dest;
    if (!dest.empty())
        SetTimer(panel->list, kPeerTimer, 330, nullptr);
}
static void enterPeer(const wstring& dest, POINT screen) {
    if (!lookup(groups, dest) || dest == panel->folder ||
        GetCapture() != panel->list || panel->rendered != revision)
        return;
    if (!panel->transfer) {
        if (!panel->dragging || !validIndex(panel->pressed, panel->apps.size()))
            return;
        if (panel->dragApps.empty())
            collectDragApps(panel->pressed);
        panel->transfer = FolderPanel::TransferDrag{
            panel->folder, panel->dragApps, panel->anchor,
            panel->filtering ? panel->searchOrigin : panel->page};
    }
    auto floating = std::move(panel->dragImage);
    finishDrag();
    panel->filtering = false;
    clearPanelSelection();
    panel->incoming = {};
    panel->transfer->token = 0;
    panel->folder = dest;
    panel->anchor = {screen.x - px(18), panel->bar.top, screen.x + px(18),
                    panel->bar.bottom};
    panel->page = 0;
    refreshPanel();
    if (panel->window && panel->transfer && dest != panel->transfer->source)
        panel->transfer->token =
            beginIncoming(panel->transfer->apps, screen, true);
    if (panel->window && panel->transfer) {
        panel->dragImage = std::move(floating);
        moveDragImage(screen);
    }
}
static void endPeer(std::optional<POINT> drop) {
    if (!panel->transfer)
        return;
    auto origin = *panel->transfer;
    auto dest = panel->folder;
    auto anchor = incomingAnchor(origin.token);
    if (drop) {
        auto hit = WindowFromPoint(*drop);
        auto root = GetAncestor(hit, GA_ROOT);
        if (root == panel->window) {
            positionIncoming(*drop);
            anchor = incomingAnchor(origin.token);
        } else if (root == tray()) {
            dest = dropFolderAt(*drop);
            if (dest.empty())
                drop.reset();
            if (dest != panel->folder)
                anchor.reset();
        } else if (fileSurface(hit, root) != FileSurface::None) {
            dest.clear();
            anchor.reset();
        } else
            drop.reset();
    }
    auto floating = std::move(panel->dragImage);
    panel->transfer.reset();
    finishDrag();
    if (drop && !dest.empty() && dest != origin.source) {
        bool saved = editMove([&](Model& m) {
            moveFolderMembers(m, origin.source, dest, origin.apps, anchor);
        });
        clearIncoming(origin.token, saved);
        syncPanel();
        return;
    }
    panel->incoming = {};
    panel->folder = origin.source;
    panel->anchor = origin.anchor;
    panel->page = origin.page;
    refreshPanel();
    if (panel->window && origin.apps.size() > 1)
        for (const auto& app : origin.apps)
            panel->selection.insert(app.target);
    if (drop && dest.empty() && panel->window) {
        panel->dragImage = std::move(floating);
        panel->dragApps = origin.apps;
        auto it = std::find_if(
            panel->apps.begin(), panel->apps.end(),
            [&](const App& a) { return sameApp(a, origin.apps.front()); });
        if (it != panel->apps.end())
            moveAppOutside(int(it - panel->apps.begin()), *drop);
        else
            finishDrag();
    }
}
struct ShortcutExport {
    wstring source;
    FileDestination target;
    POINT release{};
    HWND owner{};
    std::vector<App> apps;
    std::vector<fs::path> files;
    PTP_WORK work{};
    ~ShortcutExport() {
        if (work)
            CloseThreadpoolWork(work);
    }
};
[[clang::no_destroy]] static std::optional<std::vector<std::unique_ptr<ShortcutExport>>> exports;
static void CALLBACK writeShortcuts(PTP_CALLBACK_INSTANCE,
                                    void* context,
                                    PTP_WORK) noexcept {
    auto& job = *static_cast<ShortcutExport*>(context);
    auto apartment = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (SUCCEEDED(apartment) || apartment == RPC_E_CHANGED_MODE) {
        for (size_t i = 0; i < job.apps.size(); ++i) {
            try {
                job.files[i] = placeShortcut(job.apps[i], job.target.directory);
            } catch (...) {
            }
        }
    }
    if (SUCCEEDED(apartment))
        CoUninitialize();
    PostMessageW(job.owner, kExportReady, reinterpret_cast<WPARAM>(&job), 0);
}
static bool startExport(const wstring& source,
                        FileDestination dest,
                        std::vector<App> apps,
                        POINT release) {
    if (!controller || stopping || apps.empty() || dest.directory.empty())
        return false;
    auto job = std::make_unique<ShortcutExport>();
    job->source = source;
    job->target = std::move(dest);
    job->release = release;
    job->owner = controller;
    job->apps = std::move(apps);
    job->files.resize(job->apps.size());
    job->work = CreateThreadpoolWork(writeShortcuts, job.get(), nullptr);
    if (!job->work)
        return false;
    exports->push_back(std::move(job));
    SubmitThreadpoolWork(exports->back()->work);
    return true;
}
static void finishExport(ShortcutExport* result, bool reportFailure = true) {
    auto it =
        std::find_if(exports->begin(), exports->end(),
                     [&](const auto& entry) { return entry.get() == result; });
    if (it == exports->end())
        return;
    auto job = std::move(*it);
    exports->erase(it);
    WaitForThreadpoolWorkCallbacks(job->work, FALSE);
    std::map<wstring, const App*, IgnoreCase> successful;
    if (!stopping)
        revealDesktopShortcuts(job->target, job->files, job->release);
    size_t failures = 0;
    for (size_t i = 0; i < job->apps.size(); ++i) {
        if (job->files[i].empty()) {
            ++failures;
            continue;
        }
        successful.emplace(job->apps[i].target, &job->apps[i]);
    }
    // Shell calls above may dispatch messages that edit the open folder.
    std::vector<App> placed;
    if (auto source = lookup(groups, job->source))
        for (const auto& app : source->apps) {
            auto match = successful.find(app.target);
            if (match != successful.end() && app == *match->second)
                placed.push_back(app);
        }
    if (!placed.empty()) {
        bool visible = !stopping && panel->window &&
                       panel->folder == job->source && !panel->dragging &&
                       !panel->transfer;
        auto poses = visible ? visiblePoses() : decltype(visiblePoses()){};
        int page = panel->page;
        if (editMove([&](Model& m) {
                moveFolderMembers(m, job->source, std::nullopt, placed);
            }) &&
            visible) {
            for (const auto& a : placed)
                panel->selection.erase(a.target);
            syncPanel();
            if (panel->window && panel->folder == job->source) {
                if (panel->page != page && pageItems())
                    gridEntrance(-1);
                else
                    settleTiles(poses);
            }
        }
    }
    if (failures && reportFailure && !stopping)
        note(uiText(UiString::ExportFailed));
}
static void moveAppOutside(int index, POINT screenPoint) {
    if (panel->rendered != revision || !validIndex(index, panel->apps.size())) {
        finishDrag();
        return;
    }
    if (panel->dragApps.empty())
        collectDragApps(index);
    auto apps = panel->dragApps;
    auto from = panel->folder;
    HWND hit = WindowFromPoint(screenPoint), target = GetAncestor(hit, GA_ROOT);
    wstring to;
    FileDestination files;
    if (target && target == tray()) {
        to = dropFolderAt(screenPoint);
        if (to.empty()) {
            finishDrag(true);
            return;
        }
    } else {
        auto window = panel->window;
        auto serial = revision;
        int pressed = panel->pressed;
        files = dropDirectory(hit, target, screenPoint);
        if (panel->window != window || panel->folder != from ||
            revision != serial || panel->pressed != pressed) {
            if (panel->window == window && panel->folder == from &&
                panel->pressed == pressed)
                finishDrag(true);
            return;
        }
        if (files.directory.empty()) {
            finishDrag(true);
            return;
        }
    }
    if (from == to) {
        finishDrag(true);
        return;
    }
    if (!files.directory.empty()) {
        if (!startExport(from, std::move(files), std::move(apps),
                         screenPoint)) {
            finishDrag(true);
            note(uiText(UiString::ExportFailed));
            return;
        }
        auto image = std::move(panel->dragImage);
        finishDrag();
        startExit(std::move(image), screenPoint);
        return;
    }
    auto poses = visiblePoses();
    auto icon = std::move(panel->dragImage);
    if (!icon && panel->motion) {
        const int half = panel->iconSize / 2;
        icon =
            makeDragIcon(index, {screenPoint.x - half, screenPoint.y - half});
    }
    int oldPage = panel->page;
    finishDrag();
    if (!editMove([&](Model& m) { moveFolderMembers(m, from, to, apps); }) ||
        !panel->window || panel->folder != from)
        return;

    clearPanelSelection();
    startExit(std::move(icon), screenPoint);
    syncPanel();
    if (!panel->window)
        return;
    if (panel->page != oldPage && pageItems())
        gridEntrance(-1);
    else
        settleTiles(poses);
}
static void reparent(X::UIElement const& b, C::Panel const& p) {
    auto old = M::VisualTreeHelper::GetParent(b).try_as<C::Panel>();
    if (old == p)
        return;
    detach(old, b);
    p.Children().Append(b);
}
// The shell and other taskbar extensions animate the real button. Share its
// transform so both visuals sample exactly the same animation at composition
// time.
static void followNativeMotion(Tile& tile, FrameworkElement const& host) {
    if (tile.motionHost == host)
        return;
    auto follow = [&](X::DependencyProperty const& property, PCWSTR path) {
        if (!host) {
            tile.button.ClearValue(property);
            return;
        }
        X::Data::Binding binding;
        binding.Source(host);
        binding.Path(X::PropertyPath(path));
        binding.Mode(X::Data::BindingMode::OneWay);
        tile.button.SetBinding(property, binding);
    };
    follow(X::UIElement::RenderTransformProperty(), L"RenderTransform");
    follow(X::UIElement::RenderTransformOriginProperty(),
           L"RenderTransformOrigin");
    follow(FrameworkElement::FlowDirectionProperty(), L"FlowDirection");
    tile.motionHost = host;
}
static F::Rect layoutBoundsIn(FrameworkElement const& element,
                              X::UIElement const& relative) {
    auto size = element.ActualSize();
    if (element == relative)
        return {0, 0, size.x, size.y};
    auto parent = M::VisualTreeHelper::GetParent(element).as<X::UIElement>();
    auto offset = element.ActualOffset();
    return parent.TransformToVisual(relative).TransformBounds(
        {offset.x, offset.y, size.x, size.y});
}
static F::Rect folderHoverBounds(double bw, double bh, double cellWidth, double peerWidth,
                                 double plateWidth, double plateHeight, X::Thickness inset) {
    double w = plateWidth >= 2 ? plateWidth : std::max(0., bw - 4);
    if (cellWidth >= 2 && peerWidth > 1.5 * cellWidth)
        w = std::max(1., cellWidth - inset.Left - inset.Right);
    const double h = plateHeight >= 2 ? plateHeight : std::max(0., bh - 4);
    return {float((bw - w + inset.Left - inset.Right) / 2),
            float((bh - h + inset.Top - inset.Bottom) / 2), float(w), float(h)};
}
static double folderGlyphSide(bool slate, double measured, double desktopGlyph,
                              double previous, F::Rect bounds) {
    const double limit = std::min(bounds.Width, bounds.Height) - 2.;
    if (limit < 8.) return previous;
    const auto desktop = desktopGlyph > 1. ? desktopGlyph : 24.;
    const double glyph = measured > 1. ? measured : desktop;
    // The full-size plate can grow before the shell swaps its icon template.
    const double preferred = slate ? std::max(glyph * 1.25, std::min(40., limit * .88))
                                   : glyph * 1.25;
    return std::clamp(std::round(preferred), 8., limit);
}
static void matchTaskbarPlate(Tile& tile, FrameworkElement sample, bool slate, double cellWidth) {
    if (!ui->tileTemplate || tile.button.Template() != ui->tileTemplate)
        return;
    if (!tile.plate) {
        tile.button.ApplyTemplate();
        visit(tile.button, [&](FrameworkElement const& e) {
            if (e.Name() == L"FolderPlate")
                tile.plate = e.try_as<C::Border>();
            return !tile.plate;
        });
        if (!tile.plate)
            return;
    }
    bool changed = tile.plateHost != sample;
    if (changed) {
        tile.plateHost = sample;
        tile.nativePlate = nullptr;
        tile.peerGlyph = nullptr;
        tile.peerTip = nullptr;
        tile.tipOwner = nullptr;
        tile.templatePasses = 0;
        tile.plateSearched = false;
    }
    if (sample && sample.IsLoaded() &&
        ((tile.nativePlate && !tile.nativePlate.IsLoaded()) ||
         (tile.peerGlyph && !tile.peerGlyph.IsLoaded()) ||
         (tile.tipOwner && !tile.tipOwner.IsLoaded()))) {
        tile.nativePlate = nullptr;
        tile.peerGlyph = nullptr;
        tile.peerTip = nullptr;
        tile.tipOwner = nullptr;
        tile.templatePasses = 0;
        tile.plateSearched = false;
    }
    if (sample && !tile.plateSearched &&
        M::VisualTreeHelper::GetChildrenCount(sample) > 0) {
        visit(sample, [&](FrameworkElement const& e) {
            if (e.Name() == L"BackgroundElement")
                tile.nativePlate = e;
            if (!tile.peerTip) {
                tile.peerTip = C::ToolTipService::GetToolTip(e).try_as<C::ToolTip>();
                if (tile.peerTip)
                    tile.tipOwner = e;
            }
            if (e.Name() == L"Icon")
                tile.peerGlyph = e;
            return !tile.nativePlate || !tile.peerTip || !tile.peerGlyph;
        });
        if (!tile.peerGlyph)
            tile.peerGlyph = pinGlyph(sample);
        tile.plateSearched = (tile.nativePlate && tile.peerGlyph && tile.peerTip) ||
                             ++tile.templatePasses >= 4;
        changed |= bool(tile.nativePlate) && tile.plateTheme == X::ElementTheme::Default;
    }
    X::Thickness inset{2, 2, 2, 2}, stroke{};
    X::CornerRadius corners{4, 4, 4, 4};
    if (auto plate = tile.nativePlate;
        plate && plate.ActualWidth() > 0 && plate.ActualHeight() > 0) {
        auto bounds = layoutBoundsIn(plate, sample);
        inset = {
            std::max(0.f, bounds.X), std::max(0.f, bounds.Y),
            std::max(0., sample.ActualWidth() - bounds.X - bounds.Width),
            std::max(0., sample.ActualHeight() - bounds.Y - bounds.Height)};
        if (auto border = plate.try_as<C::Border>()) {
            corners = border.CornerRadius();
            stroke = border.BorderThickness();
            if (tile.plate.BackgroundSizing() != border.BackgroundSizing())
                tile.plate.BackgroundSizing(border.BackgroundSizing());
        }
    }
    const double bw = tile.button.Width(), bh = tile.button.Height();
    const auto plateSize = tile.nativePlate ? tile.nativePlate.ActualSize() : F::Numerics::float2{};
    const auto bounds = folderHoverBounds(bw, bh, cellWidth, sample ? sample.ActualWidth() : 0.,
                                          plateSize.x, plateSize.y, inset);
    if (tile.plate.Width() != bounds.Width) tile.plate.Width(bounds.Width);
    if (tile.plate.Height() != bounds.Height) tile.plate.Height(bounds.Height);
    if (C::Canvas::GetLeft(tile.plate) != bounds.X) C::Canvas::SetLeft(tile.plate, bounds.X);
    if (C::Canvas::GetTop(tile.plate) != bounds.Y) C::Canvas::SetTop(tile.plate, bounds.Y);
    if (auto mosaic = tile.button.Content().try_as<C::Image>()) {
        const auto glyph = tile.peerGlyph;
        const double measured = glyph && glyph.IsLoaded() ? std::min(glyph.ActualWidth(), glyph.ActualHeight()) : 0.;
        if (!slate && measured >= 2)
            tile.desktopGlyph = measured;
        const double size = folderGlyphSide(slate, measured, tile.desktopGlyph, mosaic.Width(), bounds);
        if (mosaic.Width() != size) mosaic.Width(size);
        if (mosaic.Height() != size) mosaic.Height(size);
    }
    if (tile.plate.CornerRadius() != corners)
        tile.plate.CornerRadius(corners);
    if (tile.plate.BorderThickness() != stroke)
        tile.plate.BorderThickness(stroke);
    auto theme = tile.button.ActualTheme();
    if (!changed && tile.plateTheme == theme)
        return;
    tile.plateTheme = theme;
    const std::pair<PCWSTR, PCWSTR> brushes[] = {
        {L"ButtonBackgroundPointerOver",
         L"ShellTaskbarItemFillColorSecondaryBrush"},
        {L"ButtonBackgroundPressed", L"ShellTaskbarItemFillColorTertiaryBrush"},
        {L"ButtonBorderBrushPointerOver",
         L"ShellTaskbarItemGradientStrokeColorSecondaryBrush"},
        {L"ButtonBorderBrushPressed",
         L"ShellTaskbarItemStrokeColorTertiaryBrush"}};
    auto resources = tile.button.Resources();
    for (const auto& [target, source] : brushes) {
        auto key = winrt::box_value(hstring(source)),
             local = winrt::box_value(hstring(target));
        const std::wstring_view stateKey(target);
        const bool outline = stateKey.starts_with(L"ButtonBorder");
        // Never cache a neighboring app's transient hover/press opacity.
        M::Brush found{nullptr};
        for (auto e = sample ? sample : ui->root.try_as<FrameworkElement>();
             e && !found;
             e = M::VisualTreeHelper::GetParent(e).try_as<FrameworkElement>()) {
            auto dictionary = e.Resources();
            if (dictionary.HasKey(key))
                found = dictionary.Lookup(key).try_as<M::Brush>();
        }
        if (!found)
            if (auto app = X::Application::Current();
                app && app.Resources().HasKey(key))
                found = app.Resources().Lookup(key).try_as<M::Brush>();
        if (!found && outline) {
            HIGHCONTRASTW hc{sizeof(hc)};
            if (SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0) &&
                !(hc.dwFlags & HCF_HIGHCONTRASTON)) {
                if (!ui->transparentPlateBrush)
                    ui->transparentPlateBrush = M::SolidColorBrush(W::UI::Color{});
                found = ui->transparentPlateBrush;
            }
        }
        if (stateKey == L"ButtonBackgroundPointerOver") {
            if (found) tile.activeFill = found;
            else {
                const BYTE c = theme == X::ElementTheme::Dark ? 255 : 0;
                tile.activeFill = M::SolidColorBrush(W::UI::Color{24, c, c, c});
            }
        }
        if (found && (!resources.HasKey(local) || resources.Lookup(local) != found))
            resources.Insert(local, found);
        else if (!found && resources.HasKey(local))
            resources.Remove(local);
    }
}
// Use the native button state even when the folder flyout is closed.
static HRESULT(WINAPI* getButtonRunning)(void*, bool*) = nullptr;
static HRESULT(WINAPI* setButtonRunning)(void*, bool) = nullptr;
static HRESULT WINAPI onButtonRunning(void* button, bool value) {
    HRESULT result = setButtonRunning(button, value);
    if (SUCCEEDED(result) && !stopping)
        if (auto host = published.load())
            PostMessageW(host, kButtonRunningChanged, 0, 0);
    return result;
}
// This method belongs to ITaskListButton, which can have a different COM
// address from the object's IUnknown or its public XAML interface.
static constexpr winrt::guid taskListButtonIid{
    0x6d8e265b,
    0x363c,
    0x5067,
    {0x93, 0x85, 0x11, 0xd9, 0x4d, 0xff, 0xbe, 0x04}};
static bool canGroupClosedButton(FrameworkElement const& button) {
    if (!getButtonRunning)
        return false;
    winrt::com_ptr<::IUnknown> taskButton;
    if (FAILED(winrt::get_unknown(button)->QueryInterface(
            taskListButtonIid, taskButton.put_void())))
        return false;
    bool running = true;
    return SUCCEEDED(getButtonRunning(taskButton.get(), &running)) && !running;
}
struct PlacedButton {
    FrameworkElement element{nullptr};
    X::Thickness base{}, applied{};
    F::IInspectable local{nullptr};
    X::Data::BindingBase binding{nullptr};
    // Original space outside the element's content, before transferring
    // this cell's layout width to or from Start.
    std::optional<double> slotInset;
    double flowExtent{}, flowBase{};
};
[[clang::no_destroy]] static std::optional<std::map<void*, PlacedButton>> placedButtons;
[[clang::no_destroy]] static C::Border folderDivider{nullptr};
struct ProjectedTile {
    Button button{nullptr};
    C::Canvas layer{nullptr}, face{nullptr};
    FrameworkElement nativeHost{nullptr};
    M::TranslateTransform translation{nullptr};
    F::Rect slot{};
    Slide x;
};
struct FolderGesture {
    wstring id;
    uint32_t pointer{};
    F::Point origin{}, point{};
    bool moved{}, mouse{};
    double missedRelease{};
    bool releaseOverBar{};
    std::optional<double> grabbedX{};
    double lastContact{};
};
struct NativePress {
    uint32_t pointer;
    POINT origin;
    UINT dpi;
    bool mouse;
    FrameworkElement button{nullptr};
    std::optional<size_t> from{}, target{};
    F::Point originInRow{};
    double lastContact{};
};
struct DividerWatch {
    X::DependencyObject object;
    X::DependencyProperty property;
    int64_t token;
};
// Keep the slot geometry in layout coordinates. TransformToVisual across the
// two branches can include a compositor animation that the overlay already
// follows.
struct RowSpace {
    float x{}, y{};
    bool mirrored{};
    F::Rect map(F::Rect r) const {
        r.X = x + (mirrored ? -r.X - r.Width : r.X);
        r.Y += y;
        return r;
    }
};
static bool layoutMirrors(FrameworkElement const& child, FrameworkElement const& parent) {
    if (child.FlowDirection() == parent.FlowDirection())
        return false;
    auto map = child.TransformToVisual(parent);
    return map.TransformPoint({1, 0}).X < map.TransformPoint({0, 0}).X;
}
static RowSpace rowLayoutSpace(FrameworkElement el = ui->repeater) {
    RowSpace space;
    while (el && el != ui->root) {
        auto parent =
            M::VisualTreeHelper::GetParent(el).try_as<FrameworkElement>();
        if (!parent)
            break;
        auto offset = el.ActualOffset();
        if (layoutMirrors(el, parent)) {
            space.x = float(el.ActualWidth()) - space.x;
            space.mirrored = !space.mirrored;
        }
        space.x += offset.x;
        space.y += offset.y;
        el = parent;
    }
    auto offset = ui->overlay.ActualOffset();
    space.x -= offset.x;
    space.y -= offset.y;
    if (layoutMirrors(ui->overlay, ui->root)) {
        space.x = float(ui->overlay.ActualWidth()) - space.x;
        space.mirrored = !space.mirrored;
    }
    return space;
}
struct NormalItem {
    F::Rect bounds{};  // Unshifted layout bounds in overlay coordinates.
    wstring folder, anchorId;
    bool app{};
    FrameworkElement mover{nullptr};
    double marginPerDip{1.}, x{};
    FrameworkElement button{nullptr};
};
struct NormalRow {
    std::vector<NormalItem> items;   // Physical order before applying folder positions.
    std::vector<size_t> order;       // Committed physical order; stable throughout a drag.
    std::optional<size_t> previewGap;
    std::optional<F::Rect> taskbarBounds;
    double looseWidth{};
};
// The shell may finish reordering after PointerReleased. Never write a
// speculative index until the observed native order matches the preview.
struct PendingOrder {
    NormalRow row;
    std::vector<size_t> order;
    unsigned version{};
    bool mirrored{};
    double deadline{};
};
struct StartProjection {
    FolderPlacement side = FolderPlacement::Normal;
    FrameworkElement start{nullptr};
    std::map<wstring, ProjectedTile> tiles;
    std::vector<wstring> order;
    M::TranslateTransform line{nullptr};
    FrameworkElement watchedStart{nullptr}, watchedFolder{nullptr};
    std::vector<DividerWatch> dividerWatches;
    bool rebindDivider{}, dividerChanged{};
    F::Rect startLayout{};
    RowSpace rowSpace{};
    bool flowRejected{};
    double watchUntil{}, invalidSince{}, releaseAfter{};
    bool motion{}, nativeDragging{};
    std::optional<PendingOrder> pending;
    std::optional<NativePress> nativePress;
    M::CompositionTarget::Rendering_revoker frame;
    FolderGesture gesture;
    NormalRow normal;
    wstring ignoreClick;
    double ignoreUntil{};
};
[[clang::no_destroy]] static std::optional<StartProjection> projection;
using CompositionPreview = X::Hosting::ElementCompositionPreview;

static void stopShellMotion() {
    auto old = std::exchange(ui->shell, ShellMotion{});
    off(old.off);
    if (!old.output)
        return;
    duringCleanup([&] { old.output.Properties().StopAnimation(L"Translation"); });
    duringCleanup([&] { old.output.Properties().InsertVector3(L"Translation", {}); });
    duringCleanup([&] { CompositionPreview::SetIsTranslationEnabled(ui->overlay, false); });
    duringCleanup([&] {
        if (old.crop && old.output.Clip() == old.crop)
            old.output.Clip(nullptr);
    });
    duringCleanup([&] { old.output.StopAnimation(L"Opacity"); });
    duringCleanup([&] { old.output.Opacity(1); });
    duringCleanup([&] { ui->overlay.IsHitTestVisible(true); });
}

static bool isRowTranslation(M::Transform const& transform) {
    if (transform.try_as<M::TranslateTransform>())
        return true;
    auto group = transform.try_as<M::TransformGroup>();
    if (!group)
        return false;
    for (auto const& child : group.Children())
        if (!isRowTranslation(child))
            return false;
    return true;
}

// The Canvas remains arranged while the shell has unrealized its icons. This
// keeps its coordinate space available to the first expanded layout.
static void syncShellPresence() {
    auto& shell = ui->shell;
    if (!shell.output)
        return;
    bool visible = !ui->rootDetached, hit = visible;
    for (const auto& part : shell.offsets) {
        visible = visible && part.element.IsLoaded() &&
                  part.element.Visibility() == X::Visibility::Visible;
        visible = visible && (!part.visual || part.visual.IsVisible());
        if (!part.content)
            hit = hit && part.element.IsHitTestVisible() && part.element.Opacity() > 0;
    }
    if (shell.visible != visible) {
        shell.bases.InsertScalar(L"shown", visible ? 1.f : 0.f);
        shell.visible = visible;
    }
    if (ui->overlay.IsHitTestVisible() != (visible && hit))
        ui->overlay.IsHitTestVisible(visible && hit);
}

// Layout contributes the slot's origin once. While Explorer is arranging a
// new (possibly off-screen) row, retain the previous Y until we have actually
// placed the folder at the new layout coordinate.
static void syncShellOffsets(bool placed) {
    auto& shell = ui->shell;
    if (!shell.output)
        return;
    float anchorY = -ui->overlay.ActualOffset().y;
    for (auto& part : shell.offsets) {
        auto layout = part.element.ActualOffset();
        if (!placed)
            layout.y = part.layout.y;
        if (part.layout != layout) {
            shell.bases.InsertVector3(part.key, layout);
            part.layout = layout;
        }
        anchorY += part.layout.y;
    }
    if (anchorY != shell.anchorY) {
        shell.bases.InsertScalar(L"anchorY", anchorY);
        shell.anchorY = anchorY;
    }
}

static void startShellExpressions() {
    auto& shell = ui->shell;
    auto compositor = shell.output.Compositor();
    auto movement = compositor.CreateExpressionAnimation();
    auto fade = compositor.CreateExpressionAnimation();
    movement.SetReferenceParameter(L"bases", shell.bases);
    fade.SetReferenceParameter(L"bases", shell.bases);
    wstring formula, opacity = L"bases.shown";
    wstring origin = L"bases.anchorY", top, bottom;
    for (size_t i = 0; i < shell.offsets.size(); ++i) {
        const auto& part = shell.offsets[i];
        const wstring suffix = std::to_wstring(i);
        const wstring elementRef = L"e" + suffix, visualRef = L"v" + suffix;
        movement.SetExpressionReferenceParameter(elementRef, part.element);
        const auto& source = part.visual ? visualRef : elementRef;
        if (part.visual) {
            movement.SetReferenceParameter(visualRef, part.visual);
            fade.SetReferenceParameter(visualRef, part.visual);
        } else {
            fade.SetExpressionReferenceParameter(elementRef, part.element);
        }
        opacity += L" * " + source + L".Opacity";
        // ActualOffset is the layout origin. Translation on the UIElement and
        // the optional post-layout Translation on its visual are independent.
        wstring offset = source + (part.visual ? L".Offset" : L".ActualOffset");
        wstring x = offset + L".X + " + elementRef + L".Translation.X";
        wstring y = offset + L".Y + " + elementRef + L".Translation.Y";
        if (part.translation) {
            wstring props = L"t" + suffix;
            movement.SetReferenceParameter(props, part.visual.Properties());
            x += L" + " + props + L".Translation.X";
            y += L" + " + props + L".Translation.Y";
        }
        if (part.matrixX)
            x += L" + " + source + L".TransformMatrix._41";
        if (part.matrixY)
            y += L" + " + source + L".TransformMatrix._42";
        x = L"(" + x + L" - bases." + wstring(part.key) + L".X)";
        if (part.content || (part.slot && !shell.besideStart))
            x = L"0";
        else if (part.mirrored)
            x = L"-" + x;
        if (!formula.empty())
            formula += L" + ";
        formula += L"Vector3(" + x + L"," + y + L" - bases." + wstring(part.key) + L".Y,0)";
        if (part.clip) {
            const wstring clip = L"c" + suffix;
            movement.SetReferenceParameter(clip, part.clip);
            const wstring clipY = L"(" + origin + L" + " + clip + L".Offset.Y + " +
                                  clip + L".TransformMatrix._32)";
            const wstring edgeTop = clipY + L" + " + clip + (part.inset ? L".TopInset" : L".Top");
            const wstring edgeBottom = clipY + (part.inset ? L" + " + source + L".Size.Y - " +
                                                 clip + L".BottomInset" : L" + " + clip + L".Bottom");
            top = top.empty() ? edgeTop : L"Max(" + top + L"," + edgeTop + L")";
            bottom = bottom.empty() ? edgeBottom : L"Min(" + bottom + L"," + edgeBottom + L")";
        }
        origin += L" - (" + y + L")";
    }
    movement.Expression(formula);
    fade.Expression(opacity);
    shell.output.Properties().StartAnimation(L"Translation", movement);
    shell.output.StartAnimation(L"Opacity", fade);

    // Keep loose folders outside the row's horizontal layout range. Only
    // inherit its vertical viewport, including animated top and bottom insets.
    try {
        auto existing = shell.output.Clip();
        if (existing && existing != shell.crop)
            return;
        if (top.empty()) {
            if (shell.crop)
                shell.output.Clip(nullptr);
            shell.crop = nullptr;
        } else {
            if (!shell.crop)
                shell.crop = compositor.CreateInsetClip();
            movement.SetReferenceParameter(L"canvas", shell.output);
            movement.Expression(top);
            shell.crop.StartAnimation(L"TopInset", movement);
            movement.Expression(L"canvas.Size.Y - (" + bottom + L")");
            shell.crop.StartAnimation(L"BottomInset", movement);
            if (!existing)
                shell.output.Clip(shell.crop);
        }
    } catch (winrt::hresult_error const& ex) {
        // A shell/theme clip may not expose animatable edges. Keep following
        // the native movement and opacity even on this template.
        if (shell.crop && shell.output.Clip() == shell.crop)
            shell.output.Clip(nullptr);
        shell.crop = nullptr;
        Wh_Log(L"Taskbar row clip: %08X", static_cast<unsigned>(ex.code()));
    }
}

static bool refreshShellChannels() {
    auto& shell = ui->shell;
    bool changed = false;
    for (auto& part : shell.offsets) {
        auto transform = part.element.RenderTransform();
        const bool plain = transform && isRowTranslation(transform);
        // Scale and press transforms belong to the button itself. Explorer’s
        // independent slot Offset and Translation still apply.
        const bool matrixY = !part.slot || !transform || plain;
        const bool matrixX = !part.slot && plain && !part.flipsX;
        F::Numerics::float3 value{};
        const bool translation = part.visual && part.visual.Properties().TryGetVector3(L"Translation", value) ==
                                 Comp::CompositionGetValueStatus::Succeeded;
        // An individual icon can have its own rounded clip for hover/press.
        // The row and its ancestors define the shared tablet viewport.
        auto clip = !part.slot && part.visual ? part.visual.Clip() : nullptr;
        bool inset = clip && bool(clip.try_as<Comp::InsetClip>());
        if (clip && !inset && !clip.try_as<Comp::RectangleClip>())
            clip = nullptr;
        changed |= clip != part.clip;
        part.clip = clip;
        part.inset = inset;
        changed |= matrixY != part.matrixY || matrixX != part.matrixX ||
                   translation != part.translation;
        part.matrixY = matrixY;
        part.matrixX = matrixX;
        part.translation = translation;
    }
    return changed;
}

static void bindShellMotion(FrameworkElement anchor, bool besideStart, bool hasSlots) {
    auto& shell = ui->shell;
    try {
        // Retain a disappearing slot until the shell actually realizes the next
        // row. A template with a different Start presenter can use the row itself.
        if (!anchor && (!shell.anchor || (hasSlots && !shell.anchor.IsLoaded()))) {
            // Some templates wrap Start in a presenter with no automation ID.
            // Resolve it once, without inserting anything into the virtualized row.
            visit(ui->repeater, [&](const FrameworkElement& e) {
                if (anchor || (hasSlots && e.Visibility() != X::Visibility::Visible))
                    return false;
                if (X::Automation::AutomationProperties::GetAutomationId(e) == L"StartButton")
                    anchor = e;
                return !anchor;
            });
            if (!anchor)
                anchor = ui->repeater;
        }
        if (!anchor)
            anchor = shell.anchor;
        // Some taskbar templates animate the button's surface inside the slot.
        // Leave the Start glyph and its hover/press animation on their own.
        auto surface = anchor;
        if (anchor != ui->repeater) {
            if (M::VisualTreeHelper::GetChildrenCount(anchor) > 0) {
                auto child = M::VisualTreeHelper::GetChild(anchor, 0).try_as<FrameworkElement>();
                if (child && child.Name() == L"ExperienceToggleButtonRootPanel")
                    surface = child;
            } else if (shell.anchor == anchor && !shell.offsets.empty() && shell.offsets.front().content) {
                syncShellPresence();
                return;
            }
        }
        // A surviving button can be reparented during a template change.
        bool sameChain = shell.anchor == anchor && shell.besideStart == besideStart &&
                         !shell.offsets.empty() && shell.offsets.front().element == surface;
        for (size_t i = 0; sameChain && i < shell.offsets.size(); ++i) {
            auto expected = i + 1 == shell.offsets.size() ? FrameworkElement(ui->root) :
                                                            shell.offsets[i + 1].element;
            auto parent = M::VisualTreeHelper::GetParent(shell.offsets[i].element);
            if (!parent && !hasSlots) {
                syncShellPresence();
                return;
            }
            sameChain = parent == expected;
        }
        if (sameChain) {
            if (refreshShellChannels())
                startShellExpressions();
            syncShellPresence();
            return;
        }
        stopShellMotion();
        bool slot = true;
        auto current = surface;
        while (current && current != ui->root) {
            auto parent = M::VisualTreeHelper::GetParent(current).try_as<FrameworkElement>();
            if (!parent || shell.offsets.size() >= 40)
                break;
            if (current == ui->repeater)
                slot = false;
            auto toOverlay = parent.TransformToVisual(ui->overlay);
            bool mirrored = toOverlay.TransformPoint({1, 0}).X < toOverlay.TransformPoint({0, 0}).X;
            auto key = hstring(L"p" + std::to_wstring(shell.offsets.size()));
            // Some XAML elements only expose their animation properties via
            // IAnimationObject. Read that interface if a hand-off is unavailable.
            Comp::Visual visual{nullptr};
            try {
                visual = CompositionPreview::GetElementVisual(current);
            } catch (winrt::hresult_error const&) {
            }
            shell.offsets.push_back({current, visual, key, current.ActualOffset(),
                                     slot, current == surface && surface != anchor, mirrored,
                                     current.FlowDirection() != parent.FlowDirection()});
            current = parent;
        }
        if (current != ui->root || slot || shell.offsets.empty()) {
            stopShellMotion();
            return;
        }
        shell.anchor = anchor;
        shell.besideStart = besideStart;
        shell.output = CompositionPreview::GetElementVisual(ui->overlay);
        shell.bases = shell.output.Compositor().CreatePropertySet();
        shell.bases.InsertScalar(L"shown", 1.f);
        shell.bases.InsertScalar(L"anchorY", 0.f);
        for (auto& part : shell.offsets)
            shell.bases.InsertVector3(part.key, part.layout);
        syncShellOffsets(true);
        refreshShellChannels();
        CompositionPreview::SetIsTranslationEnabled(ui->overlay, true);
        startShellExpressions();
        auto changed = [](auto&&, auto&&) {
            if (!stopping && ui)
                duringCleanup(syncShellPresence);
        };
        for (const auto& part : shell.offsets) {
            auto e = part.element;
            for (const auto& prop : {X::UIElement::VisibilityProperty(), X::UIElement::IsHitTestVisibleProperty(),
                                     X::UIElement::OpacityProperty()}) {
                auto token = e.RegisterPropertyChangedCallback(prop, changed);
                shell.off.push_back([e, prop, token] { e.UnregisterPropertyChangedCallback(prop, token); });
            }
            auto unloaded = e.Unloaded(changed);
            shell.off.push_back([e, unloaded] { e.Unloaded(unloaded); });
            auto loaded = e.Loaded(changed);
            shell.off.push_back([e, loaded] { e.Loaded(loaded); });
        }
        syncShellPresence();
    } catch (...) {
        Wh_Log(L"Taskbar row animation binding: %08X", winrt::to_hresult());
        stopShellMotion();
    }
}
static Button projectedButton(const wstring& id) {
    auto it = projection->tiles.find(id);
    return it != projection->tiles.end() ? it->second.button : Button{nullptr};
}
struct HeldProperty {
    FrameworkElement host;
    X::DependencyProperty property;
    F::IInspectable prior;
    X::Data::BindingBase binding{nullptr};
};
[[clang::no_destroy]] static std::optional<std::vector<HeldProperty>> proxyProperties;
static void restoreProxy(HeldProperty const& p) {
    auto value = p.host.ReadLocalValue(p.property);
    if (!value || value == X::DependencyProperty::UnsetValue())
        return;
    if (p.property == X::UIElement::OpacityProperty()) {
        if (winrt::unbox_value<double>(value) != 0)
            return;
    } else if (p.property == X::Automation::AutomationProperties::
                                 AccessibilityViewProperty()) {
        if (winrt::unbox_value<X::Automation::Peers::AccessibilityView>(
                value) != X::Automation::Peers::AccessibilityView::Raw)
            return;
    } else if (winrt::unbox_value<bool>(value))
        return;
    if (p.binding)
        p.host.SetBinding(p.property, p.binding);
    else if (p.prior == X::DependencyProperty::UnsetValue())
        p.host.ClearValue(p.property);
    else
        p.host.SetValue(p.property, p.prior);
}
static void syncProxies(const std::map<wstring, FrameworkElement>& hosts) {
    for (auto i = proxyProperties->begin(); i != proxyProperties->end();) {
        if (std::any_of(hosts.begin(), hosts.end(),
                        [&](auto& entry) { return entry.second == i->host; })) {
            ++i;
            continue;
        }
        try {
            restoreProxy(*i);
        } catch (...) {
        }
        i = proxyProperties->erase(i);
    }
    for (const auto& [id, host] : hosts) {
        auto hold = [&](X::DependencyProperty const& property,
                        F::IInspectable const& value) {
            if (std::any_of(proxyProperties->begin(), proxyProperties->end(),
                            [&](auto& p) {
                                return p.host == host && p.property == property;
                            }))
                return;
            auto prior = host.ReadLocalValue(property);
            auto expr = host.GetBindingExpression(property);
            host.SetValue(property, value);
            proxyProperties->push_back(
                {host, property, prior, expr ? expr.ParentBinding() : nullptr});
        };
        hold(X::UIElement::OpacityProperty(), winrt::box_value(0.0));
        hold(X::UIElement::IsHitTestVisibleProperty(), winrt::box_value(false));
        if (host.try_as<C::Control>())
            hold(C::Control::IsTabStopProperty(), winrt::box_value(false));
        hold(X::Automation::AutomationProperties::AccessibilityViewProperty(),
             winrt::box_value(X::Automation::Peers::AccessibilityView::Raw));
    }
}
static void stopPlacementFrames() noexcept {
    if (projection)
        projection->frame.revoke();
}
static void unwatchDivider() {
    for (const auto& watch : projection->dividerWatches) {
        try {
            watch.object.UnregisterPropertyChangedCallback(watch.property,
                                                           watch.token);
        } catch (...) {
        }
    }
    projection->dividerWatches.clear();
    projection->watchedStart = nullptr;
    projection->watchedFolder = nullptr;
}
static bool suppressFolderClick(const wstring& id) {
    return (projection->gesture.id == id && projection->gesture.moved) ||
           (projection->ignoreClick == id &&
            motionTime() < projection->ignoreUntil);
}
static void endFolderGesture(bool commit);
static void clearProjectedTiles() {
    stopPlacementFrames();
    unwatchDivider();
    for (auto& [id, t] : projection->tiles) {
        if (t.layer) {
            duringCleanup([&] { detach(t.face, t.button); });
            duringCleanup([&] { detach(ui->overlay, t.layer); });
        }
    }
    for (auto& tile : ui->tiles) {
        if (!projection->tiles.contains(tile.id))
            continue;
        try {
            followNativeMotion(tile, nullptr);
        } catch (...) {
        }
    }
    *projection = StartProjection{};
}

static void removeProjectedTile(const wstring& id) {
    auto it = projection->tiles.find(id);
    if (it == projection->tiles.end())
        return;
    if (projection->gesture.id == id)
        endFolderGesture(false);
    if (projection->watchedFolder == it->second.button)
        unwatchDivider();
    detach(it->second.face, it->second.button);
    detach(ui->overlay, it->second.layer);
    projection->tiles.erase(it);
    std::erase(projection->order, id);
    if (projection->tiles.empty()) {
        stopPlacementFrames();
        projection->normal = {};
    }
}
// A posture or theme change can replace only one component of Margin.
static X::Thickness withoutPlacement(const PlacedButton& p, X::Thickness current) {
    if (current.Left == p.applied.Left)
        current.Left = p.base.Left;
    if (current.Right == p.applied.Right)
        current.Right = p.base.Right;
    return current;
}
static void restorePosition(const PlacedButton& p) {
    const auto current = p.element.Margin();
    if (current != p.applied) {
        const auto clean = withoutPlacement(p, current);
        if (clean != current && !p.element.GetBindingExpression(FrameworkElement::MarginProperty()))
            p.element.Margin(clean);
        return;
    }
    auto property = FrameworkElement::MarginProperty();
    if (p.binding)
        p.element.SetBinding(property, p.binding);
    else if (!p.local || p.local == X::DependencyProperty::UnsetValue())
        p.element.ClearValue(property);
    else
        p.element.SetValue(property, p.local);
}
static void clearFolderPlacement() {
    stopPlacementFrames();
    if (projection->side == FolderPlacement::Normal && projection->tiles.empty() &&
        projection->gesture.id.empty() && placedButtons->empty() &&
        proxyProperties->empty() && !folderDivider)
        return;
    duringCleanup(clearProjectedTiles);
    duringCleanup([] { syncProxies({}); });
    for (auto& [key, p] : *placedButtons)
        try {
            restorePosition(p);
        } catch (...) {
        }
    placedButtons->clear();
    if (folderDivider) {
        duringCleanup([] { detach(ui->overlay, folderDivider); });
        folderDivider = nullptr;
    }
}
struct BarSlot {
    FrameworkElement element{nullptr};
    wstring folder;
    F::Rect rect{};
    double x{}, target{};
    bool start = false;
    FrameworkElement normalButton{nullptr};
    hstring normalType, automationId;
    bool transformedPresenter = false;
};
static FrameworkElement repeaterChild(FrameworkElement child) {
    while (child) {
        auto parent = M::VisualTreeHelper::GetParent(child);
        if (parent == ui->repeater)
            return child;
        child = parent.try_as<FrameworkElement>();
    }
    return nullptr;
}
static double nativeCellWidth(FrameworkElement const& e, double allotted) {
    auto it = placedButtons->find(winrt::get_abi(e));
    if (it != placedButtons->end() && it->second.slotInset) {
        const auto& p = it->second;
        auto native = withoutPlacement(p, e.Margin());
        return std::max(0., e.ActualWidth() + *p.slotInset +
                            (native.Left - p.base.Left) + (native.Right - p.base.Right));
    }
    return allotted;
}
static void shiftButton(FrameworkElement const& e, double offset, double extent = 0) {
    auto key = winrt::get_abi(e);
    auto [it, added] = placedButtons->try_emplace(key);
    auto& p = it->second;
    auto current = e.Margin();
    if (added || current != p.applied) {
        auto property = FrameworkElement::MarginProperty();
        auto expression = e.GetBindingExpression(property);
        auto base = added ? current : withoutPlacement(p, current);
        auto local = base == current ? e.ReadLocalValue(property) : winrt::box_value(base);
        auto inset = p.slotInset;
        if (inset)
            *inset += (base.Left - p.base.Left) + (base.Right - p.base.Right);
        p = {e, base, current, local, expression ? expression.ParentBinding() : nullptr, inset};
    }
    if (extent && !p.slotInset)
        p.slotInset = C::Primitives::LayoutInformation::GetLayoutSlot(e).Width - e.ActualWidth();
    else if (!extent)
        p.slotInset.reset();
    auto next = p.base;
    next.Left += offset;
    next.Right += extent - offset;
    if (current != next)
        e.Margin(next);
    p.applied = next;
}
static void restoreUnusedPositions(const std::set<void*>& shifted) {
    for (auto it = placedButtons->begin(); it != placedButtons->end();) {
        if (shifted.contains(it->first)) {
            ++it;
            continue;
        }
        restorePosition(it->second);
        it = placedButtons->erase(it);
    }
}
static F::Rect unshiftedBoundsIn(const FrameworkElement& button, const FrameworkElement& relative) {
    auto bounds = layoutBoundsIn(button, relative);
    if (placedButtons->empty())
        return bounds;
    for (auto e = button; e && e != relative;) {
        auto parent = M::VisualTreeHelper::GetParent(e).try_as<FrameworkElement>();
        if (!parent)
            break;
        auto it = placedButtons->find(winrt::get_abi(e));
        if (it != placedButtons->end() && e.Margin() == it->second.applied) {
            // A margin edit and XAML's next arrange can land on different
            // frames. Recover the unshifted origin from the allotted slot.
            const auto slot = C::Primitives::LayoutInformation::GetLayoutSlot(e);
            const auto& base = it->second.base;
            const double spare = std::max(0., slot.Width - it->second.flowExtent - base.Left - base.Right - e.ActualWidth());
            const auto align = e.HorizontalAlignment();
            const auto inset = base.Left + (align == X::HorizontalAlignment::Left ? 0. :
                                            align == X::HorizontalAlignment::Right ? spare : spare / 2.);
            auto map = parent.TransformToVisual(relative);
            bounds.X += map.TransformPoint({float(slot.X + inset), 0}).X -
                        map.TransformPoint({e.ActualOffset().x, 0}).X;
            break;
        }
        e = parent;
    }
    return bounds;
}
static F::Rect normalButtonBounds(const FrameworkElement& button,
                                  const FrameworkElement& transformedPresenter = nullptr) {
    if (!transformedPresenter)
        return unshiftedBoundsIn(button, ui->repeater);
    // Use the layout slot of a transformed wrapper when measuring its button.
    // Transient hover and press transforms must not move placement boundaries.
    auto inner = unshiftedBoundsIn(button, transformedPresenter);
    auto outer = unshiftedBoundsIn(transformedPresenter, ui->repeater);
    if (layoutMirrors(transformedPresenter, ui->repeater))
        inner.X = outer.Width - inner.X - inner.Width;
    inner.X += outer.X;
    inner.Y += outer.Y;
    return inner;
}
static bool usableAnchor(FrameworkElement const& e) {
    return e && e.ActualWidth() >= 2 &&
           e.Visibility() == X::Visibility::Visible;
}

static constexpr float folderSlotWidth = 40;

struct AppRow {
    RowSpace space;
    double width{}, left{}, right{};
    std::optional<F::Rect> start;
    FrameworkElement motionAnchor{nullptr};
    std::vector<BarSlot> slots;
    std::set<void*> sharedAppSlots;
    bool embeddedTray = false;
    size_t folderSample{};
    float folderWidth = folderSlotWidth, folderGap{};
    double folderPitch() const { return folderWidth + folderGap; }

    F::Rect map(double x, float y, float w, float h) const {
        return space.map({float(space.mirrored ? width - x - w : x), y, w, h});
    }
    F::Rect folderRect(double x) const {
        const auto& cell = slots[folderSample].rect;
        return map(x, cell.Y, folderWidth, cell.Height);
    }
};

// Use layout DIPs for the slot, the hit surface and the reserved margin.
// A labeled app or a distant Widgets button is not a sample of icon spacing.
static void measureFolderCell(AppRow& row, bool normalOrder) {
    if (row.slots.empty())
        return;
    auto start = std::ranges::find(row.slots, true, &BarSlot::start);
    const BarSlot* sample = start == row.slots.end() ? nullptr : &*start;
    auto isApp = [](const BarSlot& slot) {
        return slot.normalType == L"Taskbar.TaskListButton" ||
               std::wstring_view(slot.automationId).starts_with(L"Appid:");
    };
    if (normalOrder) {
        const double compactLimit = 1.5 * (sample ? sample->rect.Width : row.slots.front().rect.Height);
        const BarSlot* compact = nullptr;
        for (const auto& slot : row.slots) {
            if (isApp(slot) && slot.rect.Width <= compactLimit &&
                slot.x >= row.left - 1 && slot.x + slot.rect.Width <= row.right + 1 &&
                (!compact || slot.rect.Width < compact->rect.Width))
                compact = &slot;
        }
        if (compact)
            sample = compact;
    }
    if (!sample)
        return;
    row.folderSample = size_t(sample - row.slots.data());
    row.folderWidth = sample->rect.Width;
    double nearest = sample->rect.Width, nearestApp = nearest;
    for (const auto& slot : row.slots) {
        if (&slot == sample)
            continue;
        const double gap = slot.x >= sample->x ? slot.x - sample->x - sample->rect.Width :
                                                 sample->x - slot.x - slot.rect.Width;
        if (normalOrder ? gap <= -std::min(slot.rect.Width, sample->rect.Width) / 2 : gap < -1)
            continue;
        nearest = std::min(nearest, gap);
        if (isApp(slot))
            nearestApp = std::min(nearestApp, gap);
    }
    if (normalOrder && nearestApp < sample->rect.Width)
        nearest = nearestApp;
    if (nearest < sample->rect.Width)
        row.folderGap = float(normalOrder ? nearest : std::max(0., nearest));
}

static FrameworkElement notificationArea(const FrameworkElement& e) {
    auto isTray = [](const FrameworkElement& element) {
        return element &&
               (winrt::get_class_name(element) == L"SystemTray.SystemTrayFrame" ||
                element.Name() == L"SystemTrayFrame");
    };
    if (isTray(e))
        return e;
    if (auto wrapper = e.try_as<C::ContentControl>()) {
        auto content = wrapper.Content().try_as<FrameworkElement>();
        if (isTray(content))
            return content;
    }
    return nullptr;
}

// Inventory includes collapsed group members. Geometry only includes the first
// visible button in each branch. Track those two conditions independently.
template <typename Record>
static void walkAppButtons(const X::DependencyObject& node, std::vector<NativeButton>* inventory,
                           bool measure, const Record& record, int depth = 0) {
    if (!node || depth > 40)
        return;
    if (auto e = node.try_as<FrameworkElement>()) {
        const auto type = winrt::get_class_name(e);
        const bool task = type == L"Taskbar.TaskListButton";
        const bool collect = task && inventory;
        measure = measure && e.Visibility() == X::Visibility::Visible;
        const bool button = measure && (task || e.try_as<C::Primitives::ButtonBase>());
        const bool occupiesSlot = button && e.ActualWidth() >= 2 && e.ActualHeight() >= 2;
        if (collect || occupiesSlot) {
            const auto aid = X::Automation::AutomationProperties::GetAutomationId(e);
            if (collect) {
                auto id = appKeyFromAutomationId(aid);
                if (!id.empty())
                    inventory->push_back({e, std::move(id)});
            }
            if (occupiesSlot)
                record(e, type, aid);
        }
        if (task || type == L"SystemTray.SystemTrayFrame")
            inventory = nullptr;
        if (button)
            measure = false;
        if (!inventory && !measure)
            return;
    }
    const int count = M::VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < count; ++i)
        walkAppButtons(M::VisualTreeHelper::GetChild(node, i), inventory, measure, record, depth + 1);
}
static void collectAppButtons(const X::DependencyObject& node, std::vector<NativeButton>* inventory,
                              int depth = 0) {
    if (inventory)
        walkAppButtons(node, inventory, false, [](const auto&, const auto&, const auto&) {}, depth);
}
static AppRow inspectAppRow(bool normalOrder = false, std::vector<NativeButton>* inventory = nullptr) {
    AppRow row;
    if (!ui->repeater || (row.width = ui->repeater.ActualWidth()) < 2) {
        collectAppButtons(ui->repeater, inventory);
        return row;
    }
    row.space = rowLayoutSpace();
    const auto origin = row.map(0, 0, 0, 0).X;
    row.left = -origin;
    row.right = ui->overlay.ActualWidth() - origin;
    if (normalOrder && ui->overlay.ActualWidth() < 2 && ui->frame.ActualWidth() >= 2) {
        const auto frame = ui->frame.TransformToVisual(ui->overlay).TransformBounds(
            {0, 0, float(ui->frame.ActualWidth()), float(ui->frame.ActualHeight())});
        row.left = frame.X - origin;
        row.right = row.left + frame.Width;
    }
    std::optional<F::Rect> trayBounds;
    auto recordTray = [&](const FrameworkElement& tray) {
        if (!usableAnchor(tray) || tray.ActualHeight() < 2 ||
            !M::VisualTreeHelper::GetParent(tray))
            return false;
        trayBounds = layoutBoundsIn(tray, ui->overlay);
        return true;
    };
    const auto count = M::VisualTreeHelper::GetChildrenCount(ui->repeater);
    row.slots.reserve(count);
    for (int i = 0; i < count; ++i) {
        auto node = M::VisualTreeHelper::GetChild(ui->repeater, i);
        // Beside Start the slots are the direct children, but app identities
        // can be nested or collapsed. Collect both in the same row traversal.
        if (!normalOrder && inventory) {
            const size_t before = inventory->size();
            collectAppButtons(node, inventory, 1);
            if (inventory->size() - before > 1)
                row.sharedAppSlots.insert(winrt::get_abi(node));
        }
        auto e = node.try_as<FrameworkElement>();
        if (!e) {
            if (normalOrder)
                collectAppButtons(node, inventory);
            continue;
        }
        // On newer taskbars the notification area shares the app repeater.
        if (auto tray = notificationArea(e)) {
            row.embeddedTray = true;
            if (usableAnchor(e) && !recordTray(tray) && tray != e)
                recordTray(e);
            if (normalOrder)
                collectAppButtons(e, inventory);
            continue;
        }
        std::optional<bool> transformedPresenter;
        auto record = [&](const FrameworkElement& button, F::Rect r,
                          const hstring& type, const hstring& aid) {
            if (aid == L"StartButton")
                row.motionAnchor = button;
            // A represented pin can give its width to Start and still have a
            // full-size visual. Keep that pin discoverable on the next pass.
            const bool folded = !normalOrder && r.Width < 2 && nativeCellWidth(e, r.Width) >= 2;
            if ((!folded && (r.Width < 2 || r.X + r.Width <= 0)) ||
                (folded && r.X < -1) || r.Height < 2 || r.Y + r.Height <= 0 || r.X >= row.width + 1)
                return;
            const bool start = aid == L"StartButton";
            if (start)
                row.start = r;
            const auto x = row.space.mirrored ? row.width - r.X - r.Width : r.X;
            row.slots.push_back({e, {}, r, x, x, start, normalOrder ? button : nullptr, type, aid,
                                 transformedPresenter.value_or(false)});
        };
        if (!normalOrder) {
            if (e.Visibility() == X::Visibility::Visible && e.ActualWidth() >= 2 && e.ActualHeight() >= 2)
                record(e, C::Primitives::LayoutInformation::GetLayoutSlot(e), {},
                       X::Automation::AutomationProperties::GetAutomationId(e));
            continue;
        }
        // A repeater child can be a stretched presenter or an empty spacer.
        // Its layout slot is not the occupied rectangle of a taskbar button.
        walkAppButtons(e, inventory, true, [&](const auto& child, const auto& type, const auto& aid) {
            if (child != e && !transformedPresenter.has_value())
                transformedPresenter = bool(e.RenderTransform());
            record(child, normalButtonBounds(child, transformedPresenter.value_or(false) ? e : nullptr), type, aid);
        });
    }
    if (row.slots.empty())
        return row;
    // The shell has already arranged the extra width given to each real
    // app presenter. Remove it once from our logical coordinates. A layout
    // which ignores the requested reservation uses the legacy projection.
    if (normalOrder && !placedButtons->empty()) {
        std::vector<std::pair<double,double>> reservations;
        for (auto& [key, p] : *placedButtons) {
            if (!(p.flowExtent > 0) || M::VisualTreeHelper::GetParent(p.element) != ui->repeater)
                continue;
            const auto slot = C::Primitives::LayoutInformation::GetLayoutSlot(p.element);
            const double granted = slot.Width - nativeCellWidth(p.element, slot.Width);
            if (p.element.Margin() != p.applied || std::abs(granted - p.flowExtent) > 1.25 ||
                std::abs(slot.Width - p.flowBase - p.flowExtent) > 1.25 ||
                p.element.ActualWidth() < 2) {
                projection->flowRejected = true;
                break;
            }
            reservations.emplace_back(slot.X + slot.Width - .5, p.flowExtent);
        }
        if (projection->flowRejected && std::ranges::any_of(*placedButtons,
                [](const auto& entry) { return entry.second.flowExtent > 0; })) {
            restoreUnusedPositions({});
            ui->repeater.UpdateLayout();
            return inspectAppRow(normalOrder);
        }
        for (auto& slot : row.slots) {
            if (reservations.empty()) break;
            auto layout = C::Primitives::LayoutInformation::GetLayoutSlot(slot.element);
            for (auto [end, width] : reservations)
                if (layout.X >= end) {
                    slot.x -= width;
                    slot.rect.X -= float(width);
                }
        }
    }
    const auto reference = row.start.value_or(row.slots.front().rect);
    const auto y = reference.Y + reference.Height / 2;
    std::erase_if(row.slots, [y](const BarSlot& s) {
        return y < s.rect.Y || y >= s.rect.Y + s.rect.Height;
    });
    if (!row.embeddedTray) {
        auto siblings = ui->root.Children();
        for (const auto& child : siblings) {
            auto e = child.try_as<FrameworkElement>();
            if (e && e != ui->repeater && e != ui->overlay)
                recordTray(notificationArea(e));
        }
    }
    if (normalOrder && !trayBounds && ui->primary) {
        HWND notify = FindWindowExW(ui->primary, nullptr, L"TrayNotifyWnd", nullptr);
        RECT area{}, overlay{};
        if (notify && IsWindowVisible(notify) && GetWindowRect(notify, &area) &&
            anchorScreenRect(ui->primary, ui->overlay, overlay)) {
            const auto scale = ui->overlay.XamlRoot().RasterizationScale();
            trayBounds = F::Rect{float((area.left - overlay.left) / scale),
                                 float((area.top - overlay.top) / scale),
                                 float((area.right - area.left) / scale),
                                 float((area.bottom - area.top) / scale)};
        }
    }
    if (trayBounds && y + row.space.y >= trayBounds->Y &&
        y + row.space.y < trayBounds->Y + trayBounds->Height) {
        const auto appCenter = row.space.map(reference).X + reference.Width / 2;
        if (trayBounds->X + trayBounds->Width / 2 > appCenter)
            row.right = std::min(row.right, double(trayBounds->X - origin));
        else
            row.left = std::max(row.left, double(trayBounds->X +
                                                trayBounds->Width - origin));
    }
    measureFolderCell(row, normalOrder);
    if (!normalOrder && row.start && !row.slots.empty()) {
        const auto& sample = row.slots[row.folderSample];
        row.folderWidth = float(nativeCellWidth(sample.element, row.folderWidth));
    }
    return row;
}

static std::pair<double, double> appRowExtent(const AppRow& row) {
    double begin = row.slots.front().x, end = begin;
    for (const auto& slot : row.slots) {
        begin = std::min(begin, slot.x);
        end = std::max(end, slot.x + slot.rect.Width);
    }
    return {begin, end};
}

static std::optional<double> looseFolderOrigin(const AppRow& row,
                                                double begin, double end,
                                                double total) {
    const auto left = begin - total;
    if (row.space.mirrored && left >= row.left)
        return left;
    if (end + total <= row.right)
        return end;
    if (left >= row.left)
        return left;
    return std::nullopt;
}

static std::optional<double> folderRunOrigin(const AppRow& row, double begin, double end,
                                               size_t count) {
    auto x = looseFolderOrigin(row, begin, end, count * row.folderPitch());
    if (x && *x >= end)
        *x += row.folderGap;
    return x;
}

static std::vector<double> normalFolderPositions(const AppRow& row, size_t count) {
    std::vector<double> positions;
    if (!count || row.slots.empty() || row.right <= row.left)
        return positions;
    const auto [begin, end] = appRowExtent(row);
    const double pitch = row.folderPitch();
    auto append = [&](double x, size_t n) {
        for (size_t i = 0; i < n; ++i)
            positions.push_back(x + i * pitch);
    };
    // The usual case is a contiguous app row with room at its trailing end.
    if (begin >= row.left && end <= row.right) {
        if (auto x = folderRunOrigin(row, begin, end, count)) {
            append(*x, count);
            if (row.space.mirrored)
                std::reverse(positions.begin(), positions.end());
            return positions;
        }
    }

    // Keep the native gap on both sides of occupied slots, also when a folder
    // fits between an isolated Widgets button and the first app.
    std::vector<std::pair<double, double>> occupied, gaps;
    for (const auto& slot : row.slots)
        occupied.emplace_back(slot.x - row.folderGap, slot.x + slot.rect.Width + row.folderGap);
    std::sort(occupied.begin(), occupied.end());
    double edge = row.left;
    auto addGap = [&](double right) {
        if (right - edge >= row.folderWidth)
            gaps.emplace_back(edge, right);
    };
    for (const auto& [left, right] : occupied) {
        if (edge >= row.right)
            break;
        addGap(std::min(left, row.right));
        edge = std::max(edge, right);
    }
    addGap(row.right);
    if (!row.space.mirrored)
        std::reverse(gaps.begin(), gaps.end());
    auto capacity = [&](double left, double right) {
        return size_t(1 + (right - left - row.folderWidth) / pitch);
    };
    auto fill = [&](double left, double right, size_t n) {
        const double x = row.space.mirrored ? right - row.folderWidth - (n - 1) * pitch : left;
        append(x, n);
    };
    for (const auto& [left, right] : gaps) {
        if (capacity(left, right) >= count) {
            fill(left, right, count);
            break;
        }
    }
    if (positions.empty()) {
        for (const auto& [left, right] : gaps) {
            fill(left, right, std::min(count - positions.size(), capacity(left, right)));
            if (positions.size() == count)
                break;
        }
    }
    std::sort(positions.begin(), positions.end());
    if (row.space.mirrored)
        std::reverse(positions.begin(), positions.end());
    return positions;
}

// Store neighbors in reading order so the position survives changes earlier
// in the row. The rank disambiguates repeated IDs and covers missing anchors.
static size_t normalAnchorGap(const NormalPosition& pos, const std::vector<wstring>& anchors) {
    size_t best = std::min(static_cast<size_t>(pos.index), anchors.size());
    int bestScore = 0;
    for (size_t i = 0; i <= anchors.size(); ++i) {
        int score = 0;
        if (i && !pos.previous.empty() && equal(pos.previous, anchors[i - 1]))
            ++score;
        if (i < anchors.size() && !pos.next.empty() && equal(pos.next, anchors[i]))
            score += 2;
        if (score > bestScore ||
            (score == bestScore && std::abs(double(i) - pos.index) < std::abs(double(best) - pos.index))) {
            bestScore = score;
            best = i;
        }
    }
    return best;
}
static std::vector<size_t> normalItemOrder(const std::vector<NormalItem>& items,
                                           const Model& model, bool mirrored) {
    std::vector<size_t> native;
    std::vector<wstring> anchors;
    std::map<wstring, std::pair<size_t, size_t>> folders;
    for (size_t k = 0; k < items.size(); ++k) {
        const size_t i = mirrored ? items.size() - 1 - k : k;
        const auto& item = items[i];
        if (!item.folder.empty()) {
            folders.emplace(item.folder, std::pair{i, native.size()});
            continue;
        }
        anchors.push_back(item.anchorId);
        native.push_back(i);
    }
    std::vector<std::vector<size_t>> at(native.size() + 1);
    std::vector<int> peerOrder(items.size(), std::numeric_limits<int>::max());
    for (const auto& f : model) {
        auto it = folders.find(f.id);
        if (it == folders.end())
            continue;
        auto [i, boundary] = it->second;
        if (f.normal.index >= 0)
            boundary = normalAnchorGap(f.normal, anchors);
        at[boundary].push_back(i);
        if (f.normal.peer >= 0)
            peerOrder[i] = f.normal.peer;
    }
    std::vector<size_t> order;
    order.reserve(items.size());
    for (size_t k = 0; k <= native.size(); ++k) {
        std::sort(at[k].begin(), at[k].end(), [&](size_t a, size_t b) {
            if (peerOrder[a] != peerOrder[b])
                return peerOrder[a] < peerOrder[b];
            return mirrored ? a > b : a < b;
        });
        order.insert(order.end(), at[k].begin(), at[k].end());
        if (k < native.size())
            order.push_back(native[k]);
    }
    if (mirrored)
        std::reverse(order.begin(), order.end());
    return order;
}
static std::vector<double> normalItemPositions(const NormalRow& row,
                                               const std::vector<size_t>& order) {
    if (order.empty())
        return {};
    std::vector<double> positions(order.size());
    double x = row.items.front().bounds.X;
    for (size_t k = 0; k < order.size(); ++k) {
        if (k) {
            const auto& previous = row.items[k - 1].bounds;
            x += row.items[k].bounds.X - previous.X - previous.Width;
        }
        positions[order[k]] = x;
        x += row.items[order[k]].bounds.Width;
    }
    return positions;
}
// Use the nearest possible resting slot for the grabbed item. Inserting past
// a neighbor moves that slot by the neighbor's width plus the layout gap.
// The logical row stays frozen while either an app or a folder is dragged.
static std::optional<size_t> normalDragTarget(const NormalRow& row, size_t from,
                                              double dx, F::Point pointer) {
    const auto& source = row.items[row.order[from]];
    const auto lane = row.taskbarBounds.value_or(source.bounds);
    const auto& first = row.items[row.order.front()];
    const auto& last = row.items[row.order.back()];
    if (pointer.Y < lane.Y || pointer.Y >= lane.Y + lane.Height ||
        pointer.X < first.x || pointer.X >= last.x + last.bounds.Width)
        return {};
    const int direction = dx < 0 ? -1 : 1;
    double travelled = 0;
    size_t index = from;
    while ((direction < 0 && index > 0) || (direction > 0 && index + 1 < row.order.size())) {
        const size_t next = direction < 0 ? index - 1 : index + 1;
        const auto& neighbor = row.items[row.order[next]];
        if (!neighbor.app && neighbor.folder.empty())
            break;
        const size_t seam = std::min(index, next);
        const auto& left = row.items[seam].bounds;
        const double gap = row.items[seam + 1].bounds.X - left.X - left.Width;
        const double step = neighbor.bounds.Width + gap;
        if (step <= 0 || std::abs(dx) < travelled + step / 2)
            break;
        index = next;
        travelled += step;
    }
    return index;
}
static std::vector<size_t> moveNormalItem(std::vector<size_t> order, size_t from, size_t to) {
    if (from < to)
        std::rotate(order.begin() + from, order.begin() + from + 1, order.begin() + to + 1);
    else if (to < from)
        std::rotate(order.begin() + to, order.begin() + from, order.begin() + from + 1);
    return order;
}
static NormalPosition normalPositionFor(const NormalRow& row, const std::vector<size_t>& order,
                                        const wstring& id, bool mirrored) {
    NormalPosition pos{0};
    bool seen = false;
    for (size_t k = 0; k < order.size(); ++k) {
        const auto& item = row.items[order[mirrored ? order.size() - 1 - k : k]];
        if (item.folder == id)
            seen = true;
        if (!item.folder.empty())
            continue;
        if (seen) {
            pos.next = item.anchorId;
            break;
        }
        ++pos.index;
        pos.previous = item.anchorId;
    }
    return pos;
}
static std::vector<wstring> normalDropPeers(const NormalRow& row, const std::vector<size_t>& order,
                                            size_t dropped, bool mirrored) {
    size_t first = dropped, last = dropped + 1;
    while (first && !row.items[order[first - 1]].folder.empty())
        --first;
    while (last < order.size() && !row.items[order[last]].folder.empty())
        ++last;
    std::vector<wstring> peers;
    for (size_t k = first; k < last; ++k)
        peers.push_back(row.items[order[k]].folder);
    if (mirrored)
        std::reverse(peers.begin(), peers.end());
    return peers;
}
static void storeNormalDrop(Model& model, const wstring& id, const NormalPosition& position,
                            const std::vector<wstring>& peerIds) {
    auto* folder = lookup(model, id);
    if (!folder)
        return;
    folder->normal = position;
    // Break ties within this gap alone. The folder list also supplies the
    // default loose slots and the order used by the two Start placements.
    if (peerIds.size() < 2)
        return;
    for (size_t k = 0; k < peerIds.size(); ++k)
        if (auto* peer = lookup(model, peerIds[k]))
            peer->normal.peer = static_cast<int>(k);
}

// A moved app can change a folder's neighbors without crossing the folder.
// Include the complete peer run. Leave unrelated / overflow anchors untouched.
static bool reanchorNormalOrder(Model& model, const NormalRow& row,
                                const std::vector<size_t>& order, bool rtl) {
    bool changed = false;
    for (size_t k = 0; k < order.size(); ++k) {
        const auto& id = row.items[order[k]].folder;
        if (id.empty())
            continue;
        auto f = lookup(model, id);
        if (!f)
            continue;
        auto pos = normalPositionFor(row, order, id, rtl);
        auto peers = normalDropPeers(row, order, k, rtl);
        auto old = normalPositionFor(row, row.order, id, rtl);
        auto oldIndex = size_t(std::find(row.order.begin(), row.order.end(), order[k]) - row.order.begin());
        if (pos == old && peers == normalDropPeers(row, row.order, oldIndex, rtl))
            continue;
        if (peers.size() > 1)
            pos.peer = int(std::find(peers.begin(), peers.end(), id) - peers.begin());
        if (f->normal != pos) {
            f->normal = std::move(pos);
            changed = true;
        }
    }
    return changed;
}
static std::vector<wstring> observedApps(const NormalRow& row, const std::vector<size_t>& order) {
    std::vector<wstring> keys;
    for (auto i : order)
        if (row.items[i].folder.empty())
            keys.push_back(row.items[i].anchorId);
    return keys;
}
static void reconcileNativeOrder(const NormalRow& actual, bool rtl) {
    auto& p = projection->pending;
    if (!p)
        return;
    if (p->version != revision || p->mirrored != rtl || stopping) {
        p.reset();
        return;
    }
    const auto expected = observedApps(p->row, p->order);
    const auto seen = observedApps(actual, actual.order);
    if (seen != expected) {
        if (motionTime() < p->deadline) {
            requestLayout();
            return;
        }
        // A cancelled or externally changed shell order wins.
        p.reset();
        return;
    }
    auto drop = std::move(*p);
    p.reset();
    Model check = groups;
    if (reanchorNormalOrder(check, drop.row, drop.order, rtl))
        edit([&](Model& m) { reanchorNormalOrder(m, drop.row, drop.order, rtl); });
}

static FrameworkElement appRowSlot(const AppRow& row,
                                   const FrameworkElement& host) {
    if (!usableAnchor(host))
        return nullptr;
    auto child = repeaterChild(host);
    auto slot = std::find_if(row.slots.begin(), row.slots.end(), [&](const BarSlot& s) {
        return s.element == child && (!s.normalButton || s.normalButton == host);
    });
    if (slot == row.slots.end() || slot->start || slot->x < row.left - 1 ||
        slot->x + slot->rect.Width > row.right + 1)
        return nullptr;
    return child;
}

static double centerX(F::Rect rect) {
    return rect.X + rect.Width / 2.;
}

// The slot can include margins or contain a smaller button. Preserve the
// native pivot inside that slot even when Explorer wraps the button in a panel.
static F::Rect folderContentBounds(const BarSlot& slot,
                                   FrameworkElement const& host,
                                   const RowSpace& toOverlay,
                                   double logicalX,
                                   bool rtl) {
    auto item = slot.element;
    auto content = layoutBoundsIn(host, item);
    auto placed = placedButtons->find(winrt::get_abi(item));
    auto margin =
        placed == placedButtons->end() ? item.Margin() : placed->second.base;
    double spare = std::max(
        0., slot.rect.Width - margin.Left - margin.Right - item.ActualWidth());
    auto align = item.HorizontalAlignment();
    double left =
        margin.Left + (align == X::HorizontalAlignment::Left    ? 0
                       : align == X::HorizontalAlignment::Right ? spare
                                                                : spare / 2);
    if ((item.FlowDirection() == X::FlowDirection::RightToLeft) != rtl)
        content.X = float(item.ActualWidth() - content.X - content.Width);
    content.X += float(logicalX + left);
    content.Y += item.ActualOffset().y;
    return toOverlay.map(content);
}

static std::vector<wstring> draggedFolderOrder() {
    auto order = projection->order;
    auto& g = projection->gesture;
    if (!g.moved || !projection->tiles.contains(g.id))
        return order;
    double center =
        g.grabbedX.value_or(projection->tiles.at(g.id).slot.X) +
        projection->tiles.at(g.id).slot.Width / 2. + g.point.X - g.origin.X;
    std::erase(order, g.id);
    auto next = std::find_if(order.begin(), order.end(), [&](const auto& id) {
        return center < centerX(projection->tiles.at(id).slot);
    });
    order.insert(next, g.id);
    return order;
}
static void setFolderTargets(const std::vector<wstring>& order,
                             double now,
                             bool drag,
                             bool animate = true) {
    if (order.empty())
        return;
    const auto& slots = projection->order;
    const double left = projection->tiles.at(slots.front()).slot.X;
    const auto last = projection->tiles.at(slots.back()).slot;
    const double right = last.X + last.Width;
    double x = left;
    for (size_t i = 0; i < order.size(); ++i) {
        auto& tile = projection->tiles.at(order[i]);
        if (drag && order[i] == projection->gesture.id) {
            const double wanted = projection->gesture.grabbedX.value_or(tile.slot.X) + projection->gesture.point.X -
                                  projection->gesture.origin.X;
            const double bounded = std::clamp(
                wanted, left, std::max(left, right - tile.slot.Width));
            tile.x.set(bounded + 12 * std::tanh((wanted - bounded) / 42.));
        } else if (tile.x.end != x || (!animate && tile.x.duration)) {
            if (animate && projection->motion)
                tile.x.to(x, Slide::settleMs, now);
            else
                tile.x.set(x);
        }
        x += tile.slot.Width;
        if (i + 1 < slots.size()) {
            auto a = projection->tiles.at(slots[i]).slot;
            x += projection->tiles.at(slots[i + 1]).slot.X - a.X - a.Width;
        }
    }
}
static void watchPlacementMotion(double milliseconds = 0);
static void alignFolderDivider(FrameworkElement const& folder);
static bool paintProjection(double now, bool bindObservers = true);
static void watchDividerProperty(X::DependencyObject const& object,
                                 X::DependencyProperty const& property,
                                 bool rebind = false,
                                 bool rowMotion = false) {
    auto token = object.RegisterPropertyChangedCallback(
        property, [rebind, rowMotion](auto&&, auto&&) {
            if (stopping || ui->rootDetached || !projection->line)
                return;
            projection->rebindDivider |= rebind;
            projection->dividerChanged = true;
            try {
                if (rowMotion || projection->nativeDragging)
                    paintProjection(motionTime(), false);
                else if (projection->watchedFolder)
                    alignFolderDivider(projection->watchedFolder);
                watchPlacementMotion();
            } catch (...) {
            }
        });
    projection->dividerWatches.push_back({object, property, token});
}
static void watchDividerTransform(M::Transform const& transform,
                                  bool rowMotion = false) {
    if (!transform)
        return;
    auto watch = [&](const auto& object, const auto& property,
                     bool rebind = false) {
        watchDividerProperty(object, property, rebind, rowMotion);
    };
    if (auto group = transform.try_as<M::TransformGroup>()) {
        watch(group, M::TransformGroup::ChildrenProperty(), true);
        for (const auto& child : group.Children())
            watchDividerTransform(child, rowMotion);
    } else if (auto move = transform.try_as<M::TranslateTransform>()) {
        watch(move, M::TranslateTransform::XProperty());
        watch(move, M::TranslateTransform::YProperty());
    } else if (auto scale = transform.try_as<M::ScaleTransform>()) {
        watch(scale, M::ScaleTransform::ScaleXProperty());
        watch(scale, M::ScaleTransform::ScaleYProperty());
        watch(scale, M::ScaleTransform::CenterXProperty());
        watch(scale, M::ScaleTransform::CenterYProperty());
    } else if (auto composite = transform.try_as<M::CompositeTransform>()) {
        for (auto property : {M::CompositeTransform::ScaleXProperty(),
                              M::CompositeTransform::ScaleYProperty(),
                              M::CompositeTransform::TranslateXProperty(),
                              M::CompositeTransform::TranslateYProperty(),
                              M::CompositeTransform::CenterXProperty(),
                              M::CompositeTransform::CenterYProperty(),
                              M::CompositeTransform::RotationProperty(),
                              M::CompositeTransform::SkewXProperty(),
                              M::CompositeTransform::SkewYProperty()})
            watch(composite, property);
    } else if (auto matrix = transform.try_as<M::MatrixTransform>()) {
        watch(matrix, M::MatrixTransform::MatrixProperty());
    }
}
static void watchDividerEdges(FrameworkElement const& folder, bool nativeMotion) {
    if (!projection->rebindDivider &&
        projection->start == projection->watchedStart &&
        folder == projection->watchedFolder)
        return;
    unwatchDivider();
    projection->rebindDivider = false;
    for (const auto& edge : {projection->start, folder}) {
        if (edge == folder && !nativeMotion)
            continue;
        watchDividerProperty(edge, X::UIElement::RenderTransformProperty(),
                             true);
        watchDividerProperty(edge,
                             X::UIElement::RenderTransformOriginProperty());
        watchDividerTransform(edge.RenderTransform());
    }
    auto ancestor = M::VisualTreeHelper::GetParent(projection->start)
                        .try_as<FrameworkElement>();
    while (ancestor && ancestor != ui->root) {
        watchDividerProperty(ancestor, X::UIElement::RenderTransformProperty(),
                             true, true);
        auto transform = ancestor.RenderTransform();
        if (transform && !isRowTranslation(transform)) {
            watchDividerProperty(ancestor,
                                 X::UIElement::RenderTransformOriginProperty(),
                                 false, true);
            watchDividerTransform(transform, true);
        }
        ancestor =
            M::VisualTreeHelper::GetParent(ancestor).try_as<FrameworkElement>();
    }
    projection->watchedStart = projection->start;
    projection->watchedFolder = folder;
}
static F::Rect visibleButtonBounds(FrameworkElement const& element) {
    const auto size = element.ActualSize();
    F::Rect r{0, 0, size.x, size.y};
    if (element != projection->start)
        return element.TransformToVisual(ui->overlay).TransformBounds(r);
    if (element.FlowDirection() == ui->repeater.FlowDirection()) {
        // Read the live button transform around the XAML pivot. Start's
        // compositor Offset already moves the entire overlay and must not move
        // the line twice.
        auto move = element.RenderTransform();
        if (move) {
            auto origin = element.RenderTransformOrigin();
            auto x = origin.X * size.x, y = origin.Y * size.y;
            r = move.TransformBounds({-x, -y, size.x, size.y});
            r.X += x;
            r.Y += y;
        }
        auto offset = element.ActualOffset();
        r.X += offset.x;
        r.Y += offset.y;
    } else {
        r = element.TransformToVisual(ui->repeater).TransformBounds(r);
    }
    return projection->rowSpace.map(r);
}
static void alignFolderDivider(FrameworkElement const& button) {
    auto start = visibleButtonBounds(projection->start),
         folder = visibleButtonBounds(button);
    const bool left = projection->side == FolderPlacement::LeftOfStart;
    double x = ((left ? start.X + folder.X + folder.Width
                      : start.X + start.Width + folder.X) -
                folderDivider.Width()) /
               2.;
    double y =
        (start.Y + start.Height / 2. + folder.Y + folder.Height / 2.) / 2. -
        C::Canvas::GetTop(folderDivider) - folderDivider.Height() / 2.;
    if (std::abs(projection->line.X() - x) > .005)
        projection->line.X(x);
    if (std::abs(projection->line.Y() - y) > .005)
        projection->line.Y(y);
}

static bool paintProjection(double now, bool bindObservers) {
    if (projection->tiles.empty())
        return false;
    const bool left = projection->side == FolderPlacement::LeftOfStart;
    const bool byStart = projection->start && projection->line;
    double shift{}, shiftY{};
    bool nativeDrag = byStart &&
        (projection->nativeDragging || now < projection->releaseAfter);
    if (byStart) {
        auto actual = projection->rowSpace.map(
            layoutBoundsIn(projection->start, ui->repeater));
        shift = actual.X - projection->startLayout.X;
        shiftY = actual.Y - projection->startLayout.Y;
        if (nativeDrag) {
            auto rendered = visibleButtonBounds(projection->start);
            shift += left ? rendered.X - actual.X
                          : rendered.X + rendered.Width - actual.X - actual.Width;
        }
    }
    bool active = false;
    double adjacent = left ? std::numeric_limits<double>::lowest()
                           : std::numeric_limits<double>::max();
    const ProjectedTile* nearest = nullptr;
    for (auto& [id, t] : projection->tiles) {
        if (!projection->motion && t.x.duration)
            t.x.set(t.x.end);
        double x = t.x.value(now) + shift;
        if (std::abs(t.translation.X() - x) > .005)
            t.translation.X(x);
        if (std::abs(t.translation.Y() - shiftY) > .005)
            t.translation.Y(shiftY);
        double facing = left ? x + t.slot.Width : x;
        if (!nearest || (left ? facing > adjacent : facing < adjacent)) {
            nearest = &t;
            adjacent = facing;
        }
        active |= t.x.active(now);
    }
    if (byStart) {
        if (bindObservers)
            watchDividerEdges(nearest->button, bool(nearest->nativeHost));
        alignFolderDivider(nearest->button);
    }
    bool changed = std::exchange(projection->dividerChanged, false);
    return changed || active || nativeDrag || now < projection->watchUntil;
}
static void watchPlacementMotion(double milliseconds) {
    if (stopping || ui->rootDetached || !controller || projection->tiles.empty() ||
        (projection->frame && milliseconds == 0))
        return;
    projection->watchUntil =
        std::max(projection->watchUntil, motionTime() + milliseconds);
    if (projection->frame)
        return;
    projection->frame = M::CompositionTarget::Rendering(winrt::auto_revoke, [](auto&&, auto&&) {
        try {
            if (!stopping && !ui->rootDetached && paintProjection(motionTime()))
                return;
        } catch (...) {
        }
        stopPlacementFrames();
    });
}

static void beginFolderGesture(const wstring& id,
                               uint32_t pointer,
                               F::Point origin,
                               bool mouse = false) {
    if (!projection->gesture.id.empty() ||
        (!projection->tiles.contains(id) && folderPlacement.load() != FolderPlacement::Normal))
        return;
    if (projection->pending) return;
    projection->ignoreClick.clear();
    projection->gesture = {id, pointer, origin, origin, false, mouse};
    if (!mouse) primeTabletTouch();
    projection->gesture.lastContact = motionTime();
    if (auto t = projection->tiles.find(id); t != projection->tiles.end())
        projection->gesture.grabbedX = t->second.x.value(motionTime());
}
// Return (leading, total) extra margins per physical slot. The accumulated
// width is the entire loose run, even while its last folder moves to the end.
// A negative jump indicates a reordered real pin or disjoint row. Decline
// these layouts instead of moving a different app's hit target.
static std::vector<std::pair<double,double>> flowMargins(
        const NormalRow& row, const std::vector<double>& positions) {
    if (!(row.looseWidth > 0.) || row.items.size() != positions.size()) return {};
    std::vector<std::pair<double,double>> result(row.items.size());
    size_t last = row.items.size();
    double preceding = 0;
    for (size_t i = 0; i < row.items.size(); ++i) {
        const auto& item = row.items[i];
        if (!item.mover) continue;
        if (!item.folder.empty() || std::abs(item.marginPerDip - 1.) > .001) return {};
        const double offset = positions[i] - item.bounds.X;
        const double delta = offset - preceding;
        if (delta < -.01 || offset > row.looseWidth + .01 ||
            (delta > .01 && !item.app)) return {};
        result[i] = {std::max(0., delta), std::max(0., delta)};
        preceding = offset;
        last = i;
    }
    if (last == row.items.size() || !row.items[last].app) return {};
    result[last].second += std::max(0., row.looseWidth - preceding);
    return result;
}
static void shiftNormalButtons(const NormalRow& row, const std::vector<double>& positions) {
    std::set<void*> shifted;
    auto flow = flowMargins(row, positions);
    if (!flow.empty()) {
        for (size_t i = 0; i < row.items.size(); ++i) {
            auto& item = row.items[i];
            if (item.mover && item.app && M::VisualTreeHelper::GetParent(item.mover) != ui->repeater) {
                flow.clear();
                break;
            }
        }
    }
    for (size_t i = 0; i < row.items.size(); ++i) {
        const auto& item = row.items[i];
        if (!item.mover) continue;
        auto [offset, extent] = flow.empty() ?
            std::pair{(positions[i] - item.bounds.X) * item.marginPerDip, 0.} : flow[i];
        if (std::abs(offset) < .01 && extent < .01) continue;
        auto key = winrt::get_abi(item.mover);
        shifted.insert(key);
        auto previous = placedButtons->find(key);
        auto width = previous != placedButtons->end() && previous->second.flowExtent > 0
            ? previous->second.flowBase
            : C::Primitives::LayoutInformation::GetLayoutSlot(item.mover).Width;
        shiftButton(item.mover, offset, extent);
        auto& placed = placedButtons->at(key);
        placed.flowExtent = extent;
        placed.flowBase = width;
    }
    restoreUnusedPositions(shifted);
}
static size_t normalFolderIndex(const NormalRow& row, const wstring& id) {
    auto it = std::find_if(row.order.begin(), row.order.end(),
                           [&](size_t i) { return row.items[i].folder == id; });
    return static_cast<size_t>(it - row.order.begin());
}
static bool containsFolderPoint(F::Rect r, F::Point point) {
    return r.Width > 0 && r.Height > 0 &&
           point.X >= r.X && point.X < r.X + r.Width &&
           point.Y >= r.Y && point.Y < r.Y + r.Height;
}
static void showNormalOrder(const std::vector<size_t>& order, bool commit, double now) {
    auto& row = projection->normal;
    auto positions = normalItemPositions(row, order);
    shiftNormalButtons(row, positions);
    if (commit)
        projection->order.clear();
    for (const size_t i : order) {
        auto& item = row.items[i];
        if (commit)
            item.x = positions[i];
        if (item.folder.empty())
            continue;
        auto it = projection->tiles.find(item.folder);
        if (it == projection->tiles.end())
            continue;
        auto& tile = it->second;
        if (commit) {
            tile.slot.X = float(positions[i]);
            projection->order.push_back(item.folder);
        }
        if (item.folder != projection->gesture.id) {
            if (projection->motion)
                tile.x.to(positions[i], Slide::settleMs, now);
            else
                tile.x.set(positions[i]);
        }
    }
    if (commit)
        row.order = order;
}
static void moveFolderGesture(uint32_t pointer, F::Point point) {
    auto& g = projection->gesture;
    if (g.id.empty() || g.pointer != pointer)
        return;
    g.lastContact = motionTime();
    g.point = point;
    auto scale = ui->root.XamlRoot().RasterizationScale();
    UINT dpi = UINT(std::lround(96 * scale));
    POINT delta{LONG(std::lround((point.X - g.origin.X) * scale)),
                LONG(std::lround((point.Y - g.origin.Y) * scale))};
    if (!g.moved && !pastDragThreshold({}, delta, dpi))
        return;
    const bool firstMove = !std::exchange(g.moved, true);
    auto tile = projection->tiles.find(g.id);
    if (tile == projection->tiles.end())
        return;
    if (firstMove)
        C::Canvas::SetZIndex(tile->second.layer, 1);
    auto& row = projection->normal;
    const auto now = motionTime();
    if (const auto from = normalFolderIndex(row, g.id); from < row.order.size()) {
        const auto slot = tile->second.slot;
        const auto& first = row.items[row.order.front()];
        const auto& last = row.items[row.order.back()];
        const float left = float(first.x);
        const float right = float(last.x + last.bounds.Width);
        const float wanted = float(g.grabbedX.value_or(slot.X) + (point.X - g.origin.X));
        const float x = std::clamp(wanted, left,
                                   std::max(left, right - slot.Width));
        tile->second.x.set(x);
        auto gap = normalDragTarget(row, from, point.X - g.origin.X, point);
        if (gap == from)
            gap.reset();
        if (gap != row.previewGap) {
            showNormalOrder(gap ? moveNormalItem(row.order, from, *gap) : row.order, false, now);
            row.previewGap = gap;
        }
    } else {
        setFolderTargets(draggedFolderOrder(), now, true);
    }
    watchPlacementMotion();
}
static void reorderFolder(Model& model,
                          const wstring& id,
                          const std::vector<wstring>& order) {
    auto item = std::find_if(model.begin(), model.end(),
                             [&](auto& f) { return f.id == id; });
    auto position = std::find(order.begin(), order.end(), id);
    if (item == model.end() || position == order.end() || order.size() < 2)
        return;
    bool last = std::next(position) == order.end();
    auto& neighbor = last ? *std::prev(position) : *std::next(position);
    auto to = std::find_if(model.begin(), model.end(),
                           [&](auto& f) { return f.id == neighbor; });
    if (to == model.end())
        return;
    if (last)
        ++to;
    if (item < to)
        std::rotate(item, std::next(item), to);
    else if (to < item)
        std::rotate(to, item, std::next(item));
}
static void endFolderGesture(bool commit) {
    if (projection->gesture.id.empty())
        return;
    auto order = draggedFolderOrder();
    auto g = std::exchange(projection->gesture, FolderGesture{});
    if (!g.mouse) finishTabletTouch(commit && !g.moved);
    if (g.moved || !commit) {
        projection->ignoreClick = g.id;
        projection->ignoreUntil = motionTime() + 400;
    }
    if (!g.moved)
        return;
    auto tile = projection->tiles.find(g.id);
    if (tile == projection->tiles.end())
        return;
    C::Canvas::SetZIndex(tile->second.layer, 0);
    auto& row = projection->normal;
    if (const auto from = normalFolderIndex(row, g.id); from < row.order.size()) {
        // The last pointer sample already selected the gap on screen. The
        // preview can have moved the native app away from that point.
        auto gap = row.previewGap;
        auto next = row.order;
        bool saved = false;
        if (commit && gap && *gap != from && folderPlacement.load() == FolderPlacement::Normal &&
            ui->painted == revision && lookup(groups, g.id)) {
            next = moveNormalItem(row.order, from, *gap);
            const bool rtl = projection->rowSpace.mirrored;
            auto position = normalPositionFor(row, next, g.id, rtl);
            auto peers = normalDropPeers(row, next, *gap, rtl);
            const auto* snapshot = row.items.data();
            saved = edit([&](Model& m) {
                storeNormalDrop(m, g.id, position, peers);
                reanchorNormalOrder(m, row, next, rtl);
            });
            if (stopping || !projection || !ui || ui->rootDetached)
                return;
            if (projection->normal.items.data() != snapshot) {
                requestLayout();
                return;
            }
        }
        row.previewGap.reset();
        showNormalOrder(saved ? next : row.order, saved, motionTime());
        watchPlacementMotion();
        requestLayout();
        return;
    }
    if (commit && folderPlacement.load() == FolderPlacement::Normal) {
        commit = std::ranges::any_of(projection->tiles, [&](const auto& entry) {
            return containsFolderPoint(entry.second.slot, g.point);
        });
    }
    auto bounds = tile->second.slot;
    if (g.point.Y < bounds.Y - 5 || g.point.Y > bounds.Y + bounds.Height + 5)
        commit = false;
    if (!commit || order == projection->order ||
        !edit([&](Model& m) {
            if (projection->rowSpace.mirrored) {
                auto logical = order;
                std::reverse(logical.begin(), logical.end());
                reorderFolder(m, g.id, logical);
            } else {
                reorderFolder(m, g.id, order);
            }
        }))
        order = projection->order;
    setFolderTargets(order, motionTime(), false);
    watchPlacementMotion();
    requestLayout();
}

static bool placeProjectedTile(Tile& tile, F::Rect rect, F::Rect content,
                               FrameworkElement const& host) {
    auto& t = projection->tiles[tile.id];
    if (!t.layer) {
        t.button = tile.button;
        t.layer = C::Canvas();
        t.face = C::Canvas();
        t.layer.Children().Append(t.face);
        t.translation = M::TranslateTransform();
        t.x.set(rect.X);
        t.layer.RenderTransform(t.translation);
        t.translation.X(rect.X);
        C::Canvas::SetLeft(t.layer, 0);
    }
    const bool moved = rect != t.slot;
    t.slot = rect;
    reparent(t.button, t.face);
    reparent(t.layer, ui->overlay);
    const bool hostChanged = t.nativeHost != host;
    t.nativeHost = host;
    if (hostChanged)
        projection->rebindDivider = true;
    followNativeMotion(tile, host);
    if (t.layer.Width() != rect.Width)
        t.layer.Width(rect.Width);
    if (t.layer.Height() != rect.Height)
        t.layer.Height(rect.Height);
    if (t.button.Width() != content.Width)
        t.button.Width(content.Width);
    if (t.button.Height() != content.Height)
        t.button.Height(content.Height);
    // The full-size face moves the actual XAML hit target with its icon.
    if (t.face.Width() != content.Width)
        t.face.Width(content.Width);
    if (t.face.Height() != content.Height)
        t.face.Height(content.Height);
    if (C::Canvas::GetLeft(t.face) != content.X - rect.X)
        C::Canvas::SetLeft(t.face, content.X - rect.X);
    if (C::Canvas::GetTop(t.face) != content.Y - rect.Y)
        C::Canvas::SetTop(t.face, content.Y - rect.Y);
    if (C::Canvas::GetLeft(t.button) != 0)
        C::Canvas::SetLeft(t.button, 0);
    if (C::Canvas::GetTop(t.button) != 0)
        C::Canvas::SetTop(t.button, 0);
    if (C::Canvas::GetTop(t.layer) != rect.Y)
        C::Canvas::SetTop(t.layer, rect.Y);
    projection->order.push_back(tile.id);
    return moved || hostChanged;
}

static void settleProjectedTiles(double now, bool animate) {
    std::sort(projection->order.begin(), projection->order.end(),
              [](const auto& a, const auto& b) {
                  return projection->tiles.at(a).slot.X <
                         projection->tiles.at(b).slot.X;
              });
    setFolderTargets(projection->order, now, false, animate);
}
static FrameworkElement normalMoveOwner(const BarSlot& slot) {
    // A repeater child can contain the whole app list. Move the dedicated
    // presenter so that the native button and its hit target stay together.
    auto owner = slot.normalButton;
    const double width = owner.ActualWidth();
    while (owner != slot.element) {
        auto parent = M::VisualTreeHelper::GetParent(owner).try_as<FrameworkElement>();
        if (!parent || parent == ui->repeater || M::VisualTreeHelper::GetChildrenCount(parent) != 1)
            break;
        const auto parentWidth = parent.ActualWidth();
        if (parentWidth < 2 || std::abs(parentWidth - width) > 16.)
            break;
        owner = parent;
    }
    return owner;
}
static std::optional<F::Rect> normalTaskbarBounds() {
    // Pointer capture continues across the bar's padding (larger on tablet).
    // Measure it once per layout, in the same XAML space as the routed input.
    if (auto root = ui->overlay.XamlRoot()) {
        auto content = root.Content().try_as<X::UIElement>();
        RECT bar{};
        POINT origin{};
        const double scale = root.RasterizationScale();
        if (content && scale > 0 && GetWindowRect(ui->primary, &bar) &&
            ClientToScreen(xamlClient(ui->primary), &origin)) {
            auto lane = content.TransformToVisual(ui->overlay).TransformBounds(
                {float((bar.left - origin.x) / scale), float((bar.top - origin.y) / scale),
                 float((bar.right - bar.left) / scale), float((bar.bottom - bar.top) / scale)});
            if (lane.Height > 0)
                return lane;
        }
    }
    return {};
}
static bool positionNormalRow(const AppRow& appRow,
                              const std::map<wstring, FrameworkElement>& hosts,
                              std::map<wstring, FrameworkElement>& proxies) {
    if (appRow.slots.empty() || appRow.right <= appRow.left || ui->tiles.empty())
        return false;
    NormalRow row;
    row.taskbarBounds = normalTaskbarBounds();
    std::map<void*, wstring> hostIds;
    for (const auto& [id, host] : hosts)
        hostIds.emplace(winrt::get_abi(host), id);
    std::map<wstring, FrameworkElement> used;
    std::set<void*> owners;
    std::map<void*, double> parentScales;
    for (const auto& slot : appRow.slots) {
        // A button clipped at an overflow or tray edge is not a drop target.
        // It still occupies space when normalFolderPositions finds free slots.
        if (slot.x < appRow.left - 1 || slot.x + slot.rect.Width > appRow.right + 1)
            continue;
        const auto button = slot.normalButton;
        if (!button)
            return false;
        NormalItem item;
        item.bounds = appRow.map(slot.x, slot.rect.Y, slot.rect.Width, slot.rect.Height);
        item.mover = normalMoveOwner(slot);
        item.button = button;
        if (!owners.insert(winrt::get_abi(item.mover)).second)
            return false;
        auto parent = M::VisualTreeHelper::GetParent(item.mover).as<FrameworkElement>();
        auto [scale, added] = parentScales.try_emplace(winrt::get_abi(parent));
        if (added) {
            const bool insidePresenter = slot.transformedPresenter && parent != ui->repeater;
            auto map = insidePresenter ? parent.TransformToVisual(slot.element) : parent.TransformToVisual(ui->overlay);
            double unit = map.TransformPoint({1, 0}).X - map.TransformPoint({0, 0}).X;
            if (insidePresenter && (layoutMirrors(slot.element, ui->repeater) != appRow.space.mirrored))
                unit = -unit;
            if (!std::isfinite(unit) || std::abs(unit) < .001)
                return false;
            scale->second = 1. / unit;
        }
        item.marginPerDip = scale->second;
        if (auto host = hostIds.find(winrt::get_abi(button)); host != hostIds.end()) {
            item.folder = host->second;
            used.emplace(item.folder, button);
        } else {
            auto id = appKeyFromAutomationId(slot.automationId);
            item.app = !id.empty() || slot.normalType == L"Taskbar.TaskListButton";
            if (!id.empty())
                item.anchorId = L"app:" + id;
            else if (!item.app) {
                item.anchorId = L"system:" + wstring(slot.automationId.empty() ? slot.normalType : slot.automationId);
            }
        }
        row.items.push_back(std::move(item));
    }
    const auto loose = normalFolderPositions(appRow, ui->tiles.size() - used.size());
    size_t index = 0;
    for (const auto& tile : ui->tiles) {
        if (!used.contains(tile.id) && index < loose.size()) {
            row.items.push_back({appRow.folderRect(loose[index++]), tile.id});
        }
    }
    if (used.empty() && loose.empty())
        return false;
    std::stable_sort(row.items.begin(), row.items.end(), [](const auto& a, const auto& b) {
        return a.bounds.X < b.bounds.X;
    });
    // Styled buttons can have overlapping hit rectangles. Signed gaps are
    // retained by normalItemPositions. Every possible neighbor must still have
    // its own distinct center, even after moving the narrowest cell into a gap.
    const auto narrowest = std::ranges::min_element(row.items, {}, [](const NormalItem& i) {
        return i.bounds.Width;
    })->bounds.Width;
    for (size_t i = 1; i < row.items.size(); ++i) {
        const auto& left = row.items[i - 1].bounds;
        if (left.X + left.Width - row.items[i].bounds.X >= narrowest / 2)
            return false;
    }
    row.order = normalItemOrder(row.items, groups, appRow.space.mirrored);
    if (projection->pending && row.order.size() == row.items.size()) {
        reconcileNativeOrder(row, appRow.space.mirrored);
        if (projection->pending && !projection->normal.items.empty())
            return false; // hold the previous geometry until the native drag settles
        row.order = normalItemOrder(row.items, groups, appRow.space.mirrored);
    }
    if (row.order.size() != row.items.size())
        return false;
    auto positions = normalItemPositions(row, row.order);
    // Only a contiguous, dedicated LTR app row can grant physical space.
    // Repeater layouts with their own tray, transforms or shared wrappers
    // retain the measured projection and never receive synthetic children.
    if (!projection->flowRejected && !appRow.space.mirrored && !appRow.embeddedTray &&
        used.empty() && loose.size() == ui->tiles.size() && !loose.empty() &&
        loose.front() >= appRowExtent(appRow).second - .5 &&
        std::abs(loose.back() - loose.front() - (loose.size()-1)*appRow.folderPitch()) < .5 &&
        std::ranges::none_of(appRow.slots, [](auto& slot) { return slot.transformedPresenter; }))
        row.looseWidth = loose.size() * appRow.folderPitch();
    shiftNormalButtons(row, positions);
    projection->motion = allowMotion();
    projection->rowSpace = appRow.space;
    const double now = motionTime();
    const bool animate = std::ranges::any_of(projection->tiles, [&](const auto& entry) {
        return entry.second.x.active(now);
    });
    std::map<wstring, size_t> visible;
    for (size_t i = 0; i < row.items.size(); ++i) {
        row.items[i].x = positions[i];
        if (!row.items[i].folder.empty())
            visible.emplace(row.items[i].folder, i);
    }
    bool moved = false;
    projection->order.clear();
    for (auto& tile : ui->tiles) {
        auto it = visible.find(tile.id);
        if (it == visible.end()) {
            removeProjectedTile(tile.id);
            followNativeMotion(tile, nullptr);
            detach(M::VisualTreeHelper::GetParent(tile.button).try_as<C::Panel>(), tile.button);
            continue;
        }
        auto rect = row.items[it->second].bounds;
        rect.X = float(positions[it->second]);
        const auto host = used.find(tile.id);
        moved |= placeProjectedTile(tile, rect, rect, host == used.end() ? nullptr : host->second);
    }
    projection->normal = std::move(row);
    settleProjectedTiles(now, animate);
    if (paintProjection(now) || moved)
        watchPlacementMotion();
    proxies = std::move(used);
    return true;
}
static bool positionByStart(const AppRow& appRow,
                            const std::map<wstring, FrameworkElement>& hosts,
                            std::map<wstring, FrameworkElement>& proxies) {
    auto side = folderPlacement.load();
    if (side == FolderPlacement::Normal || !appRow.start ||
        appRow.slots.empty() || ui->tiles.empty())
        return false;
    const auto width = appRow.width;
    const auto& toOverlay = appRow.space;
    const bool rtl = toOverlay.mirrored;
    const bool rowRtl =
        ui->repeater.FlowDirection() == X::FlowDirection::RightToLeft;
    auto startIt = std::ranges::find(appRow.slots, true, &BarSlot::start);
    if (startIt == appRow.slots.end())
        return false;
    auto startSlot = *startIt;
    startSlot.rect.Width = appRow.folderWidth;
    const auto& start = startSlot.rect;
    const double row = start.Y + start.Height / 2;

    std::map<void*, const BarSlot*> slots;
    if (!hosts.empty()) {
        for (const auto& slot : appRow.slots)
            slots.emplace(winrt::get_abi(slot.element), &slot);
    }
    std::set<void*> shifted;
    std::map<wstring, FrameworkElement> used;
    std::vector<BarSlot> folders;
    folders.reserve(ui->tiles.size());
    double run = 0;
    for (const auto& tile : ui->tiles) {
        BarSlot cell{nullptr, tile.id, start};
        if (auto host = hosts.find(tile.id); host != hosts.end()) {
            auto owner = repeaterChild(host->second);
            auto it = slots.find(winrt::get_abi(owner));
            if (it != slots.end() && !it->second->start && shifted.insert(it->first).second) {
                cell = *it->second;
                cell.folder = tile.id;
                cell.rect.Width = float(nativeCellWidth(owner, cell.rect.Width));
                used.emplace(tile.id, host->second);
            }
        }
        run += cell.rect.Width + appRow.folderGap;
        folders.push_back(std::move(cell));
    }
    if (!std::isfinite(run) || run <= 0 || start.Width + run > appRow.right - appRow.left + 1)
        return false;

    // Give the folder run real space in Start's measured cell. Explorer now
    // arranges the apps in their drop slots, including while it reorders them.
    const bool left = side == FolderPlacement::LeftOfStart;
    const double leading = left != rtl ? run : 0.;
    const double startX = start.X + leading;
    startSlot.target = rtl ? width - startX - start.Width : startX;
    const double boundary = left ? startSlot.target - appRow.folderGap / 2.
                                 : startSlot.target + start.Width + appRow.folderGap / 2.;
    double nextX = left ? startSlot.target - run : startSlot.target + start.Width + appRow.folderGap;
    shifted.insert(winrt::get_abi(startSlot.element));
    shiftButton(startSlot.element, leading, run);
    const auto startContent = folderContentBounds(startSlot, startSlot.element, toOverlay, startX, rowRtl);
    const auto startBounds = appRow.map(startSlot.target, start.Y, start.Width, start.Height);
    bool first = !projection->start;
    auto now = motionTime();
    const bool animateReorder = projection->side == side &&
        std::ranges::any_of(projection->tiles, [&](const auto& item) {
            return item.second.x.active(now);
        });
    bool moved = first || projection->side != side;
    projection->motion = allowMotion();
    projection->side = side;
    projection->start = startSlot.element;
    projection->startLayout = startContent;
    projection->rowSpace = appRow.space;
    projection->order.clear();
    for (size_t i = 0; i < folders.size(); ++i) {
        const auto& cell = folders[i];
        const auto rect = appRow.map(nextX, cell.rect.Y, cell.rect.Width, cell.rect.Height);
        auto content = startContent;
        content.X += rect.X - startBounds.X;
        FrameworkElement host{nullptr};
        if (cell.element) {
            // The real pin still supplies its visual and Dock transform. Its
            // old cell releases its width as the overlay sits beside Start.
            host = used.at(cell.folder);
            const double localX = rtl ? width - nextX - cell.rect.Width : nextX;
            shiftButton(cell.element, localX - cell.rect.X, -cell.rect.Width);
            content = folderContentBounds(cell, host, toOverlay, localX, rowRtl);
        }
        moved |= placeProjectedTile(ui->tiles[i], rect, content, host);
        nextX += cell.rect.Width + appRow.folderGap;
    }
    restoreUnusedPositions(shifted);
    settleProjectedTiles(now, animateReorder);
    if (!folderDivider) {
        folderDivider = C::Border();
        folderDivider.IsHitTestVisible(false);
        folderDivider.Width(1);
        projection->line = M::TranslateTransform();
        folderDivider.RenderTransform(projection->line);
        C::Canvas::SetLeft(folderDivider, 0);
        X::Automation::AutomationProperties::SetAccessibilityView(
            folderDivider, X::Automation::Peers::AccessibilityView::Raw);
    }
    uint32_t index = 0;
    if (!ui->overlay.Children().IndexOf(folderDivider, index))
        ui->overlay.Children().Append(folderDivider);
    auto theme = ui->root.ActualTheme();
    bool dark = theme == X::ElementTheme::Dark;
    W::UI::Color color =
        dark ? W::UI::Color{68, 255, 255, 255} : W::UI::Color{62, 0, 0, 0};
    HIGHCONTRASTW contrast{sizeof(contrast)};
    if (SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(contrast), &contrast,
                              0) &&
        (contrast.dwFlags & HCF_HIGHCONTRASTON)) {
        auto ink = GetSysColor(COLOR_WINDOWTEXT);
        color = {255, GetRValue(ink), GetGValue(ink), GetBValue(ink)};
    }
    auto brush = folderDivider.Background().try_as<M::SolidColorBrush>();
    if (!brush || brush.Color() != color)
        folderDivider.Background(M::SolidColorBrush(color));
    const float h = std::min(18.f, start.Height);
    auto at = appRow.map(boundary - .5, row - h / 2, 1, h);
    if (folderDivider.Height() != h)
        folderDivider.Height(h);
    if (first)
        projection->line.X(at.X);
    if (C::Canvas::GetTop(folderDivider) != at.Y)
        C::Canvas::SetTop(folderDivider, at.Y);
    if (paintProjection(motionTime()) || moved)
        watchPlacementMotion();
    proxies = std::move(used);
    return true;
}
// Keep shell-originated drags out of the shortcut import path.
static bool nativeAppPointerActive() {
    return projection && (projection->nativePress.has_value() || projection->nativeDragging);
}
// The app stays under Explorer's control. Preview only the folder overlays,
// using the stable physical order captured before the shell starts moving.
static void moveNativePress(uint32_t pointer, POINT screen, std::optional<F::Point> routed = {}) {
    auto& press = projection->nativePress;
    if (!press || press->pointer != pointer)
        return;
    press->lastContact = motionTime();
    if (!projection->nativeDragging) {
        if (!pastDragThreshold(press->origin, screen, press->dpi))
            return;
        projection->nativeDragging = true;
        watchPlacementMotion();
        requestLayout();
    }
    if (!press->from || !ui->overlay || ui->rootDetached)
        return;
    auto& row = projection->normal;
    const auto from = *press->from;
    if (from >= row.order.size() || row.items[row.order[from]].button != press->button)
        return;
    F::Point point{};
    if (routed) {
        point = *routed;
    } else {
        auto root = ui->overlay.XamlRoot();
        auto content = root ? root.Content().try_as<X::UIElement>() : nullptr;
        if (!content || root.RasterizationScale() <= 0 ||
            !ScreenToClient(xamlClient(ui->primary), &screen))
            return;
        const double scale = root.RasterizationScale();
        point = content.TransformToVisual(ui->overlay).TransformPoint(
            {float(screen.x / scale), float(screen.y / scale)});
    }
    const auto to = normalDragTarget(row, from, point.X - press->originInRow.X, point).value_or(from);
    if (press->target.value_or(from) == to)
        return;
    press->target = to;
    const auto order = moveNormalItem(row.order, from, to);
    const auto positions = normalItemPositions(row, order);
    const auto now = motionTime();
    for (auto i : order) {
        if (row.items[i].folder.empty())
            continue;
        auto tile = projection->tiles.find(row.items[i].folder);
        if (tile == projection->tiles.end())
            continue;
        if (projection->motion)
            tile->second.x.to(positions[i], Slide::settleMs, now);
        else
            tile->second.x.set(positions[i]);
    }
    if (paintProjection(now))
        watchPlacementMotion();
}
static bool endNativePress(double now, bool commit = false) {
    auto press = std::exchange(projection->nativePress, {});
    if (!std::exchange(projection->nativeDragging, false))
        return false;
    projection->releaseAfter = now + 65;
    const auto& row = projection->normal;
    if (!press || !press->from || !press->target || *press->from == *press->target ||
        *press->from >= row.order.size() || *press->target >= row.order.size())
        return true;
    const auto from = *press->from, to = *press->target;
    if (commit && !stopping && !ui->rootDetached && ui->painted == revision &&
        folderPlacement.load() == FolderPlacement::Normal && row.items[row.order[from]].button == press->button) {
        auto order = moveNormalItem(row.order, from, to);
        projection->pending = PendingOrder{row, std::move(order), revision,
                                           projection->rowSpace.mirrored, now + 420};
        return true;
    }
    if (!stopping && projection && ui && !ui->rootDetached)
        setFolderTargets(projection->order, now, false, projection->motion);
    return true;
}
static void releaseNativePointer(uint32_t pointer, bool commit = false) {
    const auto& press = projection->nativePress;
    if (press && press->pointer == pointer && endNativePress(motionTime(), commit))
        requestLayout();
}
static std::optional<F::Point> currentFolderMousePoint(bool onBar) try {
    POINT screen{};
    if (!GetCursorPos(&screen) || !ui->primary ||
        (onBar && GetAncestor(WindowFromPoint(screen), GA_ROOT) != ui->primary))
        return {};
    auto root = ui->overlay.XamlRoot();
    auto content = root ? root.Content().try_as<X::UIElement>() : nullptr;
    const double scale = root ? root.RasterizationScale() : 0.;
    if (!content || scale <= 0. || !ScreenToClient(xamlClient(ui->primary), &screen))
        return {};
    return content.TransformToVisual(ui->overlay).TransformPoint(
        {float(screen.x / scale), float(screen.y / scale)});
} catch (const winrt::hresult_error&) {
    return {};
}
static bool deferPlacementScan(double now, bool down) {
    if ((projection->tiles.empty() && projection->gesture.id.empty()) ||
        folderPlacement.load() != projection->side ||
        ui->tiles.size() != groups.size())
        return false;
    if (fileDragActive || now < fileLayoutAfter)
        return true;
    auto& gesture = projection->gesture;
    if (!gesture.id.empty() && !gesture.mouse && now - gesture.lastContact > 15000.) {
        endFolderGesture(false);
        return true;
    }
    if (!gesture.id.empty()) {
        const bool normalMouse = gesture.mouse && folderPlacement.load() == FolderPlacement::Normal;
        if (normalMouse && (down || !gesture.missedRelease)) {
            // A transfer of capture can stop routed moves and the final release.
            // The layout check is already armed only while the gesture is active.
            auto point = currentFolderMousePoint(!down);
            if (!down)
                gesture.releaseOverBar = gesture.moved && point.has_value();
            if (point && (down || gesture.moved) && *point != gesture.point)
                moveFolderGesture(gesture.pointer, *point);
        }
        if (!gesture.mouse || down) {
            gesture.missedRelease = 0;
            return true;
        }
        // A shell capture transfer can consume the final mouse event.
        if (!gesture.missedRelease)
            gesture.missedRelease = now;
        if (now - gesture.missedRelease < 140)
            return true;
        endFolderGesture(normalMouse && gesture.releaseOverBar);
        if (stopping || !projection || !ui || ui->rootDetached)
            return true;
    }
    if (const auto& press = projection->nativePress) {
        if (press->mouse) {
            POINT screen{};
            if (GetCursorPos(&screen) && (down || projection->nativeDragging))
                moveNativePress(press->pointer, screen);
            if (!down)
                endNativePress(now, currentFolderMousePoint(true).has_value());
        } else {
            // GetPointerInfo belongs to a specific WM_POINTER* message.
            // A timer cannot poll it. Routed events and dispatch() keep the
            // last real contact alive when Explorer takes pointer capture.
            if (now - press->lastContact > 15000.)
                endNativePress(now);
        }
        if (projection->nativePress || projection->nativeDragging)
            return true;
    }
    return now < projection->releaseAfter;
}
static bool holdTransientLayout(double now) {
    if ((!projection->start && projection->normal.order.empty()) || folderPlacement.load() != projection->side)
        return false;
    if (!projection->invalidSince)
        projection->invalidSince = now;
    return now - projection->invalidSince < 420;
}
static FrameworkElement groupedSlot(FrameworkElement button) {
    auto current = button;
    while (auto parent = M::VisualTreeHelper::GetParent(current)
                             .try_as<FrameworkElement>()) {
        if (parent == ui->repeater)
            return current;
        if (M::VisualTreeHelper::GetChildrenCount(parent) != 1)
            break;
        current = parent;
    }
    return button;
}
static bool syncHiddenSlots(const std::vector<FrameworkElement>& needed) {
    bool changed = false;
    for (auto it = ui->hidden.begin(); it != ui->hidden.end();) {
        auto e = it->item.get();
        if (e && std::find(needed.begin(), needed.end(), e) != needed.end()) {
            ++it;
            continue;
        }
        restore(*it);
        it = ui->hidden.erase(it);
        changed = true;
    }
    for (auto& e : needed)
        if (e.Visibility() != X::Visibility::Collapsed) {
            auto prop = X::UIElement::VisibilityProperty();
            auto binding = e.GetBindingExpression(prop);
            ui->hidden.push_back({winrt::make_weak(e), e.ReadLocalValue(prop),
                                 binding ? binding.ParentBinding() : nullptr});
            e.Visibility(X::Visibility::Collapsed);
            changed = true;
        }
    return changed;
}

static void removeTile(Tile& tile) {
    if (projection->gesture.id == tile.id)
        endFolderGesture(false);
    removeProjectedTile(tile.id);
    off(tile.handlers);
    followNativeMotion(tile, nullptr);
    detach(M::VisualTreeHelper::GetParent(tile.button).try_as<C::Panel>(),
           tile.button);
}

static bool placeLooseFolders(const AppRow& row, const std::vector<Tile*>& loose,
                              bool normalOrder = false) {
    if (loose.empty()) {
        clearFolderPlacement();
        return false;
    }
    // A settings change or a new presenter may precede the shell's arrange pass.
    // LayoutUpdated will supply the new row. Keep any already placed buttons.
    if (row.slots.empty())
        return false;
    std::vector<double> positions;
    if (normalOrder) {
        positions = normalFolderPositions(row, loose.size());
    } else {
        const auto [begin, end] = appRowExtent(row);
        if (auto x = folderRunOrigin(row, begin, end, loose.size()))
            for (size_t i = 0; i < loose.size(); ++i)
                positions.push_back(*x + i * row.folderPitch());
    }
    for (size_t i = positions.size(); i < loose.size(); ++i)
        removeProjectedTile(loose[i]->id);
    if (positions.empty())
        return false;
    projection->motion = allowMotion();
    projection->rowSpace = row.space;
    const auto now = motionTime();
    const bool animateReorder = std::ranges::any_of(
        projection->tiles, [&](const auto& item) { return item.second.x.active(now); });
    const auto& sample = row.slots[row.folderSample];
    const auto sampleBounds = row.folderRect(sample.x);
    auto sampleContent = sampleBounds;
    if (!normalOrder && sample.start) {
        const bool rtl = ui->repeater.FlowDirection() == X::FlowDirection::RightToLeft;
        sampleContent = folderContentBounds(sample, sample.element, row.space, sample.rect.X, rtl);
    }
    projection->order.clear();
    bool moved = false;
    for (size_t i = 0; i < positions.size(); ++i) {
        auto rect = row.folderRect(positions[i]);
        auto content = sampleContent;
        content.X += rect.X - sampleBounds.X;
        moved |= placeProjectedTile(*loose[i], rect, content, nullptr);
    }
    settleProjectedTiles(now, animateReorder);
    if (paintProjection(now) || moved)
        watchPlacementMotion();
    return true;
}

static bool currentPreviewPass(const FolderPreviewPass& pass) {
    return !stopping && ui && !ui->rootDetached && !pass.cancelled &&
           pass.revision == revision && ui->painted == revision;
}
static void showReadyPreview(FolderPreviewPass& pass, size_t index) {
    auto& job = pass.jobs[index];
    if (previews->at(job.folder.id).pixels != job.pixels) {
        auto frame = std::move(job.frame);
        auto bitmap = frame.empty() ? ui->emptyPreview : previewBitmap(frame);
        if (!currentPreviewPass(pass))
            return;
        // A XAML property can dispatch layout or shell callbacks. Hold a local
        // button and reacquire the cache after checking the generation again.
        if (index < ui->tiles.size() && ui->tiles[index].id == job.folder.id) {
            auto button = ui->tiles[index].button;
            if (auto image = button.Content().try_as<C::Image>())
                image.Source(bitmap);
        }
        if (!currentPreviewPass(pass))
            return;
        (*previews)[job.folder.id] = {job.pixels, bitmap};
        if (!liveIcons->empty())
            requestLayout();
    }
    if (job.legacyPin && currentPreviewPass(pass) && pass.directory == config.parent_path())
        refreshExistingPin(job.folder, *job.pixels);
}
static void previewTick() {
    KillTimer(controller, kPreviewTimer);
    previewTimerPending = false;
    static bool publishing{};
    if (publishing)
        return;
    struct Publishing {
        bool& active;
        ~Publishing() { active = false; }
    } guard{publishing};
    publishing = true;
    if (auto pass = previewPass) {
        const auto ready = pass->completed.load();
        if (!currentPreviewPass(*pass)) {
            pass->cancelled = true;
            pass->delivered = ready;
        } else {
            // At most one mosaic per low-priority message, with room for input and paint.
            while (pass->delivered < ready) {
                const auto index = pass->delivered++;
                const auto& job = pass->jobs[index];
                const auto found = previews->find(job.folder.id);
                if (!job.pixels || found == previews->end() ||
                    (job.pixels == found->second.pixels && !job.legacyPin))
                    continue;
                try {
                    showReadyPreview(*pass, index);
                } catch (...) {
                    Wh_Log(L"Folder preview update deferred: %08X", winrt::to_hresult());
                }
                break;
            }
        }
        if (stopping || pass != previewPass)
            return;
        // Recheck after clearing the notification flag to cover results arriving during paint.
        pass->notified = false;
        const bool finished = pass->finished.load();
        if (pass->delivered < pass->completed.load())
            requestPreviewTick();
        else if (finished)
            stopPreviewThread();
    }
    startPreviewPass();
}

static bool hiddenFixedRow(const FrameworkElement& row) {
    return !row || row.Visibility() != X::Visibility::Visible ||
           row.ActualWidth() < 2 || row.ActualHeight() < 2;
}
static bool slatePosture() {
    if (GetSystemMetrics(SM_MAXIMUMTOUCHES) <= 0 || GetSystemMetrics(SM_CONVERTIBLESLATEMODE) != 0)
        return false;
    // Touch desktops can also report zero for ConvertibleSlateMode.
    AR_STATE rotation{};
    if (GetAutoRotationState(&rotation) && !(rotation & (AR_NOT_SUPPORTED | AR_NOSENSOR)))
        return !(rotation & AR_LAPTOP);
    try {
        using namespace W::UI::ViewManagement;
        auto interop = winrt::get_activation_factory<UIViewSettings, ::IUIViewSettingsInterop>();
        UIViewSettings settings{nullptr};
        return SUCCEEDED(interop->GetForWindow(ui->primary, winrt::guid_of<IUIViewSettings>(),
                                               winrt::put_abi(settings))) &&
               settings && settings.UserInteractionMode() == UserInteractionMode::Touch;
    } catch (const winrt::hresult_error&) {
        return false;
    }
}
static void refreshRowMetrics(bool slate, double scale) {
    bool changed = ui->measuredSlate &&
                   (*ui->measuredSlate != slate || std::abs(ui->measuredScale - scale) > .0001);
    if (ui->measuredSlate && *ui->measuredSlate != slate)
        syncFolderBar(slate || folderOnTablet());
    ui->measuredSlate = slate;
    ui->measuredScale = scale;
    if (!changed)
        return;
    stopPlacementFrames();
    projection->flowRejected = false;
    projection->pending.reset();
    projection->releaseAfter = projection->invalidSince = 0;
    projection->normal = {};
    projection->start = nullptr;
    restoreUnusedPositions({});
    restoreRepeaterMargin();
    ui->reserved = 0;
    ui->localMargin = nullptr;
    ui->marginBinding = nullptr;
    ui->rowBounds.reset();
    for (auto& t : ui->tiles) {
        t.plateHost = t.nativePlate = t.peerGlyph = t.tipOwner = nullptr;
        t.peerTip = nullptr;
        t.templatePasses = 0;
        t.plateSearched = false;
        t.plateTheme = X::ElementTheme::Default;
    }
    // Ask XAML for the unmodified slot metrics, for both normal and Start placement.
    ui->repeater.UpdateLayout();
    requestLayout();
}
static void scan() {
    if (stopping || ui->rootDetached || !ui->frame || !ui->root || !ui->overlay)
        return;
    const bool normalOrder = folderPlacement.load() == FolderPlacement::Normal;
    if ((normalOrder && projection->side != FolderPlacement::Normal) ||
        (!normalOrder && !projection->normal.order.empty())) {
        clearFolderPlacement();
        requestLayout();
        return;
    }
    if (!projection->tiles.empty() && fileDragActive)
        return;
    if (deferPlacementScan(motionTime(), primaryMouseDown())) {
        requestLayout();
        return;
    }
    if (ui->painted == revision && !projection->tiles.empty() && hiddenFixedRow(ui->repeater))
        return;
    const bool slate = slatePosture();
    const auto xamlRoot = ui->repeater.XamlRoot();
    const double scale = xamlRoot ? xamlRoot.RasterizationScale() : 1.;
    refreshRowMetrics(slate, scale);
    if (stopping || !ui || ui->rootDetached || !ui->repeater)
        return;
    if (revision != ui->painted) {
        cancelPreviews();
        if (!groups.empty() && !ui->emptyPreview)
            ui->emptyPreview = previewBitmap(previewFrame({}));
        auto previous = std::exchange(ui->tiles, {});
        ui->tiles.reserve(groups.size());
        for (const auto& f : groups) {
            const auto& cached = (*previews)[f.id];
            auto imageSource = cached.image ? cached.image : ui->emptyPreview;
            auto existing = std::find_if(previous.begin(), previous.end(),
                                         [&](auto& tile) { return tile.id == f.id; });
            if (existing == previous.end()) {
                ui->tiles.push_back(makeTile(f, imageSource));
                continue;
            }
            auto b = ui->tiles.emplace_back(std::move(*existing)).button;
            existing->button = nullptr;
            if (X::Automation::AutomationProperties::GetName(b) != f.name) {
                X::Automation::AutomationProperties::SetName(b, f.name);
                ui->tiles.back().tooltip.Content(winrt::box_value(hstring(f.name)));
            }
            if (auto image = b.Content().try_as<C::Image>()) {
                if (image.Source() != imageSource)
                    image.Source(imageSource);
            }
        }
        for (auto& tile : previous)
            if (tile.button)
                removeTile(tile);
        std::erase_if(*previews, [](const auto& entry) {
            return !lookup(groups, entry.first);
        });
        ui->groupByApp.clear();
        for (const auto& folder : groups)
            for (const auto& app : folder.apps) {
                if (!app.groupTaskbarButton || app.id.empty())
                    continue;
                auto [it, added] = ui->groupByApp.try_emplace(app.id, folder.id);
                if (!added && it->second != folder.id)
                    it->second.clear();
            }
        // A single native button can't stand in for two different folders.
        std::erase_if(ui->groupByApp, [](const auto& owner) { return owner.second.empty(); });
        ui->painted = revision;
        ui->previewsPending = !groups.empty();
    }
    if ((ui->previewsPending && !previewThread) || (previewPass && previewPass->finished))
        requestPreviewTick();
    buttons->clear();
    AppRow row;
    if (!ui->tiles.empty())
        row = inspectAppRow(normalOrder, &*buttons);
    else if (!groups.empty())
        collectAppButtons(ui->repeater, &*buttons);
    std::map<wstring, FrameworkElement> anchors;
    std::map<wstring, wstring> previousMembers;
    if (normalOrder)
        for (const auto& host : *dropHosts)
            if (!host.folderId.empty())
                previousMembers.emplace(host.folderId, host.id);
    std::vector<FrameworkElement> childrenToHide;
    std::vector<NativeButton> hosts;
    std::set<wstring> nativeFolders;
    // A presenter can contain an entire app row. Collapse only the member
    // inside it; that presenter's layout width belongs to the other apps too.
    auto hideSharedMember = [&](const FrameworkElement& button) {
        if (normalOrder || row.sharedAppSlots.empty() ||
            !row.sharedAppSlots.contains(winrt::get_abi(repeaterChild(button))))
            return false;
        childrenToHide.push_back(groupedSlot(button));
        return true;
    };
    if (nativeReady.load())
        for (auto& b : *buttons)
            if (auto f = folderForPin(b.id)) {
                if ((normalOrder && !appRowSlot(row, b.element)) || hideSharedMember(b.element))
                    continue;
                hosts.push_back(b);
                nativeFolders.insert(f->id);
            }
    for (auto const& b : *buttons) {
        if (prefix(b.id, kPinPrefix))
            continue;
        auto group = ui->groupByApp.find(b.id);
        if (group == ui->groupByApp.end() || !canGroupClosedButton(b.element))
            continue;
        const auto& id = group->second;
        if (hideSharedMember(b.element))
            continue;
        if (nativeFolders.contains(id)) {
            childrenToHide.push_back(groupedSlot(b.element));
            continue;
        }
        auto [anchor, inserted] = anchors.try_emplace(id, b.element);
        if (!inserted) {
            auto preferred = previousMembers.find(id);
            auto projected = projection->tiles.find(id);
            const bool sameHost = normalOrder && projected != projection->tiles.end() &&
                                  projected->second.nativeHost == b.element;
            if (sameHost || (preferred != previousMembers.end() && equal(preferred->second, b.id)))
                childrenToHide.push_back(groupedSlot(std::exchange(anchor->second, b.element)));
            else
                childrenToHide.push_back(groupedSlot(b.element));
        }
    }
    const bool visibilityChanged = syncHiddenSlots(childrenToHide);
    if (visibilityChanged && (projection->start || !projection->normal.order.empty())) {
        requestLayout();
        return;
    }
    if (visibilityChanged && !ui->tiles.empty())
        row = inspectAppRow(normalOrder);
    if (ui->tiles.empty())
        stopShellMotion();
    else
        bindShellMotion(row.motionAnchor, !normalOrder, !row.slots.empty());
    if (!normalOrder && !row.start && projection->start && ui->shell.output && !ui->shell.visible)
        return;  // A collapsed tablet bar has no usable cells for fallback placement.
    std::erase_if(anchors, [&](const auto& entry) {
        return !appRowSlot(row, entry.second);
    });
    auto folderHosts = anchors;
    // A cached native container without a visible button cannot represent a folder.
    for (const auto& host : hosts) {
        if (!appRowSlot(row, host.element))
            continue;
        if (auto f = folderForPin(host.id))
            folderHosts.insert_or_assign(f->id, host.element);
    }
    // Keep a native fallback for builds or transient layouts where the row
    // cannot be measured. A projected normal row owns its folder gestures.
    if (normalOrder && nativeReady.load()) {
        for (const auto& [folderId, anchor] : anchors) {
            auto appId = appKey(anchor);
            if (!appId.empty()) {
                hosts.push_back({anchor, std::move(appId), folderId});
                nativeFolders.insert(folderId);
            }
        }
    }
    bool positioned = false;
    std::map<wstring, FrameworkElement> proxies;
    try {
        positioned = normalOrder ? positionNormalRow(row, folderHosts, proxies)
                                 : positionByStart(row, folderHosts, proxies);
    } catch (...) {
        positioned = false;
    }
    if (!positioned) {
        if (!projection->tiles.empty() && holdTransientLayout(motionTime())) {
            requestLayout();
            return;
        }
        if (projection->side != FolderPlacement::Normal || !projection->normal.order.empty() || folderDivider ||
            !placedButtons->empty())
            clearFolderPlacement();
    } else
        projection->invalidSince = 0;
    if (positioned) {
        syncOpacity({});
        syncPinCaptions({});
        syncGlyphs({});
        setNativeDrops({});
    } else {
        syncPinCaptions(hosts);
        syncGlyphs(hosts);
        setNativeDrops(hosts);
    }
    syncProxies(proxies);
    std::vector<Tile*> loose;
    std::vector<FrameworkElement> hideGlyphs;
    std::vector<std::pair<double, FrameworkElement>> visualPeers;
    if (!ui->tiles.empty()) {
        for (const auto& peer : *buttons) {
            auto e = peer.element;
            if (e.IsLoaded() && e.IsHitTestVisible() && e.Opacity() > 0 &&
                e.Visibility() == X::Visibility::Visible && e.ActualWidth() >= 2)
                duringCleanup([&] { visualPeers.emplace_back(centerX(layoutBoundsIn(e, ui->overlay)), e); });
        }
        std::ranges::sort(visualPeers, {}, &decltype(visualPeers)::value_type::first);
    }
    for (auto& tile : ui->tiles) {
        auto sample = folderHosts.find(tile.id);
        try {
            auto peer = sample == folderHosts.end() ? FrameworkElement{nullptr} : sample->second;
            if (!visualPeers.empty() && tile.button.IsLoaded()) {
                const double x = centerX(layoutBoundsIn(tile.button, ui->overlay));
                auto it = std::ranges::lower_bound(visualPeers, x, {}, &decltype(visualPeers)::value_type::first);
                if (it == visualPeers.end() || (it != visualPeers.begin() && x - (it-1)->first < it->first - x))
                    --it;
                peer = it->second;
            }
            matchTaskbarPlate(tile, peer, slate, row.folderWidth);
            if (tile.tooltip.IsOpen())
                positionFolderTip(tile.button, tile.tooltip, &tile);
        } catch (...) {
        }
        if (positioned)
            continue;
        if (nativeFolders.contains(tile.id)) {
            removeProjectedTile(tile.id);
            followNativeMotion(tile, nullptr);
            detach(
                M::VisualTreeHelper::GetParent(tile.button).try_as<C::Panel>(),
                tile.button);
            continue;
        }
        auto i = anchors.find(tile.id);
        if (i == anchors.end()) {
            loose.push_back(&tile);
            continue;
        }
        auto anchor = i->second;
        removeProjectedTile(tile.id);
        auto width = anchor.ActualWidth(), height = anchor.ActualHeight();
        auto pos = layoutBoundsIn(anchor, ui->overlay);
        reparent(tile.button, ui->overlay);
        followNativeMotion(tile, anchor);
        if (tile.button.Width() != width)
            tile.button.Width(width);
        if (tile.button.Height() != std::max(1., height))
            tile.button.Height(std::max(1., height));
        if (C::Canvas::GetLeft(tile.button) != pos.X)
            C::Canvas::SetLeft(tile.button, pos.X);
        if (C::Canvas::GetTop(tile.button) != pos.Y)
            C::Canvas::SetTop(tile.button, pos.Y);
        hideGlyphs.push_back(anchor);
    }
    syncOpenPlate();
    syncOpacity(hideGlyphs);
    // A fixed folder already has space inside Start. The normal-order and
    // fallback projections still reserve loose cells outside a dedicated row.
    double gap = (row.embeddedTray || (positioned && !normalOrder)) ? 0 :
        (positioned ? ui->tiles.size() - proxies.size() : loose.size()) *
            row.folderPitch();
    if (normalOrder && positioned)
        for (auto& [key, p] : *placedButtons)
            gap = std::max(0., gap - p.flowExtent);
    if (ui->repeater && (std::abs(gap - ui->reserved) > .001 || (gap && ui->repeater.Margin() != ui->appliedMargin))) {
        if (gap) {
            if (!ui->marginSet || ui->repeater.Margin() != ui->appliedMargin) {
                auto property = FrameworkElement::MarginProperty();
                const auto current = ui->repeater.Margin();
                ui->baseMargin = ui->marginSet ? withoutRowReservation(current) : current;
                ui->localMargin = ui->baseMargin == current ? ui->repeater.ReadLocalValue(property)
                                                            : winrt::box_value(ui->baseMargin);
                auto binding = ui->repeater.GetBindingExpression(property);
                ui->marginBinding = binding ? binding.ParentBinding() : nullptr;
            }
            auto margin = ui->baseMargin;
            margin.Right += gap;
            ui->repeater.Margin(margin);
            ui->appliedMargin = margin;
            ui->marginSet = true;
        } else {
            restoreRepeaterMargin();
            ui->localMargin = nullptr;
            ui->marginBinding = nullptr;
        }
        ui->reserved = gap;
    }
    const bool placedLoose = !positioned && placeLooseFolders(row, loose, normalOrder);
    if (positioned || placedLoose || (!row.slots.empty() && !anchors.empty()))
        syncShellOffsets(true);
}
struct Faded {
    winrt::weak_ref<FrameworkElement> e;
    F::IInspectable old;
};
[[clang::no_destroy]] static std::optional<std::vector<Faded>> faded;
static void unfade(Faded& f) {
    if (auto e = f.e.get(); e && e.Opacity() == 0) {
        if (!f.old || f.old == X::DependencyProperty::UnsetValue())
            e.ClearValue(X::UIElement::OpacityProperty());
        else
            e.SetValue(X::UIElement::OpacityProperty(), f.old);
    }
}
static void syncOpacity(const std::vector<FrameworkElement>& wanted) {
    for (auto i = faded->begin(); i != faded->end();) {
        bool keep = false;
        duringCleanup([&] {
            if (!wanted.empty())
                if (auto e = i->e.get())
                    keep = std::find(wanted.begin(), wanted.end(), e) != wanted.end();
            if (!keep)
                unfade(*i);
        });
        if (keep) {
            ++i;
            continue;
        }
        i = faded->erase(i);
    }
    for (auto const& e : wanted)
        if (e.Opacity() != 0) {
            faded->push_back(
                {winrt::make_weak(e),
                 e.ReadLocalValue(X::UIElement::OpacityProperty())});
            e.Opacity(0);
        }
}
static std::optional<App> droppedShortcut(const wstring& name) {
    fs::path path(name);
    std::error_code error;
    if (!path.is_absolute() || !appFile(path) ||
        !fs::is_regular_file(path, error))
        return {};
    auto app = fromPath(name);
    if (app)
        app->groupTaskbarButton = false;
    return app;
}
static void collectDrops() {
    std::vector<DropJob> completed;
    for (auto job = ui->drops.begin(); job != ui->drops.end();) {
        try {
            if (job->storage) {
                auto status = job->storage.Status();
                if (status == F::AsyncStatus::Started) {
                    ++job;
                    continue;
                }
                if (status == F::AsyncStatus::Completed)
                    for (auto item : job->storage.GetResults())
                        if (item.IsOfType(W::Storage::StorageItemTypes::File))
                            job->paths.emplace_back(item.Path());
            }
        } catch (...) {
            Wh_Log(L"Could not read the dropped shortcut.");
        }
        completed.push_back(std::move(*job));
        job = ui->drops.erase(job);
    }
    if (ui->drops.empty() && controller)
        KillTimer(controller, kDropTimer);
    for (auto& job : completed) {
        bool saved = false;
        if (!stopping && lookup(groups, job.folder)) {
            for (const auto& path : job.paths)
                if (auto app = droppedShortcut(path))
                    job.apps.push_back(std::move(*app));
            if (!job.apps.empty())
                saved = editMove([&](Model& m) {
                    insertDropped(m, job.folder, job.apps, job.before);
                });
        }
        clearIncoming(job.previewToken, saved);
    }
    syncPanel();
}
static FrameworkElement buttonOf(X::DependencyObject);
static void trackNativePress(FrameworkElement const& button, uint32_t pointer,
                             POINT screen, bool mouse, F::Point originInRow) {
    if ((!projection->start && projection->normal.order.empty()) || projection->pending || !button || projection->nativePress)
        return;
    auto slot = repeaterChild(button);
    if (!slot || slot == projection->start)
        return;
    const UINT dpi = GetDpiForWindow(tray());
    auto& press = projection->nativePress.emplace(NativePress{pointer, screen, dpi ? dpi : 96, mouse});
    press.lastContact = motionTime();
    const auto& row = projection->normal;
    for (size_t k = 0; k < row.order.size(); ++k) {
        const auto& app = row.items[row.order[k]];
        if (app.app && app.button == button) {
            press.button = button;
            press.from = k;
            press.originInRow = originInRow;
            break;
        }
    }
}
static bool routedScreenPoint(const I::PointerRoutedEventArgs& e, POINT& screen) {
    auto root = ui->overlay.XamlRoot();
    auto content = root ? root.Content().try_as<X::UIElement>() : nullptr;
    if (!content || !(root.RasterizationScale() > 0))
        return false;
    const auto pt = e.GetCurrentPoint(content).Position();
    const double scale = root.RasterizationScale();
    screen = {LONG(std::lround(pt.X * scale)), LONG(std::lround(pt.Y * scale))};
    return ClientToScreen(xamlClient(ui->primary), &screen) != FALSE;
}
static bool isPrimaryRelease(const W::UI::Input::PointerPoint& point, bool mouse) {
    using Update = W::UI::Input::PointerUpdateKind;
    const auto properties = point.Properties();
    if (properties.IsCanceled())
        return false;
    const auto kind = properties.PointerUpdateKind();
    // ButtonBase can release capture before PointerReleased reaches the root.
    // In that case the last sample may describe the button state as Other.
    return kind == Update::LeftButtonReleased ||
           (kind == Update::Other && !properties.IsLeftButtonPressed() &&
            (mouse ? !primaryMouseDown() : !point.IsInContact()));
}
static wstring taskbarFolderAt(X::DependencyObject node) {
    while (node && node != ui->root) {
        if (auto b = node.try_as<Button>())
            for (const auto& tile : ui->tiles)
                if (tile.button == b)
                    return tile.id;
        node = M::VisualTreeHelper::GetParent(node);
    }
    return {};
}
static void watchRoutedContextMenu();
static void watchFrame() {
    auto root = ui->root;
    auto enterEvent = X::UIElement::DragEnterEvent();
    auto enter = winrt::box_value(X::DragEventHandler(
        [](F::IInspectable const&, X::DragEventArgs const& e) {
            try {
                if (stopping || fileDragActive || nativeAppPointerActive() ||
                    ui->tiles.empty())
                    return;
                auto view = e.DataView();
                if (view.Contains(Data::StandardDataFormats::StorageItems()))
                    prepareFileWindows(view);
            } catch (...) {
            }
        }));
    root.AddHandler(enterEvent, enter, true);
    ui->frameOff.push_back(
        [root, enterEvent, enter] { root.RemoveHandler(enterEvent, enter); });
    auto repeater = ui->repeater;
    auto unload = [](auto const& sender, auto const&) {
        if (stopping || !ui || (sender != ui->root && sender != ui->repeater))
            return;
        discoverFrameFromInput = true;
        requestLayout();
        if (std::exchange(ui->rootDetached, true))
            return;
        releaseFolderBar(false);
        duringCleanup(syncShellPresence);
        cancelPreviews();
        cancelBackgroundMenu();
        auto tile = projection->tiles.find(projection->gesture.id);
        if (projection->gesture.moved && tile != projection->tiles.end())
            duringCleanup([&] { C::Canvas::SetZIndex(tile->second.layer, 0); });
        projection->gesture = {};
        projection->pending.reset();
        projection->nativePress.reset();
        projection->nativeDragging = false;
        stopPlacementFrames();
    };
    auto load = [](auto const& sender, auto const&) {
        if (!stopping && ui && (sender == ui->root || sender == ui->repeater))
            requestLayout();
    };
    for (auto element : {root.as<FrameworkElement>(), repeater}) {
        auto unloaded = element.Unloaded(unload);
        ui->frameOff.push_back([element, unloaded] { element.Unloaded(unloaded); });
        auto loaded = element.Loaded(load);
        ui->frameOff.push_back([element, loaded] { element.Loaded(loaded); });
    }
    duringCleanup(watchRoutedContextMenu);
    auto rowChanged = [row = winrt::make_weak(repeater)](auto&&, auto&&) {
        if (!stopping && ui && !ui->rootDetached && !groups.empty() && ui->repeater == row.get())
            requestLayout();
    };
    auto size = root.SizeChanged(rowChanged);
    ui->frameOff.push_back([root, size] { root.SizeChanged(size); });
    duringCleanup([&] {
        if (auto xamlRoot = root.XamlRoot())
            ui->rowEvents.root = xamlRoot.Changed(winrt::auto_revoke, rowChanged);
    });
    // Realization, recycling and same-size moves have precise events on WinUI
    // repeaters. Other shell templates still receive the bounded layout check.
    if (auto items = repeater.try_as<NativeItemsRepeater>()) {
        duringCleanup([&] {
            auto& events = ui->rowEvents;
            events.prepared = items.ElementPrepared(winrt::auto_revoke, rowChanged);
            events.clearing = items.ElementClearing(winrt::auto_revoke, [rowChanged, row = winrt::make_weak(repeater)](auto&& sender, auto&& args) {
                if (!stopping && ui && !ui->rootDetached && placedButtons && ui->repeater == row.get()) {
                    duringCleanup([&] {
                        auto element = args.Element().template try_as<FrameworkElement>();
                        auto it = placedButtons->find(winrt::get_abi(element));
                        if (it != placedButtons->end()) {
                            auto held = std::move(it->second);
                            placedButtons->erase(it);
                            restorePosition(held);
                        }
                    });
                }
                rowChanged(sender, args);
            });
            events.moved = items.ElementIndexChanged(winrt::auto_revoke, rowChanged);
        });
    }
    auto token = repeater.LayoutUpdated([](auto&&, auto&&) {
        if (!ui->rootDetached && !stopping)
            try {
                syncShellOffsets(false);
                if (projection->start) {
                    projection->rowSpace = rowLayoutSpace();
                    if (paintProjection(motionTime()))
                        watchPlacementMotion();
                }
            } catch (...) {
            }
        if (!stopping && !ui->rootDetached && !groups.empty()) {
            try {
                const auto& row = ui->repeater;
                const RowLayoutBounds bounds{row.ActualOffset(), row.ActualSize(),
                    M::VisualTreeHelper::GetChildrenCount(row), row.FlowDirection(), row.Visibility()};
                if (ui->rowBounds != bounds) {
                    ui->rowBounds = bounds;
                    requestLayout();
                } else if (bounds.visibility == X::Visibility::Visible &&
                           bounds.size.x >= 2 && bounds.size.y >= 2) {
                    scheduleRowLayout(true);
                }
            } catch (...) {
                scheduleRowLayout(true);
            }
        }
    });
    ui->frameOff.push_back([repeater, token] { repeater.LayoutUpdated(token); });
    using Update = W::UI::Input::PointerUpdateKind;
    auto attach = [&](auto event, I::PointerEventHandler handler) {
        auto boxed = winrt::box_value(handler);
        root.AddHandler(event, boxed, true);
        ui->frameOff.push_back(
            [root, event, boxed] { root.RemoveHandler(event, boxed); });
    };
    attach(X::UIElement::PointerPressedEvent(),
           [](F::IInspectable const&, I::PointerRoutedEventArgs const& e) {
               try {
                   if (stopping || groups.empty())
                       return;
                   auto p = e.GetCurrentPoint(nullptr);
                   const auto props = p.Properties();
                   const auto kind = props.PointerUpdateKind();
                   if (props.IsCanceled() || (kind != Update::LeftButtonPressed &&
                       !(kind == Update::Other && props.IsLeftButtonPressed())))
                       return;
                   releaseNativePointer(p.PointerId());
                   POINT screen{};
                   const bool mouse = e.Pointer().PointerDeviceType() ==
                                      W::Devices::Input::PointerDeviceType::Mouse;
                   if (!routedScreenPoint(e, screen))
                       return;
                   auto source =
                       e.OriginalSource().try_as<X::DependencyObject>();
                   if (auto id = taskbarFolderAt(source); !id.empty()) {
                       beginFolderGesture(id, p.PointerId(),
                                          e.GetCurrentPoint(ui->overlay).Position(), mouse);
                       requestLayout();
                       return;
                   }
                   auto button = buttonOf(source);
                   trackNativePress(button, p.PointerId(), screen, mouse, e.GetCurrentPoint(ui->overlay).Position());
                   dismissOutside(screen);
               } catch (...) {
               }
           });
    attach(X::UIElement::PointerMovedEvent(),
           [](F::IInspectable const&, I::PointerRoutedEventArgs const& e) {
               try {
                    if (stopping)
                        return;
                    if (projection->gesture.id.empty() &&
                        !projection->nativePress)
                       return;
                   auto p = e.GetCurrentPoint(nullptr);
                   if (!projection->gesture.id.empty() &&
                       projection->gesture.pointer == p.PointerId()) {
                       if (p.Properties().IsLeftButtonPressed())
                           moveFolderGesture(
                               p.PointerId(), e.GetCurrentPoint(ui->overlay).Position());
                       return;
                   }
                   if (!p.Properties().IsLeftButtonPressed()) {
                       releaseNativePointer(p.PointerId(), isPrimaryRelease(p, projection->nativePress && projection->nativePress->mouse));
                       return;
                   }
                   POINT screen{};
                   if (!routedScreenPoint(e, screen))
                       return;
                   moveNativePress(p.PointerId(), screen, e.GetCurrentPoint(ui->overlay).Position());
               } catch (...) {
               }
           });
    attach(
        X::UIElement::PointerReleasedEvent(),
        [](F::IInspectable const&, I::PointerRoutedEventArgs const& e) {
            try {
                if (!projection->gesture.id.empty() &&
                    projection->gesture.pointer == e.Pointer().PointerId()) {
                    auto p = e.GetCurrentPoint(ui->overlay);
                    if (isPrimaryRelease(p, projection->gesture.mouse)) {
                        moveFolderGesture(p.PointerId(), p.Position());
                        endFolderGesture(true);
                    }
                    return;
                }
                const auto p = e.GetCurrentPoint(nullptr);
                const bool mouse = e.Pointer().PointerDeviceType() == W::Devices::Input::PointerDeviceType::Mouse;
                if (!isPrimaryRelease(p, mouse))
                    return;
                POINT screen{};
                if (projection->nativeDragging && routedScreenPoint(e, screen))
                    moveNativePress(p.PointerId(), screen, e.GetCurrentPoint(ui->overlay).Position());
                releaseNativePointer(p.PointerId(), true);
            } catch (...) {
            }
        });
    I::PointerEventHandler cancel = [](F::IInspectable const&,
                                       I::PointerRoutedEventArgs const& e) {
        try {
            if (!projection->gesture.id.empty() &&
                projection->gesture.pointer == e.Pointer().PointerId())
                endFolderGesture(false);
            releaseNativePointer(e.Pointer().PointerId());
        } catch (...) {
        }
    };
    attach(X::UIElement::PointerCanceledEvent(), cancel);
    attach(X::UIElement::PointerCaptureLostEvent(),
           [](F::IInspectable const&, I::PointerRoutedEventArgs const& e) {
               try {
                   if (!projection->gesture.id.empty() &&
                       projection->gesture.pointer == e.Pointer().PointerId()) {
                       auto point = e.GetCurrentPoint(ui->overlay);
                       const bool release = isPrimaryRelease(point, projection->gesture.mouse);
                       if (release) {
                           moveFolderGesture(point.PointerId(),
                                             point.Position());
                           endFolderGesture(true);
                       } else if (projection->gesture.mouse && !point.Properties().IsCanceled() &&
                                  primaryMouseDown() && folderPlacement.load() == FolderPlacement::Normal) {
                           requestLayout();
                       } else {
                           endFolderGesture(false);
                       }
                       return;
                   }
                   const auto& press = projection->nativePress;
                   if (press && press->pointer == e.Pointer().PointerId()) {
                       const auto point = e.GetCurrentPoint(nullptr);
                       if (!point.Properties().IsCanceled() &&
                           (press->mouse ? primaryMouseDown() : point.IsInContact()))
                           requestLayout();
                       else {
                           const auto pointer = press->pointer;
                           const bool commit = isPrimaryRelease(point, press->mouse);
                           POINT screen{};
                           if (commit && projection->nativeDragging && routedScreenPoint(e, screen))
                               moveNativePress(pointer, screen, e.GetCurrentPoint(ui->overlay).Position());
                           releaseNativePointer(pointer, commit);
                       }
                   }
               } catch (...) {
               }
           });
    I::KeyEventHandler key = [](F::IInspectable const&,
                                I::KeyRoutedEventArgs const& e) {
        try {
            if (projection->nativeDragging && e.Key() == W::System::VirtualKey::Escape) {
                endNativePress(motionTime());
                requestLayout();
            }
            if (!projection->gesture.id.empty() &&
                e.Key() == W::System::VirtualKey::Escape) {
                endFolderGesture(false);
                e.Handled(true);
            }
        } catch (...) {
        }
    };
    auto keyHandler = winrt::box_value(key);
    auto keyEvent = X::UIElement::KeyDownEvent();
    root.AddHandler(keyEvent, keyHandler, true);
    ui->frameOff.push_back([root, keyEvent, keyHandler] {
        root.RemoveHandler(keyEvent, keyHandler);
    });
}
// The shell host sees labels only. Command indices map to the immutable folder
// IDs kept by Explorer for this particular menu. Read just the PIDL path here.
// Resolve the shortcut and its launch metadata only on selection.
struct NativeSelection {
    uint32_t ticket{};
    ULONGLONG opened{};
    bool awaitingGroup{};
    wstring appId, omittedFolder;
    std::unique_ptr<ITEMIDLIST, decltype(&CoTaskMemFree)> shortcut{
        nullptr, &CoTaskMemFree};
    std::vector<MenuAction> actions;
};
static NativeSelection selection;
static uint32_t nextTicket{};
static void clearSelection() {
    cancelBackgroundMenu();
    selection = NativeSelection{};
    if (controller)
        SetWindowTextW(controller, L"");
}
static constexpr UINT_PTR kFindJumpTimer = 0x7470;
static unsigned findAttempts = 0;
static bool isJumpThread(DWORD tid) {
    using Describe = HRESULT(WINAPI*)(HANDLE, PWSTR*);
    static auto describe = reinterpret_cast<Describe>(GetProcAddress(
        GetModuleHandleW(L"kernel32.dll"), "GetThreadDescription"));
    if (!describe || !tid)
        return false;
    const bool current = tid == GetCurrentThreadId();
    auto thread = current ? GetCurrentThread() : OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, tid);
    if (!thread)
        return false;
    PWSTR name = nullptr;
    auto hr = describe(thread, &name);
    if (!current)
        CloseHandle(thread);
    bool found = SUCCEEDED(hr) && name && _wcsicmp(name, L"JumpViewUI") == 0;
    if (name)
        LocalFree(name);
    return found;
}
static bool shellMenuProcess(DWORD pid) {
    if (pid == GetCurrentProcessId())
        return true;
    auto process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process)
        return false;
    wchar_t path[MAX_PATH];
    DWORD length = ARRAYSIZE(path);
    const bool found = QueryFullProcessImageNameW(process, 0, path, &length);
    CloseHandle(process);
    if (!found)
        return false;
    const auto name = PathFindFileNameW(path);
    return !_wcsicmp(name, L"ShellExperienceHost.exe") || !_wcsicmp(name, L"ShellHost.exe") ||
           !_wcsicmp(name, L"ShellAppRuntime.exe");
}
static void stopFindingJumpHost() {
    if (findAttempts) {
        KillTimer(controller, kFindJumpTimer);
        findAttempts = 0;
    }
}
static void notifyJumpHosts(bool discover) {
    HWND h = nullptr;
    if (!discover) {
        bool posted = false;
        while ((h = FindWindowExW(HWND_MESSAGE, h, kHost, nullptr)))
            posted = PostMessageW(h, refreshMsg, 0, 0) || posted;
        if (posted || !selection.ticket)
            return;
        while ((h = FindWindowExW(nullptr, h, L"Windows.UI.Core.CoreWindow", nullptr))) {
            if (isJumpThread(GetWindowThreadProcessId(h, nullptr)))
                PostMessageW(h, refreshMsg, 0, 0);
        }
        return;
    }
    // Explorer can retain an old host and a hidden JumpViewUI thread while a
    // new CoreWindow displays the menu. Ask visible hosts to confirm this ticket.
    while ((h = FindWindowExW(nullptr, h, L"Windows.UI.Core.CoreWindow", nullptr))) {
        DWORD pid = 0;
        if (IsWindowVisible(h) && GetWindowThreadProcessId(h, &pid) && shellMenuProcess(pid))
            PostMessageW(h, refreshMsg, reinterpret_cast<WPARAM>(controller), selection.ticket);
    }
}
static void wakeJumpHosts() {
    stopFindingJumpHost();
    notifyJumpHosts(false);
    if (selection.ticket && SetTimer(controller, kFindJumpTimer, 120, nullptr))
        findAttempts = 7;
}
static void retryJumpHost() {
    if (!findAttempts)
        return;
    if (selection.ticket)
        notifyJumpHosts(true);
    if (!selection.ticket || findAttempts == 1)
        stopFindingJumpHost();
    else
        --findAttempts;
}

static wstring menuShortcutPath(const ITEMIDLIST* pidl) {
    if (!pidl) return {};
    wstring path(32768, L'\0');
    if (!SHGetPathFromIDListEx(pidl, path.data(), static_cast<DWORD>(path.size()), GPFIDL_DEFAULT))
        return {};
    path.resize(wcslen(path.c_str()));
    return path;
}
static void stageNative(wstring id, const ITEMIDLIST* pidl, bool refining = false) {
    if (id.empty() && !pidl) {
        clearSelection();
        wakeJumpHosts();
        return;
    }
    auto f = folderForPin(id);
    NativeSelection next;
    if (!f && pidl)
        next.shortcut.reset(ILCloneFull(pidl));
    if (!f && id.empty() && !next.shortcut) {
        clearSelection();
        wakeJumpHosts();
        return;
    }
    auto owner = f ? nullptr : appMenuOwner(groups, id, menuShortcutPath(next.shortcut.get()));
    if (owner)
        next.omittedFolder = owner->id;
    // Keep an already published command map stable unless the later path
    // disambiguates a different folder. A changed map needs a new ticket.
    if (refining && selection.ticket && next.omittedFolder == selection.omittedFolder) {
        if (next.shortcut)
            selection.shortcut = std::move(next.shortcut);
        return;
    }
    clearSelection();
    next.actions = f ? taskbarFolderActions(*f) : appActions(groups, owner);
    next.appId = std::move(id);
    nextTicket = nextTicket % 0x7ffffffeU + 1;
    next.ticket = nextTicket;
    next.opened = GetTickCount64();
    J::JsonArray labels;
    for (const auto& action : next.actions) {
        if (!f) {
            labels.Append(J::JsonValue::CreateStringValue(action.label));
            continue;
        }
        J::JsonArray row;
        row.Append(J::JsonValue::CreateStringValue(action.label));
        row.Append(
            J::JsonValue::CreateNumberValue(static_cast<int>(action.kind)));
        labels.Append(row);
    }
    auto title = std::to_wstring(next.ticket) + L"|" +
                 std::to_wstring(next.opened) + L"|" +
                 wstring(labels.Stringify());
    if (SetWindowTextW(controller, title.c_str())) {
        selection = std::move(next);
        wakeJumpHosts();
    }
}
static void invokeNativeAction(WPARAM seq, LPARAM ordinal) {
    if (!selection.ticket || seq != selection.ticket || ordinal < 1 ||
        static_cast<size_t>(ordinal) > selection.actions.size())
        return;
    auto command = std::move(selection.actions[ordinal - 1]);
    auto id = std::move(selection.appId);
    auto shortcut = std::move(selection.shortcut);
    clearSelection();  // consume before any dialogue can run a nested message
                       // loop
    if (command.kind != FolderAction::Move) {
        runFolderAction(command);
        return;
    }
    if (!lookup(groups, command.folder))
        return;
    std::optional<App> app;
    if (shortcut) {
        com_ptr<IShellItem> si;
        if (SUCCEEDED(SHCreateItemFromIDList(shortcut.get(),
                                             IID_PPV_ARGS(si.put())))) {
            auto path = display(si.get(), SIGDN_FILESYSPATH);
            if (!path.empty())
                app = fromPath(path);
            if (app && !id.empty())
                app->id = id;
        }
    }
    if (!app)
        app = byId(id);
    if (app)
        moveTo(command.folder, *app);
    else
        note(uiText(UiString::AppMissing));
}

static void initTaskbarState() {
    ui.emplace();
    previews.emplace();
    panel.emplace();
    exitClock.emplace();
    iconHover.emplace();
    fileWindows.emplace();
    folderMenu.emplace();
    buttons.emplace();
    dropOff.emplace();
    dropHosts.emplace();
    liveIcons.emplace();
    pinCaptions.emplace();
    exports.emplace();
    placedButtons.emplace();
    projection.emplace();
    proxyProperties.emplace();
    faded.emplace();
}
static void releaseTaskbarState() noexcept {
    faded.reset();
    proxyProperties.reset();
    projection.reset();
    placedButtons.reset();
    exports.reset();
    pinCaptions.reset();
    liveIcons.reset();
    dropHosts.reset();
    dropOff.reset();
    buttons.reset();
    folderMenu.reset();
    fileWindows.reset();
    iconHover.reset();
    exitClock.reset();
    panel.reset();
    previews.reset();
    ui.reset();
}
static LRESULT CALLBACK controlProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    try {
        if (stopping && msg == kCancelModal) {
            if (!activeModal)
                return 0;
            drainModal = true;
            if (activeModal == ModalKind::Menu)
                EndMenu();
            else if (modalDialog)
                EndDialog(modalDialog, IDCANCEL);
            return 1;
        }
        if (stopping && (msg == kModalDrained ||
                         (msg == WM_TIMER && wp == kModalDrainTimer))) {
            KillTimer(h, kModalDrainTimer);
            if (drainModal && !activeModal)
                SetEvent(modalDrained);
            return 0;
        }
        if (msg == WM_DESTROY) {
            stopPlacementFrames();
            releaseFolderBar(false);
            previewTimerPending = false;
            stopExitFrames();
            return 0;
        }
        if (msg == kStop && stopping) {
            static bool closingController = false;
            if (std::exchange(closingController, true))
                return 0;
            struct FinishStop {
                HWND window;
                ~FinishStop() {
                    DestroyWindow(window);
                    controller = nullptr;
                    published = nullptr;
                    releaseTaskbarState();
                }
            } finish{h};
            stopPlacementFrames();  // Revoke on the XAML thread before any other teardown.
            releaseFolderBar();
            duringCleanup(destroyPanel);
            while (!exports->empty())
                duringCleanup([] { finishExport(exports->back().get(), false); });
            duringCleanup(clearView);
            return 0;
        }
        if (stopping)
            return DefWindowProcW(h, msg, wp, lp);
        if (msg == kRunPreviewTick) {
            previewTick();
            return 0;
        }
        if (msg == kPreviewReady) {
            requestPreviewTick();
            return 0;
        }
        if (msg == kAttachStartupFrame) {
            auto frame = std::exchange(ui->startupFrame, {}).get();
            if (frame && discoverFrameFromInput)
                ensureFrame(frame);
            return 0;
        }
        if (msg == kRestoreFolderBackup) {
            offerFolderRecovery();
            return 0;
        }
        if (msg == kMenuLaunchReady) {
            acceptMenuLaunches();
            return 0;
        }
        if (msg == kExitFrame || (msg == WM_TIMER && wp == kExitTimer)) {
            tickExits();
            return 0;
        }
        if (msg == kButtonRunningChanged) {
            if (!groups.empty())
                requestLayout();
            return 0;
        }
        if (msg == kAppearanceChanged) {
            requestLayout();
            if (panel->window) {
                if (panel->designMenu)
                    applyPanelStyle(panel->requestedStyle, true);
                else
                    restorePanelStyle();
            }
            return 0;
        }
        if (msg == kCheckBackgroundMenu) {
            checkBackgroundMenu(wp);
            return 0;
        }
        if (msg == kExportReady) {
            finishExport(reinterpret_cast<ShortcutExport*>(wp));
            return 0;
        }
        if (msg == kFilesDone || msg == kCatalogDone || msg == kChoicesDone) {
            workerFinished(msg);
            return 0;
        }
        if (msg == WM_TIMER) {
            if (wp == kTabletTouchTimer) {
                finishTabletTouch();
                return 0;
            }
            if (wp == kPreviewTimer) {
                previewTick();
                return 0;
            }
            if (wp == kBackgroundMenuTimer) {
                if (ui->backgroundMenu)
                    checkBackgroundMenu(ui->backgroundMenu->request);
                return 0;
            }
            if (wp == kLayoutTimer) {
                KillTimer(h, kLayoutTimer);
                auto& schedule = ui->layoutSchedule;
                schedule.armed = 0;
                if (!schedule.due)
                    return 0;
                const auto now = GetTickCount64();
                if (now < schedule.due && armLayoutTimer(now))
                    return 0;
                schedule = {};
                if (discoverFrameFromInput && ui->frame) {
                    // A template can replace the app row while keeping the same frame and grid.
                    auto previous = ui->overlay;
                    ensureFrame(ui->frame, nullptr, true);
                    if (!discoverFrameFromInput && ui->overlay == previous)
                        scan();
                } else {
                    scan();
                }
                syncPanel();
                return 0;
            }
            if (wp == kDropTimer) {
                collectDrops();
                return 0;
            }
            if (wp == kFileSurfaceTimer) {
                checkFileWindows();
                return 0;
            }
            if (wp == kIconHoverTimer) {
                previewIconDrop();
                return 0;
            }
            if (wp == kFindJumpTimer) {
                retryJumpHost();
                return 0;
            }
        }
        if (msg == actionMsg) {
            // Ordinals start at one. Zero acknowledges a displayed Jump List.
            if (lp == 0) {
                if (selection.ticket && wp == selection.ticket)
                    stopFindingJumpHost();
            } else {
                invokeNativeAction(wp, lp);
            }
            return 0;
        }
    } catch (...) {
        Wh_Log(L"Taskbar action failed: %08X", winrt::to_hresult());
    }
    return DefWindowProcW(h, msg, wp, lp);
}
static HINSTANCE moduleInstance() {
    HMODULE h = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (PCWSTR)&controlProc, &h);
    return h;
}
static bool ensureControllerWindow() {
    if (stopping)
        return false;
    if (controller)
        return uiThread == GetCurrentThreadId();
    WNDCLASSW wc{};
    wc.lpfnWndProc = controlProc;
    wc.hInstance = moduleInstance();
    wc.lpszClassName = kController;
    if (!RegisterClassW(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
        return false;
    controller = CreateWindowExW(0, kController, L"", 0, 0, 0, 0, 0,
                                 HWND_MESSAGE, nullptr, wc.hInstance, nullptr);
    if (!controller)
        return false;
    uiThread = GetCurrentThreadId();
    published = controller;
    ChangeWindowMessageFilterEx(controller, actionMsg, MSGFLT_ALLOW, nullptr);
    return true;
}
static bool ensureControl() {
    if (!ensureControllerWindow())
        return false;
    if (!loaded) {
        loadModel();
        if (backupAvailable)
            PostMessageW(controller, kRestoreFolderBackup, 0, 0);
    }
    return true;
}
#include <winrt/Windows.UI.Xaml.Automation.Peers.h>

static bool isPrimaryFrame(FrameworkElement const& frame,
                           HWND primary,
                           HMONITOR monitor) {
    if (GetSystemMetrics(SM_CMONITORS) == 1 &&
        !FindWindowW(L"Shell_SecondaryTrayWnd", nullptr))
        return true;
    // The taskbar frames share a UI thread. Use the actual screen position of
    // the frame to identify the owning taskbar window on multi-monitor setups.
    auto bounds = X::Automation::Peers::FrameworkElementAutomationPeer(frame)
                      .GetBoundingRectangle();
    if (bounds.Width <= 0 || bounds.Height <= 0)
        return false;
    POINT center{lround(bounds.X + bounds.Width / 2),
                 lround(bounds.Y + bounds.Height / 2)};
    RECT bar{};
    return MonitorFromPoint(center, MONITOR_DEFAULTTONULL) == monitor &&
           GetWindowRect(primary, &bar) && PtInRect(&bar, center);
}
static bool primaryTaskbarThread(HWND primary) {
    const auto thread = GetCurrentThreadId();
    return primary && (GetWindowThreadProcessId(primary, nullptr) == thread ||
                       GetWindowThreadProcessId(xamlClient(primary), nullptr) == thread);
}
static bool frameworkRepeater(std::wstring_view type) {
    return type == L"Microsoft.UI.Xaml.Controls.ItemsRepeater" ||
           type == L"Windows.UI.Xaml.Controls.ItemsRepeater" ||
           type == L"Windows.UI.Xaml.Controls.ItemsStackPanel";
}
static FrameworkElement findFrameworkAppRow(FrameworkElement const& frame) {
    FrameworkElement candidate{nullptr};
    bool ambiguous = false;
    visit(frame, [&](FrameworkElement const& e) {
        if (ambiguous || e.Visibility() != X::Visibility::Visible)
            return false;
        const auto type = winrt::get_class_name(e);
        if (type == L"Taskbar.TaskListButton" || type == L"SystemTray.SystemTrayFrame")
            return false;
        if (!frameworkRepeater(type) || !usableAnchor(e))
            return true;
        unsigned branches = 0;
        bool hasApp = false;
        const int children = M::VisualTreeHelper::GetChildrenCount(e);
        for (int i = 0; i < children; ++i) {
            bool button = false;
            visit(M::VisualTreeHelper::GetChild(e, i), [&](FrameworkElement const& child) {
                if (button || child.Visibility() != X::Visibility::Visible)
                    return false;
                const auto kind = winrt::get_class_name(child);
                if (kind == L"SystemTray.SystemTrayFrame" || frameworkRepeater(kind))
                    return false;
                if (kind == L"Taskbar.TaskListButton")
                    hasApp = button = true;
                else
                    button = X::Automation::AutomationProperties::GetAutomationId(child) == L"StartButton";
                return !button;
            });
            if (button && ++branches >= 2 && hasApp) {
                ambiguous = !!candidate;
                candidate = e;
                return false;
            }
        }
        return true;
    });
    return ambiguous ? nullptr : candidate;
}
static C::Grid findTaskbarRow(FrameworkElement const& frame, FrameworkElement& repeater) {
    FrameworkElement named{nullptr}, typed{nullptr}, host{nullptr};
    unsigned hosts = 0;
    visit(frame, [&](const FrameworkElement& e) {
        if (repeater || e.Visibility() != X::Visibility::Visible)
            return false;
        if (e.Name() == L"TaskbarFrameRepeater") {
            if (usableAnchor(e))
                repeater = e;
            else if (!named)
                named = e;
            return false;
        }
        auto className = winrt::get_class_name(e);
        std::wstring_view type(className);
        if (auto dot = type.rfind(L'.'); dot != type.npos)
            type.remove_prefix(dot + 1);
        if (type == L"TaskbarFrameRepeater" && (!typed || (!usableAnchor(typed) && usableAnchor(e))))
            typed = e;
        if (type == L"TaskbarItemHost") {
            ++hosts;
            host = e;
        }
        return type != L"TaskListButton" && type != L"SystemTrayFrame";
    });
    if (!repeater)
        repeater = named && !usableAnchor(typed) ? named : typed;
    if (!repeater && hosts == 1) {
        unsigned apps = 0;
        bool start = false;
        visit(host, [&](const FrameworkElement& e) {
            if (start || apps >= 2)
                return false;
            start = X::Automation::AutomationProperties::GetAutomationId(e) == L"StartButton";
            if (winrt::get_class_name(e) == L"Taskbar.TaskListButton") {
                ++apps;
                return false;
            }
            return !start;
        });
        if (start || apps >= 2)
            repeater = host;
    }
    if (!repeater)
        repeater = findFrameworkAppRow(frame);
    // Choose a grid that actually contains the app row. Several buttons in
    // a styled frame may have their own unrelated child named RootGrid.
    C::Grid root{nullptr};
    for (auto node = repeater ? M::VisualTreeHelper::GetParent(repeater) : nullptr;
         node && node != frame; node = M::VisualTreeHelper::GetParent(node)) {
        if (auto grid = node.try_as<C::Grid>()) {
            root = grid;
            if (grid.Name() == L"RootGrid")
                break;
        }
    }
    return root;
}
static void ensureFrame(FrameworkElement frame, X::XamlRoot const& confirmedRoot, bool verifyTemplate) {
    static thread_local bool attaching = false;
    if (stopping || attaching || !frame || !frame.XamlRoot())
        return;
    auto primary = tray();
    const bool confirmed = confirmedRoot && frame.XamlRoot() == confirmedRoot;
    if (!primary || (!confirmed && !primaryTaskbarThread(primary)) ||
        (published.load() && GetCurrentThreadId() != uiThread))
        return;
    if (!verifyTemplate && !discoverFrameFromInput && ui->frame == frame && isPrimaryRoot(frame))
        return;
    attaching = true;
    struct FinishAttachment {
        bool& active;
        ~FinishAttachment() { active = false; }
    } finish{attaching};
    auto monitor = MonitorFromWindow(primary, MONITOR_DEFAULTTONULL);
    if (!monitor || (!confirmed && !isPrimaryFrame(frame, primary, monitor)))
        return;
    discoverFrameFromInput = true;
    FrameworkElement repeater{nullptr};
    auto root = findTaskbarRow(frame, repeater);
    if (!root || !repeater || !ensureControl())
        return;
    if (ui->frame == frame && ui->root == root && ui->repeater == repeater) {
        if (!ui->rootDetached && isPrimaryRoot(frame)) {
            discoverFrameFromInput = false;
            return;
        }
        if (ui->rootDetached && (!root.IsLoaded() || !repeater.IsLoaded()))
            return;
    }
    C::Canvas overlay;
    overlay.FlowDirection(X::FlowDirection::LeftToRight);
    C::Grid::SetColumnSpan(overlay, std::max(1u, root.ColumnDefinitions().Size()));
    if (ui->root)
        // The new root uses the same verified controller thread and XAML dispatcher.
        detachView(true);
    ui->primary = primary;
    ui->monitor = monitor;
    ui->frame = frame;
    ui->root = root;
    ui->repeater = repeater;
    ui->overlay = overlay;
    try {
        root.Children().Append(overlay);
        watchFrame();
    } catch (...) {
        duringCleanup(clearView);
        throw;
    }
    discoverFrameFromInput = ui->rootDetached;
    scan();
}

using TaskContext = void(__fastcall*)(void*,
                                      X::UIElement const&,
                                      I::ContextRequestedEventArgs const&);
static TaskContext oldContext;
using BlankContext = void(__fastcall*)(FrameworkElement const&,
                                       void*,
                                       I::ContextRequestedEventArgs const&,
                                       unsigned long long);
static BlankContext oldBlank;
using BlankContextNoSettings = void(__fastcall*)(FrameworkElement const&,
                                                I::ContextRequestedEventArgs const&,
                                                unsigned long long);
static BlankContextNoSettings oldBlankNoSettings;
using Append = void(__fastcall*)(void*, C::MenuFlyoutItemBase const&);
static Append oldAppend;
using ShowAt = void(__fastcall*)(void*, X::DependencyObject const&, C::Primitives::FlyoutShowOptions const&);
static ShowAt oldMenuShowAt, oldBaseShowAt;
using AbiPointer = int(WINAPI*)(void*, void*);
using AbiApply = int(WINAPI*)(void*);
static AbiPointer oldPointer, oldPointerBoundary;
static AbiApply oldApply;
using FramePeerBounds = int(WINAPI*)(void*, F::Rect*);
static FramePeerBounds oldFramePeerBounds;
static std::atomic<bool> canProbeFramePeer{};
static std::atomic<HWND> probingTaskbar{};
using BlankItems = F::Collections::IVector<C::MenuFlyoutItemBase>;
struct BlankMenuBuild {
    X::XamlRoot root{nullptr};
    wstring folder;
    C::MenuFlyoutItem first{nullptr};
    bool inserting = false;
    bool verified = false;
    FrameworkElement source{nullptr}, target{nullptr};
    bool otherShow = false;
};
static thread_local BlankMenuBuild* buildingBlank;
static FrameworkElement buttonOf(X::DependencyObject e) {
    while (e) {
        auto f = e.try_as<FrameworkElement>();
        if (f && winrt::get_class_name(f) == L"Taskbar.TaskListButton")
            return f;
        e = M::VisualTreeHelper::GetParent(e);
    }
    return nullptr;
}
// Taskbar.View sometimes calls ShowJumpView synchronously, sometimes via a
// posted message. Stage the XAML target only as a fallback; the native group is
// authoritative.
static bool attachPrimaryFor(FrameworkElement const& source,
                             X::XamlRoot const& confirmedRoot = nullptr) {
    if (!source || (published.load() && GetCurrentThreadId() != uiThread))
        return false;
    if (isPrimaryRoot(source))
        return true;
    for (auto node = source ? source.as<X::DependencyObject>() : nullptr; node;
         node = M::VisualTreeHelper::GetParent(node)) {
        auto element = node.try_as<FrameworkElement>();
        if (element &&
            winrt::get_class_name(element) == L"Taskbar.TaskbarFrame") {
            ensureFrame(element, confirmedRoot);
            return isPrimaryRoot(source);
        }
    }
    // A styled background can be a sibling of TaskbarFrame in the same island.
    if (confirmedRoot && source.XamlRoot() == confirmedRoot) {
        FrameworkElement frame{nullptr};
        visit(confirmedRoot.Content(), [&](const FrameworkElement& e) {
            if (!frame && winrt::get_class_name(e) == L"Taskbar.TaskbarFrame")
                frame = e;
            return !frame;
        });
        if (frame) {
            ensureFrame(frame, confirmedRoot);
            return isPrimaryRoot(source);
        }
    }
    return false;
}
static thread_local bool contextActive = false;
static void __fastcall taskContext(void* self,
                                   X::UIElement const& sender,
                                   I::ContextRequestedEventArgs const& args) {
    struct Scope {
        bool previous = std::exchange(contextActive, false);
        ~Scope() { contextActive = previous; }
    } scope;
    try {
        if (!stopping && attachPrimaryFor(sender.try_as<FrameworkElement>()) &&
            controller && GetCurrentThreadId() == uiThread) {
            auto e = buttonOf(sender);
            if (!e)
                e = buttonOf(
                    args.OriginalSource().try_as<X::DependencyObject>());
            auto id = e ? appKey(e) : L"";
            auto f = folderForPin(id);
            if (!f && e)
                if (auto host = activeMemberHost(id, e))
                    f = folderForHost(*host);
            if (f) {
                F::Point pos{};
                bool extended = (GetKeyState(VK_SHIFT) & 0x8000) &&
                                args.TryGetPosition(e, pos);
                if (!extended && showTaskbarFolderMenu(f->id, e)) {
                    clearSelection();
                    args.Handled(true);
                    return;
                }
            }
            stageNative(id, nullptr);
            selection.awaitingGroup = selection.ticket != 0;
            contextActive = true;
        }
    } catch (...) {
        if (controller && GetCurrentThreadId() == uiThread)
            clearSelection();
    }
    oldContext(self, sender, args);
}
static C::MenuFlyoutItem addBlankCommands(const BlankItems& items, const wstring& folder) {
    auto actions = folder.empty()
                       ? std::vector<MenuAction>{{FolderAction::Create,
                                                  {},
                                                  uiText(UiString::CreateMenu)}}
                       : folderActions(folder);
    C::MenuFlyoutItem first{nullptr};
    unsigned index = 0;
    for (auto& action : actions) {
        C::MenuFlyoutItem entry;
        entry.Text(action.label);
        entry.Icon(C::SymbolIcon(menuSymbol(action.kind)));
        auto t = entry.Click([action](auto&&, auto&&) {
            try {
                if (!stopping)
                    runFolderAction(action);
            } catch (...) {
            }
        });
        ui->menuOff.push_back([items, w = winrt::make_weak(entry), t] {
            if (auto v = w.get()) {
                v.Click(t);
                uint32_t position{};
                if (items.IndexOf(v, position))
                    items.RemoveAt(position);
            }
        });
        items.InsertAt(index++, entry);
        if (!first)
            first = entry;
    }
    return first;
}

static void fillBlankMenu(const BlankItems& items, bool finalMenu,
                          BlankMenuBuild* build = buildingBlank) noexcept {
    if (!build || build->inserting || !items || stopping || !controller ||
        GetCurrentThreadId() != uiThread)
        return;
    build->inserting = true;
    try {
        uint32_t index{};
        // A second wrapper may show the same menu, or Explorer may have
        // rebuilt the vector since Append. Only the displayed vector matters.
        if (!build->first || (finalMenu && !items.IndexOf(build->first, index))) {
            if (build->first)
                off(ui->menuOff);
            build->first = addBlankCommands(items, build->folder);
        }
        if (finalMenu && build->first)
            build->verified = true;
    } catch (...) {
        off(ui->menuOff);
        build->first = nullptr;
        build->verified = false;
        Wh_Log(L"Could not add taskbar folder commands: %08X", winrt::to_hresult());
    }
    build->inserting = false;
}

static bool primaryMenuPointer(HWND primary, X::XamlRoot const& root,
                               I::ContextRequestedEventArgs const& args) try {
    if (!primary || !root || !args)
        return false;
    auto content = root.Content().try_as<X::UIElement>();
    F::Point at{};
    POINT cursor{};
    if (!content || !args.TryGetPosition(content, at) || !GetCursorPos(&cursor) ||
        GetAncestor(WindowFromPoint(cursor), GA_ROOT) != primary)
        return false;
    const auto scale = root.RasterizationScale();
    POINT screen{lround(at.X * scale), lround(at.Y * scale)};
    const auto dpi = GetDpiForWindow(primary);
    return ClientToScreen(xamlClient(primary), &screen) &&
           !pastDragThreshold(screen, cursor, dpi ? dpi : 96);
} catch (const winrt::hresult_error&) {
    // A disconnected island cannot supply pointer coordinates. Its event may
    // still identify the primary taskbar through the sender's visual tree.
    return false;
}

static TaskbarPopups openTaskbarPopups(X::XamlRoot const& root) {
    TaskbarPopups result;
    for (const auto& popup : M::VisualTreeHelper::GetOpenPopupsForXamlRoot(root))
        if (popup.IsOpen())
            result.push_back(popup);
    return result;
}
template<typename Accept>
static BlankItems newTaskbarMenu(X::XamlRoot const& root, const TaskbarPopups& previous, Accept accept,
                                bool* ambiguous = nullptr) {
    BlankItems found{nullptr};
    bool matched = false;
    for (const auto& popup : openTaskbarPopups(root)) {
        if (std::ranges::find(previous, popup) != previous.end())
            continue;
        C::MenuFlyoutPresenter presenter{nullptr};
        visit(popup.Child(), [&](const FrameworkElement& e) {
            if (!presenter)
                presenter = e.try_as<C::MenuFlyoutPresenter>();
            return !presenter;
        });
        if (presenter) {
            if (!accept(popup))
                continue;
            // Only a single menu matching the requested target is unambiguous.
            if (matched) {
                if (ambiguous)
                    *ambiguous = true;
                return nullptr;
            }
            matched = true;
            found = presenter.ItemsSource().try_as<BlankItems>();
        }
    }
    return found;
}

// A native context request already identified the shell action. A flyout which
// opens after that call must also identify a placement on the original branch.
static bool nativeMenuTarget(FrameworkElement source, FrameworkElement const& sender,
                             FrameworkElement const& target) {
    if (!target || target == sender)
        return bool(target);
    for (int depth = 0; source && depth <= 40; ++depth) {
        if (source == target)
            return true;
        source = M::VisualTreeHelper::GetParent(source).try_as<FrameworkElement>();
    }
    return false;
}
static void deferBackgroundMenu(FrameworkElement const& source, TaskbarPopups before,
                                FrameworkElement const& target = nullptr,
                                const BlankMenuBuild* native = nullptr) {
    const auto request = backgroundMenuSerial;
    ui->backgroundMenu.emplace(PendingBackgroundMenu{
        source, std::move(before), request, GetTickCount64(), target,
        native ? native->root : nullptr, native ? native->first : nullptr,
        native ? native->folder : wstring{}});
    if (!PostMessageW(controller, kCheckBackgroundMenu, request, 0))
        cancelBackgroundMenu();
}

static bool currentBackgroundMenu(const PendingBackgroundMenu& pending) {
    if (stopping || ui->rootDetached || GetTickCount64() - pending.started >= 400)
        return false;
    if (pending.nativeRoot)
        return pending.source.XamlRoot() == pending.nativeRoot && pending.nativeTarget.XamlRoot() == pending.nativeRoot;
    return !nativeBackgroundMenu && isPrimaryRoot(pending.source);
}
static void finishBackgroundMenu(const PendingBackgroundMenu& pending, const BlankItems& items) {
    if (!ui->backgroundMenu || ui->backgroundMenu->request != pending.request)
        return;
    cancelBackgroundMenu();
    if (items && pending.nativeRoot) {
        BlankMenuBuild build{pending.nativeRoot, pending.folder, pending.first};
        fillBlankMenu(items, true, &build);
    } else if (items) {
        addBlankCommands(items, {});
    }
}

template <typename Show>
static void buildBlankMenu(FrameworkElement const& sender, I::ContextRequestedEventArgs const& args,
                          Show show) {
    if (stopping || buildingBlank || (published.load() && GetCurrentThreadId() != uiThread)) {
        show();
        return;
    }
    BlankMenuBuild build;
    FrameworkElement source{nullptr};
    WPARAM request{};
    bool active = false;
    try {
        source = args ? args.OriginalSource().try_as<FrameworkElement>() : nullptr;
        auto target = sender ? sender : source;
        auto root = target ? target.XamlRoot() : nullptr;
        if (!root && source)
            root = source.XamlRoot();
        auto primary = tray();
        const bool onlyBar = primaryTaskbarThread(primary) && GetSystemMetrics(SM_CMONITORS) == 1 &&
                             !FindWindowW(L"Shell_SecondaryTrayWnd", nullptr);
        const bool knownRoot = root && (onlyBar || primaryMenuPointer(primary, root, args));
        bool attached = false;
        try {
            auto confirmed = knownRoot ? root : nullptr;
            attached = attachPrimaryFor(target, confirmed) ||
                       (source != target && attachPrimaryFor(source, confirmed));
        } catch (...) {
            Wh_Log(L"Taskbar menu: frame discovery failed: %08X", winrt::to_hresult());
        }
        // The shell can request its menu before the icon repeater has loaded.
        // Folder creation needs the controller, but not the icon layout.
        if ((attached || knownRoot || onlyBar) && ensureControl()) {
            clearSelection();
            off(ui->menuOff);
            request = backgroundMenuSerial;
            build.root = root;
            if (!source || source.XamlRoot() != root)
                source = target;
            build.source = source;
            build.target = target;
            if (attached && args) {
                auto id = taskbarFolderAt(args.OriginalSource().try_as<X::DependencyObject>());
                if (!id.empty()) {
                    if (args.Handled()) return;
                    auto tile = std::ranges::find(ui->tiles, id, &Tile::id);
                    if (tile != ui->tiles.end() && showTaskbarFolderMenu(id, tile->button)) {
                        args.Handled(true);
                        return;
                    }
                    build.folder = std::move(id);
                }
            }
            active = true;
            if (!attached)
                Wh_Log(L"Taskbar menu recognized before the folder layout was available.");
        } else {
            Wh_Log(L"Taskbar menu skipped: primary taskbar or its UI thread could not be confirmed.");
        }
    } catch (...) {
        Wh_Log(L"Taskbar menu preparation failed: %08X", winrt::to_hresult());
    }
    if (!active) {
        show();
        return;
    }
    std::optional<TaskbarPopups> previous;
    if (build.root)
        try {
            previous = openTaskbarPopups(build.root);
        } catch (...) {
        }
    struct Scope {
        explicit Scope(BlankMenuBuild& state) { buildingBlank = &state; }
        ~Scope() { buildingBlank = nullptr; }
    } scope(build);
    show();
    if (stopping || backgroundMenuSerial != request)
        return;
    if (sender)
        try {
            auto flyout = sender.ContextFlyout().try_as<C::MenuFlyout>();
            if (flyout && flyout.IsOpen() && flyout.Target() == sender)
                fillBlankMenu(flyout.Items(), true);
        } catch (...) {
        }
    // A shell template can open a local MenuFlyout without assigning it to
    // ContextFlyout or calling either of the known construction wrappers.
    if (!build.verified && previous && source && backgroundMenuSerial == request)
        try {
            auto target = sender ? sender : source;
            bool ambiguous = false;
            auto items = newTaskbarMenu(build.root, *previous, [&](const auto& popup) {
                auto placement = popup.PlacementTarget();
                return placement ? nativeMenuTarget(source, target, placement) : !build.otherShow;
            }, &ambiguous);
            if (backgroundMenuSerial != request)
                return;
            fillBlankMenu(items, true);
            if (!build.verified && !ambiguous && backgroundMenuSerial == request) {
                deferBackgroundMenu(source, std::move(*previous), target, &build);
                return;
            }
        } catch (...) {
        }
    if (!stopping && !build.first)
        Wh_Log(L"Taskbar menu opened without an accessible menu item collection.");
}
static void __fastcall blank(FrameworkElement const& sender, void* settings,
                             I::ContextRequestedEventArgs const& args, unsigned long long flags) {
    buildBlankMenu(sender, args, [&] { oldBlank(sender, settings, args, flags); });
}
static void __fastcall blankNoSettings(FrameworkElement const& sender,
                                      I::ContextRequestedEventArgs const& args, unsigned long long flags) {
    buildBlankMenu(sender, args, [&] { oldBlankNoSettings(sender, args, flags); });
}
static void __fastcall append(void* self,
                              C::MenuFlyoutItemBase const& original) {
    oldAppend(self, original);
    if (!buildingBlank || buildingBlank->first || buildingBlank->inserting || stopping)
        return;
    try {
        fillBlankMenu(static_cast<const F::IInspectable*>(self)->try_as<BlankItems>(), false);
    } catch (...) {
    }
}
static void beforeBlankShow(void* self, X::DependencyObject const& target) {
    if (stopping)
        return;
    if (!buildingBlank) {
        if (!published.load() || GetCurrentThreadId() != uiThread || !ui->backgroundMenu ||
            !ui->backgroundMenu->nativeRoot || ui->rootDetached)
            return;
        try {
            const auto pending = *ui->backgroundMenu;
            auto element = target.try_as<FrameworkElement>();
            if (element && currentBackgroundMenu(pending) && element.XamlRoot() == pending.nativeRoot &&
                nativeMenuTarget(pending.source, pending.nativeTarget, element)) {
                if (auto menu = static_cast<const F::IInspectable*>(self)->try_as<C::MenuFlyout>())
                    finishBackgroundMenu(pending, menu.Items());
            }
        } catch (...) {
        }
        return;
    }
    if (buildingBlank->inserting)
        return;
    try {
        auto element = target.try_as<FrameworkElement>();
        if (element && buildingBlank->root && element.XamlRoot() != buildingBlank->root)
            return;
        if (element && buildingBlank->source &&
            !nativeMenuTarget(buildingBlank->source, buildingBlank->target, element)) {
            buildingBlank->otherShow = true;
            return;
        }
        auto menu = static_cast<const F::IInspectable*>(self)->try_as<C::MenuFlyout>();
        if (menu)
            fillBlankMenu(menu.Items(), true);
    } catch (...) {
    }
}
static void __fastcall menuShowAt(void* self, X::DependencyObject const& target,
                                  C::Primitives::FlyoutShowOptions const& options) {
    beforeBlankShow(self, target);
    oldMenuShowAt(self, target, options);
}
static void __fastcall baseShowAt(void* self, X::DependencyObject const& target,
                                  C::Primitives::FlyoutShowOptions const& options) {
    beforeBlankShow(self, target);
    oldBaseShowAt(self, target, options);
}

static FrameworkElement fromAbi(void* self) {
    FrameworkElement frame{nullptr};
    static_cast<IUnknown*>(self)->QueryInterface(
        winrt::guid_of<FrameworkElement>(), winrt::put_abi(frame));
    return frame;
}
static int WINAPI framePeerBounds(void* self, F::Rect* bounds) {
    const auto hr = oldFramePeerBounds(self, bounds);
    const auto primary = probingTaskbar.load();
    if (FAILED(hr) || !bounds || !primary || stopping || !discoverFrameFromInput)
        return hr;
    duringCleanup([&] {
        if (primary != tray() || !primaryTaskbarThread(primary) ||
            (published.load() && uiThread != GetCurrentThreadId()))
            return;
        if (GetSystemMetrics(SM_CMONITORS) != 1 || FindWindowW(L"Shell_SecondaryTrayWnd", nullptr)) {
            RECT area{};
            POINT center{lround(bounds->X + bounds->Width / 2), lround(bounds->Y + bounds->Height / 2)};
            if (bounds->Width <= 0 || bounds->Height <= 0 || !GetWindowRect(primary, &area) || !PtInRect(&area, center))
                return;
        }
        X::Automation::Peers::FrameworkElementAutomationPeer peer{nullptr};
        if (FAILED(static_cast<IUnknown*>(self)->QueryInterface(
                winrt::guid_of<decltype(peer)>(), winrt::put_abi(peer))))
            return;
        auto frame = peer.Owner().try_as<FrameworkElement>();
        if (frame && winrt::get_class_name(frame) == L"Taskbar.TaskbarFrame" &&
            ensureControllerWindow() && !ui->startupFrame.get()) {
            ui->startupFrame = winrt::make_weak(frame);
            if (!PostMessageW(controller, kAttachStartupFrame, 0, 0))
                ui->startupFrame = {};
        }
    });
    return hr;
}
static int WINAPI frameMove(void* self, void* args) {
    auto hr = oldPointer(self, args);
    if (!stopping && (!published.load() || GetCurrentThreadId() == uiThread))
        try {
            if (!ui->root || ui->rootDetached || discoverFrameFromInput) {
                auto frame = fromAbi(self);
                ensureFrame(frame);
            }
        } catch (...) {
        }
    return hr;
}
static int WINAPI frameApply(void* self) {
    auto hr = oldApply(self);
    if (!stopping)
        try {
            ensureFrame(fromAbi(self), nullptr, true);
        } catch (...) {
        }
    return hr;
}

// On builds with a different context-menu entry point, follow the public XAML
// event. Only plain background elements may lead to the primary taskbar frame.
static bool backgroundPath(FrameworkElement source, FrameworkElement const& target,
                           C::MenuFlyout* attached = nullptr) {
    bool containsTarget = !target;
    for (int depth = 0; source && depth <= 40; ++depth) {
        if (source == ui->overlay)
            return false;
        if (source != ui->frame && source != ui->root && source != ui->repeater &&
            !source.try_as<C::Panel>() && !source.try_as<C::Border>() &&
            !source.try_as<C::ContentPresenter>()) {
            auto type = winrt::get_class_name(source);
            if (type != L"Taskbar.TaskbarBackground" && type != L"Windows.UI.Xaml.Shapes.Rectangle")
                return false;
        }
        containsTarget |= source == target;
        if (attached && !*attached)
            *attached = source.ContextFlyout().try_as<C::MenuFlyout>();
        if (source == ui->frame)
            return containsTarget;
        source = M::VisualTreeHelper::GetParent(source).try_as<FrameworkElement>();
    }
    return false;
}
static BlankItems openBackgroundMenu(FrameworkElement const& source, const TaskbarPopups& before,
                                     bool* ambiguous = nullptr) {
    return newTaskbarMenu(source.XamlRoot(), before, [&](const auto& popup) {
        const auto target = popup.PlacementTarget();
        return target && backgroundPath(source, target);
    }, ambiguous);
}
static void checkBackgroundMenu(WPARAM request) {
    if (!ui->backgroundMenu || ui->backgroundMenu->request != request)
        return;
    // Explorer can open the flyout on a later dispatcher turn. Keep a local
    // snapshot in case a XAML call pumps a newer context request.
    const auto pending = *ui->backgroundMenu;
    BlankItems items{nullptr};
    bool retry = false;
    try {
        if (currentBackgroundMenu(pending)) {
            bool ambiguous = false;
            if (pending.nativeRoot) {
                auto menu = pending.nativeTarget.ContextFlyout().try_as<C::MenuFlyout>();
                auto matches = [&](FrameworkElement const& target) {
                    return nativeMenuTarget(pending.source, pending.nativeTarget, target);
                };
                if (menu && menu.IsOpen() && matches(menu.Target()))
                    items = menu.Items();
                else
                    items = newTaskbarMenu(pending.nativeRoot, pending.before,
                        [&](const auto& popup) { return matches(popup.PlacementTarget()); }, &ambiguous);
            } else {
                items = openBackgroundMenu(pending.source, pending.before, &ambiguous);
            }
            retry = !items && !ambiguous;
        }
    } catch (...) {
    }
    if (!ui->backgroundMenu || ui->backgroundMenu->request != request)
        return;
    if (retry && SetTimer(controller, kBackgroundMenuTimer, 45, nullptr))
        return;
    finishBackgroundMenu(pending, items);
}
static void watchRoutedContextMenu() {
    if (nativeBackgroundMenu && nativeAppMenu)
        return;
    auto frame = ui->frame;
    const auto event = X::UIElement::ContextRequestedEvent();
    auto handler = winrt::box_value(F::TypedEventHandler<X::UIElement, I::ContextRequestedEventArgs>(
        [](const auto&, const I::ContextRequestedEventArgs& args) {
            if (stopping || ui->rootDetached || (nativeBackgroundMenu && nativeAppMenu))
                return;
            duringCleanup([&] {
                if (!nativeBackgroundMenu)
                    cancelBackgroundMenu();
                auto source = args.OriginalSource().try_as<FrameworkElement>();
                if (!source || !isPrimaryRoot(source))
                    return;
                if (!nativeBackgroundMenu)
                    off(ui->menuOff);
                if (!nativeAppMenu)
                    if (auto button = buttonOf(source)) {
                        stageNative(appKey(button), nullptr);
                        return;
                    }
                C::MenuFlyout menu{nullptr};
                if (nativeBackgroundMenu || !backgroundPath(source, nullptr, &menu))
                    return;
                clearSelection();
                if (menu) {
                    if (!menu.IsOpen() || (menu.Target() && backgroundPath(source, menu.Target())))
                        addBlankCommands(menu.Items(), {});
                    return;
                }
                // A class handler may already have opened its own local flyout.
                if (args.Handled()) {
                    if (auto items = openBackgroundMenu(source, {})) {
                        addBlankCommands(items, {});
                        return;
                    }
                }
                deferBackgroundMenu(source, openTaskbarPopups(source.XamlRoot()));
            });
        }));
    frame.AddHandler(event, handler, true);
    ui->frameOff.push_back([frame, event, handler] { frame.RemoveHandler(event, handler); });
}
static int WINAPI frameBoundary(void* self, void* args) {
    auto hr = oldPointerBoundary(self, args);
    if (!stopping && (!published.load() || GetCurrentThreadId() == uiThread))
        duringCleanup([&] {
            if (!ui->root || ui->rootDetached || discoverFrameFromInput)
                ensureFrame(fromAbi(self));
        });
    return hr;
}
using Jump = HRESULT(WINAPI*)(void*, void*, void*, bool);
using GetId = PCWSTR(WINAPI*)(void*);
using GetShortcut = const ITEMIDLIST*(WINAPI*)(void*);
static Jump oldJump;
static GetId groupId;
static GetShortcut groupShortcut;
using GroupTip = HRESULT(WINAPI*)(void*, void*, PWSTR, int);
using LauncherName = HRESULT(WINAPI*)(void*, PWSTR*);
static GroupTip oldGroupTip = nullptr;
static LauncherName oldLauncherName = nullptr;
static std::optional<wstring> currentPinName(void* group) {
    if (stopping || !group || !groupId)
        return {};
    auto raw = groupId(group);
    if (!raw || _wcsnicmp(raw, kPinPrefix, ARRAYSIZE(kPinPrefix) - 1))
        return {};
    std::lock_guard lock(pinNameLock);
    auto i = pinNames.find(raw);
    if (i == pinNames.end())
        return {};
    return i->second;
}
static HRESULT WINAPI groupTip(void* group,
                               void* item,
                               PWSTR buffer,
                               int length) {
    try {
        if (buffer && length > 0)
            if (auto name = currentPinName(group))
                return StringCchCopyW(buffer, length, name->c_str());
    } catch (...) {
    }
    return oldGroupTip(group, item, buffer, length);
}
static HRESULT WINAPI launcherName(void* group, PWSTR* result) {
    try {
        if (result)
            if (auto name = currentPinName(group))
                return SHStrDupW(name->c_str(), result);
    } catch (...) {
    }
    return oldLauncherName(group, result);
}
using NativeClick = HRESULT(WINAPI*)(void*, void*, void*, const void*);
using NativeLaunch = HRESULT(WINAPI*)(void*, void*, const POINT&, int);
static NativeClick oldClick = nullptr;
static NativeLaunch oldLaunch = nullptr;
static bool openPin(void* group) {
    if (stopping || !controller || GetCurrentThreadId() != uiThread || !group ||
        !groupId)
        return false;
    auto raw = groupId(group);
    if (!raw)
        return false;
    auto f = folderForPin(raw);
    FrameworkElement anchor{nullptr};
    if (f) {
        anchor = projectedButton(f->id);
        if (!anchor)
            for (const auto& b : *buttons)
                if (equal(b.id, raw)) {
                    anchor = b.element;
                    break;
                }
    } else if (auto host = activeMemberHost(raw)) {
        f = folderForHost(*host);
        anchor = host->element;
    }
    if (!f || !anchor || !isPrimaryRoot(anchor))
        return false;
    showFolder(f->id, anchor);
    return true;
}
static void openMenuFolder(const wstring& id) {
    if (panel->window && panel->folder == id) {
        if (panel->browsing)
            return;
        if (panel->closing)
            revealPanel();
        if (panel->choosing) navigateBack();
        if (panel->filtering) endFolderSearch();
        SetForegroundWindow(panel->window);
        SetFocus(panel->apps.empty() ? panel->add : panel->list);
        return;
    }
    FrameworkElement anchor = projectedButton(id);
    if (!anchor)
        for (const auto& b : *dropHosts)
            if (auto f = folderForHost(b); f && equal(f->id, id)) {
                anchor = b.element;
                break;
            }
    if (!anchor)
        for (const auto& t : ui->tiles)
            if (t.id == id) {
                anchor = t.button;
                break;
            }
    showFolder(id, anchor);
}
static HRESULT WINAPI clickPin(void* self,
                               void* group,
                               void* item,
                               const void* options) {
    try {
        if (openPin(group))
            return S_OK;
    } catch (...) {
    }
    return oldClick(self, group, item, options);
}
static HRESULT WINAPI launchPin(void* self,
                                void* group,
                                const POINT& pt,
                                int flags) {
    try {
        if (openPin(group))
            return S_OK;
    } catch (...) {
    }
    return oldLaunch(self, group, pt, flags);
}
static HRESULT WINAPI jump(void* self, void* group, void* item, bool flag) {
    try {
        if (!stopping && controller && GetCurrentThreadId() == uiThread) {
            auto raw = group && groupId ? groupId(group) : nullptr;
            wstring id = raw ? raw : L"";
            auto pidl = group && groupShortcut ? groupShortcut(group) : nullptr;
            bool sameContext = selection.awaitingGroup &&
                               GetTickCount64() - selection.opened < 1200 &&
                               ((!id.empty() && equal(id, selection.appId)) ||
                                (id.empty() && contextActive));
            if (sameContext) {
                selection.awaitingGroup = false;
                if (pidl)
                    stageNative(selection.appId, pidl, true);
            } else
                stageNative(id, pidl);
        }
    } catch (...) {
        if (controller && GetCurrentThreadId() == uiThread)
            clearSelection();
    }
    return oldJump(self, group, item, flag);
}

// All XAML controls and registrations below belong to the shell's Jump List UI
// thread.
struct JumpFooter {
    C::ListViewBase system{nullptr};
    C::ListView rows{nullptr};
    winrt::event_token clicked{}, unloaded{};
    HWND controller{};
    uint32_t ticket{};
    bool header{};
    C::StackPanel existing{nullptr};
    bool hadLocalNull{};
};
[[clang::no_destroy]] static thread_local std::optional<JumpFooter> footer;
static thread_local HWND hostWindow = nullptr;
static std::mutex hostsLock;
static std::vector<HWND> hosts;
static void clearFooter() {
    if (!footer)
        return;
    auto old = std::move(*footer);
    footer.reset();
    if (!old.rows)
        return;
    try {
        old.rows.ItemClick(old.clicked);
    } catch (...) {
    }
    try {
        old.system.Unloaded(old.unloaded);
    } catch (...) {
    }
    if (old.existing) {
        uint32_t index{};
        if (old.existing.Children().IndexOf(old.rows, index))
            old.existing.Children().RemoveAt(index);
        return;
    }
    if ((old.header ? old.system.Header() : old.system.Footer()) != old.rows)
        return;
    auto prop = old.header ? C::ListViewBase::HeaderProperty()
                           : C::ListViewBase::FooterProperty();
    if (old.hadLocalNull)
        old.system.SetValue(prop, nullptr);
    else
        old.system.ClearValue(prop);
}
// The system list has a distinctive runtime class. Template variants also
// use the name SystemItemList under SystemItemsContainer.
static C::ListViewBase findSystemList(X::DependencyObject const& node,
                                      bool section = false,
                                      int depth = 0) {
    if (!node || depth > 48)
        return nullptr;
    if (auto element = node.try_as<FrameworkElement>()) {
        if (element.Visibility() == X::Visibility::Collapsed)
            return nullptr;
        auto name = element.Name();
        section = section || name == L"SystemItemsContainer";
        if (auto list = element.try_as<C::ListViewBase>()) {
            if ((section && name == L"SystemItemList") ||
                winrt::get_class_name(element) ==
                    L"JumpViewUI.SystemItemListView")
                return list;
        }
    }
    int count = M::VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < count; ++i)
        if (auto found = findSystemList(M::VisualTreeHelper::GetChild(node, i),
                                        section, depth + 1))
            return found;
    return nullptr;
}
static C::ListViewBase currentSystemList() {
    auto window = X::Window::Current();
    if (!window)
        return nullptr;
    auto root = window.Content();
    // A popup can already be visible while Window.Content is null or still
    // points at the previous page. Search it before the regular tree.
    if (root)
        if (auto element = root.try_as<FrameworkElement>();
            element && element.XamlRoot()) {
            try {
                for (auto p : M::VisualTreeHelper::GetOpenPopupsForXamlRoot(
                         element.XamlRoot()))
                    if (auto list = findSystemList(p.Child()))
                        return list;
            } catch (...) {
            }
        }
    try {
        for (auto p : M::VisualTreeHelper::GetOpenPopups(window))
            if (auto list = findSystemList(p.Child()))
                return list;
    } catch (...) {
    }
    return findSystemList(root);
}
using ReadCaption = int(WINAPI*)(HWND, LPWSTR, int);
static int readMenuCaption(HWND window, wchar_t* buffer, int capacity) {
    static const auto read = reinterpret_cast<ReadCaption>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "InternalGetWindowText"));
    if (read)
        return read(window, buffer, capacity);

    // The controller stores its caption with DefWindowProc. GetWindowText can
    // read it across processes without sending a synchronous message.
    DWORD pid = 0;
    const DWORD tid = GetWindowThreadProcessId(window, &pid);
    if (!tid)
        return 0;
    if (pid != GetCurrentProcessId() || tid == GetCurrentThreadId())
        return GetWindowTextW(window, buffer, capacity);
    DWORD_PTR length = 0;
    return SendMessageTimeoutW(window, WM_GETTEXT, capacity,
                               reinterpret_cast<LPARAM>(buffer),
                               SMTO_ABORTIFHUNG | SMTO_BLOCK, 100, &length)
               ? static_cast<int>(length) : 0;
}
static bool parseMenuStamp(const wchar_t* text,
                           uint32_t& seq,
                           ULONGLONG& time,
                           const wchar_t*& payload) {
    wchar_t* end = nullptr;
    auto value = wcstoull(text, &end, 10);
    if (!value || value > 0x7ffffffe || *end != L'|')
        return false;
    auto begin = end + 1;
    time = wcstoull(begin, &end, 10);
    if (end == begin || *end != L'|')
        return false;
    seq = static_cast<uint32_t>(value);
    payload = end + 1;
    return true;
}
static C::Grid jumpCommandRow(J::IJsonValue const& value) {
    hstring label;
    FolderAction kind = FolderAction::Move;
    if (value.ValueType() == J::JsonValueType::Array) {
        auto row = value.GetArray();
        label = row.GetStringAt(0);
        auto code = row.GetNumberAt(1);
        if (code >= int(FolderAction::Add) && code <= int(FolderAction::Launch))
            kind = static_cast<FolderAction>(int(code));
    } else {
        label = value.GetString();
        if (label == uiText(UiString::CreateMenu))
            kind = FolderAction::Create;
    }
    C::Grid row;
    C::ColumnDefinition glyph, text;
    glyph.Width({32, X::GridUnitType::Pixel});
    text.Width({1, X::GridUnitType::Star});
    row.ColumnDefinitions().Append(glyph);
    row.ColumnDefinitions().Append(text);
    C::SymbolIcon icon(menuSymbol(kind));
    icon.HorizontalAlignment(X::HorizontalAlignment::Left);
    icon.VerticalAlignment(X::VerticalAlignment::Center);
    X::Automation::AutomationProperties::SetAccessibilityView(
        icon, X::Automation::Peers::AccessibilityView::Raw);
    TextBlock line;
    line.Text(label);
    line.TextTrimming(X::TextTrimming::CharacterEllipsis);
    line.VerticalAlignment(X::VerticalAlignment::Center);
    C::Grid::SetColumn(line, 1);
    row.Children().Append(icon);
    row.Children().Append(line);
    X::Automation::AutomationProperties::SetName(row, label);
    return row;
}
static bool attachJump(HWND ctl, C::ListViewBase const& verifiedSystem) {
    wchar_t prefix[96]{};
    uint32_t seq{};
    ULONGLONG time{};
    const wchar_t* payload = nullptr;
    if (!ctl || !readMenuCaption(ctl, prefix, ARRAYSIZE(prefix)) ||
        !parseMenuStamp(prefix, seq, time, payload)) {
        clearFooter();
        return true;
    }
    const bool fresh = GetTickCount64() - time <= 7000;
    if (!fresh && (!footer || footer->controller != ctl || footer->ticket != seq)) {
        clearFooter();
        return true;
    }
    auto system = verifiedSystem ? verifiedSystem : currentSystemList();
    if (footer && footer->controller == ctl && footer->ticket == seq && footer->system == system &&
        footer->rows && footer->rows.XamlRoot())
        return true;
    clearFooter();
    if (!fresh)
        return true;
    if (!system)
        return false;
    auto freeSlot = [&](auto prop) {
        auto local = system.ReadLocalValue(prop);
        return !system.GetValue(prop) &&
               (!local || local == X::DependencyProperty::UnsetValue());
    };
    bool header = !freeSlot(C::ListViewBase::FooterProperty());
    C::StackPanel existing{nullptr};
    if (header && !freeSlot(C::ListViewBase::HeaderProperty())) {
        for (auto slot : {system.Footer(), system.Header()})
            if (slot)
                if (auto stack = slot.try_as<C::StackPanel>()) {
                    if (stack.Orientation() == C::Orientation::Vertical) {
                        existing = stack;
                        break;
                    }
                }
        if (!existing)
            return true;
    }
    std::vector<wchar_t> data(512);
    for (;;) {
        int n = readMenuCaption(ctl, data.data(), static_cast<int>(data.size()));
        if (!n)
            return false;
        if (static_cast<size_t>(n + 1) < data.size())
            break;
        if (data.size() >
            static_cast<size_t>(std::numeric_limits<int>::max() / 2))
            return true;
        data.resize(data.size() * 2);
    }
    uint32_t actual = 0;
    if (!parseMenuStamp(data.data(), actual, time, payload) || actual != seq)
        return false;
    auto labels = J::JsonArray::Parse(payload);
    if (!labels.Size())
        return true;
    C::ListView rows;
    rows.SelectionMode(C::ListViewSelectionMode::None);
    rows.IsItemClickEnabled(true);
    rows.MaxHeight(180);
    rows.HorizontalAlignment(X::HorizontalAlignment::Stretch);
    X::Automation::AutomationProperties::SetName(rows, uiText(UiString::Title));
    for (auto const& value : labels)
        rows.Items().Append(jumpCommandRow(value));
    auto prop = header ? C::ListViewBase::HeaderProperty()
                       : C::ListViewBase::FooterProperty();
    footer.emplace(JumpFooter{system, rows, {}, {}, ctl, seq, header, existing,
                              !system.ReadLocalValue(prop)});
    try {
        footer->clicked = rows.ItemClick(
            [ctl, seq](auto const& sender, C::ItemClickEventArgs const& args) {
                try {
                    if (stopping)
                        return;
                    auto list = sender.template as<C::ListView>();
                    uint32_t index{};
                    if (list.Items().IndexOf(args.ClickedItem(), index)) {
                        SetForegroundWindow(tray());
                        PostMessageW(ctl, actionMsg, seq,
                                     static_cast<LPARAM>(index) + 1);
                    }
                } catch (...) {
                }
            });
        footer->unloaded =
            system.Unloaded([time](auto const& sender, auto const&) {
                try {
                    if (footer && footer->system == sender) {
                        clearFooter();
                        if (hostWindow && !stopping &&
                            GetTickCount64() - time < 450)
                            PostMessageW(hostWindow, refreshMsg, 0, 0);
                    }
                } catch (...) {
                }
            });
        if (existing)
            existing.Children().Append(rows);
        else if (header)
            system.Header(rows);
        else
            system.Footer(rows);
    } catch (...) {
        clearFooter();
        throw;
    }
    return true;
}
static constexpr UINT_PTR kJumpRetry = 1;
static thread_local unsigned attempts = 0;
static thread_local bool probingJump = false, probeAgain = false;
static thread_local HWND searchController = nullptr;
static void stopJumpProbe() {
    if (attempts && hostWindow)
        KillTimer(hostWindow, kJumpRetry);
    attempts = 0;
    probeAgain = false;
}
static void probeJump(C::ListViewBase const& verifiedSystem = nullptr) {
    if (!attempts)
        return;
    if (probingJump) {
        probeAgain = true;
        return;
    }
    KillTimer(hostWindow, kJumpRetry);
    probingJump = true;
    bool done = false;
    try {
        done = attachJump(searchController, verifiedSystem);
    } catch (...) {
    }
    probingJump = false;
    // Attaching a XAML control can pump messages and tear down this host.
    if (stopping || !attempts || !hostWindow)
        return;
    if (std::exchange(probeAgain, false)) {
        // A newer refresh arrived while XAML was attaching the previous rows.
        if (!SetTimer(hostWindow, kJumpRetry, USER_TIMER_MINIMUM, nullptr))
            stopJumpProbe();
        return;
    }
    --attempts;
    if (done || !attempts) {
        stopJumpProbe();
        return;
    }
    const UINT delay = attempts > 4 ? 70 : 260;
    if (!SetTimer(hostWindow, kJumpRetry, delay, nullptr))
        stopJumpProbe();
}
static void startJumpProbe(C::ListViewBase const& verifiedSystem = nullptr) {
    searchController =
        FindWindowExW(HWND_MESSAGE, nullptr, kController, nullptr);
    attempts = 9;
    probeJump(verifiedSystem);
}
static LRESULT CALLBACK hostProc(HWND w, UINT m, WPARAM wp, LPARAM lp) {
    if (m == kStop && stopping) {
        stopJumpProbe();
        try {
            clearFooter();
        } catch (...) {
        }
        DestroyWindow(w);
        hostWindow = nullptr;
        return 0;
    }
    if (!stopping && m == refreshMsg) {
        try {
            startJumpProbe();
        } catch (...) {
        }
        return 0;
    }
    if (!stopping && m == WM_TIMER && wp == kJumpRetry) {
        probeJump();
        return 0;
    }
    if (m == WM_NCDESTROY) {
        std::lock_guard guard(hostsLock);
        std::erase(hosts, w);
    }
    return DefWindowProcW(w, m, wp, lp);
}
static bool ensureHost() {
    if (hostWindow)
        return true;
    WNDCLASSW cls{};
    cls.lpfnWndProc = hostProc;
    cls.hInstance = moduleInstance();
    cls.lpszClassName = kHost;
    if (!RegisterClassW(&cls) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
        return false;
    hostWindow = CreateWindowExW(0, kHost, L"", 0, 0, 0, 0, 0, HWND_MESSAGE,
                                 nullptr, cls.hInstance, nullptr);
    if (!hostWindow)
        return false;
    try {
        std::lock_guard guard(hostsLock);
        if (!stopping) {
            hosts.push_back(hostWindow);
            return true;
        }
    } catch (...) {
    }
    DestroyWindow(hostWindow);
    hostWindow = nullptr;
    return false;
}
static decltype(&DispatchMessageW) oldDispatch;
static bool taskbarInput(const MSG& msg) {
    return msg.message == WM_RBUTTONDOWN || msg.message == WM_LBUTTONDOWN ||
           msg.message == WM_POINTERDOWN || msg.message == WM_CONTEXTMENU ||
           (msg.message == WM_KEYDOWN && (msg.wParam == VK_APPS || msg.wParam == VK_F10));
}
static void findFrameFromInput(HWND window) {
    if (stopping || !discoverFrameFromInput || (published.load() && GetCurrentThreadId() != uiThread))
        return;
    const auto primary = tray();
    if (!primary || GetAncestor(window, GA_ROOT) != primary || !primaryTaskbarThread(primary))
        return;
    if (ui->frame) {
        duringCleanup([&] { ensureFrame(ui->frame, nullptr, true); });
        if (!discoverFrameFromInput)
            return;
    }
    // Some XAML islands expose their content through the focused element,
    // others through Window.Current. Keep the primary-monitor checks in ensureFrame.
    auto inspect = [&](const X::DependencyObject& root) {
        visit(root, [&](const FrameworkElement& e) {
            if (!discoverFrameFromInput)
                return false;
            const auto type = winrt::get_class_name(e);
            if (type == L"Taskbar.TaskbarFrame") {
                ensureFrame(e);
                return false;
            }
            return type != L"Taskbar.TaskListButton" && type != L"SystemTray.SystemTrayFrame";
        });
    };
    duringCleanup([&] {
        auto focus = I::FocusManager::GetFocusedElement().try_as<FrameworkElement>();
        if (focus) {
            attachPrimaryFor(focus);
            if (discoverFrameFromInput && focus.XamlRoot())
                inspect(focus.XamlRoot().Content());
        }
    });
    if (discoverFrameFromInput)
        if (auto current = X::Window::Current())
            inspect(current.Content());
}
static C::ListViewBase visibleJumpListForTicket(HWND ctl, LPARAM ticket) {
    if (!ctl || ctl != FindWindowExW(HWND_MESSAGE, nullptr, kController, nullptr))
        return nullptr;
    wchar_t stamp[96]{};
    uint32_t seq = 0;
    ULONGLONG time = 0;
    const wchar_t* payload = nullptr;
    if (!readMenuCaption(ctl, stamp, ARRAYSIZE(stamp)) ||
        !parseMenuStamp(stamp, seq, time, payload) || ticket != seq ||
        GetTickCount64() - time > 7000)
        return nullptr;
    return currentSystemList();
}
static bool jumpActivation(const MSG& msg) {
    return msg.message == WM_SETFOCUS ||
           (msg.message == WM_SHOWWINDOW && msg.wParam) ||
           (msg.message == WM_ACTIVATE && LOWORD(msg.wParam) != WA_INACTIVE);
}
static LRESULT WINAPI dispatch(const MSG* msg) {
    if (!msg || !msg->hwnd)
        return oldDispatch(msg);
    if ((msg->message == WM_POINTERUPDATE || msg->message == WM_POINTERUP) &&
        !stopping && published.load() && GetCurrentThreadId() == uiThread && projection && projection->nativePress &&
        !projection->nativePress->mouse && ui && !ui->rootDetached &&
        projection->nativePress->pointer == GET_POINTERID_WPARAM(msg->wParam)) {
        duringCleanup([&] {
            auto id = projection->nativePress->pointer;
            POINTER_INFO info{};
            if (!GetPointerInfo(id, &info)) return;
            if (info.pointerFlags & POINTER_FLAG_CANCELED) {
                releaseNativePointer(id);
            } else if (info.pointerFlags & (POINTER_FLAG_INCONTACT | POINTER_FLAG_UP)) {
                if (msg->message == WM_POINTERUPDATE || projection->nativeDragging)
                    moveNativePress(id, info.ptPixelLocation);
                if (msg->message == WM_POINTERUP)
                    releaseNativePointer(id, true);
            }
        });
    }
    if (discoverFrameFromInput.load(std::memory_order_relaxed) &&
        (taskbarInput(*msg) || (discoverFrameMsg && msg->message == discoverFrameMsg)))
        duringCleanup([&] { findFrameFromInput(msg->hwnd); });
    const bool refresh = refreshMsg && msg->message == refreshMsg;
    if (!refresh && !jumpActivation(*msg))
        return oldDispatch(msg);
    const auto probe = refresh ? reinterpret_cast<HWND>(msg->wParam) : nullptr;
    const auto ticket = msg->lParam;
    const auto window = msg->hwnd;
    const auto result = oldDispatch(msg);
    if (stopping || window == hostWindow)
        return result;
    if (!refresh && (attempts ||
        (!hostWindow && (!GetModuleHandleW(L"JumpViewUI.dll") ||
                         !isJumpThread(GetCurrentThreadId())))))
        return result;
    try {
        C::ListViewBase system{nullptr};
        if (probe) {
            if (!IsWindowVisible(window))
                return result;
            system = visibleJumpListForTicket(probe, ticket);
            if (!system)
                return result;
        }
        if (ensureHost()) {
            startJumpProbe(system);
            if (probe && footer && footer->controller == probe && footer->ticket == ticket &&
                footer->system == system)
                PostMessageW(probe, actionMsg, ticket, 0);
        }
    } catch (...) {
    }
    return result;
}

enum class HookStage { Waiting, Installing, RetrySymbols, Queued, Ready, Failed };
static std::atomic<HookStage> groupHooks{HookStage::Waiting};

static bool canAttemptHooks(HookStage stage) {
    return stage == HookStage::Waiting || stage == HookStage::RetrySymbols ||
           stage == HookStage::Queued;
}

static bool ensureModuleHooks(HMODULE module, std::atomic<HookStage>& state,
                              HookStage (*install)(HMODULE), bool apply, PCWSTR name) {
    if (!module || stopping)
        return false;
    auto previous = state.load();
    if (!canAttemptHooks(previous) || !state.compare_exchange_strong(previous, HookStage::Installing))
        return previous == HookStage::Ready;
    auto next = HookStage::Failed;
    try {
        next = previous == HookStage::Queued ? HookStage::Queued : install(module);
        if (next == HookStage::Queued) {
            // Windhawk applies the initial batch when Wh_ModInit succeeds.
            if (!apply || Wh_ApplyHookOperations())
                next = HookStage::Ready;
            else
                Wh_Log(L"%s hooks are registered but Windhawk could not apply them.", name);
        } else {
            if (next == HookStage::RetrySymbols && previous == HookStage::RetrySymbols)
                next = HookStage::Failed;
            Wh_Log(L"Unable to initialize %s. Check symbol availability and Explorer build compatibility.", name);
        }
    } catch (...) {
        // A registration may already have succeeded. Never queue the same detour twice.
        next = HookStage::Failed;
        Wh_Log(L"Could not initialize %s: %08X", name, winrt::to_hresult());
    }
    state.store(next);
    return next == HookStage::Ready;
}
static HookStage wireView(HMODULE m) {
    // Resolve each DLL into locals so shared XAML helpers cannot overwrite the active taskbar hooks.
    decltype(getButtonRunning) getRunning = nullptr;
    decltype(setButtonRunning) setRunning = nullptr;
    AbiPointer pointer = nullptr, entered = nullptr, exited = nullptr;
    AbiApply applyTemplate = nullptr;
    TaskContext context = nullptr;
    BlankContext withSettings = nullptr;
    BlankContextNoSettings withoutSettings = nullptr;
    Append appendItem = nullptr;
    FramePeerBounds peerBounds = nullptr;
    ShowAt menuShow = nullptr, baseShow = nullptr;
    BarExpansionQuery expansionQuery = nullptr;
    BarExpansionUpdate expansionUpdate = nullptr;
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK viewSymbolHooks[] = {
        {{LR"(public: bool __cdecl winrt::Taskbar::implementation::ViewCoordinator::ShouldTaskbarBeExpanded(unsigned __int64,bool))"},
         &expansionQuery, nullptr, true},
        {{LR"(public: void __cdecl winrt::Taskbar::implementation::ViewCoordinator::UpdateIsExpanded(unsigned __int64,enum TaskbarTipTest::TaskbarExpandCollapseReason))"},
         &expansionUpdate, nullptr, true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Taskbar::ITaskListButton>::get_IsRunning(bool *))"},
         &getRunning,
         nullptr,
         true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Taskbar::ITaskListButton>::put_IsRunning(bool))"},
         &setRunning,
         nullptr,
         true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerMoved(void *))"},
         &pointer,
         nullptr,
         true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerEntered(void *))"},
         &entered, nullptr, true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerExited(void *))"},
         &exited, nullptr, true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::OnApplyTemplate(void))"},
         &applyTemplate,
         nullptr,
         true},
        {{LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::OnContextRequested(struct winrt::Windows::UI::Xaml::UIElement const &,struct winrt::Windows::UI::Xaml::Input::ContextRequestedEventArgs const &))"},
         &context,
         nullptr,
         true},
        {{LR"(void __cdecl winrt::Taskbar::implementation::ContextMenus::ShowTaskbarSettingsContextMenu(struct winrt::Windows::UI::Xaml::FrameworkElement const &,struct winrt::WindowsUdk::UI::Shell::TaskbarSettings const &,struct winrt::Windows::UI::Xaml::Input::ContextRequestedEventArgs const &,unsigned __int64))"},
         &withSettings,
         nullptr,
         true},
        {{LR"(void __cdecl winrt::Taskbar::implementation::ContextMenus::ShowTaskbarSettingsContextMenu(struct winrt::Windows::UI::Xaml::FrameworkElement const &,struct winrt::Windows::UI::Xaml::Input::ContextRequestedEventArgs const &,unsigned __int64))"},
         &withoutSettings,
         nullptr,
         true},
        {{LR"(public: __cdecl winrt::impl::consume_Windows_Foundation_Collections_IVector<struct winrt::Windows::Foundation::Collections::IVector<struct winrt::Windows::UI::Xaml::Controls::MenuFlyoutItemBase>,struct winrt::Windows::UI::Xaml::Controls::MenuFlyoutItemBase>::Append(struct winrt::Windows::UI::Xaml::Controls::MenuFlyoutItemBase const &)const )"},
         &appendItem,
         nullptr,
         true},
        {{LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_Controls_Primitives_IFlyoutBase5<struct winrt::Windows::UI::Xaml::Controls::MenuFlyout>::ShowAt(struct winrt::Windows::UI::Xaml::DependencyObject const &,struct winrt::Windows::UI::Xaml::Controls::Primitives::FlyoutShowOptions const &)const )"},
         &menuShow,
         nullptr,
         true},
        {{LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_Controls_Primitives_IFlyoutBase5<struct winrt::Windows::UI::Xaml::Controls::Primitives::FlyoutBase>::ShowAt(struct winrt::Windows::UI::Xaml::DependencyObject const &,struct winrt::Windows::UI::Xaml::Controls::Primitives::FlyoutShowOptions const &)const )"},
         &baseShow,
         nullptr,
         true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrameAutomationPeer,struct winrt::Windows::UI::Xaml::Automation::Peers::IAutomationPeerOverrides>::GetBoundingRectangleCore(struct winrt::Windows::Foundation::Rect *))"},
         &peerBounds, nullptr, true}};
    if (!WindhawkUtils::HookSymbols(m, viewSymbolHooks, ARRAYSIZE(viewSymbolHooks)))
        return HookStage::RetrySymbols;
    auto hook = [](auto target, auto replacement, auto* original) {
        return target && WindhawkUtils::SetFunctionHook(target, replacement, original);
    };
    const bool moved = hook(pointer, frameMove, &oldPointer);
    const bool applied = hook(applyTemplate, frameApply, &oldApply);
    const bool boundary = !moved && !applied &&
        (hook(entered, frameBoundary, &oldPointerBoundary) || hook(exited, frameBoundary, &oldPointerBoundary));
    const bool appMenu = hook(context, taskContext, &oldContext);
    const bool menuWith = hook(withSettings, blank, &oldBlank);
    const bool menuWithout = hook(withoutSettings, blankNoSettings, &oldBlankNoSettings);
    const bool peer = hook(peerBounds, framePeerBounds, &oldFramePeerBounds);
    if (!moved && !applied && !boundary && !appMenu && !menuWith && !menuWithout && !peer)
        return HookStage::RetrySymbols;

    // A missing optional method must never disable the folder buttons.
    if (expansionQuery && expansionUpdate) {
        updateBarExpansion = expansionUpdate;
        if (!hook(expansionQuery, folderExpansionQuery, &oldBarExpansionQuery))
            updateBarExpansion = nullptr;
    }
    Wh_Log(L"Tablet folder expansion (XAML) = %d.", !!updateBarExpansion);
    getButtonRunning = getRunning;
    hook(setRunning, onButtonRunning, &setButtonRunning);
    if (menuWith || menuWithout) {
        hook(appendItem, append, &oldAppend);
        // The linker can fold the two template instantiations into one function.
        hook(menuShow, menuShowAt, &oldMenuShowAt);
        if (baseShow != menuShow || !oldMenuShowAt)
            hook(baseShow, baseShowAt, &oldBaseShowAt);
    }
    Wh_Log(L"Taskbar menu: with settings=%d, without settings=%d, append=%d, before show=%d.",
           menuWith, menuWithout, !!oldAppend, !!(oldMenuShowAt || oldBaseShowAt));
    return HookStage::Queued;
}
static HookStage wireGroups(HMODULE m) {
    // taskbar.dll
    TrayAction hideTray = nullptr, setHideTimer = nullptr;
    WindhawkUtils::SYMBOL_HOOK groupSymbolHooks[] = {
        {{LR"(public: void __cdecl TrayUI::_Hide(void))"},
         &hideTray, nullptr, true},
        {{LR"(public: void __cdecl TrayUI::_SetAutoHideTimer(void))"},
         &setHideTimer, nullptr, true},
        {{LR"(public: virtual long __cdecl CTaskGroup::GetToolTipText(struct ITaskItem *,unsigned short *,int))"},
         &oldGroupTip,
         groupTip,
         true},
        {{LR"(public: virtual long __cdecl CTaskGroup::GetLauncherName(unsigned short * *))"},
         &oldLauncherName,
         launcherName,
         true},
        {{LR"(public: virtual long __cdecl CTaskListWnd::HandleClick(struct ITaskGroup *,struct ITaskItem *,struct winrt::Windows::System::LauncherOptions const &))"},
         &oldClick,
         clickPin,
         true},
        {{LR"(public: virtual long __cdecl CTaskBand::Launch(struct ITaskGroup *,struct tagPOINT const &,enum LaunchFromTaskbarOptions))"},
         &oldLaunch,
         launchPin,
         true},
        {{LR"(public: virtual unsigned short const * __cdecl CTaskGroup::GetAppID(void))"},
         &groupId},
        {{LR"(public: virtual struct _ITEMIDLIST_ABSOLUTE const * __cdecl CTaskGroup::GetShortcutIDList(void))"},
         &groupShortcut,
         nullptr,
         true},
        {{LR"(public: virtual long __cdecl CTaskListWnd::ShowJumpView(struct ITaskGroup *,struct ITaskItem *,bool))"},
         &oldJump,
         jump,
         true}};
    bool ok = WindhawkUtils::HookSymbols(m, groupSymbolHooks,
                                         ARRAYSIZE(groupSymbolHooks));
    if (ok && groupId) {
        if (hideTray && setHideTimer && hideTray != setHideTimer) {
            scheduleTrayHide = setHideTimer;
            if (!WindhawkUtils::SetFunctionHook(hideTray, folderTrayHide, &oldTrayHide))
                scheduleTrayHide = nullptr;
        }
        Wh_Log(L"Tablet folder expansion (tray) = %d.", !!scheduleTrayHide);
        if (!oldClick && !oldLaunch)
            Wh_Log(L"Native folder pins are unavailable on this Explorer build.");
        return HookStage::Queued;
    }
    return oldGroupTip || oldLauncherName || oldClick || oldLaunch || oldJump
               ? HookStage::Failed : HookStage::RetrySymbols;
}
static void ensureGroupHooks(HMODULE module, bool apply) {
    if (ensureModuleHooks(module, groupHooks, wireGroups, apply, L"taskbar.dll")) {
        const bool ready = groupId && (oldClick || oldLaunch);
        if (nativeReady.exchange(ready) != ready)
            if (auto window = published.load())
                PostMessageW(window, kButtonRunningChanged, 0, 0);
        if (oldJump)
            nativeAppMenu = true;
    }
}
static constexpr PCWSTR taskbarViews[] = {L"Taskbar.View.dll", L"ExplorerExtensions.dll"};
static constexpr unsigned allViews = (1u << std::size(taskbarViews)) - 1;
static std::atomic<HookStage> viewState{HookStage::Waiting};

static void ensureViewHooks(unsigned candidates, bool apply) {
    // Resolution can load another DLL, even on this thread. Merge incoming
    // requests and let one caller resolve symbols without holding a lock.
    constexpr unsigned busy = allViews + 1, applyHooks = busy << 1;
    static std::atomic<unsigned> work{};
    static std::atomic<HookStage> states[std::size(taskbarViews)]{};
    static HMODULE examined[std::size(taskbarViews)]{};
    static unsigned owner = 0;  // Only the elected caller reads or writes this.
    if (stopping || viewState.load() != HookStage::Waiting)
        return;
    if (work.fetch_or(candidates | busy | (apply ? applyHooks : 0)) & busy)
        return;
    for (;;) {
        const unsigned pending = work.fetch_and(busy);
        for (size_t i = 0; i < std::size(taskbarViews) && !stopping &&
                           viewState.load() == HookStage::Waiting; ++i) {
            const unsigned bit = 1u << i;
            if (!((owner ? owner : pending) & bit))
                continue;
            auto module = GetModuleHandleW(taskbarViews[i]);
            if (!module)
                continue;
            if (!owner && examined[i] != module) {
                examined[i] = module;
                states[i] = HookStage::Waiting;
            }
            if (!canAttemptHooks(states[i].load()))
                continue;
            if (ensureModuleHooks(module, states[i], wireView, (pending & applyHooks) != 0,
                                  taskbarViews[i])) {
                canProbeFramePeer = oldFramePeerBounds != nullptr;
                nativeBackgroundMenu = oldBlank || oldBlankNoSettings;
                if (oldContext)
                    nativeAppMenu = true;
                viewState = HookStage::Ready;
                break;
            }
            if (states[i].load() == HookStage::Queued ||
                oldPointer || oldPointerBoundary || oldApply || oldFramePeerBounds || oldContext || oldBlank || oldBlankNoSettings) {
                owner = bit;
                if (states[i].load() == HookStage::Failed)
                    viewState = HookStage::Failed;
                break;
            }
        }
        unsigned expected = busy;
        if (work.compare_exchange_strong(expected, 0))
            return;
    }
}

static bool moduleNameIs(std::wstring_view base, std::wstring_view dll) {
    return (base.size() == dll.size() || base.size() + 4 == dll.size()) &&
           _wcsnicmp(base.data(), dll.data(), base.size()) == 0;
}
static decltype(&LoadLibraryExW) oldLoad;
static HMODULE WINAPI onLoad(LPCWSTR name, HANDLE file, DWORD flags) {
    auto m = oldLoad(name, file, flags);
    if (!m || !name || stopping ||
        (flags & (DONT_RESOLVE_DLL_REFERENCES | LOAD_LIBRARY_AS_DATAFILE |
                  LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE | LOAD_LIBRARY_AS_IMAGE_RESOURCE)))
        return m;
    const bool needView = viewState.load() == HookStage::Waiting;
    const bool needGroups = canAttemptHooks(groupHooks.load());
    if (needView || needGroups) {
        std::wstring_view base(name);
        base.remove_prefix(base.find_last_of(L"/\\") + 1);
        if (needView)
            for (size_t i = 0; i < std::size(taskbarViews); ++i)
                if (moduleNameIs(base, taskbarViews[i]) && m == GetModuleHandleW(taskbarViews[i]))
                    ensureViewHooks(1u << i, true);
        if (needGroups && moduleNameIs(base, L"taskbar.dll") && m == GetModuleHandleW(L"taskbar.dll"))
            ensureGroupHooks(m, true);
    }
    return m;
}
static bool explorer = false;
static bool separateFolderProcess() {
    DWORD trayOwner = 0;
    GetWindowThreadProcessId(FindWindowW(L"Shell_TrayWnd", nullptr), &trayOwner);
    if (!trayOwner || trayOwner == GetCurrentProcessId())
        return false;
    int count = 0;
    auto args = CommandLineToArgvW(GetCommandLineW(), &count);
    if (!args)
        return false;
    bool separate = false;
    for (int i = 1; i < count && !separate; ++i)
        separate = !_wcsicmp(args[i], L"/separate") || !_wcsnicmp(args[i], L"/factory,", 9);
    LocalFree(args);
    return separate;
}
static HANDLE stopFrameProbe = nullptr;
[[clang::no_destroy]] static std::optional<std::thread> frameProbeWorker;

static void queryTaskbarPeer(IUIAutomation* automation, HWND primary, HWND bridge) {
    VARIANT value{};
    value.vt = VT_BSTR;
    value.bstrVal = SysAllocString(L"Taskbar.TaskbarFrameAutomationPeer");
    if (!value.bstrVal)
        return;
    com_ptr<IUIAutomationCondition> condition;
    const auto hr = automation->CreatePropertyCondition(UIA_ClassNamePropertyId, value, condition.put());
    VariantClear(&value);
    if (FAILED(hr) || !condition)
        return;
    com_ptr<IUIAutomationElement> root, peer;
    if (FAILED(automation->ElementFromHandle(bridge, root.put())) || !root ||
        FAILED(root->FindFirst(TreeScope_Descendants, condition.get(), peer.put())) || !peer ||
        stopping || !discoverFrameFromInput)
        return;
    // The provider exposes Owner() on the XAML thread. Capture it only for this
    // request and build the folder UI after the accessibility call has returned.
    probingTaskbar = primary;
    struct EndProbe { ~EndProbe() { probingTaskbar = nullptr; } } end;
    RECT bounds{};
    peer->get_CurrentBoundingRectangle(&bounds);
}
static void discoverExistingTaskbar() {
    const auto apartment = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    struct EndApartment {
        HRESULT result;
        ~EndApartment() { if (SUCCEEDED(result)) CoUninitialize(); }
    } end{apartment};
    com_ptr<IUIAutomation> automation;
    // The first attempt is immediate. Later attempts cover Explorer creating
    // the bridge or realizing its accessibility tree during sign-in.
    for (DWORD delay : {0, 60, 160, 360, 800, 1400}) {
        if (stopping || !discoverFrameFromInput || WaitForSingleObject(stopFrameProbe, delay) != WAIT_TIMEOUT ||
            stopping || !discoverFrameFromInput)
            break;
        auto primary = tray();
        DWORD pid = 0;
        auto mainThread = GetWindowThreadProcessId(primary, &pid);
        if (!mainThread || pid != GetCurrentProcessId())
            continue;
        auto bridge = xamlClient(primary);
        if (discoverFrameMsg) {
            PostMessageW(bridge, discoverFrameMsg, 0, 0);
            if (GetWindowThreadProcessId(bridge, nullptr) != mainThread)
                PostMessageW(primary, discoverFrameMsg, 0, 0);
        }
        if (!canProbeFramePeer || FAILED(apartment))
            continue;
        if (!automation) {
            if (FAILED(CoCreateInstance(__uuidof(CUIAutomation8), nullptr, CLSCTX_INPROC_SERVER,
                                        IID_PPV_ARGS(automation.put()))) &&
                FAILED(CoCreateInstance(__uuidof(CUIAutomation), nullptr, CLSCTX_INPROC_SERVER,
                                        IID_PPV_ARGS(automation.put()))))
                continue;
            if (auto timed = automation.try_as<IUIAutomation2>()) {
                timed->put_ConnectionTimeout(800);
                timed->put_TransactionTimeout(800);
            }
        }
        queryTaskbarPeer(automation.get(), primary, bridge);
    }
}
BOOL Wh_ModInit() {
    wchar_t path[MAX_PATH]{};
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    explorer = equal(fs::path(path).filename().wstring(), L"explorer.exe") && !separateFolderProcess();
    if (explorer) {
        readAppearanceSettings();
        modalDrained = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!modalDrained)
            return FALSE;
        try {
            initTaskbarState();
        } catch (...) {
            releaseTaskbarState();
            CloseHandle(std::exchange(modalDrained, nullptr));
            return FALSE;
        }
    }
    bool messages = WindhawkUtils::SetFunctionHook(DispatchMessageW, dispatch,
                                                   &oldDispatch);
    if (!explorer)
        return messages;
    discoverFrameFromInput = true;
    auto kb = GetModuleHandleW(L"kernelbase.dll");
    auto load = reinterpret_cast<decltype(&LoadLibraryExW)>(
        GetProcAddress(kb, "LoadLibraryExW"));
    bool loader =
        load && WindhawkUtils::SetFunctionHook(load, onLoad, &oldLoad);
    ensureViewHooks(allViews, false);
    const auto state = viewState.load();
    if (state == HookStage::Failed || (state != HookStage::Ready && !loader && !messages)) {
        Wh_Log(L"Taskbar Folders initialization failed: the taskbar view is unavailable.");
        releaseTaskbarState();
        CloseHandle(std::exchange(modalDrained, nullptr));
        return FALSE;
    }
    if (state != HookStage::Ready)
        Wh_Log(L"Waiting for a compatible Windows 11 taskbar view.");
    return TRUE;
}
void Wh_ModSettingsChanged() {
    if (!explorer || stopping)
        return;
    readAppearanceSettings();
    if (auto w = published.load(); w && !stopping)
        PostMessageW(w, kAppearanceChanged, 0, 0);
}
void Wh_ModAfterInit() {
    if (explorer) {
        ensureViewHooks(allViews, true);
        if (discoverFrameFromInput && !stopping) {
            stopFrameProbe = CreateEventW(nullptr, TRUE, FALSE, nullptr);
            if (stopFrameProbe)
                try {
                    frameProbeWorker.emplace([] { duringCleanup(discoverExistingTaskbar); });
                } catch (...) {
                    CloseHandle(std::exchange(stopFrameProbe, nullptr));
                }
        }
        // Native pin and jump-list symbols can take longer than drawing the
        // folders. Their late arrival only needs a layout refresh.
        auto taskbar = GetModuleHandleW(L"taskbar.dll");
        ensureGroupHooks(taskbar, true);
        if (groupHooks.load() == HookStage::RetrySymbols)
            ensureGroupHooks(taskbar, true);
    }
}
void Wh_ModBeforeUninit() {
    stopping = true;
    if (frameProbeWorker) {
        SetEvent(stopFrameProbe);
        frameProbeWorker->join();
        frameProbeWorker.reset();
        CloseHandle(std::exchange(stopFrameProbe, nullptr));
    }
    if (auto w = published.load()) {
        if (SendMessageW(w, kCancelModal, 0, 0))
            WaitForSingleObject(modalDrained, INFINITE);
        SendMessageW(w, kStop, 0, 0);
    }
    if (explorer)
        stopWorkers();
    std::vector<HWND> copy;
    {
        std::lock_guard guard(hostsLock);
        copy = hosts;
    }
    for (auto w : copy)
        if (IsWindow(w))
            SendMessageW(w, kStop, 0, 0);
}
void Wh_ModUninit() {
    // The UI thread already released live objects. Explorer can also unload before its first frame.
    if (explorer) {
        releaseTaskbarState();
        if (modalDrained)
            CloseHandle(std::exchange(modalDrained, nullptr));
        UnregisterClassW(kFileSurfaceClass, moduleInstance());
        UnregisterClassW(kPanelClass, moduleInstance());
        UnregisterClassW(kController, moduleInstance());
    }
    UnregisterClassW(kHost, moduleInstance());
}
