// ==WindhawkMod==
// @id              pulse-desktop-island
// @name            Пульс · островок для Windows
// @description     Компактная панель музыки, звука, времени и системного управления с гибким оформлением.
// @name:en-US      Pulse · Desktop Island
// @description:en-US Compact media, audio and system controls with customizable appearance.
// @version         0.0.1
// @author          SLIQ
// @github          https://github.com/XEN0N1112
// @include         windhawk.exe
// @compilerOptions -lole32 -loleaut32 -lshcore -ld2d1 -ldwrite -ldwmapi -lgdi32 -luser32 -lshell32 -lruntimeobject -lwindowscodecs -lsetupapi -lpdh -lwinmm -lversion -DWIN32_LEAN_AND_MEAN
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Пульс · островок для Windows

**SLIQ** · [GitHub](https://github.com/XEN0N1112)

> Первая публичная бета 0.0.1. Стабильный Windhawk 1.7.3, сборки x64/x86 проверены на Windows 11; реальные сценарии Windows 10 ещё не прошли полную приёмку. Не запускайте одновременно старый локальный мод Пульс или Dynamic Island.

![Нативный предпросмотр плеера с синтетическими данными](https://raw.githubusercontent.com/XEN0N1112/windhawk-mods/pulse-preview-assets/assets/pulse-0.0.1-player.png)

Пульс — компактная панель для управления музыкой, звуком и системными функциями прямо на рабочем столе.

## Что умеет

- Плеер и часы: обложка, пауза, переключение треков, прогресс и источник воспроизведения.
- Система: доступные показатели CPU, GPU, памяти и сети.
- Управление: микрофон, Wi-Fi, Bluetooth, яркость, режим «Не беспокоить».
- Микшер: громкость отдельных аудиосеансов текущего выхода.
- Устройства: заряд ноутбука и поддерживаемых Bluetooth-устройств.
- Таймер: 5, 15 или 25 минут через контекстное меню.

## Как пользоваться

- Наведение раскрывает панель; колесо мыши или переключатель справа меняет вкладку.
- Щелчок по обложке раскрытого плеера переводит к подтверждённому приложению или вкладке. Если Windows не позволяет однозначно определить вкладку, Пульс не открывает случайную страницу.
- Щелчок по микрофону переключает его без раскрытия.
- Удерживайте левую кнопку на свободной части свёрнутого островка или вверху раскрытого для перемещения. Alt + ЛКМ также поддерживается.
- Нажмите правую кнопку мыши для быстрых настроек, таймера и сброса положения.
- В разделе настроек Windhawk можно выбрать форму, тему, масштаб, положение, модули, анимации и сочетания клавиш. Последняя вкладка может сохраняться при сворачивании.

## Настройка внешнего вида

Сохраните изменения в Windhawk: текущий островок служит живым образцом. В настройках «Профили и производительность» выберите ручной, сбалансированный, минимальный или игровой режим. При возвращении в ручной режим индивидуальные параметры восстанавливаются. Быстрые изменения темы и прозрачности также доступны в контекстном меню.

## Совместимость и ограничения

- Медиаисточник определяется из доступных данных Windows. Если сайт внутри браузера установить не удаётся, отображается браузер.
- Управление радиомодулями, яркостью и зарядом зависит от Windows и драйверов. Недоступные данные не подменяются вымышленными.
- Интерфейс на русском языке. Для системного медиа API необходима Windows 10 версии 1809 или новее. Тестирование на отдельных версиях Windows 10 ещё требуется.
- Не требуется аккаунт музыкального сервиса; синхронизации избранного с сервисами нет.
- Пульс работает с Windhawk как самостоятельный инструмент; не включайте одновременно исходный Dynamic Island и Пульс.

## О проекте

Пульс — переработка [Dynamic Island for Windows](https://github.com/devcode90/Dynamic-Island-for-Windows) версии 1.5.0 от Himanshu (devcode90) и участников исходного проекта. Русский интерфейс, компактное управление, переработанный дизайн, сокращённый набор функций и оптимизации развиваются отдельно.

Лицензия MIT. Исходные авторские права сохранены в коде. Благодарности участникам исходного проекта: sarthakaksh, ciizerr, ChrisSch-dev, thevioletto, DavidRaveloU, Retr0dev-jpg, youraverageguy-123 (см. [перечень вкладов](https://github.com/devcode90/Dynamic-Island-for-Windows#credits)). Логотипы приложений и сервисов принадлежат соответствующим правообладателям; иконки сервисов встроены для визуальной идентификации и не требуют сетевых загрузок при работе.

Пульс использует доступные Windows медиасеансы и ограниченный поиск названий аудиовкладок для определения сервиса. При неоднозначном результате показывает браузер. Открывает только существующую подтверждённую вкладку или приложение по щелчку; не запрашивает аккаунты, не передаёт историю посещений на сервер и не открывает произвольные URL.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Themes:
    - ThemePreset: graphite
      $name: Цветовая тема
      $description: Выберите готовую палитру или собственные цвета.
      $options:
        - obsidian: Обсидиан
        - graphite: Графит
        - slate: Сланец
        - nord: Nord
        - evergreen: Хвойная
        - espresso: Эспрессо
        - plum: Сливовая
        - porcelain: Фарфор (светлая)
        - carbon: Карбон
        - frost: Иней
        - aurora: Аврора
        - custom: Свои цвета
    - PillOpacity: 94
      #! $min: 35
      #! $max: 100
      #! $format: slider
      $name: Непрозрачность островка
      $description: 35–100%. В теме «Графит» при 94% используется автоматический диапазон 88–98%; остальные значения применяются напрямую.
    - TintIntensity: 45
      #! $min: 0
      #! $max: 100
      #! $format: slider
      $name: Интенсивность оттенка
      $description: Интенсивность фонового оттенка, 0–100.
    - BackdropMaterial: none
      #! $showIf: {Animations.Profile: [custom, balanced]}
      $name: Материал фона
      $description: Размытие и акрил требуют включённых эффектов прозрачности Windows.
      $options:
        - none: Сплошной фон
        - blur: Размытие
        - acrylic: Матовый акрил
    - BackdropFillOpacity: 45
      #! $showIf: {Animations.Profile: [custom, balanced], BackdropMaterial: [blur, acrylic]}
      #! $min: 0
      #! $max: 100
      #! $format: slider
      $name: Непрозрачность заливки
      $description: Плотность заливки поверх размытия, 0–100.
    - BackdropTint: 55
      #! $showIf: {Animations.Profile: [custom, balanced], BackdropMaterial: [blur, acrylic]}
      #! $min: 0
      #! $max: 100
      #! $format: slider
      $name: Оттенок акрила
      $description: Сила цветного оттенка, 0–100.
    - MaterialDepth: false
      #! $showIf: {Animations.Profile: [custom, balanced]}
      $name: Объёмное затенение
      $description: Добавляет декоративное затенение материала.
    - DropShadow: false
      #! $showIf: {Animations.Profile: [custom, balanced]}
      $name: Мягкая тень
      $description: Добавляет тень вокруг островка.
    - AccentBloom: 0
      #! $showIf: {Animations.Profile: [custom, balanced]}
      #! $min: 0
      #! $max: 200
      #! $format: slider
      $name: Свечение акцента
      $description: Интенсивность свечения, 0–200.
    - TextScale: 100
      #! $min: 70
      #! $max: 160
      #! $format: slider
      $name: Размер текста
      $description: Масштаб текста, 70–160 процентов.
    - AccentColorMode: system
      $name: Источник акцентного цвета
      $description: Из обложки, из Windows или пользовательский цвет.
      $options:
        - auto: Из обложки
        - system: Цвет Windows
        - custom: Свой цвет
    - CustomAccentHex: '#4cc9f0'
      #! $showIf: {AccentColorMode: custom}
      #! $format: colorRgb
      $name: Свой акцентный цвет
      $description: 'Цвет в формате HEX, например #A3A3AF.'
    - ClockAccentGlow: false
      #! $showIf: {Animations.Profile: [custom, balanced]}
      $name: Свечение часов
      $description: Декоративное свечение панели времени.
    - FontFamily: ''
      #! $format: fontFamily
      $name: Шрифт
      $description: Название установленного шрифта; пустое поле — стандартный.
    - ContourBorderMode: default
      $name: Контур
      $description: Обычный, цвет обложки или без контура.
      $options:
        - default: Обычный
        - auto: Цвет обложки
        - borderless: Без контура
    - ContourBorderHex: '#1E1E22'
      #! $format: colorRgb
      $name: Цвет контура
      $description: Цвет HEX.
    - PillBgColor: '#08080A'
      #! $format: colorRgb
      $name: Цвет фона
      $description: В теме «Свои цвета» задаёт точный цвет; изменение с исходного значения также переопределяет палитру.
    - TextPrimaryColor: '#FFFFFF'
      #! $format: colorRgb
      $name: Основной цвет текста
      $description: В теме «Свои цвета» задаёт точный цвет; изменение с исходного значения также переопределяет палитру.
    - TextSecondaryColor: '#9B9BA5'
      #! $format: colorRgb
      $name: Вспомогательный цвет текста
      $description: В теме «Свои цвета» задаёт точный цвет; изменение с исходного значения также переопределяет палитру.
  $name: Внешний вид и цвета
- Appearance:
    - Position: top-center
      $name: Расположение
      $description: Положение островка на экране.
      $options:
        - top-center: Сверху по центру
        - top-left: Сверху слева
        - top-right: Сверху справа
        - bottom-center: Снизу по центру
        - bottom-left: Снизу слева
        - bottom-right: Снизу справа
    - TargetMonitor: primary
      $name: Монитор
      $description: Основной, выбранный экран или экран под курсором; при отсутствии используется основной.
      $options:
        - primary: Основной
        - '1': Экран 1
        - '2': Экран 2
        - '3': Экран 3
        - '4': Экран 4
        - '5': Экран 5
        - follow: Экран под курсором
    - OffsetX: 0
      $name: Смещение по X
      $description: 'В пикселях: вправо положительное, влево отрицательное.'
    - OffsetY: 8
      $name: Смещение по Y
      $description: 'В пикселях: вниз положительное, вверх отрицательное.'
    - SeparateExpandedOffsetY: false
      $name: Отдельное смещение раскрытого островка
      $description: Позволяет назначить разные вертикальные положения для свёрнутого и раскрытого режима.
    - OffsetYExpanded: 0
      #! $showIf: {SeparateExpandedOffsetY: true}
      $name: Смещение раскрытого островка по Y
      $description: Используется только при включённом отдельном смещении.
    - BorderMergedMode: false
      $name: Примыкание к краю экрана
      $description: Убирает зазор между островком и верхним краем экрана.
    - ShapeStyle: default
      $name: Форма островка
      $description: Капсула, прямоугольник Windows 11 или вырез macOS.
      $options:
        - default: Капсула
        - w11: Windows 11
        - notch: Вырез macOS
    - StripMode: false
      $name: Компактная полоска
      $description: Сворачивает островок в тонкую полоску; раскрывается при наведении.
    - StripSensitivity: medium
      #! $showIf: {StripMode: true}
      $name: Чувствительность полоски
      $description: Расстояние от курсора, при котором полоска раскрывается.
      $options:
        - minimum: Минимальная
        - low: Низкая
        - medium: Средняя
        - high: Высокая
        - maximum: Максимальная
    - ProgressStyle: slim
      #! $showIf: {Animations.Profile: custom}
      $name: Вид полосы воспроизведения
      $description: Волнистые варианты анимируются при воспроизведении.
      $options:
        - slim: Тонкая
        - wavy: Волнистая
        - squiggle: Мягкая волна
        - bar: Широкая
    - SpectrumStyle: bars
      #! $showIf: {Animations.Profile: custom}
      $name: Вид аудиоспектра
      $description: Сложные спектры используют анализ частот системного звука.
      $options:
        - bars: Классические полосы
        - led: Матрица
        - plasma: Плазменная линия
        - orb: Пульсирующая сфера
    - SizeScale: '1.0'
      $name: Масштаб
      $description: Меняет размеры островка и его содержимого.
      $options:
        - '0.8': 0.8×
        - '1.0': 1.0×
        - '1.2': 1.2×
        - '1.5': 1.5×
        - '1.8': 1.8×
        - '2.0': 2.0×
        - '2.5': 2.5×
    - AutoDpiScale: true
      $name: Масштабирование по DPI
      $description: Учитывает масштаб экрана Windows.
  $name: Положение, форма и размер
- Animations:
    - Profile: custom
      $name: Готовый профиль
      $description: 'Ручной режим сохраняет все выбранные параметры. Сбалансированный — 60 FPS и простой спектр; минимальный — 30 FPS без дополнительных эффектов; игровой — то же и автоскрытие в полноэкранном режиме. Ваши индивидуальные параметры не перезаписываются.'
      $options:
        - custom: Ручной (текущие настройки)
        - balanced: Сбалансированный
        - minimal: Минимальный
        - gaming: Игровой
    - TargetFPS: '60'
      #! $showIf: {Profile: custom}
      $name: Частота кадров
      $description: 60 FPS по умолчанию. Выберите 30 FPS для меньшей нагрузки или «Авто» для частоты монитора.
      $options:
        - auto: Авто (частота монитора)
        - '30': 30 FPS (минимальная нагрузка)
        - '60': 60 FPS (экономичный)
        - '90': 90 FPS
        - '120': 120 FPS
        - '144': 144 FPS
        - '165': 165 FPS
        - '240': 240 FPS
        - '360': 360 FPS
        - '500': 500 FPS
    - AnimationStyle: smooth
      $name: Характер движения
      $description: Настраивает плавность и упругость.
      $options:
        - smooth: Плавная
        - default: Сбалансированная
        - bouncy: Упругая
        - snappy: Быстрая
    - AnimationSpeed: normal
      $name: Скорость анимации
      $description: Скорость раскрытия и сворачивания.
      $options:
        - very-slow: Очень медленно (0.5×)
        - slow: Медленно (0.75×)
        - normal: Обычно (1×)
        - fast: Быстро (1.35×)
        - very-fast: Очень быстро (1.65×)
        - ultra-fast: Мгновенно (2×)
    - ExpandedMediaTransitions: false
      #! $showIf: {Profile: custom}
      $name: Переходы между треками
      $description: Анимирует смену содержимого раскрытого плеера.
    - PillCoverSpin: false
      #! $showIf: {Profile: custom}
      $name: Вращение обложки
      $description: Вращает обложку в свёрнутом островке.
  $name: Профили и производительность
- Modules:
    - Media: true
      $name: Музыкальный плеер
      $description: Управление воспроизведением и обложка текущего трека.
    - MediaAutoExpand: false
      $name: Раскрывать при смене трека
      $description: Автоматически раскрывает плеер при смене песни.
    - MediaPillClock: true
      $name: Часы в свёрнутом плеере
      $description: Показывает время рядом с музыкой.
    - Volume: true
      $name: Громкость
      $description: Показывает изменение громкости.
    - Brightness: true
      $name: Яркость
      $description: Показывает изменение яркости встроенного экрана.
    - CapsLock: true
      $name: Индикатор Caps Lock
      $description: Показывает изменение состояния клавиши.
    - Battery: true
      $name: Аккумулятор
      $description: Показывает зарядку и низкий уровень заряда.
    - HardwareMonitorModule: true
      $name: Мониторинг системы
      $description: Добавляет вкладку с загрузкой CPU, GPU, памяти и сети.
    - LiteControls: true
      $name: Быстрое управление
      $description: Wi-Fi, Bluetooth, микрофоны и яркость.
    - LiteMixer: true
      $name: Микшер приложений
      $description: Громкость отдельных аудиосеансов текущего устройства вывода.
    - LiteDevices: true
      $name: Устройства
      $description: Заряд ноутбука и подключённых Bluetooth-устройств, если он доступен.
    - ClockFormat: 24h
      $name: Формат времени
      $description: 12 или 24 часа либо формат Windows.
      $options:
        - system: Формат Windows
        - 12h: 12 часов
        - 24h: 24 часа
    - ShowSeconds: false
      #! $showIf: {Animations.Profile: [custom, balanced]}
      $name: Показывать секунды
      $description: Чаще обновляет часы; выключено для экономии.
    - DateFormat: ''
      $name: Формат даты
      $description: Пустое поле — формат Windows. Допустимы yyyy, MM, dd, MMMM, dddd.
    - DateFirst: false
      $name: Дата над временем
      $description: Меняет местами время и дату.
    - MediaExpandBlocklist: ''
      $name: Не раскрывать автоматически для источников
      $description: Имена источников, для которых не следует автоматически раскрывать плеер, через запятую.
  $name: Модули и часы
- Behavior:
    - AlwaysOnTop: true
      $name: Поверх окон
      $description: Показывает островок над другими окнами.
    - ExpandOnHover: true
      $name: Раскрывать при наведении
      $description: Если выключено, раскрытие по щелчку. Кнопка микрофона не раскрывает островок.
    - InstantHoverDelayMs: 0
      #! $min: 0
      #! $max: 1000
      #! $format: slider
      $name: Задержка раскрытия (мс)
      $description: Предотвращает случайное раскрытие, от 0 до 1000 мс.
    - QuickMic: true
      $name: Быстрое управление микрофоном
      $description: Постоянная кнопка микрофона на компактном островке; наведение не раскрывает его.
    - DragEnabled: true
      $name: Перетаскивание островка
      $description: Удерживайте ЛКМ на свободной части компактного островка или вверху раскрытого. Alt + ЛКМ на раскрытом тоже работает. Положение сохраняется; при примыкании к краю экрана перетаскивание недоступно.
    - AutoHideIdleSeconds: '0'
      $name: Автоскрытие при бездействии
      $description: Скрывает островок после выбранной паузы.
      $options:
        - '-1': Сразу
        - '0': Никогда
        - '5': Через 5 секунд
        - '10': Через 10 секунд
        - '30': Через 30 секунд
        - '60': Через 60 секунд
    - AutoHideFullscreen: true
      $name: Скрывать в полноэкранном режиме
      $description: Не мешает полноэкранным приложениям и играм.
    - UnhideOnHover: true
      $name: Показывать при наведении
      $description: Возвращает скрытый островок при наведении.
    - HiddenApps:
        - ''
      $name: Скрывать в этих приложениях
      $description: Имена exe-файлов приложений, например chrome.exe.
    - RememberLastTab: true
      $name: Запоминать последнюю вкладку
      $description: Включено — оставляет выбранную вкладку при повторном наведении в текущем сеансе. Выключено — открывает первую.
  $name: Поведение и видимость
- Indicators:
    - PrivacyDots: true
      $name: Индикаторы приватности
      $description: Показывает использование микрофона и камеры.
    - PrivacyDotsMic: true
      $name: Индикатор микрофона
      $description: Показывает активность микрофона.
    - PrivacyDotsMicHex: '#FF9500'
      #! $format: colorRgb
      $name: Цвет точки микрофона
      $description: Цвет HEX.
    - PrivacyDotsCam: true
      $name: Индикатор камеры
      $description: Показывает активность камеры.
    - PrivacyDotsCamHex: '#34C759'
      #! $format: colorRgb
      $name: Цвет точки камеры
      $description: Цвет HEX.
    - MicMutedDotMode: in_use
      $name: Индикатор отключённого микрофона
      $description: Определяет, когда показывать красную точку.
      $options:
        - in_use: Только при использовании микрофона
        - always: Всегда при отключении
        - never: Никогда
  $name: Индикаторы приватности
- Shortcuts:
    - HideShowHotkeyEnabled: false
      $name: Горячая клавиша показа и скрытия
      $description: Включает переключение видимости островка.
    - HideShowModifiers: ctrl_alt
      #! $showIf: {HideShowHotkeyEnabled: true}
      $name: Модификаторы показа и скрытия
      $description: Сочетание клавиш с выбранной клавишей ниже.
      $options:
        - ctrl_alt: Ctrl + Alt
        - ctrl_shift: Ctrl + Shift
        - alt_shift: Alt + Shift
        - win_alt: Win + Alt
        - ctrl_alt_shift: Ctrl + Alt + Shift
    - HideShowKey: D
      #! $showIf: {HideShowHotkeyEnabled: true}
      $name: Клавиша показа и скрытия
      $description: A–Z, 0–9, Space или F1–F12; по умолчанию D.
    - MicMuteModifiers: ctrl_alt
      $name: Модификаторы микрофона
      $description: Сочетание клавиш с выбранной клавишей ниже.
      $options:
        - ctrl_alt: Ctrl + Alt
        - ctrl_shift: Ctrl + Shift
        - alt_shift: Alt + Shift
        - win_alt: Win + Alt
        - ctrl_alt_shift: Ctrl + Alt + Shift
    - MicMuteKey: ''
      $name: Клавиша отключения микрофона
      $description: A–Z или 0–9; пустое поле отключает сочетание. Windows сохраняет состояние микрофона.
  $name: Горячие клавиши
*/
// ==/WindhawkModSettings==

/*
MIT License

Copyright (c) 2026 devcode90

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

Original project: https://github.com/devcode90/Dynamic-Island-for-Windows
Modified version maintained by SLIQ (https://github.com/XEN0N1112).
*/

#define NOMINMAX
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif

#include <windows.h>
#include <winioctl.h>
#include <unknwn.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <ole2.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <sddl.h>
#include <setupapi.h>
#include <devpropdef.h>
#include <dbt.h>
#include <d2d1.h>
#include <dwrite.h>
#include <wincodec.h>
#include <shcore.h>
#include <windowsx.h>
#include <audioclient.h>
#include <audiopolicy.h>
#include <endpointvolume.h>
#include <mmdeviceapi.h>
#include <mmreg.h>
#include <mmsystem.h>
#include <objbase.h>
#include <wrl/client.h>
#include <uiautomation.h>
#include <wlanapi.h>
#include <pdh.h>
#include <pdhmsg.h>
#include <tlhelp32.h>
#include <appmodel.h>
#include <propsys.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cwchar>
#include <cstring>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <thread>
#include <unordered_map>
#include <utility>
#include <vector>
#include <deque>
#include <set>
#include <climits>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <condition_variable>
#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Networking.Connectivity.h>
#include <winrt/Windows.ApplicationModel.Store.Preview.InstallControl.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.ApplicationModel.h>
#include <winrt/Windows.UI.Notifications.h>
#include <winrt/Windows.UI.Notifications.Management.h>
#include <winrt/Windows.Devices.Enumeration.h>
#include <winrt/Windows.Devices.Radios.h>
#include <winrt/Windows.Devices.Bluetooth.h>
#include <winrt/Windows.Devices.Bluetooth.Advertisement.h>
#include <winrt/Windows.Devices.Bluetooth.GenericAttributeProfile.h>

using Microsoft::WRL::ComPtr;
using namespace std::chrono_literals;


namespace {

constexpr wchar_t kWindowClass[] = L"Windhawk.DynamicIslandForWindows";
constexpr UINT WM_APP_LAYOUT_CHANGED = WM_APP + 0x442;
constexpr UINT WM_APP_NEW_EVENT = WM_APP + 0x443;
// RegisterHotKey cannot associate a hot key with a window created by another
// thread, and the same applies to tearing one down. LoadSettings runs on
// Windhawk's settings thread while the overlay window belongs to the render
// thread, so hotkey and backdrop changes are posted across and applied there.
constexpr UINT WM_APP_APPLY_HOTKEY = WM_APP + 0x447;
constexpr UINT WM_APP_APPLY_BACKDROP = WM_APP + 0x448;
constexpr int ID_HIDE_SHOW_HOTKEY = 1;
constexpr int ID_MIC_MUTE_HOTKEY = 4;
constexpr float kRenderPadX = 28.0f;
constexpr float kRenderPadY = 22.0f;

struct VolumePointer {
    float start = 0.f, end = 0.f, centerY = 0.f, halfHeight = 0.f;
    constexpr bool Hit(float x, float y) const {
        return end > start && x >= start-6.f && x <= end+6.f &&
               y >= centerY-halfHeight && y <= centerY+halfHeight;
    }
    constexpr float Fraction(float x) const {
        return end > start ? std::clamp((x-start)/(end-start),0.f,1.f) : 0.f;
    }
};
static constexpr bool KeepAudioPanelOpen(bool playerHeld, bool mixerHeld) {
    return playerHeld || mixerHeld;
}
static constexpr bool VolumeFlyoutVisible(bool active, double expires, double now, bool held) {
    return active && (held || now < expires);
}
static constexpr bool ShouldShowPlayer(bool playing, bool paused, bool hasTrack) {
    return playing || (paused && hasTrack);
}

// Layout for the expanded media dashboard. DrawMedia paints every element at an
// offset from the content rect it is handed, and OverlayWndProc hit-tests in
// that same content space (see MediaContentFromClient), so both sides read the
// constants below and cannot drift apart.
namespace MediaLayout {
    constexpr float kExpandedWidth = 380.0f;
    constexpr float kExpandedHeight = 184.0f;
    constexpr float kWaveShiftLeft = 8.f;
    // Paint and hit-test use the same content-space layout.
    constexpr float kVolumeY = 148.f;
    constexpr float kVolumeGroupWidth = 107.f;
    constexpr float kVolumeRight = 24.f;
    constexpr float kVolumeMinWidth = kExpandedWidth - 2.f;
    constexpr float kVolumeHalfHeight = 16.f;
    constexpr float kVolumeButtonHit = 10.f;
    constexpr int kMuteHit = 2, kTrackHit = 4;
    struct VolumeLayout {
        float mute, trackStart, trackEnd, y;
    };
    constexpr VolumeLayout MakeVolumeLayout(float width) {
        const float left = width - kVolumeRight - kVolumeGroupWidth;
        return {left + 10.f, left + 26.f, width - kVolumeRight, kVolumeY};
    }
    constexpr bool VolumeFits(float width, float height) {
        return width >= kVolumeMinWidth && height >= kVolumeY + kVolumeHalfHeight;
    }
    constexpr int VolumeRegion(float x, float y, float width, float height) {
        const auto v = MakeVolumeLayout(width);
        if (!VolumeFits(width, height) || y < v.y - kVolumeHalfHeight ||
            y > v.y + kVolumeHalfHeight) return 0;
        if (x >= v.mute - kVolumeButtonHit && x <= v.mute + kVolumeButtonHit) return kMuteHit;
        return x >= v.trackStart - 3.f && x <= v.trackEnd + 3.f ? kTrackHit : 0;
    }
    static_assert(MakeVolumeLayout(380.f).trackEnd - MakeVolumeLayout(380.f).trackStart == 81.f);
    static_assert(VolumeRegion(259.f, 148.f, 380.f, 184.f) == kMuteHit);
    static_assert(VolumeRegion(275.f, 148.f, 380.f, 184.f) == kTrackHit);
    static_assert(VolumeRegion(356.f, 148.f, 380.f, 184.f) == kTrackHit);
    static_assert(VolumeRegion(363.f, 148.f, 380.f, 184.f) == 0);
    static_assert(VolumeRegion(230.f, 148.f, 380.f, 184.f) == 0);
    static_assert(VolumeRegion(300.f, 148.f, 360.f, 184.f) == 0);
    struct PlaybackMarkLayout {
        float x, right;
        bool fits;
    };
    constexpr PlaybackMarkLayout PlaybackMarkBetween(float artRight, float waveLeft) {
        constexpr float reservedHalfWidth = 6.f, minClearance = 4.f;
        const float x = (artRight + waveLeft) * .5f;
        const bool fits = waveLeft - artRight >= 2.f * (reservedHalfWidth + minClearance);
        return {x, fits ? x + reservedHalfWidth : artRight, fits};
    }
    static_assert(PlaybackMarkBetween(36.f, 84.f).x == 60.f);
    static_assert(PlaybackMarkBetween(36.f, 56.f).fits);
    static_assert(!PlaybackMarkBetween(36.f, 55.f).fits);
    constexpr float kTransportCenterBias = -22.0f;

    // Extra width added on the right of the expanded media tab when "Lyrics in the
    // media tab" is on. The normal 380px player is left untouched.

    constexpr float kScrubberY = 114.0f;
    constexpr float kScrubMargin = 24.0f;
    constexpr float kScrubBarLeftInset = 48.0f;
    constexpr float kScrubBarRightInset = 48.0f;

    constexpr float kScrubHitHalfHeight = 14.0f;
    constexpr float kScrubHitPadX = 6.0f;

    // Distance from the content rect's left/right edge to each end of the
    // scrubber bar. Used by the content-space hit test so the bar's clickable
    // span follows the actual pill width instead of assuming 380px.
    constexpr float kScrubInsetLeft = kScrubMargin + kScrubBarLeftInset;
    constexpr float kScrubInsetRight = kScrubMargin + kScrubBarRightInset;

    // Transport controls exactly as DrawMedia paints them: y is measured down
    // from the content rect's top edge, x as an offset from the content rect's
    // horizontal center. The hit test derives its boxes from these same values.
    constexpr float kControlsY = 148.0f;
    constexpr float kControlSpacing = 51.0f;
    constexpr float kNavButtonRadius = 15.0f;
    constexpr float kPlayButtonRadius = 21.0f;
    // Extra slack around each button so the round targets are comfortable to
    // hit. Kept small enough that prev/next never overlap play/pause:
    // prev spans -86..-42, play spans -28..+28.
    constexpr float kControlHitPad = 6.0f;

    // Expanded-layout album art, as drawn by DrawMedia.
    constexpr float kArtInsetX = 24.0f;
    constexpr float kArtInsetY = 20.0f;
    constexpr float kArtSize = 64.0f;

    // The expanded dashboard is faded in by DrawMedia via
    // expandedAlpha = clamp((contentHeight - 60) / 60), so anything at or below
    // this height is still the collapsed pill and must not be hit-tested.
    constexpr float kExpandedMinHeight = 60.0f;

    // ── Source dock ──────────────────────────────────────────────────────────
    // Widest layout is 3 slots = 86px, so it ends at x=106, clear of the prev
    // button (~110). Draw code and hit test both read these.
    constexpr float kDockLeft = 15.0f;
    constexpr float kDockHeight = 30.0f;
    constexpr float kDockSlot = 26.0f;
    constexpr float kDockGap = 2.0f;
    constexpr float kDockPad = 2.0f;
    constexpr float kDockIcon = 16.0f;
    constexpr float kDockHitMin = 28.0f;
    constexpr int kDockMaxSlots = 2;            // 2 sources, or active source + "+N"
    constexpr double kDockSlideSec = 0.30;

    // Source-switch animation
    constexpr float kSwitchShift = 14.0f;
    constexpr double kSwitchOutSec = 0.17;
    constexpr double kSwitchInSec = 0.24;
    constexpr double kSwitchHoldTimeoutSec = 1.5;

    constexpr float DockWidth(int slots) {
        return slots <= 0 ? 0.0f
                          : kDockPad * 2.0f + slots * kDockSlot + (slots - 1) * kDockGap;
    }
    constexpr float DockSlotLeft(int slot) {
        return kDockLeft + kDockPad + slot * (kDockSlot + kDockGap);
    }
}

// Render and hit-test layout for the collapsed clock and privacy controls.
namespace IdleStripLayout {
    constexpr float kPadX = 14.0f;         // inner padding at each end

    // Room reserved on the right for the mic/camera dot. DrawPrivacyDots anchors
    // it at rect.right - 20 with a 4px radius, so 18px clears it without letting
    // the text slide under it. Previously this was stolen from the text box while
    // the pill stayed 96px, so the clock just re-centred into a narrower slot.
    constexpr float kPrivacyReserve = 30.0f;

    constexpr float kHeight = 36.0f;

    // The stadium cap is kHeight/2 at each end, so anything below ~2x the height
    // stops reading as a pill. The ceiling keeps a long localized string from
    // turning the island into a bar.
    constexpr float kMinWidth = 72.0f;
    constexpr float kMaxWidth = 280.0f;

    // Measured widths are rounded up to this so sub-pixel text metrics can't
    // resize the layered window every frame.
    constexpr float kWidthQuantum = 2.0f;
}

// Layout for the collapsed media pill when the optional clock is shown. A clock
// section is added on the LEFT of the normal pill: [clock | divider] then the
// usual cover ... spectrum. MeasureMediaPill (sizer) and DrawMedia (painter)
// both read these so they cannot drift apart. With the option off the section
// is 0 wide and the pill is exactly the old 150px.
namespace MediaPillLayout {
    constexpr float kBaseWidth = 150.0f;    // same as ActivityForKind's Media width
    constexpr float kClockPadLeft = 14.0f;  // left edge -> clock text
    constexpr float kSlotGap = 9.0f;        // clock text -> divider
    constexpr float kDividerWidth = 1.0f;
    constexpr float kDividerInsetY = 10.0f;
    constexpr float kWidthQuantum = 2.0f;
}

// ── Media dashboard hit-test geometry ────────────────────────────────────────
// DrawMedia publishes the exact content-space rect it painted into, together
// with the scale that maps content px to client px. OverlayWndProc converts
// mouse positions through this instead of assuming the pill is centered in the
// client area, which it is not when the notch / border-merged offset, the hover
// scale, or a split (two-pill) layout is in play. Keeping one published source
// of truth is what stops the drawn buttons and their hit boxes from drifting
// apart -- the drift that made prev/next clicks fall through to "open the app".
// The fields are guarded by a seqlock rather than read independently: the render
// thread rewrites them every frame, and during the expand animation the content
// height sweeps ~36 -> 184px, so a reader that caught half of one frame and half
// of the next could misplace a hit box for a click. g_mediaHitSeq is odd while a
// write is in progress; readers retry until they see the same even value twice.
// The payload stays in relaxed atomics so there is no formal data race; the
// seqlock counter is what provides consistency *across* the fields.
std::atomic<unsigned> g_mediaHitSeq{0};
std::atomic<float> g_mediaHitLeft{0.0f};
std::atomic<float> g_mediaHitTop{0.0f};
std::atomic<float> g_mediaHitRight{0.0f};
std::atomic<float> g_mediaHitBottom{0.0f};
std::atomic<float> g_mediaHitScale{1.0f};
std::atomic<unsigned long long> g_mediaHitStamp{0};

struct MediaContentPoint {
    bool valid = false;
    float x = 0.0f;        // relative to the content rect's left edge
    float y = 0.0f;        // relative to the content rect's top edge
    float width = 0.0f;    // content rect width
    float height = 0.0f;   // content rect height
};

// The conversion and hit-test helpers live further down, just after Clamp().

// Strip mode: the island rests as a thin strip and opens on hover.
namespace StripModeLayout {
    constexpr float kWidth = 64.0f;          // content px, multiplied by sizeScale
    constexpr float kHeight = 5.0f;
    constexpr float kHoverPadX = 24.0f;      // hover zone at Medium sensitivity: a 5px strip is hard to hit
    constexpr float kHoverPadY = 14.0f;

    // Multiplier on the Medium hover zone for each sensitivity level
    // (0 = Minimum, 1 = Low, 2 = Medium, 3 = High, 4 = Maximum).
    constexpr float HoverPadScale(int level) {
        return level <= 0 ? 0.0f
             : level == 1 ? 0.4f
             : level == 2 ? 1.0f
             : level == 3 ? 2.2f
                          : 4.0f;
    }
    constexpr float kContentFadeStart = 10.0f;  // content is invisible below this height
    constexpr float kContentFadeSpan = 22.0f;   // and fully visible above start + span
}

enum class IslandKind {
    Idle,
    Media,

    Volume,
    Brightness,
    BatteryLow,
    CapsLock,
    Device,

    Timer,

    MicMute,    // "Microphone On / Off" pill
    Split,


};

enum class BluetoothDeviceCategory {
    Headphones,
    Speaker,
    Mouse,
    Keyboard,
    Phone,
    Generic,
};

enum class Position {
    TopCenter,
    TopLeft,
    TopRight,
    BottomCenter,
    BottomLeft,
    BottomRight,
};

// Anything anchored to the bottom edge shares the same vertical placement and
// cannot use the top-edge macOS notch shape.
constexpr bool IsBottomPosition(Position position) {
    return position == Position::BottomCenter ||
           position == Position::BottomLeft ||
           position == Position::BottomRight;
}

enum class AccentMode {
    Auto,
    System,
    Custom,
};

enum class AnimationStyle {
    Smooth,
    Default,
    Bouncy,
    Snappy,
};

enum class ProgressStyle {
    Slim,
    Wavy,
    Squiggle,
    Bar,
};

enum class SpectrumStyle {
    Bars,
    Orb,
    Plasma,
    Led,
};

constexpr int kSpectrumBands = 24;  // log-spaced bands from SpectrumAnalyzer, stored in SharedState::bands


// Curated palettes. These replace the original four (OLED Black, Fluent,
// Midnight Blue, Deep Purple), which were built for a material that painted a
// glass highlight along every edge. With the edge lighting gone, a palette has
// to carry the whole look on flat fills, so each of these is tuned for
// separation by value alone -- and one is light, which the old set had none of.
//
// Order is load-bearing: it is persisted as an integer index, so append new
// entries at the end rather than inserting. Custom must stay last.
enum class ThemePreset {
    Obsidian,
    Graphite,
    Slate,
    Nord,
    Evergreen,
    Espresso,
    Plum,
    Porcelain,
    Carbon,
    Frost,
    Aurora,
    Custom,
};

// One table drives the settings dropdown, the right-click menu labels and the
// resolved colors. It used to be three separate lists, which is how the menu
// ended up carrying special cases for palette indexes that no longer matched.
//
// Secondary text is held at roughly 4.5:1 against its own background in every
// row, because no edge highlight is left to help muted labels separate from the
// surface behind them.
struct ThemePalette {
    const wchar_t* id;      // value stored in Themes.ThemePreset
    const wchar_t* label;   // right-click menu label
    const wchar_t* bg;
    const wchar_t* fg;
    const wchar_t* sec;
    const wchar_t* border;
};

static constexpr ThemePalette kThemePalettes[] = {
    {L"obsidian",  L"Обсидиан", L"#08080A", L"#FFFFFF", L"#9B9BA5", L"#1E1E22"},
    {L"graphite",  L"Графит",           L"#1C1C1E", L"#FFFFFF", L"#A8A8AE", L"#323236"},
    {L"slate",     L"Сланец",              L"#111721", L"#E9EEF6", L"#92A2B8", L"#232C3A"},
    {L"nord",      L"Nord",               L"#2E3440", L"#ECEFF4", L"#A7B0C0", L"#3B4252"},
    {L"evergreen", L"Хвойная",          L"#0C1512", L"#E4F1EA", L"#8CAE9D", L"#1A2A23"},
    {L"espresso",  L"Эспрессо",           L"#1A1512", L"#F6EEE7", L"#B7A395", L"#2E2420"},
    {L"plum",      L"Сливовая",               L"#16111C", L"#F1EAF6", L"#AC9BB9", L"#281F33"},
    {L"porcelain", L"Фарфор (светлая)",  L"#F5F6F8", L"#14161A", L"#5B6270", L"#D8DBE1"},
    {L"carbon", L"Карбон", L"#101113", L"#F3F4F6", L"#A0A5B0", L"#383B42"},
    {L"frost", L"Иней", L"#202B36", L"#F0F6FF", L"#B3C4D8", L"#43566A"},
    {L"aurora", L"Аврора", L"#161D22", L"#F0F8F5", L"#9CB8B2", L"#355049"},
};

// Custom sits one past the last real palette. Derived, so adding a palette
// cannot leave a stale literal behind.
static constexpr int kCustomThemeIndex = static_cast<int>(ARRAYSIZE(kThemePalettes));

// Persisted under a new key. Retiring the original palettes renumbered these
// integers, and reusing "ColorTheme" would have silently reinterpreted a saved
// 4 (previously Custom) as the palette that now sits at index 4.
static constexpr const wchar_t* kThemeValueName = L"ColorThemeV3";
static constexpr const wchar_t* kLegacyThemeValueName = L"ColorTheme";

// Base menu command id for the theme submenu; entries occupy
// [kThemeMenuIdBase, kThemeMenuIdBase + kCustomThemeIndex].
static constexpr UINT kThemeMenuIdBase = 20;

// Maps a preset id to its palette index, accepting the retired ids too: a
// user's stored setting keeps its old string after the option disappears from
// the dropdown, so each legacy id is pointed at the new palette closest to it.
inline int ThemeIndexFromId(std::wstring_view id) {
    auto iequals = [](std::wstring_view a, std::wstring_view b) {
        if (a.size() != b.size()) return false;
        for (size_t i = 0; i < a.size(); ++i) {
            if (towlower(a[i]) != towlower(b[i])) return false;
        }
        return true;
    };

    for (int i = 0; i < kCustomThemeIndex; ++i) {
        if (iequals(id, kThemePalettes[i].id)) return i;
    }
    if (iequals(id, L"custom")) return kCustomThemeIndex;

    if (iequals(id, L"oled-black")) return 0;     // -> Obsidian
    if (iequals(id, L"fluent") ||
        iequals(id, L"mica") ||
        iequals(id, L"dark-gray")) return 1;      // -> Graphite
    if (iequals(id, L"midnight-blue")) return 2;  // -> Slate
    if (iequals(id, L"deep-purple")) return 6;    // -> Plum
    return -1;
}

// Real Windows blur / acrylic painted behind the island (#59).
enum class BackdropMaterial {
    None,
    Blur,
    Acrylic,
};

enum class ContourBorderMode {
    Default,
    Auto,
    Borderless,
};

struct Settings {
    Position position = Position::TopCenter;
    int targetMonitor = 0;
    int offsetX = 0;
    int offsetY = 0;
    bool separateExpandedOffsetY = false;  // #83
    int offsetYExpanded = 0;               // #83
    float sizeScale = 1.0f;
    float baseSizeScale = 1.0f;
    std::wstring fontFamily;
    AccentMode accentMode = AccentMode::Auto;
    D2D1_COLOR_F customAccent = D2D1::ColorF(0x4cc9f0);
    int targetFps = 0; // 0 = Auto
    AnimationStyle animationStyle = AnimationStyle::Default;
    ProgressStyle progressStyle = ProgressStyle::Slim;
    SpectrumStyle spectrumStyle = SpectrumStyle::Bars;
    bool expandedMediaAnim = false;   // hover player: text/cover flip/controls transitions
    bool pillCoverAnim = false;      // collapsed pill: cover spin/drop
    float animationSpeed = 1.0f;
    bool media = true;
    bool mediaAutoExpand = false;

    bool battery = true;
    bool volume = true;
    bool brightness = true;
    bool privacyDots = true;
    bool privacyDotsMic = true;
    bool privacyDotsCam = true;
    bool privacyDotsPulse = true;
    // Modules.CapsLock -- fixes windhawk-mods#4352, which asked for a way to turn
    // the Caps Lock / Num Lock indicator off.
    //
    // Enforced in three places, because any one of them alone leaks:
    //   ChooseActivities        - the pill is never selected for display
    //   WM_APP_CAPSLOCK handler - no state is recorded, no nudge is triggered
    //   CapsLockHookWanted      - WH_KEYBOARD_LL is not installed at all
    // The activity gate is the one that actually hides the pill; the others stop
    // the work leading up to it.
    bool capsLock = true;
    bool hideShowHotkeyEnabled = false;
    UINT hideShowModifiers = MOD_CONTROL | MOD_ALT | MOD_NOREPEAT;
    UINT hideShowVk = 'D';

    // Mic mute hotkey (0 = no hotkey) and the red "muted" reminder dot.
    UINT micMuteModifiers = MOD_CONTROL | MOD_ALT | MOD_NOREPEAT;
    UINT micMuteVk = 0;
    int micMutedDotMode = 1;  // 0 never, 1 only while an app uses the mic, 2 always while muted


    D2D1_COLOR_F privacyDotsMicHex = D2D1::ColorF(1.0f, 0.584f, 0.0f, 1.0f); // #FF9500
    D2D1_COLOR_F privacyDotsCamHex = D2D1::ColorF(0.133f, 0.776f, 0.239f, 1.0f); // #10B981
    float tintOpacity = 0.72f;
    float pillOpacity = 0.96f;
    bool graphiteAutoOpacity = false;


    int autoHideIdleSeconds = 0;
    bool autoHideFullscreen = true;
    bool borderMergedMode = false;
    bool unhideOnHover = true;
    bool alwaysOnTop = true;
    bool expandOnHover = true;
    bool rememberLastTab = true;
    bool quickMic = true;
    bool dragEnabled = true;
    int hoverDelayMs = 180;
    bool autoDpiScale = true;
    bool w11Style = false;
    bool notchStyle = false;
    bool stripMode = false;  // thin resting strip, opens on hover (independent of the shape)
    int stripSensitivity = 2;  // 0 = Minimum, 1 = Low, 2 = Medium, 3 = High, 4 = Maximum
    // Color customization
    ThemePreset themePreset = ThemePreset::Obsidian;
    D2D1_COLOR_F pillBgColor = D2D1::ColorF(0.031f, 0.031f, 0.039f, 1.0f); // #08080A
    D2D1_COLOR_F textPrimaryColor = D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f); // #FFFFFF
    D2D1_COLOR_F textSecondaryColor = D2D1::ColorF(0.608f, 0.608f, 0.647f, 1.0f); // #9B9BA5
    ContourBorderMode contourBorderMode = ContourBorderMode::Default;
    bool contourBorderEnabled = true;
    D2D1_COLOR_F contourBorderColor = D2D1::ColorF(0.200f, 0.200f, 0.220f, 1.0f); // #333338
    bool clockAccentGlow = true;
    bool hardwareMonitorModule = true;
    bool liteControls = true, liteMixer = true, liteDevices = true;


    // ── Premium material / redesign ──────────────────────────────────────────
    bool materialDepth = true;      // downward depth shading + accent bloom
    bool dropShadow = true;         // soft shadow under the island
    float accentBloom = 1.0f;       // 0..2 multiplier on the accent wash
    float textScale = 1.0f;         // independent typography scale (#41)
    BackdropMaterial backdropMaterial = BackdropMaterial::None;  // #59
    float backdropTint = 0.55f;     // acrylic tint strength, 0..1
    float backdropFillAlpha = 0.45f;  // how opaque the pill's own fill stays

    // ── Clock / date presentation (#61) ──────────────────────────────────────
    bool showSeconds = false;
    bool use24HourClock = false;    // false = follow system locale
    bool clockFollowSystem = true;
    std::wstring dateFormat;        // empty = locale default
    bool mediaPillClock = false;    // show the clock inside the collapsed media pill
    bool dateFirst = false;

    // ── Localization (#35) ───────────────────────────────────────────────────

    // ── Media auto-expand exclusions (#62) ───────────────────────────────────
    std::vector<std::wstring> mediaExpandBlocklist;

};

struct BitmapPixels {
    std::vector<uint8_t> bgra;
    UINT width = 0;
    UINT height = 0;
    uint64_t generation = 0;
    D2D1_COLOR_F sampledAccent = D2D1::ColorF(0x4cc9f0);
};

// Immutable, shared pixel data. Copying one is a refcount bump, so copying
// SharedState every frame no longer copies album art / icons.
// Null-safe: operator-> on an empty ref points at a static empty BitmapPixels.
class PixelsRef {
   public:
    PixelsRef() = default;
    explicit PixelsRef(BitmapPixels&& p)
        : p_(std::make_shared<const BitmapPixels>(std::move(p))) {}

    explicit operator bool() const { return p_ && !p_->bgra.empty(); }
    const BitmapPixels* operator->() const { return p_ ? p_.get() : &Empty(); }
    const BitmapPixels& operator*() const { return *operator->(); }

   private:
    static const BitmapPixels& Empty() {
        static const BitmapPixels e{};
        return e;
    }
    std::shared_ptr<const BitmapPixels> p_;
};

// PULSE_MEDIA_HELPERS_BEGIN
static constexpr int FocusCandidateRank(bool sameSource, bool matchesTrack, bool strongEvidence) {
    return sameSource && matchesTrack ? (strongEvidence ? 2 : 1) : 0;
}
static constexpr bool CanChooseFocusTarget(int bestCount, int) { return bestCount == 1; }
static constexpr bool KeepPreviousArtwork(bool sameSource, bool hasCover, double now, double deadline) {
    return sameSource && hasCover && now < deadline;
}
static constexpr bool ShowBrandPlaceholder(bool pending, bool hasCover) {
    return !pending && !hasCover;
}
// PULSE_MEDIA_HELPERS_END

struct MediaSnapshot {
    bool available = false;
    bool playing = false;
    bool artPending = false;
    bool sourceSessionUnique = false;
    bool previousEnabled = false;
    bool nextEnabled = false;
    std::wstring title;
    std::wstring artist;
    std::wstring albumTitle;
    std::wstring sourceAppUserModelId;
    std::wstring sourceName;
    std::wstring sourceBadge;
    PixelsRef art;
    PixelsRef sourceIcon;
    uint64_t artGeneration = 0;
    uint64_t sourceIconGeneration = 0;
    double artChangedAt = 0.0;
    double titleChangedAt = 0.0;
    int64_t reportedPosition = -1;
    int64_t timelineStamp = 0;
    int64_t positionTicks = 0;
    int64_t endTicks = 0;
    int64_t lastUpdatedTicks = 0;
};

// One SMTC media session the dock can switch to.
struct MediaSourceInfo {
    std::wstring aumid;
    std::wstring name;
    std::wstring badge;
    bool playing = false;
    PixelsRef icon;
};

struct BatterySnapshot {
    bool active = false;
    bool low = false;
    bool charging = false;
    int percent = 100;
    DWORD secondsRemaining = BATTERY_LIFE_UNKNOWN;
    double expiresAt = 0.0;
};

struct VolumeSnapshot {
    bool active = false;
    int percent = 0;
    bool muted = false;
    double expiresAt = 0.0;
    float displayPercent = 0.0f;  // animated bar level, set only on the render loop's snapshot copy
};

struct BrightnessSnapshot {
    bool active = false;
    int percent = 0;
    double expiresAt = 0.0;
};

struct CapsLockSnapshot {
    bool active = false;
    bool capsOn = false;
    bool numOn = false;
    bool isNumEvent = false;
    double expiresAt = 0.0;
};

struct TimerSnapshot {
    bool running = false;
    bool justFinished = false;
    int totalSeconds = 0;
    double endsAt = 0.;
    double finishedExpiresAt = 0.;
    constexpr bool Visible(double now) const {
        return running || (justFinished && now < finishedExpiresAt);
    }
    constexpr bool Complete(double now) {
        if (!running || now < endsAt) return false;
        running = false;
        justFinished = true;
        finishedExpiresAt = now + 5.0;
        return true;
    }
    int SecondsLeft(double now) const {
        return running ? static_cast<int>(std::ceil(std::max(0., endsAt-now))) : 0;
    }
};
static_assert([] {
    TimerSnapshot t{true,false,300,310.};
    return t.Visible(0.) && !t.Complete(309.9) && t.Complete(310.) &&
        !t.Complete(311.) && t.Visible(314.9) && !t.Visible(315.);
}());

enum class DeviceEventType {
    Connected,
    Disconnected,
};

struct DeviceSnapshot {
    bool active = false;
    DeviceEventType eventType = DeviceEventType::Connected;
    std::wstring deviceName;  // e.g. "USB Drive" or "Bluetooth-устройство"
    bool isBluetoothLike = false;
    double expiresAt = 0.0;
};

struct SystemSnapshot {
    int volumePercent = 0;
    bool volumeMuted = false;
    int cpuPercent = 0;
    int memoryPercent = 0;
    float memoryUsedGB = 0.0f;
    float memoryTotalGB = 0.0f;
    int diskFreePercent = 0;
    int diskActivityPercent = -1;
    int gpuPercent = -1;
    float netUpMbps = 0.0f;
    float netDownMbps = 0.0f;
    bool charging = false;
    bool micActive = false;      // orange dot: microphone in use
    bool cameraActive = false;   // green dot: camera in use
    std::wstring foregroundTitle;
    std::wstring micApp;
    std::wstring cameraApp;
};

struct Activity {
    IslandKind kind = IslandKind::Idle;
    float width = 120.0f;
    float height = 36.0f;
};
namespace LitePower {
    constexpr DWORD kNearHoverWaitMs=12,kStillWaitMs=32,kStripWaitMs=50;
    constexpr double kPassiveMinFrameMs=1000.0/30.0;
    constexpr bool ShowsMediaWaveform(const Activity& a,float scale,bool playerPage,bool pageTransition){
        return a.kind==IslandKind::Media&&a.width>1.f&&a.height>1.f&&
               (a.height<MediaLayout::kExpandedHeight*scale-8.f||playerPage||pageTransition);
    }
    constexpr DWORD FrameWaitMs(double remaining){
        if(remaining<=0.0)return 0;
        const auto whole=static_cast<DWORD>(remaining);
        return remaining>whole?whole+1:whole;
    }
    static_assert(ShowsMediaWaveform({IslandKind::Media,150.f,44.f},1.f,false,false));
    static_assert(!ShowsMediaWaveform({IslandKind::Media,380.f,184.f},1.f,false,false));
    static_assert(ShowsMediaWaveform({IslandKind::Media,380.f,184.f},1.f,true,false));
    static_assert(ShowsMediaWaveform({IslandKind::Media,380.f,184.f},1.f,false,true));
    static_assert(!ShowsMediaWaveform({IslandKind::Media,0.f,0.f},1.f,true,true));
    static_assert(FrameWaitMs(8.33)==9&&FrameWaitMs(16.0)==16&&FrameWaitMs(-1.0)==0);
}

// Microphone mute. `muted` mirrors the default microphone all the time; `active` /
// `expiresAt` drive the short "Microphone On / Off" pill.
struct MicMuteSnapshot {
    bool muted = false;
    bool active = false;
    bool missing = false;  // the pill says no microphone was found
    double expiresAt = 0.0;
};

struct SharedState {
    MediaSnapshot media;
    std::vector<MediaSourceInfo> mediaSources;  // stable dock order
    VolumeSnapshot volume;
    BrightnessSnapshot brightness;
    CapsLockSnapshot capsLock;
    TimerSnapshot timer;
    DeviceSnapshot device;
    MicMuteSnapshot micMute;
    BatterySnapshot battery;
    SystemSnapshot system;


    std::array<float, 48> waveform{};
    size_t waveformWrite = 0;
    std::array<float, kSpectrumBands> bands{};  // smoothed 0..1 magnitude per band (low -> high)
    bool muted = false;
};

// The red "microphone muted" dot on the collapsed island. By default it only
// replaces the orange in-use dot (an app is using the muted mic), so a muted,
// idle microphone leaves the island clean.
inline bool MicMutedDotVisible(const SharedState& state, const Settings& settings) {
    if (!state.micMute.muted) return false;
    if (settings.micMutedDotMode == 2) return true;
    return settings.micMutedDotMode == 1 && state.system.micActive;
}

inline D2D1_COLOR_F MicMutedColor() {
    return D2D1::ColorF(1.0f, 0.231f, 0.188f, 1.0f);  // #FF3B30
}

// Where the mic dot was last drawn, in client pixels (r == 0: not drawn). Render
// thread only: written by DrawPrivacyDots, read by the click handler.
struct MicDotHitGeometry {
    float x = 0.0f, y = 0.0f, r = 0.0f;
    constexpr bool Contains(float px,float py) const {
        const float dx=px-x,dy=py-y;
        return r>0.f && dx*dx+dy*dy<=r*r;
    }
};
static_assert(MicDotHitGeometry{52.f,23.f,15.f}.Contains(52.f,23.f));
static_assert(!MicDotHitGeometry{52.f,23.f,15.f}.Contains(70.f,23.f));
MicDotHitGeometry g_micDotHit, g_quickMicPressHit;
static MicDotHitGeometry g_compactPlayHit,g_playerActionPressHit;
enum class PlayerActionPress { None, CompactPlay };
static PlayerActionPress g_playerActionPress=PlayerActionPress::None;
static MicDotHitGeometry PlayerHitInClient(D2D1_RECT_F rect,float x,float y,float radius,float scale){
    const float cx=(rect.left+rect.right)*.5f,cy=(rect.top+rect.bottom)*.5f;
    return {cx+(x-cx)*scale,cy+(y-cy)*scale,radius*scale};
}
constexpr double kQuickMicHoverGrace=.08;
constexpr bool ApproachingQuickMic(const MicDotHitGeometry& hit,float x,float scale) {
    return hit.r>0.f && scale>0.f && x>=hit.x-hit.r-8.f*scale && x<=hit.x+hit.r+8.f*scale;
}
static_assert(!ApproachingQuickMic({130.f,22.f,15.f},65.f,1.f));
static_assert(ApproachingQuickMic({130.f,22.f,15.f},111.f,1.f));
constexpr bool MicHoverLane(const MicDotHitGeometry& hit,float x,float y,float top,float bottom,float scale) {
    return hit.r>0.f && scale>0.f && x>=hit.x-hit.r-4.f*scale && x<=hit.x+hit.r+4.f*scale &&
           y>=top && y<=bottom;
}
static_assert(MicHoverLane({130.f,22.f,15.f},130.f,2.f,0.f,44.f,1.f));
static_assert(!MicHoverLane({130.f,22.f,15.f},100.f,2.f,0.f,44.f,1.f));
bool g_quickMicHover = false;
bool g_quickMicPressed = false;
bool MicButtonAt(float x, float y) {
    return g_micDotHit.Contains(x,y);
}

struct SpringValue {
    float value = 0.0f;
    float velocity = 0.0f;
    float target = 0.0f;

    void Reset(float v) {
        value = target = v;
        velocity = 0.0f;
    }

    void Step(float dt, float stiffness, float damping) {
        if (dt <= 0.0f || stiffness <= 0.0f) return;
        const float x = value - target, v = velocity;
        const float a = damping * 0.5f;
        const float d = stiffness - a*a;
        if (std::abs(d) < 0.01f) {
            const float e = std::exp(-a*dt), q = v+a*x;
            value = target + e*(x+q*dt);
            velocity = e*(v-a*q*dt);
        } else if (d > 0.f) {
            const float w = std::sqrt(d), e = std::exp(-a*dt);
            const float c = std::cos(w*dt), sn = std::sin(w*dt);
            value = target + e*(x*c+(v+a*x)*sn/w);
            velocity = e*(v*c-(a*v+stiffness*x)*sn/w);
        } else {
            const float w = std::sqrt(-d);
            const float r1=-a+w,r2=-a-w;
            const float c1=(v-r2*x)/(r1-r2), c2=x-c1;
            const float e1=std::exp(r1*dt),e2=std::exp(r2*dt);
            value=target+c1*e1+c2*e2;
            velocity=c1*r1*e1+c2*r2*e2;
        }
        if (std::fabs(value-target)<0.01f && std::fabs(velocity)<0.01f) {
            value=target; velocity=0.f;
        }
    }
};

Settings g_settings;

// Guards every access to g_settings. LoadSettings() replaces the whole struct
// from Windhawk's settings thread *and* from the tray context menu (which runs
// on the render thread), while the render, weather and media threads read it
// concurrently. Settings holds std::wstring / std::vector members, so an
// unsynchronised assignment can free a buffer a reader is still walking -- not
// a stale-value glitch but a genuine use-after-free.
//
// This is a strict LEAF lock: never acquire another mutex while holding it.
// That keeps it deadlock-free even where a caller already owns g_stateMutex

// opposite order.
std::mutex g_settingsMutex;
std::shared_ptr<const Settings> g_publishedSettings = std::make_shared<Settings>();

std::shared_ptr<const Settings> CurrentSettings() {
    std::lock_guard lock(g_settingsMutex);
    return g_publishedSettings;
}

// Returns a private copy of the current settings. Callers then read from the
// copy for the rest of the frame, which also means a settings change landing
// mid-frame can't tear a single render across two configurations.
Settings GetSettingsCopy() {
    std::lock_guard lock(g_settingsMutex);
    return g_settings;
}

std::mutex g_stateMutex;
SharedState g_state;
std::atomic<uint64_t> g_artGenerationCounter = 0;

HWND g_hwnd = nullptr;
HANDLE g_stopEvent = nullptr;
HANDLE g_renderThread = nullptr;
HANDLE g_mediaThread = nullptr;
HANDLE g_audioThread = nullptr;
std::atomic<unsigned> g_audioEndpointVersion{0};
HANDLE g_liteUtilityThread = nullptr;
std::atomic<bool> g_running = false;
std::atomic<int> g_idleTab = 0;
// True while a media pill exists, i.e. while the Lyrics tab can be shown.
// Set by the render loop; read by ActiveTabCount().

// Lyrics sync offset. Written rarely (settings load, right-click nudge, default-output
// change) and only read by draw code, so no locks are needed.
// Set when the default render endpoint must be re-read. Declared up here (not next to
// VolumeNotifyClient) so the Bluetooth watcher, which comes earlier in the file, can set it.
std::atomic<bool> g_volumeEndpointStale{true};
std::atomic<bool> g_micEndpointStale{true};  // default microphone needs (re)binding
std::atomic<bool> g_layoutDirty = true;
// Set whenever the layered surface may no longer match what the renderer thinks is on it
// (park/unpark, fullscreen toggles, display or DPI changes). The next Render() then repaints
// the whole stage instead of only the dirty rect, so no stale pixels survive.
std::atomic<bool> g_forceFullPaint = true;
std::atomic<bool> g_clickExpanded = false;
std::atomic<int> g_pressedMediaButton = -1;
std::atomic<int> g_hoveredMediaButton = -1;
std::atomic<unsigned> g_skipTriggerPrev{0};  // bumped on click, the render thread plays the prev button's animation
std::atomic<unsigned> g_skipTriggerNext{0};  // same for the next button

// Media source selection (source dock + right-click submenu).
std::mutex g_mediaSourceMutex;                     // leaf lock for the two strings below
std::wstring g_preferredMediaSource;               // AUMID the user picked; empty = Auto
std::wstring g_switchTarget;                       // pending animated switch
std::wstring g_dockOverrideAumid;                  // temporary pick from the dock; guarded by g_mediaSourceMutex
std::atomic<unsigned> g_dockOverrideRev{0};        // bumped on every dock pick / Auto reset
std::atomic<int> g_switchDir{1};
std::atomic<unsigned> g_switchSeq{0};
std::atomic<double> g_userSourceSwitchAt{-100.0};  // NowSeconds() of the last user switch
HANDLE g_mediaRefreshEvent = nullptr;              // wakes MediaThreadProc
std::atomic<int> g_hoveredSourceSlot{-1};
static std::atomic<ULONGLONG> g_dockLastPaintTicks{0};
std::atomic<int> g_pressedSourceSlot{-1};
HANDLE g_privacyWake = nullptr;
std::atomic<int> g_tabEdgeBump{0};            // +1 / -1: wheel or swipe pushed past the last / first tab
std::atomic<double> g_tabLastPaintAt{0.0};    // last time the tab view painted a moving frame
std::atomic<bool> g_tabAnimating{false};      // a tab transition is in motion (render loop paces frames for it)
std::atomic<bool> g_scrubbing = false;           // true while press-dragging the media timeline scrubber
std::atomic<float> g_scrubDragFraction = 0.0f;   // live 0..1 drag position while g_scrubbing is true
std::atomic<double> g_lastLiveSeekTime = 0.0;    // throttle gate for live seeks while dragging
std::atomic<bool> g_audioCaptureNeeded=false;
HANDLE g_audioWake=nullptr;
static void SetAudioCaptureNeeded(bool needed){
    const bool previous=g_audioCaptureNeeded.exchange(needed,std::memory_order_relaxed);
    if(needed&&!previous&&g_audioWake)SetEvent(g_audioWake);
}
std::atomic<bool> g_spectrumBandsNeeded = false; // only Pulse Orb / Plasma Thread read the frequency bands
std::atomic<bool> g_manuallyHidden = false;      // user-toggled hide, via menu or hotkey
UINT g_registeredHotkeyModifiers = 0;            // modifiers currently registered with the OS
UINT g_registeredHotkeyVk = 0;                   // vk currently registered with the OS
bool g_hotkeyRegistered = false;

// --- Zero-CPU parking for idle/fullscreen auto-hide (mirrors g_manuallyHidden) ---
std::atomic<bool> g_autoHiddenParked = false;          // true while OS-hidden due to idle/fullscreen auto-hide
std::atomic<bool> g_fullscreenOverrideVisible = false; // user forced the island visible via hotkey while fullscreen
std::atomic<bool> g_isFullscreen = false;              // cached fullscreen state, shared with the hotkey handler
std::atomic<double> g_hotkeyUnhideUntil = 0.0;         // grace deadline to keep island visible after hotkey / settings unhide
FILETIME g_prevIdleTime = {};
FILETIME g_prevKernelTime = {};
FILETIME g_prevUserTime = {};
bool g_brightnessInitialized = false;
int g_lastBrightness = -1;
BYTE g_brightnessPowerSource = 255;  // ACLineStatus of the previous sample
std::atomic<double> g_lastNudgeTime = 0.0;

// Windows' "Show animations in Windows" (Accessibility > Visual effects); checked every few seconds.
bool SystemReducedMotion() {
    static ULONGLONG checkedAt = 0;
    static bool reduced = false;
    const ULONGLONG now = GetTickCount64();
    if (checkedAt == 0 || now - checkedAt > 5000) {
        checkedAt = now;
        BOOL on = TRUE;
        reduced = SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &on, 0) && !on;
    }
    return reduced;
}
std::atomic<bool> g_batterySaver{false};

std::atomic<bool> g_pinnedExpanded{false};
std::atomic<int> g_pillOpacityOverride{-1};

constexpr GUID kSubTypeIeeeFloat = {
    0x00000003,
    0x0000,
    0x0010,
    {0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71},
};


double NowSeconds() {
    using clock = std::chrono::steady_clock;
    static const auto start = clock::now();
    return std::chrono::duration<double>(clock::now() - start).count();
}

float Clamp(float v, float lo, float hi) {
    return std::max(lo, std::min(hi, v));
}

int ClampInt(int v, int lo, int hi) {
    return std::max(lo, std::min(hi, v));
}

// Smoothstep easing (ease in / ease out). Used by the Lyrics tab.
float SmoothStep01(float t) {
    t = Clamp(t, 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

// ── Media source selection ───────────────────────────────────────────────────
int ActiveMediaSourceIndex(const SharedState& state) {
    for (size_t i = 0; i < state.mediaSources.size(); ++i) {
        if (state.mediaSources[i].aumid == state.media.sourceAppUserModelId) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

std::wstring GetPreferredMediaSource() {
    std::lock_guard lock(g_mediaSourceMutex);
    return g_preferredMediaSource;
}

// Instant switch. Empty AUMID = Auto. The timestamp tells MediaThreadProc this title
// change is not a "new track": no auto-expand, no 5s recentTrackChange window.
void RequestMediaSource(const std::wstring& aumid) {
    {
        std::lock_guard lock(g_mediaSourceMutex);
        // Dock pick: a TEMPORARY override, not a lock. MediaThreadProc drops it as soon as
        // something new starts playing or that app goes away, so Auto keeps working.
        g_dockOverrideAumid = aumid;
        g_dockOverrideRev.fetch_add(1);
    }
    g_userSourceSwitchAt.store(NowSeconds());
    if (g_mediaRefreshEvent) {
        SetEvent(g_mediaRefreshEvent);
    }
    g_layoutDirty = true;
}

// Right-click menu pick. Empty AUMID = Auto. A real AUMID LOCKS the island to that app
// until Auto or another app is picked; what starts playing elsewhere is ignored.
// Any temporary dock pick is cleared, so "Auto" really means "newest playing app".
void LockMediaSource(const std::wstring& aumid) {
    {
        std::lock_guard lock(g_mediaSourceMutex);
        g_preferredMediaSource.assign(aumid);
        g_dockOverrideAumid.clear();
        g_dockOverrideRev.fetch_add(1);
    }
    g_userSourceSwitchAt.store(NowSeconds());
    if (g_mediaRefreshEvent) {
        SetEvent(g_mediaRefreshEvent);
    }
    g_layoutDirty = true;
}

// Dock click. Animated when "Expanded player transitions" is on: the renderer slides
// the old content out first, then calls RequestMediaSource().
void RequestMediaSourceSwitch(const std::wstring& aumid) {
    int direction = 1;
    bool sameAsActive = false;
    {
        std::lock_guard lock(g_stateMutex);
        const int active = ActiveMediaSourceIndex(g_state);
        int target = -1;
        for (size_t i = 0; i < g_state.mediaSources.size(); ++i) {
            if (g_state.mediaSources[i].aumid == aumid) {
                target = static_cast<int>(i);
                break;
            }
        }
        sameAsActive = (target >= 0 && target == active);
        if (target >= 0 && active >= 0) {
            direction = target >= active ? 1 : -1;
        }
    }

    if (sameAsActive || !GetSettingsCopy().expandedMediaAnim) {
        RequestMediaSource(aumid);
        return;
    }
    {
        std::lock_guard lock(g_mediaSourceMutex);
        g_switchTarget = aumid;
    }
    g_switchDir.store(direction);
    g_switchSeq.fetch_add(1);
    g_layoutDirty = true;
}

// "Playing from %s" + "Brave" -> "Playing from Brave"
std::wstring FormatWithName(const wchar_t* format, const std::wstring& name) {
    std::wstring out = format;
    const size_t pos = out.find(L"%s");
    if (pos != std::wstring::npos) {
        out.replace(pos, 2, name);
    }
    return out;
}

// ── Dashboard tab loop ───────────────────────────────────────────────────────
// Single source of truth for how many tabs are in the mouse-wheel scroll loop.
// The first tab's meaning depends on context -- the media view when something is
// playing, the clock when idle -- but the *count* is identical, which is why the
// renderer, the scroll handler and the hit tests can all share this. That
// arithmetic used to be copy-pasted in seven places, which is exactly how they
// drifted out of sync.
enum class LitePage : int { Primary, System, Controls, Mixer, Devices };
struct LitePageList {
    std::array<LitePage,5> items{LitePage::Primary};
    size_t count=1;
    void push_back(LitePage page){items[count++]=page;}
    size_t size() const{return count;}
    auto begin() const{return items.begin();}
    auto end() const{return begin()+count;}
    LitePage operator[](size_t i) const{return items[i];}
};
static LitePageList LitePages(const Settings& settings) {
    LitePageList pages;
    if(settings.hardwareMonitorModule) pages.push_back(LitePage::System);
    if(settings.liteControls) pages.push_back(LitePage::Controls);
    if(settings.liteMixer) pages.push_back(LitePage::Mixer);
    if(settings.liteDevices) pages.push_back(LitePage::Devices);
    return pages;
}
int ActiveTabCount(const Settings& settings) { return static_cast<int>(LitePages(settings).size()); }

int NormalizedTabIndex(const Settings& settings) {
    const int total = std::max(1, ActiveTabCount(settings));
    const int raw = g_idleTab.load(std::memory_order_relaxed);
    return ((raw % total) + total) % total;
}

static int LitePageIndex(const Settings& settings, LitePage page) {
    const auto pages=LitePages(settings);
    const auto it=std::find(pages.begin(),pages.end(),page);
    return it==pages.end()?-1:static_cast<int>(it-pages.begin());
}
static LitePage SelectedLitePage(const Settings& settings) {
    return LitePages(settings)[NormalizedTabIndex(settings)];
}
// Legacy helper signatures retained for inactive code.
// The expensive GPU / network counters are only sampled while the hardware card
// is actually on screen, so that check needs the card's real index rather than
// assuming it is the last tab -- which stopped being true once the File Tray
// was added after it.

// order is: lyrics, media, calendar, ... so the media tab and every tab after it
// sit one position later. Returns the media tab's index: 0 normally, 1 when pinned.
int MediaTabIndex(const Settings&) { return 0; }

int HardwareMonitorTabIndex(const Settings& settings) { return LitePageIndex(settings,LitePage::System); }

// Moves the dashboard one tab (+1 = next, -1 = previous). Clamped at both ends:
// pushing past the first or last tab is ignored completely (no wrap, no bounce),
// so a free-spinning wheel or touchpad inertia can never make the edge tabs twitch.
void StepIdleTab(int direction) {
    const Settings settings = GetSettingsCopy();
    const int count = std::max(1, ActiveTabCount(settings));
    const int next = NormalizedTabIndex(settings) + direction;
    if (next < 0 || next >= count) {
        return;
    }
    g_idleTab = next;
    g_layoutDirty = true;
}

// ── Clock / date presentation (#61) ──────────────────────────────────────────

// Formats the time honouring the 12h/24h override and the seconds toggle.
// Windows' own locale formatting is used unless the user forced a mode, so the
// default keeps regional conventions (separators, AM/PM placement) intact.
std::wstring FormatIslandTime(const SYSTEMTIME& local, bool followSystem, bool use24Hour,
                              bool showSeconds) {
    wchar_t buffer[64] = {};

    if (followSystem) {
        const DWORD flags = showSeconds ? 0 : TIME_NOSECONDS;
        if (GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, flags, &local, nullptr, buffer,
                            ARRAYSIZE(buffer)) > 0) {
            return buffer;
        }
        return L"--:--";
    }

    // Explicit override: build the pattern rather than fighting locale flags.
    const wchar_t* pattern = use24Hour ? (showSeconds ? L"HH:mm:ss" : L"HH:mm")
                                       : (showSeconds ? L"h:mm:ss tt" : L"h:mm tt");
    if (GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &local, pattern, buffer,
                        ARRAYSIZE(buffer)) > 0) {
        return buffer;
    }
    return L"--:--";
}

// Formats the date. A custom pattern is passed straight to Windows, which
// already supports yyyy / MM / dd / MMM / MMMM / ddd / dddd and prints anything
// else literally -- so CJK patterns such as yyyy年MM月dd日 work as typed.
std::wstring FormatIslandDate(const SYSTEMTIME& local, const std::wstring& customFormat,
                              const wchar_t* fallbackPattern) {
    wchar_t buffer[128] = {};

    if (!customFormat.empty()) {
        if (GetDateFormatEx(L"ru-RU", 0, &local, customFormat.c_str(), buffer,
                            ARRAYSIZE(buffer), nullptr) > 0) {
            return buffer;
        }
        // An invalid pattern falls through to the default rather than showing
        // nothing at all.
    }

    if (GetDateFormatEx(L"ru-RU", 0, &local, fallbackPattern, buffer,
                        ARRAYSIZE(buffer), nullptr) > 0) {
        return buffer;
    }
    return std::wstring();
}

// ── Media dashboard hit-testing (see the notes next to MediaLayout) ──────────

// Converts a client-area mouse position into the media dashboard's content
// space. Returns valid == false when DrawMedia has not painted recently, so a
// stale frame can never produce a phantom hit.
MediaContentPoint MediaContentFromClient(int clientX, int clientY) {
    MediaContentPoint out;

    // Seqlock read: retry until a write is not in progress and the counter has
    // not moved, so all six fields come from the same frame.
    float left = 0.0f, top = 0.0f, right = 0.0f, bottom = 0.0f, scale = 1.0f;
    unsigned long long stamp = 0;
    for (int attempt = 0; attempt < 8; ++attempt) {
        const unsigned before = g_mediaHitSeq.load(std::memory_order_relaxed);
        if (before & 1u) {
            continue;  // write in progress
        }
        std::atomic_thread_fence(std::memory_order_acquire);

        left = g_mediaHitLeft.load(std::memory_order_relaxed);
        top = g_mediaHitTop.load(std::memory_order_relaxed);
        right = g_mediaHitRight.load(std::memory_order_relaxed);
        bottom = g_mediaHitBottom.load(std::memory_order_relaxed);
        scale = g_mediaHitScale.load(std::memory_order_relaxed);
        stamp = g_mediaHitStamp.load(std::memory_order_relaxed);

        std::atomic_thread_fence(std::memory_order_acquire);
        if (g_mediaHitSeq.load(std::memory_order_relaxed) == before) {
            break;
        }
        stamp = 0;  // torn; force another attempt (or bail out below)
    }

    if (stamp == 0) {
        return out;
    }

    if (scale < 0.05f) {
        scale = 1.0f;
    }

    const float width = right - left;
    const float height = bottom - top;
    if (width <= 1.0f || height <= 1.0f) {
        return out;
    }

    // DrawPill scales content about the pill centre, so undo that about the
    // same point to get back into content space.
    const float centerX = (left + right) * 0.5f;
    const float centerY = (top + bottom) * 0.5f;
    const float contentX = (static_cast<float>(clientX) - centerX) / scale + centerX;
    const float contentY = (static_cast<float>(clientY) - centerY) / scale + centerY;

    out.valid = true;
    out.x = contentX - left;
    out.y = contentY - top;
    out.width = width;
    out.height = height;
    return out;
}

// Returns 0 = previous, 1 = play/pause, 2 = next, or -1 for no button.
int MediaTransportHitTest(const MediaContentPoint& rawPt) {
    const MediaContentPoint pt = rawPt;
    if (!pt.valid || pt.height <= MediaLayout::kExpandedMinHeight) {
        return -1;
    }

    const float centerX = pt.width * 0.5f + MediaLayout::kTransportCenterBias;
    const float dy = pt.y - MediaLayout::kControlsY;

    struct Target {
        float offsetX;
        float radius;
        int command;
    };
    const Target targets[] = {
        {-MediaLayout::kControlSpacing, MediaLayout::kNavButtonRadius, 0},
        {0.0f, MediaLayout::kPlayButtonRadius, 1},
        {MediaLayout::kControlSpacing, MediaLayout::kNavButtonRadius, 2},
    };

    for (const Target& t : targets) {
        const float reach = t.radius + MediaLayout::kControlHitPad;
        if (std::fabs(dy) <= reach && std::fabs(pt.x - (centerX + t.offsetX)) <= reach) {
            return t.command;
        }
    }
    return -1;
}

// Fraction along the scrubber bar (0..1) for a content-space point, or -1 when
// the point is not on the bar.
float MediaScrubFractionFromContent(const MediaContentPoint& rawPt) {
    const MediaContentPoint pt = rawPt;
    if (!pt.valid || pt.height <= MediaLayout::kExpandedMinHeight) {
        return -1.0f;
    }

    const float barLeft = MediaLayout::kScrubInsetLeft;
    const float barRight = pt.width - MediaLayout::kScrubInsetRight;
    if (barRight - barLeft <= 1.0f) {
        return -1.0f;
    }

    if (std::fabs(pt.y - MediaLayout::kScrubberY) > MediaLayout::kScrubHitHalfHeight ||
        pt.x < barLeft - MediaLayout::kScrubHitPadX ||
        pt.x > barRight + MediaLayout::kScrubHitPadX) {
        return -1.0f;
    }

    return Clamp((Clamp(pt.x, barLeft, barRight) - barLeft) / (barRight - barLeft), 0.0f, 1.0f);
}

// Clamped fraction for an ongoing drag, ignoring the on-bar test so the scrub
// keeps tracking once the press has been captured.
float MediaScrubFractionUnbounded(const MediaContentPoint& rawPt) {
    const MediaContentPoint pt = rawPt;
    if (!pt.valid) {
        return -1.0f;
    }
    const float barLeft = MediaLayout::kScrubInsetLeft;
    const float barRight = pt.width - MediaLayout::kScrubInsetRight;
    if (barRight - barLeft <= 1.0f) {
        return -1.0f;
    }
    return Clamp((Clamp(pt.x, barLeft, barRight) - barLeft) / (barRight - barLeft), 0.0f, 1.0f);
}

// True when the point is over the expanded layout's album art.
bool MediaArtHitTest(const MediaContentPoint& pt) {
    if (!pt.valid || pt.height <= MediaLayout::kExpandedMinHeight) {
        return false;
    }
    return pt.x >= MediaLayout::kArtInsetX &&
           pt.x <= MediaLayout::kArtInsetX + MediaLayout::kArtSize &&
           pt.y >= MediaLayout::kArtInsetY &&
           pt.y <= MediaLayout::kArtInsetY + MediaLayout::kArtSize;
}

// ── Source dock: slot layout + hit testing ──────────────────────────────────
struct DockSlots {
    int count = 0;                      // slots drawn
    int sourceIndex[3] = {-1, -1, -1};  // index into mediaSources; -1 = the "+N" slot
    int overflow = 0;                   // N in "+N" (0 = none)
};

// Drawing and hit testing call this with the same inputs, so they always agree.
DockSlots ComputeDockSlots(int sourceCount, int activeIndex) {
    DockSlots d;
    if (sourceCount < 2) return d;
    if (sourceCount <= MediaLayout::kDockMaxSlots) {
        d.count = sourceCount;
        for (int i = 0; i < sourceCount; ++i) d.sourceIndex[i] = i;
    } else {
        d.count = 2;  // active source and +N; no overflow of two-slot arrays
        d.sourceIndex[0] = activeIndex>=0 && activeIndex<sourceCount ? activeIndex : 0;
        d.sourceIndex[1] = -1;
        d.overflow = sourceCount - 1;
    }
    return d;
}

// Slot under a content-space point, or -1. Boundaries sit in the middle of the gaps,
// so the targets tile the pill (28px+ each) with no dead space.
int MediaSourceDockHitTest(const MediaContentPoint& rawPt, int slotCount) {
    const MediaContentPoint pt = rawPt;
    if (slotCount < 2 || !pt.valid || pt.height <= MediaLayout::kExpandedMinHeight) {
        return -1;
    }
    const float halfH = std::max(MediaLayout::kDockHitMin, MediaLayout::kDockHeight) * 0.5f;
    if (std::fabs(pt.y - MediaLayout::kControlsY) > halfH) return -1;

    const float left = MediaLayout::kDockLeft;
    const float right = left + MediaLayout::DockWidth(slotCount);
    if (pt.x < left || pt.x > right) return -1;

    const float stride = MediaLayout::kDockSlot + MediaLayout::kDockGap;
    const float origin = left + MediaLayout::kDockPad - MediaLayout::kDockGap * 0.5f;
    const int index = static_cast<int>(std::floor((pt.x - origin) / stride));
    return ClampInt(index, 0, slotCount - 1);
}

struct DockHit {
    int slot = -1;
    bool overflow = false;  // the "+N" slot
    bool isActive = false;
    std::wstring aumid;
};

static bool SameDockTarget(const DockHit& press,const DockHit& release) {
    if(press.slot<0||release.slot<0)return false;
    return press.overflow?release.overflow&&press.slot==release.slot:
                          !release.overflow&&!press.aumid.empty()&&press.aumid==release.aumid;
}

DockHit ResolveSourceDockHit(const MediaContentPoint& pt) {
    DockHit hit;
    std::lock_guard lock(g_stateMutex);
    const int count = static_cast<int>(g_state.mediaSources.size());
    const int active = ActiveMediaSourceIndex(g_state);
    const DockSlots slots = ComputeDockSlots(count, active);
    const int slot = MediaSourceDockHitTest(pt, slots.count);
    if (slot < 0) return hit;

    hit.slot = slot;
    const int idx = slots.sourceIndex[slot];
    if (idx < 0) {
        hit.overflow = true;
        return hit;
    }
    hit.aumid = g_state.mediaSources[idx].aumid;
    hit.isActive = (idx == active);
    return hit;
}

bool EqualsNoCase(std::wstring_view a, std::wstring_view b) {
    if (a.size() != b.size()) {
        return false;
    }

    for (size_t i = 0; i < a.size(); ++i) {
        if (towlower(a[i]) != towlower(b[i])) {
            return false;
        }
    }

    return true;
}

std::wstring GetStringSettingCopy(PCWSTR name) {
    PCWSTR value = Wh_GetStringSetting(name);
    std::wstring result = value ? value : L"";
    Wh_FreeStringSetting(value);
    return result;
}

std::wstring GetStringSettingWithFallback(PCWSTR primary, PCWSTR fallback, PCWSTR fallback2 = nullptr) {
    std::wstring result = GetStringSettingCopy(primary);
    if (!result.empty()) {
        return result;
    }
    result = GetStringSettingCopy(fallback);
    if (!result.empty()) {
        return result;
    }
    if (fallback2) {
        return GetStringSettingCopy(fallback2);
    }
    return L"";
}


D2D1_COLOR_F ColorFromHex(std::wstring text, D2D1_COLOR_F fallback) {
    // Trim surrounding whitespace: a stray space used to make the whole value
    // fail to parse and silently fall back to the default color.
    const size_t firstChar = text.find_first_not_of(L" \t\r\n");
    if (firstChar == std::wstring::npos) {
        return fallback;
    }
    text = text.substr(firstChar, text.find_last_not_of(L" \t\r\n") - firstChar + 1);

    if (!text.empty() && text[0] == L'#') {
        text.erase(text.begin());
    }

    // Accepted forms: RGB, RGBA, RRGGBB, RRGGBBAA. The alpha-bearing forms are
    // how a translucent island background is specified independently of the
    // global pill transparency slider.
    const size_t digits = text.size();
    if (digits != 3 && digits != 4 && digits != 6 && digits != 8) {
        return fallback;
    }
    if (text.find_first_not_of(L"0123456789abcdefABCDEF") != std::wstring::npos) {
        return fallback;
    }

    auto nibble = [](wchar_t c) -> int {
        if (c >= L'0' && c <= L'9') return c - L'0';
        if (c >= L'a' && c <= L'f') return c - L'a' + 10;
        return c - L'A' + 10;
    };

    int r = 0, g = 0, b = 0, a = 255;
    if (digits == 3 || digits == 4) {
        // Shorthand, each digit doubled so 'f' means 0xff.
        r = nibble(text[0]) * 17;
        g = nibble(text[1]) * 17;
        b = nibble(text[2]) * 17;
        if (digits == 4) {
            a = nibble(text[3]) * 17;
        }
    } else {
        r = nibble(text[0]) * 16 + nibble(text[1]);
        g = nibble(text[2]) * 16 + nibble(text[3]);
        b = nibble(text[4]) * 16 + nibble(text[5]);
        if (digits == 8) {
            a = nibble(text[6]) * 16 + nibble(text[7]);
        }
    }

    return D2D1::ColorF(r / 255.0f, g / 255.0f, b / 255.0f, a / 255.0f);
}

static float HueToRgb(float p, float q, float t) {
    if (t < 0.0f) t += 1.0f;
    if (t > 1.0f) t -= 1.0f;
    if (t < 1.0f / 6.0f) return p + (q - p) * 6.0f * t;
    if (t < 1.0f / 2.0f) return q;
    if (t < 2.0f / 3.0f) return p + (q - p) * (2.0f / 3.0f - t) * 6.0f;
    return p;
}

D2D1_COLOR_F HslToRgb(float h, float s, float l, float a = 1.0f) {
    h = std::fmod(h, 360.0f);
    if (h < 0.0f) h += 360.0f;
    s = Clamp(s, 0.0f, 1.0f);
    l = Clamp(l, 0.0f, 1.0f);

    if (s <= 1e-5f) {
        return D2D1::ColorF(l, l, l, a);
    }

    const float q = (l < 0.5f) ? (l * (1.0f + s)) : (l + s - l * s);
    const float p = 2.0f * l - q;
    const float hNorm = h / 360.0f;

    const float r = Clamp(HueToRgb(p, q, hNorm + 1.0f / 3.0f), 0.0f, 1.0f);
    const float g = Clamp(HueToRgb(p, q, hNorm), 0.0f, 1.0f);
    const float b = Clamp(HueToRgb(p, q, hNorm - 1.0f / 3.0f), 0.0f, 1.0f);

    return D2D1::ColorF(r, g, b, a);
}

void RgbToHsl(float r, float g, float b, float& h, float& s, float& l) {
    r = Clamp(r, 0.0f, 1.0f);
    g = Clamp(g, 0.0f, 1.0f);
    b = Clamp(b, 0.0f, 1.0f);

    const float maxVal = std::max({r, g, b});
    const float minVal = std::min({r, g, b});
    const float delta = maxVal - minVal;

    l = (maxVal + minVal) * 0.5f;

    if (delta <= 1e-5f) {
        h = 0.0f;
        s = 0.0f;
        return;
    }

    s = (l > 0.5f) ? (delta / (2.0f - maxVal - minVal)) : (delta / (maxVal + minVal));

    if (maxVal == r) {
        h = ((g - b) / delta) + (g < b ? 6.0f : 0.0f);
    } else if (maxVal == g) {
        h = ((b - r) / delta) + 2.0f;
    } else {
        h = ((r - g) / delta) + 4.0f;
    }
    h *= 60.0f;
    if (h < 0.0f) h += 360.0f;
    if (h >= 360.0f) h -= 360.0f;
}

double RelativeLuminance(D2D1_COLOR_F c) {
    auto toLinear = [](float channel) -> double {
        const double v = Clamp(channel, 0.0f, 1.0f);
        return (v <= 0.04045) ? (v / 12.92) : std::pow((v + 0.055) / 1.055, 2.4);
    };
    return 0.2126 * toLinear(c.r) + 0.7152 * toLinear(c.g) + 0.0722 * toLinear(c.b);
}

// Nudges an accent until it clears 3:1 against the surface it will sit on.
//
// This used to only ever *lighten*, which silently assumed a dark island. On a
// light background lightening reduces contrast, so the loop would run all the
// way to l = 0.95 and hand back a near-white accent that vanished into the
// surface. The step direction is now chosen from the background's luminance,
// which is what lets a light theme (Porcelain) keep a readable accent.
D2D1_COLOR_F EnsureContrastAgainstBackground(D2D1_COLOR_F candidate, D2D1_COLOR_F bgColor) {
    float h = 0.0f, s = 0.0f, l = 0.0f;
    RgbToHsl(candidate.r, candidate.g, candidate.b, h, s, l);

    if (s > 0.01f) {
        s = std::max(s, 0.35f);
    }

    const double bgLum = RelativeLuminance(bgColor);
    const bool onDark = bgLum < 0.45;

    // Clamp toward the half that can actually move away from the background.
    l = onDark ? std::min(l, 0.85f) : std::max(l, 0.15f);

    const float step = onDark ? 0.02f : -0.02f;
    const float limit = onDark ? 0.95f : 0.06f;

    candidate = HslToRgb(h, s, l, candidate.a);
    auto contrastOf = [&](const D2D1_COLOR_F& c) {
        const double lum = RelativeLuminance(c);
        return (std::max(bgLum, lum) + 0.05) / (std::min(bgLum, lum) + 0.05);
    };

    double contrast = contrastOf(candidate);
    // Bounded by `limit` in both directions, so this terminates either way.
    while (contrast < 3.0 && (onDark ? (l < limit) : (l > limit))) {
        l += step;
        candidate = HslToRgb(h, s, l, candidate.a);
        contrast = contrastOf(candidate);
    }

    return candidate;
}

inline HMONITOR GetAnchorMonitor();  // defined below, with the monitor helpers

// Returns true if the currently active foreground window is in full screen mode
// on the monitor the island lives on. A fullscreen video or game on a *second*
// monitor used to hide the island on the first one too, because only the
// foreground window's own monitor was checked, never which monitor that was.
static bool IsTaskSwitcherClass(const wchar_t* name) {
    constexpr const wchar_t* classes[]={L"XamlExplorerHostIslandWindow",L"MultitaskingViewFrame",
        L"ForegroundStaging",L"TaskSwitcherWnd",L"TaskSwitchWnd"};
    for(auto c:classes)if(_wcsicmp(name,c)==0)return true;
    return false;
}
static bool IsSystemTaskSwitcher(HWND hwnd,const wchar_t* name) {
    if(!IsTaskSwitcherClass(name))return false;
    DWORD pid=0;GetWindowThreadProcessId(hwnd,&pid);
    HANDLE process=OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,FALSE,pid);
    if(!process)return false;
    wchar_t image[MAX_PATH]{};DWORD len=ARRAYSIZE(image);
    const bool ok=QueryFullProcessImageNameW(process,0,image,&len)!=FALSE;
    CloseHandle(process);
    if(!ok)return false;
    wchar_t windows[MAX_PATH]{};const UINT n=GetWindowsDirectoryW(windows,ARRAYSIZE(windows));
    if(!n||n>=ARRAYSIZE(windows)||len<=n||_wcsnicmp(image,windows,n)!=0||image[n]!=L'\\')return false;
    const auto base=wcsrchr(image,L'\\');if(!base)return false;
    return _wcsicmp(base+1,L"explorer.exe")==0||_wcsicmp(base+1,L"ShellExperienceHost.exe")==0||
           _wcsicmp(base+1,L"TaskSwitchHost.exe")==0;
}
bool IsForegroundFullscreen(HWND targetHwnd) {
    HWND fg = GetForegroundWindow();
    if (!fg || fg == targetHwnd || fg == GetDesktopWindow() || fg == GetShellWindow()) {
        return false;
    }

    if (!IsWindowVisible(fg)) return false;

    wchar_t className[256] = {};
    GetClassNameW(fg, className, 256);
    if (IsSystemTaskSwitcher(fg,className)) return false;
    if (wcscmp(className, L"WorkerW") == 0 || wcscmp(className, L"Progman") == 0 ||
        wcscmp(className, L"Shell_TrayWnd") == 0) {
        return false;
    }
    if (IsZoomed(fg) && (wcscmp(className, L"CabinetWClass") == 0 ||
                         wcscmp(className, L"ExploreWClass") == 0) &&
        (GetWindowLongPtrW(fg, GWL_STYLE) & WS_CAPTION) == WS_CAPTION) return false;

    RECT clientRect = {};
    if (!GetClientRect(fg, &clientRect)) return false;
    POINT pt = {0, 0};
    if (!ClientToScreen(fg, &pt)) return false;
    clientRect.left += pt.x;
    clientRect.right += pt.x;
    clientRect.top += pt.y;
    clientRect.bottom += pt.y;

    HMONITOR hMon = MonitorFromWindow(fg, MONITOR_DEFAULTTONEAREST);
    if (HMONITOR anchor = GetAnchorMonitor(); anchor && hMon != anchor) {
        return false;  // fullscreen somewhere else; the island's screen is unaffected
    }
    MONITORINFO mi = { sizeof(MONITORINFO) };
    if (GetMonitorInfoW(hMon, &mi)) {
        if (clientRect.left <= mi.rcMonitor.left &&
            clientRect.top <= mi.rcMonitor.top &&
            clientRect.right >= mi.rcMonitor.right &&
            clientRect.bottom >= mi.rcMonitor.bottom) {
            return true;
        }
    }

    return false;
}

// Hide in these apps
// separate from g_settings so the render loop doesn't have to copy the whole struct
std::mutex g_hiddenAppsMutex;
std::vector<std::wstring> g_hiddenApps;
std::atomic<bool> g_foregroundAppHidden = false;

std::wstring NormalizeAppName(std::wstring s) {
    auto isSpaceOrQuote = [](wchar_t c) { return c == L' ' || c == L'\t' || c == L'"' || c == L'\''; };
    while (!s.empty() && isSpaceOrQuote(s.front())) s.erase(s.begin());
    while (!s.empty() && isSpaceOrQuote(s.back())) s.pop_back();
    for (auto& c : s) c = static_cast<wchar_t>(towlower(c));
    for (auto& c : s) if (c == L'/') c = L'\\';
    return s;
}

// "Rainbow Six.exe" -> "rainbowsix"
std::wstring AppMatchKey(const std::wstring& name) {
    std::wstring key;
    for (wchar_t c : name) if (c != L' ') key.push_back(c);
    if (key.size() > 4 && key.compare(key.size() - 4, 4, L".exe") == 0) key.resize(key.size() - 4);
    return key;
}

void LoadHiddenAppsSetting() {
    std::vector<std::wstring> apps;
    // skip blank rows instead of stopping at the first one
    for (int i = 0; i < 128; i++) {
        PCWSTR value = Wh_GetStringSetting(L"Behavior.HiddenApps[%d]", i);
        std::wstring name = NormalizeAppName(value ? value : L"");
        Wh_FreeStringSetting(value);
        if (!name.empty()) apps.push_back(std::move(name));
    }
    std::lock_guard lock(g_hiddenAppsMutex);
    g_hiddenApps = std::move(apps);
}

bool IsForegroundAppHidden(HWND targetHwnd) {
    static HWND s_lastFg = nullptr;
    static DWORD s_lastPid = 0;
    static std::wstring s_lastPath;
    static std::wstring s_lastTitleKey;

    {
        std::lock_guard lock(g_hiddenAppsMutex);
        if (g_hiddenApps.empty()) return false;
    }

    HWND fg = GetForegroundWindow();
    if (!fg || fg == targetHwnd) return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(fg, &pid);
    if (!pid || pid == GetCurrentProcessId()) return false;

    if (fg != s_lastFg || pid != s_lastPid) {
        s_lastFg = fg;
        s_lastPid = pid;
        s_lastPath.clear();
        HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
        if (h) {
            wchar_t path[MAX_PATH * 2] = {};
            DWORD n = static_cast<DWORD>(std::size(path));
            if (QueryFullProcessImageNameW(h, 0, path, &n)) {
                s_lastPath = NormalizeAppName(path);
            }
            CloseHandle(h);
        }
        // some anti-cheats (BattlEye etc) block OpenProcess, fall back to the title
        wchar_t title[256] = {};
        GetWindowTextW(fg, title, static_cast<int>(std::size(title)));
        s_lastTitleKey.clear();
        for (const wchar_t* c = title; *c; ++c) {
            if (*c != L' ') s_lastTitleKey.push_back(static_cast<wchar_t>(towlower(*c)));
        }
    }

    std::lock_guard lock(g_hiddenAppsMutex);
    if (s_lastPath.empty()) {
        if (s_lastTitleKey.empty()) return false;
        for (const auto& app : g_hiddenApps) {
            if (app.find(L'\\') != std::wstring::npos) continue;
            const std::wstring key = AppMatchKey(app);
            if (key.size() >= 4 && s_lastTitleKey.find(key) != std::wstring::npos) return true;
        }
        return false;
    }

    const size_t slash = s_lastPath.find_last_of(L'\\');
    const std::wstring file = slash == std::wstring::npos ? s_lastPath : s_lastPath.substr(slash + 1);
    const std::wstring stem = AppMatchKey(file);
    for (const auto& app : g_hiddenApps) {
        if (app.find(L'\\') != std::wstring::npos) {
            if (app == s_lastPath) return true;
        } else if (AppMatchKey(app) == stem) {
            return true;
        }
    }
    return false;
}

bool ShouldSuppressForForeground(HWND targetHwnd) {
    const bool appHidden = IsForegroundAppHidden(targetHwnd);
    g_foregroundAppHidden.store(appHidden, std::memory_order_relaxed);
    if (appHidden) return true;
    return CurrentSettings()->autoHideFullscreen && IsForegroundFullscreen(targetHwnd);
}

struct MonitorEnumData {
    std::vector<HMONITOR> monitors;
};

inline BOOL CALLBACK MonitorEnumProc(HMONITOR hMonitor, HDC, LPRECT, LPARAM dwData) {
    auto* data = reinterpret_cast<MonitorEnumData*>(dwData);
    data->monitors.push_back(hMonitor);
    return TRUE;
}

inline HMONITOR GetAnchorMonitorFor(int targetMonitor) {
    HMONITOR selectedMonitor = nullptr;

    if (targetMonitor == -1) {
        POINT pt = {0, 0};
        GetCursorPos(&pt);
        selectedMonitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    } else if (targetMonitor > 0) {
        MonitorEnumData data;
        EnumDisplayMonitors(nullptr, nullptr, MonitorEnumProc, reinterpret_cast<LPARAM>(&data));

        int index = targetMonitor - 1;
        if (index >= 0 && index < static_cast<int>(data.monitors.size())) {
            selectedMonitor = data.monitors[index];
        }
    }

    if (!selectedMonitor) {
        POINT pt = {0, 0};
        selectedMonitor = MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY);
    }
    return selectedMonitor;
}

inline HMONITOR GetAnchorMonitor() {
    return GetAnchorMonitorFor(CurrentSettings()->targetMonitor);
}

// Returns the DPI scale factor for a given monitor (1.0 = 96 DPI = 100%)
inline float GetMonitorDpiScale(HMONITOR monitor) {
    if (!monitor) {
        POINT pt = {0, 0};
        monitor = MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY);
    }
    UINT dpiX = 96, dpiY = 96;
    using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static auto pGetDpiForMonitor = reinterpret_cast<GetDpiForMonitor_t>(
        GetProcAddress(GetModuleHandleW(L"shcore.dll"), "GetDpiForMonitor"));
    if (pGetDpiForMonitor && monitor) {
        pGetDpiForMonitor(monitor, 0 /* MDT_EFFECTIVE_DPI */, &dpiX, &dpiY);
    }
    return static_cast<float>(dpiX) / 96.0f;
}


int GetMonitorRefreshRate(HWND hwnd) {
    HMONITOR monitor = nullptr;
    if (hwnd) {
        monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    } else {
        POINT pt = {0, 0};
        monitor = MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY);
    }
    MONITORINFOEXW mi = {};
    mi.cbSize = sizeof(mi);
    if (GetMonitorInfoW(monitor, &mi)) {
        DEVMODEW dm = {};
        dm.dmSize = sizeof(dm);
        if (EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS, &dm)) {
            if (dm.dmDisplayFrequency > 1) {
                return static_cast<int>(dm.dmDisplayFrequency);
            }
        }
    }
    HDC hdc = GetDC(nullptr);
    int rate = GetDeviceCaps(hdc, VREFRESH);
    ReleaseDC(nullptr, hdc);
    return (rate > 1) ? rate : 60;
}

D2D1_COLOR_F GetSystemAccentColor() {
    DWORD color = 0;
    BOOL opaque = FALSE;
    using DwmGetColorizationColor_t = HRESULT(WINAPI*)(DWORD*, BOOL*);
    auto proc = reinterpret_cast<DwmGetColorizationColor_t>(
        GetProcAddress(GetModuleHandleW(L"dwmapi.dll"), "DwmGetColorizationColor"));

    if (proc && SUCCEEDED(proc(&color, &opaque))) {
        return D2D1::ColorF(
            ((color >> 16) & 0xff) / 255.0f,
            ((color >> 8) & 0xff) / 255.0f,
            (color & 0xff) / 255.0f,
            1.0f);
    }

    return D2D1::ColorF(0x4cc9f0);
}

void ApplyHideShowHotkey();                 // forward declaration; defined after LoadSettings()
void ApplyBackdropMaterial(HWND);           // forward declaration; defined after LoadSettings()
void NotifyKeyboardThreadSettingChanged();  // forward declaration; defined with the keyboard hook


UINT ParseHotkeyKeyName(std::wstring text, UINT fallback) {
    const size_t first = text.find_first_not_of(L" \t\r\n\"'");
    if (first == std::wstring::npos) {
        return fallback;
    }
    text = text.substr(first, text.find_last_not_of(L" \t\r\n\"'") - first + 1);
    if (EqualsNoCase(text, L"space")) {
        return VK_SPACE;
    }
    if (text.size() == 1) {
        const wchar_t ch = towupper(text[0]);
        if ((ch >= L'A' && ch <= L'Z') || (ch >= L'0' && ch <= L'9')) {
            return static_cast<UINT>(ch);
        }
    } else if (text.size() >= 2 && (text[0] == L'F' || text[0] == L'f')) {
        const int n = _wtoi(text.c_str() + 1);
        if (n >= 1 && n <= 12) {
            return static_cast<UINT>(VK_F1 + (n - 1));
        }
    }
    return fallback;
}
void ApplyMicMuteHotkey();  // likewise, defined with the mic mute

// PULSE_PROFILE_HELPERS_BEGIN
// Profiles affect effective settings only; saved individual options remain intact.
static void ApplyPulseProfile(Settings& next, std::wstring_view profile) {
    if (profile != L"balanced" && profile != L"minimal" && profile != L"gaming") return;
    next.targetFps = profile == L"balanced" ? 60 : 30;
    next.expandedMediaAnim = false;
    next.pillCoverAnim = false;
    next.progressStyle = ProgressStyle::Slim;
    next.spectrumStyle = SpectrumStyle::Bars;
    if (profile == L"balanced") return;
    next.backdropMaterial = BackdropMaterial::None;
    next.materialDepth = next.dropShadow = next.clockAccentGlow = next.showSeconds = false;
    next.accentBloom = 0.f;
    if (profile == L"gaming") next.autoHideFullscreen = true;
}
static constexpr bool UseGraphiteAutoOpacity(int configured, int localOverride) {
    return configured == 94 && localOverride < 0;
}
static constexpr bool ShouldClearOpacityOverride(int previous, int configured) {
    return previous >= 0 && previous != configured;
}
static constexpr int ParseIdleHideSeconds(std::wstring_view value) {
    if (value == L"-1") return -1;
    if (value == L"5") return 5;
    if (value == L"10") return 10;
    if (value == L"30") return 30;
    if (value == L"60") return 60;
    return 0;
}
static constexpr bool EffectiveHover(int configured, int localOverride) {
    return (localOverride < 0 ? configured : localOverride) != 0;
}
// PULSE_PROFILE_HELPERS_END

void LoadSettings() {
    Settings next;

    const std::wstring position = GetStringSettingCopy(L"Appearance.Position");
    if (EqualsNoCase(position, L"top-left")) {
        next.position = Position::TopLeft;
    } else if (EqualsNoCase(position, L"top-right")) {
        next.position = Position::TopRight;
    } else if (EqualsNoCase(position, L"bottom-center")) {
        next.position = Position::BottomCenter;
    } else if (EqualsNoCase(position, L"bottom-left")) {
        next.position = Position::BottomLeft;
    } else if (EqualsNoCase(position, L"bottom-right")) {
        next.position = Position::BottomRight;
    }

    const std::wstring scale = GetStringSettingCopy(L"Appearance.SizeScale");
    if (!scale.empty()) {
        wchar_t* end;
        float parsedScale = wcstof(scale.c_str(), &end);
        if (end != scale.c_str() && parsedScale > 0.1f && parsedScale < 10.0f) {
            next.sizeScale = parsedScale;
        }
    }
    next.baseSizeScale = next.sizeScale;

    std::wstring mon = GetStringSettingCopy(L"Appearance.TargetMonitor");
    if (mon == L"primary") next.targetMonitor = 0;
    else if (mon == L"follow") next.targetMonitor = -1;
    else next.targetMonitor = _wtoi(mon.c_str());

    // Auto DPI scaling: multiply sizeScale by monitor DPI factor for the target display.
    // On mixed-DPI setups or a 4K 200% display this scales the island to the right physical size.
    next.autoDpiScale = (Wh_GetIntSetting(L"Appearance.AutoDpiScale") != 0);
    HMONITOR anchorMon = GetAnchorMonitorFor(next.targetMonitor);
    const float dpi = next.autoDpiScale ? GetMonitorDpiScale(anchorMon) : 1.0f;
    next.sizeScale = next.baseSizeScale * dpi;

    std::wstring fontSetting = GetStringSettingWithFallback(L"Themes.FontFamily", L"Appearance.FontFamily");
    size_t firstChar = fontSetting.find_first_not_of(L" \t\r\n\"'");
    if (firstChar != std::wstring::npos) {
        size_t lastChar = fontSetting.find_last_not_of(L" \t\r\n\"'");
        next.fontFamily = fontSetting.substr(firstChar, lastChar - firstChar + 1);
    } else {
        next.fontFamily.clear();
    }

    const std::wstring accentMode = GetStringSettingCopy(L"Themes.AccentColorMode");
    if (EqualsNoCase(accentMode, L"system")) {
        next.accentMode = AccentMode::System;
    } else if (EqualsNoCase(accentMode, L"custom")) {
        next.accentMode = AccentMode::Custom;
    }

    next.customAccent = ColorFromHex(GetStringSettingCopy(L"Themes.CustomAccentHex"), next.customAccent);


    const std::wstring fpsStr = GetStringSettingWithFallback(L"Animations.TargetFPS", L"Appearance.TargetFPS");
    if (fpsStr.empty()) {
        next.targetFps = 60;
    } else if (EqualsNoCase(fpsStr, L"auto")) {
        next.targetFps = 0;
    } else {
        next.targetFps = _wtoi(fpsStr.c_str());
        if (next.targetFps < 0) next.targetFps = 0;
    }

    const std::wstring styleStr = GetStringSettingWithFallback(L"Animations.AnimationStyle", L"Appearance.AnimationStyle");
    if (EqualsNoCase(styleStr, L"smooth")) {
        next.animationStyle = AnimationStyle::Smooth;
    } else if (EqualsNoCase(styleStr, L"bouncy")) {
        next.animationStyle = AnimationStyle::Bouncy;
    } else if (EqualsNoCase(styleStr, L"snappy")) {
        next.animationStyle = AnimationStyle::Snappy;
    } else {
        next.animationStyle = AnimationStyle::Default;
    }

    const std::wstring progressStr = GetStringSettingCopy(L"Appearance.ProgressStyle");
    if (EqualsNoCase(progressStr, L"wavy")) {
        next.progressStyle = ProgressStyle::Wavy;
    } else if (EqualsNoCase(progressStr, L"squiggle")) {
        next.progressStyle = ProgressStyle::Squiggle;
    } else if (EqualsNoCase(progressStr, L"bar")) {
        next.progressStyle = ProgressStyle::Bar;
    } else {
        next.progressStyle = ProgressStyle::Slim;  // default
    }

    const std::wstring spectrumStr = GetStringSettingCopy(L"Appearance.SpectrumStyle");
    if (EqualsNoCase(spectrumStr, L"orb")) {
        next.spectrumStyle = SpectrumStyle::Orb;
    } else if (EqualsNoCase(spectrumStr, L"plasma")) {
        next.spectrumStyle = SpectrumStyle::Plasma;
    } else if (EqualsNoCase(spectrumStr, L"led")) {
        next.spectrumStyle = SpectrumStyle::Led;
    } else {
        next.spectrumStyle = SpectrumStyle::Bars;  // default
    }
    next.expandedMediaAnim = Wh_GetIntSetting(L"Animations.ExpandedMediaTransitions") != 0;
    next.pillCoverAnim = Wh_GetIntSetting(L"Animations.PillCoverSpin") != 0;

    const std::wstring speed = GetStringSettingWithFallback(L"Animations.AnimationSpeed", L"Appearance.AnimationSpeed", L"Behavior.AnimationSpeed");
    if (EqualsNoCase(speed, L"very-slow")) {
        next.animationSpeed = 0.5f;
    } else if (EqualsNoCase(speed, L"slow")) {
        next.animationSpeed = 0.75f;
    } else if (EqualsNoCase(speed, L"fast")) {
        next.animationSpeed = 1.35f;
    } else if (EqualsNoCase(speed, L"very-fast")) {
        next.animationSpeed = 1.65f;
    } else if (EqualsNoCase(speed, L"ultra-fast")) {
        next.animationSpeed = 2.0f;
    } else {
        next.animationSpeed = 1.0f;
    }

    next.media = Wh_GetIntSetting(L"Modules.Media") != 0;
    next.mediaAutoExpand = Wh_GetIntSetting(L"Modules.MediaAutoExpand") != 0;
    next.volume = Wh_GetIntSetting(L"Modules.Volume") != 0;
    if (!next.volume) {
        std::lock_guard lock(g_stateMutex);
        g_state.volume.active = false;
    }
    next.brightness = Wh_GetIntSetting(L"Modules.Brightness") != 0;
    if (!next.brightness) {
        std::lock_guard lock(g_stateMutex);
        g_state.brightness.active = false;
        g_brightnessInitialized = false;
    }

    next.battery = Wh_GetIntSetting(L"Modules.Battery") != 0;
    next.capsLock = Wh_GetIntSetting(L"Modules.CapsLock") != 0;
    next.hideShowHotkeyEnabled = Wh_GetIntSetting(L"Shortcuts.HideShowHotkeyEnabled") != 0;

    const std::wstring hotkeyModStr = GetStringSettingCopy(L"Shortcuts.HideShowModifiers");
    if (EqualsNoCase(hotkeyModStr, L"ctrl_shift")) {
        next.hideShowModifiers = MOD_CONTROL | MOD_SHIFT;
    } else if (EqualsNoCase(hotkeyModStr, L"alt_shift")) {
        next.hideShowModifiers = MOD_ALT | MOD_SHIFT;
    } else if (EqualsNoCase(hotkeyModStr, L"win_alt")) {
        next.hideShowModifiers = MOD_WIN | MOD_ALT;
    } else if (EqualsNoCase(hotkeyModStr, L"ctrl_alt_shift")) {
        next.hideShowModifiers = MOD_CONTROL | MOD_ALT | MOD_SHIFT;
    } else {
        next.hideShowModifiers = MOD_CONTROL | MOD_ALT;
    }
    next.hideShowModifiers |= MOD_NOREPEAT;

    // Same grammar as the other two hotkeys (A-Z, 0-9, "Space", F1-F12);
    // anything else (blank, multi-char, symbol) falls back to 'D'. This used
    // to accept a single letter or digit only, so the hide/show key was the
    // one hotkey that could not be put on Space or a function key.
    next.hideShowVk = ParseHotkeyKeyName(GetStringSettingCopy(L"Shortcuts.HideShowKey"), 'D');

    // ── Mic mute hotkey ──────────────────────────────────────────────────────
    {
        const std::wstring modStr = GetStringSettingCopy(L"Shortcuts.MicMuteModifiers");
        if (EqualsNoCase(modStr, L"ctrl_shift")) {
            next.micMuteModifiers = MOD_CONTROL | MOD_SHIFT;
        } else if (EqualsNoCase(modStr, L"alt_shift")) {
            next.micMuteModifiers = MOD_ALT | MOD_SHIFT;
        } else if (EqualsNoCase(modStr, L"win_alt")) {
            next.micMuteModifiers = MOD_WIN | MOD_ALT;
        } else if (EqualsNoCase(modStr, L"ctrl_alt_shift")) {
            next.micMuteModifiers = MOD_CONTROL | MOD_ALT | MOD_SHIFT;
        } else {
            next.micMuteModifiers = MOD_CONTROL | MOD_ALT;
        }
        next.micMuteModifiers |= MOD_NOREPEAT;
        // A single A-Z / 0-9 key; empty (or anything else) = no hotkey.
        std::wstring keyStr = GetStringSettingCopy(L"Shortcuts.MicMuteKey");
        const size_t keyFirst = keyStr.find_first_not_of(L" \t\r\n\"'");
        keyStr = keyFirst == std::wstring::npos ? std::wstring()
                                                : keyStr.substr(keyFirst, keyStr.find_last_not_of(L" \t\r\n\"'") - keyFirst + 1);
        next.micMuteVk = 0;
        if (keyStr.size() == 1) {
            const wchar_t ch = towupper(keyStr[0]);
            if ((ch >= L'A' && ch <= L'Z') || (ch >= L'0' && ch <= L'9')) {
                next.micMuteVk = static_cast<UINT>(ch);
            }
        }
    }
    {
        const std::wstring mode = GetStringSettingCopy(L"Indicators.MicMutedDotMode");
        next.micMutedDotMode = EqualsNoCase(mode, L"never") ? 0 : EqualsNoCase(mode, L"always") ? 2 : 1;
    }

    // ── Premium material / redesign ──────────────────────────────────────────
    {
        const std::wstring backdrop = GetStringSettingCopy(L"Themes.BackdropMaterial");
        if (EqualsNoCase(backdrop, L"acrylic")) {
            next.backdropMaterial = BackdropMaterial::Acrylic;
        } else if (EqualsNoCase(backdrop, L"blur")) {
            next.backdropMaterial = BackdropMaterial::Blur;
        } else {
            next.backdropMaterial = BackdropMaterial::None;
        }
    }
    next.backdropTint = Clamp(Wh_GetIntSetting(L"Themes.BackdropTint") / 100.0f, 0.0f, 1.0f);
    next.backdropFillAlpha = Clamp(Wh_GetIntSetting(L"Themes.BackdropFillOpacity") / 100.0f, 0.0f, 1.0f);

    next.materialDepth = Wh_GetIntSetting(L"Themes.MaterialDepth") != 0;
    next.dropShadow = Wh_GetIntSetting(L"Themes.DropShadow") != 0;
    next.accentBloom = Clamp(Wh_GetIntSetting(L"Themes.AccentBloom") / 100.0f, 0.0f, 2.0f);
    next.textScale = Clamp(Wh_GetIntSetting(L"Themes.TextScale") / 100.0f, 0.7f, 1.6f);

    // ── Clock / date presentation (#61) ──────────────────────────────────────
    next.showSeconds = Wh_GetIntSetting(L"Modules.ShowSeconds") != 0;
    const std::wstring clockMode = GetStringSettingCopy(L"Modules.ClockFormat");
    next.clockFollowSystem = clockMode.empty() || EqualsNoCase(clockMode, L"system");
    next.use24HourClock = EqualsNoCase(clockMode, L"24h");
    next.dateFormat = GetStringSettingCopy(L"Modules.DateFormat");
    next.dateFirst = Wh_GetIntSetting(L"Modules.DateFirst") != 0;
    next.mediaPillClock = Wh_GetIntSetting(L"Modules.MediaPillClock") != 0;


    // ── Media source exclusions (#62 / #114) ─────────────────────────────────
    next.mediaExpandBlocklist.clear();
    {
        const std::wstring raw = GetStringSettingCopy(L"Modules.MediaExpandBlocklist");
        size_t start = 0;
        while (start <= raw.size()) {
            const size_t comma = raw.find(L',', start);
            const size_t end = (comma == std::wstring::npos) ? raw.size() : comma;
            std::wstring token = raw.substr(start, end - start);
            const size_t a = token.find_first_not_of(L" \t\r\n");
            if (a != std::wstring::npos) {
                const size_t b = token.find_last_not_of(L" \t\r\n");
                std::wstring entry = token.substr(a, b - a + 1);
                // Stored lowercase so matching against media source/title is
                // case-insensitive without re-lowering on every frame.
                std::transform(entry.begin(), entry.end(), entry.begin(),
                               [](wchar_t c) { return static_cast<wchar_t>(towlower(c)); });
                // Users commonly paste "firefox.exe" / full paths (#114). Strip a
                // trailing .exe/.com and keep only the basename so those forms
                // still match the friendly source name and AUMID.
                const size_t slash = entry.find_last_of(L"\\/");
                if (slash != std::wstring::npos && slash + 1 < entry.size()) {
                    entry = entry.substr(slash + 1);
                }
                if (entry.size() > 4) {
                    const std::wstring_view ext(entry.c_str() + (entry.size() - 4), 4);
                    if (ext == L".exe" || ext == L".com") {
                        entry.resize(entry.size() - 4);
                    }
                }
                if (!entry.empty()) {
                    next.mediaExpandBlocklist.push_back(std::move(entry));
                }
            }
            if (comma == std::wstring::npos) {
                break;
            }
            start = comma + 1;
        }
    }

    next.tintOpacity = Clamp(Wh_GetIntSetting(L"Themes.TintIntensity") / 100.0f, 0.0f, 1.0f);
    const int settingOpacity = Wh_GetIntSetting(L"Themes.PillOpacity");
    const int previousOpacity = Wh_GetIntValue(L"PulseOpacitySettingBase", -1);
    if (previousOpacity != settingOpacity) {
        if (ShouldClearOpacityOverride(previousOpacity, settingOpacity))
            Wh_SetIntValue(L"PillOpacityOverride", -1);
        Wh_SetIntValue(L"PulseOpacitySettingBase", settingOpacity);
    }
    const int localOpacity = Wh_GetIntValue(L"PillOpacityOverride", -1);
    g_pillOpacityOverride.store(localOpacity);
    next.pillOpacity = Clamp((localOpacity >= 0 ? localOpacity : settingOpacity) / 100.0f,
                             0.35f, 1.0f);
    next.autoDpiScale = Wh_GetIntSetting(L"Appearance.AutoDpiScale") != 0;
    next.offsetX = Wh_GetIntSetting(L"Appearance.OffsetX");
    next.offsetY = Wh_GetIntSetting(L"Appearance.OffsetY");
    next.separateExpandedOffsetY = Wh_GetIntSetting(L"Appearance.SeparateExpandedOffsetY") != 0;
    next.offsetYExpanded = Wh_GetIntSetting(L"Appearance.OffsetYExpanded");


    std::wstring shapeStr = GetStringSettingCopy(L"Appearance.ShapeStyle");
    static std::wstring s_lastConfiguredShape = L"";
    if (!shapeStr.empty() && shapeStr != s_lastConfiguredShape) {
        s_lastConfiguredShape = shapeStr;
        Wh_SetIntValue(L"W11StyleOverride", -1);
        Wh_SetIntValue(L"NotchStyleOverride", -1);
    }
    bool baseW11 = EqualsNoCase(shapeStr, L"w11");
    bool baseNotch = EqualsNoCase(shapeStr, L"notch");

    const int localW11Style = Wh_GetIntValue(L"W11StyleOverride", -1);
    next.w11Style = localW11Style >= 0 ? (localW11Style != 0) : baseW11;

    const int localNotchStyle = Wh_GetIntValue(L"NotchStyleOverride", -1);
    next.notchStyle = localNotchStyle >= 0 ? (localNotchStyle != 0) : baseNotch;

    // A bottom-anchored island cannot be a top-edge macOS notch.
    if (IsBottomPosition(next.position)) {
        next.notchStyle = false;
    }

    // Strip mode: right-click choice wins until the Mod Settings value is changed.
    {
        const int stripSetting = Wh_GetIntSetting(L"Appearance.StripMode") != 0 ? 1 : 0;
        int stripOverride = Wh_GetIntValue(L"StripModeOverride", -1);
        if (stripOverride >= 0 && Wh_GetIntValue(L"StripModeOverrideBase", -1) != stripSetting) {
            Wh_SetIntValue(L"StripModeOverride", -1);
            stripOverride = -1;
        }
        next.stripMode = stripOverride >= 0 ? (stripOverride != 0) : (stripSetting != 0);

        const std::wstring stripSens = GetStringSettingCopy(L"Appearance.StripSensitivity");
        if (EqualsNoCase(stripSens, L"minimum")) {
            next.stripSensitivity = 0;
        } else if (EqualsNoCase(stripSens, L"low")) {
            next.stripSensitivity = 1;
        } else if (EqualsNoCase(stripSens, L"high")) {
            next.stripSensitivity = 3;
        } else if (EqualsNoCase(stripSens, L"maximum")) {
            next.stripSensitivity = 4;
        } else {
            next.stripSensitivity = 2;
        }
    }

    // Color settings — check local theme override first, then settings YAML.
    // Palettes live in kThemePalettes at file scope so the right-click menu
    // resolves the same colors and labels this does.
    //
    // A custom hex field counts as an intentional override once it differs from
    // the value shipped as its default. Presets keep working untouched for
    // anyone who never edits these fields, but an edited hex now takes effect
    // immediately instead of being silently discarded unless the Theme preset
    // also happened to be switched to Custom. Clearing the field back to its
    // default hands control back to the preset.
    //
    // `defaultHexes` deliberately lists the *historical* defaults as well as the
    // current one. Retiring the old palettes moved these defaults, and Windhawk
    // keeps whatever value is already stored in a user's config -- so someone who
    // never touched the hex fields would still be carrying "#0D0D0F" from the old
    // OLED Black default. Matching only the current default would read that as a
    // deliberate override and pin every new palette back to the old background.
    auto resolveColor = [](const wchar_t* settingKey,
                           std::initializer_list<const wchar_t*> defaultHexes,
                           D2D1_COLOR_F presetColor) -> D2D1_COLOR_F {
        const std::wstring value = GetStringSettingCopy(settingKey);
        if (value.empty()) {
            return presetColor;
        }

        // Compare the parsed colors rather than the strings, so equivalent
        // spellings of the default ("0D0D0F" without the '#', "#0D0D0FFF",
        // different case) are all still recognised as "untouched" and leave the
        // preset in charge.
        const D2D1_COLOR_F sentinel = D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f);
        const D2D1_COLOR_F parsed = ColorFromHex(value, sentinel);
        if (parsed.r == sentinel.r && parsed.g == sentinel.g &&
            parsed.b == sentinel.b && parsed.a == sentinel.a) {
            // Unparseable, so treat it as not set.
            return presetColor;
        }

        for (const wchar_t* defaultHex : defaultHexes) {
            const D2D1_COLOR_F defaults = ColorFromHex(defaultHex, sentinel);
            if (parsed.r == defaults.r && parsed.g == defaults.g &&
                parsed.b == defaults.b && parsed.a == defaults.a) {
                return presetColor;
            }
        }
        return parsed;
    };

    auto applyPreset = [&](Settings& target, int idx) {
        const ThemePalette& p = kThemePalettes[idx];
        target.pillBgColor = resolveColor(
            L"Themes.PillBgColor", {kThemePalettes[0].bg, L"#0D0D0F"},
            ColorFromHex(p.bg, D2D1::ColorF(0.031f, 0.031f, 0.039f, 1.0f)));
        target.textPrimaryColor = resolveColor(
            L"Themes.TextPrimaryColor", {L"#FFFFFF", L"#F7F7F7"},
            ColorFromHex(p.fg, D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f)));
        target.textSecondaryColor = resolveColor(
            L"Themes.TextSecondaryColor", {kThemePalettes[0].sec, L"#B0B0B8", L"#888888"},
            ColorFromHex(p.sec, D2D1::ColorF(0.608f, 0.608f, 0.647f, 1.0f)));
        target.contourBorderColor = resolveColor(
            L"Themes.ContourBorderHex", {kThemePalettes[0].border, L"#333338"},
            ColorFromHex(p.border, D2D1::ColorF(0.118f, 0.118f, 0.133f, 1.0f)));
    };

    std::wstring themePresetStr = GetStringSettingCopy(L"Themes.ThemePreset");
    // The active palette is persisted as an integer so the right-click menu can
    // change it without rewriting the settings file. Migrate the old key across
    // once, since the integers were renumbered when the palettes changed.
    if (Wh_GetIntValue(kThemeValueName, -1) < 0) {
        const int v2 = Wh_GetIntValue(L"ColorThemeV2", -1);
        if (v2 >= 0) Wh_SetIntValue(kThemeValueName, v2 >= 8 ? kCustomThemeIndex : v2);
        const int legacy = v2 < 0 ? Wh_GetIntValue(kLegacyThemeValueName, -1) : -1;
        if (legacy >= 0) {
            int migrated;
            switch (legacy) {
                case 0:  migrated = 0; break;                  // OLED Black    -> Obsidian
                case 1:  migrated = 1; break;                  // Fluent        -> Graphite
                case 2:  migrated = 2; break;                  // Midnight Blue -> Slate
                case 3:  migrated = 6; break;                  // Deep Purple   -> Plum
                case 4:  migrated = 1; break;                  // Fluent Design -> Graphite
                default: migrated = kCustomThemeIndex; break;   // out of range meant Custom
            }
            Wh_SetIntValue(kThemeValueName, migrated);
        }
    }

    static std::wstring s_lastConfiguredPreset = L"";
    if (s_lastConfiguredPreset.empty() && Wh_GetIntValue(kThemeValueName, -1) >= 0) {
        s_lastConfiguredPreset = themePresetStr;
    }
    if (!themePresetStr.empty() && themePresetStr != s_lastConfiguredPreset) {
        s_lastConfiguredPreset = themePresetStr;
        const int fromSettings = ThemeIndexFromId(themePresetStr);
        if (fromSettings >= 0) {
            Wh_SetIntValue(kThemeValueName, fromSettings);
        }
    }

    const int theme = Wh_GetIntValue(kThemeValueName, -1);
    if (theme >= 0 && theme < kCustomThemeIndex) {
        next.themePreset = static_cast<ThemePreset>(theme);
        applyPreset(next, theme);
    } else if (theme >= kCustomThemeIndex || EqualsNoCase(themePresetStr, L"custom")) {
        // Explicit Custom: the hex fields are authoritative, defaults included.
        next.themePreset = ThemePreset::Custom;
        next.pillBgColor = ColorFromHex(GetStringSettingCopy(L"Themes.PillBgColor"),
                                        D2D1::ColorF(0.031f, 0.031f, 0.039f, 1.0f));
        next.textPrimaryColor = ColorFromHex(GetStringSettingCopy(L"Themes.TextPrimaryColor"),
                                             D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f));
        next.textSecondaryColor = ColorFromHex(GetStringSettingCopy(L"Themes.TextSecondaryColor"),
                                               D2D1::ColorF(0.608f, 0.608f, 0.647f, 1.0f));
        next.contourBorderColor = ColorFromHex(GetStringSettingCopy(L"Themes.ContourBorderHex"),
                                               D2D1::ColorF(0.118f, 0.118f, 0.133f, 1.0f));
    } else {
        const int fromSettings = ThemeIndexFromId(themePresetStr);
        const int presetIdx = (fromSettings >= 0 && fromSettings < kCustomThemeIndex) ? fromSettings : 0;
        next.themePreset = static_cast<ThemePreset>(presetIdx);
        applyPreset(next, presetIdx);
    }

    // Graphite inherits the old Fluent theme's auto-translucency: it is the
    // neutral Windows 11 grey, and it reads best when the desktop shows through
    // a little. The rest of the palettes are opaque unless the user says so.
    next.graphiteAutoOpacity = next.themePreset == ThemePreset::Graphite &&
        UseGraphiteAutoOpacity(settingOpacity, localOpacity);
    if (next.graphiteAutoOpacity) next.pillOpacity = 0.88f;

    next.borderMergedMode = Wh_GetIntSetting(L"Appearance.BorderMergedMode") != 0;
    next.autoHideFullscreen = Wh_GetIntSetting(L"Behavior.AutoHideFullscreen") != 0;
    next.alwaysOnTop = Wh_GetIntSetting(L"Behavior.AlwaysOnTop") != 0;
    next.unhideOnHover = Wh_GetIntSetting(L"Behavior.UnhideOnHover") != 0;
    next.autoHideIdleSeconds = ParseIdleHideSeconds(GetStringSettingCopy(L"Behavior.AutoHideIdleSeconds"));
    const int hoverConfigured = Wh_GetIntSetting(L"Behavior.ExpandOnHover") != 0;
    const int hoverBase = Wh_GetIntValue(L"PulseHoverSettingBase", -1);
    if (hoverBase != hoverConfigured) {
        if (hoverBase >= 0) Wh_SetIntValue(L"ExpandOnHoverOverride", -1);
        Wh_SetIntValue(L"PulseHoverSettingBase", hoverConfigured);
    }
    next.expandOnHover = EffectiveHover(hoverConfigured, Wh_GetIntValue(L"ExpandOnHoverOverride", -1));
    LoadHiddenAppsSetting();
    {
        const int configured = Wh_GetIntSetting(L"Modules.HardwareMonitorModule") != 0;
        const int previous = Wh_GetIntValue(L"LiteHardwareOverrideBase", -1);
        if (previous != configured) {
            Wh_SetIntValue(L"LiteHardwareOverrideBase", configured);
            Wh_SetIntValue(L"LiteHardwareOverride", -1);
        }
        const int overrideValue = Wh_GetIntValue(L"LiteHardwareOverride", -1);
        next.hardwareMonitorModule = overrideValue < 0 ? configured != 0 : overrideValue != 0;
    }
    auto liteTabSetting=[](const wchar_t* key,const wchar_t* valueKey,const wchar_t* baseKey) {
        const int base=Wh_GetIntSetting(key)!=0;
        if(Wh_GetIntValue(baseKey,-1)!=base){Wh_SetIntValue(baseKey,base);Wh_SetIntValue(valueKey,-1);}
        const int stored=Wh_GetIntValue(valueKey,-1);
        return (stored<0?base:stored)!=0;
    };
    next.liteControls=liteTabSetting(L"Modules.LiteControls",L"LiteControlsOverride",L"LiteControlsBase");
    next.liteMixer=liteTabSetting(L"Modules.LiteMixer",L"LiteMixerOverride",L"LiteMixerBase");
    next.liteDevices=liteTabSetting(L"Modules.LiteDevices",L"LiteDevicesOverride",L"LiteDevicesBase");
    const std::wstring borderModeStr = GetStringSettingCopy(L"Themes.ContourBorderMode");
    if (EqualsNoCase(borderModeStr, L"borderless")) {
        next.contourBorderMode = ContourBorderMode::Borderless;
        next.contourBorderEnabled = false;
    } else if (EqualsNoCase(borderModeStr, L"auto")) {
        next.contourBorderMode = ContourBorderMode::Auto;
        next.contourBorderEnabled = true;
    } else if (EqualsNoCase(borderModeStr, L"default")) {
        next.contourBorderMode = ContourBorderMode::Default;
        next.contourBorderEnabled = true;
    } else {
        next.contourBorderEnabled = true;  // no such setting; the mode dropdown drives this
        next.contourBorderMode = next.contourBorderEnabled ? ContourBorderMode::Default : ContourBorderMode::Borderless;
    }
    next.clockAccentGlow = Wh_GetIntSetting(L"Themes.ClockAccentGlow") != 0;
    if ((g_autoHiddenParked.load() && (next.autoHideIdleSeconds == 0 || next.unhideOnHover)) ||
        (g_manuallyHidden.load() && !next.hideShowHotkeyEnabled)) {
        g_autoHiddenParked = false;
        g_manuallyHidden = false;
        g_hotkeyUnhideUntil.store(NowSeconds() + (next.autoHideIdleSeconds > 0 ? next.autoHideIdleSeconds : 6.0));
        if (g_hwnd) PostMessageW(g_hwnd, WM_APP_NEW_EVENT, 0, 0);
    }

    // Privacy Indicators: unified reading with complete fallback to legacy keys
    next.privacyDots = Wh_GetIntSetting(L"Indicators.PrivacyDots") != 0;
    next.privacyDotsMic = Wh_GetIntSetting(L"Indicators.PrivacyDotsMic") != 0;
    next.privacyDotsCam = Wh_GetIntSetting(L"Indicators.PrivacyDotsCam") != 0;
    next.privacyDotsPulse = true;  // no such setting; pulsing is always on

    std::wstring micHexStr = GetStringSettingWithFallback(L"Indicators.PrivacyDotsMicHex", L"Indicators.MicDotHex", L"Modules.PrivacyDotsMicHex");
    next.privacyDotsMicHex = ColorFromHex(micHexStr, D2D1::ColorF(1.0f, 0.584f, 0.0f, 1.0f));

    std::wstring camHexStr = GetStringSettingWithFallback(L"Indicators.PrivacyDotsCamHex", L"Indicators.CamDotHex", L"Modules.PrivacyDotsCamHex");
    next.privacyDotsCamHex = ColorFromHex(camHexStr, D2D1::ColorF(0.204f, 0.780f, 0.349f, 1.0f));

    // Compatibility aliases: always keep in sync


    // RU Lite: secondary modules are unavailable, including stored menu overrides.
    {
        const int configured = Wh_GetIntSetting(L"Behavior.RememberLastTab") != 0;
        const int previous = Wh_GetIntValue(L"LiteRememberTabOverrideBase", -1);
        if (previous != configured) {
            Wh_SetIntValue(L"LiteRememberTabOverrideBase", configured);
            Wh_SetIntValue(L"LiteRememberTabOverride", -1);
        }
        const int overrideValue = Wh_GetIntValue(L"LiteRememberTabOverride", -1);
        next.rememberLastTab = overrideValue < 0 ? configured != 0 : overrideValue != 0;
    }
    next.quickMic = Wh_GetIntSetting(L"Behavior.QuickMic") != 0;
    next.dragEnabled = Wh_GetIntSetting(L"Behavior.DragEnabled") != 0;
    next.hoverDelayMs = ClampInt(Wh_GetIntSetting(L"Behavior.InstantHoverDelayMs"), 0, 1000);
    ApplyPulseProfile(next, GetStringSettingCopy(L"Animations.Profile"));
    g_spectrumBandsNeeded.store(next.spectrumStyle == SpectrumStyle::Orb ||
                                    next.spectrumStyle == SpectrumStyle::Plasma,
                                std::memory_order_relaxed);

    // Compare-then-publish under one lock so the change flags describe exactly
    // the transition we are about to commit. Two LoadSettings() calls can run
    // concurrently (settings thread vs. tray menu on the render thread); without
    // this, both could read the same "old" values and each decide a hotkey
    // re-registration was needed, or neither would.
    bool hotkeySettingChanged = false;
    bool backdropChanged = false;
    bool capsLockChanged = false;
    {
        std::lock_guard lock(g_settingsMutex);
        capsLockChanged = next.capsLock != g_settings.capsLock;
        hotkeySettingChanged =
            next.hideShowHotkeyEnabled != g_settings.hideShowHotkeyEnabled ||
            next.hideShowModifiers != g_settings.hideShowModifiers ||
            next.hideShowVk != g_settings.hideShowVk ||
            next.micMuteModifiers != g_settings.micMuteModifiers ||
            next.micMuteVk != g_settings.micMuteVk;
        backdropChanged =
            next.backdropMaterial != g_settings.backdropMaterial ||
            std::fabs(next.backdropTint - g_settings.backdropTint) > 0.001f ||
            std::fabs(next.backdropFillAlpha - g_settings.backdropFillAlpha) > 0.001f ||
            next.alwaysOnTop != g_settings.alwaysOnTop;
        g_settings = std::move(next);
        g_publishedSettings = std::make_shared<const Settings>(g_settings);
    }
    g_layoutDirty = true;
    // Installs or removes WH_KEYBOARD_LL to match. The keyboard thread would pick
    // this up on its next backstop tick anyway; this just makes it immediate.
    if (capsLockChanged) {
        NotifyKeyboardThreadSettingChanged();
    }
    // g_hwnd only exists once RenderThreadProc has created the overlay window;
    // the very first LoadSettings() call (at mod init, before StartThreads())
    // runs with g_hwnd still null, so ApplyHideShowHotkey() no-ops there and
    // RenderThreadProc does the initial registration itself right after
    // CreateWindowExW. Every later call (e.g. from WhTool_ModSettingsChanged)
    // re-registers live so hotkey edits apply without a mod restart.
    // Posted, not called: UnregisterHotKey / RegisterHotKey fail with
    // ERROR_WINDOW_OF_OTHER_THREAD from this thread, which left the old
    // combination registered, the new one never registered, and the bookkeeping
    // flag claiming otherwise -- so switching the hotkey off never released it.
    if (hotkeySettingChanged) {
        if (g_hwnd) {
            PostMessageW(g_hwnd, WM_APP_APPLY_HOTKEY, 0, 0);
        }
    }
    // Same story for the backdrop: no-ops before the window exists, and applies
    // live afterwards so switching blur/acrylic needs no mod restart.
    if (backdropChanged && g_hwnd) {
        PostMessageW(g_hwnd, WM_APP_APPLY_BACKDROP, 0, 0);
    }
}

void EnableBlurBehind(HWND hwnd) {
    DWM_BLURBEHIND blur = {};
    blur.dwFlags = DWM_BB_ENABLE;
    blur.fEnable = FALSE;
    DwmEnableBlurBehindWindow(hwnd, &blur);
}

// ── Backdrop material (#59) ──────────────────────────────────────────────────
// The blur / acrylic is composed by DWM (see DwmBackdrop); this namespace only holds
// the screen-clip helpers the island yields to.
namespace Backdrop {

// True while the foreground window belongs to the Snipping Tool / screen clip UI.
bool ScreenClipUiActive() {
    HWND fg = GetForegroundWindow();
    if (!fg) return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(fg, &pid);
    if (!pid) return false;
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!h) return false;
    wchar_t path[MAX_PATH] = {};
    DWORD n = MAX_PATH;
    bool hit = false;
    if (QueryFullProcessImageNameW(h, 0, path, &n)) {
        const wchar_t* name = wcsrchr(path, L'\\');
        name = name ? name + 1 : path;
        hit = _wcsicmp(name, L"SnippingTool.exe") == 0 ||
              _wcsicmp(name, L"ScreenClippingHost.exe") == 0;
    }
    CloseHandle(h);
    return hit;
}

// While the Snipping Tool overlay is foreground the island must not raise or
// show itself. Cached for 100 ms since this is checked every frame.
bool ClipUiActiveCached() {
    static std::atomic<ULONGLONG> lastCheck{0};
    static std::atomic<bool> last{false};
    const ULONGLONG now = GetTickCount64();
    if (now - lastCheck.load() >= 100) {
        last.store(ScreenClipUiActive());
        lastCheck.store(now);
    }
    return last.load();
}

}  // namespace Backdrop

// ── DWM backdrop (#59) ───────────────────────────────────────────────────────
// Real Windows blur / acrylic, composed by DWM on the GPU: the island never blurs
// the desktop itself. The accent only applies to a non-layered window, so each pill
// gets a mouse-transparent window just below the layered island, clipped to the
// pill's rounded region with accent flag 0x10 so it does not spill past the corners.
namespace DwmBackdrop {

struct AccentPolicy {
    int accentState;
    int accentFlags;
    DWORD gradientColor;  // ABGR: alpha = tint opacity
    DWORD animationId;
};

struct CompositionAttribData {
    int attrib;
    PVOID data;
    SIZE_T size;
};

using SetWindowCompositionAttribute_t = BOOL(WINAPI*)(HWND, CompositionAttribData*);

constexpr int kAccentDisabled = 0;
constexpr int kAccentEnableBlurBehind = 3;
constexpr int kAccentEnableAcrylicBlurBehind = 4;
constexpr int kWcaAccentPolicy = 19;
constexpr int kWcaTransitionsForcedisabled = 3;
constexpr int kMaxPills = 2;  // split / combined layouts still use one silhouette each
constexpr wchar_t kClassName[] = L"DynamicIslandBackdrop";

struct Slot {
    HWND hwnd = nullptr;
    int x = 0, y = 0, w = 0, h = 0;  // last placed rect (screen px)
    int radius = -1;                 // last region corner radius
    int lift = -1;                   // last region top lift (notch: flat top)
    bool visible = false;
    bool topMost = false;
    int accentState = -1;
    DWORD accentColor = 0;
};

Slot g_slots[kMaxPills];
SetWindowCompositionAttribute_t g_setWca = nullptr;
bool g_resolved = false;
bool g_supported = false;  // API present and Windows 10 1803 or newer
bool g_classRegistered = false;

// Last Sync signature so idle presents that redraw content skip SetWindowPos work.
struct SyncFingerprint {
    HWND island = nullptr;
    POINT origin = {0, 0};
    int count = 0;
    int material = -1;
    DWORD color = 0;
    int state = -1;
    bool notch = false;
    int x[kMaxPills] = {};
    int y[kMaxPills] = {};
    int w[kMaxPills] = {};
    int h[kMaxPills] = {};
    int radius[kMaxPills] = {};
    int lift[kMaxPills] = {};
};
SyncFingerprint g_lastSync = {};

bool WindowsBuildAtLeast(DWORD build) {
    using RtlGetVersion_t = LONG(WINAPI*)(OSVERSIONINFOW*);
    HMODULE nt = GetModuleHandleW(L"ntdll.dll");
    auto fn = nt ? reinterpret_cast<RtlGetVersion_t>(GetProcAddress(nt, "RtlGetVersion")) : nullptr;
    if (!fn) return false;
    OSVERSIONINFOW vi = {};
    vi.dwOSVersionInfoSize = sizeof(vi);
    return fn(&vi) == 0 && vi.dwBuildNumber >= build;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_NCHITTEST:
            return HTTRANSPARENT;  // belt-and-braces with WS_EX_TRANSPARENT
        case WM_ERASEBKGND:
            return 1;  // accent owns the pixels; avoid GDI flash on show/resize
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void Resolve() {
    if (g_resolved) return;
    g_resolved = true;
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    g_setWca = user32 ? reinterpret_cast<SetWindowCompositionAttribute_t>(
                            GetProcAddress(user32, "SetWindowCompositionAttribute"))
                      : nullptr;
    g_supported = g_setWca && WindowsBuildAtLeast(17134);  // acrylic: 1803+
}

// False only on Windows too old for the accent; the island then keeps its solid fill.
bool Available() {
    Resolve();
    return g_supported;
}

DWORD ColorToAccentAbgr(const D2D1_COLOR_F& tint, float tintAlpha) {
    auto to8 = [](float v) {
        return static_cast<DWORD>(std::clamp(static_cast<int>(std::lround(v * 255.0f)), 0, 255));
    };
    DWORD alpha = to8(tintAlpha);
    if (alpha == 0) alpha = 1;  // acrylic rejects a fully transparent tint
    return (alpha << 24) | (to8(tint.b) << 16) | (to8(tint.g) << 8) | to8(tint.r);
}

void DisableTransitions(HWND hwnd) {
    BOOL disable = TRUE;
    CompositionAttribData data = {kWcaTransitionsForcedisabled, &disable, sizeof(disable)};
    g_setWca(hwnd, &data);
}

void ApplyAccent(Slot& s, int state, DWORD color) {
    if (!s.hwnd || !g_setWca) return;
    if (s.accentState == state && s.accentColor == color) return;
    AccentPolicy policy = {};
    policy.accentState = state;
    policy.accentFlags = 0x10;  // clip the accent to the window region
    policy.gradientColor = color;
    CompositionAttribData data = {kWcaAccentPolicy, &policy, sizeof(policy)};
    g_setWca(s.hwnd, &data);
    s.accentState = state;
    s.accentColor = color;
}

void ClearAccent(Slot& s) {
    if (!s.hwnd || !g_setWca) {
        s.accentState = -1;
        s.accentColor = 0;
        return;
    }
    if (s.accentState == kAccentDisabled) return;
    AccentPolicy policy = {};
    policy.accentState = kAccentDisabled;
    CompositionAttribData data = {kWcaAccentPolicy, &policy, sizeof(policy)};
    g_setWca(s.hwnd, &data);
    s.accentState = kAccentDisabled;
    s.accentColor = 0;
}

HWND CreateBackdropWindow(HWND owner) {
    HINSTANCE inst = GetModuleHandleW(nullptr);
    if (!g_classRegistered) {
        WNDCLASSEXW wc = {};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = WndProc;
        wc.hInstance = inst;
        wc.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));  // black = clear for accent
        wc.lpszClassName = kClassName;
        if (!RegisterClassExW(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
            return nullptr;
        }
        g_classRegistered = true;
    }
    // No WS_EX_LAYERED (it would kill the accent); WS_EX_TRANSPARENT passes the mouse.
    // Unowned (hWndParent = nullptr): In Win32, an owned popup window is strictly forced
    // above its owner in the z-order upon owner activation. If owned by the island, calling
    // SetForegroundWindow(island) for the right-click context menu (or Quick Lookup) would
    // bring the backdrop window in front of the island, completely covering the island's
    // content (text, icons, album art) with blur/acrylic. Unowned popups stay behind the island.
    DWORD exStyle = WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT;
    if (CurrentSettings()->alwaysOnTop) exStyle |= WS_EX_TOPMOST;
    HWND hwnd = CreateWindowExW(exStyle, kClassName, L"", WS_POPUP, 0, 0, 16, 16, nullptr, nullptr,
                                inst, nullptr);
    if (!hwnd) return nullptr;
    DisableTransitions(hwnd);
    return hwnd;
}

void HideSlot(Slot& s) {
    if (s.hwnd && s.visible) {
        ClearAccent(s);  // drop GPU blur work while hidden
        ShowWindow(s.hwnd, SW_HIDE);
    }
    s.visible = false;
    // Force a fresh accent apply on the next show — DWM can drop it while hidden.
    s.accentState = -1;
}

void HideAll() {
    for (Slot& s : g_slots) HideSlot(s);
    g_lastSync = {};
}

void DestroyAll() {
    for (Slot& s : g_slots) {
        if (s.hwnd && IsWindow(s.hwnd)) {
            DestroyWindow(s.hwnd);
        }
        s = Slot{};
    }
    g_lastSync = {};
    if (g_classRegistered) {
        UnregisterClassW(kClassName, GetModuleHandleW(nullptr));
        g_classRegistered = false;
    }
}

// Clips the window to the pill; `lift` raises the top so a notch pill gets a flat top.
void UpdateRegion(Slot& s, int w, int h, int radius, int lift) {
    if (s.radius == radius && s.lift == lift && s.w == w && s.h == h) return;
    const int diameter = radius * 2;
    HRGN region = CreateRoundRectRgn(0, -lift, w + 1, h + 1, diameter, diameter);
    if (region && SetWindowRgn(s.hwnd, region, FALSE) == 0) {
        DeleteObject(region);  // the system owns it only when SetWindowRgn succeeds
    }
    s.radius = radius;
    s.lift = lift;
}

void EnsureTopMost(Slot& s, bool wantTopMost) {
    if (!s.hwnd || s.topMost == wantTopMost) return;
    // Style-bit edits alone do not move a window between the topmost bands;
    // SetWindowPos with HWND_TOPMOST / HWND_NOTOPMOST is required.
    SetWindowPos(s.hwnd, wantTopMost ? HWND_TOPMOST : HWND_NOTOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    s.topMost = wantTopMost;
}

// Keeps all active backdrop windows placed immediately behind the island window in the z-order.
// Called around context menu popups and foreground activation so the blur never covers the island.
void EnsureBehind(HWND island) {
    if (!island) return;
    HWND prev = island;
    for (Slot& s : g_slots) {
        if (s.hwnd && s.visible) {
            SetWindowPos(s.hwnd, prev, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
            prev = s.hwnd;
        }
    }
}

// Places one backdrop window below `prev`. Only moves it when something changed:
// per-frame SetWindowPos lags on some Windows 10 builds.
void PlaceSlot(Slot& s, HWND prev, int x, int y, int w, int h, int radius, int lift,
               bool wantTopMost) {
    EnsureTopMost(s, wantTopMost);
    UpdateRegion(s, w, h, radius, lift);
    const bool moved = x != s.x || y != s.y || w != s.w || h != s.h;
    const bool stacked = GetWindow(prev, GW_HWNDNEXT) == s.hwnd;
    if (moved || !stacked || !s.visible) {
        UINT flags = SWP_NOACTIVATE | SWP_NOOWNERZORDER;
        if (stacked) flags |= SWP_NOZORDER;
        if (!s.visible) flags |= SWP_SHOWWINDOW;
        SetWindowPos(s.hwnd, prev, x, y, w, h, flags);
    }
    s.x = x;
    s.y = y;
    s.w = w;
    s.h = h;
    s.visible = true;
}

// Called after every presented frame with the island's screen origin and its pills
// (client px, including hover scale) with corner radii.
void Sync(HWND island, POINT origin, const D2D1_RECT_F* rects, const float* radii, int count,
          bool notch, BackdropMaterial material, const D2D1_COLOR_F& tint, float tintAlpha) {
    if (material == BackdropMaterial::None || count <= 0 || !island || !IsWindowVisible(island) ||
        !Available() || Backdrop::ClipUiActiveCached()) {
        HideAll();
        return;
    }
    count = std::min(count, kMaxPills);

    int state = kAccentEnableBlurBehind;
    DWORD color = ColorToAccentAbgr(tint, tintAlpha * 0.22f);  // soft wash so plain blur isn't harsh
    if (material == BackdropMaterial::Acrylic) {
        state = kAccentEnableAcrylicBlurBehind;
        color = ColorToAccentAbgr(tint, tintAlpha);
    }

    // Precompute geometry once so we can early-out when nothing moved.
    struct Geom {
        int x, y, w, h, radius, lift;
        bool valid;
    } geom[kMaxPills] = {};
    for (int i = 0; i < count; ++i) {
        const D2D1_RECT_F& r = rects[i];
        // Inset 1px so the region's hard edge stays hidden behind the island contour.
        constexpr int inset = 1;
        const int x = static_cast<int>(std::lround(origin.x + r.left)) + inset;
        const int y = static_cast<int>(std::lround(origin.y + r.top)) + (notch ? 0 : inset);
        const int right = static_cast<int>(std::lround(origin.x + r.right)) - inset;
        const int bottom = static_cast<int>(std::lround(origin.y + r.bottom)) - inset;
        const int w = right - x;
        const int h = bottom - y;
        if (w < 4 || h < 4) {
            geom[i].valid = false;
            continue;
        }
        int radius = static_cast<int>(std::lround(radii[i])) - inset;
        radius = std::clamp(radius, 0, std::min(w, h) / 2);
        geom[i] = {x, y, w, h, radius, notch ? radius : 0, true};
    }

    const bool wantTopMost = CurrentSettings()->alwaysOnTop;
    bool unchanged = g_lastSync.island == island && g_lastSync.origin.x == origin.x &&
                     g_lastSync.origin.y == origin.y && g_lastSync.count == count &&
                     g_lastSync.material == static_cast<int>(material) &&
                     g_lastSync.color == color && g_lastSync.state == state &&
                     g_lastSync.notch == notch;
    if (unchanged && count > 0 && g_slots[0].hwnd && g_slots[0].visible) {
        // If another always-on-top window slipped between the island and its backdrop, restack.
        if (GetWindow(island, GW_HWNDNEXT) != g_slots[0].hwnd) {
            unchanged = false;
        }
    }
    if (unchanged) {
        for (int i = 0; i < count; ++i) {
            if (!geom[i].valid) {
                if (g_slots[i].visible) {
                    unchanged = false;
                    break;
                }
                continue;
            }
            if (g_lastSync.x[i] != geom[i].x || g_lastSync.y[i] != geom[i].y ||
                g_lastSync.w[i] != geom[i].w || g_lastSync.h[i] != geom[i].h ||
                g_lastSync.radius[i] != geom[i].radius || g_lastSync.lift[i] != geom[i].lift ||
                !g_slots[i].visible || g_slots[i].topMost != wantTopMost) {
                unchanged = false;
                break;
            }
        }
    }
    if (unchanged) {
        // Accent can still need a refresh after a settings tick that didn't move geometry.
        for (int i = 0; i < count; ++i) {
            if (geom[i].valid && g_slots[i].hwnd) {
                ApplyAccent(g_slots[i], state, color);
            }
        }
        return;
    }

    HWND prev = island;
    for (int i = 0; i < count; ++i) {
        Slot& s = g_slots[i];
        if (!geom[i].valid) {
            HideSlot(s);
            continue;
        }
        if (!s.hwnd) {
            s.hwnd = CreateBackdropWindow(island);
            s.topMost = wantTopMost;
            if (!s.hwnd) continue;
        }
        ApplyAccent(s, state, color);
        PlaceSlot(s, prev, geom[i].x, geom[i].y, geom[i].w, geom[i].h, geom[i].radius,
                  geom[i].lift, wantTopMost);
        prev = s.hwnd;
    }
    for (int i = count; i < kMaxPills; ++i) HideSlot(g_slots[i]);

    g_lastSync.island = island;
    g_lastSync.origin = origin;
    g_lastSync.count = count;
    g_lastSync.material = static_cast<int>(material);
    g_lastSync.color = color;
    g_lastSync.state = state;
    g_lastSync.notch = notch;
    for (int i = 0; i < kMaxPills; ++i) {
        if (i < count && geom[i].valid) {
            g_lastSync.x[i] = geom[i].x;
            g_lastSync.y[i] = geom[i].y;
            g_lastSync.w[i] = geom[i].w;
            g_lastSync.h[i] = geom[i].h;
            g_lastSync.radius[i] = geom[i].radius;
            g_lastSync.lift[i] = geom[i].lift;
        } else {
            g_lastSync.x[i] = g_lastSync.y[i] = g_lastSync.w[i] = g_lastSync.h[i] = 0;
            g_lastSync.radius[i] = g_lastSync.lift[i] = 0;
        }
    }
}

}  // namespace DwmBackdrop

// The backdrop picks up a material or tint change on the next frame; turning it
// off hides the DWM windows immediately so the blur does not linger a frame.
void ApplyBackdropMaterial(HWND) {
    if (CurrentSettings()->backdropMaterial == BackdropMaterial::None) {
        DwmBackdrop::HideAll();
    }
    g_layoutDirty = true;
}

// Always unregisters before registering so a settings change never leaks the
// previous hotkey. Safe to call before the overlay window exists (no-ops).
void ApplyHideShowHotkey() {
    // Quick Lookup shares this entry point so both hotkeys are registered,
    // re-registered and released in the same places (render thread only).
    ApplyMicMuteHotkey();
    if (!g_hwnd) {
        return;
    }

    if (g_hotkeyRegistered) {
        UnregisterHotKey(g_hwnd, ID_HIDE_SHOW_HOTKEY);
        g_hotkeyRegistered = false;
    }

    if (CurrentSettings()->hideShowHotkeyEnabled) {
        if (RegisterHotKey(g_hwnd, ID_HIDE_SHOW_HOTKEY, CurrentSettings()->hideShowModifiers,
                           CurrentSettings()->hideShowVk)) {
            g_registeredHotkeyModifiers = CurrentSettings()->hideShowModifiers;
            g_registeredHotkeyVk = CurrentSettings()->hideShowVk;
            g_hotkeyRegistered = true;
        } else {
            Wh_Log(L"Failed to register hide/show hotkey (error %lu).", GetLastError());
        }
    }
    if (!g_hotkeyRegistered && g_manuallyHidden.exchange(false)) {
        PostMessageW(g_hwnd, WM_APP_NEW_EVENT, 0, 0);
    }
}


RECT GetAnchorWorkRect(HMONITOR* outMonitor = nullptr) {
    HMONITOR selectedMonitor = GetAnchorMonitor();
    if (outMonitor) {
        *outMonitor = selectedMonitor;
    }
    MONITORINFO mi = {sizeof(mi)};
    GetMonitorInfoW(selectedMonitor, &mi);
    return mi.rcWork;
}

// Vertical offset for the island's current size (#83).
//
// One Offset Y forced a compromise: a value that tucks the idle pill up near the
// screen edge leaves the expanded dashboard awkward to reach, and vice versa.
// With the separate offset enabled, Offset Y becomes the collapsed value and
// OffsetYExpanded the expanded one, and the island *eases* between them in step
// with the expansion itself rather than snapping at some threshold.
//
// windowHeight is the layered window's height, which carries kRenderPadY on both
// edges, so the pill's own height is recovered before measuring how expanded it
// is.
int ResolveOffsetY(float windowHeight) {
    if (!CurrentSettings()->separateExpandedOffsetY) {
        return CurrentSettings()->offsetY;
    }

    const float scale = std::max(0.05f, CurrentSettings()->sizeScale);
    const float pillHeight = std::max(0.0f, windowHeight - kRenderPadY * 2.0f) / scale;

    // Collapsed alert pills are ~44px tall in content space; the expanded
    // dashboard is MediaLayout::kExpandedHeight.
    constexpr float kCollapsedHeight = 44.0f;
    const float span = MediaLayout::kExpandedHeight - kCollapsedHeight;
    const float t = (span <= 1.0f) ? 0.0f
                                   : Clamp((pillHeight - kCollapsedHeight) / span, 0.0f, 1.0f);

    const float collapsed = static_cast<float>(CurrentSettings()->offsetY);
    const float expanded = static_cast<float>(CurrentSettings()->offsetYExpanded);
    return static_cast<int>(std::lround(collapsed + (expanded - collapsed) * t));
}

// Where the layered window's top-left goes for a pill `pillWidth` px wide.
// *subX receives the pill's fractional left edge (0..1) so the renderer can draw
// at the exact float position. Snapping to whole pixels made the pill's centre
// wobble ~1px while its width animated.
POINT ComputeOverlayOrigin(int height, float pillWidth, float* subX) {
    RECT work = GetAnchorWorkRect();
    const bool flushTop = CurrentSettings()->notchStyle || CurrentSettings()->borderMergedMode;
    const float workW = static_cast<float>(work.right - work.left);

    float pillLeft = work.left + (workW - pillWidth) * 0.5f;
    int y = flushTop ? work.top : (work.top + 8);

    switch (CurrentSettings()->position) {
        case Position::TopLeft:
            pillLeft = work.left + 16.0f;
            break;
        case Position::TopRight:
            pillLeft = work.right - pillWidth - 16.0f;
            break;
        case Position::BottomCenter:
            y = work.bottom - height - 40;
            break;
        case Position::BottomLeft:
            pillLeft = work.left + 16.0f;
            y = work.bottom - height - 40;
            break;
        case Position::BottomRight:
            pillLeft = work.right - pillWidth - 16.0f;
            y = work.bottom - height - 40;
            break;
        case Position::TopCenter:
        default:
            break;
    }

    pillLeft += static_cast<float>(CurrentSettings()->offsetX);
    const float windowLeft = pillLeft - kRenderPadX;
    const float windowLeftFloor = std::floor(windowLeft);
    if (subX) {
        *subX = windowLeft - windowLeftFloor;
    }

    y += ResolveOffsetY(static_cast<float>(height));
    return POINT{static_cast<LONG>(windowLeftFloor), static_cast<LONG>(y)};
}

// ── Fixed stage ──────────────────────────────────────────────────────────────
// The layered window is one fixed size (the largest pill the island can draw) and
// the pill animates inside it. The window never resizes or moves while animating.
// Split layouts (two alert pills) are the widest case, Quick Lookup the tallest.
constexpr float kStageContentWidth = 880.0f;   // content px, multiplied by sizeScale
constexpr float kStageContentHeight = 320.0f;

// Set to false to force a full repaint every frame (useful if you ever see ghosting).
constexpr bool kUseDirtyRect = true;

struct StageLayout {
    POINT origin = {0, 0};   // screen position of the window
    int width = 0;           // window size in px
    int height = 0;
    float pillLeft = 0.0f;   // pill's left edge inside the window (fractional)
    float pillTop = 0.0f;    // pill's top edge inside the window, before the nudge
};

// Where the pill was last drawn, in client px. Written by Renderer::Render and read
// by WM_NCHITTEST. Both run on the render thread, so no lock is needed.
struct PillClientRect {
    float left = 0.0f, top = 0.0f, right = 0.0f, bottom = 0.0f;
    bool valid = false;
};
constexpr bool ExpandedDragHeaderAt(const PillClientRect& r,float x,float y,float scale) {
    return r.valid && scale>0.f && r.bottom-r.top>56.f*scale &&
           x>=r.left+16.f*scale && x<=r.right-16.f*scale &&
           y>=r.top && y<r.top+18.f*scale;
}
static_assert(ExpandedDragHeaderAt({0.f,0.f,380.f,184.f,true},60.f,10.f,1.f));
static_assert(!ExpandedDragHeaderAt({0.f,0.f,380.f,184.f,true},60.f,22.f,1.f));
static_assert(!ExpandedDragHeaderAt({0.f,0.f,162.f,44.f,true},60.f,10.f,1.f));
PillClientRect g_pillClientRect;
int g_liteDragX = 0, g_liteDragY = 0;
bool g_liteDragCandidate = false, g_liteDragging = false, g_liteDragKeepExpanded = false;
bool g_liteDragConsumeClick = false;
bool g_liteDragPositionPending = false;
bool g_liteFrozenBackdropHidden = false;
POINT g_liteDragStart{}, g_liteDragBase{}, g_liteDragMin{}, g_liteDragMax{};

void FinishLiteDrag(HWND hwnd, bool save) {
    const bool moved = g_liteDragging;
    g_liteDragCandidate = g_liteDragging = g_liteDragKeepExpanded = g_liteDragConsumeClick = false;
    g_liteDragPositionPending = false;
    if (g_liteFrozenBackdropHidden) {
        g_liteFrozenBackdropHidden = false;
        g_forceFullPaint = true;
    }
    if (moved && save) {
        Wh_SetIntValue(L"LiteDragX", g_liteDragX);
        Wh_SetIntValue(L"LiteDragY", g_liteDragY);
    }
    if (GetCapture() == hwnd) ReleaseCapture();
    g_layoutDirty = true;
}
void ResetLitePosition() {
    g_liteDragX = g_liteDragY = 0;
    Wh_SetIntValue(L"LiteDragX", 0);
    Wh_SetIntValue(L"LiteDragY", 0);
    g_layoutDirty = true;
}
float g_splitBoundary = 0.0f;  // client coordinates, render thread

// The island always uses the fixed stage; the backdrop is painted by separate DWM
// windows (see DwmBackdrop) and does not depend on the window size.
inline bool UsesFixedStage(const Settings&) {
    return true;
}

StageLayout ComputeStageLayout(const Settings& settings, float pillW, float pillH) {
    StageLayout s;
    const bool flushTop = settings.notchStyle || settings.borderMergedMode;
    pillW = std::max(pillW, 0.0f);

    if (!UsesFixedStage(settings)) {
        // Legacy path, identical to what Render() did before.
        s.height = std::max(1, static_cast<int>(std::ceil(pillH + kRenderPadY * 2.0f)));
        float subX = 0.0f;
        s.origin = ComputeOverlayOrigin(s.height, pillW, &subX);
        s.width = std::max(1, static_cast<int>(std::ceil(pillW + subX + kRenderPadX * 2.0f)));
        s.pillLeft = kRenderPadX + subX;
        s.pillTop = flushTop ? 0.0f : kRenderPadY;
        return s;
    }

    const RECT work = GetAnchorWorkRect();
    const int workW = work.right - work.left;
    s.width = static_cast<int>(std::ceil(kStageContentWidth * settings.sizeScale + kRenderPadX * 2.0f));
    s.height = static_cast<int>(std::ceil(kStageContentHeight * settings.sizeScale + kRenderPadY * 2.0f));

    // Horizontal: the stage is anchored, and the pill sits inside it the same way
    // the old window-per-pill code anchored it on screen.
    switch (settings.position) {
        case Position::TopLeft:
        case Position::BottomLeft:
            s.origin.x = work.left + 16 - static_cast<int>(kRenderPadX);
            s.pillLeft = kRenderPadX;
            break;
        case Position::TopRight:
        case Position::BottomRight:
            s.origin.x = work.right - 16 + static_cast<int>(kRenderPadX) - s.width;
            s.pillLeft = static_cast<float>(s.width) - kRenderPadX - pillW;
            break;
        default:  // centered
            s.origin.x = work.left + (workW - s.width) / 2;
            s.pillLeft = (static_cast<float>(s.width) - pillW) * 0.5f;
            break;
    }
    s.origin.x += settings.offsetX + g_liteDragX;

    // Vertical. Bottom positions keep the pill's bottom edge fixed, so it grows upward.
    const int offsetY = ResolveOffsetY(pillH + kRenderPadY * 2.0f);
    if (IsBottomPosition(settings.position)) {
        s.origin.y = work.bottom - s.height - 40 + offsetY;
        s.pillTop = static_cast<float>(s.height) - kRenderPadY - pillH;
    } else {
        s.origin.y = (flushTop ? work.top : work.top + 8) + offsetY;
        s.pillTop = flushTop ? 0.0f : kRenderPadY;
    }
    s.origin.y += g_liteDragY;
    // Restrict visible content, not the transparent layer, to the monitor.
    if (pillW <= work.right - work.left) {
        const int lo = work.left - static_cast<int>(std::floor(s.pillLeft));
        const int hi = work.right - static_cast<int>(std::ceil(s.pillLeft + pillW));
        if (lo <= hi) s.origin.x = ClampInt(s.origin.x, lo, hi);
    }
    if (pillH <= work.bottom - work.top) {
        const int lo = work.top - static_cast<int>(std::floor(s.pillTop));
        const int hi = work.bottom - static_cast<int>(std::ceil(s.pillTop + pillH));
        if (lo <= hi) s.origin.y = ClampInt(s.origin.y, lo, hi);
    }
    return s;
}

// z-order / owner / backdrop-region upkeep only. Position and size are NOT touched
// here: UpdateLayeredWindow sets them together with the new pixels, so the window
// never moves or resizes in a separate step from its content.
void ApplyOverlayZOrder(HWND hwnd, int width, int height) {
    HWND zOrder = CurrentSettings()->alwaysOnTop ? HWND_TOPMOST : HWND_NOTOPMOST;

    // Yield to the screen-clip overlay.
    const bool yieldToClipUi = Backdrop::ClipUiActiveCached();
    SetWindowPos(hwnd, yieldToClipUi ? nullptr : zOrder, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER |
                     (yieldToClipUi ? SWP_NOZORDER : SWP_SHOWWINDOW));
    if (!yieldToClipUi) {
        DwmBackdrop::EnsureBehind(hwnd);
    }
}

// Windows' own shell surfaces are all WS_EX_TOPMOST, and they are *supposed* to
// sit above the island. Raising ourselves over the Start menu, the notification
// centre, the volume OSD, Task View, a popup menu or a tooltip would be a bug,
// not a fix, so these classes are never treated as something to reclaim from.
bool IsShellOwnedWindow(HWND hwnd) {
    wchar_t className[128] = {};
    if (GetClassNameW(hwnd, className, ARRAYSIZE(className)) <= 0) {
        // Unknown, so treat it as shell-owned and leave the z-order alone.
        return true;
    }

    static const wchar_t* const kShellClasses[] = {
        L"Windows.UI.Core.CoreWindow",              // Start, Action Center, Search
        L"Xaml_WindowedPopupClass",                 // WinUI flyouts and popups
        L"Shell_TrayWnd",                           // taskbar
        L"Shell_SecondaryTrayWnd",                  // taskbar on other monitors
        L"TopLevelWindowForOverflowXamlIsland",     // taskbar overflow
        L"MultitaskingViewFrame",                   // Task View
        L"ForegroundStaging",                       // Task View staging
        L"XamlExplorerHostIslandWindow",            // Windows 11 task switcher
        L"TaskSwitcherWnd", L"TaskSwitchWnd",      // older Windows switchers
        L"#32768",                                  // popup menus
        L"tooltips_class32",                        // tooltips
        L"NarratorHelperWindow",
    };

    for (const wchar_t* candidate : kShellClasses) {
        if (_wcsicmp(className, candidate) == 0) {
            return true;
        }
    }
    return false;
}

// Re-asserts the island's place in the topmost band when another always-on-top
// window has been raised over it (PowerToys' bar, taskbar mods, other
// overlays). PositionOverlayWindow only runs on a resize or an explicit layout
// change, so without this the island stayed buried until the next one.
//
// Deliberately conservative: shell surfaces are ignored, a slight clip does not
// count, and we only act when we are still in the topmost band ourselves. That
// keeps this from turning into a z-order tug-of-war or from stealing focus
// surfaces away from Windows.
void EnsureTopmost(HWND hwnd, const RECT* pillScreenRect = nullptr) {
    if (!CurrentSettings()->alwaysOnTop || !IsWindow(hwnd) || !IsWindowVisible(hwnd)) {
        return;
    }
    if (Backdrop::ClipUiActiveCached()) {
        return;
    }

    // If we are not topmost at all, PositionOverlayWindow owns fixing that;
    // walking the whole z-order from a demoted position would be expensive.
    if ((GetWindowLongW(hwnd, GWL_EXSTYLE) & WS_EX_TOPMOST) == 0) {
        return;
    }

    RECT islandRect = {};
    if (pillScreenRect && !IsRectEmpty(pillScreenRect)) {
        islandRect = *pillScreenRect;  // the stage is mostly empty, so test the pill only
    } else if (!GetWindowRect(hwnd, &islandRect)) {
        return;
    }

    const long islandArea = std::max(1L, (islandRect.right - islandRect.left) *
                                             (islandRect.bottom - islandRect.top));
    // Require a real overlap, not a one-pixel graze.
    const long minOverlapArea = std::max(256L, islandArea / 8);

    bool covered = false;
    for (HWND above = GetWindow(hwnd, GW_HWNDPREV); above != nullptr;
         above = GetWindow(above, GW_HWNDPREV)) {
        if (above == hwnd) {
            continue;
        }
        // Everything above a topmost window is itself topmost, so reaching a
        // non-topmost window means we are already at the top of that band.
        if ((GetWindowLongW(above, GWL_EXSTYLE) & WS_EX_TOPMOST) == 0) {
            break;
        }
        if (!IsWindowVisible(above) || IsIconic(above) || IsShellOwnedWindow(above)) {
            continue;
        }

        RECT otherRect = {};
        RECT intersection = {};
        if (GetWindowRect(above, &otherRect) &&
            IntersectRect(&intersection, &islandRect, &otherRect)) {
            const long overlap = (intersection.right - intersection.left) *
                                 (intersection.bottom - intersection.top);
            if (overlap >= minOverlapArea) {
                covered = true;
                break;
            }
        }
    }

    if (covered) {
        SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
        DwmBackdrop::EnsureBehind(hwnd);
    }
}

RECT GetIslandDockRect() {
    RECT work = GetAnchorWorkRect();
    const float scale = CurrentSettings()->sizeScale;
    const int dockWidth = static_cast<int>(std::max(280.0f, 340.0f * scale));
    const int dockHeight = static_cast<int>(std::max(48.0f, 56.0f * scale));
    const bool flushTop = CurrentSettings()->notchStyle || CurrentSettings()->borderMergedMode;

    int x = work.left + (work.right - work.left - dockWidth) / 2;
    int y = flushTop ? work.top : (work.top + 8);

    switch (CurrentSettings()->position) {
        case Position::TopLeft:
            x = work.left + 16;
            y = flushTop ? work.top : (work.top + 8);
            break;
        case Position::TopRight:
            x = work.right - dockWidth - 16;
            y = flushTop ? work.top : (work.top + 8);
            break;
        case Position::BottomCenter:
            x = work.left + (work.right - work.left - dockWidth) / 2;
            y = work.bottom - dockHeight - 40;
            break;
        case Position::BottomLeft:
            x = work.left + 16;
            y = work.bottom - dockHeight - 40;
            break;
        case Position::BottomRight:
            x = work.right - dockWidth - 16;
            y = work.bottom - dockHeight - 40;
            break;
        case Position::TopCenter:
        default:
            break;
    }

    x += CurrentSettings()->offsetX + g_liteDragX;
    // The dock rect is the hover target for a hidden island, which is always in
    // its collapsed state, so it follows the collapsed offset.
    y += CurrentSettings()->offsetY + g_liteDragY;
    x = ClampInt(x, work.left, std::max(work.left, work.right - dockWidth));
    y = ClampInt(y, work.top, std::max(work.top, work.bottom - dockHeight));

    RECT r;
    r.left = x;
    r.right = x + dockWidth;
    if (IsBottomPosition(CurrentSettings()->position)) {
        r.top = y;
        r.bottom = std::max(static_cast<int>(work.bottom), y + dockHeight + 20);
    } else {
        r.top = y;
        r.bottom = y + dockHeight;
    }
    return r;
}

bool DecodeImageBytesToPixels(const std::vector<uint8_t>& bytes, BitmapPixels* outPixels) {
    if (!outPixels || bytes.empty()) {
        return false;
    }

    ComPtr<IWICImagingFactory> factory;
    HRESULT hr = CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                  IID_PPV_ARGS(&factory));
    if (FAILED(hr)) {
        return false;
    }

    HGLOBAL mem = GlobalAlloc(GMEM_MOVEABLE, bytes.size());
    if (!mem) {
        return false;
    }

    void* locked = GlobalLock(mem);
    if (!locked) {
        GlobalFree(mem);
        return false;
    }
    memcpy(locked, bytes.data(), bytes.size());
    GlobalUnlock(mem);

    ComPtr<IStream> stream;
    hr = CreateStreamOnHGlobal(mem, TRUE, &stream);
    if (FAILED(hr)) {
        GlobalFree(mem);
        return false;
    }

    ComPtr<IWICBitmapDecoder> decoder;
    hr = factory->CreateDecoderFromStream(stream.Get(), nullptr, WICDecodeMetadataCacheOnLoad,
                                          &decoder);
    if (FAILED(hr)) {
        return false;
    }

    ComPtr<IWICBitmapFrameDecode> frame;
    hr = decoder->GetFrame(0, &frame);
    if (FAILED(hr)) {
        return false;
    }

    ComPtr<IWICFormatConverter> converter;
    hr = factory->CreateFormatConverter(&converter);
    if (FAILED(hr)) {
        return false;
    }

    hr = converter->Initialize(frame.Get(), GUID_WICPixelFormat32bppPBGRA,
                               WICBitmapDitherTypeNone, nullptr, 0.0,
                               WICBitmapPaletteTypeCustom);
    if (FAILED(hr)) {
        return false;
    }

    UINT width = 0;
    UINT height = 0;
    converter->GetSize(&width, &height);
    if (!width || !height || width > 2048 || height > 2048) {
        return false;
    }

    BitmapPixels pixels;
    pixels.width = width;
    pixels.height = height;
    pixels.bgra.resize(static_cast<size_t>(width) * height * 4);

    hr = converter->CopyPixels(nullptr, width * 4,
                               static_cast<UINT>(pixels.bgra.size()),
                               pixels.bgra.data());
    if (FAILED(hr)) {
        return false;
    }

    struct Bucket {
        uint32_t count = 0;
        uint32_t r = 0;
        uint32_t g = 0;
        uint32_t b = 0;
        uint32_t satSum = 0;  // accumulated saturation for vibrancy-weighted winner
    };

    std::array<Bucket, 16 * 16 * 16> buckets{};
    for (size_t i = 0; i + 3 < pixels.bgra.size(); i += 4) {
        const uint8_t alpha = pixels.bgra[i + 3];
        const uint8_t blue  = pixels.bgra[i + 0];
        const uint8_t green = pixels.bgra[i + 1];
        const uint8_t red   = pixels.bgra[i + 2];
        if (alpha < 32) {
            continue;
        }

        const int maxc = std::max({red, green, blue});
        const int minc = std::min({red, green, blue});
        const int luminance = (54 * red + 183 * green + 19 * blue) / 256;
        const int saturation = maxc - minc;
        // Reject near-black, near-white, and near-gray pixels.
        // Raise luminance floor slightly (36 instead of 28) so very dark-but-colorful
        // pixels don't swamp vibrancy scoring on dark-mood album art.
        if (luminance < 36 || luminance > 220 || saturation < 28) {
            continue;
        }

        const size_t bucketIndex = ((red >> 4) << 8) | ((green >> 4) << 4) | (blue >> 4);
        Bucket& bucket = buckets[bucketIndex];
        const uint32_t weight = 1 + static_cast<uint32_t>(saturation / 32);  // stronger vibrancy weight
        bucket.count  += weight;
        bucket.r      += red   * weight;
        bucket.g      += green * weight;
        bucket.b      += blue  * weight;
        bucket.satSum += static_cast<uint32_t>(saturation) * weight;
    }

    // --- Vibrancy-weighted winner selection ---
    // Raw frequency alone lets large muted regions (e.g. a beige background)
    // beat a smaller vivid color that's visually "the" accent.
    // Strategy: collect the top 3 by count, then pick whichever has the
    // highest average saturation — cheap, no extra image pass required.
    struct Candidate { const Bucket* b = nullptr; size_t idx = 0; };
    Candidate top[3];
    for (size_t i = 0; i < buckets.size(); ++i) {
        const Bucket& bk = buckets[i];
        if (bk.count == 0) continue;
        for (int s = 0; s < 3; ++s) {
            if (!top[s].b || bk.count > top[s].b->count) {
                for (int t = 2; t > s; --t) top[t] = top[t - 1];
                top[s] = {&bk, i};
                break;
            }
        }
    }

    // Among those top-3, pick the one with the highest avg saturation.
    const Bucket* best = nullptr;
    size_t bestIdx = 0;
    float bestVibrancy = -1.0f;
    for (int s = 0; s < 3; ++s) {
        if (!top[s].b) break;
        const float vibrancy = static_cast<float>(top[s].b->satSum) /
                               static_cast<float>(top[s].b->count);
        if (vibrancy > bestVibrancy) {
            bestVibrancy = vibrancy;
            best = top[s].b;
            bestIdx = top[s].idx;
        }
    }

    if (best && best->count > 0) {
        // --- Neighbor-bucket merging ---
        // A color straddling a bucket boundary splits its votes across up to 8
        // adjacent cells. Pool the winning bucket with all 26 face/edge/corner
        // neighbors before averaging so the final RGB is stable and representative.
        uint64_t poolCount = 0;
        double poolR = 0, poolG = 0, poolB = 0;

        const int bi = static_cast<int>((bestIdx >> 8) & 0xF);  // red index
        const int gi = static_cast<int>((bestIdx >> 4) & 0xF);  // green index
        const int bli = static_cast<int>( bestIdx       & 0xF); // blue index

        for (int dr = -1; dr <= 1; ++dr) {
            for (int dg = -1; dg <= 1; ++dg) {
                for (int db = -1; db <= 1; ++db) {
                    const int ni = bi + dr, nj = gi + dg, nk = bli + db;
                    if (ni < 0 || ni > 15 || nj < 0 || nj > 15 || nk < 0 || nk > 15) continue;
                    const size_t nIdx = (static_cast<size_t>(ni) << 8) |
                                        (static_cast<size_t>(nj) << 4) |
                                         static_cast<size_t>(nk);
                    const Bucket& nb = buckets[nIdx];
                    if (nb.count == 0) continue;
                    poolCount += nb.count;
                    poolR += nb.r;
                    poolG += nb.g;
                    poolB += nb.b;
                }
            }
        }

        if (poolCount > 0) {
            const float invC = 1.0f / static_cast<float>(poolCount);
            const float rawR = static_cast<float>(poolR * invC) / 255.0f;
            const float rawG = static_cast<float>(poolG * invC) / 255.0f;
            const float rawB = static_cast<float>(poolB * invC) / 255.0f;

            D2D1_COLOR_F bgColor = CurrentSettings()->pillBgColor;
            if (bgColor.a <= 0.0f) {
                bgColor = D2D1::ColorF(0.031f, 0.031f, 0.039f, 1.0f); // Obsidian default #08080A
            }

            pixels.sampledAccent = EnsureContrastAgainstBackground(
                D2D1::ColorF(rawR, rawG, rawB, 1.0f),
                bgColor);
        }
        // If poolCount is somehow 0 (all neighbors empty and center also cleared),
        // the existing sampledAccent default (#4cc9f0) is kept unchanged — explicit
        // fallback for fully-grayscale/near-black-and-white album art.
    }
    // else: no qualifying colorful pixel found (B&W / fully-filtered image)
    // — leave sampledAccent at the BitmapPixels default (#4cc9f0).

    pixels.generation = ++g_artGenerationCounter;
    *outPixels = std::move(pixels);
    return true;
}

bool IconToPixels(HICON icon, UINT size, BitmapPixels* outPixels) {
    if (!icon || !outPixels || !size) {
        return false;
    }

    HDC screen = GetDC(nullptr);
    HDC dc = CreateCompatibleDC(screen);
    ReleaseDC(nullptr, screen);
    if (!dc) {
        return false;
    }

    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = static_cast<LONG>(size);
    bi.bmiHeader.biHeight = -static_cast<LONG>(size);
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bitmap) {
        DeleteDC(dc);
        return false;
    }

    // Fill with transparent black (alpha=0) so icon edges don't bleed dark fringe.
    HGDIOBJ old = SelectObject(dc, bitmap);
    RECT fill = {0, 0, static_cast<LONG>(size), static_cast<LONG>(size)};
    // Use NULL_BRUSH (transparent) then manually zero-fill the BGRA buffer after copy.
    FillRect(dc, &fill, reinterpret_cast<HBRUSH>(GetStockObject(NULL_BRUSH)));
    // Zero out the bits so background is fully transparent before drawing icon.
    ZeroMemory(bits, static_cast<size_t>(size) * size * 4);
    DrawIconEx(dc, 0, 0, icon, size, size, 0, nullptr, DI_NORMAL);

    BitmapPixels pixels;
    pixels.width = size;
    pixels.height = size;
    pixels.bgra.resize(static_cast<size_t>(size) * size * 4);
    memcpy(pixels.bgra.data(), bits, pixels.bgra.size());

    // Older icons can have no alpha in the color bitmap. Treat black pixels as
    // transparent only when the icon did not write any alpha at all.
    bool hasAlpha = false;
    for (size_t i = 3; i < pixels.bgra.size(); i += 4) {
        if (pixels.bgra[i] != 0) {
            hasAlpha = true;
            break;
        }
    }
    if (!hasAlpha) {
        // No alpha channel: treat near-black as transparent, rest as opaque.
        for (size_t i = 0; i + 3 < pixels.bgra.size(); i += 4) {
            const bool black = pixels.bgra[i] < 4 && pixels.bgra[i + 1] < 4 && pixels.bgra[i + 2] < 4;
            pixels.bgra[i + 3] = black ? 0 : 255;
        }
    } else {
        // Convert to premultiplied alpha so D2D renders edges cleanly without dark fringing.
        for (size_t i = 0; i + 3 < pixels.bgra.size(); i += 4) {
            const uint8_t a = pixels.bgra[i + 3];
            if (a < 255 && a > 0) {
                pixels.bgra[i + 0] = static_cast<uint8_t>(pixels.bgra[i + 0] * a / 255);
                pixels.bgra[i + 1] = static_cast<uint8_t>(pixels.bgra[i + 1] * a / 255);
                pixels.bgra[i + 2] = static_cast<uint8_t>(pixels.bgra[i + 2] * a / 255);
            }
        }
    }

    pixels.generation = ++g_artGenerationCounter;
    *outPixels = std::move(pixels);

    SelectObject(dc, old);
    DeleteObject(bitmap);
    DeleteDC(dc);
    return true;
}

PixelsRef IconToPixelsRef(HICON icon, UINT size) {
    BitmapPixels px;
    return IconToPixels(icon, size, &px) ? PixelsRef(std::move(px)) : PixelsRef();
}

// Icon of an app by its AppUserModelID, through the shell's Apps folder. This is
// what covers Store / UWP players (Spotify from the Store, Медиаплеер, Groove,
// Apple Music): their windows belong to ApplicationFrameHost, so the window
// enumeration used elsewhere never finds an executable to lift an icon from and
// the dock fell back to a letter badge. Desktop AUMIDs resolve the same way.
// Must be called on a thread with a COM apartment.
PixelsRef AppIconFromAumid(const std::wstring& aumid, UINT size) {
    if (aumid.empty() || size == 0) {
        return PixelsRef();
    }
    const std::wstring path = L"shell:AppsFolder\\" + aumid;
    ComPtr<IShellItemImageFactory> factory;
    if (FAILED(SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(&factory))) ||
        !factory) {
        return PixelsRef();
    }

    HBITMAP bitmap = nullptr;
    const SIZE requested = {static_cast<LONG>(size), static_cast<LONG>(size)};
    if (FAILED(factory->GetImage(requested, SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK, &bitmap)) ||
        !bitmap) {
        return PixelsRef();
    }

    PixelsRef result;
    BITMAP bm = {};
    if (GetObjectW(bitmap, sizeof(bm), &bm) && bm.bmWidth > 0 && bm.bmHeight > 0 &&
        bm.bmWidth <= 512 && bm.bmHeight <= 512) {
        BitmapPixels px;
        px.width = static_cast<UINT>(bm.bmWidth);
        px.height = static_cast<UINT>(bm.bmHeight);
        px.bgra.resize(static_cast<size_t>(px.width) * px.height * 4);

        BITMAPINFO bi = {};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = bm.bmWidth;
        bi.bmiHeader.biHeight = -bm.bmHeight;  // top-down
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;

        HDC dc = GetDC(nullptr);
        const int lines = dc ? GetDIBits(dc, bitmap, 0, static_cast<UINT>(bm.bmHeight),
                                         px.bgra.data(), &bi, DIB_RGB_COLORS)
                             : 0;
        if (dc) ReleaseDC(nullptr, dc);

        if (lines == bm.bmHeight) {
            // The shell hands back premultiplied BGRA, which is what Direct2D
            // wants. An icon with no alpha at all is treated as opaque.
            bool anyAlpha = false;
            for (size_t i = 3; i < px.bgra.size(); i += 4) {
                if (px.bgra[i] != 0) { anyAlpha = true; break; }
            }
            if (!anyAlpha) {
                for (size_t i = 3; i < px.bgra.size(); i += 4) px.bgra[i] = 255;
            }
            px.generation = ++g_artGenerationCounter;
            result = PixelsRef(std::move(px));
        }
    }
    DeleteObject(bitmap);
    return result;
}

bool ProcessImageNameForPid(DWORD pid, std::wstring* imageName) {
    if (!pid || !imageName) {
        return false;
    }

    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) {
        return false;
    }

    wchar_t path[MAX_PATH] = {};
    DWORD size = ARRAYSIZE(path);
    const bool ok = QueryFullProcessImageNameW(process, 0, path, &size) != FALSE;
    CloseHandle(process);
    if (ok) {
        *imageName = path;
    }
    return ok;
}

HICON CopyWindowIcon(HWND hwnd, WPARAM iconType) {
    DWORD_PTR result = 0;
    SendMessageTimeoutW(hwnd, WM_GETICON, iconType, 0,
                        SMTO_ABORTIFHUNG | SMTO_BLOCK, 80, &result);
    return result ? CopyIcon(reinterpret_cast<HICON>(result)) : nullptr;
}

HICON getProcessIcon(DWORD pid) {
    std::wstring path;
    if (ProcessImageNameForPid(pid, &path) && !path.empty()) {
        HICON hIcon = nullptr;
        UINT iconId = 0;
        // Try to fetch a high-res 64x64 icon first to avoid pixelated icons
        using PrivateExtractIconsW_t = UINT(WINAPI*)(LPCWSTR, int, int, int, HICON*, UINT*, UINT, UINT);
        static auto pPrivateExtractIconsW = reinterpret_cast<PrivateExtractIconsW_t>(
            GetProcAddress(GetModuleHandleW(L"user32.dll"), "PrivateExtractIconsW"));
        if (pPrivateExtractIconsW && pPrivateExtractIconsW(path.c_str(), 0, 64, 64, &hIcon, &iconId, 1, 0) == 1 && hIcon) {
            return hIcon;
        }

        SHFILEINFOW sfi = {};
        if (SHGetFileInfoW(path.c_str(), 0, &sfi, sizeof(sfi),
                           SHGFI_ICON | SHGFI_LARGEICON)) {
            return sfi.hIcon;
        }

        HICON large = nullptr;
        HICON small = nullptr;
        if (ExtractIconExW(path.c_str(), 0, &large, &small, 1) > 0) {
            if (small) {
                DestroyIcon(small);
            }
            if (large) {
                return large;
            }
        }
    }

    return CopyIcon(LoadIconW(nullptr, IDI_APPLICATION));
}

HICON getWindowIcon(HWND hwnd) {
    if (!hwnd) {
        return CopyIcon(LoadIconW(nullptr, IDI_APPLICATION));
    }

    if (HICON icon = CopyWindowIcon(hwnd, ICON_BIG)) {
        return icon;
    }
    if (HICON icon = CopyWindowIcon(hwnd, ICON_SMALL)) {
        return icon;
    }

    if (auto icon = reinterpret_cast<HICON>(GetClassLongPtrW(hwnd, GCLP_HICON))) {
        return CopyIcon(icon);
    }
    if (auto icon = reinterpret_cast<HICON>(GetClassLongPtrW(hwnd, GCLP_HICONSM))) {
        return CopyIcon(icon);
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    return getProcessIcon(pid);
}

std::wstring ToLowerCopy(std::wstring value) {
    std::transform(value.begin(), value.end(), value.begin(),
                   [](wchar_t ch) { return static_cast<wchar_t>(towlower(ch)); });
    return value;
}

std::wstring BaseNameFromPath(std::wstring path) {
    const size_t slash = path.find_last_of(L"\\/");
    if (slash != std::wstring::npos) {
        path.erase(0, slash + 1);
    }
    return path;
}

std::wstring StripExtension(std::wstring value) {
    const size_t dot = value.find_last_of(L'.');
    if (dot != std::wstring::npos) {
        value.resize(dot);
    }
    return value;
}

bool ProcessImageNameForWindow(HWND hwnd, std::wstring* imageName) {
    if (!imageName) {
        return false;
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!pid) {
        return false;
    }

    return ProcessImageNameForPid(pid, imageName);
}

std::wstring FriendlyMediaSourceName(std::wstring_view source) {
    const std::wstring lower = ToLowerCopy(std::wstring(source));
    if (lower.find(L"youtube") != std::wstring::npos) return L"YouTube";
    if (lower.find(L"spotify") != std::wstring::npos) return L"Spotify";
    if (lower.find(L"soundcloud") != std::wstring::npos) return L"SoundCloud";
    if (lower.find(L"tiktok") != std::wstring::npos) return L"TikTok";
    if (lower.find(L"brave") != std::wstring::npos) return L"Brave";
    if (lower.find(L"vivaldi") != std::wstring::npos) return L"Vivaldi";
    if (lower.find(L"opera") != std::wstring::npos) return L"Opera";
    if (lower.find(L"chrome") != std::wstring::npos) return L"Chrome";
    if (lower.find(L"msedge") != std::wstring::npos || lower.find(L"edge") != std::wstring::npos) return L"Edge";
    if (lower.find(L"firefox") != std::wstring::npos) return L"Firefox";
    if (lower.find(L"vlc") != std::wstring::npos) return L"VLC";
    if (lower.find(L"wmplayer") != std::wstring::npos) return L"Windows Media";
    if (lower.find(L"zune") != std::wstring::npos || lower.find(L"media") != std::wstring::npos) return L"Медиаплеер";

    std::wstring text(source);
    const size_t bang = text.find(L'!');
    if (bang != std::wstring::npos && bang + 1 < text.size()) {
        text.erase(0, bang + 1);
    }
    const size_t dot = text.find(L'.');
    if (dot != std::wstring::npos) {
        text.resize(dot);
    }
    return text.empty() ? L"Медиа" : text;
}

std::wstring MediaSourceBadge(std::wstring_view sourceName) {
    const std::wstring lower = ToLowerCopy(std::wstring(sourceName));
    if (lower.find(L"youtube") != std::wstring::npos) return L"YT";
    if (lower.find(L"spotify") != std::wstring::npos) return L"SP";
    if (lower.find(L"soundcloud") != std::wstring::npos) return L"SC";
    if (lower.find(L"tiktok") != std::wstring::npos) return L"TT";
    if (lower.find(L"chrome") != std::wstring::npos) return L"CH";
    if (lower.find(L"edge") != std::wstring::npos) return L"ED";
    if (lower.find(L"firefox") != std::wstring::npos) return L"FF";
    if (lower.find(L"vlc") != std::wstring::npos) return L"VLC";
    if (sourceName.empty()) return L"\u25b6";
    std::wstring badge;
    badge.push_back(static_cast<wchar_t>(towupper(sourceName[0])));
    return badge;
}

bool WindowLooksLikeMediaSource(HWND hwnd, const std::wstring& sourceLower) {
    if (!IsWindowVisible(hwnd) || hwnd == g_hwnd) {
        return false;
    }

    std::wstring image;
    if (!ProcessImageNameForWindow(hwnd, &image)) {
        return false;
    }

    const std::wstring base = ToLowerCopy(BaseNameFromPath(image));
    if (base.empty()) {
        return false;
    }

    const std::wstring stem = StripExtension(base);
    return sourceLower.find(base) != std::wstring::npos ||
           (stem.size() >= 4 && sourceLower.find(stem) != std::wstring::npos) ||
           (base.find(L"chrome") != std::wstring::npos && sourceLower.find(L"chrome") != std::wstring::npos) ||
           (base.find(L"msedge") != std::wstring::npos && sourceLower.find(L"edge") != std::wstring::npos) ||
           (base.find(L"vlc") != std::wstring::npos && sourceLower.find(L"vlc") != std::wstring::npos);
}

// #62 / #114: short-form video feeds and browser noise should not take over the
// island. A blocklist entry is matched loosely against the friendly source name,
// the raw AUMID and the title, so a single entry like "tiktok" or "firefox.exe"
// catches both the desktop app and a browser tab. Blocked sources are skipped
// for media mode entirely (and therefore never auto-expand).
//
// Reads the blocklist under g_settingsMutex rather than taking a Settings
// reference: the caller is the render loop, and walking a std::vector<std::wstring>
// that LoadSettings() may be reassigning is a use-after-free, not just a stale
// read. The haystack is built outside the lock because that part allocates.
bool MediaExpandBlocked(const MediaSnapshot& media) {
    {
        // Fast path for the overwhelmingly common empty-blocklist case: one
        // uncontended lock, no allocation, no string work.
        std::lock_guard lock(g_settingsMutex);
        if (g_settings.mediaExpandBlocklist.empty()) {
            return false;
        }
    }

    const std::wstring haystack = ToLowerCopy(
        media.sourceName + L"\n" + media.sourceAppUserModelId + L"\n" + media.title);

    std::lock_guard lock(g_settingsMutex);
    for (const std::wstring& needle : g_settings.mediaExpandBlocklist) {
        if (!needle.empty() && haystack.find(needle) != std::wstring::npos) {
            return true;
        }
    }
    return false;
}

bool IsBrowserMediaSource(std::wstring_view source) {
    const std::wstring lower = ToLowerCopy(std::wstring(source));
    return lower.find(L"chrome") != std::wstring::npos ||
           lower.find(L"edge") != std::wstring::npos ||
           lower.find(L"msedge") != std::wstring::npos ||
           lower.find(L"firefox") != std::wstring::npos ||
           lower.find(L"brave") != std::wstring::npos ||
           lower.find(L"vivaldi") != std::wstring::npos ||
           lower.find(L"opera") != std::wstring::npos ||
           lower.find(L"chromium") != std::wstring::npos ||
           lower.find(L"yandex") != std::wstring::npos ||
           lower.find(L"zen.exe") != std::wstring::npos ||
           lower.find(L"youtube") != std::wstring::npos;
}

// The media-session API exposes the application, not the site URL.
static std::wstring BrowserFold(std::wstring_view text) {
    std::wstring out(text);
    if(!out.empty())CharLowerBuffW(out.data(),static_cast<DWORD>(out.size()));
    for(auto& c:out)if(c==L'\u00A0'||c==L'\u202F')c=L' ';
    while(!out.empty()&&out.back()==L' ')out.pop_back();
    return out;
}
static bool BrowserTitleContainsTrack(std::wstring_view page,std::wstring_view track) {
    if(track.empty())return false;
    if(page==track)return true;
    if(track.size()<3)return false;
    const auto boundary=[](wchar_t c){return c==L' '||c==L'|'||c==L'-'||c==L'–'||c==L'—'||
        c==L'·'||c==L'('||c==L')'||c==L'['||c==L']'||c==L':'||c==L'«'||c==L'»';};
    for(size_t p=page.find(track);p!=page.npos;p=page.find(track,p+1)){
        const size_t end=p+track.size();
        if((p==0||boundary(page[p-1]))&&(end==page.size()||boundary(page[end])))return true;
    }
    return false;
}
struct BrowserServiceLabel { std::wstring_view suffix,name,host; };
static constexpr BrowserServiceLabel kBrowserServices[]={
    {L"youtube music",L"YouTube Music",L"music.youtube.com"},{L"youtube",L"YouTube",L"youtube.com"},
    {L"soundcloud",L"SoundCloud",L"soundcloud.com"},{L"tiktok",L"TikTok",L"tiktok.com"},
    {L"spotify",L"Spotify",L"open.spotify.com"},{L"netflix",L"Netflix",L"netflix.com"},
    {L"prime video",L"Prime Video",L"primevideo.com"},{L"disney+",L"Disney+",L"disneyplus.com"},
    {L"hotstar",L"Hotstar",L"hotstar.com"},{L"rutube",L"RuTube",L"rutube.ru"},
    {L"vk видео",L"VK Видео",L"vkvideo.ru"},{L"twitch",L"Twitch",L"twitch.tv"},
    {L"яндекс музыка",L"Яндекс Музыка",L"music.yandex.ru"}
};
static std::wstring_view ServiceFromAdvertisedMetadata(std::wstring_view meta) {
    const auto folded=BrowserFold(meta);
    for(const auto& service:kBrowserServices)
        if(folded==service.suffix||folded==service.host)return service.name;
    return {};
}
// Only return a known host, never persist the full address or its path.
static std::wstring_view BrowserAddressService(std::wstring_view raw) {
    const auto normalized=BrowserFold(raw);
    std::wstring_view value=normalized;
    if(value.starts_with(L"https://"))value.remove_prefix(8);
    else if(value.starts_with(L"http://"))value.remove_prefix(7);
    const auto hostEnd=value.find_first_of(L"/?#");
    auto host=value.substr(0,hostEnd);
    if(host.empty()||host.find_first_of(L" @:\\\t\r\n")!=host.npos)return {};
    if(host.starts_with(L"www."))host.remove_prefix(4);
    if(host==L"m.youtube.com"||host==L"youtu.be")return L"YouTube";
    if(host==L"m.soundcloud.com")return L"SoundCloud";
    if(host==L"spotify.com")return L"Spotify";
    for(const auto& service:kBrowserServices)
        if(host==service.host)return service.name;
    return {};
}
static bool CanReadMediaOrigin(bool trustedBrowserWindow, bool matchingWebAppId, bool matchingTrack) {
    return trustedBrowserWindow && (matchingWebAppId || matchingTrack);
}

static std::wstring_view BrowserCaptionService(std::wstring_view caption,std::wstring_view track) {
    if(track.empty())return {};
    const auto text=BrowserFold(caption),title=BrowserFold(track);
    std::wstring_view page(text);
    constexpr std::wstring_view status[]={
        L": воспроизводится аудио",L": воспроизводится звук",L": audio playing",L": playing audio",
        L", playing audio",L", audio playing",L" - playing audio",L" - audio playing",L" — audio playing",
        L" (playing audio)",L" (audio playing)",L" audio playing",
        L", воспроизводится звук",L", воспроизводится аудио",L" - воспроизводится аудио",
        L" — воспроизводится аудио",L" (воспроизводится аудио)",L" (воспроизводится звук)",
        L" воспроизводится аудио"
    };
    auto stripAudioIndicator=[&]{
        for(const auto suffix:status)if(page.ends_with(suffix)){
            page.remove_suffix(suffix.size());
            return;
        }
    };
    stripAudioIndicator();
    constexpr std::wstring_view browsers[]={L"google chrome",L"microsoft edge",L"mozilla firefox",
         L"opera gx",L"brave",L"vivaldi",L"opera",L"chromium",L"yandex browser",L"яндекс браузер"};
    for(const auto browser:browsers){
        if(page.size()<=browser.size()+3 || !page.ends_with(browser))continue;
        const auto before=page.substr(0,page.size()-browser.size());
        if(before.ends_with(L" - ")||before.ends_with(L" — ")||before.ends_with(L" – ")){
            page=before.substr(0,before.size()-3);break;
        }
    }
    stripAudioIndicator();
    for(const auto& site:kBrowserServices){
        if(page.size()<=site.suffix.size()+3||!page.ends_with(site.suffix))continue;
        auto content=page.substr(0,page.size()-site.suffix.size());
        if(!content.ends_with(L" - ")&&!content.ends_with(L" — ")&&!content.ends_with(L" – ")&&
           !content.ends_with(L" | ")&&!content.ends_with(L" on "))continue;
        content.remove_suffix(content.ends_with(L" on ")?4:3);
        if(BrowserTitleContainsTrack(content,title))return site.name;
    }
    return {};
}

// Chrome exposes an explicit audio-playing suffix in its accessible tab label.
// Only use an unmatched title when all inspected tabs give a unique audible candidate.
static bool StripAudibleTabSuffix(std::wstring_view& name) {
    constexpr std::wstring_view suffixes[]={
        L": воспроизводится аудио",L": воспроизводится звук",L": audio playing",L": playing audio",
        L" - audio playing",L" - playing audio",L" — audio playing",L", audio playing",L", playing audio",
        L" (audio playing)",L" (playing audio)",L" - воспроизводится аудио",L" — воспроизводится аудио",
        L", воспроизводится аудио",L", воспроизводится звук",L" (воспроизводится аудио)",L" (воспроизводится звук)"};
    for(auto suffix:suffixes)if(name.ends_with(suffix)&&name.size()>suffix.size()){
        name.remove_suffix(suffix.size());return true;
    }
    return false;
}
static bool BrowserTabAudible(std::wstring_view raw){
    const auto text=BrowserFold(raw);std::wstring_view name(text);
    return StripAudibleTabSuffix(name);
}
static std::wstring_view BrowserAudibleTabService(std::wstring_view raw) {
    const auto text=BrowserFold(raw);std::wstring_view name(text);
    if(!StripAudibleTabSuffix(name))return {};
    if(name==L"youtube shorts"||name==L"shorts - youtube")return L"YouTube";
    for(const auto& service:kBrowserServices){
        if(name==service.suffix)return service.name;
        if(!name.ends_with(service.suffix)||name.size()<=service.suffix.size()+3)continue;
        auto before=name.substr(0,name.size()-service.suffix.size());
        if(before.ends_with(L" - ")||before.ends_with(L" — ")||before.ends_with(L" | ")||
           before.ends_with(L" – ")||before.ends_with(L" on "))return service.name;
    }
    return {};
}
static constexpr bool AllowUniqueAudibleFallback(bool enabled,bool complete,int audibleCount,bool verifiedService){
    return enabled&&complete&&audibleCount==1&&verifiedService;
}

struct IconCacheEntry {
    DWORD pid = 0;
    std::wstring exePath;
    PixelsRef pixels;
    uint64_t lastUsed = 0;
};

std::mutex g_iconCacheMutex;
std::unordered_map<DWORD, IconCacheEntry> g_iconCacheByPid;
uint64_t g_iconCacheClock = 0;

PixelsRef GetCachedProcessIconPixels(DWORD pid, UINT size) {
    std::wstring exePath;
    ProcessImageNameForPid(pid, &exePath);

    {
        std::lock_guard lock(g_iconCacheMutex);
        auto it = g_iconCacheByPid.find(pid);
        if (it != g_iconCacheByPid.end() && it->second.exePath == exePath &&
            it->second.pixels->width == size) {
            it->second.lastUsed = ++g_iconCacheClock;
            return it->second.pixels;
        }
    }

    PixelsRef pixels;
    HICON icon = getProcessIcon(pid);
    if (icon) {
        pixels = IconToPixelsRef(icon, size);
        DestroyIcon(icon);
    }

    if (pixels) {
        std::lock_guard lock(g_iconCacheMutex);
        g_iconCacheByPid[pid] = IconCacheEntry{pid, exePath, pixels, ++g_iconCacheClock};
        if (g_iconCacheByPid.size() > 32) {
            auto oldest = g_iconCacheByPid.begin();
            for (auto it = g_iconCacheByPid.begin(); it != g_iconCacheByPid.end(); ++it) {
                if (it->second.lastUsed < oldest->second.lastUsed) {
                    oldest = it;
                }
            }
            g_iconCacheByPid.erase(oldest);
        }
    }

    return pixels;
}

PixelsRef GetWindowIconPixels(HWND hwnd, UINT size) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    PixelsRef pixels = GetCachedProcessIconPixels(pid, size);
    if (pixels) {
        return pixels;
    }

    HICON icon = getWindowIcon(hwnd);
    if (icon) {
        pixels = IconToPixelsRef(icon, size);
        DestroyIcon(icon);
    }
    return pixels;
}

bool IsIgnorableForegroundWindow(HWND hwnd, const std::wstring& title) {
    wchar_t className[128] = {};
    GetClassNameW(hwnd, className, ARRAYSIZE(className));
    const std::wstring cls = ToLowerCopy(className);
    const std::wstring lowerTitle = ToLowerCopy(title);

    std::wstring image;
    ProcessImageNameForWindow(hwnd, &image);
    const std::wstring base = ToLowerCopy(BaseNameFromPath(image));

    return title.empty() ||
           hwnd == g_hwnd ||
           cls == L"shell_traywnd" ||
           cls == L"workerw" ||
           cls == L"progman" ||
           lowerTitle.find(L"windhawk") != std::wstring::npos ||
           base == L"explorer.exe" ||
           base == L"windhawk.exe";
}

BOOL CALLBACK FindMediaSourceWindowProc(HWND hwnd, LPARAM lParam) {
    auto* data = reinterpret_cast<std::pair<const std::wstring*, HWND*>*>(lParam);
    if (WindowLooksLikeMediaSource(hwnd, *data->first)) {
        *data->second = hwnd;
        return FALSE;
    }
    return TRUE;
}

struct BrowserMediaMatch {
    const std::wstring& app;
    const std::wstring& track;
    std::wstring found;
    bool conflict=false;
    std::vector<HWND> candidates;
    bool truncated=false;
};
static std::wstring WindowAppModelId(HWND window);
static BOOL CALLBACK MatchBrowserMediaWindow(HWND hwnd,LPARAM ctx) {
    auto& m=*reinterpret_cast<BrowserMediaMatch*>(ctx);
    if(!IsWindowVisible(hwnd)||hwnd==g_hwnd)return TRUE;
    wchar_t cls[64]{};
    GetClassNameW(hwnd,cls,static_cast<int>(std::size(cls)));
    if(wcsncmp(cls,L"Chrome_WidgetWin_",17)!=0&&wcscmp(cls,L"MozillaWindowClass")!=0&&
       wcscmp(cls,L"OperaWindowClass")!=0)return TRUE;
    if(!WindowLooksLikeMediaSource(hwnd,m.app))return TRUE;
    const auto id=WindowAppModelId(hwnd);
    if(!id.empty()&&id!=m.app)return TRUE;
    wchar_t caption[512]{};
    if(!GetWindowTextW(hwnd,caption,static_cast<int>(std::size(caption))))return TRUE;
    if(m.candidates.size()<6)m.candidates.push_back(hwnd);else m.truncated=true;
    const auto name=BrowserCaptionService(caption,m.track);
    if(name.empty())return TRUE;
    if(!m.found.empty()&&name!=m.found){m.conflict=true;return FALSE;}
    m.found=name;
    return TRUE;
}
static_assert(std::is_same_v<decltype(&MatchBrowserMediaWindow),WNDENUMPROC>);

static std::wstring WindowAppModelId(HWND window) {
    constexpr PROPERTYKEY key={{0x9f4c2855,0x9f79,0x4b39,{0xa8,0xd0,0xe1,0xd4,0x2d,0xe1,0xd5,0xf3}},5};
    ComPtr<IPropertyStore> store;
    if(FAILED(SHGetPropertyStoreForWindow(window,IID_PPV_ARGS(&store)))||!store)return {};
    PROPVARIANT value{};
    std::wstring result;
    if(SUCCEEDED(store->GetValue(key,&value))&&value.vt==VT_LPWSTR&&value.pwszVal)
        result=BrowserFold(value.pwszVal);
    PropVariantClear(&value);
    return result;
}

static std::wstring BrowserWindowOrigin(const BrowserMediaMatch& match) {
    if(match.candidates.empty())return {};
    const auto t=BrowserFold(match.track);
    const bool webApp=match.app.find(L"_crx_")!=match.app.npos;
    std::vector<HWND> valid;
    for(HWND window:match.candidates){
        const auto id=WindowAppModelId(window);
        // Keep different Chrome profiles and an unrelated installed web app apart.
        if(!id.empty()&&id!=match.app)continue;
        wchar_t caption[512]{};
        const bool sameTrack=GetWindowTextW(window,caption,ARRAYSIZE(caption))>0 &&
            BrowserTitleContainsTrack(BrowserFold(caption),t);
        if(CanReadMediaOrigin(true,webApp&&!id.empty()&&id==match.app,sameTrack))valid.push_back(window);
    }
    if(valid.empty())return {};
    ComPtr<IUIAutomation2> ui;
    if(FAILED(CoCreateInstance(__uuidof(CUIAutomation8),nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&ui)))||!ui)return {};
    if(FAILED(ui->put_ConnectionTimeout(80))||FAILED(ui->put_TransactionTimeout(120)))return {};
    ui->put_AutoSetFocus(FALSE);
    VARIANT type{};type.vt=VT_I4;type.lVal=UIA_EditControlTypeId;
    ComPtr<IUIAutomationCondition> edit;
    if(FAILED(ui->CreatePropertyCondition(UIA_ControlTypePropertyId,type,&edit)))return {};
    constexpr const wchar_t* names[]={L"Address and search bar",L"Address bar",L"Адресная строка и строка поиска",
        L"Адресная строка",L"Адресная строка и поиск"};
    ComPtr<IUIAutomationCondition> addresses;
    for(auto name:names){
        VARIANT v{};v.vt=VT_BSTR;v.bstrVal=SysAllocString(name);
        ComPtr<IUIAutomationCondition> condition;
        const HRESULT hr=ui->CreatePropertyCondition(UIA_NamePropertyId,v,&condition);
        VariantClear(&v);
        if(FAILED(hr))continue;
        if(!addresses)addresses=condition;
        else{
            ComPtr<IUIAutomationCondition> both;
            if(FAILED(ui->CreateOrCondition(addresses.Get(),condition.Get(),&both)))return {};
            addresses=both;
        }
    }
    if(!addresses)return {};
    ComPtr<IUIAutomationCondition> filter;
    if(FAILED(ui->CreateAndCondition(addresses.Get(),edit.Get(),&filter)))return {};
    const auto expiry=GetTickCount64()+270;
    std::wstring seen;
    for(HWND window:valid){
        if(GetTickCount64()>=expiry)break;
        ComPtr<IUIAutomationElement> root,bar;
        if(FAILED(ui->ElementFromHandle(window,&root))||!root||
           FAILED(root->FindFirst(TreeScope_Descendants,filter.Get(),&bar))||!bar)continue;
        BOOL editing=TRUE;
        if(FAILED(bar->get_CurrentHasKeyboardFocus(&editing))||editing)continue;
        ComPtr<IUIAutomationValuePattern> value;
        if(FAILED(bar->GetCurrentPatternAs(UIA_ValuePatternId,IID_PPV_ARGS(&value)))||!value)continue;
        BSTR temporary=nullptr;
        const HRESULT hr=value->get_CurrentValue(&temporary);
        const auto label=SUCCEEDED(hr)&&temporary?BrowserAddressService({temporary,SysStringLen(temporary)}):std::wstring_view{};
        SysFreeString(temporary);
        if(label.empty())continue;
        if(!seen.empty()&&seen!=label)return {};
        seen=label;
    }
    return seen;
}

// Bounded background fallback: read accessible tab names, not the page contents.
static std::wstring BrowserTabService(const BrowserMediaMatch& m,bool allowUniqueAudible=false) {
    if(m.candidates.empty())return {};
    ComPtr<IUIAutomation2> ui;
    if(FAILED(CoCreateInstance(__uuidof(CUIAutomation8),nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&ui)))||!ui)return {};
    if(FAILED(ui->put_ConnectionTimeout(80))||FAILED(ui->put_TransactionTimeout(120)))return {};
    ui->put_AutoSetFocus(FALSE);
    VARIANT type{};type.vt=VT_I4;
    ComPtr<IUIAutomationCondition> tabStrip,tabItem;
    type.lVal=UIA_TabControlTypeId;
    if(FAILED(ui->CreatePropertyCondition(UIA_ControlTypePropertyId,type,&tabStrip)))return {};
    type.lVal=UIA_TabItemControlTypeId;
    if(FAILED(ui->CreatePropertyCondition(UIA_ControlTypePropertyId,type,&tabItem)))return {};
    ComPtr<IUIAutomationCacheRequest> cache;
    if(FAILED(ui->CreateCacheRequest(&cache))||FAILED(cache->AddProperty(UIA_NamePropertyId)))return {};
    const ULONGLONG expire=GetTickCount64()+270;
    std::wstring found,audibleSite;
    int audibleCount=0;bool complete=!m.truncated&&m.candidates.size()<=3;
    for(size_t k=0;k<std::min<size_t>(3,m.candidates.size());++k){
        if(GetTickCount64()>=expire){complete=false;break;}
        const auto id=WindowAppModelId(m.candidates[k]);
        if(!id.empty()&&id!=m.app)continue;
        if(id.empty()&&m.candidates.size()>1)complete=false;
        ComPtr<IUIAutomationElement> root,strip;
        if(FAILED(ui->ElementFromHandle(m.candidates[k],&root))||!root||
           FAILED(root->FindFirst(TreeScope_Descendants,tabStrip.Get(),&strip))||!strip){complete=false;continue;}
        ComPtr<IUIAutomationElementArray> tabs;
        if(FAILED(strip->FindAllBuildCache(TreeScope_Descendants,tabItem.Get(),cache.Get(),&tabs))||!tabs){complete=false;continue;}
        int n=0;if(FAILED(tabs->get_Length(&n))){complete=false;continue;}
        if(n>60)complete=false;
        for(int i=0;i<std::min(n,60);++i){
            if(GetTickCount64()>=expire){complete=false;break;}
            ComPtr<IUIAutomationElement> tab;BSTR name=nullptr;
            if(FAILED(tabs->GetElement(i,&tab))||!tab||FAILED(tab->get_CachedName(&name))||!name){SysFreeString(name);complete=false;continue;}
            const std::wstring_view caption(name,SysStringLen(name));
            const auto site=BrowserCaptionService(caption,m.track);
            if(BrowserTabAudible(caption)){++audibleCount;audibleSite=BrowserAudibleTabService(caption);}
            SysFreeString(name);
            if(site.empty())continue;
            if(!found.empty()&&site!=found)return {};
            found=site;
        }
    }
    if(!found.empty())return found;
    return AllowUniqueAudibleFallback(allowUniqueAudible,complete,audibleCount,!audibleSite.empty())?audibleSite:std::wstring{};
}
static std::wstring ResolveBrowserMediaService(const std::wstring& app,const std::wstring& track,bool allowTabProbe,bool allowUniqueAudible=false) {
    if(app.empty())return {};
    const auto sourceLower=ToLowerCopy(app);
    const bool webApp=sourceLower.find(L"_crx_")!=sourceLower.npos;
    if(track.empty()&&!webApp)return {};
    BrowserMediaMatch m{sourceLower,track};
    EnumWindows(MatchBrowserMediaWindow,reinterpret_cast<LPARAM>(&m));
    if(webApp){
        auto origin=BrowserWindowOrigin(m);
        if(!origin.empty())return origin;
    }
    if(m.conflict)return {};
    if(!m.found.empty())return m.found;
    if(!webApp){
        auto origin=BrowserWindowOrigin(m);
        if(!origin.empty())return origin;
    }
    return allowTabProbe?BrowserTabService(m,allowUniqueAudible):std::wstring{};
}

static constexpr uint8_t kSoundCloudIconPng[]={
    0x89,0x50,0x4e,0x47,0x0d,0x0a,0x1a,0x0a,0x00,0x00,0x00,0x0d,0x49,0x48,0x44,0x52,0x00,0x00,
    0x00,0x20,0x00,0x00,0x00,0x20,0x08,0x06,0x00,0x00,0x00,0x73,0x7a,0x7a,0xf4,0x00,0x00,0x00,
    0x01,0x73,0x52,0x47,0x42,0x00,0xae,0xce,0x1c,0xe9,0x00,0x00,0x00,0x04,0x67,0x41,0x4d,0x41,
    0x00,0x00,0xb1,0x8f,0x0b,0xfc,0x61,0x05,0x00,0x00,0x00,0x09,0x70,0x48,0x59,0x73,0x00,0x00,
    0x0e,0xc3,0x00,0x00,0x0e,0xc3,0x01,0xc7,0x6f,0xa8,0x64,0x00,0x00,0x03,0xd5,0x49,0x44,0x41,
    0x54,0x58,0x47,0xed,0x97,0x5b,0x68,0x1c,0x55,0x1c,0xc6,0xcf,0x39,0x99,0xed,0xec,0x66,0x67,
    0xb3,0x33,0xb3,0xbb,0x4d,0x93,0x9a,0x34,0xf7,0x4d,0x9a,0x18,0xb3,0x4d,0xb2,0xbb,0x89,0x9b,
    0x64,0x6f,0xa9,0xa0,0x28,0x8a,0x2f,0x16,0x84,0x8a,0xa8,0xa0,0xd0,0x82,0x46,0xb0,0x2a,0x11,
    0x1f,0xb4,0xf8,0x50,0xf4,0xc1,0x8a,0x4f,0x8a,0x3e,0x14,0xd4,0x0a,0x05,0x1f,0x0a,0x15,0x45,
    0x51,0x5a,0x22,0x29,0x12,0xd4,0x87,0x18,0xe3,0x0d,0x45,0x83,0x25,0xa0,0xd4,0x1b,0x35,0xee,
    0x4f,0x66,0x76,0xc7,0xc6,0x34,0x69,0x8d,0x48,0x2c,0x92,0x87,0x8f,0x39,0x33,0x9c,0x99,0xef,
    0x77,0xce,0xfc,0xcf,0x77,0x66,0x44,0x29,0x2b,0xe6,0x4b,0x79,0xb1,0x58,0xca,0x6e,0xb0,0xca,
    0x9e,0xf3,0xa2,0x94,0x13,0x67,0x19,0x17,0x50,0xd8,0x60,0x8d,0x0b,0x1c,0x6f,0xe1,0xd0,0xb8,
    0x17,0x72,0x1b,0xac,0x82,0xc0,0xf1,0xde,0x04,0xd8,0x04,0xf8,0x9f,0x00,0x38,0xf7,0x17,0x2b,
    0xfa,0xbb,0xcf,0xfa,0x57,0x00,0xf2,0x65,0xd3,0x33,0x23,0x92,0x99,0xb4,0xe2,0xfd,0xb4,0x64,
    0x21,0x23,0xcf,0xc3,0xac,0xec,0xbf,0x5c,0xff,0x08,0xc0,0xe9,0xe7,0x98,0x3a,0xed,0xbc,0xe0,
    0xec,0x98,0x60,0xa2,0x43,0xa7,0x2d,0x66,0x12,0xb3,0x6d,0xa2,0xb6,0xe5,0xb6,0x6f,0x6f,0x0e,
    0x30,0x93,0xae,0x82,0xdd,0xcb,0xfa,0xaf,0xd4,0xba,0x00,0x2a,0xc6,0x5f,0x66,0x04,0x8b,0x23,
    0x95,0xf3,0xdd,0x82,0xe9,0x94,0x64,0x4b,0x8d,0x4d,0x55,0x38,0x42,0xc8,0xb2,0xa9,0xb1,0x6c,
    0x02,0x66,0x04,0x11,0x8a,0x12,0xb3,0x2d,0x8e,0xf4,0xf9,0xdc,0xc4,0xbb,0xe0,0x79,0xeb,0x05,
    0xf8,0x6c,0x58,0xb2,0x54,0x10,0x3c,0x12,0xd7,0x79,0xa9,0x5f,0x31,0x97,0x91,0x1c,0x4d,0x54,
    0xf1,0x41,0x5a,0x12,0xb5,0x2c,0xd7,0xdc,0xb6,0xcf,0x2b,0x62,0xdb,0x68,0xe1,0x08,0x61,0xd3,
    0xe2,0xad,0xc1,0xaa,0xd5,0x21,0xd6,0x04,0x70,0xa6,0xcc,0x9b,0xb6,0xa2,0xe0,0xa7,0xac,0xe0,
    0xb6,0xa6,0x00,0x67,0x32,0x92,0x7d,0x6d,0x01,0x0e,0x27,0x14,0x47,0x07,0x14,0x77,0x35,0x07,
    0xf9,0x24,0x25,0xdd,0x91,0xae,0x04,0xf0,0x24,0x6a,0xa2,0x14,0xb7,0x1b,0x2c,0x39,0xf5,0xe0,
    0xed,0x37,0x17,0x05,0xa8,0xbc,0xd7,0x1f,0xb3,0x82,0x73,0x39,0xc1,0xf7,0x39,0xc1,0xb7,0x59,
    0xc1,0x48,0x9d,0xc1,0x7c,0x4a,0x71,0x47,0x53,0x90,0xc7,0xaf,0xf4,0xf1,0x5c,0x42,0x71,0x4b,
    0x43,0x90,0xd9,0x94,0xa4,0xf6,0x22,0x00,0x21,0x2b,0x82,0x69,0x9b,0xbc,0xd8,0xa7,0x71,0x32,
    0xad,0xf8,0xdc,0x79,0x7d,0x1e,0x48,0x7e,0x25,0x80,0xa3,0x71,0xc1,0xe1,0x2e,0x1f,0x47,0x7a,
    0x7d,0xcc,0x5c,0xad,0x38,0x10,0xd7,0xf8,0x68,0x4c,0xd0,0xbf,0xd5,0x60,0x7a,0x40,0xb1,0xa7,
    0xd1,0xe0,0xc1,0xae,0x00,0x4f,0xf7,0x2a,0xae,0xad,0x37,0x98,0x49,0x4a,0xea,0x22,0x6b,0x03,
    0x38,0x32,0xdd,0xa3,0x85,0x69,0x99,0xb4,0x47,0xc3,0x3c,0xd6,0xe9,0xe7,0x5c,0x65,0xd9,0x96,
    0x01,0x72,0x62,0xf1,0xf7,0x82,0xe0,0x50,0x77,0x15,0x73,0x63,0x92,0x7d,0xad,0x01,0x26,0xdb,
    0xfc,0x1c,0x1f,0xd0,0x18,0xda,0x1e,0x62,0x6a,0x58,0xd0,0x13,0x33,0x78,0x23,0xa1,0xb8,0xa9,
    0xd1,0x60,0x22,0x1e,0xe0,0xc9,0x6e,0x8d,0x7c,0x5d,0x88,0xe9,0x41,0x41,0xfd,0x25,0x00,0xbc,
    0x99,0x30,0xac,0x08,0x5b,0xcc,0xa8,0x5b,0xa0,0x07,0xbb,0x74,0xb7,0x88,0x1d,0x6f,0xe1,0x7c,
    0x18,0xfc,0x9a,0x93,0xec,0xac,0x0d,0x73,0x6c,0x97,0xc6,0x3d,0x2d,0x3a,0xfb,0x5b,0x74,0x5e,
    0xbd,0xca,0x47,0x4f,0xad,0xc5,0xc9,0xa4,0xa0,0x2b,0x66,0x70,0xbc,0x4f,0x71,0x43,0x43,0x88,
    0xfb,0xda,0xab,0x39,0xb4,0x53,0x23,0xbb,0x0e,0x00,0x4f,0x4e,0x71,0xea,0x66,0x84,0xa6,0x58,
    0x98,0xc5,0x51,0x89,0xe3,0xed,0x02,0xfc,0x32,0x2a,0xd9,0x11,0xb5,0x78,0xb9,0xd7,0xc7,0xdd,
    0xcd,0xba,0x2b,0xa7,0xdd,0xb9,0xd5,0xe2,0x54,0xb2,0x3c,0x03,0x27,0x12,0x8a,0x1b,0x1b,0x42,
    0x4c,0x74,0x54,0xf3,0x54,0xb7,0x46,0xb1,0x3e,0xc4,0xe9,0x75,0x02,0x38,0x0a,0x3b,0xcb,0xd5,
    0xb4,0x99,0x4e,0x4b,0x4a,0x45,0x0f,0x60,0x4c,0x12,0xaf,0x35,0x39,0x96,0xf0,0xb9,0xa3,0xbf,
    0xb7,0x45,0xe7,0x58,0x9f,0x46,0xdf,0x36,0x93,0xd3,0xa9,0x72,0x0d,0x4c,0xf5,0x2b,0xf6,0xec,
    0x30,0x78,0xa8,0xcb,0xcf,0x33,0xbd,0x8a,0xeb,0xaf,0x08,0xf2,0x61,0x4a,0xb2,0x6d,0x9d,0x00,
    0x41,0xd3,0x76,0x0b,0xf7,0xab,0x8c,0xa4,0x54,0xa8,0xd4,0x80,0x53,0x14,0xd7,0x34,0xe8,0xbc,
    0x3d,0xa4,0x38,0xd0,0xee,0xe7,0xd1,0x0e,0x9d,0xd7,0x07,0x34,0xf2,0x0d,0x06,0xb3,0x23,0x82,
    0xd1,0x3a,0x83,0xd9,0xa4,0xe2,0xce,0xe6,0x20,0x4f,0xf4,0x6a,0xbc,0x90,0x50,0xdc,0xda,0x18,
    0xe4,0xe3,0x94,0x74,0xd3,0xcf,0xb0,0x6c,0x2c,0xfb,0xd2,0x72,0x46,0x2f,0x8c,0x18,0x7b,0x9b,
    0x03,0xde,0x27,0x59,0x19,0xa0,0x54,0x14,0xbc,0x37,0x28,0xf8,0xa1,0x20,0x38,0xd8,0xa9,0xf3,
    0x6c,0x8f,0xce,0xd4,0xb0,0x62,0x6f,0xab,0xc6,0x42,0x5e,0x70,0x73,0x63,0x90,0x6f,0x32,0x8a,
    0xfb,0x3b,0xfc,0x3c,0xbf,0x4b,0xf1,0x5a,0x52,0xb1,0xbf,0x35,0xc0,0xa7,0x69,0x49,0x75,0xd8,
    0x59,0xef,0x11,0x54,0x78,0x6d,0xc9,0x70,0x04,0x11,0x8e,0xa0,0xd7,0xd8,0x5c,0xd7,0x10,0x62,
    0x61,0x54,0x95,0x01,0xfe,0xb2,0x0c,0x2b,0x3b,0xd9,0xdc,0x90,0xe4,0x8b,0x8c,0xe0,0xbb,0x31,
    0xc1,0x3b,0x49,0xc1,0x6f,0x79,0xc1,0x9b,0xfd,0x92,0x9f,0xb3,0x82,0x53,0x29,0xc1,0x7c,0x46,
    0xf0,0xf5,0x88,0xe0,0xdd,0xa4,0x64,0x29,0x2b,0xdc,0x7a,0x78,0xa0,0x23,0xc0,0x64,0xdc,0xbf,
    0xa6,0x1e,0x8e,0x07,0x98,0xec,0xd4,0x79,0x25,0xa1,0xdc,0x7c,0x71,0xbd,0x2e,0xc8,0x81,0x65,
    0x09,0xf5,0xe7,0xf9,0x6a,0x47,0x2f,0x29,0xbd,0xb6,0x97,0x72,0xde,0x0e,0xb8,0x96,0x9c,0x3e,
    0x8e,0xbc,0x94,0x5d,0x35,0x09,0x37,0x52,0x9b,0x00,0x9b,0x00,0x97,0x0f,0xc0,0x65,0xf0,0x73,
    0xfa,0x9f,0xfe,0x9e,0xff,0x01,0xc4,0x58,0x20,0x84,0x08,0xaa,0xa9,0x06,0x00,0x00,0x00,0x00,
    0x49,0x45,0x4e,0x44,0xae,0x42,0x60,0x82,
};
static constexpr uint8_t kSpotifyIconPng[]={
    0x89,0x50,0x4e,0x47,0x0d,0x0a,0x1a,0x0a,0x00,0x00,0x00,0x0d,0x49,0x48,0x44,0x52,0x00,0x00,
    0x00,0x20,0x00,0x00,0x00,0x20,0x08,0x06,0x00,0x00,0x00,0x73,0x7a,0x7a,0xf4,0x00,0x00,0x00,
    0x01,0x73,0x52,0x47,0x42,0x00,0xae,0xce,0x1c,0xe9,0x00,0x00,0x00,0x04,0x67,0x41,0x4d,0x41,
    0x00,0x00,0xb1,0x8f,0x0b,0xfc,0x61,0x05,0x00,0x00,0x00,0x09,0x70,0x48,0x59,0x73,0x00,0x00,
    0x0e,0xc3,0x00,0x00,0x0e,0xc3,0x01,0xc7,0x6f,0xa8,0x64,0x00,0x00,0x04,0xec,0x49,0x44,0x41,
    0x54,0x58,0x47,0xad,0x57,0x5b,0x68,0x9c,0x55,0x10,0xfe,0xa3,0xf5,0x5a,0xef,0xda,0xa6,0x4d,
    0x76,0x66,0xd3,0x34,0x52,0xe8,0x83,0x3e,0x98,0xa2,0x42,0x41,0x10,0xfb,0x20,0x62,0x51,0x69,
    0x11,0x69,0x9a,0x33,0xf3,0x27,0x04,0xb5,0x56,0xda,0x07,0xa1,0x54,0xa5,0x0f,0x15,0xac,0x17,
    0x10,0x11,0x45,0xa8,0xe0,0x0d,0x0b,0xf1,0xf6,0x60,0xbd,0x61,0x95,0x36,0x6a,0xd5,0x7a,0xa3,
    0xd2,0xb0,0x67,0xce,0xd9,0xa4,0xb1,0x51,0x89,0x55,0xb4,0x55,0x6b,0x23,0x6d,0xda,0xc8,0x9c,
    0x4d,0xd2,0xdd,0xff,0xff,0x37,0x97,0x26,0x03,0x43,0x96,0xdd,0x73,0x66,0xe6,0xcc,0xcc,0xf7,
    0xcd,0x24,0x8a,0x26,0x29,0x73,0xba,0xef,0xbd,0x20,0x5f,0x8c,0xaf,0x07,0xcf,0xeb,0x51,0xe8,
    0x65,0x14,0xda,0x05,0x8e,0xbe,0x57,0xd5,0xcf,0xfa,0x1d,0x78,0x5e,0x57,0xef,0xf8,0x5a,0x3d,
    0x9b,0xbc,0x7f,0xda,0xd2,0xd8,0xd3,0x32,0x17,0x3d,0xb7,0xa1,0xe3,0x0f,0xd1,0x9a,0xdf,0xb0,
    0x40,0x43,0x68,0x69,0x38,0x53,0x0b,0x34,0x04,0x96,0x0e,0x82,0xa3,0xf7,0x73,0x9e,0x79,0x9e,
    0xe7,0x39,0x49,0x7b,0x93,0x96,0x26,0xbf,0xf6,0x1c,0xf4,0xbc,0x02,0x84,0xbf,0x44,0x31,0xc7,
    0x53,0xce,0x26,0x54,0x73,0x1c,0x84,0x77,0xe7,0x1d,0xdd,0xb1,0xb8,0x7b,0xe5,0xd9,0x49,0xfb,
    0xe3,0x4a,0x93,0xe7,0x39,0xe8,0xe8,0x29,0x14,0xf3,0x4f,0xda,0xf0,0xd4,0x14,0xc4,0xfc,0x0d,
    0x42,0x4f,0xd6,0x15,0x56,0x5f,0x9e,0xf4,0x93,0x29,0xf5,0xbe,0x3d,0x07,0xc2,0x6f,0x61,0xc1,
    0x9c,0x48,0x1a,0x3b,0x6d,0x55,0x5b,0x8e,0x3a,0xc1,0xc6,0x75,0x49,0x7f,0x15,0xa2,0x35,0x03,
    0xa1,0x37,0x53,0x06,0x66,0x4a,0x1d,0x75,0x56,0xcd,0x84,0xd6,0x29,0xa4,0xbd,0x40,0x27,0x53,
    0x17,0x67,0x4a,0x0b,0xe6,0x04,0x08,0x3f,0x71,0xcd,0xb7,0x1d,0x67,0x25,0xfd,0x47,0x58,0xa4,
    0x95,0x33,0x51,0xf3,0x89,0x14,0x2c,0xfd,0x95,0x77,0x7c,0x7b,0x85,0x73,0x85,0x1a,0x08,0x7d,
    0x91,0x3c,0x8c,0x96,0x8e,0x82,0xd0,0x01,0x14,0xda,0x03,0x42,0xdb,0x03,0xfe,0x1d,0x3d,0x97,
    0x2f,0xc6,0x4f,0x83,0xe7,0x67,0xc0,0xd1,0x0b,0xe0,0xe8,0x0d,0x70,0xbc,0x13,0x2c,0x15,0xd0,
    0x9a,0xdf,0x27,0x89,0x98,0xcf,0xe6,0x4b,0xc7,0x15,0xa7,0x5e,0xaf,0x38,0x2f,0xbb,0xa8,0xc6,
    0xc0,0xd1,0x46,0x74,0x7c,0x13,0x3a,0x6e,0x6c,0xec,0xed,0xb8,0x38,0x40,0x69,0x38,0xaa,0xa9,
    0x88,0x5c,0x65,0x78,0xd3,0xac,0xf9,0xbf,0x74,0x9c,0xbf,0xa0,0xb7,0xad,0xb6,0xc1,0xf1,0xd5,
    0x9a,0x49,0x70,0xf4,0x18,0x0a,0x7f,0x0a,0x96,0x0e,0x65,0x38,0x2f,0x41,0xd4,0x91,0x09,0xf7,
    0x95,0xb5,0xd0,0xf1,0x07,0x65,0x07,0x8e,0x82,0xa7,0x5b,0x93,0x7e,0xa6,0x2a,0x8b,0x6c,0x7c,
    0xa1,0x32,0x27,0x3a,0xde,0x82,0xc2,0x2e,0x89,0x2a,0xcd,0x68,0xed,0xde,0x96,0xd9,0x51,0xa0,
    0x57,0x4b,0x07,0xcb,0x5e,0x3f,0xa8,0xe4,0xa1,0x46,0xf2,0x7d,0xe6,0xdc,0xbc,0x35,0x0d,0x20,
    0xbc,0x14,0x84,0xee,0x44,0xe1,0x35,0xe0,0x79,0x03,0x7a,0x7e,0x18,0x8a,0xf1,0x46,0x10,0x5e,
    0x0f,0x2e,0xa6,0xbc,0xf0,0xcd,0xfa,0xfa,0xc6,0x9e,0xbb,0xe7,0x46,0x3b,0x37,0xcd,0xaa,0x88,
    0x64,0x38,0xaa,0x41,0x69,0x5f,0x00,0xc2,0x9b,0x41,0xe8,0xcf,0xb2,0x00,0x06,0x72,0xbd,0xb4,
    0x24,0x0a,0xdc,0x9e,0xa4,0x57,0x31,0x45,0x14,0x7e,0x5e,0x29,0x15,0x2c,0xed,0x2f,0x35,0x67,
    0x55,0x5e,0x38,0x09,0xd6,0xfc,0x57,0xaa,0x3f,0xed,0x53,0xa8,0xa1,0xe3,0xfb,0x35,0x20,0x65,
    0xd3,0x53,0x81,0x6c,0x3a,0x03,0x1d,0x3f,0x5b,0x76,0x6f,0x08,0x1d,0xdd,0x17,0x85,0xc6,0x4a,
    0x1b,0x4d,0xea,0x90,0x06,0x51,0xca,0x94,0xe9,0x07,0x47,0x3f,0xa2,0x35,0x3f,0x8d,0x34,0xdd,
    0xbf,0xc9,0xf4,0x2a,0x94,0xc3,0x59,0xc7,0xaf,0xa3,0x8b,0x6f,0xc9,0xf5,0xaf,0x38,0x2f,0x50,
    0xbb,0xd0,0x8b,0xe5,0xe7,0xb4,0x89,0x35,0x80,0x5d,0x19,0x0e,0xb5,0x14,0x87,0x74,0x00,0x81,
    0xe7,0xcd,0x39,0xc7,0x77,0x41,0x2f,0x2f,0x45,0xcf,0x8b,0x35,0x9d,0x0d,0xfb,0xe3,0x3c,0xf8,
    0xd6,0x85,0xf5,0xbd,0x6d,0x57,0xa1,0xd0,0x8d,0x3a,0x78,0x94,0x6e,0xc1,0xf1,0x27,0x60,0xf9,
    0x60,0x45,0x40,0x1a,0xb8,0xd0,0x76,0x10,0x7a,0x1b,0x2d,0x1d,0xa9,0xf0,0x21,0xb4,0x23,0x0a,
    0xe3,0x34,0x19,0x80,0x96,0xc4,0x99,0xb5,0x53,0x1d,0x22,0xda,0x54,0x1a,0x54,0x69,0x64,0x07,
    0x14,0x0c,0xa6,0x6c,0x97,0xab,0xd0,0x9e,0xcc,0x00,0xc0,0x9a,0x63,0xe0,0xb8,0x55,0x19,0x6b,
    0x61,0x91,0x20,0xe7,0xf9,0x06,0x6d,0xb6,0xd0,0x80,0x96,0x1e,0x05,0xa1,0xc7,0x43,0x53,0x79,
    0x5e,0xaf,0xcd,0xa9,0x3b,0x80,0xc2,0x30,0x1a,0x5e,0x79,0xe6,0x68,0x30,0xf9,0x3e,0x73,0x89,
    0xfe,0x06,0x96,0x3f,0x4f,0x95,0xa8,0x3c,0x80,0x6a,0x25,0x40,0x4b,0x3f,0xa3,0xf0,0x47,0x28,
    0xec,0x51,0xe8,0xc8,0x38,0x14,0x3d,0x04,0xd6,0x1c,0x46,0xe1,0x6e,0x70,0xfc,0x0a,0xfa,0x78,
    0x55,0xce,0xb5,0xd6,0x8f,0x72,0x86,0x0e,0x37,0xb4,0xe6,0xab,0x8c,0x7b,0xa5,0x12,0xa0,0xf0,
    0x4b,0xc9,0x1f,0x32,0x55,0x79,0xdc,0xd2,0x60,0x18,0xaf,0xd6,0x1c,0x56,0x4a,0x0d,0x29,0x4e,
    0xbe,0x4e,0x09,0x4d,0x68,0x1f,0x08,0x6f,0x08,0x93,0xd5,0xc6,0x75,0x20,0x66,0x77,0xca,0x9e,
    0x06,0xe0,0x79,0xab,0xc2,0x70,0x5d,0x0a,0x86,0x23,0x0e,0x4b,0xaf,0xa2,0x57,0xd1,0xd1,0x43,
    0xe8,0xb9,0x05,0x3c,0x2d,0x0b,0xbc,0xd1,0x13,0x37,0xe7,0x7d,0xfb,0x75,0xe0,0xdb,0x96,0x69,
    0xa9,0xd0,0xd3,0x23,0x20,0xfc,0x5e,0xc8,0xda,0x68,0x40,0x6a,0x53,0xef,0x0b,0x7f,0xa7,0xcc,
    0x97,0xb2,0x1f,0x02,0xe5,0x35,0x51,0x30,0x54,0x46,0x44,0x63,0xd1,0x89,0x91,0xfa,0x1e,0xba,
    0x72,0xac,0xc3,0x86,0xa3,0x1a,0x85,0x52,0x93,0x5f,0x75,0x91,0xd6,0x57,0xff,0x06,0x9c,0x8f,
    0xa4,0x5a,0xfb,0xa5,0xc1,0xc6,0x8b,0x94,0x03,0x74,0x8b,0xd2,0x3e,0x4a,0xda,0xac,0xb4,0x4f,
    0x03,0x60,0xe3,0xe6,0xa8,0x76,0xa0,0x65,0xb6,0x12,0x4e,0xfa,0x80,0xf9,0x15,0x85,0xda,0xf5,
    0xe5,0x81,0x4e,0x95,0x60,0x84,0xba,0xc2,0x8b,0x1c,0xff,0x00,0x12,0x96,0xd1,0x2e,0x14,0xda,
    0x06,0x8e,0x1f,0x0c,0x73,0xe3,0xc0,0x3d,0x97,0x6a,0x30,0x3a,0xf3,0x95,0x64,0x82,0x8d,0x0c,
    0xe7,0x41,0x85,0xdf,0xd1,0x19,0x12,0x1e,0xa7,0x38,0xae,0x9a,0x26,0x25,0xa1,0xe4,0xf7,0x59,
    0xaa,0x84,0xe4,0xe8,0x1b,0x74,0xf1,0x03,0x5a,0x7b,0xcd,0x4e,0x98,0xa0,0xc9,0x73,0xa5,0xc7,
    0x1d,0xc3,0xa2,0x59,0x3d,0x96,0xdd,0xb0,0x09,0x29,0x5c,0x32,0x0e,0x4f,0x59,0x4b,0xcd,0xba,
    0x17,0x84,0x5f,0x43,0x31,0x7f,0xa4,0x7e,0x57,0x15,0xea,0x4a,0x6d,0x46,0x3a,0x80,0xb4,0xc3,
    0x53,0x87,0x67,0x58,0x03,0x82,0x8a,0xf1,0xf2,0x0a,0xe7,0x2a,0xca,0x7a,0x4a,0xa7,0xe3,0xe0,
    0x7d,0xfa,0x1a,0x96,0x53,0xde,0x92,0xb9,0x92,0xa9,0x8c,0x34,0x4f,0x67,0xea,0xe2,0x0c,0xa9,
    0x96,0x25,0xd7,0xdf,0x76,0x59,0xd2,0x6f,0x85,0x28,0x71,0x84,0x20,0x92,0x04,0x33,0x1d,0x0d,
    0x9c,0x42,0xdb,0xf2,0x7d,0x66,0x5e,0xd2,0x5f,0xa6,0x68,0x26,0x74,0x7b,0x9d,0x89,0x9e,0x50,
    0xc6,0xd4,0xb4,0x4f,0xf8,0xf2,0xa4,0x68,0x4f,0xe4,0xc4,0xdc,0xa6,0xe8,0x98,0x88,0x54,0xb2,
    0x34,0x40,0x4d,0x27,0x62,0x31,0x5e,0x5e,0xb5,0xe6,0x93,0x11,0xdd,0x5e,0x95,0x6e,0x41,0xe8,
    0xdd,0x11,0x62,0xa9,0xce,0x0b,0xa2,0xff,0x0f,0xd2,0x80,0x92,0x8c,0x12,0x58,0x0a,0x6a,0xd3,
    0x11,0x9d,0xf5,0x39,0xa1,0x25,0x81,0xe1,0xc2,0x3a,0xce,0x1f,0xa3,0xe3,0xaf,0x47,0x56,0xf6,
    0x1d,0xe0,0x78,0x6b,0xd8,0x19,0x7b,0xe2,0xe6,0x31,0x86,0x9b,0x84,0xfc,0x0f,0x1c,0xff,0xb5,
    0xd3,0x52,0xcf,0x3e,0x93,0x00,0x00,0x00,0x00,0x49,0x45,0x4e,0x44,0xae,0x42,0x60,0x82,
};
static constexpr uint8_t kYouTubeIconPng[]={
    0x89,0x50,0x4e,0x47,0x0d,0x0a,0x1a,0x0a,0x00,0x00,0x00,0x0d,0x49,0x48,0x44,0x52,0x00,0x00,
    0x00,0x20,0x00,0x00,0x00,0x20,0x08,0x06,0x00,0x00,0x00,0x73,0x7a,0x7a,0xf4,0x00,0x00,0x00,
    0x01,0x73,0x52,0x47,0x42,0x00,0xae,0xce,0x1c,0xe9,0x00,0x00,0x00,0x04,0x67,0x41,0x4d,0x41,
    0x00,0x00,0xb1,0x8f,0x0b,0xfc,0x61,0x05,0x00,0x00,0x00,0x09,0x70,0x48,0x59,0x73,0x00,0x00,
    0x0e,0xc3,0x00,0x00,0x0e,0xc3,0x01,0xc7,0x6f,0xa8,0x64,0x00,0x00,0x03,0x64,0x49,0x44,0x41,
    0x54,0x58,0x47,0xed,0x97,0xdf,0x6b,0xd5,0x65,0x1c,0xc7,0x5f,0x93,0xd9,0x2f,0x15,0x9a,0x6e,
    0x8c,0xca,0x9a,0x58,0xea,0x62,0x17,0x26,0x93,0x85,0x60,0x91,0x89,0x52,0xb8,0xd4,0xc0,0x20,
    0x67,0x20,0x52,0x4b,0x88,0x5d,0xa8,0x94,0x97,0x8e,0xd8,0x55,0x11,0x42,0x77,0x5b,0x49,0x84,
    0xab,0x96,0x19,0x42,0x76,0xa3,0x37,0x5e,0x28,0xe1,0x8d,0x89,0x46,0x3f,0x2e,0x62,0xe0,0x6a,
    0x5a,0x96,0x54,0x7f,0x80,0x7e,0xde,0xf2,0xde,0x79,0x0e,0x9c,0xf3,0x7c,0x77,0x4e,0x6d,0x6e,
    0xd2,0x85,0x1f,0x78,0x73,0x0e,0xe7,0xf9,0xfc,0x3a,0x9f,0xcf,0xf3,0x7c,0x9e,0xf7,0x03,0x77,
    0xe4,0xff,0x2a,0x82,0x06,0x41,0xa3,0x60,0xae,0xe0,0x3e,0x41,0x73,0xc0,0x83,0x09,0x0f,0xd4,
    0xc0,0xc4,0xba,0x75,0x93,0x8d,0x6d,0xed,0xa3,0x21,0xf7,0x5f,0x57,0x6c,0x1c,0xb0,0x38,0xe0,
    0xb1,0x80,0xe5,0x82,0xce,0x80,0x4d,0x01,0x3d,0x01,0x3b,0x02,0x5e,0xae,0x01,0xaf,0x59,0xa7,
    0x3b,0xd9,0x2c,0x4f,0x3e,0x16,0xdb,0x67,0x1e,0xa7,0x4a,0x04,0xf7,0x08,0x1e,0x09,0x78,0x2a,
    0x39,0x7b,0x23,0x60,0x5f,0xc0,0x9b,0x01,0x6f,0x07,0x0c,0x05,0x1c,0x11,0x7c,0x11,0xf0,0xd9,
    0x64,0x48,0x6b,0x47,0x02,0x3e,0x48,0x36,0xb6,0xb5,0x0f,0xfb,0xb2,0xcf,0xa7,0x03,0xda,0x1c,
    0xab,0x2a,0x78,0xc0,0xdd,0x01,0x2b,0x02,0x5e,0x0d,0x18,0x0e,0xf8,0x26,0xe0,0xdb,0x80,0x0b,
    0x01,0x17,0x03,0x7e,0x0c,0xb8,0x14,0xf0,0x5b,0xc2,0x95,0x1a,0x28,0xaf,0x5b,0xd7,0x36,0xb6,
    0xb5,0x0f,0xfb,0xb2,0xcf,0x4f,0x02,0x5e,0x13,0xb4,0x0b,0xee,0x2a,0xff,0xf3,0xb9,0x01,0xcb,
    0x02,0x7a,0x03,0xbe,0x0a,0xf8,0x4b,0xa0,0xd9,0x40,0xc0,0xdf,0x01,0xc7,0x05,0xaf,0xbb,0x35,
    0xde,0x1f,0x4e,0xa0,0x29,0x60,0x4b,0x2a,0xdf,0x1f,0xb9,0xd1,0x4c,0xc3,0x31,0x02,0x8e,0x0a,
    0xb6,0x3a,0xb6,0x13,0x70,0xdf,0xf7,0x04,0x7c,0x9f,0x2b,0xcf,0x16,0x02,0x7e,0x0a,0x78,0x2b,
    0xe0,0x51,0xf7,0xbf,0x23,0xe0,0x40,0xc0,0xcf,0xb9,0xe2,0x6c,0x21,0xed,0x91,0x77,0x02,0xba,
    0x9c,0x80,0x77,0xfd,0x7b,0x53,0x4a,0xa0,0xa9,0x49,0xea,0xe8,0x90,0x56,0xae,0x94,0x5a,0x5b,
    0x8b,0xeb,0xff,0x82,0x94,0xc0,0x60,0xc0,0x73,0x6e,0xc1,0xd6,0x80,0x8f,0x02,0x7e,0xc9,0x15,
    0x6b,0x62,0xd5,0x2a,0xa9,0xbf,0x5f,0x3a,0x78,0x50,0xda,0xb6,0x4d,0x6a,0x6e,0x2e,0xea,0xd4,
    0x41,0xc0,0xb8,0x4f,0x84,0xe0,0x25,0x57,0xc0,0x83,0xe3,0x73,0x1f,0x9f,0x5c,0xb1,0x26,0x36,
    0x6e,0x94,0x4e,0x9e,0x94,0x46,0x47,0xa5,0xe1,0x61,0x69,0xe7,0x4e,0x69,0xcd,0x1a,0x69,0xe9,
    0xd2,0x52,0x75,0x1a,0x1b,0x8b,0x36,0xd5,0x09,0xf8,0xa8,0x7a,0x5e,0xf4,0x4c,0x3f,0x81,0x33,
    0x67,0xa4,0xeb,0xd7,0xa5,0xf1,0x71,0xe9,0xf4,0x69,0x69,0x68,0x48,0xea,0xed,0x2d,0x55,0x67,
    0xc1,0x82,0xa2,0x4d,0x96,0x40,0x3a,0x75,0x3b,0x9c,0x80,0x27,0x94,0x27,0xd9,0x95,0x5c,0xb1,
    0x26,0xd6,0xad,0x93,0x4e,0x9d,0x52,0x95,0x5c,0xbe,0x2c,0x1d,0x3a,0x24,0x75,0x77,0x4b,0x8b,
    0x16,0x15,0x6d,0xaa,0x13,0xf0,0xd0,0xf2,0x9f,0xde,0x3e,0x73,0x09,0x5c,0xbb,0x26,0x1d,0x3e,
    0x2c,0x6d,0xde,0x2c,0x2d,0x5c,0x58,0xb4,0xa9,0x93,0xc0,0xd4,0x5b,0xb0,0x61,0x43,0xa9,0xec,
    0x37,0x6e,0x48,0x57,0xaf,0x4a,0xe7,0xce,0x49,0x23,0x23,0xd2,0xde,0xbd,0x52,0x57,0x97,0x34,
    0x7f,0x7e,0xd1,0xa6,0x3a,0x81,0xaa,0x16,0x4c,0x2f,0x81,0x13,0x27,0xa4,0xb1,0x31,0xe9,0xd8,
    0x31,0xa9,0xaf,0x4f,0x5a,0xbf,0x5e,0x6a,0x6f,0x2f,0x95,0x7f,0x2a,0x9b,0xb0,0xe2,0x18,0xfe,
    0x9a,0x2b,0xd6,0x44,0x67,0xa7,0x34,0x30,0x20,0x0d,0x0e,0x4a,0xbb,0x76,0x49,0x6d,0x6d,0x45,
    0x9d,0x3a,0xc8,0x8f,0xe1,0xd4,0x07,0x51,0x4b,0x4b,0xa9,0xd4,0x6b,0xd7,0x4a,0x4b,0x96,0x48,
    0x73,0xe6,0x14,0x75,0xea,0xa0,0x62,0x10,0x3d,0x3f,0xbd,0x51,0xdc,0xd0,0x50,0x0a,0xea,0xcf,
    0x7c,0xed,0x3f,0x20,0x25,0xf0,0x6e,0xc0,0x93,0x95,0x97,0xd1,0x0f,0xb9,0xe2,0x6c,0x21,0x5d,
    0x46,0xfb,0x7d,0x25,0x4f,0x5c,0xc7,0x69,0x1f,0x1c,0xbd,0x4d,0xd7,0xf1,0x9f,0x01,0x5f,0x06,
    0xbc,0x58,0xbe,0x8e,0xcb,0x84,0x64,0xb7,0xc9,0x82,0x49,0x43,0x6e,0x34,0x83,0xf8,0x27,0xe0,
    0xeb,0x14,0x6b,0xd9,0x04,0x21,0x29,0x53,0x32,0xd3,0x24,0xd3,0xa5,0x44,0x9b,0xce,0x06,0x9c,
    0x0f,0xf8,0x2e,0xc1,0xf4,0x6a,0xd4,0x27,0x25,0xa3,0x5e,0x39,0x25,0xfb,0x3d,0xfd,0x3e,0x96,
    0xca,0x6c,0x5b,0xd3,0x32,0xfb,0xb2,0xcf,0x4f,0x13,0xf3,0x7a,0xdc,0x31,0xab,0x78,0xa1,0x89,
    0xa2,0x09,0x63,0x22,0x8e,0x9e,0x0d,0x7d,0x89,0x34,0xb8,0x57,0xfd,0x01,0xef,0x0b,0x3e,0x0e,
    0x18,0x49,0x73,0x63,0x32,0x98,0xe9,0x78,0xc0,0x7c,0x18,0x30,0x90,0xec,0x4d,0x4c,0xed,0xab,
    0x47,0xf0,0xcc,0xa4,0xa4,0x34,0x97,0x80,0x79,0x01,0x0f,0x27,0x5a,0xbd,0x42,0xf0,0x44,0xc0,
    0xb3,0xee,0x9b,0xc7,0x67,0x4a,0xd0,0xf0,0xf7,0x4a,0xbc,0x92,0xf0,0x42,0xc0,0xea,0x44,0x74,
    0xdd,0x5e,0xfb,0x9a,0x97,0xc7,0xa9,0x2b,0xe9,0x61,0xe2,0x87,0x85,0xf7,0xc8,0xbd,0x82,0xfb,
    0x03,0x5a,0x2b,0x1f,0x20,0x93,0xe0,0xa1,0x84,0x96,0x5b,0x7a,0x98,0xdc,0x91,0xdb,0x29,0x37,
    0x01,0x32,0x5f,0x9f,0xeb,0x18,0xba,0x69,0xe8,0x00,0x00,0x00,0x00,0x49,0x45,0x4e,0x44,0xae,
    0x42,0x60,0x82,
};
static constexpr uint8_t kYouTubeMusicIconPng[]={
    0x89,0x50,0x4e,0x47,0x0d,0x0a,0x1a,0x0a,0x00,0x00,0x00,0x0d,0x49,0x48,0x44,0x52,0x00,0x00,
    0x00,0x20,0x00,0x00,0x00,0x20,0x08,0x06,0x00,0x00,0x00,0x73,0x7a,0x7a,0xf4,0x00,0x00,0x00,
    0x01,0x73,0x52,0x47,0x42,0x00,0xae,0xce,0x1c,0xe9,0x00,0x00,0x00,0x04,0x67,0x41,0x4d,0x41,
    0x00,0x00,0xb1,0x8f,0x0b,0xfc,0x61,0x05,0x00,0x00,0x00,0x09,0x70,0x48,0x59,0x73,0x00,0x00,
    0x0e,0xc3,0x00,0x00,0x0e,0xc3,0x01,0xc7,0x6f,0xa8,0x64,0x00,0x00,0x0a,0x3e,0x49,0x44,0x41,
    0x54,0x58,0x47,0x95,0x97,0x79,0x50,0x55,0xf7,0x15,0xc7,0x7f,0xec,0x20,0xfb,0x63,0x87,0x07,
    0x0f,0xa2,0x49,0x3a,0x5a,0xa2,0xbc,0x07,0x82,0x1a,0x35,0xa2,0x80,0xa2,0x20,0x22,0x0f,0x79,
    0x28,0xa2,0xa0,0xb2,0x0b,0x8a,0x80,0xa0,0x2c,0x66,0x51,0x24,0x89,0x6b,0x8c,0x6b,0x63,0x14,
    0x17,0x16,0x97,0x18,0xb7,0xa8,0xb8,0x34,0x1a,0xb3,0x69,0x3a,0xed,0x4c,0xed,0x8c,0x26,0xd3,
    0xa9,0xce,0x18,0x27,0xf6,0x8f,0x64,0x26,0xb6,0x56,0xc7,0xf3,0xe9,0xdc,0x77,0xd1,0xa4,0xa4,
    0x9d,0xb6,0x67,0xe6,0xcc,0xfd,0xe3,0xce,0xdc,0xf3,0xb9,0xbf,0x73,0xce,0xf7,0x9c,0x9f,0x52,
    0xff,0xc5,0xf0,0x9d,0xee,0x27,0xbe,0x33,0xe3,0xc4,0x3f,0x37,0x4f,0x0c,0xb6,0x66,0x31,0x14,
    0x6c,0x97,0x80,0x79,0xbd,0x12,0x50,0x7c,0x4a,0x82,0x16,0x9d,0x95,0xa0,0xd2,0xb3,0x12,0x5c,
    0x7e,0x4a,0x42,0x2a,0x7b,0x25,0xb4,0x6a,0xbb,0x84,0x2f,0x69,0x11,0x63,0x6d,0x9e,0x44,0xd5,
    0x99,0x31,0x55,0xfb,0x0d,0xfc,0xde,0xff,0x64,0xa8,0x56,0x47,0xf1,0xcc,0x08,0x11,0x8f,0x69,
    0x09,0xe2,0x93,0x65,0x13,0xbf,0xdc,0x56,0xf1,0x9d,0x75,0x00,0xff,0xfc,0x6b,0xe2,0x3f,0xe7,
    0x5b,0x31,0x14,0x3e,0x22,0x70,0x21,0x04,0x97,0x41,0x48,0x05,0x84,0x54,0x22,0x21,0x95,0x8f,
    0x24,0x74,0xf1,0xb7,0x84,0xd5,0x5c,0x93,0x88,0x65,0x07,0x88,0xa8,0x6b,0x13,0x63,0x9d,0x4d,
    0x8c,0xcb,0x13,0x30,0x2d,0x0b,0xd5,0xbe,0x39,0x30,0xce,0x7f,0x34,0x51,0x53,0x23,0xc4,0x23,
    0x33,0x47,0xbc,0x32,0xd7,0x8b,0x77,0x56,0x9f,0xf8,0xe4,0xfc,0x51,0x7c,0x73,0xef,0x8a,0x6f,
    0xde,0x03,0xfc,0xe6,0x80,0xff,0x7c,0x08,0x58,0x04,0x81,0x65,0x10,0x54,0x01,0xc1,0x55,0x10,
    0xb2,0x18,0x42,0xaa,0x90,0x90,0xea,0x07,0x12,0x5e,0x7b,0x57,0x8c,0x75,0x37,0xc4,0x58,0xdf,
    0x27,0xc6,0xa6,0x0d,0x12,0xd5,0x98,0x23,0xc6,0xa6,0x88,0x81,0x71,0x7e,0x61,0xa2,0x26,0xbb,
    0x89,0xdb,0xe4,0xc1,0xe2,0x9e,0x5e,0x20,0x1e,0xd3,0xf6,0x88,0x67,0xe6,0x2d,0xf1,0x9e,0x21,
    0x78,0xe7,0x82,0x67,0x2e,0x78,0xe4,0x80,0xab,0x15,0x5c,0xac,0xe0,0x9a,0x07,0x6e,0xf9,0xe0,
    0x5e,0x00,0x1e,0x85,0x30,0xa8,0x18,0xbc,0x17,0x81,0x7f,0x25,0x84,0x2c,0x03,0x63,0x23,0x12,
    0xd9,0x20,0x62,0x6c,0xfc,0x5a,0x8c,0x8d,0x7b,0x25,0x72,0xe5,0x5c,0x19,0xf2,0xda,0x60,0x19,
    0xb2,0xd1,0x6d,0x60,0xdc,0x67,0x26,0xae,0x93,0x9e,0x17,0xb7,0x94,0x0a,0x71,0x4b,0x3b,0x2e,
    0x1e,0xe9,0x7f,0x11,0xcf,0x8c,0xc7,0x78,0xcd,0x04,0x6f,0x2b,0x78,0x5a,0x75,0x00,0x77,0x2b,
    0xb8,0xe5,0x82,0x7b,0x1e,0x78,0xe4,0xc3,0xa0,0xb9,0xe0,0x39,0x0f,0xbc,0x8b,0xc1,0xb7,0x04,
    0x0c,0x1a,0xc0,0x52,0x08,0x6f,0x80,0xc8,0x26,0x24,0x72,0xf9,0x63,0x89,0x6c,0xbc,0x2d,0xa6,
    0x15,0x27,0x24,0xaa,0xb5,0x52,0x62,0x5a,0x5f,0x18,0x18,0x57,0xa1,0x2c,0x2e,0xa2,0xc6,0x86,
    0x89,0xcb,0x84,0x02,0x71,0x9b,0x78,0x02,0xf7,0xb4,0xef,0xf1,0x98,0x0a,0x6e,0x53,0xc1,0x39,
    0x1d,0xdc,0x33,0x20,0xc8,0x06,0x43,0xcb,0xe1,0x95,0x26,0xc8,0x78,0x03,0x66,0xac,0x85,0x19,
    0x1d,0x30,0xe3,0x2d,0x98,0xb9,0x0e,0x66,0xac,0x83,0x94,0x76,0xb0,0xb4,0x40,0x4c,0x2d,0x04,
    0x2d,0x86,0xc0,0x25,0x10,0xd6,0x00,0x51,0x2b,0x35,0xff,0x5e,0x4c,0x2d,0x27,0x24,0xba,0xa5,
    0x50,0x22,0x5b,0xc3,0xb1,0x6c,0x77,0x79,0x06,0x20,0x9e,0xc9,0x21,0xe2,0x34,0x2e,0x5b,0x9c,
    0xc7,0xef,0x11,0xd7,0xe4,0xdb,0xb8,0xa7,0x61,0x07,0x70,0x4e,0x03,0xc7,0x54,0xf0,0xcb,0x06,
    0x73,0x25,0x14,0x6d,0x80,0x75,0x1f,0x40,0xd7,0x65,0x38,0xf2,0x19,0x1c,0xfe,0x14,0x0e,0x7f,
    0x0e,0x47,0xbf,0x80,0xde,0xcf,0x60,0xd3,0x19,0x28,0xdb,0x0d,0x63,0x5f,0x87,0xa8,0xa5,0x60,
    0x58,0x0c,0xc1,0xb5,0x10,0xd5,0x0c,0xa6,0x66,0x24,0x6a,0xc5,0x1d,0x89,0x69,0xde,0x2b,0x31,
    0xad,0x39,0x98,0x5a,0x43,0xfb,0xff,0xde,0xea,0x24,0xce,0xe3,0xe3,0xc5,0xe9,0xe5,0xf5,0xe2,
    0x32,0xfe,0xa6,0xb8,0x26,0x3f,0xc2,0x25,0x19,0x1c,0x27,0x82,0xc7,0x14,0x30,0xe5,0xc3,0xa4,
    0x06,0xa8,0x7a,0x17,0x36,0x7c,0x00,0xfb,0x2e,0x42,0xef,0x15,0x38,0x72,0x15,0x0e,0x5d,0xd5,
    0x21,0x8e,0xf6,0x43,0x74,0x5d,0x85,0x77,0xcf,0x41,0x5d,0x17,0x64,0x6e,0x80,0xd8,0x66,0x88,
    0x58,0x06,0x21,0x75,0x10,0xde,0x88,0x44,0xad,0x7c,0x24,0xd1,0xad,0x37,0xc5,0xd4,0xb2,0x51,
    0x62,0x56,0x25,0xa0,0x7a,0x9c,0x94,0xa8,0x24,0x83,0x38,0xbe,0x9c,0x27,0xce,0x63,0xfa,0xc4,
    0x65,0xdc,0x43,0x5c,0x27,0x82,0xc3,0x38,0x50,0xe3,0x21,0x32,0x17,0x72,0xda,0xa0,0xa3,0x07,
    0x3a,0xfb,0x60,0xeb,0x09,0x58,0xb6,0x0b,0x72,0xdb,0x21,0xf3,0x75,0x3d,0x15,0xd3,0xdb,0x21,
    0xbb,0x03,0x66,0x6f,0x82,0xe5,0x07,0x61,0xe7,0x05,0xe8,0xfa,0x14,0x36,0x9e,0x85,0xc2,0x5d,
    0xf0,0x52,0x0b,0x04,0xd6,0x40,0x50,0x1d,0x98,0x5a,0x91,0xe8,0xb6,0x87,0x12,0xd5,0x72,0x41,
    0x4c,0x6d,0x36,0x09,0x5f,0x1d,0xa0,0x50,0x09,0x23,0x70,0x18,0xd5,0x26,0x4e,0xa3,0x6f,0xe2,
    0x3c,0x0e,0x9c,0x27,0x80,0xd3,0x38,0xf0,0x9a,0x0c,0x13,0x6a,0x60,0xed,0x41,0x38,0x76,0x15,
    0x76,0x9f,0x81,0xca,0x2d,0x90,0xb8,0x04,0x7c,0xad,0xa0,0xa6,0xf5,0xfb,0x0c,0x70,0x9d,0x05,
    0x81,0xc5,0x30,0xba,0x19,0xaa,0xf7,0x40,0xe7,0x15,0x38,0xf9,0x7b,0xd8,0x74,0x0e,0xb2,0x36,
    0x83,0xa9,0x1e,0x42,0x6a,0x21,0xb2,0x05,0x4c,0xab,0xb4,0x93,0xb8,0x25,0xa6,0xb6,0x55,0x62,
    0x7a,0x35,0x4e,0x89,0x63,0xfc,0x2c,0x71,0x18,0xd9,0x25,0x8e,0x49,0xdf,0xe1,0x30,0x1a,0x1c,
    0xc6,0x82,0x6f,0x2a,0xc4,0xce,0x83,0xf2,0xf5,0xb0,0xf7,0x0c,0xbc,0xf7,0x11,0x14,0xbf,0x0d,
    0xc3,0x4b,0xc1,0x54,0x08,0x01,0x79,0xe0,0x34,0x1d,0xd4,0x54,0x50,0x99,0xe0,0x98,0xa3,0x77,
    0x44,0xd0,0x02,0x18,0xd1,0x00,0xe5,0xef,0x41,0xe7,0x27,0xd0,0xf5,0x39,0xd4,0xf7,0xc0,0xb8,
    0x76,0x18,0xdc,0x08,0x11,0x4d,0x60,0xb4,0xd7,0xc2,0x7d,0x31,0xb5,0x74,0x8b,0xa9,0x35,0x4f,
    0x89,0xa3,0xb9,0x19,0x87,0xf8,0x6b,0xe2,0x98,0xf8,0x23,0x2a,0x01,0xd4,0x28,0x18,0x6c,0x85,
    0x82,0xd7,0x60,0x5d,0x0f,0x6c,0xf9,0x00,0x16,0xae,0x83,0x21,0x85,0xe0,0x93,0x05,0xc3,0x16,
    0xc1,0xe4,0x16,0xdd,0x13,0x97,0x41,0xcc,0x42,0xf0,0x99,0x0d,0x6e,0xb3,0x40,0x59,0xc1,0xd9,
    0x06,0xc3,0x1b,0xa0,0xa6,0x13,0x76,0x5e,0x82,0xad,0xe7,0xa1,0xa2,0x13,0x12,0xdf,0x80,0xd0,
    0x3a,0x08,0xa9,0x47,0x22,0x9b,0x1e,0x88,0xa9,0xf9,0xba,0x44,0xb7,0xb6,0x28,0x51,0x96,0xed,
    0xa2,0x2c,0xf7,0xc4,0x61,0xe4,0x13,0x94,0x19,0xd4,0x48,0x48,0x5c,0x00,0x6b,0xf7,0x41,0xe7,
    0x19,0x58,0xb2,0x05,0x86,0x16,0x81,0xdb,0x64,0x08,0xb6,0xc2,0xb4,0x66,0x58,0xd3,0x0d,0xbb,
    0xcf,0xc1,0xda,0x43,0x60,0x5d,0x0b,0xcf,0x95,0x82,0xf7,0x6c,0x70,0xca,0x05,0xa7,0x3c,0x08,
    0x2e,0x81,0x31,0x6d,0xd0,0xd8,0x0d,0xdd,0x9f,0xc1,0x3b,0xe7,0x21,0x7d,0x03,0x04,0x2d,0x85,
    0xc0,0xa5,0x1a,0xc0,0x13,0x89,0x5a,0x79,0x4f,0x4c,0xcd,0x3b,0x94,0xa8,0xf8,0x5e,0x51,0xf1,
    0x0f,0x71,0x18,0x09,0x6a,0x38,0x28,0x0b,0x4c,0xac,0x82,0x7d,0x1f,0x41,0xcf,0x45,0xc8,0x6e,
    0x06,0xe7,0x64,0x50,0x63,0x61,0x70,0x01,0x2c,0x78,0x1b,0x8e,0x7e,0x02,0xdf,0xdc,0x85,0x3f,
    0xfc,0x19,0xde,0xeb,0x83,0x92,0xad,0x90,0xd2,0x06,0xb1,0x4b,0xc0,0x58,0x0a,0xbe,0xf3,0x21,
    0xa8,0x04,0xf2,0xb7,0xc0,0x91,0x2f,0xe1,0xd0,0x35,0xc8,0xdd,0x0a,0x01,0xd5,0xe0,0x5f,0x03,
    0x91,0x5a,0x1a,0x56,0x3e,0x94,0xa8,0x15,0x87,0xb5,0x13,0x38,0xa5,0x1f,0xbd,0x06,0x10,0x0b,
    0x2a,0x0e,0x52,0x17,0x43,0x77,0x9f,0x0e,0x30,0xa5,0x0e,0x54,0x22,0xa8,0x24,0x78,0x6e,0x8e,
    0x0e,0xa0,0x15,0xe5,0x5f,0x7f,0x80,0xbf,0xff,0x03,0x6e,0xdf,0x87,0xcb,0x37,0x60,0xc7,0x59,
    0x28,0xdb,0x06,0xa3,0x9a,0xc0,0x6f,0x1e,0x78,0xcc,0x85,0xac,0xb7,0x75,0x80,0x63,0xbf,0x83,
    0xbc,0x6d,0x60,0xa8,0x02,0xbf,0xc5,0x76,0x00,0x4d,0x1b,0x24,0x6a,0xc5,0x47,0x4a,0x94,0xf9,
    0xec,0x4f,0x00,0xc3,0x40,0x8d,0x80,0xd4,0x2a,0x38,0x78,0x0e,0xba,0xce,0x43,0x5a,0x2d,0xfa,
    0xfb,0x44,0x88,0xb6,0x41,0xe1,0x5a,0xe8,0xfd,0x2d,0xdc,0xff,0x9e,0x7f,0xb1,0x9b,0x77,0x61,
    0xcb,0x29,0xc8,0x6c,0x87,0x00,0x2d,0x65,0x73,0x20,0xf3,0x4d,0xe8,0xd5,0x34,0xe2,0x2b,0x98,
    0xf5,0x2e,0x18,0x2a,0xc0,0xb7,0xb2,0x1f,0xa0,0x05,0x89,0x6c,0x3c,0xaf,0x01,0x9c,0xd3,0x03,
    0x68,0x3e,0x54,0x4f,0x43,0x4a,0x25,0x1c,0x3c,0xab,0x03,0xa4,0x6a,0x00,0xf1,0x3a,0x60,0x74,
    0x1e,0xcc,0x6d,0xff,0xf7,0x00,0xb7,0x9e,0x02,0xac,0x01,0xc3,0x7c,0x70,0x9d,0x0d,0x99,0x1d,
    0xba,0x42,0x1e,0xbd,0xae,0x03,0xf8,0x97,0x83,0x4f,0x05,0x18,0x35,0x69,0x6e,0x7e,0x0a,0xa0,
    0xa5,0x40,0x0b,0xf0,0x14,0xe0,0x25,0x48,0xa9,0x80,0xee,0x73,0x7a,0x0a,0xec,0x27,0xa0,0xbd,
    0x8f,0x87,0x18,0x1b,0x14,0xbd,0x09,0xc7,0x3e,0x81,0xfb,0x5a,0x0a,0x1e,0xe9,0x29,0xb8,0x72,
    0x03,0x76,0x9e,0x81,0xd2,0xad,0x90,0xd4,0x00,0x3e,0x05,0xfa,0xa4,0xcc,0xea,0x80,0x23,0x9f,
    0xc3,0x31,0xed,0x04,0xb6,0x80,0x7f,0x19,0x78,0x97,0x83,0xb1,0x09,0x22,0xed,0xd3,0x52,0x4b,
    0x81,0x56,0x84,0x96,0x87,0x7a,0x10,0x0d,0x20,0x16,0x92,0x4b,0xa1,0xf3,0x14,0xf4,0x9c,0x87,
    0xac,0x46,0x70,0x18,0xa3,0x9f,0x40,0x4c,0x1e,0xcc,0xef,0x80,0xc3,0x97,0x7f,0x56,0x84,0x67,
    0xa0,0x64,0x33,0x4c,0x5a,0x09,0xbf,0xae,0x84,0xf0,0x22,0xf0,0xca,0x07,0xc3,0x3c,0xc8,0xdb,
    0xa0,0x03,0x1c,0xfa,0x02,0x72,0x36,0x81,0x9f,0xd6,0x2d,0x65,0x10,0x51,0x8f,0x44,0xd4,0x3f,
    0x14,0x63,0x9d,0xbd,0x08,0xf5,0x36,0x54,0x96,0x27,0x7a,0x0d,0xc4,0x42,0x7c,0x01,0xb4,0xef,
    0x81,0xbd,0xa7,0xa1,0x7a,0x3d,0xbc,0x60,0x03,0x97,0xf1,0x10,0x30,0x0d,0xd2,0x1b,0x60,0xf5,
    0x01,0x5d,0x19,0xdb,0xbb,0x61,0xe6,0x6b,0x10,0x3d,0x0f,0x06,0x65,0x83,0xca,0x00,0x35,0x1d,
    0x0c,0x05,0x90,0xb8,0x1c,0xea,0xf7,0x41,0xd7,0x15,0xd8,0x7c,0x06,0xd2,0xd6,0x82,0x7f,0x29,
    0xf8,0x94,0x23,0x61,0x4b,0x9e,0x48,0x44,0xed,0x3d,0x31,0xd6,0x6a,0x6d,0x68,0x6e,0x11,0x15,
    0x7f,0x5d,0x94,0xe5,0x47,0xbd,0x0b,0x86,0x83,0x29,0x03,0x66,0x37,0xc3,0x5b,0xfb,0x61,0x73,
    0x0f,0xcc,0x5f,0x0d,0xd1,0x56,0x18,0x94,0x02,0xbf,0x2a,0x80,0xb4,0x7a,0x48,0x6d,0x80,0xf8,
    0x0a,0x88,0x9c,0x03,0x83,0xb2,0xc0,0x49,0x93,0xe5,0x29,0xba,0x32,0x0e,0xab,0x82,0xca,0x9d,
    0xb0,0xfd,0x1c,0x6c,0xd1,0x26,0xe4,0x6f,0xc0,0xb2,0x02,0x0c,0x65,0xe0,0x5f,0x81,0x84,0x56,
    0x3f,0x90,0xb0,0x9a,0xaf,0xc4,0xb8,0xb4,0x55,0x4b,0x41,0x9e,0x28,0x4b,0x97,0x28,0xf3,0x77,
    0xba,0x10,0x99,0xc1,0x6b,0x0c,0x0c,0xb3,0x42,0xc9,0x1a,0xd8,0x7d,0x02,0x76,0x7c,0x08,0x85,
    0xaf,0xc3,0xb0,0x02,0x88,0xc8,0x06,0x5f,0x4d,0x82,0x27,0xe8,0xda,0xa0,0x0d,0x2d,0x95,0xa2,
    0x03,0xf8,0xcd,0x82,0xa1,0x95,0xb0,0x70,0x0b,0xbc,0x7f,0x01,0x0e,0x5c,0x86,0xda,0xbd,0xfa,
    0x8c,0x88,0xaa,0x84,0xc0,0x0a,0xfb,0x9e,0x20,0x21,0x55,0xf7,0x09,0xab,0xee,0x11,0xe3,0x52,
    0x9b,0x06,0x10,0x27,0xca,0xb2,0x4a,0x94,0xf9,0xa6,0x5e,0x88,0xf1,0xe0,0x38,0x02,0x3c,0x93,
    0xe0,0xe5,0x05,0xb0,0xfa,0x7d,0x38,0x72,0x09,0x76,0x1d,0x87,0xd2,0xb7,0xc0,0x5c,0x0c,0xee,
    0x29,0xa0,0x46,0xf7,0xbb,0x06,0x90,0x0a,0x5e,0xd9,0x10,0x5f,0x0d,0x15,0xdb,0x60,0xf7,0x79,
    0x38,0xfe,0x25,0xac,0x3f,0x0e,0x53,0xd7,0x40,0xd8,0x22,0xf0,0x2b,0x82,0x60,0x6d,0x5b,0xaa,
    0xd6,0x16,0xd8,0x5b,0x12,0x52,0xf5,0xaa,0x84,0xd5,0x98,0xf5,0x71,0x6c,0x3f,0x85,0xb8,0xf3,
    0x76,0x45,0xb4,0x43,0x68,0xa9,0x88,0x85,0xd0,0x54,0xc8,0x5a,0x06,0x6b,0xf6,0xc0,0x9e,0x53,
    0xf0,0xce,0x21,0xa8,0xde,0x08,0xd3,0x9b,0x20,0xad,0x4e,0x4f,0xc5,0xe4,0xe5,0x30,0x75,0x25,
    0xe4,0xbc,0x01,0xb5,0xbb,0x60,0xdb,0x29,0xd8,0x77,0x09,0xd6,0x1d,0x83,0xd9,0xeb,0xe1,0xc5,
    0x2a,0xf0,0x2c,0x00,0xef,0xf9,0x10,0x5c,0xa1,0x05,0x7f,0x28,0xc1,0xe5,0x17,0x24,0xb8,0xd2,
    0x26,0xe1,0xcb,0xb5,0x71,0x6c,0x75,0x12,0x35,0x22,0x41,0x54,0xdc,0x06,0x51,0x96,0x9b,0xa2,
    0x2c,0x8f,0xed,0x6a,0xa8,0xd5,0x82,0x4b,0x3c,0x84,0xa7,0xc1,0xb8,0x12,0x28,0xef,0x80,0x75,
    0x07,0xe1,0xfd,0xd3,0x70,0xb0,0x0f,0xba,0x2f,0x42,0xd7,0x05,0xfd,0x79,0xe8,0x63,0x38,0x74,
    0x19,0xf6,0x5f,0x84,0xcd,0x1f,0x42,0xcd,0x4e,0x98,0xbc,0x0a,0x5e,0x28,0x07,0xc3,0x5c,0xf0,
    0x2e,0x04,0xbf,0x62,0x24,0xb0,0xe4,0x91,0x04,0x97,0xdd,0x92,0xe0,0xd2,0x4d,0x62,0xa8,0x1c,
    0x69,0x5f,0x48,0xf4,0xad,0x68,0x68,0xa8,0xa8,0xb8,0x99,0xa2,0xcc,0x7b,0x45,0x99,0xef,0xfc,
    0xa4,0x0b,0x23,0x74,0x5d,0x70,0xd7,0x6a,0xc2,0x06,0x05,0xab,0xa0,0x63,0x3f,0xec,0x3f,0x0b,
    0xbd,0x97,0x74,0x9d,0xe8,0xb9,0x04,0x87,0x3f,0x86,0xae,0x8b,0xb0,0xee,0x08,0x2c,0xd8,0x00,
    0x09,0x35,0x10,0x38,0x47,0x5f,0x60,0x3d,0xf3,0x21,0xa0,0x18,0xed,0x1e,0x21,0x01,0xc5,0x77,
    0x24,0xb0,0xa4,0x93,0xa0,0x32,0xab,0x04,0x2e,0x0c,0x1b,0xb0,0x94,0xc6,0x85,0x8b,0xb2,0xcc,
    0x15,0x65,0x3e,0x29,0xca,0xfc,0x83,0x0e,0xa1,0x15,0xe5,0x4b,0xfa,0xd3,0x73,0x3c,0x3c,0x97,
    0x0d,0x49,0x0b,0x21,0x75,0x09,0xa4,0xd7,0xeb,0x3e,0xb5,0x11,0xa6,0xad,0x80,0xf4,0x15,0x30,
    0xae,0x16,0x86,0x96,0x40,0xb0,0xb6,0x2d,0xf7,0x6f,0xd0,0xda,0x94,0x34,0xcc,0x43,0x02,0xe6,
    0xff,0x20,0x86,0xa2,0x93,0x04,0x2d,0x98,0x27,0x86,0x92,0x08,0x94,0xd5,0xf5,0x19,0xc0,0x53,
    0x13,0x95,0xf8,0xbc,0x28,0x4b,0xa5,0x28,0xf3,0x09,0x51,0xe6,0xdb,0x7a,0x3a,0x9e,0xce,0x89,
    0xa7,0xde,0x3f,0x98,0x94,0x26,0x4e,0x5a,0x17,0xbc,0x02,0x2a,0x19,0x1c,0x52,0xc1,0x69,0x0a,
    0xb8,0x65,0xc2,0xa0,0x99,0xe0,0x63,0x43,0xbb,0xc4,0x88,0xdf,0xec,0xc7,0xe2,0x37,0xe7,0x8e,
    0x18,0xe6,0x9e,0x14,0x43,0x51,0x95,0x04,0x14,0xbd,0x38,0x30,0xee,0x33,0x13,0x35,0xc4,0x4d,
    0x54,0xd2,0x10,0x51,0xe6,0xc2,0xfe,0x74,0x7c,0x6d,0x1f,0xcf,0xf6,0xc0,0xfd,0x1d,0xf2,0xcc,
    0x35,0x90,0x51,0xa0,0x5e,0xee,0xef,0x04,0x6d,0x64,0xa7,0x82,0xcb,0xb4,0x7e,0x80,0x3c,0xf0,
    0xcd,0x43,0xfc,0x6c,0xdf,0x88,0x7f,0x7e,0xa7,0xf8,0x15,0x14,0x8a,0x4f,0xf1,0x10,0x4c,0x85,
    0xee,0x03,0xe3,0xfe,0xc2,0x44,0x25,0x45,0xa0,0x2c,0x56,0x51,0xe6,0x8d,0xa2,0xcc,0x17,0x44,
    0xc5,0xdf,0x10,0x35,0xf2,0xae,0x38,0x24,0x3e,0xc0,0x71,0x34,0x38,0x8d,0xd5,0x77,0x04,0x97,
    0x49,0xe0,0x9a,0x06,0x6e,0x53,0xc0,0x7d,0xaa,0x7d,0x95,0x17,0xcf,0x8c,0xbf,0x89,0x57,0xf6,
    0x5d,0xf1,0xb1,0xfe,0x49,0x7c,0xac,0x17,0xc4,0x77,0xd6,0x26,0x0c,0xf9,0x56,0x31,0xcc,0x36,
    0x0e,0x8c,0xf3,0x1f,0x4d,0xbb,0x48,0xa2,0x12,0x42,0x45,0x59,0x46,0x8a,0x32,0xe7,0xa3,0x2c,
    0x6d,0x76,0xb1,0x72,0x48,0xb8,0x2e,0x8e,0xa3,0xee,0x89,0xf3,0xe8,0xc7,0x76,0x69,0xd6,0x36,
    0x68,0xb7,0x54,0x70,0x4f,0x45,0x3c,0xd2,0x1e,0x8b,0x47,0xfa,0x3d,0xf1,0xcc,0xb8,0x2e,0x5e,
    0x59,0x5d,0xe2,0x3d,0x73,0x95,0xf8,0xe4,0xe4,0x8b,0xc1,0x36,0x92,0xa0,0xc2,0xff,0xef,0x72,
    0xfa,0x73,0x43,0x0d,0xf7,0x13,0x15,0x6b,0x16,0x35,0xc2,0x26,0x8e,0xf1,0x2d,0xe2,0x90,0xb4,
    0x43,0x9c,0x47,0x1d,0x16,0x97,0xb1,0xa7,0xc5,0x65,0x7c,0x9f,0xb8,0x26,0xf7,0x89,0xeb,0xa4,
    0xd3,0xe2,0x9e,0x7a,0x58,0x3c,0xd2,0x77,0x88,0xd7,0xb4,0x56,0xf1,0xcc,0xb2,0xe1,0x9b,0x65,
    0xd1,0xae,0xf6,0x03,0xbf,0x37,0xd0,0xfe,0x09,0x19,0x14,0xf0,0x1b,0x59,0x3c,0x88,0x14,0x00,
    0x00,0x00,0x00,0x49,0x45,0x4e,0x44,0xae,0x42,0x60,0x82,
};


static PixelsRef EmbeddedMediaServiceIcon(std::wstring_view service) {
    // Official site favicons embedded at build time (no lookups in the running mod).
    // SoundCloud: https://a-v2.sndcdn.com/assets/images/sc-icons/favicon-48x48-8466dd3758.png
    // Spotify: https://open.spotify.com/favicon.ico
    // YouTube / YouTube Music: https://www.youtube.com/favicon.ico and https://music.youtube.com/favicon.ico
    struct Brand {
        std::wstring_view name;
        const uint8_t* bytes;
        size_t size;
        std::once_flag once;
        PixelsRef icon;
    };
    static Brand icons[]={
        {L"SoundCloud",kSoundCloudIconPng,sizeof(kSoundCloudIconPng)},
        {L"Spotify",kSpotifyIconPng,sizeof(kSpotifyIconPng)},
        {L"YouTube",kYouTubeIconPng,sizeof(kYouTubeIconPng)},
        {L"YouTube Music",kYouTubeMusicIconPng,sizeof(kYouTubeMusicIconPng)}
    };
    for(auto& brand:icons){
        if(brand.name!=service)continue;
        std::call_once(brand.once,[&]{
            BitmapPixels pixels;
            const std::vector<uint8_t> png(brand.bytes,brand.bytes+brand.size);
            if(DecodeImageBytesToPixels(png,&pixels))brand.icon=PixelsRef(std::move(pixels));
        });
        return brand.icon;
    }
    return {};
}

PixelsRef FindMediaSourceIcon(const std::wstring& sourceAppUserModelId) {
    PixelsRef pixels;
    if (IsBrowserMediaSource(sourceAppUserModelId)) {
        // Continue searching for the browser window anyway to retrieve
        // the browser's app icon or the PWA's app icon.
    }

    const std::wstring sourceLower = ToLowerCopy(sourceAppUserModelId);
    HWND found = nullptr;
    std::pair<const std::wstring*, HWND*> data{&sourceLower, &found};
    EnumWindows(FindMediaSourceWindowProc, reinterpret_cast<LPARAM>(&data));
    if (found) {
        pixels = GetWindowIconPixels(found, 32);
    }
    if (!pixels) {
        // No window owned by a matching executable (Store apps run under
        // ApplicationFrameHost): ask the shell for the app's own icon instead.
        pixels = AppIconFromAumid(sourceAppUserModelId, 64);
    }
    return pixels;
}

std::vector<uint8_t> ReadWinRtStreamBytes(
    const winrt::Windows::Storage::Streams::IRandomAccessStreamReference& reference) {
    std::vector<uint8_t> bytes;
    if (!reference) {
        return bytes;
    }

    auto stream = reference.OpenReadAsync().get();
    if (!stream) {
        return bytes;
    }

    const uint64_t size64 = stream.Size();
    if (size64 == 0 || size64 > 8 * 1024 * 1024) {
        return bytes;
    }

    const uint32_t size = static_cast<uint32_t>(size64);
    winrt::Windows::Storage::Streams::DataReader reader(stream.GetInputStreamAt(0));
    reader.LoadAsync(size).get();
    bytes.resize(size);
    reader.ReadBytes(winrt::array_view<uint8_t>(bytes.data(), bytes.data() + bytes.size()));
    return bytes;
}

void TriggerNudge() {
    // If we're parked (auto-hidden), any real event must wake us regardless
    // of the normal throttle, or it'd never be seen until the next hook/
    // hotkey/fullscreen-recheck wake.
    const bool wasParked = g_autoHiddenParked.exchange(false, std::memory_order_relaxed);
    const double now = NowSeconds();
    const double previous = g_lastNudgeTime.load();
    if (!wasParked && now - previous < 0.45) {
        return;
    }
    g_lastNudgeTime = now;
    HWND hwnd = g_hwnd;
    if (hwnd) {
        PostMessageW(hwnd, WM_APP_NEW_EVENT, 0, 0);
    }
}

// Chooses which SMTC session the island should follow.
//
// GetCurrentSession() returns whatever Windows last treated as the foreground
// media app, which is often a stale or paused session belonging to a different
// player. Following it blindly meant a player that was genuinely playing could
// be ignored entirely -- the reason VLC frequently produced no reaction at all
// while Spotify worked. Prefer the current session when it is actually playing,
// otherwise the first session that is, and only then fall back to the current
// one so paused/idle state still shows.
winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSession SelectActiveMediaSession(
    winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionManager const& manager,
    const std::wstring& preferredAumid) {
    using PlaybackStatus =
        winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionPlaybackStatus;

    auto sessionIsPlaying = [](auto const& candidate) -> bool {
        if (!candidate) {
            return false;
        }
        try {
            return candidate.GetPlaybackInfo().PlaybackStatus() == PlaybackStatus::Playing;
        } catch (...) {
            return false;
        }
    };

    winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSession current = nullptr;
    try {
        current = manager.GetCurrentSession();
    } catch (...) {
    }

    // The user picked a source (dock / menu): follow it, playing or not.
    if (!preferredAumid.empty()) {
        decltype(current) firstMatch{nullptr};
        try {
            const bool currentMatches=current&&preferredAumid==current.SourceAppUserModelId().c_str();
            if(currentMatches&&sessionIsPlaying(current))return current;
            for (auto const& candidate : manager.GetSessions()) {
                if (preferredAumid != candidate.SourceAppUserModelId().c_str()) continue;
                if(sessionIsPlaying(candidate))return candidate;
                if(!firstMatch)firstMatch=candidate;
            }
            if(currentMatches)return current;
        } catch (...) {
        }
        if(firstMatch)return firstMatch;
    }

    if (sessionIsPlaying(current)) {
        return current;
    }

    try {
        for (auto const& candidate : manager.GetSessions()) {
            if (sessionIsPlaying(candidate)) {
                return candidate;
            }
        }
    } catch (...) {
    }

    return current;
}

// Exe name for path-style AUMIDs (classic desktop apps), friendly name otherwise.
std::wstring MediaSourceDisplayName(const std::wstring& aumid) {
    std::wstring name = FriendlyMediaSourceName(aumid);
    if (name.find(L'\\') != std::wstring::npos || name.find(L'/') != std::wstring::npos ||
        name.find(L':') != std::wstring::npos) {
        name = StripExtension(BaseNameFromPath(aumid));
        if (!name.empty()) {
            name[0] = static_cast<wchar_t>(towupper(name[0]));
        }
    }
    return name.empty() ? std::wstring(L"Media") : name;
}

struct MediaSourceTracker {
    // Auto mode / dock pick bookkeeping (see ChooseMediaSourceAumid).
    std::unordered_map<std::wstring, bool> wasPlaying;      // playing state at the previous poll
    std::unordered_map<std::wstring, uint64_t> startedSeq;  // when each source last STARTED playing (higher = newer)
    uint64_t seqCounter = 0;
    std::wstring dockOverride;                              // temporary dock pick; empty = none
    uint64_t dockOverrideBaseSeq = 0;                       // any start newer than this ends the dock pick
    unsigned dockOverrideRevSeen = 0;
    std::vector<std::wstring> order;                     // first seen = first in the dock
    std::unordered_map<std::wstring, PixelsRef> icons;
    std::unordered_map<std::wstring, double> iconRetry;  // next retry time, independent of notifications
};

template<class Sessions>
bool CollectMediaSources(
    winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionManager const& manager,
    Sessions const& sessions, MediaSourceTracker& tracker, std::vector<MediaSourceInfo>* out) {
    using PlaybackStatus =
        winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionPlaybackStatus;

    std::vector<std::pair<std::wstring, bool>> live;  // AUMID, playing
    try {
        for (auto const& session : sessions) {
            std::wstring aumid = session.SourceAppUserModelId().c_str();
            if (aumid.empty()) continue;
            bool playing = false;
            try {
                playing = session.GetPlaybackInfo().PlaybackStatus() == PlaybackStatus::Playing;
            } catch (...) {
            }
            auto it = std::find_if(live.begin(), live.end(),
                                   [&](const auto& e) { return e.first == aumid; });
            if (it != live.end()) {
                it->second = it->second || playing;
            } else {
                live.emplace_back(std::move(aumid), playing);
            }
        }
    } catch (...) {
        return false;  // keep whatever the dock showed before
    }

    // Remember when each source last STARTED playing (not playing -> playing).
    // Auto mode follows the newest start.
    {
        std::wstring currentAumid;
        try {
            auto current = manager.GetCurrentSession();
            if (current) {
                currentAumid = current.SourceAppUserModelId().c_str();
            }
        } catch (...) {
        }

        // A source that disappeared forgets its history, so reopening it counts as a fresh start.
        for (auto it = tracker.wasPlaying.begin(); it != tracker.wasPlaying.end();) {
            const std::wstring& id = it->first;
            const bool stillLive = std::any_of(live.begin(), live.end(),
                                               [&](const auto& e) { return e.first == id; });
            if (stillLive) {
                ++it;
            } else {
                tracker.startedSeq.erase(id);
                it = tracker.wasPlaying.erase(it);
            }
        }

        std::vector<std::wstring> started;
        for (const auto& e : live) {
            bool& was = tracker.wasPlaying[e.first];
            if (e.second && !was) {
                started.push_back(e.first);
            }
            was = e.second;
        }
        // Several sources starting inside one poll: the one Windows calls "current" counts as newest.
        std::stable_sort(started.begin(), started.end(),
                         [&](const std::wstring& a, const std::wstring& b) {
                             return a != currentAumid && b == currentAumid;
                         });
        for (const std::wstring& id : started) {
            tracker.startedSeq[id] = ++tracker.seqCounter;
        }
    }

    // Stable order: new sources go on the end, vanished ones drop out.
    tracker.order.erase(
        std::remove_if(tracker.order.begin(), tracker.order.end(),
                       [&](const std::wstring& id) {
                           return std::none_of(live.begin(), live.end(),
                                               [&](const auto& e) { return e.first == id; });
                       }),
        tracker.order.end());
    for (const auto& e : live) {
        if (std::find(tracker.order.begin(), tracker.order.end(), e.first) == tracker.order.end()) {
            tracker.order.push_back(e.first);
        }
    }
    for (auto it = tracker.icons.begin(); it != tracker.icons.end();) {
        if (std::find(tracker.order.begin(), tracker.order.end(), it->first) == tracker.order.end()) {
            tracker.iconRetry.erase(it->first);
            it = tracker.icons.erase(it);
        } else {
            ++it;
        }
    }

    out->clear();
    for (const std::wstring& id : tracker.order) {
        MediaSourceInfo info;
        info.aumid = id;
        info.name = MediaSourceDisplayName(id);
        info.badge = MediaSourceBadge(info.name);
        for (const auto& e : live) {
            if (e.first == id) info.playing = e.second;
        }

        PixelsRef& icon = tracker.icons[id];
        if (!icon) {  // window enumeration is not free, so retry rarely
            const auto now = NowSeconds();
            double& retryAt = tracker.iconRetry[id];
            if (now >= retryAt) {
                icon = FindMediaSourceIcon(id);
                retryAt = now + 12.0;
            }
        }
        info.icon = icon;
        out->push_back(std::move(info));
    }
    return true;
}

// Which source should the island show?  Returns "" to fall back to the system's current session.
//   1. Dock pick: temporary. Ends when something NEW starts playing anywhere, or when
//      that app goes away. After that, the lock or Auto applies again.
//   2. Locked app (right-click menu): wins over Auto.
//   3. Auto: the playing app that started most recently. If it closes, the next most
//      recent playing app. With nothing playing: the app that played last.
std::wstring ChooseMediaSourceAumid(MediaSourceTracker& tracker, const std::wstring& lockedAumid) {
    auto exists = [&](const std::wstring& id) {
        return std::find(tracker.order.begin(), tracker.order.end(), id) != tracker.order.end();
    };
    auto seqOf = [&](const std::wstring& id) -> uint64_t {
        auto it = tracker.startedSeq.find(id);
        return it == tracker.startedSeq.end() ? 0 : it->second;
    };

    // Pick up a new dock request (or an Auto reset from the menu).
    const unsigned rev = g_dockOverrideRev.load();
    if (rev != tracker.dockOverrideRevSeen) {
        tracker.dockOverrideRevSeen = rev;
        {
            std::lock_guard lock(g_mediaSourceMutex);
            tracker.dockOverride = g_dockOverrideAumid;
        }
        tracker.dockOverrideBaseSeq = tracker.seqCounter;
    }

    if (!tracker.dockOverride.empty()) {
        bool somethingNewStarted = false;
        for (const std::wstring& id : tracker.order) {
            if (seqOf(id) > tracker.dockOverrideBaseSeq) {
                somethingNewStarted = true;
                break;
            }
        }
        if (!exists(tracker.dockOverride) || somethingNewStarted) {
            tracker.dockOverride.clear();  // back to the lock / Auto
        } else {
            return tracker.dockOverride;
        }
    }

    if (!lockedAumid.empty() && exists(lockedAumid)) {
        return lockedAumid;
    }

    // Auto. Playing sources beat paused ones; within each group the newest start wins.
    std::wstring best;
    bool bestPlaying = false;
    uint64_t bestSeq = 0;
    for (const std::wstring& id : tracker.order) {
        const auto pit = tracker.wasPlaying.find(id);
        const bool playing = pit != tracker.wasPlaying.end() && pit->second;
        const uint64_t seq = seqOf(id);
        if (best.empty() || (playing && !bestPlaying) || (playing == bestPlaying && seq > bestSeq)) {
            best = id;
            bestPlaying = playing;
            bestSeq = seq;
        }
    }
    if (!bestPlaying && bestSeq == 0) {
        return std::wstring();  // nothing has ever played: let Windows decide
    }
    return best;
}

// GSMTC callbacks only wake the existing worker. The duplicate keeps the kernel
// event alive even if a callback is already in flight during shutdown.
class MediaChangeNotifications {
    using Manager = winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionManager;
    using Session = winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSession;
    struct Watch {
        Session session;
        Session::PlaybackInfoChanged_revoker playback;
        Session::MediaPropertiesChanged_revoker media;
        std::shared_ptr<std::atomic<uint64_t>> revision;
    };

    std::shared_ptr<winrt::handle> wake_;
    Manager::SessionsChanged_revoker sessions_;
    Manager::CurrentSessionChanged_revoker current_;
    std::vector<Watch> watches_;
    double retryAt_ = 0.0;

    static auto Signal(std::shared_ptr<winrt::handle> wake) {
        return [wake = std::move(wake)](auto const&, auto const&) noexcept {
            SetEvent(wake->get());
        };
    }

public:
    explicit MediaChangeNotifications(HANDLE event) {
        if (!event) return;
        auto wake = std::make_shared<winrt::handle>();
        HANDLE copy = nullptr;
        if (DuplicateHandle(GetCurrentProcess(), event, GetCurrentProcess(), &copy,
                            0, FALSE, DUPLICATE_SAME_ACCESS)) {
            wake->attach(copy);
            wake_ = std::move(wake);
        }
    }

    void Reset() noexcept {
        watches_.clear();
        sessions_.revoke();
        current_.revoke();
        retryAt_ = 0.0;
    }

    uint64_t Revision(const Session& session) const {
        for(const auto& watched:watches_)
            if(watched.session==session)return watched.revision->load(std::memory_order_relaxed);
        return 0;
    }
    template<class Sessions>
    void Sync(Manager const& manager, Sessions const& live) {
        if (!wake_) return;
        std::erase_if(watches_, [&](const Watch& watched) {
            return std::find(live.begin(), live.end(), watched.session) == live.end();
        });
        const double now = NowSeconds();
        if (now < retryAt_) return;
        try {
            if (!sessions_) sessions_ = manager.SessionsChanged(winrt::auto_revoke, Signal(wake_));
            if (!current_) current_ = manager.CurrentSessionChanged(winrt::auto_revoke, Signal(wake_));
            for (const auto& session : live) {
                if (std::any_of(watches_.begin(), watches_.end(),
                                [&](const Watch& watched) { return watched.session == session; })) {
                    continue;
                }
                auto revision=std::make_shared<std::atomic<uint64_t>>(1);
                watches_.push_back({session,
                    session.PlaybackInfoChanged(winrt::auto_revoke, Signal(wake_)),
                    session.MediaPropertiesChanged(winrt::auto_revoke,
                        [wake=wake_,revision](auto const&,auto const&) noexcept {
                            revision->fetch_add(1,std::memory_order_relaxed);
                            SetEvent(wake->get());
                        }), revision});
            }
        } catch (...) {
            // Polling is still available if a player vanishes or registration fails.
            retryAt_ = now + 5.0;
        }
    }
};

static constexpr DWORD kMediaFallbackMs = 1500;
static constexpr ULONGLONG kMediaMinRefreshMs = 100;

static DWORD WaitForMediaRefresh(HANDLE stop, HANDLE wake, ULONGLONG started, DWORD timeout) {
    const HANDLE waits[]{stop, wake};
    const DWORD result = WaitForMultipleObjects(wake ? 2 : 1, waits, FALSE, timeout);
    if (result == WAIT_OBJECT_0 + 1) {
        const auto elapsed = GetTickCount64() - started;
        if (elapsed < kMediaMinRefreshMs &&
            WaitForSingleObject(stop, static_cast<DWORD>(kMediaMinRefreshMs - elapsed)) == WAIT_OBJECT_0) {
            return WAIT_OBJECT_0;
        }
    }
    return result;
}

using PulseMediaSession=winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSession;
// An unresolved sample is not a new identity. Grace is bounded from the FIRST
// invalidation, not restarted on every short clip; a positive different site wins immediately.
struct ServiceLabelLatch {
    std::wstring name;
    bool verified=false;
    double deadline=0.0;
    void Clear(){name.clear();verified=false;deadline=0.;}
    void Confirm(std::wstring_view value){if(!value.empty()){name=value;verified=true;deadline=0.;}}
    void Invalidate(double now){
        if(verified&&!name.empty()){verified=false;deadline=now+1.5;}
    }
    std::wstring_view Display(double now)const{return verified||now<deadline?std::wstring_view(name):std::wstring_view{};}
};
struct MediaSiteKey {
    std::wstring title,artist,album;
    bool operator==(const MediaSiteKey&)const=default;
    bool Usable()const{return !title.empty();}
};
// WinRT can replace the wrapper even when the underlying media has not changed.
// A short handoff is allowed only for a unique source and the exact confirmed metadata.
static bool CanReuseMediaSite(const MediaSiteKey& confirmed,const MediaSiteKey& incoming,
                              bool unique,bool hasLabel,double confirmedAt,double now) {
    return unique&&hasLabel&&confirmed.Usable()&&confirmed==incoming&&now-confirmedAt<=30.0&&now>=confirmedAt;
}
struct ConfirmedDockSite {
    PulseMediaSession session{nullptr};
    uint64_t revision=0;
    ServiceLabelLatch label;
    double retryAt=0.0;
    MediaSiteKey key;
    double confirmedAt=0.0;
};
static void ApplyConfirmedDockName(MediaSourceInfo& info,std::wstring_view site) {
    if(site.empty())return;
    info.name=site;
    info.badge=MediaSourceBadge(site);
    if(auto icon=EmbeddedMediaServiceIcon(site))info.icon=icon;
}
static bool DockRowsChanged(const std::vector<MediaSourceInfo>& a,const std::vector<MediaSourceInfo>& b) {
    if(a.size()!=b.size())return true;
    for(size_t i=0;i<a.size();++i)
        if(a[i].aumid!=b[i].aumid||a[i].name!=b[i].name||a[i].playing!=b[i].playing||
           (a[i].icon?a[i].icon->generation:0)!=(b[i].icon?b[i].icon->generation:0))return true;
    return false;
}

struct MediaFocusRequest {
    std::wstring app, title, source;
    ULONGLONG at = 0;
    bool uniquePlaying=false;
};
static std::mutex g_mediaFocusMutex;
static std::optional<MediaFocusRequest> g_mediaFocusRequest;

static bool MediaFocusStillCurrent(const MediaFocusRequest& request) {
    if (GetTickCount64() - request.at > 1800) return false;
    std::lock_guard lock(g_stateMutex);
    return g_state.media.available && g_state.media.sourceAppUserModelId == request.app &&
           g_state.media.title == request.title;
}
static bool IsFocusBrowserWindow(HWND window) {
    wchar_t cls[64]{};
    GetClassNameW(window, cls, ARRAYSIZE(cls));
    return wcsncmp(cls,L"Chrome_WidgetWin_",17)==0 || wcscmp(cls,L"MozillaWindowClass")==0 ||
           wcscmp(cls,L"OperaWindowClass")==0;
}
struct MediaFocusWindows {
    std::wstring app;
    bool browser=false, webApp=false, overflow=false;
    std::vector<HWND> windows;
};
static BOOL CALLBACK CollectFocusWindows(HWND hwnd, LPARAM param) {
    auto& find=*reinterpret_cast<MediaFocusWindows*>(param);
    if(!IsWindowVisible(hwnd)||hwnd==g_hwnd||GetWindow(hwnd,GW_OWNER))return TRUE;
    if(find.browser&&!IsFocusBrowserWindow(hwnd))return TRUE;
    const bool processMatch=WindowLooksLikeMediaSource(hwnd,find.app);
    if(!processMatch&&find.app.find(L'!')==find.app.npos)return TRUE;
    const auto id=WindowAppModelId(hwnd);
    const bool exact=!id.empty()&&id==find.app;
    if(find.webApp&&!exact)return TRUE;
    if(!exact&&!processMatch)return TRUE;
    if(find.browser&&!id.empty()&&id!=find.app)return TRUE;
    if(find.windows.size()>=8){find.overflow=true;return FALSE;}
    find.windows.push_back(hwnd);
    return TRUE;
}
static_assert(std::is_same_v<decltype(&CollectFocusWindows),WNDENUMPROC>);
static int FocusTabRank(std::wstring_view caption, const MediaFocusRequest& r) {
    const auto folded=BrowserFold(caption), track=BrowserFold(r.title);
    const auto service=BrowserCaptionService(caption,r.title);
    const auto expected=ServiceFromAdvertisedMetadata(r.source);
    if(!expected.empty()&&!service.empty()&&service!=expected)return 0;
    const bool match=BrowserTitleContainsTrack(folded,track);
    const bool audio=BrowserTabAudible(caption);
    if(!match){
        // Only a uniquely playing browser session and a positively labelled audible tab may bypass exact title matching.
        return r.uniquePlaying&&!expected.empty()&&BrowserAudibleTabService(caption)==expected?1:0;
    }
    const bool strong=audio||(!expected.empty()&&service==expected);
    const int rank=FocusCandidateRank(true,match && (expected.empty()||service==expected||audio),strong);
    return rank?rank+(audio?2:1):0;
}
static bool BringVerifiedPlayer(HWND window, const MediaFocusRequest& request) {
    if(!IsWindow(window)||!MediaFocusStillCurrent(request))return false;
    if(IsIconic(window))ShowWindowAsync(window,SW_RESTORE);
    // Respect Windows foreground policy; no synthetic Alt/keyboard or focus stealing workaround.
    return SetForegroundWindow(window)!=FALSE || GetForegroundWindow()==window;
}
static void ExecuteMediaFocus(const MediaFocusRequest& request) {
    if(!MediaFocusStillCurrent(request)||request.app.empty())return;
    const auto app=BrowserFold(request.app);
    MediaFocusWindows search{app,IsBrowserMediaSource(app),app.find(L"_crx_")!=app.npos};
    EnumWindows(CollectFocusWindows,reinterpret_cast<LPARAM>(&search));
    if(search.overflow||search.windows.empty())return;
    if(!search.browser||search.webApp){
        HWND chosen=nullptr;int best=0,count=0;
        for(HWND window:search.windows){
            wchar_t caption[512]{};
            GetWindowTextW(window,caption,ARRAYSIZE(caption));
            const bool exact=WindowAppModelId(window)==app;
            const bool title=BrowserTitleContainsTrack(BrowserFold(caption),BrowserFold(request.title));
            const int rank=exact&&title?3:title?2:exact?1:search.windows.size()==1?1:0;
            if(rank>best){best=rank;chosen=window;count=1;}
            else if(rank&&rank==best)++count;
        }
        if(chosen&&CanChooseFocusTarget(count,0))BringVerifiedPlayer(chosen,request);
        return;
    }
    if(request.title.empty())return;
    auto focusCurrentCaption=[&]{
        HWND candidate=nullptr;int best=0,count=0;
        for(HWND window:search.windows){
            wchar_t caption[512]{};
            if(!GetWindowTextW(window,caption,ARRAYSIZE(caption)))continue;
            const int rank=FocusTabRank(caption,request);
            if(rank<2)continue;
            if(rank>best){candidate=window;best=rank;count=1;}
            else if(rank==best)++count;
        }
        if(candidate&&CanChooseFocusTarget(count,0))BringVerifiedPlayer(candidate,request);
    };
    // Query only the browser's tab strip. No history, page content, navigation or guessed URL.
    ComPtr<IUIAutomation2> ui;
    if(FAILED(CoCreateInstance(__uuidof(CUIAutomation8),nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&ui)))||!ui){focusCurrentCaption();return;}
    if(FAILED(ui->put_ConnectionTimeout(80))||FAILED(ui->put_TransactionTimeout(120))){focusCurrentCaption();return;}
    ui->put_AutoSetFocus(FALSE);
    VARIANT type{};type.vt=VT_I4;type.lVal=UIA_TabControlTypeId;
    ComPtr<IUIAutomationCondition> strips,items;
    if(FAILED(ui->CreatePropertyCondition(UIA_ControlTypePropertyId,type,&strips)))return;
    type.lVal=UIA_TabItemControlTypeId;
    if(FAILED(ui->CreatePropertyCondition(UIA_ControlTypePropertyId,type,&items)))return;
    ComPtr<IUIAutomationCacheRequest> cache;
    if(FAILED(ui->CreateCacheRequest(&cache))||FAILED(cache->AddProperty(UIA_NamePropertyId)))return;
    const auto deadline=GetTickCount64()+650;
    HWND chosen=nullptr;
    ComPtr<IUIAutomationElement> chosenTab;
    int best=0,count=0,audibleCount=0;
    bool completeIdentity=true;
    for(HWND window:search.windows){
        if(GetTickCount64()>=deadline)return;
        if(WindowAppModelId(window).empty()&&search.windows.size()>1)completeIdentity=false;
        ComPtr<IUIAutomationElement> root,strip;
        if(FAILED(ui->ElementFromHandle(window,&root))||!root||
           FAILED(root->FindFirst(TreeScope_Descendants,strips.Get(),&strip))||!strip)return;
        ComPtr<IUIAutomationElementArray> tabs;
        if(FAILED(strip->FindAllBuildCache(TreeScope_Descendants,items.Get(),cache.Get(),&tabs))||!tabs)return;
        int n=0;if(FAILED(tabs->get_Length(&n))||n>80)return;
        for(int i=0;i<n;++i){
            if(GetTickCount64()>=deadline)return;
            ComPtr<IUIAutomationElement> tab;BSTR name=nullptr;
            if(FAILED(tabs->GetElement(i,&tab))||!tab||FAILED(tab->get_CachedName(&name)))return;
            const std::wstring_view caption(name?name:L"",name?SysStringLen(name):0);
            const int rank=FocusTabRank(caption,request);
            if(BrowserTabAudible(caption))++audibleCount;
            SysFreeString(name);
            if(rank>best){best=rank;chosen=window;chosenTab=tab;count=1;}
            else if(rank&&rank==best)++count;
        }
    }
    if(!chosen||!chosenTab||!CanChooseFocusTarget(count,0)||!MediaFocusStillCurrent(request))return;
    if(best==1&&!AllowUniqueAudibleFallback(request.uniquePlaying,completeIdentity,audibleCount,true))return;
    // Recheck identity and current accessible name: a tab may have closed or navigated during the scan.
    const auto id=WindowAppModelId(chosen);
    if((!id.empty()&&id!=app)||!WindowLooksLikeMediaSource(chosen,app))return;
    BSTR currentName=nullptr;
    if(FAILED(chosenTab->get_CurrentName(&currentName)))return;
    const int rank=currentName?FocusTabRank({currentName,SysStringLen(currentName)},request):0;
    SysFreeString(currentName);
    if(rank!=best)return;
    ComPtr<IUIAutomationSelectionItemPattern> selection;
    if(FAILED(chosenTab->GetCurrentPatternAs(UIA_SelectionItemPatternId,IID_PPV_ARGS(&selection)))||!selection)return;
    if(!BringVerifiedPlayer(chosen,request))return;
    if(MediaFocusStillCurrent(request))selection->Select();
}
static void ProcessMediaFocusRequest() {
    std::optional<MediaFocusRequest> request;
    {std::lock_guard lock(g_mediaFocusMutex);request=std::exchange(g_mediaFocusRequest,std::nullopt);}
    if(request){try{ExecuteMediaFocus(*request);}catch(...){/* source disappeared */}}
}

DWORD WINAPI MediaThreadProc(void*) {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);

    using Manager = winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionManager;
    using PlaybackStatus = winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionPlaybackStatus;

    Manager manager{nullptr};
    bool loggedUnavailable = false;
    int64_t pendingSeekBaseline = -1;  // guards against bogus "went backwards" readings
    MediaSourceTracker sourceTracker;
    winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSession siteSession{nullptr};
    std::wstring siteTrack,siteName;
    ServiceLabelLatch activeSiteLabel;
    uint64_t siteRevision=0;
    std::unordered_map<std::wstring,ConfirmedDockSite> confirmedDockSites;
    bool lastSitePlaying=false;
    double nextSiteProbe=0.0;
    ULONGLONG pendingSeekBaselineTickCount = 0;

    double nextArtCheck = 0.0;
    double artSettleUntil = 0.0;
    double artGraceUntil = 0.0;
    bool awaitingTrackArtwork = false;
    std::vector<uint8_t> lastThumbnail;
    MediaChangeNotifications notifications(g_mediaRefreshEvent);
    while (WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
        ProcessMediaFocusRequest();
        const auto started = GetTickCount64();
        bool deferredArtwork = false;
        MediaSnapshot next;
        std::vector<MediaSourceInfo> newSources;
        bool gotSources = false;
        PulseMediaSession dockProbeSession{nullptr};
        std::wstring dockProbeAumid;
        uint64_t dockProbeRevision=0;

        try {
            if (!manager) {
                manager = Manager::RequestAsync().get();
            }

            if (manager) {
                const auto sessions = manager.GetSessions();
                notifications.Sync(manager, sessions);
                const double cacheNow=NowSeconds();
                std::erase_if(confirmedDockSites,[&](const auto& entry){
                    const bool sameApp=std::any_of(sessions.begin(),sessions.end(),[&](const auto& live){
                        return std::wstring_view(live.SourceAppUserModelId().c_str())==entry.first;
                    });
                    return !sameApp&&(entry.second.label.name.empty()||cacheNow-entry.second.confirmedAt>30.0);
                });
                gotSources = CollectMediaSources(manager, sessions, sourceTracker, &newSources);
                const std::wstring chosenAumid = gotSources
                    ? ChooseMediaSourceAumid(sourceTracker, GetPreferredMediaSource())
                    : GetPreferredMediaSource();
                auto session = SelectActiveMediaSession(manager, chosenAumid);
                if (session) {
                    const uint64_t currentSiteRevision=notifications.Revision(session);
                    auto properties = session.TryGetMediaPropertiesAsync().get();
                    auto playback = session.GetPlaybackInfo();
                    auto timeline = session.GetTimelineProperties();

                    const auto status = playback ? playback.PlaybackStatus() : PlaybackStatus::Closed;
                    next.playing = status == PlaybackStatus::Playing;
                    if(playback){
                        const auto controls=playback.Controls();
                        if(controls){next.previousEnabled=controls.IsPreviousEnabled();next.nextEnabled=controls.IsNextEnabled();}
                    }
                    next.title = properties.Title().c_str();
                    next.artist = properties.Artist().c_str();
                    next.albumTitle = properties.AlbumTitle().c_str();

                    next.sourceAppUserModelId = session.SourceAppUserModelId().c_str();
                    next.sourceSessionUnique=std::count_if(sessions.begin(),sessions.end(),[&](const auto& peer){return std::wstring_view(peer.SourceAppUserModelId().c_str())==next.sourceAppUserModelId;})==1;
                    if (timeline) {
                        const int64_t rawPos = timeline.Position().count();
                        int64_t np = rawPos;
                        int64_t ne = timeline.EndTime().count();
                        const bool npP = next.playing;
                        const auto updated = timeline.LastUpdatedTime();
                        next.timelineStamp = updated.time_since_epoch().count();
                        if (npP && next.timelineStamp > 0 && ne > rawPos && rawPos >= 0) {
                            const int64_t age = (winrt::clock::now() - updated).count();
                            if (age > 0 && age < ne - rawPos) np += age;
                        }

                        std::lock_guard lock(g_stateMutex);
                        // Some sources (notably the Spotify desktop app) refresh LastUpdatedTime
                        // without moving Position(), which makes the estimate jump backwards.
                        // Hold off until a second poll confirms it is a real seek.
                        constexpr int64_t kJitterToleranceTicks = 15000000LL;   // 1.5s
                        constexpr int64_t kConfirmToleranceTicks = 5000000LL;   // 0.5s
                        const bool sameTrackPlaying =
                            npP && next.title == g_state.media.title && next.artist == g_state.media.artist &&
                            next.sourceAppUserModelId == g_state.media.sourceAppUserModelId && g_state.media.playing && ne == g_state.media.endTicks;

                        // A player may publish the same position for minutes. Keep our
                        // running clock (including local seeks) until the session actually changes.
                        if (sameTrackPlaying && pendingSeekBaseline < 0 && ne > 0 && next.timelineStamp == g_state.media.timelineStamp &&
                            rawPos == g_state.media.reportedPosition) {
                            np = std::min<int64_t>(ne, g_state.media.positionTicks +
                                (static_cast<int64_t>(GetTickCount64()) - g_state.media.lastUpdatedTicks) * 10000);
                        }
                        next.reportedPosition = rawPos;
                        if (sameTrackPlaying && ne > 0 && np < ne) {
                            const int64_t predictedNow = g_state.media.positionTicks +
                                (static_cast<int64_t>(GetTickCount64()) - g_state.media.lastUpdatedTicks) * 10000;

                            if (np < predictedNow - kJitterToleranceTicks) {
                                const ULONGLONG nowTicks64 = GetTickCount64();
                                bool confirmed = false;
                                if (pendingSeekBaseline >= 0) {
                                    const int64_t expectedIfRealSeek = pendingSeekBaseline +
                                        (static_cast<int64_t>(nowTicks64) -
                                         static_cast<int64_t>(pendingSeekBaselineTickCount)) * 10000;
                                    const int64_t diff = np - expectedIfRealSeek;
                                    if ((diff < 0 ? -diff : diff) < kConfirmToleranceTicks ||
                                        (next.timelineStamp == g_state.media.timelineStamp &&
                                         rawPos == g_state.media.reportedPosition)) {
                                        confirmed = true;
                                    }
                                }

                                if (confirmed) {
                                    pendingSeekBaseline = -1;
                                } else {
                                    pendingSeekBaseline = np;
                                    pendingSeekBaselineTickCount = nowTicks64;
                                    np = predictedNow;
                                }
                            } else {
                                pendingSeekBaseline = -1;
                            }
                        } else {
                            pendingSeekBaseline = -1;
                        }
                        if (next.sourceAppUserModelId != g_state.media.sourceAppUserModelId || next.title != g_state.media.title ||
                            next.artist != g_state.media.artist || np != g_state.media.positionTicks ||
                            ne != g_state.media.endTicks ||
                            npP != g_state.media.playing) {
                            next.positionTicks = np;
                            next.endTicks = ne;
                            next.lastUpdatedTicks = GetTickCount64();
                        } else {
                            next.positionTicks = g_state.media.positionTicks;
                            next.endTicks = g_state.media.endTicks;
                            next.lastUpdatedTicks = g_state.media.lastUpdatedTicks;
                        }
                    }

                    const MediaSiteKey nextSiteKey{next.title,next.artist,next.albumTitle};
                    bool activeSiteVerified=false;
                    next.sourceName = MediaSourceDisplayName(next.sourceAppUserModelId);
                    if(IsBrowserMediaSource(next.sourceAppUserModelId)){
                        const auto hintSubtitle=ServiceFromAdvertisedMetadata(properties.Subtitle().c_str());
                        const auto hintAlbum=ServiceFromAdvertisedMetadata(next.albumTitle);
                        const auto hintApp=ServiceFromAdvertisedMetadata(next.sourceName);
                        const double now=NowSeconds();
                        const bool sessionChanged=siteSession!=session;
                        const bool trackChanged=siteTrack!=next.title;
                        const bool revisionChanged=siteRevision!=currentSiteRevision;
                        const bool resumed=next.playing&&!lastSitePlaying;
                        const bool changed=sessionChanged||trackChanged||revisionChanged;
                        bool seeded=false;
                        if(sessionChanged){
                            activeSiteLabel.Clear();
                            const auto cached=confirmedDockSites.find(next.sourceAppUserModelId);
                            if(next.sourceSessionUnique&&cached!=confirmedDockSites.end()){
                                const auto& prior=cached->second;
                                if(prior.session==session){
                                    activeSiteLabel=prior.label;
                                    if(prior.revision!=currentSiteRevision||prior.key!=nextSiteKey)
                                        activeSiteLabel.Invalidate(now);
                                    seeded=activeSiteLabel.verified;
                                }else if(CanReuseMediaSite(prior.key,nextSiteKey,true,!prior.label.name.empty(),prior.confirmedAt,now)){
                                    activeSiteLabel=prior.label;
                                    activeSiteLabel.Invalidate(now); // Never treat a replacement as already verified.
                                }
                            }
                        }else if(trackChanged||revisionChanged){
                            activeSiteLabel.Invalidate(now);
                        }
                        siteSession=session;siteTrack=next.title;siteRevision=currentSiteRevision;
                        if(changed||resumed)nextSiteProbe=seeded?now+1.0:0.;
                        const auto hint=!hintSubtitle.empty()?hintSubtitle:!hintAlbum.empty()?hintAlbum:hintApp;
                        if(!hint.empty()){
                            activeSiteLabel.Confirm(hint);nextSiteProbe=0.;
                        }else if((changed&&!seeded)||(resumed&&!seeded)||
                                  ((next.playing||!activeSiteLabel.Display(now).empty())&&now>=nextSiteProbe)){
                            const auto resolved=ResolveBrowserMediaService(next.sourceAppUserModelId,next.title,true,next.playing&&next.sourceSessionUnique);
                            if(!resolved.empty())activeSiteLabel.Confirm(resolved);
                            nextSiteProbe=now+(resolved.empty()?(!activeSiteLabel.verified&&now<activeSiteLabel.deadline?.3:3.):10.);
                        }
                        siteName=activeSiteLabel.Display(now);
                        activeSiteVerified=activeSiteLabel.verified&&!siteName.empty();
                        lastSitePlaying=next.playing;
                        if(!siteName.empty())next.sourceName=siteName;
                    }else{
                        siteSession=nullptr;
                        activeSiteLabel.Clear();siteRevision=0;
                        lastSitePlaying=false;
                    }

                    // Fallback for VLC, which often exposes a session with no
                    // Title metadata at all.
                    //
                    // The marker must still be at the END of the caption, just
                    // without insisting on the exact " - " separator that skins
                    // and fullscreen do not reliably produce. Matching the
                    // marker anywhere would happily pick up a browser tab named
                    // "How to use VLC media player - YouTube". The owning
                    // process is checked too, so only a real VLC window counts.
                    if (next.title.empty() && next.sourceName == L"VLC") {
                        const std::wstring marker = L"VLC media player";
                        HWND hwnd = nullptr;
                        while ((hwnd = FindWindowExW(nullptr, hwnd, nullptr, nullptr)) != nullptr) {
                            if (!IsWindowVisible(hwnd)) {
                                continue;
                            }

                            wchar_t windowTitle[512];
                            if (GetWindowTextW(hwnd, windowTitle, ARRAYSIZE(windowTitle)) <= 0) {
                                continue;
                            }

                            std::wstring caption(windowTitle);
                            while (!caption.empty() && caption.back() == L' ') {
                                caption.pop_back();
                            }
                            if (caption.size() <= marker.size() ||
                                caption.compare(caption.size() - marker.size(),
                                                marker.size(), marker) != 0) {
                                continue;
                            }

                            std::wstring image;
                            if (!ProcessImageNameForWindow(hwnd, &image) ||
                                ToLowerCopy(BaseNameFromPath(image)).find(L"vlc") == std::wstring::npos) {
                                continue;
                            }

                            // Everything before the app name is the media title,
                            // minus any trailing " - " separator.
                            std::wstring candidate = caption.substr(0, caption.size() - marker.size());
                            while (!candidate.empty() &&
                                   (candidate.back() == L' ' || candidate.back() == L'-')) {
                                candidate.pop_back();
                            }
                            if (!candidate.empty()) {
                                next.title = candidate;
                                break;
                            }
                        }
                    }

                    next.available = ShouldShowPlayer(next.playing,status==PlaybackStatus::Paused,
                                                     !next.title.empty()||!next.artist.empty());
                    std::wstring prevSourceAppUserModelId, prevSourceName;
                    PixelsRef prevIcon;
                    uint64_t prevIconGeneration = 0;

                    std::wstring prevTitle;
                    std::wstring prevArtist;
                    std::wstring prevAlbum;
                    PixelsRef prevArt;
                    uint64_t prevArtGeneration = 0;
                    double prevArtChangedAt = 0.0;
                    double prevTitleChangedAt = 0.0;

                    bool prevPlaying = false;
                    {
                        std::lock_guard lock(g_stateMutex);
                        prevSourceAppUserModelId = g_state.media.sourceAppUserModelId;
                        prevSourceName = g_state.media.sourceName;
                        prevIcon = g_state.media.sourceIcon;
                        prevIconGeneration = g_state.media.sourceIconGeneration;

                        prevTitle = g_state.media.title;
                        prevArtist = g_state.media.artist;
                        prevAlbum = g_state.media.albumTitle;
                        prevArt = g_state.media.art;
                        prevArtGeneration = g_state.media.artGeneration;
                        prevArtChangedAt = g_state.media.artChangedAt;
                        prevTitleChangedAt = g_state.media.titleChangedAt;
                        prevPlaying = g_state.media.playing;
                    }

                    const auto verifiedSite=ServiceFromAdvertisedMetadata(next.sourceName);
                    if(currentSiteRevision&&notifications.Revision(session)==currentSiteRevision&&
                       IsBrowserMediaSource(next.sourceAppUserModelId)&&!verifiedSite.empty()&&
                       next.sourceSessionUnique&&activeSiteVerified){
                        ServiceLabelLatch label;label.Confirm(verifiedSite);
                        confirmedDockSites[next.sourceAppUserModelId]={session,currentSiteRevision,
                            std::move(label),NowSeconds()+20.0,nextSiteKey,NowSeconds()};
                    }else if(next.sourceSessionUnique&&IsBrowserMediaSource(next.sourceAppUserModelId)){
                        const auto cached=confirmedDockSites.find(next.sourceAppUserModelId);
                        // Synchronize hold/expiry for the previously verified exact session only.
                        if(cached!=confirmedDockSites.end()&&cached->second.session==session){
                            cached->second.label=activeSiteLabel;
                            cached->second.revision=currentSiteRevision;
                            if(!activeSiteLabel.verified)cached->second.retryAt=0.;
                        }
                    }

                    next.sourceBadge = MediaSourceBadge(next.sourceName);
                    if (prevIcon && next.sourceAppUserModelId==prevSourceAppUserModelId && next.sourceName==prevSourceName) {
                        next.sourceIcon=prevIcon;
                        next.sourceIconGeneration=prevIconGeneration;
                    }else{
                        if(IsBrowserMediaSource(next.sourceAppUserModelId))
                            next.sourceIcon=EmbeddedMediaServiceIcon(next.sourceName);
                        if(!next.sourceIcon)
                            next.sourceIcon=FindMediaSourceIcon(next.sourceAppUserModelId);
                        if(next.sourceIcon)next.sourceIconGeneration=next.sourceIcon->generation;
                    }
                    const bool sourceChanged = next.sourceAppUserModelId != prevSourceAppUserModelId;
                    const bool trackChanged = sourceChanged || next.title != prevTitle ||
                        next.artist != prevArtist || next.albumTitle != prevAlbum;
                    const bool sameArtworkSource=!sourceChanged && next.sourceName==prevSourceName;
                    const double now = NowSeconds();
                    next.titleChangedAt = ((trackChanged || !prevPlaying) && next.playing && !next.title.empty())
                        ? now : prevTitleChangedAt;
                    if (trackChanged) {
                        if(!awaitingTrackArtwork||!sameArtworkSource)artGraceUntil=now+1.3;
                        awaitingTrackArtwork = true;
                        if (!sameArtworkSource) lastThumbnail.clear();
                    } else if (!prevArt && !awaitingTrackArtwork) {
                        lastThumbnail.clear();
                    }
                    if (!trackChanged || KeepPreviousArtwork(sameArtworkSource,!!prevArt,now,artGraceUntil)) {
                        next.art = prevArt;
                        next.artGeneration = prevArtGeneration;
                        next.artChangedAt = prevArtChangedAt;
                    }
                    if (trackChanged || (!prevPlaying && next.playing)) {
                        artSettleUntil = now + 10.0;
                        nextArtCheck = now;
                    }
                    next.artPending = awaitingTrackArtwork;
                    // SMTC may return the previous track's image before the new one arrives.
                    // Recheck delayed thumbnails and avoid decoding identical images every poll.
                    // Publish the new title/state before opening or decoding the new cover.
                    deferredArtwork = next.available && trackChanged;
                    if (next.available && !deferredArtwork && now >= nextArtCheck) {
                        nextArtCheck = now + (awaitingTrackArtwork ? .18 : now < artSettleUntil ? 1.0 : next.playing ? 15.0 : 60.0);
                        bool validCover = false;
                        try {
                            if (auto thumbnail = properties.Thumbnail()) {
                                auto bytes = ReadWinRtStreamBytes(thumbnail);
                                if (!bytes.empty() && bytes != lastThumbnail) {
                                    BitmapPixels decoded;
                                    if (DecodeImageBytesToPixels(bytes, &decoded)) {
                                        next.art = PixelsRef(std::move(decoded));
                                        next.artGeneration = next.art->generation;
                                        next.artChangedAt = now;
                                        lastThumbnail = std::move(bytes);
                                        awaitingTrackArtwork=false;
                                        validCover=true;
                                    }
                                } else if (!bytes.empty() && next.art) {
                                    // Same album art is legitimate; keep it, without blinking the service logo.
                                    validCover=true;
                                }
                            }
                        } catch (...) {
                            // A disappearing stream must not tear down the media session.
                        }
                        if(awaitingTrackArtwork&&now>=artGraceUntil){
                            awaitingTrackArtwork=false;
                            if(!validCover){
                                next.art={};next.artGeneration=0;lastThumbnail.clear();
                            }
                        }
                        next.artPending=awaitingTrackArtwork;
                    }
                }
                if(gotSources){
                    const double dockNow=NowSeconds();
                    const auto lastPaint=g_dockLastPaintTicks.load(std::memory_order_relaxed);
                    const bool dockVisible=lastPaint&&GetTickCount64()-lastPaint<2500;
                    for(auto& info:newSources){
                        if(!IsBrowserMediaSource(info.aumid))continue;
                        if(info.aumid==next.sourceAppUserModelId){
                            ApplyConfirmedDockName(info,ServiceFromAdvertisedMetadata(next.sourceName));
                            continue;
                        }
                        PulseMediaSession peer{nullptr};int count=0;
                        for(const auto& live:sessions){
                            if(std::wstring_view(live.SourceAppUserModelId().c_str())!=info.aumid)continue;
                            peer=live;++count;
                        }
                        if(count!=1||!peer){confirmedDockSites.erase(info.aumid);continue;}
                        const uint64_t rev=notifications.Revision(peer);
                        if(!rev)continue; // do not persist a label we cannot invalidate
                        const auto found=confirmedDockSites.find(info.aumid);
                        if(found!=confirmedDockSites.end()&&found->second.session==peer){
                            auto& cached=found->second;
                            if(cached.revision!=rev){
                                cached.label.Invalidate(dockNow);cached.revision=rev;
                                cached.retryAt=0.;
                            }
                            ApplyConfirmedDockName(info,cached.label.Display(dockNow));
                            if(dockNow<cached.retryAt)continue;
                        }
                        // At most one inactive source per worker pass. Newly observed or changed
                        // sessions must not wait behind an unrelated player's former five-second gate.
                        const bool cold=found==confirmedDockSites.end()||found->second.session!=peer;
                        if((!dockVisible&&!cold)||dockProbeSession)continue;
                        dockProbeSession=peer;
                        dockProbeAumid=info.aumid;
                        dockProbeRevision=rev;
                    }
                }
            }
        } catch (...) {
            confirmedDockSites.clear();
            notifications.Reset();
            siteSession = nullptr;activeSiteLabel.Clear();siteRevision=0;
            manager = nullptr;
            if (!loggedUnavailable) {
                Wh_Log(L"WinRT media session unavailable; media module will fall back to idle.");
                loggedUnavailable = true;
            }
        }

        // Resolve an eligible dock row before publishing the next snapshot, not after it.
        if(dockProbeSession&&!dockProbeAumid.empty()&&notifications.Revision(dockProbeSession)==dockProbeRevision&&
           WaitForSingleObject(g_stopEvent,0)==WAIT_TIMEOUT){
            std::wstring site;MediaSiteKey probeKey;bool sampled=false;
            try{
                const auto props=dockProbeSession.TryGetMediaPropertiesAsync().get();
                probeKey={props.Title().c_str(),props.Artist().c_str(),props.AlbumTitle().c_str()};
                sampled=true;
                const auto sub=ServiceFromAdvertisedMetadata(props.Subtitle().c_str());
                const auto album=ServiceFromAdvertisedMetadata(probeKey.album);
                if(!sub.empty())site=sub;
                else if(!album.empty())site=album;
                else site=ResolveBrowserMediaService(dockProbeAumid,probeKey.title,true);
            }catch(...){}
            if(sampled&&notifications.Revision(dockProbeSession)==dockProbeRevision){
                auto& cached=confirmedDockSites[dockProbeAumid];
                const double checkedAt=NowSeconds();
                if(cached.session!=dockProbeSession){
                    const bool reuse=CanReuseMediaSite(cached.key,probeKey,true,!cached.label.name.empty(),cached.confirmedAt,checkedAt);
                    if(!reuse)cached={};
                    else cached.label.Invalidate(checkedAt);
                    cached.session=dockProbeSession;
                }
                if(cached.revision!=dockProbeRevision||cached.key!=probeKey)cached.label.Invalidate(checkedAt);
                cached.revision=dockProbeRevision;
                if(!site.empty()){
                    cached.label.Confirm(site);cached.key=std::move(probeKey);cached.confirmedAt=checkedAt;
                }
                cached.retryAt=checkedAt+(!site.empty()?20.:(!cached.label.verified&&checkedAt<cached.label.deadline?.3:3.));
                for(auto& row:newSources)if(row.aumid==dockProbeAumid)
                    ApplyConfirmedDockName(row,cached.label.Display(checkedAt));
            }
        }
        bool trackJustChanged = false;
        bool mediaChanged = false;
        {
            std::lock_guard lock(g_stateMutex);

            // A switch the user asked for is not a "new track": it must not auto-expand
            // the island or open the 5s recentTrackChange window.
            const bool userSourceSwitch =
                !g_state.media.sourceAppUserModelId.empty() &&
                next.sourceAppUserModelId != g_state.media.sourceAppUserModelId &&
                NowSeconds() - g_userSourceSwitchAt.load() < 4.0;
            if (userSourceSwitch) {
                next.titleChangedAt = g_state.media.titleChangedAt;
            }

            const bool isDifferentTrack = !userSourceSwitch && (!next.title.empty() && next.playing) &&
                (next.title != g_state.media.title || next.artist != g_state.media.artist || (!g_state.media.playing && next.playing));

            if (isDifferentTrack) {
                next.titleChangedAt = NowSeconds();
                trackJustChanged = true;
            }

            if (!next.sourceIcon && next.sourceName==g_state.media.sourceName &&
                next.sourceAppUserModelId == g_state.media.sourceAppUserModelId) {
                next.sourceIcon = g_state.media.sourceIcon;
                next.sourceIconGeneration = g_state.media.sourceIconGeneration;
            }

            mediaChanged = next.artPending != g_state.media.artPending ||
                next.sourceName != g_state.media.sourceName ||
                next.title != g_state.media.title || next.artist != g_state.media.artist ||
                next.playing != g_state.media.playing || next.available != g_state.media.available ||
                next.previousEnabled!=g_state.media.previousEnabled||next.nextEnabled!=g_state.media.nextEnabled||
                next.artGeneration != g_state.media.artGeneration;
            if(!next.available)awaitingTrackArtwork=false;
            g_state.media = std::move(next);
            if (gotSources) {
                mediaChanged = mediaChanged || DockRowsChanged(g_state.mediaSources,newSources);
                g_state.mediaSources = std::move(newSources);
            }
        }

        if (mediaChanged) g_layoutDirty = true;
        if (trackJustChanged) {
            g_layoutDirty = true;
            if (CurrentSettings()->mediaAutoExpand) {
                TriggerNudge();
            }
        }

        if(!CurrentSettings()->media){awaitingTrackArtwork=false;}
        const auto labelNow=NowSeconds();
        const bool dockRecentlyPainted=g_dockLastPaintTicks.load(std::memory_order_relaxed)&&GetTickCount64()-g_dockLastPaintTicks.load(std::memory_order_relaxed)<2500;
        const bool pendingLabel=(!activeSiteLabel.verified&&labelNow<activeSiteLabel.deadline)||
            (dockRecentlyPainted&&std::any_of(confirmedDockSites.begin(),confirmedDockSites.end(),[&](const auto& entry){return !entry.second.label.verified&&labelNow<entry.second.label.deadline;}));
        const DWORD timeout = deferredArtwork || awaitingTrackArtwork ?
            static_cast<DWORD>(kMediaMinRefreshMs) : pendingLabel?250:kMediaFallbackMs;
        WaitForMediaRefresh(g_stopEvent, g_mediaRefreshEvent, started, timeout);
    }

    notifications.Reset();
    siteSession = nullptr;
    manager = nullptr;
    winrt::uninit_apartment();
    return 0;
}

typedef LONG NTSTATUS;
typedef NTSTATUS(NTAPI* PFN_NtQueryWnfStateData)(
    const ULONG64* StateName,
    const void* TypeId,
    const void* ExplicitScope,
    ULONG* ChangeStamp,
    void* Buffer,
    ULONG* BufferSize
);

constexpr ULONG64 kWnfQuietHoursActiveProfileChanged = 0xD83063EA3BF1C75ULL;

// Windows' own Settings > Bluetooth & devices page shows a battery percentage
// for most classic (non-BLE) headphones/earbuds/speakers using an
// undocumented per-devnode property exposed by the Microsoft Bluetooth
// classic driver stack — not GATT. This is the same property those battery
// tray-icon utilities read. Query it via SetupAPI on the Bluetooth-class
// devnode whose instance ID embeds the device's Bluetooth address.
static const GUID kGuidDevClassBluetooth = {
    0xe0cbf06c, 0xcd8b, 0x4647, {0xbb, 0x8a, 0x26, 0x3b, 0x43, 0xf0, 0xf9, 0x74}};

static const DEVPROPKEY PKEY_Bluetooth_Battery = {
    {0x104ea319, 0x6ee2, 0x4701, {0xbd, 0x47, 0x8d, 0xdb, 0xf4, 0x25, 0xbb, 0xe5}}, 2};

int TryReadClassicBluetoothBatteryPercent(uint64_t address, bool log = true) {
    if (!address) {
        if (log) Wh_Log(L"BT battery: no address to search for.");
        return -1;
    }

    wchar_t addrHex[16] = {};
    swprintf_s(addrHex, L"%012llX", static_cast<unsigned long long>(address));
    const std::wstring addrLower = ToLowerCopy(addrHex);
    if (log) Wh_Log(L"BT battery: searching devnodes for address %s", addrLower.c_str());

    // Enumerate everything the Bluetooth bus driver (BTHENUM) exposes,
    // regardless of which device setup class it landed in. This is broader
    // than filtering by GUID_DEVCLASS_BLUETOOTH and matches what battery
    // tray utilities do.
    HDEVINFO deviceInfoSet = SetupDiGetClassDevsExW(
        nullptr, L"BTHENUM", nullptr, DIGCF_ALLCLASSES | DIGCF_PRESENT,
        nullptr, nullptr, nullptr);

    if (deviceInfoSet == INVALID_HANDLE_VALUE) {
        if (log) Wh_Log(L"BT battery: SetupDiGetClassDevsExW(BTHENUM) failed (0x%lx), falling back to class GUID.", GetLastError());
        deviceInfoSet = SetupDiGetClassDevsW(&kGuidDevClassBluetooth, nullptr, nullptr, DIGCF_PRESENT);
        if (deviceInfoSet == INVALID_HANDLE_VALUE) {
            if (log) Wh_Log(L"BT battery: fallback enumeration also failed.");
            return -1;
        }
    }

    int result = -1;
    int matchedCount = 0;
    SP_DEVINFO_DATA devInfoData = {};
    devInfoData.cbSize = sizeof(devInfoData);

    for (DWORD i = 0; SetupDiEnumDeviceInfo(deviceInfoSet, i, &devInfoData); ++i) {
        wchar_t instanceId[512] = {};
        if (!SetupDiGetDeviceInstanceIdW(deviceInfoSet, &devInfoData, instanceId,
                                         ARRAYSIZE(instanceId), nullptr)) {
            continue;
        }

        if (ToLowerCopy(instanceId).find(addrLower) == std::wstring::npos) {
            continue;
        }

        ++matchedCount;
        if (log) Wh_Log(L"BT battery: matched devnode %s", instanceId);

        DEVPROPTYPE propType = 0;
        BYTE battery = 0;
        DWORD required = 0;
        if (SetupDiGetDevicePropertyW(deviceInfoSet, &devInfoData, &PKEY_Bluetooth_Battery,
                                      &propType, &battery, sizeof(battery), &required, 0)) {
            if (log) Wh_Log(L"BT battery: property present on this devnode, type=%lu value=%u", propType, battery);
            if (propType == DEVPROP_TYPE_BYTE && battery != 0xFF) {
                result = ClampInt(static_cast<int>(battery), 0, 100);
                break;
            }
        } else {
            if (log) Wh_Log(L"BT battery: PKEY_Bluetooth_Battery not set on this devnode yet (error 0x%lx).", GetLastError());
        }
    }

    if (matchedCount == 0) {
        if (log) Wh_Log(L"BT battery: no devnode instance ID contained address %s.", addrLower.c_str());
    }

    SetupDiDestroyDeviceInfoList(deviceInfoSet);
    return result;
}

struct LoopbackSamples {
    const BYTE* data;
    unsigned bytes;
    bool floating;
    LoopbackSamples(const BYTE* buffer, const WAVEFORMATEX& fmt)
        : data(buffer), bytes(fmt.wBitsPerSample / 8), floating(fmt.wFormatTag == WAVE_FORMAT_IEEE_FLOAT) {
        bool pcm = fmt.wFormatTag == WAVE_FORMAT_PCM;
        if (fmt.wFormatTag == WAVE_FORMAT_EXTENSIBLE &&
            fmt.cbSize >= sizeof(WAVEFORMATEXTENSIBLE) - sizeof(WAVEFORMATEX)) {
            const auto& sub = reinterpret_cast<const WAVEFORMATEXTENSIBLE&>(fmt).SubFormat;
            GUID pcmGuid = kSubTypeIeeeFloat;
            pcmGuid.Data1 = WAVE_FORMAT_PCM;
            floating = IsEqualGUID(sub, kSubTypeIeeeFloat);
            pcm = IsEqualGUID(sub, pcmGuid);
        }
        if (fmt.wBitsPerSample % 8 || fmt.nBlockAlign != bytes * fmt.nChannels ||
            !(floating ? bytes == 4 : pcm && bytes >= 2 && bytes <= 4)) bytes = 0;
    }

    float operator[](size_t i) const {
        const BYTE* p = data + i * bytes;
        if (floating) {
            float value;
            memcpy(&value, p, sizeof(value));
            return std::isfinite(value) ? value : 0.0f;
        }
        // WASAPI PCM is little endian and left aligned, including 24 bits in 32.
        int32_t value = 0;
        memcpy(reinterpret_cast<BYTE*>(&value) + 4 - bytes, p, bytes);
        return value / 2147483648.0f;
    }

    double SumSquares(size_t first,size_t count) const {
        if(!bytes)return 0.0;
        double sum=0.0;
        for(size_t i=0;i<count;++i){
            const double v=(*this)[first+i];
            sum+=v*v;
        }
        return sum;
    }
};
static float WaveAmplitude(double squares,size_t count){
    return count?Clamp(static_cast<float>(std::sqrt(squares/count)*4.0),0.f,1.f):0.f;
}

// Goertzel filter bank over a sliding window of the mixed-down system audio.
// Produces kSpectrumBands log-spaced magnitudes (50 Hz .. 14 kHz) with an
// attack/release envelope and a slow auto-gain so quiet and loud tracks both
// fill the visualizer. Only ever touched from the audio thread.
struct SpectrumAnalyzer {
    static constexpr size_t kWindow = 1024;
    static constexpr size_t kHop = 512;

    static constexpr int kLog2Window = 10;  // kWindow == 1 << 10

    float ring[kWindow]{};
    float window[kWindow]{};
    float twCos[kWindow / 2]{};
    float twSin[kWindow / 2]{};
    uint16_t bitRev[kWindow]{};
    int   binLo[kSpectrumBands]{};  // FFT bins covered by each band, [lo, hi)
    int   binHi[kSpectrumBands]{};
    float smooth[kSpectrumBands]{};
    float agc = 0.04f;
    float sampleRate = 0.0f;
    size_t write = 0;
    size_t sinceHop = 0;
    bool windowReady = false;

    void Configure(float rate) {
        if (rate < 8000.0f) rate = 48000.0f;
        if (!windowReady) {
            for (size_t i = 0; i < kWindow; ++i) {
                window[i] = 0.5f - 0.5f * std::cos(6.2831853f * i / (kWindow - 1));
            }
            for (size_t i = 0; i < kWindow / 2; ++i) {
                const float a = -6.2831853f * static_cast<float>(i) / static_cast<float>(kWindow);
                twCos[i] = std::cos(a);
                twSin[i] = std::sin(a);
            }
            for (size_t i = 0; i < kWindow; ++i) {
                size_t r = 0;
                for (int bit = 0; bit < kLog2Window; ++bit) {
                    if (i & (static_cast<size_t>(1) << bit)) {
                        r |= static_cast<size_t>(1) << (kLog2Window - 1 - bit);
                    }
                }
                bitRev[i] = static_cast<uint16_t>(r);
            }
            windowReady = true;
        }
        if (rate == sampleRate) return;
        sampleRate = rate;
        const float fMin = 50.0f;
        const float fMax = std::min(14000.0f, rate * 0.45f);
        const float ratio = std::pow(fMax / fMin, 1.0f / (kSpectrumBands - 1));
        const float halfStep = std::sqrt(ratio);
        const float binHz = rate / kWindow;
        const int nyquistBin = static_cast<int>(kWindow / 2) - 1;
        for (int b = 0; b < kSpectrumBands; ++b) {
            const float fc = fMin * std::pow(ratio, static_cast<float>(b));
            const float lo = fc / halfStep, hi = fc * halfStep;
            const int centre = static_cast<int>(std::lround(fc / binHz));
            int b0 = std::min(static_cast<int>(std::floor(lo / binHz)), centre);
            int b1 = std::max(static_cast<int>(std::ceil(hi / binHz)), centre + 1);
            b0 = std::clamp(b0, 1, nyquistBin);
            b1 = std::clamp(b1, b0 + 1, nyquistBin + 1);
            binLo[b] = b0;
            binHi[b] = b1;
        }
    }

    // In-place radix-2 FFT. Replaces ~100 Goertzel filters (each a 1024-step
    // dependent chain) with ~5k butterflies.
    void Fft(float* re, float* im) const {
        for (size_t i = 0; i < kWindow; ++i) {
            const size_t j = bitRev[i];
            if (j > i) {
                std::swap(re[i], re[j]);
                std::swap(im[i], im[j]);
            }
        }
        for (size_t len = 2; len <= kWindow; len <<= 1) {
            const size_t half = len >> 1, step = kWindow / len;
            for (size_t i = 0; i < kWindow; i += len) {
                for (size_t k = 0; k < half; ++k) {
                    const float wr = twCos[k * step], wi = twSin[k * step];
                    const size_t a = i + k, b = a + half;
                    const float tr = re[b] * wr - im[b] * wi;
                    const float ti = re[b] * wi + im[b] * wr;
                    re[b] = re[a] - tr;
                    im[b] = im[a] - ti;
                    re[a] += tr;
                    im[a] += ti;
                }
            }
        }
    }

    void Analyze() {
        float re[kWindow];
        float im[kWindow];
        for (size_t i = 0; i < kWindow; ++i) {
            re[i] = ring[(write + i) % kWindow] * window[i];
            im[i] = 0.0f;
        }
        Fft(re, im);
        float peak = 0.0f;
        float raw[kSpectrumBands];
        for (int b = 0; b < kSpectrumBands; ++b) {
            float sum = 0.0f, mx = 0.0f;
            for (int k = binLo[b]; k < binHi[b]; ++k) {
                const float p = re[k] * re[k] + im[k] * im[k];
                sum += p;
                mx = std::max(mx, p);
            }
            // Half mean, half strongest bin: broadband energy still counts, but a
            // single strong partial is not averaged away.
            const float power = 0.5f * (sum / static_cast<float>(binHi[b] - binLo[b])) + 0.5f * mx;
            // 4/kWindow normalises a Hann-windowed sinusoid back to ~its amplitude.
            float amp = std::sqrt(power) * (4.0f / kWindow);
            // Music has a steep spectral tilt; lift the highs so they stay visible.
            const float tilt = 1.0f + 2.2f * static_cast<float>(b) / (kSpectrumBands - 1);
            amp *= tilt;
            raw[b] = amp;
            peak = std::max(peak, amp);
        }
        agc = std::max(peak, agc * 0.9985f);
        const float norm = 1.0f / std::max(agc, 0.02f);
        for (int b = 0; b < kSpectrumBands; ++b) {
            float v = std::sqrt(Clamp(raw[b] * norm, 0.0f, 1.0f));
            // Silence must stay silent even though the auto-gain is boosted.
            v *= Clamp(peak * 40.0f, 0.0f, 1.0f);
            smooth[b] += (v > smooth[b] ? 0.65f : 0.14f) * (v - smooth[b]);
        }
    }

    void Decay() {
        for (int b = 0; b < kSpectrumBands; ++b) smooth[b] *= 0.88f;
    }

    // Returns true when at least one new analysis frame was produced.
    bool Feed(BYTE* data, UINT32 frames, WAVEFORMATEX* format) {
        if (!data || !frames || !format || !format->nChannels) { Decay(); return true; }
        const LoopbackSamples samples(data, *format);
        if (!samples.bytes) { Decay(); return true; }

        Configure(static_cast<float>(format->nSamplesPerSec));
        const UINT32 ch = format->nChannels;
        bool produced = false;
        for (UINT32 f = 0; f < frames; ++f) {
            float mono = 0.0f;
            for (UINT32 c = 0; c < ch; ++c) mono += samples[static_cast<size_t>(f) * ch + c];
            ring[write] = mono / ch;
            write = (write + 1) % kWindow;
            if (++sinceHop >= kHop) {
                sinceHop = 0;
                Analyze();
                produced = true;
            }
        }
        return produced;
    }
};

SpectrumAnalyzer g_spectrumAnalyzer;

void PublishSpectrumBands() {
    std::lock_guard lock(g_stateMutex);
    for (int b = 0; b < kSpectrumBands; ++b) {
        g_state.bands[b] = g_spectrumAnalyzer.smooth[b];
    }
}

void DecayAndPublishSpectrum() {
    if (!g_spectrumBandsNeeded.load(std::memory_order_relaxed)) {
        return;
    }
    g_spectrumAnalyzer.Decay();
    std::lock_guard lock(g_stateMutex);
    for (int b = 0; b < kSpectrumBands; ++b) {
        g_state.bands[b] = g_spectrumAnalyzer.smooth[b];
    }
}

static void PushWaveformSampleLocked(float amplitude) {

    float lastVal = 0.0f;
    if (g_state.waveformWrite > 0) {
        lastVal = g_state.waveform[(g_state.waveformWrite - 1) % g_state.waveform.size()];
    }

    // Apply an attack/release envelope (Exponential Moving Average)
    // Quick snappy attack (0.7) for beats, buttery smooth release (0.85) for decay.
    float smoothed;
    if (amplitude > lastVal) {
        smoothed = lastVal * 0.3f + amplitude * 0.7f;
    } else {
        smoothed = lastVal * 0.85f + amplitude * 0.15f;
    }

    g_state.waveform[g_state.waveformWrite % g_state.waveform.size()] = smoothed;
    ++g_state.waveformWrite;
}

void PushWaveformSample(float amplitude) {
    std::lock_guard lock(g_stateMutex);
    PushWaveformSampleLocked(amplitude);
}

float PushAudioChunks(BYTE* data,UINT32 frames,WAVEFORMATEX* format) {
    if(!data||!frames||!format||!format->nChannels){
        PushWaveformSample(0.f);
        return 0.f;
    }
    if(g_spectrumBandsNeeded.load(std::memory_order_relaxed)&&
       g_spectrumAnalyzer.Feed(data,frames,format))PublishSpectrumBands();

    // Reuse chunk energy for the packet RMS; publish the same sequence with one lock per batch.
    constexpr UINT32 chunkFrames=64;
    const UINT32 channels=format->nChannels;
    const LoopbackSamples input(data,*format);
    std::array<float,32> batch{};
    size_t used=0;
    double packetEnergy=0.0;
    const auto flush=[&]{
        if(!used)return;
        std::lock_guard lock(g_stateMutex);
        for(size_t i=0;i<used;++i)PushWaveformSampleLocked(batch[i]);
        used=0;
    };
    for(UINT32 frame=0;frame<frames;){
        const UINT32 chunk=std::min(chunkFrames,frames-frame);
        const size_t samples=static_cast<size_t>(chunk)*channels;
        const double energy=input.SumSquares(static_cast<size_t>(frame)*channels,samples);
        packetEnergy+=energy;
        batch[used++]=WaveAmplitude(energy,samples);
        if(used==batch.size())flush();
        frame+=chunk;
    }
    flush();
    return WaveAmplitude(packetEnergy,static_cast<size_t>(frames)*channels);
}

DWORD WINAPI AudioThreadProc(void*) {
    HRESULT hrCo = CoInitializeEx(nullptr, COINIT_MULTITHREADED);

    while (WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
        // Don't touch the audio engine at all unless a playing waveform is
        // actually going to be shown. No idle timeout and no capture stream.
        if(!g_audioCaptureNeeded.load(std::memory_order_relaxed)){
            const HANDLE audioWaits[]{g_stopEvent,g_audioWake};
            if(WaitForMultipleObjects(2,audioWaits,FALSE,INFINITE)!=WAIT_OBJECT_0+1)break;
            continue;
        }

        const unsigned endpointVersion = g_audioEndpointVersion.load();
        ComPtr<IMMDeviceEnumerator> enumerator;
        ComPtr<IMMDevice> device;
        ComPtr<IAudioClient> client;
        ComPtr<IAudioCaptureClient> capture;
        WAVEFORMATEX* mixFormat = nullptr;

        HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                      CLSCTX_ALL, IID_PPV_ARGS(&enumerator));
        if (SUCCEEDED(hr)) {
            hr = enumerator->GetDefaultAudioEndpoint(eRender, eConsole, &device);
        }
        if (SUCCEEDED(hr)) {
            hr = device->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr,
                                  reinterpret_cast<void**>(client.GetAddressOf()));
        }
        if (SUCCEEDED(hr)) {
            hr = client->GetMixFormat(&mixFormat);
        }
        if (SUCCEEDED(hr)) {
            REFERENCE_TIME bufferDuration = 10000000 / 5;
            hr = client->Initialize(AUDCLNT_SHAREMODE_SHARED,
                                    AUDCLNT_STREAMFLAGS_LOOPBACK,
                                    bufferDuration, 0, mixFormat, nullptr);
        }
        if (SUCCEEDED(hr)) {
            hr = client->GetService(IID_PPV_ARGS(&capture));
        }
        if (SUCCEEDED(hr)) {
            hr = client->Start();
        }

        if (FAILED(hr)) {
            if (mixFormat) {
                CoTaskMemFree(mixFormat);
            }
            WaitForSingleObject(g_stopEvent, 2500);
            continue;
        }

        // Watchdog state — reset every time a capture session (re)starts so we
        // don't flag a stall before the first packet has even arrived.
        double lastPacketTime = NowSeconds();
        double nextWatchdogCheck = lastPacketTime + 1.0;

        while (WaitForSingleObject(g_stopEvent, 16) == WAIT_TIMEOUT) {
            if (endpointVersion != g_audioEndpointVersion.load() || !g_audioCaptureNeeded.load(std::memory_order_relaxed)) {
                break;
            }
            UINT32 packetFrames = 0;
            if (FAILED(capture->GetNextPacketSize(&packetFrames))) {
                break;
            }

            float amplitude = 0.0f;
            int packets = 0;
            while (packetFrames > 0) {
                BYTE* data = nullptr;
                UINT32 frames = 0;
                DWORD flags = 0;
                if (FAILED(capture->GetBuffer(&data, &frames, &flags, nullptr, nullptr))) {
                    break;
                }

                lastPacketTime = NowSeconds();

                if (!(flags & AUDCLNT_BUFFERFLAGS_SILENT)) {
                    amplitude=std::max(amplitude,PushAudioChunks(data,frames,mixFormat));
                } else {
                    PushWaveformSample(0.0f);
                    DecayAndPublishSpectrum();
                }
                capture->ReleaseBuffer(frames);
                ++packets;

                if (FAILED(capture->GetNextPacketSize(&packetFrames))) {
                    packetFrames = 0;
                }
            }

            if (packets > 0) {
                if (amplitude <= 0.001f) {
                    PushWaveformSample(0.0f);
                    DecayAndPublishSpectrum();
                }
            } else {
                PushWaveformSample(0.0f);
                DecayAndPublishSpectrum();
            }

            // --- Stall watchdog -------------------------------------------
            // Checked at most once a second (cheap: one time comparison plus
            // a mutex-protected bool read, same cost as work already done
            // elsewhere in this loop). Only forces a reconnect if SMTC says
            // media is playing but we've had zero packets for 5+ seconds —
            // that combination almost never happens unless the loopback
            // engine has stalled, so it won't fire during normal silence.
            const double now = NowSeconds();
            if (now >= nextWatchdogCheck) {
                nextWatchdogCheck = now + 1.0;
                bool mediaPlayingNow = false;
                {
                    std::lock_guard lock(g_stateMutex);
                    mediaPlayingNow = g_state.media.playing;
                }
                if (mediaPlayingNow && (now - lastPacketTime) > 5.0) {
                    Wh_Log(L"Audio loopback capture appears stalled while media is playing; reconnecting...");
                    break;
                }
            }
        }

        client->Stop();
        if (mixFormat) {
            CoTaskMemFree(mixFormat);
        }
    }

    if (SUCCEEDED(hrCo)) {
        CoUninitialize();
    }

    return 0;
}
void UpdateBatterySnapshot() {
    SYSTEM_POWER_STATUS status = {};
    if (!GetSystemPowerStatus(&status)) {
        return;
    }

    bool newCharging = (status.ACLineStatus == 1);
    int newPercent = status.BatteryLifePercent == 255 ? 100 : status.BatteryLifePercent;

    bool triggerAlert = false;

    {
        std::lock_guard lock(g_stateMutex);
        static bool s_batteryInit = false;
        if (!s_batteryInit) {
            g_state.battery.charging = newCharging;
            g_state.battery.percent = newPercent;
            s_batteryInit = true;
        }

        if (g_state.battery.charging != newCharging) {
            triggerAlert = true;
        }

        // Alert when the level *crosses* 20% or 10% on the way down. Requiring
        // the sampled value to land exactly on 20 or 10 missed the alert
        // whenever a 15 s poll straddled the threshold (21 -> 19 is common on
        // packs that report in 2% steps, and after resume from sleep).
        const int prevPercent = g_state.battery.percent;
        if (!newCharging && newPercent < prevPercent &&
            ((prevPercent > 20 && newPercent <= 20) || (prevPercent > 10 && newPercent <= 10))) {
            triggerAlert = true;
        }

        g_state.battery.charging = newCharging;
        g_state.battery.percent = newPercent;
        g_state.battery.secondsRemaining = status.BatteryLifeTime;
        g_state.battery.low = (!newCharging && newPercent <= 20);

        if (triggerAlert) {
            g_state.battery.active = true;
            g_state.battery.expiresAt = NowSeconds() + 4.0;
        }
    }

    if (triggerAlert) {
        TriggerNudge();
    }
}

ULONGLONG FileTimeToUInt64(FILETIME ft) {
    ULARGE_INTEGER value = {};
    value.LowPart = ft.dwLowDateTime;
    value.HighPart = ft.dwHighDateTime;
    return value.QuadPart;
}

static PDH_HQUERY g_diskActivityQuery = nullptr;
static PDH_HCOUNTER g_diskActivityCounter = nullptr;
static int GetDiskActivity() {
    if (!g_diskActivityQuery) {
        if (PdhOpenQueryW(nullptr, 0, &g_diskActivityQuery) != ERROR_SUCCESS) return -1;
        if (PdhAddEnglishCounterW(g_diskActivityQuery, L"\\PhysicalDisk(_Total)\\% Idle Time",
                                   0, &g_diskActivityCounter) != ERROR_SUCCESS) {
            PdhCloseQuery(g_diskActivityQuery);
            g_diskActivityQuery = nullptr;
            return -1;
        }
        PdhCollectQueryData(g_diskActivityQuery);
        return -1;
    }
    if (PdhCollectQueryData(g_diskActivityQuery) != ERROR_SUCCESS) return -1;
    PDH_FMT_COUNTERVALUE v{};
    if (PdhGetFormattedCounterValue(g_diskActivityCounter, PDH_FMT_DOUBLE, nullptr, &v) != ERROR_SUCCESS ||
        (v.CStatus != 0 && v.CStatus != 1) || !std::isfinite(v.doubleValue)) return -1;
    return ClampInt(static_cast<int>(100.0 - std::clamp(v.doubleValue, 0.0, 100.0) + 0.5), 0, 100);
}
static PDH_HQUERY g_gpuQuery = NULL;
static PDH_HCOUNTER g_gpuCounter = NULL;

static void InitGpuQuery() {
    if (g_gpuQuery == NULL) {
        if (PdhOpenQueryW(NULL, 0, &g_gpuQuery) == ERROR_SUCCESS) {
            PdhAddEnglishCounterW(g_gpuQuery, L"\\GPU Engine(*)\\Utilization Percentage", 0, &g_gpuCounter);
            PdhCollectQueryData(g_gpuQuery);
        }
    }
}

static int GetGpuUsage() {
    InitGpuQuery();
    if (!g_gpuQuery || !g_gpuCounter) return -1;

    if(PdhCollectQueryData(g_gpuQuery)!=ERROR_SUCCESS)return -1;

    DWORD bufferSize = 0;
    DWORD itemCount = 0;
    PdhGetFormattedCounterArrayW(g_gpuCounter, PDH_FMT_DOUBLE, &bufferSize, &itemCount, NULL);

    if (bufferSize > 0) {
        std::vector<BYTE> buffer(bufferSize);
        PDH_FMT_COUNTERVALUE_ITEM_W* items = reinterpret_cast<PDH_FMT_COUNTERVALUE_ITEM_W*>(buffer.data());

        if (PdhGetFormattedCounterArrayW(g_gpuCounter, PDH_FMT_DOUBLE, &bufferSize, &itemCount, items) == ERROR_SUCCESS) {
            double total = 0;
            bool found=false;
            for (DWORD i = 0; i < itemCount; i++) {
                if (items[i].szName && wcsstr(items[i].szName, L"engtype_3D") &&
                    (items[i].FmtValue.CStatus == 0 || items[i].FmtValue.CStatus == 1) &&
                    std::isfinite(items[i].FmtValue.doubleValue)) {
                    total += items[i].FmtValue.doubleValue;
                    found=true;
                }
            }
            return found ? ClampInt(static_cast<int>(total), 0, 100) : -1;
        }
    }
    return -1;
}

static PDH_HQUERY g_netQuery = NULL;
static PDH_HCOUNTER g_netUpCounter = NULL;
static PDH_HCOUNTER g_netDownCounter = NULL;

static void InitNetQuery() {
    if (g_netQuery == NULL) {
        if (PdhOpenQueryW(NULL, 0, &g_netQuery) == ERROR_SUCCESS) {
            PdhAddEnglishCounterW(g_netQuery, L"\\Network Interface(*)\\Bytes Sent/sec", 0, &g_netUpCounter);
            PdhAddEnglishCounterW(g_netQuery, L"\\Network Interface(*)\\Bytes Received/sec", 0, &g_netDownCounter);
            PdhCollectQueryData(g_netQuery);
        }
    }
}

static void GetNetworkUsage(float& outUpMbps, float& outDownMbps) {
    outUpMbps = 0.0f;
    outDownMbps = 0.0f;
    InitNetQuery();
    if (!g_netQuery || !g_netUpCounter || !g_netDownCounter) return;

    PdhCollectQueryData(g_netQuery);

    auto getSum = [](PDH_HCOUNTER counter) -> double {
        DWORD bufferSize = 0;
        DWORD itemCount = 0;
        PdhGetFormattedCounterArrayW(counter, PDH_FMT_DOUBLE, &bufferSize, &itemCount, NULL);
        if (bufferSize > 0) {
            std::vector<BYTE> buffer(bufferSize);
            PDH_FMT_COUNTERVALUE_ITEM_W* items = reinterpret_cast<PDH_FMT_COUNTERVALUE_ITEM_W*>(buffer.data());
            if (PdhGetFormattedCounterArrayW(counter, PDH_FMT_DOUBLE, &bufferSize, &itemCount, items) == ERROR_SUCCESS) {
                double total = 0;
                for (DWORD i = 0; i < itemCount; i++) {
                    if (items[i].szName) {
                        if (wcsstr(items[i].szName, L"Loopback") == nullptr) {
                            total += items[i].FmtValue.doubleValue;
                        }
                    }
                }
                return total;
            }
        }
        return 0.0;
    };

    // Bytes to Mbps
    outUpMbps = static_cast<float>(getSum(g_netUpCounter) * 8.0 / 1000000.0);
    outDownMbps = static_cast<float>(getSum(g_netDownCounter) * 8.0 / 1000000.0);
}

// ---- Endpoint volume notifications ----
// Event-driven rather than polled: a 1s poll turned a held volume key into
// one visible step per second.
static constexpr GUID kLiteVolumeContext = {0x93d8ccee,0x24f2,0x4727,{0xa1,0x55,0x39,0x82,0x0a,0xda,0x44,0x18}};
static int g_liteVolumePressed = 0;
static bool g_volumePopupHeld = false;
static VolumePointer g_volumePopupRail, g_volumeHeldRail;
static int g_lastVolumePointerX = INT_MIN;
static MicDotHitGeometry g_volumePopupMute;
static ULONGLONG g_liteVolumePaintAt = 0;
void ApplyVolumeReading(float level, bool muted, bool canSurface) {
    const int percent = ClampInt(static_cast<int>(level * 100.0f + 0.5f), 0, 100);

    bool flyoutEnabled = false;
    {
        std::lock_guard settingsLock(g_settingsMutex);
        flyoutEnabled = g_settings.volume;
    }

    bool surfaced = false;
    {
        std::lock_guard lock(g_stateMutex);
        const bool changed = percent != g_state.system.volumePercent ||
                             muted != g_state.system.volumeMuted;
        g_state.system.volumePercent = percent;
        g_state.system.volumeMuted = muted;
        g_state.muted = muted;

        if (canSurface && changed && flyoutEnabled) {
            surfaced = !g_state.volume.active;
            g_state.volume.active = true;
            g_state.volume.percent = percent;
            g_state.volume.muted = muted;
            g_state.volume.expiresAt = NowSeconds() + 1.8;
        }
    }

    // Only the first step nudges; nudging on every step made the pill bounce.
    if (surfaced) {
        TriggerNudge();
    }
}

// g_volumeEndpointStale is declared with the other globals near the top of the file.

// Called on audio service threads, not the render thread.
class VolumeNotifyClient final : public IAudioEndpointVolumeCallback, public IMMNotificationClient {
public:
    ULONG STDMETHODCALLTYPE AddRef() override { return InterlockedIncrement(&refs_); }
    ULONG STDMETHODCALLTYPE Release() override {
        const ULONG refs = InterlockedDecrement(&refs_);
        if (refs == 0) {
            delete this;
        }
        return refs;
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) {
            return E_POINTER;
        }
        if (riid == __uuidof(IUnknown) || riid == __uuidof(IAudioEndpointVolumeCallback)) {
            *ppv = static_cast<IAudioEndpointVolumeCallback*>(this);
        } else if (riid == __uuidof(IMMNotificationClient)) {
            *ppv = static_cast<IMMNotificationClient*>(this);
        } else {
            *ppv = nullptr;
            return E_NOINTERFACE;
        }
        AddRef();
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA data) override {
        if (data) {
            ApplyVolumeReading(data->fMasterVolume, data->bMuted != FALSE, !IsEqualGUID(data->guidEventContext, kLiteVolumeContext));
        }
        return S_OK;
    }

    // MMDevice API calls are not allowed from inside these callbacks, so the
    // render thread rebinds; the posted message wakes it even while parked.
    HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(EDataFlow flow, ERole role, LPCWSTR) override {
        if (flow == eRender && (role == eConsole || role == eMultimedia)) {
            ++g_audioEndpointVersion;
            g_volumeEndpointStale = true;
            if (HWND hwnd = g_hwnd) {
                PostMessageW(hwnd, WM_NULL, 0, 0);
            }
        } else if (flow == eCapture && role == eConsole) {
            g_micEndpointStale = true;
            if (HWND hwnd = g_hwnd) {
                PostMessageW(hwnd, WM_NULL, 0, 0);
            }
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR, DWORD) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) override { return S_OK; }

private:
    LONG refs_ = 1;
};

// Owned by the render thread.
ComPtr<IMMDeviceEnumerator> g_volumeEnumerator;
ComPtr<IAudioEndpointVolume> g_endpointVolume;
VolumeNotifyClient* g_volumeNotifyClient = nullptr;

static double g_volumeRetryAt = 0.;
static bool g_volumeHasCallback = false;
static bool g_volumeHasDeviceCallback = false;

static HRESULT GetDefaultOutput(IMMDeviceEnumerator* enumerator, IMMDevice** device) {
    auto hr = enumerator->GetDefaultAudioEndpoint(eRender, eConsole, device);
    if (FAILED(hr)) hr = enumerator->GetDefaultAudioEndpoint(eRender, eMultimedia, device);
    return hr;
}

void BindVolumeEndpoint() {
    const double now = NowSeconds();
    const bool rebind = g_volumeEndpointStale.exchange(false);
    if (!rebind && now < g_volumeRetryAt) return;
    if (!rebind && g_endpointVolume && !g_volumeHasCallback && g_volumeHasDeviceCallback) {
        float level = 0.f;
        BOOL muted = FALSE;
        if (SUCCEEDED(g_endpointVolume->GetMasterVolumeLevelScalar(&level)) &&
            SUCCEEDED(g_endpointVolume->GetMute(&muted))) {
            ApplyVolumeReading(level, muted != FALSE, true);
            g_volumeRetryAt = now + .8;
            return;
        }
    }
    if (!rebind && g_endpointVolume && g_volumeHasCallback && g_volumeHasDeviceCallback) return;
    g_volumeRetryAt = now + 3.0;

    if (!g_volumeNotifyClient) {
        g_volumeNotifyClient = new VolumeNotifyClient();
    }
    if (!g_volumeEnumerator) {
        if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                    IID_PPV_ARGS(&g_volumeEnumerator)))) {
            g_volumeEnumerator.Reset();
            return;
        }
    }
    if (!g_volumeHasDeviceCallback)
        g_volumeHasDeviceCallback = SUCCEEDED(g_volumeEnumerator->RegisterEndpointNotificationCallback(g_volumeNotifyClient));

    if (g_endpointVolume) {
        if (g_volumeHasCallback) g_endpointVolume->UnregisterControlChangeNotify(g_volumeNotifyClient);
        g_endpointVolume.Reset();
    }

    ComPtr<IMMDevice> device;
    HRESULT hr = GetDefaultOutput(g_volumeEnumerator.Get(), &device);
    if (SUCCEEDED(hr)) {
        hr = device->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr,
                              reinterpret_cast<void**>(g_endpointVolume.GetAddressOf()));
    }
    g_volumeHasCallback = false;
    float level = 0.f;
    BOOL muted = FALSE;
    if (SUCCEEDED(hr) && g_endpointVolume &&
        SUCCEEDED(g_endpointVolume->GetMasterVolumeLevelScalar(&level)) &&
        SUCCEEDED(g_endpointVolume->GetMute(&muted))) {
        // Volume remains writable even if this driver cannot register callbacks.
        g_volumeHasCallback = SUCCEEDED(g_endpointVolume->RegisterControlChangeNotify(g_volumeNotifyClient));
        ApplyVolumeReading(level, muted != FALSE, false);
        if (!g_volumeHasCallback) g_volumeRetryAt = now + .8;
    } else {
        g_endpointVolume.Reset();
    }
    g_layoutDirty = true;
}

void UnbindVolumeEndpoint() {
    if (g_volumeNotifyClient) {
        if (g_endpointVolume && g_volumeHasCallback) {
            g_endpointVolume->UnregisterControlChangeNotify(g_volumeNotifyClient);
        }
        if (g_volumeEnumerator && g_volumeHasDeviceCallback) {
            g_volumeEnumerator->UnregisterEndpointNotificationCallback(g_volumeNotifyClient);
        }
    }
    g_endpointVolume.Reset();
    g_volumeEnumerator.Reset();
    if (g_volumeNotifyClient) {
        g_volumeNotifyClient->Release();
        g_volumeNotifyClient = nullptr;
    }
    g_volumeHasCallback = g_volumeHasDeviceCallback = false;
    g_volumeRetryAt = 0.;
    g_volumeEndpointStale = true;
}

// ── Microphone mute ──────────────────────────────────────────────────────────
// g_state.micMute.muted mirrors the default microphone, kept current by a change
// callback, so the keyboard's mic key, Teams or Settings show up too. The hotkey,
// the menu item and a click on the dot all go through ToggleMicMute().

// Any thread. `surface` pops the "Microphone On / Off" pill when the state changed.
static constexpr GUID kLiteMicContext={0x8e584de4,0xe275,0x4140,{0x81,0xc0,0x62,0x4c,0x34,0x84,0x97,0x13}};
void ApplyMicMuteReading(bool muted, bool surface) {
    bool changed = false;
    {
        std::lock_guard lock(g_stateMutex);
        changed = g_state.micMute.muted != muted;
        g_state.micMute.muted = muted;
        if (changed && surface) {
            g_state.micMute.active = true;
            g_state.micMute.missing = false;
            g_state.micMute.expiresAt = NowSeconds() + 1.8;
        }
    }
    if (!changed) {
        return;
    }
    g_layoutDirty = true;  // the collapsed island makes room for the dot
    if (surface) {
        TriggerNudge();
    } else if (HWND hwnd = g_hwnd) {
        PostMessageW(hwnd, WM_NULL, 0, 0);
    }
}

// Called on audio service threads.
class MicMuteNotifyClient final : public IAudioEndpointVolumeCallback {
public:
    ULONG STDMETHODCALLTYPE AddRef() override { return InterlockedIncrement(&refs_); }
    ULONG STDMETHODCALLTYPE Release() override {
        const ULONG refs = InterlockedDecrement(&refs_);
        if (refs == 0) {
            delete this;
        }
        return refs;
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) {
            return E_POINTER;
        }
        if (riid == __uuidof(IUnknown) || riid == __uuidof(IAudioEndpointVolumeCallback)) {
            *ppv = static_cast<IAudioEndpointVolumeCallback*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    HRESULT STDMETHODCALLTYPE OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA data) override {
        if (data) {
            ApplyMicMuteReading(data->bMuted != FALSE,!IsEqualGUID(data->guidEventContext,kLiteMicContext));
        }
        return S_OK;
    }

private:
    LONG refs_ = 1;
};

// Owned by the render thread. Shares g_volumeEnumerator, whose endpoint callback
// (VolumeNotifyClient) marks this stale when the default microphone changes.
ComPtr<IAudioEndpointVolume> g_micEndpointVolume;
MicMuteNotifyClient* g_micNotifyClient = nullptr;

void BindMicEndpoint() {
    if (!g_volumeEnumerator) {
        return;  // BindVolumeEndpoint() creates it; try again next loop
    }
    if (!g_micEndpointStale.exchange(false)) {
        return;
    }
    if (!g_micNotifyClient) {
        g_micNotifyClient = new MicMuteNotifyClient();
    }
    if (g_micEndpointVolume) {
        g_micEndpointVolume->UnregisterControlChangeNotify(g_micNotifyClient);
        g_micEndpointVolume.Reset();
    }

    ComPtr<IMMDevice> device;
    HRESULT hr = g_volumeEnumerator->GetDefaultAudioEndpoint(eCapture, eConsole, &device);
    if (SUCCEEDED(hr)) {
        hr = device->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr,
                              reinterpret_cast<void**>(g_micEndpointVolume.GetAddressOf()));
    }
    if (SUCCEEDED(hr)) {
        hr = g_micEndpointVolume->RegisterControlChangeNotify(g_micNotifyClient);
    }
    BOOL muted = FALSE;
    if (SUCCEEDED(hr) && SUCCEEDED(g_micEndpointVolume->GetMute(&muted))) {
        ApplyMicMuteReading(muted != FALSE, false);  // baseline only, no pill
    } else {
        if (g_micEndpointVolume) {
            g_micEndpointVolume->UnregisterControlChangeNotify(g_micNotifyClient);
            g_micEndpointVolume.Reset();
        }
        ApplyMicMuteReading(false, false);  // no microphone: nothing to remind about
    }
}

void UnbindMicEndpoint() {
    if (g_micEndpointVolume && g_micNotifyClient) {
        g_micEndpointVolume->UnregisterControlChangeNotify(g_micNotifyClient);
    }
    g_micEndpointVolume.Reset();
    if (g_micNotifyClient) {
        g_micNotifyClient->Release();
        g_micNotifyClient = nullptr;
    }
    g_micEndpointStale = true;
}

void UpdateSystemSnapshot(bool includeGpuStats, bool includeNetStats) {
    SystemSnapshot next;
    {
        std::lock_guard lock(g_stateMutex);
        next = g_state.system;
        next.charging = g_state.system.charging;
    }

    // GPU/network sampling is comparatively expensive (the GPU counter in
    // particular enumerates every GPU engine instance across every process
    // using the GPU), so only sample them when something on screen is
    // actually displaying them. Otherwise just carry the last sampled
    // value forward (already done via `next = g_state.system` above).
    if (includeGpuStats) {
        next.gpuPercent = GetGpuUsage();
        next.diskActivityPercent = GetDiskActivity();
    }
    if (includeNetStats) {
        GetNetworkUsage(next.netUpMbps, next.netDownMbps);
    }

    MEMORYSTATUSEX memory = {};
    memory.dwLength = sizeof(memory);
    if (GlobalMemoryStatusEx(&memory)) {
        next.memoryPercent = static_cast<int>(memory.dwMemoryLoad);
        next.memoryTotalGB = static_cast<float>(memory.ullTotalPhys) / (1024.0f * 1024.0f * 1024.0f);
        next.memoryUsedGB = next.memoryTotalGB - static_cast<float>(memory.ullAvailPhys) / (1024.0f * 1024.0f * 1024.0f);
    }

    // The system drive, not a hardcoded C:\. Windows is not always installed
    // there, and on such a machine the disk card showed 0% (or the wrong
    // volume) for the whole session.
    static const std::wstring kSystemRoot = [] {
        wchar_t windir[MAX_PATH] = {};
        if (GetWindowsDirectoryW(windir, ARRAYSIZE(windir)) >= 2 && windir[1] == L':') {
            return std::wstring{windir[0], L':', L'\\'};
        }
        return std::wstring(L"C:\\");
    }();
    ULARGE_INTEGER freeBytesAvailable = {};
    ULARGE_INTEGER totalBytes = {};
    ULARGE_INTEGER totalFreeBytes = {};
    if (GetDiskFreeSpaceExW(kSystemRoot.c_str(), &freeBytesAvailable, &totalBytes, &totalFreeBytes) &&
        totalBytes.QuadPart > 0) {
        next.diskFreePercent = ClampInt(
            static_cast<int>(totalFreeBytes.QuadPart * 100 / totalBytes.QuadPart), 0, 100);
    }

    HWND foreground = GetForegroundWindow();
    if (foreground && foreground != g_hwnd) {
        wchar_t title[96] = {};
        GetWindowTextW(foreground, title, ARRAYSIZE(title));
        if (!IsIgnorableForegroundWindow(foreground, title)) {
            next.foregroundTitle = title;
            if (next.foregroundTitle.size() > 42) {
                next.foregroundTitle.resize(42);
                next.foregroundTitle += L"...";
            }

        } else {
            next.foregroundTitle.clear();
        }
    }

    FILETIME idle = {};
    FILETIME kernel = {};
    FILETIME user = {};
    if (GetSystemTimes(&idle, &kernel, &user)) {
        const ULONGLONG idleNow = FileTimeToUInt64(idle);
        const ULONGLONG kernelNow = FileTimeToUInt64(kernel);
        const ULONGLONG userNow = FileTimeToUInt64(user);
        const ULONGLONG idlePrev = FileTimeToUInt64(g_prevIdleTime);
        const ULONGLONG kernelPrev = FileTimeToUInt64(g_prevKernelTime);
        const ULONGLONG userPrev = FileTimeToUInt64(g_prevUserTime);

        const ULONGLONG total = (kernelNow - kernelPrev) + (userNow - userPrev);
        const ULONGLONG idleDelta = idleNow - idlePrev;
        if (total > 0 && kernelPrev != 0) {
            next.cpuPercent = ClampInt(static_cast<int>((total - idleDelta) * 100 / total), 0, 100);
        }

        g_prevIdleTime = idle;
        g_prevKernelTime = kernel;
        g_prevUserTime = user;
    }

    std::lock_guard lock(g_stateMutex);
    // Volume is owned by ApplyVolumeReading and may have moved since `next` was copied.
    next.volumePercent = g_state.system.volumePercent;
    next.volumeMuted = g_state.system.volumeMuted;
    g_state.system = next;
    g_state.muted = next.volumeMuted;
}

// Built-in panel brightness (0-100), or -1 when there is no such panel (desktops)
// or the query fails. Same IOCTL the Windows brightness slider uses, so no WMI.
static std::atomic<ULONGLONG> g_liteBrightnessSuppressUntil{0};
int ReadPanelBrightness(bool onAc) {
    constexpr DWORD kIoctlQueryDisplayBrightness = 0x230498;  // CTL_CODE(FILE_DEVICE_VIDEO, 0x126, METHOD_BUFFERED, FILE_ANY_ACCESS)
    struct DisplayBrightness {  // DISPLAY_BRIGHTNESS from ntddvdeo.h
        UCHAR policy;           // bit 0 = AC level valid, bit 1 = DC level valid
        UCHAR acBrightness;
        UCHAR dcBrightness;
    };

    static thread_local double s_retryAt = 0.0;  // desktops have no LCD device, so do not retry every poll
    const double now = NowSeconds();
    if (now < s_retryAt) {
        return -1;
    }

    HANDLE lcd = CreateFileW(L"\\\\.\\LCD", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
                             nullptr, OPEN_EXISTING, 0, nullptr);
    if (lcd == INVALID_HANDLE_VALUE) {
        lcd = CreateFileW(L"\\\\.\\LCD", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                          OPEN_EXISTING, 0, nullptr);
    }
    if (lcd == INVALID_HANDLE_VALUE) {
        Wh_Log(L"Brightness: cannot open the LCD device (error %lu), retrying in 30s", GetLastError());
        s_retryAt = now + 30.0;
        return -1;
    }

    DisplayBrightness db = {};
    DWORD returned = 0;
    const bool ok = DeviceIoControl(lcd, kIoctlQueryDisplayBrightness, nullptr, 0, &db, sizeof(db),
                                    &returned, nullptr) && returned >= sizeof(db);
    const DWORD error = ok ? 0 : GetLastError();
    CloseHandle(lcd);
    if (!ok) {
        Wh_Log(L"Brightness: query failed (error %lu, %lu bytes), retrying in 30s", error, returned);
        s_retryAt = now + 30.0;
        return -1;
    }

    static thread_local bool s_loggedFirst = false;
    if (!s_loggedFirst) {
        s_loggedFirst = true;
        Wh_Log(L"Brightness: policy=%d ac=%d dc=%d", db.policy, db.acBrightness, db.dcBrightness);
    }
    // Pick the level for the current power source, falling back to the other one
    // when the driver only reports one of them.
    const bool hasAc = (db.policy & 1) != 0;
    const bool hasDc = (db.policy & 2) != 0;
    int level = onAc ? db.acBrightness : db.dcBrightness;
    if (onAc && !hasAc && hasDc) {
        level = db.dcBrightness;
    } else if (!onAc && !hasDc && hasAc) {
        level = db.acBrightness;
    }
    return ClampInt(level, 0, 100);
}

void UpdateBrightnessSnapshot() {
    SYSTEM_POWER_STATUS power = {};
    GetSystemPowerStatus(&power);
    const int level = ReadPanelBrightness(power.ACLineStatus != 0);
    if (level < 0) {
        return;
    }

    std::lock_guard lock(g_stateMutex);
    // Plugging in or unplugging swaps between the AC and battery levels, which is
    // not the user moving the slider, so that sample only resets the baseline.
    const bool changed = g_brightnessInitialized && level != g_lastBrightness &&
                         power.ACLineStatus == g_brightnessPowerSource;
    if (changed && CurrentSettings()->brightness && GetTickCount64()>=g_liteBrightnessSuppressUntil.load()) {
        g_state.brightness.active = true;
        g_state.brightness.percent = level;
        g_state.brightness.expiresAt = NowSeconds() + 1.8;
        TriggerNudge();
    }
    g_lastBrightness = level;
    g_brightnessPowerSource = power.ACLineStatus;
    g_brightnessInitialized = true;
}

// ---- Privacy indicator helpers ----
std::wstring CleanActiveAppName(const std::wstring& raw) {
    std::wstring name;
    size_t hashPos = raw.rfind(L'#');
    if (hashPos != std::wstring::npos) {
        name = raw.substr(hashPos + 1);
        if (name.size() > 4 && _wcsicmp(name.c_str() + name.size() - 4, L".exe") == 0) {
            name.resize(name.size() - 4);
        }
    } else {
        size_t underPos = raw.find(L'_');
        name = (underPos != std::wstring::npos) ? raw.substr(0, underPos) : raw;
        if (name.rfind(L"Microsoft.", 0) == 0) name = name.substr(10);
        if (name.rfind(L"Windows.", 0) == 0) name = name.substr(8);
        else if (name.rfind(L"Windows", 0) == 0 && name.size() > 7) name = name.substr(7);
    }
    std::wstring lower = ToLowerCopy(name);
    if (lower == L"msedge") return L"Microsoft Edge";
    if (lower == L"chrome") return L"Google Chrome";
    if (lower == L"brave") return L"Brave";
    if (lower == L"firefox") return L"Firefox";
    if (lower == L"discord") return L"Discord";
    if (lower == L"zoom") return L"Zoom";
    if (lower == L"obs64" || lower == L"obs32" || lower == L"obs") return L"OBS Studio";
    if (lower == L"teams") return L"Microsoft Teams";
    if (lower == L"skype") return L"Skype";
    if (lower == L"audacity") return L"Audacity";
    if (lower == L"fl64" || lower == L"fl") return L"FL Studio";
    if (lower == L"ciscocollabhost") return L"Webex";
    return name;
}

// Reads a REG_QWORD, returning false when the value is absent or is not a
// well-formed 64-bit quantity. The previous code read straight into a uint64_t
// without checking the type or size, so a shorter value could leave the high
// bytes untouched and fake a zero timestamp.
bool ReadRegQword(HKEY key, const wchar_t* name, uint64_t* out) {
    DWORD type = 0;
    uint64_t value = 0;
    DWORD dataSize = sizeof(value);
    if (RegQueryValueExW(key, name, nullptr, &type,
                         reinterpret_cast<LPBYTE>(&value), &dataSize) != ERROR_SUCCESS) {
        return false;
    }
    if (type != REG_QWORD || dataSize != sizeof(value)) {
        return false;
    }
    *out = value;
    return true;
}

// A ConsentStore entry counts as in-use only when Windows has recorded a start
// and has not yet recorded a stop. Testing LastUsedTimeStop == 0 on its own
// also matched entries that had never been used at all (both timestamps zero),
// which is what left the microphone dot lit permanently for some users even
// though Windows' own privacy indicator showed nothing in use.
bool ConsentStoreEntryInUse(HKEY key) {
    uint64_t stopTime = 0;
    if (!ReadRegQword(key, L"LastUsedTimeStop", &stopTime) || stopTime != 0) {
        return false;
    }

    uint64_t startTime = 0;
    if (ReadRegQword(key, L"LastUsedTimeStart", &startTime)) {
        FILETIME now{};
        GetSystemTimeAsFileTime(&now);
        ULARGE_INTEGER ticks{};
        ticks.LowPart = now.dwLowDateTime;
        ticks.HighPart = now.dwHighDateTime;
        const uint64_t uptime = GetTickCount64() * 10000ULL;
        return startTime && (startTime >= ticks.QuadPart || ticks.QuadPart - startTime <= uptime + 10000000ULL);
    }

    // Stop says "not stopped" but there is no readable start timestamp. This is
    // the shape of a never-used entry, so it is reported as not in use, but log
    // it once: if some Windows build stores these differently it would otherwise
    // be an indicator that silently stops working with nothing to explain it.
    static std::atomic<bool> loggedMissingStart{false};
    if (!loggedMissingStart.exchange(true)) {
        Wh_Log(L"Privacy indicator: a ConsentStore entry has LastUsedTimeStop=0 but no "
               L"readable REG_QWORD LastUsedTimeStart; treating it as not in use.");
    }
    return false;
}

bool IsDeviceActiveViaRegistry(const wchar_t* capability, std::wstring* outAppName = nullptr) {
    bool isActive = false;
    std::wstring basePath = L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\CapabilityAccessManager\\ConsentStore\\";
    basePath += capability;

    auto CheckSubkeys = [&](HKEY hKeyParent) -> bool {
        constexpr REGSAM kSam = KEY_READ | KEY_WOW64_64KEY;
        DWORD index = 0;
        wchar_t subKeyName[256];
        DWORD nameLen = ARRAYSIZE(subKeyName);
        while (RegEnumKeyExW(hKeyParent, index, subKeyName, &nameLen, nullptr, nullptr, nullptr, nullptr) == ERROR_SUCCESS) {
            HKEY hSub;
            if (RegOpenKeyExW(hKeyParent, subKeyName, 0, kSam, &hSub) == ERROR_SUCCESS) {
                if (_wcsicmp(subKeyName, L"NonPackaged") == 0) {
                    DWORD npIndex = 0;
                    wchar_t npSubKeyName[256];
                    DWORD npNameLen = ARRAYSIZE(npSubKeyName);
                    while (RegEnumKeyExW(hSub, npIndex, npSubKeyName, &npNameLen, nullptr, nullptr, nullptr, nullptr) == ERROR_SUCCESS) {
                        HKEY hNpSub;
                        if (RegOpenKeyExW(hSub, npSubKeyName, 0, kSam, &hNpSub) == ERROR_SUCCESS) {
                            if (ConsentStoreEntryInUse(hNpSub)) {
                                if (outAppName && outAppName->empty()) {
                                    *outAppName = CleanActiveAppName(npSubKeyName);
                                }
                                RegCloseKey(hNpSub);
                                RegCloseKey(hSub);
                                return true;
                            }
                            RegCloseKey(hNpSub);
                        }
                        npIndex++;
                        npNameLen = ARRAYSIZE(npSubKeyName);
                    }
                } else {
                    if (ConsentStoreEntryInUse(hSub)) {
                        if (outAppName && outAppName->empty()) {
                            *outAppName = CleanActiveAppName(subKeyName);
                        }
                        RegCloseKey(hSub);
                        return true;
                    }
                }
                RegCloseKey(hSub);
            }
            index++;
            nameLen = ARRAYSIZE(subKeyName);
        }
        return false;
    };

    HKEY hKey;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, basePath.c_str(), 0, KEY_READ | KEY_WOW64_64KEY, &hKey) == ERROR_SUCCESS) {
        isActive = CheckSubkeys(hKey);
        RegCloseKey(hKey);
    }

    if (!isActive) {
        if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, basePath.c_str(), 0, KEY_READ | KEY_WOW64_64KEY, &hKey) == ERROR_SUCCESS) {
            isActive = CheckSubkeys(hKey);
            RegCloseKey(hKey);
        }
    }

    return isActive;
}

// Collects the process ids that have a capture session in the Active state on
// any active recording device, i.e. a microphone stream that is open and
// running right now. Returns false only when Core Audio itself can't be
// queried, so the caller can tell "nothing is recording" from "couldn't check".
bool GetActiveCaptureProcessIds(std::vector<DWORD>* outPids) {
    ComPtr<IMMDeviceEnumerator> enumerator;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&enumerator)))) {
        return false;
    }

    // Devices are enumerated afresh on every poll, so a microphone that is
    // plugged in after the mod started is covered too.
    ComPtr<IMMDeviceCollection> devices;
    if (FAILED(enumerator->EnumAudioEndpoints(eCapture, DEVICE_STATE_ACTIVE, &devices))) {
        return false;
    }

    UINT deviceCount = 0;
    if (FAILED(devices->GetCount(&deviceCount))) {
        return false;
    }

    bool queried = deviceCount == 0;
    for (UINT i = 0; i < deviceCount; i++) {
        ComPtr<IMMDevice> device;
        if (FAILED(devices->Item(i, &device))) continue;

        ComPtr<IAudioSessionManager2> manager;
        if (FAILED(device->Activate(__uuidof(IAudioSessionManager2), CLSCTX_ALL, nullptr,
                                    reinterpret_cast<void**>(manager.GetAddressOf())))) {
            continue;
        }

        ComPtr<IAudioSessionEnumerator> sessions;
        if (FAILED(manager->GetSessionEnumerator(&sessions))) continue;

        int sessionCount = 0;
        if (FAILED(sessions->GetCount(&sessionCount))) continue;
        queried = true;

        for (int j = 0; j < sessionCount; j++) {
            ComPtr<IAudioSessionControl> control;
            if (FAILED(sessions->GetSession(j, &control))) continue;

            AudioSessionState state = AudioSessionStateInactive;
            if (FAILED(control->GetState(&state)) || state != AudioSessionStateActive) continue;

            ComPtr<IAudioSessionControl2> control2;
            if (FAILED(control.As(&control2))) continue;
            if (control2->IsSystemSoundsSession() == S_OK) continue;

            // Sessions shared by several processes report no single pid; they
            // still mean the microphone is open, just without a name to show.
            DWORD pid = 0;
            if (control2->GetProcessId(&pid) != S_OK) pid = 0;
            outPids->push_back(pid);
        }
    }
    return queried;
}

// Turns a process id into the same display name the registry path produces,
// by feeding its image path through CleanActiveAppName in the ConsentStore
// "C:#dir#app.exe" form.
std::wstring AppNameFromProcessId(DWORD pid) {
    if (pid == 0) return L"";
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) return L"";
    wchar_t path[MAX_PATH * 2];
    DWORD size = ARRAYSIZE(path);
    const BOOL ok = QueryFullProcessImageNameW(process, 0, path, &size);
    CloseHandle(process);
    if (!ok) return L"";
    std::wstring raw(path, size);
    std::replace(raw.begin(), raw.end(), L'\\', L'#');
    return CleanActiveAppName(raw);
}

// The ConsentStore timestamps only say when an app last started and stopped
// using the microphone. When an app crashes or the PC loses power mid-use, the
// stop is never written and the entry looks "in use" forever, so the registry
// alone kept the orange dot lit for apps that weren't even running. The
// microphone now counts as in use only while some process actually has a
// running capture stream, and the name shown is that process's.
bool IsMicrophoneActive(std::wstring* outAppName = nullptr) {
    std::vector<DWORD> capturePids;
    if (!GetActiveCaptureProcessIds(&capturePids)) {
        // Core Audio unavailable: fall back to the registry rather than going blind.
        return IsDeviceActiveViaRegistry(L"microphone", outAppName);
    }
    if (capturePids.empty()) {
        return false;
    }
    if (outAppName) {
        for (DWORD pid : capturePids) {
            std::wstring name = AppNameFromProcessId(pid);
            if (!name.empty()) {
                *outAppName = name;
                break;
            }
        }
    }
    return true;
}

bool IsCameraActive(std::wstring* outAppName = nullptr) {
    return IsDeviceActiveViaRegistry(L"webcam", outAppName);
}

void UpdatePrivacyIndicators() {
    std::wstring micApp;
    std::wstring camApp;
    const bool mic = (CurrentSettings()->privacyDots && CurrentSettings()->privacyDotsMic) ? IsMicrophoneActive(&micApp) : false;
    const bool cam = (CurrentSettings()->privacyDots && CurrentSettings()->privacyDotsCam) ? IsCameraActive(&camApp) : false;
    std::lock_guard lock(g_stateMutex);
    g_state.system.micActive = mic;
    g_state.system.cameraActive = cam;
    g_state.system.micApp = micApp;
    g_state.system.cameraApp = camApp;
}

// The mic mute hotkey. Render thread only, like the others.
bool g_micMuteHotkeyRegistered = false;

void ApplyMicMuteHotkey() {
    HWND hwnd = g_hwnd;
    if (!hwnd) {
        return;
    }
    if (g_micMuteHotkeyRegistered) {
        UnregisterHotKey(hwnd, ID_MIC_MUTE_HOTKEY);
        g_micMuteHotkeyRegistered = false;
    }
    const Settings settings = GetSettingsCopy();
    if (settings.micMuteVk == 0) {
        return;
    }
    if (RegisterHotKey(hwnd, ID_MIC_MUTE_HOTKEY, settings.micMuteModifiers, settings.micMuteVk)) {
        g_micMuteHotkeyRegistered = true;
    } else {
        Wh_Log(L"Failed to register the mic mute hotkey (error %lu).", GetLastError());
    }
}

// "Ctrl+Alt+M" for a menu label.

void SetClickThrough(HWND hwnd, bool clickThrough) {
    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    const bool has = (exStyle & WS_EX_TRANSPARENT) != 0;
    if (clickThrough == has) {
        return;
    }

    if (clickThrough) {
        exStyle |= WS_EX_TRANSPARENT;
    } else {
        exStyle &= ~WS_EX_TRANSPARENT;
    }

    SetWindowLongPtrW(hwnd, GWL_EXSTYLE, exStyle);
    SetWindowPos(hwnd, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
}

void OpenRelevantApp();


void ToggleEndpointMute();
void SeekMediaToTicks(int64_t targetTicks);


// One window timer wakes the existing message loop at the deadline, even
// while the island is parked. No separate worker, polling or persisted state.
constexpr UINT_PTR kPulseTimerWake = 0x5055;
constexpr UINT kPulseTimerFirst = 96, kPulseTimerStop = 99;
constexpr int kPulseTimerMinutes[] = {5,15,25};
static void ChangePulseTimer(HWND hwnd, int minutes) {
    KillTimer(hwnd,kPulseTimerWake);
    {
        std::lock_guard lock(g_stateMutex);
        g_state.timer={};
        if(minutes>0 && SetTimer(hwnd,kPulseTimerWake,static_cast<UINT>(minutes)*60000u,nullptr)){
            g_state.timer={true,false,minutes*60,NowSeconds()+minutes*60.};
        }
    }
    g_layoutDirty=true;
    PostMessageW(hwnd,WM_NULL,0,0);
}
static void OnPulseTimerWake(HWND hwnd) {
    bool completed=false;
    {
        std::lock_guard lock(g_stateMutex);
        auto& timer=g_state.timer;
        const double now=NowSeconds();
        if(!timer.running){
            KillTimer(hwnd,kPulseTimerWake);
            if(timer.justFinished && NowSeconds()>=timer.finishedExpiresAt){
                timer.justFinished=false;
                g_layoutDirty=true;
            }
            return;
        }
        completed=timer.Complete(now);
        KillTimer(hwnd,kPulseTimerWake);
        if(!completed){
            SetTimer(hwnd,kPulseTimerWake,static_cast<UINT>(
                std::max(10.,std::ceil((timer.endsAt-now)*1000.))),nullptr);
        }
    }
    if(completed){
        SetTimer(hwnd,kPulseTimerWake,5050u,nullptr);
        MessageBeep(MB_OK);
        g_layoutDirty=true;
    }
}

// Render-thread owned endpoint. The dedicated context suppresses the system-volume
// island flyout for edits made inside its own player.
static void SetLitePlayerVolume(float fraction, bool toggleMute) {
    if (!g_endpointVolume) return;
    BOOL muted = FALSE;
    float level = 0.f;
    if (FAILED(g_endpointVolume->GetMute(&muted)) ||
        FAILED(g_endpointVolume->GetMasterVolumeLevelScalar(&level))) return;
    const auto desired = Clamp(fraction, 0.f, 1.f);
    HRESULT hr = S_OK;
    if (toggleMute) {
        hr = g_endpointVolume->SetMute(!muted, &kLiteVolumeContext);
    } else {
        if (std::fabs(desired-level) >= .009f || (desired == 0.f && level > 0.f))
            hr = g_endpointVolume->SetMasterVolumeLevelScalar(desired, &kLiteVolumeContext);
        // Setting the level does not clear a driver-level mute. A deliberate
        // move to a nonzero volume is an explicit request to restore sound.
        if (SUCCEEDED(hr) && muted && desired > .009f)
            hr = g_endpointVolume->SetMute(FALSE, &kLiteVolumeContext);
    }
    if (FAILED(hr)) {
        g_volumeEndpointStale = true;
        return;
    }
    if (SUCCEEDED(g_endpointVolume->GetMute(&muted)) &&
        SUCCEEDED(g_endpointVolume->GetMasterVolumeLevelScalar(&level))) {
        ApplyVolumeReading(level, muted != FALSE, false);
        if (g_volumePopupHeld) {
            std::lock_guard lock(g_stateMutex);
            g_state.volume.percent = g_state.system.volumePercent;
            g_state.volume.muted = g_state.system.volumeMuted;
        }
        g_layoutDirty = true;
    }
}
static int LitePlayerVolumeHit(const MediaContentPoint& p, const Settings& settings) {
    if (!p.valid || !g_liteVolumePaintAt || !g_endpointVolume ||
        SelectedLitePage(settings) != LitePage::Primary || g_tabAnimating.load()) return 0;
    return MediaLayout::VolumeRegion(p.x, p.y, p.width, p.height);
}

static void LiteVolumeDrag(int clientX) {
    if (g_lastVolumePointerX == clientX || g_volumeHeldRail.end <= g_volumeHeldRail.start) return;
    g_lastVolumePointerX = clientX;
    SetLitePlayerVolume(g_volumeHeldRail.Fraction(static_cast<float>(clientX)), false);
}

static void FinishLiteVolumeGesture() {
    if (g_volumePopupHeld) {
        std::lock_guard lock(g_stateMutex);
        g_state.volume.expiresAt = NowSeconds() + 1.8;
    }
    g_liteVolumePressed = 0;
    g_volumePopupHeld = false;
    g_volumeHeldRail = {};
    g_lastVolumePointerX = INT_MIN;
    g_layoutDirty = true;
}

// V4: one demand-driven worker owns WinRT and Core Audio utility sessions.
// The render thread only reads plain snapshots and posts bounded commands.
enum class LiteHitKind { None, Tab, Wifi, Bluetooth, Mic, Dnd, Brightness, MixerLevel, MixerMute, DeviceScroll };
struct LiteHit { LiteHitKind kind=LiteHitKind::None; int index=-1; std::wstring id; float fraction=0.f; };
struct LiteMixerRow { std::wstring id,name; int percent=0; bool muted=false; DWORD pid=0; PixelsRef icon{}; };
struct LiteDeviceRow {
    std::wstring name; int percent=-1; bool headphone=false;
    std::array<int,3> parts{{-1,-1,-1}};
    unsigned charging=0; bool nearby=false;
    std::wstring id;
    bool operator==(const LiteDeviceRow&) const=default;
};
struct LiteUtilitySnapshot {
    int wifi=-1, bluetooth=-1, brightness=-1, dnd=-1, laptop=-1;
    bool mixerReady=false, devicesReady=false, radiosReady=false, devicesRefreshing=false;
    std::wstring status;
    std::vector<LiteMixerRow> mixer;
    std::vector<LiteDeviceRow> devices;
};
static std::mutex g_liteUtilityMutex;
static LiteUtilitySnapshot g_liteUtility;
static std::deque<LiteHit> g_liteCommands;
static std::atomic<int> g_liteVisiblePage{-1};
static HANDLE g_liteUtilityWake=nullptr;
static LiteHit g_litePressed;
static int g_liteMixerFirst=0, g_liteDeviceFirst=0;
static ULONGLONG g_liteUiPaintAt=0;
static bool g_litePagesPainted=false;
static double g_liteOpenUntil=0;
void ToggleMicMute(bool quiet);
static LiteUtilitySnapshot LiteUtilityCopy(){std::lock_guard lock(g_liteUtilityMutex);return g_liteUtility;}
static void QueueLiteCommand(LiteHit h){
    std::lock_guard lock(g_liteUtilityMutex);
    if(h.kind==LiteHitKind::MixerLevel||h.kind==LiteHitKind::Brightness){
        for(auto it=g_liteCommands.begin();it!=g_liteCommands.end();){
            if(it->kind==h.kind && it->id==h.id)it=g_liteCommands.erase(it);else ++it;
        }
    }
    if(g_liteCommands.size()<24)g_liteCommands.push_back(std::move(h));
    if(g_liteUtilityWake)SetEvent(g_liteUtilityWake);
}
static void OpenLitePage(LitePage page){
    int i=LitePageIndex(*CurrentSettings(),page);
    if(i<0)return;
    g_idleTab=i;g_liteOpenUntil=NowSeconds()+1.2;g_clickExpanded=true;g_layoutDirty=true;
}
namespace LiteLayout {
    // All coordinates are content-space DIPs; clicks use the same rail as painting.
    constexpr float tabLeftInset = 20.f, tabRightInset = 0.f, tabStep = 9.f, tabHalf = 4.5f;
    struct TabRail { float left, right, firstCenter; };
    constexpr TabRail MakeTabRail(float width, float height, int count) {
        return {width-tabLeftInset,width-tabRightInset,(height-tabStep*(count-1))*.5f};
    }
    constexpr int TabAt(float x,float y,float width,float height,int count) {
        if(count<=1)return -1;
        const auto rail=MakeTabRail(width,height,count);
        if(x<rail.left||x>rail.right)return -1;
        for(int i=0;i<count;++i){
            const float cy=rail.firstCenter+i*tabStep;
            if(y>=cy-tabHalf&&y<cy+tabHalf)return i;
        }
        return -1;
    }
    static_assert(TabAt(367,72,380,180,5)==0 && TabAt(367,108,380,180,5)==4);
    static_assert(TabAt(356,90,380,180,5)==-1 && TabAt(367,67,380,180,5)==-1);
    static_assert(TabAt(367,90,380,180,1)==-1 && TabAt(367,90,380,180,3)==1);
    static_assert(TabAt(367,94.5f,380,180,5)==3);
    constexpr float left=22.f, right=24.f, top=39.f, row=35.f, gap=7.f;
    constexpr float mixerTop=36.f,mixerRow=33.f,mixerTrackStart=146.f,mixerEnd=94.f;
    constexpr float mixerMuteCenterInset=35.f;
    constexpr int mixerCount=4,deviceCount=3;
    struct BrightnessTrack { float left, right, center; };
    constexpr BrightnessTrack MakeBrightnessTrack(float width) {
        return {left+14.f,width-right-14.f,top+2*(row+gap)+25.5f};
    }
    constexpr bool BrightnessTrackHit(float x,float y,float width) {
        const auto track=MakeBrightnessTrack(width);
        return track.right>track.left && x>=track.left-8.f && x<=track.right+8.f
            && y>=track.center-7.f && y<=track.center+8.f;
    }
    constexpr float BrightnessTrackFraction(float x,float width) {
        const auto track=MakeBrightnessTrack(width);
        if(track.right<=track.left||x<=track.left)return 0.f;
        if(x>=track.right)return 1.f;
        return (x-track.left)/(track.right-track.left);
    }
    static_assert(BrightnessTrackHit(265.f,148.f,380.f));
    static_assert(!BrightnessTrackHit(265.f,134.f,380.f));
    static_assert(BrightnessTrackHit(180.f,148.f,380.f));
    static_assert(BrightnessTrackFraction(0.f,380.f)==0.f && BrightnessTrackFraction(500.f,380.f)==1.f);
    static_assert(BrightnessTrackFraction((MakeBrightnessTrack(380.f).left+MakeBrightnessTrack(380.f).right)*.5f,380.f)==.5f);
    static int Cell(float x,float y,float width) {
        const float col=(width-left-right-gap)*.5f;
        if(col<=0 || x<left || x>width-right || y<top)return -1;
        int r=static_cast<int>((y-top)/(row+gap));
        if(r>=3 || y>top+r*(row+gap)+row)return -1;
        if(r==2)return 4;  // brightness spans the entire bottom row
        const float local=x-left;
        if(local>col && local<col+gap)return -1;
        return r*2+(local>=col+gap?1:0);
    }
}
static LiteHit LiteUtilityHit(const MediaContentPoint& p,const Settings& settings){
    if(!p.valid || !g_litePagesPainted || p.height<MediaLayout::kExpandedHeight-8.f || g_tabAnimating.load())return {};
    const int count=ActiveTabCount(settings);
    if(const int tab=LiteLayout::TabAt(p.x,p.y,p.width,p.height,count);tab>=0)
        return {LiteHitKind::Tab,tab};
    if(!g_liteUiPaintAt)return {};
    const auto page=SelectedLitePage(settings);
    const auto data=LiteUtilityCopy();
    if(page==LitePage::Controls){
        const int i=LiteLayout::Cell(p.x,p.y,p.width);
        if(i==0 && data.wifi>=0)return {LiteHitKind::Wifi};
        if(i==1 && data.bluetooth>=0)return {LiteHitKind::Bluetooth};
        if(i==2 && g_micEndpointVolume)return {LiteHitKind::Mic};
        if(i==3)return {LiteHitKind::Dnd};
        if(i==4 && data.brightness>=0 && LiteLayout::BrightnessTrackHit(p.x,p.y,p.width))
            return {LiteHitKind::Brightness,-1,L"",LiteLayout::BrightnessTrackFraction(p.x,p.width)};
    }
    if(page==LitePage::Mixer && p.y>=LiteLayout::mixerTop){
        const int row=static_cast<int>((p.y-LiteLayout::mixerTop)/LiteLayout::mixerRow);
        const int i=g_liteMixerFirst+row;
        if(row<0||row>=LiteLayout::mixerCount||i>=static_cast<int>(data.mixer.size()))return {};
        const auto& item=data.mixer[i];
        if(item.id==L"$master"&&!g_endpointVolume)return {};
        if(p.x>=p.width-48.f&&p.x<=p.width-24.f)return {LiteHitKind::MixerMute,i,item.id};
        if(p.x>=LiteLayout::mixerTrackStart-8.f && p.x<=p.width-LiteLayout::mixerEnd+8.f){
            const float span=p.width-LiteLayout::mixerEnd-LiteLayout::mixerTrackStart;
            if(span>1.f)return {LiteHitKind::MixerLevel,i,item.id,Clamp((p.x-LiteLayout::mixerTrackStart)/span,0.f,1.f)};
        }
    }
    return {};
}
static void ApplyLiteHit(LiteHit h){
    if(h.kind==LiteHitKind::Tab){g_idleTab=h.index;g_layoutDirty=true;return;}
    if(h.kind==LiteHitKind::Mic){ToggleMicMute(true);return;}
    if(h.id==L"$master"){
        if(h.kind==LiteHitKind::MixerMute)SetLitePlayerVolume(0.f,true);
        else if(h.kind==LiteHitKind::MixerLevel)SetLitePlayerVolume(h.fraction,false);
        return;
    }
    QueueLiteCommand(std::move(h));
}
static bool LiteUtilityPress(const MediaContentPoint& p,const Settings& settings,HWND hwnd){
    LiteHit hit=LiteUtilityHit(p,settings);
    if(hit.kind==LiteHitKind::None)return false;
    g_litePressed=hit;SetCapture(hwnd);
    if(hit.kind==LiteHitKind::MixerLevel)ApplyLiteHit(hit);
    if(hit.kind==LiteHitKind::Brightness)g_layoutDirty=true;
    return true;
}
static bool LiteUtilityMove(const MediaContentPoint& p){
    if(g_litePressed.kind==LiteHitKind::None)return false;
    if(g_litePressed.kind==LiteHitKind::Brightness&&p.valid){
        const auto next=LiteLayout::BrightnessTrackFraction(p.x,p.width);
        if(std::lround(next*100.f)!=std::lround(g_litePressed.fraction*100.f)){
            g_litePressed.fraction=next;
            g_layoutDirty=true;
        }
    }
    if(g_litePressed.kind==LiteHitKind::MixerLevel&&p.valid){
        const float span=p.width-LiteLayout::mixerEnd-LiteLayout::mixerTrackStart;
        if(span>1.f){
            float next=Clamp((p.x-LiteLayout::mixerTrackStart)/span,0.f,1.f);
            if(std::fabs(next-g_litePressed.fraction)>=.01f){g_litePressed.fraction=next;ApplyLiteHit(g_litePressed);}
        }
    }
    return true;
}
static void LiteUtilityCancel(){
    if(g_litePressed.kind==LiteHitKind::Brightness)g_layoutDirty=true;
    g_litePressed={};
}
static bool LiteUtilityRelease(const MediaContentPoint& p,const Settings& settings,HWND hwnd){
    if(g_litePressed.kind==LiteHitKind::None)return false;
    const auto old=g_litePressed;g_litePressed={};
    if(GetCapture()==hwnd)ReleaseCapture();
    if(old.kind==LiteHitKind::Brightness){
        g_layoutDirty=true;
        if(SelectedLitePage(settings)==LitePage::Controls && LiteUtilityCopy().brightness>=0){
            auto commit=old;
            if(p.valid)commit.fraction=LiteLayout::BrightnessTrackFraction(p.x,p.width);
            ApplyLiteHit(std::move(commit));
        }
        return true;
    }
    const auto hit=LiteUtilityHit(p,settings);
    if(old.kind!=LiteHitKind::MixerLevel&&old.kind==hit.kind&&old.index==hit.index&&old.id==hit.id)
        ApplyLiteHit(hit);
    return true;
}
static bool LiteUtilityWheel(const MediaContentPoint& p,const Settings& settings,int delta){
    if(!p.valid || !g_liteUiPaintAt || g_tabAnimating.load())return false;
    auto hit=LiteUtilityHit(p,settings);
    if(hit.kind==LiteHitKind::MixerLevel||hit.kind==LiteHitKind::MixerMute){
        const auto snap=LiteUtilityCopy();
        if(hit.index>=0&&hit.index<static_cast<int>(snap.mixer.size())){
            int percent=snap.mixer[hit.index].percent;
            if(hit.id==L"$master"){std::lock_guard lock(g_stateMutex);percent=g_state.system.volumePercent;}
            hit.kind=LiteHitKind::MixerLevel;hit.fraction=Clamp(percent/100.f+(delta>0?.05f:-.05f),0.f,1.f);
            ApplyLiteHit(hit);return true;
        }
    }
    if(p.height>=MediaLayout::kExpandedHeight-8.f && p.y>=36.f && p.x>=22.f && p.x<p.width-22.f){
        const auto snap=LiteUtilityCopy();
        if(SelectedLitePage(settings)==LitePage::Mixer && snap.mixer.size()>LiteLayout::mixerCount){
            g_liteMixerFirst=ClampInt(g_liteMixerFirst+(delta>0?-1:1),0,static_cast<int>(snap.mixer.size())-LiteLayout::mixerCount);g_layoutDirty=true;return true;
        }
        if(SelectedLitePage(settings)==LitePage::Devices && snap.devices.size()>1){
            g_liteDeviceFirst=ClampInt(g_liteDeviceFirst+(delta>0?-1:1),0,static_cast<int>(snap.devices.size())-1);g_layoutDirty=true;return true;
        }
    }
    return false;
}
template<class T> static bool LiteWaitAsync(const T& op,DWORD ms=1500){
    using winrt::Windows::Foundation::AsyncStatus;
    const ULONGLONG end=GetTickCount64()+ms;
    while(op.Status()==AsyncStatus::Started){
        if(GetTickCount64()>=end || WaitForSingleObject(g_stopEvent,25)!=WAIT_TIMEOUT){op.Cancel();return false;}
    }
    return op.Status()==AsyncStatus::Completed;
}
// WLAN radio state does not request SSID, BSSID or location permissions.
static int LiteWlanRadio(bool change,std::wstring& status){
    struct Api {
        HMODULE lib=LoadLibraryExW(L"wlanapi.dll",nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);
        decltype(&WlanOpenHandle) open=lib?reinterpret_cast<decltype(open)>(GetProcAddress(lib,"WlanOpenHandle")):nullptr;
        decltype(&WlanCloseHandle) close=lib?reinterpret_cast<decltype(close)>(GetProcAddress(lib,"WlanCloseHandle")):nullptr;
        decltype(&WlanEnumInterfaces) list=lib?reinterpret_cast<decltype(list)>(GetProcAddress(lib,"WlanEnumInterfaces")):nullptr;
        decltype(&WlanQueryInterface) query=lib?reinterpret_cast<decltype(query)>(GetProcAddress(lib,"WlanQueryInterface")):nullptr;
        decltype(&WlanSetInterface) set=lib?reinterpret_cast<decltype(set)>(GetProcAddress(lib,"WlanSetInterface")):nullptr;
        decltype(&WlanFreeMemory) freeMem=lib?reinterpret_cast<decltype(freeMem)>(GetProcAddress(lib,"WlanFreeMemory")):nullptr;
        ~Api(){if(lib)FreeLibrary(lib);}
    } api;
    if(!api.open||!api.close||!api.list||!api.query||!api.set||!api.freeMem)return -1;
    HANDLE h=nullptr;DWORD version=0;
    if(api.open(2,nullptr,&version,&h)!=ERROR_SUCCESS)return -1;
    WLAN_INTERFACE_INFO_LIST* interfaces=nullptr;
    int result=-1;bool writable=false,anyOn=false,failed=false;
    struct Phy{GUID id;ULONG index;};
    std::vector<Phy> phys;
    if(api.list(h,nullptr,&interfaces)==ERROR_SUCCESS&&interfaces){
        for(DWORD i=0;i<interfaces->dwNumberOfItems;++i){
            const auto& it=interfaces->InterfaceInfo[i];
            DWORD bytes=0;void* buffer=nullptr;WLAN_OPCODE_VALUE_TYPE type{};
            if(api.query(h,&it.InterfaceGuid,wlan_intf_opcode_radio_state,nullptr,&bytes,&buffer,&type)==ERROR_SUCCESS&&buffer&&bytes>=sizeof(WLAN_RADIO_STATE)){
                const auto* radio=static_cast<const WLAN_RADIO_STATE*>(buffer);
                for(DWORD j=0;j<std::min<DWORD>(radio->dwNumberOfPhys,WLAN_MAX_PHY_INDEX);++j){
                    const auto& phy=radio->PhyRadioState[j];
                    if(phy.dot11SoftwareRadioState==dot11_radio_state_unknown||phy.dot11HardwareRadioState==dot11_radio_state_unknown)continue;
                    result=0;
                    if(phy.dot11HardwareRadioState==dot11_radio_state_on){
                        writable=true;phys.push_back({it.InterfaceGuid,phy.dwPhyIndex});
                        if(phy.dot11SoftwareRadioState==dot11_radio_state_on)anyOn=true;
                    }
                }
            }else if(it.isState==wlan_interface_state_connected){result=0;anyOn=true;}
            if(buffer)api.freeMem(buffer);
        }
        api.freeMem(interfaces);
    }
    if(change&&result>=0){
        if(!writable)status=L"Wi-Fi: аппаратное ограничение";
        else for(const auto& phy:phys){
            WLAN_PHY_RADIO_STATE desired{};desired.dwPhyIndex=phy.index;
            desired.dot11SoftwareRadioState=anyOn?dot11_radio_state_off:dot11_radio_state_on;
            desired.dot11HardwareRadioState=dot11_radio_state_unknown;
            if(api.set(h,&phy.id,wlan_intf_opcode_radio_state,sizeof(desired),&desired,nullptr)!=ERROR_SUCCESS)failed=true;
        }
        if(writable)status=failed?L"Wi-Fi: отказ драйвера":L"";
    }
    api.close(h,nullptr);
    return result<0?-1:anyOn?1:0;
}
static void LiteReadRadios(LiteUtilitySnapshot& data,const LiteHit* command){
    using namespace winrt::Windows::Devices::Radios;
    data.radiosReady=true;
    const bool wifiCommand=command&&command->kind==LiteHitKind::Wifi;
    const int native=LiteWlanRadio(wifiCommand,data.status);
    data.wifi=wifiCommand&&native>=0?LiteWlanRadio(false,data.status):native;
    data.bluetooth=-1;
    auto operation=Radio::GetRadiosAsync();
    if(!LiteWaitAsync(operation,1200))return;
    const auto radios=operation.GetResults();
    bool requested=false;
    for(const auto& radio:radios){
        const auto kind=radio.Kind();
        int* dest=kind==RadioKind::WiFi&&native<0?&data.wifi:kind==RadioKind::Bluetooth?&data.bluetooth:nullptr;
        if(!dest)continue;
        auto state=radio.State();
        if(!requested&&command&&state!=RadioState::Unknown&&state!=RadioState::Disabled&&
            ((kind==RadioKind::WiFi&&command->kind==LiteHitKind::Wifi)||(kind==RadioKind::Bluetooth&&command->kind==LiteHitKind::Bluetooth))){
            requested=true;
            auto access=Radio::RequestAccessAsync();
            if(LiteWaitAsync(access,2000)&&access.GetResults()==RadioAccessStatus::Allowed){
                auto change=radio.SetStateAsync(state==RadioState::On?RadioState::Off:RadioState::On);
                if(!LiteWaitAsync(change,2000)||change.GetResults()!=RadioAccessStatus::Allowed)data.status=L"Изменение заблокировано Windows";
                else data.status=L"Запрос отправлен";
            } else data.status=L"Нет разрешения Windows";
            state=radio.State();
        }
        const int current=state==RadioState::On?1:state==RadioState::Off?0:-1;
        if(*dest<0 || current==1)*dest=current;
    }
}
static int LiteReadDnd(){
    auto lib=GetModuleHandleW(L"ntdll.dll");
    auto query=lib?reinterpret_cast<PFN_NtQueryWnfStateData>(GetProcAddress(lib,"NtQueryWnfStateData")):nullptr;
    if(!query)return -1;
    ULONG stamp=0,size=sizeof(int);int value=0;const ULONG64 key=kWnfQuietHoursActiveProfileChanged;
    return query(&key,nullptr,nullptr,&stamp,&value,&size)==0&&size==sizeof(value)?(value!=0?1:0):-1;
}
static bool LiteNotificationCenter(HWND hwnd){
    if(!IsWindow(hwnd))return false;
    DWORD pid=0;GetWindowThreadProcessId(hwnd,&pid);
    std::wstring path;if(!ProcessImageNameForPid(pid,&path))return false;
    const auto exe=ToLowerCopy(BaseNameFromPath(path));
    if(exe!=L"shellexperiencehost.exe"&&exe!=L"shellhost.exe"&&exe!=L"explorer.exe")return false;
    wchar_t cls[128]{};GetClassNameW(hwnd,cls,ARRAYSIZE(cls));
    const std::wstring c=cls;
    return c==L"Windows.UI.Core.CoreWindow"||c==L"Xaml_WindowedPopupClass"||
           c==L"NotificationCenterWindow"||c==L"ControlCenterWindow";
}
static void LiteToggleDnd(LiteUtilitySnapshot& data){
    // Use the actual Windows notification control. Never write WNF or registry values.
    data.status=L"Не найден переключатель Windows";
    for(int key:{VK_LWIN,VK_RWIN,VK_SHIFT,VK_CONTROL,VK_MENU})if(GetAsyncKeyState(key)&0x8000)return;
    const HWND before=GetForegroundWindow();
    if(!LiteNotificationCenter(before)){
        INPUT keys[4]{};
        const WORD vk[]={VK_LWIN,'N','N',VK_LWIN};
        for(int i=0;i<4;++i){keys[i].type=INPUT_KEYBOARD;keys[i].ki.wVk=vk[i];keys[i].ki.dwFlags=i>=2?KEYEVENTF_KEYUP:0;}
        if(SendInput(4,keys,sizeof(INPUT))!=4)return;
    }
    HWND hwnd=nullptr;
    for(int i=0;i<20;++i){
        if(WaitForSingleObject(g_stopEvent,50)!=WAIT_TIMEOUT)return;
        hwnd=GetForegroundWindow();if(LiteNotificationCenter(hwnd))break;
    }
    if(!LiteNotificationCenter(hwnd))return;
    struct ClosePane{
        HWND hwnd,before;
        ~ClosePane(){
            if(hwnd==before||GetForegroundWindow()!=hwnd||WaitForSingleObject(g_stopEvent,0)!=WAIT_TIMEOUT)return;
            INPUT esc[2]{};for(int i=0;i<2;++i){esc[i].type=INPUT_KEYBOARD;esc[i].ki.wVk=VK_ESCAPE;esc[i].ki.dwFlags=i?KEYEVENTF_KEYUP:0;}
            SendInput(2,esc,sizeof(INPUT));
        }
    } closePane{hwnd,before};
    if(WaitForSingleObject(g_stopEvent,180)!=WAIT_TIMEOUT)return;
    ComPtr<IUIAutomation2> automation;
    if(FAILED(CoCreateInstance(__uuidof(CUIAutomation8),nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&automation))))return;
    automation->put_ConnectionTimeout(400);automation->put_TransactionTimeout(500);
    ComPtr<IUIAutomationElement> root;
    if(FAILED(automation->ElementFromHandle(hwnd,&root)))return;
    struct Name{const wchar_t* text;int expected;};
    const Name names[]={{L"Do not disturb",-1},{L"Не беспокоить",-1},
        {L"Turn on do not disturb",0},{L"Turn off do not disturb",1},
        {L"Включить режим «Не беспокоить»",0},{L"Выключить режим «Не беспокоить»",1},
        {L"Включить режим \"Не беспокоить\"",0},{L"Выключить режим \"Не беспокоить\"",1}};
    ComPtr<IUIAutomationElement> chosen;int count=0,expected=-1;
    for(const auto& name:names){
        VARIANT v{};v.vt=VT_BSTR;v.bstrVal=SysAllocString(name.text);
        ComPtr<IUIAutomationCondition> cond;
        HRESULT hr=automation->CreatePropertyCondition(UIA_NamePropertyId,v,&cond);VariantClear(&v);
        if(FAILED(hr))continue;
        ComPtr<IUIAutomationElementArray> found;
        if(FAILED(root->FindAll(TreeScope_Descendants,cond.Get(),&found)))continue;
        int n=0;if(FAILED(found->get_Length(&n)))continue;
        for(int i=0;i<n;++i){
            ComPtr<IUIAutomationElement> el;CONTROLTYPEID type=0;BOOL enabled=FALSE,offscreen=TRUE;
            if(FAILED(found->GetElement(i,&el))||FAILED(el->get_CurrentControlType(&type))||
               (type!=UIA_ButtonControlTypeId&&type!=UIA_CheckBoxControlTypeId)||
               FAILED(el->get_CurrentIsEnabled(&enabled))||!enabled||
               FAILED(el->get_CurrentIsOffscreen(&offscreen))||offscreen)continue;
            ++count;chosen=el;expected=name.expected;
        }
        if(WaitForSingleObject(g_stopEvent,0)!=WAIT_TIMEOUT)return;
    }
    if(count==1&&chosen&&GetForegroundWindow()==hwnd){
        const int prior=LiteReadDnd();bool ok=false;
        ComPtr<IUIAutomationTogglePattern> toggle;
        if(SUCCEEDED(chosen->GetCurrentPatternAs(UIA_TogglePatternId,IID_PPV_ARGS(&toggle)))){
            ToggleState state=ToggleState_Indeterminate;
            if(SUCCEEDED(toggle->get_CurrentToggleState(&state))&&state!=ToggleState_Indeterminate)
                ok=SUCCEEDED(toggle->Toggle());
        }else if(expected>=0&&(prior<0||prior==expected)){
            ComPtr<IUIAutomationInvokePattern> invoke;
            if(SUCCEEDED(chosen->GetCurrentPatternAs(UIA_InvokePatternId,IID_PPV_ARGS(&invoke))))ok=SUCCEEDED(invoke->Invoke());
        }
        if(ok){
            if(WaitForSingleObject(g_stopEvent,180)!=WAIT_TIMEOUT)return;
            data.dnd=LiteReadDnd();
            data.status=data.dnd>=0&&data.dnd!=prior?L"":L"Проверить состояние Windows";
        }
    }
}
static bool LiteSetBrightness(int requested){
    HANDLE lcd=CreateFileW(L"\\\\.\\LCD",GENERIC_READ|GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,OPEN_EXISTING,0,nullptr);
    if(lcd==INVALID_HANDLE_VALUE)return false;
    // DISPLAY_BRIGHTNESS policy: AC=1, DC=2. Query supported levels before setting.
    BYTE supported[256]{};DWORD bytes=0;
    bool ok=DeviceIoControl(lcd,0x230494,nullptr,0,supported,sizeof(supported),&bytes,nullptr)!=FALSE;
    int nearest=-1,error=101;
    if(ok)for(DWORD i=0;i<bytes&&i<sizeof(supported);++i){
        if(supported[i]<=100&&std::abs(static_cast<int>(supported[i])-requested)<error){
            nearest=supported[i];error=std::abs(nearest-requested);
        }
    }
    SYSTEM_POWER_STATUS power{};
    if(nearest>=0&&GetSystemPowerStatus(&power)&&power.ACLineStatus<=1){
        BYTE value[3]={static_cast<BYTE>(power.ACLineStatus?1:2),static_cast<BYTE>(nearest),static_cast<BYTE>(nearest)};
        g_liteBrightnessSuppressUntil.store(GetTickCount64()+1500);
        ok=DeviceIoControl(lcd,0x23049c,value,sizeof(value),nullptr,0,&bytes,nullptr)!=FALSE;
    }else ok=false;
    CloseHandle(lcd);return ok;
}
struct LiteSession { LiteMixerRow row; ComPtr<ISimpleAudioVolume> volume; };
static ComPtr<IAudioSessionEnumerator> LiteSessionEnumerator(){
    ComPtr<IMMDeviceEnumerator> enumerator;ComPtr<IMMDevice> endpoint;ComPtr<IAudioSessionManager2> manager;
    if(FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator),nullptr,CLSCTX_ALL,IID_PPV_ARGS(&enumerator)))||
       FAILED(GetDefaultOutput(enumerator.Get(),&endpoint))||
       FAILED(endpoint->Activate(__uuidof(IAudioSessionManager2),CLSCTX_ALL,nullptr,reinterpret_cast<void**>(manager.GetAddressOf()))))return {};
    ComPtr<IAudioSessionEnumerator> sessions;
    if(FAILED(manager->GetSessionEnumerator(&sessions)))return {};
    return sessions;
}
struct LiteSessionIdentity { std::wstring id; ComPtr<IAudioSessionControl2> detail; };
static LiteSessionIdentity LiteGetSessionIdentity(IAudioSessionControl* control) {
    AudioSessionState state=AudioSessionStateExpired;
    ComPtr<IAudioSessionControl2> detail;
    if(!control||FAILED(control->GetState(&state))||state==AudioSessionStateExpired||
       FAILED(control->QueryInterface(IID_PPV_ARGS(&detail))))return {};
    LPWSTR raw=nullptr;
    const HRESULT hr=detail->GetSessionInstanceIdentifier(&raw);
    std::wstring id=SUCCEEDED(hr)&&raw?raw:L"";
    CoTaskMemFree(raw);
    return {std::move(id),std::move(detail)};
}
static std::vector<LiteSession> LiteReadMixer(const std::vector<LiteMixerRow>& previous){
    std::vector<LiteSession> result;
    const auto sessions=LiteSessionEnumerator();
    int count=0;if(!sessions||FAILED(sessions->GetCount(&count)))return result;
    for(int i=0;i<std::min(count,128);++i){
        ComPtr<IAudioSessionControl> control;
        if(FAILED(sessions->GetSession(i,&control)))continue;
        auto [id,detail]=LiteGetSessionIdentity(control.Get());
        ComPtr<ISimpleAudioVolume> volume;
        if(id.empty()||FAILED(control.As(&volume)))continue;
        DWORD pid=0;detail->GetProcessId(&pid);
        const bool system=detail->IsSystemSoundsSession()==S_OK;
        std::wstring name=system?L"Системные звуки":AppNameFromProcessId(pid);
        if(name.empty()){
            LPWSTR display=nullptr;if(SUCCEEDED(control->GetDisplayName(&display))&&display)name=display;
            if(display)CoTaskMemFree(display);
        }
        if(name.empty())name=L"Аудиосеанс";
        const auto lower=ToLowerCopy(name);
        if(lower==L"chrome"||lower==L"google chrome")name=L"Chrome";
        else if(lower==L"discord")name=L"Discord";
        else if(lower==L"windhawk")name=L"Windhawk";
        else if(lower==L"javaw"||lower==L"java")name=L"Java";
        float level=0;BOOL muted=FALSE;
        if(FAILED(volume->GetMasterVolume(&level))||FAILED(volume->GetMute(&muted)))continue;
        PixelsRef icon;
        if(!system&&pid){
            const auto prior=std::find_if(previous.begin(),previous.end(),[&](const auto& row){
                return row.pid==pid&&row.id==id&&row.name==name;
            });
            icon=prior!=previous.end()?prior->icon:GetCachedProcessIconPixels(pid,32);
        }
        result.push_back({{std::move(id),std::move(name),ClampInt(static_cast<int>(level*100.f+.5f),0,100),muted!=FALSE,pid,std::move(icon)},volume});
    }
    std::sort(result.begin(),result.end(),[](const auto& a,const auto& b){return a.row.name==b.row.name?a.row.id<b.row.id:a.row.name<b.row.name;});
    return result;
}
static ComPtr<ISimpleAudioVolume> LiteFindSessionVolume(const std::wstring& id) {
    if(id.empty())return {};
    const auto sessions=LiteSessionEnumerator();
    int count=0;
    if(!sessions||FAILED(sessions->GetCount(&count)))return {};
    for(int i=0;i<std::min(count,128);++i){
        ComPtr<IAudioSessionControl> control;
        if(FAILED(sessions->GetSession(i,&control))||LiteGetSessionIdentity(control.Get()).id!=id)continue;
        ComPtr<ISimpleAudioVolume> volume;
        if(SUCCEEDED(control.As(&volume)))return volume;
        break;
    }
    return {};
}
static void LiteApplyMixer(const LiteHit& command,LiteUtilitySnapshot& data){
    // Re-resolve the exact session on the current endpoint. Do not query
    // display names, sort or poll unrelated volumes for each drag input.
    const auto volume=LiteFindSessionVolume(command.id);
    if(!volume)return;
    const auto row=std::find_if(data.mixer.begin(),data.mixer.end(),
                                [&](const auto& item){return item.id==command.id;});
    if(command.kind==LiteHitKind::MixerMute){
        BOOL muted=FALSE,confirmed=FALSE;
        if(SUCCEEDED(volume->GetMute(&muted))&&SUCCEEDED(volume->SetMute(!muted,&kLiteVolumeContext))&&
           SUCCEEDED(volume->GetMute(&confirmed))&&row!=data.mixer.end())row->muted=confirmed!=FALSE;
    }else{
        float confirmed=0.f;
        if(SUCCEEDED(volume->SetMasterVolume(Clamp(command.fraction,0.f,1.f),&kLiteVolumeContext))&&
           SUCCEEDED(volume->GetMasterVolume(&confirmed))&&row!=data.mixer.end())
            row->percent=ClampInt(static_cast<int>(confirmed*100.f+.5f),0,100);
    }
}
static void LiteBleBattery(const winrt::Windows::Devices::Bluetooth::BluetoothLEDevice& device,LiteDeviceRow& row){
    using namespace winrt::Windows::Devices::Bluetooth;
    using namespace winrt::Windows::Devices::Bluetooth::GenericAttributeProfile;
    const auto deadline=GetTickCount64()+2200;
    auto op=device.GetGattServicesForUuidAsync(GattServiceUuids::Battery(),BluetoothCacheMode::Cached);
    if(!LiteWaitAsync(op,700))return;
    auto services=op.GetResults();if(services.Status()!=GattCommunicationStatus::Success)return;
    const auto list=services.Services();
    for(const auto& service:list){
        if(GetTickCount64()>=deadline)break;
        auto charsOp=service.GetCharacteristicsForUuidAsync(GattCharacteristicUuids::BatteryLevel(),BluetoothCacheMode::Cached);
        if(!LiteWaitAsync(charsOp,500))continue;
        auto chars=charsOp.GetResults();if(chars.Status()!=GattCommunicationStatus::Success)continue;
        for(const auto& ch:chars.Characteristics()){
            if(GetTickCount64()>=deadline)break;
            int part=-1;
            const auto label=ToLowerCopy(std::wstring(ch.UserDescription().c_str()));
            if(label==L"left"||label==L"left earbud"||label==L"left battery")part=0;
            else if(label==L"right"||label==L"right earbud"||label==L"right battery")part=1;
            else if(label==L"case"||label==L"charging case"||label==L"case battery")part=2;
            if(part<0)for(const auto& fmt:ch.PresentationFormats()){
                if(fmt.Namespace()!=1)continue;
                if(fmt.Description()==0x010d)part=0;
                else if(fmt.Description()==0x010e)part=1;
            }
            if(part<0&&(list.Size()!=1||chars.Characteristics().Size()!=1))continue;
            auto readOp=ch.ReadValueAsync(BluetoothCacheMode::Cached);
            if(!LiteWaitAsync(readOp,500))continue;
            auto value=readOp.GetResults();
            if(value.Status()!=GattCommunicationStatus::Success||value.Value().Length()!=1)continue;
            auto reader=winrt::Windows::Storage::Streams::DataReader::FromBuffer(value.Value());
            const int level=reader.ReadByte();if(level>100)continue;
            if(part>=0)row.parts[part]=level;else row.percent=level;
        }
    }
}
static bool LiteDevicesVisible(){
    return g_liteVisiblePage.load()==static_cast<int>(LitePage::Devices)&&
           WaitForSingleObject(g_stopEvent,0)==WAIT_TIMEOUT;
}
template<class PublishLabels>
static std::vector<LiteDeviceRow> LiteReadDevices(bool& ready,const std::vector<LiteDeviceRow>& previous,
                                                 PublishLabels&& publishLabels){
    using namespace winrt::Windows::Devices::Bluetooth;
    using winrt::Windows::Devices::Enumeration::DeviceInformation;
    struct Pending{winrt::hstring id;int mode;};
    std::vector<LiteDeviceRow> result;
    std::vector<Pending> pending;
    ready=false;
    const auto deadline=GetTickCount64()+3700;
    auto classic=DeviceInformation::FindAllAsync(
        BluetoothDevice::GetDeviceSelectorFromConnectionStatus(BluetoothConnectionStatus::Connected));
    auto le=DeviceInformation::FindAllAsync(
        BluetoothLEDevice::GetDeviceSelectorFromConnectionStatus(BluetoothConnectionStatus::Connected));
    using winrt::Windows::Foundation::AsyncStatus;
    bool processed[2]{false,false};bool anyReady=false;
    const auto nameDeadline=GetTickCount64()+900;
    while(LiteDevicesVisible()&&GetTickCount64()<nameDeadline&&(!processed[0]||!processed[1])){
      bool progressed=false;
      for(int mode=0;mode<2;++mode){
        if(processed[mode])continue;
        auto query=mode==0?classic:le;
        const auto status=query.Status();
        if(status==AsyncStatus::Started)continue;
        processed[mode]=true;progressed=true;
        if(status!=AsyncStatus::Completed)continue;
        anyReady=true;
        for(const auto& info:query.GetResults()){
            if(result.size()>=24||!LiteDevicesVisible())break;
            LiteDeviceRow row;
            row.id=info.Id().c_str();
            const auto prior=std::find_if(previous.begin(),previous.end(),
                                          [&](const auto& d){return !d.nearby&&d.id==row.id;});
            if(prior!=previous.end())row=*prior;
            row.name=info.Name().c_str();if(row.name.empty())row.name=L"Bluetooth";
            const auto lower=ToLowerCopy(row.name);
            row.headphone=lower.find(L"airpods")!=lower.npos||lower.find(L"buds")!=lower.npos||lower.find(L"headphone")!=lower.npos;
            result.push_back(std::move(row));
            pending.push_back({info.Id(),mode});
        }
        // Publish discovered names immediately, but do not claim an empty result until both providers finish.
        publishLabels(result,processed[0]&&processed[1]&&anyReady);
      }
      if(!progressed&&WaitForSingleObject(g_stopEvent,15)!=WAIT_TIMEOUT)break;
    }
    if(!processed[0]&&classic.Status()==AsyncStatus::Started)classic.Cancel();
    if(!processed[1]&&le.Status()==AsyncStatus::Started)le.Cancel();
    ready=anyReady;
    if(!LiteDevicesVisible()||!ready)return result;
    std::unordered_map<uint64_t,size_t> addresses;
    std::vector<bool> duplicate(result.size(),false);
    for(size_t i=0;i<pending.size()&&LiteDevicesVisible()&&GetTickCount64()<deadline;++i){
        auto& row=result[i];const auto& device=pending[i];
        uint64_t address=0;
        LiteDeviceRow battery;
        try{
            if(device.mode==0){
                auto op=BluetoothDevice::FromIdAsync(device.id);
                if(LiteWaitAsync(op,500)){auto d=op.GetResults();if(d){address=d.BluetoothAddress();battery.percent=TryReadClassicBluetoothBatteryPercent(address,false);}}
            }else{
                auto op=BluetoothLEDevice::FromIdAsync(device.id);
                if(LiteWaitAsync(op,500)){auto d=op.GetResults();if(d){address=d.BluetoothAddress();if(LiteDevicesVisible())LiteBleBattery(d,battery);}}
            }
        }catch(...){}
        if(battery.percent>=0)row.percent=battery.percent;
        for(size_t j=0;j<row.parts.size();++j)if(battery.parts[j]>=0)row.parts[j]=battery.parts[j];
        if(address){
            const auto [it,inserted]=addresses.emplace(address,i);
            if(!inserted){
                auto& original=result[it->second];
                if(row.percent>=0&&original.percent<0)original.percent=row.percent;
                for(size_t j=0;j<row.parts.size();++j)if(row.parts[j]>=0)original.parts[j]=row.parts[j];
                duplicate[i]=true;
            }
        }
        std::vector<LiteDeviceRow> visible;
        for(size_t j=0;j<result.size();++j)if(!duplicate[j])visible.push_back(result[j]);
        if(LiteDevicesVisible())publishLabels(visible,ready);
    }
    size_t i=0;
    result.erase(std::remove_if(result.begin(),result.end(),[&](const auto&){return duplicate[i++];}),result.end());
    return result;
}
static bool LiteParseAirPods(const uint8_t* b,size_t n,LiteDeviceRow& out){
    if(n!=27||b[0]!=0x07||b[1]!=0x19||b[2]!=0x01||b[4]!=0x20)return false;
    const wchar_t* model=nullptr;
    switch(b[3]){
        case 0x02:model=L"AirPods";break;case 0x0f:model=L"AirPods 2";break;
        case 0x13:model=L"AirPods 3";break;case 0x0e:model=L"AirPods Pro";break;
        case 0x14:model=L"AirPods Pro 2";break;default:return false;
    }
    auto level=[](unsigned x){return x<=10?static_cast<int>(x)*10:-1;};
    const bool flip=(b[5]&0x20)!=0;
    const int high=level(b[6]>>4),low=level(b[6]&15);
    out={};out.name=std::wstring(model)+L" · рядом";out.headphone=true;out.nearby=true;
    out.parts={flip?low:high,flip?high:low,level(b[7]&15)};
    const unsigned flags=b[7]>>4;
    out.charging=(flags&4)|(flip?flags&3:((flags&1)<<1)|((flags&2)>>1));
    return out.parts[0]>=0||out.parts[1]>=0||out.parts[2]>=0;
}
class LiteAirPodsScan {
    using Watcher=winrt::Windows::Devices::Bluetooth::Advertisement::BluetoothLEAdvertisementWatcher;
    struct Cache{std::mutex mutex;LiteDeviceRow row;ULONGLONG at=0;int rssi=-127;};
    std::shared_ptr<Cache> cache=std::make_shared<Cache>();
    Watcher watcher{nullptr};winrt::event_token token{};
    ULONGLONG scanStarted=0;
public:
    void Start(){
        if(watcher)return;
        try{
            watcher=Watcher();
            auto local=cache;
            token=watcher.Received([local](const auto&,const auto& args){
                try{
                    for(const auto& m:args.Advertisement().ManufacturerData()){
                        if(m.CompanyId()!=0x004c||m.Data().Length()!=27)continue;
                        auto reader=winrt::Windows::Storage::Streams::DataReader::FromBuffer(m.Data());
                        uint8_t bytes[27];for(auto& byte:bytes)byte=reader.ReadByte();
                        LiteDeviceRow row;if(!LiteParseAirPods(bytes,sizeof(bytes),row))continue;
                        const auto now=GetTickCount64();const int rssi=args.RawSignalStrengthInDBm();
                        std::lock_guard lock(local->mutex);
                        if(local->at&&now-local->at<3000&&rssi<local->rssi-8)continue;
                        local->row=std::move(row);local->at=now;local->rssi=rssi;
                    }
                }catch(...){}
            });
            watcher.ScanningMode(winrt::Windows::Devices::Bluetooth::Advertisement::BluetoothLEScanningMode::Passive);
            watcher.Start();scanStarted=GetTickCount64();
        }catch(...){Stop();}
    }
    void Stop(){
        if(watcher){try{watcher.Received(token);}catch(...){}try{watcher.Stop();}catch(...){}watcher=nullptr;}
        // Preserve only a recent advertisement snapshot, not the watcher or old callbacks.
        auto fresh=std::make_shared<Cache>();
        {std::lock_guard lock(cache->mutex);
         if(cache->at&&GetTickCount64()-cache->at<=30000){fresh->row=cache->row;fresh->at=cache->at;fresh->rssi=cache->rssi;}}
        cache=std::move(fresh);scanStarted=0;
    }
    bool Warming(){std::lock_guard lock(cache->mutex);const auto now=GetTickCount64();return scanStarted&&now-scanStarted<3000&&(!cache->at||now-cache->at>30000);}
    void Merge(std::vector<LiteDeviceRow>& rows){
        rows.erase(std::remove_if(rows.begin(),rows.end(),[](const auto& d){return d.nearby;}),rows.end());
        std::lock_guard lock(cache->mutex);
        if(cache->at&&GetTickCount64()-cache->at<=30000)rows.insert(rows.begin(),cache->row);
    }
    ~LiteAirPodsScan(){if(watcher){try{watcher.Received(token);}catch(...){}try{watcher.Stop();}catch(...){}}}
};
static DWORD WINAPI LiteUtilityWorker(void*){
    try{
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
        LiteUtilitySnapshot data;int prev=-2;double next=0.;
        LiteAirPodsScan airpods;
        ULONGLONG lastDeviceDetails=0;
        auto PublishLiteDevices=[&](const std::vector<LiteDeviceRow>& rows,bool ready,bool refreshing){
            auto visible=rows;
            airpods.Merge(visible);
            refreshing=refreshing||airpods.Warming();
            std::lock_guard lock(g_liteUtilityMutex);
            if(g_liteUtility.devices==visible&&g_liteUtility.laptop==data.laptop&&
               g_liteUtility.devicesReady==ready&&g_liteUtility.devicesRefreshing==refreshing)return;
            g_liteUtility.devices=std::move(visible);
            g_liteUtility.devicesReady=ready;
            g_liteUtility.devicesRefreshing=refreshing;
            g_liteUtility.laptop=data.laptop;
            g_layoutDirty=true;
        };
        HANDLE events[]={g_stopEvent,g_liteUtilityWake};
        while(true){
            const DWORD wait=WaitForMultipleObjects(2,events,FALSE,
                g_liteVisiblePage.load()>=static_cast<int>(LitePage::Controls)?1000:INFINITE);
            if(wait==WAIT_OBJECT_0||wait==WAIT_FAILED)break;
            const int page=g_liteVisiblePage.load();const double now=NowSeconds();
            std::deque<LiteHit> commands;
            {std::lock_guard lock(g_liteUtilityMutex);commands.swap(g_liteCommands);}
            bool publish=false;
            for(const auto& cmd:commands){
                if(WaitForSingleObject(g_stopEvent,0)!=WAIT_TIMEOUT)break;
                try{
                    const bool mixerCommand=cmd.kind==LiteHitKind::MixerLevel||cmd.kind==LiteHitKind::MixerMute;
                    if(cmd.kind==LiteHitKind::Wifi||cmd.kind==LiteHitKind::Bluetooth)LiteReadRadios(data,&cmd);
                    else if(cmd.kind==LiteHitKind::Dnd)LiteToggleDnd(data);
                    else if(cmd.kind==LiteHitKind::Brightness){
                        const int requested=ClampInt(static_cast<int>(std::lround(cmd.fraction*100.f)),0,100);
                        if(data.brightness>=0 && data.brightness!=requested){
                            if(!LiteSetBrightness(requested))data.status=L"Яркость недоступна";
                            else if(data.status==L"Яркость недоступна")data.status.clear();
                        }
                    }else if(mixerCommand)LiteApplyMixer(cmd,data);
                    if (!mixerCommand) next = 0;
                    publish=true;
                }catch(...){data.status=L"Действие недоступно";publish=true;}
            }
            if(page!=prev){
                if(prev==static_cast<int>(LitePage::Devices))airpods.Stop();
                if(page==static_cast<int>(LitePage::Devices))airpods.Start();
                prev=page;next=0.;data.status.clear();
            }
            if(now>=next && page>=static_cast<int>(LitePage::Controls)){
                try{
                    if(page==static_cast<int>(LitePage::Controls)){
                        LiteReadRadios(data,nullptr);SYSTEM_POWER_STATUS power{};
                        data.brightness=GetSystemPowerStatus(&power)?ReadPanelBrightness(power.ACLineStatus!=0):-1;
                        data.dnd=LiteReadDnd();
                        next=NowSeconds()+2.0;
                    }else if(page==static_cast<int>(LitePage::Mixer)){
                        auto previous=std::move(data.mixer);
                        data.mixer.clear();data.mixerReady=true;
                        data.mixer.push_back({L"$master",L"Windows",0,false});
                        for(auto& session:LiteReadMixer(previous))data.mixer.push_back(std::move(session.row));
                        next=NowSeconds()+.65;
                    }else{
                        SYSTEM_POWER_STATUS power{};
                        data.laptop=GetSystemPowerStatus(&power)&&power.BatteryLifePercent<=100?power.BatteryLifePercent:-1;
                        const bool freshCache=lastDeviceDetails&&GetTickCount64()-lastDeviceDetails<45000;
                        if(!freshCache)for(auto& row:data.devices){row.percent=-1;row.parts.fill(-1);}
                        PublishLiteDevices(data.devices,data.devicesReady,true);
                        bool ready=false;
                        auto updated=LiteReadDevices(ready,data.devices,[&](const auto& rows,bool available){
                            PublishLiteDevices(rows,available,true);
                        });
                        if(LiteDevicesVisible()){
                            if(ready){data.devices=std::move(updated);lastDeviceDetails=GetTickCount64();}
                            data.devicesReady=ready||data.devicesReady;
                            PublishLiteDevices(data.devices,data.devicesReady,false);
                        }
                        next=NowSeconds()+15.;
                    }
                    publish=true;
                }catch(...){next=NowSeconds()+3.;publish=true;}
            }
            if(page==static_cast<int>(LitePage::Devices)){
                if(LiteDevicesVisible())PublishLiteDevices(data.devices,data.devicesReady,false);
            }else if(publish){
                std::lock_guard lock(g_liteUtilityMutex);
                auto devices=std::move(g_liteUtility.devices);
                const bool ready=g_liteUtility.devicesReady;
                const auto laptop=g_liteUtility.laptop;
                g_liteUtility=data;
                g_liteUtility.devices=std::move(devices);
                g_liteUtility.devicesReady=ready;
                g_liteUtility.laptop=laptop;
                g_layoutDirty=true;
            }
        }
        airpods.Stop();
        winrt::uninit_apartment();
    }catch(...){
        Wh_Log(L"Lite utility worker unavailable.");
        std::lock_guard lock(g_liteUtilityMutex);
        g_liteUtility.status=L"Служба недоступна";
        g_liteUtility.devicesReady=true;
        g_liteUtility.mixerReady=true;
        g_layoutDirty=true;
    }
    return 0;
}

void ToggleEndpointMute() {
    ComPtr<IMMDeviceEnumerator> enumerator;
    ComPtr<IMMDevice> device;
    ComPtr<IAudioEndpointVolume> volume;

    HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                  CLSCTX_ALL, IID_PPV_ARGS(&enumerator));
    if (SUCCEEDED(hr)) {
        hr = GetDefaultOutput(enumerator.Get(), &device);
    }
    if (SUCCEEDED(hr)) {
        hr = device->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr,
                              reinterpret_cast<void**>(volume.GetAddressOf()));
    }
    if (SUCCEEDED(hr)) {
        BOOL muted = FALSE;
        volume->GetMute(&muted);
        volume->SetMute(!muted, nullptr);
        std::lock_guard lock(g_stateMutex);
        g_state.muted = !muted;
    }
}

// Change only the default recording endpoint. Windows retains its mute state.
void ToggleMicMute(bool quiet = false) {
    ComPtr<IMMDeviceEnumerator> enumerator;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                IID_PPV_ARGS(&enumerator)))) {
        return;
    }
    UINT changed = 0;
    bool target = true;
    {
        ComPtr<IMMDevice> device;
        ComPtr<IAudioEndpointVolume> volume;
        BOOL muted = FALSE;
        if (SUCCEEDED(enumerator->GetDefaultAudioEndpoint(eCapture, eConsole, &device)) &&
            SUCCEEDED(device->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr,
                                       reinterpret_cast<void**>(volume.GetAddressOf()))) &&
            SUCCEEDED(volume->GetMute(&muted))) {
            target = !muted;
            if (SUCCEEDED(volume->SetMute(target, quiet?&kLiteMicContext:nullptr))) ++changed;
        }
    }

    {
        std::lock_guard lock(g_stateMutex);
        if (changed > 0) g_state.micMute.muted = target;
        g_state.micMute.missing = changed == 0;
        g_state.micMute.active = !quiet || changed == 0;
        g_state.micMute.expiresAt = NowSeconds() + (changed == 0 ? 2.2 : 1.8);
    }
    if (changed == 0) {
        Wh_Log(L"Mic mute: no active microphone found.");
    }
    g_layoutDirty = true;
    if (!quiet || changed == 0) TriggerNudge();
}

// Shared by the scrubber's live drag updates and its on-release commit.
void SeekMediaToTicks(int64_t targetTicks) {
    std::thread([targetTicks]() {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
        try {
            using Manager = winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionManager;
            auto manager = Manager::RequestAsync().get();
            if (manager) {
                auto sessions = manager.GetSessions();
                std::wstring currentAumid;
                {
                    std::lock_guard lock(g_stateMutex);
                    currentAumid = g_state.media.sourceAppUserModelId;
                }
                winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSession session = nullptr;
                for (auto const& s : sessions) {
                    if (s.SourceAppUserModelId().c_str() == currentAumid) {
                        session = s;
                        break;
                    }
                }
                if (!session) session = manager.GetCurrentSession();

                if (session) {
                    session.TryChangePlaybackPositionAsync(targetTicks).get();
                }
            }
        } catch (...) {}
    }).detach();
}

// A command must target the media the user actually clicked. Never send a global
// media key to some other player when the selected session disappeared or refuses it.
void SendMediaTransportCommand(int cmd) {
    std::wstring source;
    MediaSiteKey key;
    {
        std::lock_guard lock(g_stateMutex);
        if(!g_state.media.available||
           (cmd==0&&!g_state.media.previousEnabled)||(cmd==2&&!g_state.media.nextEnabled))return;
        source=g_state.media.sourceAppUserModelId;
        key={g_state.media.title,g_state.media.artist,g_state.media.albumTitle};
    }
    if(source.empty()||cmd<0||cmd>2)return;
    std::thread([cmd,source=std::move(source),key=std::move(key)]() {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
        try {
            using Manager=winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionManager;
            auto manager=Manager::RequestAsync().get();if(!manager)return;
            std::vector<PulseMediaSession> candidates;
            for(const auto& live:manager.GetSessions())if(std::wstring_view(live.SourceAppUserModelId().c_str())==source)
                candidates.push_back(live);
            PulseMediaSession session{nullptr};
            // A browser can expose several sessions under one app identifier.
            // Match the exact track if source identity alone cannot disambiguate them.
            if(candidates.size()==1)session=candidates.front();
            else if(key.Usable())for(const auto& live:candidates){
                const auto props=live.TryGetMediaPropertiesAsync().get();
                if(MediaSiteKey{props.Title().c_str(),props.Artist().c_str(),props.AlbumTitle().c_str()}!=key)continue;
                if(session)return;session=live;
            }
            if(!session)return;
            const auto playback=session.GetPlaybackInfo();
            if(!playback)return;
            const auto controls=playback.Controls();if(!controls)return;
            if((cmd==0&&!controls.IsPreviousEnabled())||(cmd==2&&!controls.IsNextEnabled())||
               (cmd==1&&!controls.IsPlayPauseToggleEnabled()))return;
            bool success=false;
            if(cmd==0)success=session.TrySkipPreviousAsync().get();
            else if(cmd==1)success=session.TryTogglePlayPauseAsync().get();
            else success=session.TrySkipNextAsync().get();
            if(success&&g_mediaRefreshEvent)SetEvent(g_mediaRefreshEvent);
            if(!success)Wh_Log(L"Media transport command %d was refused by the selected session.",cmd);
        }catch(...){/* Selected session disappeared. Never command another player. */}
    }).detach();
}

void OpenRelevantApp() {
    MediaFocusRequest request;
    {
        std::lock_guard lock(g_stateMutex);
        if(!g_state.media.available)return;
        request={g_state.media.sourceAppUserModelId,g_state.media.title,g_state.media.sourceName,GetTickCount64(),g_state.media.playing&&g_state.media.sourceSessionUnique};
    }
    if(request.app.empty())return;
    {std::lock_guard lock(g_mediaFocusMutex);g_mediaFocusRequest=std::move(request);}
    if(g_mediaRefreshEvent)SetEvent(g_mediaRefreshEvent);
}

void DismissTransientState() {
    std::lock_guard lock(g_stateMutex);
    g_state.volume.active = false;
    g_state.brightness.active = false;
    g_state.capsLock.active = false;
    g_state.device.active = false;
    g_state.battery.active = false;
}

// ── Media source menu (right-click submenu and the dock's "+N" list) ─────────
static constexpr UINT kMediaSourceMenuIdBase = 100;  // 100 = Auto, 101.. = sources

// Shape style submenu: +0 = iPhone pill, +1 = Windows 11 flyout, +2 = macOS notch.
static constexpr UINT kShapeMenuIdBase = 50;

static constexpr UINT kClockCharacterBase = 90;
static constexpr const wchar_t* kClockCharacters[] = {
    L"Небесный кот", L"Планета Аврора", L"Космонавт", L"Чёрная дыра"
};
static constexpr int kClockCharacterCount = static_cast<int>(std::size(kClockCharacters));
// Persist stable IDs separately from menu positions. Retired choices 1 and 2
// both open Aurora Planet. Existing astronaut and black hole selections stay put.
constexpr int kClockCharacterIds[] = {0, 5, 3, 4};
static_assert(std::size(kClockCharacterIds) == kClockCharacterCount);
constexpr int ClockCharacterIndex(int id) {
    if (id == 1 || id == 2) return 1;
    for (int i = 0; i < kClockCharacterCount; ++i)
        if (kClockCharacterIds[i] == id) return i;
    return 0;
}
static_assert(kClockCharacterBase + kClockCharacterCount <= kMediaSourceMenuIdBase);
std::atomic<int> g_clockCharacter{0};
constexpr UINT kClockMotionCommand = 95;
static_assert(kClockCharacterBase + kClockCharacterCount <= kClockMotionCommand);
std::atomic<bool> g_clockMotion{true};
std::atomic<bool> g_previewClockMotion{false};

// The render thread samples a brief reaction at the actual local minute boundary.
// Only a visible expanded clock requests additional frames.
struct ClockReaction {
    float progress = 1.f;
    bool hourly = false;
    bool preview = false;

    static ClockReaction Sample(const SYSTEMTIME& local, double previewAge) {
        const bool hourly = local.wMinute == 0;
        const int elapsed = 1000 * local.wSecond + local.wMilliseconds;
        const int duration = hourly ? 2200 : 1050;
        if (elapsed < duration) return {float(elapsed) / duration, hourly, false};
        if (previewAge >= 0 && previewAge < 1.05)
            return {float(previewAge / 1.05), false, true};
        return {};
    }
};
ClockReaction g_clockReaction;


// Right-click nudge for the profile that is active right now (Bluetooth or speakers).
// Stored separately from the Mod Settings value; effective offset = setting + nudge.
// Deliberately does not call LoadSettings(), which also resets the pinned state.


struct MediaSourceMenuItem {
    std::wstring aumid;
    std::wstring name;
};

// Ticks: "Auto" = automatic mode, an app = the one currently being controlled.
std::vector<MediaSourceMenuItem> AppendMediaSourceItems(HMENU menu) {
    std::vector<MediaSourceMenuItem> items;
    std::wstring active;
    {
        std::lock_guard lock(g_stateMutex);
        active = g_state.media.sourceAppUserModelId;
        for (const MediaSourceInfo& source : g_state.mediaSources) {
            std::wstring label=source.name;
            const auto peers=std::count_if(g_state.mediaSources.begin(),g_state.mediaSources.end(),
                                           [&](const auto& peer){return peer.name==source.name;});
            if(peers>1){
                size_t ordinal=1;
                for(const auto& peer:g_state.mediaSources){
                    if(peer.aumid==source.aumid)break;
                    if(peer.name==source.name)++ordinal;
                }
                label+=L" · "+std::to_wstring(ordinal);
            }
            if(source.aumid==active&&!g_state.media.sourceName.empty()&&g_state.media.sourceName!=source.name)
                label=g_state.media.sourceName+(peers>1?L" · "+label:std::wstring{});
            items.push_back(MediaSourceMenuItem{source.aumid,std::move(label)});
        }
    }

    const bool autoMode = GetPreferredMediaSource().empty();
    AppendMenuW(menu, MF_STRING | (autoMode ? MF_CHECKED : 0), kMediaSourceMenuIdBase, L"Авто");
    if (!items.empty()) {
        AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    }
    for (size_t i = 0; i < items.size(); ++i) {
        AppendMenuW(menu, MF_STRING | (items[i].aumid == active ? MF_CHECKED : 0),
                    kMediaSourceMenuIdBase + 1 + static_cast<UINT>(i), items[i].name.c_str());
    }
    return items;
}

void ApplyMediaSourceMenuCommand(UINT cmd, const std::vector<MediaSourceMenuItem>& items) {
    if (cmd < kMediaSourceMenuIdBase) return;
    if (cmd == kMediaSourceMenuIdBase) {
        LockMediaSource(L"");
        return;
    }
    const size_t index = cmd - kMediaSourceMenuIdBase - 1;
    if (index < items.size()) {
        LockMediaSource(items[index].aumid);
    }
}

static UINT ChooseLitePopup(HWND owner, HMENU menu, POINT anchor);
void ShowMediaSourcePopup(HWND hwnd, POINT screenPoint) {
    HMENU menu = CreatePopupMenu();
    const std::vector<MediaSourceMenuItem> items = AppendMediaSourceItems(menu);
    const UINT cmd = ChooseLitePopup(hwnd, menu, screenPoint);
    DestroyMenu(menu);
    PostMessageW(hwnd, WM_NULL, 0, 0);
    DwmBackdrop::EnsureBehind(hwnd);
    g_layoutDirty = true;
    ApplyMediaSourceMenuCommand(cmd, items);
}

// Lite menu: native popup interaction with locally owner-drawn graphite rows.
// Menu handles are only a data model here. The visible window is our own
// borderless popup; no TrackPopupMenu or native theme/frame is involved.
enum class LiteMenuGroup : ULONG_PTR { None, Music, Theme, Tabs, Timer };
constexpr UINT kLiteOpacityCommand=87;
// Borrowed from the last successful draw; the popup and renderer share the window thread.
struct LiteOpacitySurface { HWND owner=nullptr; HDC pixels=nullptr; SIZE size{}; };
static LiteOpacitySurface g_liteOpacitySurface;
static bool PreviewLiteOpacity(HWND owner,int percent){
    auto surface=g_liteOpacitySurface;
    if(!owner||surface.owner!=owner||!surface.pixels||!IsWindowVisible(owner))return false;
    POINT source{};
    BLENDFUNCTION blend{AC_SRC_OVER,0,static_cast<BYTE>(MulDiv(ClampInt(percent,40,100),255,100)),AC_SRC_ALPHA};
    return UpdateLayeredWindow(owner,nullptr,nullptr,&surface.size,surface.pixels,&source,0,&blend,ULW_ALPHA)!=FALSE;
}
static void AppendLiteMenuGroup(HMENU menu,HMENU child,const wchar_t* label,LiteMenuGroup group){
    MENUITEMINFOW info{};
    info.cbSize=sizeof(info);
    info.fMask=MIIM_SUBMENU|MIIM_STRING|MIIM_DATA;
    info.hSubMenu=child;
    info.dwTypeData=const_cast<wchar_t*>(label);
    info.dwItemData=static_cast<ULONG_PTR>(group);
    if(!InsertMenuItemW(menu,GetMenuItemCount(menu),TRUE,&info))DestroyMenu(child);
}
struct LitePopupRow {
    std::wstring label;
    UINT command = 0;
    HMENU child = nullptr;
    bool separator = false, checked = false, disabled = false, back = false;
    LiteMenuGroup group = LiteMenuGroup::None;
};
struct LitePopup {
    HWND window = nullptr, opacityOwner = nullptr;
    HMENU root = nullptr;
    bool opacityDragging = false;
    int opacitySaved = 100, opacityValue = 100;
    std::vector<HMENU> pages;
    std::vector<LitePopupRow> rows;
    HFONT font = nullptr, glyphFont = nullptr;
    int dpi = 96, selected = -1;
    UINT result = 0;
    bool finished = false;
    bool dark = true;
    POINT anchor{};
    int px(int v) const { return MulDiv(v, dpi, 96); }
    int height(const LitePopupRow& row) const { return px(row.separator ? 7 : 29); }
    bool usable(int i) const {
        return i >= 0 && i < static_cast<int>(rows.size()) && !rows[i].separator && !rows[i].disabled;
    }
    void Layout() {
        rows.clear();
        if (pages.size() > 1) rows.push_back({L"Назад", 0, nullptr, false, false, false, true});
        HMENU page = pages.back();
        for (int i = 0; i < GetMenuItemCount(page); ++i) {
            MENUITEMINFOW info{}; info.cbSize = sizeof(info);
            info.fMask = MIIM_FTYPE | MIIM_STATE | MIIM_ID | MIIM_SUBMENU | MIIM_STRING | MIIM_DATA;
            if (!GetMenuItemInfoW(page, i, TRUE, &info)) continue;
            std::vector<wchar_t> text(static_cast<size_t>(info.cch) + 1, 0);
            info.dwTypeData = text.data(); info.cch = static_cast<UINT>(text.size());
            if (!GetMenuItemInfoW(page, i, TRUE, &info)) continue;
            rows.push_back({text.data(), info.wID, info.hSubMenu, (info.fType & MFT_SEPARATOR) != 0,
                            (info.fState & MFS_CHECKED) != 0, (info.fState & (MFS_DISABLED | MFS_GRAYED)) != 0, false, static_cast<LiteMenuGroup>(info.dwItemData)});
        }
        selected = -1;
        int h = px(16);
        for (const auto& row : rows) h += height(row);
        const int w = px(282);
        MONITORINFO mi{}; mi.cbSize = sizeof(mi);
        GetMonitorInfoW(MonitorFromPoint(anchor, MONITOR_DEFAULTTONEAREST), &mi);
        const RECT r = mi.rcWork;
        const int x = std::clamp<int>(anchor.x, r.left, std::max<int>(r.left, r.right - w));
        const int y = std::clamp<int>(anchor.y, r.top, std::max<int>(r.top, r.bottom - h));
        SetWindowPos(window, HWND_TOPMOST, x, y, w, h, SWP_NOACTIVATE);
        if (HRGN region = CreateRoundRectRgn(0, 0, w+1, h+1, px(18), px(18))) {
            if (!SetWindowRgn(window, region, TRUE)) DeleteObject(region);
        }
        InvalidateRect(window, nullptr, FALSE);
    }
    int Hit(int y) const {
        int top = px(8);
        for (int i = 0; i < static_cast<int>(rows.size()); ++i) {
            int bottom = top + height(rows[i]);
            if (y >= top && y < bottom) return usable(i) ? i : -1;
            top = bottom;
        }
        return -1;
    }
    int OpacityStart() const{return px(163);}
    int OpacityEnd(int right) const{return std::max(OpacityStart()+1,right-px(15));}
    bool OpacityRow(int i) const{return usable(i)&&rows[i].command==kLiteOpacityCommand;}
    void SetOpacityDraft(int value) {
        value=ClampInt(value,40,100);
        if(value==opacityValue)return;
        opacityValue=value;
        PreviewLiteOpacity(opacityOwner,value);
        InvalidateRect(window,nullptr,FALSE);
    }
    void UpdateOpacityAt(int x){
        RECT r{};GetClientRect(window,&r);
        const int lo=OpacityStart(),hi=OpacityEnd(r.right);
        SetOpacityDraft(40+MulDiv(ClampInt(x,lo,hi)-lo,60,hi-lo));
    }
    void FinishOpacity(bool commit){
        opacityDragging=false;
        if(GetCapture()==window)ReleaseCapture();
        if(commit&&opacityValue!=opacitySaved){
            if(Wh_SetIntValue(L"PillOpacityOverride",opacityValue)){
                opacitySaved=opacityValue;
                g_pillOpacityOverride.store(opacityValue);
                // No expensive full settings reload and no setting writes during the drag.
                std::lock_guard lock(g_settingsMutex);
                g_settings.pillOpacity=opacityValue/100.f;
                g_settings.graphiteAutoOpacity=false;
                g_publishedSettings=std::make_shared<const Settings>(g_settings);
                g_layoutDirty=true;
                return;
            }
        }
        SetOpacityDraft(opacitySaved);
    }
    void Choose(int i) {
        if (!usable(i)) return;
        const auto row = rows[i];
        if (row.back) { pages.pop_back(); Layout(); }
        else if (row.child) { pages.push_back(row.child); Layout(); }
        else {
            if(row.command==kLiteOpacityCommand)return;
            result = row.command; finished = true;
        }
    }
    void DrawMenuGlyph(HDC dc,wchar_t glyph,RECT box,COLORREF color){
        if(!glyphFont||!glyph)return;
        const auto old=SelectObject(dc,glyphFont);
        if(!old||old==HGDI_ERROR)return;
        SetTextColor(dc,color);
        DrawTextW(dc,&glyph,1,&box,DT_CENTER|DT_VCENTER|DT_SINGLELINE|DT_NOPREFIX);
        SelectObject(dc,old);
    }
    static wchar_t RowGlyph(const LitePopupRow& row){
        if(row.back)return L'\uE72B';
        if(row.group==LiteMenuGroup::Music)return L'\uE8D6';
        if(row.group==LiteMenuGroup::Theme)return L'\uE790';
        if(row.group==LiteMenuGroup::Tabs)return L'\uECAA';
        if(row.group==LiteMenuGroup::Timer || (row.command>=kPulseTimerFirst&&row.command<=kPulseTimerStop))return L'\uE916';
        switch(row.command){
            case 76:return L'\uE720';
            case 87:return L'\uE790';
            case 81:case 84:return L'\uE713';
            case 88:return L'\uE8D6';
            case 89:return L'\uE9D9';
            case 78:case 85:return L'\uE767';
            case 82:case 86:return L'\uE8CC';
            case 80:return L'\uE9D9';
            case 2:return L'\uE718';
            case 11:return L'\uE8B0';
            case 79:return L'\uE81C';
            case 77:return L'\uE777';
            case 40:return L'\uED1A';
            case 9:return L'\uE713';
            case 1:return L'\uE921';
        }
        if(row.command>=kMediaSourceMenuIdBase)return L'\uE8D6';
        if(row.command>=kThemeMenuIdBase&&row.command<=kThemeMenuIdBase+kCustomThemeIndex)return L'\uE790';
        return 0;
    }
    void PaintRows(HDC dc,RECT client) {
        auto fill = [&](RECT r, COLORREF color) {
            if (HBRUSH b = CreateSolidBrush(color)) { FillRect(dc, &r, b); DeleteObject(b); }
        };
        fill(client, dark ? RGB(29,30,33) : RGB(248,249,250));
        SetBkMode(dc, TRANSPARENT);
        const auto oldFont = font ? SelectObject(dc, font) : nullptr;
        int y = px(8);
        for (int i = 0; i < static_cast<int>(rows.size()); ++i) {
            const auto& row = rows[i]; const int h = height(row);
            if (row.separator) {
                fill(RECT{px(14), y+h/2, client.right-px(14), y+h/2+1},
                     dark ? RGB(59,61,65) : RGB(220,223,227));
            } else {
                if (i == selected) {
                    const auto brush = CreateSolidBrush(dark ? RGB(57,60,65) : RGB(228,232,237));
                    if (brush) {
                        auto ob = SelectObject(dc,brush), op = SelectObject(dc,GetStockObject(NULL_PEN));
                        RoundRect(dc, px(6), y+px(1),client.right-px(6),y+h-px(1),px(9),px(9));
                        SelectObject(dc,op); SelectObject(dc,ob); DeleteObject(brush);
                    }
                }
                const COLORREF secondary=row.disabled?RGB(130,132,137):dark?RGB(187,190,197):RGB(75,81,91);
                DrawMenuGlyph(dc,RowGlyph(row),RECT{px(11),y,px(33),y+h},secondary);
                SetTextColor(dc, row.disabled ? RGB(130,132,137) : (dark ? RGB(239,240,243) : RGB(28,32,38)));
                RECT tr{px(39), y, row.command==87?px(157):client.right-px(30), y+h};
                DrawTextW(dc, row.label.c_str(), -1, &tr, DT_SINGLELINE|DT_VCENTER|DT_NOPREFIX|DT_END_ELLIPSIS);
                if(row.command==87){
                    const int start=OpacityStart(),end=OpacityEnd(client.right),cy=y+h/2;
                    const float f=(opacityValue-40)/60.f;
                    const int thumb=start+static_cast<int>((end-start)*f);
                    fill(RECT{start,cy-px(2),end,cy+px(2)},dark?RGB(73,75,79):RGB(200,204,209));
                    fill(RECT{start,cy-px(2),thumb,cy+px(2)},RGB(218,182,75));
                    HBRUSH b=CreateSolidBrush(dark?RGB(245,245,245):RGB(65,65,68));
                    if(b){auto ob=SelectObject(dc,b),op=SelectObject(dc,GetStockObject(NULL_PEN));Ellipse(dc,thumb-px(4),cy-px(4),thumb+px(4),cy+px(4));SelectObject(dc,op);SelectObject(dc,ob);DeleteObject(b);}
                }
                if (row.child) {
                    RECT rr{client.right-px(25), y, client.right-px(9),y+h};
                    DrawMenuGlyph(dc,L'\uE76C',rr,secondary);
                }
                if (row.checked) {
                    SetTextColor(dc,dark?RGB(130,210,171):RGB(27,128,80));
                    RECT rr{client.right-px(30),y,client.right-px(9),y+h};
                    DrawMenuGlyph(dc,L'\uE73E',rr,dark?RGB(130,210,171):RGB(27,128,80));
                }
            }
            y += h;
        }
        if (oldFont) SelectObject(dc,oldFont);
    }
    void Paint() {
        PAINTSTRUCT ps{}; HDC dc=BeginPaint(window,&ps);
        RECT client{}; GetClientRect(window,&client);
        if(dc)PaintRows(dc,client);
        EndPaint(window,&ps);
    }
    static LRESULT CALLBACK Proc(HWND hwnd, UINT msg, WPARAM w, LPARAM l) {
        if (msg == WM_NCCREATE) {
            auto* p = static_cast<LitePopup*>(reinterpret_cast<CREATESTRUCTW*>(l)->lpCreateParams);
            SetWindowLongPtrW(hwnd,GWLP_USERDATA,reinterpret_cast<LONG_PTR>(p)); p->window=hwnd;
        }
        auto* p = reinterpret_cast<LitePopup*>(GetWindowLongPtrW(hwnd,GWLP_USERDATA));
        if (!p) return DefWindowProcW(hwnd,msg,w,l);
        switch (msg) {
            case WM_PAINT: p->Paint(); return 0;
            case WM_ERASEBKGND: return 1;
            case WM_MOUSEMOVE: {
                if(p->opacityDragging){p->UpdateOpacityAt(GET_X_LPARAM(l));return 0;}
                const int next=p->Hit(GET_Y_LPARAM(l));
                if(next!=p->selected){p->selected=next;InvalidateRect(hwnd,nullptr,FALSE);}
                return 0;
            }
            case WM_LBUTTONDOWN:
                if(p->OpacityRow(p->Hit(GET_Y_LPARAM(l)))&&GET_X_LPARAM(l)>=p->OpacityStart()-p->px(8)){
                    p->opacityDragging=true;
                    SetCapture(hwnd);
                    p->UpdateOpacityAt(GET_X_LPARAM(l));
                }
                return 0;
            case WM_LBUTTONUP:
                if(p->opacityDragging){p->UpdateOpacityAt(GET_X_LPARAM(l));p->FinishOpacity(true);}
                else p->Choose(p->Hit(GET_Y_LPARAM(l)));
                return 0;
            case WM_CAPTURECHANGED:case WM_CANCELMODE:
                if(p->opacityDragging)p->FinishOpacity(false);
                return 0;
            case WM_RBUTTONUP:case WM_CLOSE:
                if(p->opacityDragging)p->FinishOpacity(false);
                p->finished=true;return 0;
            case WM_ACTIVATE:
                if(LOWORD(w)==WA_INACTIVE){
                    if(p->opacityDragging)p->FinishOpacity(false);
                    p->finished=true;
                }
                return 0;
            case WM_KEYDOWN:
                if(w==VK_ESCAPE){
                    if(p->opacityDragging)p->FinishOpacity(false);
                    p->finished=true;return 0;
                }
                if(p->OpacityRow(p->selected)&&(w==VK_LEFT||w==VK_RIGHT)){
                    p->SetOpacityDraft(p->opacityValue+(w==VK_LEFT?-5:5));p->FinishOpacity(true);return 0;
                }
                if(w==VK_RETURN||w==VK_RIGHT){p->Choose(p->selected);return 0;}
                if(w==VK_LEFT&&p->pages.size()>1){p->pages.pop_back();p->Layout();return 0;}
                if(w==VK_UP||w==VK_DOWN){
                    const int n=static_cast<int>(p->rows.size());
                    if(n)for(int j=0;j<n;++j){
                        if(p->selected<0)p->selected=w==VK_UP?n-1:0;
                        else p->selected=(p->selected+n+(w==VK_UP?-1:1))%n;
                        if(p->usable(p->selected))break;
                    }
                    InvalidateRect(hwnd,nullptr,FALSE);return 0;
                }
                break;
        }
        return DefWindowProcW(hwnd,msg,w,l);
    }
};
static bool g_litePopupOpen=false;
static UINT ChooseLitePopup(HWND owner, HMENU menu, POINT anchor) {
    if(g_litePopupOpen) return 0;
    g_litePopupOpen=true;
    LitePopup p; p.root=menu; p.pages.push_back(menu); p.anchor=anchor; p.opacityOwner=owner;
    p.opacitySaved=p.opacityValue=ClampInt(static_cast<int>(CurrentSettings()->pillOpacity*100.f+.5f),40,100);
    p.dpi=static_cast<int>(GetDpiForWindow(owner)); if(p.dpi<=0)p.dpi=96;
    p.dark=CurrentSettings()->themePreset!=ThemePreset::Porcelain;
    p.font=CreateFontW(-p.px(13),0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,
                        OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH,L"Segoe UI");
    const auto iconFont=[&](const wchar_t* family){
        return CreateFontW(-p.px(16),0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,
                           OUT_TT_PRECIS,CLIP_DEFAULT_PRECIS,ANTIALIASED_QUALITY,DEFAULT_PITCH,family);
    };
    p.glyphFont=iconFont(L"Segoe Fluent Icons");
    if(HDC screen=GetDC(nullptr)){
        if(p.glyphFont){
            const auto old=SelectObject(screen,p.glyphFont);
            wchar_t face[LF_FACESIZE]{};
            GetTextFaceW(screen,LF_FACESIZE,face);
            if(old&&old!=HGDI_ERROR)SelectObject(screen,old);
            if(wcscmp(face,L"Segoe Fluent Icons")!=0){DeleteObject(p.glyphFont);p.glyphFont=nullptr;}
        }
        ReleaseDC(nullptr,screen);
    }
    if(!p.glyphFont)p.glyphFont=iconFont(L"Segoe MDL2 Assets");
    const wchar_t* name=L"DynamicIslandRULitePopupV5";
    WNDCLASSW wc{}; wc.lpfnWndProc=LitePopup::Proc; wc.hInstance=GetModuleHandleW(nullptr);
    wc.hCursor=LoadCursorW(nullptr,IDC_ARROW); wc.lpszClassName=name;
    const ATOM atom=RegisterClassW(&wc);
    if(atom) {
        HWND popup=CreateWindowExW(WS_EX_TOOLWINDOW|WS_EX_TOPMOST,name,L"Dynamic Island",WS_POPUP,
                                    anchor.x,anchor.y,1,1,owner,nullptr,wc.hInstance,&p);
        if(popup) {
            p.Layout(); ShowWindow(popup,SW_SHOWNORMAL); SetForegroundWindow(popup); SetFocus(popup);
            while(!p.finished && WaitForSingleObject(g_stopEvent,0)==WAIT_TIMEOUT){
                MsgWaitForMultipleObjects(1,&g_stopEvent,FALSE,50,QS_ALLINPUT);
                MSG m{};
                while(!p.finished && PeekMessageW(&m,nullptr,0,0,PM_REMOVE)){
                    if(m.message==WM_QUIT){PostQuitMessage(static_cast<int>(m.wParam));p.finished=true;break;}
                    TranslateMessage(&m);DispatchMessageW(&m);
                }
                if(GetForegroundWindow()!=popup)p.finished=true;
            }
            if(p.opacityDragging)p.FinishOpacity(false);
            DestroyWindow(popup);
        }
        UnregisterClassW(name,wc.hInstance);
    }
    if(p.font)DeleteObject(p.font);
    if(p.glyphFont)DeleteObject(p.glyphFont);
    g_litePopupOpen=false;
    return p.result;
}
void ShowContextMenu(HWND hwnd, POINT screenPoint) {
    if (g_litePopupOpen) return;
    HMENU menu=CreatePopupMenu();
    if(!menu) return;
    bool muted=false;
    { std::lock_guard lock(g_stateMutex); muted=g_state.micMute.muted; }
    AppendMenuW(menu,MF_STRING,76,muted?L"Микрофон Windows · выкл":L"Микрофон Windows · вкл");
    std::vector<MediaSourceMenuItem> mediaSourceItems;
    if (CurrentSettings()->media) {
        HMENU sourceMenu=CreatePopupMenu();
        if (sourceMenu) {
            mediaSourceItems=AppendMediaSourceItems(sourceMenu);
            AppendLiteMenuGroup(menu,sourceMenu,L"Источник музыки",LiteMenuGroup::Music);
        }
    }
    HMENU themes = CreatePopupMenu();
    if (themes) {
        const int current = static_cast<int>(CurrentSettings()->themePreset);
        for (int i=0;i<kCustomThemeIndex;++i)
            AppendMenuW(themes,MF_STRING|(i==current?MF_CHECKED:0),kThemeMenuIdBase+i,kThemePalettes[i].label);
        AppendMenuW(themes,MF_STRING|(current==kCustomThemeIndex?MF_CHECKED:0),kThemeMenuIdBase+kCustomThemeIndex,L"Свои цвета");
        AppendLiteMenuGroup(menu,themes,L"Оформление",LiteMenuGroup::Theme);
    }
    AppendMenuW(menu,MF_STRING,kLiteOpacityCommand,L"Прозрачность");
    if(HMENU timer=CreatePopupMenu()){
        bool running;
        {std::lock_guard lock(g_stateMutex);running=g_state.timer.running;}
        for(UINT i=0;i<std::size(kPulseTimerMinutes);++i){
            const auto label=std::to_wstring(kPulseTimerMinutes[i])+L" мин";
            AppendMenuW(timer,MF_STRING,kPulseTimerFirst+i,label.c_str());
        }
        if(running){
            AppendMenuW(timer,MF_SEPARATOR,0,nullptr);
            AppendMenuW(timer,MF_STRING,kPulseTimerStop,L"Остановить");
        }
        AppendLiteMenuGroup(menu,timer,L"Таймер",LiteMenuGroup::Timer);
    }
    HMENU behavior=CreatePopupMenu();
    if(behavior){
        AppendMenuW(behavior,MF_STRING,88,L"Открыть плеер / часы");
        AppendMenuW(behavior,MF_STRING|(CurrentSettings()->hardwareMonitorModule?0:MF_GRAYED),89,L"Открыть систему");
        AppendMenuW(behavior,MF_STRING|(CurrentSettings()->liteControls?0:MF_GRAYED),81,L"Открыть управление");
        AppendMenuW(behavior,MF_STRING|(CurrentSettings()->liteMixer?0:MF_GRAYED),78,L"Открыть микшер");
        AppendMenuW(behavior,MF_STRING|(CurrentSettings()->liteDevices?0:MF_GRAYED),82,L"Открыть устройства");
        AppendMenuW(behavior,MF_SEPARATOR,0,nullptr);
        AppendMenuW(behavior,MF_STRING|(CurrentSettings()->hardwareMonitorModule?MF_CHECKED:0),80,L"Мониторинг системы");
        AppendMenuW(behavior,MF_STRING|(CurrentSettings()->liteControls?MF_CHECKED:0),84,L"Быстрое управление");
        AppendMenuW(behavior,MF_STRING|(CurrentSettings()->liteMixer?MF_CHECKED:0),85,L"Микшер звука");
        AppendMenuW(behavior,MF_STRING|(CurrentSettings()->liteDevices?MF_CHECKED:0),86,L"Устройства");
        AppendLiteMenuGroup(menu,behavior,L"Вкладки",LiteMenuGroup::Tabs);
    }
    AppendMenuW(menu,MF_SEPARATOR,0,nullptr);
    AppendMenuW(menu,MF_STRING|(g_pinnedExpanded.load()?MF_CHECKED:0),2,L"Закрепить раскрытым");
    AppendMenuW(menu,MF_STRING|(CurrentSettings()->expandOnHover?MF_CHECKED:0),11,L"Раскрывать при наведении");
    AppendMenuW(menu,MF_STRING|(CurrentSettings()->rememberLastTab?MF_CHECKED:0),79,L"Запоминать вкладку");
    AppendMenuW(menu,MF_STRING,77,L"Сбросить положение");
    if (g_hotkeyRegistered) AppendMenuW(menu,MF_STRING,40,L"Скрыть островок");
    AppendMenuW(menu,MF_SEPARATOR,0,nullptr);
    AppendMenuW(menu,MF_STRING,9,L"Настройки Windhawk");
    AppendMenuW(menu,MF_STRING,1,L"Свернуть");
    const UINT cmd = ChooseLitePopup(hwnd, menu, screenPoint);
    DestroyMenu(menu);
    PostMessageW(hwnd, WM_NULL, 0, 0);
    DwmBackdrop::EnsureBehind(hwnd);
    g_layoutDirty = true;

    // Theme ids are a contiguous range rather than individual cases, so adding a
    // palette to kThemePalettes needs no change here.
    if (cmd >= kThemeMenuIdBase &&
        cmd <= kThemeMenuIdBase + static_cast<UINT>(kCustomThemeIndex)) {
        Wh_SetIntValue(kThemeValueName, static_cast<int>(cmd - kThemeMenuIdBase));
        LoadSettings();
        return;
    }

    if (cmd == kClockMotionCommand) {
        const bool enabled = !g_clockMotion.load();
        g_clockMotion.store(enabled);
        g_previewClockMotion.store(enabled);
        Wh_SetIntValue(L"ClockMotion", enabled ? 1 : 0);
        g_forceFullPaint = true;
        PostMessageW(hwnd, WM_APP_NEW_EVENT, 0, 0);
        return;
    }
    if (cmd >= kClockCharacterBase && cmd < kClockCharacterBase + kClockCharacterCount) {
        const int index = static_cast<int>(cmd - kClockCharacterBase);
        g_clockCharacter.store(index);
        g_previewClockMotion.store(g_clockMotion.load());
        Wh_SetIntValue(L"ClockCharacter", kClockCharacterIds[index]);
        g_forceFullPaint = true;
        PostMessageW(hwnd, WM_APP_NEW_EVENT, 0, 0);
        return;
    }
    if(cmd>=kPulseTimerFirst&&cmd<=kPulseTimerStop){
        ChangePulseTimer(hwnd,cmd==kPulseTimerStop?0:kPulseTimerMinutes[cmd-kPulseTimerFirst]);
        return;
    }
    if (cmd >= kMediaSourceMenuIdBase) {
        ApplyMediaSourceMenuCommand(cmd, mediaSourceItems);
        return;
    }

    switch (cmd) {
        case 1:
            DismissTransientState();
            g_clickExpanded = false;
            g_layoutDirty = true;
            TriggerNudge();
            break;
        case 2: {
            const bool nextVal = !g_pinnedExpanded.load();
            g_pinnedExpanded.store(nextVal);
            Wh_SetIntValue(L"PinnedExpanded", nextVal ? 1 : 0);
            break;
        }
        case 4:
            g_pillOpacityOverride.store(100);
            Wh_SetIntValue(L"PillOpacityOverride", 100);
            LoadSettings();
            break;
        case 5:
            g_pillOpacityOverride.store(85);
            Wh_SetIntValue(L"PillOpacityOverride", 85);
            LoadSettings();
            break;
        case 6:
            g_pillOpacityOverride.store(70);
            Wh_SetIntValue(L"PillOpacityOverride", 70);
            LoadSettings();
            break;
        case 7:
            g_pillOpacityOverride.store(55);
            Wh_SetIntValue(L"PillOpacityOverride", 55);
            LoadSettings();
            break;
        case 8:
            g_pillOpacityOverride.store(-1);
            Wh_SetIntValue(L"PillOpacityOverride", -1);
            LoadSettings();
            break;
        case 9: {
            // Launch the Windhawk UI, resolved relative to our own module rather
            // than by launching our own executable.
            //
            // Running the current process directly only worked because under
            // Windhawk 1.x that *is* windhawk.exe. Windhawk 2.0 runs tool mods in
            // a separate windhawk-mod.exe, so re-launching the current process
            // would have spawned another mod host instead of opening settings.
            // Taking the directory and appending windhawk.exe is correct on both,
            // since the two executables live side by side.
            wchar_t windhawkPath[MAX_PATH] = {};
            const DWORD pathLen =
                GetModuleFileNameW(nullptr, windhawkPath, ARRAYSIZE(windhawkPath));
            if (pathLen == 0 || pathLen >= ARRAYSIZE(windhawkPath)) {
                Wh_Log(L"Could not resolve the Windhawk directory (GetModuleFileNameW: %lu).",
                       pathLen);
                break;
            }

            wchar_t* lastSlash = wcsrchr(windhawkPath, L'\\');
            if (!lastSlash) {
                Wh_Log(L"Unexpected module path with no directory separator.");
                break;
            }
            *(lastSlash + 1) = L'\0';  // keep the trailing slash

            if (wcscat_s(windhawkPath, ARRAYSIZE(windhawkPath), L"windhawk.exe") != 0) {
                Wh_Log(L"Windhawk directory path is too long to append the executable name.");
                break;
            }
            if (GetFileAttributesW(windhawkPath) == INVALID_FILE_ATTRIBUTES) {
                // Hosted by a copy of explorer.exe: walk up from the engine DLL to the folder holding windhawk.exe.
                windhawkPath[0] = L'\0';
                wchar_t engine[MAX_PATH] = {};
                HMODULE engineModule = GetModuleHandleW(L"windhawk.dll");
                const DWORD engineLen = engineModule ? GetModuleFileNameW(engineModule, engine, ARRAYSIZE(engine)) : 0;
                if (engineLen > 0 && engineLen < ARRAYSIZE(engine)) {
                    std::wstring dir(engine, engineLen);
                    for (int up = 0; up < 5 && windhawkPath[0] == L'\0'; ++up) {
                        const size_t slash = dir.rfind(L'\\');
                        if (slash == std::wstring::npos || slash < 3) break;
                        dir.resize(slash);
                        const std::wstring candidate = dir + L"\\windhawk.exe";
                        if (candidate.size() < MAX_PATH && GetFileAttributesW(candidate.c_str()) != INVALID_FILE_ATTRIBUTES) {
                            wcscpy_s(windhawkPath, candidate.c_str());
                        }
                    }
                }
                if (windhawkPath[0] == L'\0') {
                    Wh_Log(L"Could not find windhawk.exe.");
                    break;
                }
            }

            HINSTANCE result = ShellExecuteW(nullptr, L"open",
                                             windhawkPath,
                                             nullptr,
                                             nullptr, SW_SHOWNORMAL);
            if (reinterpret_cast<INT_PTR>(result) <= 32) {
                Wh_Log(L"Failed to open Windhawk settings (%s).", windhawkPath);
            }
            break;
        }
        case kShapeMenuIdBase:
        case kShapeMenuIdBase + 1:
        case kShapeMenuIdBase + 2: {
            const bool wantW11 = (cmd == kShapeMenuIdBase + 1);
            const bool wantNotch = (cmd == kShapeMenuIdBase + 2);
            if (wantNotch && IsBottomPosition(CurrentSettings()->position)) {
                break;  // a bottom-anchored island can't be a top-edge notch
            }
            // Both overrides are written every time, so exactly one style is active.
            Wh_SetIntValue(L"W11StyleOverride", wantW11 ? 1 : 0);
            Wh_SetIntValue(L"NotchStyleOverride", wantNotch ? 1 : 0);
            LoadSettings();
            g_layoutDirty = true;
            TriggerNudge();
            break;
        }
        case kShapeMenuIdBase + 3: {
            const int stripSetting = Wh_GetIntSetting(L"Appearance.StripMode") != 0 ? 1 : 0;
            Wh_SetIntValue(L"StripModeOverride", CurrentSettings()->stripMode ? 0 : 1);
            Wh_SetIntValue(L"StripModeOverrideBase", stripSetting);
            LoadSettings();
            g_layoutDirty = true;
            break;
        }
        case 11: {
            const bool activeExpandOnHover = CurrentSettings()->expandOnHover;
            Wh_SetIntValue(L"ExpandOnHoverOverride", activeExpandOnHover ? 0 : 1);
            LoadSettings();
            g_layoutDirty = true;
            break;
        }
        case 40: {
            if (!g_hotkeyRegistered) break;
            const bool nowHidden = !g_manuallyHidden.load();
            g_manuallyHidden = nowHidden;
            if (nowHidden) {
                g_hotkeyUnhideUntil.store(0.0);
            }
            g_layoutDirty = true;
            break;
        }
        case 76:
            ToggleMicMute(true);
            break;
        case 77:
            ResetLitePosition();
            break;
        case 78: OpenLitePage(LitePage::Mixer); break;
        case 79:
            Wh_SetIntValue(L"LiteRememberTabOverride",CurrentSettings()->rememberLastTab?0:1);
            LoadSettings(); break;
        case 80:
            Wh_SetIntValue(L"LiteHardwareOverride",CurrentSettings()->hardwareMonitorModule?0:1);
            LoadSettings(); g_idleTab=0; break;
        case 81: OpenLitePage(LitePage::Controls);break;
        case 82: OpenLitePage(LitePage::Devices);break;
        case 84: Wh_SetIntValue(L"LiteControlsOverride",CurrentSettings()->liteControls?0:1);LoadSettings();g_idleTab=0;break;
        case 85: Wh_SetIntValue(L"LiteMixerOverride",CurrentSettings()->liteMixer?0:1);LoadSettings();g_idleTab=0;break;
        case 88: OpenLitePage(LitePage::Primary);break;
        case 89: OpenLitePage(LitePage::System);break;
        case 86: Wh_SetIntValue(L"LiteDevicesOverride",CurrentSettings()->liteDevices?0:1);LoadSettings();g_idleTab=0;break;
    }
}


struct MarqueeLayoutCache {
    std::wstring text;
    IDWriteTextFormat* format = nullptr;
    float wrapWidth = 0.0f;
    ComPtr<IDWriteTextLayout> layout;
    DWRITE_TEXT_METRICS metrics{};
};

// Measured geometry of the collapsed idle strip, produced by
// Renderer::MeasureIdleStrip. The render loop uses totalWidth to size the
// island; DrawIdleDashboard uses the per-slot widths to place the clock, divider
// and weather reading inside it.
struct IdleStripMetrics {
    float clockWidth = 0.0f;
    bool hasPrivacy = false;
    float totalWidth = IdleStripLayout::kMinWidth;
};

// One visible character of the song title, used by the title-change animation.
struct TitleGlyph {
    wchar_t ch0 = 0;       // first UTF-16 unit (used to match letters between titles)
    wchar_t ch1 = 0;       // second unit of a surrogate pair, otherwise 0
    float x = 0.0f;        // left edge inside the full title layout
    float sx = 0.0f;       // on-screen left edge (relative to the title rect) when the animation started
    bool  eligible = true; // visible when the animation started (only these get paired)
    float w = 0.0f;
    float h = 0.0f;
    float seed = 0.0f;     // stable 0..1 value so each letter's smoke is unique
    int match = -1;        // index of the paired glyph in the other title, or -1
    ComPtr<IDWriteTextLayout> layout;  // this character alone, same format as the title
};

// Marquee state of one title at the moment the animation starts, mirroring what
// DrawMarqueeText does (offset = fmod(now * speed, cycle)).
struct TitleScroll {
    bool scrolls = false;
    float width = 0.0f;
    float cycle = 0.0f;
    float offset0 = 0.0f;
};

// State for the gentle swap animation of the artist / album lines.
struct SwapTextState {
    std::wstring shown;               // text currently on screen
    std::wstring prev;                // text that is fading out
    double start = -1.0;              // animation start, -1 = idle
    double lastDrawn = -1.0;          // last frame this row was drawn
    MarqueeLayoutCache prevCache;     // layout cache for the outgoing text
};

struct MediaPillMetrics {
    float clockWidth = 0.0f;
    float sectionWidth = 0.0f;                       // clock + divider block on the left
    float totalWidth = MediaPillLayout::kBaseWidth;  // content space, before sizeScale
};

// Substitutes '0' for every decimal digit before measuring.
//
// Proportional faces give '1' a visibly narrower advance than '0', so measuring
// the live clock would change the pill's width as the time changed -- with
// seconds enabled that is a layered-window resize and reposition every second,
// and a visible twitch. Normalising to the widest digit makes the width stable
// for a given digit count, and since '0' is never narrower than the digit it
// replaces, the real string is guaranteed to fit the box we reserve.
std::wstring WidestDigitForm(std::wstring text) {
    for (wchar_t& c : text) {
        if (c >= L'0' && c <= L'9') {
            c = L'0';
        }
    }
    return text;
}

class Renderer {
   public:
    bool NeedsRebuild() const { return recreateTarget_; }
    bool Initialize(HWND hwnd) {
        hwnd_ = hwnd;

        HRESULT hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                                       __uuidof(ID2D1Factory),
                                       reinterpret_cast<void**>(d2dFactory_.GetAddressOf()));
        if (FAILED(hr)) {
            return false;
        }

        hr = DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                 reinterpret_cast<IUnknown**>(dwriteFactory_.GetAddressOf()));
        if (FAILED(hr)) {
            return false;
        }

        D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_DEFAULT,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
            0.0f, 0.0f,
            D2D1_RENDER_TARGET_USAGE_GDI_COMPATIBLE);

        hr = d2dFactory_->CreateDCRenderTarget(&props, &target_);
        if (FAILED(hr)) {
            return false;
        }

        const Settings initialSettings = GetSettingsCopy();
        EnsureTextFormats(initialSettings.sizeScale, initialSettings.fontFamily,
                          initialSettings.textScale);

        const auto stage=ComputeStageLayout(initialSettings,0.f,0.f);
        return CreateBackingBitmap(stage.width,stage.height);
    }

    // The frame last drawn (a top-down, premultiplied BGRA DIB, at least FrameWidth x FrameHeight): the README
    // showcase (mod/test/showcase.cpp) saves it as a picture.

    // Drag holds the last composited image, separate from the render clock.
    bool MoveFrozenDragSurface() {
        if(!stageValid_||!g_pillClientRect.valid||g_forceFullPaint.load(std::memory_order_relaxed))return false;
        if(!g_liteFrozenBackdropHidden){
            DwmBackdrop::HideAll();
            g_liteFrozenBackdropHidden=true;
            SetAudioCaptureNeeded(false);
        }
        if(!g_liteDragPositionPending)return true;
        const int x=lastOrigin_.x+g_liteDragX-lastPaintDragX_;
        const int y=lastOrigin_.y+g_liteDragY-lastPaintDragY_;
        if(!SetWindowPos(hwnd_,nullptr,x,y,0,0,
                         SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE|SWP_NOOWNERZORDER|SWP_NOSENDCHANGING))return false;
        lastOrigin_={x,y};
        lastPaintDragX_=g_liteDragX;
        lastPaintDragY_=g_liteDragY;
        g_liteDragPositionPending=false;
        return true;
    }

    bool Render(const SharedState& state, const Settings& settings, const Activity& primary,
                const std::optional<Activity>& secondary, float width, float height,
                float nudge, bool hover, bool pinned, double now) {
        EnsureTextFormats(settings.sizeScale, settings.fontFamily, settings.textScale);

        width = std::max(width, 0.0f);
        if (UsesFixedStage(settings)) {
            // A pill can never be bigger than the stage it lives in.
            width = std::min(width, kStageContentWidth * settings.sizeScale);
            height = std::min(height, kStageContentHeight * settings.sizeScale);
        }

        const StageLayout stage = ComputeStageLayout(settings, width, height);
        const int pixelWidth = stage.width;
        const int pixelHeight = stage.height;

        const bool flushTop = settings.notchStyle || settings.borderMergedMode;
        const float top = stage.pillTop + (flushTop ? std::max(0.0f, nudge) : nudge);
        const float left = stage.pillLeft;

        const BYTE alpha = static_cast<BYTE>(Clamp(settings.pillOpacity, 0.35f, 1.0f) * 255.0f);
        const bool sizeChanged = pixelWidth != bitmapWidth_ || pixelHeight != bitmapHeight_;
        const bool moved = stage.origin.x != lastOrigin_.x || stage.origin.y != lastOrigin_.y;

        // Everything DrawPill can touch this frame. With two pills the island draws each one at
        // its own (target) size while `width` / `height` are the animated spring values, so the
        // spring size alone under-reports what is actually painted. Using it for the dirty rect
        // clipped the pills with a hard vertical edge and left old pixels behind (the "duplicated
        // slice" that showed up when a fullscreen app triggered Do Not Disturb next to the media pill).
        float extentW = width;
        float extentH = height;
        if (secondary) {
            const float pairGap = 12.0f * settings.sizeScale;
            extentW = std::max(extentW, primary.width + pairGap + secondary->width);
            extentH = std::max(extentH, std::max(primary.height, secondary->height));
        }

        // Structural changes (pill count / kind) and the frame where a size animation settles
        // always get a clean full repaint.
        const int layoutSig = (secondary ? 1 : 0) | (static_cast<int>(primary.kind) << 1) |
                              ((secondary ? static_cast<int>(secondary->kind) + 1 : 0) << 9);
        const bool structureChanged = layoutSig != lastLayoutSig_;
        const bool sizeMoving = std::fabs(width - lastDrawW_) > 0.01f ||
                                std::fabs(height - lastDrawH_) > 0.01f;
        const bool sizeSettled = !sizeMoving && sizeWasMoving_;
        const bool forceFull = g_forceFullPaint.exchange(false, std::memory_order_relaxed);
        // Full-screen apps hand the surface to DWM differently; while the island resizes on top of
        // one, skip the partial update entirely (animations are short, so this is cheap).
        const bool fullscreenResize = sizeMoving && g_isFullscreen.load(std::memory_order_relaxed);
        g_liteDragPositionPending=false;  // full render is the fallback
        lastLayoutSig_ = layoutSig;
        lastDrawW_ = width;
        lastDrawH_ = height;
        sizeWasMoving_ = sizeMoving;

        // Full repaint when anything about the window itself changed, plus once a
        // second as a safety net (sleep/resume, display changes).
        const bool fullPaint = !kUseDirtyRect || !stageValid_ || sizeChanged || moved ||
                               alpha != lastAlpha_ || (now - lastFullPaint_) > 1.0 ||
                               forceFull || structureChanged || sizeSettled || fullscreenResize;

        if (sizeChanged) {
            if(g_liteOpacitySurface.pixels==memDc_)g_liteOpacitySurface={};
            if (!CreateBackingBitmap(pixelWidth, pixelHeight)) {
                return false;
            }
        } else if (g_layoutDirty.exchange(false)) {
            upkeepPending_ = true;
        }
        if (upkeepPending_) {
            if (now - lastUpkeepAt_ > 0.25) {
                upkeepPending_ = false;
                lastUpkeepAt_ = now;
                ApplyOverlayZOrder(hwnd_, pixelWidth, pixelHeight);
            } else {
                g_layoutDirty = true;  // retry once the throttle expires
            }
        }

        // Region that can contain pixels this frame: the pill plus its shadow and
        // nudge slack, unioned with where it was last frame so the old pixels get erased.
        RECT bounds;
        bounds.left = std::max(0, static_cast<int>(std::floor(left - kRenderPadX - 4.0f)));
        bounds.top = std::max(0, static_cast<int>(std::floor(top - kRenderPadY - 12.0f)));
        bounds.right = std::min(pixelWidth, static_cast<int>(std::ceil(left + extentW + kRenderPadX + 4.0f)));
        bounds.bottom = std::min(pixelHeight, static_cast<int>(std::ceil(top + extentH + kRenderPadY + 12.0f)));

        RECT dirty = {0, 0, pixelWidth, pixelHeight};
        if (!fullPaint) {
            UnionRect(&dirty, &lastBounds_, &bounds);
        }

        if (IsRectEmpty(&dirty)) {
            dirty = RECT{0, 0, pixelWidth, pixelHeight};
        }

        // Bind only the region being repainted. Binding the whole stage made D2D copy
        // all of it in at BeginDraw and out at EndDraw every frame, even for a small pill.
        // The bound rect's top-left becomes (0,0); the translation restores stage
        // coordinates, and every draw routine composes with the current transform.
        RECT rc = dirty;
        HRESULT hr = target_->BindDC(memDc_, &rc);
        if (FAILED(hr)) {
            if (hr == D2DERR_RECREATE_TARGET) {
                recreateTarget_ = true;
                g_layoutDirty = true;
            }
            return false;
        }

        pillCount_ = 0;  // DrawPill records each pill it draws for the backdrop windows

        target_->BeginDraw();
        target_->SetTransform(D2D1::Matrix3x2F::Translation(-static_cast<float>(dirty.left),
                                                            -static_cast<float>(dirty.top)));
        // Clear() honours the active clip, so this only wipes the dirty region.
        target_->PushAxisAlignedClip(
            D2D1::RectF(static_cast<float>(dirty.left), static_cast<float>(dirty.top),
                        static_cast<float>(dirty.right), static_cast<float>(dirty.bottom)),
            D2D1_ANTIALIAS_MODE_ALIASED);
        target_->Clear(D2D1::ColorF(0, 0.0f));
        BeginFrameResources();

        EnsureBrushes(settings, state, now);
        settingsOpacity_ = settings.pillOpacity;

        // True while the island is collapsing to nothing (auto-hide / fullscreen).
        islandHiding_ = primary.width < 1.0f && primary.height < 1.0f && !secondary;

        const float hoverScale = 1.0f;
        const float scale = hoverScale;
        hoverScale_ = scale;


        g_micDotHit.r = 0.0f;
        g_compactPlayHit={};
        g_liteVolumePaintAt = 0;
        g_volumePopupRail = {};
        g_volumePopupMute = {};
        g_liteUiPaintAt = 0;
        g_litePagesPainted=false;
        g_mediaHitStamp.store(0,std::memory_order_relaxed);
        if (width >= 2.0f && height >= 2.0f) {
            if (secondary) {
                // Fit the pair into the *animated* box (width x height), the way the
                // single pill below is drawn at the animated size.
                //
                // The pills used to be drawn at their final target sizes while the
                // springs were still moving. `bounds` (and so the dirty rect of every
                // later frame) is computed from the animated width, so whenever a
                // full repaint landed mid-animation the right-hand pill was painted
                // past the region that later frames clear. With nothing animating
                // afterwards (paused media next to a Bluetooth card, say) that ghost
                // copy of the pill's right end stayed on screen (#164). At rest the
                // factors are exactly 1, so the settled layout is unchanged.
                const float gapTarget = 12.0f * settings.sizeScale;
                const float targetW = primary.width + gapTarget + secondary->width;
                const float targetH = std::max(primary.height, secondary->height);
                const float kx = targetW > 1.0f ? width / targetW : 1.0f;
                const float ky = targetH > 1.0f ? height / targetH : 1.0f;

                const float pW = primary.width * kx;
                const float sW = secondary->width * kx;
                const float gap = gapTarget * kx;
                const float pH = primary.height * ky;
                const float sH = secondary->height * ky;
                const float maxH = targetH * ky;
                // Notch / border-merged islands hang from the top edge, so the
                // shorter pill stays flush with it instead of being centred
                // inside the taller one's height (which pushed it down).
                const bool hangFromTop = settings.notchStyle || settings.borderMergedMode;
                const float pTop = hangFromTop ? top : top + (maxH - pH) * 0.5f;
                const float sTop = hangFromTop ? top : top + (maxH - sH) * 0.5f;

                DrawPill(state, settings, primary,
                         D2D1::RectF(left, pTop, left + pW, pTop + pH),
                         scale, now);
                DrawPill(state, settings, *secondary,
                         D2D1::RectF(left + pW + gap, sTop, left + pW + gap + sW, sTop + sH),
                         scale, now);
            } else {
                DrawPill(state, settings, primary,
                         D2D1::RectF(left, top, left + width, top + height), scale, now);
            }
        }

        target_->PopAxisAlignedClip();
        hr = target_->EndDraw();
        if (FAILED(hr)) {
            if (hr == D2DERR_RECREATE_TARGET) {
                recreateTarget_ = true;
                g_layoutDirty = true;
            }
            stageValid_ = false;
            return false;
        }

        POINT src = {0, 0};
        SIZE size = {bitmapWidth_, bitmapHeight_};
        POINT dst = stage.origin;  // constant while the pill animates

        BLENDFUNCTION blend = {};
        blend.BlendOp = AC_SRC_OVER;
        blend.SourceConstantAlpha = alpha;
        blend.AlphaFormat = AC_SRC_ALPHA;

        UPDATELAYEREDWINDOWINFO info = {};
        info.cbSize = sizeof(info);
        info.pptDst = &dst;
        info.psize = &size;
        info.hdcSrc = memDc_;
        info.pptSrc = &src;
        info.pblend = &blend;
        info.dwFlags = ULW_ALPHA;
        info.prcDirty = fullPaint ? nullptr : &dirty;  // only this rect is re-composited

        const bool presented = UpdateLayeredWindowIndirect(hwnd_, &info) != FALSE;
        if (presented) {
            g_liteOpacitySurface={hwnd_,memDc_,size};
            stageValid_ = true;
            lastOrigin_ = stage.origin;
            lastBounds_ = bounds;
            lastAlpha_ = alpha;
            lastPaintDragX_=g_liteDragX;
            lastPaintDragY_=g_liteDragY;
            if (fullPaint) lastFullPaint_ = now;
            g_splitBoundary = 0.0f;
            if (secondary && width > 1.0f) {
                const float gap = 12.0f * settings.sizeScale;
                const float total = primary.width + gap + secondary->width;
                if (total > 1.0f) g_splitBoundary = left + width * (primary.width + gap * 0.5f) / total;
            }
            g_pillClientRect = PillClientRect{left, top, left + width, top + height, true};
        } else {
            stageValid_ = false;
        }

        if (presented) {
            DwmBackdrop::Sync(hwnd_, stage.origin, pillRects_, pillRadii_, pillCount_,
                              settings.notchStyle, settings.backdropMaterial, pillBgColor_,
                              settings.backdropTint);
        }
        return presented;
    }

    void Shutdown() {
        if(g_liteOpacitySurface.pixels==memDc_)g_liteOpacitySurface={};
        ReleaseCachedResources();
        marqueeTitleCache_.layout.Reset();
        marqueeArtistCache_.layout.Reset();
        marqueeAlbumCache_.layout.Reset();
        scratchColorBrush_.Reset();

        artBitmap_.Reset();
        mediaSourceIconBitmap_.Reset();
        for(auto& icon:mixerIcons_)icon.Reset();
        accentBrush_.Reset();
        redBrush_.Reset();
        textBrush_.Reset();
        mutedBrush_.Reset();
        tintBrush_.Reset();
        shadowBrush_.Reset();
        micDotBrush_.Reset();
        micGlowBrush_.Reset();
        camDotBrush_.Reset();
        camGlowBrush_.Reset();
        micGlowBrush_.Reset();
        camDotBrush_.Reset();
        camGlowBrush_.Reset();
        target_.Reset();
        textFormat_.Reset();
        smallTextFormat_.Reset();
        boldTextFormat_.Reset();
        hugeTextFormat_.Reset();
        clockFormat_.Reset();
        iconFormat_.Reset();
        mediaPlayIconFormat_.Reset();
        mediaNavIconFormat_.Reset();
        idleTextFormat_.Reset();
        dwriteFactory_.Reset();
        skipTriFull_.Reset();
        skipTriNotch_.Reset();
        titleOld_.clear();
        titleNew_.clear();
        titleAnimActive_ = false;
        roundJoinStyle_.Reset();
        artFlipOld_.Reset();
        pillArtOld_.Reset();
        pillArtLast_.Reset();
        pillArtStart_ = -1.0;
        pillArtInit_ = false;
        swapArtist_.prevCache.layout.Reset();
        swapAlbum_.prevCache.layout.Reset();
        d2dFactory_.Reset();

        if (oldBitmap_) {
            SelectObject(memDc_, oldBitmap_);
            oldBitmap_ = nullptr;
        }
        if (dib_) {
            DeleteObject(dib_);
            dib_ = nullptr;
        }
        if (memDc_) {
            DeleteDC(memDc_);
            memDc_ = nullptr;
        }
    }

    // Measures the collapsed idle strip so the render loop can size the island to
    // the text it is actually about to paint, instead of the old fixed 96/170px.
    // DrawIdleDashboard calls this too and lays the slots out from the same
    // numbers, so the pill can never be sized for a clock width the painter is
    // not using.
    IdleStripMetrics MeasureIdleStrip(const SharedState& state, const Settings& settings,
                                      double now) {
        // Idempotent and cheap when nothing changed, but necessary here: textScale
        // drives the idle font size, so measuring before the formats are rebuilt
        // would size the pill for the previous Text size setting.
        EnsureTextFormats(settings.sizeScale, settings.fontFamily, settings.textScale);

        IdleStripMetrics metrics;
        IDWriteTextFormat* fmt = idleTextFormat_ ? idleTextFormat_.Get() : smallTextFormat_.Get();

        SYSTEMTIME local = {};
        GetLocalTime(&local);
        const std::wstring clock = FormatIslandTime(local, settings.clockFollowSystem,
                                                    settings.use24HourClock, settings.showSeconds);
        metrics.clockWidth =
            MeasureTextWidthCached(WidestDigitForm(clock), fmt, idleClockWidthCache_);

        metrics.hasPrivacy = settings.quickMic ||
            (state.system.micActive && settings.privacyDots && settings.privacyDotsMic) ||
            (state.system.cameraActive && settings.privacyDots && settings.privacyDotsCam) ||
            MicMutedDotVisible(state, settings);

        float total = IdleStripLayout::kPadX * 2.0f + metrics.clockWidth;
        if (metrics.hasPrivacy) {
            total += IdleStripLayout::kPrivacyReserve;
        }

        total = std::ceil(total / IdleStripLayout::kWidthQuantum) * IdleStripLayout::kWidthQuantum;
        metrics.totalWidth = Clamp(total, IdleStripLayout::kMinWidth, IdleStripLayout::kMaxWidth);
        return metrics;
    }

    // Collapsed media pill, with the optional clock. Returns content-space
    // sizes; the render loop multiplies by sizeScale like every other collapsed
    // width. Measured in the widest-digit form so the width does not wobble as
    // the digits change.
    MediaPillMetrics MeasureMediaPill(const SharedState& state, const Settings& settings) {
        (void)state;
        MediaPillMetrics metrics;
        if (!settings.mediaPillClock) {
            return metrics;
        }

        EnsureTextFormats(settings.sizeScale, settings.fontFamily, settings.textScale);
        IDWriteTextFormat* fmt = idleTextFormat_ ? idleTextFormat_.Get() : smallTextFormat_.Get();

        SYSTEMTIME local = {};
        GetLocalTime(&local);
        const std::wstring clock = FormatIslandTime(local, settings.clockFollowSystem,
                                                    settings.use24HourClock, settings.showSeconds);
        metrics.clockWidth =
            MeasureTextWidthCached(WidestDigitForm(clock), fmt, idleClockWidthCache_);

        float section = MediaPillLayout::kClockPadLeft + metrics.clockWidth +
                        MediaPillLayout::kSlotGap + MediaPillLayout::kDividerWidth;
        section = std::ceil(section / MediaPillLayout::kWidthQuantum) * MediaPillLayout::kWidthQuantum;
        metrics.sectionWidth = section;
        metrics.totalWidth = MediaPillLayout::kBaseWidth + section;
        return metrics;
    }

   private:
    // Keyed on the string alone. EnsureTextFormats invalidates both caches
    // whenever it rebuilds the formats, so a cached width can never outlive the
    // font size it was measured at -- comparing the IDWriteTextFormat pointer
    // would not be enough, since a rebuilt format can land on the freed address.
    struct TextWidthCache {
        std::wstring key;
        float width = 0.0f;
        bool valid = false;
    };
    TextWidthCache idleClockWidthCache_;
    float MeasureTextWidthCached(const std::wstring& text, IDWriteTextFormat* fmt,
                                 TextWidthCache& cache) {
        if (cache.valid && cache.key == text) {
            return cache.width;
        }

        float width = 0.0f;
        if (fmt && dwriteFactory_ && !text.empty()) {
            ComPtr<IDWriteTextLayout> layout;
            // Effectively unbounded wrap width: the idle formats are NO_WRAP, and
            // we want the natural advance, not a wrapped block.
            if (SUCCEEDED(dwriteFactory_->CreateTextLayout(
                    text.c_str(), static_cast<UINT32>(text.size()), fmt,
                    4096.0f, IdleStripLayout::kHeight, &layout)) &&
                layout) {
                DWRITE_TEXT_METRICS tm = {};
                if (SUCCEEDED(layout->GetMetrics(&tm))) {
                    width = std::max(tm.width, tm.widthIncludingTrailingWhitespace);
                }
            }
        }

        cache.key = text;
        cache.width = width;
        cache.valid = true;
        return width;
    }

    bool CreateBackingBitmap(int width, int height) {
        const int logicalW=width,logicalH=height;
        // The stage only changes dimensions on scale/display changes, not on expansion.
        if(dib_&&width==bitmapCapW_&&height==bitmapCapH_)return true;

        if (oldBitmap_) {
            SelectObject(memDc_, oldBitmap_);
            oldBitmap_ = nullptr;
        }
        if (dib_) {
            DeleteObject(dib_);
            dib_ = nullptr;
        }
        if (!memDc_) {
            HDC screen = GetDC(nullptr);
            memDc_ = CreateCompatibleDC(screen);
            ReleaseDC(nullptr, screen);
            if (!memDc_) {
                return false;
            }
        }

        BITMAPINFO bi = {};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = width;
        bi.bmiHeader.biHeight = -height;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;

        void* bits = nullptr;
        dib_ = CreateDIBSection(memDc_, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!dib_) {
            return false;
        }

        oldBitmap_ = static_cast<HBITMAP>(SelectObject(memDc_, dib_));
        bitmapCapW_ = width;
        bitmapCapH_ = height;
        bitmapWidth_ = logicalW;
        bitmapHeight_ = logicalH;
        return true;
    }

    float lastFontScale_ = 0.0f;
    float lastTextScale_ = 0.0f;
    std::wstring lastFontFamily_;
    // textScale is an independent typography multiplier (the Text size setting):
    // sizeScale magnifies the whole island via a transform, whereas this changes
    // only the type, so the island can stay compact while the clock and labels
    // get bigger.
    void EnsureTextFormats(float scale, const std::wstring& fontFamily, float textScale) {
        if (std::abs(scale - lastFontScale_) < 0.001f && fontFamily == lastFontFamily_ &&
            std::abs(textScale - lastTextScale_) < 0.001f) {
            return;
        }
        lastTextScale_ = textScale;
        const float ts = Clamp(textScale, 0.7f, 1.6f);

        // Every format below is about to be recreated at a new size, so any
        // width measured against the old ones is stale.
        idleClockWidthCache_.valid = false;

        textFormat_ = nullptr;
        smallTextFormat_ = nullptr;
        clockFormat_ = nullptr;
        boldTextFormat_ = nullptr;
        hugeTextFormat_ = nullptr;
        iconFormat_ = nullptr;
        mediaPlayIconFormat_ = nullptr;
        mediaNavIconFormat_ = nullptr;
        idleTextFormat_ = nullptr;
        timeDashboardFormat_ = nullptr;
        dateDashboardFormat_ = nullptr;

        const wchar_t* defaultDisplay = L"Segoe UI Variable Display";
        const wchar_t* defaultSmall = L"Segoe UI Variable Small";
        const wchar_t* mainFamily = fontFamily.empty() ? defaultDisplay : fontFamily.c_str();
        const wchar_t* smallFamily = fontFamily.empty() ? defaultSmall : fontFamily.c_str();

        auto createFormat = [&](const wchar_t* family, const wchar_t* fallback,
                                DWRITE_FONT_WEIGHT weight, DWRITE_FONT_STYLE style,
                                DWRITE_FONT_STRETCH stretch, float size,
                                ComPtr<IDWriteTextFormat>& out) {
            HRESULT hr = dwriteFactory_->CreateTextFormat(
                family, nullptr, weight, style, stretch, size, L"", &out);
            if (FAILED(hr) || !out) {
                if (fallback && wcscmp(family, fallback) != 0) {
                    hr = dwriteFactory_->CreateTextFormat(
                        fallback, nullptr, weight, style, stretch, size, L"", &out);
                }
                if (FAILED(hr) || !out) {
                    dwriteFactory_->CreateTextFormat(
                        L"Segoe UI", nullptr, weight, style, stretch, size, L"", &out);
                }
            }
        };

        createFormat(mainFamily, defaultDisplay,
                     DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_FONT_STYLE_NORMAL,
                     DWRITE_FONT_STRETCH_NORMAL, 13.5f * ts, textFormat_);
        createFormat(smallFamily, defaultSmall,
                     DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
                     DWRITE_FONT_STRETCH_NORMAL, 11.0f * ts, smallTextFormat_);
        createFormat(mainFamily, defaultDisplay,
                     DWRITE_FONT_WEIGHT_BOLD, DWRITE_FONT_STYLE_NORMAL,
                     DWRITE_FONT_STRETCH_NORMAL, 18.0f * ts, clockFormat_);
        createFormat(mainFamily, defaultDisplay,
                     DWRITE_FONT_WEIGHT_BOLD, DWRITE_FONT_STYLE_NORMAL,
                     DWRITE_FONT_STRETCH_NORMAL, 12.0f * ts, boldTextFormat_);
        createFormat(mainFamily, defaultDisplay,
                     DWRITE_FONT_WEIGHT_BOLD, DWRITE_FONT_STYLE_NORMAL,
                     DWRITE_FONT_STRETCH_NORMAL, 42.0f * ts, hugeTextFormat_);
        createFormat(mainFamily, defaultDisplay,
                     DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_FONT_STYLE_NORMAL,
                     DWRITE_FONT_STRETCH_NORMAL, 13.0f * ts, idleTextFormat_);
        createFormat(mainFamily, defaultDisplay,
                     DWRITE_FONT_WEIGHT_BOLD, DWRITE_FONT_STYLE_NORMAL,
                     DWRITE_FONT_STRETCH_NORMAL, 56.0f * ts, timeDashboardFormat_);
        createFormat(mainFamily, defaultDisplay,
                     DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_FONT_STYLE_NORMAL,
                     DWRITE_FONT_STRETCH_NORMAL, 16.0f * ts, dateDashboardFormat_);

        usingFluentIcons_ = false;
        ComPtr<IDWriteFontCollection> sysFonts;
        if (dwriteFactory_ && SUCCEEDED(dwriteFactory_->GetSystemFontCollection(&sysFonts, FALSE)) && sysFonts) {
            UINT32 fontIdx = 0;
            BOOL fontFound = FALSE;
            if (SUCCEEDED(sysFonts->FindFamilyName(L"Segoe Fluent Icons", &fontIdx, &fontFound)) && fontFound) {
                usingFluentIcons_ = true;
            }
        }

        const wchar_t* iconFontFamily = usingFluentIcons_ ? L"Segoe Fluent Icons" : L"Segoe MDL2 Assets";

        HRESULT hrIcon = dwriteFactory_->CreateTextFormat(
            iconFontFamily, nullptr,
            DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
            DWRITE_FONT_STRETCH_NORMAL, 16.0f, L"", &iconFormat_);
        if (FAILED(hrIcon) || !iconFormat_) {
            dwriteFactory_->CreateTextFormat(
                L"Segoe MDL2 Assets", nullptr,
                DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
                DWRITE_FONT_STRETCH_NORMAL, 16.0f, L"", &iconFormat_);
        }

        HRESULT hrPlay = dwriteFactory_->CreateTextFormat(
            iconFontFamily, nullptr,
            DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
            DWRITE_FONT_STRETCH_NORMAL, 18.0f, L"", &mediaPlayIconFormat_);
        if (FAILED(hrPlay) || !mediaPlayIconFormat_) {
            dwriteFactory_->CreateTextFormat(
                L"Segoe MDL2 Assets", nullptr,
                DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
                DWRITE_FONT_STRETCH_NORMAL, 18.0f, L"", &mediaPlayIconFormat_);
        }

        HRESULT hrNav = dwriteFactory_->CreateTextFormat(
            iconFontFamily, nullptr,
            DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
            DWRITE_FONT_STRETCH_NORMAL, 14.0f, L"", &mediaNavIconFormat_);
        if (FAILED(hrNav) || !mediaNavIconFormat_) {
            dwriteFactory_->CreateTextFormat(
                L"Segoe MDL2 Assets", nullptr,
                DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
                DWRITE_FONT_STRETCH_NORMAL, 14.0f, L"", &mediaNavIconFormat_);
        }

        if (textFormat_) {
            textFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        }
        if (smallTextFormat_) {
            smallTextFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        }
        if (boldTextFormat_) {
            boldTextFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            boldTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            // Match every other centered format: without this the text hugs the
            // top of its layout rect, which left the weather dashboard's city /
            // icon / temperature visually "stuck" near the top of the island.
            boldTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
        if (hugeTextFormat_) {
            hugeTextFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            hugeTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            hugeTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
        if (clockFormat_) {
            clockFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            clockFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            clockFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
        if (idleTextFormat_) {
            idleTextFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            idleTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            idleTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
        if (timeDashboardFormat_) {
            timeDashboardFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            timeDashboardFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            timeDashboardFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
        if (dateDashboardFormat_) {
            dateDashboardFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            dateDashboardFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            dateDashboardFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
        if (iconFormat_) {
            iconFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        }
        if (mediaPlayIconFormat_) {
            mediaPlayIconFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            mediaPlayIconFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            mediaPlayIconFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
        if (mediaNavIconFormat_) {
            mediaNavIconFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            mediaNavIconFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            mediaNavIconFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }

        if (fontFamily != lastFontFamily_) {
            marqueeTitleCache_.layout.Reset();
            marqueeArtistCache_.layout.Reset();
            marqueeAlbumCache_.layout.Reset();
        }

        // away so they pick up a new font / text size.

        // Collapsed lyric layouts were built from the old font; rebuild them.

        lastFontScale_ = scale;
        lastFontFamily_ = fontFamily;
    }

    void EnsureBrushes(const Settings& settings, const SharedState& state, double now) {
        D2D1_COLOR_F targetAccent = settings.customAccent;
        if (settings.accentMode == AccentMode::System) {
            targetAccent = GetSystemAccentColor();
        } else if (settings.accentMode == AccentMode::Auto && state.media.art) {
            // Already contrast-corrected when the art was decoded.
            targetAccent = state.media.art->sampledAccent;
        } else {
            // A custom or system accent was never checked against the island's
            // own background. That did not matter while every theme was dark,
            // but it does now that one is light: the default cyan sits at about
            // 1.6:1 on Porcelain. Corrected before the smoothing lerp so the
            // value is stable rather than re-derived every frame.
            targetAccent = EnsureContrastAgainstBackground(targetAccent, settings.pillBgColor);
        }

        // Smooth accent transition: exponential lerp toward target, ~300ms half-life.
        // On the very first frame (lastAccentTime_ < 0) snap immediately so there's
        // no fade-in from the default color on startup.
        if (lastAccentTime_ < 0.0) {
            currentAccent_ = targetAccent;
            lastAccentTime_ = now;
        } else {
            const double dt = std::max(0.0, std::min(now - lastAccentTime_, 0.1));  // cap at 100ms
            lastAccentTime_ = now;
            // k = 1 - exp(-dt / tau), tau ≈ 0.18s → reaches 95% in ~350ms
            const float k = 1.0f - static_cast<float>(std::exp(-dt / 0.18));
            currentAccent_.r += (targetAccent.r - currentAccent_.r) * k;
            currentAccent_.g += (targetAccent.g - currentAccent_.g) * k;
            currentAccent_.b += (targetAccent.b - currentAccent_.b) * k;
            currentAccent_.a = 1.0f;
        }

        const D2D1_COLOR_F accent = currentAccent_;

        if (!accentBrush_) target_->CreateSolidColorBrush(accent, &accentBrush_);
        else accentBrush_->SetColor(accent);

        if (!redBrush_) target_->CreateSolidColorBrush(D2D1::ColorF(1.0f, 0.27f, 0.27f, 1.0f), &redBrush_);

        // Use user-configured text colors.
        D2D1_COLOR_F primary = settings.textPrimaryColor;
        primary.a = 0.98f;
        if (!textBrush_) target_->CreateSolidColorBrush(primary, &textBrush_);
        else textBrush_->SetColor(primary);

        D2D1_COLOR_F secondary = settings.textSecondaryColor;
        secondary.a = 0.90f;
        if (!mutedBrush_) target_->CreateSolidColorBrush(secondary, &mutedBrush_);
        else mutedBrush_->SetColor(secondary);

        // Keep the authored alpha. An 8-digit #RRGGBBAA background is how a
        // translucent island is requested independently of the global pill
        // transparency slider; DrawPillSurface combines the two.
        pillBgColor_ = settings.pillBgColor;

        D2D1_COLOR_F tintColor = D2D1::ColorF(0.010f, 0.010f, 0.012f, settings.tintOpacity);
        if (!tintBrush_) target_->CreateSolidColorBrush(tintColor, &tintBrush_);
        else tintBrush_->SetColor(tintColor);

        if (!shadowBrush_) target_->CreateSolidColorBrush(D2D1::ColorF(0, 0, 0, 0.70f), &shadowBrush_);

        BuildMaterialTokens(settings);
    }

    // ── Premium material system ─────────────────────────────────────────────
    // Every surface in the island is built from one small token set so the whole
    // UI shares a single visual language. Tokens are recomputed once per frame
    // from the resolved theme, and adapt to background luminance so a light
    // custom background gets dark separators instead of washed-out white ones.
    struct MaterialTokens {
        D2D1_COLOR_F base{};          // the pill's own fill
        D2D1_COLOR_F raised{};        // inner cards, chips, wells
        D2D1_COLOR_F raisedStrong{};  // pressed / active chips
        D2D1_COLOR_F hairline{};      // 1px separators between content
        D2D1_COLOR_F stroke{};        // outer contour
        D2D1_COLOR_F shadow{};        // drop shadow tint
        D2D1_COLOR_F textPrimary{};
        D2D1_COLOR_F textSecondary{};
        D2D1_COLOR_F textTertiary{};
        D2D1_COLOR_F accent{};
        D2D1_COLOR_F accentSoft{};
        bool onDark = true;
        float opacity = 1.0f;
    };

    static D2D1_COLOR_F MixColor(const D2D1_COLOR_F& a, const D2D1_COLOR_F& b, float t) {
        return D2D1::ColorF(a.r + (b.r - a.r) * t,
                            a.g + (b.g - a.g) * t,
                            a.b + (b.b - a.b) * t,
                            a.a + (b.a - a.a) * t);
    }

    static D2D1_COLOR_F WithAlpha(D2D1_COLOR_F c, float alpha) {
        c.a = Clamp(alpha, 0.0f, 1.0f);
        return c;
    }

    // ── Cached Direct2D resources ───────────────────────────────────────────
    // Nothing below is created per frame once it has warmed up. Render thread only.
    struct LinearGradientSlot { ComPtr<ID2D1LinearGradientBrush> brush; uint64_t key = 0; };
    struct RadialGradientSlot { ComPtr<ID2D1RadialGradientBrush> brush; uint64_t key = 0; };

    struct ShapeKey {
        float l = 0, t = 0, r = 0, b = 0, radius = 0;
        bool notch = false;
        bool operator==(const ShapeKey& o) const {
            return l == o.l && t == o.t && r == o.r && b == o.b &&
                   radius == o.radius && notch == o.notch;
        }
    };
    struct ShapeEntry {
        ShapeKey key;
        ComPtr<ID2D1Geometry> geom;
        uint64_t lastUsed = 0;
    };
    static constexpr size_t kShapeCacheSize = 32;

    static uint32_t PackColor8(const D2D1_COLOR_F& c) {
        auto q = [](float v) { return static_cast<uint32_t>(Clamp(v, 0.0f, 1.0f) * 255.0f + 0.5f); };
        return (q(c.a) << 24) | (q(c.r) << 16) | (q(c.g) << 8) | q(c.b);
    }

    static uint64_t HashStops(const D2D1_GRADIENT_STOP* s, UINT32 n) {
        uint64_t h = 1469598103934665603ull;
        for (UINT32 i = 0; i < n; ++i) {
            h = (h ^ PackColor8(s[i].color)) * 1099511628211ull;
            h = (h ^ static_cast<uint64_t>(s[i].position * 1000.0f + 0.5f)) * 1099511628211ull;
        }
        return h;
    }

    // Call once per frame, right after BeginDraw().
    void BeginFrameResources() {
        brushPoolUsed_ = 0;
        layerPoolUsed_ = 0;
    }

    // Returns a brush that is unique for the rest of this frame. Colour and opacity are
    // reset, so a previous user's SetOpacity() can never leak into the next one.
    ID2D1SolidColorBrush* AcquireBrush(const D2D1_COLOR_F& color) {
        if (brushPoolUsed_ >= brushPool_.size()) {
            ComPtr<ID2D1SolidColorBrush> b;
            if (FAILED(target_->CreateSolidColorBrush(color, &b)) || !b) {
                return nullptr;
            }
            brushPool_.push_back(std::move(b));
        }
        ID2D1SolidColorBrush* brush = brushPool_[brushPoolUsed_++].Get();
        brush->SetColor(color);
        brush->SetOpacity(1.0f);
        return brush;
    }

    // Same idea for layers. Each Acquire is distinct within a frame, so nested
    // PushLayer calls are safe, and the layer's backing store is kept between frames.
    ID2D1Layer* AcquireLayer() {
        if (layerPoolUsed_ >= layerPool_.size()) {
            ComPtr<ID2D1Layer> l;
            if (FAILED(target_->CreateLayer(&l)) || !l) {
                return nullptr;
            }
            layerPool_.push_back(std::move(l));
        }
        return layerPool_[layerPoolUsed_++].Get();
    }

    void SetPersistentBrush(ComPtr<ID2D1SolidColorBrush>& brush, const D2D1_COLOR_F& c) {
        if (!brush) {
            target_->CreateSolidColorBrush(c, &brush);
        } else {
            brush->SetColor(c);
        }
    }

    // The collection + brush are rebuilt only when the stops change; start/end move per call.
    ID2D1LinearGradientBrush* UseLinearGradient(LinearGradientSlot& slot,
                                                const D2D1_GRADIENT_STOP* stops, UINT32 count,
                                                D2D1_POINT_2F start, D2D1_POINT_2F end) {
        const uint64_t key = HashStops(stops, count);
        if (!slot.brush || slot.key != key) {
            slot.brush.Reset();
            ComPtr<ID2D1GradientStopCollection> coll;
            if (FAILED(target_->CreateGradientStopCollection(stops, count, D2D1_GAMMA_2_2,
                                                             D2D1_EXTEND_MODE_CLAMP, &coll)) || !coll) {
                return nullptr;
            }
            if (FAILED(target_->CreateLinearGradientBrush(
                    D2D1::LinearGradientBrushProperties(start, end), coll.Get(), &slot.brush)) ||
                !slot.brush) {
                slot.brush.Reset();
                return nullptr;
            }
            slot.key = key;
        }
        slot.brush->SetStartPoint(start);
        slot.brush->SetEndPoint(end);
        return slot.brush.Get();
    }

    ID2D1RadialGradientBrush* UseRadialGradient(RadialGradientSlot& slot,
                                                const D2D1_GRADIENT_STOP* stops, UINT32 count,
                                                D2D1_POINT_2F center, float rx, float ry) {
        const uint64_t key = HashStops(stops, count);
        if (!slot.brush || slot.key != key) {
            slot.brush.Reset();
            ComPtr<ID2D1GradientStopCollection> coll;
            if (FAILED(target_->CreateGradientStopCollection(stops, count, D2D1_GAMMA_2_2,
                                                             D2D1_EXTEND_MODE_CLAMP, &coll)) || !coll) {
                return nullptr;
            }
            if (FAILED(target_->CreateRadialGradientBrush(
                    D2D1::RadialGradientBrushProperties(center, D2D1::Point2F(0, 0), rx, ry),
                    coll.Get(), &slot.brush)) ||
                !slot.brush) {
                slot.brush.Reset();
                return nullptr;
            }
            slot.key = key;
        }
        slot.brush->SetCenter(center);
        slot.brush->SetGradientOriginOffset(D2D1::Point2F(0, 0));
        slot.brush->SetRadiusX(rx);
        slot.brush->SetRadiusY(ry);
        return slot.brush.Get();
    }

    // Rounded-rect or notch geometry, cached by rect + radius. Returns a ref-counted
    // pointer, so a caller holding it is safe even if the entry is evicted meanwhile.
    ComPtr<ID2D1Geometry> GetShapeGeometry(D2D1_RECT_F rect, float radius, bool notch) {
        const ShapeKey key{rect.left, rect.top, rect.right, rect.bottom, radius, notch};
        ShapeEntry* victim = &shapeCache_[0];
        for (ShapeEntry& e : shapeCache_) {
            if (e.geom && e.key == key) {
                e.lastUsed = ++shapeClock_;
                return e.geom;
            }
            if (e.lastUsed < victim->lastUsed) {
                victim = &e;  // empty entries have lastUsed == 0, so they go first
            }
        }

        ComPtr<ID2D1Geometry> geom;
        if (notch) {
            ComPtr<ID2D1PathGeometry> path = CreateNotchGeometry(rect, radius);
            if (path) path.As(&geom);
        }
        if (!geom) {  // not a notch, or the notch failed: same fallback as before
            ComPtr<ID2D1RoundedRectangleGeometry> rr;
            if (SUCCEEDED(d2dFactory_->CreateRoundedRectangleGeometry(
                    D2D1::RoundedRect(rect, radius, radius), &rr)) && rr) {
                rr.As(&geom);
            }
        }
        if (!geom) return nullptr;

        victim->key = key;
        victim->geom = geom;
        victim->lastUsed = ++shapeClock_;
        return geom;
    }

    void ReleaseCachedResources() {
        brushPool_.clear();
        layerPool_.clear();
        brushPoolUsed_ = 0;
        layerPoolUsed_ = 0;
        raisedBrush_.Reset();
        raisedStrongBrush_.Reset();
        depthGrad_ = LinearGradientSlot{};
        trackGrad_ = LinearGradientSlot{};
        bloomGrad_ = RadialGradientSlot{};
        clockHaze_ = {};
        clockHalo_ = {};
        clockFur_ = {};
        for (auto& path : clockPaths_) path.Reset();
        swapGroupLayer_.Reset();
        for (ShapeEntry& e : shapeCache_) e = ShapeEntry{};
    }

    void BuildMaterialTokens(const Settings& settings) {
        MaterialTokens t;
        t.opacity = settingsOpacity_;
        t.base = pillBgColor_;

        // Light surfaces need dark scrims/edges, dark surfaces need light ones.
        const bool onDark = RelativeLuminance(t.base) < 0.45;
        t.onDark = onDark;

        const D2D1_COLOR_F white = D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f);
        const D2D1_COLOR_F black = D2D1::ColorF(0.0f, 0.0f, 0.0f, 1.0f);
        const D2D1_COLOR_F lift = onDark ? white : black;

        // Cards carry a slightly stronger fill than before. They used to be
        // outlined with a hairline ring, and losing that ring is what the fill
        // now has to compensate for so a card still reads as a distinct surface.
        t.raised = WithAlpha(lift, onDark ? 0.085f : 0.062f);
        t.raisedStrong = WithAlpha(lift, onDark ? 0.150f : 0.105f);
        t.hairline = WithAlpha(lift, onDark ? 0.100f : 0.085f);
        t.shadow = WithAlpha(black, 0.55f);

        t.stroke = settings.contourBorderColor;
        t.accent = currentAccent_;
        t.accentSoft = WithAlpha(currentAccent_, 0.18f);

        t.textPrimary = WithAlpha(settings.textPrimaryColor, 0.98f);
        t.textSecondary = WithAlpha(settings.textSecondaryColor, 0.88f);
        // Derived rather than configured, so a third tier always reads as
        // quieter than "secondary" whatever the user picked.
        t.textTertiary = WithAlpha(MixColor(settings.textSecondaryColor, t.base, 0.35f), 0.72f);

        material_ = t;
        SetPersistentBrush(raisedBrush_, t.raised);
        SetPersistentBrush(raisedStrongBrush_, t.raisedStrong);
    }

    void DrawPill(const SharedState& state, const Settings& settings, const Activity& activity,
                  D2D1_RECT_F rect, float scale, double now) {
        const float cx = (rect.left + rect.right) * 0.5f;
        const float cy = (rect.top + rect.bottom) * 0.5f;
        const float w = (rect.right - rect.left) * scale;
        const float h = (rect.bottom - rect.top) * scale;
        rect = D2D1::RectF(cx - w * 0.5f, cy - h * 0.5f, cx + w * 0.5f, cy + h * 0.5f);

        float radius = settings.w11Style ? 8.0f * settings.sizeScale : (rect.bottom - rect.top) * 0.5f;
        if (settings.notchStyle) {
            radius = 16.0f * settings.sizeScale;
        } else if (!settings.w11Style) {
            radius = std::min(radius, 44.0f * settings.sizeScale);
        }
        // A radius larger than half the height breaks on a thin strip.
        radius = std::min(radius, std::min(w, h) * 0.5f);

        // Strip mode: content fades in as the island grows out of the strip.
        const float contentAlpha = settings.stripMode
            ? SmoothStep01((h / std::max(0.05f, settings.sizeScale) - StripModeLayout::kContentFadeStart) /
                           StripModeLayout::kContentFadeSpan)
            : 1.0f;
        if (pillCount_ < DwmBackdrop::kMaxPills) {
            pillRects_[pillCount_] = rect;
            pillRadii_[pillCount_] = radius;
            ++pillCount_;
        }
        if (contentAlpha > 0.01f) {
            const float savedOpacity = settingsOpacity_;
            settingsOpacity_ = savedOpacity * contentAlpha;
            DrawSoftShadow(rect, radius, settings);
            settingsOpacity_ = savedOpacity;
        }

        DrawPillSurface(rect, radius, activity.kind, settings);

        if (activity.kind == IslandKind::BatteryLow) {
            const float pulse = 0.5f + 0.5f * std::sin(static_cast<float>(now * 2.0 * 3.14159265 * 2.1));
            redBrush_->SetOpacity(0.45f + 0.45f * pulse);
            DrawIslandShape(rect, radius, settings.w11Style, settings.notchStyle, redBrush_.Get(), 2.0f);
            redBrush_->SetOpacity(1.0f);
        }

        // No inner highlight ring here. A second bright hairline just inside the
        // contour read as a light rim tracing the whole island, which is exactly
        // the edge glow this design drops. The contour stroke alone defines the
        // silhouette now.

        D2D1_MATRIX_3X2_F oldTransform;
        target_->GetTransform(&oldTransform);
        D2D1_POINT_2F pillCenter = D2D1::Point2F((rect.left + rect.right) * 0.5f, (rect.top + rect.bottom) * 0.5f);
        target_->SetTransform(D2D1::Matrix3x2F::Scale(settings.sizeScale, settings.sizeScale, pillCenter) * oldTransform);

        float invScale = 1.0f / settings.sizeScale;
        float unW = (rect.right - rect.left) * invScale;
        float unH = (rect.bottom - rect.top) * invScale;
        D2D1_RECT_F unscaledRect = D2D1::RectF(pillCenter.x - unW * 0.5f, pillCenter.y - unH * 0.5f, pillCenter.x + unW * 0.5f, pillCenter.y + unH * 0.5f);

        // The strip itself draws no content; it fades in while the island opens.
        const bool drawContent = contentAlpha > 0.01f;
        ID2D1Layer* stripFadeLayer = nullptr;
        if (drawContent && contentAlpha < 0.995f) {
            stripFadeLayer = AcquireLayer();
            if (stripFadeLayer) {
                target_->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr,
                                                          D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                          D2D1::IdentityMatrix(), contentAlpha, nullptr,
                                                          D2D1_LAYER_OPTIONS_NONE),
                                   stripFadeLayer);
            }
        }

        if (drawContent) switch (activity.kind) {
            case IslandKind::Media:
                DrawMedia(state, unscaledRect, settings, now);
                break;
            case IslandKind::Volume:
                DrawVolume(state, unscaledRect, settings.sizeScale);
                break;
            case IslandKind::Brightness:
                DrawBrightness(state, unscaledRect);
                break;
            case IslandKind::CapsLock:
                DrawCapsLock(state, unscaledRect);
                break;
            case IslandKind::Device:
                DrawDevice(state, unscaledRect);
                break;
            case IslandKind::Timer:
                DrawTimer(state, unscaledRect);
                break;
            case IslandKind::BatteryLow:
                DrawBattery(state, unscaledRect);
                break;
            case IslandKind::MicMute:
                DrawMicMute(state, unscaledRect);
                break;
            case IslandKind::Idle:
            default:
                DrawIdleDashboard(state, unscaledRect, settings, now);
                break;
        }

        // ── Apple-style privacy indicator dots ───────────────────────────────
        // Green dot = camera in use, Orange dot = mic in use.
        // Drawn in top-right corner of pill, outside content area.
        if (drawContent) {
            DrawPrivacyDots(state, settings, unscaledRect, now, activity.kind);
        }
        if (stripFadeLayer) {
            target_->PopLayer();
        }

        target_->SetTransform(oldTransform);
    }

    // A real soft shadow, approximated by stacking concentric rounded shapes
    // with a quadratic alpha falloff. There is no GPU device here (this renders
    // to a DC-bound target for UpdateLayeredWindow), so a Gaussian blur effect
    // is not available -- but the render padding around the pill leaves room to
    // fake it convincingly and cheaply.
    void DrawSoftShadow(D2D1_RECT_F rect, float radius, const Settings& settings) {
        // The island sits on top of the backdrop, so a shadow here would darken the blur.
        if (!settings.dropShadow || settings.backdropMaterial != BackdropMaterial::None) {
            return;
        }

        const float spread = Clamp(14.0f * settings.sizeScale, 6.0f, kRenderPadY - 4.0f);
        const float yOffset = spread * 0.35f;
        constexpr int kSteps = 7;

        ID2D1SolidColorBrush* brush = AcquireBrush(material_.shadow);
        if (!brush) {
            return;
        }

        for (int i = kSteps; i >= 1; --i) {
            const float t = static_cast<float>(i) / static_cast<float>(kSteps);
            const float grow = spread * t;
            // Quadratic falloff keeps the core dense and the outer edge feathered.
            const float alpha = material_.shadow.a * (1.0f - t) * (1.0f - t) * 0.55f * settingsOpacity_;
            if (alpha <= 0.002f) {
                continue;
            }
            brush->SetOpacity(alpha);

            const D2D1_RECT_F shadowRect = D2D1::RectF(
                rect.left - grow, rect.top - grow * 0.55f + yOffset,
                rect.right + grow, rect.bottom + grow + yOffset);
            FillIslandShape(shadowRect, radius + grow, settings.w11Style,
                            settings.notchStyle, brush);
        }
        brush->SetOpacity(1.0f);
    }

    // Vertical depth shading. This used to open with a white sheen across the
    // top, which on a dark island read as a lit strip along the upper edge --
    // the same edge-glow look the rest of this design removes. What is left is
    // a single downward shade that grounds the surface without lighting any
    // edge: neutral at the top, gradually deeper toward the bottom.
    void FillSurfaceDepth(D2D1_RECT_F rect, float radius, bool strong) {
        const float h = rect.bottom - rect.top;
        if (h <= 2.0f) {
            return;
        }

        // Light backgrounds need less of it: the same alpha over near-white
        // turns into a visible grey wash rather than subtle depth.
        const float botA = (strong ? 0.085f : 0.060f) *
                           (material_.onDark ? 1.0f : 0.55f) * settingsOpacity_;

        // Stops are constant; `botA` is applied as brush opacity (identical result,
        // since every stop alpha was just a multiple of botA). One brush forever.
        static const D2D1_GRADIENT_STOP kStops[3] = {
            {0.0f,  D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f)},
            {0.45f, D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.25f)},
            {1.0f,  D2D1::ColorF(0.0f, 0.0f, 0.0f, 1.0f)},
        };
        ID2D1LinearGradientBrush* brush = UseLinearGradient(
            depthGrad_, kStops, 3,
            D2D1::Point2F(rect.left, rect.top), D2D1::Point2F(rect.left, rect.bottom));
        if (!brush) {
            return;
        }
        brush->SetOpacity(Clamp(botA, 0.0f, 1.0f));
        FillIslandShape(rect, radius, CurrentSettings()->w11Style, CurrentSettings()->notchStyle, brush);
    }

    // A wide, very soft accent wash bled in from the top of the surface. Driven
    // by the album-art accent, this is what makes the media surface feel alive
    // without tinting the whole pill.
    void FillAccentBloom(D2D1_RECT_F rect, float radius, float strength) {
        if (strength <= 0.01f) {
            return;
        }

        const float w = rect.right - rect.left;
        const float h = rect.bottom - rect.top;
        if (w <= 2.0f || h <= 2.0f) {
            return;
        }

        // Only the accent colour is baked into the stops. Strength is brush opacity, so
        // the gradient is rebuilt only while the accent is actually changing colour.
        const D2D1_COLOR_F a = material_.accent;
        const D2D1_GRADIENT_STOP stops[2] = {
            {0.0f, D2D1::ColorF(a.r, a.g, a.b, 1.0f)},
            {1.0f, D2D1::ColorF(a.r, a.g, a.b, 0.0f)},
        };
        const D2D1_POINT_2F center = D2D1::Point2F((rect.left + rect.right) * 0.5f, rect.top);
        ID2D1RadialGradientBrush* brush =
            UseRadialGradient(bloomGrad_, stops, 2, center, w * 0.75f, h * 1.15f);
        if (!brush) {
            return;
        }
        brush->SetOpacity(Clamp(strength * settingsOpacity_, 0.0f, 1.0f));
        FillIslandShape(rect, radius, CurrentSettings()->w11Style, CurrentSettings()->notchStyle, brush);
    }

    // Rounded inner card used by every dashboard, so panels across the media,
    // calendar, weather, hardware and file-tray surfaces match exactly.
    //
    // Fill only, no outline. Each card used to also get a hairline ring, and six
    // of those side by side in the hardware grid turned into a mesh of bright
    // edges competing with the content. The fill alpha in BuildMaterialTokens
    // was raised to carry the separation on its own.
    void DrawCard(D2D1_RECT_F rect, float radius, bool active = false) {
        ID2D1SolidColorBrush* fill = active ? raisedStrongBrush_.Get() : raisedBrush_.Get();
        if (fill) {
            target_->FillRoundedRectangle(D2D1::RoundedRect(rect, radius, radius), fill);
        }
    }

    // Accent-filled progress track shared by the scrubber, volume, battery and
    // timer, so "progress" looks the same everywhere.
    void DrawAccentTrack(D2D1_RECT_F track, float progress, float radius) {
        if (raisedStrongBrush_) {
            target_->FillRoundedRectangle(D2D1::RoundedRect(track, radius, radius), raisedStrongBrush_.Get());
        }

        const float span = (track.right - track.left) * Clamp(progress, 0.0f, 1.0f);
        if (span <= 0.5f) {
            return;
        }

        const D2D1_RECT_F fillRect = D2D1::RectF(track.left, track.top, track.left + span, track.bottom);

        const D2D1_GRADIENT_STOP stops[2] = {
            {0.0f, WithAlpha(MixColor(material_.accent, D2D1::ColorF(1, 1, 1, 1), 0.30f), 0.95f)},
            {1.0f, WithAlpha(material_.accent, 1.0f)},
        };
        if (ID2D1LinearGradientBrush* grad = UseLinearGradient(
                trackGrad_, stops, 2,
                D2D1::Point2F(fillRect.left, fillRect.top),
                D2D1::Point2F(fillRect.right, fillRect.top))) {
            target_->FillRoundedRectangle(D2D1::RoundedRect(fillRect, radius, radius), grad);
        }
    }

    void DrawPrivacyDots(const SharedState& state, const Settings& settings, D2D1_RECT_F rect, double now, IslandKind kind) {
        // Only the clock/player owns privacy dots and their mouse targets.
        // Transient system notices already have their own icon and labels.
        if (kind != IslandKind::Idle && kind != IslandKind::Media) return;
        const float height = rect.bottom - rect.top;
        if (height > 55.0f) return;

        const bool mic = state.system.micActive && settings.privacyDots && settings.privacyDotsMic;
        const bool cam = state.system.cameraActive && settings.privacyDots && settings.privacyDotsCam;
        const bool muted = MicMutedDotVisible(state, settings);
        const bool quick = settings.quickMic && (kind == IslandKind::Idle || kind == IslandKind::Media);
        if (!mic && !cam && !muted && !quick) return;

        const float dotR   = 4.0f;
        const float margin = 16.0f;
        const float dotY   = rect.top + (rect.bottom - rect.top) * 0.5f;

        const float x = rect.right - margin - dotR;

        if (quick || (!settings.quickMic && !cam && (mic || muted))) {
            // Remember the mic dot in client pixels: `rect` is unscaled around the
            // pill's centre, which the render transform scales by sizeScale.
            const float scale = settings.sizeScale > 0.05f ? settings.sizeScale : 1.0f;
            const float cx = (rect.left + rect.right) * 0.5f;
            const float cy = (rect.top + rect.bottom) * 0.5f;
            g_micDotHit.x = cx + (x - cx) * scale;
            g_micDotHit.y = cy + (dotY - cy) * scale;
            g_micDotHit.r = (quick ? 15.0f : 13.0f) * scale;
        }

        if (quick) {
            // Keep the action in the collapsed pill, independent of the microphone's activity.
            const auto ink = state.micMute.muted ? MicMutedColor() :
                (mic ? settings.privacyDotsMicHex : material_.textSecondary);
            auto* fill = AcquireBrush(WithAlpha(material_.textPrimary, g_quickMicHover ? 0.13f : 0.065f));
            auto* line = AcquireBrush(ink);
            if (fill) target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x, dotY), 12.f, 12.f), fill);
            if (line) {
                // Vector microphone: avoids fonts/glyph availability differences.
                const D2D1_RECT_F body = D2D1::RectF(x - 2.8f, dotY - 7.f, x + 2.8f, dotY + 1.8f);
                target_->DrawRoundedRectangle(D2D1::RoundedRect(body, 2.8f, 2.8f), line, 1.5f);
                target_->DrawLine(D2D1::Point2F(x-5.0f,dotY-1.f), D2D1::Point2F(x-5.0f,dotY+2.f), line,1.5f);
                target_->DrawLine(D2D1::Point2F(x+5.0f,dotY-1.f), D2D1::Point2F(x+5.0f,dotY+2.f), line,1.5f);
                target_->DrawLine(D2D1::Point2F(x-5.f,dotY+2.f),D2D1::Point2F(x,dotY+5.f),line,1.5f);
                target_->DrawLine(D2D1::Point2F(x+5.f,dotY+2.f),D2D1::Point2F(x,dotY+5.f),line,1.5f);
                target_->DrawLine(D2D1::Point2F(x,dotY+5.f),D2D1::Point2F(x,dotY+8.f),line,1.5f);
                if (state.micMute.muted) target_->DrawLine(D2D1::Point2F(x-7.f,dotY-7.f),D2D1::Point2F(x+7.f,dotY+7.f),line,1.6f);
            }
            if (cam) {
                if (auto* camera = AcquireBrush(settings.privacyDotsCamHex))
                    target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x+9.f,dotY-9.f), 2.6f,2.6f),camera);
            }
            return;
        }

        if (cam) {
            D2D1_COLOR_F camColor = settings.privacyDotsCamHex;
            camColor.a = settingsOpacity_;
            if (!camDotBrush_) target_->CreateSolidColorBrush(camColor, &camDotBrush_);
            else camDotBrush_->SetColor(camColor);

            if (camDotBrush_) {
                target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x, dotY), dotR, dotR), camDotBrush_.Get());
            }
        } else if (muted) {
            // Red mic with a slash: the microphone is muted. In "always" mode it pulses
            // while an app is trying to use the muted microphone.
            D2D1_COLOR_F red = MicMutedColor();
            red.a = settingsOpacity_;
            if (mic && settings.privacyDotsPulse && settings.micMutedDotMode == 2) {
                red.a *= 0.55f + 0.45f * (0.5f + 0.5f * static_cast<float>(std::sin(now * 4.0)));
            }
            ComPtr<ID2D1SolidColorBrush> redBrush;
            target_->CreateSolidColorBrush(red, &redBrush);
            if (!micOffFormat_ && dwriteFactory_) {
                // A small icon font just for this glyph, so it fits the dot's lane.
                dwriteFactory_->CreateTextFormat(
                    usingFluentIcons_ ? L"Segoe Fluent Icons" : L"Segoe MDL2 Assets", nullptr,
                    DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                    13.0f, L"", &micOffFormat_);
                if (micOffFormat_) {
                    micOffFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                    micOffFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                    micOffFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
                }
            }
            if (redBrush && micOffFormat_) {
                // E.g. a muted call: a red microphone with a slash (MicOff, EC54).
                const wchar_t* glyph = L"\uEC54";
                const D2D1_RECT_F box = D2D1::RectF(x - 9.0f, dotY - 9.0f, x + 9.0f, dotY + 9.0f);
                target_->DrawTextW(glyph, 1, micOffFormat_.Get(), box, redBrush.Get(),
                                   D2D1_DRAW_TEXT_OPTIONS_NONE);
            } else if (redBrush) {
                target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x, dotY), dotR, dotR), redBrush.Get());
            }
        } else if (mic) {
            D2D1_COLOR_F micColor = settings.privacyDotsMicHex;
            micColor.a = settingsOpacity_;
            if (!micDotBrush_) target_->CreateSolidColorBrush(micColor, &micDotBrush_);
            else micDotBrush_->SetColor(micColor);

            if (micDotBrush_) {
                target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x, dotY), dotR, dotR), micDotBrush_.Get());
            }
        }
    }

    ComPtr<ID2D1PathGeometry> CreateNotchGeometry(D2D1_RECT_F rect, float radius) {
        ComPtr<ID2D1PathGeometry> geom;
        if (FAILED(d2dFactory_->CreatePathGeometry(&geom))) return nullptr;

        ComPtr<ID2D1GeometrySink> sink;
        if (FAILED(geom->Open(&sink))) return nullptr;

        float r = std::min({radius, (rect.right - rect.left) * 0.5f, (rect.bottom - rect.top) * 0.5f});
        if (r < 0.0f) r = 0.0f;

        sink->BeginFigure(D2D1::Point2F(rect.left, rect.top), D2D1_FIGURE_BEGIN_FILLED);
        sink->AddLine(D2D1::Point2F(rect.right, rect.top));
        sink->AddLine(D2D1::Point2F(rect.right, rect.bottom - r));
        if (r > 0.0f) {
            sink->AddArc(D2D1::ArcSegment(
                D2D1::Point2F(rect.right - r, rect.bottom),
                D2D1::SizeF(r, r), 0.0f,
                D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
            sink->AddLine(D2D1::Point2F(rect.left + r, rect.bottom));
            sink->AddArc(D2D1::ArcSegment(
                D2D1::Point2F(rect.left, rect.bottom - r),
                D2D1::SizeF(r, r), 0.0f,
                D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
        } else {
            sink->AddLine(D2D1::Point2F(rect.left, rect.bottom));
        }
        sink->EndFigure(D2D1_FIGURE_END_CLOSED);
        sink->Close();

        return geom;
    }

    ComPtr<ID2D1Geometry> CreateIslandMaskGeometry(D2D1_RECT_F rect, float radius, bool notchStyle) {
        return GetShapeGeometry(rect, radius, notchStyle);
    }

    void FillIslandShape(D2D1_RECT_F rect, float radius, bool w11Style, bool notchStyle, ID2D1Brush* brush) {
        if (!brush) return;
        if (notchStyle) {
            ComPtr<ID2D1Geometry> geom = GetShapeGeometry(rect, radius, true);
            if (geom) {
                target_->FillGeometry(geom.Get(), brush);
                return;
            }
        }
        target_->FillRoundedRectangle(D2D1::RoundedRect(rect, radius, radius), brush);
    }

    void DrawIslandShape(D2D1_RECT_F rect, float radius, bool w11Style, bool notchStyle, ID2D1Brush* brush, float strokeWidth) {
        if (!brush) return;
        if (notchStyle) {
            auto geom = CreateNotchGeometry(rect, radius);
            if (geom) {
                target_->DrawGeometry(geom.Get(), brush, strokeWidth);
                return;
            }
        }
        target_->DrawRoundedRectangle(D2D1::RoundedRect(rect, radius, radius), brush, strokeWidth);
    }

    // The island's material, composed bottom-up:
    //   tint scrim -> base fill -> depth shading -> accent bloom -> contour
    // Each layer is individually subtle; together they give the pill depth
    // instead of the flat single-fill look it had before. Deliberately absent:
    // any bright rim, hairline or sheen tracing the island's edge.
    void DrawPillSurface(D2D1_RECT_F rect, float radius, IslandKind kind, const Settings& settings) {
        // The dark tint scrim exists to deepen an opaque background. With a real
        // backdrop enabled it would just mud up the blur, so it is skipped.
        if (tintBrush_ && settings.backdropMaterial == BackdropMaterial::None) {
            FillIslandShape(rect, radius, settings.w11Style, settings.notchStyle, tintBrush_.Get());
        }

        // Blur / acrylic and tint come from the DWM window below (see DwmBackdrop);
        // only the fill is drawn here.

        // User-defined pill background color. The authored alpha is combined
        // with the global pill transparency, so a plain 6-digit hex behaves
        // exactly as before (alpha 1.0) while #RRGGBBAA stays translucent.
        D2D1_COLOR_F bg = pillBgColor_;
        bg.a = Clamp(bg.a * settingsOpacity_, 0.0f, 1.0f);
        if (settings.backdropMaterial != BackdropMaterial::None) {
            // An opaque fill would hide the backdrop, so cap it.
            bg.a = std::min(bg.a, settings.backdropFillAlpha);
        }
        if (ID2D1SolidColorBrush* fillBrush = AcquireBrush(bg)) {
            FillIslandShape(rect, radius, settings.w11Style, settings.notchStyle, fillBrush);
        }

        if (settings.materialDepth) {
            FillSurfaceDepth(rect, radius, kind == IslandKind::Media || kind == IslandKind::Idle);

            // Media leans on the album-art accent; other surfaces get a whisper
            // of it so the whole UI still feels connected to what is playing.
            const float bloom = (kind == IslandKind::Media) ? 0.115f
                                : (kind == IslandKind::Idle) ? 0.055f
                                                             : 0.075f;
            FillAccentBloom(rect, radius, bloom * settings.accentBloom);
        }

        if (settings.contourBorderMode != ContourBorderMode::Borderless && settings.contourBorderEnabled) {
            D2D1_COLOR_F borderColor = settings.contourBorderColor;
            float strokeWidth = settings.w11Style ? 1.0f : 0.8f;

            if (settings.contourBorderMode == ContourBorderMode::Auto) {
                if (currentAccent_.a > 0.0f) {
                    borderColor = currentAccent_;
                    borderColor.a = std::min(1.0f, (kind == IslandKind::Idle ? 0.35f : 0.60f) * settingsOpacity_);
                    strokeWidth = 1.0f;
                } else {
                    borderColor.a = std::min(1.0f, borderColor.a * settingsOpacity_);
                }
            } else {
                borderColor.a = std::min(1.0f, borderColor.a * settingsOpacity_);
            }

            if (ID2D1SolidColorBrush* border = AcquireBrush(borderColor)) {
                D2D1_RECT_F borderRect = D2D1::RectF(rect.left + 0.5f, rect.top + 0.5f,
                                                     rect.right - 0.5f, rect.bottom - 0.5f);
                DrawIslandShape(borderRect, radius, settings.w11Style, settings.notchStyle, border, strokeWidth);
            }
        }
    }


    // All sized relative to `s` (the icon's box width) and centred on `c`, so a
    // single call site controls scale. Built from ellipses and rounded rects
    // rather than path geometry wherever possible, to keep per-frame allocation
    // down.


    // Small vector glyphs for weather and hardware cards.
    //   0 wind   1 thermometer   2 droplet
    //   3 cpu    4 memory        5 gpu       6 upload   7 download   8 disk
    void DrawMetricGlyph(D2D1_POINT_2F c, float s, int kind, ID2D1Brush* brush) {
        const float stroke = std::max(1.1f, 0.11f * s);

        // Arrow used by the upload/download glyphs; `dir` is -1 up, +1 down.
        auto drawArrow = [&](float dir) {
            target_->DrawLine(D2D1::Point2F(c.x, c.y - 0.38f * s * dir),
                              D2D1::Point2F(c.x, c.y + 0.34f * s * dir), brush, stroke);
            target_->DrawLine(D2D1::Point2F(c.x - 0.24f * s, c.y + 0.10f * s * dir),
                              D2D1::Point2F(c.x, c.y + 0.36f * s * dir), brush, stroke);
            target_->DrawLine(D2D1::Point2F(c.x + 0.24f * s, c.y + 0.10f * s * dir),
                              D2D1::Point2F(c.x, c.y + 0.36f * s * dir), brush, stroke);
        };

        switch (kind) {
            case 3: {  // cpu: chip body with pins on all four sides
                const D2D1_RECT_F body = D2D1::RectF(c.x - 0.28f * s, c.y - 0.28f * s,
                                                     c.x + 0.28f * s, c.y + 0.28f * s);
                target_->DrawRoundedRectangle(D2D1::RoundedRect(body, 0.07f * s, 0.07f * s), brush, stroke);
                const D2D1_RECT_F core = D2D1::RectF(c.x - 0.11f * s, c.y - 0.11f * s,
                                                     c.x + 0.11f * s, c.y + 0.11f * s);
                target_->FillRoundedRectangle(D2D1::RoundedRect(core, 0.03f * s, 0.03f * s), brush);
                for (int i = -1; i <= 1; ++i) {
                    const float o = static_cast<float>(i) * 0.15f * s;
                    target_->DrawLine(D2D1::Point2F(c.x + o, c.y - 0.28f * s), D2D1::Point2F(c.x + o, c.y - 0.42f * s), brush, stroke * 0.8f);
                    target_->DrawLine(D2D1::Point2F(c.x + o, c.y + 0.28f * s), D2D1::Point2F(c.x + o, c.y + 0.42f * s), brush, stroke * 0.8f);
                    target_->DrawLine(D2D1::Point2F(c.x - 0.28f * s, c.y + o), D2D1::Point2F(c.x - 0.42f * s, c.y + o), brush, stroke * 0.8f);
                    target_->DrawLine(D2D1::Point2F(c.x + 0.28f * s, c.y + o), D2D1::Point2F(c.x + 0.42f * s, c.y + o), brush, stroke * 0.8f);
                }
                break;
            }
            case 4: {  // memory: module with contact notches along the bottom
                const D2D1_RECT_F body = D2D1::RectF(c.x - 0.42f * s, c.y - 0.26f * s,
                                                     c.x + 0.42f * s, c.y + 0.22f * s);
                target_->DrawRoundedRectangle(D2D1::RoundedRect(body, 0.06f * s, 0.06f * s), brush, stroke);
                for (int i = -2; i <= 2; ++i) {
                    const float x = c.x + static_cast<float>(i) * 0.16f * s;
                    target_->DrawLine(D2D1::Point2F(x, c.y - 0.10f * s), D2D1::Point2F(x, c.y + 0.06f * s), brush, stroke * 0.85f);
                }
                target_->DrawLine(D2D1::Point2F(c.x - 0.20f * s, c.y + 0.34f * s),
                                  D2D1::Point2F(c.x + 0.20f * s, c.y + 0.34f * s), brush, stroke);
                break;
            }
            case 5: {  // gpu: board with a fan
                const D2D1_RECT_F body = D2D1::RectF(c.x - 0.44f * s, c.y - 0.24f * s,
                                                     c.x + 0.44f * s, c.y + 0.26f * s);
                target_->DrawRoundedRectangle(D2D1::RoundedRect(body, 0.06f * s, 0.06f * s), brush, stroke);
                target_->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(c.x - 0.14f * s, c.y + 0.01f * s), 0.15f * s, 0.15f * s), brush, stroke * 0.9f);
                target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(c.x - 0.14f * s, c.y + 0.01f * s), 0.045f * s, 0.045f * s), brush);
                target_->DrawLine(D2D1::Point2F(c.x + 0.16f * s, c.y - 0.10f * s), D2D1::Point2F(c.x + 0.32f * s, c.y - 0.10f * s), brush, stroke * 0.8f);
                target_->DrawLine(D2D1::Point2F(c.x + 0.16f * s, c.y + 0.04f * s), D2D1::Point2F(c.x + 0.32f * s, c.y + 0.04f * s), brush, stroke * 0.8f);
                break;
            }
            case 6:  // upload
                drawArrow(-1.0f);
                break;
            case 7:  // download
                drawArrow(1.0f);
                break;
            case 8: {  // disk: stacked platters
                for (int i = 0; i < 3; ++i) {
                    const float y = c.y - 0.22f * s + static_cast<float>(i) * 0.22f * s;
                    target_->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(c.x, y), 0.36f * s, 0.12f * s), brush, stroke * 0.9f);
                }
                break;
            }
            default:
                break;
        }
        if (kind >= 3) {
            return;
        }

        switch (kind) {
            case 0: {  // wind: three streaming lines
                const float lens[3] = {0.46f, 0.30f, 0.38f};
                for (int i = 0; i < 3; ++i) {
                    const float y = c.y + (-0.22f + 0.22f * static_cast<float>(i)) * s;
                    target_->DrawLine(D2D1::Point2F(c.x - 0.44f * s, y),
                                      D2D1::Point2F(c.x - 0.44f * s + lens[i] * s * 1.9f, y),
                                      brush, stroke);
                }
                break;
            }
            case 1: {  // thermometer
                const float w = 0.13f * s;
                const D2D1_RECT_F stem = D2D1::RectF(c.x - w, c.y - 0.42f * s, c.x + w, c.y + 0.12f * s);
                target_->FillRoundedRectangle(D2D1::RoundedRect(stem, w, w), brush);
                target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(c.x, c.y + 0.24f * s), 0.22f * s, 0.22f * s), brush);
                break;
            }
            case 2:
            default: {  // droplet: circle body with a tapered tip
                ComPtr<ID2D1PathGeometry> drop;
                if (SUCCEEDED(d2dFactory_->CreatePathGeometry(&drop)) && drop) {
                    ComPtr<ID2D1GeometrySink> sink;
                    if (SUCCEEDED(drop->Open(&sink)) && sink) {
                        sink->BeginFigure(D2D1::Point2F(c.x, c.y - 0.44f * s), D2D1_FIGURE_BEGIN_FILLED);
                        sink->AddBezier(D2D1::BezierSegment(
                            D2D1::Point2F(c.x + 0.34f * s, c.y - 0.02f * s),
                            D2D1::Point2F(c.x + 0.30f * s, c.y + 0.36f * s),
                            D2D1::Point2F(c.x, c.y + 0.38f * s)));
                        sink->AddBezier(D2D1::BezierSegment(
                            D2D1::Point2F(c.x - 0.30f * s, c.y + 0.36f * s),
                            D2D1::Point2F(c.x - 0.34f * s, c.y - 0.02f * s),
                            D2D1::Point2F(c.x, c.y - 0.44f * s)));
                        sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                        sink->Close();
                        target_->FillGeometry(drop.Get(), brush);
                    }
                }
                break;
            }
        }
    }

    // One line of text, ellipsized to `width`, vertically centred on `centerY`.
    // Load colour is *semantic*, not decorative: the accent while a component is
    // comfortable, amber under pressure, red when saturated. The previous design
    // assigned a fixed rainbow colour per metric, which carried no information
    // (CPU and NET UP were both green, GPU and NET DOWN both cyan) and fought the
    // album-art accent.
    D2D1_COLOR_F LoadStateColor(float fraction) const {
        if (fraction >= 0.90f) {
            return D2D1::ColorF(1.0f, 0.35f, 0.32f, 1.0f);
        }
        if (fraction >= 0.75f) {
            return D2D1::ColorF(1.0f, 0.69f, 0.13f, 1.0f);
        }
        return material_.accent;
    }

    // Compact V4 dashboards. Draw and hit-test share LiteLayout, and the outer
    // pill retains the original material, theme, scale and clipping.
    void LiteText(const std::wstring& text,D2D1_RECT_F box,bool secondary=false,bool small=false,
                  DWRITE_TEXT_ALIGNMENT align=DWRITE_TEXT_ALIGNMENT_LEADING,bool bold=false) {
        IDWriteTextFormat* fmt=bold?boldTextFormat_.Get():small?smallTextFormat_.Get():textFormat_.Get();
        if(!fmt)return;
        const auto oldAlign=fmt->GetTextAlignment();
        const auto oldParagraph=fmt->GetParagraphAlignment();
        fmt->SetTextAlignment(align);fmt->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        auto* brush=secondary?mutedBrush_.Get():textBrush_.Get();
        if(brush){
            brush->SetOpacity(secondary?.78f:.96f);
            target_->DrawTextW(text.c_str(),static_cast<UINT32>(text.size()),fmt,box,brush,D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }
        fmt->SetTextAlignment(oldAlign);fmt->SetParagraphAlignment(oldParagraph);
    }
    void DrawLiteIcon(wchar_t glyph,D2D1_RECT_F box,bool accent=false,bool disabled=false,bool compact=false){
        auto* fmt=compact?mediaNavIconFormat_.Get():iconFormat_.Get();
        if(!fmt)return;
        auto* ink=AcquireBrush(WithAlpha(accent?material_.accent:material_.textPrimary,
                                         (disabled?.42f:accent?.96f:.78f)*settingsOpacity_));
        if(!ink)return;
        const auto align=fmt->GetTextAlignment();
        const auto paragraph=fmt->GetParagraphAlignment();
        fmt->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        fmt->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        target_->DrawTextW(&glyph,1,fmt,box,ink,D2D1_DRAW_TEXT_OPTIONS_CLIP);
        fmt->SetTextAlignment(align);
        fmt->SetParagraphAlignment(paragraph);
    }
    void DrawLiteIconButton(wchar_t glyph,D2D1_POINT_2F c,float radius,bool accent){
        if(auto* bg=AcquireBrush(WithAlpha(material_.textPrimary,.085f*settingsOpacity_)))
            target_->FillEllipse(D2D1::Ellipse(c,radius,radius),bg);
        DrawLiteIcon(glyph,D2D1::RectF(c.x-radius,c.y-radius,c.x+radius,c.y+radius),accent,false,true);
    }
    void LiteHeader(D2D1_RECT_F r,const wchar_t* title){
        LiteText(title,D2D1::RectF(r.left+22.f,r.top+9.f,r.right-24.f,r.top+31.f),false,false,DWRITE_TEXT_ALIGNMENT_LEADING,true);
    }
    void DrawVolumeSpeaker(float x,float y,bool enabled,bool muted) {
        if (auto* ink = AcquireBrush(WithAlpha(material_.accent, enabled ? .94f : .38f))) {
            auto line = [&](float x1,float y1,float x2,float y2) {
                target_->DrawLine({x+x1,y+y1},{x+x2,y+y2},ink,1.45f);
            };
            line(-5,-2,-3,-2); line(-5,-2,-5,2); line(-5,2,-3,2);
            line(-3,2,0,4.5f); line(-3,-2,0,-4.5f); line(0,-4.5f,0,4.5f);
            if (muted) {
                line(2,-2,6,2); line(2,2,6,-2);
            } else {
                line(2,-3,4.5f,-1.3f); line(4.5f,-1.3f,4.5f,1.3f); line(4.5f,1.3f,2,3);
            }
        }
    }
    void DrawVolumeRail(float start,float end,float y,float fraction,bool enabled,bool muted) {
        fraction=Clamp(fraction,0.f,1.f);
        DrawAccentTrack({start,y-2.f,end,y+2.f},enabled&&!muted?fraction:0.f,2.f);
        if (auto* thumb=AcquireBrush(WithAlpha(material_.textPrimary,enabled&&!muted?.95f:.5f))) {
            const float x=start+fraction*(end-start);
            target_->FillEllipse(D2D1::Ellipse({x,y},4.1f,4.1f),thumb);
        }
    }
    void DrawLiteMediaVolume(const SharedState& state, D2D1_RECT_F r) {
        const float width=r.right-r.left,height=r.bottom-r.top;
        if (!MediaLayout::VolumeFits(width,height)) return;
        const auto v=MediaLayout::MakeVolumeLayout(width);
        if (!g_tabAnimating.load()) g_liteVolumePaintAt=GetTickCount64();
        const float y=r.top+v.y, start=r.left+v.trackStart,end=r.left+v.trackEnd;
        const bool muted=state.system.volumeMuted,enabled=static_cast<bool>(g_endpointVolume);
        DrawVolumeSpeaker(r.left+v.mute,y,enabled,muted);
        DrawVolumeRail(start,end,y,state.system.volumePercent/100.f,enabled,muted);
        LiteText(enabled?std::to_wstring(state.system.volumePercent)+L"%":L"—",
                 {start,y+5.f,end,y+21.f},!enabled||muted,true,DWRITE_TEXT_ALIGNMENT_CENTER);
    }
    void DrawCompactPlaybackButton(bool playing,D2D1_RECT_F r,float x,float y,float scale){
        if(auto* ink=AcquireBrush(WithAlpha(material_.accent,.92f))){
            auto line=[&](float x1,float y1,float x2,float y2){
                target_->DrawLine(D2D1::Point2F(x+x1,y+y1),D2D1::Point2F(x+x2,y+y2),ink,1.8f);
            };
            // Same action glyph as the expanded transport: pause when playing, play when paused.
            if(playing){line(-2.6f,-5.3f,-2.6f,5.3f);line(2.6f,-5.3f,2.6f,5.3f);}
            else{line(-4.2f,-5.3f,4.2f,0.f);line(4.2f,0.f,-4.2f,5.3f);line(-4.2f,5.3f,-4.2f,-5.3f);}
        }
        if(r.bottom-r.top<=55.f)
            g_compactPlayHit=PlayerHitInClient(r,x,y,10.f,scale);
    }
    void DrawControlSwitch(float right,float cy,bool on,bool available){
        const auto rail=D2D1::RectF(right-25.f,cy-7.f,right,cy+7.f);
        if(auto* fill=AcquireBrush(WithAlpha(on?material_.accent:material_.textPrimary,
                                            available?(on?.26f:.10f):.05f)))
            target_->FillRoundedRectangle(D2D1::RoundedRect(rail,7.f,7.f),fill);
        if(auto* knob=AcquireBrush(WithAlpha(on?material_.accent:material_.textPrimary,
                                            available?(on?.96f:.54f):.24f)))
            target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(on?right-7.f:right-18.f,cy),4.f,4.f),knob);
    }
    void DrawLiteControls(const SharedState& state,D2D1_RECT_F r,const LiteUtilitySnapshot& data){
        LiteHeader(r,L"Управление");
        auto radioLabel=[&](int v){return v<0?(data.radiosReady?L"Нет доступа":L"Проверка…"):v?L"Включён":L"Выключен";};
        struct Cell{const wchar_t* title;std::wstring status;int glyph;bool on;bool available;};
        const bool micOk=static_cast<bool>(g_micEndpointVolume);
        const Cell cells[]={
            {L"Wi-Fi",radioLabel(data.wifi),0,data.wifi==1,data.wifi>=0},
            {L"Bluetooth",radioLabel(data.bluetooth),1,data.bluetooth==1,data.bluetooth>=0},
            {L"Микрофон",micOk?L"":L"Нет входа",2,micOk&&!state.micMute.muted,micOk},
            {L"Не беспокоить",data.dnd<0?L"Настройки Windows":data.dnd?L"Включён":L"Выключен",3,data.dnd==1,true},
            {L"Яркость",data.brightness<0?L"Недоступно":std::to_wstring(data.brightness)+L"%",4,false,data.brightness>=0}
        };
        const float cw=(r.right-r.left-LiteLayout::left-LiteLayout::right-LiteLayout::gap)*.5f;
        for(int i=0;i<static_cast<int>(ARRAYSIZE(cells));++i){
            const auto& cell=cells[i];
            const bool brightness=i==4;
            const float x=r.left+LiteLayout::left+(i%2)*(cw+LiteLayout::gap);
            const float y=r.top+LiteLayout::top+(i/2)*(LiteLayout::row+LiteLayout::gap);
            const float width=brightness?r.right-LiteLayout::right-x:cw;
            const auto box=D2D1::RectF(x,y,x+width,y+LiteLayout::row);
            DrawCard(box,8.f);
            constexpr wchar_t symbols[]={L'\uE701',L'\uE702',L'\uE720',L'\uE7ED',L'\uE706'};
            const auto glyph=cell.glyph==2&&cell.available&&!cell.on?L'\uEC54':symbols[cell.glyph];
            if(brightness){
                DrawLiteIcon(glyph,D2D1::RectF(x+8,y+2,x+27,y+18),false,!cell.available,true);
                LiteText(cell.title,D2D1::RectF(x+33,y+1,x+width-49,y+19),!cell.available,true);
                if(cell.available){
                    const auto track=LiteLayout::MakeBrightnessTrack(r.right-r.left);
                    const bool dragging=g_litePressed.kind==LiteHitKind::Brightness;
                    const float fraction=dragging?g_litePressed.fraction:data.brightness/100.f;
                    const auto percent=std::to_wstring(std::lround(fraction*100.f))+L"%";
                    LiteText(percent,D2D1::RectF(x+width-43,y+1,x+width-10,y+19),false,true,DWRITE_TEXT_ALIGNMENT_TRAILING);
                    const float xl=r.left+track.left,xr=r.left+track.right,cy=r.top+track.center;
                    DrawAccentTrack(D2D1::RectF(xl,cy-2.f,xr,cy+2.f),fraction,2.f);
                    if(auto* thumb=AcquireBrush(WithAlpha(dragging?material_.accent:material_.textPrimary,.96f)))
                        target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(xl+(xr-xl)*fraction,cy),4.f,4.f),thumb);
                }else{
                    LiteText(cell.status,D2D1::RectF(x+33,y+17,x+width-8,y+34),true,true);
                }
                continue;
            }
            DrawLiteIcon(glyph,D2D1::RectF(x+8,y+1,x+27,y+LiteLayout::row-1),cell.on,!cell.available,true);
            const float textEnd=x+cw-40.f;
            const bool showStatus=!cell.status.empty();
            LiteText(cell.title,D2D1::RectF(x+33,showStatus?y+1:y,textEnd,showStatus?y+18:y+LiteLayout::row),
                     !cell.available,true);
            if(showStatus)
                LiteText(cell.status,D2D1::RectF(x+33,y+17,textEnd,y+34),true,true);
            if(i==3&&data.dnd<0)
                DrawLiteIcon(L'\uE76C',D2D1::RectF(x+cw-34,y,x+cw-8,y+LiteLayout::row),false,false,true);
            else DrawControlSwitch(x+cw-10,y+17.5f,cell.on,cell.available);
        }
        if(!data.status.empty())LiteText(data.status,D2D1::RectF(r.left+22,r.top+160,r.right-28,r.top+175),true,true,DWRITE_TEXT_ALIGNMENT_TRAILING);
    }
    void DrawLiteMixer(const SharedState& state,D2D1_RECT_F r,const LiteUtilitySnapshot& data){
        LiteHeader(r,L"Микшер звука");
        if(!data.mixerReady){LiteText(L"Получение аудиосеансов…",D2D1::RectF(r.left+22,r.top+55,r.right-22,r.bottom-25),true);return;}
        const int count=static_cast<int>(data.mixer.size());
        if(count<=1) LiteText(L"Запустите звук в приложении, чтобы настроить его отдельно.",
                              D2D1::RectF(r.left+30,r.top+82,r.right-29,r.top+125),true,true);
        g_liteMixerFirst=ClampInt(g_liteMixerFirst,0,std::max(0,count-LiteLayout::mixerCount));
        for(int j=0;j<LiteLayout::mixerCount && j+g_liteMixerFirst<count;++j){
            const auto& item=data.mixer[j+g_liteMixerFirst];
            const bool master=item.id==L"$master";
            const bool available=!master||static_cast<bool>(g_endpointVolume);
            const int percent=master?state.system.volumePercent:item.percent;
            const bool muted=master?state.system.volumeMuted:item.muted;
            const float y=r.top+LiteLayout::mixerTop+j*LiteLayout::mixerRow;
            const float cy=y+LiteLayout::mixerRow*.5f;
            const float left=r.left+LiteLayout::mixerTrackStart,right=r.right-LiteLayout::mixerEnd;
            const auto rowBox=D2D1::RectF(r.left+22,y+1,r.right-24,y+LiteLayout::mixerRow-2);
            if(master)DrawCard(rowBox,8.f,true);
            else if(auto* rule=AcquireBrush(WithAlpha(material_.textPrimary,.10f)))
                target_->DrawLine(D2D1::Point2F(rowBox.left+4,rowBox.bottom),D2D1::Point2F(rowBox.right-4,rowBox.bottom),rule,1.f);
            if(item.icon){
                DrawBitmapPixels(*item.icon,{r.left+31.f,cy-8.5f,r.left+48.f,cy+8.5f},
                                 mixerIcons_[j],mixerIconGenerations_[j],1.f);
            }else{
                DrawLiteIcon(master?L'\uE770':L'\uE8D6',
                             {r.left+29,y,r.left+49,y+LiteLayout::mixerRow},master,!available,true);
            }
            LiteText(item.name,D2D1::RectF(r.left+55,y,r.left+LiteLayout::mixerTrackStart-7,y+LiteLayout::mixerRow),!available,true);
            DrawAccentTrack(D2D1::RectF(left,cy-2,right,cy+2),!available||muted?0.f:percent/100.f,2.f);
            if(auto* b=AcquireBrush(WithAlpha(material_.textPrimary,available&&!muted?.95f:.38f))){
                const float v=left+(right-left)*percent/100.f;
                target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(v,cy),4.f,4.f),b);
            }
            LiteText(available?std::to_wstring(percent)+L"%":L"—",D2D1::RectF(right+5,y,r.right-48,y+LiteLayout::mixerRow),muted||!available,true,DWRITE_TEXT_ALIGNMENT_CENTER);
            const float iconX=r.right-LiteLayout::mixerMuteCenterInset;
            DrawLiteIcon(muted||!available?L'\uE74F':L'\uE767',
                         {iconX-10.f,cy-10.f,iconX+10.f,cy+10.f},false,!available,true);
        }
        if(count>LiteLayout::mixerCount)
            LiteText(std::to_wstring(g_liteMixerFirst+1)+L"–"+std::to_wstring(std::min(count,g_liteMixerFirst+LiteLayout::mixerCount))+L" / "+std::to_wstring(count),
                     D2D1::RectF(r.left+180,r.top+9,r.right-24,r.top+31),true,true,DWRITE_TEXT_ALIGNMENT_TRAILING);
    }
    void DrawLiteDevices(const SharedState& state,D2D1_RECT_F r,const LiteUtilitySnapshot& data){
        LiteHeader(r,L"Устройства");
        if(data.devicesRefreshing)
            LiteText(L"Обновление…",D2D1::RectF(r.left+180,r.top+9,r.right-25,r.top+30),true,true,DWRITE_TEXT_ALIGNMENT_TRAILING);
        const int count=static_cast<int>(data.devices.size());
        g_liteDeviceFirst=ClampInt(g_liteDeviceFirst,0,std::max(0,count-1));
        const bool headset=count>0&&std::any_of(data.devices[g_liteDeviceFirst].parts.begin(),data.devices[g_liteDeviceFirst].parts.end(),[](int p){return p>=0;});
        if(!count){
            LiteText(data.devicesRefreshing||!data.devicesReady?L"Получение Bluetooth-устройств…":L"Нет доступных данных о подключённых Bluetooth-устройствах",
                     D2D1::RectF(r.left+22,r.top+45,r.right-25,r.top+132),true,true,DWRITE_TEXT_ALIGNMENT_CENTER);
        }
        if(headset){
            const auto& d=data.devices[g_liteDeviceFirst];
            const auto card=D2D1::RectF(r.left+22,r.top+35,r.right-23,r.top+137);
            DrawCard(card,8.f);
            DrawBluetoothCategoryIcon(D2D1::RectF(card.left+5,card.top+2,card.left+34,card.top+31),BluetoothDeviceCategory::Headphones);
            LiteText(d.name,D2D1::RectF(card.left+39,card.top+2,card.right-80,card.top+30));
            LiteText(d.nearby?L"BLE ≈":d.percent>=0?std::to_wstring(d.percent)+L"%":L"",
                D2D1::RectF(card.right-78,card.top+2,card.right-8,card.top+30),true,true,DWRITE_TEXT_ALIGNMENT_TRAILING);
            const float w=(card.right-card.left)/3.f;
            const wchar_t* labels[]={L"Левый",L"Правый",L"Кейс"};
            for(int j=0;j<3;++j){
                const float x=card.left+j*w;
                LiteText(labels[j],D2D1::RectF(x,card.top+35,x+w,card.top+58),true,true,DWRITE_TEXT_ALIGNMENT_CENTER);
                const int percent=d.parts[j];
                std::wstring value=percent<0?L"—":(d.nearby?L"≈":L"")+std::to_wstring(percent)+L"%";
                if(percent>=0&&(d.charging&(1u<<j)))value+=L" ⚡";
                LiteText(value,D2D1::RectF(x,card.top+54,x+w,card.top+79),percent<0,false,DWRITE_TEXT_ALIGNMENT_CENTER);
                if(percent>=0)DrawAccentTrack(D2D1::RectF(x+14,card.top+84,x+w-14,card.top+88),percent/100.f,2.f);
            }
        }
        for(int i=0;!headset&&i<LiteLayout::deviceCount&&i+g_liteDeviceFirst<count;++i){
            const auto& d=data.devices[i+g_liteDeviceFirst];
            const float y=r.top+35.f+i*34.f;
            const auto card=D2D1::RectF(r.left+22,y,r.right-23,y+30.f);
            DrawCard(card,7.f);
            DrawBluetoothCategoryIcon(D2D1::RectF(card.left+3,card.top,card.left+31,card.bottom),
                                     d.headphone?BluetoothDeviceCategory::Headphones:BluetoothDeviceCategory::Generic);
            LiteText(d.name,D2D1::RectF(card.left+35,y,card.right-93,y+30),false,true);
            LiteText(d.percent>=0?std::to_wstring(d.percent)+L"%":data.devicesRefreshing?L"Получение…":L"Нет данных",
                     D2D1::RectF(card.right-89,y,card.right-9,y+30),d.percent<0,true,DWRITE_TEXT_ALIGNMENT_TRAILING);
        }
        const float y=r.top+143;
        const auto card=D2D1::RectF(r.left+22,y,r.right-23,y+30);
        DrawCard(card,7.f);
        LiteText(L"Ноутбук",D2D1::RectF(card.left+12,y,card.right-96,y+30));
        const int percent=data.laptop;
        LiteText(percent>=0&&percent<=100?std::to_wstring(percent)+L"%":L"Нет данных",
                 D2D1::RectF(card.right-91,y,card.right-10,y+30),false,true,DWRITE_TEXT_ALIGNMENT_TRAILING);
    }
    void DrawLitePage(LitePage page,const SharedState& state,D2D1_RECT_F rect,const Settings& settings){
        if(page==LitePage::System){DrawHardwareMonitorDashboard(state,rect,settings,1.f);return;}
        if(!g_tabAnimating.load()&&page==SelectedLitePage(settings))g_liteUiPaintAt=GetTickCount64();
        const auto data=LiteUtilityCopy();
        if(page==LitePage::Controls)DrawLiteControls(state,rect,data);
        else if(page==LitePage::Mixer)DrawLiteMixer(state,rect,data);
        else if(page==LitePage::Devices)DrawLiteDevices(state,rect,data);
    }

    void DrawHardwareMonitorDashboard(const SharedState& state, D2D1_RECT_F rect, const Settings& settings, float scale) {
        (void)settings;

        const float padX = 22.0f * scale;

        // Header, left aligned to match the File Tray and weather dashboards.
        textBrush_->SetOpacity(0.96f);
        const wchar_t* hwTitle = L"Состояние системы";
        if (boldTextFormat_) {
            boldTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            target_->DrawTextW(hwTitle, static_cast<UINT32>(wcslen(hwTitle)), boldTextFormat_.Get(),
                               D2D1::RectF(rect.left + padX, rect.top + 12.0f * scale,
                                           rect.right - padX, rect.top + 30.0f * scale),
                               textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
            boldTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        }

        wchar_t cpuBuf[32], ramBuf[40], gpuBuf[32], upBuf[32], downBuf[32], diskBuf[32];
        swprintf_s(cpuBuf, L"%d%%", state.system.cpuPercent);
        swprintf_s(ramBuf, L"%.1f / %.1f GB", state.system.memoryUsedGB, state.system.memoryTotalGB);
        if (state.system.gpuPercent >= 0) {
            swprintf_s(gpuBuf, L"%d%%", state.system.gpuPercent);
        } else {
            wcscpy_s(gpuBuf, L"—");
        }
        swprintf_s(upBuf, L"%.1f Mbps", state.system.netUpMbps);
        swprintf_s(downBuf, L"%.1f Mbps", state.system.netDownMbps);
        const int diskUsed = 100 - state.system.diskFreePercent;
        if (state.system.diskActivityPercent >= 0)
            swprintf_s(diskBuf, L"%d%%", state.system.diskActivityPercent);
        else wcscpy_s(diskBuf, L"—");
        wchar_t diskLabel[40];
        swprintf_s(diskLabel, L"ДИСК · ЗАНЯТО %d%%", diskUsed);

        const float ramFraction = (state.system.memoryTotalGB > 0.01f)
            ? Clamp(state.system.memoryUsedGB / state.system.memoryTotalGB, 0.0f, 1.0f)
            : -1.0f;

        struct HwMetric {
            int glyph;
            const wchar_t* label;
            const wchar_t* value;
            float fraction;  // negative means "no meaningful 0-100 scale"
        };

        // Network throughput has no natural ceiling, so those two cards get no
        // load bar rather than a bar against an invented maximum.
        const HwMetric metrics[6] = {
            {3, L"ЦП",      cpuBuf,  Clamp(state.system.cpuPercent / 100.0f, 0.0f, 1.0f)},
            {6, L"ОТПРАВКА",   upBuf,   -1.0f},
            {4, L"ОЗУ",      ramBuf,  ramFraction},
            {7, L"ПРИЁМ", downBuf, -1.0f},
            {5, L"ГПУ",      gpuBuf,  state.system.gpuPercent >= 0
                                          ? Clamp(state.system.gpuPercent / 100.0f, 0.0f, 1.0f)
                                          : -1.0f},
            {8, diskLabel, diskBuf, state.system.diskActivityPercent >= 0 ? state.system.diskActivityPercent / 100.0f : -1.0f},
        };

        // 2 x 3 grid of cards. Cards give the grid its structure, so the old
        // full-height centre divider is gone.
        const float colGap = 7.0f * scale;
        const float colW = (rect.right - rect.left - padX * 2.0f - colGap-2.f*scale) * 0.5f;
        const float rowH = 35.0f * scale;
        const float rowGap = 7.0f * scale;
        const float gridTop = rect.top + 39.0f * scale;

        for (int i = 0; i < 6; ++i) {
            const HwMetric& m = metrics[i];
            const int col = i % 2;
            const int row = i / 2;

            const float cardLeft = rect.left + padX + static_cast<float>(col) * (colW + colGap);
            const float cardTop = gridTop + static_cast<float>(row) * (rowH + rowGap);
            const D2D1_RECT_F card = D2D1::RectF(cardLeft, cardTop, cardLeft + colW, cardTop + rowH);

            DrawCard(card, 9.0f * scale);

            const bool hasBar = m.fraction >= 0.0f;
            const D2D1_COLOR_F tint = hasBar ? LoadStateColor(m.fraction) : material_.accent;

            if (ID2D1SolidColorBrush* glyphBrush = AcquireBrush(WithAlpha(tint, 0.85f * settingsOpacity_))) {
                DrawMetricGlyph(D2D1::Point2F(card.left + 16.0f * scale, card.top + 15.0f * scale),
                                15.0f * scale, m.glyph, glyphBrush);
            }

            const float textLeft = card.left + 30.0f * scale;
            const float textRight = card.right - 9.0f * scale;

            // Label sits above the value rather than sharing a line with it.
            // A single "Label: value" line collides once localized -- German
            // "Luftfeuchte" or Russian "Влажность" leave no room for the number.
            // The three bands (label / value / bar) are kept adjacent but
            // non-overlapping so nothing clips into its neighbour.
            if (smallTextFormat_) {
                smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                mutedBrush_->SetOpacity(0.60f);
                target_->DrawTextW(m.label, static_cast<UINT32>(wcslen(m.label)), smallTextFormat_.Get(),
                                   D2D1::RectF(textLeft, card.top + 2.0f * scale,
                                               textRight, card.top + 15.0f * scale),
                                   mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
                smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
            }

            if (textFormat_) {
                textFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                textFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                textBrush_->SetOpacity(0.95f);
                // Without a bar the value takes the band the bar would have
                // used, so the two card shapes stay optically balanced.
                const float valueBottom = hasBar ? card.top + 27.0f * scale : card.bottom - 4.0f * scale;
                target_->DrawTextW(m.value, static_cast<UINT32>(wcslen(m.value)), textFormat_.Get(),
                                   D2D1::RectF(textLeft, card.top + 15.0f * scale, textRight, valueBottom),
                                   textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
                textFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
            }

            if (hasBar) {
                const D2D1_RECT_F track = D2D1::RectF(textLeft, card.bottom - 6.0f * scale,
                                                      textRight, card.bottom - 3.5f * scale);
                ComPtr<ID2D1SolidColorBrush> trackBrush;
                if (SUCCEEDED(target_->CreateSolidColorBrush(material_.raisedStrong, &trackBrush)) && trackBrush) {
                    target_->FillRoundedRectangle(D2D1::RoundedRect(track, 1.25f * scale, 1.25f * scale), trackBrush.Get());
                }

                const float span = (track.right - track.left) * m.fraction;
                if (span > 0.5f) {
                    if (ID2D1SolidColorBrush* fillBrush = AcquireBrush(WithAlpha(tint, 0.95f))) {
                        target_->FillRoundedRectangle(
                            D2D1::RoundedRect(D2D1::RectF(track.left, track.top, track.left + span, track.bottom),
                                              1.25f * scale, 1.25f * scale),
                            fillBrush);
                    }
                }
            }
        }

        textBrush_->SetOpacity(0.96f);
        mutedBrush_->SetOpacity(0.75f);
    }

    void DrawTimeDashboard(const SharedState& state, D2D1_RECT_F rect, const Settings& settings, double now, float scale, SYSTEMTIME& local) {
        (void)now;
        const bool micActive = state.system.micActive && settings.privacyDots && settings.privacyDotsMic;
        const bool camActive = state.system.cameraActive && settings.privacyDots && settings.privacyDotsCam;
        const bool micMuted = MicMutedDotVisible(state, settings);
        const bool privacy = micActive || camActive || micMuted;
        const float w = rect.right - rect.left, h = rect.bottom - rect.top;
        D2D1_MATRIX_3X2_F original;
        target_->GetTransform(&original);
        // The parent clips this landscape to the current pill, notch or rounded rectangle.
        const auto scene = D2D1::Matrix3x2F::Scale(w / 380.f, h / 184.f) *
                           D2D1::Matrix3x2F::Translation(rect.left, rect.top) * original;
        target_->SetTransform(scene);
        const bool night = local.wHour < 6 || local.wHour >= 19;
        const bool twilight = !night && (local.wHour < 8 || local.wHour >= 17);
        const bool dark = material_.onDark;
        const auto base = material_.base;
        const auto ink = material_.textPrimary;
        const int character = kClockCharacterIds[g_clockCharacter.load()];
        const auto skyColor = character == 4 ? 0xC2405D : character == 3 ? 0x5E58C9
                            : character == 5 ? (night ? 0x633DDC : twilight ? 0x9B50D7 : 0x335BEE)
                            : (night ? 0x7173FA : twilight ? 0xFA7796 : 0x32B8FA);
        const auto sky = MixColor(D2D1::ColorF(static_cast<UINT32>(skyColor)),
                                  material_.accent, 0.23f);
        const auto light = D2D1::ColorF(character == 4 ? 0xFF933B : character == 5 ? 0x50FFF0 : night ? 0x98E7FF : twilight ? 0xFFAD60 : 0xFFDA65);
        const auto orb = D2D1::Point2F(291, privacy ? 73 : 82);
        auto* paint = AcquireBrush(ink);
        auto dot = [&](float x, float y, float r, D2D1_COLOR_F color) {
            if (!paint) return;
            paint->SetColor(color);
            target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x,y), r,r), paint);
        };
        if (settings.clockAccentGlow) {
            const D2D1_GRADIENT_STOP haze[] = {
                {0, WithAlpha(sky, dark ? .70f : .37f)}, {.55f, WithAlpha(sky, .27f)}, {1, WithAlpha(sky, 0)}};
            if (auto* brush = UseRadialGradient(clockHaze_, haze, 3, D2D1::Point2F(288,141), 335,193))
                target_->FillRectangle(D2D1::RectF(0,0,380,184), brush);
            const D2D1_GRADIENT_STOP glow[] = {
                {0, WithAlpha(light, .84f)}, {.34f, WithAlpha(light, .32f)}, {1, WithAlpha(light, 0)}};
            if (auto* brush = UseRadialGradient(clockHalo_, glow, 3, orb, 87,87))
                target_->FillEllipse(D2D1::Ellipse(orb,87,87), brush);
        }
        // Build the three ridgelines and character once, in dashboard coordinates.
        auto shape = [&](int index, auto trace) -> ID2D1PathGeometry* {
            auto& path = clockPaths_[index];
            if (!path && d2dFactory_) {
                ComPtr<ID2D1PathGeometry> fresh;
                ComPtr<ID2D1GeometrySink> sink;
                if (SUCCEEDED(d2dFactory_->CreatePathGeometry(&fresh)) && SUCCEEDED(fresh->Open(&sink))) {
                    trace(sink.Get());
                    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                    if (SUCCEEDED(sink->Close())) path = std::move(fresh);
                }
            }
            return path.Get();
        };
        const auto silver = D2D1::ColorF(dark ? 0xE4FAFF : 0x263F72);
        if (paint) {
            if (night || character >= 3) {
                for (auto p : {D2D1::Point2F(45,33), {106,19}, {158,34}, {211,18}, {227,108},
                               {254,29}, {315,16}, {355,44}, {280,113}, {346,117}, {301,46},
                               {178,25}, {248,77}, {217,55}, {310,101}, {74,28}}) {
                    dot(p.x,p.y,.85f,WithAlpha(silver,.58f));
                }
                for (auto p : {D2D1::Point2F(235,43), {336,52}, {248,112}, {331,31}}) {
                    paint->SetColor(WithAlpha(silver,.90f));
                    target_->DrawLine({p.x-2.5f,p.y},{p.x+2.5f,p.y},paint,1);
                    target_->DrawLine({p.x,p.y-3.5f},{p.x,p.y+3.5f},paint,1);
                    dot(p.x,p.y,1.25f,silver);
                }
            }
            const auto motion = g_clockReaction;
            const float t = motion.progress;
            constexpr float pi = 3.14159265f;
            const float pulse = t < 1.f ? std::sin(pi*t) : 0.f;
            const float wave = pulse * std::sin((motion.hourly ? 8.f : 4.f)*pi*t);
            const float jump = motion.hourly ? std::fabs(std::sin(2*pi*t))*pulse : pulse;
            if (motion.hourly) {
                // Twelve rays mark the hour. Leave the pagination dots clear.
                paint->SetColor(WithAlpha(light,.86f*pulse));
                for (int i=0; i<12; ++i) {
                    const float angle = i*pi/6 + .32f*t;
                    const float dx=std::cos(angle), dy=std::sin(angle);
                    const float r=50+8*t;
                    target_->DrawLine({orb.x+r*dx,orb.y+r*dy},
                        {orb.x+(r+7*pulse)*dx,orb.y+(r+7*pulse)*dy},paint,1.75f);
                }
            }
            // Ease from the preceding minute, including 59 -> 00.
            paint->SetColor(WithAlpha(ink, dark ? .24f : .32f));
            target_->DrawEllipse(D2D1::Ellipse(orb,48,48),paint,.85f);
            for (int i=0; i<60; ++i) {
                const float a = i * 0.104719755f;
                const float x = std::sin(a), y = -std::cos(a);
                const bool major = i % 5 == 0;
                paint->SetColor(WithAlpha(ink, major ? .77f : .32f));
                const float r = major ? 40.f : 43.f;
                target_->DrawLine({orb.x+r*x,orb.y+r*y},{orb.x+45*x,orb.y+45*y},paint,major ? 1.5f : .9f);
            }
            const float rise = character == 3 ? 4.f*pulse : 0.f;
            const auto face = D2D1::Matrix3x2F::Translation(orb.x,orb.y+1-rise) * scene;
            target_->SetTransform(face);
            const auto cream = D2D1::ColorF(night ? 0xF0FFFF : 0xFFF8E2);
            auto oval = [&](float x,float y,float rx,float ry,D2D1_COLOR_F color) {
                paint->SetColor(color);
                target_->FillEllipse(D2D1::Ellipse({x,y},rx,ry),paint);
            };
            auto rounded = [&](float x, float y, float width, float height, float radius, D2D1_COLOR_F color) {
                paint->SetColor(color);
                target_->FillRoundedRectangle(D2D1::RoundedRect({x,y,x+width,y+height},radius,radius),paint);
            };
            if (character == 5) {
                // Two moons advance to their next positions every minute. Each path
                // completes a whole number of revolutions per hour, including 59 -> 00.
                const float eased = t*t*(3.f-2.f*t);
                const float minute = local.wMinute - 1.f + eased;
                const float phase = motion.preview ? local.wMinute*pi/6.f + eased*2*pi
                                                   : minute*pi/6.f + (motion.hourly ? eased*2*pi : 0.f);
                const auto ringColor = D2D1::ColorF(0xFCE1FF);
                const auto edge = D2D1::ColorF(0xC58CFF);
                target_->SetTransform(D2D1::Matrix3x2F::Rotation(-26.f + 4.f*wave) * face);
                auto ring = [&](float rx, float ry, float width, D2D1_COLOR_F color) {
                    paint->SetColor(color);
                    target_->DrawEllipse(D2D1::Ellipse({0,0},rx,ry),paint,width);
                };
                ring(40,12,5,WithAlpha(edge,.34f));
                ring(39,11,3,edge);
                ring(43,14,.85f,ringColor);
                const D2D1_GRADIENT_STOP atmosphere[] = {
                    {0,D2D1::ColorF(0xEEFFFF)}, {.23f,D2D1::ColorF(0x71FFE6)},
                    {.55f,D2D1::ColorF(0x22BADB)}, {.81f,D2D1::ColorF(0x3954BB)},
                    {.94f,D2D1::ColorF(0x31246F)}, {1,D2D1::ColorF(0x694DD1)}};
                if (auto* globe = UseRadialGradient(clockFur_,atmosphere,6,{-7,-14},33,39))
                    target_->FillEllipse(D2D1::Ellipse({0,0},24,24),globe);
                else dot(0,0,24,D2D1::ColorF(0x22BADB));
                // Curved upper cloud bands follow the round limb.
                auto* clouds = shape(7,[](ID2D1GeometrySink* s) {
                    s->BeginFigure({-22,-9},D2D1_FIGURE_BEGIN_FILLED);
                    s->AddBezier({{-10,-1},{14,-3},{22,-9}});
                    s->AddBezier({{16,0},{-13,3},{-22,-9}});
                });
                if (clouds) {
                    paint->SetColor(WithAlpha(cream,.43f));
                    target_->FillGeometry(clouds,paint);
                    const auto tilted = D2D1::Matrix3x2F::Rotation(-26.f + 4.f*wave)*face;
                    target_->SetTransform(D2D1::Matrix3x2F::Scale(.77f,.62f) *
                        D2D1::Matrix3x2F::Translation(0,-10)*tilted);
                    target_->FillGeometry(clouds,paint);
                    target_->SetTransform(tilted);
                }
                ring(24,24,1,WithAlpha(cream,.69f));
                // Only the near half of the rings crosses the lit hemisphere.
                auto* arc = shape(8,[](ID2D1GeometrySink* s) {
                    s->BeginFigure({-39,0},D2D1_FIGURE_BEGIN_FILLED);
                    s->AddBezier({{-39,17},{39,17},{39,0}});
                    s->AddBezier({{36,11},{-36,11},{-39,0}});
                });
                if (arc) {
                    paint->SetColor(WithAlpha(D2D1::ColorF(0x21194A),.44f));
                    const auto tilted = D2D1::Matrix3x2F::Rotation(-26.f + 4.f*wave)*face;
                    target_->SetTransform(D2D1::Matrix3x2F::Translation(0,2)*tilted);
                    target_->FillGeometry(arc,paint);
                    target_->SetTransform(tilted);
                    paint->SetColor(ringColor);
                    target_->FillGeometry(arc,paint);
                    target_->SetTransform(D2D1::Matrix3x2F::Scale(1.10f,1.27f)*tilted);
                    paint->SetColor(WithAlpha(edge,.78f));
                    target_->FillGeometry(arc,paint);
                }
                target_->SetTransform(face);
                auto moon = [&](float a, float radius, float size, D2D1_COLOR_F color) {
                    const float x=radius*std::cos(a), y=radius*std::sin(a);
                    dot(x,y,size+2+pulse,WithAlpha(color,.24f));
                    dot(x,y,size,color);
                    dot(x-size*.28f,y-size*.28f,size*.45f,cream);
                };
                moon(phase+2.50f,28.5f,2.85f,D2D1::ColorF(0xCFA4FF));
                moon(-phase*2.f+.46f,29.f,2.35f,D2D1::ColorF(0x91FFFC));
            } else if (character == 3) {
                // A little spacewalker with a gold visor and a raised glove.
                const auto suit = D2D1::ColorF(0xEEF6FF);
                const auto seam = D2D1::ColorF(0x7890C0);
                const auto navy = D2D1::ColorF(0x17274B);
                const auto gold = D2D1::ColorF(0xFFAE57);
                rounded(-21,-2,42,26,6,seam);
                for (float side : {-1.f,1.f}) {
                    target_->SetTransform(D2D1::Matrix3x2F::Scale(side,1.f)*face);
                    rounded(3,19,11,15,4,suit);
                    rounded(3,27,11,3,1,seam);
                    rounded(3,31,13,5,2,navy);
                    rounded(25,-15,7,14,3,seam);
                    rounded(28,-12,4,8,2,gold);
                }
                target_->SetTransform(face);
                rounded(-16,6,32,21,7,suit);
                rounded(-14,22,28,3,1.5f,seam);
                rounded(-8,12,16,9,2,navy);
                rounded(-5,14,6,2,1,D2D1::ColorF(0x50EFE8));
                dot(4,16,1.6f,gold);
                target_->SetTransform(D2D1::Matrix3x2F::Rotation(30+31*pulse+18*wave,{16,11})*face);
                rounded(13,-2,9,21,4,suit);
                rounded(13,5,9,3,1,gold);
                oval(18,0,5.3f,6,suit);
                oval(23,2,2.2f,3.5f,suit);
                target_->SetTransform(D2D1::Matrix3x2F::Rotation(24,{-15,10})*face);
                rounded(-21,6,9,18,4,suit);
                rounded(-21,16,9,3,1,gold);
                target_->SetTransform(face);
                oval(0,-8,27.5f,24,seam);
                oval(0,-10,27,23,suit);
                rounded(-23,-25,46,34,15,navy);
                rounded(-21.5f,-24,43,31,14,gold);
                const D2D1_GRADIENT_STOP glass[] = {{0,D2D1::ColorF(0xFFDA82)},
                    {.28f,D2D1::ColorF(0xE18256)},{.56f,D2D1::ColorF(0x6E4058)},{1,D2D1::ColorF(0x201E43)}};
                if (auto* visor = UseRadialGradient(clockFur_,glass,4,{-13,-21},35,28))
                    target_->FillRoundedRectangle(D2D1::RoundedRect({-20,-22,20,5},13,13),visor);
                rounded(-10,-11,3.7f,8,1.85f,cream);
                rounded(6,-11,3.7f,8,1.85f,cream);
                rounded(-14,-18,10,2,1,WithAlpha(cream,.68f));
                rounded(10,-17,6,1.3f,.65f,cream);
                rounded(12.35f,-19.5f,1.3f,6.5f,.65f,cream);
                dot(-1,-3,1.45f,cream);
            } else if (character == 4) {
                // Split the disk at the horizon so its near edge crosses the shadow.
                target_->SetTransform(D2D1::Matrix3x2F::Rotation(-16+12*wave)*face);
                const auto hot = D2D1::ColorF(0xFFF5C1);
                const auto flame = D2D1::ColorF(0xFF7C32);
                const auto shadow = D2D1::ColorF(0x070512);
                const D2D1_GRADIENT_STOP corona[] = {{0,shadow},{.46f,shadow},{.5f,hot},
                    {.56f,flame},{.72f,WithAlpha(flame,.35f)},{1,WithAlpha(flame,0)}};
                if (auto* halo = UseRadialGradient(clockFur_,corona,6,{0,0},40,40))
                    target_->FillEllipse(D2D1::Ellipse({0,0},40,40),halo);
                auto ring = [&](float rx,float ry,float width,D2D1_COLOR_F color) {
                    paint->SetColor(color);
                    target_->DrawEllipse(D2D1::Ellipse({0,0},rx,ry),paint,width);
                };
                ring(26,25,.8f,WithAlpha(flame,.85f));
                ring(22.5f,22,1.25f,hot);
                ring(39,5,3,WithAlpha(flame,.5f));
                ring(42,4.3f,1,flame);
                dot(0,0,19.5f,shadow);
                ring(18.7f,18.7f,.8f,WithAlpha(hot,.94f));
                // The narrow bright edge bows down across the near side.
                oval(0,1,42,4.1f,WithAlpha(flame,.58f));
                oval(0,1,42,2.65f,flame);
                oval(0,.6f,42,1.6f,hot);
                oval(-5,.2f,36,.72f,cream);
                dot(-34,2,1.3f,hot);
                if (pulse>0) {
                    const float orbit = t*pi*(motion.hourly ? 4.f : 2.f);
                    for (int i=0; i<8; ++i) {
                        const float phase = orbit-.08f*i;
                        dot(39*std::cos(phase), 6*std::sin(phase), 2.4f-.2f*i,
                            WithAlpha(cream,pulse*(1.f-.11f*i)));
                    }
                }
                dot(30,-10,1.2f,hot);
                dot(-24,-16,1.1f,hot);
            } else {
                auto* cat = shape(3, [](ID2D1GeometrySink* s) {
                    s->BeginFigure({-31,-6},D2D1_FIGURE_BEGIN_FILLED);
                    s->AddBezier({{-32,-15},{-30,-30},{-26,-31}});
                    s->AddBezier({{-22,-33},{-15,-25},{-11,-22}});
                    s->AddBezier({{-4,-24},{4,-24},{11,-22}});
                    s->AddBezier({{15,-25},{22,-33},{26,-31}});
                    s->AddBezier({{30,-30},{32,-15},{31,-6}});
                    s->AddBezier({{40,16},{22,27},{0,27}});
                    s->AddBezier({{-22,27},{-40,16},{-31,-6}});
                });
                const auto fur = D2D1::ColorF(night ? 0x80DFF1 : twilight ? 0xFFAC98 : 0xFFCE76);
                const auto iris = D2D1::ColorF(night ? 0x172552 : 0x522C43);
                const D2D1_GRADIENT_STOP coat[] = {
                    {0,cream}, {.56f,WithAlpha(MixColor(cream,fur,.37f),1)}, {1,fur}};
                if (cat) {
                    auto* fill = UseRadialGradient(clockFur_,coat,3,{-6,-13},47,42);
                    paint->SetColor(cream);
                    target_->FillGeometry(cat,fill ? static_cast<ID2D1Brush*>(fill) : paint);
                    paint->SetColor(WithAlpha(dark ? cream : iris,.52f));
                    target_->DrawGeometry(cat,paint,1.1f);
                }
                auto* ear = shape(4,[](ID2D1GeometrySink* s) {
                    s->BeginFigure({17,-20},D2D1_FIGURE_BEGIN_FILLED);
                    s->AddBezier({{26,-30},{26,-28},{26,-13}});
                    s->AddBezier({{23,-16},{20,-18},{17,-20}});
                });
                auto* smile = shape(5,[](ID2D1GeometrySink* s) {
                    s->BeginFigure({0,7},D2D1_FIGURE_BEGIN_FILLED);
                    s->AddBezier({{1,11},{5,11},{6,7}});
                    s->AddBezier({{4,9},{2,9},{0,5}});
                });
                for (float side : {-1.f,1.f}) {
                    target_->SetTransform(D2D1::Matrix3x2F::Scale(side,1.f)*face);
                    paint->SetColor(D2D1::ColorF(0xFF9BAD));
                    if (ear) target_->FillGeometry(ear,paint);
                    paint->SetColor(iris);
                    if (smile) target_->FillGeometry(smile,paint);
                    const float blink = side>0 || motion.hourly
                        ? std::max(0.f,1.f-std::fabs(jump-.99f)*5.f) : 0.f;
                    oval(13,1,3.85f,6.4f-5.4f*blink,iris);
                    dot(13-side,1-2.8f*(1-blink),1.32f,WithAlpha(cream,1-blink));
                    oval(21,8,4.6f,2.7f,D2D1::ColorF(0xFF91A6,.86f));
                    oval(15,26,8,6,WithAlpha(iris,.20f));
                    oval(15,24,7.7f,6,cream);
                    oval(13,27,.7f,1.8f,fur);
                    oval(17,27,.7f,1.8f,fur);
                }
                target_->SetTransform(face);
                oval(0,5,2.1f,1.45f,iris);
                const auto mark = D2D1::ColorF(night ? 0x5172BF : 0xF68A41);
                if (night) {
                    auto* crescent = shape(6,[](ID2D1GeometrySink* s) {
                        s->BeginFigure({0,-18},D2D1_FIGURE_BEGIN_FILLED);
                        s->AddBezier({{-8,-17},{-4,-6},{2,-9}});
                        s->AddBezier({{4,-10},{5,-11},{5,-13}});
                        s->AddBezier({{1,-11},{-2,-15},{0,-18}});
                    });
                    paint->SetColor(mark);
                    if (crescent) target_->FillGeometry(crescent,paint);
                } else {
                    dot(0,-13,3.4f,mark);
                    for (int n=0;n<8;++n) dot(std::cos(n*.785398f)*5.6f,-13+std::sin(n*.785398f)*5.6f,.75f,mark);
                }
            }
            target_->SetTransform(scene);
            const D2D1_POINT_2F hills[][10] = {
                {{0,143},{43,133},{113,161},{174,152},{227,145},{263,130},{289,141},{339,114},{370,125},{380,119}},
                {{0,132},{27,136},{73,153},{121,149},{202,169},{238,148},{259,150},{315,132},{349,151},{380,137}},
                {{0,150},{52,143},{121,174},{153,162},{212,170},{254,161},{303,145},{329,152},{362,139},{380,135}}};
            for (int i=0;i<3;++i) {
                auto* ridge = shape(i,[&](ID2D1GeometrySink* s) {
                    s->BeginFigure({0,184},D2D1_FIGURE_BEGIN_FILLED);
                    s->AddLines(hills[i],10);
                    s->AddLine({380,184});
                });
                paint->SetColor(WithAlpha(MixColor(sky,base,i==0 ? .18f : i==1 ? .50f : .84f), .93f));
                if (ridge) target_->FillGeometry(ridge,paint);
            }

            // Paint both markers last so orbiting artwork and the horizon cannot
            // cover them. Separate radii keep them legible even at twelve o'clock.
            const float step = motion.preview ? 1.f : std::min(1.f,t*(motion.hourly ? 5.f : 2.5f));
            const float dialMinute = local.wMinute - 1.f + step*step*(3.f-2.f*step);
            const float minuteAngle = dialMinute * pi / 30.f;
            const float hourAngle = ((local.wHour % 12) + dialMinute / 60.f) * pi / 6.f;
            const float mx = orb.x + 48.f*std::sin(minuteAngle);
            const float my = orb.y - 48.f*std::cos(minuteAngle);
            const float hx = orb.x + 38.f*std::sin(hourAngle);
            const float hy = orb.y - 38.f*std::cos(hourAngle);
            dot(mx,my,6+4*pulse,WithAlpha(ink,.22f));
            dot(mx,my,3.2f+pulse,ink);
            const auto gold = D2D1::ColorF(0xFFBE42);
            dot(hx,hy,6.4f,WithAlpha(gold,.20f));
            dot(hx,hy,4.65f,D2D1::ColorF(0x482907,.94f));
            dot(hx,hy,3.55f,gold);
            dot(hx-.85f,hy-1.f,1.3f,D2D1::ColorF(0xFFF2B3));
        }
        // Keep the locale's time intact. Only style a trailing AM/PM marker separately.
        auto timeText = FormatIslandTime(local, settings.clockFollowSystem, settings.use24HourClock, settings.showSeconds);
        const auto dateText = FormatIslandDate(local, settings.dateFormat, L"dddd, MMMM d");
        std::wstring suffix;
        if (timeText.size()>3 && (timeText.ends_with(L" AM") || timeText.ends_with(L" PM"))) {
            suffix = timeText.substr(timeText.size()-2);
            timeText.resize(timeText.size()-3);
        }
        auto line = [&](const std::wstring& str, IDWriteTextFormat* fmt, float x, float y, float width,
                        float maxHeight, D2D1_COLOR_F color) -> float {
            if (!fmt || !paint || str.empty() || !dwriteFactory_) return 0;
            ComPtr<IDWriteTextLayout> layout;
            if (FAILED(dwriteFactory_->CreateTextLayout(str.c_str(),static_cast<UINT32>(str.size()),fmt,4096,200,&layout))) return 0;
            layout->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            layout->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            layout->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
            DWRITE_TEXT_METRICS tm{};
            if (FAILED(layout->GetMetrics(&tm)) || tm.width<=0 || tm.height<=0) return 0;
            const float k = std::min({1.f,width/tm.width,maxHeight/tm.height});
            target_->SetTransform(D2D1::Matrix3x2F::Scale(k,k) *
                                  D2D1::Matrix3x2F::Translation(x-k*tm.left,y-k*(tm.top+tm.height*.5f)) * scene);
            paint->SetColor(color);
            target_->DrawTextLayout({0,0},layout.Get(),paint);
            target_->SetTransform(scene);
            return tm.width*k;
        };
        const float shift = privacy ? -10.f : 0.f;
        const float ty = (settings.dateFirst ? 97.f : 66.f)+shift;
        const float dy = (settings.dateFirst ? 51.f : 113.f)+shift;
        const float span = line(timeText,timeDashboardFormat_.Get(),29,ty,suffix.empty()?202.f:167.f,80,ink);
        if (!suffix.empty()) {
            line(suffix,dateDashboardFormat_.Get(),36+span,ty+9,31,23,
                    dark ? MixColor(light,ink,.44f) : ink);
        }
        line(dateText,dateDashboardFormat_.Get(),32,dy,196,23,WithAlpha(ink,.83f));
        target_->SetTransform(original);

        if (camActive || micActive || micMuted) {
            std::wstring label;
            D2D1_COLOR_F dotColor;

            auto shortName = [&](const std::wstring& name) {
                size_t keep = camActive && micActive ? 12 : 23;
                if (name.size() <= keep) return name;
                if (IS_HIGH_SURROGATE(name[keep-1])) --keep;
                return name.substr(0,keep) + L"…";
            };
            if (camActive && micActive) {
                dotColor = settings.privacyDotsCamHex;
                if (!state.system.cameraApp.empty() && !state.system.micApp.empty() && state.system.cameraApp == state.system.micApp) {
                    label = shortName(state.system.cameraApp) + L": камера и микрофон";
                } else if (!state.system.cameraApp.empty() && !state.system.micApp.empty()) {
                    label = shortName(state.system.cameraApp) + L" & " + shortName(state.system.micApp) + L": камера и микрофон";
                } else if (!state.system.cameraApp.empty()) {
                    label = shortName(state.system.cameraApp) + L": камера и микрофон";
                } else if (!state.system.micApp.empty()) {
                    label = shortName(state.system.micApp) + L": камера и микрофон";
                } else {
                    label = L"Камера и микрофон активны";
                }
            } else if (camActive) {
                dotColor = settings.privacyDotsCamHex;
                if (!state.system.cameraApp.empty()) {
                    label = shortName(state.system.cameraApp) + L": камера";
                } else {
                    label = L"Камера активна";
                }
            } else {
                dotColor = micMuted ? MicMutedColor() : settings.privacyDotsMicHex;
                if (micActive && !state.system.micApp.empty()) {
                    label = shortName(state.system.micApp) + L": микрофон";
                } else if (micActive) {
                    label = L"Микрофон активен";
                } else {
                    label = L"Микрофон выключен";
                }
                if (micActive && micMuted) {
                    label += L" (выкл.)";
                }
            }
            if (camActive && micActive && micMuted) {
                label += L" (микрофон выкл.)";
            }

            // Bound the badge to the silhouette even for long application names.
            if (paint && dwriteFactory_) {
                auto* fmt = smallTextFormat_ ? smallTextFormat_.Get() : textFormat_.Get();
                ComPtr<IDWriteTextLayout> badge;
                if (fmt && SUCCEEDED(dwriteFactory_->CreateTextLayout(label.c_str(),
                    static_cast<UINT32>(label.size()),fmt,2048,40,&badge))) {
                    DWRITE_TEXT_METRICS tm{};
                    badge->GetMetrics(&tm);
                    const float bw = std::min(310.f,tm.width+30.f);
                    const float bx = (380.f-bw)*.5f;
                    target_->SetTransform(scene);
                    paint->SetColor(WithAlpha(base,.95f));
                    target_->FillRoundedRectangle(D2D1::RoundedRect({bx,143,bx+bw,167},12,12),paint);
                    dot(bx+12,155,3.5f,dotColor);
                    line(label,fmt,bx+21,155,bw-30,18,ink);
                    target_->SetTransform(original);
                }
            }
        }

        if (settings.media && !privacy)
            LiteText(L"Ничего не играет", {rect.left+30.f,rect.top+h*.76f,
                      rect.left+w*.54f,rect.top+h*.90f},true,true);
        textBrush_->SetOpacity(0.96f);
        mutedBrush_->SetOpacity(0.75f);
    }

    void DrawIdleDashboard(const SharedState& state, D2D1_RECT_F rect, const Settings& settings,
                           double now) {
        if (!clockFormat_) return;

        // Clip to the island's real silhouette (pill / notch / w11 rounded
        // rect), not its bounding box — a plain rect clip leaves the corners
        // outside the rounded shape unclipped, which is what was showing up
        // as a faint square "border" around the round island while collapsing.
        // Publish the same content-space geometry the media surface does, so the
        // File Tray's row hit test works while the island is idle too.
        PublishContentGeometry(rect);

        const float dashHeight = rect.bottom - rect.top;
        const float dashRadius = ContentIslandRadius(dashHeight);
        ComPtr<ID2D1Geometry> dashMask = CreateIslandMaskGeometry(rect, dashRadius, CurrentSettings()->notchStyle);
        ID2D1Layer* dashLayer = AcquireLayer();
        const bool haveDashMask = dashMask && dashLayer;
        if (haveDashMask) {
            target_->PushLayer(D2D1::LayerParameters(rect, dashMask.Get(), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE), dashLayer);
        } else {
            target_->PushAxisAlignedClip(rect, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        }

        SYSTEMTIME local = {};
        GetLocalTime(&local);
        const std::wstring collapsedTime = FormatIslandTime(local, settings.clockFollowSystem,
                                                            settings.use24HourClock,
                                                            settings.showSeconds);
        const wchar_t* timeBuf = collapsedTime.c_str();

        const float scale = 1.0f;
        const float width = rect.right - rect.left;

        // Cross-fade the collapsed status-bar view and the expanded tab view
        // across a small width band around the switchover point instead of
        // a hard cut. Previously this was a plain if/else on width, so the
        // clock's glow (and everything else in the expanded view) just got
        // clipped smaller as the pill shrank and then vanished outright the
        // instant width crossed the threshold — a pop, not a fade. Blending
        // both views by opacity (with an eased curve) makes it a dissolve.
        (void)width;
        auto SmoothFade = [](float t) {
            t = Clamp(t, 0.0f, 1.0f);
            return t * t * (3.0f - 2.0f * t);
        };
        // Height-driven, like the media surface: collapsed content is gone by
        // ~70px, expanded content starts at ~56px and is solid by ~120px.
        const float collapsedAlpha = SmoothFade((70.0f - dashHeight) / 30.0f);
        const float expandedAlpha = SmoothFade((dashHeight - 56.0f) / 64.0f);

        ID2D1Layer* dashFadeLayer = AcquireLayer();

        if (collapsedAlpha > 0.01f) {
            if (dashFadeLayer) {
                target_->PushLayer(D2D1::LayerParameters(rect, nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                          D2D1::IdentityMatrix(), collapsedAlpha, nullptr,
                                                          D2D1_LAYER_OPTIONS_NONE),
                                   dashFadeLayer);
            }

            // Collapsed Mode (Apple Dynamic Island status bar).
            //
            // Slots are placed from the same measurements that sized the pill, so
            // the clock gets exactly the room it needs and the divider sits between
            // the two strings instead of at an arbitrary geometric centre. The old
            // version split the pill 50/50 at centerX and padded both ends by 6px,
            // which is what produced the dead air on short strings
            // (windhawk-mods#5086).
            const IdleStripMetrics idleMetrics = MeasureIdleStrip(state, settings, now);
            IDWriteTextFormat* idleFmt =
                idleTextFormat_ ? idleTextFormat_.Get() : smallTextFormat_.Get();

            // The dot is anchored to the right edge by DrawPrivacyDots, so reserve
            // its lane rather than shrinking the text box out from under the clock.
            const float privacyReserve =
                idleMetrics.hasPrivacy ? IdleStripLayout::kPrivacyReserve * scale : 0.0f;
            const float innerLeft = rect.left + IdleStripLayout::kPadX * scale;
            const float innerRight =
                rect.right - IdleStripLayout::kPadX * scale - privacyReserve;

            float blockWidth = idleMetrics.clockWidth;

            // Centre the block in whatever room the pill currently has. Mid-spring
            // the rect is wider or narrower than the natural width, and clamping
            // the slack at zero stops the slots from inverting when it is narrower.
            const float slack = std::max(0.0f, (innerRight - innerLeft) - blockWidth);
            float slotX = innerLeft + slack * 0.5f;

            // Each slot is exactly its measured width, and the measurement used the
            // widest-digit form, so the live string is centred inside a box it is
            // guaranteed to fit rather than drifting as the digits change.
            textBrush_->SetOpacity(0.96f);
            const D2D1_RECT_F timeRect =
                D2D1::RectF(slotX, rect.top, slotX + idleMetrics.clockWidth, rect.bottom);
            target_->DrawTextW(timeBuf, static_cast<UINT32>(wcslen(timeBuf)), idleFmt,
                               timeRect, textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
            textBrush_->SetOpacity(1.0f);

            if (dashFadeLayer) {
                target_->PopLayer();
            }
        }

        if (expandedAlpha > 0.01f) {
            if (dashFadeLayer) {
                target_->PushLayer(D2D1::LayerParameters(rect, nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                          D2D1::IdentityMatrix(), expandedAlpha, nullptr,
                                                          D2D1_LAYER_OPTIONS_NONE),
                                   dashFadeLayer);
            }

            std::vector<int> activeTabs;
            for(auto page:LitePages(settings)) activeTabs.push_back(static_cast<int>(page));
            int maxTabs = static_cast<int>(activeTabs.size());
            int tabIdx = NormalizedTabIndex(settings);
            if (tabIdx >= maxTabs) tabIdx = maxTabs - 1;

            // Lay the expanded view out at its final size, centred horizontally and
            // pinned to the top, so growing the pill only reveals it (same as media)
            // instead of re-centring and rescaling the content every frame.
            const float fullW = std::max(MediaLayout::kExpandedWidth, rect.right - rect.left);
            const float fullH = std::max(MediaLayout::kExpandedHeight, rect.bottom - rect.top);
            const float fullCx = (rect.left + rect.right) * 0.5f;
            const D2D1_RECT_F fullRect = D2D1::RectF(fullCx - fullW * 0.5f, rect.top,
                                                     fullCx + fullW * 0.5f, rect.top + fullH);

            DrawTabTransition(1, tabIdx, activeTabs, fullRect, now, [&](int activeTabId) {
                if(activeTabId==static_cast<int>(LitePage::Primary)) DrawTimeDashboard(state,fullRect,settings,now,scale,local);
                else DrawLitePage(static_cast<LitePage>(activeTabId),state,fullRect,settings);
            });

            DrawTabPagination(fullRect, maxTabs);

            if (dashFadeLayer) {
                target_->PopLayer();
            }
        }

        if (expandedAlpha <= 0.01f) {
            ResetTabTransition();
        }

        if (haveDashMask) target_->PopLayer(); else target_->PopAxisAlignedClip();
    }

    // ── Tab transition (spring-driven carousel) ─────────────────────────────
    // tabPos_ is a continuous "which tab is in view" value that a damped spring
    // chases toward the selected index. Every visible tab is drawn from its
    // distance to that position (slide + shrink + fade), so the motion is
    // interruptible, keeps its momentum on fast scrolling, and never restarts.
    void ResetTabTransition() {
        tabInit_ = false;
        tabAnimating_ = false;
        g_tabAnimating.store(false, std::memory_order_relaxed);
        g_tabEdgeBump.store(0, std::memory_order_relaxed);
    }

    template <typename DrawFn>
    void DrawTabTransition(int context, int tabIdx, const std::vector<int>& tabIds,
                           D2D1_RECT_F rect, double now, DrawFn&& drawTab) {
        const int count = static_cast<int>(tabIds.size());
        if (count <= 0) {
            ResetTabTransition();
            return;
        }
        tabIdx = ClampInt(tabIdx, 0, count - 1);

        // ── Feel: tweak these ──
        constexpr float kStiffness = 250.0f;        // higher = faster (settles in ~0.29s)
        constexpr float kDamping = 31.0f;           // ~0.92 damping ratio: no visible overshoot
        constexpr float kTravelPx = 34.0f;          // vertical gap between neighbouring tabs
        constexpr float kMinScale = 0.965f;         // size of a tab that is fully out of view
        constexpr float kFadePower = 1.4f;          // >1 thins the mid-point slightly so text never ghosts

        float dt = static_cast<float>(now - tabLastDrawn_);
        tabLastDrawn_ = now;
        // First frame of a motion: the previous paint may be long ago, so don't
        // let a big gap swallow the start of the animation.
        dt = tabAnimating_ ? Clamp(dt, 0.001f, 0.05f) : (1.0f / 120.0f);

        // Snap (no animation) when the tab view was just opened, switched between
        // media/idle views, or the number of tabs changed.
        if (!tabInit_ || context != tabContext_ || count != tabCount_) {
            tabInit_ = true;
            tabContext_ = context;
            tabCount_ = count;
            tabPos_ = static_cast<float>(tabIdx);
            tabTarget_ = tabPos_;
            tabVel_ = 0.0f;
            tabDir_ = 1.0f;
            tabAnimating_ = false;
        }
        const float newTarget = static_cast<float>(tabIdx);
        if (newTarget != tabTarget_) {
            tabDir_ = newTarget > tabTarget_ ? 1.0f : -1.0f;  // remembered for the whole move
            tabTarget_ = newTarget;
        }

        // The first and last tab are hard stops: there is no edge bump any more.
        g_tabEdgeBump.store(0, std::memory_order_relaxed);

        if (tabPos_ != tabTarget_ || tabVel_ != 0.0f) {
            float remaining = dt;
            while (remaining > 0.0f) {
                const float h = std::min(remaining, 0.004f);
                tabVel_ += (-kStiffness * (tabPos_ - tabTarget_) - kDamping * tabVel_) * h;
                tabPos_ += tabVel_ * h;

                // Never travel past the first or last tab, and kill any velocity
                // pushing further out, so the edge tabs cannot overshoot or twitch.
                const float maxTabPos = static_cast<float>(count - 1);
                if (tabPos_ < 0.0f) {
                    tabPos_ = 0.0f;
                    if (tabVel_ < 0.0f) tabVel_ = 0.0f;
                } else if (tabPos_ > maxTabPos) {
                    tabPos_ = maxTabPos;
                    if (tabVel_ > 0.0f) tabVel_ = 0.0f;
                }
                remaining -= h;
            }
            if (std::fabs(tabPos_ - tabTarget_) < 0.0008f && std::fabs(tabVel_) < 0.02f) {
                tabPos_ = tabTarget_;
                tabVel_ = 0.0f;
            }
        }

        const bool moving = (tabPos_ != tabTarget_ || tabVel_ != 0.0f);
        tabAnimating_ = moving;
        g_tabAnimating.store(moving, std::memory_order_relaxed);

        if (!moving) {
            drawTab(tabIds[tabIdx]);
            return;
        }
        g_tabLastPaintAt.store(now, std::memory_order_relaxed);  // render loop keeps frames coming until it settles

        const D2D1_POINT_2F center =
            D2D1::Point2F((rect.left + rect.right) * 0.5f, (rect.top + rect.bottom) * 0.5f);
        D2D1_MATRIX_3X2_F oldTransform;
        target_->GetTransform(&oldTransform);

        if (!tabLayer_) {
            target_->CreateLayer(&tabLayer_);  // cached: re-creating it every frame is costly
        }

        // Every tab is a pure function of its distance to tabPos_, with no
        // "arriving" / "leaving" roles. Motion is therefore continuous even when you
        // reverse mid-scroll, and the tabs travel as one rigid strip (a fixed gap
        // apart), which is what reads as real scrolling rather than two fading cards.
        auto drawLayer = [&](int index) {
            if (index < 0 || index >= count) {
                return;
            }
            const float d = static_cast<float>(index) - tabPos_;  // <0 above, >0 below
            const float ad = Clamp(std::fabs(d), 0.0f, 1.0f);
            const float eased = SmoothStep01(ad);

            const float alpha = std::pow(1.0f - eased, kFadePower);
            if (alpha <= 0.004f) {
                return;
            }

            const float scale = 1.0f - (1.0f - kMinScale) * eased;
            const float dy = d * kTravelPx;

            target_->SetTransform(D2D1::Matrix3x2F::Scale(scale, scale, center) *
                                  D2D1::Matrix3x2F::Translation(0.0f, dy) * oldTransform);
            if (alpha < 0.995f && tabLayer_) {
                target_->PushLayer(
                    D2D1::LayerParameters(rect, nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                          D2D1::IdentityMatrix(), alpha, nullptr,
                                          D2D1_LAYER_OPTIONS_NONE),
                    tabLayer_.Get());
                drawTab(tabIds[index]);
                target_->PopLayer();
            } else {
                drawTab(tabIds[index]);  // fully opaque: skip the layer, much cheaper
            }
            target_->SetTransform(oldTransform);
        };

        // Farther tab first, so the one closer to centre ends up on top.
        const int lo = static_cast<int>(std::floor(tabPos_));
        if ((tabPos_ - static_cast<float>(lo)) < 0.5f) {
            drawLayer(lo + 1);
            drawLayer(lo);
        } else {
            drawLayer(lo);
            drawLayer(lo + 1);
        }
    }

    // Quiet page markers; navigation is still available by click, wheel and menu.
    void DrawTabPagination(D2D1_RECT_F rect, int tabCount) {
        g_litePagesPainted=true;
        if(tabCount<=1)return;
        const auto rail=LiteLayout::MakeTabRail(rect.right-rect.left,rect.bottom-rect.top,tabCount);
        const float x=rect.left+(rail.left+rail.right)*.5f;
        for(int i=0;i<tabCount;++i){
            const float y=rect.top+rail.firstCenter+i*LiteLayout::tabStep;
            const float under=SmoothStep01(Clamp(1.f-std::fabs(tabPos_-i),0.f,1.f));
            if(auto* ink=AcquireBrush(WithAlpha(material_.textPrimary,.24f*(1.f-under)*settingsOpacity_)))
                target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x,y),2.f,2.f),ink);
        }
        const float pos=Clamp(tabPos_,-.2f,static_cast<float>(tabCount)-.8f);
        const float y=rect.top+rail.firstCenter+pos*LiteLayout::tabStep;
        if(auto* ink=AcquireBrush(WithAlpha(material_.textPrimary,.70f*settingsOpacity_)))
            target_->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(x-2.f,y-3.5f,x+2.f,y+3.5f),2.f,2.f),ink);
    }

    // Publishes the content-space rect currently being painted so
    // OverlayWndProc hit-tests against the real geometry rather than assuming
    // the pill is centered in the client area. Seqlock write: bump to odd,
    // store, bump to even, so a reader can never mix two frames.
    void PublishContentGeometry(D2D1_RECT_F rect) {
        const unsigned seq = g_mediaHitSeq.load(std::memory_order_relaxed);
        g_mediaHitSeq.store(seq + 1, std::memory_order_relaxed);
        std::atomic_thread_fence(std::memory_order_release);

        g_mediaHitLeft.store(rect.left, std::memory_order_relaxed);
        g_mediaHitTop.store(rect.top, std::memory_order_relaxed);
        g_mediaHitRight.store(rect.right, std::memory_order_relaxed);
        g_mediaHitBottom.store(rect.bottom, std::memory_order_relaxed);
        g_mediaHitScale.store(CurrentSettings()->sizeScale, std::memory_order_relaxed);
        g_mediaHitStamp.store(GetTickCount64(), std::memory_order_relaxed);

        std::atomic_thread_fence(std::memory_order_release);
        g_mediaHitSeq.store(seq + 2, std::memory_order_relaxed);
    }

    // Corner radius for the island mask in *content* space -- the coordinate
    // system DrawMedia and DrawIdleDashboard are handed, which DrawPill scales
    // by sizeScale afterwards. Because that scale is applied later, these radii
    // must not be pre-multiplied by sizeScale. They previously were, so the
    // stadium corner arc grew with the size scale until it cut across the album
    // art's top-left corner (visible from roughly 2x upwards).
    float ContentIslandRadius(float contentHeight) const {
        if (CurrentSettings()->notchStyle) {
            return 16.0f;
        }
        if (CurrentSettings()->w11Style) {
            return 8.0f;
        }
        return std::min(contentHeight * 0.5f, 44.0f);
    }

    // Takes settings by reference from Render()'s private copy rather than
    // reaching for g_settings. The dashboards it delegates to read std::wstring

    // otherwise race with LoadSettings() replacing the struct mid-frame.
    void DrawMedia(const SharedState& state, D2D1_RECT_F rect, const Settings& settings,
                   double now) {
        const float height = rect.bottom - rect.top;

        expandedAnim_ = settings.expandedMediaAnim;
        pillCoverAnim_ = settings.pillCoverAnim;

        PublishContentGeometry(rect);

        const float radius = ContentIslandRadius(height);
        ComPtr<ID2D1Geometry> mask = CreateIslandMaskGeometry(rect, radius, settings.notchStyle);
        ID2D1Layer* layer = AcquireLayer();

        float expandedAlpha = SmoothStep01((height - MediaLayout::kExpandedMinHeight) / 85.0f);
        float collapsedAlpha = SmoothStep01((90.0f - height) / 50.0f);

        // ── Shared album art ─────────────────────────────────────────────────
        // One art element that morphs between the collapsed geometry (small circle
        // on the left) and the expanded geometry (64px rounded square) as the island
        // grows or shrinks, instead of cross-fading two different shapes.
        // artMorph: 0 = collapsed pill, 1 = fully expanded (reached at 120px, where
        // the expanded layer is already fully opaque and takes over drawing the art).
        constexpr float kCollapsedPillHeight = 44.0f;
        constexpr float kArtMorphEndHeight = 120.0f;
        constexpr float kCollapsedArtPad = 6.0f;
        constexpr float kCollapsedArtSize = kCollapsedPillHeight - kCollapsedArtPad * 2.0f;
        // Raw progress straight from the island's height.
        const float artMorphRaw = Clamp((height - kCollapsedPillHeight) /
                                        (kArtMorphEndHeight - kCollapsedPillHeight), 0.0f, 1.0f);

        // Shrinking follows the height exactly (unchanged). Expanding is not
        // allowed to run faster than kArtExpandSec for the full circle -> square
        // change, because the expand spring is so fast that the morph would
        // otherwise be over in a few frames.
        constexpr float kArtExpandSec = 0.26f;
        // The art only travels to its expanded spot on the Media tab. On any other
        // first tab (e.g. pinned lyrics) it just follows the height, with no throttle.
        const bool artOnMediaTab = NormalizedTabIndex(settings) == MediaTabIndex(settings);
        const bool freshMorph = artMorphLast_ >= 0.0 && (now - artMorphLast_) < 0.25;
        const float dtMorph = freshMorph ? Clamp(static_cast<float>(now - artMorphLast_), 0.001f, 0.05f) : 0.0f;
        artMorphLast_ = now;

        if (!freshMorph || artMorphRaw <= artMorphLin_ || !artOnMediaTab) {
            artMorphLin_ = artMorphRaw;
        } else {
            artMorphLin_ = std::min(artMorphRaw, artMorphLin_ + dtMorph / kArtExpandSec);
            g_layoutDirty = true;  // keep frames coming until the morph catches up
        }
        const float artMorph = SmoothStep01(artMorphLin_);

        // Source badge: hidden during the morph, fades in once the art hands over
        // to the expanded layer (this used to pop in instantly).
        if (artMorph >= 1.0f) {
            if (!freshMorph) {
                artBadgeAlpha_ = 1.0f;
            } else if (artBadgeAlpha_ < 1.0f) {
                artBadgeAlpha_ = std::min(1.0f, artBadgeAlpha_ + dtMorph / 0.20f);
                g_layoutDirty = true;
            }
        } else {
            artBadgeAlpha_ = 0.0f;
        }
        float pillClockSection = 0.0f;
        if (settings.mediaPillClock && idleTextFormat_) {
            pillClockSection = MeasureMediaPill(state, settings).sectionWidth;
        }
        const D2D1_RECT_F collapsedArtRect = D2D1::RectF(
            rect.left + pillClockSection + kCollapsedArtPad, rect.top + kCollapsedArtPad,
            rect.left + pillClockSection + kCollapsedArtPad + kCollapsedArtSize,
            rect.top + kCollapsedArtPad + kCollapsedArtSize);
        auto lerpF = [](float a, float b, float t) { return a + (b - a) * t; };
        const D2D1_RECT_F normalArtRect = D2D1::RectF(
            rect.left + MediaLayout::kArtInsetX, rect.top + MediaLayout::kArtInsetY,
            rect.left + MediaLayout::kArtInsetX + MediaLayout::kArtSize,
            rect.top + MediaLayout::kArtInsetY + MediaLayout::kArtSize);
        const auto expandedArtRect=normalArtRect;
        constexpr float expandedArtRadius=16.0f;
        const D2D1_RECT_F morphArtRect = D2D1::RectF(
            lerpF(collapsedArtRect.left, expandedArtRect.left, artMorph),
            lerpF(collapsedArtRect.top, expandedArtRect.top, artMorph),
            lerpF(collapsedArtRect.right, expandedArtRect.right, artMorph),
            lerpF(collapsedArtRect.bottom, expandedArtRect.bottom, artMorph));
        const float morphArtRadius = lerpF(kCollapsedArtSize * 0.5f, expandedArtRadius, artMorph);

        const float fullCx=(rect.left+rect.right)*.5f;
        const D2D1_RECT_F fullRect=D2D1::RectF(fullCx-MediaLayout::kExpandedWidth*.5f,rect.top,
            fullCx+MediaLayout::kExpandedWidth*.5f,rect.top+MediaLayout::kExpandedHeight);
        // Expanded UI
        if (expandedAlpha > 0.01f && mask && layer) {
            target_->PushLayer(D2D1::LayerParameters(rect, mask.Get(), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE, D2D1::IdentityMatrix(), expandedAlpha, nullptr, D2D1_LAYER_OPTIONS_NONE), layer);

            std::vector<int> activeTabs;
            for(auto page:LitePages(settings)) activeTabs.push_back(static_cast<int>(page));

            // Same settings object as the list above, so the index can't be
            // normalised against a tab set that no longer matches.
            int maxTabs = static_cast<int>(activeTabs.size());
            int tabIdx = NormalizedTabIndex(settings);
            if (tabIdx >= maxTabs) tabIdx = maxTabs - 1;

            auto drawTabContent = [&](int activeTabId) {
            if (activeTabId == 0) {
                // With side lyrics on, the player lives in the left part of the island and
                // the rest of this branch (which uses `rect`) lays out exactly as before.
                const D2D1_RECT_F fullIslandRect = fullRect;
                const D2D1_RECT_F rect = D2D1::RectF(fullIslandRect.left, fullIslandRect.top,
                                                     fullIslandRect.right,
                                                     fullIslandRect.bottom);
                // Source switch envelope for everything that changes with the source.
                float swapAlpha = 1.0f, swapDx = 0.0f;
                UpdateSourceSwap(state, now, &swapAlpha, &swapDx);

                // Art, text and spectrum slide + fade as one group (closed in 13c).
                const bool contentGrouped = BeginSwapGroup(swapAlpha, swapDx);
                if (swapAlpha > 0.003f) {
                // Expanded Apple DI media: large square art on left, text center.
                const float artSize = MediaLayout::kArtSize;
                D2D1_RECT_F artRect = D2D1::RectF(rect.left + MediaLayout::kArtInsetX,
                                                  rect.top + MediaLayout::kArtInsetY,
                                                  rect.left + MediaLayout::kArtInsetX + artSize,
                                                  rect.top + MediaLayout::kArtInsetY + artSize);
                // Until the morph has finished, the shared art pass at the bottom of
                // DrawMedia owns the cover, so it is never drawn twice.
                if (artMorph >= 1.0f) {
                    DrawAlbumArtFlip(state.media, expandedArtRect, now, expandedArtRadius,
                                     true);
                }

                const float waveW = 32.0f;
                const float waveH = 20.0f;
                D2D1_RECT_F waveRect = D2D1::RectF(rect.right - 24.0f - MediaLayout::kWaveShiftLeft - waveW,
                                                   rect.top + 20.0f + (artSize - waveH) * 0.5f,
                                                   rect.right - 24.0f - MediaLayout::kWaveShiftLeft,
                                                   rect.top + 20.0f + (artSize + waveH) * 0.5f);

                const float textLeft = artRect.right + 18.0f;
                const float textRight = waveRect.left - 16.0f;

                // Title — bold, prominent.
                D2D1_RECT_F titleRect = D2D1::RectF(textLeft, rect.top + 34.0f, textRight, rect.top + 54.0f);
                const std::wstring titleText =
                    state.media.title.empty() ? std::wstring(L"Неизвестно") : state.media.title;
                if (!DrawTitleTransition(titleText, titleRect, textBrush_.Get(), now, !state.media.title.empty())) {
                    DrawMarqueeText(titleText, titleRect, textFormat_.Get(), textBrush_.Get(), now, 42.0f,
                                    marqueeTitleCache_);
                }

                // Artist — muted below title.
                D2D1_RECT_F artistRect = D2D1::RectF(textLeft, rect.top + 54.0f, textRight, rect.top + 74.0f);
                mutedBrush_->SetOpacity(0.80f);
                DrawSwapMarquee(swapArtist_, state.media.artist, artistRect, smallTextFormat_.Get(),
                                mutedBrush_.Get(), now, 30.0f, marqueeArtistCache_, 0.06f);
                mutedBrush_->SetOpacity(0.75f);

                if (!state.media.albumTitle.empty()) {
                    D2D1_RECT_F albumRect = D2D1::RectF(textLeft, rect.top + 68.0f, textRight, rect.top + 84.0f);
                    mutedBrush_->SetOpacity(0.70f);
                    DrawSwapMarquee(swapAlbum_, state.media.albumTitle, albumRect, smallTextFormat_.Get(),
                                    mutedBrush_.Get(), now, 28.0f, marqueeAlbumCache_, 0.12f);
                    mutedBrush_->SetOpacity(0.75f);
                }

                if (state.media.playing) {
                    DrawSpectrum(state, waveRect, settings, now);
                } else {
                    const float gap = 2.5f;
                    const float availableW = waveRect.right - waveRect.left;
                    const int count = 7;
                    const float barWidth = (availableW - gap * (count - 1)) / count;
                    const float centerY = (waveRect.top + waveRect.bottom) * 0.5f;
                    mutedBrush_->SetOpacity(0.5f);
                    for (int i = 0; i < count; ++i) {
                        const float dotX = waveRect.left + i * (barWidth + gap) + barWidth * 0.5f;
                        target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(dotX, centerY), 1.2f, 1.2f), mutedBrush_.Get());
                    }
                }

                // Source line, under the artist (or under the album when there is one).
                const float srcLineTop = rect.top + (state.media.albumTitle.empty() ? 70.0f : 85.0f);
                DrawSourceLine(state.media, D2D1::RectF(textLeft, srcLineTop, textRight, srcLineTop + 14.0f), now);
                }  // end of `if (swapAlpha > 0.003f)` opened in 13b
                EndSwapGroup(contentGrouped);

                // Scrubber + time labels fade (no slide).
                const bool timelineGrouped = BeginSwapGroup(swapAlpha, 0.0f);

                // Timeline (Scrubber)
                const float scrubberY = rect.top + MediaLayout::kScrubberY;
                double currentPosition = state.media.positionTicks / 10000000.0;
                double duration = state.media.endTicks / 10000000.0;
                if (state.media.playing && state.media.lastUpdatedTicks > 0) {
                    currentPosition += (GetTickCount64() - state.media.lastUpdatedTicks) / 1000.0;
                }
                currentPosition = std::max(0.0, std::min(currentPosition, duration));

                const bool isDraggingThisBar = g_scrubbing.load(std::memory_order_relaxed);
                float progress;
                if (isDraggingThisBar) {
                    progress = Clamp(g_scrubDragFraction.load(std::memory_order_relaxed), 0.0f, 1.0f);
                    currentPosition = duration * progress;
                } else {
                    progress = duration > 0.0 ? static_cast<float>(currentPosition / duration) : 0.0f;
                }

                auto FormatTime = [](double seconds) -> std::wstring {
                    if (seconds <= 0.0 || _isnan(seconds)) return L"0:00";
                    int m = static_cast<int>(seconds) / 60;
                    int s = static_cast<int>(seconds) % 60;
                    wchar_t buf[16];
                    swprintf_s(buf, L"%d:%02d", m, s);
                    return buf;
                };

                std::wstring elapsedStr = FormatTime(currentPosition);
                std::wstring remainStr = L"-" + FormatTime(duration - currentPosition);

                const float scrubLeft = rect.left + MediaLayout::kScrubMargin;
                const float scrubRight = rect.right - MediaLayout::kScrubMargin;

                const float barLeft = scrubLeft + MediaLayout::kScrubBarLeftInset;
                const float barRight = scrubRight - MediaLayout::kScrubBarRightInset;
                const float timeGap = 8.0f;

                D2D1_RECT_F elRect = D2D1::RectF(scrubLeft, scrubberY - 10.0f, barLeft - timeGap, scrubberY + 10.0f);
                D2D1_RECT_F remRect = D2D1::RectF(barRight + timeGap, scrubberY - 10.0f, scrubRight, scrubberY + 10.0f);

                mutedBrush_->SetOpacity(0.8f);
                if (smallTextFormat_) {
                    smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                    smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
                    target_->DrawTextW(elapsedStr.c_str(), static_cast<UINT32>(elapsedStr.size()), smallTextFormat_.Get(), elRect, mutedBrush_.Get());

                    smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                    target_->DrawTextW(remainStr.c_str(), static_cast<UINT32>(remainStr.size()), smallTextFormat_.Get(), remRect, mutedBrush_.Get());

                    smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                    smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
                }

                // The scrubber uses the shared accent track, so it matches the
                // volume, battery and timer bars exactly. The bar thickens while
                // dragging, which is the standard cue that it is grabbable.
                if (settings.progressStyle != ProgressStyle::Slim) {
                    DrawStyledProgress(settings.progressStyle, barLeft, barRight, scrubberY, progress,
                                       isDraggingThisBar, state.media.playing, now);
                } else {
                const float barHalf = isDraggingThisBar ? 3.5f : 2.5f;
                DrawAccentTrack(D2D1::RectF(barLeft, scrubberY - barHalf, barRight, scrubberY + barHalf),
                                progress, barHalf);

                const D2D1_COLOR_F scrubColor =
                    (currentAccent_.a > 0.0f) ? currentAccent_ : D2D1::ColorF(0x4cc9f0);
                const float scrubW = (barRight - barLeft) * progress;
                const float thumbX = barLeft + scrubW;
                const float thumbR = isDraggingThisBar ? 6.5f : 4.5f;

                // Halo first so the thumb sits on top of it.
                if (isDraggingThisBar) {
                    ComPtr<ID2D1SolidColorBrush> thumbHalo;
                    if (SUCCEEDED(target_->CreateSolidColorBrush(WithAlpha(scrubColor, 0.22f), &thumbHalo)) &&
                        thumbHalo) {
                        target_->FillEllipse(
                            D2D1::Ellipse(D2D1::Point2F(thumbX, scrubberY), thumbR * 2.2f, thumbR * 2.2f),
                            thumbHalo.Get());
                    }
                }

                // A white thumb with an accent ring reads more precisely against
                // album art than a solid accent dot.
                ComPtr<ID2D1SolidColorBrush> thumbFill;
                if (SUCCEEDED(target_->CreateSolidColorBrush(
                        D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.98f), &thumbFill)) && thumbFill) {
                    target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(thumbX, scrubberY), thumbR, thumbR),
                                         thumbFill.Get());
                }
                ComPtr<ID2D1SolidColorBrush> thumbRing;
                if (SUCCEEDED(target_->CreateSolidColorBrush(WithAlpha(scrubColor, 0.85f), &thumbRing)) &&
                    thumbRing) {
                    target_->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(thumbX, scrubberY), thumbR, thumbR),
                                         thumbRing.Get(), 1.6f);
                }
                }  // end Slim style

                EndSwapGroup(timelineGrouped);

                // Controls. Positions come from MediaLayout so the hit test in
                // OverlayWndProc stays in lockstep with what is drawn here.
                const float cy = rect.top + MediaLayout::kControlsY;
                const float cx = (rect.left + rect.right) * 0.5f + MediaLayout::kTransportCenterBias;
                DrawMediaControls(state.media.playing,state.media.previousEnabled,state.media.nextEnabled,
                                  D2D1::Point2F(cx - MediaLayout::kControlSpacing, cy),
                                  D2D1::Point2F(cx, cy),
                                  D2D1::Point2F(cx + MediaLayout::kControlSpacing, cy),
                                  now);
                DrawSourceDock(state, rect, now);  // stays still during a switch
                DrawLiteMediaVolume(state,rect);
            } else {
                DrawLitePage(static_cast<LitePage>(activeTabId),state,fullRect,settings);
            }
            };  // end drawTabContent

            DrawTabTransition(0, tabIdx, activeTabs, fullRect, now, drawTabContent);
            DrawTabPagination(fullRect, maxTabs);

            target_->PopLayer();
        }

        // Collapsed UI
        if (collapsedAlpha > 0.01f && mask && layer) {
            if(expandedAlpha<=.01f)ResetTabTransition();
            target_->PushLayer(D2D1::LayerParameters(rect, mask.Get(), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE, D2D1::IdentityMatrix(), collapsedAlpha, nullptr, D2D1_LAYER_OPTIONS_NONE), layer);;

            const float cy = (rect.top + rect.bottom) * 0.5f;

            // Optional clock section on the left. Zero wide when the option is
            // off, so the cover sits exactly where it always did.
            MediaPillMetrics pillMetrics;
            if (settings.mediaPillClock && idleTextFormat_) {
                pillMetrics = MeasureMediaPill(state, settings);
            }
            const float clockSection = pillMetrics.sectionWidth;

            // The cover itself is drawn by the shared art pass at the end of
            const D2D1_RECT_F artRect = collapsedArtRect;

            float shiftX = 0.0f;
            if (settings.quickMic || state.system.micActive || state.system.cameraActive || MicMutedDotVisible(state, settings)) {
                shiftX = settings.quickMic ? 30.0f : 22.0f;
            }

            D2D1_RECT_F waveRect = D2D1::RectF(rect.right - 42.0f - shiftX - MediaLayout::kWaveShiftLeft, cy - 10.0f,
                                               rect.right - 14.0f - shiftX - MediaLayout::kWaveShiftLeft, cy + 10.0f);
            if (state.media.playing) {
                DrawSpectrum(state, waveRect, settings, now);
            } else {
                const float gap = 2.5f;
                const float availableW = waveRect.right - waveRect.left;
                const int count = std::max(1, static_cast<int>((availableW + gap) / (2.0f + gap)));
                const float barWidth = (availableW - gap * (count - 1)) / count;
                mutedBrush_->SetOpacity(0.5f);
                for (int i = 0; i < count; ++i) {
                    const float dotX = waveRect.left + i * (barWidth + gap) + barWidth * 0.5f;
                    target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(dotX, cy), 1.2f, 1.2f), mutedBrush_.Get());
                }
            }

            // Center on the actual gap edges, including any privacy-indicator offset.
            const auto mark = MediaLayout::PlaybackMarkBetween(artRect.right, waveRect.left);
            if(mark.fits)DrawCompactPlaybackButton(state.media.playing,rect,mark.x,cy,settings.sizeScale);


            // Clock + divider on the left, same face, size and time format as the
            // idle strip. On hover the collapsed layer fades out and the normal
            // player shows.
            if (clockSection > 0.0f) {
                SYSTEMTIME local = {};
                GetLocalTime(&local);
                const std::wstring clockText = FormatIslandTime(local, settings.clockFollowSystem,
                                                                settings.use24HourClock,
                                                                settings.showSeconds);
                const float clockLeft = rect.left + MediaPillLayout::kClockPadLeft;
                textBrush_->SetOpacity(0.96f);
                target_->DrawTextW(clockText.c_str(), static_cast<UINT32>(clockText.size()),
                                   idleTextFormat_.Get(),
                                   D2D1::RectF(clockLeft, rect.top, clockLeft + pillMetrics.clockWidth, rect.bottom),
                                   textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
                textBrush_->SetOpacity(1.0f);

                ComPtr<ID2D1SolidColorBrush> divider;
                target_->CreateSolidColorBrush(
                    WithAlpha(material_.hairline, material_.hairline.a * settingsOpacity_), &divider);
                if (divider) {
                    const float divX = clockLeft + pillMetrics.clockWidth + MediaPillLayout::kSlotGap;
                    const float divW = MediaPillLayout::kDividerWidth;
                    target_->FillRoundedRectangle(
                        D2D1::RoundedRect(D2D1::RectF(divX, rect.top + MediaPillLayout::kDividerInsetY,
                                                      divX + divW, rect.bottom - MediaPillLayout::kDividerInsetY),
                                          divW * 0.5f, divW * 0.5f),
                        divider.Get());
                }
            }

            target_->PopLayer();
        }

        // ── Shared album art pass ────────────────────────────────────────────
        // Drawn once, outside both cross-fading layers, at full opacity, so the cover
        // morphs smoothly in position, size and corner radius while the island
        // resizes. Once fully expanded, the expanded layer takes over (flip animation,
        // source badge). Alpha is eased so switching tabs can't make it pop in.
        {
            const bool onMediaTab = NormalizedTabIndex(settings) == MediaTabIndex(settings);
            const float targetAlpha = onMediaTab ? 1.0f : collapsedAlpha;

            const bool recent = artOuterLast_ >= 0.0 && (now - artOuterLast_) < 0.25;
            const float dtArt = recent ? Clamp(static_cast<float>(now - artOuterLast_), 0.001f, 0.05f) : 0.016f;
            artOuterLast_ = now;
            // Off the Media tab the art has no business following a slow ease; it
            // fades exactly with the collapsed pill's contents.
            if (!recent || artMorph >= 1.0f || !onMediaTab) {
                artOuterAlpha_ = targetAlpha;
            } else {
                artOuterAlpha_ += (targetAlpha - artOuterAlpha_) * (1.0f - std::exp(-dtArt / 0.06f));
            }

            // While the island is hiding, the art follows the pill: it shrinks
            // toward the pill's centre and fades, instead of staying 32px and
            // sticking out until the window stops painting.
            float hideS = 1.0f;
            if (islandHiding_) {
                const float needW = pillClockSection + kCollapsedArtPad * 2.0f + kCollapsedArtSize;
                const float curW = rect.right - rect.left;
                hideS = SmoothStep01(std::min(height / kCollapsedPillHeight, curW / needW));
            }
            // On the Media tab the cover morphs circle -> square. On any other tab it
            // stays a small circle on the collapsed pill and never flies into the
            // expanded layout, so it can't show up on top of the lyrics.
            const D2D1_RECT_F artBaseRect = onMediaTab ? morphArtRect : collapsedArtRect;
            const float artBaseRadius = onMediaTab ? morphArtRadius : kCollapsedArtSize * 0.5f;

            D2D1_RECT_F artDrawRect = artBaseRect;
            float artDrawRadius = artBaseRadius;
            if (hideS < 1.0f) {
                const float pcx = (rect.left + rect.right) * 0.5f;
                const float pcy = (rect.top + rect.bottom) * 0.5f;
                const float acx = (artBaseRect.left + artBaseRect.right) * 0.5f;
                const float acy = (artBaseRect.top + artBaseRect.bottom) * 0.5f;
                const float ncx = pcx + (acx - pcx) * hideS;
                const float ncy = pcy + (acy - pcy) * hideS;
                const float hw = (artBaseRect.right - artBaseRect.left) * 0.5f * hideS;
                const float hh = (artBaseRect.bottom - artBaseRect.top) * 0.5f * hideS;
                artDrawRect = D2D1::RectF(ncx - hw, ncy - hh, ncx + hw, ncy + hh);
                artDrawRadius = artBaseRadius * hideS;
            }
            const float artAlphaEff = artOuterAlpha_ * hideS;

            if (artMorph < 1.0f && artAlphaEff > 0.01f) {
                ID2D1Layer* artLayer = (artAlphaEff < 0.99f) ? AcquireLayer() : nullptr;
                if (artLayer) {
                    target_->PushLayer(
                        D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr,
                                              D2D1_ANTIALIAS_MODE_PER_PRIMITIVE, D2D1::IdentityMatrix(),
                                              Clamp(artAlphaEff, 0.0f, 1.0f), nullptr,
                                              D2D1_LAYER_OPTIONS_NONE),
                        artLayer);
                }
                DrawAlbumArtDrop(state.media, artDrawRect, now, artDrawRadius);
                if (artLayer) {
                    target_->PopLayer();
                }
            }
        }
    }

    enum { kSwapNone = 0, kSwapOut, kSwapHold, kSwapIn };

    // Out: old content slides away and fades. Hold: nothing drawn while the media
    // thread switches sessions. In: new content slides in. The request is only sent
    // once Out has finished, so old and new content are never visible together.
    void UpdateSourceSwap(const SharedState& state, double now, float* alpha, float* dx) {
        *alpha = 1.0f;
        *dx = 0.0f;

        // Media tab was off screen for a while: don't resume mid-animation.
        if (swapPhase_ != kSwapNone && swapLastUpdate_ >= 0.0 && now - swapLastUpdate_ > 0.5) {
            if (swapPhase_ == kSwapOut) RequestMediaSource(swapTarget_);
            swapPhase_ = kSwapNone;
        }
        swapLastUpdate_ = now;

        if (!expandedAnim_ && swapPhase_ != kSwapNone) {  // animation switched off mid-swap
            if (swapPhase_ == kSwapOut) RequestMediaSource(swapTarget_);
            swapPhase_ = kSwapNone;
        }

        // New request. One that arrives during slide-in waits for it to finish.
        const unsigned seq = g_switchSeq.load();
        if (seq != swapSeenSeq_ && swapPhase_ != kSwapIn) {
            swapSeenSeq_ = seq;
            {
                std::lock_guard lock(g_mediaSourceMutex);
                swapTarget_ = g_switchTarget;
            }
            swapDir_ = g_switchDir.load() >= 0 ? 1.0f : -1.0f;
            if (!expandedAnim_) {
                RequestMediaSource(swapTarget_);
            } else if (swapPhase_ == kSwapNone) {
                swapPhase_ = kSwapOut;
                swapStart_ = now;
            } else if (swapPhase_ == kSwapHold) {
                RequestMediaSource(swapTarget_);  // retarget while nothing is visible
                swapStart_ = now;
            }                                     // kSwapOut: just retargeted
        }

        switch (swapPhase_) {
            case kSwapOut: {
                const float t = Clamp(static_cast<float>((now - swapStart_) / MediaLayout::kSwitchOutSec), 0.0f, 1.0f);
                const float e = t * t;  // ease-in
                *alpha = 1.0f - e;
                *dx = -swapDir_ * MediaLayout::kSwitchShift * e;  // opposite to the switch direction
                if (t >= 1.0f) {
                    RequestMediaSource(swapTarget_);
                    swapPhase_ = kSwapHold;
                    swapStart_ = now;
                    *alpha = 0.0f;
                }
                break;
            }
            case kSwapHold:
                *alpha = 0.0f;
                *dx = -swapDir_ * MediaLayout::kSwitchShift;
                if (state.media.sourceAppUserModelId == swapTarget_ ||
                    now - swapStart_ > MediaLayout::kSwitchHoldTimeoutSec) {
                    CancelMediaChangeAnims();
                    swapPhase_ = kSwapIn;
                    swapStart_ = now;
                }
                break;
            case kSwapIn: {
                const float t = Clamp(static_cast<float>((now - swapStart_) / MediaLayout::kSwitchInSec), 0.0f, 1.0f);
                const float inv = 1.0f - t;
                const float e = 1.0f - inv * inv * inv;  // ease-out cubic
                *alpha = e;
                *dx = swapDir_ * MediaLayout::kSwitchShift * (1.0f - e);
                if (t >= 1.0f) {
                    swapPhase_ = kSwapNone;
                    *alpha = 1.0f;
                    *dx = 0.0f;
                }
                break;
            }
            default:
                break;
        }
        if (swapPhase_ != kSwapNone) g_layoutDirty = true;
    }

    // The title smoke, art flip, artist/album swap and spectrum ripple all key off "was
    // this drawn a moment ago". Forget that so the new source simply appears.
    void CancelMediaChangeAnims() {
        titleAnimActive_ = false;
        titleOld_.clear();
        titleNew_.clear();
        titleLastDrawn_ = -1.0;
        artFlipStart_ = -1.0;
        artFlipOld_.Reset();
        artFlipLastDrawn_ = -1.0;
        swapArtist_.start = -1.0;
        swapArtist_.lastDrawn = -1.0;
        swapAlbum_.start = -1.0;
        swapAlbum_.lastDrawn = -1.0;
        specStart_ = -1.0;
        specLastDrawn_ = -1.0;
    }

    // Fades (and optionally shifts) everything drawn until EndSwapGroup.
    bool BeginSwapGroup(float alpha, float dx) {
        if (alpha >= 0.999f && std::fabs(dx) < 0.01f) return false;
        if (!swapGroupLayer_ &&
            (FAILED(target_->CreateLayer(&swapGroupLayer_)) || !swapGroupLayer_)) return false;
        target_->GetTransform(&swapGroupOldTransform_);
        target_->SetTransform(D2D1::Matrix3x2F::Translation(dx, 0.0f) * swapGroupOldTransform_);
        target_->PushLayer(
            D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                  D2D1::IdentityMatrix(), Clamp(alpha, 0.0f, 1.0f), nullptr,
                                  D2D1_LAYER_OPTIONS_NONE),
            swapGroupLayer_.Get());
        return true;
    }

    void EndSwapGroup(bool began) {
        if (!began) return;
        target_->PopLayer();
        target_->SetTransform(swapGroupOldTransform_);
        swapGroupLayer_.Reset();
    }

    // "Playing from Brave" / "Paused in Spotify", 11px, tertiary text.
    void DrawSourceLine(const MediaSnapshot& media, D2D1_RECT_F area, double now) {
        if (media.sourceName.empty() || !smallTextFormat_) return;
        const std::wstring text =
            FormatWithName((media.playing ? L"Воспроизводится в %s" : L"Приостановлено в %s"), media.sourceName);
        if (!scratchColorBrush_) {
            target_->CreateSolidColorBrush(material_.textTertiary, &scratchColorBrush_);
        } else {
            scratchColorBrush_->SetColor(material_.textTertiary);
        }
        if (!scratchColorBrush_) return;
        DrawMarqueeText(text, area, smallTextFormat_.Get(), scratchColorBrush_.Get(), now, 26.0f,
                        marqueeSourceCache_);
    }

    // One rounded pill, one circular slot per source. Shown only with 2+ sources.
    void DrawSourceDock(const SharedState& state, D2D1_RECT_F rect, double now) {
        const int sourceCount = static_cast<int>(state.mediaSources.size());
        if (sourceCount < 2) {
            dockInit_ = false;
            return;
        }

        g_dockLastPaintTicks.store(GetTickCount64(),std::memory_order_relaxed);
        const int liveIdx = ActiveMediaSourceIndex(state);
        const DockSlots slots = ComputeDockSlots(sourceCount, liveIdx);  // same inputs as the hit test
        if (slots.count < 2) return;

        // During a switch the ring already points at the source being switched to.
        int shownIdx = liveIdx;
        if (swapPhase_ != kSwapNone && !swapTarget_.empty()) {
            for (int i = 0; i < sourceCount; ++i) {
                if (state.mediaSources[i].aumid == swapTarget_) {
                    shownIdx = i;
                    break;
                }
            }
        }
        auto slotOf = [&](int sourceIdx) {
            for (int s = 0; s < slots.count; ++s) {
                if (slots.sourceIndex[s] == sourceIdx) return s;
            }
            return -1;
        };
        int targetSlot = slotOf(shownIdx);
        if (targetSlot < 0) targetSlot = slotOf(liveIdx);
        if (targetSlot < 0) targetSlot = 0;

        // ── Animation state ──────────────────────────────────────────────────
        const bool fresh = dockInit_ && dockLastDrawn_ >= 0.0 && (now - dockLastDrawn_) < 0.25 &&
                           dockSlotCount_ == slots.count;
        const float dt = fresh ? Clamp(static_cast<float>(now - dockLastDrawn_), 0.001f, 0.05f) : 0.016f;
        dockLastDrawn_ = now;

        if (!fresh) {
            dockInit_ = true;
            dockSlotCount_ = slots.count;
            dockIndPos_ = dockIndFrom_ = dockIndTarget_ = static_cast<float>(targetSlot);
            dockIndStart_ = -1.0;
            for (int i = 0; i < MediaLayout::kDockMaxSlots; ++i) {
                dockHover_[i] = 0.0f;
                dockPress_[i] = 0.0f;
            }
        } else if (static_cast<float>(targetSlot) != dockIndTarget_) {
            dockIndFrom_ = dockIndPos_;
            dockIndTarget_ = static_cast<float>(targetSlot);
            dockIndStart_ = now;
        }
        if (dockIndStart_ >= 0.0) {
            const float p = Clamp(static_cast<float>((now - dockIndStart_) / MediaLayout::kDockSlideSec), 0.0f, 1.0f);
            dockIndPos_ = dockIndFrom_ + (dockIndTarget_ - dockIndFrom_) * SkipEaseInOut(p);
            if (p >= 1.0f) {
                dockIndPos_ = dockIndTarget_;
                dockIndStart_ = -1.0;
            }
            g_layoutDirty = true;
        }

        const int hovered = g_hoveredSourceSlot.load(std::memory_order_relaxed);
        const int pressed = g_pressedSourceSlot.load(std::memory_order_relaxed);
        bool moving = false;
        for (int i = 0; i < slots.count; ++i) {
            const float hoverTarget = (i == hovered) ? 1.0f : 0.0f;
            dockHover_[i] += (hoverTarget - dockHover_[i]) * (1.0f - std::exp(-dt / 0.09f));
            if (std::fabs(hoverTarget - dockHover_[i]) < 0.004f) dockHover_[i] = hoverTarget; else moving = true;

            const float pressTarget = (i == pressed) ? 1.0f : 0.0f;
            const float tau = pressTarget > dockPress_[i] ? 0.025f : 0.075f;  // same feel as mediaBtnPress_
            dockPress_[i] += (pressTarget - dockPress_[i]) * (1.0f - std::exp(-dt / tau));
            if (std::fabs(pressTarget - dockPress_[i]) < 0.004f) dockPress_[i] = pressTarget; else moving = true;
        }
        if (moving) g_layoutDirty = true;

        // ── Drawing ──────────────────────────────────────────────────────────
        const float cy = rect.top + MediaLayout::kControlsY;
        const float x0 = rect.left + MediaLayout::kDockLeft;
        const D2D1_RECT_F pill = D2D1::RectF(x0, cy - MediaLayout::kDockHeight * 0.5f,
                                             x0 + MediaLayout::DockWidth(slots.count),
                                             cy + MediaLayout::kDockHeight * 0.5f);
        DrawCard(pill, MediaLayout::kDockHeight * 0.5f);

        // The pill's real colour (raised over the island base), used for the dot's ring.
        const D2D1_COLOR_F pillBg = MixColor(WithAlpha(material_.base, 1.0f),
                                             WithAlpha(material_.raised, 1.0f), material_.raised.a);

        // Active indicator: slides between slots.
        const float stride = MediaLayout::kDockSlot + MediaLayout::kDockGap;
        const float indCx = rect.left + MediaLayout::DockSlotLeft(0) + dockIndPos_ * stride +
                            MediaLayout::kDockSlot * 0.5f;
        const float indR = MediaLayout::kDockSlot * 0.5f;
        ComPtr<ID2D1SolidColorBrush> indFill;
        if (SUCCEEDED(target_->CreateSolidColorBrush(material_.raisedStrong, &indFill)) && indFill) {
            target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(indCx, cy), indR, indR), indFill.Get());
        }
        accentBrush_->SetOpacity(1.0f);
        target_->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(indCx, cy), indR - 0.75f, indR - 0.75f),
                             accentBrush_.Get(), 1.5f);

        for (int i = 0; i < slots.count; ++i) {
            const D2D1_POINT_2F c = D2D1::Point2F(
                rect.left + MediaLayout::DockSlotLeft(i) + MediaLayout::kDockSlot * 0.5f, cy);
            const float active = Clamp(1.0f - std::fabs(dockIndPos_ - static_cast<float>(i)), 0.0f, 1.0f);
            const float lit = std::max(active, dockHover_[i]);
            const float opacity = 0.5f + 0.5f * lit;  // 50% idle, 100% active / hovered
            const float s = 1.0f - 0.10f * Clamp(dockPress_[i], 0.0f, 1.0f);
            const D2D1_RECT_F slotRect = D2D1::RectF(c.x - 13.0f, c.y - 13.0f, c.x + 13.0f, c.y + 13.0f);

            D2D1_MATRIX_3X2_F oldTransform;
            target_->GetTransform(&oldTransform);
            target_->SetTransform(D2D1::Matrix3x2F::Scale(s, s, c) * oldTransform);

            const int srcIdx = slots.sourceIndex[i];
            if (srcIdx < 0) {
                wchar_t more[16] = {};
                swprintf_s(more, L"+%d", slots.overflow);
                if (boldTextFormat_) {
                    mutedBrush_->SetOpacity(0.55f + 0.45f * lit);
                    target_->DrawTextW(more, static_cast<UINT32>(wcslen(more)), boldTextFormat_.Get(),
                                       slotRect, mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
                    mutedBrush_->SetOpacity(0.75f);
                }
            } else {
                const MediaSourceInfo& src = state.mediaSources[srcIdx];
                const auto& icon=src.aumid==state.media.sourceAppUserModelId && state.media.sourceIcon
                    ? state.media.sourceIcon : src.icon;
                if (icon) {
                    DrawCircularBitmapPixels(*icon, c, MediaLayout::kDockIcon * 0.5f,
                                             dockIconBitmap_[i], dockIconGen_[i], opacity);
                } else if (boldTextFormat_ && !src.badge.empty()) {
                    textBrush_->SetOpacity(opacity);
                    target_->DrawTextW(src.badge.c_str(), static_cast<UINT32>(src.badge.size()),
                                       boldTextFormat_.Get(), slotRect, textBrush_.Get(),
                                       D2D1_DRAW_TEXT_OPTIONS_CLIP);
                    textBrush_->SetOpacity(0.96f);
                }

                if (src.playing) {  // 7px green dot, bottom-right, 1.5px ring in the pill colour
                    const D2D1_POINT_2F d = D2D1::Point2F(c.x + 9.5f, c.y + 9.5f);
                    ComPtr<ID2D1SolidColorBrush> ring, dot;
                    if (SUCCEEDED(target_->CreateSolidColorBrush(pillBg, &ring)) && ring) {
                        target_->FillEllipse(D2D1::Ellipse(d, 5.0f, 5.0f), ring.Get());
                    }
                    if (SUCCEEDED(target_->CreateSolidColorBrush(D2D1::ColorF(0.19f, 0.83f, 0.38f, 1.0f), &dot)) && dot) {
                        target_->FillEllipse(D2D1::Ellipse(d, 3.5f, 3.5f), dot.Get());
                    }
                }
            }
            target_->SetTransform(oldTransform);
        }
    }

    void UpdateMediaButtonAnimations(double now, bool playing) {
        float dt = 0.016f;
        if (lastMediaBtnTime_ > 0.0) {
            dt = static_cast<float>(std::max(0.001, std::min(now - lastMediaBtnTime_, 0.05)));
        }
        lastMediaBtnTime_ = now;

        const int pressedCmd = g_pressedMediaButton.load();
        bool isStillAnimating = false;

        for (int i = 0; i < 3; ++i) {
            const float target = (pressedCmd == i) ? 1.0f : 0.0f;
            const float tau = (target > mediaBtnPress_[i]) ? 0.025f : 0.075f;
            const float k = 1.0f - std::exp(-dt / tau);
            mediaBtnPress_[i] += (target - mediaBtnPress_[i]) * k;

            if (std::abs(mediaBtnPress_[i] - target) < 0.002f) {
                mediaBtnPress_[i] = target;
            } else {
                isStillAnimating = true;
            }
        }

        // Play/pause morph. Animates only if the button was on screen a moment
        // ago; otherwise (island was collapsed, first draw) it snaps to the state.
        {
            constexpr double kMorphDuration = 0.34;
            const bool recentlyDrawn = playMorphLastDrawn_ >= 0.0 && (now - playMorphLastDrawn_) < 0.25;
            playMorphLastDrawn_ = now;
            const float target = playing ? 0.0f : 1.0f;
            if (!playMorphInit_ || !recentlyDrawn || !expandedAnim_) {
                playMorphInit_ = true;
                playMorph_ = playMorphFrom_ = playMorphTarget_ = target;
                playMorphStart_ = -1.0;
            } else if (target != playMorphTarget_) {
                playMorphFrom_ = playMorph_;
                playMorphTarget_ = target;
                playMorphStart_ = now;
            }
            if (playMorphStart_ >= 0.0) {
                const float p = static_cast<float>((now - playMorphStart_) / kMorphDuration);
                if (p >= 1.0f) {
                    playMorph_ = playMorphTarget_;
                    playMorphStart_ = -1.0;
                } else {
                    playMorph_ = playMorphFrom_ + (playMorphTarget_ - playMorphFrom_) * SkipEaseInOut(p);
                    isStillAnimating = true;
                }
            }
        }

        // Depth-swap: start on a new click, then advance with wall-clock time.
        constexpr double kSkipDuration = 0.46;
        const unsigned trig[2] = {g_skipTriggerPrev.load(), g_skipTriggerNext.load()};
        for (int i = 0; i < 2; ++i) {
            if (trig[i] != skipSeenTrigger_[i]) {
                skipSeenTrigger_[i] = trig[i];
                lastSkipClickAt_ = now;
                lastSkipDir_ = (i == 0) ? -1.0f : 1.0f;
                // Ignore a re-click while the swap is still in its first half so
                // the motion never snaps back; the command is sent regardless.
                if (expandedAnim_ && (skipAnimStart_[i] < 0.0 || (now - skipAnimStart_[i]) / kSkipDuration >= 0.5)) {
                    skipAnimStart_[i] = now;
                }
            }
            if (skipAnimStart_[i] >= 0.0) {
                const double p = (now - skipAnimStart_[i]) / kSkipDuration;
                if (p >= 1.0) {
                    skipAnimStart_[i] = -1.0;
                    skipProgress_[i] = -1.0f;
                } else {
                    skipProgress_[i] = static_cast<float>(p);
                    isStillAnimating = true;
                }
            } else {
                skipProgress_[i] = -1.0f;
            }
        }

        if (isStillAnimating) {
            g_layoutDirty = true;
        }
    }

    // ── Skip icon: two rounded triangles + "depth swap" animation ────────────
    static constexpr float kSkipTriW = 0.626f;   // triangle width / height
    static constexpr float kSkipPitch = 0.451f;  // front-left minus back-left, / height

    HRESULT BuildRoundedTriangle(float x0, float w, float H, ComPtr<ID2D1PathGeometry>& out) {
        const D2D1_POINT_2F v[3] = {
            D2D1::Point2F(x0, -0.5f * H), D2D1::Point2F(x0, 0.5f * H), D2D1::Point2F(x0 + w, 0.0f)};
        const float d[3] = {0.11f * H, 0.11f * H, 0.14f * H};
        D2D1_POINT_2F a[3], b[3];
        for (int i = 0; i < 3; ++i) {
            const D2D1_POINT_2F p = v[(i + 2) % 3], n = v[(i + 1) % 3];
            float px = p.x - v[i].x, py = p.y - v[i].y;
            float nx = n.x - v[i].x, ny = n.y - v[i].y;
            const float pl = std::sqrt(px * px + py * py), nl = std::sqrt(nx * nx + ny * ny);
            a[i] = D2D1::Point2F(v[i].x + px / pl * d[i], v[i].y + py / pl * d[i]);
            b[i] = D2D1::Point2F(v[i].x + nx / nl * d[i], v[i].y + ny / nl * d[i]);
        }
        ComPtr<ID2D1PathGeometry> geom;
        HRESULT hr = d2dFactory_->CreatePathGeometry(&geom);
        if (FAILED(hr) || !geom) return FAILED(hr) ? hr : E_FAIL;
        ComPtr<ID2D1GeometrySink> sink;
        hr = geom->Open(&sink);
        if (FAILED(hr) || !sink) return FAILED(hr) ? hr : E_FAIL;
        sink->BeginFigure(b[0], D2D1_FIGURE_BEGIN_FILLED);
        sink->AddLine(a[1]);
        sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(v[1], b[1]));
        sink->AddLine(a[2]);
        sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(v[2], b[2]));
        sink->AddLine(a[0]);
        sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(v[0], b[0]));
        sink->EndFigure(D2D1_FIGURE_END_CLOSED);
        hr = sink->Close();
        if (FAILED(hr)) return hr;
        out = geom;
        return S_OK;
    }

    bool EnsureSkipGeometry() {
        if (skipTriFull_ && skipTriNotch_) return true;
        if (!d2dFactory_) return false;
        const float H = MediaLayout::kNavButtonRadius * 0.78f;
        const float w = kSkipTriW * H, pitch = kSkipPitch * H;

        ComPtr<ID2D1PathGeometry> full, back, front;
        if (FAILED(BuildRoundedTriangle(0.0f, w, H, full))) return false;
        if (FAILED(BuildRoundedTriangle(0.0f, w, H, back))) return false;
        if (FAILED(BuildRoundedTriangle(pitch, w, H, front))) return false;

        // The back triangle is cut by a slightly enlarged copy of the front one,
        // leaving a clean gap that works on translucent backgrounds too.
        ComPtr<ID2D1TransformedGeometry> grown;
        if (FAILED(d2dFactory_->CreateTransformedGeometry(
                front.Get(), D2D1::Matrix3x2F::Scale(1.16f, 1.16f, D2D1::Point2F(pitch + w / 3.0f, 0.0f)),
                &grown)) || !grown) return false;

        ComPtr<ID2D1PathGeometry> notch;
        if (FAILED(d2dFactory_->CreatePathGeometry(&notch)) || !notch) return false;
        ComPtr<ID2D1GeometrySink> sink;
        if (FAILED(notch->Open(&sink)) || !sink) return false;
        if (FAILED(back->CombineWithGeometry(grown.Get(), D2D1_COMBINE_MODE_EXCLUDE, nullptr, 0.05f, sink.Get()))) {
            return false;
        }
        if (FAILED(sink->Close())) return false;

        skipTriFull_ = full;
        skipTriNotch_ = notch;
        return true;
    }

    static float SkipSmooth(float x) {            // smoothstep 0..1
        x = Clamp(x, 0.0f, 1.0f);
        return x * x * (3.0f - 2.0f * x);
    }
    static float SkipEaseInOut(float x) {         // easeInOutCubic
        x = Clamp(x, 0.0f, 1.0f);
        return x < 0.5f ? 4.0f * x * x * x : 1.0f - std::pow(-2.0f * x + 2.0f, 3.0f) / 2.0f;
    }

    // forward = true -> "next" (>>), false -> "previous" (<<, mirrored).
    // p < 0 = resting state, otherwise animation progress 0..1.
    void DrawSkipIcon(D2D1_POINT_2F center, bool forward, float p, float opacity, float press) {
        if (!EnsureSkipGeometry()) return;

        const float H = MediaLayout::kNavButtonRadius * 0.78f;
        const float w = kSkipTriW * H, pitch = kSkipPitch * H;
        const float pairLeft = -0.5f * (pitch + w);

        D2D1_MATRIX_3X2_F oldTransform;
        target_->GetTransform(&oldTransform);
        const float sf = 1.0f - 0.13f * press;
        const D2D1_MATRIX_3X2_F base =
            D2D1::Matrix3x2F::Scale(forward ? 1.0f : -1.0f, 1.0f) *
            D2D1::Matrix3x2F::Translation(center.x, center.y) *
            D2D1::Matrix3x2F::Scale(sf, sf, center) * oldTransform;

        auto fill = [&](ID2D1Geometry* g, float x, float scale, float alpha) {
            if (alpha <= 0.003f) return;
            const D2D1_MATRIX_3X2_F m =
                D2D1::Matrix3x2F::Scale(scale, scale, D2D1::Point2F(w / 3.0f, 0.0f)) *
                D2D1::Matrix3x2F::Translation(x, 0.0f) * base;
            target_->SetTransform(m);
            accentBrush_->SetOpacity(Clamp(opacity * alpha, 0.0f, 1.0f));
            target_->FillGeometry(g, accentBrush_.Get());
        };

        if (p < 0.0f) {
            fill(skipTriNotch_.Get(), pairLeft, 1.0f, 1.0f);
            fill(skipTriFull_.Get(), pairLeft + pitch, 1.0f, 1.0f);
        } else {
            const float e = SkipEaseInOut(p);

            // B (front): pushed forward, recedes and fades out.
            const float bFade = 1.0f - SkipSmooth(p / 0.75f);
            fill(skipTriFull_.Get(), pairLeft + pitch + pitch * 1.15f * e, 1.0f - 0.2f * e, bFade);

            // A (back): glides into B's slot; its notch dissolves as it becomes the front.
            const float s = SkipSmooth((p - 0.1f) / 0.8f);
            fill(skipTriNotch_.Get(), pairLeft + pitch * e, 1.0f, 1.0f - s);
            fill(skipTriFull_.Get(), pairLeft + pitch * e, 1.0f, s);

            // A' (new back): grows in behind, where A used to be.
            const float cIn = SkipSmooth((p - 0.3f) / 0.7f);
            fill(skipTriNotch_.Get(), pairLeft - pitch * 0.45f * (1.0f - cIn), 0.7f + 0.3f * cIn, cIn);
        }

        target_->SetTransform(oldTransform);
        accentBrush_->SetOpacity(1.0f);
    }

    void DrawMediaControls(bool playing,bool previousEnabled,bool nextEnabled,D2D1_POINT_2F prev, D2D1_POINT_2F play, D2D1_POINT_2F next, double now) {
        UpdateMediaButtonAnimations(now, playing);
        DrawMediaButton(prev, MediaLayout::kNavButtonRadius, 0, false, previousEnabled);
        DrawMediaButton(play, MediaLayout::kPlayButtonRadius, playing ? 1 : 2, true);
        DrawMediaButton(next, MediaLayout::kNavButtonRadius, 3, false, nextEnabled);
    }

    void DrawMediaButton(D2D1_POINT_2F center, float radius, int kind, bool primary, bool enabled=true) {
        int buttonCmd = (kind == 0) ? 0 : ((kind == 1 || kind == 2) ? 1 : 2);
        bool isHovered = enabled&&(g_hoveredMediaButton.load() == buttonCmd);
        const float press = (enabled&&buttonCmd >= 0 && buttonCmd < 3) ? mediaBtnPress_[buttonCmd] : 0.0f;

        const float r = radius * (1.0f - 0.13f * press);

        const D2D1_COLOR_F restingBg = D2D1::ColorF(
            1.0f, 1.0f, 1.0f,
            primary ? (isHovered ? 0.16f : 0.080f) : (isHovered ? 0.09f : 0.040f)
        );
        const D2D1_COLOR_F pressedBg = D2D1::ColorF(
            currentAccent_.r, currentAccent_.g, currentAccent_.b,
            primary ? 0.28f : 0.18f
        );

        const D2D1_COLOR_F currentBg = D2D1::ColorF(
            restingBg.r + (pressedBg.r - restingBg.r) * press,
            restingBg.g + (pressedBg.g - restingBg.g) * press,
            restingBg.b + (pressedBg.b - restingBg.b) * press,
            restingBg.a + (pressedBg.a - restingBg.a) * press
        );

        if (ID2D1SolidColorBrush* bg = AcquireBrush(currentBg)) {
            target_->FillEllipse(D2D1::Ellipse(center, r, r), bg);
        }

        const float baseOpacity = primary ? (isHovered ? 1.0f : 0.88f) : (isHovered ? 0.92f : 0.62f);
        const float iconOpacity = enabled?Clamp(baseOpacity + (1.0f - baseOpacity) * press, 0.0f, 1.0f):0.26f;
        accentBrush_->SetOpacity(iconOpacity);

        if (kind == 0 || kind == 3) {
            DrawSkipIcon(center, kind == 3, skipProgress_[kind == 3 ? 1 : 0], iconOpacity, press);
            accentBrush_->SetOpacity(1.0f);
            return;
        }

        if (kind == 1 || kind == 2) {
            DrawPlayPauseIcon(center, iconOpacity, press);
            accentBrush_->SetOpacity(1.0f);
            return;
        }

        const wchar_t* glyph = nullptr;
        IDWriteTextFormat* fmt = nullptr;
        if (usingFluentIcons_) {
            if (kind == 0) {
                glyph = L"\uF8AC";
                fmt = mediaNavIconFormat_.Get();
            } else if (kind == 1) {
                glyph = L"\uF8AE";
                fmt = mediaPlayIconFormat_.Get();
            } else if (kind == 2) {
                glyph = L"\uF5B0";
                fmt = mediaPlayIconFormat_.Get();
            } else if (kind == 3) {
                glyph = L"\uF8AD";
                fmt = mediaNavIconFormat_.Get();
            }
        } else {
            if (kind == 0) {
                glyph = L"\uE100";
                fmt = mediaNavIconFormat_.Get();
            } else if (kind == 1) {
                glyph = L"\uE103";
                fmt = mediaPlayIconFormat_.Get();
            } else if (kind == 2) {
                glyph = L"\uE102";
                fmt = mediaPlayIconFormat_.Get();
            } else if (kind == 3) {
                glyph = L"\uE101";
                fmt = mediaNavIconFormat_.Get();
            }
        }

        if (glyph && fmt) {
            const float offsetX = (kind == 2) ? 1.0f : 0.0f;
            D2D1_RECT_F glyphRect = D2D1::RectF(
                center.x - radius + offsetX,
                center.y - radius,
                center.x + radius + offsetX,
                center.y + radius
            );

            if (press > 0.001f) {
                D2D1_MATRIX_3X2_F oldTransform;
                target_->GetTransform(&oldTransform);
                const float scaleFactor = 1.0f - 0.13f * press;
                target_->SetTransform(D2D1::Matrix3x2F::Scale(scaleFactor, scaleFactor, center) * oldTransform);
                target_->DrawTextW(glyph, 1, fmt, glyphRect, accentBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
                target_->SetTransform(oldTransform);
            } else {
                target_->DrawTextW(glyph, 1, fmt, glyphRect, accentBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
            }
        }

        accentBrush_->SetOpacity(1.0f);
    }

    // ── Play/pause morph ─────────────────────────────────────────────────────
    // Both icons are two quads with matching vertices: the pause bars become the
    // two halves of the play triangle (the right half collapses into the tip).
    static constexpr float kPlayPauseCorner = 1.5f;

    struct PlayPauseShapes {
        D2D1_POINT_2F pause[8];
        D2D1_POINT_2F play[8];
    };

    static const PlayPauseShapes& GetPlayPauseShapes() {
        static const PlayPauseShapes shapes = [] {
            PlayPauseShapes s = {};
            const float rr = kPlayPauseCorner;
            const float bx0 = 2.1f, bx1 = 6.5f, by = 7.5f;
            // Left bar, then right bar: TL, TR, BR, BL.
            s.pause[0] = D2D1::Point2F(-bx1 + rr, -by + rr);
            s.pause[1] = D2D1::Point2F(-bx0 - rr, -by + rr);
            s.pause[2] = D2D1::Point2F(-bx0 - rr,  by - rr);
            s.pause[3] = D2D1::Point2F(-bx1 + rr,  by - rr);
            s.pause[4] = D2D1::Point2F( bx0 + rr, -by + rr);
            s.pause[5] = D2D1::Point2F( bx1 - rr, -by + rr);
            s.pause[6] = D2D1::Point2F( bx1 - rr,  by - rr);
            s.pause[7] = D2D1::Point2F( bx0 + rr,  by - rr);

            // Triangle (optically centred), split by a shared edge T-U.
            const D2D1_POINT_2F A = D2D1::Point2F(-5.5f, -7.5f);
            const D2D1_POINT_2F B = D2D1::Point2F(-5.5f,  7.5f);
            const D2D1_POINT_2F C = D2D1::Point2F( 7.5f,  0.0f);
            const D2D1_POINT_2F T = D2D1::Point2F( 1.0f, -3.75f);
            const D2D1_POINT_2F U = D2D1::Point2F( 1.0f,  3.75f);
            const float la = std::hypot(B.x - C.x, B.y - C.y);
            const float lb = std::hypot(C.x - A.x, C.y - A.y);
            const float lc = std::hypot(A.x - B.x, A.y - B.y);
            const float per = la + lb + lc;
            const float ix = (la * A.x + lb * B.x + lc * C.x) / per;
            const float iy = (la * A.y + lb * B.y + lc * C.y) / per;
            const float area = 0.5f * std::fabs((B.x - A.x) * (C.y - A.y) - (B.y - A.y) * (C.x - A.x));
            const float inr = 2.0f * area / per;
            const float k = (inr - rr) / inr;
            auto shrink = [&](D2D1_POINT_2F p) {
                return D2D1::Point2F(ix + k * (p.x - ix), iy + k * (p.y - iy));
            };
            s.play[0] = shrink(A); s.play[1] = shrink(T); s.play[2] = shrink(U); s.play[3] = shrink(B);
            s.play[4] = shrink(T); s.play[5] = shrink(C); s.play[6] = shrink(C); s.play[7] = shrink(U);
            return s;
        }();
        return shapes;
    }

    bool EnsureRoundJoinStyle() {
        if (roundJoinStyle_) return true;
        if (!d2dFactory_) return false;
        return SUCCEEDED(d2dFactory_->CreateStrokeStyle(
                   D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND,
                                               D2D1_CAP_STYLE_ROUND, D2D1_LINE_JOIN_ROUND, 10.0f,
                                               D2D1_DASH_STYLE_SOLID, 0.0f),
                   nullptr, 0, &roundJoinStyle_)) && roundJoinStyle_;
    }

    void DrawPlayPauseIcon(D2D1_POINT_2F center, float opacity, float press) {
        if (!d2dFactory_) return;
        EnsureRoundJoinStyle();
        const PlayPauseShapes& sh = GetPlayPauseShapes();
        const float m = Clamp(playMorph_, 0.0f, 1.0f);

        D2D1_POINT_2F p[8];
        for (int i = 0; i < 8; ++i) {
            p[i] = D2D1::Point2F(sh.pause[i].x + (sh.play[i].x - sh.pause[i].x) * m,
                                 sh.pause[i].y + (sh.play[i].y - sh.pause[i].y) * m);
        }

        ComPtr<ID2D1PathGeometry> quad[2];
        for (int q = 0; q < 2; ++q) {
            if (FAILED(d2dFactory_->CreatePathGeometry(&quad[q])) || !quad[q]) return;
            ComPtr<ID2D1GeometrySink> sink;
            if (FAILED(quad[q]->Open(&sink)) || !sink) return;
            sink->BeginFigure(p[q * 4], D2D1_FIGURE_BEGIN_FILLED);
            sink->AddLine(p[q * 4 + 1]);
            sink->AddLine(p[q * 4 + 2]);
            sink->AddLine(p[q * 4 + 3]);
            sink->EndFigure(D2D1_FIGURE_END_CLOSED);
            if (FAILED(sink->Close())) return;
        }

        D2D1_MATRIX_3X2_F oldTransform;
        target_->GetTransform(&oldTransform);

        // Everything is drawn opaque inside a layer that carries the icon opacity,
        // so the overlap between fill, stroke and the two halves never double-blends.
        ID2D1Layer* layer = AcquireLayer();
        const bool layered = layer != nullptr;
        if (layered) {
            target_->PushLayer(
                D2D1::LayerParameters(D2D1::RectF(center.x - 18.0f, center.y - 18.0f,
                                                  center.x + 18.0f, center.y + 18.0f),
                                      nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                      D2D1::IdentityMatrix(), opacity, nullptr, D2D1_LAYER_OPTIONS_NONE),
                layer);
        }
        accentBrush_->SetOpacity(layered ? 1.0f : opacity);

        const float sf = 1.0f - 0.13f * press;
        target_->SetTransform(D2D1::Matrix3x2F::Translation(center.x, center.y) *
                              D2D1::Matrix3x2F::Scale(sf, sf, center) * oldTransform);
        for (int q = 0; q < 2; ++q) {
            target_->FillGeometry(quad[q].Get(), accentBrush_.Get());
            target_->DrawGeometry(quad[q].Get(), accentBrush_.Get(), kPlayPauseCorner * 2.0f,
                                  roundJoinStyle_.Get());
        }
        target_->SetTransform(oldTransform);
        if (layered) target_->PopLayer();
        accentBrush_->SetOpacity(1.0f);
    }

    // ── Song-title change animation ──────────────────────────────────────────
    // Scripts whose characters shape/reorder together can't be animated one
    // glyph at a time, so those titles simply fall back to the plain redraw.
    static bool TitleNeedsShaping(wchar_t c) {
        return (c >= 0x0300 && c <= 0x036F) || (c >= 0x0590 && c <= 0x0DFF) ||
               (c >= 0x0E00 && c <= 0x0EFF) || c == 0x200D;
    }

    // Same formula DrawMarqueeText uses for the title (speed 42), so the hand-off
    // back to the normal marquee at the end of the animation doesn't jump.
    static float TitleScrollOffset(const TitleScroll& sc, double now) {
        return sc.scrolls ? std::fmod(static_cast<float>(now) * 42.0f, sc.cycle) : 0.0f;
    }

    // allLayouts = false keeps only the glyphs visible right now (the outgoing
    // title is frozen, so nothing else of it will ever be seen).
    bool BuildTitleGlyphs(const std::wstring& text, float wrapHeight, float available, double now,
                          bool allLayouts, std::vector<TitleGlyph>& out, TitleScroll& scroll) {
        out.clear();
        scroll = TitleScroll{};
        if (!dwriteFactory_ || !textFormat_ || text.empty() || text.size() > 120) return false;

        ComPtr<IDWriteTextLayout> full;
        if (FAILED(dwriteFactory_->CreateTextLayout(text.c_str(), static_cast<UINT32>(text.size()),
                                                    textFormat_.Get(), 2000.0f, wrapHeight, &full)) || !full) {
            return false;
        }
        DWRITE_TEXT_METRICS tm = {};
        full->GetMetrics(&tm);
        scroll.width = tm.widthIncludingTrailingWhitespace;
        scroll.scrolls = scroll.width > available;
        scroll.cycle = scroll.width + 38.0f;
        scroll.offset0 = TitleScrollOffset(scroll, now);

        for (UINT32 i = 0; i < text.size();) {
            const wchar_t c = text[i];
            if (TitleNeedsShaping(c)) return false;
            const UINT32 len = (IS_HIGH_SURROGATE(c) && i + 1 < text.size() && IS_LOW_SURROGATE(text[i + 1])) ? 2 : 1;
            if (c != L' ' && c != L'\t' && c != 0x00A0 && c != 0x3000) {
                TitleGlyph g;
                g.ch0 = c;
                g.ch1 = (len == 2) ? text[i + 1] : 0;
                float px = 0.0f, py = 0.0f;
                DWRITE_HIT_TEST_METRICS htm = {};
                if (FAILED(full->HitTestTextPosition(i, FALSE, &px, &py, &htm))) return false;
                g.x = px;
                g.sx = px - scroll.offset0;
                g.eligible = (g.sx + htm.width > 0.0f) && (g.sx < available);
                if (allLayouts || g.eligible) {
                    if (FAILED(dwriteFactory_->CreateTextLayout(text.c_str() + i, len, textFormat_.Get(),
                                                                2000.0f, wrapHeight, &g.layout)) || !g.layout) {
                        return false;
                    }
                    DWRITE_TEXT_METRICS gm = {};
                    g.layout->GetMetrics(&gm);
                    g.w = gm.widthIncludingTrailingWhitespace;
                    g.h = gm.height;
                    const float hv = std::sin(static_cast<float>(i) * 12.9898f + static_cast<float>(c) * 78.233f) * 43758.5453f;
                    g.seed = hv - std::floor(hv);
                    out.push_back(std::move(g));
                }
            }
            i += len;
        }
        return !out.empty();
    }

    // Longest common subsequence of identical, visible glyphs; ties prefer the
    // pairs that travel the least. Order is preserved, so matched letters never cross.
    static void MatchTitleGlyphs(std::vector<TitleGlyph>& a, std::vector<TitleGlyph>& b) {
        const size_t n = a.size(), m = b.size();
        std::vector<int> dp((n + 1) * (m + 1), 0);
        auto at = [&](size_t i, size_t j) -> int& { return dp[i * (m + 1) + j]; };
        auto same = [&](size_t i, size_t j) {
            return a[i].eligible && b[j].eligible && a[i].ch0 == b[j].ch0 && a[i].ch1 == b[j].ch1;
        };
        auto pairScore = [&](size_t i, size_t j) {
            return 1000 - static_cast<int>(std::min(std::fabs(a[i].sx - b[j].sx), 900.0f));
        };
        for (size_t i = 1; i <= n; ++i) {
            for (size_t j = 1; j <= m; ++j) {
                int best = std::max(at(i - 1, j), at(i, j - 1));
                if (same(i - 1, j - 1)) best = std::max(best, at(i - 1, j - 1) + pairScore(i - 1, j - 1));
                at(i, j) = best;
            }
        }
        size_t i = n, j = m;
        while (i > 0 && j > 0) {
            if (same(i - 1, j - 1) && at(i, j) == at(i - 1, j - 1) + pairScore(i - 1, j - 1)) {
                a[i - 1].match = static_cast<int>(j - 1);
                b[j - 1].match = static_cast<int>(i - 1);
                --i; --j;
            } else if (at(i - 1, j) >= at(i, j - 1)) {
                --i;
            } else {
                --j;
            }
        }
    }

    void StartTitleTransition(const std::wstring& oldText, const std::wstring& newText,
                              D2D1_RECT_F rect, double now) {
        const float h = rect.bottom - rect.top;
        const float avail = rect.right - rect.left;
        if (!BuildTitleGlyphs(oldText, h, avail, now, false, titleOld_, titleOldScroll_) ||
            !BuildTitleGlyphs(newText, h, avail, now, true, titleNew_, titleNewScroll_)) {
            titleOld_.clear();
            titleNew_.clear();
            return;
        }
        MatchTitleGlyphs(titleOld_, titleNew_);
        titleAvail_ = avail;
        titleAnimStart_ = now;
        titleAnimDur_ = 1.0f;
        titleAnimActive_ = true;
    }

    // t: 0 = solid, 1 = gone. Rises, sways, stretches upward and thins out; extra
    // translucent copies trail above it so the edge looks soft instead of cut.
    // Used in reverse (t counting down, smaller amp) to make letters condense in.
    void DrawSmokeGlyph(const TitleGlyph& g, D2D1_POINT_2F origin, float t, float amp,
                        ID2D1Brush* brush, float baseOpacity) {
        if (t >= 0.999f || !g.layout) return;
        if (t <= 0.0f) {
            brush->SetOpacity(baseOpacity);
            target_->DrawTextLayout(origin, g.layout.Get(), brush, D2D1_DRAW_TEXT_OPTIONS_NONE);
            return;
        }
        D2D1_MATRIX_3X2_F oldT;
        target_->GetTransform(&oldT);

        const float seed = g.seed;
        const float rise = 16.0f * amp * std::pow(t, 1.15f);
        const float sway = std::sin(t * (4.5f + 3.0f * seed) + seed * 6.2832f) * 4.5f * amp * std::sqrt(t);
        const float angle = (seed - 0.5f) * 50.0f * t * amp;
        const float sx = 1.0f + 0.55f * t * amp;
        const float sy = 1.0f + 1.40f * t * amp;
        const float alpha = std::pow(1.0f - t, 1.6f) * baseOpacity;
        const float soft = SkipSmooth(t / 0.25f);  // soft copies fade in as it starts to dissolve
        const float spread = t * 3.2f * amp;
        const D2D1_POINT_2F pivot = D2D1::Point2F(origin.x + g.w * 0.5f, origin.y + g.h * 0.82f);

        for (int k = 0; k < 4; ++k) {
            const float dx = (k == 1) ? -spread * 0.9f : (k == 3 ? spread * 0.9f : 0.0f);
            const float dy = -static_cast<float>(k) * spread * 0.7f;
            const float a = (k == 0) ? alpha * (1.0f - 0.55f * soft) : alpha * 0.28f * soft;
            if (a <= 0.003f) continue;
            brush->SetOpacity(Clamp(a, 0.0f, 1.0f));
            target_->SetTransform(
                D2D1::Matrix3x2F::Scale(sx, sy, pivot) *
                D2D1::Matrix3x2F::Rotation(angle * (1.0f + 0.25f * static_cast<float>(k)), pivot) *
                D2D1::Matrix3x2F::Translation(sway + dx, -rise + dy) * oldT);
            target_->DrawTextLayout(origin, g.layout.Get(), brush, D2D1_DRAW_TEXT_OPTIONS_NONE);
        }
        target_->SetTransform(oldT);
        brush->SetOpacity(baseOpacity);
    }

    // Returns true when it drew the title itself (animation running); false means
    // the caller should draw the title the normal way.
    bool DrawTitleTransition(const std::wstring& text, D2D1_RECT_F rect, ID2D1Brush* brush,
                             double now, bool realTitle) {
        // The title is only drawn while the expanded media card is visible, so a
        // long gap means the old title was never on screen: just snap.
        const bool recentlyDrawn = titleLastDrawn_ >= 0.0 && (now - titleLastDrawn_) < 0.25;
        titleLastDrawn_ = now;

        if (text != titleShown_) {
            const std::wstring oldText = titleShown_;
            const bool oldWasReal = !titleShownPlaceholder_;
            titleShown_ = text;
            titleShownPlaceholder_ = !realTitle;
            titleAnimActive_ = false;
            titleOld_.clear();
            titleNew_.clear();
            if (expandedAnim_ && recentlyDrawn && realTitle && oldWasReal && !oldText.empty()) {
                StartTitleTransition(oldText, text, rect, now);
            }
        } else if (titleAnimActive_ && (!recentlyDrawn || !expandedAnim_)) {
            titleAnimActive_ = false;
            titleOld_.clear();
            titleNew_.clear();
        }

        if (!titleAnimActive_) return false;

        const float time = static_cast<float>(now - titleAnimStart_);
        if (time >= titleAnimDur_) {
            titleAnimActive_ = false;
            titleOld_.clear();
            titleNew_.clear();
            return false;
        }

        const float baseOpacity = brush->GetOpacity();
        const float avail = std::max(titleAvail_, 1.0f);
        const float newOffset = TitleScrollOffset(titleNewScroll_, now);
        target_->PushAxisAlignedClip(
            D2D1::RectF(rect.left - 4.0f, rect.top - 20.0f, rect.right + 4.0f, rect.bottom + 6.0f),
            D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);

        // Old letters with no partner: dissolve into smoke, left to right. The old
        // title is frozen at the spot where it was when the track changed.
        const float oldSpan = std::max(std::min(titleOldScroll_.width, avail), 1.0f);
        for (const TitleGlyph& g : titleOld_) {
            if (g.match >= 0 || !g.eligible) continue;
            const float f = Clamp(g.sx / oldSpan, 0.0f, 1.0f);
            const float t = Clamp((time - 0.22f * f) / 0.60f, 0.0f, 1.0f);
            DrawSmokeGlyph(g, D2D1::Point2F(rect.left + g.sx, rect.top), t, 1.0f, brush, baseOpacity);
        }

        // Letters present in both titles: glide to their new position (which keeps
        // scrolling if the new title is a marquee).
        brush->SetOpacity(baseOpacity);
        for (const TitleGlyph& g : titleOld_) {
            if (g.match < 0) continue;
            const TitleGlyph& n = titleNew_[static_cast<size_t>(g.match)];
            const float e = SkipEaseInOut((time - 0.04f) / 0.55f);
            const float targetX = n.x - newOffset;
            const float x = g.sx + (targetX - g.sx) * e;
            const float lift = -1.5f * std::sin(3.14159265f * e);
            target_->DrawTextLayout(D2D1::Point2F(rect.left + x, rect.top + lift), g.layout.Get(), brush,
                                    D2D1_DRAW_TEXT_OPTIONS_NONE);
        }

        // New letters with no partner: condense out of the smoke. A scrolling title
        // is drawn at its live marquee position, including the wrapped copy.
        const float newSpan = std::max(std::min(titleNewScroll_.width, avail), 1.0f);
        for (const TitleGlyph& g : titleNew_) {
            if (g.match >= 0) continue;
            const float xs = g.x - newOffset;
            const float f = Clamp(xs / newSpan, 0.0f, 1.0f);
            const float u = Clamp((time - 0.28f - 0.20f * f) / 0.50f, 0.0f, 1.0f);
            if (xs + g.w > 0.0f && xs < avail) {
                DrawSmokeGlyph(g, D2D1::Point2F(rect.left + xs, rect.top), 1.0f - u, 0.45f, brush, baseOpacity);
            }
            if (titleNewScroll_.scrolls) {
                const float xs2 = xs + titleNewScroll_.cycle;
                if (xs2 + g.w > 0.0f && xs2 < avail) {
                    DrawSmokeGlyph(g, D2D1::Point2F(rect.left + xs2, rect.top), 1.0f - u, 0.45f, brush, baseOpacity);
                }
            }
        }

        brush->SetOpacity(baseOpacity);
        target_->PopAxisAlignedClip();
        g_layoutDirty = true;
        return true;
    }

    // ── Progress bar styles (Wavy / Squiggle / Bar) ──────────────────────────
    // Slim is the original bar and keeps its own code path in DrawMedia. The
    // hit test is untouched: every shape here stays inside the scrubber's hit area.
    void DrawStyledProgress(ProgressStyle style, float barLeft, float barRight, float cy,
                            float progress, bool dragging, bool playing, double now) {
        const float width = barRight - barLeft;
        if (width <= 8.0f) return;
        progress = Clamp(progress, 0.0f, 1.0f);
        const float thumbX = barLeft + width * progress;

        ComPtr<ID2D1SolidColorBrush> accent, track;
        if (FAILED(target_->CreateSolidColorBrush(WithAlpha(material_.accent, 1.0f), &accent)) || !accent) return;
        if (FAILED(target_->CreateSolidColorBrush(material_.raisedStrong, &track)) || !track) return;
        EnsureRoundJoinStyle();

        // Wave strength eases toward 0 when paused and back to 1 when playing.
        {
            const bool fresh = progressLastTime_ >= 0.0 && (now - progressLastTime_) < 0.25;
            const float target = playing ? 1.0f : 0.0f;
            if (!fresh) {
                progressAmp_ = target;
            } else {
                const float dt = static_cast<float>(now - progressLastTime_);
                progressAmp_ += (target - progressAmp_) * (1.0f - std::exp(-dt / 0.16f));
                if (std::fabs(target - progressAmp_) < 0.004f) {
                    progressAmp_ = target;
                } else {
                    g_layoutDirty = true;
                }
            }
            progressLastTime_ = now;
        }
        const float amp = progressAmp_;

        auto drawEndDot = [&](float x) {
            ComPtr<ID2D1SolidColorBrush> dot;
            if (SUCCEEDED(target_->CreateSolidColorBrush(WithAlpha(material_.accent, 0.9f), &dot)) && dot) {
                target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x, cy), 1.7f, 1.7f), dot.Get());
            }
        };

        if (style == ProgressStyle::Bar) {
            // Thick rounded bar split by a vertical line thumb, with a dot at the end.
            const float half = dragging ? 4.5f : 4.0f;
            const float gap = dragging ? 5.0f : 4.0f;
            const float fillRight = thumbX - gap;
            const float trackLeft = thumbX + gap;
            if (fillRight - barLeft > 1.0f) {
                target_->FillRoundedRectangle(
                    D2D1::RoundedRect(D2D1::RectF(barLeft, cy - half, fillRight, cy + half), half, half),
                    accent.Get());
            }
            if (barRight - trackLeft > 1.0f) {
                target_->FillRoundedRectangle(
                    D2D1::RoundedRect(D2D1::RectF(trackLeft, cy - half, barRight, cy + half), half, half),
                    track.Get());
                drawEndDot(barRight - half);
            }
            const float tw = dragging ? 4.0f : 3.0f;
            const float th = dragging ? 24.0f : 20.0f;
            target_->FillRoundedRectangle(
                D2D1::RoundedRect(D2D1::RectF(thumbX - tw * 0.5f, cy - th * 0.5f, thumbX + tw * 0.5f, cy + th * 0.5f),
                                  tw * 0.5f, tw * 0.5f),
                accent.Get());
            return;
        }

        // Wavy and Squiggle: a travelling sine wave up to the thumb, a thin flat
        // line after it. Squiggle is shorter, shallower and about half the speed.
        const bool wavy = (style == ProgressStyle::Wavy);
        const float A = (wavy ? 3.2f : 1.8f) * amp;
        const float lambda = wavy ? 26.0f : 15.0f;
        const double freq = wavy ? 0.9 : 0.45;
        const float strokeW = wavy ? 3.4f : 3.0f;
        const float k = 6.2831853f / lambda;
        const float phase = static_cast<float>(std::fmod(now * freq, 1.0) * 6.2831853);
        const float endTaper = wavy ? 16.0f : 10.0f;  // flattens into the thumb

        if (thumbX - barLeft > 1.5f) {
            std::vector<D2D1_POINT_2F> pts;
            pts.reserve(static_cast<size_t>((thumbX - barLeft) / 1.25f) + 3);
            for (float x = barLeft;; x += 1.25f) {
                const float xx = std::min(x, thumbX);
                const float taper = std::min(SkipSmooth((xx - barLeft) / 10.0f),
                                             SkipSmooth((thumbX - xx) / endTaper));
                pts.push_back(D2D1::Point2F(xx, cy + A * taper * std::sin(k * (xx - barLeft) - phase)));
                if (x >= thumbX) break;
            }
            ComPtr<ID2D1PathGeometry> path;
            if (SUCCEEDED(d2dFactory_->CreatePathGeometry(&path)) && path) {
                ComPtr<ID2D1GeometrySink> sink;
                if (SUCCEEDED(path->Open(&sink)) && sink) {
                    sink->BeginFigure(pts[0], D2D1_FIGURE_BEGIN_HOLLOW);
                    if (pts.size() > 1) sink->AddLines(pts.data() + 1, static_cast<UINT32>(pts.size() - 1));
                    sink->EndFigure(D2D1_FIGURE_END_OPEN);
                    if (SUCCEEDED(sink->Close())) {
                        target_->DrawGeometry(path.Get(), accent.Get(), strokeW, roundJoinStyle_.Get());
                    }
                }
            }
        }

        const float thumbR = dragging ? 7.0f : 5.5f;
        const float trackStart = thumbX + (wavy ? thumbR + 3.0f : 4.0f);
        if (barRight - trackStart > 2.0f) {
            const float tw = wavy ? 2.2f : 2.8f;
            target_->DrawLine(D2D1::Point2F(trackStart, cy), D2D1::Point2F(barRight - 2.0f, cy),
                              track.Get(), tw, roundJoinStyle_.Get());
            if (wavy) drawEndDot(barRight - 1.7f);
        }

        if (wavy) {
            if (dragging) {
                ComPtr<ID2D1SolidColorBrush> halo;
                if (SUCCEEDED(target_->CreateSolidColorBrush(WithAlpha(material_.accent, 0.22f), &halo)) && halo) {
                    target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(thumbX, cy), thumbR * 2.0f, thumbR * 2.0f),
                                         halo.Get());
                }
            }
            target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(thumbX, cy), thumbR, thumbR), accent.Get());
        } else {
            const float tw = dragging ? 4.0f : 3.0f;
            const float th = dragging ? 22.0f : 18.0f;
            target_->FillRoundedRectangle(
                D2D1::RoundedRect(D2D1::RectF(thumbX - tw * 0.5f, cy - th * 0.5f, thumbX + tw * 0.5f, cy + th * 0.5f),
                                  tw * 0.5f, tw * 0.5f),
                accent.Get());
        }
    }

    // ── Artist / album: gentle swap ──────────────────────────────────────────
    // The old line drifts up and fades while the new one rises into place. Only
    // runs when the line was already on screen; otherwise the text just appears.
    void DrawSwapMarquee(SwapTextState& st, const std::wstring& text, D2D1_RECT_F rect,
                         IDWriteTextFormat* format, ID2D1Brush* brush, double now, float speed,
                         MarqueeLayoutCache& cache, float delay) {
        constexpr float kDur = 0.38f;
        const bool recentlyDrawn = st.lastDrawn >= 0.0 && (now - st.lastDrawn) < 0.25;
        st.lastDrawn = now;

        if (text != st.shown) {
            if (recentlyDrawn && expandedAnim_) {
                st.prev = st.shown;
                st.start = now;
            } else {
                st.prev.clear();
                st.start = -1.0;
            }
            st.shown = text;
        } else if (st.start >= 0.0 && !recentlyDrawn) {
            st.start = -1.0;
        }

        const float elapsed = st.start >= 0.0 ? static_cast<float>(now - st.start) : -1.0f;
        if (elapsed < 0.0f || elapsed >= delay + kDur) {
            st.start = -1.0;
            DrawMarqueeText(text, rect, format, brush, now, speed, cache);
            return;
        }

        const float u = Clamp((elapsed - delay) / kDur, 0.0f, 1.0f);
        const float e = SkipEaseInOut(u);
        const float base = brush->GetOpacity();
        const float dy = 5.0f;
        D2D1_RECT_F up = rect;
        up.top -= dy * e;
        up.bottom -= dy * e;
        D2D1_RECT_F down = rect;
        down.top += dy * (1.0f - e);
        down.bottom += dy * (1.0f - e);

        brush->SetOpacity(base * (1.0f - SkipSmooth(u * 1.4f)));
        DrawMarqueeText(st.prev, up, format, brush, now, speed, st.prevCache);
        brush->SetOpacity(base * SkipSmooth((u - 0.25f) / 0.75f));
        DrawMarqueeText(text, down, format, brush, now, speed, cache);
        brush->SetOpacity(base);
        g_layoutDirty = true;
    }

    // ── Album art: flip ──────────────────────────────────────────────────────
    // The decoder assigns a fresh generation on every poll during the post-change
    // settle window even when the image is identical, so the flip is keyed on a
    // hash of the pixels instead and only fires when the picture really changed.
    uint64_t ArtContentHash(const MediaSnapshot& media) {
        if (!media.art) return 0;
        if (artHashValue_ != 0 && artHashGen_ == media.art->generation) return artHashValue_;
        uint64_t h = 1469598103934665603ull;
        h = (h ^ static_cast<uint64_t>(media.art->width)) * 1099511628211ull;
        h = (h ^ static_cast<uint64_t>(media.art->height)) * 1099511628211ull;
        const std::vector<uint8_t>& v = media.art->bgra;
        for (size_t i = 0; i < v.size(); i += 61) {
            h = (h ^ v[i]) * 1099511628211ull;
        }
        if (h == 0) h = 1;
        artHashGen_ = media.art->generation;
        artHashValue_ = h;
        return h;
    }

    static D2D1_RECT_F ComputeCoverSourceRect(ID2D1Bitmap* bitmap, const D2D1_RECT_F& dst) {
        const D2D1_SIZE_F srcSize = bitmap->GetSize();
        const float dstW = dst.right - dst.left;
        const float dstH = dst.bottom - dst.top;
        if (srcSize.width <= 0.0f || srcSize.height <= 0.0f || dstW <= 0.0f || dstH <= 0.0f) {
            return D2D1::RectF(0.0f, 0.0f, srcSize.width, srcSize.height);
        }
        const float srcAspect = srcSize.width / srcSize.height;
        const float dstAspect = dstW / dstH;
        if (srcAspect > dstAspect) {
            const float cropW = srcSize.height * dstAspect;
            const float x = (srcSize.width - cropW) * 0.5f;
            return D2D1::RectF(x, 0.0f, x + cropW, srcSize.height);
        }
        const float cropH = srcSize.width / dstAspect;
        const float y = (srcSize.height - cropH) * 0.5f;
        return D2D1::RectF(0.0f, y, srcSize.width, y + cropH);
    }

    void DrawArtFace(ID2D1Bitmap* bitmap, D2D1_RECT_F rect, float radius) {
        auto mask = GetShapeGeometry(rect, radius, false);
        ID2D1Layer* layer = AcquireLayer();
        const bool roundedClip = mask && layer;
        if (roundedClip) {
            target_->PushLayer(D2D1::LayerParameters(rect, mask.Get()), layer);
        } else {
            target_->PushAxisAlignedClip(rect, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        }
        if (bitmap) {
            const D2D1_RECT_F src = ComputeCoverSourceRect(bitmap, rect);
            target_->DrawBitmap(bitmap, rect, 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, &src);
        } else {
            accentBrush_->SetOpacity(0.24f);
            target_->FillRoundedRectangle(D2D1::RoundedRect(rect, radius, radius), accentBrush_.Get());
            accentBrush_->SetOpacity(1.0f);
        }
        if (roundedClip) {
            target_->PopLayer();
        } else {
            target_->PopAxisAlignedClip();
        }
    }

    void DrawAlbumArtFlip(const MediaSnapshot& media, D2D1_RECT_F rect, double now,
                          float radius, bool drawBadge) {
        constexpr double kFlipDuration = 0.62;
        const bool recentlyDrawn = artFlipLastDrawn_ >= 0.0 && (now - artFlipLastDrawn_) < 0.25;
        artFlipLastDrawn_ = now;

        const uint64_t hash = ArtContentHash(media);
        if (!artFlipInit_ || !recentlyDrawn) {
            artFlipInit_ = true;
            artFlipHash_ = hash;
            artFlipStart_ = -1.0;
            artFlipOld_.Reset();
        } else if (hash != artFlipHash_) {
            // Mid-flip changes just retarget the face shown after the turn.
            if (expandedAnim_ && artFlipStart_ < 0.0 && hash != 0) {
                artFlipOld_ = artBitmap_;  // still the previous cover: not rebuilt yet
                artFlipStart_ = now;
            }
            artFlipHash_ = hash;
        }

        float p = -1.0f;
        if (artFlipStart_ >= 0.0) {
            p = static_cast<float>((now - artFlipStart_) / kFlipDuration);
            if (p >= 1.0f) {
                artFlipStart_ = -1.0;
                artFlipOld_.Reset();
                p = -1.0f;
            }
        }
        if (p < 0.0f) {
            DrawAlbumArt(media, rect, now, radius, drawBadge);
            return;
        }

        g_layoutDirty = true;
        const float q = SkipEaseInOut(p);
        const float c = std::fabs(std::cos(3.14159265f * q));  // 1 = facing us, 0 = edge-on
        if (c < 0.02f) return;

        const D2D1_POINT_2F center = D2D1::Point2F((rect.left + rect.right) * 0.5f,
                                                   (rect.top + rect.bottom) * 0.5f);
        D2D1_MATRIX_3X2_F oldTransform;
        target_->GetTransform(&oldTransform);
        target_->SetTransform(D2D1::Matrix3x2F::Scale(c, 1.0f - 0.05f * (1.0f - c), center) * oldTransform);

        if (q < 0.5f) {
            DrawArtFace(artFlipOld_.Get(), rect, radius);
        } else {
            DrawAlbumArt(media, rect, now, radius, drawBadge);
        }

        // Darken the face as it turns away, for a sense of depth.
        ComPtr<ID2D1SolidColorBrush> shade;
        if (SUCCEEDED(target_->CreateSolidColorBrush(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.35f * (1.0f - c)), &shade)) && shade) {
            target_->FillRoundedRectangle(D2D1::RoundedRect(rect, radius, radius), shade.Get());
        }
        target_->SetTransform(oldTransform);
    }

    // ── Album art (collapsed pill): record drop ──────────────────────────────
    // A track change plays as a record swap: the old disc spins up and is thrown
    // away while the new one drops in from above, spinning fast, then springs onto
    // the pill and slows to rest. Skipping backwards spins the other way. Same
    // cover, new track: a short press-and-rebound with the ring and glint.
    void EnsureArtBitmap(const MediaSnapshot& media) {
        if (!media.art) return;
        const BitmapPixels& art = *media.art;
        if (artGeneration_ != art.generation || !artBitmap_) {
            D2D1_BITMAP_PROPERTIES props = D2D1::BitmapProperties(
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
            target_->CreateBitmap(D2D1::SizeU(art.width, art.height),
                                  art.bgra.data(), art.width * 4,
                                  &props, &artBitmap_);
            artGeneration_ = art.generation;
        }
    }

    // One disc: scaled about its centre, the picture spun inside a fixed round
    // mask. `lag` is how far the angle moved over the last few ms; it drives the
    // ghost copies drawn on top of the disc.
    void DrawArtDisc(ID2D1Bitmap* bitmap, D2D1_RECT_F rect, float radius,
                     float scale, float angle, float lag, float alpha) {
        if (alpha <= 0.004f || scale <= 0.02f) return;
        const D2D1_POINT_2F c = D2D1::Point2F((rect.left + rect.right) * 0.5f,
                                              (rect.top + rect.bottom) * 0.5f);
        D2D1_MATRIX_3X2_F base;
        target_->GetTransform(&base);
        const D2D1_MATRIX_3X2_F scaled = D2D1::Matrix3x2F::Scale(scale, scale, c) * base;
        target_->SetTransform(scaled);

        auto mask = GetShapeGeometry(rect, radius, false);
        ID2D1Layer* layer = AcquireLayer();
        const bool clipped = mask && layer;
        if (clipped) {
            target_->PushLayer(D2D1::LayerParameters(rect, mask.Get(), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                     D2D1::IdentityMatrix(), Clamp(alpha, 0.0f, 1.0f)),
                               layer);
        } else {
            target_->PushAxisAlignedClip(rect, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        }

        const float speed = std::min(std::fabs(lag) / 16.0f, 1.0f);
        const int ghosts = (bitmap && speed > 0.05f) ? 3 : 0;
        for (int k = 0; k <= ghosts; ++k) {
            const float a = (k == 0) ? 1.0f : 0.30f * speed * (1.0f - 0.30f * static_cast<float>(k - 1));
            target_->SetTransform(
                D2D1::Matrix3x2F::Rotation(angle - lag * static_cast<float>(k), c) * scaled);
            if (bitmap) {
                const D2D1_RECT_F src = ComputeCoverSourceRect(bitmap, rect);
                target_->DrawBitmap(bitmap, rect, a, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, &src);
            } else {
                accentBrush_->SetOpacity(0.24f);
                target_->FillRoundedRectangle(D2D1::RoundedRect(rect, radius, radius), accentBrush_.Get());
                accentBrush_->SetOpacity(1.0f);
            }
        }

        if (clipped) {
            target_->PopLayer();
        } else {
            target_->PopAxisAlignedClip();
        }
        target_->SetTransform(base);
    }

    // Accent ring leaving the rim + a soft glint sweeping across the disc.
    // ringP / sheenP: <0 or >1 = not running, otherwise progress 0..1.
    void DrawArtLandingFx(D2D1_RECT_F rect, float radius, float ringP, float sheenP, float dir) {
        const D2D1_POINT_2F c = D2D1::Point2F((rect.left + rect.right) * 0.5f,
                                              (rect.top + rect.bottom) * 0.5f);
        const float r0 = std::min(rect.right - rect.left, rect.bottom - rect.top) * 0.5f;

        if (sheenP > 0.0f && sheenP < 1.0f) {
            const float e = SkipEaseInOut(sheenP);
            const float pos = (e * 2.0f - 1.0f) * 1.3f * r0;
            const float half = 0.55f * r0;
            const float dx = 0.82f * dir, dy = -0.57f;
            const float peak = 0.34f * std::sin(3.14159265f * sheenP);
            D2D1_GRADIENT_STOP stops[3] = {
                {0.0f, D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.0f)},
                {0.5f, D2D1::ColorF(1.0f, 1.0f, 1.0f, peak)},
                {1.0f, D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.0f)},
            };
            ComPtr<ID2D1GradientStopCollection> coll;
            ComPtr<ID2D1LinearGradientBrush> glint;
            if (SUCCEEDED(target_->CreateGradientStopCollection(stops, 3, &coll)) && coll &&
                SUCCEEDED(target_->CreateLinearGradientBrush(
                    D2D1::LinearGradientBrushProperties(
                        D2D1::Point2F(c.x + dx * (pos - half), c.y + dy * (pos - half)),
                        D2D1::Point2F(c.x + dx * (pos + half), c.y + dy * (pos + half))),
                    coll.Get(), &glint)) && glint) {
                target_->FillRoundedRectangle(D2D1::RoundedRect(rect, radius, radius), glint.Get());
            }
        }

        for (int i = 0; i < 2; ++i) {
            const float p = (ringP - 0.16f * static_cast<float>(i)) / (1.0f - 0.16f * static_cast<float>(i));
            if (p <= 0.0f || p >= 1.0f) continue;
            const float e = 1.0f - (1.0f - p) * (1.0f - p) * (1.0f - p);
            const float a = (i == 0 ? 0.60f : 0.28f) * (1.0f - p) * (1.0f - p);
            const float rr = r0 + 0.8f + 4.2f * e;
            accentBrush_->SetOpacity(a);
            target_->DrawEllipse(D2D1::Ellipse(c, rr, rr), accentBrush_.Get(), 0.6f + 1.4f * (1.0f - p));
        }
        accentBrush_->SetOpacity(1.0f);
    }

    void DrawAlbumArtDrop(const MediaSnapshot& media, D2D1_RECT_F rect, double now, float radius) {
        constexpr double kFullDur = 0.95;
        constexpr double kPulseDur = 0.55;
        constexpr double kTitleWait = 0.9;  // how long to wait for a new cover after a title change
        const bool recentlyDrawn = pillArtLastDrawn_ >= 0.0 && (now - pillArtLastDrawn_) < 0.25;
        pillArtLastDrawn_ = now;

        const uint64_t hash = ArtContentHash(media);
        if (!pillArtInit_ || !recentlyDrawn || !pillCoverAnim_) {
            // First frame, the pill was off screen, or the animation is turned off: snap.
            pillArtInit_ = true;
            pillArtHash_ = hash;
            pillTitle_ = media.title;
            pillArtStart_ = -1.0;
            pillTitlePendingAt_ = -1.0;
            pillArtOld_.Reset();
            pillArtLast_.Reset();
        } else {
            float dir = 1.0f;
            if (lastSkipClickAt_ >= 0.0 && (now - lastSkipClickAt_) < 6.0) dir = lastSkipDir_;

            if (hash != pillArtHash_) {
                // The picture really changed (the decoder re-issues generations
                // for identical covers, hence the hash).
                if (pillArtStart_ < 0.0 && hash != 0) {
                    pillArtOld_ = pillArtLast_;  // what was on screen last frame; may be empty
                    pillArtStart_ = now;
                    pillArtPulse_ = false;
                    pillArtDir_ = dir;
                    pillArtFullAt_ = now;
                    pillTitlePendingAt_ = -1.0;
                }
                pillArtHash_ = hash;
            }

            if (media.title != pillTitle_) {
                const bool hadTitle = !pillTitle_.empty();
                pillTitle_ = media.title;
                // Only arm the pulse if no drop is running or just finished; the
                // metadata often arrives before the new cover does.
                if (hadTitle && !media.title.empty() && pillArtStart_ < 0.0 &&
                    (now - pillArtFullAt_) > 1.6) {
                    pillTitlePendingAt_ = now;
                }
            }
            if (pillTitlePendingAt_ >= 0.0) {
                if (pillArtStart_ >= 0.0) {
                    pillTitlePendingAt_ = -1.0;
                } else if (now - pillTitlePendingAt_ >= kTitleWait) {
                    // No new cover showed up: same album, so do the gentle pulse.
                    pillTitlePendingAt_ = -1.0;
                    pillArtOld_.Reset();
                    pillArtStart_ = now;
                    pillArtPulse_ = true;
                    pillArtDir_ = dir;
                } else {
                    g_layoutDirty = true;  // keep frames coming while we wait
                }
            }
        }

        EnsureArtBitmap(media);
        ID2D1Bitmap* fresh = !media.art ? nullptr : artBitmap_.Get();

        float p = -1.0f;
        if (pillArtStart_ >= 0.0) {
            p = static_cast<float>((now - pillArtStart_) / (pillArtPulse_ ? kPulseDur : kFullDur));
            if (p >= 1.0f) {
                pillArtStart_ = -1.0;
                pillArtOld_.Reset();
                p = -1.0f;
            }
        }

        if (p < 0.0f) {
            DrawAlbumArt(media, rect, now, radius, false);
        } else {
            g_layoutDirty = true;
            const float dir = pillArtDir_;

            if (!pillArtPulse_) {
                // Old disc: spins up and is thrown away behind the new one.
                if (pillArtOld_) {
                    const float u = Clamp(p / 0.40f, 0.0f, 1.0f);
                    if (u < 1.0f) {
                        const float up = std::max(u - 0.058f, 0.0f);
                        const float k = u * u * u, kp = up * up * up;
                        DrawArtDisc(pillArtOld_.Get(), rect, radius,
                                    1.0f - 0.26f * k,
                                    dir * 150.0f * k,
                                    dir * 150.0f * (k - kp),
                                    1.0f - SkipSmooth(u / 0.9f));
                    }
                }
                // New disc: drops in big and fast-spinning, springs down, slows to rest.
                if (p > 0.14f) {
                    const float u = Clamp((p - 0.14f) / 0.86f, 0.0f, 1.0f);
                    const float up = std::max(u - 0.027f, 0.0f);
                    const float settle = 1.0f - SkipSmooth((u - 0.8f) / 0.2f);
                    const float scale = 1.0f + 0.30f * std::exp(-5.2f * u) * std::cos(7.5f * u) * settle;
                    const float angle = -dir * 220.0f * std::pow(1.0f - u, 3.0f);
                    const float anglePrev = -dir * 220.0f * std::pow(1.0f - up, 3.0f);
                    DrawArtDisc(fresh, rect, radius, scale, angle, angle - anglePrev,
                                SkipSmooth(u / 0.28f));
                }
                DrawArtLandingFx(rect, radius, (p - 0.32f) / 0.60f, (p - 0.34f) / 0.46f, dir);
            } else {
                // Same cover: press-and-rebound in place.
                auto wob = [](float x) { return std::exp(-5.5f * x) * std::sin(11.0f * x); };
                const float w = wob(p);
                const float wp = wob(std::max(p - 0.04f, 0.0f));
                DrawArtDisc(fresh, rect, radius, 1.0f - 0.20f * w, dir * 18.0f * w,
                            dir * 18.0f * (w - wp), 1.0f);
                DrawArtLandingFx(rect, radius, (p - 0.08f) / 0.62f, (p - 0.12f) / 0.55f, dir);
            }
        }

        if (fresh) {
            pillArtLast_ = artBitmap_;
        } else {
            pillArtLast_.Reset();
        }
    }

    // ── Audio spectrum styles ────────────────────────────────────────────────
    // DrawSpectrum is the single entry point used by the collapsed pill, the
    // expanded player and the Lyrics tab. It owns the track-change detection and
    // hands the animation clock to the selected style via specT_/specDir_.
    float SpecBandRange(const SharedState& state, float from, float to) const {
        // Average of the analyzer bands covering [from, to) in 0..kSpectrumBands.
        int a = std::clamp(static_cast<int>(std::floor(from)), 0, kSpectrumBands - 1);
        int b = std::clamp(static_cast<int>(std::ceil(to)), a + 1, kSpectrumBands);
        float sum = 0.0f;
        for (int i = a; i < b; ++i) sum += state.bands[static_cast<size_t>(i)];
        return sum / static_cast<float>(b - a);
    }

    void DrawSpectrum(const SharedState& state, D2D1_RECT_F rect, const Settings& settings, double now) {
        constexpr double kSpecDur = 1.15;
        const bool recentlyDrawn = specLastDrawn_ >= 0.0 && (now - specLastDrawn_) < 0.25;
        float dt = recentlyDrawn ? static_cast<float>(now - specLastDrawn_) : 0.016f;
        dt = Clamp(dt, 0.001f, 0.05f);
        specLastDrawn_ = now;

        const size_t key = std::hash<std::wstring>{}(state.media.title) * 31u +
                           std::hash<std::wstring>{}(state.media.artist);
        if (!specInit_ || !recentlyDrawn) {
            specInit_ = true;
            specKey_ = key;
            specStart_ = -1.0;
            if (!recentlyDrawn) {
                std::fill(std::begin(specPeak_), std::end(specPeak_), 0.0f);
                std::fill(std::begin(specPeakVel_), std::end(specPeakVel_), 0.0f);
                specBassSlow_ = 0.0f;
                specKick_ = 0.0f;
            }
        } else if (key != specKey_ && !state.media.title.empty()) {
            const bool running = specStart_ >= 0.0 && (now - specStart_) < 0.35;
            specKey_ = key;
            // Title and artist often land a few frames apart: absorb the second one.
            if (!running) {
                specStart_ = now;
                specDir_ = 1.0f;
                if (lastSkipClickAt_ >= 0.0 && (now - lastSkipClickAt_) < 6.0) specDir_ = lastSkipDir_;
                // Led: the old peaks rain down as the scanline reboots the matrix.
                for (float& v : specPeakVel_) v = 0.0f;
                for (int i = 0; i < kSpectrumBands; ++i) specPeak_[i] *= 0.6f;
            }
        }

        specT_ = -1.0f;
        if (specStart_ >= 0.0) {
            const float t = static_cast<float>((now - specStart_) / kSpecDur);
            if (t >= 1.0f) {
                specStart_ = -1.0;
            } else {
                specT_ = t;
                g_layoutDirty = true;
            }
        }

        // Low-end energy drives the orb's pulse and a beat "kick" envelope.
        const float bass = SpecBandRange(state, 0.0f, 4.0f);
        specBassSlow_ += (bass - specBassSlow_) * (1.0f - std::exp(-dt / 0.45f));
        const float beat = std::max(0.0f, bass - specBassSlow_ - 0.04f);
        specKick_ = std::max(specKick_ * std::exp(-dt / 0.18f), Clamp(beat * 3.2f, 0.0f, 1.0f));
        specBass_ += (bass - specBass_) * (1.0f - std::exp(-dt / 0.07f));
        specPhase_ += dt * (1.6f + 5.0f * specBass_ + 8.0f * specKick_);

        switch (settings.spectrumStyle) {
            case SpectrumStyle::Orb:    DrawSpectrumOrb(state, rect); break;
            case SpectrumStyle::Plasma: DrawSpectrumPlasma(state, rect); break;
            case SpectrumStyle::Led:    DrawSpectrumLed(state, rect, dt); break;
            default:                    DrawWaveform(state, rect); break;
        }
    }

    // ── Pulse Orb ────────────────────────────────────────────────────────────
    void DrawSpectrumOrb(const SharedState& state, D2D1_RECT_F rect) {
        const float w = rect.right - rect.left, h = rect.bottom - rect.top;
        const D2D1_POINT_2F c = D2D1::Point2F((rect.left + rect.right) * 0.5f, (rect.top + rect.bottom) * 0.5f);
        const float R = std::min(w, h) * 0.5f + 1.0f;  // outer reach
        const float r0 = R * 0.40f;  // core radius at rest
        // Fewer, thinner spokes on a small orb so they never merge into a solid disc.
        const int kSpokes = R < 14.0f ? 16 : 24;
        const int half = kSpokes / 2;
        constexpr float kTwoPi = 6.28318531f;

        const float t = specT_;
        // Spokes are fixed (bass at the bottom, mirrored left/right) so the shape always
        // reads as a spectrum; only the track-change detonation spins the orb.
        float lenScale = 1.0f, coreScale = 1.0f, ringShrink = 0.0f, spin = 0.0f;
        float burstAlpha = 0.0f, burstR = 0.0f;
        if (t >= 0.0f) {
            if (t < 0.28f) {
                const float u = SkipSmooth(t / 0.28f);
                lenScale = 1.0f - u;
                coreScale = 1.0f - 0.35f * u;
                ringShrink = 0.30f * u;
            } else {
                const float u = Clamp((t - 0.28f) / 0.72f, 0.0f, 1.0f);
                const float spring = 1.0f - std::exp(-6.0f * u) * std::cos(10.0f * u);
                lenScale = spring;
                coreScale = 1.0f + 0.55f * std::exp(-7.0f * u) * std::cos(6.0f * u);
                ringShrink = 0.30f * std::exp(-9.0f * u);
                spin += specDir_ * 4.2f * std::pow(1.0f - u, 3.0f);
                burstR = r0 + (R + 3.0f - r0) * SkipEaseInOut(u / 0.8f);
                burstAlpha = 0.75f * (1.0f - Clamp(u / 0.85f, 0.0f, 1.0f)) * (1.0f - Clamp(u / 0.85f, 0.0f, 1.0f));
            }
        }

        const float baseR = r0 * (1.0f - ringShrink);
        const float bassPulse = 0.18f * specBass_ + 0.22f * specKick_;

        EnsureRoundJoinStyle();
        const float strokeW = Clamp(kTwoPi * (baseR + 1.0f) / static_cast<float>(kSpokes) * 0.62f, 1.0f, R * 0.16f);

        // Thin shell ring just inside the spokes: breathes with the bass (no filled background).
        accentBrush_->SetOpacity(0.25f + 0.35f * specBass_ + 0.25f * specKick_);
        const float shellR = baseR * (0.90f + 0.18f * bassPulse);
        target_->DrawEllipse(D2D1::Ellipse(c, shellR, shellR), accentBrush_.Get(), 0.8f);

        for (int k = 0; k < kSpokes; ++k) {
            const int m = k < half ? k : kSpokes - 1 - k;  // mirrored 0..half-1
            const float lo = static_cast<float>(m) * kSpectrumBands / half;
            float v = SpecBandRange(state, lo, lo + static_cast<float>(kSpectrumBands) / half);
            v = Clamp(v * 1.1f, 0.04f, 1.0f);
            // Each spoke trails the detonation slightly so the burst reads as a wave.
            float ls = lenScale;
            if (t >= 0.28f) {
                const float u = Clamp((t - 0.28f - 0.012f * m) / 0.72f, 0.0f, 1.0f);
                ls = 1.0f - std::exp(-6.0f * u) * std::cos(10.0f * u);
            }
            const float len = (R - baseR - 1.5f) * (0.10f + 0.90f * v) * Clamp(ls, 0.0f, 1.45f);
            // k = 0 and k = kSpokes-1 sit either side of the bottom (bass), highs meet at the top.
            const float a = spin + 1.5707963f + kTwoPi * (static_cast<float>(k) + 0.5f) / kSpokes;
            const float ca = std::cos(a), sa = std::sin(a);
            const float l = std::max(len, 0.6f);
            const D2D1_POINT_2F p0 = D2D1::Point2F(c.x + ca * (baseR + 1.0f), c.y + sa * (baseR + 1.0f));
            const D2D1_POINT_2F p1 = D2D1::Point2F(c.x + ca * (baseR + 1.0f + l), c.y + sa * (baseR + 1.0f + l));
            // Soft glow underlay, then the spoke itself.
            accentBrush_->SetOpacity(0.10f + 0.14f * v);
            target_->DrawLine(p0, p1, accentBrush_.Get(), strokeW * 2.0f, roundJoinStyle_.Get());
            accentBrush_->SetOpacity(0.45f + 0.55f * v);
            target_->DrawLine(p0, p1, accentBrush_.Get(), strokeW, roundJoinStyle_.Get());
        }

        // Core.
        accentBrush_->SetOpacity(0.95f);
        const float coreR = std::max(0.8f, baseR * 0.58f * coreScale * (1.0f + bassPulse));
        target_->FillEllipse(D2D1::Ellipse(c, coreR, coreR), accentBrush_.Get());
        ComPtr<ID2D1SolidColorBrush> hot;
        if (SUCCEEDED(target_->CreateSolidColorBrush(MixColor(material_.accent, D2D1::ColorF(1, 1, 1, 1), 0.65f), &hot)) && hot) {
            hot->SetOpacity(0.55f + 0.35f * specKick_);
            target_->FillEllipse(D2D1::Ellipse(c, coreR * 0.45f, coreR * 0.45f), hot.Get());
        }

        if (burstAlpha > 0.01f) {
            accentBrush_->SetOpacity(burstAlpha);
            target_->DrawEllipse(D2D1::Ellipse(c, burstR, burstR), accentBrush_.Get(), 0.8f + 1.4f * burstAlpha);
        }
        accentBrush_->SetOpacity(1.0f);
    }

    // ── Plasma Thread ────────────────────────────────────────────────────────
    void DrawSpectrumPlasma(const SharedState& state, D2D1_RECT_F rect) {
        constexpr int kPts = 34;
        const float w = rect.right - rect.left, h = rect.bottom - rect.top;
        const float cy = (rect.top + rect.bottom) * 0.5f;
        const float maxA = h * 0.46f;
        const float t = specT_;
        const float dir = specDir_;

        EnsureRoundJoinStyle();
        ComPtr<ID2D1SolidColorBrush> hot;
        target_->CreateSolidColorBrush(MixColor(material_.accent, D2D1::ColorF(1, 1, 1, 1), 0.6f), &hot);

        // Front position (normalised, already mirrored for "previous").
        const float front = t < 0.15f ? -0.4f : -0.4f + 1.9f * SkipEaseInOut((t - 0.15f) / 0.78f);

        for (int strand = 0; strand < 2; ++strand) {
            D2D1_POINT_2F pts[kPts];
            for (int i = 0; i < kPts; ++i) {
                const float xn = static_cast<float>(i) / (kPts - 1);
                const float xd = dir >= 0.0f ? xn : 1.0f - xn;  // distance along the sweep
                // max(): sin(pi) is slightly negative in float and pow(neg, 0.7) is NaN.
                float env = std::pow(std::max(0.0f, std::sin(3.14159265f * xn)), 0.7f);  // pinned at both ends
                float band = SpecBandRange(state, xn * (kSpectrumBands - 1), xn * (kSpectrumBands - 1) + 1.5f);
                band = Clamp(0.10f + 0.95f * band + 0.25f * specKick_, 0.0f, 1.25f);

                float ignite = 1.0f, boost = 0.0f;
                if (t >= 0.0f) {
                    if (t < 0.15f) {
                        ignite = 1.0f - SkipSmooth(t / 0.15f);
                    } else {
                        ignite = SkipSmooth((front - xd) / 0.22f + 0.15f);
                        const float g = (xd - front) / 0.16f;
                        boost = 0.95f * std::exp(-g * g);
                    }
                }
                const float ph = specPhase_ + (strand ? 3.14159265f : 0.0f);
                const float wave = std::sin(xn * (7.0f + 4.0f * band) - ph) * 0.65f +
                                   std::sin(xn * 13.0f + ph * 0.6f) * 0.35f;
                const float A = maxA * env * (band * ignite + boost * env);
                pts[i] = D2D1::Point2F(rect.left + xn * w, cy + wave * A * (strand ? -1.0f : 1.0f));
            }
            ComPtr<ID2D1PathGeometry> path;
            if (FAILED(d2dFactory_->CreatePathGeometry(&path)) || !path) continue;
            ComPtr<ID2D1GeometrySink> sink;
            if (FAILED(path->Open(&sink)) || !sink) continue;
            sink->BeginFigure(pts[0], D2D1_FIGURE_BEGIN_HOLLOW);
            sink->AddLines(pts + 1, kPts - 1);
            sink->EndFigure(D2D1_FIGURE_END_OPEN);
            if (FAILED(sink->Close())) continue;

            // Glow underlay, body, hot core.
            accentBrush_->SetOpacity(strand ? 0.16f : 0.22f);
            target_->DrawGeometry(path.Get(), accentBrush_.Get(), 4.2f, roundJoinStyle_.Get());
            accentBrush_->SetOpacity(strand ? 0.62f : 0.95f);
            target_->DrawGeometry(path.Get(), accentBrush_.Get(), strand ? 1.1f : 1.6f, roundJoinStyle_.Get());
            if (hot && !strand) {
                hot->SetOpacity(0.35f + 0.4f * specKick_);
                target_->DrawGeometry(path.Get(), hot.Get(), 0.6f, roundJoinStyle_.Get());
            }
        }

        // Spark riding the wave front during the re-ignite.
        if (t >= 0.15f && hot) {
            const float xd = Clamp(front, 0.0f, 1.0f);
            const float xn = dir >= 0.0f ? xd : 1.0f - xd;
            const float a = 1.0f - Clamp((t - 0.80f) / 0.2f, 0.0f, 1.0f);
            if (front > -0.1f && front < 1.15f) {
                hot->SetOpacity(0.85f * a);
                target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(rect.left + xn * w, cy), 2.2f, 2.2f), hot.Get());
                accentBrush_->SetOpacity(0.28f * a);
                target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(rect.left + xn * w, cy), 5.5f, 5.5f), accentBrush_.Get());
            }
        }
        accentBrush_->SetOpacity(1.0f);
    }

    // ── Peak Matrix ──────────────────────────────────────────────────────────
    // Stacked LED cells per column with gravity-driven falling peak caps.
    void DrawSpectrumLed(const SharedState& state, D2D1_RECT_F rect, float dt) {
        const float w = rect.right - rect.left, h = rect.bottom - rect.top;
        const float colGap = 1.8f, colW = 2.6f;
        const int cols = std::clamp(static_cast<int>((w + colGap) / (colW + colGap)), 3, 14);
        const float cw = (w - colGap * (cols - 1)) / cols;
        const int rows = std::clamp(static_cast<int>(h / 3.6f), 4, 8);
        const float cellGap = 1.0f;
        const float ch = (h - cellGap * (rows - 1)) / rows;
        const float t = specT_;
        const float dir = specDir_;

        ComPtr<ID2D1SolidColorBrush> hot;
        target_->CreateSolidColorBrush(MixColor(material_.accent, D2D1::ColorF(1, 1, 1, 1), 0.7f), &hot);

        // Scan position in column units, mirrored for "previous".
        const float travel = static_cast<float>(cols) + 4.0f;
        const float scan = t < 0.0f ? -10.0f : -1.5f + travel * SkipEaseInOut(t / 0.82f);

        for (int c = 0; c < cols; ++c) {
            const int slot = dir >= 0.0f ? c : cols - 1 - c;  // order the scan reaches this column
            // Same source as Classic Bars: each column reads the level history, newest on the
            // right, so every column rises and falls with the music (no frequency tilt).
            const size_t wfSize = state.waveform.size();
            const size_t wfOffset = static_cast<size_t>(cols - c) * 3;
            const size_t wfSrc = (state.waveformWrite + wfSize * 2 - wfOffset) % wfSize;
            float v = Clamp(state.waveform[wfSrc], 0.03f, 1.0f);

            // Falling peak cap with gravity; a hit snaps it up.
            float& pk = specPeak_[c];
            float& pv = specPeakVel_[c];
            if (v >= pk) { pk = v; pv = 0.0f; }
            else { pv += 2.4f * dt; pk = std::max(v, pk - pv * dt); }

            float colAlpha = 1.0f, flash = 0.0f;
            if (t >= 0.0f) {
                const float d = scan - static_cast<float>(slot);  // >0: scanline already passed
                if (d < 0.0f) {
                    colAlpha = 0.35f;  // old song, about to be wiped
                } else {
                    flash = Clamp(1.0f - d / 3.2f, 0.0f, 1.0f);  // glowing tail behind the scanline
                    colAlpha = 0.35f + 0.65f * SkipSmooth(d / 1.2f);
                    if (d < 1.6f) { pk = std::min(pk, 0.0f + v); }      // peaks reset as the line passes
                }
            }

            const float x = rect.left + c * (cw + colGap);
            const int lit = static_cast<int>(std::round(v * rows));
            const int cap = std::clamp(static_cast<int>(std::round(pk * rows)) - 1, 0, rows - 1);
            for (int r = 0; r < rows; ++r) {
                const float yb = rect.bottom - r * (ch + cellGap);
                D2D1_RECT_F cell = D2D1::RectF(x, yb - ch, x + cw, yb);
                const float rr = std::min(cw, ch) * 0.35f;
                const float topness = rows > 1 ? static_cast<float>(r) / (rows - 1) : 0.0f;
                if (flash > 0.0f) {
                    // Whole column ignites, fading from the bottom up as the tail dies.
                    ID2D1SolidColorBrush* b = (hot && flash > 0.7f && r >= rows / 2) ? hot.Get() : accentBrush_.Get();
                    b->SetOpacity(Clamp(0.25f + 0.75f * flash, 0.0f, 1.0f) * (0.6f + 0.4f * (1.0f - topness)));
                    target_->FillRoundedRectangle(D2D1::RoundedRect(cell, rr, rr), b);
                } else if (r < lit) {
                    accentBrush_->SetOpacity((0.50f + 0.45f * topness) * colAlpha);
                    target_->FillRoundedRectangle(D2D1::RoundedRect(cell, rr, rr), accentBrush_.Get());
                } else if (r == cap && cap >= lit && pk > 0.05f && hot) {
                    hot->SetOpacity(0.9f * colAlpha);
                    target_->FillRoundedRectangle(D2D1::RoundedRect(cell, rr, rr), hot.Get());
                } else {
                    accentBrush_->SetOpacity(0.09f * colAlpha);
                    target_->FillRoundedRectangle(D2D1::RoundedRect(cell, rr, rr), accentBrush_.Get());
                }
            }
        }
        accentBrush_->SetOpacity(1.0f);
    }

    // ── Brightness banner (shares the Volume banner's look) ──────────────────
    void DrawLevelBanner(D2D1_RECT_F rect, const wchar_t* glyph, const std::wstring& label,
                         const wchar_t* value, float pct, bool drained) {
        if (rect.bottom - rect.top < 24.0f || rect.right - rect.left < 140.0f) return;
        const float cy = (rect.top + rect.bottom) * 0.5f;
        const float badgeSz = (rect.bottom - rect.top) - 16.0f;
        D2D1_RECT_F badge = D2D1::RectF(rect.left + 14, cy - badgeSz * 0.5f,
                                        rect.left + 14 + badgeSz, cy + badgeSz * 0.5f);
        const float br = badgeSz * 0.35f;

        target_->FillRoundedRectangle(D2D1::RoundedRect(badge, br, br), raisedStrongBrush_.Get());

        textBrush_->SetOpacity(0.95f);

        if (iconFormat_) {
            iconFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            iconFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);

            target_->DrawTextW(glyph, static_cast<UINT32>(wcslen(glyph)), iconFormat_.Get(), badge,
                               textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);

            iconFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            iconFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
        }

        const float tx = badge.right + 14;
        D2D1_RECT_F labelRect = D2D1::RectF(tx, cy - 13.0f, rect.right - 58, cy + 3.0f);
        mutedBrush_->SetOpacity(0.50f);
        target_->DrawTextW(label.c_str(), static_cast<UINT32>(label.size()),
                           smallTextFormat_.Get(), labelRect, mutedBrush_.Get(),
                           D2D1_DRAW_TEXT_OPTIONS_CLIP);

        D2D1_RECT_F valueRect = D2D1::RectF(rect.right - 58, cy - 13.0f, rect.right - 14, cy + 3.0f);
        target_->DrawTextW(value, static_cast<UINT32>(wcslen(value)), smallTextFormat_.Get(),
                           valueRect, textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        textBrush_->SetOpacity(0.90f);

        D2D1_RECT_F track = D2D1::RectF(tx, cy + 7.0f, rect.right - 14, cy + 12.0f);
        if (drained) {
            ComPtr<ID2D1SolidColorBrush> trackBrush;
            if (SUCCEEDED(target_->CreateSolidColorBrush(material_.raisedStrong, &trackBrush)) && trackBrush) {
                target_->FillRoundedRectangle(D2D1::RoundedRect(track, 2.5f, 2.5f), trackBrush.Get());
            }
            D2D1_RECT_F fill = D2D1::RectF(track.left, track.top,
                                           track.left + (track.right - track.left) * pct,
                                           track.bottom);
            ComPtr<ID2D1SolidColorBrush> dim;
            if (SUCCEEDED(target_->CreateSolidColorBrush(
                    WithAlpha(material_.textSecondary, 0.35f), &dim)) && dim) {
                target_->FillRoundedRectangle(D2D1::RoundedRect(fill, 2.5f, 2.5f), dim.Get());
            }
        } else {
            DrawAccentTrack(track, pct, 2.5f);
        }
        accentBrush_->SetOpacity(1.0f);
        mutedBrush_->SetOpacity(0.58f);
    }

    void DrawBrightness(const SharedState& state, D2D1_RECT_F rect) {
        wchar_t value[32] = {};
        swprintf_s(value, L"%d%%", state.brightness.percent);
        DrawLevelBanner(rect, L"\uE706", L"Яркость", value,
                        Clamp(state.brightness.percent / 100.0f, 0.0f, 1.0f), false);
    }

    void DrawAlbumArt(const MediaSnapshot& media, D2D1_RECT_F rect, double now, float radius = 9.0f, bool drawBadge = true) {
        ComPtr<ID2D1Geometry> mask = GetShapeGeometry(rect, radius, false);
        ID2D1Layer* layer = AcquireLayer();
        const bool roundedClip = mask && layer;
        if (roundedClip) {
            target_->PushLayer(D2D1::LayerParameters(rect, mask.Get()), layer);
        } else {
            target_->PushAxisAlignedClip(rect, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        }

        if (media.art) EnsureArtBitmap(media);
        if (media.art && artBitmap_) {
            D2D1_RECT_F dst = D2D1::RectF(rect.left, rect.top, rect.right, rect.bottom);
            const D2D1_RECT_F src = ComputeCoverSourceRect(artBitmap_.Get(), dst);
            target_->DrawBitmap(artBitmap_.Get(), dst, 1.0f,
                                D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, &src);
        } else {
            accentBrush_->SetOpacity(0.24f);
            target_->FillRoundedRectangle(D2D1::RoundedRect(rect, radius, radius), accentBrush_.Get());
            accentBrush_->SetOpacity(1.0f);
            if (ShowBrandPlaceholder(media.artPending, false) && media.sourceIcon) {
                D2D1_RECT_F iconRect = D2D1::RectF(rect.left + 11, rect.top + 11,
                                                  rect.right - 11, rect.bottom - 11);
                DrawBitmapPixels(*media.sourceIcon, iconRect, mediaSourceIconBitmap_,
                                 mediaSourceIconGeneration_, 0.95f);
            } else if(ShowBrandPlaceholder(media.artPending,false)) {
                target_->DrawTextW(media.sourceBadge.empty() ? L"\u25b6" : media.sourceBadge.c_str(),
                                   static_cast<UINT32>(media.sourceBadge.empty() ? 1 : media.sourceBadge.size()),
                                   textFormat_.Get(), rect, textBrush_.Get());
            }
        }

        if (drawBadge && media.art && artBitmap_ && media.sourceIcon && artBadgeAlpha_ > 0.01f) {
            D2D1_RECT_F badge = D2D1::RectF(rect.right - 24, rect.bottom - 22,
                                           rect.right - 3, rect.bottom - 3);
            DrawCircularBitmapPixels(*media.sourceIcon,
                                     D2D1::Point2F((badge.left + badge.right) * 0.5f,
                                                   (badge.top + badge.bottom) * 0.5f),
                                     9.5f, mediaSourceIconBitmap_,
                                     mediaSourceIconGeneration_, 0.98f * artBadgeAlpha_);
        }

        if (roundedClip) {
            target_->PopLayer();
        } else {
            target_->PopAxisAlignedClip();
        }
    }

    void DrawBitmapPixels(const BitmapPixels& pixels, D2D1_RECT_F rect,
                          ComPtr<ID2D1Bitmap>& cache, uint64_t& cachedGeneration,
                          float opacity = 1.0f) {
        if (pixels.bgra.empty()) {
            return;
        }

        if (cachedGeneration != pixels.generation || !cache) {
            D2D1_BITMAP_PROPERTIES props = D2D1::BitmapProperties(
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
            target_->CreateBitmap(D2D1::SizeU(pixels.width, pixels.height),
                                  pixels.bgra.data(), pixels.width * 4,
                                  &props, &cache);
            cachedGeneration = pixels.generation;
        }

        if (cache) {
            target_->DrawBitmap(cache.Get(), rect, opacity, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        }
    }

    // Draws a bitmap filling a rounded-rect badge with a small inset for polish.
    void DrawRoundedBitmapPixels(const BitmapPixels& pixels, D2D1_RECT_F badge,
                                 float cornerRadius,
                                 ComPtr<ID2D1Bitmap>& cache, uint64_t& cachedGeneration,
                                 float opacity = 1.0f) {
        if (pixels.bgra.empty()) return;

        // 2px inset so the icon has clean edges inside the badge.
        const float pad = 2.0f;
        D2D1_RECT_F iconRect = D2D1::RectF(badge.left + pad, badge.top + pad,
                                           badge.right - pad, badge.bottom - pad);
        const float innerR = std::max(0.0f, cornerRadius - pad);

        auto mask = GetShapeGeometry(iconRect, innerR, false);
        ID2D1Layer* layer = AcquireLayer();

        if (mask && layer) {
            target_->PushLayer(
                D2D1::LayerParameters(iconRect, mask.Get(), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE),
                layer);
            DrawBitmapPixels(pixels, iconRect, cache, cachedGeneration, opacity);
            target_->PopLayer();
        } else {
            DrawBitmapPixels(pixels, iconRect, cache, cachedGeneration, opacity);
        }
    }

    // Like DrawRoundedBitmapPixels, but center-crops (cover-fit) instead of
    // stretching, so a non-square clipboard image isn't squashed into the
    // square badge.
    void DrawCoverFitBitmapPixels(const BitmapPixels& pixels, D2D1_RECT_F badge,
                                  float cornerRadius,
                                  ComPtr<ID2D1Bitmap>& cache, uint64_t& cachedGeneration,
                                  float opacity = 1.0f) {
        if (pixels.bgra.empty() || !pixels.width || !pixels.height) return;

        const float pad = 2.0f;
        D2D1_RECT_F iconRect = D2D1::RectF(badge.left + pad, badge.top + pad,
                                           badge.right - pad, badge.bottom - pad);
        const float innerR = std::max(0.0f, cornerRadius - pad);
        const float boxW = iconRect.right - iconRect.left;
        const float boxH = iconRect.bottom - iconRect.top;
        if (boxW <= 0.0f || boxH <= 0.0f) return;

        const float srcAspect = static_cast<float>(pixels.width) / static_cast<float>(pixels.height);
        const float boxAspect = boxW / boxH;
        float drawW = boxW;
        float drawH = boxH;
        if (srcAspect > boxAspect) {
            drawH = boxH;
            drawW = boxH * srcAspect;
        } else {
            drawW = boxW;
            drawH = boxW / srcAspect;
        }
        const float cx = (iconRect.left + iconRect.right) * 0.5f;
        const float cy = (iconRect.top + iconRect.bottom) * 0.5f;
        D2D1_RECT_F drawRect = D2D1::RectF(cx - drawW * 0.5f, cy - drawH * 0.5f,
                                           cx + drawW * 0.5f, cy + drawH * 0.5f);

        auto mask = GetShapeGeometry(iconRect, innerR, false);
        ID2D1Layer* layer = AcquireLayer();

        if (mask && layer) {
            target_->PushLayer(
                D2D1::LayerParameters(iconRect, mask.Get(), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE),
                layer);
            DrawBitmapPixels(pixels, drawRect, cache, cachedGeneration, opacity);
            target_->PopLayer();
        } else {
            DrawBitmapPixels(pixels, drawRect, cache, cachedGeneration, opacity);
        }
    }

    void DrawCircularBitmapPixels(const BitmapPixels& pixels, D2D1_POINT_2F center, float radius,
                                  ComPtr<ID2D1Bitmap>& cache, uint64_t& cachedGeneration,
                                  float opacity = 1.0f) {
        if (pixels.bgra.empty()) {
            return;
        }

        D2D1_RECT_F rect = D2D1::RectF(center.x - radius, center.y - radius,
                                      center.x + radius, center.y + radius);
        ComPtr<ID2D1EllipseGeometry> ellipse;
        d2dFactory_->CreateEllipseGeometry(D2D1::Ellipse(center, radius, radius), &ellipse);
        ID2D1Layer* layer = AcquireLayer();

        if (ellipse && layer) {
            target_->PushLayer(D2D1::LayerParameters(
                                  rect, ellipse.Get(), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE),
                              layer);
            DrawBitmapPixels(pixels, rect, cache, cachedGeneration, opacity);
            target_->PopLayer();
        } else {
            DrawBitmapPixels(pixels, rect, cache, cachedGeneration, opacity);
        }

        ComPtr<ID2D1SolidColorBrush> border;
        target_->CreateSolidColorBrush(material_.hairline, &border);
        if (border) {
            target_->DrawEllipse(D2D1::Ellipse(center, radius, radius), border.Get(), 1.0f);
        }
    }

    void DrawMarqueeText(const std::wstring& text, D2D1_RECT_F rect, IDWriteTextFormat* format,
                         ID2D1Brush* brush, double now, float speed, MarqueeLayoutCache& cache) {
        if (!format || !brush || text.empty()) {
            return;
        }

        const float wrapHeight = rect.bottom - rect.top;
        // Only rebuild the layout when text/format/height actually changed.
        // Scroll offset is applied via the translated draw origin below, so
        // it never invalidates the cache — this is what lets the marquee
        // scroll every frame without calling CreateTextLayout every frame.
        if (cache.text != text || cache.format != format ||
            std::fabs(cache.wrapWidth - wrapHeight) > 0.01f || !cache.layout) {
            cache.layout.Reset();
            dwriteFactory_->CreateTextLayout(text.c_str(), static_cast<UINT32>(text.size()),
                                             format, 2000.0f, wrapHeight, &cache.layout);
            cache.text = text;
            cache.format = format;
            cache.wrapWidth = wrapHeight;
            cache.metrics = {};
            if (cache.layout) {
                cache.layout->GetMetrics(&cache.metrics);
            }
        }

        if (!cache.layout) {
            return;
        }

        const float available = rect.right - rect.left;

        D2D1_RECT_F clipRect = rect;
        clipRect.top -= 10.0f;
        clipRect.bottom += 10.0f;
        target_->PushAxisAlignedClip(clipRect, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);

        if (cache.metrics.widthIncludingTrailingWhitespace <= available) {
            target_->DrawTextLayout(D2D1::Point2F(rect.left, rect.top), cache.layout.Get(), brush,
                                    D2D1_DRAW_TEXT_OPTIONS_NONE);
        } else {
            const float cycle = cache.metrics.widthIncludingTrailingWhitespace + 38.0f;
            const float offset = std::fmod(static_cast<float>(now) * speed, cycle);
            target_->DrawTextLayout(D2D1::Point2F(rect.left - offset, rect.top), cache.layout.Get(),
                                    brush, D2D1_DRAW_TEXT_OPTIONS_NONE);
            target_->DrawTextLayout(D2D1::Point2F(rect.left - offset + cycle, rect.top),
                                    cache.layout.Get(), brush, D2D1_DRAW_TEXT_OPTIONS_NONE);
        }
        target_->PopAxisAlignedClip();
    }

    void DrawWaveform(const SharedState& state, D2D1_RECT_F rect) {
        const float gap = 2.5f;
        const float minBarWidth = 2.0f;
        const float availableW = rect.right - rect.left;
        size_t count = std::max<size_t>(1, static_cast<size_t>((availableW + gap) / (minBarWidth + gap)));
        count = std::min<size_t>(count, 32);

        const float barWidth = (availableW - gap * (count - 1)) / count;
        const float centerY = (rect.top + rect.bottom) * 0.5f;
        const float maxH = (rect.bottom - rect.top) * 0.86f;

        // Use a step size of 4 samples (approx 40ms) so bars aren't identical
        const size_t step = 4;

        const float t = specT_;
        for (size_t i = 0; i < count; ++i) {
            const size_t offset = (count - i) * step;
            const size_t source = (state.waveformWrite + state.waveform.size() - offset) %
                                  state.waveform.size();
            const float amp = Clamp(state.waveform[source], 0.03f, 1.0f);
            float h = std::max(3.0f, amp * maxH);
            float glow = 0.0f;

            // Track change: domino ripple. Each bar collapses to a dot, then springs
            // back up with overshoot; the ripple runs with the skip direction.
            if (t >= 0.0f && count > 1) {
                float f = static_cast<float>(i) / static_cast<float>(count - 1);
                if (specDir_ < 0.0f) f = 1.0f - f;
                const float u = (t - 0.34f * f) / 0.66f;
                float scale = 1.0f;
                if (u < 0.0f) {
                    scale = 1.0f;
                } else if (u < 0.22f) {
                    scale = 1.0f - SkipSmooth(u / 0.22f);
                } else {
                    const float v = Clamp((u - 0.22f) / 0.78f, 0.0f, 1.0f);
                    scale = 1.0f - std::exp(-5.5f * v) * std::cos(9.5f * v);
                    glow = std::exp(-6.0f * v);
                }
                h = std::max(2.0f, h * Clamp(scale, 0.0f, 1.5f));
            }

            const float x = rect.left + i * (barWidth + gap);
            D2D1_RECT_F bar = D2D1::RectF(x, centerY - h * 0.5f, x + barWidth, centerY + h * 0.5f);
            accentBrush_->SetOpacity(Clamp(0.45f + 0.5f * amp + 0.35f * glow, 0.0f, 1.0f));
            target_->FillRoundedRectangle(D2D1::RoundedRect(bar, barWidth * 0.5f, barWidth * 0.5f),
                                         accentBrush_.Get());
        }
        accentBrush_->SetOpacity(1.0f);
    }


    void DrawVolume(const SharedState& state, D2D1_RECT_F r, float scale) {
        if (r.bottom-r.top < 40.f || r.right-r.left < 189.f) return;
        const bool enabled = static_cast<bool>(g_endpointVolume);
        const bool muted = state.volume.muted;
        const float cx=r.left+26.f, cy=(r.top+r.bottom)*.5f;
        const float x1=r.left+49.f, x2=r.right-19.f, y=cy+9.f;
        DrawVolumeSpeaker(cx,cy,enabled,muted);
        LiteText(L"Громкость",D2D1::RectF(x1,cy-17.f,x2-63.f,cy+1.f),!enabled,true);
        const auto value= !enabled ? std::wstring(L"Нет выхода") :
            muted ? std::wstring(L"Без звука") : std::to_wstring(state.volume.percent)+L"%";
        LiteText(value,D2D1::RectF(x2-73.f,cy-17.f,x2,cy+1.f),!enabled||muted,true,DWRITE_TEXT_ALIGNMENT_TRAILING);
        DrawVolumeRail(x1,x2,y,state.volume.displayPercent/100.f,enabled,muted);
        if (enabled) {
            g_volumePopupMute=PlayerHitInClient(r,cx,cy,14.f,scale);
            const auto start=PlayerHitInClient(r,x1,y,10.f,scale);
            const auto end=PlayerHitInClient(r,x2,y,10.f,scale);
            g_volumePopupRail={start.x,end.x,start.y,start.r};
        }
    }
    void DrawTimer(const SharedState& state, D2D1_RECT_F rect) {
        if(rect.bottom-rect.top<24.f||rect.right-rect.left<80.f)return;
        const auto& timer=state.timer;
        const int remaining=timer.SecondsLeft(NowSeconds());
        const float frac=timer.justFinished?1.f:Clamp(1.f-remaining/static_cast<float>(std::max(1,timer.totalSeconds)),0.f,1.f);
        const float x=rect.left,y=rect.top,cy=(rect.top+rect.bottom)*.5f;
        DrawLiteIcon(timer.justFinished?L'\uE73E':L'\uE916',D2D1::RectF(x+10,cy-11,x+30,cy+9),true,false,true);
        wchar_t value[18]{};
        if(timer.justFinished)wcscpy_s(value,L"Готово");
        else swprintf_s(value,L"%d:%02d",remaining/60,remaining%60);
        LiteText(value,D2D1::RectF(x+34,y+1,rect.right-10,rect.bottom-6),false,false,DWRITE_TEXT_ALIGNMENT_CENTER);
        DrawAccentTrack(D2D1::RectF(x+34,rect.bottom-9,rect.right-13,rect.bottom-6),frac,1.5f);
    }

    void DrawCapsLock(const SharedState& state, D2D1_RECT_F rect) {
        if (rect.bottom - rect.top < 24.0f || rect.right - rect.left < 110.0f) return;
        const float cy = (rect.top + rect.bottom) * 0.5f;
        const float badgeSz = (rect.bottom - rect.top) - 16.0f;
        D2D1_RECT_F badge = D2D1::RectF(rect.left + 14, cy - badgeSz * 0.5f,
                                        rect.left + 14 + badgeSz, cy + badgeSz * 0.5f);
        const float br = badgeSz * 0.35f;

        ComPtr<ID2D1SolidColorBrush> badgeBg;
        target_->CreateSolidColorBrush(material_.raisedStrong, &badgeBg);
        target_->FillRoundedRectangle(D2D1::RoundedRect(badge, br, br), badgeBg.Get());

        const wchar_t* glyph = nullptr;
        std::wstring label;
        bool isOn = false;

        if (state.capsLock.isNumEvent) {
            glyph = L"1";
            label = L"Num Lock";
            isOn = state.capsLock.numOn;
        } else {
            glyph = L"A";
            label = L"Caps Lock";
            isOn = state.capsLock.capsOn;
        }

        // Draw central bold keycap glyph, vertically and horizontally centered
        textBrush_->SetOpacity(0.95f);
        target_->DrawTextW(glyph, static_cast<UINT32>(wcslen(glyph)), clockFormat_.Get(), badge,
                           textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);

        // Draw physical glowing status LED inside the keycap at top-right with padding
        ComPtr<ID2D1SolidColorBrush> ledBrush;
        D2D1_COLOR_F ledColor = isOn
            ? D2D1::ColorF(0.19f, 0.83f, 0.38f, 1.0f)   // Green glowing LED for ON
            : D2D1::ColorF(1.0f,  1.0f,  1.0f,  0.22f);  // Dim white for OFF
        target_->CreateSolidColorBrush(ledColor, &ledBrush);

        const float ledR = 2.2f;
        D2D1_POINT_2F ledCenter = D2D1::Point2F(badge.right - 5.5f, badge.top + 5.5f);
        target_->FillEllipse(D2D1::Ellipse(ledCenter, ledR, ledR), ledBrush.Get());

        // Draw label text ("Caps Lock" / "Num Lock") - increased font size and vertically centered
        const float tx = badge.right + 14.0f;
        D2D1_RECT_F labelRect = D2D1::RectF(tx, cy - 9.0f, rect.right - 46.0f, cy + 11.0f);
        textBrush_->SetOpacity(0.95f);
        target_->DrawTextW(label.c_str(), static_cast<UINT32>(label.size()),
                           textFormat_.Get(), labelRect, textBrush_.Get(),
                           D2D1_DRAW_TEXT_OPTIONS_CLIP);

        // Draw status string (ON/OFF) - increased font size and vertically centered
        std::wstring status = isOn ? L"Вкл" : L"Выкл";
        D2D1_RECT_F statusRect = D2D1::RectF(rect.right - 44.0f, cy - 9.0f, rect.right - 14.0f, cy + 11.0f);
        if (isOn) {
            textBrush_->SetOpacity(0.95f);
            target_->DrawTextW(status.c_str(), static_cast<UINT32>(status.size()), textFormat_.Get(),
                               statusRect, textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        } else {
            mutedBrush_->SetOpacity(0.75f);
            target_->DrawTextW(status.c_str(), static_cast<UINT32>(status.size()), textFormat_.Get(),
                               statusRect, mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }
    }

    void DrawDevice(const SharedState& state, D2D1_RECT_F rect) {
        if (rect.bottom - rect.top < 24.0f || rect.right - rect.left < 100.0f) return;
        const float cy = (rect.top + rect.bottom) * 0.5f;
        const bool connected = (state.device.eventType == DeviceEventType::Connected);

        // Badge circle with colored dot
        const float badgeSz = (rect.bottom - rect.top) - 16.0f;
        D2D1_RECT_F badge = D2D1::RectF(rect.left + 14, cy - badgeSz * 0.5f,
                                        rect.left + 14 + badgeSz, cy + badgeSz * 0.5f);
        const float br = badgeSz * 0.35f;

        ComPtr<ID2D1SolidColorBrush> badgeBg;
        target_->CreateSolidColorBrush(material_.raisedStrong, &badgeBg);
        target_->FillRoundedRectangle(D2D1::RoundedRect(badge, br, br), badgeBg.Get());

        const wchar_t* glyph = usingFluentIcons_ ? L"\uECF0" : L"\uE88E";
        textBrush_->SetOpacity(0.95f);
        if (iconFormat_) {
            iconFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            iconFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            target_->DrawTextW(glyph, static_cast<UINT32>(wcslen(glyph)), iconFormat_.Get(), badge,
                               textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
            iconFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            iconFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
        }
        textBrush_->SetOpacity(0.90f);

        ComPtr<ID2D1SolidColorBrush> dotBrush;
        D2D1_COLOR_F dotColor = connected
            ? D2D1::ColorF(0.19f, 0.83f, 0.38f, 1.0f)
            : D2D1::ColorF(1.0f,  0.27f, 0.22f, 1.0f);
        target_->CreateSolidColorBrush(dotColor, &dotBrush);

        D2D1_POINT_2F dotCenter = D2D1::Point2F(badge.right - 4.5f, badge.bottom - 4.5f);
        target_->FillEllipse(D2D1::Ellipse(dotCenter, 4.5f, 4.5f), dotBrush.Get());

        const float tx = badge.right + 14.0f;
        mutedBrush_->SetOpacity(0.50f);
        std::wstring label = connected ? L"Устройство подключено" : L"Устройство отключено";
        D2D1_RECT_F labelRect = D2D1::RectF(tx, cy - 16.0f, rect.right - 14.0f, cy - 1.0f);
        target_->DrawTextW(label.c_str(), static_cast<UINT32>(label.size()),
                           smallTextFormat_.Get(), labelRect, mutedBrush_.Get(),
                           D2D1_DRAW_TEXT_OPTIONS_CLIP);

        textBrush_->SetOpacity(0.95f);
        const std::wstring& name = state.device.deviceName.empty()
            ? (state.device.isBluetoothLike ? std::wstring(L"Bluetooth") : std::wstring(L"USB-устройство"))
            : state.device.deviceName;
        D2D1_RECT_F nameRect = D2D1::RectF(tx, cy - 1.0f, rect.right - 14.0f, cy + 16.0f);
        target_->DrawTextW(name.c_str(), static_cast<UINT32>(name.size()),
                           textFormat_.Get(), nameRect, textBrush_.Get(),
                           D2D1_DRAW_TEXT_OPTIONS_CLIP);
        textBrush_->SetOpacity(0.90f);

        mutedBrush_->SetOpacity(0.58f);
    }

    // "Microphone  On / Off" pill, laid out like Do Not Disturb's.
    void DrawMicMute(const SharedState& state, D2D1_RECT_F rect) {
        if (rect.bottom - rect.top < 24.0f || rect.right - rect.left < 110.0f) return;
        const float cy = (rect.top + rect.bottom) * 0.5f;
        const float badgeSz = (rect.bottom - rect.top) - 16.0f;
        D2D1_RECT_F badge = D2D1::RectF(rect.left + 14.0f, cy - badgeSz * 0.5f,
                                        rect.left + 14.0f + badgeSz, cy + badgeSz * 0.5f);
        const float br = badgeSz * 0.35f;

        const bool missing = state.micMute.missing;
        const bool muted = state.micMute.muted && !missing;

        ComPtr<ID2D1SolidColorBrush> badgeBg;
        target_->CreateSolidColorBrush(material_.raisedStrong, &badgeBg);
        target_->FillRoundedRectangle(D2D1::RoundedRect(badge, br, br), badgeBg.Get());

        // Segoe MDL2 / Fluent: E720 Microphone, EC54 MicOff.
        const wchar_t* glyph = muted ? L"\uEC54" : L"\uE720";
        if (iconFormat_) {
            ComPtr<ID2D1SolidColorBrush> glyphBrush;
            if (muted) {
                target_->CreateSolidColorBrush(MicMutedColor(), &glyphBrush);
            }
            ID2D1SolidColorBrush* brush = glyphBrush ? glyphBrush.Get() : textBrush_.Get();
            textBrush_->SetOpacity(0.95f);
            iconFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            iconFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            target_->DrawTextW(glyph, static_cast<UINT32>(wcslen(glyph)), iconFormat_.Get(), badge,
                               brush, D2D1_DRAW_TEXT_OPTIONS_CLIP);
            iconFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            iconFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
        }

        const float tx = badge.right + 14.0f;
        textBrush_->SetOpacity(0.95f);
        if (missing) {
            D2D1_RECT_F labelRect = D2D1::RectF(tx, cy - 9.0f, rect.right - 14.0f, cy + 11.0f);
            std::wstring label = L"Микрофон не найден";
            target_->DrawTextW(label.c_str(), static_cast<UINT32>(label.size()),
                               textFormat_.Get(), labelRect, textBrush_.Get(),
                               D2D1_DRAW_TEXT_OPTIONS_CLIP);
        } else {
            D2D1_RECT_F labelRect = D2D1::RectF(tx, cy - 9.0f, rect.right - 46.0f, cy + 11.0f);
            std::wstring label = L"Микрофон";
            target_->DrawTextW(label.c_str(), static_cast<UINT32>(label.size()),
                               textFormat_.Get(), labelRect, textBrush_.Get(),
                               D2D1_DRAW_TEXT_OPTIONS_CLIP);

            std::wstring status = muted ? L"Выкл" : L"Вкл";
            D2D1_RECT_F statusRect = D2D1::RectF(rect.right - 44.0f, cy - 9.0f, rect.right - 14.0f, cy + 11.0f);
            if (muted) {
                ComPtr<ID2D1SolidColorBrush> redBrush;
                target_->CreateSolidColorBrush(MicMutedColor(), &redBrush);
                target_->DrawTextW(status.c_str(), static_cast<UINT32>(status.size()), textFormat_.Get(),
                                   statusRect, redBrush ? redBrush.Get() : textBrush_.Get(),
                                   D2D1_DRAW_TEXT_OPTIONS_CLIP);
            } else {
                target_->DrawTextW(status.c_str(), static_cast<UINT32>(status.size()), textFormat_.Get(),
                                   statusRect, textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
            }
        }

        mutedBrush_->SetOpacity(0.58f);
        textBrush_->SetOpacity(0.90f);
    }

    void DrawBluetoothCategoryIcon(D2D1_RECT_F badge, BluetoothDeviceCategory category) {
        const wchar_t* glyph = L"\uE702";
        switch (category) {
            case BluetoothDeviceCategory::Headphones:
                glyph = L"\uE7F6";
                break;
            case BluetoothDeviceCategory::Speaker:
                glyph = L"\uE7F5";
                break;
            case BluetoothDeviceCategory::Mouse:
                glyph = L"\uE962";
                break;
            case BluetoothDeviceCategory::Keyboard:
                glyph = L"\uE92E";
                break;
            case BluetoothDeviceCategory::Phone:
                glyph = L"\uE8EA";
                break;
            case BluetoothDeviceCategory::Generic:
            default:
                glyph = L"\uE702";
                break;
        }

        textBrush_->SetOpacity(0.95f);
        if (iconFormat_) {
            iconFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            iconFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            target_->DrawTextW(glyph, static_cast<UINT32>(wcslen(glyph)), iconFormat_.Get(), badge,
                               textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
            iconFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            iconFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
        }
        textBrush_->SetOpacity(0.90f);
    }


    void DrawBattery(const SharedState& state, D2D1_RECT_F rect) {
        if (rect.bottom - rect.top < 24.0f || rect.right - rect.left < 140.0f) return;
        const float cy = (rect.top + rect.bottom) * 0.5f;
        const float badgeSz = (rect.bottom - rect.top) - 16.0f;
        D2D1_RECT_F badge = D2D1::RectF(rect.left + 14, cy - badgeSz * 0.5f,
                                        rect.left + 14 + badgeSz, cy + badgeSz * 0.5f);
        const float br = badgeSz * 0.35f;

        ComPtr<ID2D1SolidColorBrush> badgeBg;
        target_->CreateSolidColorBrush(material_.raisedStrong, &badgeBg);
        target_->FillRoundedRectangle(D2D1::RoundedRect(badge, br, br), badgeBg.Get());

        // Draw battery vector icon
        const float bx = badge.left + badgeSz * 0.25f;
        const float by = cy - badgeSz * 0.22f;
        const float bw = badgeSz * 0.45f;
        const float bh = badgeSz * 0.44f;
        D2D1_RECT_F batRect = D2D1::RectF(bx, by, bx + bw, by + bh);

        ComPtr<ID2D1SolidColorBrush> batBorder;
        target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.85f), &batBorder);
        target_->DrawRoundedRectangle(D2D1::RoundedRect(batRect, 2, 2), batBorder.Get(), 1.5f);

        // Battery Terminal (Nub)
        D2D1_RECT_F nubRect = D2D1::RectF(batRect.right, cy - 3, batRect.right + 2.5f, cy + 3);
        target_->FillRectangle(nubRect, batBorder.Get());

        // Battery Fill
        const float pct = Clamp(state.battery.percent / 100.0f, 0.0f, 1.0f);
        D2D1_RECT_F fillRect = D2D1::RectF(batRect.left + 2, batRect.top + 2,
                                           batRect.left + 2 + (bw - 4) * pct, batRect.bottom - 2);

        ComPtr<ID2D1SolidColorBrush> batFill;
        if (state.battery.low) {
            target_->CreateSolidColorBrush(D2D1::ColorF(1.0f, 0.23f, 0.18f, 1.0f), &batFill); // Red
        } else if (state.battery.charging) {
            target_->CreateSolidColorBrush(D2D1::ColorF(0.19f, 0.83f, 0.38f, 1.0f), &batFill); // Green
        } else {
            target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.95f), &batFill); // White
        }
        target_->FillRoundedRectangle(D2D1::RoundedRect(fillRect, 1, 1), batFill.Get());

        // Text Labels
        const float tx = badge.right + 14;
        D2D1_RECT_F labelRect = D2D1::RectF(tx, cy - 16.0f, rect.right - 14.0f, cy - 1.0f);
        mutedBrush_->SetOpacity(0.50f);
        std::wstring label = state.battery.charging ? L"Питание подключено" : L"Аккумулятор";
        target_->DrawTextW(label.c_str(), static_cast<UINT32>(label.size()),
                           smallTextFormat_.Get(), labelRect, mutedBrush_.Get(),
                           D2D1_DRAW_TEXT_OPTIONS_CLIP);

        wchar_t value[128] = {};
        if (state.battery.secondsRemaining != BATTERY_LIFE_UNKNOWN && !state.battery.charging) {
            const DWORD minutes = state.battery.secondsRemaining / 60;
            swprintf_s(value, ARRAYSIZE(value), L"%d%% \u2022 %lu ч %02lu мин",
                       state.battery.percent, minutes / 60, minutes % 60);
        } else {
            swprintf_s(value, ARRAYSIZE(value), L"%d%%", state.battery.percent);
        }

        D2D1_RECT_F valueRect = D2D1::RectF(tx, cy - 1.0f, rect.right - 14.0f, cy + 16.0f);
        textBrush_->SetOpacity(0.95f);
        target_->DrawTextW(value, static_cast<UINT32>(wcslen(value)), textFormat_.Get(),
                           valueRect, textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        textBrush_->SetOpacity(0.90f);
    }

    bool recreateTarget_ = false;

    HWND hwnd_ = nullptr;
    HDC memDc_ = nullptr;
    HBITMAP dib_ = nullptr;
    HBITMAP oldBitmap_ = nullptr;
    int bitmapWidth_ = 0;     // logical size of the frame being drawn
    int bitmapHeight_ = 0;
    int bitmapCapW_ = 0;      // allocated size of the DIB (>= logical size)
    int bitmapCapH_ = 0;

    // Fixed-stage bookkeeping (see Render)
    POINT lastOrigin_ = {0, 0};
    RECT lastBounds_ = {0, 0, 0, 0};
    BYTE lastAlpha_ = 0;
    bool stageValid_ = false;
    double lastFullPaint_ = -1e9;
    int lastPaintDragX_=0, lastPaintDragY_=0;
    int lastLayoutSig_ = -1;        // pill count / kinds of the previous frame
    float lastDrawW_ = -1.0f;       // spring size of the previous frame
    float lastDrawH_ = -1.0f;
    bool sizeWasMoving_ = false;    // previous frame was still resizing

    // Pills drawn this frame, in client px, for the DWM backdrop windows (#59).
    D2D1_RECT_F pillRects_[DwmBackdrop::kMaxPills] = {};
    float pillRadii_[DwmBackdrop::kMaxPills] = {};
    int pillCount_ = 0;

    ComPtr<ID2D1Factory> d2dFactory_;
    ComPtr<ID2D1DCRenderTarget> target_;
    ComPtr<IDWriteFactory> dwriteFactory_;
    ComPtr<IDWriteTextFormat> textFormat_;
    ComPtr<IDWriteTextFormat> smallTextFormat_;
    ComPtr<IDWriteTextFormat> boldTextFormat_;
    ComPtr<IDWriteTextFormat> hugeTextFormat_;
    ComPtr<IDWriteTextFormat> clockFormat_;
    ComPtr<IDWriteTextFormat> iconFormat_;
    ComPtr<IDWriteTextFormat> micOffFormat_;  // the collapsed island's red muted-mic glyph
    ComPtr<IDWriteTextFormat> mediaPlayIconFormat_;
    ComPtr<IDWriteTextFormat> mediaNavIconFormat_;
    bool usingFluentIcons_ = true;
    ComPtr<IDWriteTextFormat> idleTextFormat_;
    ComPtr<IDWriteTextFormat> timeDashboardFormat_;
    ComPtr<IDWriteTextFormat> dateDashboardFormat_;
    ComPtr<ID2D1SolidColorBrush> accentBrush_;
    ComPtr<ID2D1SolidColorBrush> redBrush_;
    ComPtr<ID2D1SolidColorBrush> textBrush_;
    ComPtr<ID2D1SolidColorBrush> mutedBrush_;
    ComPtr<ID2D1SolidColorBrush> tintBrush_;
    ComPtr<ID2D1SolidColorBrush> shadowBrush_;
    ComPtr<ID2D1SolidColorBrush> micDotBrush_;
    ComPtr<ID2D1SolidColorBrush> micGlowBrush_;
    ComPtr<ID2D1SolidColorBrush> camDotBrush_;
    ComPtr<ID2D1SolidColorBrush> camGlowBrush_;
    ComPtr<ID2D1SolidColorBrush> scratchColorBrush_;
    MarqueeLayoutCache marqueeTitleCache_;
    MarqueeLayoutCache marqueeArtistCache_;
    MarqueeLayoutCache marqueeAlbumCache_;
    ComPtr<ID2D1Bitmap> artBitmap_;
    ComPtr<ID2D1Bitmap> mediaSourceIconBitmap_;
    uint64_t artGeneration_ = 0;
    uint64_t mediaSourceIconGeneration_ = 0;
    float  hoverScale_ = 1.0f;       // pill scale set by Render(); gives the resting expanded size
    float settingsOpacity_ = 0.96f;
    D2D1_COLOR_F pillBgColor_ = D2D1::ColorF(0.031f, 0.031f, 0.039f, 1.0f);
    // Design tokens for the current frame, rebuilt by EnsureBrushes.
    MaterialTokens material_{};
    // Accent color lerp: smoothly transition between successive sampled accents
    // so track changes don't produce a jarring instant color pop.
    D2D1_COLOR_F currentAccent_ = D2D1::ColorF(0x4cc9f0);
    double       lastAccentTime_ = -1.0;  // -1 = not yet set (will snap on first frame)
    float        mediaBtnPress_[3] = {0.0f, 0.0f, 0.0f};
    double       lastMediaBtnTime_ = -1.0;
    ComPtr<ID2D1PathGeometry> skipTriFull_;   // skip icons: rounded triangle, left edge at x=0
    ComPtr<ID2D1PathGeometry> skipTriNotch_;  // same, with the front triangle's gap cut out
    unsigned     skipSeenTrigger_[2] = {0, 0};
    double       skipAnimStart_[2] = {-1.0, -1.0};
    float        skipProgress_[2] = {-1.0f, -1.0f};  // index 0 = previous, 1 = next; <0 = idle, else 0..1
    double       lastSkipClickAt_ = -1.0;
    float        lastSkipDir_ = 1.0f;
    float        playMorph_ = 0.0f;  // play/pause morph: 0 = pause bars, 1 = play triangle
    float        playMorphFrom_ = 0.0f;
    float        playMorphTarget_ = 0.0f;
    double       playMorphStart_ = -1.0;
    double       playMorphLastDrawn_ = -1.0;
    bool         playMorphInit_ = false;
    ComPtr<ID2D1StrokeStyle> roundJoinStyle_;
    std::vector<TitleGlyph> titleOld_;  // title change: shared letters slide, the rest dissolve
    std::vector<TitleGlyph> titleNew_;
    std::wstring titleShown_;
    bool         titleShownPlaceholder_ = false;
    bool         titleAnimActive_ = false;
    double       titleAnimStart_ = 0.0;
    double       titleLastDrawn_ = -1.0;
    float        titleAnimDur_ = 1.0f;
    float        titleAvail_ = 0.0f;
    TitleScroll  titleOldScroll_;
    TitleScroll  titleNewScroll_;
    SwapTextState swapArtist_;
    SwapTextState swapAlbum_;
    ComPtr<ID2D1Bitmap> artFlipOld_;  // album art flip
    double       artFlipStart_ = -1.0;
    double       artFlipLastDrawn_ = -1.0;
    uint64_t     artFlipHash_ = 0;
    uint64_t     artHashGen_ = 0;
    uint64_t     artHashValue_ = 0;
    bool         artFlipInit_ = false;
    ComPtr<ID2D1Bitmap> pillArtOld_;    // pill cover change: outgoing disc during a drop
    ComPtr<ID2D1Bitmap> pillArtLast_;   // bitmap drawn in the previous pill frame
    double       pillArtStart_ = -1.0;  // -1 = idle
    double       pillArtLastDrawn_ = -1.0;
    double       pillArtFullAt_ = -1.0; // when the last full drop started
    double       artOuterLast_ = -1.0;  // shared art pass: last frame it ran
    float        artOuterAlpha_ = 1.0f; // shared art pass: eased opacity
    bool         upkeepPending_ = false;  // z-order upkeep requested, throttled in Render()
    double       lastUpkeepAt_ = -1e9;    // last time ApplyOverlayZOrder actually ran
    bool         islandHiding_ = false; // target size is 0 (auto-hide / fullscreen): art shrinks with the pill
    float        artMorphLin_ = 0.0f;   // art circle->square progress (linear, before easing)
    double       artMorphLast_ = -1.0;
    float        artBadgeAlpha_ = 1.0f; // source badge opacity on the expanded art
    double       pillTitlePendingAt_ = -1.0;
    uint64_t     pillArtHash_ = 0;
    std::wstring pillTitle_;
    float        pillArtDir_ = 1.0f;    // +1 clockwise (next), -1 counter-clockwise (previous)
    bool         pillArtPulse_ = false; // same cover, new track
    bool         pillArtInit_ = false;
    bool         expandedAnim_ = false;   // Settings::expandedMediaAnim, latched per frame
    bool         pillCoverAnim_ = false;  // Settings::pillCoverAnim, latched per frame
    bool         specInit_ = false;     // audio spectrum state
    double       specLastDrawn_ = -1.0;
    double       specStart_ = -1.0;     // -1 = no track-change animation running
    size_t       specKey_ = 0;
    float        specT_ = -1.0f;        // 0..1 animation progress, <0 when idle
    float        specDir_ = 1.0f;
    float        specPhase_ = 0.0f;
    float        specBass_ = 0.0f;
    float        specBassSlow_ = 0.0f;
    float        specKick_ = 0.0f;
    float        specPeak_[kSpectrumBands] = {};
    float        specPeakVel_[kSpectrumBands] = {};
    float        progressAmp_ = 1.0f;   // wavy/squiggle bar: wave strength, eases to 0 while paused
    double       progressLastTime_ = -1.0;

    // ── Source switch + dock ────────────────────────────────────────────────
    int          swapPhase_ = 0;        // kSwapNone
    double       swapStart_ = 0.0;
    double       swapLastUpdate_ = -1.0;
    float        swapDir_ = 1.0f;
    unsigned     swapSeenSeq_ = 0;
    std::wstring swapTarget_;
    ComPtr<ID2D1Layer> swapGroupLayer_;
    D2D1_MATRIX_3X2_F swapGroupOldTransform_ = D2D1::Matrix3x2F::Identity();
    bool         dockInit_ = false;
    int          dockSlotCount_ = 0;
    double       dockLastDrawn_ = -1.0;
    float        dockIndPos_ = 0.0f;
    float        dockIndFrom_ = 0.0f;
    float        dockIndTarget_ = 0.0f;
    double       dockIndStart_ = -1.0;
    float        dockHover_[MediaLayout::kDockMaxSlots] = {};
    float        dockPress_[MediaLayout::kDockMaxSlots] = {};
    ComPtr<ID2D1Bitmap> dockIconBitmap_[MediaLayout::kDockMaxSlots];
    ComPtr<ID2D1Bitmap> mixerIcons_[LiteLayout::mixerCount];
    uint64_t mixerIconGenerations_[LiteLayout::mixerCount]={};
    uint64_t     dockIconGen_[MediaLayout::kDockMaxSlots] = {};
    MarqueeLayoutCache marqueeSourceCache_;

    // ── Tab transition state ────────────────────────────────────────────────
    int          tabContext_ = -1;      // 0 = media view, 1 = idle view (ids mean different things)
    int          tabCount_ = 0;
    bool         tabInit_ = false;      // false = next draw snaps to the selected tab
    bool         tabAnimating_ = false;
    float        tabPos_ = 0.0f;        // continuous position the spring moves
    float        tabTarget_ = 0.0f;
    float        tabVel_ = 0.0f;
    float        tabDir_ = 1.0f;        // +1 = last move went forward, -1 = backward
    double       tabLastDrawn_ = -1.0;
    ComPtr<ID2D1Layer> tabLayer_;       // reused layer for the tab fade

    // ── Cached resources (see "Cached Direct2D resources") ──────────────────
    std::vector<ComPtr<ID2D1SolidColorBrush>> brushPool_;
    size_t brushPoolUsed_ = 0;
    std::vector<ComPtr<ID2D1Layer>> layerPool_;
    size_t layerPoolUsed_ = 0;
    ComPtr<ID2D1SolidColorBrush> raisedBrush_;        // DrawCard fill
    ComPtr<ID2D1SolidColorBrush> raisedStrongBrush_;  // active card, badges, tracks
    LinearGradientSlot depthGrad_;
    LinearGradientSlot trackGrad_;
    RadialGradientSlot bloomGrad_, clockHaze_, clockHalo_, clockFur_;
    ComPtr<ID2D1PathGeometry> clockPaths_[9];
    ShapeEntry shapeCache_[kShapeCacheSize];
    uint64_t shapeClock_ = 0;
};

Activity ActivityForKind(IslandKind kind, const Settings& settings, const SharedState& state) {
    Activity activity;
    activity.kind = kind;

    switch (kind) {
        case IslandKind::Media:
            activity.width = 150.0f + (settings.quickMic ? 12.0f : 0.0f);
            activity.height = 44.0f;
            break;
        case IslandKind::Volume:
            activity.width = 248.f;
            activity.height = 52.f;
            break;
        case IslandKind::Brightness:
            activity.width = 300.0f;
            activity.height = 54.0f;
            break;
        case IslandKind::BatteryLow:
            activity.width = 290.0f;
            activity.height = 52.0f;
            break;
        case IslandKind::CapsLock:
            activity.width = 180.0f;
            activity.height = 42.0f;
            break;
        case IslandKind::Device:
            activity.width = 240.0f;
            activity.height = 50.0f;
            break;
        case IslandKind::Timer:
            activity.width = 101.0f;
            activity.height = 36.0f;
            break;
        case IslandKind::MicMute:
            activity.width = state.micMute.missing ? 250.0f : 220.0f;
            activity.height = 42.0f;
            break;
        case IslandKind::Idle:
        default:
            if (settings.autoHideIdleSeconds == -1 && !state.timer.running && !state.timer.justFinished &&
                !state.system.micActive && !state.system.cameraActive &&
                !MicMutedDotVisible(state, settings)) {
                activity.width = 0.0f;
                activity.height = 0.0f;
            } else {
                // Seed only. The real collapsed width is measured from the clock
                // and weather strings by Renderer::MeasureIdleStrip and applied in
                // the render loop -- this function has no DWrite access. A fixed
                // width here was the whole bug behind windhawk-mods#5086: dead
                // air around a short "9:41", and clipping on "10:41:32 PM" once
                // Text size reached 140.
                activity.width = 96.0f;
                activity.height = IdleStripLayout::kHeight;
            }
            break;
    }

    activity.width *= settings.sizeScale;
    activity.height *= settings.sizeScale;
    return activity;
}

std::vector<IslandKind> ChooseActivities(const SharedState& state, const Settings& settings, double now) {
    std::vector<IslandKind> activities;

    // settings.capsLock is checked here, like every other module above and below.
    // Leaving it out was what made the Caps Lock toggle not actually work: the
    // handler gate stopped the nudge but the pill was still selected and drawn.
    if (settings.capsLock && state.capsLock.active && now < state.capsLock.expiresAt) {
        activities.push_back(IslandKind::CapsLock);
    }
    if (state.device.active && now < state.device.expiresAt) {
        activities.push_back(IslandKind::Device);
    }
    if (state.micMute.active && now < state.micMute.expiresAt) {
        activities.push_back(IslandKind::MicMute);
    }
    if (settings.volume && VolumeFlyoutVisible(state.volume.active,state.volume.expiresAt,now,g_volumePopupHeld)) {
        activities.push_back(IslandKind::Volume);
    }
    if (settings.brightness && state.brightness.active && now < state.brightness.expiresAt) {
        activities.push_back(IslandKind::Brightness);
    }
    if (settings.battery && state.battery.active && now < state.battery.expiresAt) {
        activities.push_back(IslandKind::BatteryLow);
    }
    // Blocklisted sources stay off the island entirely (#114). Auto-expand was
    // already gated on MediaExpandBlocked, but with MediaAutoExpand off by
    // default that gate never fired — so "firefox.exe" in the list looked like
    // a no-op while the pill still switched to music mode.
    if (settings.media && state.media.available && !MediaExpandBlocked(state.media)) {
        activities.push_back(IslandKind::Media);
    }

    // Keep an active volume gesture from losing its card to a transient alert.
    const bool playerDrag=g_liteVolumePressed && !g_volumePopupHeld;
    const bool mixerDrag=g_litePressed.kind==LiteHitKind::MixerLevel;
    if (g_volumePopupHeld || playerDrag || mixerDrag) {
        const auto held=g_volumePopupHeld?IslandKind::Volume:
            (settings.media && state.media.available && !MediaExpandBlocked(state.media))
                ? IslandKind::Media : IslandKind::Idle;
        const auto where=std::find(activities.begin(),activities.end(),held);
        if(where!=activities.end())activities.erase(where);
        activities.insert(activities.begin(),held);
    }
    if (activities.empty()) activities.push_back(IslandKind::Idle);
    // The renderer only has two slots. Reserve the second for a running/completed timer.
    if(state.timer.Visible(now)) activities.insert(activities.begin()+1,IslandKind::Timer);

    return activities;
}

constexpr UINT WM_APP_CAPSLOCK = WM_APP + 0x444;
HHOOK g_keyboardHook = nullptr;
HANDLE g_keyboardThread = nullptr;
DWORD g_keyboardThreadId = 0;

// Deliberately does nothing but forward the event.
//
// This used to write g_state.capsLock here, under g_stateMutex, before posting.
// Two problems with that. It recorded the pill even when the Caps Lock module was
// switched off, because the setting is only checked once the message reaches the
// window thread -- so the pill still appeared for its full 2.5s. And a
// WH_KEYBOARD_LL callback runs inline on the input path, blocking every keystroke
// system-wide until it returns, so taking a lock that the render, weather or
// media threads also hold risked stalling typing on the whole desktop.
//
// The WM_APP_CAPSLOCK handler writes exactly the same fields on the window
// thread, after checking the setting. Nothing is lost by only posting.
static int ReadLockToggles() {
    return (GetKeyState(VK_CAPITAL) & 1) | ((GetKeyState(VK_NUMLOCK) & 1) << 1);
}
static int lastLockToggles = -1;  // keyboard thread only
static void PublishLockToggles() {
    const int state = ReadLockToggles();
    const int previous = std::exchange(lastLockToggles, state);
    if (previous < 0 || previous == state) return;
    if (HWND hwnd = g_hwnd) {
        if ((previous ^ state) & 1) PostMessageW(hwnd, WM_APP_CAPSLOCK, VK_CAPITAL, state);
        if ((previous ^ state) & 2) PostMessageW(hwnd, WM_APP_CAPSLOCK, VK_NUMLOCK, state);
    }
}
LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        if (wParam == WM_KEYUP || wParam == WM_SYSKEYUP) {
            auto* kbd = reinterpret_cast<KBDLLHOOKSTRUCT*>(lParam);
            if (kbd->vkCode == VK_CAPITAL || kbd->vkCode == VK_NUMLOCK) {
                PublishLockToggles();
            }
        }
    }
    return CallNextHookEx(g_keyboardHook, nCode, wParam, lParam);
}

// A system-wide WH_KEYBOARD_LL puts this process on the path of every keystroke
// on the desktop, so it is only installed while it has something to report. The
// hook exists solely to notice Caps Lock and Num Lock for the indicator pill;
// with that module off it was still running for nothing.
static bool CapsLockHookWanted() {
    std::lock_guard lock(g_settingsMutex);
    return g_settings.capsLock;
}

// Wakes the keyboard thread so it re-evaluates whether the hook is needed.
void NotifyKeyboardThreadSettingChanged() {
    if (g_keyboardThreadId != 0) {
        PostThreadMessageW(g_keyboardThreadId, WM_NULL, 0, 0);
    }
}

DWORD WINAPI KeyboardThreadProc(void*) {
    // Bounded by the stop event rather than an open-ended Sleep loop, so an early
    // unload cannot leave this spinning while waiting for a window that is never
    // going to appear.
    while (!g_hwnd && WaitForSingleObject(g_stopEvent, 10) == WAIT_TIMEOUT) {
    }

    lastLockToggles = ReadLockToggles();
    bool quit = false;
    while (!quit && WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
        const bool wanted = CapsLockHookWanted();
        if (wanted && !g_keyboardHook) {
            g_keyboardHook = SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKeyboardProc, nullptr, 0);
            if (!g_keyboardHook) {
                static bool logged = false;
                if (!logged) Wh_Log(L"Lock key hook unavailable (%lu)", GetLastError());
                logged = true;
            }
        } else if (!wanted && g_keyboardHook) {
            UnhookWindowsHookEx(g_keyboardHook);
            g_keyboardHook = nullptr;
        }

        // A low-level hook is delivered through the installing thread's message
        // queue, so this has to keep pumping while the hook is up.
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                quit = true;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (quit) {
            break;
        }

        // Check only the two lock toggles if an app swallowed a hook callback.
        if (wanted) PublishLockToggles();
        else lastLockToggles = -1;
        MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, wanted ? 500 : 1000, QS_ALLINPUT);
    }

    if (g_keyboardHook) {
        UnhookWindowsHookEx(g_keyboardHook);
        g_keyboardHook = nullptr;
    }
    return 0;
}

// A driver can route the wheel to the focused window even over a no-activate dashboard.
std::atomic<bool> g_routeDashboardWheel{false};
HHOOK g_mouseHook = nullptr;
HANDLE g_mouseThread = nullptr;
DWORD g_mouseThreadId = 0;

void RouteDashboardWheel(bool active) {
    if (g_routeDashboardWheel.exchange(active) != active && g_mouseThreadId) {
        PostThreadMessageW(g_mouseThreadId, WM_NULL, 0, 0);
    }
}

LRESULT CALLBACK LowLevelMouseProc(int code, WPARAM msg, LPARAM param) {
    if (code == HC_ACTION && msg == WM_MOUSEWHEEL && g_routeDashboardWheel.load()) {
        const auto* info = reinterpret_cast<const MSLLHOOKSTRUCT*>(param);
        HWND hwnd = g_hwnd;
        // Respect foreground menus, other windows, and Ctrl+hover click-through.
        if (hwnd && WindowFromPoint(info->pt) == hwnd &&
            !(GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_TRANSPARENT) &&
            PostMessageW(hwnd, WM_MOUSEWHEEL, MAKEWPARAM(0, HIWORD(info->mouseData)),
                         MAKELPARAM(info->pt.x, info->pt.y))) return 1;
    }
    return CallNextHookEx(g_mouseHook, code, msg, param);
}

DWORD WINAPI MouseThreadProc(void*) {
    while (!g_hwnd && WaitForSingleObject(g_stopEvent, 10) == WAIT_TIMEOUT) {
    }

    bool quit = false;
    while (!quit && WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
        const bool wanted = g_routeDashboardWheel.load();
        if (wanted && !g_mouseHook) {
            g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, LowLevelMouseProc, nullptr, 0);
            if (!g_mouseHook) {
                static bool logged = false;
                if (!logged) Wh_Log(L"Dashboard wheel hook unavailable (%lu)", GetLastError());
                logged = true;
            }
        } else if (!wanted && g_mouseHook) {
            UnhookWindowsHookEx(g_mouseHook);
            g_mouseHook = nullptr;
        }

        // A low-level hook is delivered through the installing thread's message
        // queue, so this has to keep pumping while the hook is up.
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                quit = true;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (quit) {
            break;
        }

        // Reconcile immediately on hover changes. The timeout handles lost messages.
        MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, 1000, QS_ALLINPUT);
    }

    if (g_mouseHook) {
        UnhookWindowsHookEx(g_mouseHook);
        g_mouseHook = nullptr;
    }
    return 0;
}

void PrivacyWorker() {
    const HRESULT hr=CoInitializeEx(nullptr,COINIT_MULTITHREADED);
    const HANDLE events[]{g_stopEvent,g_privacyWake};
    while(WaitForMultipleObjects(ARRAYSIZE(events),events,FALSE,INFINITE)==WAIT_OBJECT_0+1){
        try{UpdatePrivacyIndicators();}
        catch(...){Wh_Log(L"Skipped unavailable privacy data");}
    }
    if(SUCCEEDED(hr))CoUninitialize();
}

LRESULT CALLBACK OverlayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    const auto eventSettings = CurrentSettings();
    const Settings& settings = *eventSettings;
    static POINT s_touchStart = {0, 0};
    static ULONGLONG s_touchStartTime = 0;
    static DockHit pressedDock;
    switch (msg) {
        // Both of these touch the window from the thread that owns it, the only
        // thread allowed to bind a hot key to it or reshape it.
        case WM_APP_APPLY_HOTKEY:
            ApplyHideShowHotkey();
            return 0;

        case WM_APP_APPLY_BACKDROP:
            ApplyBackdropMaterial(hwnd);
            return 0;


        case WM_APP_CAPSLOCK: {
            if (!settings.capsLock) return 0;
            bool isNum = (wParam == VK_NUMLOCK);
            bool capsOn = (lParam & 1) != 0;
            bool numOn = (lParam & 2) != 0;
            {
                std::lock_guard lock(g_stateMutex);
                g_state.capsLock.active = true;
                g_state.capsLock.capsOn = capsOn;
                g_state.capsLock.numOn = numOn;
                g_state.capsLock.isNumEvent = isNum;
                g_state.capsLock.expiresAt = NowSeconds() + 2.5;
            }
            TriggerNudge();
            return 0;
        }

        case WM_DEVICECHANGE: {
            // DBT_DEVICEARRIVAL = 0x8000, DBT_DEVICEREMOVECOMPLETE = 0x8004
            if (wParam == 0x8000 || wParam == 0x8004) {
                bool arrived = (wParam == 0x8000);
                std::wstring devName;
                bool isBt = false;

                if (lParam) {
                    auto* hdr = reinterpret_cast<DEV_BROADCAST_HDR*>(lParam);
                    if (hdr->dbch_devicetype == DBT_DEVTYP_VOLUME) {
                        devName = L"USB Drive";
                    } else if (hdr->dbch_devicetype == DBT_DEVTYP_PORT) {
                        devName = L"COM Device";
                    } else {
                        // Generic/Bluetooth OEM
                        isBt = true;
                        devName = L"Bluetooth-устройство";
                    }
                }

                {
                    std::lock_guard lock(g_stateMutex);
                    g_state.device.active = true;
                    g_state.device.eventType = arrived ? DeviceEventType::Connected
                                                       : DeviceEventType::Disconnected;
                    g_state.device.deviceName = devName;
                    g_state.device.isBluetoothLike = isBt;
                    g_state.device.expiresAt = NowSeconds() + 3.0;
                }
                TriggerNudge();
            }
            return 0;
        }

        case WM_POWERBROADCAST: {
            if (wParam == PBT_APMRESUMESUSPEND || wParam == PBT_APMRESUMEAUTOMATIC || wParam == PBT_APMRESUMECRITICAL) {
                TriggerNudge();
            }
            return TRUE;
        }


        case WM_NCHITTEST: {
            POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
            ScreenToClient(hwnd, &pt);

            // The window is now a big transparent stage, so only the pill itself
            // is clickable; everything else falls through to the windows below.
            if (g_pillClientRect.valid) {
                const PillClientRect& r = g_pillClientRect;
                if (pt.x < r.left || pt.x > r.right || pt.y < r.top || pt.y > r.bottom) {
                    if (g_volumePopupRail.Hit(pt.x,pt.y) || g_volumePopupMute.Contains(pt.x,pt.y)) return HTCLIENT;
                    return HTTRANSPARENT;
                }
                return HTCLIENT;
            }

            RECT clientRect = {};
            GetClientRect(hwnd, &clientRect);

            const int minX = static_cast<int>(kRenderPadX);
            const int maxX = clientRect.right - static_cast<int>(kRenderPadX);
            const int minY = (settings.notchStyle || settings.borderMergedMode) ? 0 : static_cast<int>(kRenderPadY);
            const int maxY = clientRect.bottom - static_cast<int>(kRenderPadY);

            if (maxX > minX && maxY > minY) {
                if (pt.x < minX || pt.x > maxX || pt.y < minY || pt.y > maxY) {
                    return HTTRANSPARENT;
                }
            }
            return HTCLIENT;
        }

        case WM_APP_LAYOUT_CHANGED:
            g_layoutDirty = true;
            return 0;

        case WM_SETCURSOR:
            if (LOWORD(lParam) == HTCLIENT) {
                if (g_liteDragging) { SetCursor(LoadCursorW(nullptr,IDC_SIZEALL)); return TRUE; }
                POINT cp{}; GetCursorPos(&cp); ScreenToClient(hwnd,&cp);
                if(g_liteVolumePressed || g_volumePopupRail.Hit(cp.x,cp.y) || g_volumePopupMute.Contains(cp.x,cp.y)) {
                    SetCursor(LoadCursorW(nullptr,IDC_HAND));return TRUE;
                }
                if(LiteUtilityHit(MediaContentFromClient(cp.x,cp.y),settings).kind!=LiteHitKind::None){
                    SetCursor(LoadCursorW(nullptr,IDC_HAND));return TRUE;
                }
                if(g_compactPlayHit.Contains(cp.x,cp.y)){
                    SetCursor(LoadCursorW(nullptr,IDC_HAND));return TRUE;
                }
                if (settings.quickMic && MicButtonAt(static_cast<float>(cp.x),static_cast<float>(cp.y))) {
                    SetCursor(LoadCursorW(nullptr,IDC_HAND)); return TRUE;
                }
                if (settings.dragEnabled && !settings.notchStyle && !settings.borderMergedMode &&
                    ExpandedDragHeaderAt(g_pillClientRect,cp.x,cp.y,settings.sizeScale)) {
                    SetCursor(LoadCursorW(nullptr,IDC_SIZEALL));return TRUE;
                }
                if (g_scrubbing.load()) {
                    SetCursor(LoadCursorW(nullptr, IDC_HAND));
                    return TRUE;
                }
                POINT pt;
                GetCursorPos(&pt);
                ScreenToClient(hwnd, &pt);

                bool mediaActive = false;
                {
                    std::lock_guard lock(g_stateMutex);
                    mediaActive = settings.media && g_state.media.available;
                }

                const int currentTab = NormalizedTabIndex(settings);
                if (mediaActive && currentTab == MediaTabIndex(settings)) {
                    const MediaContentPoint cp = MediaContentFromClient(pt.x, pt.y);
                    const bool hoverClickable = LitePlayerVolumeHit(cp,settings) || MediaArtHitTest(cp) ||
                                               MediaTransportHitTest(cp) != -1 ||
                                               MediaScrubFractionFromContent(cp) >= 0.0f ||
                                               ResolveSourceDockHit(cp).slot>=0;
                    if (hoverClickable) {
                        SetCursor(LoadCursorW(nullptr, IDC_HAND));
                        return TRUE;
                    }
                }

            }
            break;

        case WM_LBUTTONDOWN:
            {
                int xPos = GET_X_LPARAM(lParam);
                int yPos = GET_Y_LPARAM(lParam);

                if (g_endpointVolume) {
                    const bool popupMute = g_volumePopupMute.Contains(xPos,yPos);
                    const bool popupTrack = g_volumePopupRail.Hit(xPos,yPos);
                    if (popupMute || popupTrack) {
                        SetCapture(hwnd);
                        g_volumePopupHeld = true;
                        g_volumeHeldRail = g_volumePopupRail;
                        g_liteVolumePressed = popupMute ? MediaLayout::kMuteHit : MediaLayout::kTrackHit;
                        if (!popupMute) LiteVolumeDrag(xPos);
                        s_touchStartTime=0;
                        return 0;
                    }
                }
                if(g_compactPlayHit.Contains(xPos,yPos)){
                    g_playerActionPress=PlayerActionPress::CompactPlay;
                    g_playerActionPressHit=g_compactPlayHit;
                    s_touchStartTime=0;
                    SetCapture(hwnd);
                    return 0;
                }
                if (settings.quickMic && MicButtonAt(static_cast<float>(xPos), static_cast<float>(yPos))) {
                    g_quickMicPressHit = g_micDotHit;
                    g_quickMicPressed = true;
                    s_touchStartTime = 0;
                    SetCapture(hwnd);
                    return 0;
                }
                if(!(GetAsyncKeyState(VK_MENU)&0x8000) &&
                    LiteUtilityPress(MediaContentFromClient(xPos,yPos),settings,hwnd)){
                    s_touchStartTime=0;return 0;
                }
                const bool compact = g_pillClientRect.valid &&
                    (g_pillClientRect.bottom - g_pillClientRect.top) <= 56.f * settings.sizeScale;
                const bool alt = (GetAsyncKeyState(VK_MENU) & 0x8000) != 0;
                const bool expandedHeader = ExpandedDragHeaderAt(g_pillClientRect,xPos,yPos,settings.sizeScale);
                if (settings.dragEnabled && !settings.notchStyle && !settings.borderMergedMode &&
                    g_pillClientRect.valid && (compact || alt || expandedHeader)) {
                    g_liteDragCandidate = true;
                    g_liteDragKeepExpanded = !compact;
                    g_liteDragConsumeClick = alt || expandedHeader;
                    GetCursorPos(&g_liteDragStart);
                    g_liteDragBase = POINT{g_liteDragX, g_liteDragY};
                    POINT tl{static_cast<LONG>(std::floor(g_pillClientRect.left)),static_cast<LONG>(std::floor(g_pillClientRect.top))};
                    POINT br{static_cast<LONG>(std::ceil(g_pillClientRect.right)),static_cast<LONG>(std::ceil(g_pillClientRect.bottom))};
                    ClientToScreen(hwnd, &tl); ClientToScreen(hwnd, &br);
                    const RECT work = GetAnchorWorkRect();
                    g_liteDragMin = POINT{work.left-tl.x,work.top-tl.y};
                    g_liteDragMax = POINT{work.right-br.x,work.bottom-br.y};
                    SetCapture(hwnd);
                    s_touchStart.x=xPos; s_touchStart.y=yPos;
                    s_touchStartTime=GetTickCount64();
                    return 0;  // don't start a media scrub while repositioning
                }

                s_touchStart.x = xPos;
                s_touchStart.y = yPos;
                s_touchStartTime = GetTickCount64();

                bool mediaActive = false;
                {
                    std::lock_guard lock(g_stateMutex);
                    mediaActive = settings.media && g_state.media.available;
                }

                const int currentTab = NormalizedTabIndex(settings);
                if (mediaActive && currentTab == MediaTabIndex(settings)) {
                    const MediaContentPoint cp = MediaContentFromClient(xPos, yPos);

                    const int soundHit = LitePlayerVolumeHit(cp, settings);
                    if (soundHit) {
                        SetCapture(hwnd);
                        g_liteVolumePressed = soundHit;
                        if (soundHit == MediaLayout::kTrackHit) {
                            const auto rail=MediaLayout::MakeVolumeLayout(cp.width);
                            const auto factor=g_mediaHitScale.load(std::memory_order_relaxed);
                            g_volumeHeldRail={xPos+(rail.trackStart-cp.x)*factor,
                                              xPos+(rail.trackEnd-cp.x)*factor,0.f,0.f};
                            LiteVolumeDrag(xPos);
                        }
                        s_touchStartTime = 0; return 0;
                    }
                    // Source dock: remember the held slot for its press animation.
                    {
                        const DockHit dock = ResolveSourceDockHit(cp);
                        if (dock.slot >= 0) {
                            pressedDock=dock;
                            g_pressedSourceSlot=dock.slot;
                            s_touchStartTime=0;
                            SetCapture(hwnd);
                            g_layoutDirty=true;
                            return 0;
                        }
                    }

                    const int cmd = MediaTransportHitTest(cp);
                    if (cmd != -1) {
                        {std::lock_guard lock(g_stateMutex);
                         if((cmd==0&&!g_state.media.previousEnabled)||(cmd==2&&!g_state.media.nextEnabled))return 0;}
                        g_pressedMediaButton = cmd;
                        SetCapture(hwnd);
                        g_layoutDirty = true;
                        return 0;
                    }

                    const float fraction = MediaScrubFractionFromContent(cp);
                    if (fraction >= 0.0f) {
                        g_scrubDragFraction.store(fraction, std::memory_order_relaxed);
                        g_scrubbing = true;
                        g_lastLiveSeekTime = 0.0;
                        SetCapture(hwnd);
                        g_layoutDirty = true;
                        return 0;
                    }
                }
            }
            break;

        case WM_MOUSEMOVE: {
            TRACKMOUSEEVENT tme = {};
            tme.cbSize = sizeof(TRACKMOUSEEVENT);
            tme.dwFlags = TME_LEAVE;
            tme.hwndTrack = hwnd;
            TrackMouseEvent(&tme);

            const int xPos = GET_X_LPARAM(lParam);
            const int yPos = GET_Y_LPARAM(lParam);

            if(g_quickMicPressed||g_playerActionPress!=PlayerActionPress::None)return 0;
            if (g_liteDragCandidate) {
                POINT cur{}; GetCursorPos(&cur);
                const LONG dx=cur.x-g_liteDragStart.x, dy=cur.y-g_liteDragStart.y;
                if (g_liteDragging || std::abs(dx) >= 5 || std::abs(dy) >= 5) {
                    g_liteDragging = true;
                    const int nextX=g_liteDragMin.x<=g_liteDragMax.x?
                        g_liteDragBase.x+ClampInt(dx,g_liteDragMin.x,g_liteDragMax.x):g_liteDragX;
                    const int nextY=g_liteDragMin.y<=g_liteDragMax.y?
                        g_liteDragBase.y+ClampInt(dy,g_liteDragMin.y,g_liteDragMax.y):g_liteDragY;
                    if(nextX!=g_liteDragX||nextY!=g_liteDragY){
                        g_liteDragX=nextX;
                        g_liteDragY=nextY;
                        g_liteDragPositionPending=true;
                    }
                    SetCursor(LoadCursorW(nullptr, IDC_SIZEALL));
                    return 0;
                }
                return 0;
            }
            if(LiteUtilityMove(MediaContentFromClient(xPos,yPos))) return 0;
            if (g_liteVolumePressed) {
                if (g_liteVolumePressed == MediaLayout::kTrackHit) LiteVolumeDrag(xPos);
                return 0;
            }
            if (g_scrubbing.load()) {
                const MediaContentPoint cp = MediaContentFromClient(xPos, yPos);
                const float fraction = MediaScrubFractionUnbounded(cp);
                if (fraction < 0.0f) {
                    return 0;
                }
                g_scrubDragFraction.store(fraction, std::memory_order_relaxed);
                g_layoutDirty = true;

                const double now = NowSeconds();
                if (now - g_lastLiveSeekTime.load(std::memory_order_relaxed) >= 0.15) {
                    g_lastLiveSeekTime.store(now, std::memory_order_relaxed);
                    int64_t endTicks = 0;
                    {
                        std::lock_guard lock(g_stateMutex);
                        endTicks = g_state.media.endTicks;
                    }
                    if (endTicks > 0) {
                        SeekMediaToTicks(static_cast<int64_t>(fraction * endTicks));
                    }
                }
                return 0;
            }

            int hovered = -1;
            bool mediaActive = false;
            {
                std::lock_guard lock(g_stateMutex);
                mediaActive = settings.media && g_state.media.available;
            }
            const int currentTab = NormalizedTabIndex(settings);

            int hoveredSlot = -1;
            if (mediaActive && currentTab == MediaTabIndex(settings)) {
                const MediaContentPoint mediaPt = MediaContentFromClient(xPos, yPos);
                hoveredSlot = ResolveSourceDockHit(mediaPt).slot;
                // The dock's right edge overlaps the prev button's slop; the dock wins.
                hovered = hoveredSlot >= 0 ? -1 : MediaTransportHitTest(mediaPt);
            }

            if (g_hoveredMediaButton.exchange(hovered) != hovered) {
                g_layoutDirty = true;
            }
            if (g_hoveredSourceSlot.exchange(hoveredSlot) != hoveredSlot) {
                g_layoutDirty = true;
            }
            return 0;
        }

        case WM_MOUSELEAVE:
            if (g_hoveredSourceSlot.exchange(-1) != -1) {
                g_layoutDirty = true;
            }
            if (g_hoveredMediaButton.exchange(-1) != -1) {
                g_layoutDirty = true;
            }
            return 0;

        case WM_CANCELMODE:
        case WM_CAPTURECHANGED:
            if (msg==WM_CANCELMODE || reinterpret_cast<HWND>(lParam) != hwnd) {
                g_quickMicPressed = false;
                g_playerActionPress=PlayerActionPress::None;
                if (g_liteVolumePressed) FinishLiteVolumeGesture();
                pressedDock={};
                if(g_pressedSourceSlot.exchange(-1)!=-1)g_layoutDirty=true;
                LiteUtilityCancel();
                if (g_liteDragCandidate) FinishLiteDrag(hwnd, true);
                if (g_scrubbing.exchange(false)) {
                    g_layoutDirty = true;
                }
                if (g_pressedMediaButton.exchange(-1) != -1) {
                    g_layoutDirty = true;
                }
                if (g_hoveredMediaButton.exchange(-1) != -1) {
                    g_layoutDirty = true;
                }
                if (msg==WM_CANCELMODE && GetCapture()==hwnd) ReleaseCapture();
            }
            return 0;

        case WM_LBUTTONUP:
            {
                if(g_playerActionPress!=PlayerActionPress::None){
                    const auto action=std::exchange(g_playerActionPress,PlayerActionPress::None);
                    const bool within=g_playerActionPressHit.Contains(GET_X_LPARAM(lParam),GET_Y_LPARAM(lParam));
                    if(GetCapture()==hwnd)ReleaseCapture();
                    if(within&&action==PlayerActionPress::CompactPlay)SendMediaTransportCommand(1);
                    s_touchStartTime=0;
                    return 0;
                }
                if(LiteUtilityRelease(MediaContentFromClient(GET_X_LPARAM(lParam),GET_Y_LPARAM(lParam)),settings,hwnd)){
                    s_touchStartTime=0;return 0;
                }
                if(g_liteVolumePressed) {
                    const int x=GET_X_LPARAM(lParam),y=GET_Y_LPARAM(lParam);
                    if (g_liteVolumePressed == MediaLayout::kTrackHit) LiteVolumeDrag(x);
                    else if (g_volumePopupHeld ? g_volumePopupMute.Contains(x,y) :
                             LitePlayerVolumeHit(MediaContentFromClient(x,y),settings)==MediaLayout::kMuteHit)
                        SetLitePlayerVolume(0.f,true);
                    FinishLiteVolumeGesture();
                    if(GetCapture()==hwnd)ReleaseCapture();
                    s_touchStartTime=0;return 0;
                }
                if (g_quickMicPressed) {
                    const bool hit = settings.quickMic && g_quickMicPressHit.Contains(
                        static_cast<float>(GET_X_LPARAM(lParam)), static_cast<float>(GET_Y_LPARAM(lParam)));
                    g_quickMicPressed = false;
                    if (GetCapture() == hwnd) ReleaseCapture();
                    if (hit) ToggleMicMute(true);
                    return 0;
                }
                if (g_liteDragCandidate) {
                    const bool consumed = g_liteDragging || g_liteDragConsumeClick;
                    FinishLiteDrag(hwnd, true);
                    if (consumed) { s_touchStartTime=0; return 0; }
                }
                if (g_scrubbing.load()) {
                    g_scrubbing = false;
                    ReleaseCapture();

                    const float finalFraction = Clamp(g_scrubDragFraction.load(std::memory_order_relaxed), 0.0f, 1.0f);
                    int64_t endTicks = 0;
                    {
                        std::lock_guard lock(g_stateMutex);
                        endTicks = g_state.media.endTicks;
                    }
                    if (endTicks > 0) {
                        const int64_t targetTicks = static_cast<int64_t>(finalFraction * endTicks);
                        SeekMediaToTicks(targetTicks);
                        std::lock_guard lock(g_stateMutex);
                        g_state.media.positionTicks = targetTicks;
                        g_state.media.lastUpdatedTicks = GetTickCount64();
                    }
                    g_layoutDirty = true;
                    return 0;
                }

                if (g_pressedMediaButton.load() != -1) {
                    g_pressedMediaButton = -1;
                    ReleaseCapture();
                    g_layoutDirty = true;
                }
                if(pressedDock.slot>=0){
                    const auto press=std::exchange(pressedDock,DockHit{});
                    g_pressedSourceSlot=-1;
                    POINT point{GET_X_LPARAM(lParam),GET_Y_LPARAM(lParam)};
                    const auto release=ResolveSourceDockHit(MediaContentFromClient(point.x,point.y));
                    if(GetCapture()==hwnd)ReleaseCapture();
                    if(NormalizedTabIndex(settings)==MediaTabIndex(settings)&&SameDockTarget(press,release)){
                        if(release.overflow||release.isActive){
                            ClientToScreen(hwnd,&point);
                            ShowMediaSourcePopup(hwnd,point);
                        }else{
                            RequestMediaSourceSwitch(release.aumid);
                        }
                    }
                    g_layoutDirty=true;
                    s_touchStartTime=0;
                    return 0;
                }

                int xPos = GET_X_LPARAM(lParam);
                int yPos = GET_Y_LPARAM(lParam);

                const bool beganOnArt=s_touchStartTime>0 &&
                    MediaArtHitTest(MediaContentFromClient(s_touchStart.x,s_touchStart.y));
                ULONGLONG now = GetTickCount64();
                if (s_touchStartTime > 0 && (now - s_touchStartTime) < 500) {
                    const int dx = xPos - s_touchStart.x;
                    const int dy = yPos - s_touchStart.y;
                    const int travel = abs(dy) > abs(dx) ? dy : dx;  // dominant axis wins
                    if (abs(travel) > 40) {
                        // Swipe up / left -> next tab, down / right -> previous tab
                        if (ActiveTabCount(GetSettingsCopy()) > 1) {
                            StepIdleTab(travel > 0 ? -1 : 1);
                        }
                        s_touchStartTime = 0;
                        return 0; // Consume swipe gesture
                    }
                }
                s_touchStartTime = 0;

                bool mediaActive = false;
                std::vector<IslandKind> kinds;
                {
                    std::lock_guard lock(g_stateMutex);
                    kinds = ChooseActivities(g_state, settings, NowSeconds());
                mediaActive = !kinds.empty() && kinds.front() == IslandKind::Media;
                }


                // The mic dot on a single collapsed pill: a click mutes or unmutes the microphone.
                if ((kinds.size()<=1 || kinds[1]==IslandKind::Timer) && g_micDotHit.r > 0.0f) {
                    const float dx = static_cast<float>(xPos) - g_micDotHit.x;
                    const float dy = static_cast<float>(yPos) - g_micDotHit.y;
                    if (dx * dx + dy * dy <= g_micDotHit.r * g_micDotHit.r) {
                        ToggleMicMute();
                        return 0;
                    }
                }

                // Clicking an active transient notification or clipboard card immediately dismisses it cleanly.
                // In a split layout (kinds.size() > 1), don't dismiss if clicking on the secondary pill on the right.
            const bool onSecondarySplit = kinds.size() > 1 && g_splitBoundary > 0 && xPos > g_splitBoundary;
            if(onSecondarySplit && kinds[1]==IslandKind::Timer)return 0;
            if (onSecondarySplit && kinds[1] == IslandKind::Media) {
                OpenRelevantApp();
                return 0;
            }
                bool expanded = g_pinnedExpanded.load() || g_clickExpanded.load();
                if (!settings.expandOnHover && !expanded) {
                    g_clickExpanded = true;
                    g_layoutDirty = true;
                    return 0; // consumed click to expand
                }

                RECT clientRect;
                GetClientRect(hwnd, &clientRect);
                const float height = static_cast<float>(clientRect.bottom - clientRect.top);

                const int currentTab = NormalizedTabIndex(settings);

                const MediaContentPoint cp = MediaContentFromClient(xPos, yPos);

                if (mediaActive && currentTab == MediaTabIndex(settings)) {

                    const int cmd = MediaTransportHitTest(cp);
                    if (cmd != -1) {
                        {std::lock_guard lock(g_stateMutex);
                         if((cmd==0&&!g_state.media.previousEnabled)||(cmd==2&&!g_state.media.nextEnabled))return 0;}
                        if (cmd == 0) g_skipTriggerPrev.fetch_add(1);
                        else if (cmd == 2) g_skipTriggerNext.fetch_add(1);
                        g_layoutDirty = true;
                        SendMediaTransportCommand(cmd);
                        return 0;
                    }

                    // A release over the scrubber that never went through the
                    // drag path (press started elsewhere) is swallowed rather
                    // than falling through to "open the app". The actual seek
                    // is handled by the g_scrubbing branch above.
                    if (MediaScrubFractionFromContent(cp) >= 0.0f) {
                        return 0;
                    }
                }

                if (mediaActive && (height <= 50.0f ||
                    (currentTab == MediaTabIndex(settings) && beganOnArt && MediaArtHitTest(cp)))) {
                    OpenRelevantApp();
                }
            }
            return 0;

        case WM_MBUTTONUP:
            ToggleEndpointMute();
            return 0;

        case WM_MOUSEWHEEL: {
            // Delta is accumulated rather than dropped inside a debounce window, so
            // every notch counts and touchpads (many small deltas) work properly.
            // The spring is interruptible, so a step never has to wait for the
            // previous one to finish.
            static int s_wheelAccum = 0;
            static ULONGLONG s_lastWheelEvent = 0;
            static ULONGLONG s_lastWheelStep = 0;

            const ULONGLONG wheelNow = GetTickCount64();
            const int delta = GET_WHEEL_DELTA_WPARAM(wParam);
            if (delta == 0) return 0;
            {
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                ScreenToClient(hwnd, &pt);
                bool playingView = false;
                { std::lock_guard lock(g_stateMutex); playingView = settings.media && g_state.media.available; }
                if (LiteUtilityWheel(MediaContentFromClient(pt.x,pt.y),settings,delta)) return 0;
                if (g_volumePopupRail.Hit(pt.x,pt.y) || g_volumePopupMute.Contains(pt.x,pt.y) ||
                    (playingView && LitePlayerVolumeHit(MediaContentFromClient(pt.x, pt.y), settings))) {
                    float level = 0.f;
                    if (g_endpointVolume && SUCCEEDED(g_endpointVolume->GetMasterVolumeLevelScalar(&level))) {
                        SetLitePlayerVolume(level + (delta > 0 ? .05f : -.05f), false);
                        if (g_volumePopupRail.Hit(pt.x,pt.y) || g_volumePopupMute.Contains(pt.x,pt.y)) {
                            std::lock_guard lock(g_stateMutex);
                            g_state.volume.percent=g_state.system.volumePercent;
                            g_state.volume.muted=g_state.system.volumeMuted;
                            g_state.volume.expiresAt=NowSeconds()+1.8;
                        }
                    }
                    return 0;
                }
            }

            // New gesture (pause, or direction change): forget the leftover.
            if (wheelNow - s_lastWheelEvent > 220 ||
                (s_wheelAccum != 0 && ((delta > 0) != (s_wheelAccum > 0)))) {
                s_wheelAccum = 0;
            }
            s_lastWheelEvent = wheelNow;
            s_wheelAccum += delta;

            if (abs(s_wheelAccum) < WHEEL_DELTA) return 0;

            // Rate limit so a free-spinning wheel or touchpad inertia can't race
            // through every tab. At most one notch is held pending, never a backlog.
            const bool precise = abs(delta) < WHEEL_DELTA;
            const ULONGLONG cooldown = precise ? 200 : 85;
            if (wheelNow - s_lastWheelStep < cooldown) {
                s_wheelAccum = s_wheelAccum > 0 ? WHEEL_DELTA : -WHEEL_DELTA;
                return 0;
            }
            s_lastWheelStep = wheelNow;
            StepIdleTab(s_wheelAccum > 0 ? -1 : 1);  // wheel up = previous tab
            s_wheelAccum = 0;
            return 0;
        }

        case WM_RBUTTONUP: {
            POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            ClientToScreen(hwnd, &pt);
            ShowContextMenu(hwnd, pt);
            return 0;
        }

        case WM_DPICHANGED:
        case WM_DISPLAYCHANGE: {
            g_layoutDirty = true;
            g_forceFullPaint = true;
            PostMessageW(hwnd, WM_APP_NEW_EVENT, 0, 0);
            return 0;
        }

        case WM_TIMER:
            if(wParam==kPulseTimerWake){OnPulseTimerWake(hwnd);return 0;}
            break;

        case WM_HOTKEY: {
            if (wParam == ID_MIC_MUTE_HOTKEY) {
                if (!g_manuallyHidden.load()) ToggleMicMute();
                return 0;
            }
            if (wParam == ID_HIDE_SHOW_HOTKEY) {
                if (g_isFullscreen.load(std::memory_order_relaxed)) {
                    g_fullscreenOverrideVisible = !g_fullscreenOverrideVisible.load();
                    g_autoHiddenParked = false;
                    g_layoutDirty = true;
                    if (g_fullscreenOverrideVisible.load()) {
                        g_manuallyHidden = false;
                        g_hotkeyUnhideUntil.store(NowSeconds() + (settings.autoHideIdleSeconds > 0 ? settings.autoHideIdleSeconds : 6.0));
                        ShowWindow(hwnd, SW_SHOWNOACTIVATE);
                        PostMessageW(hwnd, WM_APP_NEW_EVENT, 0, 0);
                    }
                } else {
                    bool isCurrentlyHidden = g_manuallyHidden.load() || g_autoHiddenParked.load();
                    if (hwnd && !IsWindowVisible(hwnd)) {
                        isCurrentlyHidden = true;
                    }
                    if (isCurrentlyHidden) {
                        // User wants to reveal / unhide
                        g_manuallyHidden = false;
                        g_autoHiddenParked = false;
                        g_fullscreenOverrideVisible = false;
                        g_hotkeyUnhideUntil.store(NowSeconds() + (settings.autoHideIdleSeconds > 0 ? settings.autoHideIdleSeconds : 6.0));
                        g_layoutDirty = true;
                        ShowWindow(hwnd, SW_SHOWNOACTIVATE);
                        PostMessageW(hwnd, WM_APP_NEW_EVENT, 0, 0);
                    } else {
                        // User wants to manually hide
                        g_manuallyHidden = true;
                        g_hotkeyUnhideUntil.store(0.0);
                        g_fullscreenOverrideVisible = false;
                        g_layoutDirty = true;
                        PostMessageW(hwnd, WM_APP_NEW_EVENT, 0, 0);
                    }
                }
            }
            return 0;
        }
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

DWORD WINAPI RenderThreadProc(void*) {
    HRESULT hrCo = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = OverlayWndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = kWindowClass;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassExW(&wc);

    HWND hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
        kWindowClass, L"Пульс", WS_POPUP, 0, 0, 520, 140,
        nullptr, nullptr, wc.hInstance, nullptr);

    if (!hwnd) {
        Wh_Log(L"Failed to create Dynamic Island overlay window.");
        if (SUCCEEDED(hrCo)) {
            CoUninitialize();
        }
        return 0;
    }

    g_hwnd = hwnd;
    EnableBlurBehind(hwnd);
    ApplyBackdropMaterial(hwnd);
    ShowWindow(hwnd, SW_SHOWNOACTIVATE);

    g_liteDragX = ClampInt(Wh_GetIntValue(L"LiteDragX", 0), -16000, 16000);
    g_liteDragY = ClampInt(Wh_GetIntValue(L"LiteDragY", 0), -16000, 16000);
    g_clockMotion.store(Wh_GetIntValue(L"ClockMotion", 0) != 0);
    g_previewClockMotion.store(false);
    g_clockReaction = {};
    const int character = Wh_GetIntValue(L"ClockCharacter", 0);
    g_clockCharacter.store(ClockCharacterIndex(character));
    g_pinnedExpanded.store(Wh_GetIntValue(L"PinnedExpanded", 0) != 0);
    ApplyHideShowHotkey();

    g_manuallyHidden = false;  // A previous session may have had no working unhide hotkey.

    auto renderer = std::make_unique<Renderer>();
    if (!renderer->Initialize(hwnd)) {
        DestroyWindow(hwnd);
        g_hwnd = nullptr;
        if (SUCCEEDED(hrCo)) {
            CoUninitialize();
        }
        return 0;
    }

    // Restore the File Tray from disk. Done here because the shell icons need the
    // COM apartment this thread already initialised.
    // RU Lite: no file tray or clipboard history is loaded.
    g_privacyWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    std::thread privacyWorker;
    if(g_privacyWake)privacyWorker=std::thread(PrivacyWorker);

    // A 1ms timer resolution costs power, so it is requested only while the island
    // is actually animating. It used to be requested once here and released at
    // shutdown, so a parked or idle island held it for the mod's whole lifetime.
    //
    // Since Windows 10 2004 this affects only the calling process's timers rather
    // than the system clock globally, but the power cost is the reason to scope it
    // either way.
    //
    // The flag is only set when timeBeginPeriod actually succeeded, so the
    // begin/end pairs stay balanced -- these calls are reference counted per
    // process, and an unmatched timeEndPeriod would decrement someone else's
    // request.
    bool highResTimer = false;

    // How long the resolution is held after animation stops. Long enough to ride
    // out the gaps between 60Hz content frames and brief pauses between spring
    // animations without flapping, short enough that a settled island gives it back
    // promptly. A plain local rather than a static, so an unload/reload cycle cannot
    // carry a stale timestamp across.
    constexpr double kHighResTimerHoldSec = 0.5;
    double lastAnimatingAt = -1.0;

    auto setHighResTimer = [&](bool want) {
        if (want == highResTimer) {
            return;
        }
        if (want) {
            if (timeBeginPeriod(1) == TIMERR_NOERROR) {
                highResTimer = true;
            }
        } else {
            timeEndPeriod(1);
            highResTimer = false;
        }
    };

    SpringValue widthSpring;
    SpringValue heightSpring;
    SpringValue nudgeSpring;
    SpringValue volumeBarSpring;
    const auto initial = CurrentSettings();
    widthSpring.Reset((initial->autoHideIdleSeconds == -1 ? 0.0f : 120.0f) * initial->sizeScale);
    heightSpring.Reset((initial->autoHideIdleSeconds == -1 ? 0.0f : 36.0f) * initial->sizeScale);
    nudgeSpring.Reset(0.0f);

    IslandKind previousPrimary = IslandKind::Idle;
    auto previousFrame = std::chrono::steady_clock::now();
    auto nextFrameTarget = previousFrame;
    double nextBatteryPoll = 0.0;
    double nextSystemPoll = 0.0;
    double nextBrightnessPoll = 0.0;
    double nextPrivacyPoll = 0.0;
    bool wasManuallyHidden = false;
    bool wasUserExpanded = false;
    bool resetTabOnNextManualOpen=false;
    double hoverSince = -1.0;
    bool wasAutoHiddenParked = false;
    bool parkedForFullscreen = false;

    static double lastInteractionTime = NowSeconds();
    while (WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
        MSG message = {};
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            if (message.message == WM_APP_NEW_EVENT) {
                nudgeSpring.value = -6.0f;
                nudgeSpring.velocity = 0.0f;
                nudgeSpring.target = 0.0f;
                lastInteractionTime = NowSeconds();
                continue;
            }
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
        const bool freezeDragRendering = g_liteDragging && renderer && renderer->MoveFrozenDragSurface();
        if (freezeDragRendering) {
            setHighResTimer(false);
            if(g_liteVisiblePage.exchange(-1)!=-1&&g_liteUtilityWake)SetEvent(g_liteUtilityWake);
            nextFrameTarget=std::chrono::steady_clock::now();
            // Coalesce mouse motion in the message pump above. No drawing or DWM blur here.
            MsgWaitForMultipleObjects(1,&g_stopEvent,FALSE,16,QS_ALLINPUT);
            continue;
        }
        const auto frameSettings = CurrentSettings();
        // Our overlay intentionally never takes focus. Windows can stop delivering
        // captured moves outside a background window, so follow the physical cursor
        // on existing render ticks only while a volume slider is actually held.
        const bool masterDrag=g_liteVolumePressed==MediaLayout::kTrackHit;
        const bool mixerDrag=g_litePressed.kind==LiteHitKind::MixerLevel;
        if (masterDrag || mixerDrag) {
            POINT pointer{};
            if (GetCursorPos(&pointer) && ScreenToClient(hwnd,&pointer)) {
                if (masterDrag) LiteVolumeDrag(pointer.x);
                else LiteUtilityMove(MediaContentFromClient(pointer.x,pointer.y));
            }
            if (!(GetAsyncKeyState(VK_LBUTTON)&0x8000)) {
                if (masterDrag) FinishLiteVolumeGesture();
                else LiteUtilityCancel();
                if (GetCapture()==hwnd) ReleaseCapture();
            }
        }

        BindVolumeEndpoint();
        BindMicEndpoint();

        bool justUnhidden = false;

        if (g_manuallyHidden.load()) {
            // Manual hide always takes precedence over — and invalidates —
            // any auto-park bookkeeping, since the window's shown/hidden
            // state is now fully owned by the manual toggle. Without this,
            // toggling manual-hide off after having been auto-parked would
            // leave g_autoHiddenParked stale-true and the window stuck
            // hidden.
            g_autoHiddenParked = false;
            wasAutoHiddenParked = false;

            if (!wasManuallyHidden) {
                // Just hid: drop to zero-CPU parking immediately, no
                // lingering render/animation work this frame.
                RouteDashboardWheel(false);
                ShowWindow(hwnd, SW_HIDE);
                DwmBackdrop::HideAll();
                g_forceFullPaint = true;
                SetAudioCaptureNeeded(false);
                wasManuallyHidden = true;
            }
            previousFrame = std::chrono::steady_clock::now();
            // Fully parked: no polling, no timer wakeups — only the stop
            // event or a posted/queued message (hotkey, settings change,
            // clipboard update, etc.) wakes this thread while hidden. Nothing
            // is being paced, so give the system timer resolution back.
            setHighResTimer(false);
            MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, INFINITE, QS_ALLINPUT);
            nextFrameTarget = std::chrono::steady_clock::now();
            continue;
        }


        if (g_autoHiddenParked.load() && !parkedForFullscreen) {
            std::lock_guard lock(g_stateMutex);
            if(g_state.timer.Visible(NowSeconds()))g_autoHiddenParked=false;
        }
        if (g_autoHiddenParked.load()) {
            if (frameSettings->autoHideIdleSeconds == 0 && !parkedForFullscreen) {
                g_autoHiddenParked = false;
            } else {
                previousFrame = std::chrono::steady_clock::now();
                // Auto-parked, so nothing is animating; same reasoning as above.
                setHighResTimer(false);
                if (parkedForFullscreen) {
                    MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, 1500, QS_ALLINPUT);
                    const bool stillFullscreen = ShouldSuppressForForeground(hwnd);
                    g_isFullscreen.store(stillFullscreen, std::memory_order_relaxed);
                    if (!stillFullscreen) {
                        g_fullscreenOverrideVisible = false;
                        g_autoHiddenParked = false;
                    } else if (g_fullscreenOverrideVisible.load()) {
                        g_autoHiddenParked = false;
                    }else {
                        g_autoHiddenParked = true;
                    }
                } else {
                // Some foreground apps consume mouse hook events. Only poll while
                // parked for idle with hover wake enabled or fallback Core Audio reads.
                const bool wakeOnHover = frameSettings->unhideOnHover;
                const bool audioFallback = frameSettings->volume && (!g_volumeHasCallback || !g_volumeHasDeviceCallback);
                if (MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, wakeOnHover ? 150 : audioFallback ? 800 : INFINITE,
                                              QS_ALLINPUT) == WAIT_TIMEOUT && wakeOnHover) {
                    POINT pt{};
                    RECT dock = GetIslandDockRect();
                    if (GetCursorPos(&pt) && PtInRect(&dock, pt) && !ShouldSuppressForForeground(hwnd)) {
                        g_autoHiddenParked = false;
                    }
                }
                }
                nextFrameTarget = std::chrono::steady_clock::now();
                continue;
            }
        }

        if (wasManuallyHidden) {
            // Just un-hid. Show now; springs get snapped straight to their
            // freshly-computed targets further down this same iteration so
            // there's no stale pop-in animation from wherever they were
            // left off before hiding.
            wasManuallyHidden = false;
            justUnhidden = true;
            ShowWindow(hwnd, SW_SHOWNOACTIVATE);
            lastInteractionTime = NowSeconds();
            g_layoutDirty = true;
            g_forceFullPaint = true;
            previousFrame = std::chrono::steady_clock::now();
            nextFrameTarget = previousFrame;
        }

        if (wasAutoHiddenParked && !g_autoHiddenParked.load()) {
            // Something woke us (mouse near the island, a transient alert,
            // the hotkey, fullscreen ending, etc.) — reveal and let this
            // frame's normal logic decide whether to actually stay visible
            // or immediately re-collapse and re-park.
            wasAutoHiddenParked = false;
            justUnhidden = true;
            ShowWindow(hwnd, SW_SHOWNOACTIVATE);
            lastInteractionTime = NowSeconds();
            g_layoutDirty = true;
            g_forceFullPaint = true;
            previousFrame = std::chrono::steady_clock::now();
            nextFrameTarget = previousFrame;
        }
        if (renderer->NeedsRebuild()) {
            auto replacement = std::make_unique<Renderer>();
            if (!replacement->Initialize(hwnd)) {
                replacement->Shutdown();
                WaitForSingleObject(g_stopEvent, 250);
                continue;
            }
            renderer->Shutdown();
            renderer = std::move(replacement);
            g_layoutDirty = true;
            g_forceFullPaint = true;
        }

        const double now = NowSeconds();
        // True while a tab transition is genuinely being painted. The registry /
        // device polls below run on this thread and can take several ms, which
        // shows up as a hitch mid-animation, so they wait for the spring to settle.
        const bool tabBusy = g_tabAnimating.load(std::memory_order_relaxed) &&
                             (now - g_tabLastPaintAt.load(std::memory_order_relaxed)) < 0.25;
        // The island itself is resizing (spring state from the previous frame).
        const bool springBusy =
            std::fabs(widthSpring.value - widthSpring.target) > 0.5f ||
            std::fabs(heightSpring.value - heightSpring.target) > 0.5f ||
            std::fabs(widthSpring.velocity) > 0.5f ||
            std::fabs(heightSpring.velocity) > 0.5f;
        const bool pollBusy = tabBusy || springBusy;
        if (!pollBusy && now >= nextBatteryPoll) {
            UpdateBatterySnapshot();
            nextBatteryPoll = now + 15.0;
        }
        if (!pollBusy && now >= nextPrivacyPoll) {
            if (g_privacyWake) SetEvent(g_privacyWake);
            nextPrivacyPoll = now + 2.0;  // poll every 2 s
        }

        SharedState snapshot;
        {
            std::lock_guard lock(g_stateMutex);
            snapshot = g_state;
            if (g_state.volume.active && !VolumeFlyoutVisible(true,g_state.volume.expiresAt,now,g_volumePopupHeld)) {
                g_state.volume.active = false;
                snapshot.volume.active = false;
            }
            if (g_state.brightness.active && now >= g_state.brightness.expiresAt) {
                g_state.brightness.active = false;
                snapshot.brightness.active = false;
            }
            if (g_state.capsLock.active && now >= g_state.capsLock.expiresAt) {
                g_state.capsLock.active = false;
                snapshot.capsLock.active = false;
            }
            if (g_state.battery.active && now >= g_state.battery.expiresAt) {
                g_state.battery.active = false;
                snapshot.battery.active = false;
            }
            if (g_state.device.active && now >= g_state.device.expiresAt) {
                g_state.device.active = false;
                snapshot.device.active = false;
            }
        }
        const std::vector<IslandKind> kinds = ChooseActivities(snapshot, *frameSettings, now);
        Activity primary = ActivityForKind(kinds[0], *frameSettings, snapshot);
        std::optional<Activity> secondary;
        if (kinds.size() >= 2) {
            secondary = ActivityForKind(kinds[1], *frameSettings, snapshot);
        }

        const bool pinned = g_pinnedExpanded.load();

        if (primary.kind != previousPrimary) {
            if (primary.kind != IslandKind::Idle &&
                !(frameSettings->stripMode && primary.kind == IslandKind::Media)) {
                nudgeSpring.value = -6.0f;
                nudgeSpring.velocity = 0.0f;
                nudgeSpring.target = 0.0f;
            }
            lastInteractionTime = now;
        }
        previousPrimary = primary.kind;

        POINT cursor = {};
        GetCursorPos(&cursor);

        // Pill rectangle in screen space, from the same layout Render() uses. The window
        // is a big fixed stage now, so its own rect says nothing about where the pill is.
        const bool flushTopNow = frameSettings->notchStyle || frameSettings->borderMergedMode;
        const StageLayout hoverStage =
            ComputeStageLayout(*frameSettings, widthSpring.value, heightSpring.value);
        const float hoverTop = hoverStage.pillTop +
            (flushTopNow ? std::max(0.0f, nudgeSpring.value) : nudgeSpring.value);
        RECT pillRect = {
            hoverStage.origin.x + static_cast<int>(std::lround(hoverStage.pillLeft)),
            hoverStage.origin.y + static_cast<int>(std::lround(hoverTop)),
            hoverStage.origin.x + static_cast<int>(std::lround(hoverStage.pillLeft + widthSpring.value)),
            hoverStage.origin.y + static_cast<int>(std::lround(hoverTop + heightSpring.value))
        };

        RECT nearHoverRect=pillRect;
        InflateRect(&nearHoverRect,20,20);
        const bool nearHover=widthSpring.value>1.f&&heightSpring.value>1.f&&PtInRect(&nearHoverRect,cursor);
        bool hover = false;
        if (widthSpring.value > 1.0f && heightSpring.value > 1.0f) {
            RECT hoverRect = pillRect;
            if (frameSettings->stripMode) {
                // Padding follows the chosen sensitivity while the island is still strip-sized,
                // and eases back to the Medium margin as it opens so it can't flicker shut mid-expand.
                const float stripH = StripModeLayout::kHeight * frameSettings->sizeScale;
                const float openH = MediaLayout::kExpandedHeight * frameSettings->sizeScale;
                const float openT = Clamp((heightSpring.value - stripH) / std::max(1.0f, openH - stripH), 0.0f, 1.0f);
                const float padMul = StripModeLayout::HoverPadScale(frameSettings->stripSensitivity) * (1.0f - openT) + openT;
                const int padX = static_cast<int>(std::lround(StripModeLayout::kHoverPadX * frameSettings->sizeScale * padMul));
                const int padY = static_cast<int>(std::lround(StripModeLayout::kHoverPadY * frameSettings->sizeScale * padMul));
                hoverRect.left -= padX;
                hoverRect.right += padX;
                hoverRect.top -= padY;
                hoverRect.bottom += padY;
            }
            // Small exit hysteresis keeps the boundary from fighting the resizing spring.
            if (wasUserExpanded && !frameSettings->stripMode) InflateRect(&hoverRect, 6, 8);
            hover = PtInRect(&hoverRect, cursor) != FALSE;
        } else if (frameSettings->unhideOnHover) {
            RECT dockRect = GetIslandDockRect();
            hover = PtInRect(&dockRect, cursor) != FALSE;
        }

        bool needsRender = false;
        POINT localCursor = cursor;
        ScreenToClient(hwnd, &localCursor);
        const bool compactMic = frameSettings->quickMic && g_pillClientRect.valid &&
            g_pillClientRect.bottom-g_pillClientRect.top<=55.f*frameSettings->sizeScale && g_micDotHit.r>0.f;
        const bool micHover = compactMic && hover &&
            MicHoverLane(g_micDotHit,static_cast<float>(localCursor.x),static_cast<float>(localCursor.y),
                         g_pillClientRect.top,g_pillClientRect.bottom,frameSettings->sizeScale);
        const bool playHover=hover&&MicHoverLane(g_compactPlayHit,static_cast<float>(localCursor.x),
                                  static_cast<float>(localCursor.y),g_pillClientRect.top,g_pillClientRect.bottom,
                                  frameSettings->sizeScale);
        const bool holdCompactForMic=micHover||g_quickMicPressed||playHover||
                                     g_playerActionPress==PlayerActionPress::CompactPlay;
        if (g_quickMicHover != micHover) {
            g_quickMicHover = micHover;
            needsRender = true;
        }
        const bool holdAudioPanel=KeepAudioPanelOpen(g_liteVolumePressed!=0 && !g_volumePopupHeld,
                                                   g_litePressed.kind==LiteHitKind::MixerLevel);
        const bool eligibleHover = (hover || holdAudioPanel || g_litePressed.kind != LiteHitKind::None || now < g_liteOpenUntil) &&
            !holdCompactForMic && !g_liteDragCandidate;
        if (!eligibleHover) hoverSince = -1.0;
        else if (hoverSince < 0.0) hoverSince = now;
        const bool micApproach=compactMic&&ApproachingQuickMic(g_micDotHit,static_cast<float>(localCursor.x),frameSettings->sizeScale);
        const double dwell=std::max(frameSettings->hoverDelayMs/1000.0,micApproach?kQuickMicHoverGrace:0.0);
        const bool delayedHover = eligibleHover && (wasUserExpanded || now-hoverSince>=dwell);

        if (!hover && !holdAudioPanel && g_litePressed.kind==LiteHitKind::None && now>=g_liteOpenUntil && !g_liteDragCandidate && g_clickExpanded.load()) {
            g_clickExpanded = false;
            needsRender = true;
        }
        if (!hover && g_hoveredMediaButton.load() != -1) {
            g_hoveredMediaButton = -1;
            needsRender = true;
        }
        // Fixes windhawk-mods#4738: active playback used to count as a continuous
        // event, so the island stayed visible for as long as anything was playing
        // and kept resetting the auto-hide timer. Only the 5s window after a
        // *title* change is transient now, so the pill behaves like the clipboard
        // and battery alerts -- it surfaces, then hides again while playback
        // continues in the background.
        const bool recentTrackChange = frameSettings->mediaAutoExpand &&
                                       !MediaExpandBlocked(snapshot.media) &&
                                       primary.kind == IslandKind::Media &&
                                       snapshot.media.playing &&
                                       !snapshot.media.title.empty() &&
                                       (now - snapshot.media.titleChangedAt < 5.0);

        bool isTransientAlert = (primary.kind == IslandKind::Volume ||
                                 primary.kind == IslandKind::Brightness ||
                                 primary.kind == IslandKind::BatteryLow ||
                                 primary.kind == IslandKind::CapsLock ||
                                 primary.kind == IslandKind::Device ||
                                 primary.kind == IslandKind::MicMute ||
                                 (recentTrackChange && !g_isFullscreen.load()));

        const bool unhideGraceActive = (now < g_hotkeyUnhideUntil.load());
        const bool hoverUnhides = frameSettings->unhideOnHover && hover;

        bool currentlyHidden = false;
        if (!holdAudioPanel && !g_volumePopupHeld && !unhideGraceActive && !snapshot.timer.Visible(now)) {
            if (frameSettings->autoHideIdleSeconds == -1 && !isTransientAlert && !pinned) {
                currentlyHidden = true;
            } else if (frameSettings->autoHideIdleSeconds > 0) {
                currentlyHidden = (now - lastInteractionTime > frameSettings->autoHideIdleSeconds);
            }
        }

        bool isHoverExpanded = g_liteDragCandidate ? g_liteDragKeepExpanded :
            (holdAudioPanel || (frameSettings->expandOnHover ? (delayedHover || (eligibleHover && g_clickExpanded.load())) :
             (eligibleHover && g_clickExpanded.load())));
        if (currentlyHidden && !frameSettings->unhideOnHover) {
            isHoverExpanded = false;
        } else if (isHoverExpanded || hoverUnhides || pinned || isTransientAlert || unhideGraceActive) {
            lastInteractionTime = now;
        }

        const bool userExpanded = isHoverExpanded || pinned;
        // Only a genuinely closed island can arm the user's reset-on-reopen setting.
        // Audio events and switching between the idle and music layouts never reset a tab.
        if(!userExpanded&&!hover&&!recentTrackChange&&heightSpring.value<=55.f*frameSettings->sizeScale)
            resetTabOnNextManualOpen=true;
        if(userExpanded&&!wasUserExpanded){
            if(resetTabOnNextManualOpen&&!frameSettings->rememberLastTab&&now>=g_liteOpenUntil)
                g_idleTab.store(0,std::memory_order_relaxed);
            resetTabOnNextManualOpen=false;
        }
        wasUserExpanded=userExpanded;

        bool isHidden = false;
        if (!unhideGraceActive && !snapshot.timer.Visible(now)) {
            if (frameSettings->autoHideIdleSeconds == -1 && !isTransientAlert && !isHoverExpanded && !hoverUnhides && !pinned) {
                isHidden = true;
            } else if (frameSettings->autoHideIdleSeconds > 0) {
                if (hoverUnhides) {
                    isHidden = false;
                } else {
                    isHidden = (now - lastInteractionTime > frameSettings->autoHideIdleSeconds);
                }
            }
        }

        static bool isFullscreen = false;
        static double lastFullscreenCheck = -1.0;  // -1.0 guarantees the very first iteration checks
        if (now - lastFullscreenCheck > 0.5) {
            const bool newFullscreen = ShouldSuppressForForeground(hwnd);
            if (isFullscreen && !newFullscreen) {
                // Fullscreen ended — re-arm so the next fullscreen session
                // hides again even if the hotkey was used to reveal the
                // island this time.
                g_fullscreenOverrideVisible = false;
            }
            if (isFullscreen != newFullscreen) {
                // DWM re-plans the surface when a fullscreen app starts or stops; never trust a
                // partial update across that boundary.
                g_forceFullPaint = true;
                g_layoutDirty = true;
            }
            if (!isFullscreen && newFullscreen) g_fullscreenOverrideVisible = false;
            isFullscreen = newFullscreen;
            g_isFullscreen.store(isFullscreen, std::memory_order_relaxed);
            lastFullscreenCheck = now;
        }

        // Reclaim the top of the z-order if another always-on-top window has
        // been raised over the island. Cheap and rate-limited, and skipped
        // while the island is hidden or suppressed so it cannot un-hide itself.
        static double lastTopmostCheck = 0.0;
        if (!isFullscreen && !g_manuallyHidden.load() && !g_autoHiddenParked.load() &&
            now - lastTopmostCheck > 1.0) {
            if (IsIconic(hwnd)) ShowWindow(hwnd, SW_SHOWNOACTIVATE);
            EnsureTopmost(hwnd, &pillRect);
            lastTopmostCheck = now;
        }

        const bool micIndicatorActive = snapshot.system.micActive && frameSettings->privacyDots && frameSettings->privacyDotsMic;
        const bool camIndicatorActive = snapshot.system.cameraActive && frameSettings->privacyDots && frameSettings->privacyDotsCam;
        const bool privacyActive = micIndicatorActive || camIndicatorActive;

        // Strip mode: rest as a thin strip unless something needs the full island.
        const bool stripActive = frameSettings->stripMode && !hover && !pinned && !isTransientAlert &&
                                 !privacyActive && !snapshot.timer.Visible(now);

        // Sample GPU and network counters only while Hardware Monitor is visible.
        const bool panelVisible = !isFullscreen && (pinned || isHoverExpanded) &&
            (primary.kind==IslandKind::Idle || primary.kind==IslandKind::Media);
        const int shownPage=panelVisible?static_cast<int>(SelectedLitePage(*frameSettings)):-1;
        if(g_liteVisiblePage.exchange(shownPage)!=shownPage&&g_liteUtilityWake)SetEvent(g_liteUtilityWake);
        const int metricTabIdx = NormalizedTabIndex(*frameSettings);
        const bool onHardwareMonitorTab = (metricTabIdx == HardwareMonitorTabIndex(*frameSettings));
        const bool hwMonitorVisible = (primary.kind == IslandKind::Idle || primary.kind == IslandKind::Media) &&
            !isFullscreen && (pinned || isHoverExpanded) && onHardwareMonitorTab;

        if (frameSettings->brightness && !pollBusy && now >= nextBrightnessPoll) {
            UpdateBrightnessSnapshot();
            nextBrightnessPoll = now + 0.5;
        }

        if (!pollBusy && !stripActive && now >= nextSystemPoll) {
            UpdateSystemSnapshot(hwMonitorVisible, hwMonitorVisible);
            if (!g_endpointVolume) {
                g_volumeEndpointStale = true;  // no audio device yet, or binding failed
            }
            if (!g_micEndpointVolume) {
                g_micEndpointStale = true;  // no microphone yet, or binding failed
            }
            nextSystemPoll = now + (hwMonitorVisible ? 1.0 : 3.0);
        }

        // The measuring helpers read Settings::fontFamily (a std::wstring), so
        // they get a private copy like Render() does. Handing them g_settings by
        // reference raced LoadSettings() on Windhawk's settings thread, which
        // replaces the whole struct: a settings save landing mid-measure could
        // free the string while EnsureTextFormats was still comparing it.
        const Settings& measureSettings = *frameSettings;

        if (primary.kind == IslandKind::Idle) {
            if (!isFullscreen && (pinned || isHoverExpanded)) {
                primary.width = MediaLayout::kExpandedWidth * frameSettings->sizeScale;
                primary.height = MediaLayout::kExpandedHeight * frameSettings->sizeScale;
            } else if (primary.width > 0.0f) {
                // Collapsed: size the strip to the text it will actually render
                // (windhawk-mods#5086). ActivityForKind's 96/170px was wrong both
                // ways -- dead air around a short "9:41", and clipping on
                // "10:41:32 PM" at larger Text size.
                // The > 0 guard preserves ActivityForKind's fully-hidden case.
                primary.width =
                    renderer->MeasureIdleStrip(snapshot, measureSettings, now).totalWidth *
                    measureSettings.sizeScale;
            }
        }
        if (primary.kind == IslandKind::Media) {
            if (!isFullscreen && (pinned || (!holdCompactForMic && (isHoverExpanded || recentTrackChange)))) {
                primary.width = MediaLayout::kExpandedWidth * frameSettings->sizeScale;
                primary.height = MediaLayout::kExpandedHeight * frameSettings->sizeScale;
            } else {
                // Optional clock section on the left of the collapsed pill.
                const float clockSection = measureSettings.mediaPillClock
                    ? renderer->MeasureMediaPill(snapshot, measureSettings).sectionWidth
                    : 0.0f;
                if (frameSettings->mediaPillClock) {
                    primary.width = (MediaPillLayout::kBaseWidth + clockSection + (frameSettings->quickMic ? 12.0f : 0.0f)) * frameSettings->sizeScale;
                }
            }
        }

        if (stripActive && primary.width > 0.0f) {
            primary.width = StripModeLayout::kWidth * frameSettings->sizeScale;
            primary.height = StripModeLayout::kHeight * frameSettings->sizeScale;
            secondary.reset();
        }

        const bool fullscreenSuppressed =
            isFullscreen && !g_fullscreenOverrideVisible.load(std::memory_order_relaxed);
        // in hidden apps, don't let alerts or the mic/cam dots bring it back
        const bool appListSuppressed =
            fullscreenSuppressed && g_foregroundAppHidden.load(std::memory_order_relaxed);
        if ((fullscreenSuppressed || (isHidden && !isHoverExpanded)) && (!privacyActive || appListSuppressed) &&
            !pinned && (!isTransientAlert || appListSuppressed || (fullscreenSuppressed && recentTrackChange))) {
            primary.width = 0.0f;
            primary.height = 0.0f;
            secondary.reset();
        }

        const bool playerPage=SelectedLitePage(*frameSettings)==LitePage::Primary;
        const bool tabTransition=g_tabAnimating.load(std::memory_order_relaxed);
        const bool mediaCanvasVisible=frameSettings->media&&!stripActive&&
            (LitePower::ShowsMediaWaveform(primary,frameSettings->sizeScale,playerPage,tabTransition)||
             (secondary&&LitePower::ShowsMediaWaveform(*secondary,frameSettings->sizeScale,playerPage,tabTransition)));
        const bool mediaWaveformVisible=mediaCanvasVisible&&snapshot.media.playing;
        SetAudioCaptureNeeded(mediaWaveformVisible);

        float targetWidth = primary.width;
        float targetHeight = primary.height;
        if (secondary) {
            targetWidth = primary.width + secondary->width + 12.0f * frameSettings->sizeScale;
            targetHeight = std::max(primary.height, secondary->height);
        }

        widthSpring.target = targetWidth;
        heightSpring.target = targetHeight;

        if (justUnhidden || (unhideGraceActive && widthSpring.value < 0.5f && targetWidth > 1.0f)) {
            widthSpring.Reset(targetWidth);
            heightSpring.Reset(targetHeight);
            nudgeSpring.Reset(0.0f);
        }

        const auto currentFrame = std::chrono::steady_clock::now();
        float dt = std::chrono::duration<float>(currentFrame - previousFrame).count();
        previousFrame = currentFrame;
        dt = Clamp(dt, 0.001f, 0.050f);

        float styleStiffnessMult = 1.0f;
        float styleDampingMult = 1.0f;
        if (frameSettings->animationStyle == AnimationStyle::Smooth) {
            styleStiffnessMult = 1.0f;
            styleDampingMult = 1.35f; // Replaced by critical damping below.
        } else if (frameSettings->animationStyle == AnimationStyle::Bouncy) {
            styleStiffnessMult = 1.1f;
            styleDampingMult = 0.70f; // Underdamped, lively elasticity
        } else if (frameSettings->animationStyle == AnimationStyle::Snappy) {
            styleStiffnessMult = 1.5f;
            styleDampingMult = 1.25f; // High stiffness and quick settle
        }

        const float speed = frameSettings->animationSpeed;
        float widthStiffness = 280.0f * styleStiffnessMult;
        float widthDamping = 24.0f * styleDampingMult;
        if (targetWidth > widthSpring.value) {
            widthStiffness = 380.0f * styleStiffnessMult;
            widthDamping = 26.0f * styleDampingMult;
        } else if (targetWidth < widthSpring.value) {
            widthStiffness = 200.0f * styleStiffnessMult;
            widthDamping = 28.0f * styleDampingMult;
        }

        float heightStiffness = 280.0f * styleStiffnessMult;
        float heightDamping = 24.0f * styleDampingMult;
        if (targetHeight > heightSpring.value) {
            heightStiffness = 380.0f * styleStiffnessMult;
            heightDamping = 26.0f * styleDampingMult;
        } else if (targetHeight < heightSpring.value) {
            heightStiffness = 200.0f * styleStiffnessMult;
            heightDamping = 28.0f * styleDampingMult;
        }

        if (frameSettings->animationStyle == AnimationStyle::Smooth) {
            widthStiffness = heightStiffness = 320.f;
            widthDamping = heightDamping = 2.f * std::sqrt(320.f);
        }
        widthSpring.Step(dt * speed, widthStiffness, widthDamping);
        if (widthSpring.value < 0.0f) {
            widthSpring.value = 0.0f;
            widthSpring.velocity = 0.0f;
        }

        heightSpring.Step(dt * speed, heightStiffness, heightDamping);
        if (heightSpring.value < 0.0f) {
            heightSpring.value = 0.0f;
            heightSpring.velocity = 0.0f;
        }

        nudgeSpring.Step(dt * speed, 280.0f * styleStiffnessMult, 24.0f * styleDampingMult);

        // Tracks the live level while the flyout is closed, so opening it doesn't sweep from a stale value.
        if (snapshot.volume.active) {
            volumeBarSpring.target = static_cast<float>(snapshot.volume.percent);
        } else {
            volumeBarSpring.Reset(static_cast<float>(snapshot.system.volumePercent));
        }
        // Fixed, overdamped constants: the animation style must not make the bar overshoot.
        volumeBarSpring.Step(dt * speed, 520.0f, 46.0f);
        snapshot.volume.displayPercent = volumeBarSpring.value;

        const bool draggingOrHover = g_liteDragCandidate || hover || ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0 && PtInRect(&pillRect, cursor));

        // Ctrl+hover see-through: holding Ctrl while hovering makes the island
        // transparent and click-through in ANY state, so clicks pass through
        // to windows underneath. Releasing Ctrl or moving away restores it.
        const bool ctrlHoverCT = hover && (GetKeyState(VK_CONTROL) & 0x8000) != 0;

        SetClickThrough(hwnd, !holdAudioPanel && !g_volumePopupHeld &&
                            ((primary.kind == IslandKind::Idle && !draggingOrHover && !pinned) ||
                             stripActive || (ctrlHoverCT && !g_liteDragCandidate)));
        RouteDashboardWheel(hover && !stripActive && !ctrlHoverCT && !fullscreenSuppressed &&
                            (isHoverExpanded || pinned || g_clickExpanded.load()) &&
                            (primary.kind == IslandKind::Media || primary.kind == IslandKind::Idle));

        // Check if animating structurally
        if (std::abs(widthSpring.velocity) > 0.01f || std::abs(widthSpring.target - widthSpring.value) > 0.01f ||
            std::abs(heightSpring.velocity) > 0.01f || std::abs(heightSpring.target - heightSpring.value) > 0.01f ||
            std::abs(nudgeSpring.velocity) > 0.01f || std::abs(nudgeSpring.target - nudgeSpring.value) > 0.01f ||
            std::abs(volumeBarSpring.velocity) > 0.01f || std::abs(volumeBarSpring.target - volumeBarSpring.value) > 0.01f) {
            needsRender = true;
        }

        // Active Monitor Tracking & dynamic DPI scaling
        {
            HMONITOR currentAnchor = nullptr;
            GetAnchorWorkRect(&currentAnchor);
            const float currentDpi = GetMonitorDpiScale(currentAnchor);
            static HMONITOR s_lastAnchorMon = nullptr;
            static float s_lastDpi = 0.0f;
            if (currentAnchor != s_lastAnchorMon || currentDpi != s_lastDpi) {
                s_lastAnchorMon = currentAnchor;
                s_lastDpi = currentDpi;
                std::lock_guard lock(g_settingsMutex);
                if (g_settings.autoDpiScale) {
                    g_settings.sizeScale = g_settings.baseSizeScale * currentDpi;
                } else {
                    g_settings.sizeScale = g_settings.baseSizeScale;
                }
                g_publishedSettings = std::make_shared<const Settings>(g_settings);
                g_layoutDirty = true;
            }
        }

        // A tab transition keeps painting until its spring settles. It used to
        // request that through g_layoutDirty, which also made Render() run
        // SetWindowPos / backdrop-region upkeep on every frame of the animation.
        if (g_tabAnimating.load(std::memory_order_relaxed)) {
            if (tabBusy) {
                needsRender = true;
            } else {
                // The tab view stopped drawing mid-motion (island collapsed or an
                // alert took over); don't keep the loop spinning for it.
                g_tabAnimating.store(false, std::memory_order_relaxed);
            }
        }

        // A pointer move can be a position-only update, not a layout invalidation.
        if (g_layoutDirty.load() || g_liteDragPositionPending) {
            needsRender = true;
        }

        // Hover or pinned state changes visual elements slightly
        static bool prevHover = false;
        static bool prevPinned = false;
        if (hover != prevHover || pinned != prevPinned) {
            needsRender = true;
            prevHover = hover;
            prevPinned = pinned;
        }

        // Activities that animate continuously: the waveform bars, the marquee
        // scroll and the battery pulse. These still only want ~60Hz -- they look no
        // different above it, and they should not piggyback on whatever high Target
        // FPS the user picked for structural resize animation.
        //
        // The rate limit lives in the pacer at the bottom of the loop, not here.
        // This used to gate needsRender behind a 1/60s (16.667ms) timer and then
        // fall through to the flat 16ms idle wait, which cannot satisfy it: 16ms is
        // shorter than the gate, so the next pass failed the check and waited a
        // second time. The result was a paint roughly every 32ms -- about 31fps
        // instead of 60, which is what made playing media look choppy.
        // Media only counts as continuous while something on it is actually moving.
        //
        // ChooseActivities selects the Media pill for any *available* SMTC session,
        // playing or not, so keying off the kind alone meant a paused Spotify or a
        // browser tab with a paused video -- which can sit there for hours, since
        // browsers keep the session alive -- held the island at a 60fps render loop
        // and 1ms timer resolution indefinitely. Nothing on it moves in that state:
        // the collapsed pill draws the album art plus a row of flat bars, taking the
        // !playing branch that skips DrawWaveform entirely.
        //
        // Paused media now falls back to the ordinary change detection above (title
        // and art generation, springs, hover), so the timer is released 0.5s after
        // the last paint.
        //
        // The marquees are expanded-only, hence the hover/pinned terms. No need to
        // include recentTrackChange: it already requires snapshot.media.playing, so
        // it cannot be true while paused.
        // Checks the secondary pill too. The island can show two pills side by side,
        // so a playing media pill sitting next to a running timer or a progress ring
        // is the secondary one -- and looking only at primary left its waveform
        // frozen.
        const bool mediaAnimating=mediaCanvasVisible&&
            (snapshot.media.playing||isHoverExpanded||pinned);

        const bool continuousAnimation = mediaAnimating || primary.kind == IslandKind::BatteryLow ||
            (secondary && secondary->kind == IslandKind::BatteryLow);
        if (continuousAnimation) {
            needsRender = true;
        }

        // Battery saver also disables clock character animations.
        static double nextPowerCheck=0.0;
        if(now>=nextPowerCheck){
            nextPowerCheck=now+10.0;
            SYSTEM_POWER_STATUS power{};
            g_batterySaver=GetSystemPowerStatus(&power)&&power.SystemStatusFlag==1;
        }

        // Static privacy dots repaint only on changes. Limit the muted pulse to 15 Hz.
        static bool prevMic = false, prevCam = false, prevMute = false;
        static double nextPulse = 0;
        const bool mutedDot = frameSettings->quickMic ? snapshot.micMute.muted : MicMutedDotVisible(snapshot, *frameSettings);
        if (micIndicatorActive != prevMic || camIndicatorActive != prevCam || mutedDot != prevMute ||
            (mutedDot && micIndicatorActive && !camIndicatorActive && frameSettings->micMutedDotMode == 2 && now >= nextPulse)) {
            prevMic = micIndicatorActive;
            prevCam = camIndicatorActive;
            prevMute = mutedDot;
            nextPulse = now + 1.0 / 15.0;
            needsRender = true;
        }

        // Stop scheduling after the final neutral pose. A character selection
        // previews one reaction the next time its dashboard is visible.
        static double previewStart = -10.0, nextClockFrame = 0.0;
        const bool showReaction = !stripActive && !isHidden && !isFullscreen &&
            primary.kind == IslandKind::Idle &&
            (pinned || isHoverExpanded) && NormalizedTabIndex(*frameSettings) == 0 &&
            g_clockMotion.load() && !g_batterySaver.load() && !SystemReducedMotion();
        ClockReaction reaction;
        if (showReaction) {
            SYSTEMTIME clockTime{};
            GetLocalTime(&clockTime);
            if (g_previewClockMotion.exchange(false)) {
                previewStart = now;
                nextClockFrame = now;
            }
            reaction = ClockReaction::Sample(clockTime, now - previewStart);
        } else {
            previewStart = -10.0;
        }
        if (reaction.progress < 1.f && now >= nextClockFrame) {
            needsRender = true;
            nextClockFrame = now + 1.0 / 30.0;
        } else if (reaction.progress >= 1.f && g_clockReaction.progress < 1.f) {
            needsRender = true;
        }
        g_clockReaction = reaction;

        // Idle dashboard clock changes once a minute
        static SYSTEMTIME prevTime = {};
        const bool clockOnScreen = !stripActive &&
            (primary.kind == IslandKind::Idle ||
             (primary.kind == IslandKind::Media && frameSettings->mediaPillClock));
        if (clockOnScreen && !isHidden) {
            SYSTEMTIME local = {};
            GetLocalTime(&local);
            if (local.wMinute != prevTime.wMinute || local.wHour != prevTime.wHour ||
                local.wDay != prevTime.wDay || local.wMonth != prevTime.wMonth || local.wYear != prevTime.wYear) {
                needsRender = true;
                prevTime = local;
            }
        }

        // Text that ticks once a second: the focus timer countdown and, when Show
        // seconds is on, the clock.
        //
        // Both used to ride on a side effect. The system poll refreshed CPU load
        // every second and the change detection compared it unconditionally, so the
        // whole island repainted about once a second whether anything visible had
        // changed or not. Gating those metric comparisons on visibility removed that,
        // which left DrawTimer recomputing its m:ss from NowSeconds() on a surface
        // nothing marked dirty -- a 25 minute session sat at 25:00 until some
        // unrelated event forced a paint -- and left the seconds clock updating once
        // a minute despite its own setting promising every second.
        //
        // Keyed to the displayed value rather than to elapsed time, so each visible
        // change paints exactly once. Deliberately not folded into
        // continuousAnimation: these need one frame per second, not the 1ms timer
        // resolution that continuous animation asks for.
        int shownSecond = -1;
        const bool timerShown = primary.kind == IslandKind::Timer ||
                               (secondary && secondary->kind == IslandKind::Timer);
        if (timerShown && !stripActive && snapshot.timer.running) {
            shownSecond = snapshot.timer.SecondsLeft(now);
        } else if (clockOnScreen && frameSettings->showSeconds && !isHidden) {
            SYSTEMTIME st = {};
            GetLocalTime(&st);
            shownSecond = st.wSecond;
        }
        static int s_prevShownSecond = -1;
        if (shownSecond != s_prevShownSecond) {
            s_prevShownSecond = shownSecond;
            needsRender = true;
        }

        // Compare data snapshot to detect changes
        static uint64_t prevArtGen = 0;
        static uint64_t prevSrcIconGen = 0;
        static int prevCpu = -1;
        static int prevRam = -1;
        static int prevDisk = -1, prevDiskActivity = -2, prevGpu = -2;
        static float prevUp = -1.f, prevDown = -1.f;
        static int prevVol = -1;
        static int prevBright = -1;
        static bool prevMuted = false;
        static int prevBat = -1;
        static bool prevCharging = false;
        static std::wstring prevMediaTitle;
        static bool prevPlaying = false;

        // CPU / RAM / disk are compared only while a surface that draws them is on
        // screen. UpdateSystemSnapshot refreshes them every second and CPU load
        // essentially always differs between samples, so comparing them
        // unconditionally repainted the whole island once a second for numbers that
        // appear nowhere on the collapsed pill.
        const bool systemMetricsChanged =
            hwMonitorVisible && (snapshot.system.cpuPercent != prevCpu ||
                                     snapshot.system.memoryPercent != prevRam ||
                                     snapshot.system.diskFreePercent != prevDisk ||
                                     snapshot.system.diskActivityPercent != prevDiskActivity ||
                                     snapshot.system.gpuPercent != prevGpu ||
                                     snapshot.system.netUpMbps != prevUp ||
                                     snapshot.system.netDownMbps != prevDown);

        if (snapshot.media.artGeneration != prevArtGen ||
            snapshot.media.sourceIconGeneration != prevSrcIconGen ||
            snapshot.media.title != prevMediaTitle ||
            // Play/pause has to be in here now that the metric tick no longer
            // repaints every second as a side effect. Pausing while collapsed swaps
            // the live waveform for the static bars, and without this the frozen
            // last playing frame stayed up until some unrelated repaint came along.
            snapshot.media.playing != prevPlaying ||
            systemMetricsChanged ||
            snapshot.system.volumePercent != prevVol ||
            snapshot.system.volumeMuted != prevMuted ||
            snapshot.brightness.percent != prevBright ||
            snapshot.battery.percent != prevBat ||
            snapshot.battery.charging != prevCharging) {
            needsRender = true;
            prevArtGen = snapshot.media.artGeneration;
            prevSrcIconGen = snapshot.media.sourceIconGeneration;
            prevMediaTitle = snapshot.media.title;
            prevPlaying = snapshot.media.playing;
            prevCpu = snapshot.system.cpuPercent;
            prevRam = snapshot.system.memoryPercent;
            prevDisk = snapshot.system.diskFreePercent;
            prevDiskActivity = snapshot.system.diskActivityPercent;
            prevGpu = snapshot.system.gpuPercent;
            prevUp = snapshot.system.netUpMbps;
            prevDown = snapshot.system.netDownMbps;
            prevVol = snapshot.system.volumePercent;
            prevMuted = snapshot.system.volumeMuted;
            prevBright = snapshot.brightness.percent;
            prevBat = snapshot.battery.percent;
            prevCharging = snapshot.battery.charging;
        }

        // Track whether Ctrl+hover click-through state changed so we re-render
        static bool prevCtrlHoverCT = false;
        if (ctrlHoverCT != prevCtrlHoverCT) {
            needsRender = true;
            prevCtrlHoverCT = ctrlHoverCT;
        }

        if (needsRender) {
            // When Ctrl+hover click-through is active, reduce pill opacity so the
            // island becomes visually see-through to match the pass-through behavior.
            Settings renderSettings = *frameSettings;
            if (ctrlHoverCT) {
                renderSettings.pillOpacity = Clamp(renderSettings.pillOpacity * 0.35f, 0.15f, 0.45f);
                // The separate DWM window still blurs and can intercept clicks.
                // Sync hides it for this frame; the saved material is restored on release.
                renderSettings.backdropMaterial = BackdropMaterial::None;
            } else if (renderSettings.graphiteAutoOpacity && g_pillOpacityOverride.load() < 0) {
                const float mix = SmoothStep01((heightSpring.value / std::max(.05f, renderSettings.sizeScale) - 36.f) / 100.f);
                renderSettings.pillOpacity = 0.88f + 0.10f * mix;
            }
            // No usable backdrop (old Windows / effects off): keep the solid background.
            if (renderSettings.backdropMaterial != BackdropMaterial::None &&
                !DwmBackdrop::Available()) {
                renderSettings.backdropMaterial = BackdropMaterial::None;
            }
            renderer->Render(snapshot, renderSettings, primary, secondary,
                            widthSpring.value, heightSpring.value, nudgeSpring.value,
                            hover, pinned, now);
        }

        // --- Zero-CPU parking for auto-hidden states (idle timeout / fullscreen) ---
        // Only parks once the collapse animation has actually settled at 0,
        // so the shrink still animates before we cut over to OS-hidden.
        const bool wantsAutoHiddenPark =
            !g_manuallyHidden.load() && !pinned && !isHoverExpanded &&
            (!isTransientAlert || appListSuppressed || (fullscreenSuppressed && recentTrackChange)) &&
            (!privacyActive || appListSuppressed) && (isHidden || fullscreenSuppressed) &&
            widthSpring.value < 0.5f && heightSpring.value < 0.5f &&
            std::fabs(widthSpring.velocity) < 0.5f && std::fabs(heightSpring.velocity) < 0.5f;

        if (wantsAutoHiddenPark) {
            parkedForFullscreen = fullscreenSuppressed;
            wasAutoHiddenParked = true;
            g_autoHiddenParked = true;
            RouteDashboardWheel(false);
            ShowWindow(hwnd, SW_HIDE);
            DwmBackdrop::HideAll();
            g_forceFullPaint = true;
            SetAudioCaptureNeeded(false);
            setHighResTimer(false);
            continue;
        }

        static int monitorRate = 60;
        static double rateCheckedAt = -1e9;
        if (now-rateCheckedAt > 2.0) {
            monitorRate = ClampInt(GetMonitorRefreshRate(hwnd),30,500);
            rateCheckedAt = now;
        }
        const int configuredFps = frameSettings->targetFps <= 0 ? monitorRate : frameSettings->targetFps;
        const int targetFps = ClampInt(std::min(configuredFps, monitorRate),30,500);
        double targetFrameMs = 1000.0 / static_cast<double>(targetFps);

        // Structural animation -- the springs resizing or nudging the island -- is
        // what benefits from a high Target FPS. Continuous content does not, so once
        // the springs have settled the interval is relaxed to 60Hz and the precise
        // pacer below hits it accurately.
        //
        // std::max, not a plain assignment: a user who deliberately set Target FPS
        // to 40 should keep 40 rather than being pushed up to 60.
        const bool springsAnimating =
            std::fabs(widthSpring.value - widthSpring.target) > 0.5f ||
            std::fabs(heightSpring.value - heightSpring.target) > 0.5f ||
            std::fabs(widthSpring.velocity) > 0.5f ||
            std::fabs(heightSpring.velocity) > 0.5f ||
            std::fabs(nudgeSpring.value) > 0.5f ||
            std::fabs(nudgeSpring.velocity) > 0.5f ||
            std::fabs(volumeBarSpring.value - volumeBarSpring.target) > 0.5f ||
            std::fabs(volumeBarSpring.velocity) > 0.5f ||
            g_tabAnimating.load(std::memory_order_relaxed);

        if(continuousAnimation&&!springsAnimating && !(nearHover&&!userExpanded&&frameSettings->expandOnHover))
            targetFrameMs=std::max(targetFrameMs,LitePower::kPassiveMinFrameMs);

        // Keyed to actual animation, not to repainting.
        //
        // A single repaint does not need 1ms pacing -- it needs one frame, which the
        // pacer delivers fine at the default resolution. Only things that draw a
        // *sequence* of frames care: continuous content and spring motion.
        //
        // Keying it to needsRender was wrong twice over. Per frame it thrashed,
        // because needsRender alternates when 60Hz content runs under a higher
        // Target FPS. And with the hold added, any one-off repaint still took the
        // resolution for the full hold -- including the metric tick, which fired
        // every second, so a plain idle island requested and released it once a
        // second and held it roughly half the time with nothing moving at all.
        //
        // continuousAnimation and springsAnimating are exactly the two cases that
        // want precise frame spacing, so they drive it directly.
        if (continuousAnimation || springsAnimating) {
            lastAnimatingAt = now;
        }
        setHighResTimer(lastAnimatingAt >= 0.0 && now - lastAnimatingAt < kHighResTimerHoldSec);

        if(!needsRender){
            const DWORD wait=springsAnimating?4:nearHover?LitePower::kNearHoverWaitMs:
                             stripActive?LitePower::kStripWaitMs:LitePower::kStillWaitMs;
            MsgWaitForMultipleObjects(1,&g_stopEvent,FALSE,wait,QS_ALLINPUT);
            nextFrameTarget=std::chrono::steady_clock::now();
        }else{
            nextFrameTarget+=std::chrono::duration_cast<std::chrono::steady_clock::duration>(
                std::chrono::duration<double,std::milli>(targetFrameMs));
            const auto time=std::chrono::steady_clock::now();
            if(time<nextFrameTarget){
                const double remainingMs=std::chrono::duration<double,std::milli>(nextFrameTarget-time).count();
                WaitForSingleObject(g_stopEvent,LitePower::FrameWaitMs(remainingMs));
            }else{
                nextFrameTarget=time;
            }
        }
    }

    // Balances whichever state the loop exited in; a no-op if already released.
    setHighResTimer(false);

    if(privacyWorker.joinable())privacyWorker.join();
    if(g_privacyWake)CloseHandle(g_privacyWake);
    g_privacyWake=nullptr;
    UnbindMicEndpoint();
    UnbindVolumeEndpoint();
    if (g_diskActivityQuery) PdhCloseQuery(g_diskActivityQuery);
    g_diskActivityQuery = nullptr; g_diskActivityCounter = nullptr;
    if (g_gpuQuery) PdhCloseQuery(g_gpuQuery);
    g_gpuQuery = nullptr; g_gpuCounter = nullptr;
    if (g_netQuery) PdhCloseQuery(g_netQuery);
    g_netQuery = nullptr; g_netUpCounter = nullptr; g_netDownCounter = nullptr;
    DwmBackdrop::DestroyAll();
    renderer->Shutdown();
    DestroyWindow(hwnd);
    g_hwnd = nullptr;
    UnregisterClassW(kWindowClass, wc.hInstance);

    if (SUCCEEDED(hrCo)) {
        CoUninitialize();
    }

    return 0;
}


bool StartThreads() {
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_mediaRefreshEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_audioWake=CreateEventW(nullptr,FALSE,FALSE,nullptr);
    g_liteUtilityWake=CreateEventW(nullptr,FALSE,FALSE,nullptr);
    if (!g_stopEvent || !g_audioWake || !g_liteUtilityWake) {
        return false;
    }

    g_running = true;
    g_renderThread = CreateThread(nullptr, 0, RenderThreadProc, nullptr, 0, nullptr);
    if (!g_renderThread) {
        return false;
    }

    g_mediaThread = CreateThread(nullptr, 0, MediaThreadProc, nullptr, 0, nullptr);
    g_audioThread = CreateThread(nullptr, 0, AudioThreadProc, nullptr, 0, nullptr);
    g_keyboardThread = CreateThread(nullptr, 0, KeyboardThreadProc, nullptr, 0, &g_keyboardThreadId);
    g_mouseThread = CreateThread(nullptr, 0, MouseThreadProc, nullptr, 0, &g_mouseThreadId);
    g_liteUtilityThread = CreateThread(nullptr,0,LiteUtilityWorker,nullptr,0,nullptr);
    if(!g_liteUtilityThread||!g_mediaThread||!g_audioThread||!g_keyboardThread||!g_mouseThread)return false;

    return true;
}

void StopThreads() {
    if (g_keyboardThreadId != 0) {
        PostThreadMessageW(g_keyboardThreadId, WM_QUIT, 0, 0);
    }
    if (g_mouseThreadId != 0) {
        PostThreadMessageW(g_mouseThreadId, WM_QUIT, 0, 0);
    }
    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }
    g_running = false;

    HANDLE handles[] = {g_renderThread, g_mediaThread, g_audioThread, g_keyboardThread, g_mouseThread, g_liteUtilityThread};
    for (HANDLE handle : handles) {
        if (handle) {
            // A hung clipboard owner, menu or drag can block the UI thread.
            // The dedicated tool process exits immediately after uninit. Leave
            // shared events valid for any worker still using them until then.
            if (WaitForSingleObject(handle, 3000) != WAIT_OBJECT_0) {
                Wh_Log(L"Worker still busy on shutdown, leaving cleanup to the tool process");
                return;
            }
            CloseHandle(handle);
        }
    }

    g_renderThread = nullptr;
    g_mediaThread = nullptr;
    g_audioThread = nullptr;
    g_keyboardThread = nullptr;
    g_keyboardThreadId = 0;
    g_mouseThread = nullptr;
    g_mouseThreadId = 0;
    g_liteUtilityThread = nullptr;
    if(g_liteUtilityWake){CloseHandle(g_liteUtilityWake);g_liteUtilityWake=nullptr;}
    if(g_audioWake){CloseHandle(g_audioWake);g_audioWake=nullptr;}
    SetAudioCaptureNeeded(false);
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
    if (g_mediaRefreshEvent) {
        CloseHandle(g_mediaRefreshEvent);
        g_mediaRefreshEvent = nullptr;
    }
}


}  // namespace

BOOL WhTool_ModInit() {
    LoadSettings();

    if (!StartThreads()) {
        StopThreads();
        return FALSE;
    }

    g_layoutDirty = true;
    Wh_Log(L"Pulse Island initialized.");
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    LoadSettings();
}

void WhTool_ModUninit() {
    if (g_hwnd) {
        PostMessageW(g_hwnd, WM_CLOSE, 0, 0);
    }
    StopThreads();
    Wh_Log(L"Pulse Island unloaded.");
}

//////////////////////////////////////////////////////////////////////////////////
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
