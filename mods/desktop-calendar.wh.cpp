// ==WindhawkMod==
// @id              desktop-calendar
// @name            Desktop Calendar
// @name:es-ES      Calendario de escritorio
// @name:fr-FR      Calendrier de bureau
// @description     Desktop calendars, local notes, weather and twelve themes
// @description:es-ES Calendarios, notas locales, tiempo y doce temas visuales
// @description:fr-FR Calendriers, notes locales, météo et douze thèmes
// @version         1.2
// @author          SharkIT-sys
// @github          https://github.com/SharkIT-sys
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -lgdi32 -luser32 -lwinhttp -lshell32 -ladvapi32 -lcomctl32
// ==/WindhawkMod==

/*
MIT License

Copyright (c) 2026 SharkIT-sys

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

// ==WindhawkModReadme==
/*
# Desktop Calendar

A desktop calendar for Windows 11 with read-only iCalendar subscriptions.
It runs in its own Windhawk tool process. The Language setting below Theme offers
Automatic (Windows), English, Español and Français. Language is the second
setting, below Theme and before the panel settings; there is no language control
inside the widget. Automatic keeps Windows UI and regional settings, with
English fallback. An explicit language changes calendar labels, day/month names
and standard date/time formats even on a different Windows language. It does
not change Windhawk's own language: mod settings/help use Windhawk's host
localization. Imported titles, notes, calendar names and custom date literals
are never translated. The saved first day of the week remains independent.

Add HTTPS or webcal subscriptions in Settings. Google Calendar provides a
secret iCal address; iCloud provides a Public Calendar link. Anyone with a
public iCloud link can read its events. Keep private calendar links secret.

Switch between Compact, Month, Week, Day and Year using the tabs. Select a
date to see its agenda, use the wheel to scroll events, and drag the title
to move the panel. Its position is saved after dragging and on shutdown, then
restored within the available monitor work area. Settings control the initial view, dimensions, opacity,
colors and the header. Today's weather, date and local time share one row,
from left to right. Clock, date and weather sizes are independent and fitted to
the available space, with extra panel height reserved for the calendar.
Date format is editable: `dddd, d MMMM yyyy`, `dd/MM/yyyy`, or for Spanish
`dddd, d 'de' MMMM 'de' yyyy`. Quote literal text with single quotes. Month and
weekday names follow the selected language (Windows region in Automatic). The viewed period stays on a
separate line; navigation never changes today's header date or weather.
Clock color and Date color each accept `auto` or `#RRGGBB`, independently of
the weather. Automatic colors follow the theme accent and text respectively;
custom colors adapt their contrast without overwriting the saved values.
Short date formats leave more room in narrow panels; long text uses an ellipsis.
Choose one of twelve saved themes: Original, Original light, Google Calendar
light/dark, Apple Calendar light/dark, Acrylic (simulated glass), Floating Dock,
Classic XP, Rosé Pine or Outlook light/dark. Original keeps its custom colors;
its six view tabs use a separate row for readable labels. All five calendar
views and saved customization are preserved.
All themes place their six view tabs above one row containing the viewed
period, Today, arrows, refresh and Lock. Long period titles fit the available
width, wrapping within that row only when needed at narrow widths.
Google uses a time rail in its agenda. Apple uses a segmented selector,
circular selections and grouped event rows. Acrylic uses layered surfaces.
It simulates tinted glass in GDI and does not apply native background blur.
Dock uses a floating view strip, date tiles and event cards.
Classic XP uses Tahoma, a blue title bar, framed buttons, raised tabs and a
ruled agenda. Rosé Pine uses Consolas, an asymmetric title, accent rail and
two-column event rows. Outlook uses a view ribbon, calendar grids and meeting
cards with their own time column.
Light/dark variants share their family's geometry. These are visual adaptations,
not exact replicas or account integrations. The top weather/date/clock row
and its independent sizes and colors remain available in every theme.
The viewed-period title uses the selected language's date formatting. First day of
the week follows Windows by default or can be set explicitly to any weekday;
this rotates all calendar views without altering subscription WKST rules.
Entire widget opacity has a 10% display minimum, including a saved value of 0%.
Background-only opacity keeps its full range and does not fade the text.
Recurrence supports DAILY/WEEKLY/MONTHLY/YEARLY with INTERVAL, COUNT, UNTIL,
BYDAY (including monthly/yearly ordinals), BYMONTHDAY, BYMONTH, BYSETPOS and
WKST. Invalid dates and nonexistent source-zone times are skipped without
consuming COUNT. Existing recurrence exceptions and cancellations are retained.
Enable Lock to prevent clicks, wheel navigation and dragging; the unlock
control stays available and the state is remembered after restarting.

The sixth tab, Notes (after Year), opens a standalone, multiline local notebook. It is
not an event editor. Text is stored in a UTF-8 file named
`notebook-<Windows-user-SID>.txt` inside this mod's storage directory (returned by
`Wh_GetModStoragePath`), separately for each Windows account. This file backend
is used on regular and portable installs, without registry/INI text-size limits.
The file has a protected access-control list granting access only to the current
user; saving fails if the file system cannot enforce it (for example FAT/exFAT).
This is not encryption against administrators or backup software. A complete
temporary file is flushed before replacing the previous notebook. Text is saved
automatically after 500 ms without typing, when leaving Notes, on normal tool
shutdown and on Windows session shutdown. Save and Ctrl+S save immediately.
It is not sent to calendar or weather services. It survives restarting the
same mod/Windows; deleting the mod's local data can delete the notes. Text is
plain text, with a limit of 1,048,576 UTF-16 units. A failed save keeps the
unsaved text in memory, displays an error and retries. A read failure leaves the
file unchanged and the editor read-only; Save retries the read. Notes from local
test builds using the old shared `notebook.v1` value are not imported automatically
or deleted. The notebook uses an
opaque, focusable editor for typing; calendar views restore their saved opacity.
Lock makes the editor read-only. Dates and event indicators remain visible
inside thin, unfilled day-selection rings. Hover highlights clickable dates,
agenda rows and controls; locked controls remain inactive.
Ring colors follow the highlighted date: holiday color for holidays and
highlighted Sundays, otherwise the theme accent, including today.
Box background color and View tab bar background independently accept auto or
#RRGGBB. Weekend background also accepts none to remove the shading. Auto
preserves each theme; text contrast adapts to custom surfaces. These settings
do not change the main background, holiday dates or the first day of the week.

View tab bar opacity, Weekend background opacity and Event agenda background
opacity are separate 0–100% controls. Event agenda background color can follow
the theme/box color with auto or use #RRGGBB independently. Surface transparency
keeps text and event marks opaque; Overall calendar opacity (10–100%) fades
everything, including the native Notes editor. It combines with the saved
panel opacity/mode. Notes retains an opaque editing surface before that fade.
Theme is first and Language second. Subsequent settings are consecutive blocks:
panel/transparency, colors/surfaces, header, calendar behavior/subscriptions,
holidays and weather. Each surface color is beside its opacity. Existing
setting names are preserved, so reorganizing does not reset saved values.

Compact view shows colored event dots; Month view shows event labels.
Click an event in the Day, Week or Compact agenda to read its full title,
dates, calendar, notes, location and link when supplied by the subscription.
The details panel preserves line breaks and scrolls with the wheel or arrows;
Close returns to the agenda. Links and notes are displayed as plain text.
Both use +N for events that do not fit. The refresh icon rotates during a
refresh. Failed downloads retain the last valid data in memory for that source.
Import issues and download failures are logged in Windhawk.

In Weather, enter valid latitude and longitude (decimal degrees with a dot).
Choose a place name, metric/imperial units, update interval, font, size and color.
`auto` follows the calendar theme; `#RRGGBB` is adapted for readable contrast.
Hover for feels-like temperature, today's high/low, humidity, wind and reading
age; click to refresh when unlocked. Failed weather requests keep the last valid
reading in memory for those coordinates and units. An asterisk marks failure or
data older than 30 minutes or twice the interval, whichever is longer.
Weather data: [Open-Meteo](https://open-meteo.com/) ([CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)).

In Holidays, enter a five-digit Spanish INE municipality code (not a postal
code), or an alternative holiday iCalendar URL. Published holidays and Sundays
are highlighted. Municipal data comes from [festivos.io](https://festivos.io/api)
under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/).

## Network access

Network access is off by default: all calendar URLs, the alternative holiday
URL, municipality code and weather coordinates are empty. When configured, the widget sends
HTTPS GET requests to each calendar URL and the alternative holiday URL.
Otherwise, a valid municipality code enables three requests per refresh to
`https://festivos.io/v1/<year>/municipio/<INE-code>.ics`, for the previous,
current and next year. The year and municipality code are sent to festivos.io,
revealing the approximate location. Calendar requests include the URL path
and query, including any private access token. Requests happen on load, after
settings changes, on manual refresh and every 15 minutes by default (minimum 5).
WinHTTP uses automatic proxy detection, disables cookies and authentication,
and identifies itself as `desktop-calendar/1.2`. Each response is limited to
8 MiB of iCalendar text, parsed for display and never executed.

Enabled weather with two valid coordinates sends HTTPS GET requests to
`https://api.open-meteo.com/v1/forecast`, with coordinates rounded to three
decimals, selected units and requested weather variables. Open-Meteo also sees
the connection's IP address. Place names and calendar data are not sent to it.
Weather uses the same WinHTTP policy above, with a 64 KiB JSON response limit.
It refreshes on load, settings changes, every 10 minutes by default (5–60),
after one minute on failure, on weather/refresh clicks, resume, time changes
and local date changes. Results for changed coordinates or units are discarded.
To stop all subsequent requests, clear subscription URLs and the municipality
code, and clear either weather coordinate or disable weather.

See the [project README](https://github.com/SharkIT-sys/calendar_desktop#readme)
for supported recurrence rules, exception handling and import limits.
The mod's code uses the [MIT license](https://github.com/SharkIT-sys/calendar_desktop/blob/main/LICENSE).

## Screenshots

The previews below illustrate the earlier five-tab Spanish interface,
with fixed demonstration events, date/time and synthetic weather. They do not
show verified live weather or private subscriptions. Reproduce the full gallery
with `tests/render-gallery.ps1` in the project repository. Previews are 260 px
wide (640 px for the theme gallery); click an image for its full-size capture.

### Compact view

[![Compact view](https://raw.githubusercontent.com/SharkIT-sys/calendar_desktop/main/docs/images/vista-compacta.png)](https://raw.githubusercontent.com/SharkIT-sys/calendar_desktop/main/docs/images/themes/original/vista-compacta.png)

### Month view

[![Month view](https://raw.githubusercontent.com/SharkIT-sys/calendar_desktop/main/docs/images/vista-mes.png)](https://raw.githubusercontent.com/SharkIT-sys/calendar_desktop/main/docs/images/themes/original/vista-mes.png)

### Week view

[![Week view](https://raw.githubusercontent.com/SharkIT-sys/calendar_desktop/main/docs/images/vista-semana.png)](https://raw.githubusercontent.com/SharkIT-sys/calendar_desktop/main/docs/images/themes/original/vista-semana.png)

### Day view

[![Day view](https://raw.githubusercontent.com/SharkIT-sys/calendar_desktop/main/docs/images/vista-dia.png)](https://raw.githubusercontent.com/SharkIT-sys/calendar_desktop/main/docs/images/themes/original/vista-dia.png)

### Year view

[![Year view](https://raw.githubusercontent.com/SharkIT-sys/calendar_desktop/main/docs/images/vista-ano.png)](https://raw.githubusercontent.com/SharkIT-sys/calendar_desktop/main/docs/images/themes/original/vista-ano.png)

### Twelve themes

[![All twelve themes](https://raw.githubusercontent.com/SharkIT-sys/calendar_desktop/main/docs/images/galeria-temas.png)](https://raw.githubusercontent.com/SharkIT-sys/calendar_desktop/main/docs/images/full-size/galeria-temas.png)

[All 60 theme/view previews](https://github.com/SharkIT-sys/calendar_desktop/tree/main/docs/images/themes).
Theme is the first option in Settings. Each preview opens its full-size capture.

### Weather details and custom header

Synthetic weather readings in the hover card, followed by independent clock/date
colors and sizes, both drawn by the actual widget renderer.

[![Weather details](https://raw.githubusercontent.com/SharkIT-sys/calendar_desktop/main/docs/images/detalle-tiempo.png)](https://raw.githubusercontent.com/SharkIT-sys/calendar_desktop/main/docs/images/full-size/detalle-tiempo.png)

[![Custom header](https://raw.githubusercontent.com/SharkIT-sys/calendar_desktop/main/docs/images/cabecera-personalizada.png)](https://raw.githubusercontent.com/SharkIT-sys/calendar_desktop/main/docs/images/full-size/cabecera-personalizada.png)

## Español

Notas, la sexta pestaña tras Año, abre un bloc multilínea independiente de los
eventos. Guarda un archivo UTF-8 `notebook-<SID-del-usuario-Windows>.txt` en el
directorio local del mod que devuelve `Wh_GetModStoragePath`, separado por cuenta.
Funciona igual en instalaciones normales y portátiles, sin los límites de texto
del registro o de INI. Una lista de permisos protegida concede acceso solo al
usuario actual; si el sistema de archivos no puede aplicarla (p. ej. FAT/exFAT),
el guardado falla. No cifra el archivo frente a administradores o copias de
seguridad. Primero escribe y vacía un temporal completo y después sustituye el
archivo anterior. Guarda
automáticamente tras 500 ms sin escribir, al salir de Notas, al cerrar normalmente
el mod y al cerrar la sesión de Windows. Guardar y Ctrl+S guardan de inmediato.
Las notas no se envían a las suscripciones ni al servicio del tiempo y se
conservan al reiniciar el mismo mod o Windows. Borrar los datos locales del
mod puede eliminarlas. El texto es plano y admite hasta 1.048.576 unidades
UTF-16. Si falla el guardado, se conserva en memoria, se muestra el error y
se reintenta. Si falla la lectura, el archivo queda intacto y el editor en modo
lectura; Guardar reintenta la lectura. No importa ni borra automáticamente el
antiguo valor compartido `notebook.v1` de versiones locales de prueba.
El editor usa un fondo opaco y recibe el foco para escribir;
las vistas del calendario recuperan su opacidad guardada. Bloqueo deja el
bloc en modo lectura. La selección de día utiliza aros finos sin relleno,
sin ocultar los indicadores; las filas, fechas y controles pulsables reaccionan
al pasar el ratón.
El aro usa el color de festivos para los festivos y domingos resaltados;
en las demás fechas usa el énfasis del tema, también cuando se trata de hoy.
El título del periodo mostrado comparte fila con Hoy y Bloqueo en todas las
vistas; las seis pestañas permanecen en una fila separada encima.
Fondo de recuadros y Fondo de barra de vistas aceptan auto o #RRGGBB de forma
independiente. Fondo de fines de semana también admite none para quitar el
sombreado. Automático conserva el tema y el texto adapta su contraste sobre
los fondos personalizados. No cambian el fondo principal, los festivos ni
el primer día de semana.

La barra de vistas, el sombreado de fines de semana y el panel inferior de
agenda tienen opacidades independientes de 0 a 100%. La agenda también tiene
color propio: auto sigue el tema o los recuadros; #RRGGBB lo cambia por separado.
Estas transparencias conservan textos e indicadores. Opacidad general del
calendario, de 10 a 100%, atenúa todo, también el editor de Notas, y se combina
con la opacidad y modo del panel ya guardados. Notas mantiene una superficie
de edición opaca antes de esa atenuación. Tras Tema e Idioma se ordenan bloques
consecutivos de panel/transparencia, colores/superficies, cabecera, comportamiento
y suscripciones, festivos y tiempo. Cada color de superficie queda junto a su
opacidad. Se conservan las claves anteriores y sus valores guardados.

Añade tus suscripciones HTTPS o webcal en Configuración. Cambia de vista con
las pestañas Compacta, Mes, Semana, Día y Año. Pulsa una fecha para consultar
su agenda y arrastra el título para mover el panel. Bloqueo impide los cambios
con clics, rueda o arrastre y permite desbloquearlo con el mismo selector.
Pulsa un evento de la agenda de Día, Semana o Compacta para leer su título
completo, fechas, calendario, notas, ubicación y enlace cuando los facilite
la suscripción. La ficha conserva los saltos de línea y se desplaza con la
rueda o las flechas; Cerrar vuelve a la agenda. Los datos se muestran como texto.
La posición se guarda al terminar de arrastrar y al cerrar el mod; se restaura
dentro del área útil de los monitores disponibles. Los meses, días y títulos
de periodo siguen el idioma elegido o la región en Automático. Primer día de la semana permite usar
la región o elegir cualquier día; no cambia el WKST de las suscripciones.
En los ajustes del mod, Idioma aparece justo debajo de Tema y antes de los
ajustes del panel. Automático conserva el idioma y la región de Windows;
English, Español y Français cambian los textos, días, meses y formatos horarios
del calendario. Los formatos estándar de fecha siguen el idioma elegido.
El primer día de semana y los literales de fecha personalizados se conservan.
No se traducen los títulos, notas ni nombres personales de calendarios.
El selector no cambia el idioma global de Windhawk: sus ajustes usan el idioma
del anfitrión, con metadatos en inglés, español y francés. No hay un selector
adicional dentro del calendario.
En opacidad A todo el widget se muestra al menos un 10%, incluso si guardas 0%.
Solo al fondo conserva su rango y mantiene visibles los textos.
Las recurrencias admiten BYDAY, BYMONTHDAY, BYMONTH, BYSETPOS y WKST además de
FREQ, INTERVAL, COUNT y UNTIL, con fechas ordinales, límites y excepciones.
Las fechas inválidas y las horas inexistentes de la zona de origen no consumen COUNT.
Tema ofrece doce opciones: Original, Original claro, Google Calendar claro/oscuro,
Apple Calendar claro/oscuro, Acrylic (cristal simulado), Dock flotante, Clásico XP,
Rosé Pine y Outlook claro/oscuro. Original conserva su distribución y colores;
se mantienen las cinco vistas y los ajustes guardados en todas las familias.
Google coloca Hoy/flechas a la izquierda del título, sobre las pestañas, y usa
agenda con columna horaria. Apple sitúa el selector segmentado sobre el título,
con navegación a su derecha, fechas circulares y eventos agrupados.
Acrylic separa título centrado, controles flotantes y superficies por capas:
simula cristal mediante GDI, sin desenfoque nativo. Dock usa navegación centrada,
selector flotante, fechas en teselas y eventos en tarjetas. Clásico XP combina
Tahoma, barra azul, botones enmarcados, pestañas con relieve y agenda con líneas.
Rosé Pine usa Consolas, título asimétrico, guía de acento y agenda en dos columnas.
Outlook coloca la cinta de vistas sobre Hoy/flechas y el título, con cuadrícula
y tarjetas de reuniones con columna horaria. Las variantes clara/oscura comparten
la distribución de su familia. Son adaptaciones visuales, no réplicas exactas
ni conexiones nuevas de cuentas.
El tiempo de hoy, la fecha y la hora comparten la misma fila, de izquierda a derecha.
Hora, fecha y tiempo tienen tamaños independientes; el panel reserva espacio
para evitar solapamientos y conservar el estilo de los temas.
Color de la hora y Color de la fecha admiten `auto` o `#RRGGBB`, por separado.
En automático siguen el acento y el texto del tema, respectivamente. Los colores
personalizados adaptan su contraste sin sobrescribir el valor guardado.
Formato de la fecha permite elegir su contenido y orden, por ejemplo
`dddd, d 'de' MMMM 'de' yyyy`, `dd/MM/yyyy` o `'Hoy: 'dddd d`.
El periodo consultado se muestra aparte, sin cambiar la fecha actual.
En Tiempo meteorológico configura las coordenadas, unidades, intervalo,
fuente, tamaño y color (`auto` o `#RRGGBB`, con contraste adaptado al tema).
Pasa el ratón para ver los detalles; pulsa para actualizar si está desbloqueado.
Un asterisco avisa de fallo o datos antiguos; se conserva la última lectura
válida en memoria para esas coordenadas y unidades.

### Acceso a la red

Desactivado por defecto, incluidas las coordenadas meteorológicas vacías.
Al configurar suscripciones, se envían peticiones
HTTPS a sus enlaces, incluidos los tokens privados que contengan. Un código
INE válido sin enlace alternativo genera tres peticiones a festivos.io por
actualización: año anterior, actual y siguiente. El código y el año se envían
a ese servicio y revelan la ubicación aproximada. Se consulta al cargar,
guardar ajustes, pulsar actualizar y cada 15 minutos por defecto (mínimo 5).
Se usa detección automática de proxy, sin cookies ni autenticación, con el
agente `desktop-calendar/1.2`. Cada respuesta admite hasta 8 MiB de texto
iCalendar, que solo se analiza para mostrarlo y nunca se ejecuta.
Con el tiempo activado y ambas coordenadas válidas se consulta por HTTPS
`api.open-meteo.com/v1/forecast`. Se envían las coordenadas redondeadas a tres
decimales, unidades y variables solicitadas; el servicio también recibe la IP.
El nombre del lugar y los calendarios no se envían a Open-Meteo.
La consulta es independiente: al cargar, guardar ajustes, cada 10 minutos por
defecto (5–60), al minuto si falla, al pulsar el tiempo o actualizar, al reanudar
el equipo y al cambiar la hora o el día local. Respuestas JSON de hasta 64 KiB,
con la misma política WinHTTP anterior. Datos de Open-Meteo bajo CC BY 4.0.
Vacía los enlaces y el código municipal, y desactiva el tiempo o vacía una de
sus coordenadas para detener todas las consultas posteriores.

## Français

Notes, le sixième onglet après Année, ouvre un bloc-notes multiligne indépendant
des événements. Le texte est conservé dans un fichier UTF-8
`notebook-<SID-utilisateur-Windows>.txt`, dans le dossier du mod renvoyé par
`Wh_GetModStoragePath`, séparément pour chaque compte Windows. Les installations
normales et portables utilisent ce fichier, sans les limites du registre/INI.
Une liste de contrôle d’accès protégée ne donne accès qu’à l’utilisateur actuel ;
si le système de fichiers ne peut pas l’appliquer (p. ex. FAT/exFAT), l’enregistrement
échoue. Ce n’est pas un chiffrement contre les administrateurs ou les sauvegardes.
Un fichier temporaire complet est écrit et vidé avant de remplacer le précédent.
Le texte est conservé par
enregistrement après 500 ms sans saisie, en quittant Notes, à la fermeture
normale du mod et de la session Windows. Enregistrer et Ctrl+S enregistrent
immédiatement. Aucun texte n’est envoyé aux services de calendrier ou de météo.
Les notes survivent au redémarrage du même mod et de Windows ; supprimer les
données locales du mod peut les effacer. Le texte brut est limité à 1 048 576
unités UTF-16. En cas d’échec, le texte reste en mémoire, une erreur est affichée
et une nouvelle tentative est effectuée. Un échec de lecture laisse le fichier
intact et l’éditeur non modifiable ; Enregistrer relance la lecture. L’ancienne
valeur partagée `notebook.v1` des versions locales de test n’est ni importée ni
supprimée automatiquement. L’éditeur utilise un fond opaque et
reçoit le focus ; les vues du calendrier retrouvent leur opacité enregistrée.
Verrou rend le texte non modifiable. Des cercles fins sans remplissage marquent
les jours ; les dates, lignes d’agenda et commandes réagissent au survol.
Le cercle utilise la couleur des jours fériés pour ceux-ci et les dimanches
mis en évidence ; sinon il utilise l’accent du thème, y compris aujourd’hui.
Le titre de la période partage la ligne des boutons Aujourd’hui et Verrou ;
les six onglets restent sur une ligne distincte au-dessus.
Fond des encadrés et Fond de la barre des vues acceptent indépendamment auto
ou #RRGGBB. Fond des week-ends accepte aussi none pour supprimer l’ombrage.
Automatique conserve le thème ; le texte adapte son contraste aux surfaces
personnalisées. Le fond principal, les jours fériés et le premier jour de la
semaine restent inchangés.

La barre des vues, les week-ends et le panneau d’agenda disposent d’opacités
séparées de 0 à 100 %. L’agenda dispose aussi d’une couleur indépendante :
auto suit le thème ou les encadrés ; #RRGGBB la personnalise. Le texte et les
indicateurs restent opaques. L’opacité générale, de 10 à 100 %, atténue tout,
y compris l’éditeur Notes, et se combine avec le mode et l’opacité du panneau
déjà enregistrés. Notes garde une surface de saisie opaque avant cette
atténuation. Thème puis Langue restent en tête, suivis de blocs consécutifs :
panneau/transparence, couleurs/surfaces, en-tête, calendrier/abonnements,
jours fériés et météo. Chaque couleur de surface est suivie de son opacité ;
les clés existantes et leurs valeurs sont conservées.

Calendrier de bureau pour Windows 11 avec abonnements iCalendar en lecture
seule, cinq vues, douze thèmes, météo et jours fériés. Il fonctionne dans son
propre processus Windhawk, indépendamment de l’Explorateur.

Dans les réglages du mod, Langue est la deuxième option, après Thème et avant
les réglages du panneau : Automatique (Windows), English, Español et Français.
Le choix est enregistré. Une langue explicite change les boutons, messages,
jours, mois et formats standard de date/heure, quelle que soit la langue de
Windows. Automatique conserve le comportement régional de Windows, avec
l’anglais comme langue de repli. Le premier jour de la semaine reste indépendant.
Les titres, notes, noms personnels de calendriers et textes littéraux des
formats de date ne sont pas traduits. Le format par défaut suit la langue
choisie ; les autres formats personnalisés restent enregistrés. Le sélecteur
ne change pas la langue globale de Windhawk : les réglages suivent la langue
de l’application hôte, avec métadonnées en anglais, espagnol et français.

Utiliser les vues Compact, Mois, Semaine, Jour et Année. Cliquer sur un événement
de l’agenda Compact, Semaine ou Jour ouvre une fiche avec le titre complet,
les dates/heures de cette occurrence, le calendrier, les notes, le lieu et le
lien fournis par l’abonnement. Les paragraphes sont conservés ; la molette ou
les flèches permettent de tout lire. Fermer revient à l’agenda. Les données
sont du texte en lecture seule : aucun lien ni code importé n’est exécuté.
Les exceptions et annulations sont prises en compte dans les limites de
l’importateur. Les pièces jointes et les données non exportées ne sont pas
récupérées. Une actualisation ferme la fiche pour éviter une occurrence
obsolète. Verrou bloque les clics, la navigation et le déplacement du panneau.

Ajouter les URL HTTPS/webcal dans Calendriers. Google fournit une adresse iCal
secrète ; iCloud fournit un lien public. Toute personne possédant le lien public
peut lire les événements : conserver ces liens privés. Faire glisser l’en-tête
pour déplacer le panneau ; sa position est enregistrée. Couleurs, dimensions,
opacité et tailles date/heure/météo restent indépendantes dans tous les thèmes.
Acrylique simule le verre en GDI sans flou natif. L’opacité du widget entier a
un minimum visible de 10 % ; l’arrière-plan seul conserve 0 à 100 %.

### Réseau et données

Aucune requête avec les valeurs par défaut : URL, code communal et coordonnées
vides. Les calendriers utilisent des GET HTTPS WinHTTP avec détection du proxy,
sans cookies ni authentification. Les URL et leurs éventuels jetons privés
sont envoyés aux services configurés. Actualisation au chargement, après les
réglages, sur demande et toutes les 15 minutes par défaut (minimum 5), avec une
limite de 8 Mio par réponse iCalendar. Un code INE espagnol valide sans URL
alternative envoie à festivos.io le code et les années précédente, actuelle
et suivante, ce qui révèle la zone approximative. Données sous CC BY 4.0.

La météo exige deux coordonnées valides et utilise Open-Meteo par HTTPS.
Latitude/longitude arrondies à trois décimales, unités et variables demandées
sont envoyées ; le service reçoit aussi l’adresse IP. Le nom du lieu et les
calendriers ne sont pas envoyés. Requêtes au chargement, après les réglages et
toutes les 10 minutes par défaut (5–60), nouvel essai après une minute en cas
d’échec ; aussi sur clic, reprise et changement d’heure/date. Réponses JSON
limitées à 64 Kio, données sous CC BY 4.0. Les échecs conservent la dernière
lecture valide en mémoire ; un astérisque indique une lecture ancienne ou un
échec. Pour arrêter les requêtes suivantes, effacer les URL et le code communal,
puis désactiver la météo ou effacer une coordonnée.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- theme: original
  $name: Theme
  $name:fr-FR: "Thème"
  $name:es-ES: Tema
  $description: Original preserves your custom colors. Other themes change the panel style without overwriting your colors, opacity or calendar settings. Save to remember the choice.
  $description:fr-FR: "Original conserve vos couleurs personnalisées. Les autres thèmes changent le style sans écraser couleurs, opacité ou calendriers. Enregistrez pour conserver le choix."
  $description:es-ES: Original conserva tus colores personalizados. Los demás temas cambian el estilo sin sobrescribir los colores, la opacidad ni los calendarios. Guarda para recordar la elección.
  $options:
    - original: Original (customizable, dark by default)
    - original-light: Original light
    - google-light: Google Calendar light
    - google-dark: Google Calendar dark
    - apple-light: Apple Calendar light
    - apple-dark: Apple Calendar dark
    - acrylic: Acrylic (simulated glass)
    - dock: Floating Dock
    - classic-xp: Classic XP
    - rose-pine: Rosé Pine
    - outlook-light: Outlook light
    - outlook-dark: Outlook dark
  $options:fr-FR:
    - original: "Original (personnalisable, sombre par défaut)"
    - original-light: "Original clair"
    - google-light: "Google Calendar clair"
    - google-dark: "Google Calendar sombre"
    - apple-light: "Apple Calendar clair"
    - apple-dark: "Apple Calendar sombre"
    - acrylic: "Acrylique (verre simulé)"
    - dock: "Dock flottant"
    - classic-xp: "XP classique"
    - rose-pine: "Rosé Pine"
    - outlook-light: "Outlook clair"
    - outlook-dark: "Outlook sombre"
  $options:es-ES:
    - original: Original (personalizable, oscuro por defecto)
    - original-light: Original claro
    - google-light: Google Calendar claro
    - google-dark: Google Calendar oscuro
    - apple-light: Apple Calendar claro
    - apple-dark: Apple Calendar oscuro
    - acrylic: Acrylic (cristal simulado)
    - dock: Dock flotante
    - classic-xp: Clásico XP
    - rose-pine: Rosé Pine
    - outlook-light: Outlook claro
    - outlook-dark: Outlook oscuro
- language: auto
  $name: Language
  $name:es-ES: Idioma
  $name:fr-FR: Langue
  $description: Automatic keeps Windows UI and regional settings. English, Spanish or French overrides the calendar texts, day/month names and standard date/time formats. Custom date literals and the first day of the week are preserved. Windhawk settings use the host language.
  $description:es-ES: Automático conserva el idioma y la región de Windows. Inglés, español o francés cambian los textos del calendario, días, meses y formatos de fecha/hora. Se conservan los literales personalizados y el primer día de semana. Los ajustes siguen el idioma de Windhawk.
  $description:fr-FR: Automatique conserve la langue et la région de Windows. Anglais, espagnol ou français changent les textes du calendrier, jours, mois et formats de date/heure. Les textes de date personnalisés et le premier jour de semaine sont conservés. Les réglages suivent la langue de Windhawk.
  $options:
    - auto: Automatic (Windows)
    - en: English
    - es: Español
    - fr: Français
  $options:es-ES:
    - auto: Automático (Windows)
    - en: English
    - es: Español
    - fr: Français
  $options:fr-FR:
    - auto: Automatique (Windows)
    - en: English
    - es: Español
    - fr: Français
- globalOpacity: "100"
  $name: Overall calendar opacity (%)
  $name:es-ES: Opacidad general del calendario (%)
  $name:fr-FR: Opacité générale du calendrier (%)
  $description: "Panel and transparency. Fades the entire calendar, including text, controls and Notes. Independent of background opacities; minimum visible opacity is 10%."
  $description:es-ES: "Panel y transparencia. Atenúa todo el calendario, incluidos textos, controles y Notas. Independiente de los fondos; el mínimo visible es un 10%."
  $description:fr-FR: "Panneau et transparence. Atténue tout le calendrier, textes, commandes et Notes compris. Indépendant des fonds ; minimum visible de 10 %."
  #! $float: true
  #! $format: slider
  #! $min: 10
  #! $max: 100
- opacity: 94
  $name: Panel opacity (%)
  $name:fr-FR: "Opacité du panneau (%)"
  $name:es-ES: Opacidad del panel (%)
  #! $format: slider
  #! $min: 0
  #! $max: 100
  $description: In Entire widget mode, values below 10% display at 10% so the panel remains visible. Background-only mode retains its full 0–100% range.
  $description:fr-FR: "En mode Widget entier, le minimum visible est de 10 %. Le mode Arrière-plan uniquement conserve la plage de 0 à 100 %."
  $description:es-ES: A todo el widget muestra al menos un 10% para que el panel siga visible. Solo al fondo conserva el rango completo de 0–100%.
- opacityMode: background
  $name: Apply transparency
  $name:fr-FR: "Appliquer la transparence"
  $name:es-ES: Aplicar transparencia
  $options:
    - background: Background only
    - total: Entire widget
  $options:fr-FR:
    - background: "Arrière-plan uniquement"
    - total: "Widget entier"
  $options:es-ES:
    - background: Solo al fondo
    - total: A todo el widget
- width: 390
  $name: Panel width (px at 96 DPI)
  $name:fr-FR: "Largeur du panneau (px à 96 PPP)"
  $name:es-ES: Ancho del panel (px a 96 DPI)
- height: 454
  $name: Panel height (px at 96 DPI)
  $name:fr-FR: "Hauteur du panneau (px à 96 PPP)"
  $name:es-ES: Altura del panel (px a 96 DPI)
- background: "#171D29"
  $name: Background color
  $name:fr-FR: "Couleur de l’arrière-plan"
  $name:es-ES: Color de fondo
  $description: Custom background for the Original theme. Saved when using other themes.
  $description:fr-FR: "Arrière-plan personnalisé du thème Original. Conservé avec les autres thèmes."
  $description:es-ES: Fondo personalizado del tema Original. Se conserva al usar otros temas.
- text: "#EEF4FF"
  $name: Text color
  $name:fr-FR: "Couleur du texte"
  $name:es-ES: Color del texto
  $description: Custom text for the Original theme. Saved when using other themes.
  $description:fr-FR: "Texte personnalisé du thème Original. Conservé avec les autres thèmes."
  $description:es-ES: Texto personalizado del tema Original. Se conserva al usar otros temas.
- accent: "#82D9CD"
  $name: Selection color
  $name:fr-FR: "Couleur de sélection"
  $name:es-ES: Color de selección
  $description: Custom accent for Original and Original light (adapted for contrast).
  $description:fr-FR: "Accent personnalisé pour Original et Original clair (contraste adapté)."
  $description:es-ES: Acento personalizado de Original y Original claro (adaptado al contraste).
- boxColor: auto
  $name: Box background color
  $name:es-ES: Fondo de recuadros
  $name:fr-FR: Fond des encadrés
  $description: "auto uses the theme color; #RRGGBB customizes agenda cards, month panels, weather and the notebook. Does not change the main background."
  $description:es-ES: "auto conserva el tema; #RRGGBB personaliza los recuadros de agenda, meses, tiempo y bloc. No cambia el fondo principal."
  $description:fr-FR: "auto conserve le thème ; #RRGGBB personnalise les encadrés de l’agenda, des mois, de la météo et du bloc-notes, sans changer le fond principal."
- calendarOpacity: "100"
  $name: Calendar and day box background opacity (%)
  $name:es-ES: Opacidad del fondo del calendario y casillas (%)
  $name:fr-FR: Opacité du fond du calendrier et des cases (%)
  $description: "0 hides calendar panel, day tile and annual month-card backgrounds; 100 is opaque. Uses Box background color. Date numbers, circles, grid lines and colored event indicators remain visible."
  $description:es-ES: "0 oculta los fondos del panel del calendario, las casillas de días y las tarjetas de meses de la vista anual; 100 es opaco. Usa Fondo de recuadros. Números, aros, líneas e indicadores de eventos siguen visibles."
  $description:fr-FR: "0 masque les fonds du calendrier, des cases et des mois annuels ; 100 est opaque. Utilise Fond des encadrés. Chiffres, cercles, lignes et indicateurs d’événements restent visibles."
  #! $float: true
  #! $format: slider
  #! $min: 0
  #! $max: 100
- tabColor: auto
  $name: View tab bar background
  $name:es-ES: Fondo de barra de vistas
  $name:fr-FR: Fond de la barre des vues
  $description: "auto uses the theme color; #RRGGBB sets the tab strip background independently of the boxes. Text and the active tab adapt their contrast."
  $description:es-ES: "auto conserva el tema; #RRGGBB cambia el fondo de las pestañas de forma independiente de los recuadros. El texto y la pestaña activa adaptan su contraste."
  $description:fr-FR: "auto conserve le thème ; #RRGGBB change le fond des onglets indépendamment des encadrés. Le texte et l’onglet actif adaptent leur contraste."
- tabOpacity: "100"
  $name: View tab bar opacity (%)
  $name:es-ES: Opacidad del fondo de la barra de vistas (%)
  $name:fr-FR: Opacité du fond de la barre des vues (%)
  $description: "0 hides the strip background; 100 is opaque. Tab text and selection marks remain visible."
  $description:es-ES: "0 oculta el fondo de la barra; 100 es opaco. Los textos y las marcas de selección siguen visibles."
  $description:fr-FR: "0 masque le fond ; 100 est opaque. Le texte et les marques de sélection restent visibles."
  #! $float: true
  #! $format: slider
  #! $min: 0
  #! $max: 100
- weekendColor: auto
  $name: Weekend background
  $name:es-ES: Fondo de fines de semana
  $name:fr-FR: Fond des week-ends
  $description: "auto preserves the theme shading; #RRGGBB chooses a color; none removes the shading. Does not change holiday/Sunday text or the first day of the week."
  $description:es-ES: "auto conserva el sombreado del tema; #RRGGBB elige un color; none lo elimina. No cambia el texto de festivos/domingos ni el primer día de semana."
  $description:fr-FR: "auto conserve l’ombrage du thème ; #RRGGBB choisit une couleur ; none supprime l’ombrage. Ne change ni le texte des jours fériés/dimanches ni le premier jour de la semaine."
- weekendOpacity: "100"
  $name: Weekend background opacity (%)
  $name:es-ES: Opacidad del fondo de fines de semana (%)
  $name:fr-FR: Opacité du fond des week-ends (%)
  $description: "0 removes the background shading; 100 is opaque. Date numbers, circles and event indicators remain visible."
  $description:es-ES: "0 elimina el fondo sombreado; 100 es opaco. Se conservan números, aros e indicadores de eventos."
  $description:fr-FR: "0 supprime le fond ombré ; 100 est opaque. Chiffres, cercles et indicateurs d’événements restent visibles."
  #! $float: true
  #! $format: slider
  #! $min: 0
  #! $max: 100
- agendaColor: auto
  $name: Event agenda background color
  $name:es-ES: Color de fondo de la agenda de eventos
  $name:fr-FR: Couleur du fond de l’agenda
  $description: "auto follows Box background color/the theme; #RRGGBB sets the lower event panel independently. Applies to Compact, Week and Day agendas."
  $description:es-ES: "auto sigue el color de recuadros o del tema; #RRGGBB cambia por separado el panel inferior de eventos de Compacta, Semana y Día."
  $description:fr-FR: "auto suit les encadrés ou le thème ; #RRGGBB personnalise séparément le panneau des événements en vues Compact, Semaine et Jour."
- agendaOpacity: "100"
  $name: Event agenda background opacity (%)
  $name:es-ES: Opacidad del fondo de la agenda de eventos (%)
  $name:fr-FR: Opacité du fond de l’agenda (%)
  $description: "0 hides the event panel backgrounds; 100 is opaque. Event titles, times, source markers and buttons remain visible."
  $description:es-ES: "0 oculta los fondos del panel de eventos; 100 es opaco. Títulos, horarios, marcas de calendario y botones permanecen visibles."
  $description:fr-FR: "0 masque les fonds du panneau ; 100 est opaque. Titres, heures, marques de calendrier et boutons restent visibles."
  #! $float: true
  #! $format: slider
  #! $min: 0
  #! $max: 100
- showClock: true
  $name: Show clock in the header
  $name:fr-FR: "Afficher l’heure dans l’en-tête"
  $name:es-ES: Mostrar reloj en la cabecera
  $description: Show local time in the upper-right corner. The date and viewed period remain visible.
  $description:fr-FR: "Afficher l’heure locale en haut à droite. La date et la période consultée restent visibles."
  $description:es-ES: Muestra la hora local en la esquina superior derecha. La fecha y el periodo consultado siguen visibles.
- clockSize: 28
  $name: Clock size (px at 96 DPI)
  $name:fr-FR: "Taille de l’heure (px à 96 PPP)"
  $name:es-ES: Tamaño de la hora (px a 96 DPI)
  $description: 12–48. Automatically fits the available width without overlapping the weather.
  $description:fr-FR: "12–48. S’adapte à la largeur disponible sans chevaucher la météo."
  $description:es-ES: 12–48. Se adapta al espacio disponible sin solaparse con el tiempo.
- clockColor: auto
  $name: Clock color
  $name:fr-FR: "Couleur de l’heure"
  $name:es-ES: Color de la hora
  $description: auto follows the theme accent, or enter #RRGGBB. Contrast adapts to the theme without changing the saved color.
  $description:fr-FR: "auto suit l’accent du thème ; sinon, saisir #RRGGBB. Le contraste s’adapte au thème sans changer la couleur enregistrée."
  $description:es-ES: auto sigue el acento del tema; también admite #RRGGBB. El contraste se adapta al tema sin cambiar el color guardado.
- dateSize: 16
  $name: Date size (px at 96 DPI)
  $name:fr-FR: "Taille de la date (px à 96 PPP)"
  $name:es-ES: Tamaño de la fecha (px a 96 DPI)
  $description: 10–28. Today's weekday, day, month and year. Independent of the clock.
  $description:fr-FR: "10–28. Jour de la semaine, jour, mois et année. Indépendant de l’heure."
  $description:es-ES: 10–28. Día de la semana, día, mes y año de hoy. Independiente de la hora.
- dateColor: auto
  $name: Date color
  $name:fr-FR: "Couleur de la date"
  $name:es-ES: Color de la fecha
  $description: auto follows the theme text, or enter #RRGGBB. Independent of the clock and weather colors, with contrast adapted to the theme.
  $description:fr-FR: "auto suit le texte du thème ; sinon, saisir #RRGGBB. Indépendant des couleurs de l’heure et de la météo, avec contraste adapté."
  $description:es-ES: auto sigue el texto del tema; también admite #RRGGBB. Independiente de la hora y del tiempo, con contraste adaptado al tema.
- dateFormat: "dddd, d MMMM yyyy"
  $name: Date format
  $name:fr-FR: "Format de la date"
  $name:es-ES: Formato de la fecha
  $description: "Windows date format. d = day, ddd/dddd = weekday, M/MM = month number, MMM/MMMM = month name, yy/yyyy = year. Quote literal text with single quotes. Example: dddd, d 'of' MMMM yyyy."
  $description:fr-FR: "Format Windows : d = jour, ddd/dddd = jour de semaine, M/MM = numéro du mois, MMM/MMMM = nom du mois, yy/yyyy = année. Texte littéral entre apostrophes. Exemple : dddd d MMMM yyyy. Le format par défaut suit la langue choisie."
  $description:es-ES: "Formato de fecha de Windows. d = día, ddd/dddd = día de la semana, M/MM = mes numérico, MMM/MMMM = nombre del mes, yy/yyyy = año. Texto literal entre comillas simples. Ejemplo: dddd, d 'de' MMMM 'de' yyyy."
- initialView: compact
  $name: Initial view
  $name:fr-FR: "Vue initiale"
  $name:es-ES: Vista inicial
  $options:
    - compact: Compact month
    - month: Month with events
    - week: Week
    - day: Day
    - year: Year
    - notes: Local notebook
  $options:fr-FR:
    - compact: "Mois compact"
    - month: "Mois avec événements"
    - week: "Semaine"
    - day: "Jour"
    - year: "Année"
    - notes: "Bloc-notes local"
  $options:es-ES:
    - compact: Mensual compacta
    - month: Mensual con eventos
    - week: Semanal
    - day: Diaria
    - year: Anual
    - notes: Bloc de notas local
- weekStart: locale
  $name: First day of the week
  $name:fr-FR: "Premier jour de la semaine"
  $name:es-ES: Primer día de la semana
  $description: Follow Windows regional settings or choose a day. Applies to every calendar view; subscription recurrence rules keep their own WKST.
  $description:fr-FR: "Suivre la région de Windows ou choisir un jour. S’applique à toutes les vues ; les récurrences des abonnements conservent leur propre WKST."
  $description:es-ES: Sigue la región de Windows o elige un día. Se aplica a todas las vistas; las reglas de las suscripciones conservan su propio WKST.
  $options:
    - locale: Windows regional setting
    - monday: Monday
    - tuesday: Tuesday
    - wednesday: Wednesday
    - thursday: Thursday
    - friday: Friday
    - saturday: Saturday
    - sunday: Sunday
  $options:fr-FR:
    - locale: "Région de Windows"
    - monday: "Lundi"
    - tuesday: "Mardi"
    - wednesday: "Mercredi"
    - thursday: "Jeudi"
    - friday: "Vendredi"
    - saturday: "Samedi"
    - sunday: "Dimanche"
  $options:es-ES:
    - locale: Configuración regional de Windows
    - monday: Lunes
    - tuesday: Martes
    - wednesday: Miércoles
    - thursday: Jueves
    - friday: Viernes
    - saturday: Sábado
    - sunday: Domingo
- refresh: 15
  $name: Refresh interval (minutes)
  $name:fr-FR: "Intervalle d’actualisation (minutes)"
  $name:es-ES: Intervalo de actualización (minutos)
  $description: Refresh every 15 minutes by default, with a minimum of 5 minutes. Empty subscription fields disable network access.
  $description:fr-FR: "Actualisation toutes les 15 minutes par défaut, au minimum 5 minutes. Les abonnements vides désactivent l’accès au réseau."
  $description:es-ES: Actualiza cada 15 minutos por defecto, con un mínimo de 5 minutos. Los campos de suscripción vacíos desactivan el acceso a la red.
- sources:
    - - name: ""
        $name: Name
        $name:fr-FR: "Nom"
        $name:es-ES: Nombre
      - url: ""
        $name: HTTPS or webcal URL
        $name:fr-FR: "URL HTTPS ou webcal"
        $name:es-ES: Enlace HTTPS o webcal
      - color: "#82D9CD"
        $name: Event color
        $name:fr-FR: "Couleur des événements"
        $name:es-ES: Color de eventos
  $name: Calendars
  $name:fr-FR: "Calendriers"
  $name:es-ES: Calendarios
  $description: Up to 16 read-only iCalendar subscriptions. Leave URLs empty to disable calendar downloads.
  $description:fr-FR: "Jusqu’à 16 abonnements iCalendar en lecture seule. Laisser les URL vides pour désactiver les téléchargements de calendriers."
  $description:es-ES: Hasta 16 suscripciones iCalendar de solo lectura. Deja los enlaces vacíos para desactivar sus descargas.
- holidays:
    - municipality: ""
      $name: Holiday municipality (INE code, not postal code)
      $name:fr-FR: "Commune des jours fériés (code INE, pas postal)"
      $name:es-ES: Municipio de los festivos (código INE, no postal)
      $description: Five-digit INE code. Madrid is 28079. Sends this code and the previous, current and next year to festivos.io each refresh to get published national, regional and local holidays. Leave empty to disable.
      $description:fr-FR: "Code INE espagnol à cinq chiffres, par exemple 28079 pour Madrid. À chaque actualisation, ce code et les années précédente, actuelle et suivante sont envoyés à festivos.io pour obtenir les jours fériés publiés. Laisser vide pour désactiver."
      $description:es-ES: Cinco dígitos del INE. Madrid es 28079. Envía este código y el año anterior, actual y siguiente a festivos.io en cada actualización para obtener los festivos nacionales, autonómicos y locales publicados. Vacío para desactivar.
    - url: ""
      $name: Alternative holiday URL
      $name:fr-FR: "URL alternative des jours fériés"
      $name:es-ES: Enlace alternativo de festivos
      $description: An HTTPS or webcal URL replaces the municipal source.
      $description:fr-FR: "Une URL HTTPS ou webcal remplace la source municipale."
      $description:es-ES: Una URL HTTPS o webcal sustituye la fuente municipal.
    - color: "#FF7575"
      $name: Holiday and Sunday color
      $name:fr-FR: "Couleur des jours fériés et dimanches"
      $name:es-ES: Color de festivos y domingos
    - markSundays: true
      $name: Highlight Sundays
      $name:fr-FR: "Mettre les dimanches en évidence"
      $name:es-ES: Resaltar los domingos
  $name: Holidays
  $name:fr-FR: "Jours fériés"
  $name:es-ES: Festivos
- weather:
    - enabled: true
      $name: Show today's weather
      $name:fr-FR: "Afficher la météo du jour"
      $name:es-ES: Mostrar el tiempo de hoy
      $description: No requests until both coordinates are valid. Hover for details; click to refresh.
      $description:fr-FR: "Aucune requête avant de définir deux coordonnées valides. Survoler pour les détails ; cliquer pour actualiser."
      $description:es-ES: Sin consultas hasta configurar ambas coordenadas válidas. Pasa el ratón para ver detalles; pulsa para actualizar.
    - latitude: ""
      $name: Latitude
      $name:fr-FR: "Latitude"
      $name:es-ES: Latitud
      $description: Decimal degrees with a dot, −90 to 90. Sent to Open-Meteo rounded to three decimals.
      $description:fr-FR: "Degrés décimaux avec un point, de −90 à 90. Envoyée à Open-Meteo avec trois décimales."
      $description:es-ES: Grados decimales con punto, de −90 a 90. Se envía a Open-Meteo redondeada a tres decimales.
    - longitude: ""
      $name: Longitude
      $name:fr-FR: "Longitude"
      $name:es-ES: Longitud
      $description: Decimal degrees with a dot, −180 to 180. Clear either coordinate to stop weather requests.
      $description:fr-FR: "Degrés décimaux avec un point, de −180 à 180. Effacer une coordonnée pour arrêter les requêtes météo."
      $description:es-ES: Grados decimales con punto, de −180 a 180. Vacía cualquiera de las coordenadas para detener las consultas.
    - placeName: ""
      $name: Place name
      $name:fr-FR: "Nom du lieu"
      $name:es-ES: Nombre del lugar
      $description: Optional label, kept locally and never sent to the weather service.
      $description:fr-FR: "Libellé facultatif, conservé localement et jamais envoyé au service météo."
      $description:es-ES: Etiqueta opcional, guardada localmente y nunca enviada al servicio meteorológico.
    - units: metric
      $name: Units
      $name:fr-FR: "Unités"
      $name:es-ES: Unidades
      $options:
        - metric: Celsius and km/h
        - imperial: Fahrenheit and mph
      $options:fr-FR:
        - metric: "Celsius et km/h"
        - imperial: "Fahrenheit et mph"
      $options:es-ES:
        - metric: Celsius y km/h
        - imperial: Fahrenheit y mph
    - updateMinutes: 10
      $name: Update interval (minutes)
      $name:fr-FR: "Intervalle d’actualisation (minutes)"
      $name:es-ES: Intervalo de actualización (minutos)
      $description: 5–60. Independent of calendar refresh. Failed requests retry after one minute.
      $description:fr-FR: "5–60. Indépendant de l’actualisation des calendriers. Nouvelle tentative après une minute en cas d’échec."
      $description:es-ES: 5–60. Independiente de los calendarios. Los fallos se reintentan al minuto.
    - fontSize: 14
      $name: Weather size (px at 96 DPI)
      $name:fr-FR: "Taille de la météo (px à 96 PPP)"
      $name:es-ES: Tamaño del tiempo (px a 96 DPI)
      $description: 10–28. Text and icon scale together; the header reserves space automatically.
      $description:fr-FR: "10–28. Texte et icône changent ensemble ; l’en-tête réserve automatiquement l’espace."
      $description:es-ES: 10–28. Texto e icono se escalan juntos; la cabecera reserva el espacio automáticamente.
    - fontFamily: Segoe UI
      $name: Weather font
      $name:fr-FR: "Police de la météo"
      $name:es-ES: Fuente del tiempo
    - color: auto
      $name: Weather color
      $name:fr-FR: "Couleur de la météo"
      $name:es-ES: Color del tiempo
      $description: auto follows the calendar theme, or enter #RRGGBB. Contrast is adapted to each theme without changing the saved color.
      $description:fr-FR: "auto suit le thème du calendrier ; sinon, saisir #RRGGBB. Le contraste s’adapte sans changer la couleur enregistrée."
      $description:es-ES: auto sigue el tema del calendario; también admite #RRGGBB. Se adapta el contraste de cada tema sin cambiar el color guardado.
  $name: Weather
  $name:fr-FR: "Météo"
  $name:es-ES: Tiempo meteorológico
*/
// ==/WindhawkModSettings==

#define NOMINMAX
#include <windows.h>
#include <windowsx.h>
#include <winhttp.h>
#include <shellapi.h>
#include <sddl.h>
#include <aclapi.h>
#include <commctrl.h>
#include <algorithm>
#include <atomic>
#include <array>
#include <chrono>
#include <climits>
#include <cmath>
#include <cstdio>
#include <cwchar>
#include <charconv>
#include <cctype>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <tuple>
#include <vector>

namespace {
using namespace std::chrono;
using namespace std::chrono_literals;

struct Source {
    std::wstring name, url;
    COLORREF color;
    bool holiday = false;
};
enum class Mode { Compact, Month, Week, Day, Year, Notes };
enum class Language { Automatic, English, Spanish, French };
thread_local Language displayLanguage = Language::Automatic;
struct LanguageScope {
    Language previous = displayLanguage;
    explicit LanguageScope(Language language) { displayLanguage = language; }
    ~LanguageScope() { displayLanguage = previous; }
};
Language ParseLanguage(std::wstring_view value) {
    if (value == L"en") return Language::English;
    if (value == L"es") return Language::Spanish;
    if (value == L"fr") return Language::French;
    return Language::Automatic;
}
Language ActiveLanguage() {
    if (displayLanguage != Language::Automatic) return displayLanguage;
    const auto language = PRIMARYLANGID(GetUserDefaultUILanguage());
    return language == LANG_SPANISH ? Language::Spanish : language == LANG_FRENCH ? Language::French : Language::English;
}
PCWSTR CalendarLocale(Language language = displayLanguage) {
    if (language == Language::English) return L"en-US";
    if (language == Language::Spanish) return L"es-ES";
    if (language == Language::French) return L"fr-FR";
    return LOCALE_NAME_USER_DEFAULT;
}
enum class Theme { Original, OriginalLight, GoogleLight, GoogleDark, AppleLight, AppleDark,
    Acrylic, Dock, ClassicXP, RosePine, OutlookLight, OutlookDark, Count };
constexpr PCWSTR ThemeKeys[] = {L"original", L"original-light", L"google-light", L"google-dark",
    L"apple-light", L"apple-dark", L"acrylic", L"dock", L"classic-xp", L"rose-pine", L"outlook-light", L"outlook-dark"};
static_assert(std::size(ThemeKeys) == size_t(Theme::Count));
enum class VisualFamily { Original, Google, Apple, Acrylic, Dock, ClassicXP, RosePine, Outlook };
VisualFamily FamilyOf(Theme theme) {
    if (theme == Theme::GoogleLight || theme == Theme::GoogleDark) return VisualFamily::Google;
    if (theme == Theme::AppleLight || theme == Theme::AppleDark) return VisualFamily::Apple;
    if (theme == Theme::Acrylic) return VisualFamily::Acrylic;
    if (theme == Theme::Dock) return VisualFamily::Dock;
    if (theme == Theme::ClassicXP) return VisualFamily::ClassicXP;
    if (theme == Theme::RosePine) return VisualFamily::RosePine;
    if (theme == Theme::OutlookLight || theme == Theme::OutlookDark) return VisualFamily::Outlook;
    return VisualFamily::Original;
}
struct WeatherSettings {
    bool enabled = true, imperial = false;
    std::wstring latitude, longitude, place, font = L"Segoe UI", color = L"auto";
    int interval = 10, size = 14;
};
struct Settings {
    int opacity, width, height, refresh;
    Mode initialView;
    COLORREF background, text, accent;
    std::vector<Source> sources;
    std::wstring municipality, holidayUrl;
    COLORREF holidayColor;
    bool transparentBackground;
    bool markSundays;
    bool showClock;
    Theme theme = Theme::Original;
    int clockSize = 28, dateSize = 16;
    std::wstring dateFormat = L"dddd, d MMMM yyyy";
    std::wstring clockColor = L"auto", dateColor = L"auto";
    WeatherSettings weather;
    int weekStart = -1; // -1 follows Windows; 0 = Monday ... 6 = Sunday.
    Language language = Language::Automatic;
    std::wstring boxColor = L"auto", tabColor = L"auto", weekendColor = L"auto";
    std::wstring agendaColor = L"auto";
    int globalOpacity = 100, tabOpacity = 100, weekendOpacity = 100, agendaOpacity = 100;
    int calendarOpacity = 100;
};
struct WeatherReading {
    std::wstring key;
    double temperature = 0, feels = 0, humidity = 0, wind = 0, high = 0, low = 0;
    int code = 0;
    bool valid = false, failed = false, day = true, details = false, daily = false;
    system_clock::time_point fetched{};
};
using EventText = std::shared_ptr<const std::wstring>;
EventText ShareEventText(std::wstring value = {}) {
    static const auto empty = std::make_shared<const std::wstring>();
    return value.empty() ? empty : std::make_shared<const std::wstring>(std::move(value));
}
struct EventDetails {
    EventText description = ShareEventText(), location = ShareEventText();
    EventText url = ShareEventText(), title = ShareEventText();
};
struct Event {
    sys_days start, end;
    int minute;
    std::wstring title;
    std::shared_ptr<const EventDetails> details;
    sys_seconds endTime{}; // Local occurrence end, before rounding to calendar days.
    int second = 0;
};
enum ImportIssue : unsigned {
    UnsupportedRule = 1,
    UnsupportedDate = 2,
    UnsupportedException = 4,
    UnsupportedDuration = 8,
};

struct Feed {
    std::wstring url;
    std::vector<Event> events;
    unsigned issues = 0;
};

constexpr UINT SettingsMessage = WM_APP + 1;
constexpr UINT RefreshMessage = WM_APP + 2;
constexpr UINT WeatherMessage = WM_APP + 3;
constexpr UINT_PTR ClockTimerId = 1;
constexpr UINT_PTR RefreshAnimationTimerId = 2;
constexpr UINT_PTR NotesSaveTimerId = 3;
constexpr int NotesFooterHeight = 40;
constexpr int NotesCharacterLimit = 1024 * 1024;
constexpr UINT RefreshAnimationInterval = 80;
constexpr unsigned RefreshAnimationFrames = 24;
constexpr size_t MaxEvents = 25000;
constexpr wchar_t WindowClass[] = L"Windhawk.DesktopCalendar";
HANDLE stopEvent, wakeEvent, readyEvent, uiThread, fetchThread, weatherThread, weatherWakeEvent;
std::atomic<HWND> widget;
std::atomic<bool> refreshing;
std::mutex dataMutex;
Settings pending;
std::vector<Feed> feeds;
WeatherReading weatherReading;

bool StopRequested() {
    return stopEvent && WaitForSingleObject(stopEvent, 0) != WAIT_TIMEOUT;
}

PCWSTR UiText(PCWSTR english, PCWSTR spanish, PCWSTR french = nullptr) {
    const auto language = ActiveLanguage();
    if (language == Language::Spanish) return spanish;
    if (language == Language::French && french) return french;
    return english;
}

std::wstring EventCaption(const Event& event) {
    // Imported text remains unchanged; only the generated missing-title label
    // is translated again when the user changes language without reimporting.
    return event.details && event.details->title->empty()
        ? UiText(L"Untitled", L"Sin título", L"Sans titre") : event.title;
}

template<typename... Args>
std::wstring Setting(PCWSTR key, Args... args) {
    PCWSTR raw = Wh_GetStringSetting(key, args...);
    std::wstring result = raw;
    Wh_FreeStringSetting(raw);
    return result;
}

std::wstring Trim(std::wstring value) {
    auto first = value.find_first_not_of(L" \r\n\t");
    if (first == value.npos) return {};
    return value.substr(first, value.find_last_not_of(L" \r\n\t") - first + 1);
}

bool ValidMunicipality(std::wstring_view code) {
    return code.size() == 5 && code.find_first_not_of(L"0123456789") == code.npos;
}

std::wstring Coordinate(std::wstring value, double bound) {
    value = Trim(std::move(value));
    if (value.empty() || value.find_first_not_of(L"0123456789.+-") != value.npos) return {};
    std::string ascii(value.begin(), value.end());
    if (ascii.front() == '+') ascii.erase(0, 1);
    double number = 0;
    const auto parsed = std::from_chars(ascii.data(), ascii.data() + ascii.size(), number);
    if (parsed.ec != std::errc{} || parsed.ptr != ascii.data() + ascii.size() ||
        !std::isfinite(number) || std::abs(number) > bound) return {};
    if (std::abs(number) < 0.0005) number = 0;
    char normalized[32]{};
    const auto result = std::to_chars(normalized, normalized + sizeof(normalized), number,
                                      std::chars_format::fixed, 3);
    return result.ec == std::errc{} ? std::wstring(normalized, result.ptr) : std::wstring{};
}

bool WeatherConfigured(const WeatherSettings& config) {
    return config.enabled && !config.latitude.empty() && !config.longitude.empty();
}

std::wstring WeatherKey(const WeatherSettings& config) {
    return WeatherConfigured(config) ? config.latitude + L"," + config.longitude +
        (config.imperial ? L",imperial" : L",metric") : L"";
}

std::vector<Source> SourcesForYear(const Settings& config, int currentYear) {
    const LanguageScope language(config.language);
    auto sources = config.sources;
    if (!config.holidayUrl.empty()) {
        sources.push_back({UiText(L"Holiday", L"Festivo", L"Jour férié"), config.holidayUrl, config.holidayColor, true});
    } else if (ValidMunicipality(config.municipality)) {
        for (int offset : {0, 1, -1}) {
            const int year = currentYear + offset;
            auto url = L"https://festivos.io/v1/" + std::to_wstring(year) +
                L"/municipio/" + config.municipality + L".ics";
            sources.push_back({UiText(L"Holiday", L"Festivo", L"Jour férié"), std::move(url), config.holidayColor, true});
        }
    }
    return sources;
}

COLORREF Color(std::wstring value, COLORREF fallback) {
    if (value.starts_with(L"#")) value.erase(0, 1);
    if (value.size() != 6 || value.find_first_not_of(L"0123456789abcdefABCDEF") != value.npos)
        return fallback;
    auto rgb = std::wcstoul(value.c_str(), nullptr, 16);
    return RGB(rgb >> 16, rgb >> 8, rgb);
}

Theme ParseTheme(std::wstring_view value) {
    for (size_t index = 0; index < std::size(ThemeKeys); ++index)
        if (value == ThemeKeys[index]) return Theme(index);
    // Missing settings in an older installation keep the original appearance.
    return Theme::Original;
}

COLORREF MixColor(COLORREF base, COLORREF color, int percent) {
    auto channel = [percent](int a, int b) { return (a * (100 - percent) + b * percent) / 100; };
    return RGB(channel(GetRValue(base), GetRValue(color)),
               channel(GetGValue(base), GetGValue(color)),
               channel(GetBValue(base), GetBValue(color)));
}

double Luminance(COLORREF color) {
    auto channel = [](int value) {
        const double srgb = value / 255.0;
        return srgb <= 0.04045 ? srgb / 12.92 : std::pow((srgb + 0.055) / 1.055, 2.4);
    };
    return 0.2126 * channel(GetRValue(color)) + 0.7152 * channel(GetGValue(color)) +
           0.0722 * channel(GetBValue(color));
}

double ContrastRatio(COLORREF first, COLORREF second) {
    const auto a = Luminance(first), b = Luminance(second);
    return (std::max(a, b) + 0.05) / (std::min(a, b) + 0.05);
}

COLORREF ContrastText(COLORREF background) {
    return ContrastRatio(RGB(0, 0, 0), background) >= ContrastRatio(RGB(255, 255, 255), background)
        ? RGB(0, 0, 0) : RGB(255, 255, 255);
}

COLORREF ReadableColor(COLORREF color, COLORREF background, double minimum = 4.5) {
    if (ContrastRatio(color, background) >= minimum) return color;
    const auto target = ContrastText(background);
    for (int percent = 5; percent <= 100; percent += 5) {
        const auto candidate = MixColor(color, target, percent);
        if (ContrastRatio(candidate, background) >= minimum) return candidate;
    }
    return target;
}

COLORREF HeaderColor(const std::wstring& value, COLORREF themeColor, COLORREF background) {
    return ReadableColor(Color(value, themeColor), background);
}

struct ThemePalette {
    COLORREF background, text, accent, holiday, muted, divider, chrome, activeTab;
    bool google = false, apple = false;
    COLORREF tabs = 0, weekend = 0, backdrop = 0, agenda = 0;
    bool shadeWeekends = false;
};

ThemePalette PaletteFor(const Settings& config) {
    // Resolve appearance at paint time; never replace the user's saved colors.
    ThemePalette palette{config.background, config.text, config.accent, config.holidayColor};
    switch (config.theme) {
        case Theme::OriginalLight:
            palette.background = RGB(241, 245, 252);
            palette.text = RGB(30, 41, 59);
            palette.accent = ReadableColor(config.accent, palette.background);
            break;
        case Theme::GoogleLight:
            palette = {RGB(255, 255, 255), RGB(60, 64, 67), RGB(26, 115, 232), config.holidayColor,
                RGB(95, 99, 104), RGB(218, 220, 224), RGB(248, 250, 253), RGB(211, 227, 253), true};
            break;
        case Theme::GoogleDark:
            palette = {RGB(31, 31, 31), RGB(227, 227, 227), RGB(168, 199, 250), config.holidayColor,
                RGB(180, 184, 189), RGB(68, 71, 70), RGB(41, 42, 45), RGB(8, 66, 160), true};
            break;
        case Theme::AppleLight:
            palette = {RGB(255, 255, 255), RGB(29, 29, 31), RGB(215, 0, 21), config.holidayColor,
                RGB(98, 98, 104), RGB(209, 209, 214), RGB(242, 242, 247), RGB(255, 255, 255), false, true};
            break;
        case Theme::AppleDark:
            palette = {RGB(28, 28, 30), RGB(245, 245, 247), RGB(255, 105, 97), config.holidayColor,
                RGB(174, 174, 178), RGB(72, 72, 74), RGB(44, 44, 46), RGB(99, 99, 102), false, true};
            break;
        case Theme::Acrylic:
            palette = {RGB(33,43,60), RGB(243,247,255), RGB(162,211,255), config.holidayColor,
                RGB(183,198,219), RGB(82,102,128), RGB(46,60,80), RGB(66,86,111)}; break;
        case Theme::Dock:
            palette = {RGB(19,24,32), RGB(240,245,251), RGB(98,222,193), config.holidayColor,
                RGB(172,187,203), RGB(60,73,88), RGB(36,45,57), RGB(47,65,75)}; break;
        case Theme::ClassicXP:
            palette = {RGB(236,233,216), RGB(24,29,39), RGB(26,73,156), config.holidayColor,
                RGB(80,82,71), RGB(172,168,153), RGB(255,255,255), RGB(215,228,250)}; break;
        case Theme::RosePine:
            palette = {RGB(25,23,36), RGB(224,222,244), RGB(235,188,186), config.holidayColor,
                RGB(166,161,188), RGB(64,61,82), RGB(38,35,58), RGB(64,61,82)}; break;
        case Theme::OutlookLight:
            palette = {RGB(255,255,255), RGB(36,36,36), RGB(15,84,170), config.holidayColor,
                RGB(97,97,97), RGB(214,221,231), RGB(243,246,251), RGB(221,235,252)}; break;
        case Theme::OutlookDark:
            palette = {RGB(31,31,31), RGB(242,242,242), RGB(125,185,255), config.holidayColor,
                RGB(185,190,199), RGB(69,75,84), RGB(41,45,52), RGB(46,66,92)}; break;
        default:
            break;
    }
    if (FamilyOf(config.theme) == VisualFamily::Original) {
        palette.muted = MixColor(palette.background, palette.text, 60);
        palette.divider = MixColor(palette.background, palette.text, 22);
        palette.chrome = palette.activeTab = palette.background;
    }
    if (config.theme != Theme::Original) {
        palette.accent = ReadableColor(palette.accent, palette.background);
        palette.holiday = ReadableColor(config.holidayColor, palette.background);
        palette.muted = ReadableColor(palette.muted, palette.background);
    }
    // Independent overrides; keep auto values and stored theme colors intact.
    palette.backdrop = palette.chrome;
    palette.tabs = Color(config.tabColor,palette.chrome);
    const auto customTabs = Color(config.tabColor,CLR_INVALID);
    if(customTabs != CLR_INVALID) palette.activeTab = MixColor(palette.tabs,ContrastText(palette.tabs),18);
    palette.chrome = Color(config.boxColor,palette.chrome);
    palette.agenda = Color(config.agendaColor,palette.chrome);
    palette.weekend = Color(config.weekendColor,MixColor(palette.background,palette.text,3));
    palette.shadeWeekends = config.weekendColor != L"none" &&
        (Color(config.weekendColor,CLR_INVALID) != CLR_INVALID || palette.apple || FamilyOf(config.theme)==VisualFamily::Outlook);
    return palette;
}

int ParseWeekStart(std::wstring_view value) {
    constexpr PCWSTR names[] = {L"monday", L"tuesday", L"wednesday", L"thursday", L"friday", L"saturday", L"sunday"};
    for (int index = 0; index < 7; ++index) if (value == names[index]) return index;
    return -1;
}

int FirstWeekday(const Settings& config, PCWSTR locale = LOCALE_NAME_USER_DEFAULT) {
    if (config.weekStart >= 0 && config.weekStart < 7) return config.weekStart;
    DWORD value = 0;
    if (GetLocaleInfoEx(locale, LOCALE_IFIRSTDAYOFWEEK | LOCALE_RETURN_NUMBER,
                        reinterpret_cast<PWSTR>(&value), sizeof(value) / sizeof(wchar_t)) && value < 7)
        return int(value);
    return 0;
}

BYTE EffectiveOpacity(const Settings& config) {
    const int percent = std::clamp(config.opacity, config.transparentBackground ? 0 : 10, 100);
    return BYTE((percent * 255 + 50) / 100);
}

BYTE GlobalOpacity(const Settings& config) {
    return BYTE((std::clamp(config.globalOpacity,10,100)*255+50)/100);
}

void LoadSettings() {
    const auto initial = Setting(L"initialView");
    Mode mode = Mode::Compact;
    if (initial == L"month") mode = Mode::Month;
    if (initial == L"week") mode = Mode::Week;
    if (initial == L"day") mode = Mode::Day;
    if (initial == L"year") mode = Mode::Year;
    if (initial == L"notes") mode = Mode::Notes;
    int height = Wh_GetIntSetting(L"height");
    Settings next{
        std::clamp(Wh_GetIntSetting(L"opacity"), 0, 100),
        std::clamp(Wh_GetIntSetting(L"width"), 300, 1200),
        std::clamp(height > 0 ? height : 454, 390, 1100),
        std::clamp(Wh_GetIntSetting(L"refresh"), 5, 1440),
        mode,
        Color(Setting(L"background"), RGB(23, 29, 41)),
        Color(Setting(L"text"), RGB(238, 244, 255)),
        Color(Setting(L"accent"), RGB(130, 217, 205)),
        {},
        Trim(Setting(L"holidays.municipality")),
        Trim(Setting(L"holidays.url")),
        Color(Setting(L"holidays.color"), RGB(255, 117, 117)),
        Setting(L"opacityMode") != L"total",
        Wh_GetIntSetting(L"holidays.markSundays") != 0,
        Wh_GetIntSetting(L"showClock") != 0,
        ParseTheme(Setting(L"theme")),
    };
    next.language = ParseLanguage(Setting(L"language"));
    const auto percent = [](PCWSTR key,int minimum=0) {
        const auto text=Trim(Setting(key));
        if(text.empty()) return 100;
        wchar_t* end=nullptr;
        const double value=std::wcstod(text.c_str(),&end);
        return end!=text.c_str() && !*end && std::isfinite(value) ?
            int(std::round(std::clamp(value,double(minimum),100.0))) : 100;
    };
    next.globalOpacity=percent(L"globalOpacity",10);
    next.tabOpacity=percent(L"tabOpacity");
    next.weekendOpacity=percent(L"weekendOpacity");
    next.agendaOpacity=percent(L"agendaOpacity");
    next.calendarOpacity=percent(L"calendarOpacity");
    next.agendaColor=Trim(Setting(L"agendaColor"));
    if(next.agendaColor.empty()) next.agendaColor=L"auto";
    for (auto [key,value] : {std::pair{L"boxColor",&next.boxColor}, {L"tabColor",&next.tabColor}, {L"weekendColor",&next.weekendColor}}) {
        *value = Trim(Setting(key)); if(value->empty()) *value = L"auto";
    }
    const LanguageScope language(next.language);
    const auto size = [](PCWSTR key, int fallback, int minimum, int maximum) {
        const int value = Wh_GetIntSetting(key);
        return std::clamp(value ? value : fallback, minimum, maximum);
    };
    next.weekStart = ParseWeekStart(Setting(L"weekStart"));
    next.clockSize = size(L"clockSize", 28, 12, 48);
    next.dateSize = size(L"dateSize", 16, 10, 28);
    next.clockColor = Trim(Setting(L"clockColor"));
    next.dateColor = Trim(Setting(L"dateColor"));
    if (next.clockColor.empty()) next.clockColor = L"auto";
    if (next.dateColor.empty()) next.dateColor = L"auto";
    auto dateFormat = Trim(Setting(L"dateFormat"));
    if (!dateFormat.empty() && dateFormat.size() <= 128) next.dateFormat = std::move(dateFormat);
    auto& weather = next.weather;
    weather.enabled = Wh_GetIntSetting(L"weather.enabled") != 0;
    weather.latitude = Coordinate(Setting(L"weather.latitude"), 90);
    weather.longitude = Coordinate(Setting(L"weather.longitude"), 180);
    weather.place = Trim(Setting(L"weather.placeName")).substr(0, 80);
    weather.imperial = Setting(L"weather.units") == L"imperial";
    weather.interval = size(L"weather.updateMinutes", 10, 5, 60);
    weather.size = size(L"weather.fontSize", 14, 10, 28);
    auto font = Trim(Setting(L"weather.fontFamily"));
    if (!font.empty()) weather.font = font.substr(0, LF_FACESIZE - 1);
    weather.color = Trim(Setting(L"weather.color"));
    for (int index = 0; index < 16; ++index) {
        auto url = Trim(Setting(L"sources[%d].url", index));
        if (url.empty()) continue;
        auto name = Setting(L"sources[%d].name", index);
        if (name.empty()) name = UiText(L"Calendar ", L"Calendario ", L"Calendrier ") + std::to_wstring(index + 1);
        next.sources.push_back({std::move(name), std::move(url),
            Color(Setting(L"sources[%d].color", index), next.accent)});
    }
    std::lock_guard lock(dataMutex);
    pending = std::move(next);
}

struct InternetHandle {
    HINTERNET value;
    ~InternetHandle() { if (value) WinHttpCloseHandle(value); }
};

bool Download(std::wstring url, std::string& body, size_t limit = 8 * 1024 * 1024) {
    if (url.starts_with(L"webcal://")) url.replace(0, 9, L"https://");
    if (!url.starts_with(L"https://") || url.size() > 8192) return false;
    url.resize(url.find(L'#') == url.npos ? url.size() : url.find(L'#'));
    URL_COMPONENTS parts{};
    parts.dwStructSize = sizeof(parts);
    parts.dwHostNameLength = parts.dwUrlPathLength = parts.dwExtraInfoLength =
        parts.dwUserNameLength = parts.dwPasswordLength = DWORD(-1);
    if (!WinHttpCrackUrl(url.c_str(), 0, 0, &parts) ||
        parts.dwUserNameLength || parts.dwPasswordLength || !parts.dwHostNameLength)
        return false;

    InternetHandle session{WinHttpOpen(WH_MOD_ID L"/" WH_MOD_VERSION,
        WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, nullptr, nullptr, 0)};
    if (!session.value) return false;
    WinHttpSetTimeouts(session.value, 3000, 3000, 4000, 4000);
    std::wstring host(parts.lpszHostName, parts.dwHostNameLength);
    InternetHandle connection{WinHttpConnect(session.value, host.c_str(), parts.nPort, 0)};
    if (!connection.value) return false;
    std::wstring path = parts.dwUrlPathLength
        ? std::wstring(parts.lpszUrlPath, parts.dwUrlPathLength) : L"/";
    if (parts.dwExtraInfoLength) path.append(parts.lpszExtraInfo, parts.dwExtraInfoLength);
    InternetHandle request{WinHttpOpenRequest(connection.value, L"GET", path.c_str(),
        nullptr, nullptr, nullptr, WINHTTP_FLAG_SECURE)};
    if (!request.value) return false;
    DWORD disabled = WINHTTP_DISABLE_COOKIES | WINHTTP_DISABLE_AUTHENTICATION;
    if (!WinHttpSetOption(request.value, WINHTTP_OPTION_DISABLE_FEATURE, &disabled, sizeof(disabled)))
        return false;
    if (!WinHttpSendRequest(request.value, nullptr, 0, nullptr, 0, 0, 0) ||
        !WinHttpReceiveResponse(request.value, nullptr)) return false;
    DWORD status = 0, size = sizeof(status);
    if (!WinHttpQueryHeaders(request.value, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                             nullptr, &status, &size, nullptr) || status != 200) return false;
    const auto deadline = steady_clock::now() + 15s;
    std::array<char, 16384> buffer;
    while (WaitForSingleObject(stopEvent, 0) == WAIT_TIMEOUT && steady_clock::now() < deadline) {
        DWORD read = 0;
        if (!WinHttpReadData(request.value, buffer.data(), buffer.size(), &read)) return false;
        if (!read) return true;
        if (body.size() + read > limit) return false;
        body.append(buffer.data(), read);
    }
    return false;
}

// Small, bounded JSON reader for Open-Meteo responses. Object scope is retained
// so unit strings, null values and similarly named fields cannot become readings.
struct WeatherJson {
    enum Kind { Other, Number, Boolean, Object, Array } kind = Other;
    double number = 0;
    std::map<std::string, WeatherJson, std::less<>> object;
    std::vector<WeatherJson> array;
    const WeatherJson& At(std::string_view key) const {
        static const WeatherJson missing;
        const auto found = object.find(key);
        return found == object.end() ? missing : found->second;
    }
    bool Numeric(double& value) const {
        if (kind != Number) return false;
        value = number;
        return true;
    }
};

struct WeatherJsonReader {
    std::string_view input;
    size_t position = 0, nodes = 0;
    void Space() { while (position < input.size() &&
        (input[position] == ' ' || input[position] == '\r' || input[position] == '\n' || input[position] == '\t')) ++position; }
    bool Take(char ch) { Space(); if (position == input.size() || input[position] != ch) return false; ++position; return true; }
    bool String(std::string& value) {
        if (!Take('"')) return false;
        while (position < input.size()) {
            unsigned char ch = input[position++];
            if (ch == '"') return true;
            if (ch < 32) return false;
            if (ch == '\\') {
                if (position == input.size()) return false;
                ch = input[position++];
                if (ch == 'u') {
                    unsigned code = 0;
                    for (int digit = 0; digit < 4; ++digit) {
                        if (position == input.size()) return false;
                        const char hex = input[position++];
                        const auto found = std::string_view("0123456789abcdef").find(char(std::tolower(static_cast<unsigned char>(hex))));
                        if (found == std::string_view::npos) return false;
                        code = code * 16 + unsigned(found);
                    }
                    ch = code < 128 ? static_cast<unsigned char>(code) : '?';
                } else if (std::string_view("\"\\/bfnrt").find(char(ch)) == std::string_view::npos) return false;
            }
            value += char(ch);
        }
        return false;
    }
    bool Value(WeatherJson& result, int depth = 0) {
        Space();
        if (position == input.size() || depth > 16 || ++nodes > 4096) return false;
        if (input[position] == '{') {
            ++position; result.kind = WeatherJson::Object;
            if (Take('}')) return true;
            do {
                std::string name;
                WeatherJson child;
                if (!String(name) || !Take(':') || !Value(child, depth + 1) || result.object.contains(name)) return false;
                result.object.emplace(std::move(name), std::move(child));
                if (Take('}')) return true;
            } while (Take(','));
            return false;
        }
        if (input[position] == '[') {
            ++position; result.kind = WeatherJson::Array;
            if (Take(']')) return true;
            do {
                WeatherJson child;
                if (!Value(child, depth + 1)) return false;
                result.array.push_back(std::move(child));
                if (Take(']')) return true;
            } while (Take(','));
            return false;
        }
        if (input[position] == '"') { std::string ignored; return String(ignored); }
        for (auto literal : {std::string_view("true"), std::string_view("false"), std::string_view("null")}) {
            if (input.substr(position).starts_with(literal)) {
                position += literal.size();
                if (literal != "null") { result.kind = WeatherJson::Boolean; result.number = literal == "true"; }
                return true;
            }
        }
        const size_t start = position;
        if (input[position] == '-') ++position;
        if (position == input.size()) return false;
        if (input[position] == '0') ++position;
        else {
            if (input[position] < '1' || input[position] > '9') return false;
            while (position < input.size() && input[position] >= '0' && input[position] <= '9') ++position;
        }
        if (position < input.size() && input[position] == '.') {
            const auto digits = ++position;
            while (position < input.size() && input[position] >= '0' && input[position] <= '9') ++position;
            if (position == digits) return false;
        }
        if (position < input.size() && (input[position] == 'e' || input[position] == 'E')) {
            ++position;
            if (position < input.size() && (input[position] == '+' || input[position] == '-')) ++position;
            const auto digits = position;
            while (position < input.size() && input[position] >= '0' && input[position] <= '9') ++position;
            if (position == digits) return false;
        }
        const auto parsed = std::from_chars(input.data() + start, input.data() + position, result.number);
        result.kind = WeatherJson::Number;
        return parsed.ec == std::errc{} && parsed.ptr == input.data() + position && std::isfinite(result.number);
    }
};

bool ParseWeather(std::string_view body, WeatherReading& result) {
    if (body.size() > 65536) return false;
    WeatherJson root;
    WeatherJsonReader reader{body};
    if (!reader.Value(root)) return false;
    reader.Space();
    if (reader.position != body.size() || root.kind != WeatherJson::Object) return false;
    const auto& current = root.At("current");
    double code = 0, daylight = 0;
    WeatherReading next;
    if (!current.At("temperature_2m").Numeric(next.temperature) ||
        !current.At("weather_code").Numeric(code) || !current.At("is_day").Numeric(daylight) ||
        std::abs(next.temperature) > 200 || code != std::floor(code) ||
        (daylight != 0 && daylight != 1)) return false;
    constexpr int codes[] = {0, 1, 2, 3, 45, 48, 51, 53, 55, 56, 57, 61, 63, 65,
        66, 67, 71, 73, 75, 77, 80, 81, 82, 85, 86, 95, 96, 99};
    if (std::ranges::find(codes, code) == std::end(codes)) return false;
    next.code = int(code); next.day = daylight != 0;
    next.details = current.At("apparent_temperature").Numeric(next.feels) &&
        current.At("relative_humidity_2m").Numeric(next.humidity) &&
        current.At("wind_speed_10m").Numeric(next.wind) &&
        std::abs(next.feels) <= 250 && next.humidity >= 0 && next.humidity <= 100 && next.wind >= 0 && next.wind <= 500;
    const auto dailyNumber = [&](std::string_view name, double& value) {
        const auto& item = root.At("daily").At(name);
        return item.kind == WeatherJson::Array && item.array.size() == 1 && item.array[0].Numeric(value) && std::abs(value) <= 200;
    };
    next.daily = dailyNumber("temperature_2m_max", next.high) &&
        dailyNumber("temperature_2m_min", next.low) && next.low <= next.high;
    next.valid = true;
    next.fetched = system_clock::now();
    result = std::move(next);
    return true;
}

std::wstring WeatherUrl(const WeatherSettings& config) {
    if (!WeatherConfigured(config)) return {};
    auto url = L"https://api.open-meteo.com/v1/forecast?latitude=" + config.latitude +
        L"&longitude=" + config.longitude +
        L"&current=temperature_2m,apparent_temperature,relative_humidity_2m,weather_code,is_day,wind_speed_10m"
        L"&daily=temperature_2m_max,temperature_2m_min&forecast_days=1&timezone=auto";
    if (config.imperial) url += L"&temperature_unit=fahrenheit&wind_speed_unit=mph";
    return url;
}

WeatherReading WeatherFor(const WeatherSettings& config) {
    std::lock_guard lock(dataMutex);
    return !WeatherKey(config).empty() && WeatherKey(config) == weatherReading.key ? weatherReading : WeatherReading{};
}

bool PublishWeather(std::wstring_view key, WeatherReading next, bool ok) {
    std::lock_guard lock(dataMutex);
    if (key.empty() || WeatherKey(pending.weather) != key) return false;
    if (ok) { next.key = key; weatherReading = std::move(next); }
    else {
        if (weatherReading.key != key) weatherReading = {};
        weatherReading.key = key;
        weatherReading.failed = true;
    }
    return true;
}

DWORD WINAPI WeatherLoop(void*) {
    HANDLE handles[] = {stopEvent, weatherWakeEvent};
    DWORD delay = 0;
    for (;;) {
        const DWORD signal = WaitForMultipleObjects(2, handles, FALSE, delay);
        if (signal != WAIT_TIMEOUT && signal != WAIT_OBJECT_0 + 1) break;
        WeatherSettings config;
        {
            std::lock_guard lock(dataMutex);
            config = pending.weather;
            if (weatherReading.key != WeatherKey(config)) weatherReading = {};
        }
        const auto key = WeatherKey(config);
        if (key.empty()) { delay = INFINITE; continue; }
        WeatherReading next;
        std::string body;
        const bool ok = Download(WeatherUrl(config), body, 65536) && ParseWeather(body, next);
        if (StopRequested()) break;
        PublishWeather(key, std::move(next), ok);
        if (!ok) Wh_Log(L"Could not refresh weather from Open-Meteo");
        PostMessageW(widget.load(), WeatherMessage, 0, 0);
        delay = ok ? config.interval * 60000 : 60000;
    }
    return 0;
}

PCWSTR WeatherCondition(int code) {
    switch (code) {
        case 0: return UiText(L"Clear", L"Despejado", L"Ciel dégagé");
        case 1: return UiText(L"Mostly clear", L"Poco nuboso", L"Plutôt dégagé");
        case 2: return UiText(L"Partly cloudy", L"Parcialmente nuboso", L"Partiellement nuageux");
        case 3: return UiText(L"Cloudy", L"Nublado", L"Nuageux");
        case 45: case 48: return UiText(L"Fog", L"Niebla", L"Brouillard");
        case 51: case 53: case 55: case 56: case 57: return UiText(L"Drizzle", L"Llovizna", L"Bruine");
        case 61: case 63: case 65: case 66: case 67: return UiText(L"Rain", L"Lluvia", L"Pluie");
        case 71: case 73: case 75: case 77: return UiText(L"Snow", L"Nieve", L"Neige");
        case 80: case 81: case 82: return UiText(L"Rain showers", L"Chubascos", L"Averses");
        case 85: case 86: return UiText(L"Snow showers", L"Chubascos de nieve", L"Averses de neige");
        case 95: case 96: case 99: return UiText(L"Thunderstorms", L"Tormentas", L"Orages");
        default: return UiText(L"Weather", L"Tiempo", L"Météo");
    }
}

PCWSTR WeatherIcon(const WeatherReading& reading) {
    if (!reading.valid) return L"☁";
    if (reading.code >= 95) return L"ϟ";
    if ((reading.code >= 71 && reading.code <= 77) || reading.code == 85 || reading.code == 86) return L"❄";
    if (reading.code >= 51) return L"☂";
    if (reading.code >= 2) return L"☁";
    return reading.day ? L"☀" : L"☾";
}

std::wstring WeatherNumber(double value) { return std::to_wstring(int(std::lround(value))); }
std::wstring Temperature(double value, const WeatherSettings& config) {
    return WeatherNumber(value) + (config.imperial ? L" °F" : L" °C");
}
bool WeatherStale(const WeatherReading& reading, const WeatherSettings& config) {
    const auto age = system_clock::now() - reading.fetched;
    return reading.valid && (age < 0s || age > minutes(std::max(30, 2 * config.interval)));
}

sys_days Today() {
    SYSTEMTIME local;
    GetLocalTime(&local);
    return sys_days{year(local.wYear) / local.wMonth / local.wDay};
}

struct Date {
    sys_days day;
    int minute = -1;
    int second = 0;
    bool valid = false;
};

int Digits(std::string_view value) {
    if (value.empty() || value.size() > 9) return -1;
    int number = 0;
    for (char digit : value) {
        if (digit < '0' || digit > '9') return -1;
        number = number * 10 + digit - '0';
    }
    return number;
}

using TimeZoneCache = std::map<std::string, DYNAMIC_TIME_ZONE_INFORMATION, std::less<>>;

Date ParseDate(std::string_view value, TimeZoneCache& timezones, std::string_view zone = {}) {
    if (value.size() != 8 && value.size() != 15 && value.size() != 16) return {};
    auto date = year(Digits(value.substr(0, 4))) /
        unsigned(Digits(value.substr(4, 2))) / unsigned(Digits(value.substr(6, 2)));
    if (!date.ok() || int(date.year()) < 1601 || int(date.year()) > 9999) return {};
    Date result{sys_days(date), -1, 0, true};
    if (value.size() == 8) return result;
    int hour = Digits(value.substr(9, 2)), minute = Digits(value.substr(11, 2));
    int second = Digits(value.substr(13, 2));
    if (value[8] != 'T' || hour < 0 || hour > 23 || minute < 0 || minute > 59 ||
        second < 0 || second > 59 || (value.size() == 16 && value.back() != 'Z')) return {};
    result.minute = hour * 60 + minute;
    result.second = second;
    if (value.size() == 15 && zone.empty()) return result;
    SYSTEMTIME input{WORD(int(date.year())), WORD(unsigned(date.month())), 0,
        WORD(unsigned(date.day())), WORD(hour), WORD(minute), WORD(second), 0};
    SYSTEMTIME utc = input, local;
    if (value.size() == 15) {
        const std::pair<std::string_view, PCWSTR> zones[] = {
            {"Europe/Madrid", L"Romance Standard Time"}, {"Europe/Paris", L"Romance Standard Time"},
            {"Europe/London", L"GMT Standard Time"}, {"Atlantic/Canary", L"GMT Standard Time"},
            {"Europe/Berlin", L"W. Europe Standard Time"}, {"UTC", L"UTC"},
            {"America/New_York", L"Eastern Standard Time"},
            {"America/Los_Angeles", L"Pacific Standard Time"},
        };
        auto match = std::find_if(std::begin(zones), std::end(zones),
                                  [&](const auto& item) { return item.first == zone; });
        if (match == std::end(zones)) return {};
        auto cached = timezones.find(zone);
        if (cached == timezones.end()) {
            DYNAMIC_TIME_ZONE_INFORMATION timezone{};
            for (DWORD index = 0;; ++index) {
                if (StopRequested()) return {};
                if (EnumDynamicTimeZoneInformation(index, &timezone) != ERROR_SUCCESS) {
                    timezone = {};
                    break;
                }
                if (std::wcscmp(timezone.TimeZoneKeyName, match->second) == 0) break;
            }
            // Cache failed lookups too, so missing zones are not re-enumerated.
            cached = timezones.emplace(std::string(zone), timezone).first;
        }
        const auto& timezone = cached->second;
        if (!timezone.TimeZoneKeyName[0] ||
            !TzSpecificLocalTimeToSystemTimeEx(&timezone, &input, &utc)) return {};
        // Windows can normalize a nonexistent spring-forward wall time.
        // RFC 5545 excludes that instance rather than consuming COUNT.
        SYSTEMTIME roundTrip{};
        if (!SystemTimeToTzSpecificLocalTimeEx(&timezone, &utc, &roundTrip) ||
            roundTrip.wYear != input.wYear || roundTrip.wMonth != input.wMonth ||
            roundTrip.wDay != input.wDay || roundTrip.wHour != input.wHour ||
            roundTrip.wMinute != input.wMinute || roundTrip.wSecond != input.wSecond) return {};
    }
    if (!SystemTimeToTzSpecificLocalTimeEx(nullptr, &utc, &local)) return {};
    return {sys_days(year(local.wYear) / local.wMonth / local.wDay),
            local.wHour * 60 + local.wMinute, local.wSecond, true};
}

Date ParseDate(std::string_view value, std::string_view zone = {}) {
    TimeZoneCache timezones;
    return ParseDate(value, timezones, zone);
}

std::wstring CalendarText(std::string_view raw, bool multiline = true, bool unescape = true) {
    std::string text;
    for (size_t index = 0; index < raw.size(); ++index) {
        char ch = raw[index];
        if (unescape && ch == '\\' && index + 1 < raw.size()) {
            ch = raw[++index];
            if (ch == 'n' || ch == 'N') ch = multiline ? '\n' : ' ';
        }
        if (static_cast<unsigned char>(ch) >= 32 || (multiline && (ch == '\n' || ch == '\t'))) text += ch;
    }
    int size = MultiByteToWideChar(CP_UTF8, 0, text.data(), int(text.size()), nullptr, 0);
    std::wstring result(size, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.data(), int(text.size()), result.data(), size);
    return result;
}

std::wstring EventTitle(std::string_view raw) {
    auto text = CalendarText(raw, false);
    if (text.size() > 2048) {
        text.resize(text[2047] >= 0xD800 && text[2047] <= 0xDBFF ? 2047 : 2048);
    }
    return text.empty() ? UiText(L"Untitled", L"Sin título", L"Sans titre") : text;
}

int WeekdayIndex(sys_days date) {
    return int((weekday(date).c_encoding() + 6) % 7); // Monday = 0.
}

sys_days WeekBeginning(sys_days date, int firstDay) {
    return date - days{(WeekdayIndex(date) - firstDay + 7) % 7};
}

struct RecurrenceRule {
    std::string_view frequency;
    int interval = 1, count = INT_MAX, weekStart = 0;
    Date until;
    struct Day { int ordinal, weekday; };
    std::vector<Day> weekdays;
    std::vector<int> monthDays, months, positions;
};

int RuleWeekday(std::string_view value) {
    constexpr std::string_view names[] = {"MO", "TU", "WE", "TH", "FR", "SA", "SU"};
    for (int index = 0; index < 7; ++index) if (value == names[index]) return index;
    return -1;
}

bool ParseRecurrence(std::string_view text, TimeZoneCache& timezones,
                     std::string_view zone, RecurrenceRule& rule) {
    std::set<std::string_view> names;
    const auto number = [](std::string_view value, int bound, int& result) {
        bool negative = value.starts_with("-");
        if (negative || value.starts_with("+")) value.remove_prefix(1);
        result = Digits(value);
        if (result < 1 || result > bound) return false;
        if (negative) result = -result;
        return true;
    };
    while (!text.empty()) {
        if (StopRequested()) return false;
        const auto separator = text.find(';');
        const auto part = text.substr(0, separator);
        const auto equals = part.find('=');
        if (equals == part.npos) return false;
        const auto name = part.substr(0, equals);
        auto value = part.substr(equals + 1);
        if (value.empty() || !names.insert(name).second) return false;
        if (name == "FREQ") rule.frequency = value;
        else if (name == "INTERVAL") rule.interval = Digits(value);
        else if (name == "COUNT") rule.count = Digits(value);
        else if (name == "UNTIL") {
            rule.until = ParseDate(value, timezones, value.ends_with("Z") ? "" : zone);
            if (!rule.until.valid) return false;
        } else if (name == "WKST") {
            rule.weekStart = RuleWeekday(value);
            if (rule.weekStart < 0) return false;
        } else if (name == "BYDAY" || name == "BYMONTHDAY" || name == "BYMONTH" || name == "BYSETPOS") {
            int items = 0;
            for (;;) {
                if (++items > 366 || StopRequested()) return false;
                const auto comma = value.find(',');
                const auto item = value.substr(0, comma);
                if (name == "BYDAY") {
                    if (item.size() < 2) return false;
                    const int day = RuleWeekday(item.substr(item.size() - 2));
                    int ordinal = 0;
                    if (day < 0 || (item.size() > 2 && !number(item.substr(0, item.size() - 2), 53, ordinal))) return false;
                    rule.weekdays.push_back({ordinal, day});
                } else {
                    int parsed;
                    if (!number(item, name == "BYMONTH" ? 12 : name == "BYMONTHDAY" ? 31 : 366, parsed) ||
                        (name == "BYMONTH" && parsed < 0)) return false;
                    auto& list = name == "BYMONTH" ? rule.months : name == "BYMONTHDAY" ? rule.monthDays : rule.positions;
                    if (std::ranges::find(list, parsed) == list.end()) list.push_back(parsed);
                }
                if (comma == value.npos) break;
                value.remove_prefix(comma + 1);
                if (value.empty()) return false;
            }
        } else return false;
        if (separator == text.npos) break;
        text.remove_prefix(separator + 1);
        if (text.empty()) return false;
    }
    if (rule.interval < 1 || rule.interval > 10000 || rule.count < 1) return false;
    if (rule.frequency != "DAILY" && rule.frequency != "WEEKLY" &&
        rule.frequency != "MONTHLY" && rule.frequency != "YEARLY") return false;
    if (rule.frequency == "WEEKLY" && !rule.monthDays.empty()) return false;
    if (rule.frequency != "MONTHLY" && rule.frequency != "YEARLY" &&
        std::ranges::any_of(rule.weekdays, [](auto day) { return day.ordinal != 0; })) return false;
    return rule.positions.empty() || !rule.weekdays.empty() || !rule.monthDays.empty() || !rule.months.empty();
}

// Expand date-based RFC 5545 rules in source wall time, then convert each
// occurrence separately. COUNT precedes EXDATE/overrides in ParseCalendar.
template<typename Emit>
bool ExpandRule(std::string_view text, std::string_view rawStart,
                std::string_view zone, Date start, TimeZoneCache& timezones, Emit emit) {
    if (StopRequested()) return false;
    RecurrenceRule rule;
    if (!ParseRecurrence(text, timezones, zone, rule)) return false;
    const auto wallStart = ParseDate(rawStart.substr(0, 8));
    if (!wallStart.valid) return false;
    const auto origin = wallStart.day;
    const year_month_day base(origin);
    const auto first = Today() - days{366}, last = Today() + days{731};
    const bool daily = rule.frequency == "DAILY", weekly = rule.frequency == "WEEKLY";
    const bool monthly = rule.frequency == "MONTHLY";
    const auto weekOrigin = WeekBeginning(origin, rule.weekStart);
    const year_month baseMonth = base.year() / base.month();
    int index = 0, seen = 1; // DTSTART is already emitted and counts once.
    const bool simple = rule.weekdays.empty() && rule.monthDays.empty() && rule.months.empty() && rule.positions.empty();
    const bool fixedWallTime = zone.empty() || rawStart.ends_with("Z") || rawStart.size() == 8;
    if (rule.count == INT_MAX || ((daily || weekly) && simple && fixedWallTime)) {
        // Unlimited rules need no counting of history. Simple daily/weekly
        // rules without source-zone DST gaps have one instance per period.
        if (daily || weekly) {
            const auto distance = (first - days{2} - (weekly ? weekOrigin : origin)).count();
            index = int(std::max(days::rep{0}, distance / (rule.interval * (weekly ? 7 : 1)) - 1));
        } else {
            const year_month_day window(first - days{2});
            const int distance = monthly ? int((window.year() / window.month() - baseMonth).count())
                                         : int(window.year()) - int(base.year());
            index = std::max(0, distance / rule.interval - 1);
        }
        if (rule.count != INT_MAX) seen = std::max(1, index);
    }
    size_t work = 0;
    for (; seen < rule.count; ++index) {
        if (StopRequested()) return false;
        const long long step = 1LL * index * rule.interval;
        sys_days period, end;
        if (daily || weekly) {
            if (step > (last + days{2} - (weekly ? weekOrigin : origin)).count() / (weekly ? 7 : 1)) return true;
            period = (weekly ? weekOrigin : origin) + days{step * (weekly ? 7 : 1)};
            end = period + days{weekly ? 7 : 1};
        } else {
            const long long year = monthly ? int(base.year()) + (unsigned(base.month()) - 1 + step) / 12
                                          : int(base.year()) + step;
            if (year > 9999) return true;
            const year_month month = monthly ? baseMonth + months{int(step)} : std::chrono::year{int(year)} / January;
            period = sys_days(month / 1);
            end = monthly ? sys_days((month + months{1}) / 1) : sys_days((month.year() + years{1}) / January / 1);
            if (period > last + days{2}) return true;
        }
        if (rule.until.valid && period > rule.until.day + days{2}) return true;
        std::vector<sys_days> candidates;
        for (auto day = period; day < end; day += days{1}) {
            if (++work > 1000000 || (work % 256 == 0 && StopRequested())) return false;
            const year_month_day date(day);
            const auto monthEnd = sys_days(date.year() / date.month() / std::chrono::last);
            if (!rule.months.empty() && std::ranges::find(rule.months, int(unsigned(date.month()))) == rule.months.end()) continue;
            if (!rule.monthDays.empty() && !std::ranges::any_of(rule.monthDays, [&](int value) {
                return value > 0 ? unsigned(date.day()) == unsigned(value) : day == monthEnd + days{value + 1};
            })) continue;
            if (!rule.weekdays.empty()) {
                if (!std::ranges::any_of(rule.weekdays, [&](auto value) {
                    if (WeekdayIndex(day) != value.weekday) return false;
                    if (!value.ordinal) return true;
                    const bool yearlyOrdinal = rule.frequency == "YEARLY" && rule.months.empty();
                    const auto begin = sys_days(date.year() / (yearlyOrdinal ? January : date.month()) / 1);
                    const auto finish = yearlyOrdinal ? sys_days(date.year() / December / 31) : monthEnd;
                    return value.ordinal > 0 ? (day - begin).count() / 7 + 1 == value.ordinal
                                             : -((finish - day).count() / 7 + 1) == value.ordinal;
                })) continue;
            } else if (weekly && WeekdayIndex(day) != WeekdayIndex(origin)) continue;
            if ((monthly || rule.frequency == "YEARLY") && rule.weekdays.empty() && rule.monthDays.empty() &&
                date.day() != base.day()) continue;
            if (rule.frequency == "YEARLY" && rule.months.empty() && rule.weekdays.empty() && rule.monthDays.empty() &&
                date.month() != base.month()) continue;
            candidates.push_back(day);
        }
        if (!rule.positions.empty()) {
            std::set<sys_days> selected;
            for (int value : rule.positions) {
                const int position = value > 0 ? value - 1 : int(candidates.size()) + value;
                if (position >= 0 && position < int(candidates.size())) selected.insert(candidates[position]);
            }
            candidates.assign(selected.begin(), selected.end());
        }
        for (auto day : candidates) {
            if (StopRequested()) return false;
            if (day <= origin) continue;
            const year_month_day date(day);
            char formatted[16]{};
            std::snprintf(formatted, sizeof(formatted), "%04d%02u%02u", int(date.year()), unsigned(date.month()), unsigned(date.day()));
            const auto raw = std::string(formatted) + std::string(rawStart.substr(8));
            const auto occurrence = ParseDate(raw, timezones, zone);
            if (!occurrence.valid) continue; // Invalid dates/times do not consume COUNT.
            if (rule.until.valid && (occurrence.day > rule.until.day ||
                (occurrence.day == rule.until.day && rule.until.minute >= 0 &&
                 std::tie(occurrence.minute, occurrence.second) > std::tie(rule.until.minute, rule.until.second)))) return true;
            if (seen >= rule.count) return true;
            ++seen;
            if (occurrence.day < first || occurrence.day > last) continue;
            if ((occurrence.day != start.day || occurrence.minute != start.minute) && !emit(occurrence, raw)) return false;
        }
    }
    return true;
}

bool ParseCalendar(std::string_view body, Feed& feed) {
    if (StopRequested()) return false;
    TimeZoneCache timezones;
    size_t work = 0;
    auto cancelled = [&] { return work++ % 256 == 0 && StopRequested(); };
    if (body.starts_with("\xef\xbb\xbf")) body.remove_prefix(3);
    if (!body.starts_with("BEGIN:VCALENDAR")) return false;
    std::string line;
    struct Occurrence {
        Date date;
        std::string raw, zone;
    };
    struct Component {
        Date start, end, recurrence;
        std::wstring title = UiText(L"Untitled", L"Sin título", L"Sans titre");
        EventDetails details;
        std::string uid, rule, rawStart, startZone, rawRecurrence, recurrenceZone, stamp;
        std::vector<Occurrence> extra;
        std::vector<Date> excluded;
        int sequence = 0;
        unsigned issues = 0;
        bool cancelled = false, hasRecurrence = false, hasTitle = false;
        bool hasStart = false, future = false;
        bool hasDescription = false, hasLocation = false, hasUrl = false;
    } current;
    std::vector<Component> components;
    bool inside = false, complete = false;
    int depth = 0;
    auto process = [&] {
        if (line == "END:VCALENDAR" && !inside) complete = true;
        if (line == "BEGIN:VEVENT" && !inside) {
            current = {};
            inside = true;
            depth = 0;
        } else if (line == "END:VEVENT" && inside && !depth) {
            inside = false;
            components.push_back(std::move(current));
        } else if (inside) {
            if (line.starts_with("BEGIN:")) { ++depth; return; }
            if (line.starts_with("END:") && depth) { --depth; return; }
            if (depth) return;
            const auto colon = line.find(':');
            if (colon == line.npos) return;
            std::string_view key(line.data(), colon);
            std::string_view value(line.data() + colon + 1, line.size() - colon - 1);
            auto name = key.substr(0, key.find(';'));
            std::string_view zone;
            if (auto position = key.find(";TZID="); position != key.npos) {
                zone = key.substr(position + 6);
                zone = zone.substr(0, zone.find(';'));
                if (zone.size() >= 2 && zone.front() == '"' && zone.back() == '"')
                    zone = zone.substr(1, zone.size() - 2);
            }
            if (name == "DTSTART") {
                current.hasStart = true;
                current.start = ParseDate(value, timezones, zone);
                current.rawStart = value;
                current.startZone = zone;
                if (!current.start.valid) current.issues |= UnsupportedDate;
            }
            if (name == "DTEND") {
                current.end = ParseDate(value, timezones, zone);
                if (!current.end.valid) current.issues |= UnsupportedDate;
            }
            if (name == "UID") current.uid = value;
            if (name == "SEQUENCE") current.sequence = std::max(0, Digits(value));
            if (name == "DTSTAMP") current.stamp = value;
            if (name == "SUMMARY") {
                current.title = EventTitle(value);
                current.details.title = ShareEventText(CalendarText(value));
                current.hasTitle = true;
            }
            if (name == "DESCRIPTION") {
                current.details.description = ShareEventText(CalendarText(value));
                current.hasDescription = true;
            }
            if (name == "LOCATION") {
                current.details.location = ShareEventText(CalendarText(value));
                current.hasLocation = true;
            }
            if (name == "URL") {
                // URI values do not use iCalendar TEXT escaping. Display only.
                current.details.url = ShareEventText(CalendarText(value, false, false));
                current.hasUrl = true;
            }
            if (name == "STATUS") current.cancelled = value == "CANCELLED";
            if (name == "RRULE") current.rule = value;
            if (name == "RECURRENCE-ID") {
                current.hasRecurrence = true;
                current.recurrence = ParseDate(value, timezones, zone);
                current.rawRecurrence = value;
                current.recurrenceZone = zone;
                if (!current.recurrence.valid) current.issues |= UnsupportedException;
                if (auto position = key.find(";RANGE="); position != key.npos) {
                    auto range = key.substr(position + 7);
                    range = range.substr(0, range.find(';'));
                    current.future = range == "THISANDFUTURE";
                    if (!current.future) current.issues |= UnsupportedException;
                }
            }
            if (name == "DURATION") current.issues |= UnsupportedDuration;
            if (name == "RDATE" || name == "EXDATE") {
                while (!value.empty()) {
                    if (cancelled()) return;
                    auto comma = value.find(',');
                    auto raw = value.substr(0, comma);
                    auto date = ParseDate(raw, timezones, zone);
                    if (date.valid) {
                        if (name == "RDATE") current.extra.push_back({date, std::string(raw), std::string(zone)});
                        else current.excluded.push_back(date);
                    } else current.issues |= UnsupportedDate;
                    if (comma == value.npos) break;
                    value.remove_prefix(comma + 1);
                }
            }
        }
    };
    while (!body.empty() && !complete) {
        if (cancelled()) return false;
        auto newline = body.find('\n');
        auto physical = body.substr(0, newline);
        if (physical.ends_with("\r")) physical.remove_suffix(1);
        if (physical.starts_with(" ") || physical.starts_with("\t")) {
            line.append(physical.substr(1));
        } else {
            process();
            line.assign(physical);
        }
        if (components.size() > MaxEvents || line.size() > 65536) return false;
        if (newline == body.npos) break;
        body.remove_prefix(newline + 1);
    }
    if (!complete) process();
    if (StopRequested() || !complete || components.size() > MaxEvents) return false;

    using DateKey = std::tuple<sys_days, int, int>;
    auto keyOf = [](Date date) { return DateKey{date.day, date.minute, date.second}; };
    auto moment = [](Date date) {
        return sys_seconds(date.day) + minutes(std::max(0, date.minute)) + seconds(date.second);
    };
    auto durationOf = [&](const Component& component, Date fallback = {}) {
        const auto start = component.start.valid ? component.start : fallback;
        if (start.valid && component.end.valid) {
            auto duration = moment(component.end) - moment(start);
            if (duration < seconds::zero()) feed.issues |= UnsupportedDate;
            return std::max(seconds::zero(), duration);
        }
        return start.minute < 0 ? seconds(days{1}) : seconds::zero();
    };
    bool eventLimitExceeded = false;
    auto append = [&](Date date, seconds duration, const std::wstring& title,
                      const std::shared_ptr<const EventDetails>& details) {
        if (cancelled()) return false;
        if (feed.events.size() >= MaxEvents) { eventLimitExceeded = true; return false; }
        const auto end = ceil<days>(moment(date) + duration);
        feed.events.push_back({date.day, std::max(date.day + days{1}, end), date.minute, title,
                               details, moment(date) + duration, date.second});
        return true;
    };
    auto newer = [](const Component& left, const Component& right) {
        return std::tie(left.sequence, left.stamp) >= std::tie(right.sequence, right.stamp);
    };
    struct Series {
        const Component* master = nullptr;
        std::map<DateKey, const Component*> exceptions;
    };
    std::map<std::pair<bool, std::string>, Series> series;
    for (size_t index = 0; index < components.size(); ++index) {
        if (cancelled()) return false;
        const auto& component = components[index];
        feed.issues |= component.issues;
        if (component.hasRecurrence && (component.uid.empty() || !component.recurrence.valid)) {
            feed.issues |= UnsupportedException;
            continue;
        }
        auto& group = series[{!component.uid.empty(),
            component.uid.empty() ? std::to_string(index) : component.uid}];
        if (component.hasRecurrence) {
            auto& previous = group.exceptions[keyOf(component.recurrence)];
            if (!previous || newer(component, *previous)) previous = &component;
        } else if (!group.master || newer(component, *group.master)) group.master = &component;
    }
    for (const auto& [uid, group] : series) {
        if (cancelled()) return false;
        const auto* master = group.master;
        if (master && master->cancelled) continue;
        const seconds masterDuration = master ? durationOf(*master) : seconds::zero();
        const auto masterDetails = std::make_shared<const EventDetails>(master ? master->details : EventDetails{});
        std::map<const Component*, std::shared_ptr<const EventDetails>> exceptionDetails;
        std::map<const Component*, std::wstring> exceptionTitles;
        std::map<DateKey, const Component*> overrides, ranges;
        for (const auto& [key, exception] : group.exceptions) {
            if (cancelled()) return false;
            if ((exception->hasStart && !exception->start.valid) ||
                (master && master->start.valid &&
                 (master->start.minute < 0) != (exception->recurrence.minute < 0))) {
                feed.issues |= UnsupportedException;
                continue;
            }
            overrides.emplace(key, exception);
            if (exception->future) ranges.emplace(key, exception);
        }
        // A missing property inherits the active series value; an explicit
        // empty property clears it. Resolve once, sharing notes across instances.
        auto activeDetails = masterDetails;
        auto activeTitle = master ? master->title : std::wstring(UiText(L"Untitled", L"Sin título", L"Sans titre"));
        for (const auto& [key, exception] : overrides) {
            auto resolved = activeDetails;
            if (exception->hasTitle || exception->hasDescription || exception->hasLocation || exception->hasUrl) {
                auto details = *activeDetails;
                if (exception->hasTitle) details.title = exception->details.title;
                if (exception->hasDescription) details.description = exception->details.description;
                if (exception->hasLocation) details.location = exception->details.location;
                if (exception->hasUrl) details.url = exception->details.url;
                resolved = std::make_shared<const EventDetails>(std::move(details));
            }
            exceptionDetails.emplace(exception, resolved);
            const auto title = exception->hasTitle ? exception->title : activeTitle;
            exceptionTitles.emplace(exception, title);
            if (exception->future && !exception->cancelled) {
                activeDetails = std::move(resolved);
                activeTitle = title;
            }
        }
        if (master && master->start.valid) {
            std::set<DateKey> emitted;
            auto emit = [&](Date original, std::string_view raw, std::string_view zone) {
                if (cancelled()) return false;
                const auto key = keyOf(original);
                if (!emitted.insert(key).second || overrides.contains(key)) return true;
                if (std::ranges::any_of(master->excluded, [&](Date skip) {
                    return skip.day == original.day && (skip.minute < 0 || keyOf(skip) == key);
                })) return true;
                Date date = original;
                auto duration = masterDuration;
                const auto* title = &master->title;
                auto details = masterDetails;
                auto range = ranges.upper_bound(key);
                if (range != ranges.begin()) {
                    const auto& change = *std::prev(range)->second;
                    if (change.cancelled) return true;
                    // Shift the source's wall time before converting, preserving DST.
                    const bool sameZone = zone == change.startZone && zone == change.recurrenceZone &&
                        raw.ends_with("Z") == change.rawStart.ends_with("Z") &&
                        raw.ends_with("Z") == change.rawRecurrence.ends_with("Z");
                    if (sameZone && change.start.valid) {
                        auto wall = [](std::string_view value) {
                            if (value.ends_with("Z")) value.remove_suffix(1);
                            return ParseDate(value);
                        };
                        const auto shifted = moment(wall(raw)) +
                            (moment(wall(change.rawStart)) - moment(wall(change.rawRecurrence)));
                        const year_month_day day(floor<days>(shifted));
                        const auto time = shifted - floor<days>(shifted);
                        char formatted[32]{};
                        if (original.minute < 0) {
                            std::snprintf(formatted, sizeof(formatted), "%04d%02u%02u", int(day.year()),
                                unsigned(day.month()), unsigned(day.day()));
                        } else {
                            const auto hh = duration_cast<hours>(time);
                            const auto mm = duration_cast<minutes>(time - hh);
                            const auto ss = duration_cast<seconds>(time - hh - mm);
                            std::snprintf(formatted, sizeof(formatted), "%04d%02u%02uT%02d%02d%02d%s",
                                int(day.year()), unsigned(day.month()), unsigned(day.day()),
                                int(hh.count()), int(mm.count()), int(ss.count()), raw.ends_with("Z") ? "Z" : "");
                        }
                        date = ParseDate(formatted, timezones, zone);
                        if (!date.valid) { feed.issues |= UnsupportedException; return true; }
                        if (change.end.valid) duration = durationOf(change);
                        title = &exceptionTitles.at(&change);
                        details = exceptionDetails.at(&change);
                    } else feed.issues |= UnsupportedException;
                }
                return append(date, duration, *title, details);
            };
            if (!emit(master->start, master->rawStart, master->startZone)) return false;
            for (const auto& extra : master->extra)
                if (!emit(extra.date, extra.raw, extra.zone)) return false;
            if (!master->rule.empty() && !ExpandRule(master->rule, master->rawStart, master->startZone,
                    master->start, timezones, [&](Date date, std::string_view raw) { return emit(date, raw, master->startZone); })) {
                if (StopRequested() || eventLimitExceeded) return false;
                feed.issues |= UnsupportedRule;
            }
        } else if (master) feed.issues |= UnsupportedDate;
        // Overrides are emitted once, even when their master is missing or excluded.
        for (const auto& [key, exception] : overrides) {
            if (cancelled()) return false;
            if (exception->cancelled) continue;
            const auto start = exception->start.valid ? exception->start : exception->recurrence;
            const auto duration = exception->end.valid || !master ? durationOf(*exception, start) : masterDuration;
            const auto& title = exceptionTitles.at(exception);
            if (!append(start, duration, title, exceptionDetails.at(exception))) return false;
        }
    }
    return !StopRequested() && feed.events.size() <= MaxEvents;
}

DWORD WINAPI FetchLoop(void*) {
    HANDLE handles[] = {stopEvent, wakeEvent};
    DWORD delay = 0;
    for (;;) {
        DWORD signal = WaitForMultipleObjects(2, handles, FALSE, delay);
        if (signal != WAIT_TIMEOUT && signal != WAIT_OBJECT_0 + 1) break;
        Settings config;
        {
            std::lock_guard lock(dataMutex);
            config = pending;
        }
        refreshing = true;
        PostMessageW(widget.load(), RefreshMessage, 0, 0);
        const int year = int(year_month_day(Today()).year());
        const auto sources = SourcesForYear(config, year);
        for (const auto& source : sources) {
            if (WaitForSingleObject(stopEvent, 0) != WAIT_TIMEOUT) break;
            {
                std::lock_guard lock(dataMutex);
                const auto latest = SourcesForYear(pending, year);
                if (std::ranges::find(latest, source.url, &Source::url) == latest.end()) continue;
            }
            Feed result{source.url, {}};
            std::string body;
            bool ok = Download(source.url, body) && ParseCalendar(body, result);
            if (StopRequested()) break;
            if (!ok) Wh_Log(L"Could not refresh calendar: %ls", source.name.c_str());
            else if (result.issues)
                Wh_Log(L"Import issues in %ls (mask %u)", source.name.c_str(), result.issues);
            std::lock_guard lock(dataMutex);
            const auto latest = SourcesForYear(pending, year);
            if (std::ranges::find(latest, source.url, &Source::url) == latest.end()) continue;
            auto previous = std::ranges::find(feeds, source.url, &Feed::url);
            if (ok) {
                if (previous == feeds.end()) feeds.push_back(std::move(result));
                else *previous = std::move(result);
            } else if (previous == feeds.end()) {
                feeds.push_back({source.url, {}});
            }
            PostMessageW(widget.load(), RefreshMessage, 0, 0);
        }
        {
            std::lock_guard lock(dataMutex);
            const auto latest = SourcesForYear(pending, year);
            std::erase_if(feeds, [&](const Feed& feed) {
                return std::ranges::find(latest, feed.url, &Source::url) == latest.end();
            });
        }
        refreshing = false;
        PostMessageW(widget.load(), RefreshMessage, 0, 0);
        delay = config.refresh * 60000;
    }
    return 0;
}

constexpr int GridTop = 122;
constexpr int Margin = 16;
constexpr int ToolbarTop = 82;
constexpr int ToolbarHeight = 24;
struct HeaderLayout {
    RECT weather{}, clock{}, date{}, period{};
    int toolbarTop = ToolbarTop, gridTop = GridTop;
    int tabsTop = ToolbarTop, tabsHeight = ToolbarHeight, controlsHeight = ToolbarHeight;
};

HeaderLayout LayoutHeader(const Settings& config, int width) {
    HeaderLayout layout;
    const bool weather = config.weather.enabled;
    const auto lineHeight = [](int size) { return size * 3 / 2 + 2; };
    const int row = std::max({config.showClock ? lineHeight(config.clockSize) : 0,
        weather ? lineHeight(config.weather.size + 8) : 0, lineHeight(config.dateSize)});
    const int available = std::max(1, width - 2 * Margin);
    const int gap = width < 360 ? 6 : 8;
    // Reserve a single row: weather on the left, date in the middle and clock
    // on the right. Capped side columns always leave room for the editable date.
    const int clockWidth = config.showClock ? std::min(config.clockSize * 5 / 2 + 6, available * 28 / 100) : 0;
    const int weatherWidth = weather ? std::min(config.weather.size * 18 + 40, available * 27 / 100) : 0;
    layout.weather = {Margin, 8, Margin + weatherWidth, 8 + row};
    layout.clock = {width - Margin - clockWidth, 8, width - Margin, 8 + row};
    layout.date = {Margin + weatherWidth + (weather ? gap : 0), 8,
        layout.clock.left - (config.showClock ? gap : 0), 8 + row};
    const auto family = FamilyOf(config.theme);
    const int base = layout.date.bottom;
    // Keep the viewed period and all navigation/utility buttons on one row.
    // View tabs occupy their own row; two lines are available for long dates.
    layout.tabsTop = base + 10;
    layout.tabsHeight = family == VisualFamily::Dock ? 40 : family == VisualFamily::Original ? 24 : 30;
    layout.controlsHeight = family == VisualFamily::Original ? 24 : 28;
    const int rowTop = layout.tabsTop + layout.tabsHeight + 10;
    const int controlsWidth = width < 420 ? 140 : 186;
    layout.period = {Margin,rowTop,width-Margin-controlsWidth-8,rowTop+44};
    layout.toolbarTop = rowTop + (44-layout.controlsHeight)/2;
    layout.gridTop = rowTop + 56;
    return layout;
}

int PanelHeight(const Settings& config, int width, Mode mode = Mode::Compact) {
    // Keep room for six calendar rows and an agenda when header fonts grow.
    const auto family = FamilyOf(config.theme);
    const int body = family == VisualFamily::Google ? (mode == Mode::Year ? 472 : 388) :
        family == VisualFamily::Apple ? (mode == Mode::Year ? 492 : 412) :
        family != VisualFamily::Original ? (mode == Mode::Year ? 492 : 400) : 322;
    return std::max(config.height, LayoutHeader(config, width).gridTop + body) + (mode == Mode::Notes ? NotesFooterHeight : 0);
}
template<size_t N>
std::array<std::wstring, N> LocaleNames(LCTYPE first, const PCWSTR (&fallback)[N],
                                       PCWSTR locale = LOCALE_NAME_USER_DEFAULT) {
    std::array<std::wstring, N> names;
    for (size_t index = 0; index < N; ++index) {
        wchar_t text[128]{};
        if (GetLocaleInfoEx(locale, first + LCTYPE(index), text, int(std::size(text))) > 1)
            names[index] = text;
        else names[index] = fallback[index];
    }
    return names;
}

constexpr PCWSTR EnglishMonths[] = {L"January", L"February", L"March", L"April", L"May",
    L"June", L"July", L"August", L"September", L"October", L"November", L"December"};
constexpr PCWSTR EnglishWeekdays[] = {L"Mo", L"Tu", L"We", L"Th", L"Fr", L"Sa", L"Su"};
PCWSTR ModeName(Mode mode, bool shortName = false) {
    const PCWSTR names[] = {UiText(L"Compact", L"Compacta", L"Compact"), UiText(L"Month", L"Mes", L"Mois"),
        UiText(L"Week", L"Semana", L"Semaine"), UiText(L"Day", L"Día", L"Jour"), UiText(L"Year", L"Año", L"Année"), UiText(L"Notes", L"Notas", L"Notes")};
    const PCWSTR shortNames[] = {L"Cmp", UiText(L"Mth", L"Mes", L"M."), UiText(L"Wk", L"Sem", L"Sem"),
        UiText(L"Day", L"Día", L"Jr"), UiText(L"Yr", L"Año", L"An"), UiText(L"Notes", L"Notas", L"Notes")};
    return (shortName ? shortNames : names)[int(mode)];
}

struct ToolbarLayout {
    int tabsRight, top;
    int tabHeight = ToolbarHeight;
    RECT previous, today, next, refresh, lock;
    RECT Tab(int index) const {
        const int available = tabsRight - Margin;
        return {Margin + index * available / 6, top,
                Margin + (index + 1) * available / 6, top + tabHeight};
    }
};

ToolbarLayout LayoutToolbar(int width, int top = ToolbarTop) {
    const bool narrow = width < 420;
    const int arrowWidth = narrow ? 18 : 22;
    const int todayWidth = narrow ? 32 : 40;
    const int refreshWidth = narrow ? 22 : 26;
    const int lockWidth = narrow ? 44 : 70;
    const int right = width - Margin;
    int left = right - lockWidth - 6 - refreshWidth - 2 * arrowWidth - todayWidth;
    ToolbarLayout layout{};
    // Keep six readable tabs on their own row, including at the 300 px minimum.
    layout.top = top + 32;
    layout.tabsRight = right;
    auto take = [&](int size) {
        const RECT area{left, top, left + size, top + ToolbarHeight};
        left += size;
        return area;
    };
    layout.previous = take(arrowWidth);
    layout.today = take(todayWidth);
    layout.next = take(arrowWidth);
    layout.refresh = take(refreshWidth);
    left += 6;
    layout.lock = take(lockWidth);
    return layout;
}

ToolbarLayout LayoutToolbar(int width, const HeaderLayout& header, Theme theme) {
    auto shared = LayoutToolbar(width,header.toolbarTop);
    shared.top = header.tabsTop; shared.tabHeight = header.tabsHeight;
    for(auto* area : {&shared.previous,&shared.today,&shared.next,&shared.refresh,&shared.lock})
        area->bottom = area->top + header.controlsHeight;
    if(FamilyOf(theme)==VisualFamily::Google || FamilyOf(theme)==VisualFamily::Outlook) {
        const auto oldPrevious=shared.previous, oldToday=shared.today;
        shared.today={oldPrevious.left,oldToday.top,oldPrevious.left+oldToday.right-oldToday.left,oldToday.bottom};
        shared.previous={shared.today.right,oldPrevious.top,shared.today.right+oldPrevious.right-oldPrevious.left,oldPrevious.bottom};
    }
    return shared;
}

bool ToolbarContains(const ToolbarLayout& toolbar, POINT point) {
    for (const auto& area : {toolbar.previous, toolbar.today, toolbar.next, toolbar.refresh, toolbar.lock})
        if (PtInRect(&area, point)) return true;
    for (int index = 0; index < 6; ++index) {
        const auto area = toolbar.Tab(index);
        if (PtInRect(&area, point)) return true;
    }
    return false;
}

int CompactRowHeight(int height, int gridTop = GridTop) {
    // Preserve space for the selected day's title and at least one agenda item.
    return std::clamp((height - Margin - gridTop - 23 - 66) / 6, 14, 36);
}

struct CompactIndicatorLayout {
    int columns, rows, visible, hidden, badgeSlots;
};

CompactIndicatorLayout LayoutCompactIndicators(int width, int height, int count, int badgeWidth = 0, int numberHeight = 22) {
    const int columns = std::max(1, (width - 1) / 7);
    const int rows = std::max(1, (height - numberHeight) / 6);
    const int capacity = columns * rows;
    const int badgeSlots = count > capacity ? std::min(columns, std::max(1, (badgeWidth + 9) / 7)) : 0;
    const int visible = std::min(count, capacity - badgeSlots);
    return {columns, rows, visible, count - visible, badgeSlots};
}

struct View {
    Settings config{};
    sys_days selected = Today();
    year_month month = year_month_day(selected).year() / year_month_day(selected).month();
    int agendaOffset = 0;
    int agendaCount = 0;
    int agendaPage = 0;
    int agendaTop = 0;
    RECT agendaPrevious{}, agendaNext{}, agendaBounds{};
    Mode mode = Mode::Compact;
    int width = 390, height = 454;
    int dpi = 96;
    DWORD clockStamp = 0;
    bool positioned = false;
    bool interactionLocked = false;
    bool refreshAnimating = false;
    bool weatherHovered = false;
    std::optional<RECT> hovered;
    HWND notesEditor = nullptr;
    HFONT notesFont = nullptr;
    HBRUSH notesBrush = nullptr;
    std::wstring notes;
    bool notesLoaded = false, notesDirty = false, notesSaveFailed = false, notesLoadFailed = false;
    bool settingNotes = false;
    bool notesSurface = false, notesLimitReached = false;
    unsigned refreshFrame = 0;
    struct DayTarget { RECT area; sys_days day; };
    std::vector<DayTarget> dayTargets;
    struct EventTarget { RECT area; Event event; std::wstring source; };
    std::vector<EventTarget> eventTargets;
    std::optional<EventTarget> eventDetails;
    RECT detailsClose{}, detailsPrevious{}, detailsNext{}, detailsBounds{};
    int detailsOffset = 0, detailsMaximum = 0;
    int Scale(int value) const { return MulDiv(value, dpi, 96); }
    void CloseDetails() {
        eventDetails.reset();
        detailsOffset = detailsMaximum = 0;
        detailsClose = detailsPrevious = detailsNext = detailsBounds = {};
    }
    void Select(sys_days value) {
        hovered.reset();
        selected = value;
        year_month_day date(value);
        month = date.year() / date.month();
        agendaOffset = 0;
        dayTargets.clear();
        eventTargets.clear();
        CloseDetails();
    }
    void ChangeMode(Mode value) {
        hovered.reset();
        mode = value;
        agendaOffset = 0;
        dayTargets.clear();
        eventTargets.clear();
        CloseDetails();
    }
    void Navigate(int amount) {
        if (mode == Mode::Notes) return;
        if (mode == Mode::Week) Select(selected + days(amount * 7));
        else if (mode == Mode::Day) Select(selected + days(amount));
        else Select(sys_days((month + months(mode == Mode::Year ? amount * 12 : amount)) / 1));
    }
    bool ScrollAgenda(int amount) {
        if (!agendaPage || agendaCount <= agendaPage) return false;
        agendaOffset = std::clamp(agendaOffset + amount, 0, agendaCount - agendaPage);
        eventTargets.clear();
        return true;
    }
    void ScrollDetails(int amount) {
        detailsOffset = std::clamp(detailsOffset + amount, 0, detailsMaximum);
    }
};

RECT NotesTab(const View& view) {
    return LayoutToolbar(view.width, LayoutHeader(view.config, view.width), view.config.theme).Tab(5);
}

RECT NotesSaveButton(const View& view) {
    return {view.width - Margin - 76, view.height - Margin - 28, view.width - Margin, view.height - Margin};
}

RECT NotesEditorBounds(const View& view) {
    return {Margin + 10, LayoutHeader(view.config, view.width).gridTop + 40,
        view.width - Margin - 10, view.height - Margin - NotesFooterHeight - 12};
}

// Storage values use registry/INI backends with different text/size limits.
// Keep the notebook in an independent UTF-8 file, never in those values.
std::wstring NotesUserSid() {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) return {};
    DWORD size = 0;
    GetTokenInformation(token, TokenUser, nullptr, 0, &size);
    std::vector<BYTE> buffer(size);
    PWSTR sid = nullptr;
    if (size && GetTokenInformation(token, TokenUser, buffer.data(), size, &size))
        ConvertSidToStringSidW(reinterpret_cast<TOKEN_USER*>(buffer.data())->User.Sid, &sid);
    CloseHandle(token);
    if (!sid) return {};
    std::wstring result(sid);
    LocalFree(sid);
    return result;
}

std::wstring NotesPathForUser(std::wstring folder, const std::wstring& sid) {
    if (folder.empty() || sid.empty()) return {};
    if (folder.back() != L'\\') folder += L'\\';
    return folder + L"notebook-" + sid + L".txt";
}

std::wstring NotesPath() {
    std::wstring folder(32768, L'\0');
    const auto length = Wh_GetModStoragePath(folder.data(), folder.size());
    if (!length || length >= folder.size()) return {};
    folder.resize(length);
    return NotesPathForUser(std::move(folder), NotesUserSid());
}

bool NotesFileHasPrivateDacl(HANDLE file) {
    PSECURITY_DESCRIPTOR descriptor = nullptr;
    PACL acl = nullptr;
    if (GetSecurityInfo(file, SE_FILE_OBJECT, DACL_SECURITY_INFORMATION, nullptr, nullptr, &acl, nullptr, &descriptor) != ERROR_SUCCESS) return false;
    SECURITY_DESCRIPTOR_CONTROL control{};
    DWORD revision = 0;
    PSID user = nullptr;
    void* entry = nullptr;
    const auto sid = NotesUserSid();
    const bool ok = !sid.empty() && ConvertStringSidToSidW(sid.c_str(), &user) &&
        GetSecurityDescriptorControl(descriptor, &control, &revision) && (control & SE_DACL_PROTECTED) &&
        acl && acl->AceCount == 1 && GetAce(acl, 0, &entry) &&
        static_cast<ACE_HEADER*>(entry)->AceType == ACCESS_ALLOWED_ACE_TYPE &&
        EqualSid(user, &static_cast<ACCESS_ALLOWED_ACE*>(entry)->SidStart) &&
        (static_cast<ACCESS_ALLOWED_ACE*>(entry)->Mask & FILE_ALL_ACCESS) == FILE_ALL_ACCESS;
    if (user) LocalFree(user);
    LocalFree(descriptor);
    return ok;
}

bool ReadNotesFile(const std::wstring& path, std::wstring& text) {
    if (path.empty()) return false;
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE,
        nullptr, OPEN_EXISTING, FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        if (GetLastError() != ERROR_FILE_NOT_FOUND) return false;
        text.clear();
        return true;
    }
    LARGE_INTEGER size{};
    BY_HANDLE_FILE_INFORMATION info{};
    bool ok = GetFileInformationByHandle(file, &info) &&
        !(info.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) &&
        GetFileSizeEx(file, &size) && size.QuadPart >= 0 && size.QuadPart <= 4LL * NotesCharacterLimit + 3;
    std::string bytes(ok ? size_t(size.QuadPart) : 0, '\0');
    DWORD read = 0;
    if (ok && !bytes.empty()) ok = ReadFile(file, bytes.data(), DWORD(bytes.size()), &read, nullptr) && read == bytes.size();
    CloseHandle(file);
    if (!ok) return false;
    if (bytes.starts_with("\xEF\xBB\xBF")) bytes.erase(0, 3);
    if (bytes.find('\0') != std::string::npos) return false;
    const int count = bytes.empty() ? 0 : MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, bytes.data(), int(bytes.size()), nullptr, 0);
    if ((!bytes.empty() && !count) || count > NotesCharacterLimit) return false;
    std::wstring decoded(size_t(count), L'\0');
    if (count && MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, bytes.data(), int(bytes.size()), decoded.data(), count) != count) return false;
    text = std::move(decoded);
    return true;
}

bool WriteNotesFile(const std::wstring& path, const std::wstring& text) {
    if (path.empty() || text.size() > NotesCharacterLimit || text.find(L'\0') != std::wstring::npos) return false;
    const int count = text.empty() ? 0 : WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, text.data(), int(text.size()), nullptr, 0, nullptr, nullptr);
    if (!text.empty() && !count) return false;
    std::string bytes(size_t(count), '\0');
    if (count && WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, text.data(), int(text.size()), bytes.data(), count, nullptr, nullptr) != count) return false;
    const auto sid = NotesUserSid();
    if (sid.empty()) return false;
    // Protected DACL: no inherited permissions for other ordinary accounts.
    // This is access control, not encryption against administrators/backups.
    PSECURITY_DESCRIPTOR descriptor = nullptr;
    const auto dacl = L"D:P(A;;FA;;;" + sid + L")";
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(dacl.c_str(), SDDL_REVISION_1, &descriptor, nullptr)) return false;
    SECURITY_ATTRIBUTES security{sizeof(SECURITY_ATTRIBUTES), descriptor, FALSE};
    static std::atomic<unsigned long> sequence{0};
    const auto temporary = path + L".tmp-" + std::to_wstring(GetCurrentProcessId()) + L"-" +
        std::to_wstring(GetTickCount64()) + L"-" + std::to_wstring(++sequence);
    HANDLE file = CreateFileW(temporary.c_str(), GENERIC_WRITE, 0, &security, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
    LocalFree(descriptor);
    if (file == INVALID_HANDLE_VALUE) return false;
    DWORD written = 0;
    // Fail closed on file systems which cannot enforce the requested ACL.
    bool ok = NotesFileHasPrivateDacl(file);
    if (ok && !bytes.empty()) ok = WriteFile(file, bytes.data(), DWORD(bytes.size()), &written, nullptr) && written == bytes.size();
    if (ok) ok = FlushFileBuffers(file) != FALSE;
    if (!CloseHandle(file)) ok = false;
    // Never truncate the previous file: replace it only after a complete flush.
    if (ok) ok = MoveFileExW(temporary.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != FALSE;
    if (!ok) DeleteFileW(temporary.c_str());
    return ok;
}

void LoadNotes(View& view) {
    if (view.notesLoaded) return;
    std::wstring text;
    view.notesLoadFailed = !ReadNotesFile(NotesPath(), text);
    if (view.notesLoadFailed) return; // Never replace an unreadable notebook with an empty one.
    view.notes = std::move(text);
    view.notesLoaded = true;
    view.notesDirty = view.notesSaveFailed = false;
    if (view.notesEditor) {
        view.settingNotes = true;
        SetWindowTextW(view.notesEditor, view.notes.c_str());
        view.settingNotes = false;
        SendMessageW(view.notesEditor, EM_SETREADONLY, view.interactionLocked, 0);
    }
}

bool SaveNotes(HWND window, View& view) {
    if (window) KillTimer(window, NotesSaveTimerId);
    if (view.notesLoadFailed) {
        LoadNotes(view); // Manual Save retries a failed load without overwriting it.
        if (window) InvalidateRect(window, nullptr, FALSE);
        return !view.notesLoadFailed;
    }
    if (!view.notesDirty) return !view.notesSaveFailed;
    bool captured = true;
    if (view.notesEditor) {
        const int length = GetWindowTextLengthW(view.notesEditor);
        std::wstring text(size_t(length) + 1, L'\0');
        captured = length <= NotesCharacterLimit && GetWindowTextW(view.notesEditor, text.data(), length + 1) == length;
        if (captured) { text.resize(size_t(length)); view.notes = std::move(text); }
    }
    const bool saved = captured && WriteNotesFile(NotesPath(), view.notes);
    view.notesSaveFailed = !saved;
    if (saved) view.notesDirty = false;
    else if (window) SetTimer(window, NotesSaveTimerId, 5000, nullptr);
    if (window) InvalidateRect(window, nullptr, FALSE);
    return saved;
}

void ReadNotesEditor(HWND window, View& view) {
    if (!view.notesEditor || view.settingNotes || view.notesLoadFailed) return;
    // EN_CHANGE only schedules a save. Copy the full text once at save time.
    view.notesDirty = true;
    view.notesLimitReached = false;
    if (!SetTimer(window, NotesSaveTimerId, 500, nullptr)) SaveNotes(window, view);
    InvalidateRect(window, nullptr, FALSE);
}

LRESULT CALLBACK NotesEditProc(HWND editor, UINT message, WPARAM wParam, LPARAM lParam, UINT_PTR id, DWORD_PTR data) {
    auto* view = reinterpret_cast<View*>(data);
    if (message == WM_CHAR && (wParam == 1 || wParam == 19) && (GetKeyState(VK_CONTROL) & 0x8000)) return 0;
    if (view && message == WM_KEYDOWN && (GetKeyState(VK_CONTROL) & 0x8000)) {
        if (wParam == 'A') { SendMessageW(editor, EM_SETSEL, 0, -1); return 0; }
        if (wParam == 'S') { SaveNotes(GetParent(editor), *view); return 0; }
    }
    if (message == WM_DESTROY && view) SaveNotes(GetParent(editor), *view);
    if (message == WM_NCDESTROY) {
        if (view) view->notesEditor = nullptr;
        RemoveWindowSubclass(editor, NotesEditProc, id);
    }
    return DefSubclassProc(editor, message, wParam, lParam);
}

void SyncNotesEditor(HWND window, View& view) {
    const bool active = view.mode == Mode::Notes;
    if (!active && !view.notesSurface) return;
    if (!active) {
        SaveNotes(window, view);
        if(GetFocus()==view.notesEditor) SetFocus(nullptr);
        if (view.notesEditor) ShowWindow(view.notesEditor, SW_HIDE);
        SetWindowLongPtrW(window, GWL_STYLE, GetWindowLongPtrW(window, GWL_STYLE) & ~WS_CLIPCHILDREN);
        // Reset constant-alpha redirection before returning to per-pixel ULW.
        SetWindowLongPtrW(window,GWL_EXSTYLE,GetWindowLongPtrW(window,GWL_EXSTYLE)&~WS_EX_LAYERED);
        SetWindowLongPtrW(window, GWL_EXSTYLE, GetWindowLongPtrW(window, GWL_EXSTYLE) | WS_EX_LAYERED | WS_EX_NOACTIVATE);
        view.notesSurface = false;
        SetWindowPos(window,nullptr,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE|SWP_FRAMECHANGED);
        return;
    }
    LoadNotes(view);
    // A native EDIT provides IME, selection, clipboard, undo, keyboard navigation
    // and scrolling. Per-pixel layered windows cannot reliably host that child;
    // only the notebook uses an opaque, activatable surface. Calendar views
    // restore their saved transparency and no-activation behavior when selected.
    const bool switching = !view.notesSurface ||
        bool(GetWindowLongPtrW(window,GWL_EXSTYLE)&WS_EX_LAYERED)!=(GlobalOpacity(view.config)<255);
    SetWindowLongPtrW(window, GWL_EXSTYLE, GetWindowLongPtrW(window, GWL_EXSTYLE) & ~(WS_EX_LAYERED | WS_EX_NOACTIVATE));
    if(GlobalOpacity(view.config)<255) {
        SetWindowLongPtrW(window,GWL_EXSTYLE,GetWindowLongPtrW(window,GWL_EXSTYLE)|WS_EX_LAYERED);
        SetLayeredWindowAttributes(window,0,GlobalOpacity(view.config),LWA_ALPHA);
    }
    view.notesSurface = true;
    SetWindowLongPtrW(window, GWL_STYLE, GetWindowLongPtrW(window, GWL_STYLE) | WS_CLIPCHILDREN);
    if(switching) SetWindowPos(window,nullptr,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE|SWP_FRAMECHANGED);
    if (!view.notesEditor) {
        view.settingNotes = true;
        view.notesEditor = CreateWindowExW(0, L"EDIT", view.notes.c_str(),
            WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_WANTRETURN,
            0, 0, 1, 1, window, nullptr, reinterpret_cast<HINSTANCE>(GetWindowLongPtrW(window, GWLP_HINSTANCE)), nullptr);
        if (view.notesEditor) {
            SendMessageW(view.notesEditor, EM_SETLIMITTEXT, NotesCharacterLimit, 0);
            if (!SetWindowSubclass(view.notesEditor, NotesEditProc, 1, reinterpret_cast<DWORD_PTR>(&view))) {
                DestroyWindow(view.notesEditor);
                view.notesEditor = nullptr;
            }
        }
        view.settingNotes = false;
    }
    if (view.notesEditor) {
        SendMessageW(view.notesEditor, EM_SETREADONLY, view.interactionLocked || view.notesLoadFailed, 0);
        const auto bounds = NotesEditorBounds(view);
        SetWindowPos(view.notesEditor, nullptr, view.Scale(bounds.left), view.Scale(bounds.top),
            view.Scale(std::max(1L, bounds.right - bounds.left)), view.Scale(std::max(1L, bounds.bottom - bounds.top)),
            SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW);
        HFONT font = CreateFontW(-view.Scale(14), 0, 0, 0, FW_NORMAL, 0, 0, 0,
            DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY, 0, L"Segoe UI");
        if (font) {
            SendMessageW(view.notesEditor, WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
            if (view.notesFont) DeleteObject(view.notesFont);
            view.notesFont = font;
        }
        if (view.notesBrush) DeleteObject(view.notesBrush);
        view.notesBrush = CreateSolidBrush(PaletteFor(view.config).chrome);
        InvalidateRect(view.notesEditor, nullptr, TRUE);
    }
}

std::optional<RECT> InteractiveArea(const View& view, POINT point) {
    const auto header = LayoutHeader(view.config, view.width);
    const auto toolbar = LayoutToolbar(view.width, header, view.config.theme);
    if (PtInRect(&toolbar.lock, point)) return toolbar.lock;
    if (view.interactionLocked) return {};
    if (view.eventDetails && point.y >= header.gridTop) {
        for (const auto& area : {view.detailsClose, view.detailsPrevious, view.detailsNext})
            if (PtInRect(&area, point)) return area;
        return {};
    }
    const auto notesTab = NotesTab(view), save = NotesSaveButton(view);
    if (PtInRect(&notesTab, point)) return notesTab;
    if (view.mode == Mode::Notes && PtInRect(&save, point)) return save;
    if (view.config.weather.enabled && PtInRect(&header.weather, point)) return header.weather;
    for (int index = 0; index < 6; ++index) {
        const auto area = toolbar.Tab(index);
        if (PtInRect(&area, point)) return area;
    }
    if (PtInRect(&toolbar.refresh, point)) return toolbar.refresh;
    if (view.mode == Mode::Notes) return {};
    for (const auto& area : {toolbar.previous, toolbar.today, toolbar.next, view.agendaPrevious, view.agendaNext})
        if (PtInRect(&area, point)) return area;
    for (const auto& target : view.eventTargets) if (PtInRect(&target.area, point)) return target.area;
    for (const auto& target : view.dayTargets) if (PtInRect(&target.area, point)) return target.area;
    return {};
}

void SyncRefreshAnimation(HWND window, View& view) {
    const bool active = refreshing.load();
    if (active == view.refreshAnimating) return;
    view.refreshFrame = 0;
    if (active) {
        view.refreshAnimating = SetTimer(window, RefreshAnimationTimerId, RefreshAnimationInterval, nullptr) != 0;
    } else {
        KillTimer(window, RefreshAnimationTimerId);
        view.refreshAnimating = false;
    }
}

void DrawRefreshIcon(HDC dc, HDC mask, const RECT& area, COLORREF color, HFONT font, unsigned frame) {
    const double angle = double(frame % RefreshAnimationFrames) * 6.283185307179586 / RefreshAnimationFrames;
    const FLOAT cosine = FLOAT(std::cos(angle)), sine = FLOAT(std::sin(angle));
    const FLOAT centerX = FLOAT(area.left + area.right) / 2;
    const FLOAT centerY = FLOAT(area.top + area.bottom) / 2;
    const XFORM rotation{cosine, sine, -sine, cosine,
        centerX - cosine * centerX + sine * centerY,
        centerY - sine * centerX - cosine * centerY};
    auto draw = [&](HDC target, COLORREF foreground) {
        if (!target) return;
        const int saved = SaveDC(target);
        if (!saved) return;
        IntersectClipRect(target, area.left, area.top, area.right, area.bottom);
        SetGraphicsMode(target, GM_ADVANCED);
        SetWorldTransform(target, &rotation);
        SetBkMode(target, TRANSPARENT);
        SetTextColor(target, foreground);
        SelectObject(target, font);
        RECT rect = area;
        DrawTextW(target, L"↻", 1, &rect, DT_SINGLELINE | DT_CENTER | DT_VCENTER | DT_NOPREFIX);
        RestoreDC(target, saved);
    };
    draw(dc, color);
    draw(mask, RGB(255, 255, 255));
}

DWORD ClockStamp(const SYSTEMTIME& local) {
    return (DWORD(local.wDay) * 24 + local.wHour) * 60 + local.wMinute;
}

std::wstring LocalizedTime(const SYSTEMTIME& local, bool showSeconds = false) {
    wchar_t clock[48]{};
    if (displayLanguage != Language::Automatic &&
        GetTimeFormatEx(CalendarLocale(), showSeconds ? 0 : TIME_NOSECONDS, &local, nullptr,
                        clock, int(std::size(clock))) > 1) return clock;
    if (showSeconds) swprintf(clock, std::size(clock), L"%02u:%02u:%02u", unsigned(local.wHour), unsigned(local.wMinute), unsigned(local.wSecond));
    else swprintf(clock, std::size(clock), L"%02u:%02u", unsigned(local.wHour), unsigned(local.wMinute));
    return clock;
}

std::wstring HeaderClock(const SYSTEMTIME& local) { return LocalizedTime(local); }

std::wstring HeaderDate(const SYSTEMTIME& local, const Settings& config,
                        PCWSTR locale = nullptr) {
    if (!locale) locale = CalendarLocale(config.language);
    wchar_t buffer[512]{};
    if (config.language != Language::Automatic && config.dateFormat == L"dddd, d MMMM yyyy" &&
        GetDateFormatEx(locale, DATE_LONGDATE, &local, nullptr, buffer, int(std::size(buffer)), nullptr)) return buffer;
    if (GetDateFormatEx(locale, 0, &local, config.dateFormat.c_str(), buffer, int(std::size(buffer)), nullptr)) return buffer;
    if (GetDateFormatEx(locale, 0, &local, L"dddd, d MMMM yyyy", buffer, int(std::size(buffer)), nullptr)) return buffer;
    swprintf(buffer, std::size(buffer), L"%02u/%02u/%04u", unsigned(local.wDay), unsigned(local.wMonth), unsigned(local.wYear));
    return buffer;
}

HFONT CreateHeaderFont(HDC dc, std::wstring_view caption, int pixelWidth, int dpi,
                        int preferred = 24, int weight = FW_SEMIBOLD, PCWSTR family = L"Segoe UI",
                        int pixelHeight = INT_MAX, int minimum = 8) {
    for (int size = preferred; size >= minimum; --size) {
        HFONT font = CreateFontW(-MulDiv(size, dpi, 96), 0, 0, 0, weight, 0, 0, 0,
            DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY, 0, family);
        if (!font) continue;
        const auto previous = SelectObject(dc, font);
        SIZE extent{};
        const bool measured = GetTextExtentPoint32W(dc, caption.data(), int(caption.size()), &extent);
        SelectObject(dc, previous);
        if ((measured && extent.cx <= pixelWidth && extent.cy <= pixelHeight) || size == minimum) return font;
        DeleteObject(font);
    }
    return nullptr;
}

struct EventCellLayout {
    int visible, hidden;
    bool counterOnOwnRow;
};

EventCellLayout LayoutEventCell(int count, int stored, bool counterFitsHeader) {
    int visible = std::min(count, stored);
    const bool counterOnOwnRow = count > visible && !counterFitsHeader && visible > 0;
    if (counterOnOwnRow) --visible;
    return {visible, count - visible, counterOnOwnRow};
}

std::wstring CalendarDateText(sys_days day, DWORD flags, PCWSTR locale = nullptr,
                              PCWSTR picture = nullptr) {
    if (!locale) locale = CalendarLocale();
    const year_month_day date(day);
    SYSTEMTIME value{WORD(int(date.year())), WORD(unsigned(date.month())), 0, WORD(unsigned(date.day()))};
    wchar_t buffer[256]{};
    wchar_t monthDay[128]{};
    if (flags == DATE_MONTHDAY && !picture && GetLocaleInfoEx(locale, LOCALE_SMONTHDAY, monthDay, int(std::size(monthDay)))) {
        picture = monthDay;
        flags = 0;
    }
    if (GetDateFormatEx(locale, flags, &value, picture, buffer, int(std::size(buffer)), nullptr) > 1) return buffer;
    wchar_t fallback[32]{};
    swprintf(fallback, std::size(fallback), L"%04d-%02u-%02u", int(date.year()), unsigned(date.month()), unsigned(date.day()));
    return fallback;
}

std::wstring PeriodCaption(const View& view, PCWSTR locale = nullptr) {
    if (view.mode == Mode::Notes) {
        const LanguageScope language(view.config.language);
        return ModeName(Mode::Notes);
    }
    if (!locale) locale = CalendarLocale(view.config.language);
    if (view.mode == Mode::Year) return CalendarDateText(sys_days(view.month / 1), 0, locale, L"yyyy");
    if (view.mode == Mode::Day) return CalendarDateText(view.selected, DATE_LONGDATE, locale);
    if (view.mode == Mode::Week) {
        const auto start = WeekBeginning(view.selected, FirstWeekday(view.config));
        const auto end = start + days{6};
        const DWORD flags = year_month_day(start).year() == year_month_day(end).year() ? DATE_MONTHDAY : DATE_SHORTDATE;
        return CalendarDateText(start, flags, locale) + L" – " + CalendarDateText(end, flags, locale);
    }
    return CalendarDateText(sys_days(view.month / 1), DATE_YEARMONTH, locale);
}

std::wstring EventDetailText(const Event& event, std::wstring_view source) {
    auto dateText = [](sys_days day) { return CalendarDateText(day, DATE_LONGDATE); };
    auto timeText = [](int minute, int second) {
        SYSTEMTIME value{};
        value.wHour = WORD(minute / 60); value.wMinute = WORD(minute % 60); value.wSecond = WORD(second);
        return LocalizedTime(value, second != 0);
    };
    auto text = (event.details && !event.details->title->empty() ? *event.details->title : EventCaption(event)) +
        L"\n\n" + dateText(event.start);
    if (event.minute < 0) {
        if (event.end > event.start + days{1}) text += L" – " + dateText(event.end - days{1});
        text += std::wstring(L"\n") + UiText(L"All day", L"Todo el día", L"Toute la journée");
    } else {
        text += L"\n" + timeText(event.minute, event.second);
        const auto start = sys_seconds(event.start) + minutes(event.minute) + seconds(event.second);
        if (event.endTime > start) {
            const auto endDay = floor<days>(event.endTime);
            const auto time = event.endTime - endDay;
            const auto minute = duration_cast<minutes>(time);
            text += L" – ";
            if (endDay != event.start) text += dateText(endDay) + L" ";
            text += timeText(int(minute.count()), int((time - minute).count()));
        }
        text += std::wstring(L"\n") + UiText(L"Local time", L"Hora local", L"Heure locale");
    }
    text += std::wstring(L"\n\n") + UiText(L"Calendar: ", L"Calendario: ", L"Calendrier : ") + std::wstring(source);
    if (event.details) {
        if (!event.details->location->empty())
            text += std::wstring(L"\n\n") + UiText(L"Location\n", L"Ubicación\n", L"Lieu\n") + *event.details->location;
        if (!event.details->url->empty())
            text += std::wstring(L"\n\n") + UiText(L"Link\n", L"Enlace\n", L"Lien\n") + *event.details->url;
        if (!event.details->description->empty())
            text += std::wstring(L"\n\n") + UiText(L"Notes\n", L"Notas\n", L"Notes\n") + *event.details->description;
    }
    return text;
}

// Measure explicit lines as well as wrapping long words/URLs. Never ellipsize
// notes, and never split a UTF-16 surrogate pair at a wrapping boundary.
std::vector<std::wstring> WrapDetailText(HDC dc, std::wstring_view text, int width) {
    std::vector<std::wstring> lines;
    std::wstring expanded;
    for (wchar_t ch : text) {
        if (ch == L'\t') expanded += L"    ";
        else expanded += ch;
    }
    text = expanded;
    while (!text.empty()) {
        const auto newline = text.find(L'\n');
        auto paragraph = text.substr(0, newline);
        if (paragraph.ends_with(L"\r")) paragraph.remove_suffix(1);
        if (paragraph.empty()) lines.emplace_back();
        while (!paragraph.empty()) {
            int fit = 0;
            SIZE measured{};
            GetTextExtentExPointW(dc, paragraph.data(), int(paragraph.size()), std::max(1, width), &fit, nullptr, &measured);
            size_t count = std::min(paragraph.size(), size_t(std::max(1, fit)));
            if (count < paragraph.size()) {
                const auto space = paragraph.substr(0, count).find_last_of(L" \t");
                if (space != paragraph.npos && space > 0) count = space + 1;
                if (count && paragraph[count - 1] >= 0xD800 && paragraph[count - 1] <= 0xDBFF) {
                    if (count > 1) --count;
                    else if (paragraph.size() > 1) ++count;
                }
            }
            lines.emplace_back(paragraph.substr(0, count));
            paragraph.remove_prefix(count);
        }
        if (newline == text.npos) break;
        text.remove_prefix(newline + 1);
        if (text.empty()) lines.emplace_back();
    }
    return lines;
}

RECT ClampPanel(RECT work, POINT point, int width, int height) {
    const int x = std::clamp(int(point.x), int(work.left), std::max(int(work.left), int(work.right) - width));
    const int y = std::clamp(int(point.y), int(work.top), std::max(int(work.top), int(work.bottom) - height));
    return {x, y, x + width, y + height};
}

void SavePosition(HWND window) {
    RECT rect{};
    if (!GetWindowRect(window, &rect) || IsIconic(window)) return;
    if (Wh_SetIntValue(L"positionX", rect.left) && Wh_SetIntValue(L"positionY", rect.top))
        Wh_SetIntValue(L"positionSaved", 1);
}

void ApplyAppearance(HWND window, View& view) {
    POINT remembered{};
    const bool restore = !view.positioned && Wh_GetIntValue(L"positionSaved", 0) != 0;
    if (restore) remembered = {Wh_GetIntValue(L"positionX", 0), Wh_GetIntValue(L"positionY", 0)};
    HMONITOR monitor = view.positioned ? MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST)
                                       : restore ? MonitorFromPoint(remembered, MONITOR_DEFAULTTONEAREST)
                                                 : MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO info{};
    info.cbSize = sizeof(info);
    if (!GetMonitorInfoW(monitor, &info)) return;
    auto area = info.rcWork;
    RECT position{};
    GetWindowRect(window, &position);
    view.width = std::min(view.config.width, MulDiv(area.right - area.left, 96, view.dpi));
    view.height = std::min(PanelHeight(view.config, view.width, view.mode), MulDiv(area.bottom - area.top, 96, view.dpi));
    int width = view.Scale(view.width), height = view.Scale(view.height);
    const POINT desired{view.positioned ? position.left : restore ? remembered.x : area.right - width - view.Scale(24),
                        view.positioned ? position.top : restore ? remembered.y : area.top + view.Scale(24)};
    const auto fitted = ClampPanel(area, desired, width, height);
    view.positioned = true; // Set before moving: a different monitor may send WM_DPICHANGED.
    const int layoutDpi = view.dpi;
    SetWindowPos(window, HWND_BOTTOM, fitted.left, fitted.top, width, height, SWP_NOACTIVATE);
    if (view.dpi != layoutDpi) return; // WM_DPICHANGED already applied the new size and region.
    HRGN region = CreateRoundRectRgn(0, 0, width + 1, height + 1,
                                    view.Scale(24), view.Scale(24));
    if (region && !SetWindowRgn(window, region, TRUE)) DeleteObject(region);
    SyncNotesEditor(window, view);
    InvalidateRect(window, nullptr, FALSE);
}

struct Surface {
    HDC dc;
    HBITMAP bitmap = nullptr;
    HGDIOBJ previous = nullptr;
    DWORD* pixels = nullptr;

    Surface(HDC target, int width, int height)
        : dc(width > 0 && height > 0 ? CreateCompatibleDC(target) : nullptr) {
        if (!dc) return;
        BITMAPINFO info{};
        info.bmiHeader.biSize = sizeof(info.bmiHeader);
        info.bmiHeader.biWidth = width;
        info.bmiHeader.biHeight = -height;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        info.bmiHeader.biCompression = BI_RGB;
        void* data = nullptr;
        bitmap = CreateDIBSection(target, &info, DIB_RGB_COLORS, &data, nullptr, 0);
        if (bitmap) {
            previous = SelectObject(dc, bitmap);
            if (previous) pixels = static_cast<DWORD*>(data);
        }
    }
    ~Surface() {
        if (previous) SelectObject(dc, previous);
        if (bitmap) DeleteObject(bitmap);
        if (dc) DeleteDC(dc);
    }
    Surface(const Surface&) = delete;
    Surface& operator=(const Surface&) = delete;
};

// Every background fill in a surface is mixed against the same underlay.
// Nested cards therefore keep the chosen opacity rather than accumulating it;
// text and event marks are painted independently at full foreground opacity.
struct BackgroundOpacity {
    RECT bounds{};
    int percent=100, stride=0;
    std::vector<DWORD> colors, coverage;
    BackgroundOpacity(Surface& canvas, Surface& mask, const RECT& requested, int width, int height, int value)
        : percent(std::clamp(value,0,100)), stride(width) {
        if(percent==100) return;
        const RECT image{0,0,width,height};
        if(!IntersectRect(&bounds,&requested,&image)) return;
        const int rowWidth=bounds.right-bounds.left;
        colors.resize(size_t(rowWidth)*(bounds.bottom-bounds.top));
        if(mask.pixels) coverage.resize(colors.size());
        GdiFlush();
        for(int y=bounds.top;y<bounds.bottom;++y) {
            const auto offset=size_t(y-bounds.top)*rowWidth;
            std::copy_n(canvas.pixels+size_t(y)*stride+bounds.left,rowWidth,colors.data()+offset);
            if(mask.pixels) std::copy_n(mask.pixels+size_t(y)*stride+bounds.left,rowWidth,coverage.data()+offset);
        }
    }
    COLORREF Visible(COLORREF color, int x, int y) const {
        if(colors.empty()) return color;
        x=std::clamp(x,int(bounds.left),int(bounds.right)-1);
        y=std::clamp(y,int(bounds.top),int(bounds.bottom)-1);
        const DWORD pixel=colors[size_t(y-bounds.top)*(bounds.right-bounds.left)+x-bounds.left];
        return MixColor(RGB((pixel>>16)&255,(pixel>>8)&255,pixel&255),color,percent);
    }
    void Apply(Surface& canvas, Surface& mask, const RECT& rect, HRGN rounded) const {
        if(colors.empty()) return;
        GdiFlush();
        auto blendRect=[&](const RECT& part) {
            RECT clipped{};
            if(!IntersectRect(&clipped,&part,&bounds)) return;
            for(int y=clipped.top;y<clipped.bottom;++y) for(int x=clipped.left;x<clipped.right;++x) {
                const auto index=size_t(y)*stride+x;
                const auto saved=size_t(y-bounds.top)*(bounds.right-bounds.left)+x-bounds.left;
                const DWORD base=colors[saved], color=canvas.pixels[index];
                const auto mix=[&](int shift) {return (((base>>shift)&255)*(100-percent)+((color>>shift)&255)*percent+50)/100;};
                canvas.pixels[index]=(mix(16)<<16)|(mix(8)<<8)|mix(0);
                if(mask.pixels) {
                    const DWORD alpha=((coverage[saved]&255)*(100-percent)+255*percent+50)/100;
                    mask.pixels[index]=alpha*0x010101;
                }
            }
        };
        if(!rounded) {blendRect(rect);return;}
        const DWORD length=GetRegionData(rounded,0,nullptr);
        if(!length) return;
        std::vector<BYTE> storage(length);
        auto* data=reinterpret_cast<RGNDATA*>(storage.data());
        if(GetRegionData(rounded,length,data)) {
            const auto* parts=reinterpret_cast<const RECT*>(data->Buffer);
            for(DWORD index=0;index<data->rdh.nCount;++index) blendRect(parts[index]);
        }
    }
};

void CompositeLayer(DWORD* pixels, const DWORD* mask, size_t count,
                    COLORREF background, BYTE opacity) {
    for (size_t index = 0; index < count; ++index) {
        DWORD pixel = pixels[index];
        // The mask is white wherever foreground is opaque and gray at text edges.
        int uncovered = 255 - int(mask ? mask[index] & 255 : 0);
        int removed = (uncovered * (255 - opacity) + 127) / 255;
        int alpha = 255 - removed;
        auto channel = [removed, alpha](int composite, int base) {
            return DWORD(std::clamp(composite - (base * removed + 127) / 255, 0, alpha));
        };
        pixels[index] = (DWORD(alpha) << 24) |
            (channel((pixel >> 16) & 255, GetRValue(background)) << 16) |
            (channel((pixel >> 8) & 255, GetGValue(background)) << 8) |
            channel(pixel & 255, GetBValue(background));
    }
}

// DrawText centers the font's advance box, whose baseline/descent need not be
// centered on the visible digit. Use the actual glyph ink to align the ring,
// including two-digit dates and fonts fitted for the annual mini-calendars.
RECT DayNumberInkBounds(HDC dc, HFONT font, std::wstring_view text, const RECT& box) {
    const auto previous = SelectObject(dc, font);
    TEXTMETRICW metrics{}; SIZE size{};
    if (!GetTextMetricsW(dc, &metrics) || !GetTextExtentPoint32W(dc, text.data(), int(text.size()), &size)) {
        SelectObject(dc, previous); return box;
    }
    const int originX = box.left + (box.right - box.left - size.cx) / 2;
    const int baseline = box.top + (box.bottom - box.top - metrics.tmHeight) / 2 + metrics.tmAscent;
    RECT ink{LONG_MAX, LONG_MAX, LONG_MIN, LONG_MIN};
    const MAT2 matrix{{0,1},{0,0},{0,0},{0,1}};
    int advance = 0;
    for (wchar_t ch : text) {
        GLYPHMETRICS glyph{};
        if (GetGlyphOutlineW(dc, ch, GGO_METRICS, &glyph, 0, nullptr, &matrix) == GDI_ERROR) {
            SelectObject(dc, previous); return box;
        }
        const LONG left = originX + advance + glyph.gmptGlyphOrigin.x;
        const LONG top = baseline - glyph.gmptGlyphOrigin.y;
        ink.left = std::min(ink.left, left); ink.top = std::min(ink.top, top);
        ink.right = std::max(ink.right, left + LONG(glyph.gmBlackBoxX));
        ink.bottom = std::max(ink.bottom, top + LONG(glyph.gmBlackBoxY));
        advance += glyph.gmCellIncX;
    }
    SelectObject(dc, previous);
    return ink.left <= ink.right ? ink : box;
}

COLORREF DayRingColor(const Settings& config, sys_days day, bool official, COLORREF background) {
    const auto palette=PaletteFor(config);
    const bool holiday=official || (config.markSundays && weekday(day)==Sunday);
    return ReadableColor(holiday ? palette.holiday : palette.accent,background,3.0);
}

COLORREF DayNumberColor(sys_days day, bool official, bool markSundays,
                        COLORREF holiday, COLORREF normal) {
    return official || (markSundays && weekday(day)==Sunday) ? holiday : normal;
}

HFONT CreatePeriodFont(HDC dc, std::wstring_view text, const RECT& bounds, int dpi,
                        int preferred, int weight, PCWSTR family) {
    for(bool wrap : {false,true}) {
    for(int size=preferred;size>=8;--size) {
        HFONT font=CreateFontW(-MulDiv(size,dpi,96),0,0,0,weight,0,0,0,DEFAULT_CHARSET,0,0,ANTIALIASED_QUALITY,0,family);
        if(!font) continue;
        const auto previous=SelectObject(dc,font);
        RECT measured{0,0,bounds.right-bounds.left,0};
        DrawTextW(dc,text.data(),int(text.size()),&measured,DT_CALCRECT|(wrap ? DT_WORDBREAK : DT_SINGLELINE)|DT_NOPREFIX);
        SelectObject(dc,previous);
        if((measured.right<=bounds.right-bounds.left && measured.bottom<=bounds.bottom-bounds.top) || (wrap && size==8)) return font;
        DeleteObject(font);
    }
    }
    return nullptr;
}

void Paint(HWND window, View& view) {
    const LanguageScope language(view.config.language);
    const auto MonthNames = LocaleNames(LOCALE_SMONTHNAME1, EnglishMonths, CalendarLocale());
    // Windows names start at Monday; rotate only when painting the chosen week start.
    const auto WeekdayNames = LocaleNames(LOCALE_SSHORTESTDAYNAME1, EnglishWeekdays, CalendarLocale());
    PAINTSTRUCT paint{};
    HDC destination = BeginPaint(window, &paint);
    RECT area{};
    GetClientRect(window, &area);
    if (area.right <= 0 || area.bottom <= 0) { EndPaint(window, &paint); return; }
    const BYTE opacity = EffectiveOpacity(view.config);
    const bool backgroundOnly = !view.notesSurface && view.config.transparentBackground && opacity < 255;
    Surface canvas(destination, area.right, area.bottom);
    Surface mask(destination, backgroundOnly ? area.right : 0, backgroundOnly ? area.bottom : 0);
    if (!canvas.pixels || (backgroundOnly && !mask.pixels)) {
        EndPaint(window, &paint);
        return;
    }
    HDC dc = canvas.dc;
    HDC maskDc = backgroundOnly ? mask.dc : nullptr;
    auto scale = [&](int value) { return view.Scale(value); };
    int width = view.width, height = view.height;
    const auto header = LayoutHeader(view.config, width);
    const int gridTop = header.gridTop;
    const BackgroundOpacity* currentBackground=nullptr;
    auto fill = [&](int x, int y, int w, int h, COLORREF color, int rounding = 0, bool content = true, bool translucent = false) {
        if(translucent && currentBackground && currentBackground->percent==0) return;
        RECT rect{scale(x), scale(y), scale(x + w), scale(y + h)};
        HBRUSH brush = CreateSolidBrush(color);
        HRGN rounded = rounding > 0 ? CreateRoundRectRgn(rect.left, rect.top, rect.right,
            rect.bottom, scale(rounding), scale(rounding)) : nullptr;
        if (rounded) {
            FillRgn(dc, rounded, brush);
            if (maskDc && content) FillRgn(maskDc, rounded, static_cast<HBRUSH>(GetStockObject(WHITE_BRUSH)));
        } else {
            FillRect(dc, &rect, brush);
            if (maskDc && content) FillRect(maskDc, &rect, static_cast<HBRUSH>(GetStockObject(WHITE_BRUSH)));
        }
        if(translucent && currentBackground) currentBackground->Apply(canvas,mask,rect,rounded);
        if(rounded) DeleteObject(rounded);
        DeleteObject(brush);
    };
    auto panelFill=[&](int x,int y,int w,int h,COLORREF color,int rounding=0) {fill(x,y,w,h,color,rounding,true,true);};
    auto pixelRect=[&](const RECT& r) {return RECT{scale(r.left),scale(r.top),scale(r.right),scale(r.bottom)};};
    SetBkMode(dc, TRANSPARENT);
    if (maskDc) {
        SetBkMode(maskDc, TRANSPARENT);
        SetTextColor(maskDc, RGB(255, 255, 255));
        FillRect(maskDc, &area, static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));
    }
    const auto family = FamilyOf(view.config.theme);
    const bool google = family == VisualFamily::Google, apple = family == VisualFamily::Apple;
    const bool acrylic = family == VisualFamily::Acrylic, dock = family == VisualFamily::Dock;
    const bool xp = family == VisualFamily::ClassicXP, rose = family == VisualFamily::RosePine;
    const bool outlook = family == VisualFamily::Outlook;
    PCWSTR uiFont = xp ? L"Tahoma" : rose ? L"Consolas" : L"Segoe UI";
    HFONT normal = CreateFontW(-scale(google ? 13 : apple ? 15 : 14), 0, 0, 0, FW_NORMAL, 0, 0, 0,
        DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY, 0, uiFont);
    HFONT small = CreateFontW(-scale(google ? 11 : 12), 0, 0, 0, FW_NORMAL, 0, 0, 0,
        DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY, 0, uiFont);
    HFONT heading = CreateFontW(-scale(22), 0, 0, 0, FW_SEMIBOLD, 0, 0, 0,
        DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY, 0, uiFont);
    HFONT tiny = CreateFontW(-scale(10), 0, 0, 0, FW_NORMAL, 0, 0, 0,
        DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY, 0, uiFont);
    HFONT counterSmall = CreateFontW(-scale(7), 0, 0, 0, FW_NORMAL, 0, 0, 0,
        DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY, 0, uiFont);
    HGDIOBJ oldFont = SelectObject(dc, normal);
    HGDIOBJ oldMaskFont = maskDc ? SelectObject(maskDc, normal) : nullptr;
    auto label = [&](std::wstring_view text, int x, int y, int w, int h,
                     COLORREF color, HFONT font, bool center = false, bool right = false) {
        RECT rect{scale(x), scale(y), scale(x + w), scale(y + h)};
        SelectObject(dc, font);
        SetTextColor(dc, color);
        UINT format = DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX |
                      (center ? DT_CENTER : right ? DT_RIGHT : DT_LEFT);
        DrawTextW(dc, text.data(), int(text.size()), &rect, format);
        if (maskDc) {
            SelectObject(maskDc, font);
            DrawTextW(maskDc, text.data(), int(text.size()), &rect, format);
        }
    };
    const auto palette = PaletteFor(view.config);
    const auto background = palette.background, foreground = palette.text;
    const auto accent = palette.accent, holidayColor = palette.holiday;
    const auto muted = palette.muted;
    const bool customBoxes = Color(view.config.boxColor,CLR_INVALID) != CLR_INVALID;
    const bool customTabs = Color(view.config.tabColor,CLR_INVALID) != CLR_INVALID;
    const bool customWeekend = Color(view.config.weekendColor,CLR_INVALID) != CLR_INVALID;
    const bool customAgenda = Color(view.config.agendaColor,CLR_INVALID) != CLR_INVALID;
    const auto today = Today();
    const bool original = view.config.theme == Theme::Original;
    const bool styled = family != VisualFamily::Original;
    auto selectionText = [&](COLORREF color) { return original ? background : ContrastText(color); };
    auto indicatorColor = [&](COLORREF color, COLORREF base) {
        return original && !customWeekend && !customBoxes ? color : ReadableColor(color, base, 3.0);
    };
    auto hovered = [&](const RECT& target) {
        return !view.interactionLocked && view.hovered && EqualRect(&*view.hovered, &target);
    };
    auto hoverFill = [&](const RECT& target, COLORREF base, int rounding = 6, bool translucent = false) {
        if (hovered(target)) fill(target.left, target.top, target.right - target.left, target.bottom - target.top,
            MixColor(base, foreground, 12), rounding,true,translucent);
    };
    auto dayRing = [&](const RECT& numberBounds, sys_days day, std::wstring_view text, HFONT font, COLORREF base, bool holiday) {
        if (day != today && day != view.selected) return;
        const RECT box{scale(numberBounds.left),scale(numberBounds.top),scale(numberBounds.right),scale(numberBounds.bottom)};
        const auto ink = DayNumberInkBounds(dc,font,text,box);
        const int diameter = std::max(4L, std::min(box.right-box.left,box.bottom-box.top)-scale(1));
        const int left = (ink.left+ink.right-diameter)/2;
        const int top = (ink.top+ink.bottom-diameter)/2;
        const auto color = DayRingColor(view.config,day,holiday,base);
        for (HDC target : {dc, maskDc}) {
            if (!target) continue;
            HPEN pen = CreatePen(PS_SOLID, std::max(1, scale(1)), target == dc ? color : RGB(255,255,255));
            const auto oldPen = SelectObject(target, pen);
            const auto oldBrush = SelectObject(target, GetStockObject(HOLLOW_BRUSH));
            Ellipse(target, left, top, left + diameter, top + diameter);
            SelectObject(target, oldBrush); SelectObject(target, oldPen); DeleteObject(pen);
        }
    };
    auto dayNumber = [&](sys_days day, const RECT& bounds, COLORREF color, HFONT baseFont,
                         int preferred = 0, int weight = FW_SEMIBOLD, COLORREF base = CLR_INVALID, bool holiday = false) {
        const auto text = std::to_wstring(unsigned(year_month_day(day).day()));
        HFONT fitted = preferred ? CreateHeaderFont(dc,text,scale(bounds.right-bounds.left),view.dpi,
            preferred,weight,L"Segoe UI",scale(bounds.bottom-bounds.top)) : nullptr;
        HFONT font = fitted ? fitted : baseFont;
        dayRing(bounds,day,text,font,base == CLR_INVALID ? background : base,holiday);
        label(text,bounds.left,bounds.top,bounds.right-bounds.left,bounds.bottom-bounds.top,color,font,true);
        SelectObject(dc,normal); if(maskDc) SelectObject(maskDc,normal);
        if(fitted) DeleteObject(fitted);
    };
    HBRUSH panelBrush = CreateSolidBrush(background);
    FillRect(dc, &area, panelBrush);
    DeleteObject(panelBrush);


    if (acrylic) {
        // Tonal layers and an inner highlight simulate glass in GDI. No native
        // backdrop blur is requested, and saved opacity still controls alpha.
        for (int y = 0; y < height; y += 3)
            fill(0, y, width, std::min(3, height-y), MixColor(background, palette.backdrop, 30 * (height-y) / height), 0, false);
        fill(4, 4, width - 8, 1, palette.divider);
        fill(4, 5, 1, height - 10, palette.divider);
        fill(width - 5, 5, 1, height - 10, palette.divider);
    }
    if (rose) fill(Margin, header.period.top, 2, header.period.bottom-header.period.top, accent);
    if (xp) {
        fill(Margin, header.period.top, width - 2*Margin, header.period.bottom-header.period.top, accent, 4);
        fill(Margin+1, header.period.top+1, width - 2*Margin-2, 2, MixColor(accent, RGB(255,255,255),35));
    }
    const year_month_day selected(view.selected);
    const int firstWeekday = FirstWeekday(view.config);
    const auto weekStart = WeekBeginning(view.selected, firstWeekday);
    const auto caption = PeriodCaption(view);
    SYSTEMTIME local{};
    GetLocalTime(&local);
    view.clockStamp = ClockStamp(local);
    auto fittedLabel = [&](std::wstring_view text, const RECT& rect, COLORREF color,
                            int size, bool center = false, bool right = false,
                            int weight = FW_SEMIBOLD, PCWSTR family = L"Segoe UI", int minimum = 8) {
        HFONT font = CreateHeaderFont(dc, text, scale(rect.right - rect.left), view.dpi, size, weight, family,
                                      scale(rect.bottom - rect.top), minimum);
        label(text, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top,
              color, font ? font : normal, center, right);
        SelectObject(dc, normal);
        if (maskDc) SelectObject(maskDc, normal);
        if (font) DeleteObject(font);
    };
    if (view.config.showClock)
        fittedLabel(HeaderClock(local), header.clock, HeaderColor(view.config.clockColor, accent, background),
                    view.config.clockSize, false, true);
    fittedLabel(HeaderDate(local, view.config), header.date, HeaderColor(view.config.dateColor, foreground, background),
                view.config.dateSize, true, false, FW_SEMIBOLD, L"Segoe UI", 10);
    {
        const auto& r=header.period;
        const RECT bounds{scale(r.left+4),scale(r.top),scale(r.right-4),scale(r.bottom)};
        HFONT font=CreatePeriodFont(dc,caption,bounds,view.dpi,apple ? 30 : acrylic || dock ? 26 : rose ? 25 :
            google ? 24 : outlook ? 22 : xp ? 17 : 14,xp ? FW_BOLD : apple || acrylic ? FW_LIGHT : FW_NORMAL,uiFont);
        for(HDC target : {dc,maskDc}) {
            if(!target) continue;
            SelectObject(target,font ? font : normal);
            SetTextColor(target,target==maskDc ? RGB(255,255,255) : xp ? ContrastText(accent) : rose ? accent : styled ? foreground : muted);
            RECT measured{0,0,bounds.right-bounds.left,0};
            DrawTextW(target,caption.data(),int(caption.size()),&measured,DT_CALCRECT|DT_WORDBREAK|DT_NOPREFIX);
            RECT draw=bounds; draw.top+=std::max(0L,(bounds.bottom-bounds.top-measured.bottom)/2);
            DrawTextW(target,caption.data(),int(caption.size()),&draw,DT_WORDBREAK|DT_NOPREFIX);
            SelectObject(target,normal);
        }
        if(font) DeleteObject(font);
    }
    const auto& weatherConfig = view.config.weather;
    const auto reading = WeatherFor(weatherConfig);
    const auto weatherColor = ReadableColor(Color(weatherConfig.color, foreground), background);
    if (weatherConfig.enabled) {
        const auto& rect = header.weather;
        const int iconWidth = std::min(weatherConfig.size + 14, int(rect.right - rect.left) / 3);
        const RECT icon{rect.left, rect.top, rect.left + iconWidth, rect.bottom};
        fittedLabel(WeatherIcon(reading), icon, weatherConfig.color == L"auto" || weatherConfig.color.empty()
            ? ReadableColor(accent, background) : weatherColor, weatherConfig.size + 8, true, false, FW_NORMAL, L"Segoe UI Symbol");
        const int textLeft = icon.right + 4;
        const RECT textArea{textLeft, rect.top, rect.right, rect.bottom};
        auto title = !WeatherConfigured(weatherConfig) ? std::wstring(UiText(L"Location", L"Ubicación", L"Lieu")) :
            reading.valid ? Temperature(reading.temperature, weatherConfig) :
            std::wstring(reading.failed ? UiText(L"Unavailable", L"Sin datos", L"Indisponible") : UiText(L"Loading…", L"Cargando…", L"Chargement…"));
        if (reading.failed || WeatherStale(reading, weatherConfig)) title += L" *";
        if (reading.valid) {
            const auto full = title + L"  " + WeatherCondition(reading.code);
            HFONT font = CreateHeaderFont(dc, full, INT_MAX, view.dpi, weatherConfig.size,
                                          FW_SEMIBOLD, weatherConfig.font.c_str());
            if (font) {
                const auto old = SelectObject(dc, font);
                SIZE extent{};
                if (GetTextExtentPoint32W(dc, full.data(), int(full.size()), &extent) &&
                    extent.cx <= scale(textArea.right - textArea.left)) title = full;
                SelectObject(dc, old);
                DeleteObject(font);
            }
        }
        // In narrow panels the full condition remains available in the hover
        // card; the temperature shares one line with the date and clock.
        fittedLabel(title, textArea, weatherColor, weatherConfig.size, false, false,
                    FW_SEMIBOLD, weatherConfig.font.c_str());
    }

    const auto toolbar = LayoutToolbar(width, header, view.config.theme);
    BackgroundOpacity tabBackground(canvas,mask,pixelRect({Margin-6,header.tabsTop-3,width-Margin+6,header.tabsTop+header.tabsHeight+3}),
        area.right,area.bottom,view.config.tabOpacity);
    currentBackground=&tabBackground;
    if(outlook) panelFill(Margin-6,header.tabsTop-3,width-2*Margin+12,header.tabsHeight+6,palette.tabs,6);
    if (palette.apple || acrylic || dock || customTabs) {
        const auto firstTab = toolbar.Tab(0), lastTab = toolbar.Tab(5);
        panelFill(firstTab.left, firstTab.top + 1, lastTab.right - firstTab.left,
             toolbar.tabHeight - 2, palette.tabs, dock ? 20 : acrylic ? 24 : 10);
    }
    if (palette.google) {
        fill(toolbar.today.left, toolbar.today.top, toolbar.today.right - toolbar.today.left,
             toolbar.today.bottom - toolbar.today.top, palette.chrome, 16);
        fill(Margin, header.date.bottom + 4, width - 2 * Margin, 1, palette.divider);
    }
    if (xp || acrylic || dock || outlook) {
        for (const auto& r : {toolbar.previous, toolbar.today, toolbar.next, toolbar.refresh}) {
            fill(r.left+1, r.top, r.right-r.left-2, r.bottom-r.top, xp ? palette.divider : palette.chrome, xp ? 2 : 12);
            if (xp) fill(r.left+2, r.top+1, r.right-r.left-4, r.bottom-r.top-2, palette.chrome);
        }
    }
    if (rose) fill(Margin, toolbar.top + toolbar.tabHeight + 3, width - 2*Margin, 1, palette.divider);
    auto toolbarLabel = [&](std::wstring_view text, const RECT& area, COLORREF color, HFONT font) {
        label(text, area.left, area.top, area.right - area.left, area.bottom - area.top, color, font, true);
    };
    for (const auto& target : {toolbar.previous, toolbar.today, toolbar.next, toolbar.refresh, toolbar.lock}) {
        if (EqualRect(&target, &toolbar.lock) && view.interactionLocked && view.hovered && EqualRect(&*view.hovered, &target))
            fill(target.left, target.top, target.right-target.left, target.bottom-target.top, palette.chrome, 6);
        else hoverFill(target, background);
    }
    const auto controlsColor = view.interactionLocked || view.mode == Mode::Notes ? muted : palette.apple ? accent : foreground;
    toolbarLabel(L"‹", toolbar.previous, controlsColor, heading);
    toolbarLabel(UiText(L"Today", L"Hoy", L"Auj."), toolbar.today, view.interactionLocked || view.mode == Mode::Notes ? muted : accent,
                 width < 420 ? tiny : small);
    toolbarLabel(L"›", toolbar.next, controlsColor, heading);
    const bool busy = refreshing.load();
    const RECT refreshArea{scale(toolbar.refresh.left), scale(toolbar.refresh.top),
        scale(toolbar.refresh.right), scale(toolbar.refresh.bottom)};
    DrawRefreshIcon(dc, maskDc, refreshArea, busy || !view.interactionLocked ? accent : muted,
                    heading, busy ? view.refreshFrame : 0);
    const int checkX = toolbar.lock.right - 14;
    const auto lockColor = view.interactionLocked ? accent : muted;
    const int lockTop = toolbar.lock.top, lockHeight = toolbar.lock.bottom - toolbar.lock.top;
    label(width < 420 ? UiText(L"Lock", L"Bloq.", L"Verr.") : UiText(L"Lock", L"Bloqueo", L"Verrou"), toolbar.lock.left, lockTop,
          checkX - toolbar.lock.left - 2, lockHeight, lockColor, width < 420 ? tiny : small);
    const int checkTop = lockTop + (lockHeight - 14) / 2;
    fill(checkX, checkTop, 14, 14, lockColor, 2);
    if (view.interactionLocked)
        label(L"✓", checkX, checkTop - 2, 14, 18, selectionText(lockColor), tiny, true);
    else fill(checkX + 1, checkTop + 1, 12, 12, background, 1);
    for (int index = 0; index < 6; ++index) {
        const auto area = toolbar.Tab(index);
        bool active = view.mode == Mode(index);
        const auto tabsSolid = customTabs || palette.apple || acrylic || dock || outlook ? palette.tabs : background;
        const auto tabsBase=tabBackground.Visible(tabsSolid,scale((area.left+area.right)/2),scale((area.top+area.bottom)/2));
        hoverFill(area, tabsSolid,6,true);
        if (active) {
            if (outlook || rose) {
                fill(area.left + 3, area.bottom - 3, area.right-area.left-6, 3, customTabs ? ReadableColor(accent,tabsBase,3.0) : accent);
            } else if (xp) {
                panelFill(area.left+1, area.top, area.right-area.left-2, area.bottom-area.top, customTabs ? palette.activeTab : palette.chrome, 3);
                fill(area.left+3, area.top, area.right-area.left-6, 3, RGB(220,139,25));
            } else if (styled)
                panelFill(area.left + (dock ? 4 : 1), area.top + (dock ? 5 : 2), area.right - area.left - (dock ? 8 : 2),
                     toolbar.tabHeight - (dock ? 10 : 4), google ? accent : palette.activeTab, google ? 24 : dock ? 12 : 8);
            else fill(area.left + 2, area.bottom, area.right - area.left - 4, 2, customTabs ? ReadableColor(accent,tabsBase,3.0) : accent);
        }
        if(active && styled && view.config.tabOpacity<100)
            fill(area.left+4,area.bottom-2,area.right-area.left-8,2,ReadableColor(accent,tabsBase,3.0));
        SIZE extent{};
        SelectObject(dc, small);
        GetTextExtentPoint32W(dc, ModeName(Mode(index)), int(std::wcslen(ModeName(Mode(index)))), &extent);
        const bool full = extent.cx <= scale(area.right - area.left - 2);
        const auto tabColor = active && (outlook || rose || xp) ? accent : active && styled
            ? google ? ContrastText(accent) : ReadableColor(foreground, palette.activeTab)
            : active ? accent : muted;
        const auto tabBase = active && styled && !(outlook || rose) ?
            tabBackground.Visible(google ? accent : xp && !customTabs ? palette.chrome : palette.activeTab,
                scale((area.left+area.right)/2),scale((area.top+area.bottom)/2)) : tabsBase;
        toolbarLabel(ModeName(Mode(index), !full), area, customTabs || view.config.tabOpacity<100 ? ReadableColor(tabColor,tabBase) : tabColor, full ? small : tiny);
    }
    currentBackground=nullptr;

    if (view.mode == Mode::Notes) {
        view.dayTargets.clear(); view.eventTargets.clear();
        view.agendaTop = view.agendaCount = view.agendaPage = 0;
        view.agendaPrevious = view.agendaNext = view.agendaBounds = {};
        label(UiText(L"Local notes · automatic saving", L"Bloc local · guardado automático", L"Bloc local · enregistrement automatique"),
            Margin + 10, gridTop + 4, width - 2*Margin - 20, 28, muted, small);
        const auto bounds = NotesEditorBounds(view);
        fill(Margin, gridTop + 34, width - 2*Margin, std::max(1L, bounds.bottom - gridTop - 22), palette.chrome, 10);
        if (!view.notesEditor) {
            const auto text = view.notes.empty() ? std::wstring(UiText(L"Write your notes here…", L"Escribe aquí tus notas…", L"Écrivez vos notes ici…")) : view.notes;
            RECT textArea{scale(bounds.left), scale(bounds.top), scale(bounds.right), scale(bounds.bottom)};
            SelectObject(dc, normal); SetTextColor(dc, ReadableColor(foreground,palette.chrome));
            DrawTextW(dc, text.c_str(), int(text.size()), &textArea, DT_WORDBREAK | DT_NOPREFIX);
        }
        const auto save = NotesSaveButton(view);
        fill(Margin, save.top - 7, width - 2*Margin, 1, palette.divider);
        hoverFill(save, background);
        toolbarLabel(UiText(L"Save", L"Guardar", L"Enregistrer"), save, accent, small);
        const auto status = view.notesSurface && !view.notesEditor ? UiText(L"Editor unavailable", L"Editor no disponible", L"Éditeur indisponible") :
            view.notesLoadFailed ? UiText(L"Load failed · retry Save", L"Error al leer · Guardar", L"Lecture échouée · réessayer") :
            view.notesSaveFailed ? UiText(L"Save failed · retry", L"Error al guardar", L"Échec d’enregistrement") :
            view.notesLimitReached ? UiText(L"Text limit reached", L"Límite de texto", L"Limite de texte") :
            view.notesDirty ? UiText(L"Saving…", L"Guardando…", L"Enregistrement…") :
            view.interactionLocked ? UiText(L"Locked", L"Bloqueado", L"Verrouillé") : UiText(L"Saved locally", L"Guardado local", L"Enregistré localement");
        label(status, Margin + 8, save.top, save.left - Margin - 16, 28,
            view.notesSaveFailed || view.notesLoadFailed ? holidayColor : muted, tiny);
    } else {
    struct AgendaRow { int minute; std::wstring title, source; COLORREF color; bool holiday; Event event{}; };
    struct CalendarDay {
        std::vector<AgendaRow> entries;
        std::vector<COLORREF> colors;
        int count = 0;
        int eventCount = 0;
        bool holiday = false;
    };
    const auto earlier = [](const AgendaRow& left, const AgendaRow& right) {
        if (left.holiday != right.holiday) return left.holiday;
        return left.minute < right.minute;
    };
    sys_days first = WeekBeginning(sys_days(view.month / 1), firstWeekday);
    int dayCount = 42;
    const bool eventMonth = view.mode == Mode::Month;
    if (eventMonth) {
        auto nextMonth = sys_days((view.month + months{1}) / 1);
        dayCount = int(((nextMonth - first).count() + 6) / 7) * 7;
    } else if (view.mode == Mode::Year) {
        first = sys_days(view.month.year() / January / 1);
        dayCount = int((sys_days((view.month.year() + years{1}) / January / 1) - first).count());
    } else if (view.mode == Mode::Week) {
        first = weekStart;
        dayCount = 7;
    } else if (view.mode == Mode::Day) {
        first = view.selected;
        dayCount = 1;
    }
    std::vector<CalendarDay> calendar(dayCount);
    std::vector<AgendaRow> agenda;
    const int bodyBottom = height - Margin;
    const bool hasAgenda = view.mode == Mode::Compact || view.mode == Mode::Week || view.mode == Mode::Day;
    const int weekdayHeight = styled ? (xp || rose ? 24 : 28) : 23;
    const int dayHeaderHeight = styled ? (xp ? 24 : 28) : 22;
    const int compactRowHeight = styled ? std::clamp((bodyBottom - gridTop - weekdayHeight - 112) / 6, 14, 32)
                                       : CompactRowHeight(height, gridTop);
    const int compactNumberHeight = styled ? std::max(8, std::min(28, compactRowHeight - 6)) : 22;
    const auto compactCapacity = LayoutCompactIndicators((width - 2 * Margin) / 7, compactRowHeight, 0, 0, compactNumberHeight);
    const int gridHeight = view.mode == Mode::Compact ? 6 * compactRowHeight :
        view.mode == Mode::Week ? std::max(62, (bodyBottom - gridTop - weekdayHeight) * (apple ? 40 : google ? 44 : 50) / 100) :
        std::max(0, bodyBottom - gridTop - weekdayHeight);
    const int EventRowHeight = google || outlook ? 20 : styled ? 18 : 16;
    const int eventSlots = std::max(0,
        ((eventMonth ? gridHeight / (dayCount / 7) : gridHeight) - dayHeaderHeight) / EventRowHeight);
    const int currentYear = int(year_month_day(today).year());
    const auto sources = SourcesForYear(view.config, currentYear);
    {
        std::lock_guard lock(dataMutex);
        for (const auto& source : sources) {
            auto feed = std::ranges::find(feeds, source.url, &Feed::url);
            if (feed == feeds.end()) continue;
            for (const auto& event : feed->events) {
                for (auto day = std::max(first, event.start);
                     day < std::min(first + days(dayCount), event.end); day += days{1}) {
                    auto& cell = calendar[(day - first).count()];
                    cell.holiday |= source.holiday;
                    ++cell.count;
                    if (!source.holiday) {
                        ++cell.eventCount;
                        if (view.mode == Mode::Compact &&
                            int(cell.colors.size()) < compactCapacity.columns * compactCapacity.rows)
                            cell.colors.push_back(source.color);
                    }
                    if ((view.mode == Mode::Month || view.mode == Mode::Week) && eventSlots > 0) {
                        AgendaRow row{day == event.start ? event.minute : -1, EventCaption(event),
                                      source.name, source.color, source.holiday};
                        auto position = std::upper_bound(cell.entries.begin(), cell.entries.end(), row, earlier);
                        if (position != cell.entries.end() || int(cell.entries.size()) < eventSlots) {
                            cell.entries.insert(position, std::move(row));
                            if (int(cell.entries.size()) > eventSlots) cell.entries.pop_back();
                        }
                    }
                }
                if (hasAgenda && event.start <= view.selected && view.selected < event.end) {
                    agenda.push_back({event.start == view.selected ? event.minute : -1,
                                      EventCaption(event), source.name, source.color, source.holiday, event});
                }
            }
        }
    }

    auto dayColor = [&](sys_days day, bool official, COLORREF fallback, COLORREF base = CLR_INVALID) {
        const auto color = DayNumberColor(day,official,view.config.markSundays,holidayColor,fallback);
        return styled || customWeekend || customBoxes ? ReadableColor(color,base == CLR_INVALID ? background : base) : color;
    };
    auto timeText = [](int minute) -> std::wstring {
        if (minute < 0) return {};
        SYSTEMTIME clock{};
        clock.wHour = WORD(minute / 60); clock.wMinute = WORD(minute % 60);
        return LocalizedTime(clock);
    };
    auto barText = [](COLORREF color) {
        int luminance = 299 * GetRValue(color) + 587 * GetGValue(color) + 114 * GetBValue(color);
        return luminance > 140000 ? RGB(14, 18, 25) : RGB(255, 255, 255);
    };
    view.dayTargets.clear();
    const int gridWidth = width - 2 * Margin;
    BackgroundOpacity calendarBackground(canvas,mask,pixelRect({Margin-6,gridTop-6,width-Margin+6,bodyBottom}),
        area.right,area.bottom,view.config.calendarOpacity);
    currentBackground=&calendarBackground;
    if ((google || acrylic) && view.mode != Mode::Day && view.mode != Mode::Year)
        panelFill(Margin - 6, gridTop - 6, gridWidth + 12, gridHeight + weekdayHeight + 12, palette.chrome, 18);
    if (view.mode == Mode::Year) {
        const int columns = styled && width >= 600 ? 4 : 3;
        const int rows = 12 / columns;
        constexpr int gap = 8;
        const int cardWidth = (gridWidth - gap * (columns - 1)) / columns;
        const int cardHeight = (bodyBottom - gridTop - gap * (rows - 1)) / rows;
        for (int index = 0; index < 12; ++index) {
            auto month = view.month.year() / std::chrono::month(index + 1);
            int left = Margin + (index % columns) * (cardWidth + gap);
            int top = gridTop + (index / columns) * (cardHeight + gap);
            int titleHeight = std::clamp(cardHeight / 5, 10, 21);
            int innerLeft = left, innerWidth = cardWidth;
            const bool monthCard = google || acrylic || dock || outlook || xp || customBoxes;
            if (monthCard) {
                panelFill(left - 2, top - 2, cardWidth + 4, cardHeight + 2, palette.chrome, xp || outlook ? 2 : 12);
                innerLeft += 5; innerWidth -= 10;
                titleHeight = std::min(24, std::max(12, cardHeight - 74));
            } else if (apple || rose) {
                titleHeight = std::min(26, std::max(12, cardHeight - 74));
                if (rose) { innerLeft += 6; innerWidth -= 6; }
            }
            auto title = std::wstring_view(MonthNames[index]);
            if (cardWidth < 105) title = title.substr(0, 3);
            if (xp) panelFill(innerLeft, top, innerWidth, titleHeight, palette.activeTab);
            if (rose) fill(left, top + 2, 2, titleHeight - 2, accent);
            const auto titleBase=calendarBackground.Visible(xp ? palette.activeTab : monthCard ? palette.chrome : background,
                scale(left+cardWidth/2),scale(top+titleHeight/2));
            if (styled) fittedLabel(title, {innerLeft, top, innerLeft + innerWidth, top + titleHeight},
                ReadableColor(apple || rose ? accent : foreground,titleBase), apple || rose ? 15 : 12, false, false, FW_SEMIBOLD);
            else label(title, left, top, cardWidth, titleHeight, ReadableColor(foreground,titleBase), small);
            if (!apple) fill(innerLeft, top + titleHeight, innerWidth, 1, styled ? palette.divider : muted);
            auto firstCell = WeekBeginning(sys_days(month / 1), firstWeekday);
            const int gridY = top + titleHeight + 2;
            const int rowsHeight = cardHeight - titleHeight - 2;
            if (rowsHeight <= 0) continue;
            // Fit a single tabular-digit font to the smallest cell in this
            // month. Reusing it keeps rows consistent and avoids creating a
            // font for every date during each refresh-animation frame.
            HFONT yearDayFont = styled ? CreateHeaderFont(dc, L"88", scale(std::max(1, innerWidth / 7 - 2)),
                view.dpi, 10, FW_NORMAL, L"Segoe UI", std::max(1, rowsHeight / 6 * view.dpi / 96), 6) : nullptr;
            for (int dayIndex = 0; dayIndex < 42; ++dayIndex) {
                auto day = firstCell + days(dayIndex);
                year_month_day date(day);
                if (date.month() != month.month()) continue;
                const auto& cell = calendar[(day - first).count()];
                int x = innerLeft + (dayIndex % 7) * innerWidth / 7;
                int right = innerLeft + (dayIndex % 7 + 1) * innerWidth / 7;
                int y = gridY + (dayIndex / 7) * rowsHeight / 6;
                int bottom = gridY + (dayIndex / 7 + 1) * rowsHeight / 6;
                const auto cellSolid=monthCard ? palette.chrome : background;
                auto cellBase=calendarBackground.Visible(cellSolid,scale((x+right)/2),scale((y+bottom)/2));
                std::optional<BackgroundOpacity> weekendBackground;
                if(customWeekend && weekday(day).iso_encoding() >= 6) {
                    weekendBackground.emplace(canvas,mask,pixelRect({x,y,right,bottom}),area.right,area.bottom,view.config.weekendOpacity);
                    currentBackground=&*weekendBackground;
                    cellBase=weekendBackground->Visible(palette.weekend,scale((x+right)/2),scale((y+bottom)/2));
                    panelFill(x,y,right-x,bottom-y,palette.weekend);
                }
                hoverFill({x,y,right,bottom},weekendBackground ? palette.weekend : cellSolid,4,true);
                currentBackground=&calendarBackground;
                dayNumber(day,{styled ? x+1 : x,y,styled ? right-1 : right,bottom},
                    dayColor(day,cell.holiday,foreground,cellBase),yearDayFont ? yearDayFont : tiny,0,FW_NORMAL,cellBase,cell.holiday);
                if (cell.count && bottom - y >= 10)
                    fill(x + (right - x) / 2 - 1, bottom - 1, 3, 1, ReadableColor(cell.holiday ? holidayColor : accent,cellBase,3.0));
                view.dayTargets.push_back({{x, y, right, bottom}, day});
            }
            if (yearDayFont) {
                SelectObject(dc, normal);
                if (maskDc) SelectObject(maskDc, normal);
                DeleteObject(yearDayFont);
            }
        }
    } else if (view.mode != Mode::Day) {
        for (int col = 0; col < 7; ++col) {
            int x = Margin + col * gridWidth / 7;
            int right = Margin + (col + 1) * gridWidth / 7;
            const auto weekdayBase=calendarBackground.Visible(google || acrylic ? palette.chrome : background,scale((x+right)/2),scale(gridTop+10));
            label(WeekdayNames[(col + firstWeekday) % 7], x, gridTop, right - x, 21,
                  ReadableColor((col + firstWeekday) % 7 == 6 && view.config.markSundays ? holidayColor : muted,weekdayBase), small, true);
        }
        const int rows = dayCount / 7;
        if (eventMonth) {
            auto divider = palette.divider;
            for (int row = 0; row < rows; ++row)
                fill(Margin, gridTop + weekdayHeight + row * gridHeight / rows, gridWidth, 1, divider);
            if (google || outlook || xp) {
                for (int column = 0; column <= 7; ++column)
                    fill(std::min(width - Margin - 1, Margin + column * gridWidth / 7),
                         gridTop + weekdayHeight, 1, gridHeight, divider);
                fill(Margin, gridTop + weekdayHeight + gridHeight - 1, gridWidth, 1, divider);
            }
        }
        for (int index = 0; index < dayCount; ++index) {
            auto day = first + days(index);
            year_month_day date(day);
            if (eventMonth && date.month() != view.month.month()) continue;
            const auto& cell = calendar[index];
            int x = Margin + (index % 7) * gridWidth / 7;
            int right = Margin + (index % 7 + 1) * gridWidth / 7;
            int y = gridTop + weekdayHeight + (index / 7) * gridHeight / rows;
            int bottom = gridTop + weekdayHeight + (index / 7 + 1) * gridHeight / rows;
            const int cellWidth = right - x;
            if (dock) panelFill(x+2, y+2, cellWidth-4, bottom-y-4, palette.chrome, 10);
            if (xp && view.mode == Mode::Compact) {
                panelFill(x+1,y+1,cellWidth-2,bottom-y-2,palette.divider);
                panelFill(x+2,y+2,cellWidth-4,bottom-y-4,palette.chrome);
            }
            const auto cellSolid=google || acrylic || dock || (xp && view.mode==Mode::Compact) ? palette.chrome : background;
            auto cellBase=calendarBackground.Visible(cellSolid,scale((x+right)/2),scale((y+bottom)/2));
            std::optional<BackgroundOpacity> weekendBackground;
            if(palette.shadeWeekends && weekday(day).iso_encoding() >= 6) {
                weekendBackground.emplace(canvas,mask,pixelRect({x,y,right,bottom}),area.right,area.bottom,view.config.weekendOpacity);
                currentBackground=&*weekendBackground;
                cellBase=weekendBackground->Visible(palette.weekend,scale((x+right)/2),scale((y+bottom)/2));
                panelFill(x,y,cellWidth,bottom-y,palette.weekend);
            }
            hoverFill({x,y,right,bottom},weekendBackground ? palette.weekend : cellSolid,6,true);
            currentBackground=&calendarBackground;
            auto number = dayColor(day, cell.holiday,
                date.month() == view.month.month() || view.mode == Mode::Week ? foreground : muted,cellBase);
            if (view.mode == Mode::Compact) {
                dayNumber(day,{x,y,right,y+(styled ? compactNumberHeight : 22)},number,normal,
                    styled ? apple ? 20 : 16 : 0,apple ? FW_NORMAL : FW_SEMIBOLD,cellBase,cell.holiday);
                auto indicators = LayoutCompactIndicators((width - 2 * Margin) / 7,
                    bottom - y, cell.eventCount, 0, compactNumberHeight);
                std::wstring more;
                if (indicators.hidden) {
                    for (;;) {
                        more = L"+" + std::to_wstring(indicators.hidden);
                        SIZE extent{};
                        SelectObject(dc, counterSmall);
                        GetTextExtentPoint32W(dc, more.data(), int(more.size()), &extent);
                        const int badgeWidth = int((extent.cx * 96 + view.dpi - 1) / view.dpi);
                        const auto next = LayoutCompactIndicators((width - 2 * Margin) / 7,
                            bottom - y, cell.eventCount, badgeWidth, compactNumberHeight);
                        if (next.visible == indicators.visible) break;
                        indicators = next;
                    }
                }
                for (int row = 0; row < indicators.rows; ++row) {
                    const int count = std::clamp(indicators.visible - row * indicators.columns, 0, indicators.columns);
                    const bool badge = indicators.hidden && row == indicators.rows - 1;
                    const int slots = count + (badge ? indicators.badgeSlots : 0);
                    if (!slots) continue;
                    int dotX = x + (cellWidth - slots * 7 + 3) / 2;
                    for (int column = 0; column < count; ++column) {
                        const auto base = cellBase;
                        const auto color = indicatorColor(cell.colors[row * indicators.columns + column], base);
                        fill(dotX, y + compactNumberHeight + row * 6, 4, 3,
                             color);
                        dotX += 7;
                    }
                    if (badge) {
                        const int badgeY = y + compactNumberHeight - 2 + row * 6;
                        label(more, dotX, badgeY, indicators.badgeSlots * 7 - 3,
                              std::min(10, bottom - badgeY), muted,
                              counterSmall, true);
                    }
                }
            } else {
                if (!eventMonth) {
                    const auto divider = styled ? palette.divider : muted;
                    fill(x, y, cellWidth, 1, divider);
                    fill(x, y, 1, bottom - y, divider);
                    if (index % 7 == 6) fill(right - 1, y, 1, bottom - y, divider);
                }
                const int stored = int(cell.entries.size());
                SIZE counterSize{};
                if (cell.count > stored) {
                    const auto text = L"+" + std::to_wstring(cell.count - stored);
                    SelectObject(dc, tiny);
                    GetTextExtentPoint32W(dc, text.data(), int(text.size()), &counterSize);
                }
                const auto layout = LayoutEventCell(cell.count, stored,
                    counterSize.cx <= scale(cellWidth - 28));
                const int visible = layout.visible;
                const int centeredDateX = x + (cellWidth - 20) / 2;
                const bool counterFitsCentered = counterSize.cx <= scale(right - centeredDateX - 25);
                int dateX = eventMonth &&
                    (!layout.hidden || layout.counterOnOwnRow || counterFitsCentered)
                    ? centeredDateX : x + 3;
                if (google) dateX = right - 26;
                else if (apple || outlook || xp || rose) dateX = x + 4;
                dayNumber(day,{dateX,y+2,dateX+(styled ? 22 : eventMonth ? 20 : 22),
                    y+(styled ? dayHeaderHeight-2 : 21)},number,styled || eventMonth ? normal : small,
                    styled ? apple ? 20 : 15 : 0,FW_SEMIBOLD,cellBase,cell.holiday);
                if (layout.hidden) {
                    const auto text = L"+" + std::to_wstring(layout.hidden);
                    const int badgeX = layout.counterOnOwnRow || google ? x + 3 : dateX + 22;
                    const int badgeY = layout.counterOnOwnRow
                        ? y + dayHeaderHeight + visible * EventRowHeight : y + 2;
                    const int badgeWidth = google && !layout.counterOnOwnRow ? std::max(1, dateX - badgeX - 2) : right - badgeX - 3;
                    const int badgeHeight = layout.counterOnOwnRow ? EventRowHeight - 2 : 19;
                    SelectObject(dc, tiny);
                    GetTextExtentPoint32W(dc, text.data(), int(text.size()), &counterSize);
                    const auto font = counterSize.cx <= scale(badgeWidth) ? tiny : counterSmall;
                    label(text, badgeX, badgeY, badgeWidth, badgeHeight, muted, font, true);
                }
                for (int row = 0; row < visible; ++row) {
                    const auto& entry = cell.entries[row];
                    int barY = y + dayHeaderHeight + row * EventRowHeight;
                    auto time = timeText(entry.minute);
                    // Leave room for part of the title in compact columns.
                    auto text = time.empty() || cellWidth < 70 ? entry.title : time + L" " + entry.title;
                    auto eventBackground = eventMonth ? MixColor(background, entry.color, 30) : entry.color;
                    auto contrast = barText(eventBackground);
                    auto eventText = eventMonth ? MixColor(entry.color, contrast, 70) : contrast;
                    if (!original) {
                        if (palette.google) eventBackground = entry.color;
                        else if (palette.apple || outlook || acrylic || rose) eventBackground = MixColor(background, entry.color, 18);
                        eventText = palette.apple || outlook || acrylic || rose ? ReadableColor(entry.color, eventBackground) : ContrastText(eventBackground);
                    }
                    fill(x + 3, barY, cellWidth - 6, EventRowHeight - 2, eventBackground,
                         palette.google ? 8 : palette.apple || outlook || acrylic ? 4 : xp || rose ? 0 : eventMonth ? 10 : 0);
                    if (palette.apple || outlook || rose)
                        fill(x + 3, barY + 1, 2, EventRowHeight - 4, indicatorColor(entry.color, eventBackground));
                    label(text, x + 6, barY, cellWidth - 12, EventRowHeight - 2, eventText, small);
                }
            }
            view.dayTargets.push_back({{x, y, right, bottom}, day});
        }
    }

    view.agendaTop = 0;
    currentBackground=nullptr;
    view.agendaPage = 0;
    view.agendaPrevious = view.agendaNext = view.agendaBounds = {};
    view.agendaCount = int(agenda.size());
    view.eventTargets.clear();
    if (hasAgenda) {
        const int top = view.mode == Mode::Day ? gridTop : gridTop + weekdayHeight + gridHeight + (styled ? 12 : 2);
        BackgroundOpacity agendaBackground(canvas,mask,pixelRect({Margin-(google ? 6 : 0),top,width-Margin+(google ? 6 : 0),bodyBottom}),
            area.right,area.bottom,view.config.agendaOpacity);
        currentBackground=&agendaBackground;
        const auto agendaSolid=styled || customBoxes || customAgenda ? palette.agenda : background;
        const auto agendaBase=agendaBackground.Visible(agendaSolid,scale(width/2),scale(top+10));
        const auto foreground = ReadableColor(palette.text,agendaBase);
        const auto muted = ReadableColor(palette.muted,agendaBase);
        const auto accent = ReadableColor(palette.accent,agendaBase);
        std::ranges::stable_sort(agenda, earlier);
        const int agendaHeader = google ? 36 : apple ? 48 : outlook ? 40 : rose ? 38 : styled ? 34 : 28;
        const int agendaRowHeight = google ? 48 : apple ? 52 : outlook || acrylic ? 54 : dock ? 56 : rose ? 46 : 36;
        view.agendaTop = top;
        view.agendaBounds = {Margin, top, width - Margin, bodyBottom};
        view.agendaPage = std::max(1, (bodyBottom - top - agendaHeader - (styled ? 8 : 0)) / agendaRowHeight);
        view.agendaOffset = std::clamp(view.agendaOffset, 0, std::max(0, view.agendaCount - view.agendaPage));
        if (styled || customBoxes || customAgenda) panelFill(Margin - (google ? 6 : 0), top, gridWidth + (google ? 12 : 0), bodyBottom - top, agendaSolid, google || acrylic ? 18 : xp || rose || outlook ? 0 : 14);
        else fill(Margin, top, gridWidth, 1, muted);
        auto title = std::to_wstring(unsigned(selected.day())) + L" " +
                     MonthNames[unsigned(selected.month()) - 1];
        if (view.config.language != Language::Automatic) title = CalendarDateText(view.selected, DATE_MONTHDAY);
        const auto& selectedCell = calendar[(view.selected - first).count()];
        const auto selectedColor = dayColor(view.selected, selectedCell.holiday, foreground,agendaBase);
        if (view.mode == Mode::Day) {
            dayNumber(view.selected,{Margin+2,top,Margin+34,top+32},selectedColor,normal,0,FW_NORMAL,agendaBase,selectedCell.holiday);
            fittedLabel(CalendarDateText(view.selected, DATE_YEARMONTH),
                {Margin + 42, top + 2, width - 122, top + 28}, muted, 13, false, false, FW_NORMAL);
        } else if (apple) {
            fittedLabel(std::to_wstring(unsigned(selected.day())), {Margin + 8, top + 2, Margin + 46, top + 44},
                selectedColor, 32, true, false, FW_LIGHT);
            fittedLabel(CalendarDateText(view.selected, DATE_YEARMONTH),
                {Margin + 52, top + 6, width - 122, top + 40}, muted, 13, false, false, FW_NORMAL);
        } else label(title, google ? Margin + 8 : 19, top + (google ? 6 : 2), width - (google ? 150 : 142), 25,
              selectedColor, normal);
        if (view.agendaCount > view.agendaPage) {
            auto amount = std::to_wstring(view.agendaOffset + 1) + L"–" +
                std::to_wstring(view.agendaOffset + view.agendaPage) + L" / " + std::to_wstring(view.agendaCount);
            const int arrowTop = top + (styled ? (agendaHeader - 25) / 2 : 2);
            view.agendaPrevious = {width - 114, arrowTop, width - 93, arrowTop + 25};
            view.agendaNext = {width - 38, arrowTop, width - 17, arrowTop + 25};
            hoverFill(view.agendaPrevious, agendaSolid,6,true); hoverFill(view.agendaNext, agendaSolid,6,true);
            label(L"↑", width - 114, arrowTop, 21, 25, accent, normal, true);
            label(amount, width - 93, arrowTop, 55, 25, muted, small, true);
            label(L"↓", width - 38, arrowTop, 21, 25, accent, normal, true);
        }
        if (agenda.empty()) label(UiText(L"No events", L"Sin eventos", L"Aucun événement"), styled ? Margin + 12 : 19, top + agendaHeader, width - 38, 25, muted, normal);
        const int end = std::min(view.agendaCount, view.agendaOffset + view.agendaPage);
        for (int index = view.agendaOffset; index < end; ++index) {
            const auto& row = agenda[index];
            int y = top + agendaHeader + (index - view.agendaOffset) * agendaRowHeight;
            const RECT target{Margin, y, width - Margin, std::min(bodyBottom, y + agendaRowHeight)};
            if (target.bottom > target.top) view.eventTargets.push_back({target, row.event, row.source});
            hoverFill(target, agendaSolid, 8,true);
            const auto rowColor = original && !customBoxes && !customAgenda && view.config.agendaOpacity==100 ? row.color : ReadableColor(row.color, agendaBase);
            auto detail = timeText(row.minute);
            if (styled) {
                if (detail.empty()) detail = UiText(L"All day", L"Todo el día", L"Journée");
                if (google) {
                    label(detail, Margin - 1, y + 3, 58, 24, muted, tiny, true);
                    fill(Margin + 58, y, 1, agendaRowHeight, palette.divider);
                    const int cardLeft = Margin + 68;
                    const auto solidSurface = MixColor(agendaSolid, row.color, hovered(target) ? 25 : 12);
                    const auto surface=agendaBackground.Visible(solidSurface,scale(cardLeft+10),scale(y+10));
                    panelFill(cardLeft, y, width - Margin - cardLeft - 8, agendaRowHeight - 6, solidSurface, 10);
                    fill(cardLeft, y + 8, 3, agendaRowHeight - 22, ReadableColor(row.color, surface, 3.0));
                    label(row.title, cardLeft + 10, y + 3, width - Margin - cardLeft - 26, 20,
                          row.holiday ? ReadableColor(row.color, surface) : ReadableColor(foreground, surface), normal);
                    label(row.source, cardLeft + 10, y + 23, width - Margin - cardLeft - 26, 16,
                          ReadableColor(muted, surface), small);
                } else if (!apple) {
                    const int innerLeft = Margin + 8, innerRight = width - Margin - 8;
                    const auto solidSurface = MixColor(agendaSolid, row.color, hovered(target) ? 24 : acrylic ? 15 : 7);
                    const auto surface=agendaBackground.Visible(solidSurface,scale(innerLeft+10),scale(y+10));
                    if (acrylic || dock || outlook) {
                        panelFill(innerLeft,y+2,innerRight-innerLeft,agendaRowHeight-6,acrylic ? palette.divider : solidSurface,acrylic ? 12 : dock ? 14 : 3);
                        if(acrylic) panelFill(innerLeft+1,y+3,innerRight-innerLeft-2,agendaRowHeight-8,solidSurface,10);
                    }
                    if (outlook) {
                        label(detail, innerLeft+4,y+3,62,20,ReadableColor(muted,surface),tiny);
                        fill(innerLeft+68,y+6,3,agendaRowHeight-18,ReadableColor(row.color,surface,3));
                        label(row.title,innerLeft+78,y+3,innerRight-innerLeft-86,22,ReadableColor(foreground,surface),normal);
                        label(row.source,innerLeft+78,y+26,innerRight-innerLeft-86,18,ReadableColor(muted,surface),small);
                    } else if (rose) {
                        fittedLabel(detail, {innerLeft, y + 3, innerLeft + 62, y + 23},
                            muted, 11, false, false, FW_NORMAL, uiFont);
                        fill(innerLeft+66,y+6,2,agendaRowHeight-12,rowColor);
                        label(row.title,innerLeft+78,y,innerRight-innerLeft-78,22,foreground,normal);
                        label(row.source,innerLeft+78,y+22,innerRight-innerLeft-78,18,muted,tiny);
                        fill(innerLeft,y+agendaRowHeight-1,innerRight-innerLeft,1,palette.divider);
                    } else if (xp) {
                        fill(innerLeft,y+6,7,7,rowColor);
                        label(detail,innerLeft+14,y,58,18,muted,tiny);
                        label(row.title,innerLeft+76,y,innerRight-innerLeft-76,18,foreground,normal);
                        label(row.source,innerLeft+76,y+17,innerRight-innerLeft-76,16,muted,tiny);
                        fill(innerLeft,y+agendaRowHeight-1,innerRight-innerLeft,1,palette.divider);
                    } else {
                        fill(innerLeft+8,y+10,4,agendaRowHeight-24,ReadableColor(row.color,surface,3),4);
                        label(row.title,innerLeft+22,y+4,innerRight-innerLeft-32,22,ReadableColor(foreground,surface),normal);
                        label(detail+L"  ·  "+row.source,innerLeft+22,y+27,innerRight-innerLeft-32,18,ReadableColor(muted,surface),small);
                    }
                } else {
                    const auto surface = MixColor(agendaSolid, row.color, 18);
                    fill(Margin + 10, y + 7, 26, 28, surface, 8);
                    fill(Margin + 19, y + 17, 8, 8, ReadableColor(row.color, surface, 3.0), 8);
                    label(row.title, Margin + 46, y + 3, width - Margin - 146, 22,
                          row.holiday ? rowColor : foreground, normal);
                    label(row.source, Margin + 46, y + 25, width - Margin - 146, 18, muted, small);
                    panelFill(width - 90, y + 8, 66, 24, background, 8);
                    label(detail, width - 90, y + 8, 66, 24, ReadableColor(palette.muted,
                        agendaBackground.Visible(background,scale(width-57),scale(y+20))), tiny, true);
                    if (index + 1 < end) fill(Margin + 46, y + agendaRowHeight - 1, width - 2 * Margin - 58, 1, palette.divider);
                }
            } else {
                fill(19, y + 4, 3, 26, indicatorColor(row.color, agendaBase));
                label(row.title, 29, y, width - 48, 20, row.holiday ? rowColor : foreground, normal);
                if (detail.empty()) detail = UiText(L"All day / ongoing", L"Todo el día / en curso", L"Toute la journée / en cours");
                label(detail + L"  ·  " + row.source, 29, y + 18, width - 48, 16, muted, small);
            }
        }
        currentBackground=nullptr;
    }
    if (view.eventDetails) {
        const auto background = customBoxes ? palette.chrome : palette.background;
        const auto foreground = ReadableColor(palette.text,background);
        const auto muted = ReadableColor(palette.muted,background);
        const auto accent = ReadableColor(palette.accent,background);
        const int left = Margin, top = gridTop, right = width - Margin, bottom = bodyBottom;
        fill(left, top, right - left, bottom - top, palette.divider, 12);
        fill(left + 1, top + 1, right - left - 2, bottom - top - 2, background, 10);
        view.detailsClose = {right - 92, top + 6, right - 8, top + 34};
        hoverFill(view.detailsClose, background);
        label(UiText(L"Event details", L"Detalles del evento", L"Détails de l’événement"), left + 12, top + 6, right - left - 112, 28, accent, normal);
        label(UiText(L"Close ×", L"Cerrar ×", L"Fermer ×"), right - 92, top + 6, 84, 28, accent, small, true);
        view.detailsBounds = {left + 12, top + 44, right - 22, bottom - 38};
        SelectObject(dc, normal);
        const auto lines = WrapDetailText(dc, EventDetailText(view.eventDetails->event, view.eventDetails->source),
                                          scale(view.detailsBounds.right - view.detailsBounds.left));
        TEXTMETRICW metrics{};
        GetTextMetricsW(dc, &metrics);
        const int lineHeight = std::max(18, MulDiv(metrics.tmHeight + metrics.tmExternalLeading, 96, view.dpi) + 3);
        const int pageHeight = std::max(1, int(view.detailsBounds.bottom - view.detailsBounds.top));
        view.detailsMaximum = std::max(0, int(lines.size()) * lineHeight - pageHeight);
        view.detailsOffset = std::clamp(view.detailsOffset, 0, view.detailsMaximum);
        const int saved = SaveDC(dc), savedMask = maskDc ? SaveDC(maskDc) : 0;
        const auto& bounds = view.detailsBounds;
        IntersectClipRect(dc, scale(bounds.left), scale(bounds.top), scale(bounds.right), scale(bounds.bottom));
        if (maskDc) IntersectClipRect(maskDc, scale(bounds.left), scale(bounds.top), scale(bounds.right), scale(bounds.bottom));
        for (size_t index = 0; index < lines.size(); ++index) {
            const int y = bounds.top + int(index) * lineHeight - view.detailsOffset;
            if (y + lineHeight > bounds.top && y < bounds.bottom) {
                RECT line{scale(bounds.left), scale(y), scale(bounds.right), scale(y + lineHeight)};
                SelectObject(dc, normal);
                SetTextColor(dc, foreground);
                DrawTextW(dc, lines[index].data(), int(lines[index].size()), &line, DT_SINGLELINE | DT_NOPREFIX);
                if (maskDc) {
                    SelectObject(maskDc, normal);
                    DrawTextW(maskDc, lines[index].data(), int(lines[index].size()), &line, DT_SINGLELINE | DT_NOPREFIX);
                }
            }
        }
        RestoreDC(dc, saved);
        if (maskDc) RestoreDC(maskDc, savedMask);
        view.detailsPrevious = view.detailsNext = {};
        if (view.detailsMaximum) {
            const int trackHeight = bounds.bottom - bounds.top;
            const int thumbHeight = std::max(12, trackHeight * pageHeight / (view.detailsMaximum + pageHeight));
            const int thumbTop = bounds.top + MulDiv(trackHeight - thumbHeight, view.detailsOffset, view.detailsMaximum);
            fill(right - 10, bounds.top, 2, trackHeight, palette.divider);
            fill(right - 12, thumbTop, 6, thumbHeight, accent, 4);
            view.detailsPrevious = {right - 84, bottom - 32, right - 50, bottom - 6};
            view.detailsNext = {right - 44, bottom - 32, right - 10, bottom - 6};
            hoverFill(view.detailsPrevious, background); hoverFill(view.detailsNext, background);
            label(L"↑", right - 84, bottom - 32, 34, 26, accent, normal, true);
            label(L"↓", right - 44, bottom - 32, 34, 26, accent, normal, true);
            label(UiText(L"Scroll to read more", L"Desplaza para leer más", L"Défiler pour lire la suite"), left + 12, bottom - 32,
                  right - left - 100, 26, muted, tiny);
        }
    }
    }
    if (view.mode != Mode::Notes && !view.eventDetails && view.weatherHovered && weatherConfig.enabled) {
        const int left = Margin, top = gridTop - 6;
        const int cardWidth = std::min(330, width - 2 * Margin);
        const int cardHeight = std::min(194, height - top - Margin);
        fill(left, top, cardWidth, cardHeight, palette.divider, 14);
        fill(left + 1, top + 1, cardWidth - 2, cardHeight - 2, palette.chrome, 12);
        const auto textColor = ReadableColor(foreground, palette.chrome);
        const auto detailColor = ReadableColor(muted, palette.chrome);
        auto cardLine = [&](std::wstring_view text, int row, bool secondary = false) {
            label(text, left + 12, top + 8 + row * 22, cardWidth - 24, 21,
                secondary ? detailColor : textColor, secondary ? small : normal);
        };
        cardLine(weatherConfig.place.empty() ? UiText(L"Today's weather", L"Tiempo de hoy", L"Météo du jour") : weatherConfig.place, 0);
        if (reading.valid) {
            cardLine(Temperature(reading.temperature, weatherConfig) + L" · " + WeatherCondition(reading.code), 1);
            cardLine(reading.details ? std::wstring(UiText(L"Feels like: ", L"Sensación: ", L"Ressenti : ")) + Temperature(reading.feels, weatherConfig) :
                UiText(L"Feels like: unavailable", L"Sensación: no disponible", L"Ressenti indisponible"), 2);
            cardLine(reading.daily ? std::wstring(UiText(L"High: ", L"Máx.: ", L"Max. : ")) + Temperature(reading.high, weatherConfig) +
                UiText(L"  Low: ", L"  Mín.: ", L"  Min. : ") + Temperature(reading.low, weatherConfig) :
                UiText(L"High/low: unavailable", L"Máxima/mínima: no disponibles", L"Max./min. indisponibles"), 3);
            cardLine(reading.details ? std::wstring(UiText(L"Humidity: ", L"Humedad: ", L"Humidité : ")) + WeatherNumber(reading.humidity) + L" %  ·  " +
                WeatherNumber(reading.wind) + (weatherConfig.imperial ? L" mph" : L" km/h") :
                UiText(L"Humidity/wind: unavailable", L"Humedad/viento: no disponibles", L"Humidité/vent indisponibles"), 4);
            const auto age = duration_cast<minutes>(system_clock::now() - reading.fetched).count();
            cardLine(std::wstring(UiText(L"Fetched ", L"Consultado hace ", L"Actualisé il y a ")) + std::to_wstring(std::max<decltype(age)>(0, age)) + L" min", 5, true);
            cardLine(reading.failed || WeatherStale(reading, weatherConfig) ?
                UiText(L"Previous reading · click to retry", L"Lectura anterior · pulsa para reintentar", L"Ancienne mesure · cliquer pour réessayer") :
                UiText(L"Click to refresh", L"Pulsa para actualizar", L"Cliquer pour actualiser"), 6, true);
        } else {
            cardLine(!WeatherConfigured(weatherConfig) ? UiText(L"Set latitude and longitude in Settings.", L"Configura latitud y longitud en Ajustes.", L"Définir latitude/longitude dans Réglages.") :
                reading.failed ? UiText(L"Weather unavailable · click to retry", L"Tiempo no disponible · pulsa para reintentar", L"Météo indisponible · réessayer") :
                UiText(L"Loading weather…", L"Consultando el tiempo…", L"Chargement de la météo…"), 2);
        }
        cardLine(L"Open-Meteo.com · CC BY 4.0", 7, true);
    }
    SelectObject(dc, oldFont);
    if (maskDc) SelectObject(maskDc, oldMaskFont);
    DeleteObject(heading);
    DeleteObject(tiny);
    DeleteObject(counterSmall);
    DeleteObject(small);
    DeleteObject(normal);
    GdiFlush();
    const size_t pixelCount = size_t(area.right) * area.bottom;
    CompositeLayer(canvas.pixels, maskDc ? mask.pixels : nullptr, pixelCount,
                   background, backgroundOnly ? opacity : 255);
    POINT origin{};
    SIZE size{area.right, area.bottom};
    // Keep a hit-testable surface at 0% so the panel can still be dragged.
    if (backgroundOnly && !opacity) {
        for (size_t index = 0; index < pixelCount; ++index)
            if (!canvas.pixels[index]) canvas.pixels[index] = 0x01000000;
    }
    const BYTE whole=BYTE(((view.config.transparentBackground ? 255 : opacity)*GlobalOpacity(view.config)+127)/255);
    BLENDFUNCTION blend{AC_SRC_OVER, 0, whole,
                        AC_SRC_ALPHA};
    if (view.notesSurface) BitBlt(destination, 0, 0, area.right, area.bottom, dc, 0, 0, SRCCOPY);
    else UpdateLayeredWindow(window, nullptr, nullptr, &size, dc, &origin, 0, &blend, ULW_ALPHA);
    EndPaint(window, &paint);
}

LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_NCCREATE) {
        auto* create = reinterpret_cast<CREATESTRUCTW*>(lParam);
        SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(create->lpCreateParams));
    }
    auto* view = reinterpret_cast<View*>(GetWindowLongPtrW(window, GWLP_USERDATA));
    if (!view) return DefWindowProcW(window, message, wParam, lParam);
    switch (message) {
        case SettingsMessage: {
            auto previousMode = view->config.initialView;
            {
                std::lock_guard lock(dataMutex);
                view->config = pending;
            }
            if (previousMode != view->config.initialView) view->ChangeMode(view->config.initialView);
            {
                const LanguageScope language(view->config.language);
                SetWindowTextW(window, UiText(L"Desktop Calendar", L"Calendario de escritorio", L"Calendrier de bureau"));
            }
            view->weatherHovered = false;
            ApplyAppearance(window, *view);
            [[fallthrough]];
        }
        case RefreshMessage:
            view->CloseDetails();
            view->hovered.reset();
            view->eventTargets.clear();
            SyncRefreshAnimation(window, *view);
            InvalidateRect(window, nullptr, FALSE);
            return 0;
        case WeatherMessage:
            InvalidateRect(window, nullptr, FALSE);
            return 0;
        case WM_TIMER: {
            if (wParam == NotesSaveTimerId) { SaveNotes(window, *view); return 0; }
            if (wParam == RefreshAnimationTimerId) {
                SyncRefreshAnimation(window, *view);
                if (view->refreshAnimating)
                    view->refreshFrame = (view->refreshFrame + 1) % RefreshAnimationFrames;
                const auto area = LayoutToolbar(view->width, LayoutHeader(view->config, view->width), view->config.theme).refresh;
                const RECT pixels{view->Scale(area.left), view->Scale(area.top),
                    view->Scale(area.right), view->Scale(area.bottom)};
                InvalidateRect(window, &pixels, FALSE);
                return 0;
            }
            SYSTEMTIME local{};
            GetLocalTime(&local);
            if (ClockStamp(local) != view->clockStamp &&
                (view->config.showClock || ClockStamp(local) / 1440 != view->clockStamp / 1440)) {
                if (ClockStamp(local) / 1440 != view->clockStamp / 1440 && weatherWakeEvent) SetEvent(weatherWakeEvent);
                InvalidateRect(window, nullptr, FALSE);
            }
            return 0;
        }
        case WM_EXITSIZEMOVE:
            if (view->positioned) SavePosition(window);
            return 0;
        case WM_TIMECHANGE:
            if (weatherWakeEvent) SetEvent(weatherWakeEvent);
            InvalidateRect(window, nullptr, FALSE);
            return 0;
        case WM_POWERBROADCAST:
            if (wParam == PBT_APMRESUMEAUTOMATIC && weatherWakeEvent) SetEvent(weatherWakeEvent);
            return TRUE;
        case WM_PAINT:
            Paint(window, *view);
            return 0;
        case WM_COMMAND:
            if (reinterpret_cast<HWND>(lParam) == view->notesEditor && view->notesEditor) {
                if (HIWORD(wParam) == EN_CHANGE) ReadNotesEditor(window, *view);
                else if (HIWORD(wParam) == EN_MAXTEXT || HIWORD(wParam) == EN_ERRSPACE) {
                    view->notesLimitReached = true;
                    InvalidateRect(window, nullptr, FALSE);
                }
                return 0;
            }
            break;
        case WM_CTLCOLOREDIT:
        case WM_CTLCOLORSTATIC:
            if (reinterpret_cast<HWND>(lParam) == view->notesEditor && view->notesEditor) {
                const auto palette = PaletteFor(view->config);
                SetTextColor(reinterpret_cast<HDC>(wParam), ReadableColor(palette.text,palette.chrome));
                SetBkColor(reinterpret_cast<HDC>(wParam), palette.chrome);
                return reinterpret_cast<LRESULT>(view->notesBrush ? view->notesBrush : GetStockObject(WHITE_BRUSH));
            }
            break;
        case WM_MOUSEACTIVATE:
            return view->mode == Mode::Notes ? MA_ACTIVATE : MA_NOACTIVATE;
        case WM_DPICHANGED:
            view->dpi = HIWORD(wParam);
            ApplyAppearance(window, *view);
            return 0;
        case WM_DISPLAYCHANGE:
        case WM_SETTINGCHANGE:
            ApplyAppearance(window, *view);
            return 0;
        case WM_NCHITTEST: {
            POINT point{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            ScreenToClient(window, &point);
            const auto header = LayoutHeader(view->config, view->width);
            const POINT logical{MulDiv(point.x, 96, view->dpi), MulDiv(point.y, 96, view->dpi)};
            if (view->config.weather.enabled && PtInRect(&header.weather, logical)) return HTCLIENT;
            if (ToolbarContains(LayoutToolbar(view->width, header, view->config.theme), logical)) return HTCLIENT;
            if (!view->interactionLocked && (PtInRect(&header.period, logical) ||
                (point.y >= 0 && point.y < view->Scale(header.toolbarTop))))
                return HTCAPTION;
            return HTCLIENT;
        }
        case WM_MOUSEMOVE: {
            const POINT point{MulDiv(GET_X_LPARAM(lParam), 96, view->dpi), MulDiv(GET_Y_LPARAM(lParam), 96, view->dpi)};
            const auto header = LayoutHeader(view->config, view->width);
            const auto target = InteractiveArea(*view, point);
            const bool changed = target.has_value() != view->hovered.has_value() ||
                (target && view->hovered && !EqualRect(&*target, &*view->hovered));
            view->hovered = target;
            const bool hovered = view->mode != Mode::Notes && view->config.weather.enabled && PtInRect(&header.weather, point);
            if (changed || hovered != view->weatherHovered) {
                view->weatherHovered = hovered;
                InvalidateRect(window, nullptr, FALSE);
            }
            if (hovered || target) {
                TRACKMOUSEEVENT tracking{sizeof(tracking), TME_LEAVE, window, 0};
                TrackMouseEvent(&tracking);
            }
            return 0;
        }
        case WM_SETCURSOR:
            if (LOWORD(lParam) == HTCLIENT) {
                POINT point{}; GetCursorPos(&point); ScreenToClient(window, &point);
                point = {MulDiv(point.x, 96, view->dpi), MulDiv(point.y, 96, view->dpi)};
                if (InteractiveArea(*view, point)) {
                    SetCursor(LoadCursorW(nullptr, IDC_HAND)); return TRUE;
                }
            }
            break;
        case WM_MOUSELEAVE:
        case WM_NCMOUSEMOVE:
            if (view->weatherHovered || view->hovered) {
                view->weatherHovered = false;
                view->hovered.reset();
                InvalidateRect(window, nullptr, FALSE);
            }
            return 0;
        case WM_LBUTTONUP: {
            int x = MulDiv(GET_X_LPARAM(lParam), 96, view->dpi);
            int y = MulDiv(GET_Y_LPARAM(lParam), 96, view->dpi);
            int width = view->width;
            const auto header = LayoutHeader(view->config, width);
            const auto toolbar = LayoutToolbar(width, header, view->config.theme);
            const POINT point{x, y};
            if (PtInRect(&toolbar.lock, point)) {
                view->interactionLocked = !view->interactionLocked;
                view->hovered.reset();
                Wh_SetIntValue(L"interactionLocked", view->interactionLocked);
                if (view->notesEditor) SendMessageW(view->notesEditor, EM_SETREADONLY, view->interactionLocked, 0);
                InvalidateRect(window, nullptr, FALSE);
                return 0;
            }
            if (view->interactionLocked) return 0;
            const auto notesTab = NotesTab(*view), save = NotesSaveButton(*view);
            if (PtInRect(&notesTab, point)) {
                view->ChangeMode(Mode::Notes);
                view->weatherHovered = false;
                ApplyAppearance(window, *view);
                if (view->notesEditor) { SetForegroundWindow(window); SetFocus(view->notesEditor); }
                return 0;
            }
            if (view->mode == Mode::Notes && PtInRect(&save, point)) { SaveNotes(window, *view); return 0; }
            if (view->eventDetails && y >= header.gridTop) {
                if (PtInRect(&view->detailsClose, point)) view->CloseDetails();
                else if (PtInRect(&view->detailsPrevious, point)) view->ScrollDetails(-120);
                else if (PtInRect(&view->detailsNext, point)) view->ScrollDetails(120);
                InvalidateRect(window, nullptr, FALSE);
                return 0;
            }
            if (view->config.weather.enabled && PtInRect(&header.weather, point)) {
                if (weatherWakeEvent) SetEvent(weatherWakeEvent);
                return 0;
            }
            for (int index = 0; index < 6; ++index) {
                const auto area = toolbar.Tab(index);
                if (PtInRect(&area, point)) {
                    view->ChangeMode(Mode(index));
                    ApplyAppearance(window, *view);
                    InvalidateRect(window, nullptr, FALSE);
                    return 0;
                }
            }
            if (view->mode == Mode::Notes) {
                if (PtInRect(&toolbar.refresh, point)) {
                    if (wakeEvent) SetEvent(wakeEvent);
                    if (weatherWakeEvent) SetEvent(weatherWakeEvent);
                }
                return 0;
            }
            if (PtInRect(&toolbar.previous, point)) view->Navigate(-1);
            else if (PtInRect(&toolbar.today, point)) view->Select(Today());
            else if (PtInRect(&toolbar.next, point)) view->Navigate(1);
            else if (PtInRect(&toolbar.refresh, point)) {
                SetEvent(wakeEvent);
                if (weatherWakeEvent) SetEvent(weatherWakeEvent);
            }
            else if (PtInRect(&view->agendaPrevious, point)) view->ScrollAgenda(-1);
            else if (PtInRect(&view->agendaNext, point)) view->ScrollAgenda(1);
            else {
                const auto eventHit = std::ranges::find_if(view->eventTargets, [&](const View::EventTarget& target) {
                    return PtInRect(&target.area, point);
                });
                if (eventHit != view->eventTargets.end()) {
                    view->eventDetails = *eventHit; // Snapshot; never retain pointers into a refreshed feed.
                    view->detailsOffset = 0;
                    view->weatherHovered = false;
                    InvalidateRect(window, nullptr, FALSE);
                    return 0;
                }
                auto hit = std::ranges::find_if(view->dayTargets, [&](const View::DayTarget& target) {
                    return PtInRect(&target.area, {x, y});
                });
                if (hit != view->dayTargets.end()) {
                    const auto previousMode = view->mode;
                    view->Select(hit->day);
                    if (view->mode == Mode::Month) view->ChangeMode(Mode::Day);
                    else if (view->mode == Mode::Year) view->ChangeMode(Mode::Month);
                    if (view->mode != previousMode && FamilyOf(view->config.theme) != VisualFamily::Original)
                        ApplyAppearance(window, *view);
                }
            }
            InvalidateRect(window, nullptr, FALSE);
            return 0;
        }
        case WM_MOUSEWHEEL: {
            if (view->interactionLocked) return 0;
            if (view->mode == Mode::Notes) {
                if (view->notesEditor) SendMessageW(view->notesEditor, WM_MOUSEWHEEL, wParam, lParam);
                return 0;
            }
            POINT point{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            ScreenToClient(window, &point);
            int direction = GET_WHEEL_DELTA_WPARAM(wParam) > 0 ? -1 : 1;
            if (view->eventDetails) view->ScrollDetails(direction * 60);
            else if (view->agendaTop && point.y >= view->Scale(view->agendaTop))
                view->ScrollAgenda(direction);
            else view->Navigate(direction);
            InvalidateRect(window, nullptr, FALSE);
            return 0;
        }
        case WM_CLOSE:
            return 0;
        case WM_QUERYENDSESSION:
            SaveNotes(window, *view);
            return TRUE;
        case WM_ENDSESSION:
            if (wParam) SaveNotes(window, *view);
            return 0;
        case WM_DESTROY:
            SaveNotes(window, *view);
            KillTimer(window, NotesSaveTimerId);
            return 0;
        case WM_NCDESTROY:
            if (view->notesFont) { DeleteObject(view->notesFont); view->notesFont = nullptr; }
            if (view->notesBrush) { DeleteObject(view->notesBrush); view->notesBrush = nullptr; }
            break;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

DWORD WINAPI UiLoop(void*) {
    HINSTANCE module{};
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                       GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<PCWSTR>(WindowClass), &module);
    WNDCLASSW windowClass{};
    windowClass.lpfnWndProc = WindowProc;
    windowClass.hInstance = module;
    windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    windowClass.lpszClassName = WindowClass;
    ATOM registered = RegisterClassW(&windowClass);
    HWND window = nullptr;
    View view{};
    {
        std::lock_guard lock(dataMutex);
        view.config = pending;
    }
    view.mode = view.config.initialView;
    const LanguageScope language(view.config.language);
    view.interactionLocked = Wh_GetIntValue(L"interactionLocked", 0) != 0;
    if (registered) {
        window = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
            WindowClass, UiText(L"Desktop Calendar", L"Calendario de escritorio", L"Calendrier de bureau"), WS_POPUP,
            0, 0, 1, 1, nullptr, nullptr, module, &view);
    }
    if (window) {
        view.dpi = GetDpiForWindow(window);
        ApplyAppearance(window, view);
        ShowWindow(window, SW_SHOWNOACTIVATE);
        InvalidateRect(window, nullptr, FALSE);
        SetTimer(window, ClockTimerId, 1000, nullptr);
        widget = window;
    }
    SetEvent(readyEvent);
    if (window) {
        while (!StopRequested() &&
               MsgWaitForMultipleObjects(1, &stopEvent, FALSE, INFINITE, QS_ALLINPUT) == WAIT_OBJECT_0 + 1) {
            MSG msg;
            while (WaitForSingleObject(stopEvent, 0) == WAIT_TIMEOUT &&
                   PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        }
        widget = nullptr;
        if (view.positioned) SavePosition(window);
        DestroyWindow(window);
    }
    if (registered) UnregisterClassW(WindowClass, module);
    return 0;
}

void Stop() {
    if (stopEvent) SetEvent(stopEvent);
    for (HANDLE thread : {fetchThread, weatherThread, uiThread})
        if (thread) WaitForSingleObject(thread, INFINITE);
    for (HANDLE handle : {fetchThread, weatherThread, uiThread, stopEvent, wakeEvent, weatherWakeEvent, readyEvent})
        if (handle) CloseHandle(handle);
    fetchThread = uiThread = stopEvent = wakeEvent = readyEvent = nullptr;
    weatherThread = weatherWakeEvent = nullptr;
    feeds.clear();
    weatherReading = {};
}
}  // namespace

BOOL WhTool_ModInit() {
    LoadSettings();
    stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    wakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    weatherWakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!stopEvent || !wakeEvent || !weatherWakeEvent || !readyEvent) { Stop(); return FALSE; }
    uiThread = CreateThread(nullptr, 0, UiLoop, nullptr, 0, nullptr);
    if (uiThread) {
        WaitForSingleObject(readyEvent, INFINITE);
        if (widget) {
            fetchThread = CreateThread(nullptr, 0, FetchLoop, nullptr, 0, nullptr);
            weatherThread = CreateThread(nullptr, 0, WeatherLoop, nullptr, 0, nullptr);
        }
    }
    if (!widget || !fetchThread || !weatherThread) {
        Wh_Log(L"Could not start the desktop calendar");
        Stop();
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    if (!stopEvent) return;
    LoadSettings();
    PostMessageW(widget.load(), SettingsMessage, 0, 0);
    SetEvent(wakeEvent);
    SetEvent(weatherWakeEvent);
}

void WhTool_ModUninit() {
    Stop();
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
