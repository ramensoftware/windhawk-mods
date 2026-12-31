// ==WindhawkMod==
// @id              animated-gradient-borders
// @name            Animated Gradient Window Borders
// @name:pt-PT      Contornos Animados de Janelas com Degradé
// @name:pt-BR      Bordas Animadas com Gradiente para Janelas
// @name:fr-FR      Bordures animées en dégradé pour fenêtres
// @name:de-DE      Animierte Farbverlaufsrahmen für Fenster
// @name:it-IT      Bordi animati con sfumatura per finestre
// @name:es-ES      Bordes animados con degradado para ventanas
// @description     Adds animated rainbow-gradient borders to application windows, including fullscreen windows.
// @description:pt-PT Adiciona contornos animados em degradé arco-íris às janelas de aplicações, incluindo janelas em ecrã inteiro.
// @description:pt-BR Adiciona bordas animadas com gradiente arco-íris às janelas de aplicativos, incluindo janelas em tela cheia.
// @description:fr-FR Ajoute des bordures animées en dégradé arc-en-ciel aux fenêtres d'applications, y compris en plein écran.
// @description:de-DE Fügt animierte Regenbogen-Farbverlaufsrahmen für Anwendungsfenster hinzu, auch im Vollbildmodus.
// @description:it-IT Aggiunge bordi animati con sfumatura arcobaleno alle finestre delle applicazioni, anche a schermo intero.
// @description:es-ES Añade bordes animados con degradado arcoíris a las ventanas de las aplicaciones, incluidas las de pantalla completa.
// @version         2.30
// @license         MIT
// @author          amix4all
// @github          https://github.com/amix4all
// @homepage        https://www.instagram.com/bitsyflicks/
// @include         windhawk.exe
// @compilerOptions -ld2d1 -ldcomp -ldxgi -ld3d11 -ldwmapi -lshcore -lshell32 -luuid -lgdi32
// ==/WindhawkMod==

// ==WindhawkModSettings==
/*
- border:
  - borderWidth: 5
    $name: Border Width (px)
    $name:pt-PT: Largura do contorno (px)
    $name:pt-BR: Largura da borda (px)
    $name:fr-FR: Largeur du contour (px)
    $name:de-DE: Rahmenbreite (px)
    $name:it-IT: Spessore del bordo (px)
    $name:es-ES: Ancho del borde (px)
    $description: Sets the thickness of the animated border.
    $description:pt-PT: Define a espessura do contorno animado.
    $description:pt-BR: Define a espessura da borda animada.
    $description:fr-FR: Définit l'épaisseur de la bordure animée.
    $description:de-DE: Legt die Stärke des animierten Rahmens fest.
    $description:it-IT: Imposta lo spessore del bordo animato.
    $description:es-ES: Define el grosor del borde animado.
  - borderOffset: 0
    $name: Border Offset (px)
    $name:pt-PT: Deslocamento do contorno (px)
    $name:pt-BR: Deslocamento da borda (px)
    $name:fr-FR: Décalage du contour (px)
    $name:de-DE: Rahmenversatz (px)
    $name:it-IT: Scostamento del bordo (px)
    $name:es-ES: Desplazamiento del borde (px)
    $description: Positive values move the border outward; negative values move it inward.
    $description:pt-PT: Valores positivos deslocam o contorno para fora; valores negativos deslocam-no para dentro.
    $description:pt-BR: Valores positivos deslocam a borda para fora; valores negativos deslocam para dentro.
    $description:fr-FR: Les valeurs positives déplacent la bordure vers l'extérieur ; les valeurs négatives vers l'intérieur.
    $description:de-DE: Positive Werte verschieben den Rahmen nach außen, negative Werte nach innen.
    $description:it-IT: I valori positivi spostano il bordo verso l'esterno, quelli negativi verso l'interno.
    $description:es-ES: Los valores positivos desplazan el borde hacia fuera; los negativos, hacia dentro.
  - strokeAlignment: center
    $name: Stroke Alignment
    $name:pt-PT: Alinhamento do contorno
    $name:pt-BR: Alinhamento da borda
    $options:
    - center: Center
    - inside: Inside
    - outside: Outside
    $options:pt-BR:
    - center: Centralizado
    - inside: Interno
    - outside: Externo
    $description: Choose whether the stroke is centered on, inside, or outside the window outline.
    $description:pt-PT: Define se o contorno fica centrado, para dentro ou para fora do limite da janela.
    $description:pt-BR: Define se a borda fica centralizada, para dentro ou para fora do limite da janela.
    $name:fr-FR: Alignement du contour
    $name:de-DE: Rahmenausrichtung
    $name:it-IT: Allineamento del bordo
    $name:es-ES: Alineación del borde
    $description:fr-FR: Choisit si le contour est centré, à l'intérieur ou à l'extérieur du bord de la fenêtre.
    $description:de-DE: Legt fest, ob der Rahmen zentriert, innen oder außen am Fensterrand liegt.
    $description:it-IT: Sceglie se il bordo è centrato, all'interno o all'esterno del contorno della finestra.
    $description:es-ES: Elige si el borde está centrado, por dentro o por fuera del contorno de la ventana.
    $options:pt-PT:
    - center: Centrado
    - inside: Interior
    - outside: Exterior
    $options:fr-FR:
    - center: Centré
    - inside: Intérieur
    - outside: Extérieur
    $options:de-DE:
    - center: Zentriert
    - inside: Innen
    - outside: Außen
    $options:it-IT:
    - center: Centrato
    - inside: Interno
    - outside: Esterno
    $options:es-ES:
    - center: Centrado
    - inside: Interior
    - outside: Exterior
  - lineStyle: solid
    $name: Line Style
    $name:pt-PT: Estilo da linha
    $name:pt-BR: Estilo da linha
    $options:
    - solid: Solid
    - dashed: Dashed
    - dotted: Dotted
    - double: Double
    - offset: Offset Path
    - variable: Variable Width
    $options:pt-BR:
    - solid: Sólida
    - dashed: Tracejada
    - dotted: Pontilhada
    - double: Dupla
    - offset: Deslocada
    - variable: Largura variável
    $description: Choose a solid, dashed, dotted, double, offset, or variable-width outline.
    $description:pt-PT: Escolhe uma linha sólida, tracejada, pontilhada, dupla, deslocada ou de largura variável.
    $description:pt-BR: Escolha uma borda sólida, tracejada, pontilhada, dupla, deslocada ou de largura variável.
    $name:fr-FR: Style de ligne
    $name:de-DE: Linienstil
    $name:it-IT: Stile della linea
    $name:es-ES: Estilo de línea
    $description:fr-FR: Choisit un contour plein, tireté, pointillé, double, décalé ou à largeur variable.
    $description:de-DE: Wählt eine durchgezogene, gestrichelte, gepunktete, doppelte, versetzte oder breitenvariable Linie.
    $description:it-IT: Scegli un contorno continuo, tratteggiato, punteggiato, doppio, spostato o a larghezza variabile.
    $description:es-ES: Elige un contorno sólido, discontinuo, punteado, doble, desplazado o de ancho variable.
    $options:pt-PT:
    - solid: Sólida
    - dashed: Tracejada
    - dotted: Pontilhada
    - double: Dupla
    - offset: Deslocada
    - variable: Largura variável
    $options:fr-FR:
    - solid: Pleine
    - dashed: Tiretée
    - dotted: Pointillée
    - double: Double
    - offset: Décalée
    - variable: Largeur variable
    $options:de-DE:
    - solid: Durchgezogen
    - dashed: Gestrichelt
    - dotted: Gepunktet
    - double: Doppelt
    - offset: Versetzt
    - variable: Variable Breite
    $options:it-IT:
    - solid: Continua
    - dashed: Tratteggiata
    - dotted: Punteggiata
    - double: Doppia
    - offset: Spostata
    - variable: Larghezza variabile
    $options:es-ES:
    - solid: Sólida
    - dashed: Discontinua
    - dotted: Punteada
    - double: Doble
    - offset: Desplazada
    - variable: Ancho variable
  - windowCorners: unchanged
    $name: Window Corners (Windows only offers these styles)
    $name:pt-PT: Cantos das janelas (o Windows só permite estes estilos)
    $name:pt-BR: Cantos das janelas (o Windows só permite estes estilos)
    $name:fr-FR: Coins des fenêtres (Windows n'offre que ces styles)
    $name:de-DE: Fensterecken (Windows bietet nur diese Stile)
    $name:it-IT: Angoli delle finestre (Windows offre solo questi stili)
    $name:es-ES: Esquinas de las ventanas (Windows solo ofrece estos estilos)
    $description: Windows only lets you choose between these corner styles for windows, so a free radius is not possible. For another radius, use a mod such as Custom Window Corner Radius and set the same value in Border Corner Radius. This option sets the style of the windows themselves, and the border follows the same corners. The windows are restored when the mod is turned off. Needs Windows 11.
    $description:pt-PT: O Windows só permite escolher entre estes estilos para os cantos das janelas, por isso não é possível um raio livre. Para outro raio, usa um mod como o Custom Window Corner Radius e define o mesmo valor em Raio dos cantos do contorno. Esta opção define o estilo das próprias janelas e o contorno acompanha os mesmos cantos. As janelas são restauradas quando o mod é desligado. Requer o Windows 11.
    $description:pt-BR: O Windows só permite escolher entre estes estilos para os cantos das janelas, então não é possível um raio livre. Para outro raio, use um mod como o Custom Window Corner Radius e defina o mesmo valor em Raio dos cantos da borda. Esta opção define o estilo das próprias janelas e a borda acompanha os mesmos cantos. As janelas são restauradas quando o mod é desligado. Requer o Windows 11.
    $description:fr-FR: Windows ne propose que ces styles pour les coins des fenêtres, un rayon libre n'est donc pas possible. Pour un autre rayon, utilisez un mod comme Custom Window Corner Radius et indiquez la même valeur dans Rayon des coins du contour. Cette option règle le style des fenêtres elles-mêmes et la bordure suit les mêmes coins. Les fenêtres sont rétablies lorsque le mod est désactivé. Nécessite Windows 11.
    $description:de-DE: Windows erlaubt für Fensterecken nur diese Stile, ein freier Radius ist daher nicht möglich. Für einen anderen Radius nutze einen Mod wie Custom Window Corner Radius und trage denselben Wert bei Eckenradius des Rahmens ein. Diese Option legt den Stil der Fenster selbst fest, und der Rahmen folgt denselben Ecken. Beim Deaktivieren des Mods werden die Fenster zurückgesetzt. Erfordert Windows 11.
    $description:it-IT: Windows consente solo questi stili per gli angoli delle finestre, quindi un raggio libero non è possibile. Per un altro raggio usa un mod come Custom Window Corner Radius e imposta lo stesso valore in Raggio degli angoli del bordo. Questa opzione imposta lo stile delle finestre stesse e il bordo segue gli stessi angoli. Le finestre vengono ripristinate quando il mod viene disattivato. Richiede Windows 11.
    $description:es-ES: Windows solo permite elegir entre estos estilos para las esquinas de las ventanas, así que no es posible un radio libre. Para otro radio, usa un mod como Custom Window Corner Radius y pon el mismo valor en Radio de las esquinas del borde. Esta opción define el estilo de las propias ventanas y el borde sigue las mismas esquinas. Las ventanas se restauran cuando el mod se desactiva. Requiere Windows 11.
    $options:
    - unchanged: Leave as is
    - round: Rounded
    - small: Slightly rounded
    - square: Square
    $options:pt-PT:
    - unchanged: Deixar como está
    - round: Arredondados
    - small: Pouco arredondados
    - square: Retos
    $options:pt-BR:
    - unchanged: Deixar como está
    - round: Arredondados
    - small: Pouco arredondados
    - square: Retos
    $options:fr-FR:
    - unchanged: Laisser tel quel
    - round: Arrondis
    - small: Légèrement arrondis
    - square: Carrés
    $options:de-DE:
    - unchanged: Unverändert lassen
    - round: Abgerundet
    - small: Leicht abgerundet
    - square: Eckig
    $options:it-IT:
    - unchanged: Lascia invariato
    - round: Arrotondati
    - small: Leggermente arrotondati
    - square: Quadrati
    $options:es-ES:
    - unchanged: Dejar como está
    - round: Redondeadas
    - small: Poco redondeadas
    - square: Cuadradas
  - borderRadius: 8
    $name: Border Corner Radius (px)
    $name:pt-PT: Raio dos cantos do contorno (px)
    $name:pt-BR: Raio dos cantos da borda (px)
    $name:fr-FR: Rayon des coins du contour (px)
    $name:de-DE: Eckenradius des Rahmens (px)
    $name:it-IT: Raggio degli angoli del bordo (px)
    $name:es-ES: Radio de las esquinas del borde (px)
    $description: Roundness of the border corners, from 0 to 45. It is also the radius of the corner masks of fullscreen and maximized windows. It does not change the windows themselves. Use the same value as your windows, for example the one from the Custom Window Corner Radius mod. Windows 11 rounds windows by 8 px, or 4 px with Slightly rounded.
    $description:pt-PT: Arredondamento dos cantos do contorno, de 0 a 45. É também o raio das máscaras dos cantos das janelas em ecrã inteiro e maximizadas. Não altera as próprias janelas. Usa o mesmo valor das tuas janelas, por exemplo o do mod Custom Window Corner Radius. O Windows 11 arredonda as janelas com 8 px, ou 4 px em Pouco arredondados.
    $description:pt-BR: Arredondamento dos cantos da borda, de 0 a 45. É também o raio das máscaras dos cantos das janelas em tela cheia e maximizadas. Não altera as próprias janelas. Use o mesmo valor das suas janelas, por exemplo o do mod Custom Window Corner Radius. O Windows 11 arredonda as janelas com 8 px, ou 4 px em Pouco arredondados.
    $description:fr-FR: Arrondi des coins de la bordure, de 0 à 45. C'est aussi le rayon des masques de coins des fenêtres en plein écran et agrandies. Cela ne modifie pas les fenêtres elles-mêmes. Utilisez la même valeur que vos fenêtres, par exemple celle du mod Custom Window Corner Radius. Windows 11 arrondit les fenêtres de 8 px, ou 4 px en Légèrement arrondis.
    $description:de-DE: Rundung der Rahmenecken, von 0 bis 45. Das ist auch der Radius der Eckenmasken von Vollbild- und maximierten Fenstern. Die Fenster selbst ändern sich dadurch nicht. Verwende denselben Wert wie bei deinen Fenstern, zum Beispiel den aus dem Mod Custom Window Corner Radius. Windows 11 rundet Fenster mit 8 px, bei Leicht abgerundet mit 4 px.
    $description:it-IT: Arrotondamento degli angoli del bordo, da 0 a 45. È anche il raggio delle maschere degli angoli delle finestre a schermo intero e ingrandite. Non modifica le finestre stesse. Usa lo stesso valore delle tue finestre, ad esempio quello del mod Custom Window Corner Radius. Windows 11 arrotonda le finestre di 8 px, o 4 px con Leggermente arrotondati.
    $description:es-ES: Redondeo de las esquinas del borde, de 0 a 45. Es también el radio de las máscaras de las esquinas de las ventanas a pantalla completa y maximizadas. No cambia las propias ventanas. Usa el mismo valor que tus ventanas, por ejemplo el del mod Custom Window Corner Radius. Windows 11 redondea las ventanas con 8 px, o 4 px con Poco redondeadas.
  - keepInsideScreen: true
    $name: Keep Border Inside the Screen
    $name:pt-PT: Manter o contorno dentro do ecrã
    $name:pt-BR: Manter a borda dentro da tela
    $name:fr-FR: Garder la bordure à l'intérieur de l'écran
    $name:de-DE: Rahmen innerhalb des Bildschirms halten
    $name:it-IT: Mantieni il bordo dentro lo schermo
    $name:es-ES: Mantener el borde dentro de la pantalla
    $description: When a window touches the edge of the screen, the border is drawn inward instead of being cut off by the edge. Edges shared with another monitor are not affected.
    $description:pt-PT: Quando uma janela toca no limite do ecrã, o contorno é desenhado para dentro em vez de ficar cortado pelo limite. Os limites partilhados com outro monitor não são afetados.
    $description:pt-BR: Quando uma janela encosta na borda da tela, a borda é desenhada para dentro em vez de ficar cortada pelo limite. Os limites compartilhados com outro monitor não são afetados.
    $description:fr-FR: Lorsqu'une fenêtre touche le bord de l'écran, la bordure est dessinée vers l'intérieur au lieu d'être coupée par le bord. Les bords partagés avec un autre écran ne sont pas concernés.
    $description:de-DE: Berührt ein Fenster den Bildschirmrand, wird der Rahmen nach innen gezeichnet, statt abgeschnitten zu werden. Ränder zu einem weiteren Monitor sind nicht betroffen.
    $description:it-IT: Quando una finestra tocca il bordo dello schermo, il bordo viene disegnato verso l'interno invece di essere tagliato. I lati condivisi con un altro monitor non sono interessati.
    $description:es-ES: Cuando una ventana toca el borde de la pantalla, el borde se dibuja hacia dentro en lugar de quedar cortado. Los bordes compartidos con otro monitor no se ven afectados.
  - glowBlur: 6
    $name: Glow Blur
    $name:pt-PT: Desfoque do brilho
    $name:pt-BR: Desfoque do brilho
    $name:fr-FR: Flou de la lueur
    $name:de-DE: Weichzeichnung des Leuchteffekts
    $name:it-IT: Sfocatura del bagliore
    $name:es-ES: Desenfoque del resplandor
    $description: Controls the softness of the glow; zero disables it.
    $description:pt-PT: Controla a suavidade do brilho; zero desativa-o.
    $description:pt-BR: Controla a suavidade do brilho; zero desativa o efeito.
    $description:fr-FR: Contrôle la douceur de la lueur ; zéro la désactive.
    $description:de-DE: Steuert die Weichheit des Leuchteffekts; null deaktiviert ihn.
    $description:it-IT: Controlla la morbidezza del bagliore; zero lo disattiva.
    $description:es-ES: Controla la suavidad del resplandor; cero lo desactiva.
  - glowPulse: false
    $name: Pulsing Glow
    $name:pt-PT: Brilho pulsante
    $name:pt-BR: Brilho pulsante
    $name:fr-FR: Lueur pulsante
    $name:de-DE: Pulsierender Leuchteffekt
    $name:it-IT: Bagliore pulsante
    $name:es-ES: Resplandor pulsante
    $description: Makes the glow of the active window softly breathe. Requires Glow Blur above zero.
    $description:pt-PT: Faz o brilho da janela ativa pulsar suavemente. Requer desfoque do brilho superior a zero.
    $description:pt-BR: Faz o brilho da janela ativa pulsar suavemente. Requer desfoque do brilho maior que zero.
    $description:fr-FR: Fait pulser doucement la lueur de la fenêtre active. Nécessite un flou de la lueur supérieur à zéro.
    $description:de-DE: Lässt den Leuchteffekt des aktiven Fensters sanft pulsieren. Erfordert eine Weichzeichnung größer als null.
    $description:it-IT: Fa pulsare dolcemente il bagliore della finestra attiva. Richiede una sfocatura del bagliore maggiore di zero.
    $description:es-ES: Hace que el resplandor de la ventana activa pulse suavemente. Requiere un desenfoque del resplandor mayor que cero.
  - glowPulseSpeedMs: 3000
    $name: Pulse Period (ms)
    $name:pt-PT: Período do pulso (ms)
    $name:pt-BR: Período do pulso (ms)
    $name:fr-FR: Période de pulsation (ms)
    $name:de-DE: Pulsdauer (ms)
    $name:it-IT: Periodo della pulsazione (ms)
    $name:es-ES: Periodo del pulso (ms)
    $description: Duration of one full pulse cycle.
    $description:pt-PT: Duração de um ciclo completo de pulsação.
    $description:pt-BR: Duração de um ciclo completo de pulsação.
    $description:fr-FR: Durée d'un cycle de pulsation complet.
    $description:de-DE: Dauer eines vollständigen Pulszyklus.
    $description:it-IT: Durata di un ciclo completo di pulsazione.
    $description:es-ES: Duración de un ciclo completo de pulsación.
  $name: Border
  $name:pt-PT: Contorno
  $name:pt-BR: Borda
  $name:fr-FR: Bordure
  $name:de-DE: Rahmen
  $name:it-IT: Bordo
  $name:es-ES: Borde
- fullscreen:
  - roundScreenCorners: true
    $name: Round Corners of Fullscreen and Maximized Windows (black corners; turn off for games)
    $name:pt-PT: Arredondar os cantos de janelas em ecrã inteiro e maximizadas (cantos pretos; desliga nos jogos)
    $name:pt-BR: Arredondar os cantos de janelas em tela cheia e maximizadas (cantos pretos; desligue nos jogos)
    $name:fr-FR: Arrondir les coins des fenêtres plein écran et agrandies (coins noirs ; à désactiver pour les jeux)
    $name:de-DE: Ecken von Vollbild- und maximierten Fenstern abrunden (schwarze Ecken; bei Spielen ausschalten)
    $name:it-IT: Arrotonda gli angoli delle finestre a schermo intero e ingrandite (angoli neri; disattiva nei giochi)
    $name:es-ES: Redondear las esquinas de ventanas a pantalla completa y maximizadas (esquinas negras; desactiva en juegos)
    $description: Windows cannot round a fullscreen or maximized window, so the mod covers the four corners of the active one with small black quarter-circle masks drawn on top, using the Border Corner Radius value, and the border follows them. The corners are really black pixels, so turn this off if you do not want that. The masks are small windows on top of everything in those corners, so they can add latency to games and videos in borderless fullscreen. They stay clear of the taskbar.
    $description:pt-PT: O Windows não consegue arredondar uma janela em ecrã inteiro ou maximizada, por isso o mod tapa os quatro cantos da janela ativa com pequenas máscaras pretas em quarto de círculo, desenhadas por cima, com o valor de Raio dos cantos do contorno, e o contorno acompanha-as. Os cantos são mesmo pixels pretos; desliga se não quiseres isso. As máscaras são pequenas janelas por cima de tudo nesses cantos, por isso podem aumentar a latência em jogos e vídeos em ecrã inteiro sem margens. Não cobrem a barra de tarefas.
    $description:pt-BR: O Windows não consegue arredondar uma janela em tela cheia ou maximizada, então o mod cobre os quatro cantos da janela ativa com pequenas máscaras pretas em quarto de círculo, desenhadas por cima, com o valor de Raio dos cantos da borda, e a borda as acompanha. Os cantos são pixels pretos de verdade; desligue se não quiser isso. As máscaras são pequenas janelas por cima de tudo nesses cantos, então podem aumentar a latência em jogos e vídeos em tela cheia sem bordas. Elas não cobrem a barra de tarefas.
    $description:fr-FR: Windows ne peut pas arrondir une fenêtre plein écran ou agrandie ; le mod recouvre donc les quatre coins de la fenêtre active avec de petits masques noirs en quart de cercle, dessinés par-dessus, avec la valeur de Rayon des coins du contour, et la bordure les suit. Les coins sont de vrais pixels noirs ; désactivez l'option si vous ne le souhaitez pas. Les masques sont de petites fenêtres au-dessus de tout dans ces coins ; ils peuvent donc ajouter de la latence aux jeux et vidéos en plein écran sans bordure. Ils ne recouvrent pas la barre des tâches.
    $description:de-DE: Windows kann ein Vollbild- oder maximiertes Fenster nicht abrunden. Der Mod deckt daher die vier Ecken des aktiven Fensters mit kleinen schwarzen Viertelkreis-Masken ab, die oben aufliegen und den Wert von Eckenradius des Rahmens nutzen. Der Rahmen folgt ihnen. Die Ecken sind echte schwarze Pixel; schalte die Option aus, wenn du das nicht möchtest. Die Masken sind kleine Fenster über allem in diesen Ecken und können daher bei Spielen und Videos im randlosen Vollbild Latenz hinzufügen. Die Taskleiste bleibt frei.
    $description:it-IT: Windows non può arrotondare una finestra a schermo intero o ingrandita, quindi il mod copre i quattro angoli di quella attiva con piccole maschere nere a quarto di cerchio, disegnate sopra, con il valore di Raggio degli angoli del bordo, e il bordo le segue. Gli angoli sono veri pixel neri; disattiva l'opzione se non lo vuoi. Le maschere sono piccole finestre sopra a tutto in quegli angoli, quindi possono aggiungere latenza a giochi e video a schermo intero senza bordi. Non coprono la barra delle applicazioni.
    $description:es-ES: Windows no puede redondear una ventana a pantalla completa o maximizada, así que el mod cubre las cuatro esquinas de la activa con pequeñas máscaras negras en cuarto de círculo, dibujadas encima, con el valor de Radio de las esquinas del borde, y el borde las sigue. Las esquinas son píxeles negros reales; desactiva la opción si no lo quieres. Las máscaras son pequeñas ventanas por encima de todo en esas esquinas, así que pueden añadir latencia a juegos y vídeos en pantalla completa sin bordes. No cubren la barra de tareas.
  - showOnMaximized: true
    $name: Show Border on Maximized Windows
    $name:pt-PT: Mostrar contorno em janelas maximizadas
    $name:pt-BR: Mostrar borda em janelas maximizadas
    $name:fr-FR: Afficher la bordure sur les fenêtres maximisées
    $name:de-DE: Rahmen bei maximierten Fenstern anzeigen
    $name:it-IT: Mostra il bordo sulle finestre ingrandite
    $name:es-ES: Mostrar borde en ventanas maximizadas
    $description: Also draws the border around maximized windows. It is drawn just inside the window, with square corners, so it is never cut off by the screen or the taskbar.
    $description:pt-PT: Desenha também o contorno em janelas maximizadas. É desenhado logo por dentro da janela, com cantos retos, por isso nunca fica cortado pelo ecrã ou pela barra de tarefas.
    $description:pt-BR: Desenha também a borda em janelas maximizadas. Ela é desenhada logo por dentro da janela, com cantos retos, então nunca fica cortada pela tela ou pela barra de tarefas.
    $description:fr-FR: Dessine aussi la bordure autour des fenêtres maximisées. Elle est tracée juste à l'intérieur de la fenêtre, avec des coins carrés, et n'est donc jamais coupée par l'écran ou la barre des tâches.
    $description:de-DE: Zeichnet den Rahmen auch bei maximierten Fenstern. Er liegt direkt innerhalb des Fensters mit eckigen Ecken und wird so nie von Bildschirm oder Taskleiste abgeschnitten.
    $description:it-IT: Disegna il bordo anche attorno alle finestre ingrandite. Viene disegnato appena all'interno della finestra, con angoli squadrati, quindi non viene mai tagliato dallo schermo o dalla barra delle applicazioni.
    $description:es-ES: Dibuja también el borde en las ventanas maximizadas. Se dibuja justo dentro de la ventana, con esquinas rectas, así que nunca queda cortado por la pantalla ni por la barra de tareas.
  - skipFullscreen: false
    $name: Skip Fullscreen Windows (exclusive fullscreen never shows borders)
    $name:pt-PT: Ignorar janelas em ecrã inteiro (o ecrã inteiro exclusivo nunca mostra contornos)
    $name:pt-BR: Ignorar janelas em tela cheia (a tela cheia exclusiva nunca mostra bordas)
    $name:fr-FR: Ignorer les fenêtres en plein écran (le plein écran exclusif n'affiche jamais de bordure)
    $name:de-DE: Vollbildfenster überspringen (exklusiver Vollbildmodus zeigt nie Rahmen)
    $name:it-IT: Ignora le finestre a schermo intero (lo schermo intero esclusivo non mostra mai bordi)
    $name:es-ES: Omitir ventanas a pantalla completa (la pantalla completa exclusiva nunca muestra bordes)
    $description: Never draw a border around fullscreen windows such as games or videos, so they are not affected at all.
    $description:pt-PT: Nunca desenha contorno em janelas em ecrã inteiro, como jogos ou vídeos, para que não sejam afetadas.
    $description:pt-BR: Nunca desenha borda em janelas em tela cheia, como jogos ou vídeos, para que não sejam afetadas.
    $description:fr-FR: Ne dessine jamais de contour autour des fenêtres en plein écran, comme les jeux ou les vidéos, pour ne pas les affecter.
    $description:de-DE: Zeichnet nie einen Rahmen um Vollbildfenster wie Spiele oder Videos, damit diese nicht beeinflusst werden.
    $description:it-IT: Non disegna mai un bordo attorno alle finestre a schermo intero, come giochi o video, per non influenzarle.
    $description:es-ES: Nunca dibuja un borde alrededor de las ventanas a pantalla completa, como juegos o vídeos, para no afectarlas.
  - gameMode: false
    $name: Game Mode (pause the mod during fullscreen games)
    $name:pt-PT: Modo jogo (pausa o mod durante jogos em ecrã inteiro)
    $name:pt-BR: Modo jogo (pausa o mod durante jogos em tela cheia)
    $name:fr-FR: Mode jeu (met le mod en pause pendant les jeux en plein écran)
    $name:de-DE: Spielmodus (pausiert den Mod bei Vollbildspielen)
    $name:it-IT: Modalità gioco (mette in pausa il mod durante i giochi a schermo intero)
    $name:es-ES: Modo juego (pausa el mod durante los juegos a pantalla completa)
    $description: While a fullscreen window is active, hide every border on all monitors and stop drawing, so the mod uses almost no resources. The borders come back when you leave it or switch to another window. Fullscreen videos count too; games that run in a window do not (use Excluded Programs for those).
    $description:pt-PT: Enquanto uma janela em ecrã inteiro estiver ativa, esconde todos os contornos em todos os monitores e deixa de desenhar, para o mod quase não gastar recursos. Os contornos voltam quando sais dela ou mudas de janela. Os vídeos em ecrã inteiro também contam; os jogos em janela não (para esses, usa Programas excluídos).
    $description:pt-BR: Enquanto uma janela em tela cheia estiver ativa, esconde todas as bordas em todos os monitores e para de desenhar, para o mod quase não usar recursos. As bordas voltam quando você sai dela ou muda de janela. Vídeos em tela cheia também contam; jogos em janela não (para esses, use Programas excluídos).
    $description:fr-FR: Tant qu'une fenêtre plein écran est active, masque toutes les bordures sur tous les écrans et arrête le dessin, pour que le mod n'utilise presque aucune ressource. Les bordures reviennent quand vous la quittez ou changez de fenêtre. Les vidéos en plein écran comptent aussi ; pas les jeux en mode fenêtré (excluez leur programme).
    $description:de-DE: Solange ein Vollbildfenster aktiv ist, werden alle Rahmen auf allen Monitoren ausgeblendet und nicht mehr gezeichnet, sodass der Mod kaum Ressourcen braucht. Die Rahmen kehren zurück, wenn du es verlässt oder das Fenster wechselst. Vollbildvideos zählen auch, Spiele im Fenstermodus nicht (schließe deren Programm aus).
    $description:it-IT: Mentre è attiva una finestra a schermo intero, nasconde tutti i bordi su tutti i monitor e smette di disegnare, così il mod non usa quasi risorse. I bordi tornano quando la lasci o cambi finestra. Contano anche i video a schermo intero; non i giochi in finestra (per questi, escludi il programma).
    $description:es-ES: Mientras haya una ventana a pantalla completa activa, oculta todos los bordes en todos los monitores y deja de dibujar, para que el mod casi no use recursos. Los bordes vuelven al salir de ella o cambiar de ventana. Los vídeos a pantalla completa también cuentan; los juegos en ventana no (para esos, excluye el programa).
  $name: Fullscreen and maximized windows
  $name:pt-PT: Ecrã inteiro e janelas maximizadas
  $name:pt-BR: Tela cheia e janelas maximizadas
  $name:fr-FR: Plein écran et fenêtres agrandies
  $name:de-DE: Vollbild und maximierte Fenster
  $name:it-IT: Schermo intero e finestre ingrandite
  $name:es-ES: Pantalla completa y ventanas maximizadas
- colors:
  - gradientStyle: rainbow
    $name: Active Window Color Style
    $name:pt-PT: Estilo de cor da janela ativa
    $name:pt-BR: Estilo de cor da janela ativa
    $name:fr-FR: Style de couleur de la fenêtre active
    $name:de-DE: Farbstil für aktives Fenster
    $name:it-IT: Stile colore della finestra attiva
    $name:es-ES: Estilo de color de la ventana activa
    $options:
    - rainbow: Rainbow
    - custom: Custom colors
    - solid: Solid color
    - sunset: Sunset
    - ocean: Ocean
    - aurora: Aurora
    - neon: Neon
    - fire: Fire
    - candy: Candy
    $options:pt-PT:
    - rainbow: Degradé arco-íris
    - custom: Degradé com cores personalizadas
    - solid: Cor sólida
    - sunset: Pôr do sol
    - ocean: Oceano
    - aurora: Aurora
    - neon: Néon
    - fire: Fogo
    - candy: Algodão doce
    $options:pt-BR:
    - rainbow: Gradiente arco-íris
    - custom: Gradiente com cores personalizadas
    - solid: Cor sólida
    - sunset: Pôr do sol
    - ocean: Oceano
    - aurora: Aurora
    - neon: Neon
    - fire: Fogo
    - candy: Algodão-doce
    $description: Choose a rainbow gradient, a ready-made color preset, your own three-color gradient, or a solid color.
    $description:pt-PT: Escolhe um degradé arco-íris, uma predefinição de cores, um degradé com três cores personalizadas ou uma cor sólida.
    $description:pt-BR: Escolha um gradiente arco-íris, uma predefinição de cores, um gradiente com três cores personalizadas ou uma cor sólida.
    $options:fr-FR:
    - rainbow: Arc-en-ciel
    - custom: Couleurs personnalisées
    - solid: Couleur unie
    - sunset: Coucher de soleil
    - ocean: Océan
    - aurora: Aurore
    - neon: Néon
    - fire: Feu
    - candy: Bonbon
    $options:de-DE:
    - rainbow: Regenbogen
    - custom: Eigene Farben
    - solid: Einfarbig
    - sunset: Sonnenuntergang
    - ocean: Ozean
    - aurora: Aurora
    - neon: Neon
    - fire: Feuer
    - candy: Zuckerwatte
    $options:it-IT:
    - rainbow: Arcobaleno
    - custom: Colori personalizzati
    - solid: Colore unico
    - sunset: Tramonto
    - ocean: Oceano
    - aurora: Aurora
    - neon: Neon
    - fire: Fuoco
    - candy: Caramella
    $options:es-ES:
    - rainbow: Arcoíris
    - custom: Colores personalizados
    - solid: Color sólido
    - sunset: Atardecer
    - ocean: Océano
    - aurora: Aurora
    - neon: Neón
    - fire: Fuego
    - candy: Algodón de azúcar
    $description:fr-FR: Choisissez un dégradé arc-en-ciel, un préréglage de couleurs, votre propre dégradé à trois couleurs ou une couleur unie.
    $description:de-DE: Wähle einen Regenbogen-Farbverlauf, eine Farbvorgabe, einen eigenen Dreifarbverlauf oder eine einfarbige Füllung.
    $description:it-IT: Scegli una sfumatura arcobaleno, un preset di colori, una sfumatura personalizzata a tre colori o un colore unico.
    $description:es-ES: Elige un degradado arcoíris, un preajuste de color, tu propio degradado de tres colores o un color sólido.
  - activeSolidColor: "#ff0000"
    $description: Color used when the active window style is set to solid color.
    $name: Active Window Solid Color
    $name:pt-PT: Cor sólida da janela ativa
    $name:pt-BR: Cor sólida da janela ativa
    $description:pt-BR: Cor usada na janela ativa quando o estilo estiver definido como cor sólida.
    #! $format: colorRgb
    $name:fr-FR: Couleur unie de la fenêtre active
    $name:de-DE: Einfarbe für aktives Fenster
    $name:it-IT: Colore unico della finestra attiva
    $name:es-ES: Color sólido de la ventana activa
    $description:pt-PT: Cor usada quando o estilo da janela ativa é cor sólida.
    $description:fr-FR: Couleur utilisée lorsque le style de la fenêtre active est « couleur unie ».
    $description:de-DE: Farbe, die verwendet wird, wenn der Stil für das aktive Fenster auf Einfarbig steht.
    $description:it-IT: Colore usato quando lo stile della finestra attiva è impostato su colore unico.
    $description:es-ES: Color que se usa cuando el estilo de la ventana activa es color sólido.
  - activeColor1: "#ff0000"
    $name: Custom Color 1
    $name:pt-PT: Cor personalizada 1
    $name:pt-BR: Cor personalizada 1
    #! $format: colorRgb
    $name:fr-FR: Couleur personnalisée 1
    $name:de-DE: Eigene Farbe 1
    $name:it-IT: Colore personalizzato 1
    $name:es-ES: Color personalizado 1
  - activeColor2: "#00ff00"
    $name: Custom Color 2
    $name:pt-PT: Cor personalizada 2
    $name:pt-BR: Cor personalizada 2
    #! $format: colorRgb
    $name:fr-FR: Couleur personnalisée 2
    $name:de-DE: Eigene Farbe 2
    $name:it-IT: Colore personalizzato 2
    $name:es-ES: Color personalizado 2
  - activeColor3: "#0000ff"
    $name: Custom Color 3
    $name:pt-PT: Cor personalizada 3
    $name:pt-BR: Cor personalizada 3
    #! $format: colorRgb
    $name:fr-FR: Couleur personnalisée 3
    $name:de-DE: Eigene Farbe 3
    $name:it-IT: Colore personalizzato 3
    $name:es-ES: Color personalizado 3
  - inactiveStyle: custom
    $name: Inactive Window Color Style
    $name:pt-PT: Estilo de cor da janela inativa
    $name:pt-BR: Estilo de cor da janela inativa
    $options:
    - solid: Solid color
    - rainbow: Rainbow gradient
    - custom: Custom gradient
    - sunset: Sunset
    - ocean: Ocean
    - aurora: Aurora
    - neon: Neon
    - fire: Fire
    - candy: Candy
    $options:pt-PT:
    - solid: Cor sólida
    - rainbow: Degradé arco-íris
    - custom: Degradé personalizado
    - sunset: Pôr do sol
    - ocean: Oceano
    - aurora: Aurora
    - neon: Néon
    - fire: Fogo
    - candy: Algodão doce
    $options:pt-BR:
    - solid: Cor sólida
    - rainbow: Gradiente arco-íris
    - custom: Gradiente personalizado
    - sunset: Pôr do sol
    - ocean: Oceano
    - aurora: Aurora
    - neon: Neon
    - fire: Fogo
    - candy: Algodão-doce
    $description: Choose a solid color, rainbow gradient, color preset, or custom three-color gradient for inactive windows.
    $description:pt-PT: Escolhe uma cor sólida, um degradé arco-íris, uma predefinição de cores ou um degradé com três cores personalizadas para janelas inativas.
    $description:pt-BR: Escolha uma cor sólida, um gradiente arco-íris, uma predefinição de cores ou um gradiente com três cores personalizadas para janelas inativas.
    $options:fr-FR:
    - solid: Couleur unie
    - rainbow: Dégradé arc-en-ciel
    - custom: Dégradé personnalisé
    - sunset: Coucher de soleil
    - ocean: Océan
    - aurora: Aurore
    - neon: Néon
    - fire: Feu
    - candy: Bonbon
    $options:de-DE:
    - solid: Einfarbig
    - rainbow: Regenbogen-Farbverlauf
    - custom: Eigener Farbverlauf
    - sunset: Sonnenuntergang
    - ocean: Ozean
    - aurora: Aurora
    - neon: Neon
    - fire: Feuer
    - candy: Zuckerwatte
    $options:it-IT:
    - solid: Colore unico
    - rainbow: Sfumatura arcobaleno
    - custom: Sfumatura personalizzata
    - sunset: Tramonto
    - ocean: Oceano
    - aurora: Aurora
    - neon: Neon
    - fire: Fuoco
    - candy: Caramella
    $options:es-ES:
    - solid: Color sólido
    - rainbow: Degradado arcoíris
    - custom: Degradado personalizado
    - sunset: Atardecer
    - ocean: Océano
    - aurora: Aurora
    - neon: Neón
    - fire: Fuego
    - candy: Algodón de azúcar
    $name:fr-FR: Style de couleur de la fenêtre inactive
    $name:de-DE: Farbstil für inaktives Fenster
    $name:it-IT: Stile colore della finestra inattiva
    $name:es-ES: Estilo de color de la ventana inactiva
    $description:fr-FR: Choisissez une couleur unie, un dégradé arc-en-ciel, un préréglage ou un dégradé personnalisé à trois couleurs pour les fenêtres inactives.
    $description:de-DE: Wähle für inaktive Fenster eine einfarbige Füllung, einen Regenbogen-Farbverlauf, eine Farbvorgabe oder einen eigenen Dreifarbverlauf.
    $description:it-IT: Scegli un colore unico, una sfumatura arcobaleno, un preset di colori o una sfumatura personalizzata a tre colori per le finestre inattive.
    $description:es-ES: Elige un color sólido, un degradado arcoíris, un preajuste de color o un degradado personalizado de tres colores para las ventanas inactivas.
  - inactiveBorderColor: "#6e6e6e"
    $description: Color used when the inactive window style is set to solid color.
    $name: Inactive Window Solid Color
    $name:pt-PT: Cor sólida da janela inativa
    $name:pt-BR: Cor sólida da janela inativa
    $description:pt-BR: Cor usada na janela inativa quando o estilo estiver definido como cor sólida.
    #! $format: colorRgb
    $name:fr-FR: Couleur unie de la fenêtre inactive
    $name:de-DE: Einfarbe für inaktives Fenster
    $name:it-IT: Colore unico della finestra inattiva
    $name:es-ES: Color sólido de la ventana inactiva
    $description:pt-PT: Cor usada quando o estilo da janela inativa é cor sólida.
    $description:fr-FR: Couleur utilisée lorsque le style de la fenêtre inactive est « couleur unie ».
    $description:de-DE: Farbe, die verwendet wird, wenn der Stil für das inaktive Fenster auf Einfarbig steht.
    $description:it-IT: Colore usato quando lo stile della finestra inattiva è impostato su colore unico.
    $description:es-ES: Color que se usa cuando el estilo de la ventana inactiva es color sólido.
  - inactiveColor1: "#dedede"
    $name: Inactive Custom Color 1
    $name:pt-PT: Cor personalizada 1 da janela inativa
    $name:pt-BR: Cor personalizada 1 da janela inativa
    #! $format: colorRgb
    $name:fr-FR: Couleur personnalisée 1 de la fenêtre inactive
    $name:de-DE: Eigene Farbe 1 (inaktives Fenster)
    $name:it-IT: Colore personalizzato 1 della finestra inattiva
    $name:es-ES: Color personalizado 1 de la ventana inactiva
  - inactiveColor2: "#7f7f7f"
    $name: Inactive Custom Color 2
    $name:pt-PT: Cor personalizada 2 da janela inativa
    $name:pt-BR: Cor personalizada 2 da janela inativa
    #! $format: colorRgb
    $name:fr-FR: Couleur personnalisée 2 de la fenêtre inactive
    $name:de-DE: Eigene Farbe 2 (inaktives Fenster)
    $name:it-IT: Colore personalizzato 2 della finestra inattiva
    $name:es-ES: Color personalizado 2 de la ventana inactiva
  - inactiveColor3: "#222222"
    $name: Inactive Custom Color 3
    $name:pt-PT: Cor personalizada 3 da janela inativa
    $name:pt-BR: Cor personalizada 3 da janela inativa
    #! $format: colorRgb
    $name:fr-FR: Couleur personnalisée 3 de la fenêtre inactive
    $name:de-DE: Eigene Farbe 3 (inaktives Fenster)
    $name:it-IT: Colore personalizzato 3 della finestra inattiva
    $name:es-ES: Color personalizado 3 de la ventana inactiva
  - activeOpacity: 100
    $name: Active Border Opacity (%)
    $name:pt-PT: Opacidade do contorno ativo (%)
    $name:pt-BR: Opacidade da borda ativa (%)
    $name:fr-FR: Opacité du contour actif (%)
    $name:de-DE: Deckkraft des aktiven Rahmens (%)
    $name:it-IT: Opacità del bordo attivo (%)
    $name:es-ES: Opacidad del borde activo (%)
    $description: From 0 (invisible) to 100 (fully opaque).
    $description:pt-PT: De 0 (invisível) a 100 (totalmente opaco).
    $description:pt-BR: De 0 (invisível) a 100 (totalmente opaco).
    $description:fr-FR: De 0 (invisible) à 100 (totalement opaque).
    $description:de-DE: Von 0 (unsichtbar) bis 100 (vollständig deckend).
    $description:it-IT: Da 0 (invisibile) a 100 (completamente opaco).
    $description:es-ES: De 0 (invisible) a 100 (totalmente opaco).
  - inactiveOpacity: 100
    $name: Inactive Border Opacity (%)
    $name:pt-PT: Opacidade do contorno inativo (%)
    $name:pt-BR: Opacidade da borda inativa (%)
    $name:fr-FR: Opacité du contour inactif (%)
    $name:de-DE: Deckkraft des inaktiven Rahmens (%)
    $name:it-IT: Opacità del bordo inattivo (%)
    $name:es-ES: Opacidad del borde inactivo (%)
    $description: From 0 (invisible) to 100 (fully opaque).
    $description:pt-PT: De 0 (invisível) a 100 (totalmente opaco).
    $description:pt-BR: De 0 (invisível) a 100 (totalmente opaco).
    $description:fr-FR: De 0 (invisible) à 100 (totalement opaque).
    $description:de-DE: Von 0 (unsichtbar) bis 100 (vollständig deckend).
    $description:it-IT: Da 0 (invisibile) a 100 (completamente opaco).
    $description:es-ES: De 0 (invisible) a 100 (totalmente opaco).
  $name: Colors and opacity
  $name:pt-PT: Cores e opacidade
  $name:pt-BR: Cores e opacidade
  $name:fr-FR: Couleurs et opacité
  $name:de-DE: Farben und Deckkraft
  $name:it-IT: Colori e opacità
  $name:es-ES: Colores y opacidad
- animation:
  - animationType: rotate
    $name: Border Animation
    $name:pt-PT: Animação do contorno
    $name:pt-BR: Animação da borda
    $name:fr-FR: Animation du contour
    $name:de-DE: Rahmenanimation
    $name:it-IT: Animazione del bordo
    $name:es-ES: Animación del borde
    $options:
    - rotate: Rotate
    - sweep: Sweep (swings back and forth)
    - slide: Flow (colors slide along)
    - breathe: Breathe (fades in and out)
    $options:pt-PT:
    - rotate: Rotação
    - sweep: Balanço (vai e vem)
    - slide: Fluxo (as cores deslizam)
    - breathe: Respirar (esbate e reaparece)
    $options:pt-BR:
    - rotate: Rotação
    - sweep: Balanço (vai e vem)
    - slide: Fluxo (as cores deslizam)
    - breathe: Respirar (esmaece e reaparece)
    $options:fr-FR:
    - rotate: Rotation
    - sweep: Balancement (va-et-vient)
    - slide: Flux (les couleurs glissent)
    - breathe: Respiration (fondu entrant et sortant)
    $options:de-DE:
    - rotate: Rotation
    - sweep: Pendeln (hin und her)
    - slide: Fluss (Farben gleiten entlang)
    - breathe: Atmen (ein- und ausblenden)
    $options:it-IT:
    - rotate: Rotazione
    - sweep: Oscillazione (avanti e indietro)
    - slide: Flusso (i colori scorrono)
    - breathe: Respiro (dissolvenza avanti e indietro)
    $options:es-ES:
    - rotate: Rotación
    - sweep: Balanceo (de ida y vuelta)
    - slide: Flujo (los colores se deslizan)
    - breathe: Respiración (se desvanece y reaparece)
    $description: Chooses how the border colors move. The speed and direction settings apply to every type.
    $description:pt-PT: Escolhe como as cores do contorno se movem. A velocidade e o sentido aplicam-se a todos os tipos.
    $description:pt-BR: Escolhe como as cores da borda se movem. A velocidade e o sentido valem para todos os tipos.
    $description:fr-FR: Choisit le mouvement des couleurs du contour. La vitesse et le sens s'appliquent à tous les types.
    $description:de-DE: Legt fest, wie sich die Rahmenfarben bewegen. Geschwindigkeit und Richtung gelten für alle Typen.
    $description:it-IT: Sceglie come si muovono i colori del bordo. Velocità e direzione valgono per tutti i tipi.
    $description:es-ES: Elige cómo se mueven los colores del borde. La velocidad y el sentido valen para todos los tipos.
  - dashAnimation: static
    $name: Dash Animation
    $name:pt-PT: Animação do tracejado
    $name:pt-BR: Animação do tracejado
    $name:fr-FR: Animation des tirets
    $name:de-DE: Strichanimation
    $name:it-IT: Animazione del tratteggio
    $name:es-ES: Animación del trazo discontinuo
    $options:
    - static: Static
    - march: March (dashes travel along the border)
    - pulse: Pulse (spacing grows and shrinks)
    $options:pt-PT:
    - static: Estática
    - march: Marcha (os traços percorrem o contorno)
    - pulse: Pulsar (o espaço aumenta e diminui)
    $options:pt-BR:
    - static: Estática
    - march: Marcha (os traços percorrem a borda)
    - pulse: Pulsar (o espaço aumenta e diminui)
    $options:fr-FR:
    - static: Statique
    - march: Défilement (les tirets parcourent le contour)
    - pulse: Pulsation (l'espacement varie)
    $options:de-DE:
    - static: Statisch
    - march: Lauf (Striche wandern am Rahmen entlang)
    - pulse: Pulsieren (Abstand wächst und schrumpft)
    $options:it-IT:
    - static: Statica
    - march: Marcia (i tratti percorrono il bordo)
    - pulse: Pulsazione (la spaziatura cresce e cala)
    $options:es-ES:
    - static: Estática
    - march: Marcha (los trazos recorren el borde)
    - pulse: Pulso (el espacio crece y se reduce)
    $description: Only used when the line style is dashed or dotted. Follows the animation speed and direction.
    $description:pt-PT: Só se aplica quando o estilo da linha é tracejado ou pontilhado. Segue a velocidade e o sentido da animação.
    $description:pt-BR: Só vale quando o estilo da linha é tracejado ou pontilhado. Segue a velocidade e o sentido da animação.
    $description:fr-FR: Ne s'applique qu'avec un style de ligne tireté ou pointillé. Suit la vitesse et le sens de l'animation.
    $description:de-DE: Gilt nur bei gestrichelter oder gepunkteter Linie. Folgt Geschwindigkeit und Richtung der Animation.
    $description:it-IT: Vale solo con uno stile di linea tratteggiato o punteggiato. Segue velocità e direzione dell'animazione.
    $description:es-ES: Solo se aplica con un estilo de línea discontinuo o punteado. Sigue la velocidad y el sentido de la animación.
  - animationDurationMs: 20000
    $name: Animation Duration (ms)
    $name:pt-PT: Duração da animação (ms)
    $name:pt-BR: Duração da animação (ms)
    $name:fr-FR: Durée de l'animation (ms)
    $name:de-DE: Dauer der Animation (ms)
    $name:it-IT: Durata dell'animazione (ms)
    $name:es-ES: Duración de la animación (ms)
    $description: Sets the time for one complete animation cycle.
    $description:pt-PT: Define o tempo de um ciclo completo da animação.
    $description:pt-BR: Define o tempo de um ciclo completo da animação.
    $description:fr-FR: Définit la durée d'un cycle complet de l'animation.
    $description:de-DE: Legt die Dauer eines vollständigen Animationszyklus fest.
    $description:it-IT: Imposta la durata di un ciclo completo dell'animazione.
    $description:es-ES: Define el tiempo de un ciclo completo de la animación.
  - fps: 60
    $name: Frame Rate (FPS)
    $name:pt-PT: Taxa de fotogramas (FPS)
    $name:pt-BR: Taxa de quadros (FPS)
    $name:fr-FR: Fréquence d'images (FPS)
    $name:de-DE: Bildrate (FPS)
    $name:it-IT: Frequenza dei fotogrammi (FPS)
    $name:es-ES: Frecuencia de fotogramas (FPS)
    $description: Sets how often the border is redrawn.
    $description:pt-PT: Define a frequência com que o contorno é redesenhado.
    $description:pt-BR: Define a frequência com que a borda é redesenhada.
    $description:fr-FR: Définit la fréquence de redessin de la bordure.
    $description:de-DE: Legt fest, wie oft der Rahmen neu gezeichnet wird.
    $description:it-IT: Definisce la frequenza con cui il bordo viene ridisegnato.
    $description:es-ES: Define la frecuencia con la que se vuelve a dibujar el borde.
  - animationReverse: false
    $name: Reverse Direction (Active Window)
    $name:pt-PT: Inverter direção (janela ativa)
    $name:pt-BR: Inverter direção (janela ativa)
    $name:fr-FR: Inverser le sens (fenêtre active)
    $name:de-DE: Richtung umkehren (aktives Fenster)
    $name:it-IT: Inverti direzione (finestra attiva)
    $name:es-ES: Invertir dirección (ventana activa)
    $description: By default the gradient rotates clockwise. Turn on to make it rotate counterclockwise on the active window.
    $description:pt-PT: Por defeito o degradé roda no sentido dos ponteiros do relógio. Ativa para rodar no sentido contrário na janela ativa.
    $description:pt-BR: Por padrão o gradiente gira no sentido horário. Ative para girar no sentido anti-horário na janela ativa.
    $description:fr-FR: Par défaut, le dégradé tourne dans le sens horaire. Activez pour qu'il tourne dans le sens antihoraire sur la fenêtre active.
    $description:de-DE: Standardmäßig dreht sich der Farbverlauf im Uhrzeigersinn. Einschalten, damit er sich beim aktiven Fenster gegen den Uhrzeigersinn dreht.
    $description:it-IT: Per impostazione predefinita la sfumatura ruota in senso orario. Attiva per farla ruotare in senso antiorario sulla finestra attiva.
    $description:es-ES: Por defecto el degradado gira en sentido horario. Actívalo para que gire en sentido antihorario en la ventana activa.
  - animationReverseInactive: false
    $name: Reverse Direction (Inactive Windows)
    $name:pt-PT: Inverter direção (janelas inativas)
    $name:pt-BR: Inverter direção (janelas inativas)
    $name:fr-FR: Inverser le sens (fenêtres inactives)
    $name:de-DE: Richtung umkehren (inaktive Fenster)
    $name:it-IT: Inverti direzione (finestre inattive)
    $name:es-ES: Invertir dirección (ventanas inactivas)
    $description: Same as above, for inactive windows. Only matters when inactive windows are animated.
    $description:pt-PT: O mesmo, para as janelas inativas. Só tem efeito se as janelas inativas estiverem animadas.
    $description:pt-BR: O mesmo, para as janelas inativas. Só tem efeito se as janelas inativas estiverem animadas.
    $description:fr-FR: Identique, pour les fenêtres inactives. N'a d'effet que si les fenêtres inactives sont animées.
    $description:de-DE: Dasselbe für inaktive Fenster. Wirkt nur, wenn inaktive Fenster animiert werden.
    $description:it-IT: Lo stesso, per le finestre inattive. Ha effetto solo se le finestre inattive sono animate.
    $description:es-ES: Lo mismo, para las ventanas inactivas. Solo importa si las ventanas inactivas están animadas.
  - animateActive: true
    $name: Animate Active Window
    $name:pt-PT: Animar a janela ativa
    $name:pt-BR: Animar a janela ativa
    $name:fr-FR: Animer la fenêtre active
    $name:de-DE: Aktives Fenster animieren
    $name:it-IT: Anima la finestra attiva
    $name:es-ES: Animar la ventana activa
    $description: Turn off to keep the gradient of the active window still. A calmer look for working, and it uses less GPU.
    $description:pt-PT: Desliga para manter o degradé da janela ativa parado. Um aspeto mais calmo para trabalhar, e gasta menos GPU.
    $description:pt-BR: Desligue para manter o gradiente da janela ativa parado. Um visual mais calmo para trabalhar, e usa menos GPU.
    $description:fr-FR: Désactivez pour garder le dégradé de la fenêtre active immobile. Un rendu plus calme pour travailler, et moins de GPU.
    $description:de-DE: Ausschalten, damit der Farbverlauf des aktiven Fensters stillsteht. Ruhiger beim Arbeiten und schont die GPU.
    $description:it-IT: Disattiva per tenere ferma la sfumatura della finestra attiva. Aspetto più calmo per lavorare e usa meno GPU.
    $description:es-ES: Desactívalo para mantener quieto el degradado de la ventana activa. Un aspecto más tranquilo para trabajar y usa menos GPU.
  - animateInactive: true
    $name: Animate Inactive Windows
    $name:pt-PT: Animar janelas inativas
    $name:pt-BR: Animar janelas inativas
    $name:fr-FR: Animer les fenêtres inactives
    $name:de-DE: Inaktive Fenster animieren
    $name:it-IT: Anima finestre inattive
    $name:es-ES: Animar ventanas inactivas
    $description: Turn off to freeze inactive borders and save GPU usage.
    $description:pt-PT: Desativa para congelar os contornos inativos e poupar GPU.
    $description:pt-BR: Desative para congelar as bordas inativas e economizar GPU.
    $description:fr-FR: Désactivez pour figer les contours inactifs et économiser le GPU.
    $description:de-DE: Ausschalten, um inaktive Rahmen einzufrieren und GPU-Last zu sparen.
    $description:it-IT: Disattiva per bloccare i bordi inattivi e risparmiare GPU.
    $description:es-ES: Desactívalo para congelar los bordes inactivos y ahorrar GPU.
  - fadeIn: true
    $name: Fade-in Effect
    $name:pt-PT: Efeito de desvanecimento ao aparecer
    $name:pt-BR: Efeito de surgimento gradual
    $name:fr-FR: Effet d'apparition en fondu
    $name:de-DE: Einblendeffekt
    $name:it-IT: Effetto dissolvenza in entrata
    $name:es-ES: Efecto de aparición gradual
    $description: Borders appear smoothly when a window opens or returns.
    $description:pt-PT: Os contornos surgem suavemente quando uma janela abre ou regressa.
    $description:pt-BR: As bordas surgem suavemente quando uma janela abre ou volta.
    $description:fr-FR: Les contours apparaissent en douceur à l'ouverture ou au retour d'une fenêtre.
    $description:de-DE: Rahmen erscheinen sanft, wenn ein Fenster geöffnet wird oder zurückkehrt.
    $description:it-IT: I bordi compaiono gradualmente all'apertura o al ritorno di una finestra.
    $description:es-ES: Los bordes aparecen suavemente cuando una ventana se abre o vuelve.
  - respectReduceMotion: true
    $name: Respect the Windows Animation Setting
    $name:pt-PT: Respeitar a definição de animações do Windows
    $name:pt-BR: Respeitar a configuração de animações do Windows
    $name:fr-FR: Respecter le réglage d'animations de Windows
    $name:de-DE: Windows-Animationseinstellung beachten
    $name:it-IT: Rispetta l'impostazione animazioni di Windows
    $name:es-ES: Respetar el ajuste de animaciones de Windows
    $description: When Windows animation effects are turned off (Settings, Accessibility, Visual effects), borders and decorations stay still. This is kinder to people sensitive to motion and saves battery.
    $description:pt-PT: Quando os efeitos de animação do Windows estão desligados (Definições, Acessibilidade, Efeitos visuais), os contornos e as decorações ficam parados. É mais confortável para quem é sensível ao movimento e poupa bateria.
    $description:pt-BR: Quando os efeitos de animação do Windows estão desligados (Configurações, Acessibilidade, Efeitos visuais), as bordas e as decorações ficam paradas. É mais confortável para quem é sensível ao movimento e poupa bateria.
    $description:fr-FR: Lorsque les effets d'animation de Windows sont désactivés (Paramètres, Accessibilité, Effets visuels), les contours et les décorations restent immobiles. C'est plus confortable pour les personnes sensibles au mouvement et cela économise la batterie.
    $description:de-DE: Sind die Windows-Animationseffekte ausgeschaltet (Einstellungen, Barrierefreiheit, Visuelle Effekte), bleiben Rahmen und Dekoration stehen. Das ist angenehmer für bewegungsempfindliche Personen und spart Akku.
    $description:it-IT: Quando gli effetti di animazione di Windows sono disattivati (Impostazioni, Accessibilità, Effetti visivi), bordi e decorazioni restano fermi. È più comodo per chi è sensibile al movimento e risparmia batteria.
    $description:es-ES: Cuando los efectos de animación de Windows están desactivados (Configuración, Accesibilidad, Efectos visuales), los bordes y las decoraciones se quedan quietos. Es más cómodo para personas sensibles al movimiento y ahorra batería.
  $name: Border animation
  $name:pt-PT: Animação do contorno
  $name:pt-BR: Animação da borda
  $name:fr-FR: Animation du contour
  $name:de-DE: Rahmenanimation
  $name:it-IT: Animazione del bordo
  $name:es-ES: Animación del borde
- festive:
  - festiveTheme: none
    $name: Festive Theme
    $name:pt-PT: Tema festivo
    $name:pt-BR: Tema festivo
    $name:fr-FR: Thème festif
    $name:de-DE: Festliches Thema
    $name:it-IT: Tema festivo
    $name:es-ES: Tema festivo
    $description: Adds seasonal decorations along the border of the active window, such as lights, snowflakes, sparkles, hearts or eggs, and can use matching colors. Automatic picks the holiday theme from today's date and shows nothing outside the holidays; the other automatic choice falls back to the current season (northern hemisphere).
    $description:pt-PT: Adiciona decorações de época ao longo do contorno da janela ativa, como luzes, flocos de neve, brilhos, corações ou ovos, e pode usar cores a condizer. O automático escolhe o tema da festa pela data de hoje e não mostra nada fora das festas; a outra opção automática passa à estação do ano atual (hemisfério norte).
    $description:pt-BR: Adiciona decorações de época ao longo da borda da janela ativa, como luzes, flocos de neve, brilhos, corações ou ovos, e pode usar cores combinando. O automático escolhe o tema da festa pela data de hoje e não mostra nada fora das festas; a outra opção automática passa à estação do ano atual (hemisfério norte).
    $description:fr-FR: Ajoute des décorations de saison le long de la bordure de la fenêtre active (lumières, flocons, étincelles, cœurs ou œufs) et peut utiliser les couleurs assorties. Automatique choisit le thème selon la date du jour et n'affiche rien hors des périodes.
    $description:de-DE: Fügt entlang des Rahmens des aktiven Fensters saisonale Dekoration hinzu, etwa Lichter, Schneeflocken, Funken, Herzen oder Eier, und kann passende Farben nutzen. Automatisch wählt das Thema nach dem heutigen Datum und zeigt außerhalb der Zeiträume nichts an.
    $description:it-IT: Aggiunge decorazioni stagionali lungo il bordo della finestra attiva, come luci, fiocchi di neve, scintille, cuori o uova, e può usare colori abbinati. Automatico sceglie il tema in base alla data di oggi e non mostra nulla fuori stagione.
    $description:es-ES: Añade decoraciones de temporada a lo largo del borde de la ventana activa, como luces, copos de nieve, destellos, corazones o huevos, y puede usar colores a juego. Automático elige el tema según la fecha de hoy y no muestra nada fuera de temporada.
    $options:
    - none: Off
    - auto: Automatic (holidays by date)
    - autoSeasons: Automatic (holidays, otherwise the season)
    - christmas: Christmas lights
    - snow: Snow
    - newyear: New Year sparkles
    - halloween: Halloween
    - valentine: Valentine's hearts
    - easter: Easter eggs
    - spring: Spring blossoms
    - summer: Summer sun
    - autumn: Autumn leaves
    - winter: Winter frost
    $options:pt-PT:
    - none: Desligado
    - auto: Automático (festas pela data)
    - autoSeasons: Automático (festas e, fora delas, a estação)
    - christmas: Luzes de Natal
    - snow: Neve
    - newyear: Brilhos de Ano Novo
    - halloween: Halloween
    - valentine: Corações de São Valentim
    - easter: Ovos de Páscoa
    - spring: Flores da primavera
    - summer: Sol de verão
    - autumn: Folhas de outono
    - winter: Gelo de inverno
    $options:pt-BR:
    - none: Desligado
    - auto: Automático (festas pela data)
    - autoSeasons: Automático (festas e, fora delas, a estação)
    - christmas: Luzes de Natal
    - snow: Neve
    - newyear: Brilhos de Ano Novo
    - halloween: Halloween
    - valentine: Corações do Dia dos Namorados
    - easter: Ovos de Páscoa
    - spring: Flores da primavera
    - summer: Sol de verão
    - autumn: Folhas de outono
    - winter: Gelo de inverno
    $options:fr-FR:
    - none: Désactivé
    - auto: Automatique (fêtes selon la date)
    - autoSeasons: Automatique (fêtes, sinon la saison)
    - christmas: Lumières de Noël
    - snow: Neige
    - newyear: Étincelles du Nouvel An
    - halloween: Halloween
    - valentine: Cœurs de la Saint-Valentin
    - easter: Œufs de Pâques
    - spring: Fleurs de printemps
    - summer: Soleil d'été
    - autumn: Feuilles d'automne
    - winter: Givre d'hiver
    $options:de-DE:
    - none: Aus
    - auto: Automatisch (Feiertage nach Datum)
    - autoSeasons: Automatisch (Feiertage, sonst Jahreszeit)
    - christmas: Weihnachtslichter
    - snow: Schnee
    - newyear: Neujahrsfunken
    - halloween: Halloween
    - valentine: Valentinsherzen
    - easter: Ostereier
    - spring: Frühlingsblüten
    - summer: Sommersonne
    - autumn: Herbstblätter
    - winter: Winterfrost
    $options:it-IT:
    - none: Disattivato
    - auto: Automatico (feste in base alla data)
    - autoSeasons: Automatico (feste, altrimenti la stagione)
    - christmas: Luci di Natale
    - snow: Neve
    - newyear: Scintille di Capodanno
    - halloween: Halloween
    - valentine: Cuori di San Valentino
    - easter: Uova di Pasqua
    - spring: Fiori di primavera
    - summer: Sole d'estate
    - autumn: Foglie d'autunno
    - winter: Brina d'inverno
    $options:es-ES:
    - none: Desactivado
    - auto: Automático (fiestas por fecha)
    - autoSeasons: Automático (fiestas y, si no, la estación)
    - christmas: Luces de Navidad
    - snow: Nieve
    - newyear: Destellos de Año Nuevo
    - halloween: Halloween
    - valentine: Corazones de San Valentín
    - easter: Huevos de Pascua
    - spring: Flores de primavera
    - summer: Sol de verano
    - autumn: Hojas de otoño
    - winter: Escarcha de invierno
  - festiveColors: true
    $name: Use Theme Colors
    $name:pt-PT: Usar as cores do tema
    $name:pt-BR: Usar as cores do tema
    $name:fr-FR: Utiliser les couleurs du thème
    $name:de-DE: Themenfarben verwenden
    $name:it-IT: Usa i colori del tema
    $name:es-ES: Usar los colores del tema
    $description: While a festive theme is showing, the active border uses the colors of that theme instead of your gradient.
    $description:pt-PT: Enquanto um tema festivo estiver a aparecer, o contorno ativo usa as cores desse tema em vez do teu degradé.
    $description:pt-BR: Enquanto um tema festivo estiver aparecendo, a borda ativa usa as cores desse tema em vez do seu gradiente.
    $description:fr-FR: Tant qu'un thème festif est affiché, la bordure active utilise ses couleurs à la place de votre dégradé.
    $description:de-DE: Solange ein festliches Thema angezeigt wird, nutzt der aktive Rahmen dessen Farben statt deines Verlaufs.
    $description:it-IT: Finché è visibile un tema festivo, il bordo attivo usa i suoi colori al posto della tua sfumatura.
    $description:es-ES: Mientras se muestra un tema festivo, el borde activo usa sus colores en lugar de tu degradado.
  - festiveDensity: 14
    $name: Decoration Density
    $name:pt-PT: Densidade das decorações
    $name:pt-BR: Densidade das decorações
    $name:fr-FR: Densité des décorations
    $name:de-DE: Dichte der Dekoration
    $name:it-IT: Densità delle decorazioni
    $name:es-ES: Densidad de las decoraciones
    $description: How many decorations appear for every 1000 px of border, from 2 to 60.
    $description:pt-PT: Quantas decorações aparecem por cada 1000 px de contorno, de 2 a 60.
    $description:pt-BR: Quantas decorações aparecem a cada 1000 px de borda, de 2 a 60.
    $description:fr-FR: Nombre de décorations pour chaque tranche de 1000 px de bordure, de 2 à 60.
    $description:de-DE: Wie viele Dekorationen pro 1000 px Rahmen erscheinen, von 2 bis 60.
    $description:it-IT: Quante decorazioni compaiono ogni 1000 px di bordo, da 2 a 60.
    $description:es-ES: Cuántas decoraciones aparecen por cada 1000 px de borde, de 2 a 60.
  $name: Festive theme
  $name:pt-PT: Tema festivo
  $name:pt-BR: Tema festivo
  $name:fr-FR: Thème festif
  $name:de-DE: Festliches Thema
  $name:it-IT: Tema festivo
  $name:es-ES: Tema festivo
- behavior:
  - trayIcon: true
    $name: Tray Icon
    $name:pt-PT: Ícone na bandeja do Windows
    $name:pt-BR: Ícone na bandeja do Windows
    $name:fr-FR: Icône dans la zone de notification
    $name:de-DE: Symbol im Infobereich
    $name:it-IT: Icona nell'area di notifica
    $name:es-ES: Icono en la bandeja del sistema
    $description: Icon in the taskbar corner to switch the borders on and off with a click. Right-click it for the active window only, the current program, Game Mode, colors, animation, line and festive themes. A choice made there stays until you change the same setting here. If you do not see it, look among the hidden icons.
    $description:pt-PT: Ícone junto ao relógio para ligar e desligar os contornos com um clique. Clica com o botão direito para mostrar só na janela ativa, excluir o programa atual, o Modo jogo, as cores, a animação, a linha e os temas festivos. O que escolheres lá fica até mudares a mesma definição aqui. Se não o vires, procura nos ícones ocultos.
    $description:pt-BR: Ícone perto do relógio para ativar e desativar as bordas com um clique. Clique com o botão direito para mostrar só na janela ativa, excluir o programa atual, o Modo jogo, as cores, a animação, a linha e os temas festivos. O que você escolher ali vale até mudar a mesma configuração aqui. Se não aparecer, procure nos ícones ocultos.
    $description:fr-FR: Icône près de l'horloge pour activer ou désactiver les bordures d'un clic. Clic droit pour la fenêtre active seule, le programme actuel, le Mode jeu, les couleurs, l'animation, le trait et les thèmes festifs. Un choix fait dans ce menu reste valable jusqu'à ce que vous changiez le même paramètre ici. Si vous ne la voyez pas, regardez parmi les icônes masquées.
    $description:de-DE: Symbol neben der Uhr, um die Rahmen mit einem Klick ein- und auszuschalten. Rechtsklick für nur das aktive Fenster, das aktuelle Programm, Spielmodus, Farben, Animation, Linie und festliche Themen. Eine dort getroffene Auswahl gilt, bis Sie dieselbe Einstellung hier ändern. Falls es nicht zu sehen ist, schauen Sie bei den ausgeblendeten Symbolen nach.
    $description:it-IT: Icona vicino all'orologio per attivare e disattivare i bordi con un clic. Fai clic con il pulsante destro per solo la finestra attiva, il programma corrente, Modalità gioco, colori, animazione, linea e temi festivi. Una scelta fatta lì vale finché non cambi la stessa impostazione qui. Se non la vedi, cerca tra le icone nascoste.
    $description:es-ES: Icono junto al reloj para activar y desactivar los bordes con un clic. Haz clic con el botón derecho para solo la ventana activa, el programa actual, el Modo juego, los colores, la animación, la línea y los temas festivos. Lo que elijas allí se mantiene hasta que cambies el mismo ajuste aquí. Si no lo ves, busca entre los iconos ocultos.
  - keepFocusOnShell: true
    $name: Keep Active Look While Using the Taskbar
    $name:pt-PT: Manter o aspeto ativo ao usar a barra de tarefas
    $name:pt-BR: Manter o visual ativo ao usar a barra de tarefas
    $name:fr-FR: Garder l'aspect actif avec la barre des tâches
    $name:de-DE: Aktiven Look bei Nutzung der Taskleiste beibehalten
    $name:it-IT: Mantieni l'aspetto attivo usando la barra delle applicazioni
    $name:es-ES: Mantener el aspecto activo al usar la barra de tareas
    $description: When you use the taskbar, the Start menu or search, the window you were in keeps its active border instead of turning inactive. It changes only when you focus another window.
    $description:pt-PT: Quando usas a barra de tarefas, o menu Iniciar ou a pesquisa, a janela em que estavas mantém o contorno ativo em vez de passar a inativo. Só muda quando focas outra janela.
    $description:pt-BR: Quando você usa a barra de tarefas, o menu Iniciar ou a pesquisa, a janela em que estava mantém a borda ativa em vez de ficar inativa. Só muda quando você foca outra janela.
    $description:fr-FR: Lorsque vous utilisez la barre des tâches, le menu Démarrer ou la recherche, la fenêtre où vous étiez garde sa bordure active au lieu de devenir inactive. Elle ne change que lorsque vous activez une autre fenêtre.
    $description:de-DE: Nutzen Sie Taskleiste, Startmenü oder Suche, behält das zuletzt aktive Fenster seinen aktiven Rahmen, statt inaktiv zu werden. Er wechselt erst, wenn Sie ein anderes Fenster fokussieren.
    $description:it-IT: Quando usi la barra delle applicazioni, il menu Start o la ricerca, la finestra in cui eri mantiene il bordo attivo invece di diventare inattiva. Cambia solo quando attivi un'altra finestra.
    $description:es-ES: Cuando usas la barra de tareas, el menú Inicio o la búsqueda, la ventana en la que estabas mantiene su borde activo en lugar de pasar a inactivo. Solo cambia cuando enfocas otra ventana.
  - taskbarYield: false
    $name: Hide Border Near an Auto-Hide Taskbar
    $name:pt-PT: Esconder o contorno junto a uma barra de tarefas oculta
    $name:pt-BR: Esconder a borda perto de uma barra de tarefas oculta
    $name:fr-FR: Masquer la bordure près d'une barre des tâches masquée
    $name:de-DE: Rahmen an einer ausgeblendeten Taskleiste verbergen
    $name:it-IT: Nascondi il bordo vicino a una barra delle applicazioni nascosta
    $name:es-ES: Ocultar el borde junto a una barra de tareas oculta
    $description: When the taskbar hides automatically, the border of a window that reaches the screen edge is hidden while the cursor is in the spot that reveals the taskbar, so the taskbar can appear. Turn off to never hide the border; try it if another window manager mod makes the taskbar vanish again right after it appears.
    $description:pt-PT: Quando a barra de tarefas se oculta automaticamente, o contorno de uma janela que chega ao limite do ecrã é escondido enquanto o rato está no ponto que faz a barra aparecer, para ela poder surgir. Desliga para nunca esconder o contorno; experimenta se outro mod de gestão de janelas fizer a barra desaparecer logo a seguir a aparecer.
    $description:pt-BR: Quando a barra de tarefas se oculta automaticamente, a borda de uma janela que chega à beira da tela é escondida enquanto o mouse está no ponto que faz a barra aparecer, para ela poder surgir. Desligue para nunca esconder a borda; experimente se outro mod de gerenciamento de janelas fizer a barra sumir logo depois de aparecer.
    $description:fr-FR: Lorsque la barre des tâches se masque automatiquement, la bordure d'une fenêtre qui touche le bord de l'écran est masquée tant que le curseur est à l'endroit qui fait apparaître la barre. Désactivez pour ne jamais masquer la bordure ; essayez si un autre mod de gestion de fenêtres fait disparaître la barre juste après son apparition.
    $description:de-DE: Blendet sich die Taskleiste automatisch aus, wird der Rahmen eines Fensters am Bildschirmrand verborgen, solange der Mauszeiger an der Stelle steht, die die Taskleiste einblendet. Ausschalten, um den Rahmen nie zu verbergen; probieren Sie es, wenn ein anderer Fensterverwaltungs-Mod die Taskleiste gleich nach dem Einblenden wieder verschwinden lässt.
    $description:it-IT: Quando la barra delle applicazioni si nasconde automaticamente, il bordo di una finestra che arriva al bordo dello schermo viene nascosto mentre il cursore è nel punto che fa apparire la barra. Disattiva per non nascondere mai il bordo; prova se un altro mod di gestione delle finestre fa sparire la barra subito dopo che appare.
    $description:es-ES: Cuando la barra de tareas se oculta automáticamente, el borde de una ventana que llega al borde de la pantalla se oculta mientras el cursor está en el punto que muestra la barra. Desactívalo para no ocultar nunca el borde; pruébalo si otro mod de gestión de ventanas hace que la barra desaparezca justo después de aparecer.
  - showOnSystemTools: true
    $name: Show Border on System Tools (not on the touch keyboard)
    $name:pt-PT: Mostrar contorno nas ferramentas do sistema (não no teclado tátil)
    $name:pt-BR: Mostrar borda nas ferramentas do sistema (não no teclado de toque)
    $name:fr-FR: Afficher la bordure sur les outils système (pas sur le clavier tactile)
    $name:de-DE: Rahmen bei Systemwerkzeugen anzeigen (nicht bei der Touch-Tastatur)
    $name:it-IT: Mostra il bordo sugli strumenti di sistema (non sulla tastiera touch)
    $name:es-ES: Mostrar borde en las herramientas del sistema (no en el teclado táctil)
    $description: Draws the border around the on-screen keyboard, the Magnifier toolbar and Task Manager. Turn off to leave them without a border, for example because the Magnifier enlarges the borders on screen.
    $description:pt-PT: Desenha o contorno no teclado virtual, na barra da Lupa e no Gestor de Tarefas. Desliga para os deixar sem contorno, por exemplo porque a Lupa amplia os contornos no ecrã.
    $description:pt-BR: Desenha a borda no teclado virtual, na barra da Lupa e no Gerenciador de Tarefas. Desligue para deixá-los sem borda, por exemplo porque a Lupa amplia as bordas na tela.
    $description:fr-FR: Dessine la bordure autour du clavier visuel, de la barre de la Loupe et du Gestionnaire des tâches. Désactivez pour les laisser sans bordure, par exemple parce que la Loupe agrandit les bordures à l'écran.
    $description:de-DE: Zeichnet den Rahmen um die Bildschirmtastatur, die Lupen-Leiste und den Task-Manager. Ausschalten, um sie ohne Rahmen zu lassen, etwa weil die Bildschirmlupe die Rahmen vergrößert.
    $description:it-IT: Disegna il bordo attorno alla tastiera su schermo, alla barra della Lente di ingrandimento e a Gestione attività. Disattiva per lasciarli senza bordo, ad esempio perché la Lente ingrandisce i bordi sullo schermo.
    $description:es-ES: Dibuja el borde alrededor del teclado en pantalla, la barra de la Lupa y el Administrador de tareas. Desactívalo para dejarlos sin borde, por ejemplo porque la Lupa agranda los bordes en la pantalla.
  - excludedProcesses: [seelen-ui.exe, zebar.exe, komorebi-bar.exe, keyviz.exe]
    $name: Excluded Programs
    $name:pt-PT: Programas excluídos
    $name:pt-BR: Programas excluídos
    $name:fr-FR: Programmes exclus
    $name:de-DE: Ausgeschlossene Programme
    $name:it-IT: Programmi esclusi
    $name:es-ES: Programas excluidos
    $description: Executable names, for example notepad.exe, that never receive a border. The defaults are desktop bars and overlays.
    $description:pt-PT: Nomes de executáveis, por exemplo notepad.exe, que nunca recebem contorno.
    $description:pt-BR: Nomes de executáveis, por exemplo notepad.exe, que nunca recebem borda.
    $description:fr-FR: Noms d'exécutables, par exemple notepad.exe, qui n'ont jamais de contour.
    $description:de-DE: Namen von ausführbaren Dateien, zum Beispiel notepad.exe, die nie einen Rahmen erhalten.
    $description:it-IT: Nomi di eseguibili, ad esempio notepad.exe, che non ricevono mai un bordo.
    $description:es-ES: Nombres de ejecutables, por ejemplo notepad.exe, que nunca reciben borde.
  $name: Behavior and exclusions
  $name:pt-PT: Comportamento e exclusões
  $name:pt-BR: Comportamento e exclusões
  $name:fr-FR: Comportement et exclusions
  $name:de-DE: Verhalten und Ausnahmen
  $name:it-IT: Comportamento ed esclusioni
  $name:es-ES: Comportamiento y exclusiones
*/
// ==/WindhawkModSettings==

// ==WindhawkModReadme==
/*
# Animated Gradient Window Borders

![Demo](https://raw.githubusercontent.com/amix4all/animated-gradient-borders/master/animated-gradient-borders/demo_border.gif)

Draws a rounded, animated border around your windows, so you always see which one
is active. The settings are in English, Portuguese, French, German, Italian and
Spanish.

Também em português, mais abaixo · Aussi en français · Auch auf Deutsch · Anche in
italiano · También en español

### Features

- **Colors:** rainbow, six presets (Sunset, Ocean, Aurora, Neon, Fire, Candy), your
  own gradient or a solid color, with separate styles for active and inactive
  windows.
- **Animation:** rotate, sweep, flow or breathe, plus animated dashes and a pulsing
  glow.
- **Festive themes:** Christmas lights, snow, New Year sparkles, Halloween, hearts,
  Easter eggs or the four seasons, chosen by hand or by date.
- **Tray icon:** click it to switch the borders on and off; right-click it for the
  settings people change most, such as no border on the current program.
- **Game Mode** (off by default): hides every border and pauses the mod while a
  fullscreen game or video is active.

### Good to know

- **Window corners:** Windows 11 only offers default, rounded, slightly rounded and
  square. Border Corner Radius (0 to 45) changes the border only; for another radius
  on the windows, use a mod such as Custom Window Corner Radius.
- **Fullscreen and maximized windows** get rounded corners through small black masks
  drawn on top. Turn them off if they bother you in games.
- **No border:** menus, tooltips and other popups never get one, and neither does the
  Windows 11 touch keyboard. Games in exclusive fullscreen may not show it.
- Animations stop when Windows animation effects are turned off.
- The mod runs in its own process, so it never loads into Explorer.

## Português

Desenha um contorno arredondado e animado à volta das janelas, para veres sempre
qual está ativa.

### Funções

- **Cores:** arco-íris, seis predefinições (Pôr do sol, Oceano, Aurora, Néon, Fogo e
  Algodão doce), um degradé teu ou uma cor sólida, com estilos separados para as
  janelas ativas e inativas.
- **Animação:** rodar, varrer, fluir ou respirar, com tracejados animados e brilho
  pulsante.
- **Temas festivos:** luzes de Natal, neve, brilhos de Ano Novo, Halloween, corações,
  ovos de Páscoa ou as quatro estações, à escolha ou pela data.
- **Ícone na bandeja:** um clique liga e desliga os contornos; o botão direito abre o
  que mais se muda, como tirar o contorno ao programa atual.
- **Modo jogo** (desligado por defeito): esconde todos os contornos e pausa o mod
  enquanto um jogo ou vídeo em ecrã inteiro está ativo.

### Bom saber

- **Cantos das janelas:** o Windows 11 só permite predefinido, arredondado, pouco
  arredondado e reto. O raio dos cantos do contorno (0 a 45) muda só o contorno; para
  outro raio nas janelas, usa um mod como o Custom Window Corner Radius.
- **As janelas em ecrã inteiro e maximizadas** ficam com cantos arredondados graças a
  pequenas máscaras pretas desenhadas por cima. Desliga-as se incomodarem nos jogos.
- **Sem contorno:** os menus, as dicas e outras janelas pop-up nunca o têm, nem o
  teclado tátil do Windows 11. Os jogos em ecrã inteiro exclusivo podem não o mostrar.
- As animações param quando os efeitos de animação do Windows estão desligados.
- O mod corre num processo próprio, por isso nunca é carregado no Explorador.

## Português (Brasil)

Desenha uma borda arredondada e animada em volta das janelas, para você sempre ver
qual está ativa.

### Recursos

- **Cores:** arco-íris, seis predefinições (Pôr do sol, Oceano, Aurora, Neon, Fogo e
  Algodão-doce), um gradiente seu ou uma cor sólida, com estilos separados para as
  janelas ativas e inativas.
- **Animação:** rotação, balanço, fluxo ou respirar, com tracejados animados e brilho
  pulsante.
- **Temas festivos:** luzes de Natal, neve, brilhos de Ano Novo, Halloween, corações,
  ovos de Páscoa ou as quatro estações, à escolha ou pela data.
- **Ícone na bandeja:** um clique ativa e desativa as bordas; o botão direito abre o
  que mais se muda, como tirar a borda do programa atual.
- **Modo jogo** (desligado por padrão): esconde todas as bordas e pausa o mod enquanto
  um jogo ou vídeo em tela cheia está ativo.

### Bom saber

- **Cantos das janelas:** o Windows 11 só permite padrão, arredondado, pouco
  arredondado e reto. O raio dos cantos da borda (0 a 45) muda só a borda; para outro
  raio nas janelas, use um mod como o Custom Window Corner Radius.
- **As janelas em tela cheia e maximizadas** ganham cantos arredondados com pequenas
  máscaras pretas desenhadas por cima. Desligue-as se incomodarem nos jogos.
- **Sem borda:** menus, dicas e outras janelas pop-up nunca têm borda, nem o teclado de
  toque do Windows 11. Jogos em tela cheia exclusiva podem não mostrá-la.
- As animações param quando os efeitos de animação do Windows estão desligados.
- O mod roda em um processo próprio, por isso nunca é carregado no Explorer.

## Français

Dessine une bordure arrondie et animée autour des fenêtres, pour toujours voir
laquelle est active.

### Fonctions

- **Couleurs :** arc-en-ciel, six préréglages (Coucher de soleil, Océan, Aurore, Néon,
  Feu, Bonbon), votre propre dégradé ou une couleur unie, avec des styles séparés pour
  les fenêtres actives et inactives.
- **Animation :** rotation, balancement, flux ou respiration, avec des tirets animés et
  une lueur pulsante.
- **Thèmes festifs :** lumières de Noël, neige, étincelles du Nouvel An, Halloween,
  cœurs, œufs de Pâques ou les quatre saisons, au choix ou selon la date.
- **Icône de la zone de notification :** un clic active ou désactive les bordures ; le
  clic droit donne accès aux réglages les plus courants, comme retirer la bordure du
  programme actuel.
- **Mode jeu** (désactivé par défaut) : masque toutes les bordures et met le mod en
  pause tant qu'un jeu ou une vidéo plein écran est actif.

### Bon à savoir

- **Coins des fenêtres :** Windows 11 ne propose que par défaut, arrondi, légèrement
  arrondi et carré. Le rayon des coins du contour (0 à 45) ne change que la bordure ;
  pour un autre rayon, utilisez un mod comme Custom Window Corner Radius.
- **Les fenêtres plein écran et agrandies** ont des coins arrondis grâce à de petits
  masques noirs. Désactivez-les s'ils vous gênent dans les jeux.
- **Sans bordure :** les menus, les infobulles et les autres fenêtres contextuelles
  n'en ont jamais, tout comme le clavier tactile de Windows 11. Les jeux en plein écran
  exclusif peuvent ne pas l'afficher.
- Les animations s'arrêtent quand les effets d'animation de Windows sont désactivés.
- Le mod fonctionne dans son propre processus et n'est jamais chargé dans
  l'Explorateur.

## Deutsch

Zeichnet einen abgerundeten, animierten Rahmen um die Fenster, damit Sie immer sehen,
welches aktiv ist.

### Funktionen

- **Farben:** Regenbogen, sechs Vorgaben (Sonnenuntergang, Ozean, Aurora, Neon, Feuer,
  Zuckerwatte), ein eigener Verlauf oder eine einzelne Farbe, getrennt für aktive und
  inaktive Fenster.
- **Animation:** Drehen, Schwingen, Fließen oder Atmen, dazu animierte Striche und ein
  pulsierender Leuchteffekt.
- **Festliche Themen:** Weihnachtslichter, Schnee, Neujahrsfunken, Halloween, Herzen,
  Ostereier oder die vier Jahreszeiten, von Hand oder nach Datum.
- **Symbol im Infobereich:** Ein Klick schaltet die Rahmen ein und aus; ein Rechtsklick
  öffnet die häufigsten Einstellungen, etwa kein Rahmen beim aktuellen Programm.
- **Spielmodus** (standardmäßig aus): blendet alle Rahmen aus und pausiert den Mod,
  solange ein Vollbildspiel oder -video aktiv ist.

### Gut zu wissen

- **Fensterecken:** Windows 11 bietet nur Standard, abgerundet, leicht abgerundet und
  eckig. Der Eckenradius des Rahmens (0 bis 45) ändert nur den Rahmen; für einen anderen
  Radius der Fenster gibt es Mods wie Custom Window Corner Radius.
- **Vollbild- und maximierte Fenster** erhalten abgerundete Ecken durch kleine schwarze
  Masken. Schalten Sie sie aus, falls sie in Spielen stören.
- **Ohne Rahmen:** Menüs, Tooltips und andere Popups haben nie einen, ebenso die
  Bildschirmtastatur für Touch in Windows 11. Spiele im exklusiven Vollbild zeigen ihn
  möglicherweise nicht.
- Animationen stoppen, wenn die Animationseffekte von Windows ausgeschaltet sind.
- Der Mod läuft in einem eigenen Prozess und wird nie in den Explorer geladen.

## Italiano

Disegna un bordo arrotondato e animato attorno alle finestre, per vedere sempre quale
è attiva.

### Funzioni

- **Colori:** arcobaleno, sei preset (Tramonto, Oceano, Aurora, Neon, Fuoco,
  Caramella), una sfumatura personale o un colore unico, con stili separati per le
  finestre attive e inattive.
- **Animazione:** rotazione, oscillazione, flusso o respiro, con tratti animati e
  bagliore pulsante.
- **Temi festivi:** luci di Natale, neve, scintille di Capodanno, Halloween, cuori, uova
  di Pasqua o le quattro stagioni, a scelta o in base alla data.
- **Icona nell'area di notifica:** un clic attiva e disattiva i bordi; il pulsante
  destro apre le impostazioni più usate, come togliere il bordo al programma corrente.
- **Modalità gioco** (disattivata per impostazione predefinita): nasconde tutti i bordi
  e mette in pausa il mod mentre è attivo un gioco o un video a schermo intero.

### Buono a sapersi

- **Angoli delle finestre:** Windows 11 offre solo predefinito, arrotondato, leggermente
  arrotondato e quadrato. Il raggio degli angoli del bordo (da 0 a 45) cambia solo il
  bordo; per un altro raggio usa un mod come Custom Window Corner Radius.
- **Le finestre a schermo intero e ingrandite** hanno angoli arrotondati grazie a
  piccole maschere nere. Disattivale se danno fastidio nei giochi.
- **Senza bordo:** menu, suggerimenti e altre finestre popup non lo hanno mai, e nemmeno
  la tastiera touch di Windows 11. I giochi a schermo intero esclusivo potrebbero non
  mostrarlo.
- Le animazioni si fermano quando gli effetti di animazione di Windows sono disattivati.
- Il mod funziona in un processo proprio e non viene mai caricato in Esplora file.

## Español

Dibuja un borde redondeado y animado alrededor de las ventanas, para que siempre veas
cuál está activa.

### Funciones

- **Colores:** arcoíris, seis preajustes (Atardecer, Océano, Aurora, Neón, Fuego,
  Algodón de azúcar), un degradado propio o un color sólido, con estilos separados para
  las ventanas activas e inactivas.
- **Animación:** rotación, balanceo, flujo o respiración, con guiones animados y
  resplandor pulsante.
- **Temas festivos:** luces de Navidad, nieve, destellos de Año Nuevo, Halloween,
  corazones, huevos de Pascua o las cuatro estaciones, a elección o por fecha.
- **Icono en la bandeja:** un clic activa y desactiva los bordes; el botón derecho abre
  los ajustes más usados, como quitar el borde al programa actual.
- **Modo juego** (desactivado de forma predeterminada): oculta todos los bordes y pausa
  el mod mientras haya un juego o vídeo a pantalla completa activo.

### Conviene saber

- **Esquinas de las ventanas:** Windows 11 solo ofrece predeterminado, redondeado, poco
  redondeado y cuadrado. El radio de las esquinas del borde (0 a 45) solo cambia el
  borde; para otro radio usa un mod como Custom Window Corner Radius.
- **Las ventanas a pantalla completa y maximizadas** tienen esquinas redondeadas gracias
  a pequeñas máscaras negras. Desactívalas si molestan en los juegos.
- **Sin borde:** los menús, las sugerencias y otras ventanas emergentes nunca lo tienen,
  ni tampoco el teclado táctil de Windows 11. Los juegos a pantalla completa exclusiva
  pueden no mostrarlo.
- Las animaciones se detienen cuando los efectos de animación de Windows están
  desactivados.
- El mod se ejecuta en su propio proceso y nunca se carga en el Explorador.
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <initguid.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <shellscalingapi.h>
#include <d3d11.h>
#include <dxgi1_2.h>
#include <d2d1_1.h>
#include <d2d1effects.h>
#include <dcomp.h>
#include <wrl/client.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <utility>
#include <vector>
#include <string>
#include <cstdint>
#include <optional>
#include <unordered_map>

#ifndef DWMWA_WINDOW_CORNER_PREFERENCE
#define DWMWA_WINDOW_CORNER_PREFERENCE 33
#endif

#ifndef EVENT_OBJECT_CLOAKED
#define EVENT_OBJECT_CLOAKED 0x8017
#endif
#ifndef EVENT_OBJECT_UNCLOAKED
#define EVENT_OBJECT_UNCLOAKED 0x8018
#endif

using Microsoft::WRL::ComPtr;

struct {
    int borderWidth;
    int borderOffset;
    int borderRadius;
    std::wstring strokeAlignment;
    std::wstring lineStyle;
    std::wstring animationType;
    std::wstring dashAnimation;
    int animationDurationMs;
    int fps;
    float glowBlur;
    std::wstring gradientStyle;
    uint32_t activeSolidColor;
    uint32_t activeColor1;
    uint32_t activeColor2;
    uint32_t activeColor3;
    std::wstring inactiveStyle;
    uint32_t inactiveBorderColor;
    uint32_t inactiveColor1;
    uint32_t inactiveColor2;
    uint32_t inactiveColor3;
    bool glowPulse;
    int glowPulseSpeedMs;
    int activeOpacity;
    int inactiveOpacity;
    bool animationReverse;
    bool animationReverseInactive;
    bool animateActive;
    bool animateInactive;
    bool keepInsideScreen;
    int windowCorners;  // 0 unchanged, 1 round, 2 small, 3 square
    bool fadeIn;
    bool skipFullscreen;
    bool gameMode;
    bool bordersOn;  // switched with the tray icon
    bool showOnMaximized;
    bool keepFocusOnShell;
    bool taskbarYield;
    bool showOnSystemTools;
    bool roundScreenCorners;
    bool respectReduceMotion;
    std::wstring festiveSetting;  // what the user picked
    std::wstring festiveTheme;    // the theme being shown ("" for none)
    std::wstring baseGradientStyle;
    bool festiveColors;
    int festiveDensity;
    std::vector<std::wstring> excludedProcesses;
} g_settings;

std::atomic<HWND> g_overlayWnd{nullptr};
std::atomic<bool> g_syncMessageQueued{false};
std::atomic<ULONGLONG> g_lastLocationSync{0};
HWINEVENTHOOK g_winEventHooks[5] = {};
ULONGLONG g_lastForegroundCheck = 0;
std::atomic<HWND> g_lastUserWnd{nullptr};  // the program the menu of the tray icon refers to
HWND g_lastActiveWnd = nullptr;            // last window that was active, outside the shell
HANDLE g_workerThread = nullptr;
DWORD g_workerThreadId = 0;
std::atomic<bool> g_running{false};
float g_currentAngle = 45.0f;          // active windows
float g_currentAngleInactive = 45.0f;  // inactive windows
// A move or resize arrived too soon after the last resync; one more is due.
std::atomic<bool> g_locationSyncPending{false};
ULONGLONG g_lastTick = 0;
// Timestamp of the frame being rendered; shared by everything in one tick.
ULONGLONG g_frameTick = 0;
// Bumped whenever settings are reloaded so cached gradients/draws are rebuilt.
uint32_t g_settingsGeneration = 1;
// Scale (monitor DPI / 96) of the overlay being updated or drawn. Sizes in the
// settings are in device-independent pixels, so they follow the monitor scale.
float g_dpiScale = 1.0f;
// Everything is hidden and at rest while a fullscreen window is active (Game Mode)
// or while the borders are switched off with the tray icon.
enum class PauseReason { None, Game, Off };
PauseReason g_pauseReason = PauseReason::None;
// Set when the GPU device was lost; the worker then recreates its resources.
bool g_deviceLost = false;
// True while Windows animation effects are off and the mod respects that.
bool g_reduceMotion = false;
ULONGLONG g_reduceMotionChecked = 0;
ULONGLONG g_lastRecoveryAttempt = 0;

// Describes everything that influences the pixels of one overlay. When the key
// of a new frame equals the one that was last presented, drawing is skipped.
struct RenderKey {
    UINT width = 0;
    UINT height = 0;
    int angle = 0;
    bool active = false;
    int opacity = 0;
    int pulse = 0;
    int dpi = 0;
    int insetLeft = 0;
    int insetTop = 0;
    int insetRight = 0;
    int insetBottom = 0;
    bool square = false;
    int fx = 0;
    uint32_t generation = 0;

    bool operator==(const RenderKey& other) const {
        return width == other.width && height == other.height && angle == other.angle &&
               active == other.active && opacity == other.opacity && pulse == other.pulse &&
               dpi == other.dpi && insetLeft == other.insetLeft && insetTop == other.insetTop &&
               insetRight == other.insetRight && insetBottom == other.insetBottom &&
               square == other.square && fx == other.fx && generation == other.generation;
    }
};

struct OverlayWindow {
    HWND targetWnd = nullptr;
    HWND overlayWnd = nullptr;
    HWND zOrderAnchor = nullptr;
    RECT bounds = {};
    bool hasBounds = false;
    ULONGLONG fadeStart = 0;
    float dpiScale = 1.0f;
    // How far the border is moved inward on each side so that it stays on the
    // screen, and whether the window currently has square corners (maximized).
    int insetLeft = 0;
    int insetTop = 0;
    int insetRight = 0;
    int insetBottom = 0;
    bool squareCorners = false;
    // Window corner style applied through DWM, and the settings generation it
    // was applied for.
    bool cornersApplied = false;
    uint32_t cornersGeneration = 0;
    RenderKey lastKey;
    bool hasLastKey = false;
    // Where the target window is, and whether it is the active one; used by
    // the corner masks that round fullscreen and maximized windows.
    RECT targetRect = {};
    RECT maskRect = {};  // the same, without what hangs over the edge of the screen
    bool isForeground = false;
    // Entirely behind another window, so its animation can rest.
    bool covered = false;
    HWND cornerWnds[4] = {};
    RECT cornerRect = {};
    int cornerRadius = 0;
    int cornerBlocked = 0;  // corners left uncovered because the taskbar is there
    bool cornersShown = false;
    ULONGLONG cornerRaised = 0;
    ComPtr<IDXGISwapChain1> swapChain;
    ComPtr<IDCompositionTarget> dcompTarget;
    ComPtr<IDCompositionVisual> dcompVisual;
};

[[clang::no_destroy]] std::optional<std::vector<OverlayWindow>> g_overlays;

[[clang::no_destroy]] ComPtr<ID3D11Device> g_d3dDevice;
[[clang::no_destroy]] ComPtr<IDXGIDevice> g_dxgiDevice;
[[clang::no_destroy]] ComPtr<ID2D1Factory1> g_d2dFactory;
[[clang::no_destroy]] ComPtr<ID2D1StrokeStyle> g_dashedStrokeStyle;
[[clang::no_destroy]] ComPtr<ID2D1StrokeStyle> g_dottedStrokeStyle;
// Stroke style for the animated dashes, rebuilt only when its look changes.
[[clang::no_destroy]] ComPtr<ID2D1StrokeStyle> g_animatedDashStyle;
int g_animatedDashKey = -1;
float g_dashPhase = 0.0f;  // 0..1 position in the current animation cycle
[[clang::no_destroy]] ComPtr<ID2D1Device> g_d2dDevice;
[[clang::no_destroy]] ComPtr<ID2D1DeviceContext> g_d2dContext;
[[clang::no_destroy]] ComPtr<IDXGIFactory2> g_dxgiFactory;
[[clang::no_destroy]] ComPtr<IDCompositionDevice> g_dcompDevice;
[[clang::no_destroy]] ComPtr<ID2D1SolidColorBrush> g_festiveBrush;
[[clang::no_destroy]] ComPtr<ID2D1PathGeometry> g_heartGeometry;
[[clang::no_destroy]] ComPtr<ID2D1PathGeometry> g_starGeometry;
[[clang::no_destroy]] ComPtr<ID2D1PathGeometry> g_leafGeometry;

// Cached drawing resources. They belong to g_d2dContext and are released by the
// worker thread before the context itself.
struct GradientCache {
    uint32_t generation = 0;
    bool angleDependent = false;
    ComPtr<ID2D1GradientStopCollection> stops;
    ComPtr<ID2D1LinearGradientBrush> brush;
};
[[clang::no_destroy]] GradientCache g_gradientCache[2];  // [0] inactive, [1] active
[[clang::no_destroy]] ComPtr<ID2D1BitmapRenderTarget> g_glowTarget;
UINT g_glowTargetWidth = 0;  // allocated size (only ever grows)
UINT g_glowTargetHeight = 0;
UINT g_glowDirtyWidth = 0;  // region that may hold pixels from earlier frames
UINT g_glowDirtyHeight = 0;
[[clang::no_destroy]] ComPtr<ID2D1Effect> g_blurEffect;
[[clang::no_destroy]] ComPtr<ID2D1Effect> g_pulseEffect;

const D2D1_COLOR_F g_activeColors[] = {
    {1.0f, 0.0f, 0.0f, 1.0f},  // #ff0000
    {1.0f, 0.5f, 0.0f, 1.0f},  // #ff8000
    {1.0f, 1.0f, 0.0f, 1.0f},  // #ffff00
    {0.0f, 1.0f, 0.0f, 1.0f},  // #00ff00
    {0.0f, 1.0f, 1.0f, 1.0f},  // #00ffff
    {0.0f, 0.0f, 1.0f, 1.0f},  // #0000ff
    {0.5f, 0.0f, 1.0f, 1.0f},  // #8000ff
    {1.0f, 0.0f, 0.0f, 1.0f}   // #ff0000
};

D2D1_COLOR_F ColorFromRgb(uint32_t rgb) {
    return D2D1::ColorF(((rgb >> 16) & 255) / 255.0f, ((rgb >> 8) & 255) / 255.0f,
                        (rgb & 255) / 255.0f, 1.0f);
}

// Ready-made palettes. The last color repeats the first so the rotating
// gradient loops without a visible seam.
struct ColorPreset {
    const wchar_t* name;
    int count;
    uint32_t colors[6];
};

const ColorPreset g_colorPresets[] = {
    {L"sunset", 5, {0xff5f6d, 0xffc371, 0xff3d81, 0x8e2de2, 0xff5f6d}},
    {L"ocean", 5, {0x00c6ff, 0x0072ff, 0x00e5c3, 0x4a00e0, 0x00c6ff}},
    {L"aurora", 5, {0x00ff87, 0x00d4ff, 0x7b2ff7, 0xff2fb3, 0x00ff87}},
    {L"neon", 4, {0xff00ff, 0x00ffff, 0xfff200, 0xff00ff}},
    {L"fire", 4, {0xff0000, 0xff7a00, 0xffd000, 0xff0000}},
    {L"candy", 5, {0xff9ad5, 0xc4a1ff, 0x8fe3ff, 0xffd6a5, 0xff9ad5}},
    // Used by the festive themes.
    {L"christmas", 4, {0xd32f2f, 0x2e7d32, 0xffd54f, 0xd32f2f}},
    {L"snow", 4, {0xe3f2fd, 0x90caf9, 0xffffff, 0xe3f2fd}},
    {L"newyear", 4, {0xffd700, 0xc0c0c0, 0xff4fa3, 0xffd700}},
    {L"halloween", 4, {0xff7a00, 0x6a1b9a, 0x39ff14, 0xff7a00}},
    {L"valentine", 4, {0xff4d6d, 0xff85a1, 0xc9184a, 0xff4d6d}},
    {L"easter", 5, {0xffb3de, 0xb8f2a0, 0xa0d8ff, 0xfff3a0, 0xffb3de}},
    {L"spring", 4, {0xffb7c5, 0xb8f2a0, 0xfff3a0, 0xffb7c5}},
    {L"summer", 4, {0xffd166, 0xff9f1c, 0x2ec4b6, 0xffd166}},
    {L"autumn", 5, {0xd2691e, 0xff8c00, 0xb22222, 0xdaa520, 0xd2691e}},
    {L"winter", 4, {0xe3f2fd, 0x90caf9, 0xb3e5fc, 0xe3f2fd}},
};

bool GetPresetColors(const std::wstring& name, D2D1_COLOR_F* out, int& count) {
    for (const auto& preset : g_colorPresets) {
        if (name == preset.name) {
            count = preset.count;
            for (int i = 0; i < preset.count; ++i) {
                out[i] = ColorFromRgb(preset.colors[i]);
            }
            return true;
        }
    }
    return false;
}

uint32_t ParseHexColor(PCWSTR text, uint32_t fallback) {
    if (!text) return fallback;
    if (*text == L'#') ++text;
    if (lstrlenW(text) != 6) return fallback;

    uint32_t value = 0;
    for (int i = 0; i < 6; ++i) {
        wchar_t ch = text[i];
        unsigned digit;
        if (ch >= L'0' && ch <= L'9')
            digit = ch - L'0';
        else if (ch >= L'a' && ch <= L'f')
            digit = ch - L'a' + 10;
        else if (ch >= L'A' && ch <= L'F')
            digit = ch - L'A' + 10;
        else
            return fallback;
        value = (value << 4) | digit;
    }
    return value;
}

std::wstring GetStringSetting(PCWSTR name) {
    // Wh_GetStringSetting never returns NULL (an unset value is an empty string).
    PCWSTR value = Wh_GetStringSetting(name);
    std::wstring result = value;
    Wh_FreeStringSetting(value);
    return result;
}

// ---------------------------------------------------------------------------
// Festive themes: seasonal decorations along the border of the active window.
// ---------------------------------------------------------------------------
enum FestiveShape {
    kShapeBulb,
    kShapeFlake,
    kShapeStar,
    kShapeHeart,
    kShapeEgg,
    kShapeFlower,
    kShapeSun,
    kShapeLeaf
};

struct FestiveTheme {
    const wchar_t* name;
    FestiveShape shape;
    int colorCount;
    uint32_t colors[6];
    float speed;    // drift along the border, in dips per second (clockwise)
    float twinkle;  // 0 = steady, 1 = fades fully in and out
    float inward;   // 1 = decorations float inside the border instead of on it
    float scale;    // size factor; 0 means 1
};

const FestiveTheme g_festiveThemes[] = {
    {L"christmas",
     kShapeBulb,
     5,
     {0xe53935, 0x43a047, 0xffd54f, 0x42a5f5, 0xffffff},
     0.0f,
     0.55f,
     0.0f},
    {L"snow", kShapeFlake, 3, {0xffffff, 0xdbeeff, 0xbfe0ff}, 14.0f, 0.3f, 0.0f},
    {L"newyear", kShapeStar, 4, {0xffd700, 0xffffff, 0xff7ab8, 0xc0c0c0}, 6.0f, 1.0f, 0.0f},
    {L"halloween", kShapeBulb, 3, {0xff7a00, 0xa855f7, 0x7cfc00}, 0.0f, 0.9f, 0.0f},
    {L"valentine", kShapeHeart, 3, {0xff4d6d, 0xff85a1, 0xffb3c1}, 5.0f, 0.4f, 0.0f},
    {L"easter",
     kShapeEgg,
     5,
     {0xff9ad5, 0xb8f2a0, 0x8fd3ff, 0xfff08a, 0xc9a9ff},
     0.0f,
     0.15f,
     0.0f},
    {L"spring", kShapeFlower, 4, {0xffb7c5, 0xffffff, 0xfff3a0, 0xf8a5d6}, 4.0f, 0.2f, 0.0f},
    {L"summer", kShapeSun, 3, {0xffd166, 0xff9f1c, 0x2ec4b6}, 0.0f, 0.7f, 0.0f},
    {L"autumn", kShapeLeaf, 4, {0xd2691e, 0xff8c00, 0xb22222, 0xdaa520}, 9.0f, 0.1f, 0.0f},
    {L"winter", kShapeFlake, 3, {0xe3f2fd, 0xb3e5fc, 0x90caf9}, 8.0f, 0.5f, 0.0f, 1.5f},
};

const FestiveTheme* FindFestiveTheme(const std::wstring& name) {
    if (name.empty()) return nullptr;
    for (const auto& theme : g_festiveThemes) {
        if (name == theme.name) return &theme;
    }
    return nullptr;
}

// Days since a fixed origin, so that dates can be compared across month ends.
long long DayNumber(int year, int month, int day) {
    SYSTEMTIME st = {};
    st.wYear = (WORD)year;
    st.wMonth = (WORD)month;
    st.wDay = (WORD)day;
    FILETIME ft = {};
    if (!SystemTimeToFileTime(&st, &ft)) return 0;
    ULARGE_INTEGER value;
    value.LowPart = ft.dwLowDateTime;
    value.HighPart = ft.dwHighDateTime;
    return (long long)(value.QuadPart / 864000000000ULL);
}

// Easter Sunday of a year in the Gregorian calendar (anonymous algorithm).
long long EasterDayNumber(int year) {
    int a = year % 19, b = year / 100, c = year % 100;
    int d = b / 4, e = b % 4, f = (b + 8) / 25, g = (b - f + 1) / 3;
    int h = (19 * a + b - d - g + 15) % 30;
    int i = c / 4, k = c % 4;
    int l = (32 + 2 * e + 2 * i - h - k) % 7;
    int m = (a + 11 * h + 22 * l) / 451;
    int month = (h + l - 7 * m + 114) / 31;
    int day = ((h + l - 7 * m + 114) % 31) + 1;
    return DayNumber(year, month, day);
}

// Turns the chosen setting into a theme name; "auto" follows the calendar.
bool IsAutomaticFestive(const std::wstring& setting) {
    return setting == L"auto" || setting == L"autoSeasons";
}

std::wstring ResolveFestiveTheme(const std::wstring& setting) {
    if (!IsAutomaticFestive(setting)) return FindFestiveTheme(setting) ? setting : std::wstring();
    SYSTEMTIME now = {};
    GetLocalTime(&now);
    const int md = now.wMonth * 100 + now.wDay;
    if (md >= 1201 && md <= 1225) return L"christmas";
    if (md >= 1226 || md <= 103) return L"newyear";
    if (md >= 104 && md <= 120) return L"snow";
    if (md >= 207 && md <= 214) return L"valentine";
    if (md >= 1020 && md <= 1101) return L"halloween";
    long long today = DayNumber(now.wYear, now.wMonth, now.wDay);
    long long easter = EasterDayNumber(now.wYear);
    if (today >= easter - 7 && today <= easter + 1) return L"easter";
    if (setting != L"autoSeasons") return std::wstring();
    // No holiday: use the season (northern hemisphere, astronomical dates).
    if (md >= 321 && md <= 620) return L"spring";
    if (md >= 621 && md <= 922) return L"summer";
    if (md >= 923 && md <= 1220) return L"autumn";
    return L"winter";
}

// Picks the theme to show and, if wanted, makes its colors the active gradient.
void ApplyFestiveTheme() {
    g_settings.festiveTheme = ResolveFestiveTheme(g_settings.festiveSetting);
    g_settings.gradientStyle = (g_settings.festiveColors && !g_settings.festiveTheme.empty())
                                   ? g_settings.festiveTheme
                                   : g_settings.baseGradientStyle;
}

bool IsFullscreenWindow(HWND hwnd) {
    RECT windowRect{};
    if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &windowRect,
                                     sizeof(windowRect))) &&
        !GetWindowRect(hwnd, &windowRect)) {
        return false;
    }

    HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO monitorInfo{sizeof(monitorInfo)};
    if (!monitor || !GetMonitorInfoW(monitor, &monitorInfo)) {
        return false;
    }

    constexpr LONG tolerance = 2;
    return windowRect.left <= monitorInfo.rcMonitor.left + tolerance &&
           windowRect.top <= monitorInfo.rcMonitor.top + tolerance &&
           windowRect.right >= monitorInfo.rcMonitor.right - tolerance &&
           windowRect.bottom >= monitorInfo.rcMonitor.bottom - tolerance;
}

// A maximized window also covers the whole monitor while the taskbar hides
// itself. Unlike a real fullscreen window, it still has its frame.
bool IsMaximizedWithFrame(HWND hwnd) {
    return IsZoomed(hwnd) && (GetWindowLongW(hwnd, GWL_STYLE) & (WS_CAPTION | WS_THICKFRAME)) != 0;
}

// Whether a process is on the user's exclusion list. Looking up the executable
// name costs a few system calls, so the answer is cached per process for a while
// (and dropped when the settings change).
struct ProcessCacheEntry {
    bool excluded;
    bool systemTool;
    uint32_t generation;
    ULONGLONG checkedAt;
};
std::unordered_map<DWORD, ProcessCacheEntry> g_processCache;

// The lowercase executable name of a process, or an empty string if unknown.
std::wstring GetProcessExeName(DWORD pid) {
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) return std::wstring();
    std::wstring path(MAX_PATH, L'\0');
    DWORD size = MAX_PATH;
    const bool found = QueryFullProcessImageNameW(process, 0, path.data(), &size);
    CloseHandle(process);
    if (!found) return std::wstring();
    path.resize(size);
    std::wstring exeName = path.substr(path.find_last_of(L"\\/") + 1);
    CharLowerBuffW(exeName.data(), (DWORD)exeName.size());
    return exeName;
}

// Looks the process up by its executable name: whether the user excluded it,
// and whether it is one of the system tools covered by the "Show Border on
// System Tools" setting. Executable names are cheap to match and, unlike window
// class names, do not change between Windows versions. The answer is cached.
void GetProcessFlags(DWORD pid, bool& excluded, bool& systemTool) {
    const ULONGLONG now = GetTickCount64();
    auto it = g_processCache.find(pid);
    if (it != g_processCache.end() && it->second.generation == g_settingsGeneration &&
        now - it->second.checkedAt < 30000) {
        excluded = it->second.excluded;
        systemTool = it->second.systemTool;
        return;
    }

    excluded = false;
    systemTool = false;
    const std::wstring exeName = GetProcessExeName(pid);
    if (!exeName.empty()) {
        excluded =
            std::find(g_settings.excludedProcesses.begin(), g_settings.excludedProcesses.end(),
                      exeName) != g_settings.excludedProcesses.end();
        systemTool =
            exeName == L"osk.exe" || exeName == L"magnify.exe" || exeName == L"taskmgr.exe";
    }

    if (g_processCache.size() > 1024) g_processCache.clear();
    g_processCache[pid] = {excluded, systemTool, g_settingsGeneration, now};
}

// Z-order band of a window (undocumented user32 export, diagnostics only).
// Windows with UI access, such as the on-screen keyboard, live in a higher band
// than normal windows, and a window of this process cannot be placed above them.
DWORD GetBandForLog(HWND hwnd) {
    using GetWindowBand_t = BOOL(WINAPI*)(HWND, PDWORD);
    static auto fn = reinterpret_cast<GetWindowBand_t>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetWindowBand"));
    DWORD band = 0;
    if (fn) fn(hwnd, &band);
    return band;
}

// The on-screen keyboard is also recognised by its window class, in case its
// process cannot be queried (it runs with more privileges than this mod).
bool IsOnScreenKeyboardClass(HWND hwnd) {
    wchar_t cls[32] = {};
    GetClassNameW(hwnd, cls, 32);
    return wcscmp(cls, L"OSKMainClass") == 0;
}

bool IsWindowIgnored(HWND hwnd) {
    if (!hwnd || hwnd == g_overlayWnd || !IsWindowVisible(hwnd) || IsIconic(hwnd)) return true;

    bool fullscreenChecked = false;
    bool fullscreen = false;
    auto isFullscreen = [&]() {
        if (!fullscreenChecked) {
            fullscreen = IsFullscreenWindow(hwnd);
            fullscreenChecked = true;
        }
        return fullscreen;
    };

    const bool maximized = IsMaximizedWithFrame(hwnd);
    if (g_settings.skipFullscreen && !maximized && isFullscreen()) return true;
    if (!g_settings.showOnMaximized && (maximized || (IsZoomed(hwnd) && !isFullscreen()))) {
        return true;
    }

    BOOL isCloaked = FALSE;
    DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &isCloaked, sizeof(isCloaked));
    if (isCloaked) return true;

    LONG style = GetWindowLongW(hwnd, GWL_STYLE);
    LONG exStyle = GetWindowLongW(hwnd, GWL_EXSTYLE);

    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    bool processExcluded = false;
    bool systemToolProcess = false;
    if (pid != 0) GetProcessFlags(pid, processExcluded, systemToolProcess);
    if (processExcluded) return true;
    if (!systemToolProcess && (exStyle & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TOPMOST)) &&
        IsOnScreenKeyboardClass(hwnd)) {
        systemToolProcess = true;
    }
    if (systemToolProcess) {
        // The on-screen keyboard, the Magnifier toolbar and Task Manager use
        // popup, tool-window and no-activate styles that would normally make the
        // mod skip them.
        if (!g_settings.showOnSystemTools || (style & WS_CHILD) || (!maximized && isFullscreen())) {
            return true;
        }
        RECT toolRect;
        if (!GetWindowRect(hwnd, &toolRect) || toolRect.right - toolRect.left < 60 ||
            toolRect.bottom - toolRect.top < 40) {
            return true;
        }
        wchar_t cls[64] = {};
        GetClassNameW(hwnd, cls, 64);
        // Popups, menus and shell hosts that belong to these processes stay out.
        static const wchar_t* const skipClasses[] = {L"Xaml_WindowedPopupClass", L"#32768",
                                                     L"XamlExplorerHostIslandWindow",
                                                     L"Windows.UI.Core.CoreWindow"};
        for (const wchar_t* skip : skipClasses) {
            if (wcscmp(cls, skip) == 0) return true;
        }
        static std::vector<HWND> loggedWindows;
        if (std::find(loggedWindows.begin(), loggedWindows.end(), hwnd) == loggedWindows.end()) {
            if (loggedWindows.size() >= 64) loggedWindows.clear();
            loggedWindows.push_back(hwnd);
            Wh_Log(L"System tool window: class %s, style %08X, ex style %08X, band %u", cls,
                   (unsigned)style, (unsigned)exStyle, (unsigned)GetBandForLog(hwnd));
        }
        return false;
    }

    if ((exStyle & WS_EX_TOOLWINDOW) || (style & WS_CHILD)) {
        return true;
    }

    std::wstring className(256, L'\0');
    int classLen = GetClassNameW(hwnd, className.data(), 256);
    className.resize(classLen);

    // The frame of a UWP app is a regular application window, but its styles
    // can look like those of a transient popup, so the popup checks below must
    // not apply to it.
    // UWP application frames and the on-screen keyboard are tool-like popups that
    // still deserve a border.
    // The system tools below (on-screen keyboard, Magnifier toolbar, Task Manager)
    // are covered by the "Show Border on System Tools" setting.
    const bool isSystemTool = className == L"OSKMainClass" || className == L"MagUIClass" ||
                              className == L"TaskManagerWindow";
    if (isSystemTool && !g_settings.showOnSystemTools) return true;
    const bool isAlwaysEligible = className == L"ApplicationFrameWindow" || isSystemTool;

    // Ignore transient owned popups while retaining borderless fullscreen apps.
    if (GetWindow(hwnd, GW_OWNER) && !isFullscreen() && !isAlwaysEligible) {
        return true;
    }

    if ((exStyle & WS_EX_NOACTIVATE) && !isFullscreen() && !isAlwaysEligible) {
        return true;
    }

    if ((style & WS_POPUP) && !(exStyle & WS_EX_APPWINDOW) && !isFullscreen() &&
        !isAlwaysEligible) {
        return true;
    }

    if (className == L"Windows.UI.Core.CoreWindow" ||
        className == L"XamlExplorerHostIslandWindow" || className == L"Xaml_WindowedPopupClass" ||
        className == L"#32768" || className == L"Progman" || className == L"WorkerW" ||
        className == L"Shell_TrayWnd" || className == L"Shell_SecondaryTrayWnd" ||
        className == L"TopLevelWindowForOverflowXamlIsland") {
        return true;
    }

    std::wstring title(256, L'\0');
    int titleLen = GetWindowTextW(hwnd, title.data(), 256);
    title.resize(titleLen);

    // Picture-in-picture windows are recognised by their exact title, so that
    // for example a page whose title merely contains these words keeps its border.
    if (title == L"Picture-in-Picture" || title == L"Picture in picture") {
        return true;
    }

    return false;
}

const wchar_t g_overlayProperty[] = L"AnimatedGradientBordersOverlay";
const wchar_t g_overlayClassName[] = L"WindhawkAnimatedGradientBordersOverlay";
HMODULE g_modInstance = nullptr;

bool IsOverlayWindow(HWND hwnd) { return hwnd && GetPropW(hwnd, g_overlayProperty) != nullptr; }

float GetStrokeExteriorMargin();
int GetOverlayMargin();

// Corner radius (before DPI scaling) of the border: it follows the window
// corner style when the mod sets it, and is square on maximized windows.
float GetEffectiveRadius(bool squareWindow, bool masked) {
    if (squareWindow) {
        // A fullscreen or maximized window is square. While its corners are cut
        // by the masks (along an arc of the Corner Radius), the border runs
        // along the same arc, with its outer edge on the window edge.
        if (!masked || !g_settings.roundScreenCorners) return 0.0f;
        const float edge = GetStrokeExteriorMargin() / g_dpiScale;
        return std::max(0.0f, (float)std::clamp(g_settings.borderRadius, 0, 45) - edge);
    }
    // "Square" windows have no rounding; every other mode uses the radius set
    // by the user (1-45 px) so the border can match any window corner radius.
    if (g_settings.windowCorners == 3) return 0.0f;
    return (float)std::clamp(g_settings.borderRadius, 0, 45);
}

float GetStrokeExteriorMargin() {
    float width = (float)std::max(0, g_settings.borderWidth) * g_dpiScale;
    if (g_settings.lineStyle == L"offset" || g_settings.strokeAlignment == L"inside") {
        return 0.0f;
    }

    float extent = g_settings.strokeAlignment == L"outside" ? width : width / 2.0f;
    if (g_settings.lineStyle == L"variable") {
        extent *= 1.35f;
    }
    return extent;
}

// Space around the target window that the overlay needs for the glow and the
// part of the stroke that lies outside the window outline. Used for both the
// overlay's size and where the border is drawn, so the two always agree.
int GetOverlayMargin() {
    // Decorations of a festive theme can stick out a little past the border.
    const int decorations =
        FindFestiveTheme(g_settings.festiveTheme) ? (int)ceilf(8.0f * g_dpiScale) : 0;
    return (int)(g_settings.glowBlur * g_dpiScale * 2.0f) + 2 +
           (int)ceilf(GetStrokeExteriorMargin()) + decorations;
}

HRESULT InitDirect2D() {
    D3D_FEATURE_LEVEL featureLevels[] = {D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0};
    HRESULT hr = D3D11CreateDevice(
        nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, featureLevels,
        ARRAYSIZE(featureLevels), D3D11_SDK_VERSION, &g_d3dDevice, nullptr, nullptr);
    if (FAILED(hr)) return hr;

    hr = g_d3dDevice.As(&g_dxgiDevice);
    if (FAILED(hr)) return hr;

    hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory1), nullptr,
                           &g_d2dFactory);
    if (FAILED(hr)) return hr;

    D2D1_STROKE_STYLE_PROPERTIES strokeProperties = {};
    strokeProperties.startCap = D2D1_CAP_STYLE_ROUND;
    strokeProperties.endCap = D2D1_CAP_STYLE_ROUND;
    strokeProperties.dashCap = D2D1_CAP_STYLE_ROUND;
    strokeProperties.lineJoin = D2D1_LINE_JOIN_ROUND;
    strokeProperties.miterLimit = 10.0f;
    strokeProperties.dashStyle = D2D1_DASH_STYLE_DASH;
    hr = g_d2dFactory->CreateStrokeStyle(strokeProperties, nullptr, 0, &g_dashedStrokeStyle);
    if (FAILED(hr)) return hr;
    strokeProperties.dashStyle = D2D1_DASH_STYLE_DOT;
    hr = g_d2dFactory->CreateStrokeStyle(strokeProperties, nullptr, 0, &g_dottedStrokeStyle);
    if (FAILED(hr)) return hr;

    hr = g_d2dFactory->CreateDevice(g_dxgiDevice.Get(), &g_d2dDevice);
    if (FAILED(hr)) return hr;

    hr = g_d2dDevice->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, &g_d2dContext);
    if (FAILED(hr)) return hr;

    g_d2dContext->SetUnitMode(D2D1_UNIT_MODE_PIXELS);

    ComPtr<IDXGIAdapter> dxgiAdapter;
    hr = g_dxgiDevice->GetAdapter(&dxgiAdapter);
    if (FAILED(hr)) return hr;

    hr = dxgiAdapter->GetParent(__uuidof(IDXGIFactory2), &g_dxgiFactory);
    if (FAILED(hr)) return hr;

    hr =
        DCompositionCreateDevice(g_dxgiDevice.Get(), __uuidof(IDCompositionDevice), &g_dcompDevice);
    if (FAILED(hr)) return hr;

    return S_OK;
}

HRESULT CreateOverlayWindow(HWND targetWnd, OverlayWindow& overlay) {
    overlay.targetWnd = targetWnd;
    overlay.overlayWnd = CreateWindowExW(
        WS_EX_TRANSPARENT | WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, g_overlayClassName,
        L"", WS_POPUP, 0, 0, 100, 100, nullptr, nullptr, g_modInstance, nullptr);
    if (!overlay.overlayWnd) {
        return HRESULT_FROM_WIN32(GetLastError());
    }

    // Tells the shell that this window must not count as a fullscreen window, so
    // it does not interfere with the auto-hide taskbar.
    SetPropW(overlay.overlayWnd, L"NonRudeHWND", reinterpret_cast<HANDLE>(TRUE));
    if (!SetPropW(overlay.overlayWnd, g_overlayProperty, overlay.overlayWnd)) {
        HRESULT hr = HRESULT_FROM_WIN32(GetLastError());
        DestroyWindow(overlay.overlayWnd);
        overlay.overlayWnd = nullptr;
        return hr;
    }

    DXGI_SWAP_CHAIN_DESC1 scDesc = {};
    scDesc.Width = 100;
    scDesc.Height = 100;
    scDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    scDesc.SampleDesc.Count = 1;
    scDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    scDesc.BufferCount = 2;
    scDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
    scDesc.AlphaMode = DXGI_ALPHA_MODE_PREMULTIPLIED;

    HRESULT hr = g_dxgiFactory->CreateSwapChainForComposition(g_d3dDevice.Get(), &scDesc, nullptr,
                                                              &overlay.swapChain);
    if (SUCCEEDED(hr)) {
        hr = g_dcompDevice->CreateTargetForHwnd(overlay.overlayWnd, TRUE, &overlay.dcompTarget);
    }
    if (SUCCEEDED(hr)) {
        hr = g_dcompDevice->CreateVisual(&overlay.dcompVisual);
    }
    if (SUCCEEDED(hr)) {
        hr = overlay.dcompVisual->SetContent(overlay.swapChain.Get());
    }
    if (SUCCEEDED(hr)) {
        hr = overlay.dcompTarget->SetRoot(overlay.dcompVisual.Get());
    }
    if (SUCCEEDED(hr)) {
        hr = g_dcompDevice->Commit();
    }

    if (FAILED(hr)) {
        overlay.dcompTarget.Reset();
        overlay.dcompVisual.Reset();
        overlay.swapChain.Reset();
        RemovePropW(overlay.overlayWnd, g_overlayProperty);
        RemovePropW(overlay.overlayWnd, L"NonRudeHWND");
        DestroyWindow(overlay.overlayWnd);
        overlay.overlayWnd = nullptr;
    }

    return hr;
}

// Puts a window's corner style back to the system default.
void RestoreWindowCorners(OverlayWindow& overlay) {
    if (overlay.cornersApplied && overlay.targetWnd && IsWindow(overlay.targetWnd)) {
        int preference = 0;  // DWMWCP_DEFAULT
        DwmSetWindowAttribute(overlay.targetWnd, DWMWA_WINDOW_CORNER_PREFERENCE, &preference,
                              sizeof(preference));
    }
    overlay.cornersApplied = false;
}

// Applies the "Window Corners" setting to the target window (Windows 11 only;
// on older systems the call simply fails).
void ApplyWindowCorners(OverlayWindow& overlay) {
    if (overlay.cornersGeneration == g_settingsGeneration) return;
    overlay.cornersGeneration = g_settingsGeneration;
    if (g_settings.windowCorners == 0) {
        RestoreWindowCorners(overlay);
        return;
    }
    // DWMWCP_ROUND = 2, DWMWCP_DONOTROUND = 1, DWMWCP_ROUNDSMALL = 3
    int preference = g_settings.windowCorners == 1 ? 2 : g_settings.windowCorners == 2 ? 3 : 1;
    if (SUCCEEDED(DwmSetWindowAttribute(overlay.targetWnd, DWMWA_WINDOW_CORNER_PREFERENCE,
                                        &preference, sizeof(preference)))) {
        overlay.cornersApplied = true;
    }
}

// ---------------------------------------------------------------------------
// Corner masks. Windows cannot round a fullscreen or maximized window, so four
// small layered windows, each holding an antialiased black quarter-circle
// cut-out, are kept on top of the corners of the active one.
// ---------------------------------------------------------------------------

// Builds the pixels of one corner mask (0 top-left, 1 top-right, 2 bottom-left,
// 3 bottom-right): opaque black outside a circle that touches both inner edges
// and transparent inside it, with a soft one pixel edge.
HBITMAP CreateCornerBitmap(int size, int corner) {
    BITMAPINFO info = {};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = size;
    info.bmiHeader.biHeight = -size;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bitmap || !bits) return bitmap;
    uint32_t* pixels = static_cast<uint32_t*>(bits);
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            const int mx = (corner & 1) ? size - 1 - x : x;
            const int my = (corner & 2) ? size - 1 - y : y;
            const float dx = (float)size - ((float)mx + 0.5f);
            const float dy = (float)size - ((float)my + 0.5f);
            const float inside =
                std::clamp((float)size - sqrtf(dx * dx + dy * dy) + 0.5f, 0.0f, 1.0f);
            const uint32_t alpha = (uint32_t)lroundf((1.0f - inside) * 255.0f);
            pixels[y * size + x] = alpha << 24;  // premultiplied black
        }
    }
    return bitmap;
}

void PaintCornerMask(HWND wnd, int size, int corner, POINT position) {
    HBITMAP bitmap = CreateCornerBitmap(size, corner);
    if (!bitmap) return;
    HDC screen = GetDC(nullptr);
    HDC memory = CreateCompatibleDC(screen);
    HGDIOBJ previous = SelectObject(memory, bitmap);
    SIZE extent = {size, size};
    POINT source = {0, 0};
    BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(wnd, screen, &position, &extent, memory, &source, 0, &blend, ULW_ALPHA);
    SelectObject(memory, previous);
    DeleteObject(bitmap);
    DeleteDC(memory);
    ReleaseDC(nullptr, screen);
}

void HideCornerMasks(OverlayWindow& overlay) {
    if (!overlay.cornersShown) return;
    for (HWND wnd : overlay.cornerWnds) {
        if (wnd) ShowWindow(wnd, SW_HIDE);
    }
    overlay.cornersShown = false;
}

void DestroyCornerMasks(OverlayWindow& overlay) {
    for (HWND& wnd : overlay.cornerWnds) {
        if (!wnd) continue;
        ShowWindow(wnd, SW_HIDE);
        RemovePropW(wnd, g_overlayProperty);
        RemovePropW(wnd, L"NonRudeHWND");
        DestroyWindow(wnd);
        wnd = nullptr;
    }
    overlay.cornersShown = false;
    overlay.cornerRadius = 0;
}

// The visible areas of the taskbars (main and secondary), refreshed once per
// second. An auto-hidden taskbar sits almost entirely off screen and is left out.
struct TaskbarArea {
    HWND wnd;
    RECT rect;
};

const std::vector<TaskbarArea>& GetTaskbarAreas() {
    static std::vector<TaskbarArea> areas;
    static ULONGLONG lastRefresh = 0;
    if (lastRefresh != 0 && g_frameTick - lastRefresh < 1000) return areas;
    lastRefresh = g_frameTick;
    areas.clear();
    auto add = [&](HWND bar) {
        if (!bar || !IsWindowVisible(bar)) return;
        RECT barRect = {};
        if (!GetWindowRect(bar, &barRect)) return;
        MONITORINFO info = {sizeof(info)};
        HMONITOR monitor = MonitorFromWindow(bar, MONITOR_DEFAULTTONEAREST);
        RECT shown = {};
        if (!monitor || !GetMonitorInfoW(monitor, &info) ||
            !IntersectRect(&shown, &barRect, &info.rcMonitor)) {
            return;
        }
        if (shown.right - shown.left >= 10 && shown.bottom - shown.top >= 10) {
            areas.push_back({bar, shown});
        }
    };
    add(FindWindowW(L"Shell_TrayWnd", nullptr));
    HWND secondary = nullptr;
    while ((secondary = FindWindowExW(nullptr, secondary, L"Shell_SecondaryTrayWnd", nullptr)) !=
           nullptr) {
        add(secondary);
    }
    return areas;
}

// Whether `above` is in front of `window` in the z-order.
bool IsInFrontOf(HWND above, HWND window) {
    for (HWND wnd = GetWindow(window, GW_HWNDPREV); wnd; wnd = GetWindow(wnd, GW_HWNDPREV)) {
        if (wnd == above) return true;
    }
    return false;
}

void UpdateCornerMasks(OverlayWindow& overlay) {
    int radius = 0;
    if (g_settings.roundScreenCorners && overlay.hasBounds && overlay.squareCorners &&
        overlay.isForeground && g_settings.borderRadius > 0) {
        const RECT& r = overlay.maskRect;
        radius = (int)lroundf((float)std::clamp(g_settings.borderRadius, 0, 45) * overlay.dpiScale);
        radius = std::min(radius, (int)std::min(r.right - r.left, r.bottom - r.top) / 2);
    }
    if (radius < 1) {
        HideCornerMasks(overlay);
        return;
    }

    const RECT& r = overlay.maskRect;
    const POINT positions[4] = {{r.left, r.top},
                                {r.right - radius, r.top},
                                {r.left, r.bottom - radius},
                                {r.right - radius, r.bottom - radius}};
    // Do not paint over the taskbar when it is shown over a fullscreen window.
    int blocked = 0;
    for (int i = 0; i < 4; i++) {
        const RECT corner = {positions[i].x, positions[i].y, positions[i].x + radius,
                             positions[i].y + radius};
        for (const TaskbarArea& bar : GetTaskbarAreas()) {
            RECT overlap = {};
            // A taskbar that is behind the window (as under a fullscreen window) does not count.
            if (IntersectRect(&overlap, &corner, &bar.rect) &&
                IsInFrontOf(bar.wnd, overlay.targetWnd)) {
                blocked |= 1 << i;
            }
        }
    }
    bool changed = !overlay.cornersShown || overlay.cornerRadius != radius ||
                   overlay.cornerBlocked != blocked || !EqualRect(&overlay.cornerRect, &r);
    for (int i = 0; i < 4; i++) {
        if (overlay.cornerWnds[i]) continue;
        overlay.cornerWnds[i] = CreateWindowExW(
            WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TOPMOST,
            g_overlayClassName, L"", WS_POPUP, 0, 0, radius, radius, nullptr, nullptr,
            g_modInstance, nullptr);
        if (!overlay.cornerWnds[i]) continue;
        SetPropW(overlay.cornerWnds[i], L"NonRudeHWND", reinterpret_cast<HANDLE>(TRUE));
        SetPropW(overlay.cornerWnds[i], g_overlayProperty, overlay.cornerWnds[i]);
        changed = true;
    }

    if (changed) {
        for (int i = 0; i < 4; i++) {
            HWND wnd = overlay.cornerWnds[i];
            if (!wnd) continue;
            if (blocked & (1 << i)) {
                ShowWindow(wnd, SW_HIDE);
                continue;
            }
            PaintCornerMask(wnd, radius, i, positions[i]);
            SetWindowPos(wnd, HWND_TOPMOST, positions[i].x, positions[i].y, radius, radius,
                         SWP_NOACTIVATE | SWP_SHOWWINDOW);
        }
        overlay.cornerRadius = radius;
        overlay.cornerBlocked = blocked;
        overlay.cornerRect = r;
        overlay.cornersShown = true;
        overlay.cornerRaised = g_frameTick;
    } else if (g_frameTick - overlay.cornerRaised >= 1000) {
        // Other topmost windows can end up above the masks; take the top again.
        for (int i = 0; i < 4; i++) {
            HWND wnd = overlay.cornerWnds[i];
            if (!wnd || (blocked & (1 << i))) continue;
            SetWindowPos(wnd, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
        }
        overlay.cornerRaised = g_frameTick;
    }
}

void DestroyOverlayWindow(OverlayWindow& overlay) {
    DestroyCornerMasks(overlay);
    RestoreWindowCorners(overlay);
    if (overlay.overlayWnd) {
        ShowWindow(overlay.overlayWnd, SW_HIDE);
        RemovePropW(overlay.overlayWnd, g_overlayProperty);
        RemovePropW(overlay.overlayWnd, L"NonRudeHWND");
    }
    overlay.dcompTarget.Reset();
    overlay.dcompVisual.Reset();
    overlay.swapChain.Reset();
    if (overlay.overlayWnd) {
        DestroyWindow(overlay.overlayWnd);
        overlay.overlayWnd = nullptr;
    }
}

// When the taskbar is set to auto-hide, an overlay that covers the taskbar's
// reveal zone (a fullscreen, maximized or almost maximized window, whose overlay
// extends past the monitor edges) must step aside while the cursor is in that
// zone, otherwise Windows never shows the taskbar.
//
// The state is cached so that it costs nothing per overlay: the auto-hide flag
// is queried at most once per second, and the taskbar zones and the cursor
// position at most once per frame.
struct TaskbarZone {
    HMONITOR monitor;
    RECT rect;
};
bool g_taskbarAutoHide = false;
ULONGLONG g_taskbarAutoHideCheckedAt = 0;
ULONGLONG g_taskbarZonesFrame = ~0ULL;
std::vector<TaskbarZone> g_taskbarZones;
POINT g_taskbarCursor = {};

void RefreshTaskbarAutoHide() {
    if (g_taskbarAutoHideCheckedAt != 0 && g_frameTick - g_taskbarAutoHideCheckedAt < 1000) {
        return;
    }
    g_taskbarAutoHideCheckedAt = g_frameTick ? g_frameTick : 1;
    APPBARDATA abd{sizeof(abd)};
    g_taskbarAutoHide = (SHAppBarMessage(ABM_GETSTATE, &abd) & ABS_AUTOHIDE) != 0;
}

void RefreshTaskbarZones() {
    if (g_taskbarZonesFrame == g_frameTick) return;
    g_taskbarZonesFrame = g_frameTick;
    g_taskbarZones.clear();
    if (!GetCursorPos(&g_taskbarCursor)) return;

    constexpr LONG hotZone = 6;  // px around the taskbar, incl. its hidden sliver
    for (const wchar_t* cls : {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd"}) {
        HWND taskbar = nullptr;
        while ((taskbar = FindWindowExW(nullptr, taskbar, cls, nullptr)) != nullptr) {
            RECT tr;
            if (!GetWindowRect(taskbar, &tr)) continue;
            InflateRect(&tr, hotZone, hotZone);
            g_taskbarZones.push_back({MonitorFromWindow(taskbar, MONITOR_DEFAULTTONEAREST), tr});
        }
    }
}

bool ShouldYieldToAutoHideTaskbar(const RECT& overlayRect) {
    if (!g_settings.taskbarYield) return false;
    RefreshTaskbarAutoHide();
    if (!g_taskbarAutoHide) return false;

    RefreshTaskbarZones();
    if (!PtInRect(&overlayRect, g_taskbarCursor)) return false;
    for (const auto& zone : g_taskbarZones) {
        if (PtInRect(&zone.rect, g_taskbarCursor)) {
            return true;
        }
    }
    return false;
}

void UpdateOverlayPositionImpl(OverlayWindow& overlay) {
    HWND targetWnd = overlay.targetWnd;
    {
        UINT dpiX = 96, dpiY = 96;
        HMONITOR monitor = MonitorFromWindow(targetWnd, MONITOR_DEFAULTTONEAREST);
        if (monitor == nullptr ||
            FAILED(GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpiX, &dpiY)) || dpiX == 0) {
            dpiX = 96;
        }
        overlay.dpiScale = dpiX / 96.0f;
        g_dpiScale = overlay.dpiScale;
    }
    if (!IsWindow(targetWnd) || !IsWindowVisible(targetWnd) || IsIconic(targetWnd)) {
        ShowWindow(overlay.overlayWnd, SW_HIDE);
        overlay.hasBounds = false;
        overlay.fadeStart = 0;
        overlay.hasLastKey = false;
        return;
    }

    BOOL isCloaked = FALSE;
    if (SUCCEEDED(DwmGetWindowAttribute(targetWnd, DWMWA_CLOAKED, &isCloaked, sizeof(isCloaked))) &&
        isCloaked) {
        ShowWindow(overlay.overlayWnd, SW_HIDE);
        overlay.hasBounds = false;
        overlay.fadeStart = 0;
        overlay.hasLastKey = false;
        return;
    }

    RECT rect;
    if (FAILED(
            DwmGetWindowAttribute(targetWnd, DWMWA_EXTENDED_FRAME_BOUNDS, &rect, sizeof(rect)))) {
        GetWindowRect(targetWnd, &rect);
    }

    int glowMargin = GetOverlayMargin();
    int offset = (int)lroundf(g_settings.borderOffset * g_dpiScale);

    // Keep the border on the screen: where the stroke would stick out past the
    // edge of the monitor, draw it inward instead. Only for windows that really
    // sit at the edge, and never towards a neighbouring monitor.
    MONITORINFO monitorInfo{sizeof(monitorInfo)};
    HMONITOR monitor = MonitorFromWindow(targetWnd, MONITOR_DEFAULTTONEAREST);
    const bool haveMonitor = monitor && GetMonitorInfoW(monitor, &monitorInfo);
    int inset[4] = {0, 0, 0, 0};  // left, top, right, bottom
    if ((g_settings.keepInsideScreen || IsZoomed(targetWnd)) && haveMonitor) {
        const RECT& mon = monitorInfo.rcMonitor;
        // The work area excludes the taskbar and other docked bars, which are
        // drawn above the overlay and would hide the part of the border under them.
        const RECT& work = monitorInfo.rcWork;
        const int reach = offset + (int)ceilf(GetStrokeExteriorMargin());
        // Some tools place a window like a maximized one, with its frame (8 px)
        // hanging over the edge of the screen.
        const int tolerance = (int)lroundf(10.0f * g_dpiScale);
        auto hasNeighbour = [&](LONG px, LONG py) {
            POINT pt = {px, py};
            return MonitorFromPoint(pt, MONITOR_DEFAULTTONULL) != nullptr;
        };
        const LONG midX = std::max(mon.left, std::min(mon.right - 1, (rect.left + rect.right) / 2));
        const LONG midY = std::max(mon.top, std::min(mon.bottom - 1, (rect.top + rect.bottom) / 2));
        // Left: the work-area edge first, then the monitor edge.
        if (rect.left >= work.left - tolerance) {
            if (rect.left - reach < work.left &&
                (work.left != mon.left || !hasNeighbour(mon.left - 1, midY))) {
                inset[0] = work.left - (rect.left - reach);
            }
        } else if (rect.left >= mon.left - tolerance && rect.left - reach < mon.left &&
                   !hasNeighbour(mon.left - 1, midY)) {
            inset[0] = mon.left - (rect.left - reach);
        }
        if (rect.top >= work.top - tolerance) {
            if (rect.top - reach < work.top &&
                (work.top != mon.top || !hasNeighbour(midX, mon.top - 1))) {
                inset[1] = work.top - (rect.top - reach);
            }
        } else if (rect.top >= mon.top - tolerance && rect.top - reach < mon.top &&
                   !hasNeighbour(midX, mon.top - 1)) {
            inset[1] = mon.top - (rect.top - reach);
        }
        if (rect.right <= work.right + tolerance) {
            if (rect.right + reach > work.right &&
                (work.right != mon.right || !hasNeighbour(mon.right, midY))) {
                inset[2] = (rect.right + reach) - work.right;
            }
        } else if (rect.right <= mon.right + tolerance && rect.right + reach > mon.right &&
                   !hasNeighbour(mon.right, midY)) {
            inset[2] = (rect.right + reach) - mon.right;
        }
        if (rect.bottom <= work.bottom + tolerance) {
            if (rect.bottom + reach > work.bottom &&
                (work.bottom != mon.bottom || !hasNeighbour(midX, mon.bottom))) {
                inset[3] = (rect.bottom + reach) - work.bottom;
            }
        } else if (rect.bottom <= mon.bottom + tolerance && rect.bottom + reach > mon.bottom &&
                   !hasNeighbour(midX, mon.bottom)) {
            inset[3] = (rect.bottom + reach) - mon.bottom;
        }
    }
    overlay.insetLeft = inset[0];
    overlay.insetTop = inset[1];
    overlay.insetRight = inset[2];
    overlay.insetBottom = inset[3];

    // Maximized and fullscreen windows have square corners.
    overlay.squareCorners =
        IsZoomed(targetWnd) || (haveMonitor && rect.left <= monitorInfo.rcMonitor.left + 2 &&
                                rect.top <= monitorInfo.rcMonitor.top + 2 &&
                                rect.right >= monitorInfo.rcMonitor.right - 2 &&
                                rect.bottom >= monitorInfo.rcMonitor.bottom - 2);
    overlay.targetRect = rect;
    // The masks go where the border was moved to.
    overlay.maskRect = rect;
    if (haveMonitor) {
        const RECT& mon = monitorInfo.rcMonitor;
        if (inset[0] > 0) overlay.maskRect.left = std::max(rect.left, mon.left);
        if (inset[1] > 0) overlay.maskRect.top = std::max(rect.top, mon.top);
        if (inset[2] > 0) overlay.maskRect.right = std::min(rect.right, mon.right);
        if (inset[3] > 0) overlay.maskRect.bottom = std::min(rect.bottom, mon.bottom);
    }

    int x = rect.left - offset - glowMargin;
    int y = rect.top - offset - glowMargin;
    int w = (rect.right - rect.left) + (offset * 2) + (glowMargin * 2);
    int h = (rect.bottom - rect.top) + (offset * 2) + (glowMargin * 2);
    if (w <= 0 || h <= 0) {
        ShowWindow(overlay.overlayWnd, SW_HIDE);
        overlay.hasBounds = false;
        overlay.fadeStart = 0;
        overlay.hasLastKey = false;
        return;
    }

    {
        RECT overlayRect = {x, y, x + w, y + h};
        if (ShouldYieldToAutoHideTaskbar(overlayRect)) {
            ShowWindow(overlay.overlayWnd, SW_HIDE);
            overlay.hasBounds = false;
            overlay.fadeStart = 0;
            overlay.hasLastKey = false;
            return;
        }
    }

    ApplyWindowCorners(overlay);

    HWND insertAfter = GetWindow(targetWnd, GW_HWNDPREV);
    while (IsOverlayWindow(insertAfter)) {
        insertAfter = GetWindow(insertAfter, GW_HWNDPREV);
    }
    if (!insertAfter) {
        insertAfter =
            (GetWindowLongPtrW(targetWnd, GWL_EXSTYLE) & WS_EX_TOPMOST) ? HWND_TOPMOST : HWND_TOP;
    }

    // The on-screen keyboard, the Magnifier and Task Manager run with more
    // privileges than this mod, which can stop an overlay from being ordered
    // right above them. While one of them is the active window, keep its overlay
    // topmost instead, which does not depend on the target's position.
    bool raiseOverlay = false;
    {
        DWORD targetPid = 0;
        GetWindowThreadProcessId(targetWnd, &targetPid);
        bool excluded = false, systemTool = false;
        if (targetPid != 0) GetProcessFlags(targetPid, excluded, systemTool);
        if (!systemTool && IsOnScreenKeyboardClass(targetWnd)) systemTool = true;
        raiseOverlay =
            systemTool && (GetForegroundWindow() == targetWnd || g_lastActiveWnd == targetWnd);
        if (raiseOverlay) insertAfter = HWND_TOPMOST;
    }

    HWND windowAboveTarget = GetWindow(targetWnd, GW_HWNDPREV);
    bool overlayAboveTarget = false;
    while (IsOverlayWindow(windowAboveTarget)) {
        if (windowAboveTarget == overlay.overlayWnd) {
            overlayAboveTarget = true;
            break;
        }
        windowAboveTarget = GetWindow(windowAboveTarget, GW_HWNDPREV);
    }

    RECT desiredBounds = {x, y, x + w, y + h};
    bool boundsChanged = !overlay.hasBounds || overlay.bounds.left != desiredBounds.left ||
                         overlay.bounds.top != desiredBounds.top ||
                         overlay.bounds.right != desiredBounds.right ||
                         overlay.bounds.bottom != desiredBounds.bottom;
    bool needsUpdate = boundsChanged || overlay.zOrderAnchor != insertAfter ||
                       (!overlayAboveTarget && !raiseOverlay) ||
                       !IsWindowVisible(overlay.overlayWnd);

    if (needsUpdate) {
        bool placed = SetWindowPos(overlay.overlayWnd, insertAfter, x, y, w, h,
                                   SWP_NOACTIVATE | SWP_SHOWWINDOW);
        DWORD placeError = placed ? 0 : GetLastError();
        if (placed) {
            overlay.bounds = desiredBounds;
            overlay.zOrderAnchor = insertAfter;
            overlay.hasBounds = true;
        }
        DWORD targetBand = GetBandForLog(targetWnd);
        static HWND lastBandLog = nullptr;
        if (targetBand > 1 && lastBandLog != targetWnd) {
            lastBandLog = targetWnd;
            Wh_Log(L"Overlay for window in band %u: placed %d, overlay band %u, error %lu",
                   (unsigned)targetBand, (int)placed, (unsigned)GetBandForLog(overlay.overlayWnd),
                   placeError);
        }
    }
}

void UpdateOverlayPosition(OverlayWindow& overlay) {
    UpdateOverlayPositionImpl(overlay);
    UpdateCornerMasks(overlay);
}

void AddStrokeLinePoints(std::vector<std::pair<D2D1_POINT_2F, D2D1_POINT_2F>>& points,
                         D2D1_POINT_2F start, D2D1_POINT_2F end, D2D1_POINT_2F normal) {
    float dx = end.x - start.x;
    float dy = end.y - start.y;
    int steps = std::max(1, (int)ceilf(sqrtf(dx * dx + dy * dy) / 8.0f));
    for (int i = 0; i < steps; ++i) {
        float t = (float)i / (float)steps;
        points.push_back({{start.x + dx * t, start.y + dy * t}, normal});
    }
}

void AddStrokeArcPoints(std::vector<std::pair<D2D1_POINT_2F, D2D1_POINT_2F>>& points,
                        D2D1_POINT_2F center, float radius, float startAngle, float endAngle) {
    if (radius <= 0.0f) return;
    float arcLength = radius * (endAngle - startAngle);
    int steps = std::max(1, (int)ceilf(arcLength / 8.0f));
    for (int i = 0; i < steps; ++i) {
        float angle = startAngle + (endAngle - startAngle) * (float)i / (float)steps;
        D2D1_POINT_2F normal = {cosf(angle), sinf(angle)};
        points.push_back({{center.x + normal.x * radius, center.y + normal.y * radius}, normal});
    }
}

D2D1_ROUNDED_RECT OffsetRoundedRect(const D2D1_ROUNDED_RECT& rect, float inwardOffset) {
    return D2D1::RoundedRect(
        D2D1::RectF(rect.rect.left + inwardOffset, rect.rect.top + inwardOffset,
                    rect.rect.right - inwardOffset, rect.rect.bottom - inwardOffset),
        rect.radiusX, rect.radiusY);
}

HRESULT DrawVariableWidthBorder(ID2D1RenderTarget* renderTarget, ID2D1Brush* brush,
                                const D2D1_ROUNDED_RECT& boundary, float width) {
    const D2D1_RECT_F& rect = boundary.rect;
    float radius = std::max(
        0.0f, std::min(boundary.radiusX,
                       std::min((rect.right - rect.left) / 2.0f, (rect.bottom - rect.top) / 2.0f)));
    std::vector<std::pair<D2D1_POINT_2F, D2D1_POINT_2F>> points;
    points.reserve(256);

    AddStrokeLinePoints(points, {rect.left + radius, rect.top}, {rect.right - radius, rect.top},
                        {0.0f, -1.0f});
    AddStrokeArcPoints(points, {rect.right - radius, rect.top + radius}, radius, -1.57079633f,
                       0.0f);
    AddStrokeLinePoints(points, {rect.right, rect.top + radius}, {rect.right, rect.bottom - radius},
                        {1.0f, 0.0f});
    AddStrokeArcPoints(points, {rect.right - radius, rect.bottom - radius}, radius, 0.0f,
                       1.57079633f);
    AddStrokeLinePoints(points, {rect.right - radius, rect.bottom},
                        {rect.left + radius, rect.bottom}, {0.0f, 1.0f});
    AddStrokeArcPoints(points, {rect.left + radius, rect.bottom - radius}, radius, 1.57079633f,
                       3.14159265f);
    AddStrokeLinePoints(points, {rect.left, rect.bottom - radius}, {rect.left, rect.top + radius},
                        {-1.0f, 0.0f});
    AddStrokeArcPoints(points, {rect.left + radius, rect.top + radius}, radius, 3.14159265f,
                       4.71238898f);
    if (points.size() < 3) return E_INVALIDARG;

    float alignmentOuter = 0.0f;
    float alignmentInner = width;
    if (g_settings.strokeAlignment == L"center") {
        alignmentOuter = width / 2.0f;
        alignmentInner = width / 2.0f;
    } else if (g_settings.strokeAlignment == L"outside") {
        alignmentOuter = width;
        alignmentInner = 0.0f;
    }

    std::vector<D2D1_POINT_2F> outerPoints(points.size());
    std::vector<D2D1_POINT_2F> innerPoints(points.size());
    for (size_t i = 0; i < points.size(); ++i) {
        float phase = (float)i / (float)points.size() * 6.28318531f;
        float localWidth = width * (1.0f + 0.35f * sinf(phase));
        float outerOffset = alignmentOuter * (localWidth / width);
        float innerOffset = alignmentInner * (localWidth / width);
        const D2D1_POINT_2F& point = points[i].first;
        const D2D1_POINT_2F& normal = points[i].second;
        outerPoints[i] = {point.x + normal.x * outerOffset, point.y + normal.y * outerOffset};
        innerPoints[i] = {point.x - normal.x * innerOffset, point.y - normal.y * innerOffset};
    }

    ComPtr<ID2D1PathGeometry> geometry;
    HRESULT hr = g_d2dFactory->CreatePathGeometry(&geometry);
    if (FAILED(hr)) return hr;
    ComPtr<ID2D1GeometrySink> sink;
    hr = geometry->Open(&sink);
    if (FAILED(hr)) return hr;
    sink->BeginFigure(outerPoints[0], D2D1_FIGURE_BEGIN_FILLED);
    for (size_t i = 1; i < outerPoints.size(); ++i) {
        sink->AddLine(outerPoints[i]);
    }
    for (size_t i = innerPoints.size(); i-- > 0;) {
        sink->AddLine(innerPoints[i]);
    }
    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
    hr = sink->Close();
    if (FAILED(hr)) return hr;
    renderTarget->FillGeometry(geometry.Get(), brush);
    return S_OK;
}

// True when the dashes or dots of the border are currently animated.
bool IsDashAnimated() {
    return (g_settings.lineStyle == L"dashed" || g_settings.lineStyle == L"dotted") &&
           (g_settings.dashAnimation == L"march" || g_settings.dashAnimation == L"pulse");
}

// Returns the stroke style for a dashed or dotted line, animated when asked to.
ID2D1StrokeStyle* GetDashStrokeStyle(bool dotted) {
    ID2D1StrokeStyle* fixedStyle = dotted ? g_dottedStrokeStyle.Get() : g_dashedStrokeStyle.Get();
    if (!IsDashAnimated() || !g_d2dFactory) return fixedStyle;

    const bool pulse = g_settings.dashAnimation == L"pulse";
    float pattern[2] = {dotted ? 0.0f : 2.0f, dotted ? 2.0f : 1.0f};
    float offset = 0.0f;
    int quantized;
    if (pulse) {
        float wave = sinf(g_dashPhase * 6.2831853f);
        if (dotted) {
            pattern[1] = 2.2f + wave;
        } else {
            pattern[0] = 2.0f + 0.9f * wave;
        }
        quantized = (int)lroundf((wave + 1.0f) * 16.0f);
    } else {
        // Whole pattern periods per cycle, so the loop is seamless.
        const float period = pattern[0] + pattern[1];
        const float travel = 60.0f * period * g_dashPhase;
        offset = -fmodf(travel, period);
        quantized = (int)lroundf(-offset / period * 64.0f);
    }
    const int key = (dotted ? 1 : 0) + (pulse ? 2 : 0) + quantized * 4 + 1;
    if (g_animatedDashStyle && g_animatedDashKey == key) return g_animatedDashStyle.Get();

    D2D1_STROKE_STYLE_PROPERTIES props = {};
    props.startCap = D2D1_CAP_STYLE_ROUND;
    props.endCap = D2D1_CAP_STYLE_ROUND;
    props.dashCap = D2D1_CAP_STYLE_ROUND;
    props.lineJoin = D2D1_LINE_JOIN_ROUND;
    props.miterLimit = 10.0f;
    props.dashStyle = D2D1_DASH_STYLE_CUSTOM;
    props.dashOffset = offset;
    ComPtr<ID2D1StrokeStyle> created;
    if (FAILED(g_d2dFactory->CreateStrokeStyle(props, pattern, 2, &created)) || !created) {
        return fixedStyle;
    }
    g_animatedDashStyle = created;
    g_animatedDashKey = key;
    return g_animatedDashStyle.Get();
}

HRESULT DrawStyledBorder(ID2D1RenderTarget* renderTarget, ID2D1Brush* brush,
                         const D2D1_ROUNDED_RECT& boundary) {
    float width = (float)g_settings.borderWidth * g_dpiScale;
    if (width <= 0.0f) return S_OK;

    if (g_settings.lineStyle == L"variable") {
        return DrawVariableWidthBorder(renderTarget, brush, boundary, width);
    }

    float inwardOffset = 0.0f;
    if (g_settings.strokeAlignment == L"inside") {
        inwardOffset = width / 2.0f;
    } else if (g_settings.strokeAlignment == L"outside") {
        inwardOffset = -width / 2.0f;
    }

    if (g_settings.lineStyle == L"offset") {
        inwardOffset += width * 1.5f;
        D2D1_ROUNDED_RECT offsetRect = OffsetRoundedRect(boundary, inwardOffset);
        renderTarget->DrawRoundedRectangle(offsetRect, brush, width, nullptr);
    } else if (g_settings.lineStyle == L"double") {
        float lineWidth = width / 3.0f;
        float lineOffset = width / 3.0f;
        renderTarget->DrawRoundedRectangle(OffsetRoundedRect(boundary, inwardOffset - lineOffset),
                                           brush, lineWidth, nullptr);
        renderTarget->DrawRoundedRectangle(OffsetRoundedRect(boundary, inwardOffset + lineOffset),
                                           brush, lineWidth, nullptr);
    } else {
        ID2D1StrokeStyle* strokeStyle = nullptr;
        if (g_settings.lineStyle == L"dashed") {
            strokeStyle = GetDashStrokeStyle(false);
        } else if (g_settings.lineStyle == L"dotted") {
            strokeStyle = GetDashStrokeStyle(true);
        }
        renderTarget->DrawRoundedRectangle(OffsetRoundedRect(boundary, inwardOffset), brush, width,
                                           strokeStyle);
    }
    return S_OK;
}

// Builds (or reuses) the gradient stops and brush for the active or inactive
// style. They are rebuilt only after the settings changed.
bool EnsureGradient(bool isActive, GradientCache& cache) {
    if (cache.generation == g_settingsGeneration && cache.brush) return true;
    cache.stops.Reset();
    cache.brush.Reset();
    if (!g_d2dContext) return false;

    D2D1_COLOR_F colors[8] = {};
    int numColors = 0;
    const std::wstring& style = isActive ? g_settings.gradientStyle : g_settings.inactiveStyle;

    auto setSolid = [&](uint32_t rgb) {
        colors[0] = ColorFromRgb(rgb);
        colors[1] = colors[0];
        numColors = 2;
    };
    auto setCustom = [&](uint32_t c1, uint32_t c2, uint32_t c3) {
        colors[0] = ColorFromRgb(c1);
        colors[1] = ColorFromRgb(c2);
        colors[2] = ColorFromRgb(c3);
        colors[3] = colors[0];
        numColors = 4;
    };

    if (style == L"solid") {
        setSolid(isActive ? g_settings.activeSolidColor : g_settings.inactiveBorderColor);
    } else if (style == L"custom") {
        if (isActive) {
            setCustom(g_settings.activeColor1, g_settings.activeColor2, g_settings.activeColor3);
        } else {
            setCustom(g_settings.inactiveColor1, g_settings.inactiveColor2,
                      g_settings.inactiveColor3);
        }
    } else if (!GetPresetColors(style, colors, numColors)) {
        numColors = (int)ARRAYSIZE(g_activeColors);
        for (int i = 0; i < numColors; i++) colors[i] = g_activeColors[i];
    }

    D2D1_GRADIENT_STOP stops[8] = {};
    for (int i = 0; i < numColors; i++) {
        stops[i].position = (float)i / (float)(numColors - 1);
        stops[i].color = colors[i];
    }

    if (FAILED(g_d2dContext->CreateGradientStopCollection(stops, numColors, D2D1_GAMMA_2_2,
                                                          D2D1_EXTEND_MODE_MIRROR, &cache.stops)) ||
        !cache.stops) {
        return false;
    }
    if (FAILED(g_d2dContext->CreateLinearGradientBrush(
            D2D1::LinearGradientBrushProperties({0.0f, 0.0f}, {1.0f, 1.0f}), cache.stops.Get(),
            &cache.brush)) ||
        !cache.brush) {
        cache.stops.Reset();
        return false;
    }

    // A solid color looks the same at every angle, so it never needs a redraw
    // just because the gradient rotated.
    cache.angleDependent = style != L"solid";
    cache.generation = g_settingsGeneration;
    return true;
}

// Draws the blurred glow layer into the current target of g_d2dContext.
void DrawGlowLayer(UINT width, UINT height, ID2D1Brush* brush, const D2D1_ROUNDED_RECT& roundedRect,
                   float pulseFactor) {
    // One target serves every overlay: it is allocated at the largest size seen,
    // and only the region used by the previous and current frame is cleared.
    if (!g_glowTarget || g_glowTargetWidth < width || g_glowTargetHeight < height) {
        UINT newWidth = std::max(width, g_glowTargetWidth);
        UINT newHeight = std::max(height, g_glowTargetHeight);
        g_glowTarget.Reset();
        if (FAILED(g_d2dContext->CreateCompatibleRenderTarget(
                D2D1::SizeF((float)newWidth, (float)newHeight), &g_glowTarget)) ||
            !g_glowTarget) {
            g_glowTargetWidth = g_glowTargetHeight = 0;
            return;
        }
        g_glowTargetWidth = newWidth;
        g_glowTargetHeight = newHeight;
        g_glowDirtyWidth = g_glowDirtyHeight = 0;
    }

    UINT clearWidth = std::max(width, g_glowDirtyWidth);
    UINT clearHeight = std::max(height, g_glowDirtyHeight);
    g_glowDirtyWidth = clearWidth;
    g_glowDirtyHeight = clearHeight;

    g_glowTarget->BeginDraw();
    g_glowTarget->PushAxisAlignedClip(
        D2D1::RectF(0.0f, 0.0f, (float)clearWidth, (float)clearHeight),
        D2D1_ANTIALIAS_MODE_ALIASED);
    g_glowTarget->Clear(D2D1::ColorF(0, 0, 0, 0));
    g_glowTarget->PopAxisAlignedClip();
    HRESULT borderResult = DrawStyledBorder(g_glowTarget.Get(), brush, roundedRect);
    if (FAILED(borderResult)) {
        Wh_Log(L"Failed to draw styled border glow (HRESULT 0x%08X)", (unsigned int)borderResult);
    }
    if (FAILED(g_glowTarget->EndDraw())) return;
    g_glowDirtyWidth = width;
    g_glowDirtyHeight = height;

    ComPtr<ID2D1Bitmap> borderBmp;
    if (FAILED(g_glowTarget->GetBitmap(&borderBmp)) || !borderBmp) return;

    if (!g_blurEffect &&
        (FAILED(g_d2dContext->CreateEffect(CLSID_D2D1GaussianBlur, &g_blurEffect)) ||
         !g_blurEffect)) {
        return;
    }
    g_blurEffect->SetInput(0, borderBmp.Get());
    if (FAILED(g_blurEffect->SetValue(D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION,
                                      g_settings.glowBlur * g_dpiScale / 2.0f))) {
        return;
    }

    ID2D1Effect* finalEffect = g_blurEffect.Get();
    if (pulseFactor < 0.999f) {
        if (!g_pulseEffect) {
            if (SUCCEEDED(g_d2dContext->CreateEffect(CLSID_D2D1ColorMatrix, &g_pulseEffect)) &&
                g_pulseEffect) {
                g_pulseEffect->SetInputEffect(0, g_blurEffect.Get());
            } else {
                g_pulseEffect.Reset();
            }
        }
        if (g_pulseEffect) {
            // Identity matrix with the alpha channel scaled.
            D2D1_MATRIX_5X4_F matrix = {};
            matrix._11 = 1.0f;
            matrix._22 = 1.0f;
            matrix._33 = 1.0f;
            matrix._44 = pulseFactor;
            if (SUCCEEDED(g_pulseEffect->SetValue(D2D1_COLORMATRIX_PROP_COLOR_MATRIX, matrix))) {
                finalEffect = g_pulseEffect.Get();
            }
        }
    }
    // Only the part of the shared target that belongs to this overlay is drawn.
    D2D1_RECT_F crop = D2D1::RectF(0.0f, 0.0f, (float)width, (float)height);
    g_d2dContext->DrawImage(finalEffect, nullptr, &crop);
}

// Returns true when a new frame was presented, false when nothing had to be
// drawn (unchanged since the last frame) or drawing failed.
float Hash01(uint32_t n, uint32_t salt) {
    uint32_t h = n * 747796405u + salt * 2891336453u + 12345u;
    h = ((h >> ((h >> 28) + 4)) ^ h) * 277803737u;
    h = (h >> 22) ^ h;
    return (float)(h & 0xffffff) / 16777216.0f;
}

ID2D1Geometry* GetHeartGeometry() {
    if (!g_heartGeometry && g_d2dFactory) {
        ComPtr<ID2D1PathGeometry> geometry;
        ComPtr<ID2D1GeometrySink> sink;
        if (SUCCEEDED(g_d2dFactory->CreatePathGeometry(&geometry)) &&
            SUCCEEDED(geometry->Open(&sink))) {
            sink->BeginFigure({0.0f, 0.9f}, D2D1_FIGURE_BEGIN_FILLED);
            sink->AddBezier({{-0.2f, 0.7f}, {-1.0f, 0.2f}, {-1.0f, -0.3f}});
            sink->AddBezier({{-1.0f, -0.8f}, {-0.2f, -1.0f}, {0.0f, -0.45f}});
            sink->AddBezier({{0.2f, -1.0f}, {1.0f, -0.8f}, {1.0f, -0.3f}});
            sink->AddBezier({{1.0f, 0.2f}, {0.2f, 0.7f}, {0.0f, 0.9f}});
            sink->EndFigure(D2D1_FIGURE_END_CLOSED);
            if (SUCCEEDED(sink->Close())) g_heartGeometry = geometry;
        }
    }
    return g_heartGeometry.Get();
}

ID2D1Geometry* GetLeafGeometry() {
    if (!g_leafGeometry && g_d2dFactory) {
        ComPtr<ID2D1PathGeometry> geometry;
        ComPtr<ID2D1GeometrySink> sink;
        if (SUCCEEDED(g_d2dFactory->CreatePathGeometry(&geometry)) &&
            SUCCEEDED(geometry->Open(&sink))) {
            sink->BeginFigure({0.0f, -1.0f}, D2D1_FIGURE_BEGIN_FILLED);
            sink->AddBezier({{0.95f, -0.45f}, {0.95f, 0.45f}, {0.0f, 1.0f}});
            sink->AddBezier({{-0.95f, 0.45f}, {-0.95f, -0.45f}, {0.0f, -1.0f}});
            sink->EndFigure(D2D1_FIGURE_END_CLOSED);
            if (SUCCEEDED(sink->Close())) g_leafGeometry = geometry;
        }
    }
    return g_leafGeometry.Get();
}

ID2D1Geometry* GetStarGeometry() {
    if (!g_starGeometry && g_d2dFactory) {
        ComPtr<ID2D1PathGeometry> geometry;
        ComPtr<ID2D1GeometrySink> sink;
        if (SUCCEEDED(g_d2dFactory->CreatePathGeometry(&geometry)) &&
            SUCCEEDED(geometry->Open(&sink))) {
            // A four-pointed sparkle: eight points alternating between two radii.
            for (int k = 0; k < 8; k++) {
                const float angle = (float)k * 0.78539816f;
                const float radius = (k % 2 == 0) ? 1.0f : 0.26f;
                const D2D1_POINT_2F point = {cosf(angle) * radius, sinf(angle) * radius};
                if (k == 0) {
                    sink->BeginFigure(point, D2D1_FIGURE_BEGIN_FILLED);
                } else {
                    sink->AddLine(point);
                }
            }
            sink->EndFigure(D2D1_FIGURE_END_CLOSED);
            if (SUCCEEDED(sink->Close())) g_starGeometry = geometry;
        }
    }
    return g_starGeometry.Get();
}

// A point of the rounded rectangle's outline, walking clockwise from the top
// edge, with the outward direction there.
void OutlinePoint(const D2D1_ROUNDED_RECT& rr, float r, float distance, float& x, float& y,
                  float& nx, float& ny) {
    const D2D1_RECT_F& rc = rr.rect;
    const float sw = std::max(0.0f, rc.right - rc.left - 2.0f * r);
    const float sh = std::max(0.0f, rc.bottom - rc.top - 2.0f * r);
    const float arc = 1.5707963f * r;
    auto onArc = [&](float cx, float cy, float startAngle, float along) {
        const float angle = startAngle + (arc > 0.0f ? along / arc : 0.0f) * 1.5707963f;
        nx = cosf(angle);
        ny = sinf(angle);
        x = cx + nx * r;
        y = cy + ny * r;
    };
    float d = distance;
    if (d < sw) {
        x = rc.left + r + d;
        y = rc.top;
        nx = 0;
        ny = -1;
        return;
    }
    d -= sw;
    if (d < arc) {
        onArc(rc.right - r, rc.top + r, -1.5707963f, d);
        return;
    }
    d -= arc;
    if (d < sh) {
        x = rc.right;
        y = rc.top + r + d;
        nx = 1;
        ny = 0;
        return;
    }
    d -= sh;
    if (d < arc) {
        onArc(rc.right - r, rc.bottom - r, 0.0f, d);
        return;
    }
    d -= arc;
    if (d < sw) {
        x = rc.right - r - d;
        y = rc.bottom;
        nx = 0;
        ny = 1;
        return;
    }
    d -= sw;
    if (d < arc) {
        onArc(rc.left + r, rc.bottom - r, 1.5707963f, d);
        return;
    }
    d -= arc;
    if (d < sh) {
        x = rc.left;
        y = rc.bottom - r - d;
        nx = -1;
        ny = 0;
        return;
    }
    d -= sh;
    onArc(rc.left + r, rc.top + r, 3.1415927f, d);
}

// Draws the decorations of the current festive theme along the border.
void DrawFestive(const D2D1_ROUNDED_RECT& rr, float opacity) {
    const FestiveTheme* theme = FindFestiveTheme(g_settings.festiveTheme);
    if (!theme || !g_d2dContext) return;
    if (!g_festiveBrush && FAILED(g_d2dContext->CreateSolidColorBrush(
                               D2D1::ColorF(1.0f, 1.0f, 1.0f), &g_festiveBrush))) {
        return;
    }
    ID2D1SolidColorBrush* brush = g_festiveBrush.Get();
    const float dpi = g_dpiScale;
    const D2D1_RECT_F& rc = rr.rect;
    const float width = rc.right - rc.left;
    const float height = rc.bottom - rc.top;
    if (width <= 0.0f || height <= 0.0f) return;
    const float r = std::max(0.0f, std::min(rr.radiusX, std::min(width, height) / 2.0f));
    const float total = 2.0f * std::max(0.0f, width - 2.0f * r) +
                        2.0f * std::max(0.0f, height - 2.0f * r) + 6.2831853f * r;
    if (total <= 0.0f) return;
    const int count =
        std::clamp((int)(total / dpi / 1000.0f * (float)g_settings.festiveDensity), 6, 260);
    const float seconds = g_reduceMotion ? 0.0f : (float)(g_frameTick % 3600000ULL) / 1000.0f;
    const float strokeHalf = std::max(0.0f, (float)g_settings.borderWidth) * dpi * 0.5f;
    const float scale = theme->scale > 0.0f ? theme->scale : 1.0f;

    for (int i = 0; i < count; i++) {
        const float seedSize = Hash01(i, 1);
        const float seedPhase = Hash01(i, 2);
        const float seedRate = 0.35f + Hash01(i, 3) * 0.9f;
        const float seedBand = Hash01(i, 4);

        float along =
            ((float)i + 0.5f) / (float)count * total + (seedSize - 0.5f) * total / count * 0.5f;
        along = fmodf(along + theme->speed * dpi * seconds, total);
        if (along < 0.0f) along += total;
        float x, y, nx, ny;
        OutlinePoint(rr, r, along, x, y, nx, ny);

        const float wave = 0.5f + 0.5f * sinf(6.2831853f * (seconds * seedRate + seedPhase));
        const float alpha = (1.0f - theme->twinkle + theme->twinkle * wave) * opacity;
        const uint32_t rgb = theme->colors[i % theme->colorCount];

        float shift = 0.0f;  // along the outward direction
        if (theme->inward > 0.0f) {
            shift =
                -(strokeHalf +
                  (3.0f + 9.0f * seedBand + 2.0f * sinf(seconds * 0.9f + seedPhase * 6.28f)) * dpi);
        }
        const float cx = x + nx * shift;
        const float cy = y + ny * shift;
        const D2D1_POINT_2F center = {cx, cy};

        switch (theme->shape) {
            case kShapeBulb: {
                const float size = (2.2f + 1.6f * seedSize) * dpi * scale;
                brush->SetColor(D2D1::ColorF(rgb, alpha * 0.18f));
                g_d2dContext->FillEllipse(D2D1::Ellipse(center, size * 1.9f, size * 1.9f), brush);
                brush->SetColor(D2D1::ColorF(rgb, alpha));
                g_d2dContext->FillEllipse(D2D1::Ellipse(center, size, size), brush);
                brush->SetColor(D2D1::ColorF(0xffffff, alpha * 0.8f));
                g_d2dContext->FillEllipse(
                    D2D1::Ellipse({cx - size * 0.3f, cy - size * 0.3f}, size * 0.3f, size * 0.3f),
                    brush);
                break;
            }
            case kShapeFlake: {
                const float size = (3.0f + 2.5f * seedSize) * dpi * scale;
                const float spin = seconds * 0.6f + seedPhase * 6.28f;
                brush->SetColor(D2D1::ColorF(rgb, alpha));
                for (int k = 0; k < 3; k++) {
                    const float angle = spin + (float)k * 1.0471976f;
                    const float ax = cosf(angle) * size;
                    const float ay = sinf(angle) * size;
                    g_d2dContext->DrawLine({cx - ax, cy - ay}, {cx + ax, cy + ay}, brush,
                                           std::max(1.0f, 0.9f * dpi));
                }
                g_d2dContext->FillEllipse(D2D1::Ellipse(center, size * 0.28f, size * 0.28f), brush);
                break;
            }
            case kShapeStar:
            case kShapeHeart: {
                ID2D1Geometry* geometry =
                    theme->shape == kShapeStar ? GetStarGeometry() : GetHeartGeometry();
                if (!geometry) break;
                const bool star = theme->shape == kShapeStar;
                const float size =
                    (4.0f + 3.0f * seedSize) * dpi * scale * (star ? 0.4f + 0.6f * wave : 1.0f);
                const float tilt = star ? 0.0f : 18.0f * sinf(seconds * 0.8f + seedPhase * 6.28f);
                g_d2dContext->SetTransform(D2D1::Matrix3x2F::Scale(size, size) *
                                           D2D1::Matrix3x2F::Rotation(tilt) *
                                           D2D1::Matrix3x2F::Translation(cx, cy));
                brush->SetColor(D2D1::ColorF(rgb, alpha));
                g_d2dContext->FillGeometry(geometry, brush);
                g_d2dContext->SetTransform(D2D1::Matrix3x2F::Identity());
                break;
            }
            case kShapeFlower: {
                const float size = (3.4f + 1.6f * seedSize) * dpi * scale;
                const float turn =
                    seedPhase * 1.2566371f + 0.3f * sinf(seconds * 0.7f + seedPhase * 6.28f);
                brush->SetColor(D2D1::ColorF(rgb, alpha));
                for (int k = 0; k < 5; k++) {
                    const float angle = turn + (float)k * 1.2566371f;
                    g_d2dContext->FillEllipse(D2D1::Ellipse({cx + cosf(angle) * size * 0.62f,
                                                             cy + sinf(angle) * size * 0.62f},
                                                            size * 0.5f, size * 0.5f),
                                              brush);
                }
                brush->SetColor(D2D1::ColorF(0xffc83d, alpha));
                g_d2dContext->FillEllipse(D2D1::Ellipse(center, size * 0.3f, size * 0.3f), brush);
                break;
            }
            case kShapeSun: {
                const float size = (2.8f + 1.4f * seedSize) * dpi * scale;
                const float spin = seconds * 0.5f + seedPhase * 6.28f;
                brush->SetColor(D2D1::ColorF(rgb, alpha));
                for (int k = 0; k < 8; k++) {
                    const float angle = spin + (float)k * 0.78539816f;
                    g_d2dContext->DrawLine(
                        {cx + cosf(angle) * size * 1.0f, cy + sinf(angle) * size * 1.0f},
                        {cx + cosf(angle) * size * 1.7f, cy + sinf(angle) * size * 1.7f}, brush,
                        std::max(1.0f, 0.8f * dpi));
                }
                g_d2dContext->FillEllipse(D2D1::Ellipse(center, size * 0.75f, size * 0.75f), brush);
                break;
            }
            case kShapeLeaf: {
                ID2D1Geometry* geometry = GetLeafGeometry();
                if (!geometry) break;
                const float size = (3.8f + 2.2f * seedSize) * dpi * scale;
                const float tilt =
                    seedPhase * 360.0f + 25.0f * sinf(seconds * 1.1f + seedPhase * 6.28f);
                g_d2dContext->SetTransform(D2D1::Matrix3x2F::Scale(size * 0.6f, size) *
                                           D2D1::Matrix3x2F::Rotation(tilt) *
                                           D2D1::Matrix3x2F::Translation(cx, cy));
                brush->SetColor(D2D1::ColorF(rgb, alpha));
                g_d2dContext->FillGeometry(geometry, brush);
                g_d2dContext->SetTransform(D2D1::Matrix3x2F::Identity());
                break;
            }
            case kShapeEgg: {
                const float size = (3.6f + 1.6f * seedSize) * dpi * scale;
                g_d2dContext->SetTransform(
                    D2D1::Matrix3x2F::Rotation(seedPhase * 40.0f - 20.0f, center));
                brush->SetColor(D2D1::ColorF(rgb, alpha));
                g_d2dContext->FillEllipse(D2D1::Ellipse(center, size * 0.72f, size), brush);
                brush->SetColor(D2D1::ColorF(0xffffff, alpha * 0.6f));
                g_d2dContext->DrawLine({cx - size * 0.7f, cy + size * 0.1f},
                                       {cx + size * 0.7f, cy + size * 0.1f}, brush,
                                       std::max(1.0f, size * 0.28f));
                g_d2dContext->SetTransform(D2D1::Matrix3x2F::Identity());
                break;
            }
        }
    }
}

bool RenderFrame(OverlayWindow& overlay, float angle, bool isActive) {
    if (!overlay.overlayWnd || !IsWindowVisible(overlay.overlayWnd) || !g_d2dContext ||
        !overlay.swapChain) {
        return false;
    }

    RECT rc;
    GetClientRect(overlay.overlayWnd, &rc);
    UINT width = rc.right - rc.left;
    UINT height = rc.bottom - rc.top;
    if (width == 0 || height == 0) return false;

    g_dpiScale = overlay.dpiScale;
    GradientCache& gradient = g_gradientCache[isActive ? 1 : 0];
    if (!EnsureGradient(isActive, gradient)) return false;

    if (!overlay.fadeStart) overlay.fadeStart = g_frameTick;
    float fade = 1.0f;
    if (g_settings.fadeIn) {
        float t = std::min(1.0f, (float)(g_frameTick - overlay.fadeStart) / 250.0f);
        fade = 1.0f - (1.0f - t) * (1.0f - t) * (1.0f - t);
    }
    int opacityPercent = isActive ? g_settings.activeOpacity : g_settings.inactiveOpacity;
    opacityPercent = std::max(0, std::min(100, opacityPercent));
    float opacity = (opacityPercent / 100.0f) * fade;

    // "angle" is the position in the animation cycle (0..360). Each animation
    // type turns it into a different movement; a still border stays at 45.
    const bool animated =
        (isActive ? g_settings.animateActive : g_settings.animateInactive) && !g_reduceMotion;
    const float cycle = angle / 360.0f;
    const float wave = sinf(cycle * 6.2831853f);
    float gradientAngle = angle;
    bool flowing = false;
    if (!animated) {
        gradientAngle = 45.0f;
    } else if (g_settings.animationType == L"sweep") {
        gradientAngle = 45.0f + 80.0f * wave;
    } else if (g_settings.animationType == L"slide") {
        gradientAngle = 45.0f;
        flowing = true;
    } else if (g_settings.animationType == L"breathe") {
        gradientAngle = 45.0f;
        opacity *= 0.3f + 0.7f * (0.5f + 0.5f * wave);
    }
    g_dashPhase = animated ? cycle : 0.0f;

    float pulseFactor = 1.0f;
    if (isActive && g_settings.glowBlur > 0.0f && g_settings.glowPulse && !g_reduceMotion &&
        g_settings.glowPulseSpeedMs > 0) {
        float phase = (float)(g_frameTick % (ULONGLONG)g_settings.glowPulseSpeedMs) /
                      (float)g_settings.glowPulseSpeedMs;
        pulseFactor = 0.35f + 0.65f * (0.5f + 0.5f * sinf(phase * 6.2831853f));
    }

    RenderKey key;
    key.width = width;
    key.height = height;
    key.angle = (gradient.angleDependent || (animated && IsDashAnimated()))
                    ? (int)lroundf(angle * 8.0f)
                    : 0;
    key.active = isActive;
    key.opacity = (int)lroundf(opacity * 255.0f);
    key.pulse = (int)lroundf(pulseFactor * 255.0f);
    key.dpi = (int)lroundf(g_dpiScale * 100.0f);
    key.insetLeft = overlay.insetLeft;
    key.insetTop = overlay.insetTop;
    key.insetRight = overlay.insetRight;
    key.insetBottom = overlay.insetBottom;
    key.square = overlay.squareCorners;
    key.fx = (isActive && FindFestiveTheme(g_settings.festiveTheme))
                 ? (g_reduceMotion ? 1 : (int)(g_frameTick >> 3) + 1)
                 : 0;
    key.generation = g_settingsGeneration;
    if (overlay.hasLastKey && overlay.lastKey == key) return false;
    if (overlay.covered && overlay.hasLastKey && fade >= 1.0f) {
        // Nobody can see it: keep the last frame if only the animation moved.
        RenderKey still = key;
        still.angle = overlay.lastKey.angle;
        still.opacity = overlay.lastKey.opacity;
        still.pulse = overlay.lastKey.pulse;
        still.fx = overlay.lastKey.fx;
        if (overlay.lastKey == still) return false;
    }
    overlay.hasLastKey = false;

    DXGI_SWAP_CHAIN_DESC1 desc = {};
    if (FAILED(overlay.swapChain->GetDesc1(&desc))) return false;
    if (desc.Width != width || desc.Height != height) {
        g_d2dContext->SetTarget(nullptr);
        if (FAILED(overlay.swapChain->ResizeBuffers(2, width, height, DXGI_FORMAT_B8G8R8A8_UNORM,
                                                    0))) {
            return false;
        }
    }

    ComPtr<IDXGISurface> dxgiBackBuffer;
    if (FAILED(overlay.swapChain->GetBuffer(0, __uuidof(IDXGISurface), &dxgiBackBuffer))) {
        return false;
    }

    D2D1_BITMAP_PROPERTIES1 bp = D2D1::BitmapProperties1(
        D2D1_BITMAP_OPTIONS_TARGET | D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
    ComPtr<ID2D1Bitmap1> targetBitmap;
    if (FAILED(
            g_d2dContext->CreateBitmapFromDxgiSurface(dxgiBackBuffer.Get(), &bp, &targetBitmap)) ||
        !targetBitmap) {
        return false;
    }
    g_d2dContext->SetTarget(targetBitmap.Get());

    float rad = gradientAngle * (3.14159265f / 180.0f);
    float cx = width / 2.0f;
    float cy = height / 2.0f;
    float r = sqrtf(cx * cx + cy * cy);
    // "Flow" moves the whole gradient along its axis. The gradient mirrors past
    // its ends, so a shift of two axis lengths is exactly one seamless loop.
    const float shift = flowing ? cycle * 4.0f * r : 0.0f;
    const float dirX = cosf(rad);
    const float dirY = sinf(rad);
    ID2D1LinearGradientBrush* brush = gradient.brush.Get();
    brush->SetStartPoint({cx - dirX * r + dirX * shift, cy - dirY * r + dirY * shift});
    brush->SetEndPoint({cx + dirX * r + dirX * shift, cy + dirY * r + dirY * shift});
    brush->SetOpacity(opacity);

    float glowMargin = (float)GetOverlayMargin();
    const float radius = GetEffectiveRadius(overlay.squareCorners, isActive) * g_dpiScale;
    D2D1_ROUNDED_RECT roundedRect =
        D2D1::RoundedRect(D2D1::RectF(glowMargin + overlay.insetLeft, glowMargin + overlay.insetTop,
                                      (float)width - glowMargin - overlay.insetRight,
                                      (float)height - glowMargin - overlay.insetBottom),
                          radius, radius);

    g_d2dContext->BeginDraw();
    g_d2dContext->Clear(D2D1::ColorF(0, 0, 0, 0));
    if (g_settings.glowBlur > 0.0f) {
        DrawGlowLayer(width, height, brush, roundedRect, pulseFactor);
    }
    HRESULT borderResult = DrawStyledBorder(g_d2dContext.Get(), brush, roundedRect);
    if (FAILED(borderResult)) {
        Wh_Log(L"Failed to draw styled border (HRESULT 0x%08X)", (unsigned int)borderResult);
    }
    if (isActive) DrawFestive(roundedRect, opacity);
    HRESULT drawResult = g_d2dContext->EndDraw();
    g_d2dContext->SetTarget(nullptr);
    if (drawResult == (HRESULT)D2DERR_RECREATE_TARGET) g_deviceLost = true;
    if (FAILED(drawResult)) return false;

    // The worker timer controls frame pacing; avoid a per-overlay VSync wait.
    HRESULT presentResult = overlay.swapChain->Present(0, 0);
    if (presentResult == DXGI_ERROR_DEVICE_REMOVED || presentResult == DXGI_ERROR_DEVICE_RESET) {
        g_deviceLost = true;
    }
    if (FAILED(presentResult)) return false;

    overlay.lastKey = key;
    overlay.hasLastKey = true;
    return true;
}

struct EnumerateWindowsData {
    std::vector<HWND>* windows;
};

BOOL CALLBACK EnumerateEligibleWindows(HWND hwnd, LPARAM lParam) {
    auto* data = reinterpret_cast<EnumerateWindowsData*>(lParam);
    if (!g_running) {
        return FALSE;
    }
    if (!IsWindowIgnored(hwnd)) {
        data->windows->push_back(hwnd);
    }
    return TRUE;
}

// Releases every DirectX object. The overlay windows must be destroyed first.
void ReleaseGraphicsResources() {
    for (auto& cache : g_gradientCache) {
        cache.stops.Reset();
        cache.brush.Reset();
        cache.generation = 0;
    }
    g_festiveBrush.Reset();
    g_heartGeometry.Reset();
    g_starGeometry.Reset();
    g_leafGeometry.Reset();
    g_pulseEffect.Reset();
    g_blurEffect.Reset();
    g_glowTarget.Reset();
    g_glowTargetWidth = 0;
    g_glowTargetHeight = 0;
    g_glowDirtyWidth = 0;
    g_glowDirtyHeight = 0;
    g_d2dContext.Reset();
    g_dcompDevice.Reset();
    g_d2dDevice.Reset();
    g_dashedStrokeStyle.Reset();
    g_animatedDashStyle.Reset();
    g_animatedDashKey = -1;
    g_dottedStrokeStyle.Reset();
    g_d2dFactory.Reset();
    g_dxgiFactory.Reset();
    g_dxgiDevice.Reset();
    g_d3dDevice.Reset();
}

void DestroyAllOverlays() {
    for (auto& overlay : *g_overlays) {
        DestroyOverlayWindow(overlay);
    }
    g_overlays->clear();
}

// After a driver update, a GPU reset or some sleep/resume cycles the DirectX
// device is gone and every overlay stops updating. Rebuild everything.
bool RecoverGraphicsDevice() {
    Wh_Log(L"Graphics device lost, recreating the overlays");
    DestroyAllOverlays();
    ReleaseGraphicsResources();
    HRESULT hr = InitDirect2D();
    if (FAILED(hr)) {
        Wh_Log(L"Failed to recreate Direct2D (HRESULT 0x%08X)", (unsigned int)hr);
        ReleaseGraphicsResources();
        return false;
    }
    g_deviceLost = false;
    return true;
}

// Asks the worker thread (via its message window) to resync the overlays. Several
// requests are coalesced into one.
void RequestSync() {
    HWND overlayWnd = g_overlayWnd.load();
    if (overlayWnd && !g_syncMessageQueued.exchange(true)) {
        if (!PostMessageW(overlayWnd, WM_APP + 1, 0, 0)) {
            g_syncMessageQueued = false;
        }
    }
}

// Windows that belong to the shell itself: the taskbar, its thumbnails and
// flyouts, and the Start menu and search. Using them takes the focus away from
// the application window, but the user is still "in" that window.
bool IsShellFocusWindow(HWND hwnd) {
    static HWND cachedWnd = nullptr;
    static bool cachedResult = false;
    if (hwnd == cachedWnd) return cachedResult;

    wchar_t className[64] = {};
    GetClassNameW(hwnd, className, 64);
    static const wchar_t* const classes[] = {
        L"Shell_TrayWnd",
        L"Shell_SecondaryTrayWnd",
        L"TaskListThumbnailWnd",
        L"TaskListOverlayWnd",
        L"NotifyIconOverflowWindow",
        L"TopLevelWindowForOverflowXamlIsland",
        L"XamlExplorerHostIslandWindow",
        L"Xaml_WindowedPopupClass",
        L"Windows.UI.Core.CoreWindow",
        L"ForegroundStaging",
        L"MultitaskingViewFrame",
        L"TaskSwitcherWnd",
        L"Shell_InputSwitchTopLevelWindow",
        L"WindhawkAnimatedGradientBordersTray",  // owns the menu of the tray icon
    };
    bool result = false;
    for (const wchar_t* cls : classes) {
        if (wcscmp(className, cls) == 0) {
            result = true;
            break;
        }
    }
    if (!result) {
        // Any other window of the shell process (explorer.exe) counts as well,
        // for example a taskbar flyout with a class that is not listed. The
        // caller still treats a window that has its own border (such as a
        // folder window) as a real window.
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        HANDLE process = pid ? OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid) : nullptr;
        if (process) {
            wchar_t path[MAX_PATH] = {};
            DWORD size = MAX_PATH;
            if (QueryFullProcessImageNameW(process, 0, path, &size)) {
                const wchar_t* name = wcsrchr(path, L'\\');
                name = name ? name + 1 : path;
                result = _wcsicmp(name, L"explorer.exe") == 0;
            }
            CloseHandle(process);
        }
        Wh_Log(L"Focus moved to window class %s (shell window: %d)", className, result ? 1 : 0);
    }
    cachedWnd = hwnd;
    cachedResult = result;
    return result;
}

// Milliseconds from the performance counter. GetTickCount64 only moves every
// 10-16 ms, which is too coarse to time single frames.
ULONGLONG GetFrameClockMs() {
    static const LONGLONG frequency = [] {
        LARGE_INTEGER value;
        QueryPerformanceFrequency(&value);
        return value.QuadPart;
    }();
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return (ULONGLONG)(counter.QuadPart / frequency * 1000 +
                       counter.QuadPart % frequency * 1000 / frequency);
}

// Whether nothing behind the window can be seen through it, as far as Windows
// can tell. Some apps have layered windows that are nevertheless fully opaque.
bool IsOpaqueWindow(HWND hwnd) {
    const LONG exStyle = GetWindowLongW(hwnd, GWL_EXSTYLE);
    if (exStyle & WS_EX_TRANSPARENT) return false;
    if (exStyle & WS_EX_LAYERED) {
        COLORREF colorKey = 0;
        BYTE alpha = 0;
        DWORD flags = 0;
        if (!GetLayeredWindowAttributes(hwnd, &colorKey, &alpha, &flags) ||
            (flags & LWA_COLORKEY) || ((flags & LWA_ALPHA) && alpha != 255)) {
            return false;
        }
    }
    RECT region = {};
    return GetWindowRgnBox(hwnd, &region) == ERROR;  // no custom window shape
}

// Finds the overlays that are entirely behind another window. Only windows that
// have an overlay themselves and are certainly opaque count as cover. Checked a
// few times per second, in one pass over the z-order.
void RefreshCoveredOverlays() {
    static ULONGLONG lastRefresh = 0;
    if (g_frameTick - lastRefresh < 100) return;
    lastRefresh = g_frameTick;

    const RECT screen = {
        GetSystemMetrics(SM_XVIRTUALSCREEN), GetSystemMetrics(SM_YVIRTUALSCREEN),
        GetSystemMetrics(SM_XVIRTUALSCREEN) + GetSystemMetrics(SM_CXVIRTUALSCREEN),
        GetSystemMetrics(SM_YVIRTUALSCREEN) + GetSystemMetrics(SM_CYVIRTUALSCREEN)};
    size_t remaining = 0;
    for (auto& overlay : *g_overlays) {
        overlay.covered = false;
        if (overlay.hasBounds) remaining++;
    }
    if (remaining < 2) return;

    std::vector<RECT> covers;
    int steps = 0;  // the z-order can change during the walk
    for (HWND wnd = GetTopWindow(nullptr); wnd && remaining > 0 && steps < 5000;
         wnd = GetWindow(wnd, GW_HWNDNEXT), steps++) {
        auto it = std::find_if(g_overlays->begin(), g_overlays->end(), [wnd](const auto& overlay) {
            return overlay.hasBounds && overlay.targetWnd == wnd;
        });
        if (it == g_overlays->end()) continue;
        remaining--;

        RECT area = {};
        if (IntersectRect(&area, &it->bounds, &screen)) {
            it->covered = std::any_of(covers.begin(), covers.end(), [&area](const RECT& cover) {
                return cover.left <= area.left && cover.top <= area.top &&
                       cover.right >= area.right && cover.bottom >= area.bottom;
            });
        }
        if (IsOpaqueWindow(wnd)) covers.push_back(it->targetRect);
    }
}

// A dialog has no border of its own, so while it is focused the window it
// belongs to stays the active one.
HWND GetActiveWindowWithOverlay(HWND foreground) {
    HWND wnd = foreground;
    for (int depth = 0; wnd && depth < 16; depth++) {
        for (const auto& overlay : *g_overlays) {
            if (overlay.targetWnd == wnd) return wnd;
        }
        wnd = GetWindow(wnd, GW_OWNER);
    }
    return foreground;
}

// Whether the active window is a fullscreen game or video. Transparent windows
// that fill the screen (screenshot tools and the like) and the shell do not count.
bool IsFullscreenAppActive() {
    HWND wnd = GetForegroundWindow();
    if (!wnd) return false;
    if (HWND owner = GetAncestor(wnd, GA_ROOTOWNER)) wnd = owner;
    return IsWindowVisible(wnd) && !IsIconic(wnd) && IsFullscreenWindow(wnd) &&
           !IsMaximizedWithFrame(wnd) && !(GetWindowLongW(wnd, GWL_EXSTYLE) & WS_EX_TOOLWINDOW) &&
           IsOpaqueWindow(wnd) && !IsShellFocusWindow(wnd);
}

// Starts or ends a pause and returns whether the mod is paused.
bool UpdatePause() {
    const PauseReason reason = !g_settings.bordersOn                            ? PauseReason::Off
                               : g_settings.gameMode && IsFullscreenAppActive() ? PauseReason::Game
                                                                                : PauseReason::None;
    if (reason != g_pauseReason) {
        g_pauseReason = reason;
        if (reason == PauseReason::None) {
            RequestSync();  // windows may have come and gone in the meantime
        } else {
            for (auto& overlay : *g_overlays) {
                HideCornerMasks(overlay);
                ShowWindow(overlay.overlayWnd, SW_HIDE);
                overlay.hasBounds = false;
                overlay.fadeStart = 0;
                overlay.hasLastKey = false;
                if (reason == PauseReason::Off) {
                    RestoreWindowCorners(overlay);
                    overlay.cornersGeneration = 0;  // apply them again afterwards
                }
            }
        }
    }
    return reason != PauseReason::None;
}

void RenderAllOverlays() {
    if (!g_running) return;

    ULONGLONG now = GetFrameClockMs();
    // Look at the Windows animation setting once per second.
    if (now - g_reduceMotionChecked >= 1000) {
        g_reduceMotionChecked = now;
        BOOL animationsOn = TRUE;
        SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &animationsOn, 0);
        const bool reduce = g_settings.respectReduceMotion && !animationsOn;
        if (reduce != g_reduceMotion) {
            g_reduceMotion = reduce;
            g_settingsGeneration++;
        }
    }
    if (g_lastTick > 0 && g_settings.animationDurationMs > 0 && !g_reduceMotion) {
        float deltaMs = (float)(now - g_lastTick);
        float degreesPerMs = 360.0f / (float)g_settings.animationDurationMs;
        // A positive angle step turns the gradient clockwise on the screen.
        auto advance = [&](float& angle, bool reverse) {
            float direction = reverse ? -1.0f : 1.0f;
            angle += direction * degreesPerMs * deltaMs;
            while (angle < 0.0f) angle += 360.0f;
            while (angle >= 360.0f) angle -= 360.0f;
        };
        advance(g_currentAngle, g_settings.animationReverse);
        advance(g_currentAngleInactive, g_settings.animationReverseInactive);
    }
    g_lastTick = now;
    g_frameTick = now;

    if (HWND wnd = GetForegroundWindow()) {
        wchar_t cls[32] = {};
        GetClassNameW(wnd, cls, ARRAYSIZE(cls));
        // Folder windows belong to the shell process, but they are programs here.
        if (wcscmp(cls, L"CabinetWClass") == 0 || !IsShellFocusWindow(wnd)) g_lastUserWnd = wnd;
    }

    if (UpdatePause()) return;

    if (g_deviceLost) {
        // Retry at most once per second until the GPU is back.
        if (now - g_lastRecoveryAttempt >= 1000) {
            g_lastRecoveryAttempt = now;
            if (RecoverGraphicsDevice()) RequestSync();
        }
        return;
    }

    if (g_locationSyncPending) {
        const ULONGLONG tick = GetTickCount64();
        if (tick - g_lastLocationSync.load() >= 100) {
            g_locationSyncPending = false;
            g_lastLocationSync = tick;
            RequestSync();
        }
    }

    HWND foregroundWnd = GetActiveWindowWithOverlay(GetForegroundWindow());
    if (g_settings.keepFocusOnShell) {
        // While the taskbar or Start menu has the focus, the window that was
        // active before keeps its "active" look. It changes only when another
        // window is focused.
        bool foregroundHasOverlay = false;
        if (foregroundWnd) {
            for (const auto& o : *g_overlays) {
                if (o.targetWnd == foregroundWnd) {
                    foregroundHasOverlay = true;
                    break;
                }
            }
        }
        if (foregroundWnd && (foregroundHasOverlay || !IsShellFocusWindow(foregroundWnd))) {
            g_lastActiveWnd = foregroundWnd;
        } else if (g_lastActiveWnd && IsWindow(g_lastActiveWnd)) {
            foregroundWnd = g_lastActiveWnd;
        }
    }
    // The automatic theme follows the calendar; look again every few minutes.
    {
        static ULONGLONG lastFestiveCheck = 0;
        if (IsAutomaticFestive(g_settings.festiveSetting) && now - lastFestiveCheck >= 300000) {
            lastFestiveCheck = now;
            const std::wstring before = g_settings.festiveTheme;
            ApplyFestiveTheme();
            if (before != g_settings.festiveTheme) g_settingsGeneration++;
        }
    }
    RefreshCoveredOverlays();
    bool presented = false;
    for (auto& overlay : *g_overlays) {
        if (!g_running) return;
        bool isActive = overlay.targetWnd == foregroundWnd;
        overlay.isForeground = isActive;
        UpdateOverlayPosition(overlay);
        const bool animated =
            (isActive ? g_settings.animateActive && g_settings.activeOpacity > 0
                      : g_settings.animateInactive && g_settings.inactiveOpacity > 0) &&
            !g_reduceMotion;
        float angle = animated ? (isActive ? g_currentAngle : g_currentAngleInactive) : 45.0f;
        if (RenderFrame(overlay, angle, isActive)) presented = true;
    }
    // Nothing changed since the last frame: skip the composition commit too.
    if (presented && g_running && g_dcompDevice) {
        g_dcompDevice->Commit();
    }

    // Safety net: a window can become eligible without an event we handle (for
    // example a UWP window that was still cloaked when the last event arrived).
    // If the foreground window has no overlay, resync, at most once per second.
    if (foregroundWnd && now - g_lastForegroundCheck >= 1000) {
        g_lastForegroundCheck = now;
        bool hasOverlay = std::any_of(
            g_overlays->begin(), g_overlays->end(),
            [foregroundWnd](const OverlayWindow& o) { return o.targetWnd == foregroundWnd; });
        if (!hasOverlay && !IsWindowIgnored(foregroundWnd)) {
            RequestSync();
        }
    }
}

void SyncOverlays() {
    if (!g_running) return;
    if (UpdatePause()) return;
    // Without a working graphics device no overlay can be created.
    if (!g_d3dDevice || !g_dxgiFactory || !g_dcompDevice) return;

    std::vector<HWND> eligibleWindows;
    EnumerateWindowsData data = {&eligibleWindows};
    EnumWindows(EnumerateEligibleWindows, reinterpret_cast<LPARAM>(&data));
    if (!g_running) return;

    // Diagnostics: say once why the on-screen keyboard window is or is not used.
    {
        static HWND lastKeyboard = nullptr;
        HWND keyboard = FindWindowW(L"OSKMainClass", nullptr);
        if (keyboard && keyboard != lastKeyboard) {
            lastKeyboard = keyboard;
            BOOL cloaked = FALSE;
            DwmGetWindowAttribute(keyboard, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
            RECT kr = {};
            GetWindowRect(keyboard, &kr);
            DWORD kpid = 0;
            GetWindowThreadProcessId(keyboard, &kpid);
            Wh_Log(
                L"Keyboard window found: visible %d, iconic %d, cloaked %d, style %08X, ex style "
                L"%08X, band %u, pid %lu, rect %ld,%ld,%ld,%ld, ignored %d, listed %d",
                (int)IsWindowVisible(keyboard), (int)IsIconic(keyboard), (int)cloaked,
                (unsigned)GetWindowLongW(keyboard, GWL_STYLE),
                (unsigned)GetWindowLongW(keyboard, GWL_EXSTYLE), (unsigned)GetBandForLog(keyboard),
                kpid, kr.left, kr.top, kr.right, kr.bottom, (int)IsWindowIgnored(keyboard),
                (int)(std::find(eligibleWindows.begin(), eligibleWindows.end(), keyboard) !=
                      eligibleWindows.end()));
        }
    }

    for (size_t i = 0; i < g_overlays->size();) {
        if (!g_running) return;
        HWND targetWnd = (*g_overlays)[i].targetWnd;
        if (std::find(eligibleWindows.begin(), eligibleWindows.end(), targetWnd) ==
            eligibleWindows.end()) {
            DestroyOverlayWindow((*g_overlays)[i]);
            g_overlays->erase(g_overlays->begin() + i);
        } else {
            ++i;
        }
    }

    for (HWND targetWnd : eligibleWindows) {
        if (!g_running) return;
        auto existing = std::find_if(
            g_overlays->begin(), g_overlays->end(),
            [targetWnd](const OverlayWindow& overlay) { return overlay.targetWnd == targetWnd; });
        if (existing != g_overlays->end()) continue;

        OverlayWindow overlay;
        HRESULT hr = CreateOverlayWindow(targetWnd, overlay);
        if (FAILED(hr)) {
            Wh_Log(L"Failed to create border overlay for window %p (HRESULT 0x%08X)", targetWnd,
                   (unsigned int)hr);
            continue;
        }
        g_overlays->push_back(std::move(overlay));
    }

    RenderAllOverlays();
}
void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG idObject, LONG, DWORD,
                           DWORD) {
    if (!g_running || IsOverlayWindow(hwnd) || idObject != OBJID_WINDOW) return;

    const bool shouldSync = event == EVENT_SYSTEM_FOREGROUND ||
                            event == EVENT_SYSTEM_MINIMIZESTART ||
                            event == EVENT_SYSTEM_MINIMIZEEND || event == EVENT_OBJECT_CREATE ||
                            event == EVENT_OBJECT_DESTROY || event == EVENT_OBJECT_SHOW ||
                            event == EVENT_OBJECT_CLOAKED || event == EVENT_OBJECT_UNCLOAKED ||
                            event == EVENT_OBJECT_LOCATIONCHANGE;
    if (!shouldSync) return;

    // A window is created hidden (or cloaked, for UWP apps) and becomes eligible
    // only when it is shown or uncloaked. These events also fire for child
    // windows, so only react to top-level windows.
    if ((event == EVENT_OBJECT_SHOW || event == EVENT_OBJECT_CLOAKED ||
         event == EVENT_OBJECT_UNCLOAKED) &&
        GetAncestor(hwnd, GA_PARENT) != GetDesktopWindow()) {
        return;
    }

    if (event == EVENT_OBJECT_LOCATIONCHANGE) {
        const ULONGLONG now = GetTickCount64();
        ULONGLONG last = g_lastLocationSync.load();
        if (now - last < 100 || !g_lastLocationSync.compare_exchange_strong(last, now)) {
            g_locationSyncPending = true;  // caught up by the next frames
            return;
        }
    }

    RequestSync();
}

void LoadSettings();

LRESULT CALLBACK OverlayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_APP + 1:
            g_syncMessageQueued = false;
            if (!g_running) return 0;
            SyncOverlays();
            return 0;
        case WM_APP + 2: {
            if (!g_running) return 0;
            LoadSettings();
            SyncOverlays();
            return 0;
        }
        case WM_CLOSE:
            if (hwnd == g_overlayWnd) {
                DestroyWindow(hwnd);
            }
            return 0;
        case WM_DESTROY:
            if (hwnd == g_overlayWnd) {
                PostQuitMessage(0);
            }
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// Handles messages and draws a frame at the configured rate until the mod stops.
// A window timer (SetTimer) is rounded up to the 15.6 ms system tick, which turns
// 60 FPS into about 40, so the frames are paced by a high-resolution timer.
void RunFrameLoop() {
#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif
    HANDLE timer = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
                                          TIMER_ALL_ACCESS);
    // Before Windows 10 1803 there is only the regular kind.
    if (!timer) timer = CreateWaitableTimerExW(nullptr, nullptr, 0, TIMER_ALL_ACCESS);
    if (!timer) Wh_Log(L"Failed to create the frame timer (error %lu)", GetLastError());

    LARGE_INTEGER frequency;
    QueryPerformanceFrequency(&frequency);
    auto counter = [] {
        LARGE_INTEGER value;
        QueryPerformanceCounter(&value);
        return value.QuadPart;
    };

    LONGLONG nextFrame = counter();
    while (g_running) {
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) g_running = false;
            if (!g_running) break;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
            if (counter() >= nextFrame) break;  // a busy queue must not delay the frame
        }
        if (!g_running) break;

        if (counter() >= nextFrame) {
            RenderAllOverlays();
            // While paused only the end of the pause is looked for; a change of the
            // active window is also noticed right away, through its event.
            const int fps = g_pauseReason != PauseReason::None ? 5
                            : g_settings.fps > 0               ? std::min(g_settings.fps, 240)
                                                               : 60;
            // Frames that were missed are skipped, and the thread always rests a little.
            nextFrame = std::max(nextFrame + frequency.QuadPart / fps,
                                 counter() + frequency.QuadPart / 1000);
        }

        const LONGLONG wait = std::max(0LL, nextFrame - counter());
        LARGE_INTEGER due;
        due.QuadPart = -std::max(1LL, wait * 10000000 / frequency.QuadPart);
        const bool armed = timer && SetWaitableTimer(timer, &due, 0, nullptr, nullptr, FALSE);
        MsgWaitForMultipleObjectsEx(armed ? 1 : 0, &timer,
                                    armed ? INFINITE : (DWORD)(wait * 1000 / frequency.QuadPart),
                                    QS_ALLINPUT, MWMO_INPUTAVAILABLE);
    }
    if (timer) CloseHandle(timer);
}

// The worker thread owns every window, DirectX object and WinEvent hook of the
// mod and releases all of them before it returns, so WhTool_ModUninit can simply
// wait for it to finish.
DWORD WINAPI OverlayThreadProc(LPVOID) {
    if (!GetModuleHandleExW(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCWSTR>(&OverlayWndProc), &g_modInstance)) {
        Wh_Log(L"Failed to get the mod module handle (error %lu)", GetLastError());
        g_running = false;
        return 1;
    }

    WNDCLASSEXW wc = {sizeof(WNDCLASSEXW)};
    wc.lpfnWndProc = OverlayWndProc;
    wc.hInstance = g_modInstance;
    wc.lpszClassName = g_overlayClassName;
    if (!RegisterClassExW(&wc)) {
        Wh_Log(L"Failed to register overlay window class (error %lu)", GetLastError());
        g_running = false;
        g_modInstance = nullptr;
        return 1;
    }

    // Unwinds everything created so far; used by the early exits below.
    auto finish = [&](DWORD exitCode) -> DWORD {
        g_running = false;
        if (g_overlayWnd && IsWindow(g_overlayWnd)) DestroyWindow(g_overlayWnd);
        g_overlayWnd = nullptr;
        UnregisterClassW(g_overlayClassName, wc.hInstance);
        g_modInstance = nullptr;
        return exitCode;
    };

    g_overlayWnd = CreateWindowExW(0, wc.lpszClassName, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr,
                                   wc.hInstance, nullptr);
    if (!g_overlayWnd) {
        Wh_Log(L"Failed to create overlay message window (error %lu)", GetLastError());
        return finish(1);
    }

    if (!g_running) {
        return finish(0);
    }

    g_overlays.emplace();
    HRESULT initHr = InitDirect2D();
    if (FAILED(initHr)) {
        Wh_Log(L"Failed to initialize Direct2D (HRESULT 0x%08X)", (unsigned int)initHr);
        ReleaseGraphicsResources();
        g_overlays.reset();
        return finish(1);
    }

    g_winEventHooks[0] = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
                                         WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    g_winEventHooks[1] = SetWinEventHook(EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND,
                                         nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    g_winEventHooks[2] = SetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_SHOW, nullptr,
                                         WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    g_winEventHooks[3] = SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE,
                                         nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    g_winEventHooks[4] = SetWinEventHook(EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED, nullptr,
                                         WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    for (size_t i = 0; i < ARRAYSIZE(g_winEventHooks); i++) {
        if (!g_winEventHooks[i]) {
            Wh_Log(L"Failed to install window event hook %d (error %lu)", static_cast<int>(i),
                   GetLastError());
        }
    }

    SyncOverlays();
    RunFrameLoop();

    g_running = false;
    for (auto& hook : g_winEventHooks) {
        if (hook) UnhookWinEvent(hook);
        hook = nullptr;
    }
    DestroyAllOverlays();
    g_overlays.reset();
    ReleaseGraphicsResources();

    return finish(0);
}

// One program of the exclusion list in Windhawk, in lowercase and without quotes
// around it. Empty at the end of the list.
std::wstring ReadExcludedProcess(int index) {
    PCWSTR rawName = Wh_GetStringSetting(L"behavior.excludedProcesses[%d]", index);
    std::wstring name = rawName;
    Wh_FreeStringSetting(rawName);
    if (name.empty()) return name;
    const size_t first = name.find_first_not_of(L" \t\"");
    // A line with only spaces is not the end of the list and matches no program.
    if (first == std::wstring::npos) return L" ";
    name = name.substr(first, name.find_last_not_of(L" \t\"") - first + 1);
    CharLowerBuffW(name.data(), (DWORD)name.size());
    return name;
}

// ---------------------------------------------------------------------------
// Tray icon. It lives on its own thread, because an open menu runs its own
// message loop and would otherwise stop the animation. A mod cannot write to its
// settings, so what is picked in the menu is kept in the mod's local storage,
// next to the value the setting had at that moment. Once that setting is changed
// in Windhawk the two no longer match and the choice is dropped, so the last
// change always wins.
// ---------------------------------------------------------------------------

constexpr UINT kTrayIconId = 0x41474201;
constexpr UINT kTrayCallbackMsg = WM_APP + 10;
constexpr UINT kTrayRefreshMsg = WM_APP + 11;
constexpr UINT kTrayStopMsg = WM_APP + 12;
constexpr UINT_PTR kTrayRetryTimer = 1;

constexpr UINT kCmdToggle = 1;
constexpr UINT kCmdGameMode = 2;
constexpr UINT kCmdMaximized = 3;
constexpr UINT kCmdReset = 4;
constexpr UINT kCmdOnlyActive = 5;
constexpr UINT kCmdExclude = 6;
constexpr UINT kCmdGlowPulse = 7;
constexpr UINT kCmdOpenWindhawk = 8;
constexpr UINT kCmdColors = 100;
constexpr UINT kCmdAnimation = 200;
constexpr UINT kCmdFestive = 300;
constexpr UINT kCmdSpeed = 400;
constexpr UINT kCmdWidth = 500;
constexpr UINT kCmdLineStyle = 600;

// Texts in the order of GetTrayLanguage.
struct TrayText {
    const wchar_t* text[7];
};
// One value of a setting and its name in the menu.
struct TrayOption {
    const wchar_t* value;
    TrayText name;
};

const TrayOption kColorOptions[] = {
    {L"rainbow",
     {{L"Rainbow", L"Degradé arco-íris", L"Gradiente arco-íris", L"Arc-en-ciel", L"Regenbogen",
       L"Arcobaleno", L"Arcoíris"}}},
    {L"custom",
     {{L"Custom colors", L"Degradé com cores personalizadas", L"Gradiente com cores personalizadas",
       L"Couleurs personnalisées", L"Eigene Farben", L"Colori personalizzati",
       L"Colores personalizados"}}},
    {L"solid",
     {{L"Solid color", L"Cor sólida", L"Cor sólida", L"Couleur unie", L"Einfarbig", L"Colore unico",
       L"Color sólido"}}},
    {L"sunset",
     {{L"Sunset", L"Pôr do sol", L"Pôr do sol", L"Coucher de soleil", L"Sonnenuntergang",
       L"Tramonto", L"Atardecer"}}},
    {L"ocean", {{L"Ocean", L"Oceano", L"Oceano", L"Océan", L"Ozean", L"Oceano", L"Océano"}}},
    {L"aurora", {{L"Aurora", L"Aurora", L"Aurora", L"Aurore", L"Aurora", L"Aurora", L"Aurora"}}},
    {L"neon", {{L"Neon", L"Néon", L"Neon", L"Néon", L"Neon", L"Neon", L"Neón"}}},
    {L"fire", {{L"Fire", L"Fogo", L"Fogo", L"Feu", L"Feuer", L"Fuoco", L"Fuego"}}},
    {L"candy",
     {{L"Candy", L"Algodão doce", L"Algodão-doce", L"Bonbon", L"Zuckerwatte", L"Caramella",
       L"Algodón de azúcar"}}},
};

const TrayOption kAnimationOptions[] = {
    {L"rotate",
     {{L"Rotate", L"Rotação", L"Rotação", L"Rotation", L"Rotation", L"Rotazione", L"Rotación"}}},
    {L"sweep",
     {{L"Sweep (swings back and forth)", L"Balanço (vai e vem)", L"Balanço (vai e vem)",
       L"Balancement (va-et-vient)", L"Pendeln (hin und her)", L"Oscillazione (avanti e indietro)",
       L"Balanceo (de ida y vuelta)"}}},
    {L"slide",
     {{L"Flow (colors slide along)", L"Fluxo (as cores deslizam)", L"Fluxo (as cores deslizam)",
       L"Flux (les couleurs glissent)", L"Fluss (Farben gleiten entlang)",
       L"Flusso (i colori scorrono)", L"Flujo (los colores se deslizan)"}}},
    {L"breathe",
     {{L"Breathe (fades in and out)", L"Respirar (esbate e reaparece)",
       L"Respirar (esmaece e reaparece)", L"Respiration (fondu entrant et sortant)",
       L"Atmen (ein- und ausblenden)", L"Respiro (dissolvenza avanti e indietro)",
       L"Respiración (se desvanece y reaparece)"}}},
};

const TrayOption kFestiveOptions[] = {
    {L"none",
     {{L"Off", L"Desligado", L"Desligado", L"Désactivé", L"Aus", L"Disattivato", L"Desactivado"}}},
    {L"auto",
     {{L"Automatic (holidays by date)", L"Automático (festas pela data)",
       L"Automático (festas pela data)", L"Automatique (fêtes selon la date)",
       L"Automatisch (Feiertage nach Datum)", L"Automatico (feste in base alla data)",
       L"Automático (fiestas por fecha)"}}},
    {L"autoSeasons",
     {{L"Automatic (holidays, otherwise the season)",
       L"Automático (festas e, fora delas, a estação)",
       L"Automático (festas e, fora delas, a estação)", L"Automatique (fêtes, sinon la saison)",
       L"Automatisch (Feiertage, sonst Jahreszeit)", L"Automatico (feste, altrimenti la stagione)",
       L"Automático (fiestas y, si no, la estación)"}}},
    {L"christmas",
     {{L"Christmas lights", L"Luzes de Natal", L"Luzes de Natal", L"Lumières de Noël",
       L"Weihnachtslichter", L"Luci di Natale", L"Luces de Navidad"}}},
    {L"snow", {{L"Snow", L"Neve", L"Neve", L"Neige", L"Schnee", L"Neve", L"Nieve"}}},
    {L"newyear",
     {{L"New Year sparkles", L"Brilhos de Ano Novo", L"Brilhos de Ano Novo",
       L"Étincelles du Nouvel An", L"Neujahrsfunken", L"Scintille di Capodanno",
       L"Destellos de Año Nuevo"}}},
    {L"halloween",
     {{L"Halloween", L"Halloween", L"Halloween", L"Halloween", L"Halloween", L"Halloween",
       L"Halloween"}}},
    {L"valentine",
     {{L"Valentine's hearts", L"Corações de São Valentim", L"Corações do Dia dos Namorados",
       L"Cœurs de la Saint-Valentin", L"Valentinsherzen", L"Cuori di San Valentino",
       L"Corazones de San Valentín"}}},
    {L"easter",
     {{L"Easter eggs", L"Ovos de Páscoa", L"Ovos de Páscoa", L"Œufs de Pâques", L"Ostereier",
       L"Uova di Pasqua", L"Huevos de Pascua"}}},
    {L"spring",
     {{L"Spring blossoms", L"Flores da primavera", L"Flores da primavera", L"Fleurs de printemps",
       L"Frühlingsblüten", L"Fiori di primavera", L"Flores de primavera"}}},
    {L"summer",
     {{L"Summer sun", L"Sol de verão", L"Sol de verão", L"Soleil d'été", L"Sommersonne",
       L"Sole d'estate", L"Sol de verano"}}},
    {L"autumn",
     {{L"Autumn leaves", L"Folhas de outono", L"Folhas de outono", L"Feuilles d'automne",
       L"Herbstblätter", L"Foglie d'autunno", L"Hojas de otoño"}}},
    {L"winter",
     {{L"Winter frost", L"Gelo de inverno", L"Gelo de inverno", L"Givre d'hiver", L"Winterfrost",
       L"Brina d'inverno", L"Escarcha de invierno"}}},
};

const TrayText kTextBorders = {{L"Show borders", L"Mostrar contornos", L"Mostrar bordas",
                                L"Afficher les bordures", L"Rahmen anzeigen", L"Mostra i bordi",
                                L"Mostrar bordes"}};
const TrayText kTextGameMode = {{L"Game Mode", L"Modo jogo", L"Modo jogo", L"Mode jeu",
                                 L"Spielmodus", L"Modalità gioco", L"Modo juego"}};
const TrayText kTextMaximized = {
    {L"Show Border on Maximized Windows", L"Mostrar contorno em janelas maximizadas",
     L"Mostrar borda em janelas maximizadas", L"Afficher la bordure sur les fenêtres maximisées",
     L"Rahmen bei maximierten Fenstern anzeigen", L"Mostra il bordo sulle finestre ingrandite",
     L"Mostrar borde en ventanas maximizadas"}};
const TrayText kTextColors = {
    {L"Colors", L"Cores", L"Cores", L"Couleurs", L"Farben", L"Colori", L"Colores"}};
const TrayText kTextAnimation = {{L"Border Animation", L"Animação do contorno",
                                  L"Animação da borda", L"Animation du contour", L"Rahmenanimation",
                                  L"Animazione del bordo", L"Animación del borde"}};
const TrayText kTextFestive = {{L"Festive Theme", L"Tema festivo", L"Tema festivo", L"Thème festif",
                                L"Festliches Thema", L"Tema festivo", L"Tema festivo"}};
const TrayOption kLineOptions[] = {
    {L"solid",
     {{L"Solid", L"Sólida", L"Sólida", L"Pleine", L"Durchgezogen", L"Continua", L"Sólida"}}},
    {L"dashed",
     {{L"Dashed", L"Tracejada", L"Tracejada", L"Tiretée", L"Gestrichelt", L"Tratteggiata",
       L"Discontinua"}}},
    {L"dotted",
     {{L"Dotted", L"Pontilhada", L"Pontilhada", L"Pointillée", L"Gepunktet", L"Punteggiata",
       L"Punteada"}}},
    {L"double", {{L"Double", L"Dupla", L"Dupla", L"Double", L"Doppelt", L"Doppia", L"Doble"}}},
    {L"offset",
     {{L"Offset Path", L"Deslocada", L"Deslocada", L"Décalée", L"Versetzt", L"Spostata",
       L"Desplazada"}}},
    {L"variable",
     {{L"Variable Width", L"Largura variável", L"Largura variável", L"Largeur variable",
       L"Variable Breite", L"Larghezza variabile", L"Ancho variable"}}},
};
const TrayOption kWidthOptions[] = {
    {L"1", {{L"1 px", L"1 px", L"1 px", L"1 px", L"1 px", L"1 px", L"1 px"}}},
    {L"2", {{L"2 px", L"2 px", L"2 px", L"2 px", L"2 px", L"2 px", L"2 px"}}},
    {L"3", {{L"3 px", L"3 px", L"3 px", L"3 px", L"3 px", L"3 px", L"3 px"}}},
    {L"5", {{L"5 px", L"5 px", L"5 px", L"5 px", L"5 px", L"5 px", L"5 px"}}},
    {L"8", {{L"8 px", L"8 px", L"8 px", L"8 px", L"8 px", L"8 px", L"8 px"}}},
    {L"12", {{L"12 px", L"12 px", L"12 px", L"12 px", L"12 px", L"12 px", L"12 px"}}},
};
const TrayOption kSpeedOptions[] = {
    {L"40000", {{L"Slow", L"Lenta", L"Lenta", L"Lente", L"Langsam", L"Lenta", L"Lenta"}}},
    {L"20000", {{L"Normal", L"Normal", L"Normal", L"Normale", L"Normal", L"Normale", L"Normal"}}},
    {L"10000", {{L"Fast", L"Rápida", L"Rápida", L"Rapide", L"Schnell", L"Veloce", L"Rápida"}}},
    {L"5000",
     {{L"Very fast", L"Muito rápida", L"Muito rápida", L"Très rapide", L"Sehr schnell",
       L"Molto veloce", L"Muy rápida"}}},
};
const TrayText kTextSpeed = {{L"Animation Speed", L"Velocidade da animação",
                              L"Velocidade da animação", L"Vitesse de l'animation",
                              L"Animationsgeschwindigkeit", L"Velocità dell'animazione",
                              L"Velocidad de la animación"}};
const TrayText kTextWidth = {{L"Border Width", L"Largura do contorno", L"Largura da borda",
                              L"Largeur du contour", L"Rahmenbreite", L"Spessore del bordo",
                              L"Ancho del borde"}};
const TrayText kTextLine = {{L"Line Style", L"Estilo da linha", L"Estilo da linha",
                             L"Style de ligne", L"Linienstil", L"Stile della linea",
                             L"Estilo de línea"}};
const TrayText kTextGlowPulse = {{L"Pulsing Glow", L"Brilho pulsante", L"Brilho pulsante",
                                  L"Lueur pulsante", L"Pulsierender Leuchteffekt",
                                  L"Bagliore pulsante", L"Resplandor pulsante"}};
const TrayText kTextOnlyActive = {{L"Only on the active window", L"Só na janela ativa",
                                   L"Somente na janela ativa", L"Uniquement sur la fenêtre active",
                                   L"Nur am aktiven Fenster", L"Solo sulla finestra attiva",
                                   L"Solo en la ventana activa"}};
// Followed by the name of the program.
const TrayText kTextExclude = {{L"No border on ", L"Sem contorno em ", L"Sem borda em ",
                                L"Pas de bordure sur ", L"Kein Rahmen bei ", L"Nessun bordo su ",
                                L"Sin borde en "}};
const TrayText kTextOpenWindhawk = {{L"Open Windhawk", L"Abrir o Windhawk", L"Abrir o Windhawk",
                                     L"Ouvrir Windhawk", L"Windhawk öffnen", L"Apri Windhawk",
                                     L"Abrir Windhawk"}};
const TrayText kTextReset = {
    {L"Go back to the Windhawk settings", L"Voltar às definições do Windhawk",
     L"Voltar às configurações do Windhawk", L"Revenir aux paramètres de Windhawk",
     L"Zurück zu den Windhawk-Einstellungen", L"Torna alle impostazioni di Windhawk",
     L"Volver a la configuración de Windhawk"}};
const TrayText kTextTipOn = {
    {L"Animated Gradient Window Borders\nBorders on. Click to turn them off.",
     L"Animated Gradient Window Borders\nContornos ligados. Clica para desligar.",
     L"Animated Gradient Window Borders\nBordas ativadas. Clique para desativar.",
     L"Animated Gradient Window Borders\nBordures activées. Cliquez pour désactiver.",
     L"Animated Gradient Window Borders\nRahmen an. Zum Ausschalten klicken.",
     L"Animated Gradient Window Borders\nBordi attivi. Fai clic per disattivarli.",
     L"Animated Gradient Window Borders\nBordes activados. Haz clic para desactivarlos."}};
const TrayText kTextTipOff = {
    {L"Animated Gradient Window Borders\nBorders off. Click to turn them on.",
     L"Animated Gradient Window Borders\nContornos desligados. Clica para ligar.",
     L"Animated Gradient Window Borders\nBordas desativadas. Clique para ativar.",
     L"Animated Gradient Window Borders\nBordures désactivées. Cliquez pour activer.",
     L"Animated Gradient Window Borders\nRahmen aus. Zum Einschalten klicken.",
     L"Animated Gradient Window Borders\nBordi disattivati. Fai clic per attivarli.",
     L"Animated Gradient Window Borders\nBordes desactivados. Haz clic para activarlos."}};

// The settings that can be changed in the menu.
struct TraySetting {
    const wchar_t* name;
    bool number;
};
const TraySetting kTraySettings[] = {
    {L"fullscreen.gameMode", true},      {L"fullscreen.showOnMaximized", true},
    {L"colors.inactiveOpacity", true},   {L"colors.gradientStyle", false},
    {L"animation.animationType", false}, {L"animation.animationDurationMs", true},
    {L"border.borderWidth", true},       {L"border.lineStyle", false},
    {L"border.glowPulse", true},         {L"festive.festiveTheme", false},
    {L"festive.festiveColors", true},
};
// Programs without a border that were picked in the menu, separated by ";".
const wchar_t* const kTrayExcludedValue = L"tray.excluded";

HANDLE g_trayThread = nullptr;
std::atomic<HWND> g_trayWnd{nullptr};
const wchar_t* const g_trayClassName = L"WindhawkAnimatedGradientBordersTray";

bool IsNumberSetting(PCWSTR name) {
    return std::any_of(std::begin(kTraySettings), std::end(kTraySettings),
                       [name](const TraySetting& setting) {
                           return setting.number && wcscmp(setting.name, name) == 0;
                       });
}

std::wstring ReadWindhawkSetting(PCWSTR name) {
    return IsNumberSetting(name) ? std::to_wstring(Wh_GetIntSetting(name)) : GetStringSetting(name);
}

std::wstring ReadStoredValue(const std::wstring& name) {
    wchar_t buffer[1024] = {};
    Wh_GetStringValue(name.c_str(), buffer, ARRAYSIZE(buffer));
    return buffer;
}

// The value picked in the tray menu, or an empty string if there is none.
std::wstring ReadTrayChoice(PCWSTR name) {
    const std::wstring key = std::wstring(L"tray.") + name;
    const std::wstring choice = ReadStoredValue(key);
    if (choice.empty()) return choice;
    if (ReadStoredValue(key + L".base") != ReadWindhawkSetting(name)) {
        Wh_DeleteValue(key.c_str());
        return std::wstring();
    }
    return choice;
}

void SaveTrayChoice(PCWSTR name, const std::wstring& value) {
    const std::wstring key = std::wstring(L"tray.") + name;
    const std::wstring base = ReadWindhawkSetting(name);
    if (value == base) {
        Wh_DeleteValue(key.c_str());
        return;
    }
    Wh_SetStringValue((key + L".base").c_str(), base.c_str());
    Wh_SetStringValue(key.c_str(), value.c_str());
}

// The menu only has a say while its icon is shown, so that turning the icon off
// can never leave the borders switched off with no way to bring them back.
bool IsTrayIconEnabled() { return Wh_GetIntSetting(L"behavior.trayIcon") != 0; }

bool AreBordersOn() { return !IsTrayIconEnabled() || Wh_GetIntValue(L"trayBordersOn", 1) != 0; }

// A setting as it is in Windhawk, unless something else was picked in the menu.
std::wstring GetEffectiveSetting(PCWSTR name) {
    if (IsTrayIconEnabled()) {
        std::wstring choice = ReadTrayChoice(name);
        if (!choice.empty()) return choice;
    }
    return ReadWindhawkSetting(name);
}

bool IsEffectiveSettingOn(PCWSTR name) { return _wtoi(GetEffectiveSetting(name).c_str()) != 0; }

int GetEffectiveNumber(PCWSTR name) { return _wtoi(GetEffectiveSetting(name).c_str()); }

// The programs that lost their border through the menu.
std::vector<std::wstring> GetTrayExcludedPrograms() {
    std::vector<std::wstring> programs;
    if (!IsTrayIconEnabled()) return programs;
    const std::wstring stored = ReadStoredValue(kTrayExcludedValue);
    size_t start = 0;
    while (start < stored.size()) {
        const size_t end = std::min(stored.find(L';', start), stored.size());
        if (end > start) programs.push_back(stored.substr(start, end - start));
        start = end + 1;
    }
    return programs;
}

void ToggleTrayExclusion(const std::wstring& program) {
    std::vector<std::wstring> programs = GetTrayExcludedPrograms();
    if (std::erase(programs, program) == 0) programs.push_back(program);
    std::wstring stored;
    for (const auto& name : programs) stored += name + L";";
    if (stored.size() >= 1024) return;  // more than ReadStoredValue can read
    if (stored.empty()) {
        Wh_DeleteValue(kTrayExcludedValue);
    } else {
        Wh_SetStringValue(kTrayExcludedValue, stored.c_str());
    }
}

// The program the user was in before opening the menu. Store apps share one
// host process for their frames, so they cannot be excluded one by one.
std::wstring GetTrayTargetProgram() {
    HWND wnd = g_lastUserWnd.load();
    DWORD pid = 0;
    if (!wnd || !GetWindowThreadProcessId(wnd, &pid)) return std::wstring();
    std::wstring program = GetProcessExeName(pid);
    return program == L"applicationframehost.exe" ? std::wstring() : program;
}

int GetTrayLanguage() {
    const LANGID language = GetUserDefaultUILanguage();
    switch (PRIMARYLANGID(language)) {
        case LANG_PORTUGUESE:
            return SUBLANGID(language) == SUBLANG_PORTUGUESE_BRAZILIAN ? 2 : 1;
        case LANG_FRENCH:
            return 3;
        case LANG_GERMAN:
            return 4;
        case LANG_ITALIAN:
            return 5;
        case LANG_SPANISH:
            return 6;
    }
    return 0;
}

// Draws the icon: a small rounded frame, in rainbow colors or gray when off.
HICON CreateTrayIcon(int size, bool on) {
    BITMAPINFO info = {};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), size, -size, 1, 32};
    uint32_t* pixels = nullptr;
    HBITMAP color = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS,
                                     reinterpret_cast<void**>(&pixels), nullptr, 0);
    if (!color) return nullptr;

    // Whether a point (from the center, in icon halves) is in a rounded square.
    auto inside = [](float x, float y, float half, float radius) {
        const float dx = std::max(fabsf(x) - (half - radius), 0.0f);
        const float dy = std::max(fabsf(y) - (half - radius), 0.0f);
        return dx * dx + dy * dy <= radius * radius;
    };
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            int hits = 0;
            for (int s = 0; s < 16; s++) {
                const int column = s % 4;
                const int row = s / 4;
                const float px = (x + (column + 0.5f) / 4.0f) * 2.0f / size - 1.0f;
                const float py = (y + (row + 0.5f) / 4.0f) * 2.0f / size - 1.0f;
                if (inside(px, py, 0.92f, 0.38f) && !inside(px, py, 0.62f, 0.16f)) hits++;
            }
            float red = 0.6f, green = 0.6f, blue = 0.6f;
            if (on) {
                const float hue =
                    atan2f(y + 0.5f - size / 2.0f, x + 0.5f - size / 2.0f) / 6.2831853f + 0.5f;
                auto channel = [hue](float shift) {
                    const float t = fmodf(hue + shift, 1.0f) * 6.0f;
                    return std::clamp(fabsf(t - 3.0f) - 1.0f, 0.0f, 1.0f);
                };
                red = channel(0.0f);
                green = channel(2.0f / 3.0f);
                blue = channel(1.0f / 3.0f);
            }
            pixels[y * size + x] =
                ((uint32_t)(hits * 255 / 16) << 24) | ((uint32_t)lroundf(red * 255) << 16) |
                ((uint32_t)lroundf(green * 255) << 8) | (uint32_t)lroundf(blue * 255);
        }
    }

    // The mask is ignored for icons with an alpha channel, but it is required.
    std::vector<BYTE> maskBits((size_t)((size + 15) / 16 * 2) * size, 0);
    HBITMAP mask = CreateBitmap(size, size, 1, 1, maskBits.data());
    ICONINFO iconInfo = {TRUE, 0, 0, mask, color};
    HICON icon = mask ? CreateIconIndirect(&iconInfo) : nullptr;
    if (mask) DeleteObject(mask);
    DeleteObject(color);
    return icon;
}

NOTIFYICONDATAW MakeTrayData(HWND hwnd) {
    NOTIFYICONDATAW data = {};
    data.cbSize = sizeof(data);
    data.hWnd = hwnd;
    data.uID = kTrayIconId;
    return data;
}

// Adds, updates or removes the icon to match the settings.
void RefreshTrayIcon(HWND hwnd) {
    static bool added = false;
    KillTimer(hwnd, kTrayRetryTimer);
    NOTIFYICONDATAW data = MakeTrayData(hwnd);
    if (!IsTrayIconEnabled()) {
        if (added) Shell_NotifyIconW(NIM_DELETE, &data);
        added = false;
        return;
    }

    const bool on = AreBordersOn();
    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    const UINT dpi = taskbar ? GetDpiForWindow(taskbar) : 96;
    HICON icon = CreateTrayIcon(MulDiv(16, dpi ? (int)dpi : 96, 96), on);
    data.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP | NIF_SHOWTIP;
    data.uCallbackMessage = kTrayCallbackMsg;
    data.hIcon = icon;
    const int language = GetTrayLanguage();
    lstrcpynW(data.szTip, (on ? kTextTipOn : kTextTipOff).text[language], ARRAYSIZE(data.szTip));

    // After a restart of Explorer the icon is gone, which makes NIM_MODIFY fail.
    added = added && Shell_NotifyIconW(NIM_MODIFY, &data);
    if (!added) {
        added = Shell_NotifyIconW(NIM_ADD, &data);
        if (added) {
            data.uVersion = NOTIFYICON_VERSION_4;
            Shell_NotifyIconW(NIM_SETVERSION, &data);
        } else {
            // The taskbar may not be ready yet, for example right after signing in.
            SetTimer(hwnd, kTrayRetryTimer, 5000, nullptr);
        }
    }
    if (icon) DestroyIcon(icon);
}

// Makes the worker thread read the settings again.
void ApplyTrayChange(HWND hwnd) {
    if (HWND overlayWnd = g_overlayWnd.load()) PostMessageW(overlayWnd, WM_APP + 2, 0, 0);
    RefreshTrayIcon(hwnd);
}

void ToggleBorders(HWND hwnd) {
    Wh_SetIntValue(L"trayBordersOn", AreBordersOn() ? 0 : 1);
    ApplyTrayChange(hwnd);
}

template <size_t N>
HMENU CreateOptionMenu(const TrayOption (&options)[N], UINT firstCommand,
                       const std::wstring& current, int language) {
    HMENU menu = CreatePopupMenu();
    for (size_t i = 0; menu && i < N; i++) {
        AppendMenuW(menu, MF_STRING, firstCommand + i, options[i].name.text[language]);
        if (current == options[i].value) {
            CheckMenuRadioItem(menu, firstCommand + i, firstCommand + i, firstCommand + i,
                               MF_BYCOMMAND);
        }
    }
    return menu;
}

HMENU CreateTrayMenu(const std::wstring& program) {
    HMENU menu = CreatePopupMenu();
    if (!menu) return nullptr;
    const int language = GetTrayLanguage();
    auto addCheck = [&](UINT command, const TrayText& text, bool checked) {
        AppendMenuW(menu, MF_STRING | (checked ? MF_CHECKED : 0), command, text.text[language]);
    };
    auto addSubmenu = [&](HMENU submenu, const TrayText& text) {
        if (submenu) {
            AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(submenu), text.text[language]);
        }
    };

    addCheck(kCmdToggle, kTextBorders, AreBordersOn());
    SetMenuDefaultItem(menu, kCmdToggle, FALSE);
    addCheck(kCmdOnlyActive, kTextOnlyActive, GetEffectiveNumber(L"colors.inactiveOpacity") <= 0);
    addCheck(kCmdMaximized, kTextMaximized, IsEffectiveSettingOn(L"fullscreen.showOnMaximized"));
    if (!program.empty()) {
        // A program on the list in Windhawk can only be taken off there.
        bool inWindhawk = false;
        for (int i = 0; i < 256 && !inWindhawk; i++) {
            const std::wstring name = ReadExcludedProcess(i);
            if (name.empty()) break;
            inWindhawk = name == program;
        }
        const auto programs = GetTrayExcludedPrograms();
        const bool excluded =
            inWindhawk || std::find(programs.begin(), programs.end(), program) != programs.end();
        std::wstring label = kTextExclude.text[language];
        for (wchar_t c : program) label.append(c == L'&' ? 2 : 1, c);
        AppendMenuW(menu, MF_STRING | (excluded ? MF_CHECKED : 0) | (inWindhawk ? MF_GRAYED : 0),
                    kCmdExclude, label.c_str());
    }
    addCheck(kCmdGameMode, kTextGameMode, IsEffectiveSettingOn(L"fullscreen.gameMode"));
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);

    // While a festive theme brings its own colors, none of the styles is in use.
    const std::wstring festive = GetEffectiveSetting(L"festive.festiveTheme");
    const bool festiveColors =
        IsEffectiveSettingOn(L"festive.festiveColors") && !ResolveFestiveTheme(festive).empty();
    addSubmenu(CreateOptionMenu(kColorOptions, kCmdColors,
                                festiveColors ? L"" : GetEffectiveSetting(L"colors.gradientStyle"),
                                language),
               kTextColors);
    addSubmenu(CreateOptionMenu(kAnimationOptions, kCmdAnimation,
                                GetEffectiveSetting(L"animation.animationType"), language),
               kTextAnimation);
    addSubmenu(CreateOptionMenu(kSpeedOptions, kCmdSpeed,
                                GetEffectiveSetting(L"animation.animationDurationMs"), language),
               kTextSpeed);
    addSubmenu(CreateOptionMenu(kWidthOptions, kCmdWidth,
                                GetEffectiveSetting(L"border.borderWidth"), language),
               kTextWidth);
    addSubmenu(CreateOptionMenu(kLineOptions, kCmdLineStyle,
                                GetEffectiveSetting(L"border.lineStyle"), language),
               kTextLine);
    addSubmenu(CreateOptionMenu(kFestiveOptions, kCmdFestive, festive, language), kTextFestive);
    addCheck(kCmdGlowPulse, kTextGlowPulse, IsEffectiveSettingOn(L"border.glowPulse"));
    if (Wh_GetIntSetting(L"border.glowBlur") <= 0) {
        EnableMenuItem(menu, kCmdGlowPulse, MF_BYCOMMAND | MF_GRAYED);  // there is no glow
    }

    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, kCmdOpenWindhawk, kTextOpenWindhawk.text[language]);
    const bool anyChoice = !GetTrayExcludedPrograms().empty() ||
                           std::any_of(std::begin(kTraySettings), std::end(kTraySettings),
                                       [](const TraySetting& setting) {
                                           return !ReadTrayChoice(setting.name).empty();
                                       });
    AppendMenuW(menu, MF_STRING | (anyChoice ? 0 : MF_GRAYED), kCmdReset,
                kTextReset.text[language]);
    return menu;
}

// Opens the Windhawk window the way its Start menu shortcut does. This process
// runs from the same folder.
void OpenWindhawk() {
    wchar_t path[MAX_PATH];
    const DWORD length = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (length == 0 || length >= ARRAYSIZE(path)) return;
    std::wstring app = path;
    app = app.substr(0, app.find_last_of(L'\\') + 1) + L"windhawk.exe";
    if ((INT_PTR)ShellExecuteW(nullptr, L"open", app.c_str(), nullptr, nullptr, SW_SHOWNORMAL) <=
        32) {
        Wh_Log(L"Failed to open Windhawk (error %lu)", GetLastError());
    }
}

void RunTrayCommand(HWND hwnd, UINT command, const std::wstring& program) {
    auto flip = [](PCWSTR name) { SaveTrayChoice(name, IsEffectiveSettingOn(name) ? L"0" : L"1"); };
    if (command == kCmdToggle) {
        ToggleBorders(hwnd);
        return;
    } else if (command == kCmdOpenWindhawk) {
        OpenWindhawk();
        return;
    } else if (command == kCmdOnlyActive) {
        if (GetEffectiveNumber(L"colors.inactiveOpacity") > 0) {
            SaveTrayChoice(L"colors.inactiveOpacity", L"0");
        } else {
            const int opacity = Wh_GetIntSetting(L"colors.inactiveOpacity");
            SaveTrayChoice(L"colors.inactiveOpacity", std::to_wstring(opacity > 0 ? opacity : 100));
        }
    } else if (command == kCmdExclude) {
        if (!program.empty()) ToggleTrayExclusion(program);
    } else if (command == kCmdGlowPulse) {
        flip(L"border.glowPulse");
    } else if (command >= kCmdSpeed && command < kCmdSpeed + ARRAYSIZE(kSpeedOptions)) {
        SaveTrayChoice(L"animation.animationDurationMs", kSpeedOptions[command - kCmdSpeed].value);
    } else if (command >= kCmdWidth && command < kCmdWidth + ARRAYSIZE(kWidthOptions)) {
        SaveTrayChoice(L"border.borderWidth", kWidthOptions[command - kCmdWidth].value);
    } else if (command >= kCmdLineStyle && command < kCmdLineStyle + ARRAYSIZE(kLineOptions)) {
        SaveTrayChoice(L"border.lineStyle", kLineOptions[command - kCmdLineStyle].value);
    } else if (command == kCmdGameMode) {
        flip(L"fullscreen.gameMode");
    } else if (command == kCmdMaximized) {
        flip(L"fullscreen.showOnMaximized");
    } else if (command == kCmdReset) {
        for (const auto& setting : kTraySettings) {
            Wh_DeleteValue((std::wstring(L"tray.") + setting.name).c_str());
        }
        Wh_DeleteValue(kTrayExcludedValue);
    } else if (command >= kCmdColors && command < kCmdColors + ARRAYSIZE(kColorOptions)) {
        SaveTrayChoice(L"colors.gradientStyle", kColorOptions[command - kCmdColors].value);
        // Otherwise the colors of a festive theme would hide the ones just picked.
        SaveTrayChoice(L"festive.festiveColors", L"0");
    } else if (command >= kCmdAnimation && command < kCmdAnimation + ARRAYSIZE(kAnimationOptions)) {
        SaveTrayChoice(L"animation.animationType",
                       kAnimationOptions[command - kCmdAnimation].value);
    } else if (command >= kCmdFestive && command < kCmdFestive + ARRAYSIZE(kFestiveOptions)) {
        SaveTrayChoice(L"festive.festiveTheme", kFestiveOptions[command - kCmdFestive].value);
        Wh_DeleteValue(L"tray.festive.festiveColors");
    } else {
        return;
    }
    ApplyTrayChange(hwnd);
}

// Whether the taskbar is light. It has its own mode in the Windows settings,
// which can differ from the one of the apps.
bool IsTaskbarLight() {
    DWORD light = 0, size = sizeof(light);
    return RegGetValueW(HKEY_CURRENT_USER,
                        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                        L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &light,
                        &size) == ERROR_SUCCESS &&
           light != 0;
}

// Gives the menu the light or dark look of the taskbar. Called each time it
// opens, so a theme change shows at once. The functions are undocumented;
// without them the menu is simply light.
void ApplyMenuTheme() {
    HMODULE uxtheme = GetModuleHandleW(L"uxtheme.dll");
    if (!uxtheme) uxtheme = LoadLibraryExW(L"uxtheme.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!uxtheme) return;
    using SetPreferredAppMode_t = int(WINAPI*)(int);
    using FlushMenuThemes_t = void(WINAPI*)();
    auto setPreferredAppMode =
        reinterpret_cast<SetPreferredAppMode_t>(GetProcAddress(uxtheme, MAKEINTRESOURCEA(135)));
    auto flushMenuThemes =
        reinterpret_cast<FlushMenuThemes_t>(GetProcAddress(uxtheme, MAKEINTRESOURCEA(136)));
    if (!setPreferredAppMode || !flushMenuThemes) return;
    // High contrast themes bring their own menu colors.
    HIGHCONTRASTW contrast = {sizeof(HIGHCONTRASTW)};
    const bool highContrast =
        SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(contrast), &contrast, 0) &&
        (contrast.dwFlags & HCF_HIGHCONTRASTON);
    constexpr int kDefault = 0, kForceDark = 2, kForceLight = 3;
    setPreferredAppMode(highContrast ? kDefault : IsTaskbarLight() ? kForceLight : kForceDark);
    flushMenuThemes();
}

void ShowTrayMenu(HWND hwnd, int x, int y) {
    const std::wstring program = GetTrayTargetProgram();
    HMENU menu = CreateTrayMenu(program);
    if (!menu) return;
    ApplyMenuTheme();
    // Without this the menu would stay open after a click elsewhere.
    SetForegroundWindow(hwnd);
    const UINT command = TrackPopupMenuEx(
        menu,
        TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON |
            (GetSystemMetrics(SM_MENUDROPALIGNMENT) ? TPM_RIGHTALIGN : TPM_LEFTALIGN),
        x, y, hwnd, nullptr);
    DestroyMenu(menu);
    if (!g_running || !IsWindow(hwnd)) return;
    PostMessageW(hwnd, WM_NULL, 0, 0);
    // Give the focus back to the window the user was in, unless the menu was closed
    // by a click on another one.
    HWND userWnd = g_lastUserWnd.load();
    if (GetForegroundWindow() == hwnd && IsWindowVisible(userWnd) && !IsIconic(userWnd)) {
        SetForegroundWindow(userWnd);
    }
    if (command) RunTrayCommand(hwnd, command, program);
}

LRESULT CALLBACK TrayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    static const UINT taskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    if (msg == taskbarCreated && taskbarCreated) {
        RefreshTrayIcon(hwnd);
        return 0;
    }
    switch (msg) {
        case WM_CREATE:
            ChangeWindowMessageFilterEx(hwnd, taskbarCreated, MSGFLT_ALLOW, nullptr);
            return 0;
        case kTrayCallbackMsg:
            switch (LOWORD(lParam)) {
                case NIN_SELECT:
                case NIN_KEYSELECT:
                    ToggleBorders(hwnd);
                    break;
                case WM_CONTEXTMENU:
                    ShowTrayMenu(hwnd, (short)LOWORD(wParam), (short)HIWORD(wParam));
                    break;
            }
            return 0;
        case kTrayRefreshMsg:
        case WM_DISPLAYCHANGE:
        case WM_TIMER:
            RefreshTrayIcon(hwnd);
            return 0;
        case kTrayStopMsg:
            EndMenu();
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY: {
            NOTIFYICONDATAW data = MakeTrayData(hwnd);
            Shell_NotifyIconW(NIM_DELETE, &data);
            PostQuitMessage(0);
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

DWORD WINAPI TrayThreadProc(LPVOID) {
    // Sharp menus at any scale, and menu positions in real pixels.
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    HINSTANCE instance = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&TrayWndProc), &instance);
    WNDCLASSEXW wc = {sizeof(WNDCLASSEXW)};
    wc.lpfnWndProc = TrayWndProc;
    wc.hInstance = instance;
    wc.lpszClassName = g_trayClassName;
    if (RegisterClassExW(&wc)) {
        // A regular hidden window: message-only windows get no TaskbarCreated.
        HWND hwnd = CreateWindowExW(WS_EX_TOOLWINDOW, g_trayClassName, L"", WS_POPUP, 0, 0, 0, 0,
                                    nullptr, nullptr, instance, nullptr);
        g_trayWnd = hwnd;
        if (hwnd) {
            if (g_running) {
                RefreshTrayIcon(hwnd);
            } else {
                DestroyWindow(hwnd);
            }
            MSG msg;
            while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
            g_trayWnd = nullptr;
        } else {
            Wh_Log(L"Failed to create the tray window (error %lu)", GetLastError());
        }
        UnregisterClassW(g_trayClassName, instance);
    }
    return 0;
}

// Called with g_running already false, which a tray thread that is still
// starting notices by itself.
void StopTrayThread() {
    if (!g_trayThread) return;
    if (HWND trayWnd = g_trayWnd.load()) PostMessageW(trayWnd, kTrayStopMsg, 0, 0);
    if (WaitForSingleObject(g_trayThread, 5000) != WAIT_OBJECT_0) {
        Wh_Log(L"Tray thread did not exit in time");
        ExitProcess(1);
    }
    CloseHandle(g_trayThread);
    g_trayThread = nullptr;
}

void LoadSettings() {
    g_settingsGeneration++;
    g_settings.bordersOn = AreBordersOn();
    g_settings.borderWidth = GetEffectiveNumber(L"border.borderWidth");
    g_settings.borderOffset = Wh_GetIntSetting(L"border.borderOffset");
    g_settings.borderRadius = std::clamp((int)Wh_GetIntSetting(L"border.borderRadius"), 0, 45);
    g_settings.strokeAlignment = GetStringSetting(L"border.strokeAlignment");
    g_settings.lineStyle = GetEffectiveSetting(L"border.lineStyle");
    g_settings.animationType = GetEffectiveSetting(L"animation.animationType");
    g_settings.dashAnimation = GetStringSetting(L"animation.dashAnimation");
    g_settings.animationDurationMs = GetEffectiveNumber(L"animation.animationDurationMs");
    g_settings.fps = Wh_GetIntSetting(L"animation.fps");
    g_settings.glowBlur = (float)Wh_GetIntSetting(L"border.glowBlur");
    g_settings.gradientStyle = GetEffectiveSetting(L"colors.gradientStyle");
    g_settings.baseGradientStyle = g_settings.gradientStyle;
    g_settings.activeSolidColor =
        ParseHexColor(GetStringSetting(L"colors.activeSolidColor").c_str(), 0xff0000);
    g_settings.activeColor1 =
        ParseHexColor(GetStringSetting(L"colors.activeColor1").c_str(), 0xff0000);
    g_settings.activeColor2 =
        ParseHexColor(GetStringSetting(L"colors.activeColor2").c_str(), 0x00ff00);
    g_settings.activeColor3 =
        ParseHexColor(GetStringSetting(L"colors.activeColor3").c_str(), 0x0000ff);
    g_settings.inactiveStyle = GetStringSetting(L"colors.inactiveStyle");
    g_settings.inactiveBorderColor =
        ParseHexColor(GetStringSetting(L"colors.inactiveBorderColor").c_str(), 0x6e6e6e);
    g_settings.inactiveColor1 =
        ParseHexColor(GetStringSetting(L"colors.inactiveColor1").c_str(), 0xdedede);
    g_settings.inactiveColor2 =
        ParseHexColor(GetStringSetting(L"colors.inactiveColor2").c_str(), 0x7f7f7f);
    g_settings.inactiveColor3 =
        ParseHexColor(GetStringSetting(L"colors.inactiveColor3").c_str(), 0x222222);
    g_settings.glowPulse = IsEffectiveSettingOn(L"border.glowPulse");
    g_settings.glowPulseSpeedMs = Wh_GetIntSetting(L"border.glowPulseSpeedMs");
    g_settings.activeOpacity = Wh_GetIntSetting(L"colors.activeOpacity");
    g_settings.inactiveOpacity = GetEffectiveNumber(L"colors.inactiveOpacity");
    g_settings.animationReverse = Wh_GetIntSetting(L"animation.animationReverse") != 0;
    g_settings.animationReverseInactive =
        Wh_GetIntSetting(L"animation.animationReverseInactive") != 0;
    g_settings.animateActive = Wh_GetIntSetting(L"animation.animateActive") != 0;
    g_settings.animateInactive = Wh_GetIntSetting(L"animation.animateInactive") != 0;
    g_settings.keepInsideScreen = Wh_GetIntSetting(L"border.keepInsideScreen") != 0;
    {
        std::wstring corners = GetStringSetting(L"border.windowCorners");
        g_settings.windowCorners = corners == L"round"    ? 1
                                   : corners == L"small"  ? 2
                                   : corners == L"square" ? 3
                                                          : 0;
    }
    g_settings.fadeIn = Wh_GetIntSetting(L"animation.fadeIn") != 0;
    g_settings.respectReduceMotion = Wh_GetIntSetting(L"animation.respectReduceMotion") != 0;
    g_settings.skipFullscreen = Wh_GetIntSetting(L"fullscreen.skipFullscreen") != 0;
    g_settings.gameMode = IsEffectiveSettingOn(L"fullscreen.gameMode");
    g_settings.showOnMaximized = IsEffectiveSettingOn(L"fullscreen.showOnMaximized");
    g_settings.keepFocusOnShell = Wh_GetIntSetting(L"behavior.keepFocusOnShell") != 0;
    g_settings.taskbarYield = Wh_GetIntSetting(L"behavior.taskbarYield") != 0;
    g_settings.showOnSystemTools = Wh_GetIntSetting(L"behavior.showOnSystemTools") != 0;
    g_settings.roundScreenCorners = Wh_GetIntSetting(L"fullscreen.roundScreenCorners") != 0;
    g_settings.festiveSetting = GetEffectiveSetting(L"festive.festiveTheme");
    g_settings.festiveColors = IsEffectiveSettingOn(L"festive.festiveColors");
    g_settings.festiveDensity = std::clamp((int)Wh_GetIntSetting(L"festive.festiveDensity"), 2, 60);
    ApplyFestiveTheme();
    g_settings.excludedProcesses.clear();
    for (int i = 0; i < 256; i++) {
        const std::wstring name = ReadExcludedProcess(i);
        if (name.empty()) break;
        g_settings.excludedProcesses.push_back(name);
    }
    for (auto& name : GetTrayExcludedPrograms()) g_settings.excludedProcesses.push_back(name);
}

BOOL WhTool_ModInit() {
    LoadSettings();
    g_syncMessageQueued = false;
    g_lastLocationSync = 0;
    g_locationSyncPending = false;
    g_lastTick = 0;
    g_frameTick = 0;
    g_lastForegroundCheck = 0;
    g_lastActiveWnd = nullptr;
    g_deviceLost = false;
    g_pauseReason = PauseReason::None;
    g_lastRecoveryAttempt = 0;
    g_taskbarAutoHideCheckedAt = 0;
    g_taskbarZonesFrame = ~0ULL;

    g_running = true;
    g_workerThread = CreateThread(nullptr, 0, OverlayThreadProc, nullptr, 0, &g_workerThreadId);
    if (!g_workerThread) {
        Wh_Log(L"Failed to create overlay worker thread (error %lu)", GetLastError());
        g_running = false;
        return FALSE;
    }
    // The borders work without the tray icon too.
    g_trayThread = CreateThread(nullptr, 0, TrayThreadProc, nullptr, 0, nullptr);
    if (!g_trayThread) Wh_Log(L"Failed to create the tray thread (error %lu)", GetLastError());
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    if (HWND trayWnd = g_trayWnd.load()) PostMessageW(trayWnd, kTrayRefreshMsg, 0, 0);
    HWND overlayWnd = g_overlayWnd.load();
    if (overlayWnd) {
        PostMessageW(overlayWnd, WM_APP + 2, 0, 0);
    }
}

void WhTool_ModUninit() {
    g_running = false;
    StopTrayThread();
    if (!g_workerThread) return;

    // The worker checks g_running before it enters its message loop, so it
    // cannot miss this request. If the thread's queue doesn't exist yet the
    // message window isn't created either and the worker exits on its own.
    HWND overlayWnd = g_overlayWnd.load();
    if (!PostThreadMessageW(g_workerThreadId, WM_QUIT, 0, 0) && overlayWnd) {
        PostMessageW(overlayWnd, WM_CLOSE, 0, 0);
    }

    // This is a dedicated process: if the worker is stuck (for example waiting
    // on an unresponsive taskbar), ending the process is the safe fallback.
    if (WaitForSingleObject(g_workerThread, 5000) != WAIT_OBJECT_0) {
        Wh_Log(L"Overlay worker did not exit in time");
        ExitProcess(1);
    }
    CloseHandle(g_workerThread);
    g_workerThread = nullptr;
    g_workerThreadId = 0;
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
