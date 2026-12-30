// ==WindhawkMod==
// @id              shine-on-me-window-glow
// @name            Shine On Me - Window Glow
// @description     Shine On Me - Window Glow adds a customizable animated glow around the active window, with dual-color edges, diffuse corner blending, 40 color presets, and multiple animation modes.
// @name:tr-TR     Shine On Me - Window Glow
// @description:tr-TR Shine On Me - Window Glow; etkin pencerenin çevresine çift renkli kenarlar, köşelerde yumuşak renk geçişleri, 40 hazır renk ve çeşitli animasyonlar sunan özelleştirilebilir bir ışık efekti ekler.
// @name:de-DE     Shine On Me - Window Glow
// @description:de-DE Shine On Me - Window Glow fügt dem aktiven Fenster einen anpassbaren Leuchteffekt mit zweifarbigen Rändern, weichen Farbverläufen an den Ecken, 40 Farbvorlagen und verschiedenen Animationen hinzu.
// @name:ru-RU     Shine On Me - Window Glow
// @description:ru-RU Shine On Me - Window Glow добавляет настраиваемое свечение активного окна с двухцветными границами, плавными цветовыми переходами в углах, 40 готовыми цветами и различными режимами анимации.
// @version         1.1
// @author          DahaSakinOlamazdim
// @github          https://github.com/DahaSakinOlamazdim
// @include         windhawk.exe
// @compilerOptions -DWIN32_LEAN_AND_MEAN -ldwmapi -lgdi32 -luser32 -lshell32
// ==/WindhawkMod==
// ==WindhawkModSettings==
/*
- ColorPreset: cyan
  $name: Main color
  $description: "Color used on the left and bottom edges. Default: Electric cyan."
  $options:
    - cyan: Electric cyan
    - ice: Ice blue
    - blue: Electric blue
    - royalBlue: Royal blue
    - ultraBlue: Ultra blue
    - sapphire: Sapphire
    - indigo: Indigo
    - violet: Deep violet
    - purple: Neon purple
    - orchid: Orchid
    - magenta: Neon magenta
    - pink: Hot pink
    - rose: Rose
    - crimson: Crimson
    - red: Laser red
    - coral: Coral
    - orange: Neon orange
    - amber: Amber
    - gold: Gold
    - yellow: Electric yellow
    - lime: Acid lime
    - chartreuse: Chartreuse
    - green: Neon green
    - emerald: Emerald
    - mint: Mint
    - turquoise: Turquoise
    - teal: Teal
    - aqua: Aqua
    - white: Arctic white
    - iceLavender: Ice lavender
    - synthwave: Synthwave
    - cyberpunk: Cyberpunk
    - aurora: Aurora
    - sunset: Sunset
    - ocean: Ocean
    - fire: Fire
    - cottonCandy: Cotton candy
    - toxic: Toxic green
    - plasma: Plasma
    - midnight: Midnight neon
    - vaporwave: Vaporwave
    - custom: Custom HEX color
  $name:tr-TR: Ana renk
  $description:tr-TR: "Sol ve alt kenarlarda kullanılan renk. Varsayılan: Elektrik camgöbeği."
  $name:de-DE: Hauptfarbe
  $description:de-DE: "Farbe für den linken und unteren Rand. Standard: Electric Cyan."
  $name:ru-RU: Основной цвет
  $description:ru-RU: "Цвет левого и нижнего краёв. По умолчанию: электрический бирюзовый."
  $options:tr-TR:
    - cyan: Elektrik camgöbeği
    - ice: Buz mavisi
    - blue: Elektrik mavisi
    - royalBlue: Kraliyet mavisi
    - ultraBlue: Ultra mavi
    - sapphire: Safir
    - indigo: Çivit mavisi
    - violet: Derin menekşe
    - purple: Neon mor
    - orchid: Orkide
    - magenta: Neon macenta
    - pink: Sıcak pembe
    - rose: Gül pembesi
    - crimson: Koyu kırmızı
    - red: Lazer kırmızısı
    - coral: Mercan
    - orange: Neon turuncu
    - amber: Kehribar
    - gold: Altın
    - yellow: Elektrik sarısı
    - lime: Asit yeşili
    - chartreuse: Sarı-yeşil
    - green: Neon yeşil
    - emerald: Zümrüt
    - mint: Nane
    - turquoise: Turkuaz
    - teal: Koyu turkuaz
    - aqua: Akuamarin
    - white: Arktik beyazı
    - iceLavender: Buz lavantası
    - synthwave: Synthwave
    - cyberpunk: Cyberpunk
    - aurora: Kutup ışıkları
    - sunset: Gün batımı
    - ocean: Okyanus
    - fire: Ateş
    - cottonCandy: Pamuk şeker
    - toxic: Zehirli yeşil
    - plasma: Plazma
    - midnight: Gece yarısı neon
    - vaporwave: Vaporwave
    - custom: Özel HEX rengi
  $options:de-DE:
    - cyan: Electric Cyan
    - ice: Eisblau
    - blue: Elektrisches Blau
    - royalBlue: Königsblau
    - ultraBlue: Ultrablau
    - sapphire: Saphir
    - indigo: Indigo
    - violet: Tiefviolett
    - purple: Neonviolett
    - orchid: Orchidee
    - magenta: Neon-Magenta
    - pink: Hotpink
    - rose: Rosé
    - crimson: Karmesinrot
    - red: Laserrot
    - coral: Koralle
    - orange: Neonorange
    - amber: Bernstein
    - gold: Gold
    - yellow: Elektrisches Gelb
    - lime: Säuregrün
    - chartreuse: Chartreuse
    - green: Neongrün
    - emerald: Smaragd
    - mint: Mint
    - turquoise: Türkis
    - teal: Blaugrün
    - aqua: Aquamarin
    - white: Arktisweiß
    - iceLavender: Eis-Lavendel
    - synthwave: Synthwave
    - cyberpunk: Cyberpunk
    - aurora: Polarlicht
    - sunset: Sonnenuntergang
    - ocean: Ozean
    - fire: Feuer
    - cottonCandy: Zuckerwatte
    - toxic: Giftgrün
    - plasma: Plasma
    - midnight: Mitternachtsneon
    - vaporwave: Vaporwave
    - custom: Benutzerdefinierte HEX-Farbe
  $options:ru-RU:
    - cyan: Электрический бирюзовый
    - ice: Ледяной синий
    - blue: Электрический синий
    - royalBlue: Королевский синий
    - ultraBlue: Ультрасиний
    - sapphire: Сапфировый
    - indigo: Индиго
    - violet: Глубокий фиолетовый
    - purple: Неоновый пурпурный
    - orchid: Орхидея
    - magenta: Неоновая маджента
    - pink: Ярко-розовый
    - rose: Розовый
    - crimson: Малиновый
    - red: Лазерный красный
    - coral: Коралловый
    - orange: Неоновый оранжевый
    - amber: Янтарный
    - gold: Золотой
    - yellow: Электрический жёлтый
    - lime: Кислотно-зелёный
    - chartreuse: Шартрез
    - green: Неоновый зелёный
    - emerald: Изумрудный
    - mint: Мятный
    - turquoise: Бирюзовый
    - teal: Сине-зелёный
    - aqua: Аквамариновый
    - white: Арктический белый
    - iceLavender: Ледяная лаванда
    - synthwave: Синтвейв
    - cyberpunk: Киберпанк
    - aurora: Северное сияние
    - sunset: Закат
    - ocean: Океан
    - fire: Огонь
    - cottonCandy: Сахарная вата
    - toxic: Ядовито-зелёный
    - plasma: Плазма
    - midnight: Полуночный неон
    - vaporwave: Вейпорвейв
    - custom: Пользовательский HEX-цвет
- SecondaryPreset: magenta
  $name: Second color
  $description: "Color used on the top and right edges. Choose the same color as Main color for a single-color frame. Default: Neon magenta."
  $options:
    - cyan: Electric cyan
    - ice: Ice blue
    - blue: Electric blue
    - royalBlue: Royal blue
    - ultraBlue: Ultra blue
    - sapphire: Sapphire
    - indigo: Indigo
    - violet: Deep violet
    - purple: Neon purple
    - orchid: Orchid
    - magenta: Neon magenta
    - pink: Hot pink
    - rose: Rose
    - crimson: Crimson
    - red: Laser red
    - coral: Coral
    - orange: Neon orange
    - amber: Amber
    - gold: Gold
    - yellow: Electric yellow
    - lime: Acid lime
    - chartreuse: Chartreuse
    - green: Neon green
    - emerald: Emerald
    - mint: Mint
    - turquoise: Turquoise
    - teal: Teal
    - aqua: Aqua
    - white: Arctic white
    - iceLavender: Ice lavender
    - synthwave: Synthwave
    - cyberpunk: Cyberpunk
    - aurora: Aurora
    - sunset: Sunset
    - ocean: Ocean
    - fire: Fire
    - cottonCandy: Cotton candy
    - toxic: Toxic green
    - plasma: Plasma
    - midnight: Midnight neon
    - vaporwave: Vaporwave
    - custom: Custom HEX color
  $name:tr-TR: İkinci renk
  $description:tr-TR: "Üst ve sağ kenarlarda kullanılan renk. Tek renkli çerçeve için Ana renk ile aynı rengi seçin. Varsayılan: Neon macenta."
  $name:de-DE: Zweitfarbe
  $description:de-DE: "Farbe für den oberen und rechten Rand. Für einen einfarbigen Rahmen dieselbe Farbe wie bei Hauptfarbe wählen. Standard: Neon-Magenta."
  $name:ru-RU: Второй цвет
  $description:ru-RU: "Цвет верхнего и правого краёв. Для одноцветной рамки выберите тот же цвет, что и для основного. По умолчанию: неоновая маджента."
  $options:tr-TR:
    - cyan: Elektrik camgöbeği
    - ice: Buz mavisi
    - blue: Elektrik mavisi
    - royalBlue: Kraliyet mavisi
    - ultraBlue: Ultra mavi
    - sapphire: Safir
    - indigo: Çivit mavisi
    - violet: Derin menekşe
    - purple: Neon mor
    - orchid: Orkide
    - magenta: Neon macenta
    - pink: Sıcak pembe
    - rose: Gül pembesi
    - crimson: Koyu kırmızı
    - red: Lazer kırmızısı
    - coral: Mercan
    - orange: Neon turuncu
    - amber: Kehribar
    - gold: Altın
    - yellow: Elektrik sarısı
    - lime: Asit yeşili
    - chartreuse: Sarı-yeşil
    - green: Neon yeşil
    - emerald: Zümrüt
    - mint: Nane
    - turquoise: Turkuaz
    - teal: Koyu turkuaz
    - aqua: Akuamarin
    - white: Arktik beyazı
    - iceLavender: Buz lavantası
    - synthwave: Synthwave
    - cyberpunk: Cyberpunk
    - aurora: Kutup ışıkları
    - sunset: Gün batımı
    - ocean: Okyanus
    - fire: Ateş
    - cottonCandy: Pamuk şeker
    - toxic: Zehirli yeşil
    - plasma: Plazma
    - midnight: Gece yarısı neon
    - vaporwave: Vaporwave
    - custom: Özel HEX rengi
  $options:de-DE:
    - cyan: Electric Cyan
    - ice: Eisblau
    - blue: Elektrisches Blau
    - royalBlue: Königsblau
    - ultraBlue: Ultrablau
    - sapphire: Saphir
    - indigo: Indigo
    - violet: Tiefviolett
    - purple: Neonviolett
    - orchid: Orchidee
    - magenta: Neon-Magenta
    - pink: Hotpink
    - rose: Rosé
    - crimson: Karmesinrot
    - red: Laserrot
    - coral: Koralle
    - orange: Neonorange
    - amber: Bernstein
    - gold: Gold
    - yellow: Elektrisches Gelb
    - lime: Säuregrün
    - chartreuse: Chartreuse
    - green: Neongrün
    - emerald: Smaragd
    - mint: Mint
    - turquoise: Türkis
    - teal: Blaugrün
    - aqua: Aquamarin
    - white: Arktisweiß
    - iceLavender: Eis-Lavendel
    - synthwave: Synthwave
    - cyberpunk: Cyberpunk
    - aurora: Polarlicht
    - sunset: Sonnenuntergang
    - ocean: Ozean
    - fire: Feuer
    - cottonCandy: Zuckerwatte
    - toxic: Giftgrün
    - plasma: Plasma
    - midnight: Mitternachtsneon
    - vaporwave: Vaporwave
    - custom: Benutzerdefinierte HEX-Farbe
  $options:ru-RU:
    - cyan: Электрический бирюзовый
    - ice: Ледяной синий
    - blue: Электрический синий
    - royalBlue: Королевский синий
    - ultraBlue: Ультрасиний
    - sapphire: Сапфировый
    - indigo: Индиго
    - violet: Глубокий фиолетовый
    - purple: Неоновый пурпурный
    - orchid: Орхидея
    - magenta: Неоновая маджента
    - pink: Ярко-розовый
    - rose: Розовый
    - crimson: Малиновый
    - red: Лазерный красный
    - coral: Коралловый
    - orange: Неоновый оранжевый
    - amber: Янтарный
    - gold: Золотой
    - yellow: Электрический жёлтый
    - lime: Кислотно-зелёный
    - chartreuse: Шартрез
    - green: Неоновый зелёный
    - emerald: Изумрудный
    - mint: Мятный
    - turquoise: Бирюзовый
    - teal: Сине-зелёный
    - aqua: Аквамариновый
    - white: Арктический белый
    - iceLavender: Ледяная лаванда
    - synthwave: Синтвейв
    - cyberpunk: Киберпанк
    - aurora: Северное сияние
    - sunset: Закат
    - ocean: Океан
    - fire: Огонь
    - cottonCandy: Сахарная вата
    - toxic: Ядовито-зелёный
    - plasma: Плазма
    - midnight: Полуночный неон
    - vaporwave: Вейпорвейв
    - custom: Пользовательский HEX-цвет
- AnimationMode: pulse
  $name: Animation
  $description: "Select an animated glow behavior. Default: Breathing pulse."
  $options:
    - off: Off
    - pulse: Breathing pulse
    - flow: Two-color flow
    - colorCycle: Color cycle
    - rainbow: Rainbow perimeter
    - wave: Rainbow wave
    - heartbeat: Heartbeat
    - shimmer: Shimmer
    - comet: Comet sweep
    - flicker: Neon flicker
    - ripple: Slow ripple
    - aurora: Aurora drift
    - sparkle: Starlight sparkle
    - scan: Scanning beam
    - ember: Floating embers
    - prism: Prism spectrum
    - orbit: Orbital wave
    - random: Random mix (changes every 1 minute)
  $name:tr-TR: Animasyon
  $description:tr-TR: "Animasyonlu ışık davranışını seçin. Varsayılan: Nefes alma."
  $name:de-DE: Animation
  $description:de-DE: "Animiertes Leuchtverhalten auswählen. Standard: Atmen."
  $name:ru-RU: Анимация
  $description:ru-RU: "Выберите режим анимации свечения. По умолчанию: Пульсация дыхания."
  $options:tr-TR:
    - off: Kapalı
    - pulse: Nefes alma
    - flow: İki renkli akış
    - colorCycle: Renk döngüsü
    - rainbow: Çevresel gökkuşağı
    - wave: Gökkuşağı dalgası
    - heartbeat: Kalp atışı
    - shimmer: Işıltı
    - comet: Kuyruklu yıldız
    - flicker: Neon titremesi
    - ripple: Yavaş dalgalanma
    - aurora: Kutup ışıkları
    - sparkle: Yıldız parıltısı
    - scan: Tarama ışını
    - ember: Uçuşan korlar
    - prism: Prizma tayfı
    - orbit: Yörünge dalgası
    - random: Karışık (her dakika değişir)
  $options:de-DE:
    - off: Aus
    - pulse: Atmen
    - flow: Zweifarbiger Farbfluss
    - colorCycle: Farbwechsel
    - rainbow: Regenbogen am Rahmen
    - wave: Regenbogenwelle
    - heartbeat: Herzschlag
    - shimmer: Schimmern
    - comet: Komet
    - flicker: Neonflackern
    - ripple: Langsame Welle
    - aurora: Aurora-Drift
    - sparkle: Sternenfunkeln
    - scan: Lichtscanner
    - ember: Schwebende Glut
    - prism: Prismenspektrum
    - orbit: Orbitwelle
    - random: Zufallsmix (Wechsel jede Minute)
  $options:ru-RU:
    - off: Выкл.
    - pulse: Пульсация дыхания
    - flow: Двухцветный поток
    - colorCycle: Циклическая смена цветов
    - rainbow: Радуга по периметру
    - wave: Радужная волна
    - heartbeat: Сердцебиение
    - shimmer: Мерцание
    - comet: Комета
    - flicker: Неоновое мерцание
    - ripple: Медленная рябь
    - aurora: Движение северного сияния
    - sparkle: Звёздное мерцание
    - scan: Сканирующий луч
    - ember: Парящие искры
    - prism: Спектр призмы
    - orbit: Орбитальная волна
    - random: Случайный режим (смена каждую минуту)
- FocusFadeDuration: 150
  $name: Focus transition duration
  $description: "Default: 150 ms. Set to 0 to disable focus transitions."
  #! $min: 0
  #! $max: 500
  #! $format: slider
  $name:tr-TR: Odak geçişi süresi
  $description:tr-TR: "Varsayılan: 150 ms. 0 yaparak kapatabilirsiniz."
  $name:de-DE: Dauer des Fokus-Übergangs
  $description:de-DE: "Standard: 150 ms. Mit 0 deaktivieren."
  $name:ru-RU: Длительность перехода фокуса
  $description:ru-RU: "По умолчанию: 150 мс. 0 — отключить."
- AnimationSpeed: 50
  $name: Animation speed
  $description: "Default: 50."
  #! $min: 10
  #! $max: 100
  #! $format: slider
  $name:tr-TR: Animasyon hızı
  $description:tr-TR: "Varsayılan: 50."
  $name:de-DE: Animationsgeschwindigkeit
  $description:de-DE: "Standard: 50."
  $name:ru-RU: Скорость анимации
  $description:ru-RU: "По умолчанию: 50."
- GlowStyle: neon
  $name: Glow style
  $description: "Default: Neon edge."
  $options:
    - soft: Soft
    - balanced: Balanced
    - neon: Neon edge
  $name:tr-TR: Efekt stili
  $description:tr-TR: "Varsayılan: Neon kenar efekti."
  $name:de-DE: Leuchtstil
  $description:de-DE: "Standard: Neonrand."
  $name:ru-RU: Стиль свечения
  $description:ru-RU: "По умолчанию: Неоновый край."
  $options:tr-TR:
    - soft: Yumuşak
    - balanced: Dengeli
    - neon: Neon kenar
  $options:de-DE:
    - soft: Sanft
    - balanced: Ausgewogen
    - neon: Neonkante
  $options:ru-RU:
    - soft: Мягкий
    - balanced: Сбалансированный
    - neon: Неоновый край
- Intensity: 100
  $name: Intensity
  $description: "Default: 100."
  #! $min: 0
  #! $max: 200
  #! $format: slider
  $name:tr-TR: Yoğunluk
  $description:tr-TR: "Varsayılan: 100."
  $name:de-DE: Intensität
  $description:de-DE: "Standard: 100."
  $name:ru-RU: Интенсивность
  $description:ru-RU: "По умолчанию: 100."
- GlowSize: 24
  $name: Glow size
  $description: "Default: 24 px."
  #! $min: 8
  #! $max: 60
  #! $format: slider
  $name:tr-TR: Efekt boyutu
  $description:tr-TR: "Varsayılan: 24 px."
  $name:de-DE: Leuchtgröße
  $description:de-DE: "Standard: 24 px."
  $name:ru-RU: Размер свечения
  $description:ru-RU: "По умолчанию: 24 пикс."
- Softness: 7
  $name: Softness
  $description: "Default: 7."
  #! $min: 2
  #! $max: 20
  #! $format: slider
  $name:tr-TR: Yumuşaklık
  $description:tr-TR: "Varsayılan: 7."
  $name:de-DE: Weichheit
  $description:de-DE: "Standard: 7."
  $name:ru-RU: Мягкость
  $description:ru-RU: "По умолчанию: 7."
- Opacity: 100
  $name: Opacity
  $description: "Default: 100%."
  #! $min: 10
  #! $max: 100
  #! $format: slider
  $name:tr-TR: Opaklık
  $description:tr-TR: "Varsayılan: %100."
  $name:de-DE: Deckkraft
  $description:de-DE: "Standard: 100 %."
  $name:ru-RU: Непрозрачность
  $description:ru-RU: "По умолчанию: 100 %."
- CornerRadius: 8
  $name: Corner radius
  $description: "Default: 8 px."
  #! $min: 0
  #! $max: 32
  #! $format: slider
  $name:tr-TR: Köşe yarıçapı
  $description:tr-TR: "Varsayılan: 8 px."
  $name:de-DE: Eckenradius
  $description:de-DE: "Standard: 8 px."
  $name:ru-RU: Радиус углов
  $description:ru-RU: "По умолчанию: 8 пикс."
- ShowWhenMaximized: true
  $name: Show effect when maximized
  $description: "When enabled, a subtle glow is shown only along the bottom edge of maximized windows. Default: On."
  $name:tr-TR: Ekranı kaplayan pencerelerde efekti göster
  $description:tr-TR: "Etkinse, ekranı kaplayan pencerelerin yalnızca alt kenarında hafif bir ışıma gösterilir. Varsayılan: Açık."
  $name:de-DE: Effekt bei maximierten Fenstern anzeigen
  $description:de-DE: "Wenn aktiviert, wird bei maximierten Fenstern nur am unteren Rand ein dezenter Leuchteffekt angezeigt. Standard: Ein."
  $name:ru-RU: Показывать эффект у развёрнутых окон
  $description:ru-RU: "Если включено, у развёрнутых окон свечение отображается только вдоль нижнего края. По умолчанию: Вкл."
- UpdateInterval: 16
  $name: Position update interval
  $description: "Fallback polling interval when animation is off. Animated modes use a fixed 16 ms frame interval. Movement events reposition the frame immediately. Default: 16 ms."
  #! $min: 16
  #! $max: 100
  #! $format: slider
  $name:tr-TR: Konum güncelleme aralığı
  $description:tr-TR: "Animasyon kapalıyken kullanılan yedek denetim aralığıdır. Animasyonlu modlar sabit 16 ms kare aralığı kullanır. Pencere hareket olayları çerçeveyi doğrudan yeniden konumlandırır. Varsayılan: 16 ms."
  $name:de-DE: Positionsaktualisierungsintervall
  $description:de-DE: "Ersatzintervall bei deaktivierter Animation. Animierte Modi verwenden ein festes Bildintervall von 16 ms. Bewegungsereignisse positionieren den Rahmen direkt neu. Standard: 16 ms."
  $name:ru-RU: Интервал обновления положения
  $description:ru-RU: "Резервный интервал опроса при выключенной анимации. Анимированные режимы используют фиксированный интервал кадра 16 мс. События перемещения сразу меняют положение рамки. По умолчанию: 16 мс."
- CustomColor: "#00BEFF"
  $name: Main custom HEX color
  $description: "Used when Main color is set to Custom HEX color. Default: #00BEFF."
  #! $format: colorRgb
  #! $showIf:
  #!   ColorPreset: custom
  $name:tr-TR: Ana özel HEX rengi
  $description:tr-TR: "Ana renk menüsünde Özel HEX rengi seçildiğinde kullanılır. Varsayılan: #00BEFF."
  $name:de-DE: Benutzerdefinierte HEX-Hauptfarbe
  $description:de-DE: "Wird verwendet, wenn bei Hauptfarbe „Benutzerdefinierte HEX-Farbe“ ausgewählt ist. Standard: #00BEFF."
  $name:ru-RU: Пользовательский HEX-код основного цвета
  $description:ru-RU: "Используется, если для основного цвета выбрано «Пользовательский HEX-код». По умолчанию: #00BEFF."
- SecondaryColor: "#FF00D4"
  $name: Second custom HEX color
  $description: "Used when Second color is set to Custom HEX color. Default: #FF00D4."
  #! $format: colorRgb
  #! $showIf:
  #!   SecondaryPreset: custom
  $name:tr-TR: İkinci özel HEX rengi
  $description:tr-TR: "İkinci renk menüsünde Özel HEX rengi seçildiğinde kullanılır. Varsayılan: #FF00D4."
  $name:de-DE: Benutzerdefinierte HEX-Zweitfarbe
  $description:de-DE: "Wird verwendet, wenn bei Zweitfarbe „Benutzerdefinierte HEX-Farbe“ ausgewählt ist. Standard: #FF00D4."
  $name:ru-RU: Пользовательский HEX-код второго цвета
  $description:ru-RU: "Используется, если для второго цвета выбрано «Пользовательский HEX-код». По умолчанию: #FF00D4."
*/
// ==/WindhawkModSettings==

// ==WindhawkModReadme==
/*
# Shine On Me - Window Glow

![Shine On Me - Window Glow Demo](https://i.imgur.com/LbbOPhB.gif)

![Shine On Me - Window Glow Screenshot 1](https://i.imgur.com/MICJtcO.png)

![Shine On Me - Window Glow Screenshot 2](https://i.imgur.com/GtCiD16.png)

A customizable active-window glow with rounded-corner-aware two-color edges and broad, diffuse smoke-like color transitions,
manual HEX input, and optional animation.

## Colors
Choose **Main color** for the left and bottom edges, then choose **Second
color** directly below it for the top and right edges. Both menus contain the
same ready-made palette. To use a single color around the whole frame, simply
select the same color in both menus. For custom shades, choose **Custom HEX
color** in either menu; the corresponding manual HEX field is placed at the
end of the settings.

## Effects
Choose Soft, Balanced, or Neon Edge. Adjust intensity, glow size, softness,
opacity, and corner radius. Animation options include breathing pulse, two-color flow, color cycle,
rainbow perimeter, rainbow wave, heartbeat, shimmer, comet sweep, neon flicker,
slow ripple, Aurora Drift, Starlight Sparkle, Scanning Beam, Floating Embers,
Prism Spectrum, Orbital Wave, and Random mix (automatically selects a different
animation every minute). Focus transitions can be adjusted with **Focus transition
duration**. Dual-color corner junctions use broad feathered blending for a diffuse,
smoke-like transition across all glow styles.

The glow is drawn in a separate click-through overlay and does not activate
or intercept clicks intended for the active window. During window movement,
location events reposition the cached overlay directly instead of rebuilding
the glow bitmap on every movement event.

## Notes
- Minimized windows are skipped. Maximized windows can be enabled or disabled in settings; when enabled, the glow is restricted to the bottom edge to avoid title-bar and top-corner artifacts.
- Some elevated, protected, exclusive-fullscreen, or unusual windows may not
  be trackable in every configuration.
- Color picker and slider presentation requires Windhawk 2.0; compatibility
  markers keep the settings block valid on Windhawk 1.x, where these appear
  as ordinary editable fields.

---

# Shine On Me - Window Glow (Türkçe)

Etkin pencerenin çevresine; yuvarlatılmış köşeleri takip eden, iki renkli kenarlara,
geniş ve dağınık sis benzeri renk geçişlerine, manuel HEX renk girişine ve isteğe
bağlı animasyonlara sahip, özelleştirilebilir bir ışık efekti ekler.

## Renkler

Sol ve alt kenarlar için **Ana renk** seçeneğini, üst ve sağ kenarlar için hemen
altındaki **İkinci renk** seçeneğini kullanın. Her iki menüde de aynı hazır renk
paleti bulunur. Çerçevenin tamamında tek renk kullanmak için iki menüde de aynı
rengi seçin. Özel renk kullanmak için ilgili menüden **Özel HEX rengi** seçin;
manuel HEX giriş alanları ayarların en altında bulunur.

## Efektler

Soft, Balanced veya Neon Edge stillerinden birini seçin. Yoğunluk, efekt boyutu,
yumuşaklık, opaklık ve köşe yarıçapını ayarlayın. Animasyon seçenekleri arasında
nefes alma efekti, iki renkli akış, renk döngüsü, gökkuşağı çevresi, gökkuşağı
dalgası, kalp atışı, parıltı, kayan ışık, neon titremesi, yavaş dalgalanma,
Kutup Işıkları, Yıldız Parıltısı, Tarama Işını, Uçuşan Korlar, Prizma Tayfı,
Yörünge Dalgası ve Random mix bulunur. Random mix, her dakika otomatik olarak
farklı bir animasyon seçer. Odak geçişi süresi ayrıca ayarlanabilir. Çift renkli köşe birleşimlerinde, tüm glow stillerinde geniş ve yumuşak
renk karışımı kullanılır.

Efekt, ayrı ve tıklamaları geçiren bir katmanda çizilir; etkin pencereyi
etkinleştirmez ve pencereye gönderilen tıklamaları engellemez. Pencere taşınırken
her hareket olayında ışık bitmap'ini yeniden oluşturmak yerine, önbelleğe alınmış
katmanın konumu doğrudan güncellenir.

## Notlar

- Simge durumuna küçültülmüş pencereler atlanır. Büyütülmüş pencerelerde efektin
  gösterilmesi ayarlardan açılıp kapatılabilir. Açık olduğunda başlık çubuğu ve
  üst köşe sorunlarını önlemek için efekt yalnızca alt kenarda gösterilir.
- Yönetici yetkisi gerektiren, korumalı, özel tam ekran veya alışılmadık bazı
  pencereler her yapılandırmada izlenemeyebilir.
- Renk seçici ve kaydırıcı görünümü Windhawk 2.0 gerektirir. Windhawk 1.x
  sürümlerinde uyumluluk işaretleri sayesinde ayarlar normal düzenlenebilir
  alanlar olarak görüntülenir.
*/
// ==/WindhawkModReadme==

#define NOMINMAX
#include <windows.h>
#include <shellapi.h>
#include <dwmapi.h>
#include <shellscalingapi.h>

// DWMWA_EXTENDED_FRAME_BOUNDS is missing from some older MinGW headers.
#ifndef DWMWA_EXTENDED_FRAME_BOUNDS
#define DWMWA_EXTENDED_FRAME_BOUNDS ((DWORD)9)
#endif
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cwchar>
#include <vector>

static constexpr wchar_t kWindowClass[] = L"WindhawkWindowGlowOverlay_01";
static constexpr UINT_PTR kUpdateTimer = 1;
static HWINEVENTHOOK g_locationHook = nullptr;
static HWINEVENTHOOK g_moveSizeHook = nullptr;
static HWINEVENTHOOK g_foregroundHook = nullptr;
static HWINEVENTHOOK g_showHook = nullptr;
static UINT g_updateIntervalMs = 16;
static int g_glowExtent = 24;
static int g_baseGlowExtent = 24;
static UINT g_lastDpi = 0;

using GetDpiForWindowFn = UINT(WINAPI*)(HWND);

static UINT GetWindowDpiCompat(HWND hwnd) {
    static auto getDpiForWindow = reinterpret_cast<GetDpiForWindowFn>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow"));

    if (!getDpiForWindow)
        return 96;

    UINT dpi = getDpiForWindow(hwnd);
    return dpi != 0 ? dpi : 96;
}

using GetDpiForMonitorFn = HRESULT(WINAPI*)(
    HMONITOR, MONITOR_DPI_TYPE, UINT*, UINT*);

static UINT GetMonitorDpiCompat(HWND hwnd) {
    static HMODULE shcoreModule = LoadLibraryW(L"shcore.dll");
    static auto getDpiForMonitor = shcoreModule
        ? reinterpret_cast<GetDpiForMonitorFn>(
              GetProcAddress(shcoreModule, "GetDpiForMonitor"))
        : nullptr;

    HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    UINT dpiX = 96;
    UINT dpiY = 96;
    if (monitor && getDpiForMonitor &&
        SUCCEEDED(getDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpiX, &dpiY)) &&
        dpiX != 0) {
        return dpiX;
    }

    // Compatibility fallback for systems where the monitor-DPI API is absent.
    return GetWindowDpiCompat(hwnd);
}
static float g_cornerRadius = 8.0f;
static float g_baseCornerRadius = 8.0f;
static int g_intensity = 100;
static int g_glowStyle = 2; // 0 = soft, 1 = balanced, 2 = neon
static int g_softness = 7;
static int g_opacity = 100;
static int g_animationMode = 1; // 0 = off; 1-16 are animated modes
static bool g_randomAnimation = false;
static ULONGLONG g_nextRandomAnimationChange = 0;
static uint32_t g_randomState = 0x6D2B79F5u;
static int g_animationSpeed = 50;
static float g_currentAnimationPhase = 0.0f;
static int g_lastPaintedAnimationMode = -1;
static bool g_dualColor = false;
static bool g_showWhenMaximized = true;
static bool g_lastWasMaximized = false;
static BYTE g_red = 0, g_green = 190, g_blue = 255;
static BYTE g_red2 = 255, g_green2 = 0, g_blue2 = 212;



static HANDLE g_thread = nullptr;
static DWORD g_threadId = 0;
static HANDLE g_threadReadyEvent = nullptr;
static BOOL g_threadStartSucceeded = FALSE;
static HWND g_overlay = nullptr; // Owned and accessed only by the overlay thread.
static HWND g_lastTarget = nullptr;
static HWND g_dragTarget = nullptr;
// One-shot target supplied by EVENT_SYSTEM_FOREGROUND. The WinEvent callback's
// HWND is authoritative; GetForegroundWindow() can still return the old window
// while the out-of-context event is being dispatched.
static HWND g_eventFocusTarget = nullptr;
static RECT g_lastRect{};
static bool g_hasLastRect = false;
static bool g_isShown = false;
static bool g_isMovingOrSizing = false;
static HWINEVENTHOOK g_minimizeHook = nullptr;
struct RestoreTransition {
    HWND window;
    bool awaitingRestore;
    ULONGLONG showAt;
};
static std::vector<RestoreTransition> g_restoreTransitions;
static ULONGLONG g_focusFadeStart = 0;
static float g_focusFadeFrom = 1.0f;
static float g_focusFadeTo = 1.0f;
static HWND g_pendingFocusTarget = nullptr;
static UINT g_focusFadeDurationMs = 150;
// A maximize/restore transition changes both the window bounds and the frame
// geometry. Wait for the restored bounds to settle before showing the overlay.
static HWND g_pendingGeometryTarget = nullptr;
static RECT g_pendingGeometryRect{};
static unsigned g_pendingGeometryStableCount = 0;

// Reuse the layered-window DIB between animation frames. The overlay thread is
// the sole owner of these GDI objects, so no cross-thread synchronization is
// required. The bitmap is recreated only when the target dimensions change.
static HDC g_cachedMemoryDc = nullptr;
static HBITMAP g_cachedBitmap = nullptr;
static HGDIOBJ g_cachedOldBitmap = nullptr;
static uint32_t* g_cachedPixels = nullptr;
static int g_cachedBitmapWidth = 0;
static int g_cachedBitmapHeight = 0;

static void DestroyBitmapCache() {
    if (g_cachedMemoryDc && g_cachedOldBitmap)
        SelectObject(g_cachedMemoryDc, g_cachedOldBitmap);
    if (g_cachedBitmap)
        DeleteObject(g_cachedBitmap);
    if (g_cachedMemoryDc)
        DeleteDC(g_cachedMemoryDc);
    g_cachedMemoryDc = nullptr;
    g_cachedBitmap = nullptr;
    g_cachedOldBitmap = nullptr;
    g_cachedPixels = nullptr;
    g_cachedBitmapWidth = 0;
    g_cachedBitmapHeight = 0;
}

static bool EnsureBitmapCache(int width, int height) {
    if (g_cachedMemoryDc && g_cachedBitmap && g_cachedPixels &&
        g_cachedBitmapWidth == width && g_cachedBitmapHeight == height) {
        return true;
    }

    DestroyBitmapCache();
    HDC screenDc = GetDC(nullptr);
    if (!screenDc)
        return false;

    HDC memoryDc = CreateCompatibleDC(screenDc);
    if (!memoryDc) {
        ReleaseDC(nullptr, screenDc);
        return false;
    }

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = width;
    bmi.bmiHeader.biHeight = -height;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(screenDc, &bmi, DIB_RGB_COLORS,
                                      &bits, nullptr, 0);
    ReleaseDC(nullptr, screenDc);
    if (!bitmap || !bits) {
        if (bitmap)
            DeleteObject(bitmap);
        DeleteDC(memoryDc);
        return false;
    }

    HGDIOBJ oldBitmap = SelectObject(memoryDc, bitmap);
    if (!oldBitmap || oldBitmap == HGDI_ERROR) {
        DeleteObject(bitmap);
        DeleteDC(memoryDc);
        return false;
    }

    g_cachedMemoryDc = memoryDc;
    g_cachedBitmap = bitmap;
    g_cachedOldBitmap = oldBitmap;
    g_cachedPixels = static_cast<uint32_t*>(bits);
    std::fill(g_cachedPixels,
              g_cachedPixels + static_cast<size_t>(width) * height, 0u);
    g_cachedBitmapWidth = width;
    g_cachedBitmapHeight = height;
    return true;
}

// Cache geometry-dependent pixel data separately from the animated colors.
// Only pixels inside the glow band are stored, keeping memory proportional to
// the window perimeter rather than the full window area.
struct GlowPixelGeometry {
    uint32_t pixelIndex;
    float distance;
    float distanceAlpha;
    float mainWeight;
    float along;
    float sin2, cos2;
    float sin3, cos3;
    float sin5, cos5;
    float sin7, cos7;
    float sin18, cos18;
};

static float CalculateGlowDistanceAlpha(float distance) {
    if (distance < 0.0f || distance >= static_cast<float>(g_glowExtent))
        return 0.0f;

    const float fade = static_cast<float>(std::max(1, g_softness));
    float haze = 0.0f;
    float rim = 0.0f;
    if (g_glowStyle == 0) {
        haze = 112.0f * expf(-distance / (fade * 1.45f));
    } else if (g_glowStyle == 2) {
        haze = 58.0f * expf(-distance / (fade * 0.9f));
        const float rimWidth = std::max(1.0f, fade * 0.38f);
        rim = distance < rimWidth
                  ? 210.0f * (1.0f - distance / rimWidth)
                  : 0.0f;
    } else {
        haze = 78.0f * expf(-distance / (fade * 1.15f));
        const float rimWidth = std::max(1.0f, fade * 0.26f);
        rim = distance < rimWidth
                  ? 150.0f * (1.0f - distance / rimWidth)
                  : 0.0f;
    }

    const float edgeStart = static_cast<float>(g_glowExtent) * 0.16f;
    const float edgeT = std::clamp(
        (distance - edgeStart) /
            std::max(1.0f, static_cast<float>(g_glowExtent) - edgeStart),
        0.0f, 1.0f);
    const float smoothFade = edgeT * edgeT * edgeT *
        (edgeT * (edgeT * 6.0f - 15.0f) + 10.0f);
    const float edgeEnvelope = (1.0f - smoothFade) * (1.0f - smoothFade);
    return std::max(haze, rim) * edgeEnvelope;
}

static std::vector<GlowPixelGeometry> g_glowGeometry;
static bool g_glowGeometryValid = false;
static int g_geometryWidth = 0;
static int g_geometryHeight = 0;
static int g_geometryTargetWidth = 0;
static int g_geometryTargetHeight = 0;
static int g_geometryGlowExtent = 0;
static int g_geometrySoftness = 0;
static int g_geometryGlowStyle = -1;
static float g_geometryCornerRadius = 0.0f;
static bool g_geometryBottomOnly = false;
static bool g_geometryDualColor = false;
static float g_geometryPerimeter = 0.0f;

static void DestroyGlowGeometryCache() {
    g_glowGeometry.clear();
    g_glowGeometry.shrink_to_fit();
    g_glowGeometryValid = false;
    g_geometryWidth = 0;
    g_geometryHeight = 0;
    g_geometryTargetWidth = 0;
    g_geometryTargetHeight = 0;
    g_geometryGlowExtent = 0;
    g_geometrySoftness = 0;
    g_geometryGlowStyle = -1;
    g_geometryCornerRadius = 0.0f;
    g_geometryBottomOnly = false;
    g_geometryDualColor = false;
    g_geometryPerimeter = 0.0f;
}

static bool EnsureGlowGeometryCache(int width, int height,
                                    int targetWidth, int targetHeight,
                                    bool bottomOnly) {
    const float halfW = targetWidth * 0.5f;
    const float halfH = targetHeight * 0.5f;
    const float radius = std::min(g_cornerRadius, std::min(halfW, halfH));
    const bool dualColor = g_dualColor && !bottomOnly;

    if (g_glowGeometryValid && g_geometryWidth == width &&
        g_geometryHeight == height &&
        g_geometryTargetWidth == targetWidth &&
        g_geometryTargetHeight == targetHeight &&
        g_geometryGlowExtent == g_glowExtent &&
        g_geometrySoftness == g_softness &&
        g_geometryGlowStyle == g_glowStyle &&
        g_geometryCornerRadius == radius &&
        g_geometryBottomOnly == bottomOnly &&
        g_geometryDualColor == dualColor) {
        return true;
    }

    // If only the geometry settings changed, clear the old band rather than
    // clearing the full DIB. The window interior is already transparent.
    if (g_glowGeometryValid && g_cachedPixels &&
        g_geometryWidth == width && g_geometryHeight == height &&
        g_cachedBitmapWidth == width && g_cachedBitmapHeight == height) {
        const size_t pixelCount = static_cast<size_t>(width) * height;
        for (const GlowPixelGeometry& oldPixel : g_glowGeometry) {
            if (oldPixel.pixelIndex < pixelCount)
                g_cachedPixels[oldPixel.pixelIndex] = 0;
        }
    }

    std::vector<GlowPixelGeometry> geometry;
    const float w = static_cast<float>(targetWidth);
    const float h = static_cast<float>(targetHeight);
    const float r = std::min(radius, std::min(w * 0.5f, h * 0.5f));
    const float sigma = std::max(
        18.0f, std::max(static_cast<float>(g_glowExtent) * 1.35f,
                        static_cast<float>(g_softness) * 4.0f));
    const float invTwoSigmaSq = 0.5f / (sigma * sigma);
    const float perimeter = bottomOnly ? w : 2.0f * (w + h);

    auto pointSegmentDistance = [](float x, float y,
                                   float x1, float y1,
                                   float x2, float y2) {
        const float vx = x2 - x1;
        const float vy = y2 - y1;
        const float lengthSq = vx * vx + vy * vy;
        const float t = lengthSq > 0.001f
            ? std::clamp(((x - x1) * vx + (y - y1) * vy) /
                         lengthSq, 0.0f, 1.0f)
            : 0.0f;
        const float dx = x - (x1 + t * vx);
        const float dy = y - (y1 + t * vy);
        return sqrtf(dx * dx + dy * dy);
    };

    // The glow occupies a narrow band around the window. Reserve a conservative
    // perimeter-based estimate, but let vector grow if a rounded corner needs it.
    const size_t reserveCount = static_cast<size_t>(std::max(0, 2 * g_glowExtent)) *
        static_cast<size_t>(std::max(0, 2 * (targetWidth + targetHeight) +
                                      8 * g_glowExtent));
    if (reserveCount <= 8u * 1024u * 1024u)
        geometry.reserve(reserveCount);

    // Iterate only the narrow perimeter band. Scanning the entire window
    // surface here made focus changes expensive for large windows, even though
    // almost all interior pixels are discarded immediately.
    const int firstY = bottomOnly ? targetHeight : 0;
    const int lastY = bottomOnly ? targetHeight + g_glowExtent : height;
    for (int y = firstY; y < lastY; ++y) {
        const bool horizontalBand = bottomOnly ||
            y < g_glowExtent || y >= g_glowExtent + targetHeight;
        for (int segment = 0; segment < 2; ++segment) {
            const int xStart = segment == 0
                ? 0
                : (horizontalBand ? width : g_glowExtent + targetWidth);
            const int xEnd = segment == 0
                ? (horizontalBand ? width : g_glowExtent)
                : width;
            for (int x = xStart; x < xEnd; ++x) {
            const float px = static_cast<float>(x - g_glowExtent) + 0.5f;
            const float py = static_cast<float>(y - g_glowExtent) + 0.5f;
            float sd = 0.0f;
            if (bottomOnly) {
                const float innerBand = static_cast<float>(g_glowExtent);
                if (px < 0.0f || px >= w ||
                    py < h - innerBand || py >= h)
                    continue;
                sd = h - py;
            } else {
                const float qx = fabsf(px - halfW) - (halfW - radius);
                const float qy = fabsf(py - halfH) - (halfH - radius);
                const float ox = std::max(qx, 0.0f);
                const float oy = std::max(qy, 0.0f);
                sd = sqrtf(ox * ox + oy * oy) +
                     std::min(std::max(qx, qy), 0.0f) - radius;
                // Account for partial pixel coverage at the rounded contour.
                // A hard center-point cutoff makes the glow edge look squared or
                // clipped at small-radius corners on high-DPI window frames.
                if (sd < -0.5f)
                    continue;
            }
            if (sd >= static_cast<float>(g_glowExtent))
                continue;

            float edgeCoverage = 1.0f;
            if (!bottomOnly) {
                const float coverageT = std::clamp(sd + 0.5f, 0.0f, 1.0f);
                edgeCoverage = coverageT * coverageT *
                    (3.0f - 2.0f * coverageT);
            }
            const float distanceAlpha =
                CalculateGlowDistanceAlpha(std::max(0.0f, sd)) * edgeCoverage;
            float mainWeight = 0.0f;
            float along = 0.0f;
            if (dualColor) {
                const float dTop = pointSegmentDistance(px, py, r, 0.0f, w - r, 0.0f);
                const float dRight = pointSegmentDistance(px, py, w, r, w, h - r);
                const float dBottom = pointSegmentDistance(px, py, w - r, h, r, h);
                const float dLeft = pointSegmentDistance(px, py, 0.0f, h - r, 0.0f, r);

                const float wt = expf(-(dTop * dTop) * invTwoSigmaSq);
                const float wr = expf(-(dRight * dRight) * invTwoSigmaSq);
                const float wb = expf(-(dBottom * dBottom) * invTwoSigmaSq);
                const float wl = expf(-(dLeft * dLeft) * invTwoSigmaSq);
                const float totalWeight = std::max(0.0001f, wt + wr + wb + wl);
                mainWeight = (wl + wb) / totalWeight;

                const float cloud =
                    0.55f * sinf((px + py) * 0.010f + sinf((px - py) * 0.004f)) +
                    0.30f * sinf(px * 0.006f - py * 0.008f + 1.7f) +
                    0.15f * sinf((px + py) * 0.003f + 3.1f);
                mainWeight = std::clamp(mainWeight + 0.035f * cloud, 0.0f, 1.0f);

                const float sTop = std::clamp(px, r, w - r);
                const float sRight = w + std::clamp(py, r, h - r);
                const float sBottom = w + h + (w - std::clamp(px, r, w - r));
                const float sLeft = 2.0f * w + h + (h - std::clamp(py, r, h - r));
                const float angles[4] = {
                    sTop / perimeter * 6.28318530718f,
                    sRight / perimeter * 6.28318530718f,
                    sBottom / perimeter * 6.28318530718f,
                    sLeft / perimeter * 6.28318530718f
                };
                const float weights[4] = {wt, wr, wb, wl};
                float sumSin = 0.0f;
                float sumCos = 0.0f;
                for (int i = 0; i < 4; ++i) {
                    sumSin += sinf(angles[i]) * weights[i];
                    sumCos += cosf(angles[i]) * weights[i];
                }
                float angle = atan2f(sumSin, sumCos);
                if (angle < 0.0f)
                    angle += 6.28318530718f;
                along = angle / 6.28318530718f * perimeter;
            } else if (bottomOnly) {
                // A maximized window exposes only its bottom edge; treat it as
                // a closed one-dimensional path so spatial effects remain visible.
                along = std::clamp(px, 0.0f, w);
            }

            const float angle = along / std::max(1.0f, perimeter) *
                                6.28318530718f;
            const size_t pixelIndex = static_cast<size_t>(y) * width + x;
            geometry.push_back({
                static_cast<uint32_t>(pixelIndex), sd, distanceAlpha,
                mainWeight, along,
                sinf(angle * 2.0f), cosf(angle * 2.0f),
                sinf(angle * 3.0f), cosf(angle * 3.0f),
                sinf(angle * 5.0f), cosf(angle * 5.0f),
                sinf(angle * 7.0f), cosf(angle * 7.0f),
                sinf(angle * 18.0f), cosf(angle * 18.0f)
            });
            }
        }
    }

    g_glowGeometry.swap(geometry);
    g_geometryWidth = width;
    g_geometryHeight = height;
    g_geometryTargetWidth = targetWidth;
    g_geometryTargetHeight = targetHeight;
    g_geometryGlowExtent = g_glowExtent;
    g_geometrySoftness = g_softness;
    g_geometryGlowStyle = g_glowStyle;
    g_geometryCornerRadius = radius;
    g_geometryBottomOnly = bottomOnly;
    g_geometryDualColor = dualColor;
    g_geometryPerimeter = perimeter;
    g_glowGeometryValid = true;
    return true;
}

static bool ParseHexColor(PCWSTR text, BYTE* red, BYTE* green, BYTE* blue) {
    if (!text) return false;
    if (*text == L'#') ++text;
    if (wcslen(text) != 6) return false;
    wchar_t* end = nullptr;
    unsigned long value = wcstoul(text, &end, 16);
    if (!end || *end != L'\0') return false;
    *red = static_cast<BYTE>((value >> 16) & 0xFF);
    *green = static_cast<BYTE>((value >> 8) & 0xFF);
    *blue = static_cast<BYTE>(value & 0xFF);
    return true;
}

static void SetPalette(PCWSTR preset, bool secondary) {
    struct Palette { PCWSTR name; BYTE r1,g1,b1,r2,g2,b2; };
    static const Palette palettes[] = {
        {L"cyan",0,220,255,0,220,255}, {L"ice",90,220,255,180,245,255},
        {L"blue",0,100,255,0,100,255}, {L"royalBlue",45,75,255,45,75,255},
        {L"ultraBlue",35,35,255,35,35,255}, {L"sapphire",15,90,210,15,90,210},
        {L"indigo",75,45,190,75,45,190}, {L"violet",120,45,255,120,45,255},
        {L"purple",180,0,255,180,0,255}, {L"orchid",218,80,235,218,80,235},
        {L"magenta",255,0,210,255,0,210}, {L"pink",255,35,145,255,35,145},
        {L"rose",255,70,125,255,70,125}, {L"crimson",220,20,60,220,20,60},
        {L"red",255,25,55,255,25,55}, {L"coral",255,105,85,255,105,85},
        {L"orange",255,90,0,255,90,0}, {L"amber",255,165,0,255,165,0},
        {L"gold",255,205,35,255,205,35}, {L"yellow",255,235,0,255,235,0},
        {L"lime",160,255,0,160,255,0}, {L"chartreuse",190,255,0,190,255,0},
        {L"green",0,255,90,0,255,90}, {L"emerald",0,190,110,0,190,110},
        {L"mint",80,255,190,80,255,190}, {L"turquoise",0,230,190,0,230,190},
        {L"teal",0,150,145,0,150,145}, {L"aqua",0,255,220,0,255,220},
        {L"white",210,245,255,210,245,255}, {L"iceLavender",195,190,255,195,190,255},
        {L"synthwave",145,35,255,255,20,170}, {L"cyberpunk",0,225,255,255,0,190},
        {L"aurora",0,255,130,0,190,220}, {L"sunset",255,100,0,255,20,140},
        {L"ocean",0,120,210,0,230,210}, {L"fire",255,35,0,255,180,0},
        {L"cottonCandy",255,120,210,120,210,255}, {L"toxic",130,255,0,0,255,90},
        {L"plasma",255,0,130,90,0,255}, {L"midnight",35,45,125,0,190,255},
        {L"vaporwave",80,220,255,255,100,220},
    };
    for (const auto& p : palettes) {
        if (preset && !wcscmp(preset,p.name)) {
            if (secondary) { g_red2=p.r2; g_green2=p.g2; g_blue2=p.b2; }
            else { g_red=p.r1; g_green=p.g1; g_blue=p.b1; }
            return;
        }
    }
}

static void LoadSettings() {
    g_lastPaintedAnimationMode = -1;
    // Both edge colors are always active. For a single-color frame, the user
    // selects the same preset (or HEX value) in both color settings.
    g_dualColor = true;

    PCWSTR mainPreset = Wh_GetStringSetting(L"ColorPreset");
    if (wcscmp(mainPreset, L"custom")) {
        SetPalette(mainPreset, false);
    } else {
        PCWSTR customColor = Wh_GetStringSetting(L"CustomColor");
        ParseHexColor(customColor, &g_red, &g_green, &g_blue);
        Wh_FreeStringSetting(customColor);
    }
    Wh_FreeStringSetting(mainPreset);

    PCWSTR secondaryPreset = Wh_GetStringSetting(L"SecondaryPreset");
    if (wcscmp(secondaryPreset, L"custom")) {
        SetPalette(secondaryPreset, true);
    } else {
        PCWSTR customColor = Wh_GetStringSetting(L"SecondaryColor");
        ParseHexColor(customColor, &g_red2, &g_green2, &g_blue2);
        Wh_FreeStringSetting(customColor);
    }
    Wh_FreeStringSetting(secondaryPreset);

    PCWSTR style=Wh_GetStringSetting(L"GlowStyle");
    g_glowStyle=2;
    if (style) {
        if (!wcscmp(style,L"soft")) g_glowStyle=0;
        else if (!wcscmp(style,L"balanced")) g_glowStyle=1;
        Wh_FreeStringSetting(style);
    }
    PCWSTR animation=Wh_GetStringSetting(L"AnimationMode");
    g_animationMode=1;
    g_randomAnimation=false;
    if (animation) {
        if (!wcscmp(animation,L"off")) g_animationMode=0;
        else if (!wcscmp(animation,L"random")) { g_randomAnimation=true; g_animationMode=1; }
        else if (!wcscmp(animation,L"flow")) g_animationMode=2;
        else if (!wcscmp(animation,L"colorCycle")) g_animationMode=3;
        else if (!wcscmp(animation,L"rainbow")) g_animationMode=4;
        else if (!wcscmp(animation,L"wave")) g_animationMode=5;
        else if (!wcscmp(animation,L"heartbeat")) g_animationMode=6;
        else if (!wcscmp(animation,L"shimmer")) g_animationMode=7;
        else if (!wcscmp(animation,L"comet")) g_animationMode=8;
        else if (!wcscmp(animation,L"flicker")) g_animationMode=9;
        else if (!wcscmp(animation,L"ripple")) g_animationMode=10;
        else if (!wcscmp(animation,L"aurora")) g_animationMode=11;
        else if (!wcscmp(animation,L"sparkle")) g_animationMode=12;
        else if (!wcscmp(animation,L"scan")) g_animationMode=13;
        else if (!wcscmp(animation,L"ember")) g_animationMode=14;
        else if (!wcscmp(animation,L"prism")) g_animationMode=15;
        else if (!wcscmp(animation,L"orbit")) g_animationMode=16;
        Wh_FreeStringSetting(animation);
    }
    g_animationSpeed=std::clamp(Wh_GetIntSetting(L"AnimationSpeed"),10,100);
    g_focusFadeDurationMs=static_cast<UINT>(std::clamp(Wh_GetIntSetting(L"FocusFadeDuration"),0,500));
    g_intensity=std::clamp(Wh_GetIntSetting(L"Intensity"),0,200);
    g_baseGlowExtent=std::clamp(Wh_GetIntSetting(L"GlowSize"),8,60);
    g_softness=std::clamp(Wh_GetIntSetting(L"Softness"),2,20);
    g_opacity=std::clamp(Wh_GetIntSetting(L"Opacity"),10,100);
    g_baseCornerRadius=static_cast<float>(std::clamp(Wh_GetIntSetting(L"CornerRadius"),0,32));
    g_updateIntervalMs=static_cast<UINT>(std::clamp(Wh_GetIntSetting(L"UpdateInterval"),16,100));
    g_showWhenMaximized = Wh_GetIntSetting(L"ShowWhenMaximized") != 0;
    g_lastDpi = 0;
}

static float FocusFadeFactor() {
    if (g_focusFadeDurationMs == 0 || g_focusFadeStart == 0)
        return 1.0f;

    const ULONGLONG elapsed = GetTickCount64() - g_focusFadeStart;
    if (elapsed >= g_focusFadeDurationMs) {
        const float result = g_focusFadeTo;
        g_focusFadeStart = 0;
        g_focusFadeFrom = result;
        return result;
    }

    const float progress = static_cast<float>(elapsed) /
                          static_cast<float>(g_focusFadeDurationMs);
    return g_focusFadeFrom + (g_focusFadeTo - g_focusFadeFrom) * progress;
}

static bool IsFocusFadeActive() {
    return g_focusFadeStart != 0 && g_focusFadeDurationMs != 0 &&
           GetTickCount64() - g_focusFadeStart < g_focusFadeDurationMs;
}

static void StartFocusFade(float from, float to) {
    if (g_focusFadeDurationMs == 0) {
        g_focusFadeStart = 0;
        g_focusFadeFrom = 1.0f;
        g_focusFadeTo = 1.0f;
        return;
    }

    g_focusFadeFrom = std::clamp(from, 0.0f, 1.0f);
    g_focusFadeTo = std::clamp(to, 0.0f, 1.0f);
    g_focusFadeStart = GetTickCount64();
    if (g_overlay)
        SetTimer(g_overlay, kUpdateTimer, 16, nullptr);
}

static bool UpdateFocusFadeAlpha() {
    if (!g_overlay || !g_isShown || g_animationMode != 0)
        return false;

    const BYTE alpha = static_cast<BYTE>(
        std::clamp(FocusFadeFactor() * 255.0f, 0.0f, 255.0f));
    BLENDFUNCTION blend{AC_SRC_OVER, 0, alpha, AC_SRC_ALPHA};
    // Update the existing layered surface using the supplied blend alpha.
    return UpdateLayeredWindow(g_overlay, nullptr, nullptr, nullptr,
                               nullptr, nullptr, 0, &blend, ULW_ALPHA) != FALSE;
}

static void UpdateTimerCadence() {
    if (!g_overlay)
        return;

    const UINT interval = IsFocusFadeActive()
        ? 16u
        : (g_animationMode == 0 ? g_updateIntervalMs
                                : std::min(g_updateIntervalMs, 16u));
    SetTimer(g_overlay, kUpdateTimer, interval, nullptr);
}

static void HideOverlay() {
    g_eventFocusTarget = nullptr;
    g_pendingFocusTarget = nullptr;
    g_focusFadeStart = 0;
    g_focusFadeFrom = 1.0f;
    g_focusFadeTo = 1.0f;
    // Any hidden overlay must be repainted before it can be shown again.
    g_hasLastRect = false;
    if (g_overlay && g_isShown) {
        ShowWindow(g_overlay, SW_HIDE);
        g_isShown = false;
    }
    g_lastTarget = nullptr;
    g_hasLastRect = false;
    g_lastWasMaximized = false;
    g_pendingGeometryTarget = nullptr;
    g_pendingGeometryStableCount = 0;
    g_isMovingOrSizing = false;
    g_dragTarget = nullptr;
}

static bool IsExcludedWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd) || !IsWindowVisible(hwnd) || IsIconic(hwnd))
        return true;

    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if ((style & WS_CHILD) || (exStyle & WS_EX_TOOLWINDOW))
        return true;

    wchar_t className[128]{};
    if (GetClassNameW(hwnd, className, ARRAYSIZE(className))) {
        // Native popup menus and common Windows shell surfaces are not app windows.
        static const PCWSTR excludedClasses[] = {
            L"#32768", L"Progman", L"WorkerW", L"Shell_TrayWnd",
            L"Shell_SecondaryTrayWnd", L"NotifyIconOverflowWindow",
            L"TopLevelWindowForOverflowXamlIsland", L"TaskListThumbnailWnd",
            L"TaskSwitcherWnd", L"MultitaskingViewFrame", L"DV2ControlHost",
            L"Windows.UI.Core.CoreWindow", L"XamlExplorerHostIslandWindow"
        };
        for (PCWSTR excluded : excludedClasses) {
            if (!wcscmp(className, excluded))
                return true;
        }
    }
    return false;
}

static void UpdateGlow();
static bool GetWindowBounds(HWND hwnd, RECT* rect);

static bool IsMenuTracking() {
    GUITHREADINFO info{};
    info.cbSize = sizeof(info);
    // Thread ID zero asks Windows for the foreground thread's GUI state.
    return GetGUIThreadInfo(0, &info) && info.hwndMenuOwner != nullptr;
}

static void CALLBACK WindowEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd,
                                     LONG idObject, LONG idChild, DWORD, DWORD) {
    if (!hwnd || idObject != OBJID_WINDOW || idChild != CHILDID_SELF)
        return;

    HWND eventRoot = GetAncestor(hwnd, GA_ROOT);
    if (!eventRoot) return;
    if (event == EVENT_SYSTEM_MINIMIZESTART) {
        auto restore = std::find_if(
            g_restoreTransitions.begin(), g_restoreTransitions.end(),
            [eventRoot](const RestoreTransition& item) {
                return item.window == eventRoot;
            });
        if (restore == g_restoreTransitions.end()) {
            g_restoreTransitions.push_back({eventRoot, true, 0});
        } else {
            restore->awaitingRestore = true;
            restore->showAt = 0;
        }

        if (eventRoot == g_lastTarget)
            HideOverlay();
        return;
    }

    if (event == EVENT_SYSTEM_MINIMIZEEND) {
        auto restore = std::find_if(
            g_restoreTransitions.begin(), g_restoreTransitions.end(),
            [eventRoot](const RestoreTransition& item) {
                return item.window == eventRoot;
            });
        if (restore != g_restoreTransitions.end()) {
            ANIMATIONINFO animationInfo{};
            animationInfo.cbSize = sizeof(animationInfo);
            const bool minimizeAnimationsEnabled =
                SystemParametersInfoW(SPI_GETANIMATION, sizeof(animationInfo),
                                      &animationInfo, 0) &&
                animationInfo.iMinAnimate != 0;
            restore->awaitingRestore = false;
            restore->showAt = GetTickCount64() +
                (minimizeAnimationsEnabled ? 250ULL : 0ULL);
            UpdateGlow();
        }
        return;
    }
    if (IsExcludedWindow(eventRoot))
        return;

    // Move/size notifications identify the actual HWND being manipulated.
    // Do not require it to equal GetForegroundWindow(): shell-owned and some
    // native Windows surfaces can report a different foreground root.
    if (event == EVENT_SYSTEM_MOVESIZESTART) {
        g_dragTarget = eventRoot;
        g_isMovingOrSizing = true;
        g_lastTarget = eventRoot;
        UpdateGlow();
        return;
    }
    if (event == EVENT_SYSTEM_MOVESIZEEND) {
        g_isMovingOrSizing = false;
        g_dragTarget = nullptr;
        UpdateGlow();
        return;
    }

    // For foreground notifications, use the HWND carried by the event rather
    // than re-checking GetForegroundWindow(). Out-of-context WinEvent callbacks
    // can run before that API reflects the newly activated window; rejecting
    // the event here leaves the old overlay hidden until the polling fallback.
    if (event == EVENT_SYSTEM_FOREGROUND) {
        if (eventRoot != g_lastTarget) {
            HideOverlay();
            StartFocusFade(0.0f, 1.0f);
        }
        g_eventFocusTarget = eventRoot;
        UpdateGlow();
        return;
    }

    HWND foreground = GetForegroundWindow();
    if (!foreground)
        return;
    HWND foregroundRoot = GetAncestor(foreground, GA_ROOT);
    if (!foregroundRoot || (eventRoot != foregroundRoot &&
                            !(g_isMovingOrSizing && eventRoot == g_dragTarget)))
        return;

    // A newly shown foreground window must not wait for the polling timer.
    if (event == EVENT_OBJECT_SHOW) {
        if (eventRoot == foregroundRoot) {
            if (eventRoot != g_lastTarget) {
                HideOverlay();
                StartFocusFade(0.0f, 1.0f);
            }
            UpdateGlow();
        }
        return;
    }

    if (event == EVENT_OBJECT_LOCATIONCHANGE && g_overlay && g_isShown &&
        eventRoot == g_lastTarget) {
        // Moving the layered overlay with SetWindowPos is much cheaper than
        // rebuilding its full per-pixel glow bitmap for every location event.
        // This keeps the cached glow attached to the target during live dragging.
        RECT rect{};
        if (GetWindowBounds(eventRoot, &rect)) {
            const int width = rect.right - rect.left;
            const int height = rect.bottom - rect.top;
            const int oldWidth = g_lastRect.right - g_lastRect.left;
            const int oldHeight = g_lastRect.bottom - g_lastRect.top;
            const bool maximizedNow = IsZoomed(eventRoot) != FALSE;
            if (width == oldWidth && height == oldHeight &&
                maximizedNow == g_lastWasMaximized) {
                // The overlay is already topmost. Avoid repeating a z-order
                // operation for every location event; only move the cached
                // layered window. Keeping its size unchanged avoids needless
                // composition work while the target is being dragged.
                SetWindowPos(g_overlay, nullptr,
                             rect.left - g_glowExtent, rect.top - g_glowExtent,
                             0, 0,
                             SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOSIZE |
                             SWP_NOOWNERZORDER | SWP_NOSENDCHANGING);
                g_lastRect = rect;
                return;
            }
        }
    }

    if (event == EVENT_OBJECT_LOCATIONCHANGE ||
        event == EVENT_SYSTEM_MOVESIZESTART || event == EVENT_SYSTEM_MOVESIZEEND) {
        UpdateGlow();
    }
}

static bool GetWindowBounds(HWND hwnd, RECT* rect) {
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS,
                                        rect, sizeof(*rect)))) {
        return rect->right > rect->left && rect->bottom > rect->top;
    }
    return GetWindowRect(hwnd, rect) && rect->right > rect->left && rect->bottom > rect->top;
}

static bool SameRect(const RECT& a, const RECT& b) {
    return a.left == b.left && a.top == b.top && a.right == b.right && a.bottom == b.bottom;
}

struct TrigPair {
    float sinValue;
    float cosValue;
};

static TrigPair g_mode11Phase{};
static TrigPair g_mode12Phase{};
static TrigPair g_mode13Phase{};
static TrigPair g_mode14Phase{};
static TrigPair g_mode16Phase{};

static float SinAdd(float sinAngle, float cosAngle, const TrigPair& phase) {
    return sinAngle * phase.cosValue + cosAngle * phase.sinValue;
}

static float SinSubtract(float sinAngle, float cosAngle, const TrigPair& phase) {
    return sinAngle * phase.cosValue - cosAngle * phase.sinValue;
}

static float CosSubtract(float sinAngle, float cosAngle, const TrigPair& phase) {
    return cosAngle * phase.cosValue + sinAngle * phase.sinValue;
}

static float AnimationPhase() {
    const float period = 9000.0f - static_cast<float>(g_animationSpeed) * 75.0f;
    return static_cast<float>(GetTickCount64() %
        static_cast<ULONGLONG>(period)) / period * 6.28318530718f;
}

static void HsvToRgb(float hue, BYTE* r, BYTE* g, BYTE* b) {
    hue = hue - floorf(hue);
    const float h = hue * 6.0f;
    const int sector = static_cast<int>(h);
    const float f = h - sector;
    const float q = 1.0f - f;
    float rr=0, gg=0, bb=0;
    switch (sector % 6) {
        case 0: rr=1; gg=f; break;
        case 1: rr=q; gg=1; break;
        case 2: gg=1; bb=f; break;
        case 3: gg=q; bb=1; break;
        case 4: rr=f; bb=1; break;
        default: rr=1; bb=q; break;
    }
    *r=static_cast<BYTE>(rr*255.0f);
    *g=static_cast<BYTE>(gg*255.0f);
    *b=static_cast<BYTE>(bb*255.0f);
}

static bool IsUniformAlphaAnimation() {
    return g_animationMode == 1 || g_animationMode == 6 ||
           g_animationMode == 7 || g_animationMode == 9;
}

static float UniformAnimationPeak() {
    return g_animationMode == 6 ? 1.30f : 1.0f;
}

static float UniformAnimationStrength() {
    const float phase = g_currentAnimationPhase;
    if (g_animationMode == 1) {
        const float wave = 0.5f + 0.5f * sinf(phase);
        return 0.58f + 0.42f * wave;
    }
    if (g_animationMode == 6) {
        const float beat = powf(std::max(0.0f, sinf(phase)), 10.0f);
        return 0.55f + 0.75f * beat;
    }
    if (g_animationMode == 7) {
        return 0.78f + 0.22f *
            (0.5f + 0.5f * sinf(phase * 2.7f));
    }
    if (g_animationMode == 9) {
        const float flicker = 0.5f + 0.5f *
            sinf(phase * 13.0f + sinf(phase * 3.1f));
        return 0.72f + 0.28f * flicker;
    }
    return 1.0f;
}

static BYTE UniformAnimationConstantAlpha() {
    const float peak = UniformAnimationPeak();
    if (peak <= 0.0f)
        return 0;

    const float normalized = std::clamp(
        UniformAnimationStrength() / peak, 0.0f, 1.0f);
    return static_cast<BYTE>(std::clamp(
        static_cast<int>(normalized * 255.0f + 0.5f), 0, 255));
}

static BYTE GlowAlpha(const GlowPixelGeometry& geometry,
                      float animationStrength) {
    if (g_intensity == 0 || geometry.distanceAlpha <= 0.0f)
        return 0;

    float modeStrength = animationStrength;
    if (g_animationMode == 10) {
        modeStrength *= 0.58f + 0.42f * (0.5f + 0.5f *
            sinf(geometry.distance * 0.48f - g_currentAnimationPhase * 1.7f));
    } else if (g_animationMode == 11) {
        const float wave = SinSubtract(geometry.sin3, geometry.cos3,
                                       g_mode11Phase);
        modeStrength *= 0.62f + 0.38f * (0.5f + 0.5f * wave);
    } else if (g_animationMode == 12) {
        const float twinkle = 0.5f + 0.5f *
            SinAdd(geometry.sin18, geometry.cos18, g_mode12Phase);
        const float twinkle2 = twinkle * twinkle;
        const float twinkle4 = twinkle2 * twinkle2;
        const float twinkle8 = twinkle4 * twinkle4;
        modeStrength *= 0.35f + 0.65f * twinkle8;
    } else if (g_animationMode == 13) {
        const float scan = 0.5f + 0.5f *
            CosSubtract(geometry.sin2, geometry.cos2, g_mode13Phase);
        modeStrength *= 0.48f + 0.52f * scan;
    } else if (g_animationMode == 14) {
        const float ember = 0.5f + 0.5f *
            SinAdd(geometry.sin7, geometry.cos7, g_mode14Phase);
        modeStrength *= 0.42f + 0.58f * ember;
    } else if (g_animationMode == 15) {
        const float prism = 0.5f + 0.5f *
            SinSubtract(geometry.sin3, geometry.cos3, g_mode11Phase);
        modeStrength *= 0.72f + 0.28f * prism;
    } else if (g_animationMode == 16) {
        const float orbit = 0.5f + 0.5f *
            SinSubtract(geometry.sin5, geometry.cos5, g_mode16Phase);
        modeStrength *= 0.55f + 0.45f * orbit;
    }

    const float strength =
        (g_intensity / 100.0f) * (g_opacity / 100.0f);
    const float alpha = geometry.distanceAlpha * strength * modeStrength;
    return static_cast<BYTE>(std::clamp(alpha, 0.0f, 255.0f));
}

static bool PaintOverlay(const RECT& target, bool bottomOnly) {
    const int targetWidth = target.right - target.left;
    const int targetHeight = target.bottom - target.top;
    g_currentAnimationPhase = AnimationPhase();
    g_mode11Phase = {sinf(g_currentAnimationPhase), cosf(g_currentAnimationPhase)};
    g_mode12Phase = {sinf(g_currentAnimationPhase * 3.0f), cosf(g_currentAnimationPhase * 3.0f)};
    g_mode13Phase = {sinf(g_currentAnimationPhase * 2.0f), cosf(g_currentAnimationPhase * 2.0f)};
    g_mode14Phase = {sinf(g_currentAnimationPhase * 1.9f), cosf(g_currentAnimationPhase * 1.9f)};
    g_mode16Phase = {sinf(g_currentAnimationPhase * 2.4f), cosf(g_currentAnimationPhase * 2.4f)};
    const int width = targetWidth + 2 * g_glowExtent;
    const int height = targetHeight + 2 * g_glowExtent;
    if (width <= 0 || height <= 0 || width > 8192 || height > 8192)
        return false;

    if (!EnsureBitmapCache(width, height) ||
        !EnsureGlowGeometryCache(width, height, targetWidth, targetHeight,
                                 bottomOnly))
        return false;

    const bool uniformAlphaMode = IsUniformAlphaAnimation();
    const float renderAnimationStrength = uniformAlphaMode
        ? UniformAnimationPeak() : 1.0f;
    const BYTE sourceConstantAlpha = uniformAlphaMode
        ? UniformAnimationConstantAlpha() : 255;

    HDC screenDc = GetDC(nullptr);
    if (!screenDc)
        return false;
    HDC memoryDc = g_cachedMemoryDc;
    auto* pixels = g_cachedPixels;

    const bool dualColor = g_dualColor && !bottomOnly;
    const float perimeter = g_geometryPerimeter;
    const float flow = g_animationMode == 2
        ? 0.5f + 0.5f * sinf(g_currentAnimationPhase) : 0.0f;
    const float head = g_animationMode == 8 && perimeter > 0.0f
        ? fmodf((g_currentAnimationPhase / 6.28318530718f) * perimeter,
                perimeter)
        : 0.0f;

    for (const GlowPixelGeometry& geometry : g_glowGeometry) {
        const BYTE a = GlowAlpha(geometry, renderAnimationStrength);
        if (!a) {
            pixels[geometry.pixelIndex] = 0;
            continue;
        }

        BYTE cr = g_red, cg = g_green, cb = g_blue;
        if (dualColor) {
            float mainWeight = geometry.mainWeight;
            if (g_animationMode == 2) {
                mainWeight = mainWeight * (1.0f - flow) +
                             (1.0f - mainWeight) * flow;
            }

            cr = static_cast<BYTE>(g_red * mainWeight + g_red2 * (1.0f - mainWeight));
            cg = static_cast<BYTE>(g_green * mainWeight + g_green2 * (1.0f - mainWeight));
            cb = static_cast<BYTE>(g_blue * mainWeight + g_blue2 * (1.0f - mainWeight));

            if (g_animationMode == 3) {
                HsvToRgb(g_currentAnimationPhase / 6.28318530718f,
                         &cr, &cg, &cb);
            } else if (g_animationMode == 4 || g_animationMode == 5) {
                float hue = geometry.along / std::max(1.0f, perimeter);
                hue += g_currentAnimationPhase / 6.28318530718f;
                if (g_animationMode == 5) {
                    hue += 0.12f * sinf(
                        (geometry.along / std::max(1.0f, perimeter)) *
                        6.28318530718f * 3.0f - g_currentAnimationPhase);
                }
                HsvToRgb(hue, &cr, &cg, &cb);
            } else if (g_animationMode == 8) {
                const float delta = fabsf(geometry.along - head);
                const float wrapped = std::min(delta, perimeter - delta);
                const float tail = std::clamp(1.0f - wrapped / std::max(1.0f, perimeter * 0.16f), 0.0f, 1.0f);
                const float mix = tail * tail;
                cr = static_cast<BYTE>(cr * (1.0f - mix) + 255.0f * mix);
                cg = static_cast<BYTE>(cg * (1.0f - mix) + 255.0f * mix);
                cb = static_cast<BYTE>(cb * (1.0f - mix) + 255.0f * mix);
            }
        }

        // Spatial modes also work on maximized windows, where only the
        // bottom edge is rendered. Their integer cycle counts close seamlessly.
        const float position = geometry.along / std::max(1.0f, perimeter);
        if (g_animationMode == 11) {
            const float aurora = SinSubtract(geometry.sin3, geometry.cos3,
                                             g_mode11Phase);
            HsvToRgb(0.34f + 0.12f * aurora, &cr, &cg, &cb);
        } else if (g_animationMode == 12) {
            const float sparkle = 0.5f + 0.5f *
                SinAdd(geometry.sin18, geometry.cos18, g_mode12Phase);
            const float sparkle2 = sparkle * sparkle;
            const float sparkle4 = sparkle2 * sparkle2;
            const float sparkle8 = sparkle4 * sparkle4;
            const float sparkle10 = sparkle8 * sparkle2;
            const float mix = std::clamp(sparkle10 * 0.9f, 0.0f, 0.9f);
            cr = static_cast<BYTE>(cr * (1.0f - mix) + 255.0f * mix);
            cg = static_cast<BYTE>(cg * (1.0f - mix) + 255.0f * mix);
            cb = static_cast<BYTE>(cb * (1.0f - mix) + 255.0f * mix);
        } else if (g_animationMode == 13) {
            const float scan = 0.5f + 0.5f *
                CosSubtract(geometry.sin2, geometry.cos2, g_mode13Phase);
            const float scan2 = scan * scan;
            const float scan4 = scan2 * scan2;
            const float scan8 = scan4 * scan4;
            const float mix = scan8 * 0.85f;
            cr = static_cast<BYTE>(cr * (1.0f - mix) + 255.0f * mix);
            cg = static_cast<BYTE>(cg * (1.0f - mix) + 255.0f * mix);
            cb = static_cast<BYTE>(cb * (1.0f - mix) + 255.0f * mix);
        } else if (g_animationMode == 14) {
            const float ember = 0.5f + 0.5f *
                SinAdd(geometry.sin7, geometry.cos7, g_mode14Phase);
            cr = 255;
            cg = static_cast<BYTE>(90.0f + 145.0f * ember);
            cb = static_cast<BYTE>(10.0f + 35.0f * ember);
        } else if (g_animationMode == 15) {
            HsvToRgb(position * 3.0f + g_currentAnimationPhase /
                     6.28318530718f, &cr, &cg, &cb);
        } else if (g_animationMode == 16) {
            const float orbit = 0.5f + 0.5f *
                SinSubtract(geometry.sin5, geometry.cos5, g_mode16Phase);
            HsvToRgb(0.52f + orbit * 0.18f +
                     g_currentAnimationPhase / 12.56637061436f,
                     &cr, &cg, &cb);
        }

        const BYTE r = static_cast<BYTE>((static_cast<unsigned>(cr) * a + 127) / 255);
        const BYTE g = static_cast<BYTE>((static_cast<unsigned>(cg) * a + 127) / 255);
        const BYTE b = static_cast<BYTE>((static_cast<unsigned>(cb) * a + 127) / 255);
        pixels[geometry.pixelIndex] = (static_cast<uint32_t>(a) << 24) |
            (static_cast<uint32_t>(r) << 16) |
            (static_cast<uint32_t>(g) << 8) | b;
    }

    POINT destination{target.left - g_glowExtent, target.top - g_glowExtent};
    SIZE size{width, height};
    POINT source{0, 0};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, static_cast<BYTE>(sourceConstantAlpha * FocusFadeFactor()), AC_SRC_ALPHA};
    const BOOL ok = UpdateLayeredWindow(g_overlay, screenDc, &destination, &size,
                                        memoryDc, &source, 0, &blend, ULW_ALPHA);

    ReleaseDC(nullptr, screenDc);
    if (ok)
        g_lastPaintedAnimationMode = g_animationMode;
    return ok != FALSE;
}

static bool UpdateUniformOverlayAlpha() {
    if (!g_overlay || !IsUniformAlphaAnimation())
        return false;

    // Refresh the phase once per timer tick; the cached DIB itself is unchanged.
    g_currentAnimationPhase = AnimationPhase();
    BLENDFUNCTION blend{
        AC_SRC_OVER, 0, static_cast<BYTE>(UniformAnimationConstantAlpha() * FocusFadeFactor()), AC_SRC_ALPHA
    };

    // Update the existing layered surface using the supplied blend alpha.
    return UpdateLayeredWindow(g_overlay, nullptr, nullptr, nullptr,
                               nullptr, nullptr, 0, &blend, ULW_ALPHA) != FALSE;
}

// Exclude borderless/full-screen windows that cover the entire monitor. A
// normal maximized window keeps its caption style and is not filtered here.
static bool IsFullScreenWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd))
        return false;

    RECT windowRect{};
    if (!GetWindowRect(hwnd, &windowRect))
        return false;

    HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    if (!monitor)
        return false;

    MONITORINFO monitorInfo{};
    monitorInfo.cbSize = sizeof(monitorInfo);
    if (!GetMonitorInfoW(monitor, &monitorInfo))
        return false;

    // A captioned maximized desktop window is not treated as full-screen.
    const LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    if (style & WS_CAPTION)
        return false;

    constexpr LONG tolerance = 2;
    const RECT& monitorRect = monitorInfo.rcMonitor;
    return windowRect.left <= monitorRect.left + tolerance &&
           windowRect.top <= monitorRect.top + tolerance &&
           windowRect.right >= monitorRect.right - tolerance &&
           windowRect.bottom >= monitorRect.bottom - tolerance;
}

static void UpdateGlow() {
    if (!g_overlay) return;

    // Random mix: select a different animated behavior once every 60 seconds.
    // Mode 0 (Off) is intentionally excluded so the random mode always animates.
    if (g_randomAnimation) {
        const ULONGLONG now = GetTickCount64();
        if (g_nextRandomAnimationChange == 0 || now >= g_nextRandomAnimationChange) {
            const int previousMode = g_animationMode;
            // Xorshift32 gives a lightweight deterministic pseudo-random sequence.
            g_randomState ^= g_randomState << 13;
            g_randomState ^= g_randomState >> 17;
            g_randomState ^= g_randomState << 5;
            int nextMode = 1 + static_cast<int>(g_randomState % 16u);
            if (nextMode == previousMode)
                nextMode = (nextMode % 16) + 1;
            g_animationMode = nextMode;
            g_nextRandomAnimationChange = now + 60000ULL;
        }
    }
    HWND target = nullptr;
    if (g_eventFocusTarget) {
        target = IsWindow(g_eventFocusTarget) ? g_eventFocusTarget : nullptr;
        g_eventFocusTarget = nullptr;
    } else {
        target = (g_isMovingOrSizing && g_dragTarget && IsWindow(g_dragTarget))
            ? g_dragTarget : GetForegroundWindow();
    }
    if (g_pendingFocusTarget && g_isShown && g_lastTarget) {
        if (IsFocusFadeActive()) {
            // Keep the old target visible while its opacity reaches zero.
            target = g_lastTarget;
        } else {
            g_pendingFocusTarget = nullptr;
            HideOverlay();
            StartFocusFade(0.0f, 1.0f);
            target = (g_isMovingOrSizing && g_dragTarget && IsWindow(g_dragTarget))
                ? g_dragTarget : GetForegroundWindow();
        }
    }
    if (!target || IsExcludedWindow(target) || (!g_isMovingOrSizing && IsMenuTracking())) {
        HideOverlay();
        return;
    }
    // Resolve transient owned popups back to their owning top-level application
    // window. This is especially important for Explorer, whose foreground
    // child/host surfaces can otherwise be mistaken for the target window.
    HWND root = GetAncestor(target, GA_ROOT);
    if (root && IsExcludedWindow(root)) {
        HWND owner = GetWindow(root, GW_OWNER);
        if (owner) {
            HWND ownerRoot = GetAncestor(owner, GA_ROOT);
            if (ownerRoot && !IsExcludedWindow(ownerRoot))
                root = ownerRoot;
        }
    }
    target = root;

    const ULONGLONG now = GetTickCount64();
    g_restoreTransitions.erase(
        std::remove_if(g_restoreTransitions.begin(), g_restoreTransitions.end(),
            [](const RestoreTransition& item) { return !IsWindow(item.window); }),
        g_restoreTransitions.end());
    auto restore = std::find_if(
        g_restoreTransitions.begin(), g_restoreTransitions.end(),
        [target](const RestoreTransition& item) { return item.window == target; });
    if (restore != g_restoreTransitions.end()) {
        if (restore->awaitingRestore || now < restore->showAt) {
            HideOverlay();
            return;
        }
        g_restoreTransitions.erase(restore);
    }

    UINT targetDpi = GetMonitorDpiCompat(target);

    const bool dpiChanged = (targetDpi != g_lastDpi);
    g_lastDpi = targetDpi;

    g_glowExtent = std::max(1, MulDiv(g_baseGlowExtent, targetDpi, 96));
    g_cornerRadius = g_baseCornerRadius * targetDpi / 96.0f;

    if (IsExcludedWindow(target) || IsFullScreenWindow(target)) {
        HideOverlay();
        return;
    }

    const bool maximized = IsZoomed(target) != FALSE;

    // A newly activated/opened window is a new geometry target, not a restore
    // transition. Discard any pending restore debounce and render immediately.
    if (target != g_lastTarget) {
        if (g_focusFadeStart == 0)
            StartFocusFade(0.0f, 1.0f);
        g_pendingGeometryTarget = nullptr;
        g_pendingGeometryStableCount = 0;
        if (g_isShown) {
            ShowWindow(g_overlay, SW_HIDE);
            g_isShown = false;
        }
        g_hasLastRect = false;
    }

    if (maximized && !g_showWhenMaximized) {
        HideOverlay();
        return;
    }

    RECT rect{};
    if (!GetWindowBounds(target, &rect)) {
        HideOverlay();
        return;
    }

    // While the user is dragging/resizing, do not regenerate the expensive
    // per-pixel glow bitmap on every 16 ms timer tick. Move the cached layered
    // window directly; rebuild only if the actual dimensions changed.
    if (!dpiChanged && g_isMovingOrSizing && g_isShown && target == g_lastTarget &&
        g_hasLastRect && maximized == g_lastWasMaximized) {
        const int width = rect.right - rect.left;
        const int height = rect.bottom - rect.top;
        const int oldWidth = g_lastRect.right - g_lastRect.left;
        const int oldHeight = g_lastRect.bottom - g_lastRect.top;
        if (width == oldWidth && height == oldHeight) {
            // Move only. The layered bitmap is cached and the overlay already
            // has WS_EX_TOPMOST, so changing z-order on every drag frame is
            // unnecessary and can introduce visible judder.
            SetWindowPos(g_overlay, nullptr,
                         rect.left - g_glowExtent, rect.top - g_glowExtent,
                         0, 0,
                         SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOSIZE |
                         SWP_NOOWNERZORDER | SWP_NOSENDCHANGING);
            g_lastRect = rect;
            if (IsUniformAlphaAnimation() &&
                g_lastPaintedAnimationMode == g_animationMode &&
                !UpdateUniformOverlayAlpha()) {
                if (!PaintOverlay(rect, maximized))
                    HideOverlay();
            } else if (g_animationMode == 0 && g_focusFadeStart != 0) {
                if (!UpdateFocusFadeAlpha() && !PaintOverlay(rect, maximized))
                    HideOverlay();
            }
            UpdateTimerCadence();
            return;
        }
    }

    // Uniform-strength modes share one peak-strength bitmap. Move that cached
    // surface when the target moves and update only SourceConstantAlpha per frame.
    if (!dpiChanged && IsUniformAlphaAnimation() && g_isShown &&
        g_hasLastRect && target == g_lastTarget &&
        maximized == g_lastWasMaximized &&
        g_lastPaintedAnimationMode == g_animationMode) {
        const int width = rect.right - rect.left;
        const int height = rect.bottom - rect.top;
        const int oldWidth = g_lastRect.right - g_lastRect.left;
        const int oldHeight = g_lastRect.bottom - g_lastRect.top;
        if (width == oldWidth && height == oldHeight) {
            if (!SameRect(rect, g_lastRect)) {
                if (!SetWindowPos(g_overlay, nullptr,
                                  rect.left - g_glowExtent,
                                  rect.top - g_glowExtent, 0, 0,
                                  SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOSIZE |
                                  SWP_NOOWNERZORDER | SWP_NOSENDCHANGING)) {
                    HideOverlay();
                    return;
                }
                g_lastRect = rect;
            }

            if (!UpdateUniformOverlayAlpha()) {
                if (!PaintOverlay(rect, maximized)) {
                    HideOverlay();
                    return;
                }
            }
            UpdateTimerCadence();
            return;
        }
    }

    // Do not let the old maximized frame flash at the restored window's
    // initial position/size. Hide it as soon as the state changes, then wait
    // until Windows reports the same final bounds on consecutive updates.
    if (g_isShown && target == g_lastTarget && maximized != g_lastWasMaximized) {
        // Reset any in-flight focus transition before waiting for the new
        // maximized/restored geometry to stabilize.
        HideOverlay();
        g_pendingGeometryTarget = target;
        g_pendingGeometryRect = rect;
        g_pendingGeometryStableCount = 0;
        return;
    }

    if (g_pendingGeometryTarget) {
        if (target != g_pendingGeometryTarget) {
            g_pendingGeometryTarget = nullptr;
            g_pendingGeometryStableCount = 0;
        } else if (SameRect(rect, g_pendingGeometryRect)) {
            ++g_pendingGeometryStableCount;
        } else {
            g_pendingGeometryRect = rect;
            g_pendingGeometryStableCount = 0;
        }
        if (g_pendingGeometryTarget && g_pendingGeometryStableCount < 2)
            return;
        g_pendingGeometryTarget = nullptr;
        g_pendingGeometryStableCount = 0;
    }

    if (g_hasLastRect && target == g_lastTarget && SameRect(rect, g_lastRect) &&
        maximized == g_lastWasMaximized && g_animationMode == 0) {
        // Animation Off still needs timer-driven alpha updates during focus fades.
        if (g_focusFadeStart != 0) {
            if (!UpdateFocusFadeAlpha() && !PaintOverlay(rect, maximized))
                HideOverlay();
            UpdateTimerCadence();
        }
        return;
    }

    if (!PaintOverlay(rect, maximized)) {
        HideOverlay();
        return;
    }
    UpdateTimerCadence();

    // UpdateLayeredWindow sets the position and size atomically.
    g_lastTarget = target;
    g_lastRect = rect;
    g_hasLastRect = true;
    g_lastWasMaximized = maximized;
    if (!g_isShown) {
        ShowWindow(g_overlay, SW_SHOWNOACTIVATE);
        g_isShown = true;
    }
}

static LRESULT CALLBACK OverlayWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_TIMER:
        if (wp == kUpdateTimer) UpdateGlow();
        return 0;
    case WM_NCHITTEST:
        return HTTRANSPARENT;
    case WM_MOUSEACTIVATE:
        return MA_NOACTIVATE;
    case WM_DISPLAYCHANGE:
    case WM_SETTINGCHANGE:
        g_hasLastRect = false;
        return 0;
    case WM_DESTROY:
        KillTimer(hwnd, kUpdateTimer);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static DWORD WINAPI OverlayThreadProc(void*) {
    // Ensure this thread has a message queue before the creator can post WM_QUIT.
    MSG msg{};
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    HMODULE instance = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<LPCWSTR>(&OverlayWndProc),
                            &instance)) {
        if (g_threadReadyEvent) SetEvent(g_threadReadyEvent);
        return 1;
    }
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = OverlayWndProc;
    wc.hInstance = instance;
    wc.lpszClassName = kWindowClass;
    const ATOM windowClassAtom = RegisterClassExW(&wc);
    const bool registeredWindowClass = windowClassAtom != 0;
    if (!registeredWindowClass) {
        if (g_threadReadyEvent) SetEvent(g_threadReadyEvent);
        return 1;
    }

    g_overlay = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW | WS_EX_TOPMOST,
        kWindowClass, L"Shine On Me - Window Glow", WS_POPUP,
        0, 0, 1, 1, nullptr, nullptr, instance, nullptr);
    if (!g_overlay) {
        if (registeredWindowClass)
            UnregisterClassW(kWindowClass, instance);
        if (g_threadReadyEvent) SetEvent(g_threadReadyEvent);
        return 1;
    }

    // Polling is a fallback and drives animation. WinEvent location events
    // move the already-rendered overlay immediately during window dragging.
    const UINT timerInterval = (g_animationMode == 0
        ? g_updateIntervalMs : std::min(g_updateIntervalMs, 16u));
    SetTimer(g_overlay, kUpdateTimer, timerInterval, nullptr);
    // The tool process observes desktop-wide window events. Do not filter out
    // events from Explorer: File Explorer windows must stay synchronized too.
    g_locationHook = SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE,
                                     nullptr, WindowEventProc, 0, 0,
                                     WINEVENT_OUTOFCONTEXT);
    g_minimizeHook = SetWinEventHook(EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND,
                                     nullptr, WindowEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    g_moveSizeHook = SetWinEventHook(EVENT_SYSTEM_MOVESIZESTART, EVENT_SYSTEM_MOVESIZEEND,
                                     nullptr, WindowEventProc, 0, 0,
                                     WINEVENT_OUTOFCONTEXT);
    g_foregroundHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND,
                                       nullptr, WindowEventProc, 0, 0,
                                       WINEVENT_OUTOFCONTEXT);
    g_showHook = SetWinEventHook(EVENT_OBJECT_SHOW, EVENT_OBJECT_SHOW,
                                 nullptr, WindowEventProc, 0, 0,
                                 WINEVENT_OUTOFCONTEXT);
    g_threadStartSucceeded = TRUE;
    if (g_threadReadyEvent) SetEvent(g_threadReadyEvent);
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (g_locationHook) {
        UnhookWinEvent(g_locationHook);
        g_locationHook = nullptr;
    }
    if (g_minimizeHook) { UnhookWinEvent(g_minimizeHook); g_minimizeHook = nullptr; }
    if (g_moveSizeHook) {
        UnhookWinEvent(g_moveSizeHook);
        g_moveSizeHook = nullptr;
    }
    if (g_foregroundHook) {
        UnhookWinEvent(g_foregroundHook);
        g_foregroundHook = nullptr;
    }
    if (g_showHook) {
        UnhookWinEvent(g_showHook);
        g_showHook = nullptr;
    }
    if (g_overlay) {
        DestroyWindow(g_overlay);
        g_overlay = nullptr;
    }
    DestroyBitmapCache();
    DestroyGlowGeometryCache();
    if (registeredWindowClass)
        UnregisterClassW(kWindowClass, instance);
    return 0;
}

// Start/stop the overlay worker inside the dedicated tool-mod process.
// The overlay window and WinEvent hooks are owned by this thread.
static BOOL StartOverlayThread() {
    g_threadId = 0;
    g_threadStartSucceeded = FALSE;
    g_threadReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_threadReadyEvent) {
        Wh_Log(L"failed to create thread-ready event (error %u)", GetLastError());
        return FALSE;
    }

    g_thread = CreateThread(nullptr, 0, OverlayThreadProc, nullptr, 0, &g_threadId);
    if (!g_thread) {
        Wh_Log(L"failed to start overlay thread (error %u)", GetLastError());
        CloseHandle(g_threadReadyEvent);
        g_threadReadyEvent = nullptr;
        return FALSE;
    }

    // Ensure the worker has created its message queue before any shutdown
    // request can be posted (otherwise PostThreadMessage may race and fail).
    WaitForSingleObject(g_threadReadyEvent, INFINITE);
    CloseHandle(g_threadReadyEvent);
    g_threadReadyEvent = nullptr;
    if (!g_threadStartSucceeded) {
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
        g_threadId = 0;
        Wh_Log(L"overlay window initialization failed");
        return FALSE;
    }
    return TRUE;
}

static void StopOverlayThread() {
    if (g_thread) {
        // The overlay thread owns its window; request shutdown through its message queue.
        if (g_threadId)
            PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    g_threadId = 0;
    g_overlay = nullptr;
    g_lastTarget = nullptr;
    g_hasLastRect = false;
    g_isShown = false;
    g_pendingFocusTarget = nullptr;
    g_focusFadeStart = 0;
    g_focusFadeFrom = 1.0f;
    g_focusFadeTo = 1.0f;
    g_restoreTransitions.clear();
}

BOOL WhTool_ModInit() {
    Wh_Log(L"tool process initializing");
    LoadSettings();
    return StartOverlayThread();
}

void WhTool_ModUninit() {
    Wh_Log(L"tool process shutting down");
    StopOverlayThread();
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L"settings changed");
    // Recreate the worker so timer cadence and all rendering settings are
    // applied consistently without leaving stale overlay state behind.
    StopOverlayThread();
    LoadSettings();
    StartOverlayThread();
}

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
