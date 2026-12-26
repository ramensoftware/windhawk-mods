// ==WindhawkMod==
// @id              taskbar-reveal-pill
// @name            Taskbar Reveal Pill
// @name:ru-RU      Taskbar Reveal Pill — полоска панели задач
// @description     Click or hover over a small bar at the bottom of each monitor to show the Windows 11 taskbar without resizing maximized windows.
// @description:ru-RU Показывает панель задач Windows 11 по щелчку или наведению на полоску внизу каждого экрана, не меняя размер развёрнутых окон.
// @version         1.5.2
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

![Layout examples: hidden, pill below, pill above / Скрыто, полоска снизу, полоска сверху](https://raw.githubusercontent.com/Tri3XFox/windhawk-mods/8c6f94c2be44d49fa36cafcf3c2a4f44106dfc09/taskbar-reveal-pill/preview-1.4.png)

## English

**Windows 11 x64, bottom taskbar.** Turn on **Settings → Personalization →
Taskbar → Taskbar behaviors → Automatically hide the taskbar**. To use the
pill on other displays, also enable **Show my taskbar on all displays**.
The taskbar appears over your windows without shrinking their work area.

- **Click:** click the pill to open the taskbar. It stays open until you click
  the pill again. You can keep the pill at the bottom or move it above the
  open taskbar. If the pill overlaps icons, turn off “Keep the pill at the bottom”.
- **Hover:** point at the pill to reveal the taskbar. Windows handles hiding.
- **Windows default:** no pill on that display.

The primary display and secondary displays have separate settings. Secondary
displays share one set of options, but each taskbar opens independently.
Sizes are in pixels at 100% scaling. Appearance changes keep open taskbars open.

**Appearance:** set a custom color such as `#36C5FF` for either display group.
Leave it blank to inherit the shared color. In Manual mode, 0–100 adjusts
only the corners, up to 35% of the thickness. Use -1 for a capsule.
Presets replace width, thickness, color, transparency and corners without
overwriting your manual values. Switching back to Manual restores them.

**Input language:** a click-through badge follows the open secondary taskbar.
The code comes from the focused app's keyboard layout, not the Windows UI
language. Adjust its offsets to fit your taskbar theme. This is an indicator,
not a layout switcher.

In click mode, clicks on the pill do not reach the app
beneath it. Windows can still reveal the taskbar for keyboard or notification
requests. The pill disappears when system auto-hide is off.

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
  Если полоска перекрывает значки, отключите «Оставлять полоску снизу».
- **Наведение:** подведите указатель к полоске. Скрытием панели управляет Windows.
- **Без полоски:** обычное поведение Windows на этом экране.

Настройки основного и дополнительных экранов разделены. Все дополнительные
экраны используют одни настройки, но панели открываются независимо.
Размеры указаны в пикселях при масштабе 100%. Изменение оформления не закрывает панели.

**Внешний вид:** укажите свой цвет, например `#36C5FF`, или оставьте поле
пустым для общего цвета. В ручном режиме 0–100 плавно скругляет только углы
(до 35% толщины), −1 даёт капсулу. Готовый стиль задаёт ширину, толщину,
цвет, прозрачность и углы. Вернитесь в ручной режим, чтобы восстановить свои
значения. Режим вызова и положение полоски от стиля не зависят.

**Язык ввода:** рядом с открытой дополнительной панелью отображается раскладка
активного окна. Индикатор пропускает щелчки и не переключает язык. Его положение
можно подстроить под тему панели.

В режиме щелчка полоска перехватывает нажатия в своей области. Клавиатура и уведомления могут
вызвать панель штатным способом. При отключении автоскрытия полоска исчезает.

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
  $name: Primary display — activation
  $options:
    - click: Click to open or close
    - hover: Hover
    - native: Windows default (no pill)
  $name:ru-RU: Основной экран — режим
  $options:ru-RU:
    - click: Щелчок — открыть / закрыть
    - hover: Наведение
    - native: Без полоски (Windows)
- mainPreset: manual
  $name: Primary display — appearance
  $name:ru-RU: Основной экран — стиль полоски
  $description: Presets override width, thickness, transparency, color and corners. Select Manual to use the fields below.
  $description:ru-RU: Стиль задаёт ширину, толщину, прозрачность, цвет и углы. Для своих значений выберите ручной режим.
  $options:
    - manual: Manual
    - frost: Frost · 240 × 8
    - slate: Graphite · 280 × 10
    - surf: Lagoon · 210 × 7
    - peach: Apricot · 188 × 9
    - line: Silver line · 320 × 4
    - classic: Pearl capsule · 164 × 6
  $options:ru-RU:
    - manual: Ручной режим
    - frost: Иней · 240 × 8
    - slate: Графит · 280 × 10
    - surf: Лагуна · 210 × 7
    - peach: Абрикос · 188 × 9
    - line: Серебряная нить · 320 × 4
    - classic: Жемчужная капсула · 164 × 6
- mainWidth: 260
  $name: Primary display — width (48–800 px)
  $name:ru-RU: Основной экран — ширина (48–800)
- mainGap: 5
  $name: Primary display — bottom offset (0–16 px)
  $name:ru-RU: Основной экран — отступ от низа экрана (0–16)
- mainBottom: true
  $name: Primary display — keep the pill at the bottom when the taskbar is open
  $name:ru-RU: Основной экран — оставлять полоску снизу при открытой панели
  $description: Click mode only. Turn off to move the pill above the open taskbar.
  $description:ru-RU: В режиме щелчка. Если выключить, полоска переместится над панелью.
- mainRadius: 55
  $name: Primary display — corner softness (0–100)
  $name:ru-RU: Основной экран — скругление углов (0–100)
  $description: "0 = square, 55 = subtle, 100 = soft rectangle. Only -1 makes a capsule."
  $description:ru-RU: "0 — прямые углы, 55 — лёгкое скругление, 100 — мягкий прямоугольник. Только −1 даёт капсулу."
- mainColor: ""
  $name: Primary display — custom color
  $name:ru-RU: Основной экран — свой цвет полоски
  $description: "Enter #RRGGBB, e.g. #36C5FF. Empty or invalid input uses the shared color."
  $description:ru-RU: "Введите #RRGGBB, например #36C5FF. Пустое поле или неверный код — общий цвет."
- mainTransparency: 22
  $name: Primary display — transparency (0–95%, 0 is opaque)
  $name:ru-RU: Основной экран — прозрачность в % (0 — сплошная, до 95)
- secondMode: click
  $name: Secondary displays — activation
  $options:
    - click: Click to open or close
    - hover: Hover
    - native: Windows default (no pill)
  $name:ru-RU: Дополнительные экраны — режим
  $options:ru-RU:
    - click: Щелчок — открыть / закрыть
    - hover: Наведение
    - native: Без полоски (Windows)
- secondPreset: manual
  $name: Secondary displays — appearance
  $name:ru-RU: Дополнительные экраны — стиль полоски
  $description: Presets override width, thickness, transparency, color and corners. Select Manual to use the fields below.
  $description:ru-RU: Стиль задаёт ширину, толщину, прозрачность, цвет и углы. Для своих значений выберите ручной режим.
  $options:
    - manual: Manual
    - frost: Frost · 240 × 8
    - slate: Graphite · 280 × 10
    - surf: Lagoon · 210 × 7
    - peach: Apricot · 188 × 9
    - line: Silver line · 320 × 4
    - classic: Pearl capsule · 164 × 6
  $options:ru-RU:
    - manual: Ручной режим
    - frost: Иней · 240 × 8
    - slate: Графит · 280 × 10
    - surf: Лагуна · 210 × 7
    - peach: Абрикос · 188 × 9
    - line: Серебряная нить · 320 × 4
    - classic: Жемчужная капсула · 164 × 6
- secondWidth: 260
  $name: Secondary displays — width (48–800 px)
  $name:ru-RU: Дополнительные экраны — ширина (48–800)
- secondGap: 5
  $name: Secondary displays — bottom offset (0–16 px)
  $name:ru-RU: Дополнительные экраны — отступ от низа экрана (0–16)
- secondBottom: true
  $name: Secondary displays — keep the pill at the bottom when the taskbar is open
  $name:ru-RU: Дополнительные экраны — оставлять полоску снизу при открытой панели
  $description: Click mode only. Turn off to move the pill above the open taskbar.
  $description:ru-RU: В режиме щелчка. Если выключить, полоска переместится над панелью.
- secondRadius: 55
  $name: Secondary displays — corner softness (0–100)
  $name:ru-RU: Дополнительные экраны — скругление углов (0–100)
  $description: "0 = square, 55 = subtle, 100 = soft rectangle. Only -1 makes a capsule."
  $description:ru-RU: "0 — прямые углы, 55 — лёгкое скругление, 100 — мягкий прямоугольник. Только −1 даёт капсулу."
- secondColor: ""
  $name: Secondary displays — custom color
  $name:ru-RU: Дополнительные экраны — свой цвет полоски
  $description: "Enter #RRGGBB, e.g. #36C5FF. Empty or invalid input uses the shared color."
  $description:ru-RU: "Введите #RRGGBB, например #36C5FF. Пустое поле или неверный код — общий цвет."
- secondTransparency: 22
  $name: Secondary displays — transparency (0–95%, 0 is opaque)
  $name:ru-RU: Дополнительные экраны — прозрачность в % (0 — сплошная, до 95)
- showLanguage: true
  $name: Secondary displays — show input language
  $name:ru-RU: Дополнительные экраны — показывать язык ввода
  $description: Display the active keyboard language beside the open taskbar. Clicks pass through.
  $description:ru-RU: Рядом с открытой панелью видна раскладка активного окна. Индикатор пропускает щелчки.
- languageX: 0
  $name: Language indicator — horizontal offset (px, positive moves right)
  $name:ru-RU: Язык — сдвиг по горизонтали в пикселях (плюс вправо)
- languageY: 0
  $name: Language indicator — vertical offset (px, positive moves down)
  $name:ru-RU: Язык — сдвиг по вертикали в пикселях (плюс вниз)
- height: 5
  $name: Pill thickness (2–16 px)
  $name:ru-RU: Толщина (2–16)
- trigger: 12
  $name: Hover only — activation height from the bottom edge (1–36 px)
  $name:ru-RU: Только для наведения — высота зоны от края (1–36)
- tone: light
  $name: Shared pill color
  $name:ru-RU: Общий цвет полоски
  $options:
    - light: Light
    - dark: Dark
    - accent: Windows accent color
  $options:ru-RU:
    - light: Светлый
    - dark: Тёмный
    - accent: Акцентный цвет Windows
- delay: 50
  $name: Hover delay (0–1000 ms)
  $name:ru-RU: Задержка наведения в мс (0–1000)
- onlyPill: true
  $name: Hover only — reveal the taskbar only over the pill
  $name:ru-RU: Только для наведения — ограничить вызов мышью полоской
- guard: true
  $name: Hide the pill in full-screen apps and games
  $name:ru-RU: Скрывать полоску в полноэкранных приложениях и играх
  $description: Turn off to show the pill over full-screen windows. Does not affect maximized windows.
  $description:ru-RU: Выключите для показа поверх полноэкранного окна. На обычные развёрнутые окна не влияет.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <dwmapi.h>
#include <shellapi.h>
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
struct Screen {
  Mode mode;
  int width, gap, alpha;
  bool bottom = false;
  int radius = 55;
  int height = 5;
  COLORREF customColor = CLR_INVALID;
};
struct Config {
  Screen main, second;
  int trigger, delay;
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

const Screen& screenFrom(HWND bar, const Config& config) {
  wchar_t cls[48]{};
  GetClassName(bar, cls, ARRAYSIZE(cls));
  return !wcscmp(cls, L"Shell_TrayWnd") ? config.main : config.second;
}
Screen screenFor(HWND bar) {
  auto config = settingsSnapshot();
  return screenFrom(bar, config);
}
struct Zone {
  RECT hit, line;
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
  int w = std::min<int>(px(screen.width), m.right - m.left);
  int x = m.left + (m.right - m.left - w) / 2;
  int y =
      (z.hidden || screen.bottom) ? m.bottom - px(screen.gap) : r.top - px(11);
  z.line = {x, y - px(screen.height), x + w, y};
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
constexpr WPARAM kBindTray = 1, kToggle = 2;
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
    if (wp != kToggle) return true;
    if (!z.hidden) {
      RemoveProp(bar, kPinned);
      if (screenFor(bar).bottom) {
        RECT r{};
        GetWindowRect(bar, &r);
        CloseRequest request{z.line,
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

void installViewHooks(HMODULE view, bool late) {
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
  if (!pointerChange || !expand) {
    Wh_Log(L"Limited XAML edge support on this Windows build");
  }
  if (late) Wh_ApplyHookOperations();
}

HMODULE WINAPI observeViewLoad(LPCWSTR name, HANDLE file, DWORD flags) {
  HMODULE module = originalLoadLibraryExW(name, file, flags);
  if (!viewClaimed && module && !(reinterpret_cast<ULONG_PTR>(module) & 3)) {
    DWORD error = GetLastError();
    if (module == findTaskbarView()) installViewHooks(module, true);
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
void applyPreset(Screen& screen, std::wstring_view id) {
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
                double radius, PCWSTR label = nullptr) {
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
  DWORD solid = premultiply(color, opacity);
  for (int y = 0; y < h; ++y) {
    for (int x = 0; x < w; ++x) {
      DWORD& pixel = pixels[y * w + x];
      int coverage = cornerCoverage(x, y, w, h, radius);
      int ink = label ? static_cast<int>(pixel & 255) : 0;
      if (ink) {
        // Composite white text over the translucent badge.
        int bg = (opacity * (255 - ink) + 127) / 255;
        pixel = premultiply(color, bg) + 0x01010101u * ink;
      } else {
        pixel = coverage == 255 ? solid
                                : premultiply(color, (coverage * opacity + 127) / 255);
      }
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
  const Screen* screen;
  Zone zone{};
  ULONGLONG since = 0;
  ULONGLONG retryAt = 0;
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
      if (bar && GetProp(bar, kReady) == h)
        PostMessage(bar, reveal, kToggle, 0);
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
  switch (PRIMARYLANGID(lang)) {
    case LANG_RUSSIAN: wcscpy_s(label, L"РУС"); return;
    case LANG_ENGLISH: wcscpy_s(label, L"ENG"); return;
    case LANG_KAZAK: wcscpy_s(label, L"ҚАЗ"); return;
  }
  if (GetLocaleInfoW(MAKELCID(lang, SORT_DEFAULT), LOCALE_SISO639LANGNAME,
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
    if (&screenFrom(bar, cfg) != &cfg.second ||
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
  discoverBadges(instance, bars);
  if (!autoHide) {
    active = false;
    for (auto& pill : pills) releasePill(pill);
    pills.clear();
    return;
  }
  std::erase_if(pills, [&](Pill& p) {
    if (std::find(bars.begin(), bars.end(), p.bar) != bars.end()) return false;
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
      pills.push_back({bar, h, &sc});
    }
  }
}
void refresh(Pill& p, bool force, bool restyle) {
  Zone z;
  bool visible = bypass != p.bar && geometry(p.bar, z) && !covered(p.bar);
  if (!visible) {
    if (p.visible) {
      RemoveProp(p.bar, kReady);
      ShowWindow(p.window, SW_HIDE);
    }
    p.visible = false;
    p.since = 0;
    p.retryAt = 0;
    return;
  }
  if (restyle || !p.visible || !EqualRect(&p.zone.line, &z.line) ||
      p.zone.hidden != z.hidden) {
    p.zone = z;
    auto& r = z.line;
    const auto& sc = *p.screen;
    COLORREF color = sc.customColor == CLR_INVALID ? cfg.color : sc.customColor;
    p.visible = paintLayer(p.window, r, color, sc.alpha,
                           cornerRadius(sc.radius, r.bottom - r.top)) &&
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
      const auto old = cfg;
      {
        std::lock_guard lock(settingsLock);
        cfg = pending;
        settingsPending = false;
      }
      // A mode change alters hit testing. Recreate only that monitor's
      // overlay. Otherwise keep HWND, input queue and pin state intact.
      std::erase_if(pills, [&](Pill& p) {
        if (screenFrom(p.bar, old).mode != p.screen->mode) {
          releasePill(p);
          return true;
        }
        p.since = p.retryAt = 0;
        return false;
      });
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
    const bool anyHover =
        cfg.main.mode == Mode::Hover || cfg.second.mode == Mode::Hover;
    bool cursor = anyHover && GetCursorPos(&pt) != FALSE;
    for (auto& p : pills) {
      if (!p.visible || p.screen->mode != Mode::Hover) continue;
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
  Config cfg{};
  auto read = [](PCWSTR key, int lo, int hi) {
    return std::clamp(Wh_GetIntSetting(key), lo, hi);
  };
  auto screen = [&](PCWSTR key, PCWSTR width, PCWSTR gap, PCWSTR transparency) {
    auto mode = WindhawkUtils::StringSetting::make(key);
    auto value = !wcscmp(mode, L"hover")    ? Mode::Hover
                 : !wcscmp(mode, L"native") ? Mode::Native
                                            : Mode::Click;
    return Screen{value, read(width, 48, 800), read(gap, 0, 16),
                  MulDiv(100 - read(transparency, 0, 95), 255, 100)};
  };
  cfg.main = screen(L"mainMode", L"mainWidth", L"mainGap", L"mainTransparency");
  cfg.second = screen(L"secondMode", L"secondWidth", L"secondGap",
                      L"secondTransparency");
  cfg.main.bottom = Wh_GetIntSetting(L"mainBottom") != 0;
  cfg.second.bottom = Wh_GetIntSetting(L"secondBottom") != 0;
  cfg.main.height = cfg.second.height = read(L"height", 2, 16);
  cfg.showLanguage = Wh_GetIntSetting(L"showLanguage") != 0;
  cfg.languageX = read(L"languageX", -2000, 2000);
  cfg.languageY = read(L"languageY", -120, 120);
  cfg.trigger = read(L"trigger", 1, 36);
  cfg.delay = read(L"delay", 0, 1000);
  cfg.onlyPill = Wh_GetIntSetting(L"onlyPill");
  cfg.fullscreenGuard = Wh_GetIntSetting(L"guard");
  cfg.main.radius = read(L"mainRadius", -1, 100);
  cfg.second.radius = read(L"secondRadius", -1, 100);
  auto customColor = [](PCWSTR key) {
    auto text = WindhawkUtils::StringSetting::make(key);
    COLORREF color = parsePillColor(text.get());
    if (*text.get() && color == CLR_INVALID) {
      Wh_Log(L"Invalid color in %s; using shared color", key);
    }
    return color;
  };
  cfg.main.customColor = customColor(L"mainColor");
  cfg.second.customColor = customColor(L"secondColor");
  auto apply = [](Screen& screen, PCWSTR key) {
    auto preset = WindhawkUtils::StringSetting::make(key);
    applyPreset(screen, preset.get());
  };
  apply(cfg.main, L"mainPreset");
  apply(cfg.second, L"secondPreset");
  auto tone = WindhawkUtils::StringSetting::make(L"tone");
  cfg.color = RGB(247, 249, 255);
  if (!wcscmp(tone, L"dark")) cfg.color = RGB(27, 30, 38);
  cfg.useAccent = !wcscmp(tone, L"accent");
  if (cfg.useAccent) cfg.color = accentColor();
  return cfg;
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
    installViewHooks(view, false);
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
  installViewHooks(findTaskbarView(), true);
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
