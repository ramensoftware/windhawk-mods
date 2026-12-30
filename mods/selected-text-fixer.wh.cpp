// ==WindhawkMod==
// @id              selected-text-fixer
// @name            Selected Text Fixer
// @description     Fix selected text case and keyboard layout with global hotkeys. Proudly powered by AI slop.
// @version         0.5.0
// @author          Xinof
// @github          https://github.com/Xinof-8
// @include         explorer.exe
// @compilerOptions -lole32 -loleaut32 -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Selected Text Fixer

A small Windhawk mod for changing the case and keyboard layout of already typed text with global shortcuts.

> **⚠️ AI SLOP WARNING**
>
> This mod was generated with ChatGPT. It compiles and basic conversion tests passed, but it has not been extensively tested in real applications. Expect bugs and questionable coding decisions.

> **Clipboard notice**
>
> Instant text replacement may temporarily use the Windows clipboard. The mod attempts to preserve its previous contents, but successful restoration cannot be guaranteed in every situation. Character-by-character mode does not use the clipboard.

## Features

- **Win + Caps Lock** — toggle selected text between uppercase and lowercase.
- **Win + Alt + Space** or **Win + Alt + Shift** (release all three keys) — fix the keyboard layout.
- Configurable hotkeys, using the keyboard layouts installed in Windows.
- Fast lookup tables for installed English, Russian, Ukrainian and Danish layouts, with Windows API fallback for other layouts/characters.
- Choose between instant whole-text paste (default) and Unicode character-by-character input.
- Local processing: no internet access or keystroke logging. Only paste mode uses the clipboard.

## Examples

| Before | After |
| --- | --- |
| `hello` | `HELLO` |
| `ПРИВЕТ` | `привет` |
| `ghbdtn` | `привет` |
| `руддщ` | `hello` |

## Limitations

The mod requires editable text selection exposed through Windows UI Automation and support for paste or Unicode input. It ignores password fields, read-only fields, and empty or multiple selections. Multiline selections, some editors, terminals, elevated apps, dead-key sequences, and IMEs may not work. Test in Notepad first.

In Settings each action has its own enable switch and dropdowns for modifiers and the main key. The alternative layout shortcut has a modifier-only dropdown and fires after key release. Assign different shortcuts to case and layout conversion; if they are the same, case takes priority. Updating from 0.2 resets the two configurable shortcuts to their original defaults in the new settings groups. The hook checks key states only to recognize shortcuts; no text is logged or retained. Windows or other global shortcut managers may conflict with these combinations.

Whole-text mode first tries to set a fully selected plain edit field in one operation. Otherwise it sends one Ctrl + V and tries to restore the clipboard after 350 ms. If backup is unsafe or the clipboard is busy, the operation stops without typing. Apps may block paste or handle undo differently.

Bug reports, suggestions, and improvements to this AI-generated spaghetti code are welcome!

---

# Selected Text Fixer — русская версия

Небольшой мод для Windhawk, позволяющий менять регистр и раскладку уже написанного текста с помощью глобальных горячих клавиш.

> **⚠️ ВНИМАНИЕ: ИИ-СЛОП**
>
> Этот мод был сгенерирован с помощью ChatGPT. Он компилируется и проходит базовые тесты преобразования текста, но ещё не был полноценно протестирован в реальных приложениях. Ожидайте багов и сомнительных решений в коде.

> **Предупреждение о буфере обмена**
>
> Режим мгновенной замены текста может временно использовать буфер обмена Windows. Мод пытается сохранить его прежнее содержимое, однако восстановление не гарантируется во всех ситуациях. Посимвольный режим не использует буфер обмена.

## Возможности

- **Win + Caps Lock** — изменить регистр выделенного текста: строчные буквы ↔ ЗАГЛАВНЫЕ.
- **Win + Alt + Space** или **Win + Alt + Shift** (отпустить все три клавиши) — исправить неправильную раскладку.
- Настраиваемые горячие клавиши и поддержка установленных раскладок Windows.
- Быстрые таблицы соответствий для установленных английской, русской, украинской и датской раскладок; остальное обрабатывает Windows API.
- Два режима ввода: вставка целого текста (по умолчанию) и посимвольный ввод.
- Локальная обработка: без интернета и записи нажатий клавиш. Только режим вставки использует буфер обмена.

## Примеры

| Было | Стало |
| --- | --- |
| `привет` | `ПРИВЕТ` |
| `HELLO` | `hello` |
| `ghbdtn` | `привет` |
| `руддщ` | `hello` |

## Ограничения

Приложение должно поддерживать выделение редактируемого текста через Windows UI Automation и поддержку вставки или ввода Unicode. Пароли, нередактируемые поля, пустые и множественные выделения игнорируются. Многострочные выделения, некоторые редакторы, терминалы, приложения с повышенными правами, мёртвые клавиши и IME могут не работать. Для начала проверьте мод в Блокноте.

В настройках у каждого действия есть переключатель включения и выпадающие списки модификаторов и основной клавиши. Дополнительное сочетание для раскладки состоит только из модификаторов и срабатывает после их отпускания. Выбирайте разные сочетания для регистра и раскладки: при совпадении приоритет у регистра. При обновлении с 0.2 оба сочетания возвращаются к исходным значениям в новых настройках. Обработчик клавиатуры только распознаёт сочетания; набираемый текст не сохраняется. Некоторые сочетания могут конфликтовать с системными или другими глобальными хоткеями.

Если выделено всё содержимое обычного поля ввода, мод сначала пробует заменить его целиком через Windows. Для фрагмента или неподдерживаемого поля используется одна вставка Ctrl + V. Через 350 мс мод пытается восстановить буфер обмена. Если буфер занят или его нельзя сохранить, замена отменяется без печати по буквам. Приложение может блокировать вставку или иначе обрабатывать отмену действия.

Буду рад сообщениям о багах, предложениям по улучшению и исправлениям этого сгенерированного ИИ спагетти-кода!
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- caseShortcut:
    - enabled: true
      $name: Enabled
      $name:ru-RU: Включено
    - modifiers: "win"
      $name: Modifier keys
      $name:ru-RU: Клавиши-модификаторы
      $options:
        - "win": "Win"
        - "ctrl": "Ctrl"
        - "alt": "Alt"
        - "shift": "Shift"
        - "win+alt": "Win + Alt"
        - "win+ctrl": "Win + Ctrl"
        - "win+shift": "Win + Shift"
        - "ctrl+alt": "Ctrl + Alt"
        - "ctrl+shift": "Ctrl + Shift"
        - "alt+shift": "Alt + Shift"
        - "win+alt+shift": "Win + Alt + Shift"
        - "win+ctrl+alt": "Win + Ctrl + Alt"
        - "win+ctrl+shift": "Win + Ctrl + Shift"
        - "ctrl+alt+shift": "Ctrl + Alt + Shift"
        - "win+ctrl+alt+shift": "Win + Ctrl + Alt + Shift"
    - key: "vk20"
      $name: Main key
      $name:ru-RU: Основная клавиша
      $options:
        - vk20: "Caps Lock"
        - vk32: "Space"
        - vk19: "Pause / Break"
        - vk145: "Scroll Lock"
        - vk45: "Insert"
        - vk36: "Home"
        - vk35: "End"
        - vk33: "Page Up"
        - vk34: "Page Down"
        - vk112: "F1"
        - vk113: "F2"
        - vk114: "F3"
        - vk115: "F4"
        - vk116: "F5"
        - vk117: "F6"
        - vk118: "F7"
        - vk119: "F8"
        - vk120: "F9"
        - vk121: "F10"
        - vk122: "F11"
        - vk65: "A"
        - vk66: "B"
        - vk67: "C"
        - vk68: "D"
        - vk69: "E"
        - vk70: "F"
        - vk71: "G"
        - vk72: "H"
        - vk73: "I"
        - vk74: "J"
        - vk75: "K"
        - vk76: "L"
        - vk77: "M"
        - vk78: "N"
        - vk79: "O"
        - vk80: "P"
        - vk81: "Q"
        - vk82: "R"
        - vk83: "S"
        - vk84: "T"
        - vk85: "U"
        - vk86: "V"
        - vk87: "W"
        - vk88: "X"
        - vk89: "Y"
        - vk90: "Z"
        - vk48: "Number 0"
        - vk49: "Number 1"
        - vk50: "Number 2"
        - vk51: "Number 3"
        - vk52: "Number 4"
        - vk53: "Number 5"
        - vk54: "Number 6"
        - vk55: "Number 7"
        - vk56: "Number 8"
        - vk57: "Number 9"
  $name: Change case
  $name:ru-RU: Изменение регистра
- layoutShortcut:
    - enabled: true
      $name: Enabled
      $name:ru-RU: Включено
    - modifiers: "win+alt"
      $name: Modifier keys
      $name:ru-RU: Клавиши-модификаторы
      $options:
        - "win": "Win"
        - "ctrl": "Ctrl"
        - "alt": "Alt"
        - "shift": "Shift"
        - "win+alt": "Win + Alt"
        - "win+ctrl": "Win + Ctrl"
        - "win+shift": "Win + Shift"
        - "ctrl+alt": "Ctrl + Alt"
        - "ctrl+shift": "Ctrl + Shift"
        - "alt+shift": "Alt + Shift"
        - "win+alt+shift": "Win + Alt + Shift"
        - "win+ctrl+alt": "Win + Ctrl + Alt"
        - "win+ctrl+shift": "Win + Ctrl + Shift"
        - "ctrl+alt+shift": "Ctrl + Alt + Shift"
        - "win+ctrl+alt+shift": "Win + Ctrl + Alt + Shift"
    - key: "vk32"
      $name: Main key
      $name:ru-RU: Основная клавиша
      $options:
        - vk20: "Caps Lock"
        - vk32: "Space"
        - vk19: "Pause / Break"
        - vk145: "Scroll Lock"
        - vk45: "Insert"
        - vk36: "Home"
        - vk35: "End"
        - vk33: "Page Up"
        - vk34: "Page Down"
        - vk112: "F1"
        - vk113: "F2"
        - vk114: "F3"
        - vk115: "F4"
        - vk116: "F5"
        - vk117: "F6"
        - vk118: "F7"
        - vk119: "F8"
        - vk120: "F9"
        - vk121: "F10"
        - vk122: "F11"
        - vk65: "A"
        - vk66: "B"
        - vk67: "C"
        - vk68: "D"
        - vk69: "E"
        - vk70: "F"
        - vk71: "G"
        - vk72: "H"
        - vk73: "I"
        - vk74: "J"
        - vk75: "K"
        - vk76: "L"
        - vk77: "M"
        - vk78: "N"
        - vk79: "O"
        - vk80: "P"
        - vk81: "Q"
        - vk82: "R"
        - vk83: "S"
        - vk84: "T"
        - vk85: "U"
        - vk86: "V"
        - vk87: "W"
        - vk88: "X"
        - vk89: "Y"
        - vk90: "Z"
        - vk48: "Number 0"
        - vk49: "Number 1"
        - vk50: "Number 2"
        - vk51: "Number 3"
        - vk52: "Number 4"
        - vk53: "Number 5"
        - vk54: "Number 6"
        - vk55: "Number 7"
        - vk56: "Number 8"
        - vk57: "Number 9"
  $name: Fix keyboard layout
  $name:ru-RU: Исправление раскладки
- extraLayoutShortcut:
    - enabled: true
      $name: Enabled
      $name:ru-RU: Включено
    - modifiers: "win+alt+shift"
      $name: Modifier-only shortcut
      $name:ru-RU: Сочетание только из модификаторов
      $description: Release all selected keys to trigger layout conversion. A regular key cancels the gesture.
      $description:ru-RU: Отпустите все выбранные клавиши. Нажатие обычной клавиши отменяет действие.
      $options:
        - "win+alt+shift": "Win + Alt + Shift"
        - "win+ctrl+alt": "Win + Ctrl + Alt"
        - "win+ctrl+shift": "Win + Ctrl + Shift"
        - "ctrl+alt+shift": "Ctrl + Alt + Shift"
        - "win+ctrl+alt+shift": "Win + Ctrl + Alt + Shift"
  $name: Alternative layout shortcut
  $name:ru-RU: Дополнительное сочетание для раскладки
- inputMode: "paste"
  $name: Text replacement method
  $name:ru-RU: Способ замены текста
  $description: Whole-text mode never types individual characters. It may temporarily use the clipboard.
  $description:ru-RU: Замена целиком без печати по буквам. Может временно использовать буфер обмена.
  $options:
    - paste: "Paste all text at once (recommended)"
    - type: "Type character by character"
  $options:ru-RU:
    - paste: "Вставить весь текст сразу (рекомендуется)"
    - type: "Печатать посимвольно"
- switchLayout: true
  $name: Switch keyboard layout after conversion
  $name:ru-RU: Переключать раскладку после исправления
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <uiautomation.h>
#include <oleauto.h>
#include <wrl/client.h>
#include <algorithm>
#include <array>
#include <cwchar>
#include <cstring>
#include <map>
#include <string>
#include <string_view>
#include <vector>

using Microsoft::WRL::ComPtr;

static constexpr int kMaxText = 8192;

static std::wstring MapCase(const std::wstring& text, DWORD flags) {
    int count = LCMapStringEx(LOCALE_NAME_INVARIANT, flags, text.data(),
                              static_cast<int>(text.size()), nullptr, 0,
                              nullptr, nullptr, 0);
    if (count <= 0) return text;
    std::wstring result(count, L'\0');
    if (!LCMapStringEx(LOCALE_NAME_INVARIANT, flags, text.data(),
                       static_cast<int>(text.size()), result.data(), count,
                       nullptr, nullptr, 0)) return text;
    return result;
}

static std::wstring ToggleCase(const std::wstring& text) {
    std::wstring upper = MapCase(text, LCMAP_UPPERCASE);
    return upper != text ? upper : MapCase(text, LCMAP_LOWERCASE);
}

static bool IsLetter(wchar_t ch) {
    WORD type = 0;
    return GetStringTypeW(CT_CTYPE1, &ch, 1, &type) && (type & C1_ALPHA);
}

// Find the physical key and modifiers that produce a character in the
// source layout, then interpret that key in the target layout.
static std::wstring ConvertCharacter(wchar_t ch, HKL source, HKL target) {
        if (ch <= L' ' || (ch >= 0xD800 && ch <= 0xDFFF)) return {ch};
        SHORT key = VkKeyScanExW(ch, source);
        if (key == -1) return {ch};
        UINT vk = LOBYTE(key);
        UINT mods = HIBYTE(key);
        if (mods & ~7u) return {ch};
        UINT scan = MapVirtualKeyExW(vk, MAPVK_VK_TO_VSC_EX, source);
        UINT targetVk = MapVirtualKeyExW(scan, MAPVK_VSC_TO_VK_EX, target);
        if (!scan || !targetVk || targetVk >= 256) return {ch};

        BYTE state[256] = {};
        if (mods & 1) state[VK_SHIFT] = state[VK_LSHIFT] = 0x80;
        if (mods & 2) state[VK_CONTROL] = state[VK_LCONTROL] = 0x80;
        if (mods & 4) state[VK_MENU] = state[VK_RMENU] = 0x80;
        state[targetVk] = 0x80;
        wchar_t buffer[16] = {};
        // Flag 4: do not change keyboard/dead-key state (Windows 10 1607+).
        int n = ToUnicodeEx(targetVk, scan & 0xFF, state, buffer, 16, 4, target);
        if (n > 0) return std::wstring(buffer, std::min(n, 16));
        return {ch};
}

// Store only the fixed alphabet/punctuation tables, never the user's text.
// Construct them from the actual installed layouts, including layout variants.
static constexpr size_t kFastSize = 0x500;
using FastMap = std::array<std::wstring, kFastSize>;
using ScoreMap = std::array<bool, kFastSize>;
static std::map<std::pair<ULONG_PTR, ULONG_PTR>, FastMap> g_fastMaps;
static std::map<ULONG_PTR, ScoreMap> g_scoreMaps;

static bool PreferredLayout(HKL layout) {
    WORD language = PRIMARYLANGID(LOWORD(reinterpret_cast<ULONG_PTR>(layout)));
    return language == LANG_ENGLISH || language == LANG_RUSSIAN ||
           language == LANG_UKRAINIAN || language == LANG_DANISH;
}

static bool FastCharacter(wchar_t ch) {
    return (ch >= 0x21 && ch <= 0x7E) || (ch >= 0xA0 && ch <= 0xFF) ||
           (ch >= 0x400 && ch < 0x500);
}

static const FastMap* FindFastMap(HKL source, HKL target) {
    if (!PreferredLayout(source) || !PreferredLayout(target)) return nullptr;
    auto key = std::make_pair(reinterpret_cast<ULONG_PTR>(source), reinterpret_cast<ULONG_PTR>(target));
    auto [it, inserted] = g_fastMaps.try_emplace(key);
    if (inserted) {
        for (size_t i = 0; i < kFastSize; ++i) {
            wchar_t ch = static_cast<wchar_t>(i);
            if (FastCharacter(ch)) it->second[i] = ConvertCharacter(ch, source, target);
        }
    }
    return &it->second;
}

static const ScoreMap* FindScoreMap(HKL layout) {
    if (!PreferredLayout(layout)) return nullptr;
    auto [it, inserted] = g_scoreMaps.try_emplace(reinterpret_cast<ULONG_PTR>(layout));
    if (inserted) {
        for (size_t i = 0; i < kFastSize; ++i) {
            wchar_t ch = static_cast<wchar_t>(i);
            if (FastCharacter(ch)) it->second[i] = IsLetter(ch) && VkKeyScanExW(ch, layout) != -1;
        }
    }
    return &it->second;
}

static int LayoutScore(const std::wstring& text, HKL layout) {
    const ScoreMap* fast = FindScoreMap(layout);
    int score = 0;
    for (wchar_t ch : text) {
        if (fast && FastCharacter(ch)) score += (*fast)[ch];
        else if (IsLetter(ch) && VkKeyScanExW(ch, layout) != -1) ++score;
    }
    return score;
}

static std::wstring ConvertLayout(const std::wstring& text, HKL source, HKL target) {
    const FastMap* fast = FindFastMap(source, target);
    std::wstring result;
    result.reserve(text.size());
    for (wchar_t ch : text) {
        if (fast && FastCharacter(ch)) result += (*fast)[ch];
        else result += ConvertCharacter(ch, source, target);
    }
    return result;
}

static std::vector<HKL> InstalledLayouts() {
    int count = GetKeyboardLayoutList(0, nullptr);
    if (count <= 0) return {};
    std::vector<HKL> layouts(count);
    layouts.resize(GetKeyboardLayoutList(count, layouts.data()));
    return layouts;
}

static void PrimeCommonLayouts() {
    auto layouts = InstalledLayouts();
    for (HKL source : layouts) {
        if (!PreferredLayout(source)) continue;
        FindScoreMap(source);
        for (HKL target : layouts) {
            if (source != target && PreferredLayout(target)) FindFastMap(source, target);
        }
    }
}

struct LayoutConversion {
    std::wstring text;
    HKL target = nullptr;
};

static LayoutConversion FixLayout(const std::wstring& text, HWND window) {
    DWORD thread = GetWindowThreadProcessId(window, nullptr);
    HKL active = GetKeyboardLayout(thread);
    auto layouts = InstalledLayouts();
    if (!active || layouts.size() < 2) return {text, nullptr};
    if (std::find(layouts.begin(), layouts.end(), active) == layouts.end())
        layouts.push_back(active);

    // Prefer the active layout when there is a tie. If the selection clearly
    // belongs to a different script, convert from that layout to the active one.
    HKL source = active;
    int score = LayoutScore(text, active);
    for (HKL layout : layouts) {
        int candidate = LayoutScore(text, layout);
        if (candidate > score) { source = layout; score = candidate; }
    }
    HKL target = active;
    if (source == active) {
        auto it = std::find(layouts.begin(), layouts.end(), source);
        ++it;
        target = it == layouts.end() ? layouts.front() : *it;
    }
    return {ConvertLayout(text, source, target), target};
}

// Side-specific modifier state prevents one Shift/Alt/Win key being released
// from clearing the state of its other side.
static UINT ModifierBit(UINT vk) {
    switch (vk) {
        case VK_LWIN: return 1u << 0;
        case VK_RWIN: return 1u << 1;
        case VK_LMENU: case VK_MENU: return 1u << 2;
        case VK_RMENU: return 1u << 3;
        case VK_LSHIFT: case VK_SHIFT: return 1u << 4;
        case VK_RSHIFT: return 1u << 5;
        case VK_LCONTROL: case VK_CONTROL: return 1u << 6;
        case VK_RCONTROL: return 1u << 7;
        default: return 0;
    }
}

struct ModifierGesture {
    UINT held = 0;
    UINT required = MOD_WIN | MOD_ALT | MOD_SHIFT;
    bool armed = false;
    bool cancelled = false;

    UINT Modifiers() const {
        return ((held & 0x03) ? MOD_WIN : 0) | ((held & 0x0C) ? MOD_ALT : 0) |
               ((held & 0x30) ? MOD_SHIFT : 0) | ((held & 0xC0) ? MOD_CONTROL : 0);
    }

    // Returns true only after a complete, otherwise unused modifier chord.
    bool Update(UINT bit, bool down) {
        if (!bit) {
            if (down && held) cancelled = true;
            return false;
        }
        if (down) held |= bit;
        else held &= ~bit;
        if (Modifiers() & ~required) cancelled = true;
        if (down && required && !cancelled && Modifiers() == required) armed = true;
        if (held) return false;
        bool fire = armed && !cancelled;
        armed = cancelled = false;
        return fire;
    }
};

struct Hotkey { UINT modifiers = 0; UINT vk = 0; };

static UINT ParseModifiers(std::wstring_view text) {
    UINT result = 0;
    while (!text.empty()) {
        size_t end = text.find(L'+');
        auto token = text.substr(0, end);
        UINT bit = 0;
        if (token == L"win") bit = MOD_WIN;
        else if (token == L"alt") bit = MOD_ALT;
        else if (token == L"ctrl") bit = MOD_CONTROL;
        else if (token == L"shift") bit = MOD_SHIFT;
        else return 0;
        if (result & bit) return 0;
        result |= bit;
        if (end == text.npos) return result;
        text.remove_prefix(end + 1);
        if (text.empty()) return 0;
    }
    return 0;
}

static UINT ParseMainKey(std::wstring_view text) {
    if (!text.starts_with(L"vk") || text.size() < 3 || text.size() > 5) return 0;
    UINT vk = 0;
    for (wchar_t ch : text.substr(2)) {
        if (ch < L'0' || ch > L'9') return 0;
        vk = vk * 10 + (ch - L'0');
    }
    if ((vk >= 'A' && vk <= 'Z') || (vk >= '0' && vk <= '9') ||
        (vk >= VK_F1 && vk <= VK_F11)) return vk;
    switch (vk) {
        case VK_CAPITAL: case VK_SPACE: case VK_PAUSE: case VK_SCROLL:
        case VK_INSERT: case VK_HOME: case VK_END: case VK_PRIOR: case VK_NEXT:
            return vk;
        default: return 0;
    }
}

static Hotkey MakeHotkey(bool enabled, std::wstring_view mods, std::wstring_view key) {
    Hotkey hotkey{ParseModifiers(mods), ParseMainKey(key)};
    return enabled && hotkey.modifiers && hotkey.vk ? hotkey : Hotkey{};
}

static UINT MakeModifierGesture(bool enabled, std::wstring_view mods) {
    UINT required = ParseModifiers(mods);
    // At least three distinct modifiers; using only one/two would interfere
    // with routine modifier presses and Windows language shortcuts.
    int count = 0;
    for (UINT bit : {MOD_WIN, MOD_ALT, MOD_CONTROL, MOD_SHIFT}) if (required & bit) ++count;
    return enabled && count >= 3 ? required : 0;
}

// Only formats with self-contained, movable memory are safe to duplicate.
// Unknown formats, OLE private objects and images prevent clipboard replacement.
static bool SafeClipboardFormat(UINT format, std::wstring_view name = {}) {
    switch (format) {
        case CF_TEXT: case CF_OEMTEXT: case CF_UNICODETEXT: case CF_LOCALE:
            return true;
        default: break;
    }
    if (format < 0xC000) return false;
    for (std::wstring_view allowed : {
        L"HTML Format", L"Rich Text Format", L"Rich Text Format Without Objects",
        L"text/plain", L"text/html", L"text/rtf", L"UTF8_STRING",
        L"Chromium Web Custom MIME Data Format",
        L"ExcludeClipboardContentFromMonitorProcessing",
        L"CanIncludeInClipboardHistory", L"CanUploadToCloudClipboard"
    }) {
        if (name == allowed) return true;
    }
    return false;
}

static bool UsePasteMode(std::wstring_view setting) { return setting != L"type"; }

static HGLOBAL CopyGlobalBytes(const void* data, SIZE_T length) {
    if (!data || !length) return nullptr;
    HGLOBAL result = GlobalAlloc(GMEM_MOVEABLE, length);
    if (!result) return nullptr;
    void* destination = GlobalLock(result);
    if (!destination) { GlobalFree(result); return nullptr; }
    std::memcpy(destination, data, length);
    GlobalUnlock(result);
    return result;
}

#ifndef TEXT_FIX_TEST

static Hotkey g_case, g_layout;
static bool g_switchLayout = true;
static bool g_pasteMode = true;
static UINT g_modifierGestureMask = MOD_WIN | MOD_ALT | MOD_SHIFT;
static HANDLE g_stop = nullptr, g_worker = nullptr;
static constexpr UINT kActionMessage = WM_APP + 21;

static std::wstring ReadSetting(PCWSTR name) {
    PCWSTR setting = Wh_GetStringSetting(name);
    std::wstring text = setting ? setting : L"";
    if (setting) Wh_FreeStringSetting(setting);
    return text;
}

static Hotkey ReadHotkey(PCWSTR group) {
    const std::wstring name = group;
    return MakeHotkey(Wh_GetIntSetting((name + L".enabled").c_str()) != 0,
                      ReadSetting((name + L".modifiers").c_str()),
                      ReadSetting((name + L".key").c_str()));
}

static bool Down(UINT vk) { return (GetAsyncKeyState(vk) & 0x8000) != 0; }

static bool WaitForRelease(UINT key) {
    for (int i = 0; i < 100; ++i) {
        if ((!key || !Down(key)) && !Down(VK_CONTROL) && !Down(VK_SHIFT) &&
            !Down(VK_MENU) && !Down(VK_LWIN) && !Down(VK_RWIN)) return true;
        if (WaitForSingleObject(g_stop, 10) != WAIT_TIMEOUT) return false;
    }
    return false;
}

static bool IsEditable(IUIAutomationElement* element, IUIAutomationTextRange* range) {
    BOOL enabled = FALSE;
    if (FAILED(element->get_CurrentIsEnabled(&enabled)) || !enabled) return false;

    VARIANT value;
    VariantInit(&value);
    HRESULT hr = range->GetAttributeValue(UIA_IsReadOnlyAttributeId, &value);
    bool known = SUCCEEDED(hr) && value.vt == VT_BOOL;
    bool readOnly = known && value.boolVal != VARIANT_FALSE;
    VariantClear(&value);
    if (known) return !readOnly;

    ComPtr<IUIAutomationValuePattern> pattern;
    if (SUCCEEDED(element->GetCurrentPatternAs(UIA_ValuePatternId,
                                               IID_PPV_ARGS(&pattern))) && pattern) {
        BOOL ro = TRUE;
        return SUCCEEDED(pattern->get_CurrentIsReadOnly(&ro)) && !ro;
    }
    CONTROLTYPEID type = 0;
    return SUCCEEDED(element->get_CurrentControlType(&type)) && type == UIA_EditControlTypeId;
}

static bool ReadSelection(IUIAutomationElement* element, std::wstring& text,
                          ComPtr<IUIAutomationTextPattern>& pattern, bool checkEditable) {
    if (!element) return false;
    BOOL password = TRUE;
    if (FAILED(element->get_CurrentIsPassword(&password)) || password) return false;
    if (!pattern && (FAILED(element->GetCurrentPatternAs(UIA_TextPatternId,
                                            IID_PPV_ARGS(&pattern))) || !pattern)) return false;
    ComPtr<IUIAutomationTextRangeArray> ranges;
    if (FAILED(pattern->GetSelection(&ranges)) || !ranges) return false;
    int length = 0;
    if (FAILED(ranges->get_Length(&length)) || length != 1) return false;
    ComPtr<IUIAutomationTextRange> range;
    if (FAILED(ranges->GetElement(0, &range)) || !range ||
        (checkEditable && !IsEditable(element, range.Get())))
        return false;
    BSTR selected = nullptr;
    HRESULT hr = range->GetText(kMaxText + 1, &selected);
    if (SUCCEEDED(hr) && selected) text.assign(selected, SysStringLen(selected));
    SysFreeString(selected);
    // A single line avoids sending Enter/Tab or accidentally submitting a chat.
    return SUCCEEDED(hr) && !text.empty() && text.size() <= kMaxText &&
           text.find_first_of(L"\r\n\t") == std::wstring::npos;
}

static bool TypeUnicode(const std::wstring& text) {
    std::vector<INPUT> events;
    events.reserve(text.size() * 2);
    for (wchar_t ch : text) {
        INPUT input{};
        input.type = INPUT_KEYBOARD;
        input.ki.wScan = ch;
        input.ki.dwFlags = KEYEVENTF_UNICODE;
        events.push_back(input);
        input.ki.dwFlags |= KEYEVENTF_KEYUP;
        events.push_back(input);
    }
    return SendInput(static_cast<UINT>(events.size()), events.data(), sizeof(INPUT)) == events.size();
}

// The owner window is invisible and belongs to the action worker. Giving
// OpenClipboard a real HWND is necessary to set data after EmptyClipboard.
struct ClipboardAccess {
    bool opened = false;
    ClipboardAccess(HWND owner, unsigned retries) {
        for (unsigned i = 0; i <= retries; ++i) {
            if (OpenClipboard(owner)) { opened = true; break; }
            if (i != retries) Sleep(5);
        }
    }
    ~ClipboardAccess() { if (opened) CloseClipboard(); }
    ClipboardAccess(const ClipboardAccess&) = delete;
    ClipboardAccess& operator=(const ClipboardAccess&) = delete;
};

struct ClipboardItems {
    struct Item { UINT format; HGLOBAL memory; };
    std::vector<Item> items;
    ClipboardItems() = default;
    ClipboardItems(const ClipboardItems&) = delete;
    ClipboardItems& operator=(const ClipboardItems&) = delete;
    ~ClipboardItems() {
        for (auto& item : items) if (item.memory) GlobalFree(item.memory);
    }
    bool Add(UINT format, const void* bytes, SIZE_T length) {
        if (!format) return false;
        // Allocate vector space before allocating the handle.
        items.push_back({format, nullptr});
        items.back().memory = CopyGlobalBytes(bytes, length);
        return items.back().memory != nullptr;
    }
    // The clipboard must already be open and empty. Windows owns handles
    // transferred successfully; the destructor frees all other handles.
    bool Publish() {
        bool ok = true;
        for (auto& item : items) {
            if (item.memory && SetClipboardData(item.format, item.memory))
                item.memory = nullptr;
            else
                ok = false;
        }
        return ok;
    }
};

static bool BackupClipboard(ClipboardItems& backup) {
    constexpr SIZE_T limit = 16 * 1024 * 1024;
    SIZE_T total = 0;
    UINT format = 0;
    for (;;) {
        SetLastError(ERROR_SUCCESS);
        format = EnumClipboardFormats(format);
        if (!format) return GetLastError() == ERROR_SUCCESS;
        wchar_t name[256]{};
        if (format >= 0xC000) GetClipboardFormatNameW(format, name, 256);
        if (!SafeClipboardFormat(format, name) || backup.items.size() >= 64)
            return false;
        HANDLE data = GetClipboardData(format);
        if (!data || GlobalFlags(data) == GMEM_INVALID_HANDLE) return false;
        SIZE_T size = GlobalSize(data);
        if (!size || size > limit - total) return false;
        // Reserve before locking the source, so no allocation can leave it locked.
        backup.items.reserve(backup.items.size() + 1);
        const void* bytes = GlobalLock(data);
        if (!bytes) return false;
        bool copied = backup.Add(format, bytes, size);
        GlobalUnlock(data);
        if (!copied) return false;
        total += size;
    }
}

static bool RestoreClipboard(ClipboardItems& backup) {
    if (!EmptyClipboard()) return false;
    return backup.Publish();
}

static bool InputTargetStillValid(HWND foreground) {
    return foreground && foreground == GetForegroundWindow() &&
           !Down(VK_CONTROL) && !Down(VK_SHIFT) && !Down(VK_MENU) &&
           !Down(VK_LWIN) && !Down(VK_RWIN) &&
           WaitForSingleObject(g_stop, 0) == WAIT_TIMEOUT;
}

// Keep the owner responsive to sent messages (e.g. another app copying)
// while giving the destination time to read the entire temporary text.
static void WaitForPasteRead() {
    constexpr DWORD delay = 350;
    ULONGLONG until = GetTickCount64() + delay;
    while (GetTickCount64() < until) {
        ULONGLONG now = GetTickCount64();
        if (now >= until) break;
        if (MsgWaitForMultipleObjectsEx(0, nullptr, static_cast<DWORD>(until - now),
                                        QS_SENDMESSAGE, MWMO_INPUTAVAILABLE) == WAIT_TIMEOUT)
            break;
        MSG msg{};
        PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE | PM_QS_SENDMESSAGE);
    }
}

enum class PasteResult { Unavailable, Aborted, Sent, Incomplete };

static PasteResult PasteText(const std::wstring& text, HWND owner, HWND foreground) {
    if (!owner || text.find(L'\0') != std::wstring::npos) return PasteResult::Unavailable;
    ClipboardItems backup, temporary;
    DWORD zero = 0;
    // Prepare everything first: never clear user clipboard on allocation failure.
    if (!temporary.Add(CF_UNICODETEXT, text.c_str(), (text.size() + 1) * sizeof(wchar_t)) ||
        !temporary.Add(RegisterClipboardFormatW(L"ExcludeClipboardContentFromMonitorProcessing"), &zero, sizeof(zero)))
        return PasteResult::Unavailable;

    {
        ClipboardAccess clipboard(owner, 30);
        if (!clipboard.opened) { Wh_Log(L"Clipboard busy"); return PasteResult::Unavailable; }
        if (!BackupClipboard(backup)) { Wh_Log(L"Cannot safely back up clipboard"); return PasteResult::Unavailable; }
        if (!InputTargetStillValid(foreground)) return PasteResult::Aborted;
        if (!EmptyClipboard()) return PasteResult::Unavailable;
        if (!temporary.Publish()) {
            if (!RestoreClipboard(backup)) Wh_Log(L"Clipboard restoration incomplete");
            return PasteResult::Unavailable;
        }
    }
    // Check ownership and the sequence number again under the lock before
    // restoring, so a newer Ctrl+C from the user is never overwritten.
    DWORD sequence = GetClipboardSequenceNumber();
    auto restore = [&]() {
        ClipboardAccess clipboard(owner, 200);
        if (!clipboard.opened) { Wh_Log(L"Clipboard busy; could not restore"); return; }
        if (GetClipboardOwner() != owner || GetClipboardSequenceNumber() != sequence) return;
        if (!RestoreClipboard(backup)) Wh_Log(L"Clipboard restoration incomplete");
    };

    if (!InputTargetStillValid(foreground)) { restore(); return PasteResult::Aborted; }
    if (GetClipboardOwner() != owner || GetClipboardSequenceNumber() != sequence)
        return PasteResult::Unavailable;
    INPUT keys[4]{};
    for (auto& input : keys) input.type = INPUT_KEYBOARD;
    keys[0].ki.wVk = VK_CONTROL;
    keys[1].ki.wVk = 'V';
    keys[2].ki.wVk = 'V'; keys[2].ki.dwFlags = KEYEVENTF_KEYUP;
    keys[3].ki.wVk = VK_CONTROL; keys[3].ki.dwFlags = KEYEVENTF_KEYUP;
    UINT sent = SendInput(4, keys, sizeof(INPUT));
    if (sent > 0 && sent < 4) {
        // A partial sequence might already have pasted: release keys, never
        // retry by typing and risk duplicating text.
        SendInput(2, keys + 2, sizeof(INPUT));
    }
    if (sent) WaitForPasteRead();
    restore();
    if (sent == 4) return PasteResult::Sent;
    return sent ? PasteResult::Incomplete : PasteResult::Unavailable;
}

// SetValue replaces the entire control. Only use it for an editable,
// fully selected plain field whose value and document both match exactly.
static ComPtr<IUIAutomationValuePattern> WholeField(
        IUIAutomationElement* element, IUIAutomationTextPattern* pattern,
        const std::wstring& original) {
    CONTROLTYPEID type = 0;
    ComPtr<IUIAutomationValuePattern> value;
    BOOL readOnly = TRUE;
    if (FAILED(element->get_CurrentControlType(&type)) || type != UIA_EditControlTypeId ||
        FAILED(element->GetCurrentPatternAs(UIA_ValuePatternId, IID_PPV_ARGS(&value))) ||
        !value || FAILED(value->get_CurrentIsReadOnly(&readOnly)) || readOnly) return {};
    ComPtr<IUIAutomationTextRange> doc;
    if (FAILED(pattern->get_DocumentRange(&doc)) || !doc) return {};
    BSTR full = nullptr;
    HRESULT hr = doc->GetText(static_cast<int>(original.size() + 1), &full);
    bool match = SUCCEEDED(hr) && full && std::wstring_view(full, SysStringLen(full)) == original;
    SysFreeString(full);
    if (!match) return {};
    BSTR field = nullptr;
    hr = value->get_CurrentValue(&field);
    match = SUCCEEDED(hr) && field && std::wstring_view(field, SysStringLen(field)) == original;
    SysFreeString(field);
    if (!match) return {};
    return value;
}

static void HandleHotkey(IUIAutomation* automation, bool layout, UINT key, HWND foreground,
                         HWND clipboardWindow) {
    if (!foreground || foreground != GetForegroundWindow()) return;
    ULONGLONG start = GetTickCount64();
    wchar_t cls[128] = {};
    GetClassNameW(foreground, cls, 128);
    if (!wcscmp(cls, L"ConsoleWindowClass") || !wcscmp(cls, L"CASCADIA_HOSTING_WINDOW_CLASS")) return;

    ComPtr<IUIAutomationElement> element;
    if (FAILED(automation->GetFocusedElement(&element)) || !element) return;
    std::wstring original;
    ComPtr<IUIAutomationTextPattern> pattern;
    if (!ReadSelection(element.Get(), original, pattern, true)) return;
    ULONGLONG selectionMs = GetTickCount64() - start;

    LayoutConversion converted = layout ? FixLayout(original, foreground)
                                        : LayoutConversion{ToggleCase(original), nullptr};
    if (converted.text == original || converted.text.empty() || converted.text.size() > kMaxText) return;
    ULONGLONG convertMs = GetTickCount64() - start - selectionMs;
    // Read/convert while the shortcut is being released; wait only before typing.
    if (!WaitForRelease(key)) return;

    // Protect against focus/selection changes while UI Automation was running.
    ComPtr<IUIAutomationElement> current;
    BOOL same = FALSE;
    std::wstring check;
    if (foreground != GetForegroundWindow() ||
        FAILED(automation->GetFocusedElement(&current)) || !current ||
        FAILED(automation->CompareElements(element.Get(), current.Get(), &same)) || !same ||
        !ReadSelection(current.Get(), check, pattern, false) || check != original ||
        foreground != GetForegroundWindow() || Down(VK_CONTROL) || Down(VK_SHIFT) ||
        Down(VK_MENU) || Down(VK_LWIN) || Down(VK_RWIN) ||
        WaitForSingleObject(g_stop, 0) != WAIT_TIMEOUT) return;

    if (!g_pasteMode) {
        if (!TypeUnicode(converted.text)) {
            Wh_Log(L"Unicode input was rejected or incomplete");
            return;
        }
    } else {
        if (converted.text.find(L'\0') != std::wstring::npos) return;
        auto value = WholeField(current.Get(), pattern.Get(), original);
        auto stillSelected = [&]() {
            ComPtr<IUIAutomationElement> focused;
            ComPtr<IUIAutomationTextPattern> fresh;
            BOOL matches = FALSE;
            std::wstring selected;
            return InputTargetStillValid(foreground) &&
                SUCCEEDED(automation->GetFocusedElement(&focused)) && focused &&
                SUCCEEDED(automation->CompareElements(element.Get(), focused.Get(), &matches)) &&
                matches && ReadSelection(focused.Get(), selected, fresh, true) &&
                selected == original && InputTargetStillValid(foreground);
        };
        bool done = false;
        if (value) {
            if (!stillSelected()) return;
            BSTR replacement = SysAllocString(converted.text.c_str());
            if (!replacement) return;
            HRESULT hr = value->SetValue(replacement);
            SysFreeString(replacement);
            done = hr == S_OK;
            if (done) Wh_Log(L"Replaced entire edit field via UI Automation");
            // A timeout may mean the provider is still processing the edit.
            else if (hr != E_NOTIMPL && hr != static_cast<HRESULT>(UIA_E_NOTSUPPORTED)) {
                Wh_Log(L"SetValue failed (0x%08X), no retry", hr);
                return;
            }
        }
        if (!done) {
            if (!stillSelected()) return;
            auto result = PasteText(converted.text, clipboardWindow, foreground);
            if (result != PasteResult::Sent) {
                Wh_Log(L"Whole-text paste stopped, no typing (status %d)", static_cast<int>(result));
                return;
            }
            Wh_Log(L"Sent one paste shortcut");
        }
    }
    Wh_Log(L"Timing: selection=%llu ms, conversion=%llu ms, total=%llu ms",
           selectionMs, convertMs, GetTickCount64() - start);
    if (layout && g_switchLayout && converted.target && foreground == GetForegroundWindow()) {
        GUITHREADINFO info{};
        info.cbSize = sizeof(info);
        DWORD tid = GetWindowThreadProcessId(foreground, nullptr);
        HWND targetWindow = foreground;
        if (GetGUIThreadInfo(tid, &info) && info.hwndFocus) targetWindow = info.hwndFocus;
        PostMessageW(targetWindow, WM_INPUTLANGCHANGEREQUEST, 0,
                     reinterpret_cast<LPARAM>(converted.target));
    }
}

// Dedicated thread for shortcut messages and a tiny low-level hook. Slow UIA
// calls and text conversion always happen on a different worker thread.
static DWORD g_actionThreadId = 0;
static ModifierGesture g_gesture;
static HWND g_gestureWindow = nullptr;
static bool g_caseFallback = false, g_layoutFallback = false;
static bool g_caseDown = false, g_layoutDown = false;

static void QueueAction(UINT action, HWND foreground) {
    if (foreground) PostThreadMessageW(g_actionThreadId, kActionMessage, action,
                                       reinterpret_cast<LPARAM>(foreground));
}

static bool HandleFallback(const Hotkey& hotkey, bool enabled, bool& engaged,
                           UINT action, UINT vk, bool down) {
    if (!enabled || vk != hotkey.vk) return false;
    if (!down) {
        bool swallow = engaged;
        engaged = false;
        return swallow;
    }
    if (engaged) return true; // hold/repeat
    if (g_gesture.Modifiers() != hotkey.modifiers) return false;
    engaged = true;
    QueueAction(action, GetForegroundWindow());
    return true;
}

static LRESULT CALLBACK KeyboardProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION) {
        const auto* key = reinterpret_cast<const KBDLLHOOKSTRUCT*>(lParam);
        bool down = wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN;
        bool up = wParam == WM_KEYUP || wParam == WM_SYSKEYUP;
        if (!(key->flags & LLKHF_INJECTED) && (down || up)) {
            UINT bit = ModifierBit(key->vkCode);
            bool wasArmed = g_gesture.armed;
            bool fire = g_gesture.Update(bit, down);
            if (!wasArmed && g_gesture.armed) g_gestureWindow = GetForegroundWindow();
            if (fire && g_modifierGestureMask) QueueAction(3, g_gestureWindow);
            if (!g_gesture.held) g_gestureWindow = nullptr;
            if (!bit && (HandleFallback(g_case, g_caseFallback, g_caseDown, 1, key->vkCode, down) ||
                         HandleFallback(g_layout, g_layoutFallback, g_layoutDown, 2, key->vkCode, down)))
                return 1;
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

static DWORD WINAPI HotkeyThread(void* parameter) {
    g_actionThreadId = static_cast<DWORD>(reinterpret_cast<ULONG_PTR>(parameter));
    MSG msg{};
    PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE);
    const bool caseRegistered = g_case.vk && RegisterHotKey(nullptr, 1, g_case.modifiers | MOD_NOREPEAT, g_case.vk);
    const bool layoutRegistered = g_layout.vk && RegisterHotKey(nullptr, 2, g_layout.modifiers | MOD_NOREPEAT, g_layout.vk);
    g_caseFallback = g_case.vk && !caseRegistered;
    g_layoutFallback = g_layout.vk && !layoutRegistered;
    g_caseDown = g_layoutDown = false;
    g_gesture = {};
    g_gesture.required = g_modifierGestureMask;
    g_gestureWindow = nullptr;
    for (UINT vk : {VK_LWIN, VK_RWIN, VK_LMENU, VK_RMENU, VK_LSHIFT, VK_RSHIFT, VK_LCONTROL, VK_RCONTROL}) {
        if (Down(vk)) g_gesture.held |= ModifierBit(vk);
    }
    g_gesture.cancelled = g_gesture.held != 0;
    HHOOK hook = nullptr;
    if (g_modifierGestureMask || g_caseFallback || g_layoutFallback) {
        HMODULE module = nullptr;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<LPCWSTR>(&KeyboardProc), &module);
        hook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProc, module, 0);
        if (!hook) Wh_Log(L"Modifier/fallback hotkeys unavailable: %lu", GetLastError());
    }
    Wh_Log(L"Hotkeys: case registered=%d, layout registered=%d, modifier hook=%d", caseRegistered, layoutRegistered, hook != nullptr);
    while (MsgWaitForMultipleObjects(1, &g_stop, FALSE, INFINITE, QS_ALLINPUT) == WAIT_OBJECT_0 + 1) {
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (WaitForSingleObject(g_stop, 0) != WAIT_TIMEOUT) break;
            if (msg.message == WM_HOTKEY && (msg.wParam == 1 || msg.wParam == 2))
                QueueAction(static_cast<UINT>(msg.wParam), GetForegroundWindow());
            else { TranslateMessage(&msg); DispatchMessageW(&msg); }
        }
    }
    if (hook) UnhookWindowsHookEx(hook);
    if (caseRegistered) UnregisterHotKey(nullptr, 1);
    if (layoutRegistered) UnregisterHotKey(nullptr, 2);
    return 0;
}

static DWORD WINAPI Worker(void*) {
    // Only the Explorer process owning the shell should register hotkeys.
    HWND shell = nullptr;
    for (int i = 0; i < 100 && !shell; ++i) {
        shell = GetShellWindow();
        if (!shell && WaitForSingleObject(g_stop, 100) != WAIT_TIMEOUT) return 0;
    }
    DWORD pid = 0;
    if (shell) GetWindowThreadProcessId(shell, &pid);
    if (pid != GetCurrentProcessId()) return 0;

    HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    if (FAILED(hr)) { Wh_Log(L"COM init failed: 0x%08X", hr); return 0; }
    ComPtr<IUIAutomation> automation;
    hr = CoCreateInstance(CLSID_CUIAutomation, nullptr, CLSCTX_INPROC_SERVER,
                          IID_PPV_ARGS(&automation));
    if (FAILED(hr) || !automation) {
        Wh_Log(L"UI Automation init failed: 0x%08X", hr);
        CoUninitialize();
        return 0;
    }
    ComPtr<IUIAutomation2> automation2;
    if (SUCCEEDED(automation.As(&automation2)) && automation2) {
        automation2->put_ConnectionTimeout(1000);
        automation2->put_TransactionTimeout(1000);
        automation2.Reset();
    }

    MSG msg{};
    PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE);
    PrimeCommonLayouts();
    HWND clipboardWindow = g_pasteMode ?
        CreateWindowExW(0, L"STATIC", L"", 0, 0, 0, 0, 0,
                        HWND_MESSAGE, nullptr, GetModuleHandleW(nullptr), nullptr) : nullptr;
    if (g_pasteMode && !clipboardWindow) Wh_Log(L"Clipboard unavailable, only direct replacement possible");
    HANDLE hotkeys = CreateThread(nullptr, 0, HotkeyThread,
                     reinterpret_cast<void*>(static_cast<ULONG_PTR>(GetCurrentThreadId())), 0, nullptr);
    if (!hotkeys) Wh_Log(L"Couldn't start hotkey thread: %lu", GetLastError());

    while (MsgWaitForMultipleObjects(1, &g_stop, FALSE, INFINITE, QS_ALLINPUT) == WAIT_OBJECT_0 + 1) {
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (WaitForSingleObject(g_stop, 0) != WAIT_TIMEOUT) break;
            if (msg.message == kActionMessage && msg.wParam >= 1 && msg.wParam <= 3) {
                bool layout = msg.wParam != 1;
                UINT key = msg.wParam == 3 ? 0 : (layout ? g_layout.vk : g_case.vk);
                HandleHotkey(automation.Get(), layout, key, reinterpret_cast<HWND>(msg.lParam), clipboardWindow);
            } else {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        }
    }
    if (hotkeys) { WaitForSingleObject(hotkeys, INFINITE); CloseHandle(hotkeys); }
    if (clipboardWindow) DestroyWindow(clipboardWindow);
    g_fastMaps.clear();
    g_scoreMaps.clear();
    automation.Reset();
    CoUninitialize();
    return 0;
}

static bool StartWorker() {
    g_case = ReadHotkey(L"caseShortcut");
    g_layout = ReadHotkey(L"layoutShortcut");
    if (g_case.vk && g_layout.vk && g_case.vk == g_layout.vk && g_case.modifiers == g_layout.modifiers) {
        Wh_Log(L"Case and layout shortcuts are identical; case takes priority");
        g_layout = {};
    }
    g_modifierGestureMask = MakeModifierGesture(Wh_GetIntSetting(L"extraLayoutShortcut.enabled") != 0,
                                               ReadSetting(L"extraLayoutShortcut.modifiers"));
    g_switchLayout = Wh_GetIntSetting(L"switchLayout") != 0;
    g_pasteMode = UsePasteMode(ReadSetting(L"inputMode"));
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stop) return false;
    g_worker = CreateThread(nullptr, 0, Worker, nullptr, 0, nullptr);
    if (!g_worker) { CloseHandle(g_stop); g_stop = nullptr; return false; }
    return true;
}

static void StopWorker() {
    if (!g_worker) return;
    SetEvent(g_stop);
    WaitForSingleObject(g_worker, INFINITE);
    CloseHandle(g_worker);
    CloseHandle(g_stop);
    g_worker = g_stop = nullptr;
}

BOOL Wh_ModInit() { return StartWorker(); }
void Wh_ModUninit() { StopWorker(); }
void Wh_ModSettingsChanged() {
    StopWorker();
    if (!StartWorker()) Wh_Log(L"Could not restart Selected Text Fixer");
}

#endif
