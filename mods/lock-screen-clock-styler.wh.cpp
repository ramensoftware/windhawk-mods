// ==WindhawkMod==
// @id              lock-screen-clock-styler
// @name            Lock Screen Clock Styler
// @name:tr-TR      Kilit Ekranı Saat Özelleştirici
// @name:zh-CN      锁屏时钟样式定制
// @name:zh-TW      鎖定畫面時鐘樣式自訂
// @name:ja-JP      ロック画面の時計スタイラー
// @name:ko-KR      잠금 화면 시계 스타일러
// @name:de-DE      Sperrbildschirm-Uhr-Styler
// @name:es-ES      Personalizador del reloj de la pantalla de bloqueo
// @name:pt-BR      Personalizador de Relógio da Tela de Bloqueio
// @name:fr-FR      Personnaliseur d'horloge d'écran de verrouillage
// @name:it-IT      Personalizzatore orologio schermata di blocco
// @name:pl-PL      Stylizator zegara ekranu blokady
// @name:ru-RU      Стилизатор часов экрана блокировки
// @name:uk-UA      Стилізатор годинника екрана блокування
// @description     Customize the Windows 11 lock screen clock with modern styles, date display, and widget controls.
// @description:tr-TR Windows 11 kilit ekranı saatini modern stiller, tarih göstergesi ve widget denetimleriyle özelleştirin.
// @description:zh-CN 使用现代样式、日期显示和小组件控制来自定义 Windows 11 锁屏时钟。
// @description:zh-TW 使用現代樣式、日期顯示與小工具控制來自訂 Windows 11 鎖定畫面時鐘。
// @description:ja-JP モダンなスタイル、日付表示、ウィジェット制御で Windows 11 のロック画面の時計をカスタマイズします。
// @description:ko-KR 모던한 스타일, 날짜 표시 및 위젯 제어로 Windows 11 잠금 화면 시계를 맞춤 설정합니다.
// @description:de-DE Passen Sie die Windows 11-Sperrbildschirmuhr mit modernen Stilen, Datumsanzeige und Widget-Steuerung an.
// @description:es-ES Personaliza el reloj de la pantalla de bloqueo de Windows 11 con estilos modernos, visualización de fecha y control de widgets.
// @description:pt-BR Personalize o relógio da tela de bloqueio do Windows 11 com estilos modernos, exibição de data e controle de widgets.
// @description:fr-FR Personnalisez l'horloge de l'écran de verrouillage de Windows 11 avec des styles modernes, l'affichage de la date et le contrôle des widgets.
// @description:it-IT Personalizza l'orologio della schermata di blocco di Windows 11 con stili moderni, visualizzazione della data e controllo dei widget.
// @description:pl-PL Dostosuj zegar ekranu blokady systemu Windows 11 za pomocą nowoczesnych stylów, wyświetlania daty i kontroli widżetów.
// @description:ru-RU Настройте часы экрана блокировки Windows 11 с современными стилями, отображением даты и управлением виджетами.
// @description:uk-UA Налаштуйте годинник екрана блокування Windows 11 за допомогою сучасних стилів, відображення дати та керування віджетами.
// @version         3.2.0
// @author          ali0zdas
// @github          https://github.com/ali0zdas
// @twitter         https://twitter.com/ali0zdas
// @homepage        https://aliozdas.is-a.dev/windhawk-mod-lock-screen-clock-styler/
// @donateUrl       https://github.com/sponsors/ali0zdas
// @license         GPL-3.0-only
// @include         LockApp.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lpowrprof -ldwrite -ld2d1
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Lock Screen Clock Styler

Customize and enhance the Windows 11 lock screen clock with modern designs, frosted glass panels, dynamic date capsules, and clean layout controls.

🤝 Contributing & Feedback: [GitHub repository](https://github.com/ali0zdas/windhawk-mod-lock-screen-clock-styler)

## Screenshots:
| Style | Preview |
| :---: | :---: |
| Retro Pixel / LED Matrix | ![Retro Pixel](https://raw.githubusercontent.com/ali0zdas/windhawk-mod-lock-screen-clock-styler/main/screenshots/retro%20pixel%20v3.2.png) |
| macOS Liquid Glass Styles (Stencil, Rails, Tall) | ![macOS Liquid Glass Styles](https://raw.githubusercontent.com/ali0zdas/windhawk-mod-lock-screen-clock-styler/main/screenshots/macos%20styles.png) |
| Vertical Stack Styles (Pixel, Dual Weight, Heavy Impact) | ![Vertical Stack Styles](https://raw.githubusercontent.com/ali0zdas/windhawk-mod-lock-screen-clock-styler/main/screenshots/vertical%20styles%20v3.2.png) |
| Minimalist Clocks (Sonoma, Outline Split, Dual-Weight) | ![Minimalist Clocks](https://raw.githubusercontent.com/ali0zdas/windhawk-mod-lock-screen-clock-styler/main/screenshots/sonoma%20v3.2.png) |
| Flip Clock Styles (Classic, Modern) | ![Flip Clock Styles](https://raw.githubusercontent.com/ali0zdas/windhawk-mod-lock-screen-clock-styler/main/screenshots/flip%20clock%20styles%20v3.2.png) |
| ANSI Shadow (Terminal ASCII) | ![ANSI Shadow](https://raw.githubusercontent.com/ali0zdas/windhawk-mod-lock-screen-clock-styler/main/screenshots/ansi%20shadow%20v3.2.png) |
| Cyberpunk Sci-Fi HUD | ![Cyberpunk Sci-Fi HUD](https://raw.githubusercontent.com/ali0zdas/windhawk-mod-lock-screen-clock-styler/main/screenshots/cyberpunk%20hud%20v3.2.png) |

## Features:
- **Multiple Distinct Clock Styles:** 14 distinct styles including Retro Pixel, 3 macOS Liquid Glass styles (Stencil, Rails, Tall / Stretch), 3 Vertical Stack styles (Pixel, Dual Weight, Heavy Impact), 3 Minimalist Clocks (Sonoma, Outline Split, Dual-Weight Horizontal), Modern & Classic Flip Clocks, ANSI Shadow (Terminal ASCII), and Cyberpunk Sci-Fi HUD.
- **Adjustable Liquid Glass Engine:** GPU-accelerated Composition backdrop blur, color saturation, luminance lift, inner caustic bevel, cutout drop shadows, and specular rim highlights for Minimalist Clocks, all 3 macOS Liquid Glass styles, and Vertical Stack Clocks — plus adjustable vertical stretch and stroke weight.
- **Per-Theme Customizations:** Dedicated settings groups for each theme family — curated color palettes (plus custom `#RGB` / `#RRGGBB` / `#AARRGGBB` hex values via Windhawk's Advanced raw settings), built-in Windows fonts, font weight, drop-shadow toggles, LED dot shapes, backplate/card opacity, and HUD/terminal header bars.
- **Lightweight & Thread-Safe:** Native XAML injection without XAML Diagnostics TAP, ensuring minimal CPU overhead.
- **Show Seconds Toggle:** Theme-aware live seconds display (`Automatic`, `Always Show`, or `Always Hide` — now also supported on Modern & Classic Flip Clocks and macOS Liquid Glass styles).
- **Flexible Date Formatting:** Choose from Western (`Saturday, Dec 12` / `Saturday, December 12`), European (`Saturday, 12 Dec` / `Saturday, 12 December`), Compact, or Windows system date formats — or enter any custom `GetDateFormatW` pattern in Windhawk's Advanced raw settings.
- **Default Windows 11 Clock Resize & Reposition:** In `Default Windows 11 Clock` mode, use `Clock Size`, `Clock Position & Alignment`, and `Vertical` / `Horizontal Offset` to freely scale and move the native lock screen clock without replacing its look.
- **Extensive Customization:** Font size, vertical & horizontal offsets, screen alignments, date capsule, battery status, and default widget visibility are fully customizable via settings.

## Security Note:
This mod exclusively targets `LockApp.exe`. It does not inject into or interfere with `LogonUI.exe` or `winlogon.exe` in the Secure Desktop, preventing any system lockup or logon security risks.

## 🤝 Contributing & Feedback:
Feedback, bug reports, and theme suggestions are warmly welcomed! If you'd like to suggest a new clock style, report an issue, or contribute code, feel free to visit the [GitHub repository](https://github.com/ali0zdas/windhawk-mod-lock-screen-clock-styler) and open an issue or pull request.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- clockStyle: pixel
  $name: "🎨 Clock Style"
  $name:tr-TR: "🎨 Saat Tasarım Stili"
  $name:zh-CN: "🎨 时钟样式"
  $name:zh-TW: "🎨 時鐘樣式"
  $name:ru-RU: "🎨 Стиль часов"
  $name:de-DE: "🎨 Uhrstil"
  $name:es-ES: "🎨 Estilo de reloj"
  $name:pt-BR: "🎨 Estilo do relógio"
  $name:fr-FR: "🎨 Style d'horloge"
  $name:it-IT: "🎨 Stile orologio"
  $name:pl-PL: "🎨 Styl zegara"
  $name:ja-JP: "🎨 時計スタイル"
  $name:ko-KR: "🎨 시계 스타일"
  $name:uk-UA: "🎨 Стиль годинника"
  $description: "The clock style to display on the lock screen."
  $description:tr-TR: "Kilit ekranında görüntülenecek saat stili."
  $description:zh-CN: "要在锁屏上显示的时钟样式。"
  $description:zh-TW: "要在鎖定畫面上顯示的時鐘樣式。"
  $description:ru-RU: "Стиль часов для отображения на экране блокировки."
  $description:de-DE: "Der auf dem Sperrbildschirm anzuzeigende Uhrstil."
  $description:es-ES: "El estilo de reloj que se mostrará en la pantalla de bloqueo."
  $description:pt-BR: "O estilo de relógio a ser exibido na tela de bloqueio."
  $description:fr-FR: "Le style d'horloge à afficher sur l'écran de verrouillage."
  $description:it-IT: "Lo stile dell'orologio da visualizzare nella schermata di blocco."
  $description:pl-PL: "Styl zegara do wyświetlenia na ekranie blokady."
  $description:ja-JP: "ロック画面に表示する時計のスタイル。"
  $description:ko-KR: "잠금 화면에 표시할 시계 스타일입니다."
  $description:uk-UA: "Стиль годинника для відображення на екрані блокування."
  $options:
    - pixel: "Retro Pixel / LED Dot Matrix"
    - macosStencil: "macOS Stencil (Liquid Glass)"
    - macosRails: "macOS Rails (Liquid Glass)"
    - macosTall: "macOS Tall / Stretch (Liquid Glass)"
    - macos: "Minimalist Clocks"
    - vertical: "Vertical Clocks"
    - flip: "Modern Flip Clock"
    - vintage: "Classic Flip Clock"
    - ansiShadow: "ANSI Shadow (Terminal ASCII)"
    - cyberpunk: "Cyberpunk Sci-Fi HUD Terminal"
    - defaultOnly: "Default Windows 11 Clock (Resize & Reposition)"
  $options:tr-TR:
    - pixel: "Retro Pixel / LED Dot Matrix"
    - macosStencil: "macOS Stencil (Liquid Glass)"
    - macosRails: "macOS Rails (Liquid Glass)"
    - macosTall: "macOS Tall / Stretch (Liquid Glass)"
    - macos: "Minimalist Clocks"
    - vertical: "Vertical Clocks"
    - flip: "Modern Flip Clock"
    - vintage: "Classic Flip Clock"
    - ansiShadow: "ANSI Shadow (Terminal ASCII)"
    - cyberpunk: "Cyberpunk Sci-Fi HUD Terminal"
    - defaultOnly: "Varsayılan Windows 11 Saati (Boyut & Konum)"
  $options:zh-CN:
    - pixel: "Retro Pixel / LED Dot Matrix"
    - macosStencil: "macOS Stencil (Liquid Glass)"
    - macosRails: "macOS Rails (Liquid Glass)"
    - macosTall: "macOS Tall / Stretch (Liquid Glass)"
    - macos: "Minimalist Clocks"
    - vertical: "Vertical Clocks"
    - flip: "Modern Flip Clock"
    - vintage: "Classic Flip Clock"
    - ansiShadow: "ANSI Shadow (Terminal ASCII)"
    - cyberpunk: "Cyberpunk Sci-Fi HUD Terminal"
    - defaultOnly: "默认 Windows 11 时钟（可调大小与位置）"
  $options:zh-TW:
    - pixel: "Retro Pixel / LED Dot Matrix"
    - macosStencil: "macOS Stencil (Liquid Glass)"
    - macosRails: "macOS Rails (Liquid Glass)"
    - macosTall: "macOS Tall / Stretch (Liquid Glass)"
    - macos: "Minimalist Clocks"
    - vertical: "Vertical Clocks"
    - flip: "Modern Flip Clock"
    - vintage: "Classic Flip Clock"
    - ansiShadow: "ANSI Shadow (Terminal ASCII)"
    - cyberpunk: "Cyberpunk Sci-Fi HUD Terminal"
    - defaultOnly: "預設 Windows 11 時鐘（可調大小與位置）"
  $options:ru-RU:
    - pixel: "Retro Pixel / LED Dot Matrix"
    - macosStencil: "macOS Stencil (Liquid Glass)"
    - macosRails: "macOS Rails (Liquid Glass)"
    - macosTall: "macOS Tall / Stretch (Liquid Glass)"
    - macos: "Minimalist Clocks"
    - vertical: "Vertical Clocks"
    - flip: "Modern Flip Clock"
    - vintage: "Classic Flip Clock"
    - ansiShadow: "ANSI Shadow (Terminal ASCII)"
    - cyberpunk: "Cyberpunk Sci-Fi HUD Terminal"
    - defaultOnly: "Стандартные часы Windows 11 (размер и позиция)"
  $options:de-DE:
    - pixel: "Retro Pixel / LED Dot Matrix"
    - macosStencil: "macOS Stencil (Liquid Glass)"
    - macosRails: "macOS Rails (Liquid Glass)"
    - macosTall: "macOS Tall / Stretch (Liquid Glass)"
    - macos: "Minimalist Clocks"
    - vertical: "Vertical Clocks"
    - flip: "Modern Flip Clock"
    - vintage: "Classic Flip Clock"
    - ansiShadow: "ANSI Shadow (Terminal ASCII)"
    - cyberpunk: "Cyberpunk Sci-Fi HUD Terminal"
    - defaultOnly: "Standard-Windows-11-Uhr (Größe & Position)"
  $options:es-ES:
    - pixel: "Retro Pixel / LED Dot Matrix"
    - macosStencil: "macOS Stencil (Liquid Glass)"
    - macosRails: "macOS Rails (Liquid Glass)"
    - macosTall: "macOS Tall / Stretch (Liquid Glass)"
    - macos: "Minimalist Clocks"
    - vertical: "Vertical Clocks"
    - flip: "Modern Flip Clock"
    - vintage: "Classic Flip Clock"
    - ansiShadow: "ANSI Shadow (Terminal ASCII)"
    - cyberpunk: "Cyberpunk Sci-Fi HUD Terminal"
    - defaultOnly: "Reloj predeterminado de Windows 11 (tamaño y posición)"
  $options:pt-BR:
    - pixel: "Retro Pixel / LED Dot Matrix"
    - macosStencil: "macOS Stencil (Liquid Glass)"
    - macosRails: "macOS Rails (Liquid Glass)"
    - macosTall: "macOS Tall / Stretch (Liquid Glass)"
    - macos: "Minimalist Clocks"
    - vertical: "Vertical Clocks"
    - flip: "Modern Flip Clock"
    - vintage: "Classic Flip Clock"
    - ansiShadow: "ANSI Shadow (Terminal ASCII)"
    - cyberpunk: "Cyberpunk Sci-Fi HUD Terminal"
    - defaultOnly: "Relógio padrão do Windows 11 (tamanho e posição)"
  $options:fr-FR:
    - pixel: "Retro Pixel / LED Dot Matrix"
    - macosStencil: "macOS Stencil (Liquid Glass)"
    - macosRails: "macOS Rails (Liquid Glass)"
    - macosTall: "macOS Tall / Stretch (Liquid Glass)"
    - macos: "Minimalist Clocks"
    - vertical: "Vertical Clocks"
    - flip: "Modern Flip Clock"
    - vintage: "Classic Flip Clock"
    - ansiShadow: "ANSI Shadow (Terminal ASCII)"
    - cyberpunk: "Cyberpunk Sci-Fi HUD Terminal"
    - defaultOnly: "Horloge Windows 11 par défaut (taille et position)"
  $options:it-IT:
    - pixel: "Retro Pixel / LED Dot Matrix"
    - macosStencil: "macOS Stencil (Liquid Glass)"
    - macosRails: "macOS Rails (Liquid Glass)"
    - macosTall: "macOS Tall / Stretch (Liquid Glass)"
    - macos: "Minimalist Clocks"
    - vertical: "Vertical Clocks"
    - flip: "Modern Flip Clock"
    - vintage: "Classic Flip Clock"
    - ansiShadow: "ANSI Shadow (Terminal ASCII)"
    - cyberpunk: "Cyberpunk Sci-Fi HUD Terminal"
    - defaultOnly: "Orologio predefinito di Windows 11 (dimensione e posizione)"
  $options:pl-PL:
    - pixel: "Retro Pixel / LED Dot Matrix"
    - macosStencil: "macOS Stencil (Liquid Glass)"
    - macosRails: "macOS Rails (Liquid Glass)"
    - macosTall: "macOS Tall / Stretch (Liquid Glass)"
    - macos: "Minimalist Clocks"
    - vertical: "Vertical Clocks"
    - flip: "Modern Flip Clock"
    - vintage: "Classic Flip Clock"
    - ansiShadow: "ANSI Shadow (Terminal ASCII)"
    - cyberpunk: "Cyberpunk Sci-Fi HUD Terminal"
    - defaultOnly: "Domyślny zegar Windows 11 (rozmiar i pozycja)"
  $options:ja-JP:
    - pixel: "Retro Pixel / LED Dot Matrix"
    - macosStencil: "macOS Stencil (Liquid Glass)"
    - macosRails: "macOS Rails (Liquid Glass)"
    - macosTall: "macOS Tall / Stretch (Liquid Glass)"
    - macos: "Minimalist Clocks"
    - vertical: "Vertical Clocks"
    - flip: "Modern Flip Clock"
    - vintage: "Classic Flip Clock"
    - ansiShadow: "ANSI Shadow (Terminal ASCII)"
    - cyberpunk: "Cyberpunk Sci-Fi HUD Terminal"
    - defaultOnly: "Windows 11 標準の時計（サイズ・位置調整）"
  $options:ko-KR:
    - pixel: "Retro Pixel / LED Dot Matrix"
    - macosStencil: "macOS Stencil (Liquid Glass)"
    - macosRails: "macOS Rails (Liquid Glass)"
    - macosTall: "macOS Tall / Stretch (Liquid Glass)"
    - macos: "Minimalist Clocks"
    - vertical: "Vertical Clocks"
    - flip: "Modern Flip Clock"
    - vintage: "Classic Flip Clock"
    - ansiShadow: "ANSI Shadow (Terminal ASCII)"
    - cyberpunk: "Cyberpunk Sci-Fi HUD Terminal"
    - defaultOnly: "기본 Windows 11 시계 (크기 및 위치 조정)"
  $options:uk-UA:
    - pixel: "Retro Pixel / LED Dot Matrix"
    - macosStencil: "macOS Stencil (Liquid Glass)"
    - macosRails: "macOS Rails (Liquid Glass)"
    - macosTall: "macOS Tall / Stretch (Liquid Glass)"
    - macos: "Minimalist Clocks"
    - vertical: "Vertical Clocks"
    - flip: "Modern Flip Clock"
    - vintage: "Classic Flip Clock"
    - ansiShadow: "ANSI Shadow (Terminal ASCII)"
    - cyberpunk: "Cyberpunk Sci-Fi HUD Terminal"
    - defaultOnly: "Стандартний годинник Windows 11 (розмір і позиція)"
- timeFormat: auto
  $name: "🕒 Time Format"
  $name:tr-TR: "🕒 Saat Formatı"
  $name:zh-CN: "🕒 时间格式"
  $name:zh-TW: "🕒 時間格式"
  $name:ru-RU: "🕒 Формат времени"
  $name:de-DE: "🕒 Zeitformat"
  $name:es-ES: "🕒 Formato de hora"
  $name:pt-BR: "🕒 Formato de hora"
  $name:fr-FR: "🕒 Format de l'heure"
  $name:it-IT: "🕒 Formato ora"
  $name:pl-PL: "🕒 Format czasu"
  $name:ja-JP: "🕒 時刻の形式"
  $name:ko-KR: "🕒 시간 형식"
  $name:uk-UA: "🕒 Формат часу"
  $description: "Select automatic Windows system format, 24-hour format, or 12-hour format with AM/PM indicator."
  $description:tr-TR: "Otomatik Windows sistem formatı, 24 saat formatı veya AM/PM göstergeli 12 saat formatı seçimi."
  $description:zh-CN: "选择自动跟随 Windows 系统格式、24 小时制或带有 AM/PM 指示器的 12 小时制。"
  $description:zh-TW: "選擇自動依循 Windows 系統格式、24 小時制或帶有 AM/PM 指示器的 12 小時制。"
  $description:ru-RU: "Выберите автоматический системный формат Windows, 24-часовой или 12-часовой формат с индикатором AM/PM."
  $description:de-DE: "Wählen Sie das automatische Windows-Systemformat, das 24-Stunden-Format oder das 12-Stunden-Format mit AM/PM-Anzeige."
  $description:es-ES: "Selecciona el formato automático del sistema Windows, el formato de 24 horas o el de 12 horas con indicador AM/PM."
  $description:pt-BR: "Selecione o formato automático do sistema Windows, 24 horas ou 12 horas com indicador AM/PM."
  $description:fr-FR: "Sélectionnez le format automatique de Windows, le format 24 heures ou le format 12 heures avec indicateur AM/PM."
  $description:it-IT: "Seleziona il formato automatico di Windows, il formato a 24 ore o a 12 ore con indicatore AM/PM."
  $description:pl-PL: "Wybierz automatyczny format systemu Windows, format 24-godzinny lub 12-godzinny ze wskaźnikiem AM/PM."
  $description:ja-JP: "Windows のシステム既定形式（自動）、24時間表示、または午前/午後（AM/PM）付きの12時間表示を選択します。"
  $description:ko-KR: "Windows 시스템 기본 형식(자동), 24시간 형식 또는 오전/오후(AM/PM) 표시가 있는 12시간 형식을 선택합니다."
  $description:uk-UA: "Виберіть автоматичний системний формат Windows, 24-годинний або 12-годинний формат з індикатором AM/PM."
  $options:
    - auto: "Automatic (Windows Default)"
    - 24h: "24-Hour (14:30)"
    - 12h: "12-Hour AM/PM (02:30 PM)"
  $options:tr-TR:
    - auto: "Otomatik (Windows Varsayılanı)"
    - 24h: "24 Saat (14:30)"
    - 12h: "12 Saat AM/PM (02:30 PM)"
  $options:zh-CN:
    - auto: "自动（Windows 默认）"
    - 24h: "24 小时制 (14:30)"
    - 12h: "12 小时制 AM/PM (02:30 PM)"
  $options:zh-TW:
    - auto: "自動（Windows 預設）"
    - 24h: "24 小時制 (14:30)"
    - 12h: "12 小時制 AM/PM (02:30 PM)"
  $options:ru-RU:
    - auto: "Автоматически (как в Windows)"
    - 24h: "24-часовой (14:30)"
    - 12h: "12-часовой AM/PM (02:30 PM)"
  $options:de-DE:
    - auto: "Automatisch (Windows-Standard)"
    - 24h: "24-Stunden (14:30)"
    - 12h: "12-Stunden AM/PM (02:30 PM)"
  $options:es-ES:
    - auto: "Automático (Predeterminado de Windows)"
    - 24h: "24 horas (14:30)"
    - 12h: "12 horas AM/PM (02:30 PM)"
  $options:pt-BR:
    - auto: "Automático (Padrão do Windows)"
    - 24h: "24 horas (14:30)"
    - 12h: "12 horas AM/PM (02:30 PM)"
  $options:fr-FR:
    - auto: "Automatique (Par défaut Windows)"
    - 24h: "24 heures (14:30)"
    - 12h: "12 heures AM/PM (02:30 PM)"
  $options:it-IT:
    - auto: "Automatico (Predefinito di Windows)"
    - 24h: "24 ore (14:30)"
    - 12h: "12 ore AM/PM (02:30 PM)"
  $options:pl-PL:
    - auto: "Automatycznie (Domyślne systemu Windows)"
    - 24h: "24-godzinny (14:30)"
    - 12h: "12-godzinny AM/PM (02:30 PM)"
  $options:ja-JP:
    - auto: "自動（Windows の既定値）"
    - 24h: "24時間表示 (14:30)"
    - 12h: "12時間表示 AM/PM (02:30 PM)"
  $options:ko-KR:
    - auto: "자동 (Windows 기본값)"
    - 24h: "24시간 형식 (14:30)"
    - 12h: "12시간 형식 AM/PM (02:30 PM)"
  $options:uk-UA:
    - auto: "Автоматично (За замовчуванням Windows)"
    - 24h: "24-годинний (14:30)"
    - 12h: "12-годинний AM/PM (02:30 PM)"
- showSeconds: auto
  $name: "⏱️ Show Seconds"
  $name:tr-TR: "⏱️ Saniyeyi Göster"
  $name:zh-CN: "⏱️ 显示秒数"
  $name:zh-TW: "⏱️ 顯示秒數"
  $name:ru-RU: "⏱️ Показывать секунды"
  $name:de-DE: "⏱️ Sekunden anzeigen"
  $name:es-ES: "⏱️ Mostrar segundos"
  $name:pt-BR: "⏱️ Mostrar segundos"
  $name:fr-FR: "⏱️ Afficher les secondes"
  $name:it-IT: "⏱️ Mostra secondi"
  $name:pl-PL: "⏱️ Pokaż sekundy"
  $name:ja-JP: "⏱️ 秒を表示"
  $name:ko-KR: "⏱️ 초 표시"
  $name:uk-UA: "⏱️ Показувати секунди"
  $description: "Controls live seconds display. Automatic follows the theme default (off for Minimalist Sonoma, macOS Liquid Glass styles, flip clocks, and vertical stack styles; on for Retro Pixel, ANSI Shadow, and Cyberpunk HUD). Choose Always Show to enable seconds on flip clocks and macOS styles."
  $description:tr-TR: "Canlı saniye görünümünü ayarlar. Otomatik seçeneği tema varsayılanını kullanır (Minimalist Sonoma, macOS Liquid Glass stilleri, flip saatler ve dikey yığın stilleri için kapalı; Retro Pixel, ANSI Shadow ve Cyberpunk HUD için açık). Flip ve macOS stillerinde saniye için Her Zaman Göster'i seçin."
  $description:zh-CN: "控制实时秒数显示。“自动”将使用主题默认值（Minimalist Sonoma、macOS Liquid Glass 样式、翻页时钟和垂直堆叠样式默认关闭；Retro Pixel、ANSI Shadow 和 Cyberpunk HUD 默认开启）。选择“始终显示”可在翻页时钟和 macOS 样式中启用秒数。"
  $description:zh-TW: "控制即時秒數顯示。「自動」將使用佈景主題預設值（Minimalist Sonoma、macOS Liquid Glass 樣式、翻頁時鐘與垂直堆疊樣式預設關閉；Retro Pixel、ANSI Shadow 與 Cyberpunk HUD 預設開啟）。選擇「一律顯示」即可在翻頁時鐘與 macOS 樣式中啟用秒數。"
  $description:ru-RU: "Управляет отображением секунд в реальном времени. «Автоматически» использует значение темы (выкл. для Minimalist Sonoma, стилей macOS Liquid Glass, перекидных и вертикальных часов; вкл. для Retro Pixel, ANSI Shadow и Cyberpunk HUD). Выберите «Всегда показывать» для секунд на перекидных и macOS часах."
  $description:de-DE: "Steuert die Live-Sekundenanzeige. „Automatisch“ verwendet den Design-Standard (aus für Minimalist Sonoma, macOS Liquid Glass-Stile, Klappuhren und vertikale Stile; ein für Retro Pixel, ANSI Shadow und Cyberpunk HUD). Wählen Sie „Immer anzeigen“, um Sekunden bei Klapp- und macOS-Uhren zu aktivieren."
  $description:es-ES: "Controla la visualización de segundos en vivo. Automático usa el valor predeterminado del tema (desactivado para Minimalist Sonoma, estilos macOS Liquid Glass, relojes flip y estilos verticales; activado para Retro Pixel, ANSI Shadow y Cyberpunk HUD). Elige Mostrar siempre para ver segundos en flip y macOS."
  $description:pt-BR: "Controla a exibição de segundos ao vivo. Automático usa o padrão do tema (desactivado para Minimalist Sonoma, estilos macOS Liquid Glass, relógios flip e estilos verticais; ativado para Retro Pixel, ANSI Shadow e Cyberpunk HUD). Escolha Sempre mostrar para exibir segundos nos estilos flip e macOS."
  $description:fr-FR: "Contrôle l'affichage des secondes en direct. Automatique utilise le paramètre par défaut du thème (désactivé pour Minimalist Sonoma, les styles macOS Liquid Glass, les horloges à volets et les styles verticaux ; activé pour Retro Pixel, ANSI Shadow et Cyberpunk HUD). Choisissez Toujours afficher pour les activer."
  $description:it-IT: "Controlla la visualizzazione dei secondi in tempo reale. Automatico usa il valore predefinito del tema (disattivato per Minimalist Sonoma, stili macOS Liquid Glass, orologi flip e stili verticali; attivato per Retro Pixel, ANSI Shadow e Cyberpunk HUD). Scegli Mostra sempre per abilitarli su flip e macOS."
  $description:pl-PL: "Steruje wyświetlaniem sekund na żywo. Opcja „Automatycznie” używa ustawienia domyślnego motywu (wyłączone dla Minimalist Sonoma, stylów macOS Liquid Glass, zegarów klapkowych i stylów pionowych; włączone dla Retro Pixel, ANSI Shadow i Cyberpunk HUD). Wybierz „Zawsze pokazuj”, aby włączyć sekundy."
  $description:ja-JP: "リアルタイムの秒表示を制御します。「自動」はテーマの既定値を使用します（Minimalist Sonoma、macOS Liquid Glass スタイル、フリップ時計、垂直スタックではオフ、Retro Pixel、ANSI Shadow、Cyberpunk HUD ではオン）。「常に表示」でフリップ時計や macOS スタイルでも秒を表示できます。"
  $description:ko-KR: "실시간 초 표시를 제어합니다. '자동'은 테마 기본값을 사용합니다(Minimalist Sonoma, macOS Liquid Glass 스타일, 플립 시계, 세로 스택 스타일은 꺼짐, Retro Pixel, ANSI Shadow, Cyberpunk HUD는 켜짐). 플립 및 macOS 스타일에서 초를 보려면 '항상 표시'를 선택하세요."
  $description:uk-UA: "Керує відображенням секунд у реальному часі. «Автоматично» використовує налаштування теми (вимк. для Minimalist Sonoma, стилів macOS Liquid Glass, перекидних і вертикальних годинників; увімк. для Retro Pixel, ANSI Shadow та Cyberpunk HUD). Оберіть «Завжди показувати», щоб увімкнути секунди."
  $options:
    - auto: "Automatic (Theme Default)"
    - on: "Always Show"
    - off: "Always Hide"
  $options:tr-TR:
    - auto: "Otomatik (Tema Varsayılanı)"
    - on: "Her Zaman Göster"
    - off: "Her Zaman Gizle"
  $options:zh-CN:
    - auto: "自动（主题默认）"
    - on: "始终显示"
    - off: "始终隐藏"
  $options:zh-TW:
    - auto: "自動（佈景主題預設）"
    - on: "一律顯示"
    - off: "一律隱藏"
  $options:ru-RU:
    - auto: "Автоматически (по умолчанию темы)"
    - on: "Всегда показывать"
    - off: "Всегда скрывать"
  $options:de-DE:
    - auto: "Automatisch (Design-Standard)"
    - on: "Immer anzeigen"
    - off: "Immer ausblenden"
  $options:es-ES:
    - auto: "Automático (Predeterminado del tema)"
    - on: "Mostrar siempre"
    - off: "Ocultar siempre"
  $options:pt-BR:
    - auto: "Automático (Padrão do tema)"
    - on: "Sempre mostrar"
    - off: "Sempre ocultar"
  $options:fr-FR:
    - auto: "Automatique (Par défaut du thème)"
    - on: "Toujours afficher"
    - off: "Toujours masquer"
  $options:it-IT:
    - auto: "Automatico (Predefinito del tema)"
    - on: "Mostra sempre"
    - off: "Nascondi sempre"
  $options:pl-PL:
    - auto: "Automatycznie (Domyślne motywu)"
    - on: "Zawsze pokazuj"
    - off: "Zawsze ukrywaj"
  $options:ja-JP:
    - auto: "自動（テーマの既定値）"
    - on: "常に表示"
    - off: "常に非表示"
  $options:ko-KR:
    - auto: "자동 (테마 기본값)"
    - on: "항상 표시"
    - off: "항상 숨기기"
  $options:uk-UA:
    - auto: "Автоматично (За замовчуванням теми)"
    - on: "Завжди показувати"
    - off: "Завжди приховувати"
- clockFontSize: 0
  $name: "📏 Clock Size"
  $name:tr-TR: "📏 Saat Boyutu"
  $name:zh-CN: "📏 时钟大小"
  $name:zh-TW: "📏 時鐘大小"
  $name:ru-RU: "📏 Размер часов"
  $name:de-DE: "📏 Uhrgröße"
  $name:es-ES: "📏 Tamaño del reloj"
  $name:pt-BR: "📏 Tamanho do relógio"
  $name:fr-FR: "📏 Taille de l'horloge"
  $name:it-IT: "📏 Dimensione orologio"
  $name:pl-PL: "📏 Rozmiar zegara"
  $name:ja-JP: "📏 時計のサイズ"
  $name:ko-KR: "📏 시계 크기"
  $name:uk-UA: "📏 Розмір годинника"
  $description: "Base size of the clock (0 uses the theme default; 20 to 300 sets a custom size). In Default Windows 11 Clock mode, this scales the native clock percentage (100 = original size)."
  $description:tr-TR: "Saatin temel boyutu (0 tema varsayılanını kullanır; 20 ile 300 arası özel boyut belirler). Varsayılan Windows 11 Saati modunda saati yüzde olarak ölçekler (100 = orijinal boyut)."
  $description:zh-CN: "时钟的基本大小（0 使用主题默认值；20 到 300 可自定义大小）。在默认 Windows 11 时钟模式下按百分比缩放（100 = 原始大小）。"
  $description:zh-TW: "時鐘的基本大小（0 使用佈景主題預設值；20 到 300 可自訂大小）。在預設 Windows 11 時鐘模式下按百分比縮放（100 = 原始大小）。"
  $description:ru-RU: "Базовый размер часов (0 — по умолчанию темы; от 20 до 300 — пользовательский размер). В режиме стандартных часов Windows 11 задаёт масштаб в процентах (100 = исходный размер)."
  $description:de-DE: "Basisgröße der Uhr (0 nutzt den Design-Standard; 20 bis 300 legt eine eigene Größe fest). Im Modus „Standard-Windows-11-Uhr“ skaliert dies prozentual (100 = Originalgröße)."
  $description:es-ES: "Tamaño base del reloj (0 usa el valor predeterminado del tema; 20 a 300 define un tamaño personalizado). En el modo de reloj predeterminado de Windows 11, escala el tamaño en porcentaje (100 = original)."
  $description:pt-BR: "Tamanho base do relógio (0 usa o padrão do tema; 20 a 300 define um tamanho personalizado). No modo relógio padrão do Windows 11, escala em porcentagem (100 = tamanho original)."
  $description:fr-FR: "Taille de base de l'horloge (0 utilise la valeur par défaut du thème ; 20 à 300 définit une taille personnalisée). En mode Horloge Windows 11 par défaut, définit l'échelle en pourcentage (100 = taille d'origine)."
  $description:it-IT: "Dimensione di base dell'orologio (0 usa il valore predefinito del tema; da 20 a 300 imposta una dimensione personalizzata). In modalità Orologio predefinito Windows 11 scala in percentuale (100 = dimensione originale)."
  $description:pl-PL: "Podstawowy rozmiar zegara (0 używa domyślnej wartości motywu; od 20 do 300 ustawia własny rozmiar). W trybie domyślnego zegara Windows 11 skaluje procentowo (100 = oryginalny rozmiar)."
  $description:ja-JP: "時計の基本サイズ（0 はテーマの既定値、20〜300 でカスタムサイズを設定）。Windows 11 標準の時計モードでは倍率（100 = 元のサイズ）として適用されます。"
  $description:ko-KR: "시계의 기본 크기입니다 (0은 테마 기본값 사용, 20~300으로 사용자 지정 크기 설정). 기본 Windows 11 시계 모드에서는 비율(%)로 크기를 조절합니다 (100 = 원래 크기)."
  $description:uk-UA: "Базовий розмір годинника (0 — за замовчуванням теми; від 20 до 300 — власний розмір). У режимі стандартного годинника Windows 11 масштабує у відсотках (100 = початковий розмір)."
- clockAlignment: auto
  $name: "📍 Clock Position & Alignment"
  $name:tr-TR: "📍 Saat Konumu ve Hizalaması"
  $name:zh-CN: "📍 时钟位置与对齐"
  $name:zh-TW: "📍 時鐘位置與對齊"
  $name:ru-RU: "📍 Положение и выравнивание часов"
  $name:de-DE: "📍 Position & Ausrichtung der Uhr"
  $name:es-ES: "📍 Posición y alineación del reloj"
  $name:pt-BR: "📍 Posição e alinhamento do relógio"
  $name:fr-FR: "📍 Position et alignement de l'horloge"
  $name:it-IT: "📍 Posizione e allineamento orologio"
  $name:pl-PL: "📍 Pozycja i wyrównanie zegara"
  $name:ja-JP: "📍 時計の位置と配置"
  $name:ko-KR: "📍 시계 위치 및 정렬"
  $name:uk-UA: "📍 Розташування та вирівнювання годинника"
  $description: "Alignment and layout of the clock on screen. Automatic uses the theme default (bottom-left for Minimalist Sonoma, middle-left for Dual-Weight Horizontal, top-center for Outline Split and macOS Liquid Glass styles, center for other styles)."
  $description:tr-TR: "Saatin ekrandaki yerleşim ve hizalaması. Otomatik seçeneği tema varsayılanını kullanır (Minimalist Sonoma için sol alt, Dual-Weight Horizontal için orta sol, Outline Split ve macOS Liquid Glass stilleri için üst orta, diğer stiller için merkez)."
  $description:zh-CN: "时钟在屏幕上的对齐与布局。“自动”将使用主题默认值（Minimalist Sonoma 为左下角，Dual-Weight Horizontal 为左中，Outline Split 与 macOS Liquid Glass 样式为顶部居中，其他样式为居中）。"
  $description:zh-TW: "時鐘在螢幕上的對齊與版面配置。「自動」將使用佈景主題預設值（Minimalist Sonoma 為左下角，Dual-Weight Horizontal 為左中，Outline Split 與 macOS Liquid Glass 樣式為頂部置中，其他樣式為置中）。"
  $description:ru-RU: "Выравнивание и расположение часов на экране. «Автоматически» использует настройки темы (слева внизу для Minimalist Sonoma, слева по центру для Dual-Weight Horizontal, сверху по центру для Outline Split и стилей macOS Liquid Glass, по центру для остальных)."
  $description:de-DE: "Ausrichtung und Anordnung der Uhr auf dem Bildschirm. „Automatisch“ nutzt den Design-Standard (unten links für Minimalist Sonoma, mittig links für Dual-Weight Horizontal, oben mittig für Outline Split und macOS Liquid Glass-Stile, mittig für andere)."
  $description:es-ES: "Alineación y diseño del reloj en pantalla. Automático usa el predeterminado del tema (abajo a la izquierda para Minimalist Sonoma, centro izquierda para Dual-Weight Horizontal, arriba al centro para Outline Split y estilos macOS Liquid Glass, centro para otros)."
  $description:pt-BR: "Alinhamento e layout do relógio na tela. Automático usa o padrão do tema (canto inferior esquerdo para Minimalist Sonoma, meio à esquerda para Dual-Weight Horizontal, topo centralizado para Outline Split e estilos macOS Liquid Glass, centro para outros)."
  $description:fr-FR: "Alignement et disposition de l'horloge à l'écran. Automatique utilise le style par défaut (en bas à gauche pour Minimalist Sonoma, au milieu à gauche pour Dual-Weight Horizontal, en haut au centre pour Outline Split et macOS Liquid Glass, centré pour les autres)."
  $description:it-IT: "Allineamento e layout dell'orologio sullo schermo. Automatico usa il predefinito del tema (in basso a sinistra per Minimalist Sonoma, al centro a sinistra per Dual-Weight Horizontal, in alto al centro per Outline Split e gli stili macOS Liquid Glass, centrato per gli altri)."
  $description:pl-PL: "Wyrównanie i układ zegara na ekranie. „Automatycznie” używa domyślnego motywu (lewy dolny róg dla Minimalist Sonoma, środek lewej krawędzi dla Dual-Weight Horizontal, góra środek dla Outline Split i stylów macOS Liquid Glass, środek dla pozostałych)."
  $description:ja-JP: "画面上の時計の配置とレイアウト。「自動」はテーマの既定値を使用します（Minimalist Sonoma は左下、Dual-Weight Horizontal は左中央、Outline Split と macOS Liquid Glass スタイルは上部中央、その他のスタイルは中央）。"
  $description:ko-KR: "화면에서 시계의 정렬 및 레이아웃입니다. '자동'은 테마 기본값을 사용합니다(Minimalist Sonoma는 왼쪽 하단, Dual-Weight Horizontal은 왼쪽 중앙, Outline Split 및 macOS Liquid Glass 스타일은 상단 중앙, 기타 스타일은 중앙)."
  $description:uk-UA: "Вирівнювання та розташування годинника на екрані. «Автоматично» використовує налаштування теми (внизу ліворуч для Minimalist Sonoma, ліворуч по центру для Dual-Weight Horizontal, зверху по центру для Outline Split і стилів macOS Liquid Glass, по центру для інших)."
  $options:
    - auto: "Automatic (Theme Default)"
    - topLeft: "Top-Left"
    - topCenter: "Top-Center (macOS Style)"
    - topRight: "Top-Right"
    - left: "Middle-Left"
    - center: "Center"
    - right: "Middle-Right"
    - bottomLeft: "Bottom-Left (Sonoma Style)"
    - bottomCenter: "Bottom-Center"
    - bottomRight: "Bottom-Right"
  $options:tr-TR:
    - auto: "Otomatik (Tema Varsayılanı)"
    - topLeft: "Sol Üst"
    - topCenter: "Üst Orta (macOS Stili)"
    - topRight: "Sağ Üst"
    - left: "Orta Sol"
    - center: "Merkez"
    - right: "Orta Sağ"
    - bottomLeft: "Sol Alt (Sonoma Stili)"
    - bottomCenter: "Alt Orta"
    - bottomRight: "Sağ Alt"
  $options:zh-CN:
    - auto: "自动（主题默认）"
    - topLeft: "左上角"
    - topCenter: "顶部居中（macOS 样式）"
    - topRight: "右上角"
    - left: "左侧居中"
    - center: "屏幕居中"
    - right: "右侧居中"
    - bottomLeft: "左下角（Sonoma 样式）"
    - bottomCenter: "底部居中"
    - bottomRight: "右下角"
  $options:zh-TW:
    - auto: "自動（佈景主題預設）"
    - topLeft: "左上角"
    - topCenter: "頂部置中（macOS 樣式）"
    - topRight: "右上角"
    - left: "左側置中"
    - center: "螢幕置中"
    - right: "右側置中"
    - bottomLeft: "左下角（Sonoma 樣式）"
    - bottomCenter: "底部置中"
    - bottomRight: "右下角"
  $options:ru-RU:
    - auto: "Автоматически (по умолчанию темы)"
    - topLeft: "Сверху слева"
    - topCenter: "Сверху по центру (стиль macOS)"
    - topRight: "Сверху справа"
    - left: "По центру слева"
    - center: "По центру экрана"
    - right: "По центру справа"
    - bottomLeft: "Снизу слева (стиль Sonoma)"
    - bottomCenter: "Снизу по центру"
    - bottomRight: "Снизу справа"
  $options:de-DE:
    - auto: "Automatisch (Design-Standard)"
    - topLeft: "Oben links"
    - topCenter: "Oben mittig (macOS-Stil)"
    - topRight: "Oben rechts"
    - left: "Mitte links"
    - center: "Bildschirmmitte"
    - right: "Mitte rechts"
    - bottomLeft: "Unten links (Sonoma-Stil)"
    - bottomCenter: "Unten mittig"
    - bottomRight: "Unten rechts"
  $options:es-ES:
    - auto: "Automático (predeterminado del tema)"
    - topLeft: "Arriba a la izquierda"
    - topCenter: "Arriba al centro (estilo macOS)"
    - topRight: "Arriba a la derecha"
    - left: "Centro izquierda"
    - center: "Centro de la pantalla"
    - right: "Centro derecha"
    - bottomLeft: "Abajo a la izquierda (estilo Sonoma)"
    - bottomCenter: "Abajo al centro"
    - bottomRight: "Abajo a la derecha"
  $options:pt-BR:
    - auto: "Automático (padrão do tema)"
    - topLeft: "Canto superior esquerdo"
    - topCenter: "Topo centralizado (estilo macOS)"
    - topRight: "Canto superior direito"
    - left: "Centro à esquerda"
    - center: "Centro da tela"
    - right: "Centro à direita"
    - bottomLeft: "Canto inferior esquerdo (estilo Sonoma)"
    - bottomCenter: "Base centralizada"
    - bottomRight: "Canto inferior direito"
  $options:fr-FR:
    - auto: "Automatique (par défaut)"
    - topLeft: "En haut à gauche"
    - topCenter: "En haut au centre (style macOS)"
    - topRight: "En haut à droite"
    - left: "Milieu gauche"
    - center: "Centre de l'écran"
    - right: "Milieu droit"
    - bottomLeft: "En bas à gauche (style Sonoma)"
    - bottomCenter: "En bas au centre"
    - bottomRight: "En bas à droite"
  $options:it-IT:
    - auto: "Automatico (predefinito del tema)"
    - topLeft: "In alto a sinistra"
    - topCenter: "In alto al centro (stile macOS)"
    - topRight: "In alto a destra"
    - left: "Centro sinistra"
    - center: "Centro dello schermo"
    - right: "Centro destra"
    - bottomLeft: "In basso a sinistra (stile Sonoma)"
    - bottomCenter: "In basso al centro"
    - bottomRight: "In basso a destra"
  $options:pl-PL:
    - auto: "Automatycznie (domyślne motywu)"
    - topLeft: "Lewy górny róg"
    - topCenter: "Góra środek (styl macOS)"
    - topRight: "Prawy górny róg"
    - left: "Środek po lewej"
    - center: "Środek ekranu"
    - right: "Środek po prawej"
    - bottomLeft: "Lewy dolny róg (styl Sonoma)"
    - bottomCenter: "Dół środek"
    - bottomRight: "Prawy dolny róg"
  $options:ja-JP:
    - auto: "自動（テーマの既定値）"
    - topLeft: "左上"
    - topCenter: "上部中央（macOS スタイル）"
    - topRight: "右上"
    - left: "左中央"
    - center: "画面中央"
    - right: "右中央"
    - bottomLeft: "左下（Sonoma スタイル）"
    - bottomCenter: "下部中央"
    - bottomRight: "右下"
  $options:ko-KR:
    - auto: "자동 (테마 기본값)"
    - topLeft: "왼쪽 상단"
    - topCenter: "상단 중앙 (macOS 스타일)"
    - topRight: "오른쪽 상단"
    - left: "왼쪽 중앙"
    - center: "화면 중앙"
    - right: "오른쪽 중앙"
    - bottomLeft: "왼쪽 하단 (Sonoma 스타일)"
    - bottomCenter: "하단 중앙"
    - bottomRight: "오른쪽 하단"
  $options:uk-UA:
    - auto: "Автоматично (за замовчуванням теми)"
    - topLeft: "Зверху ліворуч"
    - topCenter: "Зверху по центру (стиль macOS)"
    - topRight: "Зверху праворуч"
    - left: "По центру ліворуч"
    - center: "По центру екрана"
    - right: "По центру праворуч"
    - bottomLeft: "Внизу ліворуч (стиль Sonoma)"
    - bottomCenter: "Внизу по центру"
    - bottomRight: "Внизу праворуч"
- verticalOffset: 0
  $name: "↕️ Vertical Offset (px)"
  $name:tr-TR: "↕️ Dikey Konum Ofseti (px)"
  $name:zh-CN: "↕️ 垂直偏移 (px)"
  $name:zh-TW: "↕️ 垂直位移 (px)"
  $name:ru-RU: "↕️ Вертикальное смещение (пикс.)"
  $name:de-DE: "↕️ Vertikaler Versatz (px)"
  $name:es-ES: "↕️ Desplazamiento vertical (px)"
  $name:pt-BR: "↕️ Deslocamento vertical (px)"
  $name:fr-FR: "↕️ Décalage vertical (px)"
  $name:it-IT: "↕️ Offset verticale (px)"
  $name:pl-PL: "↕️ Przesunięcie pionowe (px)"
  $name:ja-JP: "↕️ 垂直オフセット (px)"
  $name:ko-KR: "↕️ 세로 오프셋 (px)"
  $name:uk-UA: "↕️ Вертикальний зсув (пікс.)"
  $description: "Shifts the clock vertically (-400 to +600). Out-of-range values are clamped."
  $description:tr-TR: "Saati dikey olarak kaydırır (-400 ile +600 arası). Aralık dışı değerler sınırlandırılır."
  $description:zh-CN: "在垂直方向上移动时钟（-400 到 +600）。超出范围的值将被限制。"
  $description:zh-TW: "在垂直方向上位移時鐘（-400 到 +600）。超出範圍的數值將被限制。"
  $description:ru-RU: "Смещает часы по вертикали (от -400 до +600). Значения вне диапазона ограничиваются."
  $description:de-DE: "Verschiebt die Uhr vertikal (-400 bis +600). Werte außerhalb des Bereichs werden begrenzt."
  $description:es-ES: "Desplaza el reloj verticalmente (-400 a +600). Los valores fuera de rango se limitan."
  $description:pt-BR: "Desloca o relógio verticalmente (-400 a +600). Valores fora do intervalo são ajustados."
  $description:fr-FR: "Décale l'horloge verticalement (-400 à +600). Les valeurs hors limites sont ajustées."
  $description:it-IT: "Sposta l'orologio verticalmente (da -400 a +600). I valori fuori intervallo vengono limitati."
  $description:pl-PL: "Przesuwa zegar w pionie (od -400 do +600). Wartości spoza zakresu są ograniczane."
  $description:ja-JP: "時計を垂直方向に移動します（-400〜+600）。範囲外の値は制限されます。"
  $description:ko-KR: "시계를 세로 방향으로 이동합니다(-400~+600). 범위를 벗어난 값은 제한됩니다."
  $description:uk-UA: "Зсуває годинник по вертикалі (від -400 до +600). Значення за межами діапазону обмежуються."
- horizontalOffset: 0
  $name: "↔️ Horizontal Offset (px)"
  $name:tr-TR: "↔️ Yatay Konum Ofseti (px)"
  $name:zh-CN: "↔️ 水平偏移 (px)"
  $name:zh-TW: "↔️ 水平位移 (px)"
  $name:ru-RU: "↔️ Горизонтальное смещение (пикс.)"
  $name:de-DE: "↔️ Horizontaler Versatz (px)"
  $name:es-ES: "↔️ Desplazamiento horizontal (px)"
  $name:pt-BR: "↔️ Deslocamento horizontal (px)"
  $name:fr-FR: "↔️ Décalage horizontal (px)"
  $name:it-IT: "↔️ Offset orizzontale (px)"
  $name:pl-PL: "↔️ Przesunięcie poziome (px)"
  $name:ja-JP: "↔️ 水平オフセット (px)"
  $name:ko-KR: "↔️ 가로 오프셋 (px)"
  $name:uk-UA: "↔️ Горизонтальний зсув (пікс.)"
  $description: "Shifts the clock horizontally (-600 to +600). Out-of-range values are clamped."
  $description:tr-TR: "Saati yatay olarak kaydırır (-600 ile +600 arası). Aralık dışı değerler sınırlandırılır."
  $description:zh-CN: "在水平方向上移动时钟（-600 到 +600）。超出范围的值将被限制。"
  $description:zh-TW: "在水平方向上位移時鐘（-600 到 +600）。超出範圍的數值將被限制。"
  $description:ru-RU: "Смещает часы по горизонтали (от -600 до +600). Значения вне диапазона ограничиваются."
  $description:de-DE: "Verschiebt die Uhr horizontal (-600 bis +600). Werte außerhalb des Bereichs werden begrenzt."
  $description:es-ES: "Desplaza el reloj horizontalmente (-600 a +600). Los valores fuera de rango se limitan."
  $description:pt-BR: "Desloca o relógio horizontalmente (-600 a +600). Valores fora do intervalo são ajustados."
  $description:fr-FR: "Décale l'horloge horizontalement (-600 à +600). Les valeurs hors limites sont ajustées."
  $description:it-IT: "Sposta l'orologio orizzontalmente (da -600 a +600). I valori fuori intervallo vengono limitati."
  $description:pl-PL: "Przesuwa zegar w poziomie (od -600 do +600). Wartości spoza zakresu są ograniczane."
  $description:ja-JP: "時計を水平方向に移動します（-600〜+600）。範囲外の値は制限されます。"
  $description:ko-KR: "시계를 가로 방향으로 이동합니다(-600~+600). 범위를 벗어난 값은 제한됩니다."
  $description:uk-UA: "Зсуває годинник по горизонталі (від -600 до +600). Значення за межами діапазону обмежуються."
- showDateCapsule: true
  $name: "📅 Show Date Display"
  $name:tr-TR: "📅 Tarih Göstergesini Göster"
  $name:zh-CN: "📅 显示日期"
  $name:zh-TW: "📅 顯示日期"
  $name:ru-RU: "📅 Показывать дату"
  $name:de-DE: "📅 Datum anzeigen"
  $name:es-ES: "📅 Mostrar fecha"
  $name:pt-BR: "📅 Mostrar data"
  $name:fr-FR: "📅 Afficher la date"
  $name:it-IT: "📅 Mostra data"
  $name:pl-PL: "📅 Pokaż datę"
  $name:ja-JP: "📅 日付を表示"
  $name:ko-KR: "📅 날짜 표시"
  $name:uk-UA: "📅 Показувати дату"
  $description: "Displays the date and weekday (above or below the clock)."
  $description:tr-TR: "Tarih ve gün göstergesini görüntüler (saatin üstünde veya altında)."
  $description:zh-CN: "显示日期和星期几（位于时钟上方或下方）。"
  $description:zh-TW: "顯示日期與星期（位於時鐘上方或下方）。"
  $description:ru-RU: "Отображает дату и день недели (над или под часами)."
  $description:de-DE: "Zeigt das Datum und den Wochentag an (über oder unter der Uhr)."
  $description:es-ES: "Muestra la fecha y el día de la semana (encima o debajo del reloj)."
  $description:pt-BR: "Exibe a data e o dia da semana (acima ou abaixo do relógio)."
  $description:fr-FR: "Affiche la date et le jour de la semaine (au-dessus ou en dessous de l'horloge)."
  $description:it-IT: "Visualizza la data e il giorno della settimana (sopra o sotto l'orologio)."
  $description:pl-PL: "Wyświetla datę i dzień tygodnia (nad lub pod zegarem)."
  $description:ja-JP: "日付と曜日を表示します（時計の上または下）。"
  $description:ko-KR: "날짜와 요일을 표시합니다(시계 위 또는 아래)."
  $description:uk-UA: "Відображає дату та день тижня (над або під годинником)."
- dateFormat: auto
  $name: "🗓️ Date Format"
  $name:tr-TR: "🗓️ Tarih Formatı"
  $name:zh-CN: "🗓️ 日期格式"
  $name:zh-TW: "🗓️ 日期格式"
  $name:ru-RU: "🗓️ Формат даты"
  $name:de-DE: "🗓️ Datumsformat"
  $name:es-ES: "🗓️ Formato de fecha"
  $name:pt-BR: "🗓️ Formato de data"
  $name:fr-FR: "🗓️ Format de date"
  $name:it-IT: "🗓️ Formato data"
  $name:pl-PL: "🗓️ Format daty"
  $name:ja-JP: "🗓️ 日付形式"
  $name:ko-KR: "🗓️ 날짜 형식"
  $name:uk-UA: "🗓️ Формат дати"
  $description: "Controls how the date is formatted on custom clock styles. Advanced users can also enter any custom Windows date pattern (e.g. 'dddd, MMM d') in Advanced raw settings."
  $description:tr-TR: "Özel saat stillerinde tarihin nasıl biçimlendirileceğini belirler. İleri düzey kullanıcılar Gelişmiş ham ayarlarda özel bir Windows tarih deseni (ör. 'dddd, MMM d') girebilir."
  $description:zh-CN: "控制自定义时钟样式上的日期格式。高级用户也可在高级原始设置中输入自定义 Windows 日期模式（如 'dddd, MMM d'）。"
  $description:zh-TW: "控制自訂時鐘樣式上的日期格式。進階使用者也可在進階原始設定中輸入自訂 Windows 日期模式（例如 'dddd, MMM d'）。"
  $description:ru-RU: "Определяет формат даты для пользовательских стилей часов. В расширенных настройках можно указать свой шаблон Windows (напр., 'dddd, MMM d')."
  $description:de-DE: "Legt das Datumsformat für benutzerdefinierte Uhrstile fest. Fortgeschrittene können in den erweiterten Roh-Einstellungen auch ein eigenes Windows-Muster (z. B. 'dddd, MMM d') eingeben."
  $description:es-ES: "Controla el formato de fecha en los estilos de reloj personalizados. También puedes escribir un patrón personalizado de Windows (p. ej. 'dddd, MMM d') en la configuración avanzada."
  $description:pt-BR: "Controla o formato da data nos estilos de relógio personalizados. Usuários avançados também podem inserir um padrão personalizado do Windows (ex.: 'dddd, MMM d') nas configurações avançadas."
  $description:fr-FR: "Définit le format de la date sur les styles personnalisés. Les utilisateurs avancés peuvent saisir un motif Windows personnalisé (ex. 'dddd, MMM d') dans les paramètres avancés."
  $description:it-IT: "Controlla il formato della data sugli stili personalizzati. Gli utenti avanzati possono anche inserire un pattern Windows personalizzato (es. 'dddd, MMM d') nelle impostazioni avanzate."
  $description:pl-PL: "Określa format daty w niestandardowych stylach zegara. W zaawansowanych ustawieniach można także wpisać własny wzorzec Windows (np. 'dddd, MMM d')."
  $description:ja-JP: "カスタム時計スタイルの日付形式を設定します。詳細設定の生データから独自の Windows 日付パターン（例: 'dddd, MMM d'）を指定することもできます。"
  $description:ko-KR: "사용자 지정 시계 스타일의 날짜 형식을 설정합니다. 고급 원시 설정에서 원하는 Windows 날짜 패턴(예: 'dddd, MMM d')을 직접 입력할 수도 있습니다."
  $description:uk-UA: "Визначає формат дати для власних стилів годинника. У розширених налаштуваннях можна також ввести власний шаблон Windows (напр., 'dddd, MMM d')."
  $options:
    - auto: "Automatic (Theme Default)"
    - usShort: "Western Short Month (Saturday, Dec 12)"
    - usLong: "Western Full Month (Saturday, December 12)"
    - euShort: "European Short Month (Saturday, 12 Dec)"
    - euLong: "European Full Month (Saturday, 12 December)"
    - compact: "Compact (Sat, Dec 12)"
    - systemLongNoYear: "Windows Long Date (No Year)"
    - systemLong: "Windows Long Date (With Year)"
    - systemShort: "Windows Short Date (Numeric)"
  $options:tr-TR:
    - auto: "Otomatik (Tema Varsayılanı)"
    - usShort: "Batı Kısa Ay (Saturday, Dec 12)"
    - usLong: "Batı Uzun Ay (Saturday, December 12)"
    - euShort: "Avrupa Kısa Ay (Saturday, 12 Dec)"
    - euLong: "Avrupa Uzun Ay (Saturday, 12 December)"
    - compact: "Kompakt (Sat, Dec 12)"
    - systemLongNoYear: "Windows Uzun Tarih (Yılsız)"
    - systemLong: "Windows Uzun Tarih (Yıllı)"
    - systemShort: "Windows Kısa Tarih (Sayısal)"
  $options:zh-CN:
    - auto: "自动（主题默认）"
    - usShort: "美式缩写月份 (Saturday, Dec 12)"
    - usLong: "美式完整月份 (Saturday, December 12)"
    - euShort: "欧式缩写月份 (Saturday, 12 Dec)"
    - euLong: "欧式完整月份 (Saturday, 12 December)"
    - compact: "紧凑格式 (Sat, Dec 12)"
    - systemLongNoYear: "Windows 长日期（无年份）"
    - systemLong: "Windows 长日期（含年份）"
    - systemShort: "Windows 短日期（数字）"
  $options:zh-TW:
    - auto: "自動（佈景主題預設）"
    - usShort: "美式縮寫月份 (Saturday, Dec 12)"
    - usLong: "美式完整月份 (Saturday, December 12)"
    - euShort: "歐式縮寫月份 (Saturday, 12 Dec)"
    - euLong: "歐式完整月份 (Saturday, 12 December)"
    - compact: "精簡格式 (Sat, Dec 12)"
    - systemLongNoYear: "Windows 長日期（無年份）"
    - systemLong: "Windows 長日期（含年份）"
    - systemShort: "Windows 短日期（數字）"
  $options:ru-RU:
    - auto: "Автоматически (по умолчанию темы)"
    - usShort: "Западный краткий месяц (Saturday, Dec 12)"
    - usLong: "Западный полный месяц (Saturday, December 12)"
    - euShort: "Европейский краткий месяц (Saturday, 12 Dec)"
    - euLong: "Европейский полный месяц (Saturday, 12 December)"
    - compact: "Компактный (Sat, Dec 12)"
    - systemLongNoYear: "Длинная дата Windows (без года)"
    - systemLong: "Длинная дата Windows (с годом)"
    - systemShort: "Краткая дата Windows (числовая)"
  $options:de-DE:
    - auto: "Automatisch (Design-Standard)"
    - usShort: "US / Kurzmonat (Saturday, Dec 12)"
    - usLong: "US / Voller Monat (Saturday, December 12)"
    - euShort: "Europäisch Kurzmonat (Saturday, 12 Dec)"
    - euLong: "Europäisch Voller Monat (Saturday, 12 December)"
    - compact: "Kompakt (Sat, Dec 12)"
    - systemLongNoYear: "Windows Langes Datum (ohne Jahr)"
    - systemLong: "Windows Langes Datum (mit Jahr)"
    - systemShort: "Windows Kurzes Datum (numerisch)"
  $options:es-ES:
    - auto: "Automático (predeterminado del tema)"
    - usShort: "Occidental mes corto (Saturday, Dec 12)"
    - usLong: "Occidental mes completo (Saturday, December 12)"
    - euShort: "Europeo mes corto (Saturday, 12 Dec)"
    - euLong: "Europeo mes completo (Saturday, 12 December)"
    - compact: "Compacto (Sat, Dec 12)"
    - systemLongNoYear: "Fecha larga de Windows (sin año)"
    - systemLong: "Fecha larga de Windows (con año)"
    - systemShort: "Fecha corta de Windows (numérica)"
  $options:pt-BR:
    - auto: "Automático (padrão do tema)"
    - usShort: "Ocidental mês curto (Saturday, Dec 12)"
    - usLong: "Ocidental mês completo (Saturday, December 12)"
    - euShort: "Europeu mês curto (Saturday, 12 Dec)"
    - euLong: "Europeu mês completo (Saturday, 12 December)"
    - compact: "Compacto (Sat, Dec 12)"
    - systemLongNoYear: "Data longa do Windows (sem ano)"
    - systemLong: "Data longa do Windows (com ano)"
    - systemShort: "Data curta do Windows (numérica)"
  $options:fr-FR:
    - auto: "Automatique (par défaut du thème)"
    - usShort: "Occidental mois court (Saturday, Dec 12)"
    - usLong: "Occidental mois complet (Saturday, December 12)"
    - euShort: "Européen mois court (Saturday, 12 Dec)"
    - euLong: "Européen mois complet (Saturday, 12 December)"
    - compact: "Compact (Sat, Dec 12)"
    - systemLongNoYear: "Date longue Windows (sans année)"
    - systemLong: "Date longue Windows (avec année)"
    - systemShort: "Date courte Windows (numérique)"
  $options:it-IT:
    - auto: "Automatico (predefinito del tema)"
    - usShort: "Occidentale mese breve (Saturday, Dec 12)"
    - usLong: "Occidentale mese completo (Saturday, December 12)"
    - euShort: "Europeo mese breve (Saturday, 12 Dec)"
    - euLong: "Europeo mese completo (Saturday, 12 December)"
    - compact: "Compatto (Sat, Dec 12)"
    - systemLongNoYear: "Data lunga Windows (senza anno)"
    - systemLong: "Data lunga Windows (con anno)"
    - systemShort: "Data breve Windows (numerica)"
  $options:pl-PL:
    - auto: "Automatycznie (domyślne motywu)"
    - usShort: "Zachodni krótki miesiąc (Saturday, Dec 12)"
    - usLong: "Zachodni pełny miesiąc (Saturday, December 12)"
    - euShort: "Europejski krótki miesiąc (Saturday, 12 Dec)"
    - euLong: "Europejski pełny miesiąc (Saturday, 12 December)"
    - compact: "Kompaktowy (Sat, Dec 12)"
    - systemLongNoYear: "Długa data Windows (bez roku)"
    - systemLong: "Długa data Windows (z rokiem)"
    - systemShort: "Krótka data Windows (liczbowa)"
  $options:ja-JP:
    - auto: "自動（テーマの既定値）"
    - usShort: "欧米式・月省略 (Saturday, Dec 12)"
    - usLong: "欧米式・月フル (Saturday, December 12)"
    - euShort: "欧州式・月省略 (Saturday, 12 Dec)"
    - euLong: "欧州式・月フル (Saturday, 12 December)"
    - compact: "コンパクト (Sat, Dec 12)"
    - systemLongNoYear: "Windows 長い日付（年なし）"
    - systemLong: "Windows 長い日付（年あり）"
    - systemShort: "Windows 短い日付（数値）"
  $options:ko-KR:
    - auto: "자동 (테마 기본값)"
    - usShort: "서구식 짧은 월 (Saturday, Dec 12)"
    - usLong: "서구식 전체 월 (Saturday, December 12)"
    - euShort: "유럽식 짧은 월 (Saturday, 12 Dec)"
    - euLong: "유럽식 전체 월 (Saturday, 12 December)"
    - compact: "간략히 (Sat, Dec 12)"
    - systemLongNoYear: "Windows 긴 날짜 (연도 제외)"
    - systemLong: "Windows 긴 날짜 (연도 포함)"
    - systemShort: "Windows 짧은 날짜 (숫자)"
  $options:uk-UA:
    - auto: "Автоматично (за замовчуванням теми)"
    - usShort: "Західний короткий місяць (Saturday, Dec 12)"
    - usLong: "Західний повний місяць (Saturday, December 12)"
    - euShort: "Європейський короткий місяць (Saturday, 12 Dec)"
    - euLong: "Європейський повний місяць (Saturday, 12 December)"
    - compact: "Компактний (Sat, Dec 12)"
    - systemLongNoYear: "Довга дата Windows (без року)"
    - systemLong: "Довга дата Windows (з роком)"
    - systemShort: "Коротка дата Windows (числова)"
- hideDefaultWidgets: true
  $name: "🧩 Hide Default Widgets"
  $name:tr-TR: "🧩 Varsayılan Widget'ları Gizle"
  $name:zh-CN: "🧩 隐藏默认小组件"
  $name:zh-TW: "🧩 隱藏預設小工具"
  $name:ru-RU: "🧩 Скрыть стандартные виджеты"
  $name:de-DE: "🧩 Standard-Widgets ausblenden"
  $name:es-ES: "🧩 Ocultar widgets predeterminados"
  $name:pt-BR: "🧩 Ocultar widgets padrão"
  $name:fr-FR: "🧩 Masquer les widgets par défaut"
  $name:it-IT: "🧩 Nascondi widget predefiniti"
  $name:pl-PL: "🧩 Ukryj domyślne widżety"
  $name:ja-JP: "🧩 デフォルトのウィジェットを非表示にする"
  $name:ko-KR: "🧩 기본 위젯 숨기기"
  $name:uk-UA: "🧩 Приховати стандартні віджети"
  $description: "Hides MSN weather, sports, and news widget areas on the lock screen for a clean layout (enabled by default)."
  $description:tr-TR: "Daha sade bir görünüm için kilit ekranındaki MSN hava durumu, spor ve haber widget alanını gizler (varsayılan olarak açıktır)."
  $description:zh-CN: "隐藏锁屏上的 MSN 天气、体育和新闻小组件区域以保持界面简洁（默认开启）。"
  $description:zh-TW: "隱藏鎖定畫面上的 MSN 天氣、運動與新聞小工具區域以保持版面簡潔（預設啟用）。"
  $description:ru-RU: "Скрывает области виджетов погоды MSN, спорта и новостей на экране блокировки для чистого вида (включено по умолчанию)."
  $description:de-DE: "Blendet MSN-Wetter-, Sport- und Nachrichten-Widgets auf dem Sperrbildschirm für ein aufgeräumtes Layout aus (standardmäßig aktiviert)."
  $description:es-ES: "Oculta las áreas de widgets de clima, deportes y noticias de MSN en la pantalla de bloqueo para un diseño limpio (activado por defecto)."
  $description:pt-BR: "Oculta as áreas de widgets de clima, esportes e notícias do MSN na tela de bloqueio para um visual limpo (ativado por padrão)."
  $description:fr-FR: "Masque les zones de widgets météo, sports et actualités MSN sur l'écran de verrouillage pour un affichage épuré (activé par défaut)."
  $description:it-IT: "Nasconde le aree dei widget meteo, sport e notizie MSN nella schermata di blocco per un layout pulito (abilitato per impostazione predefinita)."
  $description:pl-PL: "Ukrywa obszary widżetów pogody MSN, wiadomości i sportu na ekranie blokady dla czystego wyglądu (domyślnie włączone)."
  $description:ja-JP: "すっきりとした表示のため、ロック画面上の MSN 天気、スポーツ、ニュースのウィジェット領域を非表示にします（デフォルトで有効）。"
  $description:ko-KR: "깔끔한 화면을 위해 잠금 화면의 MSN 날씨, 스포츠, 뉴스 위젯 영역을 숨깁니다(기본값으로 활성화)."
  $description:uk-UA: "Приховує області віджетів погоди MSN, спорту та новин на екрані блокування для чистого вигляду (увімкнено за замовчуванням)."
- showBatteryStatus: false
  $name: "🔋 Show Battery & Charging Capsule"
  $name:tr-TR: "🔋 Pil ve Şarj Kapsülünü Göster"
  $name:zh-CN: "🔋 显示电池与充电胶囊"
  $name:zh-TW: "🔋 顯示電池與充電膠囊"
  $name:ru-RU: "🔋 Показывать капсулу батареи и зарядки"
  $name:de-DE: "🔋 Akku- und Ladekapsel anzeigen"
  $name:es-ES: "🔋 Mostrar cápsula de batería y carga"
  $name:pt-BR: "🔋 Mostrar cápsula de bateria e carregamento"
  $name:fr-FR: "🔋 Afficher la capsule de batterie et de charge"
  $name:it-IT: "🔋 Mostra capsula batteria e ricarica"
  $name:pl-PL: "🔋 Pokaż kapsułę baterii i ładowania"
  $name:ja-JP: "🔋 バッテリーと充電のカプセルを表示"
  $name:ko-KR: "🔋 배터리 및 충전 캡슐 표시"
  $name:uk-UA: "🔋 Показувати капсулу батареї та заряджання"
  $description: "Displays battery percentage and charging status on laptops (automatically hidden on desktop PCs)."
  $description:tr-TR: "Dizüstü bilgisayarlarda pil yüzdesi ve şarj durumu kapsülünü görüntüler (masaüstü bilgisayarlarda otomatik gizlenir)."
  $description:zh-CN: "在笔记本电脑上显示电池百分比和充电状态（在台式机上自动隐藏）。"
  $description:zh-TW: "在筆記型電腦上顯示電池百分比與充電狀態（在桌上型電腦上會自動隱藏）。"
  $description:ru-RU: "Отображает процент заряда батареи и статус зарядки на ноутбуках (на настольных ПК скрывается автоматически)."
  $description:de-DE: "Zeigt den Akkustand und Ladestatus auf Laptops an (auf Desktop-PCs automatisch ausgeblendet)."
  $description:es-ES: "Muestra el porcentaje de batería y el estado de carga en portátiles (se oculta automáticamente en PC de escritorio)."
  $description:pt-BR: "Exibe a porcentagem da bateria e o status de carregamento em notebooks (oculto automaticamente em PCs desktop)."
  $description:fr-FR: "Affiche le pourcentage de batterie et l'état de charge sur les ordinateurs portables (automatiquement masqué sur les PC fixes)."
  $description:it-IT: "Visualizza la percentuale della batteria e lo stato di ricarica sui laptop (nascosto automaticamente sui PC desktop)."
  $description:pl-PL: "Wyświetla procent baterii i stan ładowania na laptopach (automatycznie ukrywane na komputerach stacjonarnych)."
  $description:ja-JP: "ノートパソコンでバッテリー残量と充電状態を表示します（デスクトップ PC では自動的に非表示になります）。"
  $description:ko-KR: "노트북에서 배터리 백분율과 충전 상태를 표시합니다(데스크톱 PC에서는 자동으로 숨겨집니다)."
  $description:uk-UA: "Відображає відсоток заряду батареї та статус заряджання на ноутбуках (на настільних ПК автоматично приховується)."
- pixelSettings:
  - dotShape: circle
    $name: "🟦 Dot Shape"
    $name:tr-TR: "🟦 Nokta Şekli"
    $name:zh-CN: "🟦 点阵形状"
    $name:zh-TW: "🟦 點陣形狀"
    $name:ru-RU: "🟦 Форма точек"
    $name:de-DE: "🟦 Punktform"
    $name:es-ES: "🟦 Forma de los puntos"
    $name:pt-BR: "🟦 Formato dos pontos"
    $name:fr-FR: "🟦 Forme des points"
    $name:it-IT: "🟦 Forma dei punti"
    $name:pl-PL: "🟦 Kształt punktów"
    $name:ja-JP: "🟦 ドット形状"
    $name:ko-KR: "🟦 도트 모양"
    $name:uk-UA: "🟦 Форма точок"
    $description: "Shape of each LED dot in the Retro Pixel matrix."
    $description:tr-TR: "Retro Pixel matrisindeki her bir LED noktanın şekli."
    $description:zh-CN: "Retro Pixel 点阵中每个 LED 点的形状。"
    $description:zh-TW: "Retro Pixel 點陣中每個 LED 點的形狀。"
    $description:ru-RU: "Форма каждого светодиодного элемента в матрице Retro Pixel."
    $description:de-DE: "Form der einzelnen LED-Punkte in der Retro Pixel-Matrix."
    $description:es-ES: "Forma de cada punto LED en la matriz Retro Pixel."
    $description:pt-BR: "Formato de cada ponto LED na matriz Retro Pixel."
    $description:fr-FR: "Forme de chaque point LED dans la matrice Retro Pixel."
    $description:it-IT: "Forma di ciascun punto LED nella matrice Retro Pixel."
    $description:pl-PL: "Kształt każdego punktu LED w matrycy Retro Pixel."
    $description:ja-JP: "Retro Pixel マトリックス内の各 LED ドットの形状。"
    $description:ko-KR: "Retro Pixel 매트릭스의 각 LED 도트 모양입니다."
    $description:uk-UA: "Форма кожної світлодіодної точки у матриці Retro Pixel."
    $options:
      - circle: "Circle (Default)"
      - square: "Square"
      - rounded: "Rounded Square"
    $options:tr-TR:
      - circle: "Yuvarlak (Varsayılan)"
      - square: "Kare"
      - rounded: "Yuvarlatılmış Kare"
    $options:zh-CN:
      - circle: "圆形（默认）"
      - square: "方形"
      - rounded: "圆角方形"
    $options:zh-TW:
      - circle: "圓形（預設）"
      - square: "方形"
      - rounded: "圓角方形"
    $options:ru-RU:
      - circle: "Круг (по умолчанию)"
      - square: "Квадрат"
      - rounded: "Скруглённый квадрат"
    $options:de-DE:
      - circle: "Kreis (Standard)"
      - square: "Quadrat"
      - rounded: "Abgerundetes Quadrat"
    $options:es-ES:
      - circle: "Círculo (Predeterminado)"
      - square: "Cuadrado"
      - rounded: "Cuadrado redondeado"
    $options:pt-BR:
      - circle: "Círculo (Padrão)"
      - square: "Quadrado"
      - rounded: "Quadrado arredondado"
    $options:fr-FR:
      - circle: "Cercle (Par défaut)"
      - square: "Carré"
      - rounded: "Carré arrondi"
    $options:it-IT:
      - circle: "Cerchio (Predefinito)"
      - square: "Quadrato"
      - rounded: "Quadrato arrotondato"
    $options:pl-PL:
      - circle: "Koło (Domyślne)"
      - square: "Kwadrat"
      - rounded: "Zaokrąglony kwadrat"
    $options:ja-JP:
      - circle: "円形（既定）"
      - square: "正方形"
      - rounded: "角丸正方形"
    $options:ko-KR:
      - circle: "원형 (기본값)"
      - square: "정사각형"
      - rounded: "둥근 사각형"
    $options:uk-UA:
      - circle: "Коло (За замовчуванням)"
      - square: "Квадрат"
      - rounded: "Заокруглений квадрат"
  - ledColor: default
    $name: "💡 Active LED Color"
    $name:tr-TR: "💡 Aktif LED Rengi"
    $name:zh-CN: "💡 激活 LED 颜色"
    $name:zh-TW: "💡 亮起 LED 色彩"
    $name:ru-RU: "💡 Цвет активных LED"
    $name:de-DE: "💡 Aktive LED-Farbe"
    $name:es-ES: "💡 Color de LED activo"
    $name:pt-BR: "💡 Cor do LED ativo"
    $name:fr-FR: "💡 Couleur des LED actives"
    $name:it-IT: "💡 Colore LED attivo"
    $name:pl-PL: "💡 Kolor aktywnych LED"
    $name:ja-JP: "💡 アクティブ LED カラー"
    $name:ko-KR: "💡 활성 LED 색상"
    $name:uk-UA: "💡 Колір активних LED"
    $description: "Color of the active LEDs in the Retro Pixel matrix."
    $description:tr-TR: "Retro Pixel matrisindeki aktif LED'lerin rengi."
    $description:zh-CN: "Retro Pixel 点阵中激活 LED 的颜色。"
    $description:zh-TW: "Retro Pixel 點陣中亮起 LED 的色彩。"
    $description:ru-RU: "Цвет активных светодиодов в матрице Retro Pixel."
    $description:de-DE: "Farbe der aktiven LEDs in der Retro Pixel-Matrix."
    $description:es-ES: "Color de los LED activos en la matriz Retro Pixel."
    $description:pt-BR: "Cor dos LEDs ativos na matriz Retro Pixel."
    $description:fr-FR: "Couleur des LED actives dans la matrice Retro Pixel."
    $description:it-IT: "Colore dei LED attivi nella matrice Retro Pixel."
    $description:pl-PL: "Kolor aktywnych diod LED w matrycy Retro Pixel."
    $description:ja-JP: "Retro Pixel マトリックス内のアクティブ LED の色。"
    $description:ko-KR: "Retro Pixel 매트릭스의 활성 LED 색상입니다."
    $description:uk-UA: "Колір активних світлодіодів у матриці Retro Pixel."
    $options:
      - default: "🎨 Theme Default (White)"
      - white: "⚪ Pure White"
      - black: "⚫ Black"
      - red: "🔴 Red"
      - orange: "🟠 Orange"
      - yellow: "🟡 Yellow"
      - silver: "🩶 Soft Silver"
      - cyan: "🩵 Electric Cyan"
      - blue: "🔵 Sky Blue"
      - green: "🟢 Matrix Green"
      - amber: "🔶 Warm Amber"
      - coral: "🪸 Coral Red"
      - magenta: "🩷 Neon Magenta"
      - violet: "🟣 Soft Violet"
    $options:tr-TR:
      - default: "🎨 Tema Varsayılanı (Beyaz)"
      - white: "⚪ Saf Beyaz"
      - black: "⚫ Siyah"
      - red: "🔴 Kırmızı"
      - orange: "🟠 Turuncu"
      - yellow: "🟡 Sarı"
      - silver: "🩶 Yumuşak Gümüş"
      - cyan: "🩵 Elektrik Camgöbeği (Cyan)"
      - blue: "🔵 Gök Mavisi"
      - green: "🟢 Matrix Yeşili"
      - amber: "🔶 Sıcak Kehribar"
      - coral: "🪸 Mercan Kırmızısı"
      - magenta: "🩷 Neon Eflatun (Magenta)"
      - violet: "🟣 Yumuşak Mor"
    $options:zh-CN:
      - default: "🎨 主题默认（白色）"
      - white: "⚪ 纯白"
      - black: "⚫ 黑色"
      - red: "🔴 红色"
      - orange: "🟠 橙色"
      - yellow: "🟡 黄色"
      - silver: "🩶 柔和银"
      - cyan: "🩵 电光青"
      - blue: "🔵 天蓝"
      - green: "🟢 矩阵绿"
      - amber: "🔶 暖琥珀"
      - coral: "🪸 珊瑚红"
      - magenta: "🩷 霓虹品红"
      - violet: "🟣 柔紫"
    $options:zh-TW:
      - default: "🎨 佈景主題預設（白色）"
      - white: "⚪ 純白"
      - black: "⚫ 黑色"
      - red: "🔴 紅色"
      - orange: "🟠 橙色"
      - yellow: "🟡 黃色"
      - silver: "🩶 柔和銀"
      - cyan: "🩵 電光青"
      - blue: "🔵 天藍"
      - green: "🟢 矩陣綠"
      - amber: "🔶 暖琥珀"
      - coral: "🪸 珊瑚紅"
      - magenta: "🩷 霓虹洋紅"
      - violet: "🟣 柔紫"
    $options:ru-RU:
      - default: "🎨 По умолчанию темы (белый)"
      - white: "⚪ Чистый белый"
      - black: "⚫ Чёрный"
      - red: "🔴 Красный"
      - orange: "🟠 Оранжевый"
      - yellow: "🟡 Жёлтый"
      - silver: "🩶 Мягкое серебро"
      - cyan: "🩵 Электрический циан"
      - blue: "🔵 Небесно-голубой"
      - green: "🟢 Матричный зелёный"
      - amber: "🔶 Тёплый янтарный"
      - coral: "🪸 Кораллово-красный"
      - magenta: "🩷 Неоновая маджента"
      - violet: "🟣 Мягкий фиолетовый"
    $options:de-DE:
      - default: "🎨 Design-Standard (Weiß)"
      - white: "⚪ Reinweiß"
      - black: "⚫ Schwarz"
      - red: "🔴 Rot"
      - orange: "🟠 Orange"
      - yellow: "🟡 Gelb"
      - silver: "🩶 Sanftes Silber"
      - cyan: "🩵 Elektrisches Cyan"
      - blue: "🔵 Himmelblau"
      - green: "🟢 Matrix-Grün"
      - amber: "🔶 Warmes Bernstein"
      - coral: "🪸 Korallenrot"
      - magenta: "🩷 Neon-Magenta"
      - violet: "🟣 Sanftes Violett"
    $options:es-ES:
      - default: "🎨 Predeterminado del tema (Blanco)"
      - white: "⚪ Blanco puro"
      - black: "⚫ Negro"
      - red: "🔴 Rojo"
      - orange: "🟠 Naranja"
      - yellow: "🟡 Amarillo"
      - silver: "🩶 Plata suave"
      - cyan: "🩵 Cian eléctrico"
      - blue: "🔵 Azul cielo"
      - green: "🟢 Verde Matrix"
      - amber: "🔶 Ámbar cálido"
      - coral: "🪸 Rojo coral"
      - magenta: "🩷 Magenta neón"
      - violet: "🟣 Violeta suave"
    $options:pt-BR:
      - default: "🎨 Padrão do tema (Branco)"
      - white: "⚪ Branco puro"
      - black: "⚫ Preto"
      - red: "🔴 Vermelho"
      - orange: "🟠 Laranja"
      - yellow: "🟡 Amarelo"
      - silver: "🩶 Prata suave"
      - cyan: "🩵 Ciano elétrico"
      - blue: "🔵 Azul celeste"
      - green: "🟢 Verde Matrix"
      - amber: "🔶 Âmbar quente"
      - coral: "🪸 Vermelho coral"
      - magenta: "🩷 Magenta neon"
      - violet: "🟣 Violeta suave"
    $options:fr-FR:
      - default: "🎨 Par défaut du thème (Blanc)"
      - white: "⚪ Blanc pur"
      - black: "⚫ Noir"
      - red: "🔴 Rouge"
      - orange: "🟠 Orange"
      - yellow: "🟡 Jaune"
      - silver: "🩶 Argent doux"
      - cyan: "🩵 Cyan électrique"
      - blue: "🔵 Bleu ciel"
      - green: "🟢 Vert Matrix"
      - amber: "🔶 Ambre chaud"
      - coral: "🪸 Rouge corail"
      - magenta: "🩷 Magenta néon"
      - violet: "🟣 Violet doux"
    $options:it-IT:
      - default: "🎨 Predefinito del tema (Bianco)"
      - white: "⚪ Bianco puro"
      - black: "⚫ Nero"
      - red: "🔴 Rosso"
      - orange: "🟠 Arancione"
      - yellow: "🟡 Giallo"
      - silver: "🩶 Argento tenue"
      - cyan: "🩵 Ciano elettrico"
      - blue: "🔵 Blu cielo"
      - green: "🟢 Verde Matrix"
      - amber: "🔶 Ambra caldo"
      - coral: "🪸 Rosso corallo"
      - magenta: "🩷 Magenta neon"
      - violet: "🟣 Viola tenue"
    $options:pl-PL:
      - default: "🎨 Domyślny motywu (Biel)"
      - white: "⚪ Czysta biel"
      - black: "⚫ Czarny"
      - red: "🔴 Czerwony"
      - orange: "🟠 Pomarańczowy"
      - yellow: "🟡 Żółty"
      - silver: "🩶 Miękkie srebro"
      - cyan: "🩵 Elektryczny cyjan"
      - blue: "🔵 Błękit nieba"
      - green: "🟢 Zieleń Matrix"
      - amber: "🔶 Ciepły bursztyn"
      - coral: "🪸 Koralowa czerwień"
      - magenta: "🩷 Neonowa magenta"
      - violet: "🟣 Delikatny fiolet"
    $options:ja-JP:
      - default: "🎨 テーマ既定値（白）"
      - white: "⚪ ピュアホワイト"
      - black: "⚫ ブラック"
      - red: "🔴 レッド"
      - orange: "🟠 オレンジ"
      - yellow: "🟡 イエロー"
      - silver: "🩶 ソフトシルバー"
      - cyan: "🩵 エレクトリックシアン"
      - blue: "🔵 スカイブルー"
      - green: "🟢 マトリックスグリーン"
      - amber: "🔶 ウォームアンバー"
      - coral: "🪸 コーラルレッド"
      - magenta: "🩷 ネオンマゼンタ"
      - violet: "🟣 ソフトバイオレット"
    $options:ko-KR:
      - default: "🎨 테마 기본값 (흰색)"
      - white: "⚪ 순수 흰색"
      - black: "⚫ 블랙"
      - red: "🔴 레드"
      - orange: "🟠 오렌지"
      - yellow: "🟡 옐로우"
      - silver: "🩶 부드러운 실버"
      - cyan: "🩵 일렉트릭 시안"
      - blue: "🔵 스카이 블루"
      - green: "🟢 매트릭스 그린"
      - amber: "🔶 따뜻한 앰버"
      - coral: "🪸 코랄 레드"
      - magenta: "🩷 네온 마젠타"
      - violet: "🟣 부드러운 바이올렛"
    $options:uk-UA:
      - default: "🎨 За замовчуванням теми (Білий)"
      - white: "⚪ Чистий білий"
      - black: "⚫ Чорний"
      - red: "🔴 Червоний"
      - orange: "🟠 Помаранчевий"
      - yellow: "🟡 Жовтий"
      - silver: "🩶 М'яке срібло"
      - cyan: "🩵 Електричний ціан"
      - blue: "🔵 Небесно-блакитний"
      - green: "🟢 Матричний зелений"
      - amber: "🔶 Теплий бурштиновий"
      - coral: "🪸 Коралово-червоний"
      - magenta: "🩷 Неонова маджента"
      - violet: "🟣 М'який фіолетовий"
  - showBackplate: true
    $name: "✨ Show Frosted Backplate"
    $name:tr-TR: "✨ Buzlu Arka Paneli Göster"
    $name:zh-CN: "✨ 显示磨砂背板"
    $name:zh-TW: "✨ 顯示霧面背板"
    $name:ru-RU: "✨ Показывать матовую подложку"
    $name:de-DE: "✨ Mattierte Rückwand anzeigen"
    $name:es-ES: "✨ Mostrar placa trasera esmerilada"
    $name:pt-BR: "✨ Mostrar placa traseira fosca"
    $name:fr-FR: "✨ Afficher la plaque arrière dépolie"
    $name:it-IT: "✨ Mostra piastra posteriore satinata"
    $name:pl-PL: "✨ Pokaż matowe tło"
    $name:ja-JP: "✨ フロストバックプレートを表示"
    $name:ko-KR: "✨ 반투명 백플레이트 표시"
    $name:uk-UA: "✨ Показувати матову підкладку"
    $description: "Displays the subtle dark frosted acrylic container behind the LED matrix."
    $description:tr-TR: "LED matrisin arkasındaki koyu buzlu akrilik çerçeveyi gösterir."
    $description:zh-CN: "在 LED 点阵后方显示深色磨砂亚克力背景框。"
    $description:zh-TW: "在 LED 點陣後方顯示深色霧面壓克力背景框。"
    $description:ru-RU: "Отображает тёмную матовую акриловую подложку за LED-матрицей."
    $description:de-DE: "Zeigt den dezenten dunklen mattierten Acryl-Hintergrund hinter der LED-Matrix an."
    $description:es-ES: "Muestra el contenedor acrílico esmerilado oscuro detrás de la matriz LED."
    $description:pt-BR: "Exibe o painel acrílico fosco escuro atrás da matriz de LED."
    $description:fr-FR: "Affiche le panneau acrylique dépoli sombre derrière la matrice LED."
    $description:it-IT: "Mostra il pannello acrilico satinato scuro dietro la matrice LED."
    $description:pl-PL: "Wyświetla ciemne, matowe tło akrylowe za matrycą LED."
    $description:ja-JP: "LED マトリックスの背後にダークフロストのアクリルパネルを表示します。"
    $description:ko-KR: "LED 매트릭스 뒤에 어두운 반투명 아크릴 배경을 표시합니다."
    $description:uk-UA: "Відображає темну матову акрилову підкладку за LED-матрицею."
  - backplateOpacity: 32
    $name: "🪟 Backplate Opacity"
    $name:tr-TR: "🪟 Arka Panel Opaklığı"
    $name:zh-CN: "🪟 背板不透明度"
    $name:zh-TW: "🪟 背板不透明度"
    $name:ru-RU: "🪟 Непрозрачность подложки"
    $name:de-DE: "🪟 Rückwand-Deckkraft"
    $name:es-ES: "🪟 Opacidad de placa trasera"
    $name:pt-BR: "🪟 Opacidade da placa traseira"
    $name:fr-FR: "🪟 Opacité de la plaque arrière"
    $name:it-IT: "🪟 Opacità piastra posteriore"
    $name:pl-PL: "🪟 Przezroczystość tła"
    $name:ja-JP: "🪟 バックプレート不透明度"
    $name:ko-KR: "🪟 백플레이트 불투명도"
    $name:uk-UA: "🪟 Непрозорість підкладки"
    $description: "Background opacity of the dark backplate (0 to 255; default 32)."
    $description:tr-TR: "Koyu arka panelin arka plan opaklığı (0 ile 255 arası; varsayılan 32)."
    $description:zh-CN: "深色背板的背景不透明度（0 到 255；默认 32）。"
    $description:zh-TW: "深色背板的背景不透明度（0 到 255；預設 32）。"
    $description:ru-RU: "Непрозрачность фона тёмной подложки (от 0 до 255; по умолчанию 32)."
    $description:de-DE: "Hintergrunddeckkraft der dunklen Rückwand (0 bis 255; Standard 32)."
    $description:es-ES: "Opacidad de fondo de la placa trasera oscura (0 a 255; predeterminado 32)."
    $description:pt-BR: "Opacidade de fundo da placa traseira escura (0 a 255; padrão 32)."
    $description:fr-FR: "Opacité d'arrière-plan de la plaque arrière sombre (0 à 255 ; par défaut 32)."
    $description:it-IT: "Opacità dello sfondo della piastra posteriore scura (da 0 a 255; predefinito 32)."
    $description:pl-PL: "Krycie ciemnego tła (od 0 do 255; domyślnie 32)."
    $description:ja-JP: "ダークバックプレートの背景不透明度（0〜255、既定値 32）。"
    $description:ko-KR: "어두운 백플레이트의 배경 불투명도입니다(0~255, 기본값 32)."
    $description:uk-UA: "Непрозорість фону темної підкладки (від 0 до 255; за замовчуванням 32)."
  $name: "👾 Retro Pixel / LED Matrix"
  $name:tr-TR: "👾 Retro Pixel / LED Matrix"
  $name:zh-CN: "👾 Retro Pixel / LED Matrix"
  $name:zh-TW: "👾 Retro Pixel / LED Matrix"
  $name:ru-RU: "👾 Retro Pixel / LED Matrix"
  $name:de-DE: "👾 Retro Pixel / LED Matrix"
  $name:es-ES: "👾 Retro Pixel / LED Matrix"
  $name:pt-BR: "👾 Retro Pixel / LED Matrix"
  $name:fr-FR: "👾 Retro Pixel / LED Matrix"
  $name:it-IT: "👾 Retro Pixel / LED Matrix"
  $name:pl-PL: "👾 Retro Pixel / LED Matrix"
  $name:ja-JP: "👾 Retro Pixel / LED Matrix"
  $name:ko-KR: "👾 Retro Pixel / LED Matrix"
  $name:uk-UA: "👾 Retro Pixel / LED Matrix"
- macosGlassSettings:
  - fontWeight: default
    $name: "🔤 Stroke Weight (Tall)"
    $name:tr-TR: "🔤 Çizgi Kalınlığı (Tall)"
    $name:zh-CN: "🔤 笔画粗细 (Tall)"
    $name:zh-TW: "🔤 筆畫粗細 (Tall)"
    $name:ru-RU: "🔤 Толщина штриха (Tall)"
    $name:de-DE: "🔤 Strichstärke (Tall)"
    $name:es-ES: "🔤 Grosor de trazo (Tall)"
    $name:pt-BR: "🔤 Espessura do traço (Tall)"
    $name:fr-FR: "🔤 Épaisseur du trait (Tall)"
    $name:it-IT: "🔤 Spessore tratto (Tall)"
    $name:pl-PL: "🔤 Grubość linii (Tall)"
    $name:ja-JP: "🔤 線の太さ (Tall)"
    $name:ko-KR: "🔤 획 두께 (Tall)"
    $name:uk-UA: "🔤 Товщина штриха (Tall)"
    $description: "Overrides stroke thickness for macOS Tall / Stretch."
    $description:tr-TR: "macOS Tall / Stretch için çizgi kalınlığını belirler."
    $description:zh-CN: "覆盖 macOS Tall / Stretch 的笔画厚度。"
    $description:zh-TW: "覆寫 macOS Tall / Stretch 的筆畫厚度。"
    $description:ru-RU: "Переопределяет толщину штриха для macOS Tall / Stretch."
    $description:de-DE: "Überschreibt die Strichstärke für macOS Tall / Stretch."
    $description:es-ES: "Anula el grosor del trazo para macOS Tall / Stretch."
    $description:pt-BR: "Substitui a espessura do traço para macOS Tall / Stretch."
    $description:fr-FR: "Remplace l'épaisseur du trait pour macOS Tall / Stretch."
    $description:it-IT: "Sostituisce lo spessore del tratto per macOS Tall / Stretch."
    $description:pl-PL: "Nadpisuje grubość linii dla macOS Tall / Stretch."
    $description:ja-JP: "macOS Tall / Stretch の線の太さを上書きします。"
    $description:ko-KR: "macOS Tall / Stretch의 획 두께를 재정의합니다."
    $description:uk-UA: "Перевизначає товщину штриха для macOS Tall / Stretch."
    $options:
      - default: "Theme Default"
      - thin: "Thin"
      - light: "Light"
      - normal: "Regular"
      - semibold: "SemiBold"
      - bold: "Bold"
    $options:tr-TR:
      - default: "Tema Varsayılanı"
      - thin: "İnce (Thin)"
      - light: "Hafif (Light)"
      - normal: "Normal (Regular)"
      - semibold: "Yarı Kalın (SemiBold)"
      - bold: "Kalın (Bold)"
    $options:zh-CN:
      - default: "主题默认"
      - thin: "极细 (Thin)"
      - light: "细体 (Light)"
      - normal: "常规 (Regular)"
      - semibold: "半粗体 (SemiBold)"
      - bold: "粗体 (Bold)"
    $options:zh-TW:
      - default: "佈景主題預設"
      - thin: "極細 (Thin)"
      - light: "細體 (Light)"
      - normal: "標準 (Regular)"
      - semibold: "半粗體 (SemiBold)"
      - bold: "粗體 (Bold)"
    $options:ru-RU:
      - default: "По умолчанию темы"
      - thin: "Тонкий (Thin)"
      - light: "Светлый (Light)"
      - normal: "Обычный (Regular)"
      - semibold: "Полужирный (SemiBold)"
      - bold: "Жирный (Bold)"
    $options:de-DE:
      - default: "Design-Standard"
      - thin: "Dünn (Thin)"
      - light: "Leicht (Light)"
      - normal: "Normal (Regular)"
      - semibold: "Halbfett (SemiBold)"
      - bold: "Fett (Bold)"
    $options:es-ES:
      - default: "Predeterminado del tema"
      - thin: "Fina (Thin)"
      - light: "Ligera (Light)"
      - normal: "Normal (Regular)"
      - semibold: "Seminegrita (SemiBold)"
      - bold: "Negrita (Bold)"
    $options:pt-BR:
      - default: "Padrão do tema"
      - thin: "Fina (Thin)"
      - light: "Leve (Light)"
      - normal: "Normal (Regular)"
      - semibold: "Seminegrito (SemiBold)"
      - bold: "Negrito (Bold)"
    $options:fr-FR:
      - default: "Par défaut du thème"
      - thin: "Fin (Thin)"
      - light: "Léger (Light)"
      - normal: "Normal (Regular)"
      - semibold: "Semi-gras (SemiBold)"
      - bold: "Gras (Bold)"
    $options:it-IT:
      - default: "Predefinito del tema"
      - thin: "Sottile (Thin)"
      - light: "Leggero (Light)"
      - normal: "Normale (Regular)"
      - semibold: "Semigrassetto (SemiBold)"
      - bold: "Grassetto (Bold)"
    $options:pl-PL:
      - default: "Domyślna motywu"
      - thin: "Cienka (Thin)"
      - light: "Lekka (Light)"
      - normal: "Zwykła (Regular)"
      - semibold: "Półgruba (SemiBold)"
      - bold: "Pogrubiona (Bold)"
    $options:ja-JP:
      - default: "テーマ既定値"
      - thin: "極細 (Thin)"
      - light: "細字 (Light)"
      - normal: "標準 (Regular)"
      - semibold: "中太 (SemiBold)"
      - bold: "太字 (Bold)"
    $options:ko-KR:
      - default: "테마 기본값"
      - thin: "가는체 (Thin)"
      - light: "가벼운체 (Light)"
      - normal: "보통 (Regular)"
      - semibold: "중간 굵기 (SemiBold)"
      - bold: "굵게 (Bold)"
    $options:uk-UA:
      - default: "За замовчуванням теми"
      - thin: "Тонкий (Thin)"
      - light: "Світлий (Light)"
      - normal: "Звичайний (Regular)"
      - semibold: "Напівжирний (SemiBold)"
      - bold: "Жирний (Bold)"
  - textColor: default
    $name: "🎨 Text Color"
    $name:tr-TR: "🎨 Metin Rengi"
    $name:zh-CN: "🎨 文本颜色"
    $name:zh-TW: "🎨 文字色彩"
    $name:ru-RU: "🎨 Цвет текста"
    $name:de-DE: "🎨 Textfarbe"
    $name:es-ES: "🎨 Color del texto"
    $name:pt-BR: "🎨 Cor do texto"
    $name:fr-FR: "🎨 Couleur du texte"
    $name:it-IT: "🎨 Colore testo"
    $name:pl-PL: "🎨 Kolor tekstu"
    $name:ja-JP: "🎨 テキストカラー"
    $name:ko-KR: "🎨 텍스트 색상"
    $name:uk-UA: "🎨 Колір тексту"
    $description: "Color for macOS Liquid Glass styles (Stencil, Rails, Tall / Stretch)."
    $description:tr-TR: "macOS Liquid Glass stilleri (Stencil, Rails, Tall / Stretch) için saat rengi."
    $description:zh-CN: "macOS Liquid Glass 样式（Stencil、Rails、Tall / Stretch）的时钟颜色。"
    $description:zh-TW: "macOS Liquid Glass 樣式（Stencil、Rails、Tall / Stretch）的時鐘色彩。"
    $description:ru-RU: "Цвет часов для стилей macOS Liquid Glass (Stencil, Rails, Tall / Stretch)."
    $description:de-DE: "Farbe für macOS Liquid Glass-Stile (Stencil, Rails, Tall / Stretch)."
    $description:es-ES: "Color para los estilos macOS Liquid Glass (Stencil, Rails, Tall / Stretch)."
    $description:pt-BR: "Cor para os estilos macOS Liquid Glass (Stencil, Rails, Tall / Stretch)."
    $description:fr-FR: "Couleur pour les styles macOS Liquid Glass (Stencil, Rails, Tall / Stretch)."
    $description:it-IT: "Colore per gli stili macOS Liquid Glass (Stencil, Rails, Tall / Stretch)."
    $description:pl-PL: "Kolor dla stylów macOS Liquid Glass (Stencil, Rails, Tall / Stretch)."
    $description:ja-JP: "macOS Liquid Glass スタイル（Stencil、Rails、Tall / Stretch）の時計カラー。"
    $description:ko-KR: "macOS Liquid Glass 스타일(Stencil, Rails, Tall / Stretch)의 시계 색상입니다."
    $description:uk-UA: "Колір для стилів macOS Liquid Glass (Stencil, Rails, Tall / Stretch)."
    $options:
      - default: "🎨 Theme Default (White)"
      - white: "⚪ Pure White"
      - black: "⚫ Black"
      - red: "🔴 Red"
      - orange: "🟠 Orange"
      - yellow: "🟡 Yellow"
      - silver: "🩶 Soft Silver"
      - cyan: "🩵 Electric Cyan"
      - blue: "🔵 Sky Blue"
      - green: "🟢 Matrix Green"
      - amber: "🔶 Warm Amber"
      - coral: "🪸 Coral Red"
      - magenta: "🩷 Neon Magenta"
      - violet: "🟣 Soft Violet"
    $options:tr-TR:
      - default: "🎨 Tema Varsayılanı (Beyaz)"
      - white: "⚪ Saf Beyaz"
      - black: "⚫ Siyah"
      - red: "🔴 Kırmızı"
      - orange: "🟠 Turuncu"
      - yellow: "🟡 Sarı"
      - silver: "🩶 Yumuşak Gümüş"
      - cyan: "🩵 Elektrik Camgöbeği (Cyan)"
      - blue: "🔵 Gök Mavisi"
      - green: "🟢 Matrix Yeşili"
      - amber: "🔶 Sıcak Kehribar"
      - coral: "🪸 Mercan Kırmızısı"
      - magenta: "🩷 Neon Eflatun (Magenta)"
      - violet: "🟣 Yumuşak Mor"
    $options:zh-CN:
      - default: "🎨 主题默认（白色）"
      - white: "⚪ 纯白"
      - black: "⚫ 黑色"
      - red: "🔴 红色"
      - orange: "🟠 橙色"
      - yellow: "🟡 黄色"
      - silver: "🩶 柔和银"
      - cyan: "🩵 电光青"
      - blue: "🔵 天蓝"
      - green: "🟢 矩阵绿"
      - amber: "🔶 暖琥珀"
      - coral: "🪸 珊瑚红"
      - magenta: "🩷 霓虹品红"
      - violet: "🟣 柔紫"
    $options:zh-TW:
      - default: "🎨 佈景主題預設（白色）"
      - white: "⚪ 純白"
      - black: "⚫ 黑色"
      - red: "🔴 紅色"
      - orange: "🟠 橙色"
      - yellow: "🟡 黃色"
      - silver: "🩶 柔和銀"
      - cyan: "🩵 電光青"
      - blue: "🔵 天藍"
      - green: "🟢 矩陣綠"
      - amber: "🔶 暖琥珀"
      - coral: "🪸 珊瑚紅"
      - magenta: "🩷 霓虹洋紅"
      - violet: "🟣 柔紫"
    $options:ru-RU:
      - default: "🎨 По умолчанию темы (белый)"
      - white: "⚪ Чистый белый"
      - black: "⚫ Чёрный"
      - red: "🔴 Красный"
      - orange: "🟠 Оранжевый"
      - yellow: "🟡 Жёлтый"
      - silver: "🩶 Мягкое серебро"
      - cyan: "🩵 Электрический циан"
      - blue: "🔵 Небесно-голубой"
      - green: "🟢 Матричный зелёный"
      - amber: "🔶 Тёплый янтарный"
      - coral: "🪸 Кораллово-красный"
      - magenta: "🩷 Неоновая маджента"
      - violet: "🟣 Мягкий фиолетовый"
    $options:de-DE:
      - default: "🎨 Design-Standard (Weiß)"
      - white: "⚪ Reinweiß"
      - black: "⚫ Schwarz"
      - red: "🔴 Rot"
      - orange: "🟠 Orange"
      - yellow: "🟡 Gelb"
      - silver: "🩶 Sanftes Silber"
      - cyan: "🩵 Elektrisches Cyan"
      - blue: "🔵 Himmelblau"
      - green: "🟢 Matrix-Grün"
      - amber: "🔶 Warmes Bernstein"
      - coral: "🪸 Korallenrot"
      - magenta: "🩷 Neon-Magenta"
      - violet: "🟣 Sanftes Violett"
    $options:es-ES:
      - default: "🎨 Predeterminado del tema (Blanco)"
      - white: "⚪ Blanco puro"
      - black: "⚫ Negro"
      - red: "🔴 Rojo"
      - orange: "🟠 Naranja"
      - yellow: "🟡 Amarillo"
      - silver: "🩶 Plata suave"
      - cyan: "🩵 Cian eléctrico"
      - blue: "🔵 Azul cielo"
      - green: "🟢 Verde Matrix"
      - amber: "🔶 Ámbar cálido"
      - coral: "🪸 Rojo coral"
      - magenta: "🩷 Magenta neón"
      - violet: "🟣 Violeta suave"
    $options:pt-BR:
      - default: "🎨 Padrão do tema (Branco)"
      - white: "⚪ Branco puro"
      - black: "⚫ Preto"
      - red: "🔴 Vermelho"
      - orange: "🟠 Laranja"
      - yellow: "🟡 Amarelo"
      - silver: "🩶 Prata suave"
      - cyan: "🩵 Ciano elétrico"
      - blue: "🔵 Azul celeste"
      - green: "🟢 Verde Matrix"
      - amber: "🔶 Âmbar quente"
      - coral: "🪸 Vermelho coral"
      - magenta: "🩷 Magenta neon"
      - violet: "🟣 Violeta suave"
    $options:fr-FR:
      - default: "🎨 Par défaut du thème (Blanc)"
      - white: "⚪ Blanc pur"
      - black: "⚫ Noir"
      - red: "🔴 Rouge"
      - orange: "🟠 Orange"
      - yellow: "🟡 Jaune"
      - silver: "🩶 Argent doux"
      - cyan: "🩵 Cyan électrique"
      - blue: "🔵 Bleu ciel"
      - green: "🟢 Vert Matrix"
      - amber: "🔶 Ambre chaud"
      - coral: "🪸 Rouge corail"
      - magenta: "🩷 Magenta néon"
      - violet: "🟣 Violet doux"
    $options:it-IT:
      - default: "🎨 Predefinito del tema (Bianco)"
      - white: "⚪ Bianco puro"
      - black: "⚫ Nero"
      - red: "🔴 Rosso"
      - orange: "🟠 Arancione"
      - yellow: "🟡 Giallo"
      - silver: "🩶 Argento tenue"
      - cyan: "🩵 Ciano elettrico"
      - blue: "🔵 Blu cielo"
      - green: "🟢 Verde Matrix"
      - amber: "🔶 Ambra caldo"
      - coral: "🪸 Rosso corallo"
      - magenta: "🩷 Magenta neon"
      - violet: "🟣 Viola tenue"
    $options:pl-PL:
      - default: "🎨 Domyślny motywu (Biel)"
      - white: "⚪ Czysta biel"
      - black: "⚫ Czarny"
      - red: "🔴 Czerwony"
      - orange: "🟠 Pomarańczowy"
      - yellow: "🟡 Żółty"
      - silver: "🩶 Miękkie srebro"
      - cyan: "🩵 Elektryczny cyjan"
      - blue: "🔵 Błękit nieba"
      - green: "🟢 Zieleń Matrix"
      - amber: "🔶 Ciepły bursztyn"
      - coral: "🪸 Koralowa czerwień"
      - magenta: "🩷 Neonowa magenta"
      - violet: "🟣 Delikatny fiolet"
    $options:ja-JP:
      - default: "🎨 テーマ既定値（白）"
      - white: "⚪ ピュアホワイト"
      - black: "⚫ ブラック"
      - red: "🔴 レッド"
      - orange: "🟠 オレンジ"
      - yellow: "🟡 イエロー"
      - silver: "🩶 ソフトシルバー"
      - cyan: "🩵 エレクトリックシアン"
      - blue: "🔵 スカイブルー"
      - green: "🟢 マトリックスグリーン"
      - amber: "🔶 ウォームアンバー"
      - coral: "🪸 コーラルレッド"
      - magenta: "🩷 ネオンマゼンタ"
      - violet: "🟣 ソフトバイオレット"
    $options:ko-KR:
      - default: "🎨 테마 기본값 (흰색)"
      - white: "⚪ 순수 흰색"
      - black: "⚫ 블랙"
      - red: "🔴 레드"
      - orange: "🟠 오렌지"
      - yellow: "🟡 옐로우"
      - silver: "🩶 부드러운 실버"
      - cyan: "🩵 일렉트릭 시안"
      - blue: "🔵 스카이 블루"
      - green: "🟢 매트릭스 그린"
      - amber: "🔶 따뜻한 앰버"
      - coral: "🪸 코랄 레드"
      - magenta: "🩷 네온 마젠타"
      - violet: "🟣 부드러운 바이올렛"
    $options:uk-UA:
      - default: "🎨 За замовчуванням теми (Білий)"
      - white: "⚪ Чистий білий"
      - black: "⚫ Чорний"
      - red: "🔴 Червоний"
      - orange: "🟠 Помаранчевий"
      - yellow: "🟡 Жовтий"
      - silver: "🩶 М'яке срібло"
      - cyan: "🩵 Електричний ціан"
      - blue: "🔵 Небесно-блакитний"
      - green: "🟢 Матричний зелений"
      - amber: "🔶 Теплий бурштиновий"
      - coral: "🪸 Коралово-червоний"
      - magenta: "🩷 Неонова маджента"
      - violet: "🟣 М'який фіолетовий"
  - showShadow: true
    $name: "🌫️ Show Drop Shadow"
    $name:tr-TR: "🌫️ Alt Gölgeyi Göster"
    $name:zh-CN: "🌫️ 显示投影"
    $name:zh-TW: "🌫️ 顯示陰影"
    $name:ru-RU: "🌫️ Показывать тень"
    $name:de-DE: "🌫️ Schlagschatten anzeigen"
    $name:es-ES: "🌫️ Mostrar sombra"
    $name:pt-BR: "🌫️ Mostrar sombra"
    $name:fr-FR: "🌫️ Afficher l'ombre portée"
    $name:it-IT: "🌫️ Mostra ombra"
    $name:pl-PL: "🌫️ Pokaż cień"
    $name:ja-JP: "🌫️ ドロップシャドウを表示"
    $name:ko-KR: "🌫️ 그림자 표시"
    $name:uk-UA: "🌫️ Показувати тінь"
    $description: "Enables the atmospheric drop-shadow layer for better legibility."
    $description:tr-TR: "Okunabilirliği artıran atmosferik gölge katmanını etkinleştirir."
    $description:zh-CN: "启用可提升可读性的柔和投影层。"
    $description:zh-TW: "啟用可提升可讀性的柔和陰影層。"
    $description:ru-RU: "Включает мягкий слой тени для лучшей читаемости."
    $description:de-DE: "Aktiviert die dezente Schattenebene für bessere Lesbarkeit."
    $description:es-ES: "Activa la capa de sombra atmosférica para mejorar la legibilidad."
    $description:pt-BR: "Ativa a camada de sombra atmosférica para melhor legibilidade."
    $description:fr-FR: "Active l'ombre portée atmosphérique pour une meilleure lisibilité."
    $description:it-IT: "Attiva il livello d'ombra atmosferica per una migliore leggibilità."
    $description:pl-PL: "Włącza warstwę miękkiego cienia dla lepszej czytelności."
    $description:ja-JP: "視認性を高めるドロップシャドウ層を有効にします。"
    $description:ko-KR: "가독성을 높여주는 그림자 레이어를 활성화합니다."
    $description:uk-UA: "Вмикає м'який шар тіні для кращої читабельності."
  - liquidGlass: -1
    $name: "🫧 Liquid Glass Intensity"
    $name:tr-TR: "🫧 Liquid Glass Yoğunluğu"
    $name:zh-CN: "🫧 液态玻璃强度"
    $name:zh-TW: "🫧 液態玻璃強度"
    $name:ru-RU: "🫧 Интенсивность Liquid Glass"
    $name:de-DE: "🫧 Liquid-Glass-Intensität"
    $name:es-ES: "🫧 Intensidad de Liquid Glass"
    $name:pt-BR: "🫧 Intensidade do Liquid Glass"
    $name:fr-FR: "🫧 Intensité Liquid Glass"
    $name:it-IT: "🫧 Intensità Liquid Glass"
    $name:pl-PL: "🫧 Intensywność Liquid Glass"
    $name:ja-JP: "🫧 Liquid Glass 強度"
    $name:ko-KR: "🫧 리퀴드 글래스 강도"
    $name:uk-UA: "🫧 Інтенсивність Liquid Glass"
    $description: "Liquid Glass translucency, live backdrop blur, and specular rim intensity for macOS Liquid Glass styles (-1 uses theme default 85; 0 disables glass; 1 to 100 adjusts strength)."
    $description:tr-TR: "macOS Liquid Glass stilleri için saydamlık, canlı arka plan bulanıklığı ve kenar parlaklığı (-1 tema varsayılanı 85'i kullanır; 0 cam efektini kapatır; 1–100 arası yoğunluğu ayarlar)."
    $description:zh-CN: "macOS Liquid Glass 样式的液态玻璃半透明、实时背景模糊及高光描边强度（-1 使用主题默认值 85；0 关闭玻璃效果；1 到 100 调整强度）。"
    $description:zh-TW: "macOS Liquid Glass 樣式的液態玻璃半透明、即時背景模糊與高光邊緣強度（-1 使用佈景主題預設值 85；0 關閉玻璃效果；1 至 100 調整強度）。"
    $description:ru-RU: "Прозрачность Liquid Glass, размытие фона и блики по краям для стилей macOS Liquid Glass (-1 — по умолчанию 85; 0 — выкл.; от 1 до 100 — сила эффекта)."
    $description:de-DE: "Liquid-Glass-Transparenz, Live-Hintergrundunschärfe und Glanzkanten für macOS Liquid Glass-Stile (-1 nutzt Standard 85; 0 deaktiviert Glas; 1 bis 100 regelt die Stärke)."
    $description:es-ES: "Translucidez Liquid Glass, desenfoque de fondo en vivo y brillo de borde para estilos macOS Liquid Glass (-1 usa predeterminado 85; 0 desactiva el cristal; 1 a 100 ajusta intensidad)."
    $description:pt-BR: "Translucidez Liquid Glass, desfoque ao vivo do fundo e brilho de borda para estilos macOS Liquid Glass (-1 usa padrão 85; 0 desativa o vidro; 1 a 100 ajusta intensidade)."
    $description:fr-FR: "Translucidité Liquid Glass, flou d'arrière-plan en direct et reflets spéculaires pour les styles macOS Liquid Glass (-1 utilise 85 par défaut ; 0 désactive ; 1 à 100 règle l'intensité)."
    $description:it-IT: "Traslucenza Liquid Glass, sfocatura dello sfondo in tempo reale e riflessi sui bordi per gli stili macOS Liquid Glass (-1 usa 85; 0 disattiva; 1–100 regola l'intensità)."
    $description:pl-PL: "Przezroczystość Liquid Glass, rozmycie tła na żywo i połysk krawędzi dla stylów macOS Liquid Glass (-1 używa 85; 0 wyłącza szkło; 1–100 reguluje siłę)."
    $description:ja-JP: "macOS Liquid Glass スタイルの透明度、背景ぼかし、エッジの反射強度（-1 は既定値 85、0 で無効、1〜100 で強さを調整）。"
    $description:ko-KR: "macOS Liquid Glass 스타일의 투명도, 실시간 배경 흐림, 테두리 광택 강도입니다 (-1은 기본값 85, 0은 끄기, 1~100은 강도 조절)."
    $description:uk-UA: "Напівпрозорість Liquid Glass, розмиття фону в реальному часі та відблиски країв для стилів macOS Liquid Glass (-1 — за замовчуванням 85; 0 — вимк.; 1–100 регулює силу)."
  - verticalStretch: 175
    $name: "↕️ Tall Clock Vertical Stretch (%)"
    $name:tr-TR: "↕️ Uzun Saat Dikey Uzatma (%)"
    $name:zh-CN: "↕️ 长时钟垂直拉伸 (%)"
    $name:zh-TW: "↕️ 長時鐘垂直延伸 (%)"
    $name:ru-RU: "↕️ Вертикальное растяжение Tall (%)"
    $name:de-DE: "↕️ Vertikale Streckung Tall (%)"
    $name:es-ES: "↕️ Estiramiento vertical Tall (%)"
    $name:pt-BR: "↕️ Alongamento vertical Tall (%)"
    $name:fr-FR: "↕️ Étirement vertical Tall (%)"
    $name:it-IT: "↕️ Estensione verticale Tall (%)"
    $name:pl-PL: "↕️ Rozciągnięcie pionowe Tall (%)"
    $name:ja-JP: "↕️ Tall 時計の垂直伸縮 (%)"
    $name:ko-KR: "↕️ Tall 시계 세로 늘리기 (%)"
    $name:uk-UA: "↕️ Вертикальне розтягнення Tall (%)"
    $description: "Adjusts the vertical height stretch of macOS Tall / Stretch digits (100 to 240 percent; 175 is the default tall lock screen look)."
    $description:tr-TR: "macOS Tall / Stretch rakamlarının dikey boy uzatma oranını ayarlar (%100 ile %240 arası; %175 varsayılan uzun kilit ekranı görünümüdür)."
    $description:zh-CN: "调整 macOS Tall / Stretch 数字的垂直高度拉伸比例（100% 至 240%；175% 为默认修长锁屏外观）。"
    $description:zh-TW: "調整 macOS Tall / Stretch 數字的垂直高度延伸比例（100% 至 240%；175% 為預設修長鎖定畫面外觀）。"
    $description:ru-RU: "Настраивает вертикальное вытягивание цифр macOS Tall / Stretch (от 100 до 240%; 175% — стандартный высокий вид)."
    $description:de-DE: "Passt die vertikale Höhenstreckung der macOS Tall / Stretch-Ziffern an (100 bis 240 Prozent; 175 ist der Standardwert)."
    $description:es-ES: "Ajusta el estiramiento vertical de los dígitos de macOS Tall / Stretch (100 a 240 por ciento; 175 es el valor predeterminado)."
    $description:pt-BR: "Ajusta o alongamento vertical dos dígitos do macOS Tall / Stretch (100 a 240 por cento; 175 é o padrão alto)."
    $description:fr-FR: "Règle l'étirement vertical des chiffres macOS Tall / Stretch (100 à 240 % ; 175 est l'apparence haute par défaut)."
    $description:it-IT: "Regola l'estensione verticale delle cifre di macOS Tall / Stretch (dal 100 al 240 percento; 175 è il valore predefinito)."
    $description:pl-PL: "Reguluje rozciągnięcie pionowe cyfr macOS Tall / Stretch (100 do 240 procent; 175 to domyślny wysoki styl)."
    $description:ja-JP: "macOS Tall / Stretch の数字の縦方向の伸びを調整します（100〜240%、既定値は 175）。"
    $description:ko-KR: "macOS Tall / Stretch 숫자의 세로 높이 비율을 조절합니다 (100~240%, 기본값 175)."
    $description:uk-UA: "Налаштовує вертикальне розтягнення цифр macOS Tall / Stretch (від 100 до 240%; 175 — стандартний високий вигляд)."
  $name: "🫧 macOS Liquid Glass"
  $name:tr-TR: "🫧 macOS Liquid Glass"
  $name:zh-CN: "🫧 macOS Liquid Glass"
  $name:zh-TW: "🫧 macOS Liquid Glass"
  $name:ru-RU: "🫧 macOS Liquid Glass"
  $name:de-DE: "🫧 macOS Liquid Glass"
  $name:es-ES: "🫧 macOS Liquid Glass"
  $name:pt-BR: "🫧 macOS Liquid Glass"
  $name:fr-FR: "🫧 macOS Liquid Glass"
  $name:it-IT: "🫧 macOS Liquid Glass"
  $name:pl-PL: "🫧 macOS Liquid Glass"
  $name:ja-JP: "🫧 macOS Liquid Glass"
  $name:ko-KR: "🫧 macOS Liquid Glass"
  $name:uk-UA: "🫧 macOS Liquid Glass"
- minimalistSettings:
  - variant: sonoma
    $name: "🧩 Minimalist Clock Style"
    $name:tr-TR: "🧩 Minimalist Saat Stili"
    $name:zh-CN: "🧩 极简时钟样式"
    $name:zh-TW: "🧩 極簡時鐘樣式"
    $name:ru-RU: "🧩 Стиль минималистичных часов"
    $name:de-DE: "🧩 Minimalistischer Uhrstil"
    $name:es-ES: "🧩 Estilo de reloj minimalista"
    $name:pt-BR: "🧩 Estilo do relógio minimalista"
    $name:fr-FR: "🧩 Style d'horloge minimaliste"
    $name:it-IT: "🧩 Stile orologio minimalista"
    $name:pl-PL: "🧩 Styl zegara minimalistycznego"
    $name:ja-JP: "🧩 ミニマル時計スタイル"
    $name:ko-KR: "🧩 미니멀리스트 시계 스타일"
    $name:uk-UA: "🧩 Стиль мінімалістичного годинника"
    $description: "Selects which minimalist clock variant to display when Clock Style is set to Minimalist Clocks."
    $description:tr-TR: "Saat Stili 'Minimalist Clocks' seçiliyken hangi minimalist saat varyantının gösterileceğini belirler."
    $description:zh-CN: "当时钟样式设为 Minimalist Clocks 时，选择要显示的极简时钟变体。"
    $description:zh-TW: "當時鐘樣式設為 Minimalist Clocks 時，選擇要顯示的極簡時鐘樣式。"
    $description:ru-RU: "Выбирает вариант минималистичных часов, когда в стиле часов выбрано Minimalist Clocks."
    $description:de-DE: "Wählt die minimalistische Uhrvariante aus, wenn als Uhrstil „Minimalist Clocks“ gewählt ist."
    $description:es-ES: "Selecciona la variante de reloj minimalista cuando el estilo de reloj es Minimalist Clocks."
    $description:pt-BR: "Seleciona a variante de relógio minimalista quando o estilo de relógio está em Minimalist Clocks."
    $description:fr-FR: "Sélectionne la variante d'horloge minimaliste lorsque le style d'horloge est défini sur Minimalist Clocks."
    $description:it-IT: "Seleziona la variante dell'orologio minimalista quando lo stile è impostato su Minimalist Clocks."
    $description:pl-PL: "Wybiera wariant zegara minimalistycznego, gdy styl zegara to Minimalist Clocks."
    $description:ja-JP: "時計スタイルが Minimalist Clocks のときに表示するミニマル時計のバリエーションを選択します。"
    $description:ko-KR: "시계 스타일이 Minimalist Clocks로 설정된 경우 표시할 미니멀리스트 시계 변형을 선택합니다."
    $description:uk-UA: "Вибирає варіант мінімалістичного годинника, коли стилем годинника обрано Minimalist Clocks."
    $options:
      - sonoma: "Minimalist Sonoma (Clean Typography)"
      - outlineSplit: "Outline Split (Solid Hour / Hollow Minute)"
      - dualWeightBar: "Dual-Weight Horizontal (Bold / Light)"
  - fontWeight: default
    $name: "🔤 Font Weight"
    $name:tr-TR: "🔤 Yazı Kalınlığı"
    $name:zh-CN: "🔤 字体粗细"
    $name:zh-TW: "🔤 字型粗細"
    $name:ru-RU: "🔤 Насыщенность шрифта"
    $name:de-DE: "🔤 Schriftstärke"
    $name:es-ES: "🔤 Grosor de fuente"
    $name:pt-BR: "🔤 Espessura da fonte"
    $name:fr-FR: "🔤 Épaisseur de police"
    $name:it-IT: "🔤 Spessore carattere"
    $name:pl-PL: "🔤 Grubość czcionki"
    $name:ja-JP: "🔤 フォントの太さ"
    $name:ko-KR: "🔤 글꼴 두께"
    $name:uk-UA: "🔤 Товщина шрифту"
    $description: "Overrides digit weight for Minimalist Clocks (Sonoma, Outline Split, and Dual-Weight Horizontal)."
    $description:tr-TR: "Minimalist Saatler (Sonoma, Outline Split ve Dual-Weight Horizontal) için rakam kalınlığını belirler."
    $description:zh-CN: "覆盖 Minimalist Clocks（Sonoma、Outline Split 和 Dual-Weight Horizontal）的数字粗细。"
    $description:zh-TW: "覆寫 Minimalist Clocks（Sonoma、Outline Split 與 Dual-Weight Horizontal）的數字粗細。"
    $description:ru-RU: "Переопределяет насыщенность цифр для Minimalist Clocks (Sonoma, Outline Split и Dual-Weight Horizontal)."
    $description:de-DE: "Überschreibt die Schriftstärke für Minimalist Clocks (Sonoma, Outline Split und Dual-Weight Horizontal)."
    $description:es-ES: "Anula el grosor de los dígitos en Minimalist Clocks (Sonoma, Outline Split y Dual-Weight Horizontal)."
    $description:pt-BR: "Substitui a espessura dos dígitos em Minimalist Clocks (Sonoma, Outline Split e Dual-Weight Horizontal)."
    $description:fr-FR: "Remplace l'épaisseur des chiffres pour Minimalist Clocks (Sonoma, Outline Split et Dual-Weight Horizontal)."
    $description:it-IT: "Sostituisce lo spessore delle cifre per Minimalist Clocks (Sonoma, Outline Split e Dual-Weight Horizontal)."
    $description:pl-PL: "Nadpisuje grubość cyfr dla Minimalist Clocks (Sonoma, Outline Split i Dual-Weight Horizontal)."
    $description:ja-JP: "Minimalist Clocks（Sonoma、Outline Split、Dual-Weight Horizontal）の数字の太さを上書きします。"
    $description:ko-KR: "Minimalist Clocks(Sonoma, Outline Split, Dual-Weight Horizontal)의 숫자 글꼴 두께를 재정의합니다."
    $description:uk-UA: "Перевизначає товщину цифр для Minimalist Clocks (Sonoma, Outline Split і Dual-Weight Horizontal)."
    $options:
      - default: "Theme Default"
      - thin: "Thin"
      - light: "Light"
      - normal: "Regular"
      - semibold: "SemiBold"
      - bold: "Bold"
    $options:tr-TR:
      - default: "Tema Varsayılanı"
      - thin: "İnce (Thin)"
      - light: "Hafif (Light)"
      - normal: "Normal (Regular)"
      - semibold: "Yarı Kalın (SemiBold)"
      - bold: "Kalın (Bold)"
    $options:zh-CN:
      - default: "主题默认"
      - thin: "极细 (Thin)"
      - light: "细体 (Light)"
      - normal: "常规 (Regular)"
      - semibold: "半粗体 (SemiBold)"
      - bold: "粗体 (Bold)"
    $options:zh-TW:
      - default: "佈景主題預設"
      - thin: "極細 (Thin)"
      - light: "細體 (Light)"
      - normal: "標準 (Regular)"
      - semibold: "半粗體 (SemiBold)"
      - bold: "粗體 (Bold)"
    $options:ru-RU:
      - default: "По умолчанию темы"
      - thin: "Тонкий (Thin)"
      - light: "Светлый (Light)"
      - normal: "Обычный (Regular)"
      - semibold: "Полужирный (SemiBold)"
      - bold: "Жирный (Bold)"
    $options:de-DE:
      - default: "Design-Standard"
      - thin: "Dünn (Thin)"
      - light: "Leicht (Light)"
      - normal: "Normal (Regular)"
      - semibold: "Halbfett (SemiBold)"
      - bold: "Fett (Bold)"
    $options:es-ES:
      - default: "Predeterminado del tema"
      - thin: "Fina (Thin)"
      - light: "Ligera (Light)"
      - normal: "Normal (Regular)"
      - semibold: "Seminegrita (SemiBold)"
      - bold: "Negrita (Bold)"
    $options:pt-BR:
      - default: "Padrão do tema"
      - thin: "Fina (Thin)"
      - light: "Leve (Light)"
      - normal: "Normal (Regular)"
      - semibold: "Seminegrito (SemiBold)"
      - bold: "Negrito (Bold)"
    $options:fr-FR:
      - default: "Par défaut du thème"
      - thin: "Fin (Thin)"
      - light: "Léger (Light)"
      - normal: "Normal (Regular)"
      - semibold: "Semi-gras (SemiBold)"
      - bold: "Gras (Bold)"
    $options:it-IT:
      - default: "Predefinito del tema"
      - thin: "Sottile (Thin)"
      - light: "Leggero (Light)"
      - normal: "Normale (Regular)"
      - semibold: "Semigrassetto (SemiBold)"
      - bold: "Grassetto (Bold)"
    $options:pl-PL:
      - default: "Domyślna motywu"
      - thin: "Cienka (Thin)"
      - light: "Lekka (Light)"
      - normal: "Zwykła (Regular)"
      - semibold: "Półgruba (SemiBold)"
      - bold: "Pogrubiona (Bold)"
    $options:ja-JP:
      - default: "テーマ既定値"
      - thin: "極細 (Thin)"
      - light: "細字 (Light)"
      - normal: "標準 (Regular)"
      - semibold: "中太 (SemiBold)"
      - bold: "太字 (Bold)"
    $options:ko-KR:
      - default: "테마 기본값"
      - thin: "가는체 (Thin)"
      - light: "가벼운체 (Light)"
      - normal: "보통 (Regular)"
      - semibold: "중간 굵기 (SemiBold)"
      - bold: "굵게 (Bold)"
    $options:uk-UA:
      - default: "За замовчуванням теми"
      - thin: "Тонкий (Thin)"
      - light: "Світлий (Light)"
      - normal: "Звичайний (Regular)"
      - semibold: "Напівжирний (SemiBold)"
      - bold: "Жирний (Bold)"
  - textColor: default
    $name: "🎨 Text Color"
    $name:tr-TR: "🎨 Metin Rengi"
    $name:zh-CN: "🎨 文本颜色"
    $name:zh-TW: "🎨 文字色彩"
    $name:ru-RU: "🎨 Цвет текста"
    $name:de-DE: "🎨 Textfarbe"
    $name:es-ES: "🎨 Color del texto"
    $name:pt-BR: "🎨 Cor do texto"
    $name:fr-FR: "🎨 Couleur du texte"
    $name:it-IT: "🎨 Colore testo"
    $name:pl-PL: "🎨 Kolor tekstu"
    $name:ja-JP: "🎨 テキストカラー"
    $name:ko-KR: "🎨 텍스트 색상"
    $name:uk-UA: "🎨 Колір тексту"
    $description: "Color for Minimalist Clocks text."
    $description:tr-TR: "Minimalist Saatler metninin rengi."
    $description:zh-CN: "Minimalist Clocks 时钟文本的颜色。"
    $description:zh-TW: "Minimalist Clocks 時鐘文字的色彩。"
    $description:ru-RU: "Цвет текста часов для Minimalist Clocks."
    $description:de-DE: "Textfarbe für Minimalist Clocks."
    $description:es-ES: "Color del texto para Minimalist Clocks."
    $description:pt-BR: "Cor do texto para Minimalist Clocks."
    $description:fr-FR: "Couleur du texte pour Minimalist Clocks."
    $description:it-IT: "Colore del testo per Minimalist Clocks."
    $description:pl-PL: "Kolor tekstu dla Minimalist Clocks."
    $description:ja-JP: "Minimalist Clocks の時計テキストの色。"
    $description:ko-KR: "Minimalist Clocks 시계 텍스트의 색상입니다."
    $description:uk-UA: "Колір тексту годинника для Minimalist Clocks."
    $options:
      - default: "🎨 Theme Default (White)"
      - white: "⚪ Pure White"
      - black: "⚫ Black"
      - red: "🔴 Red"
      - orange: "🟠 Orange"
      - yellow: "🟡 Yellow"
      - silver: "🩶 Soft Silver"
      - cyan: "🩵 Electric Cyan"
      - blue: "🔵 Sky Blue"
      - green: "🟢 Matrix Green"
      - amber: "🔶 Warm Amber"
      - coral: "🪸 Coral Red"
      - magenta: "🩷 Neon Magenta"
      - violet: "🟣 Soft Violet"
    $options:tr-TR:
      - default: "🎨 Tema Varsayılanı (Beyaz)"
      - white: "⚪ Saf Beyaz"
      - black: "⚫ Siyah"
      - red: "🔴 Kırmızı"
      - orange: "🟠 Turuncu"
      - yellow: "🟡 Sarı"
      - silver: "🩶 Yumuşak Gümüş"
      - cyan: "🩵 Elektrik Camgöbeği (Cyan)"
      - blue: "🔵 Gök Mavisi"
      - green: "🟢 Matrix Yeşili"
      - amber: "🔶 Sıcak Kehribar"
      - coral: "🪸 Mercan Kırmızısı"
      - magenta: "🩷 Neon Eflatun (Magenta)"
      - violet: "🟣 Yumuşak Mor"
    $options:zh-CN:
      - default: "🎨 主题默认（白色）"
      - white: "⚪ 纯白"
      - black: "⚫ 黑色"
      - red: "🔴 红色"
      - orange: "🟠 橙色"
      - yellow: "🟡 黄色"
      - silver: "🩶 柔和银"
      - cyan: "🩵 电光青"
      - blue: "🔵 天蓝"
      - green: "🟢 矩阵绿"
      - amber: "🔶 暖琥珀"
      - coral: "🪸 珊瑚红"
      - magenta: "🩷 霓虹品红"
      - violet: "🟣 柔紫"
    $options:zh-TW:
      - default: "🎨 佈景主題預設（白色）"
      - white: "⚪ 純白"
      - black: "⚫ 黑色"
      - red: "🔴 紅色"
      - orange: "🟠 橙色"
      - yellow: "🟡 黃色"
      - silver: "🩶 柔和銀"
      - cyan: "🩵 電光青"
      - blue: "🔵 天藍"
      - green: "🟢 矩陣綠"
      - amber: "🔶 暖琥珀"
      - coral: "🪸 珊瑚紅"
      - magenta: "🩷 霓虹洋紅"
      - violet: "🟣 柔紫"
    $options:ru-RU:
      - default: "🎨 По умолчанию темы (белый)"
      - white: "⚪ Чистый белый"
      - black: "⚫ Чёрный"
      - red: "🔴 Красный"
      - orange: "🟠 Оранжевый"
      - yellow: "🟡 Жёлтый"
      - silver: "🩶 Мягкое серебро"
      - cyan: "🩵 Электрический циан"
      - blue: "🔵 Небесно-голубой"
      - green: "🟢 Матричный зелёный"
      - amber: "🔶 Тёплый янтарный"
      - coral: "🪸 Кораллово-красный"
      - magenta: "🩷 Неоновая маджента"
      - violet: "🟣 Мягкий фиолетовый"
    $options:de-DE:
      - default: "🎨 Design-Standard (Weiß)"
      - white: "⚪ Reinweiß"
      - black: "⚫ Schwarz"
      - red: "🔴 Rot"
      - orange: "🟠 Orange"
      - yellow: "🟡 Gelb"
      - silver: "🩶 Sanftes Silber"
      - cyan: "🩵 Elektrisches Cyan"
      - blue: "🔵 Himmelblau"
      - green: "🟢 Matrix-Grün"
      - amber: "🔶 Warmes Bernstein"
      - coral: "🪸 Korallenrot"
      - magenta: "🩷 Neon-Magenta"
      - violet: "🟣 Sanftes Violett"
    $options:es-ES:
      - default: "🎨 Predeterminado del tema (Blanco)"
      - white: "⚪ Blanco puro"
      - black: "⚫ Negro"
      - red: "🔴 Rojo"
      - orange: "🟠 Naranja"
      - yellow: "🟡 Amarillo"
      - silver: "🩶 Plata suave"
      - cyan: "🩵 Cian eléctrico"
      - blue: "🔵 Azul cielo"
      - green: "🟢 Verde Matrix"
      - amber: "🔶 Ámbar cálido"
      - coral: "🪸 Rojo coral"
      - magenta: "🩷 Magenta neón"
      - violet: "🟣 Violeta suave"
    $options:pt-BR:
      - default: "🎨 Padrão do tema (Branco)"
      - white: "⚪ Branco puro"
      - black: "⚫ Preto"
      - red: "🔴 Vermelho"
      - orange: "🟠 Laranja"
      - yellow: "🟡 Amarelo"
      - silver: "🩶 Prata suave"
      - cyan: "🩵 Ciano elétrico"
      - blue: "🔵 Azul celeste"
      - green: "🟢 Verde Matrix"
      - amber: "🔶 Âmbar quente"
      - coral: "🪸 Vermelho coral"
      - magenta: "🩷 Magenta neon"
      - violet: "🟣 Violeta suave"
    $options:fr-FR:
      - default: "🎨 Par défaut du thème (Blanc)"
      - white: "⚪ Blanc pur"
      - black: "⚫ Noir"
      - red: "🔴 Rouge"
      - orange: "🟠 Orange"
      - yellow: "🟡 Jaune"
      - silver: "🩶 Argent doux"
      - cyan: "🩵 Cyan électrique"
      - blue: "🔵 Bleu ciel"
      - green: "🟢 Vert Matrix"
      - amber: "🔶 Ambre chaud"
      - coral: "🪸 Rouge corail"
      - magenta: "🩷 Magenta néon"
      - violet: "🟣 Violet doux"
    $options:it-IT:
      - default: "🎨 Predefinito del tema (Bianco)"
      - white: "⚪ Bianco puro"
      - black: "⚫ Nero"
      - red: "🔴 Rosso"
      - orange: "🟠 Arancione"
      - yellow: "🟡 Giallo"
      - silver: "🩶 Argento tenue"
      - cyan: "🩵 Ciano elettrico"
      - blue: "🔵 Blu cielo"
      - green: "🟢 Verde Matrix"
      - amber: "🔶 Ambra caldo"
      - coral: "🪸 Rosso corallo"
      - magenta: "🩷 Magenta neon"
      - violet: "🟣 Viola tenue"
    $options:pl-PL:
      - default: "🎨 Domyślny motywu (Biel)"
      - white: "⚪ Czysta biel"
      - black: "⚫ Czarny"
      - red: "🔴 Czerwony"
      - orange: "🟠 Pomarańczowy"
      - yellow: "🟡 Żółty"
      - silver: "🩶 Miękkie srebro"
      - cyan: "🩵 Elektryczny cyjan"
      - blue: "🔵 Błękit nieba"
      - green: "🟢 Zieleń Matrix"
      - amber: "🔶 Ciepły bursztyn"
      - coral: "🪸 Koralowa czerwień"
      - magenta: "🩷 Neonowa magenta"
      - violet: "🟣 Delikatny fiolet"
    $options:ja-JP:
      - default: "🎨 テーマ既定値（白）"
      - white: "⚪ ピュアホワイト"
      - black: "⚫ ブラック"
      - red: "🔴 レッド"
      - orange: "🟠 オレンジ"
      - yellow: "🟡 イエロー"
      - silver: "🩶 ソフトシルバー"
      - cyan: "🩵 エレクトリックシアン"
      - blue: "🔵 スカイブルー"
      - green: "🟢 マトリックスグリーン"
      - amber: "🔶 ウォームアンバー"
      - coral: "🪸 コーラルレッド"
      - magenta: "🩷 ネオンマゼンタ"
      - violet: "🟣 ソフトバイオレット"
    $options:ko-KR:
      - default: "🎨 테마 기본값 (흰색)"
      - white: "⚪ 순수 흰색"
      - black: "⚫ 블랙"
      - red: "🔴 레드"
      - orange: "🟠 오렌지"
      - yellow: "🟡 옐로우"
      - silver: "🩶 부드러운 실버"
      - cyan: "🩵 일렉트릭 시안"
      - blue: "🔵 스카이 블루"
      - green: "🟢 매트릭스 그린"
      - amber: "🔶 따뜻한 앰버"
      - coral: "🪸 코랄 레드"
      - magenta: "🩷 네온 마젠타"
      - violet: "🟣 부드러운 바이올렛"
    $options:uk-UA:
      - default: "🎨 За замовчуванням теми (Білий)"
      - white: "⚪ Чистий білий"
      - black: "⚫ Чорний"
      - red: "🔴 Червоний"
      - orange: "🟠 Помаранчевий"
      - yellow: "🟡 Жовтий"
      - silver: "🩶 М'яке срібло"
      - cyan: "🩵 Електричний ціан"
      - blue: "🔵 Небесно-блакитний"
      - green: "🟢 Матричний зелений"
      - amber: "🔶 Теплий бурштиновий"
      - coral: "🪸 Коралово-червоний"
      - magenta: "🩷 Неонова маджента"
      - violet: "🟣 М'який фіолетовий"
  - fontFamily: default
    $name: "🔤 Font Family"
    $name:tr-TR: "🔤 Yazı Tipi"
    $name:zh-CN: "🔤 字体"
    $name:zh-TW: "🔤 字型"
    $name:ru-RU: "🔤 Шрифт"
    $name:de-DE: "🔤 Schriftart"
    $name:es-ES: "🔤 Fuente"
    $name:pt-BR: "🔤 Fonte"
    $name:fr-FR: "🔤 Police"
    $name:it-IT: "🔤 Carattere"
    $name:pl-PL: "🔤 Czcionka"
    $name:ja-JP: "🔤 フォント"
    $name:ko-KR: "🔤 글꼴"
    $name:uk-UA: "🔤 Шрифт"
    $description: "Font used for Minimalist Clocks."
    $description:tr-TR: "Minimalist Saatler için kullanılacak yazı tipi."
    $description:zh-CN: "Minimalist Clocks 使用的字体。"
    $description:zh-TW: "Minimalist Clocks 使用的字型。"
    $description:ru-RU: "Шрифт для Minimalist Clocks."
    $description:de-DE: "Schriftart für Minimalist Clocks."
    $description:es-ES: "Fuente utilizada para Minimalist Clocks."
    $description:pt-BR: "Fonte usada para Minimalist Clocks."
    $description:fr-FR: "Police utilisée pour Minimalist Clocks."
    $description:it-IT: "Carattere usato per Minimalist Clocks."
    $description:pl-PL: "Czcionka używana dla Minimalist Clocks."
    $description:ja-JP: "Minimalist Clocks に使用するフォント。"
    $description:ko-KR: "Minimalist Clocks에 사용할 글꼴입니다."
    $description:uk-UA: "Шрифт для Minimalist Clocks."
    $options:
      - default: "Theme Default"
      - Segoe UI Variable Display: "Segoe UI Variable Display"
      - Segoe UI Light: "Segoe UI Light"
      - Bahnschrift: "Bahnschrift"
      - Impact: "Impact"
      - Consolas: "Consolas"
      - Calibri Light: "Calibri Light"
      - Georgia: "Georgia"
      - Trebuchet MS: "Trebuchet MS"
    $options:tr-TR:
      - default: "Tema Varsayılanı"
      - Segoe UI Variable Display: "Segoe UI Variable Display"
      - Segoe UI Light: "Segoe UI Light"
      - Bahnschrift: "Bahnschrift"
      - Impact: "Impact"
      - Consolas: "Consolas"
      - Calibri Light: "Calibri Light"
      - Georgia: "Georgia"
      - Trebuchet MS: "Trebuchet MS"
    $options:zh-CN:
      - default: "主题默认"
      - Segoe UI Variable Display: "Segoe UI Variable Display"
      - Segoe UI Light: "Segoe UI Light"
      - Bahnschrift: "Bahnschrift"
      - Impact: "Impact"
      - Consolas: "Consolas"
      - Calibri Light: "Calibri Light"
      - Georgia: "Georgia"
      - Trebuchet MS: "Trebuchet MS"
    $options:zh-TW:
      - default: "佈景主題預設"
      - Segoe UI Variable Display: "Segoe UI Variable Display"
      - Segoe UI Light: "Segoe UI Light"
      - Bahnschrift: "Bahnschrift"
      - Impact: "Impact"
      - Consolas: "Consolas"
      - Calibri Light: "Calibri Light"
      - Georgia: "Georgia"
      - Trebuchet MS: "Trebuchet MS"
    $options:ru-RU:
      - default: "По умолчанию темы"
      - Segoe UI Variable Display: "Segoe UI Variable Display"
      - Segoe UI Light: "Segoe UI Light"
      - Bahnschrift: "Bahnschrift"
      - Impact: "Impact"
      - Consolas: "Consolas"
      - Calibri Light: "Calibri Light"
      - Georgia: "Georgia"
      - Trebuchet MS: "Trebuchet MS"
    $options:de-DE:
      - default: "Design-Standard"
      - Segoe UI Variable Display: "Segoe UI Variable Display"
      - Segoe UI Light: "Segoe UI Light"
      - Bahnschrift: "Bahnschrift"
      - Impact: "Impact"
      - Consolas: "Consolas"
      - Calibri Light: "Calibri Light"
      - Georgia: "Georgia"
      - Trebuchet MS: "Trebuchet MS"
    $options:es-ES:
      - default: "Predeterminado del tema"
      - Segoe UI Variable Display: "Segoe UI Variable Display"
      - Segoe UI Light: "Segoe UI Light"
      - Bahnschrift: "Bahnschrift"
      - Impact: "Impact"
      - Consolas: "Consolas"
      - Calibri Light: "Calibri Light"
      - Georgia: "Georgia"
      - Trebuchet MS: "Trebuchet MS"
    $options:pt-BR:
      - default: "Padrão do tema"
      - Segoe UI Variable Display: "Segoe UI Variable Display"
      - Segoe UI Light: "Segoe UI Light"
      - Bahnschrift: "Bahnschrift"
      - Impact: "Impact"
      - Consolas: "Consolas"
      - Calibri Light: "Calibri Light"
      - Georgia: "Georgia"
      - Trebuchet MS: "Trebuchet MS"
    $options:fr-FR:
      - default: "Par défaut du thème"
      - Segoe UI Variable Display: "Segoe UI Variable Display"
      - Segoe UI Light: "Segoe UI Light"
      - Bahnschrift: "Bahnschrift"
      - Impact: "Impact"
      - Consolas: "Consolas"
      - Calibri Light: "Calibri Light"
      - Georgia: "Georgia"
      - Trebuchet MS: "Trebuchet MS"
    $options:it-IT:
      - default: "Predefinito del tema"
      - Segoe UI Variable Display: "Segoe UI Variable Display"
      - Segoe UI Light: "Segoe UI Light"
      - Bahnschrift: "Bahnschrift"
      - Impact: "Impact"
      - Consolas: "Consolas"
      - Calibri Light: "Calibri Light"
      - Georgia: "Georgia"
      - Trebuchet MS: "Trebuchet MS"
    $options:pl-PL:
      - default: "Domyślna motywu"
      - Segoe UI Variable Display: "Segoe UI Variable Display"
      - Segoe UI Light: "Segoe UI Light"
      - Bahnschrift: "Bahnschrift"
      - Impact: "Impact"
      - Consolas: "Consolas"
      - Calibri Light: "Calibri Light"
      - Georgia: "Georgia"
      - Trebuchet MS: "Trebuchet MS"
    $options:ja-JP:
      - default: "テーマ既定値"
      - Segoe UI Variable Display: "Segoe UI Variable Display"
      - Segoe UI Light: "Segoe UI Light"
      - Bahnschrift: "Bahnschrift"
      - Impact: "Impact"
      - Consolas: "Consolas"
      - Calibri Light: "Calibri Light"
      - Georgia: "Georgia"
      - Trebuchet MS: "Trebuchet MS"
    $options:ko-KR:
      - default: "테마 기본값"
      - Segoe UI Variable Display: "Segoe UI Variable Display"
      - Segoe UI Light: "Segoe UI Light"
      - Bahnschrift: "Bahnschrift"
      - Impact: "Impact"
      - Consolas: "Consolas"
      - Calibri Light: "Calibri Light"
      - Georgia: "Georgia"
      - Trebuchet MS: "Trebuchet MS"
    $options:uk-UA:
      - default: "За замовчуванням теми"
      - Segoe UI Variable Display: "Segoe UI Variable Display"
      - Segoe UI Light: "Segoe UI Light"
      - Bahnschrift: "Bahnschrift"
      - Impact: "Impact"
      - Consolas: "Consolas"
      - Calibri Light: "Calibri Light"
      - Georgia: "Georgia"
      - Trebuchet MS: "Trebuchet MS"
  - showShadow: true
    $name: "🌫️ Show Drop Shadow"
    $name:tr-TR: "🌫️ Alt Gölgeyi Göster"
    $name:zh-CN: "🌫️ 显示投影"
    $name:zh-TW: "🌫️ 顯示陰影"
    $name:ru-RU: "🌫️ Показывать тень"
    $name:de-DE: "🌫️ Schlagschatten anzeigen"
    $name:es-ES: "🌫️ Mostrar sombra"
    $name:pt-BR: "🌫️ Mostrar sombra"
    $name:fr-FR: "🌫️ Afficher l'ombre portée"
    $name:it-IT: "🌫️ Mostra ombra"
    $name:pl-PL: "🌫️ Pokaż cień"
    $name:ja-JP: "🌫️ ドロップシャドウを表示"
    $name:ko-KR: "🌫️ 그림자 표시"
    $name:uk-UA: "🌫️ Показувати тінь"
    $description: "Enables the atmospheric drop-shadow layer for better legibility."
    $description:tr-TR: "Okunabilirliği artıran atmosferik gölge katmanını etkinleştirir."
    $description:zh-CN: "启用可提升可读性的柔和投影层。"
    $description:zh-TW: "啟用可提升可讀性的柔和陰影層。"
    $description:ru-RU: "Включает мягкий слой тени для лучшей читаемости."
    $description:de-DE: "Aktiviert die dezente Schattenebene für bessere Lesbarkeit."
    $description:es-ES: "Activa la capa de sombra atmosférica para mejorar la legibilidad."
    $description:pt-BR: "Ativa a camada de sombra atmosférica para melhor legibilidade."
    $description:fr-FR: "Active l'ombre portée atmosphérique pour une meilleure lisibilité."
    $description:it-IT: "Attiva il livello d'ombra atmosferica per una migliore leggibilità."
    $description:pl-PL: "Włącza warstwę miękkiego cienia dla lepszej czytelności."
    $description:ja-JP: "視認性を高めるドロップシャドウ層を有効にします。"
    $description:ko-KR: "가독성을 높여주는 그림자 레이어를 활성화합니다."
    $description:uk-UA: "Вмикає м'який шар тіні для кращої читабельності."
  - liquidGlass: -1
    $name: "🫧 Liquid Glass Intensity"
    $name:tr-TR: "🫧 Liquid Glass Yoğunluğu"
    $name:zh-CN: "🫧 液态玻璃强度"
    $name:zh-TW: "🫧 液態玻璃強度"
    $name:ru-RU: "🫧 Интенсивность Liquid Glass"
    $name:de-DE: "🫧 Liquid-Glass-Intensität"
    $name:es-ES: "🫧 Intensidad de Liquid Glass"
    $name:pt-BR: "🫧 Intensidade do Liquid Glass"
    $name:fr-FR: "🫧 Intensité Liquid Glass"
    $name:it-IT: "🫧 Intensità Liquid Glass"
    $name:pl-PL: "🫧 Intensywność Liquid Glass"
    $name:ja-JP: "🫧 Liquid Glass 強度"
    $name:ko-KR: "🫧 리퀴드 글래스 강도"
    $name:uk-UA: "🫧 Інтенсивність Liquid Glass"
    $description: "Liquid Glass translucency, live backdrop blur, and specular rim intensity for Minimalist Clocks (-1 uses theme default — 80 for Sonoma, 0 for Outline Split & Dual-Weight; 0 disables glass; 1 to 100 adjusts strength)."
    $description:tr-TR: "Minimalist Saatler için Liquid Glass saydamlık, canlı arka plan bulanıklığı ve kenar parlaklığı (-1 tema varsayılanını kullanır — Sonoma için 80, Outline Split ve Dual-Weight için 0; 0 cam efektini kapatır; 1–100 arası yoğunluğu ayarlar)."
    $description:zh-CN: "Minimalist Clocks 的液态玻璃半透明、实时背景模糊及高光描边强度（-1 使用主题默认值——Sonoma 为 80，Outline Split 与 Dual-Weight 为 0；0 关闭玻璃效果；1 到 100 调整强度）。"
    $description:zh-TW: "Minimalist Clocks 的液態玻璃半透明、即時背景模糊與高光邊緣強度（-1 使用佈景主題預設值——Sonoma 為 80，Outline Split 與 Dual-Weight 為 0；0 關閉玻璃效果；1 至 100 調整強度）。"
    $description:ru-RU: "Прозрачность Liquid Glass, размытие фона и блики по краям для Minimalist Clocks (-1 — по умолчанию темы: 80 для Sonoma, 0 для Outline Split и Dual-Weight; 0 — выкл.; от 1 до 100 — сила эффекта)."
    $description:de-DE: "Liquid-Glass-Transparenz, Live-Hintergrundunschärfe und Glanzkanten für Minimalist Clocks (-1 nutzt Design-Standard — 80 für Sonoma, 0 für Outline Split & Dual-Weight; 0 deaktiviert Glas; 1 bis 100 regelt die Stärke)."
    $description:es-ES: "Translucidez Liquid Glass, desenfoque de fondo en vivo y brillo de borde para Minimalist Clocks (-1 usa predeterminado del tema — 80 en Sonoma, 0 en Outline Split y Dual-Weight; 0 desactiva el cristal; 1 a 100 ajusta intensidad)."
    $description:pt-BR: "Translucidez Liquid Glass, desfoque ao vivo do fundo e brilho de borda para Minimalist Clocks (-1 usa padrão do tema — 80 no Sonoma, 0 em Outline Split e Dual-Weight; 0 desativa o vidro; 1 a 100 ajusta intensidade)."
    $description:fr-FR: "Translucidité Liquid Glass, flou d'arrière-plan en direct et reflets spéculaires pour Minimalist Clocks (-1 utilise la valeur par défaut — 80 pour Sonoma, 0 pour Outline Split et Dual-Weight ; 0 désactive ; 1 à 100 règle l'intensité)."
    $description:it-IT: "Traslucenza Liquid Glass, sfocatura dello sfondo in tempo reale e riflessi sui bordi per Minimalist Clocks (-1 usa il valore predefinito — 80 per Sonoma, 0 per Outline Split e Dual-Weight; 0 disattiva; 1–100 regola l'intensità)."
    $description:pl-PL: "Przezroczystość Liquid Glass, rozmycie tła na żywo i połysk krawędzi dla Minimalist Clocks (-1 używa domyślnej wartości motywu — 80 dla Sonoma, 0 dla Outline Split i Dual-Weight; 0 wyłącza szkło; 1–100 reguluje siłę)."
    $description:ja-JP: "Minimalist Clocks の Liquid Glass の透明度、背景ぼかし、エッジの反射強度（-1 はテーマ既定値 — Sonoma は 80、Outline Split と Dual-Weight は 0、0 で無効、1〜100 で強さを調整）。"
    $description:ko-KR: "Minimalist Clocks의 리퀴드 글래스 투명도, 실시간 배경 흐림, 테두리 광택 강도입니다 (-1은 테마 기본값 — Sonoma는 80, Outline Split 및 Dual-Weight는 0, 0은 끄기, 1~100은 강도 조절)."
    $description:uk-UA: "Напівпрозорість Liquid Glass, розмиття фону в реальному часі та відблиски країв для Minimalist Clocks (-1 — за замовчуванням теми: 80 для Sonoma, 0 для Outline Split і Dual-Weight; 0 — вимк.; 1–100 регулює силу)."
  $name: "✨ Minimalist Clocks"
  $name:tr-TR: "✨ Minimalist Saatler"
  $name:zh-CN: "✨ Minimalist Clocks"
  $name:zh-TW: "✨ Minimalist Clocks"
  $name:ru-RU: "✨ Minimalist Clocks"
  $name:de-DE: "✨ Minimalist Clocks"
  $name:es-ES: "✨ Minimalist Clocks"
  $name:pt-BR: "✨ Minimalist Clocks"
  $name:fr-FR: "✨ Minimalist Clocks"
  $name:it-IT: "✨ Minimalist Clocks"
  $name:pl-PL: "✨ Minimalist Clocks"
  $name:ja-JP: "✨ Minimalist Clocks"
  $name:ko-KR: "✨ Minimalist Clocks"
  $name:uk-UA: "✨ Minimalist Clocks"
- verticalSettings:
  - variant: bahnschrift
    $name: "🧩 Vertical Clock Style"
    $name:tr-TR: "🧩 Dikey Saat Stili"
    $name:zh-CN: "🧩 垂直时钟样式"
    $name:zh-TW: "🧩 垂直時鐘樣式"
    $name:ru-RU: "🧩 Стиль вертикальных часов"
    $name:de-DE: "🧩 Vertikaler Uhrstil"
    $name:es-ES: "🧩 Estilo de reloj vertical"
    $name:pt-BR: "🧩 Estilo do relógio vertical"
    $name:fr-FR: "🧩 Style d'horloge verticale"
    $name:it-IT: "🧩 Stile orologio verticale"
    $name:pl-PL: "🧩 Styl zegara pionowego"
    $name:ja-JP: "🧩 縦型時計スタイル"
    $name:ko-KR: "🧩 세로 시계 스타일"
    $name:uk-UA: "🧩 Стиль вертикального годинника"
    $description: "Selects which vertical stack clock variant to display when Clock Style is set to Vertical Clocks."
    $description:tr-TR: "Saat Stili 'Vertical Clocks' seçiliyken hangi dikey saat varyantının gösterileceğini belirler."
    $description:zh-CN: "当时钟样式设为 Vertical Clocks 时，选择要显示的垂直堆叠时钟变体。"
    $description:zh-TW: "當時鐘樣式設為 Vertical Clocks 時，選擇要顯示的垂直堆疊時鐘樣式。"
    $description:ru-RU: "Выбирает вариант вертикальных часов, когда в стиле часов выбрано Vertical Clocks."
    $description:de-DE: "Wählt die vertikale Uhrvariante aus, wenn als Uhrstil „Vertical Clocks“ gewählt ist."
    $description:es-ES: "Selecciona la variante de reloj vertical cuando el estilo de reloj es Vertical Clocks."
    $description:pt-BR: "Seleciona a variante de relógio vertical quando o estilo de relógio está em Vertical Clocks."
    $description:fr-FR: "Sélectionne la variante d'horloge verticale lorsque le style d'horloge est défini sur Vertical Clocks."
    $description:it-IT: "Seleziona la variante dell'orologio verticale quando lo stile è impostato su Vertical Clocks."
    $description:pl-PL: "Wybiera wariant zegara pionowego, gdy styl zegara to Vertical Clocks."
    $description:ja-JP: "時計スタイルが Vertical Clocks のときに表示する縦型時計のバリエーションを選択します。"
    $description:ko-KR: "시계 스타일이 Vertical Clocks로 설정된 경우 표시할 세로 시계 변형을 선택합니다."
    $description:uk-UA: "Вибирає варіант вертикального годинника, коли стилем годинника обрано Vertical Clocks."
    $options:
      - bahnschrift: "Vertical Pixel / Nothing OS (Bahnschrift)"
      - segoe: "Vertical Modern / Dual Weight (Segoe UI)"
      - impact: "Vertical Poster / Heavy Impact (Impact)"
  - rowSpacing: 0
    $name: "↕️ Row Spacing Offset (px)"
    $name:tr-TR: "↕️ Satır Aralığı Ofseti (px)"
    $name:zh-CN: "↕️ 行间距偏移 (px)"
    $name:zh-TW: "↕️ 行距位移 (px)"
    $name:ru-RU: "↕️ Смещение межстрочного интервала (пикс.)"
    $name:de-DE: "↕️ Zeilenabstand-Versatz (px)"
    $name:es-ES: "↕️ Ajuste de espacio entre filas (px)"
    $name:pt-BR: "↕️ Ajuste de espaçamento entre linhas (px)"
    $name:fr-FR: "↕️ Décalage d'espacement des lignes (px)"
    $name:it-IT: "↕️ Offset spaziatura righe (px)"
    $name:pl-PL: "↕️ Przesunięcie odstępu wierszy (px)"
    $name:ja-JP: "↕️ 行間オフセット (px)"
    $name:ko-KR: "↕️ 행 간격 오프셋 (px)"
    $name:uk-UA: "↕️ Зсув міжрядкового інтервалу (пікс.)"
    $description: "Adjusts vertical gap between hour and minute rows (-60 to +120 px; 0 is theme default)."
    $description:tr-TR: "Saat ve dakika satırları arasındaki dikey boşluğu ayarlar (-60 ile +120 px; 0 tema varsayılanıdır)."
    $description:zh-CN: "调整小时行与分钟行之间的垂直间距（-60 到 +120 px；0 为主题默认值）。"
    $description:zh-TW: "調整小時列與分鐘列之間的垂直間距（-60 到 +120 px；0 為佈景主題預設值）。"
    $description:ru-RU: "Регулирует вертикальный зазор между строками часов и минут (от -60 до +120 пикс.; 0 — по умолчанию темы)."
    $description:de-DE: "Passt den vertikalen Abstand zwischen Stunden- und Minutenzeile an (-60 bis +120 px; 0 ist Design-Standard)."
    $description:es-ES: "Ajusta el espacio vertical entre las filas de hora y minuto (-60 a +120 px; 0 es el valor predeterminado)."
    $description:pt-BR: "Ajusta o espaço vertical entre as linhas de hora e minuto (-60 a +120 px; 0 é o padrão do tema)."
    $description:fr-FR: "Ajuste l'espace vertical entre les lignes des heures et des minutes (-60 à +120 px ; 0 par défaut)."
    $description:it-IT: "Regola la distanza verticale tra le righe di ore e minuti (da -60 a +120 px; 0 è il valore predefinito)."
    $description:pl-PL: "Dostosowuje pionowy odstęp między wierszami godzin i minut (od -60 do +120 px; 0 to domyślny odstęp)."
    $description:ja-JP: "時と分の行間の垂直スペースを調整します（-60〜+120 px、0 でテーマ既定値）。"
    $description:ko-KR: "시와 분 행 사이의 세로 간격을 조정합니다(-60~+120 px, 0은 테마 기본값)."
    $description:uk-UA: "Регулює вертикальний проміжок між рядками годин і хвилин (від -60 до +120 пікс.; 0 — за замовчуванням)."
  - minuteOpacity: 0
    $name: "🌗 Minute Opacity (%)"
    $name:tr-TR: "🌗 Dakika Opaklığı (%)"
    $name:zh-CN: "🌗 分钟不透明度 (%)"
    $name:zh-TW: "🌗 分鐘不透明度 (%)"
    $name:ru-RU: "🌗 Прозрачность минут (%)"
    $name:de-DE: "🌗 Minutendeckkraft (%)"
    $name:es-ES: "🌗 Opacidad de los minutos (%)"
    $name:pt-BR: "🌗 Opacidade dos minutos (%)"
    $name:fr-FR: "🌗 Opacité des minutes (%)"
    $name:it-IT: "🌗 Opacità minuti (%)"
    $name:pl-PL: "🌗 Przezroczystość minut (%)"
    $name:ja-JP: "🌗 分の不透明度 (%)"
    $name:ko-KR: "🌗 분 불투명도 (%)"
    $name:uk-UA: "🌗 Прозорість хвилин (%)"
    $description: "Overrides minute row opacity (10 to 100%; 0 uses the theme default)."
    $description:tr-TR: "Dakika satırının opaklığını belirler (%10 ile %100 arası; 0 tema varsayılanını kullanır)."
    $description:zh-CN: "覆盖分钟行的不透明度（10 到 100%；0 使用主题默认值）。"
    $description:zh-TW: "覆寫分鐘列的不透明度（10 到 100%；0 使用佈景主題預設值）。"
    $description:ru-RU: "Переопределяет непрозрачность строки минут (от 10 до 100%; 0 — по умолчанию темы)."
    $description:de-DE: "Überschreibt die Deckkraft der Minutenzeile (10 bis 100 %; 0 verwendet den Design-Standard)."
    $description:es-ES: "Anula la opacidad de la fila de minutos (10 a 100%; 0 usa el valor predeterminado)."
    $description:pt-BR: "Substitui a opacidade da linha dos minutos (10 a 100%; 0 usa o padrão do tema)."
    $description:fr-FR: "Remplace l'opacité de la ligne des minutes (10 à 100 % ; 0 utilise la valeur par défaut)."
    $description:it-IT: "Sostituisce l'opacità della riga dei minuti (10–100%; 0 usa il valore predefinito)."
    $description:pl-PL: "Nadpisuje krycie wiersza minut (10–100%; 0 używa wartości domyślnej)."
    $description:ja-JP: "分の行の不透明度を上書きします（10〜100%、0 でテーマ既定値）。"
    $description:ko-KR: "분 행의 불투명도를 재정의합니다(10~100%, 0은 테마 기본값)."
    $description:uk-UA: "Перевизначає непрозорість рядка хвилин (10–100%; 0 — за замовчуванням)."
  - textColor: default
    $name: "🎨 Digit Color"
    $name:tr-TR: "🎨 Rakam Rengi"
    $name:zh-CN: "🎨 数字颜色"
    $name:zh-TW: "🎨 數字色彩"
    $name:ru-RU: "🎨 Цвет цифр"
    $name:de-DE: "🎨 Ziffernfarbe"
    $name:es-ES: "🎨 Color de los dígitos"
    $name:pt-BR: "🎨 Cor dos dígitos"
    $name:fr-FR: "🎨 Couleur des chiffres"
    $name:it-IT: "🎨 Colore cifre"
    $name:pl-PL: "🎨 Kolor cyfr"
    $name:ja-JP: "🎨 数字カラー"
    $name:ko-KR: "🎨 숫자 색상"
    $name:uk-UA: "🎨 Колір цифр"
    $description: "Color for the vertical clock digits."
    $description:tr-TR: "Dikey saat rakamlarının rengi."
    $description:zh-CN: "垂直时钟数字的颜色。"
    $description:zh-TW: "垂直時鐘數字的色彩。"
    $description:ru-RU: "Цвет цифр вертикальных часов."
    $description:de-DE: "Farbe der vertikalen Uhrziffern."
    $description:es-ES: "Color de los dígitos del reloj vertical."
    $description:pt-BR: "Cor dos dígitos do relógio vertical."
    $description:fr-FR: "Couleur des chiffres de l'horloge verticale."
    $description:it-IT: "Colore delle cifre dell'orologio verticale."
    $description:pl-PL: "Kolor cyfr zegara pionowego."
    $description:ja-JP: "縦型時計の数字の色。"
    $description:ko-KR: "세로 시계 숫자의 색상입니다."
    $description:uk-UA: "Колір цифр вертикального годинника."
    $options:
      - default: "🎨 Theme Default (White)"
      - white: "⚪ Pure White"
      - black: "⚫ Black"
      - red: "🔴 Red"
      - orange: "🟠 Orange"
      - yellow: "🟡 Yellow"
      - silver: "🩶 Soft Silver"
      - cyan: "🩵 Electric Cyan"
      - blue: "🔵 Sky Blue"
      - green: "🟢 Matrix Green"
      - amber: "🔶 Warm Amber"
      - coral: "🪸 Coral Red"
      - magenta: "🩷 Neon Magenta"
      - violet: "🟣 Soft Violet"
    $options:tr-TR:
      - default: "🎨 Tema Varsayılanı (Beyaz)"
      - white: "⚪ Saf Beyaz"
      - black: "⚫ Siyah"
      - red: "🔴 Kırmızı"
      - orange: "🟠 Turuncu"
      - yellow: "🟡 Sarı"
      - silver: "🩶 Yumuşak Gümüş"
      - cyan: "🩵 Elektrik Camgöbeği (Cyan)"
      - blue: "🔵 Gök Mavisi"
      - green: "🟢 Matrix Yeşili"
      - amber: "🔶 Sıcak Kehribar"
      - coral: "🪸 Mercan Kırmızısı"
      - magenta: "🩷 Neon Eflatun (Magenta)"
      - violet: "🟣 Yumuşak Mor"
    $options:zh-CN:
      - default: "🎨 主题默认（白色）"
      - white: "⚪ 纯白"
      - black: "⚫ 黑色"
      - red: "🔴 红色"
      - orange: "🟠 橙色"
      - yellow: "🟡 黄色"
      - silver: "🩶 柔和银"
      - cyan: "🩵 电光青"
      - blue: "🔵 天蓝"
      - green: "🟢 矩阵绿"
      - amber: "🔶 暖琥珀"
      - coral: "🪸 珊瑚红"
      - magenta: "🩷 霓虹品红"
      - violet: "🟣 柔紫"
    $options:zh-TW:
      - default: "🎨 佈景主題預設（白色）"
      - white: "⚪ 純白"
      - black: "⚫ 黑色"
      - red: "🔴 紅色"
      - orange: "🟠 橙色"
      - yellow: "🟡 黃色"
      - silver: "🩶 柔和銀"
      - cyan: "🩵 電光青"
      - blue: "🔵 天藍"
      - green: "🟢 矩陣綠"
      - amber: "🔶 暖琥珀"
      - coral: "🪸 珊瑚紅"
      - magenta: "🩷 霓虹洋紅"
      - violet: "🟣 柔紫"
    $options:ru-RU:
      - default: "🎨 По умолчанию темы (белый)"
      - white: "⚪ Чистый белый"
      - black: "⚫ Чёрный"
      - red: "🔴 Красный"
      - orange: "🟠 Оранжевый"
      - yellow: "🟡 Жёлтый"
      - silver: "🩶 Мягкое серебро"
      - cyan: "🩵 Электрический циан"
      - blue: "🔵 Небесно-голубой"
      - green: "🟢 Матричный зелёный"
      - amber: "🔶 Тёплый янтарный"
      - coral: "🪸 Кораллово-красный"
      - magenta: "🩷 Неоновая маджента"
      - violet: "🟣 Мягкий фиолетовый"
    $options:de-DE:
      - default: "🎨 Design-Standard (Weiß)"
      - white: "⚪ Reinweiß"
      - black: "⚫ Schwarz"
      - red: "🔴 Rot"
      - orange: "🟠 Orange"
      - yellow: "🟡 Gelb"
      - silver: "🩶 Sanftes Silber"
      - cyan: "🩵 Elektrisches Cyan"
      - blue: "🔵 Himmelblau"
      - green: "🟢 Matrix-Grün"
      - amber: "🔶 Warmes Bernstein"
      - coral: "🪸 Korallenrot"
      - magenta: "🩷 Neon-Magenta"
      - violet: "🟣 Sanftes Violett"
    $options:es-ES:
      - default: "🎨 Predeterminado del tema (Blanco)"
      - white: "⚪ Blanco puro"
      - black: "⚫ Negro"
      - red: "🔴 Rojo"
      - orange: "🟠 Naranja"
      - yellow: "🟡 Amarillo"
      - silver: "🩶 Plata suave"
      - cyan: "🩵 Cian eléctrico"
      - blue: "🔵 Azul cielo"
      - green: "🟢 Verde Matrix"
      - amber: "🔶 Ámbar cálido"
      - coral: "🪸 Rojo coral"
      - magenta: "🩷 Magenta neón"
      - violet: "🟣 Violeta suave"
    $options:pt-BR:
      - default: "🎨 Padrão do tema (Branco)"
      - white: "⚪ Branco puro"
      - black: "⚫ Preto"
      - red: "🔴 Vermelho"
      - orange: "🟠 Laranja"
      - yellow: "🟡 Amarelo"
      - silver: "🩶 Prata suave"
      - cyan: "🩵 Ciano elétrico"
      - blue: "🔵 Azul celeste"
      - green: "🟢 Verde Matrix"
      - amber: "🔶 Âmbar quente"
      - coral: "🪸 Vermelho coral"
      - magenta: "🩷 Magenta neon"
      - violet: "🟣 Violeta suave"
    $options:fr-FR:
      - default: "🎨 Par défaut du thème (Blanc)"
      - white: "⚪ Blanc pur"
      - black: "⚫ Noir"
      - red: "🔴 Rouge"
      - orange: "🟠 Orange"
      - yellow: "🟡 Jaune"
      - silver: "🩶 Argent doux"
      - cyan: "🩵 Cyan électrique"
      - blue: "🔵 Bleu ciel"
      - green: "🟢 Vert Matrix"
      - amber: "🔶 Ambre chaud"
      - coral: "🪸 Rouge corail"
      - magenta: "🩷 Magenta néon"
      - violet: "🟣 Violet doux"
    $options:it-IT:
      - default: "🎨 Predefinito del tema (Bianco)"
      - white: "⚪ Bianco puro"
      - black: "⚫ Nero"
      - red: "🔴 Rosso"
      - orange: "🟠 Arancione"
      - yellow: "🟡 Giallo"
      - silver: "🩶 Argento tenue"
      - cyan: "🩵 Ciano elettrico"
      - blue: "🔵 Blu cielo"
      - green: "🟢 Verde Matrix"
      - amber: "🔶 Ambra caldo"
      - coral: "🪸 Rosso corallo"
      - magenta: "🩷 Magenta neon"
      - violet: "🟣 Viola tenue"
    $options:pl-PL:
      - default: "🎨 Domyślny motywu (Biel)"
      - white: "⚪ Czysta biel"
      - black: "⚫ Czarny"
      - red: "🔴 Czerwony"
      - orange: "🟠 Pomarańczowy"
      - yellow: "🟡 Żółty"
      - silver: "🩶 Miękkie srebro"
      - cyan: "🩵 Elektryczny cyjan"
      - blue: "🔵 Błękit nieba"
      - green: "🟢 Zieleń Matrix"
      - amber: "🔶 Ciepły bursztyn"
      - coral: "🪸 Koralowa czerwień"
      - magenta: "🩷 Neonowa magenta"
      - violet: "🟣 Delikatny fiolet"
    $options:ja-JP:
      - default: "🎨 テーマ既定値（白）"
      - white: "⚪ ピュアホワイト"
      - black: "⚫ ブラック"
      - red: "🔴 レッド"
      - orange: "🟠 オレンジ"
      - yellow: "🟡 イエロー"
      - silver: "🩶 ソフトシルバー"
      - cyan: "🩵 エレクトリックシアン"
      - blue: "🔵 スカイブルー"
      - green: "🟢 マトリックスグリーン"
      - amber: "🔶 ウォームアンバー"
      - coral: "🪸 コーラルレッド"
      - magenta: "🩷 ネオンマゼンタ"
      - violet: "🟣 ソフトバイオレット"
    $options:ko-KR:
      - default: "🎨 테마 기본값 (흰색)"
      - white: "⚪ 순수 흰색"
      - black: "⚫ 블랙"
      - red: "🔴 레드"
      - orange: "🟠 오렌지"
      - yellow: "🟡 옐로우"
      - silver: "🩶 부드러운 실버"
      - cyan: "🩵 일렉트릭 시안"
      - blue: "🔵 스카이 블루"
      - green: "🟢 매트릭스 그린"
      - amber: "🔶 따뜻한 앰버"
      - coral: "🪸 코랄 레드"
      - magenta: "🩷 네온 마젠타"
      - violet: "🟣 부드러운 바이올렛"
    $options:uk-UA:
      - default: "🎨 За замовчуванням теми (Білий)"
      - white: "⚪ Чистий білий"
      - black: "⚫ Чорний"
      - red: "🔴 Червоний"
      - orange: "🟠 Помаранчевий"
      - yellow: "🟡 Жовтий"
      - silver: "🩶 М'яке срібло"
      - cyan: "🩵 Електричний ціан"
      - blue: "🔵 Небесно-блакитний"
      - green: "🟢 Матричний зелений"
      - amber: "🔶 Теплий бурштиновий"
      - coral: "🪸 Коралово-червоний"
      - magenta: "🩷 Неонова маджента"
      - violet: "🟣 М'який фіолетовий"
  - fontFamily: default
    $name: "🔤 Font Family"
    $name:tr-TR: "🔤 Yazı Tipi"
    $name:zh-CN: "🔤 字体"
    $name:zh-TW: "🔤 字型"
    $name:ru-RU: "🔤 Шрифт"
    $name:de-DE: "🔤 Schriftart"
    $name:es-ES: "🔤 Fuente"
    $name:pt-BR: "🔤 Fonte"
    $name:fr-FR: "🔤 Police"
    $name:it-IT: "🔤 Carattere"
    $name:pl-PL: "🔤 Czcionka"
    $name:ja-JP: "🔤 フォント"
    $name:ko-KR: "🔤 글꼴"
    $name:uk-UA: "🔤 Шрифт"
    $description: "Font used for the vertical clock digits."
    $description:tr-TR: "Dikey saat rakamları için kullanılacak yazı tipi."
    $description:zh-CN: "垂直时钟数字使用的字体。"
    $description:zh-TW: "垂直時鐘數字使用的字型。"
    $description:ru-RU: "Шрифт для цифр вертикальных часов."
    $description:de-DE: "Schriftart für die vertikalen Uhrziffern."
    $description:es-ES: "Fuente utilizada para los dígitos del reloj vertical."
    $description:pt-BR: "Fonte usada para os dígitos do relógio vertical."
    $description:fr-FR: "Police utilisée pour les chiffres de l'horloge verticale."
    $description:it-IT: "Carattere usato per le cifre dell'orologio verticale."
    $description:pl-PL: "Czcionka używana dla cyfr zegara pionowego."
    $description:ja-JP: "縦型時計の数字に使用するフォント。"
    $description:ko-KR: "세로 시계 숫자에 사용할 글꼴입니다."
    $description:uk-UA: "Шрифт для цифр вертикального годинника."
    $options:
      - default: "Theme Default"
      - Segoe UI Variable Display: "Segoe UI Variable Display"
      - Segoe UI Light: "Segoe UI Light"
      - Bahnschrift: "Bahnschrift"
      - Impact: "Impact"
      - Consolas: "Consolas"
      - Calibri Light: "Calibri Light"
      - Georgia: "Georgia"
      - Trebuchet MS: "Trebuchet MS"
    $options:tr-TR:
      - default: "Tema Varsayılanı"
      - Segoe UI Variable Display: "Segoe UI Variable Display"
      - Segoe UI Light: "Segoe UI Light"
      - Bahnschrift: "Bahnschrift"
      - Impact: "Impact"
      - Consolas: "Consolas"
      - Calibri Light: "Calibri Light"
      - Georgia: "Georgia"
      - Trebuchet MS: "Trebuchet MS"
    $options:zh-CN:
      - default: "主题默认"
      - Segoe UI Variable Display: "Segoe UI Variable Display"
      - Segoe UI Light: "Segoe UI Light"
      - Bahnschrift: "Bahnschrift"
      - Impact: "Impact"
      - Consolas: "Consolas"
      - Calibri Light: "Calibri Light"
      - Georgia: "Georgia"
      - Trebuchet MS: "Trebuchet MS"
    $options:zh-TW:
      - default: "佈景主題預設"
      - Segoe UI Variable Display: "Segoe UI Variable Display"
      - Segoe UI Light: "Segoe UI Light"
      - Bahnschrift: "Bahnschrift"
      - Impact: "Impact"
      - Consolas: "Consolas"
      - Calibri Light: "Calibri Light"
      - Georgia: "Georgia"
      - Trebuchet MS: "Trebuchet MS"
    $options:ru-RU:
      - default: "По умолчанию темы"
      - Segoe UI Variable Display: "Segoe UI Variable Display"
      - Segoe UI Light: "Segoe UI Light"
      - Bahnschrift: "Bahnschrift"
      - Impact: "Impact"
      - Consolas: "Consolas"
      - Calibri Light: "Calibri Light"
      - Georgia: "Georgia"
      - Trebuchet MS: "Trebuchet MS"
    $options:de-DE:
      - default: "Design-Standard"
      - Segoe UI Variable Display: "Segoe UI Variable Display"
      - Segoe UI Light: "Segoe UI Light"
      - Bahnschrift: "Bahnschrift"
      - Impact: "Impact"
      - Consolas: "Consolas"
      - Calibri Light: "Calibri Light"
      - Georgia: "Georgia"
      - Trebuchet MS: "Trebuchet MS"
    $options:es-ES:
      - default: "Predeterminado del tema"
      - Segoe UI Variable Display: "Segoe UI Variable Display"
      - Segoe UI Light: "Segoe UI Light"
      - Bahnschrift: "Bahnschrift"
      - Impact: "Impact"
      - Consolas: "Consolas"
      - Calibri Light: "Calibri Light"
      - Georgia: "Georgia"
      - Trebuchet MS: "Trebuchet MS"
    $options:pt-BR:
      - default: "Padrão do tema"
      - Segoe UI Variable Display: "Segoe UI Variable Display"
      - Segoe UI Light: "Segoe UI Light"
      - Bahnschrift: "Bahnschrift"
      - Impact: "Impact"
      - Consolas: "Consolas"
      - Calibri Light: "Calibri Light"
      - Georgia: "Georgia"
      - Trebuchet MS: "Trebuchet MS"
    $options:fr-FR:
      - default: "Par défaut du thème"
      - Segoe UI Variable Display: "Segoe UI Variable Display"
      - Segoe UI Light: "Segoe UI Light"
      - Bahnschrift: "Bahnschrift"
      - Impact: "Impact"
      - Consolas: "Consolas"
      - Calibri Light: "Calibri Light"
      - Georgia: "Georgia"
      - Trebuchet MS: "Trebuchet MS"
    $options:it-IT:
      - default: "Predefinito del tema"
      - Segoe UI Variable Display: "Segoe UI Variable Display"
      - Segoe UI Light: "Segoe UI Light"
      - Bahnschrift: "Bahnschrift"
      - Impact: "Impact"
      - Consolas: "Consolas"
      - Calibri Light: "Calibri Light"
      - Georgia: "Georgia"
      - Trebuchet MS: "Trebuchet MS"
    $options:pl-PL:
      - default: "Domyślna motywu"
      - Segoe UI Variable Display: "Segoe UI Variable Display"
      - Segoe UI Light: "Segoe UI Light"
      - Bahnschrift: "Bahnschrift"
      - Impact: "Impact"
      - Consolas: "Consolas"
      - Calibri Light: "Calibri Light"
      - Georgia: "Georgia"
      - Trebuchet MS: "Trebuchet MS"
    $options:ja-JP:
      - default: "テーマ既定値"
      - Segoe UI Variable Display: "Segoe UI Variable Display"
      - Segoe UI Light: "Segoe UI Light"
      - Bahnschrift: "Bahnschrift"
      - Impact: "Impact"
      - Consolas: "Consolas"
      - Calibri Light: "Calibri Light"
      - Georgia: "Georgia"
      - Trebuchet MS: "Trebuchet MS"
    $options:ko-KR:
      - default: "테마 기본값"
      - Segoe UI Variable Display: "Segoe UI Variable Display"
      - Segoe UI Light: "Segoe UI Light"
      - Bahnschrift: "Bahnschrift"
      - Impact: "Impact"
      - Consolas: "Consolas"
      - Calibri Light: "Calibri Light"
      - Georgia: "Georgia"
      - Trebuchet MS: "Trebuchet MS"
    $options:uk-UA:
      - default: "За замовчуванням теми"
      - Segoe UI Variable Display: "Segoe UI Variable Display"
      - Segoe UI Light: "Segoe UI Light"
      - Bahnschrift: "Bahnschrift"
      - Impact: "Impact"
      - Consolas: "Consolas"
      - Calibri Light: "Calibri Light"
      - Georgia: "Georgia"
      - Trebuchet MS: "Trebuchet MS"
  - showShadow: true
    $name: "🌫️ Show Drop Shadow"
    $name:tr-TR: "🌫️ Alt Gölgeyi Göster"
    $name:zh-CN: "🌫️ 显示投影"
    $name:zh-TW: "🌫️ 顯示陰影"
    $name:ru-RU: "🌫️ Показывать тень"
    $name:de-DE: "🌫️ Schlagschatten anzeigen"
    $name:es-ES: "🌫️ Mostrar sombra"
    $name:pt-BR: "🌫️ Mostrar sombra"
    $name:fr-FR: "🌫️ Afficher l'ombre portée"
    $name:it-IT: "🌫️ Mostra ombra"
    $name:pl-PL: "🌫️ Pokaż cień"
    $name:ja-JP: "🌫️ ドロップシャドウを表示"
    $name:ko-KR: "🌫️ 그림자 표시"
    $name:uk-UA: "🌫️ Показувати тінь"
    $description: "Enables the ambient drop-shadow layer behind vertical digits."
    $description:tr-TR: "Dikey rakamların arkasındaki yumuşak gölge katmanını etkinleştirir."
    $description:zh-CN: "启用垂直数字后方的柔和投影层。"
    $description:zh-TW: "啟用垂直數字後方的柔和陰影層。"
    $description:ru-RU: "Включает мягкую тень позади вертикальных цифр."
    $description:de-DE: "Aktiviert die dezente Schattenebene hinter den vertikalen Ziffern."
    $description:es-ES: "Activa la capa de sombra suave detrás de los dígitos verticales."
    $description:pt-BR: "Ativa a camada de sombra suave atrás dos dígitos verticais."
    $description:fr-FR: "Active l'ombre portée douce derrière les chiffres verticaux."
    $description:it-IT: "Attiva il livello d'ombra dietro le cifre verticali."
    $description:pl-PL: "Włącza delikatny cień za pionowymi cyframi."
    $description:ja-JP: "縦型数字の背後のドロップシャドウを有効にします。"
    $description:ko-KR: "세로 숫자 뒤의 그림자 효과를 활성화합니다."
    $description:uk-UA: "Вмикає м'яку тінь позаду вертикальних цифр."
  - liquidGlass: 0
    $name: "🫧 Liquid Glass Intensity"
    $name:tr-TR: "🫧 Liquid Glass Yoğunluğu"
    $name:zh-CN: "🫧 Liquid Glass 液态玻璃强度"
    $name:zh-TW: "🫧 Liquid Glass 液態玻璃強度"
    $name:ru-RU: "🫧 Интенсивность Liquid Glass"
    $name:de-DE: "🫧 Liquid-Glass-Intensität"
    $name:es-ES: "🫧 Intensidad de Liquid Glass"
    $name:pt-BR: "🫧 Intensidade do Liquid Glass"
    $name:fr-FR: "🫧 Intensité Liquid Glass"
    $name:it-IT: "🫧 Intensità Liquid Glass"
    $name:pl-PL: "🫧 Intensywność Liquid Glass"
    $name:ja-JP: "🫧 Liquid Glass 強度"
    $name:ko-KR: "🫧 Liquid Glass 강도"
    $name:uk-UA: "🫧 Інтенсивність Liquid Glass"
    $description: "Enables real-time backdrop refraction and frosted glass rims on vertical clock digits (0 = off / solid, 1 to 100 = Liquid Glass intensity)."
    $description:tr-TR: "Dikey saat rakamlarında gerçek zamanlı arka plan kırılması ve cam kenar yansımasını etkinleştirir (0 = kapalı / düz, 1 ile 100 arası = Liquid Glass yoğunluğu)."
    $description:zh-CN: "在垂直时钟数字上启用实时背景折射与磨砂玻璃边缘效果（0 = 关闭/实色，1 到 100 = Liquid Glass 强度）。"
    $description:zh-TW: "在垂直時鐘數字上啟用即時背景折射與霧面玻璃邊緣效果（0 = 關閉/實色，1 到 100 = Liquid Glass 強度）。"
    $description:ru-RU: "Включает преломление фона в реальном времени и стеклянный контур для вертикальных цифр (0 = выкл. / сплошной цвет, от 1 до 100 = интенсивность Liquid Glass)."
    $description:de-DE: "Aktiviert Echtzeit-Hintergrundbrechung und Glasränder für vertikale Ziffern (0 = aus / deckend, 1 bis 100 = Liquid-Glass-Intensität)."
    $description:es-ES: "Activa la refracción de fondo en tiempo real y los bordes de cristal en los dígitos verticales (0 = desactivado / sólido, 1 a 100 = intensidad de Liquid Glass)."
    $description:pt-BR: "Ativa refração de fundo em tempo real e bordas de vidro nos dígitos verticais (0 = desativado / sólido, 1 a 100 = intensidade do Liquid Glass)."
    $description:fr-FR: "Active la réfraction d'arrière-plan en temps réel et les bords en verre sur les chiffres verticaux (0 = désactivé / plein, 1 à 100 = intensité Liquid Glass)."
    $description:it-IT: "Attiva la rifrazione dello sfondo in tempo reale e i bordi in vetro sulle cifre verticali (0 = disattivato / pieno, da 1 a 100 = intensità Liquid Glass)."
    $description:pl-PL: "Włącza załamanie tła w czasie rzeczywistym i szklane krawędzie pionowych cyfr (0 = wyłączone / pełny kolor, od 1 do 100 = intensywność Liquid Glass)."
    $description:ja-JP: "縦型時計の数字にリアルタイムの背景屈折とフロストガラス縁取りを有効にします（0 = オフ/ベタ塗り、1〜100 = Liquid Glass 強度）。"
    $description:ko-KR: "세로 시계 숫자에 실시간 배경 굴절 및 반투명 유리 테두리 효과를 적용합니다(0 = 끄기/단색, 1~100 = Liquid Glass 강도)."
    $description:uk-UA: "Вмикає заломлення фону в реальному часі та скляні краї для вертикальних цифр (0 = вимк. / суцільний колір, від 1 до 100 = інтенсивність Liquid Glass)."
  $name: "📱 Vertical Stack Clocks"
  $name:tr-TR: "📱 Dikey Yığın Saatler (Vertical Stack)"
  $name:zh-CN: "📱 垂直堆叠时钟 (Vertical Stack)"
  $name:zh-TW: "📱 垂直堆疊時鐘 (Vertical Stack)"
  $name:ru-RU: "📱 Вертикальные часы (Vertical Stack)"
  $name:de-DE: "📱 Vertikale Uhren (Vertical Stack)"
  $name:es-ES: "📱 Relojes verticales (Vertical Stack)"
  $name:pt-BR: "📱 Relógios verticais (Vertical Stack)"
  $name:fr-FR: "📱 Horloges empilées (Vertical Stack)"
  $name:it-IT: "📱 Orologi verticali (Vertical Stack)"
  $name:pl-PL: "📱 Zegary pionowe (Vertical Stack)"
  $name:ja-JP: "📱 縦型スタック時計 (Vertical Stack)"
  $name:ko-KR: "📱 세로 스택 시계 (Vertical Stack)"
  $name:uk-UA: "📱 Вертикальні годинники (Vertical Stack)"
- flipSettings:
  - glassOpacity: 45
    $name: "🪟 Glass Opacity (Modern Flip Cards)"
    $name:tr-TR: "🪟 Cam Opaklığı (Modern Flip Kartları)"
    $name:zh-CN: "🪟 玻璃不透明度（Modern Flip 卡片）"
    $name:zh-TW: "🪟 玻璃不透明度（Modern Flip 卡片）"
    $name:ru-RU: "🪟 Непрозрачность стекла (карточки Modern Flip)"
    $name:de-DE: "🪟 Glas-Deckkraft (Modern Flip-Karten)"
    $name:es-ES: "🪟 Opacidad del cristal (Tarjetas Modern Flip)"
    $name:pt-BR: "🪟 Opacidade do vidro (Cartões Modern Flip)"
    $name:fr-FR: "🪟 Opacité du verre (Cartes Modern Flip)"
    $name:it-IT: "🪟 Opacità vetro (schede Modern Flip)"
    $name:pl-PL: "🪟 Nieprzezroczystość szkła (karty Modern Flip)"
    $name:ja-JP: "🪟 ガラスの不透明度（Modern Flip カード）"
    $name:ko-KR: "🪟 유리 불투명도 (Modern Flip 카드)"
    $name:uk-UA: "🪟 Непрозорість скла (картки Modern Flip)"
    $description: "Translucency of the Modern Flip clock cards (0 to 255; 0 is completely transparent, 255 is fully opaque). Other styles are not affected."
    $description:tr-TR: "Modern Flip saat kartlarının yarı saydamlığı (0 ile 255 arası; 0 tamamen saydam, 255 tam opak). Diğer stiller etkilenmez."
    $description:zh-CN: "Modern Flip 时钟卡片的半透明度（0 到 255；0 完全透明，255 完全不透明）。其他样式不受影响。"
    $description:zh-TW: "Modern Flip 時鐘卡片的半透明度（0 到 255；0 完全透明，255 完全不透明）。其他樣式不受影響。"
    $description:ru-RU: "Полупрозрачность карточек часов Modern Flip (от 0 до 255; 0 — полностью прозрачные, 255 — полностью непрозрачные). Другие стили не затрагиваются."
    $description:de-DE: "Lichtdurchlässigkeit der Modern Flip-Uhrenkarten (0 bis 255; 0 ist vollständig transparent, 255 vollständig deckend). Andere Stile sind nicht betroffen."
    $description:es-ES: "Translucidez de las tarjetas de reloj Modern Flip (0 a 255; 0 es completamente transparente, 255 es totalmente opaco). Otros estilos no se ven afectados."
    $description:pt-BR: "Translucidez dos cartões do relógio Modern Flip (0 a 255; 0 é totalmente transparente, 255 é totalmente opaco). Outros estilos não são afetados."
    $description:fr-FR: "Translucidité des cartes d'horloge Modern Flip (0 à 255 ; 0 est totalement transparent, 255 est totalement opaque). Les autres styles ne sont pas affectés."
    $description:it-IT: "Trasparenza delle schede dell'orologio Modern Flip (da 0 a 255; 0 è completamente trasparente, 255 è completamente opaco). Gli altri stili non sono interessati."
    $description:pl-PL: "Półprzezroczystość kart zegara Modern Flip (od 0 do 255; 0 to całkowita przezroczystość, 255 to pełne krycie). Inne style nie ulegają zmianie."
    $description:ja-JP: "Modern Flip 時計カードの半透明度（0〜255。0は完全に透明、255は完全に不透明）。他のスタイルには影響しません。"
    $description:ko-KR: "Modern Flip 시계 카드의 반투명도입니다(0~255, 0은 완전 투명, 255는 완전 불투명). 다른 스타일에는 영향을 주지 않습니다."
    $description:uk-UA: "Напівпрозорість карток годинника Modern Flip (від 0 до 255; 0 — повністю прозорі, 255 — повністю непрозорі). Інші стилі не змінюються."
  - cornerRadius: -1
    $name: "🔘 Card Corner Radius (px)"
    $name:tr-TR: "🔘 Kart Köşe Yuvarlaklığı (px)"
    $name:zh-CN: "🔘 卡片圆角半径 (px)"
    $name:zh-TW: "🔘 卡片圓角半徑 (px)"
    $name:ru-RU: "🔘 Скругление углов карточек (пикс.)"
    $name:de-DE: "🔘 Karten-Eckenradius (px)"
    $name:es-ES: "🔘 Radio de esquina de tarjetas (px)"
    $name:pt-BR: "🔘 Raio dos cantos dos cartões (px)"
    $name:fr-FR: "🔘 Rayon des coins des cartes (px)"
    $name:it-IT: "🔘 Raggio angoli schede (px)"
    $name:pl-PL: "🔘 Zaokrąglenie rogów kart (px)"
    $name:ja-JP: "🔘 カードの角丸半径 (px)"
    $name:ko-KR: "🔘 카드 모서리 반경 (px)"
    $name:uk-UA: "🔘 Заокруглення кутів карток (пікс.)"
    $description: "Corner radius for Modern & Classic Flip cards (0 to 48 px; -1 uses theme default)."
    $description:tr-TR: "Modern ve Classic Flip kartları için köşe yuvarlaklığı (0 ile 48 px; -1 tema varsayılanını kullanır)."
    $description:zh-CN: "Modern 与 Classic Flip 卡片的圆角半径（0 到 48 px；-1 使用主题默认值）。"
    $description:zh-TW: "Modern 與 Classic Flip 卡片的圓角半徑（0 到 48 px；-1 使用佈景主題預設值）。"
    $description:ru-RU: "Радиус скругления углов карточек Modern и Classic Flip (от 0 до 48 пикс.; -1 — по умолчанию темы)."
    $description:de-DE: "Eckenradius für Modern & Classic Flip-Karten (0 bis 48 px; -1 verwendet den Design-Standard)."
    $description:es-ES: "Radio de esquina para las tarjetas Modern y Classic Flip (0 a 48 px; -1 usa el valor predeterminado)."
    $description:pt-BR: "Raio dos cantos dos cartões Modern e Classic Flip (0 a 48 px; -1 usa o padrão do tema)."
    $description:fr-FR: "Rayon des coins des cartes Modern et Classic Flip (0 à 48 px ; -1 utilise la valeur par défaut)."
    $description:it-IT: "Raggio degli angoli per le schede Modern e Classic Flip (0–48 px; -1 usa il valore predefinito)."
    $description:pl-PL: "Zaokrąglenie rogów kart Modern i Classic Flip (0–48 px; -1 używa wartości domyślnej)."
    $description:ja-JP: "Modern & Classic Flip カードの角丸半径（0〜48 px、-1 でテーマ既定値）。"
    $description:ko-KR: "Modern & Classic Flip 카드의 모서리 반경입니다(0~48 px, -1은 테마 기본값)."
    $description:uk-UA: "Радіус заокруглення кутів карток Modern та Classic Flip (0–48 пікс.; -1 — за замовчуванням)."
  - showSplitSeam: true
    $name: "✂️ Show Center Split Seam"
    $name:tr-TR: "✂️ Orta Bölme Çizgisini Göster"
    $name:zh-CN: "✂️ 显示中间分割线"
    $name:zh-TW: "✂️ 顯示中間分割線"
    $name:ru-RU: "✂️ Показывать центральный разделитель"
    $name:de-DE: "✂️ Mittlere Trennlinie anzeigen"
    $name:es-ES: "✂️ Mostrar línea divisoria central"
    $name:pt-BR: "✂️ Mostrar linha divisória central"
    $name:fr-FR: "✂️ Afficher la ligne de séparation centrale"
    $name:it-IT: "✂️ Mostra linea di divisione centrale"
    $name:pl-PL: "✂️ Pokaż środkową linię podziału"
    $name:ja-JP: "✂️ 中央の分割線を表示"
    $name:ko-KR: "✂️ 중앙 분할선 표시"
    $name:uk-UA: "✂️ Показувати центральний роздільник"
    $description: "Displays the horizontal mechanical split gap/seam across the flip cards."
    $description:tr-TR: "Flip kartlarının ortasındaki yatay bölme boşluğunu/çizgisini gösterir."
    $description:zh-CN: "在翻页卡片中间显示水平机械分割缝/线。"
    $description:zh-TW: "在翻頁卡片中間顯示水平機械分割縫/線。"
    $description:ru-RU: "Отображает горизонтальный разделительный шов на перекидных карточках."
    $description:de-DE: "Zeigt die horizontale mechanische Trennfuge auf den Klappkarten an."
    $description:es-ES: "Muestra la separación horizontal mecánica en el centro de las tarjetas flip."
    $description:pt-BR: "Exibe a divisória horizontal mecânica no centro dos cartões flip."
    $description:fr-FR: "Affiche la séparation mécanique horizontale au centre des cartes à volets."
    $description:it-IT: "Mostra la fessura di separazione orizzontale al centro delle schede flip."
    $description:pl-PL: "Wyświetla poziomą szczelinę podziału na środku kart klapkowych."
    $description:ja-JP: "フリップカード中央の水平分割線を表示します。"
    $description:ko-KR: "플립 카드 중앙의 가로 분할선을 표시합니다."
    $description:uk-UA: "Відображає горизонтальний розділювальний шов посередині перекидних карток."
  - digitColor: default
    $name: "🎨 Digit Color"
    $name:tr-TR: "🎨 Rakam Rengi"
    $name:zh-CN: "🎨 数字颜色"
    $name:zh-TW: "🎨 數字色彩"
    $name:ru-RU: "🎨 Цвет цифр"
    $name:de-DE: "🎨 Ziffernfarbe"
    $name:es-ES: "🎨 Color de los dígitos"
    $name:pt-BR: "🎨 Cor dos dígitos"
    $name:fr-FR: "🎨 Couleur des chiffres"
    $name:it-IT: "🎨 Colore cifre"
    $name:pl-PL: "🎨 Kolor cyfr"
    $name:ja-JP: "🎨 数字カラー"
    $name:ko-KR: "🎨 숫자 색상"
    $name:uk-UA: "🎨 Колір цифр"
    $description: "Color for the Modern & Classic Flip clock digits."
    $description:tr-TR: "Modern ve Classic Flip saat rakamlarının rengi."
    $description:zh-CN: "Modern 与 Classic Flip 时钟数字的颜色。"
    $description:zh-TW: "Modern 與 Classic Flip 時鐘數字的色彩。"
    $description:ru-RU: "Цвет цифр перекидных часов Modern и Classic Flip."
    $description:de-DE: "Farbe der Ziffern für Modern & Classic Flip-Uhren."
    $description:es-ES: "Color de los dígitos de los relojes Modern y Classic Flip."
    $description:pt-BR: "Cor dos dígitos dos relógios Modern e Classic Flip."
    $description:fr-FR: "Couleur des chiffres des horloges Modern et Classic Flip."
    $description:it-IT: "Colore delle cifre per gli orologi Modern e Classic Flip."
    $description:pl-PL: "Kolor cyfr zegarów Modern i Classic Flip."
    $description:ja-JP: "Modern & Classic Flip 時計の数字の色。"
    $description:ko-KR: "Modern & Classic Flip 시계 숫자의 색상입니다."
    $description:uk-UA: "Колір цифр годинників Modern та Classic Flip."
    $options:
      - default: "🎨 Theme Default"
      - white: "⚪ Pure White"
      - black: "⚫ Black"
      - red: "🔴 Red"
      - orange: "🟠 Orange"
      - yellow: "🟡 Yellow"
      - silver: "🩶 Soft Silver"
      - cyan: "🩵 Electric Cyan"
      - blue: "🔵 Sky Blue"
      - green: "🟢 Matrix Green"
      - amber: "🔶 Warm Amber"
      - coral: "🪸 Coral Red"
      - magenta: "🩷 Neon Magenta"
      - violet: "🟣 Soft Violet"
    $options:tr-TR:
      - default: "🎨 Tema Varsayılanı"
      - white: "⚪ Saf Beyaz"
      - black: "⚫ Siyah"
      - red: "🔴 Kırmızı"
      - orange: "🟠 Turuncu"
      - yellow: "🟡 Sarı"
      - silver: "🩶 Yumuşak Gümüş"
      - cyan: "🩵 Elektrik Camgöbeği (Cyan)"
      - blue: "🔵 Gök Mavisi"
      - green: "🟢 Matrix Yeşili"
      - amber: "🔶 Sıcak Kehribar"
      - coral: "🪸 Mercan Kırmızısı"
      - magenta: "🩷 Neon Eflatun (Magenta)"
      - violet: "🟣 Yumuşak Mor"
    $options:zh-CN:
      - default: "🎨 主题默认"
      - white: "⚪ 纯白"
      - black: "⚫ 黑色"
      - red: "🔴 红色"
      - orange: "🟠 橙色"
      - yellow: "🟡 黄色"
      - silver: "🩶 柔和银"
      - cyan: "🩵 电光青"
      - blue: "🔵 天蓝"
      - green: "🟢 矩阵绿"
      - amber: "🔶 暖琥珀"
      - coral: "🪸 珊瑚红"
      - magenta: "🩷 霓虹品红"
      - violet: "🟣 柔紫"
    $options:zh-TW:
      - default: "🎨 佈景主題預設"
      - white: "⚪ 純白"
      - black: "⚫ 黑色"
      - red: "🔴 紅色"
      - orange: "🟠 橙色"
      - yellow: "🟡 黃色"
      - silver: "🩶 柔和銀"
      - cyan: "🩵 電光青"
      - blue: "🔵 天藍"
      - green: "🟢 矩陣綠"
      - amber: "🔶 暖琥珀"
      - coral: "🪸 珊瑚紅"
      - magenta: "🩷 霓虹洋紅"
      - violet: "🟣 柔紫"
    $options:ru-RU:
      - default: "🎨 По умолчанию темы"
      - white: "⚪ Чистый белый"
      - black: "⚫ Чёрный"
      - red: "🔴 Красный"
      - orange: "🟠 Оранжевый"
      - yellow: "🟡 Жёлтый"
      - silver: "🩶 Мягкое серебро"
      - cyan: "🩵 Электрический циан"
      - blue: "🔵 Небесно-голубой"
      - green: "🟢 Матричный зелёный"
      - amber: "🔶 Тёплый янтарный"
      - coral: "🪸 Кораллово-красный"
      - magenta: "🩷 Неоновая маджента"
      - violet: "🟣 Мягкий фиолетовый"
    $options:de-DE:
      - default: "🎨 Design-Standard"
      - white: "⚪ Reinweiß"
      - black: "⚫ Schwarz"
      - red: "🔴 Rot"
      - orange: "🟠 Orange"
      - yellow: "🟡 Gelb"
      - silver: "🩶 Sanftes Silber"
      - cyan: "🩵 Elektrisches Cyan"
      - blue: "🔵 Himmelblau"
      - green: "🟢 Matrix-Grün"
      - amber: "🔶 Warmes Bernstein"
      - coral: "🪸 Korallenrot"
      - magenta: "🩷 Neon-Magenta"
      - violet: "🟣 Sanftes Violett"
    $options:es-ES:
      - default: "🎨 Predeterminado del tema"
      - white: "⚪ Blanco puro"
      - black: "⚫ Negro"
      - red: "🔴 Rojo"
      - orange: "🟠 Naranja"
      - yellow: "🟡 Amarillo"
      - silver: "🩶 Plata suave"
      - cyan: "🩵 Cian eléctrico"
      - blue: "🔵 Azul cielo"
      - green: "🟢 Verde Matrix"
      - amber: "🔶 Ámbar cálido"
      - coral: "🪸 Rojo coral"
      - magenta: "🩷 Magenta neón"
      - violet: "🟣 Violeta suave"
    $options:pt-BR:
      - default: "🎨 Padrão do tema"
      - white: "⚪ Branco puro"
      - black: "⚫ Preto"
      - red: "🔴 Vermelho"
      - orange: "🟠 Laranja"
      - yellow: "🟡 Amarelo"
      - silver: "🩶 Prata suave"
      - cyan: "🩵 Ciano elétrico"
      - blue: "🔵 Azul celeste"
      - green: "🟢 Verde Matrix"
      - amber: "🔶 Âmbar quente"
      - coral: "🪸 Vermelho coral"
      - magenta: "🩷 Magenta neon"
      - violet: "🟣 Violeta suave"
    $options:fr-FR:
      - default: "🎨 Par défaut du thème"
      - white: "⚪ Blanc pur"
      - black: "⚫ Noir"
      - red: "🔴 Rouge"
      - orange: "🟠 Orange"
      - yellow: "🟡 Jaune"
      - silver: "🩶 Argent doux"
      - cyan: "🩵 Cyan électrique"
      - blue: "🔵 Bleu ciel"
      - green: "🟢 Vert Matrix"
      - amber: "🔶 Ambre chaud"
      - coral: "🪸 Rouge corail"
      - magenta: "🩷 Magenta néon"
      - violet: "🟣 Violet doux"
    $options:it-IT:
      - default: "🎨 Predefinito del tema"
      - white: "⚪ Bianco puro"
      - black: "⚫ Nero"
      - red: "🔴 Rosso"
      - orange: "🟠 Arancione"
      - yellow: "🟡 Giallo"
      - silver: "🩶 Argento tenue"
      - cyan: "🩵 Ciano elettrico"
      - blue: "🔵 Blu cielo"
      - green: "🟢 Verde Matrix"
      - amber: "🔶 Ambra caldo"
      - coral: "🪸 Rosso corallo"
      - magenta: "🩷 Magenta neon"
      - violet: "🟣 Viola tenue"
    $options:pl-PL:
      - default: "🎨 Domyślny motywu"
      - white: "⚪ Czysta biel"
      - black: "⚫ Czarny"
      - red: "🔴 Czerwony"
      - orange: "🟠 Pomarańczowy"
      - yellow: "🟡 Żółty"
      - silver: "🩶 Miękkie srebro"
      - cyan: "🩵 Elektryczny cyjan"
      - blue: "🔵 Błękit nieba"
      - green: "🟢 Zieleń Matrix"
      - amber: "🔶 Ciepły bursztyn"
      - coral: "🪸 Koralowa czerwień"
      - magenta: "🩷 Neonowa magenta"
      - violet: "🟣 Delikatny fiolet"
    $options:ja-JP:
      - default: "🎨 テーマ既定値"
      - white: "⚪ ピュアホワイト"
      - black: "⚫ ブラック"
      - red: "🔴 レッド"
      - orange: "🟠 オレンジ"
      - yellow: "🟡 イエロー"
      - silver: "🩶 ソフトシルバー"
      - cyan: "🩵 エレクトリックシアン"
      - blue: "🔵 スカイブルー"
      - green: "🟢 マトリックスグリーン"
      - amber: "🔶 ウォームアンバー"
      - coral: "🪸 コーラルレッド"
      - magenta: "🩷 ネオンマゼンタ"
      - violet: "🟣 ソフトバイオレット"
    $options:ko-KR:
      - default: "🎨 테마 기본값"
      - white: "⚪ 순수 흰색"
      - black: "⚫ 블랙"
      - red: "🔴 레드"
      - orange: "🟠 오렌지"
      - yellow: "🟡 옐로우"
      - silver: "🩶 부드러운 실버"
      - cyan: "🩵 일렉트릭 시안"
      - blue: "🔵 스카이 블루"
      - green: "🟢 매트릭스 그린"
      - amber: "🔶 따뜻한 앰버"
      - coral: "🪸 코랄 레드"
      - magenta: "🩷 네온 마젠타"
      - violet: "🟣 부드러운 바이올렛"
    $options:uk-UA:
      - default: "🎨 За замовчуванням теми"
      - white: "⚪ Чистий білий"
      - black: "⚫ Чорний"
      - red: "🔴 Червоний"
      - orange: "🟠 Помаранчевий"
      - yellow: "🟡 Жовтий"
      - silver: "🩶 М'яке срібло"
      - cyan: "🩵 Електричний ціан"
      - blue: "🔵 Небесно-блакитний"
      - green: "🟢 Матричний зелений"
      - amber: "🔶 Теплий бурштиновий"
      - coral: "🪸 Коралово-червоний"
      - magenta: "🩷 Неонова маджента"
      - violet: "🟣 М'який фіолетовий"
  $name: "⏳ Flip Clocks (Modern & Classic)"
  $name:tr-TR: "⏳ Flip Saatler (Modern & Classic)"
  $name:zh-CN: "⏳ Flip 时钟（Modern & Classic）"
  $name:zh-TW: "⏳ Flip 時鐘（Modern & Classic）"
  $name:ru-RU: "⏳ Перекидные часы (Modern & Classic)"
  $name:de-DE: "⏳ Flip-Uhren (Modern & Classic)"
  $name:es-ES: "⏳ Relojes Flip (Modern & Classic)"
  $name:pt-BR: "⏳ Relógios Flip (Modern & Classic)"
  $name:fr-FR: "⏳ Horloges Flip (Modern & Classic)"
  $name:it-IT: "⏳ Orologi Flip (Modern & Classic)"
  $name:pl-PL: "⏳ Zegary Flip (Modern & Classic)"
  $name:ja-JP: "⏳ Flip 時計（Modern & Classic）"
  $name:ko-KR: "⏳ Flip 시계 (Modern & Classic)"
  $name:uk-UA: "⏳ Перекидні годинники (Modern & Classic)"
- ansiSettings:
  - colorPreset: amber
    $name: "🟩 Terminal Color Theme"
    $name:tr-TR: "🟩 Terminal Renk Teması"
    $name:zh-CN: "🟩 终端配色方案"
    $name:zh-TW: "🟩 終端機色彩配置"
    $name:ru-RU: "🟩 Цветовая схема терминала"
    $name:de-DE: "🟩 Terminal-Farbschema"
    $name:es-ES: "🟩 Tema de color de terminal"
    $name:pt-BR: "🟩 Tema de cores do terminal"
    $name:fr-FR: "🟩 Thème de couleur du terminal"
    $name:it-IT: "🟩 Tema colore terminale"
    $name:pl-PL: "🟩 Motyw kolorystyczny terminala"
    $name:ja-JP: "🟩 ターミナルカラーテーマ"
    $name:ko-KR: "🟩 터미널 색상 테마"
    $name:uk-UA: "🟩 Колірна тема термінала"
    $description: "Phosphor color palette for the ANSI Shadow ASCII banner."
    $description:tr-TR: "ANSI Shadow ASCII saati için fosfor renk paleti."
    $description:zh-CN: "ANSI Shadow ASCII 时钟的荧光配色方案。"
    $description:zh-TW: "ANSI Shadow ASCII 時鐘的螢光色彩配置。"
    $description:ru-RU: "Фосфорная цветовая палитра для ASCII-часов ANSI Shadow."
    $description:de-DE: "Phosphor-Farbpalette für die ANSI Shadow ASCII-Uhr."
    $description:es-ES: "Paleta de fósforo para el reloj ASCII ANSI Shadow."
    $description:pt-BR: "Paleta de fósforo para o relógio ASCII ANSI Shadow."
    $description:fr-FR: "Palette phosphore pour l'horloge ASCII ANSI Shadow."
    $description:it-IT: "Tavolozza fosforo per l'orologio ASCII ANSI Shadow."
    $description:pl-PL: "Paleta fosforowa dla zegara ASCII ANSI Shadow."
    $description:ja-JP: "ANSI Shadow ASCII 時計の蛍光カラーパレット。"
    $description:ko-KR: "ANSI Shadow ASCII 시계의 인광 색상 팔레트입니다."
    $description:uk-UA: "Фосфорна колірна палітра для ASCII-годинника ANSI Shadow."
    $options:
      - amber: "🔶 Amber CRT (Default)"
      - green: "🟢 Matrix Green"
      - cyan: "🩵 Cyber Cyan"
      - white: "⚪ Classic Monochrome"
    $options:tr-TR:
      - amber: "🔶 Kehribar CRT (Varsayılan)"
      - green: "🟢 Matrix Yeşili"
      - cyan: "🩵 Siber Camgöbeği"
      - white: "⚪ Klasik Beyaz"
    $options:zh-CN:
      - amber: "🔶 琥珀 CRT（默认）"
      - green: "🟢 矩阵绿"
      - cyan: "🩵 赛博青"
      - white: "⚪ 经典单色白"
    $options:zh-TW:
      - amber: "🔶 琥珀 CRT（預設）"
      - green: "🟢 矩陣綠"
      - cyan: "🩵 賽博青"
      - white: "⚪ 經典單色白"
    $options:ru-RU:
      - amber: "🔶 Янтарный ЭЛТ (по умолчанию)"
      - green: "🟢 Матричный зелёный"
      - cyan: "🩵 Кибер-циан"
      - white: "⚪ Классический белый"
    $options:de-DE:
      - amber: "🔶 Bernstein-CRT (Standard)"
      - green: "🟢 Matrix-Grün"
      - cyan: "🩵 Cyber-Cyan"
      - white: "⚪ Klassisch Weiß"
    $options:es-ES:
      - amber: "🔶 CRT ámbar (Predeterminado)"
      - green: "🟢 Verde Matrix"
      - cyan: "🩵 Cian cibernético"
      - white: "⚪ Blanco clásico"
    $options:pt-BR:
      - amber: "🔶 CRT âmbar (Padrão)"
      - green: "🟢 Verde Matrix"
      - cyan: "🩵 Ciano cibernético"
      - white: "⚪ Branco clássico"
    $options:fr-FR:
      - amber: "🔶 CRT ambre (Par défaut)"
      - green: "🟢 Vert Matrix"
      - cyan: "🩵 Cyan cyber"
      - white: "⚪ Monochrome classique"
    $options:it-IT:
      - amber: "🔶 CRT ambra (Predefinito)"
      - green: "🟢 Verde Matrix"
      - cyan: "🩵 Ciano cyber"
      - white: "⚪ Bianco classico"
    $options:pl-PL:
      - amber: "🔶 Bursztynowy CRT (Domyślne)"
      - green: "🟢 Zieleń Matrix"
      - cyan: "🩵 Cybernetyczny cyjan"
      - white: "⚪ Klasyczna biel"
    $options:ja-JP:
      - amber: "🔶 アンバー CRT（既定）"
      - green: "🟢 マトリックスグリーン"
      - cyan: "🩵 サイバーシアン"
      - white: "⚪ クラシックモノクロ"
    $options:ko-KR:
      - amber: "🔶 앰버 CRT (기본값)"
      - green: "🟢 매트릭스 그린"
      - cyan: "🩵 사이버 시안"
      - white: "⚪ 클래식 모노크롬"
    $options:uk-UA:
      - amber: "🔶 Бурштиновий ЕПТ (За замовчуванням)"
      - green: "🟢 Матричний зелений"
      - cyan: "🩵 Кібер-ціан"
      - white: "⚪ Класичний білий"
  - showPromptBar: true
    $name: "💻 Show Terminal Prompt Header"
    $name:tr-TR: "💻 Terminal Komut Satırı Başlığını Göster"
    $name:zh-CN: "💻 显示终端提示符栏"
    $name:zh-TW: "💻 顯示終端機提示字元列"
    $name:ru-RU: "💻 Показывать строку терминала"
    $name:de-DE: "💻 Terminal-Eingabeaufforderung anzeigen"
    $name:es-ES: "💻 Mostrar encabezado de terminal"
    $name:pt-BR: "💻 Mostrar cabeçalho do terminal"
    $name:fr-FR: "💻 Afficher l'en-tête d'invite du terminal"
    $name:it-IT: "💻 Mostra intestazione prompt terminale"
    $name:pl-PL: "💻 Pokaż wiersz poleceń terminala"
    $name:ja-JP: "💻 ターミナルプロンプト行を表示"
    $name:ko-KR: "💻 터미널 프롬프트 헤더 표시"
    $name:uk-UA: "💻 Показувати рядок термінала"
    $description: "Displays the PowerShell prompt line above the ASCII clock."
    $description:tr-TR: "ASCII saatin üzerinde PowerShell komut satırını görüntüler."
    $description:zh-CN: "在 ASCII 时钟上方显示 PowerShell 提示符行。"
    $description:zh-TW: "在 ASCII 時鐘上方顯示 PowerShell 提示字元列。"
    $description:ru-RU: "Отображает строку приглашения PowerShell над ASCII-часами."
    $description:de-DE: "Zeigt die PowerShell-Eingabezeile über der ASCII-Uhr an."
    $description:es-ES: "Muestra la línea de comandos de PowerShell sobre el reloj ASCII."
    $description:pt-BR: "Exibe a linha de comando do PowerShell acima do relógio ASCII."
    $description:fr-FR: "Affiche la ligne d'invite PowerShell au-dessus de l'horloge ASCII."
    $description:it-IT: "Mostra la riga del prompt di PowerShell sopra l'orologio ASCII."
    $description:pl-PL: "Wyświetla wiersz poleceń PowerShell nad zegarem ASCII."
    $description:ja-JP: "ASCII 時計の上に PowerShell プロンプト行を表示します。"
    $description:ko-KR: "ASCII 시계 위에 PowerShell 프롬프트 줄을 표시합니다."
    $description:uk-UA: "Відображає рядок запиту PowerShell над ASCII-годинником."
  - showGlow: true
    $name: "✨ Phosphor Glow Effect"
    $name:tr-TR: "✨ Fosfor Parlama Efekti"
    $name:zh-CN: "✨ 荧光发光效果"
    $name:zh-TW: "✨ 螢光發光效果"
    $name:ru-RU: "✨ Эффект фосфорного свечения"
    $name:de-DE: "✨ Phosphor-Leuchteffekt"
    $name:es-ES: "✨ Efecto de brillo de fósforo"
    $name:pt-BR: "✨ Efeito de brilho de fósforo"
    $name:fr-FR: "✨ Effet de lueur phosphore"
    $name:it-IT: "✨ Effetto bagliore fosforo"
    $name:pl-PL: "✨ Efekt fosforowej poświaty"
    $name:ja-JP: "✨ フォスファーグロー効果"
    $name:ko-KR: "✨ 인광 글로우 효과"
    $name:uk-UA: "✨ Ефект фосфорного світіння"
    $description: "Adds a soft phosphor neon glow around the ASCII digits."
    $description:tr-TR: "ASCII rakamların etrafına yumuşak bir fosfor parlama efekti ekler."
    $description:zh-CN: "在 ASCII 数字周围添加柔和的荧光发光效果。"
    $description:zh-TW: "在 ASCII 數字周圍加入柔和的螢光發光效果。"
    $description:ru-RU: "Добавляет мягкое фосфорное свечение вокруг ASCII-цифр."
    $description:de-DE: "Fügt ein weiches Phosphor-Leuchten um die ASCII-Ziffern hinzu."
    $description:es-ES: "Añade un suave brillo de fósforo alrededor de los dígitos ASCII."
    $description:pt-BR: "Adiciona um brilho suave de fósforo ao redor dos dígitos ASCII."
    $description:fr-FR: "Ajoute une douce lueur phosphore autour des chiffres ASCII."
    $description:it-IT: "Aggiunge un morbido bagliore al fosforo attorno alle cifre ASCII."
    $description:pl-PL: "Dodaje miękką fosforową poświatę wokół cyfr ASCII."
    $description:ja-JP: "ASCII 数字の周囲に柔らかな蛍光グローを追加します。"
    $description:ko-KR: "ASCII 숫자 주위에 부드러운 인광 발광 효과를 추가합니다."
    $description:uk-UA: "Додає м'яке фосфорне світіння навколо ASCII-цифр."
  - cardOpacity: 165
    $name: "🪟 Terminal Card Opacity"
    $name:tr-TR: "🪟 Terminal Kartı Opaklığı"
    $name:zh-CN: "🪟 终端卡片不透明度"
    $name:zh-TW: "🪟 終端機卡片不透明度"
    $name:ru-RU: "🪟 Непрозрачность карточки терминала"
    $name:de-DE: "🪟 Terminalkarten-Deckkraft"
    $name:es-ES: "🪟 Opacidad de tarjeta del terminal"
    $name:pt-BR: "🪟 Opacidade do cartão do terminal"
    $name:fr-FR: "🪟 Opacité de la carte du terminal"
    $name:it-IT: "🪟 Opacità scheda del terminale"
    $name:pl-PL: "🪟 Przezroczystość karty terminala"
    $name:ja-JP: "🪟 ターミナルカードの不透明度"
    $name:ko-KR: "🪟 터미널 카드 불투명도"
    $name:uk-UA: "🪟 Непрозорість картки термінала"
    $description: "Background opacity of the dark terminal card (0 to 255; set 0 to hide the card, default 165)."
    $description:tr-TR: "Koyu terminal kartının arka plan opaklığı (0 ile 255 arası; kartı gizlemek için 0 yapın, varsayılan 165)."
    $description:zh-CN: "深色终端卡片的背景不透明度（0 到 255；设为 0 可隐藏卡片，默认 165）。"
    $description:zh-TW: "深色終端機卡片的背景不透明度（0 到 255；設為 0 可隱藏卡片，預設 165）。"
    $description:ru-RU: "Непрозрачность фона тёмной карточки терминала (от 0 до 255; 0 скрывает карточку, по умолчанию 165)."
    $description:de-DE: "Hintergrunddeckkraft der dunklen Terminalkarte (0 bis 255; 0 blendet die Karte aus, Standard 165)."
    $description:es-ES: "Opacidad de fondo de la tarjeta oscura del terminal (0 a 255; 0 oculta la tarjeta, predeterminado 165)."
    $description:pt-BR: "Opacidade de fundo do cartão escuro do terminal (0 a 255; 0 oculta o cartão, padrão 165)."
    $description:fr-FR: "Opacité d'arrière-plan de la carte sombre du terminal (0 à 255 ; 0 masque la carte, par défaut 165)."
    $description:it-IT: "Opacità dello sfondo della scheda scura del terminale (da 0 a 255; 0 nasconde la scheda, predefinito 165)."
    $description:pl-PL: "Krycie tła ciemnej karty terminala (od 0 do 255; 0 ukrywa kartę, domyślnie 165)."
    $description:ja-JP: "ダークターミナルカードの背景不透明度（0〜255、0 でカードを非表示、既定値 165）。"
    $description:ko-KR: "다크 터미널 카드의 배경 불투명도입니다(0~255, 0으로 설정 시 카드 숨김, 기본값 165)."
    $description:uk-UA: "Непрозорість фону темної картки термінала (від 0 до 255; 0 приховує картку, за замовчуванням 165)."
  $name: "🖥️ ANSI Shadow (Terminal ASCII)"
  $name:tr-TR: "🖥️ ANSI Shadow (Terminal ASCII)"
  $name:zh-CN: "🖥️ ANSI Shadow (Terminal ASCII)"
  $name:zh-TW: "🖥️ ANSI Shadow (Terminal ASCII)"
  $name:ru-RU: "🖥️ ANSI Shadow (Terminal ASCII)"
  $name:de-DE: "🖥️ ANSI Shadow (Terminal ASCII)"
  $name:es-ES: "🖥️ ANSI Shadow (Terminal ASCII)"
  $name:pt-BR: "🖥️ ANSI Shadow (Terminal ASCII)"
  $name:fr-FR: "🖥️ ANSI Shadow (Terminal ASCII)"
  $name:it-IT: "🖥️ ANSI Shadow (Terminal ASCII)"
  $name:pl-PL: "🖥️ ANSI Shadow (Terminal ASCII)"
  $name:ja-JP: "🖥️ ANSI Shadow (Terminal ASCII)"
  $name:ko-KR: "🖥️ ANSI Shadow (Terminal ASCII)"
  $name:uk-UA: "🖥️ ANSI Shadow (Terminal ASCII)"
- cyberpunkSettings:
  - colorPreset: default
    $name: "🎯 HUD Color Preset"
    $name:tr-TR: "🎯 HUD Renk Teması"
    $name:zh-CN: "🎯 HUD 配色方案"
    $name:zh-TW: "🎯 HUD 色彩配置"
    $name:ru-RU: "🎯 Цветовая схема HUD"
    $name:de-DE: "🎯 HUD-Farbschema"
    $name:es-ES: "🎯 Paleta de color HUD"
    $name:pt-BR: "🎯 Esquema de cores HUD"
    $name:fr-FR: "🎯 Palette de couleurs HUD"
    $name:it-IT: "🎯 Schema colori HUD"
    $name:pl-PL: "🎯 Motyw kolorystyczny HUD"
    $name:ja-JP: "🎯 HUD カラープリセット"
    $name:ko-KR: "🎯 HUD 색상 프리셋"
    $name:uk-UA: "🎯 Колірна схема HUD"
    $description: "Accent palette for the Cyberpunk Sci-Fi HUD terminal."
    $description:tr-TR: "Cyberpunk Sci-Fi HUD terminali için vurgu renk paleti."
    $description:zh-CN: "Cyberpunk Sci-Fi HUD 终端的强调色方案。"
    $description:zh-TW: "Cyberpunk Sci-Fi HUD 終端機的強調色配置。"
    $description:ru-RU: "Акцентная цветовая палитра для терминала Cyberpunk Sci-Fi HUD."
    $description:de-DE: "Akzent-Farbpalette für das Cyberpunk Sci-Fi HUD-Terminal."
    $description:es-ES: "Paleta de acento para la terminal Cyberpunk Sci-Fi HUD."
    $description:pt-BR: "Paleta de destaque para o terminal Cyberpunk Sci-Fi HUD."
    $description:fr-FR: "Palette d'accentuation pour le terminal Cyberpunk Sci-Fi HUD."
    $description:it-IT: "Tavolozza di colori per il terminale Cyberpunk Sci-Fi HUD."
    $description:pl-PL: "Paleta kolorów akcentu dla terminala Cyberpunk Sci-Fi HUD."
    $description:ja-JP: "Cyberpunk Sci-Fi HUD ターミナルのアクセントカラー。"
    $description:ko-KR: "Cyberpunk Sci-Fi HUD 터미널의 강조 색상 팔레트입니다."
    $description:uk-UA: "Акцентна колірна палітра для термінала Cyberpunk Sci-Fi HUD."
    $options:
      - default: "🩵🟡 Cyan & Acid Yellow (Default)"
      - matrix: "🟢 Matrix Neon Green"
      - crimson: "🔴🔶 Crimson & Amber"
      - violet: "🟣🩵 Neon Violet & Cyan"
    $options:tr-TR:
      - default: "🩵🟡 Cyan & Acid Yellow (Varsayılan)"
      - matrix: "🟢 Matrix Neon Yeşili"
      - crimson: "🔴🔶 Kızıl & Kehribar"
      - violet: "🟣🩵 Neon Mor & Cyan"
    $options:zh-CN:
      - default: "🩵🟡 青色与酸性黄（默认）"
      - matrix: "🟢 矩阵霓虹绿"
      - crimson: "🔴🔶 绯红与琥珀"
      - violet: "🟣🩵 霓虹紫与青"
    $options:zh-TW:
      - default: "🩵🟡 青色與酸性黃（預設）"
      - matrix: "🟢 矩陣霓虹綠"
      - crimson: "🔴🔶 緋紅與琥珀"
      - violet: "🟣🩵 霓虹紫與青"
    $options:ru-RU:
      - default: "🩵🟡 Циан и кислотно-жёлтый (по умолчанию)"
      - matrix: "🟢 Матричный неоново-зелёный"
      - crimson: "🔴🔶 Багровый и янтарный"
      - violet: "🟣🩵 Неоновый фиолетовый и циан"
    $options:de-DE:
      - default: "🩵🟡 Cyan & Acid Yellow (Standard)"
      - matrix: "🟢 Matrix-Neongrün"
      - crimson: "🔴🔶 Karmesinrot & Bernstein"
      - violet: "🟣🩵 Neonviolett & Cyan"
    $options:es-ES:
      - default: "🩵🟡 Cian y amarillo ácido (Predeterminado)"
      - matrix: "🟢 Verde neón Matrix"
      - crimson: "🔴🔶 Carmesí y ámbar"
      - violet: "🟣🩵 Violeta neón y cian"
    $options:pt-BR:
      - default: "🩵🟡 Ciano e amarelo ácido (Padrão)"
      - matrix: "🟢 Verde neon Matrix"
      - crimson: "🔴🔶 Carmesim e âmbar"
      - violet: "🟣🩵 Violeta neon e ciano"
    $options:fr-FR:
      - default: "🩵🟡 Cyan et jaune acide (Par défaut)"
      - matrix: "🟢 Vert néon Matrix"
      - crimson: "🔴🔶 Cramoisi et ambre"
      - violet: "🟣🩵 Violet néon et cyan"
    $options:it-IT:
      - default: "🩵🟡 Ciano e giallo acido (Predefinito)"
      - matrix: "🟢 Verde neon Matrix"
      - crimson: "🔴🔶 Cremisi e ambra"
      - violet: "🟣🩵 Viola neon e ciano"
    $options:pl-PL:
      - default: "🩵🟡 Cyjan i kwasowy żółty (Domyślne)"
      - matrix: "🟢 Neonowa zieleń Matrix"
      - crimson: "🔴🔶 Karmazyn i bursztyn"
      - violet: "🟣🩵 Neonowy fiolet i cyjan"
    $options:ja-JP:
      - default: "🩵🟡 シアン & アシッドイエロー（既定）"
      - matrix: "🟢 マトリックスネオングリーン"
      - crimson: "🔴🔶 クリムゾン & アンバー"
      - violet: "🟣🩵 ネオンバイオレット & シアン"
    $options:ko-KR:
      - default: "🩵🟡 시안 & 애시드 옐로우 (기본값)"
      - matrix: "🟢 매트릭스 네온 그린"
      - crimson: "🔴🔶 크림슨 & 앰버"
      - violet: "🟣🩵 네온 바이올렛 & 시안"
    $options:uk-UA:
      - default: "🩵🟡 Ціан і кислотно-жовтий (За замовчуванням)"
      - matrix: "🟢 Матричний неоново-зелений"
      - crimson: "🔴🔶 Багряний і бурштиновий"
      - violet: "🟣🩵 Неоновий фіолетовий і ціан"
  - showHeaderBar: true
    $name: "📊 Show Top Telemetry Bar"
    $name:tr-TR: "📊 Üst Telemetri Çubuğunu Göster"
    $name:zh-CN: "📊 显示顶部遥测栏"
    $name:zh-TW: "📊 顯示頂部遙測列"
    $name:ru-RU: "📊 Показывать верхнюю панель телеметрии"
    $name:de-DE: "📊 Obere Telemetrieleiste anzeigen"
    $name:es-ES: "📊 Mostrar barra de telemetría superior"
    $name:pt-BR: "📊 Mostrar barra de telemetria superior"
    $name:fr-FR: "📊 Afficher la barre de télémétrie supérieure"
    $name:it-IT: "📊 Mostra barra di telemetria superiore"
    $name:pl-PL: "📊 Pokaż górny pasek telemetrii"
    $name:ja-JP: "📊 上部テレメトリバーを表示"
    $name:ko-KR: "📊 상단 텔레메트리 바 표시"
    $name:uk-UA: "📊 Показувати верхню панель телеметрії"
    $description: "Displays the SYS.LOC // TIME_SYNC header bar and status indicators."
    $description:tr-TR: "SYS.LOC // TIME_SYNC üst bilgi çubuğunu ve durum göstergelerini görüntüler."
    $description:zh-CN: "显示 SYS.LOC // TIME_SYNC 顶部信息栏及状态指示器。"
    $description:zh-TW: "顯示 SYS.LOC // TIME_SYNC 頂部資訊列及狀態指示器。"
    $description:ru-RU: "Отображает верхнюю строку SYS.LOC // TIME_SYNC и индикаторы состояния."
    $description:de-DE: "Zeigt die SYS.LOC // TIME_SYNC-Kopfzeile und Statusanzeigen an."
    $description:es-ES: "Muestra la barra superior SYS.LOC // TIME_SYNC y los indicadores de estado."
    $description:pt-BR: "Exibe a barra superior SYS.LOC // TIME_SYNC e os indicadores de status."
    $description:fr-FR: "Affiche la barre d'en-tête SYS.LOC // TIME_SYNC et les indicateurs d'état."
    $description:it-IT: "Mostra la barra superiore SYS.LOC // TIME_SYNC e gli indicatori di stato."
    $description:pl-PL: "Wyświetla górny pasek SYS.LOC // TIME_SYNC oraz wskaźniki stanu."
    $description:ja-JP: "SYS.LOC // TIME_SYNC ヘッダーバーとステータス表示を表示します。"
    $description:ko-KR: "SYS.LOC // TIME_SYNC 상단 바 및 상태 표시기를 표시합니다."
    $description:uk-UA: "Відображає верхній рядок SYS.LOC // TIME_SYNC та індикатори стану."
  - chassisOpacity: 170
    $name: "🪟 Chassis Opacity"
    $name:tr-TR: "🪟 Gövde Opaklığı"
    $name:zh-CN: "🪟 外框不透明度"
    $name:zh-TW: "🪟 外框不透明度"
    $name:ru-RU: "🪟 Непрозрачность корпуса"
    $name:de-DE: "🪟 Gehäuse-Deckkraft"
    $name:es-ES: "🪟 Opacidad del chasis"
    $name:pt-BR: "🪟 Opacidade do chassi"
    $name:fr-FR: "🪟 Opacité du châssis"
    $name:it-IT: "🪟 Opacità chassis"
    $name:pl-PL: "🪟 Przezroczystość obudowy"
    $name:ja-JP: "🪟 シャーシの不透明度"
    $name:ko-KR: "🪟 섀시 불투명도"
    $name:uk-UA: "🪟 Непрозорість корпусу"
    $description: "Background opacity of the HUD chassis (0 to 255; default 170)."
    $description:tr-TR: "HUD gövdesinin arka plan opaklığı (0 ile 255 arası; varsayılan 170)."
    $description:zh-CN: "HUD 外框的背景不透明度（0 到 255；默认 170）。"
    $description:zh-TW: "HUD 外框的背景不透明度（0 到 255；預設 170）。"
    $description:ru-RU: "Непрозрачность фона корпуса HUD (от 0 до 255; по умолчанию 170)."
    $description:de-DE: "Hintergrunddeckkraft des HUD-Gehäuses (0 bis 255; Standard 170)."
    $description:es-ES: "Opacidad de fondo del chasis del HUD (0 a 255; predeterminado 170)."
    $description:pt-BR: "Opacidade de fundo do chassi do HUD (0 a 255; padrão 170)."
    $description:fr-FR: "Opacité d'arrière-plan du châssis HUD (0 à 255 ; par défaut 170)."
    $description:it-IT: "Opacità dello sfondo dello chassis HUD (da 0 a 255; predefinito 170)."
    $description:pl-PL: "Krycie tła obudowy HUD (od 0 do 255; domyślnie 170)."
    $description:ja-JP: "HUD シャーシの背景不透明度（0〜255、既定値 170）。"
    $description:ko-KR: "HUD 섀시의 배경 불투명도입니다(0~255, 기본값 170)."
    $description:uk-UA: "Непрозорість фону корпусу HUD (від 0 до 255; за замовчуванням 170)."
  $name: "⚡ Cyberpunk Sci-Fi HUD"
  $name:tr-TR: "⚡ Cyberpunk Sci-Fi HUD"
  $name:zh-CN: "⚡ Cyberpunk Sci-Fi HUD"
  $name:zh-TW: "⚡ Cyberpunk Sci-Fi HUD"
  $name:ru-RU: "⚡ Cyberpunk Sci-Fi HUD"
  $name:de-DE: "⚡ Cyberpunk Sci-Fi HUD"
  $name:es-ES: "⚡ Cyberpunk Sci-Fi HUD"
  $name:pt-BR: "⚡ Cyberpunk Sci-Fi HUD"
  $name:fr-FR: "⚡ Cyberpunk Sci-Fi HUD"
  $name:it-IT: "⚡ Cyberpunk Sci-Fi HUD"
  $name:pl-PL: "⚡ Cyberpunk Sci-Fi HUD"
  $name:ja-JP: "⚡ Cyberpunk Sci-Fi HUD"
  $name:ko-KR: "⚡ Cyberpunk Sci-Fi HUD"
  $name:uk-UA: "⚡ Cyberpunk Sci-Fi HUD"
*/
// ==/WindhawkModSettings==

#include <windows.h>
#undef GetCurrentTime
#include <roapi.h>
#include <powrprof.h>
#include <d2d1.h>
#include <d2d1effects.h>
#include <dwrite_3.h>
#include <windhawk_api.h>
#include <windhawk_utils.h>
#include <winrt/Windows.ApplicationModel.h>
#include <winrt/Windows.ApplicationModel.Core.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.Graphics.h>
#include <winrt/Windows.Graphics.Effects.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Documents.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <mutex>
#include <optional>
#include <string>
#include <vector>

namespace wac = winrt::Windows::ApplicationModel::Core;
namespace wg = winrt::Windows::Graphics;
namespace wge = winrt::Windows::Graphics::Effects;
namespace wuc = winrt::Windows::UI::Composition;
namespace wucore = winrt::Windows::UI::Core;
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxd = winrt::Windows::UI::Xaml::Documents;
namespace wuxh = winrt::Windows::UI::Xaml::Hosting;
namespace wuxm = winrt::Windows::UI::Xaml::Media;
namespace wuxs = winrt::Windows::UI::Xaml::Shapes;
namespace wu = winrt::Windows::UI;

struct PixelThemeSettings {
    std::wstring dotShape;
    wu::Color ledColor;
    bool showBackplate;
    int backplateOpacity;
};

struct VerticalThemeSettings {
    std::wstring variant;
    int rowSpacing;
    int minuteOpacity;
    bool hasCustomTextColor;
    wu::Color textColor;
    std::wstring fontFamily;
    bool showShadow;
    int liquidGlass;
};

struct FlipThemeSettings {
    int cornerRadius;
    bool showSplitSeam;
    bool hasCustomDigitColor;
    wu::Color digitColor;
};

struct MinimalistThemeSettings {
    std::wstring variant;
    std::wstring fontWeight;
    bool hasCustomTextColor;
    wu::Color textColor;
    std::wstring fontFamily;
    bool showShadow;
    int liquidGlass;
};

struct MacosGlassThemeSettings {
    std::wstring fontWeight;
    bool hasCustomTextColor;
    wu::Color textColor;
    bool showShadow;
    int liquidGlass;
    int verticalStretch;
};

struct CyberpunkThemeSettings {
    std::wstring colorPreset;
    bool showHeaderBar;
    int chassisOpacity;
};

struct AnsiThemeSettings {
    std::wstring colorPreset;
    bool showPromptBar;
    bool showGlow;
    int cardOpacity;
};

// Mod Configuration Settings
struct ModSettings {
    std::wstring clockStyle;
    std::wstring timeFormat;
    std::wstring dateFormat;
    bool showSeconds;
    int glassOpacity;
    int clockFontSize;
    int rawClockFontSize;
    int verticalOffset;
    int horizontalOffset;
    std::wstring clockAlignment;
    std::wstring rawClockAlignment;
    bool hideDefaultWidgets;
    bool showDateCapsule;
    bool showBatteryStatus;
    PixelThemeSettings pixel;
    VerticalThemeSettings vertical;
    FlipThemeSettings flip;
    MinimalistThemeSettings minimalist;
    MacosGlassThemeSettings macosGlass;
    CyberpunkThemeSettings cyberpunk;
    AnsiThemeSettings ansi;
} g_settings;

inline bool IsVerticalStyle(const std::wstring& style) {
    return style == L"vertical";
}

inline bool IsMacosGlassStyle(const std::wstring& style) {
    return style == L"macosStencil" ||
           style == L"macosTall" ||
           style == L"macosRails";
}

inline std::wstring ReadStringSetting(const wchar_t* name, const wchar_t* fallback = L"") {
    auto val = WindhawkUtils::StringSetting::make(name);
    if (!*val.get()) return fallback;
    std::wstring s(val.get());
    size_t start = s.find_first_not_of(L" \t\r\n");
    if (start == std::wstring::npos) return fallback;
    size_t end = s.find_last_not_of(L" \t\r\n");
    return s.substr(start, end - start + 1);
}

inline int HexCharToInt(wchar_t c) {
    if (c >= L'0' && c <= L'9') return c - L'0';
    if (c >= L'a' && c <= L'f') return c - L'a' + 10;
    if (c >= L'A' && c <= L'F') return c - L'A' + 10;
    return -1;
}

inline bool TryParseHexColor(const std::wstring& input, wu::Color& outColor) {
    if (input.empty()) return false;
    std::wstring hex = (input[0] == L'#') ? input.substr(1) : input;
    if (hex.size() == 3) {
        int r = HexCharToInt(hex[0]);
        int g = HexCharToInt(hex[1]);
        int b = HexCharToInt(hex[2]);
        if (r < 0 || g < 0 || b < 0) return false;
        outColor = wu::ColorHelper::FromArgb(255, (uint8_t)(r * 17), (uint8_t)(g * 17), (uint8_t)(b * 17));
        return true;
    }
    if (hex.size() != 6 && hex.size() != 8) return false;
    uint8_t bytes[4] = { 255, 0, 0, 0 };
    size_t offset = (hex.size() == 8) ? 0 : 1;
    for (size_t i = 0; i < hex.size(); i += 2) {
        int hi = HexCharToInt(hex[i]);
        int lo = HexCharToInt(hex[i + 1]);
        if (hi < 0 || lo < 0) return false;
        bytes[offset + (i / 2)] = (uint8_t)((hi << 4) | lo);
    }
    outColor = wu::ColorHelper::FromArgb(bytes[0], bytes[1], bytes[2], bytes[3]);
    return true;
}

inline bool ResolveColorSetting(const std::wstring& input, wu::Color& outColor) {
    if (input.empty()) return false;
    std::wstring lower;
    lower.reserve(input.size());
    for (wchar_t c : input) {
        if (c == L' ' || c == L'\t') continue;
        lower.push_back((c >= L'A' && c <= L'Z') ? (wchar_t)(c - L'A' + L'a') : c);
    }
    if (lower.empty() || lower == L"default") return false;
    if (lower == L"white")   { outColor = wu::Colors::White(); return true; }
    if (lower == L"black")   { outColor = wu::ColorHelper::FromArgb(255, 18, 18, 18); return true; }
    if (lower == L"silver")  { outColor = wu::ColorHelper::FromArgb(255, 200, 208, 216); return true; }
    if (lower == L"red")     { outColor = wu::ColorHelper::FromArgb(255, 239, 68, 68); return true; }
    if (lower == L"orange")  { outColor = wu::ColorHelper::FromArgb(255, 249, 115, 22); return true; }
    if (lower == L"yellow")  { outColor = wu::ColorHelper::FromArgb(255, 250, 204, 21); return true; }
    if (lower == L"cyan")    { outColor = wu::ColorHelper::FromArgb(255, 0, 245, 255); return true; }
    if (lower == L"blue")    { outColor = wu::ColorHelper::FromArgb(255, 96, 165, 250); return true; }
    if (lower == L"green")   { outColor = wu::ColorHelper::FromArgb(255, 0, 255, 136); return true; }
    if (lower == L"amber")   { outColor = wu::ColorHelper::FromArgb(255, 255, 176, 0); return true; }
    if (lower == L"coral")   { outColor = wu::ColorHelper::FromArgb(255, 255, 90, 95); return true; }
    if (lower == L"magenta") { outColor = wu::ColorHelper::FromArgb(255, 255, 59, 154); return true; }
    if (lower == L"violet")  { outColor = wu::ColorHelper::FromArgb(255, 167, 139, 250); return true; }
    return TryParseHexColor(input, outColor);
}

inline winrt::Windows::UI::Text::FontWeight ResolveFontWeight(
    const std::wstring& key,
    winrt::Windows::UI::Text::FontWeight fallback)
{
    if (key == L"thin") return winrt::Windows::UI::Text::FontWeights::Thin();
    if (key == L"light") return winrt::Windows::UI::Text::FontWeights::Light();
    if (key == L"normal") return winrt::Windows::UI::Text::FontWeights::Normal();
    if (key == L"semibold") return winrt::Windows::UI::Text::FontWeights::SemiBold();
    if (key == L"bold") return winrt::Windows::UI::Text::FontWeights::Bold();
    return fallback;
}

bool DetectSystemIs12Hour() {
    WCHAR fmt[64] = {0};
    if (GetLocaleInfoW(LOCALE_USER_DEFAULT, LOCALE_SSHORTTIME, fmt, ARRAYSIZE(fmt)) > 0 ||
        GetLocaleInfoW(LOCALE_USER_DEFAULT, LOCALE_STIMEFORMAT, fmt, ARRAYSIZE(fmt)) > 0) {
        // Ignore single-quoted literal text (e.g. French "HH 'h' mm") when scanning tokens
        bool inQuote = false;
        for (size_t i = 0; fmt[i] != L'\0'; ++i) {
            if (fmt[i] == L'\'') {
                inQuote = !inQuote;
                continue;
            }
            if (inQuote) continue;
            if (fmt[i] == L'H') return false; // 24-hour
            if (fmt[i] == L'h') return true;  // 12-hour
        }
    }
    return false;
}

void UpdateTickCadenceFromSettings();

// Loads every setting. Before the UI hook is installed this may run on any
// thread; afterwards it must run on the lock screen UI thread.
void LoadSettings() {
    g_settings.clockStyle = ReadStringSetting(L"clockStyle", L"pixel");
    // Migrate legacy "aura" users seamlessly to Minimalist Sonoma ("macos")
    if (g_settings.clockStyle == L"aura") {
        g_settings.clockStyle = L"macos";
    }

    // Migrate legacy vertical clock styles seamlessly to unified "vertical" + variant
    std::wstring legacyVerticalVariant;
    if (g_settings.clockStyle == L"verticalBahnschrift") {
        g_settings.clockStyle = L"vertical";
        legacyVerticalVariant = L"bahnschrift";
    } else if (g_settings.clockStyle == L"verticalSegoe") {
        g_settings.clockStyle = L"vertical";
        legacyVerticalVariant = L"segoe";
    } else if (g_settings.clockStyle == L"verticalImpact") {
        g_settings.clockStyle = L"vertical";
        legacyVerticalVariant = L"impact";
    }

    if (g_settings.clockStyle != L"pixel" && g_settings.clockStyle != L"flip" &&
        g_settings.clockStyle != L"vintage" && g_settings.clockStyle != L"macos" &&
        g_settings.clockStyle != L"macosStencil" && g_settings.clockStyle != L"macosTall" &&
        g_settings.clockStyle != L"macosRails" &&
        g_settings.clockStyle != L"cyberpunk" && g_settings.clockStyle != L"ansiShadow" &&
        g_settings.clockStyle != L"vertical" &&
        g_settings.clockStyle != L"defaultOnly") {
        g_settings.clockStyle = L"pixel";
    }

    std::wstring rawTimeFormat = ReadStringSetting(L"timeFormat", L"auto");
    if (rawTimeFormat == L"24h" || rawTimeFormat == L"12h") {
        g_settings.timeFormat = rawTimeFormat;
    } else {
        g_settings.timeFormat = DetectSystemIs12Hour() ? L"12h" : L"24h";
    }

    // 2-row vertical stack clocks have no seconds display.
    // "auto" follows the theme default (off for Minimalist Sonoma, macOS Liquid Glass styles, and flip clocks;
    // on for Retro Pixel, ANSI Shadow, and Cyberpunk HUD).
    bool isVertical = IsVerticalStyle(g_settings.clockStyle);
    bool supportsSeconds = !isVertical;
    std::wstring rawShowSeconds = ReadStringSetting(L"showSeconds", L"auto");
    if (rawShowSeconds == L"on" || rawShowSeconds == L"1") {
        g_settings.showSeconds = supportsSeconds;
    } else if (rawShowSeconds == L"off" || rawShowSeconds == L"0") {
        g_settings.showSeconds = false;
    } else {
        bool autoOff = (g_settings.clockStyle == L"macos" ||
                        g_settings.clockStyle == L"flip" ||
                        g_settings.clockStyle == L"vintage" ||
                        IsMacosGlassStyle(g_settings.clockStyle));
        g_settings.showSeconds = supportsSeconds && !autoOff;
    }

    g_settings.glassOpacity = std::clamp(Wh_GetIntSetting(L"flipSettings.glassOpacity"), 0, 255);

    g_settings.minimalist.variant = ReadStringSetting(L"minimalistSettings.variant", L"sonoma");
    if (g_settings.minimalist.variant != L"sonoma" &&
        g_settings.minimalist.variant != L"outlineSplit" &&
        g_settings.minimalist.variant != L"dualWeightBar") {
        g_settings.minimalist.variant = L"sonoma";
    }

    int fontSetting = Wh_GetIntSetting(L"clockFontSize");
    if (fontSetting <= 0) {
        g_settings.rawClockFontSize = 0;
    } else {
        g_settings.rawClockFontSize = std::clamp(fontSetting, 20, 300);
    }
    if (fontSetting <= 0) {
        if (g_settings.clockStyle == L"macos") {
            if (g_settings.minimalist.variant == L"outlineSplit") {
                fontSetting = 105;
            } else if (g_settings.minimalist.variant == L"dualWeightBar") {
                fontSetting = 92;
            } else {
                fontSetting = 95;
            }
        } else if (g_settings.clockStyle == L"macosTall") {
            fontSetting = 100;
        } else if (IsMacosGlassStyle(g_settings.clockStyle)) {
            fontSetting = 90;
        } else if (g_settings.clockStyle == L"flip" || g_settings.clockStyle == L"vintage") {
            fontSetting = 140;
        } else if (g_settings.clockStyle == L"pixel" || g_settings.clockStyle == L"ansiShadow" || isVertical) {
            fontSetting = 155;
        } else {
            fontSetting = 165;
        }
    }
    g_settings.clockFontSize = std::clamp(fontSetting, 20, 300);

    g_settings.verticalOffset = std::clamp(Wh_GetIntSetting(L"verticalOffset"), -400, 600);
    g_settings.horizontalOffset = std::clamp(Wh_GetIntSetting(L"horizontalOffset"), -600, 600);

    std::wstring rawAlign = ReadStringSetting(L"clockAlignment", L"auto");
    if (rawAlign != L"auto" &&
        rawAlign != L"topLeft" && rawAlign != L"topCenter" && rawAlign != L"topRight" &&
        rawAlign != L"left" && rawAlign != L"center" && rawAlign != L"right" &&
        rawAlign != L"bottomLeft" && rawAlign != L"bottomCenter" && rawAlign != L"bottomRight") {
        rawAlign = L"auto";
    }
    g_settings.rawClockAlignment = rawAlign;

    // "auto" maps to the theme default; an explicit choice is always honored.
    if (rawAlign == L"auto") {
        if (g_settings.clockStyle == L"macos") {
            if (g_settings.minimalist.variant == L"dualWeightBar") {
                g_settings.clockAlignment = L"left";
            } else if (g_settings.minimalist.variant == L"outlineSplit") {
                g_settings.clockAlignment = L"topCenter";
            } else {
                g_settings.clockAlignment = L"bottomLeft";
            }
        } else if (IsMacosGlassStyle(g_settings.clockStyle)) {
            g_settings.clockAlignment = L"topCenter";
        } else {
            g_settings.clockAlignment = L"center";
        }
    } else {
        g_settings.clockAlignment = rawAlign;
    }

    g_settings.dateFormat = ReadStringSetting(L"dateFormat", L"auto");

    g_settings.hideDefaultWidgets = Wh_GetIntSetting(L"hideDefaultWidgets") != 0;
    g_settings.showDateCapsule = Wh_GetIntSetting(L"showDateCapsule") != 0;
    g_settings.showBatteryStatus = Wh_GetIntSetting(L"showBatteryStatus") != 0;

    // 1. Retro Pixel settings group
    g_settings.pixel.dotShape = ReadStringSetting(L"pixelSettings.dotShape", L"circle");
    if (g_settings.pixel.dotShape != L"circle" &&
        g_settings.pixel.dotShape != L"square" &&
        g_settings.pixel.dotShape != L"rounded") {
        g_settings.pixel.dotShape = L"circle";
    }
    if (!ResolveColorSetting(ReadStringSetting(L"pixelSettings.ledColor", L"default"), g_settings.pixel.ledColor)) {
        g_settings.pixel.ledColor = wu::Colors::White();
    }
    g_settings.pixel.showBackplate = Wh_GetIntSetting(L"pixelSettings.showBackplate") != 0;
    g_settings.pixel.backplateOpacity = std::clamp(Wh_GetIntSetting(L"pixelSettings.backplateOpacity"), 0, 255);

    // 2. Vertical Stack settings group
    std::wstring configuredVerticalVariant = ReadStringSetting(L"verticalSettings.variant", L"bahnschrift");
    if (configuredVerticalVariant != L"bahnschrift" &&
        configuredVerticalVariant != L"segoe" &&
        configuredVerticalVariant != L"impact") {
        configuredVerticalVariant = L"bahnschrift";
    }
    if (!legacyVerticalVariant.empty() && configuredVerticalVariant == L"bahnschrift") {
        g_settings.vertical.variant = legacyVerticalVariant;
    } else {
        g_settings.vertical.variant = configuredVerticalVariant;
    }
    g_settings.vertical.rowSpacing = std::clamp(Wh_GetIntSetting(L"verticalSettings.rowSpacing"), -60, 120);
    g_settings.vertical.minuteOpacity = Wh_GetIntSetting(L"verticalSettings.minuteOpacity");
    if (g_settings.vertical.minuteOpacity != 0) {
        g_settings.vertical.minuteOpacity = std::clamp(g_settings.vertical.minuteOpacity, 10, 100);
    }
    g_settings.vertical.hasCustomTextColor =
        ResolveColorSetting(ReadStringSetting(L"verticalSettings.textColor", L"default"), g_settings.vertical.textColor);
    g_settings.vertical.fontFamily = ReadStringSetting(L"verticalSettings.fontFamily", L"default");
    if (g_settings.vertical.fontFamily == L"default") g_settings.vertical.fontFamily.clear();
    g_settings.vertical.showShadow = Wh_GetIntSetting(L"verticalSettings.showShadow") != 0;
    g_settings.vertical.liquidGlass = std::clamp(Wh_GetIntSetting(L"verticalSettings.liquidGlass"), 0, 100);

    // 3. Flip Clock settings group
    g_settings.flip.cornerRadius = std::clamp(Wh_GetIntSetting(L"flipSettings.cornerRadius"), -1, 48);
    g_settings.flip.showSplitSeam = Wh_GetIntSetting(L"flipSettings.showSplitSeam") != 0;
    g_settings.flip.hasCustomDigitColor =
        ResolveColorSetting(ReadStringSetting(L"flipSettings.digitColor", L"default"), g_settings.flip.digitColor);

    // 4. Minimalist Clocks settings group (Sonoma, Outline Split, Dual-Weight Horizontal)
    g_settings.minimalist.fontWeight = ReadStringSetting(L"minimalistSettings.fontWeight", L"default");
    if (g_settings.minimalist.fontWeight != L"default" &&
        g_settings.minimalist.fontWeight != L"thin" &&
        g_settings.minimalist.fontWeight != L"light" &&
        g_settings.minimalist.fontWeight != L"normal" &&
        g_settings.minimalist.fontWeight != L"semibold" &&
        g_settings.minimalist.fontWeight != L"bold") {
        g_settings.minimalist.fontWeight = L"default";
    }
    g_settings.minimalist.hasCustomTextColor =
        ResolveColorSetting(ReadStringSetting(L"minimalistSettings.textColor", L"default"), g_settings.minimalist.textColor);
    g_settings.minimalist.fontFamily = ReadStringSetting(L"minimalistSettings.fontFamily", L"default");
    if (g_settings.minimalist.fontFamily == L"default") g_settings.minimalist.fontFamily.clear();
    g_settings.minimalist.showShadow = Wh_GetIntSetting(L"minimalistSettings.showShadow") != 0;
    g_settings.minimalist.liquidGlass = std::clamp(Wh_GetIntSetting(L"minimalistSettings.liquidGlass"), -1, 100);

    // 4b. macOS Liquid Glass settings group (Stencil, Rails, Tall / Stretch)
    // Seamless v3.1 -> v3.2 backward-compatibility: in v3.1, macOS Liquid Glass shared minimalistSettings
    // (including minimalistSettings.verticalStretch, which is now moved here). Only migrate when no
    // macosGlassSettings keys exist in storage yet; when partial/sparse raw JSON omits boolean/int keys
    // alongside no string keys, preserve YAML defaults (showShadow=true, liquidGlass=-1, verticalStretch=175).
    int legacyVerticalStretch = Wh_GetIntSetting(L"minimalistSettings.verticalStretch");
    bool hasLegacyMacosGlassConfig = (legacyVerticalStretch > 0);

    std::wstring rawGlassWeightSetting = ReadStringSetting(L"macosGlassSettings.fontWeight", L"");
    std::wstring rawGlassColorSetting = ReadStringSetting(L"macosGlassSettings.textColor", L"");
    int rawGlassShadowSetting = Wh_GetIntSetting(L"macosGlassSettings.showShadow");
    int rawGlassLiquidSetting = Wh_GetIntSetting(L"macosGlassSettings.liquidGlass");
    int rawGlassStretchSetting = Wh_GetIntSetting(L"macosGlassSettings.verticalStretch");
    bool hasGlassStringKeys = !rawGlassWeightSetting.empty() || !rawGlassColorSetting.empty();
    bool hasExplicitMacosGlassConfig =
        hasGlassStringKeys || (rawGlassShadowSetting != 0) ||
        (rawGlassLiquidSetting != 0) || (rawGlassStretchSetting != 0);

    if (!hasExplicitMacosGlassConfig && hasLegacyMacosGlassConfig) {
        g_settings.macosGlass.fontWeight = g_settings.minimalist.fontWeight;
        g_settings.macosGlass.hasCustomTextColor = g_settings.minimalist.hasCustomTextColor;
        g_settings.macosGlass.textColor = g_settings.minimalist.textColor;
        g_settings.macosGlass.showShadow = g_settings.minimalist.showShadow;
        g_settings.macosGlass.liquidGlass = g_settings.minimalist.liquidGlass;
        g_settings.macosGlass.verticalStretch = std::clamp(legacyVerticalStretch, 100, 240);
    } else if (!hasExplicitMacosGlassConfig) {
        g_settings.macosGlass.fontWeight = L"default";
        g_settings.macosGlass.hasCustomTextColor = false;
        g_settings.macosGlass.showShadow = true;
        g_settings.macosGlass.liquidGlass = -1;
        g_settings.macosGlass.verticalStretch = 175;
    } else {
        std::wstring rawGlassWeight = rawGlassWeightSetting.empty() ? L"default" : rawGlassWeightSetting;
        if (rawGlassWeight != L"default" &&
            rawGlassWeight != L"thin" &&
            rawGlassWeight != L"light" &&
            rawGlassWeight != L"normal" &&
            rawGlassWeight != L"semibold" &&
            rawGlassWeight != L"bold") {
            rawGlassWeight = L"default";
        }
        g_settings.macosGlass.fontWeight = rawGlassWeight;

        std::wstring rawGlassColor = rawGlassColorSetting.empty() ? L"default" : rawGlassColorSetting;
        g_settings.macosGlass.hasCustomTextColor =
            ResolveColorSetting(rawGlassColor, g_settings.macosGlass.textColor);

        // When Windhawk saved the full group, string keys are present so 0 means explicit false/disabled.
        // In sparse raw JSON without string keys (e.g. only verticalStretch=200), keep YAML defaults for omitted 0s.
        g_settings.macosGlass.showShadow = hasGlassStringKeys
            ? (rawGlassShadowSetting != 0)
            : true;

        int rawGlassLiquid = (!hasGlassStringKeys && rawGlassLiquidSetting == 0) ? -1 : rawGlassLiquidSetting;
        g_settings.macosGlass.liquidGlass = std::clamp(rawGlassLiquid, -1, 100);

        int rawGlassStretch = (rawGlassStretchSetting == 0) ? 175 : rawGlassStretchSetting;
        g_settings.macosGlass.verticalStretch = std::clamp(rawGlassStretch, 100, 240);
    }

    // 5. Cyberpunk HUD settings group
    g_settings.cyberpunk.colorPreset = ReadStringSetting(L"cyberpunkSettings.colorPreset", L"default");
    if (g_settings.cyberpunk.colorPreset != L"default" &&
        g_settings.cyberpunk.colorPreset != L"matrix" &&
        g_settings.cyberpunk.colorPreset != L"crimson" &&
        g_settings.cyberpunk.colorPreset != L"violet") {
        g_settings.cyberpunk.colorPreset = L"default";
    }
    g_settings.cyberpunk.showHeaderBar = Wh_GetIntSetting(L"cyberpunkSettings.showHeaderBar") != 0;
    g_settings.cyberpunk.chassisOpacity = std::clamp(Wh_GetIntSetting(L"cyberpunkSettings.chassisOpacity"), 0, 255);

    // 6. ANSI Shadow (Terminal ASCII) settings group
    g_settings.ansi.colorPreset = ReadStringSetting(L"ansiSettings.colorPreset", L"amber");
    if (g_settings.ansi.colorPreset != L"amber" &&
        g_settings.ansi.colorPreset != L"green" &&
        g_settings.ansi.colorPreset != L"cyan" &&
        g_settings.ansi.colorPreset != L"white") {
        g_settings.ansi.colorPreset = L"amber";
    }
    g_settings.ansi.showPromptBar = Wh_GetIntSetting(L"ansiSettings.showPromptBar") != 0;
    g_settings.ansi.showGlow = Wh_GetIntSetting(L"ansiSettings.showGlow") != 0;
    g_settings.ansi.cardOpacity = std::clamp(Wh_GetIntSetting(L"ansiSettings.cardOpacity"), 0, 255);

    UpdateTickCadenceFromSettings();

    Wh_Log(L"Settings loaded: style=%s, fmt=%s, dateFmt=%s, showSec=%d, opacity=%d, font=%d (raw=%d), offset=(%d,%d), align=%s (raw=%s), hideWidgets=%d, showBattery=%d",
           g_settings.clockStyle.c_str(), g_settings.timeFormat.c_str(), g_settings.dateFormat.c_str(),
           g_settings.showSeconds, g_settings.glassOpacity, g_settings.clockFontSize, g_settings.rawClockFontSize,
           g_settings.horizontalOffset, g_settings.verticalOffset, g_settings.clockAlignment.c_str(),
           g_settings.rawClockAlignment.c_str(), g_settings.hideDefaultWidgets, g_settings.showBatteryStatus);
}

// Forward declarations for UI-thread cleanup helpers
struct UnifiedGlassHost;
void DetachUnifiedGlassHost(UnifiedGlassHost& gh);

// Cached post-Outline / post-Offset vector glyph contours (0..9 and ':')
struct CachedSeg {
    uint8_t type = 0; // 0 = Line, 1 = QuadBezier, 2 = CubicBezier
    float x1 = 0.0f, y1 = 0.0f;
    float x2 = 0.0f, y2 = 0.0f;
    float x3 = 0.0f, y3 = 0.0f;
};

struct CachedFigure {
    float startX = 0.0f, startY = 0.0f;
    bool isFilled = true;
    bool isClosed = true;
    std::vector<CachedSeg> segs;
};

struct CachedGlyphOutline {
    bool valid = false;
    bool windingNonzero = true;
    double glyphAdvDip = 0.0;
    std::vector<CachedFigure> figures;
};

// Reusable clipped glass layer (Backdrop + Inner Caustic Bevel)
struct GlassClipLayer {
    wuc::ContainerVisual clipContainer{ nullptr };
    wuc::SpriteVisual backdropVisual{ nullptr };
    wuc::ShapeVisual bevelVisual{ nullptr };
    wuc::CompositionSpriteShape bevelShape{ nullptr };
};

// Unified GPU Liquid Glass Visual Host (Cutout DropShadow + 100% Vector-Clipped Backdrop + Inner Caustic Bevel)
struct UnifiedGlassHost {
    wuxc::Grid host{ nullptr };
    wuc::Compositor compositor{ nullptr };
    wuc::ContainerVisual rootVisual{ nullptr };

    // Cutout shadow layer (never sampled inside glass digits!)
    wuc::SpriteVisual shadowVisual{ nullptr };
    wuc::DropShadow dropShadow{ nullptr };
    wuc::ShapeVisual shadowMaskShapeVisual{ nullptr };
    wuc::CompositionSpriteShape shadowMaskShape{ nullptr };
    wuc::CompositionVisualSurface shadowMaskSurface{ nullptr };
    wuc::CompositionSurfaceBrush shadowMaskBrush{ nullptr };

    // Primary clipped glass layer (or Hour row for Vertical Clocks)
    GlassClipLayer primaryLayer{};

    // Optional secondary clipped glass layer (Minute row for Vertical Clocks with independent opacity)
    GlassClipLayer secondaryLayer{};

    int glassLevel = 0;
    bool showShadow = false;
    float shadowBlur = 18.0f;
};

// Frosted Glass Backdrop Host for Rounded Capsules (Date / Battery)
struct CapsuleGlassHost {
    wuxc::Grid host{ nullptr };
    wuc::CompositionRoundedRectangleGeometry clipGeom{ nullptr };
    wuc::SpriteVisual visual{ nullptr };
    winrt::event_token sizeChangedToken{};
};

struct GlassDigitSlot {
    wuxs::Path mainPath{ nullptr };
    wuxs::Path shadowPath{ nullptr };
    double slotX = 0.0;
    double slotW = 0.0;
    wchar_t lastChar = 0;
    bool visible = true;
};

// DirectWrite Vector Glyph Context (shared by Minimalist Sonoma and Vertical Clocks Liquid Glass)
struct DWriteFontContext {
    winrt::com_ptr<IDWriteFontFace> fontFace;
    double emSize = 100.0;
    double designUnitsPerEm = 2048.0;
    double capHeightDip = 72.0;
    double padX = 12.0;
    double padY = 12.0;
    double slotH = 100.0;
    double baselineY = 84.0;
    double tabularAdvanceDip = 60.0;
    double colonAdvanceDip = 24.0;
    double extraCharSpacingDip = 0.0;
    bool valid = false;
    std::array<CachedGlyphOutline, 11> glyphCache{};
};

// Cached custom vector glyphs for macOS Liquid Glass styles (Stencil / Rails / Tall)
struct VectorGlyphCache {
    std::wstring style;
    bool showSec = false;
    double scaleX = 0.0;
    double scaleY = 0.0;
    double offsetX = 0.0;
    double offsetY = 0.0;
    std::array<CachedGlyphOutline, 11> glyphCache{};
};

// Pixel Clock State
struct PixelDigitGrid {
    std::vector<wuxs::Shape> dots; // 77 dots per digit (7 cols x 11 rows)
    int lastVal = -1; // Cached last rendered digit to avoid redundant updates
};

// Per-style UI reference containers (all instances are [[clang::no_destroy]]
// and explicitly reset on the lock screen UI thread via ResetClockElementReferences()).
struct FlipClockRefs {
    wuxc::TextBlock hour{ nullptr };
    wuxc::TextBlock hourBot{ nullptr };
    wuxc::TextBlock min{ nullptr };
    wuxc::TextBlock minBot{ nullptr };
    wuxc::TextBlock sec{ nullptr };
    wuxc::TextBlock secBot{ nullptr };

    void Reset() {
        hour = nullptr;
        hourBot = nullptr;
        min = nullptr;
        minBot = nullptr;
        sec = nullptr;
        secBot = nullptr;
    }
};

struct MinimalistClockRefs {
    wuxc::TextBlock timeText{ nullptr };
    wuxc::TextBlock shadowText{ nullptr };
    wuxc::TextBlock dateText{ nullptr };
    wuxc::TextBlock dateShadow{ nullptr };
    wuxc::TextBlock amPmShadow{ nullptr };
    wuxc::TextBlock dualHour{ nullptr };
    wuxc::TextBlock dualHourShadow{ nullptr };
    wuxc::TextBlock dualMin{ nullptr };
    wuxc::TextBlock dualMinShadow{ nullptr };
    wuxc::TextBlock dualSec{ nullptr };
    wuxc::TextBlock dualSecShadow{ nullptr };
    wuxc::TextBlock dualDay{ nullptr };
    wuxc::TextBlock dualDayShadow{ nullptr };
    std::optional<DWriteFontContext> dwriteCtx;
    std::optional<DWriteFontContext> minDwriteCtx;
    std::optional<std::vector<GlassDigitSlot>> digitSlots;
    std::optional<UnifiedGlassHost> glassHost;
    wuxc::Grid clockLayerGrid{ nullptr };
    wuxc::Canvas digitsCanvas{ nullptr };
    double outlineMinStrokeWidth = 0.0;
    double outlineSecStrokeWidth = 0.0;
    std::array<CachedGlyphOutline, 11> outlineMinCache{};
    std::array<CachedGlyphOutline, 11> outlineSecCache{};

    void Reset() {
        timeText = nullptr;
        shadowText = nullptr;
        dateText = nullptr;
        dateShadow = nullptr;
        amPmShadow = nullptr;
        dualHour = nullptr;
        dualHourShadow = nullptr;
        dualMin = nullptr;
        dualMinShadow = nullptr;
        dualSec = nullptr;
        dualSecShadow = nullptr;
        dualDay = nullptr;
        dualDayShadow = nullptr;
        if (glassHost) {
            DetachUnifiedGlassHost(*glassHost);
            glassHost.reset();
        }
        clockLayerGrid = nullptr;
        digitsCanvas = nullptr;
        if (digitSlots) {
            for (auto& slot : *digitSlots) {
                slot.mainPath = nullptr;
                slot.shadowPath = nullptr;
            }
            digitSlots.reset();
        }
        dwriteCtx.reset();
        minDwriteCtx.reset();
        outlineMinStrokeWidth = 0.0;
        outlineSecStrokeWidth = 0.0;
        outlineMinCache = {};
        outlineSecCache = {};
    }
};

struct MacosVectorClockRefs {
    std::optional<std::vector<GlassDigitSlot>> slots;
    std::optional<UnifiedGlassHost> glassHost;
    wuxc::Grid clockLayerGrid{ nullptr };
    wuxc::Canvas digitsCanvas{ nullptr };
    std::optional<VectorGlyphCache> glyphCache;
    wuxc::TextBlock dateText{ nullptr };
    wuxc::TextBlock dateShadow{ nullptr };
    wuxc::TextBlock amPmShadow{ nullptr };

    void Reset() {
        dateText = nullptr;
        dateShadow = nullptr;
        amPmShadow = nullptr;
        if (glassHost) {
            DetachUnifiedGlassHost(*glassHost);
            glassHost.reset();
        }
        clockLayerGrid = nullptr;
        digitsCanvas = nullptr;
        glyphCache.reset();
        if (slots) {
            for (auto& slot : *slots) {
                slot.mainPath = nullptr;
                slot.shadowPath = nullptr;
            }
            slots.reset();
        }
    }
};

struct VerticalClockRefs {
    wuxc::TextBlock hourText{ nullptr };
    wuxc::TextBlock hourShadow{ nullptr };
    wuxc::TextBlock minText{ nullptr };
    wuxc::TextBlock minShadow{ nullptr };
    std::optional<DWriteFontContext> hourDwriteCtx;
    std::optional<DWriteFontContext> minDwriteCtx;
    wuxs::Path hourPath{ nullptr };
    wuxs::Path minPath{ nullptr };
    std::optional<UnifiedGlassHost> glassHost;
    winrt::com_ptr<ID2D1Geometry> cachedHourD2D{ nullptr };
    winrt::com_ptr<ID2D1Geometry> cachedMinD2D{ nullptr };
    double glassRowW = 0.0;
    double glassTotalH = 0.0;
    double glassMinY = 0.0;
    int glassAlign = 0; // 0 = center, -1 = left, 1 = right

    void Reset() {
        hourText = nullptr;
        hourShadow = nullptr;
        minText = nullptr;
        minShadow = nullptr;
        if (glassHost) {
            DetachUnifiedGlassHost(*glassHost);
            glassHost.reset();
        }
        cachedHourD2D = nullptr;
        cachedMinD2D = nullptr;
        hourPath = nullptr;
        minPath = nullptr;
        hourDwriteCtx.reset();
        minDwriteCtx.reset();
        glassRowW = 0.0;
        glassTotalH = 0.0;
        glassMinY = 0.0;
        glassAlign = 0;
    }
};

struct PixelClockRefs {
    std::optional<std::array<PixelDigitGrid, 6>> digits; // H1, H2, M1, M2, S1, S2
    wuxm::SolidColorBrush brushActiveDot{ nullptr };
    wuxm::SolidColorBrush brushInactiveDot{ nullptr };

    void Reset() {
        digits.reset();
        brushActiveDot = nullptr;
        brushInactiveDot = nullptr;
    }
};

struct BatteryRefs {
    wuxc::TextBlock iconText{ nullptr };
    wuxc::TextBlock statusText{ nullptr };
    wuxm::SolidColorBrush normalIconBrush{ nullptr };
    wuxm::SolidColorBrush chargingIconBrush{ nullptr };

    void Reset() {
        iconText = nullptr;
        statusText = nullptr;
        normalIconBrush = nullptr;
        chargingIconBrush = nullptr;
    }
};

struct CyberpunkClockRefs {
    wuxc::TextBlock slash1{ nullptr };
    wuxc::TextBlock slash2{ nullptr };
    wuxc::TextBlock liveLabel{ nullptr };

    void Reset() {
        slash1 = nullptr;
        slash2 = nullptr;
        liveLabel = nullptr;
    }
};

struct AnsiClockRefs {
    wuxc::TextBlock artText{ nullptr };
    wuxc::TextBlock shadowText{ nullptr };
    wuxc::TextBlock cursorText{ nullptr };
    wuxc::Grid shadowHost{ nullptr };
    wuxm::SolidColorBrush primaryBrush{ nullptr };
    wuxm::SolidColorBrush shadowBrush{ nullptr };

    void Reset() {
        if (shadowHost) {
            try {
                wuxh::ElementCompositionPreview::SetElementChildVisual(shadowHost, nullptr);
            } catch (...) {}
            shadowHost = nullptr;
        }
        artText = nullptr;
        shadowText = nullptr;
        cursorText = nullptr;
        primaryBrush = nullptr;
        shadowBrush = nullptr;
    }
};

struct SharedGlassCache {
    wuc::Compositor glassCompositor{ nullptr };
    wuc::CompositionBrush glassBackdropBrush{ nullptr };
    int glassLevel = -1;
    wuc::Compositor capsuleCompositor{ nullptr };
    wuc::CompositionBrush capsuleBackdropBrush{ nullptr };
    std::optional<std::vector<CapsuleGlassHost>> capsuleHosts;

    void Reset() {
        if (capsuleHosts) {
            for (auto& entry : *capsuleHosts) {
                if (entry.host) {
                    try {
                        if (entry.sizeChangedToken.value != 0) {
                            entry.host.SizeChanged(entry.sizeChangedToken);
                        }
                        wuxh::ElementCompositionPreview::SetElementChildVisual(entry.host, nullptr);
                    } catch (...) {}
                    entry.host = nullptr;
                }
                if (entry.visual) {
                    try {
                        entry.visual.Brush(nullptr);
                        entry.visual.Clip(nullptr);
                    } catch (...) {}
                    entry.visual = nullptr;
                }
                entry.clipGeom = nullptr;
            }
            capsuleHosts.reset();
        }
        glassBackdropBrush = nullptr;
        glassCompositor = nullptr;
        glassLevel = -1;
        capsuleBackdropBrush = nullptr;
        capsuleCompositor = nullptr;
    }
};

// Shared DirectWrite & Direct2D multi-threaded factories (released in TeardownOnUiThread)
[[clang::no_destroy]] winrt::com_ptr<IDWriteFactory> g_sharedDWriteFactory{ nullptr };
[[clang::no_destroy]] winrt::com_ptr<ID2D1Factory> g_sharedD2D1Factory{ nullptr };

// Strong XAML references. These belong to the lock screen UI thread and must
// never be released by CRT static destructors at process exit. They are marked
// no_destroy and released manually from the UI thread in TeardownOnUiThread().
[[clang::no_destroy]] wuxc::Grid g_lockRootGrid{ nullptr };
[[clang::no_destroy]] wux::UIElement g_activeClockElement{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_ampmTextBlock{ nullptr };
[[clang::no_destroy]] wuxc::TextBlock g_dateTextBlock{ nullptr };

[[clang::no_destroy]] FlipClockRefs g_flipRefs;
[[clang::no_destroy]] MinimalistClockRefs g_minimalistRefs;
[[clang::no_destroy]] MacosVectorClockRefs g_macosVectorRefs;
[[clang::no_destroy]] VerticalClockRefs g_verticalRefs;
[[clang::no_destroy]] PixelClockRefs g_pixelRefs;
[[clang::no_destroy]] BatteryRefs g_batteryRefs;
[[clang::no_destroy]] CyberpunkClockRefs g_cyberpunkRefs;
[[clang::no_destroy]] AnsiClockRefs g_ansiRefs;
[[clang::no_destroy]] SharedGlassCache g_sharedGlass;

// Elements whose Visibility this mod changed. The original local value is kept
// so it can be restored without overwriting Windows' own bindings/state.
struct TrackedElement {
    wux::FrameworkElement element{ nullptr };
    winrt::Windows::Foundation::IInspectable originalValue{ nullptr };
    bool hadLocalValue = false;
};

struct TrackedPropertyValue {
    wux::DependencyProperty property{ nullptr };
    winrt::Windows::Foundation::IInspectable originalValue{ nullptr };
    bool hadLocalValue = false;
};

struct ModifiedDefaultElement {
    wux::FrameworkElement element{ nullptr };
    std::wstring name;
    double originalFontSize = 0.0;
    wuxm::CompositeTransform appliedTransform{ nullptr };
    std::vector<TrackedPropertyValue> savedProperties;
};

// no_destroy: releasing these vectors in a CRT destructor at process exit would
// release XAML objects off the UI thread. Wrapped in std::optional and reset on
// the UI thread so their buffers are guaranteed to be freed.
[[clang::no_destroy]] std::optional<std::vector<TrackedElement>> g_hiddenClockElements;
[[clang::no_destroy]] std::optional<std::vector<TrackedElement>> g_hiddenWidgetElements;
[[clang::no_destroy]] std::optional<std::vector<ModifiedDefaultElement>> g_modifiedDefaultClockElements;

// Dirty-checking time cache for high-efficiency rendering (eliminates redundant DirectWrite invalidations)
struct TimeCache {
    int lastDisplayHour = -1;
    int lastMinute = -1;
    int lastSecond = -1;
    int lastDay = -1;
    int lastMonth = -1;
    int lastYear = -1;
    int lastIsPM = -1;
    int lastBatteryPct = -1;
    bool lastIsCharging = false;

    void Invalidate() {
        lastDisplayHour = -1;
        lastMinute = -1;
        lastSecond = -1;
        lastDay = -1;
        lastMonth = -1;
        lastYear = -1;
        lastIsPM = -1;
        lastBatteryPct = -1;
        lastIsCharging = false;
    }
} g_timeCache;

// 7x11 Dot Matrix Font Table for Digits 0 to 9 with 2-Dot Stroke Thickness
// Each digit consists of 11 rows; each row uses the lower 7 bits (bit 6 = col 0, bit 0 = col 6).
static const uint8_t FONT_7x11[10][11] = {
    // 0
    { 0b0111110,
      0b1111111,
      0b1100011,
      0b1100011,
      0b1100011,
      0b1100011,
      0b1100011,
      0b1100011,
      0b1100011,
      0b1111111,
      0b0111110 },
    // 1
    { 0b0011100,
      0b0111100,
      0b0001100,
      0b0001100,
      0b0001100,
      0b0001100,
      0b0001100,
      0b0001100,
      0b0001100,
      0b0111110,
      0b0111110 },
    // 2
    { 0b0111110,
      0b1111111,
      0b0000011,
      0b0000011,
      0b0000011,
      0b0111111,
      0b1111110,
      0b1100000,
      0b1100000,
      0b1111111,
      0b1111111 },
    // 3
    { 0b0111110,
      0b1111111,
      0b0000011,
      0b0000011,
      0b0000011,
      0b0011110,
      0b0000011,
      0b0000011,
      0b0000011,
      0b1111111,
      0b0111110 },
    // 4
    { 0b1100011,
      0b1100011,
      0b1100011,
      0b1100011,
      0b1100011,
      0b1111111,
      0b1111111,
      0b0000011,
      0b0000011,
      0b0000011,
      0b0000011 },
    // 5
    { 0b1111111,
      0b1111111,
      0b1100000,
      0b1100000,
      0b1111110,
      0b0111111,
      0b0000011,
      0b0000011,
      0b0000011,
      0b1111111,
      0b0111110 },
    // 6
    { 0b0111110,
      0b1111111,
      0b1100000,
      0b1100000,
      0b1111110,
      0b1111111,
      0b1100011,
      0b1100011,
      0b1100011,
      0b1111111,
      0b0111110 },
    // 7
    { 0b1111111,
      0b1111111,
      0b0000011,
      0b0000011,
      0b0000110,
      0b0001100,
      0b0011000,
      0b0011000,
      0b0110000,
      0b0110000,
      0b0110000 },
    // 8
    { 0b0111110,
      0b1111111,
      0b1100011,
      0b1100011,
      0b1100011,
      0b0111110,
      0b1100011,
      0b1100011,
      0b1100011,
      0b1111111,
      0b0111110 },
    // 9
    { 0b0111110,
      0b1111111,
      0b1100011,
      0b1100011,
      0b1100011,
      0b1111111,
      0b0111111,
      0b0000011,
      0b0000011,
      0b1111111,
      0b0111110 }
};

// Win32 Battery Status Helper
struct BatteryInfo {
    bool hasBattery = false;
    bool isCharging = false;
    int percentage = -1;
};

BatteryInfo GetCurrentBatteryInfo() {
    BatteryInfo info;
    SYSTEM_POWER_STATUS sps;
    if (GetSystemPowerStatus(&sps)) {
        // BatteryFlag 128 means "no system battery"; the unknown value (255)
        // also has that bit set. BatteryFlag 8 means "charging".
        if ((sps.BatteryFlag & 128) == 0 && sps.BatteryLifePercent <= 100) {
            info.hasBattery = true;
            info.percentage = (int)sps.BatteryLifePercent;
            info.isCharging = (sps.BatteryFlag & 8) != 0;
        }
    }
    return info;
}

void AttachFrostedCapsuleBackdrop(wuxc::Grid& hostGrid, float cornerRadius);

// Build Universal Frosted Battery & Power Status Capsule
wux::UIElement CreateBatteryCapsule(wux::HorizontalAlignment hAlign, bool isDarkTheme = false) {
    auto batteryInfo = GetCurrentBatteryInfo();
    if (!batteryInfo.hasBattery) {
        return nullptr; // Desktop PC without battery: do not render
    }

    double marginLeft = (hAlign == wux::HorizontalAlignment::Left) ? 6.0 : 0.0;
    double marginRight = (hAlign == wux::HorizontalAlignment::Right) ? 6.0 : 0.0;

    wuxc::Grid wrapper;
    wrapper.HorizontalAlignment(hAlign);
    wrapper.Margin(wux::Thickness{ marginLeft, 12.0, marginRight, 0.0 });
    wrapper.IsHitTestVisible(false);

    if (!isDarkTheme) {
        wuxc::Grid blurHost;
        blurHost.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
        blurHost.VerticalAlignment(wux::VerticalAlignment::Stretch);
        wrapper.Children().Append(blurHost);
        AttachFrostedCapsuleBackdrop(blurHost, 10.0f);
    }

    wuxc::Border capsule;
    capsule.Name(L"WindhawkBatteryCapsule");
    if (isDarkTheme) {
        capsule.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(210, 14, 14, 14)));
        capsule.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(40, 255, 255, 255)));
    } else {
        capsule.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(28, 255, 255, 255)));
        capsule.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(68, 255, 255, 255)));
    }
    capsule.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });
    capsule.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(10.0));
    capsule.Padding(wux::Thickness{ 12.0, 4.0, 14.0, 4.0 });
    capsule.IsHitTestVisible(false);

    wuxc::StackPanel panel;
    panel.Orientation(wuxc::Orientation::Horizontal);
    panel.VerticalAlignment(wux::VerticalAlignment::Center);

    auto chargingBrush = wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(255, 252, 238, 10)); // Gold / Yellow
    auto normalBrush = wuxm::SolidColorBrush(wu::Colors::White());

    wuxc::TextBlock iconText;
    iconText.Name(L"WindhawkBatteryIconText");
    iconText.Text(batteryInfo.isCharging ? L"⚡ " : L"🔋 ");
    iconText.FontSize(12.5);
    iconText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Display"));
    iconText.Foreground(batteryInfo.isCharging ? chargingBrush : normalBrush);
    iconText.VerticalAlignment(wux::VerticalAlignment::Center);
    panel.Children().Append(iconText);

    wuxc::TextBlock statusText;
    statusText.Name(L"WindhawkBatteryStatusText");
    WCHAR buf[32];
    swprintf_s(buf, L"%d%%", batteryInfo.percentage);
    statusText.Text(buf);
    statusText.FontSize(12.5);
    statusText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Text"));
    statusText.FontWeight(winrt::Windows::UI::Text::FontWeights::Medium());
    statusText.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(235, 255, 255, 255)));
    statusText.VerticalAlignment(wux::VerticalAlignment::Center);
    panel.Children().Append(statusText);

    capsule.Child(panel);
    wrapper.Children().Append(capsule);
    g_batteryRefs.iconText = iconText;
    g_batteryRefs.statusText = statusText;
    g_batteryRefs.normalIconBrush = normalBrush;
    g_batteryRefs.chargingIconBrush = chargingBrush;
    g_timeCache.lastBatteryPct = batteryInfo.percentage;
    g_timeCache.lastIsCharging = batteryInfo.isCharging;
    return wrapper;
}

// 3x3 grid alignment axis helpers
bool IsAlignmentLeft(const std::wstring& align) {
    return align == L"topLeft" || align == L"left" || align == L"bottomLeft";
}

bool IsAlignmentRight(const std::wstring& align) {
    return align == L"topRight" || align == L"right" || align == L"bottomRight";
}

bool IsAlignmentTop(const std::wstring& align) {
    return align == L"topLeft" || align == L"topCenter" || align == L"topRight";
}

bool IsAlignmentBottom(const std::wstring& align) {
    return align == L"bottomLeft" || align == L"bottomCenter" || align == L"bottomRight";
}

// Helper to apply root horizontal and vertical alignments across the full 3x3 screen grid
void ApplyAlignmentAndMargin(wuxc::Grid& rootContainer) {
    bool isLeft = IsAlignmentLeft(g_settings.clockAlignment);
    bool isRight = IsAlignmentRight(g_settings.clockAlignment);
    bool isTop = IsAlignmentTop(g_settings.clockAlignment);
    bool isBottom = IsAlignmentBottom(g_settings.clockAlignment);

    rootContainer.HorizontalAlignment(
        isLeft ? wux::HorizontalAlignment::Left
               : (isRight ? wux::HorizontalAlignment::Right : wux::HorizontalAlignment::Center));
    rootContainer.VerticalAlignment(
        isTop ? wux::VerticalAlignment::Top
              : (isBottom ? wux::VerticalAlignment::Bottom : wux::VerticalAlignment::Center));

    double hOff = (double)g_settings.horizontalOffset;
    double vOff = (double)g_settings.verticalOffset;
    // Apply offset symmetrically (+off / -off) on both edges so availableSize
    // never shrinks and large offsets never clip the clock on any alignment.
    double marginLeft   = (isLeft   ? 80.0 : 0.0) + hOff;
    double marginRight  = (isRight  ? 80.0 : 0.0) - hOff;
    double marginTop    = (isTop    ? 96.0 : 0.0) + vOff;
    double marginBottom = (isBottom ? 80.0 : 0.0) - vOff;

    rootContainer.Margin(wux::Thickness{ marginLeft, marginTop, marginRight, marginBottom });
}

// ANSI Shadow 6-row box-drawing glyph table for digits '0'..'9' (index 0..9) and ':' (index 10)
static const wchar_t* const ANSI_SHADOW_GLYPHS[11][6] = {
    // 0
    { L" ██████╗ ",
      L"██╔═████╗",
      L"██║██╔██║",
      L"████╔╝██║",
      L"╚██████╔╝",
      L" ╚═════╝ " },
    // 1
    { L" ██╗",
      L"███║",
      L"╚██║",
      L" ██║",
      L" ██║",
      L" ╚═╝" },
    // 2
    { L"██████╗ ",
      L"╚════██╗",
      L" █████╔╝",
      L"██╔═══╝ ",
      L"███████╗",
      L"╚══════╝" },
    // 3
    { L"██████╗ ",
      L"╚════██╗",
      L" █████╔╝",
      L" ╚═══██╗",
      L"██████╔╝",
      L"╚═════╝ " },
    // 4
    { L"██╗  ██╗",
      L"██║  ██║",
      L"███████║",
      L"╚════██║",
      L"     ██║",
      L"     ╚═╝" },
    // 5
    { L"███████╗",
      L"██╔════╝",
      L"███████╗",
      L"╚════██║",
      L"███████║",
      L"╚══════╝" },
    // 6
    { L" ██████╗ ",
      L"██╔════╝ ",
      L"███████╗ ",
      L"██╔═══██╗",
      L"╚██████╔╝",
      L" ╚═════╝ " },
    // 7
    { L"███████╗",
      L"╚════██║",
      L"    ██╔╝",
      L"   ██╔╝ ",
      L"   ██║  ",
      L"   ╚═╝  " },
    // 8
    { L" █████╗ ",
      L"██╔══██╗",
      L"╚█████╔╝",
      L"██╔══██╗",
      L"╚█████╔╝",
      L" ╚════╝ " },
    // 9
    { L" █████╗ ",
      L"██╔══██╗",
      L"╚██████║",
      L" ╚═══██║",
      L" █████╔╝",
      L" ╚════╝ " },
    // :
    { L"   ",
      L"██╗",
      L"╚═╝",
      L"██╗",
      L"╚═╝",
      L"   " }
};

inline std::wstring BuildAnsiShadowBanner(const std::wstring& timeStr) {
    std::wstring result;
    result.reserve(320);
    for (int row = 0; row < 6; row++) {
        if (row > 0) result += L"\n";
        bool firstGlyph = true;
        for (wchar_t ch : timeStr) {
            int idx = -1;
            if (ch >= L'0' && ch <= L'9') idx = ch - L'0';
            else if (ch == L':') idx = 10;
            if (idx < 0) continue;
            if (!firstGlyph) result += L"\u00A0";
            for (const wchar_t* p = ANSI_SHADOW_GLYPHS[idx][row]; *p; ++p) {
                result += (*p == L' ') ? L'\u00A0' : *p;
            }
            firstGlyph = false;
        }
    }
    return result;
}

// Populate ANSI Shadow TextBlock with two-tone Runs: solid blocks (█) use primaryBrush,
// box-drawing shadow strokes (╔ ╗ ║ ╚ ╝ ═) use shadowBrush for crisp 3D depth.
inline void SetAnsiShadowRuns(wuxc::TextBlock& tb, const std::wstring& banner,
                              const wuxm::SolidColorBrush& primaryBrush,
                              const wuxm::SolidColorBrush& shadowBrush) {
    auto inlines = tb.Inlines();
    inlines.Clear();
    if (!primaryBrush || !shadowBrush) {
        tb.Text(banner);
        return;
    }

    auto isPrimaryChar = [](wchar_t ch) {
        return ch == L'█' || ch == L' ' || ch == L'\u00A0' || ch == L'\n';
    };

    size_t i = 0;
    const size_t n = banner.size();
    while (i < n) {
        bool primary = isPrimaryChar(banner[i]);
        size_t start = i;
        while (i < n && isPrimaryChar(banner[i]) == primary) {
            i++;
        }
        wuxd::Run run;
        run.Text(banner.substr(start, i - start));
        run.Foreground(primary ? primaryBrush : shadowBrush);
        inlines.Append(run);
    }
}

// Update single pixel digit dots (7x11 matrix) with XOR diffing so only changed dots are touched
void SetPixelDigitValue(PixelDigitGrid& digitRef, int val) {
    if (val < 0 || val > 9 || digitRef.dots.size() != 77 ||
        !g_pixelRefs.brushActiveDot || !g_pixelRefs.brushInactiveDot) {
        return;
    }
    if (digitRef.lastVal == val) {
        return; // Value unchanged; skip all 77 dot updates
    }
    int prevVal = digitRef.lastVal;
    digitRef.lastVal = val;

    const uint8_t* newRows = FONT_7x11[val];
    const uint8_t* oldRows = (prevVal >= 0 && prevVal <= 9) ? FONT_7x11[prevVal] : nullptr;
    for (int r = 0; r < 11; r++) {
        uint8_t newBits = newRows[r];
        uint8_t diffBits = oldRows ? static_cast<uint8_t>(newBits ^ oldRows[r]) : static_cast<uint8_t>(0x7Fu);
        if (diffBits == 0) {
            continue;
        }
        for (int c = 0; c < 7; c++) {
            uint8_t mask = static_cast<uint8_t>(1u << (6 - c));
            if ((diffBits & mask) == 0) {
                continue;
            }
            bool active = (newBits & mask) != 0;
            digitRef.dots[r * 7 + c].Fill(active ? g_pixelRefs.brushActiveDot : g_pixelRefs.brushInactiveDot);
        }
    }
}

void UpdateMacOSVectorClock(int displayHour, int minute, int second, bool is12h);
void UpdateMacosGlassClock(int displayHour, int minute, int second, bool is12h);
void UpdateVerticalVectorClock(int displayHour, int minute, bool hourChanged, bool minuteChanged);

// Preserves natural locale word order (e.g. "31 Ekim Cumartesi", "Saturday, October 31", "10月31日 星期六")
// by taking system long date and removing the redundant 4-digit year.
std::wstring FormatStripYearLongDate(const SYSTEMTIME& st) {
    WCHAR rawDate[128] = {0};
    if (GetDateFormatW(LOCALE_USER_DEFAULT, DATE_LONGDATE, &st, nullptr, rawDate, ARRAYSIZE(rawDate)) <= 0) {
        return L"";
    }
    WCHAR yearStr[16];
    swprintf_s(yearStr, L"%d", st.wYear);
    std::wstring s(rawDate);
    size_t pos = s.find(yearStr);
    if (pos != std::wstring::npos) {
        auto isSpaceChar = [](wchar_t ch) { return ch == L' ' || ch == L'\u00A0'; };
        size_t eraseStart = pos;
        size_t eraseCount = wcslen(yearStr);

        // Trailing year suffixes across locales (CJK, Hungarian/Slavic dot, Russian/Ukrainian, Latvian/Lithuanian)
        if (eraseStart + eraseCount < s.size()) {
            wchar_t nextCh = s[eraseStart + eraseCount];
            if (nextCh == L'年' || nextCh == L'년' || nextCh == L'.') {
                eraseCount++;
            }
        }
        auto matchTrailingWord = [&](const wchar_t* suffix) {
            size_t len = wcslen(suffix);
            if (eraseStart + eraseCount + len <= s.size() &&
                isSpaceChar(s[eraseStart + eraseCount]) &&
                s.compare(eraseStart + eraseCount + 1, len - 1, suffix + 1) == 0) {
                eraseCount += len;
                return true;
            }
            return false;
        };
        if (!matchTrailingWord(L" г.") && !matchTrailingWord(L" р.") &&
            !matchTrailingWord(L" gada") && !matchTrailingWord(L" m.")) {
            // No extra trailing year word
        }

        // Leading year prepositions/markers (Spanish/Portuguese " de ", Vietnamese "năm ")
        auto matchLeadingWord = [&](const wchar_t* prefix) {
            size_t len = wcslen(prefix);
            if (eraseStart >= len &&
                isSpaceChar(s[eraseStart - 1]) &&
                s.compare(eraseStart - len, len - 1, prefix, len - 1) == 0 &&
                (eraseStart == len || isSpaceChar(s[eraseStart - len - 1]))) {
                eraseStart -= len;
                eraseCount += len;
                return true;
            }
            return false;
        };
        matchLeadingWord(L"de ");
        matchLeadingWord(L"năm ");

        if (eraseStart >= 2 && s[eraseStart - 2] == L',' && isSpaceChar(s[eraseStart - 1])) {
            eraseStart -= 2;
            eraseCount += 2;
        } else if (eraseStart >= 1 && isSpaceChar(s[eraseStart - 1])) {
            eraseStart -= 1;
            eraseCount += 1;
        } else if (eraseStart + eraseCount < s.size() && isSpaceChar(s[eraseStart + eraseCount])) {
            eraseCount += 1;
        }
        s.erase(eraseStart, eraseCount);
        while (!s.empty() && (isSpaceChar(s.front()) || s.front() == L',')) s.erase(s.begin());
        while (!s.empty() && (isSpaceChar(s.back()) || s.back() == L',')) s.pop_back();
    }
    return s;
}

// Formats the date according to g_settings.dateFormat (preset or custom GetDateFormatW pattern),
// falling back cleanly to the theme default or Windows system long date.
std::wstring FormatDateForDisplay(const SYSTEMTIME& st, const wchar_t* themeDefaultPattern, bool themeDefaultStripYear) {
    WCHAR dateBuf[128] = {0};
    const std::wstring& fmt = g_settings.dateFormat;

    if (fmt.empty() || fmt == L"auto") {
        if (themeDefaultPattern != nullptr) {
            if (GetDateFormatW(LOCALE_USER_DEFAULT, 0, &st, themeDefaultPattern, dateBuf, ARRAYSIZE(dateBuf)) > 0) {
                return dateBuf;
            }
        } else if (themeDefaultStripYear) {
            std::wstring stripped = FormatStripYearLongDate(st);
            if (!stripped.empty()) return stripped;
        }
    } else if (fmt == L"usShort") {
        if (GetDateFormatW(LOCALE_USER_DEFAULT, 0, &st, L"dddd, MMM d", dateBuf, ARRAYSIZE(dateBuf)) > 0) return dateBuf;
    } else if (fmt == L"usLong") {
        if (GetDateFormatW(LOCALE_USER_DEFAULT, 0, &st, L"dddd, MMMM d", dateBuf, ARRAYSIZE(dateBuf)) > 0) return dateBuf;
    } else if (fmt == L"euShort") {
        if (GetDateFormatW(LOCALE_USER_DEFAULT, 0, &st, L"dddd, d MMM", dateBuf, ARRAYSIZE(dateBuf)) > 0) return dateBuf;
    } else if (fmt == L"euLong") {
        if (GetDateFormatW(LOCALE_USER_DEFAULT, 0, &st, L"dddd, d MMMM", dateBuf, ARRAYSIZE(dateBuf)) > 0) return dateBuf;
    } else if (fmt == L"compact") {
        if (GetDateFormatW(LOCALE_USER_DEFAULT, 0, &st, L"ddd, MMM d", dateBuf, ARRAYSIZE(dateBuf)) > 0) return dateBuf;
    } else if (fmt == L"systemLongNoYear") {
        std::wstring stripped = FormatStripYearLongDate(st);
        if (!stripped.empty()) return stripped;
    } else if (fmt == L"systemLong") {
        if (GetDateFormatW(LOCALE_USER_DEFAULT, DATE_LONGDATE, &st, nullptr, dateBuf, ARRAYSIZE(dateBuf)) > 0) return dateBuf;
    } else if (fmt == L"systemShort") {
        if (GetDateFormatW(LOCALE_USER_DEFAULT, DATE_SHORTDATE, &st, nullptr, dateBuf, ARRAYSIZE(dateBuf)) > 0) return dateBuf;
    } else {
        // Custom GetDateFormatW pattern entered via Windhawk Advanced raw settings
        if (GetDateFormatW(LOCALE_USER_DEFAULT, 0, &st, fmt.c_str(), dateBuf, ARRAYSIZE(dateBuf)) > 0) return dateBuf;
    }

    if (GetDateFormatW(LOCALE_USER_DEFAULT, DATE_LONGDATE, &st, nullptr, dateBuf, ARRAYSIZE(dateBuf)) > 0) {
        return dateBuf;
    }
    return L"";
}

// Update Time and Date with dirty-checking cache (eliminates 95%+ redundant DirectWrite passes)
void UpdateTimeAndDate() {
    SYSTEMTIME st;
    GetLocalTime(&st);

    bool is12h = (g_settings.timeFormat == L"12h");
    int rawHour = st.wHour;
    int displayHour = rawHour;
    bool isPM = (rawHour >= 12);
    int isPMInt = isPM ? 1 : 0;
    const wchar_t* ampmStr = isPM ? L"PM" : L"AM";
    if (is12h) {
        displayHour = rawHour % 12;
        if (displayHour == 0) displayHour = 12;
    }

    bool hourChanged = (displayHour != g_timeCache.lastDisplayHour);
    bool minuteChanged = (st.wMinute != g_timeCache.lastMinute);
    bool secondChanged = (st.wSecond != g_timeCache.lastSecond);
    bool ampmChanged = (g_timeCache.lastIsPM != isPMInt);
    bool dateChanged = (st.wDay != g_timeCache.lastDay || st.wMonth != g_timeCache.lastMonth || st.wYear != g_timeCache.lastYear);

    if (g_ampmTextBlock && ampmChanged) {
        g_ampmTextBlock.Text(ampmStr);
        if (g_minimalistRefs.amPmShadow) {
            g_minimalistRefs.amPmShadow.Text(ampmStr);
        }
        if (g_macosVectorRefs.amPmShadow) {
            g_macosVectorRefs.amPmShadow.Text(ampmStr);
        }
    }
    // Update the cache even when the current style renders AM/PM inside its
    // main text. Otherwise "ampmChanged" stays true and defeats dirty checking.
    g_timeCache.lastIsPM = isPMInt;

    if (g_settings.clockStyle == L"pixel") {
        if (g_pixelRefs.digits) {
            int h1 = displayHour / 10;
            int h2 = displayHour % 10;
            int m1 = st.wMinute / 10;
            int m2 = st.wMinute % 10;

            SetPixelDigitValue((*g_pixelRefs.digits)[0], h1);
            SetPixelDigitValue((*g_pixelRefs.digits)[1], h2);
            SetPixelDigitValue((*g_pixelRefs.digits)[2], m1);
            SetPixelDigitValue((*g_pixelRefs.digits)[3], m2);

            if (g_settings.showSeconds) {
                int s1 = st.wSecond / 10;
                int s2 = st.wSecond % 10;
                SetPixelDigitValue((*g_pixelRefs.digits)[4], s1);
                SetPixelDigitValue((*g_pixelRefs.digits)[5], s2);
            }
        }
    } else if (g_settings.clockStyle == L"macos") {
        bool isDualWeight = (g_settings.minimalist.variant == L"dualWeightBar");
        bool shouldUpdateTime = isDualWeight
            ? (hourChanged || minuteChanged)
            : (hourChanged || minuteChanged || (g_settings.showSeconds && secondChanged));

        if (g_minimalistRefs.digitSlots && shouldUpdateTime) {
            UpdateMacOSVectorClock(displayHour, st.wMinute, st.wSecond, is12h);
        } else if (isDualWeight && g_minimalistRefs.dualHour && g_minimalistRefs.dualMin) {
            if (hourChanged) {
                WCHAR hBuf[8];
                if (is12h) swprintf_s(hBuf, L"%d", displayHour);
                else swprintf_s(hBuf, L"%02d", displayHour);
                g_minimalistRefs.dualHour.Text(hBuf);
                if (g_minimalistRefs.dualHourShadow) g_minimalistRefs.dualHourShadow.Text(hBuf);
            }
            if (minuteChanged) {
                WCHAR mBuf[8];
                swprintf_s(mBuf, L"%02d", st.wMinute);
                g_minimalistRefs.dualMin.Text(mBuf);
                if (g_minimalistRefs.dualMinShadow) g_minimalistRefs.dualMinShadow.Text(mBuf);
            }
        } else if (g_minimalistRefs.timeText && shouldUpdateTime) {
            WCHAR timeBuf[32];
            if (is12h) {
                if (g_settings.showSeconds) {
                    swprintf_s(timeBuf, L"%d:%02d:%02d", displayHour, st.wMinute, st.wSecond);
                } else {
                    swprintf_s(timeBuf, L"%d:%02d", displayHour, st.wMinute);
                }
            } else {
                if (g_settings.showSeconds) {
                    swprintf_s(timeBuf, L"%02d:%02d:%02d", displayHour, st.wMinute, st.wSecond);
                } else {
                    swprintf_s(timeBuf, L"%02d:%02d", displayHour, st.wMinute);
                }
            }
            g_minimalistRefs.timeText.Text(timeBuf);
            if (g_minimalistRefs.shadowText) {
                g_minimalistRefs.shadowText.Text(timeBuf);
            }
        }

        if (g_minimalistRefs.dualSec && g_settings.showSeconds && secondChanged) {
            WCHAR sBuf[8];
            swprintf_s(sBuf, L":%02d", st.wSecond);
            g_minimalistRefs.dualSec.Text(sBuf);
            if (g_minimalistRefs.dualSecShadow) g_minimalistRefs.dualSecShadow.Text(sBuf);
        }

        if (g_minimalistRefs.dualDay && dateChanged) {
            WCHAR dayBuf[64] = {0};
            if (GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, L"dddd", dayBuf, ARRAYSIZE(dayBuf), nullptr) > 0) {
                WCHAR upperBuf[64] = {0};
                int upperLen = LCMapStringEx(
                    LOCALE_NAME_USER_DEFAULT, LCMAP_UPPERCASE,
                    dayBuf, -1, upperBuf, ARRAYSIZE(upperBuf), nullptr, nullptr, 0);
                std::wstring dayStr = (upperLen > 0) ? std::wstring(upperBuf) : std::wstring(dayBuf);
                g_minimalistRefs.dualDay.Text(dayStr);
                if (g_minimalistRefs.dualDayShadow) g_minimalistRefs.dualDayShadow.Text(dayStr);
            }
        }

        if (g_minimalistRefs.dateText && dateChanged) {
            const wchar_t* defaultPattern = (isDualWeight && g_settings.dateFormat == L"auto")
                ? L"d MMMM"
                : L"dddd, d MMMM";
            std::wstring dateStr = FormatDateForDisplay(st, defaultPattern, false);
            if (!dateStr.empty()) {
                g_minimalistRefs.dateText.Text(dateStr);
                if (g_minimalistRefs.dateShadow) {
                    g_minimalistRefs.dateShadow.Text(dateStr);
                }
            }
        }
    } else if (IsMacosGlassStyle(g_settings.clockStyle)) {
        bool shouldUpdateTime = hourChanged || minuteChanged || (g_settings.showSeconds && secondChanged);
        if (shouldUpdateTime) {
            UpdateMacosGlassClock(displayHour, st.wMinute, st.wSecond, is12h);
        }

        if (g_macosVectorRefs.dateText && dateChanged) {
            std::wstring dateStr = FormatDateForDisplay(st, L"ddd MMM d", false);
            if (!dateStr.empty()) {
                g_macosVectorRefs.dateText.Text(dateStr);
                if (g_macosVectorRefs.dateShadow) {
                    g_macosVectorRefs.dateShadow.Text(dateStr);
                }
            }
        }
    } else if (IsVerticalStyle(g_settings.clockStyle)) {
        if (g_verticalRefs.hourPath || g_verticalRefs.minPath) {
            UpdateVerticalVectorClock(displayHour, st.wMinute, hourChanged, minuteChanged);
        } else {
            if (g_verticalRefs.hourText && hourChanged) {
                WCHAR hourBuf[8];
                swprintf_s(hourBuf, L"%02d", displayHour);
                g_verticalRefs.hourText.Text(hourBuf);
                if (g_verticalRefs.hourShadow) {
                    g_verticalRefs.hourShadow.Text(hourBuf);
                }
            }

            if (g_verticalRefs.minText && minuteChanged) {
                WCHAR minBuf[8];
                swprintf_s(minBuf, L"%02d", st.wMinute);
                g_verticalRefs.minText.Text(minBuf);
                if (g_verticalRefs.minShadow) {
                    g_verticalRefs.minShadow.Text(minBuf);
                }
            }
        }
    } else if (g_settings.clockStyle == L"ansiShadow") {
        if (g_ansiRefs.artText && (hourChanged || minuteChanged)) {
            WCHAR timeBuf[16];
            if (is12h) {
                swprintf_s(timeBuf, L"%d:%02d", displayHour, st.wMinute);
            } else {
                swprintf_s(timeBuf, L"%02d:%02d", displayHour, st.wMinute);
            }
            std::wstring banner = BuildAnsiShadowBanner(timeBuf);
            SetAnsiShadowRuns(g_ansiRefs.artText, banner, g_ansiRefs.primaryBrush, g_ansiRefs.shadowBrush);
            if (g_ansiRefs.shadowText) {
                g_ansiRefs.shadowText.Text(banner);
            }
        }

        if (g_flipRefs.sec && g_settings.showSeconds && secondChanged) {
            WCHAR secBuf[8];
            swprintf_s(secBuf, L":%02d", st.wSecond);
            g_flipRefs.sec.Text(secBuf);
        }

        if (g_ansiRefs.cursorText && secondChanged) {
            g_ansiRefs.cursorText.Opacity((st.wSecond % 2 == 0) ? 0.95 : 0.15);
        }
    } else {
        // Flip Clock, Retro Vintage, Cyberpunk HUD
        if (g_flipRefs.hour && hourChanged) {
            WCHAR hourBuf[8];
            // Text-based 12-hour clocks omit the leading zero consistently.
            if (is12h) {
                swprintf_s(hourBuf, L"%d", displayHour);
            } else {
                swprintf_s(hourBuf, L"%02d", displayHour);
            }
            g_flipRefs.hour.Text(hourBuf);
            if (g_flipRefs.hourBot) {
                g_flipRefs.hourBot.Text(hourBuf);
            }
        }

        if (g_flipRefs.min && minuteChanged) {
            WCHAR minBuf[8];
            swprintf_s(minBuf, L"%02d", st.wMinute);
            g_flipRefs.min.Text(minBuf);
            if (g_flipRefs.minBot) {
                g_flipRefs.minBot.Text(minBuf);
            }
        }

        if (g_flipRefs.sec && g_settings.showSeconds && secondChanged) {
            WCHAR secBuf[8];
            swprintf_s(secBuf, L"%02d", st.wSecond);
            g_flipRefs.sec.Text(secBuf);
            if (g_flipRefs.secBot) {
                g_flipRefs.secBot.Text(secBuf);
            }
        }

        // Cyberpunk HUD Tactical Separator Pulse
        if (g_settings.clockStyle == L"cyberpunk" && secondChanged) {
            bool pulseState = (st.wSecond % 2 == 0);
            if (g_cyberpunkRefs.slash1) {
                g_cyberpunkRefs.slash1.Opacity(pulseState ? 1.0 : 0.35);
            }
            if (g_cyberpunkRefs.slash2) {
                g_cyberpunkRefs.slash2.Opacity(pulseState ? 1.0 : 0.35);
            }
            if (g_cyberpunkRefs.liveLabel) {
                g_cyberpunkRefs.liveLabel.Opacity(pulseState ? 1.0 : 0.55);
            }
        }
    }

    // Update the date cache even when the current style has no date capsule.
    // Otherwise "dateChanged" stays true forever for the Sonoma style, which
    // would format and assign the date on every tick.
    if (dateChanged) {
        g_timeCache.lastDay = st.wDay;
        g_timeCache.lastMonth = st.wMonth;
        g_timeCache.lastYear = st.wYear;
    }

    if (g_dateTextBlock && g_settings.showDateCapsule && dateChanged) {
        std::wstring dateStr = FormatDateForDisplay(st, nullptr, IsVerticalStyle(g_settings.clockStyle));
        if (!dateStr.empty()) {
            g_dateTextBlock.Text(dateStr);
        }
    }

    // Battery percentage and power status update
    if (g_batteryRefs.statusText && g_settings.showBatteryStatus &&
        (hourChanged || minuteChanged || g_timeCache.lastBatteryPct == -1)) {
        auto bInfo = GetCurrentBatteryInfo();
        if (bInfo.hasBattery) {
            if (bInfo.percentage != g_timeCache.lastBatteryPct || bInfo.isCharging != g_timeCache.lastIsCharging) {
                WCHAR bBuf[32];
                if (g_settings.clockStyle == L"cyberpunk") {
                    swprintf_s(bBuf, bInfo.isCharging ? L"PWR: %d%% [CHG]" : L"BAT: %d%%", bInfo.percentage);
                } else {
                    swprintf_s(bBuf, L"%d%%", bInfo.percentage);
                }
                g_batteryRefs.statusText.Text(bBuf);
                if (g_batteryRefs.iconText) {
                    g_batteryRefs.iconText.Text(bInfo.isCharging ? L"⚡ " : L"🔋 ");
                    auto normalBrush = g_batteryRefs.normalIconBrush
                        ? g_batteryRefs.normalIconBrush
                        : wuxm::SolidColorBrush(wu::Colors::White());
                    auto chargingBrush = g_batteryRefs.chargingIconBrush
                        ? g_batteryRefs.chargingIconBrush
                        : wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(255, 252, 238, 10));
                    g_batteryRefs.iconText.Foreground(bInfo.isCharging ? chargingBrush : normalBrush);
                }
                g_timeCache.lastBatteryPct = bInfo.percentage;
                g_timeCache.lastIsCharging = bInfo.isCharging;
            }
        }
    }

    g_timeCache.lastDisplayHour = displayHour;
    g_timeCache.lastMinute = st.wMinute;
    g_timeCache.lastSecond = st.wSecond;
}

// Shared tight-bounds tabular digit TextBlock for Modern & Classic Flip Clock cards.
// Trimming TextLineBounds::Tight aligns the digit midpoint to the exact card center.
wuxc::TextBlock CreateFlipDigitTextBlock(
    const std::wstring& name,
    double fontSize,
    const wuxm::SolidColorBrush& brush)
{
    double verticalPad = fontSize * 0.04;
    wuxc::TextBlock tb;
    tb.Name(name);
    tb.FontSize(fontSize);
    tb.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Display"));
    tb.FontWeight(winrt::Windows::UI::Text::FontWeights::ExtraBold());
    tb.Foreground(brush);
    tb.HorizontalAlignment(wux::HorizontalAlignment::Center);
    tb.VerticalAlignment(wux::VerticalAlignment::Center);
    tb.TextLineBounds(wux::TextLineBounds::Tight);
    tb.Padding(wux::Thickness{ 0.0, verticalPad, 0.0, verticalPad });
    wuxd::Typography::SetNumeralAlignment(tb, wux::FontNumeralAlignment::Tabular);
    return tb;
}

// Build Single Flip Card Element (Two physically split upper/lower flaps with clean scissors-cut gap)
wuxc::Grid CreateFlipCard(double width, double height, double cornerRadius, double fontSize,
                          wuxc::TextBlock& outTopText, wuxc::TextBlock& outBotText,
                          const wchar_t* textName, bool isHourCard = false) {
    wuxc::Grid card;
    card.Width(width);
    card.Height(height);

    double seamGap = g_settings.flip.showSplitSeam ? 4.0 : 0.0;
    double halfHeight = (height - seamGap) / 2.0;
    double innerCutRadius = g_settings.flip.showSplitSeam ? 2.0 : 0.0;
    wu::Color digitColor = g_settings.flip.hasCustomDigitColor
        ? g_settings.flip.digitColor
        : wu::Colors::White();
    auto digitBrush = wuxm::SolidColorBrush(digitColor);
    auto flapBgBrush = wuxm::SolidColorBrush(wu::ColorHelper::FromArgb((uint8_t)g_settings.glassOpacity, 255, 255, 255));
    auto flapBorderBrush = wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(80, 255, 255, 255));

    // --- 1. TOP FLAP (upper half card & digits) ---
    wuxc::Grid topContainer;
    topContainer.Width(width);
    topContainer.Height(height);

    wuxm::RectangleGeometry topClip;
    topClip.Rect(winrt::Windows::Foundation::Rect{ 0.0f, 0.0f, (float)width, (float)halfHeight });
    topContainer.Clip(topClip);

    wuxc::Border topFlap;
    topFlap.Width(width);
    topFlap.Height(halfHeight);
    topFlap.VerticalAlignment(wux::VerticalAlignment::Top);
    topFlap.Background(flapBgBrush);
    topFlap.BorderBrush(flapBorderBrush);
    topFlap.BorderThickness(wux::Thickness{ 1.5, 1.5, 1.5, 0.0 });
    topFlap.CornerRadius(wux::CornerRadiusHelper::FromRadii(cornerRadius, cornerRadius, innerCutRadius, innerCutRadius));
    topContainer.Children().Append(topFlap);

    auto topText = CreateFlipDigitTextBlock(textName, fontSize, digitBrush);
    topContainer.Children().Append(topText);

    // AM/PM badge on the clock card (12-hour format, top-left of the top flap).
    if (isHourCard && g_settings.timeFormat == L"12h") {
        double badgeScale = std::clamp(height / 200.0, 0.35, 1.0);
        wuxc::Border ampmBadge;
        ampmBadge.HorizontalAlignment(wux::HorizontalAlignment::Left);
        ampmBadge.VerticalAlignment(wux::VerticalAlignment::Top);
        ampmBadge.Margin(wux::Thickness{ std::max(3.0, 14.0 * badgeScale), std::max(2.0, 12.0 * badgeScale), 0.0, 0.0 });
        ampmBadge.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(45, 255, 255, 255)));
        ampmBadge.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(75, 255, 255, 255)));
        ampmBadge.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });
        ampmBadge.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(std::max(3.0, 6.0 * badgeScale)));
        ampmBadge.Padding(wux::Thickness{ std::max(3.0, 7.0 * badgeScale), std::max(1.0, 2.0 * badgeScale),
                                          std::max(3.0, 7.0 * badgeScale), std::max(1.0, 2.0 * badgeScale) });

        wuxc::TextBlock ampmText;
        ampmText.Name(L"WindhawkFlipAmPmText");
        ampmText.FontSize(std::max(6.5, 12.0 * badgeScale));
        ampmText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Text"));
        ampmText.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
        ampmText.Foreground(wuxm::SolidColorBrush(wu::Colors::White()));
        ampmBadge.Child(ampmText);

        topContainer.Children().Append(ampmBadge);
        g_ampmTextBlock = ampmText;
    }

    // --- 2. BOTTOM FLAP (lower half card & digits) ---
    wuxc::Grid botContainer;
    botContainer.Width(width);
    botContainer.Height(height);

    wuxm::RectangleGeometry botClip;
    botClip.Rect(winrt::Windows::Foundation::Rect{ 0.0f, (float)(halfHeight + seamGap), (float)width, (float)halfHeight });
    botContainer.Clip(botClip);

    wuxc::Border bottomFlap;
    bottomFlap.Width(width);
    bottomFlap.Height(halfHeight);
    bottomFlap.VerticalAlignment(wux::VerticalAlignment::Bottom);
    bottomFlap.Background(flapBgBrush);
    bottomFlap.BorderBrush(flapBorderBrush);
    bottomFlap.BorderThickness(wux::Thickness{ 1.5, 0.0, 1.5, 1.5 });
    bottomFlap.CornerRadius(wux::CornerRadiusHelper::FromRadii(innerCutRadius, innerCutRadius, cornerRadius, cornerRadius));
    botContainer.Children().Append(bottomFlap);

    auto botText = CreateFlipDigitTextBlock(std::wstring(textName) + L"_Bot", fontSize, digitBrush);
    botContainer.Children().Append(botText);

    card.Children().Append(topContainer);
    card.Children().Append(botContainer);

    outTopText = topText;
    outBotText = botText;
    return card;
}

// Build Single Vintage Flip Card Element (Retro Mechanical Airport/Station Solari Style)
wuxc::Grid CreateVintageFlipCard(double width, double height, double cornerRadius, double fontSize, wuxc::TextBlock& outText, const wchar_t* textName, bool isHourCard = false) {
    wuxc::Grid card;
    card.Width(width);
    card.Height(height);

    // Fliqlo matte charcoal black flap body (#0e0e0e) - frameless matte finish.
    wuxc::Border flapBackplate;
    flapBackplate.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(242, 14, 14, 14)));
    flapBackplate.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(cornerRadius));

    // Fliqlo Original Matte Light Silver Digit Typography (#b9b9b9 / rgb(185, 185, 185))
    wu::Color vintageDigitColor = g_settings.flip.hasCustomDigitColor
        ? g_settings.flip.digitColor
        : wu::ColorHelper::FromArgb(255, 185, 185, 185);
    auto cardText = CreateFlipDigitTextBlock(textName, fontSize, wuxm::SolidColorBrush(vintageDigitColor));

    card.Children().Append(flapBackplate);
    card.Children().Append(cardText);
    if (g_settings.flip.showSplitSeam) {
        // Center Mechanical Split: Upper shadow + Lower light catch bevel + Side axle hinge clips
        wuxc::Grid splitSeam;
        splitSeam.Height(10.0);
        splitSeam.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
        splitSeam.VerticalAlignment(wux::VerticalAlignment::Center);

        wuxs::Rectangle shadowGroove;
        shadowGroove.Height(2.0);
        shadowGroove.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
        shadowGroove.VerticalAlignment(wux::VerticalAlignment::Center);
        shadowGroove.Fill(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(255, 0, 0, 0)));
        shadowGroove.Margin(wux::Thickness{ 4.0, 0.0, 4.0, 0.0 });

        wuxs::Rectangle bevelHighlight;
        bevelHighlight.Height(1.0);
        bevelHighlight.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
        bevelHighlight.VerticalAlignment(wux::VerticalAlignment::Top);
        bevelHighlight.Fill(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(40, 255, 255, 255)));
        bevelHighlight.Margin(wux::Thickness{ 4.0, 6.0, 4.0, 0.0 });

        splitSeam.Children().Append(shadowGroove);
        splitSeam.Children().Append(bevelHighlight);

        auto clipBrush = wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(240, 8, 8, 8));
        auto makeClip = [&](wux::HorizontalAlignment align) {
            wuxs::Rectangle clip;
            clip.Width(4.0);
            clip.Height(9.0);
            clip.RadiusX(1.0);
            clip.RadiusY(1.0);
            clip.HorizontalAlignment(align);
            clip.VerticalAlignment(wux::VerticalAlignment::Center);
            clip.Fill(clipBrush);
            return clip;
        };
        splitSeam.Children().Append(makeClip(wux::HorizontalAlignment::Left));
        splitSeam.Children().Append(makeClip(wux::HorizontalAlignment::Right));

        card.Children().Append(splitSeam);
    }
    outText = cardText;

    // Vintage Mechanical AM/PM Tag on Hour Card (12h format)
    if (isHourCard && g_settings.timeFormat == L"12h") {
        double badgeScale = std::clamp(height / 200.0, 0.35, 1.0);
        wuxc::Border ampmBadge;
        ampmBadge.HorizontalAlignment(wux::HorizontalAlignment::Left);
        ampmBadge.VerticalAlignment(wux::VerticalAlignment::Top);
        ampmBadge.Margin(wux::Thickness{ std::max(3.0, 12.0 * badgeScale), std::max(2.0, 10.0 * badgeScale), 0.0, 0.0 });
        ampmBadge.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(245, 14, 14, 14)));
        ampmBadge.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(std::max(2.0, 4.0 * badgeScale)));
        ampmBadge.Padding(wux::Thickness{ std::max(2.5, 6.0 * badgeScale), std::max(1.0, 1.5 * badgeScale),
                                          std::max(2.5, 6.0 * badgeScale), std::max(1.0, 1.5 * badgeScale) });

        wuxc::TextBlock ampmText;
        ampmText.Name(L"WindhawkVintageAmPmText");
        ampmText.FontSize(std::max(6.0, 11.0 * badgeScale));
        ampmText.FontFamily(wuxm::FontFamily(L"Consolas"));
        ampmText.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
        ampmText.Foreground(wuxm::SolidColorBrush(wu::Colors::White()));
        ampmBadge.Child(ampmText);

        card.Children().Append(ampmBadge);
        g_ampmTextBlock = ampmText;
    }

    return card;
}

// Unified Modern & Classic Vintage Flip Clock Builder
wux::UIElement BuildFlipClockCommon(bool isVintage) {
    wuxc::Grid rootContainer;
    rootContainer.Name(isVintage ? L"WindhawkVintageClockContainer" : L"WindhawkFlipClockContainer");
    rootContainer.IsHitTestVisible(false);
    ApplyAlignmentAndMargin(rootContainer);

    wuxc::StackPanel verticalLayout;
    verticalLayout.Orientation(wuxc::Orientation::Vertical);
    verticalLayout.HorizontalAlignment(wux::HorizontalAlignment::Center);

    wuxc::StackPanel cardsLayout;
    cardsLayout.Orientation(wuxc::Orientation::Horizontal);
    cardsLayout.HorizontalAlignment(wux::HorizontalAlignment::Center);
    cardsLayout.Spacing(isVintage ? 20.0 : 22.0);

    // Near-square large chunky card proportions (aspect ratio ~0.99)
    double cardWidth = (double)g_settings.clockFontSize * 2.02;
    double cardHeight = (double)g_settings.clockFontSize * 2.05;
    double flipFontSize = (double)g_settings.clockFontSize * 1.72;
    double defaultRad = isVintage ? 18.0 : 22.0;
    double cornerRad = (g_settings.flip.cornerRadius >= 0) ? (double)g_settings.flip.cornerRadius : defaultRad;

    auto appendCard = [&](wuxc::TextBlock& topOut, wuxc::TextBlock& botOut,
                          const wchar_t* vintageName, const wchar_t* flipName, bool isHour) {
        if (isVintage) {
            cardsLayout.Children().Append(
                CreateVintageFlipCard(cardWidth, cardHeight, cornerRad, flipFontSize, topOut, vintageName, isHour));
        } else {
            cardsLayout.Children().Append(
                CreateFlipCard(cardWidth, cardHeight, cornerRad, flipFontSize, topOut, botOut, flipName, isHour));
        }
    };

    appendCard(g_flipRefs.hour, g_flipRefs.hourBot, L"WindhawkVintageHourText", L"WindhawkFlipHourText", true);
    appendCard(g_flipRefs.min, g_flipRefs.minBot, L"WindhawkVintageMinText", L"WindhawkFlipMinText", false);
    if (g_settings.showSeconds) {
        appendCard(g_flipRefs.sec, g_flipRefs.secBot, L"WindhawkVintageSecText", L"WindhawkFlipSecText", false);
    }

    verticalLayout.Children().Append(cardsLayout);

    // Date Capsule / Plate
    if (g_settings.showDateCapsule) {
        wuxc::TextBlock dateText;
        dateText.Name(isVintage ? L"WindhawkVintageDateText" : L"WindhawkFlipDateText");
        dateText.FontSize(18.0);
        dateText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Text"));
        dateText.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
        dateText.Foreground(wuxm::SolidColorBrush(
            isVintage ? wu::ColorHelper::FromArgb(240, 185, 185, 185)
                      : wu::ColorHelper::FromArgb(240, 255, 255, 255)));
        dateText.HorizontalAlignment(wux::HorizontalAlignment::Center);

        wuxc::Border dateCapsule;
        if (isVintage) {
            dateCapsule.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(220, 14, 14, 14)));
            dateCapsule.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(8.0));
            dateCapsule.Padding(wux::Thickness{ 22.0, 7.0, 22.0, 7.0 });
            dateCapsule.Margin(wux::Thickness{ 0.0, 18.0, 0.0, 0.0 });
            dateCapsule.HorizontalAlignment(wux::HorizontalAlignment::Center);
            dateCapsule.Child(dateText);
            verticalLayout.Children().Append(dateCapsule);
        } else {
            wuxc::Grid dateWrapper;
            dateWrapper.HorizontalAlignment(wux::HorizontalAlignment::Center);
            dateWrapper.Margin(wux::Thickness{ 0.0, 18.0, 0.0, 0.0 });
            dateWrapper.IsHitTestVisible(false);

            wuxc::Grid blurHost;
            blurHost.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
            blurHost.VerticalAlignment(wux::VerticalAlignment::Stretch);
            dateWrapper.Children().Append(blurHost);
            AttachFrostedCapsuleBackdrop(blurHost, 12.0f);

            dateCapsule.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(30, 255, 255, 255)));
            dateCapsule.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(65, 255, 255, 255)));
            dateCapsule.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });
            dateCapsule.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(12.0));
            dateCapsule.Padding(wux::Thickness{ 20.0, 8.0, 20.0, 8.0 });
            dateCapsule.IsHitTestVisible(false);
            dateCapsule.Child(dateText);

            dateWrapper.Children().Append(dateCapsule);
            verticalLayout.Children().Append(dateWrapper);
        }
        g_dateTextBlock = dateText;
    }

    // Battery Capsule (if enabled and laptop battery present)
    if (g_settings.showBatteryStatus) {
        auto batteryCapsule = CreateBatteryCapsule(wux::HorizontalAlignment::Center, isVintage);
        if (batteryCapsule) {
            verticalLayout.Children().Append(batteryCapsule);
        }
    }

    rootContainer.Children().Append(verticalLayout);
    UpdateTimeAndDate();

    return rootContainer;
}

wux::UIElement BuildFlipClockElement() { return BuildFlipClockCommon(false); }
wux::UIElement BuildVintageClockElement() { return BuildFlipClockCommon(true); }

// Build Cyberpunk Sci-Fi HUD Terminal Clock Element (Authentic Netrunner / Tactical Cyberpunk HUD)
wux::UIElement BuildCyberpunkClockElement() {
    wuxc::Grid rootContainer;
    rootContainer.Name(L"WindhawkCyberpunkHUDContainer");
    rootContainer.IsHitTestVisible(false);
    ApplyAlignmentAndMargin(rootContainer);

    wuxc::StackPanel verticalLayout;
    verticalLayout.Orientation(wuxc::Orientation::Vertical);
    verticalLayout.HorizontalAlignment(wux::HorizontalAlignment::Center);

    // Resolve tactical palette based on user preset
    wu::Color colPrimary = wu::ColorHelper::FromArgb(255, 0, 245, 255);    // Electric Neon Cyan
    wu::Color colAccent1 = wu::ColorHelper::FromArgb(255, 252, 238, 10);   // Acid Yellow
    wu::Color colAccent2 = wu::ColorHelper::FromArgb(255, 255, 0, 128);    // Hot Magenta
    wu::Color colDigits  = wu::ColorHelper::FromArgb(255, 235, 252, 255);  // Electric White-Cyan
    if (g_settings.cyberpunk.colorPreset == L"matrix") {
        colPrimary = wu::ColorHelper::FromArgb(255, 0, 255, 136);
        colAccent1 = wu::ColorHelper::FromArgb(255, 180, 255, 120);
        colAccent2 = wu::ColorHelper::FromArgb(255, 0, 210, 106);
        colDigits  = wu::ColorHelper::FromArgb(255, 220, 255, 235);
    } else if (g_settings.cyberpunk.colorPreset == L"crimson") {
        colPrimary = wu::ColorHelper::FromArgb(255, 255, 176, 0);
        colAccent1 = wu::ColorHelper::FromArgb(255, 255, 45, 85);
        colAccent2 = wu::ColorHelper::FromArgb(255, 255, 120, 0);
        colDigits  = wu::ColorHelper::FromArgb(255, 255, 235, 235);
    } else if (g_settings.cyberpunk.colorPreset == L"violet") {
        colPrimary = wu::ColorHelper::FromArgb(255, 0, 245, 255);
        colAccent1 = wu::ColorHelper::FromArgb(255, 191, 90, 242);
        colAccent2 = wu::ColorHelper::FromArgb(255, 168, 85, 247);
        colDigits  = wu::ColorHelper::FromArgb(255, 242, 235, 255);
    }
    auto withAlpha = [](wu::Color c, uint8_t a) {
        return wu::ColorHelper::FromArgb(a, c.R, c.G, c.B);
    };

    BatteryInfo bInfo{};
    if (g_settings.showBatteryStatus) {
        bInfo = GetCurrentBatteryInfo();
    }
    bool hasCyberBattery = g_settings.showBatteryStatus && bInfo.hasBattery;
    auto buildCyberBatteryBadge = [&](double leftMargin) {
        wuxc::Border cyberBat;
        cyberBat.Background(wuxm::SolidColorBrush(withAlpha(colPrimary, 40)));
        cyberBat.BorderBrush(wuxm::SolidColorBrush(withAlpha(colPrimary, 90)));
        cyberBat.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });
        cyberBat.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(3.0));
        cyberBat.Padding(wux::Thickness{ 6.0, 1.0, 6.0, 1.0 });
        cyberBat.Margin(wux::Thickness{ leftMargin, 0.0, 0.0, 0.0 });
        cyberBat.VerticalAlignment(wux::VerticalAlignment::Center);

        wuxc::TextBlock batText;
        batText.Name(L"WindhawkCyberBatteryText");
        WCHAR bBuf[32];
        swprintf_s(bBuf, bInfo.isCharging ? L"PWR: %d%% [CHG]" : L"BAT: %d%%", bInfo.percentage);
        batText.Text(bBuf);
        batText.FontSize(9.5);
        batText.FontFamily(wuxm::FontFamily(L"Consolas"));
        batText.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
        batText.Foreground(wuxm::SolidColorBrush(withAlpha(colPrimary, 240)));
        cyberBat.Child(batText);
        g_batteryRefs.statusText = batText;
        g_timeCache.lastBatteryPct = bInfo.percentage;
        g_timeCache.lastIsCharging = bInfo.isCharging;
        return cyberBat;
    };

    // Outer Tactical HUD Bracket Frame
    wuxc::Grid hudFrame;
    hudFrame.HorizontalAlignment(wux::HorizontalAlignment::Center);
    hudFrame.VerticalAlignment(wux::VerticalAlignment::Center);

    // 1. Dark Obsidian Glass Chassis with Neon Edge
    wuxc::Border chassis;
    chassis.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb((uint8_t)g_settings.cyberpunk.chassisOpacity, 8, 10, 18)));
    chassis.BorderBrush(wuxm::SolidColorBrush(withAlpha(colPrimary, 130)));
    chassis.BorderThickness(wux::Thickness{ 1.5, 1.5, 1.5, 1.5 });
    chassis.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(6.0));
    chassis.Padding(wux::Thickness{ 32.0, 18.0, 32.0, 20.0 });

    wuxc::StackPanel hudContent;
    hudContent.Orientation(wuxc::Orientation::Vertical);
    hudContent.HorizontalAlignment(wux::HorizontalAlignment::Center);

    // --- TOP CYBER HEADER BAR ---
    if (g_settings.cyberpunk.showHeaderBar) {
        wuxc::Grid topBar;
        topBar.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
        topBar.Margin(wux::Thickness{ 0.0, 0.0, 0.0, 14.0 });

        // Left Tag: [ SYS.LOC // TIME_SYNC ]
        wuxc::TextBlock topTag;
        topTag.Text(L"SYS.LOC // TIME_SYNC");
        topTag.FontSize(11.0);
        topTag.FontFamily(wuxm::FontFamily(L"Consolas"));
        topTag.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
        topTag.Foreground(wuxm::SolidColorBrush(withAlpha(colPrimary, 220)));
        topTag.HorizontalAlignment(wux::HorizontalAlignment::Left);
        topTag.VerticalAlignment(wux::VerticalAlignment::Center);

        // Right Telemetry Blocks: 3 Primary + 1 Accent1
        wuxc::StackPanel telemetryPills;
        telemetryPills.Orientation(wuxc::Orientation::Horizontal);
        telemetryPills.HorizontalAlignment(wux::HorizontalAlignment::Right);
        telemetryPills.VerticalAlignment(wux::VerticalAlignment::Center);

        wuxc::TextBlock liveLabel;
        liveLabel.Text(L"ONLINE ");
        liveLabel.FontSize(10.0);
        liveLabel.FontFamily(wuxm::FontFamily(L"Consolas"));
        liveLabel.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
        liveLabel.Foreground(wuxm::SolidColorBrush(withAlpha(colAccent1, 220)));
        liveLabel.VerticalAlignment(wux::VerticalAlignment::Center);
        telemetryPills.Children().Append(liveLabel);
        g_cyberpunkRefs.liveLabel = liveLabel;

        auto primaryPillBrush = wuxm::SolidColorBrush(withAlpha(colPrimary, 230));
        for (int i = 0; i < 3; i++) {
            wuxs::Rectangle pill;
            pill.Width(6.0);
            pill.Height(9.0);
            pill.RadiusX(1.0);
            pill.RadiusY(1.0);
            pill.Margin(wux::Thickness{ 2.0, 0.0, 0.0, 0.0 });
            pill.Fill(primaryPillBrush);
            telemetryPills.Children().Append(pill);
        }
        wuxs::Rectangle yellowPill;
        yellowPill.Width(6.0);
        yellowPill.Height(9.0);
        yellowPill.RadiusX(1.0);
        yellowPill.RadiusY(1.0);
        yellowPill.Margin(wux::Thickness{ 2.0, 0.0, 0.0, 0.0 });
        yellowPill.Fill(wuxm::SolidColorBrush(withAlpha(colAccent1, 250)));
        telemetryPills.Children().Append(yellowPill);

        if (hasCyberBattery) {
            telemetryPills.Children().Append(buildCyberBatteryBadge(6.0));
        }

        topBar.Children().Append(topTag);
        topBar.Children().Append(telemetryPills);
        hudContent.Children().Append(topBar);

        // Top Header Divider
        wuxs::Rectangle headerDivider;
        headerDivider.Height(1.0);
        headerDivider.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
        headerDivider.Fill(wuxm::SolidColorBrush(withAlpha(colPrimary, 70)));
        headerDivider.Margin(wux::Thickness{ 0.0, 0.0, 0.0, 16.0 });
        hudContent.Children().Append(headerDivider);
    }

    // --- CENTER DIGITS DISPLAY ---
    wuxc::StackPanel digitsPanel;
    digitsPanel.Orientation(wuxc::Orientation::Horizontal);
    digitsPanel.HorizontalAlignment(wux::HorizontalAlignment::Center);
    digitsPanel.VerticalAlignment(wux::VerticalAlignment::Center);

    double numFontSize = (double)g_settings.clockFontSize * 1.05;
    double digitBlockWidth = numFontSize * 1.28;
    auto digitBrush = wuxm::SolidColorBrush(colDigits);
    wuxm::FontFamily displayFont(L"Segoe UI Variable Display");

    auto makeDigitText = [&](const wchar_t* name) {
        wuxc::TextBlock tb;
        tb.Name(name);
        tb.FontSize(numFontSize);
        tb.FontFamily(displayFont);
        tb.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
        tb.Foreground(digitBrush);
        tb.Width(digitBlockWidth);
        tb.TextAlignment(wux::TextAlignment::Center);
        wuxd::Typography::SetNumeralAlignment(tb, wux::FontNumeralAlignment::Tabular);
        return tb;
    };

    auto makeSlash = [&](wu::Color color) {
        wuxc::TextBlock slash;
        slash.Text(L" // ");
        slash.FontSize(numFontSize * 0.7);
        slash.FontFamily(displayFont);
        slash.FontWeight(winrt::Windows::UI::Text::FontWeights::Light());
        slash.Foreground(wuxm::SolidColorBrush(color));
        slash.VerticalAlignment(wux::VerticalAlignment::Center);
        slash.Margin(wux::Thickness{ 4.0, 0.0, 4.0, 0.0 });
        return slash;
    };

    auto hourText = makeDigitText(L"WindhawkCyberHourText");
    digitsPanel.Children().Append(hourText);
    g_flipRefs.hour = hourText;

    auto slash1 = makeSlash(withAlpha(colAccent1, 230));
    digitsPanel.Children().Append(slash1);
    g_cyberpunkRefs.slash1 = slash1;

    auto minText = makeDigitText(L"WindhawkCyberMinText");
    digitsPanel.Children().Append(minText);
    g_flipRefs.min = minText;

    if (g_settings.showSeconds) {
        auto slash2 = makeSlash(withAlpha(colAccent2, 240));
        digitsPanel.Children().Append(slash2);
        g_cyberpunkRefs.slash2 = slash2;

        auto secText = makeDigitText(L"WindhawkCyberSecText");
        digitsPanel.Children().Append(secText);
        g_flipRefs.sec = secText;
    }

    hudContent.Children().Append(digitsPanel);

    // Bottom Scanline Bar (Dotted / Segmented Laser Track)
    wuxs::Rectangle scanline;
    scanline.Height(2.0);
    scanline.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
    scanline.Fill(wuxm::SolidColorBrush(withAlpha(colPrimary, 90)));
    scanline.Margin(wux::Thickness{ 0.0, 14.0, 0.0, 14.0 });
    hudContent.Children().Append(scanline);

    // --- BOTTOM TELEMETRY DATE, AM/PM & FALLBACK BATTERY BAR ---
    bool is12h = (g_settings.timeFormat == L"12h");
    bool showBottomBattery = hasCyberBattery && !g_settings.cyberpunk.showHeaderBar;
    if (g_settings.showDateCapsule || is12h || showBottomBattery) {
        wuxc::StackPanel bottomBar;
        bottomBar.Orientation(wuxc::Orientation::Horizontal);
        bottomBar.HorizontalAlignment(wux::HorizontalAlignment::Center);
        bottomBar.VerticalAlignment(wux::VerticalAlignment::Center);
        bool hasPrevBottomItem = false;

        if (g_settings.showDateCapsule) {
            wuxc::Border tagBadge;
            tagBadge.Background(wuxm::SolidColorBrush(withAlpha(colAccent1, 235)));
            tagBadge.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(3.0));
            tagBadge.Padding(wux::Thickness{ 7.0, 2.0, 7.0, 2.0 });
            tagBadge.Margin(wux::Thickness{ 0.0, 0.0, 10.0, 0.0 });
            tagBadge.VerticalAlignment(wux::VerticalAlignment::Center);

            wuxc::TextBlock tagText;
            tagText.Text(L"DATE.LOG");
            tagText.FontSize(11.0);
            tagText.FontFamily(wuxm::FontFamily(L"Consolas"));
            tagText.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
            tagText.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(255, 10, 12, 18))); // Deep Black
            tagBadge.Child(tagText);
            bottomBar.Children().Append(tagBadge);

            wuxc::TextBlock dateText;
            dateText.Name(L"WindhawkCyberDateText");
            dateText.FontSize(15.0);
            dateText.FontFamily(wuxm::FontFamily(L"Consolas"));
            dateText.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
            dateText.Foreground(wuxm::SolidColorBrush(withAlpha(colPrimary, 240)));
            dateText.VerticalAlignment(wux::VerticalAlignment::Center);
            bottomBar.Children().Append(dateText);
            g_dateTextBlock = dateText;
            hasPrevBottomItem = true;
        }

        if (is12h) {
            wuxc::Border ampmBadge;
            ampmBadge.Background(wuxm::SolidColorBrush(withAlpha(colPrimary, 50)));
            ampmBadge.BorderBrush(wuxm::SolidColorBrush(withAlpha(colPrimary, 180)));
            ampmBadge.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });
            ampmBadge.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(4.0));
            ampmBadge.Padding(wux::Thickness{ 8.0, 2.5, 8.0, 2.5 });
            ampmBadge.Margin(wux::Thickness{ hasPrevBottomItem ? 12.0 : 0.0, 0.0, 0.0, 0.0 });
            ampmBadge.VerticalAlignment(wux::VerticalAlignment::Center);

            wuxc::TextBlock ampmText;
            ampmText.Name(L"WindhawkCyberAmPmText");
            ampmText.FontSize(12.0);
            ampmText.FontFamily(wuxm::FontFamily(L"Consolas"));
            ampmText.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
            ampmText.Foreground(wuxm::SolidColorBrush(colPrimary));
            ampmBadge.Child(ampmText);
            bottomBar.Children().Append(ampmBadge);
            g_ampmTextBlock = ampmText;
            hasPrevBottomItem = true;
        }

        if (showBottomBattery) {
            bottomBar.Children().Append(buildCyberBatteryBadge(hasPrevBottomItem ? 12.0 : 0.0));
        }

        hudContent.Children().Append(bottomBar);
    }

    chassis.Child(hudContent);
    hudFrame.Children().Append(chassis);

    // --- TACTICAL HUD CORNER ACCENTS (4 Tactical Chamfer Brackets) ---
    auto addCornerBracket = [&](wux::HorizontalAlignment hA, wux::VerticalAlignment vA,
                                wux::Thickness margin, wu::Color color) {
        auto brush = wuxm::SolidColorBrush(color);
        wuxc::Grid corner;
        corner.HorizontalAlignment(hA);
        corner.VerticalAlignment(vA);
        corner.Margin(margin);

        wuxs::Rectangle barH;
        barH.Width(16.0);
        barH.Height(3.0);
        barH.Fill(brush);
        barH.HorizontalAlignment(hA);
        barH.VerticalAlignment(vA);

        wuxs::Rectangle barV;
        barV.Width(3.0);
        barV.Height(16.0);
        barV.Fill(brush);
        barV.HorizontalAlignment(hA);
        barV.VerticalAlignment(vA);

        corner.Children().Append(barH);
        corner.Children().Append(barV);
        hudFrame.Children().Append(corner);
    };

    addCornerBracket(wux::HorizontalAlignment::Left,  wux::VerticalAlignment::Top,    wux::Thickness{ -2.0, -2.0,  0.0,  0.0 }, colAccent1);
    addCornerBracket(wux::HorizontalAlignment::Right, wux::VerticalAlignment::Top,    wux::Thickness{  0.0, -2.0, -2.0,  0.0 }, colAccent2);
    addCornerBracket(wux::HorizontalAlignment::Left,  wux::VerticalAlignment::Bottom, wux::Thickness{ -2.0,  0.0,  0.0, -2.0 }, colPrimary);
    addCornerBracket(wux::HorizontalAlignment::Right, wux::VerticalAlignment::Bottom, wux::Thickness{  0.0,  0.0, -2.0, -2.0 }, colPrimary);

    verticalLayout.Children().Append(hudFrame);
    rootContainer.Children().Append(verticalLayout);

    UpdateTimeAndDate();

    return rootContainer;
}

// Create a single LED dot shape (circle, square, or rounded square)
wuxs::Shape CreatePixelDot(double dotSize, const wuxm::Brush& fill) {
    if (g_settings.pixel.dotShape == L"square" || g_settings.pixel.dotShape == L"rounded") {
        wuxs::Rectangle rect;
        rect.Width(dotSize);
        rect.Height(dotSize);
        double rad = (g_settings.pixel.dotShape == L"rounded") ? (dotSize * 0.25) : 0.0;
        rect.RadiusX(rad);
        rect.RadiusY(rad);
        rect.Fill(fill);
        rect.HorizontalAlignment(wux::HorizontalAlignment::Center);
        rect.VerticalAlignment(wux::VerticalAlignment::Center);
        return rect;
    }
    wuxs::Ellipse dot;
    dot.Width(dotSize);
    dot.Height(dotSize);
    dot.Fill(fill);
    dot.HorizontalAlignment(wux::HorizontalAlignment::Center);
    dot.VerticalAlignment(wux::VerticalAlignment::Center);
    return dot;
}

// Shared Pixel Matrix Grid Helper (cols x rows uniform cell definitions)
wuxc::Grid CreatePixelMatrixGrid(int cols, int rows, double cellSize) {
    wuxc::Grid grid;
    for (int c = 0; c < cols; c++) {
        wuxc::ColumnDefinition colDef;
        colDef.Width(wux::GridLengthHelper::FromPixels(cellSize));
        grid.ColumnDefinitions().Append(colDef);
    }
    for (int r = 0; r < rows; r++) {
        wuxc::RowDefinition rowDef;
        rowDef.Height(wux::GridLengthHelper::FromPixels(cellSize));
        grid.RowDefinitions().Append(rowDef);
    }
    return grid;
}

// Build Pixel Digit Grid Helper (7 cols x 11 rows, 77 dots)
wuxc::Grid CreatePixelDigitGrid(PixelDigitGrid& digitRef, double dotSize, double spacing) {
    auto grid = CreatePixelMatrixGrid(7, 11, dotSize + spacing);

    digitRef.dots.clear();
    digitRef.dots.reserve(77);
    digitRef.lastVal = -1;

    for (int r = 0; r < 11; r++) {
        for (int c = 0; c < 7; c++) {
            wuxs::Shape dot = CreatePixelDot(dotSize, g_pixelRefs.brushInactiveDot);
            wuxc::Grid::SetRow(dot, r);
            wuxc::Grid::SetColumn(dot, c);
            grid.Children().Append(dot);
            digitRef.dots.push_back(dot);
        }
    }
    return grid;
}

// Build Pixel Colon Helper (2 cols x 11 rows, 4 rows x 2 dots active per colon point)
wuxc::Grid CreatePixelColon(double dotSize, double spacing) {
    auto grid = CreatePixelMatrixGrid(2, 11, dotSize + spacing);

    for (int r = 0; r < 11; r++) {
        for (int c = 0; c < 2; c++) {
            bool isColonDot = (r == 2 || r == 3 || r == 7 || r == 8);
            wuxs::Shape dot = CreatePixelDot(dotSize, isColonDot ? g_pixelRefs.brushActiveDot : g_pixelRefs.brushInactiveDot);
            wuxc::Grid::SetRow(dot, r);
            wuxc::Grid::SetColumn(dot, c);
            grid.Children().Append(dot);
        }
    }
    return grid;
}

// Build Retro Pixel / LED Dot Matrix Clock Element
wux::UIElement BuildPixelClockElement() {
    wuxc::Grid rootContainer;
    rootContainer.Name(L"WindhawkPixelClockContainer");
    rootContainer.IsHitTestVisible(false);
    ApplyAlignmentAndMargin(rootContainer);

    // High-contrast brushes: 100% active LED color, subtle 6% ambient inactive dots
    wu::Color ledCol = g_settings.pixel.ledColor;
    g_pixelRefs.brushActiveDot = wuxm::SolidColorBrush(ledCol);
    g_pixelRefs.brushInactiveDot = wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(15, ledCol.R, ledCol.G, ledCol.B));

    wuxc::StackPanel verticalLayout;
    verticalLayout.Orientation(wuxc::Orientation::Vertical);
    verticalLayout.HorizontalAlignment(wux::HorizontalAlignment::Center);

    wuxc::StackPanel matrixLayout;
    matrixLayout.Orientation(wuxc::Orientation::Horizontal);
    matrixLayout.HorizontalAlignment(wux::HorizontalAlignment::Center);
    matrixLayout.VerticalAlignment(wux::VerticalAlignment::Center);

    // Scale dot size appropriately for 7x11 double-pixel thickness
    double dotSize = (double)g_settings.clockFontSize * 0.100;
    double spacing = dotSize * 0.35;
    double digitGap = dotSize * 1.3;
    double colonGap = dotSize * 1.0;

    auto& digits = g_pixelRefs.digits.emplace();

    // H1 & H2
    auto h1 = CreatePixelDigitGrid(digits[0], dotSize, spacing);
    auto h2 = CreatePixelDigitGrid(digits[1], dotSize, spacing);
    h1.Margin(wux::Thickness{ 0.0, 0.0, digitGap, 0.0 });
    h2.Margin(wux::Thickness{ 0.0, 0.0, colonGap, 0.0 });
    matrixLayout.Children().Append(h1);
    matrixLayout.Children().Append(h2);

    // Colon 1 (between hours and minutes)
    auto colon1 = CreatePixelColon(dotSize, spacing);
    colon1.Margin(wux::Thickness{ 0.0, 0.0, colonGap, 0.0 });
    matrixLayout.Children().Append(colon1);

    // M1 & M2
    auto m1 = CreatePixelDigitGrid(digits[2], dotSize, spacing);
    auto m2 = CreatePixelDigitGrid(digits[3], dotSize, spacing);
    m1.Margin(wux::Thickness{ 0.0, 0.0, digitGap, 0.0 });
    matrixLayout.Children().Append(m1);
    matrixLayout.Children().Append(m2);

    // Optional Seconds (HH:MM:SS format at the same scale and alignment)
    if (g_settings.showSeconds) {
        m2.Margin(wux::Thickness{ 0.0, 0.0, colonGap, 0.0 });

        // Colon 2 (between minutes and seconds)
        auto colon2 = CreatePixelColon(dotSize, spacing);
        colon2.Margin(wux::Thickness{ 0.0, 0.0, colonGap, 0.0 });
        matrixLayout.Children().Append(colon2);

        // S1 & S2
        auto s1 = CreatePixelDigitGrid(digits[4], dotSize, spacing);
        auto s2 = CreatePixelDigitGrid(digits[5], dotSize, spacing);
        s1.Margin(wux::Thickness{ 0.0, 0.0, digitGap, 0.0 });
        matrixLayout.Children().Append(s1);
        matrixLayout.Children().Append(s2);
    }

    verticalLayout.Children().Append(matrixLayout);

    // Date & 12-Hour AM/PM Indicator Row (keeps LED dot matrix centered and symmetrical)
    bool is12h = (g_settings.timeFormat == L"12h");
    if (g_settings.showDateCapsule || is12h) {
        wuxc::StackPanel bottomInfoRow;
        bottomInfoRow.Orientation(wuxc::Orientation::Horizontal);
        bottomInfoRow.HorizontalAlignment(wux::HorizontalAlignment::Center);
        bottomInfoRow.VerticalAlignment(wux::VerticalAlignment::Center);
        bottomInfoRow.Margin(wux::Thickness{ 0.0, 22.0, 0.0, 0.0 });

        if (g_settings.showDateCapsule) {
            wuxc::TextBlock dateText;
            dateText.Name(L"WindhawkPixelDateText");
            dateText.FontSize(19.0);
            dateText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Text"));
            dateText.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
            dateText.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(235, 255, 255, 255)));
            dateText.VerticalAlignment(wux::VerticalAlignment::Center);

            bottomInfoRow.Children().Append(dateText);
            g_dateTextBlock = dateText;
        }

        if (is12h) {
            wuxc::Border ampmBadge;
            ampmBadge.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(32, ledCol.R, ledCol.G, ledCol.B)));
            ampmBadge.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(115, ledCol.R, ledCol.G, ledCol.B)));
            ampmBadge.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });
            ampmBadge.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(6.0));
            ampmBadge.Padding(wux::Thickness{ 8.0, 2.5, 8.0, 2.5 });
            ampmBadge.Margin(wux::Thickness{ g_settings.showDateCapsule ? 12.0 : 0.0, 0.0, 0.0, 0.0 });
            ampmBadge.VerticalAlignment(wux::VerticalAlignment::Center);

            wuxc::TextBlock ampmText;
            ampmText.Name(L"WindhawkPixelAmPmText");
            ampmText.FontSize(13.0);
            ampmText.FontFamily(wuxm::FontFamily(L"Consolas"));
            ampmText.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
            ampmText.Foreground(wuxm::SolidColorBrush(ledCol));
            ampmBadge.Child(ampmText);
            bottomInfoRow.Children().Append(ampmBadge);
            g_ampmTextBlock = ampmText;
        }

        verticalLayout.Children().Append(bottomInfoRow);
    }

    // Battery Capsule (if enabled and laptop battery present)
    if (g_settings.showBatteryStatus) {
        auto batteryCapsule = CreateBatteryCapsule(wux::HorizontalAlignment::Center);
        if (batteryCapsule) {
            verticalLayout.Children().Append(batteryCapsule);
        }
    }

    if (g_settings.pixel.showBackplate) {
        // Dark frosted acrylic backplate for perfect contrast on any wallpaper
        wuxc::Border darkBackplate;
        darkBackplate.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb((uint8_t)g_settings.pixel.backplateOpacity, 10, 14, 22)));
        darkBackplate.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(15, 255, 255, 255)));
        darkBackplate.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });
        darkBackplate.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(20.0));
        darkBackplate.Padding(wux::Thickness{ 26.0, 24.0, 26.0, 24.0 });
        darkBackplate.HorizontalAlignment(wux::HorizontalAlignment::Center);
        darkBackplate.Child(verticalLayout);
        rootContainer.Children().Append(darkBackplate);
    } else {
        rootContainer.Children().Append(verticalLayout);
    }

    UpdateTimeAndDate();

    return rootContainer;
}

// ---------------------------------------------------------------------------
// Shared Liquid Glass Engine (Windows.UI.Composition Backdrop + Specular Rim)
// ---------------------------------------------------------------------------

enum GRAPHICS_EFFECT_PROPERTY_MAPPING {
    GRAPHICS_EFFECT_PROPERTY_MAPPING_UNKNOWN = 0,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT = 1,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORX = 2,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORY = 3,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORZ = 4,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORW = 5,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_RECT_TO_VECTOR4 = 6,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_RADIANS_TO_DEGREES = 7,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_COLORMATRIX_ALPHA_MODE = 8,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_COLOR_TO_VECTOR3 = 9,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_COLOR_TO_VECTOR4 = 10
};

struct IGraphicsEffectD2D1Interop : IUnknown {
    virtual HRESULT __stdcall GetEffectId(GUID* id) noexcept = 0;
    virtual HRESULT __stdcall GetNamedPropertyMapping(
        LPCWSTR name, UINT* index, GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept = 0;
    virtual HRESULT __stdcall GetPropertyCount(UINT* count) noexcept = 0;
    virtual HRESULT __stdcall GetProperty(UINT index, void** value) noexcept = 0;
    virtual HRESULT __stdcall GetSource(UINT index, void** source) noexcept = 0;
    virtual HRESULT __stdcall GetSourceCount(UINT* count) noexcept = 0;
};

struct IGeometrySource2DInterop : IUnknown {
    virtual HRESULT __stdcall GetGeometry(ID2D1Geometry** value) noexcept = 0;
    virtual HRESULT __stdcall TryGetGeometryUsingFactory(
        ID2D1Factory* factory, ID2D1Geometry** value) noexcept = 0;
};

namespace winrt::impl {
    template <>
    inline constexpr winrt::guid guid_v<IGraphicsEffectD2D1Interop>{
        0x2FC57384, 0xA068, 0x44D7, { 0xA3, 0x31, 0x30, 0x98, 0x2F, 0xCF, 0x71, 0x77 }
    };
    template <>
    inline constexpr winrt::guid guid_v<IGeometrySource2DInterop>{
        0x0657AF73, 0x53FD, 0x47CF, { 0x84, 0xFF, 0xC8, 0x49, 0x2D, 0x2A, 0x80, 0xA3 }
    };
}

// Inline effect CLSIDs (avoids external -ldxguid symbol linkage)
static constexpr GUID kClsidD2D1GaussianBlur = {
    0x1feb6d69, 0x2fe6, 0x4ac9, { 0x8c, 0x58, 0x1d, 0x7f, 0x93, 0xe7, 0xa6, 0xa5 }
};
static constexpr GUID kClsidD2D1Saturation = {
    0x5cb2d9cf, 0x327d, 0x459f, { 0xa0, 0xce, 0x40, 0xc0, 0xb2, 0x08, 0x6b, 0xf7 }
};
static constexpr GUID kClsidD2D1ColorMatrix = {
    0x921f03d6, 0x641c, 0x47df, { 0x85, 0x2d, 0xb4, 0xbb, 0x61, 0x53, 0xae, 0x11 }
};

// Properly QI to IPropertyValue before detaching ABI pointer for IGraphicsEffectD2D1Interop::GetProperty
inline HRESULT DetachPropertyValue(winrt::Windows::Foundation::IInspectable const& box, void** value) noexcept {
    if (!value) return E_POINTER;
    *value = nullptr;
    if (!box) return E_FAIL;
    try {
        auto pv = box.as<winrt::Windows::Foundation::IPropertyValue>();
        *value = winrt::detach_abi(pv);
        return S_OK;
    } catch (...) {
        return E_FAIL;
    }
}

struct D2DGeometrySource : winrt::implements<
    D2DGeometrySource,
    wg::IGeometrySource2D,
    IGeometrySource2DInterop>
{
    winrt::com_ptr<ID2D1Geometry> m_geometry;

    explicit D2DGeometrySource(winrt::com_ptr<ID2D1Geometry> geom)
        : m_geometry(std::move(geom)) {}

    HRESULT __stdcall GetGeometry(ID2D1Geometry** value) noexcept override {
        if (!value) return E_POINTER;
        *value = nullptr;
        if (!m_geometry) return E_FAIL;
        m_geometry.copy_to(value);
        return S_OK;
    }

    HRESULT __stdcall TryGetGeometryUsingFactory(
        ID2D1Factory*, ID2D1Geometry** value) noexcept override {
        if (!value) return E_POINTER;
        *value = nullptr;
        return S_OK;
    }
};

template <typename Derived>
struct SingleSourceGlassEffectBase : winrt::implements<
    Derived,
    wge::IGraphicsEffect,
    wge::IGraphicsEffectSource,
    IGraphicsEffectD2D1Interop>
{
    winrt::hstring m_name;
    wge::IGraphicsEffectSource m_source{ nullptr };

    SingleSourceGlassEffectBase(winrt::hstring name, wge::IGraphicsEffectSource const& source)
        : m_name(std::move(name)), m_source(source) {}

    winrt::hstring Name() const { return m_name; }
    void Name(winrt::hstring const& value) { m_name = value; }

    HRESULT __stdcall GetEffectId(GUID* id) noexcept override {
        if (!id) return E_POINTER;
        *id = Derived::kEffectClsid;
        return S_OK;
    }

    HRESULT __stdcall GetPropertyCount(UINT* count) noexcept override {
        if (!count) return E_POINTER;
        *count = Derived::kPropertyCount;
        return S_OK;
    }

    HRESULT __stdcall GetSource(UINT index, void** source) noexcept override {
        if (!source) return E_POINTER;
        *source = nullptr;
        if (index != 0 || !m_source) return E_INVALIDARG;
        wge::IGraphicsEffectSource copy = m_source;
        *source = winrt::detach_abi(copy);
        return S_OK;
    }

    HRESULT __stdcall GetSourceCount(UINT* count) noexcept override {
        if (!count) return E_POINTER;
        *count = 1;
        return S_OK;
    }
};

struct GlassGaussianBlurEffect : SingleSourceGlassEffectBase<GlassGaussianBlurEffect> {
    static constexpr GUID kEffectClsid = kClsidD2D1GaussianBlur;
    static constexpr UINT kPropertyCount = 3;
    float m_blurAmount = 6.0f;

    GlassGaussianBlurEffect(float blurAmount, wge::IGraphicsEffectSource const& source)
        : SingleSourceGlassEffectBase(L"GlassBlur", source), m_blurAmount(blurAmount) {}

    HRESULT __stdcall GetNamedPropertyMapping(
        LPCWSTR name, UINT* index, GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
        if (!name || !index || !mapping) return E_POINTER;
        if (wcscmp(name, L"BlurAmount") == 0) {
            *index = D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION;
            *mapping = GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        return E_INVALIDARG;
    }

    HRESULT __stdcall GetProperty(UINT index, void** value) noexcept override {
        if (!value) return E_POINTER;
        *value = nullptr;
        try {
            if (index == D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION) {
                return DetachPropertyValue(winrt::Windows::Foundation::PropertyValue::CreateSingle(m_blurAmount), value);
            } else if (index == D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION) {
                return DetachPropertyValue(winrt::Windows::Foundation::PropertyValue::CreateUInt32(1u), value); // Balanced
            } else if (index == D2D1_GAUSSIANBLUR_PROP_BORDER_MODE) {
                return DetachPropertyValue(winrt::Windows::Foundation::PropertyValue::CreateUInt32((uint32_t)D2D1_BORDER_MODE_HARD), value);
            }
            return E_INVALIDARG;
        } catch (...) {
            return E_FAIL;
        }
    }
};

struct GlassSaturationEffect : SingleSourceGlassEffectBase<GlassSaturationEffect> {
    static constexpr GUID kEffectClsid = kClsidD2D1Saturation;
    static constexpr UINT kPropertyCount = 1;
    float m_saturation = 1.35f;

    GlassSaturationEffect(float saturation, wge::IGraphicsEffectSource const& source)
        : SingleSourceGlassEffectBase(L"GlassSat", source), m_saturation(saturation) {}

    HRESULT __stdcall GetNamedPropertyMapping(
        LPCWSTR name, UINT* index, GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
        if (!name || !index || !mapping) return E_POINTER;
        if (wcscmp(name, L"Saturation") == 0) {
            *index = 0; // D2D1_SATURATION_PROP_SATURATION
            *mapping = GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        return E_INVALIDARG;
    }

    HRESULT __stdcall GetProperty(UINT index, void** value) noexcept override {
        if (!value) return E_POINTER;
        *value = nullptr;
        if (index != 0) return E_INVALIDARG;
        try {
            return DetachPropertyValue(winrt::Windows::Foundation::PropertyValue::CreateSingle(m_saturation), value);
        } catch (...) {
            return E_FAIL;
        }
    }
};

struct GlassColorMatrixEffect : SingleSourceGlassEffectBase<GlassColorMatrixEffect> {
    static constexpr GUID kEffectClsid = kClsidD2D1ColorMatrix;
    static constexpr UINT kPropertyCount = 3;
    std::array<float, 20> m_matrix{};

    GlassColorMatrixEffect(float rgbGain, float rgbLift, wge::IGraphicsEffectSource const& source)
        : SingleSourceGlassEffectBase(L"GlassTone", source)
    {
        // Row-major D2D1_MATRIX_5X4_F: gentle contrast/brightness clarity + dark-wallpaper luminance lift
        m_matrix = {
            rgbGain, 0.0f,    0.0f,    0.0f,
            0.0f,    rgbGain, 0.0f,    0.0f,
            0.0f,    0.0f,    rgbGain, 0.0f,
            0.0f,    0.0f,    0.0f,    1.0f,
            rgbLift, rgbLift, rgbLift, 0.0f
        };
    }

    HRESULT __stdcall GetNamedPropertyMapping(
        LPCWSTR name, UINT* index, GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
        if (!name || !index || !mapping) return E_POINTER;
        if (wcscmp(name, L"ColorMatrix") == 0) {
            *index = D2D1_COLORMATRIX_PROP_COLOR_MATRIX;
            *mapping = GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        return E_INVALIDARG;
    }

    HRESULT __stdcall GetProperty(UINT index, void** value) noexcept override {
        if (!value) return E_POINTER;
        *value = nullptr;
        try {
            if (index == D2D1_COLORMATRIX_PROP_COLOR_MATRIX) {
                return DetachPropertyValue(
                    winrt::Windows::Foundation::PropertyValue::CreateSingleArray(
                        winrt::array_view<const float>(m_matrix)),
                    value);
            } else if (index == D2D1_COLORMATRIX_PROP_ALPHA_MODE) {
                return DetachPropertyValue(
                    winrt::Windows::Foundation::PropertyValue::CreateUInt32((uint32_t)D2D1_COLORMATRIX_ALPHA_MODE_PREMULTIPLIED),
                    value);
            } else if (index == D2D1_COLORMATRIX_PROP_CLAMP_OUTPUT) {
                return DetachPropertyValue(
                    winrt::Windows::Foundation::PropertyValue::CreateBoolean(true),
                    value);
            }
            return E_INVALIDARG;
        } catch (...) {
            return E_FAIL;
        }
    }
};

inline int GetEffectiveLiquidGlass(const std::wstring& style) {
    int raw = 85;
    if (IsMacosGlassStyle(style)) {
        raw = (g_settings.macosGlass.liquidGlass >= 0) ? g_settings.macosGlass.liquidGlass : 85;
    } else if (g_settings.minimalist.liquidGlass >= 0) {
        raw = g_settings.minimalist.liquidGlass;
    } else if (style == L"macos") {
        raw = (g_settings.minimalist.variant == L"sonoma") ? 80 : 0;
    }
    return std::clamp(raw, 0, 100);
}

inline uint8_t LerpByte(int a, int b, double t) {
    int v = (int)std::lround((double)a + ((double)b - (double)a) * t);
    if (v < 0) v = 0;
    if (v > 255) v = 255;
    return (uint8_t)v;
}

inline uint8_t ScaleByte(int value, double factor) {
    int v = (int)std::lround((double)value * factor);
    if (v < 0) v = 0;
    if (v > 255) v = 255;
    return (uint8_t)v;
}

// Preserves custom #AARRGGBB transparency while applying a per-role alpha weight.
inline wu::Color WithScaledAlpha(wu::Color c, uint8_t targetAlpha) {
    return wu::ColorHelper::FromArgb(ScaleByte(targetAlpha, (double)c.A / 255.0), c.R, c.G, c.B);
}

wuxm::Brush CreateLiquidGlassFillBrush(wu::Color baseColor, int glassLevel) {
    if (glassLevel <= 0) {
        return wuxm::SolidColorBrush(baseColor);
    }

    double t = (double)glassLevel / 100.0; // 0 = solid, 1 = ultra crystal-clear liquid glass
    double clearCurve = std::pow(t, 0.72);
    double alphaScale = (double)baseColor.A / 255.0;
    // Ultra-clear glass core with tight corner catchlights so high liquidGlass (80..100)
    // stays genuinely crystal-transparent instead of milky frosted.
    uint8_t a0 = ScaleByte(LerpByte(255, 52, t), alphaScale);
    uint8_t a1 = ScaleByte(LerpByte(255, 4, clearCurve), alphaScale);
    uint8_t a2 = ScaleByte(LerpByte(255, 8, clearCurve), alphaScale);
    uint8_t a3 = ScaleByte(LerpByte(255, 40, t), alphaScale);

    uint8_t rHi = LerpByte(baseColor.R, 255, 0.55 * t);
    uint8_t gHi = LerpByte(baseColor.G, 255, 0.55 * t);
    uint8_t bHi = LerpByte(baseColor.B, 255, 0.55 * t);

    wuxm::LinearGradientBrush grad;
    grad.StartPoint({ 0.0f, 0.0f });
    grad.EndPoint({ 1.0f, 1.0f });

    wuxm::GradientStop s0;
    s0.Offset(0.0);
    s0.Color(wu::ColorHelper::FromArgb(a0, rHi, gHi, bHi));

    wuxm::GradientStop s1;
    s1.Offset(0.18);
    s1.Color(wu::ColorHelper::FromArgb(a1, baseColor.R, baseColor.G, baseColor.B));

    wuxm::GradientStop s2;
    s2.Offset(0.82);
    s2.Color(wu::ColorHelper::FromArgb(a2, baseColor.R, baseColor.G, baseColor.B));

    wuxm::GradientStop s3;
    s3.Offset(1.0);
    s3.Color(wu::ColorHelper::FromArgb(a3, rHi, gHi, bHi));

    grad.GradientStops().Append(s0);
    grad.GradientStops().Append(s1);
    grad.GradientStops().Append(s2);
    grad.GradientStops().Append(s3);
    return grad;
}

wuxm::Brush CreateLiquidGlassRimBrush(wu::Color baseColor, int glassLevel) {
    double t = (double)glassLevel / 100.0;
    double alphaScale = (double)baseColor.A / 255.0;
    uint8_t rHi = LerpByte(baseColor.R, 255, 0.90);
    uint8_t gHi = LerpByte(baseColor.G, 255, 0.90);
    uint8_t bHi = LerpByte(baseColor.B, 255, 0.90);

    uint8_t aTop = ScaleByte(std::clamp((int)std::lround(180.0 + 75.0 * t), 0, 255), alphaScale);
    uint8_t aMid = ScaleByte(std::clamp((int)std::lround(24.0 + 26.0 * t), 0, 72), alphaScale);
    uint8_t aBot = ScaleByte(std::clamp((int)std::lround(130.0 + 90.0 * t), 0, 225), alphaScale);

    wuxm::LinearGradientBrush rim;
    rim.StartPoint({ 0.0f, 0.0f });
    rim.EndPoint({ 1.0f, 1.0f });

    wuxm::GradientStop s0;
    s0.Offset(0.0);
    s0.Color(wu::ColorHelper::FromArgb(aTop, rHi, gHi, bHi));

    wuxm::GradientStop s1;
    s1.Offset(0.45);
    s1.Color(wu::ColorHelper::FromArgb(aMid, baseColor.R, baseColor.G, baseColor.B));

    wuxm::GradientStop s2;
    s2.Offset(1.0);
    s2.Color(wu::ColorHelper::FromArgb(aBot, rHi, gHi, bHi));

    rim.GradientStops().Append(s0);
    rim.GradientStops().Append(s1);
    rim.GradientStops().Append(s2);
    return rim;
}

// Soft luminous inner bevel brush rendered inside the vector-clipped glass container
// so curved glyph edges show delicate lens-edge refraction without clouding the clear core.
wuc::CompositionBrush CreateLiquidGlassInnerBevelBrush(
    wuc::Compositor const& compositor,
    wu::Color baseColor,
    int glassLevel)
{
    double t = (double)glassLevel / 100.0;
    double alphaScale = (double)baseColor.A / 255.0;
    uint8_t rHi = LerpByte(baseColor.R, 255, 0.92);
    uint8_t gHi = LerpByte(baseColor.G, 255, 0.92);
    uint8_t bHi = LerpByte(baseColor.B, 255, 0.92);

    uint8_t aTop = ScaleByte((int)std::lround(24.0 + 30.0 * t), alphaScale);
    uint8_t aBot = ScaleByte((int)std::lround(16.0 + 24.0 * t), alphaScale);

    auto grad = compositor.CreateLinearGradientBrush();
    grad.MappingMode(wuc::CompositionMappingMode::Relative);
    grad.StartPoint({ 0.0f, 0.0f });
    grad.EndPoint({ 1.0f, 1.0f });
    grad.ColorStops().Append(compositor.CreateColorGradientStop(0.0f, wu::ColorHelper::FromArgb(aTop, rHi, gHi, bHi)));
    grad.ColorStops().Append(compositor.CreateColorGradientStop(0.45f, wu::ColorHelper::FromArgb(0, baseColor.R, baseColor.G, baseColor.B)));
    grad.ColorStops().Append(compositor.CreateColorGradientStop(1.0f, wu::ColorHelper::FromArgb(aBot, rHi, gHi, bHi)));
    return grad;
}

wuc::CompositionBrush CreateBlurredBackdropBrush(wuc::Compositor const& compositor, int glassLevel) {
    if (g_sharedGlass.glassBackdropBrush &&
        g_sharedGlass.glassCompositor == compositor &&
        g_sharedGlass.glassLevel == glassLevel) {
        return g_sharedGlass.glassBackdropBrush;
    }

    float t = (float)glassLevel / 100.0f;
    // Crystal-clear optical liquid glass: light-to-medium blur + vibrant color refraction +
    // minimal luminance lift so high glassLevel stays ultra-transparent instead of milky white.
    float blurRadius = 1.6f + 4.4f * t;
    float saturation = 1.15f + 0.35f * t;
    float rgbGain = 1.02f + 0.05f * t;
    float rgbLift = 0.004f + 0.008f * t;

    wuc::CompositionBrush result{ nullptr };
    bool builtFullEffect = false;

    try {
        wuc::CompositionEffectSourceParameter sourceParam(L"Backdrop");
        auto blurEffect = winrt::make<GlassGaussianBlurEffect>(blurRadius, sourceParam);
        auto satEffect = winrt::make<GlassSaturationEffect>(saturation, blurEffect);
        auto toneEffect = winrt::make<GlassColorMatrixEffect>(rgbGain, rgbLift, satEffect);
        auto factory = compositor.CreateEffectFactory(toneEffect);
        if (factory) {
            auto effectBrush = factory.CreateBrush();
            if (effectBrush) {
                effectBrush.SetSourceParameter(L"Backdrop", compositor.CreateBackdropBrush());
                result = effectBrush;
                builtFullEffect = true;
            }
        }
    } catch (...) {
        Wh_Log(L"Liquid Glass 3-stage D2D1 effect graph unavailable; trying 2-stage blur+saturation.");
    }

    if (!result) {
        try {
            wuc::CompositionEffectSourceParameter sourceParam(L"Backdrop");
            auto blurEffect = winrt::make<GlassGaussianBlurEffect>(blurRadius, sourceParam);
            auto satEffect = winrt::make<GlassSaturationEffect>(saturation, blurEffect);
            auto factory = compositor.CreateEffectFactory(satEffect);
            if (factory) {
                auto effectBrush = factory.CreateBrush();
                if (effectBrush) {
                    effectBrush.SetSourceParameter(L"Backdrop", compositor.CreateBackdropBrush());
                    result = effectBrush;
                    builtFullEffect = true;
                }
            }
        } catch (...) {
            Wh_Log(L"Liquid Glass D2D1 effect graph unavailable; falling back to uncached raw backdrop.");
        }
    }

    if (!result) {
        try {
            // Do NOT permanently cache raw fallback so transient DComp failures can self-recover
            return compositor.CreateBackdropBrush();
        } catch (...) {
            return nullptr;
        }
    }

    if (builtFullEffect) {
        g_sharedGlass.glassCompositor = compositor;
        g_sharedGlass.glassBackdropBrush = result;
        g_sharedGlass.glassLevel = glassLevel;
    }
    return result;
}

wuc::CompositionBrush CreateCapsuleBackdropBrush(wuc::Compositor const& compositor) {
    if (g_sharedGlass.capsuleBackdropBrush && g_sharedGlass.capsuleCompositor == compositor) {
        return g_sharedGlass.capsuleBackdropBrush;
    }

    wuc::CompositionBrush result{ nullptr };
    bool builtEffect = false;
    try {
        wuc::CompositionEffectSourceParameter sourceParam(L"Backdrop");
        auto blurEffect = winrt::make<GlassGaussianBlurEffect>(10.0f, sourceParam);
        auto satEffect = winrt::make<GlassSaturationEffect>(1.25f, blurEffect);
        auto factory = compositor.CreateEffectFactory(satEffect);
        if (factory) {
            auto effectBrush = factory.CreateBrush();
            if (effectBrush) {
                effectBrush.SetSourceParameter(L"Backdrop", compositor.CreateBackdropBrush());
                result = effectBrush;
                builtEffect = true;
            }
        }
    } catch (...) {}

    if (!result) {
        try {
            return compositor.CreateBackdropBrush();
        } catch (...) {
            return nullptr;
        }
    }

    if (builtEffect) {
        g_sharedGlass.capsuleCompositor = compositor;
        g_sharedGlass.capsuleBackdropBrush = result;
    }
    return result;
}

void AttachFrostedCapsuleBackdrop(wuxc::Grid& hostGrid, float cornerRadius) {
    if (!hostGrid) return;
    hostGrid.IsHitTestVisible(false);

    try {
        auto hostVisual = wuxh::ElementCompositionPreview::GetElementVisual(hostGrid);
        auto compositor = hostVisual.Compositor();
        auto backdrop = CreateCapsuleBackdropBrush(compositor);
        if (!backdrop) return;

        auto clipGeom = compositor.CreateRoundedRectangleGeometry();
        clipGeom.CornerRadius({ cornerRadius, cornerRadius });
        float initW = (float)hostGrid.ActualWidth();
        float initH = (float)hostGrid.ActualHeight();
        if (initW > 0.0f && initH > 0.0f) {
            clipGeom.Size({ initW, initH });
        }

        auto sprite = compositor.CreateSpriteVisual();
        sprite.RelativeSizeAdjustment({ 1.0f, 1.0f });
        sprite.Brush(backdrop);
        sprite.Clip(compositor.CreateGeometricClip(clipGeom));

        wuxh::ElementCompositionPreview::SetElementChildVisual(hostGrid, sprite);

        auto token = hostGrid.SizeChanged(
            [clipGeom](winrt::Windows::Foundation::IInspectable const&, wux::SizeChangedEventArgs const& args) {
                try {
                    auto sz = args.NewSize();
                    clipGeom.Size({ sz.Width, sz.Height });
                } catch (...) {}
            });

        if (!g_sharedGlass.capsuleHosts) {
            g_sharedGlass.capsuleHosts.emplace();
        }
        g_sharedGlass.capsuleHosts->push_back(CapsuleGlassHost{ hostGrid, clipGeom, sprite, token });
    } catch (...) {
        Wh_Log(L"Failed to attach frosted capsule backdrop.");
    }
}

void DetachGlassClipLayer(GlassClipLayer& layer) {
    if (layer.bevelShape) {
        try {
            layer.bevelShape.Geometry(nullptr);
            layer.bevelShape.StrokeBrush(nullptr);
        } catch (...) {}
        layer.bevelShape = nullptr;
    }
    if (layer.bevelVisual) {
        try { layer.bevelVisual.Shapes().Clear(); } catch (...) {}
        layer.bevelVisual = nullptr;
    }
    if (layer.backdropVisual) {
        try { layer.backdropVisual.Brush(nullptr); } catch (...) {}
        layer.backdropVisual = nullptr;
    }
    if (layer.clipContainer) {
        try {
            layer.clipContainer.Clip(nullptr);
            layer.clipContainer.Children().RemoveAll();
        } catch (...) {}
        layer.clipContainer = nullptr;
    }
}

GlassClipLayer BuildGlassClipLayer(
    wuc::Compositor const& compositor,
    wuc::CompositionBrush const& backdrop,
    float backdropOpacity,
    wu::Color color,
    int glassLevel,
    float bevelThickness)
{
    GlassClipLayer layer;
    float layerAlpha = std::clamp((float)color.A / 255.0f, 0.0f, 1.0f);

    auto clipContainer = compositor.CreateContainerVisual();
    clipContainer.RelativeSizeAdjustment({ 1.0f, 1.0f });
    clipContainer.Opacity(layerAlpha);
    // Start hidden until UpdateGlassClipLayerGeometry assigns a valid vector clip,
    // so a full unclipped backdrop rectangle can never flash on build or failure.
    clipContainer.IsVisible(false);

    if (backdrop) {
        auto bdVis = compositor.CreateSpriteVisual();
        bdVis.RelativeSizeAdjustment({ 1.0f, 1.0f });
        bdVis.Opacity(backdropOpacity);
        bdVis.Brush(backdrop);
        clipContainer.Children().InsertAtBottom(bdVis);
        layer.backdropVisual = bdVis;
    }

    if (bevelThickness > 0.2f) {
        auto bevelVis = compositor.CreateShapeVisual();
        auto bevelShape = compositor.CreateSpriteShape();
        bevelShape.StrokeBrush(CreateLiquidGlassInnerBevelBrush(compositor, color, glassLevel));
        bevelShape.StrokeThickness(bevelThickness);
        bevelShape.StrokeLineJoin(wuc::CompositionStrokeLineJoin::Round);
        bevelVis.Shapes().Append(bevelShape);
        clipContainer.Children().InsertAtTop(bevelVis);
        layer.bevelVisual = bevelVis;
        layer.bevelShape = bevelShape;
    }

    layer.clipContainer = clipContainer;
    return layer;
}

void HideGlassClipLayer(GlassClipLayer& layer) {
    if (layer.clipContainer) {
        layer.clipContainer.IsVisible(false);
        layer.clipContainer.Clip(nullptr);
    }
    if (layer.bevelShape) {
        layer.bevelShape.Geometry(nullptr);
    }
}

void UpdateGlassClipLayerGeometry(
    wuc::Compositor const& compositor,
    GlassClipLayer& layer,
    wuc::CompositionPathGeometry const& compGeom,
    float width,
    float height)
{
    if (!layer.clipContainer || !compGeom) {
        HideGlassClipLayer(layer);
        return;
    }
    layer.clipContainer.Clip(compositor.CreateGeometricClip(compGeom));
    layer.clipContainer.IsVisible(true);
    if (layer.bevelVisual && layer.bevelShape) {
        layer.bevelVisual.Size({ width, height });
        layer.bevelShape.Geometry(compGeom);
    }
}

void DetachUnifiedGlassHost(UnifiedGlassHost& gh) {
    if (gh.dropShadow) {
        try { gh.dropShadow.Mask(nullptr); } catch (...) {}
        gh.dropShadow = nullptr;
    }
    if (gh.shadowMaskBrush) {
        try { gh.shadowMaskBrush.Surface(nullptr); } catch (...) {}
        gh.shadowMaskBrush = nullptr;
    }
    if (gh.shadowMaskSurface) {
        try { gh.shadowMaskSurface.SourceVisual(nullptr); } catch (...) {}
        gh.shadowMaskSurface = nullptr;
    }
    if (gh.shadowMaskShape) {
        try {
            gh.shadowMaskShape.Geometry(nullptr);
            gh.shadowMaskShape.FillBrush(nullptr);
        } catch (...) {}
        gh.shadowMaskShape = nullptr;
    }
    if (gh.shadowMaskShapeVisual) {
        try { gh.shadowMaskShapeVisual.Shapes().Clear(); } catch (...) {}
        gh.shadowMaskShapeVisual = nullptr;
    }
    if (gh.shadowVisual) {
        try {
            gh.shadowVisual.Shadow(nullptr);
            gh.shadowVisual.Clip(nullptr);
            gh.shadowVisual.Brush(nullptr);
        } catch (...) {}
        gh.shadowVisual = nullptr;
    }
    DetachGlassClipLayer(gh.primaryLayer);
    DetachGlassClipLayer(gh.secondaryLayer);
    if (gh.rootVisual) {
        try { gh.rootVisual.Children().RemoveAll(); } catch (...) {}
        gh.rootVisual = nullptr;
    }
    if (gh.host) {
        try {
            wuxh::ElementCompositionPreview::SetElementChildVisual(gh.host, nullptr);
        } catch (...) {}
        gh.host = nullptr;
    }
    gh.compositor = nullptr;
    gh = UnifiedGlassHost{};
}

winrt::com_ptr<ID2D1Factory> GetSharedD2D1Factory();

// Builds an excluded outer-rect geometry (outerRect \ glyphGeom) so DropShadow
// never draws behind the translucent glass interior and never darkens BackdropBrush.
winrt::com_ptr<ID2D1PathGeometry> BuildCutoutShadowGeometry(
    ID2D1Factory* d2dFactory,
    ID2D1Geometry* glyphGeom,
    float width,
    float height,
    float shadowBlur)
{
    if (!d2dFactory || !glyphGeom) return nullptr;
    float pad = std::max(48.0f, shadowBlur * 3.5f + 24.0f);
    D2D1_RECT_F outerRect{ -pad, -pad, width + pad, height + pad };

    winrt::com_ptr<ID2D1RectangleGeometry> rectGeom;
    if (FAILED(d2dFactory->CreateRectangleGeometry(&outerRect, rectGeom.put())) || !rectGeom) {
        return nullptr;
    }

    winrt::com_ptr<ID2D1PathGeometry> cutout;
    if (FAILED(d2dFactory->CreatePathGeometry(cutout.put())) || !cutout) {
        return nullptr;
    }

    winrt::com_ptr<ID2D1GeometrySink> sink;
    if (FAILED(cutout->Open(sink.put())) || !sink) {
        return nullptr;
    }

    HRESULT hrCombine = rectGeom->CombineWithGeometry(
        glyphGeom, D2D1_COMBINE_MODE_EXCLUDE, nullptr, sink.get());
    HRESULT hrClose = sink->Close();
    if (FAILED(hrCombine) || FAILED(hrClose)) {
        return nullptr;
    }
    return cutout;
}

UnifiedGlassHost CreateUnifiedGlassHost(
    wuxc::Grid& hostGrid,
    int glassLevel,
    bool showShadow,
    wu::Color primaryColor,
    float primaryBevelThickness,
    float shadowBlur = 18.0f,
    float shadowOffsetY = 4.0f,
    bool hasSecondaryLayer = false,
    wu::Color secondaryColor = wu::Colors::White(),
    float secondaryBevelThickness = 3.0f)
{
    UnifiedGlassHost gh;
    gh.glassLevel = glassLevel;
    gh.showShadow = showShadow;
    gh.shadowBlur = shadowBlur;

    if (!hostGrid || (glassLevel <= 0 && !showShadow)) {
        return gh;
    }
    hostGrid.IsHitTestVisible(false);

    try {
        auto hostVisual = wuxh::ElementCompositionPreview::GetElementVisual(hostGrid);
        auto compositor = hostVisual.Compositor();
        auto root = compositor.CreateContainerVisual();
        root.RelativeSizeAdjustment({ 1.0f, 1.0f });

        gh.host = hostGrid;
        gh.compositor = compositor;
        gh.rootVisual = root;

        if (showShadow) {
            auto maskShapeVis = compositor.CreateShapeVisual();
            auto maskShape = compositor.CreateSpriteShape();
            maskShape.FillBrush(compositor.CreateColorBrush(wu::Colors::White()));
            maskShapeVis.Shapes().Append(maskShape);

            auto visualSurface = compositor.CreateVisualSurface();
            visualSurface.SourceVisual(maskShapeVis);

            auto surfaceBrush = compositor.CreateSurfaceBrush(visualSurface);
            surfaceBrush.Stretch(wuc::CompositionStretch::None);
            surfaceBrush.HorizontalAlignmentRatio(0.0f);
            surfaceBrush.VerticalAlignmentRatio(0.0f);

            auto dropShadow = compositor.CreateDropShadow();
            dropShadow.Color(wu::ColorHelper::FromArgb(160, 0, 0, 0));
            dropShadow.BlurRadius(shadowBlur);
            dropShadow.Opacity(0.85f);
            dropShadow.Offset({ 0.0f, shadowOffsetY, 0.0f });
            dropShadow.Mask(surfaceBrush);

            auto shadowVis = compositor.CreateSpriteVisual();
            shadowVis.RelativeSizeAdjustment({ 1.0f, 1.0f });
            shadowVis.Shadow(dropShadow);
            root.Children().InsertAtBottom(shadowVis);

            gh.shadowMaskShapeVisual = maskShapeVis;
            gh.shadowMaskShape = maskShape;
            gh.shadowMaskSurface = visualSurface;
            gh.shadowMaskBrush = surfaceBrush;
            gh.dropShadow = dropShadow;
            gh.shadowVisual = shadowVis;
        }

        if (glassLevel > 0) {
            float t = (float)glassLevel / 100.0f;
            float backdropOpacity = std::clamp(0.42f + 0.36f * t, 0.0f, 0.78f);
            auto backdrop = CreateBlurredBackdropBrush(compositor, glassLevel);

            gh.primaryLayer = BuildGlassClipLayer(
                compositor, backdrop, backdropOpacity, primaryColor, glassLevel, primaryBevelThickness);
            root.Children().InsertAtTop(gh.primaryLayer.clipContainer);

            if (hasSecondaryLayer) {
                gh.secondaryLayer = BuildGlassClipLayer(
                    compositor, backdrop, backdropOpacity, secondaryColor, glassLevel, secondaryBevelThickness);
                root.Children().InsertAtTop(gh.secondaryLayer.clipContainer);
            }
        }

        wuxh::ElementCompositionPreview::SetElementChildVisual(hostGrid, root);
    } catch (...) {
        Wh_Log(L"Failed to create Unified Liquid Glass Composition host.");
        DetachUnifiedGlassHost(gh);
    }

    return gh;
}

void UpdateUnifiedGlassGeometry(
    UnifiedGlassHost& gh,
    winrt::com_ptr<ID2D1Geometry> const& primaryGeom,
    float width,
    float height,
    winrt::com_ptr<ID2D1Geometry> const& secondaryGeom = nullptr,
    winrt::com_ptr<ID2D1Geometry> const& combinedShadowGeom = nullptr)
{
    if (!gh.compositor || !gh.rootVisual || !primaryGeom || width <= 0.0f || height <= 0.0f) {
        return;
    }

    try {
        auto makeCompPathGeom = [&](winrt::com_ptr<ID2D1Geometry> const& d2dGeom) -> wuc::CompositionPathGeometry {
            if (!d2dGeom) return nullptr;
            auto src = winrt::make<D2DGeometrySource>(d2dGeom);
            wuc::CompositionPath compPath(src);
            return gh.compositor.CreatePathGeometry(compPath);
        };

        auto primaryCompGeom = makeCompPathGeom(primaryGeom);
        if (!primaryCompGeom) return;

        auto shadowD2D = combinedShadowGeom ? combinedShadowGeom : primaryGeom;
        auto shadowCompGeom = combinedShadowGeom ? makeCompPathGeom(combinedShadowGeom) : primaryCompGeom;

        if (gh.showShadow && gh.shadowMaskShapeVisual && gh.shadowMaskShape && gh.shadowMaskSurface) {
            gh.shadowMaskShapeVisual.Size({ width, height });
            gh.shadowMaskSurface.SourceSize({ width, height });
            gh.shadowMaskShape.Geometry(shadowCompGeom);

            if (gh.shadowVisual) {
                wuc::CompositionClip newClip{ nullptr };
                if (gh.glassLevel > 0) {
                    if (auto cutoutD2D = BuildCutoutShadowGeometry(
                            GetSharedD2D1Factory().get(), shadowD2D.get(), width, height, gh.shadowBlur)) {
                        if (auto cutoutCompGeom = makeCompPathGeom(cutoutD2D)) {
                            newClip = gh.compositor.CreateGeometricClip(cutoutCompGeom);
                        }
                    }
                }
                gh.shadowVisual.Clip(newClip);
            }
        }

        if (gh.glassLevel > 0 && gh.primaryLayer.clipContainer) {
            UpdateGlassClipLayerGeometry(gh.compositor, gh.primaryLayer, primaryCompGeom, width, height);

            if (gh.secondaryLayer.clipContainer) {
                auto secondaryCompGeom = secondaryGeom ? makeCompPathGeom(secondaryGeom) : wuc::CompositionPathGeometry{ nullptr };
                if (secondaryCompGeom) {
                    UpdateGlassClipLayerGeometry(gh.compositor, gh.secondaryLayer, secondaryCompGeom, width, height);
                } else {
                    HideGlassClipLayer(gh.secondaryLayer);
                }
            }
        }
    } catch (...) {
        Wh_Log(L"Failed to update Unified Liquid Glass vector geometry.");
    }
}

// ---------------------------------------------------------------------------
// DirectWrite Vector Glyph-to-PathGeometry Engine
// Converts any installed Windows font's glyphs into cached vector outlines
// (supporting Win32 sub-family names like "Segoe UI Light" and variable font
// wght axes via DirectWrite 3 / IDWriteFontFace5) for Sonoma & Vertical Clocks.
// ---------------------------------------------------------------------------

winrt::com_ptr<IDWriteFactory> GetSharedDWriteFactory() {
    if (g_sharedDWriteFactory) return g_sharedDWriteFactory;
    winrt::com_ptr<IDWriteFactory> factory;
    HRESULT hr = DWriteCreateFactory(
        DWRITE_FACTORY_TYPE_SHARED,
        __uuidof(IDWriteFactory),
        reinterpret_cast<IUnknown**>(factory.put()));
    if (SUCCEEDED(hr) && factory) {
        g_sharedDWriteFactory = factory;
    }
    return g_sharedDWriteFactory;
}

winrt::com_ptr<ID2D1Factory> GetSharedD2D1Factory() {
    if (g_sharedD2D1Factory) return g_sharedD2D1Factory;
    winrt::com_ptr<ID2D1Factory> factory;
    HRESULT hr = D2D1CreateFactory(
        D2D1_FACTORY_TYPE_MULTI_THREADED,
        __uuidof(ID2D1Factory),
        nullptr,
        reinterpret_cast<void**>(factory.put()));
    if (SUCCEEDED(hr) && factory) {
        g_sharedD2D1Factory = factory;
    }
    return g_sharedD2D1Factory;
}

inline int GlassGlyphIndex(wchar_t ch) {
    if (ch >= L'0' && ch <= L'9') return (int)(ch - L'0');
    if (ch == L':') return 10;
    return -1;
}

inline double ComputeAdaptiveRimThickness(double emSize, uint16_t weight) {
    double weightScale = 1.0;
    if (weight <= 200) weightScale = 0.56;      // Thin / ExtraLight
    else if (weight <= 350) weightScale = 0.76; // Light / SemiLight
    else if (weight <= 450) weightScale = 0.92; // Regular
    return std::clamp(emSize * 0.011 * weightScale, 0.85, 2.1);
}

struct OutlinePlacement {
    const CachedGlyphOutline* outline = nullptr;
    float dx = 0.0f;
    float dy = 0.0f;
};

class CachedContourSink final : public IDWriteGeometrySink {
public:
    explicit CachedContourSink(CachedGlyphOutline& target) : m_target(target) {}

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObject) override {
        if (!ppvObject) return E_POINTER;
        if (riid == __uuidof(IUnknown) ||
            riid == __uuidof(ID2D1SimplifiedGeometrySink) ||
            riid == __uuidof(IDWriteGeometrySink)) {
            *ppvObject = static_cast<IDWriteGeometrySink*>(this);
            return S_OK;
        }
        *ppvObject = nullptr;
        return E_NOINTERFACE;
    }

    ULONG STDMETHODCALLTYPE AddRef() override { return 1; }
    ULONG STDMETHODCALLTYPE Release() override { return 1; }

    void STDMETHODCALLTYPE SetFillMode(D2D1_FILL_MODE fillMode) noexcept override {
        m_target.windingNonzero = (fillMode == D2D1_FILL_MODE_WINDING);
    }

    void STDMETHODCALLTYPE SetSegmentFlags(D2D1_PATH_SEGMENT) noexcept override {}

    void STDMETHODCALLTYPE BeginFigure(D2D1_POINT_2F startPoint, D2D1_FIGURE_BEGIN figureBegin) noexcept override {
        if (m_failed) return;
        try {
            m_hasFigure = true;
            m_current = CachedFigure{};
            m_current.startX = startPoint.x;
            m_current.startY = startPoint.y;
            m_current.isFilled = (figureBegin == D2D1_FIGURE_BEGIN_FILLED);
        } catch (...) {
            m_failed = true;
            m_hasFigure = false;
        }
    }

    void STDMETHODCALLTYPE AddLines(const D2D1_POINT_2F* points, UINT32 pointsCount) noexcept override {
        if (m_failed || !m_hasFigure || !points) return;
        try {
            for (UINT32 i = 0; i < pointsCount; ++i) {
                CachedSeg s;
                s.type = 0;
                s.x1 = points[i].x;
                s.y1 = points[i].y;
                m_current.segs.push_back(s);
            }
        } catch (...) {
            m_failed = true;
        }
    }

    void STDMETHODCALLTYPE AddBeziers(const D2D1_BEZIER_SEGMENT* beziers, UINT32 beziersCount) noexcept override {
        if (m_failed || !m_hasFigure || !beziers) return;
        try {
            for (UINT32 i = 0; i < beziersCount; ++i) {
                CachedSeg s;
                s.type = 2;
                s.x1 = beziers[i].point1.x;
                s.y1 = beziers[i].point1.y;
                s.x2 = beziers[i].point2.x;
                s.y2 = beziers[i].point2.y;
                s.x3 = beziers[i].point3.x;
                s.y3 = beziers[i].point3.y;
                m_current.segs.push_back(s);
            }
        } catch (...) {
            m_failed = true;
        }
    }

    void STDMETHODCALLTYPE EndFigure(D2D1_FIGURE_END figureEnd) noexcept override {
        if (!m_hasFigure) return;
        if (!m_failed) {
            try {
                m_current.isClosed = (figureEnd == D2D1_FIGURE_END_CLOSED);
                if (!m_current.segs.empty()) {
                    m_target.figures.push_back(std::move(m_current));
                }
            } catch (...) {
                m_failed = true;
            }
        }
        m_current = CachedFigure{};
        m_hasFigure = false;
    }

    HRESULT STDMETHODCALLTYPE Close() noexcept override {
        return m_failed ? E_OUTOFMEMORY : S_OK;
    }

    bool HasFailed() const noexcept { return m_failed; }

private:
    CachedGlyphOutline& m_target;
    CachedFigure m_current{};
    bool m_hasFigure = false;
    bool m_failed = false;
};

wuxm::PathGeometry BuildXamlPathGeometryForRule(
    const std::vector<OutlinePlacement>& items,
    bool targetWinding,
    bool filterByRule)
{
    wuxm::PathGeometry geom;
    geom.FillRule(targetWinding ? wuxm::FillRule::Nonzero : wuxm::FillRule::EvenOdd);

    auto figs = geom.Figures();
    for (const auto& item : items) {
        if (!item.outline || !item.outline->valid) continue;
        if (filterByRule && item.outline->windingNonzero != targetWinding) continue;
        float dx = item.dx;
        float dy = item.dy;
        for (const auto& cf : item.outline->figures) {
            wuxm::PathFigure fig;
            fig.StartPoint({ cf.startX + dx, cf.startY + dy });
            fig.IsFilled(cf.isFilled);
            fig.IsClosed(cf.isClosed);
            auto segs = fig.Segments();
            for (const auto& cs : cf.segs) {
                if (cs.type == 0) {
                    wuxm::LineSegment seg;
                    seg.Point({ cs.x1 + dx, cs.y1 + dy });
                    segs.Append(seg);
                } else if (cs.type == 1) {
                    wuxm::QuadraticBezierSegment seg;
                    seg.Point1({ cs.x1 + dx, cs.y1 + dy });
                    seg.Point2({ cs.x2 + dx, cs.y2 + dy });
                    segs.Append(seg);
                } else {
                    wuxm::BezierSegment seg;
                    seg.Point1({ cs.x1 + dx, cs.y1 + dy });
                    seg.Point2({ cs.x2 + dx, cs.y2 + dy });
                    seg.Point3({ cs.x3 + dx, cs.y3 + dy });
                    segs.Append(seg);
                }
            }
            figs.Append(fig);
        }
    }
    return geom;
}

wuxm::Geometry BuildXamlGeometryFromPlacements(const std::vector<OutlinePlacement>& items) {
    bool hasNonzero = false;
    bool hasEvenOdd = false;
    for (const auto& item : items) {
        if (!item.outline || !item.outline->valid) continue;
        if (item.outline->windingNonzero) hasNonzero = true;
        else hasEvenOdd = true;
    }
    if (hasNonzero && hasEvenOdd) {
        wuxm::GeometryGroup group;
        group.FillRule(wuxm::FillRule::Nonzero);
        group.Children().Append(BuildXamlPathGeometryForRule(items, true, true));
        group.Children().Append(BuildXamlPathGeometryForRule(items, false, true));
        return group;
    }
    return BuildXamlPathGeometryForRule(items, !hasEvenOdd, false);
}

wuxm::Geometry BuildXamlGeometryFromOutline(const CachedGlyphOutline& outline, float dx, float dy) {
    std::vector<OutlinePlacement> single = { { &outline, dx, dy } };
    return BuildXamlGeometryFromPlacements(single);
}

winrt::com_ptr<ID2D1PathGeometry> BuildD2DPathGeometryForRule(
    ID2D1Factory* d2dFactory,
    const std::vector<OutlinePlacement>& items,
    bool targetWinding,
    bool filterByRule)
{
    winrt::com_ptr<ID2D1PathGeometry> pathGeom;
    if (FAILED(d2dFactory->CreatePathGeometry(pathGeom.put())) || !pathGeom) {
        return nullptr;
    }

    winrt::com_ptr<ID2D1GeometrySink> sink;
    if (FAILED(pathGeom->Open(sink.put())) || !sink) {
        return nullptr;
    }

    sink->SetFillMode(targetWinding ? D2D1_FILL_MODE_WINDING : D2D1_FILL_MODE_ALTERNATE);

    for (const auto& item : items) {
        if (!item.outline || !item.outline->valid) continue;
        if (filterByRule && item.outline->windingNonzero != targetWinding) continue;
        float dx = item.dx;
        float dy = item.dy;
        for (const auto& cf : item.outline->figures) {
            float curX = cf.startX + dx;
            float curY = cf.startY + dy;
            sink->BeginFigure(
                D2D1_POINT_2F{ curX, curY },
                cf.isFilled ? D2D1_FIGURE_BEGIN_FILLED : D2D1_FIGURE_BEGIN_HOLLOW);
            for (const auto& cs : cf.segs) {
                if (cs.type == 0) {
                    float nx = cs.x1 + dx;
                    float ny = cs.y1 + dy;
                    sink->AddLine(D2D1_POINT_2F{ nx, ny });
                    curX = nx;
                    curY = ny;
                } else if (cs.type == 1) {
                    // Exact degree elevation from quadratic (cur, q1, p2) to cubic Bézier
                    float q1x = cs.x1 + dx;
                    float q1y = cs.y1 + dy;
                    float p2x = cs.x2 + dx;
                    float p2y = cs.y2 + dy;
                    D2D1_BEZIER_SEGMENT cb{
                        D2D1_POINT_2F{ curX + (2.0f / 3.0f) * (q1x - curX), curY + (2.0f / 3.0f) * (q1y - curY) },
                        D2D1_POINT_2F{ p2x + (2.0f / 3.0f) * (q1x - p2x), p2y + (2.0f / 3.0f) * (q1y - p2y) },
                        D2D1_POINT_2F{ p2x, p2y }
                    };
                    sink->AddBezier(&cb);
                    curX = p2x;
                    curY = p2y;
                } else {
                    D2D1_BEZIER_SEGMENT cb{
                        D2D1_POINT_2F{ cs.x1 + dx, cs.y1 + dy },
                        D2D1_POINT_2F{ cs.x2 + dx, cs.y2 + dy },
                        D2D1_POINT_2F{ cs.x3 + dx, cs.y3 + dy }
                    };
                    sink->AddBezier(&cb);
                    curX = cs.x3 + dx;
                    curY = cs.y3 + dy;
                }
            }
            sink->EndFigure(cf.isClosed ? D2D1_FIGURE_END_CLOSED : D2D1_FIGURE_END_OPEN);
        }
    }

    if (FAILED(sink->Close())) {
        return nullptr;
    }
    return pathGeom;
}

winrt::com_ptr<ID2D1Geometry> BuildD2DGeometryFromPlacements(
    ID2D1Factory* d2dFactory,
    const std::vector<OutlinePlacement>& items)
{
    if (!d2dFactory || items.empty()) return nullptr;

    bool hasNonzero = false;
    bool hasEvenOdd = false;
    for (const auto& item : items) {
        if (!item.outline || !item.outline->valid) continue;
        if (item.outline->windingNonzero) hasNonzero = true;
        else hasEvenOdd = true;
    }
    if (!hasNonzero && !hasEvenOdd) return nullptr;

    if (hasNonzero && hasEvenOdd) {
        auto gWinding = BuildD2DPathGeometryForRule(d2dFactory, items, true, true);
        auto gAlt = BuildD2DPathGeometryForRule(d2dFactory, items, false, true);
        if (gWinding && gAlt) {
            ID2D1Geometry* parts[2] = { gWinding.get(), gAlt.get() };
            winrt::com_ptr<ID2D1GeometryGroup> group;
            if (SUCCEEDED(d2dFactory->CreateGeometryGroup(
                    D2D1_FILL_MODE_WINDING, parts, 2, group.put())) && group) {
                return group.as<ID2D1Geometry>();
            }
        }
        return gWinding ? gWinding.as<ID2D1Geometry>() : gAlt.as<ID2D1Geometry>();
    }

    auto single = BuildD2DPathGeometryForRule(d2dFactory, items, hasNonzero, false);
    return single ? single.as<ID2D1Geometry>() : nullptr;
}

// Applies exact variable-font weight axis (preserving optical size `opsz` and other axes)
// so Segoe UI Variable Display ExtraLight/Thin and Bahnschrift match XAML TextBlock 1:1.
winrt::com_ptr<IDWriteFontFace> ApplyVariableFontWeightIfSupported(
    winrt::com_ptr<IDWriteFontFace> const& baseFace,
    uint16_t targetWeight)
{
    if (!baseFace) return nullptr;
    auto face5 = baseFace.try_as<IDWriteFontFace5>();
    if (!face5 || !face5->HasVariations()) {
        return baseFace;
    }

    winrt::com_ptr<IDWriteFontResource> resource;
    if (FAILED(face5->GetFontResource(resource.put())) || !resource) {
        return baseFace;
    }

    UINT32 axisCount = face5->GetFontAxisValueCount();
    std::vector<DWRITE_FONT_AXIS_VALUE> axes(axisCount);
    if (axisCount > 0 && FAILED(face5->GetFontAxisValues(axes.data(), axisCount))) {
        return baseFace;
    }

    bool foundWeight = false;
    for (auto& ax : axes) {
        if (ax.axisTag == DWRITE_FONT_AXIS_TAG_WEIGHT) {
            ax.value = (FLOAT)targetWeight;
            foundWeight = true;
            break;
        }
    }
    if (!foundWeight) {
        axes.push_back(DWRITE_FONT_AXIS_VALUE{ DWRITE_FONT_AXIS_TAG_WEIGHT, (FLOAT)targetWeight });
    }

    winrt::com_ptr<IDWriteFontFace5> varFace;
    if (SUCCEEDED(resource->CreateFontFace(
            DWRITE_FONT_SIMULATIONS_NONE,
            axes.data(),
            (UINT32)axes.size(),
            varFace.put())) && varFace) {
        return varFace.as<IDWriteFontFace>();
    }
    return baseFace;
}

// Resolves WSS families, Win32 GDI sub-family names (e.g. "Segoe UI Light"), and
// typographic family names via DirectWrite 3 IDWriteFontSet before legacy fallback.
winrt::com_ptr<IDWriteFontFace> ResolveDWriteFontFace(
    IDWriteFactory* factory,
    const wchar_t* fontFamilyName,
    uint16_t weight,
    bool preserveWin32FaceWeight = false)
{
    if (!factory) return nullptr;

    auto tryFontSet = [&](const wchar_t* name) -> winrt::com_ptr<IDWriteFontFace> {
        if (!name || !*name) return nullptr;
        winrt::com_ptr<IDWriteFactory3> factory3;
        if (FAILED(factory->QueryInterface(__uuidof(IDWriteFactory3), reinterpret_cast<void**>(factory3.put()))) || !factory3) {
            return nullptr;
        }
        winrt::com_ptr<IDWriteFontSet> fontSet;
        if (FAILED(factory3->GetSystemFontSet(fontSet.put())) || !fontSet) {
            return nullptr;
        }

        const DWRITE_FONT_PROPERTY_ID propIds[] = {
            DWRITE_FONT_PROPERTY_ID_WEIGHT_STRETCH_STYLE_FAMILY_NAME,
            DWRITE_FONT_PROPERTY_ID_WIN32_FAMILY_NAME,
            DWRITE_FONT_PROPERTY_ID_TYPOGRAPHIC_FAMILY_NAME
        };

        for (auto propId : propIds) {
            DWRITE_FONT_PROPERTY prop{ propId, name, L"" };
            winrt::com_ptr<IDWriteFontSet> matched;
            if (FAILED(fontSet->GetMatchingFonts(&prop, 1, matched.put())) || !matched) {
                continue;
            }
            UINT32 count = matched->GetFontCount();
            if (count == 0) continue;

            // Pick best matching normal-style, normal-stretch face closest to target weight
            winrt::com_ptr<IDWriteFontFace3> bestFace3;
            int bestScore = 1000000;
            for (UINT32 i = 0; i < count; ++i) {
                winrt::com_ptr<IDWriteFontFaceReference> ref;
                if (FAILED(matched->GetFontFaceReference(i, ref.put())) || !ref) continue;
                winrt::com_ptr<IDWriteFontFace3> face3;
                if (FAILED(ref->CreateFontFace(face3.put())) || !face3) continue;

                int stylePenalty = (face3->GetStyle() == DWRITE_FONT_STYLE_NORMAL) ? 0 : 10000;
                int stretchPenalty = std::abs((int)face3->GetStretch() - (int)DWRITE_FONT_STRETCH_NORMAL) * 500;
                int weightDiff = std::abs((int)face3->GetWeight() - (int)weight);
                int score = stylePenalty + stretchPenalty + weightDiff;
                if (score < bestScore) {
                    bestScore = score;
                    bestFace3 = std::move(face3);
                    if (score == 0) break;
                }
            }

            if (bestFace3) {
                winrt::com_ptr<IDWriteFontFace> baseFace = bestFace3.as<IDWriteFontFace>();
                bool isWin32Subfamily = (propId == DWRITE_FONT_PROPERTY_ID_WIN32_FAMILY_NAME);
                if (isWin32Subfamily && preserveWin32FaceWeight) {
                    return baseFace;
                }
                return ApplyVariableFontWeightIfSupported(baseFace, weight);
            }
        }
        return nullptr;
    };

    const wchar_t* candidates[] = {
        fontFamilyName,
        L"Segoe UI Variable Display",
        L"Segoe UI"
    };
    for (const wchar_t* name : candidates) {
        if (auto resolved = tryFontSet(name)) {
            return resolved;
        }
    }

    // Legacy WSS fallback
    winrt::com_ptr<IDWriteFontCollection> collection;
    if (FAILED(factory->GetSystemFontCollection(collection.put(), FALSE)) || !collection) {
        return nullptr;
    }

    UINT32 familyIndex = 0;
    BOOL exists = FALSE;
    for (const wchar_t* name : candidates) {
        if (!name || !*name) continue;
        if (SUCCEEDED(collection->FindFamilyName(name, &familyIndex, &exists)) && exists) {
            break;
        }
    }
    if (!exists) familyIndex = 0;

    winrt::com_ptr<IDWriteFontFamily> family;
    if (FAILED(collection->GetFontFamily(familyIndex, family.put())) || !family) {
        return nullptr;
    }

    winrt::com_ptr<IDWriteFont> font;
    if (FAILED(family->GetFirstMatchingFont(
            static_cast<DWRITE_FONT_WEIGHT>(weight),
            DWRITE_FONT_STRETCH_NORMAL,
            DWRITE_FONT_STYLE_NORMAL,
            font.put())) || !font) {
        return nullptr;
    }

    winrt::com_ptr<IDWriteFontFace> face;
    if (FAILED(font->CreateFontFace(face.put())) || !face) {
        return nullptr;
    }
    return ApplyVariableFontWeightIfSupported(face, weight);
}

DWriteFontContext CreateDWriteFontContext(
    const wchar_t* fontFamilyName,
    uint16_t weight,
    double emSize,
    int charSpacing = 0,
    bool preserveWin32FaceWeight = false)
{
    DWriteFontContext ctx;
    if (!std::isfinite(emSize) || emSize <= 0.0) return ctx;
    ctx.emSize = emSize;

    auto factory = GetSharedDWriteFactory();
    if (!factory) return ctx;

    ctx.fontFace = ResolveDWriteFontFace(factory.get(), fontFamilyName, weight, preserveWin32FaceWeight);
    if (!ctx.fontFace) return ctx;

    DWRITE_FONT_METRICS fm{};
    ctx.fontFace->GetMetrics(&fm);
    ctx.designUnitsPerEm = (fm.designUnitsPerEm > 0) ? (double)fm.designUnitsPerEm : 2048.0;
    double scale = ctx.emSize / ctx.designUnitsPerEm;

    ctx.capHeightDip = (fm.capHeight > 0 ? (double)fm.capHeight : (double)fm.ascent * 0.72) * scale;
    if (ctx.capHeightDip <= 1.0) {
        ctx.capHeightDip = ctx.emSize * 0.72;
    }
    ctx.padX = std::max(8.0, ctx.emSize * 0.08);
    ctx.padY = std::max(10.0, ctx.emSize * 0.10);
    ctx.slotH = ctx.capHeightDip + 2.0 * ctx.padY;
    ctx.baselineY = ctx.padY + ctx.capHeightDip;
    ctx.extraCharSpacingDip = (double)charSpacing * ctx.emSize / 1000.0;

    // Measure '0'..'9' for tabular advance and ':' for colon advance
    UINT32 digitCodepoints[10];
    UINT16 digitGlyphs[10]{};
    DWRITE_GLYPH_METRICS digitMetrics[10]{};
    for (int i = 0; i < 10; ++i) digitCodepoints[i] = (UINT32)(L'0' + i);
    if (SUCCEEDED(ctx.fontFace->GetGlyphIndices(digitCodepoints, 10, digitGlyphs)) &&
        SUCCEEDED(ctx.fontFace->GetDesignGlyphMetrics(digitGlyphs, 10, digitMetrics, FALSE))) {
        double maxAdv = 0.0;
        for (int i = 0; i < 10; ++i) {
            maxAdv = std::max(maxAdv, (double)digitMetrics[i].advanceWidth * scale);
        }
        ctx.tabularAdvanceDip = (maxAdv > 1.0) ? maxAdv : (ctx.emSize * 0.56);
    } else {
        ctx.tabularAdvanceDip = ctx.emSize * 0.56;
    }

    UINT32 colonCp = (UINT32)L':';
    UINT16 colonGlyph = 0;
    DWRITE_GLYPH_METRICS colonMetric{};
    if (SUCCEEDED(ctx.fontFace->GetGlyphIndices(&colonCp, 1, &colonGlyph)) &&
        SUCCEEDED(ctx.fontFace->GetDesignGlyphMetrics(&colonGlyph, 1, &colonMetric, FALSE)) &&
        colonMetric.advanceWidth > 0) {
        ctx.colonAdvanceDip = (double)colonMetric.advanceWidth * scale;
    } else {
        ctx.colonAdvanceDip = ctx.emSize * 0.25;
    }

    ctx.valid = true;
    return ctx;
}

// Extracts and caches a single glyph's clean Outline()-merged contours once per build,
// eliminating per-second DirectWrite/Direct2D geometry work when seconds are visible.
const CachedGlyphOutline& GetOrExtractDWriteGlyph(DWriteFontContext& ctx, wchar_t ch) {
    static const CachedGlyphOutline kEmpty{};
    int idx = GlassGlyphIndex(ch);
    if (!ctx.valid || !ctx.fontFace || idx < 0 || idx >= 11) return kEmpty;

    auto& entry = ctx.glyphCache[idx];
    if (entry.valid) return entry;

    UINT32 cp = (UINT32)ch;
    UINT16 gid = 0;
    if (FAILED(ctx.fontFace->GetGlyphIndices(&cp, 1, &gid)) || gid == 0) return kEmpty;

    DWRITE_GLYPH_METRICS gm{};
    double glyphAdvDip = (ch == L':') ? ctx.colonAdvanceDip : ctx.tabularAdvanceDip;
    if (SUCCEEDED(ctx.fontFace->GetDesignGlyphMetrics(&gid, 1, &gm, FALSE)) && gm.advanceWidth > 0) {
        glyphAdvDip = (double)gm.advanceWidth * ctx.emSize / ctx.designUnitsPerEm;
    }

    FLOAT adv = (FLOAT)glyphAdvDip;
    DWRITE_GLYPH_OFFSET go{ 0.0f, 0.0f };

    bool extracted = false;
    if (auto d2dFactory = GetSharedD2D1Factory()) {
        winrt::com_ptr<ID2D1PathGeometry> d2dPath;
        if (SUCCEEDED(d2dFactory->CreatePathGeometry(d2dPath.put())) && d2dPath) {
            winrt::com_ptr<ID2D1GeometrySink> d2dSink;
            if (SUCCEEDED(d2dPath->Open(d2dSink.put())) && d2dSink) {
                HRESULT hrGlyph = ctx.fontFace->GetGlyphRunOutline(
                    (FLOAT)ctx.emSize, &gid, &adv, &go, 1, FALSE, FALSE, d2dSink.get());
                HRESULT hrClose = d2dSink->Close();
                if (SUCCEEDED(hrGlyph) && SUCCEEDED(hrClose)) {
                    entry.figures.clear();
                    entry.windingNonzero = true;
                    CachedContourSink contourSink(entry);
                    HRESULT hrOutline = d2dPath->Outline(nullptr, &contourSink);
                    HRESULT hrSinkClose = contourSink.Close();
                    if (SUCCEEDED(hrOutline) && SUCCEEDED(hrSinkClose) &&
                        !contourSink.HasFailed() && !entry.figures.empty()) {
                        extracted = true;
                    }
                }
            }
        }
    }

    if (!extracted) {
        entry.figures.clear();
        entry.windingNonzero = true;
        CachedContourSink fallbackSink(entry);
        HRESULT hrFallback = ctx.fontFace->GetGlyphRunOutline(
            (FLOAT)ctx.emSize, &gid, &adv, &go, 1, FALSE, FALSE, &fallbackSink);
        HRESULT hrSinkClose = fallbackSink.Close();
        if (SUCCEEDED(hrFallback) && SUCCEEDED(hrSinkClose) &&
            !fallbackSink.HasFailed() && !entry.figures.empty()) {
            extracted = true;
        }
    }

    if (!extracted) {
        entry.figures.clear();
        entry.valid = false;
        return kEmpty;
    }

    entry.glyphAdvDip = glyphAdvDip;
    entry.valid = true;
    return entry;
}

// Converts a glyph's vector contour into a clean, non-self-intersecting hollow ribbon
// via Direct2D Widen() + Outline() so Outline Split minutes/seconds render true Liquid Glass
// strictly along their hollow stroke while keeping the interior 100% open to the wallpaper.
const CachedGlyphOutline& GetOrBuildWidenedGlyph(
    DWriteFontContext& ctx,
    std::array<CachedGlyphOutline, 11>& cache,
    wchar_t ch,
    double strokeWidth)
{
    int idx = GlassGlyphIndex(ch);
    const auto& base = GetOrExtractDWriteGlyph(ctx, ch);
    if (!base.valid || idx < 0 || idx >= 11 || strokeWidth <= 0.1) {
        return base;
    }

    auto& entry = cache[idx];
    if (entry.valid) return entry;

    if (auto d2dFactory = GetSharedD2D1Factory()) {
        std::vector<OutlinePlacement> single = { { &base, 0.0f, 0.0f } };
        if (auto srcGeom = BuildD2DGeometryFromPlacements(d2dFactory.get(), single)) {
            D2D1_STROKE_STYLE_PROPERTIES strokeProps{};
            strokeProps.startCap = D2D1_CAP_STYLE_ROUND;
            strokeProps.endCap = D2D1_CAP_STYLE_ROUND;
            strokeProps.dashCap = D2D1_CAP_STYLE_ROUND;
            strokeProps.lineJoin = D2D1_LINE_JOIN_ROUND;
            strokeProps.miterLimit = 10.0f;
            strokeProps.dashStyle = D2D1_DASH_STYLE_SOLID;
            strokeProps.dashOffset = 0.0f;

            winrt::com_ptr<ID2D1StrokeStyle> strokeStyle;
            d2dFactory->CreateStrokeStyle(&strokeProps, nullptr, 0, strokeStyle.put());

            winrt::com_ptr<ID2D1PathGeometry> widenedPath;
            if (SUCCEEDED(d2dFactory->CreatePathGeometry(widenedPath.put())) && widenedPath) {
                winrt::com_ptr<ID2D1GeometrySink> widenedSink;
                if (SUCCEEDED(widenedPath->Open(widenedSink.put())) && widenedSink) {
                    widenedSink->SetFillMode(D2D1_FILL_MODE_WINDING);
                    HRESULT hrWiden = srcGeom->Widen(
                        (FLOAT)strokeWidth, strokeStyle.get(), nullptr, widenedSink.get());
                    HRESULT hrClose = widenedSink->Close();
                    if (SUCCEEDED(hrWiden) && SUCCEEDED(hrClose)) {
                        entry.figures.clear();
                        entry.windingNonzero = true;
                        CachedContourSink contourSink(entry);
                        HRESULT hrOutline = widenedPath->Outline(nullptr, &contourSink);
                        HRESULT hrSinkClose = contourSink.Close();
                        if (SUCCEEDED(hrOutline) && SUCCEEDED(hrSinkClose) &&
                            !contourSink.HasFailed() && !entry.figures.empty()) {
                            entry.glyphAdvDip = base.glyphAdvDip;
                            entry.valid = true;
                            return entry;
                        }
                    }
                }
            }
        }
    }

    entry.figures.clear();
    entry.valid = false;
    return base;
}

inline void FillClockTimeChars(int displayHour, int minute, int second, wchar_t (&chars)[8]) {
    chars[0] = (wchar_t)(L'0' + (displayHour / 10));
    chars[1] = (wchar_t)(L'0' + (displayHour % 10));
    chars[2] = L':';
    chars[3] = (wchar_t)(L'0' + (minute / 10));
    chars[4] = (wchar_t)(L'0' + (minute % 10));
    chars[5] = L':';
    chars[6] = (wchar_t)(L'0' + (second / 10));
    chars[7] = (wchar_t)(L'0' + (second % 10));
}

void CommitUnifiedGlassLayer(
    wuxc::Grid& layerGrid,
    wuxc::Canvas& digitsCanvas,
    std::optional<UnifiedGlassHost>& glassHost,
    const std::vector<OutlinePlacement>& placements,
    double totalW,
    double totalH)
{
    if (layerGrid) {
        layerGrid.Width(totalW);
        layerGrid.Height(totalH);
    }
    if (digitsCanvas) {
        digitsCanvas.Width(totalW);
        digitsCanvas.Height(totalH);
    }
    if (glassHost && glassHost->host) {
        glassHost->host.Width(totalW);
        glassHost->host.Height(totalH);
        if (auto d2dGeom = BuildD2DGeometryFromPlacements(GetSharedD2D1Factory().get(), placements)) {
            UpdateUnifiedGlassGeometry(*glassHost, d2dGeom, (float)totalW, (float)totalH);
        } else {
            HideGlassClipLayer(glassHost->primaryLayer);
            HideGlassClipLayer(glassHost->secondaryLayer);
        }
    }
}

struct ShadowedTextSpec {
    const wchar_t* name = nullptr;
    const wchar_t* initText = nullptr;
    const wchar_t* fontFamily = L"Segoe UI Variable Display";
    double fontSize = 24.0;
    winrt::Windows::UI::Text::FontWeight fontWeight = winrt::Windows::UI::Text::FontWeights::Normal();
    wu::Color foregroundColor = wu::Colors::White();
    bool showShadow = false;
    wu::Color shadowColor = wu::ColorHelper::FromArgb(75, 0, 0, 0);
    double shadowOffsetY = 2.0;
    wux::HorizontalAlignment hAlign = wux::HorizontalAlignment::Left;
    wux::VerticalAlignment vAlign = wux::VerticalAlignment::Center;
    wux::TextAlignment tAlign = wux::TextAlignment::Left;
    wux::Thickness margin{};
    int charSpacing = 0;
    bool tabularNumerals = false;
};

wuxc::Grid CreateShadowedTextBlock(
    const ShadowedTextSpec& spec,
    wuxc::TextBlock* outMain,
    wuxc::TextBlock* outShadow)
{
    wuxc::Grid grid;
    grid.HorizontalAlignment(spec.hAlign);
    grid.VerticalAlignment(spec.vAlign);
    grid.Margin(spec.margin);
    grid.IsHitTestVisible(false);

    wuxm::FontFamily fam(spec.fontFamily);
    if (spec.showShadow) {
        wuxc::TextBlock sh;
        if (spec.initText) sh.Text(spec.initText);
        sh.FontSize(spec.fontSize);
        sh.FontFamily(fam);
        sh.FontWeight(spec.fontWeight);
        sh.Foreground(wuxm::SolidColorBrush(spec.shadowColor));
        sh.HorizontalAlignment(spec.hAlign);
        sh.TextAlignment(spec.tAlign);
        sh.Margin(wux::Thickness{ 0.0, spec.shadowOffsetY, 0.0, 0.0 });
        if (spec.charSpacing != 0) sh.CharacterSpacing(spec.charSpacing);
        if (spec.tabularNumerals) wuxd::Typography::SetNumeralAlignment(sh, wux::FontNumeralAlignment::Tabular);
        grid.Children().Append(sh);
        if (outShadow) *outShadow = sh;
    }

    wuxc::TextBlock tb;
    if (spec.name) tb.Name(spec.name);
    if (spec.initText) tb.Text(spec.initText);
    tb.FontSize(spec.fontSize);
    tb.FontFamily(fam);
    tb.FontWeight(spec.fontWeight);
    tb.Foreground(wuxm::SolidColorBrush(spec.foregroundColor));
    tb.HorizontalAlignment(spec.hAlign);
    tb.TextAlignment(spec.tAlign);
    if (spec.charSpacing != 0) tb.CharacterSpacing(spec.charSpacing);
    if (spec.tabularNumerals) wuxd::Typography::SetNumeralAlignment(tb, wux::FontNumeralAlignment::Tabular);
    grid.Children().Append(tb);
    if (outMain) *outMain = tb;

    return grid;
}

// Shared Date + AM/PM header row above Minimalist Sonoma/Outline Split and macOS Liquid Glass clocks
wuxc::Grid BuildMacosHeaderLayer(
    wux::HorizontalAlignment hAlign,
    double bottomMargin,
    double dateFontSize,
    double ampmScale,
    const wchar_t* fontFam,
    wu::Color baseColor,
    uint8_t dateAlpha,
    uint8_t sepAlpha,
    uint8_t sepShadowAlpha,
    bool showShadow,
    bool is12h,
    const wchar_t* dateName,
    const wchar_t* ampmName,
    wuxc::TextBlock& outDateText,
    wuxc::TextBlock& outDateShadow,
    wuxc::TextBlock& outAmPmShadow)
{
    wuxc::Grid dateLayerGrid;
    dateLayerGrid.HorizontalAlignment(hAlign);
    dateLayerGrid.Margin(wux::Thickness{ 0.0, 0.0, 0.0, bottomMargin });

    wuxm::FontFamily fam(fontFam);
    wu::Color dateColor = WithScaledAlpha(baseColor, dateAlpha);
    wu::Color sepColor = WithScaledAlpha(baseColor, sepAlpha);
    auto fgDateBrush = wuxm::SolidColorBrush(dateColor);
    auto shDateBrush = wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(75, 0, 0, 0));
    auto fgSepBrush = wuxm::SolidColorBrush(sepColor);
    auto shSepBrush = wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(sepShadowAlpha, 0, 0, 0));

    auto buildHeaderRow = [&](bool isShadow) {
        wuxc::StackPanel row;
        row.Orientation(wuxc::Orientation::Horizontal);
        row.HorizontalAlignment(hAlign);
        row.VerticalAlignment(wux::VerticalAlignment::Center);
        if (isShadow) {
            row.Margin(wux::Thickness{ 0.0, 1.5, 0.0, 0.0 });
        }

        if (g_settings.showDateCapsule) {
            wuxc::TextBlock dateText;
            if (!isShadow) dateText.Name(dateName);
            dateText.FontSize(dateFontSize);
            dateText.FontFamily(fam);
            dateText.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
            dateText.Foreground(isShadow ? shDateBrush : fgDateBrush);
            dateText.VerticalAlignment(wux::VerticalAlignment::Center);
            row.Children().Append(dateText);
            if (isShadow) outDateShadow = dateText;
            else outDateText = dateText;
        }

        if (g_settings.showDateCapsule && is12h) {
            wuxc::TextBlock sepText;
            sepText.Text(L"  •  ");
            sepText.FontSize(dateFontSize * ampmScale);
            sepText.FontFamily(fam);
            sepText.FontWeight(winrt::Windows::UI::Text::FontWeights::Normal());
            sepText.Foreground(isShadow ? shSepBrush : fgSepBrush);
            sepText.VerticalAlignment(wux::VerticalAlignment::Center);
            row.Children().Append(sepText);
        }

        if (is12h) {
            wuxc::TextBlock ampmText;
            if (!isShadow) ampmText.Name(ampmName);
            ampmText.FontSize(dateFontSize * ampmScale);
            ampmText.FontFamily(fam);
            ampmText.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
            ampmText.Foreground(isShadow ? shDateBrush : fgDateBrush);
            ampmText.VerticalAlignment(wux::VerticalAlignment::Center);
            row.Children().Append(ampmText);
            if (isShadow) outAmPmShadow = ampmText;
            else g_ampmTextBlock = ampmText;
        }
        return row;
    };

    if (showShadow) {
        dateLayerGrid.Children().Append(buildHeaderRow(true));
    }
    dateLayerGrid.Children().Append(buildHeaderRow(false));
    return dateLayerGrid;
}

void UpdateMacOSVectorClock(int displayHour, int minute, int second, bool is12h) {
    if (!g_minimalistRefs.digitSlots || !g_minimalistRefs.dwriteCtx || !g_minimalistRefs.dwriteCtx->valid) return;

    bool isOutlineSplit = (g_settings.minimalist.variant == L"outlineSplit");
    bool useHollowGlass = isOutlineSplit &&
        g_minimalistRefs.glassHost.has_value() &&
        g_minimalistRefs.outlineMinStrokeWidth > 0.1;
    bool isDualWeight = (g_settings.minimalist.variant == L"dualWeightBar");
    bool hasSeparateMinCtx = isDualWeight && g_minimalistRefs.minDwriteCtx && g_minimalistRefs.minDwriteCtx->valid;
    bool showSec = !isDualWeight && g_settings.showSeconds;
    wchar_t chars[8];
    FillClockTimeChars(displayHour, minute, second, chars);

    bool hideLeadingZero = is12h && (displayHour < 10);
    size_t count = std::min(g_minimalistRefs.digitSlots->size(), showSec ? (size_t)8 : (size_t)5);
    auto& baseCtx = *g_minimalistRefs.dwriteCtx;

    // Layout visible slots on a unified Canvas with exact shared coordinate origin
    double curX = 0.0;
    bool anyChanged = false;
    bool needGlassUpdate = (g_minimalistRefs.glassHost && g_minimalistRefs.glassHost->host);
    std::vector<OutlinePlacement> combinedPlacements;
    if (needGlassUpdate) {
        combinedPlacements.reserve(count);
    }

    for (size_t i = 0; i < count; ++i) {
        auto& slot = (*g_minimalistRefs.digitSlots)[i];
        if (!slot.mainPath) continue;

        bool isVisible = !(i == 0 && hideLeadingZero);
        if (slot.visible != isVisible) {
            slot.visible = isVisible;
            auto vis = isVisible ? wux::Visibility::Visible : wux::Visibility::Collapsed;
            slot.mainPath.Visibility(vis);
            if (slot.shadowPath) slot.shadowPath.Visibility(vis);
            if (!isVisible) slot.lastChar = 0;
            anyChanged = true;
        }
        if (!isVisible) continue;

        auto& ctx = (hasSeparateMinCtx && i >= 2) ? *g_minimalistRefs.minDwriteCtx : baseCtx;
        bool isColon = (i == 2 || i == 5);
        double adv = isColon ? ctx.colonAdvanceDip : ctx.tabularAdvanceDip;
        if (isDualWeight && isColon) {
            adv += baseCtx.emSize * 0.08;
        }
        double slotW = adv + 2.0 * baseCtx.padX;
        double slotX = curX;
        curX += adv;

        wchar_t ch = chars[i];
        bool isHollowMin = isOutlineSplit && (i == 3 || i == 4);
        bool isHollowSec = isOutlineSplit && (i == 6 || i == 7);
        const CachedGlyphOutline& outline = (useHollowGlass && isHollowMin)
            ? GetOrBuildWidenedGlyph(ctx, g_minimalistRefs.outlineMinCache, ch, g_minimalistRefs.outlineMinStrokeWidth)
            : ((useHollowGlass && isHollowSec)
                ? GetOrBuildWidenedGlyph(ctx, g_minimalistRefs.outlineSecCache, ch, g_minimalistRefs.outlineSecStrokeWidth)
                : GetOrExtractDWriteGlyph(ctx, ch));
        float localOffX = (float)((slotW - outline.glyphAdvDip) * 0.5);
        // Optically center colon relative to uppercase numerals (matching macOS/iOS lock screen)
        float localOffY = (float)(baseCtx.baselineY - (isColon ? baseCtx.capHeightDip * 0.07 : 0.0));

        if (std::abs(slot.slotX - slotX) > 0.01) {
            slot.slotX = slotX;
            wuxc::Canvas::SetLeft(slot.mainPath, slotX);
            if (slot.shadowPath) wuxc::Canvas::SetLeft(slot.shadowPath, slotX);
            anyChanged = true;
        }
        if (slot.lastChar != ch) {
            slot.lastChar = ch;
            slot.mainPath.Data(BuildXamlGeometryFromOutline(outline, localOffX, localOffY));
            if (slot.shadowPath) {
                slot.shadowPath.Data(BuildXamlGeometryFromOutline(outline, localOffX, localOffY));
            }
            anyChanged = true;
        }

        // Include solid Hour/Colon glyphs and widened hollow Minute/Second glass ribbons
        // in the unified Composition glass host so the entire clock shares one cohesive glass engine.
        if (needGlassUpdate && (!isOutlineSplit || useHollowGlass || i <= 2)) {
            combinedPlacements.push_back({ &outline, (float)slotX + localOffX, localOffY });
        }
    }

    if (!anyChanged) return;

    double totalW = std::max(1.0, curX + 2.0 * baseCtx.padX);
    double totalH = baseCtx.slotH;
    CommitUnifiedGlassLayer(
        g_minimalistRefs.clockLayerGrid,
        g_minimalistRefs.digitsCanvas,
        g_minimalistRefs.glassHost,
        combinedPlacements,
        totalW,
        totalH);
}

void BuildVerticalRowPlacements(
    DWriteFontContext& ctx,
    const std::wstring& text,
    double rowW,
    int alignMode,
    float baseOffsetY,
    std::vector<OutlinePlacement>& outLocal,
    std::vector<OutlinePlacement>& outGlobal)
{
    outLocal.clear();
    outGlobal.clear();
    if (!ctx.valid || text.empty()) return;

    size_t count = text.size();
    double totalW = 0.0;
    for (size_t i = 0; i < count; ++i) {
        totalW += ctx.tabularAdvanceDip + (i + 1 < count ? ctx.extraCharSpacingDip : 0.0);
    }

    double startX = (rowW - totalW) * 0.5;
    if (alignMode < 0) startX = ctx.padX;
    else if (alignMode > 0) startX = std::max(ctx.padX, rowW - ctx.padX - totalW);

    double penX = startX;
    for (size_t i = 0; i < count; ++i) {
        const auto& outline = GetOrExtractDWriteGlyph(ctx, text[i]);
        double cellShift = (ctx.tabularAdvanceDip - outline.glyphAdvDip) * 0.5;
        float gx = (float)(penX + cellShift);
        float gy = (float)ctx.baselineY;
        outLocal.push_back({ &outline, gx, gy });
        outGlobal.push_back({ &outline, gx, gy + baseOffsetY });
        penX += ctx.tabularAdvanceDip + (i + 1 < count ? ctx.extraCharSpacingDip : 0.0);
    }
}

void UpdateVerticalVectorClock(int displayHour, int minute, bool hourChanged, bool minuteChanged) {
    if (!g_verticalRefs.hourPath || !g_verticalRefs.minPath ||
        !g_verticalRefs.hourDwriteCtx || !g_verticalRefs.hourDwriteCtx->valid ||
        !g_verticalRefs.minDwriteCtx || !g_verticalRefs.minDwriteCtx->valid) {
        return;
    }

    if (!hourChanged && !minuteChanged) return;

    bool needGlassUpdate = (g_verticalRefs.glassHost && g_verticalRefs.glassHost->host);
    auto d2dFactory = needGlassUpdate ? GetSharedD2D1Factory() : winrt::com_ptr<ID2D1Factory>{ nullptr };
    bool needHourBuild = hourChanged || (needGlassUpdate && !g_verticalRefs.cachedHourD2D);
    bool needMinBuild = minuteChanged || (needGlassUpdate && !g_verticalRefs.cachedMinD2D);

    if (needHourBuild) {
        WCHAR hourBuf[8];
        swprintf_s(hourBuf, L"%02d", displayHour);
        std::vector<OutlinePlacement> hourLocal, hourGlobal;
        BuildVerticalRowPlacements(*g_verticalRefs.hourDwriteCtx, hourBuf, g_verticalRefs.glassRowW, g_verticalRefs.glassAlign, 0.0f, hourLocal, hourGlobal);
        if (hourChanged) {
            g_verticalRefs.hourPath.Data(BuildXamlGeometryFromPlacements(hourLocal));
        }
        if (needGlassUpdate) {
            g_verticalRefs.cachedHourD2D = BuildD2DGeometryFromPlacements(d2dFactory.get(), hourGlobal);
        }
    }

    if (needMinBuild) {
        WCHAR minBuf[8];
        swprintf_s(minBuf, L"%02d", minute);
        std::vector<OutlinePlacement> minLocal, minGlobal;
        BuildVerticalRowPlacements(*g_verticalRefs.minDwriteCtx, minBuf, g_verticalRefs.glassRowW, g_verticalRefs.glassAlign, (float)g_verticalRefs.glassMinY, minLocal, minGlobal);
        if (minuteChanged) {
            g_verticalRefs.minPath.Data(BuildXamlGeometryFromPlacements(minLocal));
        }
        if (needGlassUpdate) {
            g_verticalRefs.cachedMinD2D = BuildD2DGeometryFromPlacements(d2dFactory.get(), minGlobal);
        }
    }

    if (needGlassUpdate && d2dFactory && g_verticalRefs.cachedHourD2D && g_verticalRefs.cachedMinD2D) {
        ID2D1Geometry* parts[2] = { g_verticalRefs.cachedHourD2D.get(), g_verticalRefs.cachedMinD2D.get() };
        winrt::com_ptr<ID2D1GeometryGroup> combinedGroup;
        if (SUCCEEDED(d2dFactory->CreateGeometryGroup(
                D2D1_FILL_MODE_WINDING, parts, 2, combinedGroup.put())) && combinedGroup) {
            UpdateUnifiedGlassGeometry(
                *g_verticalRefs.glassHost,
                g_verticalRefs.cachedHourD2D,
                (float)g_verticalRefs.glassRowW,
                (float)g_verticalRefs.glassTotalH,
                g_verticalRefs.cachedMinD2D,
                combinedGroup.as<ID2D1Geometry>());
        }
    }
}

// Build Dual-Weight Horizontal Clock (Bold Hour / Light Minute + Vertical Divider + Stacked Metadata)
wux::UIElement BuildDualWeightClockElement() {
    wuxc::Grid rootContainer;
    rootContainer.Name(L"WindhawkDualWeightClockContainer");
    rootContainer.IsHitTestVisible(false);
    ApplyAlignmentAndMargin(rootContainer);

    bool isLeft = IsAlignmentLeft(g_settings.clockAlignment);
    bool isRight = IsAlignmentRight(g_settings.clockAlignment);
    auto hAlign = isLeft ? wux::HorizontalAlignment::Left
                : (isRight ? wux::HorizontalAlignment::Right : wux::HorizontalAlignment::Center);
    int glassLevel = GetEffectiveLiquidGlass(L"macos");

    const wchar_t* fontFam = g_settings.minimalist.fontFamily.empty()
        ? L"Segoe UI Variable Display"
        : g_settings.minimalist.fontFamily.c_str();
    auto hourWeight = ResolveFontWeight(g_settings.minimalist.fontWeight, winrt::Windows::UI::Text::FontWeights::Bold());
    // Pair a contrasting lighter minute weight while respecting user overrides
    auto minWeight = (hourWeight.Weight <= 300)
        ? winrt::Windows::UI::Text::FontWeights::Thin()
        : winrt::Windows::UI::Text::FontWeights::ExtraLight();

    wu::Color textColor = g_settings.minimalist.hasCustomTextColor
        ? g_settings.minimalist.textColor
        : wu::Colors::White();
    wu::Color minColor = WithScaledAlpha(textColor, 232);
    wu::Color colonColor = WithScaledAlpha(textColor, 128);
    wu::Color dayColor = WithScaledAlpha(textColor, 198);
    wu::Color dateColor = WithScaledAlpha(textColor, 245);
    wu::Color metaColor = WithScaledAlpha(textColor, 205);

    double timeFontSize = (double)g_settings.clockFontSize * 1.48;
    bool is12h = (g_settings.timeFormat == L"12h");
    BatteryInfo batteryInfo{};
    if (g_settings.showBatteryStatus) {
        batteryInfo = GetCurrentBatteryInfo();
    }
    bool showInlineBattery = g_settings.showBatteryStatus && batteryInfo.hasBattery;
    bool hasRightPanel = g_settings.showDateCapsule || is12h || g_settings.showSeconds || showInlineBattery;

    wuxc::StackPanel rowLayout;
    rowLayout.Orientation(wuxc::Orientation::Horizontal);
    rowLayout.HorizontalAlignment(hAlign);
    rowLayout.VerticalAlignment(wux::VerticalAlignment::Center);

    // 1. Left Block: Bold Hour + Soft Colon + Light Minute (Native ClearType or Dual-Weight Liquid Glass)
    bool builtGlassDual = false;
    if (glassLevel > 0) {
        bool preserveWin32Weight = (g_settings.minimalist.fontWeight == L"default");
        auto hourCtx = CreateDWriteFontContext(fontFam, hourWeight.Weight, timeFontSize, 0, preserveWin32Weight);
        auto minCtx = CreateDWriteFontContext(fontFam, minWeight.Weight, timeFontSize, 0, false);

        if (hourCtx.valid && minCtx.valid) {
            builtGlassDual = true;
            g_minimalistRefs.dwriteCtx = hourCtx;
            g_minimalistRefs.minDwriteCtx = minCtx;
            g_minimalistRefs.digitSlots.emplace();
            g_minimalistRefs.digitSlots->reserve(5);

            wuxc::Grid clockLayerGrid;
            clockLayerGrid.VerticalAlignment(wux::VerticalAlignment::Center);
            clockLayerGrid.Height(hourCtx.slotH);
            clockLayerGrid.IsHitTestVisible(false);
            double leftPadComp = isLeft ? -hourCtx.padX : 0.0;
            double rightPadComp = (hasRightPanel || isRight) ? -hourCtx.padX : 0.0;
            if (leftPadComp != 0.0 || rightPadComp != 0.0) {
                clockLayerGrid.Margin(wux::Thickness{ leftPadComp, 0.0, rightPadComp, 0.0 });
            }

            wuxc::Grid glassHost;
            glassHost.Height(hourCtx.slotH);
            glassHost.HorizontalAlignment(wux::HorizontalAlignment::Left);
            glassHost.VerticalAlignment(wux::VerticalAlignment::Top);
            glassHost.IsHitTestVisible(false);
            clockLayerGrid.Children().Append(glassHost);

            wuxc::Canvas digitsCanvas;
            digitsCanvas.Height(hourCtx.slotH);
            digitsCanvas.HorizontalAlignment(wux::HorizontalAlignment::Left);
            digitsCanvas.VerticalAlignment(wux::VerticalAlignment::Top);
            digitsCanvas.IsHitTestVisible(false);

            double hourRim = ComputeAdaptiveRimThickness(timeFontSize, hourWeight.Weight);
            double minRim = ComputeAdaptiveRimThickness(timeFontSize, minWeight.Weight);
            float bevelThickness = (float)std::clamp(hourRim * 1.75, 1.5, 3.6);

            // Share brushes across hour/colon/minute slots instead of reallocating per slot
            auto hourFillBrush = CreateLiquidGlassFillBrush(textColor, glassLevel);
            auto hourRimBrush = CreateLiquidGlassRimBrush(textColor, glassLevel);
            auto minFillBrush = CreateLiquidGlassFillBrush(minColor, glassLevel);
            auto minRimBrush = CreateLiquidGlassRimBrush(minColor, glassLevel);
            auto colonFillBrush = CreateLiquidGlassFillBrush(colonColor, glassLevel);
            auto colonRimBrush = CreateLiquidGlassRimBrush(colonColor, glassLevel);

            for (size_t i = 0; i < 5; ++i) {
                bool isMin = (i >= 3);
                bool isColon = (i == 2);
                double adv = isColon ? (minCtx.colonAdvanceDip + hourCtx.emSize * 0.08)
                                     : (isMin ? minCtx.tabularAdvanceDip : hourCtx.tabularAdvanceDip);
                double slotW = adv + 2.0 * hourCtx.padX;

                wuxs::Path path;
                path.Width(slotW);
                path.Height(hourCtx.slotH);
                path.Stretch(wuxm::Stretch::None);
                path.IsHitTestVisible(false);
                path.Fill(isColon ? colonFillBrush : (isMin ? minFillBrush : hourFillBrush));
                path.Stroke(isColon ? colonRimBrush : (isMin ? minRimBrush : hourRimBrush));
                path.StrokeThickness(isMin || isColon ? minRim : hourRim);
                path.StrokeLineJoin(wuxm::PenLineJoin::Round);
                wuxc::Canvas::SetLeft(path, 0.0);
                wuxc::Canvas::SetTop(path, 0.0);
                digitsCanvas.Children().Append(path);

                GlassDigitSlot slot;
                slot.mainPath = path;
                slot.slotX = -1.0;
                slot.slotW = slotW;
                slot.lastChar = 0;
                slot.visible = true;
                g_minimalistRefs.digitSlots->push_back(std::move(slot));
            }

            clockLayerGrid.Children().Append(digitsCanvas);
            g_minimalistRefs.clockLayerGrid = clockLayerGrid;
            g_minimalistRefs.digitsCanvas = digitsCanvas;
            g_minimalistRefs.glassHost = CreateUnifiedGlassHost(
                glassHost,
                glassLevel,
                g_settings.minimalist.showShadow,
                textColor,
                bevelThickness,
                18.0f,
                4.0f);

            rowLayout.Children().Append(clockLayerGrid);
        }
    }

    if (!builtGlassDual) {
        wuxc::StackPanel timeRow;
        timeRow.Orientation(wuxc::Orientation::Horizontal);
        timeRow.VerticalAlignment(wux::VerticalAlignment::Center);
        timeRow.IsHitTestVisible(false);

        auto buildPart = [&](const wchar_t* name,
                             const wchar_t* initText,
                             double size,
                             winrt::Windows::UI::Text::FontWeight weight,
                             wu::Color col,
                             wux::Thickness margin,
                             wuxc::TextBlock* outMain,
                             wuxc::TextBlock* outShadow) {
            ShadowedTextSpec spec;
            spec.name = name;
            spec.initText = initText;
            spec.fontFamily = fontFam;
            spec.fontSize = size;
            spec.fontWeight = weight;
            spec.foregroundColor = col;
            spec.showShadow = g_settings.minimalist.showShadow;
            spec.shadowColor = wu::ColorHelper::FromArgb(75, 0, 0, 0);
            spec.shadowOffsetY = 3.0;
            spec.margin = margin;
            spec.tabularNumerals = true;
            return CreateShadowedTextBlock(spec, outMain, outShadow);
        };

        timeRow.Children().Append(buildPart(
            L"WindhawkDualHourText", L"00", timeFontSize, hourWeight, textColor,
            wux::Thickness{ 0.0, 0.0, 0.0, 0.0 }, &g_minimalistRefs.dualHour, &g_minimalistRefs.dualHourShadow));

        double colonSize = timeFontSize * 0.78;
        double colonLift = timeFontSize * 0.075;
        timeRow.Children().Append(buildPart(
            nullptr, L":", colonSize, minWeight, colonColor,
            wux::Thickness{ timeFontSize * 0.055, 0.0, timeFontSize * 0.055, colonLift }, nullptr, nullptr));

        timeRow.Children().Append(buildPart(
            L"WindhawkDualMinText", L"00", timeFontSize, minWeight, minColor,
            wux::Thickness{ 0.0, 0.0, 0.0, 0.0 }, &g_minimalistRefs.dualMin, &g_minimalistRefs.dualMinShadow));

        rowLayout.Children().Append(timeRow);
    }

    // 2. Crisp Hairline Vertical Divider + Stacked Metadata Panel
    if (hasRightPanel) {
        double dividerGap = std::clamp(timeFontSize * 0.20, 18.0, 34.0);
        double dividerHeight = std::clamp(timeFontSize * 0.58, 52.0, 128.0);

        wuxc::Border divider;
        divider.Width(1.5);
        divider.Height(dividerHeight);
        divider.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(1.0));
        divider.Background(wuxm::SolidColorBrush(WithScaledAlpha(textColor, 95)));
        divider.VerticalAlignment(wux::VerticalAlignment::Center);
        divider.Margin(wux::Thickness{ dividerGap, 0.0, dividerGap, 0.0 });
        rowLayout.Children().Append(divider);

        wuxc::StackPanel metaStack;
        metaStack.Orientation(wuxc::Orientation::Vertical);
        metaStack.VerticalAlignment(wux::VerticalAlignment::Center);
        metaStack.HorizontalAlignment(wux::HorizontalAlignment::Left);

        double dayFontSize = std::max(13.0, (double)g_settings.clockFontSize * 0.145);
        double dateFontSize = std::max(19.0, (double)g_settings.clockFontSize * 0.25);
        double subFontSize = std::max(13.5, (double)g_settings.clockFontSize * 0.155);

        // 2a. Uppercase wide-tracked weekday line (auto dateFormat only so custom formats never duplicate)
        if (g_settings.showDateCapsule && g_settings.dateFormat == L"auto") {
            ShadowedTextSpec daySpec;
            daySpec.name = L"WindhawkDualDayText";
            daySpec.fontFamily = fontFam;
            daySpec.fontSize = dayFontSize;
            daySpec.fontWeight = winrt::Windows::UI::Text::FontWeights::Medium();
            daySpec.foregroundColor = dayColor;
            daySpec.showShadow = g_settings.minimalist.showShadow;
            daySpec.shadowColor = wu::ColorHelper::FromArgb(70, 0, 0, 0);
            daySpec.shadowOffsetY = 1.5;
            daySpec.margin = wux::Thickness{ 0.0, 0.0, 0.0, 2.0 };
            daySpec.charSpacing = 180;
            metaStack.Children().Append(
                CreateShadowedTextBlock(daySpec, &g_minimalistRefs.dualDay, &g_minimalistRefs.dualDayShadow));
        }

        // 2b. Primary Date Line
        if (g_settings.showDateCapsule) {
            ShadowedTextSpec dateSpec;
            dateSpec.name = L"WindhawkDualDateText";
            dateSpec.fontFamily = fontFam;
            dateSpec.fontSize = dateFontSize;
            dateSpec.fontWeight = winrt::Windows::UI::Text::FontWeights::SemiBold();
            dateSpec.foregroundColor = dateColor;
            dateSpec.showShadow = g_settings.minimalist.showShadow;
            dateSpec.shadowColor = wu::ColorHelper::FromArgb(75, 0, 0, 0);
            dateSpec.shadowOffsetY = 1.5;
            dateSpec.margin = wux::Thickness{ 0.0, 0.0, 0.0, 4.0 };
            metaStack.Children().Append(
                CreateShadowedTextBlock(dateSpec, &g_minimalistRefs.dateText, &g_minimalistRefs.dateShadow));
        }

        // 2c. Bottom Inline Metadata Row (AM/PM · :SS · Battery)
        if (is12h || g_settings.showSeconds || showInlineBattery) {
            wuxc::StackPanel subRow;
            subRow.Orientation(wuxc::Orientation::Horizontal);
            subRow.VerticalAlignment(wux::VerticalAlignment::Center);
            subRow.HorizontalAlignment(wux::HorizontalAlignment::Left);
            bool needSep = false;

            auto dotSepBrush = wuxm::SolidColorBrush(WithScaledAlpha(textColor, 135));
            auto appendDotSep = [&]() {
                wuxc::TextBlock sep;
                sep.Text(L"  ·  ");
                sep.FontSize(subFontSize);
                sep.FontFamily(wuxm::FontFamily(fontFam));
                sep.Foreground(dotSepBrush);
                sep.VerticalAlignment(wux::VerticalAlignment::Center);
                subRow.Children().Append(sep);
            };

            if (is12h) {
                ShadowedTextSpec ampmSpec;
                ampmSpec.name = L"WindhawkDualAmPmText";
                ampmSpec.fontFamily = fontFam;
                ampmSpec.fontSize = subFontSize;
                ampmSpec.fontWeight = winrt::Windows::UI::Text::FontWeights::SemiBold();
                ampmSpec.foregroundColor = metaColor;
                ampmSpec.showShadow = g_settings.minimalist.showShadow;
                ampmSpec.shadowColor = wu::ColorHelper::FromArgb(70, 0, 0, 0);
                ampmSpec.shadowOffsetY = 1.0;
                subRow.Children().Append(
                    CreateShadowedTextBlock(ampmSpec, &g_ampmTextBlock, &g_minimalistRefs.amPmShadow));
                needSep = true;
            }

            if (g_settings.showSeconds) {
                if (needSep) appendDotSep();
                ShadowedTextSpec secSpec;
                secSpec.name = L"WindhawkDualSecText";
                secSpec.initText = L":00";
                secSpec.fontFamily = fontFam;
                secSpec.fontSize = subFontSize;
                secSpec.fontWeight = winrt::Windows::UI::Text::FontWeights::Medium();
                secSpec.foregroundColor = metaColor;
                secSpec.showShadow = g_settings.minimalist.showShadow;
                secSpec.shadowColor = wu::ColorHelper::FromArgb(70, 0, 0, 0);
                secSpec.shadowOffsetY = 1.0;
                secSpec.tabularNumerals = true;
                subRow.Children().Append(
                    CreateShadowedTextBlock(secSpec, &g_minimalistRefs.dualSec, &g_minimalistRefs.dualSecShadow));
                needSep = true;
            }

            if (showInlineBattery) {
                if (needSep) appendDotSep();
                auto metaBrush = wuxm::SolidColorBrush(metaColor);
                auto chargingBrush = wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(255, 252, 238, 10));

                wuxc::TextBlock batIcon;
                batIcon.Name(L"WindhawkDualBatteryIcon");
                batIcon.Text(batteryInfo.isCharging ? L"⚡ " : L"🔋 ");
                batIcon.FontSize(subFontSize * 0.92);
                batIcon.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Display"));
                batIcon.Foreground(batteryInfo.isCharging ? chargingBrush : metaBrush);
                batIcon.VerticalAlignment(wux::VerticalAlignment::Center);
                subRow.Children().Append(batIcon);
                g_batteryRefs.iconText = batIcon;
                g_batteryRefs.normalIconBrush = metaBrush;
                g_batteryRefs.chargingIconBrush = chargingBrush;

                wuxc::TextBlock batText;
                batText.Name(L"WindhawkDualBatteryText");
                WCHAR bBuf[16];
                swprintf_s(bBuf, L"%d%%", batteryInfo.percentage);
                batText.Text(bBuf);
                batText.FontSize(subFontSize);
                batText.FontFamily(wuxm::FontFamily(fontFam));
                batText.FontWeight(winrt::Windows::UI::Text::FontWeights::Medium());
                batText.Foreground(metaBrush);
                batText.VerticalAlignment(wux::VerticalAlignment::Center);
                wuxd::Typography::SetNumeralAlignment(batText, wux::FontNumeralAlignment::Tabular);
                subRow.Children().Append(batText);
                g_batteryRefs.statusText = batText;
                g_timeCache.lastBatteryPct = batteryInfo.percentage;
                g_timeCache.lastIsCharging = batteryInfo.isCharging;
            }

            metaStack.Children().Append(subRow);
        }

        rowLayout.Children().Append(metaStack);
    }

    rootContainer.Children().Append(rowLayout);
    UpdateTimeAndDate();
    return rootContainer;
}

// Build Minimalist Clocks (Sonoma, Outline Split, and Dual-Weight Horizontal)
wux::UIElement BuildMacOSClockElement() {
    if (g_settings.minimalist.variant == L"dualWeightBar") {
        return BuildDualWeightClockElement();
    }

    bool isOutlineSplit = (g_settings.minimalist.variant == L"outlineSplit");

    wuxc::Grid rootContainer;
    rootContainer.Name(isOutlineSplit ? L"WindhawkOutlineSplitClockContainer" : L"WindhawkMacOSClockContainer");
    rootContainer.IsHitTestVisible(false);
    ApplyAlignmentAndMargin(rootContainer);

    bool isLeft = IsAlignmentLeft(g_settings.clockAlignment);
    bool isRight = IsAlignmentRight(g_settings.clockAlignment);
    auto hAlign = isLeft ? wux::HorizontalAlignment::Left
                : (isRight ? wux::HorizontalAlignment::Right : wux::HorizontalAlignment::Center);
    auto tAlign = isLeft ? wux::TextAlignment::Left
                : (isRight ? wux::TextAlignment::Right : wux::TextAlignment::Center);
    int glassLevel = GetEffectiveLiquidGlass(L"macos");

    wuxc::StackPanel verticalLayout;
    verticalLayout.Orientation(wuxc::Orientation::Vertical);
    verticalLayout.HorizontalAlignment(hAlign);

    const wchar_t* macosFontFam = g_settings.minimalist.fontFamily.empty()
        ? L"Segoe UI Variable Display"
        : g_settings.minimalist.fontFamily.c_str();
    auto defaultWeight = isOutlineSplit
        ? winrt::Windows::UI::Text::FontWeights::Bold()
        : winrt::Windows::UI::Text::FontWeights::SemiBold();
    auto macosTimeWeight = ResolveFontWeight(g_settings.minimalist.fontWeight, defaultWeight);
    wu::Color macosTextColor = g_settings.minimalist.hasCustomTextColor
        ? g_settings.minimalist.textColor
        : wu::Colors::White();

    // 1. Date & 12-Hour AM/PM Header (Positioned elegantly ABOVE the time)
    bool is12h = (g_settings.timeFormat == L"12h");
    if (g_settings.showDateCapsule || is12h) {
        double dateFontSize = std::max(18.0, (double)g_settings.clockFontSize * 0.23);
        verticalLayout.Children().Append(BuildMacosHeaderLayer(
            hAlign,
            isOutlineSplit ? 10.0 : 6.0,
            dateFontSize,
            0.92,
            macosFontFam,
            macosTextColor,
            240,
            150,
            50,
            g_settings.minimalist.showShadow,
            is12h,
            L"WindhawkMacOSDateText",
            L"WindhawkMacOSAmPmText",
            g_minimalistRefs.dateText,
            g_minimalistRefs.dateShadow,
            g_minimalistRefs.amPmShadow));
    }

    // 2. Typography Time Display
    // Outline Split always uses DirectWrite vector Paths (Solid Hour + Hollow Outline Minute/Seconds).
    // Sonoma uses native ClearType TextBlock when glassLevel == 0 and Liquid Glass vector Paths when glassLevel > 0.
    double timeFontSize = (double)g_settings.clockFontSize * (isOutlineSplit ? 1.60 : 1.55);
    bool builtVectorClock = false;

    if (glassLevel > 0 || isOutlineSplit) {
        bool preserveWin32Weight = (!isOutlineSplit && g_settings.minimalist.fontWeight == L"default");
        auto dwCtx = CreateDWriteFontContext(
            macosFontFam, macosTimeWeight.Weight, timeFontSize, 0, preserveWin32Weight);

        if (dwCtx.valid) {
            builtVectorClock = true;
            g_minimalistRefs.dwriteCtx = dwCtx;
            bool showSec = g_settings.showSeconds;
            size_t slotCount = showSec ? 8 : 5;
            g_minimalistRefs.digitSlots.emplace();
            g_minimalistRefs.digitSlots->reserve(slotCount);

            wuxc::Grid clockLayerGrid;
            clockLayerGrid.HorizontalAlignment(hAlign);
            clockLayerGrid.Height(dwCtx.slotH);
            clockLayerGrid.IsHitTestVisible(false);
            // Offset horizontally by -padX so digit edge aligns cleanly with Date header
            if (isLeft) {
                clockLayerGrid.Margin(wux::Thickness{ -dwCtx.padX, 0.0, 0.0, 0.0 });
            } else if (isRight) {
                clockLayerGrid.Margin(wux::Thickness{ 0.0, 0.0, -dwCtx.padX, 0.0 });
            }

            wuxc::Grid glassHost;
            glassHost.Height(dwCtx.slotH);
            glassHost.HorizontalAlignment(wux::HorizontalAlignment::Left);
            glassHost.VerticalAlignment(wux::VerticalAlignment::Top);
            glassHost.IsHitTestVisible(false);
            if (glassLevel > 0) {
                clockLayerGrid.Children().Append(glassHost);
            }

            wuxc::Canvas digitsCanvas;
            digitsCanvas.Height(dwCtx.slotH);
            digitsCanvas.HorizontalAlignment(wux::HorizontalAlignment::Left);
            digitsCanvas.VerticalAlignment(wux::VerticalAlignment::Top);
            digitsCanvas.IsHitTestVisible(false);

            double rimThickness = ComputeAdaptiveRimThickness(timeFontSize, macosTimeWeight.Weight);
            double outlineStroke = std::clamp(timeFontSize * 0.0185, 1.9, 3.8);
            double outlineWeightScale = 1.0;
            if (macosTimeWeight.Weight <= 200) outlineWeightScale = 0.62;
            else if (macosTimeWeight.Weight <= 350) outlineWeightScale = 0.78;
            else if (macosTimeWeight.Weight <= 450) outlineWeightScale = 0.90;
            double glassOutlineMinStroke = std::clamp(timeFontSize * 0.026 * outlineWeightScale, 2.8, 5.6);
            double glassOutlineSecStroke = std::clamp(glassOutlineMinStroke * 0.84, 2.3, 4.8);
            double hollowGlassRim = std::clamp(rimThickness * 0.60, 0.75, 1.25);
            double hollowSecGlassRim = std::clamp(rimThickness * 0.52, 0.70, 1.10);
            float bevelThickness = (float)std::clamp(rimThickness * 1.85, 1.6, 3.8);

            if (isOutlineSplit && glassLevel > 0) {
                g_minimalistRefs.outlineMinStrokeWidth = glassOutlineMinStroke;
                g_minimalistRefs.outlineSecStrokeWidth = glassOutlineSecStroke;
                g_minimalistRefs.outlineMinCache = {};
                g_minimalistRefs.outlineSecCache = {};
            } else {
                g_minimalistRefs.outlineMinStrokeWidth = 0.0;
                g_minimalistRefs.outlineSecStrokeWidth = 0.0;
            }

            // Share brushes across all slots instead of allocating per digit
            auto transparentBrush = wuxm::SolidColorBrush(wu::Colors::Transparent());
            auto glassFillBrush = (glassLevel > 0) ? CreateLiquidGlassFillBrush(macosTextColor, glassLevel) : wuxm::Brush{ nullptr };
            auto glassRimBrush = (glassLevel > 0) ? CreateLiquidGlassRimBrush(macosTextColor, glassLevel) : wuxm::Brush{ nullptr };
            auto secGlassColor = WithScaledAlpha(macosTextColor, 205);
            auto secGlassFillBrush = (isOutlineSplit && glassLevel > 0) ? CreateLiquidGlassFillBrush(secGlassColor, glassLevel) : wuxm::Brush{ nullptr };
            auto secGlassRimBrush = (isOutlineSplit && glassLevel > 0) ? CreateLiquidGlassRimBrush(secGlassColor, glassLevel) : wuxm::Brush{ nullptr };
            auto shadowDarkBrush = wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(80, 0, 0, 0));
            auto shadowSecBrush = wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(55, 0, 0, 0));
            auto hollowMinBrush = wuxm::SolidColorBrush(WithScaledAlpha(macosTextColor, 245));
            auto hollowSecBrush = wuxm::SolidColorBrush(WithScaledAlpha(macosTextColor, 185));
            auto secColonBrush = wuxm::SolidColorBrush(WithScaledAlpha(macosTextColor, 145));
            auto solidDigitBrush = wuxm::SolidColorBrush(macosTextColor);
            auto solidColonBrush = wuxm::SolidColorBrush(WithScaledAlpha(macosTextColor, 215));

            for (size_t i = 0; i < slotCount; ++i) {
                bool isColon = (i == 2 || i == 5);
                bool isSecColon = (i == 5);
                bool isHollowMin = isOutlineSplit && (i == 3 || i == 4);
                bool isHollowSec = isOutlineSplit && (i == 6 || i == 7);
                bool isHollow = isHollowMin || isHollowSec;
                double adv = isColon ? dwCtx.colonAdvanceDip : dwCtx.tabularAdvanceDip;
                double slotW = adv + 2.0 * dwCtx.padX;

                // Optional crisp shadow Path behind vector slots when UnifiedGlassHost is inactive (glassLevel == 0)
                wuxs::Path shadowPath{ nullptr };
                if (isOutlineSplit && g_settings.minimalist.showShadow && glassLevel == 0) {
                    shadowPath = wuxs::Path();
                    shadowPath.Width(slotW);
                    shadowPath.Height(dwCtx.slotH);
                    shadowPath.Stretch(wuxm::Stretch::None);
                    shadowPath.IsHitTestVisible(false);
                    if (isHollow) {
                        shadowPath.Fill(transparentBrush);
                        shadowPath.Stroke(isHollowSec ? shadowSecBrush : shadowDarkBrush);
                        shadowPath.StrokeThickness(isHollowSec ? outlineStroke * 0.82 : outlineStroke);
                        shadowPath.StrokeLineJoin(wuxm::PenLineJoin::Round);
                    } else {
                        shadowPath.Fill(isSecColon ? shadowSecBrush : shadowDarkBrush);
                    }
                    wuxc::Canvas::SetLeft(shadowPath, 0.0);
                    wuxc::Canvas::SetTop(shadowPath, 3.5);
                    digitsCanvas.Children().Append(shadowPath);
                }

                wuxs::Path path;
                path.Width(slotW);
                path.Height(dwCtx.slotH);
                path.Stretch(wuxm::Stretch::None);
                path.IsHitTestVisible(false);

                if (isOutlineSplit) {
                    if (glassLevel > 0) {
                        if (isHollow) {
                            // Hollow ribbon geometry is generated via D2D Widen() + Outline() in UpdateMacOSVectorClock
                            // so Liquid Glass backdrop, bevel, fill, and specular rim render strictly on the outline band.
                            path.Fill(isHollowSec ? secGlassFillBrush : glassFillBrush);
                            path.Stroke(isHollowSec ? secGlassRimBrush : glassRimBrush);
                            path.StrokeThickness(isHollowSec ? hollowSecGlassRim : hollowGlassRim);
                            path.StrokeLineJoin(wuxm::PenLineJoin::Round);
                        } else if (isSecColon) {
                            path.Fill(secGlassFillBrush);
                            path.Stroke(secGlassRimBrush);
                            path.StrokeThickness(rimThickness * 0.85);
                            path.StrokeLineJoin(wuxm::PenLineJoin::Round);
                        } else {
                            path.Fill(glassFillBrush);
                            path.Stroke(glassRimBrush);
                            path.StrokeThickness(rimThickness);
                            path.StrokeLineJoin(wuxm::PenLineJoin::Round);
                        }
                    } else if (isHollow) {
                        path.Fill(transparentBrush);
                        path.Stroke(isHollowSec ? hollowSecBrush : hollowMinBrush);
                        path.StrokeThickness(isHollowSec ? outlineStroke * 0.82 : outlineStroke);
                        path.StrokeLineJoin(wuxm::PenLineJoin::Round);
                    } else if (isSecColon) {
                        path.Fill(secColonBrush);
                    } else {
                        path.Fill(isColon ? solidColonBrush : solidDigitBrush);
                        if (!isColon) {
                            // Subtle matching stroke keeps optical height parity with hollow minutes
                            path.Stroke(solidDigitBrush);
                            path.StrokeThickness(outlineStroke * 0.45);
                            path.StrokeLineJoin(wuxm::PenLineJoin::Round);
                        }
                    }
                } else {
                    path.Fill(glassFillBrush);
                    path.Stroke(glassRimBrush);
                    path.StrokeThickness(rimThickness);
                    path.StrokeLineJoin(wuxm::PenLineJoin::Round);
                }

                wuxc::Canvas::SetLeft(path, 0.0);
                wuxc::Canvas::SetTop(path, 0.0);
                digitsCanvas.Children().Append(path);

                GlassDigitSlot slot;
                slot.mainPath = path;
                slot.shadowPath = shadowPath;
                slot.slotX = -1.0; // Force exact placement on first UpdateMacOSVectorClock
                slot.slotW = slotW;
                slot.lastChar = 0;
                slot.visible = true;
                g_minimalistRefs.digitSlots->push_back(std::move(slot));
            }

            clockLayerGrid.Children().Append(digitsCanvas);
            g_minimalistRefs.clockLayerGrid = clockLayerGrid;
            g_minimalistRefs.digitsCanvas = digitsCanvas;
            if (glassLevel > 0) {
                g_minimalistRefs.glassHost = CreateUnifiedGlassHost(
                    glassHost,
                    glassLevel,
                    g_settings.minimalist.showShadow,
                    macosTextColor,
                    bevelThickness,
                    18.0f,
                    4.0f);
            }

            verticalLayout.Children().Append(clockLayerGrid);
        }
    }

    if (!builtVectorClock) {
        // Native TextBlock path when Liquid Glass is disabled (0) or DirectWrite is unavailable
        ShadowedTextSpec timeSpec;
        timeSpec.name = L"WindhawkMacOSTimeText";
        timeSpec.initText = L"00:00";
        timeSpec.fontFamily = macosFontFam;
        timeSpec.fontSize = timeFontSize;
        timeSpec.fontWeight = macosTimeWeight;
        timeSpec.foregroundColor = macosTextColor;
        timeSpec.showShadow = g_settings.minimalist.showShadow;
        timeSpec.shadowColor = wu::ColorHelper::FromArgb(80, 0, 0, 0);
        timeSpec.shadowOffsetY = 3.5;
        timeSpec.hAlign = hAlign;
        timeSpec.tAlign = tAlign;
        timeSpec.tabularNumerals = true;
        verticalLayout.Children().Append(
            CreateShadowedTextBlock(timeSpec, &g_minimalistRefs.timeText, &g_minimalistRefs.shadowText));
    }

    // 3. macOS Sleek Battery Capsule (Underneath time if enabled)
    if (g_settings.showBatteryStatus) {
        auto batteryCapsule = CreateBatteryCapsule(hAlign);
        if (batteryCapsule) {
            verticalLayout.Children().Append(batteryCapsule);
        }
    }

    rootContainer.Children().Append(verticalLayout);
    UpdateTimeAndDate();

    return rootContainer;
}

// ---------------------------------------------------------------------------
// macOS Liquid Glass Vector Clock Engine (Custom Vector Glyph Outlines)
// Supports Stencil, Tall/Stretch (with stretch + weight + centered circular colon),
// and Rails with optical kerning via negative slot margins.
// Outlines are self-contained custom vector paths inspired by modern lock screen
// typography (no external or proprietary TTF font files are used).
// ---------------------------------------------------------------------------

// Locale-independent ASCII floating-point parser for glyph path commands
bool ParseAsciiDouble(const char*& p, double& outVal) {
    if (!p) return false;
    const char* cur = p;
    while (*cur == ' ' || *cur == '\t' || *cur == '\r' || *cur == '\n' || *cur == ',') ++cur;
    if (!*cur) return false;
    bool neg = false;
    if (*cur == '-') { neg = true; ++cur; }
    else if (*cur == '+') { ++cur; }
    double val = 0.0;
    bool hasDigit = false;
    while (*cur >= '0' && *cur <= '9') {
        val = val * 10.0 + (double)(*cur - '0');
        hasDigit = true;
        ++cur;
    }
    if (*cur == '.') {
        ++cur;
        double frac = 0.1;
        while (*cur >= '0' && *cur <= '9') {
            val += (double)(*cur - '0') * frac;
            frac *= 0.1;
            hasDigit = true;
            ++cur;
        }
    }
    if (!hasDigit) return false;
    p = cur;
    outVal = neg ? -val : val;
    return true;
}

struct VectorGlyphData {
    double advanceRatio; // advance width relative to cap height (1000 units)
    const char* pathData;
};

static constexpr VectorGlyphData kStencilGlyphs[11] = {
    // '0'
    { 0.8821, "M 250.8 499.4 Q 250.8 358.2 287.1 274.8 Q 323.4 192.1 390 169.9 Q 414.2 160.5 414.2 138.3 L 414.2 25.4 Q 414.2 11.9 408.1 5.9 Q 401.4 -0.2 383.2 1.8 Q 278.4 15.3 203.7 77.8 Q 128.4 141 86.7 248.6 Q 45.7 355.5 45.7 499.4 Q 45.7 643.3 86.7 749.5 Q 127.7 856.4 203.7 920.3 Q 280.4 984.8 383.2 997.6 Q 401.4 999.6 408.1 993.6 Q 414.2 987.5 414.2 974.1 L 414.2 861.1 Q 414.2 838.9 390 828.8 Q 323.4 807.3 287.1 724 Q 250.8 641.3 250.8 499.4 Z M 631.3 499.4 Q 631.3 640.6 595.7 724 Q 559.4 806.7 492.2 828.8 Q 468 838.9 468 861.1 L 468 974.1 Q 468 987.5 474.7 993.6 Q 481.4 999.6 498.9 997.6 Q 602.4 984.8 679.1 920.3 Q 755.1 856.4 796.1 749.5 Q 837.1 643.3 837.1 499.4 Q 837.1 355.5 796.1 248.6 Q 754.4 141 679.1 77.8 Q 604.4 15.3 498.9 1.8 Q 481.4 -0.2 474.7 5.9 Q 468 11.9 468 25.4 L 468 138.3 Q 468 160.5 492.2 169.9 Q 559.4 192.1 595.7 274.8 Q 631.3 359.5 631.3 499.4 Z" },
    // '1'
    { 0.5601, "M 310 984.8 L 445.1 984.8 Q 477.4 984.8 477.4 951.9 L 477.4 47.6 Q 477.4 14.6 444.4 14.6 L 309.3 14.6 Q 277 14.6 277 47.6 L 277 951.9 Q 277 984.8 310 984.8 Z M 70.6 340 L 197 252 Q 213.8 240.5 220.5 229.8 Q 227.3 219 227.3 196.2 L 227.3 98.7 Q 227.3 79.2 213.1 73.1 Q 199 67.1 184.2 77.2 L 55.8 167.2 Q 25.5 188.8 25.5 228.4 L 25.5 321.9 Q 25.5 340 40.3 344.8 Q 55.8 350.8 70.6 340 Z" },
    // '2'
    { 0.8129, "M 355 164.6 Q 379.9 156.5 379.9 132.3 L 379.9 25.4 Q 379.9 -2.9 350.3 1.2 Q 266.9 11.3 201.7 48.9 Q 137.8 85.9 98.8 144.4 Q 59.8 201.5 51.8 274.8 Q 49.8 297 57.8 305.8 Q 65.9 314.5 80.7 314.5 L 209.1 314.5 Q 220.5 314.5 229.9 308.4 Q 238.7 302.4 241.4 284.2 Q 248.1 239.9 279 208.3 Q 307.9 178 355 164.6 Z M 94.8 984.8 L 133.1 984.8 Q 146.6 984.8 155.3 980.1 Q 166.1 975.4 172.1 969.4 L 539.9 625.8 Q 628.7 541.8 674.4 484.6 Q 719.4 427.5 736.9 379 Q 753.7 332.6 753.7 281.5 Q 753.7 204.2 717.4 143.7 Q 680.4 83.2 615.9 46.2 Q 549.3 8.6 462.6 0.5 Q 433.7 -2.2 433.7 26.1 L 433.7 134.3 Q 433.7 155.8 454.5 162.5 Q 485.4 171.3 509 190.8 Q 530.5 209.6 543.9 235.2 Q 556 261.4 556 294.3 Q 556 326.6 543.3 356.9 Q 530.5 387.1 496.9 426.8 Q 464.6 464.4 401.4 524.9 L 90.1 820.8 Q 71.9 836.9 66.6 851.7 Q 61.9 865.2 61.9 886 L 61.9 951.9 Q 61.9 984.8 94.8 984.8 Z M 299.2 984.8 L 734.9 984.8 Q 767.2 984.8 767.2 951.9 L 767.2 855.7 Q 767.2 823.5 734.9 823.5 L 434.3 823.5 Q 408.1 823.5 391.3 838.3 L 283.7 936.4 Q 270.3 947.9 270.3 961.3 Q 270.3 970.7 277.7 978.1 Q 284.4 984.8 299.2 984.8 Z" },
    // '3'
    { 0.8337, "M 98.2 289.6 L 219.9 289.6 Q 245.4 289.6 254.2 264.7 Q 265.6 222.4 293.8 198.2 Q 322.7 172.6 367.1 162.5 Q 390.6 156.5 390.6 130.3 L 390.6 24.7 Q 390.6 11.3 384.6 4.5 Q 377.9 -1.5 359.7 0.5 Q 281 9.2 217.8 43.5 Q 156 76.5 117 130.9 Q 78.7 183.4 67.2 255.3 Q 64.5 274.8 74.6 282.2 Q 84 289.6 98.2 289.6 Z M 363.1 999 Q 381.2 1000.3 387.9 994.2 Q 394 988.2 394 974.7 L 394 869.9 Q 394 857.1 389.3 849.7 Q 383.9 841.6 369.8 838.3 Q 334.2 830.9 310 816.7 Q 283.1 801.3 266.3 780.4 Q 248.1 758.3 241.4 734 Q 233.3 709.8 209.1 709.8 L 77.3 709.8 Q 64.5 709.8 53.8 717.2 Q 43 724 47.1 745.5 Q 57.8 813.4 100.2 867.8 Q 142.5 923.7 208.4 955.9 Q 277.7 990.2 363.1 999 Z M 479.4 999 Q 575.5 990.2 648.2 951.2 Q 719.4 914.2 759.1 853.1 Q 798.8 791.9 798.8 715.9 Q 798.8 638.6 757.1 578.7 Q 714 519.6 639.4 488.6 Q 629.3 483.3 629.3 475.2 Q 629.3 467.8 640.8 460.4 Q 698.6 428.1 730.9 375.7 Q 762.5 323.9 762.5 256.7 Q 762.5 186.7 728.2 132.3 Q 692.5 77.8 629.3 43.5 Q 565.5 9.9 475.4 0.5 Q 458.5 -1.5 451.2 4.5 Q 444.4 11.3 444.4 24.7 L 444.4 132.3 Q 444.4 155.8 468.6 163.9 Q 498.9 170.6 522.4 186.7 Q 544.6 203.6 556 225.7 Q 567.5 249.9 567.5 280.2 Q 567.5 319.9 547.3 350.1 Q 527.1 380.4 490.1 396.5 Q 453.8 413.3 402.7 413.3 L 324.1 413.3 Q 291.1 413.3 291.1 445.6 L 291.1 531.7 Q 291.1 564.6 324.1 564.6 L 405.4 564.6 Q 495.5 564.6 546 600.9 Q 595.7 638.6 595.7 705.1 Q 595.7 739.4 580.2 767 Q 565.5 793.9 537.2 811.4 Q 510.3 829.5 471.3 837.6 Q 457.9 841 453.2 848.3 Q 447.8 857.1 447.8 869.9 L 447.8 974.7 Q 447.8 988.2 454.5 994.2 Q 461.2 1000.3 479.4 999 Z" },
    // '4'
    { 0.8492, "M 65.2 806.7 L 431 806.7 Q 463.3 806.7 463.3 773.7 L 463.3 678.9 Q 463.3 646 431 646 L 238.7 646 Q 226.6 646 222.6 639.2 Q 218.5 632.5 225.9 621.1 L 443.1 276.2 Q 457.2 254.7 460.6 239.2 Q 463.3 225.7 463.3 200.9 L 463.3 52.9 Q 463.3 22 435.7 22 Q 422.9 22 416.2 28.7 Q 407.4 36.1 398.7 50.9 L 47.1 612.3 Q 32.3 635.2 32.3 662.8 L 32.3 773.7 Q 32.3 806.7 65.2 806.7 Z M 550 984.8 L 675 984.8 Q 707.3 984.8 707.3 951.9 L 707.3 830.9 Q 707.3 806.7 731.5 806.7 L 801.4 806.7 Q 833.7 806.7 833.7 773.7 L 833.7 678.9 Q 833.7 646 801.4 646 L 731.5 646 Q 707.3 646 707.3 621.8 L 707.3 47.6 Q 707.3 14.6 674.4 14.6 L 550 14.6 Q 517 14.6 517 47.6 L 517 951.9 Q 517 984.8 550 984.8 Z" },
    // '5'
    { 0.8216, "M 359.7 176 L 698.6 176 Q 730.9 176 730.9 143 L 730.9 46.9 Q 730.9 14.6 698.6 14.6 L 369.1 14.6 Q 337.5 14.6 334.8 45.6 L 327.4 142.4 Q 324.1 176 359.7 176 Z M 465.9 834.9 Q 452.5 838.9 447.1 846.3 Q 442.4 853.7 442.4 867.2 L 442.4 974.1 Q 442.4 987.5 449.8 993.6 Q 456.5 1000.3 475.4 997.6 Q 570.8 986.2 640.1 941.8 Q 711.4 896.1 750.4 824.8 Q 790 752.9 790 662.1 Q 790 568.6 748.3 496.7 Q 706.6 426.1 632.7 384.4 Q 559.4 344.1 462.6 344.1 Q 412.2 344.1 365.8 357.5 Q 319.4 371.6 285.1 394.5 Q 271 403.2 262.2 399.9 Q 252.8 397.2 254.2 381.7 L 280.4 53.6 Q 281.7 34.1 275 24.7 Q 267.6 14.6 248.1 14.6 L 158.7 14.6 Q 133.8 14.6 123 25.4 Q 111.6 36.8 109.6 56.3 L 70.6 547.1 Q 67.9 584.1 102.2 584.1 L 212.5 584.1 Q 226.6 584.1 237.3 578.7 Q 248.8 572.7 254.2 565.3 Q 285.8 524.9 325.4 507.5 Q 365.8 489.3 414.8 489.3 Q 468 489.3 509.6 511.5 Q 550 533.7 572.8 572.7 Q 595.7 611.7 595.7 663.4 Q 595.7 706.5 580.2 742.8 Q 563.4 779.8 535.2 802 Q 504.9 826.2 465.9 834.9 Z M 364.4 834.9 Q 320 824.8 289.1 795.9 Q 257.5 766.3 246.8 728.7 Q 242 714.5 232.6 710.5 Q 222.6 707.2 213.8 707.2 L 83.4 706.5 Q 48.4 706.5 53.1 742.8 Q 64.5 810.7 104.2 864.5 Q 143.2 918.3 208.4 953.9 Q 273 989.5 356.3 998.3 Q 375.2 1000.3 381.9 993.6 Q 388.6 987.5 388.6 974.1 L 388.6 866.5 Q 388.6 855.1 383.2 846.3 Q 377.9 838.3 364.4 834.9 Z" },
    // '6'
    { 0.8667, "M 507.6 1.2 Q 478 -2.2 478 30.1 L 478 127.6 Q 478 143.7 483.4 152.5 Q 488.8 161.9 504.3 166.6 Q 537.2 171.3 560.7 192.1 Q 584.3 212.3 598.4 241.9 Q 615.9 269.4 648.2 269.4 L 770.5 269.4 Q 784 269.4 795.4 260 Q 806.8 250.6 800.8 231.8 Q 771.2 133 695.2 73.1 Q 617.9 11.9 507.6 1.2 Z M 392.7 1.2 Q 284.4 14.6 206.4 79.2 Q 129.1 143.7 87.4 252.6 Q 45.7 362.2 45.7 508.1 Q 45.7 600.9 63.9 679.6 Q 82 758.3 120.4 822.8 Q 164.1 895.4 233.3 941.8 Q 301.9 988.2 396 999.6 Q 421.6 1001.6 421.6 976.1 L 421.6 868.5 Q 421.6 846.3 396.7 838.3 Q 360.4 828.2 332.1 804 Q 303.9 779.8 287.8 744.8 Q 271.6 710.5 271.6 669.5 Q 271.6 620.4 295.8 582.1 Q 318.7 543.8 359.7 521.6 Q 399.4 500.1 449.1 500.1 Q 499.6 500.1 540.6 521.6 Q 580.9 544.4 603.8 582.8 Q 626.6 621.8 626.6 671.5 Q 626.6 711.9 610.5 745.5 Q 594.4 780.4 566.1 803.3 Q 537.9 827.5 501.6 837.6 Q 478 845 478 871.2 L 478 976.1 Q 478 1003 503.6 999.6 Q 596.4 988.9 670.3 942.5 Q 742.3 896.8 783.3 824.8 Q 824.3 752.9 824.3 660.8 Q 824.3 570.7 784 498.7 Q 743 428.1 670.3 387.1 Q 597.7 346.8 501.6 346.8 Q 452.5 346.8 410.1 357.5 Q 365.1 369 331.5 389.1 Q 296.5 409.3 268.3 440.9 Q 258.9 450.3 250.8 446.9 Q 242.7 443.6 243.4 431.5 Q 248.8 363.6 265.6 308.4 Q 282.4 253.3 315.3 215.7 Q 347.6 177.3 394 164.6 Q 421.6 156.5 421.6 128.3 L 421.6 28.1 Q 421.6 -2.9 392.7 1.2 Z" },
    // '7'
    { 0.7564, "M 68.6 176 L 453.8 176 Q 473.3 176 483.4 155.8 L 543.3 40.2 Q 549.3 28.7 545.3 21.3 Q 540.6 14.6 529.1 14.6 L 68.6 14.6 Q 35.6 14.6 35.6 46.9 L 35.6 143 Q 35.6 176 68.6 176 Z M 154 984.8 L 292.5 984.8 Q 324.1 984.8 339.5 954.6 L 711.4 217 Q 723.5 191.5 726.1 175.3 Q 729.5 155.1 729.5 138.3 L 729.5 46.9 Q 729.5 14.6 697.2 14.6 L 626.6 14.6 Q 610.5 14.6 603.8 26.7 L 131.8 946.5 Q 123.7 962 129.8 973.4 Q 135.1 984.8 154 984.8 Z" },
    // '8'
    { 0.8492, "M 366.4 999 Q 384.6 1000.3 391.3 994.2 Q 398 989.5 398 975.4 L 398 874.6 Q 398 862.5 393.3 855.7 Q 388.6 849 374.5 845 Q 314.7 832.9 279.7 794.6 Q 243.4 757.6 243.4 703.8 Q 243.4 650 279.7 610.3 Q 316 570.7 376.5 559.9 Q 398 554.5 398 534.4 L 398 429.5 Q 398 418 392.7 412.7 Q 388.6 408.6 376.5 405.3 Q 328.8 394.5 299.2 359.5 Q 269.6 325.9 269.6 278.2 Q 269.6 231.8 297.9 198.8 Q 326.1 166.6 372.5 154.5 Q 387.3 149.8 392.7 142.4 Q 398 135.6 398 124.2 L 398 24 Q 398 10.6 391.3 4.5 Q 384.6 -1.5 367.1 0.5 Q 279.7 9.2 211.8 45.6 Q 145.9 80.5 108.2 136.3 Q 70.6 192.1 70.6 261.4 Q 70.6 323.2 101.5 372.3 Q 131.8 421.4 186.2 457 Q 197.7 464.4 197.7 472.5 Q 197.7 481.9 185.6 488.6 Q 117.7 523.6 78 581.4 Q 39 639.2 39 715.2 Q 39 793.2 80 853.1 Q 121 914.9 195 951.9 Q 270.3 990.2 366.4 999 Z M 482.8 999 Q 580.2 990.2 655.5 951.9 Q 728.2 914.9 769.8 853.1 Q 810.9 793.2 810.9 715.2 Q 810.9 639.2 771.9 581.4 Q 732.9 524.3 664.3 488.6 Q 652.2 481.9 652.2 472.5 Q 652.2 463.8 662.9 457 Q 718.1 422.1 748.3 372.3 Q 778.6 323.2 778.6 261.4 Q 778.6 191.5 741.6 136.3 Q 704 80.5 638.1 45.6 Q 570.2 9.2 482.8 0.5 Q 464.6 -1.5 458.5 4.5 Q 451.8 10.6 451.8 24 L 451.8 124.2 Q 451.8 135.6 457.2 142.4 Q 462.6 149.8 477.4 154.5 Q 523.1 166.6 551.3 198.8 Q 579.6 231.8 579.6 278.2 Q 579.6 326.6 550.7 359.5 Q 521.1 394.5 473.3 405.3 Q 461.2 408.6 457.2 412.7 Q 451.8 418 451.8 429.5 L 451.8 534.4 Q 451.8 554.5 473.3 559.9 Q 533.9 570.7 570.2 610.3 Q 605.8 650 605.8 703.8 Q 605.8 756.9 570.2 794.6 Q 535.2 832.9 475.4 845 Q 461.2 849 456.5 855.7 Q 451.8 862.5 451.8 874.6 L 451.8 975.4 Q 451.8 989.5 458.5 994.2 Q 465.3 1000.3 482.8 999 Z" },
    // '9'
    { 0.8667, "M 359 999 Q 388.6 1002.3 388.6 970 L 388.6 871.9 Q 388.6 855.7 383.9 847 Q 379.2 838.9 362.4 833.6 Q 329.5 827.5 305.9 807.3 Q 282.4 787.2 268.3 757.6 Q 250.8 730 218.5 730 L 96.1 730 Q 82.7 730 71.9 738.8 Q 59.8 748.2 65.9 768.3 Q 95.5 866.5 172.1 926.3 Q 248.8 985.5 359 999 Z M 474 998.3 Q 582.9 985.5 660.9 920.3 Q 738.2 855.7 779.9 746.8 Q 820.9 638.6 820.9 491.3 Q 820.9 398.5 802.8 319.9 Q 784.6 241.2 746.3 176.7 Q 702.6 104 634 57.7 Q 564.8 11.9 470.6 0.5 Q 445.1 -2.9 445.1 24 L 445.1 130.9 Q 445.1 153.1 470 161.2 Q 506.3 171.3 534.5 195.5 Q 562.8 219.7 578.9 254 Q 595 289.6 595 330.6 Q 595 378.4 571.5 417.4 Q 547.3 456.4 507.6 477.9 Q 467.3 500.1 417.5 500.1 Q 367.1 500.1 326.8 477.9 Q 286.4 455.7 263.6 416.7 Q 240 377.7 240 327.9 Q 240 287.6 256.2 253.3 Q 273 219 300.5 196.2 Q 329.5 172.6 365.1 162.5 Q 388.6 154.5 388.6 128.3 L 388.6 23.4 Q 388.6 -2.9 363.1 0.5 Q 269.6 11.3 197 57 Q 125.1 102 83.4 175.3 Q 42.4 247.3 42.4 339.4 Q 42.4 429.5 83.4 500.7 Q 123.7 572 197 612.3 Q 268.9 653.4 365.1 653.4 Q 412.2 653.4 456.5 641.9 Q 501.6 630.5 535.9 610.3 Q 571.5 588.8 598.4 559.2 Q 607.8 548.5 615.9 551.8 Q 624.6 555.2 623.3 568.6 Q 619.2 633.2 601.8 690.3 Q 583.6 746.1 552 783.8 Q 520.4 821.5 472.7 834.9 Q 445.1 844.3 445.1 871.2 L 445.1 972.1 Q 445.1 1002.3 474 998.3 Z" },
    // ':'
    { 0.3187, "M 159.3 377.7 Q 205.1 377.7 236.7 346.1 Q 268.3 314.5 268.3 268.8 Q 268.3 223.7 236.7 192.1 Q 205.1 160.5 159.3 160.5 Q 114.3 160.5 82.7 192.1 Q 50.4 223.7 50.4 268.8 Q 50.4 315.2 82.7 346.1 Q 114.3 377.7 159.3 377.7 Z M 159.3 858.4 Q 205.7 858.4 236.7 826.2 Q 268.3 794.6 268.3 749.5 Q 268.3 705.1 236.7 672.2 Q 205.1 640.6 159.3 640.6 Q 114.3 640.6 82.7 672.2 Q 50.4 704.5 50.4 749.5 Q 50.4 795.2 82.7 826.2 Q 114.3 858.4 159.3 858.4 Z" },
};

static constexpr VectorGlyphData kTallGlyphs[11] = {
    // '0'
    { 0.3388, "M 170.4 1000 Q 132.1 1000 101.3 982.9 Q 70.5 965.8 53 931.9 Q 35.6 898 35.6 848 L 35.6 152 Q 35.6 102 53 68.1 Q 70.5 34.2 101.3 17.1 Q 132.1 0 170.4 0 Q 208.8 0 238.9 17.1 Q 269 34.2 286.1 68.1 Q 303.2 102 303.2 152 L 303.2 848 Q 303.2 898 286.1 931.9 Q 269 965.8 238.9 982.9 Q 208.8 1000 170.4 1000 Z M 169.1 927.4 Q 186.2 927.4 198.2 918.9 Q 210.1 910.3 216.3 893.9 Q 222.5 877.5 222.5 854.9 L 222.5 145.1 Q 222.5 122.5 216.3 106.1 Q 210.1 89.7 198.2 81.1 Q 186.2 72.6 169.1 72.6 Q 152.6 72.6 140.7 81.1 Q 128.7 89.7 122.2 106.1 Q 115.7 122.5 115.7 145.1 L 115.7 854.9 Q 115.7 877.5 122.2 893.9 Q 128.7 910.3 140.7 918.9 Q 152.6 927.4 169.1 927.4 Z" },
    // '1'
    { 0.2444, "M 123.2 993.8 L 123.2 98.6 L 121.1 98.6 L 24 182.1 L 24 92.4 L 122.5 6.2 L 201.2 6.2 L 201.2 993.8 Z" },
    // '2'
    { 0.3210, "M 33.5 993.8 L 33.5 935.7 L 134.2 605.7 Q 160.2 515.4 175.6 450.4 Q 191 385.4 197.8 331.6 Q 204.7 277.9 204.7 222.5 L 204.7 137.6 Q 204.7 117 198.8 102.7 Q 193 88.3 182.4 80.4 Q 171.8 72.6 156.7 72.6 Q 141.7 72.6 131.1 80.8 Q 120.5 89 115 104 Q 109.5 119.1 109.5 140.3 L 109.5 327.2 L 31.5 327.2 L 31.5 141.7 Q 31.5 99.9 45.9 67.8 Q 60.2 35.6 88 17.8 Q 115.7 0 156.7 0 Q 197.1 0 225.5 17.5 Q 253.9 34.9 269 66.4 Q 284.1 97.9 284.1 139.6 L 284.1 219 Q 284.1 275.8 275.8 333.3 Q 267.6 390.8 248.5 464.4 Q 229.3 538 198.5 642.7 L 116.0 920.6 L 290.9 920.6 L 290.9 993.8 Z" },
    // '3'
    { 0.3299, "M 165.6 1000 Q 123.2 1000 93.8 982.2 Q 64.3 964.4 49.3 931.2 Q 34.2 898 34.2 853.5 L 34.2 693.4 L 111.6 693.4 L 111.6 856.9 Q 111.6 880.2 118.1 896 Q 124.6 911.7 136.2 919.9 Q 147.8 928.1 165 928.1 Q 181.4 928.1 193.4 919.9 Q 205.3 911.7 211.5 895.6 Q 217.7 879.5 217.7 856.9 L 217.7 594.1 Q 217.7 554.4 200.9 535.6 Q 184.1 516.8 152.6 516.8 L 120.5 516.8 L 120.5 446.3 L 151.3 446.3 Q 169.7 446.3 183.4 438.4 Q 197.1 430.5 204.3 414.1 Q 211.5 397.7 211.5 373.7 L 211.5 137.6 Q 211.5 116.4 205.7 101.6 Q 199.9 86.9 188.9 79.1 Q 178 71.2 163.6 71.2 Q 147.8 71.2 136.9 79.1 Q 125.9 86.9 120.5 101.6 Q 115 116.4 115 137.6 L 115 298.4 L 37.6 298.4 L 37.6 140.3 Q 37.6 98.6 52.4 67.1 Q 67.1 35.6 95.1 17.8 Q 123.2 0 163.6 0 Q 204 0 232.7 17.5 Q 261.5 34.9 276.2 66.4 Q 290.9 97.9 290.9 140.3 L 290.9 352.5 Q 290.9 390.1 282.3 416.8 Q 273.8 443.5 256.7 458.6 Q 239.6 473.6 214.9 477.1 L 214.9 479.8 Q 255.3 483.9 276.9 517.1 Q 298.4 550.3 298.4 610.5 L 298.4 853.5 Q 298.4 898 282 930.9 Q 265.6 963.7 235.8 981.9 Q 206 1000 165.6 1000 Z" },
    // '4'
    { 0.3552, "M 195.8 993.8 L 195.8 794.7 L 28.1 794.7 L 28.1 721.4 Q 37.6 651.6 46.5 587.6 Q 55.4 523.6 65.4 458.9 Q 75.3 394.3 86.6 325.1 Q 97.9 256 111.2 177.6 Q 124.6 99.2 141 6.2 L 272.4 6.2 L 272.4 722.1 L 330.6 722.1 L 330.6 794.7 L 272.4 794.7 L 272.4 993.8 Z M 100.6 722.1 L 195.8 722.1 L 196.4 76.7 L 191.6 76.7 Q 180 147.2 169.4 213.2 Q 158.8 279.3 149.6 342.6 Q 140.3 405.9 132.1 466.1 Q 123.9 526.4 116.4 584.5 Q 108.8 642.7 101.3 700.2 Z" },
    // '5'
    { 0.3320, "M 166.3 1000 Q 125.3 1000 96.2 981.5 Q 67.1 963 52 929.2 Q 37 895.3 37 849.4 L 37 709.1 L 116.4 709.1 L 116.4 856.3 Q 116.4 878.9 122.2 894.9 Q 128 911 139.6 919.2 Q 151.3 927.4 166.3 927.4 Q 182.1 927.4 193.4 919.2 Q 204.7 911 210.8 894.9 Q 217 878.9 217 856.3 L 217 488.7 Q 217 465.4 210.8 450 Q 204.7 434.6 193.7 426.1 Q 182.8 417.5 167.7 417.5 Q 145.1 417.5 131.1 436 Q 117 454.5 117 486.7 Q 117 509.9 117 533.5 Q 117 557.2 117 580.4 L 43.1 580.4 L 53.4 6.2 L 285.4 6.2 L 285.4 80.1 L 124.6 80.1 L 117.7 400.4 L 119.8 400.4 Q 125.3 387.4 135.9 375.8 Q 146.5 364.1 161.9 356.6 Q 177.3 349.1 197.8 349.1 Q 228.6 349.1 250.9 365.2 Q 273.1 381.2 285.1 411.4 Q 297.1 441.5 297.1 484.6 L 297.1 849.4 Q 297.1 896.6 281.3 930.2 Q 265.6 963.7 236.5 981.9 Q 207.4 1000 166.3 1000 Z" },
    // '6'
    { 0.3313, "M 167.7 1000 Q 136.2 1000 111.9 989.4 Q 87.6 978.8 70.5 958.9 Q 53.4 939.1 44.5 911 Q 35.6 883 35.6 847.4 L 35.6 147.8 Q 35.6 102.7 51 69.5 Q 66.4 36.3 95.8 18.1 Q 125.3 0 166.3 0 Q 206 0 234.8 17.8 Q 263.5 35.6 278.9 68.8 Q 294.3 102 294.3 147.2 L 294.3 276.5 L 217 276.5 L 217 140.3 Q 217 119.1 210.8 104 Q 204.7 89 193.7 80.8 Q 182.8 72.6 167 72.6 Q 149.9 72.6 138.6 81.1 Q 127.3 89.7 121.8 105.1 Q 116.4 120.5 116.4 141.7 L 116.4 402.5 L 118.4 402.5 Q 123.9 388.8 134.5 376.5 Q 145.1 364.1 160.8 355.6 Q 176.6 347 198.5 347 Q 228.6 347 251.5 363.1 Q 274.5 379.2 287.1 409 Q 299.8 438.7 299.8 481.2 L 299.8 848 Q 299.8 895.3 284.1 929.2 Q 268.3 963 238.5 981.5 Q 208.8 1000 167.7 1000 Z M 167.7 926.8 Q 182.8 926.8 194.4 918.9 Q 206 911 212.9 895.6 Q 219.7 880.2 219.7 856.9 L 219.7 488.7 Q 219.7 466.1 212.9 451.1 Q 206 436 194.7 428.1 Q 183.4 420.3 168.4 420.3 Q 152 420.3 140.3 428.8 Q 128.7 437.4 122.5 452.8 Q 116.4 468.2 116.4 488.7 L 116.4 856.3 Q 116.4 879.5 123.2 895.3 Q 130 911 141.7 918.9 Q 153.3 926.8 167.7 926.8 Z" },
    // '7'
    { 0.2971, "M 55.4 993.8 L 197.1 81.5 L 197.1 79.4 L 21.9 79.4 L 21.9 6.2 L 273.1 6.2 L 273.1 83.5 L 133.5 993.8 Z" },
    // '8'
    { 0.3388, "M 169.7 1000 Q 125.9 1000 95.5 981.5 Q 65 963 49.3 929.5 Q 33.5 896 33.5 850.8 L 33.5 605.7 Q 33.5 568.8 42.1 541.4 Q 50.7 514 68.1 496.6 Q 85.6 479.1 110.9 470.9 L 110.9 468.9 Q 78 457.9 59.2 426.8 Q 40.4 395.6 40.4 339.5 L 40.4 144.4 Q 40.4 100.6 55.4 68.1 Q 70.5 35.6 99.2 17.8 Q 128 0 169.7 0 Q 210.8 0 239.6 17.8 Q 268.3 35.6 283.4 67.8 Q 298.4 99.9 298.4 144.4 L 298.4 339.5 Q 298.4 395.6 279.6 426.8 Q 260.8 457.9 227.2 468.9 L 227.2 470.9 Q 253.3 479.1 270.7 496.6 Q 288.2 514 297.1 541.4 Q 306 568.8 306 605.7 L 306 850.8 Q 306 896.6 289.9 930.2 Q 273.8 963.7 243.3 981.9 Q 212.9 1000 169.7 1000 Z M 169.7 928.1 Q 186.9 928.1 199.5 919.6 Q 212.2 911 218.7 895.6 Q 225.2 880.2 225.2 858.3 L 225.2 577.7 Q 225.2 555.8 218.7 540.7 Q 212.2 525.7 199.9 517.1 Q 187.5 508.6 169.7 508.6 Q 152 508.6 139.6 517.1 Q 127.3 525.7 120.8 540.7 Q 114.3 555.8 114.3 577.7 L 114.3 858.3 Q 114.3 880.2 120.8 895.6 Q 127.3 911 139.6 919.6 Q 152 928.1 169.7 928.1 Z M 169.7 439.4 Q 185.5 439.4 196.4 432.2 Q 207.4 425.1 213.2 410.3 Q 219 395.6 219 373.7 L 219 136.2 Q 219 115.7 213.2 101 Q 207.4 86.2 196.4 78.7 Q 185.5 71.2 169.7 71.2 Q 154 71.2 143.1 78.7 Q 132.1 86.2 126.3 100.6 Q 120.5 115 120.5 136.2 L 120.5 373.7 Q 120.5 394.9 125.9 409.7 Q 131.4 424.4 142.7 431.9 Q 154 439.4 169.7 439.4 Z" },
    // '9'
    { 0.3313, "M 162.9 0 Q 194.4 0 219 10.6 Q 243.7 21.2 260.8 41.1 Q 277.9 60.9 286.4 89 Q 295 117 295 152.6 L 295 852.2 Q 295 897.3 279.6 930.5 Q 264.2 963.7 234.8 981.9 Q 205.3 1000 164.3 1000 Q 124.6 1000 95.8 982.2 Q 67.1 964.4 52 931.2 Q 37 898 37 852.8 L 37 723.5 L 113.6 723.5 L 113.6 859.7 Q 113.6 880.9 119.8 896 Q 125.9 911 137.2 919.2 Q 148.5 927.4 164.3 927.4 Q 180.7 927.4 192 918.9 Q 203.3 910.3 208.8 894.9 Q 214.2 879.5 214.2 858.3 L 214.2 597.5 L 212.2 597.5 Q 207.4 611.2 196.8 623.5 Q 186.2 635.9 170.1 644.4 Q 154 653 132.8 653 Q 102 653 79.4 636.9 Q 56.8 620.8 44.1 591 Q 31.5 561.3 31.5 518.8 L 31.5 152 Q 31.5 104.7 47.2 70.8 Q 63 37 92.7 18.5 Q 122.5 0 162.9 0 Z M 162.9 73.2 Q 147.8 73.2 136.2 81.1 Q 124.6 89 118.1 104.4 Q 111.6 119.8 111.6 143.1 L 111.6 511.3 Q 111.6 533.9 118.1 548.9 Q 124.6 564 135.9 571.9 Q 147.2 579.7 162.2 579.7 Q 179.3 579.7 190.6 571.2 Q 201.9 562.6 208.1 547.2 Q 214.2 531.8 214.2 511.3 L 214.2 143.7 Q 214.2 120.5 207.7 104.7 Q 201.2 89 189.6 81.1 Q 178 73.2 162.9 73.2 Z" },
    // ':'
    { 0.1848, "M 92.4 374.0 Q 69.8 374.0 54.4 358.3 Q 39.0 342.6 39.0 320.0 Q 39.0 296.8 54.4 281.4 Q 69.8 266.0 92.4 266.0 Q 115.0 266.0 130.0 281.4 Q 145.1 296.8 145.1 320.0 Q 145.1 342.6 130.0 358.3 Q 115.0 374.0 92.4 374.0 Z M 92.4 734.0 Q 69.8 734.0 54.4 718.3 Q 39.0 702.6 39.0 680.0 Q 39.0 656.8 54.4 641.4 Q 69.8 626.0 92.4 626.0 Q 115.0 626.0 130.0 641.4 Q 145.1 656.8 145.1 680.0 Q 145.1 702.6 130.0 718.3 Q 115.0 734.0 92.4 734.0 Z" },
};

static constexpr VectorGlyphData kRailsGlyphs[11] = {
    // '0'
    { 0.8184, "M 363.3 970.7 L 363.3 1000 L 367.3 1000 Q 546.9 1000 649.4 873.6 Q 751.8 748.5 751.8 501 Q 751.8 253.5 649.4 128.4 Q 546.9 2.7 367.3 2.7 L 363.3 2.7 L 363.3 31.9 L 367.3 31.9 Q 526.9 31.9 621.4 152.4 Q 715.9 272.8 715.9 501 Q 715.9 729.2 621.4 849.6 Q 526.3 970.7 367.3 970.7 Z M 586.8 822.4 Q 668.7 713.9 668.7 501 Q 668.7 288.1 586.8 179.6 Q 505 71.2 367.3 71.2 Q 228.9 71.2 148.4 179.6 Q 66.5 288.1 66.5 501 Q 66.5 713.9 148.4 822.4 Q 229.5 931.5 367.3 931.5 Q 505 931.5 586.8 822.4 Z M 367.3 898.2 Q 246.2 898.2 175 796.4 Q 103.1 695.3 103.1 501 Q 103.1 306.7 175 205.6 Q 246.2 104.5 367.3 104.5 Q 489 104.5 560.9 205.6 Q 632.1 306.7 632.1 501 Q 632.1 695.3 560.9 796.4 Q 489 898.2 367.3 898.2 Z M 371.3 858.9 L 371.3 829.7 L 367.3 829.7 Q 284.8 829.7 236.2 745.2 Q 187 660.7 187 501 Q 187 341.3 236.2 256.8 Q 284.8 173 367.3 173 L 371.3 173 L 371.3 143.7 L 367.3 143.7 Q 268.1 143.7 209.6 232.2 Q 150.4 321.4 150.4 501 Q 150.4 680.6 209.6 769.8 Q 268.8 858.9 367.3 858.9 Z" },
    // '1'
    { 0.4923, "M 277.4 981.4 L 312 981.4 L 312 21.3 L 277.4 21.3 Z M 395.9 21.3 L 361.3 21.3 L 361.3 981.4 L 395.9 981.4 Z M 232.2 103.1 L 232.2 64.5 L 19.3 200.3 L 19.3 238.9 Z M 232.2 154.4 L 19.3 290.1 L 19.3 328.7 L 232.2 192.9 Z" },
    // '2'
    { 0.7432, "M 81.2 875.6 L 81.2 908.2 L 692.6 908.2 L 692.6 875.6 L 127.1 875.6 L 435.8 548.9 Q 517 462.4 546.9 401.9 Q 577.5 340 577.5 274.8 Q 577.5 214.9 546.2 167.7 Q 514.3 121.8 457.8 95.1 Q 401.2 69.2 327.3 69.2 Q 252.8 69.2 194.9 99.1 Q 137.1 129.1 104.5 181.6 Q 71.2 234.9 71.2 302.1 L 71.2 310 L 107.1 310 L 107.1 302.1 Q 107.1 243.5 135.7 198.9 Q 165 153 214.2 127.7 Q 263.5 101.8 327.3 101.8 Q 423.2 101.8 481.7 149.7 Q 540.9 198.9 540.9 274.8 Q 540.9 332 513.6 389.9 Q 487 446.4 412.5 525 Z M 81.8 948.1 L 81.8 981.4 L 692.6 981.4 L 692.6 948.1 Z M 155 301.4 L 155 310 L 191 310 L 191 301.4 Q 191 246.8 231.5 208.9 Q 271.5 171 327.3 171 L 331.3 171 L 331.3 141.7 L 327.3 141.7 Q 252.8 141.7 204.3 186.3 Q 155 231.5 155 301.4 Z M 477.7 568.9 L 221.6 838.3 L 266.1 838.3 L 504.3 592.8 Q 566.2 528.9 599.5 479 Q 633.4 428.5 647.4 378.6 Q 661.3 329.3 661.3 274.8 Q 661.3 192.9 620.1 130.4 Q 579.5 69.9 503.7 34.6 Q 429.8 0 327.3 0 L 322.7 0 L 322.7 29.3 L 327.3 29.3 Q 415.2 29.3 483 60.5 Q 548.9 91.8 587.5 147.7 Q 624.8 204.3 624.8 274.8 Q 624.8 324 611.4 369.9 Q 598.8 413.8 566.2 461.7 Q 532.9 511.6 477.7 568.9 Z" },
    // '3'
    { 0.7731, "M 348.6 970.7 L 348.6 1000 L 352.6 1000 Q 462.4 1000 542.2 963.4 Q 624.1 926.8 668.7 861.6 Q 713.2 797.1 713.2 709.2 Q 713.2 610.1 663.3 544.9 Q 612.1 479.7 523 461.7 L 523.6 487 Q 600.1 459.7 640.1 401.9 Q 681.3 343.3 681.3 266.1 Q 681.3 145.7 590.2 73.9 Q 499 2.7 345.3 2.7 L 341.3 2.7 L 341.3 31.9 L 345.3 31.9 Q 433.8 31.9 501.7 61.2 Q 568.2 89.8 605.5 143 Q 642.7 196.3 642.7 266.1 Q 642.7 341.3 602.1 395.9 Q 561.5 450.4 488.4 471.7 L 488.4 482.4 Q 569.5 493 622.8 556.2 Q 674.7 620.1 674.7 709.2 Q 674.7 785.1 633.4 844.3 Q 591.5 904.2 519.6 936.8 Q 447.1 970.7 352.6 970.7 Z M 79.8 282.1 L 116.4 282.1 Q 119.1 200.9 182.3 151.7 Q 244.8 103.1 345.3 103.1 Q 437.1 103.1 493.7 147.7 Q 550.9 192.9 550.9 266.1 Q 550.9 338 497.7 381.9 Q 445.1 426.5 358 426.5 L 285.4 426.5 L 285.4 459.1 L 358 459.1 Q 463.7 459.1 526.3 406.5 Q 588.8 354.6 588.8 266.1 Q 588.8 179.6 521.6 124.4 Q 454.4 69.9 345.3 69.9 Q 268.1 69.9 210.2 96.5 Q 151.7 123.1 117.1 171 Q 83.2 217.6 79.8 282.1 Z M 163 282.1 L 198.9 282.1 Q 201.6 235.5 244.8 203.6 Q 286.8 171.7 345.3 171.7 L 350 171.7 L 350 142.4 L 345.3 142.4 Q 267.5 142.4 217.6 180.3 Q 167 218.9 163 282.1 Z M 179 709.2 L 143 709.2 Q 147.7 777.1 204.9 818.4 Q 261.5 858.9 352.6 858.9 L 356.6 858.9 L 356.6 829.7 L 352.6 829.7 Q 280.1 829.7 232.2 795.7 Q 184.3 763.1 179 709.2 Z M 95.8 709.2 L 59.9 709.2 Q 62.5 811 143 870.9 Q 221.6 931.5 352.6 931.5 Q 433.1 931.5 493 902.9 Q 553.6 874.9 587.5 825 Q 620.8 774.5 620.8 709.2 Q 620.8 611.4 550.9 556.9 Q 481.7 502.3 358 502.3 L 285.4 502.3 L 285.4 534.9 L 358 534.9 Q 463.7 534.9 523 581.5 Q 582.8 628.7 582.8 709.2 Q 582.8 793.7 519 845.6 Q 455.8 898.2 352.6 898.2 Q 238.2 898.2 169 847 Q 99.8 795.7 95.8 709.2 Z" },
    // '4'
    { 0.7725, "M 33.3 684 L 33.3 716.6 L 473.1 716.6 L 473.1 684 L 72.5 684 Q 143 564.9 240.2 415.8 Q 340 264.1 459.7 89.2 L 459.7 24 Q 406.5 100.5 314.7 239.5 Q 256.8 327.3 168.3 466.4 Q 107.8 560.9 33.3 684 Z M 155 649.4 L 191.6 649.4 Q 211.6 614.1 232.2 580.2 Q 247.5 554.9 295.4 478.4 Q 342 405.2 365.3 369.3 Q 423.8 280.8 426.5 276.8 Q 453.8 236.2 462.4 225.5 L 462.4 167.7 Q 395.9 263.5 341.3 347.3 Q 282.1 438.5 233.5 517 Q 192.9 582.8 155 649.4 Z M 33.3 765.8 L 33.3 798.4 L 473.1 798.4 L 473.1 765.8 Z M 507.7 21.3 L 507.7 981.4 L 542.2 981.4 L 542.2 21.3 Z M 591.5 21.3 L 591.5 716.6 L 745.8 716.6 L 745.8 684 L 626.1 684 L 626.1 21.3 Z M 591.5 765.8 L 591.5 981.4 L 626.1 981.4 L 626.1 798.4 L 745.8 798.4 L 745.8 765.8 Z" },
    // '5'
    { 0.7678, "M 497.7 897.5 Q 558.9 864.3 594.1 805.1 Q 628.7 746.5 628.7 670 Q 628.7 593.5 596.1 534.9 Q 563.5 477 505.7 442.4 Q 447.1 409.2 373.3 409.2 Q 321.4 409.2 275.4 430.5 Q 230.2 452.4 204.3 490.4 L 246.2 53.9 L 664.7 53.9 L 664.7 21.3 L 212.2 21.3 L 161 560.2 L 192.3 560.2 Q 248.2 445.1 373.3 445.1 Q 438.5 445.1 487 473.7 Q 536.3 503 564.9 552.9 Q 592.8 604.1 592.8 670 Q 592.8 736.5 562.9 787.8 Q 531.6 840.3 479 868.9 Q 425.8 898.2 356.6 898.2 Q 254.2 898.2 187.6 846.3 Q 119.8 793.7 113.1 709.9 L 76.5 709.9 Q 79.2 774.5 117.1 825 Q 154.4 874.9 215.6 902.9 Q 276.8 931.5 356.6 931.5 Q 436.5 931.5 497.7 897.5 Z M 358 858.9 L 361.9 858.9 L 361.9 829.7 L 358 829.7 Q 292.1 829.7 247.5 796.4 Q 202.9 763.8 196.9 709.9 L 160.3 709.9 Q 165 776.4 219.6 817.7 Q 274.1 858.9 358 858.9 Z M 129.7 21.3 L 78.5 560.2 L 114.4 560.2 L 165.7 21.3 Z M 352 970.7 L 352 1000 L 356.6 1000 Q 464.4 1000 545.6 958.1 Q 626.1 917.5 671.3 841.7 Q 715.9 767.1 715.9 666 Q 715.9 564.9 674.7 489.7 Q 632.7 416.5 556.9 375.2 Q 481 335.3 376.6 335.3 L 366.6 335.3 Q 359.9 335.3 356.6 336 L 356.6 364.6 L 372.6 364.6 Q 467.1 364.6 535.6 401.2 Q 604.8 438.5 642.7 506.3 Q 680 574.9 680 666 Q 680 755.8 639.4 824.4 Q 598.8 893.5 525.6 932.1 Q 453.1 970.7 356.6 970.7 Z M 285.4 93.8 L 282.8 126.4 L 664.7 126.4 L 664.7 93.8 Z" },
    // '6'
    { 0.7898, "M 368.6 926.8 Q 450.4 926.8 513 894.2 Q 574.9 862.9 611.4 805.1 Q 646.7 747.8 646.7 674 Q 646.7 594.8 611.4 533.6 Q 576.2 473.7 513 438.5 Q 450.4 403.9 368.6 403.9 Q 294.1 403.9 232.9 439.1 Q 171 475.7 136.4 536.3 Q 100.5 596.8 100.5 674 Q 100.5 745.8 136.4 802.4 Q 171 860.3 232.9 893.5 Q 294.1 926.8 368.6 926.8 Z M 369.3 854.3 L 373.9 854.3 L 373.9 825.7 L 369.3 825.7 Q 300.1 825.7 256.8 783.1 Q 212.2 740.5 212.2 676.6 Q 212.2 602.8 256.8 554.2 Q 300.7 505.7 369.3 505.7 L 373.9 505.7 L 373.9 476.4 L 369.3 476.4 Q 312 476.4 269.5 503 Q 226.2 529.6 200.9 574.9 Q 176.3 619.4 176.3 676.6 Q 176.3 751.2 230.2 802.4 Q 284.1 854.3 369.3 854.3 Z M 368.6 894.2 Q 303.4 894.2 250.2 864.9 Q 198.3 836.3 167 786.4 Q 136.4 737.2 136.4 674 Q 136.4 605.5 167 552.2 Q 198.9 497.7 250.2 467.7 Q 302.7 437.1 368.6 437.1 Q 439.1 437.1 494.3 467.1 Q 548.9 497 580.2 550.2 Q 610.8 603.5 610.8 674 Q 610.8 739.2 580.2 788.4 Q 549.6 838.3 494.3 866.3 Q 439.1 894.2 368.6 894.2 Z M 364.6 966.7 L 364.6 996 L 368.6 996 Q 477.7 996 558.9 956.1 Q 640.7 915.5 685.3 843.6 Q 729.9 771.1 729.9 674 Q 729.9 570.9 685.3 495.7 Q 640.7 421.2 558.9 377.2 Q 478.4 335.3 368.6 335.3 L 364.6 335.3 L 364.6 364.6 L 368.6 364.6 Q 464.4 364.6 537.6 403.9 Q 610.8 443.1 652 512.3 Q 693.3 582.8 693.3 674 Q 693.3 759.8 652 826.3 Q 611.4 892.2 537.6 929.5 Q 464.4 966.7 368.6 966.7 Z M 135.1 471.7 L 164.3 443.8 Q 169.7 364.6 195.6 305.4 Q 221.6 244.2 266.1 209.6 Q 310.7 174.3 368.6 174.3 L 373.3 174.3 L 373.3 145 L 368.6 145 Q 297.4 145 246.2 187.6 Q 194.3 230.2 165.7 304.1 Q 137.1 377.2 135.1 471.7 Z M 66.5 517.6 L 66.5 583.5 L 92.5 528.9 Q 95.1 331.3 169 217.6 Q 242.2 105.8 368.6 105.8 Q 421.8 105.8 469.7 125.1 Q 515 145 546.2 179 Q 576.8 214.2 581.5 256.8 L 617.4 256.8 Q 611.4 206.3 576.2 163.7 Q 540.3 121.8 486.4 97.1 Q 432.5 72.5 368.6 72.5 Q 276.1 72.5 208.3 126.4 Q 140.4 181 103.8 280.8 Q 66.5 381.2 66.5 517.6 Z M 665.3 256.8 L 701.3 256.8 Q 695.9 182.3 651.4 125.7 Q 607.5 69.9 533.6 36.6 Q 461.7 4 368.6 4 L 364.6 4 L 364.6 33.3 L 368.6 33.3 Q 447.1 33.3 513.6 62.5 Q 579.5 91.8 620.1 142.4 Q 660 192.3 665.3 256.8 Z" },
    // '7'
    { 0.6873, "M 610.1 53.9 L 137.7 981.4 L 179 981.4 L 644 53.9 L 644 21.3 L 43.2 21.3 L 43.2 53.9 Z M 644 151.7 L 230.9 981.4 L 271.5 981.4 L 644 223.6 Z M 43.2 97.8 L 43.2 130.4 L 519.6 130.4 L 536.9 97.8 Z" },
    // '8'
    { 0.7804, "M 337.3 970.7 L 337.3 1000 L 342 1000 Q 452.4 1000 536.3 964.1 Q 620.8 927.5 667.3 863.6 Q 713.9 799.1 713.9 714.6 Q 713.9 636.1 664.7 566.9 Q 614.8 497.7 520.3 477 L 521 493 Q 599.5 464.4 640.7 401.9 Q 682 340.7 682 274.1 Q 682 191.6 639.4 131.1 Q 596.1 69.2 520.3 35.9 Q 443.8 2 342 2 L 337.3 2 L 337.3 24 L 342 24 Q 431.1 24 499 56.6 Q 568.2 89.8 606.8 145 Q 646 202.3 646 274.1 Q 646 348 601.5 403.2 Q 556.9 459.1 488.4 475.7 L 488.4 495.7 Q 541.6 503.7 583.5 534.3 Q 626.1 564.9 652 612.1 Q 678 659.3 678 714.6 Q 678 787.8 634.7 846.3 Q 590.2 904.9 515 937.5 Q 438.5 970.7 342 970.7 Z M 563.5 164.3 Q 530.9 117.8 473.7 90.5 Q 417.8 63.9 342 63.9 Q 265.5 63.9 209.6 90.5 Q 152.4 117.1 119.1 164.3 Q 86.5 210.9 86.5 274.1 Q 86.5 336 119.1 382.6 Q 152.4 429.8 209.6 456.4 Q 265.5 483 342 483 Q 417.8 483 473.7 456.4 Q 530.9 429.1 563.5 382.6 Q 595.5 336 595.5 274.1 Q 595.5 212.2 563.5 164.3 Z M 123.1 274.1 Q 123.1 196.3 184.3 147 Q 245.5 97.8 342 97.8 Q 405.9 97.8 455.1 120.4 Q 503.7 143 532.9 183.6 Q 560.9 223.6 560.9 274.1 Q 560.9 354 500.3 403.9 Q 439.1 453.8 342 453.8 Q 244.8 453.8 183.6 403.9 Q 123.1 355.3 123.1 274.1 Z M 209.6 274.1 Q 209.6 228.2 247.5 197.6 Q 284.1 167 342 167 L 346 167 L 346 137.7 L 342 137.7 Q 267.5 137.7 220.2 175.6 Q 173 213.6 173 274.1 Q 173 336 220.2 375.2 Q 267.5 414.5 342 414.5 L 346 414.5 L 346 385.2 L 342 385.2 Q 284.8 385.2 247.5 353.3 Q 209.6 322.7 209.6 274.1 Z M 627.4 709.2 Q 627.4 611.4 553.6 558.2 Q 480.4 505.7 342 505.7 Q 213.6 505.7 140.4 560.9 Q 66.5 616.8 66.5 713.9 Q 66.5 813.7 141.1 872.3 Q 216.2 931.5 342 931.5 Q 425.8 931.5 489.7 902.9 Q 554.2 874.3 590.8 823.7 Q 627.4 774.5 627.4 709.2 Z M 102.5 713.9 Q 102.5 632.7 168.3 583.5 Q 232.9 534.9 342 534.9 Q 459.1 534.9 525.6 581.5 Q 591.5 628.7 591.5 709.2 Q 591.5 763.1 559.5 806.4 Q 526.3 850.3 471.1 873.6 Q 415.2 898.2 342 898.2 Q 232.9 898.2 168.3 847.6 Q 102.5 797.7 102.5 713.9 Z M 231.5 635.4 Q 274.8 604.1 342 604.1 L 346 604.1 L 346 574.9 L 342 574.9 Q 254.2 574.9 203.6 612.8 Q 153 650.7 153 715.9 Q 153 781.8 203.6 820.4 Q 254.2 858.9 342 858.9 L 346 858.9 L 346 829.7 L 342 829.7 Q 274.1 829.7 231.5 797.7 Q 189 765.8 189 715.9 Q 189 666 231.5 635.4 Z" },
    // '9'
    { 0.7898, "M 324.7 930.1 Q 471.1 930.1 553.6 810.4 Q 635.4 691.3 635.4 478.4 Q 635.4 368.6 600.8 276.8 Q 566.2 184.3 498.3 127.7 Q 429.8 71.9 328 71.9 Q 252.8 71.9 192.3 105.8 Q 130.4 140.4 95.8 197.6 Q 59.9 255.5 59.9 328 Q 59.9 405.2 95.8 465.7 Q 130.4 526.9 192.3 563.5 Q 252.8 599.5 328 599.5 Q 395.2 599.5 450.4 575.5 Q 505.7 552.2 543.6 507.7 Q 581.5 462.4 595.5 399.9 Q 599.5 438.5 599.5 478.4 Q 599.5 678 527.6 787.8 Q 455.8 897.5 324.7 897.5 Q 227.5 897.5 170.3 855 Q 111.1 813 100.5 734.5 L 64.5 734.5 Q 74.5 827 143.7 878.2 Q 212.9 930.1 324.7 930.1 Z M 324.7 858.3 L 328.7 858.3 L 328.7 828.3 L 324.7 828.3 Q 272.8 828.3 232.2 800.4 Q 191.6 773.8 184.3 734.5 L 148.4 734.5 Q 154.4 787.1 205.6 822.4 Q 256.8 858.3 324.7 858.3 Z M 324.7 635.4 L 324.7 664.7 L 334.7 664.7 Q 409.2 664.7 473.1 636.1 Q 538.9 606.8 564.2 563.5 L 568.2 526.3 Q 534.9 580.2 473.1 607.5 Q 409.8 635.4 324.7 635.4 Z M 328.7 526.9 L 332.7 526.9 L 332.7 497.7 L 328.7 497.7 Q 262.1 497.7 216.9 447.8 Q 171 398.5 171 326 Q 171 261.5 216.9 217.6 Q 262.1 173.7 328.7 173.7 L 332.7 173.7 L 332.7 144.4 L 328.7 144.4 Q 244.8 144.4 190.3 195.6 Q 135.7 246.2 135.7 326 Q 135.7 383.9 161 429.1 Q 186.3 475 229.5 501 Q 273.5 526.9 328.7 526.9 Z M 328 566.2 Q 262.8 566.2 209.6 534.9 Q 157.7 504.3 126.4 449.1 Q 95.8 395.9 95.8 328 Q 95.8 264.8 126.4 214.2 Q 157.7 163 209.6 134.4 Q 262.8 105.1 328 105.1 Q 395.9 105.1 451.1 136.4 Q 504.3 167.7 538.3 221.6 Q 570.2 275.4 570.2 342 Q 570.2 405.2 538.9 456.4 Q 506.3 508.3 452.4 536.9 Q 397.2 566.2 328 566.2 Z M 320.7 970.1 L 320.7 999.3 L 324.7 999.3 Q 514.3 999.3 618.8 862.9 Q 723.2 727.9 723.2 478.4 Q 723.2 252.2 619.4 127.7 Q 515.6 3.3 328 3.3 L 324 3.3 L 324 32.6 L 328 32.6 Q 437.8 32.6 518.3 87.2 Q 598.1 141.7 643.4 241.5 Q 687.3 342 687.3 478.4 Q 687.3 632.1 644 742.5 Q 600.8 852.3 519 911.5 Q 438.5 970.1 324.7 970.1 Z" },
    // ':'
    { 0.3200, "M 123.8 366.6 L 123.8 391.9 Q 178.3 391.9 216.2 356 Q 253.5 320 253.5 268.8 Q 253.5 217.6 216.2 181.6 Q 178.3 145.7 123.8 145.7 L 123.8 171 Q 167.7 172.3 194.9 199.6 Q 222.9 228.2 222.9 268.8 Q 222.9 309.4 194.9 337.3 Q 166.3 365.3 123.8 366.6 Z M 79.2 713.2 Q 59.9 732.5 59.9 758.5 Q 59.9 784.4 79.2 803.7 Q 97.8 822.4 123.8 822.4 Q 149.7 822.4 168.3 803.7 Q 187 785.1 187 758.5 Q 187 731.9 168.3 713.2 Q 149.7 694.6 123.8 694.6 Q 97.8 694.6 79.2 713.2 Z M 99.1 782.4 Q 89.2 771.1 89.2 758.5 Q 89.2 745.8 99.1 734.5 Q 109.1 723.9 123.8 723.9 Q 138.4 723.9 148.4 734.5 Q 157.7 745.8 157.7 758.5 Q 157.7 771.1 148.4 782.4 Q 138.4 793.1 123.8 793.1 Q 109.1 793.1 99.1 782.4 Z M 123.8 856.3 L 123.8 881.6 Q 178.3 881.6 216.2 845.6 Q 253.5 809.7 253.5 758.5 Q 253.5 707.3 216.2 671.3 Q 178.3 635.4 123.8 635.4 L 123.8 660.7 Q 167.7 662 194.9 689.3 Q 222.9 718.6 222.9 758.5 Q 222.9 799.1 194.9 827 Q 166.3 855 123.8 856.3 Z M 79.2 223.6 Q 59.9 242.8 59.9 268.8 Q 59.9 294.7 79.2 314 Q 97.8 332.7 123.8 332.7 Q 149.7 332.7 168.3 314 Q 187 295.4 187 268.8 Q 187 242.2 168.3 223.6 Q 149.7 204.9 123.8 204.9 Q 97.8 204.9 79.2 223.6 Z M 99.1 292.7 Q 89.2 281.4 89.2 268.8 Q 89.2 256.2 99.1 244.8 Q 109.1 234.2 123.8 234.2 Q 138.4 234.2 148.4 244.8 Q 157.7 256.2 157.7 268.8 Q 157.7 281.4 148.4 292.7 Q 138.4 303.4 123.8 303.4 Q 109.1 303.4 99.1 292.7 Z" },
};


inline const VectorGlyphData& GetVectorGlyph(const std::wstring& style, wchar_t ch) {
    int idx = GlassGlyphIndex(ch);
    if (idx < 0) idx = 0;
    if (style == L"macosTall") return kTallGlyphs[idx];
    if (style == L"macosRails") return kRailsGlyphs[idx];
    return kStencilGlyphs[idx];
}

inline double GetVectorTabularAdvanceRatio(const std::wstring& style) {
    const VectorGlyphData* tbl = (style == L"macosTall") ? kTallGlyphs
                            : (style == L"macosRails") ? kRailsGlyphs
                                                       : kStencilGlyphs;
    double maxAdv = 0.0;
    for (int i = 0; i < 10; ++i) {
        if (tbl[i].advanceRatio > maxAdv) maxAdv = tbl[i].advanceRatio;
    }
    return maxAdv;
}

inline void GetTallWeightOffset(double stretchRatio, double& outOx, double& outOy) {
    const auto& fw = g_settings.macosGlass.fontWeight;
    double ox = 0.0;
    if (fw == L"thin") ox = -11.0;
    else if (fw == L"light") ox = -5.0;
    else if (fw == L"semibold") ox = 7.0;
    else if (fw == L"bold") ox = 13.0;
    else ox = 0.0; // default / normal: base contour at 175% stretch

    // Compensate vertical bar thickness for verticalStretch so horizontal bars and
    // vertical stems remain optically uniform from 100% to 240% across all weights.
    double safeStretch = std::max(0.1, stretchRatio);
    double oy = ((36.3 + ox) / safeStretch) - 36.3;
    oy = std::clamp(oy, -19.0, 19.0);
    outOx = ox;
    outOy = oy;
}

struct ParsedGlyphSeg {
    bool isQuad = false;
    double x1 = 0.0, y1 = 0.0;
    double x2 = 0.0, y2 = 0.0;
};

struct ParsedGlyphContour {
    double startX = 0.0, startY = 0.0;
    std::vector<ParsedGlyphSeg> segs;
};

inline std::pair<double, double> OutwardUnitNormal(double dx, double dy) {
    double len = std::hypot(dx, dy);
    if (len < 1e-6) return { 0.0, 0.0 };
    // TrueType outer contours become CCW in Y-down; outward normal is (dy, -dx)/len
    return { dy / len, -dx / len };
}

inline std::pair<double, double> MiterOffset(
    std::pair<double, double> n1,
    std::pair<double, double> n2,
    double ox,
    double oy)
{
    double mx = n1.first + n2.first;
    double my = n1.second + n2.second;
    double mlen = std::hypot(mx, my);
    if (mlen < 1e-4) return { n1.first * ox, n1.second * oy };
    double dot = n1.first * n2.first + n1.second * n2.second;
    double denom = std::max(0.65, 1.0 + dot);
    double sx = mx / denom;
    double sy = my / denom;
    double slen = std::hypot(sx, sy);
    double maxMiter = (dot < -0.45) ? 1.08 : 1.42;
    if (slen > maxMiter) {
        sx = (sx / slen) * maxMiter;
        sy = (sy / slen) * maxMiter;
    }
    return { sx * ox, sy * oy };
}

// Parses, scales, offsets, and self-intersection-trims a custom vector glyph ONCE into
// a reusable CachedGlyphOutline (coordinates relative to glyph origin (0, 0)).
CachedGlyphOutline BuildVectorGlyphOutline(
    const char* d,
    double scaleX,
    double scaleY,
    double offsetX = 0.0,
    double offsetY = 0.0,
    bool isTallColon = false)
{
    CachedGlyphOutline out;
    out.windingNonzero = true;
    if (!d) return out;

    double ox = isTallColon ? (offsetX * 0.65) : offsetX;
    double oy = isTallColon ? (offsetX * 0.65) : offsetY;
    bool hasOffset = (std::abs(ox) > 1e-5 || std::abs(oy) > 1e-5);
    const char* p = d;

    // Parse all contours (automatically appending explicit closing edge if last endpoint != start)
    std::vector<ParsedGlyphContour> contours;
    ParsedGlyphContour current;
    bool inContour = false;

    auto finishContour = [&]() {
        if (!inContour || current.segs.empty()) {
            current = ParsedGlyphContour{};
            inContour = false;
            return;
        }
        const auto& last = current.segs.back();
        if (std::hypot(last.x2 - current.startX, last.y2 - current.startY) > 0.01) {
            current.segs.push_back({ false, 0.0, 0.0, current.startX, current.startY });
        }
        contours.push_back(std::move(current));
        current = ParsedGlyphContour{};
        inContour = false;
    };

    while (*p) {
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n' || *p == ',') ++p;
        if (!*p) break;
        char cmd = *p++;
        if (cmd == 'M') {
            double x = 0.0, y = 0.0;
            if (!ParseAsciiDouble(p, x) || !ParseAsciiDouble(p, y)) break;
            finishContour();
            current.startX = x;
            current.startY = y;
            inContour = true;
        } else if (cmd == 'L' && inContour) {
            double x = 0.0, y = 0.0;
            if (!ParseAsciiDouble(p, x) || !ParseAsciiDouble(p, y)) break;
            current.segs.push_back({ false, 0.0, 0.0, x, y });
        } else if (cmd == 'Q' && inContour) {
            double x1 = 0.0, y1 = 0.0, x2 = 0.0, y2 = 0.0;
            if (!ParseAsciiDouble(p, x1) || !ParseAsciiDouble(p, y1) ||
                !ParseAsciiDouble(p, x2) || !ParseAsciiDouble(p, y2)) break;
            current.segs.push_back({ true, x1, y1, x2, y2 });
        } else if (cmd == 'Z' && inContour) {
            finishContour();
        }
    }
    finishContour();

    for (const auto& c : contours) {
        size_t n = c.segs.size();
        if (n == 0) continue;

        // Keep tall colon dots perfectly circular and vertically centered regardless of verticalStretch
        double cyAnchor = (isTallColon && c.startY < 500.0) ? 320.0 : 680.0;
        auto MapXY = [&](double x, double y) -> std::pair<float, float> {
            if (isTallColon) {
                return { (float)(x * scaleX), (float)(cyAnchor * scaleY + (y - cyAnchor) * scaleX) };
            }
            return { (float)(x * scaleX), (float)(y * scaleY) };
        };

        if (!hasOffset) {
            CachedFigure fig;
            fig.isFilled = true;
            fig.isClosed = true;
            auto stPt = MapXY(c.startX, c.startY);
            fig.startX = stPt.first;
            fig.startY = stPt.second;
            fig.segs.reserve(n);
            for (const auto& s : c.segs) {
                CachedSeg cs;
                if (!s.isQuad) {
                    cs.type = 0;
                    auto ep = MapXY(s.x2, s.y2);
                    cs.x1 = ep.first;
                    cs.y1 = ep.second;
                } else {
                    cs.type = 1;
                    auto cp = MapXY(s.x1, s.y1);
                    auto ep = MapXY(s.x2, s.y2);
                    cs.x1 = cp.first;
                    cs.y1 = cp.second;
                    cs.x2 = ep.first;
                    cs.y2 = ep.second;
                }
                fig.segs.push_back(cs);
            }
            out.figures.push_back(std::move(fig));
            continue;
        }

        std::vector<std::pair<double, double>> pts;
        pts.reserve(n + 1);
        pts.emplace_back(c.startX, c.startY);

        std::vector<std::pair<double, double>> startNorms;
        std::vector<std::pair<double, double>> endNorms;
        startNorms.reserve(n);
        endNorms.reserve(n);

        double px = c.startX, py = c.startY;
        for (size_t i = 0; i < n; ++i) {
            const auto& s = c.segs[i];
            if (!s.isQuad) {
                auto nv = OutwardUnitNormal(s.x2 - px, s.y2 - py);
                startNorms.push_back(nv);
                endNorms.push_back(nv);
                px = s.x2;
                py = s.y2;
            } else {
                auto nv1 = OutwardUnitNormal(s.x1 - px, s.y1 - py);
                auto nv2 = OutwardUnitNormal(s.x2 - s.x1, s.y2 - s.y1);
                if (nv1.first * nv1.first + nv1.second * nv1.second < 1e-6) {
                    nv1 = OutwardUnitNormal(s.x2 - px, s.y2 - py);
                }
                if (nv2.first * nv2.first + nv2.second * nv2.second < 1e-6) {
                    nv2 = nv1;
                }
                startNorms.push_back(nv1);
                endNorms.push_back(nv2);
                px = s.x2;
                py = s.y2;
            }
            pts.emplace_back(px, py);
        }

        std::vector<std::pair<double, double>> offPts;
        offPts.reserve(n + 1);
        for (size_t i = 0; i <= n; ++i) {
            size_t prevIdx = (i == 0) ? (n - 1) : (i - 1);
            size_t nextIdx = (i == n) ? 0 : i;
            auto sh = MiterOffset(endNorms[prevIdx], startNorms[nextIdx], ox, oy);
            offPts.emplace_back(pts[i].first + sh.first, pts[i].second + sh.second);
        }

        struct OffsetSeg {
            bool isQuad = false;
            double x0 = 0.0, y0 = 0.0;
            double x1 = 0.0, y1 = 0.0;
            double x2 = 0.0, y2 = 0.0;
        };

        std::vector<OffsetSeg> osegs;
        osegs.reserve(n);
        for (size_t i = 0; i < n; ++i) {
            const auto& s = c.segs[i];
            OffsetSeg os;
            os.isQuad = s.isQuad;
            os.x0 = offPts[i].first;
            os.y0 = offPts[i].second;
            os.x2 = offPts[i + 1].first;
            os.y2 = offPts[i + 1].second;
            if (s.isQuad) {
                auto shQ = MiterOffset(startNorms[i], endNorms[i], ox, oy);
                os.x1 = s.x1 + shQ.first;
                os.y1 = s.y1 + shQ.second;
            }
            osegs.push_back(os);
        }

        // Remove local self-intersecting offset loops at acute concave notches and
        // narrow inner counters (e.g. '4' apex, '1'/'5'/'6'/'9' crotches at Bold/SemiBold).
        auto segIntersect = [](double ax, double ay, double bx, double by,
                               double cx, double cy, double dx, double dy,
                               double& outT, double& outU, double& outIx, double& outIy) -> bool {
            double rx = bx - ax, ry = by - ay;
            double sx = dx - cx, sy = dy - cy;
            double denom = rx * sy - ry * sx;
            if (std::abs(denom) < 1e-6) return false;
            double qpx = cx - ax, qpy = cy - ay;
            double t = (qpx * sy - qpy * sx) / denom;
            double u = (qpx * ry - qpy * rx) / denom;
            if (t > 1e-4 && t < 1.0 - 1e-4 && u > 1e-4 && u < 1.0 - 1e-4) {
                outT = t;
                outU = u;
                outIx = ax + t * rx;
                outIy = ay + t * ry;
                return true;
            }
            return false;
        };

        for (int pass = 0; pass < 16; ++pass) {
            size_t m = osegs.size();
            if (m < 4) break;
            bool trimmed = false;
            size_t maxGap = std::min<size_t>(8, m / 2);
            for (size_t gap = 2; gap <= maxGap && !trimmed; ++gap) {
                for (size_t i = 0; i < m; ++i) {
                    size_t j = (i + gap) % m;
                    double t = 0.0, u = 0.0, ix = 0.0, iy = 0.0;
                    if (segIntersect(osegs[i].x0, osegs[i].y0, osegs[i].x2, osegs[i].y2,
                                     osegs[j].x0, osegs[j].y0, osegs[j].x2, osegs[j].y2,
                                     t, u, ix, iy)) {
                        if (osegs[i].isQuad) {
                            osegs[i].x1 = osegs[i].x0 + (osegs[i].x1 - osegs[i].x0) * t;
                            osegs[i].y1 = osegs[i].y0 + (osegs[i].y1 - osegs[i].y0) * t;
                        }
                        osegs[i].x2 = ix;
                        osegs[i].y2 = iy;

                        if (osegs[j].isQuad) {
                            osegs[j].x1 = osegs[j].x1 + (osegs[j].x2 - osegs[j].x1) * u;
                            osegs[j].y1 = osegs[j].y1 + (osegs[j].y2 - osegs[j].y1) * u;
                        }
                        osegs[j].x0 = ix;
                        osegs[j].y0 = iy;

                        // Keep all segments EXCEPT the (gap - 1) inverted ones strictly between i and j
                        std::vector<OffsetSeg> nextSegs;
                        nextSegs.reserve(m - (gap - 1));
                        for (size_t k = 0; k < m; ++k) {
                            size_t dist = (k + m - i) % m;
                            if (dist > 0 && dist < gap) continue;
                            nextSegs.push_back(osegs[k]);
                        }
                        osegs = std::move(nextSegs);
                        trimmed = true;
                        break;
                    }
                }
            }
            if (!trimmed) break;
        }

        if (osegs.empty()) continue;

        CachedFigure fig;
        fig.isFilled = true;
        fig.isClosed = true;
        auto stPt = MapXY(osegs[0].x0, osegs[0].y0);
        fig.startX = stPt.first;
        fig.startY = stPt.second;
        fig.segs.reserve(osegs.size());
        for (const auto& os : osegs) {
            CachedSeg cs;
            if (!os.isQuad) {
                cs.type = 0;
                auto ep = MapXY(os.x2, os.y2);
                cs.x1 = ep.first;
                cs.y1 = ep.second;
            } else {
                cs.type = 1;
                auto cp = MapXY(os.x1, os.y1);
                auto ep = MapXY(os.x2, os.y2);
                cs.x1 = cp.first;
                cs.y1 = cp.second;
                cs.x2 = ep.first;
                cs.y2 = ep.second;
            }
            fig.segs.push_back(cs);
        }
        out.figures.push_back(std::move(fig));
    }

    out.valid = !out.figures.empty();
    return out;
}

struct VectorLayoutMetrics {
    double scaleX = 0.1;
    double scaleY = 0.1;
    double padX = 2.0;
    double padY = 2.0;
    double slotH = 150.0;
    double trackPx = 0.0;
    double offsetX = 0.0;
    double offsetY = 0.0;
};

VectorLayoutMetrics ComputeVectorLayoutMetrics(const std::wstring& style, bool showSec) {
    VectorLayoutMetrics m;
    double scale = showSec ? 0.80 : 1.0;
    double baseSize = (double)g_settings.clockFontSize * scale;

    if (style == L"macosTall") {
        double nativeCapH = baseSize * 2.05;
        double stretchRatio = (double)g_settings.macosGlass.verticalStretch / 175.0;
        m.scaleX = nativeCapH / 1000.0;
        m.scaleY = m.scaleX * stretchRatio;
        GetTallWeightOffset(stretchRatio, m.offsetX, m.offsetY);
        double extraPadX = std::max(0.0, m.offsetX) * m.scaleX * 1.5;
        double extraPadY = std::max(0.0, m.offsetY) * m.scaleY * 1.5;
        m.padX = 3.0 + extraPadX;
        m.padY = 3.0 + extraPadY;
        m.slotH = 1000.0 * m.scaleY + 2.0 * m.padY;
        m.trackPx = nativeCapH * 0.015;
    } else if (style == L"macosRails") {
        double capH = baseSize * 1.38;
        m.scaleX = capH / 1000.0;
        m.scaleY = m.scaleX;
        m.padX = 2.5;
        m.padY = 2.5;
        m.slotH = capH + 2.0 * m.padY;
        // Tight optical tracking for Rails style
        m.trackPx = -capH * 0.030;
    } else {
        double capH = baseSize * 1.38;
        m.scaleX = capH / 1000.0;
        m.scaleY = m.scaleX;
        m.padX = 3.0;
        m.padY = 3.0;
        m.slotH = capH + 2.0 * m.padY;
        // Tight optical tracking for Stencil style
        m.trackPx = -capH * 0.022;
    }
    return m;
}

const CachedGlyphOutline& GetOrBuildCachedVectorGlyph(
    const std::wstring& style,
    bool showSec,
    wchar_t ch,
    const VectorLayoutMetrics& m)
{
    static const CachedGlyphOutline kEmpty{};
    int idx = GlassGlyphIndex(ch);
    if (idx < 0 || idx >= 11) return kEmpty;

    bool cacheMatches = g_macosVectorRefs.glyphCache &&
        g_macosVectorRefs.glyphCache->style == style &&
        g_macosVectorRefs.glyphCache->showSec == showSec &&
        std::abs(g_macosVectorRefs.glyphCache->scaleX - m.scaleX) < 1e-6 &&
        std::abs(g_macosVectorRefs.glyphCache->scaleY - m.scaleY) < 1e-6 &&
        std::abs(g_macosVectorRefs.glyphCache->offsetX - m.offsetX) < 1e-6 &&
        std::abs(g_macosVectorRefs.glyphCache->offsetY - m.offsetY) < 1e-6;
    if (!cacheMatches) {
        g_macosVectorRefs.glyphCache.emplace();
        g_macosVectorRefs.glyphCache->style = style;
        g_macosVectorRefs.glyphCache->showSec = showSec;
        g_macosVectorRefs.glyphCache->scaleX = m.scaleX;
        g_macosVectorRefs.glyphCache->scaleY = m.scaleY;
        g_macosVectorRefs.glyphCache->offsetX = m.offsetX;
        g_macosVectorRefs.glyphCache->offsetY = m.offsetY;
    }

    auto& entry = g_macosVectorRefs.glyphCache->glyphCache[idx];
    if (entry.valid) return entry;

    const auto& gd = GetVectorGlyph(style, ch);
    bool isTallColon = (style == L"macosTall" && ch == L':');
    entry = BuildVectorGlyphOutline(gd.pathData, m.scaleX, m.scaleY, m.offsetX, m.offsetY, isTallColon);
    entry.glyphAdvDip = gd.advanceRatio * 1000.0 * m.scaleX;
    return entry;
}

void UpdateMacosGlassClock(int displayHour, int minute, int second, bool is12h) {
    if (!g_macosVectorRefs.slots) return;

    const std::wstring& style = g_settings.clockStyle;
    bool showSec = g_settings.showSeconds;

    wchar_t chars[8];
    FillClockTimeChars(displayHour, minute, second, chars);

    bool hideLeadingZero = is12h && (displayHour < 10);
    size_t count = std::min(g_macosVectorRefs.slots->size(), showSec ? (size_t)8 : (size_t)5);
    auto m = ComputeVectorLayoutMetrics(style, showSec);

    double curX = 0.0;
    double maxRight = 1.0;
    bool anyChanged = false;
    bool needGlassUpdate = (g_macosVectorRefs.glassHost && g_macosVectorRefs.glassHost->host);
    double tabularAdvRatio = showSec ? GetVectorTabularAdvanceRatio(style) : 0.0;
    std::vector<OutlinePlacement> combinedPlacements;
    if (needGlassUpdate) {
        combinedPlacements.reserve(count);
    }

    for (size_t i = 0; i < count; ++i) {
        auto& slot = (*g_macosVectorRefs.slots)[i];
        if (!slot.mainPath) continue;

        bool isVisible = !(i == 0 && hideLeadingZero);
        if (slot.visible != isVisible) {
            slot.visible = isVisible;
            slot.mainPath.Visibility(isVisible ? wux::Visibility::Visible : wux::Visibility::Collapsed);
            if (!isVisible) slot.lastChar = 0;
            anyChanged = true;
        }
        if (!isVisible) continue;

        wchar_t ch = chars[i];
        const auto& gd = GetVectorGlyph(style, ch);
        bool isColon = (ch == L':');
        double effectiveAdv = (showSec && !isColon) ? tabularAdvRatio : gd.advanceRatio;
        double advPx = effectiveAdv * 1000.0 * m.scaleX;
        double slotW = advPx + 2.0 * m.padX;
        double centerShiftX = (showSec && !isColon)
            ? ((effectiveAdv - gd.advanceRatio) * 1000.0 * m.scaleX * 0.5)
            : 0.0;

        double slotX = curX;
        curX += advPx + m.trackPx;
        maxRight = std::max(maxRight, slotX + slotW);

        const auto& outline = GetOrBuildCachedVectorGlyph(style, showSec, ch, m);
        float localOffX = (float)(m.padX + centerShiftX);
        float localOffY = (float)m.padY;

        if (std::abs(slot.slotX - slotX) > 0.01) {
            slot.slotX = slotX;
            wuxc::Canvas::SetLeft(slot.mainPath, slotX);
            anyChanged = true;
        }
        if (std::abs(slot.slotW - slotW) > 0.01) {
            slot.slotW = slotW;
            slot.mainPath.Width(slotW);
            anyChanged = true;
        }
        if (slot.lastChar != ch) {
            slot.lastChar = ch;
            slot.mainPath.Data(BuildXamlGeometryFromOutline(outline, localOffX, localOffY));
            anyChanged = true;
        }

        if (needGlassUpdate) {
            combinedPlacements.push_back({ &outline, (float)slotX + localOffX, localOffY });
        }
    }

    if (!anyChanged) return;

    CommitUnifiedGlassLayer(
        g_macosVectorRefs.clockLayerGrid,
        g_macosVectorRefs.digitsCanvas,
        g_macosVectorRefs.glassHost,
        combinedPlacements,
        maxRight,
        m.slotH);
}

wux::UIElement BuildMacosGlassClockElement(const std::wstring& style) {
    wuxc::Grid rootContainer;
    rootContainer.Name(L"WindhawkMacosGlassClockContainer");
    rootContainer.IsHitTestVisible(false);
    ApplyAlignmentAndMargin(rootContainer);

    bool isLeft = IsAlignmentLeft(g_settings.clockAlignment);
    bool isRight = IsAlignmentRight(g_settings.clockAlignment);
    auto hAlign = isLeft ? wux::HorizontalAlignment::Left
                         : (isRight ? wux::HorizontalAlignment::Right : wux::HorizontalAlignment::Center);

    int glassLevel = GetEffectiveLiquidGlass(style);
    wu::Color baseColor = g_settings.macosGlass.hasCustomTextColor
        ? g_settings.macosGlass.textColor
        : wu::Colors::White();
    const wchar_t* headerFontFam = L"Segoe UI Variable Display";

    wuxc::StackPanel verticalLayout;
    verticalLayout.Orientation(wuxc::Orientation::Vertical);
    verticalLayout.HorizontalAlignment(hAlign);

    // 1. Lock Screen Date & Optional AM/PM Header ABOVE the clock
    bool is12h = (g_settings.timeFormat == L"12h");
    if (g_settings.showDateCapsule || is12h) {
        double dateFontSize = std::max(18.0, (double)g_settings.clockFontSize * 0.21);
        verticalLayout.Children().Append(BuildMacosHeaderLayer(
            hAlign,
            12.0,
            dateFontSize,
            0.90,
            headerFontFam,
            baseColor,
            245,
            165,
            55,
            g_settings.macosGlass.showShadow,
            is12h,
            L"WindhawkMacosDateText",
            L"WindhawkMacosAmPmText",
            g_macosVectorRefs.dateText,
            g_macosVectorRefs.dateShadow,
            g_macosVectorRefs.amPmShadow));
    }

    // 2. Unified Vector Liquid Glass Digit Row (HH:MM or HH:MM:SS)
    bool showSec = g_settings.showSeconds;
    bool isRails = (style == L"macosRails");
    auto m = ComputeVectorLayoutMetrics(style, showSec);

    wuxc::Grid clockLayerGrid;
    clockLayerGrid.HorizontalAlignment(hAlign);
    clockLayerGrid.Height(m.slotH);
    clockLayerGrid.IsHitTestVisible(false);
    if (isLeft) {
        clockLayerGrid.Margin(wux::Thickness{ -m.padX, 0.0, 0.0, 0.0 });
    } else if (isRight) {
        clockLayerGrid.Margin(wux::Thickness{ 0.0, 0.0, -m.padX, 0.0 });
    }

    wuxc::Grid glassHost;
    glassHost.Height(m.slotH);
    glassHost.HorizontalAlignment(wux::HorizontalAlignment::Left);
    glassHost.VerticalAlignment(wux::VerticalAlignment::Top);
    glassHost.IsHitTestVisible(false);
    clockLayerGrid.Children().Append(glassHost);

    wuxc::Canvas digitsCanvas;
    digitsCanvas.Height(m.slotH);
    digitsCanvas.HorizontalAlignment(wux::HorizontalAlignment::Left);
    digitsCanvas.VerticalAlignment(wux::VerticalAlignment::Top);
    digitsCanvas.IsHitTestVisible(false);

    size_t slotCount = showSec ? 8 : 5;
    g_macosVectorRefs.slots.emplace();
    g_macosVectorRefs.slots->reserve(slotCount);

    double rimThickness = isRails ? 0.85 : (style == L"macosTall" ? 1.55 : 1.85);
    float bevelThickness = isRails ? 1.1f : (style == L"macosTall" ? 2.8f : 3.4f);

    // Share brushes across all slots instead of allocating per digit
    auto fillBrush = CreateLiquidGlassFillBrush(baseColor, glassLevel);
    auto rimBrush = (glassLevel > 0) ? CreateLiquidGlassRimBrush(baseColor, glassLevel) : wuxm::Brush{ nullptr };

    for (size_t i = 0; i < slotCount; ++i) {
        wuxs::Path path;
        path.Height(m.slotH);
        path.Stretch(wuxm::Stretch::None);
        path.IsHitTestVisible(false);
        path.Fill(fillBrush);
        if (rimBrush) {
            path.Stroke(rimBrush);
            path.StrokeThickness(rimThickness);
            path.StrokeLineJoin(wuxm::PenLineJoin::Round);
        }
        wuxc::Canvas::SetLeft(path, 0.0);
        wuxc::Canvas::SetTop(path, 0.0);
        digitsCanvas.Children().Append(path);

        GlassDigitSlot slot;
        slot.mainPath = path;
        slot.slotX = -1.0;
        slot.slotW = -1.0;
        slot.lastChar = 0;
        slot.visible = true;
        g_macosVectorRefs.slots->push_back(std::move(slot));
    }

    clockLayerGrid.Children().Append(digitsCanvas);
    g_macosVectorRefs.clockLayerGrid = clockLayerGrid;
    g_macosVectorRefs.digitsCanvas = digitsCanvas;
    g_macosVectorRefs.glassHost = CreateUnifiedGlassHost(
        glassHost,
        glassLevel,
        g_settings.macosGlass.showShadow,
        baseColor,
        bevelThickness,
        isRails ? 12.0f : 20.0f,
        4.5f);

    verticalLayout.Children().Append(clockLayerGrid);

    // 3. Battery Capsule (if enabled and laptop battery present)
    if (g_settings.showBatteryStatus) {
        auto batteryCapsule = CreateBatteryCapsule(hAlign);
        if (batteryCapsule) {
            verticalLayout.Children().Append(batteryCapsule);
        }
    }

    rootContainer.Children().Append(verticalLayout);
    UpdateTimeAndDate();

    return rootContainer;
}

// ---------------------------------------------------------------------------
// Vertical Stack Clock Builder (Bahnschrift, Segoe UI Dual Weight, Impact)
// ---------------------------------------------------------------------------

// Shared Frosted Glass Capsule Wrapper for Vertical Date & AM/PM pills
wuxc::Grid CreateFrostedCapsuleWrapper(
    wux::HorizontalAlignment hAlign,
    double bottomMargin,
    float cornerRadius,
    wux::Thickness padding,
    const wchar_t* borderName,
    wux::UIElement const& child)
{
    wuxc::Grid wrapper;
    wrapper.HorizontalAlignment(hAlign);
    wrapper.Margin(wux::Thickness{ 0.0, 0.0, 0.0, bottomMargin });
    wrapper.IsHitTestVisible(false);

    wuxc::Grid blurHost;
    blurHost.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
    blurHost.VerticalAlignment(wux::VerticalAlignment::Stretch);
    wrapper.Children().Append(blurHost);
    AttachFrostedCapsuleBackdrop(blurHost, cornerRadius);

    wuxc::Border capsule;
    if (borderName) capsule.Name(borderName);
    capsule.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(28, 255, 255, 255)));
    capsule.BorderBrush(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(65, 255, 255, 255)));
    capsule.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });
    capsule.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(cornerRadius));
    capsule.Padding(padding);
    capsule.IsHitTestVisible(false);
    capsule.Child(child);

    wrapper.Children().Append(capsule);
    return wrapper;
}

wux::UIElement BuildVerticalClockHelper(
    const wchar_t* containerName,
    const wchar_t* fontFamilyName,
    double fontScaleFactor,
    winrt::Windows::UI::Text::FontWeight hourWeight,
    winrt::Windows::UI::Text::FontWeight minWeight,
    wu::Color hourColor,
    wu::Color minColor,
    wu::Color shadowHourColor,
    wu::Color shadowMinColor,
    double shadowOffsetY,
    double spacingOverlapFactor,
    int charSpacing)
{
    wuxc::Grid rootContainer;
    rootContainer.Name(containerName);
    rootContainer.IsHitTestVisible(false);
    ApplyAlignmentAndMargin(rootContainer);

    bool isLeftAligned = IsAlignmentLeft(g_settings.clockAlignment);
    bool isRightAligned = IsAlignmentRight(g_settings.clockAlignment);
    auto horizAlignment = isLeftAligned ? wux::HorizontalAlignment::Left
                        : (isRightAligned ? wux::HorizontalAlignment::Right : wux::HorizontalAlignment::Center);
    auto textAlignment = isLeftAligned ? wux::TextAlignment::Left
                       : (isRightAligned ? wux::TextAlignment::Right : wux::TextAlignment::Center);

    wuxc::StackPanel verticalLayout;
    verticalLayout.Orientation(wuxc::Orientation::Vertical);
    verticalLayout.HorizontalAlignment(horizAlignment);

    // 1. Frosted Date / AM-PM Capsule (Positioned above vertical clock digits)
    if (g_settings.showDateCapsule) {
        wuxc::StackPanel panel;
        panel.Orientation(wuxc::Orientation::Horizontal);
        panel.VerticalAlignment(wux::VerticalAlignment::Center);

        wuxc::TextBlock dateText;
        dateText.Name(L"WindhawkVerticalDateText");
        dateText.FontSize(16.0);
        dateText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Text"));
        dateText.FontWeight(winrt::Windows::UI::Text::FontWeights::Medium());
        dateText.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(250, 255, 255, 255)));
        panel.Children().Append(dateText);
        g_dateTextBlock = dateText;

        if (g_settings.timeFormat == L"12h") {
            wuxc::TextBlock sepText;
            sepText.FontSize(15.0);
            sepText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Text"));
            sepText.FontWeight(winrt::Windows::UI::Text::FontWeights::Normal());
            sepText.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(160, 255, 255, 255)));
            sepText.Text(L"  •  ");
            panel.Children().Append(sepText);

            wuxc::TextBlock ampmText;
            ampmText.Name(L"WindhawkVerticalAmPmText");
            ampmText.FontSize(15.0);
            ampmText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Text"));
            ampmText.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
            ampmText.Foreground(wuxm::SolidColorBrush(wu::Colors::White()));
            panel.Children().Append(ampmText);
            g_ampmTextBlock = ampmText;
        }

        verticalLayout.Children().Append(CreateFrostedCapsuleWrapper(
            horizAlignment, 14.0, 18.0f, wux::Thickness{ 18.0, 5.0, 18.0, 5.0 },
            L"WindhawkVerticalDateCapsule", panel));
    } else if (g_settings.timeFormat == L"12h") {
        wuxc::TextBlock ampmText;
        ampmText.Name(L"WindhawkVerticalAmPmText");
        ampmText.FontSize(14.0);
        ampmText.FontFamily(wuxm::FontFamily(L"Segoe UI Variable Text"));
        ampmText.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
        ampmText.Foreground(wuxm::SolidColorBrush(wu::Colors::White()));
        g_ampmTextBlock = ampmText;

        verticalLayout.Children().Append(CreateFrostedCapsuleWrapper(
            horizAlignment, 12.0, 12.0f, wux::Thickness{ 14.0, 4.0, 14.0, 4.0 },
            nullptr, ampmText));
    }

    // 2. Vertical Clock Digits (Row 1: Hour, Row 2: Minute)
    double fontSize = (double)g_settings.clockFontSize * fontScaleFactor;
    const wchar_t* effectiveFont = g_settings.vertical.fontFamily.empty()
        ? fontFamilyName
        : g_settings.vertical.fontFamily.c_str();
    wu::Color effHourColor = g_settings.vertical.hasCustomTextColor
        ? g_settings.vertical.textColor
        : hourColor;
    // Preserve preset minute opacity (and any custom #AARRGGBB alpha) when minuteOpacity == 0 (Theme Default)
    wu::Color effMinColor = g_settings.vertical.hasCustomTextColor
        ? WithScaledAlpha(g_settings.vertical.textColor, minColor.A)
        : minColor;
    if (g_settings.vertical.minuteOpacity > 0) {
        uint8_t minPctAlpha = (uint8_t)((g_settings.vertical.minuteOpacity * 255 + 50) / 100);
        effMinColor.A = g_settings.vertical.hasCustomTextColor
            ? ScaleByte(minPctAlpha, (double)g_settings.vertical.textColor.A / 255.0)
            : minPctAlpha;
    }

    int vGlass = g_settings.vertical.liquidGlass;
    bool builtVectorVertical = false;
    if (vGlass > 0) {
        bool preserveWin32Weight = !g_settings.vertical.fontFamily.empty();
        auto hourCtx = CreateDWriteFontContext(effectiveFont, hourWeight.Weight, fontSize, charSpacing, preserveWin32Weight);
        auto minCtx = CreateDWriteFontContext(effectiveFont, minWeight.Weight, fontSize, charSpacing, preserveWin32Weight);
        if (hourCtx.valid && minCtx.valid) {
            builtVectorVertical = true;
            double hourRowW = 2.0 * hourCtx.tabularAdvanceDip + std::max(0.0, hourCtx.extraCharSpacingDip) + 2.0 * hourCtx.padX;
            double minRowW = 2.0 * minCtx.tabularAdvanceDip + std::max(0.0, minCtx.extraCharSpacingDip) + 2.0 * minCtx.padX;
            double rowW = std::max(hourRowW, minRowW);
            int alignMode = isLeftAligned ? -1 : (isRightAligned ? 1 : 0);

            // Honor per-variant spacingOverlapFactor plus user rowSpacing so Bahnschrift, Segoe, and Impact keep distinct rhythm
            double baseVisualGap = fontSize * std::max(0.08, 0.34 - spacingOverlapFactor * 0.65);
            double minY = std::max(0.0, hourCtx.padY + hourCtx.capHeightDip + baseVisualGap - minCtx.padY + (double)g_settings.vertical.rowSpacing);
            double totalH = std::max(hourCtx.slotH, minY + minCtx.slotH);

            g_verticalRefs.hourDwriteCtx = hourCtx;
            g_verticalRefs.minDwriteCtx = minCtx;
            g_verticalRefs.glassRowW = rowW;
            g_verticalRefs.glassTotalH = totalH;
            g_verticalRefs.glassMinY = minY;
            g_verticalRefs.glassAlign = alignMode;

            double hourRim = ComputeAdaptiveRimThickness(fontSize, hourWeight.Weight);
            double minRim = ComputeAdaptiveRimThickness(fontSize, minWeight.Weight);
            float hourBevel = (float)std::clamp(hourRim * 1.85, 1.5, 3.6);
            float minBevel = (float)std::clamp(minRim * 1.85, 1.2, 3.2);

            wuxc::Grid clockLayerGrid;
            clockLayerGrid.Width(rowW);
            clockLayerGrid.Height(totalH);
            clockLayerGrid.HorizontalAlignment(horizAlignment);
            clockLayerGrid.IsHitTestVisible(false);
            if (isLeftAligned) {
                clockLayerGrid.Margin(wux::Thickness{ -hourCtx.padX, 0.0, 0.0, 0.0 });
            } else if (isRightAligned) {
                clockLayerGrid.Margin(wux::Thickness{ 0.0, 0.0, -hourCtx.padX, 0.0 });
            }

            wuxc::Grid glassHost;
            glassHost.Width(rowW);
            glassHost.Height(totalH);
            glassHost.HorizontalAlignment(wux::HorizontalAlignment::Left);
            glassHost.VerticalAlignment(wux::VerticalAlignment::Top);
            glassHost.IsHitTestVisible(false);
            clockLayerGrid.Children().Append(glassHost);

            wuxc::Canvas pathsCanvas;
            pathsCanvas.Width(rowW);
            pathsCanvas.Height(totalH);
            pathsCanvas.HorizontalAlignment(wux::HorizontalAlignment::Left);
            pathsCanvas.VerticalAlignment(wux::VerticalAlignment::Top);
            pathsCanvas.IsHitTestVisible(false);

            wuxs::Path hourPath;
            hourPath.Name(L"WindhawkVerticalHourPath");
            hourPath.Width(rowW);
            hourPath.Height(hourCtx.slotH);
            hourPath.Stretch(wuxm::Stretch::None);
            hourPath.IsHitTestVisible(false);
            hourPath.Fill(CreateLiquidGlassFillBrush(effHourColor, vGlass));
            hourPath.Stroke(CreateLiquidGlassRimBrush(effHourColor, vGlass));
            hourPath.StrokeThickness(hourRim);
            hourPath.StrokeLineJoin(wuxm::PenLineJoin::Round);
            wuxc::Canvas::SetLeft(hourPath, 0.0);
            wuxc::Canvas::SetTop(hourPath, 0.0);
            pathsCanvas.Children().Append(hourPath);
            g_verticalRefs.hourPath = hourPath;

            wuxs::Path minPath;
            minPath.Name(L"WindhawkVerticalMinPath");
            minPath.Width(rowW);
            minPath.Height(minCtx.slotH);
            minPath.Stretch(wuxm::Stretch::None);
            minPath.IsHitTestVisible(false);
            minPath.Fill(CreateLiquidGlassFillBrush(effMinColor, vGlass));
            minPath.Stroke(CreateLiquidGlassRimBrush(effMinColor, vGlass));
            minPath.StrokeThickness(minRim);
            minPath.StrokeLineJoin(wuxm::PenLineJoin::Round);
            wuxc::Canvas::SetLeft(minPath, 0.0);
            wuxc::Canvas::SetTop(minPath, minY);
            pathsCanvas.Children().Append(minPath);
            g_verticalRefs.minPath = minPath;

            clockLayerGrid.Children().Append(pathsCanvas);
            g_verticalRefs.glassHost = CreateUnifiedGlassHost(
                glassHost,
                vGlass,
                g_settings.vertical.showShadow,
                effHourColor,
                hourBevel,
                20.0f,
                (float)shadowOffsetY,
                true,
                effMinColor,
                minBevel);

            verticalLayout.Children().Append(clockLayerGrid);
        }
    }

    if (!builtVectorVertical) {
        ShadowedTextSpec hourSpec;
        hourSpec.name = L"WindhawkVerticalHourText";
        hourSpec.fontFamily = effectiveFont;
        hourSpec.fontSize = fontSize;
        hourSpec.fontWeight = hourWeight;
        hourSpec.foregroundColor = effHourColor;
        hourSpec.showShadow = g_settings.vertical.showShadow;
        hourSpec.shadowColor = shadowHourColor;
        hourSpec.shadowOffsetY = shadowOffsetY;
        hourSpec.hAlign = horizAlignment;
        hourSpec.tAlign = textAlignment;
        hourSpec.charSpacing = charSpacing;
        hourSpec.tabularNumerals = true;
        verticalLayout.Children().Append(
            CreateShadowedTextBlock(hourSpec, &g_verticalRefs.hourText, &g_verticalRefs.hourShadow));

        double minMarginTop = (-fontSize * spacingOverlapFactor) + (double)g_settings.vertical.rowSpacing;
        ShadowedTextSpec minSpec = hourSpec;
        minSpec.name = L"WindhawkVerticalMinText";
        minSpec.fontWeight = minWeight;
        minSpec.foregroundColor = effMinColor;
        minSpec.shadowColor = shadowMinColor;
        minSpec.margin = wux::Thickness{ 0.0, minMarginTop, 0.0, 0.0 };
        verticalLayout.Children().Append(
            CreateShadowedTextBlock(minSpec, &g_verticalRefs.minText, &g_verticalRefs.minShadow));
    }

    // 3. Battery Capsule (Below minutes if enabled)
    if (g_settings.showBatteryStatus) {
        auto batteryCapsule = CreateBatteryCapsule(horizAlignment);
        if (batteryCapsule) {
            verticalLayout.Children().Append(batteryCapsule);
        }
    }

    rootContainer.Children().Append(verticalLayout);
    UpdateTimeAndDate();

    return rootContainer;
}

// 1. Vertical Pixel / Nothing OS (Bahnschrift DIN Norm)
wux::UIElement BuildVerticalBahnschriftClockElement() {
    return BuildVerticalClockHelper(
        L"WindhawkVerticalBahnschriftContainer",
        L"Bahnschrift",
        1.25, // Scaled for prominent vertical 2-row presence
        winrt::Windows::UI::Text::FontWeights::SemiBold(),
        winrt::Windows::UI::Text::FontWeights::SemiBold(),
        wu::Colors::White(),
        wu::ColorHelper::FromArgb(192, 255, 255, 255), // Subtle contrast for minutes (75% opacity)
        wu::ColorHelper::FromArgb(100, 0, 0, 0),
        wu::ColorHelper::FromArgb(80, 0, 0, 0),
        4.0,
        0.18, // Compact vertical line spacing
        -25   // -2.5% em letter-spacing
    );
}

// 2. Vertical Modern / Dual Weight (Segoe UI Variable)
wux::UIElement BuildVerticalSegoeClockElement() {
    return BuildVerticalClockHelper(
        L"WindhawkVerticalSegoeContainer",
        L"Segoe UI Variable Display",
        1.25, // Scaled for prominent vertical 2-row presence
        winrt::Windows::UI::Text::FontWeights::SemiBold(),   // Hour bold
        winrt::Windows::UI::Text::FontWeights::ExtraLight(), // Minute light (high-contrast dual-weight matching preview font-weight: 200)
        wu::Colors::White(),
        wu::ColorHelper::FromArgb(215, 255, 255, 255),
        wu::ColorHelper::FromArgb(90, 0, 0, 0),
        wu::ColorHelper::FromArgb(70, 0, 0, 0),
        4.0,
        0.16,
        -30
    );
}

// 3. Vertical Poster / Heavy Impact (Impact)
wux::UIElement BuildVerticalImpactClockElement() {
    return BuildVerticalClockHelper(
        L"WindhawkVerticalImpactContainer",
        L"Impact",
        1.30, // Proportional scaling for condensed poster glyphs
        winrt::Windows::UI::Text::FontWeights::Normal(),
        winrt::Windows::UI::Text::FontWeights::Normal(),
        wu::Colors::White(),
        wu::Colors::White(),
        wu::ColorHelper::FromArgb(130, 0, 0, 0),
        wu::ColorHelper::FromArgb(130, 0, 0, 0),
        5.0,
        0.22, // Tight line spacing for poster aesthetic
        10    // Slight positive tracking
    );
}

// Build ANSI Shadow (Terminal ASCII) Clock Element
wux::UIElement BuildAnsiShadowClockElement() {
    wuxc::Grid rootContainer;
    rootContainer.Name(L"WindhawkAnsiShadowContainer");
    rootContainer.IsHitTestVisible(false);
    ApplyAlignmentAndMargin(rootContainer);

    bool isLeft = IsAlignmentLeft(g_settings.clockAlignment);
    bool isRight = IsAlignmentRight(g_settings.clockAlignment);
    auto hAlign = isLeft ? wux::HorizontalAlignment::Left
                : (isRight ? wux::HorizontalAlignment::Right : wux::HorizontalAlignment::Center);

    // Resolve terminal color palette
    wu::Color colPrimary = wu::ColorHelper::FromArgb(255, 251, 191, 36);   // Amber CRT (Default)
    wu::Color colAccent  = wu::ColorHelper::FromArgb(255, 253, 230, 138);
    if (g_settings.ansi.colorPreset == L"green") {
        colPrimary = wu::ColorHelper::FromArgb(255, 0, 255, 0);            // Matrix Green (Classic Windows CMD)
        colAccent  = wu::ColorHelper::FromArgb(255, 128, 255, 128);
    } else if (g_settings.ansi.colorPreset == L"cyan") {
        colPrimary = wu::ColorHelper::FromArgb(255, 34, 211, 238);         // Cyber Cyan
        colAccent  = wu::ColorHelper::FromArgb(255, 165, 243, 252);
    } else if (g_settings.ansi.colorPreset == L"white") {
        colPrimary = wu::ColorHelper::FromArgb(255, 248, 250, 252);        // Classic Monochrome
        colAccent  = wu::ColorHelper::FromArgb(255, 203, 213, 225);
    }

    auto withAlpha = [](wu::Color c, uint8_t a) {
        return wu::ColorHelper::FromArgb(a, c.R, c.G, c.B);
    };

    bool hasCard = g_settings.ansi.cardOpacity > 0;
    auto innerAlign = hasCard ? wux::HorizontalAlignment::Center : hAlign;

    wuxc::StackPanel outerLayout;
    outerLayout.Orientation(wuxc::Orientation::Vertical);
    outerLayout.HorizontalAlignment(hAlign);

    wuxc::StackPanel cardContent;
    cardContent.Orientation(wuxc::Orientation::Vertical);
    cardContent.HorizontalAlignment(innerAlign);

    wuxm::FontFamily monoFont(L"Cascadia Mono, Consolas");
    double asciiFontSize = std::max(8.0, (double)g_settings.clockFontSize * 0.175);
    double scale = std::clamp(asciiFontSize / 28.875, 0.7, 1.8);

    // Two-tone phosphor brushes for 3D ANSI Shadow depth (solid blocks vs box-drawing strokes)
    g_ansiRefs.primaryBrush = wuxm::SolidColorBrush(colPrimary);
    g_ansiRefs.shadowBrush = wuxm::SolidColorBrush(withAlpha(colPrimary, 145));

    // Top terminal prompt bar (plus right-side AM/PM & :SS indicators)
    bool hasRightIndicators = (g_settings.timeFormat == L"12h") || g_settings.showSeconds;
    if (g_settings.ansi.showPromptBar || hasRightIndicators) {
        wuxc::Grid headerBar;
        headerBar.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
        headerBar.Margin(wux::Thickness{ 0.0, 0.0, 0.0, 11.0 * scale });

        if (g_settings.ansi.showPromptBar) {
            wuxc::ColumnDefinition colLeft;
            colLeft.Width(wux::GridLengthHelper::FromValueAndType(1.0, wux::GridUnitType::Star));
            wuxc::ColumnDefinition colRight;
            colRight.Width(wux::GridLengthHelper::Auto());
            headerBar.ColumnDefinitions().Append(colLeft);
            headerBar.ColumnDefinitions().Append(colRight);

            wuxc::StackPanel promptRow;
            promptRow.Orientation(wuxc::Orientation::Horizontal);
            promptRow.HorizontalAlignment(wux::HorizontalAlignment::Left);
            promptRow.VerticalAlignment(wux::VerticalAlignment::Center);
            promptRow.Margin(wux::Thickness{ 0.0, 0.0, hasRightIndicators ? (20.0 * scale) : 0.0, 0.0 });

            wuxc::TextBlock promptText;
            promptText.Name(L"WindhawkAnsiPromptText");
            promptText.Text(L"PS C:\\Windows\\LockApp> clock --ansi ");
            promptText.FontSize(13.0 * scale);
            promptText.FontFamily(monoFont);
            promptText.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(145, 255, 255, 255)));
            promptText.VerticalAlignment(wux::VerticalAlignment::Center);
            promptRow.Children().Append(promptText);

            wuxc::TextBlock cursorText;
            cursorText.Name(L"WindhawkAnsiCursorText");
            cursorText.Text(L"█");
            cursorText.FontSize(12.5 * scale);
            cursorText.FontFamily(monoFont);
            cursorText.Foreground(g_ansiRefs.primaryBrush);
            cursorText.VerticalAlignment(wux::VerticalAlignment::Center);
            promptRow.Children().Append(cursorText);
            g_ansiRefs.cursorText = cursorText;

            wuxc::Grid::SetColumn(promptRow, 0);
            headerBar.Children().Append(promptRow);
        }

        if (hasRightIndicators) {
            wuxc::StackPanel rightStatus;
            rightStatus.Orientation(wuxc::Orientation::Horizontal);
            rightStatus.HorizontalAlignment(wux::HorizontalAlignment::Right);
            rightStatus.VerticalAlignment(wux::VerticalAlignment::Center);

            if (g_settings.timeFormat == L"12h") {
                wuxc::Border ampmPill;
                ampmPill.Background(wuxm::SolidColorBrush(withAlpha(colPrimary, 36)));
                ampmPill.BorderBrush(wuxm::SolidColorBrush(withAlpha(colPrimary, 110)));
                ampmPill.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });
                ampmPill.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(4.0));
                ampmPill.Padding(wux::Thickness{ 6.0 * scale, 1.0 * scale, 6.0 * scale, 1.0 * scale });
                ampmPill.Margin(wux::Thickness{ 0.0, 0.0, g_settings.showSeconds ? (8.0 * scale) : 0.0, 0.0 });
                ampmPill.VerticalAlignment(wux::VerticalAlignment::Center);

                wuxc::TextBlock ampmText;
                ampmText.Name(L"WindhawkAnsiAmPmText");
                ampmText.FontSize(11.5 * scale);
                ampmText.FontFamily(monoFont);
                ampmText.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
                ampmText.Foreground(wuxm::SolidColorBrush(colAccent));
                ampmPill.Child(ampmText);
                rightStatus.Children().Append(ampmPill);
                g_ampmTextBlock = ampmText;
            }

            if (g_settings.showSeconds) {
                wuxc::TextBlock secText;
                secText.Name(L"WindhawkAnsiSecText");
                secText.FontSize(13.5 * scale);
                secText.FontFamily(monoFont);
                secText.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
                secText.Foreground(wuxm::SolidColorBrush(colAccent));
                secText.VerticalAlignment(wux::VerticalAlignment::Center);
                rightStatus.Children().Append(secText);
                g_flipRefs.sec = secText;
            }

            if (g_settings.ansi.showPromptBar) {
                wuxc::Grid::SetColumn(rightStatus, 1);
            }
            headerBar.Children().Append(rightStatus);
        }

        cardContent.Children().Append(headerBar);
    }

    // Center 6-line ANSI Shadow ASCII banner with optional Composition phosphor glow
    // Native Composition Visual.Scale(1.0, 1.10, 1.0) avoids XAML RenderTransform surface
    // clipping of Composition DropShadow while preserving gapless box-drawing continuity.
    wuxc::Grid artGrid;
    artGrid.HorizontalAlignment(innerAlign);
    artGrid.Margin(wux::Thickness{ 0.0, 0.0, 0.0, asciiFontSize * 0.60 });
    try {
        auto artVisual = wuxh::ElementCompositionPreview::GetElementVisual(artGrid);
        artVisual.Scale(winrt::Windows::Foundation::Numerics::float3{ 1.0f, 1.10f, 1.0f });
    } catch (...) {
        Wh_Log(L"Failed to apply Composition vertical scale for ANSI Shadow");
    }

    wuxc::Grid shadowHost;
    shadowHost.Name(L"WindhawkAnsiGlowHost");
    shadowHost.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
    shadowHost.VerticalAlignment(wux::VerticalAlignment::Stretch);
    shadowHost.IsHitTestVisible(false);
    if (g_settings.ansi.showGlow) {
        artGrid.Children().Append(shadowHost);
        g_ansiRefs.shadowHost = shadowHost;
    }

    // Contrast shadow whenever floating without card (preserves legibility on bright wallpapers even with glow)
    if (!hasCard) {
        wuxc::TextBlock shadowArt;
        shadowArt.Name(L"WindhawkAnsiShadowGlowText");
        shadowArt.FontSize(asciiFontSize);
        shadowArt.FontFamily(monoFont);
        shadowArt.FontWeight(winrt::Windows::UI::Text::FontWeights::Normal());
        shadowArt.Foreground(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb(g_settings.ansi.showGlow ? 120 : 155, 0, 0, 0)));
        shadowArt.LineStackingStrategy(wux::LineStackingStrategy::BlockLineHeight);
        shadowArt.LineHeight(asciiFontSize * 1.0);
        shadowArt.TextAlignment(wux::TextAlignment::Left);
        shadowArt.HorizontalAlignment(innerAlign);
        shadowArt.Margin(wux::Thickness{ 0.0, 2.0, 0.0, 0.0 });
        artGrid.Children().Append(shadowArt);
        g_ansiRefs.shadowText = shadowArt;
    }

    wuxc::TextBlock mainArt;
    mainArt.Name(L"WindhawkAnsiMainText");
    mainArt.FontSize(asciiFontSize);
    mainArt.FontFamily(monoFont);
    mainArt.FontWeight(winrt::Windows::UI::Text::FontWeights::Normal());
    mainArt.Foreground(g_ansiRefs.primaryBrush);
    mainArt.LineStackingStrategy(wux::LineStackingStrategy::BlockLineHeight);
    mainArt.LineHeight(asciiFontSize * 1.0);
    mainArt.TextAlignment(wux::TextAlignment::Left);
    mainArt.HorizontalAlignment(innerAlign);
    artGrid.Children().Append(mainArt);
    g_ansiRefs.artText = mainArt;

    if (g_settings.ansi.showGlow) {
        try {
            auto hostVisual = wuxh::ElementCompositionPreview::GetElementVisual(shadowHost);
            auto compositor = hostVisual.Compositor();

            auto dropShadow = compositor.CreateDropShadow();
            dropShadow.Color(colPrimary);
            dropShadow.BlurRadius(16.0f);
            dropShadow.Opacity(0.75f);
            dropShadow.Offset(winrt::Windows::Foundation::Numerics::float3{ 0.0f, 0.0f, 0.0f });
            dropShadow.Mask(mainArt.GetAlphaMask());

            auto shadowVisual = compositor.CreateSpriteVisual();
            shadowVisual.RelativeSizeAdjustment(winrt::Windows::Foundation::Numerics::float2{ 1.0f, 1.0f });
            shadowVisual.Shadow(dropShadow);
            wuxh::ElementCompositionPreview::SetElementChildVisual(shadowHost, shadowVisual);
        } catch (...) {
            Wh_Log(L"Failed to attach Composition phosphor glow for ANSI Shadow");
        }
    }

    cardContent.Children().Append(artGrid);

    // Date display (inside terminal footer when card is active, or aligned below)
    if (g_settings.showDateCapsule) {
        if (hasCard) {
            wuxs::Rectangle divider;
            divider.Height(1.0);
            divider.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
            divider.Fill(wuxm::SolidColorBrush(withAlpha(colPrimary, (uint8_t)std::min(45, g_settings.ansi.cardOpacity))));
            divider.Margin(wux::Thickness{ 0.0, 15.4 * scale, 0.0, 11.0 * scale });
            cardContent.Children().Append(divider);
        }

        wuxc::TextBlock dateText;
        dateText.Name(L"WindhawkAnsiDateText");
        dateText.FontSize(14.5 * scale);
        dateText.FontFamily(monoFont);
        dateText.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
        dateText.Foreground(wuxm::SolidColorBrush(withAlpha(colAccent, 220)));
        dateText.HorizontalAlignment(innerAlign);
        if (!hasCard) {
            dateText.Margin(wux::Thickness{ 0.0, 17.6 * scale, 0.0, 0.0 });
        }
        cardContent.Children().Append(dateText);
        g_dateTextBlock = dateText;
    }

    if (hasCard) {
        // Reserve full 4-digit clock width so narrow digits like '1' never shrink or jitter the card
        cardContent.MinWidth(asciiFontSize * 23.5);

        wuxc::Border terminalCard;
        terminalCard.Name(L"WindhawkAnsiTerminalCard");
        terminalCard.Background(wuxm::SolidColorBrush(wu::ColorHelper::FromArgb((uint8_t)g_settings.ansi.cardOpacity, 8, 12, 20)));
        terminalCard.BorderBrush(wuxm::SolidColorBrush(withAlpha(colPrimary, (uint8_t)std::min(65, g_settings.ansi.cardOpacity))));
        terminalCard.BorderThickness(wux::Thickness{ 1.0, 1.0, 1.0, 1.0 });
        terminalCard.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(12.0));
        terminalCard.Padding(wux::Thickness{ 26.0 * scale, 19.8 * scale, 26.0 * scale, 19.8 * scale });
        terminalCard.HorizontalAlignment(hAlign);
        terminalCard.Child(cardContent);
        outerLayout.Children().Append(terminalCard);
    } else {
        outerLayout.Children().Append(cardContent);
    }

    // Battery Capsule (if enabled and laptop battery present)
    if (g_settings.showBatteryStatus) {
        auto batteryCapsule = CreateBatteryCapsule(hAlign, true);
        if (batteryCapsule) {
            outerLayout.Children().Append(batteryCapsule);
        }
    }

    rootContainer.Children().Append(outerLayout);
    UpdateTimeAndDate();

    return rootContainer;
}

// Factory function for selected clock style
wux::UIElement BuildClockElement() {
    if (g_settings.clockStyle == L"macos") {
        return BuildMacOSClockElement();
    } else if (IsMacosGlassStyle(g_settings.clockStyle)) {
        return BuildMacosGlassClockElement(g_settings.clockStyle);
    } else if (g_settings.clockStyle == L"pixel") {
        return BuildPixelClockElement();
    } else if (g_settings.clockStyle == L"flip") {
        return BuildFlipClockElement();
    } else if (g_settings.clockStyle == L"vintage") {
        return BuildVintageClockElement();
    } else if (g_settings.clockStyle == L"cyberpunk") {
        return BuildCyberpunkClockElement();
    } else if (g_settings.clockStyle == L"ansiShadow") {
        return BuildAnsiShadowClockElement();
    } else if (IsVerticalStyle(g_settings.clockStyle)) {
        if (g_settings.vertical.variant == L"segoe") {
            return BuildVerticalSegoeClockElement();
        } else if (g_settings.vertical.variant == L"impact") {
            return BuildVerticalImpactClockElement();
        }
        return BuildVerticalBahnschriftClockElement();
    }
    return BuildPixelClockElement();
}

// ---------------------------------------------------------------------------
// UI thread discovery and synchronous dispatch
// ---------------------------------------------------------------------------

std::atomic<HWND> g_coreWindow{ nullptr };
std::atomic<HHOOK> g_getMessageHook{ nullptr };
std::atomic<bool> g_settingsDirty{ false };
std::atomic<bool> g_wakeRefreshPending{ false };
std::atomic<bool> g_isTreeAttached{ false };
std::atomic<bool> g_needPerSecondTicks{ true };
std::atomic<bool> g_uninitializing{ false };
std::atomic<int> g_activeUiTicks{ 0 };
std::atomic<int> g_activeCallWndHooks{ 0 };
std::atomic<int> g_rebuildFailCount{ 0 };
std::atomic<ULONGLONG> g_nextRebuildRetryMs{ 0 };
HANDLE g_stopEvent = nullptr;
HANDLE g_wakeEvent = nullptr;
HANDLE g_nudgeEvent = nullptr;
std::atomic<HANDLE> g_uiTaskDoneEvent{ nullptr };
HANDLE g_workerThread = nullptr;
std::mutex g_wakeEventMutex;
std::mutex g_runOnUiThreadMutex;

// Reentrancy guard shared between OnUiThreadTick, RebuildOnUiThread,
// TeardownOnUiThread, and RunOnUiThreadHookProc on the lock screen UI thread.
thread_local bool g_inUiWork = false;
struct ScopedUiWorkGuard {
    bool prev;
    ScopedUiWorkGuard() noexcept : prev(g_inUiWork) { g_inUiWork = true; }
    ~ScopedUiWorkGuard() noexcept { g_inUiWork = prev; }
};

// RAII WinRT/COM apartment initializer for fallback teardown paths that may run
// on a thread without an initialized WinRT apartment (avoids CO_E_NOTINITIALIZED).
struct ScopedWinRtApartment {
    bool shouldUninit = false;
    ScopedWinRtApartment() noexcept {
        HRESULT hr = RoInitialize(RO_INIT_MULTITHREADED);
        shouldUninit = (hr == S_OK || hr == S_FALSE);
    }
    ~ScopedWinRtApartment() noexcept {
        if (shouldUninit) {
            RoUninitialize();
        }
    }
};

// ---------------------------------------------------------------------------
// Power management, UWP/PLM lifecycle, and display state tracking
// ---------------------------------------------------------------------------

#ifndef DEVICE_NOTIFY_CALLBACK
#define DEVICE_NOTIFY_CALLBACK 2
#endif

#ifndef PBT_APMSUSPEND
#define PBT_APMSUSPEND 0x0004
#endif

#ifndef PBT_APMRESUMEAUTOMATIC
#define PBT_APMRESUMEAUTOMATIC 0x0012
#endif

#ifndef PBT_APMRESUMESUSPEND
#define PBT_APMRESUMESUSPEND 0x0007
#endif

#ifndef PBT_POWERSETTINGCHANGE
#define PBT_POWERSETTINGCHANGE 0x8013
#endif

typedef ULONG(CALLBACK* DEVICE_NOTIFY_CALLBACK_ROUTINE)(PVOID Context,
                                                        ULONG Type,
                                                        PVOID Setting);

typedef struct _DEVICE_NOTIFY_SUBSCRIBE_PARAMETERS {
    DEVICE_NOTIFY_CALLBACK_ROUTINE Callback;
    PVOID Context;
} DEVICE_NOTIFY_SUBSCRIBE_PARAMETERS, *PDEVICE_NOTIFY_SUBSCRIBE_PARAMETERS;

// GUID_CONSOLE_DISPLAY_STATE {6FE69556-704A-47A0-8F24-C28D936FDA47}
static constexpr GUID GUID_CONSOLE_DISPLAY_STATE_LOCAL = {
    0x6fe69556,
    0x704a,
    0x47a0,
    {0x8f, 0x24, 0xc2, 0x8d, 0x93, 0x6f, 0xda, 0x47}};

static constexpr ULONGLONG kColdStartGraceMs = 1000;
static constexpr ULONGLONG kWakeGracePeriodMs = 2500;
static constexpr int kMaxRebuildRetries = 3;

std::atomic<bool> g_isDisplayOn{true};
std::atomic<bool> g_isSystemAwake{true};
std::atomic<bool> g_isAppSuspended{false};
std::atomic<bool> g_isCoreWindowVisible{true};
std::atomic<ULONGLONG> g_initTimeMs{0};
std::atomic<ULONGLONG> g_resumeTimeMs{0};
HPOWERNOTIFY g_hDisplayNotify = nullptr;
HPOWERNOTIFY g_hSuspendResumeNotify = nullptr;

// UWP/PLM lifecycle subscriptions (registered on the UI thread; tokens stored
// atomically so fallback uninit can safely revoke them without races).
std::atomic<bool> g_appLifecycleSubscribed{ false };
std::atomic<int64_t> g_suspendingTokenValue{ 0 };
std::atomic<int64_t> g_resumingTokenValue{ 0 };
[[clang::no_destroy]] wucore::CoreWindow g_subscribedCoreWindow{ nullptr };
std::atomic<int64_t> g_visibilityChangedTokenValue{ 0 };

inline bool IsActiveForUi() {
    return g_isSystemAwake.load() &&
           g_isDisplayOn.load() &&
           !g_isAppSuspended.load() &&
           g_isCoreWindowVisible.load();
}

inline void UpdateWorkerWakeEvent() {
    std::lock_guard<std::mutex> lock(g_wakeEventMutex);
    if (!g_wakeEvent) {
        return;
    }
    if (IsActiveForUi()) {
        SetEvent(g_wakeEvent);
    } else {
        ResetEvent(g_wakeEvent);
    }
}

inline void NudgeWorkerThread() {
    std::lock_guard<std::mutex> lock(g_wakeEventMutex);
    if (g_nudgeEvent) {
        SetEvent(g_nudgeEvent);
    }
}

void UpdateTickCadenceFromSettings() {
    bool needSecondTicks =
        g_settings.clockStyle != L"defaultOnly" &&
        !IsVerticalStyle(g_settings.clockStyle) &&
        (g_settings.showSeconds ||
         g_settings.clockStyle == L"cyberpunk" ||
         (g_settings.clockStyle == L"ansiShadow" && g_settings.ansi.showPromptBar));
    bool prev = g_needPerSecondTicks.exchange(needSecondTicks);
    if (needSecondTicks && !prev) {
        NudgeWorkerThread();
    }
}

inline bool IsInGracePeriod(ULONGLONG now) {
    ULONGLONG initTime = g_initTimeMs.load();
    if (initTime != 0 && (now < initTime || (now - initTime) < kColdStartGraceMs)) {
        return true;
    }
    ULONGLONG resumeTime = g_resumeTimeMs.load();
    if (resumeTime != 0 && (now < resumeTime || (now - resumeTime) < kWakeGracePeriodMs)) {
        return true;
    }
    return false;
}

void EnsureLifecycleSubscriptions() {
    if (g_uninitializing.load()) {
        return;
    }

    if (!g_appLifecycleSubscribed.load()) {
        winrt::event_token suspTok{};
        winrt::event_token resTok{};
        try {
            suspTok = wac::CoreApplication::Suspending(
                [](winrt::Windows::Foundation::IInspectable const&,
                   winrt::Windows::ApplicationModel::SuspendingEventArgs const&) {
                    if (g_uninitializing.load()) return;
                    Wh_Log(L"PLM notification: CoreApplication suspending.");
                    g_isAppSuspended.store(true);
                    UpdateWorkerWakeEvent();
                });
            g_suspendingTokenValue.store(suspTok.value, std::memory_order_release);

            resTok = wac::CoreApplication::Resuming(
                [](winrt::Windows::Foundation::IInspectable const&,
                   winrt::Windows::Foundation::IInspectable const&) {
                    if (g_uninitializing.load()) return;
                    Wh_Log(L"PLM notification: CoreApplication resuming.");
                    g_isAppSuspended.store(false);
                    g_isSystemAwake.store(true);
                    g_resumeTimeMs.store(GetTickCount64());
                    g_wakeRefreshPending.store(true);
                    UpdateWorkerWakeEvent();
                    NudgeWorkerThread();
                });
            g_resumingTokenValue.store(resTok.value, std::memory_order_release);

            if (g_uninitializing.load(std::memory_order_acquire)) {
                // Mod started uninitializing while subscribing; self-revoke immediately.
                int64_t s = g_suspendingTokenValue.exchange(0, std::memory_order_acq_rel);
                if (s != 0) {
                    try { wac::CoreApplication::Suspending(winrt::event_token{ s }); } catch (...) {}
                }
                int64_t r = g_resumingTokenValue.exchange(0, std::memory_order_acq_rel);
                if (r != 0) {
                    try { wac::CoreApplication::Resuming(winrt::event_token{ r }); } catch (...) {}
                }
                return;
            }

            g_appLifecycleSubscribed.store(true);
            Wh_Log(L"Subscribed to CoreApplication PLM lifecycle events.");
        } catch (...) {
            // Roll back partial subscription so Suspending never leaks if Resuming failed.
            int64_t leakedSusp = g_suspendingTokenValue.exchange(0, std::memory_order_acq_rel);
            if (leakedSusp != 0) {
                try {
                    wac::CoreApplication::Suspending(winrt::event_token{ leakedSusp });
                } catch (...) {}
            }
            int64_t leakedRes = g_resumingTokenValue.exchange(0, std::memory_order_acq_rel);
            if (leakedRes != 0) {
                try {
                    wac::CoreApplication::Resuming(winrt::event_token{ leakedRes });
                } catch (...) {}
            }
            Wh_Log(L"Failed to subscribe to CoreApplication suspend/resume events.");
        }
    }

    try {
        auto cw = wucore::CoreWindow::GetForCurrentThread();
        if (cw && cw != g_subscribedCoreWindow) {
            int64_t oldVis = g_visibilityChangedTokenValue.exchange(0, std::memory_order_acq_rel);
            if (g_subscribedCoreWindow && oldVis != 0) {
                try {
                    g_subscribedCoreWindow.VisibilityChanged(winrt::event_token{ oldVis });
                } catch (...) {}
            }
            auto newTok = cw.VisibilityChanged(
                [](wucore::CoreWindow const&,
                   wucore::VisibilityChangedEventArgs const& args) {
                    if (g_uninitializing.load()) return;
                    bool visible = args.Visible();
                    bool wasHidden = !g_isCoreWindowVisible.exchange(visible);
                    Wh_Log(L"CoreWindow visibility changed: visible=%d (wasHidden=%d).",
                           visible, wasHidden);
                    if (visible) {
                        g_isAppSuspended.store(false);
                        g_isSystemAwake.store(true);
                        if (wasHidden) {
                            g_wakeRefreshPending.store(true);
                            NudgeWorkerThread();
                        }
                    }
                    UpdateWorkerWakeEvent();
                });
            if (g_uninitializing.load(std::memory_order_acquire)) {
                // Mod started uninitializing while subscribing; self-revoke on this ASTA thread.
                try { cw.VisibilityChanged(newTok); } catch (...) {}
                return;
            }
            // Only publish CoreWindow visibility after VisibilityChanged registration succeeded,
            // so a failed subscription can never latch g_isCoreWindowVisible = false permanently.
            g_subscribedCoreWindow = cw;
            g_visibilityChangedTokenValue.store(newTok.value, std::memory_order_release);
            g_isCoreWindowVisible.store(cw.Visible());
            UpdateWorkerWakeEvent();
            Wh_Log(L"Subscribed to CoreWindow::VisibilityChanged (visible=%d).",
                   g_isCoreWindowVisible.load());
        }
    } catch (...) {
        Wh_Log(L"Failed to subscribe to CoreWindow::VisibilityChanged.");
    }
}

void RevokeStaticAppLifecycleSubscriptions() {
    ScopedWinRtApartment apartment;
    g_appLifecycleSubscribed.store(false);

    int64_t suspVal = g_suspendingTokenValue.exchange(0);
    if (suspVal != 0) {
        try {
            wac::CoreApplication::Suspending(winrt::event_token{ suspVal });
        } catch (...) {}
    }

    int64_t resVal = g_resumingTokenValue.exchange(0);
    if (resVal != 0) {
        try {
            wac::CoreApplication::Resuming(winrt::event_token{ resVal });
        } catch (...) {}
    }
}

void RevokeLifecycleSubscriptionsOnUiThread() {
    int64_t visVal = g_visibilityChangedTokenValue.exchange(0);
    if (g_subscribedCoreWindow) {
        if (visVal != 0) {
            try {
                g_subscribedCoreWindow.VisibilityChanged(winrt::event_token{ visVal });
            } catch (...) {}
        }
        g_subscribedCoreWindow = nullptr;
    }
    RevokeStaticAppLifecycleSubscriptions();
}

void RevokeLifecycleSubscriptionsFallback() {
    // CoreWindow is ASTA-bound (non-agile): never invoke methods on or release
    // g_subscribedCoreWindow from a non-UI MTA thread. Only revoke static agile
    // CoreApplication PLM subscriptions here.
    g_visibilityChangedTokenValue.store(0, std::memory_order_release);
    RevokeStaticAppLifecycleSubscriptions();
}

ULONG CALLBACK SuspendResumeCallback(PVOID /*context*/,
                                     ULONG type,
                                     PVOID /*setting*/) {
    if (type == PBT_APMSUSPEND) {
        Wh_Log(L"Power notification: System suspending (PBT_APMSUSPEND).");
        g_isSystemAwake.store(false);
        UpdateWorkerWakeEvent();
    } else if (type == PBT_APMRESUMEAUTOMATIC || type == PBT_APMRESUMESUSPEND) {
        Wh_Log(L"Power notification: System resumed (type=0x%x).", type);
        g_isSystemAwake.store(true);
        g_resumeTimeMs.store(GetTickCount64());
        g_wakeRefreshPending.store(true);
        UpdateWorkerWakeEvent();
        NudgeWorkerThread();
    }
    return 0;
}

ULONG CALLBACK DisplaySettingCallback(PVOID /*context*/,
                                      ULONG type,
                                      PVOID setting) {
    if (type == PBT_POWERSETTINGCHANGE && setting) {
        auto* pbs = reinterpret_cast<const POWERBROADCAST_SETTING*>(setting);
        if (pbs->DataLength >= sizeof(DWORD)) {
            DWORD state = *reinterpret_cast<const DWORD*>(pbs->Data);
            if (state == 0) {
                Wh_Log(L"Display notification: Console display is OFF.");
                g_isDisplayOn.store(false);
                UpdateWorkerWakeEvent();
            } else if (state == 1) {
                bool wasOff = !g_isDisplayOn.exchange(true);
                bool wasAsleep = !g_isSystemAwake.exchange(true);
                Wh_Log(L"Display notification: Console display is ON (wasOff=%d, wasAsleep=%d).",
                       wasOff, wasAsleep);
                if (wasOff || wasAsleep) {
                    g_resumeTimeMs.store(GetTickCount64());
                    g_wakeRefreshPending.store(true);
                    NudgeWorkerThread();
                }
                UpdateWorkerWakeEvent();
            } else {
                // state == 2 is DISPLAY_DIMMED (pre-sleep): do not trigger a UI rebuild
                Wh_Log(L"Display notification: Console display is DIMMED (state=%u).", state);
            }
        }
    }
    return 0;
}

UINT g_runOnUiThreadMessage = 0;

using RunOnUiThreadProc = void(WINAPI*)(PVOID);

enum class UiDispatchResult {
    Succeeded,
    Reentrant,
    FailedOrTimedOut
};

static constexpr int kUiTaskPending = 0;
static constexpr int kUiTaskRunning = 1;
static constexpr int kUiTaskSucceeded = 2;
static constexpr int kUiTaskCancelled = 3;
static constexpr int kUiTaskFailed = 4;
static constexpr int kUiTaskReentrant = 5;

std::atomic<uint64_t> g_uiTaskGeneration{ 0 };
std::atomic<int> g_uiTaskState{ kUiTaskCancelled };
RunOnUiThreadProc g_uiTaskProc = nullptr;
PVOID g_uiTaskParam = nullptr;

// WH_CALLWNDPROC hook used by RunOnUiThread(). It runs on the target UI thread
// before the window procedure sees the message. Uses atomic state handshaking
// with RunOnUiThread() so timed-out calls never touch stale stack data or
// unload the DLL mid-execution, and refuses reentrant dispatch while UI work is
// already active on this thread.
LRESULT CALLBACK RunOnUiThreadHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    struct ScopedCallWndHook {
        ScopedCallWndHook() noexcept { g_activeCallWndHooks.fetch_add(1, std::memory_order_acq_rel); }
        ~ScopedCallWndHook() noexcept { g_activeCallWndHooks.fetch_sub(1, std::memory_order_acq_rel); }
    } hookGuard;

    if (nCode == HC_ACTION) {
        const CWPSTRUCT* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
        if (cwp && cwp->message == g_runOnUiThreadMessage &&
            cwp->wParam == static_cast<WPARAM>(g_uiTaskGeneration.load(std::memory_order_acquire))) {
            int expected = kUiTaskPending;
            if (g_inUiWork) {
                if (g_uiTaskState.compare_exchange_strong(expected, kUiTaskReentrant, std::memory_order_acq_rel)) {
                    HANDLE doneEvt = g_uiTaskDoneEvent.load(std::memory_order_acquire);
                    if (doneEvt) SetEvent(doneEvt);
                }
            } else if (g_uiTaskState.compare_exchange_strong(expected, kUiTaskRunning, std::memory_order_acq_rel)) {
                HANDLE doneEvt = g_uiTaskDoneEvent.load(std::memory_order_acquire);
                int finalState = kUiTaskFailed;
                {
                    ScopedUiWorkGuard guard;
                    RunOnUiThreadProc proc = g_uiTaskProc;
                    PVOID param = g_uiTaskParam;
                    if (proc) {
                        try {
                            proc(param);
                            finalState = kUiTaskSucceeded;
                        } catch (winrt::hresult_error const& e) {
                            Wh_Log(L"UI task failed: %s", e.message().c_str());
                        } catch (...) {
                            Wh_Log(L"UI task failed with an unknown error.");
                        }
                    }
                }
                g_uiTaskState.store(finalState, std::memory_order_release);
                if (doneEvt) SetEvent(doneEvt);
            }
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

// Runs proc on the thread that owns hWnd.
// When timeoutMs == INFINITE (used by Wh_ModUninit), uses a blocking SendMessageW
// and waits indefinitely for task completion and hook drain so the DLL can never
// unload while mod code or injected objects remain live on the UI thread.
// When timeoutMs is finite (used by Wh_ModSettingsChanged), uses SendMessageTimeoutW
// so a busy/suspended UI thread simply defers the settings refresh.
UiDispatchResult RunOnUiThread(HWND hWnd, RunOnUiThreadProc proc, PVOID param, DWORD timeoutMs = 1500) {
    if (!hWnd || !proc) {
        return UiDispatchResult::FailedOrTimedOut;
    }

    const bool blocking = (timeoutMs == INFINITE);

    DWORD threadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (!threadId) {
        return UiDispatchResult::FailedOrTimedOut;
    }

    if (threadId == GetCurrentThreadId()) {
        if (g_inUiWork) {
            return UiDispatchResult::Reentrant;
        }
        ScopedUiWorkGuard guard;
        try {
            proc(param);
            return UiDispatchResult::Succeeded;
        } catch (winrt::hresult_error const& e) {
            Wh_Log(L"UI task failed on UI thread: %s", e.message().c_str());
            return UiDispatchResult::FailedOrTimedOut;
        } catch (...) {
            Wh_Log(L"UI task failed on UI thread with an unknown error.");
            return UiDispatchResult::FailedOrTimedOut;
        }
    }

    std::lock_guard<std::mutex> lock(g_runOnUiThreadMutex);

    HANDLE doneEvt = g_uiTaskDoneEvent.load(std::memory_order_acquire);
    if (!g_runOnUiThreadMessage || !doneEvt) {
        return UiDispatchResult::FailedOrTimedOut;
    }
    // Never overwrite task state/globals if a previous timed-out task is still running on the UI thread.
    if (g_uiTaskState.load(std::memory_order_acquire) == kUiTaskRunning) {
        if (!blocking) {
            return UiDispatchResult::FailedOrTimedOut;
        }
        WaitForSingleObject(doneEvt, INFINITE);
    }

    ResetEvent(doneEvt);
    g_uiTaskProc = proc;
    g_uiTaskParam = param;
    g_uiTaskState.store(kUiTaskPending, std::memory_order_release);
    uint64_t gen = g_uiTaskGeneration.fetch_add(1, std::memory_order_acq_rel) + 1;

    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, RunOnUiThreadHookProc, nullptr, threadId);
    if (!hook) {
        g_uiTaskState.store(kUiTaskCancelled, std::memory_order_release);
        Wh_Log(L"SetWindowsHookEx(WH_CALLWNDPROC) failed: %u", GetLastError());
        return UiDispatchResult::FailedOrTimedOut;
    }

    if (blocking) {
        SendMessageW(hWnd, g_runOnUiThreadMessage, static_cast<WPARAM>(gen), 0);
    } else {
        DWORD_PTR sendResult = 0;
        SendMessageTimeoutW(
            hWnd,
            g_runOnUiThreadMessage,
            static_cast<WPARAM>(gen),
            0,
            SMTO_ABORTIFHUNG | SMTO_BLOCK,
            timeoutMs,
            &sendResult);
    }

    auto waitForHookDrain = [blocking]() {
        if (blocking) {
            while (g_activeCallWndHooks.load(std::memory_order_acquire) > 0) {
                Sleep(10);
            }
        } else {
            for (int i = 0; i < 40 && g_activeCallWndHooks.load(std::memory_order_acquire) > 0 && !g_isAppSuspended.load(); ++i) {
                Sleep(10);
            }
        }
    };

    int expected = kUiTaskPending;
    if (g_uiTaskState.compare_exchange_strong(expected, kUiTaskCancelled, std::memory_order_acq_rel)) {
        // Hook never claimed the task before return/timeout; unhook and drain any in-flight callback.
        UnhookWindowsHookEx(hook);
        waitForHookDrain();
        return UiDispatchResult::FailedOrTimedOut;
    }

    // The UI thread claimed the task (Running or Reentrant) and will signal doneEvt as its
    // final touch of our globals. On blocking unload, wait indefinitely until completion.
    DWORD waitRes = WaitForSingleObject(doneEvt, blocking ? INFINITE : 5000);
    UnhookWindowsHookEx(hook);
    if (waitRes != WAIT_OBJECT_0) {
        Wh_Log(L"RunOnUiThread timed out waiting for claimed UI task completion (res=%u).", waitRes);
        return UiDispatchResult::FailedOrTimedOut;
    }
    waitForHookDrain();

    int state = g_uiTaskState.load(std::memory_order_acquire);
    if (state == kUiTaskSucceeded) return UiDispatchResult::Succeeded;
    if (state == kUiTaskReentrant) return UiDispatchResult::Reentrant;
    return UiDispatchResult::FailedOrTimedOut;
}

// ---------------------------------------------------------------------------
// Visual tree helpers
// ---------------------------------------------------------------------------

bool IsClockAttached() {
    if (!g_activeClockElement) {
        return false;
    }
    try {
        return wuxm::VisualTreeHelper::GetParent(g_activeClockElement) != nullptr;
    } catch (...) {
        return false;
    }
}

TrackedPropertyValue CaptureDependencyProperty(
    wux::FrameworkElement const& element,
    wux::DependencyProperty const& prop)
{
    TrackedPropertyValue saved;
    saved.property = prop;
    try {
        auto localValue = element.ReadLocalValue(prop);
        saved.hadLocalValue = !(localValue == wux::DependencyProperty::UnsetValue());
        if (saved.hadLocalValue) {
            saved.originalValue = localValue;
        }
    } catch (...) {
        saved.hadLocalValue = false;
    }
    return saved;
}

void RestoreDependencyProperty(
    wux::FrameworkElement const& element,
    TrackedPropertyValue const& saved)
{
    if (!element || !saved.property) {
        return;
    }
    try {
        if (saved.hadLocalValue) {
            element.SetValue(saved.property, saved.originalValue);
        } else {
            element.ClearValue(saved.property);
        }
    } catch (...) {
        try {
            element.ClearValue(saved.property);
        } catch (...) {}
    }
}

void RestoreSingleTrackedElement(TrackedElement& trackedElement) {
    if (!trackedElement.element) {
        return;
    }
    TrackedPropertyValue saved{
        wux::UIElement::VisibilityProperty(),
        trackedElement.originalValue,
        trackedElement.hadLocalValue
    };
    RestoreDependencyProperty(trackedElement.element, saved);
}

// Restores the local Visibility value that existed before this mod hid an
// element. ClearValue() is used when the element had no local value, which
// keeps Windows' own bindings and visual states intact.
void RestoreTrackedElements(std::optional<std::vector<TrackedElement>>& trackedOpt) {
    if (!trackedOpt) {
        return;
    }
    for (auto& trackedElement : *trackedOpt) {
        RestoreSingleTrackedElement(trackedElement);
    }
    trackedOpt.reset();
}

// Keeps the tracking list in sync with the current tree and hides only the
// elements that are actually supposed to be hidden.
void SyncTrackedElements(std::optional<std::vector<TrackedElement>>& trackedOpt,
                         std::vector<wux::FrameworkElement> const& found,
                         bool shouldHide) {
    if (trackedOpt) {
        auto& tracked = *trackedOpt;
        tracked.erase(
            std::remove_if(tracked.begin(), tracked.end(),
                           [&found](TrackedElement& trackedElement) {
                               if (!trackedElement.element) {
                                   return true;
                               }
                               bool stillPresent = std::any_of(
                                   found.begin(), found.end(),
                                   [&trackedElement](wux::FrameworkElement const& element) {
                                       return element == trackedElement.element;
                                   });
                               if (!stillPresent) {
                                   // Restore before dropping so a temporarily detached element
                                   // recovers its true original value if it reappears later.
                                   RestoreSingleTrackedElement(trackedElement);
                                   return true;
                               }
                               return false;
                           }),
            tracked.end());
    }

    if (!shouldHide) {
        RestoreTrackedElements(trackedOpt);
        return;
    }

    if (!trackedOpt) {
        trackedOpt.emplace();
    }
    auto& tracked = *trackedOpt;

    auto prop = wux::UIElement::VisibilityProperty();
    for (auto const& element : found) {
        if (!element) {
            continue;
        }

        bool alreadyTracked = std::any_of(
            tracked.begin(), tracked.end(),
            [&element](TrackedElement const& trackedElement) {
                return trackedElement.element == element;
            });
        if (alreadyTracked) {
            continue;
        }

        auto saved = CaptureDependencyProperty(element, prop);
        TrackedElement trackedElement;
        trackedElement.element = element;
        trackedElement.originalValue = std::move(saved.originalValue);
        trackedElement.hadLocalValue = saved.hadLocalValue;

        tracked.push_back(std::move(trackedElement));
        try {
            element.Visibility(wux::Visibility::Collapsed);
        } catch (...) {}
    }

    // Re-assert the value on every scan. Local values normally win over visual
    // states, but re-applying is cheap and keeps the element hidden if Windows
    // replaces the tree or resets the property.
    for (auto& trackedElement : tracked) {
        try {
            trackedElement.element.Visibility(wux::Visibility::Collapsed);
        } catch (...) {}
    }

    if (tracked.empty()) {
        trackedOpt.reset();
    }
}

void SavePropertyOnce(ModifiedDefaultElement& entry, wux::DependencyProperty const& prop) {
    for (auto const& saved : entry.savedProperties) {
        if (saved.property == prop) {
            return;
        }
    }
    entry.savedProperties.push_back(CaptureDependencyProperty(entry.element, prop));
}

void RestoreSingleModifiedDefaultElement(ModifiedDefaultElement& entry) {
    if (!entry.element) {
        return;
    }
    for (auto const& saved : entry.savedProperties) {
        RestoreDependencyProperty(entry.element, saved);
    }
    entry.appliedTransform = nullptr;
}

void RestoreModifiedDefaultClockElements() {
    if (!g_modifiedDefaultClockElements) {
        return;
    }
    for (auto& entry : *g_modifiedDefaultClockElements) {
        RestoreSingleModifiedDefaultElement(entry);
    }
    g_modifiedDefaultClockElements.reset();
}

// Resizes and/or repositions the native Windows 11 lock screen clock
// (TimeAndDatePanel, Time, Date) when clockStyle == "defaultOnly".
void SyncDefaultClockStyle(std::vector<wux::FrameworkElement> const& clockElements) {
    bool hasResize = (g_settings.rawClockFontSize > 0);
    bool hasAlign = (g_settings.rawClockAlignment != L"auto");
    bool hasOffset = (g_settings.verticalOffset != 0 || g_settings.horizontalOffset != 0);

    if (!hasResize && !hasAlign && !hasOffset) {
        RestoreModifiedDefaultClockElements();
        return;
    }

    if (g_modifiedDefaultClockElements) {
        auto& list = *g_modifiedDefaultClockElements;
        list.erase(
            std::remove_if(list.begin(), list.end(),
                           [&clockElements](ModifiedDefaultElement& entry) {
                               if (!entry.element) return true;
                               bool stillPresent = std::any_of(
                                   clockElements.begin(), clockElements.end(),
                                   [&entry](wux::FrameworkElement const& el) {
                                       return el == entry.element;
                                   });
                               if (!stillPresent) {
                                   // Restore original properties before forgetting so reappearing
                                   // elements don't capture already-scaled/shifted values as original.
                                   RestoreSingleModifiedDefaultElement(entry);
                                   return true;
                               }
                               return false;
                           }),
            list.end());
    }

    if (!g_modifiedDefaultClockElements) {
        g_modifiedDefaultClockElements.emplace();
    }
    auto& list = *g_modifiedDefaultClockElements;

    for (auto const& el : clockElements) {
        if (!el) continue;
        bool exists = std::any_of(list.begin(), list.end(),
                                  [&el](ModifiedDefaultElement const& entry) {
                                      return entry.element == el;
                                  });
        if (exists) continue;

        ModifiedDefaultElement entry;
        entry.element = el;
        try {
            entry.name = el.Name().c_str();
            if (auto tb = el.try_as<wuxc::TextBlock>()) {
                entry.originalFontSize = tb.FontSize();
            }
        } catch (...) {}
        list.push_back(std::move(entry));
    }

    double scale = hasResize ? ((double)g_settings.rawClockFontSize / 100.0) : 1.0;
    bool resizedViaFontSize = false;

    if (hasResize) {
        for (auto& entry : list) {
            if (entry.name == L"Time" || entry.name == L"Date") {
                try {
                    if (auto tb = entry.element.try_as<wuxc::TextBlock>()) {
                        if (entry.originalFontSize > 0.0) {
                            SavePropertyOnce(entry, wuxc::TextBlock::FontSizeProperty());
                            double targetSize = std::max(8.0, entry.originalFontSize * scale);
                            if (std::abs(tb.FontSize() - targetSize) > 0.01) {
                                tb.FontSize(targetSize);
                            }
                            resizedViaFontSize = true;
                        }
                    }
                } catch (...) {}
            }
        }
    }

    if (hasAlign) {
        bool isLeft = IsAlignmentLeft(g_settings.rawClockAlignment);
        bool isRight = IsAlignmentRight(g_settings.rawClockAlignment);
        bool isTop = IsAlignmentTop(g_settings.rawClockAlignment);
        bool isBottom = IsAlignmentBottom(g_settings.rawClockAlignment);

        auto hAlign = isLeft ? wux::HorizontalAlignment::Left
                             : (isRight ? wux::HorizontalAlignment::Right : wux::HorizontalAlignment::Center);
        auto vAlign = isTop ? wux::VerticalAlignment::Top
                            : (isBottom ? wux::VerticalAlignment::Bottom : wux::VerticalAlignment::Center);
        auto tAlign = isLeft ? wux::TextAlignment::Left
                             : (isRight ? wux::TextAlignment::Right : wux::TextAlignment::Center);

        for (auto& entry : list) {
            try {
                if (entry.name == L"TimeAndDatePanel") {
                    SavePropertyOnce(entry, wux::FrameworkElement::HorizontalAlignmentProperty());
                    SavePropertyOnce(entry, wux::FrameworkElement::VerticalAlignmentProperty());
                    SavePropertyOnce(entry, wux::FrameworkElement::MarginProperty());
                    entry.element.HorizontalAlignment(hAlign);
                    entry.element.VerticalAlignment(vAlign);
                    entry.element.Margin(wux::Thickness{
                        isLeft ? 80.0 : 0.0,
                        isTop ? 96.0 : 0.0,
                        isRight ? 80.0 : 0.0,
                        isBottom ? 80.0 : 0.0
                    });
                } else if (entry.name == L"Time" || entry.name == L"Date") {
                    SavePropertyOnce(entry, wux::FrameworkElement::HorizontalAlignmentProperty());
                    entry.element.HorizontalAlignment(hAlign);
                    if (auto tb = entry.element.try_as<wuxc::TextBlock>()) {
                        SavePropertyOnce(entry, wuxc::TextBlock::TextAlignmentProperty());
                        tb.TextAlignment(tAlign);
                    }
                }
            } catch (...) {}
        }
    }

    bool needFallbackScale = (hasResize && !resizedViaFontSize);
    if (hasOffset || needFallbackScale) {
        double targetTx = (double)g_settings.horizontalOffset;
        double targetTy = (double)g_settings.verticalOffset;
        double targetSx = needFallbackScale ? scale : 1.0;
        double targetSy = needFallbackScale ? scale : 1.0;

        for (auto& entry : list) {
            if (entry.name == L"TimeAndDatePanel") {
                try {
                    SavePropertyOnce(entry, wux::UIElement::RenderTransformProperty());
                    if (needFallbackScale) {
                        SavePropertyOnce(entry, wux::UIElement::RenderTransformOriginProperty());
                        entry.element.RenderTransformOrigin(winrt::Windows::Foundation::Point{ 0.5f, 0.5f });
                    }
                    // Reuse our own CompositeTransform instead of allocating a new one every 3s scan
                    if (entry.appliedTransform &&
                        entry.element.RenderTransform() == entry.appliedTransform) {
                        if (std::abs(entry.appliedTransform.TranslateX() - targetTx) > 0.01) {
                            entry.appliedTransform.TranslateX(targetTx);
                        }
                        if (std::abs(entry.appliedTransform.TranslateY() - targetTy) > 0.01) {
                            entry.appliedTransform.TranslateY(targetTy);
                        }
                        if (std::abs(entry.appliedTransform.ScaleX() - targetSx) > 1e-4) {
                            entry.appliedTransform.ScaleX(targetSx);
                        }
                        if (std::abs(entry.appliedTransform.ScaleY() - targetSy) > 1e-4) {
                            entry.appliedTransform.ScaleY(targetSy);
                        }
                    } else {
                        wuxm::CompositeTransform ct;
                        ct.TranslateX(targetTx);
                        ct.TranslateY(targetTy);
                        ct.ScaleX(targetSx);
                        ct.ScaleY(targetSy);
                        entry.appliedTransform = ct;
                        entry.element.RenderTransform(ct);
                    }
                } catch (...) {}
            }
        }
    } else {
        // Clear any prior fallback scale transform if Time/Date appeared and took over via FontSize,
        // preventing scale * scale double-scaling when hasOffset == false.
        for (auto& entry : list) {
            if (entry.name == L"TimeAndDatePanel" && entry.appliedTransform) {
                try {
                    if (entry.element.RenderTransform() == entry.appliedTransform) {
                        entry.appliedTransform.TranslateX(0.0);
                        entry.appliedTransform.TranslateY(0.0);
                        entry.appliedTransform.ScaleX(1.0);
                        entry.appliedTransform.ScaleY(1.0);
                    }
                } catch (...) {}
            }
        }
    }

    if (list.empty()) {
        g_modifiedDefaultClockElements.reset();
    }
}

// ---------------------------------------------------------------------------
// Clock element management
// ---------------------------------------------------------------------------

void RemoveActiveClockElement() {
    if (!g_activeClockElement) {
        return;
    }
    if (g_lockRootGrid) {
        uint32_t index = 0;
        try {
            if (g_lockRootGrid.Children().IndexOf(g_activeClockElement, index)) {
                g_lockRootGrid.Children().RemoveAt(index);
            }
        } catch (...) {}
    }
    g_activeClockElement = nullptr;
}

// Releases every strong XAML reference. Must run on the lock screen UI thread.
void ResetClockElementReferences() {
    g_ampmTextBlock = nullptr;
    g_dateTextBlock = nullptr;
    g_flipRefs.Reset();
    g_minimalistRefs.Reset();
    g_macosVectorRefs.Reset();
    g_verticalRefs.Reset();
    g_pixelRefs.Reset();
    g_batteryRefs.Reset();
    g_cyberpunkRefs.Reset();
    g_ansiRefs.Reset();
    g_sharedGlass.Reset();
}

void RestoreDefaultElements() {
    RestoreModifiedDefaultClockElements();
    RestoreTrackedElements(g_hiddenClockElements);
    RestoreTrackedElements(g_hiddenWidgetElements);
}

struct ScanResult {
    wuxc::Grid root{ nullptr };
    wuxc::Grid fallbackRoot{ nullptr };
    int fallbackRootDepth = 999;
    bool hasLockRoot = false;
    bool hasMainPage = false;
    std::vector<wux::FrameworkElement> clockElements;
    std::vector<wux::FrameworkElement> widgetElements;
};

// UI-thread-only diagnostic & fallback counters (never triggered on normal systems
// where LockRootGrid / MainPageContainer is found immediately).
int g_missingRootScanCount = 0;
bool g_loggedMissingRoot = false;
bool g_loggedWindowNotReady = false;

void ScanNode(wux::DependencyObject const& node, ScanResult& result, int depth) {
    if (!node || depth > 96) {
        return;
    }

    // Our own clock contains hundreds of Ellipses in the pixel style. There is
    // nothing to find inside it, so skip the whole subtree.
    if (g_activeClockElement && node == g_activeClockElement) {
        return;
    }

    if (auto element = node.try_as<wux::FrameworkElement>()) {
        auto name = element.Name();

        if (name == L"LockRootGrid") {
            if (!result.hasLockRoot) {
                if (auto grid = element.try_as<wuxc::Grid>()) {
                    result.root = grid;
                    result.hasLockRoot = true;
                }
            }
        } else if (name == L"MainPageContainer") {
            if (!result.hasMainPage) {
                if (auto grid = element.try_as<wuxc::Grid>()) {
                    if (!result.hasLockRoot) {
                        result.root = grid;
                    }
                    result.hasMainPage = true;
                }
            }
        } else if (name == L"TimeAndDatePanel" || name == L"Time" || name == L"Date") {
            result.clockElements.push_back(element);
        } else if (name == L"AdaptiveCardDetailContainer" ||
                   name == L"DetailTextPanel" || name == L"LockWidgetCanvas") {
            result.widgetElements.push_back(element);
        } else if (!result.hasLockRoot && !result.hasMainPage &&
                   depth <= 6 && depth < result.fallbackRootDepth) {
            if (auto grid = element.try_as<wuxc::Grid>()) {
                result.fallbackRoot = grid;
                result.fallbackRootDepth = depth;
            }
        }
    }

    int childCount = 0;
    try {
        childCount = wuxm::VisualTreeHelper::GetChildrenCount(node);
    } catch (...) {
        return;
    }
    for (int i = 0; i < childCount; i++) {
        try {
            ScanNode(wuxm::VisualTreeHelper::GetChild(node, i), result, depth + 1);
        } catch (...) {}
    }
}

// Finds the lock screen root and the stock clock/widget elements, then injects
// or refreshes the selected clock. Must run on the lock screen UI thread.
void AttachToTree() {
    if (!IsActiveForUi()) {
        return;
    }

    wux::Window currentWindow{nullptr};
    bool windowVisible = false;
    try {
        currentWindow = wux::Window::Current();
        windowVisible = currentWindow && currentWindow.Visible();
        if (!windowVisible) {
            if (!g_lockRootGrid && !g_loggedWindowNotReady) {
                ULONGLONG now = GetTickCount64();
                ULONGLONG initMs = g_initTimeMs.load();
                if (initMs != 0 && now > initMs && (now - initMs) >= 5000) {
                    g_loggedWindowNotReady = true;
                    Wh_Log(L"Diagnostic: AttachToTree waiting after 5s (Window::Current()=%s, visible=%d).",
                           currentWindow ? L"valid" : L"null", windowVisible ? 1 : 0);
                }
            }
            return;
        }
    } catch (...) {
        return;
    }

    wux::UIElement content{nullptr};
    try {
        content = currentWindow.Content();
    } catch (...) {
        return;
    }
    if (!content) {
        if (!g_lockRootGrid && !g_loggedWindowNotReady) {
            ULONGLONG now = GetTickCount64();
            ULONGLONG initMs = g_initTimeMs.load();
            if (initMs != 0 && now > initMs && (now - initMs) >= 5000) {
                g_loggedWindowNotReady = true;
                Wh_Log(L"Diagnostic: AttachToTree waiting after 5s (Window::Current().Content() is null).");
            }
        }
        return;
    }

    ScanResult scan;
    ScanNode(content, scan, 0);
    if (!scan.root) {
        ++g_missingRootScanCount;
        // Fallback ONLY if standard LockRootGrid/MainPageContainer are absent AND either
        // stock clock elements are already present (tree finished loading under a renamed root)
        // or 12 consecutive scans (~3s) elapsed without finding them.
        if (scan.fallbackRoot &&
            (!scan.clockElements.empty() || g_missingRootScanCount >= 12)) {
            scan.root = scan.fallbackRoot;
            std::wstring fbName;
            try { fbName = scan.fallbackRoot.Name().c_str(); } catch (...) {}
            if (g_lockRootGrid != scan.root) {
                Wh_Log(L"LockRootGrid/MainPageContainer not found; using fallback Grid '%s' (depth=%d, clockElements=%zu).",
                       fbName.empty() ? L"<unnamed>" : fbName.c_str(),
                       scan.fallbackRootDepth,
                       scan.clockElements.size());
            }
        } else {
            if (g_missingRootScanCount == 12 && !g_loggedMissingRoot) {
                g_loggedMissingRoot = true;
                std::wstring rootName;
                try {
                    if (auto fe = content.try_as<wux::FrameworkElement>()) {
                        rootName = fe.Name().c_str();
                    }
                } catch (...) {}
                Wh_Log(L"Diagnostic: No LockRootGrid/MainPageContainer or fallback Grid found after 12 scans (contentName='%s', clockElements=%zu).",
                       rootName.empty() ? L"<unnamed>" : rootName.c_str(),
                       scan.clockElements.size());
            }
            // The tree is still being built; the next tick will retry.
            return;
        }
    } else {
        g_missingRootScanCount = 0;
        g_loggedMissingRoot = false;
        g_loggedWindowNotReady = false;
    }

    bool sameRoot = (g_lockRootGrid == scan.root);
    if (!sameRoot) {
        RemoveActiveClockElement();
        ResetClockElementReferences();
        g_lockRootGrid = scan.root;
        g_timeCache.Invalidate();
        Wh_Log(L"Attached to the lock screen visual tree.");
    }

    bool hideClock = (g_settings.clockStyle != L"defaultOnly");
    if (hideClock) {
        RestoreModifiedDefaultClockElements();
    }
    SyncTrackedElements(g_hiddenClockElements, scan.clockElements, hideClock);
    SyncTrackedElements(g_hiddenWidgetElements, scan.widgetElements,
                        g_settings.hideDefaultWidgets);

    if (g_settings.clockStyle == L"defaultOnly") {
        RemoveActiveClockElement();
        ResetClockElementReferences();
        g_timeCache.Invalidate();
        SyncDefaultClockStyle(scan.clockElements);
        g_isTreeAttached.store(true);
        return;
    }

    if (!g_activeClockElement || !IsClockAttached()) {
        RemoveActiveClockElement();
        ResetClockElementReferences();
        g_timeCache.Invalidate();

        try {
            g_activeClockElement = BuildClockElement();
            if (g_activeClockElement) {
                g_lockRootGrid.Children().Append(g_activeClockElement);
                g_isTreeAttached.store(true);
                Wh_Log(L"Clock injected: style=%s, seconds=%d",
                       g_settings.clockStyle.c_str(), g_settings.showSeconds);
            }
        } catch (winrt::hresult_error const& e) {
            Wh_Log(L"Failed to inject clock: %s", e.message().c_str());
            RemoveActiveClockElement();
            ResetClockElementReferences();
            g_timeCache.Invalidate();
            g_isTreeAttached.store(false);
        } catch (...) {
            Wh_Log(L"Failed to inject clock: unknown error.");
            RemoveActiveClockElement();
            ResetClockElementReferences();
            g_timeCache.Invalidate();
            g_isTreeAttached.store(false);
        }
    }

    if (g_activeClockElement) {
        g_isTreeAttached.store(true);
        UpdateTimeAndDate();
    }
}

static constexpr DWORD kInvalidWallSecond = 0xFFFFFFFFu;
ULONGLONG g_lastUiTick = 0;
ULONGLONG g_lastFullScan = 0;
DWORD g_lastTickWallSec = kInvalidWallSecond;

// Reloads settings and rebuilds the clock on the UI thread.
void WINAPI RebuildOnUiThread(PVOID) {
    ScopedUiWorkGuard guard;
    g_settingsDirty.store(false);
    g_wakeRefreshPending.store(false);
    LoadSettings();
    RestoreDefaultElements();
    RemoveActiveClockElement();
    ResetClockElementReferences();
    g_timeCache.Invalidate();
    g_lockRootGrid = nullptr;
    g_isTreeAttached.store(false);
    g_missingRootScanCount = 0;
    g_loggedMissingRoot = false;
    g_loggedWindowNotReady = false;
    g_lastFullScan = GetTickCount64();
    AttachToTree();
    Wh_Log(L"Settings applied on the lock screen UI thread.");
}

// ---------------------------------------------------------------------------
// Periodic UI work
// ---------------------------------------------------------------------------

void OnUiThreadTick() {
    if (g_inUiWork) {
        return;
    }
    ScopedUiWorkGuard guard;

    if (!IsActiveForUi()) {
        return;
    }

    HWND coreWnd = g_coreWindow.load();
    if (!coreWnd || !IsWindow(coreWnd) || !IsWindowVisible(coreWnd)) {
        return;
    }

    // Subscribe to UWP/PLM lifecycle events as early as possible on the UI thread,
    // even while cold-start or wake grace periods are still active.
    EnsureLifecycleSubscriptions();
    if (!IsActiveForUi()) {
        return;
    }

    ULONGLONG now = GetTickCount64();
    if (IsInGracePeriod(now)) {
        return;
    }

    // Always let a tick through when the wall-clock second changes (or when an
    // urgent wake/settings refresh is pending), so seconds advance evenly once
    // per second instead of being delayed by an unrelated throttle phase.
    SYSTEMTIME stNow;
    GetLocalTime(&stNow);
    DWORD currentWallSec =
        static_cast<DWORD>(stNow.wHour) * 3600u +
        static_cast<DWORD>(stNow.wMinute) * 60u +
        static_cast<DWORD>(stNow.wSecond);
    bool secondChanged = (currentWallSec != g_lastTickWallSec);
    bool urgentRefresh =
        g_wakeRefreshPending.load() ||
        (g_settingsDirty.load() && now >= g_nextRebuildRetryMs.load());

    ULONGLONG intervalMs = (!g_lockRootGrid) ? 250 : 1000;
    if (!secondChanged && !urgentRefresh && (now - g_lastUiTick) < intervalMs) {
        return;
    }

    try {
        auto currentWindow = wux::Window::Current();
        if (!currentWindow || !currentWindow.Visible()) {
            return;
        }
    } catch (...) {
        return;
    }

    g_lastUiTick = now;
    g_lastTickWallSec = currentWallSec;

    if (g_settingsDirty.load() && now >= g_nextRebuildRetryMs.load()) {
        if (g_settingsDirty.exchange(false)) {
            try {
                RebuildOnUiThread(nullptr);
                g_rebuildFailCount.store(0);
                g_nextRebuildRetryMs.store(0);
            } catch (...) {
                int fails = g_rebuildFailCount.fetch_add(1) + 1;
                if (fails < kMaxRebuildRetries) {
                    ULONGLONG backoffMs = static_cast<ULONGLONG>(1000) << fails;
                    g_nextRebuildRetryMs.store(now + backoffMs);
                    g_settingsDirty.store(true);
                } else {
                    Wh_Log(L"Rebuild failed %d times; pausing retries until next settings change.",
                           fails);
                }
                throw;
            }
            return;
        }
    }

    bool wakeRefresh = g_wakeRefreshPending.exchange(false);
    bool hasClockStyle = (g_settings.clockStyle != L"defaultOnly");
    bool needScan = (wakeRefresh || !g_lockRootGrid ||
                     (hasClockStyle && !g_activeClockElement) ||
                     (now - g_lastFullScan) >= 3000);
    if (needScan) {
        g_lastFullScan = now;
        if (wakeRefresh) {
            g_timeCache.Invalidate();
        }
        AttachToTree();
    } else if (hasClockStyle) {
        UpdateTimeAndDate();
    }
}

LRESULT CALLBACK GetMessageHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && wParam == PM_REMOVE && !g_uninitializing.load()) {
        struct ScopedActiveTick {
            ScopedActiveTick() noexcept { g_activeUiTicks.fetch_add(1, std::memory_order_acq_rel); }
            ~ScopedActiveTick() noexcept { g_activeUiTicks.fetch_sub(1, std::memory_order_acq_rel); }
        } activeTickGuard;
        try {
            OnUiThreadTick();
        } catch (winrt::hresult_error const& e) {
            Wh_Log(L"UI tick failed: %s", e.message().c_str());
        } catch (...) {
            Wh_Log(L"UI tick failed with an unknown error.");
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

// ---------------------------------------------------------------------------
// Teardown and worker thread
// ---------------------------------------------------------------------------

void WINAPI TeardownOnUiThread(PVOID) {
    ScopedUiWorkGuard guard;

    // Unhook from the UI thread: no WH_GETMESSAGE callback can be executing at
    // the same time on this thread, so it is safe for the DLL to unload next.
    HHOOK hook = g_getMessageHook.exchange(nullptr);
    if (hook) {
        UnhookWindowsHookEx(hook);
    }

    try { RevokeLifecycleSubscriptionsOnUiThread(); } catch (...) {}
    try { RestoreDefaultElements(); } catch (...) {}
    try { RemoveActiveClockElement(); } catch (...) {}
    try { ResetClockElementReferences(); } catch (...) {}
    g_sharedD2D1Factory = nullptr;
    g_sharedDWriteFactory = nullptr;
    g_lockRootGrid = nullptr;
    g_isTreeAttached.store(false);
    g_missingRootScanCount = 0;
    g_loggedMissingRoot = false;
    g_loggedWindowNotReady = false;
    g_timeCache.Invalidate();
    g_lastUiTick = 0;
    g_lastFullScan = 0;
    g_lastTickWallSec = kInvalidWallSecond;
    Wh_Log(L"UI teardown complete.");
}

BOOL CALLBACK FindCoreWindowProc(HWND hWnd, LPARAM lParam) {
    DWORD processId = 0;
    GetWindowThreadProcessId(hWnd, &processId);
    if (processId != GetCurrentProcessId()) {
        return TRUE;
    }

    if (!IsWindowVisible(hWnd)) {
        return TRUE;
    }

    WCHAR className[128];
    if (GetClassNameW(hWnd, className, ARRAYSIZE(className)) > 0 &&
        _wcsicmp(className, L"Windows.UI.Core.CoreWindow") == 0) {
        *reinterpret_cast<HWND*>(lParam) = hWnd;
        return FALSE;
    }
    return TRUE;
}

HWND FindCoreWindow() {
    HWND found = nullptr;
    EnumWindows(FindCoreWindowProc, reinterpret_cast<LPARAM>(&found));
    return found;
}

struct DiagWindowEnumCtx {
    DWORD pid;
    std::wstring summary;
    int count = 0;
};

BOOL CALLBACK LogProcessWindowsEnumProc(HWND hWnd, LPARAM lParam) {
    auto* c = reinterpret_cast<DiagWindowEnumCtx*>(lParam);
    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    if (pid != c->pid) {
        return TRUE;
    }
    if (c->count < 8) {
        WCHAR cls[128] = {};
        GetClassNameW(hWnd, cls, ARRAYSIZE(cls));
        if (!c->summary.empty()) {
            c->summary += L", ";
        }
        c->summary += cls[0] ? cls : L"<unknown>";
        c->summary += IsWindowVisible(hWnd) ? L"(vis=1)" : L"(vis=0)";
    }
    ++c->count;
    return TRUE;
}

// One-shot diagnostic helper called ONLY if Phase 1 fails to find a visible
// CoreWindow for ~5 seconds. Never runs on normal systems.
void LogProcessWindowsDiagnostic() {
    DiagWindowEnumCtx ctx{ GetCurrentProcessId(), L"", 0 };
    EnumWindows(LogProcessWindowsEnumProc, reinterpret_cast<LPARAM>(&ctx));
    Wh_Log(L"Diagnostic: No visible CoreWindow found after 5s (total windows=%d): [%s]",
           ctx.count,
           ctx.summary.empty() ? L"none" : ctx.summary.c_str());
}

// Milliseconds until just after the next wall-clock second boundary.
DWORD MsUntilNextSecond() {
    SYSTEMTIME st;
    GetLocalTime(&st);
    DWORD ms = (st.wMilliseconds < 1000) ? st.wMilliseconds : 999;
    return 1000 - ms + 5;
}

// Milliseconds until just after the next wall-clock minute boundary.
DWORD MsUntilNextMinute() {
    SYSTEMTIME st;
    GetLocalTime(&st);
    DWORD sec = (st.wSecond < 60) ? st.wSecond : 59;
    DWORD ms = (st.wMilliseconds < 1000) ? st.wMilliseconds : 999;
    return (60 - sec) * 1000 - ms + 10;
}

DWORD WINAPI WorkerThreadProc(LPVOID) {
    HANDLE stopEvt = g_stopEvent;
    HANDLE wakeEvt = g_wakeEvent;
    HANDLE nudgeEvt = g_nudgeEvent;
    HANDLE sleepHandles[2] = { stopEvt, wakeEvt };
    HANDLE tickHandles[2] = { stopEvt, nudgeEvt };
    int phase1MissCount = 0;
    bool loggedPhase1Diag = false;

    while (WaitForSingleObject(stopEvt, 0) == WAIT_TIMEOUT) {
        // Sleep indefinitely while the system is suspended, display is off,
        // PLM has suspended LockApp, or CoreWindow is hidden.
        if (!IsActiveForUi()) {
            DWORD waitRes = WaitForMultipleObjects(2, sleepHandles, FALSE, INFINITE);
            if (waitRes == WAIT_OBJECT_0 || waitRes == WAIT_FAILED) {
                break;
            }
            // Re-sync wake event if state flipped back before we woke so we never busy-loop.
            if (!IsActiveForUi()) {
                UpdateWorkerWakeEvent();
            }
            continue;
        }

        // Phase 1: Wait for LockApp's CoreWindow and install the UI thread hook.
        if (!g_getMessageHook.load()) {
            HWND window = FindCoreWindow();
            if (window && IsWindowVisible(window)) {
                phase1MissCount = 0;
                loggedPhase1Diag = false;
                DWORD threadId = GetWindowThreadProcessId(window, nullptr);
                if (threadId != 0) {
                    HHOOK hook = SetWindowsHookExW(WH_GETMESSAGE, GetMessageHookProc, nullptr, threadId);
                    if (hook) {
                        g_coreWindow = window;
                        g_getMessageHook = hook;
                        Wh_Log(L"Installed WH_GETMESSAGE hook on UI thread %u (hwnd=%p).",
                               threadId, window);
                        continue;
                    }
                    Wh_Log(L"SetWindowsHookEx(WH_GETMESSAGE) failed: %u", GetLastError());
                }
            } else {
                ++phase1MissCount;
                if (phase1MissCount == 20 && !loggedPhase1Diag) {
                    loggedPhase1Diag = true;
                    LogProcessWindowsDiagnostic();
                }
            }

            if (WaitForSingleObject(stopEvt, 250) != WAIT_TIMEOUT) {
                break;
            }
            continue;
        }

        // Phase 2: Wake the UI thread on the appropriate cadence once outside grace periods.
        ULONGLONG now = GetTickCount64();
        if (IsInGracePeriod(now)) {
            if (WaitForSingleObject(stopEvt, 250) != WAIT_TIMEOUT) {
                break;
            }
            continue;
        }

        HWND window = g_coreWindow.load();
        if (!window || !IsWindow(window)) {
            Wh_Log(L"The lock screen window disappeared; detaching hook and waiting for recreation.");
            HHOOK deadHook = g_getMessageHook.exchange(nullptr);
            if (deadHook) {
                UnhookWindowsHookEx(deadHook);
            }
            g_coreWindow = nullptr;
            g_isTreeAttached.store(false);
            // Reset visibility/suspend state so Phase 1 can discover a newly created CoreWindow.
            g_isCoreWindowVisible.store(true);
            g_isAppSuspended.store(false);
            UpdateWorkerWakeEvent();
            if (WaitForSingleObject(stopEvt, 250) != WAIT_TIMEOUT) {
                break;
            }
            continue;
        }

        if (IsWindowVisible(window)) {
            PostMessageW(window, WM_NULL, 0, 0);
        }

        // Adaptive sleep cadence:
        // - 250ms while attaching or handling pending settings/wake refresh
        // - exact next second boundary when seconds or 1s animations are active
        // - min(next minute boundary, 3000ms) otherwise (cuts idle wakeups ~3x while
        //   still hitting :00 minute transitions on time and keeping 3s tree health scans)
        DWORD waitMs = 1000;
        if (g_settingsDirty.load() || g_wakeRefreshPending.load() || !g_isTreeAttached.load()) {
            waitMs = 250;
        } else if (g_needPerSecondTicks.load()) {
            waitMs = MsUntilNextSecond();
        } else {
            waitMs = std::min<DWORD>(MsUntilNextMinute(), 3000u);
        }

        DWORD waitRes = WaitForMultipleObjects(2, tickHandles, FALSE, waitMs);
        if (waitRes == WAIT_OBJECT_0 || waitRes == WAIT_FAILED) {
            break;
        }
    }

    return 0;
}

// ---------------------------------------------------------------------------
// Windhawk lifecycle
// ---------------------------------------------------------------------------

void UnregisterPowerNotifications() {
    if (g_hDisplayNotify) {
        PowerSettingUnregisterNotification(g_hDisplayNotify);
        g_hDisplayNotify = nullptr;
    }
    if (g_hSuspendResumeNotify) {
        UnregisterSuspendResumeNotification(g_hSuspendResumeNotify);
        g_hSuspendResumeNotify = nullptr;
    }
}

void CloseSyncEvents() {
    {
        std::lock_guard<std::mutex> lock(g_wakeEventMutex);
        if (g_wakeEvent) {
            CloseHandle(g_wakeEvent);
            g_wakeEvent = nullptr;
        }
        if (g_nudgeEvent) {
            CloseHandle(g_nudgeEvent);
            g_nudgeEvent = nullptr;
        }
    }
    {
        std::lock_guard<std::mutex> lock(g_runOnUiThreadMutex);
        bool taskStillRunning =
            (g_uiTaskState.load(std::memory_order_acquire) == kUiTaskRunning) ||
            (g_activeCallWndHooks.load(std::memory_order_acquire) > 0);
        HANDLE doneEvt = g_uiTaskDoneEvent.exchange(nullptr, std::memory_order_acq_rel);
        if (doneEvt && !taskStillRunning) {
            CloseHandle(doneEvt);
        }
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
}

BOOL Wh_ModInit() {
    Wh_Log(L"Lock Screen Clock Styler initializing (Wh_ModInit)...");

    g_uninitializing.store(false);
    g_activeUiTicks.store(0);
    g_activeCallWndHooks.store(0);
    g_uiTaskState.store(kUiTaskCancelled, std::memory_order_release);

    LoadSettings();

    g_runOnUiThreadMessage =
        RegisterWindowMessageW(L"Windhawk_LockScreenClockStyler_RunOnUiThread_v1");
    if (!g_runOnUiThreadMessage) {
        Wh_Log(L"RegisterWindowMessageW failed: %u", GetLastError());
        return FALSE;
    }

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_wakeEvent = CreateEventW(nullptr, TRUE, TRUE, nullptr);
    g_nudgeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    HANDLE uiDoneEvt = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_uiTaskDoneEvent.store(uiDoneEvt, std::memory_order_release);
    if (!g_stopEvent || !g_wakeEvent || !g_nudgeEvent || !uiDoneEvt) {
        Wh_Log(L"CreateEventW failed: %u", GetLastError());
        CloseSyncEvents();
        return FALSE;
    }

    g_coreWindow = nullptr;
    g_getMessageHook = nullptr;
    g_settingsDirty = false;
    g_wakeRefreshPending = false;
    g_isTreeAttached = false;
    g_missingRootScanCount = 0;
    g_loggedMissingRoot = false;
    g_loggedWindowNotReady = false;
    g_rebuildFailCount = 0;
    g_nextRebuildRetryMs = 0;
    g_isDisplayOn = true;
    g_isSystemAwake = true;
    g_isAppSuspended = false;
    g_isCoreWindowVisible = true;
    g_appLifecycleSubscribed = false;
    g_suspendingTokenValue = 0;
    g_resumingTokenValue = 0;
    g_visibilityChangedTokenValue = 0;
    g_initTimeMs = GetTickCount64();
    g_resumeTimeMs = 0;
    g_lastUiTick = 0;
    g_lastFullScan = 0;
    g_lastTickWallSec = kInvalidWallSecond;

    // Register for console display state (on/off) notifications
    DEVICE_NOTIFY_SUBSCRIBE_PARAMETERS displayParams = {DisplaySettingCallback, nullptr};
    DWORD dispRes = PowerSettingRegisterNotification(
        &GUID_CONSOLE_DISPLAY_STATE_LOCAL,
        DEVICE_NOTIFY_CALLBACK,
        reinterpret_cast<HANDLE>(&displayParams),
        &g_hDisplayNotify);
    if (dispRes != ERROR_SUCCESS) {
        Wh_Log(L"PowerSettingRegisterNotification failed: %u", dispRes);
        g_hDisplayNotify = nullptr;
    }

    // Register for system suspend / resume notifications
    DEVICE_NOTIFY_SUBSCRIBE_PARAMETERS suspendParams = {SuspendResumeCallback, nullptr};
    g_hSuspendResumeNotify = RegisterSuspendResumeNotification(
        reinterpret_cast<HANDLE>(&suspendParams),
        DEVICE_NOTIFY_CALLBACK);
    if (!g_hSuspendResumeNotify) {
        Wh_Log(L"RegisterSuspendResumeNotification failed: %u", GetLastError());
        g_hSuspendResumeNotify = nullptr;
    }

    UpdateWorkerWakeEvent();

    g_workerThread = CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, nullptr);
    if (!g_workerThread) {
        Wh_Log(L"CreateThread failed: %u", GetLastError());
        UnregisterPowerNotifications();
        CloseSyncEvents();
        return FALSE;
    }

    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L"Lock Screen Clock Styler uninitializing (Wh_ModUninit)...");

    g_uninitializing.store(true);
    UnregisterPowerNotifications();

    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }
    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }

    HWND window = g_coreWindow.load();
    HHOOK hook = g_getMessageHook.load();
    bool toreDownOnUi = false;
    if (window && hook) {
        // Wait synchronously until TeardownOnUiThread actually completes on the
        // UI thread. Only stop retrying if the CoreWindow (and its UI thread) is
        // gone, so the DLL can never unload while mod code or injected callbacks
        // remain live.
        while (IsWindow(window)) {
            auto res = RunOnUiThread(window, TeardownOnUiThread, nullptr, INFINITE);
            if (res == UiDispatchResult::Succeeded) {
                toreDownOnUi = true;
                break;
            }
            if (!IsWindow(window)) {
                break;
            }
            // UI thread was mid-tick (Reentrant) or briefly busy; yield and retry.
            Sleep(50);
        }
        if (!toreDownOnUi) {
            Wh_Log(L"CoreWindow closed before UI teardown could run; falling back to dead-window cleanup.");
        }
    }

    if (!toreDownOnUi) {
        HHOOK remainingHook = g_getMessageHook.exchange(nullptr);
        if (remainingHook) {
            UnhookWindowsHookEx(remainingHook);
        }
        RevokeLifecycleSubscriptionsFallback();
        // XAML objects are intentionally left alone here. The CoreWindow and its
        // UI thread are already gone, and releasing UI-thread XAML objects from
        // this thread would be unsafe.
    }

    // Drain any hook callback that is unwinding before returning so the DLL
    // image is never unmapped while a callback frame is still on the stack.
    while (g_activeUiTicks.load(std::memory_order_acquire) > 0 ||
           g_activeCallWndHooks.load(std::memory_order_acquire) > 0) {
        Sleep(10);
    }

    g_coreWindow = nullptr;
    CloseSyncEvents();

    Wh_Log(L"Lock Screen Clock Styler uninitialized.");
}

void Wh_ModSettingsChanged() {
    if (g_uninitializing.load()) {
        return;
    }
    Wh_Log(L"Mod settings changed (Wh_ModSettingsChanged)...");

    g_rebuildFailCount.store(0);
    g_nextRebuildRetryMs.store(0);

    HWND window = g_coreWindow.load();
    HHOOK hook = g_getMessageHook.load();
    if (hook && IsActiveForUi() && !IsInGracePeriod(GetTickCount64()) &&
        window && IsWindow(window) &&
        RunOnUiThread(window, RebuildOnUiThread, nullptr, 1000) == UiDispatchResult::Succeeded) {
        return;
    }

    // Defer to the UI thread when not attached yet, suspended, or timed out.
    Wh_Log(L"Deferring settings change to the UI thread.");
    g_settingsDirty.store(true);
    NudgeWorkerThread();
}
