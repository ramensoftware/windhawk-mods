// ==WindhawkMod==
// @id              skyglass-live-weather
// @name            Skyglass — Live Weather Taskbar
// @name:ru-RU      Skyglass — живая погода на панели задач
// @name:de         Skyglass — Live-Wetter in der Taskleiste
// @name:fr         Skyglass — la météo en direct dans la barre des tâches
// @name:es         Skyglass — el tiempo en vivo en la barra de tareas
// @name:pt         Skyglass — clima ao vivo na barra de tarefas
// @name:it         Skyglass — meteo dal vivo sulla barra delle applicazioni
// @name:pl         Skyglass — pogoda na żywo na pasku zadań
// @name:tr         Skyglass — görev çubuğunda canlı hava durumu
// @name:uk         Skyglass — жива погода на панелі завдань
// @name:zh-CN      Skyglass — 任务栏实时天气
// @name:ja         Skyglass — タスクバーでライブ天気
// @name:ko         Skyglass — 작업 표시줄 실시간 날씨
// @name:vi         Skyglass — Thời tiết trực tiếp trên thanh tác vụ
// @description     Turns your taskbar into the sky outside: day and night, rain, snow and storms, and a forecast on click
// @description:ru-RU Панель задач превращается в небо за окном: день и ночь, дождь, снег и гроза, а по клику прогноз
// @description:de  Verwandelt die Taskleiste in den Himmel draußen: Tag und Nacht, Regen, Schnee und Gewitter, per Klick die Vorhersage
// @description:fr  Transforme la barre des tâches en ciel du dehors : jour et nuit, pluie, neige et orages, et les prévisions en un clic
// @description:es  Convierte la barra de tareas en el cielo de afuera: día y noche, lluvia, nieve y tormentas, y el pronóstico con un clic
// @description:pt  Transforma a barra de tarefas no céu lá fora: dia e noite, chuva, neve e tempestades, e a previsão com um clique
// @description:it  Trasforma la barra delle applicazioni nel cielo là fuori: giorno e notte, pioggia, neve e temporali, e le previsioni con un clic
// @description:pl  Zamienia pasek zadań w niebo za oknem: dzień i noc, deszcz, śnieg i burze, a po kliknięciu prognoza
// @description:tr  Görev çubuğunu dışarıdaki gökyüzüne çevirir: gece ve gündüz, yağmur, kar ve fırtına, tıklayınca da tahmin
// @description:uk  Панель завдань перетворюється на небо за вікном: день і ніч, дощ, сніг і гроза, а по кліку прогноз
// @description:zh-CN 把任务栏变成窗外的天空：白天黑夜、雨雪雷暴，点击即可查看预报
// @description:ja  タスクバーが窓の外の空になります。昼と夜、雨、雪、雷雨。クリックで予報も表示
// @description:ko  작업 표시줄이 창밖 하늘로 바뀝니다. 낮과 밤, 비, 눈, 뇌우까지. 클릭하면 예보도 볼 수 있어요
// @description:vi  Biến thanh tác vụ thành bầu trời ngoài cửa sổ: ngày và đêm, mưa, tuyết, dông bão, bấm vào để xem dự báo
// @version         1.1.3
// @author          EvZem
// @github          https://github.com/EvZem1
// @include         explorer.exe
// @architecture    x86-64
// @license         MIT
// @compilerOptions -ld2d1 -ldwrite -ldcomp -ld3d11 -ldxgi -ldwmapi -lole32 -lruntimeobject -lwindowsapp -luser32 -lgdi32 -lpowrprof -lhid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Skyglass — Live Weather Taskbar

Your taskbar becomes the sky outside your window. Dawn, day, sunset and stars, with real rain, snow and thunderstorms. Click the weather on the left to see the forecast.

![A day on the taskbar](https://raw.githubusercontent.com/EvZem1/skyglass/main/images/timelapse.gif)

![Thunderstorm, snow, fog, rainbow, northern lights](https://raw.githubusercontent.com/EvZem1/skyglass/main/images/effects.gif)

![Forecast panel](https://raw.githubusercontent.com/EvZem1/skyglass/main/images/panel.png)

## How to install

1. Click **Install**.
2. Let Skyglass know where you are: turn on Settings → Privacy & security → Location → "Let desktop apps access your location". Or type your city in the mod settings.

Using a taskbar theme you want to keep? Turn off "Sky behind icons" in the settings: the weather stays, the sky goes. Want the weather somewhere else on the taskbar? Change "Capsule offset from the left edge".

## Details

* Windows 11, taskbar at the bottom. Tested on build 26300.
* Works with Windows 11 Taskbar Styler, Taskbar Clock Customization, Taskbar System Info, Taskbar Dock Animation and Taskbar Volume Control. Does nothing with a Windows 10 style or vertical taskbar.
* 60 fps on power, 30 on battery. Pauses under fullscreen apps and with the screen off.
* Tap an hour in the forecast to see the weather for that hour: the sky, the temperature and the cards switch to it. Tap it again, or "Now", to go back.
* 14 languages, picked from Windows: English, Russian, German, French, Spanish, Portuguese, Italian, Polish, Turkish, Ukrainian, Chinese (Simplified), Japanese, Korean and Vietnamese. Units follow your region.
* Taskbar Weather shows the weather as text; Skyglass paints the taskbar itself. They can run together.

## Privacy

No accounts or keys. Your coordinates are rounded to about 5 km before they leave the computer.

* [Open-Meteo](https://open-meteo.com) forecast: the rounded coordinates. At start, every 10 minutes, after sleep, on refresh, on a settings change and when the panel opens with data older than 5 minutes; every 2 minutes while it fails.
* [Open-Meteo](https://open-meteo.com) air quality, with "Show air quality" on: the same rounded coordinates, together with every forecast request. It is model data (CAMS), not readings from a station.
* [NOAA SWPC](https://www.swpc.noaa.gov) aurora index: sends nothing. At most once an hour.
* [Open-Meteo](https://open-meteo.com) city search, City mode only: the city name and the UI language. At start, every 30 minutes, on refresh, on a settings change and after sleep. With "Show city name" on and a language other than English, it also asks once per city for the English name of the city it found, to compare.
* [BigDataCloud](https://www.bigdatacloud.com) city name, only with "Show city name" on: the UI language and, in Automatic mode, the rounded coordinates when your location changes. In City mode it gets the coordinates of the city you typed, once per city, if Open-Meteo's name for it is the same as the English one.

The forecast and NOAA requests run whenever the mod is on; the air quality request stops with "Show air quality" off. In Automatic mode the mod asks Windows for your location every 30 minutes, so Windows may show its location icon. City mode avoids that.

## Feedback

Bugs and ideas: [github.com/EvZem1/skyglass/issues](https://github.com/EvZem1/skyglass/issues)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- language: auto
  $name: Language
  $name:ru-RU: Язык
  $name:de: Sprache
  $name:fr: Langue
  $name:es: Idioma
  $name:pt: Idioma
  $name:it: Lingua
  $name:pl: Język
  $name:tr: Dil
  $name:uk: Мова
  $name:zh-CN: 语言
  $name:ja: 言語
  $name:ko: 언어
  $name:vi: Ngôn ngữ
  $options:
  - auto: Same as Windows
  - en: English
  - ru: Русский
  - de: Deutsch
  - fr: Français
  - es: Español
  - pt: Português
  - it: Italiano
  - pl: Polski
  - tr: Türkçe
  - uk: Українська
  - zh: 中文（简体）
  - ja: 日本語
  - ko: 한국어
  - vi: Tiếng Việt
  $options:ru-RU:
  - auto: Как в Windows
  - en: English
  - ru: Русский
  - de: Deutsch
  - fr: Français
  - es: Español
  - pt: Português
  - it: Italiano
  - pl: Polski
  - tr: Türkçe
  - uk: Українська
  - zh: 中文（简体）
  - ja: 日本語
  - ko: 한국어
  - vi: Tiếng Việt
  $options:de:
  - auto: Wie in Windows
  - en: English
  - ru: Русский
  - de: Deutsch
  - fr: Français
  - es: Español
  - pt: Português
  - it: Italiano
  - pl: Polski
  - tr: Türkçe
  - uk: Українська
  - zh: 中文（简体）
  - ja: 日本語
  - ko: 한국어
  - vi: Tiếng Việt
  $options:fr:
  - auto: Comme Windows
  - en: English
  - ru: Русский
  - de: Deutsch
  - fr: Français
  - es: Español
  - pt: Português
  - it: Italiano
  - pl: Polski
  - tr: Türkçe
  - uk: Українська
  - zh: 中文（简体）
  - ja: 日本語
  - ko: 한국어
  - vi: Tiếng Việt
  $options:es:
  - auto: Igual que Windows
  - en: English
  - ru: Русский
  - de: Deutsch
  - fr: Français
  - es: Español
  - pt: Português
  - it: Italiano
  - pl: Polski
  - tr: Türkçe
  - uk: Українська
  - zh: 中文（简体）
  - ja: 日本語
  - ko: 한국어
  - vi: Tiếng Việt
  $options:pt:
  - auto: Igual ao Windows
  - en: English
  - ru: Русский
  - de: Deutsch
  - fr: Français
  - es: Español
  - pt: Português
  - it: Italiano
  - pl: Polski
  - tr: Türkçe
  - uk: Українська
  - zh: 中文（简体）
  - ja: 日本語
  - ko: 한국어
  - vi: Tiếng Việt
  $options:it:
  - auto: Come Windows
  - en: English
  - ru: Русский
  - de: Deutsch
  - fr: Français
  - es: Español
  - pt: Português
  - it: Italiano
  - pl: Polski
  - tr: Türkçe
  - uk: Українська
  - zh: 中文（简体）
  - ja: 日本語
  - ko: 한국어
  - vi: Tiếng Việt
  $options:pl:
  - auto: Jak w Windows
  - en: English
  - ru: Русский
  - de: Deutsch
  - fr: Français
  - es: Español
  - pt: Português
  - it: Italiano
  - pl: Polski
  - tr: Türkçe
  - uk: Українська
  - zh: 中文（简体）
  - ja: 日本語
  - ko: 한국어
  - vi: Tiếng Việt
  $options:tr:
  - auto: Windows ile aynı
  - en: English
  - ru: Русский
  - de: Deutsch
  - fr: Français
  - es: Español
  - pt: Português
  - it: Italiano
  - pl: Polski
  - tr: Türkçe
  - uk: Українська
  - zh: 中文（简体）
  - ja: 日本語
  - ko: 한국어
  - vi: Tiếng Việt
  $options:uk:
  - auto: Як у Windows
  - en: English
  - ru: Русский
  - de: Deutsch
  - fr: Français
  - es: Español
  - pt: Português
  - it: Italiano
  - pl: Polski
  - tr: Türkçe
  - uk: Українська
  - zh: 中文（简体）
  - ja: 日本語
  - ko: 한국어
  - vi: Tiếng Việt
  $options:zh-CN:
  - auto: 跟随 Windows
  - en: English
  - ru: Русский
  - de: Deutsch
  - fr: Français
  - es: Español
  - pt: Português
  - it: Italiano
  - pl: Polski
  - tr: Türkçe
  - uk: Українська
  - zh: 中文（简体）
  - ja: 日本語
  - ko: 한국어
  - vi: Tiếng Việt
  $options:ja:
  - auto: Windows と同じ
  - en: English
  - ru: Русский
  - de: Deutsch
  - fr: Français
  - es: Español
  - pt: Português
  - it: Italiano
  - pl: Polski
  - tr: Türkçe
  - uk: Українська
  - zh: 中文（简体）
  - ja: 日本語
  - ko: 한국어
  - vi: Tiếng Việt
  $options:ko:
  - auto: Windows와 동일
  - en: English
  - ru: Русский
  - de: Deutsch
  - fr: Français
  - es: Español
  - pt: Português
  - it: Italiano
  - pl: Polski
  - tr: Türkçe
  - uk: Українська
  - zh: 中文（简体）
  - ja: 日本語
  - ko: 한국어
  - vi: Tiếng Việt
  $options:vi:
  - auto: Giống Windows
  - en: English
  - ru: Русский
  - de: Deutsch
  - fr: Français
  - es: Español
  - pt: Português
  - it: Italiano
  - pl: Polski
  - tr: Türkçe
  - uk: Українська
  - zh: 中文（简体）
  - ja: 日本語
  - ko: 한국어
  - vi: Tiếng Việt
- locationMode: auto
  $name: Location
  $name:ru-RU: Местоположение
  $name:de: Standort
  $name:fr: Emplacement
  $name:es: Ubicación
  $name:pt: Localização
  $name:it: Posizione
  $name:pl: Lokalizacja
  $name:tr: Konum
  $name:uk: Розташування
  $name:zh-CN: 位置
  $name:ja: 場所
  $name:ko: 위치
  $name:vi: Vị trí
  $options:
  - auto: Automatic (Windows location)
  - city: City from the setting below
  $options:ru-RU:
  - auto: Автоматически (геолокация Windows)
  - city: Город из настройки ниже
  $options:de:
  - auto: Automatisch (Windows-Standort)
  - city: Stadt aus der Einstellung unten
  $options:fr:
  - auto: Automatique (localisation Windows)
  - city: Ville indiquée ci-dessous
  $options:es:
  - auto: Automática (ubicación de Windows)
  - city: Ciudad de la opción de abajo
  $options:pt:
  - auto: Automática (localização do Windows)
  - city: Cidade da opção abaixo
  $options:it:
  - auto: Automatica (posizione di Windows)
  - city: Città dall’impostazione qui sotto
  $options:pl:
  - auto: Automatyczna (lokalizacja Windows)
  - city: Miasto z ustawienia poniżej
  $options:tr:
  - auto: Otomatik (Windows konumu)
  - city: Aşağıdaki ayardaki şehir
  $options:uk:
  - auto: Автоматично (геолокація Windows)
  - city: Місто з налаштування нижче
  $options:zh-CN:
  - auto: 自动（Windows 定位）
  - city: 使用下方设置的城市
  $options:ja:
  - auto: 自動（Windows の位置情報）
  - city: 下の設定の都市
  $options:ko:
  - auto: 자동 (Windows 위치)
  - city: 아래 설정의 도시
  $options:vi:
  - auto: Tự động (vị trí của Windows)
  - city: Thành phố trong cài đặt bên dưới
- city: ""
  $name: City
  $name:ru-RU: Город
  $name:de: Stadt
  $name:fr: Ville
  $name:es: Ciudad
  $name:pt: Cidade
  $name:it: Città
  $name:pl: Miasto
  $name:tr: Şehir
  $name:uk: Місто
  $name:zh-CN: 城市
  $name:ja: 都市
  $name:ko: 도시
  $name:vi: Thành phố
  $description: Used when Location is set to City, e.g. "Ho Chi Minh City" or "Москва"
  $description:ru-RU: Используется, если в «Местоположении» выбран город, например «Хошимин» или «Moscow»
  $description:de: Wird verwendet, wenn „Standort“ auf Stadt steht, z. B. „München“ oder „Tokyo“
  $description:fr: Utilisée si « Emplacement » est réglé sur Ville, par ex. « Lyon » ou « Tokyo »
  $description:es: Se usa si «Ubicación» está en Ciudad, p. ej. «Sevilla» o «Tokyo»
  $description:pt: Usada quando “Localização” está em Cidade, por ex. “Recife” ou “Tokyo”
  $description:it: Usata se «Posizione» è impostata su Città, ad es. «Bologna» o «Tokyo»
  $description:pl: Używane, gdy „Lokalizacja” to Miasto, np. „Kraków” lub „Tokyo”
  $description:tr: Konum Şehir olarak ayarlandığında kullanılır, örneğin “İzmir” veya “Tokyo”
  $description:uk: Використовується, якщо в «Розташуванні» вибрано місто, наприклад «Львів» або «Tokyo»
  $description:zh-CN: 位置设为城市时使用，例如“上海”或“Tokyo”
  $description:ja: 場所が「都市」のときに使います。例「札幌」「Paris」
  $description:ko: 위치가 도시로 설정된 경우 사용합니다. 예를 들어 “부산” 또는 “Tokyo”
  $description:vi: Dùng khi Vị trí được đặt là Thành phố, ví dụ “Đà Lạt” hoặc “Tokyo”
- showCityName: true
  $name: Show city name
  $name:ru-RU: Показывать название города
  $name:de: Stadtnamen anzeigen
  $name:fr: Afficher le nom de la ville
  $name:es: Mostrar el nombre de la ciudad
  $name:pt: Mostrar o nome da cidade
  $name:it: Mostra il nome della città
  $name:pl: Pokazuj nazwę miasta
  $name:tr: Şehir adını göster
  $name:uk: Показувати назву міста
  $name:zh-CN: 显示城市名称
  $name:ja: 都市名を表示
  $name:ko: 도시 이름 표시
  $name:vi: Hiện tên thành phố
  $description: City names come from Open-Meteo and BigDataCloud
  $description:ru-RU: Названия городов берутся из Open-Meteo и BigDataCloud
  $description:de: Stadtnamen kommen von Open-Meteo und BigDataCloud
  $description:fr: Les noms de ville viennent d’Open-Meteo et de BigDataCloud
  $description:es: Los nombres de ciudad vienen de Open-Meteo y BigDataCloud
  $description:pt: Os nomes das cidades vêm do Open-Meteo e do BigDataCloud
  $description:it: I nomi delle città arrivano da Open-Meteo e BigDataCloud
  $description:pl: Nazwy miast pochodzą z Open-Meteo i BigDataCloud
  $description:tr: Şehir adları Open-Meteo ve BigDataCloud’dan gelir
  $description:uk: Назви міст беруться з Open-Meteo і BigDataCloud
  $description:zh-CN: 城市名称来自 Open-Meteo 和 BigDataCloud
  $description:ja: 都市名は Open-Meteo と BigDataCloud から取得します
  $description:ko: 도시 이름은 Open-Meteo와 BigDataCloud에서 가져옵니다
  $description:vi: Tên thành phố lấy từ Open-Meteo và BigDataCloud
- temperatureUnit: auto
  $name: Temperature
  $name:ru-RU: Температура
  $name:de: Temperatur
  $name:fr: Température
  $name:es: Temperatura
  $name:pt: Temperatura
  $name:it: Temperatura
  $name:pl: Temperatura
  $name:tr: Sıcaklık
  $name:uk: Температура
  $name:zh-CN: 温度
  $name:ja: 気温
  $name:ko: 온도
  $name:vi: Nhiệt độ
  $options:
  - auto: By region
  - c: °C
  - f: °F
  $options:ru-RU:
  - auto: По региону
  - c: °C
  - f: °F
  $options:de:
  - auto: Nach Region
  - c: °C
  - f: °F
  $options:fr:
  - auto: Selon la région
  - c: °C
  - f: °F
  $options:es:
  - auto: Según la región
  - c: °C
  - f: °F
  $options:pt:
  - auto: Pela região
  - c: °C
  - f: °F
  $options:it:
  - auto: In base alla regione
  - c: °C
  - f: °F
  $options:pl:
  - auto: Według regionu
  - c: °C
  - f: °F
  $options:tr:
  - auto: Bölgeye göre
  - c: °C
  - f: °F
  $options:uk:
  - auto: За регіоном
  - c: °C
  - f: °F
  $options:zh-CN:
  - auto: 按地区
  - c: °C
  - f: °F
  $options:ja:
  - auto: 地域に合わせる
  - c: °C
  - f: °F
  $options:ko:
  - auto: 지역에 따라
  - c: °C
  - f: °F
  $options:vi:
  - auto: Theo khu vực
  - c: °C
  - f: °F
- windUnit: auto
  $name: Wind speed
  $name:ru-RU: Скорость ветра
  $name:de: Windgeschwindigkeit
  $name:fr: Vitesse du vent
  $name:es: Velocidad del viento
  $name:pt: Velocidade do vento
  $name:it: Velocità del vento
  $name:pl: Prędkość wiatru
  $name:tr: Rüzgar hızı
  $name:uk: Швидкість вітру
  $name:zh-CN: 风速
  $name:ja: 風速
  $name:ko: 풍속
  $name:vi: Tốc độ gió
  $options:
  - auto: By region
  - ms: m/s
  - kmh: km/h
  - mph: mph
  $options:ru-RU:
  - auto: По региону
  - ms: м/с
  - kmh: км/ч
  - mph: миль/ч
  $options:de:
  - auto: Nach Region
  - ms: m/s
  - kmh: km/h
  - mph: mph
  $options:fr:
  - auto: Selon la région
  - ms: m/s
  - kmh: km/h
  - mph: mph
  $options:es:
  - auto: Según la región
  - ms: m/s
  - kmh: km/h
  - mph: mph
  $options:pt:
  - auto: Pela região
  - ms: m/s
  - kmh: km/h
  - mph: mph
  $options:it:
  - auto: In base alla regione
  - ms: m/s
  - kmh: km/h
  - mph: mph
  $options:pl:
  - auto: Według regionu
  - ms: m/s
  - kmh: km/h
  - mph: mph
  $options:tr:
  - auto: Bölgeye göre
  - ms: m/s
  - kmh: km/sa
  - mph: mil/sa
  $options:uk:
  - auto: За регіоном
  - ms: м/с
  - kmh: км/год
  - mph: миль/год
  $options:zh-CN:
  - auto: 按地区
  - ms: 米/秒
  - kmh: 公里/时
  - mph: 英里/时
  $options:ja:
  - auto: 地域に合わせる
  - ms: m/s
  - kmh: km/h
  - mph: mph
  $options:ko:
  - auto: 지역에 따라
  - ms: m/s
  - kmh: km/h
  - mph: mph
  $options:vi:
  - auto: Theo khu vực
  - ms: m/s
  - kmh: km/h
  - mph: mph
- pressureUnit: auto
  $name: Pressure
  $name:ru-RU: Давление
  $name:de: Luftdruck
  $name:fr: Pression
  $name:es: Presión
  $name:pt: Pressão
  $name:it: Pressione
  $name:pl: Ciśnienie
  $name:tr: Basınç
  $name:uk: Тиск
  $name:zh-CN: 气压
  $name:ja: 気圧
  $name:ko: 기압
  $name:vi: Áp suất
  $options:
  - auto: By region
  - mmhg: mmHg
  - hpa: hPa
  - inhg: inHg
  $options:ru-RU:
  - auto: По региону
  - mmhg: мм рт. ст.
  - hpa: гПа
  - inhg: дюймы рт. ст.
  $options:de:
  - auto: Nach Region
  - mmhg: mmHg
  - hpa: hPa
  - inhg: inHg
  $options:fr:
  - auto: Selon la région
  - mmhg: mmHg
  - hpa: hPa
  - inhg: inHg
  $options:es:
  - auto: Según la región
  - mmhg: mmHg
  - hpa: hPa
  - inhg: inHg
  $options:pt:
  - auto: Pela região
  - mmhg: mmHg
  - hpa: hPa
  - inhg: inHg
  $options:it:
  - auto: In base alla regione
  - mmhg: mmHg
  - hpa: hPa
  - inhg: inHg
  $options:pl:
  - auto: Według regionu
  - mmhg: mmHg
  - hpa: hPa
  - inhg: inHg
  $options:tr:
  - auto: Bölgeye göre
  - mmhg: mmHg
  - hpa: hPa
  - inhg: inHg
  $options:uk:
  - auto: За регіоном
  - mmhg: мм рт. ст.
  - hpa: гПа
  - inhg: дюйми рт. ст.
  $options:zh-CN:
  - auto: 按地区
  - mmhg: 毫米汞柱
  - hpa: 百帕
  - inhg: 英寸汞柱
  $options:ja:
  - auto: 地域に合わせる
  - mmhg: mmHg
  - hpa: hPa
  - inhg: inHg
  $options:ko:
  - auto: 지역에 따라
  - mmhg: mmHg
  - hpa: hPa
  - inhg: inHg
  $options:vi:
  - auto: Theo khu vực
  - mmhg: mmHg
  - hpa: hPa
  - inhg: inHg
- showAirQuality: true
  $name: Show air quality
  $name:ru-RU: Показывать качество воздуха
  $name:de: Luftqualität anzeigen
  $name:fr: Afficher la qualité de l’air
  $name:es: Mostrar la calidad del aire
  $name:pt: Mostrar a qualidade do ar
  $name:it: Mostra la qualità dell’aria
  $name:pl: Pokazuj jakość powietrza
  $name:tr: Hava kalitesini göster
  $name:uk: Показувати якість повітря
  $name:zh-CN: 显示空气质量
  $name:ja: 大気質を表示
  $name:ko: 대기질 표시
  $name:vi: Hiện chất lượng không khí
  $description: Adds an air quality card (US AQI, PM2.5, PM10) from Open-Meteo to the forecast panel
  $description:ru-RU: Добавляет в панель прогноза карточку качества воздуха (US AQI, PM2.5, PM10) от Open-Meteo
  $description:de: Fügt dem Vorhersagefenster eine Karte zur Luftqualität (US AQI, PM2.5, PM10) von Open-Meteo hinzu
  $description:fr: Ajoute au panneau de prévisions une carte de qualité de l’air (US AQI, PM2.5, PM10) d’Open-Meteo
  $description:es: Añade al panel de pronóstico una tarjeta de calidad del aire (US AQI, PM2.5, PM10) de Open-Meteo
  $description:pt: Adiciona ao painel de previsão um cartão de qualidade do ar (US AQI, PM2.5, PM10) do Open-Meteo
  $description:it: Aggiunge al pannello delle previsioni una scheda sulla qualità dell’aria (US AQI, PM2.5, PM10) da Open-Meteo
  $description:pl: Dodaje do panelu prognozy kartę jakości powietrza (US AQI, PM2.5, PM10) z Open-Meteo
  $description:tr: Tahmin paneline Open-Meteo’dan hava kalitesi kartı (US AQI, PM2.5, PM10) ekler
  $description:uk: Додає до панелі прогнозу картку якості повітря (US AQI, PM2.5, PM10) від Open-Meteo
  $description:zh-CN: 在预报面板中添加来自 Open-Meteo 的空气质量卡片（US AQI、PM2.5、PM10）
  $description:ja: 予報パネルに Open-Meteo の大気質カード（US AQI、PM2.5、PM10）を追加します
  $description:ko: 예보 패널에 Open-Meteo의 대기질 카드(US AQI, PM2.5, PM10)를 추가합니다
  $description:vi: Thêm thẻ chất lượng không khí (US AQI, PM2.5, PM10) từ Open-Meteo vào bảng dự báo
- skyBehindIcons: true
  $name: Sky behind icons
  $name:ru-RU: Небо за значками
  $name:de: Himmel hinter den Symbolen
  $name:fr: Ciel derrière les icônes
  $name:es: Cielo detrás de los iconos
  $name:pt: Céu atrás dos ícones
  $name:it: Cielo dietro le icone
  $name:pl: Niebo za ikonami
  $name:tr: Simgelerin arkasında gökyüzü
  $name:uk: Небо за значками
  $name:zh-CN: 图标后的天空
  $name:ja: アイコンの後ろの空
  $name:ko: 아이콘 뒤 하늘
  $name:vi: Bầu trời sau biểu tượng
  $description: Turn off if another mod themes the taskbar background
  $description:ru-RU: Выключите, если фон панели задач меняет другой мод
  $description:de: Ausschalten, wenn ein anderer Mod den Hintergrund der Taskleiste gestaltet
  $description:fr: À désactiver si un autre mod modifie le fond de la barre des tâches
  $description:es: Desactívalo si otro mod cambia el fondo de la barra de tareas
  $description:pt: Desative se outro mod alterar o fundo da barra de tarefas
  $description:it: Disattivalo se un altro mod cambia lo sfondo della barra delle applicazioni
  $description:pl: Wyłącz, jeśli inny mod zmienia tło paska zadań
  $description:tr: Görev çubuğu arka planını başka bir mod değiştiriyorsa kapatın
  $description:uk: Вимкніть, якщо фон панелі завдань змінює інший мод
  $description:zh-CN: 如果有其他模组更改任务栏背景，请关闭此项
  $description:ja: 別の Mod がタスクバーの背景を変更している場合はオフにしてください
  $description:ko: 다른 모드가 작업 표시줄 배경을 바꾸는 경우 끄세요
  $description:vi: Tắt nếu một mod khác thay đổi nền thanh tác vụ
- capsuleOffset: 6
  $name: Capsule offset from the left edge (px)
  $name:ru-RU: Отступ капсулы от левого края (пикс.)
  $name:de: Abstand der Kapsel vom linken Rand (px)
  $name:fr: Décalage de la capsule depuis le bord gauche (px)
  $name:es: Distancia de la cápsula al borde izquierdo (px)
  $name:pt: Distância da cápsula até a borda esquerda (px)
  $name:it: Distanza della capsula dal bordo sinistro (px)
  $name:pl: Odstęp kapsuły od lewej krawędzi (px)
  $name:tr: Kapsülün sol kenardan uzaklığı (px)
  $name:uk: Відступ капсули від лівого краю (пікс.)
  $name:zh-CN: 胶囊距左边缘的距离（像素）
  $name:ja: 左端からのカプセルの位置（px）
  $name:ko: 왼쪽 가장자리에서 캡슐까지 거리(px)
  $name:vi: Khoảng cách viên nang tới mép trái (px)
  $description: Preferred position. If that place is taken, the capsule moves to free space next to the system tray
  $description:ru-RU: Желаемое место. Если оно занято, капсула переезжает на свободное место у области уведомлений
  $description:de: Bevorzugte Position. Ist der Platz belegt, rückt die Kapsel in freien Raum neben dem Infobereich
  $description:fr: Position souhaitée. Si la place est prise, la capsule se déplace vers un espace libre près de la zone de notification
  $description:es: Posición preferida. Si está ocupada, la cápsula se mueve a un espacio libre junto al área de notificación
  $description:pt: Posição preferida. Se o lugar estiver ocupado, a cápsula vai para um espaço livre perto da área de notificação
  $description:it: Posizione preferita. Se è occupata, la capsula si sposta nello spazio libero vicino all’area di notifica
  $description:pl: Preferowane miejsce. Jeśli jest zajęte, kapsuła przesuwa się na wolne miejsce obok zasobnika systemowego
  $description:tr: Tercih edilen konum. Yer doluysa kapsül, bildirim alanının yanındaki boş alana geçer
  $description:uk: Бажане місце. Якщо воно зайняте, капсула переїжджає на вільне місце біля області сповіщень
  $description:zh-CN: 首选位置。如果该位置被占用，胶囊会移到通知区域旁的空位
  $description:ja: 希望する位置。空いていない場合、カプセルは通知領域の横の空きスペースに移動します
  $description:ko: 선호하는 위치입니다. 자리가 차 있으면 캡슐이 알림 영역 옆 빈 공간으로 이동합니다
  $description:vi: Vị trí mong muốn. Nếu chỗ đó bị chiếm, viên nang sẽ chuyển sang chỗ trống cạnh khay hệ thống
- frameRateMode: auto
  $name: Animation frame rate
  $name:ru-RU: Частота анимации
  $name:de: Bildrate der Animation
  $name:fr: Fréquence d’animation
  $name:es: Fotogramas de la animación
  $name:pt: Taxa de quadros da animação
  $name:it: Frequenza dell’animazione
  $name:pl: Płynność animacji
  $name:tr: Animasyon kare hızı
  $name:uk: Частота анімації
  $name:zh-CN: 动画帧率
  $name:ja: アニメーションのフレームレート
  $name:ko: 애니메이션 프레임 속도
  $name:vi: Tốc độ khung hình
  $description: In Windows energy saver mode the sky behind icons stands still and refreshes every 2 seconds; only the capsule stays animated
  $description:ru-RU: В режиме энергосбережения Windows небо за значками замирает и обновляется раз в 2 секунды, анимируется только капсула
  $description:de: Im Energiesparmodus von Windows steht der Himmel hinter den Symbolen still und wird alle 2 Sekunden aktualisiert, nur die Kapsel bleibt animiert
  $description:fr: En mode économiseur d’énergie de Windows, le ciel derrière les icônes reste immobile et se rafraîchit toutes les 2 secondes, seule la capsule reste animée
  $description:es: Con el ahorro de energía de Windows, el cielo detrás de los iconos se queda quieto y se actualiza cada 2 segundos, solo la cápsula sigue animada
  $description:pt: No modo de economia de energia do Windows, o céu atrás dos ícones fica parado e atualiza a cada 2 segundos, só a cápsula continua animada
  $description:it: Con il risparmio energia di Windows il cielo dietro le icone resta fermo e si aggiorna ogni 2 secondi, resta animata solo la capsula
  $description:pl: W trybie oszczędzania energii Windows niebo za ikonami stoi w miejscu i odświeża się co 2 sekundy, animuje się tylko kapsuła
  $description:tr: Windows enerji tasarrufu modunda simgelerin arkasındaki gökyüzü sabit kalır ve 2 saniyede bir yenilenir, yalnızca kapsül hareketli kalır
  $description:uk: У режимі енергозбереження Windows небо за значками завмирає й оновлюється раз на 2 секунди, анімується лише капсула
  $description:zh-CN: 在 Windows 节能模式下，图标后的天空静止并每 2 秒刷新一次，只有胶囊保持动画
  $description:ja: Windows の省電力モードでは、アイコンの後ろの空は静止して 2 秒ごとに更新され、カプセルだけがアニメーションします
  $description:ko: Windows 에너지 절약 모드에서는 아이콘 뒤 하늘이 멈춰 있고 2초마다 갱신되며 캡슐만 움직입니다
  $description:vi: Ở chế độ tiết kiệm năng lượng của Windows, bầu trời sau biểu tượng đứng yên và làm mới mỗi 2 giây, chỉ viên nang còn chuyển động
  $options:
  - auto: 60 fps on power, 30 on battery
  - smooth: Always 60 fps
  - economy: Always 30 fps
  $options:ru-RU:
  - auto: 60 к/с от сети, 30 от батареи
  - smooth: Всегда 60 к/с
  - economy: Всегда 30 к/с
  $options:de:
  - auto: 60 fps am Netz, 30 im Akkubetrieb
  - smooth: Immer 60 fps
  - economy: Immer 30 fps
  $options:fr:
  - auto: 60 i/s sur secteur, 30 sur batterie
  - smooth: Toujours 60 i/s
  - economy: Toujours 30 i/s
  $options:es:
  - auto: 60 fps con corriente, 30 con batería
  - smooth: Siempre 60 fps
  - economy: Siempre 30 fps
  $options:pt:
  - auto: 60 fps na tomada, 30 na bateria
  - smooth: Sempre 60 fps
  - economy: Sempre 30 fps
  $options:it:
  - auto: 60 fps con alimentatore, 30 a batteria
  - smooth: Sempre 60 fps
  - economy: Sempre 30 fps
  $options:pl:
  - auto: 60 kl./s na zasilaczu, 30 na baterii
  - smooth: Zawsze 60 kl./s
  - economy: Zawsze 30 kl./s
  $options:tr:
  - auto: Prizde 60 fps, pilde 30
  - smooth: Her zaman 60 fps
  - economy: Her zaman 30 fps
  $options:uk:
  - auto: 60 к/с від мережі, 30 від батареї
  - smooth: Завжди 60 к/с
  - economy: Завжди 30 к/с
  $options:zh-CN:
  - auto: 接通电源时 60 fps，使用电池时 30 fps
  - smooth: 始终 60 fps
  - economy: 始终 30 fps
  $options:ja:
  - auto: 電源接続時 60 fps、バッテリー時 30 fps
  - smooth: 常に 60 fps
  - economy: 常に 30 fps
  $options:ko:
  - auto: 전원 연결 시 60fps, 배터리 사용 시 30fps
  - smooth: 항상 60fps
  - economy: 항상 30fps
  $options:vi:
  - auto: 60 fps khi cắm sạc, 30 khi dùng pin
  - smooth: Luôn 60 fps
  - economy: Luôn 30 fps
- debugLog: false
  $name: Debug log
  $name:ru-RU: Журнал отладки
  $name:de: Debug-Protokoll
  $name:fr: Journal de débogage
  $name:es: Registro de depuración
  $name:pt: Log de depuração
  $name:it: Log di debug
  $name:pl: Dziennik debugowania
  $name:tr: Hata ayıklama günlüğü
  $name:uk: Журнал налагодження
  $name:zh-CN: 调试日志
  $name:ja: デバッグログ
  $name:ko: 디버그 로그
  $name:vi: Nhật ký gỡ lỗi
  $description: Also writes skyglass.log to the mod storage folder, for bug reports
  $description:ru-RU: Дополнительно пишет skyglass.log в папку хранения мода, для сообщений об ошибках
  $description:de: Schreibt zusätzlich skyglass.log in den Speicherordner des Mods, für Fehlerberichte
  $description:fr: Écrit aussi skyglass.log dans le dossier de stockage du mod, pour signaler un bug
  $description:es: Además escribe skyglass.log en la carpeta de almacenamiento del mod, para informar de errores
  $description:pt: Também grava skyglass.log na pasta de armazenamento do mod, para relatar bugs
  $description:it: Scrive anche skyglass.log nella cartella di archiviazione del mod, per segnalare bug
  $description:pl: Dodatkowo zapisuje skyglass.log w folderze danych moda, do zgłaszania błędów
  $description:tr: Hata bildirimleri için mod depolama klasörüne ayrıca skyglass.log yazar
  $description:uk: Додатково пише skyglass.log у папку зберігання мода, для повідомлень про помилки
  $description:zh-CN: 另外将 skyglass.log 写入模组存储文件夹，便于报告问题
  $description:ja: 不具合報告用に、Mod の保存フォルダーに skyglass.log も書き出します
  $description:ko: 버그 신고용으로 모드 저장 폴더에 skyglass.log도 기록합니다
  $description:vi: Ghi thêm skyglass.log vào thư mục lưu trữ của mod để báo lỗi
*/
// ==/WindhawkModSettings==


#include <windhawk_utils.h>

#include <windows.h>
#include <d3d11.h>
#include <dxgi1_2.h>
#include <d2d1_3.h>
#include <d2d1effects.h>
#include <dwrite_3.h>
#include <dcomp.h>
#include <dwmapi.h>
#include <powrprof.h>
#include <hidusage.h>
#include <hidpi.h>
#include <windows.ui.composition.interop.h>

#undef GetCurrentTime

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.Graphics.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.Data.Json.h>
#include <winrt/Windows.Devices.Geolocation.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdarg>
#include <cstdio>
#include <ctime>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <thread>
#include <vector>

using namespace winrt::Windows::UI::Xaml;
namespace wuc = winrt::Windows::UI::Composition;
namespace wf = winrt::Windows::Foundation;

// ============================================================================
// Log
// ============================================================================

static std::wstring g_storageDir;
static std::atomic<bool> g_debugLog{false};
static std::mutex g_logMutex;

static void LogMsg(const wchar_t* fmt, ...) {
    wchar_t buf[1024];
    va_list ap;
    va_start(ap, fmt);
    _vsnwprintf_s(buf, _countof(buf), _TRUNCATE, fmt, ap);
    va_end(ap);
    Wh_Log(L"%s", buf);
    if (!g_debugLog || g_storageDir.empty()) return;
    std::lock_guard lock(g_logMutex);
    std::wstring path = g_storageDir + L"\\skyglass.log";
    // Keep the log from growing forever: past 2 MB it moves to skyglass.old.log.
    WIN32_FILE_ATTRIBUTE_DATA fa{};
    if (GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &fa) && (fa.nFileSizeHigh || fa.nFileSizeLow > 2 * 1024 * 1024))
        MoveFileExW(path.c_str(), (g_storageDir + L"\\skyglass.old.log").c_str(), MOVEFILE_REPLACE_EXISTING);
    FILE* f = nullptr;
    if (_wfopen_s(&f, path.c_str(), L"a, ccs=UTF-8") == 0 && f) {
        SYSTEMTIME st;
        GetLocalTime(&st);
        fwprintf(f, L"%02d:%02d:%02d.%03d [%lu] %s\n", st.wHour, st.wMinute, st.wSecond,
                 st.wMilliseconds, GetCurrentThreadId(), buf);
        fclose(f);
    }
}

#define LOG(...) LogMsg(__VA_ARGS__)


// No exception may escape: we are running inside Explorer.
template <typename F>
static bool Guard(const wchar_t* where, F&& fn) {
    try {
        fn();
        return true;
    } catch (winrt::hresult_error const& e) {
        LOG(L"%s: hresult %08X %s", where, (unsigned)e.code(), e.message().c_str());
    } catch (std::exception const& e) {
        LOG(L"%s: std::exception %S", where, e.what());
    } catch (...) {
        LOG(L"%s: unknown exception", where);
    }
    return false;
}

// ============================================================================
// Settings
// ============================================================================

struct Settings {
    std::wstring language = L"auto";
    std::wstring locationMode = L"auto";
    std::wstring city;
    bool showCityName = true;
    bool showAirQuality = true;
    std::wstring temperatureUnit = L"auto";
    std::wstring windUnit = L"auto";
    std::wstring pressureUnit = L"auto";
    bool skyBehindIcons = true;
    int capsuleOffset = 6;
    int frameRate = 0;  // 0 = auto, based on the power source
    bool debugLog = false;
};

static Settings g_settings;
static std::mutex g_settingsMutex;
// UI languages. The order is the column order of every table below.
enum Lang { L_EN, L_RU, L_DE, L_FR, L_ES, L_PT, L_IT, L_PL, L_TR, L_UK, L_ZH, L_JA, L_KO, L_VI, L_COUNT };
// Setting values and the language code sent to the geocoding services.
static const wchar_t* const kLangCodes[L_COUNT] = {L"en", L"ru", L"de", L"fr", L"es", L"pt", L"it", L"pl", L"tr", L"uk", L"zh", L"ja", L"ko", L"vi"};
// For DirectWrite: picks the right CJK glyph forms from the system font fallback.
static const wchar_t* const kLangLocales[L_COUNT] = {L"en-US", L"ru-RU", L"de-DE", L"fr-FR", L"es-ES", L"pt-BR", L"it-IT", L"pl-PL", L"tr-TR", L"uk-UA", L"zh-CN", L"ja-JP", L"ko-KR", L"vi-VN"};
static std::atomic<int> g_lang{L_EN};

// "Same as Windows": the Windows display language, English if it isn't one of ours.
static int WindowsLang() {
    LANGID id = GetUserDefaultUILanguage();
    switch (PRIMARYLANGID(id)) {
        case LANG_RUSSIAN: return L_RU;
        case LANG_GERMAN: return L_DE;
        case LANG_FRENCH: return L_FR;
        case LANG_SPANISH: return L_ES;
        case LANG_PORTUGUESE: return L_PT;
        case LANG_ITALIAN: return L_IT;
        case LANG_POLISH: return L_PL;
        case LANG_TURKISH: return L_TR;
        case LANG_UKRAINIAN: return L_UK;
        case LANG_JAPANESE: return L_JA;
        case LANG_KOREAN: return L_KO;
        case LANG_VIETNAMESE: return L_VI;
        case LANG_CHINESE:  // Simplified only; Traditional readers get English
            return SUBLANGID(id) == SUBLANG_CHINESE_SIMPLIFIED || SUBLANGID(id) == SUBLANG_CHINESE_SINGAPORE ? L_ZH : L_EN;
    }
    return L_EN;
}

static std::wstring ReadStr(const wchar_t* name) {
    return WindhawkUtils::StringSetting::make(name).get();
}

static void LoadSettings() {
    Settings s;
    s.language = ReadStr(L"language");
    s.locationMode = ReadStr(L"locationMode");
    s.city = ReadStr(L"city");
    s.showCityName = Wh_GetIntSetting(L"showCityName") != 0;
    s.showAirQuality = Wh_GetIntSetting(L"showAirQuality") != 0;
    s.temperatureUnit = ReadStr(L"temperatureUnit");
    s.windUnit = ReadStr(L"windUnit");
    s.pressureUnit = ReadStr(L"pressureUnit");
    s.skyBehindIcons = Wh_GetIntSetting(L"skyBehindIcons") != 0;
    s.capsuleOffset = std::clamp(Wh_GetIntSetting(L"capsuleOffset"), 0, 400);
    // auto: 60 fps on AC power, 30 on battery; smooth: always 60; economy: always 30.
    auto fr = ReadStr(L"frameRateMode");
    s.frameRate = fr == L"smooth" ? 60 : fr == L"economy" ? 30 : 0;
    s.debugLog = Wh_GetIntSetting(L"debugLog") != 0;
    if (s.language.empty()) s.language = L"auto";
    if (s.locationMode.empty()) s.locationMode = L"auto";
    int lang = WindowsLang();
    for (int i = 0; i < L_COUNT; i++)
        if (s.language == kLangCodes[i]) lang = i;
    g_lang = lang;
    std::lock_guard lock(g_settingsMutex);
    g_settings = s;
    g_debugLog = s.debugLog || GetFileAttributesW((g_storageDir + L"\\debug.flag").c_str()) != INVALID_FILE_ATTRIBUTES;
}

// Debug switches: a dev-<name>.flag file in the mod's storage folder.
// Only when the debug log is enabled, so for regular users the mod doesn't
// check files on disk twice a second.
static bool DevFlag(const wchar_t* name) {
    if (!g_debugLog || g_storageDir.empty()) return false;
    return GetFileAttributesW((g_storageDir + L"\\dev-" + name + L".flag").c_str()) != INVALID_FILE_ATTRIBUTES;
}

static bool g_perfLog = false;  // frame timings to the log (dev-perf flag)

static Settings CurrentSettings() {
    std::lock_guard lock(g_settingsMutex);
    return g_settings;
}

// ============================================================================
// Language and units
// ============================================================================

// Computed in LoadSettings: the panel asks for every string, dozens of times per frame.
static int CurLang() { return g_lang; }
static bool IsRussian() { return g_lang == L_RU; }
static const wchar_t* LangCode() { return kLangCodes[CurLang()]; }

static std::wstring RegionCountry() {
    wchar_t name[LOCALE_NAME_MAX_LENGTH]{};
    GetUserDefaultLocaleName(name, LOCALE_NAME_MAX_LENGTH);
    std::wstring s = name;
    auto dash = s.find(L'-');
    return dash == std::wstring::npos ? L"" : s.substr(dash + 1);
}

enum class TempUnit { C, F };
enum class WindUnit { Ms, Kmh, Mph };
enum class PressUnit { MmHg, HPa, InHg };

static TempUnit CurTempUnit() {
    auto s = CurrentSettings();
    if (s.temperatureUnit == L"c") return TempUnit::C;
    if (s.temperatureUnit == L"f") return TempUnit::F;
    auto c = RegionCountry();
    return (c == L"US" || c == L"LR" || c == L"MM" || c == L"BS" || c == L"KY" || c == L"PW") ? TempUnit::F : TempUnit::C;
}

static WindUnit CurWindUnit() {
    auto s = CurrentSettings();
    if (s.windUnit == L"ms") return WindUnit::Ms;
    if (s.windUnit == L"kmh") return WindUnit::Kmh;
    if (s.windUnit == L"mph") return WindUnit::Mph;
    auto c = RegionCountry();
    if (c == L"US" || c == L"GB") return WindUnit::Mph;
    if (c == L"RU" || c == L"BY" || c == L"KZ" || c == L"UA" || c == L"" ) return WindUnit::Ms;
    return IsRussian() ? WindUnit::Ms : WindUnit::Kmh;
}

static PressUnit CurPressUnit() {
    auto s = CurrentSettings();
    if (s.pressureUnit == L"mmhg") return PressUnit::MmHg;
    if (s.pressureUnit == L"hpa") return PressUnit::HPa;
    if (s.pressureUnit == L"inhg") return PressUnit::InHg;
    auto c = RegionCountry();
    if (c == L"US") return PressUnit::InHg;
    if (c == L"RU" || c == L"BY" || c == L"KZ" || c == L"UA") return PressUnit::MmHg;
    return IsRussian() ? PressUnit::MmHg : PressUnit::HPa;
}

// UI strings, one row per language (in Lang order).
enum StrId {
    S_FEELS, S_WIND, S_HUMIDITY, S_PRESSURE, S_UV, S_VISIBILITY, S_SUN, S_HOURLY, S_WEEK,
    S_NOW, S_TODAY, S_TOMORROW, S_UPDATED, S_NO_CONNECTION, S_LOADING, S_GUSTS, S_SUNSET,
    S_VERY_HUMID, S_DRY, S_COMFORT, S_POOR, S_MEDIUM, S_EXCELLENT, S_KM, S_REFRESH,
    S_PREVIEW, S_RAINBOW, S_AURORA, S_METEORS, S_HAIL, S_BLIZZARD,
    S_HERE, S_UV_LOW, S_UV_MOD, S_UV_HIGH, S_UV_VHIGH, S_UV_EXT, S_SETTINGS_HINT, S_SET_CITY, S_PER_HOUR,
    S_AIR, S_AQI_GOOD, S_AQI_MOD, S_AQI_SENS, S_AQI_BAD, S_AQI_VBAD, S_AQI_HAZ, S_COUNT
};

static const wchar_t* const kStrings[L_COUNT][S_COUNT] = {
    {L"Feels like", L"Wind", L"Humidity", L"Pressure", L"UV index", L"Visibility", L"Sun", L"HOURLY FORECAST", L"7-DAY FORECAST",
     L"Now", L"Today", L"Tomorrow", L"Updated at", L"No connection", L"Loading…", L"gusts", L"sunset",
     L"Very humid", L"Dry", L"Comfortable", L"Poor", L"Moderate", L"Excellent", L"km", L"Refresh weather",
     L"Preview", L"Rainbow", L"Northern lights", L"Meteors", L"Hail", L"Blizzard",
     L"Here", L"low", L"moderate", L"high", L"very high", L"extreme", L"Settings: Windhawk → Skyglass", L"Set your city", L"/h", L"Air quality", L"Good", L"Moderate", L"Unhealthy for some", L"Unhealthy", L"Very unhealthy", L"Hazardous"},
    {L"Ощущается как", L"Ветер", L"Влажность", L"Давление", L"УФ-индекс", L"Видимость", L"Солнце", L"ПОЧАСОВОЙ ПРОГНОЗ", L"НА НЕДЕЛЮ",
     L"Сейчас", L"Сегодня", L"Завтра", L"Обновлено в", L"Нет связи", L"Загрузка…", L"порывы", L"закат",
     L"Очень влажно", L"Сухо", L"Комфортно", L"Плохая", L"Средняя", L"Отличная", L"км", L"Обновить погоду",
     L"Показ эффекта", L"Радуга", L"Северное сияние", L"Метеоры", L"Град", L"Метель",
     L"Здесь", L"низкий", L"умеренный", L"высокий", L"очень высокий", L"экстремальный", L"Настройки: Windhawk → Skyglass", L"Укажите город", L"/ч", L"Качество воздуха", L"Хорошее", L"Умеренное", L"Вредно для уязвимых", L"Вредное", L"Очень вредное", L"Опасное"},
    {L"Gefühlt", L"Wind", L"Luftfeuchte", L"Luftdruck", L"UV-Index", L"Sichtweite", L"Sonne", L"STÜNDLICH", L"7 TAGE",
     L"Jetzt", L"Heute", L"Morgen", L"Stand", L"Offline", L"Lädt…", L"Böen", L"Untergang",
     L"Sehr feucht", L"Trocken", L"Angenehm", L"Schlecht", L"Mittel", L"Sehr gut", L"km", L"Wetter aktualisieren",
     L"Vorschau", L"Regenbogen", L"Polarlicht", L"Meteore", L"Hagel", L"Schneesturm",
     L"Hier", L"niedrig", L"mäßig", L"hoch", L"sehr hoch", L"extrem", L"Einstellungen: Windhawk → Skyglass", L"Stadt festlegen", L"/h", L"Luftqualität", L"Gut", L"Mäßig", L"Für Empfindliche ungesund", L"Ungesund", L"Sehr ungesund", L"Gefährlich"},
    {L"Ressenti", L"Vent", L"Humidité", L"Pression", L"Indice UV", L"Visibilité", L"Soleil", L"HEURE PAR HEURE", L"7 JOURS",
     L"Maint.", L"Aujourd’hui", L"Demain", L"Mis à jour à", L"Hors ligne", L"Chargement…", L"rafales", L"coucher",
     L"Très humide", L"Sec", L"Agréable", L"Mauvaise", L"Moyenne", L"Excellente", L"km", L"Actualiser la météo",
     L"Aperçu", L"Arc-en-ciel", L"Aurore boréale", L"Météores", L"Grêle", L"Blizzard",
     L"Ici", L"faible", L"modéré", L"élevé", L"très élevé", L"extrême", L"Réglages : Windhawk → Skyglass", L"Choisir une ville", L"/h", L"Qualité de l’air", L"Bonne", L"Modérée", L"Mauvaise pour sensibles", L"Mauvaise", L"Très mauvaise", L"Dangereuse"},
    {L"Sensación", L"Viento", L"Humedad", L"Presión", L"Índice UV", L"Visibilidad", L"Sol", L"POR HORAS", L"7 DÍAS",
     L"Ahora", L"Hoy", L"Mañana", L"Actualizado a las", L"Sin conexión", L"Cargando…", L"ráfagas", L"puesta",
     L"Muy húmedo", L"Seco", L"Agradable", L"Mala", L"Media", L"Excelente", L"km", L"Actualizar el tiempo",
     L"Vista previa", L"Arcoíris", L"Aurora boreal", L"Meteoros", L"Granizo", L"Ventisca",
     L"Aquí", L"bajo", L"moderado", L"alto", L"muy alto", L"extremo", L"Ajustes: Windhawk → Skyglass", L"Indica tu ciudad", L"/h", L"Calidad del aire", L"Buena", L"Moderada", L"Dañina para sensibles", L"Dañina", L"Muy dañina", L"Peligrosa"},
    {L"Sensação", L"Vento", L"Umidade", L"Pressão", L"Índice UV", L"Visibilidade", L"Sol", L"POR HORA", L"7 DIAS",
     L"Agora", L"Hoje", L"Amanhã", L"Atualizado às", L"Sem conexão", L"Carregando…", L"rajadas", L"pôr do sol",
     L"Muito úmido", L"Seco", L"Agradável", L"Ruim", L"Média", L"Excelente", L"km", L"Atualizar o tempo",
     L"Prévia", L"Arco-íris", L"Aurora boreal", L"Meteoros", L"Granizo", L"Nevasca",
     L"Aqui", L"baixo", L"moderado", L"alto", L"muito alto", L"extremo", L"Configurações: Windhawk → Skyglass", L"Defina a cidade", L"/h", L"Qualidade do ar", L"Boa", L"Moderada", L"Ruim para sensíveis", L"Ruim", L"Muito ruim", L"Perigosa"},
    {L"Percepita", L"Vento", L"Umidità", L"Pressione", L"Indice UV", L"Visibilità", L"Sole", L"ORA PER ORA", L"7 GIORNI",
     L"Ora", L"Oggi", L"Domani", L"Aggiornato alle", L"Non connesso", L"Caricamento…", L"raffiche", L"tramonto",
     L"Molto umido", L"Secco", L"Gradevole", L"Scarsa", L"Media", L"Ottima", L"km", L"Aggiorna il meteo",
     L"Anteprima", L"Arcobaleno", L"Aurora boreale", L"Meteore", L"Grandine", L"Bufera di neve",
     L"Qui", L"basso", L"moderato", L"alto", L"molto alto", L"estremo", L"Impostazioni: Windhawk → Skyglass", L"Imposta la città", L"/h", L"Qualità dell’aria", L"Buona", L"Moderata", L"Nociva per i sensibili", L"Nociva", L"Molto nociva", L"Pericolosa"},
    {L"Odczuwalna", L"Wiatr", L"Wilgotność", L"Ciśnienie", L"Indeks UV", L"Widoczność", L"Słońce", L"CO GODZINĘ", L"7 DNI",
     L"Teraz", L"Dziś", L"Jutro", L"Aktualizacja", L"Brak połączenia", L"Ładowanie…", L"porywy", L"zachód",
     L"Bardzo wilgotno", L"Sucho", L"Komfortowo", L"Słaba", L"Średnia", L"Doskonała", L"km", L"Odśwież pogodę",
     L"Podgląd", L"Tęcza", L"Zorza polarna", L"Meteory", L"Grad", L"Zamieć",
     L"Tutaj", L"niski", L"umiarkowany", L"wysoki", L"bardzo wysoki", L"ekstremalny", L"Ustawienia: Windhawk → Skyglass", L"Podaj miasto", L"/h", L"Jakość powietrza", L"Dobra", L"Umiarkowana", L"Szkodliwa dla wrażliwych", L"Szkodliwa", L"Bardzo szkodliwa", L"Niebezpieczna"},
    {L"Hissedilen", L"Rüzgar", L"Nem", L"Basınç", L"UV indeksi", L"Görüş", L"Güneş", L"SAATLİK", L"7 GÜNLÜK",
     L"Şimdi", L"Bugün", L"Yarın", L"Güncelleme", L"Bağlantı yok", L"Yükleniyor…", L"hamle", L"gün batımı",
     L"Çok nemli", L"Kuru", L"Rahat", L"Kötü", L"Orta", L"Mükemmel", L"km", L"Hava durumunu yenile",
     L"Önizleme", L"Gökkuşağı", L"Kuzey ışıkları", L"Meteorlar", L"Dolu", L"Tipi",
     L"Burası", L"düşük", L"orta", L"yüksek", L"çok yüksek", L"aşırı", L"Ayarlar: Windhawk → Skyglass", L"Şehrinizi girin", L"/sa", L"Hava kalitesi", L"İyi", L"Orta", L"Hassaslar için sağlıksız", L"Sağlıksız", L"Çok sağlıksız", L"Tehlikeli"},
    {L"Відчувається як", L"Вітер", L"Вологість", L"Тиск", L"УФ-індекс", L"Видимість", L"Сонце", L"ПОГОДИННИЙ ПРОГНОЗ", L"НА ТИЖДЕНЬ",
     L"Зараз", L"Сьогодні", L"Завтра", L"Оновлено о", L"Немає зв’язку", L"Завантаження…", L"пориви", L"захід",
     L"Дуже волого", L"Сухо", L"Комфортно", L"Погана", L"Середня", L"Відмінна", L"км", L"Оновити погоду",
     L"Показ ефекту", L"Веселка", L"Північне сяйво", L"Метеори", L"Град", L"Хуртовина",
     L"Тут", L"низький", L"помірний", L"високий", L"дуже високий", L"екстремальний", L"Налаштування: Windhawk → Skyglass", L"Вкажіть місто", L"/год", L"Якість повітря", L"Добра", L"Помірна", L"Шкідлива для вразливих", L"Шкідлива", L"Дуже шкідлива", L"Небезпечна"},
    {L"体感", L"风", L"湿度", L"气压", L"紫外线指数", L"能见度", L"太阳", L"逐小时预报", L"7 日预报",
     L"现在", L"今天", L"明天", L"更新于", L"无网络连接", L"加载中…", L"阵风", L"日落",
     L"非常潮湿", L"干燥", L"舒适", L"差", L"中等", L"极佳", L"公里", L"刷新天气",
     L"预览", L"彩虹", L"极光", L"流星", L"冰雹", L"暴风雪",
     L"当前位置", L"低", L"中等", L"高", L"很高", L"极高", L"设置：Windhawk → Skyglass", L"请设置城市", L"/小时", L"空气质量", L"优", L"良", L"对敏感人群不健康", L"不健康", L"非常不健康", L"危险"},
    {L"体感", L"風", L"湿度", L"気圧", L"UV指数", L"視程", L"太陽", L"1時間ごとの予報", L"7日間の予報",
     L"現在", L"今日", L"明日", L"更新", L"オフライン", L"読み込み中…", L"突風", L"日の入り",
     L"多湿", L"乾燥", L"快適", L"悪い", L"普通", L"良好", L"km", L"天気を更新",
     L"プレビュー", L"虹", L"オーロラ", L"流星", L"ひょう", L"吹雪",
     L"現在地", L"弱い", L"中程度", L"強い", L"非常に強い", L"極端に強い", L"設定: Windhawk → Skyglass", L"都市を設定", L"/時", L"大気質", L"良好", L"普通", L"敏感な人に不健康", L"不健康", L"非常に不健康", L"危険"},
    {L"체감", L"바람", L"습도", L"기압", L"자외선 지수", L"가시거리", L"해", L"시간별 예보", L"7일 예보",
     L"지금", L"오늘", L"내일", L"업데이트", L"연결 없음", L"불러오는 중…", L"돌풍", L"일몰",
     L"매우 습함", L"건조", L"쾌적", L"나쁨", L"보통", L"좋음", L"km", L"날씨 새로 고침",
     L"미리 보기", L"무지개", L"오로라", L"유성", L"우박", L"눈보라",
     L"현재 위치", L"낮음", L"보통", L"높음", L"매우 높음", L"위험", L"설정: Windhawk → Skyglass", L"도시 설정", L"/시", L"대기질", L"좋음", L"보통", L"민감군 나쁨", L"나쁨", L"매우 나쁨", L"위험"},
    {L"Cảm giác", L"Gió", L"Độ ẩm", L"Áp suất", L"Chỉ số UV", L"Tầm nhìn", L"Mặt trời", L"THEO GIỜ", L"7 NGÀY",
     L"Bây giờ", L"Hôm nay", L"Ngày mai", L"Cập nhật lúc", L"Mất kết nối", L"Đang tải…", L"giật", L"hoàng hôn",
     L"Rất ẩm", L"Khô", L"Dễ chịu", L"Kém", L"Trung bình", L"Rất tốt", L"km", L"Cập nhật thời tiết",
     L"Xem trước", L"Cầu vồng", L"Cực quang", L"Sao băng", L"Mưa đá", L"Bão tuyết",
     L"Tại đây", L"thấp", L"trung bình", L"cao", L"rất cao", L"cực cao", L"Cài đặt: Windhawk → Skyglass", L"Chọn thành phố", L"/giờ", L"Chất lượng không khí", L"Tốt", L"Trung bình", L"Không tốt cho nhóm nhạy cảm", L"Không tốt", L"Rất không tốt", L"Nguy hại"},
};

static const wchar_t* T(StrId id) { return kStrings[CurLang()][id]; }

// Decimal comma where the language writes one ("1,5 km").
static void LocalDecimal(wchar_t* s) {
    int l = CurLang();
    if (l == L_EN || l == L_ZH || l == L_JA || l == L_KO) return;
    for (; *s; s++)
        if (*s == L'.') *s = L',';
}

// ============================================================================
// Sky: sun, moon, color (port of sky-core.js from SkyWidget)
// ============================================================================

static constexpr double PI = 3.14159265358979323846;
static constexpr double D2R = PI / 180.0;
static constexpr double HOUR_MS = 3600000.0;

static double Clamp01(double v) { return v < 0 ? 0 : v > 1 ? 1 : v; }
static double Smooth(double k) { return k * k * (3 - 2 * k); }

struct RGBf {
    double r = 0, g = 0, b = 0;
};
static RGBf Mix(RGBf a, RGBf b, double k) { return {a.r + (b.r - a.r) * k, a.g + (b.g - a.g) * k, a.b + (b.b - a.b) * k}; }
static D2D1_COLOR_F Col(RGBf c, double a = 1) { return D2D1::ColorF((float)(c.r / 255), (float)(c.g / 255), (float)(c.b / 255), (float)a); }
static D2D1_COLOR_F Col(int r, int g, int b, double a = 1) { return D2D1::ColorF(r / 255.f, g / 255.f, b / 255.f, (float)a); }

static const RGBf NIGHT{24, 31, 58}, DAWN{236, 176, 180}, DAYC{150, 198, 240}, DUSK{243, 168, 120};

// Milliseconds of UNIX time.
static double NowMs() {
    using namespace std::chrono;
    return (double)duration_cast<milliseconds>(system_clock::now().time_since_epoch()).count();
}

// For animations and intervals: doesn't jump when Windows sets the clock back
// (otherwise the animation would freeze for the same number of seconds).
static double MonoMs() {
    using namespace std::chrono;
    return duration<double, std::milli>(steady_clock::now().time_since_epoch()).count();
}

struct SunTimes {
    bool polar = false;
    bool polarDay = false;
    double rise = 0, set = 0;  // ms
};

static SunTimes SunTimesAt(double nowMs, double lat, double lon) {
    const double R2D = 180.0 / PI;
    double jd = nowMs / 86400000.0 + 2440587.5;
    double n = std::round(jd - 2451545.0 + 0.0008 + lon / 360);
    double jStar = n + 0.0009 - lon / 360;
    double m = std::fmod(357.5291 + 0.98560028 * jStar, 360);
    double mr = m * D2R;
    double c = 1.9148 * std::sin(mr) + 0.02 * std::sin(2 * mr) + 0.0003 * std::sin(3 * mr);
    double lambda = std::fmod(m + c + 180 + 102.9372, 360);
    double lr = lambda * D2R;
    double jTransit = 2451545.0 + jStar + 0.0053 * std::sin(mr) - 0.0069 * std::sin(2 * lr);
    double sinDec = std::sin(lr) * std::sin(23.4397 * D2R);
    double cosDec = std::cos(std::asin(sinDec));
    double cosOmega = (std::sin(-0.833 * D2R) - std::sin(lat * D2R) * sinDec) / (std::cos(lat * D2R) * cosDec);
    SunTimes t;
    if (cosOmega >= 1) { t.polar = true; t.polarDay = false; return t; }
    if (cosOmega <= -1) { t.polar = true; t.polarDay = true; return t; }
    double omega = std::acos(cosOmega) * R2D;
    auto toMs = [](double j) { return (j - 2440587.5) * 86400000.0; };
    t.rise = toMs(jTransit - omega / 360);
    t.set = toMs(jTransit + omega / 360);
    return t;
}

struct SunEvent {
    bool valid = false;
    bool rise = false;
    double minutes = 0;  // negative = still ahead
};

static SunEvent NearestSunEvent(double nowMs, double lat, double lon) {
    auto t = SunTimesAt(nowMs, lat, lon);
    SunEvent e;
    if (t.polar) return e;
    double r = (nowMs - t.rise) / 60000.0, s = (nowMs - t.set) / 60000.0;
    e.valid = true;
    if (std::abs(r) < std::abs(s)) { e.rise = true; e.minutes = r; }
    else { e.rise = false; e.minutes = s; }
    return e;
}

static double SunElevation(double nowMs, double lat, double lon) {
    time_t secs = (time_t)(nowMs / 1000);
    tm g{};
    gmtime_s(&g, &secs);
    tm jan1{};
    jan1.tm_year = g.tm_year;
    jan1.tm_mday = 1;
    double yearStart = (double)_mkgmtime(&jan1) * 1000.0;
    double day = (nowMs - yearStart) / 86400000.0;
    double dec = -23.44 * std::cos(2 * PI * (day + 10) / 365) * D2R;
    double b = 2 * PI * (day - 81) / 364;
    double eotMin = 9.87 * std::sin(2 * b) - 7.53 * std::cos(b) - 1.5 * std::sin(b);
    double hour = (g.tm_hour + (g.tm_min + eotMin) / 60.0 + lon / 15 - 12) * 15 * D2R;
    return std::asin(std::sin(lat * D2R) * std::sin(dec) + std::cos(lat * D2R) * std::cos(dec) * std::cos(hour)) / D2R;
}

// Moon phase 0..1 (0 = new moon, 0.5 = full moon) from the Moon's elongation from
// the Sun: main terms of the lunar theory from Meeus, "Astronomical Algorithms", ch. 47.
// Checked against the new and full moons of 2026: the error is at most 6 minutes
// (the mean synodic month is off by up to 15 hours).
static double MoonPhase(double nowMs) {
    auto norm = [](double d) { d = std::fmod(d, 360.0); return d < 0 ? d + 360 : d; };
    auto sn = [](double d) { return std::sin(d * PI / 180); };
    double T = (nowMs / 86400000.0 + 2440587.5 - 2451545.0) / 36525;
    double D = norm(297.8501921 + 445267.1114034 * T), M = norm(357.5291092 + 35999.0502909 * T);
    double Mp = norm(134.9633964 + 477198.8675055 * T), F = norm(93.2720950 + 483202.0175233 * T);
    double sun = 280.46646 + 36000.76983 * T + (1.914602 - 0.004817 * T) * sn(M) + 0.019993 * sn(2 * M);
    double moon = 218.3164477 + 481267.88123421 * T + 6.288774 * sn(Mp) + 1.274027 * sn(2 * D - Mp) + 0.658314 * sn(2 * D) +
                  0.213618 * sn(2 * Mp) - 0.185116 * sn(M) - 0.114332 * sn(2 * F) + 0.058793 * sn(2 * D - 2 * Mp) +
                  0.057066 * sn(2 * D - M - Mp) + 0.053322 * sn(2 * D + Mp) + 0.045758 * sn(2 * D - M) -
                  0.040923 * sn(M - Mp) - 0.034720 * sn(D) - 0.030383 * sn(M + Mp);
    return norm(moon - sun) / 360;
}

struct Sky {
    bool night = true;
    RGBf color = NIGHT;
    double phase = 0;
    std::optional<double> sun, moon;  // 0 = sunrise, 1 = sunset
    double glow = 0;
    bool glowLeft = false;
    double stars = 0;
    SunEvent event;
    double sunrise = 0, sunset = 0;
};

static Sky SkyAt(double nowMs, double lat, double lon) {
    Sky s;
    s.phase = MoonPhase(nowMs);
    auto t = SunTimesAt(nowMs, lat, lon);
    if (t.polar) {
        s.night = !t.polarDay;
        s.color = s.night ? NIGHT : DAYC;
        if (s.night) s.moon = 0.5; else s.sun = 0.5;
        s.stars = s.night ? 1 : 0;
        return s;
    }
    double ms = nowMs, rise = t.rise, set = t.set;
    s.night = ms < rise || ms >= set;
    struct Stop { double at; RGBf c; };
    const Stop stops[] = {
        {rise - 0.9 * HOUR_MS, NIGHT}, {rise - 0.4 * HOUR_MS, {96, 82, 130}}, {rise, DAWN},
        {rise + 0.35 * HOUR_MS, {206, 200, 228}}, {rise + 0.8 * HOUR_MS, DAYC},
        {set - 0.8 * HOUR_MS, DAYC}, {set - 0.3 * HOUR_MS, {214, 186, 206}}, {set, DUSK},
        {set + 0.4 * HOUR_MS, {92, 72, 118}}, {set + 0.9 * HOUR_MS, NIGHT},
    };
    s.color = NIGHT;
    if (ms > stops[4].at && ms < stops[5].at) s.color = DAYC;
    for (int i = 1; i < 10; i++) {
        if (ms >= stops[i - 1].at && ms <= stops[i].at) {
            s.color = Mix(stops[i - 1].c, stops[i].c, Smooth((ms - stops[i - 1].at) / (stops[i].at - stops[i - 1].at)));
            break;
        }
    }
    double dayLen = set - rise;
    double moonLen = dayLen + ((24 * HOUR_MS - 2 * dayLen) * (1 - std::cos(2 * PI * s.phase))) / 2;
    double transit = (rise + set) / 2 + s.phase * 24 * HOUR_MS;
    double since = std::fmod(std::fmod(ms - (transit - moonLen / 2), 24 * HOUR_MS) + 48 * HOUR_MS, 24 * HOUR_MS);
    if (since > 12 * HOUR_MS + moonLen / 2) since -= 24 * HOUR_MS;
    auto nearE = [&](double e) { return Smooth(Clamp01(1 - std::abs(ms - e) / (0.75 * HOUR_MS))); };
    s.sun = (ms - rise) / dayLen;
    s.moon = since / moonLen;
    s.glow = std::max(nearE(rise), nearE(set));
    s.glowLeft = std::abs(ms - rise) < std::abs(ms - set);
    s.stars = s.night ? Clamp01((ms < rise ? rise - ms : ms - set) / (0.6 * HOUR_MS)) : 0;
    s.event = NearestSunEvent(nowMs, lat, lon);
    s.sunrise = rise;
    s.sunset = set;
    return s;
}

// ============================================================================
// Weather
// ============================================================================

struct SkyWeather {
    double cover = 0, rain = 0, snow = 0, fog = 0, haze = 0, wind = 0, windFrom = 270;
    bool drizzle = false, freezing = false, thunder = false, hail = false, blizzard = false, rainbow = false;
    double aurora = 0, meteors = 0;
    bool operator==(const SkyWeather& o) const {
        return std::abs(cover - o.cover) < 1e-6 && std::abs(rain - o.rain) < 1e-6 && std::abs(snow - o.snow) < 1e-6 &&
               std::abs(fog - o.fog) < 1e-6 && std::abs(haze - o.haze) < 1e-6 && std::abs(wind - o.wind) < 1e-6 &&
               std::abs(windFrom - o.windFrom) < 1e-6 && drizzle == o.drizzle && freezing == o.freezing &&
               thunder == o.thunder && hail == o.hail && blizzard == o.blizzard && rainbow == o.rainbow &&
               std::abs(aurora - o.aurora) < 1e-6 && std::abs(meteors - o.meteors) < 1e-6;
    }
};

// Same kind of weather? Same phenomena and nearly the same cloud cover: then the scene
// is adjusted on the fly; otherwise the old sky dissolves into the new one.
static bool SameKind(const SkyWeather& a, const SkyWeather& b) {
    auto flags = [](const SkyWeather& w) {
        return std::to_string(w.rain > 0) + std::to_string(w.drizzle) + std::to_string(w.snow > 0) +
               std::to_string(w.fog > 0) + std::to_string(w.haze > 0) + std::to_string(w.thunder) +
               std::to_string(w.hail) + std::to_string(w.blizzard) + std::to_string(w.freezing) +
               std::to_string(w.rainbow) + std::to_string(w.aurora > 0) + std::to_string(w.meteors > 0);
    };
    return flags(a) == flags(b) && std::abs(a.cover - b.cover) < 0.25 && std::abs(a.rain - b.rain) < 0.3 &&
           std::abs(a.snow - b.snow) < 0.3;
}

struct CurrentW {
    double temp = NAN, feels = NAN, humidity = NAN, pressure = NAN, wind = 0, gusts = 0, windFrom = 0, cloud = 0,
           visibility = 20000, uv = 0, precipitation = 0, rain = 0, showers = 0, snowfall = 0;
    int code = 0;
    bool isDay = true;
};

struct HourW {
    double t = 0, temp = 0;
    int code = 0, pop = -1;
    bool isDay = true;
    CurrentW c;         // everything the forecast says about this hour (what the panel shows when you tap it)
    bool full = false;  // `c` is filled in (old cached answers only have the fields above)
};

struct DayW {
    double t = 0, max = 0, min = 0, sunrise = 0, sunset = 0, uv = 0;
    int code = 0, pop = -1;
};

struct Place {
    double lat = NAN, lon = NAN;
    std::wstring name;
    std::wstring lang;      // the language the name was looked up in
    int64_t id = 0;         // City mode: the Open-Meteo (GeoNames) id of the city
    bool resolved = false;  // City mode: the name lookup for `lang` got its answers
    bool valid() const { return !std::isnan(lat) && !std::isnan(lon); }
};

struct WeatherData {
    bool valid = false;
    double fetchedAt = 0;
    Place place;
    CurrentW cur;
    std::vector<HourW> hourly;
    std::vector<DayW> daily;
    SkyWeather sky;
    double kp = 0;
    double aqi = NAN, pm25 = NAN, pm10 = NAN;  // air quality (US AQI, µg/m³); NAN = not shown
    double aqiAt = 0;                          // when it was read: an old reading is not shown
    bool error = false;
    double utcOffset = NAN;  // the place's offset from UTC in seconds (from the Open-Meteo response)
    bool noPlace = false;  // place unknown (geolocation off, city not found)
    // Effect preview
    bool demo = false;
    double timeShiftMs = 0;
};

static SkyWeather WeatherFromCurrent(const CurrentW& c) {
    SkyWeather w;
    int code = c.code;
    w.cover = Clamp01(c.cloud / 100);
    w.wind = std::max(c.wind, c.gusts * 0.6);
    w.windFrom = c.windFrom;
    double rainMm = c.rain + c.showers;
    if (code == 45 || code == 48) w.fog = 1;
    if (code >= 51 && code <= 57) {
        w.drizzle = true;
        w.rain = (code == 51 || code == 56) ? 0.3 : code == 53 ? 0.5 : 0.75;
        w.freezing = code >= 56;
    }
    if ((code >= 61 && code <= 67) || (code >= 80 && code <= 82)) {
        double strength = (code == 61 || code == 66 || code == 80) ? 0.4 : (code == 63 || code == 81) ? 0.65 : 1;
        w.rain = std::max(strength, Clamp01(rainMm / 6));
        w.freezing = code == 66 || code == 67;
    }
    if ((code >= 71 && code <= 77) || code == 85 || code == 86) {
        w.snow = (code == 71 || code == 77 || code == 85) ? 0.4 : code == 73 ? 0.65 : 1;
    }
    if (code >= 95) {
        w.thunder = true;
        w.rain = std::max(w.rain, 0.75);
    }
    if (c.snowfall > 0 && rainMm > 0) {
        w.snow = std::max(w.snow, 0.4);
        w.rain = std::max(w.rain, 0.35);
    }
    if (!w.fog && !w.rain && !w.snow && c.visibility < 5000) w.haze = Clamp01((5000 - c.visibility) / 4000);
    w.hail = code == 96 || code == 99;
    w.blizzard = w.snow > 0 && w.wind >= 10;
    return w;
}

static double GeomagLat(double lat, double lon) {
    double pLat = 80.8 * D2R, pLon = -72.7 * D2R;
    return std::asin(std::sin(lat * D2R) * std::sin(pLat) + std::cos(lat * D2R) * std::cos(pLat) * std::cos(lon * D2R - pLon)) / D2R;
}

static double AuroraStrength(double kp, double lat, double lon) {
    double over = std::abs(GeomagLat(lat, lon)) - (66.5 - 2.05 * kp);
    return over < 0 ? 0 : Clamp01(0.25 + over / 6);
}

static double MeteorRate(double nowMs) {
    const double showers[6][4] = {{1, 3, 80, 0.6}, {4, 22, 18, 1.5}, {8, 12, 100, 2.5},
                                  {10, 21, 20, 2}, {11, 17, 15, 1.5}, {12, 14, 150, 1.5}};
    time_t secs = (time_t)(nowMs / 1000);
    tm g{};
    gmtime_s(&g, &secs);
    double zhr = 0;
    for (auto& sh : showers) {
        for (int dy = -1; dy <= 1; dy++) {
            tm p{};
            p.tm_year = g.tm_year + dy;
            p.tm_mon = (int)sh[0] - 1;
            p.tm_mday = (int)sh[1];
            double peak = (double)_mkgmtime(&p) * 1000.0;
            double days = (nowMs - peak) / 86400000.0;
            zhr += sh[2] * std::exp(-(days * days) / (2 * sh[3] * sh[3]));
        }
    }
    double perHour = zhr * 0.3;
    return perHour >= 1 ? perHour : 0;
}

static SkyWeather WithSkyEvents(SkyWeather w, double lat, double lon, double nowMs, double kp, double rainLastHour) {
    double elevation = SunElevation(nowMs, lat, lon);
    double open = (w.fog > 0 || w.cover >= 0.7) ? 0 : 1 - w.cover;
    w.rainbow = elevation > 0 && elevation < 42 && rainLastHour > 0 && w.rain < 0.5 && w.snow == 0 && w.cover < 0.85;
    w.aurora = AuroraStrength(kp, lat, lon) * open;
    w.meteors = MeteorRate(nowMs) * open;
    return w;
}

// Presets for "Preview effects".
static SkyWeather Preset(const std::wstring& name, int* code) {
    SkyWeather w;
    int c = 0;
    if (name == L"rain") { w.cover = 0.9; w.rain = 0.6; c = 63; }
    else if (name == L"shower") { w.cover = 1; w.rain = 1; w.wind = 8; c = 82; }
    else if (name == L"thunder") { w.cover = 1; w.rain = 0.8; w.thunder = true; w.wind = 6; c = 95; }
    else if (name == L"hail") { w.cover = 1; w.rain = 0.4; w.thunder = true; w.hail = true; w.wind = 4; c = 96; }
    else if (name == L"snow") { w.cover = 0.85; w.snow = 0.7; c = 73; }
    else if (name == L"blizzard") { w.cover = 1; w.snow = 0.8; w.wind = 14; w.blizzard = true; c = 75; }
    else if (name == L"fog") { w.cover = 0.6; w.fog = 1; c = 45; }
    else if (name == L"rainbow") { w.cover = 0.3; w.rainbow = true; c = 1; }
    else if (name == L"sunset" || name == L"sunrise") { w.cover = 0.35; c = 1; }
    else if (name == L"aurora") { w.aurora = 0.7; c = 0; }
    else if (name == L"meteors") { w.meteors = 900; c = 0; }
    if (code) *code = c;
    return w;
}

// WMO weather code labels: a short one for the capsule and a full one for the panel.
static const int kWmoCodes[] = {0, 1, 2, 3, 45, 48, 51, 53, 55, 56, 57, 61, 63, 65, 66, 67, 71, 73, 75, 77, 80, 81, 82, 85, 86, 95, 96, 99};
static constexpr int WMO_N = sizeof(kWmoCodes) / sizeof(kWmoCodes[0]);
// [language][code index] = {short, full}, codes in kWmoCodes order.
static const wchar_t* const kWmo[L_COUNT][WMO_N][2] = {
    {{L"Clear", L"Clear sky"}, {L"Mostly clear", L"Mostly clear"}, {L"Partly cloudy", L"Partly cloudy"}, {L"Overcast", L"Overcast"},
     {L"Fog", L"Fog"}, {L"Fog", L"Rime fog"},
     {L"Drizzle", L"Light drizzle"}, {L"Drizzle", L"Drizzle"}, {L"Drizzle", L"Heavy drizzle"},
     {L"Icy drizzle", L"Freezing drizzle"}, {L"Icy drizzle", L"Heavy freezing drizzle"},
     {L"Light rain", L"Light rain"}, {L"Rain", L"Rain"}, {L"Heavy rain", L"Heavy rain"},
     {L"Icy rain", L"Freezing rain"}, {L"Icy rain", L"Heavy freezing rain"},
     {L"Light snow", L"Light snow"}, {L"Snow", L"Snow"}, {L"Heavy snow", L"Heavy snow"}, {L"Snow grains", L"Snow grains"},
     {L"Showers", L"Light showers"}, {L"Showers", L"Showers"}, {L"Downpour", L"Violent showers"},
     {L"Snow", L"Snow showers"}, {L"Snowstorm", L"Heavy snow showers"},
     {L"Thunderstorm", L"Thunderstorm"}, {L"Storm, hail", L"Thunderstorm with hail"}, {L"Storm, hail", L"Severe storm with hail"}},
    {{L"Ясно", L"Ясно"}, {L"Малооблачно", L"Преимущественно ясно"}, {L"Облачно", L"Переменная облачность"}, {L"Пасмурно", L"Пасмурно"},
     {L"Туман", L"Туман"}, {L"Туман", L"Туман с изморозью"},
     {L"Морось", L"Слабая морось"}, {L"Морось", L"Морось"}, {L"Морось", L"Сильная морось"},
     {L"Гололёд", L"Ледяная морось"}, {L"Гололёд", L"Сильная ледяная морось"},
     {L"Дождик", L"Небольшой дождь"}, {L"Дождь", L"Дождь"}, {L"Ливень", L"Сильный дождь"},
     {L"Гололёд", L"Ледяной дождь"}, {L"Гололёд", L"Сильный ледяной дождь"},
     {L"Снежок", L"Небольшой снег"}, {L"Снег", L"Снег"}, {L"Снегопад", L"Сильный снег"}, {L"Крупа", L"Снежная крупа"},
     {L"Ливень", L"Небольшой ливень"}, {L"Ливень", L"Ливень"}, {L"Ливень", L"Сильный ливень"},
     {L"Снег", L"Снежный заряд"}, {L"Снегопад", L"Сильный снегопад"},
     {L"Гроза", L"Гроза"}, {L"Гроза, град", L"Гроза с градом"}, {L"Гроза, град", L"Сильная гроза с градом"}},
    {{L"Klar", L"Klarer Himmel"}, {L"Heiter", L"Überwiegend klar"}, {L"Wolkig", L"Teils bewölkt"}, {L"Bedeckt", L"Bedeckt"},
     {L"Nebel", L"Nebel"}, {L"Nebel", L"Reifnebel"},
     {L"Niesel", L"Leichter Nieselregen"}, {L"Niesel", L"Nieselregen"}, {L"Niesel", L"Starker Nieselregen"},
     {L"Glätte", L"Gefrierender Niesel"}, {L"Glätte", L"Starker gefrierender Niesel"},
     {L"Etwas Regen", L"Leichter Regen"}, {L"Regen", L"Regen"}, {L"Starkregen", L"Starker Regen"},
     {L"Glatteis", L"Gefrierender Regen"}, {L"Glatteis", L"Starker gefrierender Regen"},
     {L"Etwas Schnee", L"Leichter Schneefall"}, {L"Schnee", L"Schneefall"}, {L"Viel Schnee", L"Starker Schneefall"}, {L"Griesel", L"Schneegriesel"},
     {L"Schauer", L"Leichte Schauer"}, {L"Schauer", L"Regenschauer"}, {L"Wolkenbruch", L"Heftige Schauer"},
     {L"Schnee", L"Schneeschauer"}, {L"Viel Schnee", L"Starke Schneeschauer"},
     {L"Gewitter", L"Gewitter"}, {L"Hagelgewitter", L"Gewitter mit Hagel"}, {L"Hagelgewitter", L"Schweres Gewitter mit Hagel"}},
    {{L"Dégagé", L"Ciel dégagé"}, {L"Peu nuageux", L"Plutôt dégagé"}, {L"Nuageux", L"Partiellement nuageux"}, {L"Couvert", L"Couvert"},
     {L"Brouillard", L"Brouillard"}, {L"Brouillard", L"Brouillard givrant"},
     {L"Bruine", L"Bruine légère"}, {L"Bruine", L"Bruine"}, {L"Bruine", L"Bruine forte"},
     {L"Verglas", L"Bruine verglaçante"}, {L"Verglas", L"Forte bruine verglaçante"},
     {L"Pluie faible", L"Pluie faible"}, {L"Pluie", L"Pluie"}, {L"Forte pluie", L"Forte pluie"},
     {L"Verglas", L"Pluie verglaçante"}, {L"Verglas", L"Forte pluie verglaçante"},
     {L"Peu de neige", L"Neige faible"}, {L"Neige", L"Neige"}, {L"Forte neige", L"Forte neige"}, {L"Grésil", L"Neige en grains"},
     {L"Averses", L"Averses faibles"}, {L"Averses", L"Averses"}, {L"Déluge", L"Averses violentes"},
     {L"Neige", L"Averses de neige"}, {L"Forte neige", L"Fortes averses de neige"},
     {L"Orage", L"Orage"}, {L"Orage, grêle", L"Orage avec grêle"}, {L"Orage, grêle", L"Violent orage avec grêle"}},
    {{L"Despejado", L"Cielo despejado"}, {L"Poco nuboso", L"Mayormente despejado"}, {L"Nuboso", L"Parcialmente nublado"}, {L"Cubierto", L"Cubierto"},
     {L"Niebla", L"Niebla"}, {L"Niebla", L"Niebla helada"},
     {L"Llovizna", L"Llovizna ligera"}, {L"Llovizna", L"Llovizna"}, {L"Llovizna", L"Llovizna intensa"},
     {L"Hielo", L"Llovizna helada"}, {L"Hielo", L"Llovizna helada intensa"},
     {L"Lluvia débil", L"Lluvia débil"}, {L"Lluvia", L"Lluvia"}, {L"Lluvia fuerte", L"Lluvia fuerte"},
     {L"Hielo", L"Lluvia helada"}, {L"Hielo", L"Lluvia helada intensa"},
     {L"Poca nieve", L"Nieve débil"}, {L"Nieve", L"Nieve"}, {L"Nevada", L"Nevada intensa"}, {L"Nieve", L"Granos de nieve"},
     {L"Chubascos", L"Chubascos débiles"}, {L"Chubascos", L"Chubascos"}, {L"Aguacero", L"Chubascos violentos"},
     {L"Nieve", L"Chubascos de nieve"}, {L"Nevada", L"Chubascos de nieve fuertes"},
     {L"Tormenta", L"Tormenta"}, {L"Granizada", L"Tormenta con granizo"}, {L"Granizada", L"Tormenta fuerte con granizo"}},
    {{L"Céu limpo", L"Céu limpo"}, {L"Pouco nublado", L"Predominantemente limpo"}, {L"Nublado", L"Parcialmente nublado"}, {L"Encoberto", L"Encoberto"},
     {L"Neblina", L"Neblina"}, {L"Neblina", L"Neblina com geada"},
     {L"Garoa", L"Garoa fraca"}, {L"Garoa", L"Garoa"}, {L"Garoa", L"Garoa forte"},
     {L"Gelo", L"Garoa congelante"}, {L"Gelo", L"Garoa congelante forte"},
     {L"Chuva fraca", L"Chuva fraca"}, {L"Chuva", L"Chuva"}, {L"Chuva forte", L"Chuva forte"},
     {L"Gelo", L"Chuva congelante"}, {L"Gelo", L"Chuva congelante forte"},
     {L"Pouca neve", L"Neve fraca"}, {L"Neve", L"Neve"}, {L"Nevasca", L"Neve forte"}, {L"Neve", L"Grãos de neve"},
     {L"Pancadas", L"Pancadas fracas"}, {L"Pancadas", L"Pancadas de chuva"}, {L"Temporal", L"Pancadas fortes"},
     {L"Neve", L"Pancadas de neve"}, {L"Nevasca", L"Pancadas de neve fortes"},
     {L"Trovoada", L"Trovoada"}, {L"Granizo", L"Trovoada com granizo"}, {L"Granizo", L"Trovoada forte com granizo"}},
    {{L"Sereno", L"Cielo sereno"}, {L"Poco nuvoloso", L"Prevalentemente sereno"}, {L"Nuvoloso", L"Parzialmente nuvoloso"}, {L"Coperto", L"Coperto"},
     {L"Nebbia", L"Nebbia"}, {L"Nebbia", L"Nebbia con brina"},
     {L"Pioviggine", L"Pioviggine debole"}, {L"Pioviggine", L"Pioviggine"}, {L"Pioviggine", L"Pioviggine forte"},
     {L"Gelicidio", L"Pioviggine gelata"}, {L"Gelicidio", L"Pioviggine gelata forte"},
     {L"Pioggerella", L"Pioggia debole"}, {L"Pioggia", L"Pioggia"}, {L"Pioggia forte", L"Pioggia forte"},
     {L"Gelicidio", L"Pioggia gelata"}, {L"Gelicidio", L"Pioggia gelata forte"},
     {L"Neve debole", L"Neve debole"}, {L"Neve", L"Neve"}, {L"Neve forte", L"Neve forte"}, {L"Neve", L"Neve granulosa"},
     {L"Rovesci", L"Rovesci deboli"}, {L"Rovesci", L"Rovesci"}, {L"Nubifragio", L"Rovesci violenti"},
     {L"Neve", L"Rovesci di neve"}, {L"Bufera", L"Forti rovesci di neve"},
     {L"Temporale", L"Temporale"}, {L"Grandine", L"Temporale con grandine"}, {L"Grandine", L"Forte temporale con grandine"}},
    {{L"Bezchmurnie", L"Bezchmurnie"}, {L"Pogodnie", L"Przeważnie pogodnie"}, {L"Zachmurzenie", L"Częściowe zachmurzenie"}, {L"Pochmurno", L"Całkowite zachmurzenie"},
     {L"Mgła", L"Mgła"}, {L"Mgła", L"Mgła osadzająca szadź"},
     {L"Mżawka", L"Słaba mżawka"}, {L"Mżawka", L"Mżawka"}, {L"Mżawka", L"Silna mżawka"},
     {L"Gołoledź", L"Marznąca mżawka"}, {L"Gołoledź", L"Silna marznąca mżawka"},
     {L"Słaby deszcz", L"Słaby deszcz"}, {L"Deszcz", L"Deszcz"}, {L"Ulewa", L"Silny deszcz"},
     {L"Gołoledź", L"Marznący deszcz"}, {L"Gołoledź", L"Silny marznący deszcz"},
     {L"Słaby śnieg", L"Słaby śnieg"}, {L"Śnieg", L"Śnieg"}, {L"Śnieżyca", L"Silny śnieg"}, {L"Śnieg", L"Śnieg ziarnisty"},
     {L"Przelotny", L"Słabe przelotne opady"}, {L"Przelotny", L"Przelotne opady deszczu"}, {L"Ulewa", L"Gwałtowne ulewy"},
     {L"Śnieg", L"Przelotny śnieg"}, {L"Śnieżyca", L"Silne przelotne opady śniegu"},
     {L"Burza", L"Burza"}, {L"Burza, grad", L"Burza z gradem"}, {L"Burza, grad", L"Silna burza z gradem"}},
    {{L"Açık", L"Açık"}, {L"Az bulutlu", L"Çoğunlukla açık"}, {L"Bulutlu", L"Parçalı bulutlu"}, {L"Kapalı", L"Kapalı"},
     {L"Sis", L"Sis"}, {L"Sis", L"Kırağılı sis"},
     {L"Çisenti", L"Hafif çisenti"}, {L"Çisenti", L"Çisenti"}, {L"Çisenti", L"Yoğun çisenti"},
     {L"Buzlanma", L"Donan çisenti"}, {L"Buzlanma", L"Yoğun donan çisenti"},
     {L"Hafif yağmur", L"Hafif yağmur"}, {L"Yağmur", L"Yağmur"}, {L"Sağanak", L"Kuvvetli yağmur"},
     {L"Buzlanma", L"Donan yağmur"}, {L"Buzlanma", L"Kuvvetli donan yağmur"},
     {L"Hafif kar", L"Hafif kar"}, {L"Kar", L"Kar"}, {L"Yoğun kar", L"Yoğun kar"}, {L"Kar", L"Kar taneleri"},
     {L"Sağanak", L"Hafif sağanak"}, {L"Sağanak", L"Sağanak yağış"}, {L"Sağanak", L"Şiddetli sağanak"},
     {L"Kar", L"Kar sağanağı"}, {L"Tipi", L"Yoğun kar sağanağı"},
     {L"Fırtına", L"Gök gürültülü fırtına"}, {L"Dolu", L"Dolulu fırtına"}, {L"Dolu", L"Şiddetli dolulu fırtına"}},
    {{L"Ясно", L"Ясно"}, {L"Малохмарно", L"Переважно ясно"}, {L"Хмарно", L"Мінлива хмарність"}, {L"Похмуро", L"Похмуро"},
     {L"Туман", L"Туман"}, {L"Туман", L"Туман з памороззю"},
     {L"Мряка", L"Слабка мряка"}, {L"Мряка", L"Мряка"}, {L"Мряка", L"Сильна мряка"},
     {L"Ожеледь", L"Крижана мряка"}, {L"Ожеледь", L"Сильна крижана мряка"},
     {L"Дощик", L"Невеликий дощ"}, {L"Дощ", L"Дощ"}, {L"Злива", L"Сильний дощ"},
     {L"Ожеледь", L"Крижаний дощ"}, {L"Ожеледь", L"Сильний крижаний дощ"},
     {L"Сніжок", L"Невеликий сніг"}, {L"Сніг", L"Сніг"}, {L"Снігопад", L"Сильний сніг"}, {L"Крупа", L"Снігова крупа"},
     {L"Злива", L"Невелика злива"}, {L"Злива", L"Злива"}, {L"Злива", L"Сильна злива"},
     {L"Сніг", L"Сніговий заряд"}, {L"Снігопад", L"Сильний снігопад"},
     {L"Гроза", L"Гроза"}, {L"Гроза, град", L"Гроза з градом"}, {L"Гроза, град", L"Сильна гроза з градом"}},
    {{L"晴", L"晴朗"}, {L"少云", L"大部晴朗"}, {L"多云", L"局部多云"}, {L"阴", L"阴天"},
     {L"雾", L"雾"}, {L"雾", L"雾凇"},
     {L"毛毛雨", L"小毛毛雨"}, {L"毛毛雨", L"毛毛雨"}, {L"毛毛雨", L"大毛毛雨"},
     {L"冻毛毛雨", L"冻毛毛雨"}, {L"冻毛毛雨", L"强冻毛毛雨"},
     {L"小雨", L"小雨"}, {L"中雨", L"中雨"}, {L"大雨", L"大雨"},
     {L"冻雨", L"冻雨"}, {L"冻雨", L"强冻雨"},
     {L"小雪", L"小雪"}, {L"中雪", L"中雪"}, {L"大雪", L"大雪"}, {L"米雪", L"米雪"},
     {L"阵雨", L"小阵雨"}, {L"阵雨", L"阵雨"}, {L"暴雨", L"强阵雨"},
     {L"阵雪", L"阵雪"}, {L"大阵雪", L"强阵雪"},
     {L"雷阵雨", L"雷暴"}, {L"雷暴冰雹", L"雷暴伴冰雹"}, {L"雷暴冰雹", L"强雷暴伴冰雹"}},
    {{L"快晴", L"快晴"}, {L"晴れ", L"おおむね晴れ"}, {L"一部曇り", L"晴れ時々曇り"}, {L"曇り", L"曇り"},
     {L"霧", L"霧"}, {L"霧", L"着氷性の霧"},
     {L"霧雨", L"弱い霧雨"}, {L"霧雨", L"霧雨"}, {L"霧雨", L"強い霧雨"},
     {L"着氷性霧雨", L"着氷性の霧雨"}, {L"着氷性霧雨", L"強い着氷性の霧雨"},
     {L"小雨", L"小雨"}, {L"雨", L"雨"}, {L"大雨", L"大雨"},
     {L"着氷性の雨", L"着氷性の雨"}, {L"着氷性の雨", L"強い着氷性の雨"},
     {L"小雪", L"小雪"}, {L"雪", L"雪"}, {L"大雪", L"大雪"}, {L"霧雪", L"霧雪"},
     {L"にわか雨", L"弱いにわか雨"}, {L"にわか雨", L"にわか雨"}, {L"豪雨", L"激しいにわか雨"},
     {L"にわか雪", L"にわか雪"}, {L"大雪", L"強いにわか雪"},
     {L"雷雨", L"雷雨"}, {L"雷雨・ひょう", L"ひょうを伴う雷雨"}, {L"雷雨・ひょう", L"ひょうを伴う激しい雷雨"}},
    {{L"맑음", L"맑음"}, {L"대체로 맑음", L"대체로 맑음"}, {L"구름 조금", L"구름 조금"}, {L"흐림", L"흐림"},
     {L"안개", L"안개"}, {L"안개", L"서리 안개"},
     {L"이슬비", L"약한 이슬비"}, {L"이슬비", L"이슬비"}, {L"이슬비", L"강한 이슬비"},
     {L"어는 이슬비", L"어는 이슬비"}, {L"어는 이슬비", L"강한 어는 이슬비"},
     {L"약한 비", L"약한 비"}, {L"비", L"비"}, {L"강한 비", L"강한 비"},
     {L"어는 비", L"어는 비"}, {L"어는 비", L"강한 어는 비"},
     {L"약한 눈", L"약한 눈"}, {L"눈", L"눈"}, {L"폭설", L"강한 눈"}, {L"싸락눈", L"싸락눈"},
     {L"소나기", L"약한 소나기"}, {L"소나기", L"소나기"}, {L"폭우", L"강한 소나기"},
     {L"눈", L"소낙눈"}, {L"폭설", L"강한 소낙눈"},
     {L"뇌우", L"뇌우"}, {L"뇌우, 우박", L"우박을 동반한 뇌우"}, {L"뇌우, 우박", L"우박을 동반한 강한 뇌우"}},
    {{L"Trời quang", L"Trời quang"}, {L"Ít mây", L"Phần lớn quang đãng"}, {L"Có mây", L"Mây rải rác"}, {L"Nhiều mây", L"U ám"},
     {L"Sương mù", L"Sương mù"}, {L"Sương mù", L"Sương mù đóng băng"},
     {L"Mưa phùn", L"Mưa phùn nhẹ"}, {L"Mưa phùn", L"Mưa phùn"}, {L"Mưa phùn", L"Mưa phùn dày"},
     {L"Mưa băng", L"Mưa phùn đóng băng"}, {L"Mưa băng", L"Mưa phùn đóng băng dày"},
     {L"Mưa nhỏ", L"Mưa nhỏ"}, {L"Mưa", L"Mưa vừa"}, {L"Mưa to", L"Mưa to"},
     {L"Mưa băng", L"Mưa đóng băng"}, {L"Mưa băng", L"Mưa đóng băng to"},
     {L"Tuyết nhẹ", L"Tuyết rơi nhẹ"}, {L"Tuyết", L"Tuyết rơi"}, {L"Tuyết dày", L"Tuyết rơi dày"}, {L"Tuyết hạt", L"Tuyết hạt"},
     {L"Mưa rào", L"Mưa rào nhẹ"}, {L"Mưa rào", L"Mưa rào"}, {L"Mưa lớn", L"Mưa rào rất to"},
     {L"Tuyết", L"Mưa tuyết rào"}, {L"Bão tuyết", L"Mưa tuyết rào dày"},
     {L"Dông", L"Dông"}, {L"Dông, mưa đá", L"Dông kèm mưa đá"}, {L"Dông, mưa đá", L"Dông mạnh kèm mưa đá"}},
};

static const wchar_t* WmoText(int code, bool full) {
    for (int i = 0; i < WMO_N; i++)
        if (kWmoCodes[i] == code) return kWmo[CurLang()][i][full ? 1 : 0];
    return L"—";
}

enum class Icon { ClearDay, ClearNight, PartlyDay, PartlyNight, Cloudy, Fog, Drizzle, Rain, HeavyRain, Sleet, Snow, Thunder, Hail };

static Icon WmoIcon(int code, bool isDay) {
    if (code == 0) return isDay ? Icon::ClearDay : Icon::ClearNight;
    if (code == 1 || code == 2) return isDay ? Icon::PartlyDay : Icon::PartlyNight;
    if (code == 3) return Icon::Cloudy;
    if (code == 45 || code == 48) return Icon::Fog;
    if (code >= 51 && code <= 57) return Icon::Drizzle;
    if (code == 66 || code == 67) return Icon::Sleet;
    if (code == 65 || code == 82) return Icon::HeavyRain;
    if ((code >= 61 && code <= 64) || code == 80 || code == 81) return Icon::Rain;
    if ((code >= 71 && code <= 77) || code == 85 || code == 86) return Icon::Snow;
    if (code == 96 || code == 99) return Icon::Hail;
    if (code >= 95) return Icon::Thunder;
    return Icon::Cloudy;
}

static std::wstring WindDir(double deg) {
    static const wchar_t* const en[] = {L"N", L"NNE", L"NE", L"ENE", L"E", L"ESE", L"SE", L"SSE", L"S", L"SSW", L"SW", L"WSW", L"W", L"WNW", L"NW", L"NNW"};
    static const wchar_t* const ru[] = {L"С", L"ССВ", L"СВ", L"ВСВ", L"В", L"ВЮВ", L"ЮВ", L"ЮЮВ", L"Ю", L"ЮЮЗ", L"ЮЗ", L"ЗЮЗ", L"З", L"ЗСЗ", L"СЗ", L"ССЗ"};
    static const wchar_t* const de[] = {L"N", L"NNO", L"NO", L"ONO", L"O", L"OSO", L"SO", L"SSO", L"S", L"SSW", L"SW", L"WSW", L"W", L"WNW", L"NW", L"NNW"};
    static const wchar_t* const ro[] = {L"N", L"NNE", L"NE", L"ENE", L"E", L"ESE", L"SE", L"SSE", L"S", L"SSO", L"SO", L"OSO", L"O", L"ONO", L"NO", L"NNO"};
    static const wchar_t* const tr[] = {L"K", L"KKD", L"KD", L"DKD", L"D", L"DGD", L"GD", L"GGD", L"G", L"GGB", L"GB", L"BGB", L"B", L"BKB", L"KB", L"KKB"};
    static const wchar_t* const ja[] = {L"北", L"北北東", L"北東", L"東北東", L"東", L"東南東", L"南東", L"南南東", L"南", L"南南西", L"南西", L"西南西", L"西", L"西北西", L"北西", L"北北西"};
    static const wchar_t* const ko[] = {L"북", L"북북동", L"북동", L"동북동", L"동", L"동남동", L"남동", L"남남동", L"남", L"남남서", L"남서", L"서남서", L"서", L"서북서", L"북서", L"북북서"};
    static const wchar_t* const vi[] = {L"B", L"BĐB", L"ĐB", L"ĐĐB", L"Đ", L"ĐĐN", L"ĐN", L"NĐN", L"N", L"NTN", L"TN", L"TTN", L"T", L"TTB", L"TB", L"BTB"};
    static const wchar_t* const uk8[] = {L"Пн", L"ПнСх", L"Сх", L"ПдСх", L"Пд", L"ПдЗх", L"Зх", L"ПнЗх"};
    static const wchar_t* const zh8[] = {L"北", L"东北", L"东", L"东南", L"南", L"西南", L"西", L"西北"};
    double d = std::fmod(std::fmod(deg, 360) + 360, 360);
    int l = CurLang();
    if (l == L_UK || l == L_ZH) return (l == L_UK ? uk8 : zh8)[(int)std::lround(d / 45) % 8];
    int i = (int)std::lround(d / 22.5) % 16;
    switch (l) {
        case L_RU: return ru[i];
        case L_DE: return de[i];
        case L_FR: case L_ES: case L_PT: case L_IT: return ro[i];
        case L_TR: return tr[i];
        case L_JA: return ja[i];
        case L_KO: return ko[i];
        case L_VI: return vi[i];
    }
    return en[i];  // English letters: also the norm in Polish forecasts
}

static const wchar_t* UvLabel(double uv) {
    if (uv < 3) return T(S_UV_LOW);
    if (uv < 6) return T(S_UV_MOD);
    if (uv < 8) return T(S_UV_HIGH);
    if (uv < 11) return T(S_UV_VHIGH);
    return T(S_UV_EXT);
}

// "+28°", "−3°", "0°" in the selected units.
static std::wstring FmtTemp(double c) {
    if (std::isnan(c)) return L"—°";
    double v = CurTempUnit() == TempUnit::F ? c * 9 / 5 + 32 : c;
    long r = std::lround(v);
    if (r == 0) return L"0°";
    wchar_t buf[16];
    swprintf_s(buf, L"%s%ld°", r > 0 ? L"+" : L"−", std::labs(r));
    return buf;
}

// 0 m/s, 1 km/h, 2 mph, 3 mmHg, 4 hPa, 5 inHg
static const wchar_t* UnitName(int i) {
    static const wchar_t* const en[] = {L"m/s", L"km/h", L"mph", L"mmHg", L"hPa", L"inHg"};
    static const wchar_t* const ru[] = {L"м/с", L"км/ч", L"миль/ч", L"мм рт. ст.", L"гПа", L"дюйм рт. ст."};
    static const wchar_t* const uk[] = {L"м/с", L"км/год", L"миль/год", L"мм рт. ст.", L"гПа", L"дюйм рт. ст."};
    static const wchar_t* const zh[] = {L"米/秒", L"公里/时", L"英里/时", L"毫米汞柱", L"百帕", L"英寸汞柱"};
    static const wchar_t* const tr[] = {L"m/s", L"km/sa", L"mil/sa", L"mmHg", L"hPa", L"inHg"};
    switch (CurLang()) {
        case L_RU: return ru[i];
        case L_UK: return uk[i];
        case L_ZH: return zh[i];
        case L_TR: return tr[i];
    }
    return en[i];
}

static std::wstring FmtWind(double ms, const wchar_t** unit) {
    auto u = CurWindUnit();
    double v = u == WindUnit::Ms ? ms : u == WindUnit::Kmh ? ms * 3.6 : ms * 2.23694;
    if (unit) *unit = UnitName(u == WindUnit::Ms ? 0 : u == WindUnit::Kmh ? 1 : 2);
    return std::to_wstring(std::lround(v));
}

static std::wstring FmtPressure(double hpa, const wchar_t** unit) {
    auto u = CurPressUnit();
    if (unit) *unit = UnitName(u == PressUnit::MmHg ? 3 : u == PressUnit::HPa ? 4 : 5);
    if (std::isnan(hpa)) return L"—";
    if (u == PressUnit::MmHg) return std::to_wstring(std::lround(hpa * 0.750062));
    if (u == PressUnit::HPa) return std::to_wstring(std::lround(hpa));
    wchar_t b[16];
    swprintf_s(b, L"%.2f", hpa * 0.02953);
    LocalDecimal(b);
    return b;
}

// offSec: the place's UTC offset, so this is the city's time, not this PC's clock (the city in
// settings may be in another time zone). NAN = use the PC clock.
static tm LocalTm(double ms, double offSec) {
    tm l{};
    if (std::isnan(offSec)) {
        time_t s = (time_t)(ms / 1000);
        localtime_s(&l, &s);
    } else {
        time_t s = (time_t)(ms / 1000 + offSec);
        gmtime_s(&l, &s);
    }
    return l;
}

static std::wstring FmtTime(double ms, double offSec = NAN) {
    tm l = LocalTm(ms, offSec);
    wchar_t b[8];
    swprintf_s(b, L"%02d:%02d", l.tm_hour, l.tm_min);
    return b;
}

static const wchar_t* Weekday(double ms, double offSec) {
    tm l = LocalTm(ms, offSec);
    static const wchar_t* const days[L_COUNT][7] = {
        {L"Sun", L"Mon", L"Tue", L"Wed", L"Thu", L"Fri", L"Sat"},
        {L"Вс", L"Пн", L"Вт", L"Ср", L"Чт", L"Пт", L"Сб"},
        {L"So", L"Mo", L"Di", L"Mi", L"Do", L"Fr", L"Sa"},
        {L"Dim", L"Lun", L"Mar", L"Mer", L"Jeu", L"Ven", L"Sam"},
        {L"Dom", L"Lun", L"Mar", L"Mié", L"Jue", L"Vie", L"Sáb"},
        {L"Dom", L"Seg", L"Ter", L"Qua", L"Qui", L"Sex", L"Sáb"},
        {L"Dom", L"Lun", L"Mar", L"Mer", L"Gio", L"Ven", L"Sab"},
        {L"Nd", L"Pn", L"Wt", L"Śr", L"Cz", L"Pt", L"Sb"},
        {L"Paz", L"Pzt", L"Sal", L"Çar", L"Per", L"Cum", L"Cmt"},
        {L"Нд", L"Пн", L"Вт", L"Ср", L"Чт", L"Пт", L"Сб"},
        {L"周日", L"周一", L"周二", L"周三", L"周四", L"周五", L"周六"},
        {L"日", L"月", L"火", L"水", L"木", L"金", L"土"},
        {L"일", L"월", L"화", L"수", L"목", L"금", L"토"},
        {L"CN", L"T2", L"T3", L"T4", L"T5", L"T6", L"T7"},
    };
    return days[CurLang()][l.tm_wday];
}

static std::wstring DayName(double ms, int index, double offSec = NAN) {
    if (index == 0) return T(S_TODAY);
    if (index == 1) return T(S_TOMORROW);
    return Weekday(ms, offSec);
}

// 12-hour time format in the Windows settings (h rather than H).
static bool Uses12h() {
    static int v = -1;
    if (v < 0) {
        wchar_t f[80]{};
        GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_STIMEFORMAT, f, 80);
        v = wcschr(f, L'h') && !wcschr(f, L'H') ? 1 : 0;
    }
    return v == 1;
}

// Hour label in the hourly forecast: "22:00" (in English with the 12-hour Windows
// format, "10 PM"); at midnight it shows the weekday instead, so you can see
// where the next day starts.
static std::wstring HourLabel(double ms, double offSec, bool* newDay) {
    tm l = LocalTm(ms, offSec);
    *newDay = l.tm_hour == 0;
    if (*newDay) return Weekday(ms, offSec);
    wchar_t b[16];
    if (CurLang() == L_EN && Uses12h()) swprintf_s(b, L"%d %s", (l.tm_hour + 11) % 12 + 1, l.tm_hour < 12 ? L"AM" : L"PM");
    else swprintf_s(b, L"%02d:00", l.tm_hour);
    return b;
}

static std::wstring Utf8ToWide(const char* s, size_t n) {
    if (!s || !n) return L"";
    int len = MultiByteToWideChar(CP_UTF8, 0, s, (int)n, nullptr, 0);
    std::wstring w(len, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s, (int)n, w.data(), len);
    return w;
}

static std::string WideToUtf8(const std::wstring& w) {
    if (w.empty()) return "";
    int len = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), nullptr, 0, nullptr, nullptr);
    std::string s(len, '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), s.data(), len, nullptr, nullptr);
    return s;
}

static std::wstring UrlEncode(const std::wstring& w) {
    std::string s = WideToUtf8(w);
    std::wstring out;
    for (unsigned char c : s) {
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') out += (wchar_t)c;
        else {
            wchar_t b[4];
            swprintf_s(b, L"%%%02X", c);
            out += b;
        }
    }
    return out;
}

// Random number in [a, b). No thread_local: the mod gets unloaded while Explorer's
// threads live on (the mod's TLS destructors on foreign threads hang the unload).
static double Rnd(double a, double b) {
    static std::atomic<uint64_t> state{0x9E3779B97F4A7C15ull ^ (uint64_t)GetTickCount64()};
    uint64_t z = state.fetch_add(0x9E3779B97F4A7C15ull) + 0x9E3779B97F4A7C15ull;  // splitmix64
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    z ^= z >> 31;
    return a + (b - a) * ((z >> 11) * (1.0 / 9007199254740992.0));
}



// ============================================================================
// Data: place, weather, cache. Own thread; network via Wh_GetUrlContent.
// ============================================================================

using winrt::Windows::Data::Json::JsonArray;
using winrt::Windows::Data::Json::JsonObject;
using winrt::Windows::Data::Json::JsonValueType;

static std::mutex g_dataMutex;
static WeatherData g_data;                 // real weather
static std::atomic<uint32_t> g_dataVersion{0};
static std::condition_variable g_dataWake;
static std::atomic<bool> g_dataStop{false};
static std::atomic<bool> g_refreshRequested{false};
static std::atomic<bool> g_placeRefreshRequested{false};
[[clang::no_destroy]] static std::thread g_dataThread;  // no destructor at process exit (would call terminate)

// Effect preview (capsule menu): for one minute we substitute the weather and the sky time.
static std::wstring g_demoKind;
static double g_demoUntil = 0;

static std::string FetchUrl(const std::wstring& url, int* status = nullptr) {
    const WH_URL_CONTENT* c = Wh_GetUrlContent(url.c_str(), nullptr);
    if (!c) {
        if (status) *status = 0;
        return {};
    }
    std::string body = c->data ? std::string(c->data, c->length) : std::string();
    if (status) *status = c->statusCode;
    Wh_FreeUrlContent(c);
    return body;
}

static double Num(JsonObject const& o, const wchar_t* key, double def = NAN) {
    if (!o.HasKey(key)) return def;
    auto v = o.GetNamedValue(key);
    return v.ValueType() == JsonValueType::Number ? v.GetNumber() : def;
}

static double ArrNum(JsonArray const& a, uint32_t i, double def = NAN) {
    if (i >= a.Size()) return def;
    auto v = a.GetAt(i);
    return v.ValueType() == JsonValueType::Number ? v.GetNumber() : def;
}

static std::wstring ArrStr(JsonArray const& a, uint32_t i) {
    if (i >= a.Size()) return L"";
    auto v = a.GetAt(i);
    return v.ValueType() == JsonValueType::String ? std::wstring(v.GetString()) : L"";
}

// "2026-11-27T03:00" in the place's local time → UNIX ms.
static double ParseLocalIso(const std::wstring& s, double offsetSec) {
    int y = 0, mo = 0, d = 0, h = 0, mi = 0;
    if (swscanf_s(s.c_str(), L"%d-%d-%dT%d:%d", &y, &mo, &d, &h, &mi) < 3) return 0;
    tm t{};
    t.tm_year = y - 1900;
    t.tm_mon = mo - 1;
    t.tm_mday = d;
    t.tm_hour = h;
    t.tm_min = mi;
    return ((double)_mkgmtime(&t) - offsetSec) * 1000.0;
}

static double Round05(double v) { return std::round(v / 0.05) * 0.05; }

// The pending location request, so that unloading can cancel it instead of
// waiting up to 15 s for it.
static std::mutex g_geoOpMutex;
[[clang::no_destroy]] static winrt::Windows::Foundation::IAsyncInfo g_geoOp{nullptr};

static void CancelLocationRequest() {
    std::lock_guard lk(g_geoOpMutex);
    if (g_geoOp) Guard(L"cancel location", [] { g_geoOp.Cancel(); });
}

static std::optional<Place> WindowsLocation() {
    std::optional<Place> result;
    Guard(L"Geolocator", [&] {
        using namespace winrt::Windows::Devices::Geolocation;
        Geolocator g;
        g.DesiredAccuracy(PositionAccuracy::Default);
        auto op = g.GetGeopositionAsync(std::chrono::minutes(10), std::chrono::seconds(15));
        {
            std::lock_guard lk(g_geoOpMutex);
            g_geoOp = op;
        }
        struct Clear {
            ~Clear() {
                std::lock_guard lk(g_geoOpMutex);
                g_geoOp = nullptr;
            }
        } clear;
        if (g_dataStop) op.Cancel();
        auto pos = op.get();
        auto p = pos.Coordinate().Point().Position();
        Place pl;
        pl.lat = Round05(p.Latitude);
        pl.lon = Round05(p.Longitude);
        result = pl;
    });
    return result;
}

// geonameId != 0: only the name of that place (City mode: the city found by Open-Meteo,
// whose ids are GeoNames ids), never a neighbouring town or district.
// answered: the service replied (as opposed to a network failure).
static std::wstring ReverseName(double lat, double lon, int64_t geonameId = 0, bool* answered = nullptr) {
    std::wstring name;
    if (answered) *answered = false;
    Guard(L"ReverseName", [&] {
        wchar_t url[300];
        swprintf_s(url, L"https://api.bigdatacloud.net/data/reverse-geocode-client?latitude=%.3f&longitude=%.3f&localityLanguage=%s",
                   lat, lon, LangCode());
        int status = 0;
        auto body = FetchUrl(url, &status);
        if (status != 200 || body.empty()) return;  // an error reply (rate limit, quota) is not an answer
        auto o = JsonObject::Parse(Utf8ToWide(body.data(), body.size()));
        if (answered) *answered = true;
        if (geonameId) {
            if (!o.HasKey(L"localityInfo")) return;
            auto info = o.GetNamedObject(L"localityInfo");
            for (auto list : {L"administrative", L"informative"}) {
                if (!info.HasKey(list)) continue;
                for (auto v : info.GetNamedArray(list)) {
                    auto e = v.GetObject();
                    if (e.HasKey(L"geonameId") && e.GetNamedValue(L"geonameId").ValueType() == JsonValueType::Number &&
                        (int64_t)e.GetNamedNumber(L"geonameId") == geonameId && e.HasKey(L"name")) {
                        name = e.GetNamedString(L"name").c_str();
                        return;
                    }
                }
            }
            return;
        }
        for (auto key : {L"city", L"locality", L"principalSubdivision"}) {
            if (o.HasKey(key) && o.GetNamedValue(key).ValueType() == JsonValueType::String) {
                std::wstring v = o.GetNamedString(key).c_str();
                if (!v.empty()) { name = v; return; }
            }
        }
    });
    return name;
}

// notFound: the service answered, but there is no such city (as opposed to a network failure).
// exactLat/exactLon/id: the city's own coordinates and GeoNames id, for looking up its name elsewhere.
static std::optional<Place> GeocodeCity(const std::wstring& city, bool* notFound, double* exactLat, double* exactLon, int64_t* id) {
    std::optional<Place> result;
    *notFound = false;
    Guard(L"GeocodeCity", [&] {
        std::wstring url = L"https://geocoding-api.open-meteo.com/v1/search?count=1&format=json&language=" +
                           std::wstring(LangCode()) + L"&name=" + UrlEncode(city);
        int status = 0;
        auto body = FetchUrl(url, &status);
        if (status != 200 || body.empty()) return;
        auto o = JsonObject::Parse(Utf8ToWide(body.data(), body.size()));
        *notFound = !o.HasKey(L"results") || o.GetNamedArray(L"results").Size() == 0;
        if (*notFound) return;
        auto arr = o.GetNamedArray(L"results");
        auto r = arr.GetObjectAt(0);
        Place p;
        *id = (int64_t)r.GetNamedNumber(L"id");
        *exactLat = r.GetNamedNumber(L"latitude");
        *exactLon = r.GetNamedNumber(L"longitude");
        p.lat = Round05(*exactLat);
        p.lon = Round05(*exactLon);
        p.name = r.GetNamedString(L"name").c_str();
        result = p;
    });
    return result;
}

// Open-Meteo's English name of a place found by GeocodeCity; empty on failure.
static std::wstring EnglishCityName(int64_t id) {
    std::wstring name;
    Guard(L"EnglishCityName", [&] {
        wchar_t url[160];
        swprintf_s(url, L"https://geocoding-api.open-meteo.com/v1/get?id=%lld&language=en", (long long)id);
        auto body = FetchUrl(url);
        if (body.empty()) return;
        auto o = JsonObject::Parse(Utf8ToWide(body.data(), body.size()));
        if (o.HasKey(L"name")) name = o.GetNamedString(L"name").c_str();
    });
    return name;
}

// Open-Meteo air quality (CAMS model data) for the rounded place. false = no data (the old values stay).
static bool FetchAirQuality(const Place& p, double* aqi, double* pm25, double* pm10) {
    bool ok = false;
    Guard(L"AirQuality", [&] {
        wchar_t url[300];
        swprintf_s(url, L"https://air-quality-api.open-meteo.com/v1/air-quality?latitude=%.2f&longitude=%.2f&current=us_aqi,pm10,pm2_5", p.lat, p.lon);
        int status = 0;
        auto body = FetchUrl(url, &status);
        if (status != 200 || body.empty()) return;
        auto o = JsonObject::Parse(Utf8ToWide(body.data(), body.size()));
        if (!o.HasKey(L"current")) return;
        auto cur = o.GetNamedObject(L"current");
        auto num = [&](const wchar_t* k) {
            return cur.HasKey(k) && cur.GetNamedValue(k).ValueType() == JsonValueType::Number ? cur.GetNamedNumber(k) : (double)NAN;
        };
        *aqi = num(L"us_aqi");
        *pm25 = num(L"pm2_5");
        *pm10 = num(L"pm10");
        ok = !std::isnan(*aqi);
    });
    return ok;
}

// NAN = could not be fetched.
static double LatestKp() {
    double kp = NAN;
    Guard(L"Kp", [&] {
        auto body = FetchUrl(L"https://services.swpc.noaa.gov/products/noaa-planetary-k-index-forecast.json");
        if (body.empty()) return;
        auto arr = JsonArray::Parse(Utf8ToWide(body.data(), body.size()));
        double now = NowMs();
        for (uint32_t i = 0; i < arr.Size(); i++) {
            auto v = arr.GetAt(i);
            std::wstring tag;
            double val = NAN;
            if (v.ValueType() == JsonValueType::Object) {
                auto o = v.GetObject();
                if (o.HasKey(L"time_tag")) tag = o.GetNamedString(L"time_tag").c_str();
                val = Num(o, L"kp");
            } else if (v.ValueType() == JsonValueType::Array) {
                auto a = v.GetArray();
                tag = ArrStr(a, 0);
                if (a.Size() > 1) {
                    auto x = a.GetAt(1);
                    if (x.ValueType() == JsonValueType::String) val = _wtof(x.GetString().c_str());
                    else if (x.ValueType() == JsonValueType::Number) val = x.GetNumber();
                }
            }
            if (tag.size() >= 16) {
                for (auto& ch : tag) if (ch == L' ') ch = L'T';
                double at = ParseLocalIso(tag, 0);
                if (at <= now && !std::isnan(val)) kp = val;
            }
        }
    });
    return kp;
}

// Parse the Open-Meteo response into our data.
static bool ParseWeather(const std::string& body, const Place& place, double kp, WeatherData& out) {
    return Guard(L"ParseWeather", [&] {
        auto o = JsonObject::Parse(Utf8ToWide(body.data(), body.size()));
        double off = Num(o, L"utc_offset_seconds", 0);
        auto c = o.GetNamedObject(L"current");
        CurrentW cur;
        cur.temp = Num(c, L"temperature_2m");
        cur.feels = Num(c, L"apparent_temperature");
        cur.humidity = Num(c, L"relative_humidity_2m");
        cur.pressure = Num(c, L"pressure_msl");
        cur.wind = Num(c, L"wind_speed_10m", 0);
        cur.gusts = Num(c, L"wind_gusts_10m", 0);
        cur.windFrom = Num(c, L"wind_direction_10m", 270);
        cur.code = (int)Num(c, L"weather_code", 0);
        cur.isDay = Num(c, L"is_day", 1) != 0;
        cur.cloud = Num(c, L"cloud_cover", 0);
        cur.visibility = Num(c, L"visibility", 20000);
        cur.uv = Num(c, L"uv_index", 0);
        cur.precipitation = Num(c, L"precipitation", 0);
        cur.rain = Num(c, L"rain", 0);
        cur.showers = Num(c, L"showers", 0);
        cur.snowfall = Num(c, L"snowfall", 0);

        double rainLastHour = 0;
        if (o.HasKey(L"minutely_15")) {
            auto m = o.GetNamedObject(L"minutely_15");
            if (m.HasKey(L"precipitation")) {
                auto a = m.GetNamedArray(L"precipitation");
                for (uint32_t i = 0; i < a.Size(); i++) {
                    double v = ArrNum(a, i, 0);
                    if (!std::isnan(v)) rainLastHour += v;
                }
            }
        }

        std::vector<HourW> hours;
        if (o.HasKey(L"hourly")) {
            auto h = o.GetNamedObject(L"hourly");
            auto times = h.GetNamedArray(L"time");
            auto temps = h.GetNamedArray(L"temperature_2m");
            auto codes = h.GetNamedArray(L"weather_code");
            JsonArray pops = h.HasKey(L"precipitation_probability") ? h.GetNamedArray(L"precipitation_probability") : JsonArray();
            JsonArray days = h.HasKey(L"is_day") ? h.GetNamedArray(L"is_day") : JsonArray();
            // Optional arrays: a cached answer from an older version doesn't have them.
            auto arr = [&](const wchar_t* k) { return h.HasKey(k) ? h.GetNamedArray(k) : JsonArray(); };
            JsonArray aFeels = arr(L"apparent_temperature"), aHum = arr(L"relative_humidity_2m"), aPres = arr(L"pressure_msl"),
                      aWind = arr(L"wind_speed_10m"), aDir = arr(L"wind_direction_10m"), aGust = arr(L"wind_gusts_10m"),
                      aUv = arr(L"uv_index"), aVis = arr(L"visibility"), aCloud = arr(L"cloud_cover"), aRain = arr(L"rain"),
                      aShow = arr(L"showers"), aSnow = arr(L"snowfall"), aPrec = arr(L"precipitation");
            bool full = h.HasKey(L"apparent_temperature") && h.HasKey(L"wind_speed_10m");
            for (uint32_t i = 0; i < times.Size(); i++) {
                HourW hw;
                hw.t = ParseLocalIso(ArrStr(times, i), off);
                hw.temp = ArrNum(temps, i);  // missing value → "—°", not 0°
                hw.code = (int)ArrNum(codes, i, 0);
                double p = ArrNum(pops, i, -1);
                hw.pop = std::isnan(p) ? -1 : (int)p;
                hw.isDay = ArrNum(days, i, 1) != 0;
                if (full) {
                    auto& c = hw.c;
                    c.temp = hw.temp;
                    c.code = hw.code;
                    c.isDay = hw.isDay;
                    c.feels = ArrNum(aFeels, i);
                    c.humidity = ArrNum(aHum, i);
                    c.pressure = ArrNum(aPres, i);
                    c.wind = ArrNum(aWind, i, 0);
                    c.gusts = ArrNum(aGust, i, 0);
                    c.windFrom = ArrNum(aDir, i, 270);
                    c.uv = ArrNum(aUv, i, 0);
                    c.visibility = ArrNum(aVis, i, 20000);
                    c.cloud = ArrNum(aCloud, i, 0);
                    c.rain = ArrNum(aRain, i, 0);
                    c.showers = ArrNum(aShow, i, 0);
                    c.snowfall = ArrNum(aSnow, i, 0);
                    c.precipitation = ArrNum(aPrec, i, 0);
                    hw.full = !std::isnan(c.feels);
                }
                hours.push_back(hw);
            }
        }

        std::vector<DayW> dailyV;
        if (o.HasKey(L"daily")) {
            auto d = o.GetNamedObject(L"daily");
            auto times = d.GetNamedArray(L"time");
            auto codes = d.GetNamedArray(L"weather_code");
            auto mx = d.GetNamedArray(L"temperature_2m_max");
            auto mn = d.GetNamedArray(L"temperature_2m_min");
            auto sr = d.GetNamedArray(L"sunrise");
            auto ss = d.GetNamedArray(L"sunset");
            JsonArray uv = d.HasKey(L"uv_index_max") ? d.GetNamedArray(L"uv_index_max") : JsonArray();
            JsonArray pp = d.HasKey(L"precipitation_probability_max") ? d.GetNamedArray(L"precipitation_probability_max") : JsonArray();
            for (uint32_t i = 0; i < times.Size(); i++) {
                DayW dw;
                dw.t = ParseLocalIso(ArrStr(times, i) + L"T12:00", off);
                dw.code = (int)ArrNum(codes, i, 0);
                dw.max = ArrNum(mx, i, 0);
                dw.min = ArrNum(mn, i, 0);
                dw.sunrise = ParseLocalIso(ArrStr(sr, i), off);
                dw.sunset = ParseLocalIso(ArrStr(ss, i), off);
                double u = ArrNum(uv, i, 0);
                dw.uv = std::isnan(u) ? 0 : u;
                double p = ArrNum(pp, i, -1);
                dw.pop = std::isnan(p) ? -1 : (int)p;
                dailyV.push_back(dw);
            }
        }

        out.valid = true;
        out.place = place;
        out.cur = cur;
        out.hourly = std::move(hours);
        out.daily = std::move(dailyV);
        out.kp = kp;
        out.utcOffset = o.HasKey(L"utc_offset_seconds") ? off : NAN;
        out.sky = WithSkyEvents(WeatherFromCurrent(cur), place.lat, place.lon, NowMs(), kp, rainLastHour);
    });
}

static std::wstring StoragePath(const wchar_t* name) { return g_storageDir + L"\\" + name; }

static bool WriteFileText(const std::wstring& path, const std::string& s) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    DWORD w = 0;
    BOOL ok = WriteFile(h, s.data(), (DWORD)s.size(), &w, nullptr);
    CloseHandle(h);
    return ok && w == s.size();
}

static std::string ReadFileText(const std::wstring& path, FILETIME* modified = nullptr) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return {};
    LARGE_INTEGER size{};
    GetFileSizeEx(h, &size);
    std::string s((size_t)size.QuadPart, '\0');
    DWORD r = 0;
    ReadFile(h, s.data(), (DWORD)s.size(), &r, nullptr);
    if (modified) GetFileTime(h, nullptr, nullptr, modified);
    CloseHandle(h);
    s.resize(r);
    return s;
}

static double FileTimeToMs(FILETIME ft) {
    ULARGE_INTEGER u;
    u.LowPart = ft.dwLowDateTime;
    u.HighPart = ft.dwHighDateTime;
    return (double)(u.QuadPart - 116444736000000000ULL) / 10000.0;
}

static void SavePlace(const Place& p) {
    JsonObject o;
    o.SetNamedValue(L"lat", winrt::Windows::Data::Json::JsonValue::CreateNumberValue(p.lat));
    o.SetNamedValue(L"lon", winrt::Windows::Data::Json::JsonValue::CreateNumberValue(p.lon));
    o.SetNamedValue(L"name", winrt::Windows::Data::Json::JsonValue::CreateStringValue(p.name));
    o.SetNamedValue(L"lang", winrt::Windows::Data::Json::JsonValue::CreateStringValue(p.lang));
    o.SetNamedValue(L"id", winrt::Windows::Data::Json::JsonValue::CreateNumberValue((double)p.id));
    o.SetNamedValue(L"resolved", winrt::Windows::Data::Json::JsonValue::CreateBooleanValue(p.resolved));
    WriteFileText(StoragePath(L"place.json"), WideToUtf8(o.Stringify().c_str()));
}

static std::optional<Place> LoadPlace() {
    std::optional<Place> r;
    Guard(L"LoadPlace", [&] {
        auto s = ReadFileText(StoragePath(L"place.json"));
        if (s.empty()) return;
        auto o = JsonObject::Parse(Utf8ToWide(s.data(), s.size()));
        Place p;
        p.lat = Round05(o.GetNamedNumber(L"lat"));  // older versions may have saved more precise values
        p.lon = Round05(o.GetNamedNumber(L"lon"));
        p.name = o.GetNamedString(L"name").c_str();
        p.lang = o.GetNamedString(L"lang", L"").c_str();  // absent before 1.1.0
        p.id = (int64_t)o.GetNamedNumber(L"id", 0);
        p.resolved = o.GetNamedBoolean(L"resolved", false);
        r = p;
    });
    return r;
}

static void Publish(const WeatherData& d) {
    {
        std::lock_guard lock(g_dataMutex);
        g_data = d;
    }
    g_dataVersion++;
}

// Animation debugging (dev-cycle flag): every 12 seconds the temperature,
// weather type and readings change, to test digit and word transitions.
static bool g_devCycle = false;
static int DevCyclePhase() { return (int)(NowMs() / 12000) % 4; }

static void ApplyDevCycle(WeatherData& d) {
    int k = DevCyclePhase();
    static const double dt[4] = {0, 3.4, -2.6, 7.2};
    static const int codes[4] = {3, 61, 0, 95};
    d.cur.temp += dt[k];
    d.cur.feels += dt[k];
    d.cur.code = codes[k];
    d.cur.humidity = std::clamp(d.cur.humidity - k * 17, 5.0, 100.0);
    d.cur.wind += k * 2.6;
    d.cur.pressure += k * 4;
    if (d.hourly.size() > 1) d.hourly[1].temp += dt[k];
    for (auto& day : d.daily) { day.max += dt[k] * 0.5; day.min -= dt[k] * 0.3; }
    d.sky = WeatherFromCurrent(d.cur);
}

// Snapshot for drawing, with the substitution applied during an effect preview.
static WeatherData Snapshot() {
    WeatherData d;
    std::wstring demo;
    double until;
    {
        std::lock_guard lock(g_dataMutex);
        d = g_data;
        demo = g_demoKind;
        until = g_demoUntil;
    }
    double now = NowMs();
    // Midnight at the place or a cache from yesterday: "today" is the first day that hasn't ended yet.
    while (d.daily.size() > 1 && d.daily[0].t + 12 * HOUR_MS <= now) d.daily.erase(d.daily.begin());
    if (!demo.empty() && now < until && d.valid) {
        int code = 0;
        d.sky = Preset(demo, &code);
        d.cur.code = code;
        d.demo = true;
        auto t = SunTimesAt(now, d.place.lat, d.place.lon);
        double noon = t.polar ? now : (t.rise + t.set) / 2;
        double midnight = t.polar ? now : t.set + 5 * HOUR_MS;
        double shiftTo = 0;
        if (demo == L"sunset") shiftTo = t.set - 10 * 60000;
        else if (demo == L"sunrise") shiftTo = t.rise + 10 * 60000;
        else if (demo == L"rainbow") shiftTo = t.set - 2.5 * HOUR_MS;
        else if (demo == L"night" || demo == L"aurora" || demo == L"meteors") shiftTo = midnight;
        else if (demo == L"snow" || demo == L"fog" || demo == L"blizzard") shiftTo = noon;
        if (shiftTo != 0 && !t.polar) d.timeShiftMs = shiftTo - now;
    }
    if (g_devCycle && d.valid && !d.demo) ApplyDevCycle(d);
    return d;
}

static void StartDemo(const std::wstring& kind) {
    {
        std::lock_guard lock(g_dataMutex);
        g_demoKind = kind;
        g_demoUntil = NowMs() + 60000;
    }
    g_dataVersion++;
}


// Wake-up flags change under this mutex; otherwise notify could slip in
// between the condition check and the wait (+20 s to "Refresh" and to mod unload).
static std::mutex g_dataWakeMutex;

static void RequestRefresh(bool place) {
    {
        std::lock_guard lk(g_dataWakeMutex);
        if (place) g_placeRefreshRequested = true;
        g_refreshRequested = true;
    }
    g_dataWake.notify_all();
}

static const wchar_t* kCurrentFields =
    L"temperature_2m,apparent_temperature,relative_humidity_2m,is_day,weather_code,cloud_cover,precipitation,rain,"
    L"showers,snowfall,visibility,pressure_msl,wind_speed_10m,wind_direction_10m,wind_gusts_10m,uv_index";

// Weather older than this means "no connection", not yesterday's rain posing as current.
static constexpr double kStaleMs = 3 * HOUR_MS;

static void DataThread() {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);
    LOG(L"data thread started");
    Place place;
    if (auto p = LoadPlace()) place = *p;

    // Cache first: the capsule comes alive right after startup, before the network.
    if (place.valid()) {
        FILETIME ft{};
        auto body = ReadFileText(StoragePath(L"weather.json"), &ft);
        WeatherData d;
        if (!body.empty() && NowMs() - FileTimeToMs(ft) < kStaleMs && ParseWeather(body, place, 0, d)) {
            d.fetchedAt = FileTimeToMs(ft);
            Publish(d);
            LOG(L"cache loaded: %s %.1f°", place.name.c_str(), d.cur.temp);
        }
    }

    double lastPlace = 0, lastWeather = 0, lastLoop = NowMs(), kp = 0, lastKp = 0;
    double aqi = NAN, pm25 = NAN, pm10 = NAN, aqiAt = 0;
    bool noPlace = false;
    std::wstring lastMode, lastCity;
    int lastLang = -1;
    while (!g_dataStop) {
        // An exception escaping a thread function means std::terminate and an Explorer crash.
        Guard(L"DataThread", [&] {
            double now = NowMs();
            // Effect preview ended: bump the data version, otherwise the capsule and
            // sky keep showing the preview weather until the next download.
            bool demoEnded = false;
            {
                std::lock_guard lock(g_dataMutex);
                if (!g_demoKind.empty() && now >= g_demoUntil) { g_demoKind.clear(); demoEnded = true; }
            }
            if (demoEnded) g_dataVersion++;
            // Time jumped by more than 2 minutes: resumed from sleep, refresh everything.
            bool resumed = now - lastLoop > 120000;
            auto s = CurrentSettings();
            // Language changed: request the place name again in the new language.
            // At startup, compare with the language the cached name was saved in.
            int lang = CurLang();
            bool langChanged = lastLang != -1 ? lang != lastLang : (!place.name.empty() && place.lang != LangCode());
            lastLang = lang;
            if (langChanged) place.name.clear();
            bool settingsChanged = s.locationMode != lastMode || s.city != lastCity || langChanged;
            lastMode = s.locationMode;
            lastCity = s.city;

            bool needPlace = !place.valid() || g_placeRefreshRequested || settingsChanged || resumed ||
                             now - lastPlace > (noPlace ? 2 : 30) * 60000;
            if (needPlace) {
                g_placeRefreshRequested = false;
                std::optional<Place> np;
                bool notFound = false;
                if (s.locationMode == L"city" && !s.city.empty()) {
                    double lat = 0, lon = 0;
                    int64_t id = 0;
                    np = GeocodeCity(s.city, &notFound, &lat, &lon, &id);
                    if (np) np->id = id;
                    // Open-Meteo answers in English when it has no name in the UI language:
                    // then the same place's name comes from BigDataCloud. Once per city and
                    // language; a failed request is retried on the next round.
                    if (np && id && s.showCityName && CurLang() != L_EN) {
                        if (place.id == id && place.lang == LangCode() && place.resolved && !place.name.empty()) {
                            np->name = place.name;
                            np->resolved = true;
                        } else if (auto en = EnglishCityName(id); !en.empty()) {
                            if (np->name != en) np->resolved = true;
                            else {
                                bool answered = false;
                                auto n = ReverseName(lat, lon, id, &answered);
                                if (!n.empty()) np->name = n;
                                np->resolved = answered;
                            }
                        }
                    }
                    if (np && !s.showCityName) np->name.clear();
                } else {
                    np = WindowsLocation();
                    if (np) {
                        bool same = place.valid() && std::abs(place.lat - np->lat) < 1e-6 && std::abs(place.lon - np->lon) < 1e-6;
                        if (same && !place.name.empty()) np->name = place.name;
                        else if (s.showCityName) np->name = ReverseName(np->lat, np->lon);
                        if (!s.showCityName) np->name.clear();
                    }
                }
                if (np && np->valid()) {
                    bool moved = noPlace || !place.valid() || std::abs(place.lat - np->lat) > 1e-6 || std::abs(place.lon - np->lon) > 1e-6;
                    place = *np;
                    place.lang = LangCode();
                    noPlace = false;
                    SavePlace(place);
                    if (moved) { lastWeather = 0; aqi = pm25 = pm10 = NAN; aqiAt = 0; }
                    LOG(L"place: %.2f, %.2f %s", place.lat, place.lon, place.name.c_str());
                } else if (notFound || noPlace || !place.valid()) {
                    // No place: draw the sky for the center of the time zone, but don't show
                    // weather for a made-up point; ask the user to set a city instead.
                    TIME_ZONE_INFORMATION tz{};
                    GetTimeZoneInformation(&tz);
                    place = Place{};
                    place.lat = 25;
                    place.lon = -tz.Bias / 60.0 * 15;
                    noPlace = true;
                    WeatherData d;
                    d.place = place;
                    d.noPlace = true;
                    Publish(d);
                    LOG(L"no place (%s), sky by time zone", notFound ? L"city not found" : L"location unavailable");
                }
                lastPlace = NowMs();
            }
            if (g_dataStop) return;

            if (place.valid() && !noPlace && (g_refreshRequested || resumed || NowMs() - lastWeather > 10 * 60000)) {
                g_refreshRequested = false;
                wchar_t url[1600];
                swprintf_s(url,
                           L"https://api.open-meteo.com/v1/forecast?latitude=%.2f&longitude=%.2f&current=%s"
                           L"&hourly=temperature_2m,weather_code,precipitation_probability,is_day,apparent_temperature,relative_humidity_2m,pressure_msl,"
                           L"wind_speed_10m,wind_direction_10m,wind_gusts_10m,uv_index,visibility,cloud_cover,rain,showers,snowfall,precipitation"
                           L"&daily=weather_code,temperature_2m_max,temperature_2m_min,sunrise,sunset,uv_index_max,precipitation_probability_max"
                           L"&minutely_15=precipitation&past_minutely_15=4&forecast_minutely_15=0"
                           L"&wind_speed_unit=ms&timezone=auto&forecast_days=7&forecast_hours=25",
                           place.lat, place.lon, kCurrentFields);
                int status = 0;
                auto body = FetchUrl(url, &status);
                if (g_dataStop) return;
                // The Kp index changes slowly: once an hour; on failure the previous value stays.
                if (NowMs() - lastKp > HOUR_MS) {
                    double k = LatestKp();
                    if (!std::isnan(k)) { kp = k; lastKp = NowMs(); }
                }
                if (g_dataStop) return;
                // Air quality rides along with the forecast; a failure leaves the previous values.
                // Not when the forecast itself just failed: one retry in 2 minutes is enough load on a struggling network.
                if (CurrentSettings().showAirQuality) {
                    if (status != 200) {}
                    else if (FetchAirQuality(place, &aqi, &pm25, &pm10)) aqiAt = NowMs();
                    else LOG(L"air quality unavailable");
                } else {
                    aqi = pm25 = pm10 = NAN;
                }
                WeatherData d;
                if (status == 200 && ParseWeather(body, place, kp, d)) {
                    d.aqi = aqi;
                    d.aqiAt = aqiAt;
                    d.pm25 = pm25;
                    d.pm10 = pm10;
                    d.fetchedAt = NowMs();
                    WriteFileText(StoragePath(L"weather.json"), body);
                    Publish(d);
                    LOG(L"weather: %.1f° code %d cover %.2f kp %.1f", d.cur.temp, d.cur.code, d.sky.cover, kp);
                    lastWeather = NowMs();
                } else {
                    LOG(L"weather fetch failed, status %d", status);
                    {
                        std::lock_guard lock(g_dataMutex);
                        g_data.error = true;
                        if (NowMs() - g_data.fetchedAt > kStaleMs) g_data.valid = false;
                    }
                    g_dataVersion++;
                    lastWeather = NowMs() - 8 * 60000;  // retry in 2 minutes
                }
            }
        });

        // After the network, not before: long requests must not look like waking from sleep.
        lastLoop = NowMs();
        std::unique_lock lk(g_dataWakeMutex);
        auto wake = [] { return g_dataStop.load() || g_refreshRequested.load(); };
        if (g_devCycle) {
            static int lastPhase = -1;
            g_dataWake.wait_for(lk, std::chrono::seconds(1), wake);
            if (DevCyclePhase() != lastPhase) {
                lastPhase = DevCyclePhase();
                g_dataVersion++;
            }
            continue;
        }
        g_dataWake.wait_for(lk, std::chrono::seconds(20), wake);
    }
    LOG(L"data thread stopped");
    winrt::uninit_apartment();
}

static void StartDataThread() {
    g_dataStop = false;
    g_devCycle = DevFlag(L"cycle");
    // Debug: effect preview at startup (dev-demo.txt file containing the effect name).
    if (!g_storageDir.empty()) {
        auto raw = ReadFileText(g_storageDir + L"\\dev-demo.txt", nullptr);
        while (!raw.empty() && (raw.back() == '\n' || raw.back() == '\r' || raw.back() == ' ')) raw.pop_back();
        if (!raw.empty()) StartDemo(Utf8ToWide(raw.data(), raw.size()));
    }
    g_dataThread = std::thread(DataThread);
}

static void StopDataThread() {
    {
        std::lock_guard lk(g_dataWakeMutex);
        g_dataStop = true;
    }
    g_dataWake.notify_all();
    CancelLocationRequest();
    if (g_dataThread.joinable()) g_dataThread.join();
}



// ============================================================================
// Graphics: Direct2D / DirectWrite
// ============================================================================

using winrt::com_ptr;

// The mingw headers lack these two interfaces, so we declare them as in the Windows SDK
// (windows.ui.composition.interop.h).
namespace SkyInterop {
MIDL_INTERFACE("FD04E6E3-FE0C-4C3C-AB19-A07601A576EE")
ICompositionDrawingSurfaceInterop : public ::IUnknown {
    virtual HRESULT STDMETHODCALLTYPE BeginDraw(const RECT* updateRect, REFIID iid, void** updateObject, POINT* updateOffset) = 0;
    virtual HRESULT STDMETHODCALLTYPE EndDraw() = 0;
    virtual HRESULT STDMETHODCALLTYPE Resize(SIZE sizePixels) = 0;
    virtual HRESULT STDMETHODCALLTYPE Scroll(const RECT* scrollRect, const RECT* clipRect, int offsetX, int offsetY) = 0;
    virtual HRESULT STDMETHODCALLTYPE ResumeDraw() = 0;
    virtual HRESULT STDMETHODCALLTYPE SuspendDraw() = 0;
};
MIDL_INTERFACE("A116FF71-F8BF-4C8A-9C98-70779A32A9C8")
ICompositionGraphicsDeviceInterop : public ::IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetRenderingDevice(::IUnknown** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetRenderingDevice(::IUnknown* value) = 0;
};
}  // namespace SkyInterop
__CRT_UUID_DECL(SkyInterop::ICompositionDrawingSurfaceInterop, 0xFD04E6E3, 0xFE0C, 0x4C3C, 0xAB, 0x19, 0xA0, 0x76, 0x01, 0xA5, 0x76, 0xEE)
__CRT_UUID_DECL(SkyInterop::ICompositionGraphicsDeviceInterop, 0xA116FF71, 0xF8BF, 0x4C8A, 0x9C, 0x98, 0x70, 0x77, 0x9A, 0x32, 0xA9, 0xC8)

// Shared objects: no destructors (DLL destructors run under the loader lock,
// where releasing D2D factories hung the Windhawk engine). They are released
// explicitly in Wh_ModUninit after all threads are joined (ReleaseSharedGraphics).
[[clang::no_destroy]] static com_ptr<ID2D1Factory1> g_d2dFactory;
[[clang::no_destroy]] static com_ptr<IDWriteFactory> g_dwFactory;
static std::mutex g_factoryMutex;

static bool EnsureFactories() {
    std::lock_guard lock(g_factoryMutex);
    if (g_d2dFactory && g_dwFactory) return true;
    D2D1_FACTORY_OPTIONS fo{};
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED, __uuidof(ID2D1Factory1), &fo, g_d2dFactory.put_void()))) return false;
    if (FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory), reinterpret_cast<::IUnknown**>(g_dwFactory.put())))) return false;
    return true;
}

// Cache of gradient stop collections. Each collection is a GPU texture;
// creating them every frame is expensive. Colors are rounded to 1/255, positions
// to 1/1000, so smoothly changing opacity yields only a few variants.
struct GradientCache {
    std::mutex m;
    std::map<std::pair<ID2D1Device*, std::vector<int>>, com_ptr<ID2D1GradientStopCollection>> sets;
    std::map<ID2D1Device*, com_ptr<ID2D1Device>> keep;  // the device stays alive while its collections are in the cache
};
[[clang::no_destroy]] static GradientCache g_gradCache;
static std::atomic<int> g_gradientCount{0};  // how many collections were created (for load measurements)

static void DropGradients(ID2D1Device* dev) {
    if (!dev) return;
    std::lock_guard lock(g_gradCache.m);
    std::erase_if(g_gradCache.sets, [&](auto& e) { return e.first.first == dev; });
    g_gradCache.keep.erase(dev);
}

static com_ptr<ID2D1GradientStopCollection> GradientStops(ID2D1DeviceContext* dc, std::initializer_list<D2D1_GRADIENT_STOP> stops) {
    com_ptr<ID2D1Device> dev;
    dc->GetDevice(dev.put());
    std::vector<int> key;
    key.reserve(stops.size() * 5);
    auto q = [](float v) { return (int)std::lround(std::clamp(v, 0.f, 1.f) * 255); };
    for (auto& s : stops) {
        key.push_back((int)std::lround(s.position * 1000));
        key.push_back(q(s.color.r));
        key.push_back(q(s.color.g));
        key.push_back(q(s.color.b));
        key.push_back(q(s.color.a));
    }
    std::lock_guard lock(g_gradCache.m);
    auto k = std::make_pair(dev.get(), std::move(key));
    auto it = g_gradCache.sets.find(k);
    if (it != g_gradCache.sets.end()) return it->second;
    if (g_gradCache.sets.size() > 600) {
        // Overflow (e.g. a long opacity animation): start over.
        g_gradCache.sets.clear();
        g_gradCache.keep.clear();
    }
    // Build the collection from the rounded values so it matches the key.
    std::vector<D2D1_GRADIENT_STOP> v;
    for (size_t i = 0; i < k.second.size(); i += 5)
        v.push_back({k.second[i] / 1000.f, D2D1::ColorF(k.second[i + 1] / 255.f, k.second[i + 2] / 255.f, k.second[i + 3] / 255.f, k.second[i + 4] / 255.f)});
    com_ptr<ID2D1GradientStopCollection> sc;
    dc->CreateGradientStopCollection(v.data(), (UINT32)v.size(), sc.put());
    if (!sc) return nullptr;  // don't cache a failure
    g_gradientCount++;
    g_gradCache.keep[dev.get()] = dev;
    g_gradCache.sets[k] = sc;
    return sc;
}

// Device per render thread: D3D11 → D2D. Sprite bitmaps live on it.
struct Gfx {
    com_ptr<ID3D11Device> d3d;
    com_ptr<ID2D1Device> d2d;
    com_ptr<ID2D1DeviceContext> dc;  // for preparing sprites
    std::map<uint32_t, com_ptr<ID2D1Bitmap1>> discs;
    std::map<std::wstring, com_ptr<IDWriteTextFormat>> formats;

    // On failure everything is reset: a half-created device (d2d present, dc missing)
    // would pass the "device exists" check and crash rendering.
    bool Create() {
        Reset();
        if (!CreateInner()) { Reset(); return false; }
        return true;
    }

    bool CreateInner() {
        if (!EnsureFactories()) return false;
        UINT flags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;
        D3D_FEATURE_LEVEL levels[] = {D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_1, D3D_FEATURE_LEVEL_10_0};
        HRESULT hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags, levels, 4, D3D11_SDK_VERSION, d3d.put(), nullptr, nullptr);
        if (FAILED(hr)) hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, flags, levels, 4, D3D11_SDK_VERSION, d3d.put(), nullptr, nullptr);
        if (FAILED(hr)) { LOG(L"D3D11CreateDevice failed %08X", (unsigned)hr); return false; }
        auto dxgi = d3d.as<IDXGIDevice>();
        {
            com_ptr<IDXGIAdapter> ad;
            DXGI_ADAPTER_DESC desc{};
            if (SUCCEEDED(dxgi->GetAdapter(ad.put())) && SUCCEEDED(ad->GetDesc(&desc)))
                LOG(L"gfx: adapter %s (feature level %X)", desc.Description, (unsigned)d3d->GetFeatureLevel());
        }
        hr = g_d2dFactory->CreateDevice(dxgi.get(), d2d.put());
        if (FAILED(hr)) { LOG(L"CreateDevice(D2D) failed %08X", (unsigned)hr); return false; }
        hr = d2d->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, dc.put());
        if (FAILED(hr)) return false;
        discs.clear();
        return true;
    }

    void Reset() {
        DropGradients(d2d.get());
        discs.clear();
        dc = nullptr;
        d2d = nullptr;
        d3d = nullptr;
    }

    // Soft 64×64 disc (like softDisc in SkyWidget): clouds, fog, light.
    ID2D1Bitmap1* Disc(int r, int g, int b, bool sharp = false) {
        uint32_t key = (r << 16) | (g << 8) | b | (sharp ? 0x1000000u : 0);
        auto it = discs.find(key);
        if (it != discs.end()) return it->second.get();
        com_ptr<ID2D1Bitmap1> bmp;
        D2D1_BITMAP_PROPERTIES1 bp = D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
        if (FAILED(dc->CreateBitmap(D2D1::SizeU(64, 64), nullptr, 0, &bp, bmp.put()))) return nullptr;
        com_ptr<ID2D1Image> old;
        dc->GetTarget(old.put());
        dc->SetTarget(bmp.get());
        dc->BeginDraw();
        dc->Clear(D2D1::ColorF(0, 0, 0, 0));
        D2D1_GRADIENT_STOP st[3] = {{0, Col(r, g, b, 1)}, {sharp ? 0.7f : 0.45f, Col(r, g, b, sharp ? 0.9 : 0.75)}, {1, Col(r, g, b, 0)}};
        com_ptr<ID2D1GradientStopCollection> sc;
        dc->CreateGradientStopCollection(st, 3, sc.put());
        com_ptr<ID2D1RadialGradientBrush> br;
        dc->CreateRadialGradientBrush(D2D1::RadialGradientBrushProperties(D2D1::Point2F(32, 32), D2D1::Point2F(0, 0), 32, 32), sc.get(), br.put());
        if (br) dc->FillRectangle(D2D1::RectF(0, 0, 64, 64), br.get());
        dc->EndDraw();
        dc->SetTarget(old.get());
        discs[key] = bmp;
        return bmp.get();
    }

    IDWriteTextFormat* Format(const wchar_t* family, float size, DWRITE_FONT_WEIGHT w = DWRITE_FONT_WEIGHT_NORMAL) {
        wchar_t key[128];
        const wchar_t* locale = kLangLocales[CurLang()];  // picks Japanese vs Chinese glyphs in the font fallback
        swprintf_s(key, L"%s|%.2f|%d|%s", family, size, (int)w, locale);
        auto it = formats.find(key);
        if (it != formats.end()) return it->second.get();
        com_ptr<IDWriteTextFormat> f;
        if (FAILED(g_dwFactory->CreateTextFormat(family, nullptr, w, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, size, locale, f.put()))) {
            g_dwFactory->CreateTextFormat(L"Segoe UI", nullptr, w, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, size, locale, f.put());
        }
        if (!f) return nullptr;  // text is skipped (CreateTextLayout fails on a null format)
        f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        formats[key] = f;
        return f.get();
    }
};

// Text: layout and metrics.
static com_ptr<IDWriteTextLayout> Layout(IDWriteTextFormat* f, const std::wstring& s, float maxW = 4000, float maxH = 400) {
    com_ptr<IDWriteTextLayout> l;
    g_dwFactory->CreateTextLayout(s.c_str(), (UINT32)s.size(), f, maxW, maxH, l.put());
    return l;
}


// Equal-width digits (like font-variant-numeric: tabular-nums).
static void Tabular(IDWriteTextLayout* l) {
    com_ptr<IDWriteTypography> t;
    if (SUCCEEDED(g_dwFactory->CreateTypography(t.put()))) {
        t->AddFontFeature({DWRITE_FONT_FEATURE_TAG_TABULAR_FIGURES, 1});
        l->SetTypography(t.get(), {0, 0xFFFF});
    }
}

struct Brushes {
    com_ptr<ID2D1SolidColorBrush> solid;
    ID2D1SolidColorBrush* Get(ID2D1DeviceContext* dc, D2D1_COLOR_F c) {
        if (!solid) dc->CreateSolidColorBrush(c, solid.put());
        else solid->SetColor(c);
        if (solid) solid->SetOpacity(1);
        return solid.get();
    }
};

// Text caches: string layouts and glyph positions. Text is drawn every frame but
// rarely changes. Each render thread has its own cache (DirectWrite layouts aren't
// thread-safe). Not thread_local: the taskbar thread isn't ours and outlives the
// mod unload, so ClearTextCaches() clears the caches on unload.
using TextKey = std::tuple<IDWriteTextFormat*, std::wstring, bool>;
struct TextCaches {
    std::map<TextKey, com_ptr<IDWriteTextLayout>> layouts;
    std::map<TextKey, std::vector<std::pair<float, float>>> boxes;
    std::map<std::tuple<IDWriteTextFormat*, std::wstring, float>, com_ptr<IDWriteTextLayout>> trimmed;  // with "…"
};
static std::mutex g_textCacheMutex;
[[clang::no_destroy]] static std::map<DWORD, std::unique_ptr<TextCaches>> g_textCaches;

static TextCaches& MyTextCaches() {
    std::lock_guard lock(g_textCacheMutex);
    auto& p = g_textCaches[GetCurrentThreadId()];
    if (!p) p = std::make_unique<TextCaches>();
    return *p;
}

// Caches of the current thread; freed on that same thread (on mod unload).
static void ClearTextCaches() {
    std::unique_ptr<TextCaches> mine;
    {
        std::lock_guard lock(g_textCacheMutex);
        auto it = g_textCaches.find(GetCurrentThreadId());
        if (it == g_textCaches.end()) return;
        mine = std::move(it->second);
        g_textCaches.erase(it);
    }
}



static IDWriteTextLayout* CachedLayout(IDWriteTextFormat* f, const std::wstring& s, bool tabular) {
    auto& cache = MyTextCaches().layouts;
    auto key = std::make_tuple(f, s, tabular);
    auto it = cache.find(key);
    if (it != cache.end()) return it->second.get();
    if (cache.size() > 1500) cache.clear();
    auto l = Layout(f, s);
    if (!l) return nullptr;
    if (tabular) Tabular(l.get());
    return (cache[key] = l).get();
}

static void DrawTextAt(ID2D1DeviceContext* dc, ID2D1SolidColorBrush* br, IDWriteTextFormat* f, const std::wstring& s, float x, float y,
                       D2D1_COLOR_F c, bool tabular = false) {
    auto l = CachedLayout(f, s, tabular);
    if (!l || !br) return;
    br->SetColor(c);
    dc->DrawTextLayout(D2D1::Point2F(x, y), l, br, D2D1_DRAW_TEXT_OPTIONS_NONE);
}

static com_ptr<ID2D1LinearGradientBrush> LinearBrush(ID2D1DeviceContext* dc, D2D1_POINT_2F a, D2D1_POINT_2F b,
                                                     std::initializer_list<D2D1_GRADIENT_STOP> stops) {
    auto sc = GradientStops(dc, stops);
    com_ptr<ID2D1LinearGradientBrush> br;
    dc->CreateLinearGradientBrush(D2D1::LinearGradientBrushProperties(a, b), sc.get(), br.put());
    return br;
}

static com_ptr<ID2D1RadialGradientBrush> RadialBrush(ID2D1DeviceContext* dc, D2D1_POINT_2F c, float rx, float ry,
                                                     std::initializer_list<D2D1_GRADIENT_STOP> stops) {
    auto sc = GradientStops(dc, stops);
    com_ptr<ID2D1RadialGradientBrush> br;
    dc->CreateRadialGradientBrush(D2D1::RadialGradientBrushProperties(c, D2D1::Point2F(0, 0), rx, ry), sc.get(), br.put());
    return br;
}

static void FillCircle(ID2D1DeviceContext* dc, ID2D1Brush* br, float x, float y, float r) {
    if (!br) return;
    dc->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x, y), r, r), br);
}

// Moon in today's phase (like the 40×40 SVG in SkyWidget): the lit part of the disc
// r=16 is the outer half-arc + terminator. angle: where the lit edge points
// (toward the sun), in radians; 0 = right.
static com_ptr<ID2D1PathGeometry> MoonGeometry(double p) {
    com_ptr<ID2D1PathGeometry> g;
    com_ptr<ID2D1GeometrySink> s;
    if (FAILED(g_d2dFactory->CreatePathGeometry(g.put())) || FAILED(g->Open(s.put()))) return nullptr;
    double k = std::cos(2 * PI * p);
    bool waxing = p < 0.5;
    float rx = (float)std::max(0.01, std::abs(k) * 16);
    bool outerCW = waxing;  // SVG sweep=1 → clockwise
    bool innerCW = waxing ? (k <= 0) : (k > 0);
    s->BeginFigure(D2D1::Point2F(20, 4), D2D1_FIGURE_BEGIN_FILLED);
    s->AddArc(D2D1::ArcSegment(D2D1::Point2F(20, 36), D2D1::SizeF(16, 16), 0,
                               outerCW ? D2D1_SWEEP_DIRECTION_CLOCKWISE : D2D1_SWEEP_DIRECTION_COUNTER_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
    s->AddArc(D2D1::ArcSegment(D2D1::Point2F(20, 4), D2D1::SizeF(rx, 16), 0,
                               innerCW ? D2D1_SWEEP_DIRECTION_CLOCKWISE : D2D1_SWEEP_DIRECTION_COUNTER_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
    s->EndFigure(D2D1_FIGURE_END_CLOSED);
    s->Close();
    return g;
}

static void DrawMoon(ID2D1DeviceContext* dc, Brushes& b, float cx, float cy, float size, double phase, float alpha, float angle) {
    if (alpha <= 0.01f) return;
    float k = size / 40;
    D2D1_MATRIX_3X2_F prev;
    dc->GetTransform(&prev);
    // The lit edge of a waxing moon faces right (0), of a waning one left (π).
    float base = phase < 0.5 ? 0.f : (float)PI;
    float rot = (angle - base) * 180.f / (float)PI;
    dc->SetTransform(D2D1::Matrix3x2F::Translation(-20, -20) * D2D1::Matrix3x2F::Rotation(rot) *
                     D2D1::Matrix3x2F::Scale(k, k) * D2D1::Matrix3x2F::Translation(cx, cy) * prev);
    auto br = b.Get(dc, Col(239, 238, 226, alpha * 0.14));
    auto geo = MoonGeometry(phase);
    if (!br || !geo) {
        dc->SetTransform(prev);
        return;
    }
    FillCircle(dc, br, 20, 20, 19);
    br->SetColor(Col(239, 238, 226, alpha * 0.12));
    FillCircle(dc, br, 20, 20, 16);
    br->SetColor(Col(239, 238, 226, alpha));
    dc->FillGeometry(geo.get(), br);
    // Craters only on the lit part.
    dc->PushLayer(D2D1::LayerParameters1(D2D1::InfiniteRect(), geo.get()), nullptr);
    br->SetColor(Col(201, 198, 178, alpha));
    FillCircle(dc, br, 14, 15, 3.2f);
    FillCircle(dc, br, 25, 24, 2.4f);
    FillCircle(dc, br, 17, 27, 1.6f);
    dc->PopLayer();
    dc->SetTransform(prev);
}

static void DrawSun(ID2D1DeviceContext* dc, Gfx& gfx, Brushes& b, float x, float y, float r, RGBf c, float alpha, float glowPx) {
    if (alpha <= 0.01f) return;
    // Glow: a soft disc (instead of box-shadow / shadowBlur).
    auto disc = gfx.Disc((int)c.r, (int)c.g, (int)c.b);
    float g = r + glowPx * 1.6f;
    dc->DrawBitmap(disc, D2D1::RectF(x - g, y - g, x + g, y + g), alpha * 0.55f, D2D1_INTERPOLATION_MODE_LINEAR);
    auto br = RadialBrush(dc, D2D1::Point2F(x - r * 0.25f, y - r * 0.3f), r * 1.4f, r * 1.4f,
                          {{0, Col(Mix(c, {255, 255, 235}, 0.45), alpha)}, {1, Col(c, alpha)}});
    FillCircle(dc, br.get(), x, y, r);
}



// ============================================================================
// Sky scenes (port of scene.js / band-scene.js from SkyWidget to Direct2D)
// ============================================================================

// CLSID_D2D1GaussianBlur (not linked in mingw)
static const CLSID kGaussianBlur = {0x1feb6d69, 0x2fe6, 0x4ac9, {0x8c, 0x58, 0x1d, 0x7f, 0x93, 0xe7, 0xa6, 0xa5}};

static void Blit(ID2D1DeviceContext* dc, ID2D1Bitmap* bmp, float l, float t, float r, float b, float opacity) {
    if (!bmp || opacity <= 0.003f) return;
    D2D1_RECT_F rc = D2D1::RectF(l, t, r, b);
    dc->DrawBitmap(bmp, &rc, std::min(1.f, opacity), D2D1_INTERPOLATION_MODE_LINEAR, nullptr, nullptr);
}

static void FillRectC(ID2D1DeviceContext* dc, Brushes& b, float l, float t, float r, float bt, D2D1_COLOR_F c) {
    D2D1_RECT_F rc = D2D1::RectF(l, t, r, bt);
    dc->FillRectangle(&rc, b.Get(dc, c));
}

static ID2D1StrokeStyle* RoundStroke(bool dashed);  // 07-panel.cpp, shared and released on unload

static void FillRectBrush(ID2D1DeviceContext* dc, ID2D1Brush* br, float l, float t, float r, float b) {
    if (!br) return;  // brush creation failed (device lost, out of memory): skip, don't crash
    D2D1_RECT_F rc = D2D1::RectF(l, t, r, b);
    dc->FillRectangle(&rc, br);
}

// The aurora "glow" band and other sprites drawn once per device.
struct SceneSprites {
    com_ptr<ID2D1Bitmap1> auroraGreen, auroraRed, rainbow;
    float rainbowW = 0, rainbowH = 0, rainbowDpr = 0;
    bool rainbowLeft = false;
    std::map<uint32_t, com_ptr<ID2D1Bitmap1>> streaks;

    static com_ptr<ID2D1Bitmap1> Target(ID2D1DeviceContext* dc, UINT w, UINT h) {
        com_ptr<ID2D1Bitmap1> bmp;
        D2D1_BITMAP_PROPERTIES1 bp = D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
        dc->CreateBitmap(D2D1::SizeU(w, h), nullptr, 0, &bp, bmp.put());
        return bmp;
    }

    // Vertical gradient fading out at the sides (band() from SkyWidget).
    static com_ptr<ID2D1Bitmap1> Band(ID2D1DeviceContext* dc, std::initializer_list<D2D1_GRADIENT_STOP> stops) {
        auto bmp = Target(dc, 64, 64);
        if (!bmp) return nullptr;
        com_ptr<ID2D1Image> old;
        dc->GetTarget(old.put());
        dc->SetTarget(bmp.get());
        dc->BeginDraw();
        dc->Clear(D2D1::ColorF(0, 0, 0, 0));
        auto v = LinearBrush(dc, D2D1::Point2F(0, 0), D2D1::Point2F(0, 64), stops);
        auto h = LinearBrush(dc, D2D1::Point2F(0, 0), D2D1::Point2F(64, 0),
                             {{0, D2D1::ColorF(0, 0, 0, 0)}, {0.3f, D2D1::ColorF(0, 0, 0, 1)}, {0.7f, D2D1::ColorF(0, 0, 0, 1)}, {1, D2D1::ColorF(0, 0, 0, 0)}});
        D2D1_LAYER_PARAMETERS1 lp = D2D1::LayerParameters1(D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                           D2D1::IdentityMatrix(), 1.0f, h.get());
        dc->PushLayer(&lp, nullptr);
        FillRectBrush(dc, v.get(), 0, 0, 64, 64);
        dc->PopLayer();
        dc->EndDraw();
        dc->SetTarget(old.get());
        return bmp;
    }

    // Raindrop: a vertical stroke, transparent at the top, with soft edges.
    ID2D1Bitmap1* Streak(ID2D1DeviceContext* dc, int r, int g, int b) {
        uint32_t key = (r << 16) | (g << 8) | b;
        auto it = streaks.find(key);
        if (it != streaks.end()) return it->second.get();
        auto bmp = Target(dc, 8, 64);
        if (!bmp) return nullptr;
        com_ptr<ID2D1Image> old;
        dc->GetTarget(old.put());
        dc->SetTarget(bmp.get());
        dc->BeginDraw();
        dc->Clear(D2D1::ColorF(0, 0, 0, 0));
        auto v = LinearBrush(dc, D2D1::Point2F(0, 0), D2D1::Point2F(0, 64), {{0, Col(r, g, b, 0)}, {1, Col(r, g, b, 1)}});
        auto h = LinearBrush(dc, D2D1::Point2F(0, 0), D2D1::Point2F(8, 0),
                             {{0, D2D1::ColorF(0, 0, 0, 0)}, {0.35f, D2D1::ColorF(0, 0, 0, 1)}, {0.65f, D2D1::ColorF(0, 0, 0, 1)}, {1, D2D1::ColorF(0, 0, 0, 0)}});
        D2D1_LAYER_PARAMETERS1 lp = D2D1::LayerParameters1(D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                           D2D1::IdentityMatrix(), 1.0f, h.get());
        dc->PushLayer(&lp, nullptr);
        FillRectBrush(dc, v.get(), 0, 0, 8, 64);
        dc->PopLayer();
        dc->EndDraw();
        dc->SetTarget(old.get());
        streaks[key] = bmp;
        return bmp.get();
    }

    void Ensure(ID2D1DeviceContext* dc) {
        if (!auroraGreen)
            auroraGreen = Band(dc, {{0, Col(90, 235, 155, 0)}, {0.55f, Col(60, 190, 130, 0.4)}, {1, Col(90, 235, 155, 1)}});
        if (!auroraRed)
            auroraRed = Band(dc, {{0, Col(210, 60, 90, 0)}, {0.25f, Col(210, 60, 90, 1)}, {0.6f, Col(210, 60, 90, 0)}, {1, Col(210, 60, 90, 0)}});
    }

    // Rainbow, once per size: an arch rising from below the bottom edge, blurred.
    // left: arch on the left side; the rainbow is always opposite the sun.
    ID2D1Bitmap1* Rainbow(ID2D1DeviceContext* dc, float W, float H, float dpr, bool header, bool left) {
        if (rainbow && rainbowW == W && rainbowH == H && rainbowDpr == dpr && rainbowLeft == left) return rainbow.get();
        rainbowDpr = dpr;
        rainbowLeft = left;
        UINT pw = (UINT)std::ceil(W * dpr), ph = (UINT)std::ceil(H * dpr);
        auto arcs = Target(dc, pw, ph);
        rainbow = Target(dc, pw, ph);
        if (!arcs || !rainbow) return nullptr;
        com_ptr<ID2D1Image> old;
        dc->GetTarget(old.put());
        D2D1_MATRIX_3X2_F oldT;
        dc->GetTransform(&oldT);
        dc->SetTarget(arcs.get());
        dc->BeginDraw();
        dc->Clear(D2D1::ColorF(0, 0, 0, 0));
        dc->SetTransform(D2D1::Matrix3x2F::Scale(dpr, dpr));
        float R = header ? 260.f : W * 0.62f;
        float cx = W * (left ? 0.4f : 0.6f), cy = header ? H + 230 : H + R * 0.42f;
        float lw = header ? 2.6f : 4.f, gap = header ? 2.2f : 3.4f;
        auto inner = RadialBrush(dc, D2D1::Point2F(cx, cy), R - lw * 5, R - lw * 5,
                                 {{0, D2D1::ColorF(1, 1, 1, 0)}, {0.8f, D2D1::ColorF(1, 1, 1, 0.35f)}, {1, D2D1::ColorF(1, 1, 1, 0)}});
        D2D1_ELLIPSE e = D2D1::Ellipse(D2D1::Point2F(cx, cy), R - lw * 5, R - lw * 5);
        if (inner) dc->FillEllipse(&e, inner.get());
        const int cols[7][3] = {{255, 70, 70}, {255, 150, 40}, {255, 225, 60}, {90, 200, 100}, {70, 150, 255}, {90, 90, 225}, {160, 90, 220}};
        com_ptr<ID2D1SolidColorBrush> sb;
        dc->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1), sb.put());
        for (int i = 0; i < 7 && sb; i++) {  // no brush: an empty sprite, not a crash
            sb->SetColor(Col(cols[i][0], cols[i][1], cols[i][2]));
            D2D1_ELLIPSE ring = D2D1::Ellipse(D2D1::Point2F(cx, cy), R - i * gap, R - i * gap);
            dc->DrawEllipse(&ring, sb.get(), lw);
        }
        dc->EndDraw();
        // Blur once (like filter: blur in SkyWidget).
        dc->SetTarget(rainbow.get());
        dc->BeginDraw();
        dc->Clear(D2D1::ColorF(0, 0, 0, 0));
        dc->SetTransform(D2D1::IdentityMatrix());
        com_ptr<ID2D1Effect> blur;
        if (SUCCEEDED(dc->CreateEffect(kGaussianBlur, blur.put()))) {
            blur->SetInput(0, arcs.get());
            blur->SetValue(D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION, (header ? 1.4f : 2.f) * dpr);
            dc->DrawImage(blur.get());
        }
        dc->EndDraw();
        dc->SetTarget(old.get());
        dc->SetTransform(oldT);
        rainbowW = W;
        rainbowH = H;
        return rainbow.get();
    }
};

struct Cloud {
    double x, y, s;
    bool farL;
    double ph;
    double puffs[6][3];
    bool leaving = false, gone = false;
};
struct Drop { double x, y, v, l; };
struct Flake { double x, y, v, r, p, z; };
struct Splash { double x, y, vx, vy, t; };
struct Streak3 { double x, y, z; };
struct HailStone { double x, y, vx, vy, r; int bounces; };
struct IceBit { double x, r, life; };
struct Meteor { double x, y, vx, vy, age, life, len, w; bool big; };
struct TrainDot { double x, y, life; };
struct FogLayer { double y, h, a, s, off, wob; };
struct Star { double x, y, r, o, p, sp; };

class SkyScene {
   public:
    enum Mode { Hero, Band } mode = Hero;
    float W = 100, H = 50, dpr = 1;
    Sky sky;
    bool hasSky = false;
    Place place;
    SkyWeather w;
    bool hasW = false;
    bool dark = true;            // Windows theme (for the band)
    double cloudAlpha = 1;
    bool floor = true;
    std::vector<D2D1_RECT_F> rects;  // text on top: precipitation under it is paler
    std::function<void()> onLightning;
    D2D1_POINT_2F lightAt{46, 24};
    double ptr[2]{0, 0}, ptrT[2]{0, 0};
    double timeShiftMs = 0;

    // State
    bool day = true;
    double k = 1, S = 1.7, t = 0, fade = 1;
    std::vector<Cloud> clouds;
    std::vector<FogLayer> fog;
    std::vector<Drop> drops;
    std::vector<Flake> flakes;
    std::vector<Splash> splashes;
    std::vector<Streak3> streaks;
    std::vector<HailStone> hail;
    std::vector<IceBit> ice;
    std::vector<Meteor> meteors;
    std::vector<TrainDot> train;
    std::vector<Star> stars;
    double pile = 0, flash = 0, nextFlash = 3, nextMeteor = 1e18, bowT = 0;
    int flashCloud = -1;
    std::vector<D2D1_POINT_2F> bolt;
    double east = 1, ang = 0, drift = 4;
    double dusk = 0, underlight = 0, twClock = 2;
    bool warmGold = false;
    D2D1_POINT_2F lightPos{0, 0};
    bool hasLight = false;
    double scrim = 0;
    double sunDim = 1, moonDim = 1;

    void Resize(float w_, float h_, float dpr_) {
        if (std::abs(W - w_) < 0.5f && std::abs(H - h_) < 0.5f && dpr == dpr_) return;
        W = w_;
        H = h_;
        dpr = dpr_;
        if (hasW) Build();
    }

    void SetSky(const Sky& s, const Place& p) {
        bool changed = !hasSky || sky.night != s.night;
        sky = s;
        place = p;
        hasSky = true;
        if (changed && hasW) Build();
    }

    // true = the weather really changed (scene recreated, a transition is needed).
    bool SetWeather(const SkyWeather& nw) {
        if (hasW && w == nw) return false;
        bool same = hasW && SameKind(w, nw);
        w = nw;
        hasW = true;
        if (same) {
            Adjust();
            return false;
        }
        Build();
        fade = 0;
        return true;
    }

    double CloudY(bool farL) { return mode == Band ? Rnd(-10, farL ? 18 : 30) : Rnd(-10, H * (farL ? 0.32 : 0.55)); }

    void NewCloud(bool farL, double x) {
        Cloud c;
        c.x = x;
        c.y = CloudY(farL);
        c.s = Rnd(0.8, 1.6) * (farL ? (mode == Band ? 1.5 : 1.4) : 1) * S;
        c.farL = farL;
        c.ph = Rnd(0, 6);
        for (auto& p : c.puffs) {
            p[0] = Rnd(-6, 42);
            p[1] = Rnd(-2, 14);
            p[2] = Rnd(9, 18);
        }
        clouds.push_back(c);
    }

    int TargetClouds(bool farL) {
        int base = mode == Band ? (farL ? 8 : 12) : (farL ? 9 : 13);
        return (int)std::lround(w.cover * base * k);
    }

    void Build() {
        day = !sky.night;
        k = std::max(0.5, W / 600.0);
        S = mode == Band ? 1 : 1.7;
        clouds.clear();
        for (bool farL : {true, false}) {
            int n = TargetClouds(farL);
            for (int i = 0; i < n; i++) NewCloud(farL, Rnd(-80 * S, W));
        }
        fog.clear();
        if (mode == Band) {
            fog.push_back({0.29, 28, 0.22, 3, Rnd(0, 90), Rnd(0, 6)});
            fog.push_back({0.57, 32, 0.3, 7, Rnd(0, 90), Rnd(0, 6)});
            fog.push_back({0.86, 36, 0.42, 12, Rnd(0, 90), Rnd(0, 6)});
        } else {
            fog.push_back({0.35, 60, 0.22, 3, Rnd(0, 90), Rnd(0, 6)});
            fog.push_back({0.6, 70, 0.3, 7, Rnd(0, 90), Rnd(0, 6)});
            fog.push_back({0.86, 80, 0.42, 12, Rnd(0, 90), Rnd(0, 6)});
        }
        drops.clear();
        flakes.clear();
        splashes.clear();
        streaks.clear();
        hail.clear();
        ice.clear();
        meteors.clear();
        train.clear();
        pile = 0;
        flash = 0;
        nextFlash = Rnd(2, 5);
        flashCloud = -1;
        bolt.clear();
        nextMeteor = w.meteors > 0 ? std::min(4.0, MeteorGap()) : 1e18;
        bowT = 0;
        Wind();
        stars.clear();
        int ns = (int)std::lround(W * H / (mode == Band ? 1400.0 : 900.0));
        for (int i = 0; i < ns; i++)
            stars.push_back({Rnd(0, W), Rnd(0, H * (mode == Band ? 0.9 : 0.85)), Rnd(0.4, mode == Band ? 1.1 : 1.3), Rnd(0.25, 1), Rnd(0, 6), Rnd(1.5, 3.5)});
    }

    void Wind() {
        east = -std::sin(w.windFrom * PI / 180);
        ang = std::atan(w.wind * 0.07 * east);
        drift = (4 + w.wind * 3) * (east < 0 ? -1 : 1);
    }

    double MeteorGap() { return (-std::log(1 - Rnd(0, 0.999)) * 3600) / std::max(1.0, w.meteors); }

    // Soft adjustment (update every 10 min): wind, cloud count, without a reset.
    void Adjust() {
        Wind();
        for (bool farL : {true, false}) {
            int target = TargetClouds(farL);
            int have = 0;
            for (auto& c : clouds) if (c.farL == farL && !c.leaving) have++;
            for (int i = have; i < target; i++) NewCloud(farL, drift > 0 ? Rnd(-260 * S, -100 * S) : Rnd(W + 60, W + 220 * S));
            int extra = have - target;
            for (auto& c : clouds) {
                if (extra <= 0) break;
                if (c.farL == farL && !c.leaving) { c.leaving = true; extra--; }
            }
        }
    }

    bool Under(double x, double y) const {
        for (auto& r : rects) if (x > r.left && x < r.right && y > r.top && y < r.bottom) return true;
        return false;
    }

    double Light(double x, double y) const {
        if (!hasLight) return 0;
        if (mode == Band) return std::max(0.0, 1 - std::hypot(x - lightPos.x, (y - lightPos.y) * 2) / 170);
        return std::max(0.0, 1 - std::hypot(x - lightPos.x, (y - lightPos.y) * 1.5) / 230);
    }

    void Par(double depth, float& ox, float& oy) const {
        ox = (float)(-ptr[0] * depth);
        oy = (float)(-ptr[1] * depth * 0.5);
    }

    // Arc of the sun/moon across the whole sky: q 0 = rising at the left edge, 1 = setting at the right.
    D2D1_POINT_2F Arc(double q, double r) const {
        double x = W * 0.08 + q * W * 0.84;
        double y = H * 0.9 - std::sin(Clamp01(q) * PI) * H * 0.62;
        if (q < 0) y += -q * 900;
        if (q > 1) y += (q - 1) * 900;
        y += r * 0.6 * Clamp01((0.03 - std::min(q, 1 - q)) / 0.03);  // smoothly, without an 11 px jump
        return D2D1::Point2F((float)x, (float)y);
    }

    void ReadTwilight() {
        double now = NowMs() + timeShiftMs;
        auto ev = NearestSunEvent(now, place.lat, place.lon);
        double m = ev.valid ? ev.minutes : 999;
        dusk = (day && ev.valid && std::abs(m) < 45) ? Smooth(Clamp01(!ev.rise ? (m + 45) / 45 : (45 - m) / 45)) : 0;
        underlight = ev.valid ? Smooth(Clamp01(1 - std::abs(m - (!ev.rise ? 5 : -5)) / 50)) : 0;
        warmGold = ev.valid && ev.rise;
    }

    RGBf SkyBase() const {
        RGBf c = sky.color;
        bool night = sky.night;
        if (w.cover > 0.8) c = Mix(c, night ? RGBf{38, 42, 54} : RGBf{150, 160, 176}, 0.55);
        if ((w.rain > 0 || w.snow > 0 || w.thunder) && !night) c = Mix(c, mode == Band ? RGBf{120, 132, 150} : RGBf{140, 150, 166}, mode == Band ? 0.4 : 0.35);
        if (mode == Band && (w.rain > 0 || w.snow > 0 || w.thunder) && night) c = Mix(c, {30, 34, 46}, 0.4);
        return c;
    }

    // Estimated background brightness under a point (for adaptive dimming and text color).
    double EstimateLum(double y) const {
        auto lin = [](double c) { c /= 255; return c <= 0.04045 ? c / 12.92 : std::pow((c + 0.055) / 1.055, 2.4); };
        RGBf base = BackgroundAt(y);
        double L = 0.2126 * lin(base.r) + 0.7152 * lin(base.g) + 0.0722 * lin(base.b);
        // Clouds, fog and haze brighten the sky.
        double cloudL = day ? (w.rain > 0 || w.snow > 0 || w.thunder ? 0.5 : 1.0) : 0.08;
        double cov = std::min(1.0, w.cover * 1.1) * cloudAlpha * (mode == Band ? 0.55 : 0.75);
        L = L * (1 - cov) + cloudL * cov;
        if (w.fog > 0) L = L * (1 - 0.45 * (day ? 1 : 0.35)) + 0.85 * 0.45 * (day ? 1 : 0.35);
        if (w.haze > 0) L += 0.05 * w.haze;
        return std::clamp(L, 0.0, 1.0);
    }

    RGBf BackgroundAt(double y) const {
        RGBf c = SkyBase();
        double f = Clamp01(y / std::max(1.f, H));
        if (mode == Band) {
            RGBf base = dark ? RGBf{24, 26, 32} : RGBf{238, 240, 245};
            double kk = dark ? (sky.night ? 0.3 : 0.26) : 0.3;
            RGBf top = Mix(base, Mix(c, {0, 0, 0}, sky.night ? 0.3 : 0.1), kk);
            RGBf bottom = Mix(base, c, kk * 1.25);
            return Mix(top, bottom, f);
        }
        RGBf top = Mix(c, sky.night ? RGBf{6, 8, 20} : RGBf{40, 90, 170}, sky.night ? 0.45 : 0.28);
        RGBf bottom = Mix(c, {255, 255, 255}, sky.night ? 0.05 : 0.22);
        return Mix(top, bottom, f);
    }

    void DrawBackground(ID2D1DeviceContext* dc, Gfx& gfx, Brushes& b) {
        RGBf top = BackgroundAt(0), bottom = BackgroundAt(H);
        float a = mode == Band ? 0.9f : 1.f;
        auto g = LinearBrush(dc, D2D1::Point2F(0, 0), D2D1::Point2F(0, H), {{0, Col(top, a)}, {1, Col(bottom, a)}});
        FillRectBrush(dc, g.get(), 0, 0, W, H);
        // Dawn/dusk glow at the horizon: sunrise on the left, sunset on the right.
        double glow = sky.glow * (1 - w.cover * 0.6);
        if (glow > 0.01) {
            if (mode == Band) {
                float gx = sky.glowLeft ? 0 : W;
                auto gg = RadialBrush(dc, D2D1::Point2F(gx, H * 1.4f), W * 0.55f, W * 0.55f,
                                      {{0, Col(255, 120, 70, 0.55 * glow)}, {0.4f, Col(240, 140, 170, 0.22 * glow)}, {1, Col(255, 120, 70, 0)}});
                FillRectBrush(dc, gg.get(), 0, 0, W, H);
            } else {
                float gx = sky.glowLeft ? W * 0.1f : W * 0.9f;
                auto gg = RadialBrush(dc, D2D1::Point2F(gx, H), H * 1.1f, H * 1.1f,
                                      {{0, Col(255, 120, 70, 0.65 * glow)}, {0.5f, Col(255, 150, 120, 0.25 * glow)}, {1, Col(255, 120, 70, 0)}});
                FillRectBrush(dc, gg.get(), 0, 0, W, H);
            }
        }
        double starAlpha = sky.night ? sky.stars * (1 - w.cover * 0.9) * (w.fog > 0 ? 0.1 : 1) * (1 - w.haze * 0.6) : 0;
        if (mode == Band) starAlpha *= dark ? 0.8 : 0;
        if (starAlpha > 0.01) {
            float ox = 0, oy = 0;
            Par(4, ox, oy);
            auto br = b.Get(dc, D2D1::ColorF(1, 1, 1, 1));
            for (auto& s : stars) {
                br->SetOpacity((float)(starAlpha * s.o * (0.55 + 0.45 * std::sin(t * s.sp + s.p))));
                FillCircle(dc, br, (float)s.x + ox, (float)s.y + oy, (float)s.r);
            }
            br->SetOpacity(1);
        }
    }

    void DrawBodies(ID2D1DeviceContext* dc, Gfx& gfx, Brushes& b, double dt) {
        if (mode == Band) {
            lightPos = lightAt;
            hasLight = true;
            return;
        }
        double veil = w.cover > 0.8 ? 0.3 : 1 - w.cover * 0.35;
        float ox = 0, oy = 0;
        Par(7, ox, oy);
        // The sun/moon fades behind the taskbar text so it doesn't hinder reading.
        auto behindText = [&](D2D1_POINT_2F p, double r) {
            for (auto& rc : rects)
                if (p.x + r > rc.left && p.x - r < rc.right && p.y + r > rc.top && p.y - r < rc.bottom) return true;
            return false;
        };
        double de = std::min(1.0, dt * 3);
        std::optional<D2D1_POINT_2F> light, sunPt;
        if (sky.sun) {
            double q = *sky.sun;
            double low = 1 - Clamp01(std::sin(Clamp01(q) * PI) * 3);
            double r = 15 + low * 4;
            auto p = Arc(q, r);
            p.x += ox;
            p.y += oy;
            sunPt = p;
            if (q > -0.05 && q < 1.05) {
                sunDim += ((behindText(p, r) ? 0.4 : 1.0) - sunDim) * de;
                DrawSun(dc, gfx, b, p.x, p.y, (float)r, Mix({255, 210, 90}, {255, 110, 60}, low), (float)(veil * sunDim), (float)(22 + low * 10));
                light = p;
            }
        }
        if (sky.moon) {
            double q = *sky.moon;
            bool newMoon = sky.phase < 0.03 || sky.phase > 0.97;
            if (q > -0.08 && q < 1.08 && !newMoon) {
                auto p = Arc(q, 20);
                p.x += ox;
                p.y += oy;
                // The lit edge faces the sun (even when it is below the horizon).
                float angle = sunPt ? std::atan2(sunPt->y - p.y, sunPt->x - p.x) : (sky.phase < 0.5 ? 0.f : (float)PI);
                moonDim += ((behindText(p, 18) ? 0.35 : 1.0) - moonDim) * de;
                DrawMoon(dc, b, p.x, p.y, 44, sky.phase, (float)((sky.night ? 1 : 0.5) * veil * moonDim), angle);
                if (!light || sky.night) light = p;
            }
        }
        D2D1_POINT_2F target = light ? *light : D2D1::Point2F(W * 0.75f, -60);
        if (!hasLight) lightPos = target;
        double e = std::min(1.0, dt * 3);
        lightPos.x += (float)((target.x - lightPos.x) * e);
        lightPos.y += (float)((target.y - lightPos.y) * e);
        hasLight = true;
    }

    void DrawCloud(ID2D1DeviceContext* dc, Gfx& gfx, const Cloud& c) {
        bool wet = w.rain > 0 || w.snow > 0 || w.thunder;
        ID2D1Bitmap1* base;
        ID2D1Bitmap1* lit;
        if (mode == Band && dark) {
            base = gfx.Disc(day ? (wet ? 92 : 128) : 64, day ? (wet ? 100 : 136) : 72, day ? (wet ? 116 : 152) : 92);
            lit = day ? gfx.Disc(170, 170, 160) : gfx.Disc(120, 128, 156);
        } else {
            base = day ? (wet ? gfx.Disc(186, 195, 209) : gfx.Disc(255, 255, 255)) : gfx.Disc(74, 82, 102);
            lit = day ? gfx.Disc(255, 245, 225) : gfx.Disc(154, 162, 192);
        }
        auto duskD = gfx.Disc(222, 196, 216);
        auto warm = warmGold ? gfx.Disc(255, 190, 140) : gfx.Disc(255, 140, 130);
        double blur = (c.farL ? 13 : 8) * (mode == Band ? 1 : 1.5);
        double alpha = (day ? (c.farL ? 0.6 : 0.85) : (mode == Band ? (c.farL ? 0.35 : 0.5) : (c.farL ? 0.4 : 0.6))) * cloudAlpha;
        float ox = 0, oy = 0;
        Par(c.farL ? 12 : 24, ox, oy);
        for (int i = 0; i < 6; i++) {
            double cx = c.x + c.puffs[i][0] * c.s + ox, cy = c.y + c.puffs[i][1] * c.s + oy;
            double d = 2 * (c.puffs[i][2] * c.s * (1 + 0.08 * std::sin(c.ph + i)) + blur);
            float l = (float)(cx - d / 2), tp = (float)(cy - d / 2), r = (float)(cx + d / 2), bt = (float)(cy + d / 2);
            Blit(dc, base, l, tp, r, bt, (float)(alpha * (1 - dusk * 0.8)));
            if (dusk > 0.02) Blit(dc, duskD, l, tp, r, bt, (float)(alpha * dusk * 0.8));
            double under = underlight * (0.45 + 0.55 * cy / H) * (w.cover > 0.8 ? 0.5 : 1);
            if (under > 0.02) Blit(dc, warm, l, tp, r, bt, (float)(alpha * under * 0.9));
            double lk = Light(cx, cy);
            if (lk > 0.02) Blit(dc, lit, l, tp, r, bt, (float)(alpha * lk));
        }
    }

    void DrawAurora(ID2D1DeviceContext* dc, SceneSprites& sp) {
        // Aurora isn't visible in bright twilight: it fades in together with the stars.
        double pulse = (0.8 + 0.2 * std::sin(t * 0.4)) * sky.stars;
        int seg = 14;
        double sw = W / seg;
        dc->SetPrimitiveBlend(D2D1_PRIMITIVE_BLEND_ADD);
        float top = mode == Band ? 0 : H * 0.25f;
        for (int s = 0; s <= seg; s++) {
            double v = 0.55 + 0.45 * std::sin(s * 0.9 + t * 0.22) * std::sin(s * 0.37 - t * 0.15);
            float l = (float)(s * sw - sw * 1.1), r = (float)(l + sw * 2.2);
            Blit(dc, sp.auroraGreen.get(), l, top, r, H + 6, (float)std::min(1.0, 0.45 * w.aurora * pulse * v));
            Blit(dc, sp.auroraRed.get(), l, top, r, H + 6, (float)std::min(1.0, 0.2 * w.aurora * w.aurora * pulse * v));
        }
        dc->SetPrimitiveBlend(D2D1_PRIMITIVE_BLEND_SOURCE_OVER);
    }

    void DrawMeteors(ID2D1DeviceContext* dc, Gfx& gfx, Brushes& b, double dt) {
        nextMeteor -= dt;
        if (nextMeteor <= 0) {
            nextMeteor = MeteorGap();
            bool big = Rnd(0, 1) < 0.1;
            double a = Rnd(0.22, 0.42), sp = big ? 380 : Rnd(520, 720);
            meteors.push_back({Rnd(W * 0.25, W * 1.05), Rnd(-6, H * 0.35), -std::cos(a) * sp, std::sin(a) * sp, 0,
                               big ? 1.3 : Rnd(0.45, 0.75), big ? 0.16 : Rnd(0.08, 0.12), big ? 2.1 : Rnd(0.8, 1.3), big});
        }
        auto dot = gfx.Disc(190, 215, 235);
        for (auto it = train.begin(); it != train.end();) {
            it->life -= dt;
            it->x += 4 * dt;
            if (it->life <= 0) { it = train.erase(it); continue; }
            Blit(dc, dot, (float)it->x - 3, (float)it->y - 3, (float)it->x + 3, (float)it->y + 3, (float)(0.16 * it->life / 2.6 * sky.stars));
            ++it;
        }
        for (auto it = meteors.begin(); it != meteors.end();) {
            auto& m = *it;
            m.age += dt;
            if (m.age > m.life) { it = meteors.erase(it); continue; }
            m.x += m.vx * dt;
            m.y += m.vy * dt;
            double a = std::sin(PI * m.age / m.life) * sky.stars;  // not visible in bright twilight
            if (m.big) train.push_back({m.x, m.y, 2.6});
            float tx = (float)(m.x - m.vx * m.len), ty = (float)(m.y - m.vy * m.len);
            auto tail = LinearBrush(dc, D2D1::Point2F(tx, ty), D2D1::Point2F((float)m.x, (float)m.y),
                                    {{0, D2D1::ColorF(1, 1, 1, 0)}, {1, m.big ? Col(235, 255, 225, a) : Col(255, 255, 255, a * 0.9)}});
            if (tail) dc->DrawLine(D2D1::Point2F(tx, ty), D2D1::Point2F((float)m.x, (float)m.y), tail.get(), (float)m.w, RoundStroke(false));
            if (m.big) {
                auto head = gfx.Disc(220, 255, 210);
                Blit(dc, head, (float)m.x - 9, (float)m.y - 9, (float)m.x + 9, (float)m.y + 9, (float)(0.8 * a));
            }
            ++it;
        }
    }

    void DrawBlizzard(ID2D1DeviceContext* dc, Brushes& b, double dt, const char* snowTone) {
        int dir = east < 0 ? -1 : 1;
        int spawn = (int)(300 * k * std::max(0.6, w.snow) * dt + Rnd(0, 1));
        for (int i = 0; i < spawn; i++) streaks.push_back({dir > 0 ? Rnd(-320, W) : Rnd(0, W + 320), -4, Rnd(0, 1)});
        auto br = b.Get(dc, D2D1::ColorF(1, 1, 1, 1));
        RGBf tone = day ? RGBf{255, 255, 255} : RGBf{232, 237, 246};
        for (auto it = streaks.begin(); it != streaks.end();) {
            double vx = (w.wind * 20 + it->z * 200) * dir, vy = 70 + it->z * 70;
            it->x += vx * dt;
            it->y += vy * dt;
            if (it->y > H + 2 || (dir > 0 ? it->x > W + 30 : it->x < -30)) { it = streaks.erase(it); continue; }
            double a = (0.25 + 0.45 * it->z) * (1 + Light(it->x, it->y));
            if (Under(it->x, it->y)) a *= 0.3;
            br->SetColor(Col(tone, std::min(1.0, a)));
            dc->DrawLine(D2D1::Point2F((float)(it->x - vx * 0.035), (float)(it->y - vy * 0.035)), D2D1::Point2F((float)it->x, (float)it->y), br,
                         (float)(0.6 + it->z * 0.9));
            ++it;
        }
    }

    void DrawHail(ID2D1DeviceContext* dc, Brushes& b, double dt) {
        int spawn = (int)(50 * k * dt + Rnd(0, 1));
        for (int i = 0; i < spawn; i++)
            hail.push_back({Rnd(-20, W + 20), -4, (drift > 0 ? 1 : -1) * w.wind * 8 + Rnd(-10, 10), Rnd(380, 470), Rnd(1.3, 2.5), 0});
        auto fill = [&](double a) { return day ? Col(248, 251, 255, a) : Col(222, 232, 250, a * 0.85); };
        auto br = b.Get(dc, D2D1::ColorF(1, 1, 1, 1));
        for (auto it = hail.begin(); it != hail.end();) {
            auto& h = *it;
            h.vy += 900 * dt;
            h.x += h.vx * dt;
            h.y += h.vy * dt;
            if (h.y >= H - h.r) {
                if (h.bounces >= 2 || !floor) {
                    if (floor && ice.size() < 200) ice.push_back({h.x, h.r * 0.8, Rnd(5, 8)});
                    it = hail.erase(it);
                    continue;
                }
                h.y = H - h.r;
                h.vy = -std::abs(h.vy) * Rnd(0.25, 0.38);
                h.vx += Rnd(-45, 45);
                h.bounces++;
            }
            if (h.x < -30 || h.x > W + 30) { it = hail.erase(it); continue; }
            double a = 0.85 * (1 + Light(h.x, h.y) * 0.6);
            if (Under(h.x, h.y)) a *= 0.5;
            br->SetColor(fill(std::min(1.0, a)));
            FillCircle(dc, br, (float)h.x, (float)h.y, (float)h.r);
            if (day) {
                br->SetColor(Col(110, 140, 180, 0.55));
                D2D1_ELLIPSE e = D2D1::Ellipse(D2D1::Point2F((float)h.x, (float)h.y), (float)h.r, (float)h.r);
                dc->DrawEllipse(&e, br, 0.6f);
            }
            ++it;
        }
        for (auto it = ice.begin(); it != ice.end();) {
            it->life -= dt;
            if (it->life <= 0) { it = ice.erase(it); continue; }
            br->SetColor(fill(std::min(1.0, it->life / 3) * 0.9));
            FillCircle(dc, br, (float)it->x, (float)(H - it->r * 0.9), (float)it->r);
            ++it;
        }
    }

    void Draw(ID2D1DeviceContext* dc, Gfx& gfx, Brushes& b, SceneSprites& sp, double dt) {
        if (!hasSky || !hasW) return;
        sp.Ensure(gfx.dc.get());
        t += dt;
        double e = std::min(1.0, dt * 4);
        ptr[0] += (ptrT[0] - ptr[0]) * e;
        ptr[1] += (ptrT[1] - ptr[1]) * e;
        twClock += dt;
        if (twClock > 1) {
            twClock = 0;
            ReadTwilight();
        }
        fade = std::min(1.0, fade + dt / 1.2);
        DrawBackground(dc, gfx, b);
        DrawBodies(dc, gfx, b, dt);
        {
            float rad = mode == Band ? 200.f : 260.f;
            auto glow = RadialBrush(dc, lightPos, rad, rad,
                                    {{0, day ? Col(255, 214, 120, mode == Band ? 0.18 : 0.25) : Col(220, 225, 255, mode == Band ? 0.08 : 0.12)},
                                     {1, D2D1::ColorF(0, 0, 0, 0)}});
            FillRectBrush(dc, glow.get(), 0, 0, W, H);
        }
        if (w.haze > 0) FillRectC(dc, b, 0, 0, W, H, day ? Col(214, 190, 150, 0.3 * w.haze) : Col(120, 100, 70, 0.2 * w.haze));

        // The new weather fades in: everything below goes into a layer with opacity.
        D2D1_LAYER_PARAMETERS1 lp = D2D1::LayerParameters1(D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                           D2D1::IdentityMatrix(), (float)fade, nullptr);
        bool layer = fade < 0.999;
        if (layer) dc->PushLayer(&lp, nullptr);

        if (day && w.rainbow) {
            bowT += dt;
            double ee = bowT < 4 ? bowT / 4 : bowT < 94 ? 1 : std::max(0.0, (100 - bowT) / 6);
            if (ee > 0) {
                ee = Smooth(ee);
                auto bow = sp.Rainbow(gfx.dc.get(), W, H, dpr, mode == Band, sky.sun && *sky.sun > 0.5);
                Blit(dc, bow, 0, 0, W, H, (float)((mode == Band ? 0.34 : 0.4) * ee));
            }
        }
        if (!day && w.aurora > 0) DrawAurora(dc, sp);
        if (!day && w.meteors > 0) DrawMeteors(dc, gfx, b, dt);

        for (auto& c : clouds) {
            c.x += drift * dt * (c.farL ? 0.45 : 0.8);
            c.ph += dt * 0.3;
            bool out = drift > 0 ? c.x > W + 90 * c.s : c.x < -140 * c.s;
            if (out && c.leaving) c.gone = true;
            else if (out) c.x = drift > 0 ? -140 * c.s : W + 90 * c.s;
            if (!c.gone) DrawCloud(dc, gfx, c);
        }
        clouds.erase(std::remove_if(clouds.begin(), clouds.end(), [](const Cloud& c) { return c.gone; }), clouds.end());

        if (flash > 0) flash -= dt;
        if (w.thunder && !clouds.empty()) {
            nextFlash -= dt;
            if (nextFlash <= 0) {
                flash = 0.22;
                nextFlash = Rnd(3, 7);
                flashCloud = (int)Rnd(0, (double)clouds.size() - 0.001);
                bolt.clear();
                if (Rnd(0, 1) < 0.5) {
                    auto& fc = clouds[flashCloud];
                    double px = fc.x + 18 * fc.s, py = fc.y + 12 * fc.s;
                    bolt.push_back(D2D1::Point2F((float)px, (float)py));
                    double step = mode == Band ? 7 : 12;
                    while (py < H) {
                        py += Rnd(step * 0.7, step * 1.4);
                        px += Rnd(-step, step);
                        bolt.push_back(D2D1::Point2F((float)px, (float)py));
                    }
                }
                if (onLightning) onLightning();
            }
        }

        if (w.fog > 0) {
            double fogAlpha = day ? 1 : 0.35;
            auto puff = day ? gfx.Disc(255, 255, 255) : gfx.Disc(160, 170, 188);
            double step = mode == Band ? 60 : 90, pw = mode == Band ? 150 : 220;
            for (auto& l : fog) {
                l.off = std::fmod(std::fmod(l.off + (drift > 0 ? 1 : -1) * l.s * dt * (1 + w.wind * 0.2), step) + step, step);
                for (int i = -3; i * step < W + pw; i++) {
                    double py = l.y * H + std::sin(i * 1.3 + l.wob + t * 0.15) * (mode == Band ? 4 : 6);
                    float x0 = (float)(i * step + l.off - pw / 2 - 10);
                    Blit(dc, puff, x0, (float)(py - l.h / 2), x0 + (float)pw, (float)(py + l.h / 2), (float)(l.a * fogAlpha * w.fog));
                }
            }
        }

        BeforeParticles(dc, b, dt);

        // Precipitation is the nearest layer: it shifts with the mouse more than anything else.
        float rx = 0, ry = 0;
        Par(34, rx, ry);
        D2D1_MATRIX_3X2_F baseT;
        dc->GetTransform(&baseT);
        dc->SetTransform(D2D1::Matrix3x2F::Translation(rx, ry) * baseT);

        double rainRate = w.rain * (w.drizzle ? (mode == Band ? 120 : 160) : (mode == Band ? 260 : 340)) * k;
        double snowRate = w.blizzard ? 0 : w.snow * (mode == Band ? 60 : 90) * k;
        int nr = (int)(rainRate * dt + Rnd(0, 1)), nsn = (int)(snowRate * dt + Rnd(0, 1));
        for (int i = 0; i < nr; i++)
            drops.push_back({Rnd(-40, W + 40), -8,
                             w.drizzle ? Rnd(mode == Band ? 120 : 140, mode == Band ? 170 : 190) : Rnd(mode == Band ? 330 : 420, mode == Band ? 440 : 540),
                             w.drizzle ? Rnd(2, mode == Band ? 4 : 5) : Rnd(mode == Band ? 7 : 10, mode == Band ? 12 : 16) * (1 + w.rain * 0.4)});
        for (int i = 0; i < nsn; i++)
            flakes.push_back({Rnd(-40, W + 40), -4, Rnd(mode == Band ? 14 : 18, mode == Band ? 26 : 34), Rnd(mode == Band ? 0.9 : 1, mode == Band ? 2.2 : 2.6), Rnd(0, 6), Rnd(0, 1)});

        bool nightTone = !day;
        auto streak = sp.Streak(gfx.dc.get(), nightTone ? 190 : 70, nightTone ? 210 : 105, nightTone ? 255 : 150);
        float angDeg = (float)(-ang * 180 / PI);
        float lw = w.drizzle ? 1.6f : 2.0f;
        D2D1_MATRIX_3X2_F partT;
        dc->GetTransform(&partT);
        for (auto it = drops.begin(); it != drops.end();) {
            auto& d = *it;
            d.y += d.v * dt;
            d.x += std::sin(ang) * d.v * dt;
            if (d.y >= H - 1) {
                if (floor && Rnd(0, 1) < 0.6) splashes.push_back({d.x, H - 1, Rnd(-30, 30), Rnd(-80, -40), 0});
                it = drops.erase(it);
                continue;
            }
            double a = (mode == Band ? 0.42 : 0.5) * (1 + Light(d.x, d.y) * 1.2);
            if (Under(d.x, d.y)) a *= 0.3;
            dc->SetTransform(D2D1::Matrix3x2F::Rotation(angDeg, D2D1::Point2F((float)d.x, (float)d.y)) * partT);
            Blit(dc, streak, (float)d.x - lw / 2, (float)(d.y - d.l), (float)d.x + lw / 2, (float)d.y, (float)std::min(0.85, a));
            ++it;
        }
        dc->SetTransform(partT);
        auto br = b.Get(dc, D2D1::ColorF(1, 1, 1, 1));
        RGBf tone = day ? RGBf{70, 105, 150} : RGBf{190, 210, 255};
        for (auto it = splashes.begin(); it != splashes.end();) {
            it->t += dt;
            if (it->t > 0.3) { it = splashes.erase(it); continue; }
            it->vy += 420 * dt;
            it->x += it->vx * dt;
            it->y += it->vy * dt;
            br->SetColor(Col(tone, 0.5 * (1 - it->t / 0.3)));
            FillCircle(dc, br, (float)it->x, (float)std::min((double)H - 1, it->y), 0.9f);
            ++it;
        }
        RGBf snowTone = day ? RGBf{255, 255, 255} : RGBf{232, 237, 246};
        if (mode == Band && dark) snowTone = {235, 240, 248};
        for (auto it = flakes.begin(); it != flakes.end();) {
            auto& f = *it;
            f.y += f.v * dt * (0.6 + f.z * 0.7);
            f.p += dt * 1.5;
            f.x += std::sin(f.p) * (mode == Band ? 12 : 14) * dt + std::sin(ang) * f.v * dt * 1.6;
            if (f.y >= H - 1) {
                if (floor) pile = std::min(mode == Band ? 2.0 : 4.0, pile + (mode == Band ? 0.003 : 0.004));
                it = flakes.erase(it);
                continue;
            }
            double a = (mode == Band ? 0.35 : 0.4) + f.z * (mode == Band ? 0.4 : 0.45);
            if (Under(f.x, f.y)) a *= 0.3;
            a = std::min(1.0, a * (1 + Light(f.x, f.y)));
            br->SetColor(Col(snowTone, a));
            FillCircle(dc, br, (float)f.x, (float)f.y, (float)(f.r * (0.6 + f.z * 0.6)));
            ++it;
        }
        if (pile > 0) FillRectC(dc, b, 0, (float)(H - pile), W, H + 1, Col(snowTone, 0.55));
        if (w.blizzard) DrawBlizzard(dc, b, dt, nullptr);
        if (w.hail) DrawHail(dc, b, dt);
        dc->SetTransform(baseT);

        if (w.freezing && floor) {
            FillRectC(dc, b, 0, H - 3, W, H, day ? Col(160, 200, 235, 0.45) : Col(160, 210, 255, 0.28));
            for (int i = 0; i < 8; i++) {
                float x = (float)std::fmod(i * W / 8 + t * 20, W);
                FillRectC(dc, b, x, H - 3.5f, x + 1.5f, H - 2, D2D1::ColorF(1, 1, 1, (float)(0.4 + 0.4 * std::sin(t * 4 + i))));
            }
        }

        if (flash > 0 && flashCloud >= 0 && flashCloud < (int)clouds.size()) {
            double f = flash / 0.22;
            auto& fc = clouds[flashCloud];
            float cx = (float)(fc.x + 18 * fc.s), cy = (float)(fc.y + 8 * fc.s);
            float rr = (float)(70 * fc.s);
            auto g = RadialBrush(dc, D2D1::Point2F(cx, cy), rr, rr, {{0, Col(255, 250, 235, 0.6 * f)}, {1, D2D1::ColorF(1, 1, 1, 0)}});
            FillRectBrush(dc, g.get(), 0, 0, W, H);
            FillRectC(dc, b, 0, 0, W, H, D2D1::ColorF(1, 1, 1, (float)(0.07 * f)));
            if (bolt.size() > 1) {
                auto bb = b.Get(dc, Col(221, 221, 238, 0.35 * f));
                for (size_t i = 1; i < bolt.size(); i++) dc->DrawLine(bolt[i - 1], bolt[i], bb, mode == Band ? 3.f : 4.5f);
                bb->SetColor(Col(255, 255, 240, 0.85 * f));
                for (size_t i = 1; i < bolt.size(); i++) dc->DrawLine(bolt[i - 1], bolt[i], bb, mode == Band ? 1.1f : 1.6f);
            }
        }
        if (layer) dc->PopLayer();
    }

    // Taskbar band: adaptive backing under the text (before raindrops and snow).
    void BeforeParticles(ID2D1DeviceContext* dc, Brushes& b, double dt) {
        if (mode != Band) return;
        double bright = std::max(EstimateLum(H * 0.3), EstimateLum(H * 0.7));
        double target;
        if (dark) target = bright > 0.07 ? std::min(0.65, 1 - 0.07 / bright) : 0;
        else {
            double darkL = std::min(EstimateLum(H * 0.3), EstimateLum(H * 0.7));
            target = darkL < 0.45 ? std::min(0.6, (0.45 - darkL) / (1 - darkL)) : 0;
        }
        scrim += (target - scrim) * std::min(1.0, dt * 1.5);
        if (scrim > 0.005) FillRectC(dc, b, 0, 0, W, H, dark ? Col(8, 10, 16, scrim) : Col(250, 251, 253, scrim));
    }
};

// ============================================================================
// Sky capsule (CapsuleScene from SkyWidget)
// ============================================================================

class CapsuleScene {
   public:
    float W = 71, HT = 28;  // logical capsule units (height 28, as in PlayHub)
    com_ptr<ID2D1RoundedRectangleGeometry> clip;  // rounded corners: recreated only when the width changes
    float clipW = -1;
    Sky sky;
    bool hasSky = false;
    std::optional<SkyWeather> w;
    double t = 0;
    std::optional<D2D1_POINT_2F> sunPos, moonPos;
    struct P { double x, y, v, p; };
    std::vector<P> drops, flakes;
    struct F { double x, y, w, s; };
    std::vector<F> fogs;
    double flashV = 0, nextFlash = 2;

    void SetWeather(const SkyWeather& nw) {
        w = nw;
        if (!drops.empty()) return;  // raindrops and snow keep falling
        drops.clear();
        flakes.clear();
        fogs.clear();
        for (int i = 0; i < 18; i++) drops.push_back({Rnd(0, W + 8), Rnd(0, 30), 30 + Rnd(0, 15), 0});
        for (int i = 0; i < 16; i++) flakes.push_back({Rnd(0, W + 8), Rnd(0, 30), 5 + Rnd(0, 4), Rnd(0, 6)});
        for (int i = 0; i < 8; i++) fogs.push_back({i * 12.0, i % 2 ? 18.0 : 11.0, 26 + Rnd(0, 10), 2.0 + (i % 3)});
    }

    D2D1_POINT_2F ArcPoint(double q, double r, double hi, double lo) const {
        double x = r + 3 + q * (W - 2 * r - 6);
        double y = HT * hi - std::sin(Clamp01(q) * PI) * HT * lo;
        double edge = q < 0.06 ? (0.06 - q) / 0.06 : q > 0.94 ? (q - 0.94) / 0.06 : 0;
        y += std::pow(std::min(1.0, edge), 2) * (HT - y + r);
        if (q < 0) y += -q * 220;
        if (q > 1) y += (q - 1) * 220;
        return D2D1::Point2F((float)x, (float)y);
    }

    static D2D1_POINT_2F Ease(std::optional<D2D1_POINT_2F>& prev, D2D1_POINT_2F next, double dt) {
        if (!prev) { prev = next; return next; }
        double k = 1 - std::exp(-dt * 4);
        prev->x += (float)((next.x - prev->x) * k);
        prev->y += (float)((next.y - prev->y) * k);
        return *prev;
    }

    void CloudShape(ID2D1DeviceContext* dc, ID2D1SolidColorBrush* br, double cx, double cy, double s) {
        D2D1_ROUNDED_RECT rr = D2D1::RoundedRect(D2D1::RectF((float)(cx - 6 * s), (float)(cy - 2.5 * s), (float)(cx + 6 * s), (float)(cy + 2.5 * s)),
                                                 (float)(2.5 * s), (float)(2.5 * s));
        dc->FillRoundedRectangle(&rr, br);
        FillCircle(dc, br, (float)(cx - 1.5 * s), (float)(cy - 2.5 * s), (float)(3.5 * s));
        FillCircle(dc, br, (float)(cx + 2.5 * s), (float)(cy - 1.5 * s), (float)(2.5 * s));
    }

    // Draws the capsule in the rectangle (x, y, width, height), in DIPs.
    void Draw(ID2D1DeviceContext* dc, Gfx& gfx, Brushes& b, float x0, float y0, float width, float height, double dt) {
        if (!hasSky) return;
        t += dt;
        float scale = height / HT;
        W = width / scale;
        D2D1_MATRIX_3X2_F prev;
        dc->GetTransform(&prev);
        dc->SetTransform(D2D1::Matrix3x2F::Scale(scale, scale) * D2D1::Matrix3x2F::Translation(x0, y0) * prev);

        bool night = sky.night;
        double cover = w ? w->cover : 0;
        double veil = cover > 0.8 ? 0.35 : 1;
        double nk = sky.stars;  // smooth "nightness": the capsule doesn't flicker at sunset
        RGBf color = sky.color;
        if (cover > 0.8) color = Mix(color, Mix(RGBf{160, 170, 184}, RGBf{38, 42, 54}, nk), 0.55);
        if (w && (w->rain > 0 || w->snow > 0)) color = Mix(color, {150, 160, 176}, 0.3 * (1 - nk));

        D2D1_ROUNDED_RECT rr = D2D1::RoundedRect(D2D1::RectF(0.5f, 0.5f, W - 0.5f, HT - 0.5f), HT / 2 - 0.5f, HT / 2 - 0.5f);
        if (!clip || clipW != W) {
            clip = nullptr;
            clipW = W;
            g_d2dFactory->CreateRoundedRectangleGeometry(&rr, clip.put());
        }
        D2D1_LAYER_PARAMETERS1 lp = D2D1::LayerParameters1(D2D1::InfiniteRect(), clip.get());
        dc->PushLayer(&lp, nullptr);

        auto bg = LinearBrush(dc, D2D1::Point2F(0, 0), D2D1::Point2F(0, HT),
                              {{0, Col(Mix(color, {0, 0, 0}, 0.08 + 0.17 * nk))}, {1, Col(Mix(color, {255, 255, 255}, 0.12 - 0.08 * nk))}});
        FillRectBrush(dc, bg.get(), 0, 0, W, HT);

        double glow = sky.glow * (1 - cover * 0.6);
        if (glow > 0.01) {
            float gx = sky.glowLeft ? 4 : W - 4;
            auto g = RadialBrush(dc, D2D1::Point2F(gx, HT), 36, 36, {{0, Col(255, 120, 70, 0.7 * glow)}, {1, Col(255, 120, 70, 0)}});
            FillRectBrush(dc, g.get(), 0, 0, W, HT);
        }

        double starAlpha = sky.stars * (1 - cover * 0.9);
        if (night && starAlpha > 0.01) {
            const double st[7][3] = {{0.18, 0.22, 0}, {0.7, 0.18, 0.9}, {0.82, 0.68, 1.7}, {0.26, 0.72, 0.5}, {0.5, 0.3, 1.2}, {0.92, 0.3, 2.2}, {0.06, 0.55, 1.4}};
            auto br = b.Get(dc, D2D1::ColorF(1, 1, 1, 1));
            for (auto& s : st) {
                double tw = 0.6 + 0.4 * std::cos((t + s[2]) / 2.8 * PI * 2);
                br->SetOpacity((float)(starAlpha * tw));
                FillCircle(dc, br, (float)(s[0] * W), (float)(s[1] * HT), 0.9f);
            }
            br->SetOpacity(1);
        }

        std::optional<D2D1_POINT_2F> sunPt;
        if (sky.sun) {
            double q = *sky.sun;
            bool up = q > -0.08 && q < 1.08;
            double low = up ? 1 - Clamp01(std::sin(Clamp01(q) * PI) * 3) : 0;
            double r = 5.5 + low;
            auto p = Ease(sunPos, up ? ArcPoint(q, r, 0.74, 0.36) : D2D1::Point2F(W / 2, HT + 12), dt);
            sunPt = ArcPoint(q, r, 0.74, 0.36);
            if (up) DrawSun(dc, gfx, b, p.x, p.y, (float)r, Mix({255, 204, 77}, {255, 110, 60}, low), (float)veil, (float)(7 + 4 * low));
        }
        if (sky.moon) {
            double q = *sky.moon;
            bool newMoon = sky.phase < 0.03 || sky.phase > 0.97;
            bool up = q > -0.1 && q < 1.1 && !newMoon;
            auto p = Ease(moonPos, up ? ArcPoint(q, 9, 0.62, 0.22) : D2D1::Point2F(W / 2, HT + 14), dt);
            float angle = sunPt ? std::atan2(sunPt->y - p.y, sunPt->x - p.x) : (sky.phase < 0.5 ? 0.f : (float)PI);
            if (up) DrawMoon(dc, b, p.x, p.y, 18, sky.phase, (float)((night ? 1 : 0.55) * veil), angle);
        }

        auto br = b.Get(dc, D2D1::ColorF(1, 1, 1, 1));
        if (w) {
            const double cc[6][3] = {{6, 12, 1}, {30, 8, 0.9}, {18, 17, 1.1}, {44, 15, 1}, {-2, 6, 1.1}, {60, 10, 1}};
            int count = w->cover > 0.8 ? 6 : w->cover > 0.05 ? std::max(1, (int)std::lround(w->cover * 4)) : 0;
            D2D1_COLOR_F cloudC = night ? Col(90, 98, 120) : (w->cover > 0.8 || w->rain > 0 || w->snow > 0) ? Col(212, 217, 225) : Col(255, 255, 255);
            double span = W + 24;
            br->SetColor(cloudC);
            br->SetOpacity(night ? 0.85f : 0.95f);
            for (int i = 0; i < count; i++) {
                double cx = std::fmod(std::fmod(cc[i][0] + t * (2 + i) + 12, span) + span, span) - 12;
                CloudShape(dc, br, cx, cc[i][1], cc[i][2]);
            }
            br->SetOpacity(1);
            if (w->fog > 0) {
                auto puff = night ? gfx.Disc(170, 178, 192) : gfx.Disc(255, 255, 255);
                for (auto& f : fogs) {
                    float fx = (float)(std::fmod(f.x + t * f.s, W + f.w) - f.w);
                    Blit(dc, puff, fx, (float)f.y - 5, fx + (float)f.w, (float)f.y + 5, (float)((night ? 0.45 : 0.8) * w->fog));
                }
            }
            if (w->rain > 0) {
                br->SetColor(night ? Col(190, 210, 255, 0.8) : Col(60, 100, 160, 0.75));
                size_t n = (size_t)std::lround(drops.size() * std::max(0.4, w->rain));
                for (size_t i = 0; i < n && i < drops.size(); i++) {
                    auto& d = drops[i];
                    d.y += d.v * dt;
                    d.x += 3 * dt;
                    if (d.y > 32) { d.y = -2; d.x = Rnd(0, W + 4); }
                    dc->DrawLine(D2D1::Point2F((float)(d.x - 0.6), (float)(d.y - 3)), D2D1::Point2F((float)d.x, (float)d.y), br, 0.7f);
                }
            }
            if (w->snow > 0 || w->hail) {
                br->SetColor(night ? Col(232, 237, 246, 0.9) : Col(255, 255, 255));
                for (auto& f : flakes) {
                    f.y += f.v * dt * (w->hail ? 5 : 1);
                    f.p += dt * 2;
                    f.x += (w->blizzard ? 14 : 0) * dt * (w->blizzard ? 3 : 1);
                    if (f.y > 30) { f.y = -2; f.x = Rnd(0, W + 2); }
                    if (f.x > W + 2) f.x = -2;
                    FillCircle(dc, br, (float)(f.x + std::sin(f.p) * 1.2), (float)f.y, w->hail ? 0.9f : 0.8f);
                }
            }
            if (w->thunder) {
                nextFlash -= dt;
                if (nextFlash <= 0) { flashV = 0.2; nextFlash = 2.5 + Rnd(0, 3); }
                if (flashV > 0) {
                    flashV -= dt;
                    FillRectC(dc, b, 0, 0, W, HT, Col(255, 255, 245, 0.55 * std::max(0.0, flashV) / 0.2));
                }
            }
            if (!night && w->rainbow) {
                const int cols[5][3] = {{255, 70, 70}, {255, 190, 60}, {90, 200, 100}, {70, 150, 255}, {160, 90, 220}};
                for (int i = 0; i < 5; i++) {
                    br->SetColor(Col(cols[i][0], cols[i][1], cols[i][2], 0.55));
                    D2D1_ELLIPSE e = D2D1::Ellipse(D2D1::Point2F(W * 0.62f, HT + 10), 22 - i * 1.1f, 22 - i * 1.1f);
                    dc->DrawEllipse(&e, br, 0.9f);
                }
            }
            if (night && w->aurora > 0) {
                auto g = LinearBrush(dc, D2D1::Point2F(0, HT), D2D1::Point2F(0, 0),
                                     {{0, Col(90, 235, 155, 0.45 * w->aurora * sky.stars * (0.8 + 0.2 * std::sin(t * 0.5)))}, {1, Col(90, 235, 155, 0)}});
                FillRectBrush(dc, g.get(), 0, 0, W, HT);
            }
        } else if (!night) {
            br->SetColor(D2D1::ColorF(1, 1, 1, 0.9f));
            CloudShape(dc, br, W * 0.62, HT * 0.62, 1);
        }
        dc->PopLayer();
        br->SetColor(night ? D2D1::ColorF(1, 1, 1, 0.16f) : D2D1::ColorF(1, 1, 1, 0.35f));
        dc->DrawRoundedRectangle(&rr, br, 1 / scale);
        dc->SetTransform(prev);
    }
};



// ============================================================================
// Text animations. Digits roll per position, like the iOS clock: only the digit
// that changed moves, with a little spring and motion blur. Words change with a
// wave across the letters: old letters fade and drift up, new ones rise from below
// one after another.
// ============================================================================

static double Spring(double p) {
    if (p <= 0) return 0;
    if (p >= 1) return 1;
    return 1 - std::exp(-6.5 * p) * std::cos(8.5 * p);
}

static double EaseOutBack(double p) {
    if (p <= 0) return 0;
    if (p >= 1) return 1;
    const double c1 = 1.70158, c3 = c1 + 1;
    return 1 + c3 * std::pow(p - 1, 3) + c1 * std::pow(p - 1, 2);
}

static double EaseOutCubic(double p) { return 1 - std::pow(1 - Clamp01(p), 3); }

// Character positions in a string (x of each character and its width).
static std::vector<std::pair<float, float>> CharBoxes(IDWriteTextFormat* f, const std::wstring& s, bool tabular) {
    auto& cache = MyTextCaches().boxes;
    auto key = std::make_tuple(f, s, tabular);
    if (auto it = cache.find(key); it != cache.end()) return it->second;
    if (cache.size() > 800) cache.clear();
    std::vector<std::pair<float, float>> r;
    auto l = CachedLayout(f, s, tabular);
    if (!l) return std::vector<std::pair<float, float>>(s.size(), {0.f, 0.f});  // callers index by character
    for (UINT32 i = 0; i < s.size(); i++) {
        float x = 0, y = 0;
        DWRITE_HIT_TEST_METRICS m{};
        l->HitTestTextPosition(i, FALSE, &x, &y, &m);
        r.push_back({x, m.width});
    }
    cache[key] = r;
    return r;
}

class RollingNumber {
   public:
    std::wstring cur, prev;
    double t0 = -1e9;
    bool up = true;

    void Set(const std::wstring& s, double now, double oldVal = NAN, double newVal = NAN) {
        if (s == cur) return;
        if (cur.empty()) { cur = s; return; }
        prev = cur;
        cur = s;
        t0 = now;
        up = std::isnan(oldVal) || std::isnan(newVal) ? true : newVal >= oldVal;
    }

    bool Animating(double now) const { return now - t0 < 1.2; }

    // x = left edge, y = top of the line, lineH = line height (clipped to it).
    void Draw(ID2D1DeviceContext* dc, ID2D1SolidColorBrush* br, IDWriteTextFormat* f, float x, float y, float lineH, D2D1_COLOR_F c,
              double now, bool alignRight = false, float width = 0) {
        auto boxesNew = CharBoxes(f, cur, true);
        float wNew = boxesNew.empty() ? 0 : boxesNew.back().first + boxesNew.back().second;
        float baseNew = alignRight ? x + width - wNew : x;
        if (!Animating(now) || prev.empty()) {
            DrawTextAt(dc, br, f, cur, baseNew, y, c, true);
            return;
        }
        auto boxesOld = CharBoxes(f, prev, true);
        float wOld = boxesOld.empty() ? 0 : boxesOld.back().first + boxesOld.back().second;
        float baseOld = alignRight ? x + width - wOld : x;

        D2D1_RECT_F clip = D2D1::RectF(std::min(baseNew, baseOld) - 4, y - 2, std::max(baseNew + wNew, baseOld + wOld) + 4, y + lineH + 2);

        dc->PushAxisAlignedClip(&clip, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        // Match characters from the end: "°" and units stay put, the digits roll.
        size_t n = std::max(cur.size(), prev.size());
        float dist = lineH * 0.95f * (up ? 1 : -1);
        for (size_t j = 0; j < n; j++) {
            bool hasNew = j < cur.size(), hasOld = j < prev.size();
            wchar_t cn = hasNew ? cur[cur.size() - 1 - j] : 0;
            wchar_t co = hasOld ? prev[prev.size() - 1 - j] : 0;
            float xn = hasNew ? baseNew + boxesNew[cur.size() - 1 - j].first : 0;
            float xo = hasOld ? baseOld + boxesOld[prev.size() - 1 - j].first : 0;
            double p = Clamp01((now - t0 - 0.045 * j) / 0.6);
            if (hasNew && hasOld && cn == co) {
                // Same character: it just slides to its new position if the width changed.
                float xx = xo + (xn - xo) * (float)EaseOutCubic(p);
                DrawTextAt(dc, br, f, std::wstring(1, cn), xx, y, c, true);
                continue;
            }
            double e = Spring(p);
            if (hasOld) {
                float oy = (float)(-e * dist);
                D2D1_COLOR_F co2 = c;
                co2.a = c.a * (float)Clamp01(1 - p * 1.6);
                if (co2.a > 0.01f) {
                    DrawTextAt(dc, br, f, std::wstring(1, co), xo, y + oy, co2, true);
                    // Motion blur: a faint copy slightly behind.
                    D2D1_COLOR_F ghost = co2;
                    ghost.a *= 0.3f * (float)(1 - p);
                    DrawTextAt(dc, br, f, std::wstring(1, co), xo, y + oy + dist * 0.12f, ghost, true);
                }
            }
            if (hasNew) {
                float ny = (float)((1 - e) * dist);
                D2D1_COLOR_F cn2 = c;
                cn2.a = c.a * (float)Clamp01(p * 1.4);
                DrawTextAt(dc, br, f, std::wstring(1, cn), xn, y + ny, cn2, true);
                if (p < 0.6) {
                    D2D1_COLOR_F ghost = cn2;
                    ghost.a *= 0.3f * (float)(1 - p / 0.6);
                    DrawTextAt(dc, br, f, std::wstring(1, cn), xn, y + ny + dist * 0.12f, ghost, true);
                }
            }
        }
        dc->PopAxisAlignedClip();
    }
};

class WaveText {
   public:
    std::wstring cur, prev;
    double t0 = -1e9;

    void Set(const std::wstring& s, double now) {
        if (s == cur) return;
        if (cur.empty()) { cur = s; return; }
        prev = cur;
        cur = s;
        t0 = now;
    }

    bool Animating(double now) const { return now - t0 < 0.25 + 0.03 * std::max(cur.size(), prev.size()) + 0.6; }

    void Draw(ID2D1DeviceContext* dc, ID2D1SolidColorBrush* br, IDWriteTextFormat* f, float x, float y, D2D1_COLOR_F c, double now,
              float maxW = 0) {
        if (!Animating(now) || prev.empty()) {
            DrawClipped(dc, br, f, cur, x, y, c, maxW);
            return;
        }
        double el = now - t0;
        // Old letters: in a wave from left to right they fade, lift and shrink.
        auto bo = CharBoxes(f, prev, false);
        for (size_t i = 0; i < prev.size(); i++) {
            double p = Clamp01((el - 0.016 * i) / 0.26);
            if (p >= 1) continue;
            D2D1_COLOR_F cc = c;
            cc.a = c.a * (float)(1 - EaseOutCubic(p));
            DrawTextAt(dc, br, f, std::wstring(1, prev[i]), x + bo[i].first, y - (float)(EaseOutCubic(p) * 5), cc, false);
        }
        // New letters: rise from below with a slight overshoot, one after another.
        auto bn = CharBoxes(f, cur, false);
        for (size_t i = 0; i < cur.size(); i++) {
            double p = Clamp01((el - 0.14 - 0.028 * i) / 0.42);
            if (p <= 0) continue;
            double e = EaseOutBack(p);
            D2D1_COLOR_F cc = c;
            cc.a = c.a * (float)Clamp01(p * 1.5);
            float xx = x + bn[i].first + (float)((1 - EaseOutCubic(p)) * 2.5);
            DrawTextAt(dc, br, f, std::wstring(1, cur[i]), xx, y + (float)((1 - e) * 7), cc, false);
        }
    }

    static void DrawClipped(ID2D1DeviceContext* dc, ID2D1SolidColorBrush* br, IDWriteTextFormat* f, const std::wstring& s, float x, float y,
                            D2D1_COLOR_F c, float maxW) {
        if (maxW <= 0) {
            DrawTextAt(dc, br, f, s, x, y, c);
            return;
        }
        // Layout with "…" comes from the cache: the capsule description is drawn every frame.
        auto& cache = MyTextCaches().trimmed;
        auto key = std::make_tuple(f, s, maxW);
        auto it = cache.find(key);
        if (it == cache.end()) {
            if (cache.size() > 300) cache.clear();
            auto l = Layout(f, s, maxW);
            if (!l) return;
            DWRITE_TRIMMING tr{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
            com_ptr<IDWriteInlineObject> ell;
            g_dwFactory->CreateEllipsisTrimmingSign(f, ell.put());
            l->SetTrimming(&tr, ell.get());
            it = cache.emplace(key, l).first;
        }
        if (!br) return;
        br->SetColor(c);
        dc->DrawTextLayout(D2D1::Point2F(x, y), it->second.get(), br, D2D1_DRAW_TEXT_OPTIONS_NONE);
    }
};



// ============================================================================
// Taskbar: finding the XAML, capsule on the left, sky behind the icons, frame loop.
// ============================================================================

namespace Controls = winrt::Windows::UI::Xaml::Controls;
namespace Media = winrt::Windows::UI::Xaml::Media;
namespace Hosting = winrt::Windows::UI::Xaml::Hosting;

static void PanelToggle(RECT anchorPx);  // 07-panel

// --- taskbar.dll symbols: path from the taskbar window to its XAML ----------

using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void* taskbarHostSharedPtr);
static CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original = nullptr;
using TaskbarHost_FrameHeight_t = int(WINAPI*)(void* pThis);
static TaskbarHost_FrameHeight_t TaskbarHost_FrameHeight_Original = nullptr;
using RefCountBase_Decref_t = void(WINAPI*)(void* pThis);
static RefCountBase_Decref_t RefCountBase_Decref_Original = nullptr;
static void* CTaskBand_ITaskListWndSite_vftable = nullptr;

// Why the taskbar isn't found, logged when the reason changes (the injector retries every 3 s).
static std::mutex g_stageMutex;
static wchar_t g_stage[160] = L"";
static void Stage(const wchar_t* what, ...) {
    wchar_t b[160];
    va_list ap;
    va_start(ap, what);
    _vsnwprintf_s(b, _countof(b), _TRUNCATE, what, ap);  // a long message is cut, never a crash in Explorer
    va_end(ap);
    {
        std::lock_guard lk(g_stageMutex);
        if (wcscmp(b, g_stage) == 0) return;
        wcscpy_s(g_stage, b);
    }
    LOG(L"taskbar: %s", b);
}
static void ClearStage() {
    std::lock_guard lk(g_stageMutex);
    g_stage[0] = 0;
}

static bool HookTaskbarSymbols() {
    HMODULE module = LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        LOG(L"taskbar.dll not loaded");
        return false;
    }
    // Addresses only (no function hooks), so no conflict with mods that hook
    // the same taskbar.dll functions.
    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"}, &CTaskBand_ITaskListWndSite_vftable},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
         &CTaskBand_GetTaskbarHost_Original},
        {{LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"}, &TaskbarHost_FrameHeight_Original},
        {{LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"}, &RefCountBase_Decref_Original},
    };
    return WindhawkUtils::HookSymbols(module, taskbarDllHooks, std::size(taskbarDllHooks));
}

static HWND FindTaskbarWindow() {
    HWND h = nullptr;
    while ((h = FindWindowExW(nullptr, h, L"Shell_TrayWnd", nullptr)) != nullptr) {
        DWORD pid = 0;
        GetWindowThreadProcessId(h, &pid);
        if (pid == GetCurrentProcessId()) return h;
    }
    return nullptr;
}

static XamlRoot GetTaskbarXamlRoot(HWND taskbar) {
    if (!CTaskBand_GetTaskbarHost_Original || !TaskbarHost_FrameHeight_Original || !RefCountBase_Decref_Original ||
        !CTaskBand_ITaskListWndSite_vftable) {
        Stage(L"symbols missing: host %d frame %d decref %d vftable %d", !!CTaskBand_GetTaskbarHost_Original,
              !!TaskbarHost_FrameHeight_Original, !!RefCountBase_Decref_Original, !!CTaskBand_ITaskListWndSite_vftable);
        return nullptr;
    }
    HWND band = (HWND)GetPropW(taskbar, L"TaskbandHWND");
    if (!band) { Stage(L"no TaskbandHWND"); return nullptr; }
    void* taskBand = (void*)GetWindowLongPtrW(band, 0);
    if (!taskBand) { Stage(L"no CTaskBand"); return nullptr; }
    void* site = taskBand;
    for (int i = 0;; i++) {
        if (*(void**)site == CTaskBand_ITaskListWndSite_vftable) break;
        if (i == 20) { Stage(L"ITaskListWndSite not found in CTaskBand"); return nullptr; }
        site = (void**)site + 1;
    }
    void* hostPtr[2]{};
    CTaskBand_GetTaskbarHost_Original(site, hostPtr);
    struct Release {
        void* r;
        ~Release() { if (r) RefCountBase_Decref_Original(r); }
    } rel{hostPtr[1]};
    if (!hostPtr[0]) { Stage(L"no TaskbarHost"); return nullptr; }
    // The offset of the taskbar element is read from TaskbarHost::FrameHeight's
    // code (same as XamlRootFromTaskbarHostSharedPtr in taskbar-multirow).
    size_t offset = 0;
#if defined(_M_X64)
    // 48:83EC XX | sub rsp,XX
    // 48:83C1 XX | add rcx,XX
    const BYTE* b = (const BYTE*)TaskbarHost_FrameHeight_Original;
    if (b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 && b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F)
        offset = b[7];
#elif defined(_M_ARM64)
    // 7f2303d5 pacibsp
    // fd7bbfa9 stp     fp, lr, [sp, #-0x10]!
    // fd030091 mov     fp, sp
    // 080c41f8 ldr     x8, [x0, #XX]!
    const DWORD* p = (const DWORD*)TaskbarHost_FrameHeight_Original;
    if (p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD && p[2] == 0x910003FD && (p[3] & 0xFFF00FE0) == 0xF8400C00)
        offset = (p[3] >> 12) & 0xFF;
#else
#error "Unsupported architecture"
#endif
    if (!offset) {
        const BYTE* c = (const BYTE*)TaskbarHost_FrameHeight_Original;
        wchar_t hex[16 * 3 + 1]{};
        for (int i = 0; i < 16; i++) swprintf_s(hex + i * 3, 4, L"%02X ", c[i]);
        Stage(L"unsupported FrameHeight code %s", hex);
        return nullptr;
    }
    auto unk = *(::IUnknown**)((BYTE*)hostPtr[0] + offset);
    if (!unk) { Stage(L"no taskbar element at offset %u", (unsigned)offset); return nullptr; }
    FrameworkElement el{nullptr};
    unk->QueryInterface(winrt::guid_of<FrameworkElement>(), winrt::put_abi(el));
    if (!el) { Stage(L"taskbar element is not a FrameworkElement (offset %u)", (unsigned)offset); return nullptr; }
    auto root = el.XamlRoot();
    if (!root) Stage(L"no XamlRoot");
    return root;
}

// Run a function on the window's thread (XAML is accessible only from it).
// A message that timed out isn't cancelled: Windows will deliver it later. So
// the job lives here with a sequence number, not on the caller's stack; a late
// message with an old number finds nothing.
static UINT g_runMsg = 0;
static std::mutex g_runCallers;  // one at a time: two hooks would run the job twice
static std::mutex g_runState;
static std::shared_ptr<std::function<void()>> g_runJob;
static LPARAM g_runSeq = 0;

static LRESULT CALLBACK RunHookProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION) {
        auto cwp = (const CWPSTRUCT*)lParam;
        if (cwp->message == g_runMsg) {
            std::shared_ptr<std::function<void()>> job;
            {
                std::lock_guard lk(g_runState);
                if (cwp->lParam == g_runSeq) job = std::move(g_runJob);
            }
            if (job) (*job)();
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

static bool RunOnWindowThread(HWND hwnd, std::function<void()> fn) {
    if (!g_runMsg) g_runMsg = RegisterWindowMessageW(L"Skyglass_RunOnWindowThread");
    DWORD tid = GetWindowThreadProcessId(hwnd, nullptr);
    if (!tid) { Stage(L"no thread for the taskbar window"); return false; }
    if (tid == GetCurrentThreadId()) {
        fn();
        return true;
    }
    std::lock_guard callers(g_runCallers);
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, RunHookProc, nullptr, tid);
    if (!hook) { Stage(L"SetWindowsHookEx failed: %lu", GetLastError()); return false; }
    LPARAM seq;
    {
        std::lock_guard lk(g_runState);
        seq = ++g_runSeq;
        g_runJob = std::make_shared<std::function<void()>>(std::move(fn));
    }
    DWORD_PTR res = 0;
    LRESULT ok = SendMessageTimeoutW(hwnd, g_runMsg, 0, seq, SMTO_NORMAL, 4000, &res);
    DWORD sendErr = ok ? 0 : GetLastError();
    UnhookWindowsHookEx(hook);
    std::lock_guard lk(g_runState);
    bool ran = !g_runJob;  // job was taken = done (or running right now)
    g_runJob = nullptr;
    if (!(ok != 0 && ran)) Stage(L"taskbar thread job: sent %d, taken %d, error %lu", ok != 0, (int)ran, sendErr);
    return ok != 0 && ran;
}

// --- Finding elements ---------------------------------------------------------

static FrameworkElement FindChild(DependencyObject parent, std::function<bool(FrameworkElement const&)> pred, int depth = 0) {
    if (!parent || depth > 40) return nullptr;
    int n = Media::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < n; i++) {
        auto child = Media::VisualTreeHelper::GetChild(parent, i).try_as<FrameworkElement>();
        if (!child) continue;
        if (pred(child)) return child;
        if (auto r = FindChild(child, pred, depth + 1)) return r;
    }
    return nullptr;
}

static FrameworkElement FindDirect(DependencyObject parent, const wchar_t* name) {
    if (!parent) return nullptr;
    int n = Media::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < n; i++) {
        auto child = Media::VisualTreeHelper::GetChild(parent, i).try_as<FrameworkElement>();
        if (child && child.Name() == name) return child;
    }
    return nullptr;
}

// Debug: dump the taskbar element tree to the log (dev-dumptree.flag, one-shot).
static void DumpTree(FrameworkElement const& el, UIElement const& root, int depth) {
    if (!el || depth > 14 || el.Visibility() != Visibility::Visible || el.ActualWidth() < 1) return;
    wf::Point p{};
    try { p = el.TransformToVisual(root).TransformPoint({0, 0}); } catch (...) {}
    LOG(L"%*s%s '%s' x=%.0f y=%.0f w=%.0f h=%.0f", depth * 2, L"", winrt::get_class_name(el).c_str(), el.Name().c_str(),
        p.X, p.Y, el.ActualWidth(), el.ActualHeight());
    int n = Media::VisualTreeHelper::GetChildrenCount(el);
    for (int i = 0; i < n; i++)
        if (auto c = Media::VisualTreeHelper::GetChild(el, i).try_as<FrameworkElement>()) DumpTree(c, root, depth + 1);
}

// --- State on the taskbar thread ----------------------------------------------

// Render layer attached to a XAML element (SetElementChildVisual).
// The capsule is its own Grid (grid == anchor); the sky is a visual layer above the
// taskbar background (anchor is TaskbarBackground, no element of its own).
struct SurfaceHost {
    Controls::Grid grid{nullptr};
    FrameworkElement anchor{nullptr};
    wuc::SpriteVisual visual{nullptr};
    wuc::CompositionDrawingSurface surface{nullptr};
    float w = 0, h = 0, scale = 1;
};

// No destructor at process exit: XAML and composition objects must not be
// released under the loader lock. They are released on the taskbar thread on unload.
[[clang::no_destroy]] static struct TaskbarState {
    HWND taskbar = nullptr;
    bool injected = false;
    Gfx gfx;
    Brushes brushes;
    SceneSprites sprites;
    wuc::Compositor compositor{nullptr};
    wuc::CompositionGraphicsDevice graphics{nullptr};
    SurfaceHost cap, sky;
    Controls::Grid rootGrid{nullptr};

    winrt::event_token renderingToken{};
    bool rendering = false;
    DispatcherTimer timer{nullptr};
    int timerFps = 0;
    double lastFrame = 0, lastTick = 0;
    uint32_t seenVersion = ~0u;  // "nothing seen yet": even version 0 shows "Loading…"
    WeatherData data;
    Sky skyNow;
    double lastSkyCalc = 0;
    CapsuleScene capsule;
    SkyScene band, bandLeaving;
    double leavingAlpha = 0;
    RollingNumber tempText;
    WaveText descText;
    float capW = 182;  // capsule width: as wide as its text needs, at most kCapW
    double hover = 0, hoverT = 0, press = 0, pressT = 0;
    bool darkTaskbar = true;
    double lastThemeCheck = 0;
    double lastLightCalc = 0;
    double appliedOffset = -1;
    double lastVisCheck = 0;
    bool skyMissing = false;  // no taskbar background (different build, another mod): no sky
    bool bgHidden = false;    // background hidden by another mod
    bool skyOff = false;      // sky not visible: energy saver or hidden background
    bool capShown = true;
    winrt::event_token deviceReplacedToken{};
    double nextFrame = 0;
    bool paused = false;
    bool saver = false;      // energy saver: the sky behind the icons stands still (redrawn every 2 s), only the capsule is animated
    double lastSaverSky = 0; // ms of the last sky redraw in energy saver
    bool lightText = true;   // white capsule text (by theme or by background brightness)
    double lastSample = 0;
} g_tb;

static std::atomic<bool> g_unloading{false};

static bool SystemUsesDarkTheme(bool apps) {
    if (DevFlag(L"dark")) return true;  // test the dark theme without changing Windows settings
    DWORD v = 1, size = sizeof(v);
    RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                 apps ? L"AppsUseLightTheme" : L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &v, &size);
    return v == 0;
}

static bool EnsureGraphics() {
    if (g_tb.graphics) return true;
    if (!g_tb.gfx.d2d && !g_tb.gfx.Create()) return false;
    auto interop = g_tb.compositor.as<ABI::Windows::UI::Composition::ICompositorInterop>();
    winrt::check_hresult(interop->CreateGraphicsDevice(g_tb.gfx.d2d.get(),
        reinterpret_cast<ABI::Windows::UI::Composition::ICompositionGraphicsDevice**>(winrt::put_abi(g_tb.graphics))));
    // GPU "lost" (sleep, driver): recreate and keep drawing.
    g_tb.deviceReplacedToken = g_tb.graphics.RenderingDeviceReplaced([](auto&&, auto&&) {
        LOG(L"rendering device replaced");
        g_tb.sprites = SceneSprites{};
        g_tb.brushes = Brushes{};  // a brush from the old device can't draw on the new one
    });
    return true;
}

static void SizeHost(SurfaceHost& h) {
    if (!h.anchor) return;
    float w = (float)h.anchor.ActualWidth(), hh = (float)h.anchor.ActualHeight();
    float scale = 1;
    if (auto xr = h.anchor.XamlRoot()) scale = (float)xr.RasterizationScale();
    if (w < 1 || hh < 1) return;
    if (std::abs(w - h.w) < 0.5f && std::abs(hh - h.h) < 0.5f && scale == h.scale && h.surface) return;
    h.w = w;
    h.h = hh;
    h.scale = scale;
    h.visual.Size({w, hh});
    winrt::Windows::Graphics::SizeInt32 px{(int)std::ceil(w * scale), (int)std::ceil(hh * scale)};
    if (!h.surface) {
        h.surface = g_tb.graphics.CreateDrawingSurface2(px, winrt::Windows::Graphics::DirectX::DirectXPixelFormat::B8G8R8A8UIntNormalized,
                                                       winrt::Windows::Graphics::DirectX::DirectXAlphaMode::Premultiplied);
        auto brush = g_tb.compositor.CreateSurfaceBrush(h.surface);
        brush.Stretch(wuc::CompositionStretch::Fill);
        h.visual.Brush(brush);
    } else {
        h.surface.Resize(px);
    }
}

// New device after losing the GPU (sleep, driver update).
static bool RecreateDevice() {
    g_tb.sprites = SceneSprites{};
    g_tb.brushes = Brushes{};  // a brush from the old device can't draw on the new one
    if (!g_tb.gfx.Create()) return false;  // try again on the next frame
    auto gi = g_tb.graphics.as<SkyInterop::ICompositionGraphicsDeviceInterop>();
    gi->SetRenderingDevice(g_tb.gfx.d2d.get());
    return true;
}

template <typename F>
static void DrawOn(SurfaceHost& h, F&& draw) {
    if (!h.surface || h.w < 1) return;
    if (!g_tb.gfx.dc && !RecreateDevice()) return;
    auto interop = h.surface.as<SkyInterop::ICompositionDrawingSurfaceInterop>();
    com_ptr<ID2D1DeviceContext> dc;
    POINT off{};
    HRESULT hr = interop->BeginDraw(nullptr, __uuidof(ID2D1DeviceContext), dc.put_void(), &off);
    static int failures = 0;
    if (FAILED(hr) && failures++ < 5) LOG(L"BeginDraw failed %08X", (unsigned)hr);
    if (FAILED(hr)) {
        if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET || hr == D2DERR_RECREATE_TARGET) {
            LOG(L"device lost (%08X), recreating", (unsigned)hr);
            RecreateDevice();
        }
        return;
    }
    dc->SetTransform(D2D1::Matrix3x2F::Scale(h.scale, h.scale) * D2D1::Matrix3x2F::Translation((float)off.x, (float)off.y));
    D2D1_RECT_F clear = D2D1::RectF(0, 0, h.w, h.h);
    dc->PushAxisAlignedClip(&clear, D2D1_ANTIALIAS_MODE_ALIASED);
    dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    dc->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    // The shared solid brush is created once; if that fails, skip the frame.
    if (g_tb.brushes.Get(dc.get(), D2D1::ColorF(0, 0, 0, 0))) draw(dc.get());
    dc->PopAxisAlignedClip();
    interop->EndDraw();
}

// --- Capsule ------------------------------------------------------------------

static const float kCapW = 182;

static void DrawCapsuleFrame(ID2D1DeviceContext* dc, double dt, double now) {
    auto& s = g_tb;
    float W = s.cap.w, H = s.cap.h;
    auto br = s.brushes.Get(dc, D2D1::ColorF(1, 1, 1, 1));
    // Hover highlight, like the taskbar buttons.
    s.hover += (s.hoverT - s.hover) * std::min(1.0, dt * 12);
    s.press += (s.pressT - s.press) * std::min(1.0, dt * 18);
    double bgA = s.hover * 0.075 - s.press * 0.03;
    if (bgA > 0.003) {
        D2D1_ROUNDED_RECT rr = D2D1::RoundedRect(D2D1::RectF(0, 2, W, H - 2), 6, 6);
        br->SetColor(s.lightText ? D2D1::ColorF(1, 1, 1, (float)bgA) : D2D1::ColorF(0, 0, 0, (float)(bgA * 0.75)));
        dc->FillRoundedRectangle(&rr, br);
    }
    // Sky capsule: grows slightly with a spring on hover.
    float ch = 26, cw = 66;
    float sc = (float)(1 + 0.06 * s.hover - 0.03 * s.press);
    float cx = 6 + cw / 2, cy = H / 2;
    if (s.hover > 0.02) {
        auto glow = s.gfx.Disc(140, 180, 255);
        float gw = cw * 0.75f * sc, gh = ch * 1.1f * sc;
        Blit(dc, glow, cx - gw, cy - gh, cx + gw, cy + gh, (float)(0.22 * s.hover));
    }
    s.capsule.Draw(dc, s.gfx, s.brushes, cx - cw * sc / 2, cy - ch * sc / 2, cw * sc, ch * sc, dt);

    // Text: temperature (rolling digits) and description (letter wave).
    D2D1_COLOR_F fg = s.lightText ? D2D1::ColorF(1, 1, 1, 1) : Col(27, 27, 31);
    D2D1_COLOR_F fg2 = s.lightText ? D2D1::ColorF(1, 1, 1, 0.72f) : Col(0, 0, 0, 0.62);
    float tx = 6 + cw + 9;
    auto fTemp = s.gfx.Format(L"Segoe UI Variable Text", 14.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD);
    auto fDesc = s.gfx.Format(L"Segoe UI Variable Text", 11.5f);
    float lineT = 19, lineD = 15;
    float top = (H - (lineT + lineD - 2)) / 2;
    br = s.brushes.Get(dc, fg);
    s.tempText.Draw(dc, br, fTemp, tx, top, lineT, fg, now);
    s.descText.Draw(dc, br, fDesc, tx, top + lineT - 2, fg2, now, W - tx - 6);
}

// --- Frame --------------------------------------------------------------------

// Tooltip on hover and name for Narrator: place, weather,
// "feels like", update time.
static void UpdateCapsuleTip(WeatherData const& d) {
    auto& g = g_tb.cap.grid;
    if (!g) return;
    std::wstring tip;
    if (!d.place.name.empty()) tip = d.place.name + L"\n";
    if (d.valid) {
        tip += std::wstring(WmoText(d.cur.code, false)) + L", " + FmtTemp(d.cur.temp);
        if (!std::isnan(d.cur.feels)) tip += L"\n" + std::wstring(T(S_FEELS)) + L" " + FmtTemp(d.cur.feels);
        tip += L"\n" + std::wstring(T(S_UPDATED)) + L" " + FmtTime(d.fetchedAt);
        if (d.error) tip += L" · " + std::wstring(T(S_NO_CONNECTION));
    } else {
        tip += d.noPlace ? T(S_SETTINGS_HINT) : d.error ? T(S_NO_CONNECTION) : T(S_LOADING);
    }
    Controls::ToolTipService::SetToolTip(g, winrt::box_value(tip));
    Automation::AutomationProperties::SetName(g, tip);
}

// "Size to fit": the capsule is no wider than the icon plus the longer of the two text lines.
static void ApplyCapsuleOffset();
static void FitCapsuleWidth() {
    auto& s = g_tb;
    if (!s.cap.grid) return;
    auto width = [&](const wchar_t* font, float size, DWRITE_FONT_WEIGHT w, const std::wstring& t) {
        auto l = CachedLayout(s.gfx.Format(font, size, w), t, false);
        DWRITE_TEXT_METRICS m{};
        if (l) l->GetMetrics(&m);
        return m.widthIncludingTrailingWhitespace;
    };
    float tx = 6 + 66 + 9;  // where the text starts (DrawCapsuleFrame)
    float tw = std::max(width(L"Segoe UI Variable Text", 14.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD, s.tempText.cur),
                        width(L"Segoe UI Variable Text", 11.5f, DWRITE_FONT_WEIGHT_NORMAL, s.descText.cur));
    float w = std::clamp(std::ceil(tx + tw + 10), 100.f, kCapW);
    if (std::abs(w - s.capW) < 0.5f) return;
    s.capW = w;
    LOG(L"capsule width %.0f (text %.0f)", w, tw);
    s.cap.grid.Width(w);
    ApplyCapsuleOffset();
}

static void UpdateData(double now) {
    auto& s = g_tb;
    uint32_t v = g_dataVersion.load();
    bool fresh = v != s.seenVersion;
    if (fresh) {
        s.seenVersion = v;
        s.data = Snapshot();
        Guard(L"tip", [&] { UpdateCapsuleTip(s.data); });
        if (!s.data.valid) {  // before the place check: "Loading…" is needed even while there is no place
            s.tempText.Set(L"—°", now / 1000.0);
            s.descText.Set(s.data.noPlace ? T(S_SET_CITY) : s.data.error ? T(S_NO_CONNECTION) : T(S_LOADING), now / 1000.0);
        }
    }
    if (!s.data.valid && !s.data.place.valid()) return;
    if (fresh || now - s.lastSkyCalc > 30000) {
        s.lastSkyCalc = now;
        // Effect preview expired: return to the real weather.
        if (s.data.demo) {
            auto d = Snapshot();
            if (!d.demo) s.data = d;
        }
        double skyTime = NowMs() + s.data.timeShiftMs;
        s.skyNow = SkyAt(skyTime, s.data.place.lat, s.data.place.lon);
        s.capsule.sky = s.skyNow;
        s.capsule.hasSky = true;
        s.band.timeShiftMs = s.data.timeShiftMs;
        bool wasNight = s.band.hasSky && s.band.sky.night != s.skyNow.night;
        if (wasNight && s.band.hasW) {
            s.bandLeaving = s.band;
            s.leavingAlpha = 1;
        }
        s.band.SetSky(s.skyNow, s.data.place);
    }
    if (fresh && s.data.valid) {
        s.capsule.SetWeather(s.data.sky);
        SkyScene before = s.band;
        if (s.band.SetWeather(s.data.sky) && before.hasW) {
            s.bandLeaving = before;
            s.leavingAlpha = 1;
        }
        s.tempText.Set(FmtTemp(s.data.cur.temp), now / 1000.0, s.tempText.cur.empty() ? NAN : 0, NAN);
        s.descText.Set(WmoText(s.data.cur.code, false), now / 1000.0);
    }
    if (fresh) FitCapsuleWidth();
}

// --- When not to draw ----------------------------------------------------------

// Screen off: from a power notification (arrives on a system thread).
static std::atomic<bool> g_displayOff{false};
static HPOWERNOTIFY g_displayNotify = nullptr;
// GUID_CONSOLE_DISPLAY_STATE (missing from the MinGW libraries).
static const GUID kDisplayState = {0x6fe69556, 0x704a, 0x47a0, {0x8f, 0x24, 0xc2, 0x8d, 0x93, 0x6f, 0xda, 0x47}};

static ULONG CALLBACK OnDisplayState(PVOID, ULONG type, PVOID setting) {
    auto* ps = (POWERBROADCAST_SETTING*)setting;
    if (type == PBT_POWERSETTINGCHANGE && ps && ps->PowerSetting == kDisplayState && ps->DataLength >= sizeof(DWORD))
        g_displayOff = *(DWORD*)ps->Data == 0;
    return 0;
}

static void WatchDisplayState(bool on) {
    // DEVICE_NOTIFY_SUBSCRIBE_PARAMETERS and DEVICE_NOTIFY_CALLBACK (2) are missing from the MinGW headers.
    struct { ULONG(CALLBACK* cb)(PVOID, ULONG, PVOID); PVOID ctx; } static params{OnDisplayState, nullptr};
    if (on && !g_displayNotify)
        PowerSettingRegisterNotification(&kDisplayState, 2, (HANDLE)&params, &g_displayNotify);
    if (!on && g_displayNotify) {
        PowerSettingUnregisterNotification(g_displayNotify);
        g_displayNotify = nullptr;
        g_displayOff = false;
    }
}

// Taskbar covered by a fullscreen window (game, video, presentation, F11)
// on its monitor. A maximized window doesn't count: with auto-hide it is also
// full-screen, and the taskbar slides out over it.
static bool TaskbarCovered(HWND taskbar) {
    HWND fg = GetForegroundWindow();
    if (!fg || fg == taskbar || IsZoomed(fg) || !IsWindowVisible(fg)) return false;
    wchar_t cls[64]{};
    GetClassNameW(fg, cls, 64);
    if (!wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW")) return false;  // desktop
    HMONITOR mon = MonitorFromWindow(taskbar, MONITOR_DEFAULTTOPRIMARY);
    if (MonitorFromWindow(fg, MONITOR_DEFAULTTONULL) != mon) return false;
    MONITORINFO mi{sizeof(mi)};
    RECT r{};
    if (!GetMonitorInfoW(mon, &mi) || !GetWindowRect(fg, &r)) return false;
    return r.left <= mi.rcMonitor.left && r.top <= mi.rcMonitor.top && r.right >= mi.rcMonitor.right && r.bottom >= mi.rcMonitor.bottom;
}

// Auto-hide: the taskbar has slid off the screen edge, leaving a strip of a couple of pixels.
static bool TaskbarSlidAway(HWND taskbar) {
    RECT r{};
    MONITORINFO mi{sizeof(mi)};
    if (!GetWindowRect(taskbar, &r) || !GetMonitorInfoW(MonitorFromWindow(taskbar, MONITOR_DEFAULTTOPRIMARY), &mi)) return false;
    RECT vis{};
    if (!IntersectRect(&vis, &r, &mi.rcMonitor)) return true;
    return vis.bottom - vis.top < 6;
}

// Timer rate comes from settings; "auto" = 60 fps on AC power, 30 on battery.
// Windows energy saver: the sky behind the icons stands still (it stays as the
// backing of the text on the taskbar), only the capsule animates. Taskbar not visible (screen off or covered by a fullscreen window):
// no drawing, two checks per second.
static void SyncTimer() {
    auto& s = g_tb;
    SYSTEM_POWER_STATUS ps{};
    bool havePower = GetSystemPowerStatus(&ps) != 0;
    bool battery = DevFlag(L"battery") || (havePower && ps.ACLineStatus == 0);
    int fps = CurrentSettings().frameRate;
    if (fps == 0) fps = battery ? 30 : 60;
    bool saver = DevFlag(L"saver") || (havePower && (ps.SystemStatusFlag & 1));
    if (saver != s.saver) {
        s.saver = saver;
        s.lastSaverSky = 0;
        LOG(L"energy saver %s", saver ? L"on: sky behind icons still, redrawn every 2 s" : L"off");
    }
    // Another mod's theme hid the taskbar background (Taskbar Styler, docks): our
    // sky layer is attached to it and invisible along with it, so don't draw it for nothing,
    // and pick the capsule text color from the actual background.
    bool bgHidden = false;
    if (s.sky.anchor)
        Guard(L"bg check", [&] {
            bgHidden = s.sky.anchor.Visibility() != Visibility::Visible || s.sky.anchor.Opacity() < 0.05 || s.sky.anchor.ActualWidth() < 1;
        });
    if (bgHidden != s.bgHidden) {
        s.bgHidden = bgHidden;
        LOG(L"taskbar background %s", bgHidden ? L"hidden by another mod: sky off" : L"visible");
    }
    bool skyOff = bgHidden;
    if (skyOff != s.skyOff) {
        s.skyOff = skyOff;
        s.lastSample = 0;
        if (s.sky.visual) s.sky.visual.IsVisible(!skyOff);
    }
    bool paused = g_displayOff || TaskbarCovered(s.taskbar) || TaskbarSlidAway(s.taskbar);
    if (paused != s.paused) {
        s.paused = paused;
        wchar_t cls[64]{};
        if (paused && !g_displayOff) GetClassNameW(GetForegroundWindow(), cls, 64);
        LOG(L"taskbar %s %s", paused ? L"hidden, animation paused:" : L"visible, animation resumed", paused ? (g_displayOff ? L"display off" : cls) : L"");
    }
    if (paused) fps = 2;
    if (s.timer && s.timerFps != fps) {
        if (!paused) LOG(L"taskbar animation %d fps (%s)", fps, battery ? L"battery" : L"power");
        s.timerFps = fps;
        // The Windows timer fires in 15.6 ms steps and rounds the interval up:
        // 16 ms becomes 31 (32 fps), 33 ms becomes 47 (21 fps). So we tick
        // twice as often as needed and draw only once 0.6 of the period has passed (OnRendering).
        s.timer.Interval(std::chrono::milliseconds(std::max(1, 500 / fps)));
    }
}

static RECT CapsuleScreenRect();
static void ApplyCapsuleOffset();

// Average brightness (0..1) of a screen rectangle, from a sample of a few pixels.
static double ScreenLuma(int x, int y, int w, int h) {
    if (w < 1 || h < 1) return -1;
    HDC scr = GetDC(nullptr);
    HDC mem = CreateCompatibleDC(scr);
    BITMAPINFO bi{};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB};
    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(mem, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    double luma = -1;
    if (bmp) {
        HGDIOBJ old = SelectObject(mem, bmp);
        if (BitBlt(mem, 0, 0, w, h, scr, x, y, SRCCOPY)) {
            double sum = 0;
            auto* px = (const uint8_t*)bits;
            for (int i = 0; i < w * h; i++) sum += 0.2126 * px[i * 4 + 2] + 0.7152 * px[i * 4 + 1] + 0.0722 * px[i * 4];
            luma = sum / (w * h) / 255;
        }
        SelectObject(mem, old);
        DeleteObject(bmp);
    }
    DeleteDC(mem);
    ReleaseDC(nullptr, scr);
    return luma;
}

// Capsule text color. With the sky behind the icons: from the Windows theme (the sky
// is drawn to match it). Without the sky the taskbar background can be anything (stylers, accent
// color, acrylic over the wallpaper), so we look at actual pixels: a strip above the capsule
// where we draw nothing, every 2 seconds, with hysteresis so the color doesn't flicker.
static void UpdateTextColor(double now) {
    auto& s = g_tb;
    bool skyShown = s.sky.anchor && !s.skyOff;
    if (skyShown) {
        s.lightText = s.darkTaskbar;
        return;
    }
    if (now - s.lastSample < 2000 || s.hover > 0.01) return;
    s.lastSample = now;
    RECT r = CapsuleScreenRect();
    int pad = (r.right - r.left) / 10;
    double l = ScreenLuma(r.left + pad, r.top + 1, r.right - r.left - 2 * pad, 2);
    if (l < 0) return;
    if (s.lightText && l > 0.58) s.lightText = false;
    else if (!s.lightText && l < 0.48) s.lightText = true;
    if (g_perfLog) LOG(L"taskbar luma %.2f -> %s text", l, s.lightText ? L"white" : L"dark");
}

static int g_frameCount = 0;

static void OnRendering() {
    auto& s = g_tb;
    if (!s.injected || g_unloading) return;
    double now = MonoMs();
    if (now - s.lastVisCheck > 500) {
        s.lastVisCheck = now;
        ApplyCapsuleOffset();  // both the frame rate and the capsule position (icons and tray change)
    }
    if (s.paused) return;
    if (g_frameCount < 3)
        LOG(L"frame %d: cap %.0fx%.0f@%.2f sky %.0fx%.0f data %d", g_frameCount, s.cap.w, s.cap.h, s.cap.scale, s.sky.w, s.sky.h, (int)s.data.valid);
    g_frameCount++;
    // Scheduled frames: the next one comes exactly one period after the scheduled time,
    // not the actual one, so the average rate is accurate at any timer granularity.
    double period = 1000.0 / std::max(1, s.timerFps);
    if (now + 2 < s.nextFrame) return;
    s.nextFrame = now - s.nextFrame > period ? now + period : s.nextFrame + period;
    double dt = std::min(0.05, (now - s.lastFrame) / 1000.0);
    if (s.lastFrame == 0) dt = 1 / 30.0;
    s.lastFrame = now;
    static double perfMs = 0;
    static int perfFrames = 0, perfGrad = 0;
    LARGE_INTEGER q0, q1, qf;
    QueryPerformanceCounter(&q0);
    int gr0 = g_gradientCount.load();
    struct PerfLog {
        LARGE_INTEGER& q0;
        int gr0;
        ~PerfLog() {
            LARGE_INTEGER q1, qf;
            QueryPerformanceCounter(&q1);
            QueryPerformanceFrequency(&qf);
            perfMs += (q1.QuadPart - q0.QuadPart) * 1000.0 / qf.QuadPart;
            perfGrad += g_gradientCount.load() - gr0;
            if (++perfFrames == 300) {
                if (g_perfLog) LOG(L"taskbar perf: %.2f ms, gradients %.1f per frame", perfMs / 300, perfGrad / 300.0);
                perfMs = 0;
                perfFrames = perfGrad = 0;
            }
        }
    } perfLog{q0, gr0};
    (void)q1; (void)qf;

    Guard(L"frame", [&] {
        if (now - s.lastThemeCheck > 2000) {
            s.lastThemeCheck = now;
            bool dark = SystemUsesDarkTheme(false);
            if (dark != s.darkTaskbar) {
                s.darkTaskbar = dark;
                s.band.dark = dark;
                if (s.band.hasW) s.band.Build();
            }
        }
        UpdateData(now);
        UpdateTextColor(now);
        SizeHost(s.cap);
        if (s.sky.anchor) SizeHost(s.sky);

        // Light on the band comes from the capsule; precipitation under the capsule is paler.
        if (s.sky.anchor && s.cap.grid && now - s.lastLightCalc > 1500) {
            s.lastLightCalc = now;
            Guard(L"light", [&] {
                auto tr = s.cap.grid.TransformToVisual(s.sky.anchor);
                auto p = tr.TransformPoint({0, 0});
                s.band.lightAt = D2D1::Point2F((float)p.X + 6 + 33, (float)p.Y + s.cap.h / 2);
                s.band.rects = {D2D1::RectF((float)p.X, (float)p.Y, (float)p.X + s.cap.w, (float)p.Y + s.cap.h)};
            });
        }

        double secs = now / 1000.0;
        static double capMs = 0, skyMs = 0;
        static int partFrames = 0;
        auto qms = [] { LARGE_INTEGER c, f; QueryPerformanceCounter(&c); QueryPerformanceFrequency(&f); return c.QuadPart * 1000.0 / f.QuadPart; };
        double c0 = qms();
        if (s.capShown) DrawOn(s.cap, [&](ID2D1DeviceContext* dc) { DrawCapsuleFrame(dc, dt, secs); });  // don't draw it while hidden
        double c1 = qms();
        capMs += c1 - c0;
        struct SkyTime { double& acc; double t0; decltype(qms)& q; int& n; double& cap;
            ~SkyTime() { acc += q() - t0; if (++n == 300) { if (g_perfLog) LOG(L"taskbar parts: capsule %.2f ms, sky %.2f ms", cap / 300, acc / 300); acc = cap = 0; n = 0; } } };
        SkyTime skyTime{skyMs, qms(), qms, partFrames, capMs};
        bool skyDue = !s.saver || now - s.lastSaverSky >= 2000;
        if (s.sky.anchor && !s.skyOff && skyDue) {
            // In the energy saver this runs every 2 s, so the crossfade is timed by the clock, not by frames.
            double fadeDt = s.saver && s.lastSaverSky > 0 ? std::min((now - s.lastSaverSky) / 1000, 2.5) : dt;
            s.lastSaverSky = now;
            s.band.Resize(s.sky.w, s.sky.h, s.sky.scale);
            DrawOn(s.sky, [&](ID2D1DeviceContext* dc) {
                s.band.Draw(dc, s.gfx, s.brushes, s.sprites, dt);
                if (s.leavingAlpha > 0) {
                    s.leavingAlpha = std::max(0.0, s.leavingAlpha - fadeDt / 2);
                    D2D1_LAYER_PARAMETERS1 lp = D2D1::LayerParameters1(D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                                       D2D1::IdentityMatrix(), (float)Smooth(s.leavingAlpha), nullptr);
                    dc->PushLayer(&lp, nullptr);
                    s.bandLeaving.Draw(dc, s.gfx, s.brushes, s.sprites, dt);
                    dc->PopLayer();
                }
            });
        }
    });
}

static void ShowContextMenu(Controls::Grid const& anchor, wf::Point pos) {
    Controls::MenuFlyout menu;
    auto data = Snapshot();
    if (data.place.valid()) {
        Controls::MenuFlyoutItem place;
        std::wstring name = data.place.name.empty() ? std::wstring(T(S_HERE)) : data.place.name;
        place.Text(L"\U0001F4CD " + name);
        place.IsEnabled(false);
        menu.Items().Append(place);
        menu.Items().Append(Controls::MenuFlyoutSeparator());
    }
    Controls::MenuFlyoutItem refresh;
    refresh.Text(T(S_REFRESH));
    refresh.Click([](auto&&, auto&&) { RequestRefresh(true); });
    menu.Items().Append(refresh);

    Controls::Primitives::FlyoutShowOptions opt;
    opt.Position(pos);
    opt.Placement(Controls::Primitives::FlyoutPlacementMode::TopEdgeAlignedLeft);
    menu.ShowAt(anchor, opt);
}

static RECT CapsuleScreenRect() {
    RECT r{};
    Guard(L"capsuleRect", [&] {
        auto& c = g_tb.cap;
        auto tr = c.grid.TransformToVisual(nullptr);
        auto p = tr.TransformPoint({0, 0});
        // XAML island coordinates → screen: relative to the taskbar window.
        RECT wr{};
        GetWindowRect(g_tb.taskbar, &wr);
        float s = c.scale;
        r.left = wr.left + (LONG)(p.X * s);
        r.top = wr.top + (LONG)(p.Y * s);
        r.right = r.left + (LONG)(c.w * s);
        r.bottom = r.top + (LONG)(c.h * s);
    });
    return r;
}

// Same XAML object? Different interfaces of one object have different
// pointers, so compare as IInspectable.
static bool SameObj(wf::IInspectable const& a, wf::IInspectable const& b) {
    return a && b && winrt::get_abi(a.as<wf::IInspectable>()) == winrt::get_abi(b.as<wf::IInspectable>());
}

// Where to place the capsule (DIPs from the taskbar's left edge). At the left edge with the
// margin from settings, if that spot is free. Otherwise (icons on the left, widgets button,
// other mods) on the right, just before the notification area and whatever
// adjoins it: that's where Windows puts widgets when icons are left-aligned. No room anywhere
// (taskbar packed with icons): NAN, and the capsule is hidden so it doesn't cover icons.
static double FindCapsuleX() {
    auto& s = g_tb;
    auto root = s.rootGrid;
    double W = root.ActualWidth();
    std::vector<std::pair<double, double>> busy;
    auto add = [&](FrameworkElement const& e) {
        if (!e || e.Visibility() != Visibility::Visible || e.ActualWidth() < 1 || e.Opacity() < 0.01) return;
        auto p = e.TransformToVisual(root).TransformPoint({0, 0});
        if (p.X < -1000 || p.X > W) return;  // recycled list items are parked off-screen
        busy.push_back({p.X, p.X + e.ActualWidth()});
    };
    auto kids = root.Children();
    for (uint32_t i = 0; i < kids.Size(); i++) {
        auto e = kids.GetAt(i).try_as<FrameworkElement>();
        if (!e || SameObj(e, s.cap.grid)) continue;
        auto name = e.Name();
        if (name == L"BackgroundControl" || name == L"GripperControl" || name == L"ScreenEdgeStroke") continue;
        if (name == L"TaskbarFrameRepeater") {  // icons: Start, Search, Widgets, apps
            int n = Media::VisualTreeHelper::GetChildrenCount(e);
            for (int j = 0; j < n; j++) add(Media::VisualTreeHelper::GetChild(e, j).try_as<FrameworkElement>());
            continue;
        }
        add(e);  // other mods' elements
    }
    // The notification area is a separate window on top of the taskbar.
    double scale = root.XamlRoot() ? root.XamlRoot().RasterizationScale() : 1;
    RECT tr{}, wr{};
    GetWindowRect(s.taskbar, &wr);
    HWND tray = FindWindowExW(s.taskbar, nullptr, L"TrayNotifyWnd", nullptr);
    if (tray && IsWindowVisible(tray) && GetWindowRect(tray, &tr) && tr.right > tr.left)
        busy.push_back({(tr.left - wr.left) / scale, W + 1});
    // Other mods' windows on top of the taskbar (e.g. Taskbar Weather) are child
    // windows of Shell_TrayWnd that aren't in the XAML. System ones are skipped.
    static const wchar_t* sys[] = {L"Windows.UI.Composition.DesktopWindowContentBridge", L"Windows.UI.Core.CoreWindow", L"Start",
                                   L"TrayDummySearchControl", L"TrayNotifyWnd", L"ReBarWindow32"};
    for (HWND c = nullptr; (c = FindWindowExW(s.taskbar, c, nullptr, nullptr)) != nullptr;) {
        wchar_t cls[96]{};
        GetClassNameW(c, cls, 96);
        if (!IsWindowVisible(c) || std::any_of(std::begin(sys), std::end(sys), [&](const wchar_t* n) { return !wcscmp(cls, n); })) continue;
        RECT cr{};
        if (GetWindowRect(c, &cr) && cr.right - cr.left > 2 && cr.bottom > wr.top && cr.top < wr.bottom)
            busy.push_back({(cr.left - wr.left) / scale, (cr.right - wr.left) / scale});
    }

    const double gap = 6;
    auto hit = [&](double x) -> const std::pair<double, double>* {
        for (auto& b : busy)
            if (x < b.second + gap && x + s.capW > b.first - gap) return &b;
        return nullptr;
    };
    double left = CurrentSettings().capsuleOffset;
    if (left + s.capW <= W && !hit(left)) return left;
    double x = W - s.capW;
    for (int i = 0; i < 64 && x >= 0; i++) {
        auto b = hit(x);
        if (!b) return x;
        x = b->first - gap - s.capW;
    }
    return NAN;
}

static void ApplyCapsuleOffset() {
    auto& s = g_tb;
    SyncTimer();
    if (!s.cap.grid || !s.rootGrid) return;
    double x = NAN;
    Guard(L"place", [&] { x = FindCapsuleX(); });
    bool show = !std::isnan(x);
    if (show != (s.cap.grid.Visibility() == Visibility::Visible)) {
        s.cap.grid.Visibility(show ? Visibility::Visible : Visibility::Collapsed);
        s.capShown = show;
        s.hoverT = s.pressT = 0;  // hidden under the cursor: PointerExited won't arrive
        LOG(L"capsule %s", show ? L"shown" : L"hidden: no free space on the taskbar");
    }
    if (show && std::abs(x - s.appliedOffset) > 0.5) {
        s.appliedOffset = x;
        s.cap.grid.Margin(ThicknessHelper::FromLengths(x, 0, 0, 0));
        s.lastLightCalc = 0;
        s.hoverT = s.pressT = 0;  // moved out from under the cursor: PointerExited won't arrive
        LOG(L"capsule at x=%.0f", x);
    }
}

static void RemoveInjected() {
    auto& s = g_tb;
    if (s.rendering) {
        Media::CompositionTarget::Rendering(s.renderingToken);
        s.rendering = false;
    }
    if (s.timer) {
        s.timer.Stop();
        s.timer = nullptr;
    }
    // Re-injection creates a new graphics device: drop the old handler (also on unload).
    if (s.graphics && s.deviceReplacedToken) s.graphics.RenderingDeviceReplaced(s.deviceReplacedToken);
    s.deviceReplacedToken = {};
    for (auto* h : {&s.cap, &s.sky}) {
        Guard(L"remove", [&] {
            if (h->grid) {
                if (auto parent = Media::VisualTreeHelper::GetParent(h->grid).try_as<Controls::Panel>()) {
                    uint32_t idx = 0;
                    if (parent.Children().IndexOf(h->grid, idx)) parent.Children().RemoveAt(idx);
                }
            }
            // Only clear the child visual if it is still ours: an element has one
            // child visual, and another mod may have set its own since.
            if (h->anchor && h->visual && SameObj(Hosting::ElementCompositionPreview::GetElementChildVisual(h->anchor), h->visual))
                Hosting::ElementCompositionPreview::SetElementChildVisual(h->anchor, nullptr);
        });
        *h = SurfaceHost{};
    }

    s.injected = false;
    s.rootGrid = nullptr;
}

static bool CreateHost(SurfaceHost& h, const wchar_t* name) {
    h.grid = Controls::Grid();
    h.grid.Name(name);
    h.anchor = h.grid;
    h.visual = g_tb.compositor.CreateSpriteVisual();
    Hosting::ElementCompositionPreview::SetElementChildVisual(h.grid, h.visual);
    h.grid.SizeChanged([](auto&&, auto&&) { g_tb.lastLightCalc = 0; });
    return true;
}

// Insert the capsule and sky (or make sure they are already inserted). Taskbar thread.
static void EnsureInjected() {
    auto& s = g_tb;
    if (g_unloading) return;
    HWND taskbar = FindTaskbarWindow();
    if (!taskbar) return;
    // Vertical taskbar (the Vertical Taskbar mod rotates its content):
    // the capsule would lie on its side, so we stay out.
    RECT tr{};
    static bool loggedVertical = false;
    if (GetWindowRect(taskbar, &tr) && tr.bottom - tr.top > tr.right - tr.left) {
        if (!loggedVertical) LOG(L"vertical taskbar: not supported, staying off");
        loggedVertical = true;
        if (s.injected) RemoveInjected();
        return;
    }
    loggedVertical = false;
    auto xamlRoot = GetTaskbarXamlRoot(taskbar);
    if (!xamlRoot) return;
    auto content = xamlRoot.Content().try_as<FrameworkElement>();
    if (!content) { Stage(L"XamlRoot has no content"); return; }
    // On newer builds the frame is the XAML content itself, on others one of its descendants.
    auto isFrame = [](FrameworkElement const& e) { return winrt::get_class_name(e) == L"Taskbar.TaskbarFrame"; };
    FrameworkElement frame = isFrame(content) ? content : FindChild(content, isFrame);
    if (!frame) { Stage(L"Taskbar.TaskbarFrame not found (content is %s)", winrt::get_class_name(content).c_str()); return; }
    auto root = FindDirect(frame, L"RootGrid").try_as<Controls::Grid>();
    if (!root) { Stage(L"RootGrid not found"); return; }
    if (DevFlag(L"dumptree")) {
        DeleteFileW((g_storageDir + L"\\dev-dumptree.flag").c_str());
        LOG(L"--- taskbar tree");
        DumpTree(frame, root, 0);
        LOG(L"--- end of tree");
    }

    auto st = CurrentSettings();
    // Compare as the same object (IInspectable): different interfaces of one object
    // have different pointers, and == for Grid and DependencyObject is always false.
    auto same = [](wf::IInspectable const& a, wf::IInspectable const& b) {
        return a && b && winrt::get_abi(a.as<wf::IInspectable>()) == winrt::get_abi(b.as<wf::IInspectable>());
    };
    bool capOk = s.cap.grid && same(Media::VisualTreeHelper::GetParent(s.cap.grid), root);
    bool skyWanted = st.skyBehindIcons && !DevFlag(L"nosky");
    auto findBackground = [&] {
        FrameworkElement bg{nullptr};
        auto kids = root.Children();
        for (uint32_t i = 0; i < kids.Size() && !bg; i++)
            if (winrt::get_class_name(kids.GetAt(i)) == L"Taskbar.TaskbarBackground") bg = kids.GetAt(i).try_as<FrameworkElement>();
        return bg;
    };
    // No background: don't rebuild everything every 3 seconds until it appears.
    bool skyOk = !skyWanted ? !s.sky.anchor
                 : s.sky.anchor ? Media::VisualTreeHelper::GetParent(s.sky.anchor) != nullptr
                                : s.skyMissing && !findBackground();
    if (s.injected && capOk && skyOk && same(s.rootGrid, root)) {
        ApplyCapsuleOffset();
        return;
    }
    if (s.injected) {
        LOG(L"reinject: cap %d sky %d root %d", (int)capOk, (int)skyOk, (int)same(s.rootGrid, root));
        RemoveInjected();
    }

    s.taskbar = taskbar;
    s.rootGrid = root;
    s.compositor = Hosting::ElementCompositionPreview::GetElementVisual(root).Compositor();
    s.graphics = nullptr;
    if (!EnsureGraphics()) { Stage(L"graphics device not created"); return; }
    s.darkTaskbar = SystemUsesDarkTheme(false);
    s.band.dark = s.darkTaskbar;
    s.band.mode = SkyScene::Band;
    s.band.cloudAlpha = 0.32;
    s.band.floor = false;

    // The sky is a visual layer above the taskbar background fill (TaskbarBackground),
    // under the icons. We don't add elements to the taskbar tree: any extra
    // stretched element in RootGrid or in the background template crashes Explorer's XAML.
    s.skyMissing = false;
    if (skyWanted) {
        FrameworkElement bg = findBackground();
        if (bg) {
            s.sky.anchor = bg;
            s.sky.visual = s.compositor.CreateSpriteVisual();
            s.sky.visual.IsVisible(!s.skyOff);
            Hosting::ElementCompositionPreview::SetElementChildVisual(bg, s.sky.visual);
        } else {
            s.skyMissing = true;
            LOG(L"TaskbarBackground not found");
        }
    }
    // The capsule goes on the left in RootGrid, on top.
    CreateHost(s.cap, L"SkyglassCapsule");
    s.cap.grid.Width(s.capW);
    s.cap.grid.HorizontalAlignment(HorizontalAlignment::Left);
    s.cap.grid.VerticalAlignment(VerticalAlignment::Stretch);
    s.capShown = true;
    s.appliedOffset = -1;
    ApplyCapsuleOffset();
    Media::SolidColorBrush transparent;
    transparent.Color(winrt::Windows::UI::ColorHelper::FromArgb(0, 0, 0, 0));
    s.cap.grid.Background(transparent);
    int cols = root.ColumnDefinitions().Size(), rows = root.RowDefinitions().Size();
    if (cols > 1) Controls::Grid::SetColumnSpan(s.cap.grid, cols);
    if (rows > 1) Controls::Grid::SetRowSpan(s.cap.grid, rows);
    s.cap.grid.PointerEntered([](auto&&, auto&&) { g_tb.hoverT = 1; });
    s.cap.grid.PointerExited([](auto&&, auto&&) { g_tb.hoverT = 0; g_tb.pressT = 0; });
    s.cap.grid.PointerPressed([](auto&&, auto&&) { g_tb.pressT = 1; });
    s.cap.grid.PointerReleased([](auto&&, auto&&) { g_tb.pressT = 0; });
    s.cap.grid.PointerCanceled([](auto&&, auto&&) { g_tb.pressT = 0; });
    s.cap.grid.Tapped([](auto&&, Input::TappedRoutedEventArgs const& e) {
        e.Handled(true);
        PanelToggle(CapsuleScreenRect());
    });
    s.cap.grid.RightTapped([](auto&& sender, Input::RightTappedRoutedEventArgs const& e) {
        e.Handled(true);
        Guard(L"menu", [&] { ShowContextMenu(g_tb.cap.grid, e.GetPosition(g_tb.cap.grid)); });
    });
    if (!DevFlag(L"nocap")) root.Children().Append(s.cap.grid);

    s.seenVersion = ~0u;
    s.lastSkyCalc = 0;
    s.lastLightCalc = 0;
    // Frames come from a dispatcher timer at the rate from settings. Not CompositionTarget::Rendering:
    // subscribing to it makes the taskbar XAML run at the display refresh rate
    // (up to 240 Hz), while we draw via Composition and don't need XAML frames.
    if (!s.timer) {
        s.timer = DispatcherTimer();
        s.timerFps = 0;
        s.timer.Interval(std::chrono::milliseconds(33));
        // An exception from a XAML handler crashes Explorer (stowed exception).
        s.timer.Tick([](auto&&, auto&&) { Guard(L"tick", OnRendering); });
        s.timer.Start();
        SyncTimer();  // the actual rate, from settings and power source
    }
    s.injected = true;
    ClearStage();
    LOG(L"injected (sky behind icons: %d)", (int)(bool)s.sky.anchor);
}

// Watchdog: every 3 seconds checks that the capsule and sky are in place.
[[clang::no_destroy]] static std::thread g_injectorThread;
static std::atomic<bool> g_injectorStop{false};
static std::condition_variable g_injectorWake;
static std::mutex g_injectorWakeMutex;  // shared with StopInjector, so a stop signal can't be missed

static void StartPanelThread();

static void InjectorThread() {
    bool started = false;
    while (!g_injectorStop) {
        if (HWND tb = FindTaskbarWindow()) {
            // The mod loads into every explorer.exe (folder windows, "open folder"
            // calls from other programs). Weather and the forecast window are only needed
            // in the process that hosts the taskbar.
            if (!started) {
                started = true;
                StartDataThread();
                StartPanelThread();
                WatchDisplayState(true);
            }
            RunOnWindowThread(tb, [] { Guard(L"EnsureInjected", [] { EnsureInjected(); }); });
        }
        std::unique_lock lk(g_injectorWakeMutex);
        g_injectorWake.wait_for(lk, std::chrono::seconds(3), [] { return g_injectorStop.load(); });
    }
}

static void StartInjector() {
    g_injectorStop = false;
    g_injectorThread = std::thread(InjectorThread);
}

static void StopInjector() {
    {
        std::lock_guard lk(g_injectorWakeMutex);
        g_injectorStop = true;
    }
    g_injectorWake.notify_all();
    if (g_injectorThread.joinable()) g_injectorThread.join();
    if (HWND tb = FindTaskbarWindow()) {
        // Everything created on the taskbar thread is released there too: during
        // DLL unload, destructors run under the loader lock, and releasing
        // composition objects from there hangs the Windhawk engine.
        // If that didn't get through (taskbar busy), retry: a timer left
        // ticking into an unloaded DLL is guaranteed to crash Explorer.
        auto release = [] {
            Guard(L"RemoveInjected", [] { RemoveInjected(); });
            Guard(L"release", [] {
                auto& s = g_tb;
                s.gfx.Reset();
                s = TaskbarState{};  // everything else, here on the taskbar thread
                ClearTextCaches();
            });
        };
        for (int i = 0; i < 5 && !RunOnWindowThread(tb, release); i++) LOG(L"release on taskbar thread timed out, retry");
    }
}



// ============================================================================
// Forecast panel: its own window on its own thread (DirectComposition + Direct2D),
// DWM acrylic background. Port of panel.html / panel.js / ambient.js / icons.js.
// ============================================================================

// --- Paths from SVG (icons use the same paths as in SkyWidget) --------------

// Parser for a subset of SVG path: M L H V A C S Q Z (and lowercase). SVG arcs
// map one-to-one to D2D arcs.
static com_ptr<ID2D1PathGeometry> ParseSvgPath(const wchar_t* d, bool filled) {
    com_ptr<ID2D1PathGeometry> g;
    if (!EnsureFactories() || FAILED(g_d2dFactory->CreatePathGeometry(g.put()))) return nullptr;
    com_ptr<ID2D1GeometrySink> s;
    g->Open(s.put());
    s->SetFillMode(D2D1_FILL_MODE_ALTERNATE);
    const wchar_t* p = d;
    auto skip = [&] { while (*p == L' ' || *p == L',' || *p == L'\n') p++; };
    auto num = [&]() -> float {
        skip();
        wchar_t* end = nullptr;
        double v = wcstod(p, &end);
        p = end;
        return (float)v;
    };
    auto flag = [&]() -> bool {
        skip();
        bool v = *p == L'1';
        p++;
        return v;
    };
    auto hasNum = [&] {
        skip();
        return (*p >= L'0' && *p <= L'9') || *p == L'-' || *p == L'.' || *p == L'+';
    };
    float cx = 0, cy = 0, sx = 0, sy = 0, lcx = 0, lcy = 0;  // current point, figure start, last control point
    bool open = false;
    wchar_t cmd = 0, prevCmd = 0;
    auto begin = [&](float x, float y) {
        if (open) s->EndFigure(D2D1_FIGURE_END_OPEN);
        s->BeginFigure(D2D1::Point2F(x, y), filled ? D2D1_FIGURE_BEGIN_FILLED : D2D1_FIGURE_BEGIN_HOLLOW);
        open = true;
        sx = x;
        sy = y;
    };
    while (*p) {
        skip();
        if (!*p) break;
        if ((*p >= L'A' && *p <= L'Z') || (*p >= L'a' && *p <= L'z')) cmd = *p++;
        else if (cmd == L'M') cmd = L'L';
        else if (cmd == L'm') cmd = L'l';
        bool rel = cmd >= L'a';
        float ox = rel ? cx : 0, oy = rel ? cy : 0;
        switch (cmd) {
            case L'M': case L'm': {
                float x = num() + ox, y = num() + oy;
                begin(x, y);
                cx = x; cy = y;
                break;
            }
            case L'L': case L'l': {
                float x = num() + ox, y = num() + oy;
                s->AddLine(D2D1::Point2F(x, y));
                cx = x; cy = y;
                break;
            }
            case L'H': case L'h': cx = num() + ox; s->AddLine(D2D1::Point2F(cx, cy)); break;
            case L'V': case L'v': cy = num() + oy; s->AddLine(D2D1::Point2F(cx, cy)); break;
            case L'A': case L'a': {
                float rx = num(), ry = num(), rot = num();
                bool large = flag(), sweep = flag();
                float x = num() + ox, y = num() + oy;
                s->AddArc(D2D1::ArcSegment(D2D1::Point2F(x, y), D2D1::SizeF(rx, ry), rot,
                                           sweep ? D2D1_SWEEP_DIRECTION_CLOCKWISE : D2D1_SWEEP_DIRECTION_COUNTER_CLOCKWISE,
                                           large ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL));
                cx = x; cy = y;
                break;
            }
            case L'C': case L'c': {
                float x1 = num() + ox, y1 = num() + oy, x2 = num() + ox, y2 = num() + oy, x = num() + ox, y = num() + oy;
                s->AddBezier(D2D1::BezierSegment(D2D1::Point2F(x1, y1), D2D1::Point2F(x2, y2), D2D1::Point2F(x, y)));
                lcx = x2; lcy = y2; cx = x; cy = y;
                break;
            }
            case L'S': case L's': {
                bool smooth = prevCmd == L'C' || prevCmd == L'c' || prevCmd == L'S' || prevCmd == L's';
                float x1 = smooth ? 2 * cx - lcx : cx, y1 = smooth ? 2 * cy - lcy : cy;
                float x2 = num() + ox, y2 = num() + oy, x = num() + ox, y = num() + oy;
                s->AddBezier(D2D1::BezierSegment(D2D1::Point2F(x1, y1), D2D1::Point2F(x2, y2), D2D1::Point2F(x, y)));
                lcx = x2; lcy = y2; cx = x; cy = y;
                break;
            }
            case L'Q': case L'q': {
                float x1 = num() + ox, y1 = num() + oy, x = num() + ox, y = num() + oy;
                s->AddQuadraticBezier(D2D1::QuadraticBezierSegment(D2D1::Point2F(x1, y1), D2D1::Point2F(x, y)));
                cx = x; cy = y;
                break;
            }
            case L'Z': case L'z':
                if (open) s->EndFigure(D2D1_FIGURE_END_CLOSED);
                open = false;
                cx = sx; cy = sy;
                break;
            default: p++; break;
        }
        prevCmd = cmd;
        if (cmd == L'Z' || cmd == L'z') continue;
        if (!hasNum()) continue;
    }
    if (open) s->EndFigure(D2D1_FIGURE_END_OPEN);
    s->Close();
    return g;
}

// Shared D2D factory resources (paths, stroke styles), see g_d2dFactory.

static std::mutex g_geoMutex;
[[clang::no_destroy]] static std::map<std::pair<std::wstring, bool>, com_ptr<ID2D1PathGeometry>> g_svgCache;
[[clang::no_destroy]] static com_ptr<ID2D1StrokeStyle> g_strokeRound;
[[clang::no_destroy]] static com_ptr<ID2D1StrokeStyle> g_strokeDash;

static ID2D1PathGeometry* SvgPath(const wchar_t* d, bool filled) {
    auto& cache = g_svgCache;
    std::lock_guard lock(g_geoMutex);
    auto key = std::make_pair(std::wstring(d), filled);
    auto it = cache.find(key);
    if (it != cache.end()) return it->second.get();
    return (cache[key] = ParseSvgPath(d, filled)).get();
}

static ID2D1StrokeStyle* RoundStroke(bool dashed = false) {
    std::lock_guard lock(g_geoMutex);
    auto& r = dashed ? g_strokeDash : g_strokeRound;
    if (!r && EnsureFactories()) {
        float dashes[] = {2, 3};
        auto props = D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_LINE_JOIN_ROUND, 10,
                                                 dashed ? D2D1_DASH_STYLE_CUSTOM : D2D1_DASH_STYLE_SOLID, 0);
        if (dashed) props.startCap = props.endCap = props.dashCap = D2D1_CAP_STYLE_FLAT;
        g_d2dFactory->CreateStrokeStyle(props, dashed ? dashes : nullptr, dashed ? 2 : 0, r.put());
    }
    return r.get();
}

// Wh_ModUninit, after all threads are joined. The D2D factory is
// multithreaded, so its resources may be released from this thread.
static void ReleaseSharedGraphics() {
    {
        std::lock_guard lock(g_geoMutex);
        g_svgCache.clear();
        g_strokeRound = nullptr;
        g_strokeDash = nullptr;
    }
    {
        std::lock_guard lock(g_gradCache.m);
        g_gradCache.sets.clear();
        g_gradCache.keep.clear();
    }
    {
        std::lock_guard lock(g_textCacheMutex);
        g_textCaches.clear();
    }
    std::lock_guard lock(g_factoryMutex);
    g_dwFactory = nullptr;
    g_d2dFactory = nullptr;
}

// Drawing in the icon's local coordinates: (x, y) is the top-left corner, size is the side.
struct LocalXf {
    ID2D1DeviceContext* dc;
    D2D1_MATRIX_3X2_F prev;
    LocalXf(ID2D1DeviceContext* d, float x, float y, float k) : dc(d) {
        dc->GetTransform(&prev);
        dc->SetTransform(D2D1::Matrix3x2F::Scale(k, k) * D2D1::Matrix3x2F::Translation(x, y) * prev);
    }
    ~LocalXf() { dc->SetTransform(prev); }
};

// Smooth "CSS animations" for icons: sine for swaying, linear cycles for drops.
static double Cyc(double t, double period, double delay = 0) {
    double v = std::fmod(t - delay, period) / period;
    return v < 0 ? v + 1 : v;
}

// --- Animated weather icons (icons.js) ----------------------------------------

static void IconSun(ID2D1DeviceContext* dc, Brushes& b, float cx, float cy, float r, double t, bool rays = true) {
    if (rays) {
        auto br = b.Get(dc, Col(255, 201, 77));
        double rot = Cyc(t, 14) * 2 * PI;
        for (int i = 0; i < 8; i++) {
            double a = i * PI / 4 + rot;
            dc->DrawLine(D2D1::Point2F(cx + (float)(std::cos(a) * (r + 3)), cy + (float)(std::sin(a) * (r + 3))),
                         D2D1::Point2F(cx + (float)(std::cos(a) * (r + 6)), cy + (float)(std::sin(a) * (r + 6))), br, 1.8f, RoundStroke());
        }
    }
    auto g = RadialBrush(dc, D2D1::Point2F(cx - r * 0.2f, cy - r * 0.3f), r * 1.4f, r * 1.4f, {{0, Col(255, 225, 138)}, {1, Col(255, 176, 32)}});
    FillCircle(dc, g.get(), cx, cy, r);
}

static void IconCloud(ID2D1DeviceContext* dc, float dx, float dy, float s, bool darkFill, double t, bool back) {
    // The cloud sways sideways (ease-in-out); the back one slower and in the other direction.
    double ph = back ? -std::sin(Cyc(t, 5.5) * 2 * PI) : std::sin(Cyc(t, 4) * 2 * PI);
    float bob = (float)(0.75 * (1 + ph));
    D2D1_MATRIX_3X2_F prev;
    dc->GetTransform(&prev);
    dc->SetTransform(D2D1::Matrix3x2F::Scale(s, s) * D2D1::Matrix3x2F::Translation(dx + bob, dy) * prev);
    auto g = darkFill ? LinearBrush(dc, D2D1::Point2F(0, 7.5f), D2D1::Point2F(0, 24), {{0, Col(170, 180, 198)}, {1, Col(118, 129, 154)}})
                      : LinearBrush(dc, D2D1::Point2F(0, 7.5f), D2D1::Point2F(0, 24), {{0, Col(255, 255, 255)}, {1, Col(207, 216, 230)}});
    if (g) dc->FillGeometry(SvgPath(L"M9 24h15a5.5 5.5 0 0 0 .6-10.97A7.5 7.5 0 0 0 10.2 15 4.6 4.6 0 0 0 9 24z", true), g.get());
    dc->SetTransform(prev);
}

static void IconDrops(ID2D1DeviceContext* dc, Brushes& b, int n, bool heavy, double t) {
    for (int i = 0; i < n; i++) {
        double p = Cyc(t, 1.1, i * 0.23);
        float x = 11 + i * (heavy ? 3.4f : 5.f);
        float off = (float)(-3 + p * 7);
        double a = p < 0.3 ? p / 0.3 : 1 - (p - 0.3) / 0.7;
        auto br = b.Get(dc, Col(127, 178, 255, a));
        dc->DrawLine(D2D1::Point2F(x, 25 + off), D2D1::Point2F(x - 1.2f, (heavy ? 29.5f : 28.5f) + off), br, 1.6f, RoundStroke());
    }
}

static void IconFlakes(ID2D1DeviceContext* dc, Brushes& b, int n, double t) {
    for (int i = 0; i < n; i++) {
        double p = Cyc(t, 2.2, i * 0.4);
        double a = p < 0.3 ? p / 0.3 : 1 - (p - 0.3) / 0.7;
        FillCircle(dc, b.Get(dc, Col(255, 255, 255, a)), 11 + i * 4.5f + (float)p, 26.5f - 3 + (float)(p * 7), 1.3f);
    }
}

static void IconBolt(ID2D1DeviceContext* dc, Brushes& b, double t) {
    // Flash: dim, double flicker, dim again.
    double p = Cyc(t, 3);
    double a = p < 0.08 ? 0.3 : p < 0.11 ? 1 : p < 0.14 ? 0.45 : p < 0.18 ? 1 : 0.3 + 0.7 * std::max(0.0, 1 - (p - 0.18) / 0.12);
    dc->FillGeometry(SvgPath(L"M17 19l-4 6h3.5l-2 5 5.5-7h-3.5l2-4z", true), b.Get(dc, Col(255, 213, 74, a)));
}

static void DrawWxIcon(ID2D1DeviceContext* dc, Brushes& b, Icon kind, float x, float y, float size, double t, double phase) {
    LocalXf xf(dc, x, y, size / 32);
    auto moon = [&](float cx, float cy, float sz) {
        DrawMoon(dc, b, cx, cy, sz, phase < 0.03 || phase > 0.97 ? 0.82 : phase, 1, phase < 0.5 ? 0.f : (float)PI);
    };
    switch (kind) {
        case Icon::ClearDay: IconSun(dc, b, 16, 16, 6.5f, t); break;
        case Icon::ClearNight: {
            moon(16, 16, 18);
            double a1 = 0.6 + 0.4 * std::cos(Cyc(t, 2.4) * 2 * PI), a2 = 0.6 + 0.4 * std::cos(Cyc(t, 2.4, 1.1) * 2 * PI);
            FillCircle(dc, b.Get(dc, Col(255, 255, 255, a1)), 25, 8, 0.9f);
            FillCircle(dc, b.Get(dc, Col(255, 255, 255, a2)), 7, 11, 0.7f);
            break;
        }
        case Icon::PartlyDay: IconSun(dc, b, 12, 12, 5, t); IconCloud(dc, 3, 2, 0.95f, false, t, false); break;
        case Icon::PartlyNight: moon(12, 11, 14); IconCloud(dc, 3, 2, 0.95f, false, t, false); break;
        case Icon::Cloudy: IconCloud(dc, -3, -3, 0.85f, true, t, true); IconCloud(dc, 2, 1, 1, false, t, false); break;
        case Icon::Fog: {
            IconCloud(dc, 1, -4, 0.95f, false, t, false);
            float fx = (float)(std::sin(Cyc(t, 3.5) * 2 * PI) + 1);
            auto br = b.Get(dc, Col(201, 209, 222));
            dc->DrawLine(D2D1::Point2F(6 + fx, 24), D2D1::Point2F(26 + fx, 24), br, 1.8f, RoundStroke());
            dc->DrawLine(D2D1::Point2F(9 + fx, 28), D2D1::Point2F(23 + fx, 28), br, 1.8f, RoundStroke());
            break;
        }
        case Icon::Drizzle: IconCloud(dc, 1, -4, 1, false, t, false); IconDrops(dc, b, 3, false, t); break;
        case Icon::Rain: IconCloud(dc, 1, -4, 1, true, t, false); IconDrops(dc, b, 4, false, t); break;
        case Icon::HeavyRain: IconCloud(dc, 1, -4, 1, true, t, false); IconDrops(dc, b, 5, true, t); break;
        case Icon::Sleet: IconCloud(dc, 1, -4, 1, true, t, false); IconDrops(dc, b, 2, false, t); IconFlakes(dc, b, 2, t + 0.5); break;
        case Icon::Snow: IconCloud(dc, 1, -4, 1, false, t, false); IconFlakes(dc, b, 4, t); break;
        case Icon::Thunder: IconCloud(dc, 1, -4, 1, true, t, false); IconBolt(dc, b, t); break;
        case Icon::Hail: IconCloud(dc, 1, -4, 1, true, t, false); IconBolt(dc, b, t); IconFlakes(dc, b, 2, t); break;
    }
}

// Small metric icons (24×24, stroke 2).
enum class StatIcon { Wind, Drop, Gauge, Uv, Eye, Sun, Air };

static void DrawStatIcon(ID2D1DeviceContext* dc, ID2D1SolidColorBrush* br, StatIcon k, float x, float y, float size) {
    LocalXf xf(dc, x, y, size / 24);
    auto st = [&](const wchar_t* d) { dc->DrawGeometry(SvgPath(d, false), br, 2, RoundStroke()); };
    switch (k) {
        case StatIcon::Wind: st(L"M3 8h11a3 3 0 1 0-3-3M3 12h16a3 3 0 1 1-3 3M3 16h7"); break;
        case StatIcon::Drop: st(L"M12 3s6 6.5 6 11a6 6 0 0 1-12 0c0-4.5 6-11 6-11z"); break;
        case StatIcon::Gauge: st(L"M4 16a8 8 0 1 1 16 0M12 16l4-5"); break;
        case StatIcon::Uv:
            dc->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(12, 12), 4, 4), br, 2);
            st(L"M12 2v2M12 20v2M2 12h2M20 12h2M5 5l1.5 1.5M17.5 17.5 19 19M5 19l1.5-1.5M17.5 6.5 19 5");
            break;
        case StatIcon::Eye:
            st(L"M2 12s3.5-7 10-7 10 7 10 7-3.5 7-10 7S2 12 2 12z");
            FillCircle(dc, br, 12, 12, 3);
            break;
        case StatIcon::Sun: st(L"M3 17h18M7 17a5 5 0 0 1 10 0M12 6v2M5.6 9.6 7 11M18.4 9.6 17 11"); break;
        case StatIcon::Air:  // particles
            FillCircle(dc, br, 6, 8, 2.4f);
            FillCircle(dc, br, 14, 5.5f, 1.9f);
            FillCircle(dc, br, 19, 11, 2.6f);
            FillCircle(dc, br, 10, 14, 1.9f);
            FillCircle(dc, br, 16, 18, 2.2f);
            FillCircle(dc, br, 6, 19, 1.7f);
            break;
    }
}

// --- Panel-wide atmosphere (ambient.js: AmbientSky) ---------------------------

class AmbientSky {
   public:
    struct St { double x, y, r, p, sp, o; };
    struct Fg { double y, off, s, h; };
    std::vector<St> stars;
    std::vector<Fg> fog;
    float W = 0, H = 0;
    double t = 0, flash = 0;
    Sky sky;
    SkyWeather w;
    bool hasW = false, dark = true;

    void Resize(float w_, float h_) {
        if (W == w_ && H == h_) return;
        W = w_;
        H = h_;
        stars.clear();
        int n = (int)std::lround(W * H / 2600);
        for (int i = 0; i < n; i++) stars.push_back({Rnd(0, W), Rnd(0, H), Rnd(0.4, 1.1), Rnd(0, 6), Rnd(1, 3), Rnd(0.2, 0.8)});
        fog.clear();
        for (int i = 0; i < 5; i++) fog.push_back({0.25 + i * 0.17, Rnd(0, 200), Rnd(6, 14), Rnd(90, 140)});
    }

    void Step(ID2D1DeviceContext* dc, Brushes& b, double dt) {
        t += dt;
        bool night = sky.night;
        double nk = sky.stars;  // smooth "nightness": colors don't jump at sunset
        double cover = hasW ? w.cover : 0;
        RGBf c = sky.color;
        if (cover > 0.8) c = Mix(c, Mix(RGBf{150, 160, 176}, RGBf{38, 42, 54}, nk), 0.55);
        if (hasW && (w.rain > 0 || w.snow > 0 || w.thunder)) c = Mix(c, Mix(RGBf{120, 132, 150}, RGBf{30, 34, 46}, nk), 0.4);
        // Text must stay readable: in the dark theme the sky is muted toward dark, in the light theme toward light.
        RGBf base = dark ? RGBf{16, 18, 26} : RGBf{244, 246, 250};
        double k = dark ? 0.55 : 0.6;
        RGBf top = Mix(Mix(c, Mix(RGBf{40, 80, 160}, RGBf{4, 6, 18}, nk), 0.3), base, k);
        RGBf bottom = Mix(Mix(c, {255, 255, 255}, 0.1), base, k + 0.08);
        auto g = LinearBrush(dc, D2D1::Point2F(0, 0), D2D1::Point2F(0, H),
                             {{0, Col(top, 0.78)}, {0.55f, Col(Mix(top, bottom, 0.6), 0.72)}, {1, Col(bottom, 0.7)}});
        FillRectBrush(dc, g.get(), 0, 0, W, H);

        double glow = sky.glow * (1 - cover * 0.6);
        if (glow > 0.01) {
            float gx = sky.glowLeft ? 0 : W;
            auto gg = RadialBrush(dc, D2D1::Point2F(gx, H), H * 0.9f, H * 0.9f,
                                  {{0, Col(255, 120, 70, 0.42 * glow)}, {0.45f, Col(240, 140, 160, 0.18 * glow)}, {1, Col(255, 120, 70, 0)}});
            FillRectBrush(dc, gg.get(), 0, 0, W, H);
        }
        auto q = night ? sky.moon : sky.sun;
        if (q && *q > -0.05 && *q < 1.05) {
            float lx = (float)(Clamp01(*q) * W);
            auto lg = RadialBrush(dc, D2D1::Point2F(lx, -40), H * 0.75f, H * 0.75f,
                                  {{0, night ? Col(200, 210, 255, 0.12 * (1 - cover * 0.7)) : Col(255, 220, 140, 0.22 * (1 - cover * 0.7))},
                                   {1, D2D1::ColorF(0, 0, 0, 0)}});
            FillRectBrush(dc, lg.get(), 0, 0, W, H);
        }
        double starA = night ? sky.stars * (1 - cover * 0.9) * (hasW && w.fog > 0 ? 0.1 : 1) : 0;
        if (starA > 0.02 && dark) {
            auto br = b.Get(dc, D2D1::ColorF(1, 1, 1, 1));
            for (auto& s : stars) {
                br->SetOpacity((float)(starA * s.o * (0.5 + 0.5 * std::sin(t * s.sp + s.p))));
                FillCircle(dc, br, (float)s.x, (float)s.y, (float)s.r);
            }
            br->SetOpacity(1);
        }
        if (hasW && (w.fog > 0 || w.haze > 0)) {
            double a = (w.fog > 0 ? 0.16 : 0.08 * w.haze) * (night ? 0.6 : 1);
            for (auto& f : fog) {
                f.off = std::fmod(f.off + f.s * dt, W + 300);
                float y0 = (float)(f.y * H - f.h / 2 + std::sin(t * 0.2 + f.y * 9) * 10);
                auto fg = LinearBrush(dc, D2D1::Point2F(0, y0), D2D1::Point2F(0, y0 + (float)f.h),
                                      {{0, Col(220, 225, 232, 0)}, {0.5f, Col(220, 225, 232, a)}, {1, Col(220, 225, 232, 0)}});
                FillRectBrush(dc, fg.get(), (float)f.off - 300, y0, (float)f.off + W, y0 + (float)f.h);
            }
        }
        if (flash > 0) {
            flash -= dt;
            FillRectC(dc, b, 0, 0, W, H, Col(235, 240, 255, 0.35 * std::max(0.0, flash) / 0.3));
        }
    }
};

// --- Glass over the panel: drops, snow, frost, flash (GlassWeather) -----------

class GlassWeather {
   public:
    struct GDrop { double x, y, r, vy, life, a; };
    struct GTrail { double x, y, r, life; };
    struct GFlake { double x, y, v, r, p, z; };
    std::vector<GDrop> drops;
    std::vector<GTrail> trails;
    std::vector<GFlake> flakes;
    com_ptr<ID2D1Bitmap1> dropSprite, frost;
    float W = 0, H = 0, dpr = 1, frostW = 0, frostH = 0;
    double t = 0, flash = 0;
    SkyWeather w;
    bool hasW = false, night = false, cold = false;

    void Set(const SkyWeather& nw, bool isNight, double temp) {
        bool c = !std::isnan(temp) && temp < 1;
        if (hasW && nw == w && c == cold) return;
        w = nw;
        hasW = true;
        night = isNight;
        cold = c;
    }

    // Lens-like drop, made once: shadow at the bottom, highlight at the top.
    ID2D1Bitmap1* DropSprite(ID2D1DeviceContext* helper) {
        if (dropSprite) return dropSprite.get();
        dropSprite = SceneSprites::Target(helper, 64, 64);
        if (!dropSprite) return nullptr;
        com_ptr<ID2D1Image> old;
        helper->GetTarget(old.put());
        helper->SetTarget(dropSprite.get());
        helper->BeginDraw();
        helper->Clear(D2D1::ColorF(0, 0, 0, 0));
        helper->SetTransform(D2D1::IdentityMatrix());
        com_ptr<ID2D1GradientStopCollection> sc;
        D2D1_GRADIENT_STOP st[3] = {{0, Col(255, 255, 255, 0.55)}, {0.45f, Col(200, 220, 245, 0.16)}, {1, Col(20, 30, 50, 0.38)}};
        helper->CreateGradientStopCollection(st, 3, sc.put());
        com_ptr<ID2D1RadialGradientBrush> rb;
        helper->CreateRadialGradientBrush(D2D1::RadialGradientBrushProperties(D2D1::Point2F(32, 32), D2D1::Point2F(-9.6f, -11.2f), 32, 32), sc.get(), rb.put());
        if (rb) helper->FillEllipse(D2D1::Ellipse(D2D1::Point2F(32, 32), 29.4f, 32), rb.get());
        com_ptr<ID2D1SolidColorBrush> hb;
        helper->CreateSolidColorBrush(Col(255, 255, 255, 0.7), hb.put());
        helper->SetTransform(D2D1::Matrix3x2F::Rotation(-28.6f, D2D1::Point2F(21.8f, 19.8f)));
        if (hb) helper->FillEllipse(D2D1::Ellipse(D2D1::Point2F(21.8f, 19.8f), 7, 4.5f), hb.get());
        helper->SetTransform(D2D1::IdentityMatrix());
        helper->EndDraw();
        helper->SetTarget(old.get());
        return dropSprite.get();
    }

    ID2D1Bitmap1* FrostSprite(ID2D1DeviceContext* helper) {
        if (frost && frostW == W && frostH == H) return frost.get();
        frost = SceneSprites::Target(helper, (UINT)std::ceil(W * dpr), (UINT)std::ceil(H * dpr));
        if (!frost) return nullptr;
        frostW = W;
        frostH = H;
        com_ptr<ID2D1Image> old;
        helper->GetTarget(old.put());
        helper->SetTarget(frost.get());
        helper->BeginDraw();
        helper->Clear(D2D1::ColorF(0, 0, 0, 0));
        helper->SetTransform(D2D1::Matrix3x2F::Scale(dpr, dpr));
        auto edge = [&](float x0, float y0, float x1, float y1, float l, float tp, float r, float bt) {
            auto g = LinearBrush(helper, D2D1::Point2F(x0, y0), D2D1::Point2F(x1, y1), {{0, Col(235, 245, 255, 0.55)}, {1, Col(235, 245, 255, 0)}});
            FillRectBrush(helper, g.get(), l, tp, r, bt);
        };
        edge(0, 0, 0, 46, 0, 0, W, 46);
        edge(0, H, 0, H - 60, 0, H - 60, W, H);
        edge(0, 0, 38, 0, 0, 0, 38, H);
        edge(W, 0, W - 38, 0, W - 38, 0, W, H);
        com_ptr<ID2D1SolidColorBrush> br;
        helper->CreateSolidColorBrush(Col(255, 255, 255, 0.35), br.put());
        for (int i = 0; i < 140 && br; i++) {  // no brush: no frost lines, not a crash
            int side = i % 4;
            double px = side == 0 ? Rnd(0, W) : side == 1 ? Rnd(0, W) : side == 2 ? Rnd(0, 26) : Rnd(W - 26, W);
            double py = side == 0 ? Rnd(0, 26) : side == 1 ? Rnd(H - 34, H) : Rnd(0, H);
            double a = Rnd(0, 2 * PI);
            for (int s = 0; s < 5; s++) {
                a += Rnd(-0.7, 0.7);
                double nx = px + std::cos(a) * Rnd(3, 7), ny = py + std::sin(a) * Rnd(3, 7);
                helper->DrawLine(D2D1::Point2F((float)px, (float)py), D2D1::Point2F((float)nx, (float)ny), br.get(), 0.6f);
                px = nx;
                py = ny;
            }
        }
        helper->SetTransform(D2D1::IdentityMatrix());
        helper->EndDraw();
        helper->SetTarget(old.get());
        return frost.get();
    }

    void Step(ID2D1DeviceContext* dc, ID2D1DeviceContext* helper, Brushes& b, double dt) {
        if (!hasW) return;
        t += dt;
        double rain = w.rain;
        auto sprite = DropSprite(helper);
        if (rain > 0) {
            double rate = (w.drizzle ? 26 : 16) * (0.4 + rain);
            for (double i = 0; i < rate * dt || Rnd(0, 1) < rate * dt - std::floor(rate * dt); i++) {
                if (drops.size() > 260 || i >= rate * dt + 1) break;
                drops.push_back({Rnd(0, W), Rnd(0, H), w.drizzle ? Rnd(0.8, 1.8) : Rnd(1.2, 3.4), 0, Rnd(8, 20), 0});
            }
            for (auto& d : drops) {
                d.a = std::min(1.0, d.a + dt * 3);
                d.life -= dt;
                if (d.vy == 0 && d.r > 3.2 && Rnd(0, 1) < dt * 0.6) d.vy = Rnd(40, 90);
                if (d.vy > 0) {
                    d.vy = std::min(220.0, d.vy + 60 * dt);
                    d.y += d.vy * dt;
                    d.x += std::sin(d.y * 0.05 + d.r) * 0.35;
                    d.r = std::max(1.6, d.r - dt * 0.25);
                    if (Rnd(0, 1) < dt * 14) trails.push_back({d.x + Rnd(-0.6, 0.6), d.y - d.r, Rnd(0.5, 1.1), Rnd(2, 5)});
                }
            }
            // Merging: neighboring drops combine into one larger drop.
            if (drops.size() > 1 && Rnd(0, 1) < 0.5) {
                for (int i = 0; i < 18; i++) {
                    auto& a = drops[(size_t)Rnd(0, (double)drops.size() - 0.001)];
                    auto& c = drops[(size_t)Rnd(0, (double)drops.size() - 0.001)];
                    if (&a != &c && std::hypot(a.x - c.x, a.y - c.y) < a.r + c.r) {
                        a.r = std::min(6.0, std::sqrt(a.r * a.r + c.r * c.r));
                        c.life = 0;
                    }
                }
            }
        }
        std::erase_if(drops, [&](GDrop& d) { return d.life <= 0 || d.y > H + 10 || (rain <= 0 && (d.a -= dt * 0.5) <= 0); });
        std::erase_if(trails, [&](GTrail& p) { return (p.life -= dt) <= 0; });
        if (sprite) {
            for (auto& p : trails) {
                float r = (float)p.r;
                Blit(dc, sprite, (float)p.x - r * 0.92f, (float)p.y - r, (float)p.x + r * 0.92f, (float)p.y + r, (float)(std::min(1.0, p.life / 2) * 0.8));
            }
            for (auto& d : drops) {
                float r = (float)d.r;
                Blit(dc, sprite, (float)d.x - r * 0.92f, (float)d.y - r, (float)d.x + r * 0.92f, (float)d.y + r, (float)(d.a * std::min(1.0, d.life / 2)));
            }
        }
        if (rain > 0.5) {
            auto br = b.Get(dc, night ? Col(190, 210, 255, 0.12) : Col(255, 255, 255, 0.14));
            for (int i = 0; i < 26 * rain; i++) {
                double sx = std::fmod(i * 97 + t * 900, W + 60) - 30, sy = std::fmod(i * 53 + t * 1300, H + 60) - 30;
                dc->DrawLine(D2D1::Point2F((float)sx, (float)sy), D2D1::Point2F((float)sx - 3, (float)sy + 18), br, 1);
            }
        }
        if (w.snow > 0 || w.hail) {
            size_t n = (size_t)((w.hail ? 50 : 70) * std::max(0.4, w.snow > 0 ? w.snow : 0.5));
            while (flakes.size() < n) flakes.push_back({Rnd(-20, W + 20), Rnd(-H, 0), Rnd(18, 46), Rnd(0.8, 2.6), Rnd(0, 6), Rnd(0, 1)});
            double side = (w.blizzard ? 60 : 8) * (w.windFrom > 180 ? 1 : -1);
            auto br = b.Get(dc, D2D1::ColorF(1, 1, 1, 1));
            for (auto& f : flakes) {
                f.y += f.v * dt * (w.hail ? 4 : 1);
                f.p += dt * 1.4;
                f.x += (std::sin(f.p) * 10 + side * (0.5 + f.z)) * dt;
                if (f.y > H + 5) { f.y = Rnd(-30, -5); f.x = Rnd(-20, W + 20); }
                if (f.x > W + 25) f.x = -20;
                if (f.x < -25) f.x = W + 20;
                br->SetOpacity((float)(0.35 + f.z * 0.5));
                FillCircle(dc, br, (float)f.x, (float)f.y, (float)(f.r * (0.6 + f.z * 0.7)));
            }
            br->SetOpacity(1);
        } else {
            flakes.clear();
        }
        if ((w.snow > 0 || w.freezing) && cold) {
            if (auto fr = FrostSprite(helper)) Blit(dc, fr, 0, 0, W, H, 0.9f);
        }
        if (flash > 0) {
            flash -= dt;
            auto g = RadialBrush(dc, D2D1::Point2F(W * 0.6f, 0), H, H,
                                 {{0, Col(255, 255, 250, 0.3 * std::max(0.0, flash) / 0.25)}, {1, Col(255, 255, 250, 0)}});
            FillRectBrush(dc, g.get(), 0, 0, W, H);
        }
    }
};

// --- Panel --------------------------------------------------------------------

namespace {
constexpr float kPW = 420, kPad = 12, kGap = 8, kHeroH = 212, kInner = kPW - 2 * kPad;
constexpr float kStatRow1 = 69, kStatRow2 = 99, kHourCardH = 133, kDayRowH = 33, kFooterH = 14, kAirH = 78;
constexpr float kHourW = 50, kHourGap = 2;
constexpr UINT WM_PANEL_TOGGLE = WM_APP + 41;
}  // namespace

static D2D1_COLOR_F WithA(D2D1_COLOR_F c, double a) {
    c.a *= (float)a;
    return c;
}

static D2D1_COLOR_F LerpC(D2D1_COLOR_F a, D2D1_COLOR_F b, double k) {
    float f = (float)k;
    return D2D1::ColorF(a.r + (b.r - a.r) * f, a.g + (b.g - a.g) * f, a.b + (b.b - a.b) * f, a.a + (b.a - a.a) * f);
}

// Temperature color: from blue (frost) through green to red (heat).
static D2D1_COLOR_F TempColor(double t) {
    struct S { double t; RGBf c; };
    static const S stops[] = {{-20, {120, 140, 255}}, {0, {110, 200, 255}}, {12, {110, 220, 150}}, {22, {245, 215, 80}}, {30, {250, 150, 60}}, {38, {240, 80, 70}}};
    if (t <= stops[0].t) return Col(stops[0].c);
    for (int i = 1; i < 6; i++)
        if (t <= stops[i].t) return Col(Mix(stops[i - 1].c, stops[i].c, (t - stops[i - 1].t) / (stops[i].t - stops[i - 1].t)));
    return Col(stops[5].c);
}

// Smoothly easing value (week bars, scrolling).
struct Tween {
    double from = 0, to = 0, t0 = -1e9, dur = 0.8;
    bool init = false;
    void Set(double v, double now, double d = 0.8) {
        if (!init) { from = to = v; init = true; return; }
        if (std::abs(v - to) < 1e-9) return;
        from = Get(now);
        to = v;
        t0 = now;
        dur = d;
    }
    double Get(double now) const {
        double p = Clamp01((now - t0) / dur);
        double e = 1 - std::pow(1 - p, 3);
        return from + (to - from) * e;
    }
};

// No destructor at process exit; the panel thread releases its objects on unload.
[[clang::no_destroy]] static struct PanelState {
    std::thread thread;
    DWORD tid = 0;
    HWND hwnd = nullptr;
    std::atomic<bool> stop{false};
    // Graphics
    Gfx gfx;
    com_ptr<ID2D1DeviceContext> dc;
    Brushes b;
    SceneSprites sprites;
    com_ptr<IDXGISwapChain1> swap;
    com_ptr<ID2D1Bitmap1> target, heroBmp;
    com_ptr<IDCompositionDevice> dcomp;
    com_ptr<IDCompositionTarget> dtarget;
    com_ptr<IDCompositionVisual> visual;
    UINT pxW = 0, pxH = 0, heroPxW = 0, heroPxH = 0;
    float scale = 1.5f;
    int syncInterval = 1;
    // Visibility
    bool visible = false, activated = false, keepOpen = false;
    double shownAt = 0, hiddenAt = -1e9, openT = 0, lastFrame = 0;
    HWND fgAtShow = nullptr;
    // Data and scenes
    WeatherData data;
    uint32_t seen = 0;
    Sky sky;
    double lastSky = 0;
    SkyScene hero, heroLeaving;
    double leavingA = 0;
    AmbientSky amb;
    GlassWeather glass;
    bool dark = true;
    // Text
    RollingNumber bigTemp;
    WaveText desc, sub, place, badge, updated;
    RollingNumber statV[6];
    WaveText statS[6];
    RollingNumber airV;
    WaveText airS;
    std::wstring airPm;
    Tween airT;
    std::vector<RollingNumber> hourT;
    std::vector<RollingNumber> dayLo, dayHi;
    std::vector<Tween> barA, barB;
    Tween nowDot;
    double heroTone = 0, heroToneT = 0;  // 0 = light text, 1 = dark
    // Layout and input
    float contentH = 860, viewH = 860;
    double scrollY = 0, scrollYT = 0, hourScroll = 0, hourScrollT = 0;
    bool wheelSeen = false;  // Windows already scrolls this panel with wheel messages: the raw touchpad path stays off
    float mx = -1, my = -1;
    bool mouseIn = false, dragging = false;
    float dragX0 = 0;
    double dragScroll0 = 0;
    bool dragMoved = false;
    double tiltX = 0, tiltY = 0, tiltA = 0;
    double refreshT0 = -1e9;
    double statHover[6]{}, hourHover[32]{};
    // Stat cards tilt towards the mouse: while hovered each is drawn into its own image and turned in 3D.
    com_ptr<ID2D1Bitmap1> statBmp[6];
    UINT statBmpW[6]{}, statBmpH[6]{};
    double statTX[6]{}, statTY[6]{};
    // Tapped hour: the hero and the cards show the forecast for it (0 = now).
    double selHour = 0;
    bool reapply = false;  // selection changed: fill the texts in again
    int dayIdx = 0;        // which day of the week list the shown day is
    double uvShown = 0;
    D2D1_RECT_F refreshRect{}, heroRect{}, hourlyRect{}, statRects[6]{};
} g_pn;

// Where the capsule is on screen (physical pixels): the panel opens above it.
static RECT g_panelAnchor{};

static void PanelToggle(RECT anchorPx) {
    g_panelAnchor = anchorPx;
    if (g_pn.hwnd) PostMessageW(g_pn.hwnd, WM_PANEL_TOGGLE, 0, 0);
}

static void PanelReleaseGraphics() {
    auto& p = g_pn;
    p.dc = nullptr;
    p.target = nullptr;
    p.heroBmp = nullptr;
    for (auto& b : p.statBmp) b = nullptr;
    p.swap = nullptr;
    p.visual = nullptr;
    p.dtarget = nullptr;
    p.dcomp = nullptr;
    p.sprites = SceneSprites{};
    p.b = Brushes{};
    p.glass.dropSprite = nullptr;
    p.glass.frost = nullptr;
    p.gfx.Reset();
    p.pxW = p.pxH = p.heroPxW = p.heroPxH = 0;
}

static bool PanelEnsureGraphics() {
    auto& p = g_pn;
    if (p.dc && p.swap) return true;
    PanelReleaseGraphics();
    if (!p.gfx.Create()) return false;
    if (FAILED(p.gfx.d2d->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, p.dc.put()))) return false;
    auto dxgiDev = p.gfx.d3d.as<IDXGIDevice>();
    com_ptr<IDXGIAdapter> adapter;
    dxgiDev->GetAdapter(adapter.put());
    com_ptr<IDXGIFactory2> factory;
    adapter->GetParent(__uuidof(IDXGIFactory2), factory.put_void());
    DXGI_SWAP_CHAIN_DESC1 d{};
    d.Width = std::max(1u, p.pxW);
    d.Height = std::max(1u, p.pxH);
    d.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    d.SampleDesc.Count = 1;
    d.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    d.BufferCount = 2;
    d.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
    d.AlphaMode = DXGI_ALPHA_MODE_PREMULTIPLIED;
    HRESULT hr = factory->CreateSwapChainForComposition(p.gfx.d3d.get(), &d, nullptr, p.swap.put());
    if (FAILED(hr)) { LOG(L"panel: swap chain failed %08X", (unsigned)hr); return false; }
    hr = DCompositionCreateDevice(dxgiDev.get(), __uuidof(IDCompositionDevice), p.dcomp.put_void());
    if (FAILED(hr)) { LOG(L"panel: dcomp failed %08X", (unsigned)hr); return false; }
    p.dcomp->CreateTargetForHwnd(p.hwnd, TRUE, p.dtarget.put());
    p.dcomp->CreateVisual(p.visual.put());
    p.visual->SetContent(p.swap.get());
    p.dtarget->SetRoot(p.visual.get());
    p.dcomp->Commit();
    p.pxW = d.Width;
    p.pxH = d.Height;
    return true;
}

static bool PanelResizeSwap(UINT w, UINT h) {
    auto& p = g_pn;
    if (w == p.pxW && h == p.pxH && p.target) return true;
    p.dc->SetTarget(nullptr);
    p.target = nullptr;
    if (w != p.pxW || h != p.pxH) {
        HRESULT hr = p.swap->ResizeBuffers(0, w, h, DXGI_FORMAT_UNKNOWN, 0);
        if (FAILED(hr)) { LOG(L"panel: resize failed %08X", (unsigned)hr); return false; }
        p.pxW = w;
        p.pxH = h;
    }
    com_ptr<IDXGISurface> surf;
    p.swap->GetBuffer(0, __uuidof(IDXGISurface), surf.put_void());
    auto bp = D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET | D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
                                      D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
    return SUCCEEDED(p.dc->CreateBitmapFromDxgiSurface(surf.get(), &bp, p.target.put()));
}

// Panel position: above the taskbar on the left, sized to content, but no taller than the screen.
static RECT PanelPlace(float contentH) {
    auto& p = g_pn;
    HWND tb = FindTaskbarWindow();
    RECT tr{0, 0, 0, 0};
    if (tb) GetWindowRect(tb, &tr);
    HMONITOR mon = MonitorFromWindow(tb ? tb : p.hwnd, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(mon, &mi);
    UINT dpi = tb ? GetDpiForWindow(tb) : 144;
    p.scale = dpi / 96.f;
    int margin = (int)std::lround(12 * p.scale);
    int w = (int)std::lround(kPW * p.scale);
    int maxH = (mi.rcWork.bottom - mi.rcWork.top) - 2 * margin;
    int h = std::min((int)std::lround(contentH * p.scale), maxH);
    bool top = tb && tr.top <= mi.rcMonitor.top && tr.bottom < (mi.rcMonitor.bottom + mi.rcMonitor.top) / 2;
    int x = (tb ? tr.left : mi.rcWork.left) + margin;
    // Above the capsule: in the left half of the screen aligned to its left edge, in the right half to its right.
    RECT a = g_panelAnchor;
    bool anchored = a.right > a.left;
    if (anchored) x = (a.left + a.right) / 2 > (mi.rcMonitor.left + mi.rcMonitor.right) / 2 ? a.right - w : a.left;
    // Not std::clamp: on a screen narrower than the panel the bounds swap (UB).
    x = std::max((int)mi.rcWork.left + margin, std::min(x, (int)mi.rcWork.right - w - margin));
    // Auto-hide: the work area is the whole screen, but the taskbar has slid out,
    // and the forecast must not cover it.
    int bottom = anchored && !top ? std::min((int)mi.rcWork.bottom, (int)a.top) : (int)mi.rcWork.bottom;
    int topEdge = anchored && top ? std::max((int)mi.rcWork.top, (int)a.bottom) : (int)mi.rcWork.top;
    h = std::min(h, bottom - topEdge - 2 * margin);
    int y = top ? topEdge + margin : bottom - h - margin;
    return RECT{x, y, x + w, y + h};
}

static void PanelRegisterTouchpad(HWND hwnd);
static void PanelUnregisterTouchpad();

static void PanelHide(const wchar_t* why) {
    auto& p = g_pn;
    if (!p.visible) return;
    LOG(L"panel hide: %s", why);
    p.visible = false;
    PanelUnregisterTouchpad();
    p.hiddenAt = NowMs();
    ShowWindow(p.hwnd, SW_HIDE);
    p.dragging = false;
    ReleaseCapture();
    // A closed panel is released from video memory after 2 minutes.
    SetTimer(p.hwnd, 1, 120000, nullptr);
}

static void PanelApplyData(double now, bool initial);

static void PanelShow() {
    auto& p = g_pn;
    KillTimer(p.hwnd, 1);
    if (!PanelEnsureGraphics()) return;
    p.dark = SystemUsesDarkTheme(true);
    BOOL darkMode = p.dark;
    DwmSetWindowAttribute(p.hwnd, 20 /*DWMWA_USE_IMMERSIVE_DARK_MODE*/, &darkMode, sizeof(darkMode));
    p.amb.dark = p.dark;
    p.seen = 0;
    p.selHour = 0;
    PanelApplyData(NowMs() / 1000.0, true);
    RECT r = PanelPlace(p.contentH);
    p.viewH = (r.bottom - r.top) / p.scale;
    p.scrollY = p.scrollYT = 0;
    p.hourScroll = p.hourScrollT = 0;
    SetWindowPos(p.hwnd, HWND_TOPMOST, r.left, r.top, r.right - r.left, r.bottom - r.top, SWP_NOACTIVATE);
    PanelResizeSwap((UINT)(r.right - r.left), (UINT)(r.bottom - r.top));
    p.openT = NowMs() / 1000.0;
    p.lastFrame = 0;
    p.visible = true;
    p.wheelSeen = false;
    PanelRegisterTouchpad(p.hwnd);  // two-finger scrolling reads the touchpad only while the panel is open
    p.activated = false;
    p.shownAt = NowMs();
    p.fgAtShow = GetForegroundWindow();
    ShowWindow(p.hwnd, SW_SHOW);
    SetForegroundWindow(p.hwnd);
    LOG(L"panel show %ldx%ld at %ld,%ld fg=%d", r.right - r.left, r.bottom - r.top, r.left, r.top, (int)(GetForegroundWindow() == p.hwnd));
    // Fresh weather if opened after 5+ minutes.
    if (!p.data.valid || NowMs() - p.data.fetchedAt > 5 * 60000) RequestRefresh(false);
}


// ============================================================================
// Precision touchpad: two-finger scrolling from raw HID reports
// ============================================================================
// On some systems the two-finger pan never reaches the panel window as wheel messages
// (pinch does, as Ctrl+wheel). The panel registers for raw input from the touchpad
// and turns the movement of two fingers into scrolling itself.

namespace tp {

struct Finger {
    USHORT link = 0;
    LONG minX = 0, maxX = 1, minY = 0, maxY = 1;
    bool hasX = false, hasY = false;
};

struct Device {
    std::vector<BYTE> pre;
    PHIDP_PREPARSED_DATA pd = nullptr;
    std::vector<Finger> fingers;  // one link collection per finger
    USHORT countLink = 0;
    bool hasCount = false;
    bool ok = false;
    bool tracking = false;
    double lastX = 0, lastY = 0;
    ULONGLONG lastT = 0;
};

static std::map<HANDLE, Device> g_devices;
static bool g_natural = true;  // "down motion scrolls up" (the Windows default): content follows the fingers
static int g_logged = 0;

static void LoadDirection() {
    DWORD v = 0xFFFFFFFF, size = sizeof(v);
    RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\PrecisionTouchPad", L"ScrollDirection", RRF_RT_REG_DWORD, nullptr, &v, &size);
    g_natural = v != 0;
}

static Device& GetDevice(HANDLE h) {
    auto it = g_devices.find(h);
    if (it != g_devices.end()) return it->second;
    Device& d = g_devices[h];
    UINT sz = 0;
    if (GetRawInputDeviceInfoW(h, RIDI_PREPARSEDDATA, nullptr, &sz) != 0 || !sz) return d;
    d.pre.resize(sz);
    if (GetRawInputDeviceInfoW(h, RIDI_PREPARSEDDATA, d.pre.data(), &sz) == (UINT)-1) return d;
    d.pd = (PHIDP_PREPARSED_DATA)d.pre.data();
    HIDP_CAPS caps{};
    if (HidP_GetCaps(d.pd, &caps) != HIDP_STATUS_SUCCESS) return d;
    USHORT n = caps.NumberInputValueCaps;
    std::vector<HIDP_VALUE_CAPS> vc(n);
    if (!n || HidP_GetValueCaps(HidP_Input, vc.data(), &n, d.pd) != HIDP_STATUS_SUCCESS) return d;
    std::map<USHORT, Finger> byLink;
    for (USHORT i = 0; i < n; i++) {
        auto& c = vc[i];
        if (c.IsRange) continue;
        if (c.UsagePage == HID_USAGE_PAGE_GENERIC && (c.NotRange.Usage == HID_USAGE_GENERIC_X || c.NotRange.Usage == HID_USAGE_GENERIC_Y)) {
            auto& f = byLink[c.LinkCollection];
            f.link = c.LinkCollection;
            if (c.NotRange.Usage == HID_USAGE_GENERIC_X) { f.minX = c.LogicalMin; f.maxX = c.LogicalMax; f.hasX = true; }
            else { f.minY = c.LogicalMin; f.maxY = c.LogicalMax; f.hasY = true; }
        } else if (c.UsagePage == 0x0D && c.NotRange.Usage == 0x54) {  // contact count
            d.countLink = c.LinkCollection;
            d.hasCount = true;
        }
    }
    for (auto& [link, f] : byLink)
        if (f.hasX && f.hasY && f.maxX > f.minX && f.maxY > f.minY) d.fingers.push_back(f);
    d.ok = d.fingers.size() >= 2;
    LOG(L"touchpad: device %p, %d finger slots, contact count %d, X %ld..%ld, Y %ld..%ld", h, (int)d.fingers.size(), (int)d.hasCount,
        d.fingers.empty() ? 0 : d.fingers[0].minX, d.fingers.empty() ? 0 : d.fingers[0].maxX,
        d.fingers.empty() ? 0 : d.fingers[0].minY, d.fingers.empty() ? 0 : d.fingers[0].maxY);
    return d;
}

// One HID report. dx/dy are in fractions of the touchpad size (0..1); false = no two-finger movement.
static bool TwoFingerDelta(Device& d, BYTE* report, ULONG len, double* dx, double* dy) {
    ULONG expected = 0;
    if (d.hasCount) HidP_GetUsageValue(HidP_Input, 0x0D, d.countLink, 0x54, &expected, d.pd, (PCHAR)report, len);
    int valid = 0;
    double sx = 0, sy = 0;
    for (auto& f : d.fingers) {
        USAGE usages[16];
        ULONG nu = 16;
        bool tip = false;
        if (HidP_GetUsages(HidP_Input, 0x0D, f.link, usages, &nu, d.pd, (PCHAR)report, len) == HIDP_STATUS_SUCCESS)
            for (ULONG i = 0; i < nu; i++)
                if (usages[i] == 0x42) tip = true;
        if (!tip) continue;
        ULONG x = 0, y = 0;
        if (HidP_GetUsageValue(HidP_Input, HID_USAGE_PAGE_GENERIC, f.link, HID_USAGE_GENERIC_X, &x, d.pd, (PCHAR)report, len) != HIDP_STATUS_SUCCESS) continue;
        if (HidP_GetUsageValue(HidP_Input, HID_USAGE_PAGE_GENERIC, f.link, HID_USAGE_GENERIC_Y, &y, d.pd, (PCHAR)report, len) != HIDP_STATUS_SUCCESS) continue;
        sx += (double)((LONG)x - f.minX) / (f.maxX - f.minX);
        sy += (double)((LONG)y - f.minY) / (f.maxY - f.minY);
        valid++;
    }
    ULONGLONG now = GetTickCount64();
    if (g_logged < 12 && valid) {
        g_logged++;
        LOG(L"touchpad report: %d fingers, count %lu, centre %.3f %.3f", valid, expected, sx / valid, sy / valid);
    }
    // Hybrid reports: the contact count is in the first report of a frame only; with 2 contacts it's all here.
    if (valid != 2 || (d.hasCount && expected != 0 && expected != 2)) {
        if (!(valid == 0 && d.hasCount && expected == 0)) d.tracking = false;
        return false;
    }
    sx /= 2;
    sy /= 2;
    bool ok = false;
    if (d.tracking && now - d.lastT < 100) {
        *dx = sx - d.lastX;
        *dy = sy - d.lastY;
        ok = true;
    }
    d.tracking = true;
    d.lastX = sx;
    d.lastY = sy;
    d.lastT = now;
    return ok;
}

}  // namespace tp

static bool g_tpRegistered = false;

// The window this process's touchpad raw input goes to, if any (other mods in explorer.exe may read it too).
static bool TouchpadTarget(HWND* target) {
    UINT count = 0;
    GetRegisteredRawInputDevices(nullptr, &count, sizeof(RAWINPUTDEVICE));
    if (!count) return false;
    std::vector<RAWINPUTDEVICE> devs(count);
    if (GetRegisteredRawInputDevices(devs.data(), &count, sizeof(RAWINPUTDEVICE)) == (UINT)-1) return false;
    for (auto& d : devs)
        if (d.usUsagePage == 0x0D && d.usUsage == 0x05) {
            *target = d.hwndTarget;
            return true;
        }
    return false;
}

static void PanelRegisterTouchpad(HWND hwnd) {
    if (g_tpRegistered) return;
    HWND other = nullptr;
    if (TouchpadTarget(&other)) {  // already read by someone else: don't take it over (wheel scrolling still works)
        LOG(L"touchpad: already read by %p, not registering", other);
        return;
    }
    tp::LoadDirection();
    RAWINPUTDEVICE rid{0x0D, 0x05, RIDEV_INPUTSINK, hwnd};  // digitizer: touch pad
    BOOL ok = RegisterRawInputDevices(&rid, 1, sizeof(rid));
    g_tpRegistered = ok != 0;
    if (!ok) LOG(L"touchpad: raw input NOT registered (%lu)", GetLastError());
}

static void PanelUnregisterTouchpad() {
    if (!g_tpRegistered) return;
    g_tpRegistered = false;
    HWND target = nullptr;
    if (TouchpadTarget(&target) && target == g_pn.hwnd) {  // only if it is still ours
        RAWINPUTDEVICE rid{0x0D, 0x05, RIDEV_REMOVE, nullptr};
        RegisterRawInputDevices(&rid, 1, sizeof(rid));
    }
    tp::g_devices.clear();
}

// WM_INPUT: returns true if the message was a touchpad report that moved the panel.
static bool PanelTouchpadInput(LPARAM lp) {
    auto& p = g_pn;
    if (!p.visible || !p.mouseIn || p.wheelSeen) return false;  // wheel messages mean Windows already scrolls the panel
    UINT size = 0;
    if (GetRawInputData((HRAWINPUT)lp, RID_INPUT, nullptr, &size, sizeof(RAWINPUTHEADER)) != 0 || !size) return false;
    std::vector<BYTE> buf(size);
    if (GetRawInputData((HRAWINPUT)lp, RID_INPUT, buf.data(), &size, sizeof(RAWINPUTHEADER)) != size) return false;
    auto* ri = (RAWINPUT*)buf.data();
    if (ri->header.dwType != RIM_TYPEHID) return false;
    auto& d = tp::GetDevice(ri->header.hDevice);
    if (!d.ok) return false;
    bool moved = false;
    for (DWORD i = 0; i < ri->data.hid.dwCount; i++) {
        BYTE* report = ri->data.hid.bRawData + (size_t)i * ri->data.hid.dwSizeHid;
        double dx = 0, dy = 0;
        if (!tp::TwoFingerDelta(d, report, ri->data.hid.dwSizeHid, &dx, &dy)) continue;
        // The full height or width of the pad is about 900 px of content.
        double sign = tp::g_natural ? -1 : 1;
        if (std::abs(dx) > std::abs(dy) * 1.2) p.hourScrollT += sign * dx * 900;
        else p.scrollYT += sign * dy * 900;
        moved = true;
    }
    return moved;
}



// ============================================================================
// Forecast panel: data, layout, drawing, input, window thread.
// ============================================================================

#ifndef GET_X_LPARAM
#define GET_X_LPARAM(lp) ((int)(short)LOWORD(lp))
#define GET_Y_LPARAM(lp) ((int)(short)HIWORD(lp))
#endif

static float TW(IDWriteTextFormat* f, const std::wstring& s) {
    auto l = CachedLayout(f, s, false);
    if (!l) return 0;
    DWRITE_TEXT_METRICS m{};
    l->GetMetrics(&m);
    return m.widthIncludingTrailingWhitespace;
}

static IDWriteTextFormat* PF(float size, DWRITE_FONT_WEIGHT w = DWRITE_FONT_WEIGHT_NORMAL, bool display = false) {
    return g_pn.gfx.Format(display ? L"Segoe UI Variable Display" : L"Segoe UI Variable Text", size, w);
}

struct PanelColors {
    D2D1_COLOR_F fg, fg2, fg3, card, cardB, track, accent;
};

static PanelColors PanelPalette(bool dark) {
    if (dark)
        return {Col(244, 246, 251), Col(244, 246, 251, 0.66), Col(244, 246, 251, 0.42), Col(255, 255, 255, 0.055),
                Col(255, 255, 255, 0.08), Col(255, 255, 255, 0.1), Col(138, 180, 255)};
    return {Col(22, 24, 29), Col(22, 24, 29, 0.64), Col(22, 24, 29, 0.42), Col(255, 255, 255, 0.55),
            Col(0, 0, 0, 0.06), Col(0, 0, 0, 0.08), Col(47, 111, 224)};
}

static std::vector<HourW> PanelHours(const WeatherData& d) {
    std::vector<HourW> r;
    double now = NowMs();
    for (auto& h : d.hourly) {
        if (h.t > now - 3600000) r.push_back(h);
        if (r.size() >= 25) break;
    }
    return r;
}

static std::wstring VisText(double m) {
    wchar_t b[32];
    if (m >= 10000) swprintf_s(b, L"%ld %s", std::lround(m / 1000), T(S_KM));
    else {
        swprintf_s(b, L"%.1f %s", m / 1000, T(S_KM));
        LocalDecimal(b);
    }
    return b;
}

// The air quality card: with the setting on and a reading to show.
static bool AirShown(const WeatherData& d) { return CurrentSettings().showAirQuality && d.valid && !std::isnan(d.aqi) && NowMs() - d.aqiAt < kStaleMs; }

static const wchar_t* AqiLabel(double aqi) {
    return aqi <= 50 ? T(S_AQI_GOOD) : aqi <= 100 ? T(S_AQI_MOD) : aqi <= 150 ? T(S_AQI_SENS) : aqi <= 200 ? T(S_AQI_BAD) : aqi <= 300 ? T(S_AQI_VBAD) : T(S_AQI_HAZ);
}

static D2D1_COLOR_F AqiColor(double aqi) {
    return aqi <= 50 ? Col(78, 201, 107) : aqi <= 100 ? Col(242, 211, 60) : aqi <= 150 ? Col(245, 155, 56) : aqi <= 200 ? Col(234, 75, 70)
         : aqi <= 300 ? Col(164, 87, 214) : Col(160, 40, 80);
}

static void PanelLayoutHeight() {
    auto& p = g_pn;
    size_t days = std::max<size_t>(1, p.data.daily.size());
    float dailyH = 10 + 21 + days * kDayRowH + 8;
    float y = kPad + kHeroH + kGap + kStatRow1 + kGap + kStatRow2 + kGap + (AirShown(p.data) ? kAirH + kGap : 0) + kHourCardH + kGap + dailyH + kGap + kFooterH + 10;
    p.contentH = y;
}

// Sunset or sunrise while the window is open: the scene is rebuilt (clouds, day/night),
// so the old one fades out on top, as on the taskbar.
static void PanelHeroSky(const Sky& sky, const Place& place, bool initial) {
    auto& p = g_pn;
    if (!initial && p.hero.hasSky && p.hero.hasW && p.hero.sky.night != sky.night) {
        p.heroLeaving = p.hero;
        p.leavingA = 1;
    }
    p.hero.SetSky(sky, place);
}

static void PanelApplyData(double now, bool initial) {
    auto& p = g_pn;
    uint32_t v = g_dataVersion.load();
    // New hour without new data: hourly temperatures shift by one slot.
    static int64_t seenHour = -1;
    int64_t hour = (int64_t)(NowMs() / HOUR_MS);
    if (v == p.seen && hour == seenHour && !initial && !p.reapply) return;
    p.reapply = false;
    p.seen = v;
    seenHour = hour;
    p.data = Snapshot();
    auto& d = p.data;
    if (!d.place.valid()) {  // nothing known yet: show at least "Loading…" / "No connection"
        p.bigTemp.Set(L"—°", now);
        p.desc.Set(d.error ? T(S_NO_CONNECTION) : T(S_LOADING), now);
        return;
    }
    // A tapped hour replaces "now" everywhere in the panel (not during an effect preview).
    const HourW* sel = nullptr;
    if (p.selHour && !d.demo)
        for (auto& h : d.hourly)
            if (h.t == p.selHour && h.full && h.t > NowMs() - 3600000) sel = &h;
    if (!sel) p.selHour = 0;
    double selShift = sel ? sel->t - NowMs() : 0;
    p.sky = SkyAt(NowMs() + d.timeShiftMs + selShift, d.place.lat, d.place.lon);
    p.lastSky = NowMs();
    p.hero.mode = SkyScene::Hero;
    p.hero.timeShiftMs = d.timeShiftMs + selShift;
    PanelHeroSky(p.sky, d.place, initial);
    p.amb.sky = p.sky;
    p.place.Set(d.noPlace ? std::wstring(T(S_SET_CITY)) : d.place.name.empty() ? std::wstring(T(S_HERE)) : d.place.name, now);
    if (!d.valid) {
        p.bigTemp.Set(L"—°", now);
        p.desc.Set(d.noPlace ? T(S_SETTINGS_HINT) : d.error ? T(S_NO_CONNECTION) : T(S_LOADING), now);
        PanelLayoutHeight();
        return;
    }
    const CurrentW& c = sel ? sel->c : d.cur;
    SkyWeather skyW = sel ? WithSkyEvents(WeatherFromCurrent(c), d.place.lat, d.place.lon, sel->t, d.kp, 0) : d.sky;
    SkyScene before = p.hero;
    if (p.hero.SetWeather(skyW) && before.hasW && !initial) {
        p.heroLeaving = before;
        p.leavingA = 1;
    }
    p.amb.w = skyW;
    p.amb.hasW = true;
    p.glass.Set(skyW, p.sky.night, c.temp);

    // The day the shown moment belongs to (the week list is noon-based).
    p.dayIdx = 0;
    if (sel)
        for (size_t i = 0; i < d.daily.size(); i++)
            if (std::abs(d.daily[i].t - sel->t) <= 12 * HOUR_MS) p.dayIdx = (int)i;
    const DayW* today = d.daily.empty() ? nullptr : &d.daily[std::min<size_t>(p.dayIdx, d.daily.size() - 1)];
    p.uvShown = c.uv;
    double oldT = p.bigTemp.cur.empty() ? NAN : 0;
    static double lastTemp = NAN;
    if (!std::isnan(lastTemp)) oldT = lastTemp;
    p.bigTemp.Set(FmtTemp(c.temp), now, oldT, c.temp);
    lastTemp = c.temp;
    p.desc.Set(WmoText(c.code, true), now);
    std::wstring sub = std::wstring(T(S_FEELS)) + L" " + FmtTemp(c.feels);
    if (today) sub += L" · ↑" + FmtTemp(today->max) + L" ↓" + FmtTemp(today->min);
    p.sub.Set(sub, now);

    std::wstring ev;
    if (skyW.rainbow && !p.sky.night) ev = T(S_RAINBOW);
    else if (skyW.aurora > 0.05 && p.sky.night) ev = T(S_AURORA);
    else if (skyW.meteors > 0 && p.sky.night) ev = std::wstring(T(S_METEORS)) + L" · " + std::to_wstring(std::lround(skyW.meteors)) + T(S_PER_HOUR);
    else if (skyW.hail) ev = T(S_HAIL);
    else if (skyW.blizzard) ev = T(S_BLIZZARD);
    std::wstring badge = d.demo ? std::wstring(T(S_PREVIEW)) + (ev.empty() ? L"" : L" · " + ev) : ev;
    // A tapped hour is named in the badge: "Tomorrow · 15:00".
    if (sel) badge = DayName(sel->t, p.dayIdx, d.utcOffset) + L" · " + FmtTime(sel->t, d.utcOffset) + (ev.empty() ? L"" : L" · " + ev);
    p.badge.Set(badge.empty() ? L" " : badge, now);

    // Readings
    const wchar_t* wu = nullptr;
    p.statV[0].Set(FmtWind(c.wind, &wu), now);
    const wchar_t* gu = nullptr;
    p.statS[0].Set(WindDir(c.windFrom) + L" · " + T(S_GUSTS) + L" " + FmtWind(c.gusts, &gu), now);
    bool noHum = std::isnan(c.humidity);
    p.statV[1].Set(noHum ? std::wstring(L"—") : std::to_wstring(std::lround(c.humidity)) + L"%", now);
    p.statS[1].Set(noHum ? L" " : c.humidity > 80 ? T(S_VERY_HUMID) : c.humidity < 30 ? T(S_DRY) : T(S_COMFORT), now);
    const wchar_t* pu = nullptr;
    p.statV[2].Set(FmtPressure(c.pressure, &pu), now);
    p.statS[2].Set(pu, now);
    double uv = c.uv;  // current value; the daily maximum was misleading at night
    p.statV[3].Set(std::to_wstring(std::lround(uv)), now);
    p.statS[3].Set(UvLabel(uv), now);
    p.statV[4].Set(VisText(c.visibility), now);
    p.statS[4].Set(c.visibility < 2000 ? T(S_POOR) : c.visibility < 8000 ? T(S_MEDIUM) : T(S_EXCELLENT), now);
    if (today) {
        p.statV[5].Set(FmtTime(today->sunrise, d.utcOffset), now);
        p.statS[5].Set(std::wstring(T(S_SUNSET)) + L" " + FmtTime(today->sunset, d.utcOffset), now);
    }

    // Hourly and week
    auto hours = PanelHours(d);
    if (p.hourT.size() != hours.size()) p.hourT.assign(hours.size(), RollingNumber{});
    for (size_t i = 0; i < hours.size(); i++) p.hourT[i].Set(FmtTemp(i == 0 ? d.cur.temp : hours[i].temp), now);
    size_t n = d.daily.size();
    if (p.dayLo.size() != n) {
        p.dayLo.assign(n, RollingNumber{});
        p.dayHi.assign(n, RollingNumber{});
        p.barA.assign(n, Tween{});
        p.barB.assign(n, Tween{});
    }
    double lo = 1e9, hi = -1e9;
    for (auto& dd : d.daily) { lo = std::min(lo, dd.min); hi = std::max(hi, dd.max); }
    double span = std::max(1.0, hi - lo);
    for (size_t i = 0; i < n; i++) {
        p.dayLo[i].Set(FmtTemp(d.daily[i].min), now);
        p.dayHi[i].Set(FmtTemp(d.daily[i].max), now);
        p.barA[i].Set((d.daily[i].min - lo) / span, now);
        p.barB[i].Set((d.daily[i].max - lo) / span, now);
    }
    p.nowDot.Set(Clamp01((d.cur.temp - lo) / span), now);
    if (AirShown(d)) {
        auto pm = [](double v) { wchar_t b[16]; swprintf_s(b, L"%ld", std::isnan(v) ? 0L : std::lround(v)); return std::wstring(std::isnan(v) ? L"—" : b); };
        p.airV.Set(std::to_wstring(std::lround(d.aqi)), now);
        p.airS.Set(AqiLabel(d.aqi), now);
        p.airPm = L"PM2.5 " + pm(d.pm25) + L" · PM10 " + pm(d.pm10) + L" µg/m³";
        p.airT.Set(Clamp01(d.aqi / 300), now);
    }
    p.updated.Set(std::wstring(T(S_UPDATED)) + L" " + FmtTime(d.fetchedAt) + (d.error ? std::wstring(L" · ") + T(S_NO_CONNECTION) : L""), now);
    PanelLayoutHeight();
}

// Section reveal on open (like .reveal in CSS): opacity and a 10 px rise.
struct Reveal {
    ID2D1DeviceContext* dc;
    bool layer = false;
    D2D1_MATRIX_3X2_F prev;
    Reveal(ID2D1DeviceContext* d, double now, int i) : dc(d) {
        double p = Clamp01((now - g_pn.openT - i * 0.06) / 0.55);
        double e = 1 - std::pow(1 - p, 3.2);
        dc->GetTransform(&prev);
        if (e < 0.999) {
            dc->SetTransform(D2D1::Matrix3x2F::Translation(0, (float)(10 * (1 - e))) * prev);
            D2D1_LAYER_PARAMETERS1 lp = D2D1::LayerParameters1(D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                               D2D1::IdentityMatrix(), (float)e, nullptr);
            dc->PushLayer(&lp, nullptr);
            layer = true;
        }
    }
    ~Reveal() {
        if (layer) dc->PopLayer();
        dc->SetTransform(prev);
    }
};

static void FillRound(ID2D1DeviceContext* dc, ID2D1Brush* br, D2D1_RECT_F r, float rad) {
    if (!br) return;
    dc->FillRoundedRectangle(D2D1::RoundedRect(r, rad, rad), br);
}

static void Card(ID2D1DeviceContext* dc, const PanelColors& pc, D2D1_RECT_F r, float rad) {
    auto& b = g_pn.b;
    FillRound(dc, b.Get(dc, pc.card), r, rad);
    D2D1_RECT_F in = D2D1::RectF(r.left + 0.5f, r.top + 0.5f, r.right - 0.5f, r.bottom - 0.5f);
    dc->DrawRoundedRectangle(D2D1::RoundedRect(in, rad - 0.5f, rad - 0.5f), b.Get(dc, pc.cardB), 1);
}

static bool In(D2D1_RECT_F r, float x, float y) { return x >= r.left && x < r.right && y >= r.top && y < r.bottom; }

// --- Sky with text (drawn into a separate image so it can be tilted) ---------

static void DrawHeroContent(ID2D1DeviceContext* dc, double now, double dt) {
    auto& p = g_pn;
    auto& b = p.b;
    float W = kInner, H = kHeroH;
    p.hero.Resize(W, H, p.scale);
    // Text blocks: drops and snow under them are paler.
    p.hero.rects = {D2D1::RectF(8, 6, W - 6, 42), D2D1::RectF(12, H - 132, 250, H - 10)};
    p.hero.Draw(dc, p.gfx, b, p.sprites, dt);
    if (p.leavingA > 0) {
        p.leavingA = std::max(0.0, p.leavingA - dt / 2);
        D2D1_LAYER_PARAMETERS1 lp = D2D1::LayerParameters1(D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                           D2D1::IdentityMatrix(), (float)Smooth(p.leavingA), nullptr);
        dc->PushLayer(&lp, nullptr);
        p.heroLeaving.Draw(dc, p.gfx, b, p.sprites, dt);
        dc->PopLayer();
    }
    // Glare on the glass following the mouse.
    if (p.tiltA > 0.01) {
        float gx = (float)((p.tiltY / 9 + 0.5) * W), gy = (float)((-p.tiltX / 7 + 0.5) * H);
        auto g = RadialBrush(dc, D2D1::Point2F(gx, gy), W * 0.55f, W * 0.55f, {{0, Col(255, 255, 255, 0.16 * p.tiltA)}, {1, Col(255, 255, 255, 0)}});
        FillRectBrush(dc, g.get(), 0, 0, W, H);
    }

    // Text color follows the sky brightness under it, with a smooth transition.
    double lum = std::max(p.hero.EstimateLum(H * 0.12), p.hero.EstimateLum(H * 0.75));
    p.heroToneT = lum > 0.56 ? 1 : lum < 0.48 ? 0 : p.heroToneT;
    p.heroTone += (p.heroToneT - p.heroTone) * std::min(1.0, dt * 7);
    D2D1_COLOR_F fg = LerpC(Col(255, 255, 255), Col(22, 32, 51), p.heroTone);
    D2D1_COLOR_F sh = LerpC(Col(0, 0, 0, 0.3), Col(255, 255, 255, 0.45), p.heroTone);
    auto br = b.Get(dc, fg);
    auto shadowed = [&](auto&& draw) {
        // Soft shadow: two offset copies under the text.
        D2D1_MATRIX_3X2_F m;
        dc->GetTransform(&m);
        dc->SetTransform(D2D1::Matrix3x2F::Translation(0, 1.2f) * m);
        draw(WithA(sh, 0.8));
        dc->SetTransform(D2D1::Matrix3x2F::Translation(0, 2.4f) * m);
        draw(WithA(sh, 0.35));
        dc->SetTransform(m);
        draw(fg);
    };
    float px = (float)(-p.hero.ptr[0] * 6), py = (float)(-p.hero.ptr[1] * 4);  // text is "closer" than the sky

    // Place and refresh button.
    auto fPlace = PF(13, DWRITE_FONT_WEIGHT_SEMI_BOLD);
    shadowed([&](D2D1_COLOR_F c) {
        auto bb = b.Get(dc, c);
        LocalXf xf(dc, 14 + px, 16 + py, 13.f / 24);
        dc->FillGeometry(SvgPath(L"M12 2a7 7 0 0 0-7 7c0 5.2 7 13 7 13s7-7.8 7-13a7 7 0 0 0-7-7zm0 9.5A2.5 2.5 0 1 1 12 6.5a2.5 2.5 0 0 1 0 5z", true), bb);
    });
    shadowed([&](D2D1_COLOR_F c) { p.place.Draw(dc, b.Get(dc, c), fPlace, 32 + px, 13 + py, c, now, W - 90); });

    D2D1_RECT_F rb = D2D1::RectF(W - 38 + px, 10 + py, W - 10 + px, 38 + py);
    p.refreshRect = D2D1::RectF(kPad + rb.left, kPad + rb.top, kPad + rb.right, kPad + rb.bottom);
    bool hov = In(p.refreshRect, p.mx, p.my + (float)p.scrollY);
    D2D1_COLOR_F btn = LerpC(Col(255, 255, 255, hov ? 0.22 : 0.12), Col(22, 32, 51, hov ? 0.18 : 0.1), p.heroTone);
    FillRound(dc, b.Get(dc, btn), rb, 8);
    {
        double sp = Clamp01((now - p.refreshT0) / 0.5);
        float ang = (float)(EaseOutBack(sp) * 360);
        D2D1_MATRIX_3X2_F m;
        dc->GetTransform(&m);
        float cx = (rb.left + rb.right) / 2, cy = (rb.top + rb.bottom) / 2;
        dc->SetTransform(D2D1::Matrix3x2F::Scale(15.f / 24, 15.f / 24) * D2D1::Matrix3x2F::Translation(cx - 7.5f, cy - 7.5f) *
                         D2D1::Matrix3x2F::Rotation(ang, D2D1::Point2F(cx, cy)) * m);
        dc->DrawGeometry(SvgPath(L"M20 12a8 8 0 1 1-2.34-5.66M20 4v5h-5", false), b.Get(dc, fg), 2, RoundStroke());
        dc->SetTransform(m);
    }

    // Temperature, description, "feels like".
    float subY = H - 16 - 17 + py, descY = subY - 3 - 23, tempTop = descY - 2 - 64.6f - 12.7f;
    auto fBig = PF(68, DWRITE_FONT_WEIGHT_LIGHT, true);
    shadowed([&](D2D1_COLOR_F c) { p.bigTemp.Draw(dc, b.Get(dc, c), fBig, 16 + px, tempTop, 90, c, now); });
    auto fDesc = PF(17, DWRITE_FONT_WEIGHT_SEMI_BOLD);
    shadowed([&](D2D1_COLOR_F c) { p.desc.Draw(dc, b.Get(dc, c), fDesc, 18 + px, descY, c, now, W - 40); });
    auto fSub = PF(12.5f);
    shadowed([&](D2D1_COLOR_F c) { p.sub.Draw(dc, b.Get(dc, c), fSub, 18 + px, subY, WithA(c, 0.85), now, W - 40); });

    // Badge for a rare phenomenon / effect preview.
    if (p.badge.cur != L" " || p.badge.Animating(now)) {
        auto fB = PF(11.5f);
        std::wstring s = p.badge.cur == L" " ? p.badge.prev : p.badge.cur;
        float tw = TW(fB, s);
        double vis = p.badge.cur == L" " ? 1 - Clamp01((now - p.badge.t0) / 0.3) : Clamp01((now - p.badge.t0) / 0.35);
        if (p.badge.prev.empty() && p.badge.cur != L" ") vis = 1;
        D2D1_RECT_F r = D2D1::RectF(W - 12 - tw - 18 + px, H - 14 - 22 + py, W - 12 + px, H - 14 + py);
        FillRound(dc, b.Get(dc, LerpC(Col(255, 255, 255, 0.16 * vis), Col(255, 255, 255, 0.4 * vis), p.heroTone)), r, 11);
        WaveText::DrawClipped(dc, br, fB, s, r.left + 9, r.top + 4, WithA(fg, vis), 0);
    }
}

// --- Readings ------------------------------------------------------------------

// Stat cards. Hovered ones tilt towards the mouse like the sky: each is drawn into its own
// image (StatsPrepass), then turned in 3D here.
static D2D1_MATRIX_4X4_F HeroTilt(float cx, float cy, double rxDeg, double ryDeg, double s);
static void PanelRecover(HRESULT hr);
static constexpr float kTiltM = 10;  // margin around the card in that image, for the tilted corners

static D2D1_RECT_F StatRect(int i) {
    float cw = (kInner - 2 * kGap) / 3, y0 = kPad + kHeroH + kGap;
    int row = i / 3, col = i % 3;
    float x = kPad + col * (cw + kGap), y = y0 + (row ? kStatRow1 + kGap : 0), h = row ? kStatRow2 : kStatRow1;
    return D2D1::RectF(x, y, x + cw, y + h);
}

static void StatsUpdate(double dt) {
    auto& p = g_pn;
    for (int i = 0; i < 6; i++) {
        D2D1_RECT_F r = StatRect(i);
        p.statRects[i] = r;
        float my = p.my + (float)p.scrollY;
        bool hov = In(r, p.mx, my) && p.mouseIn && !p.dragging;
        double e = std::min(1.0, dt * (hov ? 12 : 8));
        p.statHover[i] += ((hov ? 1 : 0) - p.statHover[i]) * e;
        double tx = 0, ty = 0;
        if (hov) {
            double ux = std::clamp((p.mx - r.left) / (r.right - r.left) - 0.5, -0.5, 0.5);
            double uy = std::clamp((my - r.top) / (r.bottom - r.top) - 0.5, -0.5, 0.5);
            tx = -uy * 16;
            ty = ux * 16;
        }
        p.statTX[i] += (tx - p.statTX[i]) * e;
        p.statTY[i] += (ty - p.statTY[i]) * e;
    }
}

static void DrawStatBody(ID2D1DeviceContext* dc, const PanelColors& pc, int i, D2D1_RECT_F r, double now) {
    auto& p = g_pn;
    auto& b = p.b;
    float cw = r.right - r.left;
    static const StatIcon icons[6] = {StatIcon::Wind, StatIcon::Drop, StatIcon::Gauge, StatIcon::Uv, StatIcon::Eye, StatIcon::Sun};
    static const StrId names[6] = {S_WIND, S_HUMIDITY, S_PRESSURE, S_UV, S_VISIBILITY, S_SUN};
    auto fK = PF(11), fV = PF(16, DWRITE_FONT_WEIGHT_SEMI_BOLD), fS = PF(11);
    Card(dc, pc, r, 12);
    float tx = r.left + 10, ty = r.top + 7;
    DrawStatIcon(dc, b.Get(dc, WithA(pc.fg2, 0.8)), icons[i], tx, ty + 1, 13);
    DrawTextAt(dc, b.Get(dc, pc.fg2), fK, T(names[i]), tx + 18, ty, pc.fg2);
    p.statV[i].Draw(dc, b.Get(dc, pc.fg), fV, tx, ty + 18, 22, pc.fg, now);
    if (i == 0) {
        const wchar_t* u = nullptr;
        FmtWind(0, &u);
        auto bx = CharBoxes(fV, p.statV[0].cur, true);
        float vw = bx.empty() ? 0 : bx.back().first + bx.back().second;
        DrawTextAt(dc, b.Get(dc, pc.fg2), PF(11, DWRITE_FONT_WEIGHT_SEMI_BOLD), u, tx + vw + 4, ty + 22.5f, pc.fg2);
    }
    p.statS[i].Draw(dc, b.Get(dc, pc.fg3), fS, tx, ty + 40, pc.fg3, now, cw - 20);
    if (i == 3) {
        // UV scale: green to purple, the dot is the current value.
        float bx0 = tx, bx1 = r.right - 10, by = ty + 60;
        auto g = LinearBrush(dc, D2D1::Point2F(bx0, 0), D2D1::Point2F(bx1, 0),
                             {{0, Col(78, 201, 107)}, {0.25f, Col(242, 211, 60)}, {0.5f, Col(245, 155, 56)}, {0.75f, Col(234, 75, 70)}, {1, Col(164, 87, 214)}});
        FillRound(dc, g.get(), D2D1::RectF(bx0, by, bx1, by + 4), 2);
        double uv = p.data.valid && !std::isnan(p.uvShown) ? p.uvShown : 0;  // stod threw every frame when there was no data
        static Tween uvT;
        uvT.Set(Clamp01(uv / 11), now);
        float dx = bx0 + (float)(uvT.Get(now) * (bx1 - bx0));
        FillCircle(dc, b.Get(dc, Col(0, 0, 0, 0.25)), dx, by + 2, 6);
        FillCircle(dc, b.Get(dc, Col(255, 255, 255)), dx, by + 2, 4);
    }
    if (i == 5 && !p.data.daily.empty()) {
        // Sun arc: dashed from sunrise to sunset, the sun where it is now.
        auto& d0 = p.data.daily[std::min<size_t>(p.dayIdx, p.data.daily.size() - 1)];
        float ax0 = tx - 4, aw = cw - 12, ay = ty + 56;
        auto px = [&](float u) { return ax0 + u / 100 * aw; };
        auto fgc = pc.fg;
        {
            com_ptr<ID2D1PathGeometry> g;
            com_ptr<ID2D1GeometrySink> s;
            if (SUCCEEDED(g_d2dFactory->CreatePathGeometry(g.put())) && SUCCEEDED(g->Open(s.put()))) {
            s->BeginFigure(D2D1::Point2F(px(6), ay + 22), D2D1_FIGURE_BEGIN_HOLLOW);
            s->AddQuadraticBezier(D2D1::QuadraticBezierSegment(D2D1::Point2F(px(50), ay - 14), D2D1::Point2F(px(94), ay + 22)));
            s->EndFigure(D2D1_FIGURE_END_OPEN);
            s->Close();
            dc->DrawGeometry(g.get(), b.Get(dc, WithA(fgc, 0.25)), 1, RoundStroke(true));
            }
        }
        dc->DrawLine(D2D1::Point2F(px(0), ay + 22), D2D1::Point2F(px(100), ay + 22), b.Get(dc, WithA(fgc, 0.2)), 1);
        double nowMs = p.selHour ? p.selHour : NowMs();  // a tapped hour moves the sun there
        if (nowMs >= d0.sunrise && nowMs <= d0.sunset) {
            double q = Clamp01((nowMs - d0.sunrise) / (d0.sunset - d0.sunrise));
            // Point on the same Bezier curve as the dashes.
            double u = 1 - q;
            float sx = (float)(u * u * px(6) + 2 * u * q * px(50) + q * q * px(94));
            float sy = (float)(u * u * (ay + 22) + 2 * u * q * (ay - 14) + q * q * (ay + 22));
            auto glow = p.gfx.Disc(255, 201, 77);
            Blit(dc, glow, sx - 9, sy - 9, sx + 9, sy + 9, 0.55f);
            FillCircle(dc, b.Get(dc, Col(255, 201, 77)), sx, sy, 3.6f);
        }
    }
}

// Draws the hovered cards into their images (own BeginDraw/EndDraw, like the sky). False: the device was lost.
static bool StatsPrepass(double now) {
    auto& p = g_pn;
    auto pc = PanelPalette(p.dark);
    for (int i = 0; i < 6; i++) {
        if (p.statHover[i] <= 0.01) continue;
        D2D1_RECT_F r = StatRect(i);
        float w = r.right - r.left + 2 * kTiltM, h = r.bottom - r.top + 2 * kTiltM;
        UINT pw = (UINT)std::ceil(w * p.scale), ph = (UINT)std::ceil(h * p.scale);
        if (!p.statBmp[i] || p.statBmpW[i] != pw || p.statBmpH[i] != ph) {
            p.statBmp[i] = SceneSprites::Target(p.dc.get(), pw, ph);
            p.statBmpW[i] = pw;
            p.statBmpH[i] = ph;
        }
        if (!p.statBmp[i]) continue;
        p.dc->SetTarget(p.statBmp[i].get());
        p.dc->BeginDraw();
        p.dc->Clear(D2D1::ColorF(0, 0, 0, 0));
        p.dc->SetTransform(D2D1::Matrix3x2F::Scale(p.scale, p.scale));
        p.dc->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        Guard(L"stat card", [&] { DrawStatBody(p.dc.get(), pc, i, D2D1::RectF(kTiltM, kTiltM, w - kTiltM, h - kTiltM), now); });
        HRESULT hr = p.dc->EndDraw();
        if (hr == D2DERR_RECREATE_TARGET) { PanelRecover(hr); return false; }
    }
    return true;
}

static void DrawStats(ID2D1DeviceContext* dc, const PanelColors& pc, double now) {
    auto& p = g_pn;
    auto& b = p.b;
    for (int pass = 0; pass < 2; pass++)  // tilted cards last, so they lie over their neighbours
        for (int i = 0; i < 6; i++) {
            D2D1_RECT_F r = StatRect(i);
            bool tilt = p.statHover[i] > 0.01 && p.statBmp[i];
            if (tilt != (pass == 1)) continue;
            if (!tilt) {
                DrawStatBody(dc, pc, i, r, now);
                continue;
            }
            float hv = (float)p.statHover[i], cx = (r.left + r.right) / 2, cy = (r.top + r.bottom) / 2;
            D2D1_RECT_F dest = D2D1::RectF(r.left - kTiltM, r.top - kTiltM, r.left - kTiltM + p.statBmpW[i] / p.scale, r.top - kTiltM + p.statBmpH[i] / p.scale);
            auto m4 = HeroTilt(cx, cy, p.statTX[i], p.statTY[i], 1 + 0.025 * hv);
            dc->DrawBitmap(p.statBmp[i].get(), &dest, 1, D2D1_INTERPOLATION_MODE_LINEAR, nullptr, &m4);
        }
}

// --- Air quality --------------------------------------------------------------------

static void DrawAir(ID2D1DeviceContext* dc, const PanelColors& pc, float y0, double now) {
    auto& p = g_pn;
    auto& b = p.b;
    D2D1_RECT_F r = D2D1::RectF(kPad, y0, kPad + kInner, y0 + kAirH);
    Card(dc, pc, r, 12);
    float tx = r.left + 10, ty = r.top + 7;
    double aqi = p.data.valid && !std::isnan(p.data.aqi) ? p.data.aqi : 0;
    auto col = AqiColor(aqi);
    // Yellow and orange text vanishes on the light panel: darken it there.
    auto txt = p.dark ? col : D2D1::ColorF(col.r * 0.6f, col.g * 0.6f, col.b * 0.6f, 1);
    DrawStatIcon(dc, b.Get(dc, WithA(pc.fg2, 0.8)), StatIcon::Air, tx, ty + 1, 13);
    DrawTextAt(dc, b.Get(dc, pc.fg2), PF(11), T(S_AIR), tx + 18, ty, pc.fg2);
    auto fV = PF(16, DWRITE_FONT_WEIGHT_SEMI_BOLD);
    p.airV.Draw(dc, b.Get(dc, pc.fg), fV, tx, ty + 18, 22, pc.fg, now);
    auto bx = CharBoxes(fV, p.airV.cur, true);
    float vw = bx.empty() ? 0 : bx.back().first + bx.back().second;
    auto fPm = PF(11);
    float pmW = TW(fPm, p.airPm);
    p.airS.Draw(dc, b.Get(dc, txt), PF(12, DWRITE_FONT_WEIGHT_SEMI_BOLD), tx + vw + 8, ty + 21.5f, txt, now, std::max(40.f, r.right - 10 - pmW - 12 - (tx + vw + 8)));
    DrawTextAt(dc, b.Get(dc, pc.fg3), fPm, p.airPm, r.right - 10 - pmW, ty + 23, pc.fg3);
    // Scale 0..300 (US AQI), the dot is the current value.
    float bx0 = tx, bx1 = r.right - 10, by = ty + 55;
    auto g = LinearBrush(dc, D2D1::Point2F(bx0, 0), D2D1::Point2F(bx1, 0),
                         {{0, Col(78, 201, 107)}, {0.17f, Col(242, 211, 60)}, {0.33f, Col(245, 155, 56)}, {0.5f, Col(234, 75, 70)},
                          {0.67f, Col(164, 87, 214)}, {1, Col(160, 40, 80)}});
    FillRound(dc, g.get(), D2D1::RectF(bx0, by, bx1, by + 4), 2);
    float dx = bx0 + (float)(p.airT.Get(now) * (bx1 - bx0));
    FillCircle(dc, b.Get(dc, Col(0, 0, 0, 0.25)), dx, by + 2, 6);
    FillCircle(dc, b.Get(dc, Col(255, 255, 255)), dx, by + 2, 4);
}

// --- Hourly forecast ---------------------------------------------------------------

static void DrawHourly(ID2D1DeviceContext* dc, const PanelColors& pc, float y0, double now, double dt) {
    auto& p = g_pn;
    auto& b = p.b;
    D2D1_RECT_F card = D2D1::RectF(kPad, y0, kPad + kInner, y0 + kHourCardH);
    Card(dc, pc, card, 14);
    DrawTextAt(dc, b.Get(dc, pc.fg2), PF(11.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD), T(S_HOURLY), card.left + 12, y0 + 10, pc.fg2);
    auto hours = PanelHours(p.data);
    float ax = card.left + 12, aw = kInner - 24, ay = y0 + 31, ah = 90;
    p.hourlyRect = D2D1::RectF(ax, ay, ax + aw, ay + ah);
    float total = hours.size() * (kHourW + kHourGap) - kHourGap;
    double maxScroll = std::max(0.0, (double)(total - aw));
    p.hourScrollT = std::clamp(p.hourScrollT, 0.0, maxScroll);
    p.hourScroll += (p.hourScrollT - p.hourScroll) * std::min(1.0, dt * 14);
    D2D1_RECT_F clip = D2D1::RectF(ax - 2, ay - 2, ax + aw + 2, ay + ah + 2);
    dc->PushAxisAlignedClip(&clip, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    auto fH = PF(11.5f), fHn = PF(11.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD), fT = PF(14, DWRITE_FONT_WEIGHT_SEMI_BOLD), fP = PF(10.5f);
    for (size_t i = 0; i < hours.size() && i < 32; i++) {
        float x = ax + i * (kHourW + kHourGap) - (float)p.hourScroll;
        if (x > ax + aw + 4 || x + kHourW < ax - 4) continue;
        D2D1_RECT_F r = D2D1::RectF(x, ay, x + kHourW, ay + ah);
        bool hov = !p.dragMoved && p.mouseIn && In(r, p.mx, p.my + (float)p.scrollY) && In(p.hourlyRect, p.mx, p.my + (float)p.scrollY);
        p.hourHover[i] += ((hov ? 1 : 0) - p.hourHover[i]) * std::min(1.0, dt * 12);
        if (p.selHour ? hours[i].t == p.selHour : i == 0) FillRound(dc, b.Get(dc, Col(138, 180, 255, 0.14)), r, 10);
        if (p.hourHover[i] > 0.01) FillRound(dc, b.Get(dc, WithA(pc.card, p.hourHover[i] * 1.6)), r, 10);
        bool newDay = false;
        std::wstring label = i == 0 ? std::wstring(T(S_NOW)) : HourLabel(hours[i].t, p.data.utcOffset, &newDay);
        auto f = i == 0 || newDay ? fHn : fH;
        auto lc = i == 0 || newDay ? pc.accent : pc.fg2;
        DrawTextAt(dc, b.Get(dc, lc), f, label, x + (kHourW - TW(f, label)) / 2, ay + 5, lc);
        // "Now" uses the current weather, like the temperature and header, not the hourly forecast.
        auto icon = i == 0 ? WmoIcon(p.data.cur.code, p.data.cur.isDay) : WmoIcon(hours[i].code, hours[i].isDay);
        DrawWxIcon(dc, b, icon, x + 10, ay + 22, 30, now + i * 0.37, p.sky.phase);
        if (i < p.hourT.size()) {
            float tw = TW(fT, p.hourT[i].cur);
            p.hourT[i].Draw(dc, b.Get(dc, pc.fg), fT, x + (kHourW - tw) / 2, ay + 53, 19, pc.fg, now);
        }
        if (hours[i].pop >= 20) {
            std::wstring s = std::to_wstring(hours[i].pop) + L"%";
            DrawTextAt(dc, b.Get(dc, Col(127, 178, 255)), fP, s, x + (kHourW - TW(fP, s)) / 2, ay + 74, Col(127, 178, 255));
        }
    }
    dc->PopAxisAlignedClip();
}

// --- Week -----------------------------------------------------------------------------

static float DrawDaily(ID2D1DeviceContext* dc, const PanelColors& pc, float y0, double now) {
    auto& p = g_pn;
    auto& b = p.b;
    auto& days = p.data.daily;
    float h = 10 + 21 + std::max<size_t>(1, days.size()) * kDayRowH + 8;
    D2D1_RECT_F card = D2D1::RectF(kPad, y0, kPad + kInner, y0 + h);
    Card(dc, pc, card, 14);
    DrawTextAt(dc, b.Get(dc, pc.fg2), PF(11.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD), T(S_WEEK), card.left + 12, y0 + 10, pc.fg2);
    auto fN = PF(13, DWRITE_FONT_WEIGHT_SEMI_BOLD), fP = PF(11), fLo = PF(13), fHi = PF(13, DWRITE_FONT_WEIGHT_SEMI_BOLD);
    float x0 = card.left + 12, rangeW = (kInner - 24) - 204 - 30;
    // A long day name ("Aujourd’hui") moves the icons and rain chances right, within the gap before the temperatures.
    float nameW = 0;
    for (size_t i = 0; i < days.size(); i++) nameW = std::max(nameW, TW(fN, DayName(days[i].t, (int)i, p.data.utcOffset)));
    float iconDx = std::clamp(nameW + 5 - 73, 0.f, 10.f);
    for (size_t i = 0; i < days.size(); i++) {
        auto& d = days[i];
        float ry = y0 + 31 + i * kDayRowH, cy = ry + kDayRowH / 2;
        if (i > 0) dc->DrawLine(D2D1::Point2F(x0, ry + 0.5f), D2D1::Point2F(x0 + kInner - 24, ry + 0.5f), b.Get(dc, pc.cardB), 1);
        DrawTextAt(dc, b.Get(dc, pc.fg), fN, DayName(d.t, (int)i, p.data.utcOffset), x0, cy - 9, pc.fg);
        DrawWxIcon(dc, b, WmoIcon(d.code, true), x0 + 73 + iconDx, cy - 14, 28, now + i * 0.53, p.sky.phase);
        if (d.pop >= 20) DrawTextAt(dc, b.Get(dc, Col(127, 178, 255)), fP, std::to_wstring(d.pop) + L"%", x0 + 110 + iconDx, cy - 8, Col(127, 178, 255));
        if (i < p.dayLo.size()) {
            p.dayLo[i].Draw(dc, b.Get(dc, pc.fg2), fLo, x0 + 154, cy - 9, 18, pc.fg2, now, true, 34);
            p.dayHi[i].Draw(dc, b.Get(dc, pc.fg), fHi, x0 + 338, cy - 9, 18, pc.fg, now, true, 34);
        }
        // Bar from min to max on a shared scale; grows from the left on open.
        float rx = x0 + 194, ryy = cy - 2.5f;
        FillRound(dc, b.Get(dc, pc.track), D2D1::RectF(rx, ryy, rx + rangeW, ryy + 5), 2.5f);
        if (i < p.barA.size()) {
            double a = p.barA[i].Get(now), bb = p.barB[i].Get(now);
            double grow = 1 - std::pow(1 - Clamp01((now - p.openT - 0.24 - i * 0.05) / 0.8), 3);
            float l = rx + (float)(a * rangeW), w = std::max(4.f, (float)((bb - a) * rangeW)) * (float)grow;
            auto g = LinearBrush(dc, D2D1::Point2F(l, 0), D2D1::Point2F(l + std::max(1.f, w), 0), {{0, TempColor(d.min)}, {1, TempColor(d.max)}});
            FillRound(dc, g.get(), D2D1::RectF(l, ryy, l + w, ryy + 5), 2.5f);
            if (i == 0) {
                float dx = rx + (float)(p.nowDot.Get(now) * rangeW);
                double appear = Clamp01((now - p.openT - 0.6) / 0.3);
                FillCircle(dc, b.Get(dc, Col(0, 0, 0, 0.3 * appear)), dx, cy, 7);
                FillCircle(dc, b.Get(dc, Col(255, 255, 255, appear)), dx, cy, 5);
            }
        }
    }
    return h;
}

// --- Frame --------------------------------------------------------------------------

// 4×4 matrix for tilting the sky (row vectors, as in D2D).
static D2D1_MATRIX_4X4_F M4Mul(const D2D1_MATRIX_4X4_F& a, const D2D1_MATRIX_4X4_F& b) {
    D2D1_MATRIX_4X4_F r{};
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) {
            float s = 0;
            for (int k = 0; k < 4; k++) s += a.m[i][k] * b.m[k][j];
            r.m[i][j] = s;
        }
    return r;
}

static D2D1_MATRIX_4X4_F M4Id() {
    D2D1_MATRIX_4X4_F r{};
    for (int i = 0; i < 4; i++) r.m[i][i] = 1;
    return r;
}

static D2D1_MATRIX_4X4_F HeroTilt(float cx, float cy, double rxDeg, double ryDeg, double s) {
    auto t1 = M4Id();
    t1.m[3][0] = -cx;
    t1.m[3][1] = -cy;
    auto sc = M4Id();
    sc.m[0][0] = sc.m[1][1] = (float)s;
    double ax = rxDeg * D2R, ay = ryDeg * D2R;
    auto rx = M4Id();
    rx.m[1][1] = (float)std::cos(ax); rx.m[1][2] = (float)std::sin(ax);
    rx.m[2][1] = (float)-std::sin(ax); rx.m[2][2] = (float)std::cos(ax);
    auto ry = M4Id();
    ry.m[0][0] = (float)std::cos(ay); ry.m[0][2] = (float)-std::sin(ay);
    ry.m[2][0] = (float)std::sin(ay); ry.m[2][2] = (float)std::cos(ay);
    auto persp = M4Id();
    persp.m[2][3] = -1.f / 900;
    auto t2 = M4Id();
    t2.m[3][0] = cx;
    t2.m[3][1] = cy;
    return M4Mul(M4Mul(M4Mul(M4Mul(M4Mul(t1, sc), ry), rx), persp), t2);
}

static void PanelRecover(HRESULT hr) {
    LOG(L"panel: device lost (%08X), recreating", (unsigned)hr);
    PanelReleaseGraphics();
    RECT r;
    GetWindowRect(g_pn.hwnd, &r);
    // In locals: PanelEnsureGraphics zeroes pxW/pxH, and the swap chain would end up 1×1.
    UINT w = r.right - r.left, h = r.bottom - r.top;
    if (PanelEnsureGraphics()) PanelResizeSwap(w, h);
}

// Measurements: how many ms of CPU time each part of the frame takes.
struct FrameStats {
    double hero = 0, content = 0, present = 0;
    int frames = 0, gradients = 0;
    static double Ms() {
        LARGE_INTEGER c, f;
        QueryPerformanceCounter(&c);
        QueryPerformanceFrequency(&f);
        return c.QuadPart * 1000.0 / f.QuadPart;
    }
};
static FrameStats g_pnStats;

static void PanelFrame() {
    auto& p = g_pn;
    if (!p.dc || !p.target) return;
    double tA = FrameStats::Ms();
    int gr0 = g_gradientCount.load();
    double nowMs = NowMs(), now = nowMs / 1000;
    // Clock set back: dt must not go negative (flashes, vanished layers).
    double dt = p.lastFrame ? std::clamp((nowMs - p.lastFrame) / 1000, 0.0, 0.05) : 1 / 60.0;
    p.lastFrame = nowMs;

    // Focus moved to another window (click outside the panel): close.
    HWND fg = GetForegroundWindow();
    if (fg == p.hwnd) p.activated = true;
    else if (nowMs - p.shownAt > 400 && (p.activated || fg != p.fgAtShow) && !p.keepOpen) {
        PanelHide(L"focus");
        return;
    }
    if (nowMs - p.lastSky > 30000 && p.data.place.valid()) {
        p.lastSky = nowMs;
        p.sky = SkyAt(nowMs + p.data.timeShiftMs + (p.selHour ? p.selHour - nowMs : 0), p.data.place.lat, p.data.place.lon);
        PanelHeroSky(p.sky, p.data.place, false);
        p.amb.sky = p.sky;
    }
    PanelApplyData(now, false);

    // Window height from the content.
    RECT want = PanelPlace(p.contentH);
    RECT cur;
    GetWindowRect(p.hwnd, &cur);
    if (want.bottom - want.top != cur.bottom - cur.top || want.top != cur.top) {
        SetWindowPos(p.hwnd, nullptr, want.left, want.top, want.right - want.left, want.bottom - want.top, SWP_NOZORDER | SWP_NOACTIVATE);
        PanelResizeSwap((UINT)(want.right - want.left), (UINT)(want.bottom - want.top));
        p.viewH = (want.bottom - want.top) / p.scale;
    }
    double maxScrollY = std::max(0.0, (double)(p.contentH - p.viewH));
    p.scrollYT = std::clamp(p.scrollYT, 0.0, maxScrollY);
    p.scrollY += (p.scrollYT - p.scrollY) * std::min(1.0, dt * 14);

    // Sky tilt following the mouse.
    D2D1_RECT_F heroR = D2D1::RectF(kPad, kPad, kPad + kInner, kPad + kHeroH);
    float cmx = p.mx, cmy = p.my + (float)p.scrollY;
    bool overHero = p.mouseIn && !p.dragging && In(heroR, cmx, cmy);
    double tx = 0, ty = 0;
    if (overHero) {
        double ux = (cmx - heroR.left) / kInner - 0.5, uy = (cmy - heroR.top) / kHeroH - 0.5;
        tx = -uy * 7;
        ty = ux * 9;
        p.hero.ptrT[0] = ux;
        p.hero.ptrT[1] = uy;
    } else {
        p.hero.ptrT[0] = p.hero.ptrT[1] = 0;
    }
    double te = std::min(1.0, dt * (overHero ? 9 : 4));
    p.tiltX += (tx - p.tiltX) * te;
    p.tiltY += (ty - p.tiltY) * te;
    p.tiltA += ((overHero ? 1 : 0) - p.tiltA) * std::min(1.0, dt * 5);

    // 1. Sky with text into a separate image.
    UINT hw = (UINT)std::ceil(kInner * p.scale), hh = (UINT)std::ceil(kHeroH * p.scale);
    if (!p.heroBmp || p.heroPxW != hw || p.heroPxH != hh) {
        p.heroBmp = SceneSprites::Target(p.dc.get(), hw, hh);
        p.heroPxW = hw;
        p.heroPxH = hh;
    }
    if (!p.heroBmp) return;
    // The shared solid brush is created once; if that fails, skip the frame
    // (every drawing call below relies on it).
    if (!p.b.Get(p.dc.get(), D2D1::ColorF(0, 0, 0, 0))) return;
    p.dc->SetTarget(p.heroBmp.get());
    p.dc->BeginDraw();
    p.dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    p.dc->SetTransform(D2D1::Matrix3x2F::Scale(p.scale, p.scale));
    p.dc->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    {
        com_ptr<ID2D1RoundedRectangleGeometry> rr;
        g_d2dFactory->CreateRoundedRectangleGeometry(D2D1::RoundedRect(D2D1::RectF(0, 0, kInner, kHeroH), 14, 14), rr.put());
        p.dc->PushLayer(D2D1::LayerParameters1(D2D1::InfiniteRect(), rr.get()), nullptr);
        Guard(L"hero", [&] { DrawHeroContent(p.dc.get(), now, dt); });
        p.dc->PopLayer();
    }
    HRESULT hr = p.dc->EndDraw();
    if (hr == D2DERR_RECREATE_TARGET) { PanelRecover(hr); return; }
    StatsUpdate(dt);
    if (!StatsPrepass(now)) return;
    double tB = FrameStats::Ms();

    // 2. The whole window.
    p.dc->SetTarget(p.target.get());
    p.dc->BeginDraw();
    p.dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    p.dc->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    auto base = D2D1::Matrix3x2F::Scale(p.scale, p.scale);
    p.dc->SetTransform(base);
    p.amb.dark = p.dark;
    p.amb.Resize(kPW, p.viewH);
    Guard(L"ambient", [&] { p.amb.Step(p.dc.get(), p.b, dt); });
    auto pc = PanelPalette(p.dark);
    p.dc->SetTransform(D2D1::Matrix3x2F::Translation(0, (float)-p.scrollY) * base);
    Guard(L"content", [&] {
        auto* dc = p.dc.get();
        {
            Reveal rv(dc, now, 0);
            // Shadow under the sky: several soft layers, shifting with the tilt.
            float sx = (float)(-p.tiltY / 9 * 14 * p.tiltA), sy = (float)(6 + (p.tiltX / 7) * 6 * p.tiltA);
            for (int k = 0; k < 8; k++) {
                float g = 1.5f + k * 2.4f;
                FillRound(dc, p.b.Get(dc, Col(0, 0, 0, 0.02 * (1 + 0.4 * p.tiltA))),
                          D2D1::RectF(heroR.left - g * 0.6f + sx + 3, heroR.top + sy + 6 - g * 0.2f, heroR.right + g * 0.6f + sx - 3, heroR.bottom + g + sy - 4), 14 + g * 0.6f);
            }
            auto m4 = HeroTilt((heroR.left + heroR.right) / 2, (heroR.top + heroR.bottom) / 2, p.tiltX, p.tiltY, 1 + 0.012 * p.tiltA);
            dc->DrawBitmap(p.heroBmp.get(), &heroR, 1, D2D1_INTERPOLATION_MODE_LINEAR, nullptr, &m4);
        }
        float y = kPad + kHeroH + kGap;
        { Reveal rv(dc, now, 1); DrawStats(dc, pc, now); }
        y += kStatRow1 + kGap + kStatRow2 + kGap;
        if (AirShown(p.data)) {
            { Reveal rv(dc, now, 2); DrawAir(dc, pc, y, now); }
            y += kAirH + kGap;
        }
        { Reveal rv(dc, now, 2); DrawHourly(dc, pc, y, now, dt); }
        y += kHourCardH + kGap;
        float dh = 0;
        { Reveal rv(dc, now, 3); dh = DrawDaily(dc, pc, y, now); }
        y += dh + kGap;
        {
            Reveal rv(dc, now, 4);
            auto fF = PF(10.5f);
            p.updated.Draw(dc, p.b.Get(dc, pc.fg3), fF, kPad + 4, y, pc.fg3, now);
            std::wstring src = L"Open-Meteo · NOAA";
            DrawTextAt(dc, p.b.Get(dc, pc.fg3), fF, src, kPW - kPad - 4 - TW(fF, src), y, pc.fg3);
        }
    });
    p.dc->SetTransform(base);
    p.glass.W = kPW;
    p.glass.H = p.viewH;
    p.glass.dpr = p.scale;
    Guard(L"glass", [&] { p.glass.Step(p.dc.get(), p.gfx.dc.get(), p.b, dt); });
    hr = p.dc->EndDraw();
    if (hr == D2DERR_RECREATE_TARGET) { PanelRecover(hr); return; }
    double tC = FrameStats::Ms();
    // Pacing comes from the thread timer (60 fps); Present doesn't wait for vsync:
    // on a variable-refresh display (240 Hz) "every Nth frame" gave 15–30 fps.
    hr = p.swap->Present(0, 0);
    if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET) PanelRecover(hr);
    auto& st = g_pnStats;
    st.hero += tB - tA;
    st.content += tC - tB;
    st.present += FrameStats::Ms() - tC;
    st.gradients += g_gradientCount.load() - gr0;
    if (++st.frames == 240) {
        if (g_perfLog)
            LOG(L"panel perf: hero %.2f ms, content %.2f ms, present %.2f ms, gradients %.1f per frame", st.hero / 240, st.content / 240,
                st.present / 240, st.gradients / 240.0);
        st = FrameStats{};
    }
}

// --- Window and thread ----------------------------------------------------------

// A tap on an hour in the forecast: the hero and the cards switch to that hour; the same hour or "Now" goes back.
static void PanelPickHour(float x, float y) {
    auto& p = g_pn;
    if (!In(p.hourlyRect, x, y)) return;
    auto hours = PanelHours(p.data);
    float u = x - p.hourlyRect.left + (float)p.hourScroll;
    int i = (int)std::floor(u / (kHourW + kHourGap));
    if (u < 0 || i < 0 || i >= (int)hours.size() || u - i * (kHourW + kHourGap) > kHourW) return;
    bool back = i == 0 || hours[i].t == p.selHour || !hours[i].full || p.data.demo;
    p.selHour = back ? 0 : hours[i].t;
    p.reapply = true;
}

static LRESULT CALLBACK PanelWndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    auto& p = g_pn;
    switch (msg) {
        case WM_NCCALCSIZE:
            if (wp) return 0;
            break;
        case WM_NCHITTEST:
            return HTCLIENT;
        case WM_PANEL_TOGGLE:
            Guard(L"panel toggle", [&] {
                LOG(L"panel toggle: visible=%d sinceHide=%.0f", (int)p.visible, NowMs() - p.hiddenAt);
                if (p.visible) PanelHide(L"toggle");
                else if (NowMs() - p.hiddenAt > 300) PanelShow();
            });
            return 0;
        case WM_ACTIVATE:
            if (LOWORD(wp) == WA_INACTIVE) {
                if (p.visible && NowMs() - p.shownAt > 400 && !p.keepOpen) PanelHide(L"blur");
            } else {
                p.activated = true;
                SetFocus(h);  // without focus, Esc doesn't arrive as WM_KEYDOWN
            }
            return 0;
        case WM_TIMER:
            if (wp == 2) {
                KillTimer(h, 2);
                Guard(L"panel dev open", [&] { PanelShow(); });
                return 0;
            }
            if (wp == 1) {
                KillTimer(h, 1);
                if (!p.visible) {
                    LOG(L"panel: releasing graphics");
                    PanelReleaseGraphics();
                }
            }
            return 0;
        case WM_KEYDOWN:
            // ↑↓ PgUp PgDn Home End scroll, ←→ hourly forecast, F5 refresh.
            switch (wp) {
                case VK_ESCAPE: PanelHide(L"esc"); break;
                case VK_UP: p.scrollYT -= 60; break;
                case VK_DOWN: p.scrollYT += 60; break;
                case VK_PRIOR: p.scrollYT -= p.viewH * 0.85; break;
                case VK_NEXT: p.scrollYT += p.viewH * 0.85; break;
                case VK_HOME: p.scrollYT = 0; break;
                case VK_END: p.scrollYT = 1e6; break;  // the frame will clamp it
                case VK_LEFT: p.hourScrollT -= 104; break;
                case VK_RIGHT: p.hourScrollT += 104; break;
                case VK_F5:
                    p.refreshT0 = NowMs() / 1000;
                    RequestRefresh(true);
                    break;
            }
            return 0;
        case WM_MOUSEMOVE: {
            p.mx = GET_X_LPARAM(lp) / p.scale;
            p.my = GET_Y_LPARAM(lp) / p.scale;
            if (!p.mouseIn) {
                p.mouseIn = true;
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, h, 0};
                TrackMouseEvent(&tme);
            }
            if (p.dragging) {
                if (std::abs(p.mx - p.dragX0) > 4) p.dragMoved = true;
                p.hourScrollT = p.dragScroll0 - (p.mx - p.dragX0);
                p.hourScroll = p.hourScrollT;
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            p.mouseIn = false;
            p.mx = p.my = -1000;
            return 0;
        case WM_LBUTTONDOWN: {
            float x = GET_X_LPARAM(lp) / p.scale, y = GET_Y_LPARAM(lp) / p.scale + (float)p.scrollY;
            if (In(p.refreshRect, x, y)) {
                p.refreshT0 = NowMs() / 1000;
                RequestRefresh(true);
            } else if (In(p.hourlyRect, x, y)) {
                p.dragging = true;
                p.dragMoved = false;
                p.dragX0 = x;
                p.dragScroll0 = p.hourScrollT;
                SetCapture(h);
            }
            return 0;
        }
        case WM_LBUTTONUP:
            if (p.dragging) {
                p.dragging = false;
                ReleaseCapture();
                if (!p.dragMoved) PanelPickHour(GET_X_LPARAM(lp) / p.scale, GET_Y_LPARAM(lp) / p.scale + (float)p.scrollY);
            }
            p.dragMoved = false;
            return 0;
        case WM_MOUSEWHEEL: {
            if (!(GET_KEYSTATE_WPARAM(wp) & MK_CONTROL)) p.wheelSeen = true;
            POINT pt{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            ScreenToClient(h, &pt);
            float x = pt.x / p.scale, y = pt.y / p.scale + (float)p.scrollY;
            double delta = GET_WHEEL_DELTA_WPARAM(wp) / 120.0;
            if (In(p.hourlyRect, x, y)) p.hourScrollT -= delta * 104;
            else p.scrollYT -= delta * 80;
            return 0;
        }
        case WM_MOUSEHWHEEL: {
            if (!(GET_KEYSTATE_WPARAM(wp) & MK_CONTROL)) p.wheelSeen = true;
            p.hourScrollT += GET_WHEEL_DELTA_WPARAM(wp) / 120.0 * 104;
            return 0;
        }
        case WM_INPUT:
            PanelTouchpadInput(lp);
            break;  // DefWindowProc must see it (raw input cleanup)
        // Some touchpad drivers scroll with scroll bar messages rather than wheel messages.
        case WM_VSCROLL:
            p.wheelSeen = true;
            switch (LOWORD(wp)) {
                case SB_LINEUP: p.scrollYT -= 60; break;
                case SB_LINEDOWN: p.scrollYT += 60; break;
                case SB_PAGEUP: p.scrollYT -= p.viewH * 0.85; break;
                case SB_PAGEDOWN: p.scrollYT += p.viewH * 0.85; break;
                case SB_TOP: p.scrollYT = 0; break;
                case SB_BOTTOM: p.scrollYT = 1e6; break;
            }
            return 0;
        case WM_HSCROLL:
            p.wheelSeen = true;
            switch (LOWORD(wp)) {
                case SB_LINELEFT: p.hourScrollT -= 104; break;
                case SB_LINERIGHT: p.hourScrollT += 104; break;
                case SB_PAGELEFT: p.hourScrollT -= 312; break;
                case SB_PAGERIGHT: p.hourScrollT += 312; break;
            }
            return 0;
        case WM_SETCURSOR: {
            POINT pt;
            GetCursorPos(&pt);
            ScreenToClient(h, &pt);
            float x = pt.x / p.scale, y = pt.y / p.scale + (float)p.scrollY;
            SetCursor(LoadCursorW(nullptr, In(p.refreshRect, x, y) || In(p.hourlyRect, x, y) ? IDC_HAND : IDC_ARROW));
            return TRUE;
        }
        case WM_CLOSE:
            // Alt+F4 just hides; the window is destroyed only on mod unload,
            // otherwise the capsule could no longer open the forecast.
            if (!p.stop) {
                if (p.visible) PanelHide(L"close");
                return 0;
            }
            DestroyWindow(h);
            return 0;
        case WM_DESTROY:
            PanelUnregisterTouchpad();
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

static void PanelThread() {
    auto& p = g_pn;
    HMODULE mod = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCWSTR)&PanelWndProc, &mod);
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = PanelWndProc;
    wc.hInstance = mod;
    wc.lpszClassName = L"SkyglassPanel";
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    if (!RegisterClassExW(&wc)) {
        LOG(L"panel: RegisterClassEx failed %lu", GetLastError());
        return;
    }
    p.hwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOREDIRECTIONBITMAP, wc.lpszClassName, L"Skyglass",
                             WS_POPUP | WS_CAPTION, 0, 0, 420, 860, nullptr, nullptr, mod, nullptr);
    if (!p.hwnd) {
        LOG(L"panel: CreateWindow failed %lu", GetLastError());
        UnregisterClassW(wc.lpszClassName, mod);
        return;
    }
    // Unload started while the window was being created: StopPanelThread didn't know the hwnd.
    if (p.stop) PostMessageW(p.hwnd, WM_CLOSE, 0, 0);
    // Acrylic, rounded corners, no system window animation (we draw the appearance ourselves).
    MARGINS m{-1, -1, -1, -1};
    DwmExtendFrameIntoClientArea(p.hwnd, &m);
    int backdrop = 3;  // DWMSBT_TRANSIENTWINDOW: acrylic
    DwmSetWindowAttribute(p.hwnd, 38 /*DWMWA_SYSTEMBACKDROP_TYPE*/, &backdrop, sizeof(backdrop));
    int corner = 2;  // DWMWCP_ROUND
    DwmSetWindowAttribute(p.hwnd, 33 /*DWMWA_WINDOW_CORNER_PREFERENCE*/, &corner, sizeof(corner));
    BOOL noAnim = TRUE;
    DwmSetWindowAttribute(p.hwnd, DWMWA_TRANSITIONS_FORCEDISABLED, &noAnim, sizeof(noAnim));
    // A high-resolution timer drives 60 frames per second while the panel is open.
    HANDLE frameTimer = CreateWaitableTimerExW(nullptr, nullptr, 0x00000002 /*CREATE_WAITABLE_TIMER_HIGH_RESOLUTION*/, TIMER_ALL_ACCESS);
    if (!frameTimer) frameTimer = CreateWaitableTimerW(nullptr, FALSE, nullptr);
    p.keepOpen = DevFlag(L"keepopen");
    LOG(L"panel thread ready");
    if (DevFlag(L"openpanel")) SetTimer(p.hwnd, 2, 6000, nullptr);
    MSG msg;
    for (;;) {
        if (p.visible) {
            bool quit = false;
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                if (msg.message == WM_QUIT) { quit = true; break; }
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
            if (quit) break;
            double t0 = NowMs();
            if (p.visible) Guard(L"panel frame", [] { PanelFrame(); });
            if (p.visible) {
                double wait = std::max(1.0, 1000.0 / 60 - (NowMs() - t0));
                LARGE_INTEGER due;
                due.QuadPart = -(LONGLONG)(wait * 10000);
                SetWaitableTimer(frameTimer, &due, 0, nullptr, nullptr, FALSE);
                MsgWaitForMultipleObjectsEx(1, &frameTimer, 100, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
            }
        } else {
            BOOL r = GetMessageW(&msg, nullptr, 0, 0);
            if (r <= 0) break;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    if (frameTimer) CloseHandle(frameTimer);
    PanelReleaseGraphics();
    p.hero = SkyScene{};
    p.heroLeaving = SkyScene{};
    // PanelState has no destructor ([[clang::no_destroy]]): free what it holds.
    p.data = WeatherData{};
    p.amb = decltype(p.amb){};
    p.glass = decltype(p.glass){};
    p.hourT = {};
    p.dayLo = {};
    p.dayHi = {};
    p.barA = {};
    p.barB = {};
    p.gfx.formats.clear();
    ClearTextCaches();
    p.hwnd = nullptr;
    UnregisterClassW(wc.lpszClassName, mod);
    LOG(L"panel thread stopped");
}

static void StartPanelThread() {
    g_pn.visible = false;
    g_pn.stop = false;
    g_pn.thread = std::thread(PanelThread);
}

static void StopPanelThread() {
    g_pn.stop = true;
    if (g_pn.hwnd) PostMessageW(g_pn.hwnd, WM_CLOSE, 0, 0);
    if (g_pn.thread.joinable()) g_pn.thread.join();
}


// ============================================================================
// Mod entry points
// ============================================================================

BOOL Wh_ModInit() {
    wchar_t path[MAX_PATH]{};
    if (Wh_GetModStoragePath(path, MAX_PATH)) {
        g_storageDir = path;
        CreateDirectoryW(path, nullptr);
    }
    // Development kill switch: disable.flag in the mod storage folder keeps
    // a broken build from crash-looping Explorer while testing.
    if (!g_storageDir.empty() && GetFileAttributesW((g_storageDir + L"\\disable.flag").c_str()) != INVALID_FILE_ATTRIBUTES) {
        Wh_Log(L"disabled by disable.flag");
        return FALSE;
    }
    LoadSettings();
    g_perfLog = DevFlag(L"perf");
    LOG(L"init %s", WH_MOD_VERSION);
    if (!HookTaskbarSymbols()) {
        LOG(L"taskbar symbols unavailable");
        return FALSE;
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    LOG(L"after init");
    g_unloading = false;
    // The data and panel threads and the display notification start only
    // when the taskbar is found in this process (see InjectorThread).
    StartInjector();
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    LOG(L"settings changed");
    RequestRefresh(true);
    if (HWND tb = FindTaskbarWindow()) {
        RunOnWindowThread(tb, [] {
            Guard(L"settings", [] {
                // Sky on/off or capsule offset changed: the injector re-applies them.
                g_tb.appliedOffset = -1;
                g_tb.seenVersion = ~0u;
                if (g_tb.injected && (bool)g_tb.sky.anchor != CurrentSettings().skyBehindIcons) RemoveInjected();
            });
        });
    }
    g_injectorWake.notify_all();
    // The forecast panel picks up the new data by itself.
}

void Wh_ModBeforeUninit() {
    LOG(L"before uninit");
    g_unloading = true;
    StopInjector();
    WatchDisplayState(false);  // after the injector thread, which registers it
    StopPanelThread();
}

void Wh_ModUninit() {
    StopDataThread();
    // All threads are joined: release the shared Direct2D/DirectWrite objects
    // here, not in DLL destructors (which run under the loader lock).
    ReleaseSharedGraphics();
    LOG(L"uninit");
}
