// ==WindhawkMod==
// @id              aura-cursor-fluid-trail
// @name            Aura Cursor - Trails & Click FX
// @name:pt-PT      Aura Cursor - Rastros e Efeitos de Clique
// @name:pt-BR      Aura Cursor - Rastros e Efeitos de Clique
// @name:fr-FR      Aura Cursor - Traînées et effets de clic
// @name:de-DE      Aura Cursor - Cursor-Spuren und Klickeffekte
// @name:it-IT      Aura Cursor - Scie del cursore ed effetti di clic
// @name:es-ES      Aura Cursor - Rastros y efectos de clic
// @description     Adds customizable cursor trails, click effects, and an original animated neon pointer.
// @description:pt-PT Adiciona rastos de cursor personalizáveis, efeitos de clique e um ponteiro neon animado original.
// @description:pt-BR Adiciona rastros de cursor personalizáveis, efeitos de clique e um ponteiro neon animado original.
// @description:fr-FR Ajoute des traînées personnalisables, des effets de clic et un pointeur néon animé original.
// @description:de-DE Fügt anpassbare Cursor-Spuren, Klickeffekte und einen eigenen animierten Neonzeiger hinzu.
// @description:it-IT Aggiunge scie personalizzabili, effetti di clic e un puntatore neon animato originale.
// @description:es-ES Añade rastros personalizables, efectos de clic y un puntero de neón animado original.
// @version         2.15
// @license         MIT
// @author          amix4all
// @github          https://github.com/amix4all
// @homepage        https://www.instagram.com/bitsyflicks/
// @include          windhawk.exe
// @include          explorer.exe
// @compilerOptions  -lgdi32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModSettings==
/*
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
  $description:fr-FR: Choisit l'animation affichée au niveau du curseur lors d'un clic.
  $description:de-DE: Wählt die Animation aus, die beim Klicken am Cursor angezeigt wird.
  $description:it-IT: Seleziona l'animazione mostrata sul cursore quando si fa clic.
  $description:es-ES: Selecciona la animación que aparece en el cursor al hacer clic.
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
  $description: Choose the left-click animation, or inherit the default setting.
  $description:pt-PT: Escolhe a animação do clique esquerdo ou usa a animação predefinida.
  $description:pt-BR: Escolha a animação do clique esquerdo ou use a animação padrão.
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
- MiddleClickEffect: inherit
  $name: Middle Button Animation
  $name:pt-PT: Animação do botão do meio
  $name:pt-BR: Animação do botão do meio
  $description: Choose the middle-click animation, or inherit the default setting.
  $description:pt-PT: Escolhe a animação do clique do meio ou usa a animação predefinida.
  $description:pt-BR: Escolha a animação do clique do meio ou use a animação padrão.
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
- RightClickEffect: inherit
  $name: Right Button Animation
  $name:pt-PT: Animação do botão direito
  $name:pt-BR: Animação do botão direito
  $description: Choose the right-click animation, or inherit the default setting.
  $description:pt-PT: Escolhe a animação do clique direito ou usa a animação predefinida.
  $description:pt-BR: Escolha a animação do clique direito ou use a animação padrão.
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
  $description:fr-FR: Affiche également l'explosion de traînées colorées d'origine à chaque clic.
  $description:de-DE: Zeichnet bei jedem Klick zusätzlich den ursprünglichen farbigen Spurenausbruch.
  $description:it-IT: Disegna anche l'esplosione originale di scie colorate a ogni clic.
  $description:es-ES: También dibuja el estallido original de trazos de colores en cada clic.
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
  $description: Selects the base appearance of the animated pointer.
  $description:pt-PT: Escolhe o aspeto base do ponteiro animado.
  $description:pt-BR: Escolha o aspeto base do ponteiro animado.
  $options:
  - galaxy: Galaxy Neon
  - classic: Classic Aura
  $options:pt-PT:
  - galaxy: Galaxy Neon
  - classic: Aura clássico
  $options:pt-BR:
  - galaxy: Galaxy Neon
  - classic: Aura clássico
- CursorAddon: none
  $name: Supplementary Animation
  $name:pt-PT: Animação complementar
  $name:pt-BR: Animação complementar
  $description: Adds an optional gradient contour, orbiting particles, or expanding pulse rings to either pointer design.
  $description:pt-PT: Adiciona um contorno com degradé, partículas em órbita ou anéis Pulse expansivos a qualquer design do ponteiro.
  $description:pt-BR: Adiciona um contorno com degradé, partículas em órbita ou anéis Pulse expansivos a qualquer design do ponteiro.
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
  $description: Sets the scale of the animated cursor independently of the trail.
  $description:pt-PT: Define a escala do cursor animado independentemente do rasto.
  $description:pt-BR: Define a escala do cursor animado independentemente do rastro.
  #! $min: 40
  #! $max: 220
  #! $format: slider
- ColorSpeed: 100
  $name: Gradient Rotation Speed
  $name:pt-PT: Velocidade de rotação das cores
  $name:pt-BR: Velocidade de rotação das cores
  $description: How fast the colors rotate around the pointer (0 = frozen, 100 = default, 300 = fast).
  $description:pt-PT: Velocidade a que as cores rodam à volta do ponteiro (0 = parado, 100 = normal, 300 = rápido).
  $description:pt-BR: Velocidade a que as cores rodam à volta do ponteiro (0 = parado, 100 = normal, 300 = rápido).
- NativeCursorOnPreviews: true
  $name: Native Cursor on Taskbar Previews
  $name:pt-PT: Cursor nativo nas pré-visualizações da barra de tarefas
  $name:pt-BR: Cursor nativo nas pré-visualizações da barra de tarefas
  $name:fr-FR: Curseur natif sur les aperçus de la barre des tâches
  $name:de-DE: Standardcursor bei Taskleisten-Vorschauen
  $name:it-IT: Cursore nativo sulle anteprime della barra delle applicazioni
  $name:es-ES: Cursor nativo en las vistas previas de la barra de tareas
  $description: Shows the regular Windows cursor while hovering taskbar and Alt+Tab previews, so the pointer never disappears there. The animated pointer returns as soon as you leave the preview.
  $description:pt-PT: Mostra o cursor normal do Windows ao passar sobre as pré-visualizações da barra de tarefas e do Alt+Tab, para que o ponteiro nunca desapareça. O ponteiro animado volta ao sair da pré-visualização.
  $description:pt-BR: Mostra o cursor normal do Windows ao passar sobre as pré-visualizações da barra de tarefas e do Alt+Tab, para que o ponteiro nunca desapareça. O ponteiro animado volta ao sair da pré-visualização.
  $description:fr-FR: Affiche le curseur Windows normal au survol des aperçus de la barre des tâches et d'Alt+Tab, pour que le pointeur ne disparaisse jamais. Le pointeur animé revient dès que vous quittez l'aperçu.
  $description:de-DE: Zeigt den normalen Windows-Cursor über Vorschauen der Taskleiste und von Alt+Tab, damit der Zeiger dort nie verschwindet. Der animierte Zeiger kehrt zurück, sobald die Vorschau verlassen wird.
  $description:it-IT: Mostra il cursore normale di Windows sopra le anteprime della barra delle applicazioni e di Alt+Tab, così il puntatore non scompare mai. Il puntatore animato torna appena esci dall'anteprima.
  $description:es-ES: Muestra el cursor normal de Windows sobre las vistas previas de la barra de tareas y de Alt+Tab, para que el puntero nunca desaparezca. El puntero animado vuelve al salir de la vista previa.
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
*/
// ==/WindhawkModSettings==

// ==WindhawkModReadme==
/*
# Aura Cursor - Trails & Click FX

![Aura Cursor demo: neon trail, click effects and animated pointer](https://raw.githubusercontent.com/amix4all/aura-cursor-fluid-trail/master/aura-cursor-fluid-trail/demo_cursor.gif)

Adds a translucent, click-through desktop overlay that draws a customizable
cursor trail and procedural click animations. Choose a trail style, match it
to three colors, and adjust its density, size, lifetime, glow, brightness and
motion. The three colors can be selected with the color pickers, and the
animated pointer has an independent size control. Click effects include
pulses, orbiting orbs, particles, radial bursts, rockets, energy arcs,
shockwaves, supernovas and rings. Choose a separate animation for left,
middle and right clicks, or turn each one off.

For supported cursor roles, the mod draws an original outline for the arrow,
busy spinner, text beam, precision crosshair, move/resize arrows, unavailable
mark, icon selection, or link hand. The general size cursor and the four-way
move cursor have distinct animations. Neon color flows along each outline,
with optional orbiting accents. It replaces supported Windows system cursor
IDs while active; the current Windows cursor scheme is reloaded when disabled.
Cursors that an application draws itself stay under that application's control.

The Galaxy design (default) keeps animated, role-specific pointer shapes:
comet sweeps, spinners, breathing crosshairs, nudging resize arrows and more.
The optional "Outline + rotating gradient" supplement adds a hollow neon
contour and flowing gradient made from your three selected colors. The
pointer stays transparent by default; "Pointer Fill" can add a soft tint or
the old dark glass. The Classic design keeps the original Aura treatment. Orbital adds
moving particles around either design, while Pulse draws expanding energy
rings.

Visual reference for the general animated-cursor concept: Galaxy Cursor by
Sebastian Heder. This mod contains original procedural artwork and does not use
that project's cursor files: https://github.com/sebastianheder01/Galaxy-Cursor

Use the tray icon to pause or resume the effects, or open its context menu and
choose Exit to close the mod.

The mod runs as a Windhawk tool mod: its own process (windhawk.exe) draws and
animates the pointer, and a small window inside the shell's Explorer process
sits in a higher window band so the pointer can also appear above the Start
menu. If that band is unavailable it falls back to a normal topmost overlay.
If the tray icon does not appear, restart Explorer or sign out and back in.

How it differs from similar mods: Mouse Trail and Simple Cursor Trail draw
trails behind the system cursor, and Mouse Cursor Themes replaces the cursor
artwork. Aura Cursor combines a continuously animated, role-aware neon pointer
with trails, click effects and ready-made color palettes in one mod, so the
pointer and the effects always share the same colors.

Credits: splitting the work into a tool process plus a small band window in Explorer follows the design of the Simple Cursor Trail mod (MIT license).

New in 2.15: the mod is now a Windhawk tool mod. It runs in its own
windhawk.exe process, so it no longer loads inside other programs; Explorer only
hosts one small window. Exiting from the tray, disabling the mod or killing the
process always restores your real cursors.

New in 2.13: Color Preset setting with ready-made neon palettes
(Darkwave, Synthwave, Cyberpunk, Vaporwave, Aurora, Neon Fire, Ghost Ice);
choose Custom to keep using your own three colors.

New in 2.12: darkwave neon default colors (magenta, ultraviolet, cyan); the
outlined pointer is transparent again (new "Pointer Fill" setting); the normal
Windows cursor is shown over taskbar and Alt+Tab previews so the pointer no
longer vanishes there; trails pause automatically in fullscreen games and
presentations.

## Português (Portugal)

# Aura Cursor - Rastros e Efeitos de Clique

![Demonstração do Aura Cursor: rastro neon, efeitos de clique e ponteiro animado](https://raw.githubusercontent.com/amix4all/aura-cursor-fluid-trail/master/aura-cursor-fluid-trail/demo_cursor.gif)

Cria uma sobreposição translúcida no ambiente de trabalho que não bloqueia o
cursor e desenha rastos personalizáveis e animações procedurais de clique.
Escolhe um estilo de rasto, combina três cores e ajusta a densidade, o tamanho,
a duração, o brilho e o movimento. Os efeitos de clique incluem pulsos, orbes
em órbita, partículas, expansões radiais, foguetes, arcos de energia, ondas de
choque, supernovas e anéis. As três cores podem ser escolhidas com os
seletores de cor, e o tamanho do ponteiro animado pode ser ajustado
independentemente do rasto. Também é possível escolher uma animação diferente
para os cliques esquerdo, do meio e direito, ou desativar cada um.
O design base do ponteiro pode ser Galaxy ou Clássico. Como complemento,
escolhe nenhuma animação, contorno neon com degradé rotativo, Orbital
(partículas em órbita) ou Pulse (anéis de energia expansivos).

Para os estados suportados, o mod desenha contornos originais para a seta, o
indicador de ocupado, o cursor de texto, a mira de precisão, as setas de
movimento/redimensionamento, o símbolo de indisponível e a mão de ligação. As
cores neon percorrem os contornos, incluindo cursores próprios para seleção de
ícones e redimensionamento em várias direções. Os cursores de movimento e de
redimensionamento têm animações distintas, com efeitos orbitais opcionais.
Substitui os cursores de sistema suportados enquanto está ativo; ao desativá-lo,
o esquema atual do Windows é recarregado. Os cursores que uma aplicação
desenha por si mesma continuam sob o controlo dessa aplicação.

Referência visual para o conceito geral de cursores animados: Galaxy Cursor,
de Sebastian Heder. Este mod usa arte procedural original e não inclui ficheiros
de cursor desse projeto: https://github.com/sebastianheder01/Galaxy-Cursor

Usa o ícone da área de notificação para pausar ou retomar os efeitos. Abre o
menu de contexto do ícone e escolhe Sair para fechar o mod.

O mod funciona como "tool mod" do Windhawk: um processo próprio (windhawk.exe)
desenha e anima o ponteiro, e uma pequena janela no Explorer da shell fica
numa banda de janelas superior para o ponteiro aparecer também por cima do menu
Iniciar. Se essa banda não estiver disponível, recorre a uma sobreposição
normal sempre no topo. Se o ícone não aparecer, reinicia o Explorer ou termina
e inicia sessão.

Diferença para mods semelhantes: o Mouse Trail e o Simple Cursor Trail desenham
rastos atrás do cursor do sistema, e o Mouse Cursor Themes troca a imagem do
cursor. O Aura Cursor junta num só mod um ponteiro neon animado, que muda
conforme a função, com rastos, efeitos de clique e paletas de cores prontas,
por isso o ponteiro e os efeitos partilham sempre as mesmas cores.

Créditos: a divisão em processo próprio mais uma pequena janela no Explorer segue o desenho do mod Simple Cursor Trail (licença MIT).

Novo na 2.15: o mod passou a ser um "tool mod" do Windhawk. Corre no seu
próprio processo windhawk.exe e já não é carregado dentro de outros programas;
o Explorer apenas aloja uma pequena janela. Sair pela bandeja, desativar o mod
ou terminar o processo devolve sempre os teus cursores.

Novo na 2.13: opção "Paleta de cores" com paletas neon prontas (Darkwave,
Synthwave, Cyberpunk, Vaporwave, Aurora, Fogo neon, Gelo fantasma); escolhe
Personalizada para continuares a usar as tuas três cores.

Novo na 2.12: cores predefinidas neon darkwave (magenta, ultravioleta, ciano);
o ponteiro com contorno volta a ser transparente (nova opção "Preenchimento do
ponteiro"); o cursor normal do Windows aparece nas pré-visualizações da barra de
tarefas e do Alt+Tab, por isso o ponteiro deixa de desaparecer; os efeitos
pausam automaticamente em jogos e apresentações em ecrã inteiro.

## Português (Brasil)

# Aura Cursor - Rastros e Efeitos de Clique

![Demonstração do Aura Cursor: rastro neon, efeitos de clique e ponteiro animado](https://raw.githubusercontent.com/amix4all/aura-cursor-fluid-trail/master/aura-cursor-fluid-trail/demo_cursor.gif)

Cria uma sobreposição translúcida na área de trabalho que não bloqueia o
cursor e desenha rastros personalizáveis e animações procedurais de clique.
Escolha um estilo de rastro, combine três cores e ajuste a densidade, o tamanho,
a duração, o brilho e o movimento. Os efeitos de clique incluem pulsos, orbes
em órbita, partículas, explosões radiais, foguetes, arcos de energia, ondas de
choque, supernovas e anéis. Escolha uma animação separada para os cliques
esquerdo, do meio e direito, ou desative cada uma.

Para os estados compatíveis, o mod desenha contornos originais para a seta,
indicador ocupado, barra de texto, mira de precisão, setas de movimento
e redimensionamento, símbolo de indisponível, seleção de ícones e mão de link.
O design Galaxy (padrão) mantém formas animadas específicas para cada função.
O complemento opcional "Contorno + gradiente rotativo" adiciona um contorno neon
oco e um gradiente com as três cores selecionadas. O ponteiro fica transparente
por padrão; o "Preenchimento do ponteiro" permite um tom suave ou o vidro escuro.
Orbital adiciona partículas ao redor de ambos os designs, e Pulse desenha anéis
de energia expansivos.

Use o ícone da bandeja para pausar ou retomar os efeitos, ou abra o menu de
contexto e escolha Sair para fechar o mod. O mod funciona como "tool mod" do Windhawk: um processo próprio (windhawk.exe)
desenha e anima o ponteiro, e uma pequena janela no Explorer da área de
trabalho usa uma faixa de janela superior para mostrar o ponteiro acima do menu
Iniciar.

Diferença para mods semelhantes: o Mouse Trail e o Simple Cursor Trail desenham
rastros atrás do cursor do sistema, e o Mouse Cursor Themes troca a imagem do
cursor. O Aura Cursor junta num só mod um ponteiro neon animado, que muda
conforme a função, com rastros, efeitos de clique e paletas de cores prontas,
por isso o ponteiro e os efeitos partilham sempre as mesmas cores.

Créditos: a divisão em processo próprio mais uma pequena janela no Explorer segue o desenho do mod Simple Cursor Trail (licença MIT).

Novo na 2.15: o mod passou a ser um "tool mod" do Windhawk. Corre no seu
próprio processo windhawk.exe e já não é carregado dentro de outros programas;
o Explorer apenas hospeda uma pequena janela. Sair pela bandeja, desativar o mod
ou encerrar o processo devolve sempre os seus cursores.

Novo na 2.13: opção "Paleta de cores" com paletas neon prontas (Darkwave,
Synthwave, Cyberpunk, Vaporwave, Aurora, Fogo neon, Gelo fantasma); escolha
Personalizada para continuar usando suas três cores.

Novo na 2.12: cores predefinidas neon darkwave (magenta, ultravioleta, ciano);
o ponteiro com contorno volta a ser transparente (nova opção "Preenchimento do
ponteiro"); o cursor normal do Windows aparece nas pré-visualizações da barra de
tarefas e do Alt+Tab, por isso o ponteiro deixa de sumir; os efeitos
pausam automaticamente em jogos e apresentações em tela cheia.

## Français

# Aura Cursor - Traînées et effets de clic

![Démo d'Aura Cursor : traînée néon, effets de clic et pointeur animé](https://raw.githubusercontent.com/amix4all/aura-cursor-fluid-trail/master/aura-cursor-fluid-trail/demo_cursor.gif)

Crée une superposition translucide sur le bureau, traversable par les clics,
qui dessine une traînée de curseur personnalisable et des animations de clic
procédurales. Choisissez un style de traînée, associez-lui trois couleurs et
réglez sa densité, sa taille, sa durée, sa luminosité et son mouvement. Les
effets de clic comprennent des impulsions, des orbes en orbite, des particules,
des éclats radiaux, des fusées, des arcs d'énergie, des ondes de choc, des
supernovas et des anneaux.

Pour les rôles pris en charge, le mod dessine des contours originaux : flèche,
indicateur d'activité, curseur texte, réticule de précision, flèches de
déplacement/redimensionnement, symbole d'indisponibilité et main de lien. Les
couleurs néon parcourent les contours, avec des accents orbitaux facultatifs.
Les curseurs système pris en charge sont remplacés pendant l'activation ; la
désactivation recharge le schéma Windows actuel. Les états propres à une
application restent contrôlés par celle-ci.

Référence visuelle pour le concept général de curseurs animés : Galaxy Cursor,
de Sebastian Heder. Ce mod utilise des graphismes procéduraux originaux et
n'inclut aucun fichier de curseur de ce projet :
https://github.com/sebastianheder01/Galaxy-Cursor

Utilisez l'icône de la zone de notification pour mettre les effets en pause ou
les reprendre. Ouvrez son menu contextuel et choisissez Quitter pour fermer le mod.

Le mod fonctionne comme « tool mod » Windhawk : un processus dédié
(windhawk.exe) dessine le pointeur, et une petite fenêtre dans Explorer, dans
une bande supérieure, permet de l'afficher aussi au-dessus du menu Démarrer.
Si l'icône n'apparaît pas, redémarrez Explorer ou fermez puis rouvrez votre
session.

Différence avec des mods similaires : Aura Cursor réunit dans un seul mod un
pointeur néon animé, adapté à chaque rôle, avec des traînées, des effets de
clic et des palettes prêtes à l'emploi.

Crédits : la séparation en un processus dédié et une petite fenêtre dans Explorer s'inspire du mod Simple Cursor Trail (licence MIT).

Nouveautés 2.15 : le mod est désormais un tool mod Windhawk. Il s'exécute dans
son propre processus windhawk.exe ; Explorer n'héberge qu'une petite fenêtre.
Quitter depuis la barre, désactiver le mod ou arrêter le processus restaure
toujours vos curseurs.

Nouveautés 2.13 : option « Palette de couleurs » avec des palettes néon prêtes
à l'emploi ; choisissez Personnalisée pour garder vos trois couleurs.

Nouveautés 2.12 : couleurs néon darkwave par défaut ; le pointeur à contour est
de nouveau transparent (option « Remplissage du pointeur ») ; le curseur Windows
normal s'affiche sur les aperçus de la barre des tâches et d'Alt+Tab ; pause
automatique en plein écran.

## Deutsch

# Aura Cursor - Cursor-Spuren und Klickeffekte

![Aura-Cursor-Demo: Neon-Spur, Klickeffekte und animierter Zeiger](https://raw.githubusercontent.com/amix4all/aura-cursor-fluid-trail/master/aura-cursor-fluid-trail/demo_cursor.gif)

Erstellt ein durchklickbares, durchsichtiges Desktop-Overlay mit anpassbaren
Cursor-Spuren und prozeduralen Klickanimationen. Wähle einen Spurstil, kombiniere
drei Farben und passe Dichte, Größe, Lebensdauer, Leuchteffekt, Helligkeit und
Bewegung an. Zu den Klickanimationen gehören Impulswellen, kreisende Kugeln,
Partikel, radiale Ausbrüche, Raketen, Energiebögen, Schockwellen, Sternenexplosionen
und Ringe.

Für unterstützte Cursorrollen zeichnet das Mod eigene Konturen: Pfeil,
Aktivitätsanzeige, Textcursor, Fadenkreuz, Verschiebe-/Größenänderungspfeile,
Nicht-verfügbar-Symbol und Link-Hand. Neonfarben fließen entlang der Konturen;
optionale Akzente kreisen um den Zeiger. Unterstützte Windows-Systemcursor
werden ersetzt, solange das Mod aktiv ist; beim Deaktivieren wird das aktuelle
Windows-Schema neu geladen. Anwendungsspezifische Cursorzustände bleiben unter
der Kontrolle ihrer Anwendung.

Visuelle Referenz für das allgemeine Konzept animierter Cursor: Galaxy Cursor
von Sebastian Heder. Dieses Mod verwendet eigene prozedurale Grafiken und
enthält keine Cursor-Dateien aus diesem Projekt:
https://github.com/sebastianheder01/Galaxy-Cursor

Über das Infobereichssymbol kannst du die Effekte pausieren oder fortsetzen.
Öffne das Kontextmenü des Symbols und wähle Beenden, um das Mod zu schließen.

Das Mod läuft als Windhawk-Tool-Mod: Ein eigener Prozess (windhawk.exe) zeichnet
den Zeiger, und ein kleines Fenster in Explorer in einem höheren Fensterband
zeigt ihn auch über dem Startmenü. Wenn das Symbol nicht erscheint, starte
Explorer neu oder melde dich ab und wieder an.

Unterschied zu ähnlichen Mods: Aura Cursor vereint einen animierten, an die
jeweilige Rolle angepassten Neonzeiger mit Spuren, Klickeffekten und fertigen
Farbpaletten in einem Mod.

Danksagung: Die Aufteilung in einen eigenen Prozess und ein kleines Fenster in Explorer folgt dem Design des Mods Simple Cursor Trail (MIT-Lizenz).

Neu in 2.15: Der Mod ist jetzt ein Windhawk-Tool-Mod und läuft in einem
eigenen windhawk.exe-Prozess; Explorer hostet nur ein kleines Fenster. Beenden
über das Tray-Symbol, Deaktivieren oder Beenden des Prozesses stellt immer
deine Cursor wieder her.

Neu in 2.13: Option "Farbvorlage" mit fertigen Neon-Paletten; mit
Benutzerdefiniert bleiben deine drei Farben erhalten.

Neu in 2.12: Darkwave-Neon-Standardfarben; der Zeiger mit Kontur ist wieder
transparent (Option "Zeigerfüllung"); über Vorschauen der Taskleiste und von
Alt+Tab erscheint der normale Windows-Cursor; automatische Pause im Vollbild.

## Italiano

# Aura Cursor - Scie del cursore ed effetti di clic

![Demo di Aura Cursor: scia neon, effetti di clic e puntatore animato](https://raw.githubusercontent.com/amix4all/aura-cursor-fluid-trail/master/aura-cursor-fluid-trail/demo_cursor.gif)

Crea una sovrapposizione traslucida sul desktop, che lascia passare i clic, e
disegna scie del cursore personalizzabili e animazioni procedurali al clic.
Scegli uno stile, abbina tre colori e regola densità, dimensione, durata,
bagliore, luminosità e movimento. Gli effetti di clic includono impulsi, sfere
in orbita, particelle, esplosioni radiali, razzi, archi di energia, onde d'urto,
supernove e anelli.

Per i ruoli supportati, la mod disegna contorni originali: freccia, indicatore
di attività, cursore di testo, mirino di precisione, frecce di spostamento/
ridimensionamento, simbolo di non disponibile e mano per i collegamenti. I
colori neon scorrono lungo i contorni, con accenti orbitanti facoltativi. I
cursori di sistema supportati vengono sostituiti mentre la mod è attiva; alla
disattivazione viene ricaricato lo schema Windows corrente. Gli stati specifici
delle applicazioni restano gestiti dalle rispettive applicazioni.

Riferimento visivo per il concetto generale di cursori animati: Galaxy Cursor
di Sebastian Heder. Questa mod usa grafica procedurale originale e non include
file di cursore di quel progetto:
https://github.com/sebastianheder01/Galaxy-Cursor

Usa l'icona nell'area di notifica per mettere in pausa o riprendere gli effetti.
Apri il menu contestuale dell'icona e scegli Esci per chiudere la mod.

La mod funziona come tool mod di Windhawk: un processo dedicato (windhawk.exe)
disegna il puntatore e una piccola finestra in Explorer, in una banda superiore,
lo mostra anche sopra il menu Start. Se l'icona non appare, riavvia Explorer
oppure esci e accedi di nuovo.

Differenza rispetto a mod simili: Aura Cursor riunisce in un solo mod un
puntatore neon animato, adatto a ogni ruolo, con scie, effetti di clic e
tavolozze pronte.

Crediti: la divisione in un processo dedicato e una piccola finestra in Explorer segue il design del mod Simple Cursor Trail (licenza MIT).

Novità 2.15: il mod è ora un tool mod di Windhawk e gira nel proprio processo
windhawk.exe; Explorer ospita solo una piccola finestra. Uscire dalla barra,
disattivare il mod o terminare il processo ripristina sempre i tuoi cursori.

Novità 2.13: opzione "Tavolozza colori" con tavolozze neon pronte; con
Personalizzata mantieni i tuoi tre colori.

Novità 2.12: colori neon darkwave predefiniti; il puntatore con contorno è di
nuovo trasparente (opzione "Riempimento del puntatore"); il cursore normale di
Windows appare sulle anteprime della barra e di Alt+Tab; pausa automatica a
schermo intero.

## Español

# Aura Cursor - Rastros y efectos de clic

![Demostración de Aura Cursor: rastro de neón, efectos de clic y puntero animado](https://raw.githubusercontent.com/amix4all/aura-cursor-fluid-trail/master/aura-cursor-fluid-trail/demo_cursor.gif)

Crea una superposición translúcida en el escritorio que permite hacer clic a
través de ella y dibuja rastros personalizables del cursor y animaciones
procedurales al hacer clic. Elige un estilo, combina tres colores y ajusta la
densidad, el tamaño, la duración, el resplandor, el brillo y el movimiento.
Los efectos de clic incluyen pulsos, orbes en órbita, partículas, estallidos
radiales, cohetes, arcos de energía, ondas de choque, supernovas y anillos.

Para los roles compatibles, el mod dibuja contornos originales: flecha,
indicador de actividad, cursor de texto, punto de mira, flechas de movimiento/
redimensionamiento, símbolo de no disponible y mano para enlaces. Los colores
neón recorren los contornos, con acentos orbitales opcionales. Sustituye los
cursores de sistema compatibles mientras está activo; al desactivarlo se
recarga el esquema actual de Windows. Los estados propios de cada aplicación
siguen bajo el control de esta.

Referencia visual del concepto general de cursores animados: Galaxy Cursor,
de Sebastian Heder. Este mod usa gráficos procedurales originales y no incluye
archivos de cursor de ese proyecto:
https://github.com/sebastianheder01/Galaxy-Cursor

Usa el icono del área de notificación para pausar o reanudar los efectos. Abre
su menú contextual y elige Salir para cerrar el mod.

El mod funciona como tool mod de Windhawk: un proceso propio (windhawk.exe)
dibuja el puntero y una pequeña ventana en Explorer, en una banda superior, lo
muestra también sobre el menú Inicio. Si el icono no aparece, reinicia Explorer
o cierra y vuelve a iniciar sesión.

Diferencia con mods similares: Aura Cursor reúne en un solo mod un puntero de
neón animado, adaptado a cada rol, con rastros, efectos de clic y paletas
listas para usar.

Créditos: la división en un proceso propio y una pequeña ventana en Explorer sigue el diseño del mod Simple Cursor Trail (licencia MIT).

Novedades 2.15: el mod ahora es un tool mod de Windhawk y se ejecuta en su
propio proceso windhawk.exe; Explorer solo aloja una pequeña ventana. Salir
desde la bandeja, desactivar el mod o terminar el proceso restaura siempre tus
cursores.

Novedades 2.13: opción "Paleta de colores" con paletas neón listas; con
Personalizada conservas tus tres colores.

Novedades 2.12: colores neón darkwave por defecto; el puntero con contorno vuelve
a ser transparente (opción "Relleno del puntero"); el cursor normal de Windows
aparece en las vistas previas de la barra de tareas y de Alt+Tab; pausa
automática a pantalla completa.
*/
// ==/WindhawkModReadme==

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <shellapi.h>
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
constexpr UINT_PTR kTimerId = 1;
constexpr UINT kTrayIconId = 1;
constexpr UINT kMenuToggle = 2001;
constexpr UINT kMenuExit = 2002;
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

enum CursorDesign {
    kCursorDesignGalaxy,
    kCursorDesignClassic,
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

struct Color { BYTE r, g, b; };
struct Settings {
    // Darkwave neon defaults: hot magenta, ultraviolet and electric cyan.
    Color primary{255, 43, 214};
    Color secondary{123, 47, 255};
    Color tertiary{0, 229, 255};
    int trailStyle = kTrailNeon;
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
    int colorPreset = 0;  // 0 = custom colors
    bool nativeCursorOnPreviews = true;
    bool pauseInFullscreen = true;

    int colorSpeed = 100;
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
SRWLOCK g_cursorSchemeLock = SRWLOCK_INIT;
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
    if (!g_cursorVisible) {
        return kCursorUnknown;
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

Settings ReadSettings() {
    Settings settings;
    PCWSTR primary = Wh_GetStringSetting(L"PrimaryColor");
    PCWSTR secondary = Wh_GetStringSetting(L"SecondaryColor");
    PCWSTR tertiary = Wh_GetStringSetting(L"TertiaryColor");
    settings.primary = ParseColor(primary, settings.primary);
    settings.secondary = ParseColor(secondary, settings.secondary);
    settings.tertiary = ParseColor(tertiary, settings.tertiary);
    Wh_FreeStringSetting(primary);
    Wh_FreeStringSetting(secondary);
    Wh_FreeStringSetting(tertiary);
    PCWSTR colorPreset = Wh_GetStringSetting(L"ColorPreset");
    settings.colorPreset = ParseColorPreset(colorPreset);
    Wh_FreeStringSetting(colorPreset);
    if (settings.colorPreset > 0) {
        settings.primary = kColorPresets[settings.colorPreset][0];
        settings.secondary = kColorPresets[settings.colorPreset][1];
        settings.tertiary = kColorPresets[settings.colorPreset][2];
    }

    PCWSTR trailStyle = Wh_GetStringSetting(L"TrailStyle");
    PCWSTR clickEffect = Wh_GetStringSetting(L"ClickEffect");
    PCWSTR leftClickEffect = Wh_GetStringSetting(L"LeftClickEffect");
    PCWSTR middleClickEffect = Wh_GetStringSetting(L"MiddleClickEffect");
    PCWSTR rightClickEffect = Wh_GetStringSetting(L"RightClickEffect");
    settings.trailStyle = ParseTrailStyle(trailStyle);
    settings.clickEffect = ParseClickEffect(clickEffect);
    settings.leftClickEffect =
        ParseClickEffect(leftClickEffect, kClickEffectInherit, true);
    settings.middleClickEffect =
        ParseClickEffect(middleClickEffect, kClickEffectInherit, true);
    settings.rightClickEffect =
        ParseClickEffect(rightClickEffect, kClickEffectInherit, true);
    Wh_FreeStringSetting(trailStyle);
    Wh_FreeStringSetting(clickEffect);
    Wh_FreeStringSetting(leftClickEffect);
    Wh_FreeStringSetting(middleClickEffect);
    Wh_FreeStringSetting(rightClickEffect);
    settings.trailDensity = std::clamp(
        Wh_GetIntSetting(L"TrailDensity"), 50, 200);
    settings.size = std::clamp(Wh_GetIntSetting(L"Size"), 40, 220);
    settings.durationMs = std::clamp(Wh_GetIntSetting(L"Duration"), 300, 3000);
    settings.blur = std::clamp(Wh_GetIntSetting(L"Blur"), 0, 100);
    settings.intensity = std::clamp(Wh_GetIntSetting(L"Intensity"), 10, 200);
    settings.swirl = std::clamp(Wh_GetIntSetting(L"Swirl"), 0, 200);
    settings.stopFlow = std::clamp(Wh_GetIntSetting(L"StopFlow"), 0, 200);
    settings.clickDurationMs = std::clamp(
        Wh_GetIntSetting(L"ClickDuration"), 250, 1800);
    settings.clickSize = std::clamp(Wh_GetIntSetting(L"ClickSize"), 50, 220);
    settings.clickIntensity = std::clamp(
        Wh_GetIntSetting(L"ClickIntensity"), 10, 200);
    settings.clickParticles = std::clamp(
        Wh_GetIntSetting(L"ClickParticles"), 6, 48);
    settings.clickBurst = Wh_GetIntSetting(L"ClickBurst") != 0;
    settings.useAnimatedCursors =
        Wh_GetIntSetting(L"UseAnimatedCursors") != 0;
    settings.cursorSize = std::clamp(
        Wh_GetIntSetting(L"CursorSize"), 40, 220);
    PCWSTR cursorStyle = Wh_GetStringSetting(L"CursorStyle");
    settings.cursorDesign = ParseCursorDesign(cursorStyle);
    Wh_FreeStringSetting(cursorStyle);
    PCWSTR cursorAddon = Wh_GetStringSetting(L"CursorAddon");
    settings.cursorAddon = ParseCursorAddon(cursorAddon);
    Wh_FreeStringSetting(cursorAddon);
    PCWSTR pointerFill = Wh_GetStringSetting(L"PointerFill");
    settings.pointerFill = ParsePointerFill(pointerFill);
    Wh_FreeStringSetting(pointerFill);
    settings.nativeCursorOnPreviews =
        Wh_GetIntSetting(L"NativeCursorOnPreviews") != 0;
    settings.pauseInFullscreen = Wh_GetIntSetting(L"PauseInFullscreen") != 0;
    settings.colorSpeed = std::clamp(Wh_GetIntSetting(L"ColorSpeed"), 0, 300);
    return settings;
}

void PostCursorRoleRefresh() {
    if (g_overlay) {
        PostMessageW(g_overlay, kRefreshCursorRolesMessage, 0, 0);
    }
}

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

// Swaps between the user's real cursors and the invisible ones without
// reloading the whole Windows cursor scheme (cheap, no flicker).
void SetTemporaryNativeCursors(bool native) {
    AcquireSRWLockExclusive(&g_cursorSchemeLock);
    if (g_nativeCursorHidden) {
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
                DestroyCursor(replacement);
            }
        }
        if (changed) PostCursorRoleRefresh();
    }
    ReleaseSRWLockExclusive(&g_cursorSchemeLock);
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
    AcquireSRWLockExclusive(&g_cursorSchemeLock);

    bool systemReset = false;
    if (g_nativeCursorHidden) {
        if (!ReloadWindowsCursorScheme(true)) {
            ReleaseSRWLockExclusive(&g_cursorSchemeLock);
            return false;
        }
        systemReset = true;
    }
    if (!settings.useAnimatedCursors || !g_enabled) {
        if (!systemReset && !ReloadWindowsCursorScheme(false)) {
            ReleaseSRWLockExclusive(&g_cursorSchemeLock);
            return false;
        }
        ReleaseSRWLockExclusive(&g_cursorSchemeLock);
        return true;
    }
    HideNativeSystemCursors();
    PostCursorRoleRefresh();
    ReleaseSRWLockExclusive(&g_cursorSchemeLock);
    return true;
}

void RestoreCustomPointer() {
    AcquireSRWLockExclusive(&g_cursorSchemeLock);
    if (g_nativeCursorHidden) {
        ReloadWindowsCursorScheme(true);
    }
    ReleaseSRWLockExclusive(&g_cursorSchemeLock);
}

void RefreshSettings() {
    const Settings settings = ReadSettings();
    AcquireSRWLockExclusive(&g_settingsLock);
    g_settings = settings;
    ReleaseSRWLockExclusive(&g_settingsLock);
}

Settings SnapshotSettings() {
    AcquireSRWLockShared(&g_settingsLock);
    const Settings settings = g_settings;
    ReleaseSRWLockShared(&g_settingsLock);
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

    template <class F>
    void Stroke(const Path& unit, bool closed, float hwUnits, F&& gain) {
        const size_t n = unit.size();
        if (n < 2) return;
        std::vector<Vec2> px(n);
        for (size_t i = 0; i < n; ++i) px[i] = X(unit[i]);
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

void KeepOverlayAboveShell();

void DrawTrail() {
    const Settings settings = SnapshotSettings();
    const bool drawCursorPointer = settings.useAnimatedCursors &&
        !g_nativeModeActive &&
        g_cursorVisible && IsSupportedSystemCursorRole(g_cursorRole);
    if (g_trail.empty() && g_clickAnimations.empty() &&
        !drawCursorPointer) {
        HideDrawWindows();
        return;
    }

    const int virtualLeft = GetSystemMetrics(SM_XVIRTUALSCREEN);
    const int virtualTop = GetSystemMetrics(SM_YVIRTUALSCREEN);
    const int virtualRight = virtualLeft + GetSystemMetrics(SM_CXVIRTUALSCREEN);
    const int virtualBottom = virtualTop + GetSystemMetrics(SM_CYVIRTUALSCREEN);
    const float clickScale = settings.clickSize / 100.0f;
    const int padding = g_clickAnimations.empty()
        ? 180
        : std::max(180, static_cast<int>(
              std::ceil(160.0f * clickScale + 40.0f)));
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
    if (drawCursorPointer) {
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
};

const UiStrings& GetUiStrings() {
    static constexpr UiStrings english{
        L"Aura Cursor - Trails & Click FX",
        L"Aura Cursor - Trails & Click FX - Active",
        L"Aura Cursor - Trails & Click FX - Paused",
        L"Pause effects", L"Resume effects", L"Exit"
    };
    static constexpr UiStrings portuguese{
        L"Aura Cursor - Rastros e Efeitos de Clique",
        L"Aura Cursor - Rastros e Efeitos de Clique - Ativo",
        L"Aura Cursor - Rastros e Efeitos de Clique - Pausado",
        L"Pausar efeitos", L"Retomar efeitos", L"Sair"
    };
    static constexpr UiStrings brazilianPortuguese{
        L"Aura Cursor - Rastros e Efeitos de Clique",
        L"Aura Cursor - Rastros e Efeitos de Clique - Ativo",
        L"Aura Cursor - Rastros e Efeitos de Clique - Pausado",
        L"Pausar efeitos", L"Retomar efeitos", L"Sair"
    };
    static constexpr UiStrings french{
        L"Aura Cursor - Traînées et effets de clic",
        L"Aura Cursor - Traînées et effets de clic - Actif",
        L"Aura Cursor - Traînées et effets de clic - En pause",
        L"Mettre en pause", L"Reprendre les effets", L"Quitter"
    };
    static constexpr UiStrings german{
        L"Aura Cursor - Cursor-Spuren und Klickeffekte",
        L"Aura Cursor - Cursor-Spuren und Klickeffekte - Aktiv",
        L"Aura Cursor - Cursor-Spuren und Klickeffekte - Pausiert",
        L"Effekte pausieren", L"Effekte fortsetzen", L"Beenden"
    };
    static constexpr UiStrings italian{
        L"Aura Cursor - Scie del cursore ed effetti di clic",
        L"Aura Cursor - Scie del cursore ed effetti di clic - Attivo",
        L"Aura Cursor - Scie del cursore ed effetti di clic - In pausa",
        L"Metti in pausa", L"Riprendi gli effetti", L"Esci"
    };
    static constexpr UiStrings spanish{
        L"Aura Cursor - Rastros y efectos de clic",
        L"Aura Cursor - Rastros y efectos de clic - Activo",
        L"Aura Cursor - Rastros y efectos de clic - En pausa",
        L"Pausar efectos", L"Reanudar efectos", L"Salir"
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
}

void ShowTrayMenu(HWND hwnd) {
    HMENU menu = CreatePopupMenu();
    if (!menu) return;
    const UiStrings& strings = GetUiStrings();
    AppendMenuW(menu, MF_STRING | (g_enabled ? MF_CHECKED : 0), kMenuToggle,
                g_enabled ? strings.pause : strings.resume);
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, kMenuExit, strings.exit);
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

// Decides whether the real Windows cursor must be visible right now (hovering
// a taskbar / Alt+Tab preview, or a fullscreen app is running) and switches
// the cursor scheme accordingly.
void UpdateNativeCursorMode(const Settings& settings, POINT point) {
    g_fullscreenPaused =
        g_enabled && settings.pauseInFullscreen && IsFullscreenAppRunning();
    const bool overPreview = g_enabled && settings.useAnimatedCursors &&
        settings.nativeCursorOnPreviews && IsPreviewContextAtPoint(point);
    const bool wantNative = overPreview ||
        (g_fullscreenPaused && settings.useAnimatedCursors);

    const DWORD now = GetTickCount();
    if (wantNative) g_nativeWantTick = now;
    // Short linger on the way out so the cursor does not flicker at the edges.
    const bool target = wantNative ||
        (g_nativeModeActive && now - g_nativeWantTick < 250);
    if (target == g_nativeModeActive) return;

    g_nativeModeActive = target;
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
    AcquireSRWLockExclusive(&g_cursorSchemeLock);
    g_nativeCursorHidden = false;
    HideNativeSystemCursors();
    ReleaseSRWLockExclusive(&g_cursorSchemeLock);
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
    const float startX = static_cast<float>(g_lastPoint.x);
    const float startY = static_cast<float>(g_lastPoint.y);
    const DWORD now = GetTickCount();
    const float elapsed = g_lastTick ? std::min((now - g_lastTick) / 1000.0f, 0.1f) : 0.016f;
    g_phase += elapsed * 3.0f;
    g_lastTick = now;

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
        for (int i = 1; i <= steps; ++i) {
            const float t = static_cast<float>(i) / steps;
            g_trail.push_back({startX + dx * t, startY + dy * t,
                               vx, vy, g_phase + t * 0.45f, 0.0f, false, false});
        }
    }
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
         drawCursorPointer)) {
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
    case kRefreshCursorRolesMessage:
        InitializeCursorRoleHandles();
        return 0;
    case kTrayMessage:
        if (LOWORD(lParam) == WM_RBUTTONUP || LOWORD(lParam) == WM_CONTEXTMENU) {
            ShowTrayMenu(hwnd);
        } else if (LOWORD(lParam) == WM_LBUTTONUP) {
            ToggleEnabled();
        }
        return 0;
    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case kMenuToggle:
            ToggleEnabled();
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
        if (HMODULE dwmapi = LoadLibraryW(L"dwmapi.dll")) {
            using DwmSetWindowAttribute_t =
                HRESULT(WINAPI*)(HWND, DWORD, LPCVOID, DWORD);
            auto setAttribute = reinterpret_cast<DwmSetWindowAttribute_t>(
                GetProcAddress(dwmapi, "DwmSetWindowAttribute"));
            if (setAttribute) {
                constexpr DWORD kExcludedFromPeek = 12;
                const BOOL excluded = TRUE;
                setAttribute(g_overlay, kExcludedFromPeek, &excluded,
                             sizeof(excluded));
            }
            FreeLibrary(dwmapi);
        }
        g_taskbarCreatedMessage = RegisterWindowMessageW(L"TaskbarCreated");
        g_tray.cbSize = sizeof(g_tray);
        g_tray.hWnd = g_overlay;
        g_tray.uID = kTrayIconId;
        g_tray.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
        g_tray.uCallbackMessage = kTrayMessage;
        g_tray.hIcon = LoadIconW(nullptr, MAKEINTRESOURCEW(32512));
        lstrcpynW(g_tray.szTip, GetTrayTip(), ARRAYSIZE(g_tray.szTip));
        Shell_NotifyIconW(NIM_ADD, &g_tray);
        SetTimer(g_overlay, kTimerId, kTimerIntervalMs, nullptr);
    }

    if (g_readyEvent) SetEvent(g_readyEvent);
    if (!g_overlay) {
        UnregisterClassW(kWindowClass, wc.hInstance);
        return 1;
    }

    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    UnregisterClassW(kWindowClass, wc.hInstance);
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

    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = BandProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = kBandWindowClass;
    RegisterClassExW(&wc);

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

    if (HMODULE dwmapi = LoadLibraryW(L"dwmapi.dll")) {
        using DwmSetWindowAttribute_t =
            HRESULT(WINAPI*)(HWND, DWORD, LPCVOID, DWORD);
        auto setAttribute = reinterpret_cast<DwmSetWindowAttribute_t>(
            GetProcAddress(dwmapi, "DwmSetWindowAttribute"));
        if (setAttribute) {
            const BOOL excluded = TRUE;
            setAttribute(g_explorerBand, 12, &excluded, sizeof(excluded));
        }
        FreeLibrary(dwmapi);
    }

    SetTimer(g_explorerBand, kBandKeepTopTimerId, 250, nullptr);
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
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
    const Settings settings = SnapshotSettings();
    // If a previous run was killed, the system cursors may still be the
    // invisible ones. Reload the user's real scheme before the copies used
    // for previews and fullscreen apps are taken.
    SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0);
    g_nativeCursorHidden = false;
    ApplyCustomPointer(settings);
    CloseHandle(g_readyEvent);
    g_readyEvent = nullptr;
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    const Settings previous = SnapshotSettings();
    RefreshSettings();
    const Settings current = SnapshotSettings();
    if (previous.useAnimatedCursors != current.useAnimatedCursors) {
        ApplyCustomPointer(current);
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
