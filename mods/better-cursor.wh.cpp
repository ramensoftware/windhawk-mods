// ==WindhawkMod==
// @id              better-cursor
// @name            Better Cursor
// @description     A refractive glass cursor for screen sharing and recording. Shake to enlarge it, scroll to stretch it, and keep the effects visible to viewers.
// @description:pl-PL Szklany kursor z powiększaniem po potrząśnięciu, rozmyciem ruchu i trybem nagrywania ekranu.
// @version         1.7.7
// @author          RoccoZero
// @github          https://github.com/RoccoZero
// @include         windhawk-mod-uiaccess.exe
// @include         windhawk-mod.exe
// @include         windhawk.exe
// @compilerOptions -ld3d11 -ldxgi -ldcomp -ld3dcompiler_47 -ldwmapi -lshcore -lshell32 -lgdi32 -luuid -lruntimeobject -lole32 -loleaut32 -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Better Cursor

![Glass over text and code, with shake to find](https://raw.githubusercontent.com/RoccoZero/Windhawk/main/docs/better-cursor/better-cursor-demo.gif)

Better Cursor builds on
[Refractive Glass Cursor](https://windhawk.net/mods/refractive-glass-cursor)
for presentations. The original keeps the glass out of recordings.
Share your entire display with Better Cursor so viewers can follow the
glass as it bends text, grows when you shake the mouse and stretches as
you scroll.

Shake the mouse back and forth to enlarge the glass to 4x by default.
Keep shaking to grow it further. In Lens mode only the lens grows.
Under **Shake to Find Cursor**, choose a **Shake animation** for both
growth and return.

* **Spring** bounces gently. **Magnetic** pulls straight to the target size.
* **Elastic In Out** winds up, springs past the target and settles in both directions.
* **Glide** (default) eases in and out. **Pulse** changes size in two beats.
* **Jelly** stretches and squashes. **Twist** pivots around the click point.
* **Droplets** releases five glass beads that merge back into the cursor.
* **Ripple** sends two glass rings outward and draws them back in.

Disable standalone Shake to Find Cursor and other cursor overlays first.
If rendering stalls, the normal cursor returns until frames resume.

## Recording and screen sharing

**Screen sharing mode** keeps the glass visible to other capture apps. With
**Live refraction while sharing** on, Windows Graphics Capture supplies the
original shader with the desktop image and excludes the overlay only from the
mod's own session. This requires an updated Windows 11 build with per-session
window exclusion. Windows may show a capture indicator.

Turn off **Live refraction while sharing** for translucent glass without desktop
capture. This is also the fallback if per-session exclusion is unavailable.
Sharing a single window can omit the overlay.

**Hide duplicate pointer** is on by default in screen sharing mode to
prevent a second arrow in recordings. Turn it off if your recorder already
hides the pointer or you use a custom cursor theme.

While the glass is visible, this option makes standard Windows cursors
transparent in every app. When the glass gives way to the normal pointer,
Windows reloads the saved cursor scheme. This can undo changes made by
cursor theme mods such as Mouse Cursor Themes. If a crash leaves the pointer
invisible, restart Better Cursor or reapply the pointer scheme in Windows
Mouse Properties.

Turn off screen sharing mode for live refraction through Desktop Duplication.
This excludes the glass from recordings.

## Appearance

* **Any size** from 16 to 400 px, applied as soon as the settings are saved.
* **Four styles**: an arrow, a classic arrow with a tail, a drop, and a lens
  around the normal cursor.
* Refraction, color dispersion, frosting, tint, highlights and shadow.
* The arrow, hand, text, resize and other cursors flow into each other.
* The glass follows the editor's hide-while-typing behavior and filters brief pointer flashes.
* The glass stretches when it moves and gives way when you click.
* Middle-click autoscroll uses a glass capsule in apps with centered scroll cursors.
* The glass stretches in the scroll direction and springs back when you stop.
* **Motion blur** leaves an adjustable glass trail behind the cursor.

## Requirements

Windows 10 version 2004 or newer, and a graphics card with DirectX 11.

## When the normal cursor is shown

The mod gives the normal cursor back on purpose in these cases, so that the
pointer never disappears:

* over system windows such as Start only if the Windhawk UIAccess host is unavailable,
* when an app uses a cursor of its own, such as a brush in a paint program,
* in full-screen games and apps (this can be turned off),
* on the lock screen and in UAC prompts.

## Good to know

* The glass is drawn by the desktop compositor rather than by the hardware
  cursor layer, so it's about 1-2 frames behind a fast mouse. The **Lens** style
  keeps the normal cursor on top, for aiming without a delay.
* Screen sharing mode leaves Desktop Duplication available to other apps.
* Don't use it together with other mods which hide or draw the cursor.

## Credits

* [RoccoZero](https://github.com/RoccoZero) maintains [Better Cursor](https://github.com/RoccoZero/Windhawk).
* [janu832](https://github.com/janu832) created
  [Refractive Glass Cursor](https://windhawk.net/mods/refractive-glass-cursor), the basis for the renderer (MIT).
* [Darius Varnelis](https://github.com/Darius-Varnelis) created
  [Shake to Find Cursor](https://windhawk.net/mods/shake-to-find-cursor), which inspired the gesture and settings.
* [sidlikesgrapess](https://github.com/sidlikesgrapess) created
  [Pointer Afterimage Motion Blur](https://github.com/sidlikesgrapess/CursorMotionBlur), the basis for the trail (Unlicense).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- screenSharing: true
  $name: Screen sharing mode
  $name:pl-PL: Tryb udostępniania ekranu
  $description: Include the glass in full-display recordings. Turn off to use Desktop Duplication and exclude the cursor overlay from recordings.
  $description:pl-PL: Pokazuje szkło na nagraniach całego ekranu. Wyłącz, aby używać Desktop Duplication i ukryć nakładkę na nagraniach.
- liveSharingGlass: true
  $name: Live refraction while sharing
  $name:pl-PL: Refrakcja podczas udostępniania
  $description: In screen sharing mode, use Windows Graphics Capture for real refraction on supported Windows 11 builds. Turn off for translucent glass without desktop capture.
  $description:pl-PL: W trybie udostępniania używa Windows Graphics Capture do refrakcji w obsługiwanych wersjach Windows 11. Wyłącz, aby uzyskać szkło bez przechwytywania pulpitu.
  #! $showIf: {screenSharing: true}
- hideDuplicatePointer: true
  $name: Hide duplicate pointer in screen sharing mode
  $name:pl-PL: Ukryj drugi wskaźnik podczas udostępniania ekranu
  $description: On by default. Hides standard cursors in all apps and can reset other mods' cursor themes. Turn off if your recorder hides the pointer. If the pointer disappears after a crash, restart the mod or reapply the Windows cursor scheme.
  $description:pl-PL: Domyślnie włączone. Wyłącz, jeśli program nagrywający ukrywa wskaźnik. Ukrywa standardowe kursory we wszystkich aplikacjach i może wyłączyć motywy kursorów z innych modów. Jeśli po awarii wskaźnik zniknie, uruchom mod ponownie lub przywróć schemat wskaźników w systemie Windows.
  #! $showIf: {screenSharing: true}
- size: 56
  $name: Size (px)
  $name:pl-PL: Rozmiar (px)
  $description: The height of the cursor, or the scale of the glass in the Drop and Lens styles. 16-400. 120-200 looks good for the lens.
  $description:pl-PL: Wysokość kursora, a w stylach Kropla i Soczewka skala szkła. Zakres 16-400. Dla soczewki dobrze wygląda 120-200.
  #! $min: 16
  #! $max: 400
  #! $format: slider
- scaleWithDpi: true
  $name: Scale with the monitor's DPI
  $name:pl-PL: Skaluj z DPI monitora
  $description: With 150% scaling, the cursor is 1.5 times larger in pixels, which is the same size to the eye.
  $description:pl-PL: Przy skalowaniu 150% kursor będzie 1,5 raza większy w pikselach, czyli tak samo duży dla oka.
- style: arrow
  $name: Style
  $name:pl-PL: Styl
  $options:
  - arrow: Arrow
  - classic: Classic arrow with a tail
  - drop: Drop (like on iPadOS)
  - lens: Lens around the normal cursor
  $options:pl-PL:
  - arrow: Strzałka
  - classic: Klasyczna strzałka z ogonkiem
  - drop: Kropla (jak w iPadOS)
  - lens: Soczewka wokół zwykłego kursora
- refraction: 100
  $name: Refraction (%)
  $name:pl-PL: Refrakcja (%)
  $description: How much the edges of the glass bend the background. 0-300.
  $description:pl-PL: Jak mocno krawędzie szkła wyginają tło. Zakres 0-300.
  #! $min: 0
  #! $max: 300
  #! $format: slider
- magnification: 112
  $name: Magnification (%)
  $name:pl-PL: Powiększenie (%)
  $description: Magnifies the background seen through the glass. 100-300, 100 is none.
  $description:pl-PL: Powiększenie tła widocznego przez szkło. 100 = brak, zakres 100-300.
  #! $min: 100
  #! $max: 300
  #! $format: slider
- blur: 8
  $name: Frosting (%)
  $name:pl-PL: Rozmycie (%)
  $description: 0 is clear glass, 100 is very frosted.
  $description:pl-PL: 0 = przezroczyste szkło, 100 = mocno matowe.
  #! $min: 0
  #! $max: 100
  #! $format: slider
- dispersion: 25
  $name: Color dispersion (%)
  $name:pl-PL: Rozszczepienie barw (%)
  $description: Rainbow fringes along the edges. 0-200.
  $description:pl-PL: Tęczowe obwódki na krawędziach. Zakres 0-200.
  #! $min: 0
  #! $max: 200
  #! $format: slider
- highlight: 100
  $name: Highlights (%)
  $name:pl-PL: Połysk (%)
  $description: How bright the reflections on the edge are. 0-200.
  $description:pl-PL: Jasność odblasków na krawędzi. Zakres 0-200.
  #! $min: 0
  #! $max: 200
  #! $format: slider
- contrast: 60
  $name: Automatic contrast (%)
  $name:pl-PL: Automatyczny kontrast (%)
  $description: Darkens the glass on a bright background and brightens it on a dark one, to keep the cursor visible. 0-100.
  $description:pl-PL: Przyciemnia szkło na jasnym tle i rozjaśnia na ciemnym, żeby kursor był zawsze widoczny.
  #! $min: 0
  #! $max: 100
  #! $format: slider
- tintColor: "#FFFFFF"
  $name: Tint color
  $name:pl-PL: Kolor odcienia
  $description: "In the #RRGGBB format."
  $description:pl-PL: "Kolor w formacie #RRGGBB."
  #! $format: colorRgb
- tintOpacity: 6
  $name: Tint strength (%)
  $name:pl-PL: Siła odcienia (%)
  $description: 0-100.
  $description:pl-PL: Zakres 0-100.
  #! $min: 0
  #! $max: 100
  #! $format: slider
- shadow: 40
  $name: Shadow (%)
  $name:pl-PL: Cień (%)
  $description: 0-100.
  $description:pl-PL: Zakres 0-100.
  #! $min: 0
  #! $max: 100
  #! $format: slider
- wobble: 100
  $name: Fluidity (%)
  $name:pl-PL: Płynność (%)
  $description: How much the glass stretches and wobbles when it moves. 0-200, 0 turns it off.
  $description:pl-PL: Jak mocno szkło rozciąga się i faluje przy ruchu. 0 wyłącza, zakres 0-200.
  #! $min: 0
  #! $max: 200
  #! $format: slider
- clickEffect: true
  $name: React to clicks
  $name:pl-PL: Ugięcie przy kliknięciu
- scrollEffect: true
  $name: Animate scrolling
  $name:pl-PL: Animacja przewijania
  $description: Stretch the cursor in the direction of vertical or horizontal scrolling.
  $description:pl-PL: Rozciąga kursor w kierunku przewijania w pionie lub w poziomie.
- motionBlur:
    - enabled: true
      $name: Show a glass trail behind the cursor
      $name:pl-PL: Pokazuj szklaną smugę za kursorem
    - trailOpacity: 60
      $name: Trail opacity (%)
      $name:pl-PL: Krycie smugi (%)
      $description: How solid the streak is right behind the cursor. 1-100.
      $description:pl-PL: Jak wyraźna jest smuga tuż za kursorem. Zakres 1-100.
      #! $min: 1
      #! $max: 100
      #! $format: slider
      #! $showIf: {enabled: true}
    - trailMs: 40
      $name: Trail duration (ms)
      $name:pl-PL: Czas trwania smugi (ms)
      $description: How far back in time the streak reaches. 10-150.
      $description:pl-PL: Jak daleko wstecz sięga smuga. Zakres 10-150.
      #! $min: 10
      #! $max: 150
      #! $format: slider
      #! $showIf: {enabled: true}
    - drawSpeed: 12
      $name: Minimum trail speed (cm/s)
      $name:pl-PL: Minimalna prędkość (cm/s)
      $description: Slower movement leaves no streak. 0-50, 0 is always.
      $description:pl-PL: Wolniejszy ruch nie zostawia smugi. Zakres 0-50, 0 = zawsze.
      #! $min: 0
      #! $max: 50
      #! $format: slider
      #! $showIf: {enabled: true}
    - hideWhenFast: true
      $name: Fade the cursor at high speed
      $name:pl-PL: Rozpuść kursor przy bardzo szybkim ruchu
      $description: The sharp cursor fades and mostly the streak is seen. Doesn't apply to the lens.
      $description:pl-PL: Ostry kursor blednie i widać głównie smugę. Nie dotyczy soczewki.
      #! $showIf: {enabled: true}
    - hideSpeed: 60
      $name: Fade above this speed (cm/s)
      $name:pl-PL: Próg rozpuszczania (cm/s)
      $description: 20-300.
      $description:pl-PL: Zakres 20-300.
      #! $min: 20
      #! $max: 300
      #! $format: slider
      #! $showIf: {enabled: true, hideWhenFast: true}
  $name: Motion Blur
  $name:pl-PL: Rozmycie w ruchu
- shakeToFind:
    - enabled: true
      $name: Enlarge the cursor when you shake the mouse
      $name:pl-PL: Powiększ kursor po potrząśnięciu myszą
    - animation: glide
      $name: Shake animation
      $name:pl-PL: Animacja potrząśnięcia
      $description: Choose how the cursor grows and returns. Adjust both durations below.
      $description:pl-PL: Wybierz sposób powiększania i zmniejszania kursora. Poniżej możesz ustawić czas obu animacji.
      $options:
        - spring: Spring
        - magnetic: Magnetic
        - glide: Glide
        - jelly: Jelly
        - twist: Twist
        - pulse: Pulse
        - droplets: Droplets
        - ripple: Ripple
        - elastic: Elastic In Out
      $options:pl-PL:
        - spring: Sprężyna
        - magnetic: Magnes
        - glide: Płynna zmiana
        - jelly: Galaretka
        - twist: Obrót
        - pulse: Pulsowanie
        - droplets: Krople
        - ripple: Kręgi na wodzie
        - elastic: Sprężyste powiększanie i powrót
      #! $showIf: {enabled: true}
    - scalePercent: 400
      $name: Enlarged size (%)
      $name:pl-PL: Rozmiar po powiększeniu (%)
      $description: 400 means four times the normal size. Range 100–1000.
      $description:pl-PL: 400 oznacza czterokrotne powiększenie. Zakres 100–1000.
      #! $min: 100
      #! $max: 1000
      #! $format: slider
      #! $showIf: {enabled: true}
    - keepGrowing: 50
      $name: Keep growing while shaking (%)
      $name:pl-PL: Dalsze powiększanie podczas potrząsania (%)
      $description: Extra growth in the first second. Each further step takes twice as long. Set to 0 to stop at the enlarged size. Range 0–500.
      $description:pl-PL: Dodatkowe powiększenie w pierwszej sekundzie. Każdy kolejny etap trwa dwa razy dłużej. Ustaw 0, aby wyłączyć dalsze powiększanie. Zakres 0–500.
      #! $min: 0
      #! $max: 500
      #! $format: slider
      #! $showIf: {enabled: true}
    - sizeLimit: 0
      $name: Maximum enlarged size (px)
      $name:pl-PL: Maksymalny rozmiar po powiększeniu (px)
      $description: 0 uses the full 640 px limit. The cursor never shrinks below its normal size. Range 0–640.
      $description:pl-PL: Wartość 0 oznacza pełny limit 640 px. Kursor nigdy nie będzie mniejszy niż zwykle. Zakres 0–640.
      #! $min: 0
      #! $max: 640
      #! $format: slider
      #! $showIf: {enabled: true}
    - shakeDistance: 800
      $name: Shake distance (px)
      $name:pl-PL: Długość ruchu kursora (px)
      $description: Minimum distance travelled within the time window. Lower values make the gesture easier. Range 10–20000.
      $description:pl-PL: Minimalna długość drogi przebytej przez kursor w określonym czasie. Niższe wartości ułatwiają wykonanie gestu. Zakres 10–20000.
      #! $min: 10
      #! $max: 20000
      #! $format: slider
      #! $showIf: {enabled: true}
    - shakeRatio: 350
      $name: Back-and-forth ratio (%)
      $name:pl-PL: Współczynnik ruchu tam i z powrotem (%)
      $description: Distance travelled relative to the diagonal of the movement area. A straight swipe is 100%. Range 150–2000.
      $description:pl-PL: Stosunek długości drogi kursora do przekątnej obszaru ruchu. Ruch po linii prostej w jedną stronę to 100%. Zakres 150–2000.
      #! $min: 150
      #! $max: 2000
      #! $format: slider
      #! $showIf: {enabled: true}
    - shakeWindow: 1000
      $name: Shake detection window (ms)
      $name:pl-PL: Czas na wykrycie potrząśnięcia (ms)
      $description: Range 100–5000.
      $description:pl-PL: Zakres 100–5000.
      #! $min: 100
      #! $max: 5000
      #! $format: slider
      #! $showIf: {enabled: true}
    - holdTime: 500
      $name: Hold time after shaking (ms)
      $name:pl-PL: Czas utrzymania powiększenia (ms)
      $description: Range 0–10000.
      $description:pl-PL: Zakres 0–10000.
      #! $min: 0
      #! $max: 10000
      #! $format: slider
      #! $showIf: {enabled: true}
    - growDuration: 150
      $name: Growth duration (ms)
      $name:pl-PL: Czas powiększania (ms)
      $description: How long the cursor takes to reach the enlarged size. Set to 0 for instant growth.
      $description:pl-PL: Czas powiększania kursora. Ustaw 0, aby powiększyć go natychmiast.
      #! $min: 0
      #! $max: 5000
      #! $format: slider
      #! $showIf: {enabled: true}
    - shrinkDuration: 250
      $name: Return duration (ms)
      $name:pl-PL: Czas zmniejszania (ms)
      $description: How long the cursor takes to settle back to normal. Set to 0 for an instant return.
      $description:pl-PL: Czas powrotu kursora do zwykłego rozmiaru. Ustaw 0, aby przywrócić go natychmiast.
      #! $min: 0
      #! $max: 5000
      #! $format: slider
      #! $showIf: {enabled: true}
  $name: Shake to Find Cursor
  $name:pl-PL: Znajdź kursor przez potrząśnięcie myszą
- pauseInFullscreen: true
  $name: Pause in full screen
  $name:pl-PL: Wyłącz w pełnym ekranie
  $description: Shows the normal cursor in games and full-screen apps, and frees the GPU.
  $description:pl-PL: W grach i pełnoekranowych aplikacjach pokazuje zwykły kursor i zwalnia GPU.
*/
// ==/WindhawkModSettings==

/*
MIT License

Copyright (c) 2026 janu832
Copyright (c) 2026 RoccoZero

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

#include <windows.h>

#if __has_include(<windhawk_tool_mod.h>)
#include <windhawk_tool_mod.h>
#endif
#include <windhawk_utils.h>

#include <d3d11_1.h>
#include <d3dcompiler.h>
#include <dcomp.h>
#include <dwmapi.h>
#include <dxgi1_6.h>
#include <sddl.h>
#include <shellapi.h>
#include <shellscalingapi.h>
#include <windows.graphics.capture.interop.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Graphics.Capture.h>
#include <winrt/Windows.Graphics.DirectX.Direct3D11.h>
#include <winrt/Windows.UI.h>
#include <wrl/client.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <deque>
#include <memory>
#include <vector>

using Microsoft::WRL::ComPtr;

#ifndef WDA_EXCLUDEFROMCAPTURE
#define WDA_EXCLUDEFROMCAPTURE 0x00000011
#endif

////////////////////////////////////////////////////////////////////////////////
// Settings

enum class Style { Arrow, Classic, Drop, Lens };
enum class ShakeAnimation { Spring, Magnetic, Glide, Jelly, Twist, Pulse, Droplets, Ripple, Elastic };

struct Settings {
    bool screenSharing;
    bool liveSharingGlass;
    bool hideDuplicatePointer;
    float size;
    bool scaleWithDpi;
    Style style;
    float refraction;
    float magnification;
    float blur;
    float dispersion;
    float highlight;
    float contrast;
    float tint[3];
    float tintOpacity;
    float shadow;
    float wobble;
    bool clickEffect;
    bool scrollEffect;
    bool motionBlur;
    float trailOpacity;
    float trailSeconds;
    float drawSpeed;  // cm/s
    bool hideWhenFast;
    float hideSpeed;  // cm/s
    bool shakeToFind;
    ShakeAnimation shakeAnimation;
    float shakeScale, keepGrowing, sizeLimit, shakeRatio;
    int shakeDistance, shakeWindow, holdTime, growDuration, shrinkDuration;
    bool pauseInFullscreen;
};

static float GetPercent(PCWSTR name, int lo, int hi) {
    return std::clamp(Wh_GetIntSetting(name), lo, hi) / 100.0f;
}

static Settings LoadSettings() {
    Settings s{};
    s.hideDuplicatePointer = Wh_GetIntSetting(L"hideDuplicatePointer") != 0;
    s.screenSharing = Wh_GetIntSetting(L"screenSharing") != 0;
    s.liveSharingGlass = Wh_GetIntSetting(L"liveSharingGlass") != 0;
    s.size = (float)std::clamp(Wh_GetIntSetting(L"size"), 16, 400);
    s.scaleWithDpi = Wh_GetIntSetting(L"scaleWithDpi") != 0;

    auto style = WindhawkUtils::StringSetting::make(L"style");
    s.style = wcscmp(style, L"classic") == 0 ? Style::Classic
              : wcscmp(style, L"drop") == 0  ? Style::Drop
              : wcscmp(style, L"lens") == 0  ? Style::Lens
                                             : Style::Arrow;

    s.refraction = GetPercent(L"refraction", 0, 300);
    s.magnification = GetPercent(L"magnification", 100, 300);
    s.blur = GetPercent(L"blur", 0, 100);
    s.dispersion = GetPercent(L"dispersion", 0, 200);
    s.highlight = GetPercent(L"highlight", 0, 200);
    s.contrast = GetPercent(L"contrast", 0, 100);
    s.tintOpacity = GetPercent(L"tintOpacity", 0, 100);
    s.shadow = GetPercent(L"shadow", 0, 100);
    s.wobble = GetPercent(L"wobble", 0, 200);
    s.scrollEffect = Wh_GetIntSetting(L"scrollEffect") != 0;
    s.clickEffect = Wh_GetIntSetting(L"clickEffect") != 0;
    s.motionBlur = Wh_GetIntSetting(L"motionBlur.enabled") != 0;
    s.trailOpacity = GetPercent(L"motionBlur.trailOpacity", 1, 100);
    s.trailSeconds =
        std::clamp(Wh_GetIntSetting(L"motionBlur.trailMs"), 10, 150) / 1000.0f;
    s.drawSpeed = (float)std::clamp(Wh_GetIntSetting(L"motionBlur.drawSpeed"), 0, 50);
    s.hideWhenFast = Wh_GetIntSetting(L"motionBlur.hideWhenFast") != 0;
    s.hideSpeed = (float)std::clamp(Wh_GetIntSetting(L"motionBlur.hideSpeed"), 20, 300);
    s.shakeToFind = Wh_GetIntSetting(L"shakeToFind.enabled") != 0;
    auto animation = WindhawkUtils::StringSetting::make(L"shakeToFind.animation");
    s.shakeAnimation = wcscmp(animation, L"spring") == 0     ? ShakeAnimation::Spring
                       : wcscmp(animation, L"magnetic") == 0 ? ShakeAnimation::Magnetic
                       : wcscmp(animation, L"jelly") == 0    ? ShakeAnimation::Jelly
                       : wcscmp(animation, L"twist") == 0    ? ShakeAnimation::Twist
                       : wcscmp(animation, L"pulse") == 0    ? ShakeAnimation::Pulse
                       : wcscmp(animation, L"droplets") == 0 ? ShakeAnimation::Droplets
                       : wcscmp(animation, L"ripple") == 0   ? ShakeAnimation::Ripple
                       : wcscmp(animation, L"elastic") == 0  ? ShakeAnimation::Elastic
                                                             : ShakeAnimation::Glide;
    s.shakeScale = GetPercent(L"shakeToFind.scalePercent", 100, 1000);
    s.keepGrowing = GetPercent(L"shakeToFind.keepGrowing", 0, 500);
    s.sizeLimit = (float)std::clamp(Wh_GetIntSetting(L"shakeToFind.sizeLimit"), 0, 640);
    s.shakeDistance = std::clamp(Wh_GetIntSetting(L"shakeToFind.shakeDistance"), 10, 20000);
    s.shakeRatio = GetPercent(L"shakeToFind.shakeRatio", 150, 2000);
    s.shakeWindow = std::clamp(Wh_GetIntSetting(L"shakeToFind.shakeWindow"), 100, 5000);
    s.holdTime = std::clamp(Wh_GetIntSetting(L"shakeToFind.holdTime"), 0, 10000);
    s.growDuration = std::clamp(Wh_GetIntSetting(L"shakeToFind.growDuration"), 0, 5000);
    s.shrinkDuration = std::clamp(Wh_GetIntSetting(L"shakeToFind.shrinkDuration"), 0, 5000);
    s.pauseInFullscreen = Wh_GetIntSetting(L"pauseInFullscreen") != 0;

    auto color = WindhawkUtils::StringSetting::make(L"tintColor");
    PCWSTR hex = color.get();
    if (*hex == L'#') {
        hex++;
    }
    PWSTR end;
    unsigned long rgb = wcstoul(hex, &end, 16);
    if (wcslen(hex) != 6 || *end) {
        rgb = 0xFFFFFF;
    }
    s.tint[0] = ((rgb >> 16) & 0xFF) / 255.0f;
    s.tint[1] = ((rgb >> 8) & 0xFF) / 255.0f;
    s.tint[2] = (rgb & 0xFF) / 255.0f;
    return s;
}

////////////////////////////////////////////////////////////////////////////////
// Shapes
//
// Every shape is a signed distance field around the hotspot, in units of the
// cursor size. It is baked once into a texture which also holds the direction
// and strength of the glass bevel, so any size can be drawn from it, and two
// shapes can be blended into each other.

enum class Shape {
    Arrow,
    Classic,
    Drop,
    DropHand,
    Lens,
    Hand,
    IBeam,
    Cross,
    SizeNS,
    SizeWE,
    SizeNWSE,
    SizeNESW,
    SizeAll,
    AutoScroll,
    ScrollUp,
    ScrollDown,
    ScrollLeft,
    ScrollRight,
    No,
    Wait,
    AppStarting,
    Help,
    UpArrow,
    Count,
};

constexpr int kShapeTex = 288;        // Texture size.
constexpr float kExtent = 1.5f;       // The texture covers -1.5..1.5 units.
constexpr float kSdfRange = 0.5f;     // Distances are stored up to this one.
constexpr float kPi = 3.14159265f;

struct V2 {
    float x, y;
};
static V2 operator+(V2 a, V2 b) { return {a.x + b.x, a.y + b.y}; }
static V2 operator-(V2 a, V2 b) { return {a.x - b.x, a.y - b.y}; }
static V2 operator*(V2 a, float s) { return {a.x * s, a.y * s}; }
static float Dot(V2 a, V2 b) { return a.x * b.x + a.y * b.y; }
static float Len(V2 a) { return std::sqrt(Dot(a, a)); }
static V2 Rotate(V2 p, float a) {
    float c = std::cos(a), s = std::sin(a);
    return {c * p.x - s * p.y, s * p.x + c * p.y};
}

static float SmoothMin(float a, float b, float k) {
    float h = std::max(k - std::fabs(a - b), 0.0f) / k;
    return std::min(a, b) - h * h * k * 0.25f;
}

static float SdSegment(V2 p, V2 a, V2 b, float r) {
    V2 pa = p - a, ba = b - a;
    float h = std::clamp(Dot(pa, ba) / Dot(ba, ba), 0.0f, 1.0f);
    return Len(pa - ba * h) - r;
}

static float SdCircle(V2 p, V2 c, float r) {
    return Len(p - c) - r;
}

static float SdRing(V2 p, V2 c, float radius, float r) {
    return std::fabs(Len(p - c) - radius) - r;
}

// A polygon grown by `r`, which also rounds its corners.
static float SdPolygon(V2 p, const std::vector<V2>& v, float r) {
    float d = 1e9f;
    float sign = 1.0f;
    for (size_t i = 0, j = v.size() - 1; i < v.size(); j = i++) {
        V2 e = v[j] - v[i], w = p - v[i];
        V2 b = w - e * std::clamp(Dot(w, e) / Dot(e, e), 0.0f, 1.0f);
        d = std::min(d, Dot(b, b));
        bool c1 = p.y >= v[i].y, c2 = p.y < v[j].y, c3 = e.x * w.y > e.y * w.x;
        if ((c1 && c2 && c3) || (!c1 && !c2 && !c3)) {
            sign = -sign;
        }
    }
    return sign * std::sqrt(d) - r;
}

static float SdArrow(V2 p) {
    static const std::vector<V2> v = {
        {0.095f, 0.105f}, {0.79f, 0.41f}, {0.43f, 0.545f}, {0.275f, 0.895f}};
    return SdPolygon(p, v, 0.095f);
}

static float SdClassicArrow(V2 p) {
    static const std::vector<V2> v = {{0.055f, 0.12f}, {0.055f, 0.78f},
                                      {0.215f, 0.635f}, {0.33f, 0.90f},
                                      {0.425f, 0.86f},  {0.315f, 0.595f},
                                      {0.53f, 0.585f}};
    return SdPolygon(p, v, 0.055f);
}

// A double arrow along x.
static float SdDoubleArrow(V2 p) {
    p = {std::fabs(p.x), std::fabs(p.y)};
    static const std::vector<V2> head = {
        {0.50f, 0.0f}, {0.28f, 0.20f}, {0.28f, -0.20f}};
    float d = SdPolygon(p, head, 0.05f);
    return SmoothMin(d, SdSegment(p, {-0.3f, 0}, {0.3f, 0}, 0.075f), 0.06f);
}

static float SdHand(V2 p) {
    // The index fingertip is the hotspot.
    float index = SdSegment(p, {0.0f, 0.09f}, {0.0f, 0.66f}, 0.088f);
    float middle = SdSegment(p, {0.195f, 0.42f}, {0.19f, 0.70f}, 0.080f);
    float ring = SdSegment(p, {0.372f, 0.46f}, {0.36f, 0.72f}, 0.076f);
    float little = SdSegment(p, {0.535f, 0.53f}, {0.51f, 0.74f}, 0.070f);
    float thumb = SdSegment(p, {-0.215f, 0.56f}, {-0.01f, 0.82f}, 0.082f);
    static const std::vector<V2> palmShape = {
        {0.03f, 0.72f}, {0.47f, 0.72f}, {0.43f, 0.91f}, {0.11f, 0.91f}};
    float palm = SdPolygon(p, palmShape, 0.11f);
    float d = std::min({index, middle, ring, little});
    d = SmoothMin(d, thumb, 0.04f);
    return SmoothMin(d, palm, 0.05f);
}

static float SdHelp(V2 p) {
    float d = SdArrow(p);
    V2 c{0.86f, 0.80f};
    static const std::vector<V2> q = [] {
        std::vector<V2> v;
        for (int i = 0; i <= 10; i++) {
            float a = -kPi + i * (kPi * 1.35f / 10);
            v.push_back({0.13f * std::cos(a), 0.13f * std::sin(a)});
        }
        v.push_back({0.0f, 0.23f});
        return v;
    }();
    for (size_t i = 0; i + 1 < q.size(); i++) {
        d = std::min(d, SdSegment(p, c + q[i], c + q[i + 1], 0.052f));
    }
    return std::min(d, SdCircle(p, c + V2{0.0f, 0.40f}, 0.065f));
}

static float ShapeDistance(Shape shape, V2 p) {
    switch (shape) {
        case Shape::Arrow:
            return SdArrow(p);
        case Shape::Classic:
            return SdClassicArrow(p);
        case Shape::Drop:
            return SdCircle(p, {0, 0}, 0.36f);
        case Shape::DropHand:
            return SdCircle(p, {0, 0}, 0.48f);
        case Shape::Lens:
            return SdCircle(p, {0, 0}, 0.5f);
        case Shape::Hand:
            return SdHand(p);
        case Shape::IBeam: {
            V2 a{std::fabs(p.x), std::fabs(p.y)};
            float d = SdSegment(p, {0, -0.42f}, {0, 0.42f}, 0.06f);
            return SmoothMin(
                d, SdSegment(a, {0.0f, 0.44f}, {0.12f, 0.47f}, 0.05f), 0.08f);
        }
        case Shape::Cross:
            return SmoothMin(SdSegment(p, {-0.45f, 0}, {0.45f, 0}, 0.06f),
                             SdSegment(p, {0, -0.45f}, {0, 0.45f}, 0.06f),
                             0.08f);
        case Shape::SizeWE:
            return SdDoubleArrow(p);
        case Shape::SizeNS:
            return SdDoubleArrow({p.y, p.x});
        case Shape::SizeNWSE:
            return SdDoubleArrow(Rotate(p, -kPi / 4));
        case Shape::SizeNESW:
            return SdDoubleArrow(Rotate(p, kPi / 4));
        case Shape::SizeAll: {
            static const std::vector<V2> head = {
                {0.53f, 0.0f}, {0.38f, 0.12f}, {0.38f, -0.12f}};
            V2 q{std::fabs(p.x), std::fabs(p.y)};
            if (q.y > q.x) {
                std::swap(q.x, q.y);
            }
            return SmoothMin(SdPolygon(q, head, 0.045f),
                             SdSegment(q, {0, 0}, {0.4f, 0}, 0.058f), 0.05f);
        }
        case Shape::AutoScroll:
        case Shape::ScrollUp:
        case Shape::ScrollDown:
            return SdSegment(p, {0, -0.14f}, {0, 0.14f}, 0.50f);
        case Shape::ScrollLeft:
        case Shape::ScrollRight:
            return SdSegment(p, {-0.14f, 0}, {0.14f, 0}, 0.50f);
        case Shape::No:
            return SmoothMin(
                SdRing(p, {0, 0}, 0.36f, 0.08f),
                SdSegment(p, {-0.25f, -0.25f}, {0.25f, 0.25f}, 0.07f), 0.05f);
        case Shape::Wait:
            return SdRing(p, {0, 0}, 0.34f, 0.10f);
        case Shape::AppStarting:
            return std::min(SdArrow(p),
                            SdRing(p, {0.86f, 0.90f}, 0.17f, 0.065f));
        case Shape::Help:
            return SdHelp(p);
        case Shape::UpArrow: {
            static const std::vector<V2> head = {
                {0.0f, 0.08f}, {0.24f, 0.36f}, {-0.24f, 0.36f}};
            return SmoothMin(SdPolygon(p, head, 0.06f),
                             SdSegment(p, {0, 0.4f}, {0, 0.88f}, 0.085f),
                             0.06f);
        }
        default:
            return 1.0f;
    }
}

struct ShapeInfo {
    float bevel;       // Width of the curved edge.
    V2 center;         // Center of the magnification.
    V2 busyCenter;     // Center of the spinning ring.
    float busyRadius;  // 0 = no spinning ring.
};

static ShapeInfo GetShapeInfo(Shape shape) {
    switch (shape) {
        case Shape::Arrow:
        case Shape::Help:
            return {0.17f, {0.38f, 0.48f}, {0, 0}, 0};
        case Shape::AppStarting:
            return {0.17f, {0.38f, 0.48f}, {0.86f, 0.90f}, 0.17f};
        case Shape::Classic:
            return {0.14f, {0.22f, 0.45f}, {0, 0}, 0};
        case Shape::Hand:
            return {0.14f, {0.15f, 0.65f}, {0, 0}, 0};
        case Shape::Drop:
        case Shape::DropHand:
            return {0.22f, {0, 0}, {0, 0}, 0};
        case Shape::Lens:
            return {0.20f, {0, 0}, {0, 0}, 0};
        case Shape::Wait:
            return {0.10f, {0, 0}, {0, 0}, 0.34f};
        case Shape::UpArrow:
            return {0.12f, {0, 0.4f}, {0, 0}, 0};
        case Shape::IBeam:
        case Shape::Cross:
            return {0.07f, {0, 0}, {0, 0}, 0};
        default:
            return {0.10f, {0, 0}, {0, 0}, 0};
    }
}

struct ShapeTexel {
    int16_t distance;
    int16_t bevelX;
    int16_t bevelY;
    int16_t unused;
};

static std::vector<ShapeTexel> BakeShape(Shape shape) {
    constexpr int n = kShapeTex;
    const float texel = 2 * kExtent / n;
    const float bevel = GetShapeInfo(shape).bevel;

    std::vector<float> d(n * n);
    for (int y = 0; y < n; y++) {
        for (int x = 0; x < n; x++) {
            d[y * n + x] = ShapeDistance(
                shape,
                {(x + 0.5f) * texel - kExtent, (y + 0.5f) * texel - kExtent});
        }
    }

    // Outward direction of the edge, strongest at the rim and gone where the
    // glass is flat.
    std::vector<V2> field(n * n);
    for (int y = 0; y < n; y++) {
        for (int x = 0; x < n; x++) {
            int x0 = std::max(x - 1, 0), x1 = std::min(x + 1, n - 1);
            int y0 = std::max(y - 1, 0), y1 = std::min(y + 1, n - 1);
            V2 g{d[y * n + x1] - d[y * n + x0], d[y1 * n + x] - d[y0 * n + x]};
            float len = Len(g);
            float t = std::clamp(-d[y * n + x] / bevel, 0.0f, 1.0f);
            float m = (1 - t) * (1 - t);
            field[y * n + x] = len > 1e-6f ? g * (m / len) : V2{0, 0};
        }
    }

    // Blur it, or thin parts would show a crease along their middle.
    const float sigma = std::max(bevel * 0.16f / texel, 1.0f);
    const int radius = (int)std::ceil(sigma * 2.5f);
    std::vector<float> kernel(radius + 1);
    float sum = 0;
    for (int i = 0; i <= radius; i++) {
        kernel[i] = std::exp(-0.5f * i * i / (sigma * sigma));
        sum += i ? 2 * kernel[i] : kernel[i];
    }
    std::vector<V2> tmp(n * n);
    for (int pass = 0; pass < 2; pass++) {
        const auto& src = pass ? tmp : field;
        auto& dst = pass ? field : tmp;
        const int step = pass ? n : 1;
        for (int y = 0; y < n; y++) {
            for (int x = 0; x < n; x++) {
                const int pos = pass ? y : x;
                const int at = y * n + x;
                V2 acc = src[at] * kernel[0];
                for (int i = 1; i <= radius; i++) {
                    int back = std::min(i, pos);
                    int fwd = std::min(i, n - 1 - pos);
                    acc = acc +
                          (src[at - back * step] + src[at + fwd * step]) *
                              kernel[i];
                }
                dst[at] = acc * (1 / sum);
            }
        }
    }

    auto snorm = [](float v) {
        return (int16_t)std::lround(std::clamp(v, -1.0f, 1.0f) * 32767.0f);
    };
    std::vector<ShapeTexel> out(n * n);
    for (int i = 0; i < n * n; i++) {
        out[i] = {snorm(d[i] / kSdfRange), snorm(field[i].x),
                  snorm(field[i].y), 0};
    }
    return out;
}

////////////////////////////////////////////////////////////////////////////////
// Shader

constexpr int kPathMax = 64;  // Steps along the motion blur.
constexpr int kPathGroup = 8;

struct alignas(16) GlassConstants {
    float origin[2];   // Hotspot in the render target.
    float cursor[2];   // Hotspot on the captured screen.
    float inverse[4];  // Pixels around the hotspot -> shape units.
    float uvMatrix[4]; // Screen pixels -> texture coordinates.
    float uvOffset[2];
    float scale;       // Pixels per shape unit.
    float opacity;
    float refraction;  // Pixels.
    float zoom;
    float blur;        // Pixels.
    float dispersion;
    float tint[4];
    float contrast;
    float highlight;
    float shadow;
    float morph;
    float center[2];
    float busyCenter[2];
    float busyRadius;
    float busy;
    float time;
    float linearInput; // The capture is scRGB rather than sRGB.
    float whiteScale;
    float pathCount;   // Steps in use, 0 = no motion blur.
    float head;        // Opacity of the sharp glass in front of the blur.
    float noBackground;
    // Where the glass was, from now back in time: x and y in pixels from the
    // hotspot, and how much the step from here to the next one covers.
    float path[kPathMax + 1][4];
    float pathBounds[kPathMax / kPathGroup][4];
    float shapeBounds[4];
    float scroll[4];  // Inverse stretch and offset in shape coordinates.
    float autoScroll[4];  // Opacity, horizontal blend, up/left, down/right.
    float rotation[4];    // Rotate bevel normals into screen space.
    float water[4];       // Droplet spread, vertical offset, wave radius, intensity.
};

static const char kShader[] = R"(
cbuffer Constants : register(b0) {
    float2 g_origin;
    float2 g_cursor;
    float4 g_inverse;
    float4 g_uvMatrix;
    float2 g_uvOffset;
    float g_scale;
    float g_opacity;
    float g_refraction;
    float g_zoom;
    float g_blur;
    float g_dispersion;
    float4 g_tint;
    float g_contrast;
    float g_highlight;
    float g_shadow;
    float g_morph;
    float2 g_center;
    float2 g_busyCenter;
    float g_busyRadius;
    float g_busy;
    float g_time;
    float g_linear;
    float g_whiteScale;
    float g_pathCount;
    float g_head;
    float g_noBackground;
    float4 g_path[65];
    float4 g_pathBounds[8];
    float4 g_shapeBounds;
    float4 g_scroll;
    float4 g_autoScroll;
    float4 g_rotation;
    float4 g_water;
};

Texture2D g_screen : register(t0);
Texture2D g_shapeFrom : register(t1);
Texture2D g_shapeTo : register(t2);
SamplerState g_sampler : register(s0);

static const float kExtent = 1.5;
static const float kSdfRange = 0.5;
static const float kPi = 3.14159265;

float3 Screen(float2 p) {
    float2 d = p + g_cursor;
    float2 uv = float2(dot(g_uvMatrix.xy, d), dot(g_uvMatrix.zw, d)) + g_uvOffset;
    float3 c = g_screen.SampleLevel(g_sampler, uv, 0).rgb;
    if (g_linear > 0.5) {
        c = saturate(c * g_whiteScale);
        c = lerp(1.055 * pow(max(c, 1e-5), 1.0 / 2.4) - 0.055, c * 12.92,
                 step(c, 0.0031308));
    }
    return c;
}

float2 ShapePoint(float2 p) {
    float2 q = float2(dot(g_inverse.xy, p), dot(g_inverse.zw, p));
    return q * g_scroll.xy + g_scroll.zw;
}

// x = distance in shape units, yz = bevel.
float3 Glass(float2 p) {
    float2 q = ShapePoint(p);
    [branch] if (max(abs(q.x), abs(q.y)) >= kExtent) {
        return float3(kSdfRange, 0.0, 0.0);
    }
    float2 uv = q / (2.0 * kExtent) + 0.5;
    float3 s = g_shapeTo.SampleLevel(g_sampler, uv, 0).xyz;
    if (g_morph < 1.0) {
        s = lerp(g_shapeFrom.SampleLevel(g_sampler, uv, 0).xyz, s, g_morph);
    }
    [branch] if (g_rotation.y != 0.0) {
        s.yz = float2(dot(g_rotation.xy, s.yz), dot(g_rotation.zw, s.yz));
    }
    return float3(s.x * kSdfRange, s.yz);
}

struct VsOut {
    float4 pos : SV_Position;
    nointerpolation float luma : LUMA;
};

VsOut VsMain(uint id : SV_VertexID) {
    VsOut o;
    o.pos = float4(id == 1 ? 3.0 : -1.0, id == 2 ? -3.0 : 1.0, 0.0, 1.0);
    if (g_noBackground > 0.5) {
        o.luma = 0.55;
        return o;
    }
    // Average brightness behind the glass.
    float sum = 0.0;
    for (int i = 0; i < 24; i++) {
        float a = i * 2.39996;
        float r = sqrt((i + 0.5) / 24.0) * g_scale * 0.6;
        float3 c = Screen(g_center * g_scale + r * float2(cos(a), sin(a)));
        sum += dot(c, float3(0.299, 0.587, 0.114));
    }
    o.luma = sum / 24.0;
    return o;
}

static const int kTaps = 14;

float2 FrostOffset(int k) {
    float a = k * 2.39996;
    return sqrt((k + 0.5) / kTaps) * g_blur * float2(cos(a), sin(a));
}

// What's seen through the glass at `p`, whose hotspot is `shift` away from the
// current one, before any light on it.
float3 Refract(float2 p, float2 shift, float2 n, float bright, float contrast) {
    // Let the compositor show the desktop through the neutral glass.
    if (g_noBackground > 0.5) {
        float light = saturate(0.52 + dot(n, float2(-0.32, -0.45)) -
                               (p.y - shift.y) / g_scale * 0.25);
        float3 frost = (0.23 + 0.74 * light).xxx;
        return lerp(frost, g_tint.rgb, g_tint.a);
    }
    // The bevel bends the view towards the inside of the glass.
    float2 zc = g_center * g_scale + shift;
    float2 at = zc + (p - zc) / g_zoom;
    float2 bend = -n * g_refraction;
    float2 spread = bend * g_dispersion * 0.35 - n * g_dispersion * 1.2;
    float3 col = 0.0;
    // Clear glass needs one tap. Where the channels coincide, sample RGB once.
    [branch] if (g_blur == 0.0) {
        col = Screen(at + bend);
        [branch] if (any(spread != 0.0)) {
            col.r = Screen(at + bend - spread).r;
            col.b = Screen(at + bend + spread).b;
        }
    } else {
        [branch] if (all(spread == 0.0)) {
            for (int k = 0; k < kTaps; k++) {
                col += Screen(at + bend + FrostOffset(k));
            }
        } else {
            for (int k = 0; k < kTaps; k++) {
                float2 o = FrostOffset(k);
                col.r += Screen(at + bend - spread + o).r;
                col.g += Screen(at + bend + o).g;
                col.b += Screen(at + bend + spread + o).b;
            }
        }
        col /= kTaps;
    }

    // Glass makes the colors behind it a little richer.
    float grey = dot(col, float3(0.299, 0.587, 0.114));
    col = saturate(lerp(grey.xxx, col, 1.18));

    // Stand out: darker on a bright background, brighter on a dark one.
    col = lerp(col, (1.0 - bright).xxx, contrast * lerp(0.20, 0.16, bright));
    return lerp(col, g_tint.rgb, g_tint.a);
}

static const float2 kLight = float2(-0.5524, -0.8336);

// Reflections: on the rim towards the light, and again on the far side, where
// the light leaves the glass, plus a soft one on the bevel.
float2 Reflect(float edge, float2 n) {
    float slope = saturate(length(n));
    float facing = dot(n / max(length(n), 1e-4), kLight);
    float width = max(1.4, g_scale * 0.028);
    float rim = 1.0 - smoothstep(width * 0.35, width * 1.5, edge);
    float glow = 0.22 + 0.95 * pow(saturate(facing), 1.6) +
                 0.60 * pow(saturate(-facing), 2.4);
    return float2(rim * glow,
                  slope * slope * pow(saturate(facing), 3.0) * 0.30);
}

// Motion blur: the glass at every place it has just been to, averaged.
float4 Streak(float2 p, float2 pixel, float bright) {
    // Turns the steps between the places into fine noise.
    float noise = frac(52.9829189 * frac(dot(pixel, float2(0.06711056, 0.00583715))));
    float depth = 0.0;
    float2 n = 0.0;
    float2 shift = 0.0;
    float light = 0.0;
    int count = (int)g_pathCount;
    float2 q = ShapePoint(p);
    [loop] for (int start = 0; start < count; start += 8) {
        float4 box = g_pathBounds[start / 8] + g_shapeBounds;
        [branch] if (any(q < box.xy) || any(q > box.zw)) {
            continue;
        }
        [loop] for (int k = start; k < min(start + 8, count); k++) {
            float2 at = lerp(g_path[k].xy, g_path[k + 1].xy, noise);
            float3 s = Glass(p - at);
            float edge = -s.x * g_scale;
            float w = saturate(edge + 0.5) * g_path[k].z;
            if (w > 0.0) {
                float2 r = Reflect(edge, s.yz);
                depth += w;
                n += s.yz * w;
                shift += at * w;
                light += (r.x + r.y) * w;
            }
        }
    }
    [branch] if (depth < 0.002) {
        return 0.0;
    }
    float3 col = Refract(p, shift / depth, n / depth, bright, g_contrast * 1.8);
    col = 1.0 - (1.0 - col) * (1.0 - saturate(light / depth * g_highlight));
    float alpha = 1.0 - exp(-depth);
    return float4(col * alpha, alpha);
}

// Distance to a rounded chevron, mirrored around its tip.
float Chevron(float2 p) {
    float2 v = float2(abs(p.x), p.y - 0.365);
    float2 arm = float2(0.145, -0.12);
    return length(v - arm * saturate(dot(v, arm) / dot(arm, arm)));
}

// Merge the nearest water surface with the cursor. The soft join makes
// a thin neck as a bead breaks free. Keep this out of the motion blur loop.
float3 Water(float3 s, float2 p) {
    float2 q = p / g_scale - min(g_center, 0.43);
    float distance;
    float2 normal;
    if (g_water.x > 0.0) {
        static const float3 drops[5] = {
            float3(-0.56,  0.28, 0.140), float3(-0.78,  0.08, 0.064),
            float3( 0.28, -0.61, 0.105), float3( 0.51, -0.65, 0.052),
            float3( 0.46,  0.43, 0.086)
        };
        distance = 2.0;
        normal = 0.0;
        [unroll] for (int i = 0; i < 5; ++i) {
            float2 v = q - drops[i].xy * g_water.x;
            v.y -= g_water.y * (1.0 - drops[i].y);
            float r = drops[i].z * g_water.w;
            float d = length(v) - r;
            if (d < distance) {
                distance = d;
                normal = v / max(r, 0.001);
            }
        }
    } else {
        float radius = length(q);
        bool outer = radius > 0.75 * g_water.z;
        float wave = radius - (outer ? 0.84 : 0.66) * g_water.z;
        float width = (outer ? 0.014 : 0.028) * g_water.w;
        distance = abs(wave) - width;
        normal = q * (wave / max(radius * width, 0.0001));
    }
    float k = 0.065 * g_water.w;
    float h = saturate(0.5 + 0.5 * (s.x - distance) / max(k, 0.001));
    normal /= max(1.0, length(normal));
    return float3(lerp(s.x, distance, h) - k * h * (1.0 - h), lerp(s.yz, normal, h));
}

// The sharp glass and its shadow.
float4 Sharp(float2 p, float bright) {
    float3 s = Glass(p);
    [branch] if (g_water.w > 0.0) {
        s = Water(s, p);
    }
    float edge = -s.x * g_scale;  // Pixels inside the glass.
    float cover = saturate(edge + 0.5);

    // Shadow: a soft one that falls down, and a tight one for the contour.
    float2 drop = float2(0.02, 0.06) * g_scale;
    float ds = Glass(p - drop).x;
    float soft = 1.0 - smoothstep(-0.10, 0.17, ds);
    float tight = exp(-max(s.x, 0.0) * g_scale / 1.6);
    float shadow = saturate(soft * soft * 0.75 + tight * 0.45) * g_shadow;
    [branch] if (cover <= 0.0) {
        return float4(0.0, 0.0, 0.0, shadow);
    }

    float2 n = s.yz;
    float3 col = Refract(p, 0.0, n, bright, g_contrast);

    // Depth: the bevel facing away from the light is in shade.
    float facing = dot(n / max(length(n), 1e-4), kLight);
    col *= 1.0 - saturate(length(n)) * saturate(-facing * 0.6 + 0.4) * 0.16 *
                     (0.4 + bright);

    // Dark contour just outside of the rim, for bright backgrounds.
    float contour = 1.0 - smoothstep(0.0, 1.3, edge);
    col *= 1.0 - contour * bright * g_contrast * 0.55;
    float2 r = Reflect(edge, n);
    float shine = saturate(r.x * (1.0 - 0.6 * contour * bright) + r.y);
    col = 1.0 - (1.0 - col) * (1.0 - saturate(shine * g_highlight));

    if (g_noBackground > 0.5) {
        // Keep the drop shadow outside the glass. Only the bevel and the
        // reflected light should obscure the desktop through a clear lens.
        shadow *= 1.0 - cover;
        float slope = saturate(length(n));
        float reflection = saturate(shine * g_highlight);
        float rim = saturate(contour + reflection + slope * 0.32);
        float film = saturate(0.035 + g_tint.a + 0.35 * g_blur / g_scale);
        float alpha = lerp(film, 1.0, rim);
        col *= 1.0 - contour * g_contrast * 0.85;

        // A narrow internal reflection on the far bevel. Split just this
        // highlight into color bands, keeping the center neutral.
        float band = (slope - 0.26) * 5.0;
        float split = min(0.32, g_dispersion * 0.38) * saturate(g_scale / 64.0);
        float3 offset = band + float3(split, 0.0, -split);
        float3 glint = saturate(1.0 - offset * offset);
        glint *= glint * saturate(0.10 - 0.52 * facing) * g_highlight;
        float peak = saturate(max(glint.r, max(glint.g, glint.b)));
        float opacity = alpha + (1.0 - alpha) * peak;
        col = saturate((col * alpha * (1.0 - peak) + glint) / opacity);
        cover *= opacity;
    }

    // The spinning part of a busy ring.
    if (g_busy > 0.0) {
        float2 q = ShapePoint(p) - g_busyCenter;
        float onRing = 1.0 - smoothstep(0.10, 0.13, abs(length(q) - g_busyRadius));
        float turn = frac(atan2(q.y, q.x) / (2.0 * kPi) - g_time * 0.9);
        float3 mark = lerp(float3(1.0, 1.0, 1.0), float3(0.05, 0.07, 0.10), bright);
        col = lerp(col, mark, onRing * g_busy * pow(turn, 2.2) * 0.85);
    }
    if (g_autoScroll.x > 0.0) {
        float2 q = ShapePoint(p);
        float2 dir = normalize(float2(g_autoScroll.y, 1.0 - g_autoScroll.y));
        float2 axis = float2(dot(q, float2(dir.y, -dir.x)), dot(q, dir));
        float2 d = float2(Chevron(-axis), Chevron(axis));
        float width = max(0.032, 0.90 / g_scale);
        float2 strokes = saturate((width - d) * g_scale + 0.5);
        float arrows = saturate(dot(strokes, g_autoScroll.zw));
        float center = saturate((0.068 - length(q)) * g_scale + 0.5);
        float mark = max(arrows, center * g_autoScroll.x);
        float highlight = g_noBackground > 0.5 ? 1.0 : 1.0 - smoothstep(0.5, 0.8, bright);
        col = lerp(col, highlight.xxx, mark);
        cover = max(cover, mark);
    }
    return float4(col * cover, cover + (1.0 - cover) * shadow);
}

float4 PsMain(VsOut i) : SV_Target {
    float2 p = i.pos.xy - g_origin;
    float bright = smoothstep(0.25, 0.75, i.luma);
    float4 result = Sharp(p, bright) * g_head;
    if (g_pathCount > 0.0 && result.a < 0.999) {
        result += Streak(p, i.pos.xy, bright) * (1.0 - result.a);
    }
    return result * g_opacity;
}
)";

////////////////////////////////////////////////////////////////////////////////
// Drawing

class GlassPainter {
   public:
    HRESULT Init(ID3D11Device* device) {
        m_device = device;
        static ComPtr<ID3DBlob> vs, ps;
        HRESULT hr = Compile("VsMain", "vs_5_0", vs);
        if (SUCCEEDED(hr)) hr = Compile("PsMain", "ps_5_0", ps);
        if (SUCCEEDED(hr)) {
            hr = device->CreateVertexShader(vs->GetBufferPointer(),
                                            vs->GetBufferSize(), nullptr, &m_vs);
        }
        if (SUCCEEDED(hr)) {
            hr = device->CreatePixelShader(ps->GetBufferPointer(),
                                           ps->GetBufferSize(), nullptr, &m_ps);
        }

        D3D11_BUFFER_DESC bd{};
        bd.ByteWidth = sizeof(GlassConstants);
        bd.Usage = D3D11_USAGE_DEFAULT;
        bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        if (SUCCEEDED(hr)) hr = device->CreateBuffer(&bd, nullptr, &m_constants);

        D3D11_SAMPLER_DESC sd{};
        sd.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
        sd.AddressU = sd.AddressV = sd.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
        sd.ComparisonFunc = D3D11_COMPARISON_NEVER;
        sd.MaxLOD = D3D11_FLOAT32_MAX;
        if (SUCCEEDED(hr)) hr = device->CreateSamplerState(&sd, &m_sampler);

        D3D11_RASTERIZER_DESC rd{};
        rd.FillMode = D3D11_FILL_SOLID;
        rd.CullMode = D3D11_CULL_NONE;
        rd.DepthClipEnable = TRUE;
        rd.ScissorEnable = TRUE;
        if (SUCCEEDED(hr)) hr = device->CreateRasterizerState(&rd, &m_raster);
        return hr;
    }

    // Draws over everything inside of `scissor`, with premultiplied alpha.
    HRESULT Draw(ID3D11DeviceContext* context,
                 ID3D11RenderTargetView* target,
                 const RECT& viewport,
                 const RECT& scissor,
                 GlassConstants& constants,
                 ID3D11ShaderResourceView* screen,
                 Shape from,
                 Shape to) {
        if (constants.morph == 1) {
            from = to;
        }
        ID3D11ShaderResourceView* views[] = {screen, ShapeView(from), ShapeView(to)};
        if (!views[1] || !views[2]) {
            return E_FAIL;
        }
        if (constants.pathCount > 0) {
            const auto& a = s_bounds[(int)from];
            const auto& b = s_bounds[(int)to];
            for (int i = 0; i < 2; i++) {
                constants.shapeBounds[i] = std::min(a[i], b[i]);
                constants.shapeBounds[i + 2] = std::max(a[i + 2], b[i + 2]);
            }
        }
        context->UpdateSubresource(m_constants.Get(), 0, nullptr, &constants, 0,
                                   0);
        D3D11_VIEWPORT vp{(float)viewport.left,
                          (float)viewport.top,
                          (float)(viewport.right - viewport.left),
                          (float)(viewport.bottom - viewport.top),
                          0,
                          1};
        context->IASetInputLayout(nullptr);
        context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        context->RSSetState(m_raster.Get());
        context->RSSetViewports(1, &vp);
        context->RSSetScissorRects(1, &scissor);
        context->VSSetShader(m_vs.Get(), nullptr, 0);
        context->PSSetShader(m_ps.Get(), nullptr, 0);
        context->VSSetConstantBuffers(0, 1, m_constants.GetAddressOf());
        context->PSSetConstantBuffers(0, 1, m_constants.GetAddressOf());
        context->VSSetSamplers(0, 1, m_sampler.GetAddressOf());
        context->PSSetSamplers(0, 1, m_sampler.GetAddressOf());
        context->VSSetShaderResources(0, 1, views);
        context->PSSetShaderResources(0, 3, views);
        context->OMSetBlendState(nullptr, nullptr, 0xFFFFFFFF);
        context->OMSetRenderTargets(1, &target, nullptr);
        context->Draw(3, 0);

        ID3D11ShaderResourceView* noViews[3] = {};
        ID3D11RenderTargetView* noTarget = nullptr;
        context->VSSetShaderResources(0, 1, noViews);
        context->PSSetShaderResources(0, 3, noViews);
        context->OMSetRenderTargets(1, &noTarget, nullptr);
        return S_OK;
    }

   private:
    // `blob` is kept, as the bytecode is the same for all graphics cards.
    static HRESULT Compile(const char* entry,
                           const char* target,
                           ComPtr<ID3DBlob>& blob) {
        if (blob) {
            return S_OK;
        }
        ComPtr<ID3DBlob> errors;
        HRESULT hr =
            D3DCompile(kShader, sizeof(kShader) - 1, nullptr, nullptr, nullptr,
                       entry, target, D3DCOMPILE_OPTIMIZATION_LEVEL3, 0,
                       blob.ReleaseAndGetAddressOf(), &errors);
        if (FAILED(hr)) {
            Wh_Log(L"%S: 0x%08X %S", entry, hr,
                   errors ? (const char*)errors->GetBufferPointer() : "");
        }
        return hr;
    }

    ID3D11ShaderResourceView* ShapeView(Shape shape) {
        auto& view = m_shapes[(int)shape];
        if (!view) {
            // Kept for when the graphics card or the monitors change.
            static std::vector<ShapeTexel> baked[(int)Shape::Count];
            auto& texels = baked[(int)shape];
            if (texels.empty()) {
                texels = BakeShape(shape);
                // Include every texel that can affect the trail, plus the
                // bilinear filter footprint. Scale never drops below 4 px.
                auto& box = s_bounds[(int)shape];
                constexpr float step = 2 * kExtent / kShapeTex;
                for (int i = 0; i < kShapeTex * kShapeTex; i++) {
                    if (texels[i].distance > 32767 * 0.5f / (4 * kSdfRange)) {
                        continue;
                    }
                    float x = (i % kShapeTex + 0.5f) * step - kExtent;
                    float y = (i / kShapeTex + 0.5f) * step - kExtent;
                    box[0] = std::min(box[0], x - step);
                    box[1] = std::min(box[1], y - step);
                    box[2] = std::max(box[2], x + step);
                    box[3] = std::max(box[3], y + step);
                }
            }
            D3D11_TEXTURE2D_DESC td{};
            td.Width = td.Height = kShapeTex;
            td.MipLevels = td.ArraySize = 1;
            td.Format = DXGI_FORMAT_R16G16B16A16_SNORM;
            td.SampleDesc.Count = 1;
            td.Usage = D3D11_USAGE_IMMUTABLE;
            td.BindFlags = D3D11_BIND_SHADER_RESOURCE;
            D3D11_SUBRESOURCE_DATA data{texels.data(),
                                        kShapeTex * sizeof(ShapeTexel), 0};
            ComPtr<ID3D11Texture2D> tex;
            if (SUCCEEDED(m_device->CreateTexture2D(&td, &data, &tex))) {
                m_device->CreateShaderResourceView(tex.Get(), nullptr, &view);
            }
        }
        return view.Get();
    }

    ComPtr<ID3D11Device> m_device;
    ComPtr<ID3D11VertexShader> m_vs;
    ComPtr<ID3D11PixelShader> m_ps;
    ComPtr<ID3D11Buffer> m_constants;
    ComPtr<ID3D11SamplerState> m_sampler;
    ComPtr<ID3D11RasterizerState> m_raster;
    ComPtr<ID3D11ShaderResourceView> m_shapes[(int)Shape::Count];
    static inline float s_bounds[(int)Shape::Count][4]{};
};

////////////////////////////////////////////////////////////////////////////////
// Screen capture

static bool Intersects(const RECT& a, const RECT& b) {
    RECT r;
    return IntersectRect(&r, &a, &b) != FALSE;
}

// If the monitor is in HDR mode, returns what an scRGB color has to be
// multiplied by for SDR white to be 1. Otherwise returns 0.
static float HdrWhiteScale(IDXGIOutput* output) {
    ComPtr<IDXGIOutput6> output6;
    DXGI_OUTPUT_DESC1 desc;
    if (FAILED(output->QueryInterface(IID_PPV_ARGS(&output6))) ||
        FAILED(output6->GetDesc1(&desc)) ||
        desc.ColorSpace != DXGI_COLOR_SPACE_RGB_FULL_G2084_NONE_P2020) {
        return 0;
    }

    UINT32 pathCount = 0, modeCount = 0;
    if (GetDisplayConfigBufferSizes(QDC_ONLY_ACTIVE_PATHS, &pathCount,
                                    &modeCount) == ERROR_SUCCESS) {
        std::vector<DISPLAYCONFIG_PATH_INFO> paths(pathCount);
        std::vector<DISPLAYCONFIG_MODE_INFO> modes(modeCount);
        if (QueryDisplayConfig(QDC_ONLY_ACTIVE_PATHS, &pathCount, paths.data(),
                               &modeCount, modes.data(),
                               nullptr) == ERROR_SUCCESS) {
            paths.resize(pathCount);
            for (const auto& path : paths) {
                DISPLAYCONFIG_SOURCE_DEVICE_NAME name{};
                name.header = {DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME,
                               sizeof(name), path.sourceInfo.adapterId,
                               path.sourceInfo.id};
                if (DisplayConfigGetDeviceInfo(&name.header) != ERROR_SUCCESS ||
                    wcscmp(name.viewGdiDeviceName, desc.DeviceName) != 0) {
                    continue;
                }
                // DISPLAYCONFIG_SDR_WHITE_LEVEL, 1000 = 80 nits.
                struct {
                    DISPLAYCONFIG_DEVICE_INFO_HEADER header;
                    ULONG level;
                } white{};
                white.header = {(DISPLAYCONFIG_DEVICE_INFO_TYPE)11,
                                sizeof(white), path.targetInfo.adapterId,
                                path.targetInfo.id};
                if (DisplayConfigGetDeviceInfo(&white.header) ==
                        ERROR_SUCCESS &&
                    white.level > 0) {
                    return 1000.0f / white.level;
                }
            }
        }
    }
    return 80.0f / 200.0f;
}

namespace Capture = winrt::Windows::Graphics::Capture;
namespace Direct3D = winrt::Windows::Graphics::DirectX::Direct3D11;

extern "C" HRESULT WINAPI CreateDirect3D11DeviceFromDXGIDevice(IDXGIDevice*, IInspectable**);

// Windows SDK 10.0.26100.0, windows.graphics.capture.h:
// IDisplayGraphicsCaptureSession and IDirect3D11CaptureFrame3. Windhawk's
// WinRT headers don't yet project these interfaces. Query them at runtime.
struct DisplayCaptureSession : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE SetWindowExclusionList(void* windows, UINT64* iteration) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetWindowExclusionList(void** windows) = 0;
};
struct CaptureFrame3 : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_ConfigurationIteration(UINT64* iteration) = 0;
};
// IDirect3DDxgiInterfaceAccess from windows.graphics.directx.direct3d11.interop.h.
struct DxgiSurfaceAccess : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetInterface(REFIID iid, void** object) = 0;
};
constexpr GUID kDisplayCaptureSession{0xbb91f61b, 0x218a, 0x587d, {0x85, 0x80, 0x27, 0x01, 0xa7, 0x4c, 0x05, 0x25}};
constexpr GUID kCaptureFrame3{0x71616dc8, 0xfea5, 0x5741, {0xa3, 0xd8, 0x59, 0x1a, 0xcc, 0x39, 0xa9, 0xee}};
constexpr GUID kDxgiSurfaceAccess{0xa9b3d012, 0x3df2, 0x4ee3, {0xb8, 0xd1, 0x86, 0x95, 0xf4, 0x57, 0xd3, 0xc1}};

// Raw mouse input and free-threaded capture callbacks can both wake an idle
// renderer. Keep only this signal alive until the last callback returns.
struct RenderWake {
    winrt::handle event{CreateEventW(nullptr, FALSE, FALSE, nullptr)};
    std::atomic<bool> pending{false};

    void Notify() {
        if (event && !pending.load() && !pending.exchange(true)) {
            SetEvent(event.get());
        }
    }
};

// A monitor capture that excludes just our window from this session. Keep the
// current frame alive while its texture is sampled, without a CPU readback.
struct SharingCapture {
    std::shared_ptr<RenderWake> wake;
    Capture::Direct3D11CaptureFramePool pool{nullptr};
    Capture::Direct3D11CaptureFramePool::FrameArrived_revoker frameArrived;
    Capture::GraphicsCaptureSession session{nullptr};
    Capture::Direct3D11CaptureFrame frame{nullptr};
    UINT64 iteration = 0;
    RECT pendingDamage{};

    ~SharingCapture() { Stop(); }

    void Stop() {
        pendingDamage = {};
        frameArrived.revoke();
        Close(frame);
        Close(session);
        Close(pool);
    }

    void Start(ID3D11Device* device, HMONITOR monitor, HWND overlay, bool hdr) {
        ComPtr<IDXGIDevice> dxgi;
        winrt::check_hresult(device->QueryInterface(IID_PPV_ARGS(&dxgi)));
        ComPtr<IInspectable> inspectable;
        winrt::check_hresult(CreateDirect3D11DeviceFromDXGIDevice(dxgi.Get(), &inspectable));
        Direct3D::IDirect3DDevice projected{nullptr};
        winrt::check_hresult(inspectable->QueryInterface(
            winrt::guid_of<Direct3D::IDirect3DDevice>(), winrt::put_abi(projected)));

        auto factory = winrt::get_activation_factory<Capture::GraphicsCaptureItem,
                                                     IGraphicsCaptureItemInterop>();
        Capture::GraphicsCaptureItem item{nullptr};
        winrt::check_hresult(factory->CreateForMonitor(
            monitor, winrt::guid_of<Capture::GraphicsCaptureItem>(), winrt::put_abi(item)));
        using Format = winrt::Windows::Graphics::DirectX::DirectXPixelFormat;
        pool = Capture::Direct3D11CaptureFramePool::CreateFreeThreaded(
            projected, hdr ? Format::R16G16B16A16Float : Format::B8G8R8A8UIntNormalized,
            3, item.Size());
        session = pool.CreateCaptureSession(item);

        ComPtr<DisplayCaptureSession> display;
        winrt::check_hresult(winrt::get_unknown(session)->QueryInterface(
            kDisplayCaptureSession, (void**)display.GetAddressOf()));
        using Id = winrt::Windows::UI::WindowId;
        winrt::Windows::Foundation::Collections::IIterable<Id> windows =
            winrt::single_threaded_vector<Id>({Id{(uint64_t)(uintptr_t)overlay}});
        winrt::check_hresult(display->SetWindowExclusionList(winrt::get_abi(windows), &iteration));
        session.IsCursorCaptureEnabled(false);
        session.IsBorderRequired(false);
        if (wake && wake->event) {
            frameArrived = pool.FrameArrived(winrt::auto_revoke,
                [signal = wake](auto const&, auto const&) noexcept { signal->Notify(); });
        }
        session.StartCapture();
    }

    bool Poll(const RECT& monitorRect, const RECT& area,
              ComPtr<ID3D11ShaderResourceView>& view) {
        bool changed = !frame;
        bool received = false;
        // Drain queued frames without ever waiting for the next desktop update.
        for (int i = 0; i < 2; i++) {
            auto next = pool.TryGetNextFrame();
            if (!next) {
                break;
            }
            ComPtr<CaptureFrame3> info;
            winrt::check_hresult(winrt::get_unknown(next)->QueryInterface(
                kCaptureFrame3, (void**)info.GetAddressOf()));
            UINT64 applied = 0;
            winrt::check_hresult(info->get_ConfigurationIteration(&applied));
            if (applied < iteration) {
                next.Close();
                continue;
            }
            auto size = next.ContentSize();
            if (size.Width != monitorRect.right - monitorRect.left ||
                size.Height != monitorRect.bottom - monitorRect.top) {
                throw winrt::hresult_error(DXGI_ERROR_ACCESS_LOST);
            }
            if (!changed) {
                auto dirty = next.DirtyRegions();
                changed = !dirty || dirty.Size() == 0;
                if (!changed) {
                    for (auto region : dirty) {
                        LONG x = region.X + monitorRect.left;
                        LONG y = region.Y + monitorRect.top;
                        RECT dirtyRect{x, y, x + region.Width, y + region.Height};
                        // DWM reports the overlay's own commit even though the
                        // filtered pixels don't include it. Ignore that echo once.
                        if (EqualRect(&dirtyRect, &pendingDamage)) {
                            pendingDamage = {};
                        } else if (Intersects(area, dirtyRect)) {
                            changed = true;
                            break;
                        }
                    }
                }
            }
            view.Reset();
            Close(frame);
            frame = std::move(next);
            received = true;
        }
        return received && changed;
    }

    // An update elsewhere on the monitor replaces the frame, but only a
    // draw needs a view. Moving onto that area still samples the latest frame.
    void PrepareView(ID3D11Device* device, ComPtr<ID3D11ShaderResourceView>& view,
                     D3D11_TEXTURE2D_DESC& desc) {
        ComPtr<DxgiSurfaceAccess> access;
        winrt::check_hresult(winrt::get_unknown(frame.Surface())->QueryInterface(
            kDxgiSurfaceAccess, (void**)access.GetAddressOf()));
        ComPtr<ID3D11Texture2D> texture;
        winrt::check_hresult(access->GetInterface(IID_PPV_ARGS(&texture)));
        texture->GetDesc(&desc);
        winrt::check_hresult(device->CreateShaderResourceView(texture.Get(), nullptr, &view));
    }

   private:
    template <typename T>
    static void Close(T& object) {
        if (object) {
            try {
                object.Close();
            } catch (const winrt::hresult_error&) {
                // A display switch can already have closed the session.
            }
            object = nullptr;
        }
    }
};

// Only one capture backend is active for each monitor.
struct Screen {
    ComPtr<IDXGIOutput> output;
    HMONITOR monitor;
    RECT rect;

    ComPtr<IDXGIOutputDuplication> duplication;
    SharingCapture sharing;
    ULONGLONG lastUsed = 0;
    ComPtr<ID3D11Texture2D> texture;
    ComPtr<ID3D11ShaderResourceView> view;
    D3D11_TEXTURE2D_DESC desc{};
    DXGI_MODE_ROTATION rotation = DXGI_MODE_ROTATION_IDENTITY;
    float whiteScale = 1;
    bool complete = false;  // The texture has a picture of the whole screen.
    ULONGLONG retryAt = 0;
    HRESULT lastError = S_OK;
    std::vector<BYTE> metadata;

    void Stop() {
        view.Reset();
        texture.Reset();
        if (sharing.pool) {
            sharing.Stop();
        }
        duplication = nullptr;
        complete = false;
        retryAt = 0;
    }

    // Screen pixels -> texture coordinates. Captures aren't rotated along with
    // the monitor.
    void GetUv(float m[4], float t[2]) const {
        float w = 1.0f / (rect.right - rect.left);
        float h = 1.0f / (rect.bottom - rect.top);
        switch (rotation) {
            case DXGI_MODE_ROTATION_ROTATE90:
                m[0] = 0, m[1] = h, m[2] = -w, m[3] = 0;
                t[0] = 0, t[1] = 1;
                break;
            case DXGI_MODE_ROTATION_ROTATE180:
                m[0] = -w, m[1] = 0, m[2] = 0, m[3] = -h;
                t[0] = 1, t[1] = 1;
                break;
            case DXGI_MODE_ROTATION_ROTATE270:
                m[0] = 0, m[1] = -h, m[2] = w, m[3] = 0;
                t[0] = 1, t[1] = 0;
                break;
            default:
                m[0] = w, m[1] = 0, m[2] = 0, m[3] = h;
                t[0] = 0, t[1] = 0;
                break;
        }
    }

    RECT ToTexture(const RECT& r) const {
        float m[4], t[2];
        GetUv(m, t);
        auto map = [&](LONG x, LONG y) {
            float dx = (float)(x - rect.left), dy = (float)(y - rect.top);
            return V2{(m[0] * dx + m[1] * dy + t[0]) * desc.Width,
                      (m[2] * dx + m[3] * dy + t[1]) * desc.Height};
        };
        V2 a = map(r.left, r.top), b = map(r.right, r.bottom);
        return {(LONG)std::floor(std::min(a.x, b.x)),
                (LONG)std::floor(std::min(a.y, b.y)),
                (LONG)std::ceil(std::max(a.x, b.x)),
                (LONG)std::ceil(std::max(a.y, b.y))};
    }

    HRESULT Start(ID3D11Device* device) {
        float hdrScale = HdrWhiteScale(output.Get());
        ComPtr<IDXGIOutput5> output5;
        ComPtr<IDXGIOutput1> output1;
        output.As(&output5);
        HRESULT hr = output.As(&output1);
        if (FAILED(hr)) {
            return hr;
        }

        hr = E_FAIL;
        if (hdrScale > 0 && output5) {
            const DXGI_FORMAT formats[] = {DXGI_FORMAT_R16G16B16A16_FLOAT};
            hr = output5->DuplicateOutput1(device, 0, 1, formats, &duplication);
        }
        if (FAILED(hr)) {
            hr = output1->DuplicateOutput(device, &duplication);
        }
        if (FAILED(hr) && output5) {
            // Some PCs only support the newer way.
            const DXGI_FORMAT formats[] = {DXGI_FORMAT_B8G8R8A8_UNORM};
            hr = output5->DuplicateOutput1(device, 0, 1, formats, &duplication);
        }
        if (FAILED(hr)) {
            return hr;
        }

        DXGI_OUTDUPL_DESC dd;
        duplication->GetDesc(&dd);
        rotation = dd.Rotation;
        whiteScale = hdrScale > 0 ? hdrScale : 1.0f;
        complete = false;
        m_emptyFrames = 0;
        return S_OK;
    }

    bool UpdateSharing(ID3D11Device* device, HWND overlay, const RECT& area, ULONGLONG now) {
        if (now < retryAt) {
            return false;
        }
        try {
            if (!sharing.pool) {
                float hdrScale = HdrWhiteScale(output.Get());
                whiteScale = hdrScale > 0 ? hdrScale : 1.0f;
                sharing.Start(device, monitor, overlay, hdrScale > 0);
            }
            bool changed = sharing.Poll(rect, area, view);
            complete = sharing.frame != nullptr;
            lastError = S_OK;
            return changed;
        } catch (const winrt::hresult_error& e) {
            HRESULT hr = e.code();
            if (hr != lastError) {
                Wh_Log(L"Filtered monitor capture unavailable: 0x%08X", hr);
                lastError = hr;
            }
            bool wasVisible = complete;
            Stop();
            retryAt = hr == E_NOINTERFACE ? UINT64_MAX : now + 2000;
            return wasVisible;
        }
    }

    // Returns true if what's inside of `area` may have changed.
    bool Update(ID3D11Device* device,
                ID3D11DeviceContext* context,
                const RECT& area) {
        if (!duplication) {
            ULONGLONG now = GetTickCount64();
            if (now < retryAt) {
                return false;
            }
            HRESULT hr = Start(device);
            if (FAILED(hr)) {
                if (hr != lastError) {
                    Wh_Log(L"Can't capture the screen: 0x%08X", hr);
                    lastError = hr;
                }
                retryAt = now + 500;
                return false;
            }
            lastError = S_OK;
        }

        DXGI_OUTDUPL_FRAME_INFO info;
        ComPtr<IDXGIResource> resource;
        HRESULT hr = duplication->AcquireNextFrame(0, &info, &resource);
        if (hr == DXGI_ERROR_WAIT_TIMEOUT) {
            return false;
        }
        if (FAILED(hr)) {
            // Usually DXGI_ERROR_ACCESS_LOST: a new mode, a full-screen app, or
            // the secure desktop.
            Stop();
            return false;
        }

        bool changed = false;
        ComPtr<ID3D11Texture2D> frame;
        if (SUCCEEDED(resource.As(&frame)) &&
            (!complete || info.LastPresentTime.QuadPart != 0)) {
            changed = Copy(device, context, frame.Get(), info, area);
        }
        duplication->ReleaseFrame();
        return changed;
    }

   private:
    bool Copy(ID3D11Device* device,
              ID3D11DeviceContext* context,
              ID3D11Texture2D* frame,
              const DXGI_OUTDUPL_FRAME_INFO& info,
              const RECT& area) {
        D3D11_TEXTURE2D_DESC fd;
        frame->GetDesc(&fd);
        if (!texture || fd.Width != desc.Width || fd.Height != desc.Height ||
            fd.Format != desc.Format) {
            desc = fd;
            desc.MipLevels = desc.ArraySize = 1;
            desc.Usage = D3D11_USAGE_DEFAULT;
            desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
            desc.CPUAccessFlags = 0;
            desc.MiscFlags = 0;
            texture = nullptr;
            view = nullptr;
            complete = false;
            if (FAILED(device->CreateTexture2D(&desc, nullptr, &texture)) ||
                FAILED(device->CreateShaderResourceView(texture.Get(), nullptr,
                                                        &view))) {
                texture = nullptr;
                return false;
            }
        }

        // Copy only what changed. For a moved area, that's where it moved to.
        std::vector<RECT>& rects = m_rects;
        rects.clear();
        bool partial = complete && info.TotalMetadataBufferSize > 0;
        if (partial) {
            metadata.resize(info.TotalMetadataBufferSize);
            UINT used = 0;
            HRESULT hr = duplication->GetFrameMoveRects(
                (UINT)metadata.size(),
                (DXGI_OUTDUPL_MOVE_RECT*)metadata.data(), &used);
            if (SUCCEEDED(hr)) {
                auto* moves = (const DXGI_OUTDUPL_MOVE_RECT*)metadata.data();
                for (UINT i = 0; i < used / sizeof(*moves); i++) {
                    rects.push_back(moves[i].DestinationRect);
                }
                hr = duplication->GetFrameDirtyRects(
                    (UINT)metadata.size(), (RECT*)metadata.data(), &used);
            }
            if (SUCCEEDED(hr)) {
                auto* dirty = (const RECT*)metadata.data();
                rects.insert(rects.end(), dirty, dirty + used / sizeof(RECT));
            }
            partial = SUCCEEDED(hr);
        }

        if (!partial) {
            context->CopySubresourceRegion(texture.Get(), 0, 0, 0, 0, frame, 0,
                                           nullptr);
            // The first frames can come before there's a picture in them.
            complete = complete || info.LastPresentTime.QuadPart != 0 ||
                       ++m_emptyFrames >= 20;
            return true;
        }

        const RECT textureArea = ToTexture(area);
        const RECT bounds{0, 0, (LONG)desc.Width, (LONG)desc.Height};
        bool changed = false;
        for (const RECT& rect : rects) {
            RECT r;
            if (!IntersectRect(&r, &rect, &bounds)) {
                continue;
            }
            D3D11_BOX box{(UINT)r.left,  (UINT)r.top,    0,
                          (UINT)r.right, (UINT)r.bottom, 1};
            context->CopySubresourceRegion(texture.Get(), 0, r.left, r.top, 0,
                                           frame, 0, &box);
            changed = changed || Intersects(r, textureArea);
        }
        return changed;
    }

    std::vector<RECT> m_rects;
    int m_emptyFrames = 0;
};

////////////////////////////////////////////////////////////////////////////////
// The system cursor

class SystemCursor {
   public:
    // Run even if the overlay or the render thread can't start. Windhawk
    // storage is shared, but cursor images belong to a single login session.
    static void Recover() {
        alignas(TOKEN_USER) BYTE buffer[sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE];
        DWORD bytes, session;
        PWSTR sid = nullptr;
        if (ProcessIdToSessionId(GetCurrentProcessId(), &session) &&
            GetTokenInformation(GetCurrentProcessToken(), TokenUser, buffer, sizeof(buffer), &bytes) &&
            ConvertSidToStringSidW(reinterpret_cast<TOKEN_USER*>(buffer)->User.Sid, &sid)) {
            swprintf_s(s_recoveryKey, L"cursorsModified_%s_%lu", sid, session);
            LocalFree(sid);
        } else {
            Wh_Log(L"Cannot identify the cursor session. Duplicate pointer masking is disabled.");
        }
        s_legacyRecovery = Wh_GetIntValue(L"cursorsModified", 0) != 0;
        if (s_legacyRecovery || (s_recoveryKey[0] && Wh_GetIntValue(s_recoveryKey, 0))) {
            s_modified = true;
            RestoreImages();
        }
    }

    bool Init() {
        m_module = LoadLibraryExW(L"magnification.dll", nullptr,
                                  LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (m_module) {
            auto init =
                (BOOL(WINAPI*)())GetProcAddress(m_module, "MagInitialize");
            m_uninit =
                (BOOL(WINAPI*)())GetProcAddress(m_module, "MagUninitialize");
            auto show = (BOOL(WINAPI*)(BOOL))GetProcAddress(m_module,
                                                            "MagShowSystemCursor");
            if (init && m_uninit && show && init()) {
                // A killed instance could have left it hidden.
                show(TRUE);
                s_show = show;
            }
        }
        if (!s_show) {
            Wh_Log(L"No Magnification API");
            return false;
        }
        s_previousFilter = SetUnhandledExceptionFilter(CrashFilter);
        return true;
    }

    void Uninit() {
        if (auto show = s_show.exchange(nullptr)) {
            SetUnhandledExceptionFilter(s_previousFilter);
            show(TRUE);
            m_uninit();
        }
        if (m_module) {
            FreeLibrary(m_module);
        }
    }

    void OnSchemeChanged() {
        m_imagesHidden = false;
    }

    // From any thread, if the one which hides it doesn't respond.
    static void ForceShow() {
        RestoreImages();
        if (auto show = s_show.load()) {
            show(TRUE);
        }
    }

    // Keeps trying if it fails, since it can while a secure desktop is shown.
    bool SetHidden(bool hidden, bool hideImage = false) {
        if (!hidden || !hideImage) {
            RestoreImages();
            m_imagesHidden = false;
        }
        auto show = s_show.load();
        if (hidden != m_hidden && show && show(!hidden)) {
            m_hidden = hidden;
        }
        if (hidden && m_hidden && hideImage && !m_imagesHidden && s_recoveryKey[0]) {
            ULONGLONG now = GetTickCount64();
            if (now >= m_retryAt) {
                m_imagesHidden = HideImages();
                if (!m_imagesHidden) {
                    RestoreImages();
                    m_retryAt = now + 1000;
                }
            }
        }
        return m_hidden == hidden;
    }

   private:
    // Some recorders add the cursor even when the hardware pointer is hidden.
    // Mask the standard shapes once, before an app can switch to another one.
    static bool HideImages() {
        if (!Wh_SetIntValue(s_recoveryKey, 1)) {
            return false;
        }
        s_modified = true;
        static const PCWSTR ids[] = {
            IDC_ARROW, IDC_HAND, IDC_IBEAM, IDC_CROSS, IDC_SIZENS, IDC_SIZEWE,
            IDC_SIZENWSE, IDC_SIZENESW, IDC_SIZEALL, IDC_NO, IDC_WAIT,
            IDC_APPSTARTING, IDC_HELP, IDC_UPARROW,
        };
        BYTE andMask[32 * 4], xorMask[32 * 4]{};
        memset(andMask, 0xff, sizeof(andMask));
        for (PCWSTR id : ids) {
            HCURSOR blank = CreateCursor(nullptr, 0, 0, 32, 32, andMask, xorMask);
            if (!blank) {
                return false;
            }
            if (!SetSystemCursor(blank, LOWORD(id))) {
                DestroyCursor(blank);
                return false;
            }
        }
        return true;
    }

    static void RestoreImages() {
        if (s_modified && SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0)) {
            s_modified = false;
            if (s_recoveryKey[0]) {
                Wh_DeleteValue(s_recoveryKey);
            }
            if (s_legacyRecovery) {
                Wh_DeleteValue(L"cursorsModified");
                s_legacyRecovery = false;
            }
        }
    }

    static inline std::atomic<bool> s_modified{false};
    static inline WCHAR s_recoveryKey[256]{};
    static inline bool s_legacyRecovery = false;
    bool m_imagesHidden = false;
    ULONGLONG m_retryAt = 0;

    static LONG WINAPI CrashFilter(EXCEPTION_POINTERS* info) {
        if (s_modified) {
            SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0);
        }
        if (auto show = s_show.load()) {
            show(TRUE);
        }
        return s_previousFilter ? s_previousFilter(info)
                                : EXCEPTION_CONTINUE_SEARCH;
    }

    static inline std::atomic<BOOL(WINAPI*)(BOOL)> s_show{nullptr};
    static inline LPTOP_LEVEL_EXCEPTION_FILTER s_previousFilter = nullptr;
    HMODULE m_module = nullptr;
    BOOL(WINAPI* m_uninit)() = nullptr;
    bool m_hidden = false;
};

// The shape for a system cursor, or Shape::Count for an app's own cursor.
// System cursors have the same handles in all processes.
static Shape ShapeForCursor(HCURSOR cursor, Style style) {
    if (style == Style::Lens) {
        return Shape::Lens;
    }

    // Their handles never change either.
    static const struct {
        HCURSOR handle;
        Shape shape;
    } kCursors[] = {
        {LoadCursorW(nullptr, IDC_ARROW), Shape::Arrow},
        {LoadCursorW(nullptr, IDC_HAND), Shape::Hand},
        {LoadCursorW(nullptr, IDC_IBEAM), Shape::IBeam},
        {LoadCursorW(nullptr, IDC_CROSS), Shape::Cross},
        {LoadCursorW(nullptr, IDC_SIZENS), Shape::SizeNS},
        {LoadCursorW(nullptr, IDC_SIZEWE), Shape::SizeWE},
        {LoadCursorW(nullptr, IDC_SIZENWSE), Shape::SizeNWSE},
        {LoadCursorW(nullptr, IDC_SIZENESW), Shape::SizeNESW},
        {LoadCursorW(nullptr, IDC_SIZEALL), Shape::SizeAll},
        {LoadCursorW(nullptr, IDC_NO), Shape::No},
        {LoadCursorW(nullptr, IDC_WAIT), Shape::Wait},
        {LoadCursorW(nullptr, IDC_APPSTARTING), Shape::AppStarting},
        {LoadCursorW(nullptr, IDC_HELP), Shape::Help},
        {LoadCursorW(nullptr, IDC_UPARROW), Shape::UpArrow},
    };
    for (const auto& c : kCursors) {
        if (c.handle != cursor) {
            continue;
        }
        if (c.shape == Shape::Arrow && style == Style::Classic) {
            return Shape::Classic;
        }
        if (c.shape == Shape::Arrow && style == Style::Drop) {
            return Shape::Drop;
        }
        if (c.shape == Shape::Hand && style == Style::Drop) {
            return Shape::DropHand;
        }
        return c.shape;
    }
    return Shape::Count;
}

////////////////////////////////////////////////////////////////////////////////
// Physics

struct Spring {
    float x = 0, v = 0;

    void Step(float target, float stiffness, float damping, float dt) {
        v += ((target - x) * stiffness - v * damping) * dt;
        x += v * dt;
    }
    bool IsAt(float target, float tolerance) const {
        return std::fabs(x - target) < tolerance && std::fabs(v) < tolerance * 10;
    }
};

static float SmoothStep(float lo, float hi, float x) {
    float t = std::clamp((x - lo) / std::max(hi - lo, 1e-4f), 0.0f, 1.0f);
    return t * t * (3 - 2 * t);
}

struct ShakePose {
    float scale = 1;
    float stretch = 0;
    float angle = 0;
    float effect = 0;

    bool operator==(const ShakePose&) const = default;
};

class ShakeGesture {
   public:
    void Reset() {
        m_samples.clear();
        m_start = m_last = m_frame = 0;
        m_zoom = {1, 0};
        m_initial = {};
    }

    ShakePose Update(POINT p, ULONGLONG now, const Settings& s, float size) {
        while (!m_samples.empty() && now - m_samples.front().time > (ULONGLONG)s.shakeWindow) {
            m_samples.pop_front();
        }
        bool shaking = false;
        if (m_samples.empty() || p.x != m_samples.back().point.x ||
            p.y != m_samples.back().point.y) {
            m_samples.push_back({p, now});
            shaking = Matches(s);
        }
        if (!m_last && !shaking) {
            return {};
        }

        float limit = s.sizeLimit > 0 ? s.sizeLimit : 640.0f;
        float maxFactor = std::max(1.0f, limit / size);
        ULONGLONG end = std::max(m_last + s.holdTime, m_start + s.growDuration);
        bool magnetic = s.shakeAnimation == ShakeAnimation::Magnetic;
        if (!magnetic && s.shakeAnimation != ShakeAnimation::Spring) {
            return UpdateTimed(s, now, end, shaking, maxFactor);
        }

        // Advance to this input event before changing the target. A second
        // shake during the return keeps both the current size and velocity.
        if (m_last) {
            ULONGLONG until = std::min(now, end);
            if (m_frame < until) {
                float target = Target(s, maxFactor);
                if (until - m_last >= (ULONGLONG)s.growDuration) {
                    m_zoom = {target, 0};
                } else {
                    Advance(target, until - m_frame, s.growDuration, maxFactor, magnetic);
                }
            }
            if (now > end) {
                if (now - end >= (ULONGLONG)s.shrinkDuration) {
                    m_zoom = {1, 0};
                    m_last = 0;
                } else {
                    Advance(1, now - std::max(m_frame, end), s.shrinkDuration, maxFactor, magnetic);
                }
            }
        }

        if (shaking) {
            if (!m_last || now > end) {
                m_start = now;
            }
            m_last = now;
            if (!s.growDuration) {
                m_zoom = {Target(s, maxFactor), 0};
            }
        }
        m_frame = now;
        if (m_zoom.x > maxFactor) {
            m_zoom = {maxFactor, 0};
        }
        return {m_zoom.x};
    }

   private:
    float Target(const Settings& s, float maxFactor) const {
        float extra = s.keepGrowing * std::log2(1 + (m_last - m_start) / 1000.0f);
        return std::min(maxFactor, s.shakeScale * (1 + extra));
    }

    static ShakePose AtSize(ShakeAnimation animation, float scale) {
        ShakePose pose{scale};
        if (animation == ShakeAnimation::Droplets || animation == ShakeAnimation::Ripple) {
            pose.effect = std::clamp((scale - 1) * 4, 0.0f, 1.0f);
        }
        return pose;
    }

    ShakePose UpdateTimed(const Settings& s, ULONGLONG now, ULONGLONG end,
                          bool shaking, float maxFactor) {
        if (m_last && now > end) {
            ShakePose peak = AtSize(s.shakeAnimation, Target(s, maxFactor));
            ShakePose pose = Animate(s.shakeAnimation, peak, 1, now - end, s.shrinkDuration, maxFactor);
            if (!shaking) {
                if (now - end >= (ULONGLONG)s.shrinkDuration) {
                    m_last = 0;
                }
                return pose;
            }
            // Resume from the exact pose reached on the way back.
            m_initial = pose;
            m_start = now;
        } else if (!m_last) {
            m_initial = {};
            m_start = now;
        }
        if (shaking) {
            m_last = now;
        }
        m_initial.scale = std::min(m_initial.scale, maxFactor);
        return Animate(s.shakeAnimation, m_initial, Target(s, maxFactor),
                       now - m_start, s.growDuration, maxFactor);
    }

    static ShakePose Animate(ShakeAnimation animation, ShakePose from, float target,
                             ULONGLONG elapsed, int duration, float maxFactor) {
        ShakePose to = AtSize(animation, target);
        if (elapsed >= (ULONGLONG)duration) {
            return to;
        }

        float t = (float)elapsed / duration;
        float progress = SmoothStep(0, 1, t);
        float stretch = 0, angle = 0;
        float effect = std::lerp(from.effect, to.effect, progress);
        if (animation == ShakeAnimation::Droplets || animation == ShakeAnimation::Ripple) {
            // Leave room for the water to travel at nearly full cursor size.
            progress = target > from.scale ? 1 - (1 - progress) * (1 - progress)
                                           : progress * progress;
        } else if (animation == ShakeAnimation::Elastic) {
            if (!elapsed) {
                return from;
            }
            // Mirror a damped oscillation around the midpoint. At either
            // size limit, let the glass flex instead of clipping the bounce.
            float x = std::fabs(2 * t - 1);
            float wave = 0.5f * std::exp2(-9 * x) * std::cos(4.5f * kPi * x);
            float elastic = t < 0.5f ? wave : 1 - wave;
            float scale = std::lerp(from.scale, target, elastic);
            float bounded = std::clamp(scale, 1.0f, maxFactor);
            float flex = std::clamp((scale - bounded) / bounded, -0.22f, 0.22f);
            return {bounded, from.stretch * (1 - progress) + flex};
        } else if (animation == ShakeAnimation::Pulse) {
            // Two beats, each with a soft stop, inside the chosen size limit.
            progress = 0.90f * SmoothStep(0, 0.31f, t) -
                       0.35f * SmoothStep(0.31f, 0.56f, t) +
                       0.45f * SmoothStep(0.56f, 1, t);
        } else if (animation == ShakeAnimation::Jelly || animation == ShakeAnimation::Twist) {
            float direction = std::clamp(target - from.scale, -1.0f, 1.0f);
            float envelope = 4 * progress * (1 - progress);
            if (animation == ShakeAnimation::Jelly) {
                stretch = -0.30f * direction * envelope * std::sin(2 * kPi * t);
                progress = 1 - (1 - progress) * (1 - progress);
            } else {
                angle = -0.65f * direction * envelope;
            }
        }
        return {std::lerp(from.scale, target, progress),
                from.stretch * (1 - progress) + stretch,
                from.angle * (1 - progress) + angle, effect};
    }

    void Advance(float target, ULONGLONG elapsed, int duration, float maxFactor, bool magnetic) {
        if (!elapsed || (m_zoom.x == target && m_zoom.v == 0)) {
            return;
        }

        // Keep velocity in scale units per millisecond across direction changes.
        // Critical damping gives Magnetic its smooth stop. Spring can oscillate.
        float frequency = 9.1f / duration;
        float damping = magnetic ? 2 * frequency : 8.0f / duration;
        int steps = (int)std::ceil(160.0f * elapsed / duration);
        float dt = (float)elapsed / steps;
        for (int i = 0; i < steps; i++) {
            m_zoom.Step(target, frequency * frequency, damping, dt);
            if (m_zoom.x < 1) {
                // Reflect only part of the landing speed at the normal size.
                float bounce = magnetic ? 0.0f : 0.55f;
                m_zoom.x = 1 + (1 - m_zoom.x) * bounce;
                m_zoom.v *= -bounce;
            }
            if (m_zoom.x > maxFactor) {
                m_zoom = {maxFactor, 0};
            }
        }
    }

    bool Matches(const Settings& s) const {
        POINT prev = m_samples.front().point;
        RECT box{prev.x, prev.y, prev.x, prev.y};
        float distance = 0;
        for (const auto& sample : m_samples) {
            POINT p = sample.point;
            box.left = std::min(box.left, p.x);
            box.right = std::max(box.right, p.x);
            box.top = std::min(box.top, p.y);
            box.bottom = std::max(box.bottom, p.y);
            distance += Len({(float)(p.x - prev.x), (float)(p.y - prev.y)});
            prev = p;
        }
        float diagonal = Len({(float)(box.right - box.left), (float)(box.bottom - box.top)});
        return distance >= s.shakeDistance && distance >= diagonal * s.shakeRatio;
    }

    struct Sample {
        POINT point;
        ULONGLONG time;
    };

    std::deque<Sample> m_samples;
    ULONGLONG m_start = 0, m_last = 0, m_frame = 0;
    Spring m_zoom{1, 0};
    ShakePose m_initial;
};

struct GlassMotion {
    ShakePose shake;
    Spring size;               // Pixels per shape unit.
    Spring stretchA, stretchB; // Stretch as a traceless symmetric matrix.
    Spring press;
    float opacity = 0;
    Shape from = Shape::Arrow;
    Shape to = Shape::Arrow;
    float morph = 1;

    void SetShape(Shape shape) {
        if (shape != to) {
            // If it's still changing, go on from what it looks more like.
            if (morph > 0.5f) {
                from = to;
            }
            to = shape;
            morph = from == to ? 1.0f : 0.0f;
        }
    }

    // `velocity` is in shape units per second.
    void Step(float dt, float sizeTarget, V2 velocity, float wobble, bool pressed,
              bool visible) {
        float speed = Len(velocity);
        float a = 0, b = 0;
        if (speed > 0.5f && wobble > 0) {
            float amount = 0.24f * wobble * (1 - std::exp(-speed / 45.0f));
            V2 u = velocity * (1 / speed);
            a = amount * (u.x * u.x - u.y * u.y);
            b = amount * 2 * u.x * u.y;
        }

        int steps = std::max(1, (int)std::ceil(dt / 0.004f));
        float h = dt / steps;
        for (int i = 0; i < steps; i++) {
            size.Step(sizeTarget, 260, 30, h);
            stretchA.Step(a, 420, 17, h);
            stretchB.Step(b, 420, 17, h);
            press.Step(pressed ? 1.0f : 0.0f, 700, 26, h);
        }
        morph = std::min(1.0f, morph + dt / 0.17f);
        opacity = std::clamp(opacity + (visible ? dt : -dt) / 0.07f, 0.0f, 1.0f);
    }

    bool IsResting(float sizeTarget, bool pressed, bool visible) const {
        return size.IsAt(sizeTarget, 0.05f) && stretchA.IsAt(0, 0.0008f) &&
               stretchB.IsAt(0, 0.0008f) &&
               press.IsAt(pressed ? 1.0f : 0.0f, 0.002f) && morph >= 1 &&
               opacity == (visible ? 1.0f : 0.0f);
    }

    void Rest(float sizeTarget) {
        size = {sizeTarget, 0};
        stretchA = stretchB = press = {};
        morph = 1;
    }

    float Scale() const {
        float enlarged = std::min(size.x * shake.scale, 640.0f);
        return std::max(enlarged * (1 - 0.13f * press.x), 4.0f);
    }

    void GetInverse(float m[4]) const {
        float a = std::clamp(stretchA.x + shake.stretch, -0.5f, 0.5f);
        float b = std::clamp(stretchB.x, -0.5f, 0.5f);
        float k = 1 / ((1 - a * a - b * b) * Scale());
        m[0] = (1 - a) * k;
        m[1] = m[2] = -b * k;
        m[3] = (1 + a) * k;
    }
};

static void FillConstants(GlassConstants& c,
                          const Settings& s,
                          const GlassMotion& motion,
                          float time) {
    float t = motion.morph;
    t = t * t * (3 - 2 * t);
    ShapeInfo from = GetShapeInfo(motion.from), to = GetShapeInfo(motion.to);
    V2 center = from.center * (1 - t) + to.center * t;
    const ShapeInfo& ring = to.busyRadius > 0 ? to : from;

    motion.GetInverse(c.inverse);
    if (motion.shake.angle != 0) {
        // Pivot at the hotspot. Rotate the sampling frame and the bevel together.
        float x = std::cos(motion.shake.angle), y = std::sin(motion.shake.angle);
        c.rotation[0] = c.rotation[3] = x;
        c.rotation[1] = -y;
        c.rotation[2] = y;
        for (int i : {0, 2}) {
            float a = c.inverse[i], b = c.inverse[i + 1];
            c.inverse[i] = x * a - y * b;
            c.inverse[i + 1] = y * a + x * b;
        }
        center = {x * center.x - y * center.y, y * center.x + x * center.y};
    }
    c.scale = motion.Scale();
    c.opacity = motion.opacity;
    // Thin shapes can't bend as much, or they'd show things from outside.
    float bevel = from.bevel * (1 - t) + to.bevel * t;
    c.refraction = s.refraction * c.scale * bevel * 1.7f;
    c.zoom = s.magnification;
    c.blur = s.blur * c.scale * 0.16f;
    c.dispersion = s.dispersion;
    memcpy(c.tint, s.tint, sizeof(s.tint));
    c.tint[3] = s.tintOpacity;
    c.contrast = s.contrast;
    c.highlight = s.highlight;
    c.shadow = s.shadow;
    c.morph = t;
    c.center[0] = center.x;
    c.center[1] = center.y;
    float effect = motion.shake.effect;
    if (effect > 0) {
        if (s.shakeAnimation == ShakeAnimation::Droplets) {
            c.water[0] = effect * (1 + 1.45f * (1 - effect));
            c.water[1] = -0.64f * effect * (1 - effect);
        } else {
            c.water[2] = effect;
        }
        c.water[3] = SmoothStep(0, 0.55f, effect);
    }
    c.busyCenter[0] = ring.busyCenter.x;
    c.busyCenter[1] = ring.busyCenter.y;
    c.busyRadius = ring.busyRadius;
    c.busy = (from.busyRadius > 0 ? 1 - t : 0) + (to.busyRadius > 0 ? t : 0);
    c.time = c.busy > 0 ? time : 0;

    auto addAutoScroll = [&](Shape shape, float weight) {
        switch (shape) {
            case Shape::AutoScroll:
                c.autoScroll[2] += weight;
                c.autoScroll[3] += weight;
                break;
            case Shape::ScrollUp:
            case Shape::ScrollLeft:
                c.autoScroll[2] += weight;
                break;
            case Shape::ScrollDown:
            case Shape::ScrollRight:
                c.autoScroll[3] += weight;
                break;
            default:
                return;
        }
        c.autoScroll[0] += weight;
        if (shape == Shape::ScrollLeft || shape == Shape::ScrollRight) {
            c.autoScroll[1] += weight;
        }
    };
    addAutoScroll(motion.from, 1 - t);
    addAutoScroll(motion.to, t);
}

////////////////////////////////////////////////////////////////////////////////
// Motion blur
//
// The fading is the one of the Pointer Afterimage Motion Blur mod by
// sidlikesgrapess: nearly full strength behind the pointer, down to nothing at
// the end of the trail, and just as strong at any speed and cursor size.

class Trail {
   public:
    void Clear() { m_points.clear(); }

    // `strength` is 0-1, how much of a blur this moment leaves.
    void Add(POINT cursor, double now, float strength, float seconds) {
        V2 p{(float)cursor.x, (float)cursor.y};
        if (!m_points.empty()) {
            // A jump rather than a hand movement, e.g. SetCursorPos.
            V2 d = p - m_points.back().pos;
            if (!d.x && !d.y && m_points.size() == 1) {
                m_points.back() = {p, now, strength};
                return;
            }
            if ((d.x && std::fabs(d.x) * 5 > GetSystemMetrics(SM_CXVIRTUALSCREEN) * 2) ||
                (d.y && std::fabs(d.y) * 5 > GetSystemMetrics(SM_CYVIRTUALSCREEN) * 2)) {
                Clear();
            }
        }
        m_points.push_back({p, now, strength});
        // Keep one point which is too old, as the trail ends on the way to it.
        size_t old = 0;
        while (old + 1 < m_points.size() &&
               now - m_points[old + 1].time > seconds) {
            old++;
        }
        m_points.erase(m_points.begin(), m_points.begin() + old);
    }

    // Sets the path in `c`, and returns the area it covers around the hotspot.
    // `c.scale` has to be set.
    RECT Fill(GlassConstants& c, double now, float opacity, float seconds) {
        c.pathCount = 0;
        RECT bounds{};
        const int n = (int)m_points.size();
        if (n < 2 || opacity <= 0 ||
            std::none_of(m_points.begin(), m_points.end(),
                         [](const Point& point) { return point.strength > 0; })) {
            return bounds;
        }

        // A smooth curve through the points, from now back in time.
        m_curve.clear();
        const V2 origin = m_points.back().pos;
        m_curve.push_back({{0, 0}, 0, m_points.back().strength, 0});
        for (int i = n - 1; i > 0; i--) {
            const Point &a = m_points[i], &b = m_points[i - 1];
            V2 before = m_points[std::min(i + 1, n - 1)].pos;
            V2 after = m_points[std::max(i - 2, 0)].pos;
            if (Len(b.pos - a.pos) < 0.5f) {
                continue;
            }
            for (int k = 1; k <= kCurveSteps; k++) {
                float t = (float)k / kCurveSteps;
                V2 p = CatmullRom(before, a.pos, b.pos, after, t) - origin;
                float age = (float)(now - (a.time + (b.time - a.time) * t)) /
                            seconds;
                float length = m_curve.back().length +
                               Len(p - m_curve.back().pos);
                if (age >= 1 || length > kMaxLength) {
                    i = 0;
                    break;
                }
                m_curve.push_back(
                    {p, age, a.strength + (b.strength - a.strength) * t,
                     length});
            }
        }
        const float total = m_curve.back().length;
        if (total < 1) {
            return bounds;
        }

        // The translucent trail needs fewer samples because it doesn't bend the desktop.
        const int count = std::clamp(
            (int)std::ceil(total / std::max(1.0f, c.scale * 0.03f)), 1,
            c.noBackground ? 12 : kPathMax);
        const float step = total / count;
        const float cover = c.scale * (10.0f / 32);
        size_t at = 1;
        for (int k = 0; k <= count; k++) {
            float length = std::min(step * k, total);
            while (at + 1 < m_curve.size() && m_curve[at].length < length) {
                at++;
            }
            const CurvePoint &a = m_curve[at - 1], &b = m_curve[at];
            float t = std::clamp(
                (length - a.length) / std::max(b.length - a.length, 1e-4f),
                0.0f, 1.0f);
            V2 p = a.pos + (b.pos - a.pos) * t;
            float age = a.age + (b.age - a.age) * t;
            float strength = a.strength + (b.strength - a.strength) * t;
            float target =
                std::min(opacity * strength * (1 - age * age), 0.985f);
            c.path[k][0] = p.x;
            c.path[k][1] = p.y;
            // The steps that overlap at a pixel add up to the target.
            c.path[k][2] = -std::log(1 - target) * step / cover;
            bounds.left = std::min(bounds.left, (LONG)std::floor(p.x));
            bounds.top = std::min(bounds.top, (LONG)std::floor(p.y));
            bounds.right = std::max(bounds.right, (LONG)std::ceil(p.x));
            bounds.bottom = std::max(bounds.bottom, (LONG)std::ceil(p.y));
        }
        // A noisy sample stays between its endpoints. Cull groups in shape
        // space so the same bounds work during wobble and scroll stretching.
        for (int first = 0; first < count; first += kPathGroup) {
            auto& box = c.pathBounds[first / kPathGroup];
            for (int k = first; k <= std::min(first + kPathGroup, count); k++) {
                const auto& p = c.path[k];
                for (int i = 0; i < 2; i++) {
                    float v = (c.inverse[i * 2] * p[0] + c.inverse[i * 2 + 1] * p[1]) * c.scroll[i];
                    box[i] = k == first ? v : std::min(box[i], v);
                    box[i + 2] = k == first ? v : std::max(box[i + 2], v);
                }
            }
        }
        c.pathCount = (float)count;
        return bounds;
    }

   private:
    static constexpr int kCurveSteps = 8;
    static constexpr float kMaxLength = 1400;

    struct Point {
        V2 pos;
        double time;
        float strength;
    };
    struct CurvePoint {
        V2 pos;
        float age;  // 0 = now, 1 = the end of the trail.
        float strength;
        float length;
    };

    static V2 CatmullRom(V2 p0, V2 p1, V2 p2, V2 p3, float t) {
        return (p1 * 2 + (p2 - p0) * t +
                (p0 * 2 - p1 * 5 + p2 * 4 - p3) * (t * t) +
                (p1 * 3 - p0 - p2 * 3 + p3) * (t * t * t)) *
               0.5f;
    }

    std::vector<Point> m_points;
    std::vector<CurvePoint> m_curve;
};

// How dense the pixels of a monitor are, from the size Windows reports for it,
// or from its DPI if that looks wrong.
static float PixelsPerCm(HMONITOR monitor) {
    UINT dpi = 96, dpiY;
    GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpi, &dpiY);
    float result = std::max(dpi / 2.54f, 20.0f);
    MONITORINFOEXW mi;
    mi.cbSize = sizeof(mi);
    if (GetMonitorInfoW(monitor, &mi)) {
        if (HDC dc = CreateDCW(L"DISPLAY", mi.szDevice, nullptr, nullptr)) {
            int mm = GetDeviceCaps(dc, HORZSIZE);
            int px = GetDeviceCaps(dc, HORZRES);
            if (mm >= 150 && mm <= 2500 && px >= 320) {
                result = px * 10.0f / mm;
            }
            DeleteDC(dc);
        }
    }
    return result;
}

////////////////////////////////////////////////////////////////////////////////
// Overlay

// Everything that depends on the graphics card and the monitors.
class Renderer {
   public:
    std::vector<std::unique_ptr<Screen>> screens;

    HRESULT Init(HWND window, HMONITOR monitor, bool screenSharing,
                 const std::shared_ptr<RenderWake>& wake = {}) {
        m_captureOverlay = screenSharing ? window : nullptr;
        ComPtr<IDXGIFactory1> factory;
        HRESULT hr = CreateDXGIFactory1(IID_PPV_ARGS(&factory));
        if (FAILED(hr)) {
            return hr;
        }

        // Only the graphics card which drives a monitor can capture it.
        ComPtr<IDXGIAdapter1> adapter;
        for (UINT i = 0; factory->EnumAdapters1(i, &adapter) == S_OK; i++) {
            screens.clear();
            bool found = false;
            ComPtr<IDXGIOutput> output;
            for (UINT j = 0; adapter->EnumOutputs(j, &output) == S_OK; j++) {
                DXGI_OUTPUT_DESC desc;
                if (SUCCEEDED(output->GetDesc(&desc)) &&
                    desc.AttachedToDesktop) {
                    auto screen = std::make_unique<Screen>();
                    screen->output = output;
                    screen->monitor = desc.Monitor;
                    screen->rect = desc.DesktopCoordinates;
                    screen->sharing.wake = wake;
                    found = found || desc.Monitor == monitor;
                    screens.push_back(std::move(screen));
                }
            }
            if (found) {
                break;
            }
            adapter = nullptr;
        }
        if (!adapter) {
            return DXGI_ERROR_NOT_FOUND;
        }

        ComPtr<ID3D11DeviceContext> context;
        hr = D3D11CreateDevice(adapter.Get(), D3D_DRIVER_TYPE_UNKNOWN, nullptr,
                               D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0,
                               D3D11_SDK_VERSION, &m_device, nullptr, &context);
        if (SUCCEEDED(hr)) hr = context.As(&m_context);
        if (SUCCEEDED(hr)) hr = m_painter.Init(m_device.Get());
        ComPtr<IDXGIDevice> dxgiDevice;
        if (SUCCEEDED(hr)) hr = m_device.As(&dxgiDevice);
        if (SUCCEEDED(hr)) {
            hr = DCompositionCreateDevice(dxgiDevice.Get(),
                                          IID_PPV_ARGS(&m_composition));
        }
        if (SUCCEEDED(hr)) {
            hr = m_composition->CreateTargetForHwnd(window, TRUE, &m_target);
        }
        if (SUCCEEDED(hr)) hr = m_composition->CreateVisual(&m_visual);
        if (SUCCEEDED(hr)) hr = m_target->SetRoot(m_visual.Get());
        return hr;
    }

    Screen* Find(HMONITOR monitor) {
        for (auto& screen : screens) {
            if (screen->monitor == monitor) {
                return screen.get();
            }
        }
        return nullptr;
    }

    void StopCapture() {
        for (auto& screen : screens) {
            screen->Stop();
        }
    }

    static int HalfSize(float scale) {
        return (int)std::ceil(scale * kExtent) + 1;
    }

    static RECT Area(POINT cursor, float scale) {
        int half = HalfSize(scale);
        return {cursor.x - half, cursor.y - half, cursor.x + half,
                cursor.y + half};
    }

    // Updates the pictures of the screens around `area`, and returns whether
    // they changed there.
    bool Capture(const RECT& area) {
        bool changed = false;
        ULONGLONG now = GetTickCount64();
        for (auto& screen : screens) {
            if (!Intersects(screen->rect, area)) {
                if ((screen->sharing.pool || screen->duplication) &&
                    now - screen->lastUsed > 350) {
                    screen->Stop();
                }
                continue;
            }
            screen->lastUsed = now;
            if (m_captureOverlay) {
                changed |= screen->UpdateSharing(m_device.Get(), m_captureOverlay, area, now);
            } else {
                changed |= screen->Update(m_device.Get(), m_context.Get(), area);
            }
        }
        return changed;
    }

    bool TrimDue(ULONGLONG now) const {
        return m_trimAt && now >= m_trimAt;
    }

    // Draws what's in `area` of the desktop.
    HRESULT Draw(POINT cursor,
                 const RECT& area,
                 POINT windowOrigin,
                 GlassConstants& constants,
                 Shape from,
                 Shape to) {
        // Keep capacity during a gesture. After a sustained drop in usage,
        // replace oversized surfaces even if the pointer is now at rest.
        ULONGLONG now = GetTickCount64();
        const SIZE size{area.right - area.left, area.bottom - area.top};
        const SIZE needed{(size.cx + 127) & ~127, (size.cy + 127) & ~127};
        if (m_surfaceSize.cx * m_surfaceSize.cy >
            std::max(512L * 512, 3 * needed.cx * needed.cy)) {
            if (!m_trimAt) {
                m_trimAt = now + 1500;
            } else if (TrimDue(now)) {
                m_surfaceSize = {};
                m_cachedShape = Shape::Count;
                m_trimAt = 0;
            }
        } else {
            m_trimAt = 0;
        }
        // The compositor can move a translucent surface without running the shader again.
        // Ignore subpixel wobble relative to the last picture actually drawn.
        if (constants.noBackground && constants.pathCount == 0 && constants.busy == 0) {
            RECT relative = area;
            OffsetRect(&relative, -cursor.x, -cursor.y);
            bool reuse = m_contentSet && m_cachedShape == to && from == m_cachedFrom &&
                         EqualRect(&relative, &m_cachedArea);
            GlassConstants key = constants;
            for (int i = 0; i < 4; i++) {
                reuse &= std::fabs(key.inverse[i] - m_cachedGlass.inverse[i]) *
                         key.scale * key.scale < 0.25f;
                key.inverse[i] = m_cachedGlass.inverse[i];
            }
            if (reuse && !memcmp(&key, &m_cachedGlass, sizeof(key))) {
                return Place(area, windowOrigin);
            }
            m_cachedGlass = constants;
            m_cachedShape = to;
            m_cachedFrom = from;
            m_cachedArea = relative;
        } else {
            m_cachedShape = Shape::Count;
        }

        HRESULT hr;
        // The picture is in the top left corner of the surface.
        RECT update{0, 0, std::max(size.cx, m_drawn.cx),
                    std::max(size.cy, m_drawn.cy)};
        const RECT* updateRect = &update;
        if (!m_surface || size.cx > m_surfaceSize.cx ||
            size.cy > m_surfaceSize.cy) {
            m_surfaceSize.cx = std::max(m_surfaceSize.cx, needed.cx);
            m_surfaceSize.cy = std::max(m_surfaceSize.cy, needed.cy);
            m_surface = nullptr;
            hr = m_composition->CreateSurface(
                m_surfaceSize.cx, m_surfaceSize.cy, DXGI_FORMAT_B8G8R8A8_UNORM,
                DXGI_ALPHA_MODE_PREMULTIPLIED, &m_surface);
            if (FAILED(hr)) {
                m_surfaceSize = {};
                return hr;
            }
            m_contentSet = false;
            update = {0, 0, m_surfaceSize.cx, m_surfaceSize.cy};
            updateRect = nullptr;
        }

        // The surface is a part of a bigger texture, at `offset`.
        ComPtr<ID3D11Texture2D> texture;
        POINT offset;
        hr = m_surface->BeginDraw(updateRect, IID_PPV_ARGS(&texture), &offset);
        if (FAILED(hr)) {
            return hr;
        }
        m_drawn = size;
        ComPtr<ID3D11RenderTargetView> target;
        hr = m_device->CreateRenderTargetView(texture.Get(), nullptr, &target);
        if (SUCCEEDED(hr)) {
            // Also wipes what the last picture has outside of this one.
            const float clear[4] = {};
            OffsetRect(&update, offset.x, offset.y);
            m_context->ClearView(target.Get(), clear, &update, 1);

            const RECT whole{offset.x, offset.y, offset.x + size.cx,
                             offset.y + size.cy};
            constants.origin[0] = (float)(offset.x + cursor.x - area.left);
            constants.origin[1] = (float)(offset.y + cursor.y - area.top);
            if (constants.noBackground) {
                hr = m_painter.Draw(m_context.Get(), target.Get(), whole, whole,
                                    constants, nullptr, from, to);
            } else {
                for (auto& screen : screens) {
                    // Usually one, or more if the glass is between monitors.
                    RECT part = screen->rect;
                    OffsetRect(&part, whole.left - area.left,
                               whole.top - area.top);
                    if (!screen->complete || !IntersectRect(&part, &part, &whole)) {
                        continue;
                    }
                    if (!screen->view && screen->sharing.frame) {
                        try {
                            screen->sharing.PrepareView(m_device.Get(), screen->view, screen->desc);
                        } catch (const winrt::hresult_error& e) {
                            hr = e.code();
                            break;
                        }
                    }
                    constants.cursor[0] = (float)(cursor.x - screen->rect.left);
                    constants.cursor[1] = (float)(cursor.y - screen->rect.top);
                    screen->GetUv(constants.uvMatrix, constants.uvOffset);
                    constants.linearInput =
                        screen->desc.Format == DXGI_FORMAT_R16G16B16A16_FLOAT;
                    constants.whiteScale = screen->whiteScale;
                    hr = m_painter.Draw(m_context.Get(), target.Get(), whole, part,
                                        constants, screen->view.Get(), from, to);
                    if (FAILED(hr)) {
                        break;
                    }
                }
            }
        }
        HRESULT endHr = m_surface->EndDraw();
        if (FAILED(hr) || FAILED(endHr)) {
            return FAILED(hr) ? hr : endHr;
        }

        if (m_captureOverlay) {
            RECT damage = area;
            InflateRect(&damage, 1, 1);
            for (auto& screen : screens) {
                IntersectRect(&screen->sharing.pendingDamage, &damage, &screen->rect);
            }
        }
        return Place(area, windowOrigin);
    }

    HRESULT Place(const RECT& area, POINT windowOrigin) {
        HRESULT hr = m_visual->SetOffsetX((float)(area.left - windowOrigin.x));
        if (SUCCEEDED(hr)) {
            hr = m_visual->SetOffsetY((float)(area.top - windowOrigin.y));
        }
        if (FAILED(hr)) {
            return hr;
        }
        if (!m_contentSet) {
            hr = m_visual->SetContent(m_surface.Get());
            if (FAILED(hr)) {
                return hr;
            }
            m_contentSet = true;
        }
        return m_composition->Commit();
    }

    HRESULT Clear() {
        if (!m_contentSet) {
            return S_OK;
        }
        HRESULT hr = m_visual->SetContent(nullptr);
        if (FAILED(hr)) {
            return hr;
        }
        m_contentSet = false;
        if (m_surfaceSize.cx * m_surfaceSize.cy > 512L * 512) {
            m_surface.Reset();
            m_surfaceSize = {};
            m_trimAt = 0;
        }
        return m_composition->Commit();
    }

   private:
    ComPtr<ID3D11Device> m_device;
    ComPtr<ID3D11DeviceContext1> m_context;
    GlassPainter m_painter;
    HWND m_captureOverlay = nullptr;
    GlassConstants m_cachedGlass{};
    Shape m_cachedShape = Shape::Count;
    Shape m_cachedFrom = Shape::Count;
    RECT m_cachedArea{};
    ComPtr<IDCompositionDevice> m_composition;
    ComPtr<IDCompositionTarget> m_target;
    ComPtr<IDCompositionVisual> m_visual;
    ComPtr<IDCompositionSurface> m_surface;
    SIZE m_surfaceSize{};
    ULONGLONG m_trimAt = 0;
    SIZE m_drawn{};  // Size of the last picture.
    bool m_contentSet = false;
};

// Editors can briefly restore the native pointer between keystrokes. Let the
// glass disappear once, without unmasking the native cursor on every change.
class TypingCursor {
   public:
    enum class Action { Follow, Hold, Hide, Resume };

    void Reset(HWND window = nullptr) {
        m_window = window;
        m_focus = nullptr;
        m_showAt = 0;
    }

    Action Update(bool showing, Shape shape, POINT point, DWORD mouseTime,
                  DWORD buttonTime, ULONGLONG now) {
        if (shape != Shape::Arrow && shape != Shape::Classic && shape != Shape::IBeam &&
            shape != Shape::Hand && shape != Shape::Drop && shape != Shape::DropHand) {
            Reset();
            return Action::Follow;
        }
        if (showing && !m_focus) {
            m_window = GetForegroundWindow();
            return Action::Follow;
        }
        GUITHREADINFO gui{sizeof(gui)};
        if (!m_window || !GetGUIThreadInfo(0, &gui) || gui.hwndActive != m_window ||
            !gui.hwndFocus || (m_focus && gui.hwndFocus != m_focus) || gui.hwndCapture ||
            (gui.flags & (GUI_INMENUMODE | GUI_INMOVESIZE))) {
            Reset();
            return Action::Follow;
        }

        if (!m_focus) {
            if (!IsTyping(gui, shape, mouseTime)) {
                Reset();
                return Action::Follow;
            }
            m_focus = gui.hwndFocus;
            m_origin = point;
            m_buttonTime = buttonTime;
            // Ignore short hides while the mouse is still moving.
            m_hideAt = (DWORD)now - mouseTime < 100 ? now + 70 : now;
        }
        if (!showing) {
            m_showAt = 0;
            if (now < m_hideAt) {
                return Action::Hold;
            }
            m_hideAt = 0;
            return Action::Hide;
        }

        // A real move, click or scroll takes priority over the debounce.
        if (!m_hideAt && buttonTime == m_buttonTime &&
            std::abs(point.x - m_origin.x) < 8 && std::abs(point.y - m_origin.y) < 8) {
            if (!m_showAt) {
                m_showAt = now + 90;
            }
            if (now < m_showAt) {
                return Action::Hide;
            }
        }
        Reset(gui.hwndActive);
        return Action::Resume;
    }

   private:
    static bool IsTyping(const GUITHREADINFO& gui, Shape shape, DWORD mouseTime) {
        LASTINPUTINFO input{sizeof(input)};
        if (!GetLastInputInfo(&input)) {
            return false;
        }
        DWORD tick = GetTickCount();
        DWORD age = tick - input.dwTime;
        if (age > 250 || (mouseTime && tick - mouseTime <= age)) {
            return false;
        }
        if (gui.hwndCaret || shape == Shape::IBeam) {
            return true;
        }
        // Chromium and Electron draw their own caret.
        WCHAR name[64]{};
        constexpr WCHAR prefix[] = L"Chrome_WidgetWin_";
        GetClassNameW(gui.hwndFocus, name, ARRAYSIZE(name));
        return wcsncmp(name, prefix, ARRAYSIZE(prefix) - 1) == 0;
    }

    HWND m_window = nullptr;
    HWND m_focus = nullptr;
    POINT m_origin{};
    DWORD m_buttonTime = 0;
    ULONGLONG m_hideAt = 0;
    ULONGLONG m_showAt = 0;
};

class Overlay {
   public:
    Overlay(HANDLE exitEvent, std::atomic<bool>& settingsChanged)
        : m_exitEvent(exitEvent), m_settingsChanged(settingsChanged) {}

    void Run() {
        if (!Init()) {
            Uninit();
            return;
        }
        HANDLE render = CreateThread(nullptr, 0, RenderThread, this, 0, nullptr);
        if (render) {
            // Keep pumping messages even if DXGI blocks during a desktop switch.
            while (MsgWaitForMultipleObjectsEx(1, &render, 100, QS_ALLINPUT,
                                               MWMO_INPUTAVAILABLE) != WAIT_OBJECT_0) {
                MSG msg;
                while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                    TranslateMessage(&msg);
                    DispatchMessageW(&msg);
                }
                UpdateVisibility();
            }
            CloseHandle(render);
        } else {
            Wh_Log(L"CreateThread failed: %u", GetLastError());
        }
        Uninit();
    }

   private:
    enum class Visibility { Hidden, WithCursor, GlassOnly, GlassForCapture };

    static DWORD WINAPI RenderThread(LPVOID param) {
        auto* self = static_cast<Overlay*>(param);
        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);
        HRESULT apartment = RoInitialize(RO_INIT_MULTITHREADED);
        while (WaitForSingleObject(self->m_exitEvent, 0) != WAIT_OBJECT_0) {
            MSG msg;
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
            self->Tick();
            self->WaitForNextFrame();
        }
        self->SetVisibility(Visibility::Hidden);
        self->m_renderer = nullptr;
        if (SUCCEEDED(apartment)) {
            RoUninitialize();
        }
        return 0;
    }

    void SetVisibility(Visibility visibility) {
        m_lastFrame = GetTickCount64();
        if (m_visibility.exchange(visibility) != visibility) {
            PostMessageW(m_window, WM_NULL, 0, 0);
        }
    }

    void UpdateVisibility() {
        Visibility visibility = m_visibility.load();
        ULONGLONG lastFrame = m_lastFrame.load();
        if (GetTickCount64() - lastFrame > 500 ||
            WaitForSingleObject(m_exitEvent, 0) == WAIT_OBJECT_0) {
            visibility = Visibility::Hidden;
        }
        bool hideWindow = visibility == Visibility::Hidden;
        if (hideWindow != m_windowHidden) {
            ShowWindow(m_window, hideWindow ? SW_HIDE : SW_SHOWNOACTIVATE);
            m_windowHidden = hideWindow;
        }
        bool hideImage = visibility == Visibility::GlassForCapture;
        bool hideCursor = (visibility == Visibility::GlassOnly || hideImage) &&
                          IsWindowVisible(m_window) && !IsIconic(m_window);
        m_systemCursor.SetHidden(hideCursor, hideImage);
    }

    static constexpr WCHAR kClassName[] = L"BetterCursor_" WH_MOD_ID;

    bool Init() {
        auto user32 = GetModuleHandleW(L"user32.dll");
        m_getWindowBand = (BOOL(WINAPI*)(HWND, DWORD*))GetProcAddress(
            user32, "GetWindowBand");
        // Windows 11. Unlike DwmFlush, it follows the fastest monitor.
        m_waitForClock =
            (DWORD(WINAPI*)(UINT, const HANDLE*, DWORD))GetProcAddress(
                GetModuleHandleW(L"dcomp.dll"),
                "DCompositionWaitForCompositorClock");
        QueryPerformanceFrequency(&m_frequency);
        QueryPerformanceCounter(&m_start);
        m_lastTick = m_start;
        m_settings = LoadSettings();

        WNDCLASSEXW wc{sizeof(wc)};
        wc.lpfnWndProc = WindowProc;
        wc.hInstance = GetModuleHandleW(nullptr);
        wc.lpszClassName = kClassName;
        RegisterClassExW(&wc);
        m_window = CreateWindowExW(
            WS_EX_NOREDIRECTIONBITMAP | WS_EX_LAYERED | WS_EX_TRANSPARENT |
                WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
            kClassName, L"Better Cursor", WS_POPUP, 0, 0, 1, 1, nullptr,
            nullptr, wc.hInstance, this);
        if (!m_window) {
            Wh_Log(L"CreateWindowEx failed: %u", GetLastError());
            return false;
        }
        // Keep the overlay visible while the taskbar previews another window.
        BOOL excludeFromPeek = TRUE;
        HRESULT hr = DwmSetWindowAttribute(m_window, DWMWA_EXCLUDED_FROM_PEEK,
                                            &excludeFromPeek, sizeof(excludeFromPeek));
        if (FAILED(hr)) {
            Wh_Log(L"Could not exclude the overlay from Peek: 0x%08X", hr);
        }

        constexpr DWORD kUiAccessBand = 2;
        m_windowBand = WindowBand(m_window);
        m_uiAccessBand = m_windowBand == kUiAccessBand;
        if (!SetLayeredWindowAttributes(m_window, 0, 255, LWA_ALPHA)) {
            Wh_Log(L"SetLayeredWindowAttributes failed: %u", GetLastError());
            return false;
        }
        // Without this, the glass would capture and refract itself.
        if (!m_settings.screenSharing &&
            !SetWindowDisplayAffinity(m_window, WDA_EXCLUDEFROMCAPTURE)) {
            Wh_Log(L"Windows 10 2004 or newer is needed: %u", GetLastError());
            return false;
        }
        // So that the taskbar doesn't take it for a full-screen app.
        SetPropW(m_window, L"NonRudeHWND", (HANDLE)TRUE);
        FitWindow();

        RAWINPUTDEVICE mouse{1, 2, RIDEV_INPUTSINK, m_window};
        if (!RegisterRawInputDevices(&mouse, 1, sizeof(mouse))) {
            Wh_Log(L"Could not register for mouse wheel input: %u", GetLastError());
        } else {
            m_rawInput = true;
        }
        m_canHide = m_systemCursor.Init();
        return true;
    }

    void Uninit() {
        m_systemCursor.SetHidden(false);
        m_systemCursor.Uninit();
        if (m_window) {
            DestroyWindow(m_window);
        }
        UnregisterClassW(kClassName, GetModuleHandleW(nullptr));
    }

    static LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wParam,
                                       LPARAM lParam) {
        if (message == WM_NCCREATE) {
            SetWindowLongPtrW(
                window, GWLP_USERDATA,
                (LONG_PTR)((CREATESTRUCTW*)lParam)->lpCreateParams);
        }
        auto* self = (Overlay*)GetWindowLongPtrW(window, GWLP_USERDATA);
        switch (message) {
            case WM_INPUT: {
                RAWINPUT input{};
                UINT size = sizeof(input);
                if (self && GetRawInputData((HRAWINPUT)lParam, RID_INPUT, &input,
                                            &size, sizeof(RAWINPUTHEADER)) == sizeof(input) &&
                    input.header.dwType == RIM_TYPEMOUSE) {
                    const auto& mouse = input.data.mouse;
                    if (mouse.lLastX || mouse.lLastY || mouse.usButtonFlags) {
                        DWORD time = (DWORD)GetMessageTime();
                        self->m_mouseTime = time;
                        if (mouse.usButtonFlags) {
                            self->m_buttonTime = time;
                        }
                    }
                    if (mouse.usButtonFlags & RI_MOUSE_MIDDLE_BUTTON_DOWN) {
                        self->m_middleClick = GetTickCount64();
                    }
                    SHORT delta = (SHORT)mouse.usButtonData;
                    if (delta && (mouse.usButtonFlags & RI_MOUSE_WHEEL)) {
                        self->m_wheel = delta > 0 ? -1 : 1;
                    } else if (delta && (mouse.usButtonFlags & RI_MOUSE_HWHEEL)) {
                        self->m_wheel = delta > 0 ? 2 : -2;
                    }
                    self->m_wake->Notify();
                }
                break;
            }
            case WM_NCHITTEST:
                return HTTRANSPARENT;
            case WM_DISPLAYCHANGE:
                self->m_displayChanged = true;
                self->m_wake->Notify();
                break;
            case WM_SETTINGCHANGE:
                if (self && wParam == SPI_SETCURSORS) {
                    self->m_systemCursor.OnSchemeChanged();
                }
                break;
            case WM_DPICHANGED:
                return 0;
        }
        return DefWindowProcW(window, message, wParam, lParam);
    }

    // The window covers all monitors and never moves, only the picture in it
    // does. It's click-through, and costs nothing where it's empty.
    void FitWindow() {
        m_windowOrigin = {GetSystemMetrics(SM_XVIRTUALSCREEN),
                          GetSystemMetrics(SM_YVIRTUALSCREEN)};
        SetWindowPos(m_window, HWND_TOPMOST, m_windowOrigin.x, m_windowOrigin.y,
                     GetSystemMetrics(SM_CXVIRTUALSCREEN),
                     GetSystemMetrics(SM_CYVIRTUALSCREEN), SWP_NOACTIVATE);
    }

    void WaitForNextFrame() {
        if (m_idle && m_rawInput && m_wake->event) {
            // A bounded wait also catches programmatic cursor changes and
            // desktop switches that don't produce raw input or WGC frames.
            HANDLE events[] = {m_exitEvent, m_wake->event.get()};
            WaitForMultipleObjects(ARRAYSIZE(events), events, FALSE,
                                   m_settings.screenSharing ? 40 : 16);
            m_wake->pending = false;
            return;
        }
        if (m_waitForClock) {
            DWORD result = m_waitForClock(1, &m_exitEvent, 100);
            if (result != WAIT_FAILED) {
                return;
            }
        } else {
            // It isn't documented to wait if there's nothing to compose.
            LARGE_INTEGER before, after;
            QueryPerformanceCounter(&before);
            HRESULT hr = DwmFlush();
            QueryPerformanceCounter(&after);
            if (SUCCEEDED(hr)) {
                if ((after.QuadPart - before.QuadPart) * 2000 <
                    m_frequency.QuadPart) {
                    Sleep(3);
                }
                return;
            }
        }
        Sleep(16);
    }

    DWORD WindowBand(HWND window) const {
        DWORD band = 1;  // ZBID_DESKTOP
        if (m_getWindowBand) {
            m_getWindowBand(window, &band);
        }
        return band;
    }

    // Start, notifications and the like are above all normal topmost windows.
    bool IsUnderSystemWindow(POINT pt) const {
        HWND window = GetAncestor(WindowFromPoint(pt), GA_ROOT);
        return window && WindowBand(window) > 1;
    }

    // Menus, tooltips and other topmost windows open above ours.
    void StayOnTop() {
        HWND window = m_window;
        for (int i = 0; i < 24; i++) {
            window = GetWindow(window, GW_HWNDPREV);
            if (!window) {
                return;
            }
            if (IsWindowVisible(window) && WindowBand(window) == m_windowBand) {
                SetWindowPos(m_window, HWND_TOPMOST, 0, 0, 0, 0,
                             SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                                 SWP_NOOWNERZORDER | SWP_NOSENDCHANGING);
                return;
            }
        }
    }

    bool IsFullscreen() const {
        QUERY_USER_NOTIFICATION_STATE state;
        if (SUCCEEDED(SHQueryUserNotificationState(&state)) &&
            state == QUNS_RUNNING_D3D_FULL_SCREEN) {
            return true;
        }
        HWND window = GetForegroundWindow();
        if (!window || WindowBand(window) > 1 || window == GetShellWindow() ||
            (GetWindowLongW(window, GWL_STYLE) & WS_THICKFRAME)) {
            return false;
        }
        WCHAR name[32] = L"";
        GetClassNameW(window, name, ARRAYSIZE(name));
        if (wcscmp(name, L"WorkerW") == 0 || wcscmp(name, L"Progman") == 0) {
            return false;
        }
        RECT rect;
        MONITORINFO mi{sizeof(mi)};
        return GetWindowRect(window, &rect) &&
               GetMonitorInfoW(
                   MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST), &mi) &&
               rect.left <= mi.rcMonitor.left && rect.top <= mi.rcMonitor.top &&
               rect.right >= mi.rcMonitor.right &&
               rect.bottom >= mi.rcMonitor.bottom;
    }

    float TargetScale(HMONITOR monitor) const {
        float scale = m_settings.size;
        UINT dpiX, dpiY;
        if (m_settings.scaleWithDpi &&
            SUCCEEDED(
                GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpiX, &dpiY))) {
            scale *= dpiX / 96.0f;
        }
        return std::min(scale, 640.0f);
    }

    bool EnsureRenderer(HMONITOR monitor) {
        if (m_displayChanged.exchange(false)) {
            SetVisibility(Visibility::Hidden);
            m_renderer = nullptr;
            m_measured = nullptr;
            FitWindow();
        }
        if (m_renderer && m_renderer->Find(monitor)) {
            return true;
        }
        ULONGLONG now = GetTickCount64();
        if (now < m_rendererRetryAt) {
            return false;
        }
        // Starting takes a moment, and there's no glass meanwhile.
        SetVisibility(Visibility::Hidden);
        m_renderer = nullptr;
        auto renderer = std::make_unique<Renderer>();
        HRESULT hr = renderer->Init(m_window, monitor, m_settings.screenSharing, m_wake);
        if (FAILED(hr)) {
            Wh_Log(L"Can't start drawing: 0x%08X", hr);
            m_rendererRetryAt = now + 2000;
            return false;
        }
        m_motion.opacity = 0;
        m_renderer = std::move(renderer);
        return true;
    }

    static bool IsCenteredCursor(HCURSOR cursor) {
        ICONINFO info{};
        if (!GetIconInfo(cursor, &info)) {
            return false;
        }
        BITMAP bitmap{};
        bool centered = info.hbmColor &&
                        GetObjectW(info.hbmColor, sizeof(bitmap), &bitmap) &&
                        bitmap.bmWidth == bitmap.bmHeight &&
                        std::abs((LONG)info.xHotspot * 2 - bitmap.bmWidth) <= 2 &&
                        std::abs((LONG)info.yHotspot * 2 - bitmap.bmHeight) <= 2;
        if (info.hbmColor) {
            DeleteObject(info.hbmColor);
        }
        if (info.hbmMask) {
            DeleteObject(info.hbmMask);
        }
        return centered;
    }

    Shape AutoScrollShape(Shape shape, const CURSORINFO& ci, ULONGLONG now) {
        ULONGLONG click = m_middleClick.exchange(0);
        if (click) {
            m_autoScrollWindow = GetForegroundWindow();
            m_autoScrollOrigin = ci.ptScreenPos;
            m_autoScrollUntil = click + 400;
            m_autoScrollCursor = nullptr;
        }
        if (!m_autoScrollWindow) {
            return shape;
        }
        if (GetForegroundWindow() != m_autoScrollWindow ||
            (m_autoScrollUntil && now > m_autoScrollUntil)) {
            m_autoScrollWindow = nullptr;
            return shape;
        }
        if (shape != Shape::Count) {
            if (m_autoScrollCursor) {
                m_autoScrollWindow = nullptr;
            }
            return shape;
        }

        // Browsers switch custom cursor handles as the scroll direction changes.
        if (ci.hCursor != m_autoScrollCursor) {
            if (!IsCenteredCursor(ci.hCursor)) {
                m_autoScrollWindow = nullptr;
                return shape;
            }
            m_autoScrollCursor = ci.hCursor;
            m_autoScrollUntil = 0;
            LONG dx = ci.ptScreenPos.x - m_autoScrollOrigin.x;
            LONG dy = ci.ptScreenPos.y - m_autoScrollOrigin.y;
            if (std::max(std::abs(dx), std::abs(dy)) <= 8) {
                m_autoScrollShape = Shape::AutoScroll;
            } else if (std::abs(dx) > std::abs(dy)) {
                m_autoScrollShape = dx < 0 ? Shape::ScrollLeft : Shape::ScrollRight;
            } else {
                m_autoScrollShape = dy < 0 ? Shape::ScrollUp : Shape::ScrollDown;
            }
        }
        return m_autoScrollShape;
    }

    bool UpdateScroll(ULONGLONG now, float dt, bool visible) {
        int wheel = m_wheel.exchange(0);
        bool active = m_scrollX.x != 0 || m_scrollY.x != 0;
        if (!visible || !m_settings.scrollEffect) {
            m_scrollX = m_scrollY = {};
            m_scrollTarget = {};
            return active;
        }

        if (wheel) {
            float stretch = wheel > 0 ? 0.42f : -0.42f;
            m_scrollTarget = std::abs(wheel) == 2 ? V2{stretch, 0} : V2{0, stretch};
            m_scrollUntil = now + 85;
        } else if (now >= m_scrollUntil) {
            m_scrollTarget = {};
            if (m_scrollX.IsAt(0, 0.001f) && m_scrollY.IsAt(0, 0.001f)) {
                m_scrollX = m_scrollY = {};
                return active;
            }
        }

        int steps = std::max(1, (int)std::ceil(dt / 0.004f));
        for (int i = 0; i < steps; i++) {
            m_scrollX.Step(m_scrollTarget.x, 1500, 65, dt / steps);
            m_scrollY.Step(m_scrollTarget.y, 1500, 65, dt / steps);
        }
        return true;
    }

    void Tick() {
        m_idle = false;
        LARGE_INTEGER qpc;
        QueryPerformanceCounter(&qpc);
        float dt = (float)(qpc.QuadPart - m_lastTick.QuadPart) /
                   (float)m_frequency.QuadPart;
        dt = std::clamp(dt, 0.0005f, 0.05f);
        m_lastTick = qpc;
        double time =
            (double)(qpc.QuadPart - m_start.QuadPart) / m_frequency.QuadPart;

        bool redraw = m_settingsChanged.exchange(false);
        if (redraw) {
            Settings settings = LoadSettings();
            if (settings.screenSharing != m_settings.screenSharing) {
                SetVisibility(Visibility::Hidden);
                m_renderer = nullptr;
                DWORD affinity = settings.screenSharing ? WDA_NONE : WDA_EXCLUDEFROMCAPTURE;
                if (!SetWindowDisplayAffinity(m_window, affinity)) {
                    Wh_Log(L"Could not switch capture mode: %u", GetLastError());
                    settings.screenSharing = m_settings.screenSharing;
                }
            }
            m_settings = settings;
            m_shake.Reset();
            m_typing.Reset();
        }

        ULONGLONG now = GetTickCount64();
        if (now >= m_fullscreenCheckAt) {
            m_fullscreenCheckAt = now + 250;
            m_fullscreen = m_settings.pauseInFullscreen && IsFullscreen();
        }

        // Never retain a pointer on a secure desktop or during touch input.
        CURSORINFO ci{sizeof(ci)};
        bool known = GetCursorInfo(&ci);
        bool showing = known && (ci.flags & CURSOR_SHOWING) &&
                       !(ci.flags & CURSOR_SUPPRESSED) && ci.hCursor;
        POINT cursor = known ? ci.ptScreenPos : m_cursor;
        bool moved = cursor.x != m_cursor.x || cursor.y != m_cursor.y;

        bool glass = showing && !m_fullscreen;
        Shape shape = Shape::Count;
        if (glass) {
            shape = ShapeForCursor(ci.hCursor, m_settings.style);
            shape = AutoScrollShape(shape, ci, now);
            // Apps can swap cursors for a moment while the mouse moves.
            m_foreignTicks = shape == Shape::Count ? m_foreignTicks + 1 : 0;
            if (m_foreignTicks > 1 ||
                (m_foreignTicks == 1 && m_motion.opacity == 0)) {
                glass = false;
            }
        }
        const bool lens = m_settings.style == Style::Lens;
        if (glass && !lens && !m_canHide) {
            glass = false;
        }
        const Visibility previous = m_visibility.load();
        bool masked = previous == Visibility::GlassOnly || previous == Visibility::GlassForCapture;
        auto typing = TypingCursor::Action::Follow;
        if (masked && known && !m_fullscreen && !lens && m_canHide && !(ci.flags & CURSOR_SUPPRESSED)) {
            typing = m_typing.Update(showing, showing ? shape : m_motion.to, cursor,
                                     m_mouseTime, m_buttonTime, now);
        } else {
            m_typing.Reset();
        }
        if (typing == TypingCursor::Action::Hold) {
            shape = m_motion.to;
            glass = true;
        } else if (typing == TypingCursor::Action::Hide) {
            glass = false;
        }
        if ((glass || typing == TypingCursor::Action::Hide) && !m_uiAccessBand) {
            if (moved || now >= m_bandCheckAt) {
                m_bandCheckAt = now + 60;
                m_underSystem = IsUnderSystemWindow(cursor);
            }
            if (m_underSystem) {
                m_typing.Reset();
                typing = TypingCursor::Action::Follow;
                glass = false;
            }
        }

        if (m_fullscreen) {
            UpdateScroll(now, dt, false);
            m_shake.Reset();
            // Nothing of ours should be on the screen of a game.
            SetVisibility(Visibility::Hidden);
            if (m_renderer) {
                m_renderer->Clear();
                m_renderer->StopCapture();
            }
            m_motion.opacity = 0;
            m_trail.Clear();
            m_cursor = cursor;
            WaitForSingleObject(m_exitEvent, 50);
            return;
        }
        HMONITOR monitor = MonitorFromPoint(cursor, MONITOR_DEFAULTTONEAREST);
        if (!EnsureRenderer(monitor)) {
            SetVisibility(Visibility::Hidden);
            m_cursor = cursor;
            return;
        }

        // Windows accepts a hidden HWND in SetWindowExclusionList but can
        // still capture it when it becomes visible. Show the empty overlay first.
        bool sharingCapture = m_settings.screenSharing && m_settings.liveSharingGlass;
        if (sharingCapture && glass &&
            (m_visibility.load() == Visibility::Hidden || m_windowHidden.load())) {
            m_renderer->StopCapture();
            m_renderer->Clear();
            SetVisibility(Visibility::WithCursor);
            m_motion.opacity = 0;
            m_cursor = cursor;
            return;
        }

        bool visible = glass;
        const float scale = TargetScale(monitor);
        if (monitor != m_measured) {
            m_measured = monitor;
            m_pixelsPerCm = PixelsPerCm(monitor);
        }
        if (visible && m_motion.opacity == 0) {
            // Coming back: don't animate what happened in the meantime.
            m_motion.Rest(scale);
            m_motion.from = m_motion.to = shape;
            m_trail.Clear();
            m_speed = 0;
            moved = false;
        }

        ShakePose shake;
        if (visible && m_settings.shakeToFind) {
            shake = m_shake.Update(cursor, (ULONGLONG)(time * 1000), m_settings, scale);
        } else {
            m_shake.Reset();
        }
        redraw |= shake != m_motion.shake;
        m_motion.shake = shake;

        bool translucent = m_settings.screenSharing && !sharingCapture;
        if (!translucent && (visible || m_motion.opacity > 0)) {
            redraw |= m_renderer->Capture(
                Renderer::Area(cursor, std::max(scale, m_motion.Scale())));
            Screen* screen = m_renderer->Find(monitor);
            translucent = m_settings.screenSharing && !screen->complete;
            if (!screen->complete && !translucent) {
                visible = false;
            }
        } else {
            m_renderer->StopCapture();
        }

        if (visible && typing == TypingCursor::Action::Resume) {
            // The previous frame may have cleared the entire overlay.
            m_motion.opacity = 1;
            redraw = true;
        }
        redraw |= UpdateScroll(now, dt, visible);
        if (visible && shape != Shape::Count) {
            m_motion.SetShape(shape);
        }
        bool pressed =
            m_settings.clickEffect && ((GetAsyncKeyState(VK_LBUTTON) |
                                        GetAsyncKeyState(VK_RBUTTON) |
                                        GetAsyncKeyState(VK_MBUTTON)) &
                                       0x8000);
        V2 velocity{0, 0};
        if (moved) {
            velocity = V2{(float)(cursor.x - m_cursor.x),
                          (float)(cursor.y - m_cursor.y)} *
                       (1 / (dt * scale));
        }
        redraw |= moved || m_renderer->TrimDue(now) || !m_motion.IsResting(scale, pressed, visible) ||
                  GetShapeInfo(m_motion.to).busyRadius > 0;
        m_motion.Step(dt, scale, velocity, m_settings.wobble, pressed, visible);
        m_cursor = cursor;

        // In cm/s, evened out over a few ms, as mouse reports aren't even.
        m_speed += (Len(velocity) * scale / m_pixelsPerCm - m_speed) *
                   (1 - std::exp(-dt / 0.018f));
        if (m_settings.motionBlur) {
            float strength =
                m_settings.drawSpeed > 0
                    ? SmoothStep(m_settings.drawSpeed * 0.5f,
                                 m_settings.drawSpeed, m_speed)
                    : 1.0f;
            m_trail.Add(cursor, time, strength, m_settings.trailSeconds);
        } else {
            m_trail.Clear();
        }

        HRESULT hr = S_OK;
        if (m_motion.opacity <= 0) {
            m_blurred = false;
            hr = m_renderer->Clear();
        } else if (redraw || m_blurred) {
            StayOnTop();
            GlassConstants constants{};
            FillConstants(constants, m_settings, m_motion,
                          (float)std::fmod(time, 1000.0));
            constants.noBackground = translucent;
            // Stretch away from the opposite edge of the current shape.
            float stretch[] = {m_scrollX.x, m_scrollY.x};
            for (int i = 0; i < 2; i++) {
                float amount = std::fabs(stretch[i]);
                float inverse = 1 / (1 + amount);
                constants.scroll[i] = inverse;
                constants.scroll[i + 2] =
                    (constants.center[i] * amount - stretch[i] * 0.45f) * inverse;
            }
            float extent = 1 + std::max(std::fabs(m_scrollX.x), std::fabs(m_scrollY.x));
            RECT area = Renderer::Area(cursor, constants.scale * extent);
            RECT trail = m_trail.Fill(constants, time, m_settings.trailOpacity,
                                      m_settings.trailSeconds);
            area.left += trail.left;
            area.top += trail.top;
            area.right += trail.right;
            area.bottom += trail.bottom;
            constants.head = 1;
            if (constants.pathCount > 0 && m_settings.hideWhenFast &&
                !lens && shake == ShakePose{}) {
                // Not completely, so that it can always be seen where it is.
                constants.head -=
                    0.7f * SmoothStep(m_settings.hideSpeed,
                                      m_settings.hideSpeed * 1.5f, m_speed);
            }
            hr = m_renderer->Draw(cursor, area, m_windowOrigin, constants,
                                  m_motion.from, m_motion.to);
            // Draw once more after the trail fades to clear the surface.
            m_blurred = constants.pathCount > 0;
        } else if (now >= m_topCheckAt) {
            m_topCheckAt = now + 100;
            StayOnTop();
        }
        if (FAILED(hr)) {
            // The driver was updated or restarted, for example.
            Wh_Log(L"Drawing failed: 0x%08X", hr);
            SetVisibility(Visibility::Hidden);
            m_renderer = nullptr;
            m_rendererRetryAt = now + 500;
            m_motion.opacity = 0;
            return;
        }

        // Keep the native pointer until the glass has faded in.
        m_idle = !redraw && !m_blurred && shake == ShakePose{} && m_foreignTicks != 1;
        bool replaceCursor = visible && !lens && m_motion.opacity >= 0.5f;
        if (typing == TypingCursor::Action::Hide) {
            // Keep the existing mask while the glass fades out and capture stops.
            SetVisibility(previous);
        } else if (!replaceCursor) {
            SetVisibility(Visibility::WithCursor);
        } else if (m_settings.screenSharing && m_settings.hideDuplicatePointer) {
            SetVisibility(Visibility::GlassForCapture);
        } else {
            SetVisibility(Visibility::GlassOnly);
        }
    }

    HANDLE m_exitEvent;
    std::atomic<bool>& m_settingsChanged;
    std::shared_ptr<RenderWake> m_wake = std::make_shared<RenderWake>();
    bool m_rawInput = false;
    bool m_idle = false;
    Settings m_settings{};
    HWND m_window = nullptr;
    POINT m_windowOrigin{};
    std::atomic<bool> m_windowHidden{true};
    std::atomic<bool> m_displayChanged{false};
    std::atomic<Visibility> m_visibility{Visibility::Hidden};
    std::atomic<ULONGLONG> m_lastFrame{0};
    std::unique_ptr<Renderer> m_renderer;
    ULONGLONG m_rendererRetryAt = 0;
    SystemCursor m_systemCursor;
    bool m_canHide = false;
    TypingCursor m_typing;
    std::atomic<DWORD> m_mouseTime{0};
    std::atomic<DWORD> m_buttonTime{0};
    std::atomic<ULONGLONG> m_middleClick{0};
    HWND m_autoScrollWindow = nullptr;
    POINT m_autoScrollOrigin{};
    ULONGLONG m_autoScrollUntil = 0;
    HCURSOR m_autoScrollCursor = nullptr;
    Shape m_autoScrollShape = Shape::AutoScroll;
    std::atomic<int> m_wheel{0};
    Spring m_scrollX, m_scrollY;
    V2 m_scrollTarget{};
    ULONGLONG m_scrollUntil = 0;
    ShakeGesture m_shake;
    GlassMotion m_motion;
    Trail m_trail;
    bool m_blurred = false;     // The last picture had motion blur.
    float m_speed = 0;          // cm/s
    float m_pixelsPerCm = 38;   // Of the monitor `m_measured`.
    HMONITOR m_measured = nullptr;
    POINT m_cursor{};
    int m_foreignTicks = 0;
    DWORD m_windowBand = 1;
    bool m_uiAccessBand = false;
    bool m_underSystem = false;
    ULONGLONG m_bandCheckAt = 0;
    ULONGLONG m_topCheckAt = 0;
    bool m_fullscreen = false;
    ULONGLONG m_fullscreenCheckAt = 0;
    LARGE_INTEGER m_frequency{}, m_start{}, m_lastTick{};
    BOOL(WINAPI* m_getWindowBand)(HWND, DWORD*) = nullptr;
    DWORD(WINAPI* m_waitForClock)(UINT, const HANDLE*, DWORD) = nullptr;
};

////////////////////////////////////////////////////////////////////////////////
// Mod

HANDLE g_exitEvent;
HANDLE g_thread;
std::atomic<bool> g_settingsChanged;

DWORD WINAPI OverlayThread(LPVOID) {
    Overlay overlay(g_exitEvent, g_settingsChanged);
    overlay.Run();
    return 0;
}

BOOL WhTool_ModInit() {
    Wh_Log(L">");
    SystemCursor::Recover();
    g_exitEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_exitEvent) {
        return FALSE;
    }
    g_thread = CreateThread(nullptr, 0, OverlayThread, nullptr, 0, nullptr);
    if (!g_thread) {
        CloseHandle(g_exitEvent);
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L">");
    g_settingsChanged = true;
}

void WhTool_ModUninit() {
    Wh_Log(L">");
    SetEvent(g_exitEvent);
    if (WaitForSingleObject(g_thread, 5000) != WAIT_OBJECT_0) {
        Wh_Log(L"The overlay thread doesn't respond");
        SystemCursor::ForceShow();
        return;
    }
    CloseHandle(g_thread);
    CloseHandle(g_exitEvent);
}

////////////////////////////////////////////////////////////////////////////////
#if !__has_include(<windhawk_tool_mod.h>)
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
#endif
