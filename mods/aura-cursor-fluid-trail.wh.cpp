// ==WindhawkMod==
// @id              aura-cursor-fluid-trail
// @name            Aura Cursor - Trails & Click FX
// @name:pt-PT      Aura Cursor - Rastos e Efeitos de Clique
// @name:pt-BR      Aura Cursor - Rastros e Efeitos de Clique
// @name:fr-FR      Aura Cursor - Traînées et effets de clic
// @name:de-DE      Aura Cursor - Cursor-Spuren und Klickeffekte
// @name:it-IT      Aura Cursor - Scie del cursore ed effetti di clic
// @name:es-ES      Aura Cursor - Rastros y efectos de clic
// @description     Neon cursor trails, click effects and an animated pointer in matching colors, with a full tray menu and optional extras.
// @description:pt-PT Rastos neon, efeitos de clique e um ponteiro animado com as mesmas cores, com menu na bandeja e extras opcionais.
// @description:pt-BR Rastros neon, efeitos de clique e um ponteiro animado com as mesmas cores, com menu na bandeja e extras opcionais.
// @description:fr-FR Traînées néon, effets de clic et pointeur animé aux mêmes couleurs, avec un menu de notification et des extras facultatifs.
// @description:de-DE Neonspuren, Klickeffekte und ein animierter Zeiger in denselben Farben, mit Tray-Menü und optionalen Extras.
// @description:it-IT Scie neon, effetti di clic e un puntatore animato con gli stessi colori, con menu nella barra ed extra opzionali.
// @description:es-ES Rastros neón, efectos de clic y un puntero animado con los mismos colores, con menú en la bandeja y extras opcionales.
// @version         2.18
// @license         MIT
// @author          amix4all
// @github          https://github.com/amix4all
// @homepage        https://www.instagram.com/bitsyflicks/
// @include          windhawk.exe
// @include          explorer.exe
// @compilerOptions  -DWIN32_LEAN_AND_MEAN -lgdi32 -lshell32 -lole32 -loleaut32 -ldwmapi -liphlpapi
// ==/WindhawkMod==

// ==WindhawkModSettings==
/*
- colors:
  - ColorPreset: custom
    $name: Color Preset
    $name:pt-PT: Paleta de cores
    $name:pt-BR: Paleta de cores
    $name:fr-FR: Palette de couleurs
    $name:de-DE: Farbvorlage
    $name:it-IT: Tavolozza colori
    $name:es-ES: Paleta de colores
    $description: Pick a ready-made neon palette, or choose Custom to use your own three colors below. Presets override the three color pickers without erasing the colors you saved.
    $description:pt-PT: Escolhe uma paleta neon pronta, ou Personalizada para usares as tuas três cores abaixo. As paletas substituem os três seletores sem apagar as cores que guardaste.
    $description:pt-BR: Escolha uma paleta neon pronta, ou Personalizada para usar suas três cores abaixo. As paletas substituem os três seletores sem apagar as cores que você salvou.
    $description:fr-FR: Choisissez une palette néon prête à l'emploi, ou Personnalisée pour utiliser vos trois couleurs ci-dessous. Les palettes remplacent les trois sélecteurs sans effacer vos couleurs enregistrées.
    $description:de-DE: Wähle eine fertige Neon-Palette oder Benutzerdefiniert, um die drei Farben unten zu verwenden. Vorlagen ersetzen die drei Farbwähler, ohne deine gespeicherten Farben zu löschen.
    $description:it-IT: Scegli una tavolozza neon pronta, oppure Personalizzata per usare i tre colori qui sotto. Le tavolozze sostituiscono i tre selettori senza cancellare i colori salvati.
    $description:es-ES: Elige una paleta neón lista para usar, o Personalizada para usar tus tres colores de abajo. Las paletas sustituyen los tres selectores sin borrar los colores guardados.
    $options:
    - custom: Custom (colors below)
    - darkwave: Darkwave Neon
    - synthwave: Synthwave Sunset
    - cyberpunk: Cyberpunk
    - vaporwave: Vaporwave
    - aurora: Aurora
    - fire: Neon Fire
    - ice: Ghost Ice
    $options:pt-PT:
    - custom: Personalizada (cores abaixo)
    - darkwave: Neon Darkwave
    - synthwave: Synthwave pôr do sol
    - cyberpunk: Cyberpunk
    - vaporwave: Vaporwave
    - aurora: Aurora
    - fire: Fogo neon
    - ice: Gelo fantasma
    $options:pt-BR:
    - custom: Personalizada (cores abaixo)
    - darkwave: Neon Darkwave
    - synthwave: Synthwave pôr do sol
    - cyberpunk: Cyberpunk
    - vaporwave: Vaporwave
    - aurora: Aurora
    - fire: Fogo neon
    - ice: Gelo fantasma
    $options:fr-FR:
    - custom: Personnalisée (couleurs ci-dessous)
    - darkwave: Néon Darkwave
    - synthwave: Synthwave coucher de soleil
    - cyberpunk: Cyberpunk
    - vaporwave: Vaporwave
    - aurora: Aurore
    - fire: Feu néon
    - ice: Glace fantôme
    $options:de-DE:
    - custom: Benutzerdefiniert (Farben unten)
    - darkwave: Darkwave-Neon
    - synthwave: Synthwave-Sonnenuntergang
    - cyberpunk: Cyberpunk
    - vaporwave: Vaporwave
    - aurora: Aurora
    - fire: Neon-Feuer
    - ice: Geister-Eis
    $options:it-IT:
    - custom: Personalizzata (colori sotto)
    - darkwave: Neon Darkwave
    - synthwave: Synthwave tramonto
    - cyberpunk: Cyberpunk
    - vaporwave: Vaporwave
    - aurora: Aurora
    - fire: Fuoco neon
    - ice: Ghiaccio spettrale
    $options:es-ES:
    - custom: Personalizada (colores abajo)
    - darkwave: Neón Darkwave
    - synthwave: Synthwave atardecer
    - cyberpunk: Cyberpunk
    - vaporwave: Vaporwave
    - aurora: Aurora
    - fire: Fuego neón
    - ice: Hielo fantasma
  - PrimaryColor: "#FF2BD6"
    $name: Primary Color
    $name:pt-PT: Cor principal
    $name:pt-BR: Cor principal
    $name:fr-FR: Couleur principale
    $name:de-DE: Primärfarbe
    $name:it-IT: Colore primario
    $name:es-ES: Color principal
    $description: Sets the brightest color in the trail.
    $description:pt-PT: Define a cor mais luminosa do rasto.
    $description:pt-BR: Define a cor mais luminosa do rastro.
    $description:fr-FR: Définit la couleur la plus lumineuse de la traînée.
    $description:de-DE: Legt die hellste Farbe der Cursor-Spur fest.
    $description:it-IT: Imposta il colore più luminoso della scia.
    $description:es-ES: Define el color más brillante del rastro.
    #! $format: colorRgb
  - SecondaryColor: "#7B2FFF"
    $name: Secondary Color
    $name:pt-PT: Cor secundária
    $name:pt-BR: Cor secundária
    $name:fr-FR: Couleur secondaire
    $name:de-DE: Sekundärfarbe
    $name:it-IT: Colore secondario
    $name:es-ES: Color secundario
    $description: Sets the secondary color used in curves and outer glow.
    $description:pt-PT: Define a cor secundária usada nas curvas e no brilho exterior.
    $description:pt-BR: Define a cor secundária usada nas curvas e no brilho exterior.
    $description:fr-FR: Définit la couleur secondaire utilisée dans les courbes et la lueur extérieure.
    $description:de-DE: Legt die Sekundärfarbe für Kurven und äußeren Leuchteffekt fest.
    $description:it-IT: Imposta il colore secondario usato nelle curve e nel bagliore esterno.
    $description:es-ES: Define el color secundario usado en las curvas y el resplandor exterior.
    #! $format: colorRgb
  - TertiaryColor: "#00E5FF"
    $name: Tertiary Color
    $name:pt-PT: Cor terciária
    $name:pt-BR: Cor terciária
    $name:fr-FR: Couleur tertiaire
    $name:de-DE: Tertiärfarbe
    $name:it-IT: Colore terziario
    $name:es-ES: Color terciario
    $description: Sets the third color blended into the trail and its swirls.
    $description:pt-PT: Define a terceira cor misturada no rasto e nos redemoinhos.
    $description:pt-BR: Define a terceira cor misturada no rastro e nos redemoinhos.
    $description:fr-FR: Définit la troisième couleur mêlée à la traînée et à ses volutes.
    $description:de-DE: Legt die dritte Farbe fest, die in die Spur und ihre Wirbel eingemischt wird.
    $description:it-IT: Imposta il terzo colore miscelato nella scia e nei suoi vortici.
    $description:es-ES: Define el tercer color que se mezcla en el rastro y sus remolinos.
    #! $format: colorRgb
  - ColorSpeed: 100
    $name: Gradient Rotation Speed
    $name:pt-PT: Velocidade de rotação das cores
    $name:pt-BR: Velocidade de rotação das cores
    $name:fr-FR: Vitesse de rotation des couleurs
    $name:de-DE: Rotationsgeschwindigkeit der Farben
    $name:it-IT: Velocità di rotazione dei colori
    $name:es-ES: Velocidad de rotación de los colores
    $description: How fast the colors rotate around the pointer (0 = frozen, 100 = default, 300 = fast).
    $description:pt-PT: Velocidade a que as cores rodam à volta do ponteiro (0 = parado, 100 = normal, 300 = rápido).
    $description:pt-BR: Velocidade a que as cores rodam à volta do ponteiro (0 = parado, 100 = normal, 300 = rápido).
    $description:fr-FR: Vitesse de rotation des couleurs autour du pointeur (0 = figé, 100 = normal, 300 = rapide).
    $description:de-DE: Wie schnell die Farben um den Zeiger rotieren (0 = still, 100 = normal, 300 = schnell).
    $description:it-IT: Velocità con cui i colori ruotano attorno al puntatore (0 = fermo, 100 = normale, 300 = veloce).
    $description:es-ES: Velocidad a la que giran los colores alrededor del puntero (0 = parado, 100 = normal, 300 = rápido).
  $name: Colors
  $name:pt-PT: Cores
  $name:pt-BR: Cores
  $name:fr-FR: Couleurs
  $name:de-DE: Farben
  $name:it-IT: Colori
  $name:es-ES: Colores
- trail:
  - TrailStyle: neon
    $name: Trail Style
    $name:pt-PT: Estilo do rasto
    $name:pt-BR: Estilo do rastro
    $name:fr-FR: Style de traînée
    $name:de-DE: Spurstil
    $name:it-IT: Stile della scia
    $name:es-ES: Estilo del rastro
    $description: Chooses the shape drawn behind the cursor.
    $description:pt-PT: Escolhe a forma desenhada atrás do cursor.
    $description:pt-BR: Escolha a forma desenhada atrás do cursor.
    $description:fr-FR: Choisit la forme dessinée derrière le curseur.
    $description:de-DE: Wählt die Form aus, die hinter dem Cursor gezeichnet wird.
    $description:it-IT: Sceglie la forma disegnata dietro al cursore.
    $description:es-ES: Elige la forma que se dibuja detrás del cursor.
    $options:
    - neon: Neon Fluid
    - snow: Snowflakes
    - fireworks: Ember Sparks
    - butterflies: Butterfly Flutter
    - stars: Twinkling Stars
    - bubbles: Bubbles
    - leaves: Drifting Leaves
    - hearts: Floating Hearts
    $options:pt-PT:
    - neon: Neon fluido
    - snow: Flocos de neve
    - fireworks: Rasto de brasas
    - butterflies: Borboletas esvoaçantes
    - stars: Estrelas cintilantes
    - bubbles: Bolhas
    - leaves: Folhas à deriva
    - hearts: Corações flutuantes
    $options:pt-BR:
    - neon: Neon fluido
    - snow: Flocos de neve
    - fireworks: Rastro de brasas
    - butterflies: Borboletas esvoaçantes
    - stars: Estrelas cintilantes
    - bubbles: Bolhas
    - leaves: Folhas à deriva
    - hearts: Corações flutuantes
    $options:fr-FR:
    - neon: Néon fluide
    - snow: Flocons de neige
    - fireworks: Étincelles
    - butterflies: Papillons virevoltants
    - stars: Étoiles scintillantes
    - bubbles: Bulles
    - leaves: Feuilles flottantes
    - hearts: Cœurs flottants
    $options:de-DE:
    - neon: Fließendes Neon
    - snow: Schneeflocken
    - fireworks: Glutfunken
    - butterflies: Flatternde Schmetterlinge
    - stars: Funkelnde Sterne
    - bubbles: Blasen
    - leaves: Treibende Blätter
    - hearts: Schwebende Herzen
    $options:it-IT:
    - neon: Neon fluido
    - snow: Fiocchi di neve
    - fireworks: Scintille
    - butterflies: Farfalle svolazzanti
    - stars: Stelle scintillanti
    - bubbles: Bolle
    - leaves: Foglie fluttuanti
    - hearts: Cuori fluttuanti
    $options:es-ES:
    - neon: Neón fluido
    - snow: Copos de nieve
    - fireworks: Chispas
    - butterflies: Mariposas revoloteando
    - stars: Estrellas centelleantes
    - bubbles: Burbujas
    - leaves: Hojas a la deriva
    - hearts: Corazones flotantes
  - TrailOrigin: bottom
    $name: Trail Start Point
    $name:pt-PT: Início do rasto
    $name:pt-BR: Início do rastro
    $name:fr-FR: Départ de la traînée
    $name:de-DE: Beginn der Spur
    $name:it-IT: Inizio della scia
    $name:es-ES: Inicio del rastro
    $description: Where the trail leaves the pointer. Away from the tip, it does not cover the text you are pointing at. Also in the tray menu.
    $description:pt-PT: De onde sai o rasto. Longe da ponta, não tapa o texto para onde estás a apontar. Também no menu da bandeja.
    $description:pt-BR: De onde sai o rastro. Longe da ponta, não cobre o texto para onde você aponta. Também no menu da bandeja.
    $description:fr-FR: Endroit d'où part la traînée. Loin de la pointe, elle ne couvre pas le texte visé. Aussi dans le menu de la zone de notification.
    $description:de-DE: Wo die Spur den Zeiger verlässt. Abseits der Spitze verdeckt sie den Text unter dem Zeiger nicht. Auch im Tray-Menü.
    $description:it-IT: Da dove parte la scia. Lontano dalla punta non copre il testo indicato. Anche nel menu della barra.
    $description:es-ES: De dónde sale el rastro. Lejos de la punta no tapa el texto al que apuntas. También en el menú de la bandeja.
    $options:
    - tip: At the tip
    - middle: Middle of the pointer
    - bottom: Bottom of the pointer
    $options:pt-PT:
    - tip: Na ponta
    - middle: No meio do ponteiro
    - bottom: Na parte de baixo do ponteiro
    $options:pt-BR:
    - tip: Na ponta
    - middle: No meio do ponteiro
    - bottom: Na parte de baixo do ponteiro
    $options:fr-FR:
    - tip: À la pointe
    - middle: Au milieu du pointeur
    - bottom: En bas du pointeur
    $options:de-DE:
    - tip: An der Spitze
    - middle: In der Mitte des Zeigers
    - bottom: Unten am Zeiger
    $options:it-IT:
    - tip: Sulla punta
    - middle: Al centro del puntatore
    - bottom: Nella parte bassa del puntatore
    $options:es-ES:
    - tip: En la punta
    - middle: En el centro del puntero
    - bottom: En la parte inferior del puntero
  - TrailDensity: 100
    $name: Trail Density
    $name:pt-PT: Densidade do rasto
    $name:pt-BR: Densidade do rastro
    $name:fr-FR: Densité de la traînée
    $name:de-DE: Spurdichte
    $name:it-IT: Densità della scia
    $name:es-ES: Densidad del rastro
    $description: Controls the spacing between trail elements; higher values make the trail denser.
    $description:pt-PT: Controla o espaçamento entre os elementos; valores mais altos tornam o rasto mais denso.
    $description:pt-BR: Controla o espaçamento entre os elementos; valores mais altos tornam o rastro mais denso.
    $description:fr-FR: Règle l'espacement entre les éléments ; une valeur plus élevée rend la traînée plus dense.
    $description:de-DE: Bestimmt den Abstand zwischen den Spurelementen; höhere Werte machen die Spur dichter.
    $description:it-IT: Regola la distanza tra gli elementi; valori più alti rendono la scia più densa.
    $description:es-ES: Controla el espacio entre los elementos; los valores más altos hacen que el rastro sea más denso.
    #! $min: 50
    #! $max: 200
    #! $format: slider
  - Size: 100
    $name: Trail Size
    $name:pt-PT: Tamanho do rasto
    $name:pt-BR: Tamanho do rastro
    $name:fr-FR: Taille de la traînée
    $name:de-DE: Spurgröße
    $name:it-IT: Dimensione della scia
    $name:es-ES: Tamaño del rastro
    $description: Sets the overall trail size as a percentage.
    $description:pt-PT: Define o tamanho geral do rasto em percentagem.
    $description:pt-BR: Define o tamanho geral do rastro em porcentagem.
    $description:fr-FR: Définit la taille globale de la traînée en pourcentage.
    $description:de-DE: Legt die Gesamtgröße der Spur in Prozent fest.
    $description:it-IT: Definisce la dimensione complessiva della scia in percentuale.
    $description:es-ES: Define el tamaño general del rastro en porcentaje.
    #! $min: 40
    #! $max: 220
    #! $format: slider
  - Duration: 1250
    $name: Trail Lifetime
    $name:pt-PT: Duração do rasto
    $name:pt-BR: Duração do rastro
    $name:fr-FR: Durée de vie de la traînée
    $name:de-DE: Lebensdauer der Spur
    $name:it-IT: Durata della scia
    $name:es-ES: Duración del rastro
    $description: How long the trail takes to fade, in milliseconds.
    $description:pt-PT: Tempo que o rasto demora a desaparecer, em milissegundos.
    $description:pt-BR: Tempo que o rastro leva para desaparecer, em milissegundos.
    $description:fr-FR: Durée d'estompement de la traînée, en millisecondes.
    $description:de-DE: Gibt an, wie lange die Spur in Millisekunden zum Ausblenden benötigt.
    $description:it-IT: Indica in millisecondi quanto impiega la scia a dissolversi.
    $description:es-ES: Indica cuánto tarda en desvanecerse el rastro, en milisegundos.
    #! $min: 300
    #! $max: 3000
    #! $format: slider
  - Blur: 70
    $name: Glow Softness
    $name:pt-PT: Suavidade do brilho
    $name:pt-BR: Suavidade do brilho
    $name:fr-FR: Douceur de la lueur
    $name:de-DE: Weichheit des Leuchteffekts
    $name:it-IT: Morbidezza del bagliore
    $name:es-ES: Suavidad del resplandor
    $description: Controls the softness of the trail edges and glow.
    $description:pt-PT: Controla a suavidade das margens e do brilho do rasto.
    $description:pt-BR: Controla a suavidade das margens e do brilho do rastro.
    $description:fr-FR: Règle la douceur des bords de la traînée et de la lueur.
    $description:de-DE: Steuert die Weichheit der Spurränder und des Leuchteffekts.
    $description:it-IT: Controlla la morbidezza dei bordi della scia e del bagliore.
    $description:es-ES: Controla la suavidad de los bordes del rastro y del resplandor.
    #! $min: 0
    #! $max: 100
    #! $format: slider
  - Intensity: 100
    $name: Trail Brightness
    $name:pt-PT: Brilho do rasto
    $name:pt-BR: Brilho do rastro
    $name:fr-FR: Luminosité de la traînée
    $name:de-DE: Helligkeit der Spur
    $name:it-IT: Luminosità della scia
    $name:es-ES: Brillo del rastro
    $description: Controls the overall trail brightness.
    $description:pt-PT: Controla o brilho geral do rasto.
    $description:pt-BR: Controla o brilho geral do rastro.
    $description:fr-FR: Règle la luminosité globale de la traînée.
    $description:de-DE: Steuert die Gesamthelligkeit der Spur.
    $description:it-IT: Controlla la luminosità complessiva della scia.
    $description:es-ES: Controla el brillo general del rastro.
    #! $min: 10
    #! $max: 200
    #! $format: slider
  - Swirl: 100
    $name: Swirl
    $name:pt-PT: Redemoinho
    $name:pt-BR: Redemoinho
    $name:fr-FR: Tourbillon
    $name:de-DE: Wirbel
    $name:it-IT: Vortice
    $name:es-ES: Remolino
    $description: Controls how far the curves drift from the cursor path.
    $description:pt-PT: Controla o afastamento das curvas em relação ao percurso do cursor.
    $description:pt-BR: Controla o afastamento das curvas em relação ao percurso do cursor.
    $description:fr-FR: Règle l'écart des courbes par rapport au parcours du curseur.
    $description:de-DE: Bestimmt, wie weit die Kurven vom Cursorpfad abweichen.
    $description:it-IT: Regola quanto le curve si allontanano dal percorso del cursore.
    $description:es-ES: Controla cuánto se desvían las curvas del recorrido del cursor.
    #! $min: 0
    #! $max: 200
    #! $format: slider
  - StopFlow: 100
    $name: Drift After Stopping
    $name:pt-PT: Deriva após parar
    $name:pt-BR: Deriva após parar
    $name:fr-FR: Dérive à l'arrêt
    $name:de-DE: Nachdriften nach dem Anhalten
    $name:it-IT: Deriva dopo l'arresto
    $name:es-ES: Deriva al detenerse
    $description: How strongly the trail continues moving after the cursor stops. Zero disables it.
    $description:pt-PT: Intensidade com que o rasto continua a mover-se depois de o cursor parar. Zero desativa.
    $description:pt-BR: Intensidade com que o rastro continua a mover-se depois de o cursor parar. Zero desativa.
    $description:fr-FR: Règle la poursuite du mouvement après l'arrêt du curseur. Zéro désactive cette option.
    $description:de-DE: Steuert, wie stark sich die Spur nach dem Anhalten des Cursors weiterbewegt. Null deaktiviert die Funktion.
    $description:it-IT: Regola quanto la scia continua a muoversi dopo l'arresto del cursore. Zero disattiva la funzione.
    $description:es-ES: Controla cuánto sigue moviéndose el rastro cuando se detiene el cursor. Cero lo desactiva.
    #! $min: 0
    #! $max: 200
    #! $format: slider
  $name: Trail
  $name:pt-PT: Rasto
  $name:pt-BR: Rastro
  $name:fr-FR: Traînée
  $name:de-DE: Spur
  $name:it-IT: Scia
  $name:es-ES: Rastro
- click:
  - ClickEffect: impulse
    $name: Default Click Animation
    $name:pt-PT: Animação de clique predefinida
    $name:pt-BR: Animação de clique padrão
    $name:fr-FR: Animation du clic
    $name:de-DE: Klickanimation
    $name:it-IT: Animazione del clic
    $name:es-ES: Animación del clic
    $description: Default animation used by buttons set to inherit.
    $description:pt-PT: Animação predefinida usada pelos botões configurados para herdar.
    $description:pt-BR: Animação padrão usada pelos botões configurados para herdar.
    $description:fr-FR: Animation par défaut utilisée par les boutons configurés pour hériter.
    $description:de-DE: Standardanimation für Tasten, die die Standardeinstellung übernehmen.
    $description:it-IT: Animazione predefinita usata dai pulsanti impostati su eredita.
    $description:es-ES: Animación predeterminada usada por los botones configurados para heredar.
    $options:
    - off: Off
    - impulse: Pulse Burst
    - orbit: Orbiting Orbs
    - particles: Particle Burst
    - explosion: Radial Burst
    - fireworks: Rocket Fireworks
    - energy: Energy Arcs
    - shockwave: Double Shockwave
    - supernova: Starburst
    - rings: Triple Rings
    $options:pt-PT:
    - off: Desativada
    - impulse: Pulso expansivo
    - orbit: Orbes em órbita
    - particles: Explosão de partículas
    - explosion: Expansão radial
    - fireworks: Foguetes e fogo de artifício
    - energy: Arcos de energia
    - shockwave: Dupla onda de choque
    - supernova: Explosão estelar
    - rings: Três anéis
    $options:pt-BR:
    - off: Desativado
    - impulse: Pulso expansivo
    - orbit: Orbes em órbita
    - particles: Explosão de partículas
    - explosion: Expansão radial
    - fireworks: Foguetes e fogo de artifício
    - energy: Arcos de energia
    - shockwave: Dupla onda de choque
    - supernova: Explosão estelar
    - rings: Três anéis
    $options:fr-FR:
    - off: Désactivée
    - impulse: Impulsion
    - orbit: Orbes en orbite
    - particles: Explosion de particules
    - explosion: Éclat radial
    - fireworks: Feux d'artifice
    - energy: Arcs d'énergie
    - shockwave: Double onde de choc
    - supernova: Supernova
    - rings: Trois anneaux
    $options:de-DE:
    - off: Aus
    - impulse: Impulswelle
    - orbit: Kreisende Energiekugeln
    - particles: Partikelausbruch
    - explosion: Radialer Ausbruch
    - fireworks: Raketenfeuerwerk
    - energy: Energiebögen
    - shockwave: Doppelte Schockwelle
    - supernova: Sternenexplosion
    - rings: Dreifachringe
    $options:it-IT:
    - off: Disattivata
    - impulse: Impulso
    - orbit: Sfere in orbita
    - particles: Esplosione di particelle
    - explosion: Esplosione radiale
    - fireworks: Fuochi d'artificio a razzo
    - energy: Archi di energia
    - shockwave: Doppia onda d'urto
    - supernova: Supernova
    - rings: Tre anelli
    $options:es-ES:
    - off: Desactivado
    - impulse: Pulso expansivo
    - orbit: Orbes en órbita
    - particles: Explosión de partículas
    - explosion: Estallido radial
    - fireworks: Fuegos artificiales con cohetes
    - energy: Arcos de energía
    - shockwave: Doble onda de choque
    - supernova: Supernova
    - rings: Triple anillo
  - LeftClickEffect: inherit
    $name: Left Button Animation
    $name:pt-PT: Animação do botão esquerdo
    $name:pt-BR: Animação do botão esquerdo
    $name:fr-FR: Animation du bouton gauche
    $name:de-DE: Animation der linken Taste
    $name:it-IT: Animazione del pulsante sinistro
    $name:es-ES: Animación del botón izquierdo
    $description: Choose the left-click animation, or inherit the default setting.
    $description:pt-PT: Escolhe a animação do clique esquerdo ou usa a animação predefinida.
    $description:pt-BR: Escolha a animação do clique esquerdo ou use a animação padrão.
    $description:fr-FR: Choisit l'animation du clic gauche ou utilise le réglage par défaut.
    $description:de-DE: Wählt die Animation für den Klick mit der linken Taste oder verwendet die Standardeinstellung.
    $description:it-IT: Sceglie l'animazione del clic sinistro o usa l'impostazione predefinita.
    $description:es-ES: Elige la animación del clic izquierdo o usa la predeterminada.
    $options:
    - inherit: Use default
    - off: Off
    - impulse: Pulse Burst
    - orbit: Orbiting Orbs
    - particles: Particle Burst
    - explosion: Radial Burst
    - fireworks: Rocket Fireworks
    - energy: Energy Arcs
    - shockwave: Double Shockwave
    - supernova: Starburst
    - rings: Triple Rings
    $options:pt-PT:
    - inherit: Usar predefinição
    - off: Desativada
    - impulse: Pulso expansivo
    - orbit: Orbes em órbita
    - particles: Explosão de partículas
    - explosion: Expansão radial
    - fireworks: Foguetes e fogo de artifício
    - energy: Arcos de energia
    - shockwave: Dupla onda de choque
    - supernova: Explosão estelar
    - rings: Três anéis
    $options:pt-BR:
    - inherit: Usar padrão
    - off: Desativado
    - impulse: Pulso expansivo
    - orbit: Orbes em órbita
    - particles: Explosão de partículas
    - explosion: Expansão radial
    - fireworks: Foguetes e fogo de artifício
    - energy: Arcos de energia
    - shockwave: Dupla onda de choque
    - supernova: Explosão estelar
    - rings: Três anéis
    $options:fr-FR:
    - inherit: Utiliser le défaut
    - off: Désactivée
    - impulse: Impulsion
    - orbit: Orbes en orbite
    - particles: Explosion de particules
    - explosion: Éclat radial
    - fireworks: Feux d'artifice
    - energy: Arcs d'énergie
    - shockwave: Double onde de choc
    - supernova: Supernova
    - rings: Trois anneaux
    $options:de-DE:
    - inherit: Standard verwenden
    - off: Aus
    - impulse: Impulswelle
    - orbit: Kreisende Energiekugeln
    - particles: Partikelausbruch
    - explosion: Radialer Ausbruch
    - fireworks: Raketenfeuerwerk
    - energy: Energiebögen
    - shockwave: Doppelte Schockwelle
    - supernova: Sternenexplosion
    - rings: Dreifachringe
    $options:it-IT:
    - inherit: Usa predefinita
    - off: Disattivata
    - impulse: Impulso
    - orbit: Sfere in orbita
    - particles: Esplosione di particelle
    - explosion: Esplosione radiale
    - fireworks: Fuochi d'artificio a razzo
    - energy: Archi di energia
    - shockwave: Doppia onda d'urto
    - supernova: Supernova
    - rings: Tre anelli
    $options:es-ES:
    - inherit: Usar predeterminada
    - off: Desactivado
    - impulse: Pulso expansivo
    - orbit: Orbes en órbita
    - particles: Explosión de partículas
    - explosion: Estallido radial
    - fireworks: Fuegos artificiales con cohetes
    - energy: Arcos de energía
    - shockwave: Doble onda de choque
    - supernova: Supernova
    - rings: Triple anillo
  - MiddleClickEffect: inherit
    $name: Middle Button Animation
    $name:pt-PT: Animação do botão do meio
    $name:pt-BR: Animação do botão do meio
    $name:fr-FR: Animation du bouton central
    $name:de-DE: Animation der mittleren Taste
    $name:it-IT: Animazione del pulsante centrale
    $name:es-ES: Animación del botón central
    $description: Choose the middle-click animation, or inherit the default setting.
    $description:pt-PT: Escolhe a animação do clique do meio ou usa a animação predefinida.
    $description:pt-BR: Escolha a animação do clique do meio ou use a animação padrão.
    $description:fr-FR: Choisit l'animation du clic central ou utilise le réglage par défaut.
    $description:de-DE: Wählt die Animation für den Klick mit der mittleren Taste oder verwendet die Standardeinstellung.
    $description:it-IT: Sceglie l'animazione del clic centrale o usa l'impostazione predefinita.
    $description:es-ES: Elige la animación del clic central o usa la predeterminada.
    $options:
    - inherit: Use default
    - off: Off
    - impulse: Pulse Burst
    - orbit: Orbiting Orbs
    - particles: Particle Burst
    - explosion: Radial Burst
    - fireworks: Rocket Fireworks
    - energy: Energy Arcs
    - shockwave: Double Shockwave
    - supernova: Starburst
    - rings: Triple Rings
    $options:pt-PT:
    - inherit: Usar predefinição
    - off: Desativada
    - impulse: Pulso expansivo
    - orbit: Orbes em órbita
    - particles: Explosão de partículas
    - explosion: Expansão radial
    - fireworks: Foguetes e fogo de artifício
    - energy: Arcos de energia
    - shockwave: Dupla onda de choque
    - supernova: Explosão estelar
    - rings: Três anéis
    $options:pt-BR:
    - inherit: Usar padrão
    - off: Desativado
    - impulse: Pulso expansivo
    - orbit: Orbes em órbita
    - particles: Explosão de partículas
    - explosion: Expansão radial
    - fireworks: Foguetes e fogo de artifício
    - energy: Arcos de energia
    - shockwave: Dupla onda de choque
    - supernova: Explosão estelar
    - rings: Três anéis
    $options:fr-FR:
    - inherit: Utiliser le défaut
    - off: Désactivée
    - impulse: Impulsion
    - orbit: Orbes en orbite
    - particles: Explosion de particules
    - explosion: Éclat radial
    - fireworks: Feux d'artifice
    - energy: Arcs d'énergie
    - shockwave: Double onde de choc
    - supernova: Supernova
    - rings: Trois anneaux
    $options:de-DE:
    - inherit: Standard verwenden
    - off: Aus
    - impulse: Impulswelle
    - orbit: Kreisende Energiekugeln
    - particles: Partikelausbruch
    - explosion: Radialer Ausbruch
    - fireworks: Raketenfeuerwerk
    - energy: Energiebögen
    - shockwave: Doppelte Schockwelle
    - supernova: Sternenexplosion
    - rings: Dreifachringe
    $options:it-IT:
    - inherit: Usa predefinita
    - off: Disattivata
    - impulse: Impulso
    - orbit: Sfere in orbita
    - particles: Esplosione di particelle
    - explosion: Esplosione radiale
    - fireworks: Fuochi d'artificio a razzo
    - energy: Archi di energia
    - shockwave: Doppia onda d'urto
    - supernova: Supernova
    - rings: Tre anelli
    $options:es-ES:
    - inherit: Usar predeterminada
    - off: Desactivado
    - impulse: Pulso expansivo
    - orbit: Orbes en órbita
    - particles: Explosión de partículas
    - explosion: Estallido radial
    - fireworks: Fuegos artificiales con cohetes
    - energy: Arcos de energía
    - shockwave: Doble onda de choque
    - supernova: Supernova
    - rings: Triple anillo
  - RightClickEffect: inherit
    $name: Right Button Animation
    $name:pt-PT: Animação do botão direito
    $name:pt-BR: Animação do botão direito
    $name:fr-FR: Animation du bouton droit
    $name:de-DE: Animation der rechten Taste
    $name:it-IT: Animazione del pulsante destro
    $name:es-ES: Animación del botón derecho
    $description: Choose the right-click animation, or inherit the default setting.
    $description:pt-PT: Escolhe a animação do clique direito ou usa a animação predefinida.
    $description:pt-BR: Escolha a animação do clique direito ou use a animação padrão.
    $description:fr-FR: Choisit l'animation du clic droit ou utilise le réglage par défaut.
    $description:de-DE: Wählt die Animation für den Klick mit der rechten Taste oder verwendet die Standardeinstellung.
    $description:it-IT: Sceglie l'animazione del clic destro o usa l'impostazione predefinita.
    $description:es-ES: Elige la animación del clic derecho o usa la predeterminada.
    $options:
    - inherit: Use default
    - off: Off
    - impulse: Pulse Burst
    - orbit: Orbiting Orbs
    - particles: Particle Burst
    - explosion: Radial Burst
    - fireworks: Rocket Fireworks
    - energy: Energy Arcs
    - shockwave: Double Shockwave
    - supernova: Starburst
    - rings: Triple Rings
    $options:pt-PT:
    - inherit: Usar predefinição
    - off: Desativada
    - impulse: Pulso expansivo
    - orbit: Orbes em órbita
    - particles: Explosão de partículas
    - explosion: Expansão radial
    - fireworks: Foguetes e fogo de artifício
    - energy: Arcos de energia
    - shockwave: Dupla onda de choque
    - supernova: Explosão estelar
    - rings: Três anéis
    $options:pt-BR:
    - inherit: Usar padrão
    - off: Desativado
    - impulse: Pulso expansivo
    - orbit: Orbes em órbita
    - particles: Explosão de partículas
    - explosion: Expansão radial
    - fireworks: Foguetes e fogo de artifício
    - energy: Arcos de energia
    - shockwave: Dupla onda de choque
    - supernova: Explosão estelar
    - rings: Três anéis
    $options:fr-FR:
    - inherit: Utiliser le défaut
    - off: Désactivée
    - impulse: Impulsion
    - orbit: Orbes en orbite
    - particles: Explosion de particules
    - explosion: Éclat radial
    - fireworks: Feux d'artifice
    - energy: Arcs d'énergie
    - shockwave: Double onde de choc
    - supernova: Supernova
    - rings: Trois anneaux
    $options:de-DE:
    - inherit: Standard verwenden
    - off: Aus
    - impulse: Impulswelle
    - orbit: Kreisende Energiekugeln
    - particles: Partikelausbruch
    - explosion: Radialer Ausbruch
    - fireworks: Raketenfeuerwerk
    - energy: Energiebögen
    - shockwave: Doppelte Schockwelle
    - supernova: Sternenexplosion
    - rings: Dreifachringe
    $options:it-IT:
    - inherit: Usa predefinita
    - off: Disattivata
    - impulse: Impulso
    - orbit: Sfere in orbita
    - particles: Esplosione di particelle
    - explosion: Esplosione radiale
    - fireworks: Fuochi d'artificio a razzo
    - energy: Archi di energia
    - shockwave: Doppia onda d'urto
    - supernova: Supernova
    - rings: Tre anelli
    $options:es-ES:
    - inherit: Usar predeterminada
    - off: Desactivado
    - impulse: Pulso expansivo
    - orbit: Orbes en órbita
    - particles: Explosión de partículas
    - explosion: Estallido radial
    - fireworks: Fuegos artificiales con cohetes
    - energy: Arcos de energía
    - shockwave: Doble onda de choque
    - supernova: Supernova
    - rings: Triple anillo
  - ClickDuration: 850
    $name: Click Animation Lifetime
    $name:pt-PT: Duração da animação do clique
    $name:pt-BR: Duração da animação do clique
    $name:fr-FR: Durée de l'animation du clic
    $name:de-DE: Lebensdauer der Klickanimation
    $name:it-IT: Durata dell'animazione del clic
    $name:es-ES: Duración de la animación del clic
    $description: How long the click animation takes to fade, in milliseconds.
    $description:pt-PT: Tempo que a animação de clique demora a desaparecer, em milissegundos.
    $description:pt-BR: Tempo que a animação de clique leva para desaparecer, em milissegundos.
    $description:fr-FR: Durée d'estompement de l'animation du clic, en millisecondes.
    $description:de-DE: Gibt an, wie lange die Klickanimation in Millisekunden zum Ausblenden benötigt.
    $description:it-IT: Indica in millisecondi quanto impiega l'animazione del clic a dissolversi.
    $description:es-ES: Indica cuánto tarda en desvanecerse la animación del clic, en milisegundos.
    #! $min: 250
    #! $max: 1800
    #! $format: slider
  - ClickSize: 100
    $name: Click Animation Size
    $name:pt-PT: Tamanho da animação do clique
    $name:pt-BR: Tamanho da animação do clique
    $name:fr-FR: Taille de l'animation du clic
    $name:de-DE: Größe der Klickanimation
    $name:it-IT: Dimensione dell'animazione del clic
    $name:es-ES: Tamaño de la animación del clic
    $description: Sets the scale of the click animation.
    $description:pt-PT: Define a escala da animação de clique.
    $description:pt-BR: Define a escala da animação de clique.
    $description:fr-FR: Définit l'échelle de l'animation du clic.
    $description:de-DE: Legt die Skalierung der Klickanimation fest.
    $description:it-IT: Imposta la scala dell'animazione del clic.
    $description:es-ES: Define la escala de la animación del clic.
    #! $min: 50
    #! $max: 220
    #! $format: slider
  - ClickIntensity: 120
    $name: Click Animation Brightness
    $name:pt-PT: Brilho da animação do clique
    $name:pt-BR: Brilho da animação do clique
    $name:fr-FR: Luminosité de l'animation du clic
    $name:de-DE: Helligkeit der Klickanimation
    $name:it-IT: Luminosità dell'animazione del clic
    $name:es-ES: Brillo de la animación del clic
    $description: Controls the brightness of the click animation.
    $description:pt-PT: Controla o brilho da animação de clique.
    $description:pt-BR: Controla o brilho da animação de clique.
    $description:fr-FR: Règle la luminosité de l'animation du clic.
    $description:de-DE: Steuert die Helligkeit der Klickanimation.
    $description:it-IT: Controlla la luminosità dell'animazione del clic.
    $description:es-ES: Controla el brillo de la animación del clic.
    #! $min: 10
    #! $max: 200
    #! $format: slider
  - ClickParticles: 18
    $name: Particles per Click
    $name:pt-PT: Partículas por clique
    $name:pt-BR: Partículas por clique
    $name:fr-FR: Particules par clic
    $name:de-DE: Partikel pro Klick
    $name:it-IT: Particelle per clic
    $name:es-ES: Partículas por clic
    $description: Controls particle counts in particle bursts, radial bursts, rockets and starbursts.
    $description:pt-PT: Controla o número de partículas nas explosões, foguetes e explosões estelares.
    $description:pt-BR: Controla o número de partículas nas explosões, foguetes e explosões estelares.
    $description:fr-FR: Règle le nombre de particules des explosions, effets radiaux, fusées et supernovas.
    $description:de-DE: Steuert die Partikelanzahl bei Partikelausbrüchen, radialen Effekten, Raketen und Sternenexplosionen.
    $description:it-IT: Regola il numero di particelle nelle esplosioni, negli effetti radiali, nei razzi e nelle supernove.
    $description:es-ES: Controla el número de partículas en estallidos, efectos radiales, cohetes y supernovas.
    #! $min: 6
    #! $max: 48
    #! $format: slider
  - ClickBurst: true
    $name: Original Click Burst
    $name:pt-PT: Rasto original ao clicar
    $name:pt-BR: Rastro original ao clicar
    $name:fr-FR: Explosion de traînées d'origine
    $name:de-DE: Ursprünglicher Klickausbruch
    $name:it-IT: Scia originale al clic
    $name:es-ES: Estallido original al hacer clic
    $description: Also draws the original colorful streak burst when that button's animation is enabled.
    $description:pt-PT: Desenha também o rasto colorido original quando a animação desse botão está ativa.
    $description:pt-BR: Desenha também o rastro colorido original quando a animação desse botão está ativa.
    $description:fr-FR: Dessine aussi l'explosion de traînées colorées d'origine quand l'animation de ce bouton est active.
    $description:de-DE: Zeichnet zusätzlich den ursprünglichen farbigen Spurenausbruch, wenn die Animation dieser Taste aktiv ist.
    $description:it-IT: Disegna anche l'esplosione originale di scie colorate quando l'animazione di quel pulsante è attiva.
    $description:es-ES: También dibuja el estallido original de trazos de colores cuando la animación de ese botón está activa.
  $name: Click effects
  $name:pt-PT: Efeitos de clique
  $name:pt-BR: Efeitos de clique
  $name:fr-FR: Effets de clic
  $name:de-DE: Klickeffekte
  $name:it-IT: Effetti di clic
  $name:es-ES: Efectos de clic
- pointer:
  - UseAnimatedCursors: true
    $name: Animated Neon Pointer
    $name:pt-PT: Ponteiro neon animado
    $name:pt-BR: Ponteiro neon animado
    $name:fr-FR: Pointeur néon animé
    $name:de-DE: Animierter Neonzeiger
    $name:it-IT: Puntatore neon animato
    $name:es-ES: Puntero de neón animado
    $description: Draws original animated shapes for supported cursor roles using the selected palette, replacing their system cursors while active. The Windows cursor scheme is restored when disabled.
    $description:pt-PT: Desenha formas animadas originais para os estados de cursor suportados com a paleta escolhida, substituindo os cursores de sistema enquanto está ativo. O esquema do Windows é restaurado ao desativar.
    $description:pt-BR: Desenha formas animadas originais para os estados de cursor suportados com a paleta escolhida, substituindo os cursores de sistema enquanto está ativo. O esquema do Windows é restaurado ao desativar.
    $description:fr-FR: Dessine des formes animées originales pour les rôles de curseur pris en charge avec la palette choisie, en remplaçant leurs curseurs système pendant l'activation. Le schéma Windows est restauré à la désactivation.
    $description:de-DE: Zeichnet eigene animierte Formen für unterstützte Cursorrollen mit der gewählten Palette und ersetzt währenddessen die Systemcursor. Beim Deaktivieren wird das Windows-Schema wiederhergestellt.
    $description:it-IT: Disegna forme animate originali per i ruoli supportati usando la palette scelta e sostituisce i relativi cursori di sistema mentre è attivo. Alla disattivazione viene ripristinato lo schema Windows.
    $description:es-ES: Dibuja formas animadas originales para los roles compatibles con la paleta elegida y sustituye sus cursores del sistema mientras está activo. Al desactivarlo se restaura el esquema de Windows.
  - CursorStyle: galaxy
    $name: Pointer Design
    $name:pt-PT: Design do ponteiro
    $name:pt-BR: Design do ponteiro
    $name:fr-FR: Design du pointeur
    $name:de-DE: Zeigerdesign
    $name:it-IT: Design del puntatore
    $name:es-ES: Diseño del puntero
    $description: Selects the base appearance of the animated pointer.
    $description:pt-PT: Escolhe o aspeto base do ponteiro animado.
    $description:pt-BR: Escolha o aspeto base do ponteiro animado.
    $description:fr-FR: Choisit l'apparence de base du pointeur animé.
    $description:de-DE: Wählt das Grunddesign des animierten Zeigers.
    $description:it-IT: Sceglie l'aspetto base del puntatore animato.
    $description:es-ES: Elige el aspecto base del puntero animado.
    $options:
    - galaxy: Galaxy Neon
    - classic: Classic Aura
    $options:pt-PT:
    - galaxy: Galaxy Neon
    - classic: Aura clássico
    $options:pt-BR:
    - galaxy: Galaxy Neon
    - classic: Aura clássico
    $options:fr-FR:
    - galaxy: Galaxy Neon
    - classic: Aura classique
    $options:de-DE:
    - galaxy: Galaxy Neon
    - classic: Klassische Aura
    $options:it-IT:
    - galaxy: Galaxy Neon
    - classic: Aura classica
    $options:es-ES:
    - galaxy: Galaxy Neon
    - classic: Aura clásica
  - CursorAddon: none
    $name: Supplementary Animation
    $name:pt-PT: Animação complementar
    $name:pt-BR: Animação complementar
    $name:fr-FR: Animation complémentaire
    $name:de-DE: Zusatzanimation
    $name:it-IT: Animazione aggiuntiva
    $name:es-ES: Animación complementaria
    $description: Adds an optional gradient contour, orbiting particles, or expanding pulse rings to either pointer design.
    $description:pt-PT: Adiciona um contorno com degradé, partículas em órbita ou anéis Pulse expansivos a qualquer design do ponteiro.
    $description:pt-BR: Adiciona um contorno com degradé, partículas em órbita ou anéis Pulse expansivos a qualquer design do ponteiro.
    $description:fr-FR: Ajoute un contour dégradé, des particules en orbite ou des anneaux d'impulsion à l'un ou l'autre design.
    $description:de-DE: Fügt beiden Zeigerdesigns eine Verlaufskontur, kreisende Partikel oder expandierende Impulsringe hinzu.
    $description:it-IT: Aggiunge un contorno sfumato, particelle in orbita o anelli di impulso a entrambi i design.
    $description:es-ES: Añade un contorno degradado, partículas en órbita o anillos de pulso a ambos diseños.
    $options:
    - none: None
    - galaxy: Outline + rotating gradient
    - orbital: Orbital (orbiting particles)
    - pulse: Pulse (expanding energy rings)
    $options:pt-PT:
    - none: Nenhuma
    - galaxy: Contorno + degradé rotativo
    - orbital: Orbital (partículas em órbita)
    - pulse: Pulse (anéis de energia expansivos)
    $options:pt-BR:
    - none: Nenhuma
    - galaxy: Contorno + degradé rotativo
    - orbital: Orbital (partículas em órbita)
    - pulse: Pulse (anéis de energia expansivos)
    $options:fr-FR:
    - none: Aucune
    - galaxy: Contour + dégradé rotatif
    - orbital: Orbital (particules en orbite)
    - pulse: Pulse (anneaux d'énergie en expansion)
    $options:de-DE:
    - none: Keine
    - galaxy: Kontur + rotierender Verlauf
    - orbital: Orbital (kreisende Partikel)
    - pulse: Pulse (expandierende Energieringe)
    $options:it-IT:
    - none: Nessuna
    - galaxy: Contorno + sfumatura rotante
    - orbital: Orbitale (particelle in orbita)
    - pulse: Pulse (anelli di energia in espansione)
    $options:es-ES:
    - none: Ninguna
    - galaxy: Contorno + degradado rotativo
    - orbital: Orbital (partículas en órbita)
    - pulse: Pulse (anillos de energía en expansión)
  - TrayIcon: triangle
    $name: Tray Icon
    $name:pt-PT: Ícone da bandeja
    $name:pt-BR: Ícone da bandeja
    $name:fr-FR: Icône de la zone de notification
    $name:de-DE: Tray-Symbol
    $name:it-IT: Icona nella barra
    $name:es-ES: Icono de la bandeja
    $description: Shape of the icon next to the clock. Both use your palette colors.
    $description:pt-PT: Forma do ícone junto ao relógio. Ambos usam as cores da tua paleta.
    $description:pt-BR: Forma do ícone ao lado do relógio. Ambos usam as cores da sua paleta.
    $description:fr-FR: Forme de l'icône à côté de l'horloge. Les deux utilisent les couleurs de votre palette.
    $description:de-DE: Form des Symbols neben der Uhr. Beide verwenden Ihre Palettenfarben.
    $description:it-IT: Forma dell'icona accanto all'orologio. Entrambe usano i colori della tavolozza.
    $description:es-ES: Forma del icono junto al reloj. Ambos usan los colores de tu paleta.
    $options:
    - triangle: Triangle (Galaxy Neon pointer)
    - arrow: Classic arrow
    $options:pt-PT:
    - triangle: Triângulo (ponteiro Galaxy Neon)
    - arrow: Seta clássica
    $options:pt-BR:
    - triangle: Triângulo (ponteiro Galaxy Neon)
    - arrow: Seta clássica
    $options:fr-FR:
    - triangle: Triangle (pointeur Galaxy Neon)
    - arrow: Flèche classique
    $options:de-DE:
    - triangle: Dreieck (Galaxy-Neon-Zeiger)
    - arrow: Klassischer Pfeil
    $options:it-IT:
    - triangle: Triangolo (puntatore Galaxy Neon)
    - arrow: Freccia classica
    $options:es-ES:
    - triangle: Triángulo (puntero Galaxy Neon)
    - arrow: Flecha clásica
  - PointerFill: clear
    $name: Pointer Fill
    $name:pt-PT: Preenchimento do ponteiro
    $name:pt-BR: Preenchimento do ponteiro
    $name:fr-FR: Remplissage du pointeur
    $name:de-DE: Zeigerfüllung
    $name:it-IT: Riempimento del puntatore
    $name:es-ES: Relleno del puntero
    $description: Fill inside the pointer when "Outline + rotating gradient" is active. Transparent keeps the pointer see-through like all the other designs.
    $description:pt-PT: Preenchimento interior do ponteiro quando "Contorno + degradé rotativo" está ativo. Transparente mantém o ponteiro translúcido como os outros designs.
    $description:pt-BR: Preenchimento interno do ponteiro quando "Contorno + degradé rotativo" está ativo. Transparente mantém o ponteiro translúcido como os outros designs.
    $description:fr-FR: Remplissage intérieur du pointeur quand "Contour + dégradé rotatif" est actif. Transparent garde le pointeur translucide comme les autres designs.
    $description:de-DE: Füllung im Inneren des Zeigers, wenn "Kontur + rotierender Verlauf" aktiv ist. Transparent lässt den Zeiger wie alle anderen Designs durchsichtig.
    $description:it-IT: Riempimento interno del puntatore quando "Contorno + sfumatura rotante" è attivo. Trasparente mantiene il puntatore semitrasparente come gli altri design.
    $description:es-ES: Relleno interior del puntero cuando "Contorno + degradado rotativo" está activo. Transparente mantiene el puntero translúcido como los demás diseños.
    $options:
    - clear: Transparent
    - tint: Soft color tint
    - dark: Dark glass
    $options:pt-PT:
    - clear: Transparente
    - tint: Tom de cor suave
    - dark: Vidro escuro
    $options:pt-BR:
    - clear: Transparente
    - tint: Tom de cor suave
    - dark: Vidro escuro
    $options:fr-FR:
    - clear: Transparent
    - tint: Teinte douce
    - dark: Verre sombre
    $options:de-DE:
    - clear: Transparent
    - tint: Sanfte Farbtönung
    - dark: Dunkles Glas
    $options:it-IT:
    - clear: Trasparente
    - tint: Tinta leggera
    - dark: Vetro scuro
    $options:es-ES:
    - clear: Transparente
    - tint: Tinte suave
    - dark: Cristal oscuro
  - CursorSize: 100
    $name: Animated Pointer Size
    $name:pt-PT: Tamanho do ponteiro animado
    $name:pt-BR: Tamanho do ponteiro animado
    $name:fr-FR: Taille du pointeur animé
    $name:de-DE: Größe des animierten Zeigers
    $name:it-IT: Dimensione del puntatore animato
    $name:es-ES: Tamaño del puntero animado
    $description: Sets the scale of the animated cursor independently of the trail.
    $description:pt-PT: Define a escala do cursor animado independentemente do rasto.
    $description:pt-BR: Define a escala do cursor animado independentemente do rastro.
    $description:fr-FR: Définit l'échelle du curseur animé indépendamment de la traînée.
    $description:de-DE: Legt die Skalierung des animierten Cursors unabhängig von der Spur fest.
    $description:it-IT: Imposta la scala del cursore animato indipendentemente dalla scia.
    $description:es-ES: Define la escala del cursor animado independientemente del rastro.
    #! $min: 40
    #! $max: 220
    #! $format: slider
  $name: Animated pointer
  $name:pt-PT: Ponteiro animado
  $name:pt-BR: Ponteiro animado
  $name:fr-FR: Pointeur animé
  $name:de-DE: Animierter Zeiger
  $name:it-IT: Puntatore animato
  $name:es-ES: Puntero animado
- music:
  - MusicReactive: false
    $name: Pulse with the music
    $name:pt-PT: Vibrar com a música
    $name:pt-BR: Vibrar com a música
    $name:fr-FR: Vibrer avec la musique
    $name:de-DE: Mit der Musik pulsieren
    $name:it-IT: Pulsare con la musica
    $name:es-ES: Vibrar con la música
    $description: The pointer, its glow and the trail pulse with whatever is playing on the default audio output (the pulse reads the loudness level and the visualizer analyses the output audio in memory; nothing is recorded, stored or sent). Also available in the tray menu.
    $description:pt-PT: O ponteiro, o brilho e o rasto pulsam com o que estiver a tocar na saída de áudio predefinida (o pulso lê o nível de volume e o visualizador analisa o áudio de saída em memória; nada é gravado, guardado ou enviado). Também disponível no menu do ícone da bandeja.
    $description:pt-BR: O ponteiro, o brilho e o rastro pulsam com o que estiver tocando na saída de áudio padrão (o pulso lê o nível de volume e o visualizador analisa o áudio de saída na memória; nada é gravado, guardado ou enviado). Também disponível no menu do ícone da bandeja.
    $description:fr-FR: Le pointeur, sa lueur et la traînée pulsent avec ce qui est lu sur la sortie audio par défaut (l'impulsion lit le niveau sonore et le visualiseur analyse l'audio de sortie en mémoire ; rien n'est enregistré, stocké ni envoyé). Aussi disponible dans le menu de la zone de notification.
    $description:de-DE: Zeiger, Leuchten und Spur pulsieren mit der Wiedergabe auf dem Standard-Audioausgang (der Puls liest den Lautstärkepegel, der Visualizer analysiert das Ausgabeaudio im Speicher; nichts wird aufgenommen, gespeichert oder gesendet). Auch im Tray-Menü verfügbar.
    $description:it-IT: Il puntatore, il bagliore e la scia pulsano con ciò che viene riprodotto sull'uscita audio predefinita (l'impulso legge il livello del volume e il visualizzatore analizza l'audio in uscita in memoria; nulla viene registrato, salvato o inviato). Disponibile anche nel menu dell'icona nella barra.
    $description:es-ES: El puntero, su brillo y el rastro laten con lo que suene en la salida de audio predeterminada (el pulso lee el nivel de volumen y el visualizador analiza el audio de salida en memoria; no se graba, guarda ni envía nada). También disponible en el menú del icono de la bandeja.
  - MusicStyle: both
    $name: Reaction style
    $name:pt-PT: Estilo da reação
    $name:pt-BR: Estilo da reação
    $name:fr-FR: Style de réaction
    $name:de-DE: Reaktionsstil
    $name:it-IT: Stile di reazione
    $name:es-ES: Estilo de reacción
    $description: Pulse = the pointer grows and glows with the beat. Visualizer = the lines of the pointer vibrate like an audio spectrum (Galaxy design; the Classic design uses the pulse). Both combines them. The visualizer analyses the sound playing on your default output in memory only; nothing is recorded, saved or sent.
    $description:pt-PT: Pulso = o ponteiro cresce e brilha ao ritmo. Visualizador = as linhas do ponteiro vibram como um espetro de áudio (design Galaxy; o design Clássico usa o pulso). Ambos combina os dois. O visualizador analisa o som da saída predefinida apenas em memória; nada é gravado, guardado nem enviado.
    $description:pt-BR: Pulso = o ponteiro cresce e brilha no ritmo. Visualizador = as linhas do ponteiro vibram como um espectro de áudio (design Galaxy; o design Clássico usa o pulso). Ambos combina os dois. O visualizador analisa o som da saída padrão apenas na memória; nada é gravado, salvo nem enviado.
    $description:fr-FR: Impulsion = le pointeur grossit et brille avec le rythme. Visualiseur = les lignes du pointeur vibrent comme un spectre audio (design Galaxy ; le design Classique utilise l'impulsion). Les deux combine les deux. Le visualiseur analyse le son de la sortie par défaut en mémoire uniquement ; rien n'est enregistré, sauvegardé ni envoyé.
    $description:de-DE: Puls = der Zeiger wächst und leuchtet im Takt. Visualizer = die Linien des Zeigers vibrieren wie ein Audiospektrum (Galaxy-Design; das klassische Design nutzt den Puls). Beides kombiniert beide. Der Visualizer analysiert den Ton des Standardausgangs nur im Arbeitsspeicher; nichts wird aufgenommen, gespeichert oder gesendet.
    $description:it-IT: Impulso = il puntatore cresce e brilla a ritmo. Visualizzatore = le linee del puntatore vibrano come uno spettro audio (design Galaxy; il design Classico usa l'impulso). Entrambi li combina. Il visualizzatore analizza il suono dell'uscita predefinita solo in memoria; nulla viene registrato, salvato o inviato.
    $description:es-ES: Pulso = el puntero crece y brilla con el ritmo. Visualizador = las líneas del puntero vibran como un espectro de audio (diseño Galaxy; el diseño Clásico usa el pulso). Ambos combina los dos. El visualizador analiza el sonido de la salida predeterminada solo en memoria; nada se graba, guarda ni envía.
    $options:
    - pulse: Pulse
    - visualizer: Visualizer
    - both: Both
    $options:pt-PT:
    - pulse: Pulso
    - visualizer: Visualizador
    - both: Ambos
    $options:pt-BR:
    - pulse: Pulso
    - visualizer: Visualizador
    - both: Ambos
    $options:fr-FR:
    - pulse: Impulsion
    - visualizer: Visualiseur
    - both: Les deux
    $options:de-DE:
    - pulse: Puls
    - visualizer: Visualizer
    - both: Beides
    $options:it-IT:
    - pulse: Impulso
    - visualizer: Visualizzatore
    - both: Entrambi
    $options:es-ES:
    - pulse: Pulso
    - visualizer: Visualizador
    - both: Ambos
  - MusicStrength: 100
    $name: Pulse strength
    $name:pt-PT: Intensidade da pulsação
    $name:pt-BR: Intensidade da pulsação
    $name:fr-FR: Intensité de la pulsation
    $name:de-DE: Pulsstärke
    $name:it-IT: Intensità della pulsazione
    $name:es-ES: Intensidad del pulso
    $description: How strongly the cursor reacts to the music (100 = default).
    $description:pt-PT: Quão forte o cursor reage à música (100 = normal).
    $description:pt-BR: Quão forte o cursor reage à música (100 = padrão).
    $description:fr-FR: Force de la réaction du curseur à la musique (100 = normal).
    $description:de-DE: Wie stark der Cursor auf die Musik reagiert (100 = normal).
    $description:it-IT: Quanto intensamente il cursore reagisce alla musica (100 = normale).
    $description:es-ES: Con qué fuerza reacciona el cursor a la música (100 = normal).
    #! $min: 20
    #! $max: 250
    #! $format: slider
  $name: Music reaction
  $name:pt-PT: Reação à música
  $name:pt-BR: Reação à música
  $name:fr-FR: Réaction à la musique
  $name:de-DE: Musikreaktion
  $name:it-IT: Reazione alla musica
  $name:es-ES: Reacción a la música
- tools:
  - FileTypeLabel: false
    $name: File type label
    $name:pt-PT: Etiqueta do tipo de ficheiro
    $name:pt-BR: Etiqueta do tipo de arquivo
    $name:fr-FR: Étiquette du type de fichier
    $name:de-DE: Dateityp-Beschriftung
    $name:it-IT: Etichetta del tipo di file
    $name:es-ES: Etiqueta del tipo de archivo
    $description: Shows the file type (extension, e.g. PNG) next to the cursor when it is over a file in File Explorer, the desktop, file dialogs and other file managers (such as Files). Browsers are skipped.
    $description:pt-PT: Mostra o tipo de ficheiro (extensão, p. ex. PNG) junto ao cursor quando está sobre um ficheiro no Explorador de Ficheiros, no ambiente de trabalho, em janelas de ficheiros e noutros gestores de ficheiros (como o Files). Os navegadores são ignorados.
    $description:pt-BR: Mostra o tipo de arquivo (extensão, p. ex. PNG) junto ao cursor quando está sobre um arquivo no Explorador de Arquivos, na área de trabalho, em janelas de arquivos e em outros gerenciadores de arquivos (como o Files). Os navegadores são ignorados.
    $description:fr-FR: Affiche le type de fichier (extension, p. ex. PNG) près du curseur au-dessus d'un fichier dans l'Explorateur, le Bureau ou les boîtes de dialogue de fichiers.
    $description:de-DE: Zeigt den Dateityp (Erweiterung, z. B. PNG) neben dem Cursor an, wenn er über einer Datei im Explorer, auf dem Desktop oder in Dateidialogen steht.
    $description:it-IT: Mostra il tipo di file (estensione, ad es. PNG) accanto al cursore quando si trova su un file in Esplora file, sul desktop o nelle finestre di dialogo dei file.
    $description:es-ES: Muestra el tipo de archivo (extensión, p. ej. PNG) junto al cursor cuando está sobre un archivo en el Explorador, el escritorio o los cuadros de diálogo de archivos.
  - CapsLockBadge: false
    $name: Caps Lock badge
    $name:pt-PT: Aviso de Caps Lock
    $name:pt-BR: Aviso de Caps Lock
    $name:fr-FR: Indicateur Verr. Maj
    $name:de-DE: Feststelltaste-Anzeige
    $name:it-IT: Indicatore Bloc Maiusc
    $name:es-ES: Aviso de Bloq Mayús
    $description: Shows a small CAPS badge next to the cursor while Caps Lock is on.
    $description:pt-PT: Mostra um pequeno aviso CAPS junto ao cursor enquanto o Caps Lock estiver ligado.
    $description:pt-BR: Mostra um pequeno aviso CAPS junto ao cursor enquanto o Caps Lock estiver ligado.
    $description:fr-FR: Affiche un petit badge CAPS près du curseur quand Verr. Maj est activé.
    $description:de-DE: Zeigt ein kleines CAPS-Symbol neben dem Cursor, solange die Feststelltaste aktiv ist.
    $description:it-IT: Mostra un piccolo badge CAPS accanto al cursore finché Bloc Maiusc è attivo.
    $description:es-ES: Muestra una pequeña insignia CAPS junto al cursor mientras Bloq Mayús está activado.
  - ShakeToFind: false
    $name: Shake to find
    $name:pt-PT: Abanar para encontrar
    $name:pt-BR: Balançar para encontrar
    $name:fr-FR: Secouer pour retrouver
    $name:de-DE: Schütteln zum Finden
    $name:it-IT: Scuoti per trovare
    $name:es-ES: Agitar para encontrar
    $description: Shaking the mouse quickly back and forth briefly enlarges the pointer with pulse rings so it is easy to find.
    $description:pt-PT: Abanar o rato rapidamente de um lado para o outro aumenta brevemente o ponteiro com anéis de pulso para o encontrar facilmente.
    $description:pt-BR: Balançar o mouse rapidamente de um lado para o outro aumenta brevemente o ponteiro com anéis de pulso para encontrá-lo facilmente.
    $description:fr-FR: Secouer rapidement la souris agrandit brièvement le pointeur avec des anneaux d'impulsion pour le retrouver facilement.
    $description:de-DE: Schnelles Hin- und Herbewegen der Maus vergrößert den Zeiger kurz mit Impulsringen, damit er leicht zu finden ist.
    $description:it-IT: Agitare rapidamente il mouse ingrandisce per un attimo il puntatore con anelli di impulso per ritrovarlo facilmente.
    $description:es-ES: Mover el ratón rápidamente de un lado a otro agranda brevemente el puntero con anillos de pulso para localizarlo con facilidad.
  $name: Smart cursor helpers
  $name:pt-PT: Ajudas inteligentes do cursor
  $name:pt-BR: Ajudas inteligentes do cursor
  $name:fr-FR: Aides intelligentes du curseur
  $name:de-DE: Intelligente Cursor-Helfer
  $name:it-IT: Aiuti intelligenti del cursore
  $name:es-ES: Ayudas inteligentes del cursor
- info:
  - KeysBadge: false
    $name: Held keys badge
    $name:pt-PT: Aviso de teclas premidas
    $name:pt-BR: Aviso de teclas pressionadas
    $name:fr-FR: Touches maintenues
    $name:de-DE: Gedrückte Tasten
    $name:it-IT: Tasti premuti
    $name:es-ES: Teclas pulsadas
    $description: Shows Ctrl, Shift, Alt or Win next to the cursor while you hold them for a moment.
    $description:pt-PT: Mostra Ctrl, Shift, Alt ou Win junto ao cursor enquanto as manténs premidas por instantes.
    $description:pt-BR: Mostra Ctrl, Shift, Alt ou Win junto ao cursor enquanto você as mantém pressionadas por instantes.
    $description:fr-FR: Affiche Ctrl, Maj, Alt ou Win près du curseur tant que vous les maintenez un instant.
    $description:de-DE: Zeigt Strg, Umschalt, Alt oder Win neben dem Cursor, solange sie kurz gehalten werden.
    $description:it-IT: Mostra Ctrl, Maiusc, Alt o Win accanto al cursore finché li tieni premuti per un attimo.
    $description:es-ES: Muestra Ctrl, Mayús, Alt o Win junto al cursor mientras las mantienes pulsadas un instante.
  - LayoutBadge: false
    $name: Keyboard layout badge
    $name:pt-PT: Aviso do idioma do teclado
    $name:pt-BR: Aviso do idioma do teclado
    $name:fr-FR: Langue du clavier
    $name:de-DE: Tastaturlayout-Anzeige
    $name:it-IT: Lingua della tastiera
    $name:es-ES: Idioma del teclado
    $description: Shows the keyboard language (PT, EN...) next to the cursor for a moment when it changes.
    $description:pt-PT: Mostra o idioma do teclado (PT, EN...) junto ao cursor por instantes quando muda.
    $description:pt-BR: Mostra o idioma do teclado (PT, EN...) junto ao cursor por instantes quando muda.
    $description:fr-FR: Affiche la langue du clavier (PT, EN...) près du curseur un instant quand elle change.
    $description:de-DE: Zeigt die Tastatursprache (PT, EN...) kurz neben dem Cursor, wenn sie wechselt.
    $description:it-IT: Mostra la lingua della tastiera (PT, EN...) accanto al cursore per un attimo quando cambia.
    $description:es-ES: Muestra el idioma del teclado (PT, EN...) junto al cursor un instante cuando cambia.
  - DragBadge: false
    $name: Drag operation badge
    $name:pt-PT: Aviso de copiar/mover ao arrastar
    $name:pt-BR: Aviso de copiar/mover ao arrastar
    $name:fr-FR: Opération de glisser
    $name:de-DE: Ziehen-Aktion
    $name:it-IT: Operazione di trascinamento
    $name:es-ES: Operación de arrastre
    $description: While dragging files, shows Dragging, or Copy (Ctrl), Move (Shift) or Link (Alt) while a key is held.
    $description:pt-PT: Ao arrastar ficheiros, mostra A arrastar, ou Copiar (Ctrl), Mover (Shift) ou Atalho (Alt) com a tecla premida.
    $description:pt-BR: Ao arrastar arquivos, mostra Arrastando, ou Copiar (Ctrl), Mover (Shift) ou Atalho (Alt) com a tecla pressionada.
    $description:fr-FR: Pendant le glissement de fichiers, affiche Glissement, ou Copier (Ctrl), Déplacer (Maj) ou Lien (Alt) tant que la touche est enfoncée.
    $description:de-DE: "Beim Ziehen von Dateien: Ziehen, oder mit gedrückter Taste Kopieren (Strg), Verschieben (Umschalt) oder Verknüpfen (Alt)."
    $description:it-IT: Durante il trascinamento dei file mostra Trascinamento, oppure Copia (Ctrl), Sposta (Maiusc) o Collega (Alt) con il tasto premuto.
    $description:es-ES: Al arrastrar archivos muestra Arrastrando, o Copiar (Ctrl), Mover (Mayús) o Vincular (Alt) con la tecla pulsada.
  - HungBadge: false
    $name: Not responding warning
    $name:pt-PT: Aviso de programa sem resposta
    $name:pt-BR: Aviso de programa sem resposta
    $name:fr-FR: Alerte de programme bloqué
    $name:de-DE: Warnung bei hängendem Programm
    $name:it-IT: Avviso programma bloccato
    $name:es-ES: Aviso de programa sin respuesta
    $description: Warns when the window under the cursor is frozen, before you click it.
    $description:pt-PT: Avisa quando a janela debaixo do cursor está bloqueada, antes de clicares nela.
    $description:pt-BR: Avisa quando a janela sob o cursor está travada, antes de você clicar nela.
    $description:fr-FR: Avertit quand la fenêtre sous le curseur est figée, avant de cliquer dessus.
    $description:de-DE: Warnt, wenn das Fenster unter dem Cursor eingefroren ist, bevor Sie klicken.
    $description:it-IT: Avvisa quando la finestra sotto il cursore è bloccata, prima di fare clic.
    $description:es-ES: Avisa cuando la ventana bajo el cursor está congelada, antes de hacer clic.
  - ResizeBadge: false
    $name: Window size while resizing
    $name:pt-PT: Tamanho da janela ao redimensionar
    $name:pt-BR: Tamanho da janela ao redimensionar
    $name:fr-FR: Taille de la fenêtre au redimensionnement
    $name:de-DE: Fenstergröße beim Ändern
    $name:it-IT: Dimensione finestra durante il ridimensionamento
    $name:es-ES: Tamaño de la ventana al redimensionar
    $description: Shows the width and height in pixels while you resize a window.
    $description:pt-PT: Mostra a largura e a altura em pixéis enquanto redimensionas uma janela.
    $description:pt-BR: Mostra a largura e a altura em pixels enquanto você redimensiona uma janela.
    $description:fr-FR: Affiche la largeur et la hauteur en pixels pendant le redimensionnement.
    $description:de-DE: Zeigt Breite und Höhe in Pixeln, während Sie ein Fenster in der Größe ändern.
    $description:it-IT: Mostra larghezza e altezza in pixel mentre ridimensioni una finestra.
    $description:es-ES: Muestra el ancho y el alto en píxeles mientras redimensionas una ventana.
  - ClickBadge: false
    $name: Click counter
    $name:pt-PT: Contador de cliques
    $name:pt-BR: Contador de cliques
    $name:fr-FR: Compteur de clics
    $name:de-DE: Klickzähler
    $name:it-IT: Contatore di clic
    $name:es-ES: Contador de clics
    $description: Shows x2, x3, x4... on repeated clicks.
    $description:pt-PT: Mostra x2, x3, x4... nos cliques repetidos.
    $description:pt-BR: Mostra x2, x3, x4... nos cliques repetidos.
    $description:fr-FR: Affiche x2, x3, x4... pour les clics répétés.
    $description:de-DE: Zeigt x2, x3, x4... bei wiederholten Klicks.
    $description:it-IT: Mostra x2, x3, x4... per clic ripetuti.
    $description:es-ES: Muestra x2, x3, x4... en clics repetidos.
  - MonitorBadge: false
    $name: Monitor badge
    $name:pt-PT: Aviso do ecrã
    $name:pt-BR: Aviso do monitor
    $name:fr-FR: Indicateur d'écran
    $name:de-DE: Monitoranzeige
    $name:it-IT: Indicatore del monitor
    $name:es-ES: Indicador de monitor
    $description: Shows the monitor number and resolution when the cursor moves to another monitor.
    $description:pt-PT: Mostra o número e a resolução do ecrã quando o cursor passa para outro ecrã.
    $description:pt-BR: Mostra o número e a resolução do monitor quando o cursor passa para outro monitor.
    $description:fr-FR: Affiche le numéro et la résolution de l'écran quand le curseur passe à un autre écran.
    $description:de-DE: Zeigt Nummer und Auflösung des Monitors, wenn der Cursor auf einen anderen Monitor wechselt.
    $description:it-IT: Mostra numero e risoluzione del monitor quando il cursore passa a un altro monitor.
    $description:es-ES: Muestra el número y la resolución del monitor cuando el cursor pasa a otro monitor.
  - AppInfoBadge: false
    $name: App and control info (Ctrl+Shift)
    $name:pt-PT: Informação da app e do controlo (Ctrl+Shift)
    $name:pt-BR: Informação do app e do controle (Ctrl+Shift)
    $name:fr-FR: Infos app et contrôle (Ctrl+Maj)
    $name:de-DE: App- und Steuerelement-Info (Strg+Umschalt)
    $name:it-IT: Info app e controllo (Ctrl+Maiusc)
    $name:es-ES: Info de app y control (Ctrl+Mayús)
    $description: Hold Ctrl+Shift to see the program and the kind of control (button, link, text box...) under the cursor.
    $description:pt-PT: Mantém Ctrl+Shift para ver o programa e o tipo de controlo (botão, ligação, caixa de texto...) debaixo do cursor.
    $description:pt-BR: Mantenha Ctrl+Shift para ver o programa e o tipo de controle (botão, link, caixa de texto...) sob o cursor.
    $description:fr-FR: Maintenez Ctrl+Maj pour voir le programme et le type de contrôle (bouton, lien, zone de texte...) sous le curseur.
    $description:de-DE: Halten Sie Strg+Umschalt, um Programm und Steuerelementtyp (Schaltfläche, Link, Textfeld...) unter dem Cursor zu sehen.
    $description:it-IT: Tieni premuto Ctrl+Maiusc per vedere il programma e il tipo di controllo (pulsante, link, casella di testo...) sotto il cursore.
    $description:es-ES: Mantén Ctrl+Mayús para ver el programa y el tipo de control (botón, enlace, cuadro de texto...) bajo el cursor.
  - ColorPicker: false
    $name: Color picker (Ctrl+Alt)
    $name:pt-PT: Conta-gotas de cor (Ctrl+Alt)
    $name:pt-BR: Conta-gotas de cor (Ctrl+Alt)
    $name:fr-FR: Pipette de couleur (Ctrl+Alt)
    $name:de-DE: Farbpipette (Strg+Alt)
    $name:it-IT: Contagocce colore (Ctrl+Alt)
    $name:es-ES: Cuentagotas de color (Ctrl+Alt)
    $description: "Hold Ctrl+Alt to see the color under the cursor as #RRGGBB; the color is copied to the clipboard when you release the keys."
    $description:pt-PT: "Mantém Ctrl+Alt para ver a cor debaixo do cursor como #RRGGBB; ao largares as teclas a cor é copiada para a área de transferência."
    $description:pt-BR: "Mantenha Ctrl+Alt para ver a cor sob o cursor como #RRGGBB; ao soltar as teclas a cor é copiada para a área de transferência."
    $description:fr-FR: "Maintenez Ctrl+Alt pour voir la couleur sous le curseur en #RRGGBB ; la couleur est copiée dans le presse-papiers au relâchement des touches."
    $description:de-DE: "Halten Sie Strg+Alt, um die Farbe unter dem Cursor als #RRGGBB zu sehen; beim Loslassen der Tasten wird sie in die Zwischenablage kopiert."
    $description:it-IT: "Tieni premuto Ctrl+Alt per vedere il colore sotto il cursore come #RRGGBB; al rilascio dei tasti il colore viene copiato negli appunti."
    $description:es-ES: "Mantén Ctrl+Alt para ver el color bajo el cursor como #RRGGBB; al soltar las teclas el color se copia al portapapeles."
  - QuickInfo: false
    $name: Quick info (Ctrl+Shift+Alt)
    $name:pt-PT: Informação rápida (Ctrl+Shift+Alt)
    $name:pt-BR: Informação rápida (Ctrl+Shift+Alt)
    $name:fr-FR: Infos rapides (Ctrl+Maj+Alt)
    $name:de-DE: Schnellinfo (Strg+Umschalt+Alt)
    $name:it-IT: Info rapide (Ctrl+Maiusc+Alt)
    $name:es-ES: Información rápida (Ctrl+Mayús+Alt)
    $description: Hold Ctrl+Shift+Alt to see the time, date and battery level next to the cursor.
    $description:pt-PT: Mantém Ctrl+Shift+Alt para ver a hora, a data e a bateria junto ao cursor.
    $description:pt-BR: Mantenha Ctrl+Shift+Alt para ver a hora, a data e a bateria junto ao cursor.
    $description:fr-FR: Maintenez Ctrl+Maj+Alt pour voir l'heure, la date et la batterie près du curseur.
    $description:de-DE: Halten Sie Strg+Umschalt+Alt, um Uhrzeit, Datum und Akkustand neben dem Cursor zu sehen.
    $description:it-IT: Tieni premuto Ctrl+Maiusc+Alt per vedere ora, data e batteria accanto al cursore.
    $description:es-ES: Mantén Ctrl+Mayús+Alt para ver la hora, la fecha y la batería junto al cursor.
  - ClipboardBadge: false
    $name: Shortcut feedback (copy, cut, paste...)
    $name:pt-PT: Confirmação de atalhos (copiar, cortar, colar...)
    $name:pt-BR: Confirmação de atalhos (copiar, recortar, colar...)
    $name:fr-FR: Retour des raccourcis (copier, couper, coller...)
    $name:de-DE: Rückmeldung zu Tastenkürzeln (Kopieren, Ausschneiden, Einfügen...)
    $name:it-IT: Conferma delle scorciatoie (copia, taglia, incolla...)
    $name:es-ES: Confirmación de atajos (copiar, cortar, pegar...)
    $description: Shows Copied, Cut, Pasted, Undo, Redo or Saved next to the cursor after Ctrl+C, X, V, Z, Y or S. Copy and Cut only appear when the clipboard really changed; the others show the key that was pressed. Also shows the action for Select all, Find, Print, New, Open, Close, Bold, Italic, Underline, Refresh, screenshots, Alt+F4 and Win+D.
    $description:pt-PT: Mostra Copiado, Cortado, Colado, Anular, Refazer ou Guardado junto ao cursor após Ctrl+C, X, V, Z, Y ou S. Copiado e Cortado só aparecem se a área de transferência mudou mesmo; os outros mostram a tecla que foi premida.
    $description:pt-BR: Mostra Copiado, Recortado, Colado, Desfazer, Refazer ou Salvo junto ao cursor após Ctrl+C, X, V, Z, Y ou S. Copiado e Recortado só aparecem se a área de transferência mudou de fato; os outros mostram a tecla pressionada.
    $description:fr-FR: Affiche Copié, Coupé, Collé, Annuler, Rétablir ou Enregistré près du curseur après Ctrl+C, X, V, Z, Y ou S. Copié et Coupé n'apparaissent que si le presse-papiers a vraiment changé ; les autres reflètent la touche pressée.
    $description:de-DE: Zeigt Kopiert, Ausgeschnitten, Eingefügt, Rückgängig, Wiederholen oder Gespeichert neben dem Cursor nach Strg+C, X, V, Z, Y oder S. Kopiert und Ausgeschnitten erscheinen nur, wenn sich die Zwischenablage wirklich geändert hat; die anderen zeigen die gedrückte Taste.
    $description:it-IT: Mostra Copiato, Tagliato, Incollato, Annulla, Ripeti o Salvato accanto al cursore dopo Ctrl+C, X, V, Z, Y o S. Copiato e Tagliato compaiono solo se gli appunti sono davvero cambiati; gli altri mostrano il tasto premuto.
    $description:es-ES: Muestra Copiado, Cortado, Pegado, Deshacer, Rehacer o Guardado junto al cursor tras Ctrl+C, X, V, Z, Y o S. Copiado y Cortado solo aparecen si el portapapeles cambió de verdad; los demás muestran la tecla pulsada.
  - FileOpBadge: false
    $name: File operations (progress and result)
    $name:pt-PT: Operações com ficheiros (progresso e resultado)
    $name:pt-BR: Operações com arquivos (progresso e resultado)
    $name:fr-FR: Opérations sur fichiers (progression et résultat)
    $name:de-DE: Dateivorgänge (Fortschritt und Ergebnis)
    $name:it-IT: Operazioni sui file (avanzamento e risultato)
    $name:es-ES: Operaciones con archivos (progreso y resultado)
    $description: Shows the progress of long Explorer copy, move or delete operations in the background, a Done message at the end, and Copied, Moved or Linked after you drop files.
    $description:pt-PT: Mostra o progresso de operações longas de copiar, mover ou apagar do Explorador em segundo plano, uma mensagem de Concluído no fim, e Copiado, Movido ou Atalho criado depois de largares ficheiros.
    $description:pt-BR: Mostra o progresso de operações longas de copiar, mover ou excluir do Explorador em segundo plano, uma mensagem de Concluído no fim, e Copiado, Movido ou Atalho criado depois de soltar arquivos.
    $description:fr-FR: Affiche la progression des longues opérations de copie, déplacement ou suppression de l'Explorateur en arrière-plan, un message Terminé à la fin, et Copié, Déplacé ou Lien créé après un dépôt de fichiers.
    $description:de-DE: Zeigt den Fortschritt langer Explorer-Vorgänge (Kopieren, Verschieben, Löschen) im Hintergrund, am Ende Fertig, und nach dem Ablegen von Dateien Kopiert, Verschoben oder Verknüpft.
    $description:it-IT: Mostra l'avanzamento delle operazioni lunghe di copia, spostamento o eliminazione di Esplora file in background, un messaggio Fatto alla fine, e Copiato, Spostato o Collegato dopo il rilascio dei file.
    $description:es-ES: Muestra el progreso de las operaciones largas de copiar, mover o eliminar del Explorador en segundo plano, un mensaje Hecho al final, y Copiado, Movido o Vinculado al soltar archivos.
  - DriveBadge: false
    $name: Drive connected / removed
    $name:pt-PT: Unidade ligada / removida
    $name:pt-BR: Unidade conectada / removida
    $name:fr-FR: Lecteur connecté / retiré
    $name:de-DE: Laufwerk verbunden / entfernt
    $name:it-IT: Unità collegata / rimossa
    $name:es-ES: Unidad conectada / extraída
    $description: Shows a message next to the cursor when a USB drive or other drive is connected or removed.
    $description:pt-PT: Mostra uma mensagem junto ao cursor quando uma pen USB ou outra unidade é ligada ou removida.
    $description:pt-BR: Mostra uma mensagem junto ao cursor quando um pen drive ou outra unidade é conectada ou removida.
    $description:fr-FR: Affiche un message près du curseur quand une clé USB ou un autre lecteur est connecté ou retiré.
    $description:de-DE: Zeigt neben dem Cursor eine Meldung, wenn ein USB-Stick oder ein anderes Laufwerk verbunden oder entfernt wird.
    $description:it-IT: Mostra un messaggio accanto al cursore quando una chiavetta USB o un'altra unità viene collegata o rimossa.
    $description:es-ES: Muestra un mensaje junto al cursor cuando se conecta o se extrae una unidad USB u otra unidad.
  - PowerBadge: false
    $name: Charger and low battery
    $name:pt-PT: Carregador e bateria fraca
    $name:pt-BR: Carregador e bateria fraca
    $name:fr-FR: Chargeur et batterie faible
    $name:de-DE: Ladegerät und Akku schwach
    $name:it-IT: Caricabatterie e batteria scarica
    $name:es-ES: Cargador y batería baja
    $description: Shows a message when the charger is connected or removed and when the battery drops to 20% and 10%.
    $description:pt-PT: Mostra uma mensagem quando o carregador é ligado ou desligado e quando a bateria desce para 20% e 10%.
    $description:pt-BR: Mostra uma mensagem quando o carregador é conectado ou desconectado e quando a bateria cai para 20% e 10%.
    $description:fr-FR: Affiche un message quand le chargeur est branché ou débranché et quand la batterie descend à 20 % et 10 %.
    $description:de-DE: Zeigt eine Meldung, wenn das Ladegerät verbunden oder getrennt wird und wenn der Akku auf 20 % und 10 % fällt.
    $description:it-IT: Mostra un messaggio quando il caricabatterie viene collegato o scollegato e quando la batteria scende al 20% e al 10%.
    $description:es-ES: Muestra un mensaje cuando se conecta o desconecta el cargador y cuando la batería baja al 20 % y al 10 %.
  - NetworkBadge: false
    $name: Network connected / disconnected
    $name:pt-PT: Rede ligada / desligada
    $name:pt-BR: Rede conectada / desconectada
    $name:fr-FR: Réseau connecté / déconnecté
    $name:de-DE: Netzwerk verbunden / getrennt
    $name:it-IT: Rete connessa / disconnessa
    $name:es-ES: Red conectada / desconectada
    $description: Shows a message when the network connection is lost or restored.
    $description:pt-PT: Mostra uma mensagem quando a ligação à rede se perde ou é reposta.
    $description:pt-BR: Mostra uma mensagem quando a conexão de rede é perdida ou restabelecida.
    $description:fr-FR: Affiche un message quand la connexion réseau est perdue ou rétablie.
    $description:de-DE: Zeigt eine Meldung, wenn die Netzwerkverbindung verloren geht oder wiederhergestellt wird.
    $description:it-IT: Mostra un messaggio quando la connessione di rete si perde o viene ripristinata.
    $description:es-ES: Muestra un mensaje cuando se pierde o se restablece la conexión de red.
  - NotificationBadge: false
    $name: New notification
    $name:pt-PT: Nova notificação
    $name:pt-BR: Nova notificação
    $name:fr-FR: Nouvelle notification
    $name:de-DE: Neue Benachrichtigung
    $name:it-IT: Nuova notifica
    $name:es-ES: Nueva notificación
    $description: Shows a short message next to the cursor when a Windows notification pops up. Detection depends on the Windows build and may not work everywhere.
    $description:pt-PT: Mostra uma mensagem curta junto ao cursor quando surge uma notificação do Windows. A deteção depende da versão do Windows e pode não funcionar em todo o lado.
    $description:pt-BR: Mostra uma mensagem curta junto ao cursor quando surge uma notificação do Windows. A detecção depende da versão do Windows e pode não funcionar em todo lugar.
    $description:fr-FR: Affiche un court message près du curseur quand une notification Windows apparaît. La détection dépend de la version de Windows et peut ne pas fonctionner partout.
    $description:de-DE: Zeigt eine kurze Meldung neben dem Cursor, wenn eine Windows-Benachrichtigung erscheint. Die Erkennung hängt von der Windows-Version ab und funktioniert eventuell nicht überall.
    $description:it-IT: Mostra un breve messaggio accanto al cursore quando compare una notifica di Windows. Il rilevamento dipende dalla versione di Windows e potrebbe non funzionare ovunque.
    $description:es-ES: Muestra un mensaje breve junto al cursor cuando aparece una notificación de Windows. La detección depende de la versión de Windows y puede no funcionar en todas partes.
  - PrivacyBadge: false
    $name: Microphone / camera in use
    $name:pt-PT: Microfone / câmara em uso
    $name:pt-BR: Microfone / câmera em uso
    $name:fr-FR: Microphone / caméra utilisés
    $name:de-DE: Mikrofon / Kamera aktiv
    $name:it-IT: Microfono / fotocamera in uso
    $name:es-ES: Micrófono / cámara en uso
    $description: Shows a notice next to the cursor while an app is using the microphone or the camera.
    $description:pt-PT: Mostra um aviso junto ao cursor enquanto uma app usa o microfone ou a câmara.
    $description:pt-BR: Mostra um aviso junto ao cursor enquanto um app usa o microfone ou a câmera.
    $description:fr-FR: Affiche un avis près du curseur tant qu'une application utilise le microphone ou la caméra.
    $description:de-DE: Zeigt einen Hinweis neben dem Cursor, solange eine App das Mikrofon oder die Kamera nutzt.
    $description:it-IT: Mostra un avviso accanto al cursore finché un'app usa il microfono o la fotocamera.
    $description:es-ES: Muestra un aviso junto al cursor mientras una app usa el micrófono o la cámara.
  - VolumeBadge: false
    $name: Volume and mute changes
    $name:pt-PT: Alterações de volume e silêncio
    $name:pt-BR: Alterações de volume e mudo
    $name:fr-FR: Changements de volume et muet
    $name:de-DE: Lautstärke- und Stummschaltungsänderungen
    $name:it-IT: Modifiche di volume e muto
    $name:es-ES: Cambios de volumen y silencio
    $description: Shows the new volume level or Muted next to the cursor when you change it.
    $description:pt-PT: Mostra o novo nível de volume ou Sem som junto ao cursor quando o alteras.
    $description:pt-BR: Mostra o novo nível de volume ou Sem som junto ao cursor quando você o altera.
    $description:fr-FR: Affiche le nouveau volume ou Muet près du curseur quand vous le changez.
    $description:de-DE: Zeigt die neue Lautstärke oder Stumm neben dem Cursor, wenn Sie sie ändern.
    $description:it-IT: Mostra il nuovo volume o Audio disattivato accanto al cursore quando lo cambi.
    $description:es-ES: Muestra el nuevo volumen o Silenciado junto al cursor cuando lo cambias.
  - FocusMinutes: 25
    $name: Focus timer length (minutes)
    $name:pt-PT: Duração do temporizador de foco (minutos)
    $name:pt-BR: Duração do temporizador de foco (minutos)
    $name:fr-FR: Durée du minuteur de concentration (minutes)
    $name:de-DE: Dauer des Fokus-Timers (Minuten)
    $name:it-IT: Durata del timer di concentrazione (minuti)
    $name:es-ES: Duración del temporizador de concentración (minutos)
    $description: Start the timer from the tray icon menu. Hold Ctrl+Shift+Alt to see the time left; a message appears when it ends.
    $description:pt-PT: Inicia o temporizador no menu do ícone da bandeja. Mantém Ctrl+Shift+Alt para ver o tempo restante; aparece uma mensagem no fim.
    $description:pt-BR: Inicie o temporizador no menu do ícone da bandeja. Mantenha Ctrl+Shift+Alt para ver o tempo restante; aparece uma mensagem no fim.
    $description:fr-FR: Lancez le minuteur depuis le menu de l'icône de la zone de notification. Maintenez Ctrl+Maj+Alt pour voir le temps restant ; un message apparaît à la fin.
    $description:de-DE: Starten Sie den Timer im Menü des Tray-Symbols. Mit Strg+Umschalt+Alt sehen Sie die Restzeit; am Ende erscheint eine Meldung.
    $description:it-IT: Avvia il timer dal menu dell'icona nella barra. Tieni premuto Ctrl+Maiusc+Alt per vedere il tempo rimasto; alla fine compare un messaggio.
    $description:es-ES: Inicia el temporizador desde el menú del icono de la bandeja. Mantén Ctrl+Mayús+Alt para ver el tiempo restante; al final aparece un mensaje.
    #! $min: 5
    #! $max: 120
    #! $format: slider
  $name: Info badges
  $name:pt-PT: Avisos de informação
  $name:pt-BR: Avisos de informação
  $name:fr-FR: Badges d'information
  $name:de-DE: Info-Anzeigen
  $name:it-IT: Badge informativi
  $name:es-ES: Insignias de información
- seasons:
  - SeasonTheme: off
    $name: Seasonal / festive theme
    $name:pt-PT: Tema sazonal / festivo
    $name:pt-BR: Tema sazonal / festivo
    $name:fr-FR: Thème saisonnier / festif
    $name:de-DE: Jahreszeiten-/Festtagsthema
    $name:it-IT: Tema stagionale / festivo
    $name:es-ES: Tema estacional / festivo
    $description: Changes the colors, trail and click animation to match a season or holiday. "Automatic" picks the theme from today's date. Also available in the tray menu.
    $description:pt-PT: Muda as cores, o rasto e a animação de clique para combinar com uma estação ou festividade. "Automático" escolhe o tema pela data de hoje. Também disponível no menu da bandeja.
    $description:pt-BR: Muda as cores, o rastro e a animação de clique para combinar com uma estação ou festividade. "Automático" escolhe o tema pela data de hoje. Também disponível no menu da bandeja.
    $description:fr-FR: Adapte les couleurs, la traînée et l'animation de clic à une saison ou une fête. « Automatique » choisit le thème selon la date du jour. Aussi disponible dans le menu de la zone de notification.
    $description:de-DE: Passt Farben, Spur und Klickanimation an eine Jahreszeit oder ein Fest an. „Automatisch" wählt das Thema nach dem heutigen Datum. Auch im Tray-Menü verfügbar.
    $description:it-IT: Adatta colori, scia e animazione del clic a una stagione o a una festività. "Automatico" sceglie il tema in base alla data odierna. Disponibile anche nel menu della barra.
    $description:es-ES: Adapta los colores, el rastro y la animación de clic a una estación o festividad. "Automático" elige el tema según la fecha de hoy. También disponible en el menú de la bandeja.
    $options:
    - off: Off
    - auto: Automatic (by date)
    - spring: Spring
    - summer: Summer
    - autumn: Autumn
    - winter: Winter
    - newyear: New Year
    - valentine: Valentine's Day
    - carnival: Carnival
    - easter: Easter
    - halloween: Halloween
    - christmas: Christmas
    $options:pt-PT:
    - off: Desativado
    - auto: Automático (pela data)
    - spring: Primavera
    - summer: Verão
    - autumn: Outono
    - winter: Inverno
    - newyear: Ano Novo
    - valentine: Dia dos Namorados
    - carnival: Carnaval
    - easter: Páscoa
    - halloween: Halloween
    - christmas: Natal
    $options:pt-BR:
    - off: Desativado
    - auto: Automático (pela data)
    - spring: Primavera
    - summer: Verão
    - autumn: Outono
    - winter: Inverno
    - newyear: Ano-Novo
    - valentine: Dia dos Namorados
    - carnival: Carnaval
    - easter: Páscoa
    - halloween: Halloween
    - christmas: Natal
    $options:fr-FR:
    - off: Désactivé
    - auto: Automatique (selon la date)
    - spring: Printemps
    - summer: Été
    - autumn: Automne
    - winter: Hiver
    - newyear: Nouvel An
    - valentine: Saint-Valentin
    - carnival: Carnaval
    - easter: Pâques
    - halloween: Halloween
    - christmas: Noël
    $options:de-DE:
    - off: Aus
    - auto: Automatisch (nach Datum)
    - spring: Frühling
    - summer: Sommer
    - autumn: Herbst
    - winter: Winter
    - newyear: Neujahr
    - valentine: Valentinstag
    - carnival: Karneval
    - easter: Ostern
    - halloween: Halloween
    - christmas: Weihnachten
    $options:it-IT:
    - off: Disattivato
    - auto: Automatico (in base alla data)
    - spring: Primavera
    - summer: Estate
    - autumn: Autunno
    - winter: Inverno
    - newyear: Capodanno
    - valentine: San Valentino
    - carnival: Carnevale
    - easter: Pasqua
    - halloween: Halloween
    - christmas: Natale
    $options:es-ES:
    - off: Desactivado
    - auto: Automático (según la fecha)
    - spring: Primavera
    - summer: Verano
    - autumn: Otoño
    - winter: Invierno
    - newyear: Año Nuevo
    - valentine: San Valentín
    - carnival: Carnaval
    - easter: Pascua
    - halloween: Halloween
    - christmas: Navidad
  - SeasonColors: true
    $name: Theme colors
    $name:pt-PT: Cores do tema
    $name:pt-BR: Cores do tema
    $name:fr-FR: Couleurs du thème
    $name:de-DE: Themenfarben
    $name:it-IT: Colori del tema
    $name:es-ES: Colores del tema
    $description: Use the theme palette instead of your chosen colors.
    $description:pt-PT: Usa a paleta do tema em vez das cores escolhidas.
    $description:pt-BR: Usa a paleta do tema em vez das cores escolhidas.
    $description:fr-FR: Utilise la palette du thème au lieu de vos couleurs.
    $description:de-DE: Verwendet die Themenpalette statt der gewählten Farben.
    $description:it-IT: Usa la tavolozza del tema invece dei colori scelti.
    $description:es-ES: Usa la paleta del tema en lugar de los colores elegidos.
  - SeasonTrail: true
    $name: Theme trail
    $name:pt-PT: Rasto do tema
    $name:pt-BR: Rastro do tema
    $name:fr-FR: Traînée du thème
    $name:de-DE: Themenspur
    $name:it-IT: Scia del tema
    $name:es-ES: Rastro del tema
    $description: Use the theme trail (leaves, snow, hearts, fireworks...) instead of your chosen trail style.
    $description:pt-PT: Usa o rasto do tema (folhas, neve, corações, fogo de artifício...) em vez do estilo escolhido.
    $description:pt-BR: Usa o rastro do tema (folhas, neve, corações, fogos de artifício...) em vez do estilo escolhido.
    $description:fr-FR: Utilise la traînée du thème (feuilles, neige, cœurs, feux d'artifice...) au lieu du style choisi.
    $description:de-DE: Verwendet die Themenspur (Blätter, Schnee, Herzen, Feuerwerk...) statt des gewählten Stils.
    $description:it-IT: Usa la scia del tema (foglie, neve, cuori, fuochi d'artificio...) invece dello stile scelto.
    $description:es-ES: Usa el rastro del tema (hojas, nieve, corazones, fuegos artificiales...) en lugar del estilo elegido.
  - SeasonClick: true
    $name: Theme click animation
    $name:pt-PT: Animação de clique do tema
    $name:pt-BR: Animação de clique do tema
    $name:fr-FR: Animation de clic du thème
    $name:de-DE: Themen-Klickanimation
    $name:it-IT: Animazione di clic del tema
    $name:es-ES: Animación de clic del tema
    $description: Use the theme click animation instead of your chosen one.
    $description:pt-PT: Usa a animação de clique do tema em vez da escolhida.
    $description:pt-BR: Usa a animação de clique do tema em vez da escolhida.
    $description:fr-FR: Utilise l'animation de clic du thème au lieu de la vôtre.
    $description:de-DE: Verwendet die Themen-Klickanimation statt der gewählten.
    $description:it-IT: Usa l'animazione di clic del tema invece di quella scelta.
    $description:es-ES: Usa la animación de clic del tema en lugar de la elegida.
  $name: Seasons & festive themes
  $name:pt-PT: Estações e temas festivos
  $name:pt-BR: Estações e temas festivos
  $name:fr-FR: Saisons et thèmes festifs
  $name:de-DE: Jahreszeiten und Festtagsthemen
  $name:it-IT: Stagioni e temi festivi
  $name:es-ES: Estaciones y temas festivos
- behavior:
  - NativeCursorOnPreviews: true
    $name: Native Cursor on Taskbar Previews
    $name:pt-PT: Cursor nativo nas pré-visualizações da barra de tarefas
    $name:pt-BR: Cursor nativo nas pré-visualizações da barra de tarefas
    $name:fr-FR: Curseur natif sur les aperçus de la barre des tâches
    $name:de-DE: Standardcursor bei Taskleisten-Vorschauen
    $name:it-IT: Cursore nativo sulle anteprime della barra delle applicazioni
    $name:es-ES: Cursor nativo en las vistas previas de la barra de tareas
    $description: Shows the regular Windows cursor while hovering taskbar and Alt+Tab previews, so the pointer never disappears there. The animated pointer returns as soon as you leave the preview. It also shows it over windows of apps running as administrator. (UAC prompts always show the regular cursor.)
    $description:pt-PT: Mostra o cursor normal do Windows ao passar sobre as pré-visualizações da barra de tarefas e do Alt+Tab, para que o ponteiro nunca desapareça. O ponteiro animado volta ao sair da pré-visualização. Também o mostra em janelas de apps executadas como administrador. (Os pedidos do UAC mostram sempre o cursor normal.)
    $description:pt-BR: Mostra o cursor normal do Windows ao passar sobre as pré-visualizações da barra de tarefas e do Alt+Tab, para que o ponteiro nunca desapareça. O ponteiro animado volta ao sair da pré-visualização. Também o mostra em janelas de apps executados como administrador. (Os pedidos do UAC mostram sempre o cursor normal.)
    $description:fr-FR: Affiche le curseur Windows normal au survol des aperçus de la barre des tâches et d'Alt+Tab, pour que le pointeur ne disparaisse jamais. Le pointeur animé revient dès que vous quittez l'aperçu. Il l'affiche aussi sur les fenêtres d'applications exécutées en administrateur. (Les invites UAC affichent toujours le curseur normal.)
    $description:de-DE: Zeigt den normalen Windows-Cursor über Vorschauen der Taskleiste und von Alt+Tab, damit der Zeiger dort nie verschwindet. Der animierte Zeiger kehrt zurück, sobald die Vorschau verlassen wird. Er erscheint auch über Fenstern von Apps mit Administratorrechten. (UAC-Abfragen zeigen immer den normalen Cursor.)
    $description:it-IT: Mostra il cursore normale di Windows sopra le anteprime della barra delle applicazioni e di Alt+Tab, così il puntatore non scompare mai. Il puntatore animato torna appena esci dall'anteprima. Lo mostra anche sulle finestre delle app eseguite come amministratore. (Le richieste UAC mostrano sempre il cursore normale.)
    $description:es-ES: Muestra el cursor normal de Windows sobre las vistas previas de la barra de tareas y de Alt+Tab, para que el puntero nunca desaparezca. El puntero animado vuelve al salir de la vista previa. También lo muestra sobre ventanas de apps ejecutadas como administrador. (Las solicitudes de UAC muestran siempre el cursor normal.)
  - PauseInFullscreen: true
    $name: Pause in Fullscreen Apps and Games
    $name:pt-PT: Pausar em jogos e aplicações em ecrã inteiro
    $name:pt-BR: Pausar em jogos e aplicativos em tela cheia
    $name:fr-FR: Pause dans les jeux et applications plein écran
    $name:de-DE: Bei Vollbild-Apps und Spielen pausieren
    $name:it-IT: Pausa nelle app e nei giochi a schermo intero
    $name:es-ES: Pausar en juegos y apps a pantalla completa
    $description: Hides trails and effects and gives the normal Windows cursor back while a fullscreen game or presentation is running. Saves performance and avoids conflicts with games.
    $description:pt-PT: Oculta rastos e efeitos e devolve o cursor normal do Windows enquanto um jogo ou apresentação em ecrã inteiro está a decorrer. Poupa desempenho e evita conflitos com jogos.
    $description:pt-BR: Oculta rastros e efeitos e devolve o cursor normal do Windows enquanto um jogo ou apresentação em tela cheia está em execução. Economiza desempenho e evita conflitos com jogos.
    $description:fr-FR: Masque les traînées et effets et rend le curseur Windows normal pendant un jeu ou une présentation en plein écran. Économise des ressources et évite les conflits avec les jeux.
    $description:de-DE: Blendet Spuren und Effekte aus und gibt den normalen Windows-Cursor zurück, solange ein Vollbildspiel oder eine Präsentation läuft. Spart Leistung und vermeidet Konflikte mit Spielen.
    $description:it-IT: Nasconde scie ed effetti e restituisce il cursore normale di Windows mentre è in esecuzione un gioco o una presentazione a schermo intero. Risparmia prestazioni ed evita conflitti con i giochi.
    $description:es-ES: Oculta rastros y efectos y devuelve el cursor normal de Windows mientras se ejecuta un juego o una presentación a pantalla completa. Ahorra rendimiento y evita conflictos con los juegos.

  $name: Behavior
  $name:pt-PT: Comportamento
  $name:pt-BR: Comportamento
  $name:fr-FR: Comportement
  $name:de-DE: Verhalten
  $name:it-IT: Comportamento
  $name:es-ES: Comportamiento
*/
// ==/WindhawkModSettings==

// ==WindhawkModReadme==
/*
# Aura Cursor - Trails & Click FX

![Aura Cursor demo: neon trails, click effects, drag badge and music reaction](https://raw.githubusercontent.com/amix4all/aura-cursor-fluid-trail/master/aura-cursor-fluid-trail/demo_cursor.gif)

*Português (Portugal) · Português (Brasil) · Français · Deutsch · Italiano · Español: see below.*

Neon trails, click effects and an animated pointer that always share the same colors. Everything is drawn on a transparent layer that never blocks your clicks.

### Main features

- **Trail:** 8 styles, from neon to snow, stars and hearts. It starts at the bottom of the pointer, so it does not cover the text you are pointing at; it can also start in the middle or at the tip.
- **Clicks:** 9 animations, with a separate choice for the left, middle and right buttons.
- **Animated pointer:** its shape follows what is under it (arrow, link, text, resize, busy and more). Choose the design, the fill and the size.
- **Colors:** 7 ready-made palettes, or your own three colors.

### Tray menu

- Right-click the tray icon to pause the effects or to change the palette, trail, clicks, pointer size, music reaction, seasonal theme and smart helpers.
- The menu follows the light or dark mode of Windows.
- These choices are remembered until you change the same option in the mod settings. One menu entry undoes them all.
- **Exit** closes the mod. If the icon does not appear, restart Explorer or sign out and back in.

### Optional extras (all off by default)

- **Music:** the pointer pulses with the sound, or its whole outline ripples like an audio spectrum.
- **Smart helpers:** file type label, copy/move badge while dragging, Caps Lock badge and shake to find the pointer.
- **Info badges:** pressed keys, keyboard language, volume, network, battery, notifications, color picker, focus timer and more.
- **Seasons:** 10 themes for the seasons and holidays, chosen by hand or by date.

### Good to know

- Over taskbar previews, fullscreen apps and administrator windows, your normal Windows cursor is shown.
- Cursors drawn by an app itself stay as that app draws them.
- Your Windows cursors come back when the mod is turned off.
- Music is analyzed in memory only. Nothing is recorded, stored or sent.

### Similar mods and credits

- Mouse Trail and Simple Cursor Trail draw trails behind the system cursor, and Mouse Cursor Themes replaces the cursor images. Aura Cursor joins a pointer that is always animated, trails and clicks in one palette.
- Some extras also exist as separate mods: Shake to Find Cursor, Language Cursor, Lock Keys Notifier and Color Picker / Eyedropper Tool.
- The tool process with a small window in Explorer follows the design of Simple Cursor Trail (MIT license).
- The idea of an animated cursor was inspired by [Galaxy Cursor](https://github.com/sebastianheder01/Galaxy-Cursor) by Sebastian Heder. All the artwork here is original.

---

## Português (Portugal)

Rastos neon, efeitos de clique e um ponteiro animado, sempre com as mesmas cores. Tudo é desenhado numa camada transparente que nunca bloqueia os cliques.

### Funções principais

- **Rasto:** 8 estilos, do neon à neve, às estrelas e aos corações. Começa na parte de baixo do ponteiro, para não tapar o texto para onde apontas; também pode começar no meio ou na ponta.
- **Cliques:** 9 animações, com escolha separada para os botões esquerdo, do meio e direito.
- **Ponteiro animado:** a forma muda com o que está por baixo (seta, ligação, texto, redimensionar, ocupado e outras). Escolhe o desenho, o preenchimento e o tamanho.
- **Cores:** 7 paletas prontas, ou três cores à tua escolha.

### Menu da bandeja

- Clica com o botão direito no ícone para pausar os efeitos ou mudar a paleta, o rasto, os cliques, o tamanho do ponteiro, a reação à música, o tema sazonal e as ajudas inteligentes.
- O menu segue o modo claro ou escuro do Windows.
- As escolhas ficam guardadas até mudares a mesma opção nas definições do mod. Uma entrada do menu anula-as todas.
- **Sair** fecha o mod. Se o ícone não aparecer, reinicia o Explorador ou termina e volta a iniciar a sessão.

### Extras opcionais (todos desligados de início)

- **Música:** o ponteiro pulsa com o som, ou todo o contorno ondula como um espetro de áudio.
- **Ajudas inteligentes:** etiqueta do tipo de ficheiro, aviso de copiar/mover ao arrastar, aviso de Caps Lock e abanar para encontrar o ponteiro.
- **Avisos de informação:** teclas premidas, idioma do teclado, volume, rede, bateria, notificações, seletor de cores, temporizador de foco e outros.
- **Estações:** 10 temas para as estações e festividades, escolhidos à mão ou pela data.

### Bom saber

- Nas pré-visualizações da barra de tarefas, em ecrã inteiro e nas janelas de administrador aparece o teu cursor normal do Windows.
- Os cursores desenhados por uma aplicação ficam como ela os desenha.
- Os teus cursores do Windows voltam quando desligas o mod.
- A música é analisada apenas na memória. Nada é gravado, guardado ou enviado.

### Mods parecidos e créditos

- O Mouse Trail e o Simple Cursor Trail desenham rastos atrás do cursor do sistema, e o Mouse Cursor Themes troca as imagens do cursor. O Aura Cursor junta um ponteiro sempre animado, rastos e cliques numa só paleta.
- Alguns extras também existem como mods separados: Shake to Find Cursor, Language Cursor, Lock Keys Notifier e Color Picker / Eyedropper Tool.
- O processo próprio com uma pequena janela no Explorador segue o desenho do Simple Cursor Trail (licença MIT).
- A ideia de um cursor animado foi inspirada no [Galaxy Cursor](https://github.com/sebastianheder01/Galaxy-Cursor), de Sebastian Heder. Todos os desenhos deste mod são originais.

---

## Português (Brasil)

Rastros neon, efeitos de clique e um ponteiro animado, sempre com as mesmas cores. Tudo é desenhado em uma camada transparente que nunca bloqueia os cliques.

### Recursos principais

- **Rastro:** 8 estilos, do neon à neve, às estrelas e aos corações. Começa na parte de baixo do ponteiro, para não cobrir o texto para onde você aponta; também pode começar no meio ou na ponta.
- **Cliques:** 9 animações, com escolha separada para os botões esquerdo, do meio e direito.
- **Ponteiro animado:** a forma muda com o que está embaixo (seta, link, texto, redimensionar, ocupado e outras). Escolha o desenho, o preenchimento e o tamanho.
- **Cores:** 7 paletas prontas, ou três cores à sua escolha.

### Menu da bandeja

- Clique com o botão direito no ícone para pausar os efeitos ou mudar a paleta, o rastro, os cliques, o tamanho do ponteiro, a reação à música, o tema sazonal e as ajudas inteligentes.
- O menu segue o modo claro ou escuro do Windows.
- As escolhas ficam guardadas até você mudar a mesma opção nas configurações do mod. Uma entrada do menu desfaz todas elas.
- **Sair** fecha o mod. Se o ícone não aparecer, reinicie o Explorer ou encerre e inicie a sessão.

### Extras opcionais (todos desligados por padrão)

- **Música:** o ponteiro pulsa com o som, ou todo o contorno ondula como um espectro de áudio.
- **Ajudas inteligentes:** etiqueta do tipo de arquivo, aviso de copiar/mover ao arrastar, aviso de Caps Lock e balançar para encontrar o ponteiro.
- **Avisos de informação:** teclas pressionadas, idioma do teclado, volume, rede, bateria, notificações, seletor de cores, temporizador de foco e outros.
- **Estações:** 10 temas para as estações e datas festivas, escolhidos à mão ou pela data.

### Bom saber

- Nas miniaturas da barra de tarefas, em tela cheia e nas janelas de administrador aparece o seu cursor normal do Windows.
- Os cursores desenhados por um aplicativo ficam como ele os desenha.
- Os seus cursores do Windows voltam quando o mod é desligado.
- A música é analisada apenas na memória. Nada é gravado, armazenado ou enviado.

### Mods parecidos e créditos

- O Mouse Trail e o Simple Cursor Trail desenham rastros atrás do cursor do sistema, e o Mouse Cursor Themes troca as imagens do cursor. O Aura Cursor reúne um ponteiro sempre animado, rastros e cliques em uma só paleta.
- Alguns extras também existem como mods separados: Shake to Find Cursor, Language Cursor, Lock Keys Notifier e Color Picker / Eyedropper Tool.
- O processo próprio com uma pequena janela no Explorer segue o projeto do Simple Cursor Trail (licença MIT).
- A ideia de um cursor animado foi inspirada no [Galaxy Cursor](https://github.com/sebastianheder01/Galaxy-Cursor), de Sebastian Heder. Todos os desenhos deste mod são originais.

---

## Français

Des traînées néon, des effets de clic et un pointeur animé, toujours aux mêmes couleurs. Tout est dessiné sur un calque transparent qui ne bloque jamais les clics.

### Fonctions principales

- **Traînée :** 8 styles, du néon à la neige, aux étoiles et aux cœurs. Elle part du bas du pointeur pour ne pas couvrir le texte visé ; elle peut aussi partir du milieu ou de la pointe.
- **Clics :** 9 animations, avec un choix séparé pour les boutons gauche, central et droit.
- **Pointeur animé :** sa forme suit ce qui se trouve dessous (flèche, lien, texte, redimensionnement, occupé, etc.). Choisissez le design, le remplissage et la taille.
- **Couleurs :** 7 palettes prêtes à l'emploi, ou trois couleurs de votre choix.

### Menu de la zone de notification

- Faites un clic droit sur l'icône pour suspendre les effets ou changer la palette, la traînée, les clics, la taille du pointeur, la réaction à la musique, le thème saisonnier et les aides intelligentes.
- Le menu suit le mode clair ou sombre de Windows.
- Ces choix sont conservés jusqu'à ce que vous changiez la même option dans les paramètres du mod. Une entrée du menu les annule tous.
- **Quitter** ferme le mod. Si l'icône n'apparaît pas, redémarrez l'Explorateur ou reconnectez-vous.

### Extras facultatifs (tous désactivés par défaut)

- **Musique :** le pointeur pulse avec le son, ou tout son contour ondule comme un spectre audio.
- **Aides intelligentes :** étiquette du type de fichier, badge copier/déplacer pendant le glissement, indicateur Verr. Maj et secousse pour retrouver le pointeur.
- **Badges d'information :** touches enfoncées, langue du clavier, volume, réseau, batterie, notifications, pipette à couleurs, minuteur de concentration, etc.
- **Saisons :** 10 thèmes pour les saisons et les fêtes, choisis à la main ou selon la date.

### Bon à savoir

- Sur les aperçus de la barre des tâches, en plein écran et sur les fenêtres administrateur, votre curseur Windows normal est affiché.
- Les curseurs dessinés par une application restent tels quels.
- Vos curseurs Windows reviennent quand le mod est désactivé.
- La musique est analysée uniquement en mémoire. Rien n'est enregistré, conservé ni envoyé.

### Mods similaires et crédits

- Mouse Trail et Simple Cursor Trail dessinent des traînées derrière le curseur du système, et Mouse Cursor Themes remplace les images du curseur. Aura Cursor réunit un pointeur toujours animé, des traînées et des clics dans une même palette.
- Certains extras existent aussi en mods séparés : Shake to Find Cursor, Language Cursor, Lock Keys Notifier et Color Picker / Eyedropper Tool.
- Le processus dédié avec une petite fenêtre dans l'Explorateur suit la conception de Simple Cursor Trail (licence MIT).
- L'idée d'un curseur animé est inspirée de [Galaxy Cursor](https://github.com/sebastianheder01/Galaxy-Cursor) de Sebastian Heder. Tous les dessins de ce mod sont originaux.

---

## Deutsch

Neonspuren, Klickeffekte und ein animierter Zeiger, immer in denselben Farben. Alles wird auf einer transparenten Ebene gezeichnet, die Klicks nie blockiert.

### Hauptfunktionen

- **Spur:** 8 Stile, von Neon bis Schnee, Sterne und Herzen. Sie beginnt unten am Zeiger und verdeckt so nicht den Text, auf den du zeigst; sie kann auch in der Mitte oder an der Spitze beginnen.
- **Klicks:** 9 Animationen, getrennt wählbar für linke, mittlere und rechte Taste.
- **Animierter Zeiger:** Die Form richtet sich nach dem, was darunter liegt (Pfeil, Link, Text, Größenänderung, Beschäftigt und mehr). Design, Füllung und Größe sind wählbar.
- **Farben:** 7 fertige Paletten oder drei eigene Farben.

### Tray-Menü

- Ein Rechtsklick auf das Symbol pausiert die Effekte oder ändert Palette, Spur, Klicks, Zeigergröße, Musikreaktion, Jahreszeiten-Thema und intelligente Helfer.
- Das Menü folgt dem hellen oder dunklen Modus von Windows.
- Diese Auswahl bleibt gespeichert, bis du dieselbe Option in den Mod-Einstellungen änderst. Ein Menüeintrag verwirft alle Änderungen.
- **Beenden** schließt das Mod. Falls das Symbol fehlt, starte den Explorer neu oder melde dich ab und wieder an.

### Optionale Extras (alle standardmäßig aus)

- **Musik:** Der Zeiger pulsiert mit dem Ton, oder seine ganze Kontur schwingt wie ein Audiospektrum.
- **Intelligente Helfer:** Dateityp-Beschriftung, Kopieren/Verschieben-Anzeige beim Ziehen, Feststelltaste-Anzeige und Schütteln zum Finden des Zeigers.
- **Info-Anzeigen:** gedrückte Tasten, Tastatursprache, Lautstärke, Netzwerk, Akku, Benachrichtigungen, Farbpipette, Fokus-Timer und mehr.
- **Jahreszeiten:** 10 Themen für Jahreszeiten und Feste, von Hand oder nach Datum gewählt.

### Gut zu wissen

- Über Taskleistenvorschauen, in Vollbild-Apps und über Administratorfenstern erscheint dein normaler Windows-Cursor.
- Cursor, die eine App selbst zeichnet, bleiben unverändert.
- Deine Windows-Cursor kehren zurück, wenn das Mod deaktiviert wird.
- Musik wird nur im Arbeitsspeicher analysiert. Nichts wird aufgenommen, gespeichert oder gesendet.

### Ähnliche Mods und Danksagung

- Mouse Trail und Simple Cursor Trail zeichnen Spuren hinter dem Systemcursor, und Mouse Cursor Themes ersetzt die Cursorbilder. Aura Cursor vereint einen ständig animierten Zeiger, Spuren und Klicks in einer Palette.
- Einige Extras gibt es auch als eigene Mods: Shake to Find Cursor, Language Cursor, Lock Keys Notifier und Color Picker / Eyedropper Tool.
- Der eigene Prozess mit einem kleinen Fenster im Explorer folgt dem Aufbau von Simple Cursor Trail (MIT-Lizenz).
- Die Idee eines animierten Cursors wurde von [Galaxy Cursor](https://github.com/sebastianheder01/Galaxy-Cursor) von Sebastian Heder inspiriert. Alle Zeichnungen in diesem Mod sind eigene Werke.

---

## Italiano

Scie neon, effetti di clic e un puntatore animato, sempre con gli stessi colori. Tutto è disegnato su un livello trasparente che non blocca mai i clic.

### Funzioni principali

- **Scia:** 8 stili, dal neon alla neve, alle stelle e ai cuori. Parte dalla zona bassa del puntatore, così non copre il testo indicato; può partire anche dal centro o dalla punta.
- **Clic:** 9 animazioni, con scelta separata per i pulsanti sinistro, centrale e destro.
- **Puntatore animato:** la forma segue ciò che si trova sotto (freccia, link, testo, ridimensionamento, occupato e altro). Scegli il design, il riempimento e la dimensione.
- **Colori:** 7 tavolozze pronte, o tre colori a tua scelta.

### Menu nell'area di notifica

- Fai clic destro sull'icona per mettere in pausa gli effetti o cambiare tavolozza, scia, clic, dimensione del puntatore, reazione alla musica, tema stagionale e aiuti intelligenti.
- Il menu segue la modalità chiara o scura di Windows.
- Queste scelte restano salvate finché non cambi la stessa opzione nelle impostazioni della mod. Una voce del menu le annulla tutte.
- **Esci** chiude la mod. Se l'icona non appare, riavvia Esplora file oppure disconnettiti e accedi di nuovo.

### Extra opzionali (tutti disattivati di default)

- **Musica:** il puntatore pulsa con il suono, oppure tutto il contorno ondeggia come uno spettro audio.
- **Aiuti intelligenti:** etichetta del tipo di file, avviso copia/sposta durante il trascinamento, indicatore Bloc Maiusc e scuotimento per trovare il puntatore.
- **Badge informativi:** tasti premuti, lingua della tastiera, volume, rete, batteria, notifiche, selettore di colori, timer di concentrazione e altro.
- **Stagioni:** 10 temi per stagioni e festività, scelti a mano o in base alla data.

### Buono a sapersi

- Sulle anteprime della barra delle applicazioni, a schermo intero e sulle finestre di amministratore appare il tuo normale cursore di Windows.
- I cursori disegnati da un'app restano come li disegna l'app.
- I tuoi cursori di Windows tornano quando la mod viene disattivata.
- La musica è analizzata solo in memoria. Nulla viene registrato, salvato o inviato.

### Mod simili e crediti

- Mouse Trail e Simple Cursor Trail disegnano scie dietro il cursore di sistema, e Mouse Cursor Themes sostituisce le immagini del cursore. Aura Cursor unisce un puntatore sempre animato, scie e clic in un'unica tavolozza.
- Alcuni extra esistono anche come mod separate: Shake to Find Cursor, Language Cursor, Lock Keys Notifier e Color Picker / Eyedropper Tool.
- Il processo dedicato con una piccola finestra in Esplora file segue la struttura di Simple Cursor Trail (licenza MIT).
- L'idea di un cursore animato è ispirata a [Galaxy Cursor](https://github.com/sebastianheder01/Galaxy-Cursor) di Sebastian Heder. Tutti i disegni di questa mod sono originali.

---

## Español

Rastros neón, efectos de clic y un puntero animado, siempre con los mismos colores. Todo se dibuja en una capa transparente que nunca bloquea los clics.

### Funciones principales

- **Rastro:** 8 estilos, del neón a la nieve, las estrellas y los corazones. Sale de la parte inferior del puntero para no tapar el texto al que apuntas; también puede salir del centro o de la punta.
- **Clics:** 9 animaciones, con elección separada para los botones izquierdo, central y derecho.
- **Puntero animado:** la forma cambia según lo que hay debajo (flecha, enlace, texto, redimensionar, ocupado y más). Elige el diseño, el relleno y el tamaño.
- **Colores:** 7 paletas listas, o tres colores a tu elección.

### Menú de la bandeja

- Haz clic derecho en el icono para pausar los efectos o cambiar la paleta, el rastro, los clics, el tamaño del puntero, la reacción a la música, el tema estacional y las ayudas inteligentes.
- El menú sigue el modo claro u oscuro de Windows.
- Estas elecciones se guardan hasta que cambies la misma opción en los ajustes del mod. Una entrada del menú las deshace todas.
- **Salir** cierra el mod. Si el icono no aparece, reinicia el Explorador o cierra e inicia sesión.

### Extras opcionales (todos desactivados por defecto)

- **Música:** el puntero late con el sonido, o todo su contorno ondula como un espectro de audio.
- **Ayudas inteligentes:** etiqueta del tipo de archivo, aviso de copiar/mover al arrastrar, aviso de Bloq Mayús y agitar para encontrar el puntero.
- **Insignias de información:** teclas pulsadas, idioma del teclado, volumen, red, batería, notificaciones, selector de color, temporizador de concentración y más.
- **Estaciones:** 10 temas para las estaciones y fiestas, elegidos a mano o según la fecha.

### Conviene saber

- En las vistas previas de la barra de tareas, a pantalla completa y en las ventanas de administrador aparece tu cursor normal de Windows.
- Los cursores que dibuja una aplicación se quedan como ella los dibuja.
- Tus cursores de Windows vuelven al desactivar el mod.
- La música se analiza solo en memoria. Nada se graba, se guarda ni se envía.

### Mods parecidos y créditos

- Mouse Trail y Simple Cursor Trail dibujan rastros detrás del cursor del sistema, y Mouse Cursor Themes sustituye las imágenes del cursor. Aura Cursor reúne un puntero siempre animado, rastros y clics en una sola paleta.
- Algunos extras también existen como mods separados: Shake to Find Cursor, Language Cursor, Lock Keys Notifier y Color Picker / Eyedropper Tool.
- El proceso propio con una pequeña ventana en el Explorador sigue el diseño de Simple Cursor Trail (licencia MIT).
- La idea de un cursor animado se inspiró en [Galaxy Cursor](https://github.com/sebastianheder01/Galaxy-Cursor), de Sebastian Heder. Todos los dibujos de este mod son originales.
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <tlhelp32.h>
#include <shellapi.h>
#include <dwmapi.h>
#include <dbt.h>
#include <winsock2.h>
#include <iphlpapi.h>
#include <mmsystem.h>
#include <mmreg.h>
#include <mmdeviceapi.h>
#include <uiautomationclient.h>
#include <windhawk_utils.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>

namespace {
constexpr wchar_t kWindowClass[] = L"WindhawkAuraCursorFluidTrail";
// Window created inside the shell Explorer process, in a higher window band,
// that the tool process draws into so the pointer can appear above the Start
// menu. It never draws anything by itself.
constexpr wchar_t kBandWindowClass[] = L"WindhawkAuraCursorFluidTrailBand";
constexpr UINT kMsgBandWatch = WM_APP + 4;
constexpr UINT_PTR kBandWatchTimerId = 1;
constexpr UINT_PTR kBandKeepTopTimerId = 2;
constexpr UINT kTrayMessage = WM_APP + 1;
constexpr UINT kRefreshCursorRolesMessage = WM_APP + 2;
constexpr UINT kApplyPointerMessage = WM_APP + 3;
constexpr UINT_PTR kTimerId = 1;
constexpr UINT kTrayIconId = 1;
constexpr UINT kMenuToggle = 2001;
constexpr UINT kMenuFocus = 2005;
constexpr UINT kMenuExit = 2002;
constexpr UINT kMenuReset = 2006;
constexpr UINT kMenuChoice = 0x4000;  // + 256 * TrayChoice + value
constexpr int kTimerIntervalMs = 16;
constexpr float kTrailSpacing = 6.0f;

enum ClickEffectStyle {
    kClickEffectInherit = -1,
    kClickEffectOff = 0,
    kClickEffectImpulse,
    kClickEffectOrbit,
    kClickEffectParticles,
    kClickEffectExplosion,
    kClickEffectFireworks,
    kClickEffectEnergy,
    kClickEffectShockwave,
    kClickEffectSupernova,
    kClickEffectRings,
};

enum TrailStyle {
    kTrailNeon = 0,
    kTrailSnow,
    kTrailFireworks,
    kTrailButterflies,
    kTrailStars,
    kTrailBubbles,
    kTrailLeaves,
    kTrailHearts,
};

enum TrailOrigin {
    kTrailOriginTip,
    kTrailOriginMiddle,
    kTrailOriginBottom,
};

enum CursorDesign {
    kCursorDesignGalaxy,
    kCursorDesignClassic,
};

enum TrayIconShape {
    kTrayIconTriangle,
    kTrayIconArrow,
};

enum PointerFill {
    kPointerFillClear,
    kPointerFillTint,
    kPointerFillDark,
};

enum CursorAddon {
    kCursorAddonNone,
    kCursorAddonGalaxy,
    kCursorAddonOrbital,
    kCursorAddonPulse,
};

enum CursorRole {
    kCursorUnknown,
    kCursorArrow,
    kCursorBusy,
    kCursorWorking,
    kCursorHelp,
    kCursorText,
    kCursorPrecision,
    kCursorAlternate,
    kCursorMove,
    kCursorResizeAll,
    kCursorIcon,
    kCursorResizeHorizontal,
    kCursorResizeVertical,
    kCursorResizeDiagonal1,
    kCursorResizeDiagonal2,
    kCursorUnavailable,
    kCursorLink,
    kCursorPin,
    kCursorPerson,
    kCursorPen,
};

// Settings that can also be changed in the tray menu.
enum TrayChoice {
    kChoicePreset,
    kChoiceTrailStyle,
    kChoiceTrailOrigin,
    kChoiceClickEffect,
    kChoicePointerSize,
    kChoicePointer,
    kChoiceMusic,
    kChoiceSeason,
    kChoiceFileType,
    kChoiceDragBadge,
    kChoiceCapsLock,
    kChoiceShake,
    kChoiceCount,
};

struct Color { BYTE r, g, b; };
struct Settings {
    // Darkwave neon defaults: hot magenta, ultraviolet and electric cyan.
    Color primary{255, 43, 214};
    Color secondary{123, 47, 255};
    Color tertiary{0, 229, 255};
    int trailStyle = kTrailNeon;
    int trailOrigin = kTrailOriginBottom;
    int trailDensity = 100;
    int size = 100;
    int durationMs = 1250;
    int blur = 70;
    int intensity = 100;
    int swirl = 100;
    int stopFlow = 100;
    int clickEffect = kClickEffectImpulse;
    int leftClickEffect = kClickEffectInherit;
    int middleClickEffect = kClickEffectInherit;
    int rightClickEffect = kClickEffectInherit;
    int clickDurationMs = 850;
    int clickSize = 100;
    int clickIntensity = 120;
    int clickParticles = 18;
    bool clickBurst = true;
    bool useAnimatedCursors = true;
    int cursorDesign = kCursorDesignGalaxy;
    int cursorAddon = kCursorAddonNone;
    int cursorSize = 100;
    int pointerFill = kPointerFillClear;
    int trayIcon = kTrayIconTriangle;
    int colorPreset = 0;  // 0 = custom colors
    bool nativeCursorOnPreviews = true;
    bool pauseInFullscreen = true;

    int colorSpeed = 100;
    bool musicReactive = false;
    int musicStyle = 2;   // MusicStyle enum
    int musicStrength = 100;
    bool fileTypeLabel = false;
    bool capsLockBadge = false;
    bool shakeToFind = false;
    bool keysBadge = false;
    bool layoutBadge = false;
    bool dragBadge = false;
    bool hungBadge = false;
    bool resizeBadge = false;
    bool clickBadge = false;
    bool monitorBadge = false;
    bool appInfoBadge = false;
    bool colorPicker = false;
    bool quickInfo = false;
    bool clipboardBadge = false;
    bool fileOpBadge = false;
    bool driveBadge = false;
    bool powerBadge = false;
    bool networkBadge = false;
    bool notificationBadge = false;
    bool privacyBadge = false;
    bool volumeBadge = false;
    int focusMinutes = 25;
    int seasonTheme = 0;   // see SeasonTheme enum
    bool seasonColors = true;
    bool seasonTrail = true;
    bool seasonClick = true;

    Color customColors[3]{};  // the color pickers, used by the Custom preset
    // The TrayChoice values from the mod settings, before the tray choices.
    std::array<int, kChoiceCount> configured{};
};
struct TrailPoint { float x, y, vx, vy, phase, age; bool burst, drifting; };
struct ClickAnimation { float x, y, age, phase; int style; };
struct CursorRoleHandle { HCURSOR cursor; CursorRole role; };
struct CursorPoint { float x, y; };

constexpr UINT kSystemCursorNormal = 32512;
constexpr UINT kSystemCursorIBeam = 32513;
constexpr UINT kSystemCursorWait = 32514;
constexpr UINT kSystemCursorCross = 32515;
constexpr UINT kSystemCursorUp = 32516;
constexpr UINT kSystemCursorSize = 32640;
constexpr UINT kSystemCursorIcon = 32641;
constexpr UINT kSystemCursorSizeNwse = 32642;
constexpr UINT kSystemCursorSizeNesw = 32643;
constexpr UINT kSystemCursorSizeWe = 32644;
constexpr UINT kSystemCursorSizeNs = 32645;
constexpr UINT kSystemCursorSizeAll = 32646;
constexpr UINT kSystemCursorUnavailable = 32648;
constexpr UINT kSystemCursorHand = 32649;
constexpr UINT kSystemCursorAppStarting = 32650;

constexpr UINT kSystemCursorIds[] = {
    kSystemCursorNormal,
    kSystemCursorIBeam,
    kSystemCursorWait,
    kSystemCursorCross,
    kSystemCursorUp,
    kSystemCursorSize,
    kSystemCursorIcon,
    kSystemCursorSizeNwse,
    kSystemCursorSizeNesw,
    kSystemCursorSizeWe,
    kSystemCursorSizeNs,
    kSystemCursorSizeAll,
    kSystemCursorUnavailable,
    kSystemCursorHand,
    kSystemCursorAppStarting,
};

HWND g_overlay = nullptr;
HANDLE g_workerThread = nullptr;
HANDLE g_readyEvent = nullptr;
DWORD g_workerThreadId = 0;
NOTIFYICONDATAW g_tray{};
POINT g_lastPoint{};
std::vector<TrailPoint> g_trail;
std::vector<ClickAnimation> g_clickAnimations;
std::array<CursorRoleHandle, 20> g_cursorRoleHandles{};
CursorRole g_cursorRole = kCursorUnknown;
bool g_nativeCursorHidden = false;
bool g_cursorVisible = false;
UINT g_taskbarCreatedMessage = 0;
// Copies of the user's real system cursors, taken just before they are hidden,
// so they can be handed back temporarily (taskbar previews, fullscreen games).
std::array<HCURSOR, ARRAYSIZE(kSystemCursorIds)> g_savedSystemCursors{};
bool g_nativeModeActive = false;     // real cursors are currently restored
bool g_fullscreenPaused = false;     // effects paused for a fullscreen app
DWORD g_nativeWantTick = 0;
HWND g_drawWindow = nullptr;         // window that currently receives frames
HWND g_bandWindow = nullptr;         // band window inside Explorer, if found
bool g_bandWatchPosted = false;
bool g_bandFailed = false;
DWORD g_bandFailedTick = 0;
DWORD g_lastBandLookup = 0;
bool g_haveLastPoint = false;
bool g_enabled = true;
bool g_leftWasDown = false;
bool g_rightWasDown = false;
bool g_middleWasDown = false;
float g_phase = 0.0f;
DWORD g_lastTick = 0;
DWORD g_lastMotionTick = 0;
bool g_isStopped = false;
bool g_topmostPlacementFailed = false;
SRWLOCK g_settingsLock = SRWLOCK_INIT;
Settings g_settings;

Color Mix(Color a, Color b, float amount) {
    amount = std::clamp(amount, 0.0f, 1.0f);
    return {
        static_cast<BYTE>(a.r + (b.r - a.r) * amount),
        static_cast<BYTE>(a.g + (b.g - a.g) * amount),
        static_cast<BYTE>(a.b + (b.b - a.b) * amount)
    };
}

Color MixThree(Color first, Color second, Color third, float amount) {
    amount = std::clamp(amount, 0.0f, 1.0f);
    if (amount < 0.5f) return Mix(first, second, amount * 2.0f);
    return Mix(second, third, (amount - 0.5f) * 2.0f);
}

Color ParseColor(PCWSTR text, Color fallback) {
    if (!text) return fallback;
    if (*text == L'#') ++text;
    if (lstrlenW(text) != 6) return fallback;
    BYTE channels[3]{};
    for (int i = 0; i < 3; ++i) {
        unsigned value = 0;
        for (int digit = 0; digit < 2; ++digit) {
            const wchar_t ch = text[i * 2 + digit];
            unsigned nibble;
            if (ch >= L'0' && ch <= L'9') nibble = ch - L'0';
            else if (ch >= L'a' && ch <= L'f') nibble = ch - L'a' + 10;
            else if (ch >= L'A' && ch <= L'F') nibble = ch - L'A' + 10;
            else return fallback;
            value = (value << 4) | nibble;
        }
        channels[i] = static_cast<BYTE>(value);
    }
    return {channels[0], channels[1], channels[2]};
}

int ParseTrailStyle(PCWSTR value) {
    constexpr PCWSTR values[] = {
        L"neon", L"snow", L"fireworks", L"butterflies",
        L"stars", L"bubbles", L"leaves", L"hearts"
    };
    for (size_t i = 0; value && i < ARRAYSIZE(values); ++i) {
        if (lstrcmpiW(value, values[i]) == 0) return static_cast<int>(i);
    }
    return kTrailNeon;
}

int ParseCursorDesign(PCWSTR value) {
    constexpr PCWSTR values[] = {L"galaxy", L"classic"};
    for (size_t i = 0; value && i < ARRAYSIZE(values); ++i) {
        if (lstrcmpiW(value, values[i]) == 0) return static_cast<int>(i);
    }
    return kCursorDesignGalaxy;
}

int ParseCursorAddon(PCWSTR value) {
    constexpr PCWSTR values[] = {L"none", L"galaxy", L"orbital", L"pulse"};
    for (size_t i = 0; value && i < ARRAYSIZE(values); ++i) {
        if (lstrcmpiW(value, values[i]) == 0) return static_cast<int>(i);
    }
    return kCursorAddonNone;
}

constexpr PCWSTR kColorPresetNames[] = {
    L"custom", L"darkwave", L"synthwave", L"cyberpunk",
    L"vaporwave", L"aurora", L"fire", L"ice"
};
// {primary, secondary, tertiary} for every preset except "custom".
constexpr Color kColorPresets[][3] = {
    {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}},            // custom (unused)
    {{255, 43, 214}, {123, 47, 255}, {0, 229, 255}},   // darkwave
    {{255, 43, 214}, {255, 138, 0}, {0, 229, 255}},    // synthwave
    {{252, 238, 10}, {255, 42, 109}, {5, 217, 232}},   // cyberpunk
    {{255, 113, 206}, {185, 103, 255}, {1, 205, 254}}, // vaporwave
    {{57, 255, 20}, {0, 229, 255}, {123, 47, 255}},    // aurora
    {{255, 59, 48}, {255, 43, 214}, {255, 196, 0}},    // fire
    {{224, 251, 255}, {0, 184, 255}, {123, 47, 255}},  // ice
};

int ParseColorPreset(PCWSTR value) {
    for (size_t i = 0; value && i < ARRAYSIZE(kColorPresetNames); ++i) {
        if (lstrcmpiW(value, kColorPresetNames[i]) == 0) return static_cast<int>(i);
    }
    return 0;
}

int ParsePointerFill(PCWSTR value) {
    constexpr PCWSTR values[] = {L"clear", L"tint", L"dark"};
    for (size_t i = 0; value && i < ARRAYSIZE(values); ++i) {
        if (lstrcmpiW(value, values[i]) == 0) return static_cast<int>(i);
    }
    return kPointerFillClear;
}

int ParseClickEffect(PCWSTR value, int fallback = kClickEffectImpulse,
                     bool allowInherit = false) {
    if (allowInherit && value && lstrcmpiW(value, L"inherit") == 0) {
        return kClickEffectInherit;
    }

    constexpr PCWSTR values[] = {
        L"off", L"impulse", L"orbit", L"particles", L"explosion",
        L"fireworks", L"energy", L"shockwave", L"supernova", L"rings"
    };
    for (size_t i = 0; value && i < ARRAYSIZE(values); ++i) {
        if (lstrcmpiW(value, values[i]) == 0) return static_cast<int>(i);
    }
    return fallback;
}

void InitializeCursorRoleHandles() {
    g_cursorRoleHandles = {{
        {LoadCursorW(nullptr, MAKEINTRESOURCEW(32512)), kCursorArrow},
        {LoadCursorW(nullptr, MAKEINTRESOURCEW(32514)), kCursorBusy},
        {LoadCursorW(nullptr, MAKEINTRESOURCEW(32650)), kCursorWorking},
        {LoadCursorW(nullptr, MAKEINTRESOURCEW(32651)), kCursorHelp},
        {LoadCursorW(nullptr, MAKEINTRESOURCEW(32513)), kCursorText},
        {LoadCursorW(nullptr, MAKEINTRESOURCEW(32515)), kCursorPrecision},
        {LoadCursorW(nullptr, MAKEINTRESOURCEW(32516)), kCursorAlternate},
        {LoadCursorW(nullptr, MAKEINTRESOURCEW(32640)), kCursorResizeAll},
        {LoadCursorW(nullptr, MAKEINTRESOURCEW(32641)), kCursorIcon},
        {LoadCursorW(nullptr, MAKEINTRESOURCEW(32646)), kCursorMove},
        {LoadCursorW(nullptr, MAKEINTRESOURCEW(32644)), kCursorResizeHorizontal},
        {LoadCursorW(nullptr, MAKEINTRESOURCEW(32645)), kCursorResizeVertical},
        {LoadCursorW(nullptr, MAKEINTRESOURCEW(32642)), kCursorResizeDiagonal1},
        {LoadCursorW(nullptr, MAKEINTRESOURCEW(32643)), kCursorResizeDiagonal2},
        {LoadCursorW(nullptr, MAKEINTRESOURCEW(32648)), kCursorUnavailable},
        {LoadCursorW(nullptr, MAKEINTRESOURCEW(32649)), kCursorLink},
        {LoadCursorW(nullptr, MAKEINTRESOURCEW(32671)), kCursorPin},
        {LoadCursorW(nullptr, MAKEINTRESOURCEW(32672)), kCursorPerson},
        {LoadCursorW(nullptr, MAKEINTRESOURCEW(32631)), kCursorPen},
        {LoadCursorW(nullptr, MAKEINTRESOURCEW(32647)), kCursorIcon},
    }};
}

bool IsShellCursorContextAtPoint(POINT point);

CursorRole GetCurrentCursorRole() {
    POINT cursorPoint{};
    const bool haveCursorPoint = GetCursorPos(&cursorPoint);
    const bool isShellCursorContext =
        haveCursorPoint && IsShellCursorContextAtPoint(cursorPoint);

    CURSORINFO cursorInfo{};
    cursorInfo.cbSize = sizeof(cursorInfo);
    if (!GetCursorInfo(&cursorInfo)) {
        g_cursorVisible = isShellCursorContext;
        return isShellCursorContext ? kCursorArrow : kCursorUnknown;
    }

    g_cursorVisible = (cursorInfo.flags & CURSOR_SHOWING) != 0;
    if (isShellCursorContext) {
        g_cursorVisible = true;
        return kCursorArrow;
    }
    for (const CursorRoleHandle& entry : g_cursorRoleHandles) {
        if (entry.cursor && cursorInfo.hCursor == entry.cursor) {
            g_cursorVisible = true;
            return entry.role;
        }
    }
    return kCursorUnknown;
}

bool IsPreviewWindowClass(HWND window) {
    WCHAR className[128]{};
    if (!window || !GetClassNameW(window, className, ARRAYSIZE(className))) {
        return false;
    }
    constexpr PCWSTR previewClasses[] = {
        L"TaskListThumbnailWnd",
        L"TaskListOverlayWnd",
        L"TaskSwitcherWnd",
        L"MultitaskingViewFrame",
    };
    for (PCWSTR previewClass : previewClasses) {
        if (lstrcmpiW(className, previewClass) == 0) return true;
    }
    return false;
}

// True while the pointer is over a taskbar thumbnail or an Alt+Tab / Task View
// preview. Those previews are drawn by Explorer above the cursor overlay, and
// Windows Peek can hide the overlay entirely, so the pointer would vanish.
bool IsPreviewContextAtPoint(POINT point) {
    HWND window = WindowFromPoint(point);
    if (!window) return false;
    for (HWND current = window; current; current = GetParent(current)) {
        if (IsPreviewWindowClass(current)) return true;
    }
    return IsPreviewWindowClass(GetAncestor(window, GA_ROOT));
}

bool IsShellCursorContextAtPoint(POINT point) {
    HWND window = WindowFromPoint(point);
    while (window) {
        WCHAR className[128]{};
        if (GetClassNameW(window, className, ARRAYSIZE(className)) &&
            (lstrcmpiW(className, L"TaskListThumbnailWnd") == 0 ||
             lstrcmpiW(className, L"TaskListOverlayWnd") == 0)) {
            return true;
        }
        window = GetParent(window);
    }

    window = GetAncestor(WindowFromPoint(point), GA_ROOT);
    DWORD processId = 0;
    GetWindowThreadProcessId(window, &processId);
    if (!processId) return false;

    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE,
                                 processId);
    if (!process) return false;

    WCHAR processPath[MAX_PATH]{};
    DWORD processPathLength = ARRAYSIZE(processPath);
    const BOOL queried = QueryFullProcessImageNameW(
        process, 0, processPath, &processPathLength);
    CloseHandle(process);
    if (!queried) return false;

    PCWSTR processName = processPath;
    for (PCWSTR current = processPath; *current; ++current) {
        if (*current == L'\\') processName = current + 1;
    }
    constexpr PCWSTR shellProcessNames[] = {
        L"explorer.exe",
        L"ShellExperienceHost.exe",
        L"StartMenuExperienceHost.exe",
        L"SearchHost.exe",
        L"TextInputHost.exe",
        L"ApplicationFrameHost.exe",
    };
    for (PCWSTR shellProcessName : shellProcessNames) {
        if (lstrcmpiW(processName, shellProcessName) == 0) return true;
    }
    return false;
}

enum MusicStyle { kMusicStylePulse = 0, kMusicStyleVisualizer, kMusicStyleBoth };

enum SeasonTheme {
    kSeasonOff = 0,
    kSeasonAuto,
    kSeasonSpring,
    kSeasonSummer,
    kSeasonAutumn,
    kSeasonWinter,
    kSeasonNewYear,
    kSeasonValentine,
    kSeasonCarnival,
    kSeasonEaster,
    kSeasonHalloween,
    kSeasonChristmas,
    kSeasonCount,
};

constexpr PCWSTR kSeasonNames[] = {
    L"off", L"auto", L"spring", L"summer", L"autumn", L"winter", L"newyear",
    L"valentine", L"carnival", L"easter", L"halloween", L"christmas",
};

struct SeasonDefinition {
    Color colors[3];
    int trail;
    int click;
};

constexpr SeasonDefinition kSeasonDefinitions[kSeasonCount] = {
    {{{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, kTrailNeon, kClickEffectImpulse},
    {{{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, kTrailNeon, kClickEffectImpulse},
    // spring: blossom pink, fresh green, pale yellow
    {{{255, 140, 190}, {140, 225, 110}, {255, 238, 130}}, kTrailButterflies, kClickEffectParticles},
    // summer: sun yellow, coral, sea cyan
    {{{255, 196, 40}, {255, 98, 70}, {40, 210, 255}}, kTrailBubbles, kClickEffectSupernova},
    // autumn: amber, rust, gold
    {{{255, 138, 28}, {198, 58, 24}, {242, 200, 64}}, kTrailLeaves, kClickEffectExplosion},
    // winter: ice blue, periwinkle, white
    {{{170, 224, 255}, {110, 160, 255}, {255, 255, 255}}, kTrailSnow, kClickEffectRings},
    // new year: gold, white, magenta
    {{{255, 214, 0}, {255, 255, 255}, {255, 70, 200}}, kTrailFireworks, kClickEffectFireworks},
    // valentine: rose, pink, crimson
    {{{255, 60, 120}, {255, 150, 190}, {210, 30, 90}}, kTrailHearts, kClickEffectImpulse},
    // carnival: magenta, green, yellow
    {{{255, 60, 200}, {60, 220, 90}, {255, 220, 40}}, kTrailStars, kClickEffectExplosion},
    // easter: lilac, mint, butter
    {{{214, 170, 255}, {150, 232, 190}, {255, 236, 150}}, kTrailButterflies, kClickEffectOrbit},
    // halloween: orange, violet, toxic green
    {{{255, 120, 0}, {150, 50, 220}, {120, 255, 60}}, kTrailStars, kClickEffectEnergy},
    // christmas: red, green, warm gold
    {{{255, 48, 56}, {30, 200, 96}, {255, 226, 120}}, kTrailSnow, kClickEffectSupernova},
};

int ParseSeasonTheme(PCWSTR value) {
    for (int i = 0; value && i < kSeasonCount; ++i) {
        if (lstrcmpiW(value, kSeasonNames[i]) == 0) return i;
    }
    return kSeasonOff;
}

int DayOfYear(int year, int month, int day) {
    static const int cumulative[] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};
    const bool leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
    return cumulative[month - 1] + day + ((leap && month > 2) ? 1 : 0);
}

// Gregorian Easter Sunday (anonymous algorithm), as a day of the year.
int EasterDayOfYear(int year) {
    const int a = year % 19, b = year / 100, c = year % 100;
    const int d = b / 4, e = b % 4, f = (b + 8) / 25, g = (b - f + 1) / 3;
    const int h = (19 * a + b - d - g + 15) % 30;
    const int i = c / 4, k = c % 4;
    const int l = (32 + 2 * e + 2 * i - h - k) % 7;
    const int m = (a + 11 * h + 22 * l) / 451;
    const int month = (h + l - 7 * m + 114) / 31;
    const int day = (h + l - 7 * m + 114) % 31 + 1;
    return DayOfYear(year, month, day);
}

// Picks the theme for today's date (northern-hemisphere seasons).
int AutoSeasonForDate(int year, int month, int day) {
    const int doy = DayOfYear(year, month, day);
    if (month == 12 && day >= 20 && day <= 26) return kSeasonChristmas;
    if ((month == 12 && day >= 27) || (month == 1 && day <= 3)) return kSeasonNewYear;
    if (month == 2 && day >= 12 && day <= 14) return kSeasonValentine;
    if ((month == 10 && day >= 25) || (month == 11 && day == 1)) return kSeasonHalloween;
    const int easter = EasterDayOfYear(year);
    if (doy >= easter - 48 - 3 && doy <= easter - 47 + 1) return kSeasonCarnival;
    if (doy >= easter - 7 && doy <= easter + 1) return kSeasonEaster;
    if ((month == 3 && day >= 20) || month == 4 || month == 5 || (month == 6 && day <= 20)) return kSeasonSpring;
    if ((month == 6 && day >= 21) || month == 7 || month == 8 || (month == 9 && day <= 22)) return kSeasonSummer;
    if ((month == 9 && day >= 23) || month == 10 || month == 11 || (month == 12 && day <= 19)) return kSeasonAutumn;
    return kSeasonWinter;
}

int CurrentAutoSeason() {
    static DWORD lastCheck = 0;
    static int cached = kSeasonSpring;
    const DWORD now = GetTickCount();
    if (lastCheck && now - lastCheck < 60000) return cached;
    lastCheck = now;
    SYSTEMTIME time{};
    GetLocalTime(&time);
    cached = AutoSeasonForDate(time.wYear, time.wMonth, time.wDay);
    return cached;
}

// Overrides colors / trail / click animation with the active seasonal theme.
void ApplySeasonTheme(Settings& settings) {
    int theme = settings.seasonTheme;
    if (theme == kSeasonAuto) theme = CurrentAutoSeason();
    if (theme <= kSeasonAuto || theme >= kSeasonCount) return;
    const SeasonDefinition& definition = kSeasonDefinitions[theme];
    if (settings.seasonColors) {
        settings.primary = definition.colors[0];
        settings.secondary = definition.colors[1];
        settings.tertiary = definition.colors[2];
    }
    if (settings.seasonTrail) settings.trailStyle = definition.trail;
    if (settings.seasonClick) {
        settings.clickEffect = definition.click;
        settings.leftClickEffect = kClickEffectInherit;
        settings.middleClickEffect = kClickEffectInherit;
        settings.rightClickEffect = kClickEffectInherit;
    }
}

int GetTrayChoice(const Settings& settings, int choice) {
    switch (choice) {
    case kChoicePreset: return settings.colorPreset;
    case kChoiceTrailStyle: return settings.trailStyle;
    case kChoiceTrailOrigin: return settings.trailOrigin;
    case kChoiceClickEffect: return settings.clickEffect;
    case kChoicePointerSize: return settings.cursorSize;
    case kChoicePointer: return settings.useAnimatedCursors;
    case kChoiceMusic: return settings.musicReactive;
    case kChoiceSeason: return settings.seasonTheme;
    case kChoiceFileType: return settings.fileTypeLabel;
    case kChoiceDragBadge: return settings.dragBadge;
    case kChoiceCapsLock: return settings.capsLockBadge;
    case kChoiceShake: return settings.shakeToFind;
    }
    return 0;
}

bool IsTrayChoiceValid(int choice, int value) {
    switch (choice) {
    case kChoicePreset: return value >= 0 && value < static_cast<int>(ARRAYSIZE(kColorPresets));
    case kChoiceTrailStyle: return value >= kTrailNeon && value <= kTrailHearts;
    case kChoiceTrailOrigin: return value >= kTrailOriginTip && value <= kTrailOriginBottom;
    case kChoiceClickEffect: return value >= kClickEffectOff && value <= kClickEffectRings;
    case kChoicePointerSize: return value >= 40 && value <= 220;
    case kChoiceSeason: return value >= kSeasonOff && value < kSeasonCount;
    default: return choice >= 0 && choice < kChoiceCount && (value == 0 || value == 1);
    }
}

void SetTrayChoice(Settings& settings, int choice, int value) {
    switch (choice) {
    case kChoicePreset: {
        settings.colorPreset = value;
        const Color* colors = value > 0 ? kColorPresets[value] : settings.customColors;
        settings.primary = colors[0];
        settings.secondary = colors[1];
        settings.tertiary = colors[2];
        break;
    }
    case kChoiceTrailStyle: settings.trailStyle = value; break;
    case kChoiceTrailOrigin: settings.trailOrigin = value; break;
    case kChoiceClickEffect: settings.clickEffect = value; break;
    case kChoicePointerSize: settings.cursorSize = value; break;
    case kChoicePointer: settings.useAnimatedCursors = value != 0; break;
    case kChoiceMusic: settings.musicReactive = value != 0; break;
    case kChoiceSeason: settings.seasonTheme = value; break;
    case kChoiceFileType: settings.fileTypeLabel = value != 0; break;
    case kChoiceDragBadge: settings.dragBadge = value != 0; break;
    case kChoiceCapsLock: settings.capsLockBadge = value != 0; break;
    case kChoiceShake: settings.shakeToFind = value != 0; break;
    }
}

// Names of the stored values, indexed by TrayChoice.
constexpr PCWSTR kTrayChoiceNames[kChoiceCount] = {
    L"Tray.ColorPreset", L"Tray.TrailStyle", L"Tray.TrailOrigin",
    L"Tray.ClickEffect", L"Tray.CursorSize", L"Tray.UseAnimatedCursors",
    L"Tray.MusicReactive", L"Tray.SeasonTheme", L"Tray.FileTypeLabel",
    L"Tray.DragBadge", L"Tray.CapsLockBadge", L"Tray.ShakeToFind",
};

// A choice made in the tray menu is remembered until the same setting is
// changed in the mod settings. It is stored together with the setting it
// replaces: 1 + value + 256 * setting; 0 = no tray choice.
void StoreTrayChoice(int choice, int value, int configured) {
    Wh_SetIntValue(kTrayChoiceNames[choice],
                   value == configured ? 0 : 1 + value + 256 * configured);
}

void ApplyTrayChoices(Settings& settings) {
    for (int choice = 0; choice < kChoiceCount; ++choice) {
        const int configured = GetTrayChoice(settings, choice);
        settings.configured[choice] = configured;
        const int stored = Wh_GetIntValue(kTrayChoiceNames[choice], 0);
        if (stored == 0) continue;
        const int value = (stored - 1) % 256;
        if (stored > 0 && (stored - 1) / 256 == configured &&
            IsTrayChoiceValid(choice, value)) {
            SetTrayChoice(settings, choice, value);
        } else {
            Wh_SetIntValue(kTrayChoiceNames[choice], 0);
        }
    }
}

Settings ReadSettings() {
    Settings settings;
    const auto primarySetting = WindhawkUtils::StringSetting::make(L"colors.PrimaryColor");
    PCWSTR primary = primarySetting.get();
    const auto secondarySetting = WindhawkUtils::StringSetting::make(L"colors.SecondaryColor");
    PCWSTR secondary = secondarySetting.get();
    const auto tertiarySetting = WindhawkUtils::StringSetting::make(L"colors.TertiaryColor");
    PCWSTR tertiary = tertiarySetting.get();
    settings.primary = ParseColor(primary, settings.primary);
    settings.secondary = ParseColor(secondary, settings.secondary);
    settings.tertiary = ParseColor(tertiary, settings.tertiary);
    settings.customColors[0] = settings.primary;
    settings.customColors[1] = settings.secondary;
    settings.customColors[2] = settings.tertiary;
    const auto colorPresetSetting = WindhawkUtils::StringSetting::make(L"colors.ColorPreset");
    PCWSTR colorPreset = colorPresetSetting.get();
    settings.colorPreset = ParseColorPreset(colorPreset);
    if (settings.colorPreset > 0) {
        settings.primary = kColorPresets[settings.colorPreset][0];
        settings.secondary = kColorPresets[settings.colorPreset][1];
        settings.tertiary = kColorPresets[settings.colorPreset][2];
    }

    const auto trailStyleSetting = WindhawkUtils::StringSetting::make(L"trail.TrailStyle");
    PCWSTR trailStyle = trailStyleSetting.get();
    const auto clickEffectSetting = WindhawkUtils::StringSetting::make(L"click.ClickEffect");
    PCWSTR clickEffect = clickEffectSetting.get();
    const auto leftClickEffectSetting = WindhawkUtils::StringSetting::make(L"click.LeftClickEffect");
    PCWSTR leftClickEffect = leftClickEffectSetting.get();
    const auto middleClickEffectSetting = WindhawkUtils::StringSetting::make(L"click.MiddleClickEffect");
    PCWSTR middleClickEffect = middleClickEffectSetting.get();
    const auto rightClickEffectSetting = WindhawkUtils::StringSetting::make(L"click.RightClickEffect");
    PCWSTR rightClickEffect = rightClickEffectSetting.get();
    settings.trailStyle = ParseTrailStyle(trailStyle);
    settings.clickEffect = ParseClickEffect(clickEffect);
    settings.leftClickEffect =
        ParseClickEffect(leftClickEffect, kClickEffectInherit, true);
    settings.middleClickEffect =
        ParseClickEffect(middleClickEffect, kClickEffectInherit, true);
    settings.rightClickEffect =
        ParseClickEffect(rightClickEffect, kClickEffectInherit, true);
    const auto trailOriginSetting = WindhawkUtils::StringSetting::make(L"trail.TrailOrigin");
    settings.trailOrigin =
        lstrcmpiW(trailOriginSetting.get(), L"tip") == 0 ? kTrailOriginTip
        : lstrcmpiW(trailOriginSetting.get(), L"middle") == 0 ? kTrailOriginMiddle
                                                              : kTrailOriginBottom;
    settings.trailDensity = std::clamp(
        Wh_GetIntSetting(L"trail.TrailDensity"), 50, 200);
    settings.size = std::clamp(Wh_GetIntSetting(L"trail.Size"), 40, 220);
    settings.durationMs = std::clamp(Wh_GetIntSetting(L"trail.Duration"), 300, 3000);
    settings.blur = std::clamp(Wh_GetIntSetting(L"trail.Blur"), 0, 100);
    settings.intensity = std::clamp(Wh_GetIntSetting(L"trail.Intensity"), 10, 200);
    settings.swirl = std::clamp(Wh_GetIntSetting(L"trail.Swirl"), 0, 200);
    settings.stopFlow = std::clamp(Wh_GetIntSetting(L"trail.StopFlow"), 0, 200);
    settings.clickDurationMs = std::clamp(
        Wh_GetIntSetting(L"click.ClickDuration"), 250, 1800);
    settings.clickSize = std::clamp(Wh_GetIntSetting(L"click.ClickSize"), 50, 220);
    settings.clickIntensity = std::clamp(
        Wh_GetIntSetting(L"click.ClickIntensity"), 10, 200);
    settings.clickParticles = std::clamp(
        Wh_GetIntSetting(L"click.ClickParticles"), 6, 48);
    settings.clickBurst = Wh_GetIntSetting(L"click.ClickBurst") != 0;
    settings.useAnimatedCursors =
        Wh_GetIntSetting(L"pointer.UseAnimatedCursors") != 0;
    settings.cursorSize = std::clamp(
        Wh_GetIntSetting(L"pointer.CursorSize"), 40, 220);
    const auto cursorStyleSetting = WindhawkUtils::StringSetting::make(L"pointer.CursorStyle");
    PCWSTR cursorStyle = cursorStyleSetting.get();
    settings.cursorDesign = ParseCursorDesign(cursorStyle);
    const auto cursorAddonSetting = WindhawkUtils::StringSetting::make(L"pointer.CursorAddon");
    PCWSTR cursorAddon = cursorAddonSetting.get();
    settings.cursorAddon = ParseCursorAddon(cursorAddon);
    const auto pointerFillSetting = WindhawkUtils::StringSetting::make(L"pointer.PointerFill");
    PCWSTR pointerFill = pointerFillSetting.get();
    settings.pointerFill = ParsePointerFill(pointerFill);
    const auto trayIconSetting = WindhawkUtils::StringSetting::make(L"pointer.TrayIcon");
    settings.trayIcon = lstrcmpiW(trayIconSetting.get(), L"arrow") == 0
        ? kTrayIconArrow : kTrayIconTriangle;
    settings.nativeCursorOnPreviews =
        Wh_GetIntSetting(L"behavior.NativeCursorOnPreviews") != 0;
    settings.pauseInFullscreen = Wh_GetIntSetting(L"behavior.PauseInFullscreen") != 0;
    settings.colorSpeed = std::clamp(Wh_GetIntSetting(L"colors.ColorSpeed"), 0, 300);
    settings.musicReactive = Wh_GetIntSetting(L"music.MusicReactive") != 0;
    {
        const auto styleSetting =
            WindhawkUtils::StringSetting::make(L"music.MusicStyle");
        PCWSTR style = styleSetting.get();
        settings.musicStyle = style && lstrcmpiW(style, L"pulse") == 0
            ? kMusicStylePulse
            : (style && lstrcmpiW(style, L"visualizer") == 0
                   ? kMusicStyleVisualizer : kMusicStyleBoth);
    }
    settings.musicStrength = std::clamp(
        Wh_GetIntSetting(L"music.MusicStrength"), 20, 250);
    settings.fileTypeLabel = Wh_GetIntSetting(L"tools.FileTypeLabel") != 0;
    settings.capsLockBadge = Wh_GetIntSetting(L"tools.CapsLockBadge") != 0;
    settings.shakeToFind = Wh_GetIntSetting(L"tools.ShakeToFind") != 0;
    settings.keysBadge = Wh_GetIntSetting(L"info.KeysBadge") != 0;
    settings.layoutBadge = Wh_GetIntSetting(L"info.LayoutBadge") != 0;
    settings.dragBadge = Wh_GetIntSetting(L"info.DragBadge") != 0;
    settings.hungBadge = Wh_GetIntSetting(L"info.HungBadge") != 0;
    settings.resizeBadge = Wh_GetIntSetting(L"info.ResizeBadge") != 0;
    settings.clickBadge = Wh_GetIntSetting(L"info.ClickBadge") != 0;
    settings.monitorBadge = Wh_GetIntSetting(L"info.MonitorBadge") != 0;
    settings.appInfoBadge = Wh_GetIntSetting(L"info.AppInfoBadge") != 0;
    settings.colorPicker = Wh_GetIntSetting(L"info.ColorPicker") != 0;
    settings.quickInfo = Wh_GetIntSetting(L"info.QuickInfo") != 0;
    settings.clipboardBadge = Wh_GetIntSetting(L"info.ClipboardBadge") != 0;
    settings.fileOpBadge = Wh_GetIntSetting(L"info.FileOpBadge") != 0;
    settings.driveBadge = Wh_GetIntSetting(L"info.DriveBadge") != 0;
    settings.powerBadge = Wh_GetIntSetting(L"info.PowerBadge") != 0;
    settings.networkBadge = Wh_GetIntSetting(L"info.NetworkBadge") != 0;
    settings.notificationBadge = Wh_GetIntSetting(L"info.NotificationBadge") != 0;
    settings.privacyBadge = Wh_GetIntSetting(L"info.PrivacyBadge") != 0;
    settings.volumeBadge = Wh_GetIntSetting(L"info.VolumeBadge") != 0;
    settings.focusMinutes = std::clamp(Wh_GetIntSetting(L"info.FocusMinutes"), 5, 120);
    {
        const auto themeSetting =
            WindhawkUtils::StringSetting::make(L"seasons.SeasonTheme");
        settings.seasonTheme = ParseSeasonTheme(themeSetting.get());
    }
    settings.seasonColors = Wh_GetIntSetting(L"seasons.SeasonColors") != 0;
    settings.seasonTrail = Wh_GetIntSetting(L"seasons.SeasonTrail") != 0;
    settings.seasonClick = Wh_GetIntSetting(L"seasons.SeasonClick") != 0;
    ApplyTrayChoices(settings);
    return settings;
}

void PostCursorRoleRefresh() {
    if (g_overlay) {
        PostMessageW(g_overlay, kRefreshCursorRolesMessage, 0, 0);
    }
}

// The system cursors and the state that goes with them (hidden, native mode,
// saved copies) belong to the overlay thread. Other threads post
// kApplyPointerMessage instead of calling these functions. The only exception
// is WhTool_ModUninit, after the overlay thread has ended.
bool ReloadWindowsCursorScheme(bool overridden) {
    if (!SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, SPIF_SENDCHANGE)) {
        Wh_Log(L"Failed to reload the Windows cursor scheme (error %lu)",
               GetLastError());
        if (overridden) g_nativeCursorHidden = true;
        return false;
    }

    g_nativeCursorHidden = false;
    g_nativeModeActive = false;
    PostCursorRoleRefresh();
    return true;
}

HCURSOR CreateTransparentCursor();

bool HideNativeSystemCursors() {
    bool changed = false;
    if (!g_nativeCursorHidden) {
        // The scheme is intact right now: keep a private copy of every cursor.
        for (size_t i = 0; i < g_savedSystemCursors.size(); ++i) {
            if (g_savedSystemCursors[i]) {
                DestroyCursor(g_savedSystemCursors[i]);
                g_savedSystemCursors[i] = nullptr;
            }
            HCURSOR original = LoadCursorW(
                nullptr, MAKEINTRESOURCEW(kSystemCursorIds[i]));
            if (original) g_savedSystemCursors[i] = CopyCursor(original);
        }
    }
    for (UINT cursorId : kSystemCursorIds) {
        HCURSOR transparentCursor = CreateTransparentCursor();
        if (!transparentCursor) {
            Wh_Log(L"Failed to create transparent cursor for system cursor %u "
                   L"(error %lu)", cursorId, GetLastError());
            continue;
        }
        if (SetSystemCursor(transparentCursor, cursorId)) {
            changed = true;
        } else {
            Wh_Log(L"Failed to hide system cursor %u (error %lu)",
                   cursorId, GetLastError());
            DestroyCursor(transparentCursor);
        }
    }
    if (changed) {
        g_nativeCursorHidden = true;
        PostCursorRoleRefresh();
    }
    return changed;
}

HCURSOR CreateTransparentCursor() {
    constexpr int width = 32;
    constexpr int height = 32;
    std::array<BYTE, width / 8 * height> andMask;
    std::array<BYTE, width / 8 * height> xorMask{};
    andMask.fill(0xFF);
    return CreateCursor(GetModuleHandleW(nullptr), 0, 0, width, height,
                        andMask.data(), xorMask.data());
}

// Swaps between the user's real cursors and the invisible ones.
void SetTemporaryNativeCursors(bool native) {
    if (g_nativeCursorHidden) {
        // Let Windows load the scheme again: CopyCursor drops the smooth edges,
        // the animation and the larger sizes, so the saved copies look rough
        // and are only a fallback. Nothing is broadcast to other programs.
        if (native && SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0)) {
            PostCursorRoleRefresh();
            return;
        }
        bool changed = false;
        for (size_t i = 0; i < g_savedSystemCursors.size(); ++i) {
            HCURSOR replacement = native
                ? (g_savedSystemCursors[i] ? CopyCursor(g_savedSystemCursors[i])
                                           : nullptr)
                : CreateTransparentCursor();
            if (!replacement) continue;
            if (SetSystemCursor(replacement, kSystemCursorIds[i])) {
                changed = true;
            } else {
                Wh_Log(L"SetSystemCursor failed for id %u, error %lu",
                       (unsigned)kSystemCursorIds[i], GetLastError());
                DestroyCursor(replacement);
            }
        }
        if (changed) PostCursorRoleRefresh();
    }
}

Settings SnapshotSettings();

bool IsSupportedSystemCursorRole(CursorRole role) {
    switch (role) {
    case kCursorArrow:
    case kCursorBusy:
    case kCursorWorking:
    case kCursorHelp:
    case kCursorText:
    case kCursorPrecision:
    case kCursorAlternate:
    case kCursorMove:
    case kCursorResizeAll:
    case kCursorIcon:
    case kCursorResizeHorizontal:
    case kCursorResizeVertical:
    case kCursorResizeDiagonal1:
    case kCursorResizeDiagonal2:
    case kCursorUnavailable:
    case kCursorLink:
    case kCursorPin:
    case kCursorPerson:
    case kCursorPen:
        return true;
    default:
        return false;
    }
}

bool ApplyCustomPointer(const Settings& settings) {
    bool systemReset = false;
    if (g_nativeCursorHidden) {
        if (!ReloadWindowsCursorScheme(true)) {
            return false;
        }
        systemReset = true;
    }
    if (!settings.useAnimatedCursors || !g_enabled) {
        if (!systemReset && !ReloadWindowsCursorScheme(false)) {
            return false;
        }
        return true;
    }
    HideNativeSystemCursors();
    PostCursorRoleRefresh();
    return true;
}

void RestoreCustomPointer() {
    if (g_nativeCursorHidden) {
        ReloadWindowsCursorScheme(true);
    }
}

void RefreshSettings() {
    const Settings settings = ReadSettings();
    AcquireSRWLockExclusive(&g_settingsLock);
    g_settings = settings;
    ReleaseSRWLockExclusive(&g_settingsLock);
}

Settings SnapshotSettings() {
    AcquireSRWLockShared(&g_settingsLock);
    Settings settings = g_settings;
    ReleaseSRWLockShared(&g_settingsLock);
    ApplySeasonTheme(settings);
    return settings;
}

float GetTrailSpacing(const Settings& settings) {
    float spacing = kTrailSpacing;
    switch (settings.trailStyle) {
    case kTrailSnow: spacing = 15.0f; break;
    case kTrailFireworks: spacing = 9.0f; break;
    case kTrailButterflies: spacing = 26.0f; break;
    case kTrailStars: spacing = 18.0f; break;
    case kTrailBubbles: spacing = 19.0f; break;
    case kTrailLeaves: spacing = 24.0f; break;
    case kTrailHearts: spacing = 22.0f; break;
    }
    return spacing * 100.0f / settings.trailDensity;
}

size_t GetTrailPointLimit(const Settings& settings) {
    switch (settings.trailStyle) {
    case kTrailButterflies:
    case kTrailLeaves:
    case kTrailHearts:
        return 100;
    case kTrailNeon:
        return 220;
    default:
        return 150;
    }
}

void StampGlow(std::uint32_t* pixels, int width, int height,
               float centerX, float centerY, float radiusX, float radiusY,
               float angle, Color color, float peakAlpha,
               const std::array<float, 256>& falloffLut) {
    const float c = std::cos(angle);
    const float s = std::sin(angle);
    const int extent = static_cast<int>(std::ceil(std::max(radiusX, radiusY) + 2.0f));
    const int x0 = std::max(0, static_cast<int>(centerX) - extent);
    const int x1 = std::min(width - 1, static_cast<int>(centerX) + extent);
    const int y0 = std::max(0, static_cast<int>(centerY) - extent);
    const int y1 = std::min(height - 1, static_cast<int>(centerY) + extent);

    for (int y = y0; y <= y1; ++y) {
        for (int x = x0; x <= x1; ++x) {
            const float dx = static_cast<float>(x) - centerX;
            const float dy = static_cast<float>(y) - centerY;
            const float rx = (dx * c + dy * s) / radiusX;
            const float ry = (-dx * s + dy * c) / radiusY;
            const float distanceSquared = rx * rx + ry * ry;
            if (distanceSquared >= 1.0f) continue;

            const int falloffIndex = static_cast<int>((1.0f - distanceSquared) * 255.0f);
            const BYTE alpha = static_cast<BYTE>(std::clamp(
                peakAlpha * falloffLut[falloffIndex], 0.0f, 255.0f));
            const std::uint32_t addR = static_cast<std::uint32_t>(color.r) * alpha / 255;
            const std::uint32_t addG = static_cast<std::uint32_t>(color.g) * alpha / 255;
            const std::uint32_t addB = static_cast<std::uint32_t>(color.b) * alpha / 255;
            std::uint32_t& pixel = pixels[y * width + x];
            const std::uint32_t oldA = (pixel >> 24) & 0xff;
            const std::uint32_t oldR = (pixel >> 16) & 0xff;
            const std::uint32_t oldG = (pixel >> 8) & 0xff;
            const std::uint32_t oldB = pixel & 0xff;
            pixel = (std::min(255u, oldA + alpha) << 24) |
                    (std::min(255u, oldR + addR) << 16) |
                    (std::min(255u, oldG + addG) << 8) |
                    std::min(255u, oldB + addB);
        }
    }
}

// ===== GALAXY NEON ENGINE BEGIN =====
// Procedural "outlined neon" pointers: every shape is a vector path that is
// stroked with an anti-aliased white-hot core and a soft glow. The colour of
// every pixel comes from a gradient that slowly rotates and flows, so the
// colours circle through the whole outline. Each pointer role also has its
// own small animation (comet sweeps, spinners, nudging arrow heads, ...).

struct Vec2 { float x, y; };
using Path = std::vector<Vec2>;
struct RgbF { float r, g, b; };

constexpr float kGxPi = 3.14159265f;
constexpr float kGxTau = 6.28318531f;

inline float GxFract(float v) { return v - std::floor(v); }
inline float GxClamp01(float v) { return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v); }
inline RgbF GxLerp(RgbF a, RgbF b, float t) {
    return {a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t, a.b + (b.b - a.b) * t};
}
inline Vec2 GxLerp(Vec2 a, Vec2 b, float t) {
    return {a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t};
}

// Cyclic gradient built ONLY from the user's three chosen colours:
// primary -> secondary -> tertiary -> secondary -> primary ...
RgbF GxCustomColor(const Settings& s, float u) {
    u = GxFract(u);
    float w = u < 0.5f ? u * 2.0f : (1.0f - u) * 2.0f;
    w = w * w * (3.0f - 2.0f * w);
    const RgbF a{static_cast<float>(s.primary.r), static_cast<float>(s.primary.g),
                 static_cast<float>(s.primary.b)};
    const RgbF b{static_cast<float>(s.secondary.r), static_cast<float>(s.secondary.g),
                 static_cast<float>(s.secondary.b)};
    const RgbF c{static_cast<float>(s.tertiary.r), static_cast<float>(s.tertiary.g),
                 static_cast<float>(s.tertiary.b)};
    return w < 0.5f ? GxLerp(a, b, w * 2.0f) : GxLerp(b, c, (w - 0.5f) * 2.0f);
}

// ---- path builders (unit coordinates, y grows downwards) -------------------
Path GxArc(float cx, float cy, float rx, float ry, float a0, float a1, int n) {
    Path p;
    p.reserve(n + 1);
    for (int i = 0; i <= n; ++i) {
        const float a = a0 + (a1 - a0) * i / n;
        p.push_back({cx + std::cos(a) * rx, cy + std::sin(a) * ry});
    }
    return p;
}

Path GxCircle(float cx, float cy, float r, int n = 44) {
    Path p = GxArc(cx, cy, r, r, 0.0f, kGxTau, n);
    p.pop_back();  // closed path: do not repeat the first point
    return p;
}

Path GxBezier(Vec2 a, Vec2 c, Vec2 b, int n) {
    Path p;
    for (int i = 0; i <= n; ++i) {
        const float t = static_cast<float>(i) / n;
        const float u = 1.0f - t;
        p.push_back({u * u * a.x + 2 * u * t * c.x + t * t * b.x,
                     u * u * a.y + 2 * u * t * c.y + t * t * b.y});
    }
    return p;
}

// Closed polygon with every corner rounded by a quadratic fillet.
Path GxRoundPoly(const Path& pts, float radius, int n = 5) {
    Path out;
    const size_t count = pts.size();
    for (size_t i = 0; i < count; ++i) {
        const Vec2 prev = pts[(i + count - 1) % count];
        const Vec2 cur = pts[i];
        const Vec2 next = pts[(i + 1) % count];
        Vec2 v1{prev.x - cur.x, prev.y - cur.y};
        Vec2 v2{next.x - cur.x, next.y - cur.y};
        const float l1 = std::sqrt(v1.x * v1.x + v1.y * v1.y);
        const float l2 = std::sqrt(v2.x * v2.x + v2.y * v2.y);
        if (l1 < 1e-4f || l2 < 1e-4f) { out.push_back(cur); continue; }
        const float r = std::min(radius, 0.48f * std::min(l1, l2));
        const Vec2 a{cur.x + v1.x / l1 * r, cur.y + v1.y / l1 * r};
        const Vec2 b{cur.x + v2.x / l2 * r, cur.y + v2.y / l2 * r};
        const Path corner = GxBezier(a, cur, b, n);
        out.insert(out.end(), corner.begin(), corner.end());
    }
    return out;
}

Path GxScaled(const Path& p, float k, float ox = 0.0f, float oy = 0.0f) {
    Path out = p;
    for (Vec2& v : out) { v.x = v.x * k + ox; v.y = v.y * k + oy; }
    return out;
}

// Moves the sharp tip of a rounded pointer shape back onto the hotspot.
void GxAlignTip(Path& p, float inset) {
    float best = 1e9f;
    Vec2 tip{0, 0};
    for (const Vec2& v : p) {
        if (v.x + v.y < best) { best = v.x + v.y; tip = v; }
    }
    for (Vec2& v : p) { v.x += inset - tip.x; v.y += inset - tip.y; }
}

// Distance behind a travelling head -> 1 at the head, 0 past the tail.
inline float GxComet(float u, float head, float tail) {
    const float d = GxFract(head - u);
    if (d >= tail) return 0.0f;
    const float k = 1.0f - d / tail;
    return k * k;
}

// ---- canvas ----------------------------------------------------------------
struct NeonCanvas {
    static constexpr int kLut = 160;
    int size = 0;
    float center = 0.0f;
    float reach = 12.0f;
    float lutScale = 1.0f;
    float lut[kLut];
    std::vector<float> fill, glow, core;

    void Init(int s, float sigma) {
        size = s;
        center = s * 0.5f;
        const size_t n = static_cast<size_t>(s) * s;
        fill.assign(n, 0.0f);
        glow.assign(n, 0.0f);
        core.assign(n, 0.0f);
        reach = std::max(4.0f, sigma * 4.6f);
        lutScale = (kLut - 1) / reach;
        for (int i = 0; i < kLut; ++i) {
            const float d = i / lutScale;
            const float fade = 1.0f - (d / reach) * (d / reach);
            lut[i] = (0.70f * std::exp(-d / (0.50f * sigma)) +
                      0.42f * std::exp(-d / (1.9f * sigma))) *
                     std::max(0.0f, fade);
        }
    }

    void Seg(Vec2 a, Vec2 b, float hw, float g0, float g1) {
        const float pad = hw + reach + 1.0f;
        const int x0 = std::max(0, static_cast<int>(std::floor(std::min(a.x, b.x) + center - pad)));
        const int x1 = std::min(size - 1, static_cast<int>(std::ceil(std::max(a.x, b.x) + center + pad)));
        const int y0 = std::max(0, static_cast<int>(std::floor(std::min(a.y, b.y) + center - pad)));
        const int y1 = std::min(size - 1, static_cast<int>(std::ceil(std::max(a.y, b.y) + center + pad)));
        const float dx = b.x - a.x, dy = b.y - a.y;
        const float l2 = dx * dx + dy * dy;
        const float inv = l2 > 1e-6f ? 1.0f / l2 : 0.0f;
        const float maxD = hw + reach;
        const float maxD2 = maxD * maxD;
        for (int y = y0; y <= y1; ++y) {
            const float py = y + 0.5f - center;
            for (int x = x0; x <= x1; ++x) {
                const float px = x + 0.5f - center;
                float t = ((px - a.x) * dx + (py - a.y) * dy) * inv;
                t = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
                const float qx = a.x + dx * t - px;
                const float qy = a.y + dy * t - py;
                const float d2 = qx * qx + qy * qy;
                if (d2 > maxD2) continue;
                const float gain = g0 + (g1 - g0) * t;
                if (gain <= 0.003f) continue;
                const float d = std::sqrt(d2);
                const float cov = GxClamp01(hw + 0.5f - d) * gain;
                const float ed = d > hw ? d - hw : 0.0f;
                const int li = std::min(kLut - 1, static_cast<int>(ed * lutScale));
                const float gl = lut[li] * gain;
                const size_t idx = static_cast<size_t>(y) * size + x;
                if (cov > core[idx]) core[idx] = cov;
                if (gl > glow[idx]) glow[idx] = gl;
            }
        }
    }

    // Even-odd polygon fill, 4 sub-scanlines per pixel row for soft edges.
    void FillPoly(const std::vector<Vec2>& poly) {
        const size_t n = poly.size();
        if (n < 3) return;
        float minY = 1e9f, maxY = -1e9f;
        for (const Vec2& v : poly) { minY = std::min(minY, v.y); maxY = std::max(maxY, v.y); }
        const int y0 = std::max(0, static_cast<int>(std::floor(minY + center)));
        const int y1 = std::min(size - 1, static_cast<int>(std::ceil(maxY + center)));
        std::vector<float> row(size);
        std::vector<float> xs;
        for (int y = y0; y <= y1; ++y) {
            std::fill(row.begin(), row.end(), 0.0f);
            for (int sub = 0; sub < 4; ++sub) {
                const float sy = y + (sub + 0.5f) * 0.25f - center;
                xs.clear();
                for (size_t i = 0; i < n; ++i) {
                    const Vec2 a = poly[i], b = poly[(i + 1) % n];
                    if ((a.y <= sy && b.y > sy) || (b.y <= sy && a.y > sy)) {
                        xs.push_back(a.x + (sy - a.y) / (b.y - a.y) * (b.x - a.x) + center);
                    }
                }
                std::sort(xs.begin(), xs.end());
                for (size_t k = 0; k + 1 < xs.size(); k += 2) {
                    const float xa = std::max(0.0f, xs[k]);
                    const float xb = std::min(static_cast<float>(size), xs[k + 1]);
                    for (int px = static_cast<int>(xa); px < size && px < xb; ++px) {
                        const float ov = std::min(xb, px + 1.0f) - std::max(xa, static_cast<float>(px));
                        if (ov > 0.0f) row[px] += ov * 0.25f;
                    }
                }
            }
            for (int x = 0; x < size; ++x) {
                float& f = fill[static_cast<size_t>(y) * size + x];
                f = std::max(f, std::min(1.0f, row[x]));
            }
        }
    }
};

constexpr int kVizBands = 12;
float g_vizBands[kVizBands] = {};  // 0..1 per frequency band (visualizer)
float g_vizAmount = 0.0f;          // 0 = lines do not vibrate

struct GalaxyPainter {
    NeonCanvas& cv;
    float s;     // pixels per unit
    float tm;    // seconds
    float rot;   // rotation (radians) around the hotspot
    float boost; // extra brightness (mouse pressed)

    Vec2 X(Vec2 p) const {
        const float c = std::cos(rot), sn = std::sin(rot);
        return {(p.x * c - p.y * sn) * s, (p.x * sn + p.y * c) * s};
    }

    // Audio visualizer: a copy of the outline with evenly spaced points, each
    // moved sideways. Every stretch follows a different frequency band, so the
    // straight sides ripple as well. Empty for shapes too small to vibrate.
    Path Vibrate(const Path& unit, bool closed) const {
        const size_t n = unit.size();
        const size_t segs = closed ? n : n - 1;
        std::vector<float> cum(segs + 1, 0.0f);
        for (size_t i = 0; i < segs; ++i) {
            const Vec2 a = unit[i], b = unit[(i + 1) % n];
            cum[i + 1] = cum[i] + std::hypot(b.x - a.x, b.y - a.y);
        }
        const float total = cum[segs];
        if (total < 10.0f) return {};
        const int count = static_cast<int>(std::ceil(total / 1.5f));
        const float waves = std::max(1.0f, std::round(total / 7.0f));
        Path out;
        out.reserve(count + 1);
        size_t seg = 0;
        for (int i = 0; i < count + (closed ? 0 : 1); ++i) {
            const float u = static_cast<float>(i) / count;
            const float d = u * total;
            while (seg + 1 < segs && cum[seg + 1] < d) ++seg;
            const Vec2 a = unit[seg], b = unit[(seg + 1) % n];
            const float len = std::max(cum[seg + 1] - cum[seg], 1e-4f);
            Vec2 q = GxLerp(a, b, GxClamp01((d - cum[seg]) / len));
            const float pos = u * (kVizBands - 1);
            const int band = std::min(kVizBands - 2, static_cast<int>(pos));
            const float level = g_vizBands[band] +
                (g_vizBands[band + 1] - g_vizBands[band]) * (pos - band);
            const float shift = g_vizAmount * level * 2.4f *
                std::sin(tm * 46.0f + u * waves * kGxTau);
            q.x += -(b.y - a.y) / len * shift;
            q.y += (b.x - a.x) / len * shift;
            out.push_back(q);
        }
        return out;
    }

    template <class F>
    void Stroke(const Path& unit, bool closed, float hwUnits, F&& gain) {
        if (unit.size() < 2) return;
        const Path shaken = g_vizAmount > 0.001f ? Vibrate(unit, closed) : Path{};
        const Path& path = shaken.empty() ? unit : shaken;
        const size_t n = path.size();
        std::vector<Vec2> px(n);
        for (size_t i = 0; i < n; ++i) px[i] = X(path[i]);
        const size_t segs = closed ? n : n - 1;
        std::vector<float> cum(segs + 1, 0.0f);
        for (size_t i = 0; i < segs; ++i) {
            const Vec2 a = px[i], b = px[(i + 1) % n];
            cum[i + 1] = cum[i] + std::sqrt((b.x - a.x) * (b.x - a.x) + (b.y - a.y) * (b.y - a.y));
        }
        const float total = cum[segs];
        if (total <= 0.0f) return;
        const float hw = std::max(0.85f, hwUnits * s);
        for (size_t i = 0; i < segs; ++i) {
            const Vec2 a = px[i], b = px[(i + 1) % n];
            const float len = cum[i + 1] - cum[i];
            const int k = std::max(1, static_cast<int>(std::ceil(len / 2.0f)));
            for (int j = 0; j < k; ++j) {
                const float t0 = static_cast<float>(j) / k, t1 = static_cast<float>(j + 1) / k;
                const float g0 = gain((cum[i] + len * t0) / total) * boost;
                const float g1 = gain((cum[i] + len * t1) / total) * boost;
                cv.Seg(GxLerp(a, b, t0), GxLerp(a, b, t1), hw, g0, g1);
            }
        }
    }
    void Stroke(const Path& unit, bool closed, float hwUnits, float flatGain = 1.0f) {
        Stroke(unit, closed, hwUnits, [flatGain](float) { return flatGain; });
    }
    void Fill(const Path& unit) {
        std::vector<Vec2> px(unit.size());
        for (size_t i = 0; i < unit.size(); ++i) px[i] = X(unit[i]);
        cv.FillPoly(px);
    }
    // A comet-like travelling highlight over a dim base.
    auto Sweep(float speed, float tail, float base, float amount, float phase = 0.0f) const {
        const float head = GxFract(tm * speed + phase);
        return [head, tail, base, amount](float u) {
            return base + amount * GxComet(u, head, tail);
        };
    }
    void Sparkle(float x, float y, float size, float phase) {
        float v = std::sin(tm * 1.7f + phase);
        if (v <= 0.0f) return;
        v = v * v * v * v;
        const float r = size * (0.55f + 0.45f * v);
        Stroke({{x - r, y}, {x + r, y}}, false, 0.42f, v);
        Stroke({{x, y - r}, {x, y + r}}, false, 0.42f, v);
    }
};

// Chevron arrow head at `tip` pointing along `dir` (radians).
Path GxChevron(Vec2 tip, float dir, float len, float spread = 0.78f) {
    return {{tip.x - std::cos(dir - spread) * len, tip.y - std::sin(dir - spread) * len},
            tip,
            {tip.x - std::cos(dir + spread) * len, tip.y - std::sin(dir + spread) * len}};
}

Path GxArrowShape() {
    // Rounded triangle (no tail): vertical left edge, tip on the hotspot.
    Path p = GxRoundPoly({{0.0f, 0.0f}, {2.0f, 31.0f}, {26.0f, 16.5f}}, 5.5f, 6);
    GxAlignTip(p, 0.6f);
    return p;
}

Path GxHandShape() {
    // Fingertip of the index finger sits on the hotspot (0,0).
    Path p = GxRoundPoly(
        {{-3.4f, 0.0f}, {3.4f, 0.0f}, {3.4f, 11.0f}, {9.4f, 11.0f}, {9.4f, 13.0f},
         {15.4f, 13.0f}, {15.4f, 15.5f}, {21.0f, 15.5f}, {21.0f, 26.0f}, {16.0f, 33.0f},
         {1.0f, 33.0f}, {-5.5f, 26.0f}, {-12.0f, 18.0f}, {-9.4f, 15.0f}, {-3.4f, 20.5f}},
        2.4f, 4);
    return p;
}

void GalaxyPaintRole(GalaxyPainter& g, CursorRole role, float tm) {
    const float breathe = 0.9f + 0.1f * std::sin(tm * 2.3f);
    const float hw = 1.15f;

    auto arrowAt = [&](float k, float ox, float oy) {
        const Path shape = GxScaled(GxArrowShape(), k, ox, oy);
        g.Fill(shape);
        g.Stroke(shape, true, hw, g.Sweep(0.26f, 0.34f, 0.74f * breathe, 0.95f));
    };

    switch (role) {
    case kCursorUnknown:
    case kCursorArrow:
        arrowAt(1.0f, 0.0f, 0.0f);
        break;

    case kCursorResizeAll: {
        const float pulse = 21.0f + 1.2f * std::sin(tm * 3.2f);
        for (int axis = 0; axis < 2; ++axis) {
            const float angle = axis * kGxPi * 0.5f;
            const Vec2 dir{std::cos(angle), std::sin(angle)};
            const Vec2 start{-dir.x * pulse, -dir.y * pulse};
            const Vec2 end{dir.x * pulse, dir.y * pulse};
            g.Stroke({start, end}, false, 1.1f, g.Sweep(0.5f, 0.42f, 0.62f, 0.9f, axis * 0.5f));
            g.Stroke(GxChevron(start, angle + kGxPi, 6.5f), false, 1.15f, 0.95f);
            g.Stroke(GxChevron(end, angle, 6.5f), false, 1.15f, 0.95f);
        }
        break;
    }

    case kCursorIcon: {
        const Path back = GxRoundPoly(
            {{-11.0f, -12.0f}, {5.0f, -12.0f}, {5.0f, 5.0f}, {-11.0f, 5.0f}},
            1.6f, 4);
        const Path front = GxRoundPoly(
            {{-5.0f, -6.0f}, {11.0f, -6.0f}, {11.0f, 11.0f}, {-5.0f, 11.0f}},
            1.6f, 4);
        g.Stroke(back, true, 1.0f, 0.7f * breathe);
        g.Fill(front);
        g.Stroke(front, true, 1.1f, g.Sweep(0.28f, 0.38f, 0.72f * breathe, 0.9f));
        g.Sparkle(13.0f, -10.0f, 3.2f, tm);
        break;
    }

    case kCursorBusy: {
        g.Stroke(GxCircle(0, 0, 15.5f), true, 1.15f, g.Sweep(0.55f, 0.60f, 0.26f, 1.15f, 0.0f));
        break;
    }

    case kCursorWorking: {
        arrowAt(0.86f, 0.0f, 0.0f);
        const float cx = 27.0f, cy = 3.0f;
        g.Stroke(GxCircle(cx, cy, 5.6f, 30), true, 0.95f, g.Sweep(0.8f, 0.55f, 0.22f, 1.15f));
        break;
    }

    case kCursorHelp: {
        Path q = GxArc(0.0f, -6.6f, 6.4f, 6.4f, kGxPi + 0.42f, kGxTau + 0.95f, 22);
        const Vec2 end = q.back();
        const Path tail = GxBezier(end, {0.8f, 1.6f}, {0.0f, 4.4f}, 8);
        q.insert(q.end(), tail.begin() + 1, tail.end());
        q.push_back({0.0f, 6.0f});
        g.Stroke(q, false, hw, g.Sweep(0.3f, 0.5f, 0.78f * breathe, 0.95f));
        g.Stroke(GxCircle(0.0f, 11.4f, 1.0f, 12), true, 0.95f, 0.8f + 0.5f * std::sin(tm * 3.4f));
        break;
    }

    case kCursorText: {
        const float blink = 0.72f + 0.28f * std::sin(tm * 3.2f);
        g.Stroke({{0.0f, -14.0f}, {0.0f, 14.0f}}, false, 1.25f, g.Sweep(0.45f, 0.45f, 0.7f * blink, 1.0f));
        g.Stroke({{-5.2f, -14.0f}, {5.2f, -14.0f}}, false, 1.15f, 0.9f * blink);
        g.Stroke({{-5.2f, 14.0f}, {5.2f, 14.0f}}, false, 1.15f, 0.9f * blink);
        break;
    }

    case kCursorPrecision: {
        const float gap = 4.6f + 1.1f * std::sin(tm * 2.6f);
        const float arm = 17.0f;
        const float gains = 0.95f;
        g.Stroke({{-arm, 0.0f}, {-gap, 0.0f}}, false, 1.1f, gains);
        g.Stroke({{gap, 0.0f}, {arm, 0.0f}}, false, 1.1f, gains);
        g.Stroke({{0.0f, -arm}, {0.0f, -gap}}, false, 1.1f, gains);
        g.Stroke({{0.0f, gap}, {0.0f, arm}}, false, 1.1f, gains);
        g.Stroke(GxCircle(0, 0, 0.9f, 10), true, 0.8f, 0.7f + 0.5f * std::sin(tm * 4.0f));
        break;
    }

    case kCursorPen: {
        const float c = 0.70710678f;
        const Vec2 d{c, -c}, n{c, c};
        auto at = [&](float along, float side) {
            return Vec2{d.x * along + n.x * side, d.y * along + n.y * side};
        };
        const Path body = GxRoundPoly({at(0, 0), at(7.5f, 3.7f), at(27.0f, 3.7f),
                                       at(27.0f, -3.7f), at(7.5f, -3.7f)}, 1.5f, 4);
        g.Fill(body);
        g.Stroke(body, true, 1.05f, g.Sweep(0.3f, 0.4f, 0.74f * breathe, 0.95f));
        g.Stroke({at(7.5f, 3.7f), at(7.5f, -3.7f)}, false, 0.8f, 0.7f);
        g.Stroke({at(22.0f, 3.7f), at(22.0f, -3.7f)}, false, 0.8f, 0.7f);
        break;
    }

    case kCursorAlternate: {
        const float bob = 1.2f * std::sin(tm * 3.0f);
        g.Stroke({{0.0f, 31.0f}, {0.0f, 1.0f + bob}}, false, 1.2f,
                 g.Sweep(-0.7f, 0.4f, 0.55f, 1.0f));
        g.Stroke(GxChevron({0.0f, 0.6f + bob}, -kGxPi * 0.5f, 10.0f), false, 1.2f, 0.95f * breathe);
        break;
    }

    case kCursorMove: {
        const float nudge = 1.4f * std::sin(tm * 3.0f);
        for (int i = 0; i < 4; ++i) {
            const float a = -kGxPi * 0.5f + kGxPi * 0.5f * i;
            const Vec2 dir{std::cos(a), std::sin(a)};
            const float len = 21.0f + nudge;
            g.Stroke({{dir.x * 3.5f, dir.y * 3.5f}, {dir.x * len, dir.y * len}}, false, 1.1f,
                     g.Sweep(0.5f, 0.45f, 0.62f, 1.0f, i * 0.25f));
            g.Stroke(GxChevron({dir.x * (len + 1.5f), dir.y * (len + 1.5f)}, a, 6.2f), false, 1.15f, 0.95f);
        }
        break;
    }

    case kCursorResizeHorizontal:
    case kCursorResizeVertical:
    case kCursorResizeDiagonal1:
    case kCursorResizeDiagonal2: {
        float a = 0.0f;
        if (role == kCursorResizeVertical) a = kGxPi * 0.5f;
        if (role == kCursorResizeDiagonal1) a = kGxPi * 0.25f;
        if (role == kCursorResizeDiagonal2) a = -kGxPi * 0.25f;
        const Vec2 d{std::cos(a), std::sin(a)};
        const float half = 21.0f;
        const float nudge = 1.3f * std::sin(tm * 3.4f);
        const Vec2 pa{-d.x * (half + nudge), -d.y * (half + nudge)};
        const Vec2 pb{d.x * (half + nudge), d.y * (half + nudge)};
        // ping-pong spark along the shaft
        const float ping = 0.5f - 0.5f * std::cos(tm * 2.2f);
        g.Stroke({pa, pb}, false, 1.1f, [&](float u) {
            return 0.62f + 1.0f * GxComet(u, ping + 0.18f, 0.36f) + 0.5f * GxComet(1.0f - u, 1.0f - ping + 0.18f, 0.0f);
        });
        g.Stroke(GxChevron(pa, a + kGxPi, 7.0f), false, 1.2f, 0.95f);
        g.Stroke(GxChevron(pb, a, 7.0f), false, 1.2f, 0.95f);
        break;
    }

    case kCursorUnavailable: {
        g.Stroke(GxCircle(0, 0, 15.5f), true, 1.2f, g.Sweep(0.45f, 0.55f, 0.55f, 0.9f));
        const float pulse = 0.75f + 0.25f * std::sin(tm * 3.6f);
        g.Stroke({{-11.0f, -11.0f}, {11.0f, 11.0f}}, false, 1.2f, pulse);
        break;
    }

    case kCursorLink: {
        const Path hand = GxHandShape();
        g.Fill(hand);
        g.Stroke(hand, true, 1.05f, g.Sweep(0.24f, 0.3f, 0.74f * breathe, 0.95f));
        g.Stroke({{3.4f, 12.5f}, {3.4f, 19.0f}}, false, 0.75f, 0.5f);
        g.Stroke({{9.4f, 14.5f}, {9.4f, 20.0f}}, false, 0.75f, 0.5f);
        g.Stroke({{15.4f, 17.0f}, {15.4f, 21.0f}}, false, 0.75f, 0.5f);
        break;
    }

    case kCursorPin: {
        // The tip of the pin is the hotspot; the ripple sits on the "ground".
        const Vec2 c{0.0f, -18.0f};
        const float r = 9.0f;
        Path pin = GxArc(c.x, c.y, r, r, 2.6180f, 6.8068f, 26);  // 150deg -> 390deg
        pin.push_back({0.0f, 0.0f});
        const Path body = GxRoundPoly(pin, 2.0f, 4);
        g.Fill(body);
        g.Stroke(body, true, 1.1f, g.Sweep(0.28f, 0.4f, 0.74f * breathe, 0.95f));
        g.Stroke(GxCircle(c.x, c.y, 3.6f + 0.5f * std::sin(tm * 3.0f), 20), true, 1.0f, 0.9f);
        break;
    }

    case kCursorPerson: {
        const float bob = 0.5f * std::sin(tm * 2.6f);
        g.Stroke(GxCircle(0.0f, -9.0f + bob, 5.6f, 28), true, 1.15f, g.Sweep(0.35f, 0.5f, 0.78f * breathe, 0.9f));
        Path body = GxArc(0.0f, 12.5f, 12.5f, 12.5f, kGxPi, kGxTau, 20);
        g.Fill(body);
        g.Stroke(body, true, 1.15f, g.Sweep(-0.3f, 0.5f, 0.78f * breathe, 0.9f, 0.4f));
        break;
    }
    }
}

float g_pointerLean = 0.0f;  // rotation of the Galaxy pointer in the last frame

// Draws the current pointer role into the premultiplied-alpha pixel buffer.
void DrawCursorStateGalaxy(std::uint32_t* pixels, int width, int height,
                           int left, int top, POINT cursor, CursorRole role,
                           const Settings& settings, bool pressed,
                           bool rotatingGradient, bool overlayOnly) {
    static NeonCanvas canvas;
    static float swayState = 0.0f;
    static float pressState = 0.0f;
    static int prevX = 0;
    static bool havePrev = false;

    const float tm = g_phase / 3.0f;
    const float scale = settings.cursorSize / 100.0f;
    const float blur = settings.blur / 100.0f;
    const float intensity = std::clamp(settings.intensity / 100.0f, 0.1f, 2.0f);
    const float speed = settings.colorSpeed / 100.0f;

    // Smoothed inertia sway and press squeeze.
    const int dx = havePrev ? cursor.x - prevX : 0;
    prevX = cursor.x;
    havePrev = true;
    const float swayTarget = std::clamp(dx * 0.035f, -0.30f, 0.30f);
    swayState += (swayTarget - swayState) * 0.2f;
    pressState += ((pressed ? 1.0f : 0.0f) - pressState) * 0.3f;

    const float sigma = (1.1f + 2.7f * blur) * std::max(0.6f, scale);
    const int half = static_cast<int>(std::ceil(46.0f * scale + sigma * 4.6f)) + 4;
    canvas.Init(half * 2, sigma);

    GalaxyPainter painter{canvas, scale * (1.0f - 0.06f * pressState), tm, 0.0f,
                          1.0f + 0.35f * pressState};
    const bool swaying = role == kCursorArrow || role == kCursorUnknown ||
                         role == kCursorWorking || role == kCursorLink;
    painter.rot = swaying ? swayState : 0.0f;
    g_pointerLean = painter.rot;
    GalaxyPaintRole(painter, role, tm);

    // Colour field: a gradient whose direction rotates and whose phase flows.
    const float theta = 0.785f +
        (rotatingGradient ? tm * 0.55f * speed : 0.0f);
    const float ct = std::cos(theta), st = std::sin(theta);
    const float span = 30.0f * std::max(0.6f, scale);
    const float flow = rotatingGradient ? tm * 0.11f * speed : 0.0f;
    const float glowStrength = std::min(1.6f, 1.25f * intensity);

    const int baseX = cursor.x - left - half;
    const int baseY = cursor.y - top - half;
    for (int iy = 0; iy < canvas.size; ++iy) {
        const int py = baseY + iy;
        if (py < 0 || py >= height) continue;
        for (int ix = 0; ix < canvas.size; ++ix) {
            const int pxl = baseX + ix;
            if (pxl < 0 || pxl >= width) continue;
            const size_t ci = static_cast<size_t>(iy) * canvas.size + ix;
            const float f = canvas.fill[ci], gl = canvas.glow[ci], co = canvas.core[ci];
            if (f <= 0.004f && gl <= 0.004f && co <= 0.004f) continue;

            const float lx = ix + 0.5f - canvas.center;
            const float ly = iy + 0.5f - canvas.center;
            const float u = 0.5f + 0.5f * (lx * ct + ly * st) / span + flow;
            const RgbF pal = rotatingGradient
                ? GxCustomColor(settings, u)
                : RgbF{static_cast<float>(settings.primary.r),
                       static_cast<float>(settings.primary.g),
                       static_cast<float>(settings.primary.b)};

            std::uint32_t& dst = pixels[static_cast<size_t>(py) * width + pxl];
            float A = static_cast<float>((dst >> 24) & 0xff);
            float R = static_cast<float>((dst >> 16) & 0xff);
            float G = static_cast<float>((dst >> 8) & 0xff);
            float B = static_cast<float>(dst & 0xff);

            if (rotatingGradient && !overlayOnly && f > 0.004f) {
                if (settings.pointerFill == kPointerFillDark) {
                    const float fa = f * 0.93f;
                    R = R * (1.0f - fa) + 4.0f * fa;
                    G = G * (1.0f - fa) + 6.0f * fa;
                    B = B * (1.0f - fa) + 16.0f * fa;
                    A = A * (1.0f - fa) + 255.0f * fa;
                } else if (settings.pointerFill == kPointerFillTint) {
                    // Faint premultiplied tint that still lets the screen show through.
                    const float fa = f * 0.14f;
                    R += pal.r * fa; G += pal.g * fa; B += pal.b * fa;
                    A += 255.0f * fa;
                }
            }
            if (gl > 0.004f) {  // additive neon glow
                const float ga = std::min(1.0f, gl) * glowStrength;
                R += pal.r * ga; G += pal.g * ga; B += pal.b * ga; A += 255.0f * ga;
            }
            if (co > 0.004f) {  // hot core, whitened where the highlight is strongest
                const float ca = std::min(1.0f, co);
                const float white = std::clamp(0.26f + 0.5f * std::max(0.0f, co - 0.85f), 0.0f, 0.82f);
                const RgbF c = GxLerp(pal, RgbF{255.0f, 255.0f, 255.0f}, white);
                R = R * (1.0f - ca) + c.r * ca;
                G = G * (1.0f - ca) + c.g * ca;
                B = B * (1.0f - ca) + c.b * ca;
                A = A * (1.0f - ca) + 255.0f * ca;
            }
            A = std::min(255.0f, A);
            R = std::min(A, R); G = std::min(A, G); B = std::min(A, B);
            dst = (static_cast<std::uint32_t>(A) << 24) |
                  (static_cast<std::uint32_t>(R) << 16) |
                  (static_cast<std::uint32_t>(G) << 8) |
                  static_cast<std::uint32_t>(B);
        }
    }
}
// ===== GALAXY NEON ENGINE END =====

void DrawCursorState(std::uint32_t* pixels, int width, int height,
                    int left, int top, POINT cursor, CursorRole role,
                    const Settings& settings,
                    const std::array<float, 256>& falloffLut) {
    constexpr float twoPi = 6.2831853f;
    const float centerX = static_cast<float>(cursor.x - left);
    const float centerY = static_cast<float>(cursor.y - top);
    const float scale = settings.cursorSize / 100.0f;
    const float intensity = settings.intensity / 100.0f;
    const Color colors[] = {
        settings.primary, settings.secondary, settings.tertiary
    };

    auto stamp = [&](float x, float y, float radiusX, float radiusY,
                     Color color, float alpha, float angle = 0.0f) {
        StampGlow(pixels, width, height,
                  centerX + x * scale, centerY + y * scale,
                  std::max(1.0f, radiusX * scale),
                  std::max(1.0f, radiusY * scale), angle, color,
                  alpha * intensity, falloffLut);
    };
    auto line = [&](float x1, float y1, float x2, float y2,
                    float thickness, Color color, float alpha,
                    float phaseOffset = 0.0f) {
        const float dx = x2 - x1;
        const float dy = y2 - y1;
        const float distance = std::sqrt(dx * dx + dy * dy);
        const int steps = std::max(
            1, static_cast<int>(std::ceil(distance /
                std::max(thickness * 0.65f, 1.0f))));
        for (int step = 0; step <= steps; ++step) {
            const float amount = static_cast<float>(step) / steps;
            const float phase = amount * twoPi + phaseOffset - g_phase * 2.8f;
            const float pulse = 0.55f + 0.45f * (0.5f + 0.5f * std::cos(phase));
            const Color flowColor = MixThree(
                settings.primary, settings.secondary, settings.tertiary,
                0.5f + 0.5f * std::sin(phase * 0.42f + g_phase));
            const float x = x1 + dx * amount;
            const float y = y1 + dy * amount;
            stamp(x, y, thickness * 2.0f, thickness * 2.0f,
                  Mix(color, settings.secondary, 0.45f),
                  alpha * 0.35f * pulse);
            stamp(x, y, thickness, thickness, flowColor,
                  alpha * (0.65f + pulse * 0.35f));
            if (pulse > 0.94f) {
                stamp(x, y, thickness * 1.8f, thickness * 1.8f,
                      settings.tertiary, alpha * 0.72f);
            }
        }
    };
    auto ring = [&](float offsetX, float offsetY, float radius,
                    int segments, float thickness, Color color,
                    float alpha, float rotation) {
        for (int i = 0; i < segments; ++i) {
            const float angle1 = rotation + twoPi * i / segments;
            const float angle2 = rotation + twoPi * (i + 1) / segments;
            line(offsetX + std::cos(angle1) * radius,
                 offsetY + std::sin(angle1) * radius,
                 offsetX + std::cos(angle2) * radius,
                 offsetY + std::sin(angle2) * radius,
                 thickness, color, alpha,
                 twoPi * i / segments);
        }
        const float cometAngle = rotation + g_phase * 1.8f;
        stamp(offsetX + std::cos(cometAngle) * radius,
              offsetY + std::sin(cometAngle) * radius,
              thickness * 2.0f, thickness * 2.0f,
              MixThree(settings.primary, settings.secondary, settings.tertiary,
                       0.5f + 0.5f * std::sin(g_phase + rotation)),
              alpha * 1.4f, cometAngle);
    };
    auto arrowHead = [&](float x, float y, float angle, Color color) {
        constexpr float headLength = 6.0f;
        constexpr float spread = 0.72f;
        line(x, y, x - std::cos(angle - spread) * headLength,
             y - std::sin(angle - spread) * headLength, 2.2f, color, 150.0f);
        line(x, y, x - std::cos(angle + spread) * headLength,
             y - std::sin(angle + spread) * headLength, 2.2f, color, 150.0f);
    };
    auto arrow = [&](float offsetX, float offsetY, float angle,
                     float arrowScale, Color color) {
        constexpr CursorPoint points[] = {
            {0.0f, 0.0f}, {0.0f, 28.0f}, {8.0f, 20.0f},
            {14.0f, 32.0f}, {18.0f, 30.0f}, {12.0f, 18.0f},
            {22.0f, 18.0f},
        };
        constexpr int pointCount = 7;
        const float c = std::cos(angle);
        const float s = std::sin(angle);
        for (int i = 0; i < pointCount; ++i) {
            const int next = (i + 1) % pointCount;
            const float x1 = offsetX +
                (points[i].x * c - points[i].y * s) * arrowScale;
            const float y1 = offsetY +
                (points[i].x * s + points[i].y * c) * arrowScale;
            const float x2 = offsetX +
                (points[next].x * c - points[next].y * s) * arrowScale;
            const float y2 = offsetY +
                (points[next].x * s + points[next].y * c) * arrowScale;
            line(x1, y1, x2, y2, 2.2f, color, 175.0f,
                 twoPi * i / pointCount);
        }
    };

    switch (role) {
    case kCursorBusy:
        ring(0.0f, 0.0f, 16.0f, 36, 2.0f, settings.primary,
             190.0f, -1.5707963f);
        break;
    case kCursorWorking:
        arrow(-5.0f, -12.0f, 0.0f, 0.72f, settings.primary);
        ring(18.0f, -8.0f, 5.0f, 22, 1.8f, settings.secondary,
             170.0f, g_phase);
        break;
    case kCursorHelp:
        ring(0.0f, -8.0f, 7.0f, 9, 2.0f, settings.primary,
             145.0f, -2.5f);
        line(6.0f, -3.0f, 0.0f, 3.0f, 2.0f, settings.secondary, 150.0f);
        stamp(0.0f, 8.0f, 2.2f, 2.2f, settings.tertiary, 170.0f);
        break;
    case kCursorText:
        line(0.0f, -16.0f, 0.0f, 16.0f, 2.0f, settings.primary, 170.0f);
        line(-6.0f, -16.0f, 6.0f, -16.0f, 2.0f, settings.secondary, 150.0f);
        line(-6.0f, 16.0f, 6.0f, 16.0f, 2.0f, settings.tertiary, 150.0f);
        ring(0.0f, 0.0f, 9.0f + 2.0f * std::sin(g_phase * 2.0f),
             16, 1.5f, settings.secondary, 70.0f, g_phase);
        break;
    case kCursorPrecision:
        line(-26.0f, 0.0f, -8.0f, 0.0f, 2.0f, settings.primary, 155.0f);
        line(8.0f, 0.0f, 26.0f, 0.0f, 2.0f, settings.secondary, 155.0f);
        line(0.0f, -26.0f, 0.0f, -8.0f, 2.0f, settings.tertiary, 155.0f);
        line(0.0f, 8.0f, 0.0f, 26.0f, 2.0f, settings.primary, 155.0f);
        ring(0.0f, 0.0f, 7.0f, 24, 1.5f, settings.secondary, 120.0f, g_phase);
        break;
    case kCursorAlternate:
        line(0.0f, 14.0f, 0.0f, -15.0f, 2.6f, settings.primary, 165.0f);
        arrowHead(0.0f, -15.0f, -1.5707963f, settings.secondary);
        line(-7.0f, 8.0f, 7.0f, 8.0f, 1.8f, settings.tertiary, 120.0f);
        break;
    case kCursorMove:
        for (int i = 0; i < 4; ++i) {
            const float angle = -1.5707963f + 1.5707963f * i;
            const float x = std::cos(angle);
            const float y = std::sin(angle);
            line(-x * 4.0f, -y * 4.0f, x * 22.0f, y * 22.0f,
                 2.1f, colors[i % 3], 145.0f);
            arrowHead(x * 22.0f, y * 22.0f, angle, colors[i % 3]);
        }
        break;
    case kCursorResizeAll:
        line(-22.0f, 0.0f, 22.0f, 0.0f, 2.3f, settings.primary, 165.0f);
        arrowHead(-22.0f, 0.0f, 3.1415926f, settings.secondary);
        arrowHead(22.0f, 0.0f, 0.0f, settings.tertiary);
        line(0.0f, -22.0f, 0.0f, 22.0f, 2.3f, settings.secondary, 165.0f);
        arrowHead(0.0f, -22.0f, -1.5707963f, settings.tertiary);
        arrowHead(0.0f, 22.0f, 1.5707963f, settings.primary);
        break;
    case kCursorIcon:
        line(-11.0f, -12.0f, 5.0f, -12.0f, 2.0f, settings.secondary, 145.0f);
        line(5.0f, -12.0f, 5.0f, 5.0f, 2.0f, settings.secondary, 145.0f);
        line(5.0f, 5.0f, -11.0f, 5.0f, 2.0f, settings.secondary, 145.0f);
        line(-11.0f, 5.0f, -11.0f, -12.0f, 2.0f, settings.secondary, 145.0f);
        line(-5.0f, -6.0f, 11.0f, -6.0f, 2.0f, settings.primary, 165.0f);
        line(11.0f, -6.0f, 11.0f, 11.0f, 2.0f, settings.tertiary, 165.0f);
        line(11.0f, 11.0f, -5.0f, 11.0f, 2.0f, settings.primary, 165.0f);
        line(-5.0f, 11.0f, -5.0f, -6.0f, 2.0f, settings.tertiary, 165.0f);
        break;
    case kCursorResizeHorizontal:
        line(-24.0f, 0.0f, 24.0f, 0.0f, 2.4f, settings.primary, 165.0f);
        arrowHead(-24.0f, 0.0f, 3.1415926f, settings.secondary);
        arrowHead(24.0f, 0.0f, 0.0f, settings.tertiary);
        break;
    case kCursorResizeVertical:
        line(0.0f, -24.0f, 0.0f, 24.0f, 2.4f, settings.primary, 165.0f);
        arrowHead(0.0f, -24.0f, -1.5707963f, settings.secondary);
        arrowHead(0.0f, 24.0f, 1.5707963f, settings.tertiary);
        break;
    case kCursorResizeDiagonal1:
    case kCursorResizeDiagonal2: {
        const float direction = role == kCursorResizeDiagonal1
            ? 0.7853981f : -0.7853981f;
        const float x = std::cos(direction);
        const float y = std::sin(direction);
        line(-x * 23.0f, -y * 23.0f, x * 23.0f, y * 23.0f,
             2.4f, settings.primary, 165.0f);
        arrowHead(-x * 23.0f, -y * 23.0f,
                  direction + 3.1415926f, settings.secondary);
        arrowHead(x * 23.0f, y * 23.0f, direction, settings.tertiary);
        break;
    }
    case kCursorUnavailable:
        ring(0.0f, 0.0f, 18.0f, 28, 2.0f, settings.secondary, 155.0f, g_phase);
        line(-13.0f, 13.0f, 13.0f, -13.0f, 3.0f, settings.primary, 190.0f);
        break;
    case kCursorLink:
        line(-9.0f, 11.0f, -9.0f, -5.0f, 2.0f, settings.primary, 160.0f);
        line(-9.0f, -5.0f, -7.0f, -8.0f, 2.0f, settings.secondary, 160.0f);
        line(-7.0f, -8.0f, -5.0f, -7.0f, 2.0f, settings.tertiary, 160.0f);
        line(-5.0f, -7.0f, -5.0f, 3.0f, 2.0f, settings.primary, 160.0f);
        line(-5.0f, 3.0f, -3.0f, -11.0f, 2.0f, settings.secondary, 160.0f);
        line(-3.0f, -11.0f, 0.0f, -12.0f, 2.0f, settings.tertiary, 160.0f);
        line(0.0f, -12.0f, 1.0f, 2.0f, 2.0f, settings.primary, 160.0f);
        line(1.0f, 2.0f, 3.0f, -8.0f, 2.0f, settings.secondary, 160.0f);
        line(3.0f, -8.0f, 6.0f, -8.0f, 2.0f, settings.tertiary, 160.0f);
        line(6.0f, -8.0f, 7.0f, 3.0f, 2.0f, settings.primary, 160.0f);
        line(7.0f, 3.0f, 9.0f, -4.0f, 2.0f, settings.secondary, 160.0f);
        line(9.0f, -4.0f, 12.0f, -3.0f, 2.0f, settings.tertiary, 160.0f);
        line(12.0f, -3.0f, 11.0f, 10.0f, 2.0f, settings.primary, 160.0f);
        line(11.0f, 10.0f, 7.0f, 16.0f, 2.0f, settings.secondary, 160.0f);
        line(7.0f, 16.0f, -3.0f, 17.0f, 2.0f, settings.tertiary, 160.0f);
        line(-3.0f, 17.0f, -9.0f, 11.0f, 2.0f, settings.primary, 160.0f);
        break;
    case kCursorPin:
        ring(0.0f, -8.0f, 7.0f, 20, 2.0f, settings.primary, 165.0f, g_phase);
        line(-5.0f, -3.0f, 0.0f, 14.0f, 2.4f, settings.secondary, 155.0f);
        line(5.0f, -3.0f, 0.0f, 14.0f, 2.4f, settings.tertiary, 155.0f);
        break;
    case kCursorPen:
        line(0.0f, 0.0f, 22.0f, -22.0f, 2.6f, settings.primary, 165.0f);
        line(0.0f, 0.0f, 5.0f, -2.0f, 2.0f, settings.secondary, 155.0f);
        break;
    case kCursorPerson:
        ring(0.0f, -10.0f, 5.0f, 16, 2.0f, settings.primary, 165.0f, g_phase);
        line(-12.0f, 13.0f, -8.0f, 4.0f, 2.5f, settings.secondary, 155.0f);
        line(-8.0f, 4.0f, 8.0f, 4.0f, 2.5f, settings.tertiary, 155.0f);
        line(8.0f, 4.0f, 12.0f, 13.0f, 2.5f, settings.primary, 155.0f);
        break;
    case kCursorUnknown:
    case kCursorArrow:
        arrow(0.0f, 0.0f, 0.0f, 1.0f, settings.primary);
        break;
    }
}

void DrawCursorOrbit(std::uint32_t* pixels, int width, int height,
                     int left, int top, POINT cursor,
                     const Settings& settings,
                     const std::array<float, 256>& falloffLut) {
    constexpr float twoPi = 6.2831853f;
    const float centerX = static_cast<float>(cursor.x - left);
    const float centerY = static_cast<float>(cursor.y - top);
    const float scale = settings.cursorSize / 100.0f;
    const float intensity = settings.intensity / 100.0f;
    const Color colors[] = {
        settings.primary, settings.secondary, settings.tertiary
    };

    auto stamp = [&](float x, float y, float radius, Color color, float alpha) {
        StampGlow(pixels, width, height,
                  centerX + x * scale, centerY + y * scale,
                  std::max(1.0f, radius * scale),
                  std::max(1.0f, radius * scale), 0.0f, color,
                  alpha * intensity, falloffLut);
    };
    constexpr int orbitSegments = 48;
    const float orbitRadius = 27.0f;
    for (int segment = 0; segment < orbitSegments; ++segment) {
        const float angle = g_phase * 0.42f + twoPi * segment / orbitSegments;
        const Color color = MixThree(
            settings.primary, settings.secondary, settings.tertiary,
            static_cast<float>(segment) / orbitSegments);
        stamp(std::cos(angle) * orbitRadius,
              std::sin(angle) * orbitRadius,
              1.1f, color, 46.0f);
    }

    for (int sparkle = 0; sparkle < 3; ++sparkle) {
        const float angle = g_phase * 2.4f + twoPi * sparkle / 3.0f;
        const float radius = orbitRadius +
            2.2f * std::sin(g_phase * 1.6f + sparkle * 2.0f);
        for (int tail = 5; tail >= 0; --tail) {
            const float tailAngle = angle - tail * 0.025f;
            const float x = std::cos(tailAngle) * radius;
            const float y = std::sin(tailAngle) * radius;
            const float size = 2.4f - tail * 0.22f;
            stamp(x, y, size, colors[(sparkle + tail) % 3],
                  190.0f - tail * 22.0f);
        }
    }
}

void DrawCursorOrbital(std::uint32_t* pixels, int width, int height,
                       int left, int top, POINT cursor,
                       const Settings& settings,
                       const std::array<float, 256>& falloffLut) {
    constexpr float twoPi = 6.2831853f;
    constexpr int orbitSegments = 48;
    const float centerX = static_cast<float>(cursor.x - left);
    const float centerY = static_cast<float>(cursor.y - top);
    const float scale = settings.cursorSize / 100.0f;
    const float intensity = settings.intensity / 100.0f;
    const float rotation = -g_phase * 0.34f;
    const Color colors[] = {
        settings.primary, settings.secondary, settings.tertiary
    };

    DrawCursorOrbit(pixels, width, height, left, top, cursor,
                    settings, falloffLut);

    for (int segment = 0; segment < orbitSegments; ++segment) {
        const float angle = rotation + twoPi * segment / orbitSegments;
        const Color color = MixThree(
            settings.primary, settings.secondary, settings.tertiary,
            static_cast<float>(segment) / orbitSegments);
        StampGlow(
            pixels, width, height,
            centerX + std::cos(angle) * 43.0f * scale,
            centerY + std::sin(angle) * 27.0f * scale,
            std::max(1.0f, 0.9f * scale),
            std::max(1.0f, 0.9f * scale), angle,
            color, 24.0f * intensity, falloffLut);
    }

    for (int satellite = 0; satellite < 3; ++satellite) {
        const float angle = rotation + g_phase * 0.85f +
                            twoPi * satellite / 3.0f;
        for (int tail = 4; tail >= 0; --tail) {
            const float tailAngle = angle - tail * 0.035f;
            const float size = (2.8f - tail * 0.35f) * scale;
            StampGlow(
                pixels, width, height,
                centerX + std::cos(tailAngle) * 43.0f * scale,
                centerY + std::sin(tailAngle) * 27.0f * scale,
                std::max(1.0f, size), std::max(1.0f, size),
                tailAngle, colors[(satellite + tail) % 3],
                (180.0f - tail * 28.0f) * intensity, falloffLut);
        }
    }
}

void DrawCursorPulse(std::uint32_t* pixels, int width, int height,
                    int left, int top, POINT cursor,
                    const Settings& settings,
                    const std::array<float, 256>& falloffLut) {
    constexpr float twoPi = 6.2831853f;
    constexpr int ringSegments = 48;
    const float centerX = static_cast<float>(cursor.x - left);
    const float centerY = static_cast<float>(cursor.y - top);
    const float scale = settings.cursorSize / 100.0f;
    const float intensity = settings.intensity / 100.0f;
    const Color colors[] = {
        settings.primary, settings.secondary, settings.tertiary
    };

    for (int ring = 0; ring < 3; ++ring) {
        const float progress = std::fmod(
            g_phase * 0.32f + ring / 3.0f, 1.0f);
        const float radius = (8.0f + progress * 34.0f) * scale;
        const float alpha = (1.0f - progress) * 92.0f * intensity;
        const float rotation = g_phase * (0.25f + ring * 0.08f);
        for (int segment = 0; segment < ringSegments; ++segment) {
            const float angle = rotation + twoPi * segment / ringSegments;
            StampGlow(
                pixels, width, height,
                centerX + std::cos(angle) * radius,
                centerY + std::sin(angle) * radius,
                std::max(1.0f, 1.5f * scale),
                std::max(1.0f, 1.5f * scale), angle,
                colors[ring], alpha, falloffLut);
        }

        const float headAngle = rotation + g_phase * 1.6f;
        StampGlow(
            pixels, width, height,
            centerX + std::cos(headAngle) * radius,
            centerY + std::sin(headAngle) * radius,
            std::max(1.0f, 2.4f * scale),
            std::max(1.0f, 2.4f * scale), headAngle,
            colors[(ring + 1) % 3], alpha * 1.8f, falloffLut);
    }
}

void DrawClickAnimations(std::uint32_t* pixels, int width, int height,
                         int left, int top, const Settings& settings,
                         const std::array<float, 256>& falloffLut) {
    constexpr float pi = 3.14159265f;
    constexpr float twoPi = 6.2831853f;
    const float scale = settings.clickSize / 100.0f;
    const float intensity = settings.clickIntensity / 100.0f;
    const float duration = settings.clickDurationMs / 1000.0f;

    for (const ClickAnimation& animation : g_clickAnimations) {
        const float progress = std::clamp(animation.age / duration, 0.0f, 1.0f);
        const float fade = 1.0f - progress;
        const float easeOut = 1.0f - fade * fade;
        const float centerX = animation.x - left;
        const float centerY = animation.y - top;
        const float phase = animation.phase;

        auto stamp = [&](float offsetX, float offsetY,
                         float radiusX, float radiusY, float angle,
                         Color color, float alpha) {
            StampGlow(
                pixels, width, height,
                centerX + offsetX * scale, centerY + offsetY * scale,
                std::max(1.0f, radiusX * scale * 1.25f),
                std::max(1.0f, radiusY * scale * 1.25f),
                angle, color, alpha * fade * intensity, falloffLut);
        };
        auto ring = [&](float radius, float thickness, int segments,
                        Color color, float alpha, float rotation,
                        float yScale = 1.0f) {
            for (int i = 0; i < segments; ++i) {
                const float angle = rotation + twoPi * i / segments;
                stamp(std::cos(angle) * radius,
                      std::sin(angle) * radius * yScale,
                      thickness, thickness, angle, color, alpha);
            }
        };
        auto streak = [&](float angle, float distance, float length,
                          float thickness, Color color, float alpha) {
            stamp(std::cos(angle) * distance, std::sin(angle) * distance,
                  length, thickness, angle, color, alpha);
        };

        switch (animation.style) {
        case kClickEffectImpulse: {
            ring(12.0f + 92.0f * easeOut, 2.8f, 64,
                 settings.secondary, 115.0f, phase);
            stamp(0.0f, 0.0f, 18.0f + 12.0f * fade,
                  18.0f + 12.0f * fade, 0.0f,
                  settings.primary, 170.0f);
            for (int i = 0; i < 8; ++i) {
                const float angle = phase + twoPi * i / 8.0f;
                streak(angle, 24.0f + 58.0f * easeOut,
                       11.0f * fade + 3.0f, 2.6f,
                       settings.tertiary, 115.0f);
            }
            break;
        }

        case kClickEffectOrbit: {
            const float radius = 30.0f + 15.0f * std::sin(progress * pi);
            ring(radius, 1.8f, 48, settings.secondary, 72.0f, phase);
            for (int i = 0; i < 3; ++i) {
                const float angle = phase + progress * 7.5f + twoPi * i / 3.0f;
                const float orbitRadius = radius + 7.0f * std::sin(angle * 2.0f);
                stamp(std::cos(angle) * orbitRadius,
                      std::sin(angle) * orbitRadius * 0.78f,
                      7.0f, 4.5f, angle, settings.primary, 210.0f);
                const float tailAngle = angle - 0.35f;
                stamp(std::cos(tailAngle) * (orbitRadius - 5.0f),
                      std::sin(tailAngle) * (orbitRadius - 5.0f) * 0.78f,
                      5.0f, 2.5f, angle, settings.tertiary, 100.0f);
            }
            break;
        }

        case kClickEffectParticles: {
            const int count = settings.clickParticles;
            for (int i = 0; i < count; ++i) {
                const float angle = phase + twoPi * i / count;
                const float variation = 0.68f +
                    0.32f * (0.5f + 0.5f * std::sin(i * 12.73f + phase));
                const float distance = (12.0f + 100.0f * easeOut) * variation;
                streak(angle, distance, 7.0f * fade + 2.0f,
                       2.5f + 1.5f * fade,
                       i % 3 == 0 ? settings.tertiary : settings.primary,
                       180.0f);
                stamp(std::cos(angle) * (distance - 7.0f),
                      std::sin(angle) * (distance - 7.0f),
                      3.0f + 2.0f * fade, 3.0f + 2.0f * fade,
                      0.0f, settings.secondary, 100.0f);
            }
            break;
        }

        case kClickEffectExplosion: {
            ring(8.0f + 108.0f * easeOut, 3.6f, 64,
                 settings.tertiary, 135.0f, phase);
            const int count = settings.clickParticles;
            for (int i = 0; i < count; ++i) {
                const float angle = phase + twoPi * i / count;
                const float variation = 0.72f +
                    0.28f * (0.5f + 0.5f * std::sin(i * 7.13f + phase));
                const float distance = (18.0f + 118.0f * easeOut) * variation;
                streak(angle, distance, 10.0f * fade + 2.0f,
                       3.0f, i % 2 ? settings.primary : settings.secondary,
                       195.0f);
            }
            stamp(0.0f, 0.0f, 11.0f + 16.0f * fade,
                  11.0f + 16.0f * fade, 0.0f,
                  settings.primary, 195.0f);
            break;
        }

        case kClickEffectFireworks: {
            for (int rocket = 0; rocket < 3; ++rocket) {
                const float side = static_cast<float>(rocket - 1);
                const float angle = -pi * 0.5f + side * 0.24f + phase * 0.08f;
                const float flight = std::clamp(
                    (progress - rocket * 0.055f) * 1.8f, 0.0f, 1.0f);
                const float distance = 92.0f * flight;
                const float rocketX = std::cos(angle) * distance;
                const float rocketY = std::sin(angle) * distance +
                                      32.0f * flight * flight;
                for (int tail = 0; tail < 5; ++tail) {
                    const float tailDistance = tail * 7.0f;
                    stamp(rocketX - std::cos(angle) * tailDistance,
                          rocketY - std::sin(angle) * tailDistance,
                          4.5f - tail * 0.55f, 3.0f - tail * 0.3f,
                          angle, tail % 2 ? settings.tertiary : settings.primary,
                          180.0f - tail * 22.0f);
                }

                const float burst = std::clamp(
                    (progress - 0.48f - rocket * 0.025f) / 0.52f,
                    0.0f, 1.0f);
                if (burst > 0.0f) {
                    const int sparkCount = std::max(6, settings.clickParticles / 3);
                    const float burstX = std::cos(angle) * 82.0f;
                    const float burstY = std::sin(angle) * 82.0f + 26.0f;
                    for (int spark = 0; spark < sparkCount; ++spark) {
                        const float sparkAngle =
                            phase + twoPi * spark / sparkCount + rocket * 0.7f;
                        const float variation = 0.7f +
                            0.3f * (0.5f + 0.5f *
                                std::sin(spark * 8.31f + phase));
                        const float sparkDistance =
                            (8.0f + 48.0f * burst) * variation;
                        stamp(burstX + std::cos(sparkAngle) * sparkDistance,
                              burstY + std::sin(sparkAngle) * sparkDistance,
                              3.5f * (1.0f - burst) + 1.5f,
                              3.5f * (1.0f - burst) + 1.5f,
                              0.0f, spark % 2 ? settings.primary : settings.tertiary,
                              175.0f * (1.0f - burst * 0.45f));
                    }
                }
            }
            break;
        }

        case kClickEffectEnergy: {
            for (int bolt = 0; bolt < 7; ++bolt) {
                const float baseAngle = phase + twoPi * bolt / 7.0f;
                for (int segment = 1; segment <= 7; ++segment) {
                    const float fraction = segment / 7.0f;
                    const float angle = baseAngle +
                        0.18f * std::sin(segment * 2.6f + phase + progress * 16.0f);
                    const float jitter =
                        4.0f * std::sin(segment * 9.1f + bolt * 2.7f + phase);
                    const float distance =
                        (16.0f + 78.0f * easeOut) * fraction + jitter;
                    stamp(std::cos(angle) * distance,
                          std::sin(angle) * distance,
                          4.2f, 2.6f, angle,
                          segment % 2 ? settings.primary : settings.tertiary,
                          190.0f);
                }
            }
            ring(18.0f + 65.0f * easeOut, 1.8f, 48,
                 settings.secondary, 55.0f, -phase);
            break;
        }

        case kClickEffectShockwave: {
            ring(10.0f + 126.0f * easeOut, 3.2f, 72,
                 settings.primary, 150.0f, phase);
            ring(6.0f + 84.0f * easeOut, 1.8f, 64,
                 settings.secondary, 85.0f, -phase * 0.65f, 0.92f);
            stamp(0.0f, 0.0f, 13.0f + 9.0f * fade,
                  13.0f + 9.0f * fade, 0.0f,
                  settings.tertiary, 115.0f);
            break;
        }

        case kClickEffectSupernova: {
            const int rays = settings.clickParticles;
            for (int ray = 0; ray < rays; ++ray) {
                const float angle = phase + twoPi * ray / rays;
                const float distance = 28.0f + 98.0f * easeOut *
                    (0.72f + 0.28f * std::sin(ray * 11.4f + phase));
                for (int segment = 1; segment <= 4; ++segment) {
                    const float fraction = segment / 4.0f;
                    stamp(std::cos(angle) * distance * fraction,
                          std::sin(angle) * distance * fraction,
                          5.0f - segment * 0.65f, 2.5f,
                          angle, ray % 3 ? settings.primary : settings.tertiary,
                          170.0f);
                }
            }
            ring(22.0f + 53.0f * easeOut, 2.3f, 48,
                 settings.secondary, 75.0f, phase * 0.6f);
            stamp(0.0f, 0.0f, 20.0f * fade + 4.0f,
                  20.0f * fade + 4.0f, 0.0f,
                  settings.primary, 210.0f);
            break;
        }

        case kClickEffectRings: {
            for (int layer = 0; layer < 3; ++layer) {
                const float delay = layer * 0.13f;
                const float ringProgress = std::clamp(
                    (progress - delay) / (1.0f - delay), 0.0f, 1.0f);
                const float ringFade = 1.0f - ringProgress;
                const Color color = layer == 1
                    ? settings.secondary : settings.tertiary;
                ring(8.0f + 112.0f * ringProgress,
                     2.5f - layer * 0.35f, 56, color,
                     135.0f * ringFade, phase + layer * 0.35f);
            }
            break;
        }
        }
    }
}

// ---- Draw target: Explorer band window (preferred) or own overlay ----------

bool IsShellBandWindow(HWND hwnd) {
    HWND shell = GetShellWindow();
    if (!shell) return false;
    DWORD shellPid = 0, windowPid = 0;
    GetWindowThreadProcessId(shell, &shellPid);
    GetWindowThreadProcessId(hwnd, &windowPid);
    return shellPid && shellPid == windowPid;
}

HWND FindBandWindow() {
    HWND found = nullptr;
    HWND current = nullptr;
    while ((current = FindWindowExW(nullptr, current, kBandWindowClass,
                                    nullptr)) != nullptr) {
        if (IsShellBandWindow(current)) {
            found = current;
            break;
        }
    }
    return found;
}

void SetWindowShown(HWND hwnd, bool show) {
    if (!hwnd || !IsWindow(hwnd)) return;
    if (show == (IsWindowVisible(hwnd) != FALSE)) return;
    // The window may belong to another process; use the asynchronous form so
    // a busy Explorer can never stall the animation thread.
    SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                 SWP_ASYNCWINDOWPOS |
                 (show ? SWP_SHOWWINDOW : SWP_HIDEWINDOW));
}

HWND ResolveDrawWindow() {
    const DWORD now = GetTickCount();
    if (g_bandFailed && now - g_bandFailedTick > 30000) g_bandFailed = false;
    if (g_bandFailed) return g_overlay;

    if (g_bandWindow && !IsWindow(g_bandWindow)) {
        g_bandWindow = nullptr;
        g_bandWatchPosted = false;
    }
    if (!g_bandWindow && now - g_lastBandLookup > 1000) {
        g_lastBandLookup = now;
        g_bandWindow = FindBandWindow();
    }
    if (g_bandWindow && !g_bandWatchPosted) {
        // Tell Explorer which process draws into the band window, so that the
        // window is hidden and the cursors are restored if it dies.
        g_bandWatchPosted = PostMessageW(g_bandWindow, kMsgBandWatch,
                                         GetCurrentProcessId(), 0) != FALSE;
    }
    return g_bandWindow ? g_bandWindow : g_overlay;
}

void HideDrawWindows() {
    SetWindowShown(g_bandWindow, false);
    if (g_overlay) ShowWindow(g_overlay, SW_HIDE);
}

// Picks the window for the next frame and hides the one that is not used.
HWND SelectDrawWindow() {
    HWND target = ResolveDrawWindow();
    if (target != g_drawWindow) {
        if (g_drawWindow == g_overlay) {
            if (g_overlay) ShowWindow(g_overlay, SW_HIDE);
        } else {
            SetWindowShown(g_drawWindow, false);
        }
        g_drawWindow = target;
        Wh_Log(L"Drawing into %s", target == g_overlay
                                        ? L"the own fallback overlay"
                                        : L"the Explorer band window");
    }
    return target;
}

void MarkBandFailed() {
    Wh_Log(L"Drawing into the Explorer band window failed (error %lu); using own overlay",
           GetLastError());
    g_bandFailed = true;
    g_bandFailedTick = GetTickCount();
    SetWindowShown(g_bandWindow, false);
    g_drawWindow = nullptr;
}


// ===== 2.16 FEATURES BEGIN =====
// Music reaction, file-type label, Caps Lock badge, shake-to-find and the
// generated neon tray icon.

const GUID kClsidMMDeviceEnumerator =
    {0xBCDE0395, 0xE52F, 0x467C, {0x8E, 0x3D, 0xC4, 0x57, 0x92, 0x91, 0x69, 0x2E}};
const GUID kIidIMMDeviceEnumerator =
    {0xA95664D2, 0x9614, 0x4F35, {0xA7, 0x46, 0xDE, 0x8D, 0xB6, 0x36, 0x17, 0xE6}};
const GUID kIidIAudioMeterInformation =
    {0xC02216F6, 0x8C67, 0x4B5B, {0x9D, 0x00, 0xD0, 0x08, 0xE7, 0x3E, 0x00, 0x64}};
const GUID kClsidCUIAutomation =
    {0xFF48DBA4, 0x60EF, 0x4201, {0xAA, 0x87, 0x54, 0x10, 0x3E, 0xEF, 0x59, 0x4E}};
const GUID kIidIUIAutomation =
    {0x30CBE57D, 0xD9D0, 0x452A, {0xAB, 0x13, 0x7A, 0xC5, 0xAC, 0x48, 0x25, 0xEE}};

// Minimal declaration of IAudioMeterInformation (vtable order per Windows SDK).
struct AuraAudioMeter : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetPeakValue(float* peak) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMeteringChannelCount(UINT* count) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetChannelsPeakValues(UINT count, float* peaks) = 0;
    virtual HRESULT STDMETHODCALLTYPE QueryHardwareSupport(DWORD* mask) = 0;
};

// ---- Music reaction (overlay thread only) ----
AuraAudioMeter* g_meter = nullptr;
DWORD g_meterTryTick = 0;
DWORD g_meterAcquiredTick = 0;
float g_musicEnvelope = 0.0f;   // fast attack / slow release
float g_musicReference = 0.25f; // slowly decaying peak for auto gain
float g_pulse = 0.0f;           // 0..1 value used by the renderer

void ReleaseMeter() {
    if (g_meter) {
        g_meter->Release();
        g_meter = nullptr;
    }
}

bool AcquireMeter() {
    ReleaseMeter();
    IMMDeviceEnumerator* enumerator = nullptr;
    if (FAILED(CoCreateInstance(kClsidMMDeviceEnumerator, nullptr, CLSCTX_ALL,
                                kIidIMMDeviceEnumerator,
                                reinterpret_cast<void**>(&enumerator))) ||
        !enumerator) {
        return false;
    }
    IMMDevice* device = nullptr;
    HRESULT hr = enumerator->GetDefaultAudioEndpoint(eRender, eMultimedia, &device);
    enumerator->Release();
    if (FAILED(hr) || !device) return false;
    hr = device->Activate(kIidIAudioMeterInformation, CLSCTX_ALL, nullptr,
                          reinterpret_cast<void**>(&g_meter));
    device->Release();
    if (FAILED(hr)) {
        g_meter = nullptr;
        return false;
    }
    g_meterAcquiredTick = GetTickCount();
    return true;
}

void UpdateVisualizer(bool wanted, float amount, float elapsed);

void UpdateMusic(const Settings& settings, float elapsed) {
    float target = 0.0f;
    const bool active = settings.musicReactive && g_enabled && !g_fullscreenPaused;
    const bool galaxy = settings.cursorDesign == kCursorDesignGalaxy;
    // The vibrating outline only exists for the Galaxy design; the Classic
    // design falls back to the pulse.
    const bool wantViz = active && galaxy && settings.useAnimatedCursors &&
                         settings.musicStyle != kMusicStylePulse;
    const bool wantPulse = active &&
        (settings.musicStyle != kMusicStyleVisualizer || !galaxy);
    // The meter also tells when something is playing, so the loopback capture
    // only runs while there is sound (it would otherwise keep the PC awake).
    static DWORD lastAudibleTick = 0;
    if (wantPulse || wantViz) {
        const DWORD now = GetTickCount();
        // The default output device can change: look it up again now and then.
        if (g_meter && now - g_meterAcquiredTick > 15000) ReleaseMeter();
        if (!g_meter && now - g_meterTryTick > 2000) {
            g_meterTryTick = now;
            AcquireMeter();
        }
        float peak = 0.0f;
        if (g_meter && FAILED(g_meter->GetPeakValue(&peak))) {
            ReleaseMeter();
            peak = 0.0f;
        }
        peak = std::clamp(peak, 0.0f, 1.0f);
        if (peak >= 0.004f) lastAudibleTick = now;
        // Auto gain so quiet and loud listening levels both look alive.
        g_musicReference = std::max(0.12f, g_musicReference - elapsed * 0.05f);
        g_musicReference = std::max(g_musicReference, peak);
        if (wantPulse) {
            target = peak / g_musicReference;
            if (peak < 0.004f) target = 0.0f;
        }
    } else if (g_meter) {
        ReleaseMeter();
    }
    const bool captureNow = wantViz && lastAudibleTick &&
                            GetTickCount() - lastAudibleTick < 4000;
    UpdateVisualizer(captureNow, settings.musicStrength / 100.0f, elapsed);
    const float rate = target > g_musicEnvelope ? 38.0f : 5.5f;
    g_musicEnvelope += (target - g_musicEnvelope) *
                       std::min(1.0f, rate * elapsed);
    g_pulse = std::clamp(
        g_musicEnvelope * settings.musicStrength / 100.0f, 0.0f, 1.0f);
}

// ---- Audio visualizer: loopback capture + Goertzel spectrum ----
// Only used to compute 12 loudness bands in memory; nothing is stored or sent.
struct AuraAudioClient : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Initialize(
        int shareMode, DWORD streamFlags, LONGLONG bufferDuration,
        LONGLONG periodicity, const WAVEFORMATEX* format, LPCGUID session) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetBufferSize(UINT32* frames) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetStreamLatency(LONGLONG* latency) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetCurrentPadding(UINT32* padding) = 0;
    virtual HRESULT STDMETHODCALLTYPE IsFormatSupported(
        int shareMode, const WAVEFORMATEX* format, WAVEFORMATEX** closest) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMixFormat(WAVEFORMATEX** format) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDevicePeriod(LONGLONG* defaultPeriod,
                                                      LONGLONG* minimumPeriod) = 0;
    virtual HRESULT STDMETHODCALLTYPE Start() = 0;
    virtual HRESULT STDMETHODCALLTYPE Stop() = 0;
    virtual HRESULT STDMETHODCALLTYPE Reset() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetEventHandle(HANDLE event) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetService(REFIID riid, void** service) = 0;
};
struct AuraCaptureClient : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetBuffer(BYTE** data, UINT32* frames,
                                                DWORD* flags, UINT64* devicePosition,
                                                UINT64* qpcPosition) = 0;
    virtual HRESULT STDMETHODCALLTYPE ReleaseBuffer(UINT32 frames) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetNextPacketSize(UINT32* frames) = 0;
};
const GUID kIidIAudioClient =
    {0x1CB9AD4C, 0xDBFA, 0x4C32, {0xB1, 0x78, 0xC2, 0xF5, 0x68, 0xA7, 0x03, 0xB2}};
const GUID kIidIAudioCaptureClient =
    {0xC8ADBD64, 0xE71E, 0x48A0, {0xA4, 0xDE, 0x18, 0x5C, 0x39, 0x5C, 0xD3, 0x17}};

constexpr int kVizN = 1024;
constexpr int kVizRing = 2048;
AuraAudioClient* g_capClient = nullptr;
AuraCaptureClient* g_capture = nullptr;
DWORD g_capTryTick = 0;
DWORD g_capAcquiredTick = 0;
int g_capChannels = 2;
int g_capRate = 48000;
bool g_capFloat = true;
int g_capBits = 32;
float g_ring[kVizRing];
unsigned g_ringPos = 0;
float g_vizRaw[kVizBands];
float g_vizReference = 0.02f;

void ReleaseCapture() {
    if (g_capClient) g_capClient->Stop();
    if (g_capture) { g_capture->Release(); g_capture = nullptr; }
    if (g_capClient) { g_capClient->Release(); g_capClient = nullptr; }
}

bool AcquireCapture() {
    ReleaseCapture();
    IMMDeviceEnumerator* enumerator = nullptr;
    if (FAILED(CoCreateInstance(kClsidMMDeviceEnumerator, nullptr, CLSCTX_ALL,
                                kIidIMMDeviceEnumerator,
                                reinterpret_cast<void**>(&enumerator))) ||
        !enumerator) {
        return false;
    }
    IMMDevice* device = nullptr;
    HRESULT hr = enumerator->GetDefaultAudioEndpoint(eRender, eMultimedia, &device);
    enumerator->Release();
    if (FAILED(hr) || !device) return false;
    hr = device->Activate(kIidIAudioClient, CLSCTX_ALL, nullptr,
                          reinterpret_cast<void**>(&g_capClient));
    device->Release();
    if (FAILED(hr) || !g_capClient) { g_capClient = nullptr; return false; }
    WAVEFORMATEX* format = nullptr;
    if (FAILED(g_capClient->GetMixFormat(&format)) || !format) {
        ReleaseCapture();
        return false;
    }
    g_capChannels = std::max<int>(1, format->nChannels);
    g_capRate = static_cast<int>(format->nSamplesPerSec);
    g_capBits = format->wBitsPerSample;
    bool isFloat = format->wFormatTag == 3;
    if (format->wFormatTag == 0xFFFE && format->cbSize >= 22) {
        const DWORD subFormat =
            *reinterpret_cast<const DWORD*>(reinterpret_cast<const BYTE*>(format) + 24);
        isFloat = subFormat == 3;
    }
    g_capFloat = isFloat;
    const bool supported = (isFloat && g_capBits == 32) || (!isFloat && g_capBits == 16);
    constexpr DWORD kLoopback = 0x00020000;
    hr = supported ? g_capClient->Initialize(0, kLoopback, 1000000, 0, format, nullptr)
                   : E_FAIL;
    CoTaskMemFree(format);
    if (FAILED(hr) ||
        FAILED(g_capClient->GetService(kIidIAudioCaptureClient,
                                       reinterpret_cast<void**>(&g_capture))) ||
        !g_capture || FAILED(g_capClient->Start())) {
        ReleaseCapture();
        return false;
    }
    g_capAcquiredTick = GetTickCount();
    return true;
}

// Reads pending loopback packets into the ring buffer.
bool PumpCapture() {
    if (!g_capture) return false;
    UINT32 packet = 0;
    bool got = false;
    int guard = 0;
    while (guard++ < 16 && SUCCEEDED(g_capture->GetNextPacketSize(&packet)) && packet > 0) {
        BYTE* data = nullptr;
        UINT32 frames = 0;
        DWORD flags = 0;
        if (FAILED(g_capture->GetBuffer(&data, &frames, &flags, nullptr, nullptr))) break;
        for (UINT32 f = 0; f < frames; ++f) {
            float mono = 0.0f;
            if (!(flags & 0x2) && data) {
                for (int c = 0; c < g_capChannels; ++c) {
                    const size_t index = static_cast<size_t>(f) * g_capChannels + c;
                    mono += g_capFloat
                        ? reinterpret_cast<const float*>(data)[index]
                        : reinterpret_cast<const short*>(data)[index] / 32768.0f;
                }
                mono /= g_capChannels;
            }
            g_ring[g_ringPos++ % kVizRing] = mono;
        }
        g_capture->ReleaseBuffer(frames);
        got = true;
    }
    return got;
}

void ComputeBands() {
    static const float centers[kVizBands] = {
        45, 70, 105, 160, 240, 360, 540, 800, 1250, 2000, 3200, 5200};
    static float window[kVizN];
    static bool windowReady = false;
    if (!windowReady) {
        for (int i = 0; i < kVizN; ++i) {
            window[i] = 0.5f - 0.5f * std::cos(6.2831853f * i / (kVizN - 1));
        }
        windowReady = true;
    }
    float samples[kVizN];
    for (int i = 0; i < kVizN; ++i) {
        samples[i] = g_ring[(g_ringPos + kVizRing - kVizN + i) % kVizRing] * window[i];
    }
    float peak = 0.0f;
    for (int b = 0; b < kVizBands; ++b) {
        const float coeff = 2.0f * std::cos(6.2831853f * centers[b] / g_capRate);
        float s1 = 0.0f, s2 = 0.0f;
        for (int i = 0; i < kVizN; ++i) {
            const float s0 = samples[i] + coeff * s1 - s2;
            s2 = s1;
            s1 = s0;
        }
        const float power = std::max(0.0f, s1 * s1 + s2 * s2 - coeff * s1 * s2);
        // gentle high-frequency tilt so treble moves as much as bass
        g_vizRaw[b] = std::sqrt(power) / (kVizN * 0.25f) * (1.0f + b * 0.22f);
        peak = std::max(peak, g_vizRaw[b]);
    }
    g_vizReference = std::max(0.02f, g_vizReference * 0.995f);
    g_vizReference = std::max(g_vizReference, peak);
}

void UpdateVisualizer(bool wanted, float amount, float elapsed) {
    bool fresh = false;
    if (wanted) {
        const DWORD now = GetTickCount();
        if (g_capClient && now - g_capAcquiredTick > 15000) ReleaseCapture();
        if (!g_capClient && now - g_capTryTick > 2000) {
            g_capTryTick = now;
            AcquireCapture();
        }
        fresh = PumpCapture();
        if (fresh) ComputeBands();
    } else if (g_capClient) {
        ReleaseCapture();
    }
    for (int b = 0; b < kVizBands; ++b) {
        const float target = (wanted && fresh)
            ? std::clamp(std::sqrt(g_vizRaw[b] / g_vizReference), 0.0f, 1.0f)
            : 0.0f;
        const float rate = target > g_vizBands[b] ? 40.0f : 9.0f;
        g_vizBands[b] += (target - g_vizBands[b]) * std::min(1.0f, rate * elapsed);
    }
    g_vizAmount = wanted ? std::min(1.6f, amount) : 0.0f;
}

// ---- Shake to find ----
float g_shakeBoost = 0.0f;
int g_shakeDirX = 0;
int g_shakeDirY = 0;
std::vector<DWORD> g_shakeTimes;

void UpdateShake(const Settings& settings, float dx, float dy, DWORD now,
                 float elapsed) {
    g_shakeBoost = std::max(0.0f, g_shakeBoost - elapsed / 1.3f);
    if (!settings.shakeToFind) {
        g_shakeTimes.clear();
        g_shakeBoost = 0.0f;
        return;
    }
    auto track = [&](float delta, int& direction) {
        if (std::fabs(delta) < 7.0f) return;
        const int next = delta > 0 ? 1 : -1;
        if (direction && next != direction) g_shakeTimes.push_back(now);
        direction = next;
    };
    track(dx, g_shakeDirX);
    track(dy, g_shakeDirY);
    g_shakeTimes.erase(
        std::remove_if(g_shakeTimes.begin(), g_shakeTimes.end(),
                       [now](DWORD t) { return now - t > 700; }),
        g_shakeTimes.end());
    if (g_shakeTimes.size() >= 5 && g_shakeBoost < 0.5f) {
        g_shakeBoost = 1.0f;
        g_shakeTimes.clear();
    }
}

// ---- Small text pills (file type label, Caps Lock badge) ----
struct Pill {
    std::wstring text;
    int w = 0;
    int h = 0;
    std::vector<BYTE> coverage;
    float alpha = 0.0f;
    bool swatch = false;
    Color swatchColor{0, 0, 0};
};
Pill g_filePill;
Pill g_capsPill;

void BuildPill(Pill& pill, const std::wstring& text, bool swatch = false) {
    pill.text = text;
    pill.swatch = swatch;
    const int textX = swatch ? 26 : 10;
    pill.w = pill.h = 0;
    pill.coverage.clear();
    if (text.empty()) return;
    HDC dc = CreateCompatibleDC(nullptr);
    if (!dc) return;
    HFONT font = CreateFontW(-15, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                             DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                             CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
                             DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    HGDIOBJ oldFont = SelectObject(dc, font);
    SIZE size{};
    GetTextExtentPoint32W(dc, text.c_str(), static_cast<int>(text.size()), &size);
    const int w = size.cx + textX + 10;
    const int h = size.cy + 8;
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = w;
    info.bmiHeader.biHeight = -h;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (bitmap && bits) {
        HGDIOBJ oldBitmap = SelectObject(dc, bitmap);
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(255, 255, 255));
        TextOutW(dc, textX, 4, text.c_str(), static_cast<int>(text.size()));
        GdiFlush();
        const auto* source = static_cast<const std::uint32_t*>(bits);
        pill.coverage.resize(static_cast<size_t>(w) * h);
        for (size_t i = 0; i < pill.coverage.size(); ++i) {
            pill.coverage[i] = static_cast<BYTE>((source[i] >> 8) & 0xff);
        }
        pill.w = w;
        pill.h = h;
        SelectObject(dc, oldBitmap);
    }
    if (bitmap) DeleteObject(bitmap);
    SelectObject(dc, oldFont);
    DeleteObject(font);
    DeleteDC(dc);
}

// Composites a rounded neon-outlined pill with text onto the premultiplied
// frame buffer. (x, y) is the pill's top-left corner inside the buffer.
void DrawPill(std::uint32_t* pixels, int width, int height, int x, int y,
              const Pill& pill, float fade, const Settings& settings) {
    if (pill.w <= 0 || pill.h <= 0 || fade <= 0.01f) return;
    const float radius = pill.h * 0.5f;
    for (int ly = 0; ly < pill.h; ++ly) {
        const int py = y + ly;
        if (py < 0 || py >= height) continue;
        for (int lx = 0; lx < pill.w; ++lx) {
            const int px = x + lx;
            if (px < 0 || px >= width) continue;
            const float cx = std::max(std::fabs(lx + 0.5f - pill.w * 0.5f) -
                                      (pill.w * 0.5f - radius), 0.0f);
            const float cy = ly + 0.5f - pill.h * 0.5f;
            const float sd = std::sqrt(cx * cx + cy * cy) - radius;
            const float shape = std::clamp(0.5f - sd, 0.0f, 1.0f);
            if (shape <= 0.0f) continue;
            const float border = std::clamp(1.0f - std::fabs(sd + 0.8f) / 0.9f,
                                            0.0f, 1.0f);
            const float text =
                pill.coverage[static_cast<size_t>(ly) * pill.w + lx] / 255.0f;
            const Color edge = MixThree(settings.primary, settings.secondary,
                                        settings.tertiary,
                                        static_cast<float>(lx) / pill.w);
            // straight-alpha layers: fill, border, text
            float a = 0.84f * shape;
            float r = 14, g = 12, b = 32;
            auto over = [&](float la, float lr, float lg, float lb) {
                const float oa = la + a * (1.0f - la);
                if (oa <= 0.0f) return;
                r = (lr * la + r * a * (1.0f - la)) / oa;
                g = (lg * la + g * a * (1.0f - la)) / oa;
                b = (lb * la + b * a * (1.0f - la)) / oa;
                a = oa;
            };
            over(border * 0.95f * shape, edge.r, edge.g, edge.b);
            if (pill.swatch) {
                const float sx = lx + 0.5f - 14.0f, sy = ly + 0.5f - pill.h * 0.5f;
                const float swatchA = std::clamp(5.5f - std::sqrt(sx * sx + sy * sy), 0.0f, 1.0f);
                over(swatchA * shape, pill.swatchColor.r, pill.swatchColor.g,
                     pill.swatchColor.b);
            }
            over(text * shape, 255, 255, 255);
            const float finalAlpha = a * fade;
            const std::uint32_t sa = static_cast<std::uint32_t>(finalAlpha * 255.0f);
            const std::uint32_t sr = static_cast<std::uint32_t>(r * finalAlpha);
            const std::uint32_t sg = static_cast<std::uint32_t>(g * finalAlpha);
            const std::uint32_t sb = static_cast<std::uint32_t>(b * finalAlpha);
            std::uint32_t& dst = pixels[py * width + px];
            const std::uint32_t inv = 255 - sa;
            const std::uint32_t da = (dst >> 24) & 0xff;
            const std::uint32_t dr = (dst >> 16) & 0xff;
            const std::uint32_t dg = (dst >> 8) & 0xff;
            const std::uint32_t db = dst & 0xff;
            dst = (std::min(255u, sa + da * inv / 255) << 24) |
                  (std::min(255u, sr + dr * inv / 255) << 16) |
                  (std::min(255u, sg + dg * inv / 255) << 8) |
                  std::min(255u, sb + db * inv / 255);
        }
    }
}

// ---- File type label: UI Automation worker ----
SRWLOCK g_labelLock = SRWLOCK_INIT;
WCHAR g_labelText[32] = L"";
WCHAR g_ctrlText[32] = L"";
bool g_labelDraggable = false;  // a press here can start a file drag
DWORD g_labelStamp = 0;
POINT g_labelPoint{};
volatile LONG g_uiaStop = 0;
volatile LONG g_uiaWanted = 0;
volatile LONG g_uiaWantControl = 0;
HANDLE g_uiaThread = nullptr;

void PublishLabel(PCWSTR text, POINT point, PCWSTR control = L"",
                  bool draggable = false) {
    AcquireSRWLockExclusive(&g_labelLock);
    lstrcpynW(g_labelText, text ? text : L"", ARRAYSIZE(g_labelText));
    lstrcpynW(g_ctrlText, control ? control : L"", ARRAYSIZE(g_ctrlText));
    g_labelDraggable = draggable;
    g_labelStamp = GetTickCount();
    g_labelPoint = point;
    ReleaseSRWLockExclusive(&g_labelLock);
}

// 0 = do not probe, 1 = Windows shell (Explorer, desktop), 3 = dialogs,
// 2 = any other application (third-party file managers, WinUI apps...).
int ClassifyWindowAtPoint(POINT point) {
    HWND window = WindowFromPoint(point);
    if (!window) return 0;
    HWND root = GetAncestor(window, GA_ROOT);
    WCHAR name[64]{};
    if (!root || !GetClassNameW(root, name, ARRAYSIZE(name))) return 0;
    if (lstrcmpW(name, L"CabinetWClass") == 0 ||
        lstrcmpW(name, L"ExploreWClass") == 0 ||
        lstrcmpW(name, L"Progman") == 0 ||
        lstrcmpW(name, L"WorkerW") == 0) {
        return 1;
    }
    if (lstrcmpW(name, L"#32770") == 0) return 3;
    // Querying UI Automation switches Chromium/Electron/Firefox into their
    // slow accessibility mode, so never probe browsers and similar apps.
    if (wcsncmp(name, L"Chrome_", 7) == 0 ||
        lstrcmpW(name, L"MozillaWindowClass") == 0 ||
        lstrcmpW(name, L"Shell_TrayWnd") == 0 ||
        lstrcmpW(name, L"Shell_SecondaryTrayWnd") == 0 ||
        lstrcmpW(name, L"NotifyIconOverflowWindow") == 0) {
        return 0;
    }
    return 2;
}

bool IsItemType(CONTROLTYPEID type) {
    return type == UIA_ListItemControlTypeId ||
           type == UIA_DataItemControlTypeId ||
           type == UIA_TreeItemControlTypeId;
}

// The element under the mouse is often only a part of the item: a column in
// Explorer's details view, or the text or icon of a list entry. Returns the
// item it belongs to (the caller releases it), or null. onName is false over
// the other columns, where a press selects instead of dragging.
IUIAutomationElement* FindItemElement(IUIAutomation* automation,
                                      IUIAutomationElement* element,
                                      bool* onName) {
    *onName = true;
    IUIAutomationTreeWalker* walker = nullptr;
    IUIAutomationElement* current = element;
    current->AddRef();
    for (int level = 0; level < 4; ++level) {
        CONTROLTYPEID type = 0;
        if (FAILED(current->get_CurrentControlType(&type))) break;
        if (IsItemType(type)) {
            if (walker) walker->Release();
            return current;
        }
        if (type == UIA_ListControlTypeId || type == UIA_TreeControlTypeId ||
            type == UIA_HeaderControlTypeId || type == UIA_WindowControlTypeId ||
            type == UIA_PaneControlTypeId) {
            break;
        }
        BSTR id = nullptr;
        if (SUCCEEDED(current->get_CurrentAutomationId(&id)) && id) {
            if (wcsncmp(id, L"System.", 7) == 0 &&
                wcscmp(id, L"System.ItemNameDisplay") != 0) {
                *onName = false;
            }
            SysFreeString(id);
        }
        if (!walker && FAILED(automation->get_RawViewWalker(&walker))) break;
        IUIAutomationElement* parent = nullptr;
        if (FAILED(walker->GetParentElement(current, &parent)) || !parent) break;
        current->Release();
        current = parent;
    }
    current->Release();
    if (walker) walker->Release();
    return nullptr;
}

// Returns the text for an item, or an empty string.
std::wstring DescribeItem(IUIAutomationElement* element, bool shellWindow) {
    std::wstring result;
    BSTR name = nullptr;
    if (SUCCEEDED(element->get_CurrentName(&name)) && name) {
        const std::wstring fileName(name, SysStringLen(name));
        const size_t dot = fileName.find_last_of(L'.');
        if (dot != std::wstring::npos && dot > 0 && fileName.size() - dot - 1 >= 1 &&
            fileName.size() - dot - 1 <= 8) {
            bool valid = true;
            bool hasLetter = false;
            for (size_t i = dot + 1; i < fileName.size(); ++i) {
                if (!iswalnum(fileName[i])) valid = false;
                if (iswalpha(fileName[i])) hasLetter = true;
            }
            if (!shellWindow && !hasLetter) valid = false;
            if (valid) {
                result = fileName.substr(dot + 1);
                for (wchar_t& ch : result) ch = static_cast<wchar_t>(towupper(ch));
            }
        }
        SysFreeString(name);
    }
    if (result.empty() && shellWindow) {
        VARIANT value;
        VariantInit(&value);
        if (SUCCEEDED(element->GetCurrentPropertyValue(UIA_ItemTypePropertyId,
                                                       &value)) &&
            value.vt == VT_BSTR && value.bstrVal) {
            result.assign(value.bstrVal, SysStringLen(value.bstrVal));
        }
        VariantClear(&value);
    }
    if (result.size() > 24) result.resize(24);
    return result;
}

std::wstring DescribeControl(IUIAutomationElement* element) {
    CONTROLTYPEID type = 0;
    if (FAILED(element->get_CurrentControlType(&type))) return L"";
    PCWSTR name = nullptr;
    switch (type) {
    case UIA_ButtonControlTypeId: name = L"Button"; break;
    case UIA_HyperlinkControlTypeId: name = L"Link"; break;
    case UIA_EditControlTypeId: name = L"Text box"; break;
    case UIA_CheckBoxControlTypeId: name = L"Check box"; break;
    case UIA_RadioButtonControlTypeId: name = L"Radio button"; break;
    case UIA_ComboBoxControlTypeId: name = L"Drop-down"; break;
    case UIA_MenuItemControlTypeId: name = L"Menu item"; break;
    case UIA_TabItemControlTypeId: name = L"Tab"; break;
    case UIA_SliderControlTypeId: name = L"Slider"; break;
    case UIA_ListItemControlTypeId: name = L"List item"; break;
    case UIA_TreeItemControlTypeId: name = L"Tree item"; break;
    case UIA_ScrollBarControlTypeId: name = L"Scroll bar"; break;
    case UIA_TextControlTypeId: name = L"Text"; break;
    case UIA_ImageControlTypeId: name = L"Image"; break;
    case UIA_ToolBarControlTypeId: name = L"Toolbar"; break;
    case UIA_TitleBarControlTypeId: name = L"Title bar"; break;
    default: return L"";
    }
    std::wstring result = name;
    BOOL enabled = TRUE;
    if (SUCCEEDED(element->get_CurrentIsEnabled(&enabled)) && !enabled) {
        result += L" (disabled)";
    }
    return result;
}

DWORD WINAPI UiaThread(void*) {
    const HRESULT initResult = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    IUIAutomation* automation = nullptr;
    POINT lastPoll{};
    POINT lastProbe{};
    bool haveProbe = false;     // the published label belongs to lastProbe
    bool probedControl = false; // ... and includes the control name
    while (!g_uiaStop) {
        Sleep(110);
        if (g_uiaStop) break;
        if (!g_uiaWanted) {
            if (haveProbe) {
                PublishLabel(L"", lastProbe);
                haveProbe = false;
            }
            continue;
        }
        POINT point{};
        if (!GetCursorPos(&point)) continue;
        const bool wantControl = g_uiaWantControl != 0;
        const bool resting = std::abs(point.x - lastPoll.x) <= 4 &&
                             std::abs(point.y - lastPoll.y) <= 4;
        lastPoll = point;
        if (haveProbe && point.x == lastProbe.x && point.y == lastProbe.y &&
            (probedControl || !wantControl)) {
            // Keep the previous answer alive while the mouse rests.
            AcquireSRWLockExclusive(&g_labelLock);
            g_labelStamp = GetTickCount();
            ReleaseSRWLockExclusive(&g_labelLock);
            continue;
        }
        const int windowKind = ClassifyWindowAtPoint(point);
        // Outside the Windows shell, wait until the mouse slows down: a query
        // makes the other application do work, so do not send a stream of them
        // while the pointer is just passing over it.
        if (windowKind == 0 ||
            (windowKind == 2 && !resting && !wantControl)) {
            PublishLabel(L"", point);
            haveProbe = false;
            continue;
        }
        if (!automation &&
            FAILED(CoCreateInstance(kClsidCUIAutomation, nullptr, CLSCTX_INPROC_SERVER,
                                    kIidIUIAutomation,
                                    reinterpret_cast<void**>(&automation)))) {
            automation = nullptr;
            Sleep(2000);
            continue;
        }
        std::wstring text, control;
        bool draggable = false;
        IUIAutomationElement* element = nullptr;
        if (SUCCEEDED(automation->ElementFromPoint(point, &element)) && element) {
            bool onName = false;
            if (IUIAutomationElement* item =
                    FindItemElement(automation, element, &onName)) {
                text = DescribeItem(item, windowKind != 2);
                // In the shell every item can be dragged, also folders and
                // files with a hidden extension. Elsewhere only trust files.
                draggable = onName && (windowKind == 1 || !text.empty());
                item->Release();
            }
            if (wantControl) control = DescribeControl(element);
            element->Release();
        }
        PublishLabel(text.c_str(), point, control.c_str(), draggable);
        lastProbe = point;
        haveProbe = true;
        probedControl = wantControl;
    }
    if (automation) automation->Release();
    if (SUCCEEDED(initResult)) CoUninitialize();
    return 0;
}

void StartUiaThread() {
    if (g_uiaThread) return;
    g_uiaStop = 0;
    g_uiaThread = CreateThread(nullptr, 0, UiaThread, nullptr, 0, nullptr);
}

void StopUiaThread() {
    if (!g_uiaThread) return;
    g_uiaStop = 1;
    WaitForSingleObject(g_uiaThread, 1500);
    CloseHandle(g_uiaThread);
    g_uiaThread = nullptr;
}

// ---- Info badges (keys, layout, drag operation, hung app, resize size,
// click counter, monitor, app/control info, color picker, quick info) ----
struct InfoStrings {
    PCWSTR copy, move, link, notResponding, monitor, copied, cut, pasted, undo, redo, saved, working, done, driveIn, driveOut, dropped, moved, linked, selectAll, find, print, newItem, open, close, bold, italic, underline, refresh, screenshot, closeWindow, showDesktop, notification, chargerOn, chargerOff, lowBattery, netUp, netDown, mic, camera, muted, unmuted, volume, focus, focusStart, focusStop, focusDone, dragging;
};

const InfoStrings& GetInfoStrings() {
    static constexpr InfoStrings english{L"Copy", L"Move", L"Link", L"Not responding", L"Monitor", L"Copied", L"Cut", L"Pasted", L"Undo", L"Redo", L"Saved", L"Working", L"Done", L"Drive connected", L"Drive removed", L"Dropped", L"Moved", L"Linked", L"Select all", L"Find", L"Print", L"New", L"Open", L"Close", L"Bold", L"Italic", L"Underline", L"Refresh", L"Screenshot", L"Close window", L"Show desktop", L"New notification", L"Charger connected", L"Charger disconnected", L"Low battery", L"Network connected", L"Network disconnected", L"Microphone in use", L"Camera in use", L"Muted", L"Sound on", L"Volume", L"Focus", L"Focus started", L"Focus stopped", L"Focus done - take a break", L"Dragging"};
    static constexpr InfoStrings portuguese{L"Copiar", L"Mover", L"Atalho", L"Não responde", L"Monitor", L"Copiado", L"Cortado", L"Colado", L"Anular", L"Refazer", L"Guardado", L"A processar", L"Concluído", L"Unidade ligada", L"Unidade removida", L"Largado", L"Movido", L"Atalho criado", L"Selecionar tudo", L"Localizar", L"Imprimir", L"Novo", L"Abrir", L"Fechar", L"Negrito", L"Itálico", L"Sublinhado", L"Atualizar", L"Captura de ecrã", L"Fechar janela", L"Mostrar ambiente de trabalho", L"Nova notificação", L"Carregador ligado", L"Carregador desligado", L"Bateria fraca", L"Rede ligada", L"Rede desligada", L"Microfone em uso", L"Câmara em uso", L"Sem som", L"Som ligado", L"Volume", L"Foco", L"Foco iniciado", L"Foco parado", L"Foco concluído - faz uma pausa", L"A arrastar"};
    static constexpr InfoStrings brazilian{L"Copiar", L"Mover", L"Atalho", L"Não está respondendo", L"Monitor", L"Copiado", L"Recortado", L"Colado", L"Desfazer", L"Refazer", L"Salvo", L"Processando", L"Concluído", L"Unidade conectada", L"Unidade removida", L"Solto", L"Movido", L"Atalho criado", L"Selecionar tudo", L"Localizar", L"Imprimir", L"Novo", L"Abrir", L"Fechar", L"Negrito", L"Itálico", L"Sublinhado", L"Atualizar", L"Captura de tela", L"Fechar janela", L"Mostrar área de trabalho", L"Nova notificação", L"Carregador conectado", L"Carregador desconectado", L"Bateria fraca", L"Rede conectada", L"Rede desconectada", L"Microfone em uso", L"Câmera em uso", L"Sem som", L"Som ligado", L"Volume", L"Foco", L"Foco iniciado", L"Foco parado", L"Foco concluído - faça uma pausa", L"Arrastando"};
    static constexpr InfoStrings french{L"Copier", L"Déplacer", L"Lien", L"Ne répond pas", L"Écran", L"Copié", L"Coupé", L"Collé", L"Annuler", L"Rétablir", L"Enregistré", L"En cours", L"Terminé", L"Lecteur connecté", L"Lecteur retiré", L"Déposé", L"Déplacé", L"Lien créé", L"Tout sélectionner", L"Rechercher", L"Imprimer", L"Nouveau", L"Ouvrir", L"Fermer", L"Gras", L"Italique", L"Souligné", L"Actualiser", L"Capture d'écran", L"Fermer la fenêtre", L"Afficher le Bureau", L"Nouvelle notification", L"Chargeur branché", L"Chargeur débranché", L"Batterie faible", L"Réseau connecté", L"Réseau déconnecté", L"Microphone utilisé", L"Caméra utilisée", L"Muet", L"Son activé", L"Volume", L"Concentration", L"Concentration démarrée", L"Concentration arrêtée", L"Concentration terminée - faites une pause", L"Glissement"};
    static constexpr InfoStrings german{L"Kopieren", L"Verschieben", L"Verknüpfen", L"Reagiert nicht", L"Monitor", L"Kopiert", L"Ausgeschnitten", L"Eingefügt", L"Rückgängig", L"Wiederholen", L"Gespeichert", L"In Arbeit", L"Fertig", L"Laufwerk verbunden", L"Laufwerk entfernt", L"Abgelegt", L"Verschoben", L"Verknüpft", L"Alles auswählen", L"Suchen", L"Drucken", L"Neu", L"Öffnen", L"Schließen", L"Fett", L"Kursiv", L"Unterstrichen", L"Aktualisieren", L"Screenshot", L"Fenster schließen", L"Desktop anzeigen", L"Neue Benachrichtigung", L"Ladegerät verbunden", L"Ladegerät getrennt", L"Akku schwach", L"Netzwerk verbunden", L"Netzwerk getrennt", L"Mikrofon aktiv", L"Kamera aktiv", L"Stumm", L"Ton an", L"Lautstärke", L"Fokus", L"Fokus gestartet", L"Fokus gestoppt", L"Fokus beendet - mach eine Pause", L"Ziehen"};
    static constexpr InfoStrings italian{L"Copia", L"Sposta", L"Collega", L"Non risponde", L"Monitor", L"Copiato", L"Tagliato", L"Incollato", L"Annulla", L"Ripeti", L"Salvato", L"In corso", L"Fatto", L"Unità collegata", L"Unità rimossa", L"Rilasciato", L"Spostato", L"Collegato", L"Seleziona tutto", L"Trova", L"Stampa", L"Nuovo", L"Apri", L"Chiudi", L"Grassetto", L"Corsivo", L"Sottolineato", L"Aggiorna", L"Schermata", L"Chiudi finestra", L"Mostra desktop", L"Nuova notifica", L"Caricabatterie collegato", L"Caricabatterie scollegato", L"Batteria scarica", L"Rete connessa", L"Rete disconnessa", L"Microfono in uso", L"Fotocamera in uso", L"Audio disattivato", L"Audio attivo", L"Volume", L"Concentrazione", L"Concentrazione avviata", L"Concentrazione interrotta", L"Concentrazione finita - fai una pausa", L"Trascinamento"};
    static constexpr InfoStrings spanish{L"Copiar", L"Mover", L"Vincular", L"No responde", L"Monitor", L"Copiado", L"Cortado", L"Pegado", L"Deshacer", L"Rehacer", L"Guardado", L"En curso", L"Hecho", L"Unidad conectada", L"Unidad extraída", L"Soltado", L"Movido", L"Vinculado", L"Seleccionar todo", L"Buscar", L"Imprimir", L"Nuevo", L"Abrir", L"Cerrar", L"Negrita", L"Cursiva", L"Subrayado", L"Actualizar", L"Captura de pantalla", L"Cerrar ventana", L"Mostrar escritorio", L"Nueva notificación", L"Cargador conectado", L"Cargador desconectado", L"Batería baja", L"Red conectada", L"Red desconectada", L"Micrófono en uso", L"Cámara en uso", L"Silenciado", L"Sonido activado", L"Volumen", L"Concentración", L"Concentración iniciada", L"Concentración detenida", L"Concentración terminada - haz una pausa", L"Arrastrando"};
    const LANGID language = GetUserDefaultUILanguage();
    switch (PRIMARYLANGID(language)) {
    case LANG_PORTUGUESE:
        return SUBLANGID(language) == SUBLANG_PORTUGUESE_BRAZILIAN ? brazilian : portuguese;
    case LANG_FRENCH: return french;
    case LANG_GERMAN: return german;
    case LANG_ITALIAN: return italian;
    case LANG_SPANISH: return spanish;
    default: return english;
    }
}

volatile DWORD g_driveEventTick = 0;
volatile int g_driveEventKind = 0;  // 1 = connected, 2 = removed

enum InfoBadgeId {
    kInfoKeys, kInfoLayout, kInfoDrag, kInfoHung, kInfoResize, kInfoClicks,
    kInfoMonitor, kInfoApp, kInfoColor, kInfoQuick, kInfoEvent, kInfoOp,
    kInfoDrive, kInfoPower, kInfoNet, kInfoNotify, kInfoPrivacy, kInfoVolume,
    kInfoFocus, kInfoCount
};
struct InfoBadge {
    Pill pill;
    float fade = 0.0f;
};
InfoBadge g_info[kInfoCount];

bool KeyDown(int key) { return (GetAsyncKeyState(key) & 0x8000) != 0; }

BOOL CALLBACK CollectMonitorProc(HMONITOR monitor, HDC, LPRECT, LPARAM param) {
    reinterpret_cast<std::vector<HMONITOR>*>(param)->push_back(monitor);
    return TRUE;
}

std::wstring ProcessNameOfWindow(HWND window) {
    DWORD pid = 0;
    GetWindowThreadProcessId(window, &pid);
    std::wstring name;
    if (HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        WCHAR path[MAX_PATH]{};
        DWORD size = ARRAYSIZE(path);
        if (QueryFullProcessImageNameW(process, 0, path, &size)) {
            name = path;
            const size_t slash = name.find_last_of(L"\\/");
            if (slash != std::wstring::npos) name = name.substr(slash + 1);
            const size_t dot = name.find_last_of(L'.');
            if (dot != std::wstring::npos) name.resize(dot);
        }
        CloseHandle(process);
    }
    return name;
}

bool CopyTextToClipboard(HWND owner, const std::wstring& text) {
    if (!OpenClipboard(owner)) return false;
    EmptyClipboard();
    const size_t bytes = (text.size() + 1) * sizeof(wchar_t);
    HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, bytes);
    bool ok = false;
    if (memory) {
        if (void* data = GlobalLock(memory)) {
            memcpy(data, text.c_str(), bytes);
            GlobalUnlock(memory);
            ok = SetClipboardData(CF_UNICODETEXT, memory) != nullptr;
        }
        if (!ok) GlobalFree(memory);
    }
    CloseClipboard();
    return ok;
}

// Reads the pixel color without the overlay windows (layered windows are not
// part of a plain BitBlt).
bool SamplePixel(POINT point, Color* out) {
    HDC screen = GetDC(nullptr);
    HDC memory = CreateCompatibleDC(screen);
    HBITMAP bitmap = CreateCompatibleBitmap(screen, 1, 1);
    bool ok = false;
    if (screen && memory && bitmap) {
        HGDIOBJ old = SelectObject(memory, bitmap);
        if (BitBlt(memory, 0, 0, 1, 1, screen, point.x, point.y, SRCCOPY)) {
            const COLORREF value = GetPixel(memory, 0, 0);
            if (value != CLR_INVALID) {
                *out = Color{GetRValue(value), GetGValue(value), GetBValue(value)};
                ok = true;
            }
        }
        SelectObject(memory, old);
    }
    if (bitmap) DeleteObject(bitmap);
    if (memory) DeleteDC(memory);
    if (screen) ReleaseDC(nullptr, screen);
    return ok;
}

struct AuraEndpointVolume : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE RegisterControlChangeNotify(void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE UnregisterControlChangeNotify(void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetChannelCount(UINT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetMasterVolumeLevel(float, LPCGUID) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetMasterVolumeLevelScalar(float, LPCGUID) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMasterVolumeLevel(float*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMasterVolumeLevelScalar(float* level) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetChannelVolumeLevel(UINT, float, LPCGUID) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetChannelVolumeLevelScalar(UINT, float, LPCGUID) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetChannelVolumeLevel(UINT, float*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetChannelVolumeLevelScalar(UINT, float*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetMute(BOOL, LPCGUID) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMute(BOOL* mute) = 0;
};
const GUID kIidIAudioEndpointVolume =
    {0x5CDF2C82, 0x841E, 0x4546, {0x97, 0x22, 0x0C, 0xF7, 0x40, 0x78, 0x22, 0x9A}};
AuraEndpointVolume* g_volume = nullptr;
DWORD g_volumeAcquired = 0;
DWORD g_volumeTry = 0;

void ReleaseVolume() {
    if (g_volume) {
        g_volume->Release();
        g_volume = nullptr;
    }
}

bool AcquireVolume() {
    ReleaseVolume();
    IMMDeviceEnumerator* enumerator = nullptr;
    if (FAILED(CoCreateInstance(kClsidMMDeviceEnumerator, nullptr, CLSCTX_ALL,
                                kIidIMMDeviceEnumerator,
                                reinterpret_cast<void**>(&enumerator))) ||
        !enumerator) {
        return false;
    }
    IMMDevice* device = nullptr;
    HRESULT hr = enumerator->GetDefaultAudioEndpoint(eRender, eMultimedia, &device);
    enumerator->Release();
    if (FAILED(hr) || !device) return false;
    hr = device->Activate(kIidIAudioEndpointVolume, CLSCTX_ALL, nullptr,
                          reinterpret_cast<void**>(&g_volume));
    device->Release();
    if (FAILED(hr)) {
        g_volume = nullptr;
        return false;
    }
    g_volumeAcquired = GetTickCount();
    return true;
}

// A visible notification toast (small shell flyout window).
BOOL CALLBACK ToastEnumProc(HWND window, LPARAM param) {
    if (!IsWindowVisible(window)) return TRUE;
    WCHAR cls[64]{};
    GetClassNameW(window, cls, ARRAYSIZE(cls));
    if (lstrcmpW(cls, L"Windows.UI.Core.CoreWindow") != 0) return TRUE;
    DWORD cloaked = 0;
    DwmGetWindowAttribute(window, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
    if (cloaked) return TRUE;
    RECT rect{};
    if (!GetWindowRect(window, &rect)) return TRUE;
    const int w = rect.right - rect.left, h = rect.bottom - rect.top;
    if (w < 200 || w > 700 || h < 40 || h > 260) return TRUE;
    if (lstrcmpiW(ProcessNameOfWindow(window).c_str(), L"ShellExperienceHost") != 0) return TRUE;
    *reinterpret_cast<bool*>(param) = true;
    return FALSE;
}

bool ConsentKeyInUse(HKEY key) {
    ULONGLONG start = 0, stop = 1;
    DWORD type = 0, size = sizeof(start);
    if (RegQueryValueExW(key, L"LastUsedTimeStart", nullptr, &type,
                         reinterpret_cast<BYTE*>(&start), &size) != ERROR_SUCCESS ||
        type != REG_QWORD) {
        return false;
    }
    size = sizeof(stop);
    if (RegQueryValueExW(key, L"LastUsedTimeStop", nullptr, &type,
                         reinterpret_cast<BYTE*>(&stop), &size) != ERROR_SUCCESS) {
        return false;
    }
    return start > 0 && stop == 0;
}

bool ScanConsent(HKEY parent, int depth) {
    for (DWORD index = 0;; ++index) {
        WCHAR name[260];
        DWORD length = ARRAYSIZE(name);
        if (RegEnumKeyExW(parent, index, name, &length, nullptr, nullptr, nullptr,
                          nullptr) != ERROR_SUCCESS) {
            break;
        }
        HKEY sub = nullptr;
        if (RegOpenKeyExW(parent, name, 0, KEY_READ, &sub) != ERROR_SUCCESS) continue;
        bool used = ConsentKeyInUse(sub);
        if (!used && depth < 1 && lstrcmpiW(name, L"NonPackaged") == 0) {
            used = ScanConsent(sub, depth + 1);
        }
        RegCloseKey(sub);
        if (used) return true;
    }
    return false;
}

// Is any app using the microphone / webcam right now?
bool CapabilityInUse(PCWSTR capability) {
    std::wstring path =
        L"Software\\Microsoft\\Windows\\CurrentVersion\\CapabilityAccessManager\\ConsentStore\\";
    path += capability;
    HKEY root = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, path.c_str(), 0, KEY_READ, &root) != ERROR_SUCCESS) {
        return false;
    }
    const bool used = ScanConsent(root, 0);
    RegCloseKey(root);
    return used;
}

DWORD g_focusEnd = 0;       // tick when the focus timer ends (0 = off)
int g_focusMessage = 0;     // 1 started, 2 stopped, 3 done
DWORD g_focusMessageUntil = 0;

void ToggleFocusTimer(int minutes) {
    const DWORD now = GetTickCount();
    if (g_focusEnd) {
        g_focusEnd = 0;
        g_focusMessage = 2;
    } else {
        g_focusEnd = now + static_cast<DWORD>(minutes) * 60000u;
        if (!g_focusEnd) g_focusEnd = 1;
        g_focusMessage = 1;
    }
    g_focusMessageUntil = now + 2500;
}

void UpdateInfoBadges(const Settings& settings, POINT point, float elapsed) {
    const InfoStrings& strings = GetInfoStrings();
    const DWORD now = GetTickCount();
    std::wstring want[kInfoCount];
    const bool active = g_enabled && !g_fullscreenPaused && !g_nativeModeActive;

    const bool ctrl = KeyDown(VK_CONTROL), shift = KeyDown(VK_SHIFT),
               alt = KeyDown(VK_MENU), win = KeyDown(VK_LWIN) || KeyDown(VK_RWIN);
    // Left Alt only: AltGr (Ctrl+Right Alt) is used to type characters.
    const bool altLeft = KeyDown(VK_LMENU);
    static DWORD modeSince = 0;
    const bool quickRaw = ctrl && shift && altLeft;
    const bool colorRaw = ctrl && altLeft && !shift;
    const bool anyMode = quickRaw || colorRaw;
    if (!anyMode) modeSince = 0;
    else if (!modeSince) modeSince = now;
    const bool modeHeld = anyMode && now - modeSince > 350;
    const bool quickMode = quickRaw && modeHeld;
    // Color picker: any other key pressed during the hold (Ctrl+Alt+V, Ctrl+Alt+Del,
    // Ctrl+Alt+Tab...) cancels it, so ordinary shortcuts never touch the clipboard.
    static bool pickCancelled = false;
    if (!ctrl && !altLeft) pickCancelled = false;
    if (ctrl && altLeft && (shift || win)) pickCancelled = true;
    if (colorRaw && !pickCancelled) {
        for (int key = 0x08; key <= 0xFE; ++key) {
            if (key == VK_SHIFT || key == VK_LSHIFT || key == VK_RSHIFT ||
                key == VK_CONTROL || key == VK_LCONTROL || key == VK_RCONTROL ||
                key == VK_MENU || key == VK_LMENU || key == VK_RMENU) continue;
            if (KeyDown(key)) { pickCancelled = true; break; }
        }
        if (modeHeld && !pickCancelled) {
            // Secure desktop (Ctrl+Alt+Del screen) is not accessible: cancel.
            HDESK input = OpenInputDesktop(0, FALSE, DESKTOP_READOBJECTS);
            if (!input) pickCancelled = true; else CloseDesktop(input);
        }
    }
    const bool colorMode = colorRaw && modeHeld && !pickCancelled;
    const bool appMode = ctrl && shift && !altLeft;

    if (active) {
        // Held keys (only after a short hold, so Ctrl+C does not flash).
        static DWORD modifierSince = 0;
        const bool anyModifier = ctrl || shift || alt || win;
        if (!anyModifier) modifierSince = 0;
        else if (!modifierSince) modifierSince = now;
        bool letterDown = false;
        if (anyModifier) {
            for (int key = 'A'; key <= 'Z'; ++key) {
                if (KeyDown(key)) { letterDown = true; break; }
            }
        }
        if (settings.keysBadge && anyModifier && !letterDown &&
            now - modifierSince > 350 && !quickMode && !colorMode && !appMode) {
            std::wstring keys;
            auto add = [&](bool on, PCWSTR name) {
                if (!on) return;
                if (!keys.empty()) keys += L"+";
                keys += name;
            };
            add(ctrl, L"Ctrl"); add(shift, L"Shift"); add(alt, L"Alt"); add(win, L"Win");
            want[kInfoKeys] = keys;
        }

        // Keyboard layout change.
        static HKL lastLayout = nullptr;
        static DWORD layoutUntil = 0;
        static WCHAR layoutText[8] = L"";
        {
            HWND foreground = GetForegroundWindow();
            HKL layout = GetKeyboardLayout(
                foreground ? GetWindowThreadProcessId(foreground, nullptr) : 0);
            if (layout && layout != lastLayout) {
                if (lastLayout && settings.layoutBadge) {
                    WCHAR code[16]{};
                    if (GetLocaleInfoW(MAKELCID(LOWORD(layout), SORT_DEFAULT),
                                       LOCALE_SISO639LANGNAME, code, ARRAYSIZE(code))) {
                        for (WCHAR* c = code; *c; ++c) *c = static_cast<WCHAR>(towupper(*c));
                        lstrcpynW(layoutText, code, ARRAYSIZE(layoutText));
                        layoutUntil = now + 1500;
                    }
                }
                lastLayout = layout;
            }
            if (settings.layoutBadge && now < layoutUntil) want[kInfoLayout] = layoutText;
        }

        // Drag operation while dragging a file.
        static bool leftPrev = false, downOnItem = false, dragging = false;
        static POINT downPoint{};
        const bool left = KeyDown(VK_LBUTTON);
        if (left && !leftPrev) {
            downPoint = point;
            dragging = false;
            AcquireSRWLockShared(&g_labelLock);
            downOnItem = g_labelDraggable && now - g_labelStamp < 700 &&
                         std::abs(g_labelPoint.x - point.x) < 32 &&
                         std::abs(g_labelPoint.y - point.y) < 32;
            ReleaseSRWLockShared(&g_labelLock);
        }
        if (left && downOnItem && (std::abs(point.x - downPoint.x) > 14 ||
                                   std::abs(point.y - downPoint.y) > 14)) {
            dragging = true;
        }
        bool dragCancelled = false;
        if (!left) { dragging = false; downOnItem = false; }
        else if (dragging && KeyDown(VK_ESCAPE)) {
            // Esc cancels the drag while the button is still held.
            dragging = false;
            downOnItem = false;
            dragCancelled = true;
        }
        if (settings.dragBadge && dragging) {
            if (ctrl && shift) want[kInfoDrag] = std::wstring(L"↪ ") + strings.link;
            else if (ctrl) want[kInfoDrag] = std::wstring(L"+ ") + strings.copy;
            else if (shift) want[kInfoDrag] = std::wstring(L"→ ") + strings.move;
            else if (alt) want[kInfoDrag] = std::wstring(L"↪ ") + strings.link;
            // Without a key the result depends on the target (same drive or
            // not), so do not guess between copy and move.
            else want[kInfoDrag] = strings.dragging;
        }

        // Click counter.
        static DWORD lastClickTick = 0;
        static POINT lastClickPoint{};
        static int clickCount = 0;
        static DWORD clickUntil = 0;
        static bool clickPrev = false;
        if (left && !clickPrev) {
            if (lastClickTick && now - lastClickTick <= GetDoubleClickTime() &&
                std::abs(point.x - lastClickPoint.x) < 6 &&
                std::abs(point.y - lastClickPoint.y) < 6) {
                ++clickCount;
            } else {
                clickCount = 1;
            }
            lastClickTick = now;
            lastClickPoint = point;
            if (clickCount >= 2) clickUntil = now + 800;
        }
        clickPrev = left;
        leftPrev = left;
        if (settings.clickBadge && now < clickUntil && clickCount >= 2) {
            want[kInfoClicks] = L"x" + std::to_wstring(clickCount);
        }

        // Window under the cursor: frozen app / app info.
        static DWORD windowCheck = 0;
        static HWND cachedRoot = nullptr;
        static bool cachedHung = false;
        static std::wstring cachedApp;
        if (now - windowCheck > 300) {
            windowCheck = now;
            HWND window = WindowFromPoint(point);
            HWND root = window ? GetAncestor(window, GA_ROOT) : nullptr;
            WCHAR cls[64]{};
            if (root) GetClassNameW(root, cls, ARRAYSIZE(cls));
            const bool shell = lstrcmpW(cls, L"Progman") == 0 ||
                               lstrcmpW(cls, L"WorkerW") == 0 ||
                               lstrcmpW(cls, L"Shell_TrayWnd") == 0 ||
                               lstrcmpW(cls, L"Shell_SecondaryTrayWnd") == 0;
            cachedHung = root && !shell && IsHungAppWindow(root);
            if (root != cachedRoot || appMode) {
                if (root && appMode) {
                    WCHAR title[64]{};
                    GetWindowTextW(root, title, ARRAYSIZE(title));
                    std::wstring text = ProcessNameOfWindow(root);
                    if (text.empty()) text = cls;
                    if (title[0]) {
                        text += L" · ";
                        text += title;
                    }
                    if (text.size() > 30) text.resize(30);
                    cachedApp = text;
                } else if (!appMode) {
                    cachedApp.clear();
                }
                cachedRoot = root;
            }
        }
        if (settings.hungBadge && cachedHung) want[kInfoHung] = strings.notResponding;
        if (settings.appInfoBadge && appMode && !cachedApp.empty()) {
            std::wstring text = cachedApp;
            AcquireSRWLockShared(&g_labelLock);
            if (g_ctrlText[0] && now - g_labelStamp < 900) {
                text += L" · ";
                text += g_ctrlText;
            }
            ReleaseSRWLockShared(&g_labelLock);
            want[kInfoApp] = text;
        }

        // Window size while resizing.
        if (settings.resizeBadge) {
            HWND foreground = GetForegroundWindow();
            GUITHREADINFO gui{sizeof(gui)};
            if (foreground &&
                GetGUIThreadInfo(GetWindowThreadProcessId(foreground, nullptr), &gui) &&
                (gui.flags & GUI_INMOVESIZE)) {
                RECT rect{};
                if (GetWindowRect(foreground, &rect)) {
                    want[kInfoResize] = std::to_wstring(rect.right - rect.left) +
                                        L" × " + std::to_wstring(rect.bottom - rect.top);
                }
            }
        }

        // Monitor change.
        static HMONITOR lastMonitor = nullptr;
        static DWORD monitorUntil = 0;
        static std::wstring monitorText;
        HMONITOR monitor = MonitorFromPoint(point, MONITOR_DEFAULTTONEAREST);
        if (monitor && monitor != lastMonitor) {
            if (lastMonitor && settings.monitorBadge) {
                std::vector<HMONITOR> monitors;
                EnumDisplayMonitors(nullptr, nullptr, CollectMonitorProc,
                                    reinterpret_cast<LPARAM>(&monitors));
                int index = 0;
                for (size_t i = 0; i < monitors.size(); ++i) {
                    if (monitors[i] == monitor) index = static_cast<int>(i) + 1;
                }
                MONITORINFO info{sizeof(info)};
                if (index && GetMonitorInfoW(monitor, &info)) {
                    monitorText = std::wstring(strings.monitor) + L" " +
                        std::to_wstring(index) + L" · " +
                        std::to_wstring(info.rcMonitor.right - info.rcMonitor.left) + L"×" +
                        std::to_wstring(info.rcMonitor.bottom - info.rcMonitor.top);
                    monitorUntil = now + 1800;
                }
            }
            lastMonitor = monitor;
        }
        if (settings.monitorBadge && now < monitorUntil) want[kInfoMonitor] = monitorText;

        // Color picker (Ctrl+Alt): the color is copied when the keys are released.
        static DWORD copiedUntil = 0;
        static std::wstring copiedText;
        static std::wstring pickedHex;
        Color picked{};
        if (settings.colorPicker && colorMode && SamplePixel(point, &picked)) {
            WCHAR hex[16];
            wsprintfW(hex, L"#%02X%02X%02X", picked.r, picked.g, picked.b);
            pickedHex = hex;
            copiedUntil = 0;
            want[kInfoColor] = pickedHex;
            g_info[kInfoColor].pill.swatchColor = picked;
        } else if (!pickedHex.empty() && !colorMode) {
            bool secure = false;
            if (HDESK input = OpenInputDesktop(0, FALSE, DESKTOP_READOBJECTS)) CloseDesktop(input);
            else secure = true;
            if (!quickRaw && !pickCancelled && !secure && settings.colorPicker &&
                CopyTextToClipboard(g_overlay, pickedHex)) {
                copiedUntil = now + 1400;
                copiedText = std::wstring(strings.copied) + L" " + pickedHex;
            }
            pickedHex.clear();
        }
        if (now < copiedUntil) want[kInfoColor] = copiedText;

        // Clipboard / undo / save shortcuts and the result of a drop.
        static std::wstring eventText;
        static DWORD eventUntil = 0;
        static DWORD pendingClipboard = 0;
        static int pendingKind = 0;
        static DWORD pendingStart = 0;
        static bool keyPrev[6] = {};
        static bool dragWas = false;
        const int shortcutKeys[6] = {'C', 'X', 'V', 'Z', 'Y', 'S'};
        bool shortcutDown[6];
        for (int i = 0; i < 6; ++i) shortcutDown[i] = KeyDown(shortcutKeys[i]);
        if (settings.clipboardBadge && ctrl && !altLeft) {
            if (shortcutDown[0] && !keyPrev[0]) { pendingKind = 1; pendingStart = now; pendingClipboard = GetClipboardSequenceNumber(); }
            if (shortcutDown[1] && !keyPrev[1]) { pendingKind = 2; pendingStart = now; pendingClipboard = GetClipboardSequenceNumber(); }
            auto flash = [&](PCWSTR text) { eventText = text; eventUntil = now + 1100; };
            if (shortcutDown[2] && !keyPrev[2] && !shift) flash(strings.pasted);
            if (shortcutDown[3] && !keyPrev[3]) flash(shift ? strings.redo : strings.undo);
            if (shortcutDown[4] && !keyPrev[4]) flash(strings.redo);
            if (shortcutDown[5] && !keyPrev[5] && !shift) flash(strings.saved);
        }
        for (int i = 0; i < 6; ++i) keyPrev[i] = shortcutDown[i];
        {
            struct Combo { int key; PCWSTR InfoStrings::*text; };
            static const Combo combos[] = {
                {'A', &InfoStrings::selectAll}, {'F', &InfoStrings::find},
                {'P', &InfoStrings::print}, {'N', &InfoStrings::newItem},
                {'O', &InfoStrings::open}, {'W', &InfoStrings::close},
                {'B', &InfoStrings::bold}, {'I', &InfoStrings::italic},
                {'U', &InfoStrings::underline}, {'R', &InfoStrings::refresh},
            };
            static bool comboPrev[ARRAYSIZE(combos)] = {};
            static bool f4Prev = false, deskPrev = false, snapPrev = false, shotPrev = false;
            auto flashEvent = [&](PCWSTR text) { eventText = text; eventUntil = now + 1100; };
            for (size_t i = 0; i < ARRAYSIZE(combos); ++i) {
                const bool down = KeyDown(combos[i].key);
                if (settings.clipboardBadge && ctrl && !altLeft && !shift && down &&
                    !comboPrev[i]) {
                    flashEvent(strings.*(combos[i].text));
                }
                comboPrev[i] = down;
            }
            const bool f4 = KeyDown(VK_F4), desk = KeyDown('D'),
                       snap = KeyDown(VK_SNAPSHOT), shot = KeyDown('S');
            if (settings.clipboardBadge) {
                if (altLeft && f4 && !f4Prev) flashEvent(strings.closeWindow);
                if (win && !ctrl && desk && !deskPrev) flashEvent(strings.showDesktop);
                if ((snap && !snapPrev) || (win && shift && shot && !shotPrev)) {
                    flashEvent(strings.screenshot);
                }
            }
            f4Prev = f4; deskPrev = desk; snapPrev = snap; shotPrev = shot;
        }
        if (pendingKind) {
            if (GetClipboardSequenceNumber() != pendingClipboard) {
                eventText = pendingKind == 1 ? strings.copied : strings.cut;
                eventUntil = now + 1100;
                pendingKind = 0;
            } else if (now - pendingStart > 800) {
                pendingKind = 0;
            }
        }
        if (dragWas && !dragging && !dragCancelled && settings.fileOpBadge) {
            if (ctrl && shift) eventText = strings.linked;
            else if (ctrl) eventText = strings.copied;
            else if (shift) eventText = strings.moved;
            else if (alt) eventText = strings.linked;
            else eventText = strings.dropped;
            eventUntil = now + 1400;
        }
        dragWas = dragging;
        if (now < eventUntil) want[kInfoEvent] = eventText;

        // Long file operations (Explorer copy / move / delete progress window).
        static DWORD opCheck = 0;
        static int opPercent = -1;
        static bool opActive = false;
        static DWORD opSince = 0;
        static DWORD doneUntil = 0;
        if (settings.fileOpBadge && now - opCheck > 400) {
            opCheck = now;
            bool found = false;
            int percent = -1;
            for (HWND w = FindWindowExW(nullptr, nullptr, L"OperationStatusWindow", nullptr);
                 w; w = FindWindowExW(nullptr, w, L"OperationStatusWindow", nullptr)) {
                if (!IsWindowVisible(w)) continue;
                found = true;
                WCHAR title[96]{};
                GetWindowTextW(w, title, ARRAYSIZE(title));
                for (const WCHAR* c = title; *c; ++c) {
                    if (*c >= L'0' && *c <= L'9') {
                        percent = _wtoi(c);
                        break;
                    }
                }
                break;
            }
            if (found) {
                if (!opActive) opSince = now;
                opActive = true;
                opPercent = percent;
            } else if (opActive) {
                if (now - opSince > 1200) doneUntil = now + 2200;
                opActive = false;
            }
        }
        if (settings.fileOpBadge) {
            if (opActive) {
                want[kInfoOp] = std::wstring(strings.working) +
                    (opPercent >= 0 && opPercent <= 100
                         ? L" " + std::to_wstring(opPercent) + L"%" : L"");
            } else if (now < doneUntil) {
                want[kInfoOp] = strings.done;
            }
        }

        // Drive connected / removed (reported by the overlay window).
        if (settings.driveBadge && g_driveEventTick && now - g_driveEventTick < 2500) {
            want[kInfoDrive] = g_driveEventKind == 1 ? strings.driveIn : strings.driveOut;
        }

        // Charger / low battery.
        static DWORD powerCheck = 0;
        static int lastAc = -1;
        static bool lowWarned20 = false, lowWarned10 = false;
        static std::wstring powerText;
        static DWORD powerUntil = 0;
        if (settings.powerBadge && now - powerCheck > 2000) {
            powerCheck = now;
            SYSTEM_POWER_STATUS power{};
            if (GetSystemPowerStatus(&power) && power.ACLineStatus != 255) {
                const int ac = power.ACLineStatus;
                const int percent = power.BatteryLifePercent <= 100 ? power.BatteryLifePercent : -1;
                const std::wstring suffix =
                    percent >= 0 ? L" " + std::to_wstring(percent) + L"%" : L"";
                if (lastAc != -1 && ac != lastAc) {
                    powerText = std::wstring(ac == 1 ? strings.chargerOn : strings.chargerOff) + suffix;
                    powerUntil = now + 2800;
                }
                lastAc = ac;
                if (ac == 1 || percent > 25) { lowWarned20 = false; lowWarned10 = false; }
                if (ac == 0 && percent >= 0) {
                    if (percent <= 10 && !lowWarned10) {
                        lowWarned10 = lowWarned20 = true;
                        powerText = std::wstring(strings.lowBattery) + suffix;
                        powerUntil = now + 4000;
                    } else if (percent <= 20 && !lowWarned20) {
                        lowWarned20 = true;
                        powerText = std::wstring(strings.lowBattery) + suffix;
                        powerUntil = now + 4000;
                    }
                }
            }
        }
        if (settings.powerBadge && now < powerUntil) want[kInfoPower] = powerText;

        // Network connected / disconnected.
        static DWORD netCheck = 0;
        static int netState = -1;
        static DWORD netUntil = 0;
        static std::wstring netText;
        if (settings.networkBadge && now - netCheck > 3000) {
            netCheck = now;
            DWORD interfaceIndex = 0;
            const int up = GetBestInterface(0x08080808, &interfaceIndex) == NO_ERROR ? 1 : 0;
            if (netState != -1 && up != netState) {
                netText = up ? strings.netUp : strings.netDown;
                netUntil = now + 2800;
            }
            netState = up;
        }
        if (settings.networkBadge && now < netUntil) want[kInfoNet] = netText;

        // Notification toast appearing.
        static DWORD toastCheck = 0;
        static bool toastPrev = false;
        static DWORD toastUntil = 0;
        if (settings.notificationBadge && now - toastCheck > 500) {
            toastCheck = now;
            bool found = false;
            EnumWindows(ToastEnumProc, reinterpret_cast<LPARAM>(&found));
            if (found && !toastPrev) toastUntil = now + 2000;
            toastPrev = found;
        }
        if (settings.notificationBadge && now < toastUntil) {
            want[kInfoNotify] = strings.notification;
        }

        // Microphone / camera in use (persistent while active).
        static DWORD privacyCheck = 0;
        static bool micOn = false, camOn = false;
        if (settings.privacyBadge && now - privacyCheck > 2000) {
            privacyCheck = now;
            micOn = CapabilityInUse(L"microphone");
            camOn = CapabilityInUse(L"webcam");
        }
        if (settings.privacyBadge && (micOn || camOn)) {
            std::wstring text;
            if (micOn) text = strings.mic;
            if (camOn) text += (text.empty() ? L"" : L" · ") + std::wstring(strings.camera);
            want[kInfoPrivacy] = text;
        }

        // Volume / mute changes.
        static float lastVolume = -1.0f;
        static int lastMute = -1;
        static DWORD volumeUntil = 0;
        static std::wstring volumeText;
        if (settings.volumeBadge) {
            if (g_volume && now - g_volumeAcquired > 15000) ReleaseVolume();
            if (!g_volume && now - g_volumeTry > 2000) {
                g_volumeTry = now;
                AcquireVolume();
            }
            float level = 0.0f;
            BOOL mute = FALSE;
            if (g_volume && SUCCEEDED(g_volume->GetMasterVolumeLevelScalar(&level)) &&
                SUCCEEDED(g_volume->GetMute(&mute))) {
                const int percent = static_cast<int>(level * 100.0f + 0.5f);
                if (lastVolume >= 0.0f && lastMute != -1) {
                    if (static_cast<int>(mute) != lastMute) {
                        volumeText = mute ? strings.muted : strings.unmuted;
                        volumeUntil = now + 1500;
                    } else if (percent != static_cast<int>(lastVolume * 100.0f + 0.5f)) {
                        volumeText = std::wstring(strings.volume) + L" " + std::to_wstring(percent) + L"%";
                        volumeUntil = now + 1500;
                    }
                }
                lastVolume = level;
                lastMute = mute ? 1 : 0;
            }
            if (now < volumeUntil) want[kInfoVolume] = volumeText;
        } else if (g_volume) {
            ReleaseVolume();
        }

        // Focus timer (started from the tray menu).
        if (g_focusEnd && static_cast<int>(now - g_focusEnd) >= 0) {
            g_focusEnd = 0;
            g_focusMessage = 3;
            g_focusMessageUntil = now + 6000;
        }
        if (now < g_focusMessageUntil && g_focusMessage) {
            want[kInfoFocus] = g_focusMessage == 1 ? strings.focusStart
                             : (g_focusMessage == 2 ? strings.focusStop : strings.focusDone);
        } else if (g_focusEnd && quickMode) {
            const DWORD remaining = (g_focusEnd - now) / 1000;
            WCHAR clock[32];
            wsprintfW(clock, L" %02u:%02u", remaining / 60, remaining % 60);
            want[kInfoFocus] = std::wstring(strings.focus) + clock;
        }

        // Quick info: time, date and battery.
        if (settings.quickInfo && quickMode) {
            SYSTEMTIME time{};
            GetLocalTime(&time);
            WCHAR line[64];
            wsprintfW(line, L"%02u:%02u · %02u/%02u", time.wHour, time.wMinute,
                      time.wDay, time.wMonth);
            std::wstring text = line;
            SYSTEM_POWER_STATUS power{};
            if (GetSystemPowerStatus(&power) && power.BatteryLifePercent <= 100) {
                text += L" · " + std::to_wstring(power.BatteryLifePercent) + L"%";
                if (power.ACLineStatus == 1) text += L" ⚡";
            }
            want[kInfoQuick] = text;
        }
    }

    const float step = std::min(1.0f, elapsed * 14.0f);
    for (int i = 0; i < kInfoCount; ++i) {
        InfoBadge& badge = g_info[i];
        if (!want[i].empty()) {
            if (badge.pill.text != want[i]) BuildPill(badge.pill, want[i], i == kInfoColor);
            badge.fade += (1.0f - badge.fade) * step;
        } else {
            badge.fade += (0.0f - badge.fade) * step;
            if (badge.fade < 0.01f) badge.fade = 0.0f;
        }
    }
}

bool AnyInfoBadgeVisible() {
    for (const InfoBadge& badge : g_info) {
        if (badge.fade > 0.02f) return true;
    }
    return false;
}

float g_capsFade = 0.0f;
float g_fileFade = 0.0f;

// Called every tick from the overlay thread.
void UpdateOverlayExtras(const Settings& settings, POINT point, float elapsed) {
    const bool uiaAllowed = g_enabled && !g_fullscreenPaused && !g_nativeModeActive;
    g_uiaWantControl = uiaAllowed && settings.appInfoBadge && KeyDown(VK_CONTROL) &&
                       KeyDown(VK_SHIFT) && !KeyDown(VK_MENU);
    g_uiaWanted = uiaAllowed &&
                  (settings.fileTypeLabel || settings.dragBadge || g_uiaWantControl);
    UpdateInfoBadges(settings, point, elapsed);
    float fileTarget = 0.0f;
    if (settings.fileTypeLabel && g_uiaWanted) {
        WCHAR text[32]{};
        DWORD stamp = 0;
        POINT where{};
        AcquireSRWLockShared(&g_labelLock);
        lstrcpynW(text, g_labelText, ARRAYSIZE(text));
        stamp = g_labelStamp;
        where = g_labelPoint;
        ReleaseSRWLockShared(&g_labelLock);
        const bool fresh = text[0] && GetTickCount() - stamp < 700 &&
                           std::abs(where.x - point.x) < 80 &&
                           std::abs(where.y - point.y) < 80;
        if (fresh) {
            fileTarget = 1.0f;
            if (g_filePill.text != text) BuildPill(g_filePill, text);
        }
    }
    const float step = std::min(1.0f, elapsed * 14.0f);
    g_fileFade += (fileTarget - g_fileFade) * step;
    if (g_fileFade < 0.01f && fileTarget == 0.0f) g_fileFade = 0.0f;

    const bool caps = settings.capsLockBadge && g_enabled && !g_fullscreenPaused &&
                      (GetKeyState(VK_CAPITAL) & 1);
    if (caps && g_capsPill.text.empty()) BuildPill(g_capsPill, L"CAPS");
    g_capsFade += ((caps ? 1.0f : 0.0f) - g_capsFade) * step;
    if (g_capsFade < 0.01f && !caps) g_capsFade = 0.0f;
}

bool HasExtraVisuals() {
    return g_fileFade > 0.02f || g_capsFade > 0.02f || g_shakeBoost > 0.02f ||
           g_pulse > 0.05f || AnyInfoBadgeVisible();
}

// Pulse / shake modifiers applied to the per-frame copy of the settings.
void ApplyDynamicEffects(Settings& settings) {
    const float pulse = g_pulse;
    const float shake = g_shakeBoost;
    settings.cursorSize = static_cast<int>(
        settings.cursorSize * (1.0f + 0.4f * pulse + 1.8f * shake));
    settings.size = static_cast<int>(settings.size * (1.0f + 0.3f * pulse));
    settings.intensity = std::min(
        300, static_cast<int>(settings.intensity * (1.0f + 0.6f * pulse)));
}

void DrawExtras(std::uint32_t* pixels, int width, int height, int left, int top,
                POINT point, const Settings& settings,
                const std::array<float, 256>& falloffLut) {
    const float cx = static_cast<float>(point.x - left);
    const float cy = static_cast<float>(point.y - top);
    const Color palette[] = {settings.primary, settings.secondary,
                             settings.tertiary};
    if (g_pulse > 0.05f) {
        StampGlow(pixels, width, height, cx, cy, 16.0f + 40.0f * g_pulse,
                  16.0f + 40.0f * g_pulse, 0.0f, settings.primary,
                  95.0f * g_pulse, falloffLut);
        StampGlow(pixels, width, height, cx, cy, 10.0f + 22.0f * g_pulse,
                  10.0f + 22.0f * g_pulse, 0.0f, settings.tertiary,
                  80.0f * g_pulse, falloffLut);
    }
    if (g_shakeBoost > 0.02f) {
        const float b = g_shakeBoost;
        for (int ring = 0; ring < 3; ++ring) {
            const float radius = 26.0f + (1.0f - b) * 120.0f + ring * 20.0f;
            for (int i = 0; i < 28; ++i) {
                const float angle = 6.2831853f * i / 28.0f + g_phase * 0.6f;
                StampGlow(pixels, width, height, cx + std::cos(angle) * radius,
                          cy + std::sin(angle) * radius, 3.2f, 3.2f, angle,
                          palette[ring], 150.0f * b, falloffLut);
            }
        }
    }
    const int virtualRight =
        GetSystemMetrics(SM_XVIRTUALSCREEN) + GetSystemMetrics(SM_CXVIRTUALSCREEN);
    const int virtualBottom =
        GetSystemMetrics(SM_YVIRTUALSCREEN) + GetSystemMetrics(SM_CYVIRTUALSCREEN);
    if (g_fileFade > 0.02f) {
        int x = static_cast<int>(cx) + 26;
        int y = static_cast<int>(cy) + 28;
        if (point.x + 26 + g_filePill.w > virtualRight) {
            x = static_cast<int>(cx) - 26 - g_filePill.w;
        }
        if (point.y + 28 + g_filePill.h > virtualBottom) {
            y = static_cast<int>(cy) - 28 - g_filePill.h;
        }
        DrawPill(pixels, width, height, x, y, g_filePill, g_fileFade, settings);
    }
    {
        float total = 0.0f;
        for (const InfoBadge& badge : g_info) {
            if (badge.fade > 0.02f) total += (badge.pill.h + 4) * badge.fade;
        }
        if (total > 0.0f) {
            float y = cy + 28.0f;
            if (g_fileFade > 0.02f) y += (g_filePill.h + 4) * g_fileFade;
            if (point.y + (y - cy) + total > virtualBottom) {
                y = cy - 34.0f - total - (g_capsFade > 0.02f ? g_capsPill.h + 4 : 0);
            }
            for (const InfoBadge& badge : g_info) {
                if (badge.fade <= 0.02f) continue;
                int x = static_cast<int>(cx) + 26;
                if (point.x + 26 + badge.pill.w > virtualRight) {
                    x = static_cast<int>(cx) - 26 - badge.pill.w;
                }
                DrawPill(pixels, width, height, x, static_cast<int>(y), badge.pill,
                         badge.fade, settings);
                y += (badge.pill.h + 4) * badge.fade;
            }
        }
    }
    if (g_capsFade > 0.02f) {
        int x = static_cast<int>(cx) + 26;
        int y = static_cast<int>(cy) - 30 - g_capsPill.h;
        if (point.x + 26 + g_capsPill.w > virtualRight) {
            x = static_cast<int>(cx) - 26 - g_capsPill.w;
        }
        DrawPill(pixels, width, height, x, y, g_capsPill, g_capsFade, settings);
    }
}

// ---- Generated neon tray icon ----
HICON CreateNeonTrayIcon(const Settings& settings, bool active) {
    const int size = std::clamp(GetSystemMetrics(SM_CXSMICON), 16, 48);
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = size;
    info.bmiHeader.biHeight = -size;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HDC screen = GetDC(nullptr);
    HBITMAP color = CreateDIBSection(screen, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    ReleaseDC(nullptr, screen);
    if (!color || !bits) {
        if (color) DeleteObject(color);
        return nullptr;
    }
    const bool triangle = settings.trayIcon == kTrayIconTriangle;
    Path poly;
    if (triangle) {
        // The outline of the Galaxy Neon pointer, centered in the icon.
        poly = GxArrowShape();
        float minX = 1e9f, minY = 1e9f, maxX = -1e9f, maxY = -1e9f;
        for (const Vec2& p : poly) {
            minX = std::min(minX, p.x); maxX = std::max(maxX, p.x);
            minY = std::min(minY, p.y); maxY = std::max(maxY, p.y);
        }
        const float fit = 0.78f / std::max(maxX - minX, maxY - minY);
        for (Vec2& p : poly) {
            p.x = 0.5f + (p.x - (minX + maxX) * 0.5f) * fit;
            p.y = 0.5f + (p.y - (minY + maxY) * 0.5f) * fit;
        }
    } else {
        poly = {{0.20f, 0.08f}, {0.20f, 0.84f}, {0.38f, 0.67f}, {0.51f, 0.93f},
                {0.63f, 0.87f}, {0.50f, 0.62f}, {0.74f, 0.62f}};
    }
    const int n = static_cast<int>(poly.size());
    auto* pixels = static_cast<std::uint32_t*>(bits);
    const float pw = 1.0f / size;
    for (int py = 0; py < size; ++py) {
        for (int px = 0; px < size; ++px) {
            const float u = (px + 0.5f) * pw;
            const float v = (py + 0.5f) * pw;
            float best = 1e9f;
            bool inside = false;
            for (int i = 0, j = n - 1; i < n; j = i++) {
                const float ax = poly[j].x, ay = poly[j].y;
                const float bx = poly[i].x, by = poly[i].y;
                if (((ay > v) != (by > v)) &&
                    (u < (bx - ax) * (v - ay) / (by - ay) + ax)) {
                    inside = !inside;
                }
                const float ex = bx - ax, ey = by - ay;
                const float t = std::clamp(
                    ((u - ax) * ex + (v - ay) * ey) /
                        std::max(ex * ex + ey * ey, 1e-9f),
                    0.0f, 1.0f);
                const float dx = u - (ax + ex * t), dy = v - (ay + ey * t);
                best = std::min(best, std::sqrt(dx * dx + dy * dy));
            }
            const float sd = inside ? -best : best;
            // One color and a clear inside, like the pointer itself.
            const Color base = triangle
                ? settings.primary
                : MixThree(settings.primary, settings.secondary,
                           settings.tertiary,
                           std::clamp((u + v) * 0.62f - 0.08f, 0.0f, 1.0f));
            const float glow = std::exp(-std::max(sd, 0.0f) * 9.0f / 1.0f) * 0.5f *
                               (sd > 0 ? 1.0f : 0.0f);
            const float fillA = std::clamp(-sd / pw + 0.5f, 0.0f, 1.0f) *
                                (triangle ? 0.12f : 0.4f);
            const float strokeA = std::clamp(
                (0.65f * pw * 1.6f - std::fabs(sd)) / pw + 0.5f, 0.0f, 1.0f);
            float a = 0, r = 0, g = 0, b = 0;
            auto over = [&](float la, float lr, float lg, float lb) {
                const float oa = la + a * (1.0f - la);
                if (oa <= 0.0f) return;
                r = (lr * la + r * a * (1.0f - la)) / oa;
                g = (lg * la + g * a * (1.0f - la)) / oa;
                b = (lb * la + b * a * (1.0f - la)) / oa;
                a = oa;
            };
            over(glow, base.r, base.g, base.b);
            over(fillA, base.r * 0.55f, base.g * 0.55f, base.b * 0.55f);
            const float white = triangle ? 0.26f : 0.55f;
            over(strokeA, base.r + (255 - base.r) * white,
                 base.g + (255 - base.g) * white,
                 base.b + (255 - base.b) * white);
            if (!active) {
                const float gray = (r + g + b) / 3.0f;
                r = g = b = gray * 0.8f;
                a *= 0.5f;
            }
            pixels[py * size + px] =
                (static_cast<std::uint32_t>(std::clamp(a, 0.0f, 1.0f) * 255.0f) << 24) |
                (static_cast<std::uint32_t>(std::clamp(r, 0.0f, 255.0f)) << 16) |
                (static_cast<std::uint32_t>(std::clamp(g, 0.0f, 255.0f)) << 8) |
                static_cast<std::uint32_t>(std::clamp(b, 0.0f, 255.0f));
        }
    }
    std::vector<BYTE> maskBits(static_cast<size_t>((size + 15) / 16) * 2 * size, 0);
    HBITMAP mask = CreateBitmap(size, size, 1, 1, maskBits.data());
    ICONINFO iconInfo{TRUE, 0, 0, mask, color};
    HICON icon = CreateIconIndirect(&iconInfo);
    DeleteObject(mask);
    DeleteObject(color);
    return icon;
}

// Rebuilds the tray icon when the palette, shape or active state changes.
void UpdateTrayIcon(const Settings& settings, bool force = false) {
    static std::uint64_t lastKey = 0;
    static HICON current = nullptr;
    const std::uint64_t key =
        (static_cast<std::uint64_t>(settings.primary.r) << 0) |
        (static_cast<std::uint64_t>(settings.primary.g) << 8) |
        (static_cast<std::uint64_t>(settings.primary.b) << 16) |
        (static_cast<std::uint64_t>(settings.secondary.r) << 24) |
        (static_cast<std::uint64_t>(settings.secondary.g) << 32) |
        (static_cast<std::uint64_t>(settings.secondary.b) << 40) |
        (static_cast<std::uint64_t>(settings.tertiary.r ^ settings.tertiary.g * 3 ^
                                    settings.tertiary.b * 7) << 48) |
        (static_cast<std::uint64_t>(g_enabled ? 1 : 2) << 60) |
        (static_cast<std::uint64_t>(settings.trayIcon) << 62);
    if (!force && key == lastKey && current) return;
    HICON icon = CreateNeonTrayIcon(settings, g_enabled);
    if (!icon) return;
    lastKey = key;
    g_tray.hIcon = icon;
    if (g_tray.hWnd) {
        g_tray.uFlags |= NIF_ICON;
        Shell_NotifyIconW(NIM_MODIFY, &g_tray);
    }
    if (current) DestroyIcon(current);
    current = icon;
}
// ===== 2.16 FEATURES END =====

void KeepOverlayAboveShell();

void DrawTrail() {
    Settings settings = SnapshotSettings();
    ApplyDynamicEffects(settings);
    const bool drawCursorPointer = settings.useAnimatedCursors &&
        !g_nativeModeActive &&
        g_cursorVisible && IsSupportedSystemCursorRole(g_cursorRole);
    if (g_trail.empty() && g_clickAnimations.empty() &&
        !drawCursorPointer && !HasExtraVisuals()) {
        HideDrawWindows();
        return;
    }

    const int virtualLeft = GetSystemMetrics(SM_XVIRTUALSCREEN);
    const int virtualTop = GetSystemMetrics(SM_YVIRTUALSCREEN);
    const int virtualRight = virtualLeft + GetSystemMetrics(SM_CXVIRTUALSCREEN);
    const int virtualBottom = virtualTop + GetSystemMetrics(SM_CYVIRTUALSCREEN);
    const float clickScale = settings.clickSize / 100.0f;
    const int padding = std::max(HasExtraVisuals() ? 300 : 0, g_clickAnimations.empty()
        ? 180
        : std::max(180, static_cast<int>(
              std::ceil(160.0f * clickScale + 40.0f))));
    const TrailPoint* firstTrailPoint =
        g_trail.empty() ? nullptr : &g_trail.front();
    float minX = firstTrailPoint
        ? firstTrailPoint->x
        : (!g_clickAnimations.empty() ? g_clickAnimations.front().x
                                      : static_cast<float>(g_lastPoint.x));
    float maxX = minX;
    float minY = firstTrailPoint
        ? firstTrailPoint->y
        : (!g_clickAnimations.empty() ? g_clickAnimations.front().y
                                      : static_cast<float>(g_lastPoint.y));
    float maxY = minY;
    for (const TrailPoint& point : g_trail) {
        minX = std::min(minX, point.x); maxX = std::max(maxX, point.x);
        minY = std::min(minY, point.y); maxY = std::max(maxY, point.y);
    }
    for (const ClickAnimation& animation : g_clickAnimations) {
        minX = std::min(minX, animation.x); maxX = std::max(maxX, animation.x);
        minY = std::min(minY, animation.y); maxY = std::max(maxY, animation.y);
    }
    if (drawCursorPointer || HasExtraVisuals()) {
        minX = std::min(minX, static_cast<float>(g_lastPoint.x));
        maxX = std::max(maxX, static_cast<float>(g_lastPoint.x));
        minY = std::min(minY, static_cast<float>(g_lastPoint.y));
        maxY = std::max(maxY, static_cast<float>(g_lastPoint.y));
    }

    const int left = std::max(virtualLeft, static_cast<int>(std::floor(minX)) - padding);
    const int top = std::max(virtualTop, static_cast<int>(std::floor(minY)) - padding);
    const int right = std::min(virtualRight, static_cast<int>(std::ceil(maxX)) + padding);
    const int bottom = std::min(virtualBottom, static_cast<int>(std::ceil(maxY)) + padding);
    const int width = std::max(1, right - left);
    const int height = std::max(1, bottom - top);

    HDC screen = GetDC(nullptr);
    HDC memory = CreateCompatibleDC(screen);
    if (!screen || !memory) {
        if (memory) DeleteDC(memory);
        if (screen) ReleaseDC(nullptr, screen);
        return;
    }
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(memory, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bitmap || !bits) {
        if (bitmap) DeleteObject(bitmap);
        DeleteDC(memory);
        ReleaseDC(nullptr, screen);
        return;
    }
    HGDIOBJ oldBitmap = SelectObject(memory, bitmap);
    auto* pixels = static_cast<std::uint32_t*>(bits);
    std::fill(pixels, pixels + static_cast<std::size_t>(width) * height, 0u);
    const float trailLifetime = settings.durationMs / 1000.0f;
    const float sizeScale = settings.size / 100.0f;
    const float blur = settings.blur / 100.0f;
    const float swirl = settings.swirl / 100.0f;
    std::array<float, 256> falloffLut{};
    const float falloffExponent = 3.2f - 2.4f * blur;
    for (size_t i = 0; i < falloffLut.size(); ++i) {
        falloffLut[i] = std::pow(static_cast<float>(i) / 255.0f, falloffExponent);
    }

    for (const TrailPoint& point : g_trail) {
        const float pointLifetime = point.burst ? std::min(trailLifetime * 0.55f, 0.75f) : trailLifetime;
        const float life = std::clamp(1.0f - point.age / pointLifetime, 0.0f, 1.0f);
        const float speed = std::clamp(
            std::sqrt(point.vx * point.vx + point.vy * point.vy) / 24.0f, 0.0f, 1.0f);
        const float direction = std::atan2(point.vy, point.vx);
        const float radius = (9.0f + speed * 10.0f + (1.0f - life) * 13.0f) * sizeScale;
        const float phase = point.phase + g_phase * 0.7f;
        const float alpha = (55.0f + speed * 100.0f) * life * life * settings.intensity / 100.0f;
        const Color palette[] = {
            settings.primary, settings.secondary, settings.tertiary
        };
        const int paletteIndex = std::clamp(
            static_cast<int>(std::fabs(std::sin(phase)) * 3.0f), 0, 2);
        const Color color = MixThree(settings.primary, settings.secondary, settings.tertiary,
                                     0.5f + 0.5f * std::sin(phase));
        const float styleRadius = radius * 1.55f;
        const float px = point.x - left;
        const float py = point.y - top;
        const float nx = -std::sin(direction);
        const float ny = std::cos(direction);

        if (point.burst || settings.trailStyle == kTrailNeon) {
            StampGlow(pixels, width, height, px, py, radius * 1.8f, radius * 1.15f,
                      direction + 0.4f * swirl * std::sin(phase), color, alpha * 0.48f, falloffLut);
            StampGlow(pixels, width, height, px + nx * radius * 0.42f * swirl,
                      py + ny * radius * 0.42f * swirl, radius * (0.8f + 0.2f * swirl),
                      radius * 0.56f, direction + 0.7f * swirl, settings.secondary,
                      alpha * 0.75f, falloffLut);
            StampGlow(pixels, width, height,
                      px - nx * radius * 0.58f * swirl + std::cos(phase) * radius * 0.28f * swirl,
                      py - ny * radius * 0.58f * swirl + std::sin(phase) * radius * 0.28f * swirl,
                      radius * (0.72f + 0.18f * swirl), radius * 0.52f,
                      direction - 0.8f * swirl, settings.tertiary, alpha * 0.58f, falloffLut);
            continue;
        }

        switch (settings.trailStyle) {
        case kTrailSnow: {
            const float flakeRadius = styleRadius * 0.5f;
            const float rotation = phase * 0.16f;
            StampGlow(pixels, width, height, px, py,
                      flakeRadius * 0.35f, flakeRadius * 0.35f,
                      0.0f, palette[paletteIndex], alpha * 0.85f, falloffLut);
            for (int arm = 0; arm < 6; ++arm) {
                const float angle = rotation + 6.2831853f * arm / 6.0f;
                const float armX = std::cos(angle);
                const float armY = std::sin(angle);
                const Color armColor = palette[(arm + 1) % 3];
                StampGlow(pixels, width, height,
                          px + armX * flakeRadius * 0.48f,
                          py + armY * flakeRadius * 0.48f,
                          flakeRadius * 0.5f, flakeRadius * 0.2f,
                          angle, armColor, alpha * 0.82f, falloffLut);
                if (arm % 2 == 0) {
                    for (int sideIndex = 0; sideIndex < 2; ++sideIndex) {
                        const int side = sideIndex == 0 ? -1 : 1;
                        const float branchAngle = angle + side * 0.8f;
                        const Color branchColor =
                            palette[(arm + sideIndex + 2) % 3];
                        StampGlow(pixels, width, height,
                                  px + armX * flakeRadius * 0.48f +
                                      std::cos(branchAngle) * flakeRadius * 0.22f,
                                  py + armY * flakeRadius * 0.48f +
                                      std::sin(branchAngle) * flakeRadius * 0.22f,
                                  flakeRadius * 0.28f, flakeRadius * 0.14f,
                                  branchAngle, branchColor, alpha * 0.68f, falloffLut);
                    }
                }
            }
            break;
        }

        case kTrailFireworks: {
            const float tailLength = (5.0f + speed * 8.0f) * sizeScale * 1.35f;
            for (int emberIndex = 0; emberIndex < 4; ++emberIndex) {
                const float distance = tailLength * emberIndex * 0.48f;
                const float emberSize = styleRadius * (0.52f - emberIndex * 0.08f);
                StampGlow(pixels, width, height,
                          px - std::cos(direction) * distance,
                          py - std::sin(direction) * distance,
                          emberSize * 1.5f, emberSize * 0.48f,
                          direction, palette[(emberIndex + paletteIndex) % 3],
                          alpha * (0.92f - emberIndex * 0.16f), falloffLut);
            }
            const float sparkAngle = phase * 2.0f;
            const float sparkOffset = styleRadius * 0.7f;
            StampGlow(pixels, width, height,
                      px + std::cos(sparkAngle) * sparkOffset,
                      py + std::sin(sparkAngle) * sparkOffset,
                      styleRadius * 0.34f, styleRadius * 0.34f,
                      0.0f, palette[(paletteIndex + 2) % 3],
                      alpha * 0.85f, falloffLut);
            break;
        }

        case kTrailButterflies: {
            const float flap = 0.22f +
                0.78f * std::fabs(std::sin(point.age * 20.0f + phase));
            const float wingSpan = styleRadius * (0.72f + speed * 0.28f);
            const float wingAngle = direction +
                0.25f * std::sin(point.age * 8.0f + phase);
            const float wingX = -std::sin(wingAngle) * wingSpan * 0.36f;
            const float wingY = std::cos(wingAngle) * wingSpan * 0.36f;
            StampGlow(pixels, width, height, px + wingX, py + wingY,
                      wingSpan * flap, wingSpan * 0.52f,
                      wingAngle - 0.3f, palette[paletteIndex],
                      alpha * 0.86f, falloffLut);
            StampGlow(pixels, width, height, px - wingX, py - wingY,
                      wingSpan * flap, wingSpan * 0.52f,
                      wingAngle + 0.3f, palette[(paletteIndex + 1) % 3],
                      alpha * 0.86f, falloffLut);
            StampGlow(pixels, width, height, px, py,
                      styleRadius * 0.2f, styleRadius * 0.72f,
                      wingAngle, palette[(paletteIndex + 2) % 3],
                      alpha, falloffLut);
            break;
        }

        case kTrailStars: {
            const float twinkle = 0.25f +
                0.75f * std::fabs(std::sin(point.age * 13.0f + phase));
            const float starRadius = styleRadius * (0.58f + 0.42f * twinkle);
            StampGlow(pixels, width, height, px, py,
                      starRadius * 0.46f, starRadius * 0.46f,
                      0.0f, palette[(paletteIndex + 2) % 3],
                      alpha * twinkle, falloffLut);
            for (int ray = 0; ray < 4; ++ray) {
                const float angle = phase * 0.2f + 1.5707963f * ray;
                StampGlow(pixels, width, height,
                          px + std::cos(angle) * starRadius * 0.43f,
                          py + std::sin(angle) * starRadius * 0.43f,
                          starRadius * (ray % 2 ? 0.7f : 0.82f),
                          starRadius * 0.2f, angle, palette[ray % 3],
                          alpha * twinkle * 0.76f, falloffLut);
            }
            break;
        }

        case kTrailBubbles: {
            const float bubbleRadius = styleRadius * (0.48f + 0.12f * speed);
            for (int segment = 0; segment < 14; ++segment) {
                const float angle = 6.2831853f * segment / 14.0f + phase * 0.12f;
                StampGlow(pixels, width, height,
                          px + std::cos(angle) * bubbleRadius,
                          py + std::sin(angle) * bubbleRadius,
                          styleRadius * 0.2f, styleRadius * 0.2f,
                          0.0f, palette[(segment + paletteIndex) % 3],
                          alpha * 0.82f, falloffLut);
            }
            StampGlow(pixels, width, height,
                      px - bubbleRadius * 0.32f, py - bubbleRadius * 0.32f,
                      styleRadius * 0.22f, styleRadius * 0.14f,
                      -0.6f, palette[paletteIndex], alpha, falloffLut);
            break;
        }

        case kTrailLeaves: {
            const float leafAngle = direction +
                0.3f * std::sin(point.age * 5.0f + phase);
            const Color leaf = Mix(
                palette[paletteIndex], palette[(paletteIndex + 1) % 3], 0.45f);
            StampGlow(pixels, width, height, px, py,
                      styleRadius * 1.35f, styleRadius * 0.58f,
                      leafAngle, leaf, alpha * 0.9f, falloffLut);
            StampGlow(pixels, width, height, px, py,
                      styleRadius * 0.95f, styleRadius * 0.16f,
                      leafAngle, palette[(paletteIndex + 2) % 3],
                      alpha * 0.85f, falloffLut);
            break;
        }

        case kTrailHearts: {
            const float heartAngle = direction - 1.5707963f;
            const float sideX = std::cos(heartAngle) * styleRadius * 0.3f;
            const float sideY = std::sin(heartAngle) * styleRadius * 0.3f;
            const float backX = -std::sin(heartAngle) * styleRadius * 0.12f;
            const float backY = std::cos(heartAngle) * styleRadius * 0.12f;
            const Color heart = Mix(
                palette[paletteIndex], palette[(paletteIndex + 1) % 3], 0.45f);
            StampGlow(pixels, width, height,
                      px + backX + sideX, py + backY + sideY,
                      styleRadius * 0.52f, styleRadius * 0.5f,
                      0.0f, heart, alpha * 0.88f, falloffLut);
            StampGlow(pixels, width, height,
                      px + backX - sideX, py + backY - sideY,
                      styleRadius * 0.52f, styleRadius * 0.5f,
                      0.0f, heart, alpha * 0.88f, falloffLut);
            StampGlow(pixels, width, height,
                      px - backX * 1.2f, py - backY * 1.2f,
                      styleRadius * 0.66f, styleRadius * 0.4f,
                      heartAngle + 1.5707963f,
                      palette[(paletteIndex + 2) % 3],
                      alpha * 0.85f, falloffLut);
            break;
        }

        default:
            break;
        }
    }
    DrawClickAnimations(
        pixels, width, height, left, top, settings, falloffLut);
    if (drawCursorPointer &&
        settings.cursorDesign == kCursorDesignGalaxy) {
        DrawCursorStateGalaxy(pixels, width, height, left, top, g_lastPoint,
                              g_cursorRole, settings, g_leftWasDown,
                              settings.cursorAddon == kCursorAddonGalaxy,
                              false);
    } else if (drawCursorPointer) {
        DrawCursorState(pixels, width, height, left, top, g_lastPoint,
                        g_cursorRole, settings, falloffLut);
        if (settings.cursorAddon == kCursorAddonGalaxy) {
            DrawCursorStateGalaxy(pixels, width, height, left, top, g_lastPoint,
                                  g_cursorRole, settings, g_leftWasDown,
                                  true, true);
        }
    }

    if (drawCursorPointer &&
        settings.cursorAddon == kCursorAddonOrbital) {
        DrawCursorOrbital(pixels, width, height, left, top, g_lastPoint,
                          settings, falloffLut);
    } else if (drawCursorPointer &&
               settings.cursorAddon == kCursorAddonPulse) {
        DrawCursorPulse(pixels, width, height, left, top, g_lastPoint,
                        settings, falloffLut);
    }

    DrawExtras(pixels, width, height, left, top, g_lastPoint, settings,
               falloffLut);

    POINT source{0, 0};
    POINT destination{left, top};
    SIZE size{width, height};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    HWND drawWindow = g_drawWindow ? g_drawWindow : g_overlay;
    if (!UpdateLayeredWindow(drawWindow, screen, &destination, &size, memory,
                             &source, 0, &blend, ULW_ALPHA) &&
        drawWindow == g_bandWindow) {
        MarkBandFailed();
    }
    if (drawWindow == g_overlay) KeepOverlayAboveShell();
    SelectObject(memory, oldBitmap);
    DeleteObject(bitmap);
    DeleteDC(memory);
    ReleaseDC(nullptr, screen);
}

struct UiStrings {
    PCWSTR appName;
    PCWSTR activeTip;
    PCWSTR pausedTip;
    PCWSTR pause;
    PCWSTR resume;
    PCWSTR exit;
    PCWSTR music;
    PCWSTR season;
};

const UiStrings& GetUiStrings() {
    static constexpr UiStrings english{
        L"Aura Cursor - Trails & Click FX",
        L"Aura Cursor - Trails & Click FX - Active",
        L"Aura Cursor - Trails & Click FX - Paused",
        L"Pause effects", L"Resume effects", L"Exit",
        L"Pulse with the music", L"Seasonal theme (auto)"
    };
    static constexpr UiStrings portuguese{
        L"Aura Cursor - Rastos e Efeitos de Clique",
        L"Aura Cursor - Rastos e Efeitos de Clique - Ativo",
        L"Aura Cursor - Rastos e Efeitos de Clique - Pausado",
        L"Pausar efeitos", L"Retomar efeitos", L"Sair",
        L"Vibrar com a música", L"Tema sazonal (automático)"
    };
    static constexpr UiStrings brazilianPortuguese{
        L"Aura Cursor - Rastros e Efeitos de Clique",
        L"Aura Cursor - Rastros e Efeitos de Clique - Ativo",
        L"Aura Cursor - Rastros e Efeitos de Clique - Pausado",
        L"Pausar efeitos", L"Retomar efeitos", L"Sair",
        L"Vibrar com a música", L"Tema sazonal (automático)"
    };
    static constexpr UiStrings french{
        L"Aura Cursor - Traînées et effets de clic",
        L"Aura Cursor - Traînées et effets de clic - Actif",
        L"Aura Cursor - Traînées et effets de clic - En pause",
        L"Mettre en pause", L"Reprendre les effets", L"Quitter",
        L"Vibrer avec la musique", L"Thème saisonnier (auto)"
    };
    static constexpr UiStrings german{
        L"Aura Cursor - Cursor-Spuren und Klickeffekte",
        L"Aura Cursor - Cursor-Spuren und Klickeffekte - Aktiv",
        L"Aura Cursor - Cursor-Spuren und Klickeffekte - Pausiert",
        L"Effekte pausieren", L"Effekte fortsetzen", L"Beenden",
        L"Mit der Musik pulsieren", L"Jahreszeiten-Thema (auto)"
    };
    static constexpr UiStrings italian{
        L"Aura Cursor - Scie del cursore ed effetti di clic",
        L"Aura Cursor - Scie del cursore ed effetti di clic - Attivo",
        L"Aura Cursor - Scie del cursore ed effetti di clic - In pausa",
        L"Metti in pausa", L"Riprendi gli effetti", L"Esci",
        L"Pulsare con la musica", L"Tema stagionale (auto)"
    };
    static constexpr UiStrings spanish{
        L"Aura Cursor - Rastros y efectos de clic",
        L"Aura Cursor - Rastros y efectos de clic - Activo",
        L"Aura Cursor - Rastros y efectos de clic - En pausa",
        L"Pausar efectos", L"Reanudar efectos", L"Salir",
        L"Vibrar con la música", L"Tema estacional (auto)"
    };

    LANGID uiLanguage = GetUserDefaultUILanguage();
    switch (PRIMARYLANGID(uiLanguage)) {
    case LANG_PORTUGUESE:
        return SUBLANGID(uiLanguage) == SUBLANG_PORTUGUESE_BRAZILIAN
                   ? brazilianPortuguese
                   : portuguese;
    case LANG_FRENCH: return french;
    case LANG_GERMAN: return german;
    case LANG_ITALIAN: return italian;
    case LANG_SPANISH: return spanish;
    default: return english;
    }
}

// Tray menu texts, the same words as in the mod settings.
struct TrayStrings {
    PCWSTR palette, trailStyle, trailOrigin, clickEffect, pointerSize, pointer;
    PCWSTR helpers, fileType, dragBadge, capsLock, shake, reset;
    PCWSTR presets[8];        // indexed like kColorPresets
    PCWSTR trailStyles[8];    // indexed by TrailStyle
    PCWSTR trailOrigins[3];   // indexed by TrailOrigin
    PCWSTR clickEffects[10];  // indexed by ClickEffectStyle
};

constexpr TrayStrings kTrayStrings[] = {
    {   // en-US
        L"Color Preset",
        L"Trail Style",
        L"Trail Start Point",
        L"Click animation",
        L"Pointer size",
        L"Animated Neon Pointer",
        L"Smart helpers",
        L"File type label",
        L"Drag operation badge",
        L"Caps Lock badge",
        L"Shake to find",
        L"Undo changes made in this menu",
        {L"Custom", L"Darkwave Neon", L"Synthwave Sunset",
         L"Cyberpunk", L"Vaporwave", L"Aurora", L"Neon Fire", L"Ghost Ice"},
        {L"Neon Fluid", L"Snowflakes", L"Ember Sparks", L"Butterfly Flutter",
         L"Twinkling Stars", L"Bubbles", L"Drifting Leaves", L"Floating Hearts"},
        {L"At the tip", L"Middle of the pointer", L"Bottom of the pointer"},
        {L"Off", L"Pulse Burst", L"Orbiting Orbs", L"Particle Burst", L"Radial Burst",
         L"Rocket Fireworks", L"Energy Arcs", L"Double Shockwave", L"Starburst",
         L"Triple Rings"}
    },
    {   // pt-PT
        L"Paleta de cores",
        L"Estilo do rasto",
        L"Início do rasto",
        L"Animação de clique",
        L"Tamanho do ponteiro",
        L"Ponteiro neon animado",
        L"Ajudas inteligentes",
        L"Etiqueta do tipo de ficheiro",
        L"Aviso de copiar/mover ao arrastar",
        L"Aviso de Caps Lock",
        L"Abanar para encontrar",
        L"Anular as alterações deste menu",
        {L"Personalizada", L"Neon Darkwave", L"Synthwave pôr do sol",
         L"Cyberpunk", L"Vaporwave", L"Aurora", L"Fogo neon", L"Gelo fantasma"},
        {L"Neon fluido", L"Flocos de neve", L"Rasto de brasas",
         L"Borboletas esvoaçantes", L"Estrelas cintilantes", L"Bolhas",
         L"Folhas à deriva", L"Corações flutuantes"},
        {L"Na ponta", L"No meio do ponteiro", L"Na parte de baixo do ponteiro"},
        {L"Desativada", L"Pulso expansivo", L"Orbes em órbita",
         L"Explosão de partículas", L"Expansão radial",
         L"Foguetes e fogo de artifício", L"Arcos de energia",
         L"Dupla onda de choque", L"Explosão estelar", L"Três anéis"}
    },
    {   // pt-BR
        L"Paleta de cores",
        L"Estilo do rastro",
        L"Início do rastro",
        L"Animação de clique",
        L"Tamanho do ponteiro",
        L"Ponteiro neon animado",
        L"Ajudas inteligentes",
        L"Etiqueta do tipo de arquivo",
        L"Aviso de copiar/mover ao arrastar",
        L"Aviso de Caps Lock",
        L"Balançar para encontrar",
        L"Desfazer as alterações deste menu",
        {L"Personalizada", L"Neon Darkwave", L"Synthwave pôr do sol",
         L"Cyberpunk", L"Vaporwave", L"Aurora", L"Fogo neon", L"Gelo fantasma"},
        {L"Neon fluido", L"Flocos de neve", L"Rastro de brasas",
         L"Borboletas esvoaçantes", L"Estrelas cintilantes", L"Bolhas",
         L"Folhas à deriva", L"Corações flutuantes"},
        {L"Na ponta", L"No meio do ponteiro", L"Na parte de baixo do ponteiro"},
        {L"Desativado", L"Pulso expansivo", L"Orbes em órbita",
         L"Explosão de partículas", L"Expansão radial",
         L"Foguetes e fogo de artifício", L"Arcos de energia",
         L"Dupla onda de choque", L"Explosão estelar", L"Três anéis"}
    },
    {   // fr-FR
        L"Palette de couleurs",
        L"Style de traînée",
        L"Départ de la traînée",
        L"Animation du clic",
        L"Taille du pointeur",
        L"Pointeur néon animé",
        L"Aides intelligentes",
        L"Étiquette du type de fichier",
        L"Opération de glisser",
        L"Indicateur Verr. Maj",
        L"Secouer pour retrouver",
        L"Annuler les choix faits dans ce menu",
        {L"Personnalisée", L"Néon Darkwave",
         L"Synthwave coucher de soleil", L"Cyberpunk", L"Vaporwave", L"Aurore",
         L"Feu néon", L"Glace fantôme"},
        {L"Néon fluide", L"Flocons de neige", L"Étincelles",
         L"Papillons virevoltants", L"Étoiles scintillantes", L"Bulles",
         L"Feuilles flottantes", L"Cœurs flottants"},
        {L"À la pointe", L"Au milieu du pointeur", L"En bas du pointeur"},
        {L"Désactivée", L"Impulsion", L"Orbes en orbite", L"Explosion de particules",
         L"Éclat radial", L"Feux d'artifice", L"Arcs d'énergie",
         L"Double onde de choc", L"Supernova", L"Trois anneaux"}
    },
    {   // de-DE
        L"Farbvorlage",
        L"Spurstil",
        L"Beginn der Spur",
        L"Klickanimation",
        L"Zeigergröße",
        L"Animierter Neonzeiger",
        L"Intelligente Helfer",
        L"Dateityp-Beschriftung",
        L"Ziehen-Aktion",
        L"Feststelltaste-Anzeige",
        L"Schütteln zum Finden",
        L"Änderungen aus diesem Menü verwerfen",
        {L"Benutzerdefiniert", L"Darkwave-Neon",
         L"Synthwave-Sonnenuntergang", L"Cyberpunk", L"Vaporwave", L"Aurora",
         L"Neon-Feuer", L"Geister-Eis"},
        {L"Fließendes Neon", L"Schneeflocken", L"Glutfunken",
         L"Flatternde Schmetterlinge", L"Funkelnde Sterne", L"Blasen",
         L"Treibende Blätter", L"Schwebende Herzen"},
        {L"An der Spitze", L"In der Mitte des Zeigers", L"Unten am Zeiger"},
        {L"Aus", L"Impulswelle", L"Kreisende Energiekugeln", L"Partikelausbruch",
         L"Radialer Ausbruch", L"Raketenfeuerwerk", L"Energiebögen",
         L"Doppelte Schockwelle", L"Sternenexplosion", L"Dreifachringe"}
    },
    {   // it-IT
        L"Tavolozza colori",
        L"Stile della scia",
        L"Inizio della scia",
        L"Animazione del clic",
        L"Dimensione del puntatore",
        L"Puntatore neon animato",
        L"Aiuti intelligenti",
        L"Etichetta del tipo di file",
        L"Operazione di trascinamento",
        L"Indicatore Bloc Maiusc",
        L"Scuoti per trovare",
        L"Annulla le modifiche di questo menu",
        {L"Personalizzata", L"Neon Darkwave", L"Synthwave tramonto",
         L"Cyberpunk", L"Vaporwave", L"Aurora", L"Fuoco neon", L"Ghiaccio spettrale"},
        {L"Neon fluido", L"Fiocchi di neve", L"Scintille", L"Farfalle svolazzanti",
         L"Stelle scintillanti", L"Bolle", L"Foglie fluttuanti", L"Cuori fluttuanti"},
        {L"Sulla punta", L"Al centro del puntatore", L"Nella parte bassa del puntatore"},
        {L"Disattivata", L"Impulso", L"Sfere in orbita", L"Esplosione di particelle",
         L"Esplosione radiale", L"Fuochi d'artificio a razzo", L"Archi di energia",
         L"Doppia onda d'urto", L"Supernova", L"Tre anelli"}
    },
    {   // es-ES
        L"Paleta de colores",
        L"Estilo del rastro",
        L"Inicio del rastro",
        L"Animación del clic",
        L"Tamaño del puntero",
        L"Puntero de neón animado",
        L"Ayudas inteligentes",
        L"Etiqueta del tipo de archivo",
        L"Operación de arrastre",
        L"Aviso de Bloq Mayús",
        L"Agitar para encontrar",
        L"Deshacer los cambios de este menú",
        {L"Personalizada", L"Neón Darkwave", L"Synthwave atardecer",
         L"Cyberpunk", L"Vaporwave", L"Aurora", L"Fuego neón", L"Hielo fantasma"},
        {L"Neón fluido", L"Copos de nieve", L"Chispas", L"Mariposas revoloteando",
         L"Estrellas centelleantes", L"Burbujas", L"Hojas a la deriva",
         L"Corazones flotantes"},
        {L"En la punta", L"En el centro del puntero",
         L"En la parte inferior del puntero"},
        {L"Desactivado", L"Pulso expansivo", L"Orbes en órbita",
         L"Explosión de partículas", L"Estallido radial",
         L"Fuegos artificiales con cohetes", L"Arcos de energía",
         L"Doble onda de choque", L"Supernova", L"Triple anillo"}
    },
};

const TrayStrings& GetTrayStrings() {
    const LANGID language = GetUserDefaultUILanguage();
    switch (PRIMARYLANGID(language)) {
    case LANG_PORTUGUESE:
        return kTrayStrings[SUBLANGID(language) == SUBLANG_PORTUGUESE_BRAZILIAN ? 2 : 1];
    case LANG_FRENCH: return kTrayStrings[3];
    case LANG_GERMAN: return kTrayStrings[4];
    case LANG_ITALIAN: return kTrayStrings[5];
    case LANG_SPANISH: return kTrayStrings[6];
    default: return kTrayStrings[0];
    }
}

PCWSTR GetAppName() {
    return GetUiStrings().appName;
}

PCWSTR GetTrayTip() {
    const UiStrings& strings = GetUiStrings();
    return g_enabled ? strings.activeTip : strings.pausedTip;
}

void UpdateTrayTip() {
    lstrcpynW(g_tray.szTip, GetTrayTip(), ARRAYSIZE(g_tray.szTip));
    Shell_NotifyIconW(NIM_MODIFY, &g_tray);
}

void ToggleEnabled() {
    g_enabled = !g_enabled;
    const Settings settings = SnapshotSettings();
    if (g_enabled) {
        ApplyCustomPointer(settings);
        g_nativeModeActive = false;
    } else {
        RestoreCustomPointer();
    }
    UpdateTrayTip();
    UpdateTrayIcon(SnapshotSettings());
}

constexpr UINT TrayChoiceId(int choice, int value) {
    return kMenuChoice + 256 * choice + value;
}

// Adds a submenu with one entry per text; the entry of the current value is
// marked. A null `values` means that the values are 0, 1, 2...
void AppendChoiceMenu(HMENU menu, PCWSTR title, int choice, int current,
                      const PCWSTR* texts, const int* values, int count,
                      bool enabled) {
    HMENU submenu = CreatePopupMenu();
    if (!submenu) return;
    for (int i = 0; i < count; ++i) {
        const int value = values ? values[i] : i;
        const UINT id = TrayChoiceId(choice, value);
        AppendMenuW(submenu, MF_STRING, id, texts[i]);
        if (value == current) {
            CheckMenuRadioItem(submenu, id, id, id, MF_BYCOMMAND);
        }
    }
    // The parent menu owns the submenu and destroys it.
    if (!AppendMenuW(menu, MF_POPUP | (enabled ? 0 : MF_GRAYED),
                     reinterpret_cast<UINT_PTR>(submenu), title)) {
        DestroyMenu(submenu);
    }
}

void AppendToggle(HMENU menu, PCWSTR text, int choice, bool on) {
    AppendMenuW(menu, MF_STRING | (on ? MF_CHECKED : 0),
                TrayChoiceId(choice, on ? 0 : 1), text);
}

HMENU BuildTrayMenu() {
    HMENU menu = CreatePopupMenu();
    if (!menu) return nullptr;
    const UiStrings& strings = GetUiStrings();
    const TrayStrings& texts = GetTrayStrings();
    // Without the seasonal theme applied: the menu shows the user's choices.
    AcquireSRWLockShared(&g_settingsLock);
    const Settings current = g_settings;
    ReleaseSRWLockShared(&g_settingsLock);
    const bool season = current.seasonTheme != kSeasonOff;

    AppendMenuW(menu, MF_STRING | (g_enabled ? MF_CHECKED : 0), kMenuToggle,
                g_enabled ? strings.pause : strings.resume);
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);

    // A seasonal theme brings its own colors, trail and click animation.
    AppendChoiceMenu(menu, texts.palette, kChoicePreset, current.colorPreset,
                     texts.presets, nullptr, ARRAYSIZE(texts.presets),
                     !(season && current.seasonColors));
    AppendChoiceMenu(menu, texts.trailStyle, kChoiceTrailStyle, current.trailStyle,
                     texts.trailStyles, nullptr, ARRAYSIZE(texts.trailStyles),
                     !(season && current.seasonTrail));
    AppendChoiceMenu(menu, texts.trailOrigin, kChoiceTrailOrigin,
                     current.trailOrigin, texts.trailOrigins, nullptr,
                     ARRAYSIZE(texts.trailOrigins), true);
    AppendChoiceMenu(menu, texts.clickEffect, kChoiceClickEffect,
                     current.clickEffect, texts.clickEffects, nullptr,
                     ARRAYSIZE(texts.clickEffects),
                     !(season && current.seasonClick));
    static constexpr int sizes[] = {75, 100, 125, 150, 200};
    static constexpr PCWSTR sizeTexts[] = {L"75%", L"100%", L"125%", L"150%", L"200%"};
    AppendChoiceMenu(menu, texts.pointerSize, kChoicePointerSize,
                     current.cursorSize, sizeTexts, sizes, ARRAYSIZE(sizes),
                     current.useAnimatedCursors);
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);

    AppendToggle(menu, texts.pointer, kChoicePointer, current.useAnimatedCursors);
    AppendToggle(menu, strings.music, kChoiceMusic, current.musicReactive);
    // Turning the theme on again returns to the one from the mod settings.
    const int configuredSeason = current.configured[kChoiceSeason];
    AppendMenuW(menu, MF_STRING | (season ? MF_CHECKED : 0),
                TrayChoiceId(kChoiceSeason,
                             season ? kSeasonOff
                             : configuredSeason != kSeasonOff ? configuredSeason
                                                              : kSeasonAuto),
                strings.season);
    if (HMENU helpers = CreatePopupMenu()) {
        AppendToggle(helpers, texts.fileType, kChoiceFileType, current.fileTypeLabel);
        AppendToggle(helpers, texts.dragBadge, kChoiceDragBadge, current.dragBadge);
        AppendToggle(helpers, texts.capsLock, kChoiceCapsLock, current.capsLockBadge);
        AppendToggle(helpers, texts.shake, kChoiceShake, current.shakeToFind);
        if (!AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(helpers),
                         texts.helpers)) {
            DestroyMenu(helpers);
        }
    }
    {
        const InfoStrings& info = GetInfoStrings();
        const std::wstring focusLabel = std::wstring(info.focus) + L" (" +
            std::to_wstring(current.focusMinutes) + L" min)";
        AppendMenuW(menu, MF_STRING | (g_focusEnd ? MF_CHECKED : 0), kMenuFocus,
                    focusLabel.c_str());
    }
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);

    bool changed = false;
    for (int choice = 0; choice < kChoiceCount; ++choice) {
        changed |= GetTrayChoice(current, choice) != current.configured[choice];
    }
    AppendMenuW(menu, MF_STRING | (changed ? 0 : MF_GRAYED), kMenuReset, texts.reset);
    AppendMenuW(menu, MF_STRING, kMenuExit, strings.exit);
    return menu;
}

// Applies one tray choice, or with choice = -1 goes back to the mod settings.
void PickTrayChoice(int choice, int value) {
    if (choice >= 0 && !IsTrayChoiceValid(choice, value)) return;
    AcquireSRWLockExclusive(&g_settingsLock);
    const bool hadPointer = g_settings.useAnimatedCursors;
    for (int i = 0; i < kChoiceCount; ++i) {
        if (choice >= 0 && i != choice) continue;
        const int configured = g_settings.configured[i];
        const int next = choice >= 0 ? value : configured;
        SetTrayChoice(g_settings, i, next);
        StoreTrayChoice(i, next, configured);
    }
    const bool hasPointer = g_settings.useAnimatedCursors;
    ReleaseSRWLockExclusive(&g_settingsLock);
    const Settings settings = SnapshotSettings();
    if (hadPointer != hasPointer) ApplyCustomPointer(settings);
    UpdateTrayIcon(settings);
}

// The taskbar is dark when Windows is in dark mode (Settings > Colors).
bool IsTaskbarDark() {
    DWORD light = 1;
    DWORD size = sizeof(light);
    RegGetValueW(HKEY_CURRENT_USER,
                 L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                 L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &light, &size);
    return light == 0;
}

// Gives the menus of this process (the mod's own tool process) the light or
// dark look of the taskbar. Windows has no documented way to do this; the
// uxtheme functions are only exported by number, with this meaning since
// Windows 10 1903. On older versions the menu keeps its standard look.
void ApplyMenuTheme(bool dark) {
    using RtlGetVersion_t = LONG(WINAPI*)(OSVERSIONINFOW*);
    using SetPreferredAppMode_t = int(WINAPI*)(int);
    using FlushMenuThemes_t = void(WINAPI*)();
    static SetPreferredAppMode_t setPreferredAppMode = nullptr;
    static FlushMenuThemes_t flushMenuThemes = nullptr;
    static bool initialized = false;
    if (!initialized) {
        initialized = true;
        const auto rtlGetVersion = reinterpret_cast<RtlGetVersion_t>(
            reinterpret_cast<void*>(GetProcAddress(
                GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion")));
        OSVERSIONINFOW version{};
        version.dwOSVersionInfoSize = sizeof(version);
        if (rtlGetVersion && rtlGetVersion(&version) == 0 &&
            version.dwBuildNumber >= 18362) {
            if (HMODULE uxtheme = LoadLibraryExW(L"uxtheme.dll", nullptr,
                                                 LOAD_LIBRARY_SEARCH_SYSTEM32)) {
                setPreferredAppMode = reinterpret_cast<SetPreferredAppMode_t>(
                    reinterpret_cast<void*>(
                        GetProcAddress(uxtheme, MAKEINTRESOURCEA(135))));
                flushMenuThemes = reinterpret_cast<FlushMenuThemes_t>(
                    reinterpret_cast<void*>(
                        GetProcAddress(uxtheme, MAKEINTRESOURCEA(136))));
            }
        }
    }
    if (!setPreferredAppMode || !flushMenuThemes) return;
    constexpr int kForceDark = 2;
    constexpr int kForceLight = 3;
    setPreferredAppMode(dark ? kForceDark : kForceLight);
    flushMenuThemes();
}

void ShowTrayMenu(HWND hwnd) {
    HMENU menu = BuildTrayMenu();
    if (!menu) return;
    ApplyMenuTheme(IsTaskbarDark());
    POINT point{};
    GetCursorPos(&point);
    SetForegroundWindow(hwnd);
    TrackPopupMenu(menu, TPM_RIGHTBUTTON | TPM_BOTTOMALIGN | TPM_LEFTALIGN,
                   point.x, point.y, 0, hwnd, nullptr);
    DestroyMenu(menu);
    PostMessageW(hwnd, WM_NULL, 0, 0);
}

void KeepOverlayAboveShell() {
    if (!g_overlay) return;

    if (!SetWindowPos(g_overlay, HWND_TOPMOST, 0, 0, 0, 0,
                      SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                          SWP_NOOWNERZORDER)) {
        if (!g_topmostPlacementFailed) {
            Wh_Log(L"Failed to keep the cursor overlay on top (error %lu)",
                   GetLastError());
        }
        g_topmostPlacementFailed = true;
    } else {
        g_topmostPlacementFailed = false;
    }
}

// Exclusive-fullscreen (Direct3D) games and presentation mode only. Ordinary
// fullscreen windows such as F11 in a browser keep the animated pointer.
bool IsFullscreenAppRunning() {
    static DWORD lastCheck = 0;
    static bool cached = false;
    const DWORD now = GetTickCount();
    if (lastCheck && now - lastCheck < 500) return cached;
    lastCheck = now;
    QUERY_USER_NOTIFICATION_STATE state{};
    cached = SUCCEEDED(SHQueryUserNotificationState(&state)) &&
             (state == QUNS_RUNNING_D3D_FULL_SCREEN ||
              state == QUNS_PRESENTATION_MODE);
    return cached;
}

// The overlay cannot be drawn on the secure desktop (UAC prompts, Ctrl+Alt+Del)
// and cannot be relied on above windows of elevated apps, so the real cursor
// is shown there.
// consent.exe (the UAC prompt) is started a moment before the secure desktop
// takes over, so the real cursor can be restored while the swap still works.
bool IsConsentProcessRunning() {
    static DWORD lastTick = 0;
    static bool lastResult = false;
    const DWORD now = GetTickCount();
    if (lastTick && now - lastTick < 150) return lastResult;
    lastTick = now;
    bool found = false;
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot != INVALID_HANDLE_VALUE) {
        PROCESSENTRY32W entry{};
        entry.dwSize = sizeof(entry);
        if (Process32FirstW(snapshot, &entry)) {
            do {
                if (lstrcmpiW(entry.szExeFile, L"consent.exe") == 0) {
                    found = true;
                    break;
                }
            } while (Process32NextW(snapshot, &entry));
        }
        CloseHandle(snapshot);
    }
    lastResult = found;
    return found;
}

bool IsSecureDesktopActive() {
    HDESK input = OpenInputDesktop(0, FALSE, DESKTOP_READOBJECTS);
    if (!input) return true;
    CloseDesktop(input);
    return false;
}

bool IsProcessElevated(HANDLE process, bool* known) {
    *known = false;
    HANDLE token = nullptr;
    if (!OpenProcessToken(process, TOKEN_QUERY, &token)) return false;
    TOKEN_ELEVATION elevation{};
    DWORD size = 0;
    const BOOL ok = GetTokenInformation(token, TokenElevation, &elevation,
                                        sizeof(elevation), &size);
    CloseHandle(token);
    if (!ok) return false;
    *known = true;
    return elevation.TokenIsElevated != 0;
}

bool IsElevatedWindowAtPoint(POINT point) {
    static DWORD lastPid = 0;
    static DWORD lastTick = 0;
    static bool lastResult = false;
    static int ownElevated = -1;
    if (ownElevated < 0) {
        bool known = false;
        const bool elevated = IsProcessElevated(GetCurrentProcess(), &known);
        ownElevated = (known && elevated) ? 1 : 0;
    }
    if (ownElevated) return false;
    HWND window = WindowFromPoint(point);
    if (!window) return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(GetAncestor(window, GA_ROOT), &pid);
    if (!pid || pid == GetCurrentProcessId()) return false;
    const DWORD now = GetTickCount();
    if (pid == lastPid && now - lastTick < 1000) return lastResult;
    bool result = false;
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) {
        result = true;   // cannot even be opened: protected or elevated
    } else {
        bool known = false;
        const bool elevated = IsProcessElevated(process, &known);
        // The token of an elevated process cannot be opened from a normal one.
        result = known ? elevated : true;
        CloseHandle(process);
    }
    lastPid = pid;
    lastTick = now;
    lastResult = result;
    return result;
}

// Decides whether the real Windows cursor must be visible right now (hovering
// a taskbar / Alt+Tab preview, or a fullscreen app is running) and switches
// the cursor scheme accordingly.
void UpdateNativeCursorMode(const Settings& settings, POINT point) {
    g_fullscreenPaused =
        g_enabled && settings.pauseInFullscreen && IsFullscreenAppRunning();
    const bool overPreview = g_enabled && settings.useAnimatedCursors &&
        settings.nativeCursorOnPreviews && IsPreviewContextAtPoint(point);
    // UAC / secure desktop: always needed, otherwise the pointer is invisible.
    const bool overSecure = g_enabled && settings.useAnimatedCursors &&
        (IsConsentProcessRunning() || IsSecureDesktopActive());
    const bool overElevated = g_enabled && settings.useAnimatedCursors &&
        settings.nativeCursorOnPreviews && IsElevatedWindowAtPoint(point);
    const bool overUnreachable = overSecure || overElevated;
    const bool wantNative = overPreview || overSecure || overElevated ||
        (g_fullscreenPaused && settings.useAnimatedCursors);

    const DWORD now = GetTickCount();
    if (wantNative) g_nativeWantTick = now;
    // Short linger on the way out so the cursor does not flicker at the edges.
    const bool target = wantNative ||
        (g_nativeModeActive && now - g_nativeWantTick < 250);
    if (target == g_nativeModeActive) return;

    g_nativeModeActive = target;
    Wh_Log(L"Native cursor %d (preview=%d, secure/elevated=%d, fullscreen=%d)",
           target ? 1 : 0, overPreview ? 1 : 0, overUnreachable ? 1 : 0,
           g_fullscreenPaused ? 1 : 0);
    SetTemporaryNativeCursors(target);
}

// True when the standard arrow is one of our invisible cursors (empty AND
// mask set, empty XOR mask, no color bitmap).
bool IsArrowCursorTransparent() {
    HCURSOR arrow = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));
    if (!arrow) return true;  // cannot tell; do not touch anything
    ICONINFO info{};
    if (!GetIconInfo(arrow, &info)) return true;
    bool transparent = false;
    if (!info.hbmColor && info.hbmMask) {
        BITMAP bitmap{};
        if (GetObjectW(info.hbmMask, sizeof(bitmap), &bitmap) &&
            bitmap.bmWidth > 0 && bitmap.bmHeight > 0 &&
            bitmap.bmWidth <= 256 && bitmap.bmHeight <= 512) {
            const LONG bytes = bitmap.bmWidthBytes * bitmap.bmHeight;
            std::vector<BYTE> bits(static_cast<size_t>(bytes));
            if (GetBitmapBits(info.hbmMask, bytes, bits.data()) == bytes) {
                const LONG half = bytes / 2;
                transparent = true;
                for (LONG i = 0; i < half && transparent; ++i) {
                    if (bits[i] != 0xFF) transparent = false;
                }
                for (LONG i = half; i < bytes && transparent; ++i) {
                    if (bits[i] != 0x00) transparent = false;
                }
            }
        }
    }
    if (info.hbmMask) DeleteObject(info.hbmMask);
    if (info.hbmColor) DeleteObject(info.hbmColor);
    return transparent;
}

// Windows can reload the cursor scheme by itself (resume from sleep, unlock,
// display or theme changes, or another program), which brings the real white
// cursors back on top of ours. Detect that and hide them again.
void EnsureNativeCursorsHidden(const Settings& settings) {
    static DWORD lastCheck = 0;
    static DWORD lastFix = 0;
    static int strikes = 0;
    const DWORD now = GetTickCount();
    if (now - lastCheck < 500) return;
    lastCheck = now;
    if (!g_enabled || !settings.useAnimatedCursors || !g_nativeCursorHidden ||
        g_nativeModeActive || g_fullscreenPaused) {
        strikes = 0;
        return;
    }
    if (IsArrowCursorTransparent()) {
        strikes = 0;
        return;
    }
    // Two checks in a row, and never more than once every few seconds.
    if (++strikes < 2 || now - lastFix < 3000) return;
    strikes = 0;
    lastFix = now;

    // Do not fight other software that keeps setting the cursors: after a few
    // re-hides in a short time, stop trying for a while.
    static DWORD windowStart = 0;
    static int windowCount = 0;
    static DWORD pausedUntil = 0;
    if (pausedUntil && static_cast<LONG>(now - pausedUntil) < 0) return;
    if (!windowStart || now - windowStart > 60000) {
        windowStart = now;
        windowCount = 0;
    }
    if (++windowCount > 4) {
        Wh_Log(L"System cursors keep being restored by something else; "
               L"pausing re-hide for 5 minutes");
        pausedUntil = now + 300000;
        windowStart = 0;
        return;
    }

    Wh_Log(L"System cursors were restored by Windows; hiding them again");
    // The installed cursors are the real ones: take fresh copies and hide them
    // directly, without reloading the scheme or broadcasting a change.
    g_nativeCursorHidden = false;
    HideNativeSystemCursors();
}

// Where the trail leaves the pointer, relative to the hotspot, in pixels.
CursorPoint GetTrailOriginOffset(const Settings& settings, CursorRole role) {
    if (settings.trailOrigin == kTrailOriginTip) return {0.0f, 0.0f};
    const bool neon = settings.useAnimatedCursors && !g_nativeModeActive;
    const bool galaxy = neon && settings.cursorDesign == kCursorDesignGalaxy;
    CursorPoint middle{0.0f, 0.0f};
    CursorPoint bottom{0.0f, 0.0f};
    switch (role) {
    case kCursorUnknown:
    case kCursorArrow:
    case kCursorWorking:
        // The triangle leans to the left, so its bottom is the middle of the
        // side opposite the tip. The other arrows end in a tail.
        middle = {8.5f, 14.0f};
        bottom = galaxy ? CursorPoint{13.3f, 22.0f} : CursorPoint{15.0f, 30.0f};
        break;
    case kCursorLink:
        if (neon && !galaxy) {  // the Classic hand is centered on the hotspot
            middle = {1.0f, 3.0f};
            bottom = {2.0f, 16.0f};
        } else {
            middle = {5.0f, 18.0f};
            bottom = {8.0f, 32.0f};
        }
        break;
    case kCursorAlternate:
        middle = {0.0f, 16.0f};
        bottom = {0.0f, 30.0f};
        break;
    // The body of these two lies above the hotspot: use its far end.
    case kCursorPen:
        middle = {10.0f, -10.0f};
        bottom = {19.0f, -19.0f};
        break;
    case kCursorPin:
        middle = {0.0f, -14.0f};
        bottom = {0.0f, -27.0f};
        break;
    // Centered on the hotspot.
    case kCursorText:
    case kCursorHelp:
    case kCursorBusy:
    case kCursorUnavailable:
    case kCursorPrecision:
    case kCursorIcon:
    case kCursorPerson:
        bottom = {0.0f, 15.0f};
        break;
    case kCursorMove:
    case kCursorResizeAll:
    case kCursorResizeVertical:
        bottom = {0.0f, 21.0f};
        break;
    default:
        break;
    }
    // The Windows pointers are smaller than the neon ones.
    const float scale = neon
        ? settings.cursorSize / 100.0f
        : 0.62f * GetSystemMetrics(SM_CYCURSOR) / 32.0f;
    const CursorPoint& offset =
        settings.trailOrigin == kTrailOriginMiddle ? middle : bottom;
    // The Galaxy pointer leans while it moves: stay on the same spot of it.
    const float lean = galaxy ? g_pointerLean : 0.0f;
    const float c = std::cos(lean) * scale;
    const float s = std::sin(lean) * scale;
    return {offset.x * c - offset.y * s, offset.x * s + offset.y * c};
}

void Tick() {
    const Settings settings = SnapshotSettings();
    POINT point{};
    if (!GetCursorPos(&point)) return;
    UpdateNativeCursorMode(settings, point);
    EnsureNativeCursorsHidden(settings);
    if (g_fullscreenPaused) {
        g_trail.clear();
        g_clickAnimations.clear();
    }
    g_cursorRole = GetCurrentCursorRole();
    if (!g_haveLastPoint) {
        g_lastPoint = point;
        g_haveLastPoint = true;
    }

    const float dx = static_cast<float>(point.x - g_lastPoint.x);
    const float dy = static_cast<float>(point.y - g_lastPoint.y);
    const float distance = std::sqrt(dx * dx + dy * dy);
    static CursorPoint trailOffset{0.0f, 0.0f};
    const float startX = g_lastPoint.x + trailOffset.x;
    const float startY = g_lastPoint.y + trailOffset.y;
    const DWORD now = GetTickCount();
    const float elapsed = g_lastTick ? std::min((now - g_lastTick) / 1000.0f, 0.1f) : 0.016f;
    g_phase += elapsed * 3.0f;
    g_lastTick = now;
    {
        // Ease between pointer shapes so the trail stays in one piece.
        const CursorPoint target = GetTrailOriginOffset(settings, g_cursorRole);
        const float step = std::min(1.0f, elapsed * 16.0f);
        trailOffset.x += (target.x - trailOffset.x) * step;
        trailOffset.y += (target.y - trailOffset.y) * step;
    }
    UpdateMusic(settings, elapsed);
    UpdateOverlayExtras(settings, point, elapsed);
    {
        static DWORD lastIconCheck = 0;
        if (now - lastIconCheck > 500) {
            lastIconCheck = now;
            UpdateTrayIcon(settings);
        }
    }

    if (distance > 1.0f) {
        g_lastMotionTick = now;
        g_isStopped = false;
    } else if (!g_isStopped && g_lastMotionTick && now - g_lastMotionTick >= 80) {
        g_isStopped = true;
        for (TrailPoint& sample : g_trail) {
            if (!sample.burst) sample.drifting = true;
        }
    }

    const SHORT leftState = GetAsyncKeyState(VK_LBUTTON);
    const SHORT rightState = GetAsyncKeyState(VK_RBUTTON);
    const SHORT middleState = GetAsyncKeyState(VK_MBUTTON);
    const bool leftDown = (leftState & 0x8000) != 0;
    const bool rightDown = (rightState & 0x8000) != 0;
    const bool middleDown = (middleState & 0x8000) != 0;
    const bool leftClicked =
        ((leftState & 0x0001) != 0) || (leftDown && !g_leftWasDown);
    const bool rightClicked =
        ((rightState & 0x0001) != 0) || (rightDown && !g_rightWasDown);
    const bool middleClicked =
        ((middleState & 0x0001) != 0) || (middleDown && !g_middleWasDown);
    g_leftWasDown = leftDown;
    g_rightWasDown = rightDown;
    g_middleWasDown = middleDown;
    auto addClickAnimation = [&](bool clicked, int configuredEffect) {
        if (!clicked || !g_enabled || g_fullscreenPaused) return false;

        const int effect = configuredEffect == kClickEffectInherit
            ? settings.clickEffect
            : configuredEffect;
        if (effect == kClickEffectOff || effect == kClickEffectInherit) {
            return false;
        }

        constexpr size_t maxClickAnimations = 8;
        if (g_clickAnimations.size() >= maxClickAnimations) {
            g_clickAnimations.erase(g_clickAnimations.begin());
        }
        const float phaseOffset =
            static_cast<float>(g_clickAnimations.size()) * 0.73f;
        g_clickAnimations.push_back({
            static_cast<float>(point.x), static_cast<float>(point.y),
            0.0f, g_phase + phaseOffset, effect});
        return true;
    };
    const bool leftAnimatedClick =
        addClickAnimation(leftClicked, settings.leftClickEffect);
    const bool middleAnimatedClick =
        addClickAnimation(middleClicked, settings.middleClickEffect);
    const bool rightAnimatedClick =
        addClickAnimation(rightClicked, settings.rightClickEffect);
    const bool animatedClick =
        leftAnimatedClick || middleAnimatedClick || rightAnimatedClick;
    if (animatedClick && settings.clickBurst) {
        for (int i = 0; i < 10; ++i) {
            const float angle = 6.2831853f * i / 10.0f;
            g_trail.push_back({static_cast<float>(point.x), static_cast<float>(point.y),
                               std::cos(angle) * 155.0f, std::sin(angle) * 155.0f,
                               g_phase + angle, 0.0f, true, false});
        }
    }

    if (distance > 1.0f && g_enabled && !g_fullscreenPaused) {
        const int steps = std::max(
            1, static_cast<int>(std::ceil(distance / GetTrailSpacing(settings))));
        const float speed = std::min(distance, 60.0f);
        const float vx = dx / std::max(distance, 1.0f) * speed;
        const float vy = dy / std::max(distance, 1.0f) * speed;
        const float pathX = point.x + trailOffset.x - startX;
        const float pathY = point.y + trailOffset.y - startY;
        for (int i = 1; i <= steps; ++i) {
            const float t = static_cast<float>(i) / steps;
            g_trail.push_back({startX + pathX * t, startY + pathY * t,
                               vx, vy, g_phase + t * 0.45f, 0.0f, false, false});
        }
    }
    UpdateShake(settings, dx, dy, now, elapsed);
    g_lastPoint = point;

    const float trailLifetime = settings.durationMs / 1000.0f;
    for (TrailPoint& sample : g_trail) {
        sample.age += elapsed;
        if (sample.burst) {
            sample.x += sample.vx * elapsed;
            sample.y += sample.vy * elapsed;
            const float drag = std::exp(-3.0f * elapsed);
            sample.vx *= drag;
            sample.vy *= drag;
        } else {
            switch (settings.trailStyle) {
            case kTrailSnow:
                sample.x += std::sin(sample.phase + sample.age * 2.2f) *
                            12.0f * elapsed;
                sample.y += 24.0f * elapsed;
                break;
            case kTrailFireworks:
                sample.x += std::sin(sample.phase + sample.age * 9.0f) *
                            5.0f * elapsed;
                sample.y -= 22.0f * elapsed;
                break;
            case kTrailButterflies:
                sample.x += std::sin(sample.phase + sample.age * 9.0f) *
                            13.0f * elapsed;
                sample.y += std::cos(sample.phase + sample.age * 7.0f) *
                            5.0f * elapsed;
                break;
            case kTrailBubbles:
                sample.x += std::sin(sample.phase + sample.age * 2.8f) *
                            9.0f * elapsed;
                sample.y -= 19.0f * elapsed;
                break;
            case kTrailLeaves:
                sample.x += std::sin(sample.phase + sample.age * 4.0f) *
                            7.0f * elapsed;
                sample.y += 10.0f * elapsed;
                break;
            case kTrailHearts:
                sample.y -= 12.0f * elapsed;
                break;
            case kTrailNeon:
            case kTrailStars:
                break;
            }
            if (sample.drifting && settings.stopFlow > 0) {
                const float inertia =
                    settings.stopFlow / 100.0f * 0.75f *
                    std::exp(-sample.age * 1.5f);
                sample.x -= sample.vx * elapsed * inertia;
                sample.y -= sample.vy * elapsed * inertia;
            }
        }
    }
    g_trail.erase(std::remove_if(g_trail.begin(), g_trail.end(),
        [trailLifetime](const TrailPoint& sample) {
            const float lifetime = sample.burst ? std::min(trailLifetime * 0.55f, 0.75f) : trailLifetime;
            return sample.age >= lifetime;
        }), g_trail.end());
    const float clickLifetime = settings.clickDurationMs / 1000.0f;
    for (ClickAnimation& animation : g_clickAnimations) {
        animation.age += elapsed;
    }
    g_clickAnimations.erase(std::remove_if(
        g_clickAnimations.begin(), g_clickAnimations.end(),
        [clickLifetime](const ClickAnimation& animation) {
            return animation.age >= clickLifetime;
        }), g_clickAnimations.end());
    const size_t trailPointLimit = GetTrailPointLimit(settings);
    if (g_trail.size() > trailPointLimit) {
        g_trail.erase(
            g_trail.begin(),
            g_trail.begin() + (g_trail.size() - trailPointLimit));
    }

    const bool drawCursorPointer = settings.useAnimatedCursors &&
        !g_nativeModeActive &&
        g_cursorVisible && IsSupportedSystemCursorRole(g_cursorRole);
    if (g_enabled && !g_fullscreenPaused &&
        (!g_trail.empty() || !g_clickAnimations.empty() ||
         drawCursorPointer || HasExtraVisuals())) {
        HWND target = SelectDrawWindow();
        if (target == g_overlay) {
            if (!IsWindowVisible(g_overlay)) {
                ShowWindow(g_overlay, SW_SHOWNOACTIVATE);
            }
            KeepOverlayAboveShell();
        } else {
            SetWindowShown(target, true);
        }
        DrawTrail();
    } else {
        HideDrawWindows();
    }
}

LRESULT CALLBACK OverlayProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (g_taskbarCreatedMessage && message == g_taskbarCreatedMessage) {
        // Explorer (re)created the taskbar: add the tray icon again.
        Shell_NotifyIconW(NIM_ADD, &g_tray);
        return 0;
    }
    switch (message) {
    case WM_TIMER:
        Tick();
        return 0;
    case WM_DEVICECHANGE:
        if ((wParam == 0x8000 || wParam == 0x8004) && lParam) {
            const auto* header = reinterpret_cast<const DEV_BROADCAST_HDR*>(lParam);
            if (header->dbch_devicetype == DBT_DEVTYP_VOLUME) {
                g_driveEventKind = wParam == 0x8000 ? 1 : 2;
                g_driveEventTick = GetTickCount();
            }
        }
        return TRUE;
    case kRefreshCursorRolesMessage:
        InitializeCursorRoleHandles();
        return 0;
    case kApplyPointerMessage:
        ApplyCustomPointer(SnapshotSettings());
        return 0;
    case kTrayMessage:
        if (LOWORD(lParam) == WM_RBUTTONUP || LOWORD(lParam) == WM_CONTEXTMENU) {
            ShowTrayMenu(hwnd);
        } else if (LOWORD(lParam) == WM_LBUTTONUP) {
            ToggleEnabled();
        }
        return 0;
    case WM_COMMAND:
        if (LOWORD(wParam) >= kMenuChoice) {
            const int picked = LOWORD(wParam) - kMenuChoice;
            PickTrayChoice(picked / 256, picked % 256);
            return 0;
        }
        switch (LOWORD(wParam)) {
        case kMenuToggle:
            ToggleEnabled();
            break;
        case kMenuReset:
            PickTrayChoice(-1, 0);
            break;
        case kMenuFocus:
            ToggleFocusTimer(SnapshotSettings().focusMinutes);
            break;
        case kMenuExit:
            // Exit from the tray: hand the user's cursors back first.
            g_enabled = false;
            RestoreCustomPointer();
            DestroyWindow(hwnd);
            return 0;
        }
        return 0;
    case WM_CLOSE:
        g_enabled = false;
        RestoreCustomPointer();
        DestroyWindow(hwnd);
        return 0;
    case WM_DESTROY:
        RemovePropW(hwnd, L"NonRudeHWND");
        KillTimer(hwnd, kTimerId);
        // The band window lives in Explorer and outlives this window; hide it
        // so the last frame does not stay on screen after Exit.
        SetWindowShown(g_bandWindow, false);
        Shell_NotifyIconW(NIM_DELETE, &g_tray);
        g_overlay = nullptr;
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

DWORD WINAPI OverlayThread(void*) {
    const HRESULT comResult = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    MSG message{};
    PeekMessageW(&message, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    g_workerThreadId = GetCurrentThreadId();
    InitializeCursorRoleHandles();

    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = OverlayProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = kWindowClass;
    RegisterClassExW(&wc);

    constexpr DWORD overlayStyles = WS_EX_TOPMOST | WS_EX_LAYERED |
        WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE;
    g_overlay = CreateWindowExW(
        overlayStyles, kWindowClass, GetAppName(), WS_POPUP,
        0, 0, 1, 1, nullptr, nullptr, wc.hInstance, nullptr);
    if (g_overlay) {
        // Keep the overlay visible while Windows Peek previews a window.
        {
            const BOOL excluded = TRUE;
            DwmSetWindowAttribute(g_overlay, DWMWA_EXCLUDED_FROM_PEEK,
                                  &excluded, sizeof(excluded));
        }
        // A long trail can cover a whole monitor. Tell the shell that this is
        // not a fullscreen app, or it would push the taskbar to the back.
        SetPropW(g_overlay, L"NonRudeHWND", reinterpret_cast<HANDLE>(TRUE));
        g_taskbarCreatedMessage = RegisterWindowMessageW(L"TaskbarCreated");
        UpdateTrayIcon(SnapshotSettings(), true);
        g_tray.cbSize = sizeof(g_tray);
        g_tray.hWnd = g_overlay;
        g_tray.uID = kTrayIconId;
        g_tray.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
        g_tray.uCallbackMessage = kTrayMessage;
        lstrcpynW(g_tray.szTip, GetTrayTip(), ARRAYSIZE(g_tray.szTip));
        Shell_NotifyIconW(NIM_ADD, &g_tray);
        StartUiaThread();
        SetTimer(g_overlay, kTimerId, kTimerIntervalMs, nullptr);
    }

    if (g_readyEvent) SetEvent(g_readyEvent);
    if (!g_overlay) {
        UnregisterClassW(kWindowClass, wc.hInstance);
        if (SUCCEEDED(comResult)) CoUninitialize();
        return 1;
    }

    // If a previous run was killed, the system cursors may still be the
    // invisible ones. Reload the user's real scheme before the copies used
    // for previews and fullscreen apps are taken.
    SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0);
    g_nativeCursorHidden = false;
    ApplyCustomPointer(SnapshotSettings());

    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    // Normally done already by WM_CLOSE or the tray's Exit; this covers a
    // loop that was ended with WM_QUIT.
    RestoreCustomPointer();
    StopUiaThread();
    ReleaseMeter();
    ReleaseCapture();
    ReleaseVolume();
    if (g_tray.hIcon) DestroyIcon(g_tray.hIcon);
    g_tray.hIcon = nullptr;
    UnregisterClassW(kWindowClass, wc.hInstance);
    if (SUCCEEDED(comResult)) CoUninitialize();
    return 0;
}

bool IsShellExplorer() {
    WCHAR path[MAX_PATH]{};
    const DWORD length = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (!length || length >= ARRAYSIZE(path)) return false;

    PCWSTR filename = path;
    for (PCWSTR current = path; *current; ++current) {
        if (*current == L'\\' || *current == L'/') filename = current + 1;
    }
    if (lstrcmpiW(filename, L"explorer.exe") != 0) return false;

    HWND shellWindow = GetShellWindow();
    if (shellWindow) {
        DWORD shellProcessId = 0;
        GetWindowThreadProcessId(shellWindow, &shellProcessId);
        return shellProcessId == GetCurrentProcessId();
    }

    WCHAR commandLine[1024]{};
    lstrcpynW(commandLine, GetCommandLineW(), ARRAYSIZE(commandLine));
    CharLowerBuffW(commandLine, static_cast<DWORD>(lstrlenW(commandLine)));
    return wcsstr(commandLine, L"/factory") == nullptr &&
           wcsstr(commandLine, L"/separate") == nullptr &&
           wcsstr(commandLine, L"-embedding") == nullptr;
}

void ReleaseCursorResources() {
    for (HCURSOR& saved : g_savedSystemCursors) {
        if (saved) {
            DestroyCursor(saved);
            saved = nullptr;
        }
    }
}

// ---- Explorer side: hosts the band window the tool process draws into -----

HWND g_explorerBand = nullptr;
HANDLE g_bandThread = nullptr;
DWORD g_bandThreadId = 0;
HANDLE g_watchedProcess = nullptr;
DWORD g_watchRestoreTick = 0;

struct OverlaySearch {
    DWORD pid;
    bool found;
};

BOOL CALLBACK FindOverlayProc(HWND hwnd, LPARAM param) {
    auto* search = reinterpret_cast<OverlaySearch*>(param);
    DWORD windowPid = 0;
    GetWindowThreadProcessId(hwnd, &windowPid);
    if (windowPid != search->pid) return TRUE;
    WCHAR className[96]{};
    GetClassNameW(hwnd, className, ARRAYSIZE(className));
    if (lstrcmpW(className, kWindowClass) != 0) return TRUE;
    if (!(GetWindowLongW(hwnd, GWL_EXSTYLE) & WS_EX_TRANSPARENT)) return TRUE;
    search->found = true;
    return FALSE;
}

bool IsOverlayOfToolProcess(DWORD pid) {
    // The pid must own a window of our overlay class that is click-through,
    // and be a Windhawk process, before we trust it.
    OverlaySearch search{pid, false};
    EnumWindows(FindOverlayProc, reinterpret_cast<LPARAM>(&search));
    if (!search.found) return false;

    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) return false;
    WCHAR path[MAX_PATH]{};
    DWORD length = ARRAYSIZE(path);
    const bool ok = QueryFullProcessImageNameW(process, 0, path, &length) != 0;
    CloseHandle(process);
    if (!ok) return false;
    PCWSTR filename = path;
    for (PCWSTR current = path; *current; ++current) {
        if (*current == L'\\' || *current == L'/') filename = current + 1;
    }
    return lstrcmpiW(filename, L"windhawk.exe") == 0 ||
           lstrcmpiW(filename, L"windhawk-mod.exe") == 0;
}

bool AnyToolOverlayExists() {
    return FindWindowW(kWindowClass, nullptr) != nullptr;
}

LRESULT CALLBACK BandProc(HWND hwnd, UINT message, WPARAM wParam,
                          LPARAM lParam) {
    switch (message) {
    case kMsgBandWatch: {
        const DWORD pid = static_cast<DWORD>(wParam);
        if (!pid || !IsOverlayOfToolProcess(pid)) return 0;
        HANDLE process = OpenProcess(
            SYNCHRONIZE | PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
        if (!process) return 0;
        if (g_watchedProcess) CloseHandle(g_watchedProcess);
        g_watchedProcess = process;
        g_watchRestoreTick = 0;
        SetTimer(hwnd, kBandWatchTimerId, 500, nullptr);
        return 0;
    }
    case WM_TIMER:
        if (wParam == kBandKeepTopTimerId) {
            // Other topmost windows in the band (on-screen keyboard,
            // Magnifier controls) can be raised above us; take the top back.
            if (IsWindowVisible(hwnd)) {
                SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                             SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                             SWP_NOOWNERZORDER);
            }
            return 0;
        }
        if (wParam != kBandWatchTimerId) break;
        if (g_watchedProcess &&
            WaitForSingleObject(g_watchedProcess, 0) == WAIT_OBJECT_0) {
            DWORD exitCode = 0;
            GetExitCodeProcess(g_watchedProcess, &exitCode);
            CloseHandle(g_watchedProcess);
            g_watchedProcess = nullptr;
            ShowWindow(hwnd, SW_HIDE);
            // Exit code 0 means the tool already restored the cursors. Any
            // other code means it was killed or crashed while the system
            // cursors were invisible, so give the real ones back.
            g_watchRestoreTick = exitCode == 0 ? 0 : GetTickCount() + 1500;
            if (!g_watchRestoreTick) KillTimer(hwnd, kBandWatchTimerId);
        } else if (!g_watchedProcess) {
            if (g_watchRestoreTick &&
                static_cast<LONG>(GetTickCount() - g_watchRestoreTick) >= 0) {
                g_watchRestoreTick = 0;
                KillTimer(hwnd, kBandWatchTimerId);
                if (!AnyToolOverlayExists()) {
                    Wh_Log(L"Tool process ended unexpectedly; restoring cursors");
                    SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr,
                                          SPIF_SENDCHANGE);
                }
            } else if (!g_watchRestoreTick) {
                KillTimer(hwnd, kBandWatchTimerId);
            }
        }
        return 0;
    case WM_DESTROY:
        RemovePropW(hwnd, L"NonRudeHWND");
        KillTimer(hwnd, kBandWatchTimerId);
        KillTimer(hwnd, kBandKeepTopTimerId);
        if (g_watchedProcess) {
            CloseHandle(g_watchedProcess);
            g_watchedProcess = nullptr;
        }
        g_explorerBand = nullptr;
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

DWORD WINAPI BandThread(void*) {
    MSG message{};
    PeekMessageW(&message, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    // The class belongs to this DLL, not to explorer.exe: with explorer.exe as
    // the owner, a second copy of the mod would silently reuse the class of the
    // first one, and crash Explorer once that copy is unloaded.
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&BandProc), &module);
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = BandProc;
    wc.hInstance = module;
    wc.lpszClassName = kBandWindowClass;
    if (!module || !RegisterClassExW(&wc)) {
        Wh_Log(L"Failed to register the band window class (error %lu)",
               GetLastError());
        return 0;
    }

    constexpr DWORD styles = WS_EX_TOPMOST | WS_EX_LAYERED |
        WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE;
    using CreateWindowInBand_t = HWND(WINAPI*)(
        DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int, HWND, HMENU,
        HINSTANCE, LPVOID, DWORD);
    auto createWindowInBand = reinterpret_cast<CreateWindowInBand_t>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "CreateWindowInBand"));
    // Band 2 (UIAccess) is where the on-screen keyboard and the Magnifier
    // controls live; it sits above the other bands that Explorer may use.
    constexpr DWORD bands[] = {2, 16, 15};
    for (DWORD band : bands) {
        if (!createWindowInBand) break;
        g_explorerBand = createWindowInBand(
            styles, kBandWindowClass, L"", WS_POPUP, 0, 0, 1, 1, nullptr,
            nullptr, wc.hInstance, nullptr, band);
        if (g_explorerBand) {
            Wh_Log(L"Created cursor band window in band %lu", band);
            break;
        }
        Wh_Log(L"CreateWindowInBand failed for band %lu (error %lu)", band,
               GetLastError());
    }
    if (!g_explorerBand) {
        // The tool process falls back to its own topmost overlay.
        UnregisterClassW(kBandWindowClass, wc.hInstance);
        return 0;
    }

    {
        const BOOL excluded = TRUE;
        DwmSetWindowAttribute(g_explorerBand, DWMWA_EXCLUDED_FROM_PEEK,
                              &excluded, sizeof(excluded));
    }

    // See the same property on the overlay window.
    SetPropW(g_explorerBand, L"NonRudeHWND", reinterpret_cast<HANDLE>(TRUE));
    SetTimer(g_explorerBand, kBandKeepTopTimerId, 250, nullptr);
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    // The loop can end with the window still alive (unload during startup).
    // The class can only be unregistered once its window is gone.
    if (g_explorerBand) DestroyWindow(g_explorerBand);
    UnregisterClassW(kBandWindowClass, wc.hInstance);
    return 0;
}

void StopBandThread() {
    if (!g_bandThread) return;
    // The thread may still be starting; keep posting until it has quit.
    while (WaitForSingleObject(g_bandThread, 50) == WAIT_TIMEOUT) {
        if (g_explorerBand) PostMessageW(g_explorerBand, WM_CLOSE, 0, 0);
        PostThreadMessageW(g_bandThreadId, WM_QUIT, 0, 0);
    }
    CloseHandle(g_bandThread);
    g_bandThread = nullptr;
}

bool g_isExplorer = false;

bool IsExplorerExecutable() {
    WCHAR path[MAX_PATH]{};
    const DWORD length = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (!length || length >= ARRAYSIZE(path)) return false;
    PCWSTR filename = path;
    for (PCWSTR current = path; *current; ++current) {
        if (*current == L'\\' || *current == L'/') filename = current + 1;
    }
    return lstrcmpiW(filename, L"explorer.exe") == 0;
}

} // namespace

// ---- Tool process (windhawk.exe) -------------------------------------------

BOOL WhTool_ModInit() {
    RefreshSettings();

    g_readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_readyEvent) {
        ReleaseCursorResources();
        return FALSE;
    }
    g_workerThread = CreateThread(nullptr, 0, OverlayThread, nullptr, 0, nullptr);
    if (!g_workerThread) {
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
        ReleaseCursorResources();
        return FALSE;
    }
    if (WaitForSingleObject(g_readyEvent, 5000) != WAIT_OBJECT_0 || !g_overlay) {
        PostThreadMessageW(g_workerThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
        ReleaseCursorResources();
        return FALSE;
    }
    CloseHandle(g_readyEvent);
    g_readyEvent = nullptr;
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    const Settings previous = SnapshotSettings();
    RefreshSettings();
    const Settings current = SnapshotSettings();
    if (previous.useAnimatedCursors != current.useAnimatedCursors && g_overlay) {
        PostMessageW(g_overlay, kApplyPointerMessage, 0, 0);
    }
}

void WhTool_ModUninit() {
    g_enabled = false;
    if (g_overlay) PostMessageW(g_overlay, WM_CLOSE, 0, 0);
    else if (g_workerThreadId) PostThreadMessageW(g_workerThreadId, WM_QUIT, 0, 0);
    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }
    RestoreCustomPointer();
    if (g_readyEvent) {
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
    }
    ReleaseCursorResources();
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
    // Explorer side: only the shell Explorer hosts the band window that the
    // tool process draws into. Other Explorer windows are left alone.
    if (IsExplorerExecutable()) {
        if (!IsShellExplorer()) return FALSE;
        g_isExplorer = true;
        g_bandThread = CreateThread(nullptr, 0, BandThread, nullptr, 0,
                                    &g_bandThreadId);
        if (!g_bandThread) return FALSE;
        return TRUE;
    }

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
    if (g_isExplorer || g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isExplorer) {
        StopBandThread();
        return;
    }
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}
