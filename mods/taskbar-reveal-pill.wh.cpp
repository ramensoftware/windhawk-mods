// ==WindhawkMod==
// @id              taskbar-reveal-pill
// @name            Taskbar Reveal Pill
// @name:ru-RU      Taskbar Reveal Pill — полоска панели задач
// @description     Show the Windows 11 taskbar by clicking or hovering over a bar on each monitor, with an optional input language badge on secondary displays.
// @description:ru-RU Вызов панели задач Windows 11 щелчком или наведением на полоску. Можно включить индикатор языка на дополнительных экранах.
// @version         1.8.0
// @author          Rival
// @github          https://github.com/Tri3XFox
// @license         MIT
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lgdi32 -ldwmapi -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Reveal Pill

One shared style by default, independent taskbar toggles and an optional
input language indicator on secondary displays (off by default).

По умолчанию стиль общий, панели открываются независимо. Индикатор языка
на дополнительных экранах включается по желанию и по умолчанию выключен.

![Styles and input languages / Стили и языки ввода](https://raw.githubusercontent.com/Tri3XFox/windhawk-mods/9ad040d206bcdacb1e5982b1569e58c12c145732/taskbar-reveal-pill/preview-1.6.png)

## English

**Windows 11 x64, bottom taskbar.** Turn on **Settings → Personalization →
Taskbar → Taskbar behaviors → Automatically hide the taskbar**. To use the
pill on other displays, also enable **Show my taskbar on all displays**.
The taskbar appears over your windows without shrinking their work area.

- **Click:** click the pill to open the taskbar. It stays open until you click
  the pill again. You can keep the pill at the bottom or move it above the
  open taskbar. If the pill overlaps icons, select “Click · move the bar above”.
- **Hover:** point at the pill to reveal the taskbar. Windows handles hiding.
- **Windows default:** no pill on that display.

Choose **Bar style** for all displays. For a different look on one monitor,
enable **Customize individual displays**, select its number and change only
the options you need. Display 1 is primary; the others are numbered from 2,
left to right, then top to bottom. The last entry for a number wins.
Switching off individual settings restores the common look without erasing
the entries. Sizes are in pixels at 100% scaling.

**Custom…** reveals size, corners, transparency and color. You can choose
a color or enter a value such as `#36C5FF`. The 0–100 range adjusts
only the corners, up to 35% of the thickness. Use -1 for a capsule.
Presets replace width, thickness, color, transparency and corners without
overwriting your manual values. Switching back to Manual restores them.

**Input language:** a click-through badge follows the open secondary taskbar.
The three-letter code comes from the focused app's keyboard layout, not
the Windows UI language. Adjust its offsets to fit your taskbar theme. This is an indicator,
not a layout switcher.

**Advanced settings → Click area** adds a small margin around the bar without
changing its appearance. Clicks inside this margin do not reach windows below.
Set it to 0 for the original shape. **Show the bar only at the bottom edge**
lets you reveal just the bar by touching the bottom edge of that monitor.
Click to open the taskbar, then click the bar again to close it. Once closed,
the bar disappears when you move away. Hover activation is unchanged.

In click mode, clicks on the pill do not reach the app beneath it. A click closes an already visible taskbar even when Windows opened
it. Keyboard shortcuts can still reveal it. A notification may not reveal it
while the pointer rests on the exposed edge. Turning off auto-hide hides the
pills, not the optional indicator.

**Why a separate mod?** [Fine tuning](https://windhawk.net/mods/taskbar-auto-hide-keyboard-only)
controls how Windows reveals the taskbar; [Custom activation area](https://windhawk.net/mods/taskbar-auto-hide-custom-activation-area)
limits edge hover. This mod provides a persistent, visible control for each
taskbar. One click on the same target both pins and releases that display's
taskbar. The target has its own geometry, color, placement and full-screen
behavior. Use one activation mod at a time.

**Optional:** with the FluentGlass theme in Windows 11 Taskbar Styler, set
the style constant `BottomGap` to at least the bottom offset plus the pill
thickness plus 4. For example, use `BottomGap=24` for a 10 px offset and a
10 px pill. The mod does not change your theme or Windows settings.

Tested on Windows 11 build 26300.10253 with two displays. This mod uses
internal Explorer symbols, which may change after Windows updates.
Disable the mod to return to Windows' normal auto-hide behavior.

## Русский

**Windows 11 x64, панель задач внизу.** Включите «Параметры → Персонализация →
Панель задач → Поведение панели задач → Автоматически скрывать панель задач».
Для других экранов включите показ панели задач на всех дисплеях.
Панель открывается поверх окон, не уменьшая их рабочую область.

- **Щелчок:** нажмите на полоску, чтобы открыть панель, и ещё раз, чтобы закрыть.
  Полоску можно оставить внизу или переместить над открытой панелью.
  Если полоска перекрывает значки, выберите «Щелчок · полоска над панелью».
- **Наведение:** подведите указатель к полоске. Скрытием панели управляет Windows.
- **Без полоски:** обычное поведение Windows на этом экране.

Выберите **«Стиль полоски»** для всех экранов. Чтобы изменить только второй,
включите **«Настроить экраны отдельно»**, оставьте номер 2 и выберите стиль.
«Как на всех экранах» сохраняет общую настройку. Экран 1 — основной, остальные
нумеруются с 2 слева направо, при совпадении — сверху вниз. Если номер
повторяется, используется последняя запись. Выключение индивидуальных настроек
не удаляет записи. Панели по-прежнему открываются независимо.

**«Вручную…»** открывает размер, скругление, прозрачность и цвет.
Цвет можно выбрать в палитре или ввести, например `#36C5FF`.
Значения 0–100 плавно скругляют только углы
(до 35% толщины), −1 даёт капсулу. Готовый стиль задаёт ширину, толщину,
цвет, прозрачность и углы. Вернитесь в ручной режим, чтобы восстановить свои
значения. Режим вызова и положение полоски от стиля не зависят.

**Язык ввода:** рядом с открытой дополнительной панелью отображается раскладка
активного окна. Индикатор пропускает щелчки и не переключает язык. Его положение
можно подстроить под тему панели.

**Дополнительные настройки → Запас для щелчка** расширяет область нажатия
вокруг полоски без изменения её размера. При 0 нажимается только сама полоска.
Если включить **«Скрывать полоску до наведения на нижний край»**, в режиме
щелчка подведите указатель к низу нужного экрана. Появится только полоска.
Панель по-прежнему открывается и закрывается щелчком. После закрытия отведите
указатель — полоска исчезнет. На режим «Наведение» это не влияет.

Полоска перехватывает щелчки в своей области. Щелчок закроет видимую панель,
даже если её открыла Windows. Вызов с клавиатуры сохраняется. Уведомление
может не открыть панель, пока указатель находится у её скрытого края.
Без автоскрытия полоски исчезнут, а включённый индикатор языка останется.

**Отличие от других модов:** вместо невидимой зоны у края экрана или сочетания
клавиш у каждой панели есть собственная видимая кнопка для закрепления и
скрытия. Её положение, цвет и форму можно настроить. Не включайте одновременно
другие моды, меняющие способ вызова панели.

**Необязательно:** для темы FluentGlass в Windows 11 Taskbar Styler задайте
константу `BottomGap` не меньше суммы отступа снизу, толщины полоски и 4 пикселей.
Пример для отступа 10 и толщины 10: `BottomGap=24`.
Мод не меняет тему и настройки Windows.

Проверено на Windows 11, сборка 26300.10253, с двумя экранами. После обновления
Windows внутренние функции Проводника могут измениться. Для возврата к обычному
автоскрытию отключите мод.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- mainMode: click
  $name: Activation
  $name:ru-RU: Как открывать панель
  $options:
    - click: Click · keep the bar below
    - above: Click · move the bar above
    - hover: Hover
    - native: Windows default (no bar)
  $options:ru-RU:
    - click: Щелчок · полоска снизу
    - above: Щелчок · полоска над панелью
    - hover: Наведение
    - native: Без полоски (Windows)
- sharedPreset: line
  $name: Bar style
  $name:ru-RU: Стиль полоски
  $options:
    - line: Silver line · 320 × 4
    - frost: Frost · 240 × 8
    - slate: Graphite · 280 × 10
    - surf: Lagoon · 210 × 7
    - peach: Apricot · 188 × 9
    - classic: Pearl capsule · 164 × 6
    - manual: Custom…
  $options:ru-RU:
    - line: Серебряная нить · 320 × 4
    - frost: Иней · 240 × 8
    - slate: Графит · 280 × 10
    - surf: Лагуна · 210 × 7
    - peach: Абрикос · 188 × 9
    - classic: Жемчужная капсула · 164 × 6
    - manual: Вручную…
- sharedWidth: 260
  $name: Width (px)
  $name:ru-RU: Ширина, пикс.
  #! $showIf: {sharedPreset: manual}
  #! $min: 48
  #! $max: 800
  #! $format: slider
- height: 5
  $name: Thickness (px)
  $name:ru-RU: Толщина, пикс.
  #! $showIf: {sharedPreset: manual}
  #! $min: 2
  #! $max: 16
  #! $format: slider
- sharedRadius: 55
  $name: Corners
  $name:ru-RU: Скругление углов
  #! $showIf: {sharedPreset: manual}
  #! $min: -1
  #! $max: 100
  #! $format: slider
  $description: "0 = square, 100 = soft corners, −1 = capsule."
  $description:ru-RU: "0 — прямые углы, 100 — мягкие углы, −1 — капсула."
- sharedTransparency: 22
  $name: Transparency (%)
  $name:ru-RU: Прозрачность, %
  #! $showIf: {sharedPreset: manual}
  #! $min: 0
  #! $max: 95
  #! $format: slider
- tone: light
  $name: Color
  $name:ru-RU: Цвет
  #! $showIf: {sharedPreset: manual}
  $options:
    - light: Light
    - dark: Dark
    - accent: Windows accent
    - custom: Pick a color…
  $options:ru-RU:
    - light: Светлый
    - dark: Тёмный
    - accent: Акцент Windows
    - custom: Выбрать цвет…
- manualColor: "#F7F9FF"
  $name: Custom color
  $name:ru-RU: Свой цвет
  #! $showIf: {tone: custom}
  #! $format: colorRgb
- mainGap: 5
  $name: Bottom offset (px)
  $name:ru-RU: Отступ снизу, пикс.
  #! $min: 0
  #! $max: 16
  #! $format: slider
- showLanguage: false
  $name: Show input language on secondary displays
  $name:ru-RU: Язык ввода на дополнительных экранах
- perDisplay: false
  $name: Customize individual displays
  $name:ru-RU: Настроить экраны отдельно
- displays:
  - - display: 2
      $name: Display number
      $name:ru-RU: Номер экрана
      #! $min: 1
      #! $max: 64
      $description: "1 is primary. Other displays are numbered from 2, left to right."
      $description:ru-RU: "1 — основной, 2 — второй. Остальные — слева направо."
    - mode: same
      $name: Activation
      $name:ru-RU: Как открывать панель
      $options:
        - same: Use shared setting
        - click: Click · keep the bar below
        - above: Click · move the bar above
        - hover: Hover
        - native: Windows default (no bar)
      $options:ru-RU:
        - same: Как на всех экранах
        - click: Щелчок · полоска снизу
        - above: Щелчок · полоска над панелью
        - hover: Наведение
        - native: Без полоски (Windows)
    - preset: same
      $name: Bar style
      $name:ru-RU: Стиль полоски
      $options:
        - same: Use shared setting
        - line: Silver line · 320 × 4
        - frost: Frost · 240 × 8
        - slate: Graphite · 280 × 10
        - surf: Lagoon · 210 × 7
        - peach: Apricot · 188 × 9
        - classic: Pearl capsule · 164 × 6
        - manual: Custom…
      $options:ru-RU:
        - same: Как на всех экранах
        - line: Серебряная нить · 320 × 4
        - frost: Иней · 240 × 8
        - slate: Графит · 280 × 10
        - surf: Лагуна · 210 × 7
        - peach: Абрикос · 188 × 9
        - classic: Жемчужная капсула · 164 × 6
        - manual: Вручную…
    - width: 260
      $name: Width (px)
      $name:ru-RU: Ширина, пикс.
      #! $showIf: {preset: manual}
      #! $min: 48
      #! $max: 800
      #! $format: slider
    - height: 5
      $name: Thickness (px)
      $name:ru-RU: Толщина, пикс.
      #! $showIf: {preset: manual}
      #! $min: 2
      #! $max: 16
      #! $format: slider
    - radius: 55
      $name: Corners
      $name:ru-RU: Скругление углов
      #! $showIf: {preset: manual}
      #! $min: -1
      #! $max: 100
      #! $format: slider
      $description: "0 = square, 100 = soft corners, −1 = capsule."
      $description:ru-RU: "0 — прямые углы, 100 — мягкие углы, −1 — капсула."
    - transparency: 22
      $name: Transparency (%)
      $name:ru-RU: Прозрачность, %
      #! $showIf: {preset: manual}
      #! $min: 0
      #! $max: 95
      #! $format: slider
    - tone: light
      $name: Color
      $name:ru-RU: Цвет
      #! $showIf: {preset: manual}
      $options:
        - light: Light
        - dark: Dark
        - accent: Windows accent
        - custom: Pick a color…
      $options:ru-RU:
        - light: Светлый
        - dark: Тёмный
        - accent: Акцент Windows
        - custom: Выбрать цвет…
    - manualColor: "#F7F9FF"
      $name: Custom color
      $name:ru-RU: Свой цвет
      #! $showIf: {tone: custom}
      #! $format: colorRgb
    - offset: -1
      $name: Bottom offset (px)
      $name:ru-RU: Отступ снизу, пикс.
      #! $min: -1
      #! $max: 16
      #! $format: slider
      $description: "−1 uses the shared offset."
      $description:ru-RU: "−1 — как на всех экранах."
  $name: Display overrides
  $name:ru-RU: Индивидуальные настройки
  #! $showIf: {perDisplay: true}
- advanced: false
  $name: Advanced settings
  $name:ru-RU: Дополнительные настройки
- clickPadding: 4
  $name: Click area · extra pixels on each side
  $name:ru-RU: Запас для щелчка, пикс. с каждой стороны
  $description: "Click modes only. The bar stays the same size. Set 0 for the exact visible shape."
  $description:ru-RU: "Полоска не станет толще. 0 — щелчок только по видимой форме. Запас перехватывает щелчки по окнам под ним."
  #! $showIf: {advanced: true}
  #! $min: 0
  #! $max: 12
  #! $format: slider
- hidePill: false
  $name: Show the bar only at the bottom edge
  $name:ru-RU: Скрывать полоску до наведения на нижний край
  $description: "In click modes, move to the bottom edge to see the bar. Click it to open the taskbar. It stays visible while the taskbar is open."
  $description:ru-RU: "В режиме щелчка у нижнего края появляется только полоска. Щелчок открывает панель. Пока панель открыта, полоска остаётся видна."
  #! $showIf: {advanced: true}
- guard: true
  $name: Hide in full-screen apps
  $name:ru-RU: Скрывать в полноэкранных приложениях
  #! $showIf: {advanced: true}
- languageX: 0
  $name: Language badge · horizontal offset (px)
  $name:ru-RU: Язык · сдвиг вправо, пикс.
  #! $showIf: {advanced: true, showLanguage: true}
  #! $min: -2000
  #! $max: 2000
- languageY: 0
  $name: Language badge · vertical offset (px)
  $name:ru-RU: Язык · сдвиг вниз, пикс.
  #! $showIf: {advanced: true, showLanguage: true}
  #! $min: -120
  #! $max: 120
- delay: 50
  $name: Hover · delay (ms)
  $name:ru-RU: Наведение · задержка, мс
  #! $showIf: {advanced: true}
  #! $min: 0
  #! $max: 1000
  #! $format: slider
- trigger: 12
  $name: Hover · target height (px)
  $name:ru-RU: Наведение · высота зоны, пикс.
  #! $showIf: {advanced: true}
  #! $min: 1
  #! $max: 36
  #! $format: slider
- onlyPill: true
  $name: Hover · only over the bar
  $name:ru-RU: Наведение · только на полоску
  #! $showIf: {advanced: true}
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <memory>
#include <string>
#include <string_view>
#include <algorithm>
#include <atomic>
#include <mutex>
#include <unordered_map>
#include <vector>

// The tray and ViewCoordinator entry points follow the techniques used in
// m417z's taskbar-auto-hide-when-maximized and
// taskbar-auto-hide-custom-activation-area. Secondary tray identities are
// opaque keys, never dereferenced after a call.
namespace {
enum class Mode { Click, Hover, Native };
struct Style {
  int width, height, radius, alpha;
  COLORREF customColor;
  bool operator==(const Style&) const = default;
};
struct Screen {
  Mode mode;
  int gap;
  bool bottom;
  Style style;
};
using DisplayOverrides = std::unordered_map<size_t, Screen>;
struct Config {
  Screen common;
  std::shared_ptr<const DisplayOverrides> overrides;
  int trigger, delay, clickPadding;
  bool hidePill;
  bool showLanguage;
  int languageX, languageY;
  bool onlyPill, fullscreenGuard, useAccent;
  COLORREF color;
} cfg;
// Only the overlay thread publishes changes. Tray callbacks read a copy
// under the lock; never hold it during calls into Explorer or user32.
std::mutex settingsLock;
Config pending;
std::atomic<bool> settingsPending{false};
Config settingsSnapshot() {
  std::lock_guard lock(settingsLock);
  return cfg;
}
constexpr wchar_t kClass[] = L"Rival.TaskbarRevealPill";
UINT reveal;
HANDLE stopEvent, updateEvent, worker;
std::atomic<bool> active{false};
HMODULE taskbarModule;

bool isPrimary(HWND bar) {
  wchar_t cls[48]{};
  GetClassName(bar, cls, ARRAYSIZE(cls));
  return !wcscmp(cls, L"Shell_TrayWnd");
}
// A secondary display's position can change after reconnecting a monitor.
// Keep this ordering separate from per-taskbar pin and activation state.
std::vector<HWND> secondaryOrder;
void updateDisplayOrder(const std::vector<HWND>& bars) {
  struct Display { HWND bar; LONG x, y; };
  std::vector<Display> displays;
  for (HWND bar : bars) {
    if (isPrimary(bar)) continue;
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (GetMonitorInfo(MonitorFromWindow(bar, MONITOR_DEFAULTTONEAREST), &mi))
      displays.push_back({bar, mi.rcMonitor.left, mi.rcMonitor.top});
  }
  std::sort(displays.begin(), displays.end(), [](const Display& a, const Display& b) {
    return a.x == b.x ? a.y < b.y : a.x < b.x;
  });
  std::vector<HWND> order;
  for (const auto& d : displays) order.push_back(d.bar);
  std::lock_guard lock(settingsLock);
  secondaryOrder.swap(order);
}
size_t secondaryIndex(HWND bar) {
  std::lock_guard lock(settingsLock);
  auto it = std::find(secondaryOrder.begin(), secondaryOrder.end(), bar);
  if (it == secondaryOrder.end()) return 0;
  return 2 + static_cast<size_t>(it - secondaryOrder.begin());
}
const Screen& screenFrom(HWND bar, const Config& config) {
  if (config.overrides) {
    size_t number = isPrimary(bar) ? 1 : secondaryIndex(bar);
    auto it = config.overrides->find(number);
    if (it != config.overrides->end()) return it->second;
  }
  return config.common;
}
Screen screenFor(HWND bar) {
  auto config = settingsSnapshot();
  return screenFrom(bar, config);
}
struct Zone {
  Style style;
  RECT hit, line, click, edge, monitor;
  bool hidden;
};
bool geometry(HWND bar, Zone& z) {
  const auto config = settingsSnapshot();
  const auto& screen = screenFrom(bar, config);
  RECT r;
  MONITORINFO mi{};
  mi.cbSize = sizeof(mi);
  if (!bar || !IsWindowVisible(bar) || !GetWindowRect(bar, &r) ||
      !GetMonitorInfo(MonitorFromWindow(bar, MONITOR_DEFAULTTONEAREST), &mi) ||
      screen.mode == Mode::Native)
    return false;
  auto& m = mi.rcMonitor;
  const int dpi = GetDpiForWindow(bar);
  auto px = [dpi](int x) { return MulDiv(x, dpi, 96); };
  if (!dpi || r.right - r.left < r.bottom - r.top ||
      r.top < m.bottom - (r.bottom - r.top) - px(8) || r.top > m.bottom + px(3))
    return false;
  z.hidden = r.top >= m.bottom - px(3);
  if (!z.hidden && screen.mode != Mode::Click) return false;
  z.style = screen.style;
  int w = std::min<int>(px(z.style.width), m.right - m.left);
  int x = m.left + (m.right - m.left - w) / 2;
  int y =
      (z.hidden || screen.bottom) ? m.bottom - px(screen.gap) : r.top - px(11);
  z.line = {x, y - px(z.style.height), x + w, y};
  z.monitor = m;
  z.edge = {m.left, m.bottom - px(3), m.right, m.bottom};
  z.click = z.line;
  if (screen.mode == Mode::Click && config.clickPadding > 0) {
    int pad = px(config.clickPadding);
    RECT bounds = z.line;
    InflateRect(&bounds, pad, pad);
    IntersectRect(&z.click, &bounds, &m);
  }
  z.hit = {x, std::min<LONG>(z.line.top, m.bottom - px(config.trigger)), x + w,
           m.bottom};
  return true;
}

bool covered(HWND bar) {
  if (!settingsSnapshot().fullscreenGuard) return false;
  HWND f = GetForegroundWindow();
  if (!f || f == bar || f == GetShellWindow() || IsIconic(f)) return false;
  wchar_t cls[64]{};
  GetClassName(f, cls, ARRAYSIZE(cls));
  if (!wcscmp(cls, L"WorkerW") || !wcscmp(cls, L"Progman") ||
      !wcscmp(cls, L"Shell_TrayWnd") || !wcscmp(cls, L"Shell_SecondaryTrayWnd"))
    return false;
  MONITORINFO mi{};
  mi.cbSize = sizeof(mi);
  RECT c;
  if (!GetMonitorInfo(MonitorFromWindow(bar, MONITOR_DEFAULTTONEAREST), &mi) ||
      !GetClientRect(f, &c))
    return false;
  MapWindowPoints(f, nullptr, reinterpret_cast<POINT*>(&c), 2);
  auto& m = mi.rcMonitor;
  if (IsZoomed(f)) return false;
  return c.left <= m.left && c.top <= m.top && c.right >= m.right &&
         c.bottom >= m.bottom;
}

constexpr wchar_t kReady[] = L"Rival.TaskbarRevealPill.Ready";
constexpr wchar_t kPinned[] = L"Rival.TaskbarRevealPill.Pinned";
constexpr WPARAM kBindTray = 1, kToggle = 2, kRetryClose = 3;
constexpr UINT_PTR kHideTimer = 2, kUnhideTimer = 3;
constexpr int kPointerChanged = 7, kEdgeEntered = 8;
std::atomic<HWND> mainBar{nullptr};
std::mutex bindingLock;
std::unordered_map<void*, HWND> secondBars;
HWND secondBar(void* self) {
  std::lock_guard lock(bindingLock);
  auto it = secondBars.find(self);
  return it == secondBars.end() ? nullptr : it->second;
}
bool lockedOpen(HWND bar) { return active && bar && GetProp(bar, kPinned); }
bool blockEdge(HWND bar) {
  Zone z;
  return active && bar && GetProp(bar, kReady) &&
         (settingsSnapshot().onlyPill || screenFor(bar).mode == Mode::Click) &&
         geometry(bar, z) && z.hidden && !covered(bar);
}

using MainProc = LRESULT(WINAPI*)(void*, HWND, UINT, WPARAM, LPARAM, bool*);
using SecondProc = LRESULT(WINAPI*)(void*, HWND, UINT, WPARAM, LPARAM);
using Show = void(WINAPI*)(void*, int, int);
MainProc mainProc;
SecondProc secondProc;
Show showMain, showSecond;
void(WINAPI* hideMain)(void*);
void(WINAPI* hideSecond)(void*, bool);
void WINAPI onHideMain(void* self) {
  HWND bar = mainBar.load();
  if (lockedOpen(bar)) {
    KillTimer(bar, kHideTimer);
    return;
  }
  hideMain(self);
}
void WINAPI onHideSecond(void* self, bool flag) {
  HWND bar = secondBar(self);
  if (lockedOpen(bar)) {
    KillTimer(bar, kHideTimer);
    return;
  }
  hideSecond(self, flag);
}
void* hostTable;
std::atomic<HWND> bypass{nullptr};

// The notification area can request Unhide directly, without timer 3 or
// an XAML edge expansion. Guard only the exposed sliver of this hidden
// taskbar. Pill actions call the original functions directly.
bool suppressEdgeReveal(HWND bar) {
  if (!bar || bypass == bar || lockedOpen(bar) || !blockEdge(bar)) return false;
  RECT tray{};
  POINT point{};
  if (!GetWindowRect(bar, &tray) || !GetCursorPos(&point) ||
      !PtInRect(&tray, point) ||
      MonitorFromPoint(point, MONITOR_DEFAULTTONULL) !=
          MonitorFromWindow(bar, MONITOR_DEFAULTTONEAREST))
    return false;
  INPUT_MESSAGE_SOURCE source{};
  if ((GetCurrentInputMessageSource(&source) && source.deviceType == IMDT_KEYBOARD) ||
      (GetAsyncKeyState(VK_LWIN) & 0x8000) ||
      (GetAsyncKeyState(VK_RWIN) & 0x8000))
    return false;
  return true;
}
void WINAPI onShowMain(void* self, int flags, int request) {
  if (!suppressEdgeReveal(mainBar.load())) showMain(self, flags, request);
}
void WINAPI onShowSecond(void* self, int flags, int request) {
  if (!suppressEdgeReveal(secondBar(self))) showSecond(self, flags, request);
}

// The transparent FluentGlass gap belongs to the tray HWND. Explorer's
// timer would otherwise wait for the mouse to move away after a click.
// Only during the explicit close dispatch on that tray thread, treat a
// point inside our pill as outside the tray. Never move the real cursor.
struct CloseRequest {
  RECT pill;
  LONG outsideY;
};
thread_local const CloseRequest* closing = nullptr;
decltype(&GetCursorPos) realCursor;
BOOL WINAPI cursorForClose(POINT* pt) {
  BOOL ok = realCursor(pt);
  if (ok && closing && PtInRect(&closing->pill, *pt)) pt->y = closing->outsideY;
  return ok;
}

bool handleTrayMessage(void* self, HWND bar, UINT msg, WPARAM wp,
                       bool primary) {
  if (msg == WM_NCDESTROY || (msg == reveal && wp == kBindTray)) {
    if (primary)
      mainBar.store(msg == WM_NCDESTROY ? nullptr : bar);
    else {
      std::lock_guard lock(bindingLock);
      if (msg == WM_NCDESTROY)
        secondBars.erase(self);
      else
        secondBars[self] = bar;
    }
    return msg == reveal;
  }
  if (!active) return false;
  if (msg == WM_WINDOWPOSCHANGED || msg == WM_DISPLAYCHANGE ||
      msg == WM_SETTINGCHANGE)
    SetEvent(updateEvent);
  if (msg == WM_TIMER && wp == kUnhideTimer && bypass != bar &&
      blockEdge(bar)) {
    KillTimer(bar, kUnhideTimer);
    return true;
  }
  if (msg != reveal) return false;
  Zone z;
  POINT pt;
  if (!GetProp(bar, kReady) || !geometry(bar, z) || covered(bar)) return true;
  if (screenFor(bar).mode == Mode::Click) {
    if (wp == kRetryClose) {
      // Never turn a delayed close into a toggle or close a newly pinned bar.
      if (z.hidden || lockedOpen(bar) || !GetCursorPos(&pt) ||
          !PtInRect(&z.click, pt))
        return true;
    } else if (wp != kToggle) {
      return true;
    }
    if (!z.hidden || lockedOpen(bar)) {
      RemoveProp(bar, kPinned);
      if (screenFor(bar).bottom) {
        RECT r{};
        GetWindowRect(bar, &r);
        CloseRequest request{z.click,
                             r.top - MulDiv(32, GetDpiForWindow(bar), 96)};
        auto prev = closing;
        closing = &request;
        SendMessage(bar, WM_TIMER, kHideTimer, 0);
        closing = prev;
        if (geometry(bar, z) && z.hidden) return true;
      }
      SetTimer(bar, kHideTimer, 1, nullptr);
      return true;
    }
    if (!SetProp(bar, kPinned, GetProp(bar, kReady))) return true;
    KillTimer(bar, kHideTimer);
  } else if (wp || !GetCursorPos(&pt) || !PtInRect(&z.hit, pt))
    return true;
  if (!primary) {
    showSecond(self, 0, 0);
    return true;
  }
  // Find the ITrayComponentHost subobject on the tray thread, bounded
  // by both the readable memory region and the first 64 pointer slots.
  MEMORY_BASIC_INFORMATION mem{};
  if (VirtualQuery(self, &mem, sizeof(mem)) && mem.State == MEM_COMMIT &&
      !(mem.Protect & (PAGE_GUARD | PAGE_NOACCESS))) {
    auto end = reinterpret_cast<ULONG_PTR>(mem.BaseAddress) + mem.RegionSize;
    auto slot = static_cast<void**>(self);
    for (int i = 0; i < 64 && reinterpret_cast<ULONG_PTR>(slot + 1) <= end;
         ++i, ++slot) {
      if (*slot == hostTable) {
        showMain(slot, 0, 0);
        return true;
      }
    }
  }
  RemoveProp(bar, kPinned);
  Wh_Log(
      L"Tray host unavailable; falling back to native activation until settings change");
  bypass = bar;  // Don't lock out the native edge on an unfamiliar layout.
  return true;
}

LRESULT WINAPI onMain(void* self, HWND bar, UINT msg, WPARAM wp, LPARAM lp,
                      bool* handled) {
  if (handleTrayMessage(self, bar, msg, wp, true)) {
    if (handled) *handled = true;
    return 0;
  }
  return mainProc(self, bar, msg, wp, lp, handled);
}
LRESULT WINAPI onSecond(void* self, HWND bar, UINT msg, WPARAM wp, LPARAM lp) {
  if (handleTrayMessage(self, bar, msg, wp, false)) return 0;
  return secondProc(self, bar, msg, wp, lp);
}

// Windows 11 also has an XAML pointer path independent of timer 3.
using PointerChange = void(WINAPI*)(void*, HWND, bool, int);
using Expansion = void(WINAPI*)(void*, HWND, int);
PointerChange pointerChange;
Expansion expand;
thread_local bool entering;
void WINAPI onPointer(void* self, HWND bar, bool over, int kind) {
  bool old = entering;
  entering = over;
  pointerChange(self, bar, over, kind);
  entering = old;
}
void WINAPI onExpand(void* self, HWND bar, int reason) {
  if ((reason == kEdgeEntered || (reason == kPointerChanged && entering)) &&
      bypass != bar && blockEdge(bar))
    return;
  expand(self, bar, reason);
}

std::atomic<bool> viewClaimed{false};
decltype(&LoadLibraryExW) originalLoadLibraryExW;

HMODULE findTaskbarView() {
  HMODULE view = GetModuleHandle(L"Taskbar.View.dll");
  return view ? view : GetModuleHandle(L"ExplorerExtensions.dll");
}

enum class ViewPath { Init, Load, AfterInit };
void installViewHooks(HMODULE view, ViewPath path) {
  if (!view || viewClaimed.exchange(true)) return;
  // Taskbar.View.dll, ExplorerExtensions.dll
  WindhawkUtils::SYMBOL_HOOK taskbarViewHooks[] = {
      {{L"public: void __cdecl winrt::Taskbar::implementation::ViewCoordinator::HandleIsPointerOverTaskbarFrameChanged(unsigned __int64,bool,enum winrt::WindowsUdk::UI::Shell::InputDeviceKind)"},
       &pointerChange,
       onPointer,
       true},
      {{L"public: void __cdecl winrt::Taskbar::implementation::ViewCoordinator::UpdateIsExpanded(unsigned __int64,enum TaskbarTipTest::TaskbarExpandCollapseReason)"},
       &expand,
       onExpand,
       true}};
  if (!WindhawkUtils::HookSymbols(view, taskbarViewHooks,
                                  ARRAYSIZE(taskbarViewHooks))) {
    Wh_Log(L"Could not resolve the XAML taskbar hooks");
    return;
  }
  bool applied = path == ViewPath::Init || Wh_ApplyHookOperations();
  // Keep just the last startup diagnostic in Windhawk's own mod storage.
  // This can be checked after sign-in without global debug logging.
  wchar_t status[176]{};
  swprintf_s(status, L"XAML pid=%lu path=%s pointer=%d expand=%d hooks=%s",
             GetCurrentProcessId(),
             path == ViewPath::Init ? L"init" :
             path == ViewPath::Load ? L"LoadLibraryExW" : L"after-init",
             pointerChange != nullptr, expand != nullptr,
             !applied ? L"failed" : path == ViewPath::Init ? L"queued" : L"applied");
  Wh_Log(L"%s", status);
  Wh_SetStringValue(L"LastViewHooks", status);
}

HMODULE WINAPI observeViewLoad(LPCWSTR name, HANDLE file, DWORD flags) {
  HMODULE module = originalLoadLibraryExW(name, file, flags);
  if (!viewClaimed && module && !(reinterpret_cast<ULONG_PTR>(module) & 3)) {
    DWORD error = GetLastError();
    if (module == findTaskbarView()) installViewHooks(module, ViewPath::Load);
    SetLastError(error);
  }
  return module;
}

constexpr COLORREF parsePillColor(std::wstring_view text) {
  if (text.size() == 7 && text.front() == L'#') text.remove_prefix(1);
  if (text.size() != 6) return CLR_INVALID;
  unsigned int value = 0;
  for (wchar_t c : text) {
    value <<= 4;
    if (c >= L'0' && c <= L'9')
      value += c - L'0';
    else if (c >= L'a' && c <= L'f')
      value += c - L'a' + 10;
    else if (c >= L'A' && c <= L'F')
      value += c - L'A' + 10;
    else
      return CLR_INVALID;
  }
  return RGB(value >> 16, (value >> 8) & 255, value & 255);
}

static_assert(parsePillColor(L"#36C5ff") == RGB(54, 197, 255));
static_assert(parsePillColor(L"000000") == RGB(0, 0, 0));
static_assert(parsePillColor(L"#12zz33") == CLR_INVALID &&
              parsePillColor(L"") == CLR_INVALID);
// Presets are applied to the in-memory copy, never written to user settings.
struct Preset {
  std::wstring_view id;
  int width, height, corners, transparency;
  COLORREF color;
};
constexpr Preset kPresets[] = {
    {L"frost", 240, 8, 65, 36, parsePillColor(L"E5F1FF")},
    {L"slate", 280, 10, 48, 16, parsePillColor(L"272C35")},
    {L"surf", 210, 7, 82, 14, parsePillColor(L"5EE4D6")},
    {L"peach", 188, 9, 65, 12, parsePillColor(L"FFB187")},
    {L"line", 320, 4, 38, 22, parsePillColor(L"DAE1EE")},
    {L"classic", 164, 6, -1, 20, parsePillColor(L"F7F9FF")},
};
void applyPreset(Style& screen, std::wstring_view id) {
  for (const auto& preset : kPresets) {
    if (preset.id != id) continue;
    screen.width = preset.width;
    screen.height = preset.height;
    screen.radius = preset.corners;
    screen.alpha = MulDiv(100 - preset.transparency, 255, 100);
    screen.customColor = preset.color;
    return;
  }
}

// Limit the corner arc to 35% of the height, retaining a straight side even
// at 100. The distinct -1 setting deliberately removes the flat sides.
constexpr double cornerRadius(int amount, int height) {
  return amount < 0 ? height * 0.5 : height * amount * 0.0035;
}
static_assert(cornerRadius(-1, 10) == 5 && cornerRadius(0, 10) == 0);
static_assert(cornerRadius(100, 10) == 3.5);

int cornerCoverage(int x, int y, int w, int h, double radius) {
  x = std::min(x, w - x - 1);
  y = std::min(y, h - y - 1);
  if (x >= radius || y >= radius) return 255;
  // Only the corner pixels need supersampling.
  int inside = 0;
  for (int sy = 0; sy < 8; ++sy) {
    double dy = std::max(0.0, radius - y - (sy + 0.5) / 8);
    for (int sx = 0; sx < 8; ++sx) {
      double dx = std::max(0.0, radius - x - (sx + 0.5) / 8);
      inside += dx * dx + dy * dy <= radius * radius;
    }
  }
  return (inside * 255 + 32) / 64;
}

// UpdateLayeredWindow expects premultiplied BGRA. A zero-alpha pixel also
// lets input through, unlike a solid rectangular hit-test region.
DWORD premultiply(COLORREF color, int alpha) {
  auto channel = [alpha](int v) -> DWORD { return (v * alpha + 127) / 255; };
  return (static_cast<DWORD>(alpha) << 24) | (channel(GetRValue(color)) << 16) |
         (channel(GetGValue(color)) << 8) | channel(GetBValue(color));
}
bool paintLayer(HWND window, const RECT& r, COLORREF color, int opacity,
                double radius, PCWSTR label = nullptr,
                const RECT* content = nullptr) {
  int w = r.right - r.left, h = r.bottom - r.top;
  if (w <= 0 || h <= 0) return false;
  BITMAPINFO info{};
  info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
  info.bmiHeader.biWidth = w;
  info.bmiHeader.biHeight = -h;
  info.bmiHeader.biPlanes = 1;
  info.bmiHeader.biBitCount = 32;
  info.bmiHeader.biCompression = BI_RGB;
  HDC dc = CreateCompatibleDC(nullptr);
  if (!dc) return false;
  void* bits = nullptr;
  HBITMAP bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
  HGDIOBJ old = bitmap ? SelectObject(dc, bitmap) : nullptr;
  if (!old) {
    if (bitmap) DeleteObject(bitmap);
    DeleteDC(dc);
    return false;
  }
  auto pixels = static_cast<DWORD*>(bits);
  if (label) {
    // Use a grayscale mask, not subpixel ClearType on a transparent layer.
    std::fill_n(pixels, w * h, 0u);
    HFONT font = CreateFont(-MulDiv(13, h, 26), 0, 0, 0, FW_SEMIBOLD,
                            FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                            CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
                            DEFAULT_PITCH, L"Segoe UI");
    HGDIOBJ previous = font ? SelectObject(dc, font) : nullptr;
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, RGB(255, 255, 255));
    RECT bounds{0, 0, w, h};
    DrawText(dc, label, -1, &bounds, DT_CENTER | DT_VCENTER | DT_SINGLELINE |
                                          DT_NOPREFIX);
    GdiFlush();
    if (previous) SelectObject(dc, previous);
    if (font) DeleteObject(font);
  }
  RECT inkRect{0, 0, w, h};
  if (content) {
    inkRect = *content;
    OffsetRect(&inkRect, -r.left, -r.top);
  }
  int inkWidth = inkRect.right - inkRect.left;
  int inkHeight = inkRect.bottom - inkRect.top;
  DWORD solid = premultiply(color, opacity);
  for (int y = 0; y < h; ++y) {
    for (int x = 0; x < w; ++x) {
      DWORD& pixel = pixels[y * w + x];
      // Fully transparent pixels pass clicks through on layered windows.
      // A one-unit alpha margin provides hit testing without enlarging the ink.
      if (content && !PtInRect(&inkRect, POINT{x, y})) {
        pixel = 0x01000000u;
        continue;
      }
      int coverage = cornerCoverage(x - inkRect.left, y - inkRect.top,
                                    inkWidth, inkHeight, radius);
      int ink = label ? static_cast<int>(pixel & 255) : 0;
      if (ink) {
        // Composite white text over the translucent badge.
        int bg = (opacity * (255 - ink) + 127) / 255;
        pixel = premultiply(color, bg) + 0x01010101u * ink;
      } else {
        pixel = coverage == 255 ? solid
                                : premultiply(color, (coverage * opacity + 127) / 255);
      }
      if (content && !pixel) pixel = 0x01000000u;
    }
  }
  POINT dest{r.left, r.top}, origin{};
  SIZE size{w, h};
  BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
  bool ok = UpdateLayeredWindow(window, nullptr, &dest, &size, dc, &origin,
                                0, &blend, ULW_ALPHA) != FALSE;
  SelectObject(dc, old);
  DeleteObject(bitmap);
  DeleteDC(dc);
  return ok;
}

COLORREF accentColor() {
  DWORD color;
  BOOL opaque;
  if (SUCCEEDED(DwmGetColorizationColor(&color, &opaque)))
    return RGB((color >> 16) & 255, (color >> 8) & 255, color & 255);
  return RGB(247, 249, 255);
}

struct Pill {
  HWND bar, window;
  Mode mode;
  Zone zone{};
  ULONGLONG since = 0;
  ULONGLONG retryAt = 0;
  ULONGLONG wakeUntil = 0;
  ULONGLONG closeRetry = 0;
  bool visible = false;
};
std::vector<Pill> pills;  // only the overlay thread accesses this
bool accentDirty = false;  // overlay thread only
LRESULT CALLBACK pillProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
  if (msg == WM_SETCURSOR && LOWORD(lp) == HTCLIENT) {
    SetCursor(LoadCursor(nullptr, IDC_ARROW));
    return TRUE;
  }
  if (msg == WM_DWMCOLORIZATIONCOLORCHANGED && cfg.useAccent) {
    COLORREF color = accentColor();
    {
      std::lock_guard lock(settingsLock);
      cfg.color = color;
      if (settingsPending && pending.useAccent) pending.color = color;
    }
    accentDirty = true;
    SetEvent(updateEvent);
    return 0;
  }
  if (msg == WM_MOUSEACTIVATE) return MA_NOACTIVATE;
  if (msg == WM_LBUTTONDOWN) {
    SetCapture(h);
    return 0;
  }
  if (msg == WM_LBUTTONUP && GetCapture() == h) {
    ReleaseCapture();
    RECT r{};
    POINT pt{static_cast<short>(LOWORD(lp)), static_cast<short>(HIWORD(lp))};
    if (GetClientRect(h, &r) && PtInRect(&r, pt)) {
      HWND bar = reinterpret_cast<HWND>(GetWindowLongPtr(h, GWLP_USERDATA));
      if (bar && GetProp(bar, kReady) == h) {
        for (auto& p : pills) {
          if (p.window != h) continue;
          const bool close = lockedOpen(bar) || !p.zone.hidden;
          p.closeRetry = close ? GetTickCount64() + 350 : 0;
          break;
        }
        PostMessage(bar, reveal, kToggle, 0);
      }
    }
    return 0;
  }
  return DefWindowProc(h, msg, wp, lp);
}
void releasePill(Pill& p) {
  RemoveProp(p.bar, kReady);
  if (RemoveProp(p.bar, kPinned)) PostMessage(p.bar, WM_TIMER, kHideTimer, 0);
  DestroyWindow(p.window);
}
BOOL CALLBACK collect(HWND bar, LPARAM data) {
  DWORD pid = 0;
  GetWindowThreadProcessId(bar, &pid);
  if (pid != GetCurrentProcessId()) return TRUE;
  wchar_t cls[48]{};
  GetClassName(bar, cls, ARRAYSIZE(cls));
  if (!wcscmp(cls, L"Shell_TrayWnd") || !wcscmp(cls, L"Shell_SecondaryTrayWnd"))
    reinterpret_cast<std::vector<HWND>*>(data)->push_back(bar);
  return TRUE;
}
// Language badges are separate from the pill: they also work when the
// user selects Windows default or turns auto-hide off.
struct Badge {
  HWND bar, window;
  LANGID language = 0;
  ULONGLONG wideSince = 0;
  RECT rect{};
  bool visible = false;
};
std::vector<Badge> badges;  // overlay thread only

LANGID inputLanguage(HWND foreground) {
  if (!foreground) return 0;
  DWORD thread = GetWindowThreadProcessId(foreground, nullptr);
  if (!thread) return 0;
  GUITHREADINFO info{};
  info.cbSize = sizeof(info);
  if (GetGUIThreadInfo(thread, &info) && info.hwndFocus) {
    DWORD focusThread = GetWindowThreadProcessId(info.hwndFocus, nullptr);
    if (focusThread) thread = focusThread;
  }
  return LOWORD(reinterpret_cast<ULONG_PTR>(GetKeyboardLayout(thread)));
}

void languageLabel(LANGID lang, wchar_t (&label)[16]) {
  if (GetLocaleInfoW(MAKELCID(lang, SORT_DEFAULT), LOCALE_SISO639LANGNAME2,
                     label, ARRAYSIZE(label))) {
    CharUpperBuffW(label, static_cast<DWORD>(wcslen(label)));
  }
}

bool badgeBounds(HWND bar, RECT& out, bool& wide) {
  RECT tray{};
  MONITORINFO mi{};
  mi.cbSize = sizeof(mi);
  int dpi = GetDpiForWindow(bar);
  if (!dpi || !IsWindowVisible(bar) || !GetWindowRect(bar, &tray) ||
      !GetMonitorInfo(MonitorFromWindow(bar, MONITOR_DEFAULTTONEAREST), &mi))
    return false;
  auto px = [dpi](int v) { return MulDiv(v, dpi, 96); };
  const RECT& m = mi.rcMonitor;
  int w = px(46), h = px(26);
  // While auto-hide slides, the tray window extends past the screen and
  // Windows temporarily reports a screen-wide rectangular clipping region.
  if (tray.bottom > m.bottom || tray.bottom < m.bottom - px(8) ||
      tray.right - tray.left < tray.bottom - tray.top ||
      m.right - m.left < w || m.bottom - m.top < h || covered(bar))
    return false;

  // A floating dock (e.g. WindowGlass with click-through) clips the tray
  // HWND to the actual dock. Its region follows icon count and DPI.
  RECT dock{0, 0, tray.right - tray.left, tray.bottom - tray.top};
  HRGN region = CreateRectRgn(0, 0, 0, 0);
  if (region) {
    RECT bounds{};
    int kind = GetWindowRgn(bar, region);
    if (kind == SIMPLEREGION || kind == COMPLEXREGION) {
      if (GetRgnBox(region, &bounds) > NULLREGION) dock = bounds;
    }
    DeleteObject(region);
    if (kind == NULLREGION) return false;
  }
  OffsetRect(&dock, tray.left, tray.top);
  wide = dock.left <= m.left + px(4) && dock.right >= m.right - px(4);
  int gap = px(6);
  int x = dock.right + gap;
  if (x + w > m.right - gap) {
    // Right-aligned docks: use the other end. Full-width taskbars: leave
    // space for the clock and notification button at the right edge.
    x = dock.left - gap - w;
    if (x < m.left + gap) x = m.right - px(120) - w;
  }
  int y = dock.top + (dock.bottom - dock.top - h) / 2;
  x = std::clamp<int>(x + px(cfg.languageX), m.left, m.right - w);
  y += px(cfg.languageY);
  y = std::clamp<int>(y, m.top, m.bottom - h);
  out = {x, y, x + w, y + h};
  return true;
}

void refreshBadge(Badge& badge, HWND foreground, bool force) {
  RECT r{};
  bool wide = false;
  bool visible = badgeBounds(badge.bar, r, wide);
  // A dock can regain its custom region a frame after reaching the bottom.
  // Confirm a full-width tray before using the fallback beside the clock.
  if (visible && wide) {
    ULONGLONG now = GetTickCount64();
    if (!badge.wideSince) badge.wideSince = now;
    if (now - badge.wideSince < 80) visible = false;
  } else {
    badge.wideSince = 0;
  }
  LANGID lang = visible ? inputLanguage(foreground) : 0;
  if (lang && badge.visible && lang == badge.language && EqualRect(&r, &badge.rect)) {
    if (force)
      SetWindowPos(badge.window, HWND_TOPMOST, 0, 0, 0, 0,
                   SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOSIZE);
    return;
  }
  wchar_t label[16]{};
  if (lang) languageLabel(lang, label);
  if (label[0] &&
      paintLayer(badge.window, r, RGB(25, 30, 41), 218,
                 (r.bottom - r.top) * 0.32, label) &&
      SetWindowPos(badge.window, HWND_TOPMOST, 0, 0, 0, 0,
                   SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW)) {
    badge.rect = r;
    badge.language = lang;
    badge.visible = true;
    SetWindowText(badge.window, label);
  } else if (badge.visible) {
    ShowWindow(badge.window, SW_HIDE);
    badge.visible = false;
  }
}

void discoverBadges(HINSTANCE instance, const std::vector<HWND>& bars) {
  std::erase_if(badges, [&](Badge& badge) {
    if (cfg.showLanguage &&
        std::find(bars.begin(), bars.end(), badge.bar) != bars.end())
      return false;
    DestroyWindow(badge.window);
    return true;
  });
  if (!cfg.showLanguage) return;
  for (HWND bar : bars) {
    if (isPrimary(bar) ||
        std::any_of(badges.begin(), badges.end(),
                    [bar](const Badge& b) { return b.bar == bar; }))
      continue;
    HWND h = CreateWindowEx(WS_EX_TOOLWINDOW | WS_EX_LAYERED | WS_EX_TRANSPARENT |
                                WS_EX_NOACTIVATE | WS_EX_TOPMOST,
                            kClass, L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr,
                            instance, nullptr);
    if (h) badges.push_back({bar, h});
  }
}

void discover(HINSTANCE instance, bool autoHide) {
  std::vector<HWND> bars;
  EnumWindows(collect, reinterpret_cast<LPARAM>(&bars));
  updateDisplayOrder(bars);
  discoverBadges(instance, bars);
  if (!autoHide) {
    active = false;
    for (auto& pill : pills) releasePill(pill);
    pills.clear();
    return;
  }
  std::erase_if(pills, [&](Pill& p) {
    // A mode change also changes click-through behavior. Check it after
    // ordering the displays so reconnecting a monitor is handled too.
    if (std::find(bars.begin(), bars.end(), p.bar) != bars.end() &&
        p.mode == screenFrom(p.bar, cfg).mode)
      return false;
    releasePill(p);
    return true;
  });
  for (auto bar : bars) {
    if (std::any_of(pills.begin(), pills.end(),
                    [bar](auto& p) { return p.bar == bar; }))
      continue;
    const auto& sc = screenFrom(bar, cfg);
    if (sc.mode == Mode::Native) continue;
    DWORD pass = sc.mode == Mode::Hover ? WS_EX_TRANSPARENT : 0;
    HWND h = CreateWindowEx(WS_EX_TOOLWINDOW | WS_EX_LAYERED |
                                WS_EX_NOACTIVATE | pass | WS_EX_TOPMOST,
                            kClass, L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr,
                            instance, nullptr);
    if (h) {
      SetWindowLongPtr(h, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(bar));
      PostMessage(bar, reveal, kBindTray, 0);
      pills.push_back({bar, h, sc.mode});
    }
  }
}
// Independent per-monitor wake state. A sleeping overlay stays registered as
// ready for edge suppression, but SW_HIDE removes its entire click surface.
bool showClickPill(Pill& p, const Zone& z, ULONGLONG now) {
  if (!cfg.hidePill || p.mode != Mode::Click || !z.hidden ||
      GetCapture() == p.window) {
    p.wakeUntil = 0;
    return true;
  }
  POINT cursor{};
  if (!GetCursorPos(&cursor) || !PtInRect(&z.monitor, cursor)) {
    p.wakeUntil = 0;
    return false;
  }
  if (PtInRect(&z.edge, cursor) ||
      (p.visible && PtInRect(&z.click, cursor))) {
    p.wakeUntil = now + 600;
  }
  return now < p.wakeUntil;
}

void refresh(Pill& p, bool force, bool restyle) {
  Zone z;
  if (bypass == p.bar || !geometry(p.bar, z) || covered(p.bar)) {
    if (GetProp(p.bar, kReady) == p.window) RemoveProp(p.bar, kReady);
    if (p.visible) ShowWindow(p.window, SW_HIDE);
    p.visible = false;
    p.since = p.retryAt = p.wakeUntil = p.closeRetry = 0;
    return;
  }
  ULONGLONG now = GetTickCount64();
  if (p.closeRetry && now >= p.closeRetry) {
    // One bounded retry after the shell's open animation has settled.
    if (now - p.closeRetry < 400 && !z.hidden && !lockedOpen(p.bar))
      PostMessage(p.bar, reveal, kRetryClose, 0);
    p.closeRetry = 0;
  }
  if (!showClickPill(p, z, now)) {
    if (p.visible) ShowWindow(p.window, SW_HIDE);
    p.visible = false;
    p.zone = z;
    if (GetProp(p.bar, kReady) != p.window) SetProp(p.bar, kReady, p.window);
    return;
  }
  if (restyle || !p.visible || p.zone.style != z.style ||
      !EqualRect(&p.zone.line, &z.line) || !EqualRect(&p.zone.click, &z.click) ||
      p.zone.hidden != z.hidden) {
    p.zone = z;
    auto& r = z.line;
    const auto& sc = z.style;
    COLORREF color = sc.customColor == CLR_INVALID ? cfg.color : sc.customColor;
    const RECT* content = EqualRect(&r, &z.click) ? nullptr : &r;
    p.visible = paintLayer(p.window, z.click, color, sc.alpha,
                           cornerRadius(sc.radius, r.bottom - r.top), nullptr,
                           content) &&
                SetWindowPos(p.window, HWND_TOPMOST, 0, 0, 0, 0,
                             SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                                 SWP_SHOWWINDOW) != FALSE;
    if (!p.visible) ShowWindow(p.window, SW_HIDE);
    if (p.visible)
      SetProp(p.bar, kReady, p.window);
    else
      RemoveProp(p.bar, kReady);
  } else if (force) {
    SetWindowPos(p.window, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOSIZE);
  }
}
DWORD WINAPI overlayThread(void*) {
  SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
  WNDCLASS wc{};
  wc.hInstance = GetModuleHandle(nullptr);
  wc.lpfnWndProc = pillProc;
  wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
  wc.lpszClassName = kClass;
  if (!RegisterClass(&wc)) {
    Wh_Log(L"Could not register pill window: %lu", GetLastError());
    return 1;
  }
  HANDLE events[] = {stopEvent, updateEvent};
  bool autoHide = false;
  ULONGLONG nextScan = 0, nextRefresh = 0;
  HWND lastForeground = nullptr;
  DWORD wait = 0;
  for (;;) {
    DWORD result = MsgWaitForMultipleObjectsEx(2, events, wait, QS_ALLINPUT,
                                               MWMO_INPUTAVAILABLE);
    if (result == WAIT_OBJECT_0 || result == WAIT_FAILED) break;
    MSG msg;
    while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) DispatchMessage(&msg);
    ULONGLONG now = GetTickCount64();
    HWND foreground = GetForegroundWindow();
    bool force = lastForeground != foreground;
    lastForeground = foreground;
    bool restyle = accentDirty;
    accentDirty = false;
    if (settingsPending.load()) {
      {
        std::lock_guard lock(settingsLock);
        cfg = pending;
        settingsPending = false;
      }
      for (auto& p : pills)
        p.since = p.retryAt = p.closeRetry = p.wakeUntil = 0;
      bypass = nullptr;
      restyle = true;
      nextScan = 0;
    }
    if (now >= nextScan) {
      APPBARDATA state{};
      state.cbSize = sizeof(state);
      autoHide = (SHAppBarMessage(ABM_GETSTATE, &state) & ABS_AUTOHIDE) != 0;
      discover(wc.hInstance, autoHide);
      nextScan = now + 3000;
      force = true;
    }
    if (restyle || force || result == WAIT_OBJECT_0 + 1 || now >= nextRefresh) {
      for (auto& p : pills) refresh(p, force, restyle);
      for (auto& badge : badges) refreshBadge(badge, foreground, force);
      nextRefresh = now + 220;
      active = !pills.empty();
    }
    wait = 220;
    for (const auto& badge : badges) {
      if (badge.wideSince && now < badge.wideSince + 80) {
        wait = std::min<DWORD>(wait, badge.wideSince + 80 - now);
        nextRefresh = std::min(nextRefresh, now + wait);
      }
    }
    POINT pt{};
    const bool anyHover = std::any_of(pills.begin(), pills.end(),
        [](const Pill& p) { return p.mode == Mode::Hover; });
    bool cursor = (anyHover || cfg.hidePill) && GetCursorPos(&pt) != FALSE;
    for (auto& p : pills) {
      if (p.closeRetry > now) {
        wait = std::min<DWORD>(wait, p.closeRetry - now);
        nextRefresh = std::min(nextRefresh, now + wait);
      }
      if (cfg.hidePill && p.mode == Mode::Click && p.zone.hidden) {
        bool closeToEdge = cursor && pt.y >= p.zone.edge.top - 96 &&
                           pt.y < p.zone.edge.bottom;
        DWORD interval = closeToEdge ? 32 : 100;
        wait = std::min(wait, interval);
        nextRefresh = std::min(nextRefresh, now + interval);
      }
      if (!p.visible || p.mode != Mode::Hover) continue;
      bool nearEdge = cursor && pt.y >= p.zone.hit.top - 96 &&
                      pt.y <= p.zone.hit.bottom + 96;
      wait = std::min<DWORD>(wait, nearEdge ? 40 : 150);
      if (!cursor || !PtInRect(&p.zone.hit, pt)) {
        p.since = 0;
        continue;
      }
      if (now < p.retryAt) continue;
      if (!p.since) p.since = now;
      if (now - p.since >= static_cast<ULONGLONG>(cfg.delay)) {
        PostMessage(p.bar, reveal, 0, 0);
        p.retryAt = now + 500;
        p.since = now;
      } else
        wait = std::min<DWORD>(wait, cfg.delay - (now - p.since));
    }
  }
  active = false;
  for (auto& p : pills) releasePill(p);
  pills.clear();
  for (auto& badge : badges) DestroyWindow(badge.window);
  badges.clear();
  UnregisterClass(kClass, wc.hInstance);
  return 0;
}
}  // namespace

static Config readSettings() {
  Config next{};
  auto number = [](const std::wstring& key, int lo, int hi) {
    return std::clamp(Wh_GetIntSetting(key.c_str()), lo, hi);
  };
  auto text = [](const std::wstring& key) {
    auto value = WindhawkUtils::StringSetting::make(key.c_str());
    return std::wstring(value.get());
  };
  auto activation = [](Screen& screen, std::wstring_view mode) {
    if (mode == L"same" || mode.empty()) return;
    screen.mode = mode == L"hover" ? Mode::Hover :
                  mode == L"native" ? Mode::Native : Mode::Click;
    screen.bottom = mode != L"above";
  };
  // Ignore hidden manual values when a preset is in use. The same fields
  // serve the common style and any number of individual display entries.
  auto appearance = [&](const std::wstring& prefix, std::wstring_view preset) {
    Style style{260, 5, 55, 199, RGB(247, 249, 255)};
    if (preset != L"manual") {
      applyPreset(style, preset);
      return style;
    }
    bool common = prefix.empty();
    style.width = number(common ? L"sharedWidth" : prefix + L"width", 48, 800);
    style.height = number(prefix + L"height", 2, 16);
    style.radius = number(common ? L"sharedRadius" : prefix + L"radius", -1, 100);
    int transparency = number(common ? L"sharedTransparency" :
                                        prefix + L"transparency", 0, 95);
    style.alpha = MulDiv(100 - transparency, 255, 100);
    auto tone = text(prefix + L"tone");
    if (tone == L"dark") {
      style.customColor = RGB(27, 30, 38);
    } else if (tone == L"accent") {
      style.customColor = CLR_INVALID;
      next.useAccent = true;
    } else if (tone == L"custom") {
      auto color = parsePillColor(text(prefix + L"manualColor"));
      if (color != CLR_INVALID) style.customColor = color;
    }
    return style;
  };

  next.common = {Mode::Click, number(L"mainGap", 0, 16), true,
                 appearance(L"", text(L"sharedPreset"))};
  activation(next.common, text(L"mainMode"));
  if (Wh_GetIntSetting(L"perDisplay")) {
    auto overrides = std::make_shared<DisplayOverrides>();
    for (int i = 0; i < 64; ++i) {
      std::wstring prefix = L"displays[" + std::to_wstring(i) + L"].";
      auto preset = text(prefix + L"preset");
      if (preset.empty()) break;
      int display = Wh_GetIntSetting((prefix + L"display").c_str());
      if (display < 1 || display > 64) continue;
      Screen screen = next.common;
      activation(screen, text(prefix + L"mode"));
      if (preset != L"same") screen.style = appearance(prefix, preset);
      int offset = number(prefix + L"offset", -1, 16);
      if (offset >= 0) screen.gap = offset;
      (*overrides)[display] = screen;
    }
    next.overrides = std::move(overrides);
  }

  bool advanced = Wh_GetIntSetting(L"advanced") != 0;
  next.clickPadding = advanced ? number(L"clickPadding", 0, 12) : 4;
  next.hidePill = advanced && Wh_GetIntSetting(L"hidePill") != 0;
  next.showLanguage = Wh_GetIntSetting(L"showLanguage") != 0;
  if (advanced && next.showLanguage) {
    next.languageX = number(L"languageX", -2000, 2000);
    next.languageY = number(L"languageY", -120, 120);
  }
  next.trigger = advanced ? number(L"trigger", 1, 36) : 12;
  next.delay = advanced ? number(L"delay", 0, 1000) : 50;
  next.onlyPill = !advanced || Wh_GetIntSetting(L"onlyPill");
  next.fullscreenGuard = !advanced || Wh_GetIntSetting(L"guard");
  if (next.useAccent) next.color = accentColor();
  return next;
}

BOOL Wh_ModInit() {
  cfg = readSettings();
  reveal = RegisterWindowMessage(L"Rival.TaskbarRevealPill.Show.2");
  taskbarModule =
      LoadLibraryEx(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  if (!reveal || !taskbarModule) {
    Wh_Log(L"Unable to initialize taskbar support: %lu", GetLastError());
    if (taskbarModule) FreeLibrary(taskbarModule);
    return FALSE;
  }
  // taskbar.dll
  WindhawkUtils::SYMBOL_HOOK taskbarHooks[] = {
      {{L"const TrayUI::`vftable'{for `ITrayComponentHost'}"}, &hostTable},
      {{L"public: virtual void __cdecl TrayUI::Unhide(enum TrayCommon::TrayUnhideFlags,enum TrayCommon::UnhideRequest)"},
       &showMain, onShowMain},
      {{L"private: void __cdecl CSecondaryTray::_Unhide(enum TrayCommon::TrayUnhideFlags,enum TrayCommon::UnhideRequest)"},
       &showSecond, onShowSecond},
      {{L"public: void __cdecl TrayUI::_Hide(void)"}, &hideMain, onHideMain},
      {{L"private: void __cdecl CSecondaryTray::_AutoHide(bool)"},
       &hideSecond,
       onHideSecond},
      {{L"public: virtual __int64 __cdecl TrayUI::WndProc(struct HWND__ *,unsigned int,unsigned __int64,__int64,bool *)"},
       &mainProc,
       onMain},
      {{L"private: virtual __int64 __cdecl CSecondaryTray::v_WndProc(struct HWND__ *,unsigned int,unsigned __int64,__int64)"},
       &secondProc,
       onSecond}};
  if (!WindhawkUtils::HookSymbols(taskbarModule, taskbarHooks,
                                  ARRAYSIZE(taskbarHooks))) {
    Wh_Log(L"Missing required taskbar.dll symbols");
    FreeLibrary(taskbarModule);
    return FALSE;
  }
  if (!WindhawkUtils::SetFunctionHook(GetCursorPos, cursorForClose,
                                      &realCursor)) {
    Wh_Log(L"Could not install close handler");
    FreeLibrary(taskbarModule);
    return FALSE;
  }
  if (auto view = findTaskbarView()) {
    installViewHooks(view, ViewPath::Init);
  } else {
    auto load = reinterpret_cast<decltype(&LoadLibraryExW)>(
        GetProcAddress(GetModuleHandle(L"kernelbase.dll"), "LoadLibraryExW"));
    if (!load || !WindhawkUtils::SetFunctionHook(load, observeViewLoad,
                                                 &originalLoadLibraryExW)) {
      Wh_Log(L"Unable to observe late taskbar view initialization");
      FreeLibrary(taskbarModule);
      return FALSE;
    }
  }
  stopEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
  updateEvent = CreateEvent(nullptr, FALSE, FALSE, nullptr);
  if (!stopEvent || !updateEvent) {
    Wh_Log(L"Could not create overlay events: %lu", GetLastError());
    if (stopEvent) CloseHandle(stopEvent);
    if (updateEvent) CloseHandle(updateEvent);
    FreeLibrary(taskbarModule);
    return FALSE;
  }
  return TRUE;
}
void Wh_ModAfterInit() {
  installViewHooks(findTaskbarView(), ViewPath::AfterInit);
  worker = CreateThread(nullptr, 0, overlayThread, nullptr, 0, nullptr);
  if (!worker) {
    Wh_Log(L"Could not start pill thread: %lu", GetLastError());
  }
}
void Wh_ModBeforeUninit() {
  SetEvent(stopEvent);
  if (worker) WaitForSingleObject(worker, INFINITE);
}
void Wh_ModUninit() {
  if (worker) CloseHandle(worker);
  CloseHandle(stopEvent);
  CloseHandle(updateEvent);
  FreeLibrary(taskbarModule);
}
void Wh_ModSettingsChanged() {
  auto next = readSettings();
  {
    std::lock_guard lock(settingsLock);
    pending = next;
    settingsPending = true;
  }
  SetEvent(updateEvent);
}
